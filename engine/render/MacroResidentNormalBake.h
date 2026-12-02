#pragma once
// Optional asset-authoring preparation for project-library MACRO profiles
// applied after the base Model has uploaded. Never read a GPU texture back,
// reload a file by name to guess its generation, or solve on a draw path.
#include "MacroNormalBake.h"
#include "ModelImageUploadTransaction.h"
#include <string_view>

namespace aiverse::render::macro {

inline bool residentNormalReliefRequested(const Material& m)noexcept{
    return (m.macro.mode==MaterialMode::Normal||m.macro.mode==MaterialMode::Granular)&&
        m.macro.heightTex<0&&m.macro.maxDetail>=2&&validMaterialProfile(m.macro)&&
        m.alpha==AlphaMode::Opaque&&!m.transparent&&m.shading==ShadingModel::Pbr&&
        !m.shaderGraph&&m.normalTex>=0&&std::isfinite(m.normalScale)&&std::abs(m.normalScale)<=16.f;
}

// The caller has explicitly authored this normal as the common periodic UV
// chart for the material. The actual texture must still be the original
// full-resolution linear RGBA8 source. Borrowed file-cache leases are OK;
// runtime graph/VT/compressed/HDR/unknown inputs are not.
inline bool residentNormalReliefSource(const Image& image,std::string_view authoredPath)noexcept{
    return !authoredPath.empty()&&image.name==authoredPath&&image.tex.valid()&&
        !runtimeGraphImage(image)&&!image.macroNormalRelief&&!image.compressed&&
        !image.gpuCompressed&&!image.gpuNormalXY&&!image.importedLinearRadiance&&
        !image.proceduralLinearRadiance&&!image.virtualFallbackMaxDimension&&
        !image.virtualAlphaMask.valid()&&!image.alphaCoverageMipmaps&&image.repeat&&!image.nearest&&
        (!image.borrowedTexture||bool(image.textureLease))&&
        image.width>=2&&image.height>=2&&image.width<=int(maxNormalTileSide)&&
        image.height<=int(maxNormalTileSide);
}

// Pure CPU construction from the exact uploaded pixel generation. If the
// bounded decode cache evicted those bytes, leave the original material
// fallback in place. A later decode of a filename is NOT equivalent.
inline bool makeResidentNormalReliefImage(const Image& normal,const Material& m,
        std::string_view authoredPath,Image& out,std::string* error=nullptr,
        uint32_t maxIterations=256){
    const auto fail=[&](const char* why){if(error)*error=why;return false;};
    if(!residentNormalReliefRequested(m)||!residentNormalReliefSource(normal,authoredPath))
        return fail("MACRO resident relief requires an explicit ordinary periodic normal source");
    const auto pixels=normal.sourcePixelGeneration.lock();
    const size_t count=size_t(normal.width)*size_t(normal.height);
    if(!pixels||pixels->size()!=count*4)
        return fail("MACRO original uploaded normal generation is no longer CPU resident");
    NormalTileInput in;
    in.width=uint32_t(normal.width);in.height=uint32_t(normal.height);
    in.normalRgba=std::span<const uint8_t>(*pixels);in.normalScale=m.normalScale;
    in.tileMetresU=m.macro.tileMetresU;in.tileMetresV=m.macro.tileMetresV;
    in.maxDisplacementMetres=m.macro.maxDisplacementMetres;in.maxIterations=maxIterations;
    NormalHeightTile tile;
    if(!buildNormalHeightTile(in,tile,error))return false;
    Image image;image.width=normal.width;image.height=normal.height;
    image.repeat=true;image.nearest=true;image.preserveAlphaCoverage=false;
    image.macroNormalRelief=std::make_shared<const MacroNormalReliefSource>(MacroNormalReliefSource{
        normal.sourcePixelGeneration,m.normalScale,m.macro.tileMetresU,m.macro.tileMetresV,m.macro.maxDisplacementMetres});
    image.rgba.resize(count*4);
    for(size_t i=0;i<count;++i){
        const auto code=encodeDerivedRelief(tile.heights[i],m.macro.maxDisplacementMetres);
        image.rgba[i*4]=uint8_t(code>>8);image.rgba[i*4+1]=uint8_t(code&255);
        image.rgba[i*4+2]=0;image.rgba[i*4+3]=255;
    }
    out=std::move(image);if(error)error->clear();return true;
}

// The outer authoring transaction owns all GPU uploads and publishes the
// returned index only on commit. Reuse an existing exact chart (even if
// its original CPU bytes have since expired). Never retain pointers into
// the transaction's vectors across a staging call. Combined resident +
// pending derived images share the same import-time caps.
inline bool stageResidentNormalRelief(gfx::Device& dev,ModelImageUploadTransaction& transaction,
        Model& model,Material& material,std::string_view authoredPath,std::string* error=nullptr,
        bool retainHeightVisibility=false){
    const auto fail=[&](const char* why){if(error)*error=why;return false;};
    if(!dev.gpuHealthy()||!residentNormalReliefRequested(material))
        return fail("MACRO resident relief is not eligible");
    const auto pending=transaction.pendingImageReferences();
    const Image* normal=nullptr;
    const auto slot=size_t(material.normalTex);
    if(slot<model.images.size())normal=&model.images[slot];
    for(const auto& entry:pending)
        if(entry.model==&model&&entry.appendIndex==slot)normal=entry.staged;
    const auto exactTexture=[&](const Image& image){
        gfx::TextureInfo info{};
        return image.tex.valid()&&dev.textureInfo(image.tex,info)&&
            info.format==gfx::PixelFormat::RGBA8&&info.width==image.width&&info.height==image.height;
    };
    if(!normal||!residentNormalReliefSource(*normal,authoredPath)||!exactTexture(*normal))
        return fail("MACRO resident normal does not match the authored full-size RGBA8 chart");
    uint64_t texels=0;uint32_t images=0;
    int match=-1;
    const auto inspect=[&](const Image& image,size_t index){
        if(!image.macroNormalRelief)return;
        if(images<maxDerivedReliefImages)++images;
        if(image.width>0&&image.height>0){
            const auto count=uint64_t(image.width)*uint64_t(image.height);
            texels+=std::min(count,maxDerivedReliefTexels-texels);
        }
        if(match<0&&index<size_t(std::numeric_limits<int>::max())&&image.repeat&&image.nearest&&
           derivedMacroReliefMatches(image,*normal,material)&&exactTexture(image))match=int(index);
    };
    for(size_t i=0;i<model.images.size();++i)inspect(model.images[i],i);
    for(const auto& entry:pending)if(entry.model==&model&&entry.staged)
        inspect(*entry.staged,entry.appendIndex);
    if(match>=0){
        if(retainHeightVisibility){
            const Image* matched=nullptr;
            if(size_t(match)<model.images.size())matched=&model.images[size_t(match)];
            for(const auto& entry:pending)if(entry.model==&model&&entry.appendIndex==size_t(match))matched=entry.staged;
            // Do not retrofit a receipt to an already uploaded texture.
            if(!matched||!matched->uploadedMacroHeightVisibility||
               matched->uploadedMacroHeightVisibility->device!=&dev||
               matched->uploadedMacroHeightVisibility->texture!=matched->tex)
                return fail("MACRO existing relief has no retained upload generation");
        }
        material.macroDerivedHeightTex=match;if(error)error->clear();return true;
    }
    const uint64_t count=uint64_t(normal->width)*uint64_t(normal->height);
    if(images>=maxDerivedReliefImages||count>maxDerivedReliefTexels-texels)
        return fail("MACRO resident derived relief budget exhausted");
    Image image;
    if(!makeResidentNormalReliefImage(*normal,material,authoredPath,image,error))return false;
    image.retainMacroHeightVisibility=retainHeightVisibility;
    const int index=transaction.stage(model,std::move(image),true);
    if(index<0)return fail("MACRO optional derived texture upload failed");
    material.macroDerivedHeightTex=index;if(error)error->clear();return true;
}

} // namespace aiverse::render::macro
