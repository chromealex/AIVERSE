// Made by tools/fledge/shaders.py from field_make.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::field_make {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Triangle {
    float4 a;
    float4 b;
    float4 c;
};

)"),
NEMI_MSL_SOURCE(R"(struct Mesh {
    float4 origin;
    uint4 counts;
    uint4 limits;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 point_at(float4 origin, uint i, uint side) {
    return origin.xyz + (float3(float3(uint3(i % side, (i / side) % side, i / (side * side)))) - float3(1.0f)) * origin.w;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float far() {
    return as_type<float>(uint(2139095039));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float square_to_line(float3 p, float3 a, float3 b) {
    float3 d = b - a;
    float l = dot(d, d);
    float t = float(0.0f);
    if (l > 0.0f) {
        t = clamp(dot(p - a, d) / l, 0.0f, 1.0f);
    }
    float3 q = p - a - d * t;
    return dot(q, q);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float square_to_triangle(float3 p, float3 a, float3 b, float3 c) {
    float3 ab = b - a;
    float3 ac = c - a;
    float3 ap = p - a;
    float3 n = cross(ab, ac);
    float nn = dot(n, n);
    float best = min(square_to_line(p, a, b), min(square_to_line(p, b, c), square_to_line(p, c, a)));
    if (nn > 0.0f) {
        float plane = dot(ap, n);
        float3 q = ap - n * (plane / nn);
        float u = dot(cross(q, ac), n) / nn;
        float v = dot(cross(ab, q), n) / nn;
        if (((u >= 0.0f) && (v >= 0.0f)) && (u + v <= 1.0f)) {
            return min(best, plane * plane / nn);
        }
    }
    return best;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Triangle* triangles [[buffer(0)]], device float* values [[buffer(1)]], constant Mesh& params [[buffer(8)]]) {
    uint i = id.x;
    uint side = params.counts.x;
    if ((i >= params.counts.y) || (side == 0u)) {
        return;
    }
    float3 p = point_at(params.origin, i, side);
    float best = far();
    for (uint j = 0u, j_end1 = params.counts.z; j < j_end1; j++) {
        best = min(best, square_to_triangle(p, triangles[j].a.xyz, triangles[j].b.xyz, triangles[j].c.xyz));
    }
    values[i] = sqrt(best);
}

)"),
NEMI_MSL_SOURCE(R"(struct S1_Node {
    float4 low;
    float4 high;
    uint4 links;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float square_to_box(float3 p, S1_Node n) {
    float3 d = max(max(n.low.xyz - p, p - n.high.xyz), float3(0.0f));
    return dot(d, d);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Triangle* triangles [[buffer(0)]], device float* values [[buffer(1)]], const device S1_Node* nodes [[buffer(2)]], constant Mesh& params [[buffer(8)]]) {
    uint i = id.x;
    uint side = params.counts.x;
    if ((i >= params.counts.y) || (side == 0u)) {
        return;
    }
    values[i] = -1.0f;
    if ((params.counts.z == 0u) || (params.counts.w == 0u)) {
        return;
    }
    float3 p = point_at(params.origin, i, side);
    uint stack[64];
    for (int i_1 = 0; i_1 < 64; i_1++) { stack[i_1] = uint(0); }
    int depth = 1;
    uint visits = uint(0);
    float best = far();
    while (depth > 0) {
        if (visits >= params.limits.x) {
            return;
        }
        visits = visits + 1u;
        depth -= 1;
        uint at = stack[depth];
        if (at >= params.counts.w) {
            return;
        }
        S1_Node node = nodes[at];
        if (square_to_box(p, node) > best) {
            continue;
        }
        uint first = node.links.x;
        uint count = node.links.y;
        if (count != 0u) {
            if (((first >= params.counts.z) || (count > (params.counts.z - first))) || (count > 8u)) {
                return;
            }
            for (uint j = first, j_end2 = (first + count); j < j_end2; j++) {
                float d = square_to_triangle(p, triangles[j].a.xyz, triangles[j].b.xyz, triangles[j].c.xyz);
                if (!((d >= 0.0f) && (d < far()))) {
                    return;
                }
                best = min(best, d);
            }
        } else {
            uint a = node.links.z;
            uint b = node.links.w;
            if (((a >= params.counts.w) || (b >= params.counts.w)) || (depth > 62)) {
                return;
            }
            bool near = square_to_box(p, nodes[a]) <= square_to_box(p, nodes[b]);
            stack[depth] = select(a, b, near);
            stack[depth + 1] = select(b, a, near);
            depth += 2;
        }
    }
    if (best < far()) {
        float limit = as_type<float>(params.limits.y);
        values[i] = sqrt(best);
        if (limit > 0.0f) {
            values[i] = min(sqrt(best), limit);
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct Shape {
    float4 a;
    float4 b;
    uint4 mode;
};

)"),
NEMI_MSL_SOURCE(R"(struct Carve {
    float4 origin;
    uint4 counts;
    float4 settings;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool right_pair(float2 v) {
    return ((v.x <= v.y) && (abs(v.x) < far())) && (abs(v.y) < far());
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float to_shape(Shape s, float3 p) {
    float3 q = p - s.a.xyz;
    if (s.mode.x == 0u) {
        return length(q) - s.a.w;
    }
    if (s.mode.x == 1u) {
        float3 t = abs(q) - s.b.xyz;
        return length(max(t, float3(0.0f))) + min(max(t.x, max(t.y, t.z)), 0.0f);
    }
    float3 axis = s.b.xyz - s.a.xyz;
    float l = dot(axis, axis);
    float t = float(0.0f);
    if (l > 0.0f) {
        t = clamp(dot(q, axis) / l, 0.0f, 1.0f);
    }
    return length(q - axis * t) - s.a.w;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float2* base [[buffer(0)]], const device Shape* shapes [[buffer(1)]], device float2* values [[buffer(2)]], constant Carve& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.y) {
        return;
    }
    values[i] = float2(1.0f, -1.0f);
    float2 v = base[i];
    if (!right_pair(v)) {
        return;
    }
    float3 p = point_at(params.origin, i, params.counts.x);
    for (uint j = 0u, j_end1 = params.counts.z; j < j_end1; j++) {
        Shape s = shapes[j];
        if ((s.mode.x > 2u) || (s.mode.y > 2u)) {
            return;
        }
        float d = to_shape(s, p);
        float error = s.b.w + params.settings.x;
        float2 b = float2(d - error, d + error);
        if (!right_pair(b)) {
            return;
        }
        if (s.mode.y == 0u) {
            v = min(v, b);
        }
        if (s.mode.y == 1u) {
            v = max(v, b);
        }
        if (s.mode.y == 2u) {
            v = max(v, float2(-b.y, -b.x));
        }
    }
    values[i] = clamp(v, float2(-params.settings.y), float2(params.settings.y));
}

)"),
NEMI_MSL_SOURCE(R"(struct Between {
    uint at;
    uint row;
    float2 f;
};

)"),
NEMI_MSL_SOURCE(R"(struct Ground {
    float4 origin;
    float4 grid;
    uint4 counts;
    float4 error;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool inside(float2 uv, uint width, uint height_var) {
    return (((uv.x >= 0.0f) && (uv.y >= 0.0f)) && (uv.x <= float(width - 1u))) && (uv.y <= float(height_var - 1u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Between between(float2 uv, uint width, uint height_var) {
    uint x = min(uint(uv.x), width - 2u);
    uint y = min(uint(uv.y), height_var - 2u);
    return Between{(y * width) + x, width, uv - float2(float2(uint2(x, y)))};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool good_pair(float2 v, float scale) {
    return (((v.x >= 0.0f) && (v.y >= v.x)) && (v.y < far())) && (scale < far());
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float height_buf0(const device float* heights, Between b) {
    return mix(mix(heights[b.at], heights[b.at + 1u], b.f.x), mix(heights[b.at + b.row], heights[(b.at + b.row) + 1u], b.f.x), b.f.y);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* heights [[buffer(0)]], device float2* values [[buffer(1)]], constant Ground& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.y) {
        return;
    }
    values[i] = float2(-1.0f);
    uint side = params.counts.x;
    uint width = params.counts.z;
    if ((((((side < 7u) || (side > 35u)) || (width < 2u)) || (params.counts.w < 2u)) || (params.grid.z <= 0.0f)) || (params.grid.w < 0.0f)) {
        return;
    }
    float3 p = point_at(params.origin, i, side);
    float2 uv = (p.xz - params.grid.xy) / params.grid.z;
    if (!inside(uv, width, params.counts.w)) {
        return;
    }
    float gap = abs(p.y - height_buf0(heights, between(uv, width, params.counts.w)));
    float scale = sqrt(1.0f + params.grid.w * params.grid.w);
    float2 v = float2(max(0.0f, gap / scale - params.error.x), gap + params.error.x);
    if (good_pair(v, scale)) {
        values[i] = v;
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct Planet {
    float4 origin;
    float4 settings;
    uint4 counts;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 pair(float gap, float error, float scale) {
    return float2(max(0.0f, gap - error) / scale, gap + error);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* heights [[buffer(0)]], device float2* values [[buffer(1)]], constant Planet& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.y) {
        return;
    }
    values[i] = float2(-1.0f);
    uint side = params.counts.x;
    uint width = params.counts.z;
    if (((side < 7u) || (side > 35u)) || (width < 2u)) {
        return;
    }
    float3 p = point_at(params.origin, i, side);
    float r = length(p);
    if (!((r > 0.0f) && (r < far()))) {
        return;
    }
    float3 a = abs(p);
    uint face = uint(0);
    float2 uv = float2(0.0f);
    if ((a.x >= a.y) && (a.x >= a.z)) {
        face = select(uint(1), uint(0), p.x >= 0.0f);
        uv = float2(select(p.z, -p.z, p.x >= 0.0f), p.y) / a.x;
    } else if (a.y >= a.z) {
        face = select(uint(3), uint(2), p.y >= 0.0f);
        uv = float2(p.x, select(p.z, -p.z, p.y >= 0.0f)) / a.y;
    } else {
        face = select(uint(5), uint(4), p.z >= 0.0f);
        uv = float2(select(-p.x, p.x, p.z >= 0.0f), p.y) / a.z;
    }
    Between b = between(clamp((uv + float2(1.0f)) * 0.5f, float2(0.0f), float2(1.0f)) * float(width - 1u), width, width);
    b.at = b.at + ((face * width) * width);
    float gap = abs(r - params.settings.x - height_buf0(heights, b));
    float scale = 1.0f + 1.5707964f * (params.settings.z / sqrt(r) / sqrt(params.settings.y));
    float2 v = pair(gap, params.settings.w, scale);
    if (good_pair(v, scale)) {
        values[i] = v;
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct Region {
    float4 origin;
    float4 radial;
    float4 offset;
    float4 right;
    float4 up;
    float4 forward;
    float4 grid;
    float4 settings;
    uint4 counts;
    uint4 face;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* heights [[buffer(0)]], device float2* values [[buffer(1)]], constant Region& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.y) {
        return;
    }
    values[i] = float2(-1.0f);
    float3 p = point_at(params.origin, i, params.counts.x);
    float radius = params.radial.w;
    float3 q = params.up.xyz + (params.right.xyz * p.x + params.up.xyz * p.y + params.forward.xyz * p.z) / radius;
    float r = length(q) * radius;
    if (!((r > 0.0f) && (r < far()))) {
        return;
    }
    float to = q.x;
    float2 uv = float2(-q.z, q.y);
    if (params.face.x == 1u) {
        to = -q.x;
        uv = float2(q.z, q.y);
    }
    if (params.face.x == 2u) {
        to = q.y;
        uv = float2(q.x, -q.z);
    }
    if (params.face.x == 3u) {
        to = -q.y;
        uv = float2(q.x, q.z);
    }
    if (params.face.x == 4u) {
        to = q.z;
        uv = float2(q.x, q.y);
    }
    if (params.face.x >= 5u) {
        to = -q.z;
        uv = float2(-q.x, q.y);
    }
    if (!(to > 0.0f)) {
        return;
    }
    uv = (uv / to - params.grid.xy) / params.grid.z;
    if (!inside(uv, params.counts.z, params.counts.w)) {
        return;
    }
    float3 s = p / radius;
    float high = params.offset.x + (2.0f * dot(params.radial.xyz, p) + dot(p, s)) / (sqrt(max(0.0f, 1.0f + 2.0f * dot(params.radial.xyz, s) + dot(s, s))) + 1.0f);
    float gap = abs(high - height_buf0(heights, between(uv, params.counts.z, params.counts.w)));
    float scale = 1.0f + 1.5707964f * (params.grid.w / sqrt(r) / sqrt(params.settings.x));
    float2 v = pair(gap, params.settings.y, scale);
    if (good_pair(v, scale)) {
        values[i] = v;
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct Join {
    uint4 counts;
    float4 settings;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float2* ground [[buffer(0)]], const device float* mesh_ [[buffer(1)]], device float2* values [[buffer(2)]], constant Join& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    values[i] = float2(-1.0f);
    float2 t = ground[i];
    float m = mesh_[i];
    if (!(((((t.x >= 0.0f) && (t.y >= t.x)) && (t.y < far())) && (m >= 0.0f)) && (m < far()))) {
        return;
    }
    values[i] = min(float2(min(t.x, max(0.0f, m - params.settings.x)), min(t.y, m + params.settings.x)), float2(params.settings.y));
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
};
struct Mesh {
    vec4 origin;
    uvec4 counts;
    uvec4 limits;
};
layout(std430, binding = 0) readonly buffer Block0 { Triangle b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { float b_values[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Mesh b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(vec3 point_at(vec4 origin, uint i, uint side) {
    uint _e5 = (i / side);
    return (origin.xyz + ((vec3(vec3(uvec3((i - side * (i / side)), (_e5 - side * (_e5 / side)), (i / (side * side))))) - vec3(1.0)) * origin.w));
}

)"),
NEMI_COMPUTE_GLSL(R"(float far() {
    return uintBitsToFloat(2139095039u);
}

)"),
NEMI_COMPUTE_GLSL(R"(float square_to_line(vec3 p, vec3 a, vec3 b_1) {
    float t = 0.0;
    vec3 d = (b_1 - a);
    float l = dot(d, d);
    if ((l > 0.0)) {
        t = clamp((dot((p - a), d) / l), 0.0, 1.0);
    }
    float _e16 = t;
    vec3 q = ((p - a) - (d * _e16));
    return dot(q, q);
}

)"),
NEMI_COMPUTE_GLSL(R"(float square_to_triangle(vec3 p_1, vec3 a_1, vec3 b_2, vec3 c) {
    vec3 ab = (b_2 - a_1);
    vec3 ac = (c - a_1);
    vec3 ap = (p_1 - a_1);
    vec3 n_1 = cross(ab, ac);
    float nn = dot(n_1, n_1);
    float _e9 = square_to_line(p_1, a_1, b_2);
    float _e10 = square_to_line(p_1, b_2, c);
    float _e11 = square_to_line(p_1, c, a_1);
    float best_2 = min(_e9, min(_e10, _e11));
    if ((nn > 0.0)) {
        float plane = dot(ap, n_1);
        vec3 q_1 = (ap - (n_1 * (plane / nn)));
        float u = (dot(cross(q_1, ac), n_1) / nn);
        float v_3 = (dot(cross(ab, q_1), n_1) / nn);
        if ((((u >= 0.0) && (v_3 >= 0.0)) && ((u + v_3) <= 1.0))) {
            return min(best_2, ((plane * plane) / nn));
        }
    }
    return best_2;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    float best = 0.0;
    uint j = 0u;
    Mesh params = b_params;
    uint i_1 = id.x;
    uint side_1 = params.counts.x;
    if (((i_1 >= params.counts.y) || (side_1 == 0u))) {
        return;
    }
    vec3 _e13 = point_at(params.origin, i_1, side_1);
    float _e14 = far();
    best = _e14;
    uint j_end1_ = params.counts.z;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e44 = j;
            j = (_e44 + 1u);
        }
        loop_init = false;
        uint _e20 = j;
        if ((_e20 < j_end1_)) {
        } else {
            break;
        }
        {
            float _e22 = best;
            uint _e24 = j;
            vec4 _e27 = b_triangles[_e24].a;
            uint _e30 = j;
            vec4 _e33 = b_triangles[_e30].b;
            uint _e36 = j;
            vec4 _e39 = b_triangles[_e36].c;
            float _e41 = square_to_triangle(_e13, _e27.xyz, _e33.xyz, _e39.xyz);
            best = min(_e22, _e41);
        }
    }
    float _e48 = best;
    b_values[i_1] = sqrt(_e48);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
};
struct Mesh {
    vec4 origin;
    uvec4 counts;
    uvec4 limits;
};
struct S1_Node {
    vec4 low;
    vec4 high;
    uvec4 links;
};
layout(std430, binding = 0) readonly buffer Block0 { Triangle b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { S1_Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(float square_to_box(vec3 p_2, S1_Node n) {
    vec3 d_1 = max(max((n.low.xyz - p_2), (p_2 - n.high.xyz)), vec3(0.0));
    return dot(d_1, d_1);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    int depth = 1;
    uint visits = 0u;
    float best_1 = 0.0;
    uint j_1 = 0u;
    bool local = false;
    Mesh params = b_params;
    uint i_1 = id_1.x;
    uint side_1 = params.counts.x;
    if (((i_1 >= params.counts.y) || (side_1 == 0u))) {
        return;
    }
    b_values[i_1] = -1.0;
    if (((params.counts.z == 0u) || (params.counts.w == 0u))) {
        return;
    }
    vec3 _e25 = point_at(params.origin, i_1, side_1);
    float _e96 = far();
    best_1 = _e96;
    while(true) {
        int _e98 = depth;
        if ((_e98 > 0)) {
        } else {
            break;
        }
        {
            uint _e101 = visits;
            if ((_e101 >= params.limits.x)) {
                return;
            }
            uint _e105 = visits;
            visits = (_e105 + 1u);
            int _e108 = depth;
            depth = (_e108 - 1);
            int _e111 = depth;
            uint at = stack[_e111];
            if ((at >= params.counts.w)) {
                return;
            }
            S1_Node node = b_nodes[at];
            float _e120 = square_to_box(_e25, node);
            float _e121 = best_1;
            if ((_e120 > _e121)) {
                continue;
            }
            uint first = node.links.x;
            uint count = node.links.y;
            if ((count != 0u)) {
                if ((((first >= params.counts.z) || (count > (params.counts.z - first))) || (count > 8u))) {
                    return;
                }
                uint j_end3_ = (first + count);
                j_1 = first;
                bool loop_init = true;
                while(true) {
                    if (!loop_init) {
                        uint _e175 = j_1;
                        j_1 = (_e175 + 1u);
                    }
                    loop_init = false;
                    uint _e142 = j_1;
                    if ((_e142 < j_end3_)) {
                    } else {
                        break;
                    }
                    {
                        uint _e145 = j_1;
                        vec4 _e148 = b_triangles[_e145].a;
                        uint _e151 = j_1;
                        vec4 _e154 = b_triangles[_e151].b;
                        uint _e157 = j_1;
                        vec4 _e160 = b_triangles[_e157].c;
                        float _e162 = square_to_triangle(_e25, _e148.xyz, _e154.xyz, _e160.xyz);
                        if ((_e162 >= 0.0)) {
                            float _e167 = far();
                            local = (_e162 < _e167);
                        } else {
                            local = false;
                        }
                        bool _e170 = local;
                        if (!(_e170)) {
                            return;
                        }
                        float _e172 = best_1;
                        best_1 = min(_e172, _e162);
                    }
                }
            } else {
                uint a_2 = node.links.z;
                uint b_6 = node.links.w;
                int _e188 = depth;
                if ((((a_2 >= params.counts.w) || (b_6 >= params.counts.w)) || (_e188 > 62))) {
                    return;
                }
                S1_Node _e194 = b_nodes[a_2];
                float _e195 = square_to_box(_e25, _e194);
                S1_Node _e198 = b_nodes[b_6];
                float _e199 = square_to_box(_e25, _e198);
                bool near = (_e195 <= _e199);
                int _e201 = depth;
                stack[_e201] = (near ? b_6 : a_2);
                int _e204 = depth;
                stack[(_e204 + 1)] = (near ? a_2 : b_6);
                int _e209 = depth;
                depth = (_e209 + 2);
            }
        }
    }
    float _e212 = best_1;
    float _e213 = far();
    if ((_e212 < _e213)) {
        float limit = uintBitsToFloat(params.limits.y);
        float _e220 = best_1;
        b_values[i_1] = sqrt(_e220);
        if ((limit > 0.0)) {
            float _e226 = best_1;
            b_values[i_1] = min(sqrt(_e226), limit);
            return;
        } else {
            return;
        }
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Shape {
    vec4 a;
    vec4 b;
    uvec4 mode;
};
struct Carve {
    vec4 origin;
    uvec4 counts;
    vec4 settings;
};
layout(std430, binding = 0) readonly buffer Block0 { vec2 b_base[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Shape b_shapes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { vec2 b_values[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Carve b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool right_pair(vec2 v_1) {
    bool local_5 = false;
    bool local_6 = false;
    if ((v_1.x <= v_1.y)) {
        float _e8 = far();
        local_5 = (abs(v_1.x) < _e8);
    } else {
        local_5 = false;
    }
    bool _e11 = local_5;
    if (_e11) {
        float _e16 = far();
        local_6 = (abs(v_1.y) < _e16);
    } else {
        local_6 = false;
    }
    bool _e19 = local_6;
    return _e19;
}

)"),
NEMI_COMPUTE_GLSL(R"(float to_shape(Shape s, vec3 p_3) {
    vec3 t_1 = vec3(0.0);
    float t_2 = 0.0;
    vec3 q_2 = (p_3 - s.a.xyz);
    if ((s.mode.x == 0u)) {
        return (length(q_2) - s.a.w);
    }
    if ((s.mode.x == 1u)) {
        t_1 = (abs(q_2) - s.b.xyz);
        vec3 _e22 = t_1;
        float _e28 = t_1.x;
        float _e30 = t_1.y;
        float _e32 = t_1.z;
        return (length(max(_e22, vec3(0.0))) + min(max(_e28, max(_e30, _e32)), 0.0));
    }
    vec3 axis = (s.b.xyz - s.a.xyz);
    float l_1 = dot(axis, axis);
    if ((l_1 > 0.0)) {
        t_2 = clamp((dot(q_2, axis) / l_1), 0.0, 1.0);
    }
    float _e53 = t_2;
    return (length((q_2 - (axis * _e53))) - s.a.w);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    vec2 v = vec2(0.0);
    uint j_2 = 0u;
    Carve params = b_params;
    uint i_1 = id_2.x;
    if ((i_1 >= params.counts.y)) {
        return;
    }
    b_values[i_1] = vec2(1.0, -1.0);
    vec2 _e14 = b_base[i_1];
    v = _e14;
    vec2 _e16 = v;
    bool _e17 = right_pair(_e16);
    if (!(_e17)) {
        return;
    }
    vec3 _e22 = point_at(params.origin, i_1, params.counts.x);
    uint j_end4_ = params.counts.z;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e77 = j_2;
            j_2 = (_e77 + 1u);
        }
        loop_init = false;
        uint _e27 = j_2;
        if ((_e27 < j_end4_)) {
        } else {
            break;
        }
        {
            uint _e30 = j_2;
            Shape s_1 = b_shapes[_e30];
            if (((s_1.mode.x > 2u) || (s_1.mode.y > 2u))) {
                return;
            }
            float _e42 = to_shape(s_1, _e22);
            float error_1 = (s_1.b.w + params.settings.x);
            vec2 b_6 = vec2((_e42 - error_1), (_e42 + error_1));
            bool _e51 = right_pair(b_6);
            if (!(_e51)) {
                return;
            }
            if ((s_1.mode.y == 0u)) {
                vec2 _e57 = v;
                v = min(_e57, b_6);
            }
            if ((s_1.mode.y == 1u)) {
                vec2 _e63 = v;
                v = max(_e63, b_6);
            }
            if ((s_1.mode.y == 2u)) {
                vec2 _e69 = v;
                v = max(_e69, vec2(-(b_6.y), -(b_6.x)));
            }
        }
    }
    vec2 _e81 = v;
    b_values[i_1] = clamp(_e81, vec2(-(params.settings.y)), vec2(params.settings.y));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Between {
    uint at;
    uint row;
    vec2 f;
};
struct Ground {
    vec4 origin;
    vec4 grid;
    uvec4 counts;
    vec4 error;
};
layout(std430, binding = 0) readonly buffer Block0 { float b_heights[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { vec2 b_values[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Ground b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool inside(vec2 uv_2, uint width, uint height_var) {
    return ((((uv_2.x >= 0.0) && (uv_2.y >= 0.0)) && (uv_2.x <= float((width - 1u)))) && (uv_2.y <= float((height_var - 1u))));
}

)"),
NEMI_COMPUTE_GLSL(R"(Between between(vec2 uv_3, uint width_1, uint height_var_1) {
    uint x = min(uint(uv_3.x), (width_1 - 2u));
    uint y = min(uint(uv_3.y), (height_var_1 - 2u));
    return Between(((y * width_1) + x), width_1, (uv_3 - vec2(vec2(uvec2(x, y)))));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool good_pair(vec2 v_2, float scale) {
    bool local_7 = false;
    bool local_8 = false;
    if (((v_2.x >= 0.0) && (v_2.y >= v_2.x))) {
        float _e12 = far();
        local_7 = (v_2.y < _e12);
    } else {
        local_7 = false;
    }
    bool _e15 = local_7;
    if (_e15) {
        float _e18 = far();
        local_8 = (scale < _e18);
    } else {
        local_8 = false;
    }
    bool _e21 = local_8;
    return _e21;
}

)"),
NEMI_COMPUTE_GLSL(R"(float height_buf0_(Between b_3) {
    float _e4 = b_heights[b_3.at];
    float _e10 = b_heights[(b_3.at + 1u)];
    float _e19 = b_heights[(b_3.at + b_3.row)];
    float _e27 = b_heights[((b_3.at + b_3.row) + 1u)];
    return mix(mix(_e4, _e10, b_3.f.x), mix(_e19, _e27, b_3.f.x), b_3.f.y);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    Ground params = b_params;
    uint i_1 = id_3.x;
    if ((i_1 >= params.counts.y)) {
        return;
    }
    b_values[i_1] = vec2(-1.0);
    uint side_1 = params.counts.x;
    uint width_2 = params.counts.z;
    if (((((((side_1 < 7u) || (side_1 > 35u)) || (width_2 < 2u)) || (params.counts.w < 2u)) || (params.grid.z <= 0.0)) || (params.grid.w < 0.0))) {
        return;
    }
    vec3 _e39 = point_at(params.origin, i_1, side_1);
    vec2 uv_4 = ((_e39.xz - params.grid.xy) / vec2(params.grid.z));
    bool _e50 = inside(uv_4, width_2, params.counts.w);
    if (!(_e50)) {
        return;
    }
    Between _e55 = between(uv_4, width_2, params.counts.w);
    float _e56 = height_buf0_(_e55);
    float gap_1 = abs((_e39.y - _e56));
    float scale_2 = sqrt((1.0 + (params.grid.w * params.grid.w)));
    vec2 v_4 = vec2(max(0.0, ((gap_1 / scale_2) - params.error.x)), (gap_1 + params.error.x));
    bool _e77 = good_pair(v_4, scale_2);
    if (_e77) {
        b_values[i_1] = v_4;
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Between {
    uint at;
    uint row;
    vec2 f;
};
struct Planet {
    vec4 origin;
    vec4 settings;
    uvec4 counts;
};
layout(std430, binding = 0) readonly buffer Block0 { float b_heights[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Planet b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(vec2 pair(float gap, float error, float scale_1) {
    return vec2((max(0.0, (gap - error)) / scale_1), (gap + error));
}

)"),
NEMI_COMPUTE_GLSL(R"(float height_buf0_res(Between b_4) {
    float _e4 = b_heights[b_4.at];
    float _e10 = b_heights[(b_4.at + 1u)];
    float _e19 = b_heights[(b_4.at + b_4.row)];
    float _e27 = b_heights[((b_4.at + b_4.row) + 1u)];
    return mix(mix(_e4, _e10, b_4.f.x), mix(_e19, _e27, b_4.f.x), b_4.f.y);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    bool local_1 = false;
    uint face = 0u;
    vec2 uv = vec2(0.0);
    Between b = Between(0u, 0u, vec2(0.0));
    Planet params = b_params;
    uint i_1 = id_4.x;
    if ((i_1 >= params.counts.y)) {
        return;
    }
    b_values[i_1] = vec2(-1.0);
    uint side_1 = params.counts.x;
    uint width_2 = params.counts.z;
    if ((((side_1 < 7u) || (side_1 > 35u)) || (width_2 < 2u))) {
        return;
    }
    vec3 _e24 = point_at(params.origin, i_1, side_1);
    float r = length(_e24);
    if ((r > 0.0)) {
        float _e30 = far();
        local_1 = (r < _e30);
    } else {
        local_1 = false;
    }
    bool _e33 = local_1;
    if (!(_e33)) {
        return;
    }
    vec3 a_2 = abs(_e24);
    if (((a_2.x >= a_2.y) && (a_2.x >= a_2.z))) {
        face = ((_e24.x >= 0.0) ? 0u : 1u);
        uv = (vec2(((_e24.x >= 0.0) ? -(_e24.z) : _e24.z), _e24.y) / vec2(a_2.x));
    } else {
        if ((a_2.y >= a_2.z)) {
            face = ((_e24.y >= 0.0) ? 2u : 3u);
            uv = (vec2(_e24.x, ((_e24.y >= 0.0) ? -(_e24.z) : _e24.z)) / vec2(a_2.y));
        } else {
            face = ((_e24.z >= 0.0) ? 4u : 5u);
            uv = (vec2(((_e24.z >= 0.0) ? _e24.x : -(_e24.x)), _e24.y) / vec2(a_2.z));
        }
    }
    vec2 _e105 = uv;
    Between _e120 = between((clamp(((_e105 + vec2(1.0)) * 0.5), vec2(0.0), vec2(1.0)) * float((width_2 - 1u))), width_2, width_2);
    b = _e120;
    uint _e124 = b.at;
    uint _e125 = face;
    b.at = (_e124 + ((_e125 * width_2) * width_2));
    Between _e132 = b;
    float _e133 = height_buf0_res(_e132);
    float gap_1 = abs(((r - params.settings.x) - _e133));
    float scale_2 = (1.0 + (1.5707964 * ((params.settings.z / sqrt(r)) / sqrt(params.settings.y))));
    vec2 _e150 = pair(gap_1, params.settings.w, scale_2);
    bool _e151 = good_pair(_e150, scale_2);
    if (_e151) {
        b_values[i_1] = _e150;
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Between {
    uint at;
    uint row;
    vec2 f;
};
struct Region {
    vec4 origin;
    vec4 radial;
    vec4 offset;
    vec4 right;
    vec4 up;
    vec4 forward;
    vec4 grid;
    vec4 settings;
    uvec4 counts;
    uvec4 face;
};
layout(std430, binding = 0) readonly buffer Block0 { float b_heights[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Region b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(float height_buf0_res_res(Between b_5) {
    float _e4 = b_heights[b_5.at];
    float _e10 = b_heights[(b_5.at + 1u)];
    float _e19 = b_heights[(b_5.at + b_5.row)];
    float _e27 = b_heights[((b_5.at + b_5.row) + 1u)];
    return mix(mix(_e4, _e10, b_5.f.x), mix(_e19, _e27, b_5.f.x), b_5.f.y);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_5 = gl_GlobalInvocationID;
    bool local_2 = false;
    float to = 0.0;
    vec2 uv_1 = vec2(0.0);
    Region params = b_params;
    uint i_1 = id_5.x;
    if ((i_1 >= params.counts.y)) {
        return;
    }
    b_values[i_1] = vec2(-1.0);
    vec3 _e14 = point_at(params.origin, i_1, params.counts.x);
    float radius = params.radial.w;
    vec3 q_3 = (params.up.xyz + ((((params.right.xyz * _e14.x) + (params.up.xyz * _e14.y)) + (params.forward.xyz * _e14.z)) / vec3(radius)));
    float r = (length(q_3) * radius);
    if ((r > 0.0)) {
        float _e42 = far();
        local_2 = (r < _e42);
    } else {
        local_2 = false;
    }
    bool _e45 = local_2;
    if (!(_e45)) {
        return;
    }
    to = q_3.x;
    uv_1 = vec2(-(q_3.z), q_3.y);
    if ((params.face.x == 1u)) {
        to = -(q_3.x);
        uv_1 = vec2(q_3.z, q_3.y);
    }
    if ((params.face.x == 2u)) {
        to = q_3.y;
        uv_1 = vec2(q_3.x, -(q_3.z));
    }
    if ((params.face.x == 3u)) {
        to = -(q_3.y);
        uv_1 = vec2(q_3.x, q_3.z);
    }
    if ((params.face.x == 4u)) {
        to = q_3.z;
        uv_1 = vec2(q_3.x, q_3.y);
    }
    if ((params.face.x >= 5u)) {
        to = -(q_3.z);
        uv_1 = vec2(-(q_3.x), q_3.y);
    }
    float _e99 = to;
    if (!((_e99 > 0.0))) {
        return;
    }
    vec2 _e103 = uv_1;
    float _e104 = to;
    uv_1 = (((_e103 / vec2(_e104)) - params.grid.xy) / vec2(params.grid.z));
    vec2 _e114 = uv_1;
    bool _e119 = inside(_e114, params.counts.z, params.counts.w);
    if (!(_e119)) {
        return;
    }
    vec3 s_1 = (_e14 / vec3(radius));
    float high = (params.offset.x + (((2.0 * dot(params.radial.xyz, _e14)) + dot(_e14, s_1)) / (sqrt(max(0.0, ((1.0 + (2.0 * dot(params.radial.xyz, s_1))) + dot(s_1, s_1)))) + 1.0)));
    vec2 _e148 = uv_1;
    Between _e153 = between(_e148, params.counts.z, params.counts.w);
    float _e154 = height_buf0_res_res(_e153);
    float gap_1 = abs((high - _e154));
    float scale_2 = (1.0 + (1.5707964 * ((params.grid.w / sqrt(r)) / sqrt(params.settings.x))));
    vec2 _e171 = pair(gap_1, params.settings.y, scale_2);
    bool _e172 = good_pair(_e171, scale_2);
    if (_e172) {
        b_values[i_1] = _e171;
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Join {
    uvec4 counts;
    vec4 settings;
};
layout(std430, binding = 0) readonly buffer Block0 { vec2 b_ground[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { float b_mesh[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Join b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_6 = gl_GlobalInvocationID;
    bool local_3 = false;
    bool local_4 = false;
    Join params = b_params;
    uint i_1 = id_6.x;
    if ((i_1 >= params.counts.x)) {
        return;
    }
    b_values[i_1] = vec2(-1.0);
    vec2 t_3 = b_ground[i_1];
    float m = b_mesh[i_1];
    if (((t_3.x >= 0.0) && (t_3.y >= t_3.x))) {
        float _e27 = far();
        local_3 = (t_3.y < _e27);
    } else {
        local_3 = false;
    }
    bool _e30 = local_3;
    if ((_e30 && (m >= 0.0))) {
        float _e36 = far();
        local_4 = (m < _e36);
    } else {
        local_4 = false;
    }
    bool _e39 = local_4;
    if (!(_e39)) {
        return;
    }
    b_values[i_1] = min(vec2(min(t_3.x, max(0.0, (m - params.settings.x))), min(t_3.y, (m + params.settings.x))), vec2(params.settings.y));
    return;
}

)")};

inline Kernel distances() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8}), 2};
}

inline Kernel distancesTree() {
    return {joined(kMetal, {0, 8, 1, 2, 3, 4, 9, 5, 6, 10}),
            joined(kGlsl, {0, 9, 2, 10, 3, 4, 5, 6, 7, 11, 12}), 3};
}

inline Kernel carve() {
    return {joined(kMetal, {0, 11, 12, 4, 13, 3, 14, 15}),
            joined(kGlsl, {0, 13, 14, 15, 16, 4, 5, 17, 18, 19}), 3};
}

inline Kernel terrain() {
    return {joined(kMetal, {0, 16, 17, 3, 18, 19, 4, 20, 21, 22}),
            joined(kGlsl, {0, 20, 21, 22, 4, 5, 23, 24, 25, 26, 27}), 2};
}

inline Kernel planet() {
    return {joined(kMetal, {0, 16, 23, 3, 4, 19, 24, 20, 21, 25}),
            joined(kGlsl, {0, 28, 21, 29, 4, 5, 24, 25, 30, 31, 32}), 2};
}

inline Kernel planetRegion() {
    return {joined(kMetal, {0, 16, 26, 3, 4, 18, 19, 24, 20, 21, 27}),
            joined(kGlsl, {0, 33, 21, 34, 4, 5, 23, 24, 25, 30, 35, 36}), 2};
}

inline Kernel join() {
    return {joined(kMetal, {0, 28, 4, 29}),
            joined(kGlsl, {0, 37, 38, 15, 39, 5, 40}), 3};
}

} // namespace nemi::compute::field_make
