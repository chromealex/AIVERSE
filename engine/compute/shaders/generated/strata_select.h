// Made by tools/fledge/shaders.py from strata_select.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::strata_select {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Node {
    float4 low;
    float4 high;
    uint child;
    uint children;
    uint first_index;
    uint indices;
    uint material;
    uint resident;
    float error;
    uint padding;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    float4x4 view_projection;
    uint instances;
    uint room;
    uint2 view;
    float threshold;
    uint from_zero;
    uint cull;
    int base_vertex;
    uint kept_nodes;
    uint previous;
    float keep;
    uint most_indices;
    uint flags;
    uint padding_a;
    uint padding_b;
    uint padding_c;
};

)"),
NEMI_MSL_SOURCE(R"(struct Instance {
    float4x4 world;
    uint primitive;
    uint enabled;
    uint token;
    uint padding;
};

)"),
NEMI_MSL_SOURCE(R"(struct Selected {
    uint4 what;
    uint4 from;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool number(float x) {
    return (as_type<uint>(x) & 2147483647u) <= 2139095039u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool numbers(float4 q) {
    return ((number(q.x) && number(q.y)) && number(q.z)) && number(q.w);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 corner(float3 low, float3 high, int k) {
    return float4(select(low.x, high.x, (k % 2) != 0), select(low.y, high.y, ((k / 2) % 2) != 0), select(low.z, high.z, (k / 4) != 0), 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float error_pixels(float4x4 clip, float3 low, float3 high, float error, uint2 view, bool from_zero, float unsure) {
    float near = float(1e30f);
    float2 most = float2(0.0f);
    for (int k = 0, k_end1 = 8; k < k_end1; k++) {
        float4 q = clip * corner(low, high, k);
        if (((!numbers(q)) || (q.w <= 0.0f)) || (q.z < select(-q.w, 0.0f, from_zero))) {
            return unsure;
        }
        near = min(near, q.w);
        most = max(most, abs(q.xy));
    }
    float nx = length(float3(clip[0].x, clip[1].x, clip[2].x));
    float ny = length(float3(clip[0].y, clip[1].y, clip[2].y));
    float nw = length(float3(clip[0].w, clip[1].w, clip[2].w));
    float delta = nw * error;
    if (!(near > delta)) {
        return unsure;
    }
    float wide = float(view.x) * error * (nx * near + most.x * nw);
    float tall = float(view.y) * error * (ny * near + most.y * nw);
    float pixels_var = 0.5f * max(wide, tall) / (near * (near - delta));
    if (!number(pixels_var)) {
        return unsure;
    }
    return pixels_var;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float pixels(float4x4 clip, Node node, Params params) {
    return error_pixels(clip, node.low.xyz, node.high.xyz, node.error, params.view, params.from_zero != 0u, 1e30f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool outside(float4x4 clip, float3 low, float3 high, bool from_zero) {
    uint mask = uint(63);
    for (int k = 0, k_end2 = 8; k < k_end2; k++) {
        float4 q = clip * corner(low, high, k);
        if (!numbers(q)) {
            return false;
        }
        uint out = select(uint(0), uint(1), q.x < (-q.w)) | select(uint(0), uint(2), q.x > q.w);
        out = out | (select(uint(0), uint(4), q.y < (-q.w)) | select(uint(0), uint(8), q.y > q.w));
        out = out | (select(uint(0), uint(16), q.z < select(-q.w, 0.0f, from_zero)) | select(uint(0), uint(32), q.z > q.w));
        mask = mask & out;
    }
    return mask != 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void wrong_buf0(device atomic_uint* counters) {
    atomic_fetch_or_explicit(&counters[3], uint(1), memory_order_relaxed);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Node read_buf1(const device uint* data, uint nodes, uint id) {
    uint a = nodes / 4u + (id * 16u);
    return Node{float4(as_type<float>(data[a]), as_type<float>(data[a + 1u]), as_type<float>(data[a + 2u]), 0.0f), float4(as_type<float>(data[a + 4u]), as_type<float>(data[a + 5u]), as_type<float>(data[a + 6u]), 0.0f), data[a + 8u], data[a + 9u], data[a + 10u], data[a + 11u], data[a + 12u], data[a + 13u], as_type<float>(data[a + 14u]), uint(0)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool never_seen_buf2(const device uint* data, float4x4 clip, Params params, uint nodes, uint roots, uint count, uint base, uint length_) {
    if ((((params.cull == 0u) || (params.keep != 0.0f)) || (count == 0u)) || (count > 64u)) {
        return false;
    }
    for (uint r = uint(0), r_end3 = count; r < r_end3; r++) {
        uint root = data[roots + r];
        if ((root < base) || (root >= (base + length_))) {
            return false;
        }
        Node n = read_buf1(data, nodes, root);
        if ((((((n.resident == 0u) || (!numbers(n.low))) || (!numbers(n.high))) || (n.low.x > n.high.x)) || (n.low.y > n.high.y)) || (n.low.z > n.high.z)) {
            return false;
        }
        if ((n.children != 0u) && (pixels(clip, n, params) > params.threshold)) {
            return false;
        }
        if (!outside(clip, n.low.xyz, n.high.xyz, false)) {
            return false;
        }
    }
    return true;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* data [[buffer(0)]], const device Instance* instances [[buffer(1)]], device Selected* ranges [[buffer(2)]], device atomic_uint* counters [[buffer(3)]], device uint* draws [[buffer(4)]], const device uint* before [[buffer(5)]], device uint* after [[buffer(6)]], const device uint* mask [[buffer(7)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.instances) {
        return;
    }
    uint primitives = data[1];
    uint node_count = data[2];
    uint root_count = data[3];
    uint nodes = data[5];
    if ((((data[0] != 2u) || (primitives == 0u)) || (node_count == 0u)) || (root_count == 0u)) {
        wrong_buf0(counters);
        return;
    }
    Instance instance = instances[id.x];
    if (instance.enabled == 0u) {
        return;
    }
    if (instance.primitive >= primitives) {
        wrong_buf0(counters);
        return;
    }
    uint p = data[4] / 4u + (instance.primitive * 8u);
    uint base = data[p + 3u];
    uint length_ = data[p + 4u];
    uint root_base = data[p + 5u];
    uint root_length = data[p + 6u];
    uint gpu_first = data[p + 7u];
    if (((((gpu_first == 4294967295u) || (base > node_count)) || (length_ > (node_count - base))) || (root_base > root_count)) || (root_length > (root_count - root_base))) {
        wrong_buf0(counters);
        return;
    }
    uint roots = data[6] / 4u + root_base;
    float4x4 clip = params.view_projection * instance.world;
    if ((((params.flags & 2u) != 0u) && (mask[0] == 0u)) && (mask[(params.previous + id.x) + 1u] == 0u)) {
        if (((params.flags & 4u) == 0u) || never_seen_buf2(data, clip, params, nodes, roots, root_length, base, length_)) {
            return;
        }
    }
    uint sum = uint(0);
    uint stack[128];
    for (int i_4 = 0; i_4 < 128; i_4++) { stack[i_4] = uint(0); }
    for (uint r = uint(0), r_end5 = root_length; r < r_end5; r++) {
        uint root = data[roots + r];
        if ((root < base) || (root >= (base + length_))) {
            wrong_buf0(counters);
            return;
        }
        stack[0] = root;
        int top = 1;
        uint visits = uint(0);
        while (top > 0) {
            visits = visits + 1u;
            top -= 1;
            uint at = stack[top];
            if ((visits > length_) || (at >= node_count)) {
                wrong_buf0(counters);
                return;
            }
            Node node = read_buf1(data, nodes, at);
            atomic_fetch_add_explicit(&counters[2], uint(1), memory_order_relaxed);
            if (node.resident == 0u) {
                wrong_buf0(counters);
                return;
            }
            float threshold = params.threshold;
            bool kept = (params.keep > 0.0f) && (at < params.kept_nodes);
            if (kept && (params.previous != 0u)) {
                threshold *= select(1.0f + params.keep, 1.0f - params.keep, before[at] != 0u);
            }
            bool refine = (node.children != 0u) && (pixels(clip, node, params) > threshold);
            if (refine) {
                if (((node.child < base) || (node.child >= (base + length_))) || (node.children > ((base + length_) - node.child))) {
                    wrong_buf0(counters);
                    return;
                }
                for (uint c = uint(0), c_end6 = node.children; c < c_end6; c++) {
                    if (data[(nodes / 4u + ((node.child + c) * 16u)) + 13u] == 0u) {
                        refine = false;
                        break;
                    }
                }
                if (refine && ((uint(top) + node.children) > 128u)) {
                    wrong_buf0(counters);
                    return;
                }
            }
            if (kept) {
                after[at] = uint(refine);
            }
            if (refine) {
                for (uint c = uint(0), c_end7 = node.children; c < c_end7; c++) {
                    stack[top + int(c)] = ((node.child + node.children) - 1u) - c;
                }
                top += int(node.children);
                continue;
            }
            if ((params.cull != 0u) && outside(clip, node.low.xyz, node.high.xyz, false)) {
                continue;
            }
            if ((node.indices == 0u) || (gpu_first > (4294967295u - node.first_index))) {
                wrong_buf0(counters);
                return;
            }
            if (params.most_indices != 0u) {
                if (((node.indices % 3u) != 0u) || (node.indices > (params.most_indices - sum))) {
                    wrong_buf0(counters);
                    return;
                }
                sum = sum + node.indices;
            }
            uint place = (atomic_fetch_add_explicit(&counters[0], uint(1), memory_order_relaxed) + uint(1)) - 1u;
            if (place >= params.room) {
                atomic_fetch_or_explicit(&counters[1], uint(1), memory_order_relaxed);
                continue;
            }
            uint first = gpu_first + node.first_index;
            ranges[place].what = uint4(instance.token, first, node.indices, node.material);
            ranges[place].from = uint4(at, instance.primitive, node.first_index, 0u);
            if ((params.flags & 1u) != 0u) {
                draws[place * 5u] = node.indices;
                draws[(place * 5u) + 1u] = uint(1);
                draws[(place * 5u) + 2u] = first;
                draws[(place * 5u) + 3u] = as_type<uint>(params.base_vertex);
                draws[(place * 5u) + 4u] = uint(0);
            }
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct Clear {
    uint count;
    uint each;
    uint2 padding;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* words [[buffer(0)]], constant Clear& params [[buffer(8)]]) {
    if (id.x >= params.count) {
        return;
    }
    for (uint k = uint(0), k_end1 = params.each; k < k_end1; k++) {
        words[(id.x * params.each) + k] = uint(0);
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct Finish {
    uint room;
    uint draws;
    uint fallback;
    uint first_index;
    uint indices;
    int base_vertex;
    uint nodes;
    uint previous;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* draws [[buffer(0)]], const device uint* counters [[buffer(1)]], const device uint* before [[buffer(2)]], device uint* after [[buffer(3)]], constant Finish& params [[buffer(8)]]) {
    if (((counters[1] == 0u) && (counters[3] == 0u)) && (counters[0] <= params.room)) {
        return;
    }
    uint i = id.x;
    if (i < params.nodes) {
        uint old = uint(0);
        if (params.previous != 0u) {
            old = before[i];
        }
        after[i] = old;
    }
    if (i >= params.draws) {
        return;
    }
    draws[i * 5u] = uint(0);
    draws[(i * 5u) + 1u] = uint(0);
    if ((i == 0u) && (params.fallback != 0u)) {
        draws[0] = params.indices;
        draws[1] = uint(1);
        draws[2] = params.first_index;
        draws[3] = as_type<uint>(params.base_vertex);
        draws[4] = uint(0);
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct Encode {
    uint room;
    uint commands;
    uint staged_first;
    uint staged;
    uint first_index;
    uint indices;
    uint base_vertex;
    uint token;
    uint primitive;
    uint material;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 1 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Selected* ranges [[buffer(0)]], const device uint* counters [[buffer(1)]], device uint* commands [[buffer(2)]], device uint* status [[buffer(3)]], constant Encode& params [[buffer(8)]]) {
    if (id.x != 0u) {
        return;
    }
    uint made = counters[0];
    bool failed = ((counters[1] != 0u) || (counters[3] != 0u)) || (made > params.room);
    if (!failed) {
        for (uint i = uint(0), i_end1 = made; i < i_end1; i++) {
            uint4 what = ranges[i].what;
            uint4 from = ranges[i].from;
            if (((((((((what.x != params.token) || (from.y != params.primitive)) || (what.w != params.material)) || (from.w != 0u)) || (what.z == 0u)) || ((what.z % 3u) != 0u)) || (from.z > params.staged)) || (what.z > (params.staged - from.z))) || (what.y != (params.staged_first + from.z))) {
                failed = true;
            }
            if (failed) {
                break;
            }
            for (uint j = uint(0), j_end2 = i; j < j_end2; j++) {
                uint4 other = ranges[j].from;
                if ((from.x == other.x) || ((from.z < (other.z + ranges[j].what.z)) && (other.z < (from.z + what.z)))) {
                    failed = true;
                }
            }
        }
    }
    for (uint i = uint(0), i_end3 = params.commands; i < i_end3; i++) {
        uint count = uint(0);
        uint first = uint(0);
        if (failed) {
            if (i == 0u) {
                count = params.indices;
                first = params.first_index;
            }
        } else if (i < made) {
            count = ranges[i].what.z;
            first = ranges[i].what.y;
        }
        bool used = count != 0u;
        commands[i * 5u] = count;
        commands[(i * 5u) + 1u] = select(uint(0), uint(1), used);
        commands[(i * 5u) + 2u] = first;
        commands[(i * 5u) + 3u] = select(uint(0), params.base_vertex, used);
        commands[(i * 5u) + 4u] = uint(0);
    }
    status[0] = select(uint(0), uint(1), failed);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Node {
    vec4 low;
    vec4 high;
    uint child;
    uint children;
    uint first_index;
    uint indices;
    uint material;
    uint resident;
    float error;
    uint padding;
};
struct Params {
    mat4x4 view_projection;
    uint instances;
    uint room;
    uvec2 view;
    float threshold;
    uint from_zero;
    uint cull;
    int base_vertex;
    uint kept_nodes;
    uint previous;
    float keep;
    uint most_indices;
    uint flags;
    uint padding_a;
    uint padding_b;
    uint padding_c;
};
struct Instance {
    mat4x4 world;
    uint primitive;
    uint enabled;
    uint token;
    uint padding;
};
struct Selected {
    uvec4 what;
    uvec4 from;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_data[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Instance b_instances[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { Selected b_ranges[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_counters[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { uint b_draws[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) readonly buffer Block5 { uint b_before[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 6) buffer Block6 { uint b_after[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 7) readonly buffer Block7 { uint b_mask[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool number(float x) {
    return ((floatBitsToUint(x) & 2147483647u) <= 2139095039u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool numbers(vec4 q) {
    bool local_9 = false;
    bool local_10 = false;
    bool local_11 = false;
    bool _e2 = number(q.x);
    if (_e2) {
        bool _e6 = number(q.y);
        local_9 = _e6;
    } else {
        local_9 = false;
    }
    bool _e8 = local_9;
    if (_e8) {
        bool _e12 = number(q.z);
        local_10 = _e12;
    } else {
        local_10 = false;
    }
    bool _e14 = local_10;
    if (_e14) {
        bool _e18 = number(q.w);
        local_11 = _e18;
    } else {
        local_11 = false;
    }
    bool _e20 = local_11;
    return _e20;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 corner(vec3 low, vec3 high, int k_1) {
    int _e13 = (k_1 / 2);
    return vec4((((k_1 - 2 * (k_1 / 2)) != 0) ? high.x : low.x), (((_e13 - 2 * (_e13 / 2)) != 0) ? high.y : low.y), (((k_1 / 4) != 0) ? high.z : low.z), 1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(float error_pixels(mat4x4 clip, vec3 low_1, vec3 high_1, float error, uvec2 view, bool from_zero, float unsure) {
    float near = 1e30;
    vec2 most = vec2(0.0);
    int k_2 = 0;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e41 = k_2;
            k_2 = (_e41 + 1);
        }
        loop_init = false;
        int _e15 = k_2;
        if ((_e15 < 8)) {
        } else {
            break;
        }
        {
            int _e17 = k_2;
            vec4 _e18 = corner(low_1, high_1, _e17);
            vec4 q_1 = (clip * _e18);
            bool _e20 = numbers(q_1);
            if (((!(_e20) || (q_1.w <= 0.0)) || (q_1.z < (from_zero ? 0.0 : -(q_1.w))))) {
                return unsure;
            }
            float _e33 = near;
            near = min(_e33, q_1.w);
            vec2 _e36 = most;
            most = max(_e36, abs(q_1.xy));
        }
    }
    float nx = length(vec3(clip[0].x, clip[1].x, clip[2].x));
    float ny = length(vec3(clip[0].y, clip[1].y, clip[2].y));
    float nw = length(vec3(clip[0].w, clip[1].w, clip[2].w));
    float delta = (nw * error);
    float _e68 = near;
    if (!((_e68 > delta))) {
        return unsure;
    }
    float _e74 = near;
    float _e77 = most.x;
    float wide = ((float(view.x) * error) * ((nx * _e74) + (_e77 * nw)));
    float _e84 = near;
    float _e87 = most.y;
    float tall = ((float(view.y) * error) * ((ny * _e84) + (_e87 * nw)));
    float _e94 = near;
    float _e95 = near;
    float pixels_var = ((0.5 * max(wide, tall)) / (_e94 * (_e95 - delta)));
    bool _e99 = number(pixels_var);
    if (!(_e99)) {
        return unsure;
    }
    return pixels_var;
}

)"),
NEMI_COMPUTE_GLSL(R"(float pixels(mat4x4 clip_1, Node node, Params params) {
    float _e13 = error_pixels(clip_1, node.low.xyz, node.high.xyz, node.error, params.view, (params.from_zero != 0u), 1e30);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool outside(mat4x4 clip_2, vec3 low_2, vec3 high_2, bool from_zero_1) {
    uint mask = 63u;
    int k_3 = 0;
    uint out_ = 0u;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e70 = k_3;
            k_3 = (_e70 + 1);
        }
        loop_init_1 = false;
        int _e9 = k_3;
        if ((_e9 < 8)) {
        } else {
            break;
        }
        {
            int _e11 = k_3;
            vec4 _e12 = corner(low_2, high_2, _e11);
            vec4 q_2 = (clip_2 * _e12);
            bool _e14 = numbers(q_2);
            if (!(_e14)) {
                return false;
            }
            out_ = (((q_2.x < -(q_2.w)) ? 1u : 0u) | ((q_2.x > q_2.w) ? 2u : 0u));
            uint _e32 = out_;
            out_ = (_e32 | (((q_2.y < -(q_2.w)) ? 4u : 0u) | ((q_2.y > q_2.w) ? 8u : 0u)));
            uint _e48 = out_;
            out_ = (_e48 | (((q_2.z < (from_zero_1 ? 0.0 : -(q_2.w))) ? 16u : 0u) | ((q_2.z > q_2.w) ? 32u : 0u)));
            uint _e66 = mask;
            uint _e67 = out_;
            mask = (_e66 & _e67);
        }
    }
    uint _e72 = mask;
    return (_e72 != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(void wrong_buf0_() {
    uint _e3 = atomicOr(b_counters[3], 1u);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(Node read_buf1_(uint nodes, uint id_4) {
    uint a = ((nodes / 4u) + (id_4 * 16u));
    uint _e9 = b_data[a];
    uint _e15 = b_data[(a + 1u)];
    uint _e21 = b_data[(a + 2u)];
    uint _e29 = b_data[(a + 4u)];
    uint _e35 = b_data[(a + 5u)];
    uint _e41 = b_data[(a + 6u)];
    uint _e49 = b_data[(a + 8u)];
    uint _e54 = b_data[(a + 9u)];
    uint _e59 = b_data[(a + 10u)];
    uint _e64 = b_data[(a + 11u)];
    uint _e69 = b_data[(a + 12u)];
    uint _e74 = b_data[(a + 13u)];
    uint _e79 = b_data[(a + 14u)];
    return Node(vec4(uintBitsToFloat(_e9), uintBitsToFloat(_e15), uintBitsToFloat(_e21), 0.0), vec4(uintBitsToFloat(_e29), uintBitsToFloat(_e35), uintBitsToFloat(_e41), 0.0), _e49, _e54, _e59, _e64, _e69, _e74, uintBitsToFloat(_e79), 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool never_seen_buf2_(mat4x4 clip_3, Params params_1, uint nodes_1, uint roots, uint count_1, uint base, uint length_) {
    uint r_1 = 0u;
    bool local_12 = false;
    bool local_13 = false;
    bool local_14 = false;
    if (((((params_1.cull == 0u) || (params_1.keep != 0.0)) || (count_1 == 0u)) || (count_1 > 64u))) {
        return false;
    }
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            uint _e94 = r_1;
            r_1 = (_e94 + 1u);
        }
        loop_init_2 = false;
        uint _e23 = r_1;
        if ((_e23 < count_1)) {
        } else {
            break;
        }
        {
            uint _e26 = r_1;
            uint root = b_data[(roots + _e26)];
            if (((root < base) || (root >= (base + length_)))) {
                return false;
            }
            Node _e35 = read_buf1_(nodes_1, root);
            if (!((_e35.resident == 0u))) {
                bool _e43 = numbers(_e35.low);
                local_12 = !(_e43);
            } else {
                local_12 = true;
            }
            bool _e46 = local_12;
            if (!(_e46)) {
                bool _e51 = numbers(_e35.high);
                local_13 = !(_e51);
            } else {
                local_13 = true;
            }
            bool _e54 = local_13;
            if ((((_e54 || (_e35.low.x > _e35.high.x)) || (_e35.low.y > _e35.high.y)) || (_e35.low.z > _e35.high.z))) {
                return false;
            }
            if ((_e35.children != 0u)) {
                float _e79 = pixels(clip_3, _e35, params_1);
                local_14 = (_e79 > params_1.threshold);
            } else {
                local_14 = false;
            }
            bool _e83 = local_14;
            if (_e83) {
                return false;
            }
            bool _e90 = outside(clip_3, _e35.low.xyz, _e35.high.xyz, false);
            if (!(_e90)) {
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
    bool local_1 = false;
    bool local_2 = false;
    uint sum = 0u;
    uint stack[128] = uint[128](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    int i_4_ = 0;
    uint r = 0u;
    int top = 0;
    uint visits = 0u;
    float threshold = 0.0;
    bool local_3 = false;
    bool refine = false;
    uint c = 0u;
    uint c_1 = 0u;
    bool local_4 = false;
    Params params_2 = b_params;
    if ((id.x >= params_2.instances)) {
        return;
    }
    uint primitives = b_data[1];
    uint node_count = b_data[2];
    uint root_count = b_data[3];
    uint nodes_2 = b_data[5];
    uint _e20 = b_data[0];
    if (((((_e20 != 2u) || (primitives == 0u)) || (node_count == 0u)) || (root_count == 0u))) {
        wrong_buf0_();
        return;
    }
    Instance instance = b_instances[id.x];
    if ((instance.enabled == 0u)) {
        return;
    }
    if ((instance.primitive >= primitives)) {
        wrong_buf0_();
        return;
    }
    uint _e43 = b_data[4];
    uint p = ((_e43 / 4u) + (instance.primitive * 8u));
    uint base_1 = b_data[(p + 3u)];
    uint length_1 = b_data[(p + 4u)];
    uint root_base = b_data[(p + 5u)];
    uint r_end5_ = b_data[(p + 6u)];
    uint gpu_first = b_data[(p + 7u)];
    if ((((((gpu_first == 4294967295u) || (base_1 > node_count)) || (length_1 > (node_count - base_1))) || (root_base > root_count)) || (r_end5_ > (root_count - root_base)))) {
        wrong_buf0_();
        return;
    }
    uint _e89 = b_data[6];
    uint roots_1 = ((_e89 / 4u) + root_base);
    mat4x4 clip_4 = (params_2.view_projection * instance.world);
    if (((params_2.flags & 2u) != 0u)) {
        uint _e105 = b_mask[0];
        local = (_e105 == 0u);
    } else {
        local = false;
    }
    bool _e109 = local;
    if (_e109) {
        uint _e119 = b_mask[((params_2.previous + id.x) + 1u)];
        local_1 = (_e119 == 0u);
    } else {
        local_1 = false;
    }
    bool _e123 = local_1;
    if (_e123) {
        if (!(((params_2.flags & 4u) == 0u))) {
            bool _e132 = never_seen_buf2_(clip_4, params_2, nodes_2, roots_1, r_end5_, base_1, length_1);
            local_2 = _e132;
        } else {
            local_2 = true;
        }
        bool _e134 = local_2;
        if (_e134) {
            return;
        }
    }
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e147 = i_4_;
            i_4_ = (_e147 + 1);
        }
        loop_init_3 = false;
        int _e140 = i_4_;
        if ((_e140 < 128)) {
        } else {
            break;
        }
        {
            int _e143 = i_4_;
            stack[_e143] = 0u;
        }
    }
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            uint _e409 = r;
            r = (_e409 + 1u);
        }
        loop_init_4 = false;
        uint _e151 = r;
        if ((_e151 < r_end5_)) {
        } else {
            break;
        }
        {
            uint _e154 = r;
            uint root_1 = b_data[(roots_1 + _e154)];
            if (((root_1 < base_1) || (root_1 >= (base_1 + length_1)))) {
                wrong_buf0_();
                return;
            }
            stack[0] = root_1;
            top = 1;
            visits = 0u;
            while(true) {
                int _e167 = top;
                if ((_e167 > 0)) {
                } else {
                    break;
                }
                {
                    uint _e170 = visits;
                    visits = (_e170 + 1u);
                    int _e173 = top;
                    top = (_e173 - 1);
                    int _e176 = top;
                    uint at = stack[_e176];
                    uint _e179 = visits;
                    if (((_e179 > length_1) || (at >= node_count))) {
                        wrong_buf0_();
                        return;
                    }
                    Node _e183 = read_buf1_(nodes_2, at);
                    uint _e187 = atomicAdd(b_counters[2], 1u);
                    if ((_e183.resident == 0u)) {
                        wrong_buf0_();
                        return;
                    }
                    threshold = params_2.threshold;
                    bool kept = ((params_2.keep > 0.0) && (at < params_2.kept_nodes));
                    if ((kept && (params_2.previous != 0u))) {
                        float _e203 = threshold;
                        uint _e212 = b_before[at];
                        threshold = (_e203 * ((_e212 != 0u) ? (1.0 - params_2.keep) : (1.0 + params_2.keep)));
                    }
                    if ((_e183.children != 0u)) {
                        float _e222 = pixels(clip_4, _e183, params_2);
                        float _e223 = threshold;
                        local_3 = (_e222 > _e223);
                    } else {
                        local_3 = false;
                    }
                    bool _e226 = local_3;
                    refine = _e226;
                    bool _e228 = refine;
                    if (_e228) {
                        if ((((_e183.child < base_1) || (_e183.child >= (base_1 + length_1))) || (_e183.children > ((base_1 + length_1) - _e183.child)))) {
                            wrong_buf0_();
                            return;
                        }
                        uint c_end6_ = _e183.children;
                        c = 0u;
                        bool loop_init_5 = true;
                        while(true) {
                            if (!loop_init_5) {
                                uint _e263 = c;
                                c = (_e263 + 1u);
                            }
                            loop_init_5 = false;
                            uint _e244 = c;
                            if ((_e244 < c_end6_)) {
                            } else {
                                break;
                            }
                            {
                                uint _e250 = c;
                                uint _e258 = b_data[(((nodes_2 / 4u) + ((_e183.child + _e250) * 16u)) + 13u)];
                                if ((_e258 == 0u)) {
                                    refine = false;
                                    break;
                                }
                            }
                        }
                        bool _e265 = refine;
                        int _e266 = top;
                        if ((_e265 && ((uint(_e266) + _e183.children) > 128u))) {
                            wrong_buf0_();
                            return;
                        }
                    }
                    if (kept) {
                        bool _e275 = refine;
                        b_after[at] = uint(_e275);
                    }
                    bool _e277 = refine;
                    if (_e277) {
                        uint c_end7_ = _e183.children;
                        c_1 = 0u;
                        bool loop_init_6 = true;
                        while(true) {
                            if (!loop_init_6) {
                                uint _e296 = c_1;
                                c_1 = (_e296 + 1u);
                            }
                            loop_init_6 = false;
                            uint _e281 = c_1;
                            if ((_e281 < c_end7_)) {
                            } else {
                                break;
                            }
                            {
                                int _e283 = top;
                                uint _e284 = c_1;
                                uint _e293 = c_1;
                                stack[(_e283 + int(_e284))] = (((_e183.child + _e183.children) - 1u) - _e293);
                            }
                        }
                        int _e298 = top;
                        top = (_e298 + int(_e183.children));
                        continue;
                    }
                    if ((params_2.cull != 0u)) {
                        bool _e312 = outside(clip_4, _e183.low.xyz, _e183.high.xyz, false);
                        local_4 = _e312;
                    } else {
                        local_4 = false;
                    }
                    bool _e314 = local_4;
                    if (_e314) {
                        continue;
                    }
                    if (((_e183.indices == 0u) || (gpu_first > (4294967295u - _e183.first_index)))) {
                        wrong_buf0_();
                        return;
                    }
                    if ((params_2.most_indices != 0u)) {
                        uint _e326 = _e183.indices;
                        uint _e333 = sum;
                        if ((((_e326 - 3u * (_e326 / 3u)) != 0u) || (_e183.indices > (params_2.most_indices - _e333)))) {
                            wrong_buf0_();
                            return;
                        }
                        uint _e337 = sum;
                        sum = (_e337 + _e183.indices);
                    }
                    uint _e343 = atomicAdd(b_counters[0], 1u);
                    uint place = ((_e343 + 1u) - 1u);
                    if ((place >= params_2.room)) {
                        uint _e353 = atomicOr(b_counters[1], 1u);
                        continue;
                    }
                    uint first_1 = (gpu_first + _e183.first_index);
                    b_ranges[place].what = uvec4(instance.token, first_1, _e183.indices, _e183.material);
                    b_ranges[place].from = uvec4(at, instance.primitive, _e183.first_index, 0u);
                    if (((params_2.flags & 1u) != 0u)) {
                        b_draws[(place * 5u)] = _e183.indices;
                        b_draws[((place * 5u) + 1u)] = 1u;
                        b_draws[((place * 5u) + 2u)] = first_1;
                        b_draws[((place * 5u) + 3u)] = uint(params_2.base_vertex);
                        b_draws[((place * 5u) + 4u)] = 0u;
                    }
                }
            }
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Clear {
    uint count;
    uint each;
    uvec2 padding;
};
layout(std430, binding = 0) buffer Block0 { uint b_words[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Clear b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint k = 0u;
    Clear params_2 = b_params;
    if ((id_1.x >= params_2.count)) {
        return;
    }
    uint k_end8_ = params_2.each;
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            uint _e20 = k;
            k = (_e20 + 1u);
        }
        loop_init_2 = false;
        uint _e9 = k;
        if ((_e9 < k_end8_)) {
        } else {
            break;
        }
        {
            uint _e15 = k;
            b_words[((id_1.x * params_2.each) + _e15)] = 0u;
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Finish {
    uint room;
    uint draws;
    uint fallback;
    uint first_index;
    uint indices;
    int base_vertex;
    uint nodes;
    uint previous;
};
layout(std430, binding = 0) buffer Block0 { uint b_draws[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_counters[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_before[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_after[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Finish b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    bool local_5 = false;
    bool local_6 = false;
    uint old = 0u;
    Finish params_2 = b_params;
    uint _e5 = b_counters[1];
    if ((_e5 == 0u)) {
        uint _e12 = b_counters[3];
        local_5 = (_e12 == 0u);
    } else {
        local_5 = false;
    }
    bool _e16 = local_5;
    if (_e16) {
        uint _e21 = b_counters[0];
        local_6 = (_e21 <= params_2.room);
    } else {
        local_6 = false;
    }
    bool _e25 = local_6;
    if (_e25) {
        return;
    }
    uint i_2 = id_2.x;
    if ((i_2 < params_2.nodes)) {
        if ((params_2.previous != 0u)) {
            uint _e36 = b_before[i_2];
            old = _e36;
        }
        uint _e39 = old;
        b_after[i_2] = _e39;
    }
    if ((i_2 >= params_2.draws)) {
        return;
    }
    b_draws[(i_2 * 5u)] = 0u;
    b_draws[((i_2 * 5u) + 1u)] = 0u;
    if (((i_2 == 0u) && (params_2.fallback != 0u))) {
        b_draws[0] = params_2.indices;
        b_draws[1] = 1u;
        b_draws[2] = params_2.first_index;
        b_draws[3] = uint(params_2.base_vertex);
        b_draws[4] = 0u;
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 1, local_size_y = 1) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Selected {
    uvec4 what;
    uvec4 from;
};
struct Encode {
    uint room;
    uint commands;
    uint staged_first;
    uint staged;
    uint first_index;
    uint indices;
    uint base_vertex;
    uint token;
    uint primitive;
    uint material;
};
layout(std430, binding = 0) readonly buffer Block0 { Selected b_ranges[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_commands[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_status[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Encode b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    bool local_7 = false;
    bool failed = false;
    uint i = 0u;
    uint j = 0u;
    bool local_8 = false;
    uint i_1 = 0u;
    uint count = 0u;
    uint first = 0u;
    Encode params_2 = b_params;
    if ((id_3.x != 0u)) {
        return;
    }
    uint i_end9_ = b_counters[0];
    uint _e11 = b_counters[1];
    if (!((_e11 != 0u))) {
        uint _e19 = b_counters[3];
        local_7 = (_e19 != 0u);
    } else {
        local_7 = true;
    }
    bool _e23 = local_7;
    failed = (_e23 || (i_end9_ > params_2.room));
    bool _e28 = failed;
    if (!(_e28)) {
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                uint _e126 = i;
                i = (_e126 + 1u);
            }
            loop_init_2 = false;
            uint _e32 = i;
            if ((_e32 < i_end9_)) {
            } else {
                break;
            }
            {
                uint _e35 = i;
                uvec4 what = b_ranges[_e35].what;
                uint _e40 = i;
                uvec4 from = b_ranges[_e40].from;
                uint _e63 = what.z;
                if ((((((((((what.x != params_2.token) || (from.y != params_2.primitive)) || (what.w != params_2.material)) || (from.w != 0u)) || (what.z == 0u)) || ((_e63 - 3u * (_e63 / 3u)) != 0u)) || (from.z > params_2.staged)) || (what.z > (params_2.staged - from.z))) || (what.y != (params_2.staged_first + from.z)))) {
                    failed = true;
                }
                bool _e86 = failed;
                if (_e86) {
                    break;
                }
                uint j_end10_ = i;
                j = 0u;
                bool loop_init_3 = true;
                while(true) {
                    if (!loop_init_3) {
                        uint _e123 = j;
                        j = (_e123 + 1u);
                    }
                    loop_init_3 = false;
                    uint _e90 = j;
                    if ((_e90 < j_end10_)) {
                    } else {
                        break;
                    }
                    {
                        uint _e93 = j;
                        uvec4 other = b_ranges[_e93].from;
                        if (!((from.x == other.x))) {
                            uint _e106 = j;
                            uint _e110 = b_ranges[_e106].what.z;
                            local_8 = ((from.z < (other.z + _e110)) && (other.z < (from.z + what.z)));
                        } else {
                            local_8 = true;
                        }
                        bool _e120 = local_8;
                        if (_e120) {
                            failed = true;
                        }
                    }
                }
            }
        }
    }
    uint i_end11_ = params_2.commands;
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            uint _e203 = i_1;
            i_1 = (_e203 + 1u);
        }
        loop_init_4 = false;
        uint _e131 = i_1;
        if ((_e131 < i_end11_)) {
        } else {
            break;
        }
        {
            count = 0u;
            first = 0u;
            bool _e137 = failed;
            if (_e137) {
                uint _e138 = i_1;
                if ((_e138 == 0u)) {
                    count = params_2.indices;
                    first = params_2.first_index;
                }
            } else {
                uint _e143 = i_1;
                if ((_e143 < i_end9_)) {
                    uint _e146 = i_1;
                    uint _e150 = b_ranges[_e146].what.z;
                    count = _e150;
                    uint _e152 = i_1;
                    uint _e156 = b_ranges[_e152].what.y;
                    first = _e156;
                }
            }
            uint _e157 = count;
            bool used = (_e157 != 0u);
            uint _e161 = i_1;
            uint _e165 = count;
            b_commands[(_e161 * 5u)] = _e165;
            uint _e167 = i_1;
            b_commands[((_e167 * 5u) + 1u)] = (used ? 1u : 0u);
            uint _e177 = i_1;
            uint _e183 = first;
            b_commands[((_e177 * 5u) + 2u)] = _e183;
            uint _e185 = i_1;
            b_commands[((_e185 * 5u) + 3u)] = (used ? params_2.base_vertex : 0u);
            uint _e195 = i_1;
            b_commands[((_e195 * 5u) + 4u)] = 0u;
        }
    }
    bool _e209 = failed;
    b_status[0] = (_e209 ? 1u : 0u);
    return;
}

)")};

inline Kernel selectClusters() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19}), 8};
}

inline Kernel clear() {
    return {joined(kMetal, {0, 15, 16}),
            joined(kGlsl, {0, 20, 21, 22}), 1};
}

inline Kernel finish() {
    return {joined(kMetal, {0, 17, 18}),
            joined(kGlsl, {0, 23, 24, 25, 26, 27, 28}), 4};
}

inline Kernel encode() {
    return {joined(kMetal, {0, 4, 19, 20}),
            joined(kGlsl, {29, 30, 24, 31, 32, 33, 34}), 4, 1, 1, 0, 0};
}

} // namespace nemi::compute::strata_select
