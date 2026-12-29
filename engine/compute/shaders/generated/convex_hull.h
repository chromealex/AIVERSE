// Made by tools/fledge/shaders.py from convex_hull.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::convex_hull {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int sign_of(S1_Wide a) {
    if (int(a.high) < 0) {
        return -1;
    }
    return select(0, 1, (a.low | a.high) != 0u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide op_add(S1_Wide a, S1_Wide b) {
    uint low = a.low + b.low;
    return S1_Wide{low, (a.high + b.high) + select(uint(0), uint(1), low < a.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide product_u32(uint a, uint b) {
    uint a0 = a & 65535u;
    uint a1 = a >> 16;
    uint b0 = b & 65535u;
    uint b1 = b >> 16;
    uint p00 = a0 * b0;
    uint p01 = a0 * b1;
    uint p10 = a1 * b0;
    uint middle = ((p00 >> 16) + (p01 & 65535u)) + (p10 & 65535u);
    return S1_Wide{(p00 & 65535u) | (middle << 16), (((a1 * b1) + (p01 >> 16)) + (p10 >> 16)) + (middle >> 16)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide product(int a, int b) {
    S1_Wide p = product_u32(uint(a), uint(b));
    return S1_Wide{p.low, (p.high - select(uint(0), uint(b), a < 0)) - select(uint(0), uint(a), b < 0)};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device int4* points [[buffer(0)]], const device uint2* sets [[buffer(1)]], const device uint4* triangles [[buffer(2)]], device uint* flags [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.x) {
        return;
    }
    uint4 t = triangles[id.x];
    uint2 set = sets[t.w];
    int3 a = points[set.x + t.x].xyz;
    int3 u = points[set.x + t.y].xyz - a;
    int3 v = points[set.x + t.z].xyz - a;
    int3 n = int3(u.y * v.z - u.z * v.y, u.z * v.x - u.x * v.z, u.x * v.y - u.y * v.x);
    uint flag = uint(0);
    if (((n.x != 0) || (n.y != 0)) || (n.z != 0)) {
        bool above = false;
        bool below = false;
        for (int k = 0, k_end1 = int(set.y); k < k_end1; k++) {
            int3 d = points[set.x + uint(k)].xyz - a;
            int side = sign_of(op_add(op_add(product(d.x, n.x), product(d.y, n.y)), product(d.z, n.z)));
            if (side > 0) {
                above = true;
            }
            if (side < 0) {
                below = true;
            }
            if (above && below) {
                break;
            }
        }
        if ((!above) && below) {
            flag = 1u;
        }
        if (above && (!below)) {
            flag = 2u;
        }
    }
    flags[id.x] = flag;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Wide {
    uint low;
    uint high;
};
struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { ivec4 b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec2 b_sets[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uvec4 b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_flags[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(int sign_of(S1_Wide a) {
    if ((int(a.high) < 0)) {
        return -1;
    }
    return (((a.low | a.high) != 0u) ? 1 : 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide op_add(S1_Wide a_1, S1_Wide b) {
    uint low = (a_1.low + b.low);
    return S1_Wide(low, ((a_1.high + b.high) + ((low < a_1.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide product(int a_2, int b_1) {
    uint a_1_ = uint(a_2);
    uint b_2_ = uint(b_1);
    uint a0_3_ = (a_1_ & 65535u);
    uint a1_4_ = (a_1_ >> 16u);
    uint b0_5_ = (b_2_ & 65535u);
    uint b1_6_ = (b_2_ >> 16u);
    uint p00_7_ = (a0_3_ * b0_5_);
    uint p01_8_ = (a0_3_ * b1_6_);
    uint p10_9_ = (a1_4_ * b0_5_);
    uint middle_10_ = (((p00_7_ >> 16u) + (p01_8_ & 65535u)) + (p10_9_ & 65535u));
    S1_Wide p = S1_Wide(((p00_7_ & 65535u) | (middle_10_ << 16u)), ((((a1_4_ * b1_6_) + (p01_8_ >> 16u)) + (p10_9_ >> 16u)) + (middle_10_ >> 16u)));
    return S1_Wide(p.low, ((p.high - ((a_2 < 0) ? uint(b_1) : 0u)) - ((b_1 < 0) ? uint(a_2) : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint flag = 0u;
    bool above = false;
    bool below = false;
    int k = 0;
    uint _e5 = b_params.info.x;
    if ((id.x >= _e5)) {
        return;
    }
    uvec4 t = b_triangles[id.x];
    uvec2 set = b_sets[t.w];
    ivec4 _e20 = b_points[(set.x + t.x)];
    ivec3 a_3 = _e20.xyz;
    ivec4 _e27 = b_points[(set.x + t.y)];
    ivec3 u = (_e27.xyz - a_3);
    ivec4 _e35 = b_points[(set.x + t.z)];
    ivec3 v = (_e35.xyz - a_3);
    ivec3 n = ivec3(((u.y * v.z) - (u.z * v.y)), ((u.z * v.x) - (u.x * v.z)), ((u.x * v.y) - (u.y * v.x)));
    if ((((n.x != 0) || (n.y != 0)) || (n.z != 0))) {
        int k_end11_ = int(set.y);
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e114 = k;
                k = (_e114 + 1);
            }
            loop_init = false;
            int _e81 = k;
            if ((_e81 < k_end11_)) {
            } else {
                break;
            }
            {
                int _e85 = k;
                ivec4 _e89 = b_points[(set.x + uint(_e85))];
                ivec3 d = (_e89.xyz - a_3);
                S1_Wide _e94 = product(d.x, n.x);
                S1_Wide _e97 = product(d.y, n.y);
                S1_Wide _e98 = op_add(_e94, _e97);
                S1_Wide _e101 = product(d.z, n.z);
                S1_Wide _e102 = op_add(_e98, _e101);
                int _e103 = sign_of(_e102);
                if ((_e103 > 0)) {
                    above = true;
                }
                if ((_e103 < 0)) {
                    below = true;
                }
                bool _e110 = above;
                bool _e111 = below;
                if ((_e110 && _e111)) {
                    break;
                }
            }
        }
        bool _e116 = above;
        bool _e118 = below;
        if ((!(_e116) && _e118)) {
            flag = 1u;
        }
        bool _e121 = above;
        bool _e122 = below;
        if ((_e121 && !(_e122))) {
            flag = 2u;
        }
    }
    uint _e129 = flag;
    b_flags[id.x] = _e129;
    return;
}

)")};

inline Kernel sides() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}), 4};
}

} // namespace nemi::compute::convex_hull
