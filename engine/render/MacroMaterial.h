#pragma once
// Existing Model/Material owns image slots and procedural generation pins.
// This adapter is import/bake-time only; no texture readback or per-frame solve.
#include "Model.h"
#include "MacroNormal.h"
#include "Macro.h"
#include "MacroSurface.h"
#include "../data/Json.h"
#include <limits>
#include <span>

namespace nemi::render::macro {

// `aiverseMacro` of a glTF (engine/fledge/macro_profile.fdg). heightImage has already been resolved by the owning asset importer.
bool parseMaterialProfile(const Json& j, int heightImage, MaterialProfile& out, std::string* error = nullptr);

inline bool materialMacroEnabled(const Material& m) noexcept {
    return m.macro.mode!=MaterialMode::Off;
}

inline std::span<const uint8_t> macroImagePixels(const Image& image) noexcept {
    if(image.sharedRgba)return std::span<const uint8_t>(*image.sharedRgba);
    return std::span<const uint8_t>(image.rgba);
}

// Currently supports already-decoded periodic RGBA8 sources; procedural graph
// output pins are resolved through the Model owner. A material shader graph
// that changes the normal cannot yet be baked by this reference.
// Caller must run before CPU source eviction, not on the render thread.
inline bool prepareMaterialRelief(const Model& model,const Material& m,NormalHeightTile& out,
                                  std::string* error=nullptr,uint32_t maxIterations=256) {
    const auto fail=[&](const char* why){if(error)*error=why;return false;};
    if(!materialMacroEnabled(m)||!validMaterialProfile(m.macro))
        return fail("MACRO material disabled or invalid");
    if(m.alpha!=AlphaMode::Opaque||m.transparent||m.shading!=ShadingModel::Pbr||m.shaderGraph)
        return fail("MACRO reference requires a rigid opaque PBR material without a material shader graph");
    const auto* normal=resolveMaterialImage(model,m,&Material::normalTex);
    if(!normal||!normal->repeat||normal->width<2||normal->height<2)
        return fail("MACRO requires a resident CPU periodic normal image");
    NormalTileInput in;
    in.width=uint32_t(normal->width);in.height=uint32_t(normal->height);
    in.normalRgba=macroImagePixels(*normal);
    in.normalXY=normal->gpuNormalXY||
        (normal->compressed&&normal->compressed->format==BlockFormat::BC5);
    in.normalScale=m.normalScale;
    in.tileMetresU=m.macro.tileMetresU;in.tileMetresV=m.macro.tileMetresV;
    in.maxDisplacementMetres=m.macro.maxDisplacementMetres;in.maxIterations=maxIterations;
    if(m.macro.heightTex>=0){
        const auto* height=resolveMaterialImageIndex(model,m.macro.heightTex);
        if(!height||height->gpuNormalXY||!height->repeat||height->width!=normal->width||
           height->height!=normal->height)return fail("MACRO height map must match the normal tile");
        in.heightRgba=macroImagePixels(*height);
        if(in.heightRgba.empty())return fail("MACRO height CPU pixels unavailable");
    }
    return buildNormalHeightTile(in,out,error);
}

// The existing renderer remains responsible for base mesh selection.
// Limit only MACRO's reference tier; this does not authorize a draw.
inline ViewConfig materialViewConfig(const Material& material,ViewConfig view) {
    if(!materialMacroEnabled(material)||!validMaterialProfile(material.macro)) {
        view.maxDetail=DetailLevel::Base;
    } else if(uint8_t(view.maxDetail)>material.macro.maxDetail) {
        view.maxDetail=static_cast<DetailLevel>(material.macro.maxDetail);
    }
    return view;
}

} // namespace nemi::render::macro
