// Made by tools/fledge/shaders.py from joint_sweep.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::joint_sweep {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Near {
    float3 at;
    uint part;
};

)"),
NEMI_MSL_SOURCE(R"(struct S2_Meet {
    float t;
    float u;
    float v;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 counts;
    uint4 info;
    float4 ray;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Near nearest(float3 p, float3 a, float3 b, float3 c) {
    float3 ab = b - a;
    float3 ac = c - a;
    float3 ap = p - a;
    float d1 = dot(ab, ap);
    float d2 = dot(ac, ap);
    if ((d1 <= 0.0f) && (d2 <= 0.0f)) {
        return S1_Near{a, uint(4)};
    }
    float3 bp = p - b;
    float d3 = dot(ab, bp);
    float d4 = dot(ac, bp);
    if ((d3 >= 0.0f) && (d4 <= d3)) {
        return S1_Near{b, uint(5)};
    }
    float vc = d1 * d4 - d3 * d2;
    if (((vc <= 0.0f) && (d1 >= 0.0f)) && (d3 <= 0.0f)) {
        return S1_Near{a + ab * (d1 / (d1 - d3)), uint(1)};
    }
    float3 cp = p - c;
    float d5 = dot(ab, cp);
    float d6 = dot(ac, cp);
    if ((d6 >= 0.0f) && (d5 <= d6)) {
        return S1_Near{c, uint(6)};
    }
    float vb = d5 * d2 - d1 * d6;
    if (((vb <= 0.0f) && (d2 >= 0.0f)) && (d6 <= 0.0f)) {
        return S1_Near{a + ac * (d2 / (d2 - d6)), uint(3)};
    }
    float va = d3 * d6 - d5 * d4;
    if (((va <= 0.0f) && (d4 - d3 >= 0.0f)) && (d5 - d6 >= 0.0f)) {
        return S1_Near{b + (c - b) * ((d4 - d3) / (d4 - d3 + (d5 - d6))), uint(2)};
    }
    float all_ = 1.0f / (va + vb + vc);
    return S1_Near{a + ab * (vb * all_) + ac * (vc * all_), uint(0)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Meet none() {
    return S2_Meet{-1.0f, 0.0f, 0.0f};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Meet meet(float3 from, float3 way, float3 corner, float3 edge1, float3 edge2) {
    float3 p = cross(way, edge2);
    float det = dot(edge1, p);
    if (abs(det) < 1e-12f) {
        return none();
    }
    float scale = 1.0f / det;
    float3 s = from - corner;
    float u = dot(s, p) * scale;
    if ((u < 0.0f) || (u > 1.0f)) {
        return none();
    }
    float3 q = cross(s, edge1);
    float v = dot(way, q) * scale;
    if ((v < 0.0f) || (u + v > 1.0f)) {
        return none();
    }
    return S2_Meet{dot(edge2, q) * scale, u, v};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* points [[buffer(0)]], const device float4* corners [[buffer(1)]], const device float4* rows [[buffer(2)]], device float* distances [[buffer(3)]], device uint* inside [[buffer(4)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.y) {
        return;
    }
    uint count = params.counts.x + params.counts.y;
    uint j = i % count;
    bool moves = j < params.counts.x;
    uint row = (i / count * 6u) + 3u;
    int first = 0;
    int end = int(params.counts.z);
    if (moves) {
        row = row - 3u;
        first = end;
        end = first + int(params.counts.w);
    }
    float4 q = float4(points[j].xyz, 1.0f);
    float3 at = float3(dot(rows[row], q), dot(rows[row + 1u], q), dot(rows[row + 2u], q));
    float3 way = params.ray.xyz;
    float best = 3e38f;
    uint crossings = uint(0);
    for (int t = first, t_end1 = end; t < t_end1; t++) {
        float3 a = corners[t * 3].xyz;
        float3 b = corners[t * 3 + 1].xyz;
        float3 c = corners[t * 3 + 2].xyz;
        float3 d = at - nearest(at, a, b, c).at;
        best = min(best, dot(d, d));
        if (meet(at, way, a, b - a, c - a).t > 0.0f) {
            crossings = crossings + 1u;
        }
    }
    distances[i] = sqrt(best);
    inside[i] = crossings & 1u;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Near {
    vec3 at;
    uint part;
};
struct S2_Meet {
    float t;
    float u;
    float v;
};
struct Params {
    uvec4 counts;
    uvec4 info;
    vec4 ray;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { vec4 b_corners[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { vec4 b_rows[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { float b_distances[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { uint b_inside[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Near nearest(vec3 p, vec3 a_1, vec3 b, vec3 c) {
    vec3 ab = (b - a_1);
    vec3 ac = (c - a_1);
    vec3 ap = (p - a_1);
    float d1_ = dot(ab, ap);
    float d2_ = dot(ac, ap);
    if (((d1_ <= 0.0) && (d2_ <= 0.0))) {
        return S1_Near(a_1, 4u);
    }
    vec3 bp = (p - b);
    float d3_ = dot(ab, bp);
    float d4_ = dot(ac, bp);
    if (((d3_ >= 0.0) && (d4_ <= d3_))) {
        return S1_Near(b, 5u);
    }
    float vc = ((d1_ * d4_) - (d3_ * d2_));
    if ((((vc <= 0.0) && (d1_ >= 0.0)) && (d3_ <= 0.0))) {
        return S1_Near((a_1 + (ab * (d1_ / (d1_ - d3_)))), 1u);
    }
    vec3 cp = (p - c);
    float d5_ = dot(ab, cp);
    float d6_ = dot(ac, cp);
    if (((d6_ >= 0.0) && (d5_ <= d6_))) {
        return S1_Near(c, 6u);
    }
    float vb = ((d5_ * d2_) - (d1_ * d6_));
    if ((((vb <= 0.0) && (d2_ >= 0.0)) && (d6_ <= 0.0))) {
        return S1_Near((a_1 + (ac * (d2_ / (d2_ - d6_)))), 3u);
    }
    float va = ((d3_ * d6_) - (d5_ * d4_));
    if ((((va <= 0.0) && ((d4_ - d3_) >= 0.0)) && ((d5_ - d6_) >= 0.0))) {
        return S1_Near((b + ((c - b) * ((d4_ - d3_) / ((d4_ - d3_) + (d5_ - d6_))))), 2u);
    }
    float all_ = (1.0 / ((va + vb) + vc));
    return S1_Near(((a_1 + (ab * (vb * all_))) + (ac * (vc * all_))), 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Meet none() {
    return S2_Meet(-1.0, 0.0, 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Meet meet(vec3 from, vec3 way, vec3 corner, vec3 edge1_, vec3 edge2_) {
    vec3 p_2 = cross(way, edge2_);
    float det = dot(edge1_, p_2);
    if ((abs(det) < 1e-12)) {
        S2_Meet _e10 = none();
        return _e10;
    }
    float scale = (1.0 / det);
    vec3 s = (from - corner);
    float u = (dot(s, p_2) * scale);
    if (((u < 0.0) || (u > 1.0))) {
        S2_Meet _e21 = none();
        return _e21;
    }
    vec3 q = cross(s, edge1_);
    float v = (dot(way, q) * scale);
    if (((v < 0.0) || ((u + v) > 1.0))) {
        S2_Meet _e31 = none();
        return _e31;
    }
    return S2_Meet((dot(edge2_, q) * scale), u, v);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint row = 0u;
    int first = 0;
    int end = 0;
    float best = 3e38;
    uint crossings = 0u;
    int t = 0;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.y)) {
        return;
    }
    uint count = (params.counts.x + params.counts.y);
    uint j_1 = (i - count * (i / count));
    bool moves = (j_1 < params.counts.x);
    row = (((i / count) * 6u) + 3u);
    end = int(params.counts.z);
    if (moves) {
        uint _e28 = row;
        row = (_e28 - 3u);
        int _e31 = end;
        first = _e31;
        int _e32 = first;
        end = (_e32 + int(params.counts.w));
    }
    vec4 _e39 = b_points[j_1];
    vec4 q_1 = vec4(_e39.xyz, 1.0);
    uint _e44 = row;
    vec4 _e46 = b_rows[_e44];
    uint _e49 = row;
    vec4 _e53 = b_rows[(_e49 + 1u)];
    uint _e56 = row;
    vec4 _e60 = b_rows[(_e56 + 2u)];
    vec3 at = vec3(dot(_e46, q_1), dot(_e53, q_1), dot(_e60, q_1));
    vec3 way_1 = params.ray.xyz;
    int t_end1_ = end;
    int _e70 = first;
    t = _e70;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e115 = t;
            t = (_e115 + 1);
        }
        loop_init = false;
        int _e72 = t;
        if ((_e72 < t_end1_)) {
        } else {
            break;
        }
        {
            int _e75 = t;
            vec4 _e79 = b_corners[(_e75 * 3)];
            vec3 a_2 = _e79.xyz;
            int _e82 = t;
            vec4 _e88 = b_corners[((_e82 * 3) + 1)];
            vec3 b_1 = _e88.xyz;
            int _e91 = t;
            vec4 _e97 = b_corners[((_e91 * 3) + 2)];
            vec3 c_1 = _e97.xyz;
            S1_Near _e99 = nearest(at, a_2, b_1, c_1);
            vec3 d_1 = (at - _e99.at);
            float _e102 = best;
            best = min(_e102, dot(d_1, d_1));
            S2_Meet _e107 = meet(at, way_1, a_2, (b_1 - a_2), (c_1 - a_2));
            if ((_e107.t > 0.0)) {
                uint _e111 = crossings;
                crossings = (_e111 + 1u);
            }
        }
    }
    float _e119 = best;
    b_distances[i] = sqrt(_e119);
    uint _e123 = crossings;
    b_inside[i] = (_e123 & 1u);
    return;
}

)")};

inline Kernel sweep() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}), 5};
}

} // namespace nemi::compute::joint_sweep
