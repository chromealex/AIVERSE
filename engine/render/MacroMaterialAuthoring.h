#pragma once
// Project material-library adapter for the same versioned MACRO profile as
// glTF extras. Here heightTexture is a project-relative image path, not a
// glTF textureInfo or a runtime image index. No GPU work or asset allocation.
#include "MacroMaterial.h"
#include <initializer_list>
#include <string_view>

namespace aiverse::render::macro {

inline bool validMacroLibraryTexturePath(std::string_view path) noexcept {
    if(path.empty()||path.size()>1024||path.front()=='/'||path.front()=='#')return false;
    for(unsigned char c:path)if(c<32||c==127||c=='\\'||c==':')return false;
    while(!path.empty()){
        const auto slash=path.find('/');
        const auto part=path.substr(0,slash);
        if(part.empty()||part=="."||part=="..")return false;
        if(slash==std::string_view::npos)return true;
        path.remove_prefix(slash+1);
        if(path.empty())return false;
    }
    return false;
}
inline bool macroLibraryKeys(const Json& block,std::initializer_list<std::string_view> allowed,
                             std::string* error){
    if(!block.isObject()){if(error)*error="MACRO parameter block must be an object";return false;}
    for(const auto& [key,value]:block.members()){
        (void)value;bool found=false;
        for(auto name:allowed)if(key==name){found=true;break;}
        if(!found){if(error)*error="unknown MACRO field: "+key;return false;}
    }
    return true;
}

// Pure validation before invoking the host's texture loader. Disabled
// profiles may keep dormant settings; validate those too, so enabling
// a saved profile cannot silently activate malformed authoring data.
// Off without metric fields is the canonical minimal disabled override.
inline bool validateLibraryMacroProfile(const Json& source,MaterialProfile& out,
                                        std::string* error=nullptr){
    if(!macroLibraryKeys(source,{"version","mode","tileMetres","maxDisplacementMetres",
            "maxDetail","density","grain","appearance","heightTexture","preset","transmission","coating"},error))return false;
    if(source.has("grain")&&!macroLibraryKeys(source["grain"],{"seed","cellMetres",
            "minDiameter","maxDiameter","maxHeight","minAspect","layoutVersion","microShadowStrength"},error))return false;
    if(source.has("appearance")&&!macroLibraryKeys(source["appearance"],{"strength",
            "chroma","firstScaleMetres","minScaleMetres","persistence","maxOctaves",
            "grainMix","grainTint","pattern","roughnessVariation","anisotropy","dielectricIor","diffuseCoupling"},error))return false;
    if(source.has("transmission")&&!macroLibraryKeys(source["transmission"],
            {"strength","ior","thicknessMetres","absorptionR","absorptionG","absorptionB"},error))return false;
    if(source.has("coating")&&!macroLibraryKeys(source["coating"],
            {"kind","coverage","thicknessMetres","scaleMetres"},error))return false;
    if(source.has("heightTexture")&&(!source["heightTexture"].isString()||
       !validMacroLibraryTexturePath(source["heightTexture"].str()))){
        if(error)*error="MACRO heightTexture requires a project-relative image path";
        return false;
    }
    const bool disabled=source["mode"].isString()&&source.getStr("mode")=="off";
    Json probe=source;
    if(disabled){
        probe.set("mode",Json::string(source.has("heightTexture")?"normalHeight":"normal"));
        if(!probe.has("tileMetres")){
            Json tile=Json::array();tile.push(Json::number(int64_t(1)));tile.push(Json::number(int64_t(1)));
            probe.set("tileMetres",std::move(tile));
        }
    }
    const bool height=probe.getStr("mode","normal")=="normalHeight";
    if(height&&!probe.has("heightTexture")){
        if(error)*error="MACRO normalHeight requires heightTexture";return false;
    }
    MaterialProfile profile;
    // Placeholder index is used ONLY for validation. Never publish it to
    // the renderer as a real texture reference.
    if(!parseMaterialProfile(probe,probe.has("heightTexture")?0:-1,profile,error))return false;
    if(disabled)profile=MaterialProfile{};
    else profile.heightTex=-1;
    out=profile;if(error)error->clear();return true;
}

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

} // namespace aiverse::render::macro
