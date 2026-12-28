// Made by tools/fledge/shaders.py from probe_light.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::probe_light {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Probe {
    float4 aside;
    uint4 state;
};

)"),
NEMI_MSL_SOURCE(R"(struct Rays {
    uint4 sides;
    uint4 batch;
    float4 origin;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint mixed(uint v) {
    uint x = v;
    x = (x ^ (x >> 16)) * 2146121005u;
    x = (x ^ (x >> 15)) * 2221713035u;
    return x ^ (x >> 16);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device float4* rays [[buffer(0)]], const device Probe* probes [[buffer(1)]], constant Rays& params [[buffer(8)]]) {
    uint i = id.x;
    uint count = params.batch.z;
    if (i >= (params.batch.y * count)) {
        return;
    }
    uint p = params.batch.x + i / count;
    uint3 side = params.sides.xyz;
    float3 cell = float3(float(p % side.x), float((p / side.x) % side.y), float(p / side.x / side.y));
    float ray = float(i % count);
    float z = 1.0f - 2.0f * (ray + 0.5f) / float(count);
    float a = 2.3999631f * ray + 6.2831855f * float(mixed(p ^ mixed(params.batch.w)) & 65535u) / 65536.0f;
    float r = sqrt(max(0.0f, 1.0f - z * z));
    rays[i * 2u] = float4(params.origin.xyz + cell * params.origin.w + probes[p].aside.xyz, 1.0f);
    rays[(i * 2u) + 1u] = float4(r * cos(a), r * sin(a), z, 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(struct Evidence {
    uint4 batch;
    float4 settings;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* hits [[buffer(0)]], device uint4* out [[buffer(1)]], constant Evidence& params [[buffer(8)]]) {
    uint i = id.x;
    uint count = params.batch.z;
    if (i >= params.batch.y) {
        return;
    }
    uint hit = uint(0);
    uint clear = uint(0);
    for (uint j = 0u, j_end1 = count; j < j_end1; j++) {
        float state = hits[((i * count) + j) * 2u].y;
        if (state == 1.0f) {
            hit = hit + 1u;
        }
        if (state == 2.0f) {
            clear = clear + 1u;
        }
    }
    out[params.batch.x + i] = uint4(hit, clear, (count - hit) - clear, select(uint(0), uint(1), float(hit + clear) / float(count) >= params.settings.x));
}

)"),
NEMI_MSL_SOURCE(R"(struct Query {
    float4 place;
    float4 normal;
    float4 out_way;
    uint4 who;
};

)"),
NEMI_MSL_SOURCE(R"(struct Counts {
    uint4 counts;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool finite(float4 v) {
    uint e = uint(2139095040);
    return ((((as_type<uint>(v.x) & e) != e) && ((as_type<uint>(v.y) & e) != e)) && ((as_type<uint>(v.z) & e) != e)) && ((as_type<uint>(v.w) & e) != e);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* rays [[buffer(0)]], const device float4* hits [[buffer(1)]], device Query* out [[buffer(2)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    float4 o = rays[i * 2u];
    float4 d = rays[(i * 2u) + 1u];
    float4 h = hits[i * 2u];
    float4 n = hits[(i * 2u) + 1u];
    float4 place = float4(0.0f);
    float4 normal = float4(0.0f);
    float4 back = float4(0.0f);
    if (((((((((h.y == 1.0f) && (h.x >= 0.0f)) && (n.w > 0.0f)) && finite(o)) && finite(d)) && finite(h)) && finite(n)) && (dot(d.xyz, d.xyz) > 1e-8f)) && (dot(n.xyz, n.xyz) > 1e-8f)) {
        float3 way = normalize(d.xyz);
        float4 p = float4(o.xyz + way * h.x, 1.0f);
        if (finite(p)) {
            place = p;
            normal = float4(normalize(n.xyz), 1.0f);
            back = float4(-way, 1.0f);
        }
    }
    out[i].place = place;
    out[i].normal = normal;
    out[i].out_way = back;
    out[i].who = uint4(i, params.counts.y, params.counts.z, params.counts.w);
}

)"),
NEMI_MSL_SOURCE(R"(struct Lighting {
    float4 base;
    float4 direct;
    float4 glow;
};

)"),
NEMI_MSL_SOURCE(R"(struct Skies {
    float4 sky;
    float4 ground;
    uint4 counts;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* rays [[buffer(0)]], const device float4* hits [[buffer(1)]], const device Lighting* surfaces [[buffer(2)]], device float4* out [[buffer(3)]], constant Skies& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    float state = hits[i * 2u].y;
    float4 light = float4(0.0f);
    if (state == 2.0f) {
        float t = clamp(rays[(i * 2u) + 1u].z * 0.5f + 0.5f, 0.0f, 1.0f);
        float4 sky = mix(params.ground, params.sky, float4(t));
        float sure = clamp(sky.w, 0.0f, 1.0f);
        light = float4(max(sky.xyz, float3(0.0f)) * sure, sure);
    } else if ((state == 1.0f) && (surfaces[i].base.w > 0.0f)) {
        float4 base = surfaces[i].base;
        float sure = clamp(base.w, 0.0f, 1.0f);
        float3 c = clamp(base.xyz, float3(0.0f), float3(1.0f)) * max(surfaces[i].direct.xyz, float3(0.0f)) * 0.31830987f + max(surfaces[i].glow.xyz, float3(0.0f));
        light = float4(c * sure, sure);
    }
    out[i] = light;
}

)"),
NEMI_MSL_SOURCE(R"(struct Batch {
    uint4 tile;
    uint4 batch;
    float4 settings;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 sign_of(float2 v) {
    return float2(select(-1.0f, 1.0f, v.x >= 0.0f), select(-1.0f, 1.0f, v.y >= 0.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 unfolded(float2 p) {
    float z = 1.0f - abs(p.x) - abs(p.y);
    float2 q = p;
    if (z < 0.0f) {
        q = (float2(1.0f) - abs(p.yx)) * sign_of(p);
    }
    return normalize(float3(q, z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 way_of(uint2 t, uint r) {
    uint x = t.x;
    uint y = t.y;
    if ((t.x == 0u) || (t.x == (r + 1u))) {
        x = select(r, uint(1), t.x == 0u);
        y = (r + 1u) - t.y;
    }
    if ((t.y == 0u) || (t.y == (r + 1u))) {
        y = select(r, uint(1), t.y == 0u);
        x = (r + 1u) - x;
    }
    float2 s = clamp(float2(float(x), float(y)), float2(1.0f), float2(float(r)));
    return unfolded((s - float2(0.5f)) / float(r) * 2.0f - float2(1.0f));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> atlas [[texture(0)]], const device float4* rays [[buffer(0)]], const device float4* light [[buffer(1)]], constant Batch& params [[buffer(8)]]) {
    uint i = id.x;
    uint side = params.tile.y;
    uint area = side * side;
    if (i >= (params.batch.y * area)) {
        return;
    }
    uint own = i / area;
    uint p = params.batch.x + own;
    if (p >= params.tile.w) {
        return;
    }
    uint2 t = uint2(i % side, (i % area) / side);
    float3 n = way_of(t, params.tile.x);
    float3 sum = float3(0.0f);
    float known = float(0.0f);
    float total = float(0.0f);
    for (uint j = 0u, j_end1 = params.batch.z; j < j_end1; j++) {
        uint k = (own * params.batch.z) + j;
        float w = max(0.0f, dot(n, rays[(k * 2u) + 1u].xyz));
        float4 l = light[k];
        sum = sum + l.xyz * w;
        known += clamp(l.w, 0.0f, 1.0f) * w;
        total += w;
    }
    float4 out = float4(0.0f);
    if (known > 1e-6f) {
        out = float4(clamp(sum * (3.1415927f / known), float3(0.0f), float3(65504.0f)), 0.0f);
    }
    if (total > 1e-6f) {
        out.w = known / total;
    }
    atlas.write(out, uint2(int2(int2(uint2(p % params.tile.z, p / params.tile.z) * side + t))));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> atlas [[texture(0)]], const device float4* rays [[buffer(0)]], const device float4* hits [[buffer(1)]], constant Batch& params [[buffer(8)]]) {
    uint i = id.x;
    uint side = params.tile.y;
    uint area = side * side;
    if (i >= (params.batch.y * area)) {
        return;
    }
    uint own = i / area;
    uint p = params.batch.x + own;
    if (p >= params.tile.w) {
        return;
    }
    uint2 t = uint2(i % side, (i % area) / side);
    float3 n = way_of(t, params.tile.x);
    float one = float(0.0f);
    float two = float(0.0f);
    float known = float(0.0f);
    float total = float(0.0f);
    for (uint j = 0u, j_end1 = params.batch.z; j < j_end1; j++) {
        uint k = (own * params.batch.z) + j;
        float w = powr(max(0.0f, dot(n, rays[(k * 2u) + 1u].xyz)), params.settings.y);
        total += w;
        float4 h = hits[k * 2u];
        if ((h.y != 1.0f) && (h.y != 2.0f)) {
            continue;
        }
        float d = select(clamp(h.x / params.settings.x, 0.0f, 1.0f), 1.0f, h.y == 2.0f);
        one += w * d;
        two += w * d * d;
        known += w;
    }
    float4 out = float4(0.0f);
    if ((known > 1e-6f) && (total > 1e-6f)) {
        out = float4(one / known, two / known, 0.0f, known / total);
    }
    atlas.write(out, uint2(int2(int2(uint2(p % params.tile.z, p / params.tile.z) * side + t))));
}

)"),
NEMI_MSL_SOURCE(R"(struct Blend {
    uint4 extent;
    uint4 tile;
    float4 settings;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> out [[texture(0)]], texture2d<float> before [[texture(1)]], texture2d<float> fresh [[texture(2)]], constant Blend& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= (params.extent.x * params.extent.y)) {
        return;
    }
    uint2 p = uint2(i % params.extent.x, i / params.extent.x);
    uint probe = p.x / params.tile.x + (p.y / params.tile.x * params.tile.y);
    float4 old = float4(0.0f);
    if (params.extent.z == 0u) {
        old = before.read(uint2(int2(int2(p))));
    }
    float4 result = old;
    if ((probe >= params.tile.z) && ((probe - params.tile.z) < params.tile.w)) {
        float4 new_ = fresh.read(uint2(int2(int2(p))));
        if ((params.extent.z != 0u) || (old.w <= 0.0f)) {
            result = new_;
        } else if (new_.w <= 0.0f) {
            result = float4(old.xyz, old.w * params.settings.w);
        } else {
            float change = length(new_.xyz - old.xyz) / max(length(old.xyz), 0.001f);
            float h = select(params.settings.x, min(params.settings.x, params.settings.z), change > params.settings.y);
            float a = h * clamp(old.w, 0.0f, 1.0f);
            float b = (1.0f - h) * clamp(new_.w, 0.0f, 1.0f);
            result = float4((old.xyz * a + new_.xyz * b) / max(a + b, 1e-8f), clamp(a + b, 0.0f, 1.0f));
            if (params.extent.w != 0u) {
                float one = clamp(result.x, 0.0f, 1.0f);
                result = float4(one, clamp(result.y, one * one, 1.0f), result.z, result.w);
            }
        }
    }
    out.write(result, uint2(int2(int2(p))));
}

)"),
NEMI_MSL_SOURCE(R"(struct Scroll {
    uint4 extent;
    uint4 tile;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> out [[texture(0)]], texture2d<float> source [[texture(1)]], const device uint* from [[buffer(0)]], constant Scroll& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= (params.extent.x * params.extent.y)) {
        return;
    }
    uint2 p = uint2(i % params.extent.x, i / params.extent.x);
    uint side = params.tile.x;
    uint probe = p.x / side + (p.y / side * params.tile.y);
    float4 value = float4(0.0f);
    if (probe < params.tile.z) {
        uint old = from[probe];
        if (old < params.tile.z) {
            value = source.read(uint2(int2(int2(uint2(((old % params.tile.y) * side) + (p.x % side), (old / params.tile.y * side) + (p.y % side))))));
        }
    }
    out.write(value, uint2(int2(int2(p))));
}

)"),
NEMI_MSL_SOURCE(R"(struct Ask {
    uint4 sides;
    uint4 light;
    uint4 distances;
    uint4 who;
    float4 origin;
    float4 settings;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool same_who(uint4 q, uint4 who) {
    return ((q.y == who.x) && (q.z == who.y)) && (q.w == who.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 texel_of(texture2d<float> atlas, uint4 tile, uint probe, float2 uv) {
    if (probe >= tile.w) {
        return float4(0.0f);
    }
    float2 f = clamp(uv, float2(0.0f), float2(1.0f)) * float(tile.x) + float2(0.5f);
    int2 base = int2(int2(uint2(probe % tile.z, probe / tile.z) * tile.y)) + int2(int2(floor(f)));
    float2 t = f - floor(f);
    float4 sum = float4(0.0f);
    for (int k = 0, k_end1 = 4; k < k_end1; k++) {
        int2 o = int2(k & 1, k >> 1);
        float4 v = atlas.read(uint2(base + o));
        sum = sum + float4(v.xyz * v.w, v.w) * (select(1.0f - t.x, t.x, o.x != 0) * select(1.0f - t.y, t.y, o.y != 0));
    }
    if (sum.w <= 1e-6f) {
        return float4(0.0f);
    }
    return float4(sum.xyz / sum.w, sum.w);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 folded(float3 way) {
    float s = abs(way.x) + abs(way.y) + abs(way.z);
    if (!(s > 0.0f)) {
        return float2(0.5f);
    }
    float3 n = way / s;
    float2 p = n.xy;
    if (n.z < 0.0f) {
        p = (float2(1.0f) - abs(n.yx)) * sign_of(n.xy);
    }
    return p * 0.5f + float2(0.5f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float seen(float4 m, float distance_, float least, float power) {
    if ((m.w <= 0.0f) || (distance_ > 1.0f)) {
        return 0.0f;
    }
    float d = max(0.0f, distance_ - m.x);
    float spread = max(least, m.y - m.x * m.x);
    return clamp(m.w, 0.0f, 1.0f) * powr(clamp(spread / max(spread + d * d, 1e-8f), 0.0f, 1.0f), power);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float> light [[texture(0)]], texture2d<float> distances [[texture(1)]], const device Probe* probes [[buffer(0)]], const device Query* queries [[buffer(1)]], device float4* out [[buffer(2)]], constant Ask& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.sides.w) {
        return;
    }
    Query q = queries[i];
    float4 result = float4(0.0f);
    uint3 side = params.sides.xyz;
    float gap = params.origin.w;
    float3 cell = (q.place.xyz - params.origin.xyz) / gap;
    float3 last = float3(float3(side - uint3(1u)));
    if (((((q.place.w > 0.0f) && (q.normal.w > 0.0f)) && same_who(q.who, params.who)) && (dot(q.normal.xyz, q.normal.xyz) > 1e-8f)) && (!((((((cell.x < 0.0f) || (cell.y < 0.0f)) || (cell.z < 0.0f)) || (cell.x > last.x)) || (cell.y > last.y)) || (cell.z > last.z)))) {
        float3 n = normalize(q.normal.xyz);
        uint3 base = min(uint3(uint3(floor(cell))), side - uint3(2u));
        float3 f = clamp(cell - float3(float3(base)), float3(0.0f), float3(1.0f));
        float3 sum = float3(0.0f);
        float weights = float(0.0f);
        float total = float(0.0f);
        for (uint k = uint(0), k_end2 = 8u; k < k_end2; k++) {
            uint3 c = base + uint3(k & 1u, (k >> 1) & 1u, (k >> 2) & 1u);
            uint p = c.x + (side.x * (c.y + (side.y * c.z)));
            float w = select(1.0f - f.x, f.x, (k & 1u) != 0u) * select(1.0f - f.y, f.y, (k & 2u) != 0u) * select(1.0f - f.z, f.z, (k & 4u) != 0u);
            total += w;
            if (probes[p].state.x == 2u) {
                continue;
            }
            float3 d = q.place.xyz + n * params.settings.y - (params.origin.xyz + float3(float3(c)) * gap + probes[p].aside.xyz);
            float long_ = length(d);
            float3 way = n;
            if (long_ > 1e-6f) {
                way = d / long_;
            }
            float4 m = texel_of(distances, params.distances, p, folded(way));
            float4 l = texel_of(light, params.light, p, folded(n));
            float facing = clamp(dot(n, -way) * 0.5f + 0.5f, 0.0f, 1.0f);
            w = w * facing * facing * seen(m, long_ / params.settings.x, params.settings.z, params.settings.w) * clamp(l.w, 0.0f, 1.0f);
            sum = sum + l.xyz * w;
            weights += w;
        }
        if (weights > 1e-6f) {
            result = float4(sum / weights, clamp(weights / max(total, 1e-6f), 0.0f, 1.0f));
        }
    }
    out[i] = result;
}

)"),
NEMI_MSL_SOURCE(R"(struct Compose {
    float4 origin;
    float4 settings;
    uint4 sides;
    uint4 who;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Query* queries [[buffer(0)]], const device float4* fine [[buffer(1)]], const device float4* coarse [[buffer(2)]], device float4* out [[buffer(3)]], constant Compose& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.sides.w) {
        return;
    }
    float4 result = float4(0.0f);
    if ((queries[i].place.w > 0.0f) && same_who(queries[i].who, params.who)) {
        float3 c = (queries[i].place.xyz - params.origin.xyz) / params.origin.w;
        float3 e = min(c, float3(float3(params.sides.xyz - uint3(1u))) - c);
        float inside = min(e.x, min(e.y, e.z)) / params.settings.x;
        float t = select(0.0f, min(inside, 1.0f), inside > 0.0f);
        float4 f = fine[i];
        float4 g = coarse[i];
        float a = t * t * (3.0f - 2.0f * t) * clamp(f.w, 0.0f, 1.0f);
        float b = (1.0f - a) * clamp(g.w, 0.0f, 1.0f);
        if (a + b > 1e-6f) {
            result = float4((f.xyz * a + g.xyz * b) / (a + b), clamp(a + b, 0.0f, 1.0f));
        }
    }
    out[i] = result;
}

)"),
NEMI_MSL_SOURCE(R"(struct Pixels {
    float4 back[4];
    float4 grid[3];
    float4 eye;
    float4 depth;
    uint4 extent;
    uint4 who;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float> depth [[texture(0)]], texture2d<float> surface [[texture(1)]], device Query* out [[buffer(0)]], constant Pixels& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= (params.extent.x * params.extent.y)) {
        return;
    }
    int2 p = int2(int2(uint2(i % params.extent.x, i / params.extent.x)));
    out[i].place = float4(0.0f);
    out[i].normal = float4(0.0f);
    out[i].out_way = float4(0.0f);
    out[i].who = uint4(i, params.extent.z, params.who.x, params.who.y);
    float z = depth.read(uint2(p)).x;
    float4 s = surface.read(uint2(p));
    if ((((!finite(s)) || (!((s.z >= 0.02f) && (s.z <= 1.0f)))) || (!((z >= 0.0f) && (z <= 1.0f)))) || (abs(z - params.depth.z) < 1e-7f)) {
        return;
    }
    float2 uv = (float2(float2(p)) + float2(0.5f)) / float2(float2(params.extent.xy));
    float4 c = float4(uv.x * 2.0f - 1.0f, (uv.y * 2.0f - 1.0f) * params.depth.w, z * params.depth.x + params.depth.y, 1.0f);
    float4 h = float4(dot(params.back[0], c), dot(params.back[1], c), dot(params.back[2], c), dot(params.back[3], c));
    if ((!finite(h)) || (abs(h.w) < 1e-8f)) {
        return;
    }
    float4 world = float4(h.xyz / h.w, 1.0f);
    float4 n = float4(unfolded(s.xy), 0.0f);
    float4 o = float4(params.eye.xyz - world.xyz, 0.0f);
    float3 place = float3(dot(params.grid[0], world), dot(params.grid[1], world), dot(params.grid[2], world));
    float3 normal = float3(dot(params.grid[0], n), dot(params.grid[1], n), dot(params.grid[2], n));
    float3 eye = float3(dot(params.grid[0], o), dot(params.grid[1], o), dot(params.grid[2], o));
    if (((((!finite(float4(place, 0.0f))) || (!finite(float4(normal, 0.0f)))) || (!finite(float4(eye, 0.0f)))) || (dot(normal, normal) < 1e-8f)) || (dot(eye, eye) < 1e-8f)) {
        return;
    }
    out[i].place = float4(place, 1.0f);
    out[i].normal = float4(normalize(normal), 1.0f);
    out[i].out_way = float4(normalize(eye), s.z);
}

)"),
NEMI_MSL_SOURCE(R"(struct Screen {
    uint4 screen;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float> material_map [[texture(0)]], texture2d<float> energy_map [[texture(1)]], texture2d<float> around_map [[texture(2)]], const device Query* queries [[buffer(0)]], device float4* material [[buffer(1)]], device float4* energy [[buffer(2)]], device float4* around [[buffer(3)]], constant Screen& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= (params.screen.x * params.screen.y)) {
        return;
    }
    float4 m = float4(0.0f);
    float4 e = float4(0.0f);
    float4 a = float4(0.0f);
    if (((queries[i].place.w > 0.0f) && (queries[i].normal.w > 0.0f)) && (queries[i].who.x == i)) {
        int2 p = int2(int2(uint2(i % params.screen.x, i / params.screen.x)));
        float4 tm = material_map.read(uint2(p));
        float4 te = energy_map.read(uint2(p));
        float4 ta = around_map.read(uint2(p));
        if (((finite(tm) && finite(te)) && finite(ta)) && (te.w > 0.0f)) {
            m = clamp(tm, float4(0.0f), float4(1.0f));
            e = float4(clamp(te.xyz, float3(0.0f), float3(1.0f)), 1.0f);
            a = float4(max(ta.xyz, float3(0.0f)), 1.0f);
        }
    }
    material[i] = m;
    energy[i] = e;
    around[i] = a;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> out [[texture(0)]], const device float4* light [[buffer(0)]], const device float4* material [[buffer(1)]], const device float4* energy [[buffer(2)]], const device float4* around [[buffer(3)]], constant Screen& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= (params.screen.x * params.screen.y)) {
        return;
    }
    float4 l = light[i];
    float4 m = material[i];
    float4 e = energy[i];
    float4 result = float4(0.0f);
    if ((e.w > 0.0f) && (l.w > 0.0f)) {
        float sure = clamp(l.w, 0.0f, 1.0f);
        float3 c = max(l.xyz, float3(0.0f)) * clamp(m.xyz, float3(0.0f), float3(1.0f)) * (1.0f - clamp(m.w, 0.0f, 1.0f)) * clamp(e.xyz, float3(0.0f), float3(1.0f)) * 0.31830987f;
        result = float4(clamp((c - around[i].xyz) * sure, float3(-65504.0f), float3(65504.0f)), sure);
    }
    out.write(result, uint2(int2(int2(uint2(i % params.screen.x, i / params.screen.x)))));
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Probe {
    vec4 aside;
    uvec4 state;
};
struct Rays {
    uvec4 sides;
    uvec4 batch;
    vec4 origin;
};
layout(std430, binding = 0) buffer Block0 { vec4 b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Probe b_probes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Rays b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uint mixed(uint v) {
    uint x = 0u;
    x = v;
    uint _e2 = x;
    uint _e3 = x;
    x = ((_e2 ^ (_e3 >> 16u)) * 2146121005u);
    uint _e9 = x;
    uint _e10 = x;
    x = ((_e9 ^ (_e10 >> 15u)) * 2221713035u);
    uint _e16 = x;
    uint _e17 = x;
    return (_e16 ^ (_e17 >> 16u));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    Rays params = b_params;
    uint i = id.x;
    uint count = params.batch.z;
    if ((i >= (params.batch.y * count))) {
        return;
    }
    uint p_2 = (params.batch.x + (i / count));
    uvec3 side = params.sides.xyz;
    uint _e16 = side.x;
    uint _e20 = (p_2 / side.x);
    uint _e21 = side.y;
    vec3 cell = vec3(float((p_2 - _e16 * (p_2 / _e16))), float((_e20 - _e21 * (_e20 / _e21))), float(((p_2 / side.x) / side.y)));
    float ray = float((i - count * (i / count)));
    float z_1 = (1.0 - ((2.0 * (ray + 0.5)) / float(count)));
    uint _e44 = mixed(params.batch.w);
    uint _e46 = mixed((p_2 ^ _e44));
    float a_1 = ((2.3999631 * ray) + ((6.2831855 * float((_e46 & 65535u))) / 65536.0));
    float r_1 = sqrt(max(0.0, (1.0 - (z_1 * z_1))));
    vec4 _e74 = b_probes[p_2].aside;
    b_rays[(i * 2u)] = vec4(((params.origin.xyz + (cell * params.origin.w)) + _e74.xyz), 1.0);
    b_rays[((i * 2u) + 1u)] = vec4((r_1 * cos(a_1)), (r_1 * sin(a_1)), z_1, 0.0);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Evidence {
    uvec4 batch;
    vec4 settings;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_hits[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uvec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Evidence b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint hit = 0u;
    uint clear = 0u;
    uint j = 0u;
    Evidence params = b_params;
    uint i = id_1.x;
    uint j_end1_ = params.batch.z;
    if ((i >= params.batch.y)) {
        return;
    }
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            uint _e37 = j;
            j = (_e37 + 1u);
        }
        loop_init_1 = false;
        uint _e15 = j;
        if ((_e15 < j_end1_)) {
        } else {
            break;
        }
        {
            uint _e19 = j;
            float state = b_hits[(((i * j_end1_) + _e19) * 2u)].y;
            if ((state == 1.0)) {
                uint _e28 = hit;
                hit = (_e28 + 1u);
            }
            if ((state == 2.0)) {
                uint _e33 = clear;
                clear = (_e33 + 1u);
            }
        }
    }
    uint _e44 = hit;
    uint _e45 = clear;
    uint _e46 = hit;
    uint _e48 = clear;
    uint _e52 = hit;
    uint _e53 = clear;
    b_out[(params.batch.x + i)] = uvec4(_e44, _e45, ((j_end1_ - _e46) - _e48), (((float((_e52 + _e53)) / float(j_end1_)) >= params.settings.x) ? 1u : 0u));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Query {
    vec4 place;
    vec4 normal;
    vec4 out_way;
    uvec4 who;
};
struct Counts {
    uvec4 counts;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { vec4 b_hits[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { Query b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Counts b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool finite(vec4 v_1) {
    bool local_14 = false;
    bool local_15 = false;
    bool local_16 = false;
    if (((floatBitsToUint(v_1.x) & 2139095040u) != 2139095040u)) {
        local_14 = ((floatBitsToUint(v_1.y) & 2139095040u) != 2139095040u);
    } else {
        local_14 = false;
    }
    bool _e13 = local_14;
    if (_e13) {
        local_15 = ((floatBitsToUint(v_1.z) & 2139095040u) != 2139095040u);
    } else {
        local_15 = false;
    }
    bool _e21 = local_15;
    if (_e21) {
        local_16 = ((floatBitsToUint(v_1.w) & 2139095040u) != 2139095040u);
    } else {
        local_16 = false;
    }
    bool _e29 = local_16;
    return _e29;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    vec4 place = vec4(0.0);
    vec4 normal = vec4(0.0);
    vec4 back = vec4(0.0);
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    Counts params = b_params;
    uint i = id_2.x;
    if ((i >= params.counts.x)) {
        return;
    }
    vec4 o_1 = b_rays[(i * 2u)];
    vec4 d_1 = b_rays[((i * 2u) + 1u)];
    vec4 h = b_hits[(i * 2u)];
    vec4 n_1 = b_hits[((i * 2u) + 1u)];
    if ((((h.y == 1.0) && (h.x >= 0.0)) && (n_1.w > 0.0))) {
        bool _e53 = finite(o_1);
        local = _e53;
    } else {
        local = false;
    }
    bool _e55 = local;
    if (_e55) {
        bool _e58 = finite(d_1);
        local_1 = _e58;
    } else {
        local_1 = false;
    }
    bool _e60 = local_1;
    if (_e60) {
        bool _e63 = finite(h);
        local_2 = _e63;
    } else {
        local_2 = false;
    }
    bool _e65 = local_2;
    if (_e65) {
        bool _e68 = finite(n_1);
        local_3 = _e68;
    } else {
        local_3 = false;
    }
    bool _e70 = local_3;
    if (((_e70 && (dot(d_1.xyz, d_1.xyz) > 1e-8)) && (dot(n_1.xyz, n_1.xyz) > 1e-8))) {
        vec3 way_2 = normalize(d_1.xyz);
        vec4 p_2 = vec4((o_1.xyz + (way_2 * h.x)), 1.0);
        bool _e91 = finite(p_2);
        if (_e91) {
            place = p_2;
            normal = vec4(normalize(n_1.xyz), 1.0);
            back = vec4(-(way_2), 1.0);
        }
    }
    vec4 _e102 = place;
    b_out[i].place = _e102;
    vec4 _e106 = normal;
    b_out[i].normal = _e106;
    vec4 _e110 = back;
    b_out[i].out_way = _e110;
    b_out[i].who = uvec4(i, params.counts.y, params.counts.z, params.counts.w);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Lighting {
    vec4 base;
    vec4 direct;
    vec4 glow;
};
struct Skies {
    vec4 sky;
    vec4 ground;
    uvec4 counts;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { Lighting b_surfaces[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { vec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Skies b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    vec4 light = vec4(0.0);
    bool local_4 = false;
    Skies params = b_params;
    uint i = id_3.x;
    if ((i >= params.counts.x)) {
        return;
    }
    float state = b_hits[(i * 2u)].y;
    if ((state == 2.0)) {
        float _e25 = b_rays[((i * 2u) + 1u)].z;
        float t_2 = clamp(((_e25 * 0.5) + 0.5), 0.0, 1.0);
        vec4 sky = mix(params.ground, params.sky, vec4(t_2));
        float sure = clamp(sky.w, 0.0, 1.0);
        light = vec4((max(sky.xyz, vec3(0.0)) * sure), sure);
    } else {
        if ((state == 1.0)) {
            float _e55 = b_surfaces[i].base.w;
            local_4 = (_e55 > 0.0);
        } else {
            local_4 = false;
        }
        bool _e59 = local_4;
        if (_e59) {
            vec4 base_1 = b_surfaces[i].base;
            float sure_1 = clamp(base_1.w, 0.0, 1.0);
            vec4 _e77 = b_surfaces[i].direct;
            vec4 _e88 = b_surfaces[i].glow;
            vec3 c = (((clamp(base_1.xyz, vec3(0.0), vec3(1.0)) * max(_e77.xyz, vec3(0.0))) * 0.31830987) + max(_e88.xyz, vec3(0.0)));
            light = vec4((c * sure_1), sure_1);
        }
    }
    vec4 _e98 = light;
    b_out[i] = _e98;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Batch {
    uvec4 tile;
    uvec4 batch;
    vec4 settings;
};
layout(binding = 0,rgba16f) writeonly uniform highp image2D t_atlas;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) readonly buffer Block0 { vec4 b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) readonly buffer Block1 { vec4 b_light[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Batch b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(vec2 sign_of(vec2 v_2) {
    return vec2(((v_2.x >= 0.0) ? 1.0 : -1.0), ((v_2.y >= 0.0) ? 1.0 : -1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 unfolded(vec2 p) {
    vec2 q = vec2(0.0);
    float z = ((1.0 - abs(p.x)) - abs(p.y));
    q = p;
    if ((z < 0.0)) {
        vec2 _e16 = sign_of(p);
        q = ((vec2(1.0) - abs(p.yx)) * _e16);
    }
    vec2 _e18 = q;
    return normalize(vec3(_e18, z));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 way_of(uvec2 t, uint r) {
    uint x_1 = 0u;
    uint y = 0u;
    x_1 = t.x;
    y = t.y;
    if (((t.x == 0u) || (t.x == (r + 1u)))) {
        x_1 = ((t.x == 0u) ? 1u : r);
        y = ((r + 1u) - t.y);
    }
    if (((t.y == 0u) || (t.y == (r + 1u)))) {
        y = ((t.y == 0u) ? 1u : r);
        uint _e38 = x_1;
        x_1 = ((r + 1u) - _e38);
    }
    uint _e40 = x_1;
    uint _e42 = y;
    vec2 s = clamp(vec2(float(_e40), float(_e42)), vec2(1.0), vec2(float(r)));
    vec3 _e61 = unfolded(((((s - vec2(0.5)) / vec2(float(r))) * 2.0) - vec2(1.0)));
    return _e61;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    vec3 sum = vec3(0.0);
    float known = 0.0;
    float total = 0.0;
    uint j_1 = 0u;
    vec4 out_ = vec4(0.0);
    Batch params = b_params;
    uint i = id_4.x;
    uint side = params.tile.y;
    uint area = (side * side);
    if ((i >= (params.batch.y * area))) {
        return;
    }
    uint own = (i / area);
    uint p_2 = (params.batch.x + own);
    if ((p_2 >= params.tile.w)) {
        return;
    }
    uvec2 t_2 = uvec2((i - side * (i / side)), ((i - area * (i / area)) / side));
    vec3 _e24 = way_of(t_2, params.tile.x);
    uint j_end2_ = params.batch.z;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            uint _e71 = j_1;
            j_1 = (_e71 + 1u);
        }
        loop_init_1 = false;
        uint _e36 = j_1;
        if ((_e36 < j_end2_)) {
        } else {
            break;
        }
        {
            uint _e41 = j_1;
            uint k_2 = ((own * params.batch.z) + _e41);
            vec4 _e49 = b_rays[((k_2 * 2u) + 1u)];
            float w_1 = max(0.0, dot(_e24, _e49.xyz));
            vec4 l = b_light[k_2];
            vec3 _e57 = sum;
            sum = (_e57 + (l.xyz * w_1));
            float _e61 = known;
            known = (_e61 + (clamp(l.w, 0.0, 1.0) * w_1));
            float _e68 = total;
            total = (_e68 + w_1);
        }
    }
    float _e76 = known;
    if ((_e76 > 1e-6)) {
        vec3 _e79 = sum;
        float _e80 = known;
        out_ = vec4(clamp((_e79 * (3.1415927 / _e80)), vec3(0.0), vec3(65504.0)), 0.0);
    }
    float _e91 = total;
    if ((_e91 > 1e-6)) {
        float _e95 = known;
        float _e96 = total;
        out_.w = (_e95 / _e96);
    }
    uint _e100 = params.tile.z;
    vec4 _e110 = out_;
    imageStore(t_atlas, ivec2(ivec2(((uvec2((p_2 - _e100 * (p_2 / _e100)), (p_2 / params.tile.z)) * side) + t_2))), _e110);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) readonly buffer Block1 { vec4 b_hits[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_5 = gl_GlobalInvocationID;
    float one = 0.0;
    float two = 0.0;
    float known_1 = 0.0;
    float total_1 = 0.0;
    uint j_2 = 0u;
    vec4 out_1 = vec4(0.0);
    Batch params = b_params;
    uint i = id_5.x;
    uint side = params.tile.y;
    uint area = (side * side);
    if ((i >= (params.batch.y * area))) {
        return;
    }
    uint own = (i / area);
    uint p_2 = (params.batch.x + own);
    if ((p_2 >= params.tile.w)) {
        return;
    }
    uvec2 t_2 = uvec2((i - side * (i / side)), ((i - area * (i / area)) / side));
    vec3 _e24 = way_of(t_2, params.tile.x);
    uint j_end3_ = params.batch.z;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            uint _e94 = j_2;
            j_2 = (_e94 + 1u);
        }
        loop_init_1 = false;
        uint _e37 = j_2;
        if ((_e37 < j_end3_)) {
        } else {
            break;
        }
        {
            uint _e42 = j_2;
            uint k_2 = ((own * params.batch.z) + _e42);
            vec4 _e50 = b_rays[((k_2 * 2u) + 1u)];
            float w_1 = pow(max(0.0, dot(_e24, _e50.xyz)), params.settings.y);
            float _e58 = total_1;
            total_1 = (_e58 + w_1);
            vec4 h = b_hits[(k_2 * 2u)];
            if (((h.y != 1.0) && (h.y != 2.0))) {
                continue;
            }
            float d_1 = ((h.y == 2.0) ? 1.0 : clamp((h.x / params.settings.x), 0.0, 1.0));
            float _e84 = one;
            one = (_e84 + (w_1 * d_1));
            float _e87 = two;
            two = (_e87 + ((w_1 * d_1) * d_1));
            float _e91 = known_1;
            known_1 = (_e91 + w_1);
        }
    }
    float _e99 = known_1;
    float _e102 = total_1;
    if (((_e99 > 1e-6) && (_e102 > 1e-6))) {
        float _e106 = one;
        float _e107 = known_1;
        float _e109 = two;
        float _e110 = known_1;
        float _e112 = known_1;
        float _e113 = total_1;
        out_1 = vec4((_e106 / _e107), (_e109 / _e110), 0.0, (_e112 / _e113));
    }
    uint _e119 = params.tile.z;
    vec4 _e129 = out_1;
    imageStore(t_atlas, ivec2(ivec2(((uvec2((p_2 - _e119 * (p_2 / _e119)), (p_2 / params.tile.z)) * side) + t_2))), _e129);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Blend {
    uvec4 extent;
    uvec4 tile;
    vec4 settings;
};
layout(binding = 0,rgba16f) writeonly uniform highp image2D t_out;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_before;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 5) uniform highp sampler2D t_fresh;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Blend b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_6 = gl_GlobalInvocationID;
    vec4 old = vec4(0.0);
    vec4 result = vec4(0.0);
    Blend params = b_params;
    uint i = id_6.x;
    if ((i >= (params.extent.x * params.extent.y))) {
        return;
    }
    uint _e11 = params.extent.x;
    uvec2 p_2 = uvec2((i - _e11 * (i / _e11)), (i / params.extent.x));
    uint probe_1 = ((p_2.x / params.tile.x) + ((p_2.y / params.tile.x) * params.tile.y));
    if ((params.extent.z == 0u)) {
        vec4 _e40 = texelFetch(t_before, ivec2(ivec2(p_2)), 0);
        old = _e40;
    }
    vec4 _e41 = old;
    result = _e41;
    if (((probe_1 >= params.tile.z) && ((probe_1 - params.tile.z) < params.tile.w))) {
        vec4 new = texelFetch(t_fresh, ivec2(ivec2(p_2)), 0);
        float _e63 = old.w;
        if (((params.extent.z != 0u) || (_e63 <= 0.0))) {
            result = new;
        } else {
            if ((new.w <= 0.0)) {
                vec4 _e70 = old;
                float _e73 = old.w;
                result = vec4(_e70.xyz, (_e73 * params.settings.w));
            } else {
                vec4 _e79 = old;
                vec4 _e83 = old;
                float change = (length((new.xyz - _e79.xyz)) / max(length(_e83.xyz), 0.001));
                float h = ((change > params.settings.y) ? min(params.settings.x, params.settings.z) : params.settings.x);
                float _e101 = old.w;
                float a_1 = (h * clamp(_e101, 0.0, 1.0));
                float b = ((1.0 - h) * clamp(new.w, 0.0, 1.0));
                vec4 _e113 = old;
                result = vec4((((_e113.xyz * a_1) + (new.xyz * b)) / vec3(max((a_1 + b), 1e-8))), clamp((a_1 + b), 0.0, 1.0));
                if ((params.extent.w != 0u)) {
                    float _e134 = result.x;
                    float one_1 = clamp(_e134, 0.0, 1.0);
                    float _e139 = result.y;
                    float _e144 = result.z;
                    float _e146 = result.w;
                    result = vec4(one_1, clamp(_e139, (one_1 * one_1), 1.0), _e144, _e146);
                }
            }
        }
    }
    vec4 _e151 = result;
    imageStore(t_out, ivec2(ivec2(p_2)), _e151);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Scroll {
    uvec4 extent;
    uvec4 tile;
};
layout(binding = 0,rgba16f) writeonly uniform highp image2D t_out;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_source;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) readonly buffer Block0 { uint b_from[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Scroll b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_7 = gl_GlobalInvocationID;
    vec4 value = vec4(0.0);
    Scroll params = b_params;
    uint i = id_7.x;
    if ((i >= (params.extent.x * params.extent.y))) {
        return;
    }
    uint _e11 = params.extent.x;
    uvec2 p_2 = uvec2((i - _e11 * (i / _e11)), (i / params.extent.x));
    uint side = params.tile.x;
    uint probe_1 = ((p_2.x / side) + ((p_2.y / side) * params.tile.y));
    if ((probe_1 < params.tile.z)) {
        uint old_1 = b_from[probe_1];
        if ((old_1 < params.tile.z)) {
            uint _e41 = params.tile.y;
            uint _e44 = p_2.x;
            uint _e51 = p_2.y;
            vec4 _e58 = texelFetch(t_source, ivec2(ivec2(uvec2((((old_1 - _e41 * (old_1 / _e41)) * side) + (_e44 - side * (_e44 / side))), (((old_1 / params.tile.y) * side) + (_e51 - side * (_e51 / side)))))), 0);
            value = _e58;
        }
    }
    vec4 _e62 = value;
    imageStore(t_out, ivec2(ivec2(p_2)), _e62);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Probe {
    vec4 aside;
    uvec4 state;
};
struct Query {
    vec4 place;
    vec4 normal;
    vec4 out_way;
    uvec4 who;
};
struct Ask {
    uvec4 sides;
    uvec4 light;
    uvec4 distances;
    uvec4 who;
    vec4 origin;
    vec4 settings;
};
layout(binding = 4) uniform highp sampler2D t_light;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 5) uniform highp sampler2D t_distances;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) readonly buffer Block0 { Probe b_probes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) readonly buffer Block1 { Query b_queries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 14) buffer Block2 { vec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Ask b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool same_who(uvec4 q_1, uvec4 who) {
    return (((q_1.y == who.x) && (q_1.z == who.y)) && (q_1.w == who.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 texel_of(highp sampler2D atlas, uvec4 tile, uint probe, vec2 uv) {
    vec4 sum_2 = vec4(0.0);
    int k_1 = 0;
    if ((probe >= tile.w)) {
        return vec4(0.0);
    }
    vec2 f = ((clamp(uv, vec2(0.0), vec2(1.0)) * float(tile.x)) + vec2(0.5));
    uint _e19 = tile.z;
    ivec2 base = (ivec2(ivec2((uvec2((probe - _e19 * (probe / _e19)), (probe / tile.z)) * tile.y))) + ivec2(ivec2(floor(f))));
    vec2 t_1 = (f - floor(f));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e78 = k_1;
            k_1 = (_e78 + 1);
        }
        loop_init = false;
        int _e40 = k_1;
        if ((_e40 < 4)) {
        } else {
            break;
        }
        {
            int _e42 = k_1;
            int _e45 = k_1;
            ivec2 o = ivec2((_e42 & 1), (_e45 >> 1u));
            vec4 v_3 = texelFetch(atlas, (base + o), 0);
            vec4 _e52 = sum_2;
            sum_2 = (_e52 + (vec4((v_3.xyz * v_3.w), v_3.w) * (((o.x != 0) ? t_1.x : (1.0 - t_1.x)) * ((o.y != 0) ? t_1.y : (1.0 - t_1.y)))));
        }
    }
    float _e81 = sum_2.w;
    if ((_e81 <= 1e-6)) {
        return vec4(0.0);
    }
    vec4 _e86 = sum_2;
    float _e89 = sum_2.w;
    float _e93 = sum_2.w;
    return vec4((_e86.xyz / vec3(_e89)), _e93);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 folded(vec3 way_1) {
    vec2 p_1 = vec2(0.0);
    float s_1 = ((abs(way_1.x) + abs(way_1.y)) + abs(way_1.z));
    if (!((s_1 > 0.0))) {
        return vec2(0.5);
    }
    vec3 n = (way_1 / vec3(s_1));
    p_1 = n.xy;
    if ((n.z < 0.0)) {
        vec2 _e27 = sign_of(n.xy);
        p_1 = ((vec2(1.0) - abs(n.yx)) * _e27);
    }
    vec2 _e29 = p_1;
    return ((_e29 * 0.5) + vec2(0.5));
}

)"),
NEMI_COMPUTE_GLSL(R"(float seen(vec4 m_1, float distance_, float least, float power) {
    if (((m_1.w <= 0.0) || (distance_ > 1.0))) {
        return 0.0;
    }
    float d = max(0.0, (distance_ - m_1.x));
    float spread = max(least, (m_1.y - (m_1.x * m_1.x)));
    return (clamp(m_1.w, 0.0, 1.0) * pow(clamp((spread / max((spread + (d * d)), 1e-8)), 0.0, 1.0), power));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_8 = gl_GlobalInvocationID;
    vec4 result_1 = vec4(0.0);
    bool local_5 = false;
    bool local_6 = false;
    vec3 sum_1 = vec3(0.0);
    float weights = 0.0;
    float total_2 = 0.0;
    uint k = 0u;
    float w = 0.0;
    vec3 way = vec3(0.0);
    Ask params = b_params;
    uint i = id_8.x;
    if ((i >= params.sides.w)) {
        return;
    }
    Query q_2 = b_queries[i];
    uvec3 side = params.sides.xyz;
    float gap = params.origin.w;
    vec3 cell = ((q_2.place.xyz - params.origin.xyz) / vec3(gap));
    vec3 last = vec3(vec3((side - uvec3(1u))));
    if (((q_2.place.w > 0.0) && (q_2.normal.w > 0.0))) {
        bool _e42 = same_who(q_2.who, params.who);
        local_5 = _e42;
    } else {
        local_5 = false;
    }
    bool _e44 = local_5;
    if ((_e44 && (dot(q_2.normal.xyz, q_2.normal.xyz) > 1e-8))) {
        local_6 = !(((((((cell.x < 0.0) || (cell.y < 0.0)) || (cell.z < 0.0)) || (cell.x > last.x)) || (cell.y > last.y)) || (cell.z > last.z)));
    } else {
        local_6 = false;
    }
    bool _e80 = local_6;
    if (_e80) {
        vec3 n_1 = normalize(q_2.normal.xyz);
        uvec3 base_1 = min(uvec3(uvec3(floor(cell))), (side - uvec3(2u)));
        vec3 f_1 = clamp((cell - vec3(vec3(base_1))), vec3(0.0), vec3(1.0));
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                uint _e248 = k;
                k = (_e248 + 1u);
            }
            loop_init_1 = false;
            uint _e109 = k;
            if ((_e109 < 8u)) {
            } else {
                break;
            }
            {
                uint _e111 = k;
                uint _e114 = k;
                uint _e119 = k;
                uvec3 c = (base_1 + uvec3((_e111 & 1u), ((_e114 >> 1u) & 1u), ((_e119 >> 2u) & 1u)));
                uint p_2 = (c.x + (side.x * (c.y + (side.y * c.z))));
                uint _e139 = k;
                uint _e149 = k;
                uint _e160 = k;
                w = (((((_e139 & 1u) != 0u) ? f_1.x : (1.0 - f_1.x)) * (((_e149 & 2u) != 0u) ? f_1.y : (1.0 - f_1.y))) * (((_e160 & 4u) != 0u) ? f_1.z : (1.0 - f_1.z)));
                float _e168 = total_2;
                float _e169 = w;
                total_2 = (_e168 + _e169);
                uint _e175 = b_probes[p_2].state.x;
                if ((_e175 == 2u)) {
                    continue;
                }
                vec4 _e193 = b_probes[p_2].aside;
                vec3 d_1 = ((q_2.place.xyz + (n_1 * params.settings.y)) - ((params.origin.xyz + (vec3(vec3(c)) * gap)) + _e193.xyz));
                float long_ = length(d_1);
                way = n_1;
                if ((long_ > 1e-6)) {
                    way = (d_1 / vec3(long_));
                }
                vec3 _e205 = way;
                vec2 _e206 = folded(_e205);
                vec4 _e207 = texel_of(t_distances, params.distances, p_2, _e206);
                vec2 _e210 = folded(n_1);
                vec4 _e211 = texel_of(t_light, params.light, p_2, _e210);
                vec3 _e212 = way;
                float facing = clamp(((dot(n_1, -(_e212)) * 0.5) + 0.5), 0.0, 1.0);
                float _e222 = w;
                float _e232 = seen(_e207, (long_ / params.settings.x), params.settings.z, params.settings.w);
                w = ((((_e222 * facing) * facing) * _e232) * clamp(_e211.w, 0.0, 1.0));
                vec3 _e239 = sum_1;
                float _e241 = w;
                sum_1 = (_e239 + (_e211.xyz * _e241));
                float _e244 = weights;
                float _e245 = w;
                weights = (_e244 + _e245);
            }
        }
        float _e250 = weights;
        if ((_e250 > 1e-6)) {
            vec3 _e253 = sum_1;
            float _e254 = weights;
            float _e257 = weights;
            float _e258 = total_2;
            result_1 = vec4((_e253 / vec3(_e254)), clamp((_e257 / max(_e258, 1e-6)), 0.0, 1.0));
        }
    }
    vec4 _e268 = result_1;
    b_out[i] = _e268;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Query {
    vec4 place;
    vec4 normal;
    vec4 out_way;
    uvec4 who;
};
struct Compose {
    vec4 origin;
    vec4 settings;
    uvec4 sides;
    uvec4 who;
};
layout(std430, binding = 0) readonly buffer Block0 { Query b_queries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { vec4 b_fine[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { vec4 b_coarse[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Compose b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_9 = gl_GlobalInvocationID;
    vec4 result_2 = vec4(0.0);
    bool local_7 = false;
    Compose params = b_params;
    uint i = id_9.x;
    if ((i >= params.sides.w)) {
        return;
    }
    float _e14 = b_queries[i].place.w;
    if ((_e14 > 0.0)) {
        uvec4 _e22 = b_queries[i].who;
        bool _e24 = same_who(_e22, params.who);
        local_7 = _e24;
    } else {
        local_7 = false;
    }
    bool _e26 = local_7;
    if (_e26) {
        vec4 _e30 = b_queries[i].place;
        vec3 c = ((_e30.xyz - params.origin.xyz) / vec3(params.origin.w));
        vec3 e_1 = min(c, (vec3(vec3((params.sides.xyz - uvec3(1u)))) - c));
        float inside = (min(e_1.x, min(e_1.y, e_1.z)) / params.settings.x);
        float t_2 = ((inside > 0.0) ? min(inside, 1.0) : 0.0);
        vec4 f_1 = b_fine[i];
        vec4 g = b_coarse[i];
        float a_1 = (((t_2 * t_2) * (3.0 - (2.0 * t_2))) * clamp(f_1.w, 0.0, 1.0));
        float b = ((1.0 - a_1) * clamp(g.w, 0.0, 1.0));
        if (((a_1 + b) > 1e-6)) {
            result_2 = vec4((((f_1.xyz * a_1) + (g.xyz * b)) / vec3((a_1 + b))), clamp((a_1 + b), 0.0, 1.0));
        }
    }
    vec4 _e104 = result_2;
    b_out[i] = _e104;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Query {
    vec4 place;
    vec4 normal;
    vec4 out_way;
    uvec4 who;
};
struct Pixels {
    vec4 back[4];
    vec4 grid[3];
    vec4 eye;
    vec4 depth;
    uvec4 extent;
    uvec4 who;
};
layout(binding = 4) uniform highp sampler2D t_depth;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 5) uniform highp sampler2D t_surface;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) buffer Block0 { Query b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Pixels b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_10 = gl_GlobalInvocationID;
    bool local_8 = false;
    bool local_9 = false;
    uint i = id_10.x;
    uint _e5 = b_params.extent.x;
    uint _e9 = b_params.extent.y;
    if ((i >= (_e5 * _e9))) {
        return;
    }
    uint _e15 = b_params.extent.x;
    uint _e20 = b_params.extent.x;
    ivec2 p_2 = ivec2(ivec2(uvec2((i - _e15 * (i / _e15)), (i / _e20))));
    b_out[i].place = vec4(0.0);
    b_out[i].normal = vec4(0.0);
    b_out[i].out_way = vec4(0.0);
    uint _e46 = b_params.extent.z;
    uint _e50 = b_params.who.x;
    uint _e54 = b_params.who.y;
    b_out[i].who = uvec4(i, _e46, _e50, _e54);
    vec4 _e58 = texelFetch(t_depth, p_2, 0);
    float z_1 = _e58.x;
    vec4 s_2 = texelFetch(t_surface, p_2, 0);
    bool _e63 = finite(s_2);
    float _e84 = b_params.depth.z;
    if ((((!(_e63) || !(((s_2.z >= 0.02) && (s_2.z <= 1.0)))) || !(((z_1 >= 0.0) && (z_1 <= 1.0)))) || (abs((z_1 - _e84)) < 1e-7))) {
        return;
    }
    uvec4 _e97 = b_params.extent;
    vec2 uv_1 = ((vec2(vec2(p_2)) + vec2(0.5)) / vec2(vec2(_e97.xy)));
    float _e115 = b_params.depth.w;
    float _e120 = b_params.depth.x;
    float _e125 = b_params.depth.y;
    vec4 c = vec4(((uv_1.x * 2.0) - 1.0), (((uv_1.y * 2.0) - 1.0) * _e115), ((z_1 * _e120) + _e125), 1.0);
    vec4 _e132 = b_params.back[0];
    vec4 _e137 = b_params.back[1];
    vec4 _e142 = b_params.back[2];
    vec4 _e147 = b_params.back[3];
    vec4 h = vec4(dot(_e132, c), dot(_e137, c), dot(_e142, c), dot(_e147, c));
    bool _e150 = finite(h);
    if ((!(_e150) || (abs(h.w) < 1e-8))) {
        return;
    }
    vec4 world = vec4((h.xyz / vec3(h.w)), 1.0);
    vec3 _e164 = unfolded(s_2.xy);
    vec4 n_1 = vec4(_e164, 0.0);
    vec4 _e169 = b_params.eye;
    vec4 o_1 = vec4((_e169.xyz - world.xyz), 0.0);
    vec4 _e178 = b_params.grid[0];
    vec4 _e183 = b_params.grid[1];
    vec4 _e188 = b_params.grid[2];
    vec3 place_1 = vec3(dot(_e178, world), dot(_e183, world), dot(_e188, world));
    vec4 _e194 = b_params.grid[0];
    vec4 _e199 = b_params.grid[1];
    vec4 _e204 = b_params.grid[2];
    vec3 normal_1 = vec3(dot(_e194, n_1), dot(_e199, n_1), dot(_e204, n_1));
    vec4 _e210 = b_params.grid[0];
    vec4 _e215 = b_params.grid[1];
    vec4 _e220 = b_params.grid[2];
    vec3 eye = vec3(dot(_e210, o_1), dot(_e215, o_1), dot(_e220, o_1));
    bool _e225 = finite(vec4(place_1, 0.0));
    if (!(!(_e225))) {
        bool _e232 = finite(vec4(normal_1, 0.0));
        local_8 = !(_e232);
    } else {
        local_8 = true;
    }
    bool _e235 = local_8;
    if (!(_e235)) {
        bool _e241 = finite(vec4(eye, 0.0));
        local_9 = !(_e241);
    } else {
        local_9 = true;
    }
    bool _e244 = local_9;
    if (((_e244 || (dot(normal_1, normal_1) < 1e-8)) || (dot(eye, eye) < 1e-8))) {
        return;
    }
    b_out[i].place = vec4(place_1, 1.0);
    b_out[i].normal = vec4(normalize(normal_1), 1.0);
    b_out[i].out_way = vec4(normalize(eye), s_2.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Query {
    vec4 place;
    vec4 normal;
    vec4 out_way;
    uvec4 who;
};
struct Screen {
    uvec4 screen;
};
layout(binding = 4) uniform highp sampler2D t_material_map;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 5) uniform highp sampler2D t_energy_map;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 6) uniform highp sampler2D t_around_map;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) readonly buffer Block0 { Query b_queries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) buffer Block1 { vec4 b_material[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 14) buffer Block2 { vec4 b_energy[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 15) buffer Block3 { vec4 b_around[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Screen b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_11 = gl_GlobalInvocationID;
    vec4 m = vec4(0.0);
    vec4 e = vec4(0.0);
    vec4 a = vec4(0.0);
    bool local_10 = false;
    bool local_11 = false;
    bool local_12 = false;
    bool local_13 = false;
    Screen params = b_params;
    uint i = id_11.x;
    if ((i >= (params.screen.x * params.screen.y))) {
        return;
    }
    float _e23 = b_queries[i].place.w;
    if ((_e23 > 0.0)) {
        float _e32 = b_queries[i].normal.w;
        local_10 = (_e32 > 0.0);
    } else {
        local_10 = false;
    }
    bool _e36 = local_10;
    if (_e36) {
        uint _e43 = b_queries[i].who.x;
        local_11 = (_e43 == i);
    } else {
        local_11 = false;
    }
    bool _e46 = local_11;
    if (_e46) {
        uint _e48 = params.screen.x;
        ivec2 p_2 = ivec2(ivec2(uvec2((i - _e48 * (i / _e48)), (i / params.screen.x))));
        vec4 tm = texelFetch(t_material_map, p_2, 0);
        vec4 te = texelFetch(t_energy_map, p_2, 0);
        vec4 ta = texelFetch(t_around_map, p_2, 0);
        bool _e65 = finite(tm);
        if (_e65) {
            bool _e68 = finite(te);
            local_12 = _e68;
        } else {
            local_12 = false;
        }
        bool _e70 = local_12;
        if (_e70) {
            bool _e73 = finite(ta);
            local_13 = _e73;
        } else {
            local_13 = false;
        }
        bool _e75 = local_13;
        if ((_e75 && (te.w > 0.0))) {
            m = clamp(tm, vec4(0.0), vec4(1.0));
            e = vec4(clamp(te.xyz, vec3(0.0), vec3(1.0)), 1.0);
            a = vec4(max(ta.xyz, vec3(0.0)), 1.0);
        }
    }
    vec4 _e101 = m;
    b_material[i] = _e101;
    vec4 _e104 = e;
    b_energy[i] = _e104;
    vec4 _e107 = a;
    b_around[i] = _e107;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Screen {
    uvec4 screen;
};
layout(binding = 0,rgba16f) writeonly uniform highp image2D t_out;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) readonly buffer Block0 { vec4 b_light[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) readonly buffer Block1 { vec4 b_material[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 14) readonly buffer Block2 { vec4 b_energy[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 15) readonly buffer Block3 { vec4 b_around[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_12 = gl_GlobalInvocationID;
    vec4 result_3 = vec4(0.0);
    Screen params = b_params;
    uint i = id_12.x;
    if ((i >= (params.screen.x * params.screen.y))) {
        return;
    }
    vec4 l = b_light[i];
    vec4 m_2 = b_material[i];
    vec4 e_1 = b_energy[i];
    if (((e_1.w > 0.0) && (l.w > 0.0))) {
        float sure = clamp(l.w, 0.0, 1.0);
        vec3 c = ((((max(l.xyz, vec3(0.0)) * clamp(m_2.xyz, vec3(0.0), vec3(1.0))) * (1.0 - clamp(m_2.w, 0.0, 1.0))) * clamp(e_1.xyz, vec3(0.0), vec3(1.0))) * 0.31830987);
        vec4 _e62 = b_around[i];
        result_3 = vec4(clamp(((c - _e62.xyz) * sure), vec3(-65504.0), vec3(65504.0)), sure);
    }
    uint _e74 = params.screen.x;
    vec4 _e82 = result_3;
    imageStore(t_out, ivec2(ivec2(uvec2((i - _e74 * (i / _e74)), (i / params.screen.x)))), _e82);
    return;
}

)")};

inline Kernel sendRays() {
    return {joined(kMetal, {0, 1, 2, 3, 4}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5}), 2};
}

inline Kernel evidence() {
    return {joined(kMetal, {0, 5, 6}),
            joined(kGlsl, {0, 6, 7, 8, 9}), 2};
}

inline Kernel hitQueries() {
    return {joined(kMetal, {0, 7, 8, 9, 10}),
            joined(kGlsl, {0, 10, 11, 12, 13, 14, 15}), 3};
}

inline Kernel lightBack() {
    return {joined(kMetal, {0, 11, 12, 13}),
            joined(kGlsl, {0, 16, 11, 17, 18, 19, 20}), 4};
}

inline Kernel intoLight() {
    return {joined(kMetal, {0, 14, 15, 16, 17, 18}),
            joined(kGlsl, {21, 22, 23, 24, 25, 26, 27, 28, 29}), 2, 64, 1, 1, 0};
}

inline Kernel intoDistances() {
    return {joined(kMetal, {0, 14, 15, 16, 17, 19}),
            joined(kGlsl, {21, 22, 23, 30, 25, 26, 27, 28, 31}), 2, 64, 1, 1, 0};
}

inline Kernel blend() {
    return {joined(kMetal, {0, 20, 21}),
            joined(kGlsl, {21, 32, 33, 34, 35, 36}), 0, 64, 1, 1, 2};
}

inline Kernel scroll() {
    return {joined(kMetal, {0, 22, 23}),
            joined(kGlsl, {21, 37, 38, 39, 40, 41}), 1, 64, 1, 1, 1};
}

inline Kernel ask() {
    return {joined(kMetal, {0, 1, 7, 24, 25, 26, 15, 27, 28, 29}),
            joined(kGlsl, {21, 42, 43, 44, 45, 46, 47, 26, 48, 49, 50, 51, 52}), 3, 64, 1, 0, 2};
}

inline Kernel twoGrids() {
    return {joined(kMetal, {0, 7, 30, 25, 31}),
            joined(kGlsl, {0, 53, 54, 55, 18, 56, 48, 57}), 4};
}

inline Kernel pixelQueries() {
    return {joined(kMetal, {0, 7, 32, 9, 15, 16, 33}),
            joined(kGlsl, {21, 58, 59, 60, 61, 14, 26, 27, 62}), 1, 64, 1, 0, 2};
}

inline Kernel receivers() {
    return {joined(kMetal, {0, 7, 34, 9, 35}),
            joined(kGlsl, {21, 63, 64, 65, 66, 67, 68, 69, 70, 14, 71}), 4, 64, 1, 0, 3};
}

inline Kernel changes() {
    return {joined(kMetal, {0, 34, 36}),
            joined(kGlsl, {21, 72, 73, 74, 75, 76, 70, 77}), 4, 64, 1, 1, 0};
}

} // namespace nemi::compute::probe_light
