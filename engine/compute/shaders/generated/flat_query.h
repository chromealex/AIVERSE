// Made by tools/fledge/shaders.py from flat_query.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::flat_query {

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
kernel void cs_main(uint3 id [[thread_position_in_grid]], uint3 local [[thread_position_in_threadgroup]], const device S1_Bounds* boxes [[buffer(0)]], device uint* seen [[buffer(1)]], device atomic_uint* counters [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    threadgroup atomic_uint group_count[1];
    threadgroup uint group_first[1];
    uint i = id.x;
    if (local.x == 0u) {
        atomic_store_explicit(&group_count[0], uint(0), memory_order_relaxed);
    }
    threadgroup_barrier(mem_flags::mem_threadgroup);
    bool emit = false;
    if (i < params.info.x) {
        float3 low = boxes[i].low.xyz;
        float3 high = boxes[i].high.xyz;
        emit = true;
        if (!valid(low, high)) {
            atomic_fetch_add_explicit(&counters[1], uint(1), memory_order_relaxed);
        } else if (params.info.y == 0u) {
            emit = meet(low, high, params.low.xyz, params.high.xyz);
        } else {
            for (int k = 0, k_end2 = int(params.info.z); k < k_end2; k++) {
                if (behind(low, high, params.planes[k])) {
                    emit = false;
                    break;
                }
            }
        }
    }
    uint slot = uint(0);
    if (emit) {
        slot = (atomic_fetch_add_explicit(&group_count[0], uint(1), memory_order_relaxed) + uint(1)) - 1u;
    }
    threadgroup_barrier(mem_flags::mem_threadgroup);
    if (local.x == 0u) {
        uint count = atomic_load_explicit(&group_count[0], memory_order_relaxed);
        uint first = uint(0);
        if (count > 0u) {
            first = (atomic_fetch_add_explicit(&counters[0], count, memory_order_relaxed) + count) - count;
        }
        group_first[0] = first;
    }
    threadgroup_barrier(mem_flags::mem_threadgroup);
    if (emit && ((group_first[0] + slot) < params.info.x)) {
        seen[group_first[0] + slot] = i;
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct Reset {
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* words [[buffer(0)]], constant Reset& params [[buffer(8)]]) {
    if (id.x < params.info.x) {
        words[id.x] = uint(0);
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
shared uint query_group_count[1];

)"),
NEMI_COMPUTE_GLSL(R"(shared uint query_group_first[1];

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 0) readonly buffer Block0 { S1_Bounds b_boxes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_seen[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_counters[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool finite(vec3 v) {
    int k_1 = 0;
    bool local_3 = false;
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
                local_3 = !((abs(v[_e16]) <= 1000000000000000.0));
            } else {
                local_3 = true;
            }
            bool _e23 = local_3;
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
    uvec3 local = gl_LocalInvocationID;
    bool emit = false;
    bool local_1 = false;
    int k = 0;
    uint slot = 0u;
    uint first = 0u;
    bool local_2 = false;
    uint i = id.x;
    if ((local.x == 0u)) {
        atomicExchange(query_group_count[0], 0u);
    }
    memoryBarrierShared();
    barrier();
    uint _e14 = b_params.info.x;
    if ((i < _e14)) {
        vec4 _e19 = b_boxes[i].low;
        vec3 low_9_ = _e19.xyz;
        vec4 _e24 = b_boxes[i].high;
        vec3 high_10_ = _e24.xyz;
        emit = true;
        bool _e27 = finite(low_9_);
        if (_e27) {
            bool _e30 = finite(high_10_);
            local_1 = _e30;
        } else {
            local_1 = false;
        }
        bool _e32 = local_1;
        if (!((((_e32 && (low_9_.x <= high_10_.x)) && (low_9_.y <= high_10_.y)) && (low_9_.z <= high_10_.z)))) {
            uint _e49 = atomicAdd(b_counters[1], 1u);
        } else {
            uint _e53 = b_params.info.y;
            if ((_e53 == 0u)) {
                vec4 _e58 = b_params.low;
                vec3 b_low_6_ = _e58.xyz;
                vec4 _e62 = b_params.high;
                vec3 b_high_7_ = _e62.xyz;
                emit = !(((((((high_10_.x < b_low_6_.x) || (b_high_7_.x < low_9_.x)) || (high_10_.y < b_low_6_.y)) || (b_high_7_.y < low_9_.y)) || (high_10_.z < b_low_6_.z)) || (b_high_7_.z < low_9_.z)));
            } else {
                uint _e91 = b_params.info.z;
                int k_end8_ = int(_e91);
                bool loop_init_1 = true;
                while(true) {
                    if (!loop_init_1) {
                        int _e146 = k;
                        k = (_e146 + 1);
                    }
                    loop_init_1 = false;
                    int _e95 = k;
                    if ((_e95 < k_end8_)) {
                    } else {
                        break;
                    }
                    {
                        int _e99 = k;
                        vec4 plane_11_ = b_params.planes[_e99];
                        float x_12_ = (plane_11_.x * ((plane_11_.x >= 0.0) ? high_10_.x : low_9_.x));
                        float y_13_ = (plane_11_.y * ((plane_11_.y >= 0.0) ? high_10_.y : low_9_.y));
                        float z_14_ = (plane_11_.z * ((plane_11_.z >= 0.0) ? high_10_.z : low_9_.z));
                        float margin_15_ = (((((abs(x_12_) + abs(y_13_)) + abs(z_14_)) + abs(plane_11_.w)) * 2e-6) + 1e-6);
                        if (((((x_12_ + y_13_) + z_14_) + plane_11_.w) < -(margin_15_))) {
                            emit = false;
                            break;
                        }
                    }
                }
            }
        }
    }
    bool _e150 = emit;
    if (_e150) {
        uint _e154 = atomicAdd(query_group_count[0], 1u);
        slot = ((_e154 + 1u) - 1u);
    }
    memoryBarrierShared();
    barrier();
    if ((local.x == 0u)) {
        uint count = query_group_count[0];
        if ((count > 0u)) {
            uint _e171 = atomicAdd(b_counters[0], count);
            first = ((_e171 + count) - count);
        }
        uint _e176 = first;
        query_group_first[0] = _e176;
    }
    memoryBarrierShared();
    barrier();
    bool _e177 = emit;
    if (_e177) {
        uint _e182 = query_group_first[0];
        uint _e183 = slot;
        uint _e188 = b_params.info.x;
        local_2 = ((_e182 + _e183) < _e188);
    } else {
        local_2 = false;
    }
    bool _e191 = local_2;
    if (_e191) {
        uint _e195 = query_group_first[0];
        uint _e196 = slot;
        b_seen[(_e195 + _e196)] = i;
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Reset {
    uvec4 info;
};
layout(std430, binding = 0) buffer Block0 { uint b_words[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Reset b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint _e5 = b_params.info.x;
    if ((id_1.x < _e5)) {
        b_words[id_1.x] = 0u;
        return;
    } else {
        return;
    }
}

)")};

inline Kernel query() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8}), 3};
}

inline Kernel reset() {
    return {joined(kMetal, {0, 8, 9}),
            joined(kGlsl, {0, 9, 10, 11}), 1};
}

} // namespace nemi::compute::flat_query
