#pragma once
// Project material-library adapter for the same versioned MACRO profile as
// glTF extras. Here heightTexture is a project-relative image path, not a
// glTF textureInfo or a runtime image index. No GPU work or asset allocation.
#include "MacroMaterial.h"
#include <string_view>

namespace nemi::render::macro {

bool validMacroLibraryTexturePath(std::string_view path) noexcept;
// Pure validation before invoking the host's texture loader; `heightTex` stays -1. A disabled profile is checked too.
bool validateLibraryMacroProfile(const Json& source, MaterialProfile& out, std::string* error = nullptr);

// A material override has no ownership of Model images. The caller's
// existing asset transaction resolves the authored path. Never rebake a
// GPU-resident normal or retain a stale derived height after an override.
template<class LoadTexture>
bool applyLibraryMacroProfile(Material& material,const Json& source,LoadTexture&& loadTexture,
                              std::string* error=nullptr){
    MaterialProfile profile;
    if(!validateLibraryMacroProfile(source,profile,error))return false;
    if(profile.mode!=MaterialMode::Off){
        if(material.normalTex<0){if(error)*error="MACRO requires a normal texture";return false;}
        if(source.has("heightTexture")){
            profile.heightTex=loadTexture(source.getStr("heightTexture"));
            if(profile.heightTex<0){if(error)*error="MACRO heightTexture unavailable";return false;}
        }
        if(!validMaterialProfile(profile)){if(error)*error="invalid resolved MACRO profile";return false;}
    }
    // An appearance/seed/density edit does not invalidate a derived chart
    // of identical metric. Its original source generation and normalScale
    // are still checked by residentHeightReliefTexture before GPU use.
    const auto derivedMode=[](MaterialMode mode){
        return mode==MaterialMode::Normal||mode==MaterialMode::Granular;
    };
    const bool retainDerived=profile.heightTex<0&&material.macro.heightTex<0&&derivedMode(material.macro.mode)&&derivedMode(profile.mode)&&
        profile.maxDetail>=2&&material.macro.tileMetresU==profile.tileMetresU&&
        material.macro.tileMetresV==profile.tileMetresV&&
        material.macro.maxDisplacementMetres==profile.maxDisplacementMetres;
    material.macro=profile;
    if(!retainDerived)material.macroDerivedHeightTex=-1;
    if(error)error->clear();
    return true;
}

} // namespace nemi::render::macro
