// Made by tools/fledge/shaders.py from mixed_screen.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::mixed_screen {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Step {
    float at;
    uint level_;
    uint state;
    float sure;
};

)"),
NEMI_MSL_SOURCE(R"(struct March {
    uint4 places[15];
    uint4 extent;
    float4 settings;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool finite(float v) {
    return (as_type<uint>(v) & 2139095040u) != 2139095040u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool all_finite(float4 v) {
    return ((finite(v.x) && finite(v.y)) && finite(v.z)) && finite(v.w);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Step stepped(texture2d<float> depths, Step s, float3 a, float3 d, uint2 place, uint2 extent, uint levels, float thick) {
    float t = s.at;
    float3 p = a + d * t;
    if (((((t >= 1.0f) || (p.x < 0.0f)) || (p.y < 0.0f)) || (p.x >= float(extent.x))) || (p.y >= float(extent.y))) {
        return Step{t, s.level_, 2u, 0.0f};
    }
    uint block = uint(1) << s.level_;
    uint2 cell = uint2(uint(p.x) / block, uint(p.y) / block);
    float edge_x = float(cell.x * block) + select(0.0f, float(block), d.x > 0.0f);
    float edge_y = float(cell.y * block) + select(0.0f, float(block), d.y > 0.0f);
    float tx = float(1e20f);
    float ty = float(1e20f);
    if (d.x != 0.0f) {
        tx = (edge_x - a.x) / d.x;
    }
    if (d.y != 0.0f) {
        ty = (edge_y - a.y) / d.y;
    }
    float end = min(1.0f, max(t, min(tx, ty)));
    float2 range = depths.read(uint2(int2(int2(cell + place)))).xy;
    float z = a.z + d.z * end;
    if (((range.x < 1.0f) && (max(p.z, z) >= range.x)) && (min(p.z, z) <= range.y + thick)) {
        if (s.level_ > 0u) {
            return Step{t, s.level_ - 1u, 0u, 0.0f};
        }
        float hit = t;
        if (d.z > 0.0f) {
            hit = max(t, (range.x - a.z) / d.z);
        }
        if (d.z < 0.0f) {
            hit = max(t, (range.y + thick - a.z) / d.z);
        }
        float2 q = (a + d * hit).xy;
        float sure = clamp(min(min(q.x, q.y), min(float(extent.x) - q.x, float(extent.y) - q.y)) / 8.0f, 0.0f, 1.0f);
        return Step{hit, 0u, 1u, sure};
    }
    return Step{end + max(1e-7f, 0.0001f / max(1.0f, max(abs(d.x), abs(d.y)))), min(s.level_ + 1u, levels - 1u), 0u, 0.0f};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 8 8 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> out [[texture(0)]], texture2d<float> depths [[texture(1)]], texture2d<float> starts [[texture(2)]], texture2d<float> ends [[texture(3)]], constant March& params [[buffer(8)]]) {
    int2 p = int2(int2(id.xy));
    if ((p.x >= int2(int(out.get_width()), int(out.get_height())).x) || (p.y >= int2(int(out.get_width()), int(out.get_height())).y)) {
        return;
    }
    float4 a = starts.read(uint2(p));
    float4 b = ends.read(uint2(p));
    float4 result = float4(3.0f, 0.0f, 0.0f, 0.0f);
    if (((((((a.w > 0.0f) && all_finite(a)) && all_finite(b)) && (a.z >= 0.0f)) && (a.z <= 1.0f)) && (b.z >= 0.0f)) && (b.z <= 1.0f)) {
        Step s = Step{params.settings.y, params.extent.z - 1u, 0u, 0.0f};
        result = float4(2.0f, 0.0f, 0.0f, float(params.extent.w));
        for (uint i = 0u, i_end1 = params.extent.w; i < i_end1; i++) {
            s = stepped(depths, s, a.xyz, b.xyz - a.xyz, params.places[s.level_].xy, params.extent.xy, params.extent.z, params.settings.x);
            if (s.state == 1u) {
                result = float4(1.0f, s.at, s.sure, float(i + 1u));
            }
            if (s.state == 2u) {
                result = float4(0.0f, 0.0f, 0.0f, float(i));
            }
            if (s.state != 0u) {
                break;
            }
        }
    }
    out.write(result, uint2(p));
}

)"),
NEMI_MSL_SOURCE(R"(struct Rays {
    float4x4 view;
    float4x4 back;
    uint4 places[15];
    uint4 extent;
    float4 eye;
    float4 light;
    float4 settings;
    uint4 flags;
    uint4 frame;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 opened(float2 e) {
    float z = 1.0f - abs(e.x) - abs(e.y);
    float t = max(-z, 0.0f);
    return normalize(float3(e.x + select(t, -t, e.x >= 0.0f), e.y + select(t, -t, e.y >= 0.0f), z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint mixed(uint v) {
    uint x = v;
    x = (x ^ (x >> 16)) * 2146121005u;
    x = (x ^ (x >> 15)) * 2221713035u;
    return x ^ (x >> 16);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 way_of(float3 place, float3 normal, float3 eye, float3 light, float rough, float2 random, uint mode) {
    float3 v = normalize(eye - place);
    float3 n = select(normal, -normal, dot(normal, v) < 0.0f);
    if (mode == 2u) {
        return normalize(light);
    }
    float3 t = normalize(cross(select(float3(0.0f, 1.0f, 0.0f), float3(0.0f, 0.0f, 1.0f), abs(n.z) < 0.999f), n));
    float3 b = cross(n, t);
    float phi = 6.2831855f * random.x;
    float r = sqrt(clamp(random.y, 0.0f, 1.0f));
    float3 around = normalize(t * (r * cos(phi)) + b * (r * sin(phi)) + n * sqrt(max(0.0f, 1.0f - r * r)));
    if (mode == 1u) {
        return around;
    }
    float3 straight = reflect(-v, n);
    float3 d = normalize(mix(straight, around, float3(clamp(rough * rough, 0.0f, 1.0f))));
    return select(straight, d, dot(d, n) > 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float plane(float4 p, int k, bool from_zero) {
    if (k == 0) {
        return p.w + p.x;
    }
    if (k == 1) {
        return p.w - p.x;
    }
    if (k == 2) {
        return p.w + p.y;
    }
    if (k == 3) {
        return p.w - p.y;
    }
    if (k == 4) {
        return select(p.w + p.z, p.z, from_zero);
    }
    if (k == 5) {
        return p.w - p.z;
    }
    return p.w - 1e-5f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 on_screen(float4 a, float4 b, bool from_zero) {
    float low = float(0.0f);
    float high = float(1.0f);
    for (int k = 0, k_end1 = 7; k < k_end1; k++) {
        float f = plane(a, k, from_zero);
        float g = plane(b, k, from_zero);
        if ((f < 0.0f) && (g < 0.0f)) {
            return float2(-1.0f);
        }
        if (f < 0.0f) {
            low = max(low, f / (f - g));
        } else if (g < 0.0f) {
            high = min(high, f / (f - g));
        }
        if (low >= high) {
            return float2(-1.0f);
        }
    }
    return float2(low, high);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 pixel_of(float4 h, float2 extent, uint4 flags) {
    float3 q = h.xyz / h.w;
    float2 uv = q.xy * 0.5f + float2(0.5f);
    if (flags.z != 0u) {
        uv.y = 1.0f - uv.y;
    }
    float z = select(q.z * 0.5f + 0.5f, q.z, flags.y != 0u);
    if (flags.w != 0u) {
        z = 1.0f - z;
    }
    return float3(clamp(uv * extent, float2(0.0f), extent - float2(0.001f)), clamp(z, 0.0f, 1.0f));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 8 8 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> out [[texture(0)]], texture2d<float> depths [[texture(1)]], texture2d<float> depth [[texture(2)]], texture2d<float> surface [[texture(3)]], constant Rays& params [[buffer(8)]]) {
    uint2 p = id.xy;
    if ((p.x >= params.frame.y) || (p.y >= params.frame.z)) {
        return;
    }
    float2 extent = float2(float2(params.extent.xy));
    uint2 q = min(uint2(uint2((float2(float2(p)) + float2(0.5f)) * extent / float2(float2(params.frame.yz)))), params.extent.xy - uint2(1u));
    float z = depth.read(uint2(int2(int2(q)))).x;
    float4 result = float4(3.0f, 0.0f, 0.0f, 0.0f);
    float4 from = float4(0.0f);
    float4 way = float4(0.0f);
    if (select(z, 1.0f - z, params.flags.w != 0u) < 1.0f) {
        float2 uv = (float2(float2(q)) + float2(0.5f)) / extent;
        if (params.flags.z != 0u) {
            uv.y = 1.0f - uv.y;
        }
        float4 h = params.back * float4(uv * 2.0f - float2(1.0f), select(z * 2.0f - 1.0f, z, params.flags.y != 0u), 1.0f);
        float4 s = surface.read(uint2(int2(int2(q))));
        if ((s.z >= 0.02f) && (abs(h.w) > 1e-6f)) {
            float3 place = h.xyz / h.w;
            if ((length(params.eye.xyz - place) > 1e-6f) && ((params.flags.x != 2u) || (length(params.light.xyz) > 1e-6f))) {
                float3 n = opened(s.xy);
                uint seed = mixed((p.x ^ mixed(p.y)) ^ mixed(params.frame.x));
                float2 random = float2(float(seed & 65535u), float(seed >> 16)) / 65536.0f;
                float3 d = way_of(place, n, params.eye.xyz, params.light.xyz, s.z, random, params.flags.x);
                float3 o = place + n * params.settings.y;
                from = float4(o, 1.0f);
                way = float4(d, params.settings.x);
                float4 ca = params.view * float4(o, 1.0f);
                float4 cb = params.view * float4(o + d * params.settings.x, 1.0f);
                float2 part = on_screen(ca, cb, params.flags.y != 0u);
                if (part.x >= 0.0f) {
                    float3 a = pixel_of(mix(ca, cb, float4(part.x)), extent, params.flags);
                    float3 b = pixel_of(mix(ca, cb, float4(part.y)), extent, params.flags);
                    Step t = Step{params.settings.w, params.extent.z - 1u, 0u, 0.0f};
                    for (uint i = 0u, i_end2 = params.extent.w; i < i_end2; i++) {
                        t = stepped(depths, t, a, b - a, params.places[t.level_].xy, params.extent.xy, params.extent.z, params.settings.z);
                        if (t.state != 0u) {
                            break;
                        }
                    }
                    bool hit = t.state == 1u;
                    float2 at = mix(a.xy, b.xy, float2(select(0.0f, t.at, hit))) / extent;
                    result = float4(select(select(0.0f, 2.0f, t.state == 0u), 1.0f, hit), at, t.sure);
                }
            }
        }
    }
    out.write(result, uint2(int2(int2(p))));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 8 8 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> out [[texture(0)]], texture2d<float> depths [[texture(1)]], texture2d<float> depth [[texture(2)]], texture2d<float> surface [[texture(3)]], device float4* rays [[buffer(0)]], constant Rays& params [[buffer(8)]]) {
    uint2 p = id.xy;
    if ((p.x >= params.frame.y) || (p.y >= params.frame.z)) {
        return;
    }
    float2 extent = float2(float2(params.extent.xy));
    uint2 q = min(uint2(uint2((float2(float2(p)) + float2(0.5f)) * extent / float2(float2(params.frame.yz)))), params.extent.xy - uint2(1u));
    float z = depth.read(uint2(int2(int2(q)))).x;
    float4 result = float4(3.0f, 0.0f, 0.0f, 0.0f);
    float4 from = float4(0.0f);
    float4 way = float4(0.0f);
    if (select(z, 1.0f - z, params.flags.w != 0u) < 1.0f) {
        float2 uv = (float2(float2(q)) + float2(0.5f)) / extent;
        if (params.flags.z != 0u) {
            uv.y = 1.0f - uv.y;
        }
        float4 h = params.back * float4(uv * 2.0f - float2(1.0f), select(z * 2.0f - 1.0f, z, params.flags.y != 0u), 1.0f);
        float4 s = surface.read(uint2(int2(int2(q))));
        if ((s.z >= 0.02f) && (abs(h.w) > 1e-6f)) {
            float3 place = h.xyz / h.w;
            if ((length(params.eye.xyz - place) > 1e-6f) && ((params.flags.x != 2u) || (length(params.light.xyz) > 1e-6f))) {
                float3 n = opened(s.xy);
                uint seed = mixed((p.x ^ mixed(p.y)) ^ mixed(params.frame.x));
                float2 random = float2(float(seed & 65535u), float(seed >> 16)) / 65536.0f;
                float3 d = way_of(place, n, params.eye.xyz, params.light.xyz, s.z, random, params.flags.x);
                float3 o = place + n * params.settings.y;
                from = float4(o, 1.0f);
                way = float4(d, params.settings.x);
                float4 ca = params.view * float4(o, 1.0f);
                float4 cb = params.view * float4(o + d * params.settings.x, 1.0f);
                float2 part = on_screen(ca, cb, params.flags.y != 0u);
                if (part.x >= 0.0f) {
                    float3 a = pixel_of(mix(ca, cb, float4(part.x)), extent, params.flags);
                    float3 b = pixel_of(mix(ca, cb, float4(part.y)), extent, params.flags);
                    Step t = Step{params.settings.w, params.extent.z - 1u, 0u, 0.0f};
                    for (uint i = 0u, i_end2 = params.extent.w; i < i_end2; i++) {
                        t = stepped(depths, t, a, b - a, params.places[t.level_].xy, params.extent.xy, params.extent.z, params.settings.z);
                        if (t.state != 0u) {
                            break;
                        }
                    }
                    bool hit = t.state == 1u;
                    float2 at = mix(a.xy, b.xy, float2(select(0.0f, t.at, hit))) / extent;
                    result = float4(select(select(0.0f, 2.0f, t.state == 0u), 1.0f, hit), at, t.sure);
                }
            }
        }
    }
    out.write(result, uint2(int2(int2(p))));
    {
        uint i = ((p.y * params.frame.y) + p.x) * 2u;
        rays[i] = from;
        rays[i + 1u] = way;
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct Screen {
    uint4 screen;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 8 8 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> out [[texture(0)]], texture2d<float> hits [[texture(1)]], texture2d<float> scene [[texture(2)]], constant Screen& params [[buffer(8)]]) {
    uint2 p = id.xy;
    if ((p.x >= params.screen.x) || (p.y >= params.screen.y)) {
        return;
    }
    float4 hit = hits.read(uint2(int2(int2(p))));
    float sure = select(0.0f, clamp(hit.w, 0.0f, 1.0f), hit.x == 1.0f);
    float4 c = float4(0.0f);
    if (params.screen.z == 2u) {
        c = float4(1.0f - sure, 0.0f, 0.0f, sure);
    } else if (sure > 0.0f) {
        int2 side = int2(int(scene.get_width()), int(scene.get_height()));
        int2 q = min(int2(int2(clamp(hit.yz, float2(0.0f), float2(1.0f)) * float2(float2(side)))), side - int2(1));
        c = float4(max(scene.read(uint2(q)).xyz, float3(0.0f)) * sure, sure);
    }
    out.write(c, uint2(int2(int2(p))));
}

)"),
NEMI_MSL_SOURCE(R"(struct Finer {
    uint4 extent;
    float4 settings;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 finer(texture2d<float> small, texture2d<float> depth, texture2d<float> surface, int2 p, int2 large, int2 side, float by_depth, float power, bool shadow) {
    float4 none = float4(select(0.0f, 1.0f, shadow), 0.0f, 0.0f, 0.0f);
    float4 own = surface.read(uint2(p));
    if (own.z < 0.02f) {
        return none;
    }
    float z = depth.read(uint2(p)).x;
    float3 n = opened(clamp(own.xy, float2(-1.0f), float2(1.0f)));
    float2 q = (float2(float2(p)) + float2(0.5f)) * float2(float2(side)) / float2(float2(large)) - float2(0.5f);
    int2 base = int2(int2(floor(q)));
    float2 f = q - floor(q);
    float4 sum = float4(0.0f);
    float total = float(0.0f);
    for (int i = 0, i_end1 = 4; i < i_end1; i++) {
        int2 o = int2(i & 1, i >> 1);
        int2 k = clamp(base + o, int2(0), side - int2(1));
        int2 g = clamp(int2(int2((float2(float2(k)) + float2(0.5f)) * float2(float2(large)) / float2(float2(side)))), int2(0), large - int2(1));
        float4 a = surface.read(uint2(g));
        if (a.z < 0.02f) {
            continue;
        }
        float near = select(1.0f - f.x, f.x, o.x != 0) * select(1.0f - f.y, f.y, o.y != 0);
        float cosine = max(dot(n, opened(clamp(a.xy, float2(-1.0f), float2(1.0f)))), 0.0f);
        float w = near * exp((-abs(depth.read(uint2(g)).x - z)) * by_depth) * powr(cosine, power);
        sum = sum + small.read(uint2(k)) * w;
        total += w;
    }
    if (total > 1e-5f) {
        return sum / total;
    }
    return none;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 8 8 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> out [[texture(0)]], texture2d<float> small [[texture(1)]], texture2d<float> depth [[texture(2)]], texture2d<float> surface [[texture(3)]], constant Finer& params [[buffer(8)]]) {
    uint2 p = id.xy;
    if ((p.x >= params.extent.x) || (p.y >= params.extent.y)) {
        return;
    }
    out.write(finer(small, depth, surface, int2(int2(p)), int2(int2(params.extent.xy)), int2(int2(params.extent.zw)), params.settings.x, params.settings.y, params.settings.z > 0.5f), uint2(int2(int2(p))));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 nearest_texel(texture2d<float> t, int2 p, int2 large) {
    int2 side = int2(int(t.get_width()), int(t.get_height()));
    return t.read(uint2(min(int2(int2((float2(float2(p)) + float2(0.5f)) * float2(float2(side)) / float2(float2(large)))), side - int2(1))));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 8 8 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> out [[texture(0)]], texture2d<float> scene [[texture(1)]], texture2d<float> material [[texture(2)]], texture2d<float> mirrored [[texture(3)]], texture2d<float> around [[texture(4)]], texture2d<float> contact [[texture(5)]], texture2d<float> weight [[texture(6)]], texture2d<float> old [[texture(7)]], texture2d<float> direct [[texture(8)]], texture2d<float> depth [[texture(9)]], texture2d<float> surface [[texture(10)]], constant Screen& params [[buffer(8)]]) {
    if ((id.x >= params.screen.x) || (id.y >= params.screen.y)) {
        return;
    }
    int2 p = int2(int2(id.xy));
    int2 large = int2(int2(params.screen.xy));
    uint what = params.screen.z;
    float4 base = scene.read(uint2(p));
    float3 more = float3(0.0f);
    float4 r = float4(0.0f);
    float4 a = float4(0.0f);
    float4 c = float4(0.0f);
    if ((!false) || (params.screen.w == 0u)) {
        r = nearest_texel(mirrored, p, large);
        a = nearest_texel(around, p, large);
        c = nearest_texel(contact, p, large);
    }
    if ((what & 1u) != 0u) {
        float4 w = weight.read(uint2(p));
        float4 o = old.read(uint2(p));
        if ((w.w > 0.5f) && (o.w > 0.5f)) {
            more = more + (r.xyz * clamp(w.xyz, float3(0.0f), float3(1.0f)) - o.xyz * clamp(r.w, 0.0f, 1.0f));
        }
    }
    if ((what & 2u) != 0u) {
        float4 m = material.read(uint2(p));
        more = more + a.xyz * clamp(m.xyz, float3(0.0f), float3(1.0f)) * (1.0f - clamp(m.w, 0.0f, 1.0f));
    }
    if ((what & 4u) != 0u) {
        more = more - direct.read(uint2(p)).xyz * (1.0f - clamp(c.x, 0.0f, 1.0f));
    }
    out.write(float4(max(base.xyz + more, float3(0.0f)), base.w), uint2(p));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 8 8 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> out [[texture(0)]], texture2d<float> scene [[texture(1)]], texture2d<float> material [[texture(2)]], texture2d<float> mirrored [[texture(3)]], texture2d<float> around [[texture(4)]], texture2d<float> contact [[texture(5)]], texture2d<float> weight [[texture(6)]], texture2d<float> old [[texture(7)]], texture2d<float> direct [[texture(8)]], texture2d<float> depth [[texture(9)]], texture2d<float> surface [[texture(10)]], constant Screen& params [[buffer(8)]]) {
    if ((id.x >= params.screen.x) || (id.y >= params.screen.y)) {
        return;
    }
    int2 p = int2(int2(id.xy));
    int2 large = int2(int2(params.screen.xy));
    uint what = params.screen.z;
    float4 base = scene.read(uint2(p));
    float3 more = float3(0.0f);
    float4 r = float4(0.0f);
    float4 a = float4(0.0f);
    float4 c = float4(0.0f);
    {
        if (params.screen.w != 0u) {
            if ((what & 1u) != 0u) {
                r = finer(mirrored, depth, surface, p, large, int2(int(mirrored.get_width()), int(mirrored.get_height())), 256.0f, 16.0f, false);
            }
            if ((what & 2u) != 0u) {
                a = finer(around, depth, surface, p, large, int2(int(around.get_width()), int(around.get_height())), 256.0f, 16.0f, false);
            }
            if ((what & 4u) != 0u) {
                c = finer(contact, depth, surface, p, large, int2(int(contact.get_width()), int(contact.get_height())), 256.0f, 16.0f, true);
            }
        }
    }
    if ((!true) || (params.screen.w == 0u)) {
        r = nearest_texel(mirrored, p, large);
        a = nearest_texel(around, p, large);
        c = nearest_texel(contact, p, large);
    }
    if ((what & 1u) != 0u) {
        float4 w = weight.read(uint2(p));
        float4 o = old.read(uint2(p));
        if ((w.w > 0.5f) && (o.w > 0.5f)) {
            more = more + (r.xyz * clamp(w.xyz, float3(0.0f), float3(1.0f)) - o.xyz * clamp(r.w, 0.0f, 1.0f));
        }
    }
    if ((what & 2u) != 0u) {
        float4 m = material.read(uint2(p));
        more = more + a.xyz * clamp(m.xyz, float3(0.0f), float3(1.0f)) * (1.0f - clamp(m.w, 0.0f, 1.0f));
    }
    if ((what & 4u) != 0u) {
        more = more - direct.read(uint2(p)).xyz * (1.0f - clamp(c.x, 0.0f, 1.0f));
    }
    out.write(float4(max(base.xyz + more, float3(0.0f)), base.w), uint2(p));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 8 8 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> out [[texture(0)]], texture2d<float> level_ [[texture(1)]], constant Screen& params [[buffer(8)]]) {
    if ((id.x >= params.screen.z) || (id.y >= params.screen.w)) {
        return;
    }
    out.write(level_.read(uint2(int2(int2(id.xy)))), uint2(int2(int2(id.xy + params.screen.xy))));
}

)"),
NEMI_MSL_SOURCE(R"(struct Level {
    uint4 extent;
    uint4 control;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 8 8 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> out [[texture(0)]], texture2d<float> source [[texture(1)]], constant Level& params [[buffer(8)]]) {
    if ((id.x >= params.extent.z) || (id.y >= params.extent.w)) {
        return;
    }
    uint mode = params.control.z;
    uint n = select(uint(1), uint(2), (mode == 1u) || (mode == 2u));
    float2 range = float2(1.0f, 0.0f);
    for (uint y = 0u, y_end1 = n; y < y_end1; y++) {
        for (uint x = 0u, x_end2 = n; x < x_end2; x++) {
            uint2 q = uint2((id.x * n) + x, (id.y * n) + y);
            if ((q.x >= params.extent.x) || (q.y >= params.extent.y)) {
                continue;
            }
            float2 d = source.read(uint2(int2(int2(q)))).xy;
            if (mode < 2u) {
                d = float2(select(d.x, 1.0f - d.x, params.control.w != 0u));
            }
            range = float2(min(range.x, d.x), max(range.y, d.y));
        }
    }
    out.write(float4(range, 0.0f, 0.0f), uint2(int2(int2(id.xy + params.control.xy))));
}

)"),
NEMI_MSL_SOURCE(R"(struct Waiting {
    float4 from;
    float4 way;
    uint4 source;
};

)"),
NEMI_MSL_SOURCE(R"(struct Queue {
    uint4 extent;
    float4 settings;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float> screen [[texture(0)]], const device float4* rays [[buffer(0)]], device Waiting* queue [[buffer(1)]], device atomic_uint* count [[buffer(2)]], constant Queue& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= (params.extent.x * params.extent.y)) {
        return;
    }
    float4 from = rays[i * 2u];
    float4 way = rays[(i * 2u) + 1u];
    if ((from.w <= 0.0f) || (way.w <= 0.0f)) {
        return;
    }
    float4 hit = screen.read(uint2(int2(int2(uint2(i % params.extent.x, i / params.extent.x)))));
    if ((hit.x == 1.0f) && (hit.w >= params.settings.x)) {
        return;
    }
    uint place = (atomic_fetch_add_explicit(&count[0], 1u, memory_order_relaxed) + 1u) - 1u;
    if (place >= params.extent.z) {
        return;
    }
    queue[place].from = from;
    queue[place].way = way;
    queue[place].source = uint4(i, 0u, 0u, 0u);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* count [[buffer(0)]], device uint* groups [[buffer(1)]], constant Screen& params [[buffer(8)]]) {
    if (id.x != 0u) {
        return;
    }
    groups[0] = max(uint(1), (min(count[0], params.screen.x) + 63u) / 64u);
    groups[1] = 1u;
    groups[2] = 1u;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device float4* out [[buffer(0)]], constant Screen& params [[buffer(8)]]) {
    if (id.x >= params.screen.x) {
        return;
    }
    out[id.x * 2u] = float4(0.0f);
    out[(id.x * 2u) + 1u] = float4(0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(struct Found {
    float4 place;
    float4 normal;
    uint4 source;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Found* found [[buffer(0)]], const device uint* count [[buffer(1)]], device float4* out [[buffer(2)]], constant Screen& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= min(count[0], params.screen.x)) {
        return;
    }
    uint p = found[i].source.x;
    if (p >= params.screen.y) {
        return;
    }
    out[p * 2u] = found[i].place;
    out[(p * 2u) + 1u] = found[i].normal;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(layout(local_size_x = 8, local_size_y = 8) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Step {
    float at;
    uint level;
    uint state;
    float sure;
};
struct March {
    uvec4 places[15];
    uvec4 extent;
    vec4 settings;
};
layout(binding = 0,rgba32f) writeonly uniform highp image2D t_out;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_depths;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 5) uniform highp sampler2D t_starts;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 6) uniform highp sampler2D t_ends;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { March b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool finite(float v) {
    return ((floatBitsToUint(v) & 2139095040u) != 2139095040u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool all_finite(vec4 v_1) {
    bool local_3 = false;
    bool local_4 = false;
    bool local_5 = false;
    bool _e2 = finite(v_1.x);
    if (_e2) {
        bool _e6 = finite(v_1.y);
        local_3 = _e6;
    } else {
        local_3 = false;
    }
    bool _e8 = local_3;
    if (_e8) {
        bool _e12 = finite(v_1.z);
        local_4 = _e12;
    } else {
        local_4 = false;
    }
    bool _e14 = local_4;
    if (_e14) {
        bool _e18 = finite(v_1.w);
        local_5 = _e18;
    } else {
        local_5 = false;
    }
    bool _e20 = local_5;
    return _e20;
}

)"),
NEMI_COMPUTE_GLSL(R"(Step stepped(highp sampler2D depths, Step s_1, vec3 a_1, vec3 d_1, uvec2 place, uvec2 extent, uint levels, float thick) {
    float tx = 1e20;
    float ty = 1e20;
    float hit = 0.0;
    float t_2 = s_1.at;
    vec3 p_3 = (a_1 + (d_1 * t_2));
    if ((((((t_2 >= 1.0) || (p_3.x < 0.0)) || (p_3.y < 0.0)) || (p_3.x >= float(extent.x))) || (p_3.y >= float(extent.y)))) {
        return Step(t_2, s_1.level, 2u, 0.0);
    }
    uint block = (1u << uint(s_1.level));
    uvec2 cell = uvec2((uint(p_3.x) / block), (uint(p_3.y) / block));
    float edge_x = (float((cell.x * block)) + ((d_1.x > 0.0) ? float(block) : 0.0));
    float edge_y = (float((cell.y * block)) + ((d_1.y > 0.0) ? float(block) : 0.0));
    if ((d_1.x != 0.0)) {
        tx = ((edge_x - a_1.x) / d_1.x);
    }
    if ((d_1.y != 0.0)) {
        ty = ((edge_y - a_1.y) / d_1.y);
    }
    float _e84 = tx;
    float _e85 = ty;
    float end = min(1.0, max(t_2, min(_e84, _e85)));
    vec4 _e94 = texelFetch(depths, ivec2(ivec2((cell + place))), 0);
    vec2 range_1 = _e94.xy;
    float z_1 = (a_1.z + (d_1.z * end));
    if ((((range_1.x < 1.0) && (max(p_3.z, z_1) >= range_1.x)) && (min(p_3.z, z_1) <= (range_1.y + thick)))) {
        if ((s_1.level > 0u)) {
            return Step(t_2, (s_1.level - 1u), 0u, 0.0);
        }
        hit = t_2;
        if ((d_1.z > 0.0)) {
            hit = max(t_2, ((range_1.x - a_1.z) / d_1.z));
        }
        if ((d_1.z < 0.0)) {
            hit = max(t_2, (((range_1.y + thick) - a_1.z) / d_1.z));
        }
        float _e143 = hit;
        vec2 q = (a_1 + (d_1 * _e143)).xy;
        float sure = clamp((min(min(q.x, q.y), min((float(extent.x) - q.x), (float(extent.y) - q.y))) / 8.0), 0.0, 1.0);
        float _e165 = hit;
        return Step(_e165, 0u, 1u, sure);
    }
    return Step((end + max(1e-7, (0.0001 / max(1.0, max(abs(d_1.x), abs(d_1.y)))))), min((s_1.level + 1u), (levels - 1u)), 0u, 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    bool local = false;
    vec4 result = vec4(3.0, 0.0, 0.0, 0.0);
    bool local_1 = false;
    bool local_2 = false;
    Step s = Step(0.0, 0u, 0u, 0.0);
    uint i = 0u;
    ivec2 p_4 = ivec2(ivec2(id.xy));
    if (!((p_4.x >= ivec2(uvec2(imageSize(t_out).xy)).x))) {
        local = (p_4.y >= ivec2(uvec2(imageSize(t_out).xy)).y);
    } else {
        local = true;
    }
    bool _e20 = local;
    if (_e20) {
        return;
    }
    vec4 a_4 = texelFetch(t_starts, p_4, 0);
    vec4 b_2 = texelFetch(t_ends, p_4, 0);
    if ((a_4.w > 0.0)) {
        bool _e38 = all_finite(a_4);
        local_1 = _e38;
    } else {
        local_1 = false;
    }
    bool _e40 = local_1;
    if (_e40) {
        bool _e43 = all_finite(b_2);
        local_2 = _e43;
    } else {
        local_2 = false;
    }
    bool _e45 = local_2;
    if (((((_e45 && (a_4.z >= 0.0)) && (a_4.z <= 1.0)) && (b_2.z >= 0.0)) && (b_2.z <= 1.0))) {
        float _e65 = b_params.settings.y;
        uint _e69 = b_params.extent.z;
        s = Step(_e65, (_e69 - 1u), 0u, 0.0);
        uint _e79 = b_params.extent.w;
        result = vec4(2.0, 0.0, 0.0, float(_e79));
        uint i_end1_ = b_params.extent.w;
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                uint _e148 = i;
                i = (_e148 + 1u);
            }
            loop_init_2 = false;
            uint _e91 = i;
            if ((_e91 < i_end1_)) {
            } else {
                break;
            }
            {
                Step _e94 = s;
                uint _e102 = s.level;
                uvec4 _e104 = b_params.places[_e102];
                uvec4 _e108 = b_params.extent;
                uint _e113 = b_params.extent.z;
                float _e117 = b_params.settings.x;
                Step _e118 = stepped(t_depths, _e94, a_4.xyz, (b_2.xyz - a_4.xyz), _e104.xy, _e108.xy, _e113, _e117);
                s = _e118;
                uint _e120 = s.state;
                if ((_e120 == 1u)) {
                    float _e124 = s.at;
                    float _e126 = s.sure;
                    uint _e127 = i;
                    result = vec4(1.0, _e124, _e126, float((_e127 + 1u)));
                }
                uint _e134 = s.state;
                if ((_e134 == 2u)) {
                    uint _e137 = i;
                    result = vec4(0.0, 0.0, 0.0, float(_e137));
                }
                uint _e144 = s.state;
                if ((_e144 != 0u)) {
                    break;
                }
            }
        }
    }
    vec4 _e151 = result;
    imageStore(t_out, p_4, _e151);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Step {
    float at;
    uint level;
    uint state;
    float sure;
};
struct Rays {
    mat4x4 view;
    mat4x4 back;
    uvec4 places[15];
    uvec4 extent;
    vec4 eye;
    vec4 light;
    vec4 settings;
    uvec4 flags;
    uvec4 frame;
};
layout(binding = 0,rgba16f) writeonly uniform highp image2D t_out;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 5) uniform highp sampler2D t_depth;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 6) uniform highp sampler2D t_surface;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Rays b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(vec3 opened(vec2 e) {
    float z_2 = ((1.0 - abs(e.x)) - abs(e.y));
    float t_3 = max(-(z_2), 0.0);
    return normalize(vec3((e.x + ((e.x >= 0.0) ? -(t_3) : t_3)), (e.y + ((e.y >= 0.0) ? -(t_3) : t_3)), z_2));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint mixed(uint v_2) {
    uint x_1 = 0u;
    x_1 = v_2;
    uint _e2 = x_1;
    uint _e3 = x_1;
    x_1 = ((_e2 ^ (_e3 >> 16u)) * 2146121005u);
    uint _e9 = x_1;
    uint _e10 = x_1;
    x_1 = ((_e9 ^ (_e10 >> 15u)) * 2221713035u);
    uint _e16 = x_1;
    uint _e17 = x_1;
    return (_e16 ^ (_e17 >> 16u));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 way_of(vec3 place_1, vec3 normal, vec3 eye, vec3 light, float rough, vec2 random, uint mode) {
    vec3 v_3 = normalize((eye - place_1));
    vec3 n = ((dot(normal, v_3) < 0.0) ? -(normal) : normal);
    if ((mode == 2u)) {
        return normalize(light);
    }
    vec3 t_4 = normalize(cross(((abs(n.z) < 0.999) ? vec3(0.0, 0.0, 1.0) : vec3(0.0, 1.0, 0.0)), n));
    vec3 b_1 = cross(n, t_4);
    float phi = (6.2831855 * random.x);
    float r_1 = sqrt(clamp(random.y, 0.0, 1.0));
    vec3 around = normalize((((t_4 * (r_1 * cos(phi))) + (b_1 * (r_1 * sin(phi)))) + (n * sqrt(max(0.0, (1.0 - (r_1 * r_1)))))));
    if ((mode == 1u)) {
        return around;
    }
    vec3 straight = reflect(-(v_3), n);
    vec3 d_2 = normalize(mix(straight, around, vec3(clamp((rough * rough), 0.0, 1.0))));
    return ((dot(d_2, n) > 0.0) ? d_2 : straight);
}

)"),
NEMI_COMPUTE_GLSL(R"(float plane(vec4 p, int k, bool from_zero) {
    if ((k == 0)) {
        return (p.w + p.x);
    }
    if ((k == 1)) {
        return (p.w - p.x);
    }
    if ((k == 2)) {
        return (p.w + p.y);
    }
    if ((k == 3)) {
        return (p.w - p.y);
    }
    if ((k == 4)) {
        return (from_zero ? p.z : (p.w + p.z));
    }
    if ((k == 5)) {
        return (p.w - p.z);
    }
    return (p.w - 1e-5);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 on_screen(vec4 a_2, vec4 b, bool from_zero_1) {
    float low = 0.0;
    float high = 1.0;
    int k_1 = 0;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e41 = k_1;
            k_1 = (_e41 + 1);
        }
        loop_init = false;
        int _e10 = k_1;
        if ((_e10 < 7)) {
        } else {
            break;
        }
        {
            int _e12 = k_1;
            float _e13 = plane(a_2, _e12, from_zero_1);
            int _e14 = k_1;
            float _e15 = plane(b, _e14, from_zero_1);
            if (((_e13 < 0.0) && (_e15 < 0.0))) {
                return vec2(-1.0);
            }
            if ((_e13 < 0.0)) {
                float _e25 = low;
                low = max(_e25, (_e13 / (_e13 - _e15)));
            } else {
                if ((_e15 < 0.0)) {
                    float _e31 = high;
                    high = min(_e31, (_e13 / (_e13 - _e15)));
                }
            }
            float _e35 = low;
            float _e36 = high;
            if ((_e35 >= _e36)) {
                return vec2(-1.0);
            }
        }
    }
    float _e43 = low;
    float _e44 = high;
    return vec2(_e43, _e44);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 pixel_of(vec4 h, vec2 extent_1, uvec4 flags) {
    vec2 uv_1 = vec2(0.0);
    float z = 0.0;
    vec3 q_1 = (h.xyz / vec3(h.w));
    uv_1 = ((q_1.xy * 0.5) + vec2(0.5));
    if ((flags.z != 0u)) {
        float _e19 = uv_1.y;
        uv_1.y = (1.0 - _e19);
    }
    z = ((flags.y != 0u) ? q_1.z : ((q_1.z * 0.5) + 0.5));
    if ((flags.w != 0u)) {
        float _e36 = z;
        z = (1.0 - _e36);
    }
    vec2 _e39 = uv_1;
    float _e47 = z;
    return vec3(clamp((_e39 * extent_1), vec2(0.0), (extent_1 - vec2(0.001))), clamp(_e47, 0.0, 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    vec4 result_1 = vec4(3.0, 0.0, 0.0, 0.0);
    vec4 from = vec4(0.0);
    vec4 way = vec4(0.0);
    vec2 uv = vec2(0.0);
    Step t = Step(0.0, 0u, 0u, 0.0);
    uint i_1 = 0u;
    uvec2 p_4 = id_1.xy;
    uint _e6 = b_params.frame.y;
    uint _e12 = b_params.frame.z;
    if (((p_4.x >= _e6) || (p_4.y >= _e12))) {
        return;
    }
    uvec4 _e17 = b_params.extent;
    vec2 extent_2 = vec2(vec2(_e17.xy));
    uvec4 _e29 = b_params.frame;
    uvec4 _e38 = b_params.extent;
    uvec2 q_3 = min(uvec2(uvec2((((vec2(vec2(p_4)) + vec2(0.5)) * extent_2) / vec2(vec2(_e29.yz))))), (_e38.xy - uvec2(1u)));
    vec4 _e48 = texelFetch(t_depth, ivec2(ivec2(q_3)), 0);
    float z_4 = _e48.x;
    uint _e67 = b_params.flags.w;
    if ((((_e67 != 0u) ? (1.0 - z_4) : z_4) < 1.0)) {
        uv = ((vec2(vec2(q_3)) + vec2(0.5)) / extent_2);
        uint _e83 = b_params.flags.z;
        if ((_e83 != 0u)) {
            float _e88 = uv.y;
            uv.y = (1.0 - _e88);
        }
        mat4x4 _e93 = b_params.back;
        vec2 _e94 = uv;
        uint _e107 = b_params.flags.y;
        vec4 h_1 = (_e93 * vec4(((_e94 * 2.0) - vec2(1.0)), ((_e107 != 0u) ? z_4 : ((z_4 * 2.0) - 1.0)), 1.0));
        vec4 s_2 = texelFetch(t_surface, ivec2(ivec2(q_3)), 0);
        if (((s_2.z >= 0.02) && (abs(h_1.w) > 1e-6))) {
            vec3 place_2 = (h_1.xyz / vec3(h_1.w));
            vec4 _e133 = b_params.eye;
            uint _e142 = b_params.flags.x;
            vec4 _e147 = b_params.light;
            if (((length((_e133.xyz - place_2)) > 1e-6) && ((_e142 != 2u) || (length(_e147.xyz) > 1e-6)))) {
                vec3 _e155 = opened(s_2.xy);
                uint _e158 = mixed(p_4.y);
                uint _e163 = b_params.frame.x;
                uint _e164 = mixed(_e163);
                uint _e166 = mixed(((p_4.x ^ _e158) ^ _e164));
                vec2 random_1 = (vec2(float((_e166 & 65535u)), float((_e166 >> 16u))) / vec2(65536.0));
                vec4 _e179 = b_params.eye;
                vec4 _e183 = b_params.light;
                uint _e189 = b_params.flags.x;
                vec3 _e190 = way_of(place_2, _e155, _e179.xyz, _e183.xyz, s_2.z, random_1, _e189);
                float _e194 = b_params.settings.y;
                vec3 o_1 = (place_2 + (_e155 * _e194));
                from = vec4(o_1, 1.0);
                float _e202 = b_params.settings.x;
                way = vec4(_e190, _e202);
                mat4x4 _e206 = b_params.view;
                vec4 ca = (_e206 * vec4(o_1, 1.0));
                mat4x4 _e212 = b_params.view;
                float _e216 = b_params.settings.x;
                vec4 cb = (_e212 * vec4((o_1 + (_e190 * _e216)), 1.0));
                uint _e225 = b_params.flags.y;
                vec2 _e228 = on_screen(ca, cb, (_e225 != 0u));
                if ((_e228.x >= 0.0)) {
                    uvec4 _e237 = b_params.flags;
                    vec3 _e238 = pixel_of(mix(ca, cb, vec4(_e228.x)), extent_2, _e237);
                    uvec4 _e244 = b_params.flags;
                    vec3 _e245 = pixel_of(mix(ca, cb, vec4(_e228.y)), extent_2, _e244);
                    float _e249 = b_params.settings.w;
                    uint _e253 = b_params.extent.z;
                    t = Step(_e249, (_e253 - 1u), 0u, 0.0);
                    uint i_end3_ = b_params.extent.w;
                    bool loop_init_2 = true;
                    while(true) {
                        if (!loop_init_2) {
                            uint _e296 = i_1;
                            i_1 = (_e296 + 1u);
                        }
                        loop_init_2 = false;
                        uint _e266 = i_1;
                        if ((_e266 < i_end3_)) {
                        } else {
                            break;
                        }
                        {
                            Step _e269 = t;
                            uint _e274 = t.level;
                            uvec4 _e276 = b_params.places[_e274];
                            uvec4 _e280 = b_params.extent;
                            uint _e285 = b_params.extent.z;
                            float _e289 = b_params.settings.z;
                            Step _e290 = stepped(t_depths, _e269, _e238, (_e245 - _e238), _e276.xy, _e280.xy, _e285, _e289);
                            t = _e290;
                            uint _e292 = t.state;
                            if ((_e292 != 0u)) {
                                break;
                            }
                        }
                    }
                    uint _e299 = t.state;
                    bool hit_1 = (_e299 == 1u);
                    float _e305 = t.at;
                    vec2 at = (mix(_e238.xy, _e245.xy, vec2((hit_1 ? _e305 : 0.0))) / extent_2);
                    uint _e312 = t.state;
                    float _e321 = t.sure;
                    result_1 = vec4((hit_1 ? 1.0 : ((_e312 == 0u) ? 2.0 : 0.0)), at, _e321);
                }
            }
        }
    }
    vec4 _e326 = result_1;
    imageStore(t_out, ivec2(ivec2(p_4)), _e326);
    if (false) {
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) buffer Block0 { vec4 b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    vec4 result_1 = vec4(3.0, 0.0, 0.0, 0.0);
    vec4 from = vec4(0.0);
    vec4 way = vec4(0.0);
    vec2 uv = vec2(0.0);
    Step t = Step(0.0, 0u, 0u, 0.0);
    uint i_1 = 0u;
    uvec2 p_4 = id_1.xy;
    uint _e6 = b_params.frame.y;
    uint _e12 = b_params.frame.z;
    if (((p_4.x >= _e6) || (p_4.y >= _e12))) {
        return;
    }
    uvec4 _e17 = b_params.extent;
    vec2 extent_2 = vec2(vec2(_e17.xy));
    uvec4 _e29 = b_params.frame;
    uvec4 _e38 = b_params.extent;
    uvec2 q_3 = min(uvec2(uvec2((((vec2(vec2(p_4)) + vec2(0.5)) * extent_2) / vec2(vec2(_e29.yz))))), (_e38.xy - uvec2(1u)));
    vec4 _e48 = texelFetch(t_depth, ivec2(ivec2(q_3)), 0);
    float z_4 = _e48.x;
    uint _e67 = b_params.flags.w;
    if ((((_e67 != 0u) ? (1.0 - z_4) : z_4) < 1.0)) {
        uv = ((vec2(vec2(q_3)) + vec2(0.5)) / extent_2);
        uint _e83 = b_params.flags.z;
        if ((_e83 != 0u)) {
            float _e88 = uv.y;
            uv.y = (1.0 - _e88);
        }
        mat4x4 _e93 = b_params.back;
        vec2 _e94 = uv;
        uint _e107 = b_params.flags.y;
        vec4 h_1 = (_e93 * vec4(((_e94 * 2.0) - vec2(1.0)), ((_e107 != 0u) ? z_4 : ((z_4 * 2.0) - 1.0)), 1.0));
        vec4 s_2 = texelFetch(t_surface, ivec2(ivec2(q_3)), 0);
        if (((s_2.z >= 0.02) && (abs(h_1.w) > 1e-6))) {
            vec3 place_2 = (h_1.xyz / vec3(h_1.w));
            vec4 _e133 = b_params.eye;
            uint _e142 = b_params.flags.x;
            vec4 _e147 = b_params.light;
            if (((length((_e133.xyz - place_2)) > 1e-6) && ((_e142 != 2u) || (length(_e147.xyz) > 1e-6)))) {
                vec3 _e155 = opened(s_2.xy);
                uint _e158 = mixed(p_4.y);
                uint _e163 = b_params.frame.x;
                uint _e164 = mixed(_e163);
                uint _e166 = mixed(((p_4.x ^ _e158) ^ _e164));
                vec2 random_1 = (vec2(float((_e166 & 65535u)), float((_e166 >> 16u))) / vec2(65536.0));
                vec4 _e179 = b_params.eye;
                vec4 _e183 = b_params.light;
                uint _e189 = b_params.flags.x;
                vec3 _e190 = way_of(place_2, _e155, _e179.xyz, _e183.xyz, s_2.z, random_1, _e189);
                float _e194 = b_params.settings.y;
                vec3 o_1 = (place_2 + (_e155 * _e194));
                from = vec4(o_1, 1.0);
                float _e202 = b_params.settings.x;
                way = vec4(_e190, _e202);
                mat4x4 _e206 = b_params.view;
                vec4 ca = (_e206 * vec4(o_1, 1.0));
                mat4x4 _e212 = b_params.view;
                float _e216 = b_params.settings.x;
                vec4 cb = (_e212 * vec4((o_1 + (_e190 * _e216)), 1.0));
                uint _e225 = b_params.flags.y;
                vec2 _e228 = on_screen(ca, cb, (_e225 != 0u));
                if ((_e228.x >= 0.0)) {
                    uvec4 _e237 = b_params.flags;
                    vec3 _e238 = pixel_of(mix(ca, cb, vec4(_e228.x)), extent_2, _e237);
                    uvec4 _e244 = b_params.flags;
                    vec3 _e245 = pixel_of(mix(ca, cb, vec4(_e228.y)), extent_2, _e244);
                    float _e249 = b_params.settings.w;
                    uint _e253 = b_params.extent.z;
                    t = Step(_e249, (_e253 - 1u), 0u, 0.0);
                    uint i_end3_ = b_params.extent.w;
                    bool loop_init_2 = true;
                    while(true) {
                        if (!loop_init_2) {
                            uint _e296 = i_1;
                            i_1 = (_e296 + 1u);
                        }
                        loop_init_2 = false;
                        uint _e266 = i_1;
                        if ((_e266 < i_end3_)) {
                        } else {
                            break;
                        }
                        {
                            Step _e269 = t;
                            uint _e274 = t.level;
                            uvec4 _e276 = b_params.places[_e274];
                            uvec4 _e280 = b_params.extent;
                            uint _e285 = b_params.extent.z;
                            float _e289 = b_params.settings.z;
                            Step _e290 = stepped(t_depths, _e269, _e238, (_e245 - _e238), _e276.xy, _e280.xy, _e285, _e289);
                            t = _e290;
                            uint _e292 = t.state;
                            if ((_e292 != 0u)) {
                                break;
                            }
                        }
                    }
                    uint _e299 = t.state;
                    bool hit_1 = (_e299 == 1u);
                    float _e305 = t.at;
                    vec2 at = (mix(_e238.xy, _e245.xy, vec2((hit_1 ? _e305 : 0.0))) / extent_2);
                    uint _e312 = t.state;
                    float _e321 = t.sure;
                    result_1 = vec4((hit_1 ? 1.0 : ((_e312 == 0u) ? 2.0 : 0.0)), at, _e321);
                }
            }
        }
    }
    vec4 _e326 = result_1;
    imageStore(t_out, ivec2(ivec2(p_4)), _e326);
    {
        uint _e331 = b_params.frame.y;
        uint i_3 = (((p_4.y * _e331) + p_4.x) * 2u);
        vec4 _e339 = from;
        b_rays[i_3] = _e339;
        vec4 _e344 = way;
        b_rays[(i_3 + 1u)] = _e344;
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Screen {
    uvec4 screen;
};
layout(binding = 0,rgba16f) writeonly uniform highp image2D t_out;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_hits;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 5) uniform highp sampler2D t_scene;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Screen b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    vec4 c = vec4(0.0);
    Screen params = b_params;
    uvec2 p_4 = id_2.xy;
    if (((p_4.x >= params.screen.x) || (p_4.y >= params.screen.y))) {
        return;
    }
    vec4 hit_1 = texelFetch(t_hits, ivec2(ivec2(p_4)), 0);
    float sure_1 = ((hit_1.x == 1.0) ? clamp(hit_1.w, 0.0, 1.0) : 0.0);
    if ((params.screen.z == 2u)) {
        c = vec4((1.0 - sure_1), 0.0, 0.0, sure_1);
    } else {
        if ((sure_1 > 0.0)) {
            ivec2 side_2 = ivec2(uvec2(textureSize(t_scene, 0).xy));
            ivec2 q_3 = min(ivec2(ivec2((clamp(hit_1.yz, vec2(0.0), vec2(1.0)) * vec2(vec2(side_2))))), (side_2 - ivec2(1)));
            vec4 _e61 = texelFetch(t_scene, q_3, 0);
            c = vec4((max(_e61.xyz, vec3(0.0)) * sure_1), sure_1);
        }
    }
    vec4 _e71 = c;
    imageStore(t_out, ivec2(ivec2(p_4)), _e71);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Finer {
    uvec4 extent;
    vec4 settings;
};
layout(binding = 0,rgba16f) writeonly uniform highp image2D t_out;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_small;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Finer b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(vec4 finer(highp sampler2D small, highp sampler2D depth, highp sampler2D surface, ivec2 p_1, ivec2 large, ivec2 side, float by_depth, float power, bool shadow) {
    vec4 sum = vec4(0.0);
    float total = 0.0;
    int i_2 = 0;
    vec4 none = vec4((shadow ? 1.0 : 0.0), 0.0, 0.0, 0.0);
    vec4 own = texelFetch(surface, p_1, 0);
    if ((own.z < 0.02)) {
        return none;
    }
    vec4 _e22 = texelFetch(depth, p_1, 0);
    float z_3 = _e22.x;
    vec3 _e30 = opened(clamp(own.xy, vec2(-1.0), vec2(1.0)));
    vec2 q_2 = ((((vec2(vec2(p_1)) + vec2(0.5)) * vec2(vec2(side))) / vec2(vec2(large))) - vec2(0.5));
    ivec2 base = ivec2(ivec2(floor(q_2)));
    vec2 f = (q_2 - floor(q_2));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e144 = i_2;
            i_2 = (_e144 + 1);
        }
        loop_init_1 = false;
        int _e58 = i_2;
        if ((_e58 < 4)) {
        } else {
            break;
        }
        {
            int _e60 = i_2;
            int _e63 = i_2;
            ivec2 o = ivec2((_e60 & 1), (_e63 >> 1u));
            ivec2 k_2 = min(max((base + o), ivec2(0)), (side - ivec2(1)));
            ivec2 g = min(max(ivec2(ivec2((((vec2(vec2(k_2)) + vec2(0.5)) * vec2(vec2(large))) / vec2(vec2(side))))), ivec2(0)), (large - ivec2(1)));
            vec4 a_3 = texelFetch(surface, g, 0);
            if ((a_3.z < 0.02)) {
                continue;
            }
            float near = (((o.x != 0) ? f.x : (1.0 - f.x)) * ((o.y != 0) ? f.y : (1.0 - f.y)));
            vec3 _e121 = opened(clamp(a_3.xy, vec2(-1.0), vec2(1.0)));
            float cosine = max(dot(_e30, _e121), 0.0);
            vec4 _e126 = texelFetch(depth, g, 0);
            float w = ((near * exp((-(abs((_e126.x - z_3))) * by_depth))) * pow(cosine, power));
            vec4 _e136 = sum;
            vec4 _e138 = texelFetch(small, k_2, 0);
            sum = (_e136 + (_e138 * w));
            float _e141 = total;
            total = (_e141 + w);
        }
    }
    float _e146 = total;
    if ((_e146 > 1e-5)) {
        vec4 _e149 = sum;
        float _e150 = total;
        return (_e149 / vec4(_e150));
    }
    return none;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    Finer params = b_params;
    uvec2 p_4 = id_3.xy;
    if (((p_4.x >= params.extent.x) || (p_4.y >= params.extent.y))) {
        return;
    }
    vec4 _e37 = finer(t_small, t_depth, t_surface, ivec2(ivec2(p_4)), ivec2(ivec2(params.extent.xy)), ivec2(ivec2(params.extent.zw)), params.settings.x, params.settings.y, (params.settings.z > 0.5));
    imageStore(t_out, ivec2(ivec2(p_4)), _e37);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_scene;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 5) uniform highp sampler2D t_material;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 6) uniform highp sampler2D t_mirrored;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 7) uniform highp sampler2D t_around;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 8) uniform highp sampler2D t_contact;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 9) uniform highp sampler2D t_weight;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 10) uniform highp sampler2D t_old;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 11) uniform highp sampler2D t_direct;

)"),
NEMI_COMPUTE_GLSL(R"(vec4 nearest_texel(highp sampler2D t_1, ivec2 p_2, ivec2 large_1) {
    ivec2 side_1 = ivec2(uvec2(textureSize(t_1, 0).xy));
    vec4 _e23 = texelFetch(t_1, min(ivec2(ivec2((((vec2(vec2(p_2)) + vec2(0.5)) * vec2(vec2(side_1))) / vec2(vec2(large_1))))), (side_1 - ivec2(1))), 0);
    return _e23;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    vec3 more = vec3(0.0);
    vec4 r = vec4(0.0);
    vec4 a = vec4(0.0);
    vec4 c_1 = vec4(0.0);
    Screen params = b_params;
    if (((id_4.x >= params.screen.x) || (id_4.y >= params.screen.y))) {
        return;
    }
    ivec2 p_4 = ivec2(ivec2(id_4.xy));
    ivec2 large_2 = ivec2(ivec2(params.screen.xy));
    uint what = params.screen.z;
    vec4 base_1 = texelFetch(t_scene, p_4, 0);
    if ((true || (params.screen.w == 0u))) {
        vec4 _e44 = nearest_texel(t_mirrored, p_4, large_2);
        r = _e44;
        vec4 _e46 = nearest_texel(t_around, p_4, large_2);
        a = _e46;
        vec4 _e48 = nearest_texel(t_contact, p_4, large_2);
        c_1 = _e48;
    }
    if (((what & 1u) != 0u)) {
        vec4 w_1 = texelFetch(t_weight, p_4, 0);
        vec4 o_1 = texelFetch(t_old, p_4, 0);
        if (((w_1.w > 0.5) && (o_1.w > 0.5))) {
            vec3 _e66 = more;
            vec4 _e67 = r;
            float _e78 = r.w;
            more = (_e66 + ((_e67.xyz * clamp(w_1.xyz, vec3(0.0), vec3(1.0))) - (o_1.xyz * clamp(_e78, 0.0, 1.0))));
        }
    }
    if (((what & 2u) != 0u)) {
        vec4 m = texelFetch(t_material, p_4, 0);
        vec3 _e92 = more;
        vec4 _e93 = a;
        more = (_e92 + ((_e93.xyz * clamp(m.xyz, vec3(0.0), vec3(1.0))) * (1.0 - clamp(m.w, 0.0, 1.0))));
    }
    if (((what & 4u) != 0u)) {
        vec3 _e114 = more;
        vec4 _e117 = texelFetch(t_direct, p_4, 0);
        float _e120 = c_1.x;
        more = (_e114 - (_e117.xyz * (1.0 - clamp(_e120, 0.0, 1.0))));
    }
    vec3 _e130 = more;
    imageStore(t_out, p_4, vec4(max((base_1.xyz + _e130), vec3(0.0)), base_1.w));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 18) uniform highp sampler2D t_depth;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 19) uniform highp sampler2D t_surface;

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    vec3 more = vec3(0.0);
    vec4 r = vec4(0.0);
    vec4 a = vec4(0.0);
    vec4 c_1 = vec4(0.0);
    Screen params = b_params;
    if (((id_4.x >= params.screen.x) || (id_4.y >= params.screen.y))) {
        return;
    }
    ivec2 p_4 = ivec2(ivec2(id_4.xy));
    ivec2 large_2 = ivec2(ivec2(params.screen.xy));
    uint what = params.screen.z;
    vec4 base_1 = texelFetch(t_scene, p_4, 0);
    {
        if ((params.screen.w != 0u)) {
            if (((what & 1u) != 0u)) {
                vec4 _e53 = finer(t_mirrored, t_depth, t_surface, p_4, large_2, ivec2(uvec2(textureSize(t_mirrored, 0).xy)), 256.0, 16.0, false);
                r = _e53;
            }
            if (((what & 2u) != 0u)) {
                vec4 _e67 = finer(t_around, t_depth, t_surface, p_4, large_2, ivec2(uvec2(textureSize(t_around, 0).xy)), 256.0, 16.0, false);
                a = _e67;
            }
            if (((what & 4u) != 0u)) {
                vec4 _e81 = finer(t_contact, t_depth, t_surface, p_4, large_2, ivec2(uvec2(textureSize(t_contact, 0).xy)), 256.0, 16.0, true);
                c_1 = _e81;
            }
        }
    }
    if ((false || (params.screen.w == 0u))) {
        vec4 _e89 = nearest_texel(t_mirrored, p_4, large_2);
        r = _e89;
        vec4 _e91 = nearest_texel(t_around, p_4, large_2);
        a = _e91;
        vec4 _e93 = nearest_texel(t_contact, p_4, large_2);
        c_1 = _e93;
    }
    if (((what & 1u) != 0u)) {
        vec4 w_1 = texelFetch(t_weight, p_4, 0);
        vec4 o_1 = texelFetch(t_old, p_4, 0);
        if (((w_1.w > 0.5) && (o_1.w > 0.5))) {
            vec3 _e111 = more;
            vec4 _e112 = r;
            float _e123 = r.w;
            more = (_e111 + ((_e112.xyz * clamp(w_1.xyz, vec3(0.0), vec3(1.0))) - (o_1.xyz * clamp(_e123, 0.0, 1.0))));
        }
    }
    if (((what & 2u) != 0u)) {
        vec4 m = texelFetch(t_material, p_4, 0);
        vec3 _e137 = more;
        vec4 _e138 = a;
        more = (_e137 + ((_e138.xyz * clamp(m.xyz, vec3(0.0), vec3(1.0))) * (1.0 - clamp(m.w, 0.0, 1.0))));
    }
    if (((what & 4u) != 0u)) {
        vec3 _e159 = more;
        vec4 _e162 = texelFetch(t_direct, p_4, 0);
        float _e165 = c_1.x;
        more = (_e159 - (_e162.xyz * (1.0 - clamp(_e165, 0.0, 1.0))));
    }
    vec3 _e175 = more;
    imageStore(t_out, p_4, vec4(max((base_1.xyz + _e175), vec3(0.0)), base_1.w));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Screen {
    uvec4 screen;
};
layout(binding = 0,rg32f) writeonly uniform highp image2D t_out;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_level;

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_5 = gl_GlobalInvocationID;
    Screen params = b_params;
    if (((id_5.x >= params.screen.z) || (id_5.y >= params.screen.w))) {
        return;
    }
    vec4 _e24 = texelFetch(t_level, ivec2(ivec2(id_5.xy)), 0);
    imageStore(t_out, ivec2(ivec2((id_5.xy + params.screen.xy))), _e24);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Level {
    uvec4 extent;
    uvec4 control;
};
layout(binding = 0,rg32f) writeonly uniform highp image2D t_out;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_source;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Level b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_6 = gl_GlobalInvocationID;
    vec2 range = vec2(1.0, 0.0);
    uint y = 0u;
    uint x = 0u;
    vec2 d = vec2(0.0);
    Level params = b_params;
    if (((id_6.x >= params.extent.z) || (id_6.y >= params.extent.w))) {
        return;
    }
    uint mode_1 = params.control.z;
    uint x_end6_ = (((mode_1 == 1u) || (mode_1 == 2u)) ? 2u : 1u);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            uint _e88 = y;
            y = (_e88 + 1u);
        }
        loop_init_2 = false;
        uint _e28 = y;
        if ((_e28 < x_end6_)) {
        } else {
            break;
        }
        {
            x = 0u;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    uint _e85 = x;
                    x = (_e85 + 1u);
                }
                loop_init_3 = false;
                uint _e32 = x;
                if ((_e32 < x_end6_)) {
                } else {
                    break;
                }
                {
                    uint _e36 = x;
                    uint _e40 = y;
                    uvec2 q_3 = uvec2(((id_6.x * x_end6_) + _e36), ((id_6.y * x_end6_) + _e40));
                    if (((q_3.x >= params.extent.x) || (q_3.y >= params.extent.y))) {
                        continue;
                    }
                    vec4 _e56 = texelFetch(t_source, ivec2(ivec2(q_3)), 0);
                    d = _e56.xy;
                    if ((mode_1 < 2u)) {
                        float _e62 = d.x;
                        float _e64 = d.x;
                        d = vec2(((params.control.w != 0u) ? (1.0 - _e64) : _e62));
                    }
                    float _e74 = range.x;
                    float _e76 = d.x;
                    float _e79 = range.y;
                    float _e81 = d.y;
                    range = vec2(min(_e74, _e76), max(_e79, _e81));
                }
            }
        }
    }
    vec2 _e97 = range;
    imageStore(t_out, ivec2(ivec2((id_6.xy + params.control.xy))), vec4(_e97, 0.0, 0.0));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Waiting {
    vec4 from;
    vec4 way;
    uvec4 source;
};
struct Queue {
    uvec4 extent;
    vec4 settings;
};
layout(binding = 4) uniform highp sampler2D t_screen;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) readonly buffer Block0 { vec4 b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) buffer Block1 { Waiting b_queue[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 14) buffer Block2 { uint b_count[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Queue b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_7 = gl_GlobalInvocationID;
    Queue params = b_params;
    uint i_3 = id_7.x;
    if ((i_3 >= (params.extent.x * params.extent.y))) {
        return;
    }
    vec4 from_1 = b_rays[(i_3 * 2u)];
    vec4 way_1 = b_rays[((i_3 * 2u) + 1u)];
    if (((from_1.w <= 0.0) || (way_1.w <= 0.0))) {
        return;
    }
    uint _e31 = params.extent.x;
    vec4 hit_1 = texelFetch(t_screen, ivec2(ivec2(uvec2((i_3 - _e31 * (i_3 / _e31)), (i_3 / params.extent.x)))), 0);
    if (((hit_1.x == 1.0) && (hit_1.w >= params.settings.x))) {
        return;
    }
    uint _e52 = atomicAdd(b_count[0], 1u);
    uint place_2 = ((_e52 + 1u) - 1u);
    if ((place_2 >= params.extent.z)) {
        return;
    }
    b_queue[place_2].from = from_1;
    b_queue[place_2].way = way_1;
    b_queue[place_2].source = uvec4(i_3, 0u, 0u, 0u);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Screen {
    uvec4 screen;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_count[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_groups[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Screen b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_8 = gl_GlobalInvocationID;
    if ((id_8.x != 0u)) {
        return;
    }
    uint _e9 = b_count[0];
    uint _e13 = b_params.screen.x;
    b_groups[0] = max(1u, ((min(_e9, _e13) + 63u) / 64u));
    b_groups[1] = 1u;
    b_groups[2] = 1u;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Screen {
    uvec4 screen;
};
layout(std430, binding = 0) buffer Block0 { vec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_9 = gl_GlobalInvocationID;
    uint _e5 = b_params.screen.x;
    if ((id_9.x >= _e5)) {
        return;
    }
    b_out[(id_9.x * 2u)] = vec4(0.0);
    b_out[((id_9.x * 2u) + 1u)] = vec4(0.0);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Screen {
    uvec4 screen;
};
struct Found {
    vec4 place;
    vec4 normal;
    uvec4 source;
};
layout(std430, binding = 0) readonly buffer Block0 { Found b_found[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_count[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { vec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_10 = gl_GlobalInvocationID;
    Screen params = b_params;
    uint i_3 = id_10.x;
    uint _e6 = b_count[0];
    if ((i_3 >= min(_e6, params.screen.x))) {
        return;
    }
    uint p_4 = b_found[i_3].source.x;
    if ((p_4 >= params.screen.y)) {
        return;
    }
    vec4 _e26 = b_found[i_3].place;
    b_out[(p_4 * 2u)] = _e26;
    vec4 _e36 = b_found[i_3].normal;
    b_out[((p_4 * 2u) + 1u)] = _e36;
    return;
}

)")};

inline Kernel march() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}), 0, 8, 8, 1, 3};
}

inline Kernel screenRays() {
    return {joined(kMetal, {0, 1, 7, 8, 9, 10, 11, 12, 13, 5, 14}),
            joined(kGlsl, {0, 10, 2, 11, 12, 13, 8, 14, 15, 16, 17, 18, 19, 20}), 0, 8, 8, 1, 3};
}

inline Kernel screenRaysKept() {
    return {joined(kMetal, {0, 1, 7, 8, 9, 10, 11, 12, 13, 5, 15}),
            joined(kGlsl, {0, 10, 2, 11, 12, 21, 13, 8, 14, 15, 16, 17, 18, 19, 22}), 1, 8, 8, 1, 3};
}

inline Kernel colours() {
    return {joined(kMetal, {0, 16, 17}),
            joined(kGlsl, {0, 23, 24, 25, 26, 27}), 0, 8, 8, 1, 2};
}

inline Kernel enlarge() {
    return {joined(kMetal, {0, 18, 8, 19, 20}),
            joined(kGlsl, {0, 28, 29, 11, 12, 30, 14, 31, 32}), 0, 8, 8, 1, 3};
}

inline Kernel compose() {
    return {joined(kMetal, {0, 16, 21, 22}),
            joined(kGlsl, {0, 23, 33, 34, 35, 36, 37, 38, 39, 40, 26, 41, 42}), 0, 8, 8, 1, 10};
}

inline Kernel composeGuided() {
    return {joined(kMetal, {0, 16, 8, 19, 21, 23}),
            joined(kGlsl, {0, 23, 33, 34, 35, 36, 37, 38, 39, 40, 43, 44, 26, 14, 31, 41, 45}), 0, 8, 8, 1, 10};
}

inline Kernel placeLevel() {
    return {joined(kMetal, {0, 16, 24}),
            joined(kGlsl, {0, 46, 47, 26, 48}), 0, 8, 8, 1, 1};
}

inline Kernel makeLevel() {
    return {joined(kMetal, {0, 25, 26}),
            joined(kGlsl, {0, 49, 50, 51, 52}), 0, 8, 8, 1, 1};
}

inline Kernel unanswered() {
    return {joined(kMetal, {0, 27, 28, 29}),
            joined(kGlsl, {53, 54, 55, 56, 57, 58, 59}), 3, 64, 1, 0, 1};
}

inline Kernel groupsOf() {
    return {joined(kMetal, {0, 16, 30}),
            joined(kGlsl, {60, 61, 62, 63, 64}), 2};
}

inline Kernel noAnswers() {
    return {joined(kMetal, {0, 16, 31}),
            joined(kGlsl, {60, 65, 63, 66}), 1};
}

inline Kernel putAnswers() {
    return {joined(kMetal, {0, 32, 16, 33}),
            joined(kGlsl, {60, 67, 68, 69, 63, 70}), 3};
}

} // namespace nemi::compute::mixed_screen
