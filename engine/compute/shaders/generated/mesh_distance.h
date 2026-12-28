// Made by tools/fledge/shaders.py from mesh_distance.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::mesh_distance {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Node {
    float4 low;
    float4 high;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(struct Near {
    float3 at;
    uint part;
};

)"),
NEMI_MSL_SOURCE(R"(struct Triangle {
    float4 a;
    float4 b;
    float4 c;
    float4 face;
    float4 ab;
    float4 bc;
    float4 ca;
    float4 na;
    float4 nb;
    float4 nc;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 size_;
    float4 origin;
    uint4 range;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint none() {
    return uint(4294967295u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float to_box(S1_Node n, float3 p) {
    float3 d = p - clamp(p, n.low.xyz, n.high.xyz);
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Near nearest(float3 p, float3 a, float3 b, float3 c) {
    float3 ab = b - a;
    float3 ac = c - a;
    float3 ap = p - a;
    float d1 = dot(ab, ap);
    float d2 = dot(ac, ap);
    if ((d1 <= 0.0f) && (d2 <= 0.0f)) {
        return Near{a, uint(4)};
    }
    float3 bp = p - b;
    float d3 = dot(ab, bp);
    float d4 = dot(ac, bp);
    if ((d3 >= 0.0f) && (d4 <= d3)) {
        return Near{b, uint(5)};
    }
    float vc = d1 * d4 - d3 * d2;
    if (((vc <= 0.0f) && (d1 >= 0.0f)) && (d3 <= 0.0f)) {
        return Near{a + ab * (d1 / (d1 - d3)), uint(1)};
    }
    float3 cp = p - c;
    float d5 = dot(ab, cp);
    float d6 = dot(ac, cp);
    if ((d6 >= 0.0f) && (d5 <= d6)) {
        return Near{c, uint(6)};
    }
    float vb = d5 * d2 - d1 * d6;
    if (((vb <= 0.0f) && (d2 >= 0.0f)) && (d6 <= 0.0f)) {
        return Near{a + ac * (d2 / (d2 - d6)), uint(3)};
    }
    float va = d3 * d6 - d5 * d4;
    if (((va <= 0.0f) && (d4 - d3 >= 0.0f)) && (d5 - d6 >= 0.0f)) {
        return Near{b + (c - b) * ((d4 - d3) / (d4 - d3 + (d5 - d6))), uint(2)};
    }
    float all_ = 1.0f / (va + vb + vc);
    return Near{a + ab * (vb * all_) + ac * (vc * all_), uint(0)};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Node* nodes [[buffer(0)]], const device uint* order [[buffer(1)]], const device Triangle* triangles [[buffer(2)]], device float* values [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint4 size_ = params.size_;
    uint all_ = (size_.x * size_.y) * size_.z;
    uint i = id.x + params.range.x;
    if (i >= select(all_, min(params.range.y, all_), params.range.y > 0u)) {
        return;
    }
    float3 q = params.origin.xyz + float3(params.origin.w * float(i % size_.x), params.origin.w * float((i / size_.x) % size_.y), params.origin.w * float(i / (size_.x * size_.y)));
    float best = 3.4e38f;
    uint found = none();
    Near near = Near{float3(0.0f), uint(0)};
    uint stack[64];
    for (int i_1 = 0; i_1 < 64; i_1++) { stack[i_1] = uint(0); }
    int top = 0;
    uint node = uint(0);
    while (size_.w > 0u) {
        if (to_box(nodes[node], q) <= best) {
            uint4 info = nodes[node].info;
            if (info.z == none()) {
                for (int j = 0, j_end2 = int(info.y); j < j_end2; j++) {
                    uint t = order[info.x + uint(j)];
                    Near n = nearest(q, triangles[t].a.xyz, triangles[t].b.xyz, triangles[t].c.xyz);
                    float3 d = q - n.at;
                    float far = d.x * d.x + d.y * d.y + d.z * d.z;
                    if ((far < best) || ((far == best) && (t < found))) {
                        best = far;
                        found = t;
                        near = n;
                    }
                }
            } else {
                if (top + 2 > 64) {
                    break;
                }
                bool z_first = to_box(nodes[info.z], q) <= to_box(nodes[info.w], q);
                stack[top] = select(info.z, info.w, z_first);
                node = select(info.w, info.z, z_first);
                top += 1;
                continue;
            }
        }
        if (top == 0) {
            break;
        }
        top -= 1;
        node = stack[top];
    }
    if (found == none()) {
        values[i] = 3.4e38f;
        return;
    }
    float4 normal = triangles[found].face;
    if (near.part == 1u) {
        normal = triangles[found].ab;
    }
    if (near.part == 2u) {
        normal = triangles[found].bc;
    }
    if (near.part == 3u) {
        normal = triangles[found].ca;
    }
    if (near.part == 4u) {
        normal = triangles[found].na;
    }
    if (near.part == 5u) {
        normal = triangles[found].nb;
    }
    if (near.part == 6u) {
        normal = triangles[found].nc;
    }
    values[i] = select(sqrt(best), -sqrt(best), dot(q - near.at, normal.xyz) < 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* volume [[buffer(0)]], const device float4* places [[buffer(1)]], device float* values [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.size_.w) {
        return;
    }
    uint3 size_ = params.size_.xyz;
    uint3 cell = uint3(0u);
    float3 part = float3(0.0f);
    for (int a = 0, a_end1 = 3; a < a_end1; a++) {
        float g = clamp((places[i][a] - params.origin[a]) / params.origin.w, 0.0f, float(size_[a] - 1u));
        if (size_[a] > 1u) {
            cell[a] = min(uint(g), size_[a] - 2u);
            part[a] = g - float(cell[a]);
        }
    }
    uint3 end = min(cell + uint3(1u), size_ - uint3(1u));
    uint y0 = cell.y * size_.x;
    uint y1 = end.y * size_.x;
    uint z0 = (cell.z * size_.y) * size_.x;
    uint z1 = (end.z * size_.y) * size_.x;
    float a = volume[(z0 + y0) + cell.x];
    float b = volume[(z0 + y1) + cell.x];
    float c = volume[(z1 + y0) + cell.x];
    float d = volume[(z1 + y1) + cell.x];
    float x00 = a + (volume[(z0 + y0) + end.x] - a) * part.x;
    float x10 = b + (volume[(z0 + y1) + end.x] - b) * part.x;
    float x01 = c + (volume[(z1 + y0) + end.x] - c) * part.x;
    float x11 = d + (volume[(z1 + y1) + end.x] - d) * part.x;
    float low = x00 + (x10 - x00) * part.y;
    float high = x01 + (x11 - x01) * part.y;
    values[i] = low + (high - low) * part.z;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Node {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct Near {
    vec3 at;
    uint part;
};
struct Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
    vec4 face;
    vec4 ab;
    vec4 bc;
    vec4 ca;
    vec4 na;
    vec4 nb;
    vec4 nc;
};
struct Params {
    uvec4 size;
    vec4 origin;
    uvec4 range;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_order[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { Triangle b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { float b_values[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uint none() {
    return 4294967295u;
}

)"),
NEMI_COMPUTE_GLSL(R"(float to_box(S1_Node n, vec3 p) {
    vec3 d = (p - clamp(p, n.low.xyz, n.high.xyz));
    return (((d.x * d.x) + (d.y * d.y)) + (d.z * d.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(Near nearest(vec3 p_1, vec3 a_1, vec3 b, vec3 c) {
    vec3 ab = (b - a_1);
    vec3 ac = (c - a_1);
    vec3 ap = (p_1 - a_1);
    float d1_ = dot(ab, ap);
    float d2_ = dot(ac, ap);
    if (((d1_ <= 0.0) && (d2_ <= 0.0))) {
        return Near(a_1, 4u);
    }
    vec3 bp = (p_1 - b);
    float d3_ = dot(ab, bp);
    float d4_ = dot(ac, bp);
    if (((d3_ >= 0.0) && (d4_ <= d3_))) {
        return Near(b, 5u);
    }
    float vc = ((d1_ * d4_) - (d3_ * d2_));
    if ((((vc <= 0.0) && (d1_ >= 0.0)) && (d3_ <= 0.0))) {
        return Near((a_1 + (ab * (d1_ / (d1_ - d3_)))), 1u);
    }
    vec3 cp = (p_1 - c);
    float d5_ = dot(ab, cp);
    float d6_ = dot(ac, cp);
    if (((d6_ >= 0.0) && (d5_ <= d6_))) {
        return Near(c, 6u);
    }
    float vb = ((d5_ * d2_) - (d1_ * d6_));
    if ((((vb <= 0.0) && (d2_ >= 0.0)) && (d6_ <= 0.0))) {
        return Near((a_1 + (ac * (d2_ / (d2_ - d6_)))), 3u);
    }
    float va = ((d3_ * d6_) - (d5_ * d4_));
    if ((((va <= 0.0) && ((d4_ - d3_) >= 0.0)) && ((d5_ - d6_) >= 0.0))) {
        return Near((b + ((c - b) * ((d4_ - d3_) / ((d4_ - d3_) + (d5_ - d6_))))), 2u);
    }
    float all_ = (1.0 / ((va + vb) + vc));
    return Near(((a_1 + (ab * (vb * all_))) + (ac * (vc * all_))), 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    float best = 3.4e38;
    uint found = 0u;
    Near near = Near(vec3(0.0), 0u);
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    int top = 0;
    uint node = 0u;
    int j = 0;
    vec4 normal = vec4(0.0);
    Params params = b_params;
    uvec4 size = params.size;
    uint all_1 = ((size.x * size.y) * size.z);
    uint i = (id.x + params.range.x);
    if ((i >= ((params.range.y > 0u) ? min(params.range.y, all_1) : all_1))) {
        return;
    }
    uint _e26 = size.x;
    uint _e33 = (i / size.x);
    uint _e34 = size.y;
    vec3 q = (params.origin.xyz + vec3((params.origin.w * float((i - _e26 * (i / _e26)))), (params.origin.w * float((_e33 - _e34 * (_e33 / _e34)))), (params.origin.w * float((i / (size.x * size.y))))));
    uint _e50 = none();
    found = _e50;
    while(true) {
        if ((size.w > 0u)) {
        } else {
            break;
        }
        {
            uint _e131 = node;
            S1_Node _e133 = b_nodes[_e131];
            float _e134 = to_box(_e133, q);
            float _e135 = best;
            if ((_e134 <= _e135)) {
                uint _e138 = node;
                uvec4 info = b_nodes[_e138].info;
                uint _e143 = none();
                if ((info.z == _e143)) {
                    int j_end2_ = int(info.y);
                    j = 0;
                    bool loop_init = true;
                    while(true) {
                        if (!loop_init) {
                            int _e196 = j;
                            j = (_e196 + 1);
                        }
                        loop_init = false;
                        int _e149 = j;
                        if ((_e149 < j_end2_)) {
                        } else {
                            break;
                        }
                        {
                            int _e153 = j;
                            uint t = b_order[(info.x + uint(_e153))];
                            vec4 _e161 = b_triangles[t].a;
                            vec4 _e166 = b_triangles[t].b;
                            vec4 _e171 = b_triangles[t].c;
                            Near _e173 = nearest(q, _e161.xyz, _e166.xyz, _e171.xyz);
                            vec3 d_1 = (q - _e173.at);
                            float far = (((d_1.x * d_1.x) + (d_1.y * d_1.y)) + (d_1.z * d_1.z));
                            float _e187 = best;
                            float _e189 = best;
                            uint _e191 = found;
                            if (((far < _e187) || ((far == _e189) && (t < _e191)))) {
                                best = far;
                                found = t;
                                near = _e173;
                            }
                        }
                    }
                } else {
                    int _e198 = top;
                    if (((_e198 + 2) > 64)) {
                        break;
                    }
                    S1_Node _e206 = b_nodes[info.z];
                    float _e207 = to_box(_e206, q);
                    S1_Node _e211 = b_nodes[info.w];
                    float _e212 = to_box(_e211, q);
                    bool z_first = (_e207 <= _e212);
                    int _e214 = top;
                    stack[_e214] = (z_first ? info.w : info.z);
                    node = (z_first ? info.z : info.w);
                    int _e222 = top;
                    top = (_e222 + 1);
                    continue;
                }
            }
            int _e225 = top;
            if ((_e225 == 0)) {
                break;
            }
            int _e228 = top;
            top = (_e228 - 1);
            int _e231 = top;
            uint _e233 = stack[_e231];
            node = _e233;
        }
    }
    uint _e234 = found;
    uint _e235 = none();
    if ((_e234 == _e235)) {
        b_values[i] = 3.4e38;
        return;
    }
    uint _e241 = found;
    vec4 _e244 = b_triangles[_e241].face;
    normal = _e244;
    uint _e247 = near.part;
    if ((_e247 == 1u)) {
        uint _e251 = found;
        vec4 _e254 = b_triangles[_e251].ab;
        normal = _e254;
    }
    uint _e256 = near.part;
    if ((_e256 == 2u)) {
        uint _e260 = found;
        vec4 _e263 = b_triangles[_e260].bc;
        normal = _e263;
    }
    uint _e265 = near.part;
    if ((_e265 == 3u)) {
        uint _e269 = found;
        vec4 _e272 = b_triangles[_e269].ca;
        normal = _e272;
    }
    uint _e274 = near.part;
    if ((_e274 == 4u)) {
        uint _e278 = found;
        vec4 _e281 = b_triangles[_e278].na;
        normal = _e281;
    }
    uint _e283 = near.part;
    if ((_e283 == 5u)) {
        uint _e287 = found;
        vec4 _e290 = b_triangles[_e287].nb;
        normal = _e290;
    }
    uint _e292 = near.part;
    if ((_e292 == 6u)) {
        uint _e296 = found;
        vec4 _e299 = b_triangles[_e296].nc;
        normal = _e299;
    }
    float _e302 = best;
    float _e304 = best;
    vec3 _e308 = near.at;
    vec4 _e310 = normal;
    b_values[i] = ((dot((q - _e308), _e310.xyz) < 0.0) ? -(sqrt(_e304)) : sqrt(_e302));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 size;
    vec4 origin;
    uvec4 range;
};
layout(std430, binding = 0) readonly buffer Block0 { float b_volume[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { vec4 b_places[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { float b_values[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uvec3 cell = uvec3(0u);
    vec3 part = vec3(0.0);
    int a = 0;
    Params params = b_params;
    uint i = id_1.x;
    if ((i >= params.size.w)) {
        return;
    }
    uvec3 size = params.size.xyz;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e59 = a;
            a = (_e59 + 1);
        }
        loop_init = false;
        int _e18 = a;
        if ((_e18 < 3)) {
        } else {
            break;
        }
        {
            int _e22 = a;
            float _e24 = b_places[i][_e22];
            int _e26 = a;
            int _e32 = a;
            float g = clamp(((_e24 - params.origin[_e26]) / params.origin.w), 0.0, float((size[_e32] - 1u)));
            int _e39 = a;
            if ((size[_e39] > 1u)) {
                int _e43 = a;
                int _e46 = a;
                cell[_e43] = min(uint(g), (size[_e46] - 2u));
                int _e51 = a;
                int _e53 = a;
                uint _e55 = cell[_e53];
                part[_e51] = (g - float(_e55));
            }
        }
    }
    uvec3 _e61 = cell;
    uvec3 end = min((_e61 + uvec3(1u)), (size - uvec3(1u)));
    uint _e70 = cell.y;
    uint y0_ = (_e70 * size.x);
    uint y1_ = (end.y * size.x);
    uint _e77 = cell.z;
    uint z0_ = ((_e77 * size.y) * size.x);
    uint z1_ = ((end.z * size.y) * size.x);
    uint _e90 = cell.x;
    float a_2 = b_volume[((z0_ + y0_) + _e90)];
    uint _e97 = cell.x;
    float b_1 = b_volume[((z0_ + y1_) + _e97)];
    uint _e104 = cell.x;
    float c_1 = b_volume[((z1_ + y0_) + _e104)];
    uint _e111 = cell.x;
    float d_1 = b_volume[((z1_ + y1_) + _e111)];
    float _e120 = b_volume[((z0_ + y0_) + end.x)];
    float _e123 = part.x;
    float x00_ = (a_2 + ((_e120 - a_2) * _e123));
    float _e131 = b_volume[((z0_ + y1_) + end.x)];
    float _e134 = part.x;
    float x10_ = (b_1 + ((_e131 - b_1) * _e134));
    float _e142 = b_volume[((z1_ + y0_) + end.x)];
    float _e145 = part.x;
    float x01_ = (c_1 + ((_e142 - c_1) * _e145));
    float _e153 = b_volume[((z1_ + y1_) + end.x)];
    float _e156 = part.x;
    float x11_ = (d_1 + ((_e153 - d_1) * _e156));
    float _e161 = part.y;
    float low = (x00_ + ((x10_ - x00_) * _e161));
    float _e166 = part.y;
    float high = (x01_ + ((x11_ - x01_) * _e166));
    float _e173 = part.z;
    b_values[i] = (low + ((high - low) * _e173));
    return;
}

)")};

inline Kernel bake() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}), 4};
}

inline Kernel sampleAt() {
    return {joined(kMetal, {0, 4, 9}),
            joined(kGlsl, {0, 10, 11, 12, 5, 13}), 3};
}

} // namespace nemi::compute::mesh_distance
