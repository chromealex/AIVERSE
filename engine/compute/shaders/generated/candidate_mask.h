// Made by tools/fledge/shaders.py from candidate_mask.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::candidate_mask {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* seen [[buffer(0)]], const device uint* counters [[buffer(1)]], device atomic_uint* mask [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint count = params.info.x;
    if (i >= count) {
        return;
    }
    uint produced = counters[0];
    if (((counters[2] != 0u) || (produced > count)) || (counters[1] > produced)) {
        if (i == 0u) {
            atomic_fetch_or_explicit(&mask[0], uint(1), memory_order_relaxed);
        }
        return;
    }
    if (i >= produced) {
        return;
    }
    uint box = seen[i];
    if (box >= count) {
        atomic_fetch_or_explicit(&mask[0], uint(1), memory_order_relaxed);
        return;
    }
    if (atomic_exchange_explicit(&mask[int(box + 1u)], uint(1), memory_order_relaxed) != 0u) {
        atomic_fetch_or_explicit(&mask[0], uint(1), memory_order_relaxed);
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_seen[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_counters[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_mask[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    bool local = false;
    uint i = id.x;
    uint count = b_params.info.x;
    if ((i >= count)) {
        return;
    }
    uint produced = b_counters[0];
    uint _e12 = b_counters[2];
    if (!(((_e12 != 0u) || (produced > count)))) {
        uint _e22 = b_counters[1];
        local = (_e22 > produced);
    } else {
        local = true;
    }
    bool _e25 = local;
    if (_e25) {
        if ((i == 0u)) {
            uint _e31 = atomicOr(b_mask[0], 1u);
        }
        return;
    }
    if ((i >= produced)) {
        return;
    }
    uint box = b_seen[i];
    if ((box >= count)) {
        uint _e40 = atomicOr(b_mask[0], 1u);
        return;
    }
    uint _e47 = atomicExchange(b_mask[int((box + 1u))], 1u);
    if ((_e47 != 0u)) {
        uint _e53 = atomicOr(b_mask[0], 1u);
        return;
    } else {
        return;
    }
}

)")};

inline Kernel mark() {
    return {joined(kMetal, {0, 1, 2}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5}), 3};
}

} // namespace nemi::compute::candidate_mask
