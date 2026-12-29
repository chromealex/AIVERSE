// Made by tools/fledge/shaders.py from convex_pairs.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::convex_pairs {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Near {
    float3 at;
    float3 parts;
};

)"),
NEMI_MSL_SOURCE(R"(struct Face {
    uint3 corners;
    float4 plane;
    bool there;
};

)"),
NEMI_MSL_SOURCE(R"(struct Result {
    uint4 info;
    float4 a;
    float4 b;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    float4 tolerance;
};

)"),
NEMI_MSL_SOURCE(R"(struct Corner {
    float3 at;
    float3 a;
    float3 b;
    float part;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int bit(int k, bool on) {
    return select(0, 1 << k, on);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Near nearest(float3 a, float3 b, float3 c) {
    float3 ab = b - a;
    float3 ac = c - a;
    float3 ap = -a;
    float d1 = dot(ab, ap);
    float d2 = dot(ac, ap);
    if ((d1 <= 0.0f) && (d2 <= 0.0f)) {
        return Near{a, float3(1.0f, 0.0f, 0.0f)};
    }
    float3 bp = -b;
    float d3 = dot(ab, bp);
    float d4 = dot(ac, bp);
    if ((d3 >= 0.0f) && (d4 <= d3)) {
        return Near{b, float3(0.0f, 1.0f, 0.0f)};
    }
    float vc = d1 * d4 - d3 * d2;
    if (((vc <= 0.0f) && (d1 >= 0.0f)) && (d3 <= 0.0f)) {
        float v = d1 / (d1 - d3);
        return Near{a + ab * v, float3(1.0f - v, v, 0.0f)};
    }
    float3 cp = -c;
    float d5 = dot(ab, cp);
    float d6 = dot(ac, cp);
    if ((d6 >= 0.0f) && (d5 <= d6)) {
        return Near{c, float3(0.0f, 0.0f, 1.0f)};
    }
    float vb = d5 * d2 - d1 * d6;
    if (((vb <= 0.0f) && (d2 >= 0.0f)) && (d6 <= 0.0f)) {
        float v = d2 / (d2 - d6);
        return Near{a + ac * v, float3(1.0f - v, 0.0f, v)};
    }
    float va = d3 * d6 - d5 * d4;
    if (((va <= 0.0f) && (d4 - d3 >= 0.0f)) && (d5 - d6 >= 0.0f)) {
        float v = (d4 - d3) / (d4 - d3 + (d5 - d6));
        return Near{b + (c - b) * v, float3(0.0f, 1.0f - v, v)};
    }
    float all_ = 1.0f / (va + vb + vc);
    float v = vb * all_;
    float u = vc * all_;
    return Near{a + ab * v + ac * u, float3(1.0f - v - u, v, u)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Face no_face() {
    return Face{uint3(0u), float4(0.0f), false};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Face face(uint x, uint y, uint z, float3 a, float3 b, float3 c) {
    float3 n = cross(b - a, c - a);
    float l = length(n);
    if (l == 0.0f) {
        return no_face();
    }
    float3 normal = n / l;
    float d = dot(normal, a);
    if (d < 0.0f) {
        return Face{uint3(x, z, y), float4(-normal, -d), true};
    }
    return Face{uint3(x, y, z), float4(normal, d), d > 0.0f};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 farthest_buf0(const device float4* corners, uint first, uint count, float3 d) {
    float3 best = corners[first].xyz;
    float far = dot(best, d);
    for (int j = 1, j_end1 = int(count); j < j_end1; j++) {
        float3 q = corners[first + uint(j)].xyz;
        float s = dot(q, d);
        if (s > far) {
            best = q;
            far = s;
        }
    }
    return best;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* corners [[buffer(0)]], const device uint4* bodies [[buffer(1)]], device Result* results [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint first_a = bodies[i].x;
    uint count_a = bodies[i].y;
    uint first_b = bodies[i].z;
    uint count_b = bodies[i].w;
    uint status = uint(0);
    float4 out_a = float4(0.0f);
    float4 out_b = float4(0.0f);
    uint steps = uint(0);
    uint depth_steps = uint(0);
    if ((((((count_a > 0u) && (count_b > 0u)) && ((first_a + count_a) <= params.info.y)) && ((first_b + count_b) <= params.info.y)) && (count_a <= 4096u)) && (count_b <= 4096u)) {
        float tolerance = params.tolerance.x;
        float3 a0 = farthest_buf0(corners, first_a, count_a, float3(1.0f, 0.0f, 0.0f));
        float3 b0 = farthest_buf0(corners, first_b, count_b, float3(-1.0f, 0.0f, 0.0f));
        Corner s[4];
        for (int i_2 = 0; i_2 < 4; i_2++) { s[i_2] = Corner{a0 - b0, a0, b0, 1.0f}; }
        int n = 1;
        float3 v = a0 - b0;
        bool around = false;
        status = uint(3);
        for (int step_ = 0, step__end3 = int(params.info.z); step_ < step__end3; step_++) {
            steps = uint(step_) + 1u;
            float vv = dot(v, v);
            if (vv <= tolerance * tolerance) {
                status = uint(2);
                break;
            }
            float3 qa = farthest_buf0(corners, first_a, count_a, -v);
            float3 qb = farthest_buf0(corners, first_b, count_b, v);
            float3 q = qa - qb;
            bool again = vv - dot(v, q) <= tolerance * sqrt(vv);
            for (int j = 0, j_end4 = n; j < j_end4; j++) {
                if (((s[j].at.x == q.x) && (s[j].at.y == q.y)) && (s[j].at.z == q.z)) {
                    again = true;
                }
            }
            float best = 3.4e38f;
            float3 point = float3(0.0f);
            int keep = 0;
            float4 parts = float4(0.0f);
            int had = n;
            if (!again) {
                s[n] = Corner{q, qa, qb, 0.0f};
                n += 1;
                if (n == 4) {
                    float3 x = s[0].at;
                    float3 u = s[1].at - x;
                    float3 r = s[2].at - x;
                    float3 w = s[3].at - x;
                    float det = dot(u, cross(r, w));
                    if (det != 0.0f) {
                        float3 o = -x;
                        float bi = dot(o, cross(r, w)) / det;
                        float bj = dot(u, cross(o, w)) / det;
                        float bk = dot(u, cross(r, o)) / det;
                        if ((((bi >= 0.0f) && (bj >= 0.0f)) && (bk >= 0.0f)) && (bi + bj + bk <= 1.0f)) {
                            status = uint(2);
                            around = (((bi > 0.0f) && (bj > 0.0f)) && (bk > 0.0f)) && (bi + bj + bk < 1.0f);
                            break;
                        }
                    }
                }
                for (int a = 0, a_end5 = n; a < a_end5; a++) {
                    float c = dot(s[a].at, s[a].at);
                    if (c < best) {
                        best = c;
                        point = s[a].at;
                        keep = 1 << a;
                        parts = float4(0.0f);
                        parts[a] = 1.0f;
                    }
                }
                for (int a = 0, a_end6 = n; a < a_end6; a++) {
                    for (int b = (a + 1), b_end7 = n; b < b_end7; b++) {
                        float3 e = s[b].at - s[a].at;
                        float ee = dot(e, e);
                        float t = 0.0f;
                        if (ee > 0.0f) {
                            t = clamp((-dot(s[a].at, e)) / ee, 0.0f, 1.0f);
                        }
                        float3 c = s[a].at + e * t;
                        float far = dot(c, c);
                        if (far < best) {
                            best = far;
                            point = c;
                            parts = float4(0.0f);
                            parts[a] = 1.0f - t;
                            parts[b] = t;
                            keep = bit(a, t < 1.0f) | bit(b, t > 0.0f);
                        }
                    }
                }
                for (int a = 0, a_end8 = n; a < a_end8; a++) {
                    for (int b = (a + 1), b_end9 = n; b < b_end9; b++) {
                        for (int c = (b + 1), c_end10 = n; c < c_end10; c++) {
                            Near near = nearest(s[a].at, s[b].at, s[c].at);
                            float far = dot(near.at, near.at);
                            if (far < best) {
                                best = far;
                                point = near.at;
                                parts = float4(0.0f);
                                parts[a] = near.parts.x;
                                parts[b] = near.parts.y;
                                parts[c] = near.parts.z;
                                keep = (bit(a, near.parts.x > 0.0f) | bit(b, near.parts.y > 0.0f)) | bit(c, near.parts.z > 0.0f);
                            }
                        }
                    }
                }
            }
            if (again || (!(best < vv))) {
                float3 wa = float3(0.0f);
                float3 wb = float3(0.0f);
                for (int j = 0, j_end11 = had; j < j_end11; j++) {
                    wa = wa + s[j].a * s[j].part;
                    wb = wb + s[j].b * s[j].part;
                }
                status = uint(1);
                out_a = float4(wa, sqrt(vv));
                out_b = float4(wb, 0.0f);
                break;
            }
            if (keep == 0) {
                keep = 1;
            }
            int m = 0;
            for (int j = 0, j_end12 = n; j < j_end12; j++) {
                if (((keep >> j) & 1) != 0) {
                    s[m] = Corner{s[j].at, s[j].a, s[j].b, parts[j]};
                    m += 1;
                }
            }
            n = m;
            v = point;
        }
        if (status == 2u) {
            status = uint(3);
            float near = params.tolerance.y;
            float3 points[48];
            for (int i_13 = 0; i_13 < 48; i_13++) { points[i_13] = float3(0.0f); }
            Face faces[96];
            for (int i_14 = 0; i_14 < 96; i_14++) { faces[i_14] = no_face(); }
            uint2 edges[48];
            for (int i_15 = 0; i_15 < 48; i_15++) { edges[i_15] = uint2(0u); }
            int point_count = 4;
            int face_count = 4;
            bool ok = around;
            for (int j = 0, j_end16 = 4; j < j_end16; j++) {
                points[j] = s[j].at;
            }
            for (int j = 0, j_end17 = 4; j < j_end17; j++) {
                if (!ok) {
                    break;
                }
                uint4 t = uint4(0u, 1u, 2u, 3u);
                if (j == 1) {
                    t = uint4(0u, 3u, 1u, 2u);
                }
                if (j == 2) {
                    t = uint4(0u, 2u, 3u, 1u);
                }
                if (j == 3) {
                    t = uint4(1u, 3u, 2u, 0u);
                }
                Face f = face(t.x, t.y, t.z, points[t.x], points[t.y], points[t.z]);
                faces[j] = f;
                if ((!f.there) || (dot(f.plane.xyz, points[t.w]) >= f.plane.w)) {
                    ok = false;
                }
            }
            for (int step_ = 0, step__end18 = int(params.info.w); step_ < step__end18; step_++) {
                if (!ok) {
                    break;
                }
                depth_steps = uint(step_) + 1u;
                int nearest_face = -1;
                float d = 3.4e38f;
                for (int j = 0, j_end19 = face_count; j < j_end19; j++) {
                    if (faces[j].there && (faces[j].plane.w < d)) {
                        d = faces[j].plane.w;
                        nearest_face = j;
                    }
                }
                if (nearest_face < 0) {
                    break;
                }
                float3 normal = faces[nearest_face].plane.xyz;
                float3 q = farthest_buf0(corners, first_a, count_a, normal) - farthest_buf0(corners, first_b, count_b, -normal);
                float gap = dot(q, normal) - d;
                if (gap < (-near)) {
                    break;
                }
                if (gap <= near) {
                    status = uint(2);
                    out_a = float4(normal, d);
                    break;
                }
                bool known = false;
                for (int j = 0, j_end20 = point_count; j < j_end20; j++) {
                    float3 e = points[j] - q;
                    if (dot(e, e) <= near * near) {
                        known = true;
                    }
                }
                if (known || (point_count >= 48)) {
                    break;
                }
                int edge_count = 0;
                bool over = false;
                for (int j = 0, j_end21 = face_count; j < j_end21; j++) {
                    if (over) {
                        break;
                    }
                    Face f = faces[j];
                    if ((!f.there) || (dot(f.plane.xyz, q) - f.plane.w <= 0.0f)) {
                        continue;
                    }
                    faces[j] = Face{f.corners, f.plane, false};
                    for (int e = 0, e_end22 = 3; e < e_end22; e++) {
                        uint from = f.corners[e];
                        uint to = f.corners[(e + 1) % 3];
                        int found = -1;
                        for (int h = 0, h_end23 = edge_count; h < h_end23; h++) {
                            if ((edges[h].x == to) && (edges[h].y == from)) {
                                found = h;
                            }
                        }
                        if (found >= 0) {
                            edges[found] = edges[edge_count - 1];
                            edge_count -= 1;
                        } else if (edge_count < 48) {
                            edges[edge_count] = uint2(from, to);
                            edge_count += 1;
                        } else {
                            over = true;
                        }
                    }
                }
                if (over || (edge_count == 0)) {
                    break;
                }
                uint added = uint(point_count);
                points[point_count] = q;
                point_count += 1;
                for (int h = 0, h_end24 = edge_count; h < h_end24; h++) {
                    int place = -1;
                    for (int j = 0, j_end25 = face_count; j < j_end25; j++) {
                        if (!faces[j].there) {
                            place = j;
                            break;
                        }
                    }
                    if (place < 0) {
                        if (face_count >= 96) {
                            ok = false;
                            break;
                        }
                        place = face_count;
                        face_count += 1;
                    }
                    Face f = face(edges[h].x, edges[h].y, added, points[edges[h].x], points[edges[h].y], q);
                    if (!f.there) {
                        ok = false;
                        break;
                    }
                    faces[place] = f;
                }
            }
        }
    }
    results[i].info = uint4(status, steps, depth_steps, uint(0));
    results[i].a = out_a;
    results[i].b = out_b;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Near {
    vec3 at;
    vec3 parts;
};
struct Face {
    uvec3 corners;
    vec4 plane;
    bool there;
};
struct Result {
    uvec4 info;
    vec4 a;
    vec4 b;
};
struct Params {
    uvec4 info;
    vec4 tolerance;
};
struct Corner {
    vec3 at;
    vec3 a;
    vec3 b;
    float part;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_corners[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec4 b_bodies[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { Result b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(int bit(int k, bool on) {
    return (on ? (1 << uint(k)) : 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(Near nearest(vec3 a_3, vec3 b_2, vec3 c_1) {
    vec3 ab = (b_2 - a_3);
    vec3 ac = (c_1 - a_3);
    vec3 ap = -(a_3);
    float d1_ = dot(ab, ap);
    float d2_ = dot(ac, ap);
    if (((d1_ <= 0.0) && (d2_ <= 0.0))) {
        return Near(a_3, vec3(1.0, 0.0, 0.0));
    }
    vec3 bp = -(b_2);
    float d3_ = dot(ab, bp);
    float d4_ = dot(ac, bp);
    if (((d3_ >= 0.0) && (d4_ <= d3_))) {
        return Near(b_2, vec3(0.0, 1.0, 0.0));
    }
    float vc = ((d1_ * d4_) - (d3_ * d2_));
    if ((((vc <= 0.0) && (d1_ >= 0.0)) && (d3_ <= 0.0))) {
        float v_1 = (d1_ / (d1_ - d3_));
        return Near((a_3 + (ab * v_1)), vec3((1.0 - v_1), v_1, 0.0));
    }
    vec3 cp = -(c_1);
    float d5_ = dot(ab, cp);
    float d6_ = dot(ac, cp);
    if (((d6_ >= 0.0) && (d5_ <= d6_))) {
        return Near(c_1, vec3(0.0, 0.0, 1.0));
    }
    float vb = ((d5_ * d2_) - (d1_ * d6_));
    if ((((vb <= 0.0) && (d2_ >= 0.0)) && (d6_ <= 0.0))) {
        float v_2 = (d2_ / (d2_ - d6_));
        return Near((a_3 + (ac * v_2)), vec3((1.0 - v_2), 0.0, v_2));
    }
    float va = ((d3_ * d6_) - (d5_ * d4_));
    if ((((va <= 0.0) && ((d4_ - d3_) >= 0.0)) && ((d5_ - d6_) >= 0.0))) {
        float v_3 = ((d4_ - d3_) / ((d4_ - d3_) + (d5_ - d6_)));
        return Near((b_2 + ((c_1 - b_2) * v_3)), vec3(0.0, (1.0 - v_3), v_3));
    }
    float all_ = (1.0 / ((va + vb) + vc));
    float v_4 = (vb * all_);
    float u = (vc * all_);
    return Near(((a_3 + (ab * v_4)) + (ac * u)), vec3(((1.0 - v_4) - u), v_4, u));
}

)"),
NEMI_COMPUTE_GLSL(R"(Face no_face() {
    return Face(uvec3(0u), vec4(0.0), false);
}

)"),
NEMI_COMPUTE_GLSL(R"(Face face(uint x, uint y, uint z, vec3 a_4, vec3 b_3, vec3 c_2) {
    vec3 n_1 = cross((b_3 - a_4), (c_2 - a_4));
    float l = length(n_1);
    if ((l == 0.0)) {
        Face _e12 = no_face();
        return _e12;
    }
    vec3 normal = (n_1 / vec3(l));
    float d_2 = dot(normal, a_4);
    if ((d_2 < 0.0)) {
        return Face(uvec3(x, z, y), vec4(-(normal), -(d_2)), true);
    }
    return Face(uvec3(x, y, z), vec4(normal, d_2), (d_2 > 0.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 farthest_buf0_(uint first, uint count, vec3 d_1) {
    vec3 best_1 = vec3(0.0);
    float far = 0.0;
    int j_9 = 1;
    vec4 _e5 = b_corners[first];
    best_1 = _e5.xyz;
    vec3 _e8 = best_1;
    far = dot(_e8, d_1);
    int j_end1_ = int(count);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e27 = j_9;
            j_9 = (_e27 + 1);
        }
        loop_init = false;
        int _e14 = j_9;
        if ((_e14 < j_end1_)) {
        } else {
            break;
        }
        {
            int _e17 = j_9;
            vec4 _e21 = b_corners[(first + uint(_e17))];
            vec3 q = _e21.xyz;
            float s_1 = dot(q, d_1);
            float _e24 = far;
            if ((s_1 > _e24)) {
                best_1 = q;
                far = s_1;
            }
        }
    }
    vec3 _e29 = best_1;
    return _e29;
}

)"),
NEMI_COMPUTE_GLSL((R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint status = 0u;
    vec4 out_a = vec4(0.0);
    vec4 out_b = vec4(0.0);
    uint steps = 0u;
    uint depth_steps = 0u;
    Corner s[4] = Corner[4](Corner(vec3(0.0), vec3(0.0), vec3(0.0), 0.0), Corner(vec3(0.0), vec3(0.0), vec3(0.0), 0.0), Corner(vec3(0.0), vec3(0.0), vec3(0.0), 0.0), Corner(vec3(0.0), vec3(0.0), vec3(0.0), 0.0));
    int n = 1;
    vec3 v = vec3(0.0);
    bool around = false;
    int step_ = 0;
    bool again = false;
    int j = 0;
    bool local = false;
    bool local_1 = false;
    float best = 0.0;
    vec3 point = vec3(0.0);
    int keep = 0;
    vec4 parts = vec4(0.0);
    int a = 0;
    int a_1 = 0;
    int b = 0;
    float t = 0.0;
    int a_2 = 0;
    int b_1 = 0;
    int c = 0;
    vec3 wa = vec3(0.0);
    vec3 wb = vec3(0.0);
    int j_1 = 0;
    int m = 0;
    int j_2 = 0;
    vec3 points[48] = vec3[48](vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0));
    Face faces[96] = Face[96](Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false), Face(uvec3(0u), vec4(0.0), false));
    int i_14_ = 0;
    uvec2 edges[48] = uvec2[48](uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u));
    int point_count = 4;
    int face_count = 4;
    bool ok = false;
    int j_3 = 0;
    int j_4 = 0;
    uvec4 t_1 = uvec4(0u);
    bool local_2 = false;
    int step_1 = 0;
    int nearest_face = 0;
    float d = 0.0;
    int j_5 = 0;
    bool local_3 = false;
    bool known = false;
    int j_6 = 0;
    int edge_count = 0;
    bool over = false;
    int j_7 = 0;
    int e = 0;
    int found = 0;
    int h = 0;
    bool local_4 = false;
    int h_1 = 0;
    int place = 0;
    int j_8 = 0;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.x)) {
        return;
    }
    uint first_a = b_bodies[i].x;
    uint count_a = b_bodies[i].y;
    uint first_b = b_bodies[i].z;
    uint count_b = b_bodies[i].w;
    if (((((((count_a > 0u) && (count_b > 0u)) && ((first_a + count_a) <= params.info.y)) && ((first_b + count_b) <= params.info.y)) && (count_a <= 4096u)) && (count_b <= 4096u))) {
        float tolerance = params.tolerance.x;
        vec3 _e62 = farthest_buf0_(first_a, count_a, vec3(1.0, 0.0, 0.0));
        vec3 _e67 = farthest_buf0_(first_b, count_b, vec3(-1.0, 0.0, 0.0));
        s = Corner[4](Corner((_e62 - _e67), _e62, _e67, 1.0), Corner((_e62 - _e67), _e62, _e67, 1.0), Corner((_e62 - _e67), _e62, _e67, 1.0), Corner((_e62 - _e67), _e62, _e67, 1.0));
        v = (_e62 - _e67);
        status = 3u;
        int step_end3_ = int(params.info.z);
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e515 = step_;
                step_ = (_e515 + 1);
            }
            loop_init_1 = false;
            int _e94 = step_;
            if ((_e94 < step_end3_)) {
            } else {
                break;
            }
            {
                int _e96 = step_;
                steps = (uint(_e96) + 1u);
                vec3 _e100 = v;
                vec3 _e101 = v;
                float vv = dot(_e100, _e101);
                if ((vv <= (tolerance * tolerance))) {
                    status = 2u;
                    break;
                }
                vec3 _e106 = v;
                vec3 _e108 = farthest_buf0_(first_a, count_a, -(_e106));
                vec3 _e109 = v;
                vec3 _e110 = farthest_buf0_(first_b, count_b, _e109);
                vec3 q_1 = (_e108 - _e110);
                vec3 _e112 = v;
                again = ((vv - dot(_e112, q_1)) <= (tolerance * sqrt(vv)));
                int j_end4_ = n;
                j = 0;
                bool loop_init_2 = true;
                while(true) {
                    if (!loop_init_2) {
                        int _e155 = j;
                        j = (_e155 + 1);
                    }
                    loop_init_2 = false;
                    int _e122 = j;
                    if ((_e122 < j_end4_)) {
                    } else {
                        break;
                    }
                    {
                        int _e124 = j;
                        float _e128 = s[_e124].at.x;
                        if ((_e128 == q_1.x)) {
                            int _e133 = j;
                            float _e137 = s[_e133].at.y;
                            local = (_e137 == q_1.y);
                        } else {
                            local = false;
                        }
                        bool _e141 = local;
                        if (_e141) {
                            int _e144 = j;
                            float _e148 = s[_e144].at.z;
                            local_1 = (_e148 == q_1.z);
                        } else {
                            local_1 = false;
                        }
                        bool _e152 = local_1;
                        if (_e152) {
                            again = true;
                        }
                    }
                }
                best = 3.4e38;
                point = vec3(0.0);
                keep = 0;
                parts = vec4(0.0);
                int j_end11_ = n;
                bool _e168 = again;
                if (!(_e168)) {
                    int _e170 = n;
                    s[_e170] = Corner(q_1, _e108, _e110, 0.0);
                    int _e174 = n;
                    n = (_e174 + 1);
                    int _e177 = n;
                    if ((_e177 == 4)) {
                        vec3 x_1 = s[0].at;
                        vec3 _e185 = s[1].at;
                        vec3 u_1 = (_e185 - x_1);
                        vec3 _e189 = s[2].at;
                        vec3 r = (_e189 - x_1);
                        vec3 _e193 = s[3].at;
                        vec3 w = (_e193 - x_1);
                        float det = dot(u_1, cross(r, w));
                        if ((det != 0.0)) {
                            vec3 o = -(x_1);
                            float bi = (dot(o, cross(r, w)) / det);
                            float bj = (dot(u_1, cross(o, w)) / det);
                            float bk = (dot(u_1, cross(r, o)) / det);
                            if (((((bi >= 0.0) && (bj >= 0.0)) && (bk >= 0.0)) && (((bi + bj) + bk) <= 1.0))) {
                                status = 2u;
                                around = ((((bi > 0.0) && (bj > 0.0)) && (bk > 0.0)) && (((bi + bj) + bk) < 1.0));
                                break;
                            }
                        }
                    }
                    int a_end5_ = n;
                    a = 0;
                    bool loop_init_3 = true;
                    while(true) {
                        if (!loop_init_3) {
                            int _e266 = a;
                            a = (_e266 + 1);
                        }
                        loop_init_3 = false;
                        int _e239 = a;
                        if ((_e239 < a_end5_)) {
                        } else {
                            break;
                        }
                        {
                            int _e241 = a;
                            vec3 _e244 = s[_e241].at;
                            int _e245 = a;
                            vec3 _e248 = s[_e245].at;
                            float c_3 = dot(_e244, _e248);
                            float _e250 = best;
                            if ((c_3 < _e250)) {
                                best = c_3;
                                int _e252 = a;
                                vec3 _e255 = s[_e252].at;
                                point = _e255;
                                int _e256 = a;
                                keep = (1 << uint(_e256));
)"
R"(                                parts = vec4(0.0);
                                int _e262 = a;
                                parts[_e262] = 1.0;
                            }
                        }
                    }
                    int a_end6_ = n;
                    a_1 = 0;
                    bool loop_init_4 = true;
                    while(true) {
                        if (!loop_init_4) {
                            int _e339 = a_1;
                            a_1 = (_e339 + 1);
                        }
                        loop_init_4 = false;
                        int _e271 = a_1;
                        if ((_e271 < a_end6_)) {
                        } else {
                            break;
                        }
                        {
                            int b_end7_ = n;
                            int _e274 = a_1;
                            b = (_e274 + 1);
                            bool loop_init_5 = true;
                            while(true) {
                                if (!loop_init_5) {
                                    int _e336 = b;
                                    b = (_e336 + 1);
                                }
                                loop_init_5 = false;
                                int _e278 = b;
                                if ((_e278 < b_end7_)) {
                                } else {
                                    break;
                                }
                                {
                                    int _e280 = b;
                                    vec3 _e283 = s[_e280].at;
                                    int _e284 = a_1;
                                    vec3 _e287 = s[_e284].at;
                                    vec3 e_1 = (_e283 - _e287);
                                    float ee = dot(e_1, e_1);
                                    t = 0.0;
                                    if ((ee > 0.0)) {
                                        int _e294 = a_1;
                                        vec3 _e297 = s[_e294].at;
                                        t = clamp((-(dot(_e297, e_1)) / ee), 0.0, 1.0);
                                    }
                                    int _e304 = a_1;
                                    vec3 _e307 = s[_e304].at;
                                    float _e308 = t;
                                    vec3 c_4 = (_e307 + (e_1 * _e308));
                                    float far_1 = dot(c_4, c_4);
                                    float _e312 = best;
                                    if ((far_1 < _e312)) {
                                        best = far_1;
                                        point = c_4;
                                        parts = vec4(0.0);
                                        int _e316 = a_1;
                                        float _e318 = t;
                                        parts[_e316] = (1.0 - _e318);
                                        int _e321 = b;
                                        float _e323 = t;
                                        parts[_e321] = _e323;
                                        int _e324 = a_1;
                                        float _e325 = t;
                                        int _e328 = bit(_e324, (_e325 < 1.0));
                                        int _e329 = b;
                                        float _e330 = t;
                                        int _e333 = bit(_e329, (_e330 > 0.0));
                                        keep = (_e328 | _e333);
                                    }
                                }
                            }
                        }
                    }
                    int a_end8_ = n;
                    a_2 = 0;
                    bool loop_init_6 = true;
                    while(true) {
                        if (!loop_init_6) {
                            int _e420 = a_2;
                            a_2 = (_e420 + 1);
                        }
                        loop_init_6 = false;
                        int _e344 = a_2;
                        if ((_e344 < a_end8_)) {
                        } else {
                            break;
                        }
                        {
                            int b_end9_ = n;
                            int _e347 = a_2;
                            b_1 = (_e347 + 1);
                            bool loop_init_7 = true;
                            while(true) {
                                if (!loop_init_7) {
                                    int _e417 = b_1;
                                    b_1 = (_e417 + 1);
                                }
                                loop_init_7 = false;
                                int _e351 = b_1;
                                if ((_e351 < b_end9_)) {
                                } else {
                                    break;
                                }
                                {
                                    int c_end10_ = n;
                                    int _e354 = b_1;
                                    c = (_e354 + 1);
                                    bool loop_init_8 = true;
                                    while(true) {
                                        if (!loop_init_8) {
                                            int _e414 = c;
                                            c = (_e414 + 1);
                                        }
                                        loop_init_8 = false;
                                        int _e358 = c;
                                        if ((_e358 < c_end10_)) {
                                        } else {
                                            break;
                                        }
                                        {
                                            int _e360 = a_2;
                                            vec3 _e363 = s[_e360].at;
                                            int _e364 = b_1;
                                            vec3 _e367 = s[_e364].at;
                                            int _e368 = c;
                                            vec3 _e371 = s[_e368].at;
                                            Near _e372 = nearest(_e363, _e367, _e371);
                                            float far_2 = dot(_e372.at, _e372.at);
                                            float _e376 = best;
                                            if ((far_2 < _e376)) {
                                                best = far_2;
                                                point = _e372.at;
                                                parts = vec4(0.0);
                                                int _e381 = a_2;
                                                parts[_e381] = _e372.parts.x;
                                                int _e385 = b_1;
                                                parts[_e385] = _e372.parts.y;
                                                int _e389 = c;
                                                parts[_e389] = _e372.parts.z;
                                                int _e393 = a_2;
                                                int _e398 = bit(_e393, (_e372.parts.x > 0.0));
                                                int _e399 = b_1;
                                                int _e404 = bit(_e399, (_e372.parts.y > 0.0));
                                                int _e406 = c;
                                                int _e411 = bit(_e406, (_e372.parts.z > 0.0));
                                                keep = ((_e398 | _e404) | _e411);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                bool _e422 = again;
                float _e423 = best;
                if ((_e422 || !((_e423 < vv)))) {
                    wa = vec3(0.0);
                    wb = vec3(0.0);
                    j_1 = 0;
                    bool loop_init_9 = true;
                    while(true) {
                        if (!loop_init_9) {
                            int _e460 = j_1;
                            j_1 = (_e460 + 1);
                        }
                        loop_init_9 = false;
                        int _e435 = j_1;
                        if ((_e435 < j_end11_)) {
                        } else {
                            break;
                        }
                        {
                            vec3 _e437 = wa;
                            int _e438 = j_1;
                            vec3 _e441 = s[_e438].a;
                            int _e442 = j_1;
                            float _e445 = s[_e442].part;
                            wa = (_e437 + (_e441 * _e445));
                            vec3 _e448 = wb;
                            int _e449 = j_1;
                            vec3 _e452 = s[_e449].b;
                            int _e453 = j_1;
                            float _e456 = s[_e453].part;
                            wb = (_e448 + (_e452 * _e456));
                        }
                    }
                    status = 1u;
                    vec3 _e463 = wa;
                    out_a = vec4(_e463, sqrt(vv));
                    vec3 _e466 = wb;
                    out_b = vec4(_e466, 0.0);
                    break;
                }
                int _e469 = keep;
                if ((_e469 == 0)) {
                    keep = 1;
                }
                m = 0;
                int j_end12_ = n;
                j_2 = 0;
                bool loop_init_10 = true;
                while(true) {
                    if (!loop_init_10) {
                        int _e510 = j_2;
                        j_2 = (_e510 + 1);
                    }
                    loop_init_10 = false;
                    int _e478 = j_2;
                    if ((_e478 < j_end12_)) {
                    } else {
                        break;
                    }
                    {
                        int _e480 = keep;
                        int _e481 = j_2;
                        if ((((_e480 >> uint(_e481)) & 1) != 0)) {
                            int _e488 = m;
                            int _e490 = j_2;
                            vec3 _e493 = s[_e490].at;
                            int _e494 = j_2;
                            vec3 _e497 = s[_e494].a;
                            int _e498 = j_2;
                            vec3 _e501 = s[_e498].b;
                            int _e502 = j_2;
                            float _e504 = parts[_e502];
                            s[_e488] = Corner(_e493, _e497, _e501, _e504);
                            int _e506 = m;
                            m = (_e506 + 1);
                        }
                    }
                }
                int _e512 = m;
                n = _e512;
                vec3 _e513 = point;
                v = _e513;
            }
        }
        uint _e517 = status;
        if ((_e517 == 2u)) {
            status = 3u;
            float near = params.tolerance.y;
            bool loop_init_11 = true;
            while(true) {
                if (!loop_init_11) {
                    int _e631 = i_14_;
                    i_14_ = (_e631 + 1);
                }
                loop_init_11 = false;
                int _e624 = i_14_;
                if ((_e624 < 96)) {
                } else {
                    break;
                }
                {
                    int _e627 = i_14_;
                    Face _e629 = no_face();
                    faces[_e627] = _e629;
                }
            }
)"
R"(            bool _e735 = around;
            ok = _e735;
            bool loop_init_12 = true;
            while(true) {
                if (!loop_init_12) {
                    int _e749 = j_3;
                    j_3 = (_e749 + 1);
                }
                loop_init_12 = false;
                int _e740 = j_3;
                if ((_e740 < 4)) {
                } else {
                    break;
                }
                {
                    int _e742 = j_3;
                    int _e744 = j_3;
                    vec3 _e747 = s[_e744].at;
                    points[_e742] = _e747;
                }
            }
            bool loop_init_13 = true;
            while(true) {
                if (!loop_init_13) {
                    int _e828 = j_4;
                    j_4 = (_e828 + 1);
                }
                loop_init_13 = false;
                int _e754 = j_4;
                if ((_e754 < 4)) {
                } else {
                    break;
                }
                {
                    bool _e756 = ok;
                    if (!(_e756)) {
                        break;
                    }
                    t_1 = uvec4(0u, 1u, 2u, 3u);
                    int _e764 = j_4;
                    if ((_e764 == 1)) {
                        t_1 = uvec4(0u, 3u, 1u, 2u);
                    }
                    int _e772 = j_4;
                    if ((_e772 == 2)) {
                        t_1 = uvec4(0u, 2u, 3u, 1u);
                    }
                    int _e780 = j_4;
                    if ((_e780 == 3)) {
                        t_1 = uvec4(1u, 3u, 2u, 0u);
                    }
                    uint _e789 = t_1.x;
                    uint _e791 = t_1.y;
                    uint _e793 = t_1.z;
                    uint _e795 = t_1.x;
                    vec3 _e797 = points[_e795];
                    uint _e799 = t_1.y;
                    vec3 _e801 = points[_e799];
                    uint _e803 = t_1.z;
                    vec3 _e805 = points[_e803];
                    Face _e806 = face(_e789, _e791, _e793, _e797, _e801, _e805);
                    int _e807 = j_4;
                    faces[_e807] = _e806;
                    if (!(!(_e806.there))) {
                        uint _e817 = t_1.w;
                        vec3 _e819 = points[_e817];
                        local_2 = (dot(_e806.plane.xyz, _e819) >= _e806.plane.w);
                    } else {
                        local_2 = true;
                    }
                    bool _e825 = local_2;
                    if (_e825) {
                        ok = false;
                    }
                }
            }
            int step_end18_ = int(params.info.w);
            bool loop_init_14 = true;
            while(true) {
                if (!loop_init_14) {
                    int _e1093 = step_1;
                    step_1 = (_e1093 + 1);
                }
                loop_init_14 = false;
                int _e835 = step_1;
                if ((_e835 < step_end18_)) {
                } else {
                    break;
                }
                {
                    bool _e837 = ok;
                    if (!(_e837)) {
                        break;
                    }
                    int _e839 = step_1;
                    depth_steps = (uint(_e839) + 1u);
                    nearest_face = -1;
                    d = 3.4e38;
                    int j_end19_ = face_count;
                    j_5 = 0;
                    bool loop_init_15 = true;
                    while(true) {
                        if (!loop_init_15) {
                            int _e874 = j_5;
                            j_5 = (_e874 + 1);
                        }
                        loop_init_15 = false;
                        int _e850 = j_5;
                        if ((_e850 < j_end19_)) {
                        } else {
                            break;
                        }
                        {
                            int _e852 = j_5;
                            bool _e855 = faces[_e852].there;
                            if (_e855) {
                                int _e858 = j_5;
                                float _e862 = faces[_e858].plane.w;
                                float _e863 = d;
                                local_3 = (_e862 < _e863);
                            } else {
                                local_3 = false;
                            }
                            bool _e866 = local_3;
                            if (_e866) {
                                int _e867 = j_5;
                                float _e871 = faces[_e867].plane.w;
                                d = _e871;
                                int _e872 = j_5;
                                nearest_face = _e872;
                            }
                        }
                    }
                    int _e876 = nearest_face;
                    if ((_e876 < 0)) {
                        break;
                    }
                    int _e879 = nearest_face;
                    vec4 _e882 = faces[_e879].plane;
                    vec3 normal_1 = _e882.xyz;
                    vec3 _e884 = farthest_buf0_(first_a, count_a, normal_1);
                    vec3 _e886 = farthest_buf0_(first_b, count_b, -(normal_1));
                    vec3 q_2 = (_e884 - _e886);
                    float _e889 = d;
                    float gap = (dot(q_2, normal_1) - _e889);
                    if ((gap < -(near))) {
                        break;
                    }
                    if ((gap <= near)) {
                        status = 2u;
                        float _e895 = d;
                        out_a = vec4(normal_1, _e895);
                        break;
                    }
                    known = false;
                    int j_end20_ = point_count;
                    j_6 = 0;
                    bool loop_init_16 = true;
                    while(true) {
                        if (!loop_init_16) {
                            int _e913 = j_6;
                            j_6 = (_e913 + 1);
                        }
                        loop_init_16 = false;
                        int _e902 = j_6;
                        if ((_e902 < j_end20_)) {
                        } else {
                            break;
                        }
                        {
                            int _e904 = j_6;
                            vec3 _e906 = points[_e904];
                            vec3 e_2 = (_e906 - q_2);
                            if ((dot(e_2, e_2) <= (near * near))) {
                                known = true;
                            }
                        }
                    }
                    bool _e915 = known;
                    int _e916 = point_count;
                    if ((_e915 || (_e916 >= 48))) {
                        break;
                    }
                    edge_count = 0;
                    over = false;
                    int j_end21_ = face_count;
                    j_7 = 0;
                    bool loop_init_17 = true;
                    while(true) {
                        if (!loop_init_17) {
                            int _e1017 = j_7;
                            j_7 = (_e1017 + 1);
                        }
                        loop_init_17 = false;
                        int _e927 = j_7;
                        if ((_e927 < j_end21_)) {
                        } else {
                            break;
                        }
                        {
                            bool _e929 = over;
                            if (_e929) {
                                break;
                            }
                            int _e930 = j_7;
                            Face f = faces[_e930];
                            if ((!(f.there) || ((dot(f.plane.xyz, q_2) - f.plane.w) <= 0.0))) {
                                continue;
                            }
                            int _e944 = j_7;
                            faces[_e944] = Face(f.corners, f.plane, false);
                            e = 0;
                            bool loop_init_18 = true;
                            while(true) {
                                if (!loop_init_18) {
                                    int _e1014 = e;
                                    e = (_e1014 + 1);
                                }
                                loop_init_18 = false;
                                int _e953 = e;
                                if ((_e953 < 3)) {
                                } else {
                                    break;
                                }
                                {
                                    int _e956 = e;
                                    uint from = f.corners[_e956];
                                    int _e959 = e;
                                    int _e961 = (_e959 + 1);
                                    uint to = f.corners[(_e961 - 3 * (_e961 / 3))];
                                    found = -1;
                                    int h_end23_ = edge_count;
                                    h = 0;
                                    bool loop_init_19 = true;
                                    while(true) {
                                        if (!loop_init_19) {
                                            int _e988 = h;
                                            h = (_e988 + 1);
                                        }
                                        loop_init_19 = false;
                                        int _e970 = h;
                                        if ((_e970 < h_end23_)) {
                                        } else {
                                            break;
                                        }
                                        {
                                            int _e972 = h;
                                            uint _e975 = edges[_e972].x;
                                            if ((_e975 == to)) {
                                                int _e979 = h;
                                                uint _e982 = edges[_e979].y;
                                                local_4 = (_e982 == from);
                                            } else {
                                                local_4 = false;
                                            }
                                            bool _e985 = local_4;
                                            if (_e985) {
                                                int _e986 = h;
                                                found = _e986;
                                            }
                                        }
                                    }
                                    int _e990 = found;
                                    if ((_e990 >= 0)) {
                                        int _e993 = found;
                                        int _e995 = edge_count;
                                        uvec2 _e999 = edges[(_e995 - 1)];
                                        edges[_e993] = _e999;
                                        int _e1000 = edge_count;
                                        edge_count = (_e1000 - 1);
                                    } else {
                                        int _e1003 = edge_count;
                                        if ((_e1003 < 48)) {
                                            int _e1006 = edge_count;
                                            edges[_e1006] = uvec2(from, to);
                                            int _e1009 = edge_count;
                                            edge_count = (_e1009 + 1);
                                        } else {
                                            over = true;
)"
R"(                                        }
                                    }
                                }
                            }
                        }
                    }
                    bool _e1019 = over;
                    int _e1020 = edge_count;
                    if ((_e1019 || (_e1020 == 0))) {
                        break;
                    }
                    int _e1024 = point_count;
                    uint added = uint(_e1024);
                    int _e1026 = point_count;
                    points[_e1026] = q_2;
                    int _e1028 = point_count;
                    point_count = (_e1028 + 1);
                    int h_end24_ = edge_count;
                    h_1 = 0;
                    bool loop_init_20 = true;
                    while(true) {
                        if (!loop_init_20) {
                            int _e1090 = h_1;
                            h_1 = (_e1090 + 1);
                        }
                        loop_init_20 = false;
                        int _e1034 = h_1;
                        if ((_e1034 < h_end24_)) {
                        } else {
                            break;
                        }
                        {
                            place = -1;
                            int j_end25_ = face_count;
                            j_8 = 0;
                            bool loop_init_21 = true;
                            while(true) {
                                if (!loop_init_21) {
                                    int _e1050 = j_8;
                                    j_8 = (_e1050 + 1);
                                }
                                loop_init_21 = false;
                                int _e1041 = j_8;
                                if ((_e1041 < j_end25_)) {
                                } else {
                                    break;
                                }
                                {
                                    int _e1043 = j_8;
                                    bool _e1046 = faces[_e1043].there;
                                    if (!(_e1046)) {
                                        int _e1048 = j_8;
                                        place = _e1048;
                                        break;
                                    }
                                }
                            }
                            int _e1052 = place;
                            if ((_e1052 < 0)) {
                                int _e1055 = face_count;
                                if ((_e1055 >= 96)) {
                                    ok = false;
                                    break;
                                }
                                int _e1059 = face_count;
                                place = _e1059;
                                int _e1060 = face_count;
                                face_count = (_e1060 + 1);
                            }
                            int _e1063 = h_1;
                            uint _e1066 = edges[_e1063].x;
                            int _e1067 = h_1;
                            uint _e1070 = edges[_e1067].y;
                            int _e1071 = h_1;
                            uint _e1074 = edges[_e1071].x;
                            vec3 _e1076 = points[_e1074];
                            int _e1077 = h_1;
                            uint _e1080 = edges[_e1077].y;
                            vec3 _e1082 = points[_e1080];
                            Face _e1083 = face(_e1066, _e1070, added, _e1076, _e1082, q_2);
                            if (!(_e1083.there)) {
                                ok = false;
                                break;
                            }
                            int _e1087 = place;
                            faces[_e1087] = _e1083;
                        }
                    }
                }
            }
        }
    }
    uint _e1098 = status;
    uint _e1099 = steps;
    uint _e1100 = depth_steps;
    b_results[i].info = uvec4(_e1098, _e1099, _e1100, 0u);
    vec4 _e1106 = out_a;
    b_results[i].a = _e1106;
    vec4 _e1110 = out_b;
    b_results[i].b = _e1110;
    return;
}

)"))};

inline Kernel pairs() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}), 3};
}

} // namespace nemi::compute::convex_pairs
