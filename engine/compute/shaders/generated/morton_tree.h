// Made by tools/fledge/shaders.py from morton_tree.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::morton_tree {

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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint spread(uint x) {
    uint v = x & 1023u;
    v = (v | (v << 16)) & 50331903u;
    v = (v | (v << 8)) & 50393103u;
    v = (v | (v << 4)) & 51130563u;
    return (v | (v << 2)) & 153391689u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint code(uint x, uint y, uint z) {
    return (spread(x) | (spread(y) << 1)) | (spread(z) << 2);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Bounds* boxes [[buffer(0)]], device uint2* pairs [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    float3 low = boxes[i].low.xyz;
    float3 high = boxes[i].high.xyz;
    uint key = uint(4294967295u);
    if (valid(low, high)) {
        float3 center = low * 0.5f + high * 0.5f;
        float3 size_ = max(params.high.xyz - params.low.xyz, float3(1e-12f));
        float3 q = clamp((center - params.low.xyz) / size_, float3(0.0f), float3(1.0f)) * 1023.0f;
        key = code(uint(q.x), uint(q.y), uint(q.z));
    }
    pairs[i] = uint2(key, i);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool before(uint2 a, uint2 b) {
    return (a.x < b.x) || ((a.x == b.x) && (a.y < b.y));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint merged_place_from_buf0(const device uint2* pairs, uint first, uint i, uint count, uint width) {
    uint base = i / (2u * width) * (2u * width);
    uint mid = min(base + width, count);
    uint end = min(base + (2u * width), count);
    bool left = i < mid;
    uint other = select(base, mid, left);
    uint2 key = pairs[first + i];
    uint low = other;
    uint high = select(mid, end, left);
    while (low < high) {
        uint m = low + (high - low) / 2u;
        if (before(pairs[first + m], key)) {
            low = m + 1u;
        } else {
            high = m;
        }
    }
    return (base + (i - select(mid, base, left))) + (low - other);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint merged_place_buf1(const device uint2* pairs, uint i, uint count, uint width) {
    return merged_place_from_buf0(pairs, 0u, i, count, width);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint2* from [[buffer(0)]], device uint2* to [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    to[merged_place_buf1(from, i, params.info.x, params.info.y)] = from[i];
}

)"),
NEMI_MSL_SOURCE(R"(struct S1_Item {
    float4 low;
    float4 high;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Bounds* boxes [[buffer(0)]], const device uint2* pairs [[buffer(1)]], device S1_Item* entries [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint j = pairs[i].y;
    S1_Item entry = S1_Item{float4(1.0f), float4(0.0f), uint4(j, 0u, 0u, 0u)};
    if (j < params.info.x) {
        entry.low = boxes[j].low;
        entry.high = boxes[j].high;
    }
    entries[i] = entry;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Item empty() {
    return S1_Item{float4(0.0f), float4(0.0f), uint4(0u)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Item join(S1_Item node, S1_Item child, bool first) {
    S1_Item n = node;
    n.info.w = n.info.w | child.info.w;
    n.low = select(min(n.low, child.low), child.low, first);
    n.high = select(max(n.high, child.high), child.high, first);
    return n;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Item child_of(float3 low, float3 high) {
    S1_Item child = empty();
    if (valid(low, high)) {
        child.low = float4(low, 0.0f);
        child.high = float4(high, 0.0f);
    } else {
        child.info.w = uint(1);
    }
    return child;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Item* entries [[buffer(0)]], device S1_Item* made [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.y) {
        return;
    }
    uint first = i * 8u;
    uint count = min(uint(8), params.info.x - first);
    S1_Item leaf = empty();
    leaf.info = uint4(first, count, 0u, 0u);
    for (int j = 0, j_end2 = int(count); j < j_end2; j++) {
        uint at = first + uint(j);
        leaf = join(leaf, child_of(entries[at].low.xyz, entries[at].high.xyz), j == 0);
    }
    made[i] = leaf;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint nodes_of(uint n) {
    if (n == 1u) {
        return uint(1);
    }
    if (n <= 8u) {
        return 1u + n;
    }
    return ((1u + n) + (n + 7u) / 8u) - select(uint(0), uint(1), (n % 8u) == 1u);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Item* made [[buffer(0)]], device S1_Item* nodes [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.z) {
        return;
    }
    uint first = i * 64u;
    uint count = min(uint(64), params.info.y - first);
    uint start = params.info.z + (i * 73u);
    uint end = start + nodes_of(count);
    S1_Item entry = empty();
    entry.info = uint4(start, 0u, end, 0u);
    nodes[i] = entry;
    if (count == 1u) {
        S1_Item leaf = made[first];
        leaf.info.z = end;
        nodes[start] = leaf;
        return;
    }
    S1_Item root = empty();
    uint at = start + 1u;
    uint size_ = select(uint(8), uint(1), count <= 8u);
    uint g = uint(0);
    while (g < count) {
        uint n = min(size_, count - g);
        uint group_at = at;
        if (n > 1u) {
            at = at + 1u;
        }
        S1_Item parent = empty();
        for (int j = 0, j_end1 = int(n); j < j_end1; j++) {
            S1_Item leaf = made[(first + g) + uint(j)];
            leaf.info.z = at + 1u;
            nodes[at] = leaf;
            at = at + 1u;
            parent = join(parent, leaf, j == 0);
        }
        if (n > 1u) {
            parent.info.z = at;
            nodes[group_at] = parent;
        }
        root = join(root, parent, g == 0u);
        g = g + size_;
    }
    root.info.z = end;
    nodes[start] = root;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint2* pairs [[buffer(0)]], device uint* places [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint j = pairs[i].y;
    if (j < params.info.x) {
        places[j] = i;
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* flags [[buffer(0)]], constant Params& params [[buffer(8)]]) {
    if (id.x <= params.info.y) {
        flags[id.x] = uint(0);
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* moved [[buffer(0)]], const device uint* places [[buffer(1)]], const device S1_Item* entries [[buffer(2)]], device atomic_uint* flags [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.w) {
        return;
    }
    uint j = moved[i];
    uint flag = uint(0);
    if (j < params.info.x) {
        uint at = places[j];
        if (at < params.info.x) {
            if (entries[at].info.x == j) {
                flag = 1u + at / 8u;
            }
        }
    }
    atomic_fetch_or_explicit(&flags[int(flag)], uint(1), memory_order_relaxed);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint leaf_node(uint leaf, uint leaves_var, uint trees_var) {
    uint r = leaf / 64u;
    uint local = leaf % 64u;
    uint count = min(uint(64), leaves_var - (r * 64u));
    uint start = trees_var + (r * 73u);
    if (count == 1u) {
        return start;
    }
    if (count <= 8u) {
        return (start + 1u) + local;
    }
    uint g = local / 8u * 8u;
    return ((((start + 1u) + g) + g / 8u) + select(uint(0), uint(1), min(uint(8), count - g) > 1u)) + (local - g);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* flags [[buffer(0)]], const device S1_Bounds* boxes [[buffer(1)]], device S1_Item* entries [[buffer(2)]], device S1_Item* nodes [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.y) {
        return;
    }
    if ((flags[0] == 0u) && (flags[i + 1u] == 0u)) {
        return;
    }
    uint first = i * 8u;
    uint count = min(uint(8), params.info.x - first);
    uint at = leaf_node(i, params.info.y, params.info.z);
    S1_Item leaf = empty();
    leaf.info = uint4(first, count, at + 1u, 0u);
    for (int j = 0, j_end2 = int(count); j < j_end2; j++) {
        S1_Item entry = entries[first + uint(j)];
        entry.low = float4(1.0f);
        entry.high = float4(0.0f);
        if (entry.info.x < params.info.x) {
            entry.low = boxes[entry.info.x].low;
            entry.high = boxes[entry.info.x].high;
        }
        entries[first + uint(j)] = entry;
        leaf = join(leaf, child_of(entry.low.xyz, entry.high.xyz), j == 0);
    }
    nodes[at] = leaf;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* flags [[buffer(0)]], device S1_Item* nodes [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.z) {
        return;
    }
    uint first = i * 64u;
    uint count = min(uint(64), params.info.y - first);
    bool every = flags[0] != 0u;
    bool changed = every;
    for (int j = 0, j_end1 = int(count); j < j_end1; j++) {
        if (flags[(first + uint(j)) + 1u] != 0u) {
            changed = true;
        }
    }
    if ((!changed) || (count == 1u)) {
        return;
    }
    uint start = params.info.z + (i * 73u);
    S1_Item root = empty();
    uint size_ = select(uint(8), uint(1), count <= 8u);
    uint g = uint(0);
    while (g < count) {
        uint n = min(size_, count - g);
        uint at = leaf_node(first + g, params.info.y, params.info.z);
        S1_Item parent = empty();
        if (n == 1u) {
            parent = nodes[at];
        } else {
            bool group_changed = every;
            for (int j = 0, j_end2 = int(n); j < j_end2; j++) {
                if (flags[((first + g) + uint(j)) + 1u] != 0u) {
                    group_changed = true;
                }
            }
            if (group_changed) {
                for (int j = 0, j_end3 = int(n); j < j_end3; j++) {
                    parent = join(parent, nodes[at + uint(j)], j == 0);
                }
                parent.info.z = at + n;
                nodes[at - 1u] = parent;
            } else {
                parent = nodes[at - 1u];
            }
        }
        root = join(root, parent, g == 0u);
        g = g + size_;
    }
    root.info.z = start + nodes_of(count);
    nodes[start] = root;
}

)"),
NEMI_MSL_SOURCE(R"(struct Packed {
    uint4 a;
    uint4 b;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Packed pack_node(S1_Item node, float4 frame_low, float4 frame_high) {
    Packed out = Packed{uint4(0u), node.info};
    if (node.info.w != 0u) {
        return out;
    }
    if ((!valid(frame_low.xyz, frame_high.xyz)) || (!valid(node.low.xyz, node.high.xyz))) {
        out.b.w = uint(1);
        return out;
    }
    for (int a = 0, a_end2 = 3; a < a_end2; a++) {
        float from = frame_low[a];
        float to = frame_high[a];
        float size_ = to - from;
        if ((node.low[a] < from) || (node.high[a] > to)) {
            out.b.w = uint(1);
            return out;
        }
        uint low = uint(0);
        uint high = uint(65535);
        if (size_ > 1e-30f) {
            float ql = clamp((node.low[a] - from) / size_, 0.0f, 1.0f) * 65535.0f;
            float qh = clamp((node.high[a] - from) / size_, 0.0f, 1.0f) * 65535.0f;
            low = uint(max(0.0f, floor(ql) - 2.0f));
            high = uint(min(65535.0f, ceil(qh) + 2.0f));
        }
        float pad = (abs(from) + abs(to) + abs(size_)) * 1e-6f + 5e-31f;
        float read_low = from + size_ * (float(low) * (1.0f / 65535.0f)) - pad;
        float read_high = from + size_ * (float(high) * (1.0f / 65535.0f)) + pad;
        if (!((read_low <= node.low[a]) && (read_high >= node.high[a]))) {
            out.b.w = uint(1);
            return out;
        }
        out.a[a] = low | (high << 16);
    }
    return out;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Item* nodes [[buffer(0)]], device Packed* packed [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.z) {
        return;
    }
    uint count = min(uint(64), params.info.y - (i * 64u));
    uint start = params.info.z + (i * 73u);
    uint end = start + nodes_of(count);
    float4 low = nodes[start].low;
    float4 high = nodes[start].high;
    packed[i] = Packed{uint4(as_type<uint>(low.x), as_type<uint>(low.y), as_type<uint>(low.z), as_type<uint>(high.x)), uint4(as_type<uint>(high.y), as_type<uint>(high.z), start, end)};
    for (int at = int(start), at_end3 = int(end); at < at_end3; at++) {
        packed[at] = pack_node(nodes[at], low, high);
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
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Bounds b_boxes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uvec2 b_pairs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool finite(vec3 v) {
    int k = 0;
    bool local_1 = false;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e26 = k;
            k = (_e26 + 1);
        }
        loop_init = false;
        int _e4 = k;
        if ((_e4 < 3)) {
        } else {
            break;
        }
        {
            int _e6 = k;
            if (!(((floatBitsToUint(v[_e6]) & 2147483647u) > 2139095039u))) {
                int _e16 = k;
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
NEMI_COMPUTE_GLSL(R"(uint spread(uint x) {
    uint v_1 = 0u;
    v_1 = (x & 1023u);
    uint _e4 = v_1;
    uint _e5 = v_1;
    v_1 = ((_e4 | (_e5 << 16u)) & 50331903u);
    uint _e11 = v_1;
    uint _e12 = v_1;
    v_1 = ((_e11 | (_e12 << 8u)) & 50393103u);
    uint _e18 = v_1;
    uint _e19 = v_1;
    v_1 = ((_e18 | (_e19 << 4u)) & 51130563u);
    uint _e25 = v_1;
    uint _e26 = v_1;
    return ((_e25 | (_e26 << 2u)) & 153391689u);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint key = 4294967295u;
    Params params = b_params;
    uint i_2 = id.x;
    if ((i_2 >= params.info.x)) {
        return;
    }
    vec4 _e10 = b_boxes[i_2].low;
    vec3 low_4 = _e10.xyz;
    vec4 _e15 = b_boxes[i_2].high;
    vec3 high_4 = _e15.xyz;
    bool _e19 = valid(low_4, high_4);
    if (_e19) {
        vec3 center = ((low_4 * 0.5) + (high_4 * 0.5));
        vec3 size_1 = max((params.high.xyz - params.low.xyz), vec3(1e-12));
        vec3 q = (clamp(((center - params.low.xyz) / size_1), vec3(0.0), vec3(1.0)) * 1023.0);
        uint x_2_ = uint(q.x);
        uint y_3_ = uint(q.y);
        uint z_4_ = uint(q.z);
        uint _e50 = spread(x_2_);
        uint _e51 = spread(y_3_);
        uint _e55 = spread(z_4_);
        key = ((_e50 | (_e51 << 1u)) | (_e55 << 2u));
    }
    uint _e61 = key;
    b_pairs[i_2] = uvec2(_e61, i_2);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    vec4 low;
    vec4 high;
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec2 b_from[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uvec2 b_to[]; };

)"),
NEMI_COMPUTE_GLSL(R"(uint merged_place_from_buf0_(uint first, uint i, uint count, uint width) {
    uint low_1 = 0u;
    uint high_1 = 0u;
    uint base = ((i / (2u * width)) * (2u * width));
    uint mid = min((base + width), count);
    uint end = min((base + (2u * width)), count);
    bool left = (i < mid);
    uint other = (left ? mid : base);
    uvec2 b_6_ = b_from[(first + i)];
    low_1 = other;
    high_1 = (left ? end : mid);
    while(true) {
        uint _e25 = low_1;
        uint _e26 = high_1;
        if ((_e25 < _e26)) {
        } else {
            break;
        }
        {
            uint _e28 = low_1;
            uint _e29 = high_1;
            uint _e30 = low_1;
            uint m = (_e28 + ((_e29 - _e30) / 2u));
            uvec2 a_5_ = b_from[(first + m)];
            if (((a_5_.x < b_6_.x) || ((a_5_.x == b_6_.x) && (a_5_.y < b_6_.y)))) {
                low_1 = (m + 1u);
            } else {
                high_1 = m;
            }
        }
    }
    uint _e55 = low_1;
    return ((base + (i - (left ? base : mid))) + (_e55 - other));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint merged_place_buf1_(uint i_1, uint count_1, uint width_1) {
    uint _e4 = merged_place_from_buf0_(0u, i_1, count_1, width_1);
    return _e4;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    Params params = b_params;
    uint i_2 = id_1.x;
    if ((i_2 >= params.info.x)) {
        return;
    }
    uint _e12 = merged_place_buf1_(i_2, params.info.x, params.info.y);
    uvec2 _e16 = b_from[i_2];
    b_to[_e12] = _e16;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Bounds {
    vec4 low;
    vec4 high;
};
struct Params {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct S1_Item {
    vec4 low;
    vec4 high;
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Bounds b_boxes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec2 b_pairs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { S1_Item b_entries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    S1_Item entry = S1_Item(vec4(0.0), vec4(0.0), uvec4(0u));
    Params params = b_params;
    uint i_2 = id_2.x;
    if ((i_2 >= params.info.x)) {
        return;
    }
    uint j_6 = b_pairs[i_2].y;
    entry = S1_Item(vec4(1.0), vec4(0.0), uvec4(j_6, 0u, 0u, 0u));
    if ((j_6 < params.info.x)) {
        vec4 _e28 = b_boxes[j_6].low;
        entry.low = _e28;
        vec4 _e33 = b_boxes[j_6].high;
        entry.high = _e33;
    }
    S1_Item _e36 = entry;
    b_entries[i_2] = _e36;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct S1_Item {
    vec4 low;
    vec4 high;
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Item b_entries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { S1_Item b_made[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Item empty() {
    return S1_Item(vec4(0.0), vec4(0.0), uvec4(0u));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Item join(S1_Item node, S1_Item child, bool first_1) {
    S1_Item n = S1_Item(vec4(0.0), vec4(0.0), uvec4(0u));
    n = node;
    uint _e8 = n.info.w;
    n.info.w = (_e8 | child.info.w);
    vec4 _e14 = n.low;
    n.low = (first_1 ? child.low : min(_e14, child.low));
    vec4 _e21 = n.high;
    n.high = (first_1 ? child.high : max(_e21, child.high));
    S1_Item _e26 = n;
    return _e26;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Item child_of(vec3 low_2, vec3 high_2) {
    S1_Item child_1 = S1_Item(vec4(0.0), vec4(0.0), uvec4(0u));
    S1_Item _e2 = empty();
    child_1 = _e2;
    bool _e4 = valid(low_2, high_2);
    if (_e4) {
        child_1.low = vec4(low_2, 0.0);
        child_1.high = vec4(high_2, 0.0);
    } else {
        child_1.info.w = 1u;
    }
    S1_Item _e14 = child_1;
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    S1_Item leaf = S1_Item(vec4(0.0), vec4(0.0), uvec4(0u));
    int j = 0;
    Params params = b_params;
    uint i_2 = id_3.x;
    if ((i_2 >= params.info.y)) {
        return;
    }
    uint first_2 = (i_2 * 8u);
    uint count_3 = min(8u, (params.info.x - first_2));
    S1_Item _e14 = empty();
    leaf = _e14;
    leaf.info = uvec4(first_2, count_3, 0u, 0u);
    int j_end7_ = int(count_3);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e45 = j;
            j = (_e45 + 1);
        }
        loop_init_2 = false;
        int _e23 = j;
        if ((_e23 < j_end7_)) {
        } else {
            break;
        }
        {
            int _e25 = j;
            uint at_2 = (first_2 + uint(_e25));
            S1_Item _e28 = leaf;
            vec4 _e32 = b_entries[at_2].low;
            vec4 _e37 = b_entries[at_2].high;
            S1_Item _e39 = child_of(_e32.xyz, _e37.xyz);
            int _e40 = j;
            S1_Item _e43 = join(_e28, _e39, (_e40 == 0));
            leaf = _e43;
        }
    }
    S1_Item _e49 = leaf;
    b_made[i_2] = _e49;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct S1_Item {
    vec4 low;
    vec4 high;
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Item b_made[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { S1_Item b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(uint nodes_of(uint n_1) {
    if ((n_1 == 1u)) {
        return 1u;
    }
    if ((n_1 <= 8u)) {
        return (1u + n_1);
    }
    return (((1u + n_1) + ((n_1 + 7u) / 8u)) - (((n_1 - 8u * (n_1 / 8u)) == 1u) ? 1u : 0u));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    S1_Item entry_1 = S1_Item(vec4(0.0), vec4(0.0), uvec4(0u));
    S1_Item leaf_1 = S1_Item(vec4(0.0), vec4(0.0), uvec4(0u));
    S1_Item root = S1_Item(vec4(0.0), vec4(0.0), uvec4(0u));
    uint at = 0u;
    uint g = 0u;
    S1_Item parent = S1_Item(vec4(0.0), vec4(0.0), uvec4(0u));
    int j_1 = 0;
    S1_Item leaf_2 = S1_Item(vec4(0.0), vec4(0.0), uvec4(0u));
    Params params = b_params;
    uint i_2 = id_4.x;
    if ((i_2 >= params.info.z)) {
        return;
    }
    uint first_2 = (i_2 * 64u);
    uint count_3 = min(64u, (params.info.y - first_2));
    uint start_1 = (params.info.z + (i_2 * 73u));
    uint _e19 = nodes_of(count_3);
    uint end = (start_1 + _e19);
    S1_Item _e21 = empty();
    entry_1 = _e21;
    entry_1.info = uvec4(start_1, 0u, end, 0u);
    S1_Item _e29 = entry_1;
    b_nodes[i_2] = _e29;
    if ((count_3 == 1u)) {
        S1_Item _e34 = b_made[first_2];
        leaf_1 = _e34;
        leaf_1.info.z = end;
        S1_Item _e40 = leaf_1;
        b_nodes[start_1] = _e40;
        return;
    }
    S1_Item _e41 = empty();
    root = _e41;
    at = (start_1 + 1u);
    uint size_1 = ((count_3 <= 8u) ? 1u : 8u);
    while(true) {
        uint _e53 = g;
        if ((_e53 < count_3)) {
        } else {
            break;
        }
        {
            uint _e55 = g;
            uint n_2 = min(size_1, (count_3 - _e55));
            uint group_at = at;
            if ((n_2 > 1u)) {
                uint _e61 = at;
                at = (_e61 + 1u);
            }
            S1_Item _e64 = empty();
            parent = _e64;
            int j_end8_ = int(n_2);
            j_1 = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e99 = j_1;
                    j_1 = (_e99 + 1);
                }
                loop_init_2 = false;
                int _e69 = j_1;
                if ((_e69 < j_end8_)) {
                } else {
                    break;
                }
                {
                    uint _e72 = g;
                    int _e74 = j_1;
                    S1_Item _e78 = b_made[((first_2 + _e72) + uint(_e74))];
                    leaf_2 = _e78;
                    uint _e82 = at;
                    leaf_2.info.z = (_e82 + 1u);
                    uint _e86 = at;
                    S1_Item _e88 = leaf_2;
                    b_nodes[_e86] = _e88;
                    uint _e89 = at;
                    at = (_e89 + 1u);
                    S1_Item _e92 = parent;
                    S1_Item _e93 = leaf_2;
                    int _e94 = j_1;
                    S1_Item _e97 = join(_e92, _e93, (_e94 == 0));
                    parent = _e97;
                }
            }
            if ((n_2 > 1u)) {
                uint _e105 = at;
                parent.info.z = _e105;
                S1_Item _e108 = parent;
                b_nodes[group_at] = _e108;
            }
            S1_Item _e109 = root;
            S1_Item _e110 = parent;
            uint _e111 = g;
            S1_Item _e114 = join(_e109, _e110, (_e111 == 0u));
            root = _e114;
            uint _e115 = g;
            g = (_e115 + size_1);
        }
    }
    root.info.z = end;
    S1_Item _e121 = root;
    b_nodes[start_1] = _e121;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    vec4 low;
    vec4 high;
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec2 b_pairs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_places[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_5 = gl_GlobalInvocationID;
    Params params = b_params;
    uint i_2 = id_5.x;
    if ((i_2 >= params.info.x)) {
        return;
    }
    uint j_6 = b_pairs[i_2].y;
    if ((j_6 < params.info.x)) {
        b_places[j_6] = i_2;
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    vec4 low;
    vec4 high;
    uvec4 info;
};
layout(std430, binding = 0) buffer Block0 { uint b_flags[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_6 = gl_GlobalInvocationID;
    uint _e5 = b_params.info.y;
    if ((id_6.x <= _e5)) {
        b_flags[id_6.x] = 0u;
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct S1_Item {
    vec4 low;
    vec4 high;
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_moved[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_places[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { S1_Item b_entries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_flags[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_7 = gl_GlobalInvocationID;
    uint flag = 0u;
    Params params = b_params;
    uint i_2 = id_7.x;
    if ((i_2 >= params.info.w)) {
        return;
    }
    uint j_6 = b_moved[i_2];
    if ((j_6 < params.info.x)) {
        uint at_2 = b_places[j_6];
        if ((at_2 < params.info.x)) {
            uint _e25 = b_entries[at_2].info.x;
            if ((_e25 == j_6)) {
                flag = (1u + (at_2 / 8u));
            }
        }
    }
    uint _e32 = flag;
    uint _e36 = atomicOr(b_flags[int(_e32)], 1u);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Bounds {
    vec4 low;
    vec4 high;
};
struct Params {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct S1_Item {
    vec4 low;
    vec4 high;
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_flags[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { S1_Bounds b_boxes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { S1_Item b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(uint leaf_node(uint leaf_4, uint leaves_var, uint trees_var) {
    uint r = (leaf_4 / 64u);
    uint local_6 = (leaf_4 - 64u * (leaf_4 / 64u));
    uint count_2 = min(64u, (leaves_var - (r * 64u)));
    uint start = (trees_var + (r * 73u));
    if ((count_2 == 1u)) {
        return start;
    }
    if ((count_2 <= 8u)) {
        return ((start + 1u) + local_6);
    }
    uint g_2 = ((local_6 / 8u) * 8u);
    return (((((start + 1u) + g_2) + (g_2 / 8u)) + ((min(8u, (count_2 - g_2)) > 1u) ? 1u : 0u)) + (local_6 - g_2));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_8 = gl_GlobalInvocationID;
    bool local = false;
    S1_Item leaf_3 = S1_Item(vec4(0.0), vec4(0.0), uvec4(0u));
    int j_2 = 0;
    S1_Item entry_2 = S1_Item(vec4(0.0), vec4(0.0), uvec4(0u));
    Params params = b_params;
    uint i_2 = id_8.x;
    if ((i_2 >= params.info.y)) {
        return;
    }
    uint _e9 = b_flags[0];
    if ((_e9 == 0u)) {
        uint _e18 = b_flags[(i_2 + 1u)];
        local = (_e18 == 0u);
    } else {
        local = false;
    }
    bool _e22 = local;
    if (_e22) {
        return;
    }
    uint first_2 = (i_2 * 8u);
    uint count_3 = min(8u, (params.info.x - first_2));
    uint _e34 = leaf_node(i_2, params.info.y, params.info.z);
    S1_Item _e35 = empty();
    leaf_3 = _e35;
    leaf_3.info = uvec4(first_2, count_3, (_e34 + 1u), 0u);
    int j_end9_ = int(count_3);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e101 = j_2;
            j_2 = (_e101 + 1);
        }
        loop_init_2 = false;
        int _e45 = j_2;
        if ((_e45 < j_end9_)) {
        } else {
            break;
        }
        {
            int _e48 = j_2;
            S1_Item _e52 = b_entries[(first_2 + uint(_e48))];
            entry_2 = _e52;
            entry_2.low = vec4(1.0);
            entry_2.high = vec4(0.0);
            uint _e62 = entry_2.info.x;
            if ((_e62 < params.info.x)) {
                uint _e70 = entry_2.info.x;
                vec4 _e73 = b_boxes[_e70].low;
                entry_2.low = _e73;
                uint _e78 = entry_2.info.x;
                vec4 _e81 = b_boxes[_e78].high;
                entry_2.high = _e81;
            }
            int _e83 = j_2;
            S1_Item _e87 = entry_2;
            b_entries[(first_2 + uint(_e83))] = _e87;
            S1_Item _e88 = leaf_3;
            vec4 _e90 = entry_2.low;
            vec4 _e93 = entry_2.high;
            S1_Item _e95 = child_of(_e90.xyz, _e93.xyz);
            int _e96 = j_2;
            S1_Item _e99 = join(_e88, _e95, (_e96 == 0));
            leaf_3 = _e99;
        }
    }
    S1_Item _e105 = leaf_3;
    b_nodes[_e34] = _e105;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct S1_Item {
    vec4 low;
    vec4 high;
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_flags[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_9 = gl_GlobalInvocationID;
    bool changed = false;
    int j_3 = 0;
    S1_Item root_1 = S1_Item(vec4(0.0), vec4(0.0), uvec4(0u));
    uint g_1 = 0u;
    S1_Item parent_1 = S1_Item(vec4(0.0), vec4(0.0), uvec4(0u));
    bool group_changed = false;
    int j_4 = 0;
    int j_5 = 0;
    Params params = b_params;
    uint i_2 = id_9.x;
    if ((i_2 >= params.info.z)) {
        return;
    }
    uint first_2 = (i_2 * 64u);
    uint count_3 = min(64u, (params.info.y - first_2));
    uint _e16 = b_flags[0];
    bool every = (_e16 != 0u);
    changed = every;
    int j_end10_ = int(count_3);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e37 = j_3;
            j_3 = (_e37 + 1);
        }
        loop_init_2 = false;
        int _e23 = j_3;
        if ((_e23 < j_end10_)) {
        } else {
            break;
        }
        {
            int _e26 = j_3;
            uint _e32 = b_flags[((first_2 + uint(_e26)) + 1u)];
            if ((_e32 != 0u)) {
                changed = true;
            }
        }
    }
    bool _e39 = changed;
    if ((!(_e39) || (count_3 == 1u))) {
        return;
    }
    uint start_1 = (params.info.z + (i_2 * 73u));
    S1_Item _e49 = empty();
    root_1 = _e49;
    uint size_1 = ((count_3 <= 8u) ? 1u : 8u);
    while(true) {
        uint _e58 = g_1;
        if ((_e58 < count_3)) {
        } else {
            break;
        }
        {
            uint _e60 = g_1;
            uint n_2 = min(size_1, (count_3 - _e60));
            uint _e63 = g_1;
            uint _e69 = leaf_node((first_2 + _e63), params.info.y, params.info.z);
            S1_Item _e70 = empty();
            parent_1 = _e70;
            if ((n_2 == 1u)) {
                S1_Item _e76 = b_nodes[_e69];
                parent_1 = _e76;
            } else {
                group_changed = every;
                int j_end11_ = int(n_2);
                j_4 = 0;
                bool loop_init_3 = true;
                while(true) {
                    if (!loop_init_3) {
                        int _e97 = j_4;
                        j_4 = (_e97 + 1);
                    }
                    loop_init_3 = false;
                    int _e81 = j_4;
                    if ((_e81 < j_end11_)) {
                    } else {
                        break;
                    }
                    {
                        uint _e84 = g_1;
                        int _e86 = j_4;
                        uint _e92 = b_flags[(((first_2 + _e84) + uint(_e86)) + 1u)];
                        if ((_e92 != 0u)) {
                            group_changed = true;
                        }
                    }
                }
                bool _e99 = group_changed;
                if (_e99) {
                    int j_end12_ = int(n_2);
                    j_5 = 0;
                    bool loop_init_4 = true;
                    while(true) {
                        if (!loop_init_4) {
                            int _e117 = j_5;
                            j_5 = (_e117 + 1);
                        }
                        loop_init_4 = false;
                        int _e103 = j_5;
                        if ((_e103 < j_end12_)) {
                        } else {
                            break;
                        }
                        {
                            S1_Item _e105 = parent_1;
                            int _e107 = j_5;
                            S1_Item _e111 = b_nodes[(_e69 + uint(_e107))];
                            int _e112 = j_5;
                            S1_Item _e115 = join(_e105, _e111, (_e112 == 0));
                            parent_1 = _e115;
                        }
                    }
                    parent_1.info.z = (_e69 + n_2);
                    S1_Item _e126 = parent_1;
                    b_nodes[(_e69 - 1u)] = _e126;
                } else {
                    S1_Item _e131 = b_nodes[(_e69 - 1u)];
                    parent_1 = _e131;
                }
            }
            S1_Item _e132 = root_1;
            S1_Item _e133 = parent_1;
            uint _e134 = g_1;
            S1_Item _e137 = join(_e132, _e133, (_e134 == 0u));
            root_1 = _e137;
            uint _e138 = g_1;
            g_1 = (_e138 + size_1);
        }
    }
    uint _e142 = nodes_of(count_3);
    root_1.info.z = (start_1 + _e142);
    S1_Item _e146 = root_1;
    b_nodes[start_1] = _e146;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct S1_Item {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct Packed {
    uvec4 a;
    uvec4 b;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Item b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { Packed b_packed[]; };

)"),
NEMI_COMPUTE_GLSL(R"(Packed pack_node(S1_Item node_1, vec4 frame_low, vec4 frame_high) {
    Packed out_ = Packed(uvec4(0u), uvec4(0u));
    bool local_3 = false;
    int a = 0;
    bool local_4 = false;
    uint low_3 = 0u;
    uint high_3 = 0u;
    bool local_5 = false;
    out_ = Packed(uvec4(0u), node_1.info);
    if ((node_1.info.w != 0u)) {
        Packed _e12 = out_;
        return _e12;
    }
    bool _e15 = valid(frame_low.xyz, frame_high.xyz);
    if (!(!(_e15))) {
        bool _e24 = valid(node_1.low.xyz, node_1.high.xyz);
        local_3 = !(_e24);
    } else {
        local_3 = true;
    }
    bool _e27 = local_3;
    if (_e27) {
        out_.b.w = 1u;
        Packed _e31 = out_;
        return _e31;
    }
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e146 = a;
            a = (_e146 + 1);
        }
        loop_init_1 = false;
        int _e35 = a;
        if ((_e35 < 3)) {
        } else {
            break;
        }
        {
            int _e37 = a;
            float from = frame_low[_e37];
            int _e39 = a;
            float to = frame_high[_e39];
            float size = (to - from);
            int _e43 = a;
            if (!((node_1.low[_e43] < from))) {
                int _e50 = a;
                local_4 = (node_1.high[_e50] > to);
            } else {
                local_4 = true;
            }
            bool _e54 = local_4;
            if (_e54) {
                out_.b.w = 1u;
                Packed _e58 = out_;
                return _e58;
            }
            low_3 = 0u;
            high_3 = 65535u;
            if ((size > 1e-30)) {
                int _e66 = a;
                float ql = (clamp(((node_1.low[_e66] - from) / size), 0.0, 1.0) * 65535.0);
                int _e76 = a;
                float qh = (clamp(((node_1.high[_e76] - from) / size), 0.0, 1.0) * 65535.0);
                low_3 = uint(max(0.0, (floor(ql) - 2.0)));
                high_3 = uint(min(65535.0, (ceil(qh) + 2.0)));
            }
            float pad = ((((abs(from) + abs(to)) + abs(size)) * 1e-6) + 5e-31);
            uint _e106 = low_3;
            float read_low = ((from + (size * (float(_e106) * 1.5259022e-5))) - pad);
            uint _e113 = high_3;
            float read_high = ((from + (size * (float(_e113) * 1.5259022e-5))) + pad);
            int _e121 = a;
            if ((read_low <= node_1.low[_e121])) {
                int _e127 = a;
                local_5 = (read_high >= node_1.high[_e127]);
            } else {
                local_5 = false;
            }
            bool _e131 = local_5;
            if (!(_e131)) {
                out_.b.w = 1u;
                Packed _e136 = out_;
                return _e136;
            }
            int _e138 = a;
            uint _e140 = low_3;
            uint _e141 = high_3;
            out_.a[_e138] = (_e140 | (_e141 << 16u));
        }
    }
    Packed _e148 = out_;
    return _e148;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_10 = gl_GlobalInvocationID;
    int at_1 = 0;
    Params params = b_params;
    uint i_2 = id_10.x;
    if ((i_2 >= params.info.z)) {
        return;
    }
    uint count_3 = min(64u, (params.info.y - (i_2 * 64u)));
    uint start_1 = (params.info.z + (i_2 * 73u));
    uint _e19 = nodes_of(count_3);
    uint end = (start_1 + _e19);
    vec4 low_4 = b_nodes[start_1].low;
    vec4 high_4 = b_nodes[start_1].high;
    b_packed[i_2] = Packed(uvec4(floatBitsToUint(low_4.x), floatBitsToUint(low_4.y), floatBitsToUint(low_4.z), floatBitsToUint(high_4.x)), uvec4(floatBitsToUint(high_4.y), floatBitsToUint(high_4.z), start_1, end));
    int at_end14_ = int(end);
    at_1 = int(start_1);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e60 = at_1;
            at_1 = (_e60 + 1);
        }
        loop_init_2 = false;
        int _e49 = at_1;
        if ((_e49 < at_end14_)) {
        } else {
            break;
        }
        {
            int _e52 = at_1;
            int _e55 = at_1;
            S1_Item _e57 = b_nodes[_e55];
            Packed _e58 = pack_node(_e57, low_4, high_4);
            b_packed[_e52] = _e58;
        }
    }
    return;
}

)")};

inline Kernel keys() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7}), 2};
}

inline Kernel mergeRuns() {
    return {joined(kMetal, {0, 2, 8, 9, 10, 11}),
            joined(kGlsl, {0, 8, 9, 3, 10, 11, 12}), 2};
}

inline Kernel place() {
    return {joined(kMetal, {0, 1, 12, 2, 13}),
            joined(kGlsl, {0, 13, 14, 15, 3, 16}), 3};
}

inline Kernel leaves() {
    return {joined(kMetal, {0, 12, 2, 14, 15, 3, 4, 16, 17}),
            joined(kGlsl, {0, 17, 18, 3, 4, 5, 19, 20, 21, 22}), 2};
}

inline Kernel trees() {
    return {joined(kMetal, {0, 12, 2, 18, 14, 15, 19}),
            joined(kGlsl, {0, 23, 24, 3, 19, 20, 25, 26}), 2};
}

inline Kernel invert() {
    return {joined(kMetal, {0, 2, 20}),
            joined(kGlsl, {0, 27, 28, 3, 29}), 2};
}

inline Kernel clear() {
    return {joined(kMetal, {0, 2, 21}),
            joined(kGlsl, {0, 30, 3, 31}), 1};
}

inline Kernel mark() {
    return {joined(kMetal, {0, 12, 2, 22}),
            joined(kGlsl, {0, 32, 33, 34, 35, 3, 36}), 4};
}

inline Kernel updateLeaves() {
    return {joined(kMetal, {0, 12, 1, 2, 23, 14, 15, 3, 4, 16, 24}),
            joined(kGlsl, {0, 37, 38, 15, 39, 3, 4, 5, 19, 20, 21, 40, 41}), 4};
}

inline Kernel updateTrees() {
    return {joined(kMetal, {0, 12, 2, 14, 23, 15, 18, 25}),
            joined(kGlsl, {0, 42, 24, 3, 19, 20, 25, 40, 43}), 2};
}

inline Kernel packNodes() {
    return {joined(kMetal, {0, 12, 26, 2, 18, 3, 4, 27, 28}),
            joined(kGlsl, {0, 44, 45, 3, 4, 5, 25, 46, 47}), 2};
}

} // namespace nemi::compute::morton_tree
