// Made by tools/fledge/shaders.py from map_distance.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::map_distance {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* source [[buffer(0)]], device int* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= (params.info.x * params.info.y)) {
        return;
    }
    out[i] = select(int(params.info.z), 0, source[i] != 0u);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device int* now [[buffer(0)]], device int* next [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    int width = int(params.info.x);
    int height = int(params.info.y);
    if (i >= (params.info.x * params.info.y)) {
        return;
    }
    int x = int(i) % width;
    int y = int(i) / width;
    int best = now[i];
    for (int ny = max(y - 1, 0), ny_end1 = min(y + 2, height); ny < ny_end1; ny++) {
        for (int nx = max(x - 1, 0), nx_end2 = min(x + 2, width); nx < nx_end2; nx++) {
            best = min(best, now[ny * width + nx] + 1);
        }
    }
    next[i] = best;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_source[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { int b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    Params params = b_params;
    uint i = id.x;
    if ((i >= (params.info.x * params.info.y))) {
        return;
    }
    uint _e17 = b_source[i];
    b_out[i] = ((_e17 != 0u) ? 0 : int(params.info.z));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { int b_now[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { int b_next[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    int best = 0;
    int ny = 0;
    int nx = 0;
    Params params = b_params;
    uint i = id_1.x;
    int width = int(params.info.x);
    int height = int(params.info.y);
    if ((i >= (params.info.x * params.info.y))) {
        return;
    }
    int _e16 = int(i);
    int x = (_e16 - width * (_e16 / width));
    int y = (int(i) / width);
    int _e22 = b_now[i];
    best = _e22;
    int ny_end1_ = min((y + 2), height);
    ny = max((y - 1), 0);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e59 = ny;
            ny = (_e59 + 1);
        }
        loop_init = false;
        int _e32 = ny;
        if ((_e32 < ny_end1_)) {
        } else {
            break;
        }
        {
            int nx_end2_ = min((x + 2), width);
            nx = max((x - 1), 0);
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e56 = nx;
                    nx = (_e56 + 1);
                }
                loop_init_1 = false;
                int _e42 = nx;
                if ((_e42 < nx_end2_)) {
                } else {
                    break;
                }
                {
                    int _e44 = best;
                    int _e46 = ny;
                    int _e48 = nx;
                    int _e51 = b_now[((_e46 * width) + _e48)];
                    best = min(_e44, (_e51 + 1));
                }
            }
        }
    }
    int _e63 = best;
    b_next[i] = _e63;
    return;
}

)")};

inline Kernel begin() {
    return {joined(kMetal, {0, 1, 2}),
            joined(kGlsl, {0, 1, 2, 3, 4}), 2};
}

inline Kernel relax() {
    return {joined(kMetal, {0, 1, 3}),
            joined(kGlsl, {0, 5, 6, 3, 7}), 2};
}

} // namespace nemi::compute::map_distance
