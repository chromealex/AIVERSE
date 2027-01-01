// Made by tools/fledge/shaders.py from wide_query.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::wide_query {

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
    uint4 tree;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 floats(uint4 v) {
    return float4(as_type<float>(v.x), as_type<float>(v.y), as_type<float>(v.z), as_type<float>(v.w));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool right_root(uint4 root, uint4 tree) {
    return (((((root.x >= tree.y) && (root.x < root.z)) && (root.z <= tree.x)) && ((root.z - root.x) <= 127u)) && (root.y == 0u)) && (root.w == 0u);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool right(uint4 node, uint at, uint end, uint entries) {
    if (((node.w > 1u) || (node.z <= at)) || (node.z > end)) {
        return false;
    }
    if (node.y == 0u) {
        return (node.x == 0u) && ((node.z - at) >= 3u);
    }
    return (((node.y <= 64u) && (node.x <= entries)) && (node.y <= (entries - node.x))) && (node.z == (at + 1u));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Item whole_buf0(const device uint4* nodes, uint at) {
    return S1_Item{floats(nodes[at * 3u]), floats(nodes[(at * 3u) + 1u]), nodes[(at * 3u) + 2u]};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Item node_of_buf1(const device uint4* nodes, uint at, bool packed, float4 frame_low, float4 frame_high) {
    if (!packed) {
        return whole_buf0(nodes, at);
    }
    uint4 sides = nodes[at * 2u];
    S1_Item node = S1_Item{float4(0.0f), float4(0.0f), nodes[(at * 2u) + 1u]};
    if (node.info.w != 0u) {
        return node;
    }
    if (!valid(frame_low.xyz, frame_high.xyz)) {
        node.info.w = uint(1);
        return node;
    }
    for (int a = 0, a_end2 = 3; a < a_end2; a++) {
        uint l = sides[a] & 65535u;
        uint h = sides[a] >> 16;
        if (l > h) {
            node.info.w = uint(1);
            return node;
        }
        float low = frame_low[a];
        float high = frame_high[a];
        float size_ = high - low;
        float pad = (abs(low) + abs(high) + abs(size_)) * 2e-6f + 1e-30f;
        node.low[a] = low + size_ * (float(l) * (1.0f / 65535.0f)) - pad;
        node.high[a] = low + size_ * (float(h) * (1.0f / 65535.0f)) + pad;
    }
    return node;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Item root_of_buf2(const device uint4* nodes, uint at, bool packed) {
    if (packed) {
        uint4 a = nodes[at * 2u];
        uint4 b = nodes[(at * 2u) + 1u];
        return S1_Item{float4(as_type<float>(a.x), as_type<float>(a.y), as_type<float>(a.z), 0.0f), float4(as_type<float>(a.w), as_type<float>(b.x), as_type<float>(b.y), 0.0f), uint4(b.z, 0u, b.w, 0u)};
    }
    return whole_buf0(nodes, at);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* nodes [[buffer(0)]], const device S1_Item* entries [[buffer(1)]], device uint* seen [[buffer(2)]], device atomic_uint* counters [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint r = id.x;
    if (r >= params.tree.y) {
        return;
    }
    bool packed = params.tree.w != 0u;
    S1_Item root = root_of_buf2(nodes, r, packed);
    if (!right_root(root.info, params.tree)) {
        atomic_fetch_or_explicit(&counters[2], uint(1), memory_order_relaxed);
        return;
    }
    uint at = root.info.x;
    uint end = root.info.z;
    for (int step_ = 0, step__end3 = 127; step_ < step__end3; step_++) {
        if (at >= end) {
            break;
        }
        S1_Item node = node_of_buf1(nodes, at, packed, root.low, root.high);
        if (!right(node.info, at, end, params.info.x)) {
            atomic_fetch_or_explicit(&counters[2], uint(1), memory_order_relaxed);
            return;
        }
        bool inside = true;
        if ((node.info.w == 0u) && valid(node.low.xyz, node.high.xyz)) {
            if (params.info.y == 0u) {
                inside = meet(node.low.xyz, node.high.xyz, params.low.xyz, params.high.xyz);
            } else {
                for (int k = 0, k_end4 = int(params.info.z); k < k_end4; k++) {
                    if (all_behind(node.low.xyz, node.high.xyz, params.planes[k])) {
                        inside = false;
                        break;
                    }
                }
            }
        }
        if (!inside) {
            at = node.info.z;
            continue;
        }
        if (node.info.y == 0u) {
            at = at + 1u;
            continue;
        }
        atomic_fetch_add_explicit(&counters[3], node.info.y, memory_order_relaxed);
        for (int j = int(node.info.x), j_end5 = int(node.info.x + node.info.y); j < j_end5; j++) {
            uint index = entries[j].info.x;
            if (index >= params.info.x) {
                atomic_fetch_or_explicit(&counters[2], uint(1), memory_order_relaxed);
                continue;
            }
            float3 low = entries[j].low.xyz;
            float3 high = entries[j].high.xyz;
            bool emit = true;
            if (!valid(low, high)) {
                atomic_fetch_add_explicit(&counters[1], uint(1), memory_order_relaxed);
            } else if (params.info.y == 0u) {
                emit = meet(low, high, params.low.xyz, params.high.xyz);
            } else {
                for (int k = 0, k_end6 = int(params.info.z); k < k_end6; k++) {
                    if (behind(low, high, params.planes[k])) {
                        emit = false;
                        break;
                    }
                }
            }
            if (!emit) {
                continue;
            }
            uint slot = (atomic_fetch_add_explicit(&counters[0], uint(1), memory_order_relaxed) + uint(1)) - 1u;
            if (slot < params.info.x) {
                seen[slot] = index;
            } else {
                atomic_fetch_or_explicit(&counters[2], uint(1), memory_order_relaxed);
            }
        }
        at = node.info.z;
    }
    if (at != end) {
        atomic_fetch_or_explicit(&counters[2], uint(1), memory_order_relaxed);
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
    uvec4 tree;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec4 b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { S1_Item b_entries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_seen[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_counters[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(vec4 floats(uvec4 v) {
    return vec4(uintBitsToFloat(v.x), uintBitsToFloat(v.y), uintBitsToFloat(v.z), uintBitsToFloat(v.w));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool finite(vec3 v_1) {
    int k_2 = 0;
    bool local_1 = false;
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
            if (!(((floatBitsToUint(v_1[_e6]) & 2147483647u) > 2139095039u))) {
                int _e16 = k_2;
                local_1 = !((abs(v_1[_e16]) <= 1000000000000000.0));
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
NEMI_COMPUTE_GLSL(R"(bool valid(vec3 low, vec3 high) {
    bool local_2 = false;
    bool _e2 = finite(low);
    if (_e2) {
        bool _e5 = finite(high);
        local_2 = _e5;
    } else {
        local_2 = false;
    }
    bool _e7 = local_2;
    return (((_e7 && (low.x <= high.x)) && (low.y <= high.y)) && (low.z <= high.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool right(uvec4 node, uint at_1, uint end, uint entries) {
    if ((((node.w > 1u) || (node.z <= at_1)) || (node.z > end))) {
        return false;
    }
    if ((node.y == 0u)) {
        return ((node.x == 0u) && ((node.z - at_1) >= 3u));
    }
    return ((((node.y <= 64u) && (node.x <= entries)) && (node.y <= (entries - node.x))) && (node.z == (at_1 + 1u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool meet(vec3 a_low, vec3 a_high, vec3 b_low, vec3 b_high) {
    return !(((((((a_high.x < b_low.x) || (b_high.x < a_low.x)) || (a_high.y < b_low.y)) || (b_high.y < a_low.y)) || (a_high.z < b_low.z)) || (b_high.z < a_low.z)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Item whole_buf0_(uint at_2) {
    uvec4 _e5 = b_nodes[(at_2 * 3u)];
    vec4 _e6 = floats(_e5);
    uvec4 _e13 = b_nodes[((at_2 * 3u) + 1u)];
    vec4 _e14 = floats(_e13);
    uvec4 _e21 = b_nodes[((at_2 * 3u) + 2u)];
    return S1_Item(_e6, _e14, _e21);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Item node_of_buf1_(uint at_3, bool packed_, vec4 frame_low, vec4 frame_high) {
    S1_Item node_1 = S1_Item(vec4(0.0), vec4(0.0), uvec4(0u));
    int a = 0;
    if (!(packed_)) {
        S1_Item _e5 = whole_buf0_(at_3);
        return _e5;
    }
    uvec4 sides = b_nodes[(at_3 * 2u)];
    uvec4 _e21 = b_nodes[((at_3 * 2u) + 1u)];
    node_1 = S1_Item(vec4(0.0), vec4(0.0), _e21);
    uint _e26 = node_1.info.w;
    if ((_e26 != 0u)) {
        S1_Item _e29 = node_1;
        return _e29;
    }
    bool _e32 = valid(frame_low.xyz, frame_high.xyz);
    if (!(_e32)) {
        node_1.info.w = 1u;
        S1_Item _e37 = node_1;
        return _e37;
    }
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e89 = a;
            a = (_e89 + 1);
        }
        loop_init_1 = false;
        int _e41 = a;
        if ((_e41 < 3)) {
        } else {
            break;
        }
        {
            int _e43 = a;
            uint l = (sides[_e43] & 65535u);
            int _e47 = a;
            uint h = (sides[_e47] >> 16u);
            if ((l > h)) {
                node_1.info.w = 1u;
                S1_Item _e55 = node_1;
                return _e55;
            }
            int _e56 = a;
            float low_1 = frame_low[_e56];
            int _e58 = a;
            float high_1 = frame_high[_e58];
            float size = (high_1 - low_1);
            float pad = ((((abs(low_1) + abs(high_1)) + abs(size)) * 2e-6) + 1e-30);
            int _e71 = a;
            node_1.low[_e71] = ((low_1 + (size * (float(l) * 1.5259022e-5))) - pad);
            int _e80 = a;
            node_1.high[_e80] = ((low_1 + (size * (float(h) * 1.5259022e-5))) + pad);
        }
    }
    S1_Item _e91 = node_1;
    return _e91;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Item root_of_buf2_(uint at_4, bool packed_1) {
    if (packed_1) {
        uvec4 a_1 = b_nodes[(at_4 * 2u)];
        uvec4 b = b_nodes[((at_4 * 2u) + 1u)];
        return S1_Item(vec4(uintBitsToFloat(a_1.x), uintBitsToFloat(a_1.y), uintBitsToFloat(a_1.z), 0.0), vec4(uintBitsToFloat(a_1.w), uintBitsToFloat(b.x), uintBitsToFloat(b.y), 0.0), uvec4(b.z, 0u, b.w, 0u));
    }
    S1_Item _e36 = whole_buf0_(at_4);
    return _e36;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint at = 0u;
    int step_ = 0;
    bool inside = false;
    bool local = false;
    int k = 0;
    int j = 0;
    bool emit = false;
    int k_1 = 0;
    uint r = id.x;
    uint _e5 = b_params.tree.y;
    if ((r >= _e5)) {
        return;
    }
    uint _e10 = b_params.tree.w;
    bool packed_2 = (_e10 != 0u);
    S1_Item _e13 = root_of_buf2_(r, packed_2);
    uvec4 root_3_ = _e13.info;
    uvec4 tree_4_ = b_params.tree;
    if (!(((((((root_3_.x >= tree_4_.y) && (root_3_.x < root_3_.z)) && (root_3_.z <= tree_4_.x)) && ((root_3_.z - root_3_.x) <= 127u)) && (root_3_.y == 0u)) && (root_3_.w == 0u)))) {
        uint _e47 = atomicOr(b_counters[2], 1u);
        return;
    }
    at = _e13.info.x;
    uint end_1 = _e13.info.z;
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e360 = step_;
            step_ = (_e360 + 1);
        }
        loop_init_2 = false;
        int _e56 = step_;
        if ((_e56 < 127)) {
        } else {
            break;
        }
        {
            uint _e58 = at;
            if ((_e58 >= end_1)) {
                break;
            }
            uint _e60 = at;
            S1_Item _e63 = node_of_buf1_(_e60, packed_2, _e13.low, _e13.high);
            uint _e65 = at;
            uint _e69 = b_params.info.x;
            bool _e70 = right(_e63.info, _e65, end_1, _e69);
            if (!(_e70)) {
                uint _e75 = atomicOr(b_counters[2], 1u);
                return;
            }
            inside = true;
            if ((_e63.info.w == 0u)) {
                bool _e88 = valid(_e63.low.xyz, _e63.high.xyz);
                local = _e88;
            } else {
                local = false;
            }
            bool _e90 = local;
            if (_e90) {
                uint _e94 = b_params.info.y;
                if ((_e94 == 0u)) {
                    vec4 _e103 = b_params.low;
                    vec4 _e107 = b_params.high;
                    bool _e109 = meet(_e63.low.xyz, _e63.high.xyz, _e103.xyz, _e107.xyz);
                    inside = _e109;
                } else {
                    uint _e113 = b_params.info.z;
                    int k_end6_ = int(_e113);
                    k = 0;
                    bool loop_init_3 = true;
                    while(true) {
                        if (!loop_init_3) {
                            int _e193 = k;
                            k = (_e193 + 1);
                        }
                        loop_init_3 = false;
                        int _e117 = k;
                        if ((_e117 < k_end6_)) {
                        } else {
                            break;
                        }
                        {
                            vec3 low_7_ = _e63.low.xyz;
                            vec3 high_8_ = _e63.high.xyz;
                            int _e125 = k;
                            vec4 plane_9_ = b_params.planes[_e125];
                            float x_10_ = (plane_9_.x * ((plane_9_.x >= 0.0) ? high_8_.x : low_7_.x));
                            float y_11_ = (plane_9_.y * ((plane_9_.y >= 0.0) ? high_8_.y : low_7_.y));
                            float z_12_ = (plane_9_.z * ((plane_9_.z >= 0.0) ? high_8_.z : low_7_.z));
                            float mx_13_ = (abs(plane_9_.x) * max(abs(low_7_.x), abs(high_8_.x)));
                            float my_14_ = (abs(plane_9_.y) * max(abs(low_7_.y), abs(high_8_.y)));
                            float mz_15_ = (abs(plane_9_.z) * max(abs(low_7_.z), abs(high_8_.z)));
                            float margin_16_ = (((((mx_13_ + my_14_) + mz_15_) + abs(plane_9_.w)) * 8e-6) + 4e-6);
                            if (((((x_10_ + y_11_) + z_12_) + plane_9_.w) < -(margin_16_))) {
                                inside = false;
                                break;
                            }
                        }
                    }
                }
            }
            bool _e195 = inside;
            if (!(_e195)) {
                at = _e63.info.z;
                continue;
            }
            if ((_e63.info.y == 0u)) {
                uint _e203 = at;
                at = (_e203 + 1u);
                continue;
            }
            uint _e210 = atomicAdd(b_counters[3], _e63.info.y);
            int j_end17_ = int((_e63.info.x + _e63.info.y));
            j = int(_e63.info.x);
            bool loop_init_4 = true;
            while(true) {
                if (!loop_init_4) {
                    int _e355 = j;
                    j = (_e355 + 1);
                }
                loop_init_4 = false;
                int _e221 = j;
                if ((_e221 < j_end17_)) {
                } else {
                    break;
                }
                {
                    int _e224 = j;
                    uint index = b_entries[_e224].info.x;
                    uint _e232 = b_params.info.x;
                    if ((index >= _e232)) {
                        uint _e237 = atomicOr(b_counters[2], 1u);
                        continue;
                    }
                    int _e239 = j;
                    vec4 _e242 = b_entries[_e239].low;
                    vec3 low_19_ = _e242.xyz;
                    int _e245 = j;
                    vec4 _e248 = b_entries[_e245].high;
                    vec3 high_20_ = _e248.xyz;
                    emit = true;
                    bool _e252 = valid(low_19_, high_20_);
                    if (!(_e252)) {
                        uint _e257 = atomicAdd(b_counters[1], 1u);
                    } else {
                        uint _e261 = b_params.info.y;
                        if ((_e261 == 0u)) {
                            vec4 _e266 = b_params.low;
                            vec4 _e270 = b_params.high;
                            bool _e272 = meet(low_19_, high_20_, _e266.xyz, _e270.xyz);
                            emit = _e272;
                        } else {
                            uint _e276 = b_params.info.z;
                            int k_end18_ = int(_e276);
                            k_1 = 0;
                            bool loop_init_5 = true;
                            while(true) {
                                if (!loop_init_5) {
                                    int _e331 = k_1;
                                    k_1 = (_e331 + 1);
                                }
                                loop_init_5 = false;
                                int _e280 = k_1;
                                if ((_e280 < k_end18_)) {
                                } else {
                                    break;
                                }
                                {
                                    int _e284 = k_1;
                                    vec4 plane_21_ = b_params.planes[_e284];
                                    float x_22_ = (plane_21_.x * ((plane_21_.x >= 0.0) ? high_20_.x : low_19_.x));
                                    float y_23_ = (plane_21_.y * ((plane_21_.y >= 0.0) ? high_20_.y : low_19_.y));
                                    float z_24_ = (plane_21_.z * ((plane_21_.z >= 0.0) ? high_20_.z : low_19_.z));
                                    float margin_25_ = (((((abs(x_22_) + abs(y_23_)) + abs(z_24_)) + abs(plane_21_.w)) * 2e-6) + 1e-6);
                                    if (((((x_22_ + y_23_) + z_24_) + plane_21_.w) < -(margin_25_))) {
                                        emit = false;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                    bool _e333 = emit;
                    if (!(_e333)) {
                        continue;
                    }
                    uint _e338 = atomicAdd(b_counters[0], 1u);
                    uint slot = ((_e338 + 1u) - 1u);
                    uint _e346 = b_params.info.x;
                    if ((slot < _e346)) {
                        b_seen[slot] = index;
                    } else {
                        uint _e353 = atomicOr(b_counters[2], 1u);
                    }
                }
            }
            at = _e63.info.z;
        }
    }
    uint _e362 = at;
    if ((_e362 != end_1)) {
        uint _e367 = atomicOr(b_counters[2], 1u);
        return;
    } else {
        return;
    }
}

)")};

inline Kernel query() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14}), 4};
}

} // namespace nemi::compute::wide_query
