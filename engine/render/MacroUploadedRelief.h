// Checked CPU visibility source from the exact successful level-zero
// Model height upload. No native packet admission or shader parity claim.
// The caller owns the Model/Device lifetime and rechecks at publication.
#pragma once
#include "MacroReliefGpu.h"
#include "MacroRayReliefVisibility.h"
#include <optional>

namespace aiverse::render::macro {
inline bool uploadedMacroHeightCurrent(const gfx::Device& dev,const Image& im,
        const std::shared_ptr<const UploadedMacroHeightGeneration>& gen) {
    if(!gen||gen->device!=&dev||!dev.gpuHealthy()||!gen->texture.valid()||
       im.uploadedMacroHeightVisibility!=gen||im.tex!=gen->texture||
       runtimeGraphImage(im)||im.compressed||im.gpuCompressed||im.gpuNormalXY||
       im.importedLinearRadiance||im.proceduralLinearRadiance||im.virtualFallbackMaxDimension||
       im.virtualAlphaMask.valid()||im.alphaCoverageMipmaps||im.alphaCoverageThreshold||
       (im.borrowedTexture&&!im.textureLease)||!im.repeat||im.repeat!=gen->repeat||
       im.nearest!=gen->nearest||im.macroNormalRelief!=gen->derivation||
       im.width<2||im.height<2||im.width>int(kUploadedMacroHeightMaxSide)||
       im.height>int(kUploadedMacroHeightMaxSide)||gen->width!=uint32_t(im.width)||
       gen->height!=uint32_t(im.height))return false;
    const auto expected=im.macroNormalRelief?UploadedMacroHeightEncoding::SignedRG16:
        UploadedMacroHeightEncoding::RedUNorm8;
    if(gen->encoding!=expected||im.nearest!=bool(im.macroNormalRelief)||
       gen->channels.size()!=size_t(gen->width)*gen->height*(im.macroNormalRelief?2u:1u))return false;
    gfx::TextureInfo info{};
    return dev.textureInfo(im.tex,info)&&info.format==gfx::PixelFormat::RGBA8&&
        info.width==im.width&&info.height==im.height;
}

// Internal texel decoder for validated channel extents. Both the CPU tile
// adapter and the ALR2 packet certification compare the same values.
inline float uploadedMacroHeightTexel(const UploadedMacroHeightGeneration& gen,
        size_t index,float bound) noexcept {
    float h=0.f;
    if(gen.encoding==UploadedMacroHeightEncoding::SignedRG16){
        const int code=(int(gen.channels[index*2u])<<8)|int(gen.channels[index*2u+1]);
        h=float(std::clamp(code-32768,-32767,32767))*(bound/32767.f);
    }else h=(float(gen.channels[index])/255.f*2.f-1.f)*bound;
    return std::clamp(h,-bound,bound);
}

// Same physical encoding as macroHeightTexel, not the prequantized solver
// output. The continuous CPU reference needs a NormalHeightTile shape;
// flat placeholder normals are intentional: visibility/anchor sampling
// uses only the signed height, not authored shading normals.
inline std::shared_ptr<const NormalHeightTile> decodeUploadedMacroHeight(
        const UploadedMacroHeightGeneration& gen,const MaterialProfile& p) {
    const bool derived=gen.encoding==UploadedMacroHeightEncoding::SignedRG16;
    if(!heightReliefProfileEnabled(p)||
       (gen.encoding!=UploadedMacroHeightEncoding::RedUNorm8&&!derived)||
       derived==(p.mode==MaterialMode::NormalHeight)||
       derived!=bool(gen.derivation)||!gen.repeat||gen.nearest!=derived||
       gen.width<2||gen.height<2||gen.width>maxNormalTileSide||gen.height>maxNormalTileSide||
       gen.channels.size()!=size_t(gen.width)*gen.height*(derived?2u:1u))return {};
    if(derived&&(gen.derivation->tileMetresU!=p.tileMetresU||
       gen.derivation->tileMetresV!=p.tileMetresV||
       gen.derivation->maxDisplacementMetres!=p.maxDisplacementMetres))return {};
    NormalHeightTile tile;tile.width=gen.width;tile.height=gen.height;
    tile.explicitHeight=!derived;
    const size_t count=size_t(gen.width)*gen.height;
    tile.heights.resize(count);tile.normals.assign(count,float3{0,0,1});
    const float bound=p.maxDisplacementMetres;
    for(size_t i=0;i<count;++i)
        tile.heights[i]=uploadedMacroHeightTexel(gen,i,bound);
    return std::make_shared<const NormalHeightTile>(std::move(tile));
}

inline bool sameUploadedReliefProfile(const MaterialProfile& a,const MaterialProfile& b)noexcept{
    return a.mode==b.mode&&a.maxDetail==b.maxDetail&&a.tileMetresU==b.tileMetresU&&
        a.tileMetresV==b.tileMetresV&&a.maxDisplacementMetres==b.maxDisplacementMetres&&
        a.heightTex==b.heightTex&&a.grain==b.grain&&a.density==b.density;
}
struct CheckedUploadedMacroRelief {
    const Model* model=nullptr; // borrowed during the owner's synchronous capture
    uint64_t materialRevision=0;
    int heightSlot=-1,normalSlot=-1;
    gfx::TextureHandle normal{};
    float normalScale=1.f;
    float2 uvScale{1,1},uvOffset{};
    float uvRotation=0.f;
    std::weak_ptr<const std::vector<uint8_t>> normalPixels;
    std::shared_ptr<const UploadedMacroHeightGeneration> generation;
    RayReliefSource source;
    bool current(const gfx::Device& dev,const Model& m,const Material& mat)const {
        if(model!=&m||materialRevision!=m.materialRevision||
           mat.normalTex!=normalSlot||heightReliefImageIndex(mat)!=heightSlot||
           mat.normalScale!=normalScale||mat.uvScale.x!=uvScale.x||mat.uvScale.y!=uvScale.y||
           mat.uvOffset.x!=uvOffset.x||mat.uvOffset.y!=uvOffset.y||mat.uvRotation!=uvRotation||
           mat.alpha!=AlphaMode::Opaque||mat.transparent||mat.shaderGraph||
           mat.shading!=ShadingModel::Pbr||mat.coverageFringe||
           !validMaterialProfile(mat.macro)||!sameUploadedReliefProfile(source.material,mat.macro))return false;
        const auto* hi=resolveMaterialImageIndex(m,heightSlot);
        const auto* ni=resolveMaterialImage(m,mat,&Material::normalTex);
        if(!hi||!ni||ni->tex!=normal||!uploadedMacroHeightCurrent(dev,*hi,generation)||
           residentHeightReliefTexture(dev,m,mat)!=generation->texture)return false;
        if(generation->encoding==UploadedMacroHeightEncoding::SignedRG16&&
           !sameImagePixelGeneration(normalPixels,ni->sourcePixelGeneration))return false;
        const auto expected=analyticSurfaceEnabled(mat.macro)?RayReliefMode::Composite:RayReliefMode::Continuous;
        return source.mode==expected&&bool(source.tile);
    }
};

inline std::optional<CheckedUploadedMacroRelief> captureUploadedMacroRelief(
        const gfx::Device& dev,const Model& model,const Material& mat) {
    if(!heightReliefMaterialEnabled(mat)||mat.alpha!=AlphaMode::Opaque||mat.transparent||
       mat.shaderGraph||mat.shading!=ShadingModel::Pbr||mat.coverageFringe||
       !std::isfinite(mat.normalScale)||!std::isfinite(mat.uvRotation)||
       !std::isfinite(mat.uvScale.x)||!std::isfinite(mat.uvScale.y)||
       !std::isfinite(mat.uvOffset.x)||!std::isfinite(mat.uvOffset.y))return {};
    const int slot=heightReliefImageIndex(mat);
    const auto* hi=resolveMaterialImageIndex(model,slot);
    const auto* ni=resolveMaterialImage(model,mat,&Material::normalTex);
    if(!hi||!ni||!uploadedMacroHeightCurrent(dev,*hi,hi->uploadedMacroHeightVisibility)||
       residentHeightReliefTexture(dev,model,mat)!=hi->tex)return {};
    CheckedUploadedMacroRelief result;
    result.model=&model;result.materialRevision=model.materialRevision;
    result.heightSlot=slot;result.normalSlot=mat.normalTex;result.normal=ni->tex;
    result.normalScale=mat.normalScale;result.uvScale=mat.uvScale;result.uvOffset=mat.uvOffset;
    result.uvRotation=mat.uvRotation;result.normalPixels=ni->sourcePixelGeneration;
    result.generation=hi->uploadedMacroHeightVisibility;result.source.material=mat.macro;
    result.source.mode=analyticSurfaceEnabled(mat.macro)?RayReliefMode::Composite:RayReliefMode::Continuous;
    result.source.tile=decodeUploadedMacroHeight(*result.generation,mat.macro);
    if(!validRayReliefSource(result.source)||!result.current(dev,model,mat))return {};
    return result;
}
} // namespace aiverse::render::macro
