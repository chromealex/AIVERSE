#pragma once
// The texts of one program of a drawing shader with many of them, that tools/fledge/shaders.py made from a .fdg file of this directory.
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"
#include <string>

namespace nemi::render {

struct Program {
    std::string vertex, fragment; // GLSL for gfx::ShaderDesc
    std::string metal;            // empty where the target has no Metal
};

} // namespace nemi::render
