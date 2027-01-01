// Made by tools/fledge/shaders.py from box_rotations.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::box_rotations {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    float4 low;
    float4 scale;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint none() {
    return uint(4294967295u);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* parents [[buffer(0)]], device uint* depth [[buffer(1)]], device atomic_uint* counter [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint d = uint(0);
    uint at = i;
    while (d < 4096u) {
        if (parents[at] == none()) {
            break;
        }
        at = parents[at];
        d = d + 1u;
    }
    depth[i] = select(none(), d, at == 0u);
    if (at == 0u) {
        atomic_fetch_max_explicit(&counter[1], d, memory_order_relaxed);
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct S1_Node {
    float4 low;
    float4 high;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint area(float4 low, float4 high, float4 from, float4 scale) {
    float3 a = clamp(floor((low.xyz - from.xyz) * scale.xyz), float3(0.0f), float3(1024.0f));
    float3 b = clamp(ceil((high.xyz - from.xyz) * scale.xyz), float3(0.0f), float3(1024.0f));
    uint x = uint(b.x) - uint(a.x);
    uint y = uint(b.y) - uint(a.y);
    uint z = uint(b.z) - uint(a.z);
    return ((x * y) + (y * z)) + (z * x);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device S1_Node* nodes [[buffer(0)]], device uint* parents [[buffer(1)]], const device uint* depth [[buffer(2)]], device atomic_uint* counter [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    if (depth[i] != params.info.y) {
        return;
    }
    uint left = nodes[i].info.z;
    uint right = nodes[i].info.w;
    if (left == none()) {
        return;
    }
    int best = 0;
    uint best_area = uint(0);
    for (int turn = 1, turn_end1 = 5; turn < turn_end1; turn++) {
        uint inner = select(left, right, turn <= 2);
        uint moved = select(right, left, turn <= 2);
        if (nodes[inner].info.z == none()) {
            continue;
        }
        uint keep = select(nodes[inner].info.z, nodes[inner].info.w, (turn & 1) != 0);
        uint now = area(nodes[inner].low, nodes[inner].high, params.low, params.scale);
        uint next = area(min(nodes[moved].low, nodes[keep].low), max(nodes[moved].high, nodes[keep].high), params.low, params.scale);
        if ((next < now) && ((best == 0) || (next < best_area))) {
            best = turn;
            best_area = next;
        }
    }
    if (best == 0) {
        return;
    }
    uint inner = select(left, right, best <= 2);
    uint other = select(right, left, best <= 2);
    uint4 below = nodes[inner].info;
    uint up = uint(0);
    if ((best & 1) != 0) {
        up = below.z;
        below.z = other;
    } else {
        up = below.w;
        below.w = other;
    }
    nodes[inner].info = below;
    nodes[inner].low = float4(min(nodes[below.z].low.xyz, nodes[below.w].low.xyz), nodes[inner].low.w);
    nodes[inner].high = float4(max(nodes[below.z].high.xyz, nodes[below.w].high.xyz), nodes[inner].high.w);
    if (best <= 2) {
        nodes[i].info.z = up;
    } else {
        nodes[i].info.w = up;
    }
    parents[up] = i;
    parents[other] = inner;
    atomic_fetch_add_explicit(&counter[0], uint(1), memory_order_relaxed);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    vec4 low;
    vec4 scale;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_parents[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_depth[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_counter[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uint none() {
    return 4294967295u;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint d = 0u;
    uint at = 0u;
    uint i = id.x;
    uint _e5 = b_params.info.x;
    if ((i >= _e5)) {
        return;
    }
    at = i;
    while(true) {
        uint _e10 = d;
        if ((_e10 < 4096u)) {
        } else {
            break;
        }
        {
            uint _e14 = at;
            uint _e16 = b_parents[_e14];
            uint _e17 = none();
            if ((_e16 == _e17)) {
                break;
            }
            uint _e20 = at;
            uint _e22 = b_parents[_e20];
            at = _e22;
            uint _e23 = d;
            d = (_e23 + 1u);
        }
    }
    uint _e28 = none();
    uint _e29 = d;
    uint _e30 = at;
    b_depth[i] = ((_e30 == 0u) ? _e29 : _e28);
    uint _e34 = at;
    if ((_e34 == 0u)) {
        uint _e39 = d;
        uint _e40 = atomicMax(b_counter[1], _e39);
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    vec4 low;
    vec4 scale;
};
struct S1_Node {
    vec4 low;
    vec4 high;
    uvec4 info;
};
layout(std430, binding = 0) buffer Block0 { S1_Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_parents[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_depth[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_counter[]; };

)"),
NEMI_COMPUTE_GLSL(R"(uint area(vec4 low, vec4 high, vec4 from, vec4 scale) {
    vec3 a = clamp(floor(((low.xyz - from.xyz) * scale.xyz)), vec3(0.0), vec3(1024.0));
    vec3 b = clamp(ceil(((high.xyz - from.xyz) * scale.xyz)), vec3(0.0), vec3(1024.0));
    uint x = (uint(b.x) - uint(a.x));
    uint y = (uint(b.y) - uint(a.y));
    uint z = (uint(b.z) - uint(a.z));
    return (((x * y) + (y * z)) + (z * x));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    int best = 0;
    uint best_area = 0u;
    int turn = 1;
    uvec4 below = uvec4(0u);
    uint up = 0u;
    Params params = b_params;
    uint i = id_1.x;
    if ((i >= params.info.x)) {
        return;
    }
    uint _e9 = b_depth[i];
    if ((_e9 != params.info.y)) {
        return;
    }
    uint left = b_nodes[i].info.z;
    uint right = b_nodes[i].info.w;
    uint _e23 = none();
    if ((left == _e23)) {
        return;
    }
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e107 = turn;
            turn = (_e107 + 1);
        }
        loop_init = false;
        int _e32 = turn;
        if ((_e32 < 5)) {
        } else {
            break;
        }
        {
            int _e34 = turn;
            uint inner = ((_e34 <= 2) ? right : left);
            int _e38 = turn;
            uint moved = ((_e38 <= 2) ? left : right);
            uint _e46 = b_nodes[inner].info.z;
            uint _e47 = none();
            if ((_e46 == _e47)) {
                continue;
            }
            uint _e53 = b_nodes[inner].info.z;
            uint _e58 = b_nodes[inner].info.w;
            int _e59 = turn;
            uint keep = (((_e59 & 1) != 0) ? _e58 : _e53);
            vec4 _e68 = b_nodes[inner].low;
            vec4 _e72 = b_nodes[inner].high;
            uint _e75 = area(_e68, _e72, params.low, params.scale);
            vec4 _e79 = b_nodes[moved].low;
            vec4 _e83 = b_nodes[keep].low;
            vec4 _e88 = b_nodes[moved].high;
            vec4 _e92 = b_nodes[keep].high;
            uint _e96 = area(min(_e79, _e83), max(_e88, _e92), params.low, params.scale);
            int _e98 = best;
            uint _e101 = best_area;
            if (((_e96 < _e75) && ((_e98 == 0) || (_e96 < _e101)))) {
                int _e105 = turn;
                best = _e105;
                best_area = _e96;
            }
        }
    }
    int _e109 = best;
    if ((_e109 == 0)) {
        return;
    }
    int _e112 = best;
    uint inner_1 = ((_e112 <= 2) ? right : left);
    int _e116 = best;
    uint other = ((_e116 <= 2) ? left : right);
    uvec4 _e123 = b_nodes[inner_1].info;
    below = _e123;
    int _e127 = best;
    if (((_e127 & 1) != 0)) {
        uint _e133 = below.z;
        up = _e133;
        below.z = other;
    } else {
        uint _e136 = below.w;
        up = _e136;
        below.w = other;
    }
    uvec4 _e141 = below;
    b_nodes[inner_1].info = _e141;
    uint _e147 = below.z;
    vec4 _e150 = b_nodes[_e147].low;
    uint _e154 = below.w;
    vec4 _e157 = b_nodes[_e154].low;
    float _e164 = b_nodes[inner_1].low.w;
    b_nodes[inner_1].low = vec4(min(_e150.xyz, _e157.xyz), _e164);
    uint _e171 = below.z;
    vec4 _e174 = b_nodes[_e171].high;
    uint _e178 = below.w;
    vec4 _e181 = b_nodes[_e178].high;
    float _e188 = b_nodes[inner_1].high.w;
    b_nodes[inner_1].high = vec4(max(_e174.xyz, _e181.xyz), _e188);
    int _e190 = best;
    if ((_e190 <= 2)) {
        uint _e197 = up;
        b_nodes[i].info.z = _e197;
    } else {
        uint _e202 = up;
        b_nodes[i].info.w = _e202;
    }
    uint _e204 = up;
    b_parents[_e204] = i;
    b_parents[other] = inner_1;
    uint _e211 = atomicAdd(b_counter[0], 1u);
    return;
}

)")};

inline Kernel depths() {
    return {joined(kMetal, {0, 1, 2, 3}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6}), 3};
}

inline Kernel turns() {
    return {joined(kMetal, {0, 4, 1, 2, 5, 6}),
            joined(kGlsl, {0, 7, 8, 9, 10, 4, 5, 11, 12}), 4};
}

} // namespace nemi::compute::box_rotations
