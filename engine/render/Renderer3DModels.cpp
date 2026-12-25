#include "Renderer3D.h"
#include "ModelShaders.h"
#include "GiMainCpuBridge.h"
#include "GiMainGpuBridge.h"
#include "GiTextureBudget.h"
#include "../gfx/GpuTier.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
#include "Renderer3DModelDetails.h"

namespace aiverse::render {
using namespace model_detail;

bool Renderer3D::setDynamicGiOverlay(const GiMainCpuBridge& bridge) {
    dynamicGiAtlas_={};
    if (!dev_ || bridge.atlas().device()!=dev_ ||
        !giFragmentTextureBudgetAllows(16,false,false,false))
        return false;
    const auto atlas=bridge.borrowedAtlas();
    if (!atlas.valid()) return false;
    const auto& config=bridge.config();
    if (!std::isfinite(config.spacing) || config.spacing<=0 ||
        config.nx<1 || config.ny<1 || config.nz<1)
        return false;
    dynamicGiUniforms_={};
    const float base[12]={
        config.origin.x,config.origin.y,config.origin.z,1.0f/config.spacing,
        float(config.nx),float(config.ny),float(config.nz),0.0f,
        0.0f,0.0f,0.0f,1.0f
    };
    std::copy(std::begin(base),std::end(base),dynamicGiUniforms_.begin());
    dynamicGiAtlas_=atlas;
    return true;
}

bool Renderer3D::setDynamicGiOverlay(const GiMainGpuBridge& bridge) {
    dynamicGiAtlas_={};
    if (!dev_ || bridge.device()!=dev_ ||
        !giFragmentTextureBudgetAllows(16,false,false,false))
        return false;
    const auto atlas=bridge.borrowForFrame();
    if (!atlas.valid()) return false;
    const auto& config=bridge.config();
    if (!std::isfinite(config.spacing) || config.spacing<=0 ||
        config.nx<1 || config.ny<1 || config.nz<1)
        return false;
    // U6 layout: three float4 per cascade (GiDynamicShaders.h); the cascade
    // count rides in cascade 0's ring.w.
    dynamicGiUniforms_={};
    const int cascades=std::clamp(bridge.cascadeCount(),1,3);
    for(int k=0;k<cascades;++k) {
        const auto c=bridge.cascade(k);
        float* u=dynamicGiUniforms_.data()+size_t(k)*12;
        u[0]=c.origin.x;u[1]=c.origin.y;u[2]=c.origin.z;u[3]=1.0f/c.spacing;
        u[4]=float(c.nx);u[5]=float(c.ny);u[6]=float(c.nz);u[7]=float(bridge.cascadeProbeOffset(k));
        // Scrolling cascades address their probes through a toroidal ring.
        const auto ring=bridge.cascadeRing(k);
        u[8]=float(ring[0]);u[9]=float(ring[1]);u[10]=float(ring[2]);u[11]=k==0?float(cascades):0.0f;
    }
    dynamicGiAtlas_=atlas;
    return true;
}

MaterialQuality Renderer3D::defaultMaterialQualityFor(const gfx::Device& dev, bool mobile) {
    if (const char* q = std::getenv("AIVERSE_MATERIALS")) { // testing override: low|medium|high
        std::string v = q;
        return v == "low" ? MaterialQuality::Low : v == "medium" ? MaterialQuality::Medium : MaterialQuality::High;
    }
    const std::string& n = dev.info().name;
    if (mobile) {
        if (gfx::isWeakMobileGpu(n)) return MaterialQuality::Low;   // GpuTier.h
        return MaterialQuality::Medium;
    }
    return MaterialQuality::High;
}

void Renderer3D::initModels() {
    auto tex1x1 = [&](uint32_t rgbaPx, const char* label) {
        gfx::TextureDesc td; td.width = td.height = 1; td.data = &rgbaPx; td.repeat = true; td.label = label;
        return dev_->createTexture(td);
    };
    white_ = tex1x1(0xffffffffu, "white");
    black_ = tex1x1(0xff000000u, "black");
    flatNormal_ = tex1x1(0xffff8080u, "flat normal");
    jointData_.reserve(kJointFloats * 64);
    setInstanceLimit(0);
}

void Renderer3D::shutdownModels() {
    // Invalidate CPU staging tickets before any model GPU handles retire.
    gpuDraws_.gpuMaterialResources_.reset();
    gpuDraws_.gpuEncodedBatches_.clear();
    clearCpuMdiRollingHistory();
    cpuBatches_.clearLayouts();
    std::vector<gfx::DrawIndexedIndirectCommand>().swap(cpuBatches_.indirectCommandScratch_);
    if (cpuBatches_.indirectCommands_.valid()) dev_->destroyBuffer(cpuBatches_.indirectCommands_);
    cpuBatches_.indirectCommands_ = {};
    modelError_.clear();
    for (auto& [k, p] : pipelines_.modelPipes_) dev_->destroyPipeline(p);
    for (auto& [k, s] : pipelines_.modelShaders_) if (s.shader.valid()) dev_->destroyShader(s.shader);
    pipelines_.pendingModelPipes_.clear(); pipelines_.pendingColorWarms_.clear(); pipelines_.failedColorWarms_.clear();
    pipelines_.modelPipes_.clear(); pipelines_.modelShaders_.clear();
    macro_.macroSurfaceRaySources_.reset();
    for (auto t : {white_, black_, flatNormal_})
        if(t.valid()) dev_->destroyTexture(t);
    white_=black_=flatNormal_={};
}

void Renderer3D::setInstanceLimit(uint32_t limit) {
    const auto maximum=dev_?uint32_t(std::clamp<size_t>(dev_->maxUniformBytes()/144,1,256)):32u;
    const auto next=limit?std::clamp(limit,1u,maximum):maximum;
    if(next==instanceLimit_)return;
    if(dev_)pipelines_.retirePrograms(*this);
    instanceLimit_=next;
}
void Renderer3D::setMaterialQuality(MaterialQuality q) {
    if(q==matQuality_)return;
    if(dev_)pipelines_.retirePrograms(*this);
    matQuality_=q;
}

// Only ordinary, rigid, single-sided alpha-blended dielectric sheets
// participate. Additive/coverage fringes/depth-after and conflicting PBR
// permutations keep the existing path without borrowing scene textures.
bool MacroSurfacePass::slabCandidate(const Renderer3D& r, const ModelItem& it)const {
    if(!r.dev_||!it.inView||!it.rigid||!it.model||!it.mat||!it.prim||
       it.mat->alpha!=AlphaMode::Blend||it.mat->transparent||it.mat->doubleSided||
       it.mat->coverageFringe||it.mat->shading!=ShadingModel::Pbr||
       it.mat->metallic!=0.f||it.mat->shaderGraph||subsurfaceShaderActive(*it.mat)||
       r.matQuality_==MaterialQuality::Low||r.dev_->maxFragmentTextureSlots()<13||
       r.dynamicGiAtlas_.valid()||r.modelEnvironment_.valid()||r.reflectionProbesBound()||
       it.gi||it.joints>=0||it.baked||it.morph>=0||it.vertexOverride.valid()||
       it.displacedVertexSource||it.paletteMaterials||it.materialRole||it.shadowRole||
       it.gpuIndexed.valid()||it.gpuLodAvailable||it.lodThreshold<1.f||it.lodInvert||
       it.tint.w<.99f||it.dissolve>0.f||
       (it.flags&(kDrawTransparent|kDrawFadeDepth|kDrawActorReveal))||
       !macro::transmissionEnabled(it.mat->macro)||it.mat->normalTex<0||
       !resolvedMaterialTexture(*it.model,*it.mat,&Material::normalTex).valid())return false;
    ModelVirtualTextureBinding vt;
    return !r.resolveModelVirtualTexture(*it.model,*it.mat,vt);
}

} // namespace aiverse::render
