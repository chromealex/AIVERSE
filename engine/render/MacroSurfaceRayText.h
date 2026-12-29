#pragma once
// The graph of a surface as the lines of three functions of engine/render/shaders/macro_trace.fdg: `relief`, `relief_limits`, `relief_size`.
// The graph is that of a person, so its lines are made at run time from the checked program, never from a text that somebody wrote.
#include "MacroSurfaceRayProgram.h"
#include "graph/TextureGraphGpu.h"
#include <algorithm>
#include <stdexcept>
#include <string>

namespace nemi::render::macro {

struct SurfaceRayText {
    std::string relief, limits, size;
    size_t bytes() const noexcept { return relief.size() + limits.size() + size.size(); }
};

inline SurfaceRayText surfaceRayText(const SurfaceRayProgram& p, bool metal) {
    using texture_graph::gpu::literal;
    const std::string v2 = metal ? "float2" : "vec2", v4 = metal ? "float4" : "vec4";
    SurfaceRayText out;
    for (size_t i = 0; i < p.instructions().size(); ++i) {
        const auto& n = p.instructions()[i];
        const auto slot = [&](size_t k) { return "rl" + std::to_string(n.inputs[k]); };
        const auto a = slot(0), b = slot(1), c = slot(2);
        std::string value, error, pair; // the height, how much it may differ
        switch (n.op) {
            case SurfaceRayOp::Morph: {
                const auto& m = n.morph;
                const float feature = 2.f * m.width * std::min(m.tileU / float(m.periodU), m.tileV / float(m.periodV));
                pair = "relief_morph(rl_uv,rl_radius,rl_footprint," + std::to_string(m.kind) + "," + std::to_string(m.periodU) + "," +
                       std::to_string(m.periodV) + "," + literal(m.width) + "," + literal(m.jitter) + "," + literal(m.density) + "," +
                       std::to_string(m.seed) + "u," + (m.alongU ? "true" : "false") + "," + literal(feature) + ")";
                break;
            }
            case SurfaceRayOp::Constant: value = literal(n.a); error = "0.0f"; break;
            case SurfaceRayOp::Height: value = "0.5f+" + a + ".x*" + literal(n.a); error = a + ".y*" + literal(std::abs(n.a)); break;
            case SurfaceRayOp::Layer: value = a + ".x+" + b + ".x-0.5f"; error = a + ".y+" + b + ".y"; break;
            case SurfaceRayOp::Add: value = a + ".x+" + b + ".x"; error = a + ".y+" + b + ".y"; break;
            case SurfaceRayOp::Subtract: value = a + ".x-" + b + ".x"; error = a + ".y+" + b + ".y"; break;
            case SurfaceRayOp::Multiply: value = a + ".x*" + b + ".x"; error = a + ".y+" + b + ".y"; break;
            case SurfaceRayOp::Min: value = "min(" + a + ".x," + b + ".x)"; error = "max(" + a + ".y," + b + ".y)"; break;
            case SurfaceRayOp::Max: value = "max(" + a + ".x," + b + ".x)"; error = "max(" + a + ".y," + b + ".y)"; break;
            case SurfaceRayOp::Invert: value = "1.0f-" + a + ".x"; error = a + ".y"; break;
            case SurfaceRayOp::Remap: value = literal(n.a) + "+" + literal(n.b) + "*" + a + ".x"; error = literal(std::abs(n.b)) + "*" + a + ".y"; break;
            case SurfaceRayOp::Blend: value = a + ".x+(" + b + ".x-" + a + ".x)*" + c + ".x"; error = "max(" + a + ".y," + b + ".y)+" + c + ".y"; break;
        }
        if (pair.empty()) pair = v2 + "(" + value + "," + error + ")";
        out.relief += v2 + " rl" + std::to_string(i) + "=clamp(" + pair + ",0.0f,1.0f);\n";
    }
    out.relief += "return rl" + std::to_string(p.output()) + ";";
    const auto& m = p.metric();
    out.limits = "return " + v4 + "(" + literal(m.bound) + "," + literal(p.minFeature()) + "," + literal(p.maxMorphFeature()) + "," + (p.farPositive() ? "1.0f" : "0.0f") + ");";
    out.size = "return " + v4 + "(" + literal(m.tileU) + "," + literal(m.tileV) + "," + std::to_string(p.periodU()) + ".0f," + std::to_string(p.periodV()) + ".0f);";
    return out;
}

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
