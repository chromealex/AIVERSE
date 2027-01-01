// SpectraFX Stage 27: opt-in bounded GPU particle shaderGraph subset.
// It reuses render::graph::compile(), and never translates untrusted strings
// directly into shader source. Unsupported graphs retain the complete CPU FX.
#pragma once
#include "engine/gfx/MetalShaderSource.h"
#include "engine/render/graph/ShaderGraph.h"
#include "engine/data/Json.h"
#include <array>
#include <cstdint>
#include <string>

namespace nemi::spectra::gpu_material {

struct Material {
    render::graph::Program compiled;
    std::array<uint32_t,4> sources{0,1,3,3};
};

// Packed GPU vertex graphData source selector:
// 0 age, 1 lifetime, 2 Metal birth RNG (reserved until explicit routing opt-in),
// 3 zero, 4..11 custom attribute0..7, 12..19 instance param0..7.
// Compiles a graph for how particles look, if it is one that the graphics card can have (engine/fledge/graph_on_card.fdg).
bool compile(const Json& graph,const Json& inputs,Material& output,std::string& reason,bool allowBirthRandom=false);
} // namespace nemi::spectra::gpu_material
