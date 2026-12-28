// Made by tools/fledge/shaders.py from fracture_cells.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::fracture_cells {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    int4 weight;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device int4* sites [[buffer(0)]], device uint* labels [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint side = params.info.x;
    if (i >= ((side * side) * side)) {
        return;
    }
    int3 p = int3(int(i % side), int((i / side) % side), int(i / (side * side))) * 32 + int3(16, 16, 16);
    uint best = uint(0);
    uint least = uint(4294967295u);
    for (int s = 0, s_end1 = int(params.info.y); s < s_end1; s++) {
        int3 d = (p - sites[s].xyz) * params.weight.xyz / 16;
        uint far = (uint(d.x * d.x) + uint(d.y * d.y)) + uint(d.z * d.z);
        if (far < least) {
            least = far;
            best = uint(s);
        }
    }
    labels[i] = best;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void touch_buf0(const device uint* labels, device atomic_uint* contacts, uint own, uint next, uint count) {
    uint other = labels[next];
    if (other != own) {
        atomic_fetch_add_explicit(&contacts[int((min(own, other) * count) + max(own, other))], 1u, memory_order_relaxed);
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* labels [[buffer(0)]], device atomic_uint* cells [[buffer(1)]], device atomic_uint* contacts [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint side = params.info.x;
    uint count = params.info.y;
    if (i >= ((side * side) * side)) {
        return;
    }
    uint x = i % side;
    uint y = (i / side) % side;
    uint z = i / (side * side);
    uint own = labels[i];
    uint c = own * 8u;
    atomic_fetch_add_explicit(&cells[int(c)], 1u, memory_order_relaxed);
    atomic_fetch_min_explicit(&cells[int(c + 1u)], x, memory_order_relaxed);
    atomic_fetch_min_explicit(&cells[int(c + 2u)], y, memory_order_relaxed);
    atomic_fetch_min_explicit(&cells[int(c + 3u)], z, memory_order_relaxed);
    atomic_fetch_max_explicit(&cells[int(c + 4u)], x, memory_order_relaxed);
    atomic_fetch_max_explicit(&cells[int(c + 5u)], y, memory_order_relaxed);
    atomic_fetch_max_explicit(&cells[int(c + 6u)], z, memory_order_relaxed);
    if (y == 0u) {
        atomic_fetch_max_explicit(&cells[int(c + 7u)], 1u, memory_order_relaxed);
    }
    if ((x + 1u) < side) {
        touch_buf0(labels, contacts, own, i + 1u, count);
    }
    if ((y + 1u) < side) {
        touch_buf0(labels, contacts, own, i + side, count);
    }
    if ((z + 1u) < side) {
        touch_buf0(labels, contacts, own, i + (side * side), count);
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    ivec4 weight;
};
layout(std430, binding = 0) readonly buffer Block0 { ivec4 b_sites[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_labels[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint best = 0u;
    uint least = 4294967295u;
    int s = 0;
    Params params = b_params;
    uint i = id.x;
    uint side = params.info.x;
    if ((i >= ((side * side) * side))) {
        return;
    }
    uint _e11 = (i / side);
    ivec3 p = ((ivec3(int((i - side * (i / side))), int((_e11 - side * (_e11 / side))), int((i / (side * side)))) * 32) + ivec3(16, 16, 16));
    int s_end1_ = int(params.info.y);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e67 = s;
            s = (_e67 + 1);
        }
        loop_init = false;
        int _e34 = s;
        if ((_e34 < s_end1_)) {
        } else {
            break;
        }
        {
            int _e37 = s;
            ivec4 _e39 = b_sites[_e37];
            ivec3 d = (((p - _e39.xyz) * params.weight.xyz) / ivec3(16));
            uint far = ((uint((d.x * d.x)) + uint((d.y * d.y))) + uint((d.z * d.z)));
            uint _e62 = least;
            if ((far < _e62)) {
                least = far;
                int _e64 = s;
                best = uint(_e64);
            }
        }
    }
    uint _e71 = best;
    b_labels[i] = _e71;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    ivec4 weight;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_labels[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_cells[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_contacts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void touch_buf0_(uint own, uint next, uint count) {
    uint other = b_labels[next];
    if ((other != own)) {
        uint _e15 = atomicAdd(b_contacts[int(((min(own, other) * count) + max(own, other)))], 1u);
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    Params params = b_params;
    uint i = id_1.x;
    uint side = params.info.x;
    uint count_1 = params.info.y;
    if ((i >= ((side * side) * side))) {
        return;
    }
    uint x = (i - side * (i / side));
    uint _e12 = (i / side);
    uint y = (_e12 - side * (_e12 / side));
    uint z = (i / (side * side));
    uint own_1 = b_labels[i];
    uint c = (own_1 * 8u);
    uint _e25 = atomicAdd(b_cells[int(c)], 1u);
    uint _e31 = atomicMin(b_cells[int((c + 1u))], x);
    uint _e37 = atomicMin(b_cells[int((c + 2u))], y);
    uint _e43 = atomicMin(b_cells[int((c + 3u))], z);
    uint _e49 = atomicMax(b_cells[int((c + 4u))], x);
    uint _e55 = atomicMax(b_cells[int((c + 5u))], y);
    uint _e61 = atomicMax(b_cells[int((c + 6u))], z);
    if ((y == 0u)) {
        uint _e70 = atomicMax(b_cells[int((c + 7u))], 1u);
    }
    if (((x + 1u) < side)) {
        touch_buf0_(own_1, (i + 1u), count_1);
    }
    if (((y + 1u) < side)) {
        touch_buf0_(own_1, (i + side), count_1);
    }
    if (((z + 1u) < side)) {
        touch_buf0_(own_1, (i + (side * side)), count_1);
        return;
    } else {
        return;
    }
}

)")};

inline Kernel label() {
    return {joined(kMetal, {0, 1, 2}),
            joined(kGlsl, {0, 1, 2, 3, 4}), 2};
}

inline Kernel measure() {
    return {joined(kMetal, {0, 1, 3, 4}),
            joined(kGlsl, {0, 5, 6, 7, 3, 8, 9}), 3};
}

} // namespace nemi::compute::fracture_cells
