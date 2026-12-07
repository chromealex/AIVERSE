#pragma once
#include "engine/data/Json.h"

namespace aiverse::build {
// Any non-null block requires the real module, including malformed data:
// let the full parser report the original error rather than prune it.
inline bool progressionModuleUsed(const Json& rules) {
    return !rules["progression"].isNull();
}
// An authored, explicit non-computer seat list is the only safe proof
// available to the packager. Generated and implicit seats remain eligible.
inline bool builtinComputerModuleUsed(const Json& map) {
    if(!map.isObject()||!map["players"].isArray()||map["players"].size()==0||
       !map["generate"].isNull())return true;
    for(const auto& body:map["world"]["bodies"].items())
        if(!body["generate"].isNull())return true;
    for(const auto& seat:map["players"].items()){
        const auto controller=seat["controller"].str();
        if(controller!="human"&&controller!="empty")return true;
    }
    return false;
}
}
