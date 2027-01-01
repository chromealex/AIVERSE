// Made by tools/fledge/shaders.py from luma_direct.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::luma_direct {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S2_Node {
    float4 low;
    float4 high;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(struct Light {
    float4 place;
    float4 colour;
    float4 way;
    float4 settings;
    uint4 what;
};

)"),
NEMI_MSL_SOURCE(R"(struct Surface {
    float3 at;
    float3 normal;
    float3 eye;
    float3 base;
    float metallic;
    float rough;
    float print;
};

)"),
NEMI_MSL_SOURCE(R"(struct Aim {
    float3 point;
    uint seed;
};

)"),
NEMI_MSL_SOURCE(R"(struct S2_Triangle {
    float4 a;
    float4 b;
    float4 c;
    float4 albedo;
};

)"),
NEMI_MSL_SOURCE(R"(struct S3_Screen {
    float4x4 inverse;
    float4 eye;
    float4 size_;
    float4 origin;
    float4 cell;
    uint4 dims;
    uint4 limits;
    uint4 control;
    float4x4 before;
    float4 before_eye;
    uint4 sizes;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 texture_uv(float2 uv, bool flipped) {
    return float2(uv.x, select(uv.y, 1.0f - uv.y, flipped));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float depth_at(texture2d<float> depth, sampler nearest_clamp, float2 uv, bool flipped) {
    return depth.sample(nearest_clamp, clamp(texture_uv(uv, flipped), float2(0.0f), float2(1.0f)), level(0.0f)).x;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 world_at(float4x4 inverse, float2 uv, float depth, bool from_zero) {
    float4 h = inverse * float4(uv * 2.0f - float2(1.0f), select(depth * 2.0f - 1.0f, depth, from_zero), 1.0f);
    return h.xyz / max(abs(h.w), 1e-8f) * select(1.0f, -1.0f, h.w < 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 facing(float3 n, float3 eye) {
    float square = dot(n, n);
    if (square < 1e-10f) {
        return float3(0.0f, 1.0f, 0.0f);
    }
    float3 unit_var = n / sqrt(square);
    return select(unit_var, -unit_var, dot(unit_var, eye) < 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint next(uint seed) {
    uint x = seed;
    x = x ^ (x << 13);
    x = x ^ (x >> 17);
    return x ^ (x << 5);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float unit(uint seed) {
    return float(seed) * (1.0f / 4294967300.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 luma_point(float4 place, float4 way, uint kind, float3 from) {
    if (kind != 3u) {
        return place.xyz;
    }
    return place.xyz + way.xyz * clamp(dot(from - place.xyz, way.xyz), -way.w, way.w);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float luma_size(float4 settings, uint kind) {
    return select(0.0f, settings.w, kind >= 2u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 luma_arriving(float4 place, float4 colour, float4 way, float4 settings, uint kind, float3 at, float3 normal) {
    float3 to = luma_point(place, way, kind, at) - at;
    float square = dot(to, to);
    float reach = place.w;
    if (((square <= 0.0001f) || (square >= reach * reach)) || (colour.w <= 0.0f)) {
        return float3(0.0f);
    }
    float3 l = to / sqrt(square);
    float size_ = luma_size(settings, kind);
    float d2 = max(square, size_ * size_);
    float facing_var = max(0.0f, dot(normal, l));
    if (facing_var == 0.0f) {
        return float3(0.0f);
    }
    float angular = float(1.0f);
    if (kind == 1u) {
        float cone = dot(way.xyz, -l);
        if (cone <= way.w) {
            return float3(0.0f);
        }
        if (settings.x > way.w) {
            angular = clamp((cone - way.w) / (settings.x - way.w), 0.0f, 1.0f);
        }
    }
    float left = 1.0f - d2 / (reach * reach);
    return colour.xyz * (colour.w * facing_var * angular * (left * left / (1.0f + d2)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 light_of(Light l, Surface s) {
    return luma_arriving(l.place, l.colour, l.way, l.settings, l.what.z, s.at, s.normal);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float bright(float3 c) {
    return max(0.0f, dot(c, float3(0.2126f, 0.7152f, 0.0722f)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 target_of(Light l, float3 from, float3 u) {
    float3 c = luma_point(l.place, l.way, l.what.z, from);
    if (l.what.z == 3u) {
        c = l.place.xyz + l.way.xyz * ((u.x * 2.0f - 1.0f) * l.way.w);
    }
    float size_ = luma_size(l.settings, l.what.z);
    if (size_ > 0.0f) {
        float z = u.y * 2.0f - 1.0f;
        float a = u.z * 6.2831855f;
        float r = sqrt(max(0.0f, 1.0f - z * z)) * size_;
        c = c + float3(r * cos(a), z * size_, r * sin(a));
    }
    return c;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Aim random_target(Light l, float3 from, uint seed) {
    uint s = seed;
    float3 u = float3(0.0f);
    if (l.what.z == 3u) {
        s = next(s);
        u.x = unit(s);
    }
    if (luma_size(l.settings, l.what.z) > 0.0f) {
        s = next(s);
        u.y = unit(s);
        s = next(s);
        u.z = unit(s);
    }
    return Aim{target_of(l, from, u), s};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint head_of(uint count) {
    return count;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool crosses(float3 from, float3 way, float3 low, float3 high, float far) {
    if (((low.x > high.x) || (low.y > high.y)) || (low.z > high.z)) {
        return false;
    }
    float entry = 0.0f;
    float leave = far;
    for (int axis = 0, axis_end1 = 3; axis < axis_end1; axis++) {
        float q = from[axis];
        float v = way[axis];
        if (abs(v) < 1e-10f) {
            if ((q < low[axis]) || (q > high[axis])) {
                return false;
            }
            continue;
        }
        float a = (low[axis] - q) / v;
        float b = (high[axis] - q) / v;
        entry = max(entry, min(a, b));
        leave = min(leave, max(a, b));
        if (entry > leave) {
            return false;
        }
    }
    return true;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float half_shadow(S3_Screen params, int2 at, float far, texture2d<float> half_) {
    int2 size_ = int2(int(half_.get_width()), int(half_.get_height()));
    float2 h = (float2(float(at.x), float(at.y)) - float2(float(params.control.y & 1u), float((params.control.y >> 1) & 1u))) * 0.5f;
    float2 low = floor(h);
    float2 f = h - low;
    float sum = 0.0f;
    float weight = 0.0f;
    for (int k = 0, k_end2 = 16; k < k_end2; k++) {
        int2 o = int2((k % 4) - 1, k / 4 - 1);
        float4 s = half_.read(uint2(int2(clamp(int(low.x) + o.x, 0, size_.x - 1), clamp(int(low.y) + o.y, 0, size_.y - 1))));
        float w = max(0.0f, 1.5f - abs(float(o.x) - f.x)) * max(0.0f, 1.5f - abs(float(o.y) - f.y)) + 0.001f;
        if ((s.x >= 0.0f) && (abs(s.y - far) < 0.02f * far + 0.02f)) {
            sum += s.x * w;
            weight += w;
        }
    }
    if (weight > 0.05f) {
        return sum / weight;
    }
    return -1.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool within(float2 uv) {
    return (((uv.x >= 0.0f) && (uv.y >= 0.0f)) && (uv.x < 1.0f)) && (uv.y < 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool real(float x) {
    return (as_type<uint>(x) & 2147483647u) <= 2139095039u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float trace_buf0(const device S2_Node* nodes, const device S2_Triangle* triangles, uint count, float3 from, float3 way, float limit, float2 cone, bool any_) {
    float best = limit;
    if (count == 0u) {
        return best;
    }
    uint head = head_of(count);
    float padding = 0.0f;
    uint stack[64];
    for (int i_3 = 0; i_3 < 64; i_3++) { stack[i_3] = uint(0); }
    int depth = 1;
    while (depth > 0) {
        depth -= 1;
        uint i = stack[depth];
        if (i >= count) {
            continue;
        }
        if (!crosses(from, way, nodes[i].low.xyz, nodes[i].high.xyz, best + padding)) {
            continue;
        }
        uint4 info = nodes[i].info;
        if (info.w == 0u) {
            bool two = (~info.y) != 0u;
            if (depth + select(1, 2, two) <= 64) {
                if (two) {
                    stack[depth] = info.y;
                    depth += 1;
                }
                stack[depth] = info.x;
                depth += 1;
            }
            continue;
        }
        for (uint j = info.z, j_end4 = (info.z + info.w); j < j_end4; j++) {
            float3 corner = triangles[j].a.xyz;
            float3 e1 = triangles[j].b.xyz - corner;
            float3 e2 = triangles[j].c.xyz - corner;
            float3 p = cross(way, e2);
            float det = dot(e1, p);
            if (abs(det) < 1e-10f) {
                continue;
            }
            float inverse = 1.0f / det;
            float3 s = from - corner;
            float u = dot(s, p) * inverse;
            if ((u < (-5e-7f)) || (u > 1.0000005f)) {
                continue;
            }
            float3 q = cross(s, e1);
            float v = dot(way, q) * inverse;
            if ((v < (-5e-7f)) || (u + v > 1.0000005f)) {
                continue;
            }
            float hit = dot(e2, q) * inverse;
            if (!((hit > 0.001f) && (hit < best + padding))) {
                continue;
            }
            if ((hit > 0.001f) && (hit < best)) {
                best = hit;
                if (any_) {
                    return best;
                }
            }
        }
    }
    return best;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool seen_buf1(const device uint* words, const device S2_Triangle* triangles, const device S2_Node* nodes, S3_Screen params, Light l, Surface s, float3 target_) {
    float3 from = s.at + s.normal * 0.02f;
    float3 way = target_ - from;
    float far = length(way);
    if (far <= 0.05f) {
        return true;
    }
    float limit = far - 0.03f;
    return trace_buf0(nodes, triangles, params.control.x, from, way / far, limit, float2(s.print, luma_size(l.settings, l.what.z)), true) >= limit;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool usable_buf2(const device S2_Node* nodes, uint count, uint2 sizes) {
    return true;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> result [[texture(0)]], texture2d<float> depth [[texture(1)]], texture2d<float> colours [[texture(2)]], texture2d<float> normals [[texture(3)]], texture2d<float> own_depth [[texture(4)]], texture2d<float> half_ [[texture(5)]], texture2d<float> atlas [[texture(6)]], texture2d_array<float> table [[texture(7)]], const device Light* lights [[buffer(0)]], const device uint* words [[buffer(1)]], const device S2_Triangle* triangles [[buffer(2)]], const device S2_Node* nodes [[buffer(3)]], constant S3_Screen& params [[buffer(8)]]) {
    constexpr sampler nearest_clamp(filter::nearest, mip_filter::nearest, address::clamp_to_edge);
    uint i = id.x;
    if (i >= params.limits.z) {
        return;
    }
    int2 out = int2(int(i % params.control.z), int(i / params.control.z));
    float4 nothing = float4(0.0f);
    if (!usable_buf2(nodes, params.control.x, params.sizes.xy)) {
        result.write(nothing, uint2(out));
        return;
    }
    uint mode = select(uint(0), params.limits.y, params.limits.w == 0u);
    int2 pixel = out;
    if (mode == 1u) {
        pixel = int2(min(out.x * 2 + int(params.control.y & 1u), int(params.size_.x) - 1), min(out.y * 2 + int((params.control.y >> 1) & 1u), int(params.size_.y) - 1));
    }
    float2 uv = (float2(float(pixel.x), float(pixel.y)) + float2(0.5f)) / params.size_.xy;
    bool flipped = params.eye.w > 0.5f;
    bool from_zero = params.control.w != 0u;
    float d = depth_at(depth, nearest_clamp, uv, flipped);
    if ((d >= 0.99999f) || (d <= 0.0f)) {
        result.write(nothing, uint2(out));
        return;
    }
    float4 dark = float4(0.0f, 0.0f, 0.0f, d);
    if (params.limits.x == 0u) {
        result.write(dark, uint2(out));
        return;
    }
    Surface s = Surface{world_at(params.inverse, uv, d, from_zero), float3(0.0f, 1.0f, 0.0f), float3(0.0f), float3(0.0f), 0.0f, 1.0f, 0.0f};
    {
        float2 dx = float2(1.0f / max(params.size_.z, 1.0f), 0.0f);
        float2 dy = float2(0.0f, 1.0f / max(params.size_.w, 1.0f));
        float3 right = world_at(params.inverse, clamp(uv + dx, float2(0.0f), float2(1.0f)), depth_at(depth, nearest_clamp, uv + dx, flipped), from_zero) - s.at;
        float3 up = world_at(params.inverse, clamp(uv + dy, float2(0.0f), float2(1.0f)), depth_at(depth, nearest_clamp, uv + dy, flipped), from_zero) - s.at;
        s.normal = facing(cross(right, up), params.eye.xyz - s.at);
    }
    uint cells = (params.dims.x * params.dims.y) * params.dims.z;
    float3 grid = floor((s.at - params.origin.xyz) / params.cell.xyz);
    int3 cell = int3(int(grid.x), int(grid.y), int(grid.z));
    bool every = (((((cell.x < 0) || (cell.y < 0)) || (cell.z < 0)) || (cell.x >= int(params.dims.x))) || (cell.y >= int(params.dims.y))) || (cell.z >= int(params.dims.z));
    uint first = uint(0);
    uint many = uint(0);
    if (every && (params.cell.w > 0.5f)) {
        every = false;
    } else if (!every) {
        uint e = (uint(cell.x) + (params.dims.x * (uint(cell.y) + (params.dims.y * uint(cell.z))))) * 4u;
        first = (cells * 4u) + words[e];
        many = words[e + 1u];
        every = (words[e + 3u] & 1u) != 0u;
    }
    if (every) {
        many = params.limits.x;
    }
    bool casts = params.control.x != 0u;
    if (params.limits.w == 0u) {
        uint seed = ((i + 1u) * ((uint(1) << 31) | 506952113u)) ^ ((params.control.y + 1u) * ((uint(1) << 31) | 99338871u));
        if (seed == 0u) {
            seed = 1u;
        }
        float far = length(params.eye.xyz - s.at);
        float3 offset = float3(0.0f);
        if (mode == 1u) {
            uint h = ((uint(out.x) * 73856093u) ^ (uint(out.y) * 19349663u)) ^ ((uint(1) << 31) | 506952121u);
            if (h == 0u) {
                h = 1u;
            }
            uint a = next(h);
            uint b = next(a);
            offset = float3(unit(a), unit(b), unit(next(b)));
        }
        float3 sum = float3(0.0f);
        float3 shadowed = float3(0.0f);
        float lit = 0.0f;
        float total = 0.0f;
        for (int turn = 0, turn_end5 = 2; turn < turn_end5; turn++) {
            for (uint j = uint(0), j_end6 = many; j < j_end6; j++) {
                uint n = j;
                if (!every) {
                    n = words[first + j];
                }
                if (n >= params.limits.x) {
                    continue;
                }
                Light l = lights[n];
                bool shadow = l.settings.z > 0.5f;
                if ((!shadow) && ((mode == 1u) || (turn == 1))) {
                    continue;
                }
                float3 c = light_of(l, s);
                if (!(max(c.x, max(c.y, c.z)) > 0.0f)) {
                    continue;
                }
                float w = bright(c);
                if (mode == 1u) {
                    total += w;
                }
                if (shadow && casts) {
                    if ((mode == 2u) && (turn == 0)) {
                        shadowed = shadowed + c;
                        continue;
                    }
                    float3 from = s.at + s.normal * 0.02f;
                    Aim aim = Aim{luma_point(l.place, l.way, l.what.z, from), seed};
                    if (mode == 1u) {
                        aim.point = target_of(l, from, fract(offset + fract(float3(0.5f) + float3(0.8191725f, 0.67104363f, 0.5497005f) * float((params.control.y & 1023u) + (n * 7u)))));
                    } else {
                        aim = random_target(l, from, seed);
                        seed = aim.seed;
                    }
                    if (!seen_buf1(words, triangles, nodes, params, l, s, aim.point)) {
                        continue;
                    }
                }
                lit += w;
                sum = sum + c;
            }
            if (((turn == 1) || (mode != 2u)) || (!(max(shadowed.x, max(shadowed.y, shadowed.z)) > 0.0f))) {
                break;
            }
            float share = half_shadow(params, pixel, far, half_);
            if (share >= 0.0f) {
                sum = sum + shadowed * share;
                break;
            }
        }
        if (mode == 1u) {
            float share = -1.0f;
            if (total > 0.0f) {
                share = lit / total;
            }
            float4 c = params.before * float4(s.at, 1.0f);
            if (((share >= 0.0f) && (params.before_eye.w > 0.5f)) && (c.w > 1e-5f)) {
                float2 at = c.xy / c.w * 0.5f + float2(0.5f);
                if (((at.x > 0.0f) && (at.y > 0.0f)) && within(at)) {
                    int2 size_ = int2(int(half_.get_width()), int(half_.get_height()));
                    float4 h = half_.read(uint2(int2(min(int(at.x * params.size_.x * 0.5f), size_.x - 1), min(int(at.y * params.size_.y * 0.5f), size_.y - 1))));
                    float there = length(s.at - params.before_eye.xyz);
                    if ((h.x >= 0.0f) && (abs(h.y - there) < 0.02f * there + 0.02f)) {
                        share = mix(h.x, share, 0.15f);
                    }
                }
            }
            result.write(float4(share, far, 0.0f, 0.0f), uint2(out));
            return;
        }
        result.write(float4(clamp(sum, float3(0.0f), float3(65504.0f)), d), uint2(out));
        return;
    }
    float total = 0.0f;
    for (uint j = uint(0), j_end7 = many; j < j_end7; j++) {
        uint n = j;
        if (!every) {
            n = words[first + j];
        }
        if (n >= params.limits.x) {
            continue;
        }
        total += bright(light_of(lights[n], s)) * lights[n].settings.y;
    }
    if ((!(total > 0.0f)) || (!real(total))) {
        result.write(dark, uint2(out));
        return;
    }
    uint seed = ((i + 1u) * 747796405u) ^ ((params.control.y + 1u) * ((uint(1) << 31) | 743852805u));
    if (seed == 0u) {
        seed = 1u;
    }
    float3 sum = float3(0.0f);
    for (uint k = uint(0), k_end8 = params.limits.w; k < k_end8; k++) {
        seed = next(seed);
        float wanted = unit(seed) * total;
        float so_far = 0.0f;
        float weight = 0.0f;
        uint picked = uint(0);
        float3 c = float3(0.0f);
        for (uint j = uint(0), j_end9 = many; j < j_end9; j++) {
            uint n = j;
            if (!every) {
                n = words[first + j];
            }
            if (n >= params.limits.x) {
                continue;
            }
            float3 there = light_of(lights[n], s);
            float w = bright(there) * lights[n].settings.y;
            if (w <= 0.0f) {
                continue;
            }
            so_far += w;
            if ((wanted < so_far) || (j == (many - 1u))) {
                weight = w;
                picked = n;
                c = there;
                break;
            }
        }
        if (weight <= 0.0f) {
            continue;
        }
        Light l = lights[picked];
        float visible = -1.0f;
        if (visible < 0.0f) {
            visible = 1.0f;
            if ((l.settings.z > 0.5f) && casts) {
                Aim aim = random_target(l, s.at + s.normal * 0.02f, seed);
                seed = aim.seed;
                if (!seen_buf1(words, triangles, nodes, params, l, s, aim.point)) {
                    visible = 0.0f;
                }
            }
        }
        sum = sum + c * (total / weight * visible);
    }
    result.write(float4(clamp(sum / float(params.limits.w), float3(0.0f), float3(65504.0f)), d), uint2(out));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool finite4(float4 v) {
    return ((((as_type<uint>(v.x) & 2147483647u) <= 2139095039u) && ((as_type<uint>(v.y) & 2147483647u) <= 2139095039u)) && ((as_type<uint>(v.z) & 2147483647u) <= 2139095039u)) && ((as_type<uint>(v.w) & 2147483647u) <= 2139095039u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 luma_arriving(float4 place, float4 colour, float4 way, float4 settings, uint kind, float3 at, float3 normal) {
    float3 to = luma_point(place, way, kind, at) - at;
    float square = dot(to, to);
    float reach = place.w;
    if (((square <= 0.0001f) || (square >= reach * reach)) || (colour.w <= 0.0f)) {
        return float3(0.0f);
    }
    float3 l = to / sqrt(square);
    float size_ = luma_size(settings, kind);
    float d2 = max(square, size_ * size_);
    float facing = max(0.0f, dot(normal, l));
    if (facing == 0.0f) {
        return float3(0.0f);
    }
    float angular = float(1.0f);
    if (kind == 1u) {
        float cone = dot(way.xyz, -l);
        if (cone <= way.w) {
            return float3(0.0f);
        }
        if (settings.x > way.w) {
            angular = clamp((cone - way.w) / (settings.x - way.w), 0.0f, 1.0f);
        }
    }
    float left = 1.0f - d2 / (reach * reach);
    return colour.xyz * (colour.w * facing * angular * (left * left / (1.0f + d2)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 luma_reflected(float4 place, float4 colour, float4 way, float4 settings, uint kind, float3 at, float3 normal, float3 eye, float3 base, float metallic, float rough) {
    float3 arriving = luma_arriving(place, colour, way, settings, kind, at, normal);
    if (((arriving.x <= 0.0f) && (arriving.y <= 0.0f)) && (arriving.z <= 0.0f)) {
        return float3(0.0f);
    }
    float3 to = luma_point(place, way, kind, at) - at;
    float square = dot(to, to);
    if (square <= 0.0001f) {
        return float3(0.0f);
    }
    float3 l = to / sqrt(square);
    float ndl = max(dot(normal, l), 0.0f);
    float ndv = max(dot(normal, eye), 0.0f);
    if ((ndl <= 1e-5f) || (ndv <= 1e-5f)) {
        return float3(0.0f);
    }
    float3 middle = eye + l;
    float middle_square = dot(middle, middle);
    if (middle_square <= 1e-8f) {
        return float3(0.0f);
    }
    float3 h = middle / sqrt(middle_square);
    float ndh = max(dot(normal, h), 0.0f);
    float vdh = max(dot(eye, h), 0.0f);
    float narrow = max(0.045f, rough);
    float alpha = clamp(narrow + luma_size(settings, kind) / sqrt(square) * 0.5f, 0.045f, 1.0f);
    float energy = narrow * narrow / (alpha * alpha);
    float a2 = alpha * alpha * alpha * alpha;
    float d = ndh * ndh * (a2 - 1.0f) + 1.0f;
    float k = (alpha + 1.0f) * (alpha + 1.0f) * 0.125f;
    float shadowing = ndl / (ndl * (1.0f - k) + k) * (ndv / (ndv * (1.0f - k) + k));
    float3 f0 = mix(float3(0.04f), base, metallic);
    float3 f = f0 + (float3(1.0f) - f0) * powr(max(1.0f - vdh, 0.0f), 5.0f);
    float3 diffuse = base * (1.0f - metallic) * (float3(1.0f) - f) * (1.0f / 3.1415927f);
    return arriving * (diffuse + f * (energy * a2 / (3.1415927f * d * d) * shadowing / max(4.0f * ndl * ndv, 1e-5f)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 light_of(Light l, Surface s) {
    {
        return luma_reflected(l.place, l.colour, l.way, l.settings, l.what.z, s.at, s.normal, s.eye, s.base, s.metallic, s.rough);
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> result [[texture(0)]], texture2d<float> depth [[texture(1)]], texture2d<float> colours [[texture(2)]], texture2d<float> normals [[texture(3)]], texture2d<float> own_depth [[texture(4)]], texture2d<float> half_ [[texture(5)]], texture2d<float> atlas [[texture(6)]], texture2d_array<float> table [[texture(7)]], const device Light* lights [[buffer(0)]], const device uint* words [[buffer(1)]], const device S2_Triangle* triangles [[buffer(2)]], const device S2_Node* nodes [[buffer(3)]], constant S3_Screen& params [[buffer(8)]]) {
    constexpr sampler nearest_clamp(filter::nearest, mip_filter::nearest, address::clamp_to_edge);
    uint i = id.x;
    if (i >= params.limits.z) {
        return;
    }
    int2 out = int2(int(i % params.control.z), int(i / params.control.z));
    float4 nothing = float4(0.0f);
    if (!usable_buf2(nodes, params.control.x, params.sizes.xy)) {
        result.write(nothing, uint2(out));
        return;
    }
    uint mode = select(uint(0), params.limits.y, params.limits.w == 0u);
    int2 pixel = out;
    if (mode == 1u) {
        pixel = int2(min(out.x * 2 + int(params.control.y & 1u), int(params.size_.x) - 1), min(out.y * 2 + int((params.control.y >> 1) & 1u), int(params.size_.y) - 1));
    }
    float2 uv = (float2(float(pixel.x), float(pixel.y)) + float2(0.5f)) / params.size_.xy;
    bool flipped = params.eye.w > 0.5f;
    bool from_zero = params.control.w != 0u;
    float d = depth_at(depth, nearest_clamp, uv, flipped);
    if ((d >= 0.99999f) || (d <= 0.0f)) {
        result.write(nothing, uint2(out));
        return;
    }
    float4 dark = float4(0.0f, 0.0f, 0.0f, d);
    if (params.limits.x == 0u) {
        result.write(dark, uint2(out));
        return;
    }
    Surface s = Surface{world_at(params.inverse, uv, d, from_zero), float3(0.0f, 1.0f, 0.0f), float3(0.0f), float3(0.0f), 0.0f, 1.0f, 0.0f};
    {
        float own = depth_at(own_depth, nearest_clamp, uv, flipped);
        float2 at = texture_uv(uv, flipped);
        float4 material = colours.sample(nearest_clamp, at, level(0.0f));
        float4 surface = normals.sample(nearest_clamp, at, level(0.0f));
        float n2 = dot(surface.xyz, surface.xyz);
        float3 eye = params.eye.xyz - s.at;
        float v2 = dot(eye, eye);
        if (((((own >= 0.99999f) || (abs(own - d) > 0.008f)) || (n2 < 0.25f)) || (!finite4(surface))) || (v2 < 1e-8f)) {
            result.write(dark, uint2(out));
            return;
        }
        s.normal = surface.xyz / sqrt(n2);
        s.eye = eye / sqrt(v2);
        s.base = clamp(material.xyz, float3(0.0f), float3(1.0f));
        s.metallic = clamp(material.w, 0.0f, 1.0f);
        s.rough = clamp(surface.w, 0.045f, 1.0f);
    }
    uint cells = (params.dims.x * params.dims.y) * params.dims.z;
    float3 grid = floor((s.at - params.origin.xyz) / params.cell.xyz);
    int3 cell = int3(int(grid.x), int(grid.y), int(grid.z));
    bool every = (((((cell.x < 0) || (cell.y < 0)) || (cell.z < 0)) || (cell.x >= int(params.dims.x))) || (cell.y >= int(params.dims.y))) || (cell.z >= int(params.dims.z));
    uint first = uint(0);
    uint many = uint(0);
    if (every && (params.cell.w > 0.5f)) {
        every = false;
    } else if (!every) {
        uint e = (uint(cell.x) + (params.dims.x * (uint(cell.y) + (params.dims.y * uint(cell.z))))) * 4u;
        first = (cells * 4u) + words[e];
        many = words[e + 1u];
        every = (words[e + 3u] & 1u) != 0u;
    }
    if (every) {
        many = params.limits.x;
    }
    bool casts = params.control.x != 0u;
    if (params.limits.w == 0u) {
        uint seed = ((i + 1u) * ((uint(1) << 31) | 506952113u)) ^ ((params.control.y + 1u) * ((uint(1) << 31) | 99338871u));
        if (seed == 0u) {
            seed = 1u;
        }
        float far = length(params.eye.xyz - s.at);
        float3 offset = float3(0.0f);
        if (mode == 1u) {
            uint h = ((uint(out.x) * 73856093u) ^ (uint(out.y) * 19349663u)) ^ ((uint(1) << 31) | 506952121u);
            if (h == 0u) {
                h = 1u;
            }
            uint a = next(h);
            uint b = next(a);
            offset = float3(unit(a), unit(b), unit(next(b)));
        }
        float3 sum = float3(0.0f);
        float3 shadowed = float3(0.0f);
        float lit = 0.0f;
        float total = 0.0f;
        for (int turn = 0, turn_end5 = 2; turn < turn_end5; turn++) {
            for (uint j = uint(0), j_end6 = many; j < j_end6; j++) {
                uint n = j;
                if (!every) {
                    n = words[first + j];
                }
                if (n >= params.limits.x) {
                    continue;
                }
                Light l = lights[n];
                bool shadow = l.settings.z > 0.5f;
                if ((!shadow) && ((mode == 1u) || (turn == 1))) {
                    continue;
                }
                float3 c = light_of(l, s);
                if (!(max(c.x, max(c.y, c.z)) > 0.0f)) {
                    continue;
                }
                float w = bright(c);
                if (mode == 1u) {
                    total += w;
                }
                if (shadow && casts) {
                    if ((mode == 2u) && (turn == 0)) {
                        shadowed = shadowed + c;
                        continue;
                    }
                    float3 from = s.at + s.normal * 0.02f;
                    Aim aim = Aim{luma_point(l.place, l.way, l.what.z, from), seed};
                    if (mode == 1u) {
                        aim.point = target_of(l, from, fract(offset + fract(float3(0.5f) + float3(0.8191725f, 0.67104363f, 0.5497005f) * float((params.control.y & 1023u) + (n * 7u)))));
                    } else {
                        aim = random_target(l, from, seed);
                        seed = aim.seed;
                    }
                    if (!seen_buf1(words, triangles, nodes, params, l, s, aim.point)) {
                        continue;
                    }
                }
                lit += w;
                sum = sum + c;
            }
            if (((turn == 1) || (mode != 2u)) || (!(max(shadowed.x, max(shadowed.y, shadowed.z)) > 0.0f))) {
                break;
            }
            float share = half_shadow(params, pixel, far, half_);
            if (share >= 0.0f) {
                sum = sum + shadowed * share;
                break;
            }
        }
        if (mode == 1u) {
            float share = -1.0f;
            if (total > 0.0f) {
                share = lit / total;
            }
            float4 c = params.before * float4(s.at, 1.0f);
            if (((share >= 0.0f) && (params.before_eye.w > 0.5f)) && (c.w > 1e-5f)) {
                float2 at = c.xy / c.w * 0.5f + float2(0.5f);
                if (((at.x > 0.0f) && (at.y > 0.0f)) && within(at)) {
                    int2 size_ = int2(int(half_.get_width()), int(half_.get_height()));
                    float4 h = half_.read(uint2(int2(min(int(at.x * params.size_.x * 0.5f), size_.x - 1), min(int(at.y * params.size_.y * 0.5f), size_.y - 1))));
                    float there = length(s.at - params.before_eye.xyz);
                    if ((h.x >= 0.0f) && (abs(h.y - there) < 0.02f * there + 0.02f)) {
                        share = mix(h.x, share, 0.15f);
                    }
                }
            }
            result.write(float4(share, far, 0.0f, 0.0f), uint2(out));
            return;
        }
        result.write(float4(clamp(sum, float3(0.0f), float3(65504.0f)), d), uint2(out));
        return;
    }
    float total = 0.0f;
    for (uint j = uint(0), j_end7 = many; j < j_end7; j++) {
        uint n = j;
        if (!every) {
            n = words[first + j];
        }
        if (n >= params.limits.x) {
            continue;
        }
        total += bright(light_of(lights[n], s)) * lights[n].settings.y;
    }
    if ((!(total > 0.0f)) || (!real(total))) {
        result.write(dark, uint2(out));
        return;
    }
    uint seed = ((i + 1u) * 747796405u) ^ ((params.control.y + 1u) * ((uint(1) << 31) | 743852805u));
    if (seed == 0u) {
        seed = 1u;
    }
    float3 sum = float3(0.0f);
    for (uint k = uint(0), k_end8 = params.limits.w; k < k_end8; k++) {
        seed = next(seed);
        float wanted = unit(seed) * total;
        float so_far = 0.0f;
        float weight = 0.0f;
        uint picked = uint(0);
        float3 c = float3(0.0f);
        for (uint j = uint(0), j_end9 = many; j < j_end9; j++) {
            uint n = j;
            if (!every) {
                n = words[first + j];
            }
            if (n >= params.limits.x) {
                continue;
            }
            float3 there = light_of(lights[n], s);
            float w = bright(there) * lights[n].settings.y;
            if (w <= 0.0f) {
                continue;
            }
            so_far += w;
            if ((wanted < so_far) || (j == (many - 1u))) {
                weight = w;
                picked = n;
                c = there;
                break;
            }
        }
        if (weight <= 0.0f) {
            continue;
        }
        Light l = lights[picked];
        float visible = -1.0f;
        if (visible < 0.0f) {
            visible = 1.0f;
            if ((l.settings.z > 0.5f) && casts) {
                Aim aim = random_target(l, s.at + s.normal * 0.02f, seed);
                seed = aim.seed;
                if (!seen_buf1(words, triangles, nodes, params, l, s, aim.point)) {
                    visible = 0.0f;
                }
            }
        }
        sum = sum + c * (total / weight * visible);
    }
    result.write(float4(clamp(sum / float(params.limits.w), float3(0.0f), float3(65504.0f)), d), uint2(out));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint head_of(uint count) {
    {
        return count + 1u;
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool usable_buf2(const device S2_Node* nodes, uint count, uint2 sizes) {
    {
        if ((count == 0u) || (count >= sizes.x)) {
            return false;
        }
        if (nodes[count].info.x != (uint(1) << 31)) {
            return false;
        }
    }
    return true;
}

)"),
NEMI_MSL_SOURCE(R"(struct S2_Heights {
    uint encoding;
    uint wide;
    uint high;
    uint data;
    uint mode;
    uint seed;
    float2 metric;
    float bound;
    float cell;
    float small;
    float large;
    float grain;
    float aspect;
    float density;
    bool ok;
};

)"),
NEMI_MSL_SOURCE(R"(struct S2_Raised {
    float raised;
    float most;
    bool grains;
    bool on_heights;
    S2_Heights d;
    int2 key;
    float2 lattice;
    float2 uv;
    float2 across;
    float2 along;
    float3 way;
    float print;
    float fade;
    float farthest;
};

)"),
NEMI_MSL_SOURCE(R"(struct S2_Axes {
    float3 u;
    float3 v;
    bool ok;
};

)"),
NEMI_MSL_SOURCE(R"(struct S2_Meeting {
    float3 way;
    float2 uv;
    bool ok;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float wide_at(float2 cone, float hit, float limit) {
    return mix(cone.x, cone.y, clamp(hit / max(limit, 1e-6f), 0.0f, 1.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float level_of(float3 e1, float3 e2, float3 way, float2 du, float2 dv, float2 size_, float hit, float limit, float2 cone) {
    float3 n = cross(e1, e2);
    float n2 = dot(n, n);
    if (n2 <= 1e-20f) {
        return 0.0f;
    }
    float3 gu = (cross(e2, n) * du.x + cross(n, e1) * dv.x) / n2;
    float3 gv = (cross(e2, n) * du.y + cross(n, e1) * dv.y) / n2;
    float slant = max(abs(dot(n, way)) / sqrt(n2), 0.1f);
    float rho = wide_at(float2(max(cone.x, 0.0f), max(cone.y, 0.0f)), hit, limit) * 2.0f * max(length(gu) * size_.x, length(gv) * size_.y) / slant;
    if (!real(rho)) {
        return 32.0f;
    }
    return log2(max(1.0f, rho));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int wrapped(int i, int n, bool repeats) {
    if (!repeats) {
        return clamp(i, 0, n - 1);
    }
    int m = i % n;
    return select(m, m + n, m < 0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Heights no_heights() {
    return S2_Heights{0u, 0u, 0u, 0u, 0u, 0u, float2(0.0f), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, false};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Raised flat() {
    return S2_Raised{0.0f, 1e30f, false, false, no_heights(), int2(0, 0), float2(0.0f), float2(0.0f), float2(0.0f), float2(0.0f), float3(0.0f), 0.0f, 0.0f, 0.0f};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool real3(float3 v) {
    return (real(v.x) && real(v.y)) && real(v.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Axes axes(float3 e1, float3 e2, float2 du, float2 dv, float3 normal) {
    S2_Axes none = S2_Axes{float3(0.0f), float3(0.0f), false};
    float area = du.x * dv.y - du.y * dv.x;
    if ((!real(area)) || (abs(area) < max(length(du) * length(dv), 1e-30f) * 0.0001f)) {
        return none;
    }
    float3 across = (e1 * dv.y - e2 * du.y) / area;
    float3 along = (e2 * du.x - e1 * dv.x) / area;
    if (((((!real3(across)) || (!real3(along))) || (abs(dot(across, across) - 1.0f) > 0.02f)) || (abs(dot(along, along) - 1.0f) > 0.02f)) || (abs(dot(across, along)) > 0.02f)) {
        return none;
    }
    float3 u = normalize(across);
    float3 v = normalize(along - u * dot(u, along));
    if (abs(dot(normalize(cross(u, v)), normal)) < 0.995f) {
        return none;
    }
    return S2_Axes{u, v, true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool real2(float2 v) {
    return real(v.x) && real(v.y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float largest(float2 v) {
    return max(abs(v.x), abs(v.y));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint mixed(uint a) {
    uint x = a;
    x = (x ^ (x >> 16)) * 2146121005u;
    x = (x ^ (x >> 15)) * 2221713035u;
    return x ^ (x >> 16);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float random(uint seed, int2 cell, uint channel) {
    uint h = mixed(((seed ^ mixed(uint(cell.x))) ^ mixed(uint(cell.y) ^ 2839729435u)) ^ mixed(channel));
    return float(h >> 8) * (1.0f / 16777215.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint word_buf0(const device S2_Node* nodes, uint head, uint i) {
    return nodes[(head + 1u) + i / 4u].info[int(i % 4u)];
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint byte_of_buf1(const device S2_Node* nodes, uint head, uint base, uint i) {
    return (word_buf0(nodes, head, base + i / 4u) >> (8u * (i % 4u))) & 255u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float height_buf2(const device S2_Node* nodes, uint head, S2_Heights d, int x, int y) {
    uint i = ((uint(wrapped(y, int(d.high), true)) * d.wide) + uint(wrapped(x, int(d.wide), true))) * (d.encoding + 1u);
    uint first = byte_of_buf1(nodes, head, d.data, i);
    if (d.encoding == 0u) {
        return clamp((float(first) * (1.0f / 255.0f) * 2.0f - 1.0f) * d.bound, -d.bound, d.bound);
    }
    int code = int((first << 8) | byte_of_buf1(nodes, head, d.data, i + 1u)) - 32768;
    return clamp(float(clamp(code, -32767, 32767)) * (d.bound / 32767.0f), -d.bound, d.bound);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float smooth_height_buf3(const device S2_Node* nodes, uint head, S2_Heights d, float2 uv) {
    float2 place = fract(uv) * float2(float(d.wide), float(d.high)) - float2(0.5f);
    float2 low = floor(place);
    float2 f = place - low;
    int x = int(low.x);
    int y = int(low.y);
    float upper = mix(height_buf2(nodes, head, d, x, y), height_buf2(nodes, head, d, x + 1, y), f.x);
    return mix(upper, mix(height_buf2(nodes, head, d, x, y + 1), height_buf2(nodes, head, d, x + 1, y + 1), f.x), f.y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float with_grains_buf4(const device S2_Node* nodes, uint head, S2_Raised s) {
    S2_Heights d = s.d;
    float ground = s.raised;
    if ((!real2(s.lattice)) || (largest(s.lattice) >= 1048576.0f)) {
        return ground;
    }
    float print = max(max(s.print / d.cell, largest(s.lattice) * 2.3841858e-7f), 1e-8f);
    float tall = d.grain / d.cell * smoothstep(2.0f, 8.0f, d.large / d.cell / print);
    if (!(tall > 1e-6f)) {
        return ground;
    }
    float2 corner = floor(s.lattice);
    float2 part = s.lattice - corner;
    float total = d.bound / d.cell;
    float farthest = s.farthest / d.cell;
    int2 low = int2(-1, -1);
    int2 wide = int2(3, 3);
    if (s.on_heights) {
        float2 sweep = s.way.xy * min(farthest, min(total, total * s.fade + tall) / s.way.z);
        if ((!real2(sweep)) || (largest(sweep) > 64.0f)) {
            return ground;
        }
        low = int2(int(floor(min(part.x, part.x + sweep.x) - 0.5f)), int(floor(min(part.y, part.y + sweep.y) - 0.5f)));
        wide = int2(int(floor(max(part.x, part.x + sweep.x) + 0.5f)) - low.x + 1, int(floor(max(part.y, part.y + sweep.y) + 0.5f)) - low.y + 1);
        if (((wide.x <= 0) || (wide.y <= 0)) || (wide.x * wide.y > 64)) {
            return ground;
        }
    }
    float best = ground / d.cell;
    for (int i = 0, i_end3 = (wide.x * wide.y); i < i_end3; i++) {
        int x = low.x + (i % wide.x);
        int y = low.y + i / wide.x;
        int2 key = int2(s.key.x + int(corner.x) + x, s.key.y + int(corner.y) + y);
        if ((d.density < 1.0f) && (random(d.seed, key, 0u) >= d.density)) {
            continue;
        }
        float2 centre = float2(float(x), float(y)) + (float2(0.35f) + float2(random(d.seed, key, 1u), random(d.seed, key, 2u)) * 0.3f) - part;
        float z = 0.0f;
        float h = tall;
        if (s.on_heights) {
            if (s.fade > 0.0f) {
                float2 at = s.uv + (s.across * centre.x + s.along * centre.y) * d.cell;
                if ((!real2(at)) || (largest(at * float2(float(d.wide), float(d.high))) >= 1048576.0f)) {
                    return ground;
                }
                float under = smooth_height_buf3(nodes, head, d, at);
                if ((!real(under)) || (abs(under) > d.bound * (1.0f + 1e-6f))) {
                    return ground;
                }
                z = clamp(under / d.cell * s.fade, -total, total);
            }
            h = min(tall, total - z);
        }
        if ((h <= 1e-6f) || (z + h <= 0.0f)) {
            continue;
        }
        float ru = 0.5f * (d.small + (d.large - d.small) * random(d.seed, key, 3u)) / d.cell;
        float rv = ru * (d.aspect + (1.0f - d.aspect) * random(d.seed, key, 4u));
        if ((ru <= 1e-6f) || (rv <= 1e-6f)) {
            continue;
        }
        float start = z / s.way.z;
        if (start >= farthest) {
            continue;
        }
        float3 q = float3((s.way.xy * start - centre) / float2(ru, rv), 0.0f);
        float3 e = s.way / float3(ru, rv, h);
        float a = dot(e, e);
        float b = dot(q, e);
        float inner = b * b - a * (dot(q, q) - 1.0f);
        if ((!real(inner)) || (!((inner >= 0.0f) && (a > 0.0f)))) {
            continue;
        }
        float more = (sqrt(inner) - b) / a;
        float t = start + more;
        if ((((!real(t)) || (t <= best)) || (t >= farthest)) || (q.z + e.z * more < 0.0f)) {
            continue;
        }
        if (s.on_heights && (t * s.way.z > total * (1.0f + 1e-6f))) {
            continue;
        }
        best = t;
    }
    return best * d.cell;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float number_buf5(const device S2_Node* nodes, uint head, uint i) {
    return as_type<float>(word_buf0(nodes, head, i));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 pair_buf6(const device S2_Node* nodes, uint head, uint i) {
    return float2(number_buf5(nodes, head, i), number_buf5(nodes, head, i + 1u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Meeting meeting_buf7(const device S2_Node* nodes, uint head, uint at, float u, float v, float2 scale, float3 e1, float3 e2, float3 way) {
    S2_Meeting none = S2_Meeting{float3(0.0f), float2(0.0f), false};
    float2 a = pair_buf6(nodes, head, at + 1u);
    float2 b = pair_buf6(nodes, head, at + 3u);
    float2 c = pair_buf6(nodes, head, at + 5u);
    float3 face = cross(e1, e2);
    float n2 = dot(face, face);
    if ((!real(n2)) || (!(n2 > 1e-20f))) {
        return none;
    }
    float3 normal = face / sqrt(n2);
    S2_Axes by = axes(e1, e2, (b - a) * scale, (c - a) * scale, normal);
    if (!by.ok) {
        return none;
    }
    float3 back = float3(dot(-way, by.u), dot(-way, by.v), dot(-way, normal));
    if (((!real3(back)) || (back.z < 0.6f)) || (abs(dot(back, back) - 1.0f) > 0.001f)) {
        return none;
    }
    return S2_Meeting{back, a * (1.0f - u - v) + b * u + c * v, true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Raised over_plane_buf8(const device S2_Node* nodes, uint head, uint triangle, float u, float v, float base, float limit, float2 cone, float3 e1, float3 e2, float3 way) {
    S2_Raised s = flat();
    uint at = triangle * 12u;
    if (triangle >= nodes[head].info.y) {
        return s;
    }
    S2_Meeting m = meeting_buf7(nodes, head, at, u, v, float2(1.0f), e1, e2, way);
    if (!m.ok) {
        return s;
    }
    uint profile = word_buf0(nodes, head, at + 7u);
    s.d.seed = word_buf0(nodes, head, profile);
    s.d.cell = number_buf5(nodes, head, profile + 1u);
    s.d.small = number_buf5(nodes, head, profile + 2u);
    s.d.large = number_buf5(nodes, head, profile + 3u);
    s.d.grain = number_buf5(nodes, head, profile + 4u);
    s.d.aspect = number_buf5(nodes, head, profile + 5u);
    s.d.density = number_buf5(nodes, head, profile + 6u);
    s.lattice = m.uv / s.d.cell;
    s.way = m.way;
    s.print = 2.0f * wide_at(cone, base, limit) / m.way.z;
    s.farthest = base - 0.001f;
    s.grains = true;
    return s;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float lifted_buf9(const device S2_Node* nodes, uint head, uint triangle, float u, float v, float base, float limit, float padding, float2 cone, float3 corner, float3 e1, float3 e2, float3 way) {
    uint kind = ~word_buf0(nodes, head, triangle * 12u);
    S2_Raised s = flat();
    if ((kind == 1u) && (padding > 0.0f)) {
        s = over_plane_buf8(nodes, head, triangle, u, v, base, limit, cone, e1, e2, way);
    }
    float raised = s.raised;
    if (s.grains) {
        raised = with_grains_buf4(nodes, head, s);
    }
    if (((!real(raised)) || (raised <= 0.0f)) || (raised > s.most)) {
        return base;
    }
    float right = base - raised;
    return select(base, right, (right > 0.001f) && (right <= base));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float texel_buf10(const device S2_Node* nodes, uint head, uint level_, int x, int y, uint flags) {
    uint wide = word_buf0(nodes, head, level_);
    int column = wrapped(x, int(wide), (flags & 4u) != 0u);
    int row = wrapped(y, int(word_buf0(nodes, head, level_ + 1u)), (flags & 8u) != 0u);
    return float(byte_of_buf1(nodes, head, word_buf0(nodes, head, level_ + 2u), (uint(row) * wide) + uint(column))) * (1.0f / 255.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float picture_buf11(const device S2_Node* nodes, uint head, uint level_, float2 uv, uint flags) {
    float2 at = float2(select(clamp(uv.x, 0.0f, 1.0f), uv.x - floor(uv.x), (flags & 4u) != 0u), select(clamp(uv.y, 0.0f, 1.0f), uv.y - floor(uv.y), (flags & 8u) != 0u));
    float2 place = at * float2(float(word_buf0(nodes, head, level_)), float(word_buf0(nodes, head, level_ + 1u)));
    if ((flags & 3u) == 0u) {
        return texel_buf10(nodes, head, level_, int(floor(place.x)), int(floor(place.y)), flags);
    }
    float2 low = floor(place - float2(0.5f));
    float2 f = place - float2(0.5f) - low;
    int x = int(low.x);
    int y = int(low.y);
    float upper = mix(texel_buf10(nodes, head, level_, x, y, flags), texel_buf10(nodes, head, level_, x + 1, y, flags), f.x);
    return mix(upper, mix(texel_buf10(nodes, head, level_, x, y + 1, flags), texel_buf10(nodes, head, level_, x + 1, y + 1, flags), f.x), f.y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool there_buf12(const device S2_Node* nodes, uint head, uint triangle, float u, float v, float hit, float limit, float2 cone, float3 e1, float3 e2, float3 way) {
    uint4 info = nodes[head].info;
    if (triangle >= info.y) {
        return false;
    }
    uint at = triangle * 12u;
    uint image = word_buf0(nodes, head, at);
    if (((((~image) == 0u) || ((~image) == 1u)) || (false && ((~image) == 3u))) || (false && ((~image) == 2u))) {
        return true;
    }
    if (image >= info.z) {
        return false;
    }
    uint about = (info.y * 12u) + (image * 4u);
    uint levels = word_buf0(nodes, head, about);
    uint count = word_buf0(nodes, head, about + 1u);
    uint flags = word_buf0(nodes, head, about + 2u);
    float2 a = pair_buf6(nodes, head, at + 1u);
    float2 b = pair_buf6(nodes, head, at + 3u);
    float2 c = pair_buf6(nodes, head, at + 5u);
    float2 uv = a * (1.0f - u - v) + b * u + c * v;
    float own = clamp(number_buf5(nodes, head, at + 7u) * (1.0f - u - v) + number_buf5(nodes, head, at + 8u) * u + number_buf5(nodes, head, at + 9u) * v, 0.0f, 1.0f);
    float level_ = 0.0f;
    if (((flags & 3u) == 2u) && (count > 1u)) {
        float2 size_ = float2(float(word_buf0(nodes, head, levels)), float(word_buf0(nodes, head, levels + 1u)));
        level_ = clamp(level_of(e1, e2, way, b - a, c - a, size_, hit, limit, cone), 0.0f, float(count - 1u));
    }
    uint low = uint(floor(level_));
    uint high = min(low + 1u, count - 1u);
    float alpha = picture_buf11(nodes, head, levels + (low * 4u), uv, flags);
    if (high != low) {
        alpha = mix(alpha, picture_buf11(nodes, head, levels + (high * 4u), uv, flags), level_ - float(low));
    }
    return alpha * own * number_buf5(nodes, head, at + 10u) >= number_buf5(nodes, head, at + 11u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float trace_buf13(const device S2_Node* nodes, const device S2_Triangle* triangles, uint count, float3 from, float3 way, float limit, float2 cone, bool any_) {
    float best = limit;
    if (count == 0u) {
        return best;
    }
    uint head = head_of(count);
    float padding = 0.0f;
    {
        padding = nodes[head].low.x;
    }
    uint stack[64];
    for (int i_4 = 0; i_4 < 64; i_4++) { stack[i_4] = uint(0); }
    int depth = 1;
    while (depth > 0) {
        depth -= 1;
        uint i = stack[depth];
        if (i >= count) {
            continue;
        }
        if (!crosses(from, way, nodes[i].low.xyz, nodes[i].high.xyz, best + padding)) {
            continue;
        }
        uint4 info = nodes[i].info;
        if (info.w == 0u) {
            bool two = (~info.y) != 0u;
            if (depth + select(1, 2, two) <= 64) {
                if (two) {
                    stack[depth] = info.y;
                    depth += 1;
                }
                stack[depth] = info.x;
                depth += 1;
            }
            continue;
        }
        for (uint j = info.z, j_end5 = (info.z + info.w); j < j_end5; j++) {
            float3 corner = triangles[j].a.xyz;
            float3 e1 = triangles[j].b.xyz - corner;
            float3 e2 = triangles[j].c.xyz - corner;
            float3 p = cross(way, e2);
            float det = dot(e1, p);
            if (abs(det) < 1e-10f) {
                continue;
            }
            float inverse = 1.0f / det;
            float3 s = from - corner;
            float u = dot(s, p) * inverse;
            if ((u < (-5e-7f)) || (u > 1.0000005f)) {
                continue;
            }
            float3 q = cross(s, e1);
            float v = dot(way, q) * inverse;
            if ((v < (-5e-7f)) || (u + v > 1.0000005f)) {
                continue;
            }
            float hit = dot(e2, q) * inverse;
            if (!((hit > 0.001f) && (hit < best + padding))) {
                continue;
            }
            {
                if (!there_buf12(nodes, head, j, u, v, hit, limit, cone, e1, e2, way)) {
                    continue;
                }
                hit = lifted_buf9(nodes, head, j, u, v, hit, limit, padding, cone, corner, e1, e2, way);
            }
            if ((hit > 0.001f) && (hit < best)) {
                best = hit;
                if (any_) {
                    return best;
                }
            }
        }
    }
    return best;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool seen_buf14(const device uint* words, const device S2_Triangle* triangles, const device S2_Node* nodes, S3_Screen params, Light l, Surface s, float3 target_) {
    float3 from = s.at + s.normal * 0.02f;
    float3 way = target_ - from;
    float far = length(way);
    if (far <= 0.05f) {
        return true;
    }
    float limit = far - 0.03f;
    return trace_buf13(nodes, triangles, params.control.x, from, way / far, limit, float2(s.print, luma_size(l.settings, l.what.z)), true) >= limit;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool usable_buf15(const device S2_Node* nodes, uint count, uint2 sizes) {
    {
        uint head = head_of(count);
        if ((count == 0u) || (head >= sizes.x)) {
            return false;
        }
        uint4 info = nodes[head].info;
        return info.x == 1095520328u;
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> result [[texture(0)]], texture2d<float> depth [[texture(1)]], texture2d<float> colours [[texture(2)]], texture2d<float> normals [[texture(3)]], texture2d<float> own_depth [[texture(4)]], texture2d<float> half_ [[texture(5)]], texture2d<float> atlas [[texture(6)]], texture2d_array<float> table [[texture(7)]], const device Light* lights [[buffer(0)]], const device uint* words [[buffer(1)]], const device S2_Triangle* triangles [[buffer(2)]], const device S2_Node* nodes [[buffer(3)]], constant S3_Screen& params [[buffer(8)]]) {
    constexpr sampler nearest_clamp(filter::nearest, mip_filter::nearest, address::clamp_to_edge);
    uint i = id.x;
    if (i >= params.limits.z) {
        return;
    }
    int2 out = int2(int(i % params.control.z), int(i / params.control.z));
    float4 nothing = float4(0.0f);
    if (!usable_buf15(nodes, params.control.x, params.sizes.xy)) {
        result.write(nothing, uint2(out));
        return;
    }
    uint mode = select(uint(0), params.limits.y, params.limits.w == 0u);
    int2 pixel = out;
    if (mode == 1u) {
        pixel = int2(min(out.x * 2 + int(params.control.y & 1u), int(params.size_.x) - 1), min(out.y * 2 + int((params.control.y >> 1) & 1u), int(params.size_.y) - 1));
    }
    float2 uv = (float2(float(pixel.x), float(pixel.y)) + float2(0.5f)) / params.size_.xy;
    bool flipped = params.eye.w > 0.5f;
    bool from_zero = params.control.w != 0u;
    float d = depth_at(depth, nearest_clamp, uv, flipped);
    if ((d >= 0.99999f) || (d <= 0.0f)) {
        result.write(nothing, uint2(out));
        return;
    }
    float4 dark = float4(0.0f, 0.0f, 0.0f, d);
    if (params.limits.x == 0u) {
        result.write(dark, uint2(out));
        return;
    }
    Surface s = Surface{world_at(params.inverse, uv, d, from_zero), float3(0.0f, 1.0f, 0.0f), float3(0.0f), float3(0.0f), 0.0f, 1.0f, 0.0f};
    {
        float beside = length(world_at(params.inverse, uv + float2(1.0f / params.size_.x, 0.0f), d, from_zero) - s.at);
        float above = length(world_at(params.inverse, uv + float2(0.0f, 1.0f / params.size_.y), d, from_zero) - s.at);
        s.print = 0.5f * max(beside, above);
        if (!real(s.print)) {
            result.write(nothing, uint2(out));
            return;
        }
    }
    {
        float own = depth_at(own_depth, nearest_clamp, uv, flipped);
        float2 at = texture_uv(uv, flipped);
        float4 material = colours.sample(nearest_clamp, at, level(0.0f));
        float4 surface = normals.sample(nearest_clamp, at, level(0.0f));
        float n2 = dot(surface.xyz, surface.xyz);
        float3 eye = params.eye.xyz - s.at;
        float v2 = dot(eye, eye);
        if (((((own >= 0.99999f) || (abs(own - d) > 0.008f)) || (n2 < 0.25f)) || (!finite4(surface))) || (v2 < 1e-8f)) {
            result.write(dark, uint2(out));
            return;
        }
        s.normal = surface.xyz / sqrt(n2);
        s.eye = eye / sqrt(v2);
        s.base = clamp(material.xyz, float3(0.0f), float3(1.0f));
        s.metallic = clamp(material.w, 0.0f, 1.0f);
        s.rough = clamp(surface.w, 0.045f, 1.0f);
    }
    uint cells = (params.dims.x * params.dims.y) * params.dims.z;
    float3 grid = floor((s.at - params.origin.xyz) / params.cell.xyz);
    int3 cell = int3(int(grid.x), int(grid.y), int(grid.z));
    bool every = (((((cell.x < 0) || (cell.y < 0)) || (cell.z < 0)) || (cell.x >= int(params.dims.x))) || (cell.y >= int(params.dims.y))) || (cell.z >= int(params.dims.z));
    uint first = uint(0);
    uint many = uint(0);
    if (every && (params.cell.w > 0.5f)) {
        every = false;
    } else if (!every) {
        uint e = (uint(cell.x) + (params.dims.x * (uint(cell.y) + (params.dims.y * uint(cell.z))))) * 4u;
        first = (cells * 4u) + words[e];
        many = words[e + 1u];
        every = (words[e + 3u] & 1u) != 0u;
    }
    if (every) {
        many = params.limits.x;
    }
    bool casts = params.control.x != 0u;
    if (params.limits.w == 0u) {
        uint seed = ((i + 1u) * ((uint(1) << 31) | 506952113u)) ^ ((params.control.y + 1u) * ((uint(1) << 31) | 99338871u));
        if (seed == 0u) {
            seed = 1u;
        }
        float far = length(params.eye.xyz - s.at);
        float3 offset = float3(0.0f);
        if (mode == 1u) {
            uint h = ((uint(out.x) * 73856093u) ^ (uint(out.y) * 19349663u)) ^ ((uint(1) << 31) | 506952121u);
            if (h == 0u) {
                h = 1u;
            }
            uint a = next(h);
            uint b = next(a);
            offset = float3(unit(a), unit(b), unit(next(b)));
        }
        float3 sum = float3(0.0f);
        float3 shadowed = float3(0.0f);
        float lit = 0.0f;
        float total = 0.0f;
        for (int turn = 0, turn_end6 = 2; turn < turn_end6; turn++) {
            for (uint j = uint(0), j_end7 = many; j < j_end7; j++) {
                uint n = j;
                if (!every) {
                    n = words[first + j];
                }
                if (n >= params.limits.x) {
                    continue;
                }
                Light l = lights[n];
                bool shadow = l.settings.z > 0.5f;
                if ((!shadow) && ((mode == 1u) || (turn == 1))) {
                    continue;
                }
                float3 c = light_of(l, s);
                if (!(max(c.x, max(c.y, c.z)) > 0.0f)) {
                    continue;
                }
                float w = bright(c);
                if (mode == 1u) {
                    total += w;
                }
                if (shadow && casts) {
                    if ((mode == 2u) && (turn == 0)) {
                        shadowed = shadowed + c;
                        continue;
                    }
                    float3 from = s.at + s.normal * 0.02f;
                    Aim aim = Aim{luma_point(l.place, l.way, l.what.z, from), seed};
                    if (mode == 1u) {
                        aim.point = target_of(l, from, fract(offset + fract(float3(0.5f) + float3(0.8191725f, 0.67104363f, 0.5497005f) * float((params.control.y & 1023u) + (n * 7u)))));
                    } else if (false) {
                    }
                    if (!seen_buf14(words, triangles, nodes, params, l, s, aim.point)) {
                        continue;
                    }
                }
                lit += w;
                sum = sum + c;
            }
            if (((turn == 1) || (mode != 2u)) || (!(max(shadowed.x, max(shadowed.y, shadowed.z)) > 0.0f))) {
                break;
            }
            float share = half_shadow(params, pixel, far, half_);
            if (share >= 0.0f) {
                sum = sum + shadowed * share;
                break;
            }
        }
        if (mode == 1u) {
            float share = -1.0f;
            if (total > 0.0f) {
                share = lit / total;
            }
            float4 c = params.before * float4(s.at, 1.0f);
            if (((share >= 0.0f) && (params.before_eye.w > 0.5f)) && (c.w > 1e-5f)) {
                float2 at = c.xy / c.w * 0.5f + float2(0.5f);
                if (((at.x > 0.0f) && (at.y > 0.0f)) && within(at)) {
                    int2 size_ = int2(int(half_.get_width()), int(half_.get_height()));
                    float4 h = half_.read(uint2(int2(min(int(at.x * params.size_.x * 0.5f), size_.x - 1), min(int(at.y * params.size_.y * 0.5f), size_.y - 1))));
                    float there_var = length(s.at - params.before_eye.xyz);
                    if ((h.x >= 0.0f) && (abs(h.y - there_var) < 0.02f * there_var + 0.02f)) {
                        share = mix(h.x, share, 0.15f);
                    }
                }
            }
            result.write(float4(share, far, 0.0f, 0.0f), uint2(out));
            return;
        }
        result.write(float4(clamp(sum, float3(0.0f), float3(65504.0f)), d), uint2(out));
        return;
    }
    float total = 0.0f;
    for (uint j = uint(0), j_end8 = many; j < j_end8; j++) {
        uint n = j;
        if (!every) {
            n = words[first + j];
        }
        if (n >= params.limits.x) {
            continue;
        }
        total += bright(light_of(lights[n], s)) * lights[n].settings.y;
    }
    if ((!(total > 0.0f)) || (!real(total))) {
        result.write(dark, uint2(out));
        return;
    }
    uint seed = ((i + 1u) * 747796405u) ^ ((params.control.y + 1u) * ((uint(1) << 31) | 743852805u));
    if (seed == 0u) {
        seed = 1u;
    }
    float3 sum = float3(0.0f);
    for (uint k = uint(0), k_end9 = params.limits.w; k < k_end9; k++) {
        seed = next(seed);
        float wanted = unit(seed) * total;
        float so_far = 0.0f;
        float weight = 0.0f;
        uint picked = uint(0);
        float3 c = float3(0.0f);
        for (uint j = uint(0), j_end10 = many; j < j_end10; j++) {
            uint n = j;
            if (!every) {
                n = words[first + j];
            }
            if (n >= params.limits.x) {
                continue;
            }
            float3 there_var = light_of(lights[n], s);
            float w = bright(there_var) * lights[n].settings.y;
            if (w <= 0.0f) {
                continue;
            }
            so_far += w;
            if ((wanted < so_far) || (j == (many - 1u))) {
                weight = w;
                picked = n;
                c = there_var;
                break;
            }
        }
        if (weight <= 0.0f) {
            continue;
        }
        Light l = lights[picked];
        float visible = -1.0f;
        if (visible < 0.0f) {
            visible = 1.0f;
            if ((l.settings.z > 0.5f) && casts) {
                Aim aim = random_target(l, s.at + s.normal * 0.02f, seed);
                seed = aim.seed;
                if (!seen_buf14(words, triangles, nodes, params, l, s, aim.point)) {
                    visible = 0.0f;
                }
            }
        }
        sum = sum + c * (total / weight * visible);
    }
    result.write(float4(clamp(sum / float(params.limits.w), float3(0.0f), float3(65504.0f)), d), uint2(out));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool usable_buf15(const device S2_Node* nodes, uint count, uint2 sizes) {
    {
        if ((count == 0u) || (count >= sizes.x)) {
            return false;
        }
        if (nodes[count].info.x != (uint(1) << 31)) {
            return false;
        }
    }
    {
        uint head = head_of(count);
        if ((count == 0u) || (head >= sizes.x)) {
            return false;
        }
        uint4 info = nodes[head].info;
        return info.x == 1095520328u;
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool inside(uint from, uint count, uint words) {
    return (from <= words) && (count <= (words - from));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool right_metric(float2 m) {
    return (((real2(m) && (m.x >= 1e-5f)) && (m.y >= 1e-5f)) && (m.x <= 10000.0f)) && (m.y <= 10000.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool real4(float4 v) {
    return real2(v.xy) && real2(v.zw);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool right_grains(S2_Heights d) {
    return ((((((((((real4(float4(d.cell, d.small, d.large, d.grain)) && real2(float2(d.aspect, d.density))) && (d.cell >= 1e-6f)) && (d.cell <= 1000.0f)) && (d.small > 0.0f)) && (d.large >= d.small)) && (d.large <= d.cell)) && (d.grain > 0.0f)) && (d.aspect > 0.0f)) && (d.aspect <= 1.0f)) && (d.density > 0.0f)) && (d.density <= 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool taken(float r, float start, float step_, float farthest) {
    if (!((r >= (-1e-5f)) && (r <= 1.00001f))) {
        return false;
    }
    float t = start + clamp(r, 0.0f, 1.0f) * step_;
    return (t > 0.0f) && (t < farthest);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float last_root(float a, float b, float c, float start, float step_, float farthest) {
    float scale = max(abs(a), max(abs(b), abs(c)));
    if (!(scale > 0.0f)) {
        return -1.0f;
    }
    float x = a / scale;
    float y = b / scale;
    float z = c / scale;
    if (abs(x) <= 1e-7f) {
        if (abs(y) <= 1e-7f) {
            return -1.0f;
        }
        return select(-1.0f, clamp((-z) / y, 0.0f, 1.0f), taken((-z) / y, start, step_, farthest));
    }
    float inner = y * y - 4.0f * x * z;
    if (inner < 0.0f) {
        return -1.0f;
    }
    float s = sqrt(inner);
    float q = (-0.5f) * (y + select(s, -s, y < 0.0f));
    float first = select(q / x, (-y) / (2.0f * x), q == 0.0f);
    float second = select(z / q, first, q == 0.0f);
    float best = -1.0f;
    if (taken(first, start, step_, farthest)) {
        best = clamp(first, 0.0f, 1.0f);
    }
    if (taken(second, start, step_, farthest)) {
        best = max(best, clamp(second, 0.0f, 1.0f));
    }
    return best;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float out_of_heights_buf9(const device S2_Node* nodes, uint head, S2_Heights d, float2 uv, float3 way, float fade, float farthest) {
    if (!(fade > 0.0f)) {
        return 0.0f;
    }
    float2 size_ = float2(float(d.wide), float(d.high));
    float2 speed = size_ / d.metric * way.xy;
    float2 from = fract(uv) * size_ - float2(0.5f);
    float limit = min(d.bound * fade / way.z, farthest);
    if ((!(limit > 0.0f)) || (!real2(speed))) {
        return -1.0f;
    }
    int x = int(floor(from.x));
    int y = int(floor(from.y));
    if ((speed.x < 0.0f) && (from.x == float(x))) {
        x -= 1;
    }
    if ((speed.y < 0.0f) && (from.y == float(y))) {
        y -= 1;
    }
    float start = 0.0f;
    float best = 0.0f;
    for (int i = 0, i_end4 = 64; i < i_end4; i++) {
        float tx = select((float(x + select(0, 1, speed.x > 0.0f)) - from.x) / speed.x, limit, speed.x == 0.0f);
        float ty = select((float(y + select(0, 1, speed.y > 0.0f)) - from.y) / speed.y, limit, speed.y == 0.0f);
        float end = min(limit, min(tx, ty));
        if ((!real(end)) || (end < start)) {
            return -1.0f;
        }
        float h = height_buf2(nodes, head, d, x, y);
        float a = height_buf2(nodes, head, d, x + 1, y) - h;
        float up = height_buf2(nodes, head, d, x, y + 1);
        float b = up - h;
        float c = height_buf2(nodes, head, d, x + 1, y + 1) - a - up;
        float part = end - start;
        if (part > 0.0f) {
            float2 f = from + speed * start - float2(float(x), float(y));
            float2 e = speed * part;
            float r = last_root(fade * c * e.x * e.y, fade * (a * e.x + b * e.y + c * (f.x * e.y + f.y * e.x)) - way.z * part, fade * (h + a * f.x + b * f.y + c * f.x * f.y) - way.z * start, start, part, farthest);
            if (r >= 0.0f) {
                float t = start + r * part;
                if ((t > best) && (t < farthest)) {
                    best = t;
                }
            }
        }
        if (end >= limit) {
            return best;
        }
        if (tx <= end) {
            x += select(-1, 1, speed.x > 0.0f);
        }
        if (ty <= end) {
            y += select(-1, 1, speed.y > 0.0f);
        }
        start = end;
    }
    return -1.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Heights heights_at_buf10(const device S2_Node* nodes, uint head, uint at) {
    S2_Heights d = no_heights();
    uint words = nodes[head].info.w;
    if (!inside(at, 16u, words)) {
        return d;
    }
    d.encoding = word_buf0(nodes, head, at);
    d.wide = word_buf0(nodes, head, at + 1u);
    d.high = word_buf0(nodes, head, at + 2u);
    d.data = word_buf0(nodes, head, at + 3u);
    d.metric = pair_buf6(nodes, head, at + 4u);
    d.bound = number_buf5(nodes, head, at + 6u);
    d.mode = word_buf0(nodes, head, at + 7u);
    if ((((((d.encoding > 1u) || (d.mode > 1u)) || (d.wide < 2u)) || (d.high < 2u)) || (d.wide > 512u)) || (d.high > 512u)) {
        return d;
    }
    if ((((!right_metric(d.metric)) || (!real(d.bound))) || (!(d.bound > 0.0f))) || (d.bound > 10.0f)) {
        return d;
    }
    uint bytes = (d.wide * d.high) * (d.encoding + 1u);
    if ((word_buf0(nodes, head, at + 15u) != bytes) || (!inside(d.data, (bytes + 3u) / 4u, words))) {
        return d;
    }
    d.seed = word_buf0(nodes, head, at + 8u);
    d.cell = number_buf5(nodes, head, at + 9u);
    d.small = number_buf5(nodes, head, at + 10u);
    d.large = number_buf5(nodes, head, at + 11u);
    d.grain = number_buf5(nodes, head, at + 12u);
    d.aspect = number_buf5(nodes, head, at + 13u);
    d.density = number_buf5(nodes, head, at + 14u);
    d.ok = (d.mode == 0u) || (right_grains(d) && (min(d.grain, d.bound) <= 0.5f * d.cell));
    return d;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Raised over_heights_buf11(const device S2_Node* nodes, uint head, uint triangle, float u, float v, float base, float limit, float2 cone, float3 e1, float3 e2, float3 way) {
    S2_Raised s = flat();
    uint4 info = nodes[head].info;
    uint at = triangle * 12u;
    if (((triangle >= info.y) || (!inside(at, 12u, info.w))) || ((~word_buf0(nodes, head, at)) != 2u)) {
        return s;
    }
    S2_Heights d = heights_at_buf10(nodes, head, word_buf0(nodes, head, at + 7u));
    if (!d.ok) {
        return s;
    }
    S2_Meeting m = meeting_buf7(nodes, head, at, u, v, d.metric, e1, e2, way);
    if (!m.ok) {
        return s;
    }
    float2 size_ = float2(float(d.wide), float(d.high));
    if ((!real2(m.uv * size_)) || (largest(m.uv * size_) >= 1048576.0f)) {
        return s;
    }
    float print = max(2.0f * wide_at(cone, base, limit) / m.way.z, largest(m.uv * d.metric) * 2.3841858e-7f);
    if ((!real(print)) || (print < 0.0f)) {
        return s;
    }
    float2 fine = size_ / d.metric;
    float still = 1.0f - smoothstep(0.25f, 1.0f, print * max(fine.x, fine.y));
    float2 travel = abs(m.way.xy) * (d.bound * still / m.way.z);
    float scale = 60.0f / max(60.0f, dot(travel, fine));
    if (d.mode == 1u) {
        scale = min(scale, 8.0f * d.cell / max(8.0f * d.cell, travel.x + travel.y));
    }
    s.farthest = base - 0.001f;
    if (!(s.farthest > 0.0f)) {
        return s;
    }
    s.fade = still * scale;
    s.raised = out_of_heights_buf9(nodes, head, d, m.uv, m.way, s.fade, s.farthest);
    if (s.raised < 0.0f) {
        return s;
    }
    s.most = 2.0f * d.bound;
    s.grains = d.mode == 1u;
    s.on_heights = true;
    s.d = d;
    s.d.grain = min(d.grain, d.bound);
    s.lattice = m.uv * d.metric / d.cell;
    s.uv = m.uv;
    s.across = float2(1.0f / d.metric.x, 0.0f);
    s.along = float2(0.0f, 1.0f / d.metric.y);
    s.way = m.way;
    s.print = print;
    return s;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float lifted_buf12(const device S2_Node* nodes, uint head, uint triangle, float u, float v, float base, float limit, float padding, float2 cone, float3 corner, float3 e1, float3 e2, float3 way) {
    uint kind = ~word_buf0(nodes, head, triangle * 12u);
    S2_Raised s = flat();
    {
        if (kind == 2u) {
            s = over_heights_buf11(nodes, head, triangle, u, v, base, limit, cone, e1, e2, way);
        }
    }
    if ((kind == 1u) && (padding > 0.0f)) {
        s = over_plane_buf8(nodes, head, triangle, u, v, base, limit, cone, e1, e2, way);
    }
    float raised = s.raised;
    if (s.grains) {
        raised = with_grains_buf4(nodes, head, s);
    }
    if (((!real(raised)) || (raised <= 0.0f)) || (raised > s.most)) {
        return base;
    }
    float right = base - raised;
    return select(base, right, (right > 0.001f) && (right <= base));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float texel_buf13(const device S2_Node* nodes, uint head, uint level_, int x, int y, uint flags) {
    uint wide = word_buf0(nodes, head, level_);
    int column = wrapped(x, int(wide), (flags & 4u) != 0u);
    int row = wrapped(y, int(word_buf0(nodes, head, level_ + 1u)), (flags & 8u) != 0u);
    return float(byte_of_buf1(nodes, head, word_buf0(nodes, head, level_ + 2u), (uint(row) * wide) + uint(column))) * (1.0f / 255.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float picture_buf14(const device S2_Node* nodes, uint head, uint level_, float2 uv, uint flags) {
    float2 at = float2(select(clamp(uv.x, 0.0f, 1.0f), uv.x - floor(uv.x), (flags & 4u) != 0u), select(clamp(uv.y, 0.0f, 1.0f), uv.y - floor(uv.y), (flags & 8u) != 0u));
    float2 place = at * float2(float(word_buf0(nodes, head, level_)), float(word_buf0(nodes, head, level_ + 1u)));
    if ((flags & 3u) == 0u) {
        return texel_buf13(nodes, head, level_, int(floor(place.x)), int(floor(place.y)), flags);
    }
    float2 low = floor(place - float2(0.5f));
    float2 f = place - float2(0.5f) - low;
    int x = int(low.x);
    int y = int(low.y);
    float upper = mix(texel_buf13(nodes, head, level_, x, y, flags), texel_buf13(nodes, head, level_, x + 1, y, flags), f.x);
    return mix(upper, mix(texel_buf13(nodes, head, level_, x, y + 1, flags), texel_buf13(nodes, head, level_, x + 1, y + 1, flags), f.x), f.y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool there_buf15(const device S2_Node* nodes, uint head, uint triangle, float u, float v, float hit, float limit, float2 cone, float3 e1, float3 e2, float3 way) {
    uint4 info = nodes[head].info;
    if (triangle >= info.y) {
        return false;
    }
    uint at = triangle * 12u;
    uint image = word_buf0(nodes, head, at);
    if (((((~image) == 0u) || ((~image) == 1u)) || (false && ((~image) == 3u))) || (true && ((~image) == 2u))) {
        return true;
    }
    if (image >= info.z) {
        return false;
    }
    uint about = (info.y * 12u) + (image * 4u);
    uint levels = word_buf0(nodes, head, about);
    uint count = word_buf0(nodes, head, about + 1u);
    uint flags = word_buf0(nodes, head, about + 2u);
    float2 a = pair_buf6(nodes, head, at + 1u);
    float2 b = pair_buf6(nodes, head, at + 3u);
    float2 c = pair_buf6(nodes, head, at + 5u);
    float2 uv = a * (1.0f - u - v) + b * u + c * v;
    float own = clamp(number_buf5(nodes, head, at + 7u) * (1.0f - u - v) + number_buf5(nodes, head, at + 8u) * u + number_buf5(nodes, head, at + 9u) * v, 0.0f, 1.0f);
    float level_ = 0.0f;
    if (((flags & 3u) == 2u) && (count > 1u)) {
        float2 size_ = float2(float(word_buf0(nodes, head, levels)), float(word_buf0(nodes, head, levels + 1u)));
        level_ = clamp(level_of(e1, e2, way, b - a, c - a, size_, hit, limit, cone), 0.0f, float(count - 1u));
    }
    uint low = uint(floor(level_));
    uint high = min(low + 1u, count - 1u);
    float alpha = picture_buf14(nodes, head, levels + (low * 4u), uv, flags);
    if (high != low) {
        alpha = mix(alpha, picture_buf14(nodes, head, levels + (high * 4u), uv, flags), level_ - float(low));
    }
    return alpha * own * number_buf5(nodes, head, at + 10u) >= number_buf5(nodes, head, at + 11u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float trace_buf16(const device S2_Node* nodes, const device S2_Triangle* triangles, uint count, float3 from, float3 way, float limit, float2 cone, bool any_) {
    float best = limit;
    if (count == 0u) {
        return best;
    }
    uint head = head_of(count);
    float padding = 0.0f;
    {
        padding = nodes[head].low.x;
    }
    uint stack[64];
    for (int i_5 = 0; i_5 < 64; i_5++) { stack[i_5] = uint(0); }
    int depth = 1;
    while (depth > 0) {
        depth -= 1;
        uint i = stack[depth];
        if (i >= count) {
            continue;
        }
        if (!crosses(from, way, nodes[i].low.xyz, nodes[i].high.xyz, best + padding)) {
            continue;
        }
        uint4 info = nodes[i].info;
        if (info.w == 0u) {
            bool two = (~info.y) != 0u;
            if (depth + select(1, 2, two) <= 64) {
                if (two) {
                    stack[depth] = info.y;
                    depth += 1;
                }
                stack[depth] = info.x;
                depth += 1;
            }
            continue;
        }
        for (uint j = info.z, j_end6 = (info.z + info.w); j < j_end6; j++) {
            float3 corner = triangles[j].a.xyz;
            float3 e1 = triangles[j].b.xyz - corner;
            float3 e2 = triangles[j].c.xyz - corner;
            float3 p = cross(way, e2);
            float det = dot(e1, p);
            if (abs(det) < 1e-10f) {
                continue;
            }
            float inverse = 1.0f / det;
            float3 s = from - corner;
            float u = dot(s, p) * inverse;
            if ((u < (-5e-7f)) || (u > 1.0000005f)) {
                continue;
            }
            float3 q = cross(s, e1);
            float v = dot(way, q) * inverse;
            if ((v < (-5e-7f)) || (u + v > 1.0000005f)) {
                continue;
            }
            float hit = dot(e2, q) * inverse;
            if (!((hit > 0.001f) && (hit < best + padding))) {
                continue;
            }
            {
                if (!there_buf15(nodes, head, j, u, v, hit, limit, cone, e1, e2, way)) {
                    continue;
                }
                hit = lifted_buf12(nodes, head, j, u, v, hit, limit, padding, cone, corner, e1, e2, way);
            }
            if ((hit > 0.001f) && (hit < best)) {
                best = hit;
                if (any_) {
                    return best;
                }
            }
        }
    }
    return best;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool seen_buf17(const device uint* words, const device S2_Triangle* triangles, const device S2_Node* nodes, S3_Screen params, Light l, Surface s, float3 target_) {
    float3 from = s.at + s.normal * 0.02f;
    float3 way = target_ - from;
    float far = length(way);
    if (far <= 0.05f) {
        return true;
    }
    float limit = far - 0.03f;
    return trace_buf16(nodes, triangles, params.control.x, from, way / far, limit, float2(s.print, luma_size(l.settings, l.what.z)), true) >= limit;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool usable_buf18(const device S2_Node* nodes, uint count, uint2 sizes) {
    {
        uint head = head_of(count);
        if ((count == 0u) || (head >= sizes.x)) {
            return false;
        }
        uint4 info = nodes[head].info;
        {
            if (false && (((((info.x != 1095520819u) || (count > 135168u)) || (info.y > 65536u)) || (info.z > 256u)) || (info.w > 6000000u))) {
                return false;
            }
            if (((((!false) && (info.x != 1095520818u)) || (info.y == 0u)) || (info.y > sizes.y)) || (info.y > info.w / 12u)) {
                return false;
            }
            if (info.z > (info.w - (info.y * 12u)) / 4u) {
                return false;
            }
            float low = nodes[head].low.x;
            return ((((info.w / 4u + select(uint(0), uint(1), (info.w % 4u) != 0u)) <= ((sizes.x - head) - 1u)) && real(low)) && (low >= 0.0f)) && (low <= 20.0f);
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> result [[texture(0)]], texture2d<float> depth [[texture(1)]], texture2d<float> colours [[texture(2)]], texture2d<float> normals [[texture(3)]], texture2d<float> own_depth [[texture(4)]], texture2d<float> half_ [[texture(5)]], texture2d<float> atlas [[texture(6)]], texture2d_array<float> table [[texture(7)]], const device Light* lights [[buffer(0)]], const device uint* words [[buffer(1)]], const device S2_Triangle* triangles [[buffer(2)]], const device S2_Node* nodes [[buffer(3)]], constant S3_Screen& params [[buffer(8)]]) {
    constexpr sampler nearest_clamp(filter::nearest, mip_filter::nearest, address::clamp_to_edge);
    uint i = id.x;
    if (i >= params.limits.z) {
        return;
    }
    int2 out = int2(int(i % params.control.z), int(i / params.control.z));
    float4 nothing = float4(0.0f);
    if (!usable_buf18(nodes, params.control.x, params.sizes.xy)) {
        result.write(nothing, uint2(out));
        return;
    }
    uint mode = select(uint(0), params.limits.y, params.limits.w == 0u);
    int2 pixel = out;
    if (mode == 1u) {
        pixel = int2(min(out.x * 2 + int(params.control.y & 1u), int(params.size_.x) - 1), min(out.y * 2 + int((params.control.y >> 1) & 1u), int(params.size_.y) - 1));
    }
    float2 uv = (float2(float(pixel.x), float(pixel.y)) + float2(0.5f)) / params.size_.xy;
    bool flipped = params.eye.w > 0.5f;
    bool from_zero = params.control.w != 0u;
    float d = depth_at(depth, nearest_clamp, uv, flipped);
    if ((d >= 0.99999f) || (d <= 0.0f)) {
        result.write(nothing, uint2(out));
        return;
    }
    float4 dark = float4(0.0f, 0.0f, 0.0f, d);
    if (params.limits.x == 0u) {
        result.write(dark, uint2(out));
        return;
    }
    Surface s = Surface{world_at(params.inverse, uv, d, from_zero), float3(0.0f, 1.0f, 0.0f), float3(0.0f), float3(0.0f), 0.0f, 1.0f, 0.0f};
    {
        float beside = length(world_at(params.inverse, uv + float2(1.0f / params.size_.x, 0.0f), d, from_zero) - s.at);
        float above = length(world_at(params.inverse, uv + float2(0.0f, 1.0f / params.size_.y), d, from_zero) - s.at);
        s.print = 0.5f * max(beside, above);
        if (!real(s.print)) {
            result.write(nothing, uint2(out));
            return;
        }
    }
    {
        float own = depth_at(own_depth, nearest_clamp, uv, flipped);
        float2 at = texture_uv(uv, flipped);
        float4 material = colours.sample(nearest_clamp, at, level(0.0f));
        float4 surface = normals.sample(nearest_clamp, at, level(0.0f));
        float n2 = dot(surface.xyz, surface.xyz);
        float3 eye = params.eye.xyz - s.at;
        float v2 = dot(eye, eye);
        if (((((own >= 0.99999f) || (abs(own - d) > 0.008f)) || (n2 < 0.25f)) || (!finite4(surface))) || (v2 < 1e-8f)) {
            result.write(dark, uint2(out));
            return;
        }
        s.normal = surface.xyz / sqrt(n2);
        s.eye = eye / sqrt(v2);
        s.base = clamp(material.xyz, float3(0.0f), float3(1.0f));
        s.metallic = clamp(material.w, 0.0f, 1.0f);
        s.rough = clamp(surface.w, 0.045f, 1.0f);
    }
    uint cells = (params.dims.x * params.dims.y) * params.dims.z;
    float3 grid = floor((s.at - params.origin.xyz) / params.cell.xyz);
    int3 cell = int3(int(grid.x), int(grid.y), int(grid.z));
    bool every = (((((cell.x < 0) || (cell.y < 0)) || (cell.z < 0)) || (cell.x >= int(params.dims.x))) || (cell.y >= int(params.dims.y))) || (cell.z >= int(params.dims.z));
    uint first = uint(0);
    uint many = uint(0);
    if (every && (params.cell.w > 0.5f)) {
        every = false;
    } else if (!every) {
        uint e = (uint(cell.x) + (params.dims.x * (uint(cell.y) + (params.dims.y * uint(cell.z))))) * 4u;
        first = (cells * 4u) + words[e];
        many = words[e + 1u];
        every = (words[e + 3u] & 1u) != 0u;
    }
    if (every) {
        many = params.limits.x;
    }
    bool casts = params.control.x != 0u;
    if (params.limits.w == 0u) {
        uint seed = ((i + 1u) * ((uint(1) << 31) | 506952113u)) ^ ((params.control.y + 1u) * ((uint(1) << 31) | 99338871u));
        if (seed == 0u) {
            seed = 1u;
        }
        float far = length(params.eye.xyz - s.at);
        float3 offset = float3(0.0f);
        if (mode == 1u) {
            uint h = ((uint(out.x) * 73856093u) ^ (uint(out.y) * 19349663u)) ^ ((uint(1) << 31) | 506952121u);
            if (h == 0u) {
                h = 1u;
            }
            uint a = next(h);
            uint b = next(a);
            offset = float3(unit(a), unit(b), unit(next(b)));
        }
        float3 sum = float3(0.0f);
        float3 shadowed = float3(0.0f);
        float lit = 0.0f;
        float total = 0.0f;
        for (int turn = 0, turn_end7 = 2; turn < turn_end7; turn++) {
            for (uint j = uint(0), j_end8 = many; j < j_end8; j++) {
                uint n = j;
                if (!every) {
                    n = words[first + j];
                }
                if (n >= params.limits.x) {
                    continue;
                }
                Light l = lights[n];
                bool shadow = l.settings.z > 0.5f;
                if ((!shadow) && ((mode == 1u) || (turn == 1))) {
                    continue;
                }
                float3 c = light_of(l, s);
                if (!(max(c.x, max(c.y, c.z)) > 0.0f)) {
                    continue;
                }
                float w = bright(c);
                if (mode == 1u) {
                    total += w;
                }
                if (shadow && casts) {
                    if ((mode == 2u) && (turn == 0)) {
                        shadowed = shadowed + c;
                        continue;
                    }
                    float3 from = s.at + s.normal * 0.02f;
                    Aim aim = Aim{luma_point(l.place, l.way, l.what.z, from), seed};
                    if (mode == 1u) {
                        aim.point = target_of(l, from, fract(offset + fract(float3(0.5f) + float3(0.8191725f, 0.67104363f, 0.5497005f) * float((params.control.y & 1023u) + (n * 7u)))));
                    } else if (false) {
                    }
                    if (!seen_buf17(words, triangles, nodes, params, l, s, aim.point)) {
                        continue;
                    }
                }
                lit += w;
                sum = sum + c;
            }
            if (((turn == 1) || (mode != 2u)) || (!(max(shadowed.x, max(shadowed.y, shadowed.z)) > 0.0f))) {
                break;
            }
            float share = half_shadow(params, pixel, far, half_);
            if (share >= 0.0f) {
                sum = sum + shadowed * share;
                break;
            }
        }
        if (mode == 1u) {
            float share = -1.0f;
            if (total > 0.0f) {
                share = lit / total;
            }
            float4 c = params.before * float4(s.at, 1.0f);
            if (((share >= 0.0f) && (params.before_eye.w > 0.5f)) && (c.w > 1e-5f)) {
                float2 at = c.xy / c.w * 0.5f + float2(0.5f);
                if (((at.x > 0.0f) && (at.y > 0.0f)) && within(at)) {
                    int2 size_ = int2(int(half_.get_width()), int(half_.get_height()));
                    float4 h = half_.read(uint2(int2(min(int(at.x * params.size_.x * 0.5f), size_.x - 1), min(int(at.y * params.size_.y * 0.5f), size_.y - 1))));
                    float there_var = length(s.at - params.before_eye.xyz);
                    if ((h.x >= 0.0f) && (abs(h.y - there_var) < 0.02f * there_var + 0.02f)) {
                        share = mix(h.x, share, 0.15f);
                    }
                }
            }
            result.write(float4(share, far, 0.0f, 0.0f), uint2(out));
            return;
        }
        result.write(float4(clamp(sum, float3(0.0f), float3(65504.0f)), d), uint2(out));
        return;
    }
    float total = 0.0f;
    for (uint j = uint(0), j_end9 = many; j < j_end9; j++) {
        uint n = j;
        if (!every) {
            n = words[first + j];
        }
        if (n >= params.limits.x) {
            continue;
        }
        total += bright(light_of(lights[n], s)) * lights[n].settings.y;
    }
    if ((!(total > 0.0f)) || (!real(total))) {
        result.write(dark, uint2(out));
        return;
    }
    uint seed = ((i + 1u) * 747796405u) ^ ((params.control.y + 1u) * ((uint(1) << 31) | 743852805u));
    if (seed == 0u) {
        seed = 1u;
    }
    float3 sum = float3(0.0f);
    for (uint k = uint(0), k_end10 = params.limits.w; k < k_end10; k++) {
        seed = next(seed);
        float wanted = unit(seed) * total;
        float so_far = 0.0f;
        float weight = 0.0f;
        uint picked = uint(0);
        float3 c = float3(0.0f);
        for (uint j = uint(0), j_end11 = many; j < j_end11; j++) {
            uint n = j;
            if (!every) {
                n = words[first + j];
            }
            if (n >= params.limits.x) {
                continue;
            }
            float3 there_var = light_of(lights[n], s);
            float w = bright(there_var) * lights[n].settings.y;
            if (w <= 0.0f) {
                continue;
            }
            so_far += w;
            if ((wanted < so_far) || (j == (many - 1u))) {
                weight = w;
                picked = n;
                c = there_var;
                break;
            }
        }
        if (weight <= 0.0f) {
            continue;
        }
        Light l = lights[picked];
        float visible = -1.0f;
        if (visible < 0.0f) {
            visible = 1.0f;
            if ((l.settings.z > 0.5f) && casts) {
                Aim aim = random_target(l, s.at + s.normal * 0.02f, seed);
                seed = aim.seed;
                if (!seen_buf17(words, triangles, nodes, params, l, s, aim.point)) {
                    visible = 0.0f;
                }
            }
        }
        sum = sum + c * (total / weight * visible);
    }
    result.write(float4(clamp(sum / float(params.limits.w), float3(0.0f), float3(65504.0f)), d), uint2(out));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool usable_buf18(const device S2_Node* nodes, uint count, uint2 sizes) {
    {
        if ((count == 0u) || (count >= sizes.x)) {
            return false;
        }
        if (nodes[count].info.x != (uint(1) << 31)) {
            return false;
        }
    }
    {
        uint head = head_of(count);
        if ((count == 0u) || (head >= sizes.x)) {
            return false;
        }
        uint4 info = nodes[head].info;
        {
            if (false && (((((info.x != 1095520819u) || (count > 135168u)) || (info.y > 65536u)) || (info.z > 256u)) || (info.w > 6000000u))) {
                return false;
            }
            if (((((!false) && (info.x != 1095520818u)) || (info.y == 0u)) || (info.y > sizes.y)) || (info.y > info.w / 12u)) {
                return false;
            }
            if (info.z > (info.w - (info.y * 12u)) / 4u) {
                return false;
            }
            float low = nodes[head].low.x;
            return ((((info.w / 4u + select(uint(0), uint(1), (info.w % 4u) != 0u)) <= ((sizes.x - head) - 1u)) && real(low)) && (low >= 0.0f)) && (low <= 20.0f);
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct S2_Ground {
    uint cells;
    uint side;
    uint spacing;
    uint used;
    uint slots;
    uint phases;
    uint flags;
    uint detail;
    int2 first;
    int2 shown;
    float2 phase;
    float strength;
    float padding;
    bool ok;
};

)"),
NEMI_MSL_SOURCE(R"(struct S2_Slot {
    S2_Heights d;
    uint flags;
    uint index;
    uint levels;
    uint level_count;
    uint detail;
    float2 slope;
    float2 grain_phase;
    int2 grain_key;
    float frequency;
    float amplitude;
    float bound;
    float slope_metres;
    float blend_slope;
    float level_;
    float4 rows;
    float2 phase;
    uint2 patch_;
    bool ok;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool far_cell(int2 c) {
    return (((c.x < (-100000001)) || (c.y < (-100000001))) || (c.x > 100000001)) || (c.y > 100000001);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 turned(float4 rows, float2 p) {
    return float2(dot(rows.xy, p), dot(rows.zw, p));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool detailed(S2_Slot s, float2 p, float print, float travel) {
    float2 uv = s.phase + turned(s.rows, p);
    return (real2(uv) && (largest(uv) + travel * s.frequency < 1024.0f)) && (print * s.frequency <= 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool margin(float2 part, float metres, float spacing) {
    float m = metres / spacing;
    return ((((m < 0.5f) && (part.x > m)) && (part.y > m)) && (part.x < 1.0f - m)) && (part.y < 1.0f - m);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 quarter(float2 uv, uint turn) {
    if (turn == 1u) {
        return float2(-uv.y, uv.x);
    }
    if (turn == 2u) {
        return -uv;
    }
    if (turn == 3u) {
        return float2(uv.y, -uv.x);
    }
    return uv;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float texel_buf12(const device S2_Node* nodes, uint head, uint level_, int x, int y, uint flags) {
    uint wide = word_buf0(nodes, head, level_);
    int column = wrapped(x, int(wide), (flags & 4u) != 0u);
    int row = wrapped(y, int(word_buf0(nodes, head, level_ + 1u)), (flags & 8u) != 0u);
    return float(byte_of_buf1(nodes, head, word_buf0(nodes, head, level_ + 2u), (uint(row) * wide) + uint(column))) * (1.0f / 255.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float picture_buf13(const device S2_Node* nodes, uint head, uint level_, float2 uv, uint flags) {
    float2 at = float2(select(clamp(uv.x, 0.0f, 1.0f), uv.x - floor(uv.x), (flags & 4u) != 0u), select(clamp(uv.y, 0.0f, 1.0f), uv.y - floor(uv.y), (flags & 8u) != 0u));
    float2 place = at * float2(float(word_buf0(nodes, head, level_)), float(word_buf0(nodes, head, level_ + 1u)));
    if ((flags & 3u) == 0u) {
        return texel_buf12(nodes, head, level_, int(floor(place.x)), int(floor(place.y)), flags);
    }
    float2 low = floor(place - float2(0.5f));
    float2 f = place - float2(0.5f) - low;
    int x = int(low.x);
    int y = int(low.y);
    float upper = mix(texel_buf12(nodes, head, level_, x, y, flags), texel_buf12(nodes, head, level_, x + 1, y, flags), f.x);
    return mix(upper, mix(texel_buf12(nodes, head, level_, x, y + 1, flags), texel_buf12(nodes, head, level_, x + 1, y + 1, flags), f.x), f.y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float contrast_buf14(const device S2_Node* nodes, uint head, S2_Slot s, float2 uv) {
    uint low = uint(floor(s.level_));
    uint high = min(low + 1u, s.level_count - 1u);
    float a = picture_buf13(nodes, head, s.levels + (low * 4u), uv, 13u);
    if (high == low) {
        return a;
    }
    return mix(a, picture_buf13(nodes, head, s.levels + (high * 4u), uv, 13u), s.level_ - float(low));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 material_buf15(const device S2_Node* nodes, uint head, S2_Slot s, bool plain, bool blend, float2 p) {
    float2 uv = s.phase + turned(s.rows, p);
    float2 advance = floor(uv * 0.25f);
    float2 phase = uv - advance * 4.0f;
    uint2 corner = uint2(s.patch_.x + uint(int(advance.x)), s.patch_.y + uint(int(advance.y)));
    float2 f = float2(smoothstep(0.0f, 4.0f, phase.x), smoothstep(0.0f, 4.0f, phase.y));
    float h = 0.0f;
    float b = 0.0f;
    for (uint i = uint(0), i_end5 = 4u; i < i_end5; i++) {
        uint x = i & 1u;
        uint y = i >> 1;
        float weight = select(select(1.0f - f.x, f.x, x != 0u) * select(1.0f - f.y, f.y, y != 0u), select(0.0f, 1.0f, i == 0u), plain);
        if (weight <= 0.0f) {
            continue;
        }
        uint hash = select(mixed((((corner.x + x) * ((uint(1) << 31) | 506952121u)) ^ ((corner.y + y) * ((uint(1) << 31) | 99338859u))) ^ (s.index * ((uint(1) << 31) | 1119006261u))), uint(0), plain);
        float2 at = quarter(phase - float2(float(x), float(y)) * 4.0f, hash & 3u) + float2(float((hash >> 8) & 255u), float((hash >> 16) & 255u)) / 256.0f;
        h += weight * clamp(smooth_height_buf3(nodes, head, s.d, at) * s.amplitude, -s.bound, s.bound);
        if (blend) {
            b += weight * contrast_buf14(nodes, head, s, at);
        }
    }
    return float2(clamp(h, -s.bound, s.bound), clamp(b, 0.0f, 1.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float field_buf16(const device S2_Node* nodes, uint head, S2_Slot a, S2_Slot b, bool both, bool plain, float weight, float strength, float2 p, float bound) {
    float2 one = float2(0.0f);
    float2 two = float2(0.0f);
    for (int k = 0, k_end6 = select(1, 2, both); k < k_end6; k++) {
        S2_Slot s = a;
        if (k == 1) {
            s = b;
        }
        float2 there_ = material_buf15(nodes, head, s, plain, strength > 0.0f, p);
        if (k == 0) {
            one = there_;
        } else {
            two = there_;
        }
    }
    if (!both) {
        return one.x;
    }
    float share = weight;
    if (strength > 0.0f) {
        float low = (1.0f - weight) * exp2(strength * one.y);
        float high = weight * exp2(strength * two.y);
        share = high / (low + high);
    }
    return clamp(mix(one.x, two.x, share), -bound, bound);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Slot prepared_buf17(const device S2_Node* nodes, uint head, S2_Slot slot, uint scale, bool plain, float2 p, float print, float unsure) {
    S2_Slot s = slot;
    s.ok = false;
    if (((s.flags & 1u) == 0u) || (!detailed(s, p, print, 0.0f))) {
        return s;
    }
    float2 uv = s.phase + turned(s.rows, p);
    float factor = exp2((3.0f - float(scale)) * 0.5f);
    float pitch = min(s.d.metric.x / float(s.d.wide), s.d.metric.y / float(s.d.high)) * factor;
    if (((!(pitch > 0.0f)) || (unsure >= pitch * 0.125f)) || (largest(uv) * 2.3841858e-7f * float(max(s.d.wide, s.d.high)) >= 0.125f)) {
        return s;
    }
    s.amplitude = factor * (1.0f - smoothstep(0.25f, 1.0f, max(print, unsure) / pitch));
    s.bound = s.d.bound * min(1.0f, s.amplitude);
    s.slope_metres = ((s.slope.x + s.slope.y) * s.amplitude + select(1.5f * s.bound, 0.0f, plain)) * s.frequency * 1.0001f;
    if ((s.flags & 8u) != 0u) {
        float extent = float(max(word_buf0(nodes, head, s.levels), word_buf0(nodes, head, s.levels + 1u)));
        s.blend_slope = (2.0f * extent + select(0.75f, 0.0f, plain)) * s.frequency * 1.0001f;
        s.level_ = clamp(log2(max(1.0f, print * s.frequency * extent)), 0.0f, float(s.level_count - 1u));
    }
    s.ok = ((real(s.bound) && real(s.slope_metres)) && real(s.blend_slope)) && real(s.level_);
    return s;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float out_of_ground_buf18(const device S2_Node* nodes, uint head, S2_Slot slot_a, S2_Slot slot_b, bool both, bool plain, uint scale, float weight, float strength, float2 p, float3 way, float rise, float print, float unsure, float2 part, float spacing, float farthest) {
    S2_Slot a = prepared_buf17(nodes, head, slot_a, scale, plain, p, print, unsure);
    if (!a.ok) {
        return 0.0f;
    }
    S2_Slot b = a;
    if (both) {
        b = prepared_buf17(nodes, head, slot_b, scale, plain, p, print, unsure);
        if (!b.ok) {
            return 0.0f;
        }
    }
    if ((strength > 0.0f) && (((a.flags & 8u) == 0u) || ((b.flags & 8u) == 0u))) {
        return 0.0f;
    }
    float bound = max(a.bound, b.bound);
    float slope = max(a.slope_metres, b.slope_metres) + (a.bound + b.bound) * 0.174f * strength * (a.blend_slope + b.blend_slope);
    float rate = length(way.xz);
    if (((((!(bound > 0.0f)) || (!real(slope))) || (!real(rate))) || (!real(rise))) || (rise <= 0.0f)) {
        return 0.0f;
    }
    bool one_way = rise > 1.1f * slope * rate;
    float extent = min(bound * 1.0001f / rise, farthest * 0.99999f);
    float steep = 0.0f;
    float error = 0.0f;
    float tolerance = 0.0f;
    if (!one_way) {
        error = bound * 2e-6f + (4.0f * unsure + 2e-6f / min(a.frequency, b.frequency)) * slope + 4.0f * unsure * rise;
        extent = (bound + 4.0f * error) * 1.0001f / rise;
        steep = (slope * rate + rise) * 1.0001f;
        tolerance = max(extent * 0.0001f, 8.0f * error / rise);
        if (((!real4(float4(bound, slope, farthest, error))) || (error < 0.0f)) || (!(farthest > 0.0f))) {
            return 0.0f;
        }
        if ((!(((((extent > 0.0f) && (extent < farthest * 0.99999f)) && (steep > 0.0f)) && (tolerance > 0.0f)) && (tolerance <= extent * 0.01f))) || (!real3(float3(extent, steep, tolerance)))) {
            return 0.0f;
        }
    }
    if (((((!(extent > 0.0f)) || (!real(extent))) || (!margin(part, extent * rate + print + unsure, spacing))) || (!detailed(a, p, print, extent * rate))) || (!detailed(b, p, print, extent * rate))) {
        return 0.0f;
    }
    int stage = 0;
    float t = 0.0f;
    float first = 0.0f;
    float low = 0.0f;
    float high = extent;
    int turns = 0;
    float4 now = float4(0.0f);
    float4 later[24];
    for (int i_7 = 0; i_7 < 24; i_7++) { later[i_7] = float4(0.0f); }
    int waiting = 0;
    float above = -1.0f;
    for (int round_ = 0, round__end8 = 160; round_ < round__end8; round_++) {
        float f = field_buf16(nodes, head, a, b, both, plain, weight, strength, p + way.xz * t, bound) - rise * t;
        if (!real(f)) {
            return 0.0f;
        }
        if (stage == 0) {
            if (one_way && (f <= 0.0f)) {
                return 0.0f;
            }
            first = f;
            t = extent;
            stage = 1;
            continue;
        }
        if (stage == 1) {
            if ((f > 0.0f) || ((!one_way) && (f >= (-error)))) {
                return 0.0f;
            }
            now = float4(0.0f, extent, first, f);
            stage = select(3, 2, one_way);
        } else if (stage == 2) {
            turns += 1;
            if (f > 0.0f) {
                low = t;
            } else {
                high = t;
            }
        } else {
            later[waiting] = float4(now.x, t, now.z, f);
            waiting += 1;
            now = float4(t, now.y, f, now.w);
        }
        if (stage == 2) {
            t = (low + high) * 0.5f;
            if (((turns >= 18) || (t <= low)) || (t >= high)) {
                return select(0.0f, low, high - low <= extent * 1e-5f);
            }
            continue;
        }
        bool halve = false;
        while (!halve) {
            if (turns >= 128) {
                return 0.0f;
            }
            turns += 1;
            if ((above >= 0.0f) && (above - now.y > tolerance)) {
                return 0.0f;
            }
            float most = max(max(now.z, now.w), 0.5f * (now.z + now.w + steep * (now.y - now.x))) + error;
            if (!real(most)) {
                return 0.0f;
            }
            if (most >= 0.0f) {
                t = now.x + (now.y - now.x) * 0.5f;
                if (((now.y - now.x <= tolerance * 0.25f) || (t <= now.x)) || (t >= now.y)) {
                    if (above < 0.0f) {
                        above = now.y;
                    }
                    float seen_var = select(select(-1.0f, now.x, now.z > error), now.y, now.w > error);
                    if (((seen_var > 0.0f) && (above > seen_var)) && (above - seen_var <= tolerance)) {
                        return seen_var;
                    }
                } else {
                    if (waiting >= 24) {
                        return 0.0f;
                    }
                    halve = true;
                }
            }
            if (!halve) {
                if (waiting == 0) {
                    return 0.0f;
                }
                waiting -= 1;
                now = later[waiting];
            }
        }
    }
    return 0.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Slot slot_at_buf19(const device S2_Node* nodes, uint head, S2_Ground g, uint index, uint turn, uint scale) {
    S2_Slot s = S2_Slot{no_heights(), 0u, index, 0u, 0u, 0u, float2(0.0f), float2(0.0f), int2(0, 0), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, float4(0.0f), float2(0.0f), uint2(0u, 0u), false};
    if (index >= 32u) {
        return s;
    }
    if (((g.used >> index) & 1u) == 0u) {
        return s;
    }
    uint at = g.slots + (index * 28u);
    uint words = nodes[head].info.w;
    s.flags = word_buf0(nodes, head, at);
    s.detail = word_buf0(nodes, head, at + 23u);
    bool heights = (s.flags & 1u) != 0u;
    bool grained = (s.flags & 2u) != 0u;
    if (((((((s.flags > 31u) || ((!heights) && (!grained))) || (s.detail < 2u)) || (s.detail > g.detail)) || (((s.flags & 4u) != 0u) != (heights && grained))) || (grained && (s.detail != 3u))) || (((s.flags & 24u) != 0u) && (!heights))) {
        return s;
    }
    s.d.encoding = 1u;
    s.d.mode = select(uint(0), uint(1), (s.flags & 4u) != 0u);
    s.d.wide = word_buf0(nodes, head, at + 1u);
    s.d.high = word_buf0(nodes, head, at + 2u);
    s.d.data = word_buf0(nodes, head, at + 3u);
    s.d.metric = pair_buf6(nodes, head, at + 5u);
    s.d.bound = number_buf5(nodes, head, at + 7u);
    s.slope = pair_buf6(nodes, head, at + 8u);
    if (((((!right_metric(s.d.metric)) || (!real(s.d.bound))) || (s.d.bound <= 0.0f)) || (s.d.bound > 10.0f)) || (2.0f * s.d.bound > g.padding)) {
        return s;
    }
    if (heights) {
        if (((((((s.d.wide < 2u) || (s.d.high < 2u)) || (s.d.wide > 512u)) || (s.d.high > 512u)) || (!real2(s.slope))) || (s.slope.x <= 0.0f)) || (s.slope.y <= 0.0f)) {
            return s;
        }
        uint bytes = (s.d.wide * s.d.high) * 2u;
        if ((word_buf0(nodes, head, at + 4u) != bytes) || (!inside(s.d.data, (bytes + 3u) / 4u, words))) {
            return s;
        }
    }
    if (grained) {
        s.d.seed = word_buf0(nodes, head, at + 10u);
        s.d.cell = number_buf5(nodes, head, at + 11u);
        s.d.small = number_buf5(nodes, head, at + 12u);
        s.d.large = number_buf5(nodes, head, at + 13u);
        s.d.grain = number_buf5(nodes, head, at + 14u);
        s.d.aspect = number_buf5(nodes, head, at + 15u);
        s.d.density = number_buf5(nodes, head, at + 16u);
        s.grain_key = int2(as_type<int>(word_buf0(nodes, head, at + 17u)), as_type<int>(word_buf0(nodes, head, at + 18u)));
        s.grain_phase = pair_buf6(nodes, head, at + 19u);
        if (((((((!right_grains(s.d)) || (s.d.grain > min(s.d.bound, 0.5f * s.d.cell))) || (!real2(s.grain_phase))) || (s.grain_phase.x < 0.0f)) || (s.grain_phase.y < 0.0f)) || (s.grain_phase.x >= 1.0f)) || (s.grain_phase.y >= 1.0f)) {
            return s;
        }
    }
    s.levels = word_buf0(nodes, head, at + 21u);
    s.level_count = word_buf0(nodes, head, at + 22u);
    if ((s.flags & 8u) != 0u) {
        if ((((g.flags != 1u) || (s.level_count == 0u)) || (s.level_count > 14u)) || (!inside(s.levels, s.level_count * 4u, words))) {
            return s;
        }
        uint w = word_buf0(nodes, head, s.levels);
        uint h = word_buf0(nodes, head, s.levels + 1u);
        if ((((w == 0u) || (h == 0u)) || (w > 8192u)) || (h > 8192u)) {
            return s;
        }
        for (uint i = uint(0), i_end9 = s.level_count; i < i_end9; i++) {
            uint row = s.levels + (4u * i);
            uint bytes = w * h;
            if (((((word_buf0(nodes, head, row) != w) || (word_buf0(nodes, head, row + 1u) != h)) || (word_buf0(nodes, head, row + 3u) != bytes)) || (!inside(word_buf0(nodes, head, row + 2u), (bytes + 3u) / 4u, words))) || (((w == 1u) && (h == 1u)) != ((i + 1u) == s.level_count))) {
                return s;
            }
            w = max(uint(1), w / 2u);
            h = max(uint(1), h / 2u);
        }
    } else if (s.level_count != 0u) {
        return s;
    }
    uint phase = g.phases + ((((index * 128u) + (turn * 8u)) + scale) * 8u);
    s.rows = float4(pair_buf6(nodes, head, phase), pair_buf6(nodes, head, phase + 2u));
    s.phase = pair_buf6(nodes, head, phase + 4u);
    s.patch_ = uint2(word_buf0(nodes, head, phase + 6u), word_buf0(nodes, head, phase + 7u));
    s.frequency = length(s.rows.xy);
    s.ok = ((((((real4(s.rows) && real2(s.phase)) && (s.phase.x >= 0.0f)) && (s.phase.y >= 0.0f)) && (s.phase.x < 4.0f)) && (s.phase.y < 4.0f)) && real(s.frequency)) && (s.frequency > 0.0f);
    return s;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Ground ground_at_buf20(const device S2_Node* nodes, uint head, uint at) {
    S2_Ground g = S2_Ground{0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, int2(0, 0), int2(0, 0), float2(0.0f), 0.0f, 0.0f, false};
    uint words = nodes[head].info.w;
    if ((!inside(at, 24u, words)) || (word_buf0(nodes, head, at) != 1u)) {
        return g;
    }
    g.cells = word_buf0(nodes, head, at + 1u);
    uint count = word_buf0(nodes, head, at + 2u);
    g.side = word_buf0(nodes, head, at + 3u);
    g.first = int2(as_type<int>(word_buf0(nodes, head, at + 4u)), as_type<int>(word_buf0(nodes, head, at + 5u)));
    g.spacing = word_buf0(nodes, head, at + 6u);
    g.shown = int2(as_type<int>(word_buf0(nodes, head, at + 7u)), as_type<int>(word_buf0(nodes, head, at + 8u)));
    g.phase = float2(float(word_buf0(nodes, head, at + 9u)), float(word_buf0(nodes, head, at + 10u)));
    g.used = word_buf0(nodes, head, at + 12u);
    g.strength = number_buf5(nodes, head, at + 13u);
    g.detail = word_buf0(nodes, head, at + 14u);
    g.slots = word_buf0(nodes, head, at + 15u);
    g.phases = word_buf0(nodes, head, at + 18u);
    g.flags = word_buf0(nodes, head, at + 21u);
    g.padding = number_buf5(nodes, head, at + 22u);
    if (((((((g.side < 8u) || (g.side > 1024u)) || (count != (g.side * g.side))) || (g.spacing < 10u)) || (g.spacing > 100000u)) || far_cell(g.first)) || far_cell(g.shown)) {
        return g;
    }
    if ((((((g.phase.x >= float(g.spacing)) || (g.phase.y >= float(g.spacing))) || (g.used == 0u)) || (!real(g.strength))) || (g.strength < 0.0f)) || (g.strength > 8.0f)) {
        return g;
    }
    if (((((((g.detail < 2u) || (g.detail > 3u)) || (g.flags > 1u)) || (!real(g.padding))) || (g.padding <= 0.0f)) || (g.padding > nodes[head].low.x)) || (word_buf0(nodes, head, at + 23u) != 0u)) {
        return g;
    }
    if ((((word_buf0(nodes, head, at + 16u) != 32u) || (word_buf0(nodes, head, at + 17u) != 28u)) || (word_buf0(nodes, head, at + 19u) != 4096u)) || (word_buf0(nodes, head, at + 20u) != 8u)) {
        return g;
    }
    g.ok = (inside(g.cells, count, words) && inside(g.slots, 896u, words)) && inside(g.phases, 32768u, words);
    return g;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Raised over_ground_buf21(const device S2_Node* nodes, uint head, uint triangle, float u, float v, float base, float limit, float2 cone, float3 corner, float3 e1, float3 e2, float3 way) {
    S2_Raised s = flat();
    uint4 info = nodes[head].info;
    uint at = triangle * 12u;
    if (((triangle >= info.y) || (!inside(at, 12u, info.w))) || ((~word_buf0(nodes, head, at)) != 3u)) {
        return s;
    }
    S2_Ground g = ground_at_buf20(nodes, head, word_buf0(nodes, head, at + 7u));
    if (!g.ok) {
        return s;
    }
    float3 face = cross(e1, e2);
    float n2 = dot(face, face);
    if ((!real(n2)) || (n2 <= 1e-20f)) {
        return s;
    }
    float3 normal = face / sqrt(n2);
    float3 toward = -way;
    float up = dot(toward, normal);
    if ((((normal.y <= 0.99f) || (up < 0.6f)) || (!real3(toward))) || (abs(dot(toward, toward) - 1.0f) > 0.001f)) {
        return s;
    }
    float2 p = (corner + e1 * u + e2 * v).xz;
    float spacing = float(g.spacing) * 0.01f;
    float2 place = (p + g.phase * 0.01f) / spacing;
    float2 cell = floor(place);
    float2 part = place - cell;
    if ((!real2(place)) || (largest(cell) > 200000000.0f)) {
        return s;
    }
    int x = int(cell.x) + g.shown.x - g.first.x;
    int y = int(cell.y) + g.shown.y - g.first.y;
    if ((((x < 0) || (y < 0)) || (x >= int(g.side))) || (y >= int(g.side))) {
        return s;
    }
    uint what = word_buf0(nodes, head, (g.cells + (uint(y) * g.side)) + uint(x));
    if (what > 67108863u) {
        return s;
    }
    uint under = what & 31u;
    uint over = (what >> 5) & 31u;
    uint weight = (what >> 10) & 255u;
    uint turn = (what >> 18) & 15u;
    uint scale = (what >> 22) & 7u;
    bool plain = (what & 33554432u) != 0u;
    bool both = ((weight > 0u) && (weight < 255u)) && (under != over);
    if ((((g.used >> under) & 1u) == 0u) || (((g.used >> over) & 1u) == 0u)) {
        return s;
    }
    S2_Slot slot = slot_at_buf19(nodes, head, g, select(under, over, weight == 255u), turn, scale);
    if (!slot.ok) {
        return s;
    }
    float unsure = largest(p) * 2.3841858e-7f;
    float print = max(2.0f * wide_at(cone, base, limit) / up, unsure);
    s.farthest = base - 0.001f;
    if (((!real(print)) || (print < 0.0f)) || (s.farthest <= 0.0f)) {
        return s;
    }
    s.most = g.padding;
    if ((both || (!plain)) || (scale != 3u)) {
        S2_Slot other = slot;
        if (both) {
            other = slot_at_buf19(nodes, head, g, over, turn, scale);
            if (!other.ok) {
                return s;
            }
        }
        s.raised = out_of_ground_buf18(nodes, head, slot, other, both, plain, scale, float(weight) / 255.0f, select(0.0f, g.strength, both), p, toward, up / normal.y, print, unsure, part, spacing, s.farthest);
        return s;
    }
    S2_Heights d = slot.d;
    s.d = d;
    s.uv = slot.phase + turned(slot.rows, p);
    if ((slot.flags & 1u) != 0u) {
        float pitch = min(d.metric.x / float(d.wide), d.metric.y / float(d.high));
        if (((unsure >= pitch * 0.125f) || (!margin(part, d.bound / 0.6f + print + unsure, spacing))) || (!detailed(slot, p, print, d.bound / 0.6f))) {
            return s;
        }
        S2_Axes by = axes(e1, e2, turned(slot.rows, e1.xz) * d.metric, turned(slot.rows, e2.xz) * d.metric, normal);
        if (!by.ok) {
            return s;
        }
        s.fade = 1.0f - smoothstep(0.25f, 1.0f, max(print, largest(s.uv * d.metric) * 2.3841858e-7f) / pitch);
        s.raised = out_of_heights_buf9(nodes, head, d, s.uv, float3(dot(toward, by.u), dot(toward, by.v), up), s.fade, s.farthest);
        if (s.raised < 0.0f) {
            return s;
        }
    }
    if ((((slot.flags & 2u) != 0u) && (turn == 0u)) && (normal.y > 0.99999f)) {
        float guard = 2.0f * d.cell + select(0.0f, d.bound / 0.6f, (slot.flags & 4u) != 0u);
        if ((unsure < d.cell * 0.125f) && margin(part, guard + print + unsure, spacing)) {
            S2_Axes by = axes(e1, e2, e1.xz, e2.xz, normal);
            s.way = float3(dot(toward, by.u), dot(toward, by.v), up);
            if ((by.ok && real3(s.way)) && (abs(dot(s.way, s.way) - 1.0f) <= 0.001f)) {
                s.grains = true;
                s.on_heights = (slot.flags & 4u) != 0u;
                s.key = slot.grain_key;
                s.lattice = p / d.cell + slot.grain_phase;
                s.across = turned(slot.rows, by.u.xz);
                s.along = turned(slot.rows, by.v.xz);
                s.print = print;
            }
        }
    }
    return s;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float lifted_buf22(const device S2_Node* nodes, uint head, uint triangle, float u, float v, float base, float limit, float padding, float2 cone, float3 corner, float3 e1, float3 e2, float3 way) {
    uint kind = ~word_buf0(nodes, head, triangle * 12u);
    S2_Raised s = flat();
    {
        if (kind == 3u) {
            s = over_ground_buf21(nodes, head, triangle, u, v, base, limit, cone, corner, e1, e2, way);
        }
    }
    {
        if (kind == 2u) {
            s = over_heights_buf11(nodes, head, triangle, u, v, base, limit, cone, e1, e2, way);
        }
    }
    if ((kind == 1u) && (padding > 0.0f)) {
        s = over_plane_buf8(nodes, head, triangle, u, v, base, limit, cone, e1, e2, way);
    }
    float raised = s.raised;
    if (s.grains) {
        raised = with_grains_buf4(nodes, head, s);
    }
    if (((!real(raised)) || (raised <= 0.0f)) || (raised > s.most)) {
        return base;
    }
    float right = base - raised;
    return select(base, right, (right > 0.001f) && (right <= base));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool there_buf23(const device S2_Node* nodes, uint head, uint triangle, float u, float v, float hit, float limit, float2 cone, float3 e1, float3 e2, float3 way) {
    uint4 info = nodes[head].info;
    if (triangle >= info.y) {
        return false;
    }
    uint at = triangle * 12u;
    uint image = word_buf0(nodes, head, at);
    if (((((~image) == 0u) || ((~image) == 1u)) || (true && ((~image) == 3u))) || (true && ((~image) == 2u))) {
        return true;
    }
    if (image >= info.z) {
        return false;
    }
    uint about = (info.y * 12u) + (image * 4u);
    uint levels = word_buf0(nodes, head, about);
    uint count = word_buf0(nodes, head, about + 1u);
    uint flags = word_buf0(nodes, head, about + 2u);
    float2 a = pair_buf6(nodes, head, at + 1u);
    float2 b = pair_buf6(nodes, head, at + 3u);
    float2 c = pair_buf6(nodes, head, at + 5u);
    float2 uv = a * (1.0f - u - v) + b * u + c * v;
    float own = clamp(number_buf5(nodes, head, at + 7u) * (1.0f - u - v) + number_buf5(nodes, head, at + 8u) * u + number_buf5(nodes, head, at + 9u) * v, 0.0f, 1.0f);
    float level_ = 0.0f;
    if (((flags & 3u) == 2u) && (count > 1u)) {
        float2 size_ = float2(float(word_buf0(nodes, head, levels)), float(word_buf0(nodes, head, levels + 1u)));
        level_ = clamp(level_of(e1, e2, way, b - a, c - a, size_, hit, limit, cone), 0.0f, float(count - 1u));
    }
    uint low = uint(floor(level_));
    uint high = min(low + 1u, count - 1u);
    float alpha = picture_buf13(nodes, head, levels + (low * 4u), uv, flags);
    if (high != low) {
        alpha = mix(alpha, picture_buf13(nodes, head, levels + (high * 4u), uv, flags), level_ - float(low));
    }
    return alpha * own * number_buf5(nodes, head, at + 10u) >= number_buf5(nodes, head, at + 11u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float trace_buf24(const device S2_Node* nodes, const device S2_Triangle* triangles, uint count, float3 from, float3 way, float limit, float2 cone, bool any_) {
    float best = limit;
    if (count == 0u) {
        return best;
    }
    uint head = head_of(count);
    float padding = 0.0f;
    {
        padding = nodes[head].low.x;
    }
    uint stack[64];
    for (int i_10 = 0; i_10 < 64; i_10++) { stack[i_10] = uint(0); }
    int depth = 1;
    while (depth > 0) {
        depth -= 1;
        uint i = stack[depth];
        if (i >= count) {
            continue;
        }
        if (!crosses(from, way, nodes[i].low.xyz, nodes[i].high.xyz, best + padding)) {
            continue;
        }
        uint4 info = nodes[i].info;
        if (info.w == 0u) {
            bool two = (~info.y) != 0u;
            if (depth + select(1, 2, two) <= 64) {
                if (two) {
                    stack[depth] = info.y;
                    depth += 1;
                }
                stack[depth] = info.x;
                depth += 1;
            }
            continue;
        }
        {
            uint total = nodes[head].info.y;
            if ((info.z > total) || (info.w > (total - info.z))) {
                continue;
            }
        }
        for (uint j = info.z, j_end11 = (info.z + info.w); j < j_end11; j++) {
            float3 corner = triangles[j].a.xyz;
            float3 e1 = triangles[j].b.xyz - corner;
            float3 e2 = triangles[j].c.xyz - corner;
            float3 p = cross(way, e2);
            float det = dot(e1, p);
            if (abs(det) < 1e-10f) {
                continue;
            }
            float inverse = 1.0f / det;
            float3 s = from - corner;
            float u = dot(s, p) * inverse;
            if ((u < (-5e-7f)) || (u > 1.0000005f)) {
                continue;
            }
            float3 q = cross(s, e1);
            float v = dot(way, q) * inverse;
            if ((v < (-5e-7f)) || (u + v > 1.0000005f)) {
                continue;
            }
            float hit = dot(e2, q) * inverse;
            if (!((hit > 0.001f) && (hit < best + padding))) {
                continue;
            }
            {
                if (!there_buf23(nodes, head, j, u, v, hit, limit, cone, e1, e2, way)) {
                    continue;
                }
                hit = lifted_buf22(nodes, head, j, u, v, hit, limit, padding, cone, corner, e1, e2, way);
            }
            if ((hit > 0.001f) && (hit < best)) {
                best = hit;
                if (any_) {
                    return best;
                }
            }
        }
    }
    return best;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool seen_buf25(const device uint* words, const device S2_Triangle* triangles, const device S2_Node* nodes, S3_Screen params, Light l, Surface s, float3 target_) {
    float3 from = s.at + s.normal * 0.02f;
    float3 way = target_ - from;
    float far = length(way);
    if (far <= 0.05f) {
        return true;
    }
    float limit = far - 0.03f;
    return trace_buf24(nodes, triangles, params.control.x, from, way / far, limit, float2(s.print, luma_size(l.settings, l.what.z)), true) >= limit;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool usable_buf26(const device S2_Node* nodes, uint count, uint2 sizes) {
    {
        uint head = head_of(count);
        if ((count == 0u) || (head >= sizes.x)) {
            return false;
        }
        uint4 info = nodes[head].info;
        {
            if (true && (((((info.x != 1095520819u) || (count > 135168u)) || (info.y > 65536u)) || (info.z > 256u)) || (info.w > 6000000u))) {
                return false;
            }
            if (((((!true) && (info.x != 1095520818u)) || (info.y == 0u)) || (info.y > sizes.y)) || (info.y > info.w / 12u)) {
                return false;
            }
            if (info.z > (info.w - (info.y * 12u)) / 4u) {
                return false;
            }
            float low = nodes[head].low.x;
            return ((((info.w / 4u + select(uint(0), uint(1), (info.w % 4u) != 0u)) <= ((sizes.x - head) - 1u)) && real(low)) && (low >= 0.0f)) && (low <= 20.0f);
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> result [[texture(0)]], texture2d<float> depth [[texture(1)]], texture2d<float> colours [[texture(2)]], texture2d<float> normals [[texture(3)]], texture2d<float> own_depth [[texture(4)]], texture2d<float> half_ [[texture(5)]], texture2d<float> atlas [[texture(6)]], texture2d_array<float> table [[texture(7)]], const device Light* lights [[buffer(0)]], const device uint* words [[buffer(1)]], const device S2_Triangle* triangles [[buffer(2)]], const device S2_Node* nodes [[buffer(3)]], constant S3_Screen& params [[buffer(8)]]) {
    constexpr sampler nearest_clamp(filter::nearest, mip_filter::nearest, address::clamp_to_edge);
    uint i = id.x;
    if (i >= params.limits.z) {
        return;
    }
    int2 out = int2(int(i % params.control.z), int(i / params.control.z));
    float4 nothing = float4(0.0f);
    if (!usable_buf26(nodes, params.control.x, params.sizes.xy)) {
        result.write(nothing, uint2(out));
        return;
    }
    uint mode = select(uint(0), params.limits.y, params.limits.w == 0u);
    int2 pixel = out;
    if (mode == 1u) {
        pixel = int2(min(out.x * 2 + int(params.control.y & 1u), int(params.size_.x) - 1), min(out.y * 2 + int((params.control.y >> 1) & 1u), int(params.size_.y) - 1));
    }
    float2 uv = (float2(float(pixel.x), float(pixel.y)) + float2(0.5f)) / params.size_.xy;
    bool flipped = params.eye.w > 0.5f;
    bool from_zero = params.control.w != 0u;
    float d = depth_at(depth, nearest_clamp, uv, flipped);
    if ((d >= 0.99999f) || (d <= 0.0f)) {
        result.write(nothing, uint2(out));
        return;
    }
    float4 dark = float4(0.0f, 0.0f, 0.0f, d);
    if (params.limits.x == 0u) {
        result.write(dark, uint2(out));
        return;
    }
    Surface s = Surface{world_at(params.inverse, uv, d, from_zero), float3(0.0f, 1.0f, 0.0f), float3(0.0f), float3(0.0f), 0.0f, 1.0f, 0.0f};
    {
        float beside = length(world_at(params.inverse, uv + float2(1.0f / params.size_.x, 0.0f), d, from_zero) - s.at);
        float above = length(world_at(params.inverse, uv + float2(0.0f, 1.0f / params.size_.y), d, from_zero) - s.at);
        s.print = 0.5f * max(beside, above);
        if (!real(s.print)) {
            result.write(nothing, uint2(out));
            return;
        }
    }
    {
        float own = depth_at(own_depth, nearest_clamp, uv, flipped);
        float2 at = texture_uv(uv, flipped);
        float4 material_var = colours.sample(nearest_clamp, at, level(0.0f));
        float4 surface = normals.sample(nearest_clamp, at, level(0.0f));
        float n2 = dot(surface.xyz, surface.xyz);
        float3 eye = params.eye.xyz - s.at;
        float v2 = dot(eye, eye);
        if (((((own >= 0.99999f) || (abs(own - d) > 0.008f)) || (n2 < 0.25f)) || (!finite4(surface))) || (v2 < 1e-8f)) {
            result.write(dark, uint2(out));
            return;
        }
        s.normal = surface.xyz / sqrt(n2);
        s.eye = eye / sqrt(v2);
        s.base = clamp(material_var.xyz, float3(0.0f), float3(1.0f));
        s.metallic = clamp(material_var.w, 0.0f, 1.0f);
        s.rough = clamp(surface.w, 0.045f, 1.0f);
    }
    uint cells = (params.dims.x * params.dims.y) * params.dims.z;
    float3 grid = floor((s.at - params.origin.xyz) / params.cell.xyz);
    int3 cell = int3(int(grid.x), int(grid.y), int(grid.z));
    bool every = (((((cell.x < 0) || (cell.y < 0)) || (cell.z < 0)) || (cell.x >= int(params.dims.x))) || (cell.y >= int(params.dims.y))) || (cell.z >= int(params.dims.z));
    uint first = uint(0);
    uint many = uint(0);
    if (every && (params.cell.w > 0.5f)) {
        every = false;
    } else if (!every) {
        uint e = (uint(cell.x) + (params.dims.x * (uint(cell.y) + (params.dims.y * uint(cell.z))))) * 4u;
        first = (cells * 4u) + words[e];
        many = words[e + 1u];
        every = (words[e + 3u] & 1u) != 0u;
    }
    if (every) {
        many = params.limits.x;
    }
    bool casts = params.control.x != 0u;
    if (params.limits.w == 0u) {
        uint seed = ((i + 1u) * ((uint(1) << 31) | 506952113u)) ^ ((params.control.y + 1u) * ((uint(1) << 31) | 99338871u));
        if (seed == 0u) {
            seed = 1u;
        }
        float far = length(params.eye.xyz - s.at);
        float3 offset = float3(0.0f);
        if (mode == 1u) {
            uint h = ((uint(out.x) * 73856093u) ^ (uint(out.y) * 19349663u)) ^ ((uint(1) << 31) | 506952121u);
            if (h == 0u) {
                h = 1u;
            }
            uint a = next(h);
            uint b = next(a);
            offset = float3(unit(a), unit(b), unit(next(b)));
        }
        float3 sum = float3(0.0f);
        float3 shadowed = float3(0.0f);
        float lit = 0.0f;
        float total = 0.0f;
        for (int turn = 0, turn_end12 = 2; turn < turn_end12; turn++) {
            for (uint j = uint(0), j_end13 = many; j < j_end13; j++) {
                uint n = j;
                if (!every) {
                    n = words[first + j];
                }
                if (n >= params.limits.x) {
                    continue;
                }
                Light l = lights[n];
                bool shadow = l.settings.z > 0.5f;
                if ((!shadow) && ((mode == 1u) || (turn == 1))) {
                    continue;
                }
                float3 c = light_of(l, s);
                if (!(max(c.x, max(c.y, c.z)) > 0.0f)) {
                    continue;
                }
                float w = bright(c);
                if (mode == 1u) {
                    total += w;
                }
                if (shadow && casts) {
                    if ((mode == 2u) && (turn == 0)) {
                        shadowed = shadowed + c;
                        continue;
                    }
                    float3 from = s.at + s.normal * 0.02f;
                    Aim aim = Aim{luma_point(l.place, l.way, l.what.z, from), seed};
                    if (mode == 1u) {
                        aim.point = target_of(l, from, fract(offset + fract(float3(0.5f) + float3(0.8191725f, 0.67104363f, 0.5497005f) * float((params.control.y & 1023u) + (n * 7u)))));
                    } else if (false) {
                    }
                    if (!seen_buf25(words, triangles, nodes, params, l, s, aim.point)) {
                        continue;
                    }
                }
                lit += w;
                sum = sum + c;
            }
            if (((turn == 1) || (mode != 2u)) || (!(max(shadowed.x, max(shadowed.y, shadowed.z)) > 0.0f))) {
                break;
            }
            float share = half_shadow(params, pixel, far, half_);
            if (share >= 0.0f) {
                sum = sum + shadowed * share;
                break;
            }
        }
        if (mode == 1u) {
            float share = -1.0f;
            if (total > 0.0f) {
                share = lit / total;
            }
            float4 c = params.before * float4(s.at, 1.0f);
            if (((share >= 0.0f) && (params.before_eye.w > 0.5f)) && (c.w > 1e-5f)) {
                float2 at = c.xy / c.w * 0.5f + float2(0.5f);
                if (((at.x > 0.0f) && (at.y > 0.0f)) && within(at)) {
                    int2 size_ = int2(int(half_.get_width()), int(half_.get_height()));
                    float4 h = half_.read(uint2(int2(min(int(at.x * params.size_.x * 0.5f), size_.x - 1), min(int(at.y * params.size_.y * 0.5f), size_.y - 1))));
                    float there_var = length(s.at - params.before_eye.xyz);
                    if ((h.x >= 0.0f) && (abs(h.y - there_var) < 0.02f * there_var + 0.02f)) {
                        share = mix(h.x, share, 0.15f);
                    }
                }
            }
            result.write(float4(share, far, 0.0f, 0.0f), uint2(out));
            return;
        }
        result.write(float4(clamp(sum, float3(0.0f), float3(65504.0f)), d), uint2(out));
        return;
    }
    float total = 0.0f;
    for (uint j = uint(0), j_end14 = many; j < j_end14; j++) {
        uint n = j;
        if (!every) {
            n = words[first + j];
        }
        if (n >= params.limits.x) {
            continue;
        }
        total += bright(light_of(lights[n], s)) * lights[n].settings.y;
    }
    if ((!(total > 0.0f)) || (!real(total))) {
        result.write(dark, uint2(out));
        return;
    }
    uint seed = ((i + 1u) * 747796405u) ^ ((params.control.y + 1u) * ((uint(1) << 31) | 743852805u));
    if (seed == 0u) {
        seed = 1u;
    }
    float3 sum = float3(0.0f);
    for (uint k = uint(0), k_end15 = params.limits.w; k < k_end15; k++) {
        seed = next(seed);
        float wanted = unit(seed) * total;
        float so_far = 0.0f;
        float weight = 0.0f;
        uint picked = uint(0);
        float3 c = float3(0.0f);
        for (uint j = uint(0), j_end16 = many; j < j_end16; j++) {
            uint n = j;
            if (!every) {
                n = words[first + j];
            }
            if (n >= params.limits.x) {
                continue;
            }
            float3 there_var = light_of(lights[n], s);
            float w = bright(there_var) * lights[n].settings.y;
            if (w <= 0.0f) {
                continue;
            }
            so_far += w;
            if ((wanted < so_far) || (j == (many - 1u))) {
                weight = w;
                picked = n;
                c = there_var;
                break;
            }
        }
        if (weight <= 0.0f) {
            continue;
        }
        Light l = lights[picked];
        float visible = -1.0f;
        if (visible < 0.0f) {
            visible = 1.0f;
            if ((l.settings.z > 0.5f) && casts) {
                Aim aim = random_target(l, s.at + s.normal * 0.02f, seed);
                seed = aim.seed;
                if (!seen_buf25(words, triangles, nodes, params, l, s, aim.point)) {
                    visible = 0.0f;
                }
            }
        }
        sum = sum + c * (total / weight * visible);
    }
    result.write(float4(clamp(sum / float(params.limits.w), float3(0.0f), float3(65504.0f)), d), uint2(out));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool usable_buf26(const device S2_Node* nodes, uint count, uint2 sizes) {
    {
        if ((count == 0u) || (count >= sizes.x)) {
            return false;
        }
        if (nodes[count].info.x != (uint(1) << 31)) {
            return false;
        }
    }
    {
        uint head = head_of(count);
        if ((count == 0u) || (head >= sizes.x)) {
            return false;
        }
        uint4 info = nodes[head].info;
        {
            if (true && (((((info.x != 1095520819u) || (count > 135168u)) || (info.y > 65536u)) || (info.z > 256u)) || (info.w > 6000000u))) {
                return false;
            }
            if (((((!true) && (info.x != 1095520818u)) || (info.y == 0u)) || (info.y > sizes.y)) || (info.y > info.w / 12u)) {
                return false;
            }
            if (info.z > (info.w - (info.y * 12u)) / 4u) {
                return false;
            }
            float low = nodes[head].low.x;
            return ((((info.w / 4u + select(uint(0), uint(1), (info.w % 4u) != 0u)) <= ((sizes.x - head) - 1u)) && real(low)) && (low >= 0.0f)) && (low <= 20.0f);
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct S4_Face {
    float4 right;
    float4 up;
    float4 forward;
    float4 params;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool known(float3 d) {
    float most = max(max(abs(d.x), abs(d.y)), abs(d.z));
    return ((((as_type<uint>(d.x) & 2147483647u) <= 2139095039u) && ((as_type<uint>(d.y) & 2147483647u) <= 2139095039u)) && ((as_type<uint>(d.z) & 2147483647u) <= 2139095039u)) && (most > 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int face_of(float3 d) {
    float3 a = abs(d);
    if ((a.x >= a.y) && (a.x >= a.z)) {
        return select(1, 0, d.x >= 0.0f);
    }
    if (a.y >= a.z) {
        return select(3, 2, d.y >= 0.0f);
    }
    return select(5, 4, d.z >= 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 projected(S4_Face f, float3 d) {
    float z = dot(f.forward.xyz, d);
    float near = f.params.x;
    float far = f.params.y;
    if ((f.params.w < 0.0f) || (!(((((z >= near) && (z <= far)) && (near > 0.0f)) && (far > near)) && (f.params.z > 0.0f)))) {
        return float4(0.0f);
    }
    float2 uv = float2(dot(f.right.xyz, d), dot(f.up.xyz, d)) / (z * f.params.z) * 0.5f + float2(0.5f);
    float depth = far / (far - near) * (1.0f - near / z);
    return float4(uv, depth, select(0.0f, 1.0f, ((abs(uv.x) <= 1000000.0f) && (abs(uv.y) <= 1000000.0f)) && (abs(depth) <= 1000000.0f)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float stored(float4 plan, int layer, int2 at, texture2d<float> atlas, texture2d_array<float> table) {
    if ((((((layer < 0) || (layer >= 16)) || (at.x < 0)) || (at.y < 0)) || (at.x >= 16384)) || (at.y >= 16384)) {
        return -1.0f;
    }
    int2 page = int2(at.x / 128, at.y / 128);
    float4 e = floor(table.read(uint2(page), uint(layer)) * 255.0f + float4(0.5f));
    int slot = int(e.x) + int(e.y) * 256;
    int columns = int(plan.x);
    int rows = int(plan.y);
    if (((((((columns < 1) || (rows < 1)) || (e.w < 128.0f)) || (e.z != 0.0f)) || (slot < 0)) || (slot >= int(plan.z))) || (slot >= columns * rows)) {
        return -1.0f;
    }
    int row = slot / columns;
    int y = at.y - page.y * 128;
    float z = atlas.read(uint2(int2((slot % columns) * 128 + at.x - page.x * 128, select((rows - 1 - row) * 128 + y, row * 128 + 127 - y, plan.w > 0.5f)))).x;
    return select(-1.0f, z, (z >= 0.0f) && (z <= 1.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint head_of(uint count_var) {
    return count_var;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float trace_buf0(const device S2_Node* nodes, const device S2_Triangle* triangles, uint count_var, float3 from, float3 way, float limit, float2 cone, bool any_) {
    float best = limit;
    if (count_var == 0u) {
        return best;
    }
    uint head = head_of(count_var);
    float padding = 0.0f;
    uint stack[64];
    for (int i_3 = 0; i_3 < 64; i_3++) { stack[i_3] = uint(0); }
    int depth = 1;
    while (depth > 0) {
        depth -= 1;
        uint i = stack[depth];
        if (i >= count_var) {
            continue;
        }
        if (!crosses(from, way, nodes[i].low.xyz, nodes[i].high.xyz, best + padding)) {
            continue;
        }
        uint4 info = nodes[i].info;
        if (info.w == 0u) {
            bool two = (~info.y) != 0u;
            if (depth + select(1, 2, two) <= 64) {
                if (two) {
                    stack[depth] = info.y;
                    depth += 1;
                }
                stack[depth] = info.x;
                depth += 1;
            }
            continue;
        }
        for (uint j = info.z, j_end4 = (info.z + info.w); j < j_end4; j++) {
            float3 corner = triangles[j].a.xyz;
            float3 e1 = triangles[j].b.xyz - corner;
            float3 e2 = triangles[j].c.xyz - corner;
            float3 p = cross(way, e2);
            float det = dot(e1, p);
            if (abs(det) < 1e-10f) {
                continue;
            }
            float inverse = 1.0f / det;
            float3 s = from - corner;
            float u = dot(s, p) * inverse;
            if ((u < (-5e-7f)) || (u > 1.0000005f)) {
                continue;
            }
            float3 q = cross(s, e1);
            float v = dot(way, q) * inverse;
            if ((v < (-5e-7f)) || (u + v > 1.0000005f)) {
                continue;
            }
            float hit = dot(e2, q) * inverse;
            if (!((hit > 0.001f) && (hit < best + padding))) {
                continue;
            }
            if ((hit > 0.001f) && (hit < best)) {
                best = hit;
                if (any_) {
                    return best;
                }
            }
        }
    }
    return best;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void count_buf2(const device uint* words, S3_Screen params, uint what) {
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 numbers4_buf3(const device uint* words, uint i) {
    return float4(as_type<float>(words[i * 4u]), as_type<float>(words[(i * 4u) + 1u]), as_type<float>(words[(i * 4u) + 2u]), as_type<float>(words[(i * 4u) + 3u]));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S4_Face face_at_buf4(const device uint* words, uint from, int i) {
    uint row = (from + 2u) + (uint(i) * 4u);
    return S4_Face{numbers4_buf3(words, row), numbers4_buf3(words, row + 1u), numbers4_buf3(words, row + 2u), numbers4_buf3(words, row + 3u)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float through_map_buf5(const device uint* words, uint from, float3 at, texture2d<float> atlas, texture2d_array<float> table) {
    float4 place = numbers4_buf3(words, from);
    float4 plan = numbers4_buf3(words, from + 1u);
    if ((place.w != 1.0f) && (place.w != 2.0f)) {
        return -1.0f;
    }
    bool all_round = place.w == 2.0f;
    float3 delta = at - place.xyz;
    if ((!known(delta)) && (all_round || (!(length(delta) >= 0.0f)))) {
        return -1.0f;
    }
    int face = select(0, face_of(delta), all_round);
    S4_Face own = face_at_buf4(words, from, face);
    float4 p = projected(own, delta);
    if (((((p.w == 0.0f) || (p.x < 0.0f)) || (p.y < 0.0f)) || (p.x > 1.0f)) || (p.y > 1.0f)) {
        return -1.0f;
    }
    float far = length(delta);
    float2 centre = p.xy * 16384.0f - float2(0.5f);
    float2 low = floor(centre);
    float sum = 0.0f;
    float weight = 0.0f;
    for (int i = 0, i_end5 = 16; i < i_end5; i++) {
        int x = int(low.x) + (i % 4) - 1;
        int y = int(low.y) + i / 4 - 1;
        float w = max(0.0f, 2.0f - abs(float(x) - centre.x)) * max(0.0f, 2.0f - abs(float(y) - centre.y));
        if (w <= 0.0f) {
            continue;
        }
        float layer = own.params.w;
        int2 tap = int2(x, y);
        float depth = p.z;
        if (all_round) {
            float2 q = (float2(float(x), float(y)) + float2(0.5f)) * 2.0f / 16384.0f - float2(1.0f);
            float3 ray = own.forward.xyz + own.right.xyz * q.x + own.up.xyz * q.y;
            if (!known(ray)) {
                return -1.0f;
            }
            int other = face_of(ray);
            S4_Face f = face_at_buf4(words, from, other);
            float4 there = projected(f, normalize(ray) * far);
            if (there.w == 0.0f) {
                return -1.0f;
            }
            layer = f.params.w;
            depth = there.z;
            if (other != face) {
                tap = int2(int(clamp(there.x * 16384.0f, 0.0f, 16383.0f)), int(clamp(there.y * 16384.0f, 0.0f, 16383.0f)));
            }
        }
        float z = stored(plan, int(layer), tap, atlas, table);
        if ((z < 0.0f) || (!((depth >= 0.0f) && (depth <= 1.0f)))) {
            return -1.0f;
        }
        if (z >= depth) {
            sum += w;
        }
        weight += w;
    }
    if (weight > 0.0f) {
        return sum / weight;
    }
    return -1.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 words4_buf6(const device uint* words, uint i) {
    return uint4(words[i * 4u], words[(i * 4u) + 1u], words[(i * 4u) + 2u], words[(i * 4u) + 3u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float known_shadow_buf7(const device uint* words, S3_Screen params, uint id, Light l, Surface s, texture2d<float> atlas, texture2d_array<float> table) {
    if (l.settings.z <= 0.5f) {
        count_buf2(words, params, 3u);
        return 1.0f;
    }
    uint base = params.sizes.z;
    uint4 head = words4_buf6(words, base);
    if (((((head.x != 1u) || (head.y != params.limits.x)) || (id >= head.y)) || (head.z > 16u)) || (head.w != (48u + (32u * head.y)))) {
        count_buf2(words, params, 5u);
        return -1.0f;
    }
    uint4 key = words4_buf6(words, (base + 3u) + (id * 2u));
    uint4 route = words4_buf6(words, (base + 4u) + (id * 2u));
    if ((((key.x != l.what.x) || (key.y != l.what.y)) || (route.z != id)) || (route.w != l.what.z)) {
        count_buf2(words, params, 5u);
        return -1.0f;
    }
    if (route.x == 4u) {
        count_buf2(words, params, 3u);
        return 1.0f;
    }
    if (((((route.x == 2u) || (route.x > 4u)) || (route.y >= head.z)) || (route.w > 1u)) || ((key.z == 0u) && (key.w == 0u))) {
        count_buf2(words, params, 2u);
        return -1.0f;
    }
    float visible = through_map_buf5(words, (base + head.w / 16u) + (route.y * 26u), s.at + s.normal * 0.02f, atlas, table);
    count_buf2(words, params, select(uint(1), uint(0), visible >= 0.0f));
    return visible;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool usable_buf8(const device S2_Node* nodes, uint count_var, uint2 sizes) {
    return true;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> result [[texture(0)]], texture2d<float> depth [[texture(1)]], texture2d<float> colours [[texture(2)]], texture2d<float> normals [[texture(3)]], texture2d<float> own_depth [[texture(4)]], texture2d<float> half_ [[texture(5)]], texture2d<float> atlas [[texture(6)]], texture2d_array<float> table [[texture(7)]], const device Light* lights [[buffer(0)]], const device uint* words [[buffer(1)]], const device S2_Triangle* triangles [[buffer(2)]], const device S2_Node* nodes [[buffer(3)]], constant S3_Screen& params [[buffer(8)]]) {
    constexpr sampler nearest_clamp(filter::nearest, mip_filter::nearest, address::clamp_to_edge);
    uint i = id.x;
    if (i >= params.limits.z) {
        return;
    }
    int2 out = int2(int(i % params.control.z), int(i / params.control.z));
    float4 nothing = float4(0.0f);
    if (!usable_buf8(nodes, params.control.x, params.sizes.xy)) {
        result.write(nothing, uint2(out));
        return;
    }
    uint mode = select(uint(0), params.limits.y, params.limits.w == 0u);
    int2 pixel = out;
    if (mode == 1u) {
        pixel = int2(min(out.x * 2 + int(params.control.y & 1u), int(params.size_.x) - 1), min(out.y * 2 + int((params.control.y >> 1) & 1u), int(params.size_.y) - 1));
    }
    float2 uv = (float2(float(pixel.x), float(pixel.y)) + float2(0.5f)) / params.size_.xy;
    bool flipped = params.eye.w > 0.5f;
    bool from_zero = params.control.w != 0u;
    float d = depth_at(depth, nearest_clamp, uv, flipped);
    if ((d >= 0.99999f) || (d <= 0.0f)) {
        result.write(nothing, uint2(out));
        return;
    }
    float4 dark = float4(0.0f, 0.0f, 0.0f, d);
    if (params.limits.x == 0u) {
        result.write(dark, uint2(out));
        return;
    }
    Surface s = Surface{world_at(params.inverse, uv, d, from_zero), float3(0.0f, 1.0f, 0.0f), float3(0.0f), float3(0.0f), 0.0f, 1.0f, 0.0f};
    {
        float2 dx = float2(1.0f / max(params.size_.z, 1.0f), 0.0f);
        float2 dy = float2(0.0f, 1.0f / max(params.size_.w, 1.0f));
        float3 right = world_at(params.inverse, clamp(uv + dx, float2(0.0f), float2(1.0f)), depth_at(depth, nearest_clamp, uv + dx, flipped), from_zero) - s.at;
        float3 up = world_at(params.inverse, clamp(uv + dy, float2(0.0f), float2(1.0f)), depth_at(depth, nearest_clamp, uv + dy, flipped), from_zero) - s.at;
        s.normal = facing(cross(right, up), params.eye.xyz - s.at);
    }
    uint cells = (params.dims.x * params.dims.y) * params.dims.z;
    float3 grid = floor((s.at - params.origin.xyz) / params.cell.xyz);
    int3 cell = int3(int(grid.x), int(grid.y), int(grid.z));
    bool every = (((((cell.x < 0) || (cell.y < 0)) || (cell.z < 0)) || (cell.x >= int(params.dims.x))) || (cell.y >= int(params.dims.y))) || (cell.z >= int(params.dims.z));
    uint first = uint(0);
    uint many = uint(0);
    if (every && (params.cell.w > 0.5f)) {
        every = false;
    } else if (!every) {
        uint e = (uint(cell.x) + (params.dims.x * (uint(cell.y) + (params.dims.y * uint(cell.z))))) * 4u;
        first = (cells * 4u) + words[e];
        many = words[e + 1u];
        every = (words[e + 3u] & 1u) != 0u;
    }
    if (every) {
        many = params.limits.x;
    }
    bool casts = params.control.x != 0u;
    if (params.limits.w == 0u) {
        uint seed = ((i + 1u) * ((uint(1) << 31) | 506952113u)) ^ ((params.control.y + 1u) * ((uint(1) << 31) | 99338871u));
        if (seed == 0u) {
            seed = 1u;
        }
        float far = length(params.eye.xyz - s.at);
        float3 offset = float3(0.0f);
        if (mode == 1u) {
            uint h = ((uint(out.x) * 73856093u) ^ (uint(out.y) * 19349663u)) ^ ((uint(1) << 31) | 506952121u);
            if (h == 0u) {
                h = 1u;
            }
            uint a = next(h);
            uint b = next(a);
            offset = float3(unit(a), unit(b), unit(next(b)));
        }
        float3 sum = float3(0.0f);
        float3 shadowed = float3(0.0f);
        float lit = 0.0f;
        float total = 0.0f;
        for (int turn = 0, turn_end6 = 2; turn < turn_end6; turn++) {
            for (uint j = uint(0), j_end7 = many; j < j_end7; j++) {
                uint n = j;
                if (!every) {
                    n = words[first + j];
                }
                if (n >= params.limits.x) {
                    continue;
                }
                Light l = lights[n];
                bool shadow = l.settings.z > 0.5f;
                if ((!shadow) && ((mode == 1u) || (turn == 1))) {
                    continue;
                }
                float3 c = light_of(l, s);
                if (!(max(c.x, max(c.y, c.z)) > 0.0f)) {
                    continue;
                }
                float w = bright(c);
                if (mode == 1u) {
                    total += w;
                }
                {
                    float visible = known_shadow_buf7(words, params, n, l, s, atlas, table);
                    if (visible >= 0.0f) {
                        sum = sum + c * visible;
                        continue;
                    }
                }
                if (shadow && casts) {
                    if ((mode == 2u) && (turn == 0)) {
                        shadowed = shadowed + c;
                        continue;
                    }
                    float3 from = s.at + s.normal * 0.02f;
                    Aim aim = Aim{luma_point(l.place, l.way, l.what.z, from), seed};
                    if (mode == 1u) {
                        aim.point = target_of(l, from, fract(offset + fract(float3(0.5f) + float3(0.8191725f, 0.67104363f, 0.5497005f) * float((params.control.y & 1023u) + (n * 7u)))));
                    } else {
                        aim = random_target(l, from, seed);
                        seed = aim.seed;
                    }
                    if (!seen_buf1(words, triangles, nodes, params, l, s, aim.point)) {
                        continue;
                    }
                }
                lit += w;
                sum = sum + c;
            }
            if (((turn == 1) || (mode != 2u)) || (!(max(shadowed.x, max(shadowed.y, shadowed.z)) > 0.0f))) {
                break;
            }
            float share = half_shadow(params, pixel, far, half_);
            if (share >= 0.0f) {
                sum = sum + shadowed * share;
                break;
            }
        }
        if (mode == 1u) {
            float share = -1.0f;
            if (total > 0.0f) {
                share = lit / total;
            }
            float4 c = params.before * float4(s.at, 1.0f);
            if (((share >= 0.0f) && (params.before_eye.w > 0.5f)) && (c.w > 1e-5f)) {
                float2 at = c.xy / c.w * 0.5f + float2(0.5f);
                if (((at.x > 0.0f) && (at.y > 0.0f)) && within(at)) {
                    int2 size_ = int2(int(half_.get_width()), int(half_.get_height()));
                    float4 h = half_.read(uint2(int2(min(int(at.x * params.size_.x * 0.5f), size_.x - 1), min(int(at.y * params.size_.y * 0.5f), size_.y - 1))));
                    float there = length(s.at - params.before_eye.xyz);
                    if ((h.x >= 0.0f) && (abs(h.y - there) < 0.02f * there + 0.02f)) {
                        share = mix(h.x, share, 0.15f);
                    }
                }
            }
            result.write(float4(share, far, 0.0f, 0.0f), uint2(out));
            return;
        }
        result.write(float4(clamp(sum, float3(0.0f), float3(65504.0f)), d), uint2(out));
        return;
    }
    float total = 0.0f;
    for (uint j = uint(0), j_end8 = many; j < j_end8; j++) {
        uint n = j;
        if (!every) {
            n = words[first + j];
        }
        if (n >= params.limits.x) {
            continue;
        }
        total += bright(light_of(lights[n], s)) * lights[n].settings.y;
    }
    if ((!(total > 0.0f)) || (!real(total))) {
        result.write(dark, uint2(out));
        return;
    }
    uint seed = ((i + 1u) * 747796405u) ^ ((params.control.y + 1u) * ((uint(1) << 31) | 743852805u));
    if (seed == 0u) {
        seed = 1u;
    }
    float3 sum = float3(0.0f);
    for (uint k = uint(0), k_end9 = params.limits.w; k < k_end9; k++) {
        seed = next(seed);
        float wanted = unit(seed) * total;
        float so_far = 0.0f;
        float weight = 0.0f;
        uint picked = uint(0);
        float3 c = float3(0.0f);
        for (uint j = uint(0), j_end10 = many; j < j_end10; j++) {
            uint n = j;
            if (!every) {
                n = words[first + j];
            }
            if (n >= params.limits.x) {
                continue;
            }
            float3 there = light_of(lights[n], s);
            float w = bright(there) * lights[n].settings.y;
            if (w <= 0.0f) {
                continue;
            }
            so_far += w;
            if ((wanted < so_far) || (j == (many - 1u))) {
                weight = w;
                picked = n;
                c = there;
                break;
            }
        }
        if (weight <= 0.0f) {
            continue;
        }
        Light l = lights[picked];
        float visible = -1.0f;
        {
            visible = known_shadow_buf7(words, params, picked, l, s, atlas, table);
        }
        if (visible < 0.0f) {
            visible = 1.0f;
            if ((l.settings.z > 0.5f) && casts) {
                Aim aim = random_target(l, s.at + s.normal * 0.02f, seed);
                seed = aim.seed;
                if (!seen_buf1(words, triangles, nodes, params, l, s, aim.point)) {
                    visible = 0.0f;
                }
            }
        }
        sum = sum + c * (total / weight * visible);
    }
    result.write(float4(clamp(sum / float(params.limits.w), float3(0.0f), float3(65504.0f)), d), uint2(out));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void count_buf1(device atomic_uint* words, S3_Screen params, uint what) {
    {
        atomic_fetch_add_explicit(&words[int((params.sizes.w * 4u) + what)], 1u, memory_order_relaxed);
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool seen_buf2(device atomic_uint* words, const device S2_Triangle* triangles, const device S2_Node* nodes, S3_Screen params, Light l, Surface s, float3 target_) {
    float3 from = s.at + s.normal * 0.02f;
    float3 way = target_ - from;
    float far = length(way);
    if (far <= 0.05f) {
        return true;
    }
    {
        count_buf1(words, params, 4u);
    }
    float limit = far - 0.03f;
    return trace_buf0(nodes, triangles, params.control.x, from, way / far, limit, float2(s.print, luma_size(l.settings, l.what.z)), true) >= limit;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 numbers4_buf3(device atomic_uint* words, uint i) {
    return float4(as_type<float>(atomic_load_explicit(&words[i * 4u], memory_order_relaxed)), as_type<float>(atomic_load_explicit(&words[(i * 4u) + 1u], memory_order_relaxed)), as_type<float>(atomic_load_explicit(&words[(i * 4u) + 2u], memory_order_relaxed)), as_type<float>(atomic_load_explicit(&words[(i * 4u) + 3u], memory_order_relaxed)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S4_Face face_at_buf4(device atomic_uint* words, uint from, int i) {
    uint row = (from + 2u) + (uint(i) * 4u);
    return S4_Face{numbers4_buf3(words, row), numbers4_buf3(words, row + 1u), numbers4_buf3(words, row + 2u), numbers4_buf3(words, row + 3u)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float through_map_buf5(device atomic_uint* words, uint from, float3 at, texture2d<float> atlas, texture2d_array<float> table) {
    float4 place = numbers4_buf3(words, from);
    float4 plan = numbers4_buf3(words, from + 1u);
    if ((place.w != 1.0f) && (place.w != 2.0f)) {
        return -1.0f;
    }
    bool all_round = place.w == 2.0f;
    float3 delta = at - place.xyz;
    if ((!known(delta)) && (all_round || (!(length(delta) >= 0.0f)))) {
        return -1.0f;
    }
    int face = select(0, face_of(delta), all_round);
    S4_Face own = face_at_buf4(words, from, face);
    float4 p = projected(own, delta);
    if (((((p.w == 0.0f) || (p.x < 0.0f)) || (p.y < 0.0f)) || (p.x > 1.0f)) || (p.y > 1.0f)) {
        return -1.0f;
    }
    float far = length(delta);
    float2 centre = p.xy * 16384.0f - float2(0.5f);
    float2 low = floor(centre);
    float sum = 0.0f;
    float weight = 0.0f;
    for (int i = 0, i_end5 = 16; i < i_end5; i++) {
        int x = int(low.x) + (i % 4) - 1;
        int y = int(low.y) + i / 4 - 1;
        float w = max(0.0f, 2.0f - abs(float(x) - centre.x)) * max(0.0f, 2.0f - abs(float(y) - centre.y));
        if (w <= 0.0f) {
            continue;
        }
        float layer = own.params.w;
        int2 tap = int2(x, y);
        float depth = p.z;
        if (all_round) {
            float2 q = (float2(float(x), float(y)) + float2(0.5f)) * 2.0f / 16384.0f - float2(1.0f);
            float3 ray = own.forward.xyz + own.right.xyz * q.x + own.up.xyz * q.y;
            if (!known(ray)) {
                return -1.0f;
            }
            int other = face_of(ray);
            S4_Face f = face_at_buf4(words, from, other);
            float4 there = projected(f, normalize(ray) * far);
            if (there.w == 0.0f) {
                return -1.0f;
            }
            layer = f.params.w;
            depth = there.z;
            if (other != face) {
                tap = int2(int(clamp(there.x * 16384.0f, 0.0f, 16383.0f)), int(clamp(there.y * 16384.0f, 0.0f, 16383.0f)));
            }
        }
        float z = stored(plan, int(layer), tap, atlas, table);
        if ((z < 0.0f) || (!((depth >= 0.0f) && (depth <= 1.0f)))) {
            return -1.0f;
        }
        if (z >= depth) {
            sum += w;
        }
        weight += w;
    }
    if (weight > 0.0f) {
        return sum / weight;
    }
    return -1.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 words4_buf6(device atomic_uint* words, uint i) {
    return uint4(atomic_load_explicit(&words[i * 4u], memory_order_relaxed), atomic_load_explicit(&words[(i * 4u) + 1u], memory_order_relaxed), atomic_load_explicit(&words[(i * 4u) + 2u], memory_order_relaxed), atomic_load_explicit(&words[(i * 4u) + 3u], memory_order_relaxed));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float known_shadow_buf7(device atomic_uint* words, S3_Screen params, uint id, Light l, Surface s, texture2d<float> atlas, texture2d_array<float> table) {
    if (l.settings.z <= 0.5f) {
        count_buf1(words, params, 3u);
        return 1.0f;
    }
    uint base = params.sizes.z;
    uint4 head = words4_buf6(words, base);
    if (((((head.x != 1u) || (head.y != params.limits.x)) || (id >= head.y)) || (head.z > 16u)) || (head.w != (48u + (32u * head.y)))) {
        count_buf1(words, params, 5u);
        return -1.0f;
    }
    uint4 key = words4_buf6(words, (base + 3u) + (id * 2u));
    uint4 route = words4_buf6(words, (base + 4u) + (id * 2u));
    if ((((key.x != l.what.x) || (key.y != l.what.y)) || (route.z != id)) || (route.w != l.what.z)) {
        count_buf1(words, params, 5u);
        return -1.0f;
    }
    if (route.x == 4u) {
        count_buf1(words, params, 3u);
        return 1.0f;
    }
    if (((((route.x == 2u) || (route.x > 4u)) || (route.y >= head.z)) || (route.w > 1u)) || ((key.z == 0u) && (key.w == 0u))) {
        count_buf1(words, params, 2u);
        return -1.0f;
    }
    float visible = through_map_buf5(words, (base + head.w / 16u) + (route.y * 26u), s.at + s.normal * 0.02f, atlas, table);
    count_buf1(words, params, select(uint(1), uint(0), visible >= 0.0f));
    return visible;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> result [[texture(0)]], texture2d<float> depth [[texture(1)]], texture2d<float> colours [[texture(2)]], texture2d<float> normals [[texture(3)]], texture2d<float> own_depth [[texture(4)]], texture2d<float> half_ [[texture(5)]], texture2d<float> atlas [[texture(6)]], texture2d_array<float> table [[texture(7)]], const device Light* lights [[buffer(0)]], device atomic_uint* words [[buffer(1)]], const device S2_Triangle* triangles [[buffer(2)]], const device S2_Node* nodes [[buffer(3)]], constant S3_Screen& params [[buffer(8)]]) {
    constexpr sampler nearest_clamp(filter::nearest, mip_filter::nearest, address::clamp_to_edge);
    uint i = id.x;
    if (i >= params.limits.z) {
        return;
    }
    int2 out = int2(int(i % params.control.z), int(i / params.control.z));
    float4 nothing = float4(0.0f);
    if (!usable_buf8(nodes, params.control.x, params.sizes.xy)) {
        result.write(nothing, uint2(out));
        return;
    }
    uint mode = select(uint(0), params.limits.y, params.limits.w == 0u);
    int2 pixel = out;
    if (mode == 1u) {
        pixel = int2(min(out.x * 2 + int(params.control.y & 1u), int(params.size_.x) - 1), min(out.y * 2 + int((params.control.y >> 1) & 1u), int(params.size_.y) - 1));
    }
    float2 uv = (float2(float(pixel.x), float(pixel.y)) + float2(0.5f)) / params.size_.xy;
    bool flipped = params.eye.w > 0.5f;
    bool from_zero = params.control.w != 0u;
    float d = depth_at(depth, nearest_clamp, uv, flipped);
    if ((d >= 0.99999f) || (d <= 0.0f)) {
        result.write(nothing, uint2(out));
        return;
    }
    float4 dark = float4(0.0f, 0.0f, 0.0f, d);
    if (params.limits.x == 0u) {
        result.write(dark, uint2(out));
        return;
    }
    Surface s = Surface{world_at(params.inverse, uv, d, from_zero), float3(0.0f, 1.0f, 0.0f), float3(0.0f), float3(0.0f), 0.0f, 1.0f, 0.0f};
    {
        float2 dx = float2(1.0f / max(params.size_.z, 1.0f), 0.0f);
        float2 dy = float2(0.0f, 1.0f / max(params.size_.w, 1.0f));
        float3 right = world_at(params.inverse, clamp(uv + dx, float2(0.0f), float2(1.0f)), depth_at(depth, nearest_clamp, uv + dx, flipped), from_zero) - s.at;
        float3 up = world_at(params.inverse, clamp(uv + dy, float2(0.0f), float2(1.0f)), depth_at(depth, nearest_clamp, uv + dy, flipped), from_zero) - s.at;
        s.normal = facing(cross(right, up), params.eye.xyz - s.at);
    }
    uint cells = (params.dims.x * params.dims.y) * params.dims.z;
    float3 grid = floor((s.at - params.origin.xyz) / params.cell.xyz);
    int3 cell = int3(int(grid.x), int(grid.y), int(grid.z));
    bool every = (((((cell.x < 0) || (cell.y < 0)) || (cell.z < 0)) || (cell.x >= int(params.dims.x))) || (cell.y >= int(params.dims.y))) || (cell.z >= int(params.dims.z));
    uint first = uint(0);
    uint many = uint(0);
    if (every && (params.cell.w > 0.5f)) {
        every = false;
    } else if (!every) {
        uint e = (uint(cell.x) + (params.dims.x * (uint(cell.y) + (params.dims.y * uint(cell.z))))) * 4u;
        first = (cells * 4u) + atomic_load_explicit(&words[e], memory_order_relaxed);
        many = atomic_load_explicit(&words[e + 1u], memory_order_relaxed);
        every = (atomic_load_explicit(&words[e + 3u], memory_order_relaxed) & 1u) != 0u;
    }
    if (every) {
        many = params.limits.x;
    }
    bool casts = params.control.x != 0u;
    if (params.limits.w == 0u) {
        uint seed = ((i + 1u) * ((uint(1) << 31) | 506952113u)) ^ ((params.control.y + 1u) * ((uint(1) << 31) | 99338871u));
        if (seed == 0u) {
            seed = 1u;
        }
        float far = length(params.eye.xyz - s.at);
        float3 offset = float3(0.0f);
        if (mode == 1u) {
            uint h = ((uint(out.x) * 73856093u) ^ (uint(out.y) * 19349663u)) ^ ((uint(1) << 31) | 506952121u);
            if (h == 0u) {
                h = 1u;
            }
            uint a = next(h);
            uint b = next(a);
            offset = float3(unit(a), unit(b), unit(next(b)));
        }
        float3 sum = float3(0.0f);
        float3 shadowed = float3(0.0f);
        float lit = 0.0f;
        float total = 0.0f;
        for (int turn = 0, turn_end6 = 2; turn < turn_end6; turn++) {
            for (uint j = uint(0), j_end7 = many; j < j_end7; j++) {
                uint n = j;
                if (!every) {
                    n = atomic_load_explicit(&words[first + j], memory_order_relaxed);
                }
                if (n >= params.limits.x) {
                    continue;
                }
                Light l = lights[n];
                bool shadow = l.settings.z > 0.5f;
                if ((!shadow) && ((mode == 1u) || (turn == 1))) {
                    continue;
                }
                float3 c = light_of(l, s);
                if (!(max(c.x, max(c.y, c.z)) > 0.0f)) {
                    continue;
                }
                float w = bright(c);
                if (mode == 1u) {
                    total += w;
                }
                {
                    float visible = known_shadow_buf7(words, params, n, l, s, atlas, table);
                    if (visible >= 0.0f) {
                        sum = sum + c * visible;
                        continue;
                    }
                }
                if (shadow && casts) {
                    if ((mode == 2u) && (turn == 0)) {
                        shadowed = shadowed + c;
                        continue;
                    }
                    float3 from = s.at + s.normal * 0.02f;
                    Aim aim = Aim{luma_point(l.place, l.way, l.what.z, from), seed};
                    if (mode == 1u) {
                        aim.point = target_of(l, from, fract(offset + fract(float3(0.5f) + float3(0.8191725f, 0.67104363f, 0.5497005f) * float((params.control.y & 1023u) + (n * 7u)))));
                    } else {
                        aim = random_target(l, from, seed);
                        seed = aim.seed;
                    }
                    if (!seen_buf2(words, triangles, nodes, params, l, s, aim.point)) {
                        continue;
                    }
                }
                lit += w;
                sum = sum + c;
            }
            if (((turn == 1) || (mode != 2u)) || (!(max(shadowed.x, max(shadowed.y, shadowed.z)) > 0.0f))) {
                break;
            }
            float share = half_shadow(params, pixel, far, half_);
            if (share >= 0.0f) {
                sum = sum + shadowed * share;
                break;
            }
        }
        if (mode == 1u) {
            float share = -1.0f;
            if (total > 0.0f) {
                share = lit / total;
            }
            float4 c = params.before * float4(s.at, 1.0f);
            if (((share >= 0.0f) && (params.before_eye.w > 0.5f)) && (c.w > 1e-5f)) {
                float2 at = c.xy / c.w * 0.5f + float2(0.5f);
                if (((at.x > 0.0f) && (at.y > 0.0f)) && within(at)) {
                    int2 size_ = int2(int(half_.get_width()), int(half_.get_height()));
                    float4 h = half_.read(uint2(int2(min(int(at.x * params.size_.x * 0.5f), size_.x - 1), min(int(at.y * params.size_.y * 0.5f), size_.y - 1))));
                    float there = length(s.at - params.before_eye.xyz);
                    if ((h.x >= 0.0f) && (abs(h.y - there) < 0.02f * there + 0.02f)) {
                        share = mix(h.x, share, 0.15f);
                    }
                }
            }
            result.write(float4(share, far, 0.0f, 0.0f), uint2(out));
            return;
        }
        result.write(float4(clamp(sum, float3(0.0f), float3(65504.0f)), d), uint2(out));
        return;
    }
    float total = 0.0f;
    for (uint j = uint(0), j_end8 = many; j < j_end8; j++) {
        uint n = j;
        if (!every) {
            n = atomic_load_explicit(&words[first + j], memory_order_relaxed);
        }
        if (n >= params.limits.x) {
            continue;
        }
        total += bright(light_of(lights[n], s)) * lights[n].settings.y;
    }
    if ((!(total > 0.0f)) || (!real(total))) {
        result.write(dark, uint2(out));
        return;
    }
    uint seed = ((i + 1u) * 747796405u) ^ ((params.control.y + 1u) * ((uint(1) << 31) | 743852805u));
    if (seed == 0u) {
        seed = 1u;
    }
    float3 sum = float3(0.0f);
    for (uint k = uint(0), k_end9 = params.limits.w; k < k_end9; k++) {
        seed = next(seed);
        float wanted = unit(seed) * total;
        float so_far = 0.0f;
        float weight = 0.0f;
        uint picked = uint(0);
        float3 c = float3(0.0f);
        for (uint j = uint(0), j_end10 = many; j < j_end10; j++) {
            uint n = j;
            if (!every) {
                n = atomic_load_explicit(&words[first + j], memory_order_relaxed);
            }
            if (n >= params.limits.x) {
                continue;
            }
            float3 there = light_of(lights[n], s);
            float w = bright(there) * lights[n].settings.y;
            if (w <= 0.0f) {
                continue;
            }
            so_far += w;
            if ((wanted < so_far) || (j == (many - 1u))) {
                weight = w;
                picked = n;
                c = there;
                break;
            }
        }
        if (weight <= 0.0f) {
            continue;
        }
        Light l = lights[picked];
        float visible = -1.0f;
        {
            visible = known_shadow_buf7(words, params, picked, l, s, atlas, table);
        }
        if (visible < 0.0f) {
            visible = 1.0f;
            if ((l.settings.z > 0.5f) && casts) {
                Aim aim = random_target(l, s.at + s.normal * 0.02f, seed);
                seed = aim.seed;
                if (!seen_buf2(words, triangles, nodes, params, l, s, aim.point)) {
                    visible = 0.0f;
                }
            }
        }
        sum = sum + c * (total / weight * visible);
    }
    result.write(float4(clamp(sum / float(params.limits.w), float3(0.0f), float3(65504.0f)), d), uint2(out));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> result [[texture(0)]], texture2d<float> depth [[texture(1)]], texture2d<float> colours [[texture(2)]], texture2d<float> normals [[texture(3)]], texture2d<float> own_depth [[texture(4)]], texture2d<float> half_ [[texture(5)]], texture2d<float> atlas [[texture(6)]], texture2d_array<float> table [[texture(7)]], const device Light* lights [[buffer(0)]], const device uint* words [[buffer(1)]], const device S2_Triangle* triangles [[buffer(2)]], const device S2_Node* nodes [[buffer(3)]], constant S3_Screen& params [[buffer(8)]]) {
    constexpr sampler nearest_clamp(filter::nearest, mip_filter::nearest, address::clamp_to_edge);
    uint i = id.x;
    if (i >= params.limits.z) {
        return;
    }
    int2 out = int2(int(i % params.control.z), int(i / params.control.z));
    float4 nothing = float4(0.0f);
    if (!usable_buf8(nodes, params.control.x, params.sizes.xy)) {
        result.write(nothing, uint2(out));
        return;
    }
    uint mode = select(uint(0), params.limits.y, params.limits.w == 0u);
    int2 pixel = out;
    if (mode == 1u) {
        pixel = int2(min(out.x * 2 + int(params.control.y & 1u), int(params.size_.x) - 1), min(out.y * 2 + int((params.control.y >> 1) & 1u), int(params.size_.y) - 1));
    }
    float2 uv = (float2(float(pixel.x), float(pixel.y)) + float2(0.5f)) / params.size_.xy;
    bool flipped = params.eye.w > 0.5f;
    bool from_zero = params.control.w != 0u;
    float d = depth_at(depth, nearest_clamp, uv, flipped);
    if ((d >= 0.99999f) || (d <= 0.0f)) {
        result.write(nothing, uint2(out));
        return;
    }
    float4 dark = float4(0.0f, 0.0f, 0.0f, d);
    if (params.limits.x == 0u) {
        result.write(dark, uint2(out));
        return;
    }
    Surface s = Surface{world_at(params.inverse, uv, d, from_zero), float3(0.0f, 1.0f, 0.0f), float3(0.0f), float3(0.0f), 0.0f, 1.0f, 0.0f};
    {
        float own = depth_at(own_depth, nearest_clamp, uv, flipped);
        float2 at = texture_uv(uv, flipped);
        float4 material = colours.sample(nearest_clamp, at, level(0.0f));
        float4 surface = normals.sample(nearest_clamp, at, level(0.0f));
        float n2 = dot(surface.xyz, surface.xyz);
        float3 eye = params.eye.xyz - s.at;
        float v2 = dot(eye, eye);
        if (((((own >= 0.99999f) || (abs(own - d) > 0.008f)) || (n2 < 0.25f)) || (!finite4(surface))) || (v2 < 1e-8f)) {
            result.write(dark, uint2(out));
            return;
        }
        s.normal = surface.xyz / sqrt(n2);
        s.eye = eye / sqrt(v2);
        s.base = clamp(material.xyz, float3(0.0f), float3(1.0f));
        s.metallic = clamp(material.w, 0.0f, 1.0f);
        s.rough = clamp(surface.w, 0.045f, 1.0f);
    }
    uint cells = (params.dims.x * params.dims.y) * params.dims.z;
    float3 grid = floor((s.at - params.origin.xyz) / params.cell.xyz);
    int3 cell = int3(int(grid.x), int(grid.y), int(grid.z));
    bool every = (((((cell.x < 0) || (cell.y < 0)) || (cell.z < 0)) || (cell.x >= int(params.dims.x))) || (cell.y >= int(params.dims.y))) || (cell.z >= int(params.dims.z));
    uint first = uint(0);
    uint many = uint(0);
    if (every && (params.cell.w > 0.5f)) {
        every = false;
    } else if (!every) {
        uint e = (uint(cell.x) + (params.dims.x * (uint(cell.y) + (params.dims.y * uint(cell.z))))) * 4u;
        first = (cells * 4u) + words[e];
        many = words[e + 1u];
        every = (words[e + 3u] & 1u) != 0u;
    }
    if (every) {
        many = params.limits.x;
    }
    bool casts = params.control.x != 0u;
    if (params.limits.w == 0u) {
        uint seed = ((i + 1u) * ((uint(1) << 31) | 506952113u)) ^ ((params.control.y + 1u) * ((uint(1) << 31) | 99338871u));
        if (seed == 0u) {
            seed = 1u;
        }
        float far = length(params.eye.xyz - s.at);
        float3 offset = float3(0.0f);
        if (mode == 1u) {
            uint h = ((uint(out.x) * 73856093u) ^ (uint(out.y) * 19349663u)) ^ ((uint(1) << 31) | 506952121u);
            if (h == 0u) {
                h = 1u;
            }
            uint a = next(h);
            uint b = next(a);
            offset = float3(unit(a), unit(b), unit(next(b)));
        }
        float3 sum = float3(0.0f);
        float3 shadowed = float3(0.0f);
        float lit = 0.0f;
        float total = 0.0f;
        for (int turn = 0, turn_end6 = 2; turn < turn_end6; turn++) {
            for (uint j = uint(0), j_end7 = many; j < j_end7; j++) {
                uint n = j;
                if (!every) {
                    n = words[first + j];
                }
                if (n >= params.limits.x) {
                    continue;
                }
                Light l = lights[n];
                bool shadow = l.settings.z > 0.5f;
                if ((!shadow) && ((mode == 1u) || (turn == 1))) {
                    continue;
                }
                float3 c = light_of(l, s);
                if (!(max(c.x, max(c.y, c.z)) > 0.0f)) {
                    continue;
                }
                float w = bright(c);
                if (mode == 1u) {
                    total += w;
                }
                {
                    float visible = known_shadow_buf7(words, params, n, l, s, atlas, table);
                    if (visible >= 0.0f) {
                        sum = sum + c * visible;
                        continue;
                    }
                }
                if (shadow && casts) {
                    if ((mode == 2u) && (turn == 0)) {
                        shadowed = shadowed + c;
                        continue;
                    }
                    float3 from = s.at + s.normal * 0.02f;
                    Aim aim = Aim{luma_point(l.place, l.way, l.what.z, from), seed};
                    if (mode == 1u) {
                        aim.point = target_of(l, from, fract(offset + fract(float3(0.5f) + float3(0.8191725f, 0.67104363f, 0.5497005f) * float((params.control.y & 1023u) + (n * 7u)))));
                    } else {
                        aim = random_target(l, from, seed);
                        seed = aim.seed;
                    }
                    if (!seen_buf1(words, triangles, nodes, params, l, s, aim.point)) {
                        continue;
                    }
                }
                lit += w;
                sum = sum + c;
            }
            if (((turn == 1) || (mode != 2u)) || (!(max(shadowed.x, max(shadowed.y, shadowed.z)) > 0.0f))) {
                break;
            }
            float share = half_shadow(params, pixel, far, half_);
            if (share >= 0.0f) {
                sum = sum + shadowed * share;
                break;
            }
        }
        if (mode == 1u) {
            float share = -1.0f;
            if (total > 0.0f) {
                share = lit / total;
            }
            float4 c = params.before * float4(s.at, 1.0f);
            if (((share >= 0.0f) && (params.before_eye.w > 0.5f)) && (c.w > 1e-5f)) {
                float2 at = c.xy / c.w * 0.5f + float2(0.5f);
                if (((at.x > 0.0f) && (at.y > 0.0f)) && within(at)) {
                    int2 size_ = int2(int(half_.get_width()), int(half_.get_height()));
                    float4 h = half_.read(uint2(int2(min(int(at.x * params.size_.x * 0.5f), size_.x - 1), min(int(at.y * params.size_.y * 0.5f), size_.y - 1))));
                    float there = length(s.at - params.before_eye.xyz);
                    if ((h.x >= 0.0f) && (abs(h.y - there) < 0.02f * there + 0.02f)) {
                        share = mix(h.x, share, 0.15f);
                    }
                }
            }
            result.write(float4(share, far, 0.0f, 0.0f), uint2(out));
            return;
        }
        result.write(float4(clamp(sum, float3(0.0f), float3(65504.0f)), d), uint2(out));
        return;
    }
    float total = 0.0f;
    for (uint j = uint(0), j_end8 = many; j < j_end8; j++) {
        uint n = j;
        if (!every) {
            n = words[first + j];
        }
        if (n >= params.limits.x) {
            continue;
        }
        total += bright(light_of(lights[n], s)) * lights[n].settings.y;
    }
    if ((!(total > 0.0f)) || (!real(total))) {
        result.write(dark, uint2(out));
        return;
    }
    uint seed = ((i + 1u) * 747796405u) ^ ((params.control.y + 1u) * ((uint(1) << 31) | 743852805u));
    if (seed == 0u) {
        seed = 1u;
    }
    float3 sum = float3(0.0f);
    for (uint k = uint(0), k_end9 = params.limits.w; k < k_end9; k++) {
        seed = next(seed);
        float wanted = unit(seed) * total;
        float so_far = 0.0f;
        float weight = 0.0f;
        uint picked = uint(0);
        float3 c = float3(0.0f);
        for (uint j = uint(0), j_end10 = many; j < j_end10; j++) {
            uint n = j;
            if (!every) {
                n = words[first + j];
            }
            if (n >= params.limits.x) {
                continue;
            }
            float3 there = light_of(lights[n], s);
            float w = bright(there) * lights[n].settings.y;
            if (w <= 0.0f) {
                continue;
            }
            so_far += w;
            if ((wanted < so_far) || (j == (many - 1u))) {
                weight = w;
                picked = n;
                c = there;
                break;
            }
        }
        if (weight <= 0.0f) {
            continue;
        }
        Light l = lights[picked];
        float visible = -1.0f;
        {
            visible = known_shadow_buf7(words, params, picked, l, s, atlas, table);
        }
        if (visible < 0.0f) {
            visible = 1.0f;
            if ((l.settings.z > 0.5f) && casts) {
                Aim aim = random_target(l, s.at + s.normal * 0.02f, seed);
                seed = aim.seed;
                if (!seen_buf1(words, triangles, nodes, params, l, s, aim.point)) {
                    visible = 0.0f;
                }
            }
        }
        sum = sum + c * (total / weight * visible);
    }
    result.write(float4(clamp(sum / float(params.limits.w), float3(0.0f), float3(65504.0f)), d), uint2(out));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> result [[texture(0)]], texture2d<float> depth [[texture(1)]], texture2d<float> colours [[texture(2)]], texture2d<float> normals [[texture(3)]], texture2d<float> own_depth [[texture(4)]], texture2d<float> half_ [[texture(5)]], texture2d<float> atlas [[texture(6)]], texture2d_array<float> table [[texture(7)]], const device Light* lights [[buffer(0)]], device atomic_uint* words [[buffer(1)]], const device S2_Triangle* triangles [[buffer(2)]], const device S2_Node* nodes [[buffer(3)]], constant S3_Screen& params [[buffer(8)]]) {
    constexpr sampler nearest_clamp(filter::nearest, mip_filter::nearest, address::clamp_to_edge);
    uint i = id.x;
    if (i >= params.limits.z) {
        return;
    }
    int2 out = int2(int(i % params.control.z), int(i / params.control.z));
    float4 nothing = float4(0.0f);
    if (!usable_buf8(nodes, params.control.x, params.sizes.xy)) {
        result.write(nothing, uint2(out));
        return;
    }
    uint mode = select(uint(0), params.limits.y, params.limits.w == 0u);
    int2 pixel = out;
    if (mode == 1u) {
        pixel = int2(min(out.x * 2 + int(params.control.y & 1u), int(params.size_.x) - 1), min(out.y * 2 + int((params.control.y >> 1) & 1u), int(params.size_.y) - 1));
    }
    float2 uv = (float2(float(pixel.x), float(pixel.y)) + float2(0.5f)) / params.size_.xy;
    bool flipped = params.eye.w > 0.5f;
    bool from_zero = params.control.w != 0u;
    float d = depth_at(depth, nearest_clamp, uv, flipped);
    if ((d >= 0.99999f) || (d <= 0.0f)) {
        result.write(nothing, uint2(out));
        return;
    }
    float4 dark = float4(0.0f, 0.0f, 0.0f, d);
    if (params.limits.x == 0u) {
        result.write(dark, uint2(out));
        return;
    }
    Surface s = Surface{world_at(params.inverse, uv, d, from_zero), float3(0.0f, 1.0f, 0.0f), float3(0.0f), float3(0.0f), 0.0f, 1.0f, 0.0f};
    {
        float own = depth_at(own_depth, nearest_clamp, uv, flipped);
        float2 at = texture_uv(uv, flipped);
        float4 material = colours.sample(nearest_clamp, at, level(0.0f));
        float4 surface = normals.sample(nearest_clamp, at, level(0.0f));
        float n2 = dot(surface.xyz, surface.xyz);
        float3 eye = params.eye.xyz - s.at;
        float v2 = dot(eye, eye);
        if (((((own >= 0.99999f) || (abs(own - d) > 0.008f)) || (n2 < 0.25f)) || (!finite4(surface))) || (v2 < 1e-8f)) {
            result.write(dark, uint2(out));
            return;
        }
        s.normal = surface.xyz / sqrt(n2);
        s.eye = eye / sqrt(v2);
        s.base = clamp(material.xyz, float3(0.0f), float3(1.0f));
        s.metallic = clamp(material.w, 0.0f, 1.0f);
        s.rough = clamp(surface.w, 0.045f, 1.0f);
    }
    uint cells = (params.dims.x * params.dims.y) * params.dims.z;
    float3 grid = floor((s.at - params.origin.xyz) / params.cell.xyz);
    int3 cell = int3(int(grid.x), int(grid.y), int(grid.z));
    bool every = (((((cell.x < 0) || (cell.y < 0)) || (cell.z < 0)) || (cell.x >= int(params.dims.x))) || (cell.y >= int(params.dims.y))) || (cell.z >= int(params.dims.z));
    uint first = uint(0);
    uint many = uint(0);
    if (every && (params.cell.w > 0.5f)) {
        every = false;
    } else if (!every) {
        uint e = (uint(cell.x) + (params.dims.x * (uint(cell.y) + (params.dims.y * uint(cell.z))))) * 4u;
        first = (cells * 4u) + atomic_load_explicit(&words[e], memory_order_relaxed);
        many = atomic_load_explicit(&words[e + 1u], memory_order_relaxed);
        every = (atomic_load_explicit(&words[e + 3u], memory_order_relaxed) & 1u) != 0u;
    }
    if (every) {
        many = params.limits.x;
    }
    bool casts = params.control.x != 0u;
    if (params.limits.w == 0u) {
        uint seed = ((i + 1u) * ((uint(1) << 31) | 506952113u)) ^ ((params.control.y + 1u) * ((uint(1) << 31) | 99338871u));
        if (seed == 0u) {
            seed = 1u;
        }
        float far = length(params.eye.xyz - s.at);
        float3 offset = float3(0.0f);
        if (mode == 1u) {
            uint h = ((uint(out.x) * 73856093u) ^ (uint(out.y) * 19349663u)) ^ ((uint(1) << 31) | 506952121u);
            if (h == 0u) {
                h = 1u;
            }
            uint a = next(h);
            uint b = next(a);
            offset = float3(unit(a), unit(b), unit(next(b)));
        }
        float3 sum = float3(0.0f);
        float3 shadowed = float3(0.0f);
        float lit = 0.0f;
        float total = 0.0f;
        for (int turn = 0, turn_end6 = 2; turn < turn_end6; turn++) {
            for (uint j = uint(0), j_end7 = many; j < j_end7; j++) {
                uint n = j;
                if (!every) {
                    n = atomic_load_explicit(&words[first + j], memory_order_relaxed);
                }
                if (n >= params.limits.x) {
                    continue;
                }
                Light l = lights[n];
                bool shadow = l.settings.z > 0.5f;
                if ((!shadow) && ((mode == 1u) || (turn == 1))) {
                    continue;
                }
                float3 c = light_of(l, s);
                if (!(max(c.x, max(c.y, c.z)) > 0.0f)) {
                    continue;
                }
                float w = bright(c);
                if (mode == 1u) {
                    total += w;
                }
                {
                    float visible = known_shadow_buf7(words, params, n, l, s, atlas, table);
                    if (visible >= 0.0f) {
                        sum = sum + c * visible;
                        continue;
                    }
                }
                if (shadow && casts) {
                    if ((mode == 2u) && (turn == 0)) {
                        shadowed = shadowed + c;
                        continue;
                    }
                    float3 from = s.at + s.normal * 0.02f;
                    Aim aim = Aim{luma_point(l.place, l.way, l.what.z, from), seed};
                    if (mode == 1u) {
                        aim.point = target_of(l, from, fract(offset + fract(float3(0.5f) + float3(0.8191725f, 0.67104363f, 0.5497005f) * float((params.control.y & 1023u) + (n * 7u)))));
                    } else {
                        aim = random_target(l, from, seed);
                        seed = aim.seed;
                    }
                    if (!seen_buf2(words, triangles, nodes, params, l, s, aim.point)) {
                        continue;
                    }
                }
                lit += w;
                sum = sum + c;
            }
            if (((turn == 1) || (mode != 2u)) || (!(max(shadowed.x, max(shadowed.y, shadowed.z)) > 0.0f))) {
                break;
            }
            float share = half_shadow(params, pixel, far, half_);
            if (share >= 0.0f) {
                sum = sum + shadowed * share;
                break;
            }
        }
        if (mode == 1u) {
            float share = -1.0f;
            if (total > 0.0f) {
                share = lit / total;
            }
            float4 c = params.before * float4(s.at, 1.0f);
            if (((share >= 0.0f) && (params.before_eye.w > 0.5f)) && (c.w > 1e-5f)) {
                float2 at = c.xy / c.w * 0.5f + float2(0.5f);
                if (((at.x > 0.0f) && (at.y > 0.0f)) && within(at)) {
                    int2 size_ = int2(int(half_.get_width()), int(half_.get_height()));
                    float4 h = half_.read(uint2(int2(min(int(at.x * params.size_.x * 0.5f), size_.x - 1), min(int(at.y * params.size_.y * 0.5f), size_.y - 1))));
                    float there = length(s.at - params.before_eye.xyz);
                    if ((h.x >= 0.0f) && (abs(h.y - there) < 0.02f * there + 0.02f)) {
                        share = mix(h.x, share, 0.15f);
                    }
                }
            }
            result.write(float4(share, far, 0.0f, 0.0f), uint2(out));
            return;
        }
        result.write(float4(clamp(sum, float3(0.0f), float3(65504.0f)), d), uint2(out));
        return;
    }
    float total = 0.0f;
    for (uint j = uint(0), j_end8 = many; j < j_end8; j++) {
        uint n = j;
        if (!every) {
            n = atomic_load_explicit(&words[first + j], memory_order_relaxed);
        }
        if (n >= params.limits.x) {
            continue;
        }
        total += bright(light_of(lights[n], s)) * lights[n].settings.y;
    }
    if ((!(total > 0.0f)) || (!real(total))) {
        result.write(dark, uint2(out));
        return;
    }
    uint seed = ((i + 1u) * 747796405u) ^ ((params.control.y + 1u) * ((uint(1) << 31) | 743852805u));
    if (seed == 0u) {
        seed = 1u;
    }
    float3 sum = float3(0.0f);
    for (uint k = uint(0), k_end9 = params.limits.w; k < k_end9; k++) {
        seed = next(seed);
        float wanted = unit(seed) * total;
        float so_far = 0.0f;
        float weight = 0.0f;
        uint picked = uint(0);
        float3 c = float3(0.0f);
        for (uint j = uint(0), j_end10 = many; j < j_end10; j++) {
            uint n = j;
            if (!every) {
                n = atomic_load_explicit(&words[first + j], memory_order_relaxed);
            }
            if (n >= params.limits.x) {
                continue;
            }
            float3 there = light_of(lights[n], s);
            float w = bright(there) * lights[n].settings.y;
            if (w <= 0.0f) {
                continue;
            }
            so_far += w;
            if ((wanted < so_far) || (j == (many - 1u))) {
                weight = w;
                picked = n;
                c = there;
                break;
            }
        }
        if (weight <= 0.0f) {
            continue;
        }
        Light l = lights[picked];
        float visible = -1.0f;
        {
            visible = known_shadow_buf7(words, params, picked, l, s, atlas, table);
        }
        if (visible < 0.0f) {
            visible = 1.0f;
            if ((l.settings.z > 0.5f) && casts) {
                Aim aim = random_target(l, s.at + s.normal * 0.02f, seed);
                seed = aim.seed;
                if (!seen_buf2(words, triangles, nodes, params, l, s, aim.point)) {
                    visible = 0.0f;
                }
            }
        }
        sum = sum + c * (total / weight * visible);
    }
    result.write(float4(clamp(sum / float(params.limits.w), float3(0.0f), float3(65504.0f)), d), uint2(out));
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S2_Node {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct Light {
    vec4 place;
    vec4 colour;
    vec4 way;
    vec4 settings;
    uvec4 what;
};
struct Surface {
    vec3 at;
    vec3 normal;
    vec3 eye;
    vec3 base;
    float metallic;
    float rough;
    float print;
};
struct Aim {
    vec3 point;
    uint seed;
};
struct S2_Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
    vec4 albedo;
};
struct S3_Screen {
    mat4x4 inverse_;
    vec4 eye;
    vec4 size;
    vec4 origin;
    vec4 cell;
    uvec4 dims;
    uvec4 limits;
    uvec4 control;
    mat4x4 before;
    vec4 before_eye;
    uvec4 sizes;
};
layout(binding = 0,rgba16f) writeonly uniform highp image2D t_result;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_depth;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 8) uniform highp sampler2D t_half;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) readonly buffer Block0 { Light b_lights[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) readonly buffer Block1 { uint b_words[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 14) readonly buffer Block2 { S2_Triangle b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 15) readonly buffer Block3 { S2_Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { S3_Screen b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(float depth_at(highp sampler2D depth, vec2 uv, bool flipped) {
    vec4 _e17 = textureLod(depth, vec2(clamp(vec2(uv.x, (flipped ? (1.0 - uv.y) : uv.y)), vec2(0.0), vec2(1.0))), 0.0);
    return _e17.x;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 world_at(mat4x4 inverse_, vec2 uv_1, float depth_1, bool from_zero) {
    vec4 h_2 = (inverse_ * vec4(((uv_1 * 2.0) - vec2(1.0)), (from_zero ? depth_1 : ((depth_1 * 2.0) - 1.0)), 1.0));
    return ((h_2.xyz / vec3(max(abs(h_2.w), 1e-8))) * ((h_2.w < 0.0) ? -1.0 : 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 facing(vec3 n_3, vec3 eye) {
    float square = dot(n_3, n_3);
    if ((square < 1e-10)) {
        return vec3(0.0, 1.0, 0.0);
    }
    vec3 unit_var = (n_3 / vec3(sqrt(square)));
    return ((dot(unit_var, eye) < 0.0) ? -(unit_var) : unit_var);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint next(uint seed_2) {
    uint x = 0u;
    x = seed_2;
    uint _e2 = x;
    uint _e3 = x;
    x = (_e2 ^ (_e3 << 13u));
    uint _e7 = x;
    uint _e8 = x;
    x = (_e7 ^ (_e8 >> 17u));
    uint _e12 = x;
    uint _e13 = x;
    return (_e12 ^ (_e13 << 5u));
}

)"),
NEMI_COMPUTE_GLSL(R"(float unit(uint seed_3) {
    return (float(seed_3) * 2.3283064e-10);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 luma_point(vec4 place, vec4 way, uint kind, vec3 from) {
    if ((kind != 3u)) {
        return place.xyz;
    }
    return (place.xyz + (way.xyz * clamp(dot((from - place.xyz), way.xyz), -(way.w), way.w)));
}

)"),
NEMI_COMPUTE_GLSL(R"(float luma_size(vec4 settings, uint kind_1) {
    return ((kind_1 >= 2u) ? settings.w : 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 luma_arriving(vec4 place_1, vec4 colour, vec4 way_1, vec4 settings_1, uint kind_2, vec3 at, vec3 normal) {
    float angular = 1.0;
    vec3 _e7 = luma_point(place_1, way_1, kind_2, at);
    vec3 to = (_e7 - at);
    float square_1 = dot(to, to);
    float reach = place_1.w;
    if ((((square_1 <= 0.0001) || (square_1 >= (reach * reach))) || (colour.w <= 0.0))) {
        return vec3(0.0);
    }
    vec3 l_4 = (to / vec3(sqrt(square_1)));
    float _e25 = luma_size(settings_1, kind_2);
    float d2_ = max(square_1, (_e25 * _e25));
    float facing_var = max(0.0, dot(normal, l_4));
    if ((facing_var == 0.0)) {
        return vec3(0.0);
    }
    if ((kind_2 == 1u)) {
        float cone_2 = dot(way_1.xyz, -(l_4));
        if ((cone_2 <= way_1.w)) {
            return vec3(0.0);
        }
        if ((settings_1.x > way_1.w)) {
            angular = clamp(((cone_2 - way_1.w) / (settings_1.x - way_1.w)), 0.0, 1.0);
        }
    }
    float left = (1.0 - (d2_ / (reach * reach)));
    float _e65 = angular;
    return (colour.xyz * (((colour.w * facing_var) * _e65) * ((left * left) / (1.0 + d2_))));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 light_of(Light l, Surface s_1) {
    vec3 _e11 = luma_arriving(l.place, l.colour, l.way, l.settings, l.what.z, s_1.at, s_1.normal);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(float bright(vec3 c_1) {
    return max(0.0, dot(c_1, vec3(0.2126, 0.7152, 0.0722)));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 target_of(Light l_1, vec3 from_1, vec3 u) {
    vec3 c_2 = vec3(0.0);
    vec3 _e7 = luma_point(l_1.place, l_1.way, l_1.what.z, from_1);
    c_2 = _e7;
    if ((l_1.what.z == 3u)) {
        c_2 = (l_1.place.xyz + (l_1.way.xyz * (((u.x * 2.0) - 1.0) * l_1.way.w)));
    }
    float _e30 = luma_size(l_1.settings, l_1.what.z);
    if ((_e30 > 0.0)) {
        float z = ((u.y * 2.0) - 1.0);
        float a = (u.z * 6.2831855);
        float r = (sqrt(max(0.0, (1.0 - (z * z)))) * _e30);
        vec3 _e48 = c_2;
        c_2 = (_e48 + vec3((r * cos(a)), (z * _e30), (r * sin(a))));
    }
    vec3 _e56 = c_2;
    return _e56;
}

)"),
NEMI_COMPUTE_GLSL(R"(Aim random_target(Light l_2, vec3 from_2, uint seed_4) {
    uint s_2 = 0u;
    vec3 u_1 = vec3(0.0);
    s_2 = seed_4;
    if ((l_2.what.z == 3u)) {
        uint _e11 = s_2;
        uint _e12 = next(_e11);
        s_2 = _e12;
        uint _e14 = s_2;
        float _e15 = unit(_e14);
        u_1.x = _e15;
    }
    float _e19 = luma_size(l_2.settings, l_2.what.z);
    if ((_e19 > 0.0)) {
        uint _e22 = s_2;
        uint _e23 = next(_e22);
        s_2 = _e23;
        uint _e25 = s_2;
        float _e26 = unit(_e25);
        u_1.y = _e26;
        uint _e27 = s_2;
        uint _e28 = next(_e27);
        s_2 = _e28;
        uint _e30 = s_2;
        float _e31 = unit(_e30);
        u_1.z = _e31;
    }
    vec3 _e32 = u_1;
    vec3 _e33 = target_of(l_2, from_2, _e32);
    uint _e34 = s_2;
    return Aim(_e33, _e34);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint head_of(uint count) {
    return count;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool crosses(vec3 from_3, vec3 way_2, vec3 low, vec3 high, float far) {
    float entry = 0.0;
    float leave = 0.0;
    int axis = 0;
    bool local_2 = false;
    if ((((low.x > high.x) || (low.y > high.y)) || (low.z > high.z))) {
        return false;
    }
    leave = far;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e63 = axis;
            axis = (_e63 + 1);
        }
        loop_init = false;
        int _e23 = axis;
        if ((_e23 < 3)) {
        } else {
            break;
        }
        {
            int _e25 = axis;
            float q = from_3[_e25];
            int _e27 = axis;
            float v = way_2[_e27];
            if ((abs(v) < 1e-10)) {
                int _e32 = axis;
                if (!((q < low[_e32]))) {
                    int _e38 = axis;
                    local_2 = (q > high[_e38]);
                } else {
                    local_2 = true;
                }
                bool _e42 = local_2;
                if (_e42) {
                    return false;
                }
                continue;
            }
            int _e44 = axis;
            float a_1 = ((low[_e44] - q) / v);
            int _e48 = axis;
            float b = ((high[_e48] - q) / v);
            float _e52 = entry;
            entry = max(_e52, min(a_1, b));
            float _e55 = leave;
            leave = min(_e55, max(a_1, b));
            float _e58 = entry;
            float _e59 = leave;
            if ((_e58 > _e59)) {
                return false;
            }
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(float half_shadow(S3_Screen params, ivec2 at_1, float far_1, highp sampler2D half_) {
    float sum_2 = 0.0;
    float weight_1 = 0.0;
    int k_1 = 0;
    ivec2 size = ivec2(uvec2(textureSize(half_, 0).xy));
    vec2 h_3 = ((vec2(float(at_1.x), float(at_1.y)) - vec2(float((params.control.y & 1u)), float(((params.control.y >> 1u) & 1u)))) * 0.5);
    vec2 low_1 = floor(h_3);
    vec2 f = (h_3 - low_1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e110 = k_1;
            k_1 = (_e110 + 1);
        }
        loop_init_1 = false;
        int _e36 = k_1;
        if ((_e36 < 16)) {
        } else {
            break;
        }
        {
            int _e38 = k_1;
            int _e43 = k_1;
            ivec2 o = ivec2(((_e38 - 4 * (_e38 / 4)) - 1), ((_e43 / 4) - 1));
            vec4 s_4 = texelFetch(half_, ivec2(min(max((int(low_1.x) + o.x), 0), (size.x - 1)), min(max((int(low_1.y) + o.y), 0), (size.y - 1))), 0);
            float w = ((max(0.0, (1.5 - abs((float(o.x) - f.x)))) * max(0.0, (1.5 - abs((float(o.y) - f.y))))) + 0.001);
            if (((s_4.x >= 0.0) && (abs((s_4.y - far_1)) < ((0.02 * far_1) + 0.02)))) {
                float _e103 = sum_2;
                sum_2 = (_e103 + (s_4.x * w));
                float _e107 = weight_1;
                weight_1 = (_e107 + w);
            }
        }
    }
    float _e112 = weight_1;
    if ((_e112 > 0.05)) {
        float _e115 = sum_2;
        float _e116 = weight_1;
        return (_e115 / _e116);
    }
    return -1.0;
}

)"),
NEMI_COMPUTE_GLSL(R"(float trace_buf0_(uint count_1, vec3 from_4, vec3 way_3, float limit, vec2 cone, bool any_) {
    float best_1 = 0.0;
    float padding = 0.0;
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    int depth_2 = 1;
    uint j_3 = 0u;
    float hit = 0.0;
    best_1 = limit;
    if ((count_1 == 0u)) {
        float _e9 = best_1;
        return _e9;
    }
    uint _e10 = head_of(count_1);
    while(true) {
        int _e82 = depth_2;
        if ((_e82 > 0)) {
        } else {
            break;
        }
        {
            int _e85 = depth_2;
            depth_2 = (_e85 - 1);
            int _e88 = depth_2;
            uint i = stack[_e88];
            if ((i >= count_1)) {
                continue;
            }
            vec4 _e95 = b_nodes[i].low;
            vec4 _e100 = b_nodes[i].high;
            float _e102 = best_1;
            float _e103 = padding;
            bool _e105 = crosses(from_4, way_3, _e95.xyz, _e100.xyz, (_e102 + _e103));
            if (!(_e105)) {
                continue;
            }
            uvec4 info = b_nodes[i].info;
            if ((info.w == 0u)) {
                bool two = (~(info.y) != 0u);
                int _e118 = depth_2;
                if (((_e118 + (two ? 2 : 1)) <= 64)) {
                    if (two) {
                        int _e125 = depth_2;
                        stack[_e125] = info.y;
                        int _e128 = depth_2;
                        depth_2 = (_e128 + 1);
                    }
                    int _e131 = depth_2;
                    stack[_e131] = info.x;
                    int _e134 = depth_2;
                    depth_2 = (_e134 + 1);
                }
                continue;
            }
            uint j_end6_ = (info.z + info.w);
            j_3 = info.z;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    uint _e213 = j_3;
                    j_3 = (_e213 + 1u);
                }
                loop_init_2 = false;
                uint _e143 = j_3;
                if ((_e143 < j_end6_)) {
                } else {
                    break;
                }
                {
                    uint _e146 = j_3;
                    vec4 _e149 = b_triangles[_e146].a;
                    vec3 corner = _e149.xyz;
                    uint _e152 = j_3;
                    vec4 _e155 = b_triangles[_e152].b;
                    vec3 e1_ = (_e155.xyz - corner);
                    uint _e159 = j_3;
                    vec4 _e162 = b_triangles[_e159].c;
                    vec3 e2_ = (_e162.xyz - corner);
                    vec3 p = cross(way_3, e2_);
                    float det = dot(e1_, p);
                    if ((abs(det) < 1e-10)) {
                        continue;
                    }
                    float inverse_1 = (1.0 / det);
                    vec3 s_5 = (from_4 - corner);
                    float u_2 = (dot(s_5, p) * inverse_1);
                    if (((u_2 < -5e-7) || (u_2 > 1.0000005))) {
                        continue;
                    }
                    vec3 q_1 = cross(s_5, e1_);
                    float v_1 = (dot(way_3, q_1) * inverse_1);
                    if (((v_1 < -5e-7) || ((u_2 + v_1) > 1.0000005))) {
                        continue;
                    }
                    hit = (dot(e2_, q_1) * inverse_1);
                    float _e192 = hit;
                    float _e195 = hit;
                    float _e196 = best_1;
                    float _e197 = padding;
                    if (!(((_e192 > 0.001) && (_e195 < (_e196 + _e197))))) {
                        continue;
                    }
                    float _e203 = hit;
                    float _e206 = hit;
                    float _e207 = best_1;
                    if (((_e203 > 0.001) && (_e206 < _e207))) {
                        float _e210 = hit;
                        best_1 = _e210;
                        if (any_) {
                            float _e211 = best_1;
                            return _e211;
                        }
                    }
                }
            }
        }
    }
    float _e215 = best_1;
    return _e215;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool seen_buf1_(S3_Screen params_1, Light l_3, Surface s_3, vec3 target) {
    vec3 from_6 = (s_3.at + (s_3.normal * 0.02));
    vec3 way_5 = (target - from_6);
    float far_2 = length(way_5);
    if ((far_2 <= 0.05)) {
        return true;
    }
    float limit_2 = (far_2 - 0.03);
    float _e25 = luma_size(l_3.settings, l_3.what.z);
    float _e28 = trace_buf0_(params_1.control.x, from_6, (way_5 / vec3(far_2)), limit_2, vec2(s_3.print, _e25), true);
    return (_e28 >= limit_2);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool usable_buf2_(uint count_2, uvec2 sizes) {
    return true;
}

)"),
NEMI_COMPUTE_GLSL((R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    ivec2 pixel = ivec2(0);
    Surface s = Surface(vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    bool every = false;
    uint first = 0u;
    uint many = 0u;
    uint seed = 0u;
    vec3 offset = vec3(0.0);
    uint h = 0u;
    vec3 sum = vec3(0.0);
    vec3 shadowed = vec3(0.0);
    float lit = 0.0;
    float total = 0.0;
    int turn = 0;
    uint j = 0u;
    uint n = 0u;
    Aim aim = Aim(vec3(0.0), 0u);
    float share = 0.0;
    float share_1 = -1.0;
    bool local = false;
    vec4 h_1 = vec4(0.0);
    float total_1 = 0.0;
    uint j_1 = 0u;
    uint n_1 = 0u;
    bool local_1 = false;
    uint seed_1 = 0u;
    vec3 sum_1 = vec3(0.0);
    uint k = 0u;
    float so_far = 0.0;
    float weight = 0.0;
    uint picked = 0u;
    vec3 c = vec3(0.0);
    uint j_2 = 0u;
    uint n_2 = 0u;
    float visible = 0.0;
    Aim aim_1 = Aim(vec3(0.0), 0u);
    S3_Screen params_2 = b_params;
    uint i_1 = id.x;
    if ((i_1 >= params_2.limits.z)) {
        return;
    }
    uint _e8 = params_2.control.z;
    ivec2 out_ = ivec2(int((i_1 - _e8 * (i_1 / _e8))), int((i_1 / params_2.control.z)));
    vec4 nothing = vec4(0.0);
    bool _e22 = usable_buf2_(params_2.control.x, params_2.sizes.xy);
    if (!(_e22)) {
        imageStore(t_result, out_, nothing);
        return;
    }
    uint mode = ((params_2.limits.w == 0u) ? params_2.limits.y : 0u);
    pixel = out_;
    if ((mode == 1u)) {
        pixel = ivec2(min(((out_.x * 2) + int((params_2.control.y & 1u))), (int(params_2.size.x) - 1)), min(((out_.y * 2) + int(((params_2.control.y >> 1u) & 1u))), (int(params_2.size.y) - 1)));
    }
    int _e70 = pixel.x;
    int _e73 = pixel.y;
    vec2 uv_2 = ((vec2(float(_e70), float(_e73)) + vec2(0.5)) / params_2.size.xy);
    bool flipped_1 = (params_2.eye.w > 0.5);
    bool from_zero_1 = (params_2.control.w != 0u);
    float _e92 = depth_at(t_depth, uv_2, flipped_1);
    if (((_e92 >= 0.99999) || (_e92 <= 0.0))) {
        imageStore(t_result, out_, nothing);
        return;
    }
    vec4 dark = vec4(0.0, 0.0, 0.0, _e92);
    if ((params_2.limits.x == 0u)) {
        imageStore(t_result, out_, dark);
        return;
    }
    vec3 _e109 = world_at(params_2.inverse_, uv_2, _e92, from_zero_1);
    s = Surface(_e109, vec3(0.0, 1.0, 0.0), vec3(0.0), vec3(0.0), 0.0, 1.0, 0.0);
    {
        vec2 dx = vec2((1.0 / max(params_2.size.z, 1.0)), 0.0);
        vec2 dy = vec2(0.0, (1.0 / max(params_2.size.w, 1.0)));
        float _e150 = depth_at(t_depth, (uv_2 + dx), flipped_1);
        vec3 _e151 = world_at(params_2.inverse_, clamp((uv_2 + dx), vec2(0.0), vec2(1.0)), _e150, from_zero_1);
        vec3 _e153 = s.at;
        vec3 right = (_e151 - _e153);
        float _e165 = depth_at(t_depth, (uv_2 + dy), flipped_1);
        vec3 _e166 = world_at(params_2.inverse_, clamp((uv_2 + dy), vec2(0.0), vec2(1.0)), _e165, from_zero_1);
        vec3 _e168 = s.at;
        vec3 up = (_e166 - _e168);
        vec3 _e175 = s.at;
        vec3 _e177 = facing(cross(right, up), (params_2.eye.xyz - _e175));
        s.normal = _e177;
    }
    uint cells = ((params_2.dims.x * params_2.dims.y) * params_2.dims.z);
    vec3 _e187 = s.at;
    vec3 grid = floor(((_e187 - params_2.origin.xyz) / params_2.cell.xyz));
    ivec3 cell = ivec3(int(grid.x), int(grid.y), int(grid.z));
    every = ((((((cell.x < 0) || (cell.y < 0)) || (cell.z < 0)) || (cell.x >= int(params_2.dims.x))) || (cell.y >= int(params_2.dims.y))) || (cell.z >= int(params_2.dims.z)));
    bool _e236 = every;
    if ((_e236 && (params_2.cell.w > 0.5))) {
        every = false;
    } else {
        bool _e243 = every;
        if (!(_e243)) {
            uint e = ((uint(cell.x) + (params_2.dims.x * (uint(cell.y) + (params_2.dims.y * uint(cell.z))))) * 4u);
            uint _e265 = b_words[e];
            first = ((cells * 4u) + _e265);
            uint _e271 = b_words[(e + 1u)];
            many = _e271;
            uint _e276 = b_words[(e + 3u)];
            every = ((_e276 & 1u) != 0u);
        }
    }
    bool _e281 = every;
    if (_e281) {
        many = params_2.limits.x;
    }
    bool casts = (params_2.control.x != 0u);
    if ((params_2.limits.w == 0u)) {
        seed = (((i_1 + 1u) * 2654435761u) ^ ((params_2.control.y + 1u) * 2246822519u));
        uint _e304 = seed;
        if ((_e304 == 0u)) {
            seed = 1u;
        }
        vec3 _e311 = s.at;
        float far_3 = length((params_2.eye.xyz - _e311));
        if ((mode == 1u)) {
            h = (((uint(out_.x) * 73856093u) ^ (uint(out_.y) * 19349663u)) ^ 2654435769u);
            uint _e331 = h;
            if ((_e331 == 0u)) {
                h = 1u;
            }
            uint _e335 = h;
            uint _e336 = next(_e335);
            uint _e337 = next(_e336);
            float _e338 = unit(_e336);
            float _e339 = unit(_e337);
            uint _e340 = next(_e337);
            float _e341 = unit(_e340);
            offset = vec3(_e338, _e339, _e341);
        }
        bool loop_init_3 = true;
        while(true) {
            if (!loop_init_3) {
                int _e505 = turn;
                turn = (_e505 + 1);
            }
            loop_init_3 = false;
            int _e356 = turn;
            if ((_e356 < 2)) {
            } else {
                break;
            }
            {
                uint j_end8_ = many;
                j = 0u;
                bool loop_init_4 = true;
                while(true) {
                    if (!loop_init_4) {
                        uint _e472 = j;
                        j = (_e472 + 1u);
                    }
                    loop_init_4 = false;
                    uint _e361 = j;
                    if ((_e361 < j_end8_)) {
                    } else {
                        break;
                    }
                    {
                        uint _e363 = j;
                        n = _e363;
                        bool _e365 = every;
                        if (!(_e365)) {
                            uint _e368 = first;
                            uint _e369 = j;
                            uint _e372 = b_words[(_e368 + _e369)];
                            n = _e372;
                        }
                        uint _e373 = n;
                        if ((_e373 >= params_2.limits.x)) {
                            continue;
                        }
                        uint _e378 = n;
                        Light l_5 = b_lights[_e378];
                        bool shadow = (l_5.settings.z > 0.5);
                        int _e388 = turn;
                        if ((!(shadow) && ((mode == 1u) || (_e388 == 1)))) {
                            continue;
                        }
                        Surface _e393 = s;
                        vec3 _e394 = light_of(l_5, _e393);
                        if (!((max(_e394.x, max(_e394.y, _e394.z)) > 0.0))) {
                            continue;
                        }
                        float _e403 = bright(_e394);
                        if ((mode == 1u)) {
                            float _e406 = total;
                            total = (_e406 + _e403);
                        }
                        if ((shadow && casts)) {
                            int _e412 = turn;
                            if (((mode == 2u) && (_e412 == 0))) {
                                vec3 _e416 = shadowed;
                                shadowed = (_e416 + _e394);
                                continue;
                            }
                            vec3 _e419 = s.at;
                            vec3 _e421 = s.normal;
                            vec3 from_7 = (_e419 + (_e421 * 0.02));
                            vec3 _e429 = luma_point(l_5.place, l_5.way, l_5.what.z, from_7);
                            uint _e430 = seed;
                            aim = Aim(_e429, _e430);
                            if ((mode == 1u)) {
                                vec3 _e436 = offset;
                                uint _e447 = n;
                                vec3 _e457 = target_of(l_5, from_7, fract((_e436 + fract((vec3(0.5) + (vec3(0.8191725, 0.67104363, 0.5497005) * float(((params_2.control.y & 1023u) + (_e447 * 7u)))))))));
                                aim.point = _e457;
                            } else {
                                uint _e458 = seed;
                                Aim _e459 = random_target(l_5, from_7, _e458);
                                aim = _e459;
                                uint _e461 = aim.seed;
                                seed = _e461;
                            }
                            Surface _e462 = s;
                            vec3 _e464 = aim.point;
                            bool _e465 = seen_buf1_(params_2, l_5, _e462, _e464);
                            if (!(_e465)) {
                                continue;
                            }
                        }
                        float _e467 = lit;
                        lit = (_e467 + _e403);
                        vec3 _e469 = sum;
                        sum = (_e469 + _e394);
                    }
                }
                int _e474 = turn;
                float _e481 = shadowed.x;
                float _e483 = shadowed.y;
                float _e485 = shadowed.z;
                if ((((_e474 == 1) || (mode != 2u)) || !((max(_e481, max(_e483, _e485)) > 0.0)))) {
                    break;
                }
                ivec2 _e492 = pixel;
                float _e494 = half_shadow(params_2, _e492, far_3, t_half);
                share = _e494;
                float _e496 = share;
                if ((_e496 >= 0.0)) {
                    vec3 _e499 = sum;
                    vec3 _e500 = shadowed;
                    float _e501 = share;
                    sum = (_e499 + (_e500 * _e501));
                    break;
                }
            }
        }
        if ((mode == 1u)) {
            float _e511 = total;
            if ((_e511 > 0.0)) {
                float _e514 = lit;
                float _e515 = total;
                share_1 = (_e514 / _e515);
            }
            vec3 _e519 = s.at;
            vec4 c_3 = (params_2.before * vec4(_e519, 1.0));
            float _e523 = share_1;
            if ((((_e523 >= 0.0) && (params_2.before_eye.w > 0.5)) && (c_3.w > 1e-5))) {
                vec2 uv_9_ = (((c_3.xy / vec2(c_3.w)) * 0.5) + vec2(0.5));
                if (((uv_9_.x > 0.0) && (uv_9_.y > 0.0))) {
                    local = ((((uv_9_.x >= 0.0) && (uv_9_.y >= 0.0)) && (uv_9_.x < 1.0)) && (uv_9_.y < 1.0));
                } else {
                    local = false;
                }
                bool _e569 = local;
                if (_e569) {
                    ivec2 size_1 = ivec2(uvec2(textureSize(t_half, 0).xy));
                    vec4 _e598 = texelFetch(t_half, ivec2(min(int(((uv_9_.x * params_2.size.x) * 0.5)), (size_1.x - 1)), min(int(((uv_9_.y * params_2.size.y) * 0.5)), (size_1.y - 1))), 0);
                    h_1 = _e598;
                    vec3 _e601 = s.at;
                    float there = length((_e601 - params_2.before_eye.xyz));
                    float _e607 = h_1.x;
                    float _e611 = h_1.y;
                    if (((_e607 >= 0.0) && (abs((_e611 - there)) < ((0.02 * there) + 0.02)))) {
                        float _e621 = h_1.x;
                        float _e622 = share_1;
                        share_1 = mix(_e621, _e622, 0.15);
                    }
                }
            }
            float _e626 = share_1;
            imageStore(t_result, out_, vec4(_e626, far_3, 0.0, 0.0));
            return;
        }
        vec3 _e631 = sum;
        imageStore(t_result, out_, vec4(clamp(_e631, vec3(0.0), vec3(65504.0)), _e92));
        return;
    }
    uint j_end10_ = many;
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            uint _e676 = j_1;
)"
R"(            j_1 = (_e676 + 1u);
        }
        loop_init_5 = false;
        uint _e643 = j_1;
        if ((_e643 < j_end10_)) {
        } else {
            break;
        }
        {
            uint _e645 = j_1;
            n_1 = _e645;
            bool _e647 = every;
            if (!(_e647)) {
                uint _e650 = first;
                uint _e651 = j_1;
                uint _e654 = b_words[(_e650 + _e651)];
                n_1 = _e654;
            }
            uint _e655 = n_1;
            if ((_e655 >= params_2.limits.x)) {
                continue;
            }
            float _e659 = total_1;
            uint _e661 = n_1;
            Light _e663 = b_lights[_e661];
            Surface _e664 = s;
            vec3 _e665 = light_of(_e663, _e664);
            float _e666 = bright(_e665);
            uint _e668 = n_1;
            float _e672 = b_lights[_e668].settings.y;
            total_1 = (_e659 + (_e666 * _e672));
        }
    }
    float x_11_ = total_1;
    float _e679 = total_1;
    if (!(!((_e679 > 0.0)))) {
        local_1 = !(((floatBitsToUint(x_11_) & 2147483647u) <= 2139095039u));
    } else {
        local_1 = true;
    }
    bool _e693 = local_1;
    if (_e693) {
        imageStore(t_result, out_, dark);
        return;
    }
    seed_1 = (((i_1 + 1u) * 747796405u) ^ ((params_2.control.y + 1u) * 2891336453u));
    uint _e707 = seed_1;
    if ((_e707 == 0u)) {
        seed_1 = 1u;
    }
    uint k_end12_ = params_2.limits.w;
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            uint _e831 = k;
            k = (_e831 + 1u);
        }
        loop_init_6 = false;
        uint _e718 = k;
        if ((_e718 < k_end12_)) {
        } else {
            break;
        }
        {
            uint _e720 = seed_1;
            uint _e721 = next(_e720);
            seed_1 = _e721;
            uint _e722 = seed_1;
            float _e723 = unit(_e722);
            float _e724 = total_1;
            float wanted = (_e723 * _e724);
            so_far = 0.0;
            weight = 0.0;
            picked = 0u;
            c = vec3(0.0);
            uint j_end13_ = many;
            j_2 = 0u;
            bool loop_init_7 = true;
            while(true) {
                if (!loop_init_7) {
                    uint _e782 = j_2;
                    j_2 = (_e782 + 1u);
                }
                loop_init_7 = false;
                uint _e738 = j_2;
                if ((_e738 < j_end13_)) {
                } else {
                    break;
                }
                {
                    uint _e740 = j_2;
                    n_2 = _e740;
                    bool _e742 = every;
                    if (!(_e742)) {
                        uint _e745 = first;
                        uint _e746 = j_2;
                        uint _e749 = b_words[(_e745 + _e746)];
                        n_2 = _e749;
                    }
                    uint _e750 = n_2;
                    if ((_e750 >= params_2.limits.x)) {
                        continue;
                    }
                    uint _e755 = n_2;
                    Light _e757 = b_lights[_e755];
                    Surface _e758 = s;
                    vec3 _e759 = light_of(_e757, _e758);
                    float _e760 = bright(_e759);
                    uint _e762 = n_2;
                    float _e766 = b_lights[_e762].settings.y;
                    float w_1 = (_e760 * _e766);
                    if ((w_1 <= 0.0)) {
                        continue;
                    }
                    float _e770 = so_far;
                    so_far = (_e770 + w_1);
                    float _e772 = so_far;
                    uint _e774 = j_2;
                    uint _e775 = many;
                    if (((wanted < _e772) || (_e774 == (_e775 - 1u)))) {
                        weight = w_1;
                        uint _e780 = n_2;
                        picked = _e780;
                        c = _e759;
                        break;
                    }
                }
            }
            float _e784 = weight;
            if ((_e784 <= 0.0)) {
                continue;
            }
            uint _e788 = picked;
            Light l_6 = b_lights[_e788];
            visible = -1.0;
            float _e794 = visible;
            if ((_e794 < 0.0)) {
                visible = 1.0;
                if (((l_6.settings.z > 0.5) && casts)) {
                    vec3 _e804 = s.at;
                    vec3 _e806 = s.normal;
                    uint _e810 = seed_1;
                    Aim _e811 = random_target(l_6, (_e804 + (_e806 * 0.02)), _e810);
                    aim_1 = _e811;
                    uint _e814 = aim_1.seed;
                    seed_1 = _e814;
                    Surface _e815 = s;
                    vec3 _e817 = aim_1.point;
                    bool _e818 = seen_buf1_(params_2, l_6, _e815, _e817);
                    if (!(_e818)) {
                        visible = 0.0;
                    }
                }
            }
            vec3 _e821 = sum_1;
            vec3 _e822 = c;
            float _e823 = total_1;
            float _e824 = weight;
            float _e826 = visible;
            sum_1 = (_e821 + (_e822 * ((_e823 / _e824) * _e826)));
        }
    }
    vec3 _e834 = sum_1;
    imageStore(t_result, out_, vec4(clamp((_e834 / vec3(float(params_2.limits.w))), vec3(0.0), vec3(65504.0)), _e92));
    return;
}

)")),
NEMI_COMPUTE_GLSL(R"(layout(binding = 5) uniform highp sampler2D t_colours;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 6) uniform highp sampler2D t_normals;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 7) uniform highp sampler2D t_own_depth;

)"),
NEMI_COMPUTE_GLSL(R"(vec2 texture_uv(vec2 uv, bool flipped) {
    return vec2(uv.x, (flipped ? (1.0 - uv.y) : uv.y));
}

)"),
NEMI_COMPUTE_GLSL(R"(float depth_at(highp sampler2D depth, vec2 uv_1, bool flipped_1) {
    vec2 _e4 = texture_uv(uv_1, flipped_1);
    vec4 _e11 = textureLod(depth, vec2(clamp(_e4, vec2(0.0), vec2(1.0))), 0.0);
    return _e11.x;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 luma_arriving(vec4 place_1, vec4 colour, vec4 way_1, vec4 settings_1, uint kind_2, vec3 at, vec3 normal) {
    float angular = 1.0;
    vec3 _e7 = luma_point(place_1, way_1, kind_2, at);
    vec3 to = (_e7 - at);
    float square = dot(to, to);
    float reach = place_1.w;
    if ((((square <= 0.0001) || (square >= (reach * reach))) || (colour.w <= 0.0))) {
        return vec3(0.0);
    }
    vec3 l_4 = (to / vec3(sqrt(square)));
    float _e25 = luma_size(settings_1, kind_2);
    float d2_ = max(square, (_e25 * _e25));
    float facing = max(0.0, dot(normal, l_4));
    if ((facing == 0.0)) {
        return vec3(0.0);
    }
    if ((kind_2 == 1u)) {
        float cone_2 = dot(way_1.xyz, -(l_4));
        if ((cone_2 <= way_1.w)) {
            return vec3(0.0);
        }
        if ((settings_1.x > way_1.w)) {
            angular = clamp(((cone_2 - way_1.w) / (settings_1.x - way_1.w)), 0.0, 1.0);
        }
    }
    float left = (1.0 - (d2_ / (reach * reach)));
    float _e65 = angular;
    return (colour.xyz * (((colour.w * facing) * _e65) * ((left * left) / (1.0 + d2_))));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 luma_reflected(vec4 place_2, vec4 colour_1, vec4 way_2, vec4 settings_2, uint kind_3, vec3 at_1, vec3 normal_1, vec3 eye, vec3 base, float metallic, float rough) {
    vec3 _e11 = luma_arriving(place_2, colour_1, way_2, settings_2, kind_3, at_1, normal_1);
    if ((((_e11.x <= 0.0) && (_e11.y <= 0.0)) && (_e11.z <= 0.0))) {
        return vec3(0.0);
    }
    vec3 _e25 = luma_point(place_2, way_2, kind_3, at_1);
    vec3 to_1 = (_e25 - at_1);
    float square_1 = dot(to_1, to_1);
    if ((square_1 <= 0.0001)) {
        return vec3(0.0);
    }
    vec3 l_5 = (to_1 / vec3(sqrt(square_1)));
    float ndl = max(dot(normal_1, l_5), 0.0);
    float ndv = max(dot(normal_1, eye), 0.0);
    if (((ndl <= 1e-5) || (ndv <= 1e-5))) {
        return vec3(0.0);
    }
    vec3 middle = (eye + l_5);
    float middle_square = dot(middle, middle);
    if ((middle_square <= 1e-8)) {
        return vec3(0.0);
    }
    vec3 h_2 = (middle / vec3(sqrt(middle_square)));
    float ndh = max(dot(normal_1, h_2), 0.0);
    float vdh = max(dot(eye, h_2), 0.0);
    float narrow = max(0.045, rough);
    float _e65 = luma_size(settings_2, kind_3);
    float alpha = clamp((narrow + ((_e65 / sqrt(square_1)) * 0.5)), 0.045, 1.0);
    float energy = ((narrow * narrow) / (alpha * alpha));
    float a2_ = (((alpha * alpha) * alpha) * alpha);
    float d = (((ndh * ndh) * (a2_ - 1.0)) + 1.0);
    float k_2 = (((alpha + 1.0) * (alpha + 1.0)) * 0.125);
    float shadowing = ((ndl / ((ndl * (1.0 - k_2)) + k_2)) * (ndv / ((ndv * (1.0 - k_2)) + k_2)));
    vec3 f0_ = mix(vec3(0.04), base, metallic);
    vec3 f = (f0_ + ((vec3(1.0) - f0_) * pow(max((1.0 - vdh), 0.0), 5.0)));
    vec3 diffuse = (((base * (1.0 - metallic)) * (vec3(1.0) - f)) * 0.31830987);
    return (_e11 * (diffuse + (f * ((((energy * a2_) / ((3.1415927 * d) * d)) * shadowing) / max(((4.0 * ndl) * ndv), 1e-5)))));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 light_of(Light l, Surface s_1) {
    {
        vec3 _e14 = luma_reflected(l.place, l.colour, l.way, l.settings, l.what.z, s_1.at, s_1.normal, s_1.eye, s_1.base, s_1.metallic, s_1.rough);
        return _e14;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(bool crosses(vec3 from_3, vec3 way_3, vec3 low, vec3 high, float far) {
    float entry = 0.0;
    float leave = 0.0;
    int axis = 0;
    bool local_6 = false;
    if ((((low.x > high.x) || (low.y > high.y)) || (low.z > high.z))) {
        return false;
    }
    leave = far;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e63 = axis;
            axis = (_e63 + 1);
        }
        loop_init = false;
        int _e23 = axis;
        if ((_e23 < 3)) {
        } else {
            break;
        }
        {
            int _e25 = axis;
            float q = from_3[_e25];
            int _e27 = axis;
            float v = way_3[_e27];
            if ((abs(v) < 1e-10)) {
                int _e32 = axis;
                if (!((q < low[_e32]))) {
                    int _e38 = axis;
                    local_6 = (q > high[_e38]);
                } else {
                    local_6 = true;
                }
                bool _e42 = local_6;
                if (_e42) {
                    return false;
                }
                continue;
            }
            int _e44 = axis;
            float a_1 = ((low[_e44] - q) / v);
            int _e48 = axis;
            float b = ((high[_e48] - q) / v);
            float _e52 = entry;
            entry = max(_e52, min(a_1, b));
            float _e55 = leave;
            leave = min(_e55, max(a_1, b));
            float _e58 = entry;
            float _e59 = leave;
            if ((_e58 > _e59)) {
                return false;
            }
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(float half_shadow(S3_Screen params, ivec2 at_2, float far_1, highp sampler2D half_) {
    float sum_2 = 0.0;
    float weight_1 = 0.0;
    int k_1 = 0;
    ivec2 size = ivec2(uvec2(textureSize(half_, 0).xy));
    vec2 h_3 = ((vec2(float(at_2.x), float(at_2.y)) - vec2(float((params.control.y & 1u)), float(((params.control.y >> 1u) & 1u)))) * 0.5);
    vec2 low_1 = floor(h_3);
    vec2 f_1 = (h_3 - low_1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e110 = k_1;
            k_1 = (_e110 + 1);
        }
        loop_init_1 = false;
        int _e36 = k_1;
        if ((_e36 < 16)) {
        } else {
            break;
        }
        {
            int _e38 = k_1;
            int _e43 = k_1;
            ivec2 o = ivec2(((_e38 - 4 * (_e38 / 4)) - 1), ((_e43 / 4) - 1));
            vec4 s_4 = texelFetch(half_, ivec2(min(max((int(low_1.x) + o.x), 0), (size.x - 1)), min(max((int(low_1.y) + o.y), 0), (size.y - 1))), 0);
            float w = ((max(0.0, (1.5 - abs((float(o.x) - f_1.x)))) * max(0.0, (1.5 - abs((float(o.y) - f_1.y))))) + 0.001);
            if (((s_4.x >= 0.0) && (abs((s_4.y - far_1)) < ((0.02 * far_1) + 0.02)))) {
                float _e103 = sum_2;
                sum_2 = (_e103 + (s_4.x * w));
                float _e107 = weight_1;
                weight_1 = (_e107 + w);
            }
        }
    }
    float _e112 = weight_1;
    if ((_e112 > 0.05)) {
        float _e115 = sum_2;
        float _e116 = weight_1;
        return (_e115 / _e116);
    }
    return -1.0;
}

)"),
NEMI_COMPUTE_GLSL(R"(float trace_buf0_(uint count_1, vec3 from_4, vec3 way_4, float limit, vec2 cone, bool any_) {
    float best_1 = 0.0;
    float padding = 0.0;
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    int depth_1 = 1;
    uint j_3 = 0u;
    float hit = 0.0;
    best_1 = limit;
    if ((count_1 == 0u)) {
        float _e9 = best_1;
        return _e9;
    }
    uint _e10 = head_of(count_1);
    while(true) {
        int _e82 = depth_1;
        if ((_e82 > 0)) {
        } else {
            break;
        }
        {
            int _e85 = depth_1;
            depth_1 = (_e85 - 1);
            int _e88 = depth_1;
            uint i = stack[_e88];
            if ((i >= count_1)) {
                continue;
            }
            vec4 _e95 = b_nodes[i].low;
            vec4 _e100 = b_nodes[i].high;
            float _e102 = best_1;
            float _e103 = padding;
            bool _e105 = crosses(from_4, way_4, _e95.xyz, _e100.xyz, (_e102 + _e103));
            if (!(_e105)) {
                continue;
            }
            uvec4 info = b_nodes[i].info;
            if ((info.w == 0u)) {
                bool two = (~(info.y) != 0u);
                int _e118 = depth_1;
                if (((_e118 + (two ? 2 : 1)) <= 64)) {
                    if (two) {
                        int _e125 = depth_1;
                        stack[_e125] = info.y;
                        int _e128 = depth_1;
                        depth_1 = (_e128 + 1);
                    }
                    int _e131 = depth_1;
                    stack[_e131] = info.x;
                    int _e134 = depth_1;
                    depth_1 = (_e134 + 1);
                }
                continue;
            }
            uint j_end4_ = (info.z + info.w);
            j_3 = info.z;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    uint _e213 = j_3;
                    j_3 = (_e213 + 1u);
                }
                loop_init_2 = false;
                uint _e143 = j_3;
                if ((_e143 < j_end4_)) {
                } else {
                    break;
                }
                {
                    uint _e146 = j_3;
                    vec4 _e149 = b_triangles[_e146].a;
                    vec3 corner = _e149.xyz;
                    uint _e152 = j_3;
                    vec4 _e155 = b_triangles[_e152].b;
                    vec3 e1_ = (_e155.xyz - corner);
                    uint _e159 = j_3;
                    vec4 _e162 = b_triangles[_e159].c;
                    vec3 e2_ = (_e162.xyz - corner);
                    vec3 p = cross(way_4, e2_);
                    float det = dot(e1_, p);
                    if ((abs(det) < 1e-10)) {
                        continue;
                    }
                    float inverse_ = (1.0 / det);
                    vec3 s_5 = (from_4 - corner);
                    float u_2 = (dot(s_5, p) * inverse_);
                    if (((u_2 < -5e-7) || (u_2 > 1.0000005))) {
                        continue;
                    }
                    vec3 q_1 = cross(s_5, e1_);
                    float v_1 = (dot(way_4, q_1) * inverse_);
                    if (((v_1 < -5e-7) || ((u_2 + v_1) > 1.0000005))) {
                        continue;
                    }
                    hit = (dot(e2_, q_1) * inverse_);
                    float _e192 = hit;
                    float _e195 = hit;
                    float _e196 = best_1;
                    float _e197 = padding;
                    if (!(((_e192 > 0.001) && (_e195 < (_e196 + _e197))))) {
                        continue;
                    }
                    float _e203 = hit;
                    float _e206 = hit;
                    float _e207 = best_1;
                    if (((_e203 > 0.001) && (_e206 < _e207))) {
                        float _e210 = hit;
                        best_1 = _e210;
                        if (any_) {
                            float _e211 = best_1;
                            return _e211;
                        }
                    }
                }
            }
        }
    }
    float _e215 = best_1;
    return _e215;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool seen_buf1_(S3_Screen params_1, Light l_3, Surface s_3, vec3 target) {
    vec3 from_6 = (s_3.at + (s_3.normal * 0.02));
    vec3 way_6 = (target - from_6);
    float far_2 = length(way_6);
    if ((far_2 <= 0.05)) {
        return true;
    }
    float limit_2 = (far_2 - 0.03);
    float _e25 = luma_size(l_3.settings, l_3.what.z);
    float _e28 = trace_buf0_(params_1.control.x, from_6, (way_6 / vec3(far_2)), limit_2, vec2(s_3.print, _e25), true);
    return (_e28 >= limit_2);
}

)"),
NEMI_COMPUTE_GLSL((R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    ivec2 pixel = ivec2(0);
    Surface s = Surface(vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool every = false;
    uint first = 0u;
    uint many = 0u;
    uint seed = 0u;
    vec3 offset = vec3(0.0);
    uint h = 0u;
    vec3 sum = vec3(0.0);
    vec3 shadowed = vec3(0.0);
    float lit = 0.0;
    float total = 0.0;
    int turn = 0;
    uint j = 0u;
    uint n = 0u;
    Aim aim = Aim(vec3(0.0), 0u);
    float share = 0.0;
    float share_1 = -1.0;
    bool local_4 = false;
    vec4 h_1 = vec4(0.0);
    float total_1 = 0.0;
    uint j_1 = 0u;
    uint n_1 = 0u;
    bool local_5 = false;
    uint seed_1 = 0u;
    vec3 sum_1 = vec3(0.0);
    uint k = 0u;
    float so_far = 0.0;
    float weight = 0.0;
    uint picked = 0u;
    vec3 c = vec3(0.0);
    uint j_2 = 0u;
    uint n_2 = 0u;
    float visible = 0.0;
    Aim aim_1 = Aim(vec3(0.0), 0u);
    S3_Screen params_2 = b_params;
    uint i_1 = id.x;
    if ((i_1 >= params_2.limits.z)) {
        return;
    }
    uint _e8 = params_2.control.z;
    ivec2 out_ = ivec2(int((i_1 - _e8 * (i_1 / _e8))), int((i_1 / params_2.control.z)));
    vec4 nothing = vec4(0.0);
    bool _e22 = usable_buf2_(params_2.control.x, params_2.sizes.xy);
    if (!(_e22)) {
        imageStore(t_result, out_, nothing);
        return;
    }
    uint mode = ((params_2.limits.w == 0u) ? params_2.limits.y : 0u);
    pixel = out_;
    if ((mode == 1u)) {
        pixel = ivec2(min(((out_.x * 2) + int((params_2.control.y & 1u))), (int(params_2.size.x) - 1)), min(((out_.y * 2) + int(((params_2.control.y >> 1u) & 1u))), (int(params_2.size.y) - 1)));
    }
    int _e70 = pixel.x;
    int _e73 = pixel.y;
    vec2 uv_6_ = ((vec2(float(_e70), float(_e73)) + vec2(0.5)) / params_2.size.xy);
    bool flipped_2 = (params_2.eye.w > 0.5);
    bool from_zero_8_ = (params_2.control.w != 0u);
    float _e92 = depth_at(t_depth, uv_6_, flipped_2);
    if (((_e92 >= 0.99999) || (_e92 <= 0.0))) {
        imageStore(t_result, out_, nothing);
        return;
    }
    vec4 dark = vec4(0.0, 0.0, 0.0, _e92);
    if ((params_2.limits.x == 0u)) {
        imageStore(t_result, out_, dark);
        return;
    }
    mat4x4 inverse_5_ = params_2.inverse_;
    vec4 h_9_ = (inverse_5_ * vec4(((uv_6_ * 2.0) - vec2(1.0)), (from_zero_8_ ? _e92 : ((_e92 * 2.0) - 1.0)), 1.0));
    s = Surface(((h_9_.xyz / vec3(max(abs(h_9_.w), 1e-8))) * ((h_9_.w < 0.0) ? -1.0 : 1.0)), vec3(0.0, 1.0, 0.0), vec3(0.0), vec3(0.0), 0.0, 1.0, 0.0);
    {
        float _e152 = depth_at(t_own_depth, uv_6_, flipped_2);
        vec2 _e153 = texture_uv(uv_6_, flipped_2);
        vec4 material = textureLod(t_colours, vec2(_e153), 0.0);
        vec4 v_10_ = textureLod(t_normals, vec2(_e153), 0.0);
        float n2_ = dot(v_10_.xyz, v_10_.xyz);
        vec3 _e168 = s.at;
        vec3 eye_1 = (params_2.eye.xyz - _e168);
        float v2_ = dot(eye_1, eye_1);
        if (!((((_e152 >= 0.99999) || (abs((_e152 - _e92)) > 0.008)) || (n2_ < 0.25)))) {
            if (((floatBitsToUint(v_10_.x) & 2147483647u) <= 2139095039u)) {
                local_1 = ((floatBitsToUint(v_10_.y) & 2147483647u) <= 2139095039u);
            } else {
                local_1 = false;
            }
            bool _e199 = local_1;
            if (_e199) {
                local_2 = ((floatBitsToUint(v_10_.z) & 2147483647u) <= 2139095039u);
            } else {
                local_2 = false;
            }
            bool _e209 = local_2;
            if (_e209) {
                local_3 = ((floatBitsToUint(v_10_.w) & 2147483647u) <= 2139095039u);
            } else {
                local_3 = false;
            }
            bool _e219 = local_3;
            local = !(_e219);
        } else {
            local = true;
        }
        bool _e222 = local;
        if ((_e222 || (v2_ < 1e-8))) {
            imageStore(t_result, out_, dark);
            return;
        }
        s.normal = (v_10_.xyz / vec3(sqrt(n2_)));
        s.eye = (eye_1 / vec3(sqrt(v2_)));
        s.base = clamp(material.xyz, vec3(0.0), vec3(1.0));
        s.metallic = clamp(material.w, 0.0, 1.0);
        s.rough = clamp(v_10_.w, 0.045, 1.0);
    }
    uint cells = ((params_2.dims.x * params_2.dims.y) * params_2.dims.z);
    vec3 _e262 = s.at;
    vec3 grid = floor(((_e262 - params_2.origin.xyz) / params_2.cell.xyz));
    ivec3 cell = ivec3(int(grid.x), int(grid.y), int(grid.z));
    every = ((((((cell.x < 0) || (cell.y < 0)) || (cell.z < 0)) || (cell.x >= int(params_2.dims.x))) || (cell.y >= int(params_2.dims.y))) || (cell.z >= int(params_2.dims.z)));
    bool _e311 = every;
    if ((_e311 && (params_2.cell.w > 0.5))) {
        every = false;
    } else {
        bool _e318 = every;
        if (!(_e318)) {
            uint e = ((uint(cell.x) + (params_2.dims.x * (uint(cell.y) + (params_2.dims.y * uint(cell.z))))) * 4u);
            uint _e340 = b_words[e];
            first = ((cells * 4u) + _e340);
            uint _e346 = b_words[(e + 1u)];
            many = _e346;
            uint _e351 = b_words[(e + 3u)];
            every = ((_e351 & 1u) != 0u);
        }
    }
    bool _e356 = every;
    if (_e356) {
        many = params_2.limits.x;
    }
    bool casts = (params_2.control.x != 0u);
    if ((params_2.limits.w == 0u)) {
        seed = (((i_1 + 1u) * 2654435761u) ^ ((params_2.control.y + 1u) * 2246822519u));
        uint _e379 = seed;
        if ((_e379 == 0u)) {
            seed = 1u;
        }
        vec3 _e386 = s.at;
        float far_3 = length((params_2.eye.xyz - _e386));
        if ((mode == 1u)) {
            h = (((uint(out_.x) * 73856093u) ^ (uint(out_.y) * 19349663u)) ^ 2654435769u);
            uint _e406 = h;
            if ((_e406 == 0u)) {
                h = 1u;
            }
            uint _e410 = h;
            uint _e411 = next(_e410);
            uint _e412 = next(_e411);
            float _e413 = unit(_e411);
            float _e414 = unit(_e412);
            uint _e415 = next(_e412);
            float _e416 = unit(_e415);
            offset = vec3(_e413, _e414, _e416);
        }
        bool loop_init_3 = true;
        while(true) {
            if (!loop_init_3) {
                int _e580 = turn;
                turn = (_e580 + 1);
            }
            loop_init_3 = false;
            int _e431 = turn;
            if ((_e431 < 2)) {
            } else {
                break;
            }
            {
                uint j_end12_ = many;
                j = 0u;
                bool loop_init_4 = true;
                while(true) {
                    if (!loop_init_4) {
                        uint _e547 = j;
                        j = (_e547 + 1u);
                    }
                    loop_init_4 = false;
                    uint _e436 = j;
                    if ((_e436 < j_end12_)) {
                    } else {
                        break;
                    }
                    {
                        uint _e438 = j;
                        n = _e438;
                        bool _e440 = every;
                        if (!(_e440)) {
                            uint _e443 = first;
                            uint _e444 = j;
                            uint _e447 = b_words[(_e443 + _e444)];
                            n = _e447;
                        }
                        uint _e448 = n;
                        if ((_e448 >= params_2.limits.x)) {
                            continue;
                        }
                        uint _e453 = n;
                        Light l_6 = b_lights[_e453];
                        bool shadow = (l_6.settings.z > 0.5);
                        int _e463 = turn;
                        if ((!(shadow) && ((mode == 1u) || (_e463 == 1)))) {
                            continue;
                        }
                        Surface _e468 = s;
                        vec3 _e469 = light_of(l_6, _e468);
                        if (!((max(_e469.x, max(_e469.y, _e469.z)) > 0.0))) {
                            continue;
                        }
                        float _e478 = bright(_e469);
                        if ((mode == 1u)) {
                            float _e481 = total;
                            total = (_e481 + _e478);
                        }
                        if ((shadow && casts)) {
                            int _e487 = turn;
                            if (((mode == 2u) && (_e487 == 0))) {
                                vec3 _e491 = shadowed;
                                shadowed = (_e491 + _e469);
                                continue;
                            }
                            vec3 _e494 = s.at;
                            vec3 _e496 = s.normal;
                            vec3 from_7 = (_e494 + (_e496 * 0.02));
                            vec3 _e504 = luma_point(l_6.place, l_6.way, l_6.what.z, from_7);
                            uint _e505 = seed;
                            aim = Aim(_e504, _e505);
                            if ((mode == 1u)) {
                                vec3 _e511 = offset;
                                uint _e522 = n;
                                vec3 _e532 = target_of(l_6, from_7, fract((_e511 + fract((vec3(0.5) + (vec3(0.8191725, 0.67104363, 0.5497005) * float(((params_2.control.y & 1023u) + (_e522 * 7u)))))))));
                                aim.point = _e532;
                            } else {
                                uint _e533 = seed;
                                Aim _e534 = random_target(l_6, from_7, _e533);
                                aim = _e534;
                                uint _e536 = aim.seed;
                                seed = _e536;
                            }
                            Surface _e537 = s;
                            vec3 _e539 = aim.point;
                            bool _e540 = seen_buf1_(params_2, l_6, _e537, _e539);
                            if (!(_e540)) {
                                continue;
                            }
                        }
                        float _e542 = lit;
                        lit = (_e542 + _e478);
                        vec3 _e544 = sum;
                        sum = (_e544 + _e469);
                    }
                }
                int _e549 = turn;
                float _e556 = shadowed.x;
                float _e558 = shadowed.y;
                float _e560 = shadowed.z;
                if ((((_e549 == 1) || (mode != 2u)) || !((max(_e556, max(_e558, _e560)) > 0.0)))) {
                    break;
                }
                ivec2 _e567 = pixel;
                float _e569 = half_shadow(params_2, _e567, far_3, t_half);
                share = _e569;
                float _e571 = share;
                if ((_e571 >= 0.0)) {
                    vec3 _e574 = sum;
                    vec3 _e575 = shadowed;
                    float _e576 = share;
                    sum = (_e574 + (_e575 * _e576));
                    break;
                }
            }
        }
        if ((mode == 1u)) {
            float _e586 = total;
            if ((_e586 > 0.0)) {
                float _e589 = lit;
                float _e590 = total;
                share_1 = (_e589 / _e590);
            }
            vec3 _e594 = s.at;
            vec4 c_3 = (params_2.before * vec4(_e594, 1.0));
            float _e598 = share_1;
            if ((((_e598 >= 0.0) && (params_2.before_eye.w > 0.5)) && (c_3.w > 1e-5))) {
                vec2 uv_13_ = (((c_3.xy / vec2(c_3.w)) * 0.5) + vec2(0.5));
                if (((uv_13_.x > 0.0) && (uv_13_.y > 0.0))) {
                    local_4 = ((((uv_13_.x >= 0.0) && (uv_13_.y >= 0.0)) && (uv_13_.x < 1.0)) && (uv_13_.y < 1.0));
                } else {
                    local_4 = false;
                }
                bool _e644 = local_4;
                if (_e644) {
)"
R"(                    ivec2 size_1 = ivec2(uvec2(textureSize(t_half, 0).xy));
                    vec4 _e673 = texelFetch(t_half, ivec2(min(int(((uv_13_.x * params_2.size.x) * 0.5)), (size_1.x - 1)), min(int(((uv_13_.y * params_2.size.y) * 0.5)), (size_1.y - 1))), 0);
                    h_1 = _e673;
                    vec3 _e676 = s.at;
                    float there = length((_e676 - params_2.before_eye.xyz));
                    float _e682 = h_1.x;
                    float _e686 = h_1.y;
                    if (((_e682 >= 0.0) && (abs((_e686 - there)) < ((0.02 * there) + 0.02)))) {
                        float _e696 = h_1.x;
                        float _e697 = share_1;
                        share_1 = mix(_e696, _e697, 0.15);
                    }
                }
            }
            float _e701 = share_1;
            imageStore(t_result, out_, vec4(_e701, far_3, 0.0, 0.0));
            return;
        }
        vec3 _e706 = sum;
        imageStore(t_result, out_, vec4(clamp(_e706, vec3(0.0), vec3(65504.0)), _e92));
        return;
    }
    uint j_end14_ = many;
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            uint _e751 = j_1;
            j_1 = (_e751 + 1u);
        }
        loop_init_5 = false;
        uint _e718 = j_1;
        if ((_e718 < j_end14_)) {
        } else {
            break;
        }
        {
            uint _e720 = j_1;
            n_1 = _e720;
            bool _e722 = every;
            if (!(_e722)) {
                uint _e725 = first;
                uint _e726 = j_1;
                uint _e729 = b_words[(_e725 + _e726)];
                n_1 = _e729;
            }
            uint _e730 = n_1;
            if ((_e730 >= params_2.limits.x)) {
                continue;
            }
            float _e734 = total_1;
            uint _e736 = n_1;
            Light _e738 = b_lights[_e736];
            Surface _e739 = s;
            vec3 _e740 = light_of(_e738, _e739);
            float _e741 = bright(_e740);
            uint _e743 = n_1;
            float _e747 = b_lights[_e743].settings.y;
            total_1 = (_e734 + (_e741 * _e747));
        }
    }
    float x_15_ = total_1;
    float _e754 = total_1;
    if (!(!((_e754 > 0.0)))) {
        local_5 = !(((floatBitsToUint(x_15_) & 2147483647u) <= 2139095039u));
    } else {
        local_5 = true;
    }
    bool _e768 = local_5;
    if (_e768) {
        imageStore(t_result, out_, dark);
        return;
    }
    seed_1 = (((i_1 + 1u) * 747796405u) ^ ((params_2.control.y + 1u) * 2891336453u));
    uint _e782 = seed_1;
    if ((_e782 == 0u)) {
        seed_1 = 1u;
    }
    uint k_end16_ = params_2.limits.w;
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            uint _e906 = k;
            k = (_e906 + 1u);
        }
        loop_init_6 = false;
        uint _e793 = k;
        if ((_e793 < k_end16_)) {
        } else {
            break;
        }
        {
            uint _e795 = seed_1;
            uint _e796 = next(_e795);
            seed_1 = _e796;
            uint _e797 = seed_1;
            float _e798 = unit(_e797);
            float _e799 = total_1;
            float wanted = (_e798 * _e799);
            so_far = 0.0;
            weight = 0.0;
            picked = 0u;
            c = vec3(0.0);
            uint j_end17_ = many;
            j_2 = 0u;
            bool loop_init_7 = true;
            while(true) {
                if (!loop_init_7) {
                    uint _e857 = j_2;
                    j_2 = (_e857 + 1u);
                }
                loop_init_7 = false;
                uint _e813 = j_2;
                if ((_e813 < j_end17_)) {
                } else {
                    break;
                }
                {
                    uint _e815 = j_2;
                    n_2 = _e815;
                    bool _e817 = every;
                    if (!(_e817)) {
                        uint _e820 = first;
                        uint _e821 = j_2;
                        uint _e824 = b_words[(_e820 + _e821)];
                        n_2 = _e824;
                    }
                    uint _e825 = n_2;
                    if ((_e825 >= params_2.limits.x)) {
                        continue;
                    }
                    uint _e830 = n_2;
                    Light _e832 = b_lights[_e830];
                    Surface _e833 = s;
                    vec3 _e834 = light_of(_e832, _e833);
                    float _e835 = bright(_e834);
                    uint _e837 = n_2;
                    float _e841 = b_lights[_e837].settings.y;
                    float w_1 = (_e835 * _e841);
                    if ((w_1 <= 0.0)) {
                        continue;
                    }
                    float _e845 = so_far;
                    so_far = (_e845 + w_1);
                    float _e847 = so_far;
                    uint _e849 = j_2;
                    uint _e850 = many;
                    if (((wanted < _e847) || (_e849 == (_e850 - 1u)))) {
                        weight = w_1;
                        uint _e855 = n_2;
                        picked = _e855;
                        c = _e834;
                        break;
                    }
                }
            }
            float _e859 = weight;
            if ((_e859 <= 0.0)) {
                continue;
            }
            uint _e863 = picked;
            Light l_7 = b_lights[_e863];
            visible = -1.0;
            float _e869 = visible;
            if ((_e869 < 0.0)) {
                visible = 1.0;
                if (((l_7.settings.z > 0.5) && casts)) {
                    vec3 _e879 = s.at;
                    vec3 _e881 = s.normal;
                    uint _e885 = seed_1;
                    Aim _e886 = random_target(l_7, (_e879 + (_e881 * 0.02)), _e885);
                    aim_1 = _e886;
                    uint _e889 = aim_1.seed;
                    seed_1 = _e889;
                    Surface _e890 = s;
                    vec3 _e892 = aim_1.point;
                    bool _e893 = seen_buf1_(params_2, l_7, _e890, _e892);
                    if (!(_e893)) {
                        visible = 0.0;
                    }
                }
            }
            vec3 _e896 = sum_1;
            vec3 _e897 = c;
            float _e898 = total_1;
            float _e899 = weight;
            float _e901 = visible;
            sum_1 = (_e896 + (_e897 * ((_e898 / _e899) * _e901)));
        }
    }
    vec3 _e909 = sum_1;
    imageStore(t_result, out_, vec4(clamp((_e909 / vec3(float(params_2.limits.w))), vec3(0.0), vec3(65504.0)), _e92));
    return;
}

)")),
NEMI_COMPUTE_GLSL(R"(uint head_of(uint count) {
    {
        return (count + 1u);
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(bool usable_buf2_(uint count_2, uvec2 sizes) {
    {
        if (((count_2 == 0u) || (count_2 >= sizes.x))) {
            return false;
        }
        uint _e12 = b_nodes[count_2].info.x;
        if ((_e12 != 2147483648u)) {
            return false;
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S2_Node {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct Light {
    vec4 place;
    vec4 colour;
    vec4 way;
    vec4 settings;
    uvec4 what;
};
struct Surface {
    vec3 at;
    vec3 normal;
    vec3 eye;
    vec3 base;
    float metallic;
    float rough;
    float print;
};
struct S2_Heights {
    uint encoding;
    uint wide;
    uint high;
    uint data;
    uint mode;
    uint seed;
    vec2 metric;
    float bound;
    float cell;
    float small;
    float large;
    float grain;
    float aspect;
    float density;
    bool ok;
};
struct S2_Raised {
    float raised;
    float most;
    bool grains;
    bool on_heights;
    S2_Heights d;
    ivec2 key;
    vec2 lattice;
    vec2 uv;
    vec2 across;
    vec2 along;
    vec3 way;
    float print;
    float fade;
    float farthest;
};
struct S2_Axes {
    vec3 u;
    vec3 v;
    bool ok;
};
struct S2_Meeting {
    vec3 way;
    vec2 uv;
    bool ok;
};
struct S2_Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
    vec4 albedo;
};
struct S3_Screen {
    mat4x4 inverse_;
    vec4 eye;
    vec4 size;
    vec4 origin;
    vec4 cell;
    uvec4 dims;
    uvec4 limits;
    uvec4 control;
    mat4x4 before;
    vec4 before_eye;
    uvec4 sizes;
};
struct Aim {
    vec3 point;
    uint seed;
};
layout(binding = 0,rgba16f) writeonly uniform highp image2D t_result;

)"),
NEMI_COMPUTE_GLSL(R"(vec3 world_at(mat4x4 inverse_, vec2 uv_2, float depth_1, bool from_zero) {
    vec4 h_4 = (inverse_ * vec4(((uv_2 * 2.0) - vec2(1.0)), (from_zero ? depth_1 : ((depth_1 * 2.0) - 1.0)), 1.0));
    return ((h_4.xyz / vec3(max(abs(h_4.w), 1e-8))) * ((h_4.w < 0.0) ? -1.0 : 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool real(float x) {
    return ((floatBitsToUint(x) & 2147483647u) <= 2139095039u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint next(uint seed_2) {
    uint x_1 = 0u;
    x_1 = seed_2;
    uint _e2 = x_1;
    uint _e3 = x_1;
    x_1 = (_e2 ^ (_e3 << 13u));
    uint _e7 = x_1;
    uint _e8 = x_1;
    x_1 = (_e7 ^ (_e8 >> 17u));
    uint _e12 = x_1;
    uint _e13 = x_1;
    return (_e12 ^ (_e13 << 5u));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 luma_arriving(vec4 place_1, vec4 colour, vec4 way_1, vec4 settings_1, uint kind_2, vec3 at, vec3 normal) {
    float angular = 1.0;
    vec3 _e7 = luma_point(place_1, way_1, kind_2, at);
    vec3 to = (_e7 - at);
    float square = dot(to, to);
    float reach = place_1.w;
    if ((((square <= 0.0001) || (square >= (reach * reach))) || (colour.w <= 0.0))) {
        return vec3(0.0);
    }
    vec3 l_4 = (to / vec3(sqrt(square)));
    float _e25 = luma_size(settings_1, kind_2);
    float d2_ = max(square, (_e25 * _e25));
    float facing = max(0.0, dot(normal, l_4));
    if ((facing == 0.0)) {
        return vec3(0.0);
    }
    if ((kind_2 == 1u)) {
        float cone_10 = dot(way_1.xyz, -(l_4));
        if ((cone_10 <= way_1.w)) {
            return vec3(0.0);
        }
        if ((settings_1.x > way_1.w)) {
            angular = clamp(((cone_10 - way_1.w) / (settings_1.x - way_1.w)), 0.0, 1.0);
        }
    }
    float left = (1.0 - (d2_ / (reach * reach)));
    float _e65 = angular;
    return (colour.xyz * (((colour.w * facing) * _e65) * ((left * left) / (1.0 + d2_))));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 luma_reflected(vec4 place_2, vec4 colour_1, vec4 way_2, vec4 settings_2, uint kind_3, vec3 at_1, vec3 normal_1, vec3 eye, vec3 base, float metallic, float rough) {
    vec3 _e11 = luma_arriving(place_2, colour_1, way_2, settings_2, kind_3, at_1, normal_1);
    if ((((_e11.x <= 0.0) && (_e11.y <= 0.0)) && (_e11.z <= 0.0))) {
        return vec3(0.0);
    }
    vec3 _e25 = luma_point(place_2, way_2, kind_3, at_1);
    vec3 to_1 = (_e25 - at_1);
    float square_1 = dot(to_1, to_1);
    if ((square_1 <= 0.0001)) {
        return vec3(0.0);
    }
    vec3 l_5 = (to_1 / vec3(sqrt(square_1)));
    float ndl = max(dot(normal_1, l_5), 0.0);
    float ndv = max(dot(normal_1, eye), 0.0);
    if (((ndl <= 1e-5) || (ndv <= 1e-5))) {
        return vec3(0.0);
    }
    vec3 middle = (eye + l_5);
    float middle_square = dot(middle, middle);
    if ((middle_square <= 1e-8)) {
        return vec3(0.0);
    }
    vec3 h_5 = (middle / vec3(sqrt(middle_square)));
    float ndh = max(dot(normal_1, h_5), 0.0);
    float vdh = max(dot(eye, h_5), 0.0);
    float narrow = max(0.045, rough);
    float _e65 = luma_size(settings_2, kind_3);
    float alpha_2 = clamp((narrow + ((_e65 / sqrt(square_1)) * 0.5)), 0.045, 1.0);
    float energy = ((narrow * narrow) / (alpha_2 * alpha_2));
    float a2_ = (((alpha_2 * alpha_2) * alpha_2) * alpha_2);
    float d_4 = (((ndh * ndh) * (a2_ - 1.0)) + 1.0);
    float k_2 = (((alpha_2 + 1.0) * (alpha_2 + 1.0)) * 0.125);
    float shadowing = ((ndl / ((ndl * (1.0 - k_2)) + k_2)) * (ndv / ((ndv * (1.0 - k_2)) + k_2)));
    vec3 f0_ = mix(vec3(0.04), base, metallic);
    vec3 f = (f0_ + ((vec3(1.0) - f0_) * pow(max((1.0 - vdh), 0.0), 5.0)));
    vec3 diffuse = (((base * (1.0 - metallic)) * (vec3(1.0) - f)) * 0.31830987);
    return (_e11 * (diffuse + (f * ((((energy * a2_) / ((3.1415927 * d_4) * d_4)) * shadowing) / max(((4.0 * ndl) * ndv), 1e-5)))));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 target_of(Light l_1, vec3 from_1, vec3 u) {
    vec3 c_2 = vec3(0.0);
    vec3 _e7 = luma_point(l_1.place, l_1.way, l_1.what.z, from_1);
    c_2 = _e7;
    if ((l_1.what.z == 3u)) {
        c_2 = (l_1.place.xyz + (l_1.way.xyz * (((u.x * 2.0) - 1.0) * l_1.way.w)));
    }
    float _e30 = luma_size(l_1.settings, l_1.what.z);
    if ((_e30 > 0.0)) {
        float z_2 = ((u.y * 2.0) - 1.0);
        float a_1 = (u.z * 6.2831855);
        float r = (sqrt(max(0.0, (1.0 - (z_2 * z_2)))) * _e30);
        vec3 _e48 = c_2;
        c_2 = (_e48 + vec3((r * cos(a_1)), (z_2 * _e30), (r * sin(a_1))));
    }
    vec3 _e56 = c_2;
    return _e56;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool crosses(vec3 from_2, vec3 way_3, vec3 low, vec3 high, float far) {
    float entry = 0.0;
    float leave = 0.0;
    int axis = 0;
    bool local_6 = false;
    if ((((low.x > high.x) || (low.y > high.y)) || (low.z > high.z))) {
        return false;
    }
    leave = far;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e63 = axis;
            axis = (_e63 + 1);
        }
        loop_init = false;
        int _e23 = axis;
        if ((_e23 < 3)) {
        } else {
            break;
        }
        {
            int _e25 = axis;
            float q = from_2[_e25];
            int _e27 = axis;
            float v_11 = way_3[_e27];
            if ((abs(v_11) < 1e-10)) {
                int _e32 = axis;
                if (!((q < low[_e32]))) {
                    int _e38 = axis;
                    local_6 = (q > high[_e38]);
                } else {
                    local_6 = true;
                }
                bool _e42 = local_6;
                if (_e42) {
                    return false;
                }
                continue;
            }
            int _e44 = axis;
            float a_2 = ((low[_e44] - q) / v_11);
            int _e48 = axis;
            float b = ((high[_e48] - q) / v_11);
            float _e52 = entry;
            entry = max(_e52, min(a_2, b));
            float _e55 = leave;
            leave = min(_e55, max(a_2, b));
            float _e58 = entry;
            float _e59 = leave;
            if ((_e58 > _e59)) {
                return false;
            }
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(float wide_at(vec2 cone, float hit, float limit) {
    return mix(cone.x, cone.y, clamp((hit / max(limit, 1e-6)), 0.0, 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(float level_of(vec3 e1_, vec3 e2_, vec3 way_4, vec2 du, vec2 dv, vec2 size, float hit_1, float limit_1, vec2 cone_1) {
    vec3 n_4 = cross(e1_, e2_);
    float n2_ = dot(n_4, n_4);
    if ((n2_ <= 1e-20)) {
        return 0.0;
    }
    vec3 gu = (((cross(e2_, n_4) * du.x) + (cross(n_4, e1_) * dv.x)) / vec3(n2_));
    vec3 gv = (((cross(e2_, n_4) * du.y) + (cross(n_4, e1_) * dv.y)) / vec3(n2_));
    float slant = max((abs(dot(n_4, way_4)) / sqrt(n2_)), 0.1);
    float _e45 = wide_at(vec2(max(cone_1.x, 0.0), max(cone_1.y, 0.0)), hit_1, limit_1);
    float rho = (((_e45 * 2.0) * max((length(gu) * size.x), (length(gv) * size.y))) / slant);
    bool _e57 = real(rho);
    if (!(_e57)) {
        return 32.0;
    }
    return log2(max(1.0, rho));
}

)"),
NEMI_COMPUTE_GLSL(R"(int wrapped(int i, int n_3, bool repeats) {
    if (!(repeats)) {
        return min(max(i, 0), (n_3 - 1));
    }
    int m = (i - n_3 * (i / n_3));
    return ((m < 0) ? (m + n_3) : m);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Raised flat_() {
    return S2_Raised(0.0, 1e30, false, false, S2_Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), ivec2(0, 0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), 0.0, 0.0, 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool real3_(vec3 v) {
    bool local_7 = false;
    bool local_8 = false;
    bool _e2 = real(v.x);
    if (_e2) {
        bool _e6 = real(v.y);
        local_7 = _e6;
    } else {
        local_7 = false;
    }
    bool _e8 = local_7;
    if (_e8) {
        bool _e12 = real(v.z);
        local_8 = _e12;
    } else {
        local_8 = false;
    }
    bool _e14 = local_8;
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Axes axes(vec3 e1_1, vec3 e2_1, vec2 du_1, vec2 dv_1, vec3 normal_2) {
    bool local_9 = false;
    S2_Axes none = S2_Axes(vec3(0.0), vec3(0.0), false);
    float area = ((du_1.x * dv_1.y) - (du_1.y * dv_1.x));
    bool _e18 = real(area);
    if ((!(_e18) || (abs(area) < (max((length(du_1) * length(dv_1)), 1e-30) * 0.0001)))) {
        return none;
    }
    vec3 across = (((e1_1 * dv_1.y) - (e2_1 * du_1.y)) / vec3(area));
    vec3 along = (((e2_1 * du_1.x) - (e1_1 * dv_1.x)) / vec3(area));
    bool _e44 = real3_(across);
    if (!(!(_e44))) {
        bool _e49 = real3_(along);
        local_9 = !(_e49);
    } else {
        local_9 = true;
    }
    bool _e52 = local_9;
    if ((((_e52 || (abs((dot(across, across) - 1.0)) > 0.02)) || (abs((dot(along, along) - 1.0)) > 0.02)) || (abs(dot(across, along)) > 0.02))) {
        return none;
    }
    vec3 u_10 = normalize(across);
    vec3 v_12 = normalize((along - (u_10 * dot(u_10, along))));
    if ((abs(dot(normalize(cross(u_10, v_12)), normal_2)) < 0.995)) {
        return none;
    }
    return S2_Axes(u_10, v_12, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool real2_(vec2 v_1) {
    bool local_10 = false;
    bool _e2 = real(v_1.x);
    if (_e2) {
        bool _e6 = real(v_1.y);
        local_10 = _e6;
    } else {
        local_10 = false;
    }
    bool _e8 = local_10;
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(float largest(vec2 v_2) {
    return max(abs(v_2.x), abs(v_2.y));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint mixed(uint a) {
    uint x_2 = 0u;
    x_2 = a;
    uint _e2 = x_2;
    uint _e3 = x_2;
    x_2 = ((_e2 ^ (_e3 >> 16u)) * 2146121005u);
    uint _e9 = x_2;
    uint _e10 = x_2;
    x_2 = ((_e9 ^ (_e10 >> 15u)) * 2221713035u);
    uint _e16 = x_2;
    uint _e17 = x_2;
    return (_e16 ^ (_e17 >> 16u));
}

)"),
NEMI_COMPUTE_GLSL(R"(float random(uint seed_4, ivec2 cell, uint channel) {
    uint _e5 = mixed(uint(cell.x));
    uint _e11 = mixed((uint(cell.y) ^ 2839729435u));
    uint _e13 = mixed(channel);
    uint _e15 = mixed((((seed_4 ^ _e5) ^ _e11) ^ _e13));
    return (float((_e15 >> 8u)) * 5.960465e-8);
}

)"),
NEMI_COMPUTE_GLSL(R"(float half_shadow(S3_Screen params, ivec2 at_2, float far_1, highp sampler2D half_) {
    float sum_2 = 0.0;
    float weight_1 = 0.0;
    int k_1 = 0;
    ivec2 size_1 = ivec2(uvec2(textureSize(half_, 0).xy));
    vec2 h_6 = ((vec2(float(at_2.x), float(at_2.y)) - vec2(float((params.control.y & 1u)), float(((params.control.y >> 1u) & 1u)))) * 0.5);
    vec2 low_3 = floor(h_6);
    vec2 f_1 = (h_6 - low_3);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e110 = k_1;
            k_1 = (_e110 + 1);
        }
        loop_init_1 = false;
        int _e36 = k_1;
        if ((_e36 < 16)) {
        } else {
            break;
        }
        {
            int _e38 = k_1;
            int _e43 = k_1;
            ivec2 o = ivec2(((_e38 - 4 * (_e38 / 4)) - 1), ((_e43 / 4) - 1));
            vec4 s_10 = texelFetch(half_, ivec2(min(max((int(low_3.x) + o.x), 0), (size_1.x - 1)), min(max((int(low_3.y) + o.y), 0), (size_1.y - 1))), 0);
            float w = ((max(0.0, (1.5 - abs((float(o.x) - f_1.x)))) * max(0.0, (1.5 - abs((float(o.y) - f_1.y))))) + 0.001);
            if (((s_10.x >= 0.0) && (abs((s_10.y - far_1)) < ((0.02 * far_1) + 0.02)))) {
                float _e103 = sum_2;
                sum_2 = (_e103 + (s_10.x * w));
                float _e107 = weight_1;
                weight_1 = (_e107 + w);
            }
        }
    }
    float _e112 = weight_1;
    if ((_e112 > 0.05)) {
        float _e115 = sum_2;
        float _e116 = weight_1;
        return (_e115 / _e116);
    }
    return -1.0;
}

)"),
NEMI_COMPUTE_GLSL(R"(Aim random_target(Light l_2, vec3 from_3, uint seed_5) {
    uint s_2 = 0u;
    vec3 u_1 = vec3(0.0);
    s_2 = seed_5;
    if ((l_2.what.z == 3u)) {
        uint _e11 = s_2;
        uint _e12 = next(_e11);
        s_2 = _e12;
        uint _e14 = s_2;
        float _e15 = unit(_e14);
        u_1.x = _e15;
    }
    float _e19 = luma_size(l_2.settings, l_2.what.z);
    if ((_e19 > 0.0)) {
        uint _e22 = s_2;
        uint _e23 = next(_e22);
        s_2 = _e23;
        uint _e25 = s_2;
        float _e26 = unit(_e25);
        u_1.y = _e26;
        uint _e27 = s_2;
        uint _e28 = next(_e27);
        s_2 = _e28;
        uint _e30 = s_2;
        float _e31 = unit(_e30);
        u_1.z = _e31;
    }
    vec3 _e32 = u_1;
    vec3 _e33 = target_of(l_2, from_3, _e32);
    uint _e34 = s_2;
    return Aim(_e33, _e34);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint word_buf0_(uint head, uint i_1) {
    uint _e14 = b_nodes[((head + 1u) + (i_1 / 4u))].info[int((i_1 - 4u * (i_1 / 4u)))];
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint byte_of_buf1_(uint head_1, uint base_1, uint i_2) {
    uint _e6 = word_buf0_(head_1, (base_1 + (i_2 / 4u)));
    return ((_e6 >> uint((8u * (i_2 - 4u * (i_2 / 4u))))) & 255u);
}

)"),
NEMI_COMPUTE_GLSL(R"(float height_buf2_(uint head_2, S2_Heights d, int x_3, int y) {
    int _e7 = wrapped(y, int(d.high), true);
    int _e14 = wrapped(x_3, int(d.wide), true);
    uint i_11 = (((uint(_e7) * d.wide) + uint(_e14)) * (d.encoding + 1u));
    uint _e22 = byte_of_buf1_(head_2, d.data, i_11);
    if ((d.encoding == 0u)) {
        return clamp(((((float(_e22) * 0.003921569) * 2.0) - 1.0) * d.bound), -(d.bound), d.bound);
    }
    uint _e44 = byte_of_buf1_(head_2, d.data, (i_11 + 1u));
    int code = (int(((_e22 << 8u) | _e44)) - 32768);
    return clamp((float(min(max(code, -32767), 32767)) * (d.bound / 32767.0)), -(d.bound), d.bound);
}

)"),
NEMI_COMPUTE_GLSL(R"(float smooth_height_buf3_(uint head_3, S2_Heights d_1, vec2 uv_3) {
    vec2 place_3 = ((fract(uv_3) * vec2(float(d_1.wide), float(d_1.high))) - vec2(0.5));
    vec2 low_4 = floor(place_3);
    vec2 f_2 = (place_3 - low_4);
    int x_7 = int(low_4.x);
    int y_4 = int(low_4.y);
    float _e19 = height_buf2_(head_3, d_1, x_7, y_4);
    float _e22 = height_buf2_(head_3, d_1, (x_7 + 1), y_4);
    float upper = mix(_e19, _e22, f_2.x);
    float _e27 = height_buf2_(head_3, d_1, x_7, (y_4 + 1));
    float _e32 = height_buf2_(head_3, d_1, (x_7 + 1), (y_4 + 1));
    return mix(upper, mix(_e27, _e32, f_2.x), f_2.y);
}

)"),
NEMI_COMPUTE_GLSL(R"(float with_grains_buf4_(uint head_4, S2_Raised s_3) {
    bool local_11 = false;
    ivec2 low_1 = ivec2(-1, -1);
    ivec2 wide = ivec2(3, 3);
    bool local_12 = false;
    float best_1 = 0.0;
    int i_3 = 0;
    bool local_13 = false;
    float z = 0.0;
    float h_2 = 0.0;
    bool local_14 = false;
    S2_Heights d_5 = s_3.d;
    float ground = s_3.raised;
    bool _e5 = real2_(s_3.lattice);
    if (!(!(_e5))) {
        float _e11 = largest(s_3.lattice);
        local_11 = (_e11 >= 1048576.0);
    } else {
        local_11 = true;
    }
    bool _e15 = local_11;
    if (_e15) {
        return ground;
    }
    float _e20 = largest(s_3.lattice);
    float print = max(max((s_3.print / d_5.cell), (_e20 * 2.3841858e-7)), 1e-8);
    float tall = ((d_5.grain / d_5.cell) * smoothstep(2.0, 8.0, ((d_5.large / d_5.cell) / print)));
    if (!((tall > 1e-6))) {
        return ground;
    }
    vec2 corner_2 = floor(s_3.lattice);
    vec2 part = (s_3.lattice - corner_2);
    float total_2 = (d_5.bound / d_5.cell);
    float farthest = (s_3.farthest / d_5.cell);
    if (s_3.on_heights) {
        vec2 sweep = (s_3.way.xy * min(farthest, (min(total_2, ((total_2 * s_3.fade) + tall)) / s_3.way.z)));
        bool _e70 = real2_(sweep);
        if (!(!(_e70))) {
            float _e75 = largest(sweep);
            local_12 = (_e75 > 64.0);
        } else {
            local_12 = true;
        }
        bool _e79 = local_12;
        if (_e79) {
            return ground;
        }
        low_1 = ivec2(int(floor((min(part.x, (part.x + sweep.x)) - 0.5))), int(floor((min(part.y, (part.y + sweep.y)) - 0.5))));
        int _e109 = low_1.x;
        int _e123 = low_1.y;
        wide = ivec2(((int(floor((max(part.x, (part.x + sweep.x)) + 0.5))) - _e109) + 1), ((int(floor((max(part.y, (part.y + sweep.y)) + 0.5))) - _e123) + 1));
        int _e129 = wide.x;
        int _e133 = wide.y;
        int _e138 = wide.x;
        int _e140 = wide.y;
        if ((((_e129 <= 0) || (_e133 <= 0)) || ((_e138 * _e140) > 64))) {
            return ground;
        }
    }
    best_1 = (ground / d_5.cell);
    int _e149 = wide.x;
    int _e151 = wide.y;
    int i_end3_ = (_e149 * _e151);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e363 = i_3;
            i_3 = (_e363 + 1);
        }
        loop_init_2 = false;
        int _e155 = i_3;
        if ((_e155 < i_end3_)) {
        } else {
            break;
        }
        {
            int _e158 = low_1.x;
            int _e159 = i_3;
            int _e161 = wide.x;
            int x_8 = (_e158 + (_e159 - _e161 * (_e159 / _e161)));
            int _e165 = low_1.y;
            int _e166 = i_3;
            int _e168 = wide.x;
            int y_5 = (_e165 + (_e166 / _e168));
            ivec2 key = ivec2(((s_3.key.x + int(corner_2.x)) + x_8), ((s_3.key.y + int(corner_2.y)) + y_5));
            if ((d_5.density < 1.0)) {
                float _e191 = random(d_5.seed, key, 0u);
                local_13 = (_e191 >= d_5.density);
            } else {
                local_13 = false;
            }
            bool _e195 = local_13;
            if (_e195) {
                continue;
            }
            float _e203 = random(d_5.seed, key, 1u);
            float _e206 = random(d_5.seed, key, 2u);
            vec2 centre = ((vec2(float(x_8), float(y_5)) + (vec2(0.35) + (vec2(_e203, _e206) * 0.3))) - part);
            z = 0.0;
            h_2 = tall;
            if (s_3.on_heights) {
                if ((s_3.fade > 0.0)) {
                    vec2 at_5 = (s_3.uv + (((s_3.across * centre.x) + (s_3.along * centre.y)) * d_5.cell));
                    bool _e231 = real2_(at_5);
                    if (!(!(_e231))) {
                        float _e242 = largest((at_5 * vec2(float(d_5.wide), float(d_5.high))));
                        local_14 = (_e242 >= 1048576.0);
                    } else {
                        local_14 = true;
                    }
                    bool _e246 = local_14;
                    if (_e246) {
                        return ground;
                    }
                    float _e247 = smooth_height_buf3_(head_4, d_5, at_5);
                    bool _e248 = real(_e247);
                    if ((!(_e248) || (abs(_e247) > (d_5.bound * 1.000001)))) {
                        return ground;
                    }
                    z = clamp(((_e247 / d_5.cell) * s_3.fade), -(total_2), total_2);
                }
                float _e262 = z;
                h_2 = min(tall, (total_2 - _e262));
            }
            float _e265 = h_2;
            float _e268 = z;
            float _e269 = h_2;
            if (((_e265 <= 1e-6) || ((_e268 + _e269) <= 0.0))) {
                continue;
            }
            float _e280 = random(d_5.seed, key, 3u);
            float ru = ((0.5 * (d_5.small + ((d_5.large - d_5.small) * _e280))) / d_5.cell);
            float _e293 = random(d_5.seed, key, 4u);
            float rv = (ru * (d_5.aspect + ((1.0 - d_5.aspect) * _e293)));
            if (((ru <= 1e-6) || (rv <= 1e-6))) {
                continue;
            }
            float _e302 = z;
            float start = (_e302 / s_3.way.z);
            if ((start >= farthest)) {
                continue;
            }
            vec3 q_1 = vec3((((s_3.way.xy * start) - centre) / vec2(ru, rv)), 0.0);
            float _e316 = h_2;
            vec3 e = (s_3.way / vec3(ru, rv, _e316));
            float a_3 = dot(e, e);
            float b_1 = dot(q_1, e);
            float inner = ((b_1 * b_1) - (a_3 * (dot(q_1, q_1) - 1.0)));
            bool _e327 = real(inner);
            if ((!(_e327) || !(((inner >= 0.0) && (a_3 > 0.0))))) {
                continue;
            }
            float more = ((sqrt(inner) - b_1) / a_3);
            float t = (start + more);
            bool _e340 = real(t);
            float _e342 = best_1;
            if ((((!(_e340) || (t <= _e342)) || (t >= farthest)) || ((q_1.z + (e.z * more)) < 0.0))) {
                continue;
            }
            if ((s_3.on_heights && ((t * s_3.way.z) > (total_2 * 1.000001)))) {
                continue;
            }
            best_1 = t;
        }
    }
    float _e365 = best_1;
    return (_e365 * d_5.cell);
}

)"),
NEMI_COMPUTE_GLSL(R"(float number_buf5_(uint head_5, uint i_4) {
    uint _e2 = word_buf0_(head_5, i_4);
    return uintBitsToFloat(_e2);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 pair_buf6_(uint head_6, uint i_5) {
    float _e2 = number_buf5_(head_6, i_5);
    float _e5 = number_buf5_(head_6, (i_5 + 1u));
    return vec2(_e2, _e5);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Meeting meeting_buf7_(uint head_7, uint at_3, float u_2, float v_3, vec2 scale, vec3 e1_2, vec3 e2_2, vec3 way_5) {
    S2_Meeting none_1 = S2_Meeting(vec3(0.0), vec2(0.0), false);
    vec2 _e16 = pair_buf6_(head_7, (at_3 + 1u));
    vec2 _e19 = pair_buf6_(head_7, (at_3 + 3u));
    vec2 _e22 = pair_buf6_(head_7, (at_3 + 5u));
    vec3 face = cross(e1_2, e2_2);
    float n2_1 = dot(face, face);
    bool _e25 = real(n2_1);
    if ((!(_e25) || !((n2_1 > 1e-20)))) {
        return none_1;
    }
    vec3 normal_3 = (face / vec3(sqrt(n2_1)));
    S2_Axes _e38 = axes(e1_2, e2_2, ((_e19 - _e16) * scale), ((_e22 - _e16) * scale), normal_3);
    if (!(_e38.ok)) {
        return none_1;
    }
    vec3 back = vec3(dot(-(way_5), _e38.u), dot(-(way_5), _e38.v), dot(-(way_5), normal_3));
    bool _e50 = real3_(back);
    if (((!(_e50) || (back.z < 0.6)) || (abs((dot(back, back) - 1.0)) > 0.001))) {
        return none_1;
    }
    return S2_Meeting(back, (((_e16 * ((1.0 - u_2) - v_3)) + (_e19 * u_2)) + (_e22 * v_3)), true);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Raised over_plane_buf8_(uint head_8, uint triangle, float u_3, float v_4, float base_2, float limit_2, vec2 cone_2, vec3 e1_3, vec3 e2_3, vec3 way_6) {
    S2_Raised s_4 = S2_Raised(0.0, 0.0, false, false, S2_Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), ivec2(0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    S2_Raised _e10 = flat_();
    s_4 = _e10;
    uint at_6 = (triangle * 12u);
    uint _e18 = b_nodes[head_8].info.y;
    if ((triangle >= _e18)) {
        S2_Raised _e20 = s_4;
        return _e20;
    }
    S2_Meeting _e23 = meeting_buf7_(head_8, at_6, u_3, v_4, vec2(1.0), e1_3, e2_3, way_6);
    if (!(_e23.ok)) {
        S2_Raised _e26 = s_4;
        return _e26;
    }
    uint _e29 = word_buf0_(head_8, (at_6 + 7u));
    uint _e32 = word_buf0_(head_8, _e29);
    s_4.d.seed = _e32;
    float _e37 = number_buf5_(head_8, (_e29 + 1u));
    s_4.d.cell = _e37;
    float _e42 = number_buf5_(head_8, (_e29 + 2u));
    s_4.d.small = _e42;
    float _e47 = number_buf5_(head_8, (_e29 + 3u));
    s_4.d.large = _e47;
    float _e52 = number_buf5_(head_8, (_e29 + 4u));
    s_4.d.grain = _e52;
    float _e57 = number_buf5_(head_8, (_e29 + 5u));
    s_4.d.aspect = _e57;
    float _e62 = number_buf5_(head_8, (_e29 + 6u));
    s_4.d.density = _e62;
    float _e67 = s_4.d.cell;
    s_4.lattice = (_e23.uv / vec2(_e67));
    s_4.way = _e23.way;
    float _e73 = wide_at(cone_2, base_2, limit_2);
    s_4.print = ((2.0 * _e73) / _e23.way.z);
    s_4.farthest = (base_2 - 0.001);
    s_4.grains = true;
    S2_Raised _e84 = s_4;
    return _e84;
}

)"),
NEMI_COMPUTE_GLSL(R"(float lifted_buf9_(uint head_9, uint triangle_1, float u_4, float v_5, float base_3, float limit_3, float padding, vec2 cone_3, vec3 corner, vec3 e1_4, vec3 e2_4, vec3 way_7) {
    S2_Raised s_5 = S2_Raised(0.0, 0.0, false, false, S2_Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), ivec2(0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    float raised = 0.0;
    uint _e14 = word_buf0_(head_9, (triangle_1 * 12u));
    uint kind_4 = ~(_e14);
    S2_Raised _e16 = flat_();
    s_5 = _e16;
    if (((kind_4 == 1u) && (padding > 0.0))) {
        S2_Raised _e25 = over_plane_buf8_(head_9, triangle_1, u_4, v_5, base_3, limit_3, cone_3, e1_4, e2_4, way_7);
        s_5 = _e25;
    }
    float _e27 = s_5.raised;
    raised = _e27;
    bool _e30 = s_5.grains;
    if (_e30) {
        S2_Raised _e31 = s_5;
        float _e32 = with_grains_buf4_(head_9, _e31);
        raised = _e32;
    }
    float _e33 = raised;
    bool _e34 = real(_e33);
    float _e36 = raised;
    float _e40 = raised;
    float _e42 = s_5.most;
    if (((!(_e34) || (_e36 <= 0.0)) || (_e40 > _e42))) {
        return base_3;
    }
    float _e45 = raised;
    float right = (base_3 - _e45);
    return (((right > 0.001) && (right <= base_3)) ? right : base_3);
}

)"),
NEMI_COMPUTE_GLSL(R"(float texel_buf10_(uint head_10, uint level, int x_4, int y_1, uint flags) {
    uint _e5 = word_buf0_(head_10, level);
    int _e11 = wrapped(x_4, int(_e5), ((flags & 4u) != 0u));
    uint _e14 = word_buf0_(head_10, (level + 1u));
    int _e20 = wrapped(y_1, int(_e14), ((flags & 8u) != 0u));
    uint _e23 = word_buf0_(head_10, (level + 2u));
    uint _e28 = byte_of_buf1_(head_10, _e23, ((uint(_e20) * _e5) + uint(_e11)));
    return (float(_e28) * 0.003921569);
}

)"),
NEMI_COMPUTE_GLSL(R"(float picture_buf11_(uint head_11, uint level_1, vec2 uv_4, uint flags_1) {
    vec2 at_7 = vec2((((flags_1 & 4u) != 0u) ? (uv_4.x - floor(uv_4.x)) : clamp(uv_4.x, 0.0, 1.0)), (((flags_1 & 8u) != 0u) ? (uv_4.y - floor(uv_4.y)) : clamp(uv_4.y, 0.0, 1.0)));
    uint _e31 = word_buf0_(head_11, level_1);
    uint _e35 = word_buf0_(head_11, (level_1 + 1u));
    vec2 place_4 = (at_7 * vec2(float(_e31), float(_e35)));
    if (((flags_1 & 3u) == 0u)) {
        float _e49 = texel_buf10_(head_11, level_1, int(floor(place_4.x)), int(floor(place_4.y)), flags_1);
        return _e49;
    }
    vec2 low_5 = floor((place_4 - vec2(0.5)));
    vec2 f_3 = ((place_4 - vec2(0.5)) - low_5);
    int x_9 = int(low_5.x);
    int y_6 = int(low_5.y);
    float _e62 = texel_buf10_(head_11, level_1, x_9, y_6, flags_1);
    float _e65 = texel_buf10_(head_11, level_1, (x_9 + 1), y_6, flags_1);
    float upper_1 = mix(_e62, _e65, f_3.x);
    float _e70 = texel_buf10_(head_11, level_1, x_9, (y_6 + 1), flags_1);
    float _e75 = texel_buf10_(head_11, level_1, (x_9 + 1), (y_6 + 1), flags_1);
    return mix(upper_1, mix(_e70, _e75, f_3.x), f_3.y);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool there_buf12_(uint head_12, uint triangle_2, float u_5, float v_6, float hit_2, float limit_4, vec2 cone_4, vec3 e1_5, vec3 e2_5, vec3 way_8) {
    float level_2 = 0.0;
    float alpha = 0.0;
    uvec4 info = b_nodes[head_12].info;
    if ((triangle_2 >= info.y)) {
        return false;
    }
    uint at_8 = (triangle_2 * 12u);
    uint _e19 = word_buf0_(head_12, at_8);
    if (((((~(_e19) == 0u) || (~(_e19) == 1u)) || (false && (~(_e19) == 3u))) || (false && (~(_e19) == 2u)))) {
        return true;
    }
    if ((_e19 >= info.z)) {
        return false;
    }
    uint about = ((info.y * 12u) + (_e19 * 4u));
    uint _e49 = word_buf0_(head_12, about);
    uint _e52 = word_buf0_(head_12, (about + 1u));
    uint _e55 = word_buf0_(head_12, (about + 2u));
    vec2 _e58 = pair_buf6_(head_12, (at_8 + 1u));
    vec2 _e61 = pair_buf6_(head_12, (at_8 + 3u));
    vec2 _e64 = pair_buf6_(head_12, (at_8 + 5u));
    vec2 uv_7 = (((_e58 * ((1.0 - u_5) - v_6)) + (_e61 * u_5)) + (_e64 * v_6));
    float _e75 = number_buf5_(head_12, (at_8 + 7u));
    float _e82 = number_buf5_(head_12, (at_8 + 8u));
    float _e87 = number_buf5_(head_12, (at_8 + 9u));
    float own = clamp((((_e75 * ((1.0 - u_5) - v_6)) + (_e82 * u_5)) + (_e87 * v_6)), 0.0, 1.0);
    if ((((_e55 & 3u) == 2u) && (_e52 > 1u))) {
        uint _e102 = word_buf0_(head_12, _e49);
        uint _e106 = word_buf0_(head_12, (_e49 + 1u));
        vec2 size_2 = vec2(float(_e102), float(_e106));
        float _e111 = level_of(e1_5, e2_5, way_8, (_e61 - _e58), (_e64 - _e58), size_2, hit_2, limit_4, cone_4);
        level_2 = clamp(_e111, 0.0, float((_e52 - 1u)));
    }
    float _e117 = level_2;
    uint low_6 = uint(floor(_e117));
    uint high_1 = min((low_6 + 1u), (_e52 - 1u));
    float _e128 = picture_buf11_(head_12, (_e49 + (low_6 * 4u)), uv_7, _e55);
    alpha = _e128;
    if ((high_1 != low_6)) {
        float _e131 = alpha;
        float _e135 = picture_buf11_(head_12, (_e49 + (high_1 * 4u)), uv_7, _e55);
        float _e136 = level_2;
        alpha = mix(_e131, _e135, (_e136 - float(low_6)));
    }
    float _e140 = alpha;
    float _e144 = number_buf5_(head_12, (at_8 + 10u));
    float _e148 = number_buf5_(head_12, (at_8 + 11u));
    return (((_e140 * own) * _e144) >= _e148);
}

)"),
NEMI_COMPUTE_GLSL(R"(float trace_buf13_(uint count_1, vec3 from_4, vec3 way_9, float limit_5, vec2 cone_5, bool any_) {
    float best_2 = 0.0;
    float padding_1 = 0.0;
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    int depth_2 = 1;
    uint j_3 = 0u;
    float hit_3 = 0.0;
    best_2 = limit_5;
    if ((count_1 == 0u)) {
        float _e9 = best_2;
        return _e9;
    }
    uint _e10 = head_of(count_1);
    {
        float _e17 = b_nodes[_e10].low.x;
        padding_1 = _e17;
    }
    while(true) {
        int _e86 = depth_2;
        if ((_e86 > 0)) {
        } else {
            break;
        }
        {
            int _e89 = depth_2;
            depth_2 = (_e89 - 1);
            int _e92 = depth_2;
            uint i_12 = stack[_e92];
            if ((i_12 >= count_1)) {
                continue;
            }
            vec4 _e99 = b_nodes[i_12].low;
            vec4 _e104 = b_nodes[i_12].high;
            float _e106 = best_2;
            float _e107 = padding_1;
            bool _e109 = crosses(from_4, way_9, _e99.xyz, _e104.xyz, (_e106 + _e107));
            if (!(_e109)) {
                continue;
            }
            uvec4 info_1 = b_nodes[i_12].info;
            if ((info_1.w == 0u)) {
                bool two = (~(info_1.y) != 0u);
                int _e122 = depth_2;
                if (((_e122 + (two ? 2 : 1)) <= 64)) {
                    if (two) {
                        int _e129 = depth_2;
                        stack[_e129] = info_1.y;
                        int _e132 = depth_2;
                        depth_2 = (_e132 + 1);
                    }
                    int _e135 = depth_2;
                    stack[_e135] = info_1.x;
                    int _e138 = depth_2;
                    depth_2 = (_e138 + 1);
                }
                continue;
            }
            uint j_end5_ = (info_1.z + info_1.w);
            j_3 = info_1.z;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    uint _e224 = j_3;
                    j_3 = (_e224 + 1u);
                }
                loop_init_3 = false;
                uint _e147 = j_3;
                if ((_e147 < j_end5_)) {
                } else {
                    break;
                }
                {
                    uint _e150 = j_3;
                    vec4 _e153 = b_triangles[_e150].a;
                    vec3 corner_3 = _e153.xyz;
                    uint _e156 = j_3;
                    vec4 _e159 = b_triangles[_e156].b;
                    vec3 e1_10 = (_e159.xyz - corner_3);
                    uint _e163 = j_3;
                    vec4 _e166 = b_triangles[_e163].c;
                    vec3 e2_10 = (_e166.xyz - corner_3);
                    vec3 p = cross(way_9, e2_10);
                    float det = dot(e1_10, p);
                    if ((abs(det) < 1e-10)) {
                        continue;
                    }
                    float inverse_1 = (1.0 / det);
                    vec3 s_11 = (from_4 - corner_3);
                    float u_11 = (dot(s_11, p) * inverse_1);
                    if (((u_11 < -5e-7) || (u_11 > 1.0000005))) {
                        continue;
                    }
                    vec3 q_2 = cross(s_11, e1_10);
                    float v_13 = (dot(way_9, q_2) * inverse_1);
                    if (((v_13 < -5e-7) || ((u_11 + v_13) > 1.0000005))) {
                        continue;
                    }
                    hit_3 = (dot(e2_10, q_2) * inverse_1);
                    float _e196 = hit_3;
                    float _e199 = hit_3;
                    float _e200 = best_2;
                    float _e201 = padding_1;
                    if (!(((_e196 > 0.001) && (_e199 < (_e200 + _e201))))) {
                        continue;
                    }
                    {
                        uint _e206 = j_3;
                        float _e207 = hit_3;
                        bool _e208 = there_buf12_(_e10, _e206, u_11, v_13, _e207, limit_5, cone_5, e1_10, e2_10, way_9);
                        if (!(_e208)) {
                            continue;
                        }
                        uint _e210 = j_3;
                        float _e211 = hit_3;
                        float _e212 = padding_1;
                        float _e213 = lifted_buf9_(_e10, _e210, u_11, v_13, _e211, limit_5, _e212, cone_5, corner_3, e1_10, e2_10, way_9);
                        hit_3 = _e213;
                    }
                    float _e214 = hit_3;
                    float _e217 = hit_3;
                    float _e218 = best_2;
                    if (((_e214 > 0.001) && (_e217 < _e218))) {
                        float _e221 = hit_3;
                        best_2 = _e221;
                        if (any_) {
                            float _e222 = best_2;
                            return _e222;
                        }
                    }
                }
            }
        }
    }
    float _e226 = best_2;
    return _e226;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool seen_buf14_(S3_Screen params_1, Light l_3, Surface s_6, vec3 target) {
    vec3 from_6 = (s_6.at + (s_6.normal * 0.02));
    vec3 way_15 = (target - from_6);
    float far_2 = length(way_15);
    if ((far_2 <= 0.05)) {
        return true;
    }
    float limit_10 = (far_2 - 0.03);
    float _e25 = luma_size(l_3.settings, l_3.what.z);
    float _e28 = trace_buf13_(params_1.control.x, from_6, (way_15 / vec3(far_2)), limit_10, vec2(s_6.print, _e25), true);
    return (_e28 >= limit_10);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool usable_buf15_(uint count_2, uvec2 sizes) {
    {
        uint _e3 = head_of(count_2);
        if (((count_2 == 0u) || (_e3 >= sizes.x))) {
            return false;
        }
        uvec4 info_2 = b_nodes[_e3].info;
        return (info_2.x == 1095520328u);
    }
}

)"),
NEMI_COMPUTE_GLSL((R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    ivec2 pixel = ivec2(0);
    Surface s = Surface(vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool every = false;
    uint first = 0u;
    uint many = 0u;
    uint seed = 0u;
    vec3 offset = vec3(0.0);
    uint h = 0u;
    vec3 sum = vec3(0.0);
    vec3 shadowed = vec3(0.0);
    float lit = 0.0;
    float total = 0.0;
    int turn = 0;
    uint j = 0u;
    uint n = 0u;
    Aim aim = Aim(vec3(0.0), 0u);
    float share = 0.0;
    float share_1 = -1.0;
    bool local_4 = false;
    vec4 h_1 = vec4(0.0);
    float total_1 = 0.0;
    uint j_1 = 0u;
    uint n_1 = 0u;
    bool local_5 = false;
    uint seed_1 = 0u;
    vec3 sum_1 = vec3(0.0);
    uint k = 0u;
    float so_far = 0.0;
    float weight = 0.0;
    uint picked = 0u;
    vec3 c = vec3(0.0);
    uint j_2 = 0u;
    uint n_2 = 0u;
    float visible = 0.0;
    S3_Screen params_2 = b_params;
    uint i_13 = id.x;
    if ((i_13 >= params_2.limits.z)) {
        return;
    }
    uint _e8 = params_2.control.z;
    ivec2 out_ = ivec2(int((i_13 - _e8 * (i_13 / _e8))), int((i_13 / params_2.control.z)));
    vec4 nothing = vec4(0.0);
    bool _e22 = usable_buf15_(params_2.control.x, params_2.sizes.xy);
    if (!(_e22)) {
        imageStore(t_result, out_, nothing);
        return;
    }
    uint mode = ((params_2.limits.w == 0u) ? params_2.limits.y : 0u);
    pixel = out_;
    if ((mode == 1u)) {
        pixel = ivec2(min(((out_.x * 2) + int((params_2.control.y & 1u))), (int(params_2.size.x) - 1)), min(((out_.y * 2) + int(((params_2.control.y >> 1u) & 1u))), (int(params_2.size.y) - 1)));
    }
    int _e70 = pixel.x;
    int _e73 = pixel.y;
    vec2 uv_8 = ((vec2(float(_e70), float(_e73)) + vec2(0.5)) / params_2.size.xy);
    bool flipped_2 = (params_2.eye.w > 0.5);
    bool from_zero_1 = (params_2.control.w != 0u);
    float _e92 = depth_at(t_depth, uv_8, flipped_2);
    if (((_e92 >= 0.99999) || (_e92 <= 0.0))) {
        imageStore(t_result, out_, nothing);
        return;
    }
    vec4 dark = vec4(0.0, 0.0, 0.0, _e92);
    if ((params_2.limits.x == 0u)) {
        imageStore(t_result, out_, dark);
        return;
    }
    vec3 _e109 = world_at(params_2.inverse_, uv_8, _e92, from_zero_1);
    s = Surface(_e109, vec3(0.0, 1.0, 0.0), vec3(0.0), vec3(0.0), 0.0, 1.0, 0.0);
    {
        vec3 _e131 = world_at(params_2.inverse_, (uv_8 + vec2((1.0 / params_2.size.x), 0.0)), _e92, from_zero_1);
        vec3 _e133 = s.at;
        float beside = length((_e131 - _e133));
        vec3 _e144 = world_at(params_2.inverse_, (uv_8 + vec2(0.0, (1.0 / params_2.size.y))), _e92, from_zero_1);
        vec3 _e146 = s.at;
        float above = length((_e144 - _e146));
        s.print = (0.5 * max(beside, above));
        float _e154 = s.print;
        bool _e155 = real(_e154);
        if (!(_e155)) {
            imageStore(t_result, out_, nothing);
            return;
        }
    }
    {
        float _e160 = depth_at(t_own_depth, uv_8, flipped_2);
        vec2 _e161 = texture_uv(uv_8, flipped_2);
        vec4 material = textureLod(t_colours, vec2(_e161), 0.0);
        vec4 v_6_ = textureLod(t_normals, vec2(_e161), 0.0);
        float n2_2 = dot(v_6_.xyz, v_6_.xyz);
        vec3 _e176 = s.at;
        vec3 eye_1 = (params_2.eye.xyz - _e176);
        float v2_ = dot(eye_1, eye_1);
        if (!((((_e160 >= 0.99999) || (abs((_e160 - _e92)) > 0.008)) || (n2_2 < 0.25)))) {
            if (((floatBitsToUint(v_6_.x) & 2147483647u) <= 2139095039u)) {
                local_1 = ((floatBitsToUint(v_6_.y) & 2147483647u) <= 2139095039u);
            } else {
                local_1 = false;
            }
            bool _e207 = local_1;
            if (_e207) {
                local_2 = ((floatBitsToUint(v_6_.z) & 2147483647u) <= 2139095039u);
            } else {
                local_2 = false;
            }
            bool _e217 = local_2;
            if (_e217) {
                local_3 = ((floatBitsToUint(v_6_.w) & 2147483647u) <= 2139095039u);
            } else {
                local_3 = false;
            }
            bool _e227 = local_3;
            local = !(_e227);
        } else {
            local = true;
        }
        bool _e230 = local;
        if ((_e230 || (v2_ < 1e-8))) {
            imageStore(t_result, out_, dark);
            return;
        }
        s.normal = (v_6_.xyz / vec3(sqrt(n2_2)));
        s.eye = (eye_1 / vec3(sqrt(v2_)));
        s.base = clamp(material.xyz, vec3(0.0), vec3(1.0));
        s.metallic = clamp(material.w, 0.0, 1.0);
        s.rough = clamp(v_6_.w, 0.045, 1.0);
    }
    uint cells = ((params_2.dims.x * params_2.dims.y) * params_2.dims.z);
    vec3 _e270 = s.at;
    vec3 grid = floor(((_e270 - params_2.origin.xyz) / params_2.cell.xyz));
    ivec3 cell_1 = ivec3(int(grid.x), int(grid.y), int(grid.z));
    every = ((((((cell_1.x < 0) || (cell_1.y < 0)) || (cell_1.z < 0)) || (cell_1.x >= int(params_2.dims.x))) || (cell_1.y >= int(params_2.dims.y))) || (cell_1.z >= int(params_2.dims.z)));
    bool _e319 = every;
    if ((_e319 && (params_2.cell.w > 0.5))) {
        every = false;
    } else {
        bool _e326 = every;
        if (!(_e326)) {
            uint e_1 = ((uint(cell_1.x) + (params_2.dims.x * (uint(cell_1.y) + (params_2.dims.y * uint(cell_1.z))))) * 4u);
            uint _e348 = b_words[e_1];
            first = ((cells * 4u) + _e348);
            uint _e354 = b_words[(e_1 + 1u)];
            many = _e354;
            uint _e359 = b_words[(e_1 + 3u)];
            every = ((_e359 & 1u) != 0u);
        }
    }
    bool _e364 = every;
    if (_e364) {
        many = params_2.limits.x;
    }
    bool casts = (params_2.control.x != 0u);
    if ((params_2.limits.w == 0u)) {
        seed = (((i_13 + 1u) * 2654435761u) ^ ((params_2.control.y + 1u) * 2246822519u));
        uint _e387 = seed;
        if ((_e387 == 0u)) {
            seed = 1u;
        }
        vec3 _e394 = s.at;
        float far_3 = length((params_2.eye.xyz - _e394));
        if ((mode == 1u)) {
            h = (((uint(out_.x) * 73856093u) ^ (uint(out_.y) * 19349663u)) ^ 2654435769u);
            uint _e414 = h;
            if ((_e414 == 0u)) {
                h = 1u;
            }
            uint _e418 = h;
            uint _e419 = next(_e418);
            uint _e420 = next(_e419);
            float _e421 = unit(_e419);
            float _e422 = unit(_e420);
            uint _e423 = next(_e420);
            float _e424 = unit(_e423);
            offset = vec3(_e421, _e422, _e424);
        }
        bool loop_init_4 = true;
        while(true) {
            if (!loop_init_4) {
                int _e585 = turn;
                turn = (_e585 + 1);
            }
            loop_init_4 = false;
            int _e439 = turn;
            if ((_e439 < 2)) {
            } else {
                break;
            }
            {
                uint j_end8_ = many;
                j = 0u;
                bool loop_init_5 = true;
                while(true) {
                    if (!loop_init_5) {
                        uint _e552 = j;
                        j = (_e552 + 1u);
                    }
                    loop_init_5 = false;
                    uint _e444 = j;
                    if ((_e444 < j_end8_)) {
                    } else {
                        break;
                    }
                    {
                        uint _e446 = j;
                        n = _e446;
                        bool _e448 = every;
                        if (!(_e448)) {
                            uint _e451 = first;
                            uint _e452 = j;
                            uint _e455 = b_words[(_e451 + _e452)];
                            n = _e455;
                        }
                        uint _e456 = n;
                        if ((_e456 >= params_2.limits.x)) {
                            continue;
                        }
                        uint _e461 = n;
                        Light l_6 = b_lights[_e461];
                        bool shadow = (l_6.settings.z > 0.5);
                        int _e471 = turn;
                        if ((!(shadow) && ((mode == 1u) || (_e471 == 1)))) {
                            continue;
                        }
                        Surface _e476 = s;
                        vec3 _e477 = light_of(l_6, _e476);
                        if (!((max(_e477.x, max(_e477.y, _e477.z)) > 0.0))) {
                            continue;
                        }
                        float _e486 = bright(_e477);
                        if ((mode == 1u)) {
                            float _e489 = total;
                            total = (_e489 + _e486);
                        }
                        if ((shadow && casts)) {
                            int _e495 = turn;
                            if (((mode == 2u) && (_e495 == 0))) {
                                vec3 _e499 = shadowed;
                                shadowed = (_e499 + _e477);
                                continue;
                            }
                            vec3 _e502 = s.at;
                            vec3 _e504 = s.normal;
                            vec3 from_7 = (_e502 + (_e504 * 0.02));
                            vec3 _e512 = luma_point(l_6.place, l_6.way, l_6.what.z, from_7);
                            uint _e513 = seed;
                            aim = Aim(_e512, _e513);
                            if ((mode == 1u)) {
                                vec3 _e519 = offset;
                                uint _e530 = n;
                                vec3 _e540 = target_of(l_6, from_7, fract((_e519 + fract((vec3(0.5) + (vec3(0.8191725, 0.67104363, 0.5497005) * float(((params_2.control.y & 1023u) + (_e530 * 7u)))))))));
                                aim.point = _e540;
                            } else {
                            }
                            Surface _e542 = s;
                            vec3 _e544 = aim.point;
                            bool _e545 = seen_buf14_(params_2, l_6, _e542, _e544);
                            if (!(_e545)) {
                                continue;
                            }
                        }
                        float _e547 = lit;
                        lit = (_e547 + _e486);
                        vec3 _e549 = sum;
                        sum = (_e549 + _e477);
                    }
                }
                int _e554 = turn;
                float _e561 = shadowed.x;
                float _e563 = shadowed.y;
                float _e565 = shadowed.z;
                if ((((_e554 == 1) || (mode != 2u)) || !((max(_e561, max(_e563, _e565)) > 0.0)))) {
                    break;
                }
                ivec2 _e572 = pixel;
                float _e574 = half_shadow(params_2, _e572, far_3, t_half);
                share = _e574;
                float _e576 = share;
                if ((_e576 >= 0.0)) {
                    vec3 _e579 = sum;
                    vec3 _e580 = shadowed;
                    float _e581 = share;
                    sum = (_e579 + (_e580 * _e581));
                    break;
                }
            }
        }
        if ((mode == 1u)) {
            float _e591 = total;
            if ((_e591 > 0.0)) {
                float _e594 = lit;
                float _e595 = total;
                share_1 = (_e594 / _e595);
            }
            vec3 _e599 = s.at;
            vec4 c_3 = (params_2.before * vec4(_e599, 1.0));
            float _e603 = share_1;
            if ((((_e603 >= 0.0) && (params_2.before_eye.w > 0.5)) && (c_3.w > 1e-5))) {
                vec2 uv_9_ = (((c_3.xy / vec2(c_3.w)) * 0.5) + vec2(0.5));
                if (((uv_9_.x > 0.0) && (uv_9_.y > 0.0))) {
                    local_4 = ((((uv_9_.x >= 0.0) && (uv_9_.y >= 0.0)) && (uv_9_.x < 1.0)) && (uv_9_.y < 1.0));
)"
R"(                } else {
                    local_4 = false;
                }
                bool _e649 = local_4;
                if (_e649) {
                    ivec2 size_3 = ivec2(uvec2(textureSize(t_half, 0).xy));
                    vec4 _e678 = texelFetch(t_half, ivec2(min(int(((uv_9_.x * params_2.size.x) * 0.5)), (size_3.x - 1)), min(int(((uv_9_.y * params_2.size.y) * 0.5)), (size_3.y - 1))), 0);
                    h_1 = _e678;
                    vec3 _e681 = s.at;
                    float there_var = length((_e681 - params_2.before_eye.xyz));
                    float _e687 = h_1.x;
                    float _e691 = h_1.y;
                    if (((_e687 >= 0.0) && (abs((_e691 - there_var)) < ((0.02 * there_var) + 0.02)))) {
                        float _e701 = h_1.x;
                        float _e702 = share_1;
                        share_1 = mix(_e701, _e702, 0.15);
                    }
                }
            }
            float _e706 = share_1;
            imageStore(t_result, out_, vec4(_e706, far_3, 0.0, 0.0));
            return;
        }
        vec3 _e711 = sum;
        imageStore(t_result, out_, vec4(clamp(_e711, vec3(0.0), vec3(65504.0)), _e92));
        return;
    }
    uint j_end10_ = many;
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            uint _e756 = j_1;
            j_1 = (_e756 + 1u);
        }
        loop_init_6 = false;
        uint _e723 = j_1;
        if ((_e723 < j_end10_)) {
        } else {
            break;
        }
        {
            uint _e725 = j_1;
            n_1 = _e725;
            bool _e727 = every;
            if (!(_e727)) {
                uint _e730 = first;
                uint _e731 = j_1;
                uint _e734 = b_words[(_e730 + _e731)];
                n_1 = _e734;
            }
            uint _e735 = n_1;
            if ((_e735 >= params_2.limits.x)) {
                continue;
            }
            float _e739 = total_1;
            uint _e741 = n_1;
            Light _e743 = b_lights[_e741];
            Surface _e744 = s;
            vec3 _e745 = light_of(_e743, _e744);
            float _e746 = bright(_e745);
            uint _e748 = n_1;
            float _e752 = b_lights[_e748].settings.y;
            total_1 = (_e739 + (_e746 * _e752));
        }
    }
    float _e758 = total_1;
    if (!(!((_e758 > 0.0)))) {
        float _e765 = total_1;
        bool _e766 = real(_e765);
        local_5 = !(_e766);
    } else {
        local_5 = true;
    }
    bool _e769 = local_5;
    if (_e769) {
        imageStore(t_result, out_, dark);
        return;
    }
    seed_1 = (((i_13 + 1u) * 747796405u) ^ ((params_2.control.y + 1u) * 2891336453u));
    uint _e783 = seed_1;
    if ((_e783 == 0u)) {
        seed_1 = 1u;
    }
    uint k_end11_ = params_2.limits.w;
    bool loop_init_7 = true;
    while(true) {
        if (!loop_init_7) {
            uint _e904 = k;
            k = (_e904 + 1u);
        }
        loop_init_7 = false;
        uint _e794 = k;
        if ((_e794 < k_end11_)) {
        } else {
            break;
        }
        {
            uint _e796 = seed_1;
            uint _e797 = next(_e796);
            seed_1 = _e797;
            uint _e798 = seed_1;
            float _e799 = unit(_e798);
            float _e800 = total_1;
            float wanted = (_e799 * _e800);
            so_far = 0.0;
            weight = 0.0;
            picked = 0u;
            c = vec3(0.0);
            uint j_end12_ = many;
            j_2 = 0u;
            bool loop_init_8 = true;
            while(true) {
                if (!loop_init_8) {
                    uint _e858 = j_2;
                    j_2 = (_e858 + 1u);
                }
                loop_init_8 = false;
                uint _e814 = j_2;
                if ((_e814 < j_end12_)) {
                } else {
                    break;
                }
                {
                    uint _e816 = j_2;
                    n_2 = _e816;
                    bool _e818 = every;
                    if (!(_e818)) {
                        uint _e821 = first;
                        uint _e822 = j_2;
                        uint _e825 = b_words[(_e821 + _e822)];
                        n_2 = _e825;
                    }
                    uint _e826 = n_2;
                    if ((_e826 >= params_2.limits.x)) {
                        continue;
                    }
                    uint _e831 = n_2;
                    Light _e833 = b_lights[_e831];
                    Surface _e834 = s;
                    vec3 _e835 = light_of(_e833, _e834);
                    float _e836 = bright(_e835);
                    uint _e838 = n_2;
                    float _e842 = b_lights[_e838].settings.y;
                    float w_1 = (_e836 * _e842);
                    if ((w_1 <= 0.0)) {
                        continue;
                    }
                    float _e846 = so_far;
                    so_far = (_e846 + w_1);
                    float _e848 = so_far;
                    uint _e850 = j_2;
                    uint _e851 = many;
                    if (((wanted < _e848) || (_e850 == (_e851 - 1u)))) {
                        weight = w_1;
                        uint _e856 = n_2;
                        picked = _e856;
                        c = _e835;
                        break;
                    }
                }
            }
            float _e860 = weight;
            if ((_e860 <= 0.0)) {
                continue;
            }
            uint _e864 = picked;
            Light l_7 = b_lights[_e864];
            visible = -1.0;
            float _e870 = visible;
            if ((_e870 < 0.0)) {
                visible = 1.0;
                if (((l_7.settings.z > 0.5) && casts)) {
                    vec3 _e880 = s.at;
                    vec3 _e882 = s.normal;
                    uint _e886 = seed_1;
                    Aim _e887 = random_target(l_7, (_e880 + (_e882 * 0.02)), _e886);
                    seed_1 = _e887.seed;
                    Surface _e889 = s;
                    bool _e891 = seen_buf14_(params_2, l_7, _e889, _e887.point);
                    if (!(_e891)) {
                        visible = 0.0;
                    }
                }
            }
            vec3 _e894 = sum_1;
            vec3 _e895 = c;
            float _e896 = total_1;
            float _e897 = weight;
            float _e899 = visible;
            sum_1 = (_e894 + (_e895 * ((_e896 / _e897) * _e899)));
        }
    }
    vec3 _e907 = sum_1;
    imageStore(t_result, out_, vec4(clamp((_e907 / vec3(float(params_2.limits.w))), vec3(0.0), vec3(65504.0)), _e92));
    return;
}

)")),
NEMI_COMPUTE_GLSL(R"(bool usable_buf15_(uint count_2, uvec2 sizes) {
    {
        if (((count_2 == 0u) || (count_2 >= sizes.x))) {
            return false;
        }
        uint _e12 = b_nodes[count_2].info.x;
        if ((_e12 != 2147483648u)) {
            return false;
        }
    }
    {
        uint _e16 = head_of(count_2);
        if (((count_2 == 0u) || (_e16 >= sizes.x))) {
            return false;
        }
        uvec4 info_2 = b_nodes[_e16].info;
        return (info_2.x == 1095520328u);
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 luma_arriving(vec4 place_1, vec4 colour, vec4 way_1, vec4 settings_1, uint kind_2, vec3 at, vec3 normal) {
    float angular = 1.0;
    vec3 _e7 = luma_point(place_1, way_1, kind_2, at);
    vec3 to = (_e7 - at);
    float square = dot(to, to);
    float reach = place_1.w;
    if ((((square <= 0.0001) || (square >= (reach * reach))) || (colour.w <= 0.0))) {
        return vec3(0.0);
    }
    vec3 l_4 = (to / vec3(sqrt(square)));
    float _e25 = luma_size(settings_1, kind_2);
    float d2_ = max(square, (_e25 * _e25));
    float facing = max(0.0, dot(normal, l_4));
    if ((facing == 0.0)) {
        return vec3(0.0);
    }
    if ((kind_2 == 1u)) {
        float cone_12 = dot(way_1.xyz, -(l_4));
        if ((cone_12 <= way_1.w)) {
            return vec3(0.0);
        }
        if ((settings_1.x > way_1.w)) {
            angular = clamp(((cone_12 - way_1.w) / (settings_1.x - way_1.w)), 0.0, 1.0);
        }
    }
    float left = (1.0 - (d2_ / (reach * reach)));
    float _e65 = angular;
    return (colour.xyz * (((colour.w * facing) * _e65) * ((left * left) / (1.0 + d2_))));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 luma_reflected(vec4 place_2, vec4 colour_1, vec4 way_2, vec4 settings_2, uint kind_3, vec3 at_1, vec3 normal_1, vec3 eye, vec3 base, float metallic, float rough) {
    vec3 _e11 = luma_arriving(place_2, colour_1, way_2, settings_2, kind_3, at_1, normal_1);
    if ((((_e11.x <= 0.0) && (_e11.y <= 0.0)) && (_e11.z <= 0.0))) {
        return vec3(0.0);
    }
    vec3 _e25 = luma_point(place_2, way_2, kind_3, at_1);
    vec3 to_1 = (_e25 - at_1);
    float square_1 = dot(to_1, to_1);
    if ((square_1 <= 0.0001)) {
        return vec3(0.0);
    }
    vec3 l_5 = (to_1 / vec3(sqrt(square_1)));
    float ndl = max(dot(normal_1, l_5), 0.0);
    float ndv = max(dot(normal_1, eye), 0.0);
    if (((ndl <= 1e-5) || (ndv <= 1e-5))) {
        return vec3(0.0);
    }
    vec3 middle = (eye + l_5);
    float middle_square = dot(middle, middle);
    if ((middle_square <= 1e-8)) {
        return vec3(0.0);
    }
    vec3 h_5 = (middle / vec3(sqrt(middle_square)));
    float ndh = max(dot(normal_1, h_5), 0.0);
    float vdh = max(dot(eye, h_5), 0.0);
    float narrow = max(0.045, rough);
    float _e65 = luma_size(settings_2, kind_3);
    float alpha_2 = clamp((narrow + ((_e65 / sqrt(square_1)) * 0.5)), 0.045, 1.0);
    float energy = ((narrow * narrow) / (alpha_2 * alpha_2));
    float a2_ = (((alpha_2 * alpha_2) * alpha_2) * alpha_2);
    float d_8 = (((ndh * ndh) * (a2_ - 1.0)) + 1.0);
    float k_2 = (((alpha_2 + 1.0) * (alpha_2 + 1.0)) * 0.125);
    float shadowing = ((ndl / ((ndl * (1.0 - k_2)) + k_2)) * (ndv / ((ndv * (1.0 - k_2)) + k_2)));
    vec3 f0_ = mix(vec3(0.04), base, metallic);
    vec3 f = (f0_ + ((vec3(1.0) - f0_) * pow(max((1.0 - vdh), 0.0), 5.0)));
    vec3 diffuse = (((base * (1.0 - metallic)) * (vec3(1.0) - f)) * 0.31830987);
    return (_e11 * (diffuse + (f * ((((energy * a2_) / ((3.1415927 * d_8) * d_8)) * shadowing) / max(((4.0 * ndl) * ndv), 1e-5)))));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 target_of(Light l_1, vec3 from_1, vec3 u) {
    vec3 c_2 = vec3(0.0);
    vec3 _e7 = luma_point(l_1.place, l_1.way, l_1.what.z, from_1);
    c_2 = _e7;
    if ((l_1.what.z == 3u)) {
        c_2 = (l_1.place.xyz + (l_1.way.xyz * (((u.x * 2.0) - 1.0) * l_1.way.w)));
    }
    float _e30 = luma_size(l_1.settings, l_1.what.z);
    if ((_e30 > 0.0)) {
        float z_2 = ((u.y * 2.0) - 1.0);
        float a_2 = (u.z * 6.2831855);
        float r_1 = (sqrt(max(0.0, (1.0 - (z_2 * z_2)))) * _e30);
        vec3 _e48 = c_2;
        c_2 = (_e48 + vec3((r_1 * cos(a_2)), (z_2 * _e30), (r_1 * sin(a_2))));
    }
    vec3 _e56 = c_2;
    return _e56;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool crosses(vec3 from_2, vec3 way_3, vec3 low, vec3 high, float far) {
    float entry = 0.0;
    float leave = 0.0;
    int axis = 0;
    bool local_6 = false;
    if ((((low.x > high.x) || (low.y > high.y)) || (low.z > high.z))) {
        return false;
    }
    leave = far;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e63 = axis;
            axis = (_e63 + 1);
        }
        loop_init = false;
        int _e23 = axis;
        if ((_e23 < 3)) {
        } else {
            break;
        }
        {
            int _e25 = axis;
            float q = from_2[_e25];
            int _e27 = axis;
            float v_13 = way_3[_e27];
            if ((abs(v_13) < 1e-10)) {
                int _e32 = axis;
                if (!((q < low[_e32]))) {
                    int _e38 = axis;
                    local_6 = (q > high[_e38]);
                } else {
                    local_6 = true;
                }
                bool _e42 = local_6;
                if (_e42) {
                    return false;
                }
                continue;
            }
            int _e44 = axis;
            float a_3 = ((low[_e44] - q) / v_13);
            int _e48 = axis;
            float b_1 = ((high[_e48] - q) / v_13);
            float _e52 = entry;
            entry = max(_e52, min(a_3, b_1));
            float _e55 = leave;
            leave = min(_e55, max(a_3, b_1));
            float _e58 = entry;
            float _e59 = leave;
            if ((_e58 > _e59)) {
                return false;
            }
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Heights no_heights() {
    return S2_Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Raised flat_() {
    S2_Heights _e2 = no_heights();
    return S2_Raised(0.0, 1e30, false, false, _e2, ivec2(0, 0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), 0.0, 0.0, 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool inside(uint from_3, uint count_1, uint words) {
    return ((from_3 <= words) && (count_1 <= (words - from_3)));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool real2_(vec2 v) {
    bool local_7 = false;
    bool _e2 = real(v.x);
    if (_e2) {
        bool _e6 = real(v.y);
        local_7 = _e6;
    } else {
        local_7 = false;
    }
    bool _e8 = local_7;
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool real3_(vec3 v_1) {
    bool local_8 = false;
    bool local_9 = false;
    bool _e2 = real(v_1.x);
    if (_e2) {
        bool _e6 = real(v_1.y);
        local_8 = _e6;
    } else {
        local_8 = false;
    }
    bool _e8 = local_8;
    if (_e8) {
        bool _e12 = real(v_1.z);
        local_9 = _e12;
    } else {
        local_9 = false;
    }
    bool _e14 = local_9;
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Axes axes(vec3 e1_1, vec3 e2_1, vec2 du_1, vec2 dv_1, vec3 normal_2) {
    bool local_10 = false;
    S2_Axes none = S2_Axes(vec3(0.0), vec3(0.0), false);
    float area = ((du_1.x * dv_1.y) - (du_1.y * dv_1.x));
    bool _e18 = real(area);
    if ((!(_e18) || (abs(area) < (max((length(du_1) * length(dv_1)), 1e-30) * 0.0001)))) {
        return none;
    }
    vec3 across = (((e1_1 * dv_1.y) - (e2_1 * du_1.y)) / vec3(area));
    vec3 along = (((e2_1 * du_1.x) - (e1_1 * dv_1.x)) / vec3(area));
    bool _e44 = real3_(across);
    if (!(!(_e44))) {
        bool _e49 = real3_(along);
        local_10 = !(_e49);
    } else {
        local_10 = true;
    }
    bool _e52 = local_10;
    if ((((_e52 || (abs((dot(across, across) - 1.0)) > 0.02)) || (abs((dot(along, along) - 1.0)) > 0.02)) || (abs(dot(across, along)) > 0.02))) {
        return none;
    }
    vec3 u_12 = normalize(across);
    vec3 v_14 = normalize((along - (u_12 * dot(u_12, along))));
    if ((abs(dot(normalize(cross(u_12, v_14)), normal_2)) < 0.995)) {
        return none;
    }
    return S2_Axes(u_12, v_14, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool taken(float r, float start, float step_, float farthest) {
    if (!(((r >= -1e-5) && (r <= 1.00001)))) {
        return false;
    }
    float t = (start + (clamp(r, 0.0, 1.0) * step_));
    return ((t > 0.0) && (t < farthest));
}

)"),
NEMI_COMPUTE_GLSL(R"(float last_root(float a, float b, float c_3, float start_1, float step_1, float farthest_1) {
    float best_1 = -1.0;
    float scale_4 = max(abs(a), max(abs(b), abs(c_3)));
    if (!((scale_4 > 0.0))) {
        return -1.0;
    }
    float x_9 = (a / scale_4);
    float y_6 = (b / scale_4);
    float z_3 = (c_3 / scale_4);
    if ((abs(x_9) <= 1e-7)) {
        if ((abs(y_6) <= 1e-7)) {
            return -1.0;
        }
        bool _e32 = taken((-(z_3) / y_6), start_1, step_1, farthest_1);
        return (_e32 ? clamp((-(z_3) / y_6), 0.0, 1.0) : -1.0);
    }
    float inner = ((y_6 * y_6) - ((4.0 * x_9) * z_3));
    if ((inner < 0.0)) {
        return -1.0;
    }
    float s_12 = sqrt(inner);
    float q_1 = (-0.5 * (y_6 + ((y_6 < 0.0) ? -(s_12) : s_12)));
    float first_1 = ((q_1 == 0.0) ? (-(y_6) / (2.0 * x_9)) : (q_1 / x_9));
    float second = ((q_1 == 0.0) ? first_1 : (z_3 / q_1));
    bool _e65 = taken(first_1, start_1, step_1, farthest_1);
    if (_e65) {
        best_1 = clamp(first_1, 0.0, 1.0);
    }
    bool _e69 = taken(second, start_1, step_1, farthest_1);
    if (_e69) {
        float _e70 = best_1;
        best_1 = max(_e70, clamp(second, 0.0, 1.0));
    }
    float _e75 = best_1;
    return _e75;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint mixed(uint a_1) {
    uint x_2 = 0u;
    x_2 = a_1;
    uint _e2 = x_2;
    uint _e3 = x_2;
    x_2 = ((_e2 ^ (_e3 >> 16u)) * 2146121005u);
    uint _e9 = x_2;
    uint _e10 = x_2;
    x_2 = ((_e9 ^ (_e10 >> 15u)) * 2221713035u);
    uint _e16 = x_2;
    uint _e17 = x_2;
    return (_e16 ^ (_e17 >> 16u));
}

)"),
NEMI_COMPUTE_GLSL(R"(float half_shadow(S3_Screen params, ivec2 at_2, float far_1, highp sampler2D half_) {
    float sum_2 = 0.0;
    float weight_1 = 0.0;
    int k_1 = 0;
    ivec2 size_1 = ivec2(uvec2(textureSize(half_, 0).xy));
    vec2 h_6 = ((vec2(float(at_2.x), float(at_2.y)) - vec2(float((params.control.y & 1u)), float(((params.control.y >> 1u) & 1u)))) * 0.5);
    vec2 low_3 = floor(h_6);
    vec2 f_1 = (h_6 - low_3);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e110 = k_1;
            k_1 = (_e110 + 1);
        }
        loop_init_1 = false;
        int _e36 = k_1;
        if ((_e36 < 16)) {
        } else {
            break;
        }
        {
            int _e38 = k_1;
            int _e43 = k_1;
            ivec2 o = ivec2(((_e38 - 4 * (_e38 / 4)) - 1), ((_e43 / 4) - 1));
            vec4 s_13 = texelFetch(half_, ivec2(min(max((int(low_3.x) + o.x), 0), (size_1.x - 1)), min(max((int(low_3.y) + o.y), 0), (size_1.y - 1))), 0);
            float w = ((max(0.0, (1.5 - abs((float(o.x) - f_1.x)))) * max(0.0, (1.5 - abs((float(o.y) - f_1.y))))) + 0.001);
            if (((s_13.x >= 0.0) && (abs((s_13.y - far_1)) < ((0.02 * far_1) + 0.02)))) {
                float _e103 = sum_2;
                sum_2 = (_e103 + (s_13.x * w));
                float _e107 = weight_1;
                weight_1 = (_e107 + w);
            }
        }
    }
    float _e112 = weight_1;
    if ((_e112 > 0.05)) {
        float _e115 = sum_2;
        float _e116 = weight_1;
        return (_e115 / _e116);
    }
    return -1.0;
}

)"),
NEMI_COMPUTE_GLSL(R"(Aim random_target(Light l_2, vec3 from_4, uint seed_5) {
    uint s_2 = 0u;
    vec3 u_1 = vec3(0.0);
    s_2 = seed_5;
    if ((l_2.what.z == 3u)) {
        uint _e11 = s_2;
        uint _e12 = next(_e11);
        s_2 = _e12;
        uint _e14 = s_2;
        float _e15 = unit(_e14);
        u_1.x = _e15;
    }
    float _e19 = luma_size(l_2.settings, l_2.what.z);
    if ((_e19 > 0.0)) {
        uint _e22 = s_2;
        uint _e23 = next(_e22);
        s_2 = _e23;
        uint _e25 = s_2;
        float _e26 = unit(_e25);
        u_1.y = _e26;
        uint _e27 = s_2;
        uint _e28 = next(_e27);
        s_2 = _e28;
        uint _e30 = s_2;
        float _e31 = unit(_e30);
        u_1.z = _e31;
    }
    vec3 _e32 = u_1;
    vec3 _e33 = target_of(l_2, from_4, _e32);
    uint _e34 = s_2;
    return Aim(_e33, _e34);
}

)"),
NEMI_COMPUTE_GLSL(R"(float height_buf2_(uint head_2, S2_Heights d, int x_3, int y) {
    int _e7 = wrapped(y, int(d.high), true);
    int _e14 = wrapped(x_3, int(d.wide), true);
    uint i_13 = (((uint(_e7) * d.wide) + uint(_e14)) * (d.encoding + 1u));
    uint _e22 = byte_of_buf1_(head_2, d.data, i_13);
    if ((d.encoding == 0u)) {
        return clamp(((((float(_e22) * 0.003921569) * 2.0) - 1.0) * d.bound), -(d.bound), d.bound);
    }
    uint _e44 = byte_of_buf1_(head_2, d.data, (i_13 + 1u));
    int code = (int(((_e22 << 8u) | _e44)) - 32768);
    return clamp((float(min(max(code, -32767), 32767)) * (d.bound / 32767.0)), -(d.bound), d.bound);
}

)"),
NEMI_COMPUTE_GLSL(R"(float smooth_height_buf3_(uint head_3, S2_Heights d_1, vec2 uv_3) {
    vec2 place_3 = ((fract(uv_3) * vec2(float(d_1.wide), float(d_1.high))) - vec2(0.5));
    vec2 low_4 = floor(place_3);
    vec2 f_2 = (place_3 - low_4);
    int x_10 = int(low_4.x);
    int y_7 = int(low_4.y);
    float _e19 = height_buf2_(head_3, d_1, x_10, y_7);
    float _e22 = height_buf2_(head_3, d_1, (x_10 + 1), y_7);
    float upper = mix(_e19, _e22, f_2.x);
    float _e27 = height_buf2_(head_3, d_1, x_10, (y_7 + 1));
    float _e32 = height_buf2_(head_3, d_1, (x_10 + 1), (y_7 + 1));
    return mix(upper, mix(_e27, _e32, f_2.x), f_2.y);
}

)"),
NEMI_COMPUTE_GLSL(R"(float with_grains_buf4_(uint head_4, S2_Raised s_3) {
    bool local_11 = false;
    ivec2 low_1 = ivec2(-1, -1);
    ivec2 wide = ivec2(3, 3);
    bool local_12 = false;
    float best_2 = 0.0;
    int i_3 = 0;
    bool local_13 = false;
    float z = 0.0;
    float h_2 = 0.0;
    bool local_14 = false;
    S2_Heights d_9 = s_3.d;
    float ground = s_3.raised;
    bool _e5 = real2_(s_3.lattice);
    if (!(!(_e5))) {
        float _e11 = largest(s_3.lattice);
        local_11 = (_e11 >= 1048576.0);
    } else {
        local_11 = true;
    }
    bool _e15 = local_11;
    if (_e15) {
        return ground;
    }
    float _e20 = largest(s_3.lattice);
    float print = max(max((s_3.print / d_9.cell), (_e20 * 2.3841858e-7)), 1e-8);
    float tall = ((d_9.grain / d_9.cell) * smoothstep(2.0, 8.0, ((d_9.large / d_9.cell) / print)));
    if (!((tall > 1e-6))) {
        return ground;
    }
    vec2 corner_2 = floor(s_3.lattice);
    vec2 part = (s_3.lattice - corner_2);
    float total_2 = (d_9.bound / d_9.cell);
    float farthest_4 = (s_3.farthest / d_9.cell);
    if (s_3.on_heights) {
        vec2 sweep = (s_3.way.xy * min(farthest_4, (min(total_2, ((total_2 * s_3.fade) + tall)) / s_3.way.z)));
        bool _e70 = real2_(sweep);
        if (!(!(_e70))) {
            float _e75 = largest(sweep);
            local_12 = (_e75 > 64.0);
        } else {
            local_12 = true;
        }
        bool _e79 = local_12;
        if (_e79) {
            return ground;
        }
        low_1 = ivec2(int(floor((min(part.x, (part.x + sweep.x)) - 0.5))), int(floor((min(part.y, (part.y + sweep.y)) - 0.5))));
        int _e109 = low_1.x;
        int _e123 = low_1.y;
        wide = ivec2(((int(floor((max(part.x, (part.x + sweep.x)) + 0.5))) - _e109) + 1), ((int(floor((max(part.y, (part.y + sweep.y)) + 0.5))) - _e123) + 1));
        int _e129 = wide.x;
        int _e133 = wide.y;
        int _e138 = wide.x;
        int _e140 = wide.y;
        if ((((_e129 <= 0) || (_e133 <= 0)) || ((_e138 * _e140) > 64))) {
            return ground;
        }
    }
    best_2 = (ground / d_9.cell);
    int _e149 = wide.x;
    int _e151 = wide.y;
    int i_end3_ = (_e149 * _e151);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e363 = i_3;
            i_3 = (_e363 + 1);
        }
        loop_init_2 = false;
        int _e155 = i_3;
        if ((_e155 < i_end3_)) {
        } else {
            break;
        }
        {
            int _e158 = low_1.x;
            int _e159 = i_3;
            int _e161 = wide.x;
            int x_11 = (_e158 + (_e159 - _e161 * (_e159 / _e161)));
            int _e165 = low_1.y;
            int _e166 = i_3;
            int _e168 = wide.x;
            int y_8 = (_e165 + (_e166 / _e168));
            ivec2 key = ivec2(((s_3.key.x + int(corner_2.x)) + x_11), ((s_3.key.y + int(corner_2.y)) + y_8));
            if ((d_9.density < 1.0)) {
                float _e191 = random(d_9.seed, key, 0u);
                local_13 = (_e191 >= d_9.density);
            } else {
                local_13 = false;
            }
            bool _e195 = local_13;
            if (_e195) {
                continue;
            }
            float _e203 = random(d_9.seed, key, 1u);
            float _e206 = random(d_9.seed, key, 2u);
            vec2 centre = ((vec2(float(x_11), float(y_8)) + (vec2(0.35) + (vec2(_e203, _e206) * 0.3))) - part);
            z = 0.0;
            h_2 = tall;
            if (s_3.on_heights) {
                if ((s_3.fade > 0.0)) {
                    vec2 at_7 = (s_3.uv + (((s_3.across * centre.x) + (s_3.along * centre.y)) * d_9.cell));
                    bool _e231 = real2_(at_7);
                    if (!(!(_e231))) {
                        float _e242 = largest((at_7 * vec2(float(d_9.wide), float(d_9.high))));
                        local_14 = (_e242 >= 1048576.0);
                    } else {
                        local_14 = true;
                    }
                    bool _e246 = local_14;
                    if (_e246) {
                        return ground;
                    }
                    float _e247 = smooth_height_buf3_(head_4, d_9, at_7);
                    bool _e248 = real(_e247);
                    if ((!(_e248) || (abs(_e247) > (d_9.bound * 1.000001)))) {
                        return ground;
                    }
                    z = clamp(((_e247 / d_9.cell) * s_3.fade), -(total_2), total_2);
                }
                float _e262 = z;
                h_2 = min(tall, (total_2 - _e262));
            }
            float _e265 = h_2;
            float _e268 = z;
            float _e269 = h_2;
            if (((_e265 <= 1e-6) || ((_e268 + _e269) <= 0.0))) {
                continue;
            }
            float _e280 = random(d_9.seed, key, 3u);
            float ru = ((0.5 * (d_9.small + ((d_9.large - d_9.small) * _e280))) / d_9.cell);
            float _e293 = random(d_9.seed, key, 4u);
            float rv = (ru * (d_9.aspect + ((1.0 - d_9.aspect) * _e293)));
            if (((ru <= 1e-6) || (rv <= 1e-6))) {
                continue;
            }
            float _e302 = z;
            float start_4 = (_e302 / s_3.way.z);
            if ((start_4 >= farthest_4)) {
                continue;
            }
            vec3 q_2 = vec3((((s_3.way.xy * start_4) - centre) / vec2(ru, rv)), 0.0);
            float _e316 = h_2;
            vec3 e = (s_3.way / vec3(ru, rv, _e316));
            float a_4 = dot(e, e);
            float b_2 = dot(q_2, e);
            float inner_1 = ((b_2 * b_2) - (a_4 * (dot(q_2, q_2) - 1.0)));
            bool _e327 = real(inner_1);
            if ((!(_e327) || !(((inner_1 >= 0.0) && (a_4 > 0.0))))) {
                continue;
            }
            float more = ((sqrt(inner_1) - b_2) / a_4);
            float t_1 = (start_4 + more);
            bool _e340 = real(t_1);
            float _e342 = best_2;
            if ((((!(_e340) || (t_1 <= _e342)) || (t_1 >= farthest_4)) || ((q_2.z + (e.z * more)) < 0.0))) {
                continue;
            }
            if ((s_3.on_heights && ((t_1 * s_3.way.z) > (total_2 * 1.000001)))) {
                continue;
            }
            best_2 = t_1;
        }
    }
    float _e365 = best_2;
    return (_e365 * d_9.cell);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Raised over_plane_buf8_(uint head_8, uint triangle, float u_3, float v_4, float base_2, float limit_2, vec2 cone_2, vec3 e1_3, vec3 e2_3, vec3 way_6) {
    S2_Raised s_4 = S2_Raised(0.0, 0.0, false, false, S2_Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), ivec2(0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    S2_Raised _e10 = flat_();
    s_4 = _e10;
    uint at_8 = (triangle * 12u);
    uint _e18 = b_nodes[head_8].info.y;
    if ((triangle >= _e18)) {
        S2_Raised _e20 = s_4;
        return _e20;
    }
    S2_Meeting _e23 = meeting_buf7_(head_8, at_8, u_3, v_4, vec2(1.0), e1_3, e2_3, way_6);
    if (!(_e23.ok)) {
        S2_Raised _e26 = s_4;
        return _e26;
    }
    uint _e29 = word_buf0_(head_8, (at_8 + 7u));
    uint _e32 = word_buf0_(head_8, _e29);
    s_4.d.seed = _e32;
    float _e37 = number_buf5_(head_8, (_e29 + 1u));
    s_4.d.cell = _e37;
    float _e42 = number_buf5_(head_8, (_e29 + 2u));
    s_4.d.small = _e42;
    float _e47 = number_buf5_(head_8, (_e29 + 3u));
    s_4.d.large = _e47;
    float _e52 = number_buf5_(head_8, (_e29 + 4u));
    s_4.d.grain = _e52;
    float _e57 = number_buf5_(head_8, (_e29 + 5u));
    s_4.d.aspect = _e57;
    float _e62 = number_buf5_(head_8, (_e29 + 6u));
    s_4.d.density = _e62;
    float _e67 = s_4.d.cell;
    s_4.lattice = (_e23.uv / vec2(_e67));
    s_4.way = _e23.way;
    float _e73 = wide_at(cone_2, base_2, limit_2);
    s_4.print = ((2.0 * _e73) / _e23.way.z);
    s_4.farthest = (base_2 - 0.001);
    s_4.grains = true;
    S2_Raised _e84 = s_4;
    return _e84;
}

)"),
NEMI_COMPUTE_GLSL(R"(float out_of_heights_buf9_(uint head_9, S2_Heights d_2, vec2 uv_4, vec3 way_7, float fade, float farthest_2) {
    bool local_15 = false;
    int x_4 = 0;
    int y_1 = 0;
    float start_2 = 0.0;
    float best_3 = 0.0;
    int i_6 = 0;
    if (!((fade > 0.0))) {
        return 0.0;
    }
    vec2 size_2 = vec2(float(d_2.wide), float(d_2.high));
    vec2 speed = ((size_2 / d_2.metric) * way_7.xy);
    vec2 from_7 = ((fract(uv_4) * size_2) - vec2(0.5));
    float limit_12 = min(((d_2.bound * fade) / way_7.z), farthest_2);
    if (!(!((limit_12 > 0.0)))) {
        bool _e35 = real2_(speed);
        local_15 = !(_e35);
    } else {
        local_15 = true;
    }
    bool _e38 = local_15;
    if (_e38) {
        return -1.0;
    }
    x_4 = int(floor(from_7.x));
    y_1 = int(floor(from_7.y));
    int _e52 = x_4;
    if (((speed.x < 0.0) && (from_7.x == float(_e52)))) {
        int _e56 = x_4;
        x_4 = (_e56 - 1);
    }
    int _e63 = y_1;
    if (((speed.y < 0.0) && (from_7.y == float(_e63)))) {
        int _e67 = y_1;
        y_1 = (_e67 - 1);
    }
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e230 = i_6;
            i_6 = (_e230 + 1);
        }
        loop_init_3 = false;
        int _e77 = i_6;
        if ((_e77 < 64)) {
        } else {
            break;
        }
        {
            int _e79 = x_4;
            float tx = ((speed.x == 0.0) ? limit_12 : ((float((_e79 + ((speed.x > 0.0) ? 1 : 0))) - from_7.x) / speed.x));
            int _e96 = y_1;
            float ty = ((speed.y == 0.0) ? limit_12 : ((float((_e96 + ((speed.y > 0.0) ? 1 : 0))) - from_7.y) / speed.y));
            float end = min(limit_12, min(tx, ty));
            bool _e115 = real(end);
            float _e117 = start_2;
            if ((!(_e115) || (end < _e117))) {
                return -1.0;
            }
            int _e121 = x_4;
            int _e122 = y_1;
            float _e123 = height_buf2_(head_9, d_2, _e121, _e122);
            int _e124 = x_4;
            int _e127 = y_1;
            float _e128 = height_buf2_(head_9, d_2, (_e124 + 1), _e127);
            float a_5 = (_e128 - _e123);
            int _e130 = x_4;
            int _e131 = y_1;
            float _e134 = height_buf2_(head_9, d_2, _e130, (_e131 + 1));
            float b_3 = (_e134 - _e123);
            int _e136 = x_4;
            int _e139 = y_1;
            float _e142 = height_buf2_(head_9, d_2, (_e136 + 1), (_e139 + 1));
            float c_4 = ((_e142 - a_5) - _e134);
            float _e145 = start_2;
            float part_1 = (end - _e145);
            if ((part_1 > 0.0)) {
                float _e149 = start_2;
                int _e152 = x_4;
                int _e154 = y_1;
                vec2 f_3 = ((from_7 + (speed * _e149)) - vec2(float(_e152), float(_e154)));
                vec2 e_1 = (speed * part_1);
                float _e195 = start_2;
                float _e198 = start_2;
                float _e199 = last_root((((fade * c_4) * e_1.x) * e_1.y), ((fade * (((a_5 * e_1.x) + (b_3 * e_1.y)) + (c_4 * ((f_3.x * e_1.y) + (f_3.y * e_1.x))))) - (way_7.z * part_1)), ((fade * (((_e123 + (a_5 * f_3.x)) + (b_3 * f_3.y)) + ((c_4 * f_3.x) * f_3.y))) - (way_7.z * _e195)), _e198, part_1, farthest_2);
                if ((_e199 >= 0.0)) {
                    float _e202 = start_2;
                    float t_2 = (_e202 + (_e199 * part_1));
                    float _e205 = best_3;
                    if (((t_2 > _e205) && (t_2 < farthest_2))) {
                        best_3 = t_2;
                    }
                }
            }
            if ((end >= limit_12)) {
                float _e210 = best_3;
                return _e210;
            }
            if ((tx <= end)) {
                int _e212 = x_4;
                x_4 = (_e212 + ((speed.x > 0.0) ? 1 : -1));
            }
            if ((ty <= end)) {
                int _e221 = y_1;
                y_1 = (_e221 + ((speed.y > 0.0) ? 1 : -1));
            }
            start_2 = end;
        }
    }
    return -1.0;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Heights heights_at_buf10_(uint head_10, uint at_4) {
    S2_Heights d_3 = S2_Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false);
    bool local_16 = false;
    bool local_17 = false;
    bool local_18 = false;
    bool local_19 = false;
    bool local_20 = false;
    S2_Heights _e2 = no_heights();
    d_3 = _e2;
    uint words_1 = b_nodes[head_10].info.w;
    bool _e10 = inside(at_4, 16u, words_1);
    if (!(_e10)) {
        S2_Heights _e12 = d_3;
        return _e12;
    }
    uint _e14 = word_buf0_(head_10, at_4);
    d_3.encoding = _e14;
    uint _e18 = word_buf0_(head_10, (at_4 + 1u));
    d_3.wide = _e18;
    uint _e22 = word_buf0_(head_10, (at_4 + 2u));
    d_3.high = _e22;
    uint _e26 = word_buf0_(head_10, (at_4 + 3u));
    d_3.data = _e26;
    vec2 _e30 = pair_buf6_(head_10, (at_4 + 4u));
    d_3.metric = _e30;
    float _e34 = number_buf5_(head_10, (at_4 + 6u));
    d_3.bound = _e34;
    uint _e38 = word_buf0_(head_10, (at_4 + 7u));
    d_3.mode = _e38;
    uint _e40 = d_3.encoding;
    uint _e44 = d_3.mode;
    uint _e49 = d_3.wide;
    uint _e54 = d_3.high;
    uint _e59 = d_3.wide;
    uint _e64 = d_3.high;
    if (((((((_e40 > 1u) || (_e44 > 1u)) || (_e49 < 2u)) || (_e54 < 2u)) || (_e59 > 512u)) || (_e64 > 512u))) {
        S2_Heights _e68 = d_3;
        return _e68;
    }
    vec2 m_5_ = d_3.metric;
    bool _e71 = real2_(m_5_);
    if (!(!(((((_e71 && (m_5_.x >= 1e-5)) && (m_5_.y >= 1e-5)) && (m_5_.x <= 10000.0)) && (m_5_.y <= 10000.0))))) {
        float _e93 = d_3.bound;
        bool _e94 = real(_e93);
        local_16 = !(_e94);
    } else {
        local_16 = true;
    }
    bool _e97 = local_16;
    float _e99 = d_3.bound;
    float _e105 = d_3.bound;
    if (((_e97 || !((_e99 > 0.0))) || (_e105 > 10.0))) {
        S2_Heights _e109 = d_3;
        return _e109;
    }
    uint _e111 = d_3.wide;
    uint _e113 = d_3.high;
    uint _e116 = d_3.encoding;
    uint bytes = ((_e111 * _e113) * (_e116 + 1u));
    uint _e122 = word_buf0_(head_10, (at_4 + 15u));
    if (!((_e122 != bytes))) {
        uint _e128 = d_3.data;
        bool _e133 = inside(_e128, ((bytes + 3u) / 4u), words_1);
        local_17 = !(_e133);
    } else {
        local_17 = true;
    }
    bool _e136 = local_17;
    if (_e136) {
        S2_Heights _e137 = d_3;
        return _e137;
    }
    uint _e141 = word_buf0_(head_10, (at_4 + 8u));
    d_3.seed = _e141;
    float _e145 = number_buf5_(head_10, (at_4 + 9u));
    d_3.cell = _e145;
    float _e149 = number_buf5_(head_10, (at_4 + 10u));
    d_3.small = _e149;
    float _e153 = number_buf5_(head_10, (at_4 + 11u));
    d_3.large = _e153;
    float _e157 = number_buf5_(head_10, (at_4 + 12u));
    d_3.grain = _e157;
    float _e161 = number_buf5_(head_10, (at_4 + 13u));
    d_3.aspect = _e161;
    float _e165 = number_buf5_(head_10, (at_4 + 14u));
    d_3.density = _e165;
    S2_Heights d_6_ = d_3;
    vec4 v_7_ = vec4(d_6_.cell, d_6_.small, d_6_.large, d_6_.grain);
    uint _e174 = d_3.mode;
    if (!((_e174 == 0u))) {
        bool _e181 = real2_(v_7_.xy);
        if (_e181) {
            bool _e185 = real2_(v_7_.zw);
            local_19 = _e185;
        } else {
            local_19 = false;
        }
        bool _e187 = local_19;
        if (_e187) {
            bool _e193 = real2_(vec2(d_6_.aspect, d_6_.density));
            local_20 = _e193;
        } else {
            local_20 = false;
        }
        bool _e195 = local_20;
        float _e237 = d_3.grain;
        float _e239 = d_3.bound;
        float _e242 = d_3.cell;
        local_18 = (((((((((((_e195 && (d_6_.cell >= 1e-6)) && (d_6_.cell <= 1000.0)) && (d_6_.small > 0.0)) && (d_6_.large >= d_6_.small)) && (d_6_.large <= d_6_.cell)) && (d_6_.grain > 0.0)) && (d_6_.aspect > 0.0)) && (d_6_.aspect <= 1.0)) && (d_6_.density > 0.0)) && (d_6_.density <= 1.0)) && (min(_e237, _e239) <= (0.5 * _e242)));
    } else {
        local_18 = true;
    }
    bool _e248 = local_18;
    d_3.ok = _e248;
    S2_Heights _e249 = d_3;
    return _e249;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Raised over_heights_buf11_(uint head_11, uint triangle_1, float u_4, float v_5, float base_3, float limit_3, vec2 cone_3, vec3 e1_4, vec3 e2_4, vec3 way_8) {
    S2_Raised s_5 = S2_Raised(0.0, 0.0, false, false, S2_Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), ivec2(0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    bool local_21 = false;
    bool local_22 = false;
    bool local_23 = false;
    float scale_1 = 0.0;
    S2_Raised _e10 = flat_();
    s_5 = _e10;
    uvec4 info = b_nodes[head_11].info;
    uint at_9 = (triangle_1 * 12u);
    if (!((triangle_1 >= info.y))) {
        bool _e25 = inside(at_9, 12u, info.w);
        local_21 = !(_e25);
    } else {
        local_21 = true;
    }
    bool _e28 = local_21;
    if (!(_e28)) {
        uint _e32 = word_buf0_(head_11, at_9);
        local_22 = (~(_e32) != 2u);
    } else {
        local_22 = true;
    }
    bool _e37 = local_22;
    if (_e37) {
        S2_Raised _e38 = s_5;
        return _e38;
    }
    uint _e41 = word_buf0_(head_11, (at_9 + 7u));
    S2_Heights _e42 = heights_at_buf10_(head_11, _e41);
    if (!(_e42.ok)) {
        S2_Raised _e45 = s_5;
        return _e45;
    }
    S2_Meeting _e47 = meeting_buf7_(head_11, at_9, u_4, v_5, _e42.metric, e1_4, e2_4, way_8);
    if (!(_e47.ok)) {
        S2_Raised _e50 = s_5;
        return _e50;
    }
    vec2 size_3 = vec2(float(_e42.wide), float(_e42.high));
    bool _e58 = real2_((_e47.uv * size_3));
    if (!(!(_e58))) {
        float _e65 = largest((_e47.uv * size_3));
        local_23 = (_e65 >= 1048576.0);
    } else {
        local_23 = true;
    }
    bool _e69 = local_23;
    if (_e69) {
        S2_Raised _e70 = s_5;
        return _e70;
    }
    float _e71 = wide_at(cone_3, base_3, limit_3);
    float _e80 = largest((_e47.uv * _e42.metric));
    float print_1 = max(((2.0 * _e71) / _e47.way.z), (_e80 * 2.3841858e-7));
    bool _e84 = real(print_1);
    if ((!(_e84) || (print_1 < 0.0))) {
        S2_Raised _e89 = s_5;
        return _e89;
    }
    vec2 fine = (size_3 / _e42.metric);
    float still = (1.0 - smoothstep(0.25, 1.0, (print_1 * max(fine.x, fine.y))));
    vec2 travel = (abs(_e47.way.xy) * ((_e42.bound * still) / _e47.way.z));
    scale_1 = (60.0 / max(60.0, dot(travel, fine)));
    if ((_e42.mode == 1u)) {
        float _e119 = scale_1;
        scale_1 = min(_e119, ((8.0 * _e42.cell) / max((8.0 * _e42.cell), (travel.x + travel.y))));
    }
    s_5.farthest = (base_3 - 0.001);
    float _e136 = s_5.farthest;
    if (!((_e136 > 0.0))) {
        S2_Raised _e140 = s_5;
        return _e140;
    }
    float _e142 = scale_1;
    s_5.fade = (still * _e142);
    float _e148 = s_5.fade;
    float _e150 = s_5.farthest;
    float _e151 = out_of_heights_buf9_(head_11, _e42, _e47.uv, _e47.way, _e148, _e150);
    s_5.raised = _e151;
    float _e153 = s_5.raised;
    if ((_e153 < 0.0)) {
        S2_Raised _e156 = s_5;
        return _e156;
    }
    s_5.most = (2.0 * _e42.bound);
    s_5.grains = (_e42.mode == 1u);
    s_5.on_heights = true;
    s_5.d = _e42;
    s_5.d.grain = min(_e42.grain, _e42.bound);
    s_5.lattice = ((_e47.uv * _e42.metric) / vec2(_e42.cell));
    s_5.uv = _e47.uv;
    s_5.across = vec2((1.0 / _e42.metric.x), 0.0);
    s_5.along = vec2(0.0, (1.0 / _e42.metric.y));
    s_5.way = _e47.way;
    s_5.print = print_1;
    S2_Raised _e199 = s_5;
    return _e199;
}

)"),
NEMI_COMPUTE_GLSL(R"(float lifted_buf12_(uint head_12, uint triangle_2, float u_5, float v_6, float base_4, float limit_4, float padding, vec2 cone_4, vec3 corner, vec3 e1_5, vec3 e2_5, vec3 way_9) {
    S2_Raised s_6 = S2_Raised(0.0, 0.0, false, false, S2_Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), ivec2(0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    float raised = 0.0;
    uint _e14 = word_buf0_(head_12, (triangle_2 * 12u));
    uint kind_4 = ~(_e14);
    S2_Raised _e16 = flat_();
    s_6 = _e16;
    {
        if ((kind_4 == 2u)) {
            S2_Raised _e21 = over_heights_buf11_(head_12, triangle_2, u_5, v_6, base_4, limit_4, cone_4, e1_5, e2_5, way_9);
            s_6 = _e21;
        }
    }
    if (((kind_4 == 1u) && (padding > 0.0))) {
        S2_Raised _e27 = over_plane_buf8_(head_12, triangle_2, u_5, v_6, base_4, limit_4, cone_4, e1_5, e2_5, way_9);
        s_6 = _e27;
    }
    float _e29 = s_6.raised;
    raised = _e29;
    bool _e32 = s_6.grains;
    if (_e32) {
        S2_Raised _e33 = s_6;
        float _e34 = with_grains_buf4_(head_12, _e33);
        raised = _e34;
    }
    float _e35 = raised;
    bool _e36 = real(_e35);
    float _e38 = raised;
    float _e42 = raised;
    float _e44 = s_6.most;
    if (((!(_e36) || (_e38 <= 0.0)) || (_e42 > _e44))) {
        return base_4;
    }
    float _e47 = raised;
    float right = (base_4 - _e47);
    return (((right > 0.001) && (right <= base_4)) ? right : base_4);
}

)"),
NEMI_COMPUTE_GLSL(R"(float texel_buf13_(uint head_13, uint level, int x_5, int y_2, uint flags) {
    uint _e5 = word_buf0_(head_13, level);
    int _e11 = wrapped(x_5, int(_e5), ((flags & 4u) != 0u));
    uint _e14 = word_buf0_(head_13, (level + 1u));
    int _e20 = wrapped(y_2, int(_e14), ((flags & 8u) != 0u));
    uint _e23 = word_buf0_(head_13, (level + 2u));
    uint _e28 = byte_of_buf1_(head_13, _e23, ((uint(_e20) * _e5) + uint(_e11)));
    return (float(_e28) * 0.003921569);
}

)"),
NEMI_COMPUTE_GLSL(R"(float picture_buf14_(uint head_14, uint level_1, vec2 uv_5, uint flags_1) {
    vec2 at_10 = vec2((((flags_1 & 4u) != 0u) ? (uv_5.x - floor(uv_5.x)) : clamp(uv_5.x, 0.0, 1.0)), (((flags_1 & 8u) != 0u) ? (uv_5.y - floor(uv_5.y)) : clamp(uv_5.y, 0.0, 1.0)));
    uint _e31 = word_buf0_(head_14, level_1);
    uint _e35 = word_buf0_(head_14, (level_1 + 1u));
    vec2 place_4 = (at_10 * vec2(float(_e31), float(_e35)));
    if (((flags_1 & 3u) == 0u)) {
        float _e49 = texel_buf13_(head_14, level_1, int(floor(place_4.x)), int(floor(place_4.y)), flags_1);
        return _e49;
    }
    vec2 low_5 = floor((place_4 - vec2(0.5)));
    vec2 f_4 = ((place_4 - vec2(0.5)) - low_5);
    int x_12 = int(low_5.x);
    int y_9 = int(low_5.y);
    float _e62 = texel_buf13_(head_14, level_1, x_12, y_9, flags_1);
    float _e65 = texel_buf13_(head_14, level_1, (x_12 + 1), y_9, flags_1);
    float upper_1 = mix(_e62, _e65, f_4.x);
    float _e70 = texel_buf13_(head_14, level_1, x_12, (y_9 + 1), flags_1);
    float _e75 = texel_buf13_(head_14, level_1, (x_12 + 1), (y_9 + 1), flags_1);
    return mix(upper_1, mix(_e70, _e75, f_4.x), f_4.y);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool there_buf15_(uint head_15, uint triangle_3, float u_6, float v_7, float hit_2, float limit_5, vec2 cone_5, vec3 e1_6, vec3 e2_6, vec3 way_10) {
    float level_2 = 0.0;
    float alpha = 0.0;
    uvec4 info_1 = b_nodes[head_15].info;
    if ((triangle_3 >= info_1.y)) {
        return false;
    }
    uint at_11 = (triangle_3 * 12u);
    uint _e19 = word_buf0_(head_15, at_11);
    if (((((~(_e19) == 0u) || (~(_e19) == 1u)) || (false && (~(_e19) == 3u))) || (true && (~(_e19) == 2u)))) {
        return true;
    }
    if ((_e19 >= info_1.z)) {
        return false;
    }
    uint about = ((info_1.y * 12u) + (_e19 * 4u));
    uint _e49 = word_buf0_(head_15, about);
    uint _e52 = word_buf0_(head_15, (about + 1u));
    uint _e55 = word_buf0_(head_15, (about + 2u));
    vec2 _e58 = pair_buf6_(head_15, (at_11 + 1u));
    vec2 _e61 = pair_buf6_(head_15, (at_11 + 3u));
    vec2 _e64 = pair_buf6_(head_15, (at_11 + 5u));
    vec2 uv_9 = (((_e58 * ((1.0 - u_6) - v_7)) + (_e61 * u_6)) + (_e64 * v_7));
    float _e75 = number_buf5_(head_15, (at_11 + 7u));
    float _e82 = number_buf5_(head_15, (at_11 + 8u));
    float _e87 = number_buf5_(head_15, (at_11 + 9u));
    float own = clamp((((_e75 * ((1.0 - u_6) - v_7)) + (_e82 * u_6)) + (_e87 * v_7)), 0.0, 1.0);
    if ((((_e55 & 3u) == 2u) && (_e52 > 1u))) {
        uint _e102 = word_buf0_(head_15, _e49);
        uint _e106 = word_buf0_(head_15, (_e49 + 1u));
        vec2 size_4 = vec2(float(_e102), float(_e106));
        float _e111 = level_of(e1_6, e2_6, way_10, (_e61 - _e58), (_e64 - _e58), size_4, hit_2, limit_5, cone_5);
        level_2 = clamp(_e111, 0.0, float((_e52 - 1u)));
    }
    float _e117 = level_2;
    uint low_6 = uint(floor(_e117));
    uint high_1 = min((low_6 + 1u), (_e52 - 1u));
    float _e128 = picture_buf14_(head_15, (_e49 + (low_6 * 4u)), uv_9, _e55);
    alpha = _e128;
    if ((high_1 != low_6)) {
        float _e131 = alpha;
        float _e135 = picture_buf14_(head_15, (_e49 + (high_1 * 4u)), uv_9, _e55);
        float _e136 = level_2;
        alpha = mix(_e131, _e135, (_e136 - float(low_6)));
    }
    float _e140 = alpha;
    float _e144 = number_buf5_(head_15, (at_11 + 10u));
    float _e148 = number_buf5_(head_15, (at_11 + 11u));
    return (((_e140 * own) * _e144) >= _e148);
}

)"),
NEMI_COMPUTE_GLSL(R"(float trace_buf16_(uint count_2, vec3 from_5, vec3 way_11, float limit_6, vec2 cone_6, bool any_) {
    float best_4 = 0.0;
    float padding_1 = 0.0;
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    int depth_2 = 1;
    uint j_3 = 0u;
    float hit_3 = 0.0;
    best_4 = limit_6;
    if ((count_2 == 0u)) {
        float _e9 = best_4;
        return _e9;
    }
    uint _e10 = head_of(count_2);
    {
        float _e17 = b_nodes[_e10].low.x;
        padding_1 = _e17;
    }
    while(true) {
        int _e86 = depth_2;
        if ((_e86 > 0)) {
        } else {
            break;
        }
        {
            int _e89 = depth_2;
            depth_2 = (_e89 - 1);
            int _e92 = depth_2;
            uint i_14 = stack[_e92];
            if ((i_14 >= count_2)) {
                continue;
            }
            vec4 _e99 = b_nodes[i_14].low;
            vec4 _e104 = b_nodes[i_14].high;
            float _e106 = best_4;
            float _e107 = padding_1;
            bool _e109 = crosses(from_5, way_11, _e99.xyz, _e104.xyz, (_e106 + _e107));
            if (!(_e109)) {
                continue;
            }
            uvec4 info_2 = b_nodes[i_14].info;
            if ((info_2.w == 0u)) {
                bool two = (~(info_2.y) != 0u);
                int _e122 = depth_2;
                if (((_e122 + (two ? 2 : 1)) <= 64)) {
                    if (two) {
                        int _e129 = depth_2;
                        stack[_e129] = info_2.y;
                        int _e132 = depth_2;
                        depth_2 = (_e132 + 1);
                    }
                    int _e135 = depth_2;
                    stack[_e135] = info_2.x;
                    int _e138 = depth_2;
                    depth_2 = (_e138 + 1);
                }
                continue;
            }
            uint j_end9_ = (info_2.z + info_2.w);
            j_3 = info_2.z;
            bool loop_init_4 = true;
            while(true) {
                if (!loop_init_4) {
                    uint _e224 = j_3;
                    j_3 = (_e224 + 1u);
                }
                loop_init_4 = false;
                uint _e147 = j_3;
                if ((_e147 < j_end9_)) {
                } else {
                    break;
                }
                {
                    uint _e150 = j_3;
                    vec4 _e153 = b_triangles[_e150].a;
                    vec3 corner_3 = _e153.xyz;
                    uint _e156 = j_3;
                    vec4 _e159 = b_triangles[_e156].b;
                    vec3 e1_12 = (_e159.xyz - corner_3);
                    uint _e163 = j_3;
                    vec4 _e166 = b_triangles[_e163].c;
                    vec3 e2_12 = (_e166.xyz - corner_3);
                    vec3 p = cross(way_11, e2_12);
                    float det = dot(e1_12, p);
                    if ((abs(det) < 1e-10)) {
                        continue;
                    }
                    float inverse_1 = (1.0 / det);
                    vec3 s_14 = (from_5 - corner_3);
                    float u_13 = (dot(s_14, p) * inverse_1);
                    if (((u_13 < -5e-7) || (u_13 > 1.0000005))) {
                        continue;
                    }
                    vec3 q_3 = cross(s_14, e1_12);
                    float v_15 = (dot(way_11, q_3) * inverse_1);
                    if (((v_15 < -5e-7) || ((u_13 + v_15) > 1.0000005))) {
                        continue;
                    }
                    hit_3 = (dot(e2_12, q_3) * inverse_1);
                    float _e196 = hit_3;
                    float _e199 = hit_3;
                    float _e200 = best_4;
                    float _e201 = padding_1;
                    if (!(((_e196 > 0.001) && (_e199 < (_e200 + _e201))))) {
                        continue;
                    }
                    {
                        uint _e206 = j_3;
                        float _e207 = hit_3;
                        bool _e208 = there_buf15_(_e10, _e206, u_13, v_15, _e207, limit_6, cone_6, e1_12, e2_12, way_11);
                        if (!(_e208)) {
                            continue;
                        }
                        uint _e210 = j_3;
                        float _e211 = hit_3;
                        float _e212 = padding_1;
                        float _e213 = lifted_buf12_(_e10, _e210, u_13, v_15, _e211, limit_6, _e212, cone_6, corner_3, e1_12, e2_12, way_11);
                        hit_3 = _e213;
                    }
                    float _e214 = hit_3;
                    float _e217 = hit_3;
                    float _e218 = best_4;
                    if (((_e214 > 0.001) && (_e217 < _e218))) {
                        float _e221 = hit_3;
                        best_4 = _e221;
                        if (any_) {
                            float _e222 = best_4;
                            return _e222;
                        }
                    }
                }
            }
        }
    }
    float _e226 = best_4;
    return _e226;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool seen_buf17_(S3_Screen params_1, Light l_3, Surface s_7, vec3 target) {
    vec3 from_8 = (s_7.at + (s_7.normal * 0.02));
    vec3 way_19 = (target - from_8);
    float far_2 = length(way_19);
    if ((far_2 <= 0.05)) {
        return true;
    }
    float limit_13 = (far_2 - 0.03);
    float _e25 = luma_size(l_3.settings, l_3.what.z);
    float _e28 = trace_buf16_(params_1.control.x, from_8, (way_19 / vec3(far_2)), limit_13, vec2(s_7.print, _e25), true);
    return (_e28 >= limit_13);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool usable_buf18_(uint count_3, uvec2 sizes) {
    bool local_24 = false;
    bool local_25 = false;
    {
        uint _e3 = head_of(count_3);
        if (((count_3 == 0u) || (_e3 >= sizes.x))) {
            return false;
        }
        uvec4 info_3 = b_nodes[_e3].info;
        {
            if (false) {
                local_24 = (((((info_3.x != 1095520819u) || (count_3 > 135168u)) || (info_3.y > 65536u)) || (info_3.z > 256u)) || (info_3.w > 6000000u));
            } else {
                local_24 = false;
            }
            bool _e36 = local_24;
            if (_e36) {
                return false;
            }
            if (((((true && (info_3.x != 1095520818u)) || (info_3.y == 0u)) || (info_3.y > sizes.y)) || (info_3.y > (info_3.w / 12u)))) {
                return false;
            }
            if ((info_3.z > ((info_3.w - (info_3.y * 12u)) / 4u))) {
                return false;
            }
            float low_7 = b_nodes[_e3].low.x;
            uint _e78 = info_3.w;
            if ((((info_3.w / 4u) + (((_e78 - 4u * (_e78 / 4u)) != 0u) ? 1u : 0u)) <= ((sizes.x - _e3) - 1u))) {
                bool _e92 = real(low_7);
                local_25 = _e92;
            } else {
                local_25 = false;
            }
            bool _e94 = local_25;
            return ((_e94 && (low_7 >= 0.0)) && (low_7 <= 20.0));
        }
    }
}

)"),
NEMI_COMPUTE_GLSL((R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    ivec2 pixel = ivec2(0);
    Surface s = Surface(vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool every = false;
    uint first = 0u;
    uint many = 0u;
    uint seed = 0u;
    vec3 offset = vec3(0.0);
    uint h = 0u;
    vec3 sum = vec3(0.0);
    vec3 shadowed = vec3(0.0);
    float lit = 0.0;
    float total = 0.0;
    int turn = 0;
    uint j = 0u;
    uint n = 0u;
    Aim aim = Aim(vec3(0.0), 0u);
    float share = 0.0;
    float share_1 = -1.0;
    bool local_4 = false;
    vec4 h_1 = vec4(0.0);
    float total_1 = 0.0;
    uint j_1 = 0u;
    uint n_1 = 0u;
    bool local_5 = false;
    uint seed_1 = 0u;
    vec3 sum_1 = vec3(0.0);
    uint k = 0u;
    float so_far = 0.0;
    float weight = 0.0;
    uint picked = 0u;
    vec3 c = vec3(0.0);
    uint j_2 = 0u;
    uint n_2 = 0u;
    float visible = 0.0;
    S3_Screen params_2 = b_params;
    uint i_15 = id.x;
    if ((i_15 >= params_2.limits.z)) {
        return;
    }
    uint _e8 = params_2.control.z;
    ivec2 out_ = ivec2(int((i_15 - _e8 * (i_15 / _e8))), int((i_15 / params_2.control.z)));
    vec4 nothing = vec4(0.0);
    bool _e22 = usable_buf18_(params_2.control.x, params_2.sizes.xy);
    if (!(_e22)) {
        imageStore(t_result, out_, nothing);
        return;
    }
    uint mode = ((params_2.limits.w == 0u) ? params_2.limits.y : 0u);
    pixel = out_;
    if ((mode == 1u)) {
        pixel = ivec2(min(((out_.x * 2) + int((params_2.control.y & 1u))), (int(params_2.size.x) - 1)), min(((out_.y * 2) + int(((params_2.control.y >> 1u) & 1u))), (int(params_2.size.y) - 1)));
    }
    int _e70 = pixel.x;
    int _e73 = pixel.y;
    vec2 uv_10 = ((vec2(float(_e70), float(_e73)) + vec2(0.5)) / params_2.size.xy);
    bool flipped_2 = (params_2.eye.w > 0.5);
    bool from_zero_1 = (params_2.control.w != 0u);
    float _e92 = depth_at(t_depth, uv_10, flipped_2);
    if (((_e92 >= 0.99999) || (_e92 <= 0.0))) {
        imageStore(t_result, out_, nothing);
        return;
    }
    vec4 dark = vec4(0.0, 0.0, 0.0, _e92);
    if ((params_2.limits.x == 0u)) {
        imageStore(t_result, out_, dark);
        return;
    }
    vec3 _e109 = world_at(params_2.inverse_, uv_10, _e92, from_zero_1);
    s = Surface(_e109, vec3(0.0, 1.0, 0.0), vec3(0.0), vec3(0.0), 0.0, 1.0, 0.0);
    {
        vec3 _e131 = world_at(params_2.inverse_, (uv_10 + vec2((1.0 / params_2.size.x), 0.0)), _e92, from_zero_1);
        vec3 _e133 = s.at;
        float beside = length((_e131 - _e133));
        vec3 _e144 = world_at(params_2.inverse_, (uv_10 + vec2(0.0, (1.0 / params_2.size.y))), _e92, from_zero_1);
        vec3 _e146 = s.at;
        float above = length((_e144 - _e146));
        s.print = (0.5 * max(beside, above));
        float _e154 = s.print;
        bool _e155 = real(_e154);
        if (!(_e155)) {
            imageStore(t_result, out_, nothing);
            return;
        }
    }
    {
        float _e160 = depth_at(t_own_depth, uv_10, flipped_2);
        vec2 _e161 = texture_uv(uv_10, flipped_2);
        vec4 material = textureLod(t_colours, vec2(_e161), 0.0);
        vec4 v_10_ = textureLod(t_normals, vec2(_e161), 0.0);
        float n2_2 = dot(v_10_.xyz, v_10_.xyz);
        vec3 _e176 = s.at;
        vec3 eye_1 = (params_2.eye.xyz - _e176);
        float v2_ = dot(eye_1, eye_1);
        if (!((((_e160 >= 0.99999) || (abs((_e160 - _e92)) > 0.008)) || (n2_2 < 0.25)))) {
            if (((floatBitsToUint(v_10_.x) & 2147483647u) <= 2139095039u)) {
                local_1 = ((floatBitsToUint(v_10_.y) & 2147483647u) <= 2139095039u);
            } else {
                local_1 = false;
            }
            bool _e207 = local_1;
            if (_e207) {
                local_2 = ((floatBitsToUint(v_10_.z) & 2147483647u) <= 2139095039u);
            } else {
                local_2 = false;
            }
            bool _e217 = local_2;
            if (_e217) {
                local_3 = ((floatBitsToUint(v_10_.w) & 2147483647u) <= 2139095039u);
            } else {
                local_3 = false;
            }
            bool _e227 = local_3;
            local = !(_e227);
        } else {
            local = true;
        }
        bool _e230 = local;
        if ((_e230 || (v2_ < 1e-8))) {
            imageStore(t_result, out_, dark);
            return;
        }
        s.normal = (v_10_.xyz / vec3(sqrt(n2_2)));
        s.eye = (eye_1 / vec3(sqrt(v2_)));
        s.base = clamp(material.xyz, vec3(0.0), vec3(1.0));
        s.metallic = clamp(material.w, 0.0, 1.0);
        s.rough = clamp(v_10_.w, 0.045, 1.0);
    }
    uint cells = ((params_2.dims.x * params_2.dims.y) * params_2.dims.z);
    vec3 _e270 = s.at;
    vec3 grid = floor(((_e270 - params_2.origin.xyz) / params_2.cell.xyz));
    ivec3 cell_1 = ivec3(int(grid.x), int(grid.y), int(grid.z));
    every = ((((((cell_1.x < 0) || (cell_1.y < 0)) || (cell_1.z < 0)) || (cell_1.x >= int(params_2.dims.x))) || (cell_1.y >= int(params_2.dims.y))) || (cell_1.z >= int(params_2.dims.z)));
    bool _e319 = every;
    if ((_e319 && (params_2.cell.w > 0.5))) {
        every = false;
    } else {
        bool _e326 = every;
        if (!(_e326)) {
            uint e_2 = ((uint(cell_1.x) + (params_2.dims.x * (uint(cell_1.y) + (params_2.dims.y * uint(cell_1.z))))) * 4u);
            uint _e348 = b_words[e_2];
            first = ((cells * 4u) + _e348);
            uint _e354 = b_words[(e_2 + 1u)];
            many = _e354;
            uint _e359 = b_words[(e_2 + 3u)];
            every = ((_e359 & 1u) != 0u);
        }
    }
    bool _e364 = every;
    if (_e364) {
        many = params_2.limits.x;
    }
    bool casts = (params_2.control.x != 0u);
    if ((params_2.limits.w == 0u)) {
        seed = (((i_15 + 1u) * 2654435761u) ^ ((params_2.control.y + 1u) * 2246822519u));
        uint _e387 = seed;
        if ((_e387 == 0u)) {
            seed = 1u;
        }
        vec3 _e394 = s.at;
        float far_3 = length((params_2.eye.xyz - _e394));
        if ((mode == 1u)) {
            h = (((uint(out_.x) * 73856093u) ^ (uint(out_.y) * 19349663u)) ^ 2654435769u);
            uint _e414 = h;
            if ((_e414 == 0u)) {
                h = 1u;
            }
            uint _e418 = h;
            uint _e419 = next(_e418);
            uint _e420 = next(_e419);
            float _e421 = unit(_e419);
            float _e422 = unit(_e420);
            uint _e423 = next(_e420);
            float _e424 = unit(_e423);
            offset = vec3(_e421, _e422, _e424);
        }
        bool loop_init_5 = true;
        while(true) {
            if (!loop_init_5) {
                int _e585 = turn;
                turn = (_e585 + 1);
            }
            loop_init_5 = false;
            int _e439 = turn;
            if ((_e439 < 2)) {
            } else {
                break;
            }
            {
                uint j_end12_ = many;
                j = 0u;
                bool loop_init_6 = true;
                while(true) {
                    if (!loop_init_6) {
                        uint _e552 = j;
                        j = (_e552 + 1u);
                    }
                    loop_init_6 = false;
                    uint _e444 = j;
                    if ((_e444 < j_end12_)) {
                    } else {
                        break;
                    }
                    {
                        uint _e446 = j;
                        n = _e446;
                        bool _e448 = every;
                        if (!(_e448)) {
                            uint _e451 = first;
                            uint _e452 = j;
                            uint _e455 = b_words[(_e451 + _e452)];
                            n = _e455;
                        }
                        uint _e456 = n;
                        if ((_e456 >= params_2.limits.x)) {
                            continue;
                        }
                        uint _e461 = n;
                        Light l_6 = b_lights[_e461];
                        bool shadow = (l_6.settings.z > 0.5);
                        int _e471 = turn;
                        if ((!(shadow) && ((mode == 1u) || (_e471 == 1)))) {
                            continue;
                        }
                        Surface _e476 = s;
                        vec3 _e477 = light_of(l_6, _e476);
                        if (!((max(_e477.x, max(_e477.y, _e477.z)) > 0.0))) {
                            continue;
                        }
                        float _e486 = bright(_e477);
                        if ((mode == 1u)) {
                            float _e489 = total;
                            total = (_e489 + _e486);
                        }
                        if ((shadow && casts)) {
                            int _e495 = turn;
                            if (((mode == 2u) && (_e495 == 0))) {
                                vec3 _e499 = shadowed;
                                shadowed = (_e499 + _e477);
                                continue;
                            }
                            vec3 _e502 = s.at;
                            vec3 _e504 = s.normal;
                            vec3 from_9 = (_e502 + (_e504 * 0.02));
                            vec3 _e512 = luma_point(l_6.place, l_6.way, l_6.what.z, from_9);
                            uint _e513 = seed;
                            aim = Aim(_e512, _e513);
                            if ((mode == 1u)) {
                                vec3 _e519 = offset;
                                uint _e530 = n;
                                vec3 _e540 = target_of(l_6, from_9, fract((_e519 + fract((vec3(0.5) + (vec3(0.8191725, 0.67104363, 0.5497005) * float(((params_2.control.y & 1023u) + (_e530 * 7u)))))))));
                                aim.point = _e540;
                            } else {
                            }
                            Surface _e542 = s;
                            vec3 _e544 = aim.point;
                            bool _e545 = seen_buf17_(params_2, l_6, _e542, _e544);
                            if (!(_e545)) {
                                continue;
                            }
                        }
                        float _e547 = lit;
                        lit = (_e547 + _e486);
                        vec3 _e549 = sum;
                        sum = (_e549 + _e477);
                    }
                }
                int _e554 = turn;
                float _e561 = shadowed.x;
                float _e563 = shadowed.y;
                float _e565 = shadowed.z;
                if ((((_e554 == 1) || (mode != 2u)) || !((max(_e561, max(_e563, _e565)) > 0.0)))) {
                    break;
                }
                ivec2 _e572 = pixel;
                float _e574 = half_shadow(params_2, _e572, far_3, t_half);
                share = _e574;
                float _e576 = share;
                if ((_e576 >= 0.0)) {
                    vec3 _e579 = sum;
                    vec3 _e580 = shadowed;
                    float _e581 = share;
                    sum = (_e579 + (_e580 * _e581));
                    break;
                }
            }
        }
        if ((mode == 1u)) {
            float _e591 = total;
            if ((_e591 > 0.0)) {
                float _e594 = lit;
                float _e595 = total;
                share_1 = (_e594 / _e595);
            }
            vec3 _e599 = s.at;
            vec4 c_5 = (params_2.before * vec4(_e599, 1.0));
            float _e603 = share_1;
            if ((((_e603 >= 0.0) && (params_2.before_eye.w > 0.5)) && (c_5.w > 1e-5))) {
                vec2 uv_13_ = (((c_5.xy / vec2(c_5.w)) * 0.5) + vec2(0.5));
                if (((uv_13_.x > 0.0) && (uv_13_.y > 0.0))) {
)"
R"(                    local_4 = ((((uv_13_.x >= 0.0) && (uv_13_.y >= 0.0)) && (uv_13_.x < 1.0)) && (uv_13_.y < 1.0));
                } else {
                    local_4 = false;
                }
                bool _e649 = local_4;
                if (_e649) {
                    ivec2 size_5 = ivec2(uvec2(textureSize(t_half, 0).xy));
                    vec4 _e678 = texelFetch(t_half, ivec2(min(int(((uv_13_.x * params_2.size.x) * 0.5)), (size_5.x - 1)), min(int(((uv_13_.y * params_2.size.y) * 0.5)), (size_5.y - 1))), 0);
                    h_1 = _e678;
                    vec3 _e681 = s.at;
                    float there_var = length((_e681 - params_2.before_eye.xyz));
                    float _e687 = h_1.x;
                    float _e691 = h_1.y;
                    if (((_e687 >= 0.0) && (abs((_e691 - there_var)) < ((0.02 * there_var) + 0.02)))) {
                        float _e701 = h_1.x;
                        float _e702 = share_1;
                        share_1 = mix(_e701, _e702, 0.15);
                    }
                }
            }
            float _e706 = share_1;
            imageStore(t_result, out_, vec4(_e706, far_3, 0.0, 0.0));
            return;
        }
        vec3 _e711 = sum;
        imageStore(t_result, out_, vec4(clamp(_e711, vec3(0.0), vec3(65504.0)), _e92));
        return;
    }
    uint j_end14_ = many;
    bool loop_init_7 = true;
    while(true) {
        if (!loop_init_7) {
            uint _e756 = j_1;
            j_1 = (_e756 + 1u);
        }
        loop_init_7 = false;
        uint _e723 = j_1;
        if ((_e723 < j_end14_)) {
        } else {
            break;
        }
        {
            uint _e725 = j_1;
            n_1 = _e725;
            bool _e727 = every;
            if (!(_e727)) {
                uint _e730 = first;
                uint _e731 = j_1;
                uint _e734 = b_words[(_e730 + _e731)];
                n_1 = _e734;
            }
            uint _e735 = n_1;
            if ((_e735 >= params_2.limits.x)) {
                continue;
            }
            float _e739 = total_1;
            uint _e741 = n_1;
            Light _e743 = b_lights[_e741];
            Surface _e744 = s;
            vec3 _e745 = light_of(_e743, _e744);
            float _e746 = bright(_e745);
            uint _e748 = n_1;
            float _e752 = b_lights[_e748].settings.y;
            total_1 = (_e739 + (_e746 * _e752));
        }
    }
    float _e758 = total_1;
    if (!(!((_e758 > 0.0)))) {
        float _e765 = total_1;
        bool _e766 = real(_e765);
        local_5 = !(_e766);
    } else {
        local_5 = true;
    }
    bool _e769 = local_5;
    if (_e769) {
        imageStore(t_result, out_, dark);
        return;
    }
    seed_1 = (((i_15 + 1u) * 747796405u) ^ ((params_2.control.y + 1u) * 2891336453u));
    uint _e783 = seed_1;
    if ((_e783 == 0u)) {
        seed_1 = 1u;
    }
    uint k_end15_ = params_2.limits.w;
    bool loop_init_8 = true;
    while(true) {
        if (!loop_init_8) {
            uint _e904 = k;
            k = (_e904 + 1u);
        }
        loop_init_8 = false;
        uint _e794 = k;
        if ((_e794 < k_end15_)) {
        } else {
            break;
        }
        {
            uint _e796 = seed_1;
            uint _e797 = next(_e796);
            seed_1 = _e797;
            uint _e798 = seed_1;
            float _e799 = unit(_e798);
            float _e800 = total_1;
            float wanted = (_e799 * _e800);
            so_far = 0.0;
            weight = 0.0;
            picked = 0u;
            c = vec3(0.0);
            uint j_end16_ = many;
            j_2 = 0u;
            bool loop_init_9 = true;
            while(true) {
                if (!loop_init_9) {
                    uint _e858 = j_2;
                    j_2 = (_e858 + 1u);
                }
                loop_init_9 = false;
                uint _e814 = j_2;
                if ((_e814 < j_end16_)) {
                } else {
                    break;
                }
                {
                    uint _e816 = j_2;
                    n_2 = _e816;
                    bool _e818 = every;
                    if (!(_e818)) {
                        uint _e821 = first;
                        uint _e822 = j_2;
                        uint _e825 = b_words[(_e821 + _e822)];
                        n_2 = _e825;
                    }
                    uint _e826 = n_2;
                    if ((_e826 >= params_2.limits.x)) {
                        continue;
                    }
                    uint _e831 = n_2;
                    Light _e833 = b_lights[_e831];
                    Surface _e834 = s;
                    vec3 _e835 = light_of(_e833, _e834);
                    float _e836 = bright(_e835);
                    uint _e838 = n_2;
                    float _e842 = b_lights[_e838].settings.y;
                    float w_1 = (_e836 * _e842);
                    if ((w_1 <= 0.0)) {
                        continue;
                    }
                    float _e846 = so_far;
                    so_far = (_e846 + w_1);
                    float _e848 = so_far;
                    uint _e850 = j_2;
                    uint _e851 = many;
                    if (((wanted < _e848) || (_e850 == (_e851 - 1u)))) {
                        weight = w_1;
                        uint _e856 = n_2;
                        picked = _e856;
                        c = _e835;
                        break;
                    }
                }
            }
            float _e860 = weight;
            if ((_e860 <= 0.0)) {
                continue;
            }
            uint _e864 = picked;
            Light l_7 = b_lights[_e864];
            visible = -1.0;
            float _e870 = visible;
            if ((_e870 < 0.0)) {
                visible = 1.0;
                if (((l_7.settings.z > 0.5) && casts)) {
                    vec3 _e880 = s.at;
                    vec3 _e882 = s.normal;
                    uint _e886 = seed_1;
                    Aim _e887 = random_target(l_7, (_e880 + (_e882 * 0.02)), _e886);
                    seed_1 = _e887.seed;
                    Surface _e889 = s;
                    bool _e891 = seen_buf17_(params_2, l_7, _e889, _e887.point);
                    if (!(_e891)) {
                        visible = 0.0;
                    }
                }
            }
            vec3 _e894 = sum_1;
            vec3 _e895 = c;
            float _e896 = total_1;
            float _e897 = weight;
            float _e899 = visible;
            sum_1 = (_e894 + (_e895 * ((_e896 / _e897) * _e899)));
        }
    }
    vec3 _e907 = sum_1;
    imageStore(t_result, out_, vec4(clamp((_e907 / vec3(float(params_2.limits.w))), vec3(0.0), vec3(65504.0)), _e92));
    return;
}

)")),
NEMI_COMPUTE_GLSL(R"(bool usable_buf18_(uint count_3, uvec2 sizes) {
    bool local_24 = false;
    bool local_25 = false;
    {
        if (((count_3 == 0u) || (count_3 >= sizes.x))) {
            return false;
        }
        uint _e12 = b_nodes[count_3].info.x;
        if ((_e12 != 2147483648u)) {
            return false;
        }
    }
    {
        uint _e16 = head_of(count_3);
        if (((count_3 == 0u) || (_e16 >= sizes.x))) {
            return false;
        }
        uvec4 info_3 = b_nodes[_e16].info;
        {
            if (false) {
                local_24 = (((((info_3.x != 1095520819u) || (count_3 > 135168u)) || (info_3.y > 65536u)) || (info_3.z > 256u)) || (info_3.w > 6000000u));
            } else {
                local_24 = false;
            }
            bool _e49 = local_24;
            if (_e49) {
                return false;
            }
            if (((((true && (info_3.x != 1095520818u)) || (info_3.y == 0u)) || (info_3.y > sizes.y)) || (info_3.y > (info_3.w / 12u)))) {
                return false;
            }
            if ((info_3.z > ((info_3.w - (info_3.y * 12u)) / 4u))) {
                return false;
            }
            float low_7 = b_nodes[_e16].low.x;
            uint _e91 = info_3.w;
            if ((((info_3.w / 4u) + (((_e91 - 4u * (_e91 / 4u)) != 0u) ? 1u : 0u)) <= ((sizes.x - _e16) - 1u))) {
                bool _e105 = real(low_7);
                local_25 = _e105;
            } else {
                local_25 = false;
            }
            bool _e107 = local_25;
            return ((_e107 && (low_7 >= 0.0)) && (low_7 <= 20.0));
        }
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S2_Node {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct Light {
    vec4 place;
    vec4 colour;
    vec4 way;
    vec4 settings;
    uvec4 what;
};
struct Surface {
    vec3 at;
    vec3 normal;
    vec3 eye;
    vec3 base;
    float metallic;
    float rough;
    float print;
};
struct S2_Heights {
    uint encoding;
    uint wide;
    uint high;
    uint data;
    uint mode;
    uint seed;
    vec2 metric;
    float bound;
    float cell;
    float small;
    float large;
    float grain;
    float aspect;
    float density;
    bool ok;
};
struct S2_Raised {
    float raised;
    float most;
    bool grains;
    bool on_heights;
    S2_Heights d;
    ivec2 key;
    vec2 lattice;
    vec2 uv;
    vec2 across;
    vec2 along;
    vec3 way;
    float print;
    float fade;
    float farthest;
};
struct S2_Ground {
    uint cells;
    uint side;
    uint spacing;
    uint used;
    uint slots;
    uint phases;
    uint flags;
    uint detail;
    ivec2 first;
    ivec2 shown;
    vec2 phase;
    float strength;
    float padding;
    bool ok;
};
struct S2_Slot {
    S2_Heights d;
    uint flags;
    uint index;
    uint levels;
    uint level_count;
    uint detail;
    vec2 slope;
    vec2 grain_phase;
    ivec2 grain_key;
    float frequency;
    float amplitude;
    float bound;
    float slope_metres;
    float blend_slope;
    float level;
    vec4 rows;
    vec2 phase;
    uvec2 patch_;
    bool ok;
};
struct S2_Axes {
    vec3 u;
    vec3 v;
    bool ok;
};
struct S2_Meeting {
    vec3 way;
    vec2 uv;
    bool ok;
};
struct S2_Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
    vec4 albedo;
};
struct S3_Screen {
    mat4x4 inverse_;
    vec4 eye;
    vec4 size;
    vec4 origin;
    vec4 cell;
    uvec4 dims;
    uvec4 limits;
    uvec4 control;
    mat4x4 before;
    vec4 before_eye;
    uvec4 sizes;
};
struct Aim {
    vec3 point;
    uint seed;
};
layout(binding = 0,rgba16f) writeonly uniform highp image2D t_result;

)"),
NEMI_COMPUTE_GLSL(R"(vec3 world_at(mat4x4 inverse_, vec2 uv_2, float depth_1, bool from_zero) {
    vec4 h_8 = (inverse_ * vec4(((uv_2 * 2.0) - vec2(1.0)), (from_zero ? depth_1 : ((depth_1 * 2.0) - 1.0)), 1.0));
    return ((h_8.xyz / vec3(max(abs(h_8.w), 1e-8))) * ((h_8.w < 0.0) ? -1.0 : 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 luma_arriving(vec4 place_1, vec4 colour, vec4 way_1, vec4 settings_1, uint kind_2, vec3 at, vec3 normal) {
    float angular = 1.0;
    vec3 _e7 = luma_point(place_1, way_1, kind_2, at);
    vec3 to = (_e7 - at);
    float square = dot(to, to);
    float reach = place_1.w;
    if ((((square <= 0.0001) || (square >= (reach * reach))) || (colour.w <= 0.0))) {
        return vec3(0.0);
    }
    vec3 l_4 = (to / vec3(sqrt(square)));
    float _e25 = luma_size(settings_1, kind_2);
    float d2_ = max(square, (_e25 * _e25));
    float facing = max(0.0, dot(normal, l_4));
    if ((facing == 0.0)) {
        return vec3(0.0);
    }
    if ((kind_2 == 1u)) {
        float cone_14 = dot(way_1.xyz, -(l_4));
        if ((cone_14 <= way_1.w)) {
            return vec3(0.0);
        }
        if ((settings_1.x > way_1.w)) {
            angular = clamp(((cone_14 - way_1.w) / (settings_1.x - way_1.w)), 0.0, 1.0);
        }
    }
    float left = (1.0 - (d2_ / (reach * reach)));
    float _e65 = angular;
    return (colour.xyz * (((colour.w * facing) * _e65) * ((left * left) / (1.0 + d2_))));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 luma_reflected(vec4 place_2, vec4 colour_1, vec4 way_2, vec4 settings_2, uint kind_3, vec3 at_1, vec3 normal_1, vec3 eye, vec3 base, float metallic, float rough) {
    vec3 _e11 = luma_arriving(place_2, colour_1, way_2, settings_2, kind_3, at_1, normal_1);
    if ((((_e11.x <= 0.0) && (_e11.y <= 0.0)) && (_e11.z <= 0.0))) {
        return vec3(0.0);
    }
    vec3 _e25 = luma_point(place_2, way_2, kind_3, at_1);
    vec3 to_1 = (_e25 - at_1);
    float square_1 = dot(to_1, to_1);
    if ((square_1 <= 0.0001)) {
        return vec3(0.0);
    }
    vec3 l_5 = (to_1 / vec3(sqrt(square_1)));
    float ndl = max(dot(normal_1, l_5), 0.0);
    float ndv = max(dot(normal_1, eye), 0.0);
    if (((ndl <= 1e-5) || (ndv <= 1e-5))) {
        return vec3(0.0);
    }
    vec3 middle = (eye + l_5);
    float middle_square = dot(middle, middle);
    if ((middle_square <= 1e-8)) {
        return vec3(0.0);
    }
    vec3 h_9 = (middle / vec3(sqrt(middle_square)));
    float ndh = max(dot(normal_1, h_9), 0.0);
    float vdh = max(dot(eye, h_9), 0.0);
    float narrow = max(0.045, rough);
    float _e65 = luma_size(settings_2, kind_3);
    float alpha_2 = clamp((narrow + ((_e65 / sqrt(square_1)) * 0.5)), 0.045, 1.0);
    float energy = ((narrow * narrow) / (alpha_2 * alpha_2));
    float a2_ = (((alpha_2 * alpha_2) * alpha_2) * alpha_2);
    float d_9 = (((ndh * ndh) * (a2_ - 1.0)) + 1.0);
    float k_4 = (((alpha_2 + 1.0) * (alpha_2 + 1.0)) * 0.125);
    float shadowing = ((ndl / ((ndl * (1.0 - k_4)) + k_4)) * (ndv / ((ndv * (1.0 - k_4)) + k_4)));
    vec3 f0_ = mix(vec3(0.04), base, metallic);
    vec3 f = (f0_ + ((vec3(1.0) - f0_) * pow(max((1.0 - vdh), 0.0), 5.0)));
    vec3 diffuse = (((base * (1.0 - metallic)) * (vec3(1.0) - f)) * 0.31830987);
    return (_e11 * (diffuse + (f * ((((energy * a2_) / ((3.1415927 * d_9) * d_9)) * shadowing) / max(((4.0 * ndl) * ndv), 1e-5)))));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 target_of(Light l_1, vec3 from_1, vec3 u) {
    vec3 c_2 = vec3(0.0);
    vec3 _e7 = luma_point(l_1.place, l_1.way, l_1.what.z, from_1);
    c_2 = _e7;
    if ((l_1.what.z == 3u)) {
        c_2 = (l_1.place.xyz + (l_1.way.xyz * (((u.x * 2.0) - 1.0) * l_1.way.w)));
    }
    float _e30 = luma_size(l_1.settings, l_1.what.z);
    if ((_e30 > 0.0)) {
        float z_2 = ((u.y * 2.0) - 1.0);
        float a_4 = (u.z * 6.2831855);
        float r_1 = (sqrt(max(0.0, (1.0 - (z_2 * z_2)))) * _e30);
        vec3 _e48 = c_2;
        c_2 = (_e48 + vec3((r_1 * cos(a_4)), (z_2 * _e30), (r_1 * sin(a_4))));
    }
    vec3 _e56 = c_2;
    return _e56;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool crosses(vec3 from_2, vec3 way_3, vec3 low, vec3 high, float far) {
    float entry = 0.0;
    float leave = 0.0;
    int axis = 0;
    bool local_6 = false;
    if ((((low.x > high.x) || (low.y > high.y)) || (low.z > high.z))) {
        return false;
    }
    leave = far;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e63 = axis;
            axis = (_e63 + 1);
        }
        loop_init = false;
        int _e23 = axis;
        if ((_e23 < 3)) {
        } else {
            break;
        }
        {
            int _e25 = axis;
            float q = from_2[_e25];
            int _e27 = axis;
            float v_16 = way_3[_e27];
            if ((abs(v_16) < 1e-10)) {
                int _e32 = axis;
                if (!((q < low[_e32]))) {
                    int _e38 = axis;
                    local_6 = (q > high[_e38]);
                } else {
                    local_6 = true;
                }
                bool _e42 = local_6;
                if (_e42) {
                    return false;
                }
                continue;
            }
            int _e44 = axis;
            float a_5 = ((low[_e44] - q) / v_16);
            int _e48 = axis;
            float b_7 = ((high[_e48] - q) / v_16);
            float _e52 = entry;
            entry = max(_e52, min(a_5, b_7));
            float _e55 = leave;
            leave = min(_e55, max(a_5, b_7));
            float _e58 = entry;
            float _e59 = leave;
            if ((_e58 > _e59)) {
                return false;
            }
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(int wrapped(int i, int n_3, bool repeats) {
    if (!(repeats)) {
        return min(max(i, 0), (n_3 - 1));
    }
    int m_1 = (i - n_3 * (i / n_3));
    return ((m_1 < 0) ? (m_1 + n_3) : m_1);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool far_cell(ivec2 c_3) {
    return ((((c_3.x < -100000001) || (c_3.y < -100000001)) || (c_3.x > 100000001)) || (c_3.y > 100000001));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool real2_(vec2 v_1) {
    bool local_9 = false;
    bool _e2 = real(v_1.x);
    if (_e2) {
        bool _e6 = real(v_1.y);
        local_9 = _e6;
    } else {
        local_9 = false;
    }
    bool _e8 = local_9;
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool right_metric(vec2 m) {
    bool _e1 = real2_(m);
    return ((((_e1 && (m.x >= 1e-5)) && (m.y >= 1e-5)) && (m.x <= 10000.0)) && (m.y <= 10000.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool real4_(vec4 v_3) {
    bool local_10 = false;
    bool _e2 = real2_(v_3.xy);
    if (_e2) {
        bool _e6 = real2_(v_3.zw);
        local_10 = _e6;
    } else {
        local_10 = false;
    }
    bool _e8 = local_10;
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool right_grains(S2_Heights d) {
    bool local_11 = false;
    bool _e6 = real4_(vec4(d.cell, d.small, d.large, d.grain));
    if (_e6) {
        bool _e12 = real2_(vec2(d.aspect, d.density));
        local_11 = _e12;
    } else {
        local_11 = false;
    }
    bool _e14 = local_11;
    return ((((((((((_e14 && (d.cell >= 1e-6)) && (d.cell <= 1000.0)) && (d.small > 0.0)) && (d.large >= d.small)) && (d.large <= d.cell)) && (d.grain > 0.0)) && (d.aspect > 0.0)) && (d.aspect <= 1.0)) && (d.density > 0.0)) && (d.density <= 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 turned(vec4 rows, vec2 p) {
    return vec2(dot(rows.xy, p), dot(rows.zw, p));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool detailed(S2_Slot s_2, vec2 p_1, float print, float travel) {
    bool local_12 = false;
    vec2 _e6 = turned(s_2.rows, p_1);
    vec2 uv_12 = (s_2.phase + _e6);
    bool _e8 = real2_(uv_12);
    if (_e8) {
        float _e11 = largest(uv_12);
        local_12 = ((_e11 + (travel * s_2.frequency)) < 1024.0);
    } else {
        local_12 = false;
    }
    bool _e18 = local_12;
    return (_e18 && ((print * s_2.frequency) <= 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool margin(vec2 part, float metres, float spacing) {
    float m_2 = (metres / spacing);
    return (((((m_2 < 0.5) && (part.x > m_2)) && (part.y > m_2)) && (part.x < (1.0 - m_2))) && (part.y < (1.0 - m_2)));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 quarter(vec2 uv_3, uint turn_1) {
    if ((turn_1 == 1u)) {
        return vec2(-(uv_3.y), uv_3.x);
    }
    if ((turn_1 == 2u)) {
        return -(uv_3);
    }
    if ((turn_1 == 3u)) {
        return vec2(uv_3.y, -(uv_3.x));
    }
    return uv_3;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Axes axes(vec3 e1_1, vec3 e2_1, vec2 du_1, vec2 dv_1, vec3 normal_2) {
    bool local_13 = false;
    S2_Axes none = S2_Axes(vec3(0.0), vec3(0.0), false);
    float area = ((du_1.x * dv_1.y) - (du_1.y * dv_1.x));
    bool _e18 = real(area);
    if ((!(_e18) || (abs(area) < (max((length(du_1) * length(dv_1)), 1e-30) * 0.0001)))) {
        return none;
    }
    vec3 across = (((e1_1 * dv_1.y) - (e2_1 * du_1.y)) / vec3(area));
    vec3 along = (((e2_1 * du_1.x) - (e1_1 * dv_1.x)) / vec3(area));
    bool _e44 = real3_(across);
    if (!(!(_e44))) {
        bool _e49 = real3_(along);
        local_13 = !(_e49);
    } else {
        local_13 = true;
    }
    bool _e52 = local_13;
    if ((((_e52 || (abs((dot(across, across) - 1.0)) > 0.02)) || (abs((dot(along, along) - 1.0)) > 0.02)) || (abs(dot(across, along)) > 0.02))) {
        return none;
    }
    vec3 u_14 = normalize(across);
    vec3 v_17 = normalize((along - (u_14 * dot(u_14, along))));
    if ((abs(dot(normalize(cross(u_14, v_17)), normal_2)) < 0.995)) {
        return none;
    }
    return S2_Axes(u_14, v_17, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool taken(float r, float start, float step_, float farthest) {
    if (!(((r >= -1e-5) && (r <= 1.00001)))) {
        return false;
    }
    float t_2 = (start + (clamp(r, 0.0, 1.0) * step_));
    return ((t_2 > 0.0) && (t_2 < farthest));
}

)"),
NEMI_COMPUTE_GLSL(R"(float last_root(float a_1, float b, float c_4, float start_1, float step_1, float farthest_1) {
    float best_1 = -1.0;
    float scale_10 = max(abs(a_1), max(abs(b), abs(c_4)));
    if (!((scale_10 > 0.0))) {
        return -1.0;
    }
    float x_9 = (a_1 / scale_10);
    float y_6 = (b / scale_10);
    float z_3 = (c_4 / scale_10);
    if ((abs(x_9) <= 1e-7)) {
        if ((abs(y_6) <= 1e-7)) {
            return -1.0;
        }
        bool _e32 = taken((-(z_3) / y_6), start_1, step_1, farthest_1);
        return (_e32 ? clamp((-(z_3) / y_6), 0.0, 1.0) : -1.0);
    }
    float inner = ((y_6 * y_6) - ((4.0 * x_9) * z_3));
    if ((inner < 0.0)) {
        return -1.0;
    }
    float s_25 = sqrt(inner);
    float q_1 = (-0.5 * (y_6 + ((y_6 < 0.0) ? -(s_25) : s_25)));
    float first_3 = ((q_1 == 0.0) ? (-(y_6) / (2.0 * x_9)) : (q_1 / x_9));
    float second = ((q_1 == 0.0) ? first_3 : (z_3 / q_1));
    bool _e65 = taken(first_3, start_1, step_1, farthest_1);
    if (_e65) {
        best_1 = clamp(first_3, 0.0, 1.0);
    }
    bool _e69 = taken(second, start_1, step_1, farthest_1);
    if (_e69) {
        float _e70 = best_1;
        best_1 = max(_e70, clamp(second, 0.0, 1.0));
    }
    float _e75 = best_1;
    return _e75;
}

)"),
NEMI_COMPUTE_GLSL(R"(float half_shadow(S3_Screen params, ivec2 at_2, float far_1, highp sampler2D half_) {
    float sum_2 = 0.0;
    float weight_1 = 0.0;
    int k_1 = 0;
    ivec2 size_1 = ivec2(uvec2(textureSize(half_, 0).xy));
    vec2 h_10 = ((vec2(float(at_2.x), float(at_2.y)) - vec2(float((params.control.y & 1u)), float(((params.control.y >> 1u) & 1u)))) * 0.5);
    vec2 low_5 = floor(h_10);
    vec2 f_1 = (h_10 - low_5);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e110 = k_1;
            k_1 = (_e110 + 1);
        }
        loop_init_1 = false;
        int _e36 = k_1;
        if ((_e36 < 16)) {
        } else {
            break;
        }
        {
            int _e38 = k_1;
            int _e43 = k_1;
            ivec2 o = ivec2(((_e38 - 4 * (_e38 / 4)) - 1), ((_e43 / 4) - 1));
            vec4 s_26 = texelFetch(half_, ivec2(min(max((int(low_5.x) + o.x), 0), (size_1.x - 1)), min(max((int(low_5.y) + o.y), 0), (size_1.y - 1))), 0);
            float w_2 = ((max(0.0, (1.5 - abs((float(o.x) - f_1.x)))) * max(0.0, (1.5 - abs((float(o.y) - f_1.y))))) + 0.001);
            if (((s_26.x >= 0.0) && (abs((s_26.y - far_1)) < ((0.02 * far_1) + 0.02)))) {
                float _e103 = sum_2;
                sum_2 = (_e103 + (s_26.x * w_2));
                float _e107 = weight_1;
                weight_1 = (_e107 + w_2);
            }
        }
    }
    float _e112 = weight_1;
    if ((_e112 > 0.05)) {
        float _e115 = sum_2;
        float _e116 = weight_1;
        return (_e115 / _e116);
    }
    return -1.0;
}

)"),
NEMI_COMPUTE_GLSL(R"(Aim random_target(Light l_2, vec3 from_4, uint seed_5) {
    uint s_3 = 0u;
    vec3 u_1 = vec3(0.0);
    s_3 = seed_5;
    if ((l_2.what.z == 3u)) {
        uint _e11 = s_3;
        uint _e12 = next(_e11);
        s_3 = _e12;
        uint _e14 = s_3;
        float _e15 = unit(_e14);
        u_1.x = _e15;
    }
    float _e19 = luma_size(l_2.settings, l_2.what.z);
    if ((_e19 > 0.0)) {
        uint _e22 = s_3;
        uint _e23 = next(_e22);
        s_3 = _e23;
        uint _e25 = s_3;
        float _e26 = unit(_e25);
        u_1.y = _e26;
        uint _e27 = s_3;
        uint _e28 = next(_e27);
        s_3 = _e28;
        uint _e30 = s_3;
        float _e31 = unit(_e30);
        u_1.z = _e31;
    }
    vec3 _e32 = u_1;
    vec3 _e33 = target_of(l_2, from_4, _e32);
    uint _e34 = s_3;
    return Aim(_e33, _e34);
}

)"),
NEMI_COMPUTE_GLSL(R"(float height_buf2_(uint head_2, S2_Heights d_1, int x_3, int y) {
    int _e7 = wrapped(y, int(d_1.high), true);
    int _e14 = wrapped(x_3, int(d_1.wide), true);
    uint i_17 = (((uint(_e7) * d_1.wide) + uint(_e14)) * (d_1.encoding + 1u));
    uint _e22 = byte_of_buf1_(head_2, d_1.data, i_17);
    if ((d_1.encoding == 0u)) {
        return clamp(((((float(_e22) * 0.003921569) * 2.0) - 1.0) * d_1.bound), -(d_1.bound), d_1.bound);
    }
    uint _e44 = byte_of_buf1_(head_2, d_1.data, (i_17 + 1u));
    int code = (int(((_e22 << 8u) | _e44)) - 32768);
    return clamp((float(min(max(code, -32767), 32767)) * (d_1.bound / 32767.0)), -(d_1.bound), d_1.bound);
}

)"),
NEMI_COMPUTE_GLSL(R"(float smooth_height_buf3_(uint head_3, S2_Heights d_2, vec2 uv_4) {
    vec2 place_3 = ((fract(uv_4) * vec2(float(d_2.wide), float(d_2.high))) - vec2(0.5));
    vec2 low_6 = floor(place_3);
    vec2 f_2 = (place_3 - low_6);
    int x_10 = int(low_6.x);
    int y_7 = int(low_6.y);
    float _e19 = height_buf2_(head_3, d_2, x_10, y_7);
    float _e22 = height_buf2_(head_3, d_2, (x_10 + 1), y_7);
    float upper = mix(_e19, _e22, f_2.x);
    float _e27 = height_buf2_(head_3, d_2, x_10, (y_7 + 1));
    float _e32 = height_buf2_(head_3, d_2, (x_10 + 1), (y_7 + 1));
    return mix(upper, mix(_e27, _e32, f_2.x), f_2.y);
}

)"),
NEMI_COMPUTE_GLSL(R"(float with_grains_buf4_(uint head_4, S2_Raised s_4) {
    bool local_14 = false;
    ivec2 low_1 = ivec2(-1, -1);
    ivec2 wide = ivec2(3, 3);
    bool local_15 = false;
    float best_2 = 0.0;
    int i_3 = 0;
    bool local_16 = false;
    float z = 0.0;
    float h_2 = 0.0;
    bool local_17 = false;
    S2_Heights d_10 = s_4.d;
    float ground = s_4.raised;
    bool _e5 = real2_(s_4.lattice);
    if (!(!(_e5))) {
        float _e11 = largest(s_4.lattice);
        local_14 = (_e11 >= 1048576.0);
    } else {
        local_14 = true;
    }
    bool _e15 = local_14;
    if (_e15) {
        return ground;
    }
    float _e20 = largest(s_4.lattice);
    float print_5 = max(max((s_4.print / d_10.cell), (_e20 * 2.3841858e-7)), 1e-8);
    float tall = ((d_10.grain / d_10.cell) * smoothstep(2.0, 8.0, ((d_10.large / d_10.cell) / print_5)));
    if (!((tall > 1e-6))) {
        return ground;
    }
    vec2 corner_4 = floor(s_4.lattice);
    vec2 part_3 = (s_4.lattice - corner_4);
    float total_2 = (d_10.bound / d_10.cell);
    float farthest_6 = (s_4.farthest / d_10.cell);
    if (s_4.on_heights) {
        vec2 sweep = (s_4.way.xy * min(farthest_6, (min(total_2, ((total_2 * s_4.fade) + tall)) / s_4.way.z)));
        bool _e70 = real2_(sweep);
        if (!(!(_e70))) {
            float _e75 = largest(sweep);
            local_15 = (_e75 > 64.0);
        } else {
            local_15 = true;
        }
        bool _e79 = local_15;
        if (_e79) {
            return ground;
        }
        low_1 = ivec2(int(floor((min(part_3.x, (part_3.x + sweep.x)) - 0.5))), int(floor((min(part_3.y, (part_3.y + sweep.y)) - 0.5))));
        int _e109 = low_1.x;
        int _e123 = low_1.y;
        wide = ivec2(((int(floor((max(part_3.x, (part_3.x + sweep.x)) + 0.5))) - _e109) + 1), ((int(floor((max(part_3.y, (part_3.y + sweep.y)) + 0.5))) - _e123) + 1));
        int _e129 = wide.x;
        int _e133 = wide.y;
        int _e138 = wide.x;
        int _e140 = wide.y;
        if ((((_e129 <= 0) || (_e133 <= 0)) || ((_e138 * _e140) > 64))) {
            return ground;
        }
    }
    best_2 = (ground / d_10.cell);
    int _e149 = wide.x;
    int _e151 = wide.y;
    int i_end3_ = (_e149 * _e151);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e363 = i_3;
            i_3 = (_e363 + 1);
        }
        loop_init_2 = false;
        int _e155 = i_3;
        if ((_e155 < i_end3_)) {
        } else {
            break;
        }
        {
            int _e158 = low_1.x;
            int _e159 = i_3;
            int _e161 = wide.x;
            int x_11 = (_e158 + (_e159 - _e161 * (_e159 / _e161)));
            int _e165 = low_1.y;
            int _e166 = i_3;
            int _e168 = wide.x;
            int y_8 = (_e165 + (_e166 / _e168));
            ivec2 key = ivec2(((s_4.key.x + int(corner_4.x)) + x_11), ((s_4.key.y + int(corner_4.y)) + y_8));
            if ((d_10.density < 1.0)) {
                float _e191 = random(d_10.seed, key, 0u);
                local_16 = (_e191 >= d_10.density);
            } else {
                local_16 = false;
            }
            bool _e195 = local_16;
            if (_e195) {
                continue;
            }
            float _e203 = random(d_10.seed, key, 1u);
            float _e206 = random(d_10.seed, key, 2u);
            vec2 centre = ((vec2(float(x_11), float(y_8)) + (vec2(0.35) + (vec2(_e203, _e206) * 0.3))) - part_3);
            z = 0.0;
            h_2 = tall;
            if (s_4.on_heights) {
                if ((s_4.fade > 0.0)) {
                    vec2 at_9 = (s_4.uv + (((s_4.across * centre.x) + (s_4.along * centre.y)) * d_10.cell));
                    bool _e231 = real2_(at_9);
                    if (!(!(_e231))) {
                        float _e242 = largest((at_9 * vec2(float(d_10.wide), float(d_10.high))));
                        local_17 = (_e242 >= 1048576.0);
                    } else {
                        local_17 = true;
                    }
                    bool _e246 = local_17;
                    if (_e246) {
                        return ground;
                    }
                    float _e247 = smooth_height_buf3_(head_4, d_10, at_9);
                    bool _e248 = real(_e247);
                    if ((!(_e248) || (abs(_e247) > (d_10.bound * 1.000001)))) {
                        return ground;
                    }
                    z = clamp(((_e247 / d_10.cell) * s_4.fade), -(total_2), total_2);
                }
                float _e262 = z;
                h_2 = min(tall, (total_2 - _e262));
            }
            float _e265 = h_2;
            float _e268 = z;
            float _e269 = h_2;
            if (((_e265 <= 1e-6) || ((_e268 + _e269) <= 0.0))) {
                continue;
            }
            float _e280 = random(d_10.seed, key, 3u);
            float ru = ((0.5 * (d_10.small + ((d_10.large - d_10.small) * _e280))) / d_10.cell);
            float _e293 = random(d_10.seed, key, 4u);
            float rv = (ru * (d_10.aspect + ((1.0 - d_10.aspect) * _e293)));
            if (((ru <= 1e-6) || (rv <= 1e-6))) {
                continue;
            }
            float _e302 = z;
            float start_4 = (_e302 / s_4.way.z);
            if ((start_4 >= farthest_6)) {
                continue;
            }
            vec3 q_2 = vec3((((s_4.way.xy * start_4) - centre) / vec2(ru, rv)), 0.0);
            float _e316 = h_2;
            vec3 e = (s_4.way / vec3(ru, rv, _e316));
            float a_6 = dot(e, e);
            float b_8 = dot(q_2, e);
            float inner_1 = ((b_8 * b_8) - (a_6 * (dot(q_2, q_2) - 1.0)));
            bool _e327 = real(inner_1);
            if ((!(_e327) || !(((inner_1 >= 0.0) && (a_6 > 0.0))))) {
                continue;
            }
            float more = ((sqrt(inner_1) - b_8) / a_6);
            float t_3 = (start_4 + more);
            bool _e340 = real(t_3);
            float _e342 = best_2;
            if ((((!(_e340) || (t_3 <= _e342)) || (t_3 >= farthest_6)) || ((q_2.z + (e.z * more)) < 0.0))) {
                continue;
            }
            if ((s_4.on_heights && ((t_3 * s_4.way.z) > (total_2 * 1.000001)))) {
                continue;
            }
            best_2 = t_3;
        }
    }
    float _e365 = best_2;
    return (_e365 * d_10.cell);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Meeting meeting_buf7_(uint head_7, uint at_3, float u_2, float v_4, vec2 scale, vec3 e1_2, vec3 e2_2, vec3 way_5) {
    S2_Meeting none_1 = S2_Meeting(vec3(0.0), vec2(0.0), false);
    vec2 _e16 = pair_buf6_(head_7, (at_3 + 1u));
    vec2 _e19 = pair_buf6_(head_7, (at_3 + 3u));
    vec2 _e22 = pair_buf6_(head_7, (at_3 + 5u));
    vec3 face = cross(e1_2, e2_2);
    float n2_1 = dot(face, face);
    bool _e25 = real(n2_1);
    if ((!(_e25) || !((n2_1 > 1e-20)))) {
        return none_1;
    }
    vec3 normal_3 = (face / vec3(sqrt(n2_1)));
    S2_Axes _e38 = axes(e1_2, e2_2, ((_e19 - _e16) * scale), ((_e22 - _e16) * scale), normal_3);
    if (!(_e38.ok)) {
        return none_1;
    }
    vec3 back = vec3(dot(-(way_5), _e38.u), dot(-(way_5), _e38.v), dot(-(way_5), normal_3));
    bool _e50 = real3_(back);
    if (((!(_e50) || (back.z < 0.6)) || (abs((dot(back, back) - 1.0)) > 0.001))) {
        return none_1;
    }
    return S2_Meeting(back, (((_e16 * ((1.0 - u_2) - v_4)) + (_e19 * u_2)) + (_e22 * v_4)), true);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Raised over_plane_buf8_(uint head_8, uint triangle, float u_3, float v_5, float base_2, float limit_2, vec2 cone_2, vec3 e1_3, vec3 e2_3, vec3 way_6) {
    S2_Raised s_5 = S2_Raised(0.0, 0.0, false, false, S2_Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), ivec2(0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    S2_Raised _e10 = flat_();
    s_5 = _e10;
    uint at_10 = (triangle * 12u);
    uint _e18 = b_nodes[head_8].info.y;
    if ((triangle >= _e18)) {
        S2_Raised _e20 = s_5;
        return _e20;
    }
    S2_Meeting _e23 = meeting_buf7_(head_8, at_10, u_3, v_5, vec2(1.0), e1_3, e2_3, way_6);
    if (!(_e23.ok)) {
        S2_Raised _e26 = s_5;
        return _e26;
    }
    uint _e29 = word_buf0_(head_8, (at_10 + 7u));
    uint _e32 = word_buf0_(head_8, _e29);
    s_5.d.seed = _e32;
    float _e37 = number_buf5_(head_8, (_e29 + 1u));
    s_5.d.cell = _e37;
    float _e42 = number_buf5_(head_8, (_e29 + 2u));
    s_5.d.small = _e42;
    float _e47 = number_buf5_(head_8, (_e29 + 3u));
    s_5.d.large = _e47;
    float _e52 = number_buf5_(head_8, (_e29 + 4u));
    s_5.d.grain = _e52;
    float _e57 = number_buf5_(head_8, (_e29 + 5u));
    s_5.d.aspect = _e57;
    float _e62 = number_buf5_(head_8, (_e29 + 6u));
    s_5.d.density = _e62;
    float _e67 = s_5.d.cell;
    s_5.lattice = (_e23.uv / vec2(_e67));
    s_5.way = _e23.way;
    float _e73 = wide_at(cone_2, base_2, limit_2);
    s_5.print = ((2.0 * _e73) / _e23.way.z);
    s_5.farthest = (base_2 - 0.001);
    s_5.grains = true;
    S2_Raised _e84 = s_5;
    return _e84;
}

)"),
NEMI_COMPUTE_GLSL(R"(float out_of_heights_buf9_(uint head_9, S2_Heights d_3, vec2 uv_5, vec3 way_7, float fade, float farthest_2) {
    bool local_18 = false;
    int x_4 = 0;
    int y_1 = 0;
    float start_2 = 0.0;
    float best_3 = 0.0;
    int i_6 = 0;
    if (!((fade > 0.0))) {
        return 0.0;
    }
    vec2 size_2 = vec2(float(d_3.wide), float(d_3.high));
    vec2 speed = ((size_2 / d_3.metric) * way_7.xy);
    vec2 from_7 = ((fract(uv_5) * size_2) - vec2(0.5));
    float limit_14 = min(((d_3.bound * fade) / way_7.z), farthest_2);
    if (!(!((limit_14 > 0.0)))) {
        bool _e35 = real2_(speed);
        local_18 = !(_e35);
    } else {
        local_18 = true;
    }
    bool _e38 = local_18;
    if (_e38) {
        return -1.0;
    }
    x_4 = int(floor(from_7.x));
    y_1 = int(floor(from_7.y));
    int _e52 = x_4;
    if (((speed.x < 0.0) && (from_7.x == float(_e52)))) {
        int _e56 = x_4;
        x_4 = (_e56 - 1);
    }
    int _e63 = y_1;
    if (((speed.y < 0.0) && (from_7.y == float(_e63)))) {
        int _e67 = y_1;
        y_1 = (_e67 - 1);
    }
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e230 = i_6;
            i_6 = (_e230 + 1);
        }
        loop_init_3 = false;
        int _e77 = i_6;
        if ((_e77 < 64)) {
        } else {
            break;
        }
        {
            int _e79 = x_4;
            float tx = ((speed.x == 0.0) ? limit_14 : ((float((_e79 + ((speed.x > 0.0) ? 1 : 0))) - from_7.x) / speed.x));
            int _e96 = y_1;
            float ty = ((speed.y == 0.0) ? limit_14 : ((float((_e96 + ((speed.y > 0.0) ? 1 : 0))) - from_7.y) / speed.y));
            float end = min(limit_14, min(tx, ty));
            bool _e115 = real(end);
            float _e117 = start_2;
            if ((!(_e115) || (end < _e117))) {
                return -1.0;
            }
            int _e121 = x_4;
            int _e122 = y_1;
            float _e123 = height_buf2_(head_9, d_3, _e121, _e122);
            int _e124 = x_4;
            int _e127 = y_1;
            float _e128 = height_buf2_(head_9, d_3, (_e124 + 1), _e127);
            float a_7 = (_e128 - _e123);
            int _e130 = x_4;
            int _e131 = y_1;
            float _e134 = height_buf2_(head_9, d_3, _e130, (_e131 + 1));
            float b_9 = (_e134 - _e123);
            int _e136 = x_4;
            int _e139 = y_1;
            float _e142 = height_buf2_(head_9, d_3, (_e136 + 1), (_e139 + 1));
            float c_5 = ((_e142 - a_7) - _e134);
            float _e145 = start_2;
            float part_4 = (end - _e145);
            if ((part_4 > 0.0)) {
                float _e149 = start_2;
                int _e152 = x_4;
                int _e154 = y_1;
                vec2 f_3 = ((from_7 + (speed * _e149)) - vec2(float(_e152), float(_e154)));
                vec2 e_1 = (speed * part_4);
                float _e195 = start_2;
                float _e198 = start_2;
                float _e199 = last_root((((fade * c_5) * e_1.x) * e_1.y), ((fade * (((a_7 * e_1.x) + (b_9 * e_1.y)) + (c_5 * ((f_3.x * e_1.y) + (f_3.y * e_1.x))))) - (way_7.z * part_4)), ((fade * (((_e123 + (a_7 * f_3.x)) + (b_9 * f_3.y)) + ((c_5 * f_3.x) * f_3.y))) - (way_7.z * _e195)), _e198, part_4, farthest_2);
                if ((_e199 >= 0.0)) {
                    float _e202 = start_2;
                    float t_4 = (_e202 + (_e199 * part_4));
                    float _e205 = best_3;
                    if (((t_4 > _e205) && (t_4 < farthest_2))) {
                        best_3 = t_4;
                    }
                }
            }
            if ((end >= limit_14)) {
                float _e210 = best_3;
                return _e210;
            }
            if ((tx <= end)) {
                int _e212 = x_4;
                x_4 = (_e212 + ((speed.x > 0.0) ? 1 : -1));
            }
            if ((ty <= end)) {
                int _e221 = y_1;
                y_1 = (_e221 + ((speed.y > 0.0) ? 1 : -1));
            }
            start_2 = end;
        }
    }
    return -1.0;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Heights heights_at_buf10_(uint head_10, uint at_4) {
    S2_Heights d_4 = S2_Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false);
    bool local_19 = false;
    bool local_20 = false;
    bool local_21 = false;
    S2_Heights _e2 = no_heights();
    d_4 = _e2;
    uint words_1 = b_nodes[head_10].info.w;
    bool _e10 = inside(at_4, 16u, words_1);
    if (!(_e10)) {
        S2_Heights _e12 = d_4;
        return _e12;
    }
    uint _e14 = word_buf0_(head_10, at_4);
    d_4.encoding = _e14;
    uint _e18 = word_buf0_(head_10, (at_4 + 1u));
    d_4.wide = _e18;
    uint _e22 = word_buf0_(head_10, (at_4 + 2u));
    d_4.high = _e22;
    uint _e26 = word_buf0_(head_10, (at_4 + 3u));
    d_4.data = _e26;
    vec2 _e30 = pair_buf6_(head_10, (at_4 + 4u));
    d_4.metric = _e30;
    float _e34 = number_buf5_(head_10, (at_4 + 6u));
    d_4.bound = _e34;
    uint _e38 = word_buf0_(head_10, (at_4 + 7u));
    d_4.mode = _e38;
    uint _e40 = d_4.encoding;
    uint _e44 = d_4.mode;
    uint _e49 = d_4.wide;
    uint _e54 = d_4.high;
    uint _e59 = d_4.wide;
    uint _e64 = d_4.high;
    if (((((((_e40 > 1u) || (_e44 > 1u)) || (_e49 < 2u)) || (_e54 < 2u)) || (_e59 > 512u)) || (_e64 > 512u))) {
        S2_Heights _e68 = d_4;
        return _e68;
    }
    vec2 _e70 = d_4.metric;
    bool _e71 = right_metric(_e70);
    if (!(!(_e71))) {
        float _e77 = d_4.bound;
        bool _e78 = real(_e77);
        local_19 = !(_e78);
    } else {
        local_19 = true;
    }
    bool _e81 = local_19;
    float _e83 = d_4.bound;
    float _e89 = d_4.bound;
    if (((_e81 || !((_e83 > 0.0))) || (_e89 > 10.0))) {
        S2_Heights _e93 = d_4;
        return _e93;
    }
    uint _e95 = d_4.wide;
    uint _e97 = d_4.high;
    uint _e100 = d_4.encoding;
    uint bytes = ((_e95 * _e97) * (_e100 + 1u));
    uint _e106 = word_buf0_(head_10, (at_4 + 15u));
    if (!((_e106 != bytes))) {
        uint _e112 = d_4.data;
        bool _e117 = inside(_e112, ((bytes + 3u) / 4u), words_1);
        local_20 = !(_e117);
    } else {
        local_20 = true;
    }
    bool _e120 = local_20;
    if (_e120) {
        S2_Heights _e121 = d_4;
        return _e121;
    }
    uint _e125 = word_buf0_(head_10, (at_4 + 8u));
    d_4.seed = _e125;
    float _e129 = number_buf5_(head_10, (at_4 + 9u));
    d_4.cell = _e129;
    float _e133 = number_buf5_(head_10, (at_4 + 10u));
    d_4.small = _e133;
    float _e137 = number_buf5_(head_10, (at_4 + 11u));
    d_4.large = _e137;
    float _e141 = number_buf5_(head_10, (at_4 + 12u));
    d_4.grain = _e141;
    float _e145 = number_buf5_(head_10, (at_4 + 13u));
    d_4.aspect = _e145;
    float _e149 = number_buf5_(head_10, (at_4 + 14u));
    d_4.density = _e149;
    uint _e152 = d_4.mode;
    if (!((_e152 == 0u))) {
        S2_Heights _e158 = d_4;
        bool _e159 = right_grains(_e158);
        float _e161 = d_4.grain;
        float _e163 = d_4.bound;
        float _e166 = d_4.cell;
        local_21 = (_e159 && (min(_e161, _e163) <= (0.5 * _e166)));
    } else {
        local_21 = true;
    }
    bool _e172 = local_21;
    d_4.ok = _e172;
    S2_Heights _e173 = d_4;
    return _e173;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Raised over_heights_buf11_(uint head_11, uint triangle_1, float u_4, float v_6, float base_3, float limit_3, vec2 cone_3, vec3 e1_4, vec3 e2_4, vec3 way_8) {
    S2_Raised s_6 = S2_Raised(0.0, 0.0, false, false, S2_Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), ivec2(0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    bool local_22 = false;
    bool local_23 = false;
    bool local_24 = false;
    float scale_1 = 0.0;
    S2_Raised _e10 = flat_();
    s_6 = _e10;
    uvec4 info = b_nodes[head_11].info;
    uint at_11 = (triangle_1 * 12u);
    if (!((triangle_1 >= info.y))) {
        bool _e25 = inside(at_11, 12u, info.w);
        local_22 = !(_e25);
    } else {
        local_22 = true;
    }
    bool _e28 = local_22;
    if (!(_e28)) {
        uint _e32 = word_buf0_(head_11, at_11);
        local_23 = (~(_e32) != 2u);
    } else {
        local_23 = true;
    }
    bool _e37 = local_23;
    if (_e37) {
        S2_Raised _e38 = s_6;
        return _e38;
    }
    uint _e41 = word_buf0_(head_11, (at_11 + 7u));
    S2_Heights _e42 = heights_at_buf10_(head_11, _e41);
    if (!(_e42.ok)) {
        S2_Raised _e45 = s_6;
        return _e45;
    }
    S2_Meeting _e47 = meeting_buf7_(head_11, at_11, u_4, v_6, _e42.metric, e1_4, e2_4, way_8);
    if (!(_e47.ok)) {
        S2_Raised _e50 = s_6;
        return _e50;
    }
    vec2 size_3 = vec2(float(_e42.wide), float(_e42.high));
    bool _e58 = real2_((_e47.uv * size_3));
    if (!(!(_e58))) {
        float _e65 = largest((_e47.uv * size_3));
        local_24 = (_e65 >= 1048576.0);
    } else {
        local_24 = true;
    }
    bool _e69 = local_24;
    if (_e69) {
        S2_Raised _e70 = s_6;
        return _e70;
    }
    float _e71 = wide_at(cone_3, base_3, limit_3);
    float _e80 = largest((_e47.uv * _e42.metric));
    float print_6 = max(((2.0 * _e71) / _e47.way.z), (_e80 * 2.3841858e-7));
    bool _e84 = real(print_6);
    if ((!(_e84) || (print_6 < 0.0))) {
        S2_Raised _e89 = s_6;
        return _e89;
    }
    vec2 fine = (size_3 / _e42.metric);
    float still = (1.0 - smoothstep(0.25, 1.0, (print_6 * max(fine.x, fine.y))));
    vec2 travel_1 = (abs(_e47.way.xy) * ((_e42.bound * still) / _e47.way.z));
    scale_1 = (60.0 / max(60.0, dot(travel_1, fine)));
    if ((_e42.mode == 1u)) {
        float _e119 = scale_1;
        scale_1 = min(_e119, ((8.0 * _e42.cell) / max((8.0 * _e42.cell), (travel_1.x + travel_1.y))));
    }
    s_6.farthest = (base_3 - 0.001);
    float _e136 = s_6.farthest;
    if (!((_e136 > 0.0))) {
        S2_Raised _e140 = s_6;
        return _e140;
    }
    float _e142 = scale_1;
    s_6.fade = (still * _e142);
    float _e148 = s_6.fade;
    float _e150 = s_6.farthest;
    float _e151 = out_of_heights_buf9_(head_11, _e42, _e47.uv, _e47.way, _e148, _e150);
    s_6.raised = _e151;
    float _e153 = s_6.raised;
    if ((_e153 < 0.0)) {
        S2_Raised _e156 = s_6;
        return _e156;
    }
    s_6.most = (2.0 * _e42.bound);
    s_6.grains = (_e42.mode == 1u);
    s_6.on_heights = true;
    s_6.d = _e42;
    s_6.d.grain = min(_e42.grain, _e42.bound);
    s_6.lattice = ((_e47.uv * _e42.metric) / vec2(_e42.cell));
    s_6.uv = _e47.uv;
    s_6.across = vec2((1.0 / _e42.metric.x), 0.0);
    s_6.along = vec2(0.0, (1.0 / _e42.metric.y));
    s_6.way = _e47.way;
    s_6.print = print_6;
    S2_Raised _e199 = s_6;
    return _e199;
}

)"),
NEMI_COMPUTE_GLSL(R"(float texel_buf12_(uint head_12, uint level, int x_5, int y_2, uint flags) {
    uint _e5 = word_buf0_(head_12, level);
    int _e11 = wrapped(x_5, int(_e5), ((flags & 4u) != 0u));
    uint _e14 = word_buf0_(head_12, (level + 1u));
    int _e20 = wrapped(y_2, int(_e14), ((flags & 8u) != 0u));
    uint _e23 = word_buf0_(head_12, (level + 2u));
    uint _e28 = byte_of_buf1_(head_12, _e23, ((uint(_e20) * _e5) + uint(_e11)));
    return (float(_e28) * 0.003921569);
}

)"),
NEMI_COMPUTE_GLSL(R"(float picture_buf13_(uint head_13, uint level_1, vec2 uv_6, uint flags_1) {
    vec2 at_12 = vec2((((flags_1 & 4u) != 0u) ? (uv_6.x - floor(uv_6.x)) : clamp(uv_6.x, 0.0, 1.0)), (((flags_1 & 8u) != 0u) ? (uv_6.y - floor(uv_6.y)) : clamp(uv_6.y, 0.0, 1.0)));
    uint _e31 = word_buf0_(head_13, level_1);
    uint _e35 = word_buf0_(head_13, (level_1 + 1u));
    vec2 place_4 = (at_12 * vec2(float(_e31), float(_e35)));
    if (((flags_1 & 3u) == 0u)) {
        float _e49 = texel_buf12_(head_13, level_1, int(floor(place_4.x)), int(floor(place_4.y)), flags_1);
        return _e49;
    }
    vec2 low_7 = floor((place_4 - vec2(0.5)));
    vec2 f_4 = ((place_4 - vec2(0.5)) - low_7);
    int x_12 = int(low_7.x);
    int y_9 = int(low_7.y);
    float _e62 = texel_buf12_(head_13, level_1, x_12, y_9, flags_1);
    float _e65 = texel_buf12_(head_13, level_1, (x_12 + 1), y_9, flags_1);
    float upper_1 = mix(_e62, _e65, f_4.x);
    float _e70 = texel_buf12_(head_13, level_1, x_12, (y_9 + 1), flags_1);
    float _e75 = texel_buf12_(head_13, level_1, (x_12 + 1), (y_9 + 1), flags_1);
    return mix(upper_1, mix(_e70, _e75, f_4.x), f_4.y);
}

)"),
NEMI_COMPUTE_GLSL(R"(float contrast_buf14_(uint head_14, S2_Slot s_7, vec2 uv_7) {
    uint low_8 = uint(floor(s_7.level));
    uint high_3 = min((low_8 + 1u), (s_7.level_count - 1u));
    float _e17 = picture_buf13_(head_14, (s_7.levels + (low_8 * 4u)), uv_7, 13u);
    if ((high_3 == low_8)) {
        return _e17;
    }
    float _e24 = picture_buf13_(head_14, (s_7.levels + (high_3 * 4u)), uv_7, 13u);
    return mix(_e17, _e24, (s_7.level - float(low_8)));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 material_buf15_(uint head_15, S2_Slot s_8, bool plain, bool blend, vec2 p_2) {
    float h_3 = 0.0;
    float b_1 = 0.0;
    uint i_7 = 0u;
    vec2 _e7 = turned(s_8.rows, p_2);
    vec2 uv_13 = (s_8.phase + _e7);
    vec2 advance = floor((uv_13 * 0.25));
    vec2 phase = (uv_13 - (advance * 4.0));
    uvec2 corner_5 = uvec2((s_8.patch_.x + uint(int(advance.x))), (s_8.patch_.y + uint(int(advance.y))));
    vec2 f_5 = vec2(smoothstep(0.0, 4.0, phase.x), smoothstep(0.0, 4.0, phase.y));
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            uint _e132 = i_7;
            i_7 = (_e132 + 1u);
        }
        loop_init_4 = false;
        uint _e44 = i_7;
        if ((_e44 < 4u)) {
        } else {
            break;
        }
        {
            uint _e46 = i_7;
            uint x_13 = (_e46 & 1u);
            uint _e49 = i_7;
            uint y_10 = (_e49 >> 1u);
            uint _e67 = i_7;
            float weight_6 = (plain ? ((_e67 == 0u) ? 1.0 : 0.0) : (((x_13 != 0u) ? f_5.x : (1.0 - f_5.x)) * ((y_10 != 0u) ? f_5.y : (1.0 - f_5.y))));
            if ((weight_6 <= 0.0)) {
                continue;
            }
            uint _e89 = mixed(((((corner_5.x + x_13) * 2654435769u) ^ ((corner_5.y + y_10) * 2246822507u)) ^ (s_8.index * 3266489909u)));
            uint hash = (plain ? 0u : _e89);
            vec2 _e100 = quarter((phase - (vec2(float(x_13), float(y_10)) * 4.0)), (hash & 3u));
            vec2 at_13 = (_e100 + (vec2(float(((hash >> 8u) & 255u)), float(((hash >> 16u) & 255u))) / vec2(256.0)));
            float _e116 = h_3;
            float _e118 = smooth_height_buf3_(head_15, s_8.d, at_13);
            h_3 = (_e116 + (weight_6 * clamp((_e118 * s_8.amplitude), -(s_8.bound), s_8.bound)));
            if (blend) {
                float _e127 = b_1;
                float _e128 = contrast_buf14_(head_15, s_8, at_13);
                b_1 = (_e127 + (weight_6 * _e128));
            }
        }
    }
    float _e134 = h_3;
    float _e139 = b_1;
    return vec2(clamp(_e134, -(s_8.bound), s_8.bound), clamp(_e139, 0.0, 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(float field_buf16_(uint head_16, S2_Slot a_2, S2_Slot b_2, bool both, bool plain_1, float weight_2, float strength, vec2 p_3, float bound) {
    vec2 one = vec2(0.0);
    vec2 two = vec2(0.0);
    int k_2 = 0;
    S2_Slot s_9 = S2_Slot(S2_Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), 0u, 0u, 0u, 0u, 0u, vec2(0.0), vec2(0.0), ivec2(0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, vec4(0.0), vec2(0.0), uvec2(0u), false);
    float share_2 = 0.0;
    int k_end6_ = (both ? 2 : 1);
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e34 = k_2;
            k_2 = (_e34 + 1);
        }
        loop_init_5 = false;
        int _e20 = k_2;
        if ((_e20 < k_end6_)) {
        } else {
            break;
        }
        {
            s_9 = a_2;
            int _e23 = k_2;
            if ((_e23 == 1)) {
                s_9 = b_2;
            }
            S2_Slot _e26 = s_9;
            vec2 _e29 = material_buf15_(head_16, _e26, plain_1, (strength > 0.0), p_3);
            int _e30 = k_2;
            if ((_e30 == 0)) {
                one = _e29;
            } else {
                two = _e29;
            }
        }
    }
    if (!(both)) {
        float _e38 = one.x;
        return _e38;
    }
    share_2 = weight_2;
    if ((strength > 0.0)) {
        float _e45 = one.y;
        float low_9 = ((1.0 - weight_2) * exp2((strength * _e45)));
        float _e50 = two.y;
        float high_4 = (weight_2 * exp2((strength * _e50)));
        share_2 = (high_4 / (low_9 + high_4));
    }
    float _e57 = one.x;
    float _e59 = two.x;
    float _e60 = share_2;
    return clamp(mix(_e57, _e59, _e60), -(bound), bound);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Slot prepared_buf17_(uint head_17, S2_Slot slot, uint scale_2, bool plain_2, vec2 p_4, float print_1, float unsure) {
    S2_Slot s_10 = S2_Slot(S2_Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), 0u, 0u, 0u, 0u, 0u, vec2(0.0), vec2(0.0), ivec2(0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, vec4(0.0), vec2(0.0), uvec2(0u), false);
    bool local_25 = false;
    bool local_26 = false;
    bool local_27 = false;
    bool local_28 = false;
    bool local_29 = false;
    s_10 = slot;
    s_10.ok = false;
    uint _e11 = s_10.flags;
    if (!(((_e11 & 1u) == 0u))) {
        S2_Slot _e19 = s_10;
        bool _e21 = detailed(_e19, p_4, print_1, 0.0);
        local_25 = !(_e21);
    } else {
        local_25 = true;
    }
    bool _e24 = local_25;
    if (_e24) {
        S2_Slot _e25 = s_10;
        return _e25;
    }
    vec2 _e27 = s_10.phase;
    vec4 _e29 = s_10.rows;
    vec2 _e30 = turned(_e29, p_4);
    vec2 uv_14 = (_e27 + _e30);
    float factor = exp2(((3.0 - float(scale_2)) * 0.5));
    float _e41 = s_10.d.metric.x;
    uint _e44 = s_10.d.wide;
    float _e50 = s_10.d.metric.y;
    uint _e53 = s_10.d.high;
    float pitch = (min((_e41 / float(_e44)), (_e50 / float(_e53))) * factor);
    if (!((!((pitch > 0.0)) || (unsure >= (pitch * 0.125))))) {
        float _e68 = largest(uv_14);
        uint _e73 = s_10.d.wide;
        uint _e76 = s_10.d.high;
        local_26 = (((_e68 * 2.3841858e-7) * float(max(_e73, _e76))) >= 0.125);
    } else {
        local_26 = true;
    }
    bool _e83 = local_26;
    if (_e83) {
        S2_Slot _e84 = s_10;
        return _e84;
    }
    s_10.amplitude = (factor * (1.0 - smoothstep(0.25, 1.0, (max(print_1, unsure) / pitch))));
    float _e97 = s_10.d.bound;
    float _e99 = s_10.amplitude;
    s_10.bound = (_e97 * min(1.0, _e99));
    float _e106 = s_10.slope.x;
    float _e109 = s_10.slope.y;
    float _e112 = s_10.amplitude;
    float _e115 = s_10.bound;
    float _e122 = s_10.frequency;
    s_10.slope_metres = (((((_e106 + _e109) * _e112) + (plain_2 ? 0.0 : (1.5 * _e115))) * _e122) * 1.0001);
    uint _e127 = s_10.flags;
    if (((_e127 & 8u) != 0u)) {
        uint _e133 = s_10.levels;
        uint _e134 = word_buf0_(head_17, _e133);
        uint _e136 = s_10.levels;
        uint _e139 = word_buf0_(head_17, (_e136 + 1u));
        float extent_2 = float(max(_e134, _e139));
        float _e150 = s_10.frequency;
        s_10.blend_slope = ((((2.0 * extent_2) + (plain_2 ? 0.0 : 0.75)) * _e150) * 1.0001);
        float _e156 = s_10.frequency;
        uint _e163 = s_10.level_count;
        s_10.level = clamp(log2(max(1.0, ((print_1 * _e156) * extent_2))), 0.0, float((_e163 - 1u)));
    }
    float _e171 = s_10.bound;
    bool _e172 = real(_e171);
    if (_e172) {
        float _e176 = s_10.slope_metres;
        bool _e177 = real(_e176);
        local_27 = _e177;
    } else {
        local_27 = false;
    }
    bool _e179 = local_27;
    if (_e179) {
        float _e183 = s_10.blend_slope;
        bool _e184 = real(_e183);
        local_28 = _e184;
    } else {
        local_28 = false;
    }
    bool _e186 = local_28;
    if (_e186) {
        float _e190 = s_10.level;
        bool _e191 = real(_e190);
        local_29 = _e191;
    } else {
        local_29 = false;
    }
    bool _e193 = local_29;
    s_10.ok = _e193;
    S2_Slot _e194 = s_10;
    return _e194;
}

)"),
NEMI_COMPUTE_GLSL((R"(float out_of_ground_buf18_(uint head_18, S2_Slot slot_a, S2_Slot slot_b, bool both_1, bool plain_3, uint scale_3, float weight_3, float strength_1, vec2 p_5, vec3 way_9, float rise, float print_2, float unsure_1, vec2 part_1, float spacing_1, float farthest_3) {
    S2_Slot b_3 = S2_Slot(S2_Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), 0u, 0u, 0u, 0u, 0u, vec2(0.0), vec2(0.0), ivec2(0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, vec4(0.0), vec2(0.0), uvec2(0u), false);
    bool local_30 = false;
    bool local_31 = false;
    bool local_32 = false;
    bool local_33 = false;
    float extent = 0.0;
    float steep = 0.0;
    float error = 0.0;
    float tolerance = 0.0;
    bool local_34 = false;
    bool local_35 = false;
    bool local_36 = false;
    bool local_37 = false;
    bool local_38 = false;
    int stage = 0;
    float t = 0.0;
    float first_1 = 0.0;
    float low_2 = 0.0;
    float high_1 = 0.0;
    int turns = 0;
    vec4 now = vec4(0.0);
    vec4 later[24] = vec4[24](vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
    int waiting = 0;
    float above = -1.0;
    int round_ = 0;
    bool halve = false;
    S2_Slot _e16 = prepared_buf17_(head_18, slot_a, scale_3, plain_3, p_5, print_2, unsure_1);
    if (!(_e16.ok)) {
        return 0.0;
    }
    b_3 = _e16;
    if (both_1) {
        S2_Slot _e21 = prepared_buf17_(head_18, slot_b, scale_3, plain_3, p_5, print_2, unsure_1);
        b_3 = _e21;
        bool _e23 = b_3.ok;
        if (!(_e23)) {
            return 0.0;
        }
    }
    if ((strength_1 > 0.0)) {
        uint _e36 = b_3.flags;
        local_30 = (((_e16.flags & 8u) == 0u) || ((_e36 & 8u) == 0u));
    } else {
        local_30 = false;
    }
    bool _e43 = local_30;
    if (_e43) {
        return 0.0;
    }
    float _e47 = b_3.bound;
    float bound_2 = max(_e16.bound, _e47);
    float _e51 = b_3.slope_metres;
    float _e55 = b_3.bound;
    float _e62 = b_3.blend_slope;
    float slope = (max(_e16.slope_metres, _e51) + ((((_e16.bound + _e55) * 0.174) * strength_1) * (_e16.blend_slope + _e62)));
    float rate = length(way_9.xz);
    if (!(!((bound_2 > 0.0)))) {
        bool _e74 = real(slope);
        local_31 = !(_e74);
    } else {
        local_31 = true;
    }
    bool _e77 = local_31;
    if (!(_e77)) {
        bool _e81 = real(rate);
        local_32 = !(_e81);
    } else {
        local_32 = true;
    }
    bool _e84 = local_32;
    if (!(_e84)) {
        bool _e88 = real(rise);
        local_33 = !(_e88);
    } else {
        local_33 = true;
    }
    bool _e91 = local_33;
    if ((_e91 || (rise <= 0.0))) {
        return 0.0;
    }
    bool one_way = (rise > ((1.1 * slope) * rate));
    extent = min(((bound_2 * 1.0001) / rise), (farthest_3 * 0.99999));
    if (!(one_way)) {
        float _e120 = b_3.frequency;
        error = (((bound_2 * 2e-6) + (((4.0 * unsure_1) + (2e-6 / min(_e16.frequency, _e120))) * slope)) + ((4.0 * unsure_1) * rise));
        float _e131 = error;
        extent = (((bound_2 + (4.0 * _e131)) * 1.0001) / rise);
        steep = (((slope * rate) + rise) * 1.0001);
        float _e142 = extent;
        float _e145 = error;
        tolerance = max((_e142 * 0.0001), ((8.0 * _e145) / rise));
        float _e150 = error;
        bool _e152 = real4_(vec4(bound_2, slope, farthest_3, _e150));
        float _e154 = error;
        if (((!(_e152) || (_e154 < 0.0)) || !((farthest_3 > 0.0)))) {
            return 0.0;
        }
        float _e163 = extent;
        float _e166 = extent;
        float _e171 = steep;
        float _e175 = tolerance;
        float _e179 = tolerance;
        float _e180 = extent;
        if (!(!((((((_e163 > 0.0) && (_e166 < (farthest_3 * 0.99999))) && (_e171 > 0.0)) && (_e175 > 0.0)) && (_e179 <= (_e180 * 0.01)))))) {
            float _e189 = extent;
            float _e190 = steep;
            float _e191 = tolerance;
            bool _e193 = real3_(vec3(_e189, _e190, _e191));
            local_34 = !(_e193);
        } else {
            local_34 = true;
        }
        bool _e196 = local_34;
        if (_e196) {
            return 0.0;
        }
    }
    float _e198 = extent;
    if (!(!((_e198 > 0.0)))) {
        float _e205 = extent;
        bool _e206 = real(_e205);
        local_35 = !(_e206);
    } else {
        local_35 = true;
    }
    bool _e209 = local_35;
    if (!(_e209)) {
        float _e213 = extent;
        bool _e217 = margin(part_1, (((_e213 * rate) + print_2) + unsure_1), spacing_1);
        local_36 = !(_e217);
    } else {
        local_36 = true;
    }
    bool _e220 = local_36;
    if (!(_e220)) {
        float _e224 = extent;
        bool _e226 = detailed(_e16, p_5, print_2, (_e224 * rate));
        local_37 = !(_e226);
    } else {
        local_37 = true;
    }
    bool _e229 = local_37;
    if (!(_e229)) {
        S2_Slot _e233 = b_3;
        float _e234 = extent;
        bool _e236 = detailed(_e233, p_5, print_2, (_e234 * rate));
        local_38 = !(_e236);
    } else {
        local_38 = true;
    }
    bool _e239 = local_38;
    if (_e239) {
        return 0.0;
    }
    float _e249 = extent;
    high_1 = _e249;
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            int _e538 = round_;
            round_ = (_e538 + 1);
        }
        loop_init_6 = false;
        int _e313 = round_;
        if ((_e313 < 160)) {
        } else {
            break;
        }
        {
            S2_Slot _e315 = b_3;
            float _e317 = t;
            float _e320 = field_buf16_(head_18, _e16, _e315, both_1, plain_3, weight_3, strength_1, (p_5 + (way_9.xz * _e317)), bound_2);
            float _e321 = t;
            float f_6 = (_e320 - (rise * _e321));
            bool _e324 = real(f_6);
            if (!(_e324)) {
                return 0.0;
            }
            int _e327 = stage;
            if ((_e327 == 0)) {
                if ((one_way && (f_6 <= 0.0))) {
                    return 0.0;
                }
                first_1 = f_6;
                float _e334 = extent;
                t = _e334;
                stage = 1;
                continue;
            }
            int _e336 = stage;
            if ((_e336 == 1)) {
                float _e342 = error;
                if (((f_6 > 0.0) || (!(one_way) && (f_6 >= -(_e342))))) {
                    return 0.0;
                }
                float _e348 = extent;
                float _e349 = first_1;
                now = vec4(0.0, _e348, _e349, f_6);
                stage = (one_way ? 2 : 3);
            } else {
                int _e355 = stage;
                if ((_e355 == 2)) {
                    int _e358 = turns;
                    turns = (_e358 + 1);
                    if ((f_6 > 0.0)) {
                        float _e363 = t;
                        low_2 = _e363;
                    } else {
                        float _e364 = t;
                        high_1 = _e364;
                    }
                } else {
                    int _e365 = waiting;
                    float _e368 = now.x;
                    float _e369 = t;
                    float _e371 = now.z;
                    later[_e365] = vec4(_e368, _e369, _e371, f_6);
                    int _e373 = waiting;
                    waiting = (_e373 + 1);
                    float _e376 = t;
                    float _e378 = now.y;
                    float _e380 = now.w;
                    now = vec4(_e376, _e378, f_6, _e380);
                }
            }
            int _e382 = stage;
            if ((_e382 == 2)) {
                float _e385 = low_2;
                float _e386 = high_1;
                t = ((_e385 + _e386) * 0.5);
                int _e390 = turns;
                float _e393 = t;
                float _e394 = low_2;
                float _e397 = t;
                float _e398 = high_1;
                if ((((_e390 >= 18) || (_e393 <= _e394)) || (_e397 >= _e398))) {
                    float _e401 = low_2;
                    float _e402 = high_1;
                    float _e403 = low_2;
                    float _e405 = extent;
                    return (((_e402 - _e403) <= (_e405 * 1e-5)) ? _e401 : 0.0);
                }
                continue;
            }
            halve = false;
            while(true) {
                bool _e413 = halve;
                if (!(_e413)) {
                } else {
                    break;
                }
                {
                    int _e415 = turns;
                    if ((_e415 >= 128)) {
                        return 0.0;
                    }
                    int _e419 = turns;
                    turns = (_e419 + 1);
                    float _e422 = above;
                    float _e425 = above;
                    float _e427 = now.y;
                    float _e429 = tolerance;
                    if (((_e422 >= 0.0) && ((_e425 - _e427) > _e429))) {
                        return 0.0;
                    }
                    float _e434 = now.z;
                    float _e436 = now.w;
                    float _e439 = now.z;
                    float _e441 = now.w;
                    float _e443 = steep;
                    float _e445 = now.y;
                    float _e447 = now.x;
                    float _e454 = error;
                    float most = (max(max(_e434, _e436), (0.5 * ((_e439 + _e441) + (_e443 * (_e445 - _e447))))) + _e454);
                    bool _e456 = real(most);
                    if (!(_e456)) {
                        return 0.0;
                    }
                    if ((most >= 0.0)) {
                        float _e462 = now.x;
                        float _e464 = now.y;
                        float _e466 = now.x;
                        t = (_e462 + ((_e464 - _e466) * 0.5));
                        float _e472 = now.y;
                        float _e474 = now.x;
                        float _e476 = tolerance;
                        float _e480 = t;
                        float _e482 = now.x;
                        float _e485 = t;
                        float _e487 = now.y;
                        if (((((_e472 - _e474) <= (_e476 * 0.25)) || (_e480 <= _e482)) || (_e485 >= _e487))) {
                            float _e490 = above;
                            if ((_e490 < 0.0)) {
                                float _e494 = now.y;
                                above = _e494;
                            }
                            float _e496 = now.x;
                            float _e498 = now.z;
                            float _e499 = error;
                            float _e504 = now.y;
                            float _e506 = now.w;
                            float _e507 = error;
                            float seen_var = ((_e506 > _e507) ? _e504 : ((_e498 > _e499) ? _e496 : -1.0));
                            float _e512 = above;
                            float _e515 = above;
                            float _e517 = tolerance;
                            if ((((seen_var > 0.0) && (_e512 > seen_var)) && ((_e515 - seen_var) <= _e517))) {
                                return seen_var;
                            }
                        } else {
                            int _e520 = waiting;
                            if ((_e520 >= 24)) {
                                return 0.0;
                            }
                            halve = true;
                        }
                    }
                    bool _e525 = halve;
                    if (!(_e525)) {
                        int _e527 = waiting;
                        if ((_e527 == 0)) {
                            return 0.0;
                        }
                        int _e531 = waiting;
)"
R"(                        waiting = (_e531 - 1);
                        int _e534 = waiting;
                        vec4 _e536 = later[_e534];
                        now = _e536;
                    }
                }
            }
        }
    }
    return 0.0;
}

)")),
NEMI_COMPUTE_GLSL(R"(S2_Slot slot_at_buf19_(uint head_19, S2_Ground g, uint index, uint turn_2, uint scale_4) {
    S2_Slot s_11 = S2_Slot(S2_Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), 0u, 0u, 0u, 0u, 0u, vec2(0.0), vec2(0.0), ivec2(0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, vec4(0.0), vec2(0.0), uvec2(0u), false);
    bool local_39 = false;
    bool local_40 = false;
    bool local_41 = false;
    bool local_42 = false;
    bool local_43 = false;
    bool local_44 = false;
    uint w = 0u;
    uint h_4 = 0u;
    uint i_8 = 0u;
    bool local_45 = false;
    bool local_46 = false;
    bool local_47 = false;
    bool local_48 = false;
    bool local_49 = false;
    bool local_50 = false;
    S2_Heights _e5 = no_heights();
    s_11 = S2_Slot(_e5, 0u, index, 0u, 0u, 0u, vec2(0.0), vec2(0.0), ivec2(0, 0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, vec4(0.0), vec2(0.0), uvec2(0u, 0u), false);
    if ((index >= 32u)) {
        S2_Slot _e35 = s_11;
        return _e35;
    }
    if ((((g.used >> uint(index)) & 1u) == 0u)) {
        S2_Slot _e43 = s_11;
        return _e43;
    }
    uint at_14 = (g.slots + (index * 28u));
    uint words_2 = b_nodes[head_19].info.w;
    uint _e54 = word_buf0_(head_19, at_14);
    s_11.flags = _e54;
    uint _e58 = word_buf0_(head_19, (at_14 + 23u));
    s_11.detail = _e58;
    uint _e60 = s_11.flags;
    bool heights = ((_e60 & 1u) != 0u);
    uint _e66 = s_11.flags;
    bool grained = ((_e66 & 2u) != 0u);
    uint _e72 = s_11.flags;
    uint _e80 = s_11.detail;
    uint _e85 = s_11.detail;
    uint _e90 = s_11.flags;
    uint _e99 = s_11.detail;
    uint _e105 = s_11.flags;
    if ((((((((_e72 > 31u) || (!(heights) && !(grained))) || (_e80 < 2u)) || (_e85 > g.detail)) || (((_e90 & 4u) != 0u) != (heights && grained))) || (grained && (_e99 != 3u))) || (((_e105 & 24u) != 0u) && !(heights)))) {
        S2_Slot _e113 = s_11;
        return _e113;
    }
    s_11.d.encoding = 1u;
    uint _e122 = s_11.flags;
    s_11.d.mode = (((_e122 & 4u) != 0u) ? 1u : 0u);
    uint _e132 = word_buf0_(head_19, (at_14 + 1u));
    s_11.d.wide = _e132;
    uint _e137 = word_buf0_(head_19, (at_14 + 2u));
    s_11.d.high = _e137;
    uint _e142 = word_buf0_(head_19, (at_14 + 3u));
    s_11.d.data = _e142;
    vec2 _e147 = pair_buf6_(head_19, (at_14 + 5u));
    s_11.d.metric = _e147;
    float _e152 = number_buf5_(head_19, (at_14 + 7u));
    s_11.d.bound = _e152;
    vec2 _e156 = pair_buf6_(head_19, (at_14 + 8u));
    s_11.slope = _e156;
    vec2 _e159 = s_11.d.metric;
    bool _e160 = right_metric(_e159);
    if (!(!(_e160))) {
        float _e167 = s_11.d.bound;
        bool _e168 = real(_e167);
        local_39 = !(_e168);
    } else {
        local_39 = true;
    }
    bool _e171 = local_39;
    float _e174 = s_11.d.bound;
    float _e180 = s_11.d.bound;
    float _e186 = s_11.d.bound;
    if ((((_e171 || (_e174 <= 0.0)) || (_e180 > 10.0)) || ((2.0 * _e186) > g.padding))) {
        S2_Slot _e192 = s_11;
        return _e192;
    }
    if (heights) {
        uint _e195 = s_11.d.wide;
        uint _e200 = s_11.d.high;
        uint _e206 = s_11.d.wide;
        uint _e212 = s_11.d.high;
        if (!(((((_e195 < 2u) || (_e200 < 2u)) || (_e206 > 512u)) || (_e212 > 512u)))) {
            vec2 _e220 = s_11.slope;
            bool _e221 = real2_(_e220);
            local_40 = !(_e221);
        } else {
            local_40 = true;
        }
        bool _e224 = local_40;
        float _e227 = s_11.slope.x;
        float _e233 = s_11.slope.y;
        if (((_e224 || (_e227 <= 0.0)) || (_e233 <= 0.0))) {
            S2_Slot _e237 = s_11;
            return _e237;
        }
        uint _e240 = s_11.d.wide;
        uint _e243 = s_11.d.high;
        uint bytes_1 = ((_e240 * _e243) * 2u);
        uint _e249 = word_buf0_(head_19, (at_14 + 4u));
        if (!((_e249 != bytes_1))) {
            uint _e256 = s_11.d.data;
            bool _e261 = inside(_e256, ((bytes_1 + 3u) / 4u), words_2);
            local_41 = !(_e261);
        } else {
            local_41 = true;
        }
        bool _e264 = local_41;
        if (_e264) {
            S2_Slot _e265 = s_11;
            return _e265;
        }
    }
    if (grained) {
        uint _e270 = word_buf0_(head_19, (at_14 + 10u));
        s_11.d.seed = _e270;
        float _e275 = number_buf5_(head_19, (at_14 + 11u));
        s_11.d.cell = _e275;
        float _e280 = number_buf5_(head_19, (at_14 + 12u));
        s_11.d.small = _e280;
        float _e285 = number_buf5_(head_19, (at_14 + 13u));
        s_11.d.large = _e285;
        float _e290 = number_buf5_(head_19, (at_14 + 14u));
        s_11.d.grain = _e290;
        float _e295 = number_buf5_(head_19, (at_14 + 15u));
        s_11.d.aspect = _e295;
        float _e300 = number_buf5_(head_19, (at_14 + 16u));
        s_11.d.density = _e300;
        uint _e304 = word_buf0_(head_19, (at_14 + 17u));
        uint _e308 = word_buf0_(head_19, (at_14 + 18u));
        s_11.grain_key = ivec2(int(_e304), int(_e308));
        vec2 _e314 = pair_buf6_(head_19, (at_14 + 19u));
        s_11.grain_phase = _e314;
        S2_Heights _e316 = s_11.d;
        bool _e317 = right_grains(_e316);
        if (!(!(_e317))) {
            float _e324 = s_11.d.grain;
            float _e327 = s_11.d.bound;
            float _e330 = s_11.d.cell;
            local_42 = (_e324 > min(_e327, (0.5 * _e330)));
        } else {
            local_42 = true;
        }
        bool _e336 = local_42;
        if (!(_e336)) {
            vec2 _e341 = s_11.grain_phase;
            bool _e342 = real2_(_e341);
            local_43 = !(_e342);
        } else {
            local_43 = true;
        }
        bool _e345 = local_43;
        float _e348 = s_11.grain_phase.x;
        float _e354 = s_11.grain_phase.y;
        float _e360 = s_11.grain_phase.x;
        float _e366 = s_11.grain_phase.y;
        if (((((_e345 || (_e348 < 0.0)) || (_e354 < 0.0)) || (_e360 >= 1.0)) || (_e366 >= 1.0))) {
            S2_Slot _e370 = s_11;
            return _e370;
        }
    }
    uint _e374 = word_buf0_(head_19, (at_14 + 21u));
    s_11.levels = _e374;
    uint _e378 = word_buf0_(head_19, (at_14 + 22u));
    s_11.level_count = _e378;
    uint _e380 = s_11.flags;
    if (((_e380 & 8u) != 0u)) {
        uint _e389 = s_11.level_count;
        uint _e394 = s_11.level_count;
        if (!((((g.flags != 1u) || (_e389 == 0u)) || (_e394 > 14u)))) {
            uint _e402 = s_11.levels;
            uint _e404 = s_11.level_count;
            bool _e407 = inside(_e402, (_e404 * 4u), words_2);
            local_44 = !(_e407);
        } else {
            local_44 = true;
        }
        bool _e410 = local_44;
        if (_e410) {
            S2_Slot _e411 = s_11;
            return _e411;
        }
        uint _e413 = s_11.levels;
        uint _e414 = word_buf0_(head_19, _e413);
        w = _e414;
        uint _e417 = s_11.levels;
        uint _e420 = word_buf0_(head_19, (_e417 + 1u));
        h_4 = _e420;
        uint _e422 = w;
        uint _e425 = h_4;
        uint _e429 = w;
        uint _e433 = h_4;
        if (((((_e422 == 0u) || (_e425 == 0u)) || (_e429 > 8192u)) || (_e433 > 8192u))) {
            S2_Slot _e437 = s_11;
            return _e437;
        }
        uint i_end9_ = s_11.level_count;
        bool loop_init_7 = true;
        while(true) {
            if (!loop_init_7) {
                uint _e520 = i_8;
                i_8 = (_e520 + 1u);
            }
            loop_init_7 = false;
            uint _e442 = i_8;
            if ((_e442 < i_end9_)) {
            } else {
                break;
            }
            {
                uint _e445 = s_11.levels;
                uint _e447 = i_8;
                uint row = (_e445 + (4u * _e447));
                uint _e450 = w;
                uint _e451 = h_4;
                uint bytes_2 = (_e450 * _e451);
                uint _e453 = word_buf0_(head_19, row);
                uint _e454 = w;
                if (!((_e453 != _e454))) {
                    uint _e461 = word_buf0_(head_19, (row + 1u));
                    uint _e462 = h_4;
                    local_45 = (_e461 != _e462);
                } else {
                    local_45 = true;
                }
                bool _e465 = local_45;
                if (!(_e465)) {
                    uint _e471 = word_buf0_(head_19, (row + 3u));
                    local_46 = (_e471 != bytes_2);
                } else {
                    local_46 = true;
                }
                bool _e474 = local_46;
                if (!(_e474)) {
                    uint _e480 = word_buf0_(head_19, (row + 2u));
                    bool _e485 = inside(_e480, ((bytes_2 + 3u) / 4u), words_2);
                    local_47 = !(_e485);
                } else {
                    local_47 = true;
                }
                bool _e488 = local_47;
                if (!(_e488)) {
                    uint _e492 = w;
                    uint _e495 = h_4;
                    uint _e499 = i_8;
                    uint _e503 = s_11.level_count;
                    local_48 = (((_e492 == 1u) && (_e495 == 1u)) != ((_e499 + 1u) == _e503));
                } else {
                    local_48 = true;
                }
                bool _e507 = local_48;
                if (_e507) {
                    S2_Slot _e508 = s_11;
                    return _e508;
                }
                uint _e510 = w;
                w = max(1u, (_e510 / 2u));
                uint _e515 = h_4;
                h_4 = max(1u, (_e515 / 2u));
            }
        }
    } else {
        uint _e523 = s_11.level_count;
        if ((_e523 != 0u)) {
            S2_Slot _e526 = s_11;
            return _e526;
        }
    }
    uint phase_1 = (g.phases + ((((index * 128u) + (turn_2 * 8u)) + scale_4) * 8u));
    vec2 _e538 = pair_buf6_(head_19, phase_1);
    vec2 _e541 = pair_buf6_(head_19, (phase_1 + 2u));
    s_11.rows = vec4(_e538, _e541);
    vec2 _e546 = pair_buf6_(head_19, (phase_1 + 4u));
    s_11.phase = _e546;
    uint _e550 = word_buf0_(head_19, (phase_1 + 6u));
    uint _e553 = word_buf0_(head_19, (phase_1 + 7u));
    s_11.patch_ = uvec2(_e550, _e553);
    vec4 _e557 = s_11.rows;
    s_11.frequency = length(_e557.xy);
    vec4 _e562 = s_11.rows;
    bool _e563 = real4_(_e562);
    if (_e563) {
        vec2 _e567 = s_11.phase;
        bool _e568 = real2_(_e567);
        local_49 = _e568;
    } else {
        local_49 = false;
    }
    bool _e570 = local_49;
    float _e573 = s_11.phase.x;
    float _e579 = s_11.phase.y;
    float _e585 = s_11.phase.x;
    float _e591 = s_11.phase.y;
    if (((((_e570 && (_e573 >= 0.0)) && (_e579 >= 0.0)) && (_e585 < 4.0)) && (_e591 < 4.0))) {
        float _e598 = s_11.frequency;
        bool _e599 = real(_e598);
        local_50 = _e599;
    } else {
        local_50 = false;
    }
    bool _e601 = local_50;
    float _e603 = s_11.frequency;
    s_11.ok = (_e601 && (_e603 > 0.0));
    S2_Slot _e607 = s_11;
    return _e607;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Ground ground_at_buf20_(uint head_20, uint at_5) {
    S2_Ground g_1 = S2_Ground(0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, ivec2(0, 0), ivec2(0, 0), vec2(0.0), 0.0, 0.0, false);
    bool local_51 = false;
    bool local_52 = false;
    bool local_53 = false;
    bool local_54 = false;
    bool local_55 = false;
    bool local_56 = false;
    bool local_57 = false;
    bool local_58 = false;
    bool local_59 = false;
    bool local_60 = false;
    bool local_61 = false;
    bool local_62 = false;
    uint words_3 = b_nodes[head_20].info.w;
    bool _e29 = inside(at_5, 24u, words_3);
    if (!(!(_e29))) {
        uint _e34 = word_buf0_(head_20, at_5);
        local_51 = (_e34 != 1u);
    } else {
        local_51 = true;
    }
    bool _e38 = local_51;
    if (_e38) {
        S2_Ground _e39 = g_1;
        return _e39;
    }
    uint _e43 = word_buf0_(head_20, (at_5 + 1u));
    g_1.cells = _e43;
    uint _e46 = word_buf0_(head_20, (at_5 + 2u));
    uint _e50 = word_buf0_(head_20, (at_5 + 3u));
    g_1.side = _e50;
    uint _e54 = word_buf0_(head_20, (at_5 + 4u));
    uint _e58 = word_buf0_(head_20, (at_5 + 5u));
    g_1.first = ivec2(int(_e54), int(_e58));
    uint _e64 = word_buf0_(head_20, (at_5 + 6u));
    g_1.spacing = _e64;
    uint _e68 = word_buf0_(head_20, (at_5 + 7u));
    uint _e72 = word_buf0_(head_20, (at_5 + 8u));
    g_1.shown = ivec2(int(_e68), int(_e72));
    uint _e78 = word_buf0_(head_20, (at_5 + 9u));
    uint _e82 = word_buf0_(head_20, (at_5 + 10u));
    g_1.phase = vec2(float(_e78), float(_e82));
    uint _e88 = word_buf0_(head_20, (at_5 + 12u));
    g_1.used = _e88;
    float _e92 = number_buf5_(head_20, (at_5 + 13u));
    g_1.strength = _e92;
    uint _e96 = word_buf0_(head_20, (at_5 + 14u));
    g_1.detail = _e96;
    uint _e100 = word_buf0_(head_20, (at_5 + 15u));
    g_1.slots = _e100;
    uint _e104 = word_buf0_(head_20, (at_5 + 18u));
    g_1.phases = _e104;
    uint _e108 = word_buf0_(head_20, (at_5 + 21u));
    g_1.flags = _e108;
    float _e112 = number_buf5_(head_20, (at_5 + 22u));
    g_1.padding = _e112;
    uint _e114 = g_1.side;
    uint _e118 = g_1.side;
    uint _e123 = g_1.side;
    uint _e125 = g_1.side;
    uint _e130 = g_1.spacing;
    uint _e135 = g_1.spacing;
    if (!((((((_e114 < 8u) || (_e118 > 1024u)) || (_e46 != (_e123 * _e125))) || (_e130 < 10u)) || (_e135 > 100000u)))) {
        ivec2 _e143 = g_1.first;
        bool _e144 = far_cell(_e143);
        local_52 = _e144;
    } else {
        local_52 = true;
    }
    bool _e146 = local_52;
    if (!(_e146)) {
        ivec2 _e151 = g_1.shown;
        bool _e152 = far_cell(_e151);
        local_53 = _e152;
    } else {
        local_53 = true;
    }
    bool _e154 = local_53;
    if (_e154) {
        S2_Ground _e155 = g_1;
        return _e155;
    }
    float _e158 = g_1.phase.x;
    uint _e160 = g_1.spacing;
    float _e165 = g_1.phase.y;
    uint _e167 = g_1.spacing;
    uint _e172 = g_1.used;
    if (!((((_e158 >= float(_e160)) || (_e165 >= float(_e167))) || (_e172 == 0u)))) {
        float _e180 = g_1.strength;
        bool _e181 = real(_e180);
        local_54 = !(_e181);
    } else {
        local_54 = true;
    }
    bool _e184 = local_54;
    float _e186 = g_1.strength;
    float _e191 = g_1.strength;
    if (((_e184 || (_e186 < 0.0)) || (_e191 > 8.0))) {
        S2_Ground _e195 = g_1;
        return _e195;
    }
    uint _e197 = g_1.detail;
    uint _e201 = g_1.detail;
    uint _e206 = g_1.flags;
    if (!((((_e197 < 2u) || (_e201 > 3u)) || (_e206 > 1u)))) {
        float _e214 = g_1.padding;
        bool _e215 = real(_e214);
        local_55 = !(_e215);
    } else {
        local_55 = true;
    }
    bool _e218 = local_55;
    float _e220 = g_1.padding;
    if (!((_e218 || (_e220 <= 0.0)))) {
        float _e228 = g_1.padding;
        float _e233 = b_nodes[head_20].low.x;
        local_56 = (_e228 > _e233);
    } else {
        local_56 = true;
    }
    bool _e236 = local_56;
    if (!(_e236)) {
        uint _e242 = word_buf0_(head_20, (at_5 + 23u));
        local_57 = (_e242 != 0u);
    } else {
        local_57 = true;
    }
    bool _e246 = local_57;
    if (_e246) {
        S2_Ground _e247 = g_1;
        return _e247;
    }
    uint _e250 = word_buf0_(head_20, (at_5 + 16u));
    if (!((_e250 != 32u))) {
        uint _e258 = word_buf0_(head_20, (at_5 + 17u));
        local_58 = (_e258 != 28u);
    } else {
        local_58 = true;
    }
    bool _e262 = local_58;
    if (!(_e262)) {
        uint _e268 = word_buf0_(head_20, (at_5 + 19u));
        local_59 = (_e268 != 4096u);
    } else {
        local_59 = true;
    }
    bool _e272 = local_59;
    if (!(_e272)) {
        uint _e278 = word_buf0_(head_20, (at_5 + 20u));
        local_60 = (_e278 != 8u);
    } else {
        local_60 = true;
    }
    bool _e282 = local_60;
    if (_e282) {
        S2_Ground _e283 = g_1;
        return _e283;
    }
    uint _e286 = g_1.cells;
    bool _e287 = inside(_e286, _e46, words_3);
    if (_e287) {
        uint _e291 = g_1.slots;
        bool _e293 = inside(_e291, 896u, words_3);
        local_61 = _e293;
    } else {
        local_61 = false;
    }
    bool _e295 = local_61;
    if (_e295) {
        uint _e299 = g_1.phases;
        bool _e301 = inside(_e299, 32768u, words_3);
        local_62 = _e301;
    } else {
        local_62 = false;
    }
    bool _e303 = local_62;
    g_1.ok = _e303;
    S2_Ground _e304 = g_1;
    return _e304;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Raised over_ground_buf21_(uint head_21, uint triangle_2, float u_5, float v_7, float base_4, float limit_4, vec2 cone_4, vec3 corner, vec3 e1_5, vec3 e2_5, vec3 way_10) {
    S2_Raised s_12 = S2_Raised(0.0, 0.0, false, false, S2_Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), ivec2(0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    bool local_63 = false;
    bool local_64 = false;
    bool local_65 = false;
    bool local_66 = false;
    S2_Slot other = S2_Slot(S2_Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), 0u, 0u, 0u, 0u, 0u, vec2(0.0), vec2(0.0), ivec2(0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, vec4(0.0), vec2(0.0), uvec2(0u), false);
    bool local_67 = false;
    bool local_68 = false;
    bool local_69 = false;
    bool local_70 = false;
    S2_Raised _e11 = flat_();
    s_12 = _e11;
    uvec4 info_1 = b_nodes[head_21].info;
    uint at_15 = (triangle_2 * 12u);
    if (!((triangle_2 >= info_1.y))) {
        bool _e26 = inside(at_15, 12u, info_1.w);
        local_63 = !(_e26);
    } else {
        local_63 = true;
    }
    bool _e29 = local_63;
    if (!(_e29)) {
        uint _e33 = word_buf0_(head_21, at_15);
        local_64 = (~(_e33) != 3u);
    } else {
        local_64 = true;
    }
    bool _e38 = local_64;
    if (_e38) {
        S2_Raised _e39 = s_12;
        return _e39;
    }
    uint _e42 = word_buf0_(head_21, (at_15 + 7u));
    S2_Ground _e43 = ground_at_buf20_(head_21, _e42);
    if (!(_e43.ok)) {
        S2_Raised _e46 = s_12;
        return _e46;
    }
    vec3 face_1 = cross(e1_5, e2_5);
    float n2_2 = dot(face_1, face_1);
    bool _e49 = real(n2_2);
    if ((!(_e49) || (n2_2 <= 1e-20))) {
        S2_Raised _e54 = s_12;
        return _e54;
    }
    vec3 normal_4 = (face_1 / vec3(sqrt(n2_2)));
    vec3 toward = -(way_10);
    float up = dot(toward, normal_4);
    if (!(((normal_4.y <= 0.99) || (up < 0.6)))) {
        bool _e69 = real3_(toward);
        local_65 = !(_e69);
    } else {
        local_65 = true;
    }
    bool _e72 = local_65;
    if ((_e72 || (abs((dot(toward, toward) - 1.0)) > 0.001))) {
        S2_Raised _e80 = s_12;
        return _e80;
    }
    vec2 p_10 = ((corner + (e1_5 * u_5)) + (e2_5 * v_7)).xz;
    float spacing_3 = (float(_e43.spacing) * 0.01);
    vec2 place_5 = ((p_10 + (_e43.phase * 0.01)) / vec2(spacing_3));
    vec2 cell_1 = floor(place_5);
    vec2 part_5 = (place_5 - cell_1);
    bool _e98 = real2_(place_5);
    if (!(!(_e98))) {
        float _e103 = largest(cell_1);
        local_66 = (_e103 > 200000000.0);
    } else {
        local_66 = true;
    }
    bool _e107 = local_66;
    if (_e107) {
        S2_Raised _e108 = s_12;
        return _e108;
    }
    int x_14 = ((int(cell_1.x) + _e43.shown.x) - _e43.first.x);
    int y_11 = ((int(cell_1.y) + _e43.shown.y) - _e43.first.y);
    if (((((x_14 < 0) || (y_11 < 0)) || (x_14 >= int(_e43.side))) || (y_11 >= int(_e43.side)))) {
        S2_Raised _e138 = s_12;
        return _e138;
    }
    uint _e146 = word_buf0_(head_21, ((_e43.cells + (uint(y_11) * _e43.side)) + uint(x_14)));
    if ((_e146 > 67108863u)) {
        S2_Raised _e149 = s_12;
        return _e149;
    }
    uint under = (_e146 & 31u);
    uint over = ((_e146 >> 5u) & 31u);
    uint weight_7 = ((_e146 >> 10u) & 255u);
    uint turn_4 = ((_e146 >> 18u) & 15u);
    uint scale_11 = ((_e146 >> 22u) & 7u);
    bool plain_8 = ((_e146 & 33554432u) != 0u);
    bool both_4 = (((weight_7 > 0u) && (weight_7 < 255u)) && (under != over));
    if (((((_e43.used >> uint(under)) & 1u) == 0u) || (((_e43.used >> uint(over)) & 1u) == 0u))) {
        S2_Raised _e194 = s_12;
        return _e194;
    }
    S2_Slot _e198 = slot_at_buf19_(head_21, _e43, ((weight_7 == 255u) ? over : under), turn_4, scale_11);
    if (!(_e198.ok)) {
        S2_Raised _e201 = s_12;
        return _e201;
    }
    float _e202 = largest(p_10);
    float unsure_4 = (_e202 * 2.3841858e-7);
    float _e205 = wide_at(cone_4, base_4, limit_4);
    float print_7 = max(((2.0 * _e205) / up), unsure_4);
    s_12.farthest = (base_4 - 0.001);
    bool _e213 = real(print_7);
    float _e219 = s_12.farthest;
    if (((!(_e213) || (print_7 < 0.0)) || (_e219 <= 0.0))) {
        S2_Raised _e223 = s_12;
        return _e223;
    }
    s_12.most = _e43.padding;
    if (((both_4 || !(plain_8)) || (scale_11 != 3u))) {
        other = _e198;
        if (both_4) {
            S2_Slot _e232 = slot_at_buf19_(head_21, _e43, over, turn_4, scale_11);
            other = _e232;
            bool _e234 = other.ok;
            if (!(_e234)) {
                S2_Raised _e236 = s_12;
                return _e236;
            }
        }
        S2_Slot _e238 = other;
        float _e248 = s_12.farthest;
        float _e249 = out_of_ground_buf18_(head_21, _e198, _e238, both_4, plain_8, scale_11, (float(weight_7) / 255.0), (both_4 ? _e43.strength : 0.0), p_10, toward, (up / normal_4.y), print_7, unsure_4, part_5, spacing_3, _e248);
        s_12.raised = _e249;
        S2_Raised _e250 = s_12;
        return _e250;
    }
    S2_Heights d_11 = _e198.d;
    s_12.d = d_11;
    vec2 _e256 = turned(_e198.rows, p_10);
    s_12.uv = (_e198.phase + _e256);
    if (((_e198.flags & 1u) != 0u)) {
        float pitch_1 = min((d_11.metric.x / float(d_11.wide)), (d_11.metric.y / float(d_11.high)));
        if (!((unsure_4 >= (pitch_1 * 0.125)))) {
            bool _e285 = margin(part_5, (((d_11.bound / 0.6) + print_7) + unsure_4), spacing_3);
            local_67 = !(_e285);
        } else {
            local_67 = true;
        }
        bool _e288 = local_67;
        if (!(_e288)) {
            bool _e295 = detailed(_e198, p_10, print_7, (d_11.bound / 0.6));
            local_68 = !(_e295);
        } else {
            local_68 = true;
        }
        bool _e298 = local_68;
        if (_e298) {
            S2_Raised _e299 = s_12;
            return _e299;
        }
        vec2 _e302 = turned(_e198.rows, e1_5.xz);
        vec2 _e307 = turned(_e198.rows, e2_5.xz);
        S2_Axes _e310 = axes(e1_5, e2_5, (_e302 * d_11.metric), (_e307 * d_11.metric), normal_4);
        if (!(_e310.ok)) {
            S2_Raised _e313 = s_12;
            return _e313;
        }
        vec2 _e316 = s_12.uv;
        float _e319 = largest((_e316 * d_11.metric));
        s_12.fade = (1.0 - smoothstep(0.25, 1.0, (max(print_7, (_e319 * 2.3841858e-7)) / pitch_1)));
        vec2 _e331 = s_12.uv;
        float _e338 = s_12.fade;
        float _e340 = s_12.farthest;
        float _e341 = out_of_heights_buf9_(head_21, d_11, _e331, vec3(dot(toward, _e310.u), dot(toward, _e310.v), up), _e338, _e340);
        s_12.raised = _e341;
        float _e343 = s_12.raised;
        if ((_e343 < 0.0)) {
            S2_Raised _e346 = s_12;
            return _e346;
        }
    }
    if (((((_e198.flags & 2u) != 0u) && (turn_4 == 0u)) && (normal_4.y > 0.99999))) {
        float guard = ((2.0 * d_11.cell) + (((_e198.flags & 4u) != 0u) ? (d_11.bound / 0.6) : 0.0));
        if ((unsure_4 < (d_11.cell * 0.125))) {
            bool _e381 = margin(part_5, ((guard + print_7) + unsure_4), spacing_3);
            local_69 = _e381;
        } else {
            local_69 = false;
        }
        bool _e383 = local_69;
        if (_e383) {
            S2_Axes _e386 = axes(e1_5, e2_5, e1_5.xz, e2_5.xz, normal_4);
            s_12.way = vec3(dot(toward, _e386.u), dot(toward, _e386.v), up);
            if (_e386.ok) {
                vec3 _e397 = s_12.way;
                bool _e398 = real3_(_e397);
                local_70 = _e398;
            } else {
                local_70 = false;
            }
            bool _e400 = local_70;
            vec3 _e402 = s_12.way;
            vec3 _e404 = s_12.way;
            if ((_e400 && (abs((dot(_e402, _e404) - 1.0)) <= 0.001))) {
                s_12.grains = true;
                s_12.on_heights = ((_e198.flags & 4u) != 0u);
                s_12.key = _e198.grain_key;
                s_12.lattice = ((p_10 / vec2(d_11.cell)) + _e198.grain_phase);
                vec2 _e432 = turned(_e198.rows, _e386.u.xz);
                s_12.across = _e432;
                vec2 _e437 = turned(_e198.rows, _e386.v.xz);
                s_12.along = _e437;
                s_12.print = print_7;
            }
        }
    }
    S2_Raised _e439 = s_12;
    return _e439;
}

)"),
NEMI_COMPUTE_GLSL(R"(float lifted_buf22_(uint head_22, uint triangle_3, float u_6, float v_8, float base_5, float limit_5, float padding, vec2 cone_5, vec3 corner_1, vec3 e1_6, vec3 e2_6, vec3 way_11) {
    S2_Raised s_13 = S2_Raised(0.0, 0.0, false, false, S2_Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), ivec2(0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    float raised = 0.0;
    uint _e14 = word_buf0_(head_22, (triangle_3 * 12u));
    uint kind_4 = ~(_e14);
    S2_Raised _e16 = flat_();
    s_13 = _e16;
    {
        if ((kind_4 == 3u)) {
            S2_Raised _e20 = over_ground_buf21_(head_22, triangle_3, u_6, v_8, base_5, limit_5, cone_5, corner_1, e1_6, e2_6, way_11);
            s_13 = _e20;
        }
    }
    {
        if ((kind_4 == 2u)) {
            S2_Raised _e23 = over_heights_buf11_(head_22, triangle_3, u_6, v_8, base_5, limit_5, cone_5, e1_6, e2_6, way_11);
            s_13 = _e23;
        }
    }
    if (((kind_4 == 1u) && (padding > 0.0))) {
        S2_Raised _e29 = over_plane_buf8_(head_22, triangle_3, u_6, v_8, base_5, limit_5, cone_5, e1_6, e2_6, way_11);
        s_13 = _e29;
    }
    float _e31 = s_13.raised;
    raised = _e31;
    bool _e34 = s_13.grains;
    if (_e34) {
        S2_Raised _e35 = s_13;
        float _e36 = with_grains_buf4_(head_22, _e35);
        raised = _e36;
    }
    float _e37 = raised;
    bool _e38 = real(_e37);
    float _e40 = raised;
    float _e44 = raised;
    float _e46 = s_13.most;
    if (((!(_e38) || (_e40 <= 0.0)) || (_e44 > _e46))) {
        return base_5;
    }
    float _e49 = raised;
    float right = (base_5 - _e49);
    return (((right > 0.001) && (right <= base_5)) ? right : base_5);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool there_buf23_(uint head_23, uint triangle_4, float u_7, float v_9, float hit_2, float limit_6, vec2 cone_6, vec3 e1_7, vec3 e2_7, vec3 way_12) {
    float level_2 = 0.0;
    float alpha = 0.0;
    uvec4 info_2 = b_nodes[head_23].info;
    if ((triangle_4 >= info_2.y)) {
        return false;
    }
    uint at_16 = (triangle_4 * 12u);
    uint _e19 = word_buf0_(head_23, at_16);
    if (((((~(_e19) == 0u) || (~(_e19) == 1u)) || (true && (~(_e19) == 3u))) || (true && (~(_e19) == 2u)))) {
        return true;
    }
    if ((_e19 >= info_2.z)) {
        return false;
    }
    uint about = ((info_2.y * 12u) + (_e19 * 4u));
    uint _e49 = word_buf0_(head_23, about);
    uint _e52 = word_buf0_(head_23, (about + 1u));
    uint _e55 = word_buf0_(head_23, (about + 2u));
    vec2 _e58 = pair_buf6_(head_23, (at_16 + 1u));
    vec2 _e61 = pair_buf6_(head_23, (at_16 + 3u));
    vec2 _e64 = pair_buf6_(head_23, (at_16 + 5u));
    vec2 uv_15 = (((_e58 * ((1.0 - u_7) - v_9)) + (_e61 * u_7)) + (_e64 * v_9));
    float _e75 = number_buf5_(head_23, (at_16 + 7u));
    float _e82 = number_buf5_(head_23, (at_16 + 8u));
    float _e87 = number_buf5_(head_23, (at_16 + 9u));
    float own = clamp((((_e75 * ((1.0 - u_7) - v_9)) + (_e82 * u_7)) + (_e87 * v_9)), 0.0, 1.0);
    if ((((_e55 & 3u) == 2u) && (_e52 > 1u))) {
        uint _e102 = word_buf0_(head_23, _e49);
        uint _e106 = word_buf0_(head_23, (_e49 + 1u));
        vec2 size_4 = vec2(float(_e102), float(_e106));
        float _e111 = level_of(e1_7, e2_7, way_12, (_e61 - _e58), (_e64 - _e58), size_4, hit_2, limit_6, cone_6);
        level_2 = clamp(_e111, 0.0, float((_e52 - 1u)));
    }
    float _e117 = level_2;
    uint low_10 = uint(floor(_e117));
    uint high_5 = min((low_10 + 1u), (_e52 - 1u));
    float _e128 = picture_buf13_(head_23, (_e49 + (low_10 * 4u)), uv_15, _e55);
    alpha = _e128;
    if ((high_5 != low_10)) {
        float _e131 = alpha;
        float _e135 = picture_buf13_(head_23, (_e49 + (high_5 * 4u)), uv_15, _e55);
        float _e136 = level_2;
        alpha = mix(_e131, _e135, (_e136 - float(low_10)));
    }
    float _e140 = alpha;
    float _e144 = number_buf5_(head_23, (at_16 + 10u));
    float _e148 = number_buf5_(head_23, (at_16 + 11u));
    return (((_e140 * own) * _e144) >= _e148);
}

)"),
NEMI_COMPUTE_GLSL(R"(float trace_buf24_(uint count_2, vec3 from_5, vec3 way_13, float limit_7, vec2 cone_7, bool any_) {
    float best_4 = 0.0;
    float padding_1 = 0.0;
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    int depth_2 = 1;
    uint j_3 = 0u;
    float hit_3 = 0.0;
    best_4 = limit_7;
    if ((count_2 == 0u)) {
        float _e9 = best_4;
        return _e9;
    }
    uint _e10 = head_of(count_2);
    {
        float _e17 = b_nodes[_e10].low.x;
        padding_1 = _e17;
    }
    while(true) {
        int _e86 = depth_2;
        if ((_e86 > 0)) {
        } else {
            break;
        }
        {
            int _e89 = depth_2;
            depth_2 = (_e89 - 1);
            int _e92 = depth_2;
            uint i_18 = stack[_e92];
            if ((i_18 >= count_2)) {
                continue;
            }
            vec4 _e99 = b_nodes[i_18].low;
            vec4 _e104 = b_nodes[i_18].high;
            float _e106 = best_4;
            float _e107 = padding_1;
            bool _e109 = crosses(from_5, way_13, _e99.xyz, _e104.xyz, (_e106 + _e107));
            if (!(_e109)) {
                continue;
            }
            uvec4 info_3 = b_nodes[i_18].info;
            if ((info_3.w == 0u)) {
                bool two_2 = (~(info_3.y) != 0u);
                int _e122 = depth_2;
                if (((_e122 + (two_2 ? 2 : 1)) <= 64)) {
                    if (two_2) {
                        int _e129 = depth_2;
                        stack[_e129] = info_3.y;
                        int _e132 = depth_2;
                        depth_2 = (_e132 + 1);
                    }
                    int _e135 = depth_2;
                    stack[_e135] = info_3.x;
                    int _e138 = depth_2;
                    depth_2 = (_e138 + 1);
                }
                continue;
            }
            {
                uint total_3 = b_nodes[_e10].info.y;
                if (((info_3.z > total_3) || (info_3.w > (total_3 - info_3.z)))) {
                    continue;
                }
            }
            uint j_end11_ = (info_3.z + info_3.w);
            j_3 = info_3.z;
            bool loop_init_8 = true;
            while(true) {
                if (!loop_init_8) {
                    uint _e235 = j_3;
                    j_3 = (_e235 + 1u);
                }
                loop_init_8 = false;
                uint _e158 = j_3;
                if ((_e158 < j_end11_)) {
                } else {
                    break;
                }
                {
                    uint _e161 = j_3;
                    vec4 _e164 = b_triangles[_e161].a;
                    vec3 corner_6 = _e164.xyz;
                    uint _e167 = j_3;
                    vec4 _e170 = b_triangles[_e167].b;
                    vec3 e1_14 = (_e170.xyz - corner_6);
                    uint _e174 = j_3;
                    vec4 _e177 = b_triangles[_e174].c;
                    vec3 e2_14 = (_e177.xyz - corner_6);
                    vec3 p_11 = cross(way_13, e2_14);
                    float det = dot(e1_14, p_11);
                    if ((abs(det) < 1e-10)) {
                        continue;
                    }
                    float inverse_1 = (1.0 / det);
                    vec3 s_27 = (from_5 - corner_6);
                    float u_15 = (dot(s_27, p_11) * inverse_1);
                    if (((u_15 < -5e-7) || (u_15 > 1.0000005))) {
                        continue;
                    }
                    vec3 q_3 = cross(s_27, e1_14);
                    float v_18 = (dot(way_13, q_3) * inverse_1);
                    if (((v_18 < -5e-7) || ((u_15 + v_18) > 1.0000005))) {
                        continue;
                    }
                    hit_3 = (dot(e2_14, q_3) * inverse_1);
                    float _e207 = hit_3;
                    float _e210 = hit_3;
                    float _e211 = best_4;
                    float _e212 = padding_1;
                    if (!(((_e207 > 0.001) && (_e210 < (_e211 + _e212))))) {
                        continue;
                    }
                    {
                        uint _e217 = j_3;
                        float _e218 = hit_3;
                        bool _e219 = there_buf23_(_e10, _e217, u_15, v_18, _e218, limit_7, cone_7, e1_14, e2_14, way_13);
                        if (!(_e219)) {
                            continue;
                        }
                        uint _e221 = j_3;
                        float _e222 = hit_3;
                        float _e223 = padding_1;
                        float _e224 = lifted_buf22_(_e10, _e221, u_15, v_18, _e222, limit_7, _e223, cone_7, corner_6, e1_14, e2_14, way_13);
                        hit_3 = _e224;
                    }
                    float _e225 = hit_3;
                    float _e228 = hit_3;
                    float _e229 = best_4;
                    if (((_e225 > 0.001) && (_e228 < _e229))) {
                        float _e232 = hit_3;
                        best_4 = _e232;
                        if (any_) {
                            float _e233 = best_4;
                            return _e233;
                        }
                    }
                }
            }
        }
    }
    float _e237 = best_4;
    return _e237;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool seen_buf25_(S3_Screen params_1, Light l_3, Surface s_14, vec3 target) {
    vec3 from_8 = (s_14.at + (s_14.normal * 0.02));
    vec3 way_23 = (target - from_8);
    float far_2 = length(way_23);
    if ((far_2 <= 0.05)) {
        return true;
    }
    float limit_15 = (far_2 - 0.03);
    float _e25 = luma_size(l_3.settings, l_3.what.z);
    float _e28 = trace_buf24_(params_1.control.x, from_8, (way_23 / vec3(far_2)), limit_15, vec2(s_14.print, _e25), true);
    return (_e28 >= limit_15);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool usable_buf26_(uint count_3, uvec2 sizes) {
    bool local_71 = false;
    bool local_72 = false;
    {
        uint _e3 = head_of(count_3);
        if (((count_3 == 0u) || (_e3 >= sizes.x))) {
            return false;
        }
        uvec4 info_4 = b_nodes[_e3].info;
        {
            if (true) {
                local_71 = (((((info_4.x != 1095520819u) || (count_3 > 135168u)) || (info_4.y > 65536u)) || (info_4.z > 256u)) || (info_4.w > 6000000u));
            } else {
                local_71 = false;
            }
            bool _e36 = local_71;
            if (_e36) {
                return false;
            }
            if (((((false && (info_4.x != 1095520818u)) || (info_4.y == 0u)) || (info_4.y > sizes.y)) || (info_4.y > (info_4.w / 12u)))) {
                return false;
            }
            if ((info_4.z > ((info_4.w - (info_4.y * 12u)) / 4u))) {
                return false;
            }
            float low_11 = b_nodes[_e3].low.x;
            uint _e78 = info_4.w;
            if ((((info_4.w / 4u) + (((_e78 - 4u * (_e78 / 4u)) != 0u) ? 1u : 0u)) <= ((sizes.x - _e3) - 1u))) {
                bool _e92 = real(low_11);
                local_72 = _e92;
            } else {
                local_72 = false;
            }
            bool _e94 = local_72;
            return ((_e94 && (low_11 >= 0.0)) && (low_11 <= 20.0));
        }
    }
}

)"),
NEMI_COMPUTE_GLSL((R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    ivec2 pixel = ivec2(0);
    Surface s = Surface(vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool every = false;
    uint first = 0u;
    uint many = 0u;
    uint seed = 0u;
    vec3 offset = vec3(0.0);
    uint h = 0u;
    vec3 sum = vec3(0.0);
    vec3 shadowed = vec3(0.0);
    float lit = 0.0;
    float total = 0.0;
    int turn = 0;
    uint j = 0u;
    uint n = 0u;
    Aim aim = Aim(vec3(0.0), 0u);
    float share = 0.0;
    float share_1 = -1.0;
    bool local_4 = false;
    vec4 h_1 = vec4(0.0);
    float total_1 = 0.0;
    uint j_1 = 0u;
    uint n_1 = 0u;
    bool local_5 = false;
    uint seed_1 = 0u;
    vec3 sum_1 = vec3(0.0);
    uint k = 0u;
    float so_far = 0.0;
    float weight = 0.0;
    uint picked = 0u;
    vec3 c = vec3(0.0);
    uint j_2 = 0u;
    uint n_2 = 0u;
    float visible = 0.0;
    S3_Screen params_2 = b_params;
    uint i_19 = id.x;
    if ((i_19 >= params_2.limits.z)) {
        return;
    }
    uint _e8 = params_2.control.z;
    ivec2 out_ = ivec2(int((i_19 - _e8 * (i_19 / _e8))), int((i_19 / params_2.control.z)));
    vec4 nothing = vec4(0.0);
    bool _e22 = usable_buf26_(params_2.control.x, params_2.sizes.xy);
    if (!(_e22)) {
        imageStore(t_result, out_, nothing);
        return;
    }
    uint mode = ((params_2.limits.w == 0u) ? params_2.limits.y : 0u);
    pixel = out_;
    if ((mode == 1u)) {
        pixel = ivec2(min(((out_.x * 2) + int((params_2.control.y & 1u))), (int(params_2.size.x) - 1)), min(((out_.y * 2) + int(((params_2.control.y >> 1u) & 1u))), (int(params_2.size.y) - 1)));
    }
    int _e70 = pixel.x;
    int _e73 = pixel.y;
    vec2 uv_16 = ((vec2(float(_e70), float(_e73)) + vec2(0.5)) / params_2.size.xy);
    bool flipped_2 = (params_2.eye.w > 0.5);
    bool from_zero_1 = (params_2.control.w != 0u);
    float _e92 = depth_at(t_depth, uv_16, flipped_2);
    if (((_e92 >= 0.99999) || (_e92 <= 0.0))) {
        imageStore(t_result, out_, nothing);
        return;
    }
    vec4 dark = vec4(0.0, 0.0, 0.0, _e92);
    if ((params_2.limits.x == 0u)) {
        imageStore(t_result, out_, dark);
        return;
    }
    vec3 _e109 = world_at(params_2.inverse_, uv_16, _e92, from_zero_1);
    s = Surface(_e109, vec3(0.0, 1.0, 0.0), vec3(0.0), vec3(0.0), 0.0, 1.0, 0.0);
    {
        vec3 _e131 = world_at(params_2.inverse_, (uv_16 + vec2((1.0 / params_2.size.x), 0.0)), _e92, from_zero_1);
        vec3 _e133 = s.at;
        float beside = length((_e131 - _e133));
        vec3 _e144 = world_at(params_2.inverse_, (uv_16 + vec2(0.0, (1.0 / params_2.size.y))), _e92, from_zero_1);
        vec3 _e146 = s.at;
        float above_2 = length((_e144 - _e146));
        s.print = (0.5 * max(beside, above_2));
        float _e154 = s.print;
        bool _e155 = real(_e154);
        if (!(_e155)) {
            imageStore(t_result, out_, nothing);
            return;
        }
    }
    {
        float _e160 = depth_at(t_own_depth, uv_16, flipped_2);
        vec2 _e161 = texture_uv(uv_16, flipped_2);
        vec4 material_var = textureLod(t_colours, vec2(_e161), 0.0);
        vec4 v_12_ = textureLod(t_normals, vec2(_e161), 0.0);
        float n2_3 = dot(v_12_.xyz, v_12_.xyz);
        vec3 _e176 = s.at;
        vec3 eye_1 = (params_2.eye.xyz - _e176);
        float v2_ = dot(eye_1, eye_1);
        if (!((((_e160 >= 0.99999) || (abs((_e160 - _e92)) > 0.008)) || (n2_3 < 0.25)))) {
            if (((floatBitsToUint(v_12_.x) & 2147483647u) <= 2139095039u)) {
                local_1 = ((floatBitsToUint(v_12_.y) & 2147483647u) <= 2139095039u);
            } else {
                local_1 = false;
            }
            bool _e207 = local_1;
            if (_e207) {
                local_2 = ((floatBitsToUint(v_12_.z) & 2147483647u) <= 2139095039u);
            } else {
                local_2 = false;
            }
            bool _e217 = local_2;
            if (_e217) {
                local_3 = ((floatBitsToUint(v_12_.w) & 2147483647u) <= 2139095039u);
            } else {
                local_3 = false;
            }
            bool _e227 = local_3;
            local = !(_e227);
        } else {
            local = true;
        }
        bool _e230 = local;
        if ((_e230 || (v2_ < 1e-8))) {
            imageStore(t_result, out_, dark);
            return;
        }
        s.normal = (v_12_.xyz / vec3(sqrt(n2_3)));
        s.eye = (eye_1 / vec3(sqrt(v2_)));
        s.base = clamp(material_var.xyz, vec3(0.0), vec3(1.0));
        s.metallic = clamp(material_var.w, 0.0, 1.0);
        s.rough = clamp(v_12_.w, 0.045, 1.0);
    }
    uint cells = ((params_2.dims.x * params_2.dims.y) * params_2.dims.z);
    vec3 _e270 = s.at;
    vec3 grid = floor(((_e270 - params_2.origin.xyz) / params_2.cell.xyz));
    ivec3 cell_2 = ivec3(int(grid.x), int(grid.y), int(grid.z));
    every = ((((((cell_2.x < 0) || (cell_2.y < 0)) || (cell_2.z < 0)) || (cell_2.x >= int(params_2.dims.x))) || (cell_2.y >= int(params_2.dims.y))) || (cell_2.z >= int(params_2.dims.z)));
    bool _e319 = every;
    if ((_e319 && (params_2.cell.w > 0.5))) {
        every = false;
    } else {
        bool _e326 = every;
        if (!(_e326)) {
            uint e_2 = ((uint(cell_2.x) + (params_2.dims.x * (uint(cell_2.y) + (params_2.dims.y * uint(cell_2.z))))) * 4u);
            uint _e348 = b_words[e_2];
            first = ((cells * 4u) + _e348);
            uint _e354 = b_words[(e_2 + 1u)];
            many = _e354;
            uint _e359 = b_words[(e_2 + 3u)];
            every = ((_e359 & 1u) != 0u);
        }
    }
    bool _e364 = every;
    if (_e364) {
        many = params_2.limits.x;
    }
    bool casts = (params_2.control.x != 0u);
    if ((params_2.limits.w == 0u)) {
        seed = (((i_19 + 1u) * 2654435761u) ^ ((params_2.control.y + 1u) * 2246822519u));
        uint _e387 = seed;
        if ((_e387 == 0u)) {
            seed = 1u;
        }
        vec3 _e394 = s.at;
        float far_3 = length((params_2.eye.xyz - _e394));
        if ((mode == 1u)) {
            h = (((uint(out_.x) * 73856093u) ^ (uint(out_.y) * 19349663u)) ^ 2654435769u);
            uint _e414 = h;
            if ((_e414 == 0u)) {
                h = 1u;
            }
            uint _e418 = h;
            uint _e419 = next(_e418);
            uint _e420 = next(_e419);
            float _e421 = unit(_e419);
            float _e422 = unit(_e420);
            uint _e423 = next(_e420);
            float _e424 = unit(_e423);
            offset = vec3(_e421, _e422, _e424);
        }
        bool loop_init_9 = true;
        while(true) {
            if (!loop_init_9) {
                int _e585 = turn;
                turn = (_e585 + 1);
            }
            loop_init_9 = false;
            int _e439 = turn;
            if ((_e439 < 2)) {
            } else {
                break;
            }
            {
                uint j_end14_ = many;
                j = 0u;
                bool loop_init_10 = true;
                while(true) {
                    if (!loop_init_10) {
                        uint _e552 = j;
                        j = (_e552 + 1u);
                    }
                    loop_init_10 = false;
                    uint _e444 = j;
                    if ((_e444 < j_end14_)) {
                    } else {
                        break;
                    }
                    {
                        uint _e446 = j;
                        n = _e446;
                        bool _e448 = every;
                        if (!(_e448)) {
                            uint _e451 = first;
                            uint _e452 = j;
                            uint _e455 = b_words[(_e451 + _e452)];
                            n = _e455;
                        }
                        uint _e456 = n;
                        if ((_e456 >= params_2.limits.x)) {
                            continue;
                        }
                        uint _e461 = n;
                        Light l_6 = b_lights[_e461];
                        bool shadow = (l_6.settings.z > 0.5);
                        int _e471 = turn;
                        if ((!(shadow) && ((mode == 1u) || (_e471 == 1)))) {
                            continue;
                        }
                        Surface _e476 = s;
                        vec3 _e477 = light_of(l_6, _e476);
                        if (!((max(_e477.x, max(_e477.y, _e477.z)) > 0.0))) {
                            continue;
                        }
                        float _e486 = bright(_e477);
                        if ((mode == 1u)) {
                            float _e489 = total;
                            total = (_e489 + _e486);
                        }
                        if ((shadow && casts)) {
                            int _e495 = turn;
                            if (((mode == 2u) && (_e495 == 0))) {
                                vec3 _e499 = shadowed;
                                shadowed = (_e499 + _e477);
                                continue;
                            }
                            vec3 _e502 = s.at;
                            vec3 _e504 = s.normal;
                            vec3 from_9 = (_e502 + (_e504 * 0.02));
                            vec3 _e512 = luma_point(l_6.place, l_6.way, l_6.what.z, from_9);
                            uint _e513 = seed;
                            aim = Aim(_e512, _e513);
                            if ((mode == 1u)) {
                                vec3 _e519 = offset;
                                uint _e530 = n;
                                vec3 _e540 = target_of(l_6, from_9, fract((_e519 + fract((vec3(0.5) + (vec3(0.8191725, 0.67104363, 0.5497005) * float(((params_2.control.y & 1023u) + (_e530 * 7u)))))))));
                                aim.point = _e540;
                            } else {
                            }
                            Surface _e542 = s;
                            vec3 _e544 = aim.point;
                            bool _e545 = seen_buf25_(params_2, l_6, _e542, _e544);
                            if (!(_e545)) {
                                continue;
                            }
                        }
                        float _e547 = lit;
                        lit = (_e547 + _e486);
                        vec3 _e549 = sum;
                        sum = (_e549 + _e477);
                    }
                }
                int _e554 = turn;
                float _e561 = shadowed.x;
                float _e563 = shadowed.y;
                float _e565 = shadowed.z;
                if ((((_e554 == 1) || (mode != 2u)) || !((max(_e561, max(_e563, _e565)) > 0.0)))) {
                    break;
                }
                ivec2 _e572 = pixel;
                float _e574 = half_shadow(params_2, _e572, far_3, t_half);
                share = _e574;
                float _e576 = share;
                if ((_e576 >= 0.0)) {
                    vec3 _e579 = sum;
                    vec3 _e580 = shadowed;
                    float _e581 = share;
                    sum = (_e579 + (_e580 * _e581));
                    break;
                }
            }
        }
        if ((mode == 1u)) {
            float _e591 = total;
            if ((_e591 > 0.0)) {
                float _e594 = lit;
                float _e595 = total;
                share_1 = (_e594 / _e595);
            }
            vec3 _e599 = s.at;
            vec4 c_6 = (params_2.before * vec4(_e599, 1.0));
            float _e603 = share_1;
            if ((((_e603 >= 0.0) && (params_2.before_eye.w > 0.5)) && (c_6.w > 1e-5))) {
                vec2 uv_15_ = (((c_6.xy / vec2(c_6.w)) * 0.5) + vec2(0.5));
                if (((uv_15_.x > 0.0) && (uv_15_.y > 0.0))) {
)"
R"(                    local_4 = ((((uv_15_.x >= 0.0) && (uv_15_.y >= 0.0)) && (uv_15_.x < 1.0)) && (uv_15_.y < 1.0));
                } else {
                    local_4 = false;
                }
                bool _e649 = local_4;
                if (_e649) {
                    ivec2 size_5 = ivec2(uvec2(textureSize(t_half, 0).xy));
                    vec4 _e678 = texelFetch(t_half, ivec2(min(int(((uv_15_.x * params_2.size.x) * 0.5)), (size_5.x - 1)), min(int(((uv_15_.y * params_2.size.y) * 0.5)), (size_5.y - 1))), 0);
                    h_1 = _e678;
                    vec3 _e681 = s.at;
                    float there_var = length((_e681 - params_2.before_eye.xyz));
                    float _e687 = h_1.x;
                    float _e691 = h_1.y;
                    if (((_e687 >= 0.0) && (abs((_e691 - there_var)) < ((0.02 * there_var) + 0.02)))) {
                        float _e701 = h_1.x;
                        float _e702 = share_1;
                        share_1 = mix(_e701, _e702, 0.15);
                    }
                }
            }
            float _e706 = share_1;
            imageStore(t_result, out_, vec4(_e706, far_3, 0.0, 0.0));
            return;
        }
        vec3 _e711 = sum;
        imageStore(t_result, out_, vec4(clamp(_e711, vec3(0.0), vec3(65504.0)), _e92));
        return;
    }
    uint j_end16_ = many;
    bool loop_init_11 = true;
    while(true) {
        if (!loop_init_11) {
            uint _e756 = j_1;
            j_1 = (_e756 + 1u);
        }
        loop_init_11 = false;
        uint _e723 = j_1;
        if ((_e723 < j_end16_)) {
        } else {
            break;
        }
        {
            uint _e725 = j_1;
            n_1 = _e725;
            bool _e727 = every;
            if (!(_e727)) {
                uint _e730 = first;
                uint _e731 = j_1;
                uint _e734 = b_words[(_e730 + _e731)];
                n_1 = _e734;
            }
            uint _e735 = n_1;
            if ((_e735 >= params_2.limits.x)) {
                continue;
            }
            float _e739 = total_1;
            uint _e741 = n_1;
            Light _e743 = b_lights[_e741];
            Surface _e744 = s;
            vec3 _e745 = light_of(_e743, _e744);
            float _e746 = bright(_e745);
            uint _e748 = n_1;
            float _e752 = b_lights[_e748].settings.y;
            total_1 = (_e739 + (_e746 * _e752));
        }
    }
    float _e758 = total_1;
    if (!(!((_e758 > 0.0)))) {
        float _e765 = total_1;
        bool _e766 = real(_e765);
        local_5 = !(_e766);
    } else {
        local_5 = true;
    }
    bool _e769 = local_5;
    if (_e769) {
        imageStore(t_result, out_, dark);
        return;
    }
    seed_1 = (((i_19 + 1u) * 747796405u) ^ ((params_2.control.y + 1u) * 2891336453u));
    uint _e783 = seed_1;
    if ((_e783 == 0u)) {
        seed_1 = 1u;
    }
    uint k_end17_ = params_2.limits.w;
    bool loop_init_12 = true;
    while(true) {
        if (!loop_init_12) {
            uint _e904 = k;
            k = (_e904 + 1u);
        }
        loop_init_12 = false;
        uint _e794 = k;
        if ((_e794 < k_end17_)) {
        } else {
            break;
        }
        {
            uint _e796 = seed_1;
            uint _e797 = next(_e796);
            seed_1 = _e797;
            uint _e798 = seed_1;
            float _e799 = unit(_e798);
            float _e800 = total_1;
            float wanted = (_e799 * _e800);
            so_far = 0.0;
            weight = 0.0;
            picked = 0u;
            c = vec3(0.0);
            uint j_end18_ = many;
            j_2 = 0u;
            bool loop_init_13 = true;
            while(true) {
                if (!loop_init_13) {
                    uint _e858 = j_2;
                    j_2 = (_e858 + 1u);
                }
                loop_init_13 = false;
                uint _e814 = j_2;
                if ((_e814 < j_end18_)) {
                } else {
                    break;
                }
                {
                    uint _e816 = j_2;
                    n_2 = _e816;
                    bool _e818 = every;
                    if (!(_e818)) {
                        uint _e821 = first;
                        uint _e822 = j_2;
                        uint _e825 = b_words[(_e821 + _e822)];
                        n_2 = _e825;
                    }
                    uint _e826 = n_2;
                    if ((_e826 >= params_2.limits.x)) {
                        continue;
                    }
                    uint _e831 = n_2;
                    Light _e833 = b_lights[_e831];
                    Surface _e834 = s;
                    vec3 _e835 = light_of(_e833, _e834);
                    float _e836 = bright(_e835);
                    uint _e838 = n_2;
                    float _e842 = b_lights[_e838].settings.y;
                    float w_3 = (_e836 * _e842);
                    if ((w_3 <= 0.0)) {
                        continue;
                    }
                    float _e846 = so_far;
                    so_far = (_e846 + w_3);
                    float _e848 = so_far;
                    uint _e850 = j_2;
                    uint _e851 = many;
                    if (((wanted < _e848) || (_e850 == (_e851 - 1u)))) {
                        weight = w_3;
                        uint _e856 = n_2;
                        picked = _e856;
                        c = _e835;
                        break;
                    }
                }
            }
            float _e860 = weight;
            if ((_e860 <= 0.0)) {
                continue;
            }
            uint _e864 = picked;
            Light l_7 = b_lights[_e864];
            visible = -1.0;
            float _e870 = visible;
            if ((_e870 < 0.0)) {
                visible = 1.0;
                if (((l_7.settings.z > 0.5) && casts)) {
                    vec3 _e880 = s.at;
                    vec3 _e882 = s.normal;
                    uint _e886 = seed_1;
                    Aim _e887 = random_target(l_7, (_e880 + (_e882 * 0.02)), _e886);
                    seed_1 = _e887.seed;
                    Surface _e889 = s;
                    bool _e891 = seen_buf25_(params_2, l_7, _e889, _e887.point);
                    if (!(_e891)) {
                        visible = 0.0;
                    }
                }
            }
            vec3 _e894 = sum_1;
            vec3 _e895 = c;
            float _e896 = total_1;
            float _e897 = weight;
            float _e899 = visible;
            sum_1 = (_e894 + (_e895 * ((_e896 / _e897) * _e899)));
        }
    }
    vec3 _e907 = sum_1;
    imageStore(t_result, out_, vec4(clamp((_e907 / vec3(float(params_2.limits.w))), vec3(0.0), vec3(65504.0)), _e92));
    return;
}

)")),
NEMI_COMPUTE_GLSL(R"(bool usable_buf26_(uint count_3, uvec2 sizes) {
    bool local_71 = false;
    bool local_72 = false;
    {
        if (((count_3 == 0u) || (count_3 >= sizes.x))) {
            return false;
        }
        uint _e12 = b_nodes[count_3].info.x;
        if ((_e12 != 2147483648u)) {
            return false;
        }
    }
    {
        uint _e16 = head_of(count_3);
        if (((count_3 == 0u) || (_e16 >= sizes.x))) {
            return false;
        }
        uvec4 info_4 = b_nodes[_e16].info;
        {
            if (true) {
                local_71 = (((((info_4.x != 1095520819u) || (count_3 > 135168u)) || (info_4.y > 65536u)) || (info_4.z > 256u)) || (info_4.w > 6000000u));
            } else {
                local_71 = false;
            }
            bool _e49 = local_71;
            if (_e49) {
                return false;
            }
            if (((((false && (info_4.x != 1095520818u)) || (info_4.y == 0u)) || (info_4.y > sizes.y)) || (info_4.y > (info_4.w / 12u)))) {
                return false;
            }
            if ((info_4.z > ((info_4.w - (info_4.y * 12u)) / 4u))) {
                return false;
            }
            float low_11 = b_nodes[_e16].low.x;
            uint _e91 = info_4.w;
            if ((((info_4.w / 4u) + (((_e91 - 4u * (_e91 / 4u)) != 0u) ? 1u : 0u)) <= ((sizes.x - _e16) - 1u))) {
                bool _e105 = real(low_11);
                local_72 = _e105;
            } else {
                local_72 = false;
            }
            bool _e107 = local_72;
            return ((_e107 && (low_11 >= 0.0)) && (low_11 <= 20.0));
        }
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S2_Node {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct Light {
    vec4 place;
    vec4 colour;
    vec4 way;
    vec4 settings;
    uvec4 what;
};
struct Surface {
    vec3 at;
    vec3 normal;
    vec3 eye;
    vec3 base;
    float metallic;
    float rough;
    float print;
};
struct S3_Screen {
    mat4x4 inverse_;
    vec4 eye;
    vec4 size;
    vec4 origin;
    vec4 cell;
    uvec4 dims;
    uvec4 limits;
    uvec4 control;
    mat4x4 before;
    vec4 before_eye;
    uvec4 sizes;
};
struct S4_Face {
    vec4 right;
    vec4 up;
    vec4 forward;
    vec4 params;
};
struct Aim {
    vec3 point;
    uint seed;
};
struct S2_Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
    vec4 albedo;
};
layout(binding = 0,rgba16f) writeonly uniform highp image2D t_result;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 9) uniform highp sampler2D t_atlas;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 10) uniform highp sampler2DArray t_table;

)"),
NEMI_COMPUTE_GLSL(R"(vec3 luma_arriving(vec4 place_1, vec4 colour, vec4 way_1, vec4 settings_1, uint kind_2, vec3 at, vec3 normal) {
    float angular = 1.0;
    vec3 _e7 = luma_point(place_1, way_1, kind_2, at);
    vec3 to = (_e7 - at);
    float square_1 = dot(to, to);
    float reach = place_1.w;
    if ((((square_1 <= 0.0001) || (square_1 >= (reach * reach))) || (colour.w <= 0.0))) {
        return vec3(0.0);
    }
    vec3 l_5 = (to / vec3(sqrt(square_1)));
    float _e25 = luma_size(settings_1, kind_2);
    float d2_ = max(square_1, (_e25 * _e25));
    float facing_var = max(0.0, dot(normal, l_5));
    if ((facing_var == 0.0)) {
        return vec3(0.0);
    }
    if ((kind_2 == 1u)) {
        float cone_2 = dot(way_1.xyz, -(l_5));
        if ((cone_2 <= way_1.w)) {
            return vec3(0.0);
        }
        if ((settings_1.x > way_1.w)) {
            angular = clamp(((cone_2 - way_1.w) / (settings_1.x - way_1.w)), 0.0, 1.0);
        }
    }
    float left = (1.0 - (d2_ / (reach * reach)));
    float _e65 = angular;
    return (colour.xyz * (((colour.w * facing_var) * _e65) * ((left * left) / (1.0 + d2_))));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool known(vec3 d) {
    bool local_2 = false;
    bool local_3 = false;
    float most = max(max(abs(d.x), abs(d.y)), abs(d.z));
    if (((floatBitsToUint(d.x) & 2147483647u) <= 2139095039u)) {
        local_2 = ((floatBitsToUint(d.y) & 2147483647u) <= 2139095039u);
    } else {
        local_2 = false;
    }
    bool _e24 = local_2;
    if (_e24) {
        local_3 = ((floatBitsToUint(d.z) & 2147483647u) <= 2139095039u);
    } else {
        local_3 = false;
    }
    bool _e34 = local_3;
    return (_e34 && (most > 0.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(int face_of(vec3 d_1) {
    vec3 a = abs(d_1);
    if (((a.x >= a.y) && (a.x >= a.z))) {
        return ((d_1.x >= 0.0) ? 0 : 1);
    }
    if ((a.y >= a.z)) {
        return ((d_1.y >= 0.0) ? 2 : 3);
    }
    return ((d_1.z >= 0.0) ? 4 : 5);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 projected(S4_Face f, vec3 d_2) {
    bool local_4 = false;
    float z = dot(f.forward.xyz, d_2);
    float near = f.params.x;
    float far_2 = f.params.y;
    if (!((f.params.w < 0.0))) {
        local_4 = !((((((z >= near) && (z <= far_2)) && (near > 0.0)) && (far_2 > near)) && (f.params.z > 0.0)));
    } else {
        local_4 = true;
    }
    bool _e31 = local_4;
    if (_e31) {
        return vec4(0.0);
    }
    vec2 uv_2 = (((vec2(dot(f.right.xyz, d_2), dot(f.up.xyz, d_2)) / vec2((z * f.params.z))) * 0.5) + vec2(0.5));
    float depth_5 = ((far_2 / (far_2 - near)) * (1.0 - (near / z)));
    return vec4(uv_2, depth_5, ((((abs(uv_2.x) <= 1000000.0) && (abs(uv_2.y) <= 1000000.0)) && (abs(depth_5) <= 1000000.0)) ? 1.0 : 0.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(float stored(vec4 plan, int layer, ivec2 at_1, highp sampler2D atlas, highp sampler2DArray table) {
    if (((((((layer < 0) || (layer >= 16)) || (at_1.x < 0)) || (at_1.y < 0)) || (at_1.x >= 16384)) || (at_1.y >= 16384))) {
        return -1.0;
    }
    ivec2 page = ivec2((at_1.x / 128), (at_1.y / 128));
    vec4 _e35 = texelFetch(table, ivec3(page, layer), 0);
    vec4 e = floor(((_e35 * 255.0) + vec4(0.5)));
    int slot = (int(e.x) + (int(e.y) * 256));
    int columns = int(plan.x);
    int rows = int(plan.y);
    if ((((((((columns < 1) || (rows < 1)) || (e.w < 128.0)) || (e.z != 0.0)) || (slot < 0)) || (slot >= int(plan.z))) || (slot >= (columns * rows)))) {
        return -1.0;
    }
    int row = (slot / columns);
    int y = (at_1.y - (page.y * 128));
    vec4 _e109 = texelFetch(atlas, ivec2(((((slot - columns * (slot / columns)) * 128) + at_1.x) - (page.x * 128)), ((plan.w > 0.5) ? (((row * 128) + 127) - y) : ((((rows - 1) - row) * 128) + y))), 0);
    float z_1 = _e109.x;
    return (((z_1 >= 0.0) && (z_1 <= 1.0)) ? z_1 : -1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint head_of(uint count_var) {
    return count_var;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool crosses(vec3 from_3, vec3 way_2, vec3 low, vec3 high, float far) {
    float entry = 0.0;
    float leave = 0.0;
    int axis = 0;
    bool local_5 = false;
    if ((((low.x > high.x) || (low.y > high.y)) || (low.z > high.z))) {
        return false;
    }
    leave = far;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e63 = axis;
            axis = (_e63 + 1);
        }
        loop_init = false;
        int _e23 = axis;
        if ((_e23 < 3)) {
        } else {
            break;
        }
        {
            int _e25 = axis;
            float q = from_3[_e25];
            int _e27 = axis;
            float v = way_2[_e27];
            if ((abs(v) < 1e-10)) {
                int _e32 = axis;
                if (!((q < low[_e32]))) {
                    int _e38 = axis;
                    local_5 = (q > high[_e38]);
                } else {
                    local_5 = true;
                }
                bool _e42 = local_5;
                if (_e42) {
                    return false;
                }
                continue;
            }
            int _e44 = axis;
            float a_2 = ((low[_e44] - q) / v);
            int _e48 = axis;
            float b = ((high[_e48] - q) / v);
            float _e52 = entry;
            entry = max(_e52, min(a_2, b));
            float _e55 = leave;
            leave = min(_e55, max(a_2, b));
            float _e58 = entry;
            float _e59 = leave;
            if ((_e58 > _e59)) {
                return false;
            }
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(float half_shadow(S3_Screen params, ivec2 at_2, float far_1, highp sampler2D half_) {
    float sum_2 = 0.0;
    float weight_1 = 0.0;
    int k_1 = 0;
    ivec2 size = ivec2(uvec2(textureSize(half_, 0).xy));
    vec2 h_3 = ((vec2(float(at_2.x), float(at_2.y)) - vec2(float((params.control.y & 1u)), float(((params.control.y >> 1u) & 1u)))) * 0.5);
    vec2 low_1 = floor(h_3);
    vec2 f_1 = (h_3 - low_1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e110 = k_1;
            k_1 = (_e110 + 1);
        }
        loop_init_1 = false;
        int _e36 = k_1;
        if ((_e36 < 16)) {
        } else {
            break;
        }
        {
            int _e38 = k_1;
            int _e43 = k_1;
            ivec2 o = ivec2(((_e38 - 4 * (_e38 / 4)) - 1), ((_e43 / 4) - 1));
            vec4 s_5 = texelFetch(half_, ivec2(min(max((int(low_1.x) + o.x), 0), (size.x - 1)), min(max((int(low_1.y) + o.y), 0), (size.y - 1))), 0);
            float w = ((max(0.0, (1.5 - abs((float(o.x) - f_1.x)))) * max(0.0, (1.5 - abs((float(o.y) - f_1.y))))) + 0.001);
            if (((s_5.x >= 0.0) && (abs((s_5.y - far_1)) < ((0.02 * far_1) + 0.02)))) {
                float _e103 = sum_2;
                sum_2 = (_e103 + (s_5.x * w));
                float _e107 = weight_1;
                weight_1 = (_e107 + w);
            }
        }
    }
    float _e112 = weight_1;
    if ((_e112 > 0.05)) {
        float _e115 = sum_2;
        float _e116 = weight_1;
        return (_e115 / _e116);
    }
    return -1.0;
}

)"),
NEMI_COMPUTE_GLSL(R"(float trace_buf0_(uint count_var_1, vec3 from_4, vec3 way_3, float limit, vec2 cone, bool any_) {
    float best_1 = 0.0;
    float padding = 0.0;
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    int depth_2 = 1;
    uint j_3 = 0u;
    float hit = 0.0;
    best_1 = limit;
    if ((count_var_1 == 0u)) {
        float _e9 = best_1;
        return _e9;
    }
    uint _e10 = head_of(count_var_1);
    while(true) {
        int _e82 = depth_2;
        if ((_e82 > 0)) {
        } else {
            break;
        }
        {
            int _e85 = depth_2;
            depth_2 = (_e85 - 1);
            int _e88 = depth_2;
            uint i_4 = stack[_e88];
            if ((i_4 >= count_var_1)) {
                continue;
            }
            vec4 _e95 = b_nodes[i_4].low;
            vec4 _e100 = b_nodes[i_4].high;
            float _e102 = best_1;
            float _e103 = padding;
            bool _e105 = crosses(from_4, way_3, _e95.xyz, _e100.xyz, (_e102 + _e103));
            if (!(_e105)) {
                continue;
            }
            uvec4 info = b_nodes[i_4].info;
            if ((info.w == 0u)) {
                bool two = (~(info.y) != 0u);
                int _e118 = depth_2;
                if (((_e118 + (two ? 2 : 1)) <= 64)) {
                    if (two) {
                        int _e125 = depth_2;
                        stack[_e125] = info.y;
                        int _e128 = depth_2;
                        depth_2 = (_e128 + 1);
                    }
                    int _e131 = depth_2;
                    stack[_e131] = info.x;
                    int _e134 = depth_2;
                    depth_2 = (_e134 + 1);
                }
                continue;
            }
            uint j_end6_ = (info.z + info.w);
            j_3 = info.z;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    uint _e213 = j_3;
                    j_3 = (_e213 + 1u);
                }
                loop_init_2 = false;
                uint _e143 = j_3;
                if ((_e143 < j_end6_)) {
                } else {
                    break;
                }
                {
                    uint _e146 = j_3;
                    vec4 _e149 = b_triangles[_e146].a;
                    vec3 corner = _e149.xyz;
                    uint _e152 = j_3;
                    vec4 _e155 = b_triangles[_e152].b;
                    vec3 e1_ = (_e155.xyz - corner);
                    uint _e159 = j_3;
                    vec4 _e162 = b_triangles[_e159].c;
                    vec3 e2_ = (_e162.xyz - corner);
                    vec3 p = cross(way_3, e2_);
                    float det = dot(e1_, p);
                    if ((abs(det) < 1e-10)) {
                        continue;
                    }
                    float inverse_1 = (1.0 / det);
                    vec3 s_6 = (from_4 - corner);
                    float u_2 = (dot(s_6, p) * inverse_1);
                    if (((u_2 < -5e-7) || (u_2 > 1.0000005))) {
                        continue;
                    }
                    vec3 q_1 = cross(s_6, e1_);
                    float v_1 = (dot(way_3, q_1) * inverse_1);
                    if (((v_1 < -5e-7) || ((u_2 + v_1) > 1.0000005))) {
                        continue;
                    }
                    hit = (dot(e2_, q_1) * inverse_1);
                    float _e192 = hit;
                    float _e195 = hit;
                    float _e196 = best_1;
                    float _e197 = padding;
                    if (!(((_e192 > 0.001) && (_e195 < (_e196 + _e197))))) {
                        continue;
                    }
                    float _e203 = hit;
                    float _e206 = hit;
                    float _e207 = best_1;
                    if (((_e203 > 0.001) && (_e206 < _e207))) {
                        float _e210 = hit;
                        best_1 = _e210;
                        if (any_) {
                            float _e211 = best_1;
                            return _e211;
                        }
                    }
                }
            }
        }
    }
    float _e215 = best_1;
    return _e215;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool seen_buf1_(S3_Screen params_1, Light l_3, Surface s_3, vec3 target) {
    vec3 from_8 = (s_3.at + (s_3.normal * 0.02));
    vec3 way_5 = (target - from_8);
    float far_3 = length(way_5);
    if ((far_3 <= 0.05)) {
        return true;
    }
    float limit_2 = (far_3 - 0.03);
    float _e25 = luma_size(l_3.settings, l_3.what.z);
    float _e28 = trace_buf0_(params_1.control.x, from_8, (way_5 / vec3(far_3)), limit_2, vec2(s_3.print, _e25), true);
    return (_e28 >= limit_2);
}

)"),
NEMI_COMPUTE_GLSL(R"(void count_buf2_(S3_Screen params_2, uint what) {
    if (false) {
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 numbers4_buf3_(uint i) {
    uint _e5 = b_words[(i * 4u)];
    uint _e13 = b_words[((i * 4u) + 1u)];
    uint _e21 = b_words[((i * 4u) + 2u)];
    uint _e29 = b_words[((i * 4u) + 3u)];
    return vec4(uintBitsToFloat(_e5), uintBitsToFloat(_e13), uintBitsToFloat(_e21), uintBitsToFloat(_e29));
}

)"),
NEMI_COMPUTE_GLSL(R"(S4_Face face_at_buf4_(uint from_5, int i_1) {
    uint row_1 = ((from_5 + 2u) + (uint(i_1) * 4u));
    vec4 _e8 = numbers4_buf3_(row_1);
    vec4 _e11 = numbers4_buf3_((row_1 + 1u));
    vec4 _e14 = numbers4_buf3_((row_1 + 2u));
    vec4 _e17 = numbers4_buf3_((row_1 + 3u));
    return S4_Face(_e8, _e11, _e14, _e17);
}

)"),
NEMI_COMPUTE_GLSL(R"(float through_map_buf5_(uint from_6, vec3 at_3, highp sampler2D atlas_1, highp sampler2DArray table_1) {
    float sum_3 = 0.0;
    float weight_2 = 0.0;
    int i_2 = 0;
    float layer_1 = 0.0;
    ivec2 tap = ivec2(0);
    float depth_3 = 0.0;
    vec4 _e4 = numbers4_buf3_(from_6);
    vec4 _e7 = numbers4_buf3_((from_6 + 1u));
    if (((_e4.w != 1.0) && (_e4.w != 2.0))) {
        return -1.0;
    }
    bool all_round = (_e4.w == 2.0);
    vec3 delta = (at_3 - _e4.xyz);
    bool _e21 = known(delta);
    if ((!(_e21) && (all_round || !((length(delta) >= 0.0))))) {
        return -1.0;
    }
    int _e30 = face_of(delta);
    int face = (all_round ? _e30 : 0);
    S4_Face _e33 = face_at_buf4_(from_6, face);
    vec4 _e34 = projected(_e33, delta);
    if ((((((_e34.w == 0.0) || (_e34.x < 0.0)) || (_e34.y < 0.0)) || (_e34.x > 1.0)) || (_e34.y > 1.0))) {
        return -1.0;
    }
    float far_4 = length(delta);
    vec2 centre = ((_e34.xy * 16384.0) - vec2(0.5));
    vec2 low_2 = floor(centre);
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e194 = i_2;
            i_2 = (_e194 + 1);
        }
        loop_init_3 = false;
        int _e70 = i_2;
        if ((_e70 < 16)) {
        } else {
            break;
        }
        {
            int _e74 = i_2;
            int x_1 = ((int(low_2.x) + (_e74 - 4 * (_e74 / 4))) - 1);
            int _e82 = i_2;
            int y_1 = ((int(low_2.y) + (_e82 / 4)) - 1);
            float w_1 = (max(0.0, (2.0 - abs((float(x_1) - centre.x)))) * max(0.0, (2.0 - abs((float(y_1) - centre.y)))));
            if ((w_1 <= 0.0)) {
                continue;
            }
            layer_1 = _e33.params.w;
            tap = ivec2(x_1, y_1);
            depth_3 = _e34.z;
            if (all_round) {
                vec2 q_2 = ((((vec2(float(x_1), float(y_1)) + vec2(0.5)) * 2.0) / vec2(16384.0)) - vec2(1.0));
                vec3 ray = ((_e33.forward.xyz + (_e33.right.xyz * q_2.x)) + (_e33.up.xyz * q_2.y));
                bool _e140 = known(ray);
                if (!(_e140)) {
                    return -1.0;
                }
                int _e143 = face_of(ray);
                S4_Face _e144 = face_at_buf4_(from_6, _e143);
                vec4 _e147 = projected(_e144, (normalize(ray) * far_4));
                if ((_e147.w == 0.0)) {
                    return -1.0;
                }
                layer_1 = _e144.params.w;
                depth_3 = _e147.z;
                if ((_e143 != face)) {
                    tap = ivec2(int(clamp((_e147.x * 16384.0), 0.0, 16383.0)), int(clamp((_e147.y * 16384.0), 0.0, 16383.0)));
                }
            }
            float _e171 = layer_1;
            ivec2 _e173 = tap;
            float _e174 = stored(_e7, int(_e171), _e173, atlas_1, table_1);
            float _e177 = depth_3;
            float _e180 = depth_3;
            if (((_e174 < 0.0) || !(((_e177 >= 0.0) && (_e180 <= 1.0))))) {
                return -1.0;
            }
            float _e187 = depth_3;
            if ((_e174 >= _e187)) {
                float _e189 = sum_3;
                sum_3 = (_e189 + w_1);
            }
            float _e191 = weight_2;
            weight_2 = (_e191 + w_1);
        }
    }
    float _e196 = weight_2;
    if ((_e196 > 0.0)) {
        float _e199 = sum_3;
        float _e200 = weight_2;
        return (_e199 / _e200);
    }
    return -1.0;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 words4_buf6_(uint i_3) {
    uint _e5 = b_words[(i_3 * 4u)];
    uint _e12 = b_words[((i_3 * 4u) + 1u)];
    uint _e19 = b_words[((i_3 * 4u) + 2u)];
    uint _e26 = b_words[((i_3 * 4u) + 3u)];
    return uvec4(_e5, _e12, _e19, _e26);
}

)"),
NEMI_COMPUTE_GLSL(R"(float known_shadow_buf7_(S3_Screen params_3, uint id_2, Light l_4, Surface s_4, highp sampler2D atlas_2, highp sampler2DArray table_2) {
    if ((l_4.settings.z <= 0.5)) {
        count_buf2_(params_3, 3u);
        return 1.0;
    }
    uint base = params_3.sizes.z;
    uvec4 _e14 = words4_buf6_(base);
    if ((((((_e14.x != 1u) || (_e14.y != params_3.limits.x)) || (id_2 >= _e14.y)) || (_e14.z > 16u)) || (_e14.w != (48u + (32u * _e14.y))))) {
        count_buf2_(params_3, 5u);
        return -1.0;
    }
    uvec4 _e45 = words4_buf6_(((base + 3u) + (id_2 * 2u)));
    uvec4 _e51 = words4_buf6_(((base + 4u) + (id_2 * 2u)));
    if (((((_e45.x != l_4.what.x) || (_e45.y != l_4.what.y)) || (_e51.z != id_2)) || (_e51.w != l_4.what.z))) {
        count_buf2_(params_3, 5u);
        return -1.0;
    }
    if ((_e51.x == 4u)) {
        count_buf2_(params_3, 3u);
        return 1.0;
    }
    if ((((((_e51.x == 2u) || (_e51.x > 4u)) || (_e51.y >= _e14.z)) || (_e51.w > 1u)) || ((_e45.z == 0u) && (_e45.w == 0u)))) {
        count_buf2_(params_3, 2u);
        return -1.0;
    }
    float _e114 = through_map_buf5_(((base + (_e14.w / 16u)) + (_e51.y * 26u)), (s_4.at + (s_4.normal * 0.02)), atlas_2, table_2);
    count_buf2_(params_3, ((_e114 >= 0.0) ? 0u : 1u));
    return _e114;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool usable_buf8_(uint count_var_2, uvec2 sizes) {
    return true;
}

)"),
NEMI_COMPUTE_GLSL((R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    ivec2 pixel = ivec2(0);
    Surface s = Surface(vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    bool every = false;
    uint first = 0u;
    uint many = 0u;
    uint seed = 0u;
    vec3 offset = vec3(0.0);
    uint h = 0u;
    vec3 sum = vec3(0.0);
    vec3 shadowed = vec3(0.0);
    float lit = 0.0;
    float total = 0.0;
    int turn = 0;
    uint j = 0u;
    uint n = 0u;
    float visible = 0.0;
    Aim aim = Aim(vec3(0.0), 0u);
    float share = 0.0;
    float share_1 = -1.0;
    bool local = false;
    vec4 h_1 = vec4(0.0);
    float total_1 = 0.0;
    uint j_1 = 0u;
    uint n_1 = 0u;
    bool local_1 = false;
    uint seed_1 = 0u;
    vec3 sum_1 = vec3(0.0);
    uint k = 0u;
    float so_far = 0.0;
    float weight = 0.0;
    uint picked = 0u;
    vec3 c = vec3(0.0);
    uint j_2 = 0u;
    uint n_2 = 0u;
    float visible_1 = 0.0;
    Aim aim_1 = Aim(vec3(0.0), 0u);
    S3_Screen params_4 = b_params;
    uint i_5 = id.x;
    if ((i_5 >= params_4.limits.z)) {
        return;
    }
    uint _e8 = params_4.control.z;
    ivec2 out_ = ivec2(int((i_5 - _e8 * (i_5 / _e8))), int((i_5 / params_4.control.z)));
    vec4 nothing = vec4(0.0);
    bool _e22 = usable_buf8_(params_4.control.x, params_4.sizes.xy);
    if (!(_e22)) {
        imageStore(t_result, out_, nothing);
        return;
    }
    uint mode = ((params_4.limits.w == 0u) ? params_4.limits.y : 0u);
    pixel = out_;
    if ((mode == 1u)) {
        pixel = ivec2(min(((out_.x * 2) + int((params_4.control.y & 1u))), (int(params_4.size.x) - 1)), min(((out_.y * 2) + int(((params_4.control.y >> 1u) & 1u))), (int(params_4.size.y) - 1)));
    }
    int _e70 = pixel.x;
    int _e73 = pixel.y;
    vec2 uv_3 = ((vec2(float(_e70), float(_e73)) + vec2(0.5)) / params_4.size.xy);
    bool flipped_1 = (params_4.eye.w > 0.5);
    bool from_zero_1 = (params_4.control.w != 0u);
    float _e92 = depth_at(t_depth, uv_3, flipped_1);
    if (((_e92 >= 0.99999) || (_e92 <= 0.0))) {
        imageStore(t_result, out_, nothing);
        return;
    }
    vec4 dark = vec4(0.0, 0.0, 0.0, _e92);
    if ((params_4.limits.x == 0u)) {
        imageStore(t_result, out_, dark);
        return;
    }
    vec3 _e109 = world_at(params_4.inverse_, uv_3, _e92, from_zero_1);
    s = Surface(_e109, vec3(0.0, 1.0, 0.0), vec3(0.0), vec3(0.0), 0.0, 1.0, 0.0);
    {
        vec2 dx = vec2((1.0 / max(params_4.size.z, 1.0)), 0.0);
        vec2 dy = vec2(0.0, (1.0 / max(params_4.size.w, 1.0)));
        float _e150 = depth_at(t_depth, (uv_3 + dx), flipped_1);
        vec3 _e151 = world_at(params_4.inverse_, clamp((uv_3 + dx), vec2(0.0), vec2(1.0)), _e150, from_zero_1);
        vec3 _e153 = s.at;
        vec3 right = (_e151 - _e153);
        float _e165 = depth_at(t_depth, (uv_3 + dy), flipped_1);
        vec3 _e166 = world_at(params_4.inverse_, clamp((uv_3 + dy), vec2(0.0), vec2(1.0)), _e165, from_zero_1);
        vec3 _e168 = s.at;
        vec3 up = (_e166 - _e168);
        vec3 _e175 = s.at;
        vec3 _e177 = facing(cross(right, up), (params_4.eye.xyz - _e175));
        s.normal = _e177;
    }
    uint cells = ((params_4.dims.x * params_4.dims.y) * params_4.dims.z);
    vec3 _e187 = s.at;
    vec3 grid = floor(((_e187 - params_4.origin.xyz) / params_4.cell.xyz));
    ivec3 cell = ivec3(int(grid.x), int(grid.y), int(grid.z));
    every = ((((((cell.x < 0) || (cell.y < 0)) || (cell.z < 0)) || (cell.x >= int(params_4.dims.x))) || (cell.y >= int(params_4.dims.y))) || (cell.z >= int(params_4.dims.z)));
    bool _e236 = every;
    if ((_e236 && (params_4.cell.w > 0.5))) {
        every = false;
    } else {
        bool _e243 = every;
        if (!(_e243)) {
            uint e_1 = ((uint(cell.x) + (params_4.dims.x * (uint(cell.y) + (params_4.dims.y * uint(cell.z))))) * 4u);
            uint _e265 = b_words[e_1];
            first = ((cells * 4u) + _e265);
            uint _e271 = b_words[(e_1 + 1u)];
            many = _e271;
            uint _e276 = b_words[(e_1 + 3u)];
            every = ((_e276 & 1u) != 0u);
        }
    }
    bool _e281 = every;
    if (_e281) {
        many = params_4.limits.x;
    }
    bool casts = (params_4.control.x != 0u);
    if ((params_4.limits.w == 0u)) {
        seed = (((i_5 + 1u) * 2654435761u) ^ ((params_4.control.y + 1u) * 2246822519u));
        uint _e304 = seed;
        if ((_e304 == 0u)) {
            seed = 1u;
        }
        vec3 _e311 = s.at;
        float far_5 = length((params_4.eye.xyz - _e311));
        if ((mode == 1u)) {
            h = (((uint(out_.x) * 73856093u) ^ (uint(out_.y) * 19349663u)) ^ 2654435769u);
            uint _e331 = h;
            if ((_e331 == 0u)) {
                h = 1u;
            }
            uint _e335 = h;
            uint _e336 = next(_e335);
            uint _e337 = next(_e336);
            float _e338 = unit(_e336);
            float _e339 = unit(_e337);
            uint _e340 = next(_e337);
            float _e341 = unit(_e340);
            offset = vec3(_e338, _e339, _e341);
        }
        bool loop_init_4 = true;
        while(true) {
            if (!loop_init_4) {
                int _e517 = turn;
                turn = (_e517 + 1);
            }
            loop_init_4 = false;
            int _e356 = turn;
            if ((_e356 < 2)) {
            } else {
                break;
            }
            {
                uint j_end9_ = many;
                j = 0u;
                bool loop_init_5 = true;
                while(true) {
                    if (!loop_init_5) {
                        uint _e484 = j;
                        j = (_e484 + 1u);
                    }
                    loop_init_5 = false;
                    uint _e361 = j;
                    if ((_e361 < j_end9_)) {
                    } else {
                        break;
                    }
                    {
                        uint _e363 = j;
                        n = _e363;
                        bool _e365 = every;
                        if (!(_e365)) {
                            uint _e368 = first;
                            uint _e369 = j;
                            uint _e372 = b_words[(_e368 + _e369)];
                            n = _e372;
                        }
                        uint _e373 = n;
                        if ((_e373 >= params_4.limits.x)) {
                            continue;
                        }
                        uint _e378 = n;
                        Light l_6 = b_lights[_e378];
                        bool shadow = (l_6.settings.z > 0.5);
                        int _e388 = turn;
                        if ((!(shadow) && ((mode == 1u) || (_e388 == 1)))) {
                            continue;
                        }
                        Surface _e393 = s;
                        vec3 _e394 = light_of(l_6, _e393);
                        if (!((max(_e394.x, max(_e394.y, _e394.z)) > 0.0))) {
                            continue;
                        }
                        float _e403 = bright(_e394);
                        if ((mode == 1u)) {
                            float _e406 = total;
                            total = (_e406 + _e403);
                        }
                        {
                            uint _e408 = n;
                            Surface _e409 = s;
                            float _e412 = known_shadow_buf7_(params_4, _e408, l_6, _e409, t_atlas, t_table);
                            visible = _e412;
                            float _e414 = visible;
                            if ((_e414 >= 0.0)) {
                                vec3 _e417 = sum;
                                float _e418 = visible;
                                sum = (_e417 + (_e394 * _e418));
                                continue;
                            }
                        }
                        if ((shadow && casts)) {
                            int _e424 = turn;
                            if (((mode == 2u) && (_e424 == 0))) {
                                vec3 _e428 = shadowed;
                                shadowed = (_e428 + _e394);
                                continue;
                            }
                            vec3 _e431 = s.at;
                            vec3 _e433 = s.normal;
                            vec3 from_9 = (_e431 + (_e433 * 0.02));
                            vec3 _e441 = luma_point(l_6.place, l_6.way, l_6.what.z, from_9);
                            uint _e442 = seed;
                            aim = Aim(_e441, _e442);
                            if ((mode == 1u)) {
                                vec3 _e448 = offset;
                                uint _e459 = n;
                                vec3 _e469 = target_of(l_6, from_9, fract((_e448 + fract((vec3(0.5) + (vec3(0.8191725, 0.67104363, 0.5497005) * float(((params_4.control.y & 1023u) + (_e459 * 7u)))))))));
                                aim.point = _e469;
                            } else {
                                uint _e470 = seed;
                                Aim _e471 = random_target(l_6, from_9, _e470);
                                aim = _e471;
                                uint _e473 = aim.seed;
                                seed = _e473;
                            }
                            Surface _e474 = s;
                            vec3 _e476 = aim.point;
                            bool _e477 = seen_buf1_(params_4, l_6, _e474, _e476);
                            if (!(_e477)) {
                                continue;
                            }
                        }
                        float _e479 = lit;
                        lit = (_e479 + _e403);
                        vec3 _e481 = sum;
                        sum = (_e481 + _e394);
                    }
                }
                int _e486 = turn;
                float _e493 = shadowed.x;
                float _e495 = shadowed.y;
                float _e497 = shadowed.z;
                if ((((_e486 == 1) || (mode != 2u)) || !((max(_e493, max(_e495, _e497)) > 0.0)))) {
                    break;
                }
                ivec2 _e504 = pixel;
                float _e506 = half_shadow(params_4, _e504, far_5, t_half);
                share = _e506;
                float _e508 = share;
                if ((_e508 >= 0.0)) {
                    vec3 _e511 = sum;
                    vec3 _e512 = shadowed;
                    float _e513 = share;
                    sum = (_e511 + (_e512 * _e513));
                    break;
                }
            }
        }
        if ((mode == 1u)) {
            float _e523 = total;
            if ((_e523 > 0.0)) {
                float _e526 = lit;
                float _e527 = total;
                share_1 = (_e526 / _e527);
            }
            vec3 _e531 = s.at;
            vec4 c_3 = (params_4.before * vec4(_e531, 1.0));
            float _e535 = share_1;
            if ((((_e535 >= 0.0) && (params_4.before_eye.w > 0.5)) && (c_3.w > 1e-5))) {
                vec2 uv_10_ = (((c_3.xy / vec2(c_3.w)) * 0.5) + vec2(0.5));
                if (((uv_10_.x > 0.0) && (uv_10_.y > 0.0))) {
                    local = ((((uv_10_.x >= 0.0) && (uv_10_.y >= 0.0)) && (uv_10_.x < 1.0)) && (uv_10_.y < 1.0));
                } else {
                    local = false;
                }
                bool _e581 = local;
                if (_e581) {
                    ivec2 size_1 = ivec2(uvec2(textureSize(t_half, 0).xy));
                    vec4 _e610 = texelFetch(t_half, ivec2(min(int(((uv_10_.x * params_4.size.x) * 0.5)), (size_1.x - 1)), min(int(((uv_10_.y * params_4.size.y) * 0.5)), (size_1.y - 1))), 0);
                    h_1 = _e610;
                    vec3 _e613 = s.at;
                    float there = length((_e613 - params_4.before_eye.xyz));
                    float _e619 = h_1.x;
                    float _e623 = h_1.y;
)"
R"(                    if (((_e619 >= 0.0) && (abs((_e623 - there)) < ((0.02 * there) + 0.02)))) {
                        float _e633 = h_1.x;
                        float _e634 = share_1;
                        share_1 = mix(_e633, _e634, 0.15);
                    }
                }
            }
            float _e638 = share_1;
            imageStore(t_result, out_, vec4(_e638, far_5, 0.0, 0.0));
            return;
        }
        vec3 _e643 = sum;
        imageStore(t_result, out_, vec4(clamp(_e643, vec3(0.0), vec3(65504.0)), _e92));
        return;
    }
    uint j_end11_ = many;
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            uint _e688 = j_1;
            j_1 = (_e688 + 1u);
        }
        loop_init_6 = false;
        uint _e655 = j_1;
        if ((_e655 < j_end11_)) {
        } else {
            break;
        }
        {
            uint _e657 = j_1;
            n_1 = _e657;
            bool _e659 = every;
            if (!(_e659)) {
                uint _e662 = first;
                uint _e663 = j_1;
                uint _e666 = b_words[(_e662 + _e663)];
                n_1 = _e666;
            }
            uint _e667 = n_1;
            if ((_e667 >= params_4.limits.x)) {
                continue;
            }
            float _e671 = total_1;
            uint _e673 = n_1;
            Light _e675 = b_lights[_e673];
            Surface _e676 = s;
            vec3 _e677 = light_of(_e675, _e676);
            float _e678 = bright(_e677);
            uint _e680 = n_1;
            float _e684 = b_lights[_e680].settings.y;
            total_1 = (_e671 + (_e678 * _e684));
        }
    }
    float x_12_ = total_1;
    float _e691 = total_1;
    if (!(!((_e691 > 0.0)))) {
        local_1 = !(((floatBitsToUint(x_12_) & 2147483647u) <= 2139095039u));
    } else {
        local_1 = true;
    }
    bool _e705 = local_1;
    if (_e705) {
        imageStore(t_result, out_, dark);
        return;
    }
    seed_1 = (((i_5 + 1u) * 747796405u) ^ ((params_4.control.y + 1u) * 2891336453u));
    uint _e719 = seed_1;
    if ((_e719 == 0u)) {
        seed_1 = 1u;
    }
    uint k_end13_ = params_4.limits.w;
    bool loop_init_7 = true;
    while(true) {
        if (!loop_init_7) {
            uint _e847 = k;
            k = (_e847 + 1u);
        }
        loop_init_7 = false;
        uint _e730 = k;
        if ((_e730 < k_end13_)) {
        } else {
            break;
        }
        {
            uint _e732 = seed_1;
            uint _e733 = next(_e732);
            seed_1 = _e733;
            uint _e734 = seed_1;
            float _e735 = unit(_e734);
            float _e736 = total_1;
            float wanted = (_e735 * _e736);
            so_far = 0.0;
            weight = 0.0;
            picked = 0u;
            c = vec3(0.0);
            uint j_end14_ = many;
            j_2 = 0u;
            bool loop_init_8 = true;
            while(true) {
                if (!loop_init_8) {
                    uint _e794 = j_2;
                    j_2 = (_e794 + 1u);
                }
                loop_init_8 = false;
                uint _e750 = j_2;
                if ((_e750 < j_end14_)) {
                } else {
                    break;
                }
                {
                    uint _e752 = j_2;
                    n_2 = _e752;
                    bool _e754 = every;
                    if (!(_e754)) {
                        uint _e757 = first;
                        uint _e758 = j_2;
                        uint _e761 = b_words[(_e757 + _e758)];
                        n_2 = _e761;
                    }
                    uint _e762 = n_2;
                    if ((_e762 >= params_4.limits.x)) {
                        continue;
                    }
                    uint _e767 = n_2;
                    Light _e769 = b_lights[_e767];
                    Surface _e770 = s;
                    vec3 _e771 = light_of(_e769, _e770);
                    float _e772 = bright(_e771);
                    uint _e774 = n_2;
                    float _e778 = b_lights[_e774].settings.y;
                    float w_2 = (_e772 * _e778);
                    if ((w_2 <= 0.0)) {
                        continue;
                    }
                    float _e782 = so_far;
                    so_far = (_e782 + w_2);
                    float _e784 = so_far;
                    uint _e786 = j_2;
                    uint _e787 = many;
                    if (((wanted < _e784) || (_e786 == (_e787 - 1u)))) {
                        weight = w_2;
                        uint _e792 = n_2;
                        picked = _e792;
                        c = _e771;
                        break;
                    }
                }
            }
            float _e796 = weight;
            if ((_e796 <= 0.0)) {
                continue;
            }
            uint _e800 = picked;
            Light l_7 = b_lights[_e800];
            visible_1 = -1.0;
            {
                uint _e805 = picked;
                Surface _e806 = s;
                float _e809 = known_shadow_buf7_(params_4, _e805, l_7, _e806, t_atlas, t_table);
                visible_1 = _e809;
            }
            float _e810 = visible_1;
            if ((_e810 < 0.0)) {
                visible_1 = 1.0;
                if (((l_7.settings.z > 0.5) && casts)) {
                    vec3 _e820 = s.at;
                    vec3 _e822 = s.normal;
                    uint _e826 = seed_1;
                    Aim _e827 = random_target(l_7, (_e820 + (_e822 * 0.02)), _e826);
                    aim_1 = _e827;
                    uint _e830 = aim_1.seed;
                    seed_1 = _e830;
                    Surface _e831 = s;
                    vec3 _e833 = aim_1.point;
                    bool _e834 = seen_buf1_(params_4, l_7, _e831, _e833);
                    if (!(_e834)) {
                        visible_1 = 0.0;
                    }
                }
            }
            vec3 _e837 = sum_1;
            vec3 _e838 = c;
            float _e839 = total_1;
            float _e840 = weight;
            float _e842 = visible_1;
            sum_1 = (_e837 + (_e838 * ((_e839 / _e840) * _e842)));
        }
    }
    vec3 _e850 = sum_1;
    imageStore(t_result, out_, vec4(clamp((_e850 / vec3(float(params_4.limits.w))), vec3(0.0), vec3(65504.0)), _e92));
    return;
}

)")),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) buffer Block1 { uint b_words[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void count_buf1_(S3_Screen params_1, uint what) {
    {
        uint _e11 = atomicAdd(b_words[int(((params_1.sizes.w * 4u) + what))], 1u);
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(bool seen_buf2_(S3_Screen params_2, Light l_3, Surface s_3, vec3 target) {
    vec3 from_8 = (s_3.at + (s_3.normal * 0.02));
    vec3 way_5 = (target - from_8);
    float far_3 = length(way_5);
    if ((far_3 <= 0.05)) {
        return true;
    }
    {
        count_buf1_(params_2, 4u);
    }
    float limit_2 = (far_3 - 0.03);
    float _e25 = luma_size(l_3.settings, l_3.what.z);
    float _e28 = trace_buf0_(params_2.control.x, from_8, (way_5 / vec3(far_3)), limit_2, vec2(s_3.print, _e25), true);
    return (_e28 >= limit_2);
}

)"),
NEMI_COMPUTE_GLSL(R"(float known_shadow_buf7_(S3_Screen params_3, uint id_2, Light l_4, Surface s_4, highp sampler2D atlas_2, highp sampler2DArray table_2) {
    if ((l_4.settings.z <= 0.5)) {
        count_buf1_(params_3, 3u);
        return 1.0;
    }
    uint base = params_3.sizes.z;
    uvec4 _e14 = words4_buf6_(base);
    if ((((((_e14.x != 1u) || (_e14.y != params_3.limits.x)) || (id_2 >= _e14.y)) || (_e14.z > 16u)) || (_e14.w != (48u + (32u * _e14.y))))) {
        count_buf1_(params_3, 5u);
        return -1.0;
    }
    uvec4 _e45 = words4_buf6_(((base + 3u) + (id_2 * 2u)));
    uvec4 _e51 = words4_buf6_(((base + 4u) + (id_2 * 2u)));
    if (((((_e45.x != l_4.what.x) || (_e45.y != l_4.what.y)) || (_e51.z != id_2)) || (_e51.w != l_4.what.z))) {
        count_buf1_(params_3, 5u);
        return -1.0;
    }
    if ((_e51.x == 4u)) {
        count_buf1_(params_3, 3u);
        return 1.0;
    }
    if ((((((_e51.x == 2u) || (_e51.x > 4u)) || (_e51.y >= _e14.z)) || (_e51.w > 1u)) || ((_e45.z == 0u) && (_e45.w == 0u)))) {
        count_buf1_(params_3, 2u);
        return -1.0;
    }
    float _e114 = through_map_buf5_(((base + (_e14.w / 16u)) + (_e51.y * 26u)), (s_4.at + (s_4.normal * 0.02)), atlas_2, table_2);
    count_buf1_(params_3, ((_e114 >= 0.0) ? 0u : 1u));
    return _e114;
}

)"),
NEMI_COMPUTE_GLSL((R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    ivec2 pixel = ivec2(0);
    Surface s = Surface(vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    bool every = false;
    uint first = 0u;
    uint many = 0u;
    uint seed = 0u;
    vec3 offset = vec3(0.0);
    uint h = 0u;
    vec3 sum = vec3(0.0);
    vec3 shadowed = vec3(0.0);
    float lit = 0.0;
    float total = 0.0;
    int turn = 0;
    uint j = 0u;
    uint n = 0u;
    float visible = 0.0;
    Aim aim = Aim(vec3(0.0), 0u);
    float share = 0.0;
    float share_1 = -1.0;
    bool local = false;
    vec4 h_1 = vec4(0.0);
    float total_1 = 0.0;
    uint j_1 = 0u;
    uint n_1 = 0u;
    bool local_1 = false;
    uint seed_1 = 0u;
    vec3 sum_1 = vec3(0.0);
    uint k = 0u;
    float so_far = 0.0;
    float weight = 0.0;
    uint picked = 0u;
    vec3 c = vec3(0.0);
    uint j_2 = 0u;
    uint n_2 = 0u;
    float visible_1 = 0.0;
    Aim aim_1 = Aim(vec3(0.0), 0u);
    S3_Screen params_4 = b_params;
    uint i_5 = id.x;
    if ((i_5 >= params_4.limits.z)) {
        return;
    }
    uint _e8 = params_4.control.z;
    ivec2 out_ = ivec2(int((i_5 - _e8 * (i_5 / _e8))), int((i_5 / params_4.control.z)));
    vec4 nothing = vec4(0.0);
    bool _e22 = usable_buf8_(params_4.control.x, params_4.sizes.xy);
    if (!(_e22)) {
        imageStore(t_result, out_, nothing);
        return;
    }
    uint mode = ((params_4.limits.w == 0u) ? params_4.limits.y : 0u);
    pixel = out_;
    if ((mode == 1u)) {
        pixel = ivec2(min(((out_.x * 2) + int((params_4.control.y & 1u))), (int(params_4.size.x) - 1)), min(((out_.y * 2) + int(((params_4.control.y >> 1u) & 1u))), (int(params_4.size.y) - 1)));
    }
    int _e70 = pixel.x;
    int _e73 = pixel.y;
    vec2 uv_3 = ((vec2(float(_e70), float(_e73)) + vec2(0.5)) / params_4.size.xy);
    bool flipped_1 = (params_4.eye.w > 0.5);
    bool from_zero_1 = (params_4.control.w != 0u);
    float _e92 = depth_at(t_depth, uv_3, flipped_1);
    if (((_e92 >= 0.99999) || (_e92 <= 0.0))) {
        imageStore(t_result, out_, nothing);
        return;
    }
    vec4 dark = vec4(0.0, 0.0, 0.0, _e92);
    if ((params_4.limits.x == 0u)) {
        imageStore(t_result, out_, dark);
        return;
    }
    vec3 _e109 = world_at(params_4.inverse_, uv_3, _e92, from_zero_1);
    s = Surface(_e109, vec3(0.0, 1.0, 0.0), vec3(0.0), vec3(0.0), 0.0, 1.0, 0.0);
    {
        vec2 dx = vec2((1.0 / max(params_4.size.z, 1.0)), 0.0);
        vec2 dy = vec2(0.0, (1.0 / max(params_4.size.w, 1.0)));
        float _e150 = depth_at(t_depth, (uv_3 + dx), flipped_1);
        vec3 _e151 = world_at(params_4.inverse_, clamp((uv_3 + dx), vec2(0.0), vec2(1.0)), _e150, from_zero_1);
        vec3 _e153 = s.at;
        vec3 right = (_e151 - _e153);
        float _e165 = depth_at(t_depth, (uv_3 + dy), flipped_1);
        vec3 _e166 = world_at(params_4.inverse_, clamp((uv_3 + dy), vec2(0.0), vec2(1.0)), _e165, from_zero_1);
        vec3 _e168 = s.at;
        vec3 up = (_e166 - _e168);
        vec3 _e175 = s.at;
        vec3 _e177 = facing(cross(right, up), (params_4.eye.xyz - _e175));
        s.normal = _e177;
    }
    uint cells = ((params_4.dims.x * params_4.dims.y) * params_4.dims.z);
    vec3 _e187 = s.at;
    vec3 grid = floor(((_e187 - params_4.origin.xyz) / params_4.cell.xyz));
    ivec3 cell = ivec3(int(grid.x), int(grid.y), int(grid.z));
    every = ((((((cell.x < 0) || (cell.y < 0)) || (cell.z < 0)) || (cell.x >= int(params_4.dims.x))) || (cell.y >= int(params_4.dims.y))) || (cell.z >= int(params_4.dims.z)));
    bool _e236 = every;
    if ((_e236 && (params_4.cell.w > 0.5))) {
        every = false;
    } else {
        bool _e243 = every;
        if (!(_e243)) {
            uint e_1 = ((uint(cell.x) + (params_4.dims.x * (uint(cell.y) + (params_4.dims.y * uint(cell.z))))) * 4u);
            uint _e265 = b_words[e_1];
            first = ((cells * 4u) + _e265);
            uint _e271 = b_words[(e_1 + 1u)];
            many = _e271;
            uint _e276 = b_words[(e_1 + 3u)];
            every = ((_e276 & 1u) != 0u);
        }
    }
    bool _e281 = every;
    if (_e281) {
        many = params_4.limits.x;
    }
    bool casts = (params_4.control.x != 0u);
    if ((params_4.limits.w == 0u)) {
        seed = (((i_5 + 1u) * 2654435761u) ^ ((params_4.control.y + 1u) * 2246822519u));
        uint _e304 = seed;
        if ((_e304 == 0u)) {
            seed = 1u;
        }
        vec3 _e311 = s.at;
        float far_5 = length((params_4.eye.xyz - _e311));
        if ((mode == 1u)) {
            h = (((uint(out_.x) * 73856093u) ^ (uint(out_.y) * 19349663u)) ^ 2654435769u);
            uint _e331 = h;
            if ((_e331 == 0u)) {
                h = 1u;
            }
            uint _e335 = h;
            uint _e336 = next(_e335);
            uint _e337 = next(_e336);
            float _e338 = unit(_e336);
            float _e339 = unit(_e337);
            uint _e340 = next(_e337);
            float _e341 = unit(_e340);
            offset = vec3(_e338, _e339, _e341);
        }
        bool loop_init_4 = true;
        while(true) {
            if (!loop_init_4) {
                int _e517 = turn;
                turn = (_e517 + 1);
            }
            loop_init_4 = false;
            int _e356 = turn;
            if ((_e356 < 2)) {
            } else {
                break;
            }
            {
                uint j_end9_ = many;
                j = 0u;
                bool loop_init_5 = true;
                while(true) {
                    if (!loop_init_5) {
                        uint _e484 = j;
                        j = (_e484 + 1u);
                    }
                    loop_init_5 = false;
                    uint _e361 = j;
                    if ((_e361 < j_end9_)) {
                    } else {
                        break;
                    }
                    {
                        uint _e363 = j;
                        n = _e363;
                        bool _e365 = every;
                        if (!(_e365)) {
                            uint _e368 = first;
                            uint _e369 = j;
                            uint _e372 = b_words[(_e368 + _e369)];
                            n = _e372;
                        }
                        uint _e373 = n;
                        if ((_e373 >= params_4.limits.x)) {
                            continue;
                        }
                        uint _e378 = n;
                        Light l_6 = b_lights[_e378];
                        bool shadow = (l_6.settings.z > 0.5);
                        int _e388 = turn;
                        if ((!(shadow) && ((mode == 1u) || (_e388 == 1)))) {
                            continue;
                        }
                        Surface _e393 = s;
                        vec3 _e394 = light_of(l_6, _e393);
                        if (!((max(_e394.x, max(_e394.y, _e394.z)) > 0.0))) {
                            continue;
                        }
                        float _e403 = bright(_e394);
                        if ((mode == 1u)) {
                            float _e406 = total;
                            total = (_e406 + _e403);
                        }
                        {
                            uint _e408 = n;
                            Surface _e409 = s;
                            float _e412 = known_shadow_buf7_(params_4, _e408, l_6, _e409, t_atlas, t_table);
                            visible = _e412;
                            float _e414 = visible;
                            if ((_e414 >= 0.0)) {
                                vec3 _e417 = sum;
                                float _e418 = visible;
                                sum = (_e417 + (_e394 * _e418));
                                continue;
                            }
                        }
                        if ((shadow && casts)) {
                            int _e424 = turn;
                            if (((mode == 2u) && (_e424 == 0))) {
                                vec3 _e428 = shadowed;
                                shadowed = (_e428 + _e394);
                                continue;
                            }
                            vec3 _e431 = s.at;
                            vec3 _e433 = s.normal;
                            vec3 from_9 = (_e431 + (_e433 * 0.02));
                            vec3 _e441 = luma_point(l_6.place, l_6.way, l_6.what.z, from_9);
                            uint _e442 = seed;
                            aim = Aim(_e441, _e442);
                            if ((mode == 1u)) {
                                vec3 _e448 = offset;
                                uint _e459 = n;
                                vec3 _e469 = target_of(l_6, from_9, fract((_e448 + fract((vec3(0.5) + (vec3(0.8191725, 0.67104363, 0.5497005) * float(((params_4.control.y & 1023u) + (_e459 * 7u)))))))));
                                aim.point = _e469;
                            } else {
                                uint _e470 = seed;
                                Aim _e471 = random_target(l_6, from_9, _e470);
                                aim = _e471;
                                uint _e473 = aim.seed;
                                seed = _e473;
                            }
                            Surface _e474 = s;
                            vec3 _e476 = aim.point;
                            bool _e477 = seen_buf2_(params_4, l_6, _e474, _e476);
                            if (!(_e477)) {
                                continue;
                            }
                        }
                        float _e479 = lit;
                        lit = (_e479 + _e403);
                        vec3 _e481 = sum;
                        sum = (_e481 + _e394);
                    }
                }
                int _e486 = turn;
                float _e493 = shadowed.x;
                float _e495 = shadowed.y;
                float _e497 = shadowed.z;
                if ((((_e486 == 1) || (mode != 2u)) || !((max(_e493, max(_e495, _e497)) > 0.0)))) {
                    break;
                }
                ivec2 _e504 = pixel;
                float _e506 = half_shadow(params_4, _e504, far_5, t_half);
                share = _e506;
                float _e508 = share;
                if ((_e508 >= 0.0)) {
                    vec3 _e511 = sum;
                    vec3 _e512 = shadowed;
                    float _e513 = share;
                    sum = (_e511 + (_e512 * _e513));
                    break;
                }
            }
        }
        if ((mode == 1u)) {
            float _e523 = total;
            if ((_e523 > 0.0)) {
                float _e526 = lit;
                float _e527 = total;
                share_1 = (_e526 / _e527);
            }
            vec3 _e531 = s.at;
            vec4 c_3 = (params_4.before * vec4(_e531, 1.0));
            float _e535 = share_1;
            if ((((_e535 >= 0.0) && (params_4.before_eye.w > 0.5)) && (c_3.w > 1e-5))) {
                vec2 uv_10_ = (((c_3.xy / vec2(c_3.w)) * 0.5) + vec2(0.5));
                if (((uv_10_.x > 0.0) && (uv_10_.y > 0.0))) {
                    local = ((((uv_10_.x >= 0.0) && (uv_10_.y >= 0.0)) && (uv_10_.x < 1.0)) && (uv_10_.y < 1.0));
                } else {
                    local = false;
                }
                bool _e581 = local;
                if (_e581) {
                    ivec2 size_1 = ivec2(uvec2(textureSize(t_half, 0).xy));
                    vec4 _e610 = texelFetch(t_half, ivec2(min(int(((uv_10_.x * params_4.size.x) * 0.5)), (size_1.x - 1)), min(int(((uv_10_.y * params_4.size.y) * 0.5)), (size_1.y - 1))), 0);
                    h_1 = _e610;
                    vec3 _e613 = s.at;
                    float there = length((_e613 - params_4.before_eye.xyz));
                    float _e619 = h_1.x;
                    float _e623 = h_1.y;
)"
R"(                    if (((_e619 >= 0.0) && (abs((_e623 - there)) < ((0.02 * there) + 0.02)))) {
                        float _e633 = h_1.x;
                        float _e634 = share_1;
                        share_1 = mix(_e633, _e634, 0.15);
                    }
                }
            }
            float _e638 = share_1;
            imageStore(t_result, out_, vec4(_e638, far_5, 0.0, 0.0));
            return;
        }
        vec3 _e643 = sum;
        imageStore(t_result, out_, vec4(clamp(_e643, vec3(0.0), vec3(65504.0)), _e92));
        return;
    }
    uint j_end11_ = many;
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            uint _e688 = j_1;
            j_1 = (_e688 + 1u);
        }
        loop_init_6 = false;
        uint _e655 = j_1;
        if ((_e655 < j_end11_)) {
        } else {
            break;
        }
        {
            uint _e657 = j_1;
            n_1 = _e657;
            bool _e659 = every;
            if (!(_e659)) {
                uint _e662 = first;
                uint _e663 = j_1;
                uint _e666 = b_words[(_e662 + _e663)];
                n_1 = _e666;
            }
            uint _e667 = n_1;
            if ((_e667 >= params_4.limits.x)) {
                continue;
            }
            float _e671 = total_1;
            uint _e673 = n_1;
            Light _e675 = b_lights[_e673];
            Surface _e676 = s;
            vec3 _e677 = light_of(_e675, _e676);
            float _e678 = bright(_e677);
            uint _e680 = n_1;
            float _e684 = b_lights[_e680].settings.y;
            total_1 = (_e671 + (_e678 * _e684));
        }
    }
    float x_12_ = total_1;
    float _e691 = total_1;
    if (!(!((_e691 > 0.0)))) {
        local_1 = !(((floatBitsToUint(x_12_) & 2147483647u) <= 2139095039u));
    } else {
        local_1 = true;
    }
    bool _e705 = local_1;
    if (_e705) {
        imageStore(t_result, out_, dark);
        return;
    }
    seed_1 = (((i_5 + 1u) * 747796405u) ^ ((params_4.control.y + 1u) * 2891336453u));
    uint _e719 = seed_1;
    if ((_e719 == 0u)) {
        seed_1 = 1u;
    }
    uint k_end13_ = params_4.limits.w;
    bool loop_init_7 = true;
    while(true) {
        if (!loop_init_7) {
            uint _e847 = k;
            k = (_e847 + 1u);
        }
        loop_init_7 = false;
        uint _e730 = k;
        if ((_e730 < k_end13_)) {
        } else {
            break;
        }
        {
            uint _e732 = seed_1;
            uint _e733 = next(_e732);
            seed_1 = _e733;
            uint _e734 = seed_1;
            float _e735 = unit(_e734);
            float _e736 = total_1;
            float wanted = (_e735 * _e736);
            so_far = 0.0;
            weight = 0.0;
            picked = 0u;
            c = vec3(0.0);
            uint j_end14_ = many;
            j_2 = 0u;
            bool loop_init_8 = true;
            while(true) {
                if (!loop_init_8) {
                    uint _e794 = j_2;
                    j_2 = (_e794 + 1u);
                }
                loop_init_8 = false;
                uint _e750 = j_2;
                if ((_e750 < j_end14_)) {
                } else {
                    break;
                }
                {
                    uint _e752 = j_2;
                    n_2 = _e752;
                    bool _e754 = every;
                    if (!(_e754)) {
                        uint _e757 = first;
                        uint _e758 = j_2;
                        uint _e761 = b_words[(_e757 + _e758)];
                        n_2 = _e761;
                    }
                    uint _e762 = n_2;
                    if ((_e762 >= params_4.limits.x)) {
                        continue;
                    }
                    uint _e767 = n_2;
                    Light _e769 = b_lights[_e767];
                    Surface _e770 = s;
                    vec3 _e771 = light_of(_e769, _e770);
                    float _e772 = bright(_e771);
                    uint _e774 = n_2;
                    float _e778 = b_lights[_e774].settings.y;
                    float w_2 = (_e772 * _e778);
                    if ((w_2 <= 0.0)) {
                        continue;
                    }
                    float _e782 = so_far;
                    so_far = (_e782 + w_2);
                    float _e784 = so_far;
                    uint _e786 = j_2;
                    uint _e787 = many;
                    if (((wanted < _e784) || (_e786 == (_e787 - 1u)))) {
                        weight = w_2;
                        uint _e792 = n_2;
                        picked = _e792;
                        c = _e771;
                        break;
                    }
                }
            }
            float _e796 = weight;
            if ((_e796 <= 0.0)) {
                continue;
            }
            uint _e800 = picked;
            Light l_7 = b_lights[_e800];
            visible_1 = -1.0;
            {
                uint _e805 = picked;
                Surface _e806 = s;
                float _e809 = known_shadow_buf7_(params_4, _e805, l_7, _e806, t_atlas, t_table);
                visible_1 = _e809;
            }
            float _e810 = visible_1;
            if ((_e810 < 0.0)) {
                visible_1 = 1.0;
                if (((l_7.settings.z > 0.5) && casts)) {
                    vec3 _e820 = s.at;
                    vec3 _e822 = s.normal;
                    uint _e826 = seed_1;
                    Aim _e827 = random_target(l_7, (_e820 + (_e822 * 0.02)), _e826);
                    aim_1 = _e827;
                    uint _e830 = aim_1.seed;
                    seed_1 = _e830;
                    Surface _e831 = s;
                    vec3 _e833 = aim_1.point;
                    bool _e834 = seen_buf2_(params_4, l_7, _e831, _e833);
                    if (!(_e834)) {
                        visible_1 = 0.0;
                    }
                }
            }
            vec3 _e837 = sum_1;
            vec3 _e838 = c;
            float _e839 = total_1;
            float _e840 = weight;
            float _e842 = visible_1;
            sum_1 = (_e837 + (_e838 * ((_e839 / _e840) * _e842)));
        }
    }
    vec3 _e850 = sum_1;
    imageStore(t_result, out_, vec4(clamp((_e850 / vec3(float(params_4.limits.w))), vec3(0.0), vec3(65504.0)), _e92));
    return;
}

)")),
NEMI_COMPUTE_GLSL(R"(vec3 luma_arriving(vec4 place_1, vec4 colour, vec4 way_1, vec4 settings_1, uint kind_2, vec3 at, vec3 normal) {
    float angular = 1.0;
    vec3 _e7 = luma_point(place_1, way_1, kind_2, at);
    vec3 to = (_e7 - at);
    float square = dot(to, to);
    float reach = place_1.w;
    if ((((square <= 0.0001) || (square >= (reach * reach))) || (colour.w <= 0.0))) {
        return vec3(0.0);
    }
    vec3 l_5 = (to / vec3(sqrt(square)));
    float _e25 = luma_size(settings_1, kind_2);
    float d2_ = max(square, (_e25 * _e25));
    float facing = max(0.0, dot(normal, l_5));
    if ((facing == 0.0)) {
        return vec3(0.0);
    }
    if ((kind_2 == 1u)) {
        float cone_2 = dot(way_1.xyz, -(l_5));
        if ((cone_2 <= way_1.w)) {
            return vec3(0.0);
        }
        if ((settings_1.x > way_1.w)) {
            angular = clamp(((cone_2 - way_1.w) / (settings_1.x - way_1.w)), 0.0, 1.0);
        }
    }
    float left = (1.0 - (d2_ / (reach * reach)));
    float _e65 = angular;
    return (colour.xyz * (((colour.w * facing) * _e65) * ((left * left) / (1.0 + d2_))));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 luma_reflected(vec4 place_2, vec4 colour_1, vec4 way_2, vec4 settings_2, uint kind_3, vec3 at_1, vec3 normal_1, vec3 eye, vec3 base, float metallic, float rough) {
    vec3 _e11 = luma_arriving(place_2, colour_1, way_2, settings_2, kind_3, at_1, normal_1);
    if ((((_e11.x <= 0.0) && (_e11.y <= 0.0)) && (_e11.z <= 0.0))) {
        return vec3(0.0);
    }
    vec3 _e25 = luma_point(place_2, way_2, kind_3, at_1);
    vec3 to_1 = (_e25 - at_1);
    float square_1 = dot(to_1, to_1);
    if ((square_1 <= 0.0001)) {
        return vec3(0.0);
    }
    vec3 l_6 = (to_1 / vec3(sqrt(square_1)));
    float ndl = max(dot(normal_1, l_6), 0.0);
    float ndv = max(dot(normal_1, eye), 0.0);
    if (((ndl <= 1e-5) || (ndv <= 1e-5))) {
        return vec3(0.0);
    }
    vec3 middle = (eye + l_6);
    float middle_square = dot(middle, middle);
    if ((middle_square <= 1e-8)) {
        return vec3(0.0);
    }
    vec3 h_2 = (middle / vec3(sqrt(middle_square)));
    float ndh = max(dot(normal_1, h_2), 0.0);
    float vdh = max(dot(eye, h_2), 0.0);
    float narrow = max(0.045, rough);
    float _e65 = luma_size(settings_2, kind_3);
    float alpha = clamp((narrow + ((_e65 / sqrt(square_1)) * 0.5)), 0.045, 1.0);
    float energy = ((narrow * narrow) / (alpha * alpha));
    float a2_ = (((alpha * alpha) * alpha) * alpha);
    float d_3 = (((ndh * ndh) * (a2_ - 1.0)) + 1.0);
    float k_2 = (((alpha + 1.0) * (alpha + 1.0)) * 0.125);
    float shadowing = ((ndl / ((ndl * (1.0 - k_2)) + k_2)) * (ndv / ((ndv * (1.0 - k_2)) + k_2)));
    vec3 f0_ = mix(vec3(0.04), base, metallic);
    vec3 f_1 = (f0_ + ((vec3(1.0) - f0_) * pow(max((1.0 - vdh), 0.0), 5.0)));
    vec3 diffuse = (((base * (1.0 - metallic)) * (vec3(1.0) - f_1)) * 0.31830987);
    return (_e11 * (diffuse + (f_1 * ((((energy * a2_) / ((3.1415927 * d_3) * d_3)) * shadowing) / max(((4.0 * ndl) * ndv), 1e-5)))));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool known(vec3 d) {
    bool local_6 = false;
    bool local_7 = false;
    float most = max(max(abs(d.x), abs(d.y)), abs(d.z));
    if (((floatBitsToUint(d.x) & 2147483647u) <= 2139095039u)) {
        local_6 = ((floatBitsToUint(d.y) & 2147483647u) <= 2139095039u);
    } else {
        local_6 = false;
    }
    bool _e24 = local_6;
    if (_e24) {
        local_7 = ((floatBitsToUint(d.z) & 2147483647u) <= 2139095039u);
    } else {
        local_7 = false;
    }
    bool _e34 = local_7;
    return (_e34 && (most > 0.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 projected(S4_Face f, vec3 d_2) {
    bool local_8 = false;
    float z = dot(f.forward.xyz, d_2);
    float near = f.params.x;
    float far_2 = f.params.y;
    if (!((f.params.w < 0.0))) {
        local_8 = !((((((z >= near) && (z <= far_2)) && (near > 0.0)) && (far_2 > near)) && (f.params.z > 0.0)));
    } else {
        local_8 = true;
    }
    bool _e31 = local_8;
    if (_e31) {
        return vec4(0.0);
    }
    vec2 uv_2 = (((vec2(dot(f.right.xyz, d_2), dot(f.up.xyz, d_2)) / vec2((z * f.params.z))) * 0.5) + vec2(0.5));
    float depth_4 = ((far_2 / (far_2 - near)) * (1.0 - (near / z)));
    return vec4(uv_2, depth_4, ((((abs(uv_2.x) <= 1000000.0) && (abs(uv_2.y) <= 1000000.0)) && (abs(depth_4) <= 1000000.0)) ? 1.0 : 0.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(float stored(vec4 plan, int layer, ivec2 at_2, highp sampler2D atlas, highp sampler2DArray table) {
    if (((((((layer < 0) || (layer >= 16)) || (at_2.x < 0)) || (at_2.y < 0)) || (at_2.x >= 16384)) || (at_2.y >= 16384))) {
        return -1.0;
    }
    ivec2 page = ivec2((at_2.x / 128), (at_2.y / 128));
    vec4 _e35 = texelFetch(table, ivec3(page, layer), 0);
    vec4 e = floor(((_e35 * 255.0) + vec4(0.5)));
    int slot = (int(e.x) + (int(e.y) * 256));
    int columns = int(plan.x);
    int rows = int(plan.y);
    if ((((((((columns < 1) || (rows < 1)) || (e.w < 128.0)) || (e.z != 0.0)) || (slot < 0)) || (slot >= int(plan.z))) || (slot >= (columns * rows)))) {
        return -1.0;
    }
    int row = (slot / columns);
    int y = (at_2.y - (page.y * 128));
    vec4 _e109 = texelFetch(atlas, ivec2(((((slot - columns * (slot / columns)) * 128) + at_2.x) - (page.x * 128)), ((plan.w > 0.5) ? (((row * 128) + 127) - y) : ((((rows - 1) - row) * 128) + y))), 0);
    float z_1 = _e109.x;
    return (((z_1 >= 0.0) && (z_1 <= 1.0)) ? z_1 : -1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool crosses(vec3 from_3, vec3 way_3, vec3 low, vec3 high, float far) {
    float entry = 0.0;
    float leave = 0.0;
    int axis = 0;
    bool local_9 = false;
    if ((((low.x > high.x) || (low.y > high.y)) || (low.z > high.z))) {
        return false;
    }
    leave = far;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e63 = axis;
            axis = (_e63 + 1);
        }
        loop_init = false;
        int _e23 = axis;
        if ((_e23 < 3)) {
        } else {
            break;
        }
        {
            int _e25 = axis;
            float q = from_3[_e25];
            int _e27 = axis;
            float v = way_3[_e27];
            if ((abs(v) < 1e-10)) {
                int _e32 = axis;
                if (!((q < low[_e32]))) {
                    int _e38 = axis;
                    local_9 = (q > high[_e38]);
                } else {
                    local_9 = true;
                }
                bool _e42 = local_9;
                if (_e42) {
                    return false;
                }
                continue;
            }
            int _e44 = axis;
            float a_2 = ((low[_e44] - q) / v);
            int _e48 = axis;
            float b = ((high[_e48] - q) / v);
            float _e52 = entry;
            entry = max(_e52, min(a_2, b));
            float _e55 = leave;
            leave = min(_e55, max(a_2, b));
            float _e58 = entry;
            float _e59 = leave;
            if ((_e58 > _e59)) {
                return false;
            }
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(float half_shadow(S3_Screen params, ivec2 at_3, float far_1, highp sampler2D half_) {
    float sum_2 = 0.0;
    float weight_1 = 0.0;
    int k_1 = 0;
    ivec2 size = ivec2(uvec2(textureSize(half_, 0).xy));
    vec2 h_3 = ((vec2(float(at_3.x), float(at_3.y)) - vec2(float((params.control.y & 1u)), float(((params.control.y >> 1u) & 1u)))) * 0.5);
    vec2 low_1 = floor(h_3);
    vec2 f_2 = (h_3 - low_1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e110 = k_1;
            k_1 = (_e110 + 1);
        }
        loop_init_1 = false;
        int _e36 = k_1;
        if ((_e36 < 16)) {
        } else {
            break;
        }
        {
            int _e38 = k_1;
            int _e43 = k_1;
            ivec2 o = ivec2(((_e38 - 4 * (_e38 / 4)) - 1), ((_e43 / 4) - 1));
            vec4 s_5 = texelFetch(half_, ivec2(min(max((int(low_1.x) + o.x), 0), (size.x - 1)), min(max((int(low_1.y) + o.y), 0), (size.y - 1))), 0);
            float w = ((max(0.0, (1.5 - abs((float(o.x) - f_2.x)))) * max(0.0, (1.5 - abs((float(o.y) - f_2.y))))) + 0.001);
            if (((s_5.x >= 0.0) && (abs((s_5.y - far_1)) < ((0.02 * far_1) + 0.02)))) {
                float _e103 = sum_2;
                sum_2 = (_e103 + (s_5.x * w));
                float _e107 = weight_1;
                weight_1 = (_e107 + w);
            }
        }
    }
    float _e112 = weight_1;
    if ((_e112 > 0.05)) {
        float _e115 = sum_2;
        float _e116 = weight_1;
        return (_e115 / _e116);
    }
    return -1.0;
}

)"),
NEMI_COMPUTE_GLSL(R"(float trace_buf0_(uint count_var_1, vec3 from_4, vec3 way_4, float limit, vec2 cone, bool any_) {
    float best_1 = 0.0;
    float padding = 0.0;
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    int depth_1 = 1;
    uint j_3 = 0u;
    float hit = 0.0;
    best_1 = limit;
    if ((count_var_1 == 0u)) {
        float _e9 = best_1;
        return _e9;
    }
    uint _e10 = head_of(count_var_1);
    while(true) {
        int _e82 = depth_1;
        if ((_e82 > 0)) {
        } else {
            break;
        }
        {
            int _e85 = depth_1;
            depth_1 = (_e85 - 1);
            int _e88 = depth_1;
            uint i_4 = stack[_e88];
            if ((i_4 >= count_var_1)) {
                continue;
            }
            vec4 _e95 = b_nodes[i_4].low;
            vec4 _e100 = b_nodes[i_4].high;
            float _e102 = best_1;
            float _e103 = padding;
            bool _e105 = crosses(from_4, way_4, _e95.xyz, _e100.xyz, (_e102 + _e103));
            if (!(_e105)) {
                continue;
            }
            uvec4 info = b_nodes[i_4].info;
            if ((info.w == 0u)) {
                bool two = (~(info.y) != 0u);
                int _e118 = depth_1;
                if (((_e118 + (two ? 2 : 1)) <= 64)) {
                    if (two) {
                        int _e125 = depth_1;
                        stack[_e125] = info.y;
                        int _e128 = depth_1;
                        depth_1 = (_e128 + 1);
                    }
                    int _e131 = depth_1;
                    stack[_e131] = info.x;
                    int _e134 = depth_1;
                    depth_1 = (_e134 + 1);
                }
                continue;
            }
            uint j_end4_ = (info.z + info.w);
            j_3 = info.z;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    uint _e213 = j_3;
                    j_3 = (_e213 + 1u);
                }
                loop_init_2 = false;
                uint _e143 = j_3;
                if ((_e143 < j_end4_)) {
                } else {
                    break;
                }
                {
                    uint _e146 = j_3;
                    vec4 _e149 = b_triangles[_e146].a;
                    vec3 corner = _e149.xyz;
                    uint _e152 = j_3;
                    vec4 _e155 = b_triangles[_e152].b;
                    vec3 e1_ = (_e155.xyz - corner);
                    uint _e159 = j_3;
                    vec4 _e162 = b_triangles[_e159].c;
                    vec3 e2_ = (_e162.xyz - corner);
                    vec3 p = cross(way_4, e2_);
                    float det = dot(e1_, p);
                    if ((abs(det) < 1e-10)) {
                        continue;
                    }
                    float inverse_ = (1.0 / det);
                    vec3 s_6 = (from_4 - corner);
                    float u_2 = (dot(s_6, p) * inverse_);
                    if (((u_2 < -5e-7) || (u_2 > 1.0000005))) {
                        continue;
                    }
                    vec3 q_1 = cross(s_6, e1_);
                    float v_1 = (dot(way_4, q_1) * inverse_);
                    if (((v_1 < -5e-7) || ((u_2 + v_1) > 1.0000005))) {
                        continue;
                    }
                    hit = (dot(e2_, q_1) * inverse_);
                    float _e192 = hit;
                    float _e195 = hit;
                    float _e196 = best_1;
                    float _e197 = padding;
                    if (!(((_e192 > 0.001) && (_e195 < (_e196 + _e197))))) {
                        continue;
                    }
                    float _e203 = hit;
                    float _e206 = hit;
                    float _e207 = best_1;
                    if (((_e203 > 0.001) && (_e206 < _e207))) {
                        float _e210 = hit;
                        best_1 = _e210;
                        if (any_) {
                            float _e211 = best_1;
                            return _e211;
                        }
                    }
                }
            }
        }
    }
    float _e215 = best_1;
    return _e215;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool seen_buf1_(S3_Screen params_1, Light l_3, Surface s_3, vec3 target) {
    vec3 from_8 = (s_3.at + (s_3.normal * 0.02));
    vec3 way_6 = (target - from_8);
    float far_3 = length(way_6);
    if ((far_3 <= 0.05)) {
        return true;
    }
    float limit_2 = (far_3 - 0.03);
    float _e25 = luma_size(l_3.settings, l_3.what.z);
    float _e28 = trace_buf0_(params_1.control.x, from_8, (way_6 / vec3(far_3)), limit_2, vec2(s_3.print, _e25), true);
    return (_e28 >= limit_2);
}

)"),
NEMI_COMPUTE_GLSL(R"(float through_map_buf5_(uint from_6, vec3 at_4, highp sampler2D atlas_1, highp sampler2DArray table_1) {
    float sum_3 = 0.0;
    float weight_2 = 0.0;
    int i_2 = 0;
    float layer_1 = 0.0;
    ivec2 tap = ivec2(0);
    float depth_2 = 0.0;
    vec4 _e4 = numbers4_buf3_(from_6);
    vec4 _e7 = numbers4_buf3_((from_6 + 1u));
    if (((_e4.w != 1.0) && (_e4.w != 2.0))) {
        return -1.0;
    }
    bool all_round = (_e4.w == 2.0);
    vec3 delta = (at_4 - _e4.xyz);
    bool _e21 = known(delta);
    if ((!(_e21) && (all_round || !((length(delta) >= 0.0))))) {
        return -1.0;
    }
    int _e30 = face_of(delta);
    int face = (all_round ? _e30 : 0);
    S4_Face _e33 = face_at_buf4_(from_6, face);
    vec4 _e34 = projected(_e33, delta);
    if ((((((_e34.w == 0.0) || (_e34.x < 0.0)) || (_e34.y < 0.0)) || (_e34.x > 1.0)) || (_e34.y > 1.0))) {
        return -1.0;
    }
    float far_4 = length(delta);
    vec2 centre = ((_e34.xy * 16384.0) - vec2(0.5));
    vec2 low_2 = floor(centre);
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e194 = i_2;
            i_2 = (_e194 + 1);
        }
        loop_init_3 = false;
        int _e70 = i_2;
        if ((_e70 < 16)) {
        } else {
            break;
        }
        {
            int _e74 = i_2;
            int x_1 = ((int(low_2.x) + (_e74 - 4 * (_e74 / 4))) - 1);
            int _e82 = i_2;
            int y_1 = ((int(low_2.y) + (_e82 / 4)) - 1);
            float w_1 = (max(0.0, (2.0 - abs((float(x_1) - centre.x)))) * max(0.0, (2.0 - abs((float(y_1) - centre.y)))));
            if ((w_1 <= 0.0)) {
                continue;
            }
            layer_1 = _e33.params.w;
            tap = ivec2(x_1, y_1);
            depth_2 = _e34.z;
            if (all_round) {
                vec2 q_2 = ((((vec2(float(x_1), float(y_1)) + vec2(0.5)) * 2.0) / vec2(16384.0)) - vec2(1.0));
                vec3 ray = ((_e33.forward.xyz + (_e33.right.xyz * q_2.x)) + (_e33.up.xyz * q_2.y));
                bool _e140 = known(ray);
                if (!(_e140)) {
                    return -1.0;
                }
                int _e143 = face_of(ray);
                S4_Face _e144 = face_at_buf4_(from_6, _e143);
                vec4 _e147 = projected(_e144, (normalize(ray) * far_4));
                if ((_e147.w == 0.0)) {
                    return -1.0;
                }
                layer_1 = _e144.params.w;
                depth_2 = _e147.z;
                if ((_e143 != face)) {
                    tap = ivec2(int(clamp((_e147.x * 16384.0), 0.0, 16383.0)), int(clamp((_e147.y * 16384.0), 0.0, 16383.0)));
                }
            }
            float _e171 = layer_1;
            ivec2 _e173 = tap;
            float _e174 = stored(_e7, int(_e171), _e173, atlas_1, table_1);
            float _e177 = depth_2;
            float _e180 = depth_2;
            if (((_e174 < 0.0) || !(((_e177 >= 0.0) && (_e180 <= 1.0))))) {
                return -1.0;
            }
            float _e187 = depth_2;
            if ((_e174 >= _e187)) {
                float _e189 = sum_3;
                sum_3 = (_e189 + w_1);
            }
            float _e191 = weight_2;
            weight_2 = (_e191 + w_1);
        }
    }
    float _e196 = weight_2;
    if ((_e196 > 0.0)) {
        float _e199 = sum_3;
        float _e200 = weight_2;
        return (_e199 / _e200);
    }
    return -1.0;
}

)"),
NEMI_COMPUTE_GLSL(R"(float known_shadow_buf7_(S3_Screen params_3, uint id_2, Light l_4, Surface s_4, highp sampler2D atlas_2, highp sampler2DArray table_2) {
    if ((l_4.settings.z <= 0.5)) {
        count_buf2_(params_3, 3u);
        return 1.0;
    }
    uint base_1 = params_3.sizes.z;
    uvec4 _e14 = words4_buf6_(base_1);
    if ((((((_e14.x != 1u) || (_e14.y != params_3.limits.x)) || (id_2 >= _e14.y)) || (_e14.z > 16u)) || (_e14.w != (48u + (32u * _e14.y))))) {
        count_buf2_(params_3, 5u);
        return -1.0;
    }
    uvec4 _e45 = words4_buf6_(((base_1 + 3u) + (id_2 * 2u)));
    uvec4 _e51 = words4_buf6_(((base_1 + 4u) + (id_2 * 2u)));
    if (((((_e45.x != l_4.what.x) || (_e45.y != l_4.what.y)) || (_e51.z != id_2)) || (_e51.w != l_4.what.z))) {
        count_buf2_(params_3, 5u);
        return -1.0;
    }
    if ((_e51.x == 4u)) {
        count_buf2_(params_3, 3u);
        return 1.0;
    }
    if ((((((_e51.x == 2u) || (_e51.x > 4u)) || (_e51.y >= _e14.z)) || (_e51.w > 1u)) || ((_e45.z == 0u) && (_e45.w == 0u)))) {
        count_buf2_(params_3, 2u);
        return -1.0;
    }
    float _e114 = through_map_buf5_(((base_1 + (_e14.w / 16u)) + (_e51.y * 26u)), (s_4.at + (s_4.normal * 0.02)), atlas_2, table_2);
    count_buf2_(params_3, ((_e114 >= 0.0) ? 0u : 1u));
    return _e114;
}

)"),
NEMI_COMPUTE_GLSL((R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    ivec2 pixel = ivec2(0);
    Surface s = Surface(vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool every = false;
    uint first = 0u;
    uint many = 0u;
    uint seed = 0u;
    vec3 offset = vec3(0.0);
    uint h = 0u;
    vec3 sum = vec3(0.0);
    vec3 shadowed = vec3(0.0);
    float lit = 0.0;
    float total = 0.0;
    int turn = 0;
    uint j = 0u;
    uint n = 0u;
    float visible = 0.0;
    Aim aim = Aim(vec3(0.0), 0u);
    float share = 0.0;
    float share_1 = -1.0;
    bool local_4 = false;
    vec4 h_1 = vec4(0.0);
    float total_1 = 0.0;
    uint j_1 = 0u;
    uint n_1 = 0u;
    bool local_5 = false;
    uint seed_1 = 0u;
    vec3 sum_1 = vec3(0.0);
    uint k = 0u;
    float so_far = 0.0;
    float weight = 0.0;
    uint picked = 0u;
    vec3 c = vec3(0.0);
    uint j_2 = 0u;
    uint n_2 = 0u;
    float visible_1 = 0.0;
    Aim aim_1 = Aim(vec3(0.0), 0u);
    S3_Screen params_4 = b_params;
    uint i_5 = id.x;
    if ((i_5 >= params_4.limits.z)) {
        return;
    }
    uint _e8 = params_4.control.z;
    ivec2 out_ = ivec2(int((i_5 - _e8 * (i_5 / _e8))), int((i_5 / params_4.control.z)));
    vec4 nothing = vec4(0.0);
    bool _e22 = usable_buf8_(params_4.control.x, params_4.sizes.xy);
    if (!(_e22)) {
        imageStore(t_result, out_, nothing);
        return;
    }
    uint mode = ((params_4.limits.w == 0u) ? params_4.limits.y : 0u);
    pixel = out_;
    if ((mode == 1u)) {
        pixel = ivec2(min(((out_.x * 2) + int((params_4.control.y & 1u))), (int(params_4.size.x) - 1)), min(((out_.y * 2) + int(((params_4.control.y >> 1u) & 1u))), (int(params_4.size.y) - 1)));
    }
    int _e70 = pixel.x;
    int _e73 = pixel.y;
    vec2 uv_7_ = ((vec2(float(_e70), float(_e73)) + vec2(0.5)) / params_4.size.xy);
    bool flipped_2 = (params_4.eye.w > 0.5);
    bool from_zero_9_ = (params_4.control.w != 0u);
    float _e92 = depth_at(t_depth, uv_7_, flipped_2);
    if (((_e92 >= 0.99999) || (_e92 <= 0.0))) {
        imageStore(t_result, out_, nothing);
        return;
    }
    vec4 dark = vec4(0.0, 0.0, 0.0, _e92);
    if ((params_4.limits.x == 0u)) {
        imageStore(t_result, out_, dark);
        return;
    }
    mat4x4 inverse_6_ = params_4.inverse_;
    vec4 h_10_ = (inverse_6_ * vec4(((uv_7_ * 2.0) - vec2(1.0)), (from_zero_9_ ? _e92 : ((_e92 * 2.0) - 1.0)), 1.0));
    s = Surface(((h_10_.xyz / vec3(max(abs(h_10_.w), 1e-8))) * ((h_10_.w < 0.0) ? -1.0 : 1.0)), vec3(0.0, 1.0, 0.0), vec3(0.0), vec3(0.0), 0.0, 1.0, 0.0);
    {
        float _e152 = depth_at(t_own_depth, uv_7_, flipped_2);
        vec2 _e153 = texture_uv(uv_7_, flipped_2);
        vec4 material = textureLod(t_colours, vec2(_e153), 0.0);
        vec4 v_11_ = textureLod(t_normals, vec2(_e153), 0.0);
        float n2_ = dot(v_11_.xyz, v_11_.xyz);
        vec3 _e168 = s.at;
        vec3 eye_1 = (params_4.eye.xyz - _e168);
        float v2_ = dot(eye_1, eye_1);
        if (!((((_e152 >= 0.99999) || (abs((_e152 - _e92)) > 0.008)) || (n2_ < 0.25)))) {
            if (((floatBitsToUint(v_11_.x) & 2147483647u) <= 2139095039u)) {
                local_1 = ((floatBitsToUint(v_11_.y) & 2147483647u) <= 2139095039u);
            } else {
                local_1 = false;
            }
            bool _e199 = local_1;
            if (_e199) {
                local_2 = ((floatBitsToUint(v_11_.z) & 2147483647u) <= 2139095039u);
            } else {
                local_2 = false;
            }
            bool _e209 = local_2;
            if (_e209) {
                local_3 = ((floatBitsToUint(v_11_.w) & 2147483647u) <= 2139095039u);
            } else {
                local_3 = false;
            }
            bool _e219 = local_3;
            local = !(_e219);
        } else {
            local = true;
        }
        bool _e222 = local;
        if ((_e222 || (v2_ < 1e-8))) {
            imageStore(t_result, out_, dark);
            return;
        }
        s.normal = (v_11_.xyz / vec3(sqrt(n2_)));
        s.eye = (eye_1 / vec3(sqrt(v2_)));
        s.base = clamp(material.xyz, vec3(0.0), vec3(1.0));
        s.metallic = clamp(material.w, 0.0, 1.0);
        s.rough = clamp(v_11_.w, 0.045, 1.0);
    }
    uint cells = ((params_4.dims.x * params_4.dims.y) * params_4.dims.z);
    vec3 _e262 = s.at;
    vec3 grid = floor(((_e262 - params_4.origin.xyz) / params_4.cell.xyz));
    ivec3 cell = ivec3(int(grid.x), int(grid.y), int(grid.z));
    every = ((((((cell.x < 0) || (cell.y < 0)) || (cell.z < 0)) || (cell.x >= int(params_4.dims.x))) || (cell.y >= int(params_4.dims.y))) || (cell.z >= int(params_4.dims.z)));
    bool _e311 = every;
    if ((_e311 && (params_4.cell.w > 0.5))) {
        every = false;
    } else {
        bool _e318 = every;
        if (!(_e318)) {
            uint e_1 = ((uint(cell.x) + (params_4.dims.x * (uint(cell.y) + (params_4.dims.y * uint(cell.z))))) * 4u);
            uint _e340 = b_words[e_1];
            first = ((cells * 4u) + _e340);
            uint _e346 = b_words[(e_1 + 1u)];
            many = _e346;
            uint _e351 = b_words[(e_1 + 3u)];
            every = ((_e351 & 1u) != 0u);
        }
    }
    bool _e356 = every;
    if (_e356) {
        many = params_4.limits.x;
    }
    bool casts = (params_4.control.x != 0u);
    if ((params_4.limits.w == 0u)) {
        seed = (((i_5 + 1u) * 2654435761u) ^ ((params_4.control.y + 1u) * 2246822519u));
        uint _e379 = seed;
        if ((_e379 == 0u)) {
            seed = 1u;
        }
        vec3 _e386 = s.at;
        float far_5 = length((params_4.eye.xyz - _e386));
        if ((mode == 1u)) {
            h = (((uint(out_.x) * 73856093u) ^ (uint(out_.y) * 19349663u)) ^ 2654435769u);
            uint _e406 = h;
            if ((_e406 == 0u)) {
                h = 1u;
            }
            uint _e410 = h;
            uint _e411 = next(_e410);
            uint _e412 = next(_e411);
            float _e413 = unit(_e411);
            float _e414 = unit(_e412);
            uint _e415 = next(_e412);
            float _e416 = unit(_e415);
            offset = vec3(_e413, _e414, _e416);
        }
        bool loop_init_4 = true;
        while(true) {
            if (!loop_init_4) {
                int _e592 = turn;
                turn = (_e592 + 1);
            }
            loop_init_4 = false;
            int _e431 = turn;
            if ((_e431 < 2)) {
            } else {
                break;
            }
            {
                uint j_end13_ = many;
                j = 0u;
                bool loop_init_5 = true;
                while(true) {
                    if (!loop_init_5) {
                        uint _e559 = j;
                        j = (_e559 + 1u);
                    }
                    loop_init_5 = false;
                    uint _e436 = j;
                    if ((_e436 < j_end13_)) {
                    } else {
                        break;
                    }
                    {
                        uint _e438 = j;
                        n = _e438;
                        bool _e440 = every;
                        if (!(_e440)) {
                            uint _e443 = first;
                            uint _e444 = j;
                            uint _e447 = b_words[(_e443 + _e444)];
                            n = _e447;
                        }
                        uint _e448 = n;
                        if ((_e448 >= params_4.limits.x)) {
                            continue;
                        }
                        uint _e453 = n;
                        Light l_7 = b_lights[_e453];
                        bool shadow = (l_7.settings.z > 0.5);
                        int _e463 = turn;
                        if ((!(shadow) && ((mode == 1u) || (_e463 == 1)))) {
                            continue;
                        }
                        Surface _e468 = s;
                        vec3 _e469 = light_of(l_7, _e468);
                        if (!((max(_e469.x, max(_e469.y, _e469.z)) > 0.0))) {
                            continue;
                        }
                        float _e478 = bright(_e469);
                        if ((mode == 1u)) {
                            float _e481 = total;
                            total = (_e481 + _e478);
                        }
                        {
                            uint _e483 = n;
                            Surface _e484 = s;
                            float _e487 = known_shadow_buf7_(params_4, _e483, l_7, _e484, t_atlas, t_table);
                            visible = _e487;
                            float _e489 = visible;
                            if ((_e489 >= 0.0)) {
                                vec3 _e492 = sum;
                                float _e493 = visible;
                                sum = (_e492 + (_e469 * _e493));
                                continue;
                            }
                        }
                        if ((shadow && casts)) {
                            int _e499 = turn;
                            if (((mode == 2u) && (_e499 == 0))) {
                                vec3 _e503 = shadowed;
                                shadowed = (_e503 + _e469);
                                continue;
                            }
                            vec3 _e506 = s.at;
                            vec3 _e508 = s.normal;
                            vec3 from_9 = (_e506 + (_e508 * 0.02));
                            vec3 _e516 = luma_point(l_7.place, l_7.way, l_7.what.z, from_9);
                            uint _e517 = seed;
                            aim = Aim(_e516, _e517);
                            if ((mode == 1u)) {
                                vec3 _e523 = offset;
                                uint _e534 = n;
                                vec3 _e544 = target_of(l_7, from_9, fract((_e523 + fract((vec3(0.5) + (vec3(0.8191725, 0.67104363, 0.5497005) * float(((params_4.control.y & 1023u) + (_e534 * 7u)))))))));
                                aim.point = _e544;
                            } else {
                                uint _e545 = seed;
                                Aim _e546 = random_target(l_7, from_9, _e545);
                                aim = _e546;
                                uint _e548 = aim.seed;
                                seed = _e548;
                            }
                            Surface _e549 = s;
                            vec3 _e551 = aim.point;
                            bool _e552 = seen_buf1_(params_4, l_7, _e549, _e551);
                            if (!(_e552)) {
                                continue;
                            }
                        }
                        float _e554 = lit;
                        lit = (_e554 + _e478);
                        vec3 _e556 = sum;
                        sum = (_e556 + _e469);
                    }
                }
                int _e561 = turn;
                float _e568 = shadowed.x;
                float _e570 = shadowed.y;
                float _e572 = shadowed.z;
                if ((((_e561 == 1) || (mode != 2u)) || !((max(_e568, max(_e570, _e572)) > 0.0)))) {
                    break;
                }
                ivec2 _e579 = pixel;
                float _e581 = half_shadow(params_4, _e579, far_5, t_half);
                share = _e581;
                float _e583 = share;
                if ((_e583 >= 0.0)) {
                    vec3 _e586 = sum;
                    vec3 _e587 = shadowed;
                    float _e588 = share;
                    sum = (_e586 + (_e587 * _e588));
                    break;
                }
            }
        }
        if ((mode == 1u)) {
            float _e598 = total;
            if ((_e598 > 0.0)) {
                float _e601 = lit;
                float _e602 = total;
)"
R"(                share_1 = (_e601 / _e602);
            }
            vec3 _e606 = s.at;
            vec4 c_3 = (params_4.before * vec4(_e606, 1.0));
            float _e610 = share_1;
            if ((((_e610 >= 0.0) && (params_4.before_eye.w > 0.5)) && (c_3.w > 1e-5))) {
                vec2 uv_14_ = (((c_3.xy / vec2(c_3.w)) * 0.5) + vec2(0.5));
                if (((uv_14_.x > 0.0) && (uv_14_.y > 0.0))) {
                    local_4 = ((((uv_14_.x >= 0.0) && (uv_14_.y >= 0.0)) && (uv_14_.x < 1.0)) && (uv_14_.y < 1.0));
                } else {
                    local_4 = false;
                }
                bool _e656 = local_4;
                if (_e656) {
                    ivec2 size_1 = ivec2(uvec2(textureSize(t_half, 0).xy));
                    vec4 _e685 = texelFetch(t_half, ivec2(min(int(((uv_14_.x * params_4.size.x) * 0.5)), (size_1.x - 1)), min(int(((uv_14_.y * params_4.size.y) * 0.5)), (size_1.y - 1))), 0);
                    h_1 = _e685;
                    vec3 _e688 = s.at;
                    float there = length((_e688 - params_4.before_eye.xyz));
                    float _e694 = h_1.x;
                    float _e698 = h_1.y;
                    if (((_e694 >= 0.0) && (abs((_e698 - there)) < ((0.02 * there) + 0.02)))) {
                        float _e708 = h_1.x;
                        float _e709 = share_1;
                        share_1 = mix(_e708, _e709, 0.15);
                    }
                }
            }
            float _e713 = share_1;
            imageStore(t_result, out_, vec4(_e713, far_5, 0.0, 0.0));
            return;
        }
        vec3 _e718 = sum;
        imageStore(t_result, out_, vec4(clamp(_e718, vec3(0.0), vec3(65504.0)), _e92));
        return;
    }
    uint j_end15_ = many;
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            uint _e763 = j_1;
            j_1 = (_e763 + 1u);
        }
        loop_init_6 = false;
        uint _e730 = j_1;
        if ((_e730 < j_end15_)) {
        } else {
            break;
        }
        {
            uint _e732 = j_1;
            n_1 = _e732;
            bool _e734 = every;
            if (!(_e734)) {
                uint _e737 = first;
                uint _e738 = j_1;
                uint _e741 = b_words[(_e737 + _e738)];
                n_1 = _e741;
            }
            uint _e742 = n_1;
            if ((_e742 >= params_4.limits.x)) {
                continue;
            }
            float _e746 = total_1;
            uint _e748 = n_1;
            Light _e750 = b_lights[_e748];
            Surface _e751 = s;
            vec3 _e752 = light_of(_e750, _e751);
            float _e753 = bright(_e752);
            uint _e755 = n_1;
            float _e759 = b_lights[_e755].settings.y;
            total_1 = (_e746 + (_e753 * _e759));
        }
    }
    float x_16_ = total_1;
    float _e766 = total_1;
    if (!(!((_e766 > 0.0)))) {
        local_5 = !(((floatBitsToUint(x_16_) & 2147483647u) <= 2139095039u));
    } else {
        local_5 = true;
    }
    bool _e780 = local_5;
    if (_e780) {
        imageStore(t_result, out_, dark);
        return;
    }
    seed_1 = (((i_5 + 1u) * 747796405u) ^ ((params_4.control.y + 1u) * 2891336453u));
    uint _e794 = seed_1;
    if ((_e794 == 0u)) {
        seed_1 = 1u;
    }
    uint k_end17_ = params_4.limits.w;
    bool loop_init_7 = true;
    while(true) {
        if (!loop_init_7) {
            uint _e922 = k;
            k = (_e922 + 1u);
        }
        loop_init_7 = false;
        uint _e805 = k;
        if ((_e805 < k_end17_)) {
        } else {
            break;
        }
        {
            uint _e807 = seed_1;
            uint _e808 = next(_e807);
            seed_1 = _e808;
            uint _e809 = seed_1;
            float _e810 = unit(_e809);
            float _e811 = total_1;
            float wanted = (_e810 * _e811);
            so_far = 0.0;
            weight = 0.0;
            picked = 0u;
            c = vec3(0.0);
            uint j_end18_ = many;
            j_2 = 0u;
            bool loop_init_8 = true;
            while(true) {
                if (!loop_init_8) {
                    uint _e869 = j_2;
                    j_2 = (_e869 + 1u);
                }
                loop_init_8 = false;
                uint _e825 = j_2;
                if ((_e825 < j_end18_)) {
                } else {
                    break;
                }
                {
                    uint _e827 = j_2;
                    n_2 = _e827;
                    bool _e829 = every;
                    if (!(_e829)) {
                        uint _e832 = first;
                        uint _e833 = j_2;
                        uint _e836 = b_words[(_e832 + _e833)];
                        n_2 = _e836;
                    }
                    uint _e837 = n_2;
                    if ((_e837 >= params_4.limits.x)) {
                        continue;
                    }
                    uint _e842 = n_2;
                    Light _e844 = b_lights[_e842];
                    Surface _e845 = s;
                    vec3 _e846 = light_of(_e844, _e845);
                    float _e847 = bright(_e846);
                    uint _e849 = n_2;
                    float _e853 = b_lights[_e849].settings.y;
                    float w_2 = (_e847 * _e853);
                    if ((w_2 <= 0.0)) {
                        continue;
                    }
                    float _e857 = so_far;
                    so_far = (_e857 + w_2);
                    float _e859 = so_far;
                    uint _e861 = j_2;
                    uint _e862 = many;
                    if (((wanted < _e859) || (_e861 == (_e862 - 1u)))) {
                        weight = w_2;
                        uint _e867 = n_2;
                        picked = _e867;
                        c = _e846;
                        break;
                    }
                }
            }
            float _e871 = weight;
            if ((_e871 <= 0.0)) {
                continue;
            }
            uint _e875 = picked;
            Light l_8 = b_lights[_e875];
            visible_1 = -1.0;
            {
                uint _e880 = picked;
                Surface _e881 = s;
                float _e884 = known_shadow_buf7_(params_4, _e880, l_8, _e881, t_atlas, t_table);
                visible_1 = _e884;
            }
            float _e885 = visible_1;
            if ((_e885 < 0.0)) {
                visible_1 = 1.0;
                if (((l_8.settings.z > 0.5) && casts)) {
                    vec3 _e895 = s.at;
                    vec3 _e897 = s.normal;
                    uint _e901 = seed_1;
                    Aim _e902 = random_target(l_8, (_e895 + (_e897 * 0.02)), _e901);
                    aim_1 = _e902;
                    uint _e905 = aim_1.seed;
                    seed_1 = _e905;
                    Surface _e906 = s;
                    vec3 _e908 = aim_1.point;
                    bool _e909 = seen_buf1_(params_4, l_8, _e906, _e908);
                    if (!(_e909)) {
                        visible_1 = 0.0;
                    }
                }
            }
            vec3 _e912 = sum_1;
            vec3 _e913 = c;
            float _e914 = total_1;
            float _e915 = weight;
            float _e917 = visible_1;
            sum_1 = (_e912 + (_e913 * ((_e914 / _e915) * _e917)));
        }
    }
    vec3 _e925 = sum_1;
    imageStore(t_result, out_, vec4(clamp((_e925 / vec3(float(params_4.limits.w))), vec3(0.0), vec3(65504.0)), _e92));
    return;
}

)")),
NEMI_COMPUTE_GLSL(R"(bool seen_buf2_(S3_Screen params_2, Light l_3, Surface s_3, vec3 target) {
    vec3 from_8 = (s_3.at + (s_3.normal * 0.02));
    vec3 way_6 = (target - from_8);
    float far_3 = length(way_6);
    if ((far_3 <= 0.05)) {
        return true;
    }
    {
        count_buf1_(params_2, 4u);
    }
    float limit_2 = (far_3 - 0.03);
    float _e25 = luma_size(l_3.settings, l_3.what.z);
    float _e28 = trace_buf0_(params_2.control.x, from_8, (way_6 / vec3(far_3)), limit_2, vec2(s_3.print, _e25), true);
    return (_e28 >= limit_2);
}

)"),
NEMI_COMPUTE_GLSL(R"(float known_shadow_buf7_(S3_Screen params_3, uint id_2, Light l_4, Surface s_4, highp sampler2D atlas_2, highp sampler2DArray table_2) {
    if ((l_4.settings.z <= 0.5)) {
        count_buf1_(params_3, 3u);
        return 1.0;
    }
    uint base_1 = params_3.sizes.z;
    uvec4 _e14 = words4_buf6_(base_1);
    if ((((((_e14.x != 1u) || (_e14.y != params_3.limits.x)) || (id_2 >= _e14.y)) || (_e14.z > 16u)) || (_e14.w != (48u + (32u * _e14.y))))) {
        count_buf1_(params_3, 5u);
        return -1.0;
    }
    uvec4 _e45 = words4_buf6_(((base_1 + 3u) + (id_2 * 2u)));
    uvec4 _e51 = words4_buf6_(((base_1 + 4u) + (id_2 * 2u)));
    if (((((_e45.x != l_4.what.x) || (_e45.y != l_4.what.y)) || (_e51.z != id_2)) || (_e51.w != l_4.what.z))) {
        count_buf1_(params_3, 5u);
        return -1.0;
    }
    if ((_e51.x == 4u)) {
        count_buf1_(params_3, 3u);
        return 1.0;
    }
    if ((((((_e51.x == 2u) || (_e51.x > 4u)) || (_e51.y >= _e14.z)) || (_e51.w > 1u)) || ((_e45.z == 0u) && (_e45.w == 0u)))) {
        count_buf1_(params_3, 2u);
        return -1.0;
    }
    float _e114 = through_map_buf5_(((base_1 + (_e14.w / 16u)) + (_e51.y * 26u)), (s_4.at + (s_4.normal * 0.02)), atlas_2, table_2);
    count_buf1_(params_3, ((_e114 >= 0.0) ? 0u : 1u));
    return _e114;
}

)"),
NEMI_COMPUTE_GLSL((R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    ivec2 pixel = ivec2(0);
    Surface s = Surface(vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool every = false;
    uint first = 0u;
    uint many = 0u;
    uint seed = 0u;
    vec3 offset = vec3(0.0);
    uint h = 0u;
    vec3 sum = vec3(0.0);
    vec3 shadowed = vec3(0.0);
    float lit = 0.0;
    float total = 0.0;
    int turn = 0;
    uint j = 0u;
    uint n = 0u;
    float visible = 0.0;
    Aim aim = Aim(vec3(0.0), 0u);
    float share = 0.0;
    float share_1 = -1.0;
    bool local_4 = false;
    vec4 h_1 = vec4(0.0);
    float total_1 = 0.0;
    uint j_1 = 0u;
    uint n_1 = 0u;
    bool local_5 = false;
    uint seed_1 = 0u;
    vec3 sum_1 = vec3(0.0);
    uint k = 0u;
    float so_far = 0.0;
    float weight = 0.0;
    uint picked = 0u;
    vec3 c = vec3(0.0);
    uint j_2 = 0u;
    uint n_2 = 0u;
    float visible_1 = 0.0;
    Aim aim_1 = Aim(vec3(0.0), 0u);
    S3_Screen params_4 = b_params;
    uint i_5 = id.x;
    if ((i_5 >= params_4.limits.z)) {
        return;
    }
    uint _e8 = params_4.control.z;
    ivec2 out_ = ivec2(int((i_5 - _e8 * (i_5 / _e8))), int((i_5 / params_4.control.z)));
    vec4 nothing = vec4(0.0);
    bool _e22 = usable_buf8_(params_4.control.x, params_4.sizes.xy);
    if (!(_e22)) {
        imageStore(t_result, out_, nothing);
        return;
    }
    uint mode = ((params_4.limits.w == 0u) ? params_4.limits.y : 0u);
    pixel = out_;
    if ((mode == 1u)) {
        pixel = ivec2(min(((out_.x * 2) + int((params_4.control.y & 1u))), (int(params_4.size.x) - 1)), min(((out_.y * 2) + int(((params_4.control.y >> 1u) & 1u))), (int(params_4.size.y) - 1)));
    }
    int _e70 = pixel.x;
    int _e73 = pixel.y;
    vec2 uv_7_ = ((vec2(float(_e70), float(_e73)) + vec2(0.5)) / params_4.size.xy);
    bool flipped_2 = (params_4.eye.w > 0.5);
    bool from_zero_9_ = (params_4.control.w != 0u);
    float _e92 = depth_at(t_depth, uv_7_, flipped_2);
    if (((_e92 >= 0.99999) || (_e92 <= 0.0))) {
        imageStore(t_result, out_, nothing);
        return;
    }
    vec4 dark = vec4(0.0, 0.0, 0.0, _e92);
    if ((params_4.limits.x == 0u)) {
        imageStore(t_result, out_, dark);
        return;
    }
    mat4x4 inverse_6_ = params_4.inverse_;
    vec4 h_10_ = (inverse_6_ * vec4(((uv_7_ * 2.0) - vec2(1.0)), (from_zero_9_ ? _e92 : ((_e92 * 2.0) - 1.0)), 1.0));
    s = Surface(((h_10_.xyz / vec3(max(abs(h_10_.w), 1e-8))) * ((h_10_.w < 0.0) ? -1.0 : 1.0)), vec3(0.0, 1.0, 0.0), vec3(0.0), vec3(0.0), 0.0, 1.0, 0.0);
    {
        float _e152 = depth_at(t_own_depth, uv_7_, flipped_2);
        vec2 _e153 = texture_uv(uv_7_, flipped_2);
        vec4 material = textureLod(t_colours, vec2(_e153), 0.0);
        vec4 v_11_ = textureLod(t_normals, vec2(_e153), 0.0);
        float n2_ = dot(v_11_.xyz, v_11_.xyz);
        vec3 _e168 = s.at;
        vec3 eye_1 = (params_4.eye.xyz - _e168);
        float v2_ = dot(eye_1, eye_1);
        if (!((((_e152 >= 0.99999) || (abs((_e152 - _e92)) > 0.008)) || (n2_ < 0.25)))) {
            if (((floatBitsToUint(v_11_.x) & 2147483647u) <= 2139095039u)) {
                local_1 = ((floatBitsToUint(v_11_.y) & 2147483647u) <= 2139095039u);
            } else {
                local_1 = false;
            }
            bool _e199 = local_1;
            if (_e199) {
                local_2 = ((floatBitsToUint(v_11_.z) & 2147483647u) <= 2139095039u);
            } else {
                local_2 = false;
            }
            bool _e209 = local_2;
            if (_e209) {
                local_3 = ((floatBitsToUint(v_11_.w) & 2147483647u) <= 2139095039u);
            } else {
                local_3 = false;
            }
            bool _e219 = local_3;
            local = !(_e219);
        } else {
            local = true;
        }
        bool _e222 = local;
        if ((_e222 || (v2_ < 1e-8))) {
            imageStore(t_result, out_, dark);
            return;
        }
        s.normal = (v_11_.xyz / vec3(sqrt(n2_)));
        s.eye = (eye_1 / vec3(sqrt(v2_)));
        s.base = clamp(material.xyz, vec3(0.0), vec3(1.0));
        s.metallic = clamp(material.w, 0.0, 1.0);
        s.rough = clamp(v_11_.w, 0.045, 1.0);
    }
    uint cells = ((params_4.dims.x * params_4.dims.y) * params_4.dims.z);
    vec3 _e262 = s.at;
    vec3 grid = floor(((_e262 - params_4.origin.xyz) / params_4.cell.xyz));
    ivec3 cell = ivec3(int(grid.x), int(grid.y), int(grid.z));
    every = ((((((cell.x < 0) || (cell.y < 0)) || (cell.z < 0)) || (cell.x >= int(params_4.dims.x))) || (cell.y >= int(params_4.dims.y))) || (cell.z >= int(params_4.dims.z)));
    bool _e311 = every;
    if ((_e311 && (params_4.cell.w > 0.5))) {
        every = false;
    } else {
        bool _e318 = every;
        if (!(_e318)) {
            uint e_1 = ((uint(cell.x) + (params_4.dims.x * (uint(cell.y) + (params_4.dims.y * uint(cell.z))))) * 4u);
            uint _e340 = b_words[e_1];
            first = ((cells * 4u) + _e340);
            uint _e346 = b_words[(e_1 + 1u)];
            many = _e346;
            uint _e351 = b_words[(e_1 + 3u)];
            every = ((_e351 & 1u) != 0u);
        }
    }
    bool _e356 = every;
    if (_e356) {
        many = params_4.limits.x;
    }
    bool casts = (params_4.control.x != 0u);
    if ((params_4.limits.w == 0u)) {
        seed = (((i_5 + 1u) * 2654435761u) ^ ((params_4.control.y + 1u) * 2246822519u));
        uint _e379 = seed;
        if ((_e379 == 0u)) {
            seed = 1u;
        }
        vec3 _e386 = s.at;
        float far_5 = length((params_4.eye.xyz - _e386));
        if ((mode == 1u)) {
            h = (((uint(out_.x) * 73856093u) ^ (uint(out_.y) * 19349663u)) ^ 2654435769u);
            uint _e406 = h;
            if ((_e406 == 0u)) {
                h = 1u;
            }
            uint _e410 = h;
            uint _e411 = next(_e410);
            uint _e412 = next(_e411);
            float _e413 = unit(_e411);
            float _e414 = unit(_e412);
            uint _e415 = next(_e412);
            float _e416 = unit(_e415);
            offset = vec3(_e413, _e414, _e416);
        }
        bool loop_init_4 = true;
        while(true) {
            if (!loop_init_4) {
                int _e592 = turn;
                turn = (_e592 + 1);
            }
            loop_init_4 = false;
            int _e431 = turn;
            if ((_e431 < 2)) {
            } else {
                break;
            }
            {
                uint j_end13_ = many;
                j = 0u;
                bool loop_init_5 = true;
                while(true) {
                    if (!loop_init_5) {
                        uint _e559 = j;
                        j = (_e559 + 1u);
                    }
                    loop_init_5 = false;
                    uint _e436 = j;
                    if ((_e436 < j_end13_)) {
                    } else {
                        break;
                    }
                    {
                        uint _e438 = j;
                        n = _e438;
                        bool _e440 = every;
                        if (!(_e440)) {
                            uint _e443 = first;
                            uint _e444 = j;
                            uint _e447 = b_words[(_e443 + _e444)];
                            n = _e447;
                        }
                        uint _e448 = n;
                        if ((_e448 >= params_4.limits.x)) {
                            continue;
                        }
                        uint _e453 = n;
                        Light l_7 = b_lights[_e453];
                        bool shadow = (l_7.settings.z > 0.5);
                        int _e463 = turn;
                        if ((!(shadow) && ((mode == 1u) || (_e463 == 1)))) {
                            continue;
                        }
                        Surface _e468 = s;
                        vec3 _e469 = light_of(l_7, _e468);
                        if (!((max(_e469.x, max(_e469.y, _e469.z)) > 0.0))) {
                            continue;
                        }
                        float _e478 = bright(_e469);
                        if ((mode == 1u)) {
                            float _e481 = total;
                            total = (_e481 + _e478);
                        }
                        {
                            uint _e483 = n;
                            Surface _e484 = s;
                            float _e487 = known_shadow_buf7_(params_4, _e483, l_7, _e484, t_atlas, t_table);
                            visible = _e487;
                            float _e489 = visible;
                            if ((_e489 >= 0.0)) {
                                vec3 _e492 = sum;
                                float _e493 = visible;
                                sum = (_e492 + (_e469 * _e493));
                                continue;
                            }
                        }
                        if ((shadow && casts)) {
                            int _e499 = turn;
                            if (((mode == 2u) && (_e499 == 0))) {
                                vec3 _e503 = shadowed;
                                shadowed = (_e503 + _e469);
                                continue;
                            }
                            vec3 _e506 = s.at;
                            vec3 _e508 = s.normal;
                            vec3 from_9 = (_e506 + (_e508 * 0.02));
                            vec3 _e516 = luma_point(l_7.place, l_7.way, l_7.what.z, from_9);
                            uint _e517 = seed;
                            aim = Aim(_e516, _e517);
                            if ((mode == 1u)) {
                                vec3 _e523 = offset;
                                uint _e534 = n;
                                vec3 _e544 = target_of(l_7, from_9, fract((_e523 + fract((vec3(0.5) + (vec3(0.8191725, 0.67104363, 0.5497005) * float(((params_4.control.y & 1023u) + (_e534 * 7u)))))))));
                                aim.point = _e544;
                            } else {
                                uint _e545 = seed;
                                Aim _e546 = random_target(l_7, from_9, _e545);
                                aim = _e546;
                                uint _e548 = aim.seed;
                                seed = _e548;
                            }
                            Surface _e549 = s;
                            vec3 _e551 = aim.point;
                            bool _e552 = seen_buf2_(params_4, l_7, _e549, _e551);
                            if (!(_e552)) {
                                continue;
                            }
                        }
                        float _e554 = lit;
                        lit = (_e554 + _e478);
                        vec3 _e556 = sum;
                        sum = (_e556 + _e469);
                    }
                }
                int _e561 = turn;
                float _e568 = shadowed.x;
                float _e570 = shadowed.y;
                float _e572 = shadowed.z;
                if ((((_e561 == 1) || (mode != 2u)) || !((max(_e568, max(_e570, _e572)) > 0.0)))) {
                    break;
                }
                ivec2 _e579 = pixel;
                float _e581 = half_shadow(params_4, _e579, far_5, t_half);
                share = _e581;
                float _e583 = share;
                if ((_e583 >= 0.0)) {
                    vec3 _e586 = sum;
                    vec3 _e587 = shadowed;
                    float _e588 = share;
                    sum = (_e586 + (_e587 * _e588));
                    break;
                }
            }
        }
        if ((mode == 1u)) {
            float _e598 = total;
            if ((_e598 > 0.0)) {
                float _e601 = lit;
                float _e602 = total;
)"
R"(                share_1 = (_e601 / _e602);
            }
            vec3 _e606 = s.at;
            vec4 c_3 = (params_4.before * vec4(_e606, 1.0));
            float _e610 = share_1;
            if ((((_e610 >= 0.0) && (params_4.before_eye.w > 0.5)) && (c_3.w > 1e-5))) {
                vec2 uv_14_ = (((c_3.xy / vec2(c_3.w)) * 0.5) + vec2(0.5));
                if (((uv_14_.x > 0.0) && (uv_14_.y > 0.0))) {
                    local_4 = ((((uv_14_.x >= 0.0) && (uv_14_.y >= 0.0)) && (uv_14_.x < 1.0)) && (uv_14_.y < 1.0));
                } else {
                    local_4 = false;
                }
                bool _e656 = local_4;
                if (_e656) {
                    ivec2 size_1 = ivec2(uvec2(textureSize(t_half, 0).xy));
                    vec4 _e685 = texelFetch(t_half, ivec2(min(int(((uv_14_.x * params_4.size.x) * 0.5)), (size_1.x - 1)), min(int(((uv_14_.y * params_4.size.y) * 0.5)), (size_1.y - 1))), 0);
                    h_1 = _e685;
                    vec3 _e688 = s.at;
                    float there = length((_e688 - params_4.before_eye.xyz));
                    float _e694 = h_1.x;
                    float _e698 = h_1.y;
                    if (((_e694 >= 0.0) && (abs((_e698 - there)) < ((0.02 * there) + 0.02)))) {
                        float _e708 = h_1.x;
                        float _e709 = share_1;
                        share_1 = mix(_e708, _e709, 0.15);
                    }
                }
            }
            float _e713 = share_1;
            imageStore(t_result, out_, vec4(_e713, far_5, 0.0, 0.0));
            return;
        }
        vec3 _e718 = sum;
        imageStore(t_result, out_, vec4(clamp(_e718, vec3(0.0), vec3(65504.0)), _e92));
        return;
    }
    uint j_end15_ = many;
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            uint _e763 = j_1;
            j_1 = (_e763 + 1u);
        }
        loop_init_6 = false;
        uint _e730 = j_1;
        if ((_e730 < j_end15_)) {
        } else {
            break;
        }
        {
            uint _e732 = j_1;
            n_1 = _e732;
            bool _e734 = every;
            if (!(_e734)) {
                uint _e737 = first;
                uint _e738 = j_1;
                uint _e741 = b_words[(_e737 + _e738)];
                n_1 = _e741;
            }
            uint _e742 = n_1;
            if ((_e742 >= params_4.limits.x)) {
                continue;
            }
            float _e746 = total_1;
            uint _e748 = n_1;
            Light _e750 = b_lights[_e748];
            Surface _e751 = s;
            vec3 _e752 = light_of(_e750, _e751);
            float _e753 = bright(_e752);
            uint _e755 = n_1;
            float _e759 = b_lights[_e755].settings.y;
            total_1 = (_e746 + (_e753 * _e759));
        }
    }
    float x_16_ = total_1;
    float _e766 = total_1;
    if (!(!((_e766 > 0.0)))) {
        local_5 = !(((floatBitsToUint(x_16_) & 2147483647u) <= 2139095039u));
    } else {
        local_5 = true;
    }
    bool _e780 = local_5;
    if (_e780) {
        imageStore(t_result, out_, dark);
        return;
    }
    seed_1 = (((i_5 + 1u) * 747796405u) ^ ((params_4.control.y + 1u) * 2891336453u));
    uint _e794 = seed_1;
    if ((_e794 == 0u)) {
        seed_1 = 1u;
    }
    uint k_end17_ = params_4.limits.w;
    bool loop_init_7 = true;
    while(true) {
        if (!loop_init_7) {
            uint _e922 = k;
            k = (_e922 + 1u);
        }
        loop_init_7 = false;
        uint _e805 = k;
        if ((_e805 < k_end17_)) {
        } else {
            break;
        }
        {
            uint _e807 = seed_1;
            uint _e808 = next(_e807);
            seed_1 = _e808;
            uint _e809 = seed_1;
            float _e810 = unit(_e809);
            float _e811 = total_1;
            float wanted = (_e810 * _e811);
            so_far = 0.0;
            weight = 0.0;
            picked = 0u;
            c = vec3(0.0);
            uint j_end18_ = many;
            j_2 = 0u;
            bool loop_init_8 = true;
            while(true) {
                if (!loop_init_8) {
                    uint _e869 = j_2;
                    j_2 = (_e869 + 1u);
                }
                loop_init_8 = false;
                uint _e825 = j_2;
                if ((_e825 < j_end18_)) {
                } else {
                    break;
                }
                {
                    uint _e827 = j_2;
                    n_2 = _e827;
                    bool _e829 = every;
                    if (!(_e829)) {
                        uint _e832 = first;
                        uint _e833 = j_2;
                        uint _e836 = b_words[(_e832 + _e833)];
                        n_2 = _e836;
                    }
                    uint _e837 = n_2;
                    if ((_e837 >= params_4.limits.x)) {
                        continue;
                    }
                    uint _e842 = n_2;
                    Light _e844 = b_lights[_e842];
                    Surface _e845 = s;
                    vec3 _e846 = light_of(_e844, _e845);
                    float _e847 = bright(_e846);
                    uint _e849 = n_2;
                    float _e853 = b_lights[_e849].settings.y;
                    float w_2 = (_e847 * _e853);
                    if ((w_2 <= 0.0)) {
                        continue;
                    }
                    float _e857 = so_far;
                    so_far = (_e857 + w_2);
                    float _e859 = so_far;
                    uint _e861 = j_2;
                    uint _e862 = many;
                    if (((wanted < _e859) || (_e861 == (_e862 - 1u)))) {
                        weight = w_2;
                        uint _e867 = n_2;
                        picked = _e867;
                        c = _e846;
                        break;
                    }
                }
            }
            float _e871 = weight;
            if ((_e871 <= 0.0)) {
                continue;
            }
            uint _e875 = picked;
            Light l_8 = b_lights[_e875];
            visible_1 = -1.0;
            {
                uint _e880 = picked;
                Surface _e881 = s;
                float _e884 = known_shadow_buf7_(params_4, _e880, l_8, _e881, t_atlas, t_table);
                visible_1 = _e884;
            }
            float _e885 = visible_1;
            if ((_e885 < 0.0)) {
                visible_1 = 1.0;
                if (((l_8.settings.z > 0.5) && casts)) {
                    vec3 _e895 = s.at;
                    vec3 _e897 = s.normal;
                    uint _e901 = seed_1;
                    Aim _e902 = random_target(l_8, (_e895 + (_e897 * 0.02)), _e901);
                    aim_1 = _e902;
                    uint _e905 = aim_1.seed;
                    seed_1 = _e905;
                    Surface _e906 = s;
                    vec3 _e908 = aim_1.point;
                    bool _e909 = seen_buf2_(params_4, l_8, _e906, _e908);
                    if (!(_e909)) {
                        visible_1 = 0.0;
                    }
                }
            }
            vec3 _e912 = sum_1;
            vec3 _e913 = c;
            float _e914 = total_1;
            float _e915 = weight;
            float _e917 = visible_1;
            sum_1 = (_e912 + (_e913 * ((_e914 / _e915) * _e917)));
        }
    }
    vec3 _e925 = sum_1;
    imageStore(t_result, out_, vec4(clamp((_e925 / vec3(float(params_4.limits.w))), vec3(0.0), vec3(65504.0)), _e92));
    return;
}

)"))};

inline Kernel direct() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27}), 4, 64, 1, 1, 7};
}

inline Kernel directShaded() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 29, 11, 12, 13, 14, 30, 31, 32, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 33}),
            joined(kGlsl, {0, 1, 2, 28, 29, 30, 3, 4, 5, 6, 7, 8, 31, 32, 12, 13, 14, 15, 33, 34, 35, 18, 19, 20, 21, 36, 37, 38, 39, 26, 40}), 4, 64, 1, 1, 7};
}

inline Kernel directShadedStatus() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 29, 11, 12, 13, 14, 30, 31, 32, 17, 18, 19, 34, 21, 22, 23, 24, 25, 26, 35, 33}),
            joined(kGlsl, {0, 1, 2, 28, 29, 30, 3, 4, 5, 6, 7, 8, 31, 32, 12, 13, 14, 15, 33, 34, 35, 18, 19, 20, 41, 36, 37, 38, 39, 42, 40}), 4, 64, 1, 1, 7};
}

inline Kernel directAlpha() {
    return {joined(kMetal, {0, 1, 2, 3, 36, 37, 38, 39, 5, 6, 4, 20, 7, 8, 9, 24, 29, 11, 12, 13, 14, 30, 31, 32, 17, 18, 21, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 22, 23, 19, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67}),
            joined(kGlsl, {0, 43, 2, 28, 29, 30, 3, 4, 5, 6, 7, 8, 21, 31, 32, 44, 45, 46, 13, 14, 15, 47, 48, 35, 18, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79}), 4, 64, 1, 1, 7};
}

inline Kernel directAlphaStatus() {
    return {joined(kMetal, {0, 1, 2, 3, 36, 37, 38, 39, 5, 6, 4, 34, 7, 8, 9, 24, 29, 11, 12, 13, 14, 30, 31, 32, 17, 18, 21, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 22, 23, 19, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 68, 67}),
            joined(kGlsl, {0, 43, 2, 28, 29, 30, 3, 4, 5, 6, 7, 8, 41, 31, 32, 44, 45, 46, 13, 14, 15, 47, 48, 35, 18, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 80, 79}), 4, 64, 1, 1, 7};
}

inline Kernel directRelief() {
    return {joined(kMetal, {0, 1, 2, 3, 36, 37, 38, 39, 5, 6, 4, 20, 24, 7, 8, 9, 29, 11, 12, 13, 14, 30, 31, 32, 17, 18, 21, 40, 41, 42, 43, 44, 69, 47, 70, 71, 72, 45, 46, 48, 73, 74, 49, 50, 22, 23, 19, 51, 52, 53, 54, 55, 56, 57, 58, 59, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85}),
            joined(kGlsl, {0, 43, 2, 28, 29, 30, 3, 4, 5, 6, 7, 8, 21, 45, 31, 32, 44, 46, 13, 14, 15, 81, 82, 35, 18, 83, 84, 51, 52, 53, 85, 86, 87, 88, 89, 90, 58, 91, 92, 93, 60, 94, 95, 63, 64, 96, 97, 98, 68, 69, 70, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110}), 4, 64, 1, 1, 7};
}

inline Kernel directReliefStatus() {
    return {joined(kMetal, {0, 1, 2, 3, 36, 37, 38, 39, 5, 6, 4, 34, 24, 7, 8, 9, 29, 11, 12, 13, 14, 30, 31, 32, 17, 18, 21, 40, 41, 42, 43, 44, 69, 47, 70, 71, 72, 45, 46, 48, 73, 74, 49, 50, 22, 23, 19, 51, 52, 53, 54, 55, 56, 57, 58, 59, 75, 76, 77, 78, 79, 80, 81, 82, 83, 86, 85}),
            joined(kGlsl, {0, 43, 2, 28, 29, 30, 3, 4, 5, 6, 7, 8, 41, 45, 31, 32, 44, 46, 13, 14, 15, 81, 82, 35, 18, 83, 84, 51, 52, 53, 85, 86, 87, 88, 89, 90, 58, 91, 92, 93, 60, 94, 95, 63, 64, 96, 97, 98, 68, 69, 70, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 111, 110}), 4, 64, 1, 1, 7};
}

inline Kernel directTerrain() {
    return {joined(kMetal, {0, 1, 2, 3, 36, 37, 87, 88, 38, 39, 5, 6, 4, 20, 24, 7, 8, 9, 29, 11, 12, 13, 14, 30, 31, 32, 17, 18, 21, 40, 41, 42, 43, 44, 69, 89, 45, 47, 48, 70, 71, 72, 90, 91, 92, 49, 93, 46, 73, 74, 50, 22, 23, 19, 51, 52, 53, 54, 55, 56, 57, 58, 59, 75, 76, 77, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109}),
            joined(kGlsl, {0, 112, 2, 28, 29, 30, 3, 4, 5, 6, 7, 8, 21, 45, 31, 32, 113, 46, 13, 14, 15, 114, 115, 35, 18, 116, 117, 51, 52, 118, 85, 86, 87, 119, 55, 120, 58, 121, 122, 123, 124, 125, 126, 59, 127, 128, 129, 130, 60, 131, 132, 63, 64, 133, 134, 135, 68, 69, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156}), 4, 64, 1, 1, 7};
}

inline Kernel directTerrainStatus() {
    return {joined(kMetal, {0, 1, 2, 3, 36, 37, 87, 88, 38, 39, 5, 6, 4, 34, 24, 7, 8, 9, 29, 11, 12, 13, 14, 30, 31, 32, 17, 18, 21, 40, 41, 42, 43, 44, 69, 89, 45, 47, 48, 70, 71, 72, 90, 91, 92, 49, 93, 46, 73, 74, 50, 22, 23, 19, 51, 52, 53, 54, 55, 56, 57, 58, 59, 75, 76, 77, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 110, 109}),
            joined(kGlsl, {0, 112, 2, 28, 29, 30, 3, 4, 5, 6, 7, 8, 41, 45, 31, 32, 113, 46, 13, 14, 15, 114, 115, 35, 18, 116, 117, 51, 52, 118, 85, 86, 87, 119, 55, 120, 58, 121, 122, 123, 124, 125, 126, 59, 127, 128, 129, 130, 60, 131, 132, 63, 64, 133, 134, 135, 68, 69, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 157, 156}), 4, 64, 1, 1, 7};
}

inline Kernel directMaps() {
    return {joined(kMetal, {0, 1, 2, 3, 6, 111, 4, 5, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 112, 113, 114, 115, 18, 19, 116, 21, 22, 23, 24, 117, 26, 118, 119, 120, 121, 122, 123, 124, 125}),
            joined(kGlsl, {0, 158, 2, 3, 159, 160, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 161, 17, 18, 162, 163, 164, 165, 49, 20, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178}), 4, 64, 1, 1, 7};
}

inline Kernel directMapsCounted() {
    return {joined(kMetal, {0, 1, 2, 3, 6, 111, 4, 5, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 112, 113, 114, 115, 18, 19, 116, 21, 22, 23, 24, 117, 126, 127, 128, 129, 130, 131, 132, 124, 133}),
            joined(kGlsl, {0, 158, 2, 3, 159, 160, 4, 179, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 161, 17, 18, 162, 163, 164, 165, 49, 20, 166, 167, 168, 169, 180, 181, 172, 173, 174, 175, 182, 177, 183}), 4, 64, 1, 1, 7};
}

inline Kernel directShadedMaps() {
    return {joined(kMetal, {0, 1, 2, 3, 6, 111, 4, 5, 7, 8, 9, 29, 11, 12, 13, 14, 30, 31, 32, 17, 112, 113, 114, 115, 18, 19, 116, 21, 22, 23, 24, 117, 26, 118, 119, 120, 121, 122, 123, 124, 134}),
            joined(kGlsl, {0, 158, 2, 28, 29, 30, 3, 159, 160, 4, 5, 6, 7, 8, 31, 32, 12, 13, 14, 15, 184, 185, 35, 18, 186, 163, 187, 188, 49, 20, 166, 189, 190, 191, 192, 171, 172, 173, 193, 175, 194, 177, 195}), 4, 64, 1, 1, 7};
}

inline Kernel directShadedMapsCounted() {
    return {joined(kMetal, {0, 1, 2, 3, 6, 111, 4, 5, 7, 8, 9, 29, 11, 12, 13, 14, 30, 31, 32, 17, 112, 113, 114, 115, 18, 19, 116, 21, 22, 23, 24, 117, 126, 127, 128, 129, 130, 131, 132, 124, 135}),
            joined(kGlsl, {0, 158, 2, 28, 29, 30, 3, 159, 160, 4, 179, 6, 7, 8, 31, 32, 12, 13, 14, 15, 184, 185, 35, 18, 186, 163, 187, 188, 49, 20, 166, 189, 190, 191, 180, 196, 172, 173, 193, 175, 197, 177, 198}), 4, 64, 1, 1, 7};
}

} // namespace nemi::compute::luma_direct
