// Made by tools/fledge/shaders.py from grid_query.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::grid_query {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Item {
    float4 low;
    float4 high;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    float4 low;
    float4 high;
    float4 planes[6];
    uint4 info;
    uint4 grid;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool right(uint4 block, uint count) {
    return ((((block.y > 0u) && (block.y <= 64u)) && (block.x <= count)) && (block.y <= (count - block.x))) && (block.z <= 1u);
}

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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool all_behind(float3 low, float3 high, float4 plane) {
    float x = plane.x * select(low.x, high.x, plane.x >= 0.0f);
    float y = plane.y * select(low.y, high.y, plane.y >= 0.0f);
    float z = plane.z * select(low.z, high.z, plane.z >= 0.0f);
    float mx = abs(plane.x) * max(abs(low.x), abs(high.x));
    float my = abs(plane.y) * max(abs(low.y), abs(high.y));
    float mz = abs(plane.z) * max(abs(low.z), abs(high.z));
    float margin = (mx + my + mz + abs(plane.w)) * 8e-6f + 4e-6f;
    return x + y + z + plane.w < (-margin);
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
kernel void cs_main(uint3 group [[threadgroup_position_in_grid]], uint3 groups [[threadgroups_per_grid]], uint3 local [[thread_position_in_threadgroup]], const device S1_Item* blocks [[buffer(0)]], const device S1_Item* entries [[buffer(1)]], device uint* seen [[buffer(2)]], device atomic_uint* counters [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    threadgroup uint visible[1];
    threadgroup atomic_uint group_count[1];
    threadgroup uint group_first[1];
    uint number = (group.y * groups.x) + group.x;
    bool live = number < params.grid.x;
    uint i = local.x;
    if (i == 0u) {
        visible[0] = uint(0);
        atomic_store_explicit(&group_count[0], uint(0), memory_order_relaxed);
        if (live) {
            uint4 info = blocks[number].info;
            if (!right(info, params.info.x)) {
                atomic_fetch_or_explicit(&counters[2], uint(1), memory_order_relaxed);
            } else {
                float3 low = blocks[number].low.xyz;
                float3 high = blocks[number].high.xyz;
                bool inside = true;
                if ((info.z == 0u) && valid(low, high)) {
                    if (params.info.y == 0u) {
                        inside = meet(low, high, params.low.xyz, params.high.xyz);
                    } else {
                        for (int k = 0, k_end2 = int(params.info.z); k < k_end2; k++) {
                            if (all_behind(low, high, params.planes[k])) {
                                inside = false;
                                break;
                            }
                        }
                    }
                }
                if (inside) {
                    visible[0] = uint(1);
                    atomic_fetch_add_explicit(&counters[3], info.y, memory_order_relaxed);
                }
            }
        }
    }
    threadgroup_barrier(mem_flags::mem_threadgroup);
    bool emit = false;
    uint index = uint(0);
    if (live && (visible[0] != 0u)) {
        uint4 info = blocks[number].info;
        if (i < info.y) {
            uint at = info.x + i;
            index = entries[at].info.x;
            if (index >= params.info.x) {
                atomic_fetch_or_explicit(&counters[2], uint(1), memory_order_relaxed);
            } else {
                float3 low = entries[at].low.xyz;
                float3 high = entries[at].high.xyz;
                emit = true;
                if (!valid(low, high)) {
                    atomic_fetch_add_explicit(&counters[1], uint(1), memory_order_relaxed);
                } else if (params.info.y == 0u) {
                    emit = meet(low, high, params.low.xyz, params.high.xyz);
                } else {
                    for (int k = 0, k_end3 = int(params.info.z); k < k_end3; k++) {
                        if (behind(low, high, params.planes[k])) {
                            emit = false;
                            break;
                        }
                    }
                }
            }
        }
    }
    uint slot = uint(0);
    if (emit) {
        slot = (atomic_fetch_add_explicit(&group_count[0], uint(1), memory_order_relaxed) + uint(1)) - 1u;
    }
    threadgroup_barrier(mem_flags::mem_threadgroup);
    if (i == 0u) {
        uint count = atomic_load_explicit(&group_count[0], memory_order_relaxed);
        uint first = uint(0);
        if (count > 0u) {
            first = (atomic_fetch_add_explicit(&counters[0], count, memory_order_relaxed) + count) - count;
        }
        group_first[0] = first;
    }
    threadgroup_barrier(mem_flags::mem_threadgroup);
    if (emit) {
        if ((group_first[0] + slot) < params.info.x) {
            seen[group_first[0] + slot] = index;
        } else {
            atomic_fetch_or_explicit(&counters[2], uint(1), memory_order_relaxed);
        }
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Item {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct Params {
    vec4 low;
    vec4 high;
    vec4 planes[6];
    uvec4 info;
    uvec4 grid;
};
shared uint query_visible[1];

)"),
NEMI_COMPUTE_GLSL(R"(shared uint query_group_count[1];

)"),
NEMI_COMPUTE_GLSL(R"(shared uint query_group_first[1];

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 0) readonly buffer Block0 { S1_Item b_blocks[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { S1_Item b_entries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_seen[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_counters[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool finite(vec3 v) {
    int k_2 = 0;
    bool local_3 = false;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e26 = k_2;
            k_2 = (_e26 + 1);
        }
        loop_init = false;
        int _e4 = k_2;
        if ((_e4 < 3)) {
        } else {
            break;
        }
        {
            int _e6 = k_2;
            if (!(((floatBitsToUint(v[_e6]) & 2147483647u) > 2139095039u))) {
                int _e16 = k_2;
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
NEMI_COMPUTE_GLSL(R"(bool valid(vec3 low, vec3 high) {
    bool local_4 = false;
    bool _e2 = finite(low);
    if (_e2) {
        bool _e5 = finite(high);
        local_4 = _e5;
    } else {
        local_4 = false;
    }
    bool _e7 = local_4;
    return (((_e7 && (low.x <= high.x)) && (low.y <= high.y)) && (low.z <= high.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool meet(vec3 a_low, vec3 a_high, vec3 b_low, vec3 b_high) {
    return !(((((((a_high.x < b_low.x) || (b_high.x < a_low.x)) || (a_high.y < b_low.y)) || (b_high.y < a_low.y)) || (a_high.z < b_low.z)) || (b_high.z < a_low.z)));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 group = gl_WorkGroupID;
    uvec3 groups = gl_NumWorkGroups;
    uvec3 local = gl_LocalInvocationID;
    bool inside = true;
    bool local_1 = false;
    int k = 0;
    bool emit = false;
    uint index = 0u;
    bool local_2 = false;
    int k_1 = 0;
    uint slot = 0u;
    uint first = 0u;
    uint number = ((group.y * groups.x) + group.x);
    uint _e11 = b_params.grid.x;
    bool live = (number < _e11);
    uint i = local.x;
    if ((i == 0u)) {
        query_visible[0] = 0u;
        atomicExchange(query_group_count[0], 0u);
        if (live) {
            uvec4 block_2_ = b_blocks[number].info;
            uint count_3_ = b_params.info.x;
            if (!((((((block_2_.y > 0u) && (block_2_.y <= 64u)) && (block_2_.x <= count_3_)) && (block_2_.y <= (count_3_ - block_2_.x))) && (block_2_.z <= 1u)))) {
                uint _e53 = atomicOr(b_counters[2], 1u);
            } else {
                vec4 _e57 = b_blocks[number].low;
                vec3 low_5_ = _e57.xyz;
                vec4 _e62 = b_blocks[number].high;
                vec3 high_6_ = _e62.xyz;
                if ((block_2_.z == 0u)) {
                    bool _e71 = valid(low_5_, high_6_);
                    local_1 = _e71;
                } else {
                    local_1 = false;
                }
                bool _e73 = local_1;
                if (_e73) {
                    uint _e77 = b_params.info.y;
                    if ((_e77 == 0u)) {
                        vec4 _e82 = b_params.low;
                        vec4 _e86 = b_params.high;
                        bool _e88 = meet(low_5_, high_6_, _e82.xyz, _e86.xyz);
                        inside = _e88;
                    } else {
                        uint _e92 = b_params.info.z;
                        int k_end4_ = int(_e92);
                        bool loop_init_1 = true;
                        while(true) {
                            if (!loop_init_1) {
                                int _e168 = k;
                                k = (_e168 + 1);
                            }
                            loop_init_1 = false;
                            int _e96 = k;
                            if ((_e96 < k_end4_)) {
                            } else {
                                break;
                            }
                            {
                                int _e100 = k;
                                vec4 plane_7_ = b_params.planes[_e100];
                                float x_8_ = (plane_7_.x * ((plane_7_.x >= 0.0) ? high_6_.x : low_5_.x));
                                float y_9_ = (plane_7_.y * ((plane_7_.y >= 0.0) ? high_6_.y : low_5_.y));
                                float z_10_ = (plane_7_.z * ((plane_7_.z >= 0.0) ? high_6_.z : low_5_.z));
                                float mx_11_ = (abs(plane_7_.x) * max(abs(low_5_.x), abs(high_6_.x)));
                                float my_12_ = (abs(plane_7_.y) * max(abs(low_5_.y), abs(high_6_.y)));
                                float mz_13_ = (abs(plane_7_.z) * max(abs(low_5_.z), abs(high_6_.z)));
                                float margin_14_ = (((((mx_11_ + my_12_) + mz_13_) + abs(plane_7_.w)) * 8e-6) + 4e-6);
                                if (((((x_8_ + y_9_) + z_10_) + plane_7_.w) < -(margin_14_))) {
                                    inside = false;
                                    break;
                                }
                            }
                        }
                    }
                }
                bool _e170 = inside;
                if (_e170) {
                    query_visible[0] = 1u;
                    uint _e177 = atomicAdd(b_counters[3], block_2_.y);
                }
            }
        }
    }
    memoryBarrierShared();
    barrier();
    if (live) {
        uint _e186 = query_visible[0];
        local_2 = (_e186 != 0u);
    } else {
        local_2 = false;
    }
    bool _e190 = local_2;
    if (_e190) {
        uvec4 info = b_blocks[number].info;
        if ((i < info.y)) {
            uint at = (info.x + i);
            uint _e203 = b_entries[at].info.x;
            index = _e203;
            uint _e204 = index;
            uint _e208 = b_params.info.x;
            if ((_e204 >= _e208)) {
                uint _e213 = atomicOr(b_counters[2], 1u);
            } else {
                vec4 _e217 = b_entries[at].low;
                vec3 low_16_ = _e217.xyz;
                vec4 _e222 = b_entries[at].high;
                vec3 high_17_ = _e222.xyz;
                emit = true;
                bool _e225 = valid(low_16_, high_17_);
                if (!(_e225)) {
                    uint _e230 = atomicAdd(b_counters[1], 1u);
                } else {
                    uint _e234 = b_params.info.y;
                    if ((_e234 == 0u)) {
                        vec4 _e239 = b_params.low;
                        vec4 _e243 = b_params.high;
                        bool _e245 = meet(low_16_, high_17_, _e239.xyz, _e243.xyz);
                        emit = _e245;
                    } else {
                        uint _e249 = b_params.info.z;
                        int k_end15_ = int(_e249);
                        bool loop_init_2 = true;
                        while(true) {
                            if (!loop_init_2) {
                                int _e304 = k_1;
                                k_1 = (_e304 + 1);
                            }
                            loop_init_2 = false;
                            int _e253 = k_1;
                            if ((_e253 < k_end15_)) {
                            } else {
                                break;
                            }
                            {
                                int _e257 = k_1;
                                vec4 plane_18_ = b_params.planes[_e257];
                                float x_19_ = (plane_18_.x * ((plane_18_.x >= 0.0) ? high_17_.x : low_16_.x));
                                float y_20_ = (plane_18_.y * ((plane_18_.y >= 0.0) ? high_17_.y : low_16_.y));
                                float z_21_ = (plane_18_.z * ((plane_18_.z >= 0.0) ? high_17_.z : low_16_.z));
                                float margin_22_ = (((((abs(x_19_) + abs(y_20_)) + abs(z_21_)) + abs(plane_18_.w)) * 2e-6) + 1e-6);
                                if (((((x_19_ + y_20_) + z_21_) + plane_18_.w) < -(margin_22_))) {
                                    emit = false;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    bool _e308 = emit;
    if (_e308) {
        uint _e312 = atomicAdd(query_group_count[0], 1u);
        slot = ((_e312 + 1u) - 1u);
    }
    memoryBarrierShared();
    barrier();
    if ((i == 0u)) {
        uint count = query_group_count[0];
        if ((count > 0u)) {
            uint _e328 = atomicAdd(b_counters[0], count);
            first = ((_e328 + count) - count);
        }
        uint _e333 = first;
        query_group_first[0] = _e333;
    }
    memoryBarrierShared();
    barrier();
    bool _e334 = emit;
    if (_e334) {
        uint _e337 = query_group_first[0];
        uint _e338 = slot;
        uint _e343 = b_params.info.x;
        if (((_e337 + _e338) < _e343)) {
            uint _e348 = query_group_first[0];
            uint _e349 = slot;
            uint _e352 = index;
            b_seen[(_e348 + _e349)] = _e352;
            return;
        } else {
            uint _e356 = atomicOr(b_counters[2], 1u);
            return;
        }
    } else {
        return;
    }
}

)")};

inline Kernel query() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}), 4};
}

} // namespace nemi::compute::grid_query
