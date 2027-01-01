// Made by tools/fledge/shaders.py from depth_copy.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::depth_copy {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Square {
    uint4 side;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device float* copy [[buffer(0)]], texture2d<float> scene [[texture(0)]], constant Square& params [[buffer(8)]]) {
    uint side = params.side.x;
    if (id.x >= (side * side)) {
        return;
    }
    int2 whole = int2(int(scene.get_width()), int(scene.get_height()));
    int2 at = int2(int(id.x % side), int(id.x / side));
    int2 from = (at * 2 + 1) * whole / (int(side) * 2);
    copy[id.x] = scene.read(uint2(min(from, whole - int2(1)))).x;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Square {
    uvec4 side;
};
layout(std430, binding = 12) buffer Block0 { float b_copy[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_scene;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Square b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint side = b_params.side.x;
    if ((id.x >= (side * side))) {
        return;
    }
    ivec2 whole = ivec2(uvec2(textureSize(t_scene, 0).xy));
    uint _e11 = id.x;
    ivec2 at = ivec2(int((_e11 - side * (_e11 / side))), int((id.x / side)));
    ivec2 from = ((((at * 2) + ivec2(1)) * whole) / ivec2((int(side) * 2)));
    vec4 _e38 = texelFetch(t_scene, min(from, (whole - ivec2(1))), 0);
    b_copy[id.x] = _e38.x;
    return;
}

)")};

inline Kernel depthCopy() {
    return {joined(kMetal, {0, 1, 2}),
            joined(kGlsl, {0, 1, 2, 3, 4}), 1, 64, 1, 0, 1};
}

} // namespace nemi::compute::depth_copy
