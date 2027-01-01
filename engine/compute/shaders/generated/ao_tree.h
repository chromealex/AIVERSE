// Made by tools/fledge/shaders.py from ao_tree.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::ao_tree {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Source {
    uint4 vertices;
    uint4 counts;
    float4 x;
    float4 y;
    float4 z;
    float4 origin;
    uint4 picture;
    uint4 flags;
    float4 u;
    float4 v;
    float4 alpha;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Triangle {
    float4 a;
    float4 b;
    float4 c;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool within(float3 v, float limit) {
    return ((abs(v.x) <= limit) && (abs(v.y) <= limit)) && (abs(v.z) <= limit);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float number_buf0(const device uint* words, uint i) {
    return as_type<float>(words[i]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Triangle gathered_buf1(const device uint* vertices, const device uint* indices, Source source, uint i) {
    S1_Triangle wrong = S1_Triangle{float4(0.0f), float4(0.0f), float4(0.0f)};
    float4 p[3];
    for (int i_1 = 0; i_1 < 3; i_1++) { p[i_1] = float4(0.0f); }
    float2 uv[3];
    for (int i_2 = 0; i_2 < 3; i_2++) { uv[i_2] = float2(0.0f); }
    float alpha[3];
    for (int i_3 = 0; i_3 < 3; i_3++) { alpha[i_3] = float(1.0f); }
    for (int k = 0, k_end4 = 3; k < k_end4; k++) {
        uint index = indices[(source.vertices.w + (i * 3u)) + uint(k)];
        if ((index < source.counts.w) || (index >= source.vertices.z)) {
            return wrong;
        }
        uint at = source.vertices.x + (index * source.vertices.y);
        float4 v = float4(number_buf0(vertices, at), number_buf0(vertices, at + 1u), number_buf0(vertices, at + 2u), 1.0f);
        if (!within(v.xyz, 1000000000.0f)) {
            return wrong;
        }
        float3 q = float3(dot(source.x, v), dot(source.y, v), dot(source.z, v)) - source.origin.xyz;
        if (!within(q, 1000000.0f)) {
            return wrong;
        }
        p[k] = float4(q, 1.0f);
    }
    return S1_Triangle{p[0], p[1], p[2]};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* vertices [[buffer(0)]], const device uint* indices [[buffer(1)]], device S1_Triangle* triangles [[buffer(2)]], constant Source& source [[buffer(8)]]) {
    uint to = source.counts.y + id.x;
    if ((id.x >= source.counts.x) || (to >= source.counts.z)) {
        return;
    }
    triangles[to] = gathered_buf1(vertices, indices, source, id.x);
}

)"),
NEMI_MSL_SOURCE(R"(struct S1_Cutout {
    float4 uv01;
    float4 uv2_alpha01;
    float4 alpha2_cut_errors;
    uint4 page;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Triangle gathered_buf1(const device uint* vertices, const device uint* indices, device S1_Cutout* cutouts, Source source, uint i) {
    S1_Triangle wrong = S1_Triangle{float4(0.0f), float4(0.0f), float4(0.0f)};
    float4 p[3];
    for (int i_1 = 0; i_1 < 3; i_1++) { p[i_1] = float4(0.0f); }
    float2 uv[3];
    for (int i_2 = 0; i_2 < 3; i_2++) { uv[i_2] = float2(0.0f); }
    float alpha[3];
    for (int i_3 = 0; i_3 < 3; i_3++) { alpha[i_3] = float(1.0f); }
    for (int k = 0, k_end4 = 3; k < k_end4; k++) {
        uint index = indices[(source.vertices.w + (i * 3u)) + uint(k)];
        if ((index < source.counts.w) || (index >= source.vertices.z)) {
            return wrong;
        }
        uint at = source.vertices.x + (index * source.vertices.y);
        float4 v = float4(number_buf0(vertices, at), number_buf0(vertices, at + 1u), number_buf0(vertices, at + 2u), 1.0f);
        if (!within(v.xyz, 1000000000.0f)) {
            return wrong;
        }
        float3 q = float3(dot(source.x, v), dot(source.y, v), dot(source.z, v)) - source.origin.xyz;
        if (!within(q, 1000000.0f)) {
            return wrong;
        }
        p[k] = float4(q, 1.0f);
        {
            float3 own = float3(number_buf0(vertices, at + source.picture.w), number_buf0(vertices, (at + source.picture.w) + 1u), 1.0f);
            float2 moved = float2(dot(source.u.xyz, own), dot(source.v.xyz, own));
            if (!((abs(moved.x) <= 1000000.0f) && (abs(moved.y) <= 1000000.0f))) {
                return wrong;
            }
            uv[k] = moved;
            alpha[k] = source.alpha.x;
            if ((~source.flags.y) != 0u) {
                alpha[k] = source.alpha.x * (float((vertices[at + source.flags.y] >> 24) & 255u) / 255.0f);
            }
        }
    }
    {
        uint n = source.flags.z + i;
        cutouts[n] = S1_Cutout{float4(uv[0], uv[1]), float4(uv[2], alpha[0], alpha[1]), float4(alpha[2], source.alpha.y, source.alpha.z, source.alpha.w), uint4(source.picture.xyz, source.flags.x)};
        p[2].w = -float(n + 1u);
    }
    return S1_Triangle{p[0], p[1], p[2]};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* vertices [[buffer(0)]], const device uint* indices [[buffer(1)]], device S1_Triangle* triangles [[buffer(2)]], device S1_Cutout* cutouts [[buffer(3)]], constant Source& source [[buffer(8)]]) {
    uint to = source.counts.y + id.x;
    if ((id.x >= source.counts.x) || (to >= source.counts.z)) {
        return;
    }
    triangles[to] = gathered_buf1(vertices, indices, cutouts, source, id.x);
}

)"),
NEMI_MSL_SOURCE(R"(struct S1_Node {
    float4 low;
    float4 high;
    uint4 links;
};

)"),
NEMI_MSL_SOURCE(R"(struct Level {
    uint4 counts;
    uint4 first;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Node wrong_node() {
    return S1_Node{float4(1.0f), float4(-1.0f), uint4(0u)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool right_triangle(S1_Triangle t) {
    return ((t.a.w == 1.0f) && (t.b.w == 1.0f)) && ((t.c.w == 1.0f) || (((t.c.w <= (-1.0f)) && (t.c.w >= (-4000000.0f))) && (floor(t.c.w) == t.c.w)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool in_order(S1_Node n) {
    return ((n.low.x <= n.high.x) && (n.low.y <= n.high.y)) && (n.low.z <= n.high.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Node leaf_buf0(const device S1_Triangle* triangles, Level level_, uint i) {
    uint each = level_.counts.x / level_.counts.y;
    uint more = level_.counts.x % level_.counts.y;
    uint first = (i * each) + min(i, more);
    uint count = each + select(uint(0), uint(1), i < more);
    if ((((count == 0u) || (count > 8u)) || (first >= level_.counts.x)) || (count > (level_.counts.x - first))) {
        return wrong_node();
    }
    float3 low = float3(1000000.0f);
    float3 high = float3(-1000000.0f);
    for (uint j = first, j_end1 = (first + count); j < j_end1; j++) {
        S1_Triangle t = triangles[level_.first.x + j];
        if (!right_triangle(t)) {
            return wrong_node();
        }
        low = min(low, min(t.a.xyz, min(t.b.xyz, t.c.xyz)));
        high = max(high, max(t.a.xyz, max(t.b.xyz, t.c.xyz)));
    }
    return S1_Node{float4(low, 0.0f), float4(high, 0.0f), uint4(level_.first.x + first, count, 0u, 0u)};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Triangle* triangles [[buffer(0)]], device S1_Node* nodes [[buffer(1)]], constant Level& level_ [[buffer(8)]]) {
    if (id.x >= level_.counts.w) {
        return;
    }
    uint i = level_.counts.z + id.x;
    uint to = level_.first.y + i;
    if (i >= (level_.counts.y - 1u)) {
        nodes[to] = leaf_buf0(triangles, level_, i - (level_.counts.y - 1u));
        return;
    }
    uint left = (level_.first.y + (i * 2u)) + 1u;
    S1_Node a = nodes[left];
    S1_Node b = nodes[left + 1u];
    if ((!in_order(a)) || (!in_order(b))) {
        nodes[to] = wrong_node();
        return;
    }
    nodes[to] = S1_Node{min(a.low, b.low), max(a.high, b.high), uint4(0u, 0u, left, left + 1u)};
}

)"),
NEMI_MSL_SOURCE(R"(struct Sort {
    uint4 counts;
    uint4 first;
};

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
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Triangle* raw [[buffer(0)]], const device S1_Node* nodes [[buffer(1)]], device uint2* pairs [[buffer(2)]], constant Sort& sort [[buffer(8)]]) {
    uint i = id.x;
    if (i >= sort.counts.x) {
        return;
    }
    S1_Triangle t = raw[sort.first.x + i];
    S1_Node root = nodes[sort.first.y];
    uint key = ~uint(0);
    if (right_triangle(t) && in_order(root)) {
        float3 middle = (t.a.xyz + t.b.xyz + t.c.xyz) * (1.0f / 3.0f);
        float3 p = clamp((middle - root.low.xyz) / max(root.high.xyz - root.low.xyz, float3(1e-12f)), float3(0.0f), float3(1.0f)) * 1023.0f;
        key = code(uint(p.x), uint(p.y), uint(p.z));
    }
    pairs[sort.first.z + i] = uint2(key, i);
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
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint2* from [[buffer(0)]], device uint2* to [[buffer(1)]], constant Sort& sort [[buffer(8)]]) {
    uint i = id.x;
    uint width = sort.counts.y;
    if ((i >= sort.counts.x) || (width == 0u)) {
        return;
    }
    to[sort.first.y + merged_place_from_buf0(from, sort.first.x, i, sort.counts.x, width)] = from[sort.first.x + i];
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Triangle sorted_one_buf0(const device S1_Triangle* raw, uint i, Sort sort) {
    if (i < sort.counts.x) {
        return raw[sort.first.x + i];
    }
    return S1_Triangle{float4(0.0f), float4(0.0f), float4(0.0f)};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Triangle* raw [[buffer(0)]], const device uint2* pairs [[buffer(1)]], device S1_Triangle* triangles [[buffer(2)]], constant Sort& sort [[buffer(8)]]) {
    if (id.x >= sort.counts.x) {
        return;
    }
    triangles[sort.first.z + id.x] = sorted_one_buf0(raw, pairs[sort.first.y + id.x].y, sort);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint2* pairs [[buffer(0)]], device uint* order [[buffer(1)]], constant Sort& sort [[buffer(8)]]) {
    if (id.x >= sort.counts.x) {
        return;
    }
    order[sort.first.y + id.x] = pairs[sort.first.x + id.x].y;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Triangle* raw [[buffer(0)]], const device uint* order [[buffer(1)]], device S1_Triangle* triangles [[buffer(2)]], constant Sort& sort [[buffer(8)]]) {
    if (id.x >= sort.counts.x) {
        return;
    }
    triangles[sort.first.z + id.x] = sorted_one_buf0(raw, order[sort.first.y + id.x], sort);
}

)"),
NEMI_MSL_SOURCE(R"(struct S1_Place {
    float4 x;
    float4 y;
    float4 z;
    float4 facts;
};

)"),
NEMI_MSL_SOURCE(R"(struct Copy {
    uint4 address;
    float4 x;
    float4 y;
    float4 z;
    S1_Place place;
};

)"),
NEMI_MSL_SOURCE(R"(struct Copies {
    uint4 counts;
    Copy rows[16];
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool right_box(S1_Node n) {
    return (in_order(n) && within(n.low.xyz, 1000001.0f)) && within(n.high.xyz, 1000001.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_copy(S1_Node n) {
    return (~n.links.y) == 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 copy_links(uint place, uint root) {
    return uint4(place, ~uint(0), root, 0u);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device S1_Node* nodes [[buffer(0)]], device S1_Place* places [[buffer(1)]], constant Copies& params [[buffer(8)]]) {
    if (id.x >= params.counts.x) {
        return;
    }
    Copy copy = params.rows[id.x];
    uint to = copy.address.x;
    uint from = copy.address.y;
    uint place = copy.address.z;
    if ((to >= params.counts.y) || (place >= params.counts.z)) {
        return;
    }
    S1_Node made = wrong_node();
    S1_Place kept = copy.place;
    kept.facts.y = 0.0f;
    if ((from < params.counts.y) && (to != from)) {
        S1_Node root = nodes[from];
        if ((right_box(root) && (!is_copy(root))) && (copy.place.facts.y == 1.0f)) {
            float3 low = float3(1000000.0f);
            float3 high = float3(-1000000.0f);
            bool right = true;
            for (int k = 0, k_end1 = 8; k < k_end1; k++) {
                float4 p = float4(select(root.low.x, root.high.x, (k & 1) != 0), select(root.low.y, root.high.y, (k & 2) != 0), select(root.low.z, root.high.z, (k & 4) != 0), 1.0f);
                float3 q = float3(dot(copy.x, p), dot(copy.y, p), dot(copy.z, p));
                if (!within(q, 1000000.0f)) {
                    right = false;
                }
                low = min(low, q);
                high = max(high, q);
            }
            if (right) {
                made = S1_Node{float4(low, 0.0f), float4(high, 0.0f), copy_links(place, from)};
                kept.facts.y = copy.place.facts.y;
            }
        }
    }
    places[place] = kept;
    nodes[to] = made;
}

)"),
NEMI_MSL_SOURCE(R"(struct Trees {
    uint4 counts;
    uint4 ranges[32];
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float area(float3 e) {
    return e.x * e.y + e.x * e.z + e.y * e.z;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 worth_buf0(const device S1_Node* nodes, uint count, uint4 r) {
    float4 nothing = float4(0.0f);
    if (((((r.y == 0u) || (r.z == 0u)) || (r.x >= count)) || (r.z > (count - r.x))) || (r.y > (r.z - 1u) / 2u)) {
        return nothing;
    }
    if (!right_box(nodes[r.x])) {
        return nothing;
    }
    uint looks = min(r.y, uint(64));
    float cost = float(0.0f);
    float shared = float(0.0f);
    for (uint j = 0u, j_end1 = looks; j < j_end1; j++) {
        uint own = (j * r.y) / looks;
        uint left = (r.x + (2u * own)) + 1u;
        if ((left + 1u) >= (r.x + r.z)) {
            return nothing;
        }
        S1_Node p = nodes[r.x + own];
        S1_Node a = nodes[left];
        S1_Node b = nodes[left + 1u];
        if ((((((!right_box(p)) || (!right_box(a))) || (!right_box(b))) || (p.links.y != 0u)) || (p.links.z != left)) || (p.links.w != (left + 1u))) {
            return nothing;
        }
        float3 e = p.high.xyz - p.low.xyz;
        float scale = max(e.x, max(e.y, e.z));
        if (!(scale > 0.0f)) {
            return nothing;
        }
        float whole = area(e / scale);
        if (!(whole > 1e-20f)) {
            return nothing;
        }
        float parts = (area((a.high.xyz - a.low.xyz) / scale) + area((b.high.xyz - b.low.xyz) / scale)) / whole;
        float3 both = min(a.high.xyz, b.high.xyz) - max(a.low.xyz, b.low.xyz);
        bool meet = true;
        for (int k = 0, k_end2 = 3; k < k_end2; k++) {
            if (((e[k] > 0.0f) && (both[k] <= 0.0f)) || (both[k] < 0.0f)) {
                meet = false;
            }
        }
        float part = float(0.0f);
        if (meet) {
            part = area(max(both, float3(0.0f)) / scale) / whole;
        }
        if (!((((parts >= 0.0f) && (parts <= 2.001f)) && (part >= 0.0f)) && (part <= 1.001f))) {
            return nothing;
        }
        cost += parts;
        shared += part;
    }
    return float4(cost / float(looks), shared / float(looks), float(looks), 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 32 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Node* nodes [[buffer(0)]], device float4* results [[buffer(1)]], constant Trees& params [[buffer(8)]]) {
    if (id.x >= params.counts.x) {
        return;
    }
    results[id.x] = worth_buf0(nodes, params.counts.y, params.ranges[id.x]);
}

)"),
NEMI_MSL_SOURCE(R"(struct Joins {
    uint4 counts;
    uint4 links[64];
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device S1_Node* nodes [[buffer(0)]], constant Joins& params [[buffer(8)]]) {
    if (id.x >= params.counts.x) {
        return;
    }
    uint4 l = params.links[id.x];
    if (l.x >= params.counts.y) {
        return;
    }
    S1_Node made = wrong_node();
    if (((((l.y < params.counts.y) && (l.z < params.counts.y)) && (l.y != l.z)) && (l.x != l.y)) && (l.x != l.z)) {
        S1_Node a = nodes[l.y];
        S1_Node b = nodes[l.z];
        if (right_box(a) && right_box(b)) {
            made = S1_Node{min(a.low, b.low), max(a.high, b.high), uint4(0u, 0u, l.y, l.z)};
        }
    }
    nodes[l.x] = made;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Source {
    uvec4 vertices;
    uvec4 counts;
    vec4 x;
    vec4 y;
    vec4 z;
    vec4 origin;
    uvec4 picture;
    uvec4 flags;
    vec4 u;
    vec4 v;
    vec4 alpha;
};
struct S1_Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_vertices[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_indices[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { S1_Triangle b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Source b_source; };

)"),
NEMI_COMPUTE_GLSL(R"(bool within(vec3 v, float limit) {
    return (((abs(v.x) <= limit) && (abs(v.y) <= limit)) && (abs(v.z) <= limit));
}

)"),
NEMI_COMPUTE_GLSL(R"(float number_buf0_(uint i) {
    uint _e3 = b_vertices[i];
    return uintBitsToFloat(_e3);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Triangle gathered_buf1_(Source source, uint i_1) {
    vec4 p[3] = vec4[3](vec4(0.0), vec4(0.0), vec4(0.0));
    vec2 uv[3] = vec2[3](vec2(0.0), vec2(0.0), vec2(0.0));
    float alpha[3] = float[3](1.0, 1.0, 1.0);
    int k_1 = 0;
    S1_Triangle wrong = S1_Triangle(vec4(0.0), vec4(0.0), vec4(0.0));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e89 = k_1;
            k_1 = (_e89 + 1);
        }
        loop_init = false;
        int _e31 = k_1;
        if ((_e31 < 3)) {
        } else {
            break;
        }
        {
            int _e39 = k_1;
            uint index = b_indices[((source.vertices.w + (i_1 * 3u)) + uint(_e39))];
            if (((index < source.counts.w) || (index >= source.vertices.z))) {
                return wrong;
            }
            uint at = (source.vertices.x + (index * source.vertices.y));
            float _e57 = number_buf0_(at);
            float _e60 = number_buf0_((at + 1u));
            float _e63 = number_buf0_((at + 2u));
            vec4 v_2 = vec4(_e57, _e60, _e63, 1.0);
            bool _e68 = within(v_2.xyz, 1000000000.0);
            if (!(_e68)) {
                return wrong;
            }
            vec3 q = (vec3(dot(source.x, v_2), dot(source.y, v_2), dot(source.z, v_2)) - source.origin.xyz);
            bool _e81 = within(q, 1000000.0);
            if (!(_e81)) {
                return wrong;
            }
            int _e83 = k_1;
            p[_e83] = vec4(q, 1.0);
        }
    }
    vec4 _e93 = p[0];
    vec4 _e95 = p[1];
    vec4 _e97 = p[2];
    return S1_Triangle(_e93, _e95, _e97);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    Source source_1 = b_source;
    uint to = (source_1.counts.y + id.x);
    if (((id.x >= source_1.counts.x) || (to >= source_1.counts.z))) {
        return;
    }
    S1_Triangle _e18 = gathered_buf1_(source_1, id.x);
    b_triangles[to] = _e18;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Cutout {
    vec4 uv01_;
    vec4 uv2_alpha01_;
    vec4 alpha2_cut_errors;
    uvec4 page;
};
struct Source {
    uvec4 vertices;
    uvec4 counts;
    vec4 x;
    vec4 y;
    vec4 z;
    vec4 origin;
    uvec4 picture;
    uvec4 flags;
    vec4 u;
    vec4 v;
    vec4 alpha;
};
struct S1_Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_vertices[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { S1_Cutout b_cutouts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Triangle gathered_buf1_(Source source, uint i_1) {
    vec4 p[3] = vec4[3](vec4(0.0), vec4(0.0), vec4(0.0));
    vec2 uv[3] = vec2[3](vec2(0.0), vec2(0.0), vec2(0.0));
    float alpha[3] = float[3](1.0, 1.0, 1.0);
    int k_1 = 0;
    S1_Triangle wrong = S1_Triangle(vec4(0.0), vec4(0.0), vec4(0.0));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e148 = k_1;
            k_1 = (_e148 + 1);
        }
        loop_init = false;
        int _e33 = k_1;
        if ((_e33 < 3)) {
        } else {
            break;
        }
        {
            int _e41 = k_1;
            uint index = b_indices[((source.vertices.w + (i_1 * 3u)) + uint(_e41))];
            if (((index < source.counts.w) || (index >= source.vertices.z))) {
                return wrong;
            }
            uint at = (source.vertices.x + (index * source.vertices.y));
            float _e59 = number_buf0_(at);
            float _e62 = number_buf0_((at + 1u));
            float _e65 = number_buf0_((at + 2u));
            vec4 v_2 = vec4(_e59, _e62, _e65, 1.0);
            bool _e70 = within(v_2.xyz, 1000000000.0);
            if (!(_e70)) {
                return wrong;
            }
            vec3 q = (vec3(dot(source.x, v_2), dot(source.y, v_2), dot(source.z, v_2)) - source.origin.xyz);
            bool _e83 = within(q, 1000000.0);
            if (!(_e83)) {
                return wrong;
            }
            int _e85 = k_1;
            p[_e85] = vec4(q, 1.0);
            {
                float _e92 = number_buf0_((at + source.picture.w));
                float _e98 = number_buf0_(((at + source.picture.w) + 1u));
                vec3 own = vec3(_e92, _e98, 1.0);
                vec2 moved = vec2(dot(source.u.xyz, own), dot(source.v.xyz, own));
                if (!(((abs(moved.x) <= 1000000.0) && (abs(moved.y) <= 1000000.0)))) {
                    return wrong;
                }
                int _e118 = k_1;
                uv[_e118] = moved;
                int _e120 = k_1;
                alpha[_e120] = source.alpha.x;
                if ((~(source.flags.y) != 0u)) {
                    int _e129 = k_1;
                    uint _e138 = b_vertices[(at + source.flags.y)];
                    alpha[_e129] = (source.alpha.x * (float(((_e138 >> 24u) & 255u)) / 255.0));
                }
            }
        }
    }
    {
        uint n_2 = (source.flags.z + i_1);
        vec2 _e156 = uv[0];
        vec2 _e158 = uv[1];
        vec2 _e161 = uv[2];
        float _e163 = alpha[0];
        float _e165 = alpha[1];
        float _e168 = alpha[2];
        b_cutouts[n_2] = S1_Cutout(vec4(_e156, _e158), vec4(_e161, _e163, _e165), vec4(_e168, source.alpha.y, source.alpha.z, source.alpha.w), uvec4(source.picture.xyz, source.flags.x));
        p[2].w = -(float((n_2 + 1u)));
    }
    vec4 _e189 = p[0];
    vec4 _e191 = p[1];
    vec4 _e193 = p[2];
    return S1_Triangle(_e189, _e191, _e193);
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
};
struct S1_Node {
    vec4 low;
    vec4 high;
    uvec4 links;
};
struct Level {
    uvec4 counts;
    uvec4 first;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Triangle b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { S1_Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Level b_level; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Node wrong_node() {
    return S1_Node(vec4(1.0), vec4(-1.0), uvec4(0u));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool right_triangle(S1_Triangle t) {
    bool local_4 = false;
    bool local_5 = false;
    if (((t.a.w == 1.0) && (t.b.w == 1.0))) {
        if (!((t.c.w == 1.0))) {
            local_5 = (((t.c.w <= -1.0) && (t.c.w >= -4000000.0)) && (floor(t.c.w) == t.c.w));
        } else {
            local_5 = true;
        }
        bool _e36 = local_5;
        local_4 = _e36;
    } else {
        local_4 = false;
    }
    bool _e38 = local_4;
    return _e38;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool in_order(S1_Node n) {
    return (((n.low.x <= n.high.x) && (n.low.y <= n.high.y)) && (n.low.z <= n.high.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Node leaf_buf0_(Level level, uint i_2) {
    vec3 low_1 = vec3(1000000.0);
    vec3 high_1 = vec3(-1000000.0);
    uint j = 0u;
    uint each = (level.counts.x / level.counts.y);
    uint _e8 = level.counts.x;
    uint _e10 = level.counts.y;
    uint more = (_e8 - _e10 * (_e8 / _e10));
    uint first_1 = ((i_2 * each) + min(i_2, more));
    uint count_2 = (each + ((i_2 < more) ? 1u : 0u));
    if (((((count_2 == 0u) || (count_2 > 8u)) || (first_1 >= level.counts.x)) || (count_2 > (level.counts.x - first_1)))) {
        S1_Node _e34 = wrong_node();
        return _e34;
    }
    uint j_end5_ = (first_1 + count_2);
    j = first_1;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e76 = j;
            j = (_e76 + 1u);
        }
        loop_init = false;
        uint _e43 = j;
        if ((_e43 < j_end5_)) {
        } else {
            break;
        }
        {
            uint _e48 = j;
            S1_Triangle t_1 = b_triangles[(level.first.x + _e48)];
            bool _e52 = right_triangle(t_1);
            if (!(_e52)) {
                S1_Node _e54 = wrong_node();
                return _e54;
            }
            vec3 _e55 = low_1;
            low_1 = min(_e55, min(t_1.a.xyz, min(t_1.b.xyz, t_1.c.xyz)));
            vec3 _e65 = high_1;
            high_1 = max(_e65, max(t_1.a.xyz, max(t_1.b.xyz, t_1.c.xyz)));
        }
    }
    vec3 _e78 = low_1;
    vec3 _e81 = high_1;
    return S1_Node(vec4(_e78, 0.0), vec4(_e81, 0.0), uvec4((level.first.x + first_1), count_2, 0u, 0u));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    bool local = false;
    Level level_1 = b_level;
    if ((id_1.x >= level_1.counts.w)) {
        return;
    }
    uint i_6 = (level_1.counts.z + id_1.x);
    uint to = (level_1.first.y + i_6);
    if ((i_6 >= (level_1.counts.y - 1u))) {
        S1_Node _e26 = leaf_buf0_(level_1, (i_6 - (level_1.counts.y - 1u)));
        b_nodes[to] = _e26;
        return;
    }
    uint left = ((level_1.first.y + (i_6 * 2u)) + 1u);
    S1_Node a = b_nodes[left];
    S1_Node b = b_nodes[(left + 1u)];
    bool _e42 = in_order(a);
    if (!(!(_e42))) {
        bool _e47 = in_order(b);
        local = !(_e47);
    } else {
        local = true;
    }
    bool _e50 = local;
    if (_e50) {
        S1_Node _e53 = wrong_node();
        b_nodes[to] = _e53;
        return;
    }
    b_nodes[to] = S1_Node(min(a.low, b.low), max(a.high, b.high), uvec4(0u, 0u, left, (left + 1u)));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
};
struct S1_Node {
    vec4 low;
    vec4 high;
    uvec4 links;
};
struct Sort {
    uvec4 counts;
    uvec4 first;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Triangle b_raw[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { S1_Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uvec2 b_pairs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Sort b_sort; };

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
    uvec3 id_2 = gl_GlobalInvocationID;
    uint key = 4294967295u;
    bool local_1 = false;
    Sort sort_2 = b_sort;
    uint i_6 = id_2.x;
    if ((i_6 >= sort_2.counts.x)) {
        return;
    }
    S1_Triangle t_1 = b_raw[(sort_2.first.x + i_6)];
    S1_Node root = b_nodes[sort_2.first.y];
    bool _e20 = right_triangle(t_1);
    if (_e20) {
        bool _e23 = in_order(root);
        local_1 = _e23;
    } else {
        local_1 = false;
    }
    bool _e25 = local_1;
    if (_e25) {
        vec3 middle = (((t_1.a.xyz + t_1.b.xyz) + t_1.c.xyz) * 0.33333334);
        vec3 p_1 = (clamp(((middle - root.low.xyz) / max((root.high.xyz - root.low.xyz), vec3(1e-12))), vec3(0.0), vec3(1.0)) * 1023.0);
        uint x_6_ = uint(p_1.x);
        uint y_7_ = uint(p_1.y);
        uint z_8_ = uint(p_1.z);
        uint _e61 = spread(x_6_);
        uint _e62 = spread(y_7_);
        uint _e66 = spread(z_8_);
        key = ((_e61 | (_e62 << 1u)) | (_e66 << 2u));
    }
    uint _e75 = key;
    b_pairs[(sort_2.first.z + i_6)] = uvec2(_e75, i_6);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Sort {
    uvec4 counts;
    uvec4 first;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec2 b_from[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uvec2 b_to[]; };

)"),
NEMI_COMPUTE_GLSL(R"(uint merged_place_from_buf0_(uint first, uint i_3, uint count, uint width) {
    uint low_2 = 0u;
    uint high_2 = 0u;
    uint base = ((i_3 / (2u * width)) * (2u * width));
    uint mid = min((base + width), count);
    uint end = min((base + (2u * width)), count);
    bool left = (i_3 < mid);
    uint other = (left ? mid : base);
    uvec2 b_10_ = b_from[(first + i_3)];
    low_2 = other;
    high_2 = (left ? end : mid);
    while(true) {
        uint _e25 = low_2;
        uint _e26 = high_2;
        if ((_e25 < _e26)) {
        } else {
            break;
        }
        {
            uint _e28 = low_2;
            uint _e29 = high_2;
            uint _e30 = low_2;
            uint m = (_e28 + ((_e29 - _e30) / 2u));
            uvec2 a_9_ = b_from[(first + m)];
            if (((a_9_.x < b_10_.x) || ((a_9_.x == b_10_.x) && (a_9_.y < b_10_.y)))) {
                low_2 = (m + 1u);
            } else {
                high_2 = m;
            }
        }
    }
    uint _e55 = low_2;
    return ((base + (i_3 - (left ? base : mid))) + (_e55 - other));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    Sort sort_2 = b_sort;
    uint i_6 = id_3.x;
    uint width_1 = sort_2.counts.y;
    if (((i_6 >= sort_2.counts.x) || (width_1 == 0u))) {
        return;
    }
    uint _e19 = merged_place_from_buf0_(sort_2.first.x, i_6, sort_2.counts.x, width_1);
    uvec2 _e27 = b_from[(sort_2.first.x + i_6)];
    b_to[(sort_2.first.y + _e19)] = _e27;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
};
struct Sort {
    uvec4 counts;
    uvec4 first;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Triangle b_raw[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec2 b_pairs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Triangle sorted_one_buf0_(uint i_4, Sort sort) {
    if ((i_4 < sort.counts.x)) {
        S1_Triangle _e10 = b_raw[(sort.first.x + i_4)];
        return _e10;
    }
    return S1_Triangle(vec4(0.0), vec4(0.0), vec4(0.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    Sort sort_2 = b_sort;
    if ((id_4.x >= sort_2.counts.x)) {
        return;
    }
    uint _e20 = b_pairs[(sort_2.first.y + id_4.x)].y;
    S1_Triangle _e21 = sorted_one_buf0_(_e20, sort_2);
    b_triangles[(sort_2.first.z + id_4.x)] = _e21;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Sort {
    uvec4 counts;
    uvec4 first;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec2 b_pairs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_order[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_5 = gl_GlobalInvocationID;
    Sort sort_2 = b_sort;
    if ((id_5.x >= sort_2.counts.x)) {
        return;
    }
    uint _e20 = b_pairs[(sort_2.first.x + id_5.x)].y;
    b_order[(sort_2.first.y + id_5.x)] = _e20;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_order[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Triangle sorted_one_buf0_res(uint i_5, Sort sort_1) {
    if ((i_5 < sort_1.counts.x)) {
        S1_Triangle _e10 = b_raw[(sort_1.first.x + i_5)];
        return _e10;
    }
    return S1_Triangle(vec4(0.0), vec4(0.0), vec4(0.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_6 = gl_GlobalInvocationID;
    Sort sort_2 = b_sort;
    if ((id_6.x >= sort_2.counts.x)) {
        return;
    }
    uint _e19 = b_order[(sort_2.first.y + id_6.x)];
    S1_Triangle _e20 = sorted_one_buf0_res(_e19, sort_2);
    b_triangles[(sort_2.first.z + id_6.x)] = _e20;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Node {
    vec4 low;
    vec4 high;
    uvec4 links;
};
struct S1_Place {
    vec4 x;
    vec4 y;
    vec4 z;
    vec4 facts;
};
struct Copy {
    uvec4 address;
    vec4 x;
    vec4 y;
    vec4 z;
    S1_Place place;
};
struct Copies {
    uvec4 counts;
    Copy rows[16];
};
layout(std430, binding = 0) buffer Block0 { S1_Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { S1_Place b_places[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Copies b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool right_box(S1_Node n_1) {
    bool local_6 = false;
    bool local_7 = false;
    bool _e1 = in_order(n_1);
    if (_e1) {
        bool _e7 = within(n_1.low.xyz, 1000001.0);
        local_6 = _e7;
    } else {
        local_6 = false;
    }
    bool _e9 = local_6;
    if (_e9) {
        bool _e15 = within(n_1.high.xyz, 1000001.0);
        local_7 = _e15;
    } else {
        local_7 = false;
    }
    bool _e17 = local_7;
    return _e17;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_7 = gl_GlobalInvocationID;
    S1_Node made = S1_Node(vec4(0.0), vec4(0.0), uvec4(0u));
    S1_Place kept = S1_Place(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
    bool local_2 = false;
    vec3 low = vec3(1000000.0);
    vec3 high = vec3(-1000000.0);
    bool right = true;
    int k = 0;
    uint _e5 = b_params.counts.x;
    if ((id_7.x >= _e5)) {
        return;
    }
    Copy copy = b_params.rows[id_7.x];
    uint to = copy.address.x;
    uint root_14_ = copy.address.y;
    uint place_13_ = copy.address.z;
    uint _e21 = b_params.counts.y;
    uint _e26 = b_params.counts.z;
    if (((to >= _e21) || (place_13_ >= _e26))) {
        return;
    }
    S1_Node _e29 = wrong_node();
    made = _e29;
    kept = copy.place;
    kept.facts.y = 0.0;
    uint _e39 = b_params.counts.y;
    if (((root_14_ < _e39) && (to != root_14_))) {
        S1_Node n_11_ = b_nodes[root_14_];
        bool _e46 = right_box(n_11_);
        if (_e46) {
            local_2 = !((~(n_11_.links.y) == 0u));
        } else {
            local_2 = false;
        }
        bool _e56 = local_2;
        if ((_e56 && (copy.place.facts.y == 1.0))) {
            bool loop_init = true;
            while(true) {
                if (!loop_init) {
                    int _e124 = k;
                    k = (_e124 + 1);
                }
                loop_init = false;
                int _e74 = k;
                if ((_e74 < 8)) {
                } else {
                    break;
                }
                {
                    int _e80 = k;
                    int _e90 = k;
                    int _e100 = k;
                    vec4 p_1 = vec4((((_e80 & 1) != 0) ? n_11_.high.x : n_11_.low.x), (((_e90 & 2) != 0) ? n_11_.high.y : n_11_.low.y), (((_e100 & 4) != 0) ? n_11_.high.z : n_11_.low.z), 1.0);
                    vec3 q = vec3(dot(copy.x, p_1), dot(copy.y, p_1), dot(copy.z, p_1));
                    bool _e116 = within(q, 1000000.0);
                    if (!(_e116)) {
                        right = false;
                    }
                    vec3 _e119 = low;
                    low = min(_e119, q);
                    vec3 _e121 = high;
                    high = max(_e121, q);
                }
            }
            bool _e126 = right;
            if (_e126) {
                vec3 _e127 = low;
                vec3 _e130 = high;
                made = S1_Node(vec4(_e127, 0.0), vec4(_e130, 0.0), uvec4(place_13_, 4294967295u, root_14_, 0u));
                kept.facts.y = copy.place.facts.y;
            }
        }
    }
    S1_Place _e144 = kept;
    b_places[place_13_] = _e144;
    S1_Node _e147 = made;
    b_nodes[to] = _e147;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 32, local_size_y = 1) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Node {
    vec4 low;
    vec4 high;
    uvec4 links;
};
struct Trees {
    uvec4 counts;
    uvec4 ranges[32];
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { vec4 b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Trees b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(float area(vec3 e) {
    return (((e.x * e.y) + (e.x * e.z)) + (e.y * e.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 worth_buf0_(uint count_1, uvec4 r) {
    float cost = 0.0;
    float shared_ = 0.0;
    uint j_1 = 0u;
    bool local_8 = false;
    bool local_9 = false;
    bool meet = false;
    int k_2 = 0;
    bool local_10 = false;
    bool local_11 = false;
    float part = 0.0;
    vec4 nothing = vec4(0.0);
    if ((((((r.y == 0u) || (r.z == 0u)) || (r.x >= count_1)) || (r.z > (count_1 - r.x))) || (r.y > ((r.z - 1u) / 2u)))) {
        return nothing;
    }
    S1_Node _e30 = b_nodes[r.x];
    bool _e31 = right_box(_e30);
    if (!(_e31)) {
        return nothing;
    }
    uint j_end15_ = min(r.y, 64u);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e214 = j_1;
            j_1 = (_e214 + 1u);
        }
        loop_init = false;
        uint _e42 = j_1;
        if ((_e42 < j_end15_)) {
        } else {
            break;
        }
        {
            uint _e44 = j_1;
            uint own = ((_e44 * r.y) / j_end15_);
            uint left = ((r.x + (2u * own)) + 1u);
            if (((left + 1u) >= (r.x + r.z))) {
                return nothing;
            }
            S1_Node p_1 = b_nodes[(r.x + own)];
            S1_Node a = b_nodes[left];
            S1_Node b = b_nodes[(left + 1u)];
            bool _e73 = right_box(p_1);
            if (!(!(_e73))) {
                bool _e78 = right_box(a);
                local_8 = !(_e78);
            } else {
                local_8 = true;
            }
            bool _e81 = local_8;
            if (!(_e81)) {
                bool _e85 = right_box(b);
                local_9 = !(_e85);
            } else {
                local_9 = true;
            }
            bool _e88 = local_9;
            if ((((_e88 || (p_1.links.y != 0u)) || (p_1.links.z != left)) || (p_1.links.w != (left + 1u)))) {
                return nothing;
            }
            vec3 e_1 = (p_1.high.xyz - p_1.low.xyz);
            float scale = max(e_1.x, max(e_1.y, e_1.z));
            if (!((scale > 0.0))) {
                return nothing;
            }
            float _e119 = area((e_1 / vec3(scale)));
            if (!((_e119 > 1e-20))) {
                return nothing;
            }
            float _e130 = area(((a.high.xyz - a.low.xyz) / vec3(scale)));
            float _e138 = area(((b.high.xyz - b.low.xyz) / vec3(scale)));
            float parts = ((_e130 + _e138) / _e119);
            vec3 both = (min(a.high.xyz, b.high.xyz) - max(a.low.xyz, b.low.xyz));
            meet = true;
            k_2 = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e182 = k_2;
                    k_2 = (_e182 + 1);
                }
                loop_init_1 = false;
                int _e157 = k_2;
                if ((_e157 < 3)) {
                } else {
                    break;
                }
                {
                    int _e159 = k_2;
                    if ((e_1[_e159] > 0.0)) {
                        int _e165 = k_2;
                        local_10 = (both[_e165] <= 0.0);
                    } else {
                        local_10 = false;
                    }
                    bool _e170 = local_10;
                    if (!(_e170)) {
                        int _e174 = k_2;
                        local_11 = (both[_e174] < 0.0);
                    } else {
                        local_11 = true;
                    }
                    bool _e179 = local_11;
                    if (_e179) {
                        meet = false;
                    }
                }
            }
            part = 0.0;
            bool _e186 = meet;
            if (_e186) {
                float _e192 = area((max(both, vec3(0.0)) / vec3(scale)));
                part = (_e192 / _e119);
            }
            float _e199 = part;
            float _e203 = part;
            if (!(((((parts >= 0.0) && (parts <= 2.001)) && (_e199 >= 0.0)) && (_e203 <= 1.001)))) {
                return nothing;
            }
            float _e208 = cost;
            cost = (_e208 + parts);
            float _e210 = shared_;
            float _e211 = part;
            shared_ = (_e210 + _e211);
        }
    }
    float _e216 = cost;
    float _e219 = shared_;
    return vec4((_e216 / float(j_end15_)), (_e219 / float(j_end15_)), float(j_end15_), 1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_8 = gl_GlobalInvocationID;
    uint _e5 = b_params.counts.x;
    if ((id_8.x >= _e5)) {
        return;
    }
    uint _e13 = b_params.counts.y;
    uvec4 _e18 = b_params.ranges[id_8.x];
    vec4 _e19 = worth_buf0_(_e13, _e18);
    b_results[id_8.x] = _e19;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Node {
    vec4 low;
    vec4 high;
    uvec4 links;
};
struct Joins {
    uvec4 counts;
    uvec4 links[64];
};
layout(std430, binding = 0) buffer Block0 { S1_Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Joins b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_9 = gl_GlobalInvocationID;
    S1_Node made_1 = S1_Node(vec4(0.0), vec4(0.0), uvec4(0u));
    bool local_3 = false;
    uint _e5 = b_params.counts.x;
    if ((id_9.x >= _e5)) {
        return;
    }
    uvec4 l = b_params.links[id_9.x];
    uint _e16 = b_params.counts.y;
    if ((l.x >= _e16)) {
        return;
    }
    S1_Node _e18 = wrong_node();
    made_1 = _e18;
    uint _e24 = b_params.counts.y;
    uint _e30 = b_params.counts.y;
    if ((((((l.y < _e24) && (l.z < _e30)) && (l.y != l.z)) && (l.x != l.y)) && (l.x != l.z))) {
        S1_Node a = b_nodes[l.y];
        S1_Node b = b_nodes[l.z];
        bool _e53 = right_box(a);
        if (_e53) {
            bool _e56 = right_box(b);
            local_3 = _e56;
        } else {
            local_3 = false;
        }
        bool _e58 = local_3;
        if (_e58) {
            made_1 = S1_Node(min(a.low, b.low), max(a.high, b.high), uvec4(0u, 0u, l.y, l.z));
        }
    }
    S1_Node _e74 = made_1;
    b_nodes[l.x] = _e74;
    return;
}

)")};

inline Kernel gather() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8}), 3};
}

inline Kernel gatherHoles() {
    return {joined(kMetal, {0, 7, 1, 2, 3, 4, 8, 9}),
            joined(kGlsl, {0, 9, 2, 3, 10, 4, 5, 6, 11, 8}), 4};
}

inline Kernel boxes() {
    return {joined(kMetal, {0, 10, 2, 11, 12, 13, 14, 15, 16}),
            joined(kGlsl, {0, 12, 13, 14, 15, 16, 17, 18, 19}), 2};
}

inline Kernel keys() {
    return {joined(kMetal, {0, 2, 10, 17, 13, 14, 18, 19, 20}),
            joined(kGlsl, {0, 20, 21, 22, 23, 16, 17, 24, 25}), 3};
}

inline Kernel merge() {
    return {joined(kMetal, {0, 17, 21, 22, 23}),
            joined(kGlsl, {0, 26, 27, 23, 28, 29}), 2};
}

inline Kernel placePairs() {
    return {joined(kMetal, {0, 2, 17, 24, 25}),
            joined(kGlsl, {0, 30, 31, 3, 23, 32, 33}), 3};
}

inline Kernel numbers() {
    return {joined(kMetal, {0, 17, 26}),
            joined(kGlsl, {0, 34, 35, 23, 36}), 2};
}

inline Kernel placeNumbers() {
    return {joined(kMetal, {0, 2, 17, 24, 27}),
            joined(kGlsl, {0, 30, 37, 3, 23, 38, 39}), 3};
}

inline Kernel copies() {
    return {joined(kMetal, {0, 10, 28, 29, 30, 12, 14, 3, 31, 32, 33, 34}),
            joined(kGlsl, {0, 40, 41, 42, 5, 15, 17, 43, 44}), 2};
}

inline Kernel quality() {
    return {joined(kMetal, {0, 10, 35, 14, 3, 31, 36, 37, 38}),
            joined(kGlsl, {45, 46, 47, 48, 5, 17, 43, 49, 50, 51}), 2, 32, 1, 0, 0};
}

inline Kernel joins() {
    return {joined(kMetal, {0, 10, 39, 12, 14, 3, 31, 40}),
            joined(kGlsl, {0, 52, 53, 5, 15, 17, 43, 54}), 1};
}

} // namespace nemi::compute::ao_tree
