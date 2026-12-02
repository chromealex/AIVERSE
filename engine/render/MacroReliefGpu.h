#pragma once
// Existing Model-owned height resource admission. No GPU allocation or readback.
#include "MacroAnalytic.h"
#include "MacroNormal.h"
#include "Model.h"

namespace aiverse::render::macro {

constexpr int heightReliefTextureSlot=13;
constexpr int heightReliefTextureSlots=14;
constexpr uint32_t heightReliefMaxCells=64;

inline bool heightReliefMaterialEnabled(const Material& m) noexcept {
    return heightReliefProfileEnabled(m.macro)&&
        (m.macro.heightTex>=0||m.macroDerivedHeightTex>=0);
}
inline bool fusedMacroMaterialEnabled(const Material& m) noexcept {
    return appearanceEnabled(m.macro)||analyticSurfaceEnabled(m.macro)||heightReliefMaterialEnabled(m);
}
inline int heightReliefImageIndex(const Material& m) noexcept {
    return m.macro.heightTex>=0?m.macro.heightTex:m.macroDerivedHeightTex;
}

// Match the exact descriptor copied by PortableSource. A borrowed handle
// by itself (even a numerically identical live handle) proves nothing.
inline bool matchesPortableReliefImage(const Image& alias,const Image& owner) noexcept {
    return alias.borrowedTexture&&alias.tex==owner.tex&&alias.width==owner.width&&
        alias.height==owner.height&&alias.repeat==owner.repeat&&alias.nearest==owner.nearest&&
        alias.gpuCompressed==owner.gpuCompressed&&alias.gpuNormalXY==owner.gpuNormalXY&&
        alias.virtualFallbackMaxDimension==owner.virtualFallbackMaxDimension&&
        alias.importedLinearRadiance==owner.importedLinearRadiance&&
        alias.proceduralLinearRadiance==owner.proceduralLinearRadiance&&
        runtimeGraphImage(alias)==runtimeGraphImage(owner)&&
        alias.textureLease==owner.textureLease&&alias.macroNormalRelief==owner.macroNormalRelief&&
        !alias.sourcePixelGeneration.owner_before(owner.sourcePixelGeneration)&&
        !owner.sourcePixelGeneration.owner_before(alias.sourcePixelGeneration);
}

// Height and normal must describe the same periodic, full-resolution chart.
// A cache-borrowed texture has a lease; an arbitrary borrowed handle is not
// sufficient proof that its contents match the Image metadata.
inline gfx::TextureHandle resolvedHeightReliefTexture(const Model& model,const Material& m,
        const gfx::Device* device=nullptr) noexcept {
    if(!heightReliefMaterialEnabled(m))return {};
    const bool derived=m.macro.heightTex<0;
    const auto* normal=resolveMaterialImage(model,m,&Material::normalTex);
    const auto* height=resolveMaterialImageIndex(model,heightReliefImageIndex(m));
    if(model.hasPortableImageAlias()) {
        const auto proof=model.portableImageAliasProof.lock();
        const auto* source=proof?proof->source(device):nullptr;
        if(!source||model.geometryRevision!=source->geometryRevision||
           model.materialRevision!=source->materialRevision||!normal||!height)return {};
        const auto* originalNormal=resolveMaterialImage(*source,m,&Material::normalTex);
        const auto* originalHeight=resolveMaterialImageIndex(*source,heightReliefImageIndex(m));
        if(!originalNormal||!originalHeight||!matchesPortableReliefImage(*normal,*originalNormal)||
           !matchesPortableReliefImage(*height,*originalHeight))return {};
        // Apply the original ownership/format/physical-generation guards to
        // the actual source, never to an arbitrary borrowed alias descriptor.
        normal=originalNormal;height=originalHeight;
    }
    const int maxSide=(!derived && m.macro.mode==MaterialMode::NormalHeight)
        ? int(maxExplicitReliefTextureSide) : int(maxNormalTileSide);
    if(!normal||!height||!normal->tex.valid()||!height->tex.valid()||
       !normal->repeat||!height->repeat||height->nearest!=derived||
       normal->virtualFallbackMaxDimension>0||height->virtualFallbackMaxDimension>0||
       runtimeGraphImage(*normal)||runtimeGraphImage(*height)||normal->macroNormalRelief||
       bool(height->macroNormalRelief)!=derived||
       height->gpuNormalXY||height->gpuCompressed||height->importedLinearRadiance||
       height->proceduralLinearRadiance||
       (height->borrowedTexture&&!height->textureLease)||
       height->width<2||height->height<2||height->width>maxSide||
       height->height>maxSide||
       height->width!=normal->width||height->height!=normal->height)return {};
    if(derived&&(normal->nearest||normal->gpuCompressed||normal->gpuNormalXY||
       normal->importedLinearRadiance||normal->proceduralLinearRadiance||
       (normal->borrowedTexture&&!normal->textureLease)||
       !derivedMacroReliefMatches(*height,*normal,m)))return {};
    return height->tex;
}

// Metadata alone cannot prove the format of a native texture. The real
// Device must confirm the linear RGBA8 level-zero extent before tracing.
inline gfx::TextureHandle residentHeightReliefTexture(const gfx::Device& dev,
        const Model& model,const Material& m) {
    const auto height=resolvedHeightReliefTexture(model,m,&dev);
    if(!height.valid())return {};
    const auto* image=resolveMaterialImageIndex(model,heightReliefImageIndex(m));
    const auto* normal=resolveMaterialImage(model,m,&Material::normalTex);
    gfx::TextureInfo hi{},ni{};
    if(!image||!normal||!dev.textureInfo(height,hi)||!dev.textureInfo(normal->tex,ni)||
       hi.format!=gfx::PixelFormat::RGBA8||hi.width!=image->width||hi.height!=image->height||
       ni.width!=hi.width||ni.height!=hi.height||
       (m.macro.heightTex<0&&ni.format!=gfx::PixelFormat::RGBA8))return {};
    return height;
}

inline bool packHeightReliefGpu(const MaterialProfile& p,float3 towardCamera,
        bool orthographic,bool depthZeroToOne,AnalyticGpuParams& out) noexcept {
    if(!heightReliefProfileEnabled(p)||!std::isfinite(towardCamera.x)||
       !std::isfinite(towardCamera.y)||!std::isfinite(towardCamera.z)||
       std::abs(dot(towardCamera,towardCamera)-1.f)>1e-3f)return false;
    AnalyticGpuParams q;
    if(!packAppearanceGpu(p,0,q.appearance)){
        q.appearance.metric[0]=p.tileMetresU;q.appearance.metric[1]=p.tileMetresV;
        q.appearance.keys[2]=p.maxDetail;
        if(p.fineRelief.amplitudeMetres>0.f)q.appearance.keys[0]=appearanceSeed(p.grain.seed,0);
    }
    q.grain[0]=p.heightTex>=0?0.f:1.f; // signed RG16 vs authored red UNORM8
    q.grain[3]=p.maxDisplacementMetres;
    if(p.mode==MaterialMode::Granular&&p.grain.layoutVersion==10&&p.heightTex>=0)
        q.shape[3]=p.grain.cellMetres; // Same horizon and bounded travel as its full composite.
    // Explicit height-only path reuses its reserved rows; composite and
    // granular ABI remain unchanged. Zero preserves old material behavior.
    if(p.mode==MaterialMode::NormalHeight&&p.fineRelief!=FineReliefProfile{}){
        q.grain[1]=float(p.fineRelief.subdivisionsU);
        q.grain[2]=p.fineRelief.amplitudeMetres;
        q.shape[0]=float(p.fineRelief.subdivisionsV);
        q.shape[1]=p.fineRelief.twoSided?1.f:0.f;
    }
    q.shape[2]=depthZeroToOne?1.f:0.f;
    q.view[0]=towardCamera.x;q.view[1]=towardCamera.y;q.view[2]=towardCamera.z;
    q.view[3]=orthographic?1.f:0.f;
    out=q;return true;
}

inline bool packCompositeReliefGpu(const MaterialProfile& p,float3 towardCamera,
        bool orthographic,bool depthZeroToOne,AnalyticGpuParams& out) noexcept {
    AnalyticGpuParams q;
    if(!packAnalyticGpu(p,towardCamera,orthographic,depthZeroToOne,q))return false;
    // Both the substrate solver and grain anchors read this height source.
    // Its sign carries the encoding in the existing composite-only ABI.
    q.shape[3]=p.heightTex>=0?-p.maxDisplacementMetres:p.maxDisplacementMetres;
    out=q;return true;
}

} // namespace aiverse::render::macro
