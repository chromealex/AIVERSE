#pragma once
// CPU asset preparation only. NormalHeightTile is solved by the existing
// MacroNormal owner; derived pixels enter the ordinary Model image lifetime.
#include "MacroMaterial.h"
#include <limits>
#include <memory>

namespace aiverse::render::macro {

constexpr uint32_t maxDerivedReliefImages=32;
constexpr uint64_t maxDerivedReliefTexels=1024ull*1024ull;

// Signed 16-bit code carried in the RG channels of linear RGBA8. The
// midpoint is exact zero; the unused code 0 is clamped by the decoder.
inline uint16_t encodeDerivedRelief(float metres,float bound) noexcept {
    if(!std::isfinite(metres)||!std::isfinite(bound)||!(bound>0))return 32768;
    const double n=std::clamp(double(metres)/bound,-1.0,1.0);
    return uint16_t(32768+std::lround(n*32767.0));
}
inline float decodeDerivedRelief(uint8_t r,uint8_t g,float bound) noexcept {
    const int code=(int(r)<<8)|int(g);
    return float(std::clamp(code-32768,-32767,32767))*(bound/32767.f);
}
inline bool derivedReliefMatches(const Image& height,const Image& normal,const Material& m) noexcept {
    const auto& source=height.macroNormalRelief;
    return source&&sameImagePixelGeneration(source->pixels,normal.sourcePixelGeneration)&&
        source->normalScale==m.normalScale&&source->tileMetresU==m.macro.tileMetresU&&
        source->tileMetresV==m.macro.tileMetresV&&source->maxDisplacementMetres==m.macro.maxDisplacementMetres&&
        height.width==normal.width&&height.height==normal.height;
}

// Call only before GPU upload on an unpublished CPU model. Reuse an identical
// chart within this Model, never synthesize textures in a draw or read back GPU
// data. A failed bake leaves ordinary PBR/appearance rendering available.
inline bool prepareNormalReliefImage(Model& model,Material& m,std::string* error=nullptr,
                                     uint32_t maxIterations=256) {
    const auto fail=[&](const char* why){m.macroDerivedHeightTex=-1;if(error)*error=why;return false;};
    if(m.macro.mode!=MaterialMode::Normal||m.macro.maxDetail<2||!validMaterialProfile(m.macro))
        return fail("MACRO derived relief requires normal mode and Macro2/3");
    if(m.alpha!=AlphaMode::Opaque||m.transparent||m.shading!=ShadingModel::Pbr||m.shaderGraph||
       m.normalTex<0||size_t(m.normalTex)>=model.images.size())
        return fail("MACRO derived relief requires ordinary opaque PBR normal source");
    auto& normal=model.images[size_t(m.normalTex)];
    if(normal.tex.valid()||normal.borrowedTexture||runtimeGraphImage(normal)||normal.macroNormalRelief||
       normal.compressed||normal.gpuCompressed||normal.gpuNormalXY||normal.importedLinearRadiance||
       normal.proceduralLinearRadiance||normal.virtualFallbackMaxDimension>0||!normal.repeat||normal.nearest||
       normal.width<2||normal.height<2||normal.width>int(maxNormalTileSide)||normal.height>int(maxNormalTileSide))
        return fail("MACRO derived relief needs unpublished periodic uncompressed normal pixels");
    const uint64_t count=uint64_t(normal.width)*uint64_t(normal.height);
    if(macroImagePixels(normal).size()!=count*4)
        return fail("MACRO normal pixels unavailable for bake");
    if(!normal.sharedRgba)
        normal.sharedRgba=std::make_shared<const std::vector<uint8_t>>(std::move(normal.rgba));
    normal.sourcePixelGeneration=normal.sharedRgba;
    uint64_t usedTexels=0;uint32_t usedImages=0;
    for(size_t i=0;i<model.images.size();++i){
        const auto& image=model.images[i];
        if(!image.macroNormalRelief)continue;
        if(derivedReliefMatches(image,normal,m)&&!image.tex.valid()&&
           macroImagePixels(image).size()==count*4){
            m.macroDerivedHeightTex=int(i);if(error)error->clear();return true;
        }
        ++usedImages;
        if(image.width>0&&image.height>0)usedTexels+=uint64_t(image.width)*uint64_t(image.height);
    }
    if(usedImages>=maxDerivedReliefImages||usedTexels>maxDerivedReliefTexels-count||
       model.images.size()>=size_t(std::numeric_limits<int>::max()))
        return fail("MACRO model derived relief budget exhausted");
    NormalHeightTile tile;std::string reason;
    if(!prepareMaterialRelief(model,m,tile,&reason,maxIterations)){
        m.macroDerivedHeightTex=-1;if(error)*error=std::move(reason);return false;
    }
    Image image;image.name="#macro-normal-relief/"+std::to_string(model.images.size());
    image.width=normal.width;image.height=normal.height;
    image.repeat=true;image.nearest=true;image.preserveAlphaCoverage=false;
    image.macroNormalRelief=std::make_shared<const MacroNormalReliefSource>(MacroNormalReliefSource{
        normal.sourcePixelGeneration,m.normalScale,m.macro.tileMetresU,m.macro.tileMetresV,m.macro.maxDisplacementMetres});
    image.rgba.resize(size_t(count)*4);
    for(size_t i=0;i<size_t(count);++i){
        const uint16_t code=encodeDerivedRelief(tile.heights[i],m.macro.maxDisplacementMetres);
        image.rgba[i*4]=uint8_t(code>>8);image.rgba[i*4+1]=uint8_t(code&255);
        image.rgba[i*4+2]=0;image.rgba[i*4+3]=255;
    }
    const int index=int(model.images.size());
    model.images.push_back(std::move(image));
    m.macroDerivedHeightTex=index;
    model.markMaterialChanged();
    if(error)error->clear();return true;
}

} // namespace aiverse::render::macro
