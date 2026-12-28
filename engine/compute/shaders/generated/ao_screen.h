// Made by tools/fledge/shaders.py from ao_screen.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::ao_screen {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Surface {
    bool right;
    float3 place;
    float3 normal;
};

)"),
NEMI_MSL_SOURCE(R"(struct Point {
    float4 place;
    float4 normal;
    float4 settings;
};

)"),
NEMI_MSL_SOURCE(R"(struct Ask {
    float4x4 inverse;
    uint4 size_;
    float4 settings;
    uint4 flags;
    float4 bounds;
    float4 heights;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint2 full_pixel(uint2 p, uint2 small, uint2 full) {
    return min(uint2(uint2((float2(float2(p)) + float2(0.5f)) / float2(float2(small)) * float2(float2(full)))), full - uint2(1u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool within(float3 v, float limit) {
    return ((abs(v.x) <= limit) && (abs(v.y) <= limit)) && (abs(v.z) <= limit);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 unfolded(float2 s) {
    float z = 1.0f - abs(s.x) - abs(s.y);
    if (z >= 0.0f) {
        return normalize(float3(s, z));
    }
    return normalize(float3((1.0f - abs(s.y)) * select(-1.0f, 1.0f, s.x >= 0.0f), (1.0f - abs(s.x)) * select(-1.0f, 1.0f, s.y >= 0.0f), z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Surface surface_at(uint2 p, uint2 size_, float depth, float4 surface, float4x4 inverse, uint4 flags, float empty) {
    Surface none = Surface{false, float3(0.0f), float3(0.0f)};
    if (!(((((((depth >= 0.0f) && (depth <= 1.0f)) && (abs(depth - empty) > 1e-7f)) && (surface.z >= 0.02f)) && (surface.z <= 1.0f)) && (abs(surface.x) <= 1.0f)) && (abs(surface.y) <= 1.0f))) {
        return none;
    }
    float2 xy = (float2(float2(p)) + float2(0.5f)) / float2(float2(size_)) * 2.0f - float2(1.0f);
    if (flags.x == 1u) {
        xy.y = -xy.y;
    }
    float4 q = inverse * float4(xy, select(depth * 2.0f - 1.0f, depth, flags.y == 1u), 1.0f);
    if (!(abs(q.w) > 1e-8f)) {
        return none;
    }
    float3 place = q.xyz / q.w;
    if (!within(place, 1000000.0f)) {
        return none;
    }
    return Surface{true, place, unfolded(surface.xy)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool in_region(float3 p, float4 bounds, float4 heights, bool on, bool high) {
    if (!on) {
        return true;
    }
    if (!((((p.x > bounds.x) && (p.z > bounds.y)) && (p.x < bounds.z)) && (p.z < bounds.w))) {
        return false;
    }
    return (!high) || ((p.y > heights.x) && (p.y < heights.y));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float> depth [[texture(0)]], texture2d<float> surface [[texture(1)]], device Point* results [[buffer(0)]], constant Ask& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= (params.size_.x * params.size_.y)) {
        return;
    }
    uint2 p = full_pixel(uint2(i % params.size_.x, i / params.size_.x), params.size_.xy, params.size_.zw);
    Surface s = surface_at(p, params.size_.zw, depth.read(uint2(int2(int2(p)))).x, surface.read(uint2(int2(int2(p)))), params.inverse, params.flags, params.settings.w);
    if ((!s.right) || (!in_region(s.place, params.bounds, params.heights, params.flags.z != 0u, params.flags.w != 0u))) {
        results[i] = Point{float4(0.0f), float4(0.0f), float4(0.0f)};
        return;
    }
    results[i] = Point{float4(s.place, params.settings.x), float4(s.normal, params.settings.y), float4(params.settings.z, 0.0f, 0.0f, 0.0f)};
}

)"),
NEMI_MSL_SOURCE(R"(struct S1_Ray {
    float4 from;
    float4 way;
};

)"),
NEMI_MSL_SOURCE(R"(struct Counts {
    uint4 count;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool finite(float x) {
    return (as_type<uint>(x) & 2147483647u) <= 2139095039u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint spread_bits(uint point, uint frame) {
    uint h = point ^ (frame * uint(2654435769u));
    h = (h ^ (h >> 16)) * 2146121005u;
    h = (h ^ (h >> 15)) * uint(2221713035u);
    return h ^ (h >> 16);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Point* points [[buffer(0)]], device S1_Ray* rays [[buffer(1)]], device uint4* ranges [[buffer(2)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.count.x) {
        return;
    }
    uint each = params.count.y;
    uint at = i / each;
    uint j = i % each;
    Point s = points[at];
    float long_ = length(s.normal.xyz);
    S1_Ray ray = S1_Ray{float4(0.0f), float4(0.0f)};
    if (((((((((long_ > 0.0f) && finite(long_)) && (s.place.w > 0.0f)) && (s.place.w <= 1000000.0f)) && (s.normal.w >= 0.0f)) && (s.normal.w < s.place.w)) && (s.settings.x > 0.0f)) && (s.settings.x < s.place.w)) && within(s.place.xyz, 1000000.0f)) {
        float3 n = s.normal.xyz / long_;
        float3 t = normalize(cross(select(float3(1.0f, 0.0f, 0.0f), float3(0.0f, 0.0f, 1.0f), abs(n.z) < 0.999f), n));
        float3 b = cross(n, t);
        float u = (float(j) + 0.5f) / float(each);
        float turn = 6.2831855f * (float(spread_bits(at, params.count.z) >> 8) / 16777216.0f + float(j) * 0.618034f);
        float r = sqrt(u);
        ray = S1_Ray{float4(s.place.xyz + n * s.normal.w, s.place.w), float4(t * (r * cos(turn)) + b * (r * sin(turn)) + n * sqrt(1.0f - u), s.settings.x)};
    }
    rays[i] = ray;
    if (j == 0u) {
        ranges[at] = uint4(i, each, 0u, 0u);
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct S1_Evidence {
    float4 distance_;
    uint4 validity;
};

)"),
NEMI_MSL_SOURCE(R"(struct Shade {
    float4 seen;
    float4 bent;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Evidence* answers [[buffer(0)]], const device S1_Ray* rays [[buffer(1)]], const device uint4* ranges [[buffer(2)]], device Shade* results [[buffer(3)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.count.x) {
        return;
    }
    uint4 r = ranges[i];
    float4 seen = float4(1.0f, 0.0f, 0.0f, 1.0f);
    float4 bent = float4(0.0f);
    if ((((r.y > 0u) && (r.y <= params.count.z)) && (r.x <= params.count.y)) && (r.y <= (params.count.y - r.x))) {
        float3 sum = float3(0.0f);
        uint known = uint(0);
        float3 way = float3(0.0f);
        for (uint k = r.x, k_end1 = (r.x + r.y); k < k_end1; k++) {
            S1_Evidence e = answers[k];
            S1_Ray ray = rays[k];
            float long_ = length(ray.way.xyz);
            float far = ray.from.w;
            if (((e.validity.x != 1u) || (e.validity.w != 0u)) || (!((((long_ > 0.0f) && finite(long_)) && (far > 0.0f)) && (far <= 1000000.0f)))) {
                continue;
            }
            float3 share = float3(1.0f);
            if (params.count.w == 1u) {
                float4 d = e.distance_;
                if (((e.validity.y != 2u) || (e.validity.z != 1u)) || (!((((((d.y >= 0.0f) && (d.y <= d.x)) && (d.x <= d.z)) && (d.z <= 1.0f)) && (d.w >= 0.0f)) && (d.w <= 1.0f)))) {
                    continue;
                }
                share = d.xyz;
            } else {
                if ((params.count.w != 0u) || (e.validity.y > 1u)) {
                    continue;
                }
                if (e.validity.y == 1u) {
                    if ((e.validity.z != 1u) || (!((e.distance_.x >= 0.0f) && (e.distance_.x <= far)))) {
                        continue;
                    }
                    float t = e.distance_.x / far;
                    share = float3(t * t * (3.0f - 2.0f * t));
                }
            }
            known = known + 1u;
            sum = sum + share;
            way = way + ray.way.xyz * (share.x / long_);
        }
        float part = 1.0f / float(r.y);
        seen = float4(1.0f, float(known) * part, sum.y * part, (sum.z + float(r.y - known)) * part);
        if (known > 0u) {
            seen.x = sum.x / float(known);
        }
        float long_ = length(way);
        if (long_ > 1e-6f) {
            bent = float4(way / long_, float(known) * part);
        }
    }
    results[i] = Shade{seen, bent};
}

)"),
NEMI_MSL_SOURCE(R"(struct Resolved {
    float4 light;
    uint4 validity;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Resolved* answers [[buffer(0)]], const device uint4* ranges [[buffer(1)]], device float4* results [[buffer(2)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.count.x) {
        return;
    }
    uint4 r = ranges[i];
    float4 seen = float4(1.0f, 0.0f, 0.0f, 1.0f);
    if ((((r.y > 0u) && (r.y <= params.count.z)) && (r.x <= params.count.y)) && (r.y <= (params.count.y - r.x))) {
        uint free = uint(0);
        uint known = uint(0);
        for (uint k = r.x, k_end1 = (r.x + r.y); k < k_end1; k++) {
            uint4 v = answers[k].validity;
            if (((v.x != 1u) || (v.w != 0u)) || (v.y > 1u)) {
                continue;
            }
            known = known + 1u;
            if (v.y == 0u) {
                free = free + 1u;
            }
        }
        float part = 1.0f / float(r.y);
        seen = float4(1.0f, float(known) * part, float(free) * part, float((free + r.y) - known) * part);
        if (known > 0u) {
            seen.x = float(free) / float(known);
        }
    }
    results[i] = seen;
}

)"),
NEMI_MSL_SOURCE(R"(struct Thing {
    float4x4 before;
    uint4 who;
    uint4 flags;
};

)"),
NEMI_MSL_SOURCE(R"(struct Moved {
    float4 place;
    float4 normal;
    uint4 who;
};

)"),
NEMI_MSL_SOURCE(R"(struct Motion {
    uint4 size_;
    uint4 counts;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool unit_like(float l) {
    return (l > 0.99f) && (l < 1.01f);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float> tags [[texture(0)]], const device Point* points [[buffer(0)]], const device Thing* things [[buffer(1)]], device Moved* results [[buffer(2)]], constant Motion& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= (params.size_.x * params.size_.y)) {
        return;
    }
    uint2 p = full_pixel(uint2(i % params.size_.x, i / params.size_.x), params.size_.xy, params.size_.zw);
    float4 tag = tags.read(uint2(int2(int2(p))));
    Point own = points[i];
    Moved out = Moved{float4(0.0f), float4(0.0f), uint4(0u)};
    uint row = uint(0);
    uint folded = uint(0);
    if (params.counts.y == 1u) {
        float code = abs(tag.w);
        if (((code >= 1.0f) && (code <= 16777215.0f)) && (code == floor(code))) {
            row = uint(code) % 4096u;
            folded = uint(code) / 4096u;
        }
    } else if (((((((tag.z == 1.0f) && (tag.x >= 0.0f)) && (tag.x <= 1023.0f)) && (tag.y >= 0.0f)) && (tag.y <= 1023.0f)) && (tag.x == floor(tag.x))) && (tag.y == floor(tag.y))) {
        row = uint(tag.x) + (1024u * uint(tag.y));
    }
    if (((own.place.w > 0.0f) && (row > 0u)) && (row <= params.counts.x)) {
        Thing thing = things[row - 1u];
        out.who = thing.who;
        if (((((thing.flags.x == 1u) && (thing.flags.y == 1u)) && (params.counts.y == 1u)) && (tag.w > 0.0f)) && within(tag.xyz, 1000000.0f)) {
            out.place = float4(tag.xyz, 1.0f);
            out.normal = float4(unfolded(float2(float(folded % 64u), float(folded / 64u)) * (2.0f / 63.0f) - float2(1.0f)), 1.0f);
        }
        if ((thing.flags.x == 1u) && (thing.flags.y == 0u)) {
            float4 q = thing.before * float4(own.place.xyz, 1.0f);
            float3 n = (thing.before * float4(own.normal.xyz, 0.0f)).xyz;
            float long_ = length(n);
            if (((abs(q.w - 1.0f) < 0.001f) && within(q.xyz, 1000000.0f)) && unit_like(long_)) {
                out.place = float4(q.xyz, 1.0f);
                out.normal = float4(n / long_, 1.0f);
            }
        }
    }
    results[i] = out;
}

)"),
NEMI_MSL_SOURCE(R"(struct Past {
    Shade shade;
    float4 place;
    float4 normal;
    uint4 who;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Node {
    float4 low;
    float4 high;
    uint4 links;
};

)"),
NEMI_MSL_SOURCE(R"(struct Poses {
    uint4 counts;
    float4 origin;
    uint4 leaves[32];
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Past past_box(float4 low, float4 high) {
    return Past{Shade{float4(0.0f), float4(0.0f)}, low, high, uint4(0u)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_copy(S1_Node n) {
    return (~n.links.y) == 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool in_order(S1_Node n) {
    return ((n.low.x <= n.high.x) && (n.low.y <= n.high.y)) && (n.low.z <= n.high.z);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Node* nodes [[buffer(0)]], device Past* past [[buffer(1)]], constant Poses& params [[buffer(8)]]) {
    if (id.x != 0u) {
        return;
    }
    uint to = params.counts.z;
    for (int k = 0, k_end1 = 4; k < k_end1; k++) {
        past[to + uint(k)] = past_box(float4(0.0f, 0.0f, 0.0f, -1.0f), float4(0.0f));
    }
    if (params.counts.x > 128u) {
        return;
    }
    float3 least = float3(1000000.0f);
    float3 most = float3(-1000000.0f);
    for (uint j = 0u, j_end2 = params.counts.x; j < j_end2; j++) {
        uint at = params.leaves[j / 4u][int(j % 4u)];
        if (at >= params.counts.y) {
            return;
        }
        S1_Node b = nodes[at];
        if (((((!is_copy(b)) || (b.links.z >= params.counts.y)) || (!in_order(b))) || (!within(b.low.xyz, 1000000.0f))) || (!within(b.high.xyz, 1000000.0f))) {
            return;
        }
        float3 middle = b.low.xyz * 0.5f + b.high.xyz * 0.5f;
        least = min(least, middle);
        most = max(most, middle);
    }
    float3 span = most - least;
    int axis = 0;
    if (span.y > span.x) {
        axis = 1;
    }
    if (span.z > span[axis]) {
        axis = 2;
    }
    float3 lows[4];
    for (int i_3 = 0; i_3 < 4; i_3++) { lows[i_3] = float3(1000000.0f); }
    float3 highs[4];
    for (int i_4 = 0; i_4 < 4; i_4++) { highs[i_4] = float3(-1000000.0f); }
    uint used[4];
    for (int i_5 = 0; i_5 < 4; i_5++) { used[i_5] = uint(0); }
    for (uint j = 0u, j_end6 = params.counts.x; j < j_end6; j++) {
        S1_Node b = nodes[params.leaves[j / 4u][int(j % 4u)]];
        int k = 0;
        if (params.counts.x <= 4u) {
            k = int(j);
        } else if (span[axis] > 0.0f) {
            float t = clamp((b.low[axis] * 0.5f + b.high[axis] * 0.5f - least[axis]) / span[axis], 0.0f, 1.0f);
            k = min(int(t * 4.0f), 3);
        }
        lows[k] = min(lows[k], b.low.xyz);
        highs[k] = max(highs[k], b.high.xyz);
        used[k] = 1u;
    }
    for (int k = 0, k_end7 = 4; k < k_end7; k++) {
        Past box = past_box(float4(0.0f), float4(0.0f));
        if (used[k] == 1u) {
            float3 low = lows[k] + params.origin.xyz - float3(params.origin.w);
            float3 high = highs[k] + params.origin.xyz + float3(params.origin.w);
            if (!(((((low.x <= high.x) && (low.y <= high.y)) && (low.z <= high.z)) && within(low, 2000000.0f)) && within(high, 2000000.0f))) {
                return;
            }
            box = past_box(float4(low, 1.0f), float4(high, 1.0f));
        }
        past[to + uint(k)] = box;
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct Steady {
    float4x4 before;
    uint4 size_;
    float4 settings;
    uint4 control;
    float4 lows[8];
    float4 highs[8];
    uint4 poses;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool good_point(Point r) {
    return (((r.place.w > 0.0f) && (r.place.w <= 1000000.0f)) && unit_like(length(r.normal.xyz))) && within(r.place.xyz, 1000000.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool good_shade(float4 a, float least) {
    return ((((((a.x >= 0.0f) && (a.x <= 1.0f)) && (a.y >= least)) && (a.y <= 1.0f)) && (a.z >= 0.0f)) && (a.z <= a.w)) && (a.w <= 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int pixel_before(float3 p, float4x4 before, uint4 size_, bool from_zero) {
    float4 clip = before * float4(p, 1.0f);
    if (!(clip.w > 1e-8f)) {
        return -1;
    }
    float3 q = clip.xyz / clip.w;
    if (size_.w == 1u) {
        q.y = -q.y;
    }
    float2 uv = q.xy * 0.5f + float2(0.5f);
    if (!((((((uv.x >= 0.0f) && (uv.x < 1.0f)) && (uv.y >= 0.0f)) && (uv.y < 1.0f)) && (q.z >= select(-1.0f, 0.0f, from_zero))) && (q.z <= 1.0f))) {
        return -1;
    }
    uint2 at = min(uint2(uint2(uv * float2(float2(size_.xy)))), size_.xy - uint2(1u));
    return int((at.y * size_.x) + at.x);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool same(uint4 a, uint4 b) {
    return (((a.x == b.x) && (a.y == b.y)) && (a.z == b.z)) && (a.w == b.w);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool close(float3 a, float3 an, float3 b, float3 bn, float4 s) {
    float3 d = b - a;
    return ((length(d) <= s.x) && (dot(an, bn) >= s.y)) && (max(abs(dot(d, an)), abs(dot(d, bn))) <= s.x * 0.25f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool in_box(float3 p, float3 low, float3 high) {
    return (((((p.x >= low.x) && (p.x <= high.x)) && (p.y >= low.y)) && (p.y <= high.y)) && (p.z >= low.z)) && (p.z <= high.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool near_pose(float3 p, Past box) {
    if (box.place.w == 0.0f) {
        return false;
    }
    float3 low = box.place.xyz;
    float3 high = box.normal.xyz;
    if (((box.place.w != 1.0f) || (box.normal.w != 1.0f)) || (!(((((low.x <= high.x) && (low.y <= high.y)) && (low.z <= high.z)) && within(low, 2000000.0f)) && within(high, 2000000.0f)))) {
        return true;
    }
    return in_box(p, low, high);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Shade* shades [[buffer(0)]], const device Point* points [[buffer(1)]], const device Past* past [[buffer(2)]], device Past* results [[buffer(3)]], const device Moved* moves [[buffer(4)]], constant Steady& params [[buffer(8)]]) {
    uint i = id.x;
    uint width = params.size_.x;
    if (i >= (width * params.size_.y)) {
        return;
    }
    Shade now = shades[i];
    Point own = points[i];
    bool moving = params.control.z == 1u;
    float least = params.settings.w;
    Past out = Past{now, float4(0.0f), float4(0.0f), uint4(0u)};
    if ((!good_point(own)) || (!good_shade(now.seen, least))) {
        results[i] = out;
        return;
    }
    float3 place = own.place.xyz;
    float3 n = normalize(own.normal.xyz);
    float3 before = place;
    float3 before_n = n;
    bool known = true;
    if (moving) {
        Moved m = moves[i];
        if (((m.who.x == 0u) && (m.who.y == 0u)) || (m.who.w == 0u)) {
            results[i] = out;
            return;
        }
        out.who = m.who;
        known = (((m.place.w == 1.0f) && (m.normal.w == 1.0f)) && unit_like(length(m.normal.xyz))) && within(m.place.xyz, 1000000.0f);
        if (known) {
            before = m.place.xyz;
            before_n = normalize(m.normal.xyz);
        }
    }
    out.place = float4(place, 1.0f);
    out.normal = float4(n, 1.0f);
    int j = -1;
    if ((params.size_.z == 1u) && known) {
        j = pixel_before(before, params.before, params.size_, params.control.y == 1u);
    }
    if (j >= 0) {
        Past h = past[j];
        float3 was = h.place.xyz;
        bool use = (((((h.place.w >= 1.0f) && (h.place.w <= float(params.control.x))) && (h.normal.w == 1.0f)) && good_shade(h.shade.seen, least)) && ((!moving) || same(out.who, h.who))) && close(before, before_n, was, h.normal.xyz, params.settings);
        for (uint k = 0u, k_end1 = params.control.w; k < k_end1; k++) {
            float3 low = params.lows[k].xyz;
            float3 high = params.highs[k].xyz;
            if (in_box(place, low, high) || in_box(was, low, high)) {
                use = false;
            }
        }
        if (params.poses.x == 1u) {
            for (uint k = 0u, k_end2 = uint(4); k < k_end2; k++) {
                Past a = results[(width * params.size_.y) + k];
                Past b = past[(width * params.size_.y) + k];
                if (((near_pose(place, a) || near_pose(place, b)) || near_pose(was, a)) || near_pose(was, b)) {
                    use = false;
                }
            }
        }
        if (use) {
            float low = now.seen.x;
            float high = low;
            for (int y = (-1), y_end3 = 2; y < y_end3; y++) {
                for (int x = (-1), x_end4 = 2; x < x_end4; x++) {
                    int2 at = int2(int(i % width) + x, int(i / width) + y);
                    if ((((at.x < 0) || (at.y < 0)) || (at.x >= int(width))) || (at.y >= int(params.size_.y))) {
                        continue;
                    }
                    uint k = (uint(at.y) * width) + uint(at.x);
                    if (moving) {
                        if (!same(out.who, moves[k].who)) {
                            continue;
                        }
                    }
                    Point other = points[k];
                    float4 seen = shades[k].seen;
                    if ((good_point(other) && good_shade(seen, least)) && close(place, n, other.place.xyz, normalize(other.normal.xyz), params.settings)) {
                        low = min(low, seen.x);
                        high = max(high, seen.x);
                    }
                }
            }
            float w = min(params.settings.z, h.place.w / (h.place.w + 1.0f)) * min(now.seen.y, h.shade.seen.y);
            out.shade.seen.x = mix(now.seen.x, clamp(h.shade.seen.x, low, high), w);
            float3 a = now.bent.xyz;
            float3 b = h.shade.bent.xyz;
            if ((((((!moving) && unit_like(length(a))) && unit_like(length(b))) && (dot(a, n) > 0.0f)) && (dot(b, n) > 0.0f)) && (dot(a, b) > 0.0f)) {
                float3 way = mix(a, b, w);
                if (length(way) > 1e-6f) {
                    out.shade.bent = float4(normalize(way), now.bent.w);
                }
            }
            out.place.w = min(h.place.w + 1.0f, float(params.control.x));
        }
    }
    results[i] = out;
}

)"),
NEMI_MSL_SOURCE(R"(struct Apply {
    float4x4 inverse;
    uint4 size_;
    float4 settings;
    uint4 flags;
    float4 more;
    float4 bounds;
    float4 heights;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool equal(float4 a, float4 b) {
    return (((a.x == b.x) && (a.y == b.y)) && (a.z == b.z)) && (a.w == b.w);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 shaded_buf0(uint2 at, texture2d<float> light, texture2d<float> depth, texture2d<float> surface, texture2d<float> original, const device float4* shades, Apply params, float4 base) {
    float4 diffuse = light.read(uint2(int2(int2(at))));
    if (!((((((((diffuse.w >= 0.0f) && (diffuse.w <= 1.0f)) && (diffuse.x >= 0.0f)) && (diffuse.x <= 65504.0f)) && (diffuse.y >= 0.0f)) && (diffuse.y <= 65504.0f)) && (diffuse.z >= 0.0f)) && (diffuse.z <= 65504.0f))) {
        return base;
    }
    bool compares = params.more.y > 0.5f;
    bool region = params.more.z != 0.0f;
    bool high = params.more.w != 0.0f;
    float4 own = surface.read(uint2(int2(int2(at))));
    if (compares) {
        if (!equal(own, original.read(uint2(int2(int2(at)))))) {
            return base;
        }
    }
    Surface s = surface_at(at, params.size_.xy, depth.read(uint2(int2(int2(at)))).x, own, params.inverse, params.flags, params.more.x);
    if ((!s.right) || (!in_region(s.place, params.bounds, params.heights, region, high))) {
        return base;
    }
    float2 q = (float2(float2(at)) + float2(0.5f)) * float2(float2(params.size_.zw)) / float2(float2(params.size_.xy)) - float2(0.5f);
    int2 first = int2(int2(floor(q)));
    float2 f = q - floor(q);
    uint stride = select(uint(2), uint(5), params.flags.w == 1u);
    float delta = float(0.0f);
    for (int corner = 0, corner_end1 = 4; corner < corner_end1; corner++) {
        int x = corner & 1;
        int y = corner >> 1;
        float w = select(f.x, 1.0f - f.x, x == 0) * select(f.y, 1.0f - f.y, y == 0);
        if (w <= 0.0f) {
            continue;
        }
        uint2 k = uint2(uint2(clamp(first + int2(x, y), int2(0), int2(int2(params.size_.zw)) - int2(1))));
        uint2 g = full_pixel(k, params.size_.zw, params.size_.xy);
        float4 other = surface.read(uint2(int2(int2(g))));
        if (compares) {
            if (!equal(other, original.read(uint2(int2(int2(g)))))) {
                continue;
            }
        }
        Surface t = surface_at(g, params.size_.xy, depth.read(uint2(int2(int2(g)))).x, other, params.inverse, params.flags, params.more.x);
        if ((!t.right) || (!in_region(t.place, params.bounds, params.heights, region, high))) {
            continue;
        }
        float3 d = t.place - s.place;
        float plane = max(abs(dot(d, s.normal)), abs(dot(d, t.normal)));
        float far = length(d);
        float turn = dot(s.normal, t.normal);
        if (!(((plane <= params.settings.y) && (far <= params.settings.z)) && (turn >= params.settings.w))) {
            continue;
        }
        float4 a = shades[((k.y * params.size_.z) + k.x) * stride];
        if (!(good_shade(a, 0.0f) && (a.y > 0.0f))) {
            continue;
        }
        float sure = a.y * (1.0f - plane / params.settings.y) * (1.0f - far / params.settings.z) * clamp((turn - params.settings.w) / (1.0f - params.settings.w), 0.0f, 1.0f);
        float change = a.x - diffuse.w;
        if (params.flags.z == 1u) {
            change = min(change, 0.0f);
        }
        delta += w * sure * change;
    }
    float share = clamp(diffuse.w + delta * params.settings.x, 0.0f, 1.0f);
    if (share == diffuse.w) {
        return base;
    }
    return float4(clamp(base.xyz + diffuse.xyz * (share - diffuse.w), float3(0.0f), float3(65504.0f)), base.w);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> result [[texture(0)]], texture2d<float> picture [[texture(1)]], texture2d<float> light [[texture(2)]], texture2d<float> depth [[texture(3)]], texture2d<float> surface [[texture(4)]], texture2d<float> original [[texture(5)]], const device float4* shades [[buffer(0)]], constant Apply& params [[buffer(8)]]) {
    if ((id.x >= params.size_.x) || (id.y >= params.size_.y)) {
        return;
    }
    result.write(shaded_buf0(id.xy, light, depth, surface, original, shades, params, picture.read(uint2(int2(int2(id.xy))))), uint2(int2(int2(id.xy))));
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Surface {
    bool right;
    vec3 place;
    vec3 normal;
};
struct Point {
    vec4 place;
    vec4 normal;
    vec4 settings;
};
struct Ask {
    mat4x4 inverse_;
    uvec4 size;
    vec4 settings;
    uvec4 flags;
    vec4 bounds;
    vec4 heights;
};
layout(binding = 4) uniform highp sampler2D t_depth;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 5) uniform highp sampler2D t_surface;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) buffer Block0 { Point b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Ask b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 full_pixel(uvec2 p, uvec2 small, uvec2 full) {
    return min(uvec2(uvec2((((vec2(vec2(p)) + vec2(0.5)) / vec2(vec2(small))) * vec2(vec2(full))))), (full - uvec2(1u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool within(vec3 v, float limit) {
    return (((abs(v.x) <= limit) && (abs(v.y) <= limit)) && (abs(v.z) <= limit));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 unfolded(vec2 s) {
    float z = ((1.0 - abs(s.x)) - abs(s.y));
    if ((z >= 0.0)) {
        return normalize(vec3(s, z));
    }
    return normalize(vec3(((1.0 - abs(s.y)) * ((s.x >= 0.0) ? 1.0 : -1.0)), ((1.0 - abs(s.x)) * ((s.y >= 0.0) ? 1.0 : -1.0)), z));
}

)"),
NEMI_COMPUTE_GLSL(R"(Surface surface_at(uvec2 p_1, uvec2 size, float depth, vec4 surface, mat4x4 inverse_, uvec4 flags, float empty) {
    vec2 xy = vec2(0.0);
    Surface none = Surface(false, vec3(0.0), vec3(0.0));
    if (!((((((((depth >= 0.0) && (depth <= 1.0)) && (abs((depth - empty)) > 1e-7)) && (surface.z >= 0.02)) && (surface.z <= 1.0)) && (abs(surface.x) <= 1.0)) && (abs(surface.y) <= 1.0)))) {
        return none;
    }
    xy = ((((vec2(vec2(p_1)) + vec2(0.5)) / vec2(vec2(size))) * 2.0) - vec2(1.0));
    if ((flags.x == 1u)) {
        float _e61 = xy.y;
        xy.y = -(_e61);
    }
    vec2 _e63 = xy;
    vec4 q_1 = (inverse_ * vec4(_e63, ((flags.y == 1u) ? depth : ((depth * 2.0) - 1.0)), 1.0));
    if (!((abs(q_1.w) > 1e-8))) {
        return none;
    }
    vec3 place = (q_1.xyz / vec3(q_1.w));
    bool _e85 = within(place, 1000000.0);
    if (!(_e85)) {
        return none;
    }
    vec3 _e89 = unfolded(surface.xy);
    return Surface(true, place, _e89);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool in_region(vec3 p_2, vec4 bounds, vec4 heights, bool on, bool high_2) {
    if (!(on)) {
        return true;
    }
    if (!(((((p_2.x > bounds.x) && (p_2.z > bounds.y)) && (p_2.x < bounds.z)) && (p_2.z < bounds.w)))) {
        return false;
    }
    return (!(high_2) || ((p_2.y > heights.x) && (p_2.y < heights.y)));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    bool local = false;
    Ask params_1 = b_params;
    uint i = id.x;
    if ((i >= (params_1.size.x * params_1.size.y))) {
        return;
    }
    uint _e11 = params_1.size.x;
    uvec2 _e21 = full_pixel(uvec2((i - _e11 * (i / _e11)), (i / params_1.size.x)), params_1.size.xy, params_1.size.zw);
    vec4 _e28 = texelFetch(t_depth, ivec2(ivec2(_e21)), 0);
    vec4 _e34 = texelFetch(t_surface, ivec2(ivec2(_e21)), 0);
    Surface _e39 = surface_at(_e21, params_1.size.zw, _e28.x, _e34, params_1.inverse_, params_1.flags, params_1.settings.w);
    if (!(!(_e39.right))) {
        bool _e56 = in_region(_e39.place, params_1.bounds, params_1.heights, (params_1.flags.z != 0u), (params_1.flags.w != 0u));
        local = !(_e56);
    } else {
        local = true;
    }
    bool _e59 = local;
    if (_e59) {
        b_results[i] = Point(vec4(0.0), vec4(0.0), vec4(0.0));
        return;
    }
    b_results[i] = Point(vec4(_e39.place, params_1.settings.x), vec4(_e39.normal, params_1.settings.y), vec4(params_1.settings.z, 0.0, 0.0, 0.0));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Point {
    vec4 place;
    vec4 normal;
    vec4 settings;
};
struct S1_Ray {
    vec4 from;
    vec4 way;
};
struct Counts {
    uvec4 count;
};
layout(std430, binding = 0) readonly buffer Block0 { Point b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { S1_Ray b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uvec4 b_ranges[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Counts b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool finite(float x_1) {
    return ((floatBitsToUint(x_1) & 2147483647u) <= 2139095039u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint spread_bits(uint point, uint frame) {
    uint h = 0u;
    h = (point ^ (frame * 2654435769u));
    uint _e6 = h;
    uint _e7 = h;
    h = ((_e6 ^ (_e7 >> 16u)) * 2146121005u);
    uint _e13 = h;
    uint _e14 = h;
    h = ((_e13 ^ (_e14 >> 15u)) * 2221713035u);
    uint _e20 = h;
    uint _e21 = h;
    return (_e20 ^ (_e21 >> 16u));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    S1_Ray ray = S1_Ray(vec4(0.0), vec4(0.0));
    bool local_1 = false;
    bool local_2 = false;
    Counts params_1 = b_params;
    uint i = id_1.x;
    if ((i >= params_1.count.x)) {
        return;
    }
    uint each = params_1.count.y;
    uint at_2 = (i / each);
    uint j_3 = (i - each * (i / each));
    Point s_2 = b_points[at_2];
    float long_ = length(s_2.normal.xyz);
    if ((long_ > 0.0)) {
        bool _e27 = finite(long_);
        local_1 = _e27;
    } else {
        local_1 = false;
    }
    bool _e29 = local_1;
    if (((((((_e29 && (s_2.place.w > 0.0)) && (s_2.place.w <= 1000000.0)) && (s_2.normal.w >= 0.0)) && (s_2.normal.w < s_2.place.w)) && (s_2.settings.x > 0.0)) && (s_2.settings.x < s_2.place.w))) {
        bool _e67 = within(s_2.place.xyz, 1000000.0);
        local_2 = _e67;
    } else {
        local_2 = false;
    }
    bool _e69 = local_2;
    if (_e69) {
        vec3 n = (s_2.normal.xyz / vec3(long_));
        vec3 t = normalize(cross(((abs(n.z) < 0.999) ? vec3(0.0, 0.0, 1.0) : vec3(1.0, 0.0, 0.0)), n));
        vec3 b_3 = cross(n, t);
        float u = ((float(j_3) + 0.5) / float(each));
        uint _e97 = spread_bits(at_2, params_1.count.z);
        float turn = (6.2831855 * ((float((_e97 >> 8u)) / 16777216.0) + (float(j_3) * 0.618034)));
        float r_1 = sqrt(u);
        ray = S1_Ray(vec4((s_2.place.xyz + (n * s_2.normal.w)), s_2.place.w), vec4((((t * (r_1 * cos(turn))) + (b_3 * (r_1 * sin(turn)))) + (n * sqrt((1.0 - u)))), s_2.settings.x));
    }
    S1_Ray _e137 = ray;
    b_rays[i] = _e137;
    if ((j_3 == 0u)) {
        b_ranges[at_2] = uvec4(i, each, 0u, 0u);
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Ray {
    vec4 from;
    vec4 way;
};
struct Counts {
    uvec4 count;
};
struct S1_Evidence {
    vec4 distance_;
    uvec4 validity;
};
struct Shade {
    vec4 seen;
    vec4 bent;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Evidence b_answers[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { S1_Ray b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uvec4 b_ranges[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { Shade b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    vec4 seen = vec4(1.0, 0.0, 0.0, 1.0);
    vec4 bent = vec4(0.0);
    vec3 sum = vec3(0.0);
    uint known = 0u;
    vec3 way = vec3(0.0);
    uint k = 0u;
    bool local_3 = false;
    bool local_4 = false;
    vec3 share = vec3(0.0);
    bool local_5 = false;
    Counts params_1 = b_params;
    uint i = id_2.x;
    if ((i >= params_1.count.x)) {
        return;
    }
    uvec4 r_1 = b_ranges[i];
    if (((((r_1.y > 0u) && (r_1.y <= params_1.count.z)) && (r_1.x <= params_1.count.y)) && (r_1.y <= (params_1.count.y - r_1.x)))) {
        uint k_end1_ = (r_1.x + r_1.y);
        k = r_1.x;
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                uint _e194 = k;
                k = (_e194 + 1u);
            }
            loop_init = false;
            uint _e52 = k;
            if ((_e52 < k_end1_)) {
            } else {
                break;
            }
            {
                uint _e55 = k;
                S1_Evidence e = b_answers[_e55];
                uint _e59 = k;
                S1_Ray ray_1 = b_rays[_e59];
                float long_ = length(ray_1.way.xyz);
                float far = ray_1.from.w;
                if (!(((e.validity.x != 1u) || (e.validity.w != 0u)))) {
                    if ((long_ > 0.0)) {
                        bool _e83 = finite(long_);
                        local_4 = _e83;
                    } else {
                        local_4 = false;
                    }
                    bool _e85 = local_4;
                    local_3 = !(((_e85 && (far > 0.0)) && (far <= 1000000.0)));
                } else {
                    local_3 = true;
                }
                bool _e94 = local_3;
                if (_e94) {
                    continue;
                }
                share = vec3(1.0);
                if ((params_1.count.w == 1u)) {
                    vec4 d_1 = e.distance_;
                    if (!(((e.validity.y != 2u) || (e.validity.z != 1u)))) {
                        local_5 = !(((((((d_1.y >= 0.0) && (d_1.y <= d_1.x)) && (d_1.x <= d_1.z)) && (d_1.z <= 1.0)) && (d_1.w >= 0.0)) && (d_1.w <= 1.0)));
                    } else {
                        local_5 = true;
                    }
                    bool _e140 = local_5;
                    if (_e140) {
                        continue;
                    }
                    share = d_1.xyz;
                } else {
                    if (((params_1.count.w != 0u) || (e.validity.y > 1u))) {
                        continue;
                    }
                    if ((e.validity.y == 1u)) {
                        if (((e.validity.z != 1u) || !(((e.distance_.x >= 0.0) && (e.distance_.x <= far))))) {
                            continue;
                        }
                        float t = (e.distance_.x / far);
                        share = vec3(((t * t) * (3.0 - (2.0 * t))));
                    }
                }
                uint _e179 = known;
                known = (_e179 + 1u);
                vec3 _e182 = sum;
                vec3 _e183 = share;
                sum = (_e182 + _e183);
                vec3 _e185 = way;
                float _e189 = share.x;
                way = (_e185 + (ray_1.way.xyz * (_e189 / long_)));
            }
        }
        float part = (1.0 / float(r_1.y));
        uint _e200 = known;
        float _e204 = sum.y;
        float _e207 = sum.z;
        uint _e209 = known;
        seen = vec4(1.0, (float(_e200) * part), (_e204 * part), ((_e207 + float((r_1.y - _e209))) * part));
        uint _e216 = known;
        if ((_e216 > 0u)) {
            float _e221 = sum.x;
            uint _e222 = known;
            seen.x = (_e221 / float(_e222));
        }
        vec3 _e225 = way;
        float long_1 = length(_e225);
        if ((long_1 > 1e-6)) {
            vec3 _e229 = way;
            uint _e232 = known;
            bent = vec4((_e229 / vec3(long_1)), (float(_e232) * part));
        }
    }
    vec4 _e238 = seen;
    vec4 _e239 = bent;
    b_results[i] = Shade(_e238, _e239);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Counts {
    uvec4 count;
};
struct Resolved {
    vec4 light;
    uvec4 validity;
};
layout(std430, binding = 0) readonly buffer Block0 { Resolved b_answers[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec4 b_ranges[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { vec4 b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    vec4 seen_1 = vec4(1.0, 0.0, 0.0, 1.0);
    uint free = 0u;
    uint known_1 = 0u;
    uint k_1 = 0u;
    Counts params_1 = b_params;
    uint i = id_3.x;
    if ((i >= params_1.count.x)) {
        return;
    }
    uvec4 r_1 = b_ranges[i];
    if (((((r_1.y > 0u) && (r_1.y <= params_1.count.z)) && (r_1.x <= params_1.count.y)) && (r_1.y <= (params_1.count.y - r_1.x)))) {
        uint k_end2_ = (r_1.x + r_1.y);
        k_1 = r_1.x;
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                uint _e73 = k_1;
                k_1 = (_e73 + 1u);
            }
            loop_init = false;
            uint _e45 = k_1;
            if ((_e45 < k_end2_)) {
            } else {
                break;
            }
            {
                uint _e48 = k_1;
                uvec4 v_1 = b_answers[_e48].validity;
                if ((((v_1.x != 1u) || (v_1.w != 0u)) || (v_1.y > 1u))) {
                    continue;
                }
                uint _e63 = known_1;
                known_1 = (_e63 + 1u);
                if ((v_1.y == 0u)) {
                    uint _e69 = free;
                    free = (_e69 + 1u);
                }
            }
        }
        float part = (1.0 / float(r_1.y));
        uint _e79 = known_1;
        uint _e82 = free;
        uint _e85 = free;
        uint _e88 = known_1;
        seen_1 = vec4(1.0, (float(_e79) * part), (float(_e82) * part), (float(((_e85 + r_1.y) - _e88)) * part));
        uint _e94 = known_1;
        if ((_e94 > 0u)) {
            uint _e98 = free;
            uint _e100 = known_1;
            seen_1.x = (float(_e98) / float(_e100));
        }
    }
    vec4 _e105 = seen_1;
    b_results[i] = _e105;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Point {
    vec4 place;
    vec4 normal;
    vec4 settings;
};
struct Thing {
    mat4x4 before;
    uvec4 who;
    uvec4 flags;
};
struct Moved {
    vec4 place;
    vec4 normal;
    uvec4 who;
};
struct Motion {
    uvec4 size;
    uvec4 counts;
};
layout(binding = 4) uniform highp sampler2D t_tags;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) readonly buffer Block0 { Point b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) readonly buffer Block1 { Thing b_things[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 14) buffer Block2 { Moved b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Motion b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool unit_like(float l) {
    return ((l > 0.99) && (l < 1.01));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    Moved out_ = Moved(vec4(0.0), vec4(0.0), uvec4(0u));
    uint row = 0u;
    uint folded = 0u;
    bool local_6 = false;
    bool local_7 = false;
    bool local_8 = false;
    Motion params_1 = b_params;
    uint i = id_4.x;
    if ((i >= (params_1.size.x * params_1.size.y))) {
        return;
    }
    uint _e11 = params_1.size.x;
    uvec2 _e21 = full_pixel(uvec2((i - _e11 * (i / _e11)), (i / params_1.size.x)), params_1.size.xy, params_1.size.zw);
    vec4 tag = texelFetch(t_tags, ivec2(ivec2(_e21)), 0);
    Point own = b_points[i];
    if ((params_1.counts.y == 1u)) {
        float code = abs(tag.w);
        if ((((code >= 1.0) && (code <= 16777215.0)) && (code == floor(code)))) {
            uint _e56 = uint(code);
            row = (_e56 - 4096u * (_e56 / 4096u));
            folded = (uint(code) / 4096u);
        }
    } else {
        if ((((((((tag.z == 1.0) && (tag.x >= 0.0)) && (tag.x <= 1023.0)) && (tag.y >= 0.0)) && (tag.y <= 1023.0)) && (tag.x == floor(tag.x))) && (tag.y == floor(tag.y)))) {
            row = (uint(tag.x) + (1024u * uint(tag.y)));
        }
    }
    uint _e102 = row;
    uint _e106 = row;
    if ((((own.place.w > 0.0) && (_e102 > 0u)) && (_e106 <= params_1.counts.x))) {
        uint _e112 = row;
        Thing thing = b_things[(_e112 - 1u)];
        out_.who = thing.who;
        if (((((thing.flags.x == 1u) && (thing.flags.y == 1u)) && (params_1.counts.y == 1u)) && (tag.w > 0.0))) {
            bool _e141 = within(tag.xyz, 1000000.0);
            local_6 = _e141;
        } else {
            local_6 = false;
        }
        bool _e143 = local_6;
        if (_e143) {
            out_.place = vec4(tag.xyz, 1.0);
            uint _e149 = folded;
            uint _e153 = folded;
            vec3 _e163 = unfolded(((vec2(float((_e149 - 64u * (_e149 / 64u))), float((_e153 / 64u))) * 0.031746034) - vec2(1.0)));
            out_.normal = vec4(_e163, 1.0);
        }
        if (((thing.flags.x == 1u) && (thing.flags.y == 0u))) {
            vec4 q_2 = (thing.before * vec4(own.place.xyz, 1.0));
            vec3 n = (thing.before * vec4(own.normal.xyz, 0.0)).xyz;
            float long_ = length(n);
            if ((abs((q_2.w - 1.0)) < 0.001)) {
                bool _e199 = within(q_2.xyz, 1000000.0);
                local_7 = _e199;
            } else {
                local_7 = false;
            }
            bool _e201 = local_7;
            if (_e201) {
                bool _e204 = unit_like(long_);
                local_8 = _e204;
            } else {
                local_8 = false;
            }
            bool _e206 = local_8;
            if (_e206) {
                out_.place = vec4(q_2.xyz, 1.0);
                out_.normal = vec4((n / vec3(long_)), 1.0);
            }
        }
    }
    Moved _e218 = out_;
    b_results[i] = _e218;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Shade {
    vec4 seen;
    vec4 bent;
};
struct Past {
    Shade shade;
    vec4 place;
    vec4 normal;
    uvec4 who;
};
struct S1_Node {
    vec4 low;
    vec4 high;
    uvec4 links;
};
struct Poses {
    uvec4 counts;
    vec4 origin;
    uvec4 leaves[32];
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { Past b_past[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Poses b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(Past past_box(vec4 low_2, vec4 high_3) {
    return Past(Shade(vec4(0.0), vec4(0.0)), low_2, high_3, uvec4(0u));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_5 = gl_GlobalInvocationID;
    int k_2 = 0;
    vec3 least = vec3(1000000.0);
    vec3 most = vec3(-1000000.0);
    uint j = 0u;
    bool local_9 = false;
    bool local_10 = false;
    bool local_11 = false;
    int axis = 0;
    vec3 lows[4] = vec3[4](vec3(1000000.0), vec3(1000000.0), vec3(1000000.0), vec3(1000000.0));
    vec3 highs[4] = vec3[4](vec3(-1000000.0), vec3(-1000000.0), vec3(-1000000.0), vec3(-1000000.0));
    uint used[4] = uint[4](0u, 0u, 0u, 0u);
    uint j_1 = 0u;
    int k_3 = 0;
    int k_4 = 0;
    Past box = Past(Shade(vec4(0.0), vec4(0.0)), vec4(0.0), vec4(0.0), uvec4(0u));
    bool local_12 = false;
    bool local_13 = false;
    if ((id_5.x != 0u)) {
        return;
    }
    uint to = b_params.counts.z;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e27 = k_2;
            k_2 = (_e27 + 1);
        }
        loop_init = false;
        int _e11 = k_2;
        if ((_e11 < 4)) {
        } else {
            break;
        }
        {
            int _e14 = k_2;
            Past _e25 = past_box(vec4(0.0, 0.0, 0.0, -1.0), vec4(0.0));
            b_past[(to + uint(_e14))] = _e25;
        }
    }
    uint _e32 = b_params.counts.x;
    if ((_e32 > 128u)) {
        return;
    }
    uint j_end4_ = b_params.counts.x;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            uint _e140 = j;
            j = (_e140 + 1u);
        }
        loop_init_1 = false;
        uint _e47 = j;
        if ((_e47 < j_end4_)) {
        } else {
            break;
        }
        {
            uint _e51 = j;
            uint _e55 = j;
            uint at_2 = b_params.leaves[(_e51 / 4u)][int((_e55 - 4u * (_e55 / 4u)))];
            uint _e64 = b_params.counts.y;
            if ((at_2 >= _e64)) {
                return;
            }
            S1_Node n_6_ = b_nodes[at_2];
            uint _e80 = b_params.counts.y;
            if (!((!((~(n_6_.links.y) == 0u)) || (n_6_.links.z >= _e80)))) {
                local_9 = !((((n_6_.low.x <= n_6_.high.x) && (n_6_.low.y <= n_6_.high.y)) && (n_6_.low.z <= n_6_.high.z)));
            } else {
                local_9 = true;
            }
            bool _e105 = local_9;
            if (!(_e105)) {
                bool _e112 = within(n_6_.low.xyz, 1000000.0);
                local_10 = !(_e112);
            } else {
                local_10 = true;
            }
            bool _e115 = local_10;
            if (!(_e115)) {
                bool _e122 = within(n_6_.high.xyz, 1000000.0);
                local_11 = !(_e122);
            } else {
                local_11 = true;
            }
            bool _e125 = local_11;
            if (_e125) {
                return;
            }
            vec3 middle = ((n_6_.low.xyz * 0.5) + (n_6_.high.xyz * 0.5));
            vec3 _e135 = least;
            least = min(_e135, middle);
            vec3 _e137 = most;
            most = max(_e137, middle);
        }
    }
    vec3 _e142 = most;
    vec3 _e143 = least;
    vec3 span = (_e142 - _e143);
    if ((span.y > span.x)) {
        axis = 1;
    }
    int _e152 = axis;
    if ((span.z > span[_e152])) {
        axis = 2;
    }
    uint j_end10_ = b_params.counts.x;
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            uint _e265 = j_1;
            j_1 = (_e265 + 1u);
        }
        loop_init_2 = false;
        uint _e188 = j_1;
        if ((_e188 < j_end10_)) {
        } else {
            break;
        }
        {
            uint _e193 = j_1;
            uint _e197 = j_1;
            uint _e202 = b_params.leaves[(_e193 / 4u)][int((_e197 - 4u * (_e197 / 4u)))];
            S1_Node b_3 = b_nodes[_e202];
            k_3 = 0;
            uint _e210 = b_params.counts.x;
            if ((_e210 <= 4u)) {
                uint _e213 = j_1;
                k_3 = int(_e213);
            } else {
                int _e215 = axis;
                if ((span[_e215] > 0.0)) {
                    int _e220 = axis;
                    int _e225 = axis;
                    int _e230 = axis;
                    float _e232 = least[_e230];
                    int _e234 = axis;
                    float t = clamp(((((b_3.low[_e220] * 0.5) + (b_3.high[_e225] * 0.5)) - _e232) / span[_e234]), 0.0, 1.0);
                    k_3 = min(int((t * 4.0)), 3);
                }
            }
            int _e245 = k_3;
            int _e247 = k_3;
            vec3 _e249 = lows[_e247];
            lows[_e245] = min(_e249, b_3.low.xyz);
            int _e253 = k_3;
            int _e255 = k_3;
            vec3 _e257 = highs[_e255];
            highs[_e253] = max(_e257, b_3.high.xyz);
            int _e261 = k_3;
            used[_e261] = 1u;
        }
    }
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e347 = k_4;
            k_4 = (_e347 + 1);
        }
        loop_init_3 = false;
        int _e270 = k_4;
        if ((_e270 < 4)) {
        } else {
            break;
        }
        {
            Past _e276 = past_box(vec4(0.0), vec4(0.0));
            box = _e276;
            int _e278 = k_4;
            uint _e280 = used[_e278];
            if ((_e280 == 1u)) {
                int _e283 = k_4;
                vec3 _e285 = lows[_e283];
                vec4 _e288 = b_params.origin;
                float _e294 = b_params.origin.w;
                vec3 low_5 = ((_e285 + _e288.xyz) - vec3(_e294));
                int _e297 = k_4;
                vec3 _e299 = highs[_e297];
                vec4 _e302 = b_params.origin;
                float _e308 = b_params.origin.w;
                vec3 high_6 = ((_e299 + _e302.xyz) + vec3(_e308));
                if ((((low_5.x <= high_6.x) && (low_5.y <= high_6.y)) && (low_5.z <= high_6.z))) {
                    bool _e325 = within(low_5, 2000000.0);
                    local_12 = _e325;
                } else {
                    local_12 = false;
                }
                bool _e327 = local_12;
                if (_e327) {
                    bool _e331 = within(high_6, 2000000.0);
                    local_13 = _e331;
                } else {
                    local_13 = false;
                }
                bool _e333 = local_13;
                if (!(_e333)) {
                    return;
                }
                Past _e339 = past_box(vec4(low_5, 1.0), vec4(high_6, 1.0));
                box = _e339;
            }
            int _e341 = k_4;
            Past _e345 = box;
            b_past[(to + uint(_e341))] = _e345;
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Point {
    vec4 place;
    vec4 normal;
    vec4 settings;
};
struct Shade {
    vec4 seen;
    vec4 bent;
};
struct Moved {
    vec4 place;
    vec4 normal;
    uvec4 who;
};
struct Past {
    Shade shade;
    vec4 place;
    vec4 normal;
    uvec4 who;
};
struct Steady {
    mat4x4 before;
    uvec4 size;
    vec4 settings;
    uvec4 control;
    vec4 lows[8];
    vec4 highs[8];
    uvec4 poses;
};
layout(std430, binding = 0) readonly buffer Block0 { Shade b_shades[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Point b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { Past b_past[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { Past b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) readonly buffer Block4 { Moved b_moves[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Steady b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool good_point(Point r) {
    bool local_29 = false;
    bool local_30 = false;
    if (((r.place.w > 0.0) && (r.place.w <= 1000000.0))) {
        bool _e15 = unit_like(length(r.normal.xyz));
        local_29 = _e15;
    } else {
        local_29 = false;
    }
    bool _e17 = local_29;
    if (_e17) {
        bool _e23 = within(r.place.xyz, 1000000.0);
        local_30 = _e23;
    } else {
        local_30 = false;
    }
    bool _e25 = local_30;
    return _e25;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool good_shade(vec4 a, float least_1) {
    return (((((((a.x >= 0.0) && (a.x <= 1.0)) && (a.y >= least_1)) && (a.y <= 1.0)) && (a.z >= 0.0)) && (a.z <= a.w)) && (a.w <= 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(int pixel_before(vec3 p_3, mat4x4 before_1, uvec4 size_1, bool from_zero) {
    vec3 q = vec3(0.0);
    vec4 clip = (before_1 * vec4(p_3, 1.0));
    if (!((clip.w > 1e-8))) {
        return -1;
    }
    q = (clip.xyz / vec3(clip.w));
    if ((size_1.w == 1u)) {
        float _e22 = q.y;
        q.y = -(_e22);
    }
    vec3 _e24 = q;
    vec2 uv = ((_e24.xy * 0.5) + vec2(0.5));
    float _e47 = q.z;
    float _e54 = q.z;
    if (!(((((((uv.x >= 0.0) && (uv.x < 1.0)) && (uv.y >= 0.0)) && (uv.y < 1.0)) && (_e47 >= (from_zero ? 0.0 : -1.0))) && (_e54 <= 1.0)))) {
        return -1;
    }
    uvec2 at_1 = min(uvec2(uvec2((uv * vec2(vec2(size_1.xy))))), (size_1.xy - uvec2(1u)));
    return int(((at_1.y * size_1.x) + at_1.x));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool same(uvec4 a_1, uvec4 b) {
    return ((((a_1.x == b.x) && (a_1.y == b.y)) && (a_1.z == b.z)) && (a_1.w == b.w));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool close(vec3 a_2, vec3 an, vec3 b_1, vec3 bn, vec4 s_1) {
    bool local_31 = false;
    vec3 d = (b_1 - a_2);
    if (((length(d) <= s_1.x) && (dot(an, bn) >= s_1.y))) {
        local_31 = (max(abs(dot(d, an)), abs(dot(d, bn))) <= (s_1.x * 0.25));
    } else {
        local_31 = false;
    }
    bool _e25 = local_31;
    return _e25;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool in_box(vec3 p_4, vec3 low_3, vec3 high_4) {
    return ((((((p_4.x >= low_3.x) && (p_4.x <= high_4.x)) && (p_4.y >= low_3.y)) && (p_4.y <= high_4.y)) && (p_4.z >= low_3.z)) && (p_4.z <= high_4.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool near_pose(vec3 p_5, Past box_1) {
    bool local_32 = false;
    bool local_33 = false;
    bool local_34 = false;
    if ((box_1.place.w == 0.0)) {
        return false;
    }
    vec3 low_4 = box_1.place.xyz;
    vec3 high_5 = box_1.normal.xyz;
    if (!(((box_1.place.w != 1.0) || (box_1.normal.w != 1.0)))) {
        if ((((low_4.x <= high_5.x) && (low_4.y <= high_5.y)) && (low_4.z <= high_5.z))) {
            bool _e37 = within(low_4, 2000000.0);
            local_33 = _e37;
        } else {
            local_33 = false;
        }
        bool _e39 = local_33;
        if (_e39) {
            bool _e43 = within(high_5, 2000000.0);
            local_34 = _e43;
        } else {
            local_34 = false;
        }
        bool _e45 = local_34;
        local_32 = !(_e45);
    } else {
        local_32 = true;
    }
    bool _e48 = local_32;
    if (_e48) {
        return true;
    }
    bool _e50 = in_box(p_5, low_4, high_5);
    return _e50;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_6 = gl_GlobalInvocationID;
    Past out_1 = Past(Shade(vec4(0.0), vec4(0.0)), vec4(0.0), vec4(0.0), uvec4(0u));
    bool local_14 = false;
    vec3 before = vec3(0.0);
    vec3 before_n = vec3(0.0);
    bool known_2 = true;
    bool local_15 = false;
    bool local_16 = false;
    int j_2 = -1;
    bool local_17 = false;
    bool local_18 = false;
    bool local_19 = false;
    bool local_20 = false;
    bool use = false;
    uint k_5 = 0u;
    vec3 low = vec3(0.0);
    vec3 high = vec3(0.0);
    bool local_21 = false;
    uint k_6 = 0u;
    bool local_22 = false;
    bool local_23 = false;
    bool local_24 = false;
    float low_1 = 0.0;
    float high_1 = 0.0;
    int y = -1;
    int x = 0;
    bool local_25 = false;
    bool local_26 = false;
    bool local_27 = false;
    bool local_28 = false;
    uint i = id_6.x;
    uint width = b_params.size.x;
    uint _e9 = b_params.size.y;
    if ((i >= (width * _e9))) {
        return;
    }
    Shade now = b_shades[i];
    Point own = b_points[i];
    uint _e21 = b_params.control.z;
    bool moving = (_e21 == 1u);
    float least_2 = b_params.settings.w;
    out_1 = Past(now, vec4(0.0), vec4(0.0), uvec4(0u));
    bool _e36 = good_point(own);
    if (!(!(_e36))) {
        bool _e42 = good_shade(now.seen, least_2);
        local_14 = !(_e42);
    } else {
        local_14 = true;
    }
    bool _e45 = local_14;
    if (_e45) {
        Past _e48 = out_1;
        b_results[i] = _e48;
        return;
    }
    vec3 place_1 = own.place.xyz;
    vec3 n = normalize(own.normal.xyz);
    before = place_1;
    before_n = n;
    if (moving) {
        Moved m = b_moves[i];
        if ((((m.who.x == 0u) && (m.who.y == 0u)) || (m.who.w == 0u))) {
            Past _e77 = out_1;
            b_results[i] = _e77;
            return;
        }
        out_1.who = m.who;
        if (((m.place.w == 1.0) && (m.normal.w == 1.0))) {
            bool _e94 = unit_like(length(m.normal.xyz));
            local_15 = _e94;
        } else {
            local_15 = false;
        }
        bool _e96 = local_15;
        if (_e96) {
            bool _e102 = within(m.place.xyz, 1000000.0);
            local_16 = _e102;
        } else {
            local_16 = false;
        }
        bool _e104 = local_16;
        known_2 = _e104;
        bool _e105 = known_2;
        if (_e105) {
            before = m.place.xyz;
            before_n = normalize(m.normal.xyz);
        }
    }
    out_1.place = vec4(place_1, 1.0);
    out_1.normal = vec4(n, 1.0);
    uint _e122 = b_params.size.z;
    bool _e125 = known_2;
    if (((_e122 == 1u) && _e125)) {
        vec3 _e127 = before;
        mat4x4 _e130 = b_params.before;
        uvec4 _e133 = b_params.size;
        uint _e137 = b_params.control.y;
        int _e140 = pixel_before(_e127, _e130, _e133, (_e137 == 1u));
        j_2 = _e140;
    }
    int _e141 = j_2;
    if ((_e141 >= 0)) {
        int _e145 = j_2;
        Past h_1 = b_past[_e145];
        vec3 was = h_1.place.xyz;
        uint _e159 = b_params.control.x;
        if ((((h_1.place.w >= 1.0) && (h_1.place.w <= float(_e159))) && (h_1.normal.w == 1.0))) {
            bool _e172 = good_shade(h_1.shade.seen, least_2);
            local_17 = _e172;
        } else {
            local_17 = false;
        }
        bool _e174 = local_17;
        if (_e174) {
            if (!(!(moving))) {
                uvec4 _e182 = out_1.who;
                bool _e184 = same(_e182, h_1.who);
                local_19 = _e184;
            } else {
                local_19 = true;
            }
            bool _e186 = local_19;
            local_18 = _e186;
        } else {
            local_18 = false;
        }
        bool _e188 = local_18;
        if (_e188) {
            vec3 _e191 = before;
            vec3 _e192 = before_n;
            vec4 _e197 = b_params.settings;
            bool _e198 = close(_e191, _e192, was, h_1.normal.xyz, _e197);
            local_20 = _e198;
        } else {
            local_20 = false;
        }
        bool _e200 = local_20;
        use = _e200;
        uint k_end12_ = b_params.control.w;
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                uint _e237 = k_5;
                k_5 = (_e237 + 1u);
            }
            loop_init = false;
            uint _e208 = k_5;
            if ((_e208 < k_end12_)) {
            } else {
                break;
            }
            {
                uint _e212 = k_5;
                vec4 _e214 = b_params.lows[_e212];
                low = _e214.xyz;
                uint _e219 = k_5;
                vec4 _e221 = b_params.highs[_e219];
                high = _e221.xyz;
                vec3 _e224 = low;
                vec3 _e225 = high;
                bool _e226 = in_box(place_1, _e224, _e225);
                if (!(_e226)) {
                    vec3 _e230 = low;
                    vec3 _e231 = high;
                    bool _e232 = in_box(was, _e230, _e231);
                    local_21 = _e232;
                } else {
                    local_21 = true;
                }
                bool _e234 = local_21;
                if (_e234) {
                    use = false;
                }
            }
        }
        uint _e242 = b_params.poses.x;
        if ((_e242 == 1u)) {
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    uint _e291 = k_6;
                    k_6 = (_e291 + 1u);
                }
                loop_init_1 = false;
                uint _e248 = k_6;
                if ((_e248 < 4u)) {
                } else {
                    break;
                }
                {
                    uint _e254 = b_params.size.y;
                    uint _e256 = k_6;
                    Past a_4 = b_results[((width * _e254) + _e256)];
                    uint _e264 = b_params.size.y;
                    uint _e266 = k_6;
                    Past b_3 = b_past[((width * _e264) + _e266)];
                    bool _e270 = near_pose(place_1, a_4);
                    if (!(_e270)) {
                        bool _e274 = near_pose(place_1, b_3);
                        local_22 = _e274;
                    } else {
                        local_22 = true;
                    }
                    bool _e276 = local_22;
                    if (!(_e276)) {
                        bool _e280 = near_pose(was, a_4);
                        local_23 = _e280;
                    } else {
                        local_23 = true;
                    }
                    bool _e282 = local_23;
                    if (!(_e282)) {
                        bool _e286 = near_pose(was, b_3);
                        local_24 = _e286;
                    } else {
                        local_24 = true;
                    }
                    bool _e288 = local_24;
                    if (_e288) {
                        use = false;
                    }
                }
            }
        }
        bool _e293 = use;
        if (_e293) {
            low_1 = now.seen.x;
            float _e297 = low_1;
            high_1 = _e297;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e387 = y;
                    y = (_e387 + 1);
                }
                loop_init_2 = false;
                int _e302 = y;
                if ((_e302 < 2)) {
                } else {
                    break;
                }
                {
                    x = -1;
                    bool loop_init_3 = true;
                    while(true) {
                        if (!loop_init_3) {
                            int _e384 = x;
                            x = (_e384 + 1);
                        }
                        loop_init_3 = false;
                        int _e307 = x;
                        if ((_e307 < 2)) {
                        } else {
                            break;
                        }
                        {
                            int _e311 = x;
                            int _e315 = y;
                            ivec2 at_2 = ivec2((int((i - width * (i / width))) + _e311), (int((i / width)) + _e315));
                            uint _e333 = b_params.size.y;
                            if (((((at_2.x < 0) || (at_2.y < 0)) || (at_2.x >= int(width))) || (at_2.y >= int(_e333)))) {
                                continue;
                            }
                            uint k_7 = ((uint(at_2.y) * width) + uint(at_2.x));
                            if (moving) {
                                uvec4 _e344 = out_1.who;
                                uvec4 _e348 = b_moves[k_7].who;
                                bool _e349 = same(_e344, _e348);
                                if (!(_e349)) {
                                    continue;
                                }
                            }
                            Point other = b_points[k_7];
                            vec4 seen_2 = b_shades[k_7].seen;
                            bool _e358 = good_point(other);
                            if (_e358) {
                                bool _e361 = good_shade(seen_2, least_2);
                                local_25 = _e361;
                            } else {
                                local_25 = false;
                            }
                            bool _e363 = local_25;
                            if (_e363) {
                                vec4 _e373 = b_params.settings;
                                bool _e374 = close(place_1, n, other.place.xyz, normalize(other.normal.xyz), _e373);
                                local_26 = _e374;
                            } else {
                                local_26 = false;
                            }
                            bool _e376 = local_26;
                            if (_e376) {
                                float _e377 = low_1;
                                low_1 = min(_e377, seen_2.x);
                                float _e380 = high_1;
                                high_1 = max(_e380, seen_2.x);
                            }
                        }
                    }
                }
            }
            float _e392 = b_params.settings.z;
            float w = (min(_e392, (h_1.place.w / (h_1.place.w + 1.0))) * min(now.seen.y, h_1.shade.seen.y));
            float _e416 = low_1;
            float _e417 = high_1;
            out_1.shade.seen.x = mix(now.seen.x, clamp(h_1.shade.seen.x, _e416, _e417), w);
            vec3 a_5 = now.bent.xyz;
            vec3 b_4 = h_1.shade.bent.xyz;
            if (!(moving)) {
                bool _e429 = unit_like(length(a_5));
                local_27 = _e429;
            } else {
                local_27 = false;
            }
            bool _e431 = local_27;
            if (_e431) {
                bool _e435 = unit_like(length(b_4));
                local_28 = _e435;
            } else {
                local_28 = false;
            }
            bool _e437 = local_28;
            if ((((_e437 && (dot(a_5, n) > 0.0)) && (dot(b_4, n) > 0.0)) && (dot(a_5, b_4) > 0.0))) {
                vec3 way_1 = mix(a_5, b_4, w);
                if ((length(way_1) > 1e-6)) {
                    out_1.shade.bent = vec4(normalize(way_1), now.bent.w);
                }
            }
            uint _e469 = b_params.control.x;
            out_1.place.w = min((h_1.place.w + 1.0), float(_e469));
        }
    }
    Past _e474 = out_1;
    b_results[i] = _e474;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Surface {
    bool right;
    vec3 place;
    vec3 normal;
};
struct Apply {
    mat4x4 inverse_;
    uvec4 size;
    vec4 settings;
    uvec4 flags;
    vec4 more;
    vec4 bounds;
    vec4 heights;
};
layout(binding = 0,rgba16f) writeonly uniform highp image2D t_result;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_picture;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 5) uniform highp sampler2D t_light;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 6) uniform highp sampler2D t_depth;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 7) uniform highp sampler2D t_surface;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 8) uniform highp sampler2D t_original;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) readonly buffer Block0 { vec4 b_shades[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Apply b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool equal_(vec4 a_3, vec4 b_2) {
    return ((((a_3.x == b_2.x) && (a_3.y == b_2.y)) && (a_3.z == b_2.z)) && (a_3.w == b_2.w));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 shaded_buf0_(uvec2 at, highp sampler2D light, highp sampler2D depth_1, highp sampler2D surface_1, highp sampler2D original, Apply params, vec4 base) {
    bool local_35 = false;
    float delta = 0.0;
    int corner = 0;
    bool local_36 = false;
    float change = 0.0;
    vec4 diffuse = texelFetch(light, ivec2(ivec2(at)), 0);
    if (!(((((((((diffuse.w >= 0.0) && (diffuse.w <= 1.0)) && (diffuse.x >= 0.0)) && (diffuse.x <= 65504.0)) && (diffuse.y >= 0.0)) && (diffuse.y <= 65504.0)) && (diffuse.z >= 0.0)) && (diffuse.z <= 65504.0)))) {
        return base;
    }
    bool compares = (params.more.y > 0.5);
    bool region = (params.more.z != 0.0);
    bool high_6 = (params.more.w != 0.0);
    vec4 own = texelFetch(surface_1, ivec2(ivec2(at)), 0);
    if (compares) {
        vec4 _e62 = texelFetch(original, ivec2(ivec2(at)), 0);
        bool _e63 = equal_(own, _e62);
        if (!(_e63)) {
            return base;
        }
    }
    vec4 _e70 = texelFetch(depth_1, ivec2(ivec2(at)), 0);
    Surface _e76 = surface_at(at, params.size.xy, _e70.x, own, params.inverse_, params.flags, params.more.x);
    if (!(!(_e76.right))) {
        bool _e85 = in_region(_e76.place, params.bounds, params.heights, region, high_6);
        local_35 = !(_e85);
    } else {
        local_35 = true;
    }
    bool _e88 = local_35;
    if (_e88) {
        return base;
    }
    vec2 q_2 = ((((vec2(vec2(at)) + vec2(0.5)) * vec2(vec2(params.size.zw))) / vec2(vec2(params.size.xy))) - vec2(0.5));
    ivec2 first = ivec2(ivec2(floor(q_2)));
    vec2 f = (q_2 - floor(q_2));
    uint stride = ((params.flags.w == 1u) ? 5u : 2u);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e287 = corner;
            corner = (_e287 + 1);
        }
        loop_init = false;
        int _e124 = corner;
        if ((_e124 < 4)) {
        } else {
            break;
        }
        {
            int _e126 = corner;
            int x_2 = (_e126 & 1);
            int _e129 = corner;
            int y_1 = (_e129 >> 1u);
            float w = (((x_2 == 0) ? (1.0 - f.x) : f.x) * ((y_1 == 0) ? (1.0 - f.y) : f.y));
            if ((w <= 0.0)) {
                continue;
            }
            uvec2 k_7 = uvec2(uvec2(min(max((first + ivec2(x_2, y_1)), ivec2(0)), (ivec2(ivec2(params.size.zw)) - ivec2(1)))));
            uvec2 _e167 = full_pixel(k_7, params.size.zw, params.size.xy);
            vec4 other = texelFetch(surface_1, ivec2(ivec2(_e167)), 0);
            if (compares) {
                vec4 _e175 = texelFetch(original, ivec2(ivec2(_e167)), 0);
                bool _e176 = equal_(other, _e175);
                if (!(_e176)) {
                    continue;
                }
            }
            vec4 _e183 = texelFetch(depth_1, ivec2(ivec2(_e167)), 0);
            Surface _e189 = surface_at(_e167, params.size.xy, _e183.x, other, params.inverse_, params.flags, params.more.x);
            if (!(!(_e189.right))) {
                bool _e198 = in_region(_e189.place, params.bounds, params.heights, region, high_6);
                local_36 = !(_e198);
            } else {
                local_36 = true;
            }
            bool _e201 = local_36;
            if (_e201) {
                continue;
            }
            vec3 d_1 = (_e189.place - _e76.place);
            float plane = max(abs(dot(d_1, _e76.normal)), abs(dot(d_1, _e189.normal)));
            float far = length(d_1);
            float turn = dot(_e76.normal, _e189.normal);
            if (!((((plane <= params.settings.y) && (far <= params.settings.z)) && (turn >= params.settings.w)))) {
                continue;
            }
            vec4 a_4 = b_shades[(((k_7.y * params.size.z) + k_7.x) * stride)];
            bool _e239 = good_shade(a_4, 0.0);
            if (!((_e239 && (a_4.y > 0.0)))) {
                continue;
            }
            float sure = (((a_4.y * (1.0 - (plane / params.settings.y))) * (1.0 - (far / params.settings.z))) * clamp(((turn - params.settings.w) / (1.0 - params.settings.w)), 0.0, 1.0));
            change = (a_4.x - diffuse.w);
            if ((params.flags.z == 1u)) {
                float _e278 = change;
                change = min(_e278, 0.0);
            }
            float _e281 = delta;
            float _e283 = change;
            delta = (_e281 + ((w * sure) * _e283));
        }
    }
    float _e290 = delta;
    float share_1 = clamp((diffuse.w + (_e290 * params.settings.x)), 0.0, 1.0);
    if ((share_1 == diffuse.w)) {
        return base;
    }
    return vec4(clamp((base.xyz + (diffuse.xyz * (share_1 - diffuse.w))), vec3(0.0), vec3(65504.0)), base.w);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_7 = gl_GlobalInvocationID;
    Apply params_1 = b_params;
    if (((id_7.x >= params_1.size.x) || (id_7.y >= params_1.size.y))) {
        return;
    }
    vec4 _e26 = texelFetch(t_picture, ivec2(ivec2(id_7.xy)), 0);
    vec4 _e27 = shaded_buf0_(id_7.xy, t_light, t_depth, t_surface, t_original, params_1, _e26);
    imageStore(t_result, ivec2(ivec2(id_7.xy)), _e27);
    return;
}

)")};

inline Kernel ask() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}), 1, 64, 1, 0, 2};
}

inline Kernel spread() {
    return {joined(kMetal, {0, 2, 10, 11, 12, 5, 13, 14}),
            joined(kGlsl, {11, 12, 13, 14, 15, 6, 16, 17, 18}), 3};
}

inline Kernel sums() {
    return {joined(kMetal, {0, 15, 10, 16, 11, 12, 17}),
            joined(kGlsl, {11, 19, 20, 21, 22, 15, 16, 23}), 4};
}

inline Kernel shares() {
    return {joined(kMetal, {0, 18, 11, 19}),
            joined(kGlsl, {11, 24, 25, 26, 15, 27}), 3};
}

inline Kernel moved() {
    return {joined(kMetal, {0, 2, 20, 21, 22, 4, 5, 6, 23, 24}),
            joined(kGlsl, {0, 28, 29, 30, 31, 32, 5, 6, 7, 33, 34}), 3, 64, 1, 0, 1};
}

inline Kernel poseBoxes() {
    return {joined(kMetal, {0, 16, 25, 26, 27, 28, 29, 30, 5, 31}),
            joined(kGlsl, {11, 35, 36, 37, 6, 38, 39}), 2};
}

inline Kernel steady() {
    return {joined(kMetal, {0, 2, 16, 25, 21, 32, 23, 5, 33, 34, 35, 36, 37, 38, 39, 40}),
            joined(kGlsl, {11, 40, 41, 42, 43, 44, 45, 6, 33, 46, 47, 48, 49, 50, 51, 52, 53}), 5};
}

inline Kernel apply() {
    return {joined(kMetal, {0, 1, 41, 42, 5, 6, 7, 8, 4, 34, 43, 44}),
            joined(kGlsl, {0, 54, 55, 56, 57, 58, 59, 60, 61, 5, 6, 7, 8, 9, 47, 62, 63, 64}), 1, 64, 1, 1, 5};
}

} // namespace nemi::compute::ao_screen
