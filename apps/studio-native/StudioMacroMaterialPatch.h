#pragma once
// Studio edits a bounded, typed subset of the existing MACRO material
// block. The browser never supplies a runtime image index or raw path.
#include "engine/render/MacroMaterialAuthoring.h"
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string_view>

namespace aiverse::studio {
inline bool studioMacroField(std::string_view key) noexcept {
    for(auto allowed:{"mode","tileMetres","maxDetail","maxDisplacementMetres","density","heightTexture",
            "grain.seed","grain.cellMetres","grain.minDiameter","grain.maxDiameter","grain.maxHeight","grain.minAspect","grain.layoutVersion","grain.microShadowStrength",
            "appearance.strength","appearance.chroma","appearance.firstScaleMetres","appearance.minScaleMetres",
            "appearance.persistence","appearance.maxOctaves","appearance.grainMix","appearance.grainTint","appearance.pattern","appearance.roughnessVariation","appearance.anisotropy","appearance.dielectricIor","appearance.diffuseCoupling",
            "transmission.strength","transmission.ior","transmission.thicknessMetres","transmission.absorptionR","transmission.absorptionG","transmission.absorptionB",
            "coating.kind","coating.coverage","coating.thicknessMetres","coating.scaleMetres"})
        if(key==allowed)return true;
    return false;
}
inline Json studioMacroMetricPair(const Json& value){
    if(!value.isString())throw std::runtime_error("MACRO tileMetres requires 'u,v' in metres");
    std::istringstream input(value.str());input.imbue(std::locale::classic());
    double u=0,v=0;char comma=0;
    if(!(input>>u)||!(input>>comma)||comma!=','||!(input>>v))
        throw std::runtime_error("MACRO tileMetres requires two numbers");
    input>>std::ws;
    if(!input.eof()||!std::isfinite(u)||!std::isfinite(v)||
       u<1e-5||u>1e4||v<1e-5||v>1e4)
        throw std::runtime_error("MACRO tileMetres components must be 0.00001..10000 metres");
    Json tile=Json::array();tile.push(Json::number(u,12));tile.push(Json::number(v,12));
    return tile;
}

// Patch contains only flat aiverseMacro.<field> keys stripped of their
// prefix by the session. Validate the final block once, not intermediate
// values: coupled diameter/scale changes and mode + height selection
// must be possible in one existing material transaction.
template<class ResolveTexture>
Json mergeStudioMacroPatch(const Json& current,const Json& patch,ResolveTexture&& resolveTexture){
    if(!patch.isObject()||!patch.size()||patch.size()>37)
        throw std::runtime_error("Invalid MACRO patch");
    Json next=current;
    if(current.isNull())next=Json::parse(R"({"version":1,"mode":"off","tileMetres":[1,1]})");
    else if(!current.isObject())throw std::runtime_error("Invalid existing MACRO block");
    if(!next["version"].isNumber()||next["version"].toDouble()!=1.0)
        throw std::runtime_error("Unsupported existing MACRO version");
    bool explicitHeight=false;
    for(const auto& [key,value]:patch.members()){
        if(!studioMacroField(key))throw std::runtime_error("Unsupported MACRO field: "+key);
        if(key=="tileMetres"){next.set(key,studioMacroMetricPair(value));continue;}
        if(key=="heightTexture"){
            explicitHeight=true;
            if(!value.isString())throw std::runtime_error("MACRO height texture requires an asset GUID");
            if(value.str().empty()){next.erase(key);continue;}
            Json resolved=resolveTexture(value);
            if(!resolved.isString()||!render::macro::validMacroLibraryTexturePath(resolved.str()))
                throw std::runtime_error("MACRO height texture not available");
            next.set(key,std::move(resolved));continue;
        }
        if(key=="mode"||key=="grain.seed"||key=="appearance.pattern"||key=="coating.kind"){
            if(!value.isString()||value.str().size()>32)
                throw std::runtime_error("Invalid MACRO text: "+key);
        }else if(!value.isNumber()||!std::isfinite(value.toDouble()))
            throw std::runtime_error("Invalid MACRO number: "+key);
        const auto dot=key.find('.');
        if(dot==std::string::npos)next.set(key,value);
        else{
            const std::string group=key.substr(0,dot);
            Json nested=next[group];
            if(nested.isNull())nested=Json::object();
            if(!nested.isObject())throw std::runtime_error("Invalid existing MACRO "+group);
            nested.set(key.substr(dot+1),value);next.set(group,std::move(nested));
        }
    }
    const auto mode=next.getStr("mode","normal");
    if((mode=="normal"||mode=="granular")&&next.has("heightTexture")){
        // Switching away from height mode may discard its old binding.
        // Never silently ignore an explicitly submitted incompatible map.
        if(explicitHeight||!patch.has("mode"))throw std::runtime_error("MACRO heightTexture requires normalHeight mode");
        next.erase("heightTexture");
    }
    // Existing minimal disabled blocks are valid. Seed default metric
    // extent only for an explicit enable from off, as shown in Studio.
    if(!next.has("tileMetres")&&current.getStr("mode")=="off"&&patch.has("mode")){
        next.set("tileMetres",Json::parse("[1,1]"));
    }
    render::macro::MaterialProfile profile;std::string error;
    if(!render::macro::validateLibraryMacroProfile(next,profile,&error))
        throw std::runtime_error(error);
    return next;
}

// Browser JSON numbers cannot carry uint64 seeds losslessly. Keep the
// native decimal literal as text in the read-only UI payload; disk data
// and imported material values are unchanged until an explicit save.
inline Json studioMacroLibraryForBrowser(Json library){
    if(!library.isObject())return library;
    for(auto& [name,material]:library.membersMut()){
        (void)name;
        auto* macro=material.find("aiverseMacro");
        auto* grain=macro?macro->find("grain"):nullptr;
        auto* seed=grain?grain->find("seed"):nullptr;
        if(seed&&seed->isNumber())*seed=Json::string(seed->numberLiteral());
    }
    return library;
}
} // namespace aiverse::studio
