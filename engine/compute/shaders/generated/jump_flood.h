// Made by tools/fledge/shaders.py from jump_flood.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::jump_flood {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 size_;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint none() {
    return uint(4294967295u);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* nearest [[buffer(0)]], constant Params& params [[buffer(8)]]) {
    if (id.x < params.size_.w) {
        nearest[id.x] = none();
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* seeds [[buffer(0)]], device atomic_uint* nearest [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint4 c = seeds[i];
    uint4 size_ = params.size_;
    if (((c.x < size_.x) && (c.y < size_.y)) && (c.z < size_.z)) {
        atomic_fetch_min_explicit(&nearest[int(c.x + (size_.x * (c.y + (size_.y * c.z))))], i, memory_order_relaxed);
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 cell(uint i, uint4 size_) {
    return int3(int(i % size_.x), int((i / size_.x) % size_.y), int(i / (size_.x * size_.y)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint far(int3 c, uint4 seed) {
    int3 d = c - int3(int3(seed.xyz));
    return (uint(d.x * d.x) + uint(d.y * d.y)) + uint(d.z * d.z);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* seeds [[buffer(0)]], const device uint* from [[buffer(1)]], device uint* to [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.size_.w) {
        return;
    }
    int3 size_ = int3(int3(params.size_.xyz));
    int3 c = cell(i, params.size_);
    int k = int(params.info.y);
    uint best = none();
    uint best_far = none();
    for (int z = 0, z_end1 = 3; z < z_end1; z++) {
        int qz = c.z + (z - 1) * k;
        if ((qz < 0) || (qz >= size_.z)) {
            continue;
        }
        for (int y = 0, y_end2 = 3; y < y_end2; y++) {
            int qy = c.y + (y - 1) * k;
            if ((qy < 0) || (qy >= size_.y)) {
                continue;
            }
            for (int x = 0, x_end3 = 3; x < x_end3; x++) {
                int qx = c.x + (x - 1) * k;
                if ((qx < 0) || (qx >= size_.x)) {
                    continue;
                }
                uint s = from[qx + size_.x * (qy + size_.y * qz)];
                if (s == none()) {
                    continue;
                }
                uint d = far(c, seeds[s]);
                if ((d < best_far) || ((d == best_far) && (s < best))) {
                    best = s;
                    best_far = d;
                }
            }
        }
    }
    to[i] = best;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* seeds [[buffer(0)]], const device uint* nearest [[buffer(1)]], device uint* squares [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.size_.w) {
        return;
    }
    uint s = nearest[i];
    uint d = none();
    if (s != none()) {
        d = far(cell(i, params.size_), seeds[s]);
    }
    squares[i] = d;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 size;
    uvec4 info;
};
layout(std430, binding = 0) buffer Block0 { uint b_nearest[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uint none() {
    return 4294967295u;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint _e5 = b_params.size.w;
    if ((id.x < _e5)) {
        uint _e10 = none();
        b_nearest[id.x] = _e10;
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 size;
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec4 b_seeds[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_nearest[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    Params params = b_params;
    uint i_1 = id_1.x;
    if ((i_1 >= params.info.x)) {
        return;
    }
    uvec4 c_1 = b_seeds[i_1];
    uvec4 size_1 = params.size;
    if ((((c_1.x < size_1.x) && (c_1.y < size_1.y)) && (c_1.z < size_1.z))) {
        uint _e34 = atomicMin(b_nearest[int((c_1.x + (size_1.x * (c_1.y + (size_1.y * c_1.z)))))], i_1);
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_from[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_to[]; };

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 cell(uint i, uvec4 size) {
    uint _e2 = size.x;
    uint _e6 = (i / size.x);
    uint _e7 = size.y;
    return ivec3(int((i - _e2 * (i / _e2))), int((_e6 - _e7 * (_e6 / _e7))), int((i / (size.x * size.y))));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint far(ivec3 c, uvec4 seed) {
    ivec3 d_1 = (c - ivec3(ivec3(seed.xyz)));
    return ((uint((d_1.x * d_1.x)) + uint((d_1.y * d_1.y))) + uint((d_1.z * d_1.z)));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    uint best = 0u;
    uint best_far = 0u;
    int z = 0;
    int y = 0;
    int x = 0;
    Params params = b_params;
    uint i_1 = id_2.x;
    if ((i_1 >= params.size.w)) {
        return;
    }
    ivec3 size_1 = ivec3(ivec3(params.size.xyz));
    ivec3 _e12 = cell(i_1, params.size);
    int k = int(params.info.y);
    uint _e16 = none();
    best = _e16;
    uint _e18 = none();
    best_far = _e18;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e98 = z;
            z = (_e98 + 1);
        }
        loop_init = false;
        int _e23 = z;
        if ((_e23 < 3)) {
        } else {
            break;
        }
        {
            int _e26 = z;
            int qz = (_e12.z + ((_e26 - 1) * k));
            if (((qz < 0) || (qz >= size_1.z))) {
                continue;
            }
            y = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e95 = y;
                    y = (_e95 + 1);
                }
                loop_init_1 = false;
                int _e39 = y;
                if ((_e39 < 3)) {
                } else {
                    break;
                }
                {
                    int _e42 = y;
                    int qy = (_e12.y + ((_e42 - 1) * k));
                    if (((qy < 0) || (qy >= size_1.y))) {
                        continue;
                    }
                    x = 0;
                    bool loop_init_2 = true;
                    while(true) {
                        if (!loop_init_2) {
                            int _e92 = x;
                            x = (_e92 + 1);
                        }
                        loop_init_2 = false;
                        int _e55 = x;
                        if ((_e55 < 3)) {
                        } else {
                            break;
                        }
                        {
                            int _e58 = x;
                            int qx = (_e12.x + ((_e58 - 1) * k));
                            if (((qx < 0) || (qx >= size_1.x))) {
                                continue;
                            }
                            uint s = b_from[(qx + (size_1.x * (qy + (size_1.y * qz))))];
                            uint _e77 = none();
                            if ((s == _e77)) {
                                continue;
                            }
                            uvec4 _e81 = b_seeds[s];
                            uint _e82 = far(_e12, _e81);
                            uint _e83 = best_far;
                            uint _e85 = best_far;
                            uint _e87 = best;
                            if (((_e82 < _e83) || ((_e82 == _e85) && (s < _e87)))) {
                                best = s;
                                best_far = _e82;
                            }
                        }
                    }
                }
            }
        }
    }
    uint _e102 = best;
    b_to[i_1] = _e102;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_nearest[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_squares[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    uint d = 0u;
    Params params = b_params;
    uint i_1 = id_3.x;
    if ((i_1 >= params.size.w)) {
        return;
    }
    uint s = b_nearest[i_1];
    uint _e10 = none();
    d = _e10;
    uint _e12 = none();
    if ((s != _e12)) {
        ivec3 _e15 = cell(i_1, params.size);
        uvec4 _e18 = b_seeds[s];
        uint _e19 = far(_e15, _e18);
        d = _e19;
    }
    uint _e22 = d;
    b_squares[i_1] = _e22;
    return;
}

)")};

inline Kernel clear() {
    return {joined(kMetal, {0, 1, 2, 3}),
            joined(kGlsl, {0, 1, 2, 3, 4}), 1};
}

inline Kernel plant() {
    return {joined(kMetal, {0, 1, 4}),
            joined(kGlsl, {0, 5, 6, 2, 7}), 2};
}

inline Kernel jump() {
    return {joined(kMetal, {0, 1, 5, 2, 6, 7}),
            joined(kGlsl, {0, 5, 8, 9, 2, 3, 10, 11, 12}), 3};
}

inline Kernel distances() {
    return {joined(kMetal, {0, 1, 2, 6, 5, 8}),
            joined(kGlsl, {0, 5, 13, 14, 2, 3, 10, 11, 15}), 3};
}

} // namespace nemi::compute::jump_flood
