#pragma once
#include "engine/data/Json.h"
#include <stdexcept>
#include <string>

namespace nemi::build {
inline std::string webExceptionCmakeVars(const Json& game) {
    const auto& web=game["packaging"]["targets"]["web"];
    if(!web.has("exceptions"))return " -DNEMI_WEB_EXCEPTIONS=off";
    const auto& setting=web["exceptions"];
    if(!setting.isString()||(setting.str()!="off"&&setting.str()!="wasm"))
        throw std::runtime_error("packaging.targets.web.exceptions: expected off or wasm");
    return " -DNEMI_WEB_EXCEPTIONS="+setting.str();
}
}
