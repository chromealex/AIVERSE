#pragma once
// Material ownership of the optional analytical surface. Both ordinary baked
// chart generations must still match; a copied index or image name is not
// provenance. No device resources, readback or geometry ownership.
#include "MacroSurfaceRayProgram.h"
#include "MacroReliefGpu.h"

namespace aiverse::render::macro {
struct SurfaceRayBinding {
    const SurfaceRayProgram program;
    const std::string specialization;
    const std::weak_ptr<const std::vector<uint8_t>> heightPixels,normalPixels;
    const int side;
    SurfaceRayBinding(SurfaceRayProgram p,const Image& height,const Image& normal,int size)
        :program(std::move(p)),specialization(program.specializationKey()),
         heightPixels(height.sharedRgba),normalPixels(normal.sharedRgba),side(size){}
};

inline bool surfaceRayChartGeneration(const Image& image,
        const std::weak_ptr<const std::vector<uint8_t>>& expected,int side) noexcept {
    if(image.width!=side||image.height!=side||!image.repeat||image.nearest||
       image.compressed||image.gpuCompressed||image.gpuNormalXY||
       image.virtualFallbackMaxDimension>0||image.importedLinearRadiance||
       image.proceduralLinearRadiance||image.macroNormalRelief||runtimeGraphImage(image)||
       image.borrowedTexture||image.textureCache||image.textureLease||!image.textureKey.empty())
        return false;
    // The existing upload path stamps sourcePixelGeneration only for the
    // exact full-size uncompressed shared RGBA8 upload. Weak owner identity
    // remains comparable even after the decoded CPU bytes were released.
    if(image.tex.valid())return sameImagePixelGeneration(expected,image.sourcePixelGeneration);
    return image.sharedRgba&&image.sharedRgba->size()==size_t(side)*size_t(side)*4u&&
        sameImagePixelGeneration(expected,image.sharedRgba);
}

inline std::shared_ptr<const SurfaceRayBinding> surfaceRayMaterialBinding(
        const Model& model,const Material& m,const gfx::Device* device=nullptr) noexcept {
    const auto& b=m.macroSurfaceRay;
    if(!b||m.shading!=ShadingModel::Pbr||m.shaderGraph||
       m.alpha!=AlphaMode::Opaque||m.transparent||m.doubleSided||m.normalScale!=1.f||
       m.thinTransmission!=0.f||m.sssStrength!=0.f||
       m.macro.mode!=MaterialMode::NormalHeight||!validMaterialProfile(m.macro)||
       m.macro.maxDetail<2||m.macroDerivedHeightTex>=0||
       m.macro.tileMetresU!=b->program.metric().tileU||
       m.macro.tileMetresV!=b->program.metric().tileV||
       m.macro.maxDisplacementMetres!=b->program.metric().bound||
       b->side<8||b->side>int(maxNormalTileSide))return {};
    const auto* height=resolveMaterialImageIndex(model,m.macro.heightTex);
    const auto* normal=resolveMaterialImage(model,m,&Material::normalTex);
    if(model.hasPortableImageAlias()){
        // A live PortableSource proof is the only permitted borrowed chart.
        // Validate the actual source revision, device, VB and both copied
        // image descriptors before checking immutable source generations.
        const auto proof=model.portableImageAliasProof.lock();
        const auto* source=proof?proof->source(device):nullptr;
        if(!source||model.geometryRevision!=source->geometryRevision||
           model.materialRevision!=source->materialRevision||model.vb!=source->vb||!height||!normal)return {};
        const auto* h=resolveMaterialImageIndex(*source,m.macro.heightTex);
        const auto* n=resolveMaterialImage(*source,m,&Material::normalTex);
        if(!h||!n||!matchesPortableReliefImage(*height,*h)||!matchesPortableReliefImage(*normal,*n))return {};
        height=h;normal=n;
    }
    if(!height||!normal||height==normal||
       !surfaceRayChartGeneration(*height,b->heightPixels,b->side)||
       !surfaceRayChartGeneration(*normal,b->normalPixels,b->side))return {};
    return b;
}

inline std::shared_ptr<const SurfaceRayBinding> residentSurfaceRayBinding(
        const gfx::Device& dev,const Model& model,const Material& m) {
    auto b=surfaceRayMaterialBinding(model,m,&dev);
    if(!b||!residentHeightReliefTexture(dev,model,m).valid())return {};
    const auto* normal=resolveMaterialImage(model,m,&Material::normalTex);
    gfx::TextureInfo ni{};
    if(!normal||!dev.textureInfo(normal->tex,ni)||ni.format!=gfx::PixelFormat::RGBA8||
       ni.width!=b->side||ni.height!=b->side)return {};
    return b;
}
} // namespace aiverse::render::macro
