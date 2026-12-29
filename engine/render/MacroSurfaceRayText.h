#pragma once
// Puts the graph of a surface into the shaders that use engine/render/shaders/macro_trace.fdg.
#include "MacroSurfaceRayProgram.h"
#include <stdexcept>
#include <string>

namespace nemi::render::macro {

// Puts the graph into a shader that uses macro_trace.fdg; `second` is that of a shader with two.
inline void placeSurfaceRay(std::string& shader, const SurfaceRayText& first, const SurfaceRayText* second = nullptr) {
    const auto fill = [&](const std::string& place, const char* which, const std::string SurfaceRayText::* part) {
        const auto at = shader.find(place);
        if (at == std::string::npos) throw std::logic_error("the shader has no place for the graph of a surface");
        shader.replace(at, place.size(), (second ? std::string("if(") + which + "==1){\n" + second->*part + "\n}\n" : std::string()) + first.*part);
    };
    fill("/*relief*/", "rl_graph", &SurfaceRayText::relief);
    fill("/*relief_limits*/", "rl_limits_of", &SurfaceRayText::limits);
    fill("/*relief_size*/", "rl_size_of", &SurfaceRayText::size);
}

} // namespace nemi::render::macro
