// Made by tools/fledge/shaders.py from light_baker.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::light_baker {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S5_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct S3_Meet {
    float t;
    float u;
    float v;
};

)"),
NEMI_MSL_SOURCE(R"(struct Triangle {
    float4 corner;
    float4 edge1;
    float4 edge2;
    float4 normal0;
    float4 normal1;
    float4 normal2;
    float4 face;
    float4 uv01;
    float4 uv2;
    uint4 colors;
};

)"),
NEMI_MSL_SOURCE(R"(struct Material {
    float4 albedo;
    float4 emissive;
    uint4 texture_;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Node {
    float4 low;
    float4 high;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(struct Hit {
    float t;
    float u;
    float v;
    uint item;
    bool ok;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 counts;
    float4 sun;
    float4 sun_color;
    float4 sky_top;
    float4 sky_ground;
    float4 other;
};

)"),
NEMI_MSL_SOURCE(R"(struct Lamp {
    float4 place;
    float4 color;
    float4 way;
    float4 extra;
};

)"),
NEMI_MSL_SOURCE(R"(struct Light {
    float3 sum;
    float3 moment;
};

)"),
NEMI_MSL_SOURCE(R"(struct Path {
    float3 light;
    float t;
    bool back;
    S5_Wide random;
};

)"),
NEMI_MSL_SOURCE(R"(struct Texel {
    float4 place;
    float4 normal;
    float4 face;
    uint4 key;
};

)"),
NEMI_MSL_SOURCE(R"(struct Out {
    float4 indirect;
    float4 direct;
    float4 moment;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide op_add(S5_Wide a, S5_Wide b) {
    uint low = a.low + b.low;
    return S5_Wide{low, (a.high + b.high) + select(uint(0), uint(1), low < a.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide product_u32(uint a, uint b) {
    uint a0 = a & 65535u;
    uint a1 = a >> 16;
    uint b0 = b & 65535u;
    uint b1 = b >> 16;
    uint p00 = a0 * b0;
    uint p01 = a0 * b1;
    uint p10 = a1 * b0;
    uint middle = ((p00 >> 16) + (p01 & 65535u)) + (p10 & 65535u);
    return S5_Wide{(p00 & 65535u) | (middle << 16), (((a1 * b1) + (p01 >> 16)) + (p10 >> 16)) + (middle >> 16)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide op_mul(S5_Wide a, S5_Wide b) {
    S5_Wide p = product_u32(a.low, b.low);
    return S5_Wide{p.low, (p.high + product_u32(a.low, b.high).low) + product_u32(a.high, b.low).low};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide after(S5_Wide state) {
    return op_add(op_mul(state, S5_Wide{uint(1284865837), uint(1481765933)}), S5_Wide{uint(4150755663u), uint(335903614)});
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide started(S5_Wide key) {
    return after(after(after(key)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide whole(uint low) {
    return S5_Wide{low, uint(0)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide bits_down(S5_Wide a, uint k) {
    if (k >= 32u) {
        return whole(a.high >> (k - 32u));
    }
    return S5_Wide{(a.low >> k) | (a.high << (32u - k)), a.high >> k};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide differing(S5_Wide a, S5_Wide b) {
    return S5_Wide{a.low ^ b.low, a.high ^ b.high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint bits(S5_Wide state) {
    uint x = bits_down(differing(bits_down(state, uint(18)), state), uint(27)).low;
    uint turn = state.high >> 27;
    return (x >> turn) | (x << ((32u - turn) & 31u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float part(S5_Wide state) {
    return float(bits(state) >> 8) * (1.0f / 16777216.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 direction(float3 a) {
    float l = length(a);
    if (l > 1e-8f) {
        return a * (1.0f / l);
    }
    return float3(0.0f, 1.0f, 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 around(float3 n, float r, float z, float part_var) {
    float s = select(-1.0f, 1.0f, n.z >= 0.0f);
    float a = (-1.0f) / (s + n.z);
    float b = n.x * n.y * a;
    float angle = 6.2831855f * part_var;
    return direction(float3(1.0f + s * n.x * n.x * a, s * b, (-s) * n.x) * (r * cos(angle)) + float3(b, s + n.y * n.y * a, -n.y) * (r * sin(angle)) + n * z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 half_sphere(float3 n, float u1, float u2) {
    return around(n, sqrt(u1), sqrt(max(0.0f, 1.0f - u1)), u2);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float _not_zero(float a) {
    return select(1e-12f, a, abs(a) > 1e-12f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 inverse(float3 way) {
    return float3(1.0f / _not_zero(way.x), 1.0f / _not_zero(way.y), 1.0f / _not_zero(way.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool crossed(float3 low, float3 high, float3 from, float3 inverse_way, float far) {
    float3 a = (low - from) * inverse_way;
    float3 b = (high - from) * inverse_way;
    float3 near = min(a, b);
    float3 end = max(a, b) * 1.0000004f;
    return max(max(max(0.0f, near.x), near.y), near.z) <= min(min(min(far, end.x), end.y), end.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint none() {
    return uint(4294967295u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Meet triangle_none() {
    return S3_Meet{-1.0f, 0.0f, 0.0f};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Meet meet(float3 from, float3 way, float3 corner, float3 edge1, float3 edge2) {
    float3 p = cross(way, edge2);
    float det = dot(edge1, p);
    if (abs(det) < 1e-12f) {
        return triangle_none();
    }
    float scale = 1.0f / det;
    float3 s = from - corner;
    float u = dot(s, p) * scale;
    if ((u < 0.0f) || (u > 1.0f)) {
        return triangle_none();
    }
    float3 q = cross(s, edge1);
    float v = dot(way, q) * scale;
    if ((v < 0.0f) || (u + v > 1.0f)) {
        return triangle_none();
    }
    return S3_Meet{dot(edge2, q) * scale, u, v};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 sky(Params params, float3 way) {
    return max(params.sky_ground.xyz + (params.sky_top.xyz - params.sky_ground.xyz) * (0.5f + 0.75f * way.y), float3(0.0f)) * params.sky_top.w;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 color(uint c) {
    return float3(float(c & 255u), float((c >> 8) & 255u), float((c >> 16) & 255u)) * (1.0f / 255.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float linear(uint c) {
    float s = float(c & 255u) / 255.0f;
    return s * (s * (s * 0.30530602f + 0.6821711f) + 0.012522878f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 to_sun(Params params, float u1, float u2) {
    float c = 1.0f - u1 * (1.0f - params.sun.w);
    return around(params.sun.xyz, sqrt(max(0.0f, 1.0f - c * c)), c, u2);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float brightness(float3 c) {
    return 0.2126f * c.x + 0.7152f * c.y + 0.0722f * c.z;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 uv_at_buf0(const device Triangle* triangles, uint i, float u, float v) {
    float4 a = triangles[i].uv01;
    return a.xy * (1.0f - u - v) + a.zw * u + triangles[i].uv2.xy * v;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint texel_buf1(const device uint* texels, uint4 texture_, float2 uv) {
    int w = int(texture_.y);
    int h = int(texture_.z);
    int x = min(w - 1, int((uv.x - floor(uv.x)) * float(w)));
    int y = min(h - 1, int((uv.y - floor(uv.y)) * float(h)));
    return texels[texture_.x + uint(y * w + x)];
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_hole_buf2(const device Triangle* triangles, const device Material* materials, const device uint* texels, uint i, float u, float v) {
    uint m = triangles[i].colors.w;
    uint4 texture_ = materials[m].texture_;
    if ((texture_.w & 8u) == 0u) {
        return false;
    }
    return float(texel_buf1(texels, texture_, uv_at_buf0(triangles, i, u, v)) >> 24) / 255.0f < materials[m].albedo.w;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Hit trace_buf3(const device S1_Node* nodes, const device Triangle* triangles, const device Material* materials, const device uint* texels, uint count, float3 from, float3 way, float far, bool any_) {
    Hit hit = Hit{far, 0.0f, 0.0f, uint(0), false};
    if (count == 0u) {
        return hit;
    }
    float3 inverse_var = inverse(way);
    uint stack[64];
    for (int i_1 = 0; i_1 < 64; i_1++) { stack[i_1] = uint(0); }
    int depth = 1;
    while (depth > 0) {
        depth -= 1;
        uint node = stack[depth];
        if (!crossed(nodes[node].low.xyz, nodes[node].high.xyz, from, inverse_var, hit.t)) {
            continue;
        }
        uint4 info = nodes[node].info;
        if (info.z != none()) {
            if (depth <= 62) {
                stack[depth] = info.w;
                stack[depth + 1] = info.z;
                depth += 2;
            }
            continue;
        }
        for (int k = 0, k_end2 = int(info.y); k < k_end2; k++) {
            uint i = info.x + uint(k);
            S3_Meet m = meet(from, way, triangles[i].corner.xyz, triangles[i].edge1.xyz, triangles[i].edge2.xyz);
            if ((m.t <= 0.0f) || (m.t >= hit.t)) {
                continue;
            }
            if (is_hole_buf2(triangles, materials, texels, i, m.u, m.v)) {
                continue;
            }
            hit = Hit{m.t, m.u, m.v, i, true};
            if (any_) {
                return hit;
            }
        }
    }
    return hit;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Light lamps_at_buf4(const device S1_Node* nodes, const device Triangle* triangles, const device Material* materials, const device Lamp* lamps, const device uint* texels, Params params, float3 at, float3 n, bool baked) {
    float3 sum = float3(0.0f);
    float3 moment = float3(0.0f);
    for (int i = 0, i_end3 = int(params.info.z); i < i_end3; i++) {
        float4 lamp_color = lamps[i].color;
        if (baked && (lamp_color.w == 0.0f)) {
            continue;
        }
        float4 place = lamps[i].place;
        float3 to = place.xyz - at;
        float d2 = dot(to, to);
        if ((d2 >= place.w * place.w) || (d2 < 1e-8f)) {
            continue;
        }
        float a = 1.0f - d2 / (place.w * place.w);
        a = a * a;
        float far = sqrt(d2);
        float3 way = to * (1.0f / far);
        float4 axis = lamps[i].way;
        if (axis.w > (-1.5f)) {
            float c = dot(-way, direction(axis.xyz));
            float s = clamp((c - axis.w) / max(lamps[i].extra.x - axis.w, 0.0001f), 0.0f, 1.0f);
            float soft = s * s * (3.0f - 2.0f * s);
            a = a * (soft * soft);
        }
        float facing = dot(n, way);
        if ((facing <= 0.0f) || (a <= 0.0f)) {
            continue;
        }
        float small = params.sun_color.w;
        if (trace_buf3(nodes, triangles, materials, texels, params.counts.w, at + n * small, way, far - small * 2.0f, true).ok) {
            continue;
        }
        float3 light = lamp_color.xyz * (a * facing);
        sum = sum + light;
        moment = moment + way * brightness(light);
    }
    return Light{sum, moment};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 albedo_at_buf5(const device Triangle* triangles, const device Material* materials, const device uint* texels, Hit hit) {
    uint4 colors = triangles[hit.item].colors;
    uint4 texture_ = materials[colors.w].texture_;
    float3 a = materials[colors.w].albedo.xyz;
    if (((texture_.w & 1u) != 0u) && ((((colors.x & colors.y) & colors.z) & 16777215u) != 16777215u)) {
        a = a * (color(colors.x) * (1.0f - hit.u - hit.v) + color(colors.y) * hit.u + color(colors.z) * hit.v);
    }
    if ((texture_.w & 4u) != 0u) {
        uint c = texel_buf1(texels, texture_, uv_at_buf0(triangles, hit.item, hit.u, hit.v));
        a = a * float3(linear(c), linear(c >> 8), linear(c >> 16));
    }
    return min(a, float3(0.98f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Path path_buf6(const device S1_Node* nodes, const device Triangle* triangles, const device Material* materials, const device Lamp* lamps, const device uint* texels, Params params, float3 start, float3 first, S5_Wide state) {
    Path out = Path{float3(0.0f), 1e30f, false, state};
    float3 from = start;
    float3 way = first;
    float3 through = float3(1.0f);
    int bounces = int(params.counts.y);
    float small = params.sun_color.w;
    int bounce = 0;
    while (true) {
        Hit hit = trace_buf3(nodes, triangles, materials, texels, params.counts.w, from, way, 1e30f, false);
        if (!hit.ok) {
            out.light = out.light + through * sky(params, way);
            break;
        }
        uint i = hit.item;
        float3 at = from + way * hit.t;
        float3 face = triangles[i].face.xyz;
        float3 n = direction(triangles[i].normal0.xyz * (1.0f - hit.u - hit.v) + triangles[i].normal1.xyz * hit.u + triangles[i].normal2.xyz * hit.v);
        uint m = triangles[i].colors.w;
        bool behind = dot(face, way) > 0.0f;
        bool two_sides = (materials[m].texture_.w & 2u) != 0u;
        if (behind && two_sides) {
            n = -n;
        } else if (dot(n, face) < 0.0f) {
            n = face;
        }
        if (bounce == 0) {
            out.t = hit.t;
            out.back = behind && (!two_sides);
        }
        if (behind && (!two_sides)) {
            break;
        }
        out.light = out.light + through * materials[m].emissive.xyz;
        if (bounce >= bounces) {
            break;
        }
        float3 albedo = albedo_at_buf5(triangles, materials, texels, hit);
        float3 direct = float3(0.0f);
        if ((params.info.w & 1u) != 0u) {
            S5_Wide next = after(out.random);
            float3 to = to_sun(params, part(out.random), part(next));
            out.random = after(next);
            float facing = dot(n, to);
            if (facing > 0.0f) {
                if (!trace_buf3(nodes, triangles, materials, texels, params.counts.w, at + n * small, to, 1e30f, true).ok) {
                    direct = params.sun_color.xyz * facing;
                }
            }
        }
        direct = direct + lamps_at_buf4(nodes, triangles, materials, lamps, texels, params, at, n, false).sum;
        out.light = out.light + through * albedo * direct;
        bounce += 1;
        if (bounce >= bounces) {
            break;
        }
        through = through * albedo;
        if (max(through.x, max(through.y, through.z)) < 0.01f) {
            break;
        }
        S5_Wide next = after(out.random);
        way = half_sphere(n, part(out.random), part(next));
        out.random = after(next);
        from = at + n * small;
    }
    return out;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Node* nodes [[buffer(0)]], const device Triangle* triangles [[buffer(1)]], const device Material* materials [[buffer(2)]], const device Lamp* lamps [[buffer(3)]], const device uint* texels [[buffer(4)]], const device Texel* points [[buffer(5)]], device Out* out [[buffer(6)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.x) {
        return;
    }
    uint point = params.info.y + id.x;
    bool has_sun = (params.info.w & 1u) != 0u;
    bool has_ways = (params.info.w & 2u) != 0u;
    int samples = int(params.counts.x);
    int sun_rays = int(params.counts.z);
    float3 n = points[point].normal.xyz;
    float3 face = points[point].face.xyz;
    float3 from = points[point].place.xyz + face * params.sun_color.w;
    S5_Wide start = started(S5_Wide{points[point].key.x, points[point].key.y});
    S5_Wide start2 = after(start);
    float2 shift = float2(part(start), part(start2));
    S5_Wide state = after(start2);
    float3 sum = float3(0.0f);
    float3 moment = float3(0.0f);
    int backs = 0;
    int near = 0;
    for (int s = 0, s_end4 = samples; s < s_end4; s++) {
        float u1 = shift.x + 0.7548777f * float(s + 1);
        float u2 = shift.y + 0.5698403f * float(s + 1);
        float3 way = half_sphere(n, u1 - floor(u1), u2 - floor(u2));
        if (dot(way, face) <= 0.0f) {
            continue;
        }
        Path p = path_buf6(nodes, triangles, materials, lamps, texels, params, from, way, state);
        state = p.random;
        sum = sum + p.light;
        moment = moment + way * brightness(p.light);
        if (p.back && (p.t < params.sky_ground.w * 2.0f)) {
            backs += 1;
        }
        if ((params.other.y > 0.0f) && (p.t < params.other.y)) {
            near += 1;
        }
    }
    if (backs * 10 > samples) {
        out[id.x].indirect = float4(0.0f);
        out[id.x].direct = float4(0.0f);
        out[id.x].moment = float4(0.0f);
        return;
    }
    float3 indirect = sum * (params.other.x / float(samples));
    if ((params.other.y > 0.0f) && (params.other.z != 0.0f)) {
        float open = max(0.0f, 1.0f - float(near) / float(samples));
        float shade = 0.0f;
        if (open > 0.0f) {
            shade = powr(open, params.other.z);
        }
        indirect = indirect * shade;
    }
    float seen = 0.0f;
    if (has_sun) {
        for (int s = 0, s_end5 = sun_rays; s < s_end5; s++) {
            S5_Wide next = after(state);
            float3 to = to_sun(params, part(state), part(next));
            state = after(next);
            if (!trace_buf3(nodes, triangles, materials, texels, params.counts.w, from, to, 1e30f, true).ok) {
                seen += 1.0f;
            }
        }
        seen = seen / float(sun_rays);
    }
    if (has_ways) {
        float3 mean = moment * (1.0f / max(brightness(sum), 1e-6f));
        float l = length(mean);
        moment = mean * (clamp(3.0f * l - 2.0f, 0.0f, 1.0f) * brightness(indirect) / max(l, 1e-6f));
    }
    Light lit = lamps_at_buf4(nodes, triangles, materials, lamps, texels, params, from, n, true);
    float3 direct = lit.sum;
    moment = moment + lit.moment;
    if (((params.info.w & 4u) != 0u) && has_sun) {
        float3 sun = params.sun_color.xyz * (max(0.0f, dot(n, params.sun.xyz)) * seen);
        direct = direct + sun;
        moment = moment + params.sun.xyz * brightness(sun);
    }
    if (has_ways) {
        moment = moment * (1.0f / max(brightness(indirect + direct), 1e-6f));
    } else {
        moment = float3(0.0f);
    }
    out[id.x].indirect = float4(indirect, 1.0f);
    out[id.x].direct = float4(direct, seen);
    out[id.x].moment = float4(moment, 0.0f);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S5_Wide {
    uint low;
    uint high;
};
struct S3_Meet {
    float t;
    float u;
    float v;
};
struct Triangle {
    vec4 corner;
    vec4 edge1_;
    vec4 edge2_;
    vec4 normal0_;
    vec4 normal1_;
    vec4 normal2_;
    vec4 face;
    vec4 uv01_;
    vec4 uv2_;
    uvec4 colors;
};
struct Material {
    vec4 albedo;
    vec4 emissive;
    uvec4 texture_;
};
struct S1_Node {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct Hit {
    float t;
    float u;
    float v;
    uint item;
    bool ok;
};
struct Params {
    uvec4 info;
    uvec4 counts;
    vec4 sun;
    vec4 sun_color;
    vec4 sky_top;
    vec4 sky_ground;
    vec4 other;
};
struct Lamp {
    vec4 place;
    vec4 color;
    vec4 way;
    vec4 extra;
};
struct Light {
    vec3 sum;
    vec3 moment;
};
struct Path {
    vec3 light;
    float t;
    bool back;
    S5_Wide random;
};
struct Texel {
    vec4 place;
    vec4 normal;
    vec4 face;
    uvec4 key;
};
struct Out {
    vec4 indirect;
    vec4 direct;
    vec4 moment;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Triangle b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { Material b_materials[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { Lamp b_lamps[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) readonly buffer Block4 { uint b_texels[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) readonly buffer Block5 { Texel b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 6) buffer Block6 { Out b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide product_u32_(uint a, uint b) {
    uint a0_ = (a & 65535u);
    uint a1_ = (a >> 16u);
    uint b0_ = (b & 65535u);
    uint b1_ = (b >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S5_Wide(((p00_ & 65535u) | (middle << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide after(S5_Wide state_1) {
    S5_Wide b_2_ = S5_Wide(1284865837u, 1481765933u);
    S5_Wide _e6 = product_u32_(state_1.low, b_2_.low);
    S5_Wide _e11 = product_u32_(state_1.low, b_2_.high);
    S5_Wide _e16 = product_u32_(state_1.high, b_2_.low);
    S5_Wide a_4_ = S5_Wide(_e6.low, ((_e6.high + _e11.low) + _e16.low));
    S5_Wide b_5_ = S5_Wide(4150755663u, 335903614u);
    uint low_6_ = (a_4_.low + b_5_.low);
    return S5_Wide(low_6_, ((a_4_.high + b_5_.high) + ((low_6_ < a_4_.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide bits_down(S5_Wide a_1, uint k) {
    if ((k >= 32u)) {
        uint low_7_ = (a_1.high >> uint((k - 32u)));
        return S5_Wide(low_7_, 0u);
    }
    return S5_Wide(((a_1.low >> uint(k)) | (a_1.high << uint((32u - k)))), (a_1.high >> uint(k)));
}

)"),
NEMI_COMPUTE_GLSL(R"(float part(S5_Wide state_2) {
    S5_Wide _e2 = bits_down(state_2, 18u);
    S5_Wide _e11 = bits_down(S5_Wide((_e2.low ^ state_2.low), (_e2.high ^ state_2.high)), 27u);
    uint x_11_ = _e11.low;
    uint turn_12_ = (state_2.high >> 27u);
    return (float((((x_11_ >> uint(turn_12_)) | (x_11_ << uint(((32u - turn_12_) & 31u)))) >> 8u)) * 5.9604645e-8);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 direction(vec3 a_2) {
    float l = length(a_2);
    if ((l > 1e-8)) {
        return (a_2 * (1.0 / l));
    }
    return vec3(0.0, 1.0, 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 around(vec3 n, float r, float z, float part_var) {
    float s_2 = ((n.z >= 0.0) ? 1.0 : -1.0);
    float a_6 = (-1.0 / (s_2 + n.z));
    float b_1 = ((n.x * n.y) * a_6);
    float angle = (6.2831855 * part_var);
    vec3 _e49 = direction((((vec3((1.0 + (((s_2 * n.x) * n.x) * a_6)), (s_2 * b_1), (-(s_2) * n.x)) * (r * cos(angle))) + (vec3(b_1, (s_2 + ((n.y * n.y) * a_6)), -(n.y)) * (r * sin(angle)))) + (n * z)));
    return _e49;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 half_sphere(vec3 n_1, float u1_, float u2_) {
    vec3 _e9 = around(n_1, sqrt(u1_), sqrt(max(0.0, (1.0 - u1_))), u2_);
    return _e9;
}

)"),
NEMI_COMPUTE_GLSL(R"(float _not_zero(float a_3) {
    return ((abs(a_3) > 1e-12) ? a_3 : 1e-12);
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Meet triangle_none() {
    return S3_Meet(-1.0, 0.0, 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Meet meet(vec3 from, vec3 way, vec3 corner, vec3 edge1_, vec3 edge2_) {
    vec3 p = cross(way, edge2_);
    float det = dot(edge1_, p);
    if ((abs(det) < 1e-12)) {
        S3_Meet _e10 = triangle_none();
        return _e10;
    }
    float scale = (1.0 / det);
    vec3 s_3 = (from - corner);
    float u_2 = (dot(s_3, p) * scale);
    if (((u_2 < 0.0) || (u_2 > 1.0))) {
        S3_Meet _e21 = triangle_none();
        return _e21;
    }
    vec3 q = cross(s_3, edge1_);
    float v_2 = (dot(way, q) * scale);
    if (((v_2 < 0.0) || ((u_2 + v_2) > 1.0))) {
        S3_Meet _e31 = triangle_none();
        return _e31;
    }
    return S3_Meet((dot(edge2_, q) * scale), u_2, v_2);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 color(uint c) {
    return (vec3(float((c & 255u)), float(((c >> 8u) & 255u)), float(((c >> 16u) & 255u))) * 0.003921569);
}

)"),
NEMI_COMPUTE_GLSL(R"(float linear(uint c_1) {
    float s_4 = (float((c_1 & 255u)) / 255.0);
    return (s_4 * ((s_4 * ((s_4 * 0.30530602) + 0.6821711)) + 0.012522878));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 to_sun(Params params, float u1_1, float u2_1) {
    float c_3 = (1.0 - (u1_1 * (1.0 - params.sun.w)));
    vec3 _e18 = around(params.sun.xyz, sqrt(max(0.0, (1.0 - (c_3 * c_3)))), c_3, u2_1);
    return _e18;
}

)"),
NEMI_COMPUTE_GLSL(R"(float brightness(vec3 c_2) {
    return (((0.2126 * c_2.x) + (0.7152 * c_2.y)) + (0.0722 * c_2.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 uv_at_buf0_(uint i, float u, float v) {
    vec4 a_7 = b_triangles[i].uv01_;
    vec4 _e18 = b_triangles[i].uv2_;
    return (((a_7.xy * ((1.0 - u) - v)) + (a_7.zw * u)) + (_e18.xy * v));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint texel_buf1_(uvec4 texture_, vec2 uv) {
    int w = int(texture_.y);
    int h = int(texture_.z);
    int x = min((w - 1), int(((uv.x - floor(uv.x)) * float(w))));
    int y = min((h - 1), int(((uv.y - floor(uv.y)) * float(h))));
    uint _e33 = b_texels[(texture_.x + uint(((y * w) + x)))];
    return _e33;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_hole_buf2_(uint i_1, float u_1, float v_1) {
    uint m = b_triangles[i_1].colors.w;
    uvec4 texture_1 = b_materials[m].texture_;
    if (((texture_1.w & 8u) == 0u)) {
        return false;
    }
    vec2 _e18 = uv_at_buf0_(i_1, u_1, v_1);
    uint _e19 = texel_buf1_(texture_1, _e18);
    float _e29 = b_materials[m].albedo.w;
    return ((float((_e19 >> 24u)) / 255.0) < _e29);
}

)"),
NEMI_COMPUTE_GLSL(R"(Hit trace_buf3_(uint count, vec3 from_1, vec3 way_1, float far, bool any_) {
    Hit hit = Hit(0.0, 0.0, 0.0, 0u, false);
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    int depth = 1;
    int k_1 = 0;
    hit = Hit(far, 0.0, 0.0, 0u, false);
    if ((count == 0u)) {
        Hit _e13 = hit;
        return _e13;
    }
    float _e15 = _not_zero(way_1.x);
    float _e19 = _not_zero(way_1.y);
    float _e23 = _not_zero(way_1.z);
    vec3 inverse_way_18_ = vec3((1.0 / _e15), (1.0 / _e19), (1.0 / _e23));
    while(true) {
        int _e95 = depth;
        if ((_e95 > 0)) {
        } else {
            break;
        }
        {
            int _e98 = depth;
            depth = (_e98 - 1);
            int _e101 = depth;
            uint node = stack[_e101];
            vec4 _e107 = b_nodes[node].low;
            vec3 low_15_ = _e107.xyz;
            vec4 _e112 = b_nodes[node].high;
            vec3 high_16_ = _e112.xyz;
            float far_19_ = hit.t;
            vec3 a_20_ = ((low_15_ - from_1) * inverse_way_18_);
            vec3 b_21_ = ((high_16_ - from_1) * inverse_way_18_);
            vec3 near_22_ = min(a_20_, b_21_);
            vec3 end_23_ = (max(a_20_, b_21_) * 1.0000004);
            if (!((max(max(max(0.0, near_22_.x), near_22_.y), near_22_.z) <= min(min(min(far_19_, end_23_.x), end_23_.y), end_23_.z)))) {
                continue;
            }
            uvec4 info = b_nodes[node].info;
            if ((info.z != 4294967295u)) {
                int _e146 = depth;
                if ((_e146 <= 62)) {
                    int _e149 = depth;
                    stack[_e149] = info.w;
                    int _e152 = depth;
                    stack[(_e152 + 1)] = info.z;
                    int _e157 = depth;
                    depth = (_e157 + 2);
                }
                continue;
            }
            int k_end24_ = int(info.y);
            k_1 = 0;
            bool loop_init = true;
            while(true) {
                if (!loop_init) {
                    int _e204 = k_1;
                    k_1 = (_e204 + 1);
                }
                loop_init = false;
                int _e164 = k_1;
                if ((_e164 < k_end24_)) {
                } else {
                    break;
                }
                {
                    int _e167 = k_1;
                    uint i_3 = (info.x + uint(_e167));
                    vec4 _e173 = b_triangles[i_3].corner;
                    vec4 _e178 = b_triangles[i_3].edge1_;
                    vec4 _e183 = b_triangles[i_3].edge2_;
                    S3_Meet _e185 = meet(from_1, way_1, _e173.xyz, _e178.xyz, _e183.xyz);
                    float _e191 = hit.t;
                    if (((_e185.t <= 0.0) || (_e185.t >= _e191))) {
                        continue;
                    }
                    bool _e196 = is_hole_buf2_(i_3, _e185.u, _e185.v);
                    if (_e196) {
                        continue;
                    }
                    hit = Hit(_e185.t, _e185.u, _e185.v, i_3, true);
                    if (any_) {
                        Hit _e202 = hit;
                        return _e202;
                    }
                }
            }
        }
    }
    Hit _e206 = hit;
    return _e206;
}

)"),
NEMI_COMPUTE_GLSL(R"(Light lamps_at_buf4_(Params params_1, vec3 at, vec3 n_2, bool baked) {
    vec3 sum_1 = vec3(0.0);
    vec3 moment_1 = vec3(0.0);
    int i_2 = 0;
    float a_4 = 0.0;
    int i_end25_ = int(params_1.info.z);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e122 = i_2;
            i_2 = (_e122 + 1);
        }
        loop_init_1 = false;
        int _e15 = i_2;
        if ((_e15 < i_end25_)) {
        } else {
            break;
        }
        {
            int _e18 = i_2;
            vec4 lamp_color = b_lamps[_e18].color;
            if ((baked && (lamp_color.w == 0.0))) {
                continue;
            }
            int _e27 = i_2;
            vec4 place = b_lamps[_e27].place;
            vec3 to = (place.xyz - at);
            float d2_ = dot(to, to);
            if (((d2_ >= (place.w * place.w)) || (d2_ < 1e-8))) {
                continue;
            }
            a_4 = (1.0 - (d2_ / (place.w * place.w)));
            float _e48 = a_4;
            float _e49 = a_4;
            a_4 = (_e48 * _e49);
            float far_1 = sqrt(d2_);
            vec3 way_3 = (to * (1.0 / far_1));
            int _e56 = i_2;
            vec4 axis = b_lamps[_e56].way;
            if ((axis.w > -1.5)) {
                vec3 _e65 = direction(axis.xyz);
                float c_4 = dot(-(way_3), _e65);
                int _e70 = i_2;
                float _e74 = b_lamps[_e70].extra.x;
                float s_5 = clamp(((c_4 - axis.w) / max((_e74 - axis.w), 0.0001)), 0.0, 1.0);
                float soft = ((s_5 * s_5) * (3.0 - (2.0 * s_5)));
                float _e89 = a_4;
                a_4 = (_e89 * (soft * soft));
            }
            float facing = dot(n_2, way_3);
            float _e95 = a_4;
            if (((facing <= 0.0) || (_e95 <= 0.0))) {
                continue;
            }
            float small = params_1.sun_color.w;
            Hit _e109 = trace_buf3_(params_1.counts.w, (at + (n_2 * small)), way_3, (far_1 - (small * 2.0)), true);
            if (_e109.ok) {
                continue;
            }
            float _e112 = a_4;
            vec3 light = (lamp_color.xyz * (_e112 * facing));
            vec3 _e115 = sum_1;
            sum_1 = (_e115 + light);
            vec3 _e117 = moment_1;
            float _e118 = brightness(light);
            moment_1 = (_e117 + (way_3 * _e118));
        }
    }
    vec3 _e124 = sum_1;
    vec3 _e125 = moment_1;
    return Light(_e124, _e125);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 albedo_at_buf5_(Hit hit_1) {
    vec3 a_5 = vec3(0.0);
    uvec4 colors = b_triangles[hit_1.item].colors;
    uvec4 texture_2 = b_materials[colors.w].texture_;
    vec4 _e15 = b_materials[colors.w].albedo;
    a_5 = _e15.xyz;
    if ((((texture_2.w & 1u) != 0u) && ((((colors.x & colors.y) & colors.z) & 16777215u) != 16777215u))) {
        vec3 _e33 = a_5;
        vec3 _e35 = color(colors.x);
        vec3 _e43 = color(colors.y);
        vec3 _e48 = color(colors.z);
        a_5 = (_e33 * (((_e35 * ((1.0 - hit_1.u) - hit_1.v)) + (_e43 * hit_1.u)) + (_e48 * hit_1.v)));
    }
    if (((texture_2.w & 4u) != 0u)) {
        vec2 _e61 = uv_at_buf0_(hit_1.item, hit_1.u, hit_1.v);
        uint _e62 = texel_buf1_(texture_2, _e61);
        vec3 _e63 = a_5;
        float _e64 = linear(_e62);
        float _e67 = linear((_e62 >> 8u));
        float _e70 = linear((_e62 >> 16u));
        a_5 = (_e63 * vec3(_e64, _e67, _e70));
    }
    vec3 _e73 = a_5;
    return min(_e73, vec3(0.98));
}

)"),
NEMI_COMPUTE_GLSL(R"(Path path_buf6_(Params params_2, vec3 start, vec3 first, S5_Wide state_3) {
    Path out_ = Path(vec3(0.0), 0.0, false, S5_Wide(0u, 0u));
    vec3 from_2 = vec3(0.0);
    vec3 way_2 = vec3(0.0);
    vec3 through = vec3(1.0);
    int bounce = 0;
    vec3 n_3 = vec3(0.0);
    vec3 direct_1 = vec3(0.0);
    out_ = Path(vec3(0.0), 1e30, false, state_3);
    from_2 = start;
    way_2 = first;
    int bounces = int(params_2.counts.y);
    float small_1 = params_2.sun_color.w;
    while(true) {
        if (true) {
        } else {
            break;
        }
        {
            vec3 _e25 = from_2;
            vec3 _e26 = way_2;
            Hit _e29 = trace_buf3_(params_2.counts.w, _e25, _e26, 1e30, false);
            if (!(_e29.ok)) {
                vec3 way_27_ = way_2;
                vec3 _e35 = out_.light;
                vec3 _e36 = through;
                out_.light = (_e35 + (_e36 * (max((params_2.sky_ground.xyz + ((params_2.sky_top.xyz - params_2.sky_ground.xyz) * (0.5 + (0.75 * way_27_.y)))), vec3(0.0)) * params_2.sky_top.w)));
                break;
            }
            uint i_4 = _e29.item;
            vec3 _e60 = from_2;
            vec3 _e61 = way_2;
            vec3 at_1 = (_e60 + (_e61 * _e29.t));
            vec4 _e68 = b_triangles[i_4].face;
            vec3 face = _e68.xyz;
            vec4 _e73 = b_triangles[i_4].normal0_;
            vec4 _e84 = b_triangles[i_4].normal1_;
            vec4 _e92 = b_triangles[i_4].normal2_;
            vec3 _e97 = direction((((_e73.xyz * ((1.0 - _e29.u) - _e29.v)) + (_e84.xyz * _e29.u)) + (_e92.xyz * _e29.v)));
            n_3 = _e97;
            uint m_1 = b_triangles[i_4].colors.w;
            vec3 _e104 = way_2;
            bool behind = (dot(face, _e104) > 0.0);
            uint _e112 = b_materials[m_1].texture_.w;
            bool two_sides = ((_e112 & 2u) != 0u);
            if ((behind && two_sides)) {
                vec3 _e118 = n_3;
                n_3 = -(_e118);
            } else {
                vec3 _e120 = n_3;
                if ((dot(_e120, face) < 0.0)) {
                    n_3 = face;
                }
            }
            int _e124 = bounce;
            if ((_e124 == 0)) {
                out_.t = _e29.t;
                out_.back = (behind && !(two_sides));
            }
            if ((behind && !(two_sides))) {
                break;
            }
            vec3 _e136 = out_.light;
            vec3 _e137 = through;
            vec4 _e141 = b_materials[m_1].emissive;
            out_.light = (_e136 + (_e137 * _e141.xyz));
            int _e145 = bounce;
            if ((_e145 >= bounces)) {
                break;
            }
            vec3 _e147 = albedo_at_buf5_(_e29);
            direct_1 = vec3(0.0);
            if (((params_2.info.w & 1u) != 0u)) {
                S5_Wide _e158 = out_.random;
                S5_Wide _e159 = after(_e158);
                S5_Wide _e161 = out_.random;
                float _e162 = part(_e161);
                float _e163 = part(_e159);
                vec3 _e164 = to_sun(params_2, _e162, _e163);
                S5_Wide _e166 = after(_e159);
                out_.random = _e166;
                vec3 _e167 = n_3;
                float facing_1 = dot(_e167, _e164);
                if ((facing_1 > 0.0)) {
                    vec3 _e173 = n_3;
                    Hit _e178 = trace_buf3_(params_2.counts.w, (at_1 + (_e173 * small_1)), _e164, 1e30, true);
                    if (!(_e178.ok)) {
                        direct_1 = (params_2.sun_color.xyz * facing_1);
                    }
                }
            }
            vec3 _e184 = direct_1;
            vec3 _e185 = n_3;
            Light _e187 = lamps_at_buf4_(params_2, at_1, _e185, false);
            direct_1 = (_e184 + _e187.sum);
            vec3 _e192 = out_.light;
            vec3 _e193 = through;
            vec3 _e195 = direct_1;
            out_.light = (_e192 + ((_e193 * _e147) * _e195));
            int _e198 = bounce;
            bounce = (_e198 + 1);
            int _e201 = bounce;
            if ((_e201 >= bounces)) {
                break;
            }
            vec3 _e203 = through;
            through = (_e203 * _e147);
            float _e206 = through.x;
            float _e208 = through.y;
            float _e210 = through.z;
            if ((max(_e206, max(_e208, _e210)) < 0.01)) {
                break;
            }
            S5_Wide _e216 = out_.random;
            S5_Wide _e217 = after(_e216);
            vec3 _e218 = n_3;
            S5_Wide _e220 = out_.random;
            float _e221 = part(_e220);
            float _e222 = part(_e217);
            vec3 _e223 = half_sphere(_e218, _e221, _e222);
            way_2 = _e223;
            S5_Wide _e225 = after(_e217);
            out_.random = _e225;
            vec3 _e226 = n_3;
            from_2 = (at_1 + (_e226 * small_1));
        }
    }
    Path _e229 = out_;
    return _e229;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    S5_Wide state = S5_Wide(0u, 0u);
    vec3 sum = vec3(0.0);
    vec3 moment = vec3(0.0);
    int backs = 0;
    int near = 0;
    int s = 0;
    vec3 indirect = vec3(0.0);
    float shade = 0.0;
    float seen = 0.0;
    int s_1 = 0;
    vec3 direct = vec3(0.0);
    Params params_3 = b_params;
    if ((id.x >= params_3.info.x)) {
        return;
    }
    uint point = (params_3.info.y + id.x);
    bool has_sun = ((params_3.info.w & 1u) != 0u);
    bool has_ways = ((params_3.info.w & 2u) != 0u);
    int s_end29_ = int(params_3.counts.x);
    int s_end30_ = int(params_3.counts.z);
    vec4 _e32 = b_points[point].normal;
    vec3 n_4 = _e32.xyz;
    vec4 _e37 = b_points[point].face;
    vec3 face_1 = _e37.xyz;
    vec4 _e42 = b_points[point].place;
    vec3 from_3 = (_e42.xyz + (face_1 * params_3.sun_color.w));
    uint _e52 = b_points[point].key.x;
    uint _e57 = b_points[point].key.y;
    S5_Wide key_28_ = S5_Wide(_e52, _e57);
    S5_Wide _e59 = after(key_28_);
    S5_Wide _e60 = after(_e59);
    S5_Wide _e61 = after(_e60);
    S5_Wide _e62 = after(_e61);
    float _e63 = part(_e61);
    float _e64 = part(_e62);
    vec2 shift = vec2(_e63, _e64);
    S5_Wide _e66 = after(_e62);
    state = _e66;
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e141 = s;
            s = (_e141 + 1);
        }
        loop_init_2 = false;
        int _e80 = s;
        if ((_e80 < s_end29_)) {
        } else {
            break;
        }
        {
            int _e83 = s;
            float u1_2 = (shift.x + (0.7548777 * float((_e83 + 1))));
            int _e91 = s;
            float u2_2 = (shift.y + (0.5698403 * float((_e91 + 1))));
            vec3 _e102 = half_sphere(n_4, (u1_2 - floor(u1_2)), (u2_2 - floor(u2_2)));
            if ((dot(_e102, face_1) <= 0.0)) {
                continue;
            }
            S5_Wide _e106 = state;
            Path _e107 = path_buf6_(params_3, from_3, _e102, _e106);
            state = _e107.random;
            vec3 _e109 = sum;
            sum = (_e109 + _e107.light);
            vec3 _e112 = moment;
            float _e114 = brightness(_e107.light);
            moment = (_e112 + (_e102 * _e114));
            if ((_e107.back && (_e107.t < (params_3.sky_ground.w * 2.0)))) {
                int _e125 = backs;
                backs = (_e125 + 1);
            }
            if (((params_3.other.y > 0.0) && (_e107.t < params_3.other.y))) {
                int _e137 = near;
                near = (_e137 + 1);
            }
        }
    }
    int _e143 = backs;
    if (((_e143 * 10) > s_end29_)) {
        b_out[id.x].indirect = vec4(0.0);
        b_out[id.x].direct = vec4(0.0);
        b_out[id.x].moment = vec4(0.0);
        return;
    }
    vec3 _e165 = sum;
    indirect = (_e165 * (params_3.other.x / float(s_end29_)));
    if (((params_3.other.y > 0.0) && (params_3.other.z != 0.0))) {
        int _e181 = near;
        float open = max(0.0, (1.0 - (float(_e181) / float(s_end29_))));
        if ((open > 0.0)) {
            shade = pow(open, params_3.other.z);
        }
        vec3 _e196 = indirect;
        float _e197 = shade;
        indirect = (_e196 * _e197);
    }
    if (has_sun) {
        bool loop_init_3 = true;
        while(true) {
            if (!loop_init_3) {
                int _e223 = s_1;
                s_1 = (_e223 + 1);
            }
            loop_init_3 = false;
            int _e203 = s_1;
            if ((_e203 < s_end30_)) {
            } else {
                break;
            }
            {
                S5_Wide _e205 = state;
                S5_Wide _e206 = after(_e205);
                S5_Wide _e207 = state;
                float _e208 = part(_e207);
                float _e209 = part(_e206);
                vec3 _e210 = to_sun(params_3, _e208, _e209);
                S5_Wide _e211 = after(_e206);
                state = _e211;
                Hit _e216 = trace_buf3_(params_3.counts.w, from_3, _e210, 1e30, true);
                if (!(_e216.ok)) {
                    float _e219 = seen;
                    seen = (_e219 + 1.0);
                }
            }
        }
        float _e225 = seen;
        seen = (_e225 / float(s_end30_));
    }
    if (has_ways) {
        vec3 _e228 = moment;
        vec3 _e229 = sum;
        float _e230 = brightness(_e229);
        vec3 mean = (_e228 * (1.0 / max(_e230, 1e-6)));
        float l_1 = length(mean);
        vec3 _e244 = indirect;
        float _e245 = brightness(_e244);
        moment = (mean * ((clamp(((3.0 * l_1) - 2.0), 0.0, 1.0) * _e245) / max(l_1, 1e-6)));
    }
    Light _e252 = lamps_at_buf4_(params_3, from_3, n_4, true);
    direct = _e252.sum;
    vec3 _e255 = moment;
    moment = (_e255 + _e252.moment);
    if ((((params_3.info.w & 4u) != 0u) && has_sun)) {
        float _e272 = seen;
        vec3 sun = (params_3.sun_color.xyz * (max(0.0, dot(n_4, params_3.sun.xyz)) * _e272));
        vec3 _e275 = direct;
        direct = (_e275 + sun);
        vec3 _e277 = moment;
        float _e280 = brightness(sun);
        moment = (_e277 + (params_3.sun.xyz * _e280));
    }
    if (has_ways) {
        vec3 _e283 = moment;
        vec3 _e284 = indirect;
        vec3 _e285 = direct;
        float _e287 = brightness((_e284 + _e285));
        moment = (_e283 * (1.0 / max(_e287, 1e-6)));
    } else {
        moment = vec3(0.0);
    }
    vec3 _e299 = indirect;
    b_out[id.x].indirect = vec4(_e299, 1.0);
    vec3 _e306 = direct;
    float _e307 = seen;
    b_out[id.x].direct = vec4(_e306, _e307);
    vec3 _e313 = moment;
    b_out[id.x].moment = vec4(_e313, 0.0);
    return;
}

)")};

inline Kernel bake() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30}), 7};
}

} // namespace nemi::compute::light_baker
