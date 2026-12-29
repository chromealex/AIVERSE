// Made by tools/fledge/shaders.py from macro_screen.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::macro_screen {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Point {
    float4 position;
    float4 normal;
    float4 half_x;
    float4 half_y;
    float4 uv;
};

)"),
NEMI_MSL_SOURCE(R"(struct Surface {
    float4 position;
    float4 normal;
    float4 tangent;
    float4 mapped;
    float4 by_x;
    float4 by_y;
};

)"),
NEMI_MSL_SOURCE(R"(struct View {
    float4x4 to_clip;
    uint4 size_;
    uint4 samples;
    uint4 more;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool finite(float x) {
    return (as_type<uint>(x) & 2147483647u) <= 2139095039u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool finite4(float4 v) {
    return ((finite(v.x) && finite(v.y)) && finite(v.z)) && finite(v.w);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Point no_point() {
    return Point{float4(0.0f), float4(0.0f), float4(0.0f), float4(0.0f), float4(0.0f)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool unit(float3 n) {
    return abs(dot(n, n) - 1.0f) < 0.001f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Point place(Surface s, View v, uint id) {
    if ((((((!finite4(s.position)) || (!finite4(s.normal))) || (!finite4(s.tangent))) || (!finite4(s.mapped))) || (!finite4(s.by_x))) || (!finite4(s.by_y))) {
        return no_point();
    }
    float finest = s.mapped.w;
    if (((((((finest != 1.0f) && (finest != 2.0f)) && (finest != 3.0f)) || (s.position.w < 0.0f)) || (s.position.w > 1.0f)) || (abs(s.normal.w) > 10.0f)) || (abs(s.tangent.w) != 1.0f)) {
        return no_point();
    }
    float3 n = s.normal.xyz;
    float3 t = s.tangent.xyz;
    float3 m = s.mapped.xyz;
    if (((((!unit(n)) || (!unit(t))) || (!unit(m))) || (m.z < 0.0f)) || (abs(dot(n, t)) > 0.001f)) {
        return no_point();
    }
    float3 b = cross(n, t) * s.tangent.w;
    if (((!unit(b)) || (abs(dot(n, b)) > 0.001f)) || (abs(dot(t, b)) > 0.001f)) {
        return no_point();
    }
    float3 at = s.position.xyz + n * s.normal.w;
    float4 clip = v.to_clip * float4(at, 1.0f);
    if ((((!finite4(clip)) || (clip.w <= 0.0f)) || (abs(clip.x) > clip.w)) || (abs(clip.y) > clip.w)) {
        return no_point();
    }
    float depth = clip.z / clip.w;
    if ((depth > 1.0f) || (depth < select(-1.0f, 0.0f, v.more.x != 0u))) {
        return no_point();
    }
    if (v.more.x == 0u) {
        depth = depth * 0.5f + 0.5f;
    }
    uint sample_ = v.samples.z + id;
    uint x = sample_ % v.size_.z;
    uint y = sample_ / v.size_.z;
    float2 half_size = float2(0.5f / float(v.samples.x));
    uint stride = v.size_.w;
    if (stride > 1u) {
        half_size = float2(float(min(stride, v.size_.x - (x * stride))), float(min(stride, v.size_.y - (y * stride)))) * 0.5f;
    }
    Point point = Point{float4(at, depth), float4(normalize(t * m.x + b * m.y + n * m.z), min(float(v.samples.y), finest)), float4(s.by_x.xyz * half_size.x, 0.0f), float4(s.by_y.xyz * half_size.y, 0.0f), float4(s.by_x.w, s.by_y.w, s.position.w, 0.0f)};
    if ((((!finite4(point.position)) || (!finite4(point.normal))) || (!finite4(point.half_x))) || (!finite4(point.half_y))) {
        return no_point();
    }
    return point;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Surface* surfaces [[buffer(0)]], device Point* points [[buffer(1)]], constant View& view [[buffer(8)]]) {
    if (id.x >= view.samples.w) {
        return;
    }
    points[id.x] = place(surfaces[id.x], view, id.x);
}

)"),
NEMI_MSL_SOURCE(R"(struct Resolve {
    uint4 pixels;
    uint4 rows;
};

)"),
NEMI_MSL_SOURCE(R"(struct Pixel {
    float4 color;
    float4 range;
    uint4 masks;
};

)"),
NEMI_MSL_SOURCE(R"(struct Sample {
    float4 base;
    float4 candidate;
    float4 depths;
    uint4 owners;
    uint4 sites;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint pixel_at(Resolve p, uint i) {
    uint none = uint(4294967295u);
    uint count = p.pixels.x;
    uint lanes = p.pixels.y;
    uint first = p.pixels.z;
    uint width = p.pixels.w;
    uint height = p.rows.y;
    if (((((((lanes != 1u) && (lanes != 4u)) && (lanes != 16u)) || (width == 0u)) || (width > 16384u)) || (height == 0u)) || (height > 16384u)) {
        return none;
    }
    if ((((p.rows.z != 0u) || (p.rows.w != 0u)) || (count == 0u)) || (count > 65536u / lanes)) {
        return none;
    }
    uint extent = width * height;
    if (first >= extent) {
        return none;
    }
    uint row = p.rows.x;
    if (row == 0u) {
        if (count > (extent - first)) {
            return none;
        }
        return first + i;
    }
    if ((((row > 32u) || ((count % row) != 0u)) || (((first % width) + row) > width)) || ((first / width + count / row) > height)) {
        return none;
    }
    return (first + (i / row * width)) + (i % row);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Pixel no_pixel() {
    return Pixel{float4(0.0f), float4(0.0f), uint4(0u)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_color(float4 c) {
    return (((finite4(c) && (min(c.x, min(c.y, c.z)) >= 0.0f)) && (max(c.x, max(c.y, c.z)) <= 65504.0f)) && (c.w >= 0.0f)) && (c.w <= 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_depth(float d) {
    return (finite(d) && (d >= 0.0f)) && (d <= 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Sample* samples [[buffer(0)]], device Pixel* pixels [[buffer(1)]], constant Resolve& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.pixels.x) {
        return;
    }
    uint at = pixel_at(params, i);
    if (at == 4294967295u) {
        pixels[i] = no_pixel();
        return;
    }
    uint count = params.pixels.y;
    uint rate = select(select(uint(1), uint(2), count == 4u), uint(4), count == 16u);
    uint width = params.pixels.w;
    float weight = 1.0f / float(count);
    uint4 first_owner = samples[i * count].owners;
    float4 color = float4(0.0f);
    float nearest = 1.0f;
    float farthest = 0.0f;
    float covered_part = 0.0f;
    float chosen_part = 0.0f;
    uint chosen_mask = uint(0);
    uint covered_mask = uint(0);
    uint flags = uint(5);
    for (uint lane = uint(0), lane_end1 = count; lane < lane_end1; lane++) {
        Sample s = samples[(i * count) + lane];
        uint site = ((((at / width * rate) + lane / rate) * (width * rate)) + ((at % width) * rate)) + (lane % rate);
        bool covered = (s.owners.x != 0u) || (s.owners.y != 0u);
        bool whole = (((((s.sites.z & 2u) != 0u) && ((s.sites.z & 4294967292u) == 0u)) && (s.sites.w == 0u)) && (s.sites.x == site)) && (covered || ((s.sites.z & 1u) == 0u));
        if (((((!whole) || (s.depths.z != 1.0f)) || (!is_color(s.base))) || (!is_depth(s.depths.x))) || ((!covered) && (s.depths.x != 1.0f))) {
            pixels[i] = no_pixel();
            return;
        }
        bool chosen = (((((((covered && ((s.sites.z & 1u) != 0u)) && (s.sites.y == site)) && (s.owners.x == s.owners.z)) && (s.owners.y == s.owners.w)) && (s.depths.w == 1.0f)) && is_color(s.candidate)) && is_depth(s.depths.y)) && (s.depths.y <= s.depths.x);
        if (chosen) {
            chosen_mask = chosen_mask | (uint(1) << lane);
            chosen_part += weight;
        }
        if (covered) {
            covered_mask = covered_mask | (uint(1) << lane);
            covered_part += weight;
        }
        if ((s.owners.x != first_owner.x) || (s.owners.y != first_owner.y)) {
            flags = flags & 3u;
        }
        color = color + select(s.base, s.candidate, chosen) * weight;
        float depth = select(s.depths.x, s.depths.y, chosen);
        nearest = min(nearest, depth);
        farthest = max(farthest, depth);
    }
    if (nearest == farthest) {
        flags = flags | 2u;
    }
    pixels[i] = Pixel{color, float4(nearest, farthest, covered_part, chosen_part), uint4(chosen_mask, covered_mask, flags, count)};
}

)"),
NEMI_MSL_SOURCE(R"(struct Tile {
    uint4 view;
    uint4 tile;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool half_word(float x) {
    return ((finite(x) && (x >= 0.0f)) && (x <= 65535.0f)) && (floor(x) == x);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool has_owner(float4 meta) {
    return half_word(meta.y) && half_word(meta.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint owner(float4 meta) {
    return uint(meta.y) | (uint(meta.z) << 16);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float> base_color [[texture(0)]], texture2d<float> base_meta [[texture(1)]], texture2d<float> candidate_color [[texture(2)]], texture2d<float> candidate_meta [[texture(3)]], device Sample* samples [[buffer(0)]], constant Tile& params [[buffer(8)]]) {
    uint i = id.x;
    uint4 p = params.tile;
    uint rate = p.z;
    uint lanes = rate * rate;
    if (i >= ((p.x * p.y) * lanes)) {
        return;
    }
    uint pixel = i / lanes;
    uint lane = i % lanes;
    uint x = ((pixel % p.x) * rate) + (lane % rate);
    uint y = (pixel / p.x * rate) + lane / rate;
    int2 at = int2(int(x), int(select(((p.y * rate) - 1u) - y, y, p.w != 0u)));
    uint site = ((((params.view.w * rate) + y) * (params.view.x * rate)) + (params.view.z * rate)) + x;
    Sample out = Sample{float4(0.0f), float4(0.0f), float4(0.0f), uint4(0u), uint4(0u)};
    float4 color = base_color.read(uint2(at));
    float4 meta = base_meta.read(uint2(at));
    bool whole = ((((meta.w == 1.0f) || (meta.w == 2.0f)) && has_owner(meta)) && is_depth(meta.x)) && is_color(color);
    uint number = uint(0);
    if (whole) {
        number = owner(meta);
        whole = (number != 0u) || ((meta.w == 1.0f) && (meta.x == 1.0f));
    }
    if (whole) {
        out.base = color;
        out.depths = float4(meta.x, 0.0f, 1.0f, 0.0f);
        out.owners = uint4(number, uint(0), uint(0), uint(0));
        out.sites = uint4(site, uint(0), select(uint(2), uint(3), meta.w == 2.0f), uint(0));
        float4 color2 = candidate_color.read(uint2(at));
        float4 meta2 = candidate_meta.read(uint2(at));
        if ((((meta2.w == 1.0f) && has_owner(meta2)) && is_depth(meta2.x)) && is_color(color2)) {
            uint number2 = owner(meta2);
            if (number2 != 0u) {
                out.candidate = color2;
                out.depths = float4(meta.x, meta2.x, 1.0f, 1.0f);
                out.owners = uint4(number, uint(0), number2, uint(0));
                out.sites = uint4(site, site, out.sites.z, uint(0));
            }
        }
    }
    samples[i] = out;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool same_size(int2 a, uint x, uint y) {
    return (a.x == int(x)) && (a.y == int(y));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool same_depth(float a, float b) {
    if ((((!is_depth(a)) || (!is_depth(b))) || (a >= 1.0f)) || (b >= 1.0f)) {
        return false;
    }
    uint x = select(as_type<uint>(a), uint(0), a == 0.0f);
    uint y = select(as_type<uint>(b), uint(0), b == 0.0f);
    return (max(x, y) - min(x, y)) <= 4u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool may_replace(Pixel r, Sample s, float4 meta, float depth, uint lanes, uint site) {
    uint full = (uint(1) << lanes) - 1u;
    if (((((((r.masks.w != lanes) || (r.masks.y != full)) || (r.masks.x == 0u)) || (r.masks.x > full)) || ((r.masks.z & 5u) != 5u)) || (r.masks.z > 7u)) || (!is_color(r.color))) {
        return false;
    }
    if ((((((s.depths.z != 1.0f) || (!is_color(s.base))) || (!is_depth(s.depths.x))) || ((s.sites.z & 2u) == 0u)) || (s.sites.z > 3u)) || (s.sites.w != 0u)) {
        return false;
    }
    if (((s.sites.x != site) || (s.owners.x == 0u)) || (s.owners.y != 0u)) {
        return false;
    }
    return (((meta.w == 2.0f) && same_depth(meta.x, depth)) && has_owner(meta)) && (owner(meta) == s.owners.x);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> scene [[texture(0)]], texture2d<float> scene_meta [[texture(1)]], texture2d<float> scene_depth [[texture(2)]], const device Sample* samples [[buffer(0)]], const device Pixel* pixels [[buffer(1)]], constant Tile& params [[buffer(8)]]) {
    uint i = id.x;
    uint4 v = params.view;
    uint4 p = params.tile;
    uint rate = p.z;
    if (((((((((v.x == 0u) || (v.y == 0u)) || (v.x > 16384u)) || (v.y > 16384u)) || ((rate != 2u) && (rate != 4u))) || (p.x == 0u)) || (p.x > 32u)) || (p.y == 0u)) || (p.y > 32u)) {
        return;
    }
    if ((((((v.z >= v.x) || (v.w >= v.y)) || (p.x > (v.x - v.z))) || (p.y > (v.y - v.w))) || (p.w > 7u)) || (i >= (p.x * p.y))) {
        return;
    }
    bool local = (p.w & 2u) != 0u;
    if ((!same_size(int2(int(scene_depth.get_width()), int(scene_depth.get_height())), v.x, v.y)) || (!same_size(int2(int(scene_meta.get_width()), int(scene_meta.get_height())), select(v.x, p.x, local), select(v.y, p.y, local)))) {
        return;
    }
    uint2 in_tile = uint2(i % p.x, i / p.x);
    uint x = v.z + in_tile.x;
    uint y = v.w + in_tile.y;
    int2 at = int2(int(x), int(select((v.y - 1u) - y, y, (p.w & 1u) != 0u)));
    int2 meta_at = at;
    if (local) {
        meta_at = int2(int(in_tile.x), int(select((p.y - 1u) - in_tile.y, in_tile.y, (p.w & 4u) != 0u)));
    }
    uint lanes = rate * rate;
    uint site = ((y * rate) * (v.x * rate)) + (x * rate);
    Pixel pixel = pixels[i];
    if (may_replace(pixel, samples[i * lanes], scene_meta.read(uint2(meta_at)), scene_depth.read(uint2(at)).x, lanes, site)) {
        scene.write(pixel.color, uint2(at));
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float> scene [[texture(0)]], const device Pixel* pixels [[buffer(0)]], device Pixel* out [[buffer(1)]], constant Tile& params [[buffer(8)]]) {
    uint i = id.x;
    uint4 v = params.view;
    uint4 p = params.tile;
    uint radius = p.w >> 8;
    if ((((((((v.x == 0u) || (v.y == 0u)) || (p.x == 0u)) || (p.y == 0u)) || (p.x > 32u)) || (p.y > 32u)) || (v.z >= v.x)) || (v.w >= v.y)) {
        return;
    }
    if ((((((p.x > (v.x - v.z)) || (p.y > (v.y - v.w))) || (i >= (p.x * p.y))) || (radius == 0u)) || (radius > 8u)) || (!same_size(int2(int(scene.get_width()), int(scene.get_height())), v.x, v.y))) {
        return;
    }
    uint x = i % p.x;
    uint y = i / p.x;
    uint d = radius;
    if (v.z != 0u) {
        d = min(d, x);
    }
    if (v.w != 0u) {
        d = min(d, y);
    }
    if (p.x < (v.x - v.z)) {
        d = min(d, (p.x - 1u) - x);
    }
    if (p.y < (v.y - v.w)) {
        d = min(d, (p.y - 1u) - y);
    }
    Pixel pixel = pixels[i];
    if (d < radius) {
        uint row = v.w + y;
        float4 below = scene.read(uint2(int2(int(v.z + x), int(select((v.y - 1u) - row, row, (p.w & 1u) != 0u)))));
        if (((d == 0u) || (!is_color(pixel.color))) || (!is_color(below))) {
            pixel.masks = uint4(pixel.masks.x, pixel.masks.y, uint(0), pixel.masks.w);
        } else {
            float t = float(d) / float(radius);
            pixel.color = mix(below, pixel.color, t * t * (3.0f - 2.0f * t));
        }
    }
    out[i] = pixel;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Point {
    vec4 position;
    vec4 normal;
    vec4 half_x;
    vec4 half_y;
    vec4 uv;
};
struct Surface {
    vec4 position;
    vec4 normal;
    vec4 tangent;
    vec4 mapped;
    vec4 by_x;
    vec4 by_y;
};
struct View {
    mat4x4 to_clip;
    uvec4 size;
    uvec4 samples;
    uvec4 more;
};
layout(std430, binding = 0) readonly buffer Block0 { Surface b_surfaces[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { Point b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { View b_view; };

)"),
NEMI_COMPUTE_GLSL(R"(bool finite(float x) {
    return ((floatBitsToUint(x) & 2147483647u) <= 2139095039u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool finite4_(vec4 v) {
    bool local_14 = false;
    bool local_15 = false;
    bool local_16 = false;
    bool _e2 = finite(v.x);
    if (_e2) {
        bool _e6 = finite(v.y);
        local_14 = _e6;
    } else {
        local_14 = false;
    }
    bool _e8 = local_14;
    if (_e8) {
        bool _e12 = finite(v.z);
        local_15 = _e12;
    } else {
        local_15 = false;
    }
    bool _e14 = local_15;
    if (_e14) {
        bool _e18 = finite(v.w);
        local_16 = _e18;
    } else {
        local_16 = false;
    }
    bool _e20 = local_16;
    return _e20;
}

)"),
NEMI_COMPUTE_GLSL(R"(Point no_point() {
    return Point(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool unit(vec3 n) {
    return (abs((dot(n, n) - 1.0)) < 0.001);
}

)"),
NEMI_COMPUTE_GLSL(R"(Point place(Surface s, View v_1, uint id_5) {
    bool local_17 = false;
    bool local_18 = false;
    bool local_19 = false;
    bool local_20 = false;
    bool local_21 = false;
    bool local_22 = false;
    bool local_23 = false;
    float depth = 0.0;
    vec2 half_size = vec2(0.0);
    bool local_24 = false;
    bool local_25 = false;
    bool local_26 = false;
    bool _e4 = finite4_(s.position);
    if (!(!(_e4))) {
        bool _e10 = finite4_(s.normal);
        local_17 = !(_e10);
    } else {
        local_17 = true;
    }
    bool _e13 = local_17;
    if (!(_e13)) {
        bool _e18 = finite4_(s.tangent);
        local_18 = !(_e18);
    } else {
        local_18 = true;
    }
    bool _e21 = local_18;
    if (!(_e21)) {
        bool _e26 = finite4_(s.mapped);
        local_19 = !(_e26);
    } else {
        local_19 = true;
    }
    bool _e29 = local_19;
    if (!(_e29)) {
        bool _e34 = finite4_(s.by_x);
        local_20 = !(_e34);
    } else {
        local_20 = true;
    }
    bool _e37 = local_20;
    if (!(_e37)) {
        bool _e42 = finite4_(s.by_y);
        local_21 = !(_e42);
    } else {
        local_21 = true;
    }
    bool _e45 = local_21;
    if (_e45) {
        Point _e46 = no_point();
        return _e46;
    }
    float finest = s.mapped.w;
    if ((((((((finest != 1.0) && (finest != 2.0)) && (finest != 3.0)) || (s.position.w < 0.0)) || (s.position.w > 1.0)) || (abs(s.normal.w) > 10.0)) || (abs(s.tangent.w) != 1.0))) {
        Point _e79 = no_point();
        return _e79;
    }
    vec3 n_1 = s.normal.xyz;
    vec3 t = s.tangent.xyz;
    vec3 m = s.mapped.xyz;
    bool _e86 = unit(n_1);
    if (!(!(_e86))) {
        bool _e91 = unit(t);
        local_22 = !(_e91);
    } else {
        local_22 = true;
    }
    bool _e94 = local_22;
    if (!(_e94)) {
        bool _e98 = unit(m);
        local_23 = !(_e98);
    } else {
        local_23 = true;
    }
    bool _e101 = local_23;
    if (((_e101 || (m.z < 0.0)) || (abs(dot(n_1, t)) > 0.001))) {
        Point _e111 = no_point();
        return _e111;
    }
    vec3 b_1 = (cross(n_1, t) * s.tangent.w);
    bool _e116 = unit(b_1);
    if (((!(_e116) || (abs(dot(n_1, b_1)) > 0.001)) || (abs(dot(t, b_1)) > 0.001))) {
        Point _e128 = no_point();
        return _e128;
    }
    vec3 at = (s.position.xyz + (n_1 * s.normal.w));
    vec4 clip = (v_1.to_clip * vec4(at, 1.0));
    bool _e139 = finite4_(clip);
    if ((((!(_e139) || (clip.w <= 0.0)) || (abs(clip.x) > clip.w)) || (abs(clip.y) > clip.w))) {
        Point _e155 = no_point();
        return _e155;
    }
    depth = (clip.z / clip.w);
    float _e160 = depth;
    float _e163 = depth;
    if (((_e160 > 1.0) || (_e163 < ((v_1.more.x != 0u) ? 0.0 : -1.0)))) {
        Point _e173 = no_point();
        return _e173;
    }
    if ((v_1.more.x == 0u)) {
        float _e178 = depth;
        depth = ((_e178 * 0.5) + 0.5);
    }
    uint sample_ = (v_1.samples.z + id_5);
    uint _e187 = v_1.size.z;
    uint x_3 = (sample_ - _e187 * (sample_ / _e187));
    uint y_1 = (sample_ / v_1.size.z);
    half_size = vec2((0.5 / float(v_1.samples.x)));
    uint stride = v_1.size.w;
    if ((stride > 1u)) {
        half_size = (vec2(float(min(stride, (v_1.size.x - (x_3 * stride)))), float(min(stride, (v_1.size.y - (y_1 * stride))))) * 0.5);
    }
    float _e218 = depth;
    float _e237 = half_size.x;
    float _e244 = half_size.y;
    Point point = Point(vec4(at, _e218), vec4(normalize((((t * m.x) + (b_1 * m.y)) + (n_1 * m.z))), min(float(v_1.samples.y), finest)), vec4((s.by_x.xyz * _e237), 0.0), vec4((s.by_y.xyz * _e244), 0.0), vec4(s.by_x.w, s.by_y.w, s.position.w, 0.0));
    bool _e258 = finite4_(point.position);
    if (!(!(_e258))) {
        bool _e264 = finite4_(point.normal);
        local_24 = !(_e264);
    } else {
        local_24 = true;
    }
    bool _e267 = local_24;
    if (!(_e267)) {
        bool _e272 = finite4_(point.half_x);
        local_25 = !(_e272);
    } else {
        local_25 = true;
    }
    bool _e275 = local_25;
    if (!(_e275)) {
        bool _e280 = finite4_(point.half_y);
        local_26 = !(_e280);
    } else {
        local_26 = true;
    }
    bool _e283 = local_26;
    if (_e283) {
        Point _e284 = no_point();
        return _e284;
    }
    return point;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    View view = b_view;
    if ((id.x >= view.samples.w)) {
        return;
    }
    Surface _e13 = b_surfaces[id.x];
    Point _e15 = place(_e13, view, id.x);
    b_points[id.x] = _e15;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Resolve {
    uvec4 pixels;
    uvec4 rows;
};
struct Pixel {
    vec4 color;
    vec4 range;
    uvec4 masks;
};
struct Sample {
    vec4 base;
    vec4 candidate;
    vec4 depths;
    uvec4 owners;
    uvec4 sites;
};
layout(std430, binding = 0) readonly buffer Block0 { Sample b_samples[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { Pixel b_pixels[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Resolve b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uint pixel_at(Resolve p, uint i) {
    uint count = p.pixels.x;
    uint lanes_1 = p.pixels.y;
    uint first = p.pixels.z;
    uint width = p.pixels.w;
    uint height = p.rows.y;
    if ((((((((lanes_1 != 1u) && (lanes_1 != 4u)) && (lanes_1 != 16u)) || (width == 0u)) || (width > 16384u)) || (height == 0u)) || (height > 16384u))) {
        return 4294967295u;
    }
    if (((((p.rows.z != 0u) || (p.rows.w != 0u)) || (count == 0u)) || (count > (65536u / lanes_1)))) {
        return 4294967295u;
    }
    uint extent = (width * height);
    if ((first >= extent)) {
        return 4294967295u;
    }
    uint row = p.rows.x;
    if ((row == 0u)) {
        if ((count > (extent - first))) {
            return 4294967295u;
        }
        return (first + i);
    }
    if (((((row > 32u) || ((count - row * (count / row)) != 0u)) || (((first - width * (first / width)) + row) > width)) || (((first / width) + (count / row)) > height))) {
        return 4294967295u;
    }
    return ((first + ((i / row) * width)) + (i - row * (i / row)));
}

)"),
NEMI_COMPUTE_GLSL(R"(Pixel no_pixel() {
    return Pixel(vec4(0.0), vec4(0.0), uvec4(0u));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_color(vec4 c) {
    bool _e1 = finite4_(c);
    return ((((_e1 && (min(c.x, min(c.y, c.z)) >= 0.0)) && (max(c.x, max(c.y, c.z)) <= 65504.0)) && (c.w >= 0.0)) && (c.w <= 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_depth(float d_1) {
    bool _e1 = finite(d_1);
    return ((_e1 && (d_1 >= 0.0)) && (d_1 <= 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    vec4 color = vec4(0.0);
    float nearest = 1.0;
    float farthest = 0.0;
    float covered_part = 0.0;
    float chosen_part = 0.0;
    uint chosen_mask = 0u;
    uint covered_mask = 0u;
    uint flags = 5u;
    uint lane = 0u;
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    Resolve params = b_params;
    uint i_1 = id_1.x;
    if ((i_1 >= params.pixels.x)) {
        return;
    }
    uint _e7 = pixel_at(params, i_1);
    if ((_e7 == 4294967295u)) {
        Pixel _e12 = no_pixel();
        b_pixels[i_1] = _e12;
        return;
    }
    uint lane_end1_ = params.pixels.y;
    uint rate = ((lane_end1_ == 16u) ? 4u : ((lane_end1_ == 4u) ? 2u : 1u));
    uint width_1 = params.pixels.w;
    float weight = (1.0 / float(lane_end1_));
    uvec4 first_owner = b_samples[(i_1 * lane_end1_)].owners;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e237 = lane;
            lane = (_e237 + 1u);
        }
        loop_init = false;
        uint _e53 = lane;
        if ((_e53 < lane_end1_)) {
        } else {
            break;
        }
        {
            uint _e57 = lane;
            Sample s_2 = b_samples[((i_1 * lane_end1_) + _e57)];
            uint _e63 = lane;
            uint _e71 = lane;
            uint site_1 = ((((((_e7 / width_1) * rate) + (_e63 / rate)) * (width_1 * rate)) + ((_e7 - width_1 * (_e7 / width_1)) * rate)) + (_e71 - rate * (_e71 / rate)));
            bool covered = ((s_2.owners.x != 0u) || (s_2.owners.y != 0u));
            bool whole_1 = ((((((s_2.sites.z & 2u) != 0u) && ((s_2.sites.z & 4294967292u) == 0u)) && (s_2.sites.w == 0u)) && (s_2.sites.x == site_1)) && (covered || ((s_2.sites.z & 1u) == 0u)));
            if (!((!(whole_1) || (s_2.depths.z != 1.0)))) {
                bool _e123 = is_color(s_2.base);
                local = !(_e123);
            } else {
                local = true;
            }
            bool _e126 = local;
            if (!(_e126)) {
                bool _e132 = is_depth(s_2.depths.x);
                local_1 = !(_e132);
            } else {
                local_1 = true;
            }
            bool _e135 = local_1;
            if ((_e135 || (!(covered) && (s_2.depths.x != 1.0)))) {
                Pixel _e145 = no_pixel();
                b_pixels[i_1] = _e145;
                return;
            }
            if ((((((covered && ((s_2.sites.z & 1u) != 0u)) && (s_2.sites.y == site_1)) && (s_2.owners.x == s_2.owners.z)) && (s_2.owners.y == s_2.owners.w)) && (s_2.depths.w == 1.0))) {
                bool _e177 = is_color(s_2.candidate);
                local_2 = _e177;
            } else {
                local_2 = false;
            }
            bool _e179 = local_2;
            if (_e179) {
                bool _e184 = is_depth(s_2.depths.y);
                local_3 = _e184;
            } else {
                local_3 = false;
            }
            bool _e186 = local_3;
            bool chosen = (_e186 && (s_2.depths.y <= s_2.depths.x));
            if (chosen) {
                uint _e193 = chosen_mask;
                uint _e195 = lane;
                chosen_mask = (_e193 | (1u << uint(_e195)));
                float _e199 = chosen_part;
                chosen_part = (_e199 + weight);
            }
            if (covered) {
                uint _e201 = covered_mask;
                uint _e203 = lane;
                covered_mask = (_e201 | (1u << uint(_e203)));
                float _e207 = covered_part;
                covered_part = (_e207 + weight);
            }
            if (((s_2.owners.x != first_owner.x) || (s_2.owners.y != first_owner.y))) {
                uint _e218 = flags;
                flags = (_e218 & 3u);
            }
            vec4 _e221 = color;
            color = (_e221 + ((chosen ? s_2.candidate : s_2.base) * weight));
            float depth_2 = (chosen ? s_2.depths.y : s_2.depths.x);
            float _e232 = nearest;
            nearest = min(_e232, depth_2);
            float _e234 = farthest;
            farthest = max(_e234, depth_2);
        }
    }
    float _e239 = nearest;
    float _e240 = farthest;
    if ((_e239 == _e240)) {
        uint _e242 = flags;
        flags = (_e242 | 2u);
    }
    vec4 _e247 = color;
    float _e248 = nearest;
    float _e249 = farthest;
    float _e250 = covered_part;
    float _e251 = chosen_part;
    uint _e253 = chosen_mask;
    uint _e254 = covered_mask;
    uint _e255 = flags;
    b_pixels[i_1] = Pixel(_e247, vec4(_e248, _e249, _e250, _e251), uvec4(_e253, _e254, _e255, lane_end1_));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Sample {
    vec4 base;
    vec4 candidate;
    vec4 depths;
    uvec4 owners;
    uvec4 sites;
};
struct Tile {
    uvec4 view;
    uvec4 tile;
};
layout(binding = 4) uniform highp sampler2D t_base_color;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 5) uniform highp sampler2D t_base_meta;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 6) uniform highp sampler2D t_candidate_color;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 7) uniform highp sampler2D t_candidate_meta;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) buffer Block0 { Sample b_samples[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Tile b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool half_word(float x_1) {
    bool _e1 = finite(x_1);
    return (((_e1 && (x_1 >= 0.0)) && (x_1 <= 65535.0)) && (floor(x_1) == x_1));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool has_owner(vec4 meta) {
    bool local_27 = false;
    bool _e2 = half_word(meta.y);
    if (_e2) {
        bool _e6 = half_word(meta.z);
        local_27 = _e6;
    } else {
        local_27 = false;
    }
    bool _e8 = local_27;
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint owner(vec4 meta_1) {
    return (uint(meta_1.y) | (uint(meta_1.z) << 16u));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    Sample out_ = Sample(vec4(0.0), vec4(0.0), vec4(0.0), uvec4(0u), uvec4(0u));
    bool local_4 = false;
    bool local_5 = false;
    bool local_6 = false;
    bool whole = false;
    uint number = 0u;
    bool local_7 = false;
    bool local_8 = false;
    bool local_9 = false;
    Tile params = b_params;
    uint i_1 = id_2.x;
    uvec4 p_1 = params.tile;
    uint rate = p_1.z;
    uint lanes_2 = (rate * rate);
    if ((i_1 >= ((p_1.x * p_1.y) * lanes_2))) {
        return;
    }
    uint pixel_1 = (i_1 / lanes_2);
    uint lane_1 = (i_1 - lanes_2 * (i_1 / lanes_2));
    uint _e14 = p_1.x;
    uint x_5 = (((pixel_1 - _e14 * (pixel_1 / _e14)) * rate) + (lane_1 - rate * (lane_1 / rate)));
    uint y_3 = (((pixel_1 / p_1.x) * rate) + (lane_1 / rate));
    ivec2 at_1 = ivec2(int(x_5), int(((p_1.w != 0u) ? y_3 : (((p_1.y * rate) - 1u) - y_3))));
    uint site_1 = (((((params.view.w * rate) + y_3) * (params.view.x * rate)) + (params.view.z * rate)) + x_5);
    vec4 color_1 = texelFetch(t_base_color, at_1, 0);
    vec4 meta_3 = texelFetch(t_base_meta, at_1, 0);
    if (((meta_3.w == 1.0) || (meta_3.w == 2.0))) {
        bool _e76 = has_owner(meta_3);
        local_4 = _e76;
    } else {
        local_4 = false;
    }
    bool _e78 = local_4;
    if (_e78) {
        bool _e82 = is_depth(meta_3.x);
        local_5 = _e82;
    } else {
        local_5 = false;
    }
    bool _e84 = local_5;
    if (_e84) {
        bool _e87 = is_color(color_1);
        local_6 = _e87;
    } else {
        local_6 = false;
    }
    bool _e89 = local_6;
    whole = _e89;
    bool _e93 = whole;
    if (_e93) {
        uint _e94 = owner(meta_3);
        number = _e94;
        uint _e95 = number;
        whole = ((_e95 != 0u) || ((meta_3.w == 1.0) && (meta_3.x == 1.0)));
    }
    bool _e106 = whole;
    if (_e106) {
        out_.base = color_1;
        out_.depths = vec4(meta_3.x, 0.0, 1.0, 0.0);
        uint _e115 = number;
        out_.owners = uvec4(_e115, 0u, 0u, 0u);
        out_.sites = uvec4(site_1, 0u, ((meta_3.w == 2.0) ? 3u : 2u), 0u);
        vec4 color2_ = texelFetch(t_candidate_color, at_1, 0);
        vec4 meta2_ = texelFetch(t_candidate_meta, at_1, 0);
        if ((meta2_.w == 1.0)) {
            bool _e141 = has_owner(meta2_);
            local_7 = _e141;
        } else {
            local_7 = false;
        }
        bool _e143 = local_7;
        if (_e143) {
            bool _e147 = is_depth(meta2_.x);
            local_8 = _e147;
        } else {
            local_8 = false;
        }
        bool _e149 = local_8;
        if (_e149) {
            bool _e152 = is_color(color2_);
            local_9 = _e152;
        } else {
            local_9 = false;
        }
        bool _e154 = local_9;
        if (_e154) {
            uint _e155 = owner(meta2_);
            if ((_e155 != 0u)) {
                out_.candidate = color2_;
                out_.depths = vec4(meta_3.x, meta2_.x, 1.0, 1.0);
                uint _e166 = number;
                out_.owners = uvec4(_e166, 0u, _e155, 0u);
                uint _e173 = out_.sites.z;
                out_.sites = uvec4(site_1, site_1, _e173, 0u);
            }
        }
    }
    Sample _e178 = out_;
    b_samples[i_1] = _e178;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Pixel {
    vec4 color;
    vec4 range;
    uvec4 masks;
};
struct Sample {
    vec4 base;
    vec4 candidate;
    vec4 depths;
    uvec4 owners;
    uvec4 sites;
};
struct Tile {
    uvec4 view;
    uvec4 tile;
};
layout(binding = 0,rgba16f) writeonly uniform highp image2D t_scene;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_scene_meta;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 5) uniform highp sampler2D t_scene_depth;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) readonly buffer Block0 { Sample b_samples[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) readonly buffer Block1 { Pixel b_pixels[]; };

)"),
NEMI_COMPUTE_GLSL(R"(bool same_size(ivec2 a, uint x_2, uint y) {
    return ((a.x == int(x_2)) && (a.y == int(y)));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool same_depth(float a_1, float b) {
    bool local_28 = false;
    bool _e2 = is_depth(a_1);
    if (!(!(_e2))) {
        bool _e7 = is_depth(b);
        local_28 = !(_e7);
    } else {
        local_28 = true;
    }
    bool _e10 = local_28;
    if (((_e10 || (a_1 >= 1.0)) || (b >= 1.0))) {
        return false;
    }
    uint x_4 = ((a_1 == 0.0) ? 0u : floatBitsToUint(a_1));
    uint y_2 = ((b == 0.0) ? 0u : floatBitsToUint(b));
    return ((max(x_4, y_2) - min(x_4, y_2)) <= 4u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool may_replace(Pixel r, Sample s_1, vec4 meta_2, float depth_1, uint lanes, uint site) {
    bool local_29 = false;
    bool local_30 = false;
    bool local_31 = false;
    bool local_32 = false;
    bool local_33 = false;
    bool local_34 = false;
    uint full = ((1u << uint(lanes)) - 1u);
    if (!(((((((r.masks.w != lanes) || (r.masks.y != full)) || (r.masks.x == 0u)) || (r.masks.x > full)) || ((r.masks.z & 5u) != 5u)) || (r.masks.z > 7u)))) {
        bool _e43 = is_color(r.color);
        local_29 = !(_e43);
    } else {
        local_29 = true;
    }
    bool _e46 = local_29;
    if (_e46) {
        return false;
    }
    if (!((s_1.depths.z != 1.0))) {
        bool _e56 = is_color(s_1.base);
        local_30 = !(_e56);
    } else {
        local_30 = true;
    }
    bool _e59 = local_30;
    if (!(_e59)) {
        bool _e65 = is_depth(s_1.depths.x);
        local_31 = !(_e65);
    } else {
        local_31 = true;
    }
    bool _e68 = local_31;
    if ((((_e68 || ((s_1.sites.z & 2u) == 0u)) || (s_1.sites.z > 3u)) || (s_1.sites.w != 0u))) {
        return false;
    }
    if ((((s_1.sites.x != site) || (s_1.owners.x == 0u)) || (s_1.owners.y != 0u))) {
        return false;
    }
    if ((meta_2.w == 2.0)) {
        bool _e107 = same_depth(meta_2.x, depth_1);
        local_32 = _e107;
    } else {
        local_32 = false;
    }
    bool _e109 = local_32;
    if (_e109) {
        bool _e112 = has_owner(meta_2);
        local_33 = _e112;
    } else {
        local_33 = false;
    }
    bool _e114 = local_33;
    if (_e114) {
        uint _e117 = owner(meta_2);
        local_34 = (_e117 == s_1.owners.x);
    } else {
        local_34 = false;
    }
    bool _e122 = local_34;
    return _e122;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    bool local_10 = false;
    ivec2 meta_at = ivec2(0);
    Tile params = b_params;
    uint i_1 = id_3.x;
    uvec4 v_2 = params.view;
    uvec4 p_1 = params.tile;
    uint rate = p_1.z;
    if ((((((((((v_2.x == 0u) || (v_2.y == 0u)) || (v_2.x > 16384u)) || (v_2.y > 16384u)) || ((rate != 2u) && (rate != 4u))) || (p_1.x == 0u)) || (p_1.x > 32u)) || (p_1.y == 0u)) || (p_1.y > 32u))) {
        return;
    }
    if (((((((v_2.z >= v_2.x) || (v_2.w >= v_2.y)) || (p_1.x > (v_2.x - v_2.z))) || (p_1.y > (v_2.y - v_2.w))) || (p_1.w > 7u)) || (i_1 >= (p_1.x * p_1.y)))) {
        return;
    }
    bool local_35 = ((p_1.w & 2u) != 0u);
    bool _e82 = same_size(ivec2(uvec2(textureSize(t_scene_depth, 0).xy)), v_2.x, v_2.y);
    if (!(!(_e82))) {
        bool _e96 = same_size(ivec2(uvec2(textureSize(t_scene_meta, 0).xy)), (local_35 ? p_1.x : v_2.x), (local_35 ? p_1.y : v_2.y));
        local_10 = !(_e96);
    } else {
        local_10 = true;
    }
    bool _e99 = local_10;
    if (_e99) {
        return;
    }
    uint _e100 = p_1.x;
    uvec2 in_tile = uvec2((i_1 - _e100 * (i_1 / _e100)), (i_1 / p_1.x));
    uint x_5 = (v_2.z + in_tile.x);
    uint y_3 = (v_2.w + in_tile.y);
    ivec2 at_1 = ivec2(int(x_5), int((((p_1.w & 1u) != 0u) ? y_3 : ((v_2.y - 1u) - y_3))));
    meta_at = at_1;
    if (local_35) {
        meta_at = ivec2(int(in_tile.x), int((((p_1.w & 4u) != 0u) ? in_tile.y : ((p_1.y - 1u) - in_tile.y))));
    }
    uint lanes_2 = (rate * rate);
    uint site_1 = (((y_3 * rate) * (v_2.x * rate)) + (x_5 * rate));
    Pixel pixel_1 = b_pixels[i_1];
    Sample _e154 = b_samples[(i_1 * lanes_2)];
    ivec2 _e156 = meta_at;
    vec4 _e158 = texelFetch(t_scene_meta, _e156, 0);
    vec4 _e161 = texelFetch(t_scene_depth, at_1, 0);
    bool _e163 = may_replace(pixel_1, _e154, _e158, _e161.x, lanes_2, site_1);
    if (_e163) {
        imageStore(t_scene, at_1, pixel_1.color);
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Pixel {
    vec4 color;
    vec4 range;
    uvec4 masks;
};
struct Tile {
    uvec4 view;
    uvec4 tile;
};
layout(binding = 4) uniform highp sampler2D t_scene;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) readonly buffer Block0 { Pixel b_pixels[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) buffer Block1 { Pixel b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    bool local_11 = false;
    uint d = 0u;
    Pixel pixel = Pixel(vec4(0.0), vec4(0.0), uvec4(0u));
    bool local_12 = false;
    bool local_13 = false;
    Tile params = b_params;
    uint i_1 = id_4.x;
    uvec4 v_2 = params.view;
    uvec4 p_1 = params.tile;
    uint radius = (p_1.w >> 8u);
    if (((((((((v_2.x == 0u) || (v_2.y == 0u)) || (p_1.x == 0u)) || (p_1.y == 0u)) || (p_1.x > 32u)) || (p_1.y > 32u)) || (v_2.z >= v_2.x)) || (v_2.w >= v_2.y))) {
        return;
    }
    if (!((((((p_1.x > (v_2.x - v_2.z)) || (p_1.y > (v_2.y - v_2.w))) || (i_1 >= (p_1.x * p_1.y))) || (radius == 0u)) || (radius > 8u)))) {
        bool _e70 = same_size(ivec2(uvec2(textureSize(t_scene, 0).xy)), v_2.x, v_2.y);
        local_11 = !(_e70);
    } else {
        local_11 = true;
    }
    bool _e73 = local_11;
    if (_e73) {
        return;
    }
    uint _e74 = p_1.x;
    uint x_5 = (i_1 - _e74 * (i_1 / _e74));
    uint y_3 = (i_1 / p_1.x);
    d = radius;
    if ((v_2.z != 0u)) {
        uint _e82 = d;
        d = min(_e82, x_5);
    }
    if ((v_2.w != 0u)) {
        uint _e87 = d;
        d = min(_e87, y_3);
    }
    if ((p_1.x < (v_2.x - v_2.z))) {
        uint _e94 = d;
        d = min(_e94, ((p_1.x - 1u) - x_5));
    }
    if ((p_1.y < (v_2.y - v_2.w))) {
        uint _e105 = d;
        d = min(_e105, ((p_1.y - 1u) - y_3));
    }
    Pixel _e113 = b_pixels[i_1];
    pixel = _e113;
    uint _e115 = d;
    if ((_e115 < radius)) {
        uint row_1 = (v_2.w + y_3);
        vec4 below = texelFetch(t_scene, ivec2(int((v_2.z + x_5)), int((((p_1.w & 1u) != 0u) ? row_1 : ((v_2.y - 1u) - row_1)))), 0);
        uint _e137 = d;
        if (!((_e137 == 0u))) {
            vec4 _e144 = pixel.color;
            bool _e145 = is_color(_e144);
            local_12 = !(_e145);
        } else {
            local_12 = true;
        }
        bool _e148 = local_12;
        if (!(_e148)) {
            bool _e152 = is_color(below);
            local_13 = !(_e152);
        } else {
            local_13 = true;
        }
        bool _e155 = local_13;
        if (_e155) {
            uint _e159 = pixel.masks.x;
            uint _e162 = pixel.masks.y;
            uint _e166 = pixel.masks.w;
            pixel.masks = uvec4(_e159, _e162, 0u, _e166);
        } else {
            uint _e168 = d;
            float t_1 = (float(_e168) / float(radius));
            vec4 _e174 = pixel.color;
            pixel.color = mix(below, _e174, ((t_1 * t_1) * (3.0 - (2.0 * t_1))));
        }
    }
    Pixel _e184 = pixel;
    b_out[i_1] = _e184;
    return;
}

)")};

inline Kernel evaluate() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}), 2};
}

inline Kernel resolve() {
    return {joined(kMetal, {0, 10, 11, 12, 13, 14, 4, 5, 15, 16, 17}),
            joined(kGlsl, {0, 10, 11, 12, 4, 5, 13, 14, 15, 16, 17}), 2};
}

inline Kernel capture() {
    return {joined(kMetal, {0, 12, 18, 4, 19, 20, 16, 5, 15, 21, 22}),
            joined(kGlsl, {18, 19, 20, 21, 22, 23, 24, 4, 5, 15, 16, 25, 26, 27, 28}), 1, 64, 1, 0, 4};
}

inline Kernel compose() {
    return {joined(kMetal, {0, 11, 12, 18, 23, 4, 5, 15, 16, 24, 19, 20, 21, 25, 26}),
            joined(kGlsl, {18, 29, 30, 31, 32, 33, 24, 4, 5, 15, 16, 25, 26, 27, 34, 35, 36, 37}), 2, 64, 1, 1, 2};
}

inline Kernel feather() {
    return {joined(kMetal, {0, 11, 18, 23, 4, 5, 15, 27}),
            joined(kGlsl, {18, 38, 39, 40, 24, 4, 5, 15, 34, 41}), 2, 64, 1, 0, 1};
}

} // namespace nemi::compute::macro_screen
