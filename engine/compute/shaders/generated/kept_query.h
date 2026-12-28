// Made by tools/fledge/shaders.py from kept_query.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::kept_query {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Bounds {
    float4 low;
    float4 high;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    float4 low;
    float4 high;
    float4 planes[6];
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool finite(float3 v) {
    for (int k = 0, k_end1 = 3; k < k_end1; k++) {
        if (((as_type<uint>(v[k]) & 2147483647u) > 2139095039u) || (!(abs(v[k]) <= 1000000000000000.0f))) {
            return false;
        }
    }
    return true;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool valid(float3 low, float3 high) {
    return (((finite(low) && finite(high)) && (low.x <= high.x)) && (low.y <= high.y)) && (low.z <= high.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool meet(float3 a_low, float3 a_high, float3 b_low, float3 b_high) {
    return !((((((a_high.x < b_low.x) || (b_high.x < a_low.x)) || (a_high.y < b_low.y)) || (b_high.y < a_low.y)) || (a_high.z < b_low.z)) || (b_high.z < a_low.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool behind(float3 low, float3 high, float4 plane) {
    float x = plane.x * select(low.x, high.x, plane.x >= 0.0f);
    float y = plane.y * select(low.y, high.y, plane.y >= 0.0f);
    float z = plane.z * select(low.z, high.z, plane.z >= 0.0f);
    float margin = (abs(x) + abs(y) + abs(z) + abs(plane.w)) * 2e-6f + 1e-6f;
    return x + y + z + plane.w < (-margin);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Bounds* boxes [[buffer(0)]], const device uint* versions [[buffer(1)]], device uint2* kept [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint version = versions[i];
    uint2 before = kept[i];
    if ((params.info.w != 0u) && (before.x == version)) {
        kept[i] = uint2(version, before.y & 3u);
        return;
    }
    float3 low = boxes[i].low.xyz;
    float3 high = boxes[i].high.xyz;
    bool valid_var = valid(low, high);
    bool seen = true;
    if (valid_var) {
        if (params.info.y == 0u) {
            seen = meet(low, high, params.low.xyz, params.high.xyz);
        } else {
            for (int k = 0, k_end2 = int(params.info.z); k < k_end2; k++) {
                if (behind(low, high, params.planes[k])) {
                    seen = false;
                }
            }
        }
    }
    kept[i] = uint2(version, select(uint(4), uint(5), seen) | select(uint(2), uint(0), valid_var));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint2* kept [[buffer(0)]], device uint* seen [[buffer(1)]], device atomic_uint* counters [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint bits = kept[i].y;
    if ((bits & 4u) != 0u) {
        atomic_fetch_add_explicit(&counters[3], uint(1), memory_order_relaxed);
    }
    if ((bits & 2u) != 0u) {
        atomic_fetch_add_explicit(&counters[1], uint(1), memory_order_relaxed);
    }
    if ((bits & 1u) != 0u) {
        uint at = (atomic_fetch_add_explicit(&counters[0], uint(1), memory_order_relaxed) + uint(1)) - 1u;
        if (at < params.info.x) {
            seen[at] = i;
        }
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Bounds {
    vec4 low;
    vec4 high;
};
struct Params {
    vec4 low;
    vec4 high;
    vec4 planes[6];
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Bounds b_boxes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_versions[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uvec2 b_kept[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool finite(vec3 v) {
    int k_1 = 0;
    bool local_1 = false;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e26 = k_1;
            k_1 = (_e26 + 1);
        }
        loop_init = false;
        int _e4 = k_1;
        if ((_e4 < 3)) {
        } else {
            break;
        }
        {
            int _e6 = k_1;
            if (!(((floatBitsToUint(v[_e6]) & 2147483647u) > 2139095039u))) {
                int _e16 = k_1;
                local_1 = !((abs(v[_e16]) <= 1000000000000000.0));
            } else {
                local_1 = true;
            }
            bool _e23 = local_1;
            if (_e23) {
                return false;
            }
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    bool local = false;
    bool seen = true;
    int k = 0;
    uint i = id.x;
    uint _e5 = b_params.info.x;
    if ((i >= _e5)) {
        return;
    }
    uint version = b_versions[i];
    uvec2 before = b_kept[i];
    uint _e16 = b_params.info.w;
    if (((_e16 != 0u) && (before.x == version))) {
        b_kept[i] = uvec2(version, (before.y & 3u));
        return;
    }
    vec4 _e31 = b_boxes[i].low;
    vec3 low_9_ = _e31.xyz;
    vec4 _e36 = b_boxes[i].high;
    vec3 high_10_ = _e36.xyz;
    bool _e38 = finite(low_9_);
    if (_e38) {
        bool _e41 = finite(high_10_);
        local = _e41;
    } else {
        local = false;
    }
    bool _e43 = local;
    bool valid_var = (((_e43 && (low_9_.x <= high_10_.x)) && (low_9_.y <= high_10_.y)) && (low_9_.z <= high_10_.z));
    if (valid_var) {
        uint _e61 = b_params.info.y;
        if ((_e61 == 0u)) {
            vec4 _e66 = b_params.low;
            vec3 b_low_6_ = _e66.xyz;
            vec4 _e70 = b_params.high;
            vec3 b_high_7_ = _e70.xyz;
            seen = !(((((((high_10_.x < b_low_6_.x) || (b_high_7_.x < low_9_.x)) || (high_10_.y < b_low_6_.y)) || (b_high_7_.y < low_9_.y)) || (high_10_.z < b_low_6_.z)) || (b_high_7_.z < low_9_.z)));
        } else {
            uint _e99 = b_params.info.z;
            int k_end8_ = int(_e99);
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e154 = k;
                    k = (_e154 + 1);
                }
                loop_init_1 = false;
                int _e103 = k;
                if ((_e103 < k_end8_)) {
                } else {
                    break;
                }
                {
                    int _e107 = k;
                    vec4 plane_11_ = b_params.planes[_e107];
                    float x_12_ = (plane_11_.x * ((plane_11_.x >= 0.0) ? high_10_.x : low_9_.x));
                    float y_13_ = (plane_11_.y * ((plane_11_.y >= 0.0) ? high_10_.y : low_9_.y));
                    float z_14_ = (plane_11_.z * ((plane_11_.z >= 0.0) ? high_10_.z : low_9_.z));
                    float margin_15_ = (((((abs(x_12_) + abs(y_13_)) + abs(z_14_)) + abs(plane_11_.w)) * 2e-6) + 1e-6);
                    if (((((x_12_ + y_13_) + z_14_) + plane_11_.w) < -(margin_15_))) {
                        seen = false;
                    }
                }
            }
        }
    }
    bool _e160 = seen;
    b_kept[i] = uvec2(version, ((_e160 ? 5u : 4u) | (valid_var ? 0u : 2u)));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    vec4 low;
    vec4 high;
    vec4 planes[6];
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec2 b_kept[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_seen[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_counters[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint i = id_1.x;
    uint _e5 = b_params.info.x;
    if ((i >= _e5)) {
        return;
    }
    uint bits = b_kept[i].y;
    if (((bits & 4u) != 0u)) {
        uint _e18 = atomicAdd(b_counters[3], 1u);
    }
    if (((bits & 2u) != 0u)) {
        uint _e26 = atomicAdd(b_counters[1], 1u);
    }
    if (((bits & 1u) != 0u)) {
        uint _e34 = atomicAdd(b_counters[0], 1u);
        uint at = ((_e34 + 1u) - 1u);
        uint _e42 = b_params.info.x;
        if ((at < _e42)) {
            b_seen[at] = i;
            return;
        } else {
            return;
        }
    } else {
        return;
    }
}

)")};

inline Kernel update() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6}), 3};
}

inline Kernel compact() {
    return {joined(kMetal, {0, 2, 8}),
            joined(kGlsl, {0, 7, 8, 9, 4, 10}), 3};
}

} // namespace nemi::compute::kept_query
