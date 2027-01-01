#pragma once
// The texts of engine/render/shaders/macro_history.fdg for one variant.
#include "MacroSurfaceRayText.h"
#include "shaders/generated/macro_history.h"

namespace nemi::render::macro_history {

struct Variant {
    size_t uniformBytes = 0;
    const macro::SurfaceRayProgram *first = nullptr, *second = nullptr; // graphs that a pair of rays meets
    int faces = 0; // of the surface: 0 a plane, 2, 16, 128 in a picture
};
struct Texts { std::string vertex, fragment, metal; };

inline Texts texts(const Variant& v) {
    std::string defines = "#define NEMI_MACRO_ROWS " + std::to_string(v.uniformBytes / 16) + "\n";
    if (v.first) defines += "#define NEMI_MACRO_PAIR\n";
    if (v.second) defines += "#define NEMI_MACRO_DUAL\n";
    if (v.faces) defines += "#define NEMI_MACRO_FACES\n";
    if (v.faces == 16) defines += "#define NEMI_MACRO_LARGE\n";
    if (v.faces == 128) defines += "#define NEMI_MACRO_PAGED\n";
    Texts out{resolve::kVertex, defines + resolve::kFragment, *resolve::kMetal ? defines + resolve::kMetal : std::string()};
    if (!v.first) return out;
    for (const bool metal : {false, true}) {
        auto& text = metal ? out.metal : out.fragment;
        if (text.empty()) continue;
        const auto first = macro::surfaceRayText(*v.first, metal);
        const auto second = v.second ? macro::surfaceRayText(*v.second, metal) : macro::SurfaceRayText{};
        macro::placeSurfaceRay(text, first, v.second ? &second : nullptr);
    }
    return out;
}

// The pass that keeps the owners for the next frame.
inline Texts storing(size_t uniformBytes) {
    const std::string defines = "#define NEMI_MACRO_ROWS " + std::to_string(uniformBytes / 16) + "\n";
    return {store::kVertex, defines + store::kFragment, *store::kMetal ? defines + store::kMetal : std::string()};
}

} // namespace nemi::render::macro_history
