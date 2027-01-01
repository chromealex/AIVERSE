// Made by tools/fledge/shaders.py from ao_trace.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::ao_trace {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Evidence {
    float4 distance_;
    uint4 validity;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Node {
    float4 low;
    float4 high;
    uint4 links;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Triangle {
    float4 a;
    float4 b;
    float4 c;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 counts;
    float4 origin;
    float4 settings;
    uint4 tree;
    float4 through;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Ray {
    float4 from;
    float4 way;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Evidence unknown() {
    return S1_Evidence{float4(0.0f), uint4(0u)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool right_kind(uint kind) {
    {
        {
            if (kind >= 6u) {
                return false;
            }
        }
    }
    bool copies = ((kind == 5u) || (kind == 7u)) || (kind == 9u);
    return !copies;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool within(float3 v, float limit) {
    return ((abs(v.x) <= limit) && (abs(v.y) <= limit)) && (abs(v.z) <= limit);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool in_order(S1_Node n) {
    return ((n.low.x <= n.high.x) && (n.low.y <= n.high.y)) && (n.low.z <= n.high.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool right_box(S1_Node n) {
    return (in_order(n) && within(n.low.xyz, 1000001.0f)) && within(n.high.xyz, 1000001.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool finite(float x) {
    return (as_type<uint>(x) & 2147483647u) <= 2139095039u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Evidence look_buf0(const device S1_Triangle* triangles, const device S1_Node* nodes, Params params, float4 ray_from, float4 ray_way) {
    float start = ray_way.w;
    float end = ray_from.w;
    float error = params.settings.x;
    float edge = params.settings.z;
    float3 world_from = ray_from.xyz - params.origin.xyz;
    float3 world_way = ray_way.xyz;
    float3 from = world_from;
    float3 way = world_way;
    float way_length = float(1.0f);
    float plane_error = error;
    uint stack[64];
    for (int i_1 = 0; i_1 < 64; i_1++) { stack[i_1] = uint(0); }
    stack[0] = params.tree.x;
    uint depth = uint(1);
    uint visits = uint(0);
    uint base = uint(0);
    bool in_copy = false;
    bool found = false;
    bool unsure = false;
    float best = end;
    float2 seen = float2(1.0f);
    float2 passed = float2(1.0f);
    int layers_ = 0;
    while (depth > 0u) {
        if (visits >= params.counts.w) {
            return unknown();
        }
        visits = visits + 1u;
        depth = depth - 1u;
        uint id = stack[depth];
        if (id >= params.counts.z) {
            return unknown();
        }
        S1_Node node = nodes[id];
        if (!right_box(node)) {
            return unknown();
        }
        float low = start;
        float high = end;
        bool meets = true;
        for (int k = 0, k_end2 = 3; k < k_end2; k++) {
            float a = node.low[k] - params.origin.w;
            float b = node.high[k] + params.origin.w;
            if (way[k] == 0.0f) {
                if ((from[k] < a) || (from[k] > b)) {
                    meets = false;
                }
            } else {
                float x = (a - from[k]) / way[k];
                float y = (b - from[k]) / way[k];
                if (!(finite(x) && finite(y))) {
                    return unknown();
                }
                low = max(low, min(x, y));
                high = min(high, max(x, y));
            }
        }
        if ((!meets) || (low > high)) {
            continue;
        }
        uint first = node.links.x;
        uint count = node.links.y;
        if (count == 0u) {
            if ((((depth > 62u) || (node.links.z >= params.counts.z)) || (node.links.w >= params.counts.z)) || (node.links.z == node.links.w)) {
                return unknown();
            }
            stack[depth] = node.links.z;
            stack[depth + 1u] = node.links.w;
            depth = depth + 2u;
            continue;
        }
        if (((count > 8u) || (first >= params.counts.y)) || (count > (params.counts.y - first))) {
            return unknown();
        }
        for (uint j = first, j_end3 = (first + count); j < j_end3; j++) {
            S1_Triangle t = triangles[j];
            if (params.tree.w >= 3u) {
                if ((t.a.w != 1.0f) || (t.b.w != 1.0f)) {
                    return unknown();
                }
                {
                    if (t.c.w != 1.0f) {
                        return unknown();
                    }
                }
            }
            float3 a = t.b.xyz - t.a.xyz;
            float3 b = t.c.xyz - t.a.xyz;
            float3 h = cross(way, b);
            float3 normal = cross(a, b);
            float area = length(normal);
            float det = dot(a, h);
            if (!(((area > 0.0f) && finite(area)) && finite(det))) {
                return unknown();
            }
            float3 s = from - t.a.xyz;
            if (abs(det) <= params.settings.w * area * way_length) {
                float p0 = dot(s + way * start, normal) / area;
                float p1 = dot(s + way * end, normal) / area;
                if (!(finite(p0) && finite(p1))) {
                    return unknown();
                }
                if (((p0 <= plane_error) && (p1 >= (-plane_error))) || ((p1 <= plane_error) && (p0 >= (-plane_error)))) {
                    unsure = true;
                }
                continue;
            }
            float3 q = cross(s, a);
            float u = dot(s, h) / det;
            float v = dot(way, q) / det;
            float hit = dot(b, q) / det;
            if (!((finite(u) && finite(v)) && finite(hit))) {
                return unknown();
            }
            float w = 1.0f - u - v;
            if (((((u < (-edge)) || (v < (-edge))) || (w < (-edge))) || (hit < start - error)) || (hit > end + error)) {
                continue;
            }
            if (((((u <= edge) || (v <= edge)) || (w <= edge)) || (hit < start + error)) || (hit > end - error)) {
                unsure = true;
                continue;
            }
            if ((!found) || (hit < best)) {
                best = hit;
                found = true;
            }
        }
    }
    if (unsure) {
        return unknown();
    }
    if (!found) {
        return S1_Evidence{float4(0.0f), uint4(1u, 0u, 0u, 0u)};
    }
    float near = max(start, best - error);
    float far = min(end, best + error);
    if (!(far - near <= params.settings.y)) {
        return unknown();
    }
    return S1_Evidence{float4(near + (far - near) * 0.5f, 0.0f, 0.0f, 0.0f), uint4(1u, 1u, 1u, 0u)};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Triangle* triangles [[buffer(0)]], const device S1_Node* nodes [[buffer(1)]], const device S1_Ray* rays [[buffer(2)]], device S1_Evidence* results [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    results[i] = unknown();
    if (!right_kind(params.tree.w)) {
        return;
    }
    float4 from = rays[i].from;
    float4 way = rays[i].way;
    float long_ = length(way.xyz);
    if (!((((((long_ > 0.999f) && (long_ < 1.001f)) && (way.w >= 0.0f)) && (from.w > way.w)) && (from.w <= 1000000.0f)) && within(from.xyz - params.origin.xyz, 1000000.0f))) {
        return;
    }
    results[i] = look_buf0(triangles, nodes, params, from, way);
}

)"),
NEMI_MSL_SOURCE(R"(struct S1_Place {
    float4 x;
    float4 y;
    float4 z;
    float4 facts;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool right_kind(uint kind) {
    {
        {
            if (kind >= 6u) {
                return false;
            }
        }
    }
    bool copies = ((kind == 5u) || (kind == 7u)) || (kind == 9u);
    {
        return copies;
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_copy(S1_Node n) {
    return (~n.links.y) == 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Evidence look_buf0(const device S1_Triangle* triangles, const device S1_Node* nodes, const device S1_Place* places, Params params, float4 ray_from, float4 ray_way) {
    float start = ray_way.w;
    float end = ray_from.w;
    float error = params.settings.x;
    float edge = params.settings.z;
    float3 world_from = ray_from.xyz - params.origin.xyz;
    float3 world_way = ray_way.xyz;
    float3 from = world_from;
    float3 way = world_way;
    float way_length = float(1.0f);
    float plane_error = error;
    uint stack[64];
    for (int i_1 = 0; i_1 < 64; i_1++) { stack[i_1] = uint(0); }
    stack[0] = params.tree.x;
    uint depth = uint(1);
    uint visits = uint(0);
    uint base = uint(0);
    bool in_copy = false;
    bool found = false;
    bool unsure = false;
    float best = end;
    float2 seen = float2(1.0f);
    float2 passed = float2(1.0f);
    int layers_ = 0;
    while (depth > 0u) {
        {
            if (in_copy && (depth == base)) {
                in_copy = false;
                from = world_from;
                way = world_way;
                way_length = 1.0f;
                plane_error = error;
            }
        }
        if (visits >= params.counts.w) {
            return unknown();
        }
        visits = visits + 1u;
        depth = depth - 1u;
        uint id = stack[depth];
        if (id >= params.counts.z) {
            return unknown();
        }
        S1_Node node = nodes[id];
        if (!right_box(node)) {
            return unknown();
        }
        float low = start;
        float high = end;
        bool meets = true;
        for (int k = 0, k_end2 = 3; k < k_end2; k++) {
            float a = node.low[k] - params.origin.w;
            float b = node.high[k] + params.origin.w;
            if (way[k] == 0.0f) {
                if ((from[k] < a) || (from[k] > b)) {
                    meets = false;
                }
            } else {
                float x = (a - from[k]) / way[k];
                float y = (b - from[k]) / way[k];
                if (!(finite(x) && finite(y))) {
                    return unknown();
                }
                low = max(low, min(x, y));
                high = min(high, max(x, y));
            }
        }
        if ((!meets) || (low > high)) {
            continue;
        }
        uint first = node.links.x;
        uint count = node.links.y;
        {
            if (is_copy(node)) {
                if ((((in_copy || (first >= params.tree.y)) || (node.links.z >= params.counts.z)) || (node.links.z == id)) || (depth >= 64u)) {
                    return unknown();
                }
                S1_Place place = places[first];
                if (!(((place.facts.y == 1.0f) && (place.facts.x >= 1.0f)) && (place.facts.x <= 129.0f))) {
                    return unknown();
                }
                from = float3(dot(place.x.xyz, world_from) + place.x.w, dot(place.y.xyz, world_from) + place.y.w, dot(place.z.xyz, world_from) + place.z.w);
                way = float3(dot(place.x.xyz, world_way), dot(place.y.xyz, world_way), dot(place.z.xyz, world_way));
                way_length = length(way);
                plane_error = error * place.facts.x;
                if (!((((within(from, 1000000.0f) && (way_length >= 1.0f / 129.0f)) && (way_length <= 129.0f)) && (plane_error >= 0.0f)) && (plane_error <= 1000000.0f))) {
                    return unknown();
                }
                in_copy = true;
                base = depth;
                stack[depth] = node.links.z;
                depth = depth + 1u;
                continue;
            }
        }
        if (count == 0u) {
            if ((((depth > 62u) || (node.links.z >= params.counts.z)) || (node.links.w >= params.counts.z)) || (node.links.z == node.links.w)) {
                return unknown();
            }
            stack[depth] = node.links.z;
            stack[depth + 1u] = node.links.w;
            depth = depth + 2u;
            continue;
        }
        if (((count > 8u) || (first >= params.counts.y)) || (count > (params.counts.y - first))) {
            return unknown();
        }
        {
            if (!in_copy) {
                return unknown();
            }
        }
        for (uint j = first, j_end3 = (first + count); j < j_end3; j++) {
            S1_Triangle t = triangles[j];
            if (params.tree.w >= 3u) {
                if ((t.a.w != 1.0f) || (t.b.w != 1.0f)) {
                    return unknown();
                }
                {
                    if (t.c.w != 1.0f) {
                        return unknown();
                    }
                }
            }
            float3 a = t.b.xyz - t.a.xyz;
            float3 b = t.c.xyz - t.a.xyz;
            float3 h = cross(way, b);
            float3 normal = cross(a, b);
            float area = length(normal);
            float det = dot(a, h);
            if (!(((area > 0.0f) && finite(area)) && finite(det))) {
                return unknown();
            }
            float3 s = from - t.a.xyz;
            if (abs(det) <= params.settings.w * area * way_length) {
                float p0 = dot(s + way * start, normal) / area;
                float p1 = dot(s + way * end, normal) / area;
                if (!(finite(p0) && finite(p1))) {
                    return unknown();
                }
                if (((p0 <= plane_error) && (p1 >= (-plane_error))) || ((p1 <= plane_error) && (p0 >= (-plane_error)))) {
                    unsure = true;
                }
                continue;
            }
            float3 q = cross(s, a);
            float u = dot(s, h) / det;
            float v = dot(way, q) / det;
            float hit = dot(b, q) / det;
            if (!((finite(u) && finite(v)) && finite(hit))) {
                return unknown();
            }
            float w = 1.0f - u - v;
            if (((((u < (-edge)) || (v < (-edge))) || (w < (-edge))) || (hit < start - error)) || (hit > end + error)) {
                continue;
            }
            if (((((u <= edge) || (v <= edge)) || (w <= edge)) || (hit < start + error)) || (hit > end - error)) {
                unsure = true;
                continue;
            }
            if ((!found) || (hit < best)) {
                best = hit;
                found = true;
            }
        }
    }
    if (unsure) {
        return unknown();
    }
    if (!found) {
        return S1_Evidence{float4(0.0f), uint4(1u, 0u, 0u, 0u)};
    }
    float near = max(start, best - error);
    float far = min(end, best + error);
    if (!(far - near <= params.settings.y)) {
        return unknown();
    }
    return S1_Evidence{float4(near + (far - near) * 0.5f, 0.0f, 0.0f, 0.0f), uint4(1u, 1u, 1u, 0u)};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Triangle* triangles [[buffer(0)]], const device S1_Node* nodes [[buffer(1)]], const device S1_Ray* rays [[buffer(2)]], device S1_Evidence* results [[buffer(3)]], const device S1_Place* places [[buffer(4)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    results[i] = unknown();
    if (!right_kind(params.tree.w)) {
        return;
    }
    float4 from = rays[i].from;
    float4 way = rays[i].way;
    float long_ = length(way.xyz);
    if (!((((((long_ > 0.999f) && (long_ < 1.001f)) && (way.w >= 0.0f)) && (from.w > way.w)) && (from.w <= 1000000.0f)) && within(from.xyz - params.origin.xyz, 1000000.0f))) {
        return;
    }
    results[i] = look_buf0(triangles, nodes, places, params, from, way);
}

)"),
NEMI_MSL_SOURCE(R"(struct Cover {
    int state;
    bool sheet;
    float low;
    float high;
    float cut;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Cutout {
    float4 uv01;
    float4 uv2_alpha01;
    float4 alpha2_cut_errors;
    uint4 page;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool right_kind(uint kind) {
    {
        {
            if ((kind != 6u) && (kind != 7u)) {
                return false;
            }
        }
    }
    bool copies = ((kind == 5u) || (kind == 7u)) || (kind == 9u);
    return !copies;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Cover covers(int state) {
    return Cover{state, false, 0.0f, 0.0f, 0.0f};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int wrapped(int i, int n, bool repeats) {
    if (!repeats) {
        return clamp(i, 0, n - 1);
    }
    int v = i % n;
    return select(v, v + n, v < 0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 between(float2 a, float2 b, float2 c, float2 d, float x, float y) {
    return mix(mix(a, b, x), mix(c, d, x), y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 alpha_of_buf0(const device uint* texels, uint i) {
    uint bits = texels[i];
    uint low = bits & 255u;
    uint high = (bits >> 8) & 255u;
    if (((bits >> 16) != 0u) || (low > high)) {
        return float2(-1.0f);
    }
    return float2(float(low), float(high)) / 255.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Cover cover_buf1(const device S1_Cutout* cutouts, const device uint* texels, uint i, uint texel_count, float w, float u, float v, float edge) {
    S1_Cutout c = cutouts[i];
    uint first = c.page.x;
    uint width = c.page.y;
    uint height = c.page.z;
    uint flags = c.page.w;
    if ((((((width == 0u) || (height == 0u)) || (width > 4096u)) || (height > 4096u)) || ((flags & (~uint(31))) != 0u)) || (((flags & 16u) != 0u) && ((((flags & 1u) == 0u) || (width > 64u)) || (height > 64u)))) {
        return covers(0);
    }
    if ((first >= texel_count) || ((width * height) > (texel_count - first))) {
        return covers(0);
    }
    bool sheet = (flags & 8u) != 0u;
    if (sheet && (!false)) {
        return covers(0);
    }
    float2 uv0 = c.uv01.xy;
    float2 uv1 = c.uv01.zw;
    float2 uv2 = c.uv2_alpha01.xy;
    if (!(within(float3(uv0, uv1.x), 1000000.0f) && within(float3(uv1.y, uv2), 1000000.0f))) {
        return covers(0);
    }
    float a0 = c.uv2_alpha01.z;
    float a1 = c.uv2_alpha01.w;
    float a2 = c.alpha2_cut_errors.x;
    float cut = c.alpha2_cut_errors.y;
    float uv_error = c.alpha2_cut_errors.z;
    float error = c.alpha2_cut_errors.w;
    if (!(((((((((a0 >= 0.0f) && (a0 <= 1.0f)) && (a1 >= 0.0f)) && (a1 <= 1.0f)) && (a2 >= 0.0f)) && (a2 <= 1.0f)) && (cut >= 0.0f)) && (cut <= 1.0f)) && ((!sheet) || (cut == 0.0f)))) {
        return covers(0);
    }
    if (!((((uv_error >= 0.0f) && (uv_error <= 0.25f)) && (error >= 0.0f)) && (error <= 1.0f))) {
        return covers(0);
    }
    float2 span = float2(0.0f);
    if ((width == 1u) && (height == 1u)) {
        span = alpha_of_buf0(texels, first);
        if (span.x < 0.0f) {
            return covers(0);
        }
    } else {
        bool nearest = (flags & 1u) != 0u;
        float2 place = uv0 * w + uv1 * u + uv2 * v;
        float2 guard = float2(uv_error) + edge * (abs(uv1 - uv0) + abs(uv2 - uv0));
        float2 size_ = float2(float(width), float(height));
        float2 bias_ = float2(select(0.5f, 0.0f, nearest));
        float2 low = (place - guard) * size_ - bias_;
        float2 high = (place + guard) * size_ - bias_;
        if (!((((((abs(low.x) <= 8000000.0f) && (abs(low.y) <= 8000000.0f)) && (abs(high.x) <= 8000000.0f)) && (abs(high.y) <= 8000000.0f)) && (low.x <= high.x)) && (low.y <= high.y))) {
            return covers(0);
        }
        float2 cell = floor(low);
        float2 last = floor(high);
        bool around = (flags & 2u) != 0u;
        bool along = (flags & 4u) != 0u;
        int n = int(width);
        int m = int(height);
        if ((flags & 16u) != 0u) {
            if ((last.x - cell.x > 1.0f) || (last.y - cell.y > 1.0f)) {
                return covers(1);
            }
            span = float2(1.0f, 0.0f);
            for (int y = int(cell.y), y_end1 = (int(last.y) + 1); y < y_end1; y++) {
                for (int x = int(cell.x), x_end2 = (int(last.x) + 1); x < x_end2; x++) {
                    float2 q = alpha_of_buf0(texels, (first + (uint(wrapped(y, m, along)) * width)) + uint(wrapped(x, n, around)));
                    if (q.x < 0.0f) {
                        return covers(0);
                    }
                    span = float2(min(span.x, q.x), max(span.y, q.y));
                }
            }
        } else {
            if ((cell.x != last.x) || (cell.y != last.y)) {
                return covers(1);
            }
            uint x0 = uint(wrapped(int(cell.x), n, around));
            uint y0 = uint(wrapped(int(cell.y), m, along));
            span = alpha_of_buf0(texels, (first + (y0 * width)) + x0);
            if (span.x < 0.0f) {
                return covers(0);
            }
            if (!nearest) {
                uint x1 = uint(wrapped(int(cell.x) + 1, n, around));
                uint y1 = uint(wrapped(int(cell.y) + 1, m, along));
                float2 b = alpha_of_buf0(texels, (first + (y0 * width)) + x1);
                float2 d = alpha_of_buf0(texels, (first + (y1 * width)) + x0);
                float2 e = alpha_of_buf0(texels, (first + (y1 * width)) + x1);
                if (((b.x < 0.0f) || (d.x < 0.0f)) || (e.x < 0.0f)) {
                    return covers(0);
                }
                float2 f = clamp(low - cell, float2(0.0f), float2(1.0f));
                float2 g = clamp(high - cell, float2(0.0f), float2(1.0f));
                float2 p = between(span, b, d, e, f.x, f.y);
                float2 q = between(span, b, d, e, g.x, f.y);
                float2 r = between(span, b, d, e, f.x, g.y);
                float2 s = between(span, b, d, e, g.x, g.y);
                span = float2(min(min(p.x, q.x), min(r.x, s.x)), max(max(p.y, q.y), max(r.y, s.y)));
            }
        }
    }
    float own = a0 * w + a1 * u + a2 * v;
    float own_guard = edge * (abs(a1 - a0) + abs(a2 - a0));
    float low = max(0.0f, span.x * clamp(own - own_guard, 0.0f, 1.0f) - error);
    float high = min(1.0f, span.y * clamp(own + own_guard, 0.0f, 1.0f) + error);
    if (!(((low >= 0.0f) && (low <= high)) && (high <= 1.0f))) {
        return covers(0);
    }
    return Cover{2, sheet, low, high, cut};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Evidence look_buf2(const device S1_Triangle* triangles, const device S1_Node* nodes, const device S1_Cutout* cutouts, const device uint* texels, Params params, float4 ray_from, float4 ray_way) {
    float start = ray_way.w;
    float end = ray_from.w;
    float error = params.settings.x;
    float edge = params.settings.z;
    float3 world_from = ray_from.xyz - params.origin.xyz;
    float3 world_way = ray_way.xyz;
    float3 from = world_from;
    float3 way = world_way;
    float way_length = float(1.0f);
    float plane_error = error;
    uint stack[64];
    for (int i_3 = 0; i_3 < 64; i_3++) { stack[i_3] = uint(0); }
    stack[0] = params.tree.x;
    uint depth = uint(1);
    uint visits = uint(0);
    uint base = uint(0);
    bool in_copy = false;
    bool found = false;
    bool unsure = false;
    float best = end;
    float2 seen = float2(1.0f);
    float2 passed = float2(1.0f);
    int layers_ = 0;
    while (depth > 0u) {
        if (visits >= params.counts.w) {
            return unknown();
        }
        visits = visits + 1u;
        depth = depth - 1u;
        uint id = stack[depth];
        if (id >= params.counts.z) {
            return unknown();
        }
        S1_Node node = nodes[id];
        if (!right_box(node)) {
            return unknown();
        }
        float low = start;
        float high = end;
        bool meets = true;
        for (int k = 0, k_end4 = 3; k < k_end4; k++) {
            float a = node.low[k] - params.origin.w;
            float b = node.high[k] + params.origin.w;
            if (way[k] == 0.0f) {
                if ((from[k] < a) || (from[k] > b)) {
                    meets = false;
                }
            } else {
                float x = (a - from[k]) / way[k];
                float y = (b - from[k]) / way[k];
                if (!(finite(x) && finite(y))) {
                    return unknown();
                }
                low = max(low, min(x, y));
                high = min(high, max(x, y));
            }
        }
        if ((!meets) || (low > high)) {
            continue;
        }
        uint first = node.links.x;
        uint count = node.links.y;
        if (count == 0u) {
            if ((((depth > 62u) || (node.links.z >= params.counts.z)) || (node.links.w >= params.counts.z)) || (node.links.z == node.links.w)) {
                return unknown();
            }
            stack[depth] = node.links.z;
            stack[depth + 1u] = node.links.w;
            depth = depth + 2u;
            continue;
        }
        if (((count > 8u) || (first >= params.counts.y)) || (count > (params.counts.y - first))) {
            return unknown();
        }
        for (uint j = first, j_end5 = (first + count); j < j_end5; j++) {
            S1_Triangle t = triangles[j];
            if (params.tree.w >= 3u) {
                if ((t.a.w != 1.0f) || (t.b.w != 1.0f)) {
                    return unknown();
                }
            }
            float3 a = t.b.xyz - t.a.xyz;
            float3 b = t.c.xyz - t.a.xyz;
            float3 h = cross(way, b);
            float3 normal = cross(a, b);
            float area = length(normal);
            float det = dot(a, h);
            if (!(((area > 0.0f) && finite(area)) && finite(det))) {
                return unknown();
            }
            float3 s = from - t.a.xyz;
            if (abs(det) <= params.settings.w * area * way_length) {
                float p0 = dot(s + way * start, normal) / area;
                float p1 = dot(s + way * end, normal) / area;
                if (!(finite(p0) && finite(p1))) {
                    return unknown();
                }
                if (((p0 <= plane_error) && (p1 >= (-plane_error))) || ((p1 <= plane_error) && (p0 >= (-plane_error)))) {
                    unsure = true;
                }
                continue;
            }
            float3 q = cross(s, a);
            float u = dot(s, h) / det;
            float v = dot(way, q) / det;
            float hit = dot(b, q) / det;
            if (!((finite(u) && finite(v)) && finite(hit))) {
                return unknown();
            }
            float w = 1.0f - u - v;
            if (((((u < (-edge)) || (v < (-edge))) || (w < (-edge))) || (hit < start - error)) || (hit > end + error)) {
                continue;
            }
            if (((((u <= edge) || (v <= edge)) || (w <= edge)) || (hit < start + error)) || (hit > end - error)) {
                unsure = true;
                continue;
            }
            {
                if (t.c.w != 1.0f) {
                    if (!(((t.c.w <= (-1.0f)) && (t.c.w >= (-4000000.0f))) && (floor(t.c.w) == t.c.w))) {
                        return unknown();
                    }
                    uint which = uint((-t.c.w) - 1.0f);
                    if (which >= params.counts.y) {
                        return unknown();
                    }
                    Cover c = cover_buf1(cutouts, texels, which, params.tree.z, w, u, v, edge);
                    if (c.state == 0) {
                        return unknown();
                    }
                    if (c.state == 1) {
                        unsure = true;
                        continue;
                    }
                    if (c.high < c.cut) {
                        continue;
                    }
                    if (c.low < c.cut) {
                        unsure = true;
                        continue;
                    }
                }
            }
            if ((!found) || (hit < best)) {
                best = hit;
                found = true;
            }
        }
    }
    if (unsure) {
        return unknown();
    }
    if (!found) {
        return S1_Evidence{float4(0.0f), uint4(1u, 0u, 0u, 0u)};
    }
    float near = max(start, best - error);
    float far = min(end, best + error);
    if (!(far - near <= params.settings.y)) {
        return unknown();
    }
    return S1_Evidence{float4(near + (far - near) * 0.5f, 0.0f, 0.0f, 0.0f), uint4(1u, 1u, 1u, 0u)};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Triangle* triangles [[buffer(0)]], const device S1_Node* nodes [[buffer(1)]], const device S1_Ray* rays [[buffer(2)]], device S1_Evidence* results [[buffer(3)]], const device S1_Cutout* cutouts [[buffer(4)]], const device uint* texels [[buffer(5)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    results[i] = unknown();
    if (!right_kind(params.tree.w)) {
        return;
    }
    float4 from = rays[i].from;
    float4 way = rays[i].way;
    float long_ = length(way.xyz);
    if (!((((((long_ > 0.999f) && (long_ < 1.001f)) && (way.w >= 0.0f)) && (from.w > way.w)) && (from.w <= 1000000.0f)) && within(from.xyz - params.origin.xyz, 1000000.0f))) {
        return;
    }
    results[i] = look_buf2(triangles, nodes, cutouts, texels, params, from, way);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool right_kind(uint kind) {
    {
        {
            if ((kind != 6u) && (kind != 7u)) {
                return false;
            }
        }
    }
    bool copies = ((kind == 5u) || (kind == 7u)) || (kind == 9u);
    {
        return copies;
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Evidence look_buf2(const device S1_Triangle* triangles, const device S1_Node* nodes, const device S1_Place* places, const device S1_Cutout* cutouts, const device uint* texels, Params params, float4 ray_from, float4 ray_way) {
    float start = ray_way.w;
    float end = ray_from.w;
    float error = params.settings.x;
    float edge = params.settings.z;
    float3 world_from = ray_from.xyz - params.origin.xyz;
    float3 world_way = ray_way.xyz;
    float3 from = world_from;
    float3 way = world_way;
    float way_length = float(1.0f);
    float plane_error = error;
    uint stack[64];
    for (int i_3 = 0; i_3 < 64; i_3++) { stack[i_3] = uint(0); }
    stack[0] = params.tree.x;
    uint depth = uint(1);
    uint visits = uint(0);
    uint base = uint(0);
    bool in_copy = false;
    bool found = false;
    bool unsure = false;
    float best = end;
    float2 seen = float2(1.0f);
    float2 passed = float2(1.0f);
    int layers_ = 0;
    while (depth > 0u) {
        {
            if (in_copy && (depth == base)) {
                in_copy = false;
                from = world_from;
                way = world_way;
                way_length = 1.0f;
                plane_error = error;
            }
        }
        if (visits >= params.counts.w) {
            return unknown();
        }
        visits = visits + 1u;
        depth = depth - 1u;
        uint id = stack[depth];
        if (id >= params.counts.z) {
            return unknown();
        }
        S1_Node node = nodes[id];
        if (!right_box(node)) {
            return unknown();
        }
        float low = start;
        float high = end;
        bool meets = true;
        for (int k = 0, k_end4 = 3; k < k_end4; k++) {
            float a = node.low[k] - params.origin.w;
            float b = node.high[k] + params.origin.w;
            if (way[k] == 0.0f) {
                if ((from[k] < a) || (from[k] > b)) {
                    meets = false;
                }
            } else {
                float x = (a - from[k]) / way[k];
                float y = (b - from[k]) / way[k];
                if (!(finite(x) && finite(y))) {
                    return unknown();
                }
                low = max(low, min(x, y));
                high = min(high, max(x, y));
            }
        }
        if ((!meets) || (low > high)) {
            continue;
        }
        uint first = node.links.x;
        uint count = node.links.y;
        {
            if (is_copy(node)) {
                if ((((in_copy || (first >= params.tree.y)) || (node.links.z >= params.counts.z)) || (node.links.z == id)) || (depth >= 64u)) {
                    return unknown();
                }
                S1_Place place = places[first];
                if (!(((place.facts.y == 1.0f) && (place.facts.x >= 1.0f)) && (place.facts.x <= 129.0f))) {
                    return unknown();
                }
                from = float3(dot(place.x.xyz, world_from) + place.x.w, dot(place.y.xyz, world_from) + place.y.w, dot(place.z.xyz, world_from) + place.z.w);
                way = float3(dot(place.x.xyz, world_way), dot(place.y.xyz, world_way), dot(place.z.xyz, world_way));
                way_length = length(way);
                plane_error = error * place.facts.x;
                if (!((((within(from, 1000000.0f) && (way_length >= 1.0f / 129.0f)) && (way_length <= 129.0f)) && (plane_error >= 0.0f)) && (plane_error <= 1000000.0f))) {
                    return unknown();
                }
                in_copy = true;
                base = depth;
                stack[depth] = node.links.z;
                depth = depth + 1u;
                continue;
            }
        }
        if (count == 0u) {
            if ((((depth > 62u) || (node.links.z >= params.counts.z)) || (node.links.w >= params.counts.z)) || (node.links.z == node.links.w)) {
                return unknown();
            }
            stack[depth] = node.links.z;
            stack[depth + 1u] = node.links.w;
            depth = depth + 2u;
            continue;
        }
        if (((count > 8u) || (first >= params.counts.y)) || (count > (params.counts.y - first))) {
            return unknown();
        }
        {
            if (!in_copy) {
                return unknown();
            }
        }
        for (uint j = first, j_end5 = (first + count); j < j_end5; j++) {
            S1_Triangle t = triangles[j];
            if (params.tree.w >= 3u) {
                if ((t.a.w != 1.0f) || (t.b.w != 1.0f)) {
                    return unknown();
                }
            }
            float3 a = t.b.xyz - t.a.xyz;
            float3 b = t.c.xyz - t.a.xyz;
            float3 h = cross(way, b);
            float3 normal = cross(a, b);
            float area = length(normal);
            float det = dot(a, h);
            if (!(((area > 0.0f) && finite(area)) && finite(det))) {
                return unknown();
            }
            float3 s = from - t.a.xyz;
            if (abs(det) <= params.settings.w * area * way_length) {
                float p0 = dot(s + way * start, normal) / area;
                float p1 = dot(s + way * end, normal) / area;
                if (!(finite(p0) && finite(p1))) {
                    return unknown();
                }
                if (((p0 <= plane_error) && (p1 >= (-plane_error))) || ((p1 <= plane_error) && (p0 >= (-plane_error)))) {
                    unsure = true;
                }
                continue;
            }
            float3 q = cross(s, a);
            float u = dot(s, h) / det;
            float v = dot(way, q) / det;
            float hit = dot(b, q) / det;
            if (!((finite(u) && finite(v)) && finite(hit))) {
                return unknown();
            }
            float w = 1.0f - u - v;
            if (((((u < (-edge)) || (v < (-edge))) || (w < (-edge))) || (hit < start - error)) || (hit > end + error)) {
                continue;
            }
            if (((((u <= edge) || (v <= edge)) || (w <= edge)) || (hit < start + error)) || (hit > end - error)) {
                unsure = true;
                continue;
            }
            {
                if (t.c.w != 1.0f) {
                    if (!(((t.c.w <= (-1.0f)) && (t.c.w >= (-4000000.0f))) && (floor(t.c.w) == t.c.w))) {
                        return unknown();
                    }
                    uint which = uint((-t.c.w) - 1.0f);
                    if (which >= params.counts.y) {
                        return unknown();
                    }
                    Cover c = cover_buf1(cutouts, texels, which, params.tree.z, w, u, v, edge);
                    if (c.state == 0) {
                        return unknown();
                    }
                    if (c.state == 1) {
                        unsure = true;
                        continue;
                    }
                    if (c.high < c.cut) {
                        continue;
                    }
                    if (c.low < c.cut) {
                        unsure = true;
                        continue;
                    }
                }
            }
            if ((!found) || (hit < best)) {
                best = hit;
                found = true;
            }
        }
    }
    if (unsure) {
        return unknown();
    }
    if (!found) {
        return S1_Evidence{float4(0.0f), uint4(1u, 0u, 0u, 0u)};
    }
    float near = max(start, best - error);
    float far = min(end, best + error);
    if (!(far - near <= params.settings.y)) {
        return unknown();
    }
    return S1_Evidence{float4(near + (far - near) * 0.5f, 0.0f, 0.0f, 0.0f), uint4(1u, 1u, 1u, 0u)};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Triangle* triangles [[buffer(0)]], const device S1_Node* nodes [[buffer(1)]], const device S1_Ray* rays [[buffer(2)]], device S1_Evidence* results [[buffer(3)]], const device S1_Place* places [[buffer(4)]], const device S1_Cutout* cutouts [[buffer(5)]], const device uint* texels [[buffer(6)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    results[i] = unknown();
    if (!right_kind(params.tree.w)) {
        return;
    }
    float4 from = rays[i].from;
    float4 way = rays[i].way;
    float long_ = length(way.xyz);
    if (!((((((long_ > 0.999f) && (long_ < 1.001f)) && (way.w >= 0.0f)) && (from.w > way.w)) && (from.w <= 1000000.0f)) && within(from.xyz - params.origin.xyz, 1000000.0f))) {
        return;
    }
    results[i] = look_buf2(triangles, nodes, places, cutouts, texels, params, from, way);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool right_kind(uint kind) {
    {
        if ((kind != 8u) && (kind != 9u)) {
            return false;
        }
    }
    bool copies = ((kind == 5u) || (kind == 7u)) || (kind == 9u);
    return !copies;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 faded(float near, float far, float end) {
    float2 f = float2(near, far) / end;
    return f * f * (float2(3.0f) - 2.0f * f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 wider(float2 a, float2 b) {
    return clamp(a * b + float2(-1e-5f, 1e-5f), float2(0.0f), float2(1.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Cover cover_buf1(const device S1_Cutout* cutouts, const device uint* texels, uint i, uint texel_count, float w, float u, float v, float edge) {
    S1_Cutout c = cutouts[i];
    uint first = c.page.x;
    uint width = c.page.y;
    uint height = c.page.z;
    uint flags = c.page.w;
    if ((((((width == 0u) || (height == 0u)) || (width > 4096u)) || (height > 4096u)) || ((flags & (~uint(31))) != 0u)) || (((flags & 16u) != 0u) && ((((flags & 1u) == 0u) || (width > 64u)) || (height > 64u)))) {
        return covers(0);
    }
    if ((first >= texel_count) || ((width * height) > (texel_count - first))) {
        return covers(0);
    }
    bool sheet = (flags & 8u) != 0u;
    if (sheet && (!true)) {
        return covers(0);
    }
    float2 uv0 = c.uv01.xy;
    float2 uv1 = c.uv01.zw;
    float2 uv2 = c.uv2_alpha01.xy;
    if (!(within(float3(uv0, uv1.x), 1000000.0f) && within(float3(uv1.y, uv2), 1000000.0f))) {
        return covers(0);
    }
    float a0 = c.uv2_alpha01.z;
    float a1 = c.uv2_alpha01.w;
    float a2 = c.alpha2_cut_errors.x;
    float cut = c.alpha2_cut_errors.y;
    float uv_error = c.alpha2_cut_errors.z;
    float error = c.alpha2_cut_errors.w;
    if (!(((((((((a0 >= 0.0f) && (a0 <= 1.0f)) && (a1 >= 0.0f)) && (a1 <= 1.0f)) && (a2 >= 0.0f)) && (a2 <= 1.0f)) && (cut >= 0.0f)) && (cut <= 1.0f)) && ((!sheet) || (cut == 0.0f)))) {
        return covers(0);
    }
    if (!((((uv_error >= 0.0f) && (uv_error <= 0.25f)) && (error >= 0.0f)) && (error <= 1.0f))) {
        return covers(0);
    }
    float2 span = float2(0.0f);
    if ((width == 1u) && (height == 1u)) {
        span = alpha_of_buf0(texels, first);
        if (span.x < 0.0f) {
            return covers(0);
        }
    } else {
        bool nearest = (flags & 1u) != 0u;
        float2 place = uv0 * w + uv1 * u + uv2 * v;
        float2 guard = float2(uv_error) + edge * (abs(uv1 - uv0) + abs(uv2 - uv0));
        float2 size_ = float2(float(width), float(height));
        float2 bias_ = float2(select(0.5f, 0.0f, nearest));
        float2 low = (place - guard) * size_ - bias_;
        float2 high = (place + guard) * size_ - bias_;
        if (!((((((abs(low.x) <= 8000000.0f) && (abs(low.y) <= 8000000.0f)) && (abs(high.x) <= 8000000.0f)) && (abs(high.y) <= 8000000.0f)) && (low.x <= high.x)) && (low.y <= high.y))) {
            return covers(0);
        }
        float2 cell = floor(low);
        float2 last = floor(high);
        bool around = (flags & 2u) != 0u;
        bool along = (flags & 4u) != 0u;
        int n = int(width);
        int m = int(height);
        if ((flags & 16u) != 0u) {
            if ((last.x - cell.x > 1.0f) || (last.y - cell.y > 1.0f)) {
                return covers(1);
            }
            span = float2(1.0f, 0.0f);
            for (int y = int(cell.y), y_end1 = (int(last.y) + 1); y < y_end1; y++) {
                for (int x = int(cell.x), x_end2 = (int(last.x) + 1); x < x_end2; x++) {
                    float2 q = alpha_of_buf0(texels, (first + (uint(wrapped(y, m, along)) * width)) + uint(wrapped(x, n, around)));
                    if (q.x < 0.0f) {
                        return covers(0);
                    }
                    span = float2(min(span.x, q.x), max(span.y, q.y));
                }
            }
        } else {
            if ((cell.x != last.x) || (cell.y != last.y)) {
                return covers(1);
            }
            uint x0 = uint(wrapped(int(cell.x), n, around));
            uint y0 = uint(wrapped(int(cell.y), m, along));
            span = alpha_of_buf0(texels, (first + (y0 * width)) + x0);
            if (span.x < 0.0f) {
                return covers(0);
            }
            if (!nearest) {
                uint x1 = uint(wrapped(int(cell.x) + 1, n, around));
                uint y1 = uint(wrapped(int(cell.y) + 1, m, along));
                float2 b = alpha_of_buf0(texels, (first + (y0 * width)) + x1);
                float2 d = alpha_of_buf0(texels, (first + (y1 * width)) + x0);
                float2 e = alpha_of_buf0(texels, (first + (y1 * width)) + x1);
                if (((b.x < 0.0f) || (d.x < 0.0f)) || (e.x < 0.0f)) {
                    return covers(0);
                }
                float2 f = clamp(low - cell, float2(0.0f), float2(1.0f));
                float2 g = clamp(high - cell, float2(0.0f), float2(1.0f));
                float2 p = between(span, b, d, e, f.x, f.y);
                float2 q = between(span, b, d, e, g.x, f.y);
                float2 r = between(span, b, d, e, f.x, g.y);
                float2 s = between(span, b, d, e, g.x, g.y);
                span = float2(min(min(p.x, q.x), min(r.x, s.x)), max(max(p.y, q.y), max(r.y, s.y)));
            }
        }
    }
    float own = a0 * w + a1 * u + a2 * v;
    float own_guard = edge * (abs(a1 - a0) + abs(a2 - a0));
    float low = max(0.0f, span.x * clamp(own - own_guard, 0.0f, 1.0f) - error);
    float high = min(1.0f, span.y * clamp(own + own_guard, 0.0f, 1.0f) + error);
    if (!(((low >= 0.0f) && (low <= high)) && (high <= 1.0f))) {
        return covers(0);
    }
    return Cover{2, sheet, low, high, cut};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Evidence look_buf2(const device S1_Triangle* triangles, const device S1_Node* nodes, const device S1_Cutout* cutouts, const device uint* texels, Params params, float4 ray_from, float4 ray_way) {
    float start = ray_way.w;
    float end = ray_from.w;
    float error = params.settings.x;
    float edge = params.settings.z;
    float3 world_from = ray_from.xyz - params.origin.xyz;
    float3 world_way = ray_way.xyz;
    float3 from = world_from;
    float3 way = world_way;
    float way_length = float(1.0f);
    float plane_error = error;
    uint stack[64];
    for (int i_3 = 0; i_3 < 64; i_3++) { stack[i_3] = uint(0); }
    stack[0] = params.tree.x;
    uint depth = uint(1);
    uint visits = uint(0);
    uint base = uint(0);
    bool in_copy = false;
    bool found = false;
    bool unsure = false;
    float best = end;
    float2 seen = float2(1.0f);
    float2 passed = float2(1.0f);
    int layers_ = 0;
    while (depth > 0u) {
        if (visits >= params.counts.w) {
            return unknown();
        }
        visits = visits + 1u;
        depth = depth - 1u;
        uint id = stack[depth];
        if (id >= params.counts.z) {
            return unknown();
        }
        S1_Node node = nodes[id];
        if (!right_box(node)) {
            return unknown();
        }
        float low = start;
        float high = end;
        bool meets = true;
        for (int k = 0, k_end4 = 3; k < k_end4; k++) {
            float a = node.low[k] - params.origin.w;
            float b = node.high[k] + params.origin.w;
            if (way[k] == 0.0f) {
                if ((from[k] < a) || (from[k] > b)) {
                    meets = false;
                }
            } else {
                float x = (a - from[k]) / way[k];
                float y = (b - from[k]) / way[k];
                if (!(finite(x) && finite(y))) {
                    return unknown();
                }
                low = max(low, min(x, y));
                high = min(high, max(x, y));
            }
        }
        if ((!meets) || (low > high)) {
            continue;
        }
        uint first = node.links.x;
        uint count = node.links.y;
        if (count == 0u) {
            if ((((depth > 62u) || (node.links.z >= params.counts.z)) || (node.links.w >= params.counts.z)) || (node.links.z == node.links.w)) {
                return unknown();
            }
            stack[depth] = node.links.z;
            stack[depth + 1u] = node.links.w;
            depth = depth + 2u;
            continue;
        }
        if (((count > 8u) || (first >= params.counts.y)) || (count > (params.counts.y - first))) {
            return unknown();
        }
        for (uint j = first, j_end5 = (first + count); j < j_end5; j++) {
            S1_Triangle t = triangles[j];
            if (params.tree.w >= 3u) {
                if ((t.a.w != 1.0f) || (t.b.w != 1.0f)) {
                    return unknown();
                }
            }
            float3 a = t.b.xyz - t.a.xyz;
            float3 b = t.c.xyz - t.a.xyz;
            float3 h = cross(way, b);
            float3 normal = cross(a, b);
            float area = length(normal);
            float det = dot(a, h);
            if (!(((area > 0.0f) && finite(area)) && finite(det))) {
                return unknown();
            }
            float3 s = from - t.a.xyz;
            if (abs(det) <= params.settings.w * area * way_length) {
                float p0 = dot(s + way * start, normal) / area;
                float p1 = dot(s + way * end, normal) / area;
                if (!(finite(p0) && finite(p1))) {
                    return unknown();
                }
                if (((p0 <= plane_error) && (p1 >= (-plane_error))) || ((p1 <= plane_error) && (p0 >= (-plane_error)))) {
                    unsure = true;
                }
                continue;
            }
            float3 q = cross(s, a);
            float u = dot(s, h) / det;
            float v = dot(way, q) / det;
            float hit = dot(b, q) / det;
            if (!((finite(u) && finite(v)) && finite(hit))) {
                return unknown();
            }
            float w = 1.0f - u - v;
            if (((((u < (-edge)) || (v < (-edge))) || (w < (-edge))) || (hit < start - error)) || (hit > end + error)) {
                continue;
            }
            if (((((u <= edge) || (v <= edge)) || (w <= edge)) || (hit < start + error)) || (hit > end - error)) {
                unsure = true;
                continue;
            }
            {
                if (t.c.w != 1.0f) {
                    if (!(((t.c.w <= (-1.0f)) && (t.c.w >= (-4000000.0f))) && (floor(t.c.w) == t.c.w))) {
                        return unknown();
                    }
                    uint which = uint((-t.c.w) - 1.0f);
                    if (which >= params.counts.y) {
                        return unknown();
                    }
                    Cover c = cover_buf1(cutouts, texels, which, params.tree.z, w, u, v, edge);
                    if (c.state == 0) {
                        return unknown();
                    }
                    if (c.state == 1) {
                        unsure = true;
                        continue;
                    }
                    {
                        if (c.sheet) {
                            layers_ += 1;
                            if (layers_ > 32) {
                                return unknown();
                            }
                            float2 f = faded(clamp((hit - error) / end, 0.0f, 1.0f), clamp((hit + error) / end, 0.0f, 1.0f), 1.0f);
                            seen = wider(seen, float2(1.0f - c.high * (1.0f - f.x), 1.0f - c.low * (1.0f - f.y)));
                            passed = wider(passed, float2(1.0f - c.high, 1.0f - c.low));
                            continue;
                        }
                    }
                    if (c.high < c.cut) {
                        continue;
                    }
                    if (c.low < c.cut) {
                        unsure = true;
                        continue;
                    }
                }
            }
            if ((!found) || (hit < best)) {
                best = hit;
                found = true;
            }
        }
    }
    if (unsure) {
        return unknown();
    }
    {
        if (found) {
            seen = wider(seen, faded(max(start, best - error), min(end, best + error), end));
            passed = float2(0.0f);
        }
        float widest = params.through.x;
        if (!((((((((widest >= 0.0f) && (widest <= 1.0f)) && (seen.x >= 0.0f)) && (seen.x <= seen.y)) && (seen.y <= 1.0f)) && (passed.x >= 0.0f)) && (passed.x <= passed.y)) && (passed.y <= 1.0f))) {
            return unknown();
        }
        if (!((seen.y - seen.x <= widest) && (passed.y - passed.x <= widest))) {
            return unknown();
        }
        return S1_Evidence{float4((seen.x + seen.y) * 0.5f, seen, (passed.x + passed.y) * 0.5f), uint4(1u, 2u, 1u, 0u)};
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool right_kind(uint kind) {
    {
        if ((kind != 8u) && (kind != 9u)) {
            return false;
        }
    }
    bool copies = ((kind == 5u) || (kind == 7u)) || (kind == 9u);
    {
        return copies;
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Evidence look_buf2(const device S1_Triangle* triangles, const device S1_Node* nodes, const device S1_Place* places, const device S1_Cutout* cutouts, const device uint* texels, Params params, float4 ray_from, float4 ray_way) {
    float start = ray_way.w;
    float end = ray_from.w;
    float error = params.settings.x;
    float edge = params.settings.z;
    float3 world_from = ray_from.xyz - params.origin.xyz;
    float3 world_way = ray_way.xyz;
    float3 from = world_from;
    float3 way = world_way;
    float way_length = float(1.0f);
    float plane_error = error;
    uint stack[64];
    for (int i_3 = 0; i_3 < 64; i_3++) { stack[i_3] = uint(0); }
    stack[0] = params.tree.x;
    uint depth = uint(1);
    uint visits = uint(0);
    uint base = uint(0);
    bool in_copy = false;
    bool found = false;
    bool unsure = false;
    float best = end;
    float2 seen = float2(1.0f);
    float2 passed = float2(1.0f);
    int layers_ = 0;
    while (depth > 0u) {
        {
            if (in_copy && (depth == base)) {
                in_copy = false;
                from = world_from;
                way = world_way;
                way_length = 1.0f;
                plane_error = error;
            }
        }
        if (visits >= params.counts.w) {
            return unknown();
        }
        visits = visits + 1u;
        depth = depth - 1u;
        uint id = stack[depth];
        if (id >= params.counts.z) {
            return unknown();
        }
        S1_Node node = nodes[id];
        if (!right_box(node)) {
            return unknown();
        }
        float low = start;
        float high = end;
        bool meets = true;
        for (int k = 0, k_end4 = 3; k < k_end4; k++) {
            float a = node.low[k] - params.origin.w;
            float b = node.high[k] + params.origin.w;
            if (way[k] == 0.0f) {
                if ((from[k] < a) || (from[k] > b)) {
                    meets = false;
                }
            } else {
                float x = (a - from[k]) / way[k];
                float y = (b - from[k]) / way[k];
                if (!(finite(x) && finite(y))) {
                    return unknown();
                }
                low = max(low, min(x, y));
                high = min(high, max(x, y));
            }
        }
        if ((!meets) || (low > high)) {
            continue;
        }
        uint first = node.links.x;
        uint count = node.links.y;
        {
            if (is_copy(node)) {
                if ((((in_copy || (first >= params.tree.y)) || (node.links.z >= params.counts.z)) || (node.links.z == id)) || (depth >= 64u)) {
                    return unknown();
                }
                S1_Place place = places[first];
                if (!(((place.facts.y == 1.0f) && (place.facts.x >= 1.0f)) && (place.facts.x <= 129.0f))) {
                    return unknown();
                }
                from = float3(dot(place.x.xyz, world_from) + place.x.w, dot(place.y.xyz, world_from) + place.y.w, dot(place.z.xyz, world_from) + place.z.w);
                way = float3(dot(place.x.xyz, world_way), dot(place.y.xyz, world_way), dot(place.z.xyz, world_way));
                way_length = length(way);
                plane_error = error * place.facts.x;
                if (!((((within(from, 1000000.0f) && (way_length >= 1.0f / 129.0f)) && (way_length <= 129.0f)) && (plane_error >= 0.0f)) && (plane_error <= 1000000.0f))) {
                    return unknown();
                }
                in_copy = true;
                base = depth;
                stack[depth] = node.links.z;
                depth = depth + 1u;
                continue;
            }
        }
        if (count == 0u) {
            if ((((depth > 62u) || (node.links.z >= params.counts.z)) || (node.links.w >= params.counts.z)) || (node.links.z == node.links.w)) {
                return unknown();
            }
            stack[depth] = node.links.z;
            stack[depth + 1u] = node.links.w;
            depth = depth + 2u;
            continue;
        }
        if (((count > 8u) || (first >= params.counts.y)) || (count > (params.counts.y - first))) {
            return unknown();
        }
        {
            if (!in_copy) {
                return unknown();
            }
        }
        for (uint j = first, j_end5 = (first + count); j < j_end5; j++) {
            S1_Triangle t = triangles[j];
            if (params.tree.w >= 3u) {
                if ((t.a.w != 1.0f) || (t.b.w != 1.0f)) {
                    return unknown();
                }
            }
            float3 a = t.b.xyz - t.a.xyz;
            float3 b = t.c.xyz - t.a.xyz;
            float3 h = cross(way, b);
            float3 normal = cross(a, b);
            float area = length(normal);
            float det = dot(a, h);
            if (!(((area > 0.0f) && finite(area)) && finite(det))) {
                return unknown();
            }
            float3 s = from - t.a.xyz;
            if (abs(det) <= params.settings.w * area * way_length) {
                float p0 = dot(s + way * start, normal) / area;
                float p1 = dot(s + way * end, normal) / area;
                if (!(finite(p0) && finite(p1))) {
                    return unknown();
                }
                if (((p0 <= plane_error) && (p1 >= (-plane_error))) || ((p1 <= plane_error) && (p0 >= (-plane_error)))) {
                    unsure = true;
                }
                continue;
            }
            float3 q = cross(s, a);
            float u = dot(s, h) / det;
            float v = dot(way, q) / det;
            float hit = dot(b, q) / det;
            if (!((finite(u) && finite(v)) && finite(hit))) {
                return unknown();
            }
            float w = 1.0f - u - v;
            if (((((u < (-edge)) || (v < (-edge))) || (w < (-edge))) || (hit < start - error)) || (hit > end + error)) {
                continue;
            }
            if (((((u <= edge) || (v <= edge)) || (w <= edge)) || (hit < start + error)) || (hit > end - error)) {
                unsure = true;
                continue;
            }
            {
                if (t.c.w != 1.0f) {
                    if (!(((t.c.w <= (-1.0f)) && (t.c.w >= (-4000000.0f))) && (floor(t.c.w) == t.c.w))) {
                        return unknown();
                    }
                    uint which = uint((-t.c.w) - 1.0f);
                    if (which >= params.counts.y) {
                        return unknown();
                    }
                    Cover c = cover_buf1(cutouts, texels, which, params.tree.z, w, u, v, edge);
                    if (c.state == 0) {
                        return unknown();
                    }
                    if (c.state == 1) {
                        unsure = true;
                        continue;
                    }
                    {
                        if (c.sheet) {
                            layers_ += 1;
                            if (layers_ > 32) {
                                return unknown();
                            }
                            float2 f = faded(clamp((hit - error) / end, 0.0f, 1.0f), clamp((hit + error) / end, 0.0f, 1.0f), 1.0f);
                            seen = wider(seen, float2(1.0f - c.high * (1.0f - f.x), 1.0f - c.low * (1.0f - f.y)));
                            passed = wider(passed, float2(1.0f - c.high, 1.0f - c.low));
                            continue;
                        }
                    }
                    if (c.high < c.cut) {
                        continue;
                    }
                    if (c.low < c.cut) {
                        unsure = true;
                        continue;
                    }
                }
            }
            if ((!found) || (hit < best)) {
                best = hit;
                found = true;
            }
        }
    }
    if (unsure) {
        return unknown();
    }
    {
        if (found) {
            seen = wider(seen, faded(max(start, best - error), min(end, best + error), end));
            passed = float2(0.0f);
        }
        float widest = params.through.x;
        if (!((((((((widest >= 0.0f) && (widest <= 1.0f)) && (seen.x >= 0.0f)) && (seen.x <= seen.y)) && (seen.y <= 1.0f)) && (passed.x >= 0.0f)) && (passed.x <= passed.y)) && (passed.y <= 1.0f))) {
            return unknown();
        }
        if (!((seen.y - seen.x <= widest) && (passed.y - passed.x <= widest))) {
            return unknown();
        }
        return S1_Evidence{float4((seen.x + seen.y) * 0.5f, seen, (passed.x + passed.y) * 0.5f), uint4(1u, 2u, 1u, 0u)};
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Triangle* triangles [[buffer(0)]], const device S1_Node* nodes [[buffer(1)]], const device S1_Ray* rays [[buffer(2)]], device S1_Evidence* results [[buffer(3)]], const device S1_Place* places [[buffer(4)]], const device S1_Ray* short_rays [[buffer(5)]], const device S1_Evidence* short_results [[buffer(6)]], device uint* decisions [[buffer(7)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    results[i] = unknown();
    {
        decisions[i] = 0u;
    }
    if (!right_kind(params.tree.w)) {
        return;
    }
    float4 from = rays[i].from;
    float4 way = rays[i].way;
    float long_ = length(way.xyz);
    if (!((((((long_ > 0.999f) && (long_ < 1.001f)) && (way.w >= 0.0f)) && (from.w > way.w)) && (from.w <= 1000000.0f)) && within(from.xyz - params.origin.xyz, 1000000.0f))) {
        return;
    }
    {
        S1_Ray other = short_rays[i];
        S1_Evidence answer = short_results[i];
        float hit = answer.distance_.x;
        float cut = other.from.w;
        bool same = ((((((other.way.x == way.x) && (other.way.y == way.y)) && (other.way.z == way.z)) && (other.way.w == way.w)) && (other.from.x == from.x)) && (other.from.y == from.y)) && (other.from.z == from.z);
        bool tried = (same && (cut > way.w)) && (cut < from.w);
        decisions[i] = uint(select(1, 3, tried));
        if ((((((tried && (answer.validity.x == 1u)) && (answer.validity.y == 1u)) && (answer.validity.z == 1u)) && (answer.validity.w == 0u)) && (hit > way.w)) && (cut - hit > 2.0f * params.settings.x + 1e-5f * max(1.0f, abs(hit)))) {
            decisions[i] = 2u;
            results[i] = answer;
            return;
        }
    }
    results[i] = look_buf0(triangles, nodes, places, params, from, way);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Evidence {
    vec4 distance_;
    uvec4 validity;
};
struct S1_Node {
    vec4 low;
    vec4 high;
    uvec4 links;
};
struct S1_Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
};
struct Params {
    uvec4 counts;
    vec4 origin;
    vec4 settings;
    uvec4 tree;
    vec4 through;
};
struct S1_Ray {
    vec4 from;
    vec4 way;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Triangle b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { S1_Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { S1_Ray b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { S1_Evidence b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Evidence unknown() {
    return S1_Evidence(vec4(0.0), uvec4(0u));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool right_kind(uint kind) {
    {
        {
            if ((kind >= 6u)) {
                return false;
            }
        }
    }
    bool copies = (((kind == 5u) || (kind == 7u)) || (kind == 9u));
    return !(copies);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool within(vec3 v, float limit) {
    return (((abs(v.x) <= limit) && (abs(v.y) <= limit)) && (abs(v.z) <= limit));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool finite(float x) {
    return ((floatBitsToUint(x) & 2147483647u) <= 2139095039u);
}

)"),
NEMI_COMPUTE_GLSL((R"(S1_Evidence look_buf0_(Params params, vec4 ray_from, vec4 ray_way) {
    vec3 from = vec3(0.0);
    vec3 way = vec3(0.0);
    float way_length = 1.0;
    float plane_error = 0.0;
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    uint depth = 1u;
    uint visits = 0u;
    uint base = 0u;
    bool in_copy = false;
    bool found = false;
    bool unsure = false;
    float best = 0.0;
    vec2 seen = vec2(1.0);
    vec2 passed = vec2(1.0);
    int layers = 0;
    bool local_1 = false;
    bool local_2 = false;
    float low = 0.0;
    float high = 0.0;
    bool meets = false;
    int k = 0;
    bool local_3 = false;
    bool local_4 = false;
    uint j = 0u;
    bool local_5 = false;
    bool local_6 = false;
    bool local_7 = false;
    bool local_8 = false;
    bool local_9 = false;
    float start = ray_way.w;
    float end = ray_from.w;
    float error = params.settings.x;
    float edge = params.settings.z;
    vec3 world_from = (ray_from.xyz - params.origin.xyz);
    vec3 world_way = ray_way.xyz;
    from = world_from;
    way = world_way;
    plane_error = error;
    stack[0] = params.tree.x;
    best = end;
    while(true) {
        uint _e104 = depth;
        if ((_e104 > 0u)) {
        } else {
            break;
        }
        {
            uint _e108 = visits;
            if ((_e108 >= params.counts.w)) {
                S1_Evidence _e112 = unknown();
                return _e112;
            }
            uint _e113 = visits;
            visits = (_e113 + 1u);
            uint _e116 = depth;
            depth = (_e116 - 1u);
            uint _e119 = depth;
            uint id_1 = stack[_e119];
            if ((id_1 >= params.counts.z)) {
                S1_Evidence _e125 = unknown();
                return _e125;
            }
            S1_Node n_3_ = b_nodes[id_1];
            if ((((n_3_.low.x <= n_3_.high.x) && (n_3_.low.y <= n_3_.high.y)) && (n_3_.low.z <= n_3_.high.z))) {
                bool _e151 = within(n_3_.low.xyz, 1000001.0);
                local_1 = _e151;
            } else {
                local_1 = false;
            }
            bool _e153 = local_1;
            if (_e153) {
                bool _e159 = within(n_3_.high.xyz, 1000001.0);
                local_2 = _e159;
            } else {
                local_2 = false;
            }
            bool _e161 = local_2;
            if (!(_e161)) {
                S1_Evidence _e163 = unknown();
                return _e163;
            }
            low = start;
            high = end;
            meets = true;
            k = 0;
            bool loop_init = true;
            while(true) {
                if (!loop_init) {
                    int _e235 = k;
                    k = (_e235 + 1);
                }
                loop_init = false;
                int _e171 = k;
                if ((_e171 < 3)) {
                } else {
                    break;
                }
                {
                    int _e174 = k;
                    float a = (n_3_.low[_e174] - params.origin.w);
                    int _e180 = k;
                    float b = (n_3_.high[_e180] + params.origin.w);
                    int _e185 = k;
                    float _e187 = way[_e185];
                    if ((_e187 == 0.0)) {
                        int _e190 = k;
                        float _e192 = from[_e190];
                        if (!((_e192 < a))) {
                            int _e197 = k;
                            float _e199 = from[_e197];
                            local_3 = (_e199 > b);
                        } else {
                            local_3 = true;
                        }
                        bool _e202 = local_3;
                        if (_e202) {
                            meets = false;
                        }
                    } else {
                        int _e204 = k;
                        float _e206 = from[_e204];
                        int _e208 = k;
                        float _e210 = way[_e208];
                        float x_1 = ((a - _e206) / _e210);
                        int _e212 = k;
                        float _e214 = from[_e212];
                        int _e216 = k;
                        float _e218 = way[_e216];
                        float y = ((b - _e214) / _e218);
                        bool _e220 = finite(x_1);
                        if (_e220) {
                            bool _e223 = finite(y);
                            local_4 = _e223;
                        } else {
                            local_4 = false;
                        }
                        bool _e225 = local_4;
                        if (!(_e225)) {
                            S1_Evidence _e227 = unknown();
                            return _e227;
                        }
                        float _e228 = low;
                        low = max(_e228, min(x_1, y));
                        float _e231 = high;
                        high = min(_e231, max(x_1, y));
                    }
                }
            }
            bool _e237 = meets;
            float _e239 = low;
            float _e240 = high;
            if ((!(_e237) || (_e239 > _e240))) {
                continue;
            }
            uint first = n_3_.links.x;
            uint count = n_3_.links.y;
            if ((count == 0u)) {
                uint _e250 = depth;
                if (((((_e250 > 62u) || (n_3_.links.z >= params.counts.z)) || (n_3_.links.w >= params.counts.z)) || (n_3_.links.z == n_3_.links.w))) {
                    S1_Evidence _e271 = unknown();
                    return _e271;
                }
                uint _e272 = depth;
                stack[_e272] = n_3_.links.z;
                uint _e276 = depth;
                stack[(_e276 + 1u)] = n_3_.links.w;
                uint _e282 = depth;
                depth = (_e282 + 2u);
                continue;
            }
            if ((((count > 8u) || (first >= params.counts.y)) || (count > (params.counts.y - first)))) {
                S1_Evidence _e296 = unknown();
                return _e296;
            }
            uint j_end5_ = (first + count);
            j = first;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    uint _e455 = j;
                    j = (_e455 + 1u);
                }
                loop_init_1 = false;
                uint _e300 = j;
                if ((_e300 < j_end5_)) {
                } else {
                    break;
                }
                {
                    uint _e303 = j;
                    S1_Triangle t = b_triangles[_e303];
                    if ((params.tree.w >= 3u)) {
                        if (((t.a.w != 1.0) || (t.b.w != 1.0))) {
                            S1_Evidence _e319 = unknown();
                            return _e319;
                        }
                        {
                            if ((t.c.w != 1.0)) {
                                S1_Evidence _e324 = unknown();
                                return _e324;
                            }
                        }
                    }
                    vec3 a_1 = (t.b.xyz - t.a.xyz);
                    vec3 b_1 = (t.c.xyz - t.a.xyz);
                    vec3 _e335 = way;
                    vec3 h = cross(_e335, b_1);
                    vec3 normal = cross(a_1, b_1);
                    float area = length(normal);
                    float det = dot(a_1, h);
                    if ((area > 0.0)) {
                        bool _e344 = finite(area);
                        local_5 = _e344;
                    } else {
                        local_5 = false;
                    }
                    bool _e346 = local_5;
                    if (_e346) {
                        bool _e349 = finite(det);
                        local_6 = _e349;
                    } else {
                        local_6 = false;
                    }
                    bool _e351 = local_6;
                    if (!(_e351)) {
                        S1_Evidence _e353 = unknown();
                        return _e353;
                    }
                    vec3 _e354 = from;
                    vec3 s = (_e354 - t.a.xyz);
                    float _e362 = way_length;
                    if ((abs(det) <= ((params.settings.w * area) * _e362))) {
                        vec3 _e365 = way;
                        float p0_ = (dot((s + (_e365 * start)), normal) / area);
                        vec3 _e370 = way;
                        float p1_ = (dot((s + (_e370 * end)), normal) / area);
                        bool _e375 = finite(p0_);
                        if (_e375) {
                            bool _e378 = finite(p1_);
                            local_7 = _e378;
                        } else {
                            local_7 = false;
                        }
                        bool _e380 = local_7;
                        if (!(_e380)) {
                            S1_Evidence _e382 = unknown();
                            return _e382;
                        }
                        float _e383 = plane_error;
                        float _e385 = plane_error;
                        float _e389 = plane_error;
                        float _e391 = plane_error;
                        if ((((p0_ <= _e383) && (p1_ >= -(_e385))) || ((p1_ <= _e389) && (p0_ >= -(_e391))))) {
                            unsure = true;
                        }
                        continue;
                    }
                    vec3 q = cross(s, a_1);
                    float u = (dot(s, h) / det);
                    vec3 _e400 = way;
                    float v_1 = (dot(_e400, q) / det);
                    float hit = (dot(b_1, q) / det);
                    bool _e405 = finite(u);
                    if (_e405) {
                        bool _e408 = finite(v_1);
                        local_8 = _e408;
                    } else {
                        local_8 = false;
                    }
                    bool _e410 = local_8;
                    if (_e410) {
                        bool _e413 = finite(hit);
                        local_9 = _e413;
                    } else {
                        local_9 = false;
                    }
                    bool _e415 = local_9;
                    if (!(_e415)) {
                        S1_Evidence _e417 = unknown();
                        return _e417;
                    }
                    float w = ((1.0 - u) - v_1);
                    if ((((((u < -(edge)) || (v_1 < -(edge))) || (w < -(edge))) || (hit < (start - error))) || (hit > (end + error)))) {
                        continue;
                    }
                    if ((((((u <= edge) || (v_1 <= edge)) || (w <= edge)) || (hit < (start + error))) || (hit > (end - error)))) {
                        unsure = true;
                        continue;
                    }
                    bool _e448 = found;
                    float _e450 = best;
                    if ((!(_e448) || (hit < _e450))) {
                        best = hit;
                        found = true;
                    }
                }
            }
        }
    }
    bool _e457 = unsure;
    if (_e457) {
        S1_Evidence _e458 = unknown();
        return _e458;
    }
    bool _e460 = found;
    if (!(_e460)) {
        return S1_Evidence(vec4(0.0), uvec4(1u, 0u, 0u, 0u));
    }
    float _e470 = best;
    float near = max(start, (_e470 - error));
    float _e473 = best;
    float far = min(end, (_e473 + error));
    if (!(((far - near) <= params.settings.y))) {
        S1_Evidence _e481 = unknown();
        return _e481;
    }
)"
R"(    return S1_Evidence(vec4((near + ((far - near) * 0.5)), 0.0, 0.0, 0.0), uvec4(1u, 1u, 1u, 0u));
}

)")),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    bool local = false;
    Params params_1 = b_params;
    uint i = id.x;
    if ((i >= params_1.counts.x)) {
        return;
    }
    S1_Evidence _e9 = unknown();
    b_results[i] = _e9;
    bool _e13 = right_kind(params_1.tree.w);
    if (!(_e13)) {
        return;
    }
    vec4 from_1 = b_rays[i].from;
    vec4 way_1 = b_rays[i].way;
    float long_ = length(way_1.xyz);
    if ((((((long_ > 0.999) && (long_ < 1.001)) && (way_1.w >= 0.0)) && (from_1.w > way_1.w)) && (from_1.w <= 1000000.0))) {
        bool _e49 = within((from_1.xyz - params_1.origin.xyz), 1000000.0);
        local = _e49;
    } else {
        local = false;
    }
    bool _e51 = local;
    if (!(_e51)) {
        return;
    }
    S1_Evidence _e56 = look_buf0_(params_1, from_1, way_1);
    b_results[i] = _e56;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Evidence {
    vec4 distance_;
    uvec4 validity;
};
struct S1_Node {
    vec4 low;
    vec4 high;
    uvec4 links;
};
struct S1_Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
};
struct S1_Place {
    vec4 x;
    vec4 y;
    vec4 z;
    vec4 facts;
};
struct Params {
    uvec4 counts;
    vec4 origin;
    vec4 settings;
    uvec4 tree;
    vec4 through;
};
struct S1_Ray {
    vec4 from;
    vec4 way;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Triangle b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) readonly buffer Block4 { S1_Place b_places[]; };

)"),
NEMI_COMPUTE_GLSL(R"(bool right_kind(uint kind) {
    {
        {
            if ((kind >= 6u)) {
                return false;
            }
        }
    }
    bool copies = (((kind == 5u) || (kind == 7u)) || (kind == 9u));
    {
        return copies;
    }
}

)"),
NEMI_COMPUTE_GLSL((R"(S1_Evidence look_buf0_(Params params, vec4 ray_from, vec4 ray_way) {
    vec3 from = vec3(0.0);
    vec3 way = vec3(0.0);
    float way_length = 1.0;
    float plane_error = 0.0;
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    uint depth = 1u;
    uint visits = 0u;
    uint base = 0u;
    bool in_copy = false;
    bool found = false;
    bool unsure = false;
    float best = 0.0;
    vec2 seen = vec2(1.0);
    vec2 passed = vec2(1.0);
    int layers = 0;
    bool local_1 = false;
    bool local_2 = false;
    float low = 0.0;
    float high = 0.0;
    bool meets = false;
    int k = 0;
    bool local_3 = false;
    bool local_4 = false;
    uint j = 0u;
    bool local_5 = false;
    bool local_6 = false;
    bool local_7 = false;
    bool local_8 = false;
    bool local_9 = false;
    float start = ray_way.w;
    float end = ray_from.w;
    float error = params.settings.x;
    float edge = params.settings.z;
    vec3 world_from = (ray_from.xyz - params.origin.xyz);
    vec3 world_way = ray_way.xyz;
    from = world_from;
    way = world_way;
    plane_error = error;
    stack[0] = params.tree.x;
    best = end;
    while(true) {
        uint _e106 = depth;
        if ((_e106 > 0u)) {
        } else {
            break;
        }
        {
            {
                bool _e109 = in_copy;
                uint _e110 = depth;
                uint _e111 = base;
                if ((_e109 && (_e110 == _e111))) {
                    in_copy = false;
                    from = world_from;
                    way = world_way;
                    way_length = 1.0;
                    plane_error = error;
                }
            }
            uint _e116 = visits;
            if ((_e116 >= params.counts.w)) {
                S1_Evidence _e120 = unknown();
                return _e120;
            }
            uint _e121 = visits;
            visits = (_e121 + 1u);
            uint _e124 = depth;
            depth = (_e124 - 1u);
            uint _e127 = depth;
            uint id_1 = stack[_e127];
            if ((id_1 >= params.counts.z)) {
                S1_Evidence _e133 = unknown();
                return _e133;
            }
            S1_Node n_5_ = b_nodes[id_1];
            if ((((n_5_.low.x <= n_5_.high.x) && (n_5_.low.y <= n_5_.high.y)) && (n_5_.low.z <= n_5_.high.z))) {
                bool _e159 = within(n_5_.low.xyz, 1000001.0);
                local_1 = _e159;
            } else {
                local_1 = false;
            }
            bool _e161 = local_1;
            if (_e161) {
                bool _e167 = within(n_5_.high.xyz, 1000001.0);
                local_2 = _e167;
            } else {
                local_2 = false;
            }
            bool _e169 = local_2;
            if (!(_e169)) {
                S1_Evidence _e171 = unknown();
                return _e171;
            }
            low = start;
            high = end;
            meets = true;
            k = 0;
            bool loop_init = true;
            while(true) {
                if (!loop_init) {
                    int _e243 = k;
                    k = (_e243 + 1);
                }
                loop_init = false;
                int _e179 = k;
                if ((_e179 < 3)) {
                } else {
                    break;
                }
                {
                    int _e182 = k;
                    float a = (n_5_.low[_e182] - params.origin.w);
                    int _e188 = k;
                    float b = (n_5_.high[_e188] + params.origin.w);
                    int _e193 = k;
                    float _e195 = way[_e193];
                    if ((_e195 == 0.0)) {
                        int _e198 = k;
                        float _e200 = from[_e198];
                        if (!((_e200 < a))) {
                            int _e205 = k;
                            float _e207 = from[_e205];
                            local_3 = (_e207 > b);
                        } else {
                            local_3 = true;
                        }
                        bool _e210 = local_3;
                        if (_e210) {
                            meets = false;
                        }
                    } else {
                        int _e212 = k;
                        float _e214 = from[_e212];
                        int _e216 = k;
                        float _e218 = way[_e216];
                        float x_1 = ((a - _e214) / _e218);
                        int _e220 = k;
                        float _e222 = from[_e220];
                        int _e224 = k;
                        float _e226 = way[_e224];
                        float y = ((b - _e222) / _e226);
                        bool _e228 = finite(x_1);
                        if (_e228) {
                            bool _e231 = finite(y);
                            local_4 = _e231;
                        } else {
                            local_4 = false;
                        }
                        bool _e233 = local_4;
                        if (!(_e233)) {
                            S1_Evidence _e235 = unknown();
                            return _e235;
                        }
                        float _e236 = low;
                        low = max(_e236, min(x_1, y));
                        float _e239 = high;
                        high = min(_e239, max(x_1, y));
                    }
                }
            }
            bool _e245 = meets;
            float _e247 = low;
            float _e248 = high;
            if ((!(_e245) || (_e247 > _e248))) {
                continue;
            }
            uint first = n_5_.links.x;
            uint count = n_5_.links.y;
            {
                if ((~(n_5_.links.y) == 0u)) {
                    bool _e260 = in_copy;
                    uint _e275 = depth;
                    if (((((_e260 || (first >= params.tree.y)) || (n_5_.links.z >= params.counts.z)) || (n_5_.links.z == id_1)) || (_e275 >= 64u))) {
                        S1_Evidence _e279 = unknown();
                        return _e279;
                    }
                    S1_Place place = b_places[first];
                    if (!((((place.facts.y == 1.0) && (place.facts.x >= 1.0)) && (place.facts.x <= 129.0)))) {
                        S1_Evidence _e298 = unknown();
                        return _e298;
                    }
                    from = vec3((dot(place.x.xyz, world_from) + place.x.w), (dot(place.y.xyz, world_from) + place.y.w), (dot(place.z.xyz, world_from) + place.z.w));
                    way = vec3(dot(place.x.xyz, world_way), dot(place.y.xyz, world_way), dot(place.z.xyz, world_way));
                    vec3 _e328 = way;
                    way_length = length(_e328);
                    plane_error = (error * place.facts.x);
                    vec3 _e333 = from;
                    bool _e335 = within(_e333, 1000000.0);
                    float _e336 = way_length;
                    float _e340 = way_length;
                    float _e344 = plane_error;
                    float _e348 = plane_error;
                    if (!(((((_e335 && (_e336 >= 0.007751938)) && (_e340 <= 129.0)) && (_e344 >= 0.0)) && (_e348 <= 1000000.0)))) {
                        S1_Evidence _e353 = unknown();
                        return _e353;
                    }
                    in_copy = true;
                    uint _e355 = depth;
                    base = _e355;
                    uint _e356 = depth;
                    stack[_e356] = n_5_.links.z;
                    uint _e360 = depth;
                    depth = (_e360 + 1u);
                    continue;
                }
            }
            if ((count == 0u)) {
                uint _e365 = depth;
                if (((((_e365 > 62u) || (n_5_.links.z >= params.counts.z)) || (n_5_.links.w >= params.counts.z)) || (n_5_.links.z == n_5_.links.w))) {
                    S1_Evidence _e386 = unknown();
                    return _e386;
                }
                uint _e387 = depth;
                stack[_e387] = n_5_.links.z;
                uint _e391 = depth;
                stack[(_e391 + 1u)] = n_5_.links.w;
                uint _e397 = depth;
                depth = (_e397 + 2u);
                continue;
            }
            if ((((count > 8u) || (first >= params.counts.y)) || (count > (params.counts.y - first)))) {
                S1_Evidence _e411 = unknown();
                return _e411;
            }
            {
                bool _e412 = in_copy;
                if (!(_e412)) {
                    S1_Evidence _e414 = unknown();
                    return _e414;
                }
            }
            uint j_end6_ = (first + count);
            j = first;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    uint _e572 = j;
                    j = (_e572 + 1u);
                }
                loop_init_1 = false;
                uint _e417 = j;
                if ((_e417 < j_end6_)) {
                } else {
                    break;
                }
                {
                    uint _e420 = j;
                    S1_Triangle t = b_triangles[_e420];
                    if ((params.tree.w >= 3u)) {
                        if (((t.a.w != 1.0) || (t.b.w != 1.0))) {
                            S1_Evidence _e436 = unknown();
                            return _e436;
                        }
                        {
                            if ((t.c.w != 1.0)) {
                                S1_Evidence _e441 = unknown();
                                return _e441;
                            }
                        }
                    }
                    vec3 a_1 = (t.b.xyz - t.a.xyz);
                    vec3 b_1 = (t.c.xyz - t.a.xyz);
                    vec3 _e452 = way;
                    vec3 h = cross(_e452, b_1);
                    vec3 normal = cross(a_1, b_1);
                    float area = length(normal);
                    float det = dot(a_1, h);
                    if ((area > 0.0)) {
                        bool _e461 = finite(area);
                        local_5 = _e461;
                    } else {
                        local_5 = false;
                    }
                    bool _e463 = local_5;
                    if (_e463) {
                        bool _e466 = finite(det);
                        local_6 = _e466;
                    } else {
                        local_6 = false;
                    }
                    bool _e468 = local_6;
                    if (!(_e468)) {
                        S1_Evidence _e470 = unknown();
                        return _e470;
                    }
                    vec3 _e471 = from;
                    vec3 s = (_e471 - t.a.xyz);
                    float _e479 = way_length;
                    if ((abs(det) <= ((params.settings.w * area) * _e479))) {
                        vec3 _e482 = way;
                        float p0_ = (dot((s + (_e482 * start)), normal) / area);
                        vec3 _e487 = way;
                        float p1_ = (dot((s + (_e487 * end)), normal) / area);
                        bool _e492 = finite(p0_);
                        if (_e492) {
                            bool _e495 = finite(p1_);
                            local_7 = _e495;
                        } else {
                            local_7 = false;
                        }
                        bool _e497 = local_7;
                        if (!(_e497)) {
                            S1_Evidence _e499 = unknown();
                            return _e499;
                        }
)"
R"(                        float _e500 = plane_error;
                        float _e502 = plane_error;
                        float _e506 = plane_error;
                        float _e508 = plane_error;
                        if ((((p0_ <= _e500) && (p1_ >= -(_e502))) || ((p1_ <= _e506) && (p0_ >= -(_e508))))) {
                            unsure = true;
                        }
                        continue;
                    }
                    vec3 q = cross(s, a_1);
                    float u = (dot(s, h) / det);
                    vec3 _e517 = way;
                    float v_1 = (dot(_e517, q) / det);
                    float hit = (dot(b_1, q) / det);
                    bool _e522 = finite(u);
                    if (_e522) {
                        bool _e525 = finite(v_1);
                        local_8 = _e525;
                    } else {
                        local_8 = false;
                    }
                    bool _e527 = local_8;
                    if (_e527) {
                        bool _e530 = finite(hit);
                        local_9 = _e530;
                    } else {
                        local_9 = false;
                    }
                    bool _e532 = local_9;
                    if (!(_e532)) {
                        S1_Evidence _e534 = unknown();
                        return _e534;
                    }
                    float w = ((1.0 - u) - v_1);
                    if ((((((u < -(edge)) || (v_1 < -(edge))) || (w < -(edge))) || (hit < (start - error))) || (hit > (end + error)))) {
                        continue;
                    }
                    if ((((((u <= edge) || (v_1 <= edge)) || (w <= edge)) || (hit < (start + error))) || (hit > (end - error)))) {
                        unsure = true;
                        continue;
                    }
                    bool _e565 = found;
                    float _e567 = best;
                    if ((!(_e565) || (hit < _e567))) {
                        best = hit;
                        found = true;
                    }
                }
            }
        }
    }
    bool _e574 = unsure;
    if (_e574) {
        S1_Evidence _e575 = unknown();
        return _e575;
    }
    bool _e577 = found;
    if (!(_e577)) {
        return S1_Evidence(vec4(0.0), uvec4(1u, 0u, 0u, 0u));
    }
    float _e587 = best;
    float near = max(start, (_e587 - error));
    float _e590 = best;
    float far = min(end, (_e590 + error));
    if (!(((far - near) <= params.settings.y))) {
        S1_Evidence _e598 = unknown();
        return _e598;
    }
    return S1_Evidence(vec4((near + ((far - near) * 0.5)), 0.0, 0.0, 0.0), uvec4(1u, 1u, 1u, 0u));
}

)")),
NEMI_COMPUTE_GLSL(R"(struct S1_Evidence {
    vec4 distance_;
    uvec4 validity;
};
struct S1_Node {
    vec4 low;
    vec4 high;
    uvec4 links;
};
struct Cover {
    int state;
    bool sheet;
    float low;
    float high;
    float cut;
};
struct S1_Cutout {
    vec4 uv01_;
    vec4 uv2_alpha01_;
    vec4 alpha2_cut_errors;
    uvec4 page;
};
struct S1_Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
};
struct Params {
    uvec4 counts;
    vec4 origin;
    vec4 settings;
    uvec4 tree;
    vec4 through;
};
struct S1_Ray {
    vec4 from;
    vec4 way;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Triangle b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) readonly buffer Block4 { S1_Cutout b_cutouts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) readonly buffer Block5 { uint b_texels[]; };

)"),
NEMI_COMPUTE_GLSL(R"(bool right_kind(uint kind) {
    {
        {
            if (((kind != 6u) && (kind != 7u))) {
                return false;
            }
        }
    }
    bool copies = (((kind == 5u) || (kind == 7u)) || (kind == 9u));
    return !(copies);
}

)"),
NEMI_COMPUTE_GLSL(R"(Cover covers(int state) {
    return Cover(state, false, 0.0, 0.0, 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(int wrapped(int i, int n, bool repeats) {
    if (!(repeats)) {
        return min(max(i, 0), (n - 1));
    }
    int v_2 = (i - n * (i / n));
    return ((v_2 < 0) ? (v_2 + n) : v_2);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 between(vec2 a, vec2 b, vec2 c, vec2 d, float x_1, float y) {
    return mix(mix(a, b, x_1), mix(c, d, x_1), y);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 alpha_of_buf0_(uint i_1) {
    uint bits = b_texels[i_1];
    uint low_1 = (bits & 255u);
    uint high_1 = ((bits >> 8u) & 255u);
    if ((((bits >> 16u) != 0u) || (low_1 > high_1))) {
        return vec2(-1.0);
    }
    return (vec2(float(low_1), float(high_1)) / vec2(255.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(Cover cover_buf1_(uint i_2, uint texel_count, float w, float u, float v_1, float edge) {
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    vec2 span = vec2(0.0);
    int y_1 = 0;
    int x_2 = 0;
    S1_Cutout c_1 = b_cutouts[i_2];
    uint first = c_1.page.x;
    uint width = c_1.page.y;
    uint height = c_1.page.z;
    uint flags = c_1.page.w;
    if (!((((((width == 0u) || (height == 0u)) || (width > 4096u)) || (height > 4096u)) || ((flags & 4294967264u) != 0u)))) {
        if (((flags & 16u) != 0u)) {
            local_2 = ((((flags & 1u) == 0u) || (width > 64u)) || (height > 64u));
        } else {
            local_2 = false;
        }
        bool _e53 = local_2;
        local_1 = _e53;
    } else {
        local_1 = true;
    }
    bool _e55 = local_1;
    if (_e55) {
        Cover _e57 = covers(0);
        return _e57;
    }
    if (((first >= texel_count) || ((width * height) > (texel_count - first)))) {
        Cover _e64 = covers(0);
        return _e64;
    }
    bool sheet = ((flags & 8u) != 0u);
    if ((sheet && true)) {
        Cover _e72 = covers(0);
        return _e72;
    }
    vec2 uv0_ = c_1.uv01_.xy;
    vec2 uv1_ = c_1.uv01_.zw;
    vec2 uv2_ = c_1.uv2_alpha01_.xy;
    bool _e82 = within(vec3(uv0_, uv1_.x), 1000000.0);
    if (_e82) {
        bool _e88 = within(vec3(uv1_.y, uv2_), 1000000.0);
        local_3 = _e88;
    } else {
        local_3 = false;
    }
    bool _e90 = local_3;
    if (!(_e90)) {
        Cover _e93 = covers(0);
        return _e93;
    }
    float a0_ = c_1.uv2_alpha01_.z;
    float a1_ = c_1.uv2_alpha01_.w;
    float a2_ = c_1.alpha2_cut_errors.x;
    float cut = c_1.alpha2_cut_errors.y;
    float uv_error = c_1.alpha2_cut_errors.z;
    float error = c_1.alpha2_cut_errors.w;
    if (!((((((((((a0_ >= 0.0) && (a0_ <= 1.0)) && (a1_ >= 0.0)) && (a1_ <= 1.0)) && (a2_ >= 0.0)) && (a2_ <= 1.0)) && (cut >= 0.0)) && (cut <= 1.0)) && (!(sheet) || (cut == 0.0))))) {
        Cover _e136 = covers(0);
        return _e136;
    }
    if (!(((((uv_error >= 0.0) && (uv_error <= 0.25)) && (error >= 0.0)) && (error <= 1.0)))) {
        Cover _e150 = covers(0);
        return _e150;
    }
    if (((width == 1u) && (height == 1u))) {
        vec2 _e159 = alpha_of_buf0_(first);
        span = _e159;
        float _e161 = span.x;
        if ((_e161 < 0.0)) {
            Cover _e165 = covers(0);
            return _e165;
        }
    } else {
        bool nearest = ((flags & 1u) != 0u);
        vec2 place = (((uv0_ * w) + (uv1_ * u)) + (uv2_ * v_1));
        vec2 guard = (vec2(uv_error) + (edge * (abs((uv1_ - uv0_)) + abs((uv2_ - uv0_)))));
        vec2 size = vec2(float(width), float(height));
        vec2 bias = vec2((nearest ? 0.0 : 0.5));
        vec2 low_2 = (((place - guard) * size) - bias);
        vec2 high_2 = (((place + guard) * size) - bias);
        if (!(((((((abs(low_2.x) <= 8000000.0) && (abs(low_2.y) <= 8000000.0)) && (abs(high_2.x) <= 8000000.0)) && (abs(high_2.y) <= 8000000.0)) && (low_2.x <= high_2.x)) && (low_2.y <= high_2.y)))) {
            Cover _e225 = covers(0);
            return _e225;
        }
        vec2 cell = floor(low_2);
        vec2 last = floor(high_2);
        bool around = ((flags & 2u) != 0u);
        bool along = ((flags & 4u) != 0u);
        int n_1 = int(width);
        int m = int(height);
        if (((flags & 16u) != 0u)) {
            if ((((last.x - cell.x) > 1.0) || ((last.y - cell.y) > 1.0))) {
                Cover _e254 = covers(1);
                return _e254;
            }
            span = vec2(1.0, 0.0);
            int y_end1_ = (int(last.y) + 1);
            y_1 = int(cell.y);
            bool loop_init = true;
            while(true) {
                if (!loop_init) {
                    int _e304 = y_1;
                    y_1 = (_e304 + 1);
                }
                loop_init = false;
                int _e265 = y_1;
                if ((_e265 < y_end1_)) {
                } else {
                    break;
                }
                {
                    int x_end2_ = (int(last.x) + 1);
                    x_2 = int(cell.x);
                    bool loop_init_1 = true;
                    while(true) {
                        if (!loop_init_1) {
                            int _e301 = x_2;
                            x_2 = (_e301 + 1);
                        }
                        loop_init_1 = false;
                        int _e274 = x_2;
                        if ((_e274 < x_end2_)) {
                        } else {
                            break;
                        }
                        {
                            int _e276 = y_1;
                            int _e277 = wrapped(_e276, m, along);
                            int _e281 = x_2;
                            int _e282 = wrapped(_e281, n_1, around);
                            vec2 _e285 = alpha_of_buf0_(((first + (uint(_e277) * width)) + uint(_e282)));
                            if ((_e285.x < 0.0)) {
                                Cover _e290 = covers(0);
                                return _e290;
                            }
                            float _e292 = span.x;
                            float _e296 = span.y;
                            span = vec2(min(_e292, _e285.x), max(_e296, _e285.y));
                        }
                    }
                }
            }
        } else {
            if (((cell.x != last.x) || (cell.y != last.y))) {
                Cover _e314 = covers(1);
                return _e314;
            }
            int _e317 = wrapped(int(cell.x), n_1, around);
            uint x0_ = uint(_e317);
            int _e321 = wrapped(int(cell.y), m, along);
            uint y0_ = uint(_e321);
            vec2 _e326 = alpha_of_buf0_(((first + (y0_ * width)) + x0_));
            span = _e326;
            float _e328 = span.x;
            if ((_e328 < 0.0)) {
                Cover _e332 = covers(0);
                return _e332;
            }
            if (!(nearest)) {
                int _e338 = wrapped((int(cell.x) + 1), n_1, around);
                uint x1_ = uint(_e338);
                int _e344 = wrapped((int(cell.y) + 1), m, along);
                uint y1_ = uint(_e344);
                vec2 _e349 = alpha_of_buf0_(((first + (y0_ * width)) + x1_));
                vec2 _e353 = alpha_of_buf0_(((first + (y1_ * width)) + x0_));
                vec2 _e357 = alpha_of_buf0_(((first + (y1_ * width)) + x1_));
                if ((((_e349.x < 0.0) || (_e353.x < 0.0)) || (_e357.x < 0.0))) {
                    Cover _e370 = covers(0);
                    return _e370;
                }
                vec2 f = clamp((low_2 - cell), vec2(0.0), vec2(1.0));
                vec2 g = clamp((high_2 - cell), vec2(0.0), vec2(1.0));
                vec2 _e383 = span;
                vec2 _e386 = between(_e383, _e349, _e353, _e357, f.x, f.y);
                vec2 _e387 = span;
                vec2 _e390 = between(_e387, _e349, _e353, _e357, g.x, f.y);
                vec2 _e391 = span;
                vec2 _e394 = between(_e391, _e349, _e353, _e357, f.x, g.y);
                vec2 _e395 = span;
                vec2 _e398 = between(_e395, _e349, _e353, _e357, g.x, g.y);
                span = vec2(min(min(_e386.x, _e390.x), min(_e394.x, _e398.x)), max(max(_e386.y, _e390.y), max(_e394.y, _e398.y)));
            }
        }
    }
    float own = (((a0_ * w) + (a1_ * u)) + (a2_ * v_1));
    float own_guard = (edge * (abs((a1_ - a0_)) + abs((a2_ - a0_))));
    float _e426 = span.x;
    float low_3 = max(0.0, ((_e426 * clamp((own - own_guard), 0.0, 1.0)) - error));
    float _e436 = span.y;
    float high_3 = min(1.0, ((_e436 * clamp((own + own_guard), 0.0, 1.0)) + error));
    if (!((((low_3 >= 0.0) && (low_3 <= high_3)) && (high_3 <= 1.0)))) {
        Cover _e454 = covers(0);
        return _e454;
    }
    return Cover(2, sheet, low_3, high_3, cut);
}

)"),
NEMI_COMPUTE_GLSL((R"(S1_Evidence look_buf2_(Params params, vec4 ray_from, vec4 ray_way) {
    vec3 from = vec3(0.0);
    vec3 way = vec3(0.0);
    float way_length = 1.0;
    float plane_error = 0.0;
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    uint depth = 1u;
    uint visits = 0u;
    uint base = 0u;
    bool in_copy = false;
    bool found = false;
    bool unsure = false;
    float best = 0.0;
    vec2 seen = vec2(1.0);
    vec2 passed = vec2(1.0);
    int layers = 0;
    bool local_4 = false;
    bool local_5 = false;
    float low = 0.0;
    float high = 0.0;
    bool meets = false;
    int k = 0;
    bool local_6 = false;
    bool local_7 = false;
    uint j = 0u;
    bool local_8 = false;
    bool local_9 = false;
    bool local_10 = false;
    bool local_11 = false;
    bool local_12 = false;
    float start = ray_way.w;
    float end = ray_from.w;
    float error_1 = params.settings.x;
    float edge_1 = params.settings.z;
    vec3 world_from = (ray_from.xyz - params.origin.xyz);
    vec3 world_way = ray_way.xyz;
    from = world_from;
    way = world_way;
    plane_error = error_1;
    stack[0] = params.tree.x;
    best = end;
    while(true) {
        uint _e104 = depth;
        if ((_e104 > 0u)) {
        } else {
            break;
        }
        {
            uint _e108 = visits;
            if ((_e108 >= params.counts.w)) {
                S1_Evidence _e112 = unknown();
                return _e112;
            }
            uint _e113 = visits;
            visits = (_e113 + 1u);
            uint _e116 = depth;
            depth = (_e116 - 1u);
            uint _e119 = depth;
            uint id_1 = stack[_e119];
            if ((id_1 >= params.counts.z)) {
                S1_Evidence _e125 = unknown();
                return _e125;
            }
            S1_Node n_5_ = b_nodes[id_1];
            if ((((n_5_.low.x <= n_5_.high.x) && (n_5_.low.y <= n_5_.high.y)) && (n_5_.low.z <= n_5_.high.z))) {
                bool _e151 = within(n_5_.low.xyz, 1000001.0);
                local_4 = _e151;
            } else {
                local_4 = false;
            }
            bool _e153 = local_4;
            if (_e153) {
                bool _e159 = within(n_5_.high.xyz, 1000001.0);
                local_5 = _e159;
            } else {
                local_5 = false;
            }
            bool _e161 = local_5;
            if (!(_e161)) {
                S1_Evidence _e163 = unknown();
                return _e163;
            }
            low = start;
            high = end;
            meets = true;
            k = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e235 = k;
                    k = (_e235 + 1);
                }
                loop_init_2 = false;
                int _e171 = k;
                if ((_e171 < 3)) {
                } else {
                    break;
                }
                {
                    int _e174 = k;
                    float a_1 = (n_5_.low[_e174] - params.origin.w);
                    int _e180 = k;
                    float b_1 = (n_5_.high[_e180] + params.origin.w);
                    int _e185 = k;
                    float _e187 = way[_e185];
                    if ((_e187 == 0.0)) {
                        int _e190 = k;
                        float _e192 = from[_e190];
                        if (!((_e192 < a_1))) {
                            int _e197 = k;
                            float _e199 = from[_e197];
                            local_6 = (_e199 > b_1);
                        } else {
                            local_6 = true;
                        }
                        bool _e202 = local_6;
                        if (_e202) {
                            meets = false;
                        }
                    } else {
                        int _e204 = k;
                        float _e206 = from[_e204];
                        int _e208 = k;
                        float _e210 = way[_e208];
                        float x_3 = ((a_1 - _e206) / _e210);
                        int _e212 = k;
                        float _e214 = from[_e212];
                        int _e216 = k;
                        float _e218 = way[_e216];
                        float y_2 = ((b_1 - _e214) / _e218);
                        bool _e220 = finite(x_3);
                        if (_e220) {
                            bool _e223 = finite(y_2);
                            local_7 = _e223;
                        } else {
                            local_7 = false;
                        }
                        bool _e225 = local_7;
                        if (!(_e225)) {
                            S1_Evidence _e227 = unknown();
                            return _e227;
                        }
                        float _e228 = low;
                        low = max(_e228, min(x_3, y_2));
                        float _e231 = high;
                        high = min(_e231, max(x_3, y_2));
                    }
                }
            }
            bool _e237 = meets;
            float _e239 = low;
            float _e240 = high;
            if ((!(_e237) || (_e239 > _e240))) {
                continue;
            }
            uint first_1 = n_5_.links.x;
            uint count = n_5_.links.y;
            if ((count == 0u)) {
                uint _e250 = depth;
                if (((((_e250 > 62u) || (n_5_.links.z >= params.counts.z)) || (n_5_.links.w >= params.counts.z)) || (n_5_.links.z == n_5_.links.w))) {
                    S1_Evidence _e271 = unknown();
                    return _e271;
                }
                uint _e272 = depth;
                stack[_e272] = n_5_.links.z;
                uint _e276 = depth;
                stack[(_e276 + 1u)] = n_5_.links.w;
                uint _e282 = depth;
                depth = (_e282 + 2u);
                continue;
            }
            if ((((count > 8u) || (first_1 >= params.counts.y)) || (count > (params.counts.y - first_1)))) {
                S1_Evidence _e296 = unknown();
                return _e296;
            }
            uint j_end7_ = (first_1 + count);
            j = first_1;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    uint _e501 = j;
                    j = (_e501 + 1u);
                }
                loop_init_3 = false;
                uint _e300 = j;
                if ((_e300 < j_end7_)) {
                } else {
                    break;
                }
                {
                    uint _e303 = j;
                    S1_Triangle t = b_triangles[_e303];
                    if ((params.tree.w >= 3u)) {
                        if (((t.a.w != 1.0) || (t.b.w != 1.0))) {
                            S1_Evidence _e319 = unknown();
                            return _e319;
                        }
                    }
                    vec3 a_2 = (t.b.xyz - t.a.xyz);
                    vec3 b_2 = (t.c.xyz - t.a.xyz);
                    vec3 _e331 = way;
                    vec3 h = cross(_e331, b_2);
                    vec3 normal = cross(a_2, b_2);
                    float area = length(normal);
                    float det = dot(a_2, h);
                    if ((area > 0.0)) {
                        bool _e340 = finite(area);
                        local_8 = _e340;
                    } else {
                        local_8 = false;
                    }
                    bool _e342 = local_8;
                    if (_e342) {
                        bool _e345 = finite(det);
                        local_9 = _e345;
                    } else {
                        local_9 = false;
                    }
                    bool _e347 = local_9;
                    if (!(_e347)) {
                        S1_Evidence _e349 = unknown();
                        return _e349;
                    }
                    vec3 _e350 = from;
                    vec3 s = (_e350 - t.a.xyz);
                    float _e358 = way_length;
                    if ((abs(det) <= ((params.settings.w * area) * _e358))) {
                        vec3 _e361 = way;
                        float p0_ = (dot((s + (_e361 * start)), normal) / area);
                        vec3 _e366 = way;
                        float p1_ = (dot((s + (_e366 * end)), normal) / area);
                        bool _e371 = finite(p0_);
                        if (_e371) {
                            bool _e374 = finite(p1_);
                            local_10 = _e374;
                        } else {
                            local_10 = false;
                        }
                        bool _e376 = local_10;
                        if (!(_e376)) {
                            S1_Evidence _e378 = unknown();
                            return _e378;
                        }
                        float _e379 = plane_error;
                        float _e381 = plane_error;
                        float _e385 = plane_error;
                        float _e387 = plane_error;
                        if ((((p0_ <= _e379) && (p1_ >= -(_e381))) || ((p1_ <= _e385) && (p0_ >= -(_e387))))) {
                            unsure = true;
                        }
                        continue;
                    }
                    vec3 q = cross(s, a_2);
                    float u_1 = (dot(s, h) / det);
                    vec3 _e396 = way;
                    float v_3 = (dot(_e396, q) / det);
                    float hit = (dot(b_2, q) / det);
                    bool _e401 = finite(u_1);
                    if (_e401) {
                        bool _e404 = finite(v_3);
                        local_11 = _e404;
                    } else {
                        local_11 = false;
                    }
                    bool _e406 = local_11;
                    if (_e406) {
                        bool _e409 = finite(hit);
                        local_12 = _e409;
                    } else {
                        local_12 = false;
                    }
                    bool _e411 = local_12;
                    if (!(_e411)) {
                        S1_Evidence _e413 = unknown();
                        return _e413;
                    }
                    float w_1 = ((1.0 - u_1) - v_3);
                    if ((((((u_1 < -(edge_1)) || (v_3 < -(edge_1))) || (w_1 < -(edge_1))) || (hit < (start - error_1))) || (hit > (end + error_1)))) {
                        continue;
                    }
                    if ((((((u_1 <= edge_1) || (v_3 <= edge_1)) || (w_1 <= edge_1)) || (hit < (start + error_1))) || (hit > (end - error_1)))) {
                        unsure = true;
                        continue;
                    }
                    {
                        if ((t.c.w != 1.0)) {
                            if (!((((t.c.w <= -1.0) && (t.c.w >= -4000000.0)) && (floor(t.c.w) == t.c.w)))) {
                                S1_Evidence _e464 = unknown();
                                return _e464;
                            }
                            uint which = uint((-(t.c.w) - 1.0));
                            if ((which >= params.counts.y)) {
                                S1_Evidence _e474 = unknown();
                                return _e474;
                            }
                            Cover _e477 = cover_buf1_(which, params.tree.z, w_1, u_1, v_3, edge_1);
                            if ((_e477.state == 0)) {
                                S1_Evidence _e481 = unknown();
                                return _e481;
                            }
)"
R"(                            if ((_e477.state == 1)) {
                                unsure = true;
                                continue;
                            }
                            if ((_e477.high < _e477.cut)) {
                                continue;
                            }
                            if ((_e477.low < _e477.cut)) {
                                unsure = true;
                                continue;
                            }
                        }
                    }
                    bool _e494 = found;
                    float _e496 = best;
                    if ((!(_e494) || (hit < _e496))) {
                        best = hit;
                        found = true;
                    }
                }
            }
        }
    }
    bool _e503 = unsure;
    if (_e503) {
        S1_Evidence _e504 = unknown();
        return _e504;
    }
    bool _e506 = found;
    if (!(_e506)) {
        return S1_Evidence(vec4(0.0), uvec4(1u, 0u, 0u, 0u));
    }
    float _e516 = best;
    float near = max(start, (_e516 - error_1));
    float _e519 = best;
    float far = min(end, (_e519 + error_1));
    if (!(((far - near) <= params.settings.y))) {
        S1_Evidence _e527 = unknown();
        return _e527;
    }
    return S1_Evidence(vec4((near + ((far - near) * 0.5)), 0.0, 0.0, 0.0), uvec4(1u, 1u, 1u, 0u));
}

)")),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    bool local = false;
    Params params_1 = b_params;
    uint i_3 = id.x;
    if ((i_3 >= params_1.counts.x)) {
        return;
    }
    S1_Evidence _e9 = unknown();
    b_results[i_3] = _e9;
    bool _e13 = right_kind(params_1.tree.w);
    if (!(_e13)) {
        return;
    }
    vec4 from_1 = b_rays[i_3].from;
    vec4 way_1 = b_rays[i_3].way;
    float long_ = length(way_1.xyz);
    if ((((((long_ > 0.999) && (long_ < 1.001)) && (way_1.w >= 0.0)) && (from_1.w > way_1.w)) && (from_1.w <= 1000000.0))) {
        bool _e49 = within((from_1.xyz - params_1.origin.xyz), 1000000.0);
        local = _e49;
    } else {
        local = false;
    }
    bool _e51 = local;
    if (!(_e51)) {
        return;
    }
    S1_Evidence _e56 = look_buf2_(params_1, from_1, way_1);
    b_results[i_3] = _e56;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Evidence {
    vec4 distance_;
    uvec4 validity;
};
struct S1_Node {
    vec4 low;
    vec4 high;
    uvec4 links;
};
struct Cover {
    int state;
    bool sheet;
    float low;
    float high;
    float cut;
};
struct S1_Cutout {
    vec4 uv01_;
    vec4 uv2_alpha01_;
    vec4 alpha2_cut_errors;
    uvec4 page;
};
struct S1_Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
};
struct S1_Place {
    vec4 x;
    vec4 y;
    vec4 z;
    vec4 facts;
};
struct Params {
    uvec4 counts;
    vec4 origin;
    vec4 settings;
    uvec4 tree;
    vec4 through;
};
struct S1_Ray {
    vec4 from;
    vec4 way;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Triangle b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) readonly buffer Block5 { S1_Cutout b_cutouts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 6) readonly buffer Block6 { uint b_texels[]; };

)"),
NEMI_COMPUTE_GLSL(R"(bool right_kind(uint kind) {
    {
        {
            if (((kind != 6u) && (kind != 7u))) {
                return false;
            }
        }
    }
    bool copies = (((kind == 5u) || (kind == 7u)) || (kind == 9u));
    {
        return copies;
    }
}

)"),
NEMI_COMPUTE_GLSL((R"(S1_Evidence look_buf2_(Params params, vec4 ray_from, vec4 ray_way) {
    vec3 from = vec3(0.0);
    vec3 way = vec3(0.0);
    float way_length = 1.0;
    float plane_error = 0.0;
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    uint depth = 1u;
    uint visits = 0u;
    uint base = 0u;
    bool in_copy = false;
    bool found = false;
    bool unsure = false;
    float best = 0.0;
    vec2 seen = vec2(1.0);
    vec2 passed = vec2(1.0);
    int layers = 0;
    bool local_4 = false;
    bool local_5 = false;
    float low = 0.0;
    float high = 0.0;
    bool meets = false;
    int k = 0;
    bool local_6 = false;
    bool local_7 = false;
    uint j = 0u;
    bool local_8 = false;
    bool local_9 = false;
    bool local_10 = false;
    bool local_11 = false;
    bool local_12 = false;
    float start = ray_way.w;
    float end = ray_from.w;
    float error_1 = params.settings.x;
    float edge_1 = params.settings.z;
    vec3 world_from = (ray_from.xyz - params.origin.xyz);
    vec3 world_way = ray_way.xyz;
    from = world_from;
    way = world_way;
    plane_error = error_1;
    stack[0] = params.tree.x;
    best = end;
    while(true) {
        uint _e106 = depth;
        if ((_e106 > 0u)) {
        } else {
            break;
        }
        {
            {
                bool _e109 = in_copy;
                uint _e110 = depth;
                uint _e111 = base;
                if ((_e109 && (_e110 == _e111))) {
                    in_copy = false;
                    from = world_from;
                    way = world_way;
                    way_length = 1.0;
                    plane_error = error_1;
                }
            }
            uint _e116 = visits;
            if ((_e116 >= params.counts.w)) {
                S1_Evidence _e120 = unknown();
                return _e120;
            }
            uint _e121 = visits;
            visits = (_e121 + 1u);
            uint _e124 = depth;
            depth = (_e124 - 1u);
            uint _e127 = depth;
            uint id_1 = stack[_e127];
            if ((id_1 >= params.counts.z)) {
                S1_Evidence _e133 = unknown();
                return _e133;
            }
            S1_Node n_7_ = b_nodes[id_1];
            if ((((n_7_.low.x <= n_7_.high.x) && (n_7_.low.y <= n_7_.high.y)) && (n_7_.low.z <= n_7_.high.z))) {
                bool _e159 = within(n_7_.low.xyz, 1000001.0);
                local_4 = _e159;
            } else {
                local_4 = false;
            }
            bool _e161 = local_4;
            if (_e161) {
                bool _e167 = within(n_7_.high.xyz, 1000001.0);
                local_5 = _e167;
            } else {
                local_5 = false;
            }
            bool _e169 = local_5;
            if (!(_e169)) {
                S1_Evidence _e171 = unknown();
                return _e171;
            }
            low = start;
            high = end;
            meets = true;
            k = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e243 = k;
                    k = (_e243 + 1);
                }
                loop_init_2 = false;
                int _e179 = k;
                if ((_e179 < 3)) {
                } else {
                    break;
                }
                {
                    int _e182 = k;
                    float a_1 = (n_7_.low[_e182] - params.origin.w);
                    int _e188 = k;
                    float b_1 = (n_7_.high[_e188] + params.origin.w);
                    int _e193 = k;
                    float _e195 = way[_e193];
                    if ((_e195 == 0.0)) {
                        int _e198 = k;
                        float _e200 = from[_e198];
                        if (!((_e200 < a_1))) {
                            int _e205 = k;
                            float _e207 = from[_e205];
                            local_6 = (_e207 > b_1);
                        } else {
                            local_6 = true;
                        }
                        bool _e210 = local_6;
                        if (_e210) {
                            meets = false;
                        }
                    } else {
                        int _e212 = k;
                        float _e214 = from[_e212];
                        int _e216 = k;
                        float _e218 = way[_e216];
                        float x_3 = ((a_1 - _e214) / _e218);
                        int _e220 = k;
                        float _e222 = from[_e220];
                        int _e224 = k;
                        float _e226 = way[_e224];
                        float y_2 = ((b_1 - _e222) / _e226);
                        bool _e228 = finite(x_3);
                        if (_e228) {
                            bool _e231 = finite(y_2);
                            local_7 = _e231;
                        } else {
                            local_7 = false;
                        }
                        bool _e233 = local_7;
                        if (!(_e233)) {
                            S1_Evidence _e235 = unknown();
                            return _e235;
                        }
                        float _e236 = low;
                        low = max(_e236, min(x_3, y_2));
                        float _e239 = high;
                        high = min(_e239, max(x_3, y_2));
                    }
                }
            }
            bool _e245 = meets;
            float _e247 = low;
            float _e248 = high;
            if ((!(_e245) || (_e247 > _e248))) {
                continue;
            }
            uint first_1 = n_7_.links.x;
            uint count = n_7_.links.y;
            {
                if ((~(n_7_.links.y) == 0u)) {
                    bool _e260 = in_copy;
                    uint _e275 = depth;
                    if (((((_e260 || (first_1 >= params.tree.y)) || (n_7_.links.z >= params.counts.z)) || (n_7_.links.z == id_1)) || (_e275 >= 64u))) {
                        S1_Evidence _e279 = unknown();
                        return _e279;
                    }
                    S1_Place place_1 = b_places[first_1];
                    if (!((((place_1.facts.y == 1.0) && (place_1.facts.x >= 1.0)) && (place_1.facts.x <= 129.0)))) {
                        S1_Evidence _e298 = unknown();
                        return _e298;
                    }
                    from = vec3((dot(place_1.x.xyz, world_from) + place_1.x.w), (dot(place_1.y.xyz, world_from) + place_1.y.w), (dot(place_1.z.xyz, world_from) + place_1.z.w));
                    way = vec3(dot(place_1.x.xyz, world_way), dot(place_1.y.xyz, world_way), dot(place_1.z.xyz, world_way));
                    vec3 _e328 = way;
                    way_length = length(_e328);
                    plane_error = (error_1 * place_1.facts.x);
                    vec3 _e333 = from;
                    bool _e335 = within(_e333, 1000000.0);
                    float _e336 = way_length;
                    float _e340 = way_length;
                    float _e344 = plane_error;
                    float _e348 = plane_error;
                    if (!(((((_e335 && (_e336 >= 0.007751938)) && (_e340 <= 129.0)) && (_e344 >= 0.0)) && (_e348 <= 1000000.0)))) {
                        S1_Evidence _e353 = unknown();
                        return _e353;
                    }
                    in_copy = true;
                    uint _e355 = depth;
                    base = _e355;
                    uint _e356 = depth;
                    stack[_e356] = n_7_.links.z;
                    uint _e360 = depth;
                    depth = (_e360 + 1u);
                    continue;
                }
            }
            if ((count == 0u)) {
                uint _e365 = depth;
                if (((((_e365 > 62u) || (n_7_.links.z >= params.counts.z)) || (n_7_.links.w >= params.counts.z)) || (n_7_.links.z == n_7_.links.w))) {
                    S1_Evidence _e386 = unknown();
                    return _e386;
                }
                uint _e387 = depth;
                stack[_e387] = n_7_.links.z;
                uint _e391 = depth;
                stack[(_e391 + 1u)] = n_7_.links.w;
                uint _e397 = depth;
                depth = (_e397 + 2u);
                continue;
            }
            if ((((count > 8u) || (first_1 >= params.counts.y)) || (count > (params.counts.y - first_1)))) {
                S1_Evidence _e411 = unknown();
                return _e411;
            }
            {
                bool _e412 = in_copy;
                if (!(_e412)) {
                    S1_Evidence _e414 = unknown();
                    return _e414;
                }
            }
            uint j_end8_ = (first_1 + count);
            j = first_1;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    uint _e618 = j;
                    j = (_e618 + 1u);
                }
                loop_init_3 = false;
                uint _e417 = j;
                if ((_e417 < j_end8_)) {
                } else {
                    break;
                }
                {
                    uint _e420 = j;
                    S1_Triangle t = b_triangles[_e420];
                    if ((params.tree.w >= 3u)) {
                        if (((t.a.w != 1.0) || (t.b.w != 1.0))) {
                            S1_Evidence _e436 = unknown();
                            return _e436;
                        }
                    }
                    vec3 a_2 = (t.b.xyz - t.a.xyz);
                    vec3 b_2 = (t.c.xyz - t.a.xyz);
                    vec3 _e448 = way;
                    vec3 h = cross(_e448, b_2);
                    vec3 normal = cross(a_2, b_2);
                    float area = length(normal);
                    float det = dot(a_2, h);
                    if ((area > 0.0)) {
                        bool _e457 = finite(area);
                        local_8 = _e457;
                    } else {
                        local_8 = false;
                    }
                    bool _e459 = local_8;
                    if (_e459) {
                        bool _e462 = finite(det);
                        local_9 = _e462;
                    } else {
                        local_9 = false;
                    }
                    bool _e464 = local_9;
                    if (!(_e464)) {
                        S1_Evidence _e466 = unknown();
                        return _e466;
                    }
                    vec3 _e467 = from;
                    vec3 s = (_e467 - t.a.xyz);
                    float _e475 = way_length;
                    if ((abs(det) <= ((params.settings.w * area) * _e475))) {
                        vec3 _e478 = way;
                        float p0_ = (dot((s + (_e478 * start)), normal) / area);
                        vec3 _e483 = way;
                        float p1_ = (dot((s + (_e483 * end)), normal) / area);
                        bool _e488 = finite(p0_);
                        if (_e488) {
                            bool _e491 = finite(p1_);
                            local_10 = _e491;
                        } else {
                            local_10 = false;
                        }
                        bool _e493 = local_10;
                        if (!(_e493)) {
                            S1_Evidence _e495 = unknown();
                            return _e495;
                        }
                        float _e496 = plane_error;
                        float _e498 = plane_error;
                        float _e502 = plane_error;
)"
R"(                        float _e504 = plane_error;
                        if ((((p0_ <= _e496) && (p1_ >= -(_e498))) || ((p1_ <= _e502) && (p0_ >= -(_e504))))) {
                            unsure = true;
                        }
                        continue;
                    }
                    vec3 q = cross(s, a_2);
                    float u_1 = (dot(s, h) / det);
                    vec3 _e513 = way;
                    float v_3 = (dot(_e513, q) / det);
                    float hit = (dot(b_2, q) / det);
                    bool _e518 = finite(u_1);
                    if (_e518) {
                        bool _e521 = finite(v_3);
                        local_11 = _e521;
                    } else {
                        local_11 = false;
                    }
                    bool _e523 = local_11;
                    if (_e523) {
                        bool _e526 = finite(hit);
                        local_12 = _e526;
                    } else {
                        local_12 = false;
                    }
                    bool _e528 = local_12;
                    if (!(_e528)) {
                        S1_Evidence _e530 = unknown();
                        return _e530;
                    }
                    float w_1 = ((1.0 - u_1) - v_3);
                    if ((((((u_1 < -(edge_1)) || (v_3 < -(edge_1))) || (w_1 < -(edge_1))) || (hit < (start - error_1))) || (hit > (end + error_1)))) {
                        continue;
                    }
                    if ((((((u_1 <= edge_1) || (v_3 <= edge_1)) || (w_1 <= edge_1)) || (hit < (start + error_1))) || (hit > (end - error_1)))) {
                        unsure = true;
                        continue;
                    }
                    {
                        if ((t.c.w != 1.0)) {
                            if (!((((t.c.w <= -1.0) && (t.c.w >= -4000000.0)) && (floor(t.c.w) == t.c.w)))) {
                                S1_Evidence _e581 = unknown();
                                return _e581;
                            }
                            uint which = uint((-(t.c.w) - 1.0));
                            if ((which >= params.counts.y)) {
                                S1_Evidence _e591 = unknown();
                                return _e591;
                            }
                            Cover _e594 = cover_buf1_(which, params.tree.z, w_1, u_1, v_3, edge_1);
                            if ((_e594.state == 0)) {
                                S1_Evidence _e598 = unknown();
                                return _e598;
                            }
                            if ((_e594.state == 1)) {
                                unsure = true;
                                continue;
                            }
                            if ((_e594.high < _e594.cut)) {
                                continue;
                            }
                            if ((_e594.low < _e594.cut)) {
                                unsure = true;
                                continue;
                            }
                        }
                    }
                    bool _e611 = found;
                    float _e613 = best;
                    if ((!(_e611) || (hit < _e613))) {
                        best = hit;
                        found = true;
                    }
                }
            }
        }
    }
    bool _e620 = unsure;
    if (_e620) {
        S1_Evidence _e621 = unknown();
        return _e621;
    }
    bool _e623 = found;
    if (!(_e623)) {
        return S1_Evidence(vec4(0.0), uvec4(1u, 0u, 0u, 0u));
    }
    float _e633 = best;
    float near = max(start, (_e633 - error_1));
    float _e636 = best;
    float far = min(end, (_e636 + error_1));
    if (!(((far - near) <= params.settings.y))) {
        S1_Evidence _e644 = unknown();
        return _e644;
    }
    return S1_Evidence(vec4((near + ((far - near) * 0.5)), 0.0, 0.0, 0.0), uvec4(1u, 1u, 1u, 0u));
}

)")),
NEMI_COMPUTE_GLSL(R"(bool right_kind(uint kind) {
    {
        if (((kind != 8u) && (kind != 9u))) {
            return false;
        }
    }
    bool copies = (((kind == 5u) || (kind == 7u)) || (kind == 9u));
    return !(copies);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 faded(float near, float far, float end) {
    vec2 f = (vec2(near, far) / vec2(end));
    return ((f * f) * (vec2(3.0) - (2.0 * f)));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 wider(vec2 a_1, vec2 b_1) {
    return clamp(((a_1 * b_1) + vec2(-1e-5, 1e-5)), vec2(0.0), vec2(1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(Cover cover_buf1_(uint i_2, uint texel_count, float w, float u, float v_1, float edge) {
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    vec2 span = vec2(0.0);
    int y_1 = 0;
    int x_2 = 0;
    S1_Cutout c_1 = b_cutouts[i_2];
    uint first = c_1.page.x;
    uint width = c_1.page.y;
    uint height = c_1.page.z;
    uint flags = c_1.page.w;
    if (!((((((width == 0u) || (height == 0u)) || (width > 4096u)) || (height > 4096u)) || ((flags & 4294967264u) != 0u)))) {
        if (((flags & 16u) != 0u)) {
            local_2 = ((((flags & 1u) == 0u) || (width > 64u)) || (height > 64u));
        } else {
            local_2 = false;
        }
        bool _e53 = local_2;
        local_1 = _e53;
    } else {
        local_1 = true;
    }
    bool _e55 = local_1;
    if (_e55) {
        Cover _e57 = covers(0);
        return _e57;
    }
    if (((first >= texel_count) || ((width * height) > (texel_count - first)))) {
        Cover _e64 = covers(0);
        return _e64;
    }
    bool sheet = ((flags & 8u) != 0u);
    if ((sheet && false)) {
        Cover _e72 = covers(0);
        return _e72;
    }
    vec2 uv0_ = c_1.uv01_.xy;
    vec2 uv1_ = c_1.uv01_.zw;
    vec2 uv2_ = c_1.uv2_alpha01_.xy;
    bool _e82 = within(vec3(uv0_, uv1_.x), 1000000.0);
    if (_e82) {
        bool _e88 = within(vec3(uv1_.y, uv2_), 1000000.0);
        local_3 = _e88;
    } else {
        local_3 = false;
    }
    bool _e90 = local_3;
    if (!(_e90)) {
        Cover _e93 = covers(0);
        return _e93;
    }
    float a0_ = c_1.uv2_alpha01_.z;
    float a1_ = c_1.uv2_alpha01_.w;
    float a2_ = c_1.alpha2_cut_errors.x;
    float cut = c_1.alpha2_cut_errors.y;
    float uv_error = c_1.alpha2_cut_errors.z;
    float error = c_1.alpha2_cut_errors.w;
    if (!((((((((((a0_ >= 0.0) && (a0_ <= 1.0)) && (a1_ >= 0.0)) && (a1_ <= 1.0)) && (a2_ >= 0.0)) && (a2_ <= 1.0)) && (cut >= 0.0)) && (cut <= 1.0)) && (!(sheet) || (cut == 0.0))))) {
        Cover _e136 = covers(0);
        return _e136;
    }
    if (!(((((uv_error >= 0.0) && (uv_error <= 0.25)) && (error >= 0.0)) && (error <= 1.0)))) {
        Cover _e150 = covers(0);
        return _e150;
    }
    if (((width == 1u) && (height == 1u))) {
        vec2 _e159 = alpha_of_buf0_(first);
        span = _e159;
        float _e161 = span.x;
        if ((_e161 < 0.0)) {
            Cover _e165 = covers(0);
            return _e165;
        }
    } else {
        bool nearest = ((flags & 1u) != 0u);
        vec2 place = (((uv0_ * w) + (uv1_ * u)) + (uv2_ * v_1));
        vec2 guard = (vec2(uv_error) + (edge * (abs((uv1_ - uv0_)) + abs((uv2_ - uv0_)))));
        vec2 size = vec2(float(width), float(height));
        vec2 bias = vec2((nearest ? 0.0 : 0.5));
        vec2 low_2 = (((place - guard) * size) - bias);
        vec2 high_2 = (((place + guard) * size) - bias);
        if (!(((((((abs(low_2.x) <= 8000000.0) && (abs(low_2.y) <= 8000000.0)) && (abs(high_2.x) <= 8000000.0)) && (abs(high_2.y) <= 8000000.0)) && (low_2.x <= high_2.x)) && (low_2.y <= high_2.y)))) {
            Cover _e225 = covers(0);
            return _e225;
        }
        vec2 cell = floor(low_2);
        vec2 last = floor(high_2);
        bool around = ((flags & 2u) != 0u);
        bool along = ((flags & 4u) != 0u);
        int n_1 = int(width);
        int m = int(height);
        if (((flags & 16u) != 0u)) {
            if ((((last.x - cell.x) > 1.0) || ((last.y - cell.y) > 1.0))) {
                Cover _e254 = covers(1);
                return _e254;
            }
            span = vec2(1.0, 0.0);
            int y_end1_ = (int(last.y) + 1);
            y_1 = int(cell.y);
            bool loop_init = true;
            while(true) {
                if (!loop_init) {
                    int _e304 = y_1;
                    y_1 = (_e304 + 1);
                }
                loop_init = false;
                int _e265 = y_1;
                if ((_e265 < y_end1_)) {
                } else {
                    break;
                }
                {
                    int x_end2_ = (int(last.x) + 1);
                    x_2 = int(cell.x);
                    bool loop_init_1 = true;
                    while(true) {
                        if (!loop_init_1) {
                            int _e301 = x_2;
                            x_2 = (_e301 + 1);
                        }
                        loop_init_1 = false;
                        int _e274 = x_2;
                        if ((_e274 < x_end2_)) {
                        } else {
                            break;
                        }
                        {
                            int _e276 = y_1;
                            int _e277 = wrapped(_e276, m, along);
                            int _e281 = x_2;
                            int _e282 = wrapped(_e281, n_1, around);
                            vec2 _e285 = alpha_of_buf0_(((first + (uint(_e277) * width)) + uint(_e282)));
                            if ((_e285.x < 0.0)) {
                                Cover _e290 = covers(0);
                                return _e290;
                            }
                            float _e292 = span.x;
                            float _e296 = span.y;
                            span = vec2(min(_e292, _e285.x), max(_e296, _e285.y));
                        }
                    }
                }
            }
        } else {
            if (((cell.x != last.x) || (cell.y != last.y))) {
                Cover _e314 = covers(1);
                return _e314;
            }
            int _e317 = wrapped(int(cell.x), n_1, around);
            uint x0_ = uint(_e317);
            int _e321 = wrapped(int(cell.y), m, along);
            uint y0_ = uint(_e321);
            vec2 _e326 = alpha_of_buf0_(((first + (y0_ * width)) + x0_));
            span = _e326;
            float _e328 = span.x;
            if ((_e328 < 0.0)) {
                Cover _e332 = covers(0);
                return _e332;
            }
            if (!(nearest)) {
                int _e338 = wrapped((int(cell.x) + 1), n_1, around);
                uint x1_ = uint(_e338);
                int _e344 = wrapped((int(cell.y) + 1), m, along);
                uint y1_ = uint(_e344);
                vec2 _e349 = alpha_of_buf0_(((first + (y0_ * width)) + x1_));
                vec2 _e353 = alpha_of_buf0_(((first + (y1_ * width)) + x0_));
                vec2 _e357 = alpha_of_buf0_(((first + (y1_ * width)) + x1_));
                if ((((_e349.x < 0.0) || (_e353.x < 0.0)) || (_e357.x < 0.0))) {
                    Cover _e370 = covers(0);
                    return _e370;
                }
                vec2 f_1 = clamp((low_2 - cell), vec2(0.0), vec2(1.0));
                vec2 g = clamp((high_2 - cell), vec2(0.0), vec2(1.0));
                vec2 _e383 = span;
                vec2 _e386 = between(_e383, _e349, _e353, _e357, f_1.x, f_1.y);
                vec2 _e387 = span;
                vec2 _e390 = between(_e387, _e349, _e353, _e357, g.x, f_1.y);
                vec2 _e391 = span;
                vec2 _e394 = between(_e391, _e349, _e353, _e357, f_1.x, g.y);
                vec2 _e395 = span;
                vec2 _e398 = between(_e395, _e349, _e353, _e357, g.x, g.y);
                span = vec2(min(min(_e386.x, _e390.x), min(_e394.x, _e398.x)), max(max(_e386.y, _e390.y), max(_e394.y, _e398.y)));
            }
        }
    }
    float own = (((a0_ * w) + (a1_ * u)) + (a2_ * v_1));
    float own_guard = (edge * (abs((a1_ - a0_)) + abs((a2_ - a0_))));
    float _e426 = span.x;
    float low_3 = max(0.0, ((_e426 * clamp((own - own_guard), 0.0, 1.0)) - error));
    float _e436 = span.y;
    float high_3 = min(1.0, ((_e436 * clamp((own + own_guard), 0.0, 1.0)) + error));
    if (!((((low_3 >= 0.0) && (low_3 <= high_3)) && (high_3 <= 1.0)))) {
        Cover _e454 = covers(0);
        return _e454;
    }
    return Cover(2, sheet, low_3, high_3, cut);
}

)"),
NEMI_COMPUTE_GLSL((R"(S1_Evidence look_buf2_(Params params, vec4 ray_from, vec4 ray_way) {
    vec3 from = vec3(0.0);
    vec3 way = vec3(0.0);
    float way_length = 1.0;
    float plane_error = 0.0;
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    uint depth = 1u;
    uint visits = 0u;
    uint base = 0u;
    bool in_copy = false;
    bool found = false;
    bool unsure = false;
    float best = 0.0;
    vec2 seen = vec2(1.0);
    vec2 passed = vec2(1.0);
    int layers = 0;
    bool local_4 = false;
    bool local_5 = false;
    float low = 0.0;
    float high = 0.0;
    bool meets = false;
    int k = 0;
    bool local_6 = false;
    bool local_7 = false;
    uint j = 0u;
    bool local_8 = false;
    bool local_9 = false;
    bool local_10 = false;
    bool local_11 = false;
    bool local_12 = false;
    float start = ray_way.w;
    float end_1 = ray_from.w;
    float error_1 = params.settings.x;
    float edge_1 = params.settings.z;
    vec3 world_from = (ray_from.xyz - params.origin.xyz);
    vec3 world_way = ray_way.xyz;
    from = world_from;
    way = world_way;
    plane_error = error_1;
    stack[0] = params.tree.x;
    best = end_1;
    while(true) {
        uint _e107 = depth;
        if ((_e107 > 0u)) {
        } else {
            break;
        }
        {
            uint _e111 = visits;
            if ((_e111 >= params.counts.w)) {
                S1_Evidence _e115 = unknown();
                return _e115;
            }
            uint _e116 = visits;
            visits = (_e116 + 1u);
            uint _e119 = depth;
            depth = (_e119 - 1u);
            uint _e122 = depth;
            uint id_1 = stack[_e122];
            if ((id_1 >= params.counts.z)) {
                S1_Evidence _e128 = unknown();
                return _e128;
            }
            S1_Node n_5_ = b_nodes[id_1];
            if ((((n_5_.low.x <= n_5_.high.x) && (n_5_.low.y <= n_5_.high.y)) && (n_5_.low.z <= n_5_.high.z))) {
                bool _e154 = within(n_5_.low.xyz, 1000001.0);
                local_4 = _e154;
            } else {
                local_4 = false;
            }
            bool _e156 = local_4;
            if (_e156) {
                bool _e162 = within(n_5_.high.xyz, 1000001.0);
                local_5 = _e162;
            } else {
                local_5 = false;
            }
            bool _e164 = local_5;
            if (!(_e164)) {
                S1_Evidence _e166 = unknown();
                return _e166;
            }
            low = start;
            high = end_1;
            meets = true;
            k = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e238 = k;
                    k = (_e238 + 1);
                }
                loop_init_2 = false;
                int _e174 = k;
                if ((_e174 < 3)) {
                } else {
                    break;
                }
                {
                    int _e177 = k;
                    float a_2 = (n_5_.low[_e177] - params.origin.w);
                    int _e183 = k;
                    float b_2 = (n_5_.high[_e183] + params.origin.w);
                    int _e188 = k;
                    float _e190 = way[_e188];
                    if ((_e190 == 0.0)) {
                        int _e193 = k;
                        float _e195 = from[_e193];
                        if (!((_e195 < a_2))) {
                            int _e200 = k;
                            float _e202 = from[_e200];
                            local_6 = (_e202 > b_2);
                        } else {
                            local_6 = true;
                        }
                        bool _e205 = local_6;
                        if (_e205) {
                            meets = false;
                        }
                    } else {
                        int _e207 = k;
                        float _e209 = from[_e207];
                        int _e211 = k;
                        float _e213 = way[_e211];
                        float x_3 = ((a_2 - _e209) / _e213);
                        int _e215 = k;
                        float _e217 = from[_e215];
                        int _e219 = k;
                        float _e221 = way[_e219];
                        float y_2 = ((b_2 - _e217) / _e221);
                        bool _e223 = finite(x_3);
                        if (_e223) {
                            bool _e226 = finite(y_2);
                            local_7 = _e226;
                        } else {
                            local_7 = false;
                        }
                        bool _e228 = local_7;
                        if (!(_e228)) {
                            S1_Evidence _e230 = unknown();
                            return _e230;
                        }
                        float _e231 = low;
                        low = max(_e231, min(x_3, y_2));
                        float _e234 = high;
                        high = min(_e234, max(x_3, y_2));
                    }
                }
            }
            bool _e240 = meets;
            float _e242 = low;
            float _e243 = high;
            if ((!(_e240) || (_e242 > _e243))) {
                continue;
            }
            uint first_1 = n_5_.links.x;
            uint count = n_5_.links.y;
            if ((count == 0u)) {
                uint _e253 = depth;
                if (((((_e253 > 62u) || (n_5_.links.z >= params.counts.z)) || (n_5_.links.w >= params.counts.z)) || (n_5_.links.z == n_5_.links.w))) {
                    S1_Evidence _e274 = unknown();
                    return _e274;
                }
                uint _e275 = depth;
                stack[_e275] = n_5_.links.z;
                uint _e279 = depth;
                stack[(_e279 + 1u)] = n_5_.links.w;
                uint _e285 = depth;
                depth = (_e285 + 2u);
                continue;
            }
            if ((((count > 8u) || (first_1 >= params.counts.y)) || (count > (params.counts.y - first_1)))) {
                S1_Evidence _e299 = unknown();
                return _e299;
            }
            uint j_end7_ = (first_1 + count);
            j = first_1;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    uint _e549 = j;
                    j = (_e549 + 1u);
                }
                loop_init_3 = false;
                uint _e303 = j;
                if ((_e303 < j_end7_)) {
                } else {
                    break;
                }
                {
                    uint _e306 = j;
                    S1_Triangle t = b_triangles[_e306];
                    if ((params.tree.w >= 3u)) {
                        if (((t.a.w != 1.0) || (t.b.w != 1.0))) {
                            S1_Evidence _e322 = unknown();
                            return _e322;
                        }
                    }
                    vec3 a_3 = (t.b.xyz - t.a.xyz);
                    vec3 b_3 = (t.c.xyz - t.a.xyz);
                    vec3 _e334 = way;
                    vec3 h = cross(_e334, b_3);
                    vec3 normal = cross(a_3, b_3);
                    float area = length(normal);
                    float det = dot(a_3, h);
                    if ((area > 0.0)) {
                        bool _e343 = finite(area);
                        local_8 = _e343;
                    } else {
                        local_8 = false;
                    }
                    bool _e345 = local_8;
                    if (_e345) {
                        bool _e348 = finite(det);
                        local_9 = _e348;
                    } else {
                        local_9 = false;
                    }
                    bool _e350 = local_9;
                    if (!(_e350)) {
                        S1_Evidence _e352 = unknown();
                        return _e352;
                    }
                    vec3 _e353 = from;
                    vec3 s = (_e353 - t.a.xyz);
                    float _e361 = way_length;
                    if ((abs(det) <= ((params.settings.w * area) * _e361))) {
                        vec3 _e364 = way;
                        float p0_ = (dot((s + (_e364 * start)), normal) / area);
                        vec3 _e369 = way;
                        float p1_ = (dot((s + (_e369 * end_1)), normal) / area);
                        bool _e374 = finite(p0_);
                        if (_e374) {
                            bool _e377 = finite(p1_);
                            local_10 = _e377;
                        } else {
                            local_10 = false;
                        }
                        bool _e379 = local_10;
                        if (!(_e379)) {
                            S1_Evidence _e381 = unknown();
                            return _e381;
                        }
                        float _e382 = plane_error;
                        float _e384 = plane_error;
                        float _e388 = plane_error;
                        float _e390 = plane_error;
                        if ((((p0_ <= _e382) && (p1_ >= -(_e384))) || ((p1_ <= _e388) && (p0_ >= -(_e390))))) {
                            unsure = true;
                        }
                        continue;
                    }
                    vec3 q = cross(s, a_3);
                    float u_1 = (dot(s, h) / det);
                    vec3 _e399 = way;
                    float v_3 = (dot(_e399, q) / det);
                    float hit = (dot(b_3, q) / det);
                    bool _e404 = finite(u_1);
                    if (_e404) {
                        bool _e407 = finite(v_3);
                        local_11 = _e407;
                    } else {
                        local_11 = false;
                    }
                    bool _e409 = local_11;
                    if (_e409) {
                        bool _e412 = finite(hit);
                        local_12 = _e412;
                    } else {
                        local_12 = false;
                    }
                    bool _e414 = local_12;
                    if (!(_e414)) {
                        S1_Evidence _e416 = unknown();
                        return _e416;
                    }
                    float w_1 = ((1.0 - u_1) - v_3);
                    if ((((((u_1 < -(edge_1)) || (v_3 < -(edge_1))) || (w_1 < -(edge_1))) || (hit < (start - error_1))) || (hit > (end_1 + error_1)))) {
                        continue;
                    }
                    if ((((((u_1 <= edge_1) || (v_3 <= edge_1)) || (w_1 <= edge_1)) || (hit < (start + error_1))) || (hit > (end_1 - error_1)))) {
                        unsure = true;
                        continue;
                    }
                    {
                        if ((t.c.w != 1.0)) {
                            if (!((((t.c.w <= -1.0) && (t.c.w >= -4000000.0)) && (floor(t.c.w) == t.c.w)))) {
                                S1_Evidence _e467 = unknown();
                                return _e467;
                            }
                            uint which = uint((-(t.c.w) - 1.0));
                            if ((which >= params.counts.y)) {
                                S1_Evidence _e477 = unknown();
                                return _e477;
                            }
                            Cover _e480 = cover_buf1_(which, params.tree.z, w_1, u_1, v_3, edge_1);
                            if ((_e480.state == 0)) {
                                S1_Evidence _e484 = unknown();
                                return _e484;
                            }
)"
R"(                            if ((_e480.state == 1)) {
                                unsure = true;
                                continue;
                            }
                            {
                                if (_e480.sheet) {
                                    int _e490 = layers;
                                    layers = (_e490 + 1);
                                    int _e493 = layers;
                                    if ((_e493 > 32)) {
                                        S1_Evidence _e496 = unknown();
                                        return _e496;
                                    }
                                    vec2 _e508 = faded(clamp(((hit - error_1) / end_1), 0.0, 1.0), clamp(((hit + error_1) / end_1), 0.0, 1.0), 1.0);
                                    vec2 _e509 = seen;
                                    vec2 _e525 = wider(_e509, vec2((1.0 - (_e480.high * (1.0 - _e508.x))), (1.0 - (_e480.low * (1.0 - _e508.y)))));
                                    seen = _e525;
                                    vec2 _e526 = passed;
                                    vec2 _e534 = wider(_e526, vec2((1.0 - _e480.high), (1.0 - _e480.low)));
                                    passed = _e534;
                                    continue;
                                }
                            }
                            if ((_e480.high < _e480.cut)) {
                                continue;
                            }
                            if ((_e480.low < _e480.cut)) {
                                unsure = true;
                                continue;
                            }
                        }
                    }
                    bool _e542 = found;
                    float _e544 = best;
                    if ((!(_e542) || (hit < _e544))) {
                        best = hit;
                        found = true;
                    }
                }
            }
        }
    }
    bool _e551 = unsure;
    if (_e551) {
        S1_Evidence _e552 = unknown();
        return _e552;
    }
    {
        bool _e553 = found;
        if (_e553) {
            vec2 _e554 = seen;
            float _e555 = best;
            float _e558 = best;
            vec2 _e561 = faded(max(start, (_e555 - error_1)), min(end_1, (_e558 + error_1)), end_1);
            vec2 _e562 = wider(_e554, _e561);
            seen = _e562;
            passed = vec2(0.0);
        }
        float widest = params.through.x;
        float _e573 = seen.x;
        float _e578 = seen.x;
        float _e580 = seen.y;
        float _e584 = seen.y;
        float _e589 = passed.x;
        float _e594 = passed.x;
        float _e596 = passed.y;
        float _e600 = passed.y;
        if (!(((((((((widest >= 0.0) && (widest <= 1.0)) && (_e573 >= 0.0)) && (_e578 <= _e580)) && (_e584 <= 1.0)) && (_e589 >= 0.0)) && (_e594 <= _e596)) && (_e600 <= 1.0)))) {
            S1_Evidence _e605 = unknown();
            return _e605;
        }
        float _e607 = seen.y;
        float _e609 = seen.x;
        float _e613 = passed.y;
        float _e615 = passed.x;
        if (!((((_e607 - _e609) <= widest) && ((_e613 - _e615) <= widest)))) {
            S1_Evidence _e620 = unknown();
            return _e620;
        }
        float _e622 = seen.x;
        float _e624 = seen.y;
        vec2 _e628 = seen;
        float _e630 = passed.x;
        float _e632 = passed.y;
        return S1_Evidence(vec4(((_e622 + _e624) * 0.5), _e628, ((_e630 + _e632) * 0.5)), uvec4(1u, 2u, 1u, 0u));
    }
}

)")),
NEMI_COMPUTE_GLSL(R"(bool right_kind(uint kind) {
    {
        if (((kind != 8u) && (kind != 9u))) {
            return false;
        }
    }
    bool copies = (((kind == 5u) || (kind == 7u)) || (kind == 9u));
    {
        return copies;
    }
}

)"),
NEMI_COMPUTE_GLSL((R"(S1_Evidence look_buf2_(Params params, vec4 ray_from, vec4 ray_way) {
    vec3 from = vec3(0.0);
    vec3 way = vec3(0.0);
    float way_length = 1.0;
    float plane_error = 0.0;
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    uint depth = 1u;
    uint visits = 0u;
    uint base = 0u;
    bool in_copy = false;
    bool found = false;
    bool unsure = false;
    float best = 0.0;
    vec2 seen = vec2(1.0);
    vec2 passed = vec2(1.0);
    int layers = 0;
    bool local_4 = false;
    bool local_5 = false;
    float low = 0.0;
    float high = 0.0;
    bool meets = false;
    int k = 0;
    bool local_6 = false;
    bool local_7 = false;
    uint j = 0u;
    bool local_8 = false;
    bool local_9 = false;
    bool local_10 = false;
    bool local_11 = false;
    bool local_12 = false;
    float start = ray_way.w;
    float end_1 = ray_from.w;
    float error_1 = params.settings.x;
    float edge_1 = params.settings.z;
    vec3 world_from = (ray_from.xyz - params.origin.xyz);
    vec3 world_way = ray_way.xyz;
    from = world_from;
    way = world_way;
    plane_error = error_1;
    stack[0] = params.tree.x;
    best = end_1;
    while(true) {
        uint _e109 = depth;
        if ((_e109 > 0u)) {
        } else {
            break;
        }
        {
            {
                bool _e112 = in_copy;
                uint _e113 = depth;
                uint _e114 = base;
                if ((_e112 && (_e113 == _e114))) {
                    in_copy = false;
                    from = world_from;
                    way = world_way;
                    way_length = 1.0;
                    plane_error = error_1;
                }
            }
            uint _e119 = visits;
            if ((_e119 >= params.counts.w)) {
                S1_Evidence _e123 = unknown();
                return _e123;
            }
            uint _e124 = visits;
            visits = (_e124 + 1u);
            uint _e127 = depth;
            depth = (_e127 - 1u);
            uint _e130 = depth;
            uint id_1 = stack[_e130];
            if ((id_1 >= params.counts.z)) {
                S1_Evidence _e136 = unknown();
                return _e136;
            }
            S1_Node n_7_ = b_nodes[id_1];
            if ((((n_7_.low.x <= n_7_.high.x) && (n_7_.low.y <= n_7_.high.y)) && (n_7_.low.z <= n_7_.high.z))) {
                bool _e162 = within(n_7_.low.xyz, 1000001.0);
                local_4 = _e162;
            } else {
                local_4 = false;
            }
            bool _e164 = local_4;
            if (_e164) {
                bool _e170 = within(n_7_.high.xyz, 1000001.0);
                local_5 = _e170;
            } else {
                local_5 = false;
            }
            bool _e172 = local_5;
            if (!(_e172)) {
                S1_Evidence _e174 = unknown();
                return _e174;
            }
            low = start;
            high = end_1;
            meets = true;
            k = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e246 = k;
                    k = (_e246 + 1);
                }
                loop_init_2 = false;
                int _e182 = k;
                if ((_e182 < 3)) {
                } else {
                    break;
                }
                {
                    int _e185 = k;
                    float a_2 = (n_7_.low[_e185] - params.origin.w);
                    int _e191 = k;
                    float b_2 = (n_7_.high[_e191] + params.origin.w);
                    int _e196 = k;
                    float _e198 = way[_e196];
                    if ((_e198 == 0.0)) {
                        int _e201 = k;
                        float _e203 = from[_e201];
                        if (!((_e203 < a_2))) {
                            int _e208 = k;
                            float _e210 = from[_e208];
                            local_6 = (_e210 > b_2);
                        } else {
                            local_6 = true;
                        }
                        bool _e213 = local_6;
                        if (_e213) {
                            meets = false;
                        }
                    } else {
                        int _e215 = k;
                        float _e217 = from[_e215];
                        int _e219 = k;
                        float _e221 = way[_e219];
                        float x_3 = ((a_2 - _e217) / _e221);
                        int _e223 = k;
                        float _e225 = from[_e223];
                        int _e227 = k;
                        float _e229 = way[_e227];
                        float y_2 = ((b_2 - _e225) / _e229);
                        bool _e231 = finite(x_3);
                        if (_e231) {
                            bool _e234 = finite(y_2);
                            local_7 = _e234;
                        } else {
                            local_7 = false;
                        }
                        bool _e236 = local_7;
                        if (!(_e236)) {
                            S1_Evidence _e238 = unknown();
                            return _e238;
                        }
                        float _e239 = low;
                        low = max(_e239, min(x_3, y_2));
                        float _e242 = high;
                        high = min(_e242, max(x_3, y_2));
                    }
                }
            }
            bool _e248 = meets;
            float _e250 = low;
            float _e251 = high;
            if ((!(_e248) || (_e250 > _e251))) {
                continue;
            }
            uint first_1 = n_7_.links.x;
            uint count = n_7_.links.y;
            {
                if ((~(n_7_.links.y) == 0u)) {
                    bool _e263 = in_copy;
                    uint _e278 = depth;
                    if (((((_e263 || (first_1 >= params.tree.y)) || (n_7_.links.z >= params.counts.z)) || (n_7_.links.z == id_1)) || (_e278 >= 64u))) {
                        S1_Evidence _e282 = unknown();
                        return _e282;
                    }
                    S1_Place place_1 = b_places[first_1];
                    if (!((((place_1.facts.y == 1.0) && (place_1.facts.x >= 1.0)) && (place_1.facts.x <= 129.0)))) {
                        S1_Evidence _e301 = unknown();
                        return _e301;
                    }
                    from = vec3((dot(place_1.x.xyz, world_from) + place_1.x.w), (dot(place_1.y.xyz, world_from) + place_1.y.w), (dot(place_1.z.xyz, world_from) + place_1.z.w));
                    way = vec3(dot(place_1.x.xyz, world_way), dot(place_1.y.xyz, world_way), dot(place_1.z.xyz, world_way));
                    vec3 _e331 = way;
                    way_length = length(_e331);
                    plane_error = (error_1 * place_1.facts.x);
                    vec3 _e336 = from;
                    bool _e338 = within(_e336, 1000000.0);
                    float _e339 = way_length;
                    float _e343 = way_length;
                    float _e347 = plane_error;
                    float _e351 = plane_error;
                    if (!(((((_e338 && (_e339 >= 0.007751938)) && (_e343 <= 129.0)) && (_e347 >= 0.0)) && (_e351 <= 1000000.0)))) {
                        S1_Evidence _e356 = unknown();
                        return _e356;
                    }
                    in_copy = true;
                    uint _e358 = depth;
                    base = _e358;
                    uint _e359 = depth;
                    stack[_e359] = n_7_.links.z;
                    uint _e363 = depth;
                    depth = (_e363 + 1u);
                    continue;
                }
            }
            if ((count == 0u)) {
                uint _e368 = depth;
                if (((((_e368 > 62u) || (n_7_.links.z >= params.counts.z)) || (n_7_.links.w >= params.counts.z)) || (n_7_.links.z == n_7_.links.w))) {
                    S1_Evidence _e389 = unknown();
                    return _e389;
                }
                uint _e390 = depth;
                stack[_e390] = n_7_.links.z;
                uint _e394 = depth;
                stack[(_e394 + 1u)] = n_7_.links.w;
                uint _e400 = depth;
                depth = (_e400 + 2u);
                continue;
            }
            if ((((count > 8u) || (first_1 >= params.counts.y)) || (count > (params.counts.y - first_1)))) {
                S1_Evidence _e414 = unknown();
                return _e414;
            }
            {
                bool _e415 = in_copy;
                if (!(_e415)) {
                    S1_Evidence _e417 = unknown();
                    return _e417;
                }
            }
            uint j_end8_ = (first_1 + count);
            j = first_1;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    uint _e666 = j;
                    j = (_e666 + 1u);
                }
                loop_init_3 = false;
                uint _e420 = j;
                if ((_e420 < j_end8_)) {
                } else {
                    break;
                }
                {
                    uint _e423 = j;
                    S1_Triangle t = b_triangles[_e423];
                    if ((params.tree.w >= 3u)) {
                        if (((t.a.w != 1.0) || (t.b.w != 1.0))) {
                            S1_Evidence _e439 = unknown();
                            return _e439;
                        }
                    }
                    vec3 a_3 = (t.b.xyz - t.a.xyz);
                    vec3 b_3 = (t.c.xyz - t.a.xyz);
                    vec3 _e451 = way;
                    vec3 h = cross(_e451, b_3);
                    vec3 normal = cross(a_3, b_3);
                    float area = length(normal);
                    float det = dot(a_3, h);
                    if ((area > 0.0)) {
                        bool _e460 = finite(area);
                        local_8 = _e460;
                    } else {
                        local_8 = false;
                    }
                    bool _e462 = local_8;
                    if (_e462) {
                        bool _e465 = finite(det);
                        local_9 = _e465;
                    } else {
                        local_9 = false;
                    }
                    bool _e467 = local_9;
                    if (!(_e467)) {
                        S1_Evidence _e469 = unknown();
                        return _e469;
                    }
                    vec3 _e470 = from;
                    vec3 s = (_e470 - t.a.xyz);
                    float _e478 = way_length;
                    if ((abs(det) <= ((params.settings.w * area) * _e478))) {
                        vec3 _e481 = way;
                        float p0_ = (dot((s + (_e481 * start)), normal) / area);
                        vec3 _e486 = way;
                        float p1_ = (dot((s + (_e486 * end_1)), normal) / area);
                        bool _e491 = finite(p0_);
                        if (_e491) {
                            bool _e494 = finite(p1_);
                            local_10 = _e494;
                        } else {
                            local_10 = false;
                        }
                        bool _e496 = local_10;
                        if (!(_e496)) {
                            S1_Evidence _e498 = unknown();
                            return _e498;
                        }
                        float _e499 = plane_error;
                        float _e501 = plane_error;
                        float _e505 = plane_error;
)"
R"(                        float _e507 = plane_error;
                        if ((((p0_ <= _e499) && (p1_ >= -(_e501))) || ((p1_ <= _e505) && (p0_ >= -(_e507))))) {
                            unsure = true;
                        }
                        continue;
                    }
                    vec3 q = cross(s, a_3);
                    float u_1 = (dot(s, h) / det);
                    vec3 _e516 = way;
                    float v_3 = (dot(_e516, q) / det);
                    float hit = (dot(b_3, q) / det);
                    bool _e521 = finite(u_1);
                    if (_e521) {
                        bool _e524 = finite(v_3);
                        local_11 = _e524;
                    } else {
                        local_11 = false;
                    }
                    bool _e526 = local_11;
                    if (_e526) {
                        bool _e529 = finite(hit);
                        local_12 = _e529;
                    } else {
                        local_12 = false;
                    }
                    bool _e531 = local_12;
                    if (!(_e531)) {
                        S1_Evidence _e533 = unknown();
                        return _e533;
                    }
                    float w_1 = ((1.0 - u_1) - v_3);
                    if ((((((u_1 < -(edge_1)) || (v_3 < -(edge_1))) || (w_1 < -(edge_1))) || (hit < (start - error_1))) || (hit > (end_1 + error_1)))) {
                        continue;
                    }
                    if ((((((u_1 <= edge_1) || (v_3 <= edge_1)) || (w_1 <= edge_1)) || (hit < (start + error_1))) || (hit > (end_1 - error_1)))) {
                        unsure = true;
                        continue;
                    }
                    {
                        if ((t.c.w != 1.0)) {
                            if (!((((t.c.w <= -1.0) && (t.c.w >= -4000000.0)) && (floor(t.c.w) == t.c.w)))) {
                                S1_Evidence _e584 = unknown();
                                return _e584;
                            }
                            uint which = uint((-(t.c.w) - 1.0));
                            if ((which >= params.counts.y)) {
                                S1_Evidence _e594 = unknown();
                                return _e594;
                            }
                            Cover _e597 = cover_buf1_(which, params.tree.z, w_1, u_1, v_3, edge_1);
                            if ((_e597.state == 0)) {
                                S1_Evidence _e601 = unknown();
                                return _e601;
                            }
                            if ((_e597.state == 1)) {
                                unsure = true;
                                continue;
                            }
                            {
                                if (_e597.sheet) {
                                    int _e607 = layers;
                                    layers = (_e607 + 1);
                                    int _e610 = layers;
                                    if ((_e610 > 32)) {
                                        S1_Evidence _e613 = unknown();
                                        return _e613;
                                    }
                                    vec2 _e625 = faded(clamp(((hit - error_1) / end_1), 0.0, 1.0), clamp(((hit + error_1) / end_1), 0.0, 1.0), 1.0);
                                    vec2 _e626 = seen;
                                    vec2 _e642 = wider(_e626, vec2((1.0 - (_e597.high * (1.0 - _e625.x))), (1.0 - (_e597.low * (1.0 - _e625.y)))));
                                    seen = _e642;
                                    vec2 _e643 = passed;
                                    vec2 _e651 = wider(_e643, vec2((1.0 - _e597.high), (1.0 - _e597.low)));
                                    passed = _e651;
                                    continue;
                                }
                            }
                            if ((_e597.high < _e597.cut)) {
                                continue;
                            }
                            if ((_e597.low < _e597.cut)) {
                                unsure = true;
                                continue;
                            }
                        }
                    }
                    bool _e659 = found;
                    float _e661 = best;
                    if ((!(_e659) || (hit < _e661))) {
                        best = hit;
                        found = true;
                    }
                }
            }
        }
    }
    bool _e668 = unsure;
    if (_e668) {
        S1_Evidence _e669 = unknown();
        return _e669;
    }
    {
        bool _e670 = found;
        if (_e670) {
            vec2 _e671 = seen;
            float _e672 = best;
            float _e675 = best;
            vec2 _e678 = faded(max(start, (_e672 - error_1)), min(end_1, (_e675 + error_1)), end_1);
            vec2 _e679 = wider(_e671, _e678);
            seen = _e679;
            passed = vec2(0.0);
        }
        float widest = params.through.x;
        float _e690 = seen.x;
        float _e695 = seen.x;
        float _e697 = seen.y;
        float _e701 = seen.y;
        float _e706 = passed.x;
        float _e711 = passed.x;
        float _e713 = passed.y;
        float _e717 = passed.y;
        if (!(((((((((widest >= 0.0) && (widest <= 1.0)) && (_e690 >= 0.0)) && (_e695 <= _e697)) && (_e701 <= 1.0)) && (_e706 >= 0.0)) && (_e711 <= _e713)) && (_e717 <= 1.0)))) {
            S1_Evidence _e722 = unknown();
            return _e722;
        }
        float _e724 = seen.y;
        float _e726 = seen.x;
        float _e730 = passed.y;
        float _e732 = passed.x;
        if (!((((_e724 - _e726) <= widest) && ((_e730 - _e732) <= widest)))) {
            S1_Evidence _e737 = unknown();
            return _e737;
        }
        float _e739 = seen.x;
        float _e741 = seen.y;
        vec2 _e745 = seen;
        float _e747 = passed.x;
        float _e749 = passed.y;
        return S1_Evidence(vec4(((_e739 + _e741) * 0.5), _e745, ((_e747 + _e749) * 0.5)), uvec4(1u, 2u, 1u, 0u));
    }
}

)")),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) readonly buffer Block5 { S1_Ray b_short_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 6) readonly buffer Block6 { S1_Evidence b_short_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 7) buffer Block7 { uint b_decisions[]; };

)"),
NEMI_COMPUTE_GLSL((R"(S1_Evidence look_buf0_(Params params, vec4 ray_from, vec4 ray_way) {
    vec3 from = vec3(0.0);
    vec3 way = vec3(0.0);
    float way_length = 1.0;
    float plane_error = 0.0;
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    uint depth = 1u;
    uint visits = 0u;
    uint base = 0u;
    bool in_copy = false;
    bool found = false;
    bool unsure = false;
    float best = 0.0;
    vec2 seen = vec2(1.0);
    vec2 passed = vec2(1.0);
    int layers = 0;
    bool local_2 = false;
    bool local_3 = false;
    float low = 0.0;
    float high = 0.0;
    bool meets = false;
    int k = 0;
    bool local_4 = false;
    bool local_5 = false;
    uint j = 0u;
    bool local_6 = false;
    bool local_7 = false;
    bool local_8 = false;
    bool local_9 = false;
    bool local_10 = false;
    float start = ray_way.w;
    float end = ray_from.w;
    float error = params.settings.x;
    float edge = params.settings.z;
    vec3 world_from = (ray_from.xyz - params.origin.xyz);
    vec3 world_way = ray_way.xyz;
    from = world_from;
    way = world_way;
    plane_error = error;
    stack[0] = params.tree.x;
    best = end;
    while(true) {
        uint _e106 = depth;
        if ((_e106 > 0u)) {
        } else {
            break;
        }
        {
            {
                bool _e109 = in_copy;
                uint _e110 = depth;
                uint _e111 = base;
                if ((_e109 && (_e110 == _e111))) {
                    in_copy = false;
                    from = world_from;
                    way = world_way;
                    way_length = 1.0;
                    plane_error = error;
                }
            }
            uint _e116 = visits;
            if ((_e116 >= params.counts.w)) {
                S1_Evidence _e120 = unknown();
                return _e120;
            }
            uint _e121 = visits;
            visits = (_e121 + 1u);
            uint _e124 = depth;
            depth = (_e124 - 1u);
            uint _e127 = depth;
            uint id_1 = stack[_e127];
            if ((id_1 >= params.counts.z)) {
                S1_Evidence _e133 = unknown();
                return _e133;
            }
            S1_Node n_5_ = b_nodes[id_1];
            if ((((n_5_.low.x <= n_5_.high.x) && (n_5_.low.y <= n_5_.high.y)) && (n_5_.low.z <= n_5_.high.z))) {
                bool _e159 = within(n_5_.low.xyz, 1000001.0);
                local_2 = _e159;
            } else {
                local_2 = false;
            }
            bool _e161 = local_2;
            if (_e161) {
                bool _e167 = within(n_5_.high.xyz, 1000001.0);
                local_3 = _e167;
            } else {
                local_3 = false;
            }
            bool _e169 = local_3;
            if (!(_e169)) {
                S1_Evidence _e171 = unknown();
                return _e171;
            }
            low = start;
            high = end;
            meets = true;
            k = 0;
            bool loop_init = true;
            while(true) {
                if (!loop_init) {
                    int _e243 = k;
                    k = (_e243 + 1);
                }
                loop_init = false;
                int _e179 = k;
                if ((_e179 < 3)) {
                } else {
                    break;
                }
                {
                    int _e182 = k;
                    float a = (n_5_.low[_e182] - params.origin.w);
                    int _e188 = k;
                    float b = (n_5_.high[_e188] + params.origin.w);
                    int _e193 = k;
                    float _e195 = way[_e193];
                    if ((_e195 == 0.0)) {
                        int _e198 = k;
                        float _e200 = from[_e198];
                        if (!((_e200 < a))) {
                            int _e205 = k;
                            float _e207 = from[_e205];
                            local_4 = (_e207 > b);
                        } else {
                            local_4 = true;
                        }
                        bool _e210 = local_4;
                        if (_e210) {
                            meets = false;
                        }
                    } else {
                        int _e212 = k;
                        float _e214 = from[_e212];
                        int _e216 = k;
                        float _e218 = way[_e216];
                        float x_1 = ((a - _e214) / _e218);
                        int _e220 = k;
                        float _e222 = from[_e220];
                        int _e224 = k;
                        float _e226 = way[_e224];
                        float y = ((b - _e222) / _e226);
                        bool _e228 = finite(x_1);
                        if (_e228) {
                            bool _e231 = finite(y);
                            local_5 = _e231;
                        } else {
                            local_5 = false;
                        }
                        bool _e233 = local_5;
                        if (!(_e233)) {
                            S1_Evidence _e235 = unknown();
                            return _e235;
                        }
                        float _e236 = low;
                        low = max(_e236, min(x_1, y));
                        float _e239 = high;
                        high = min(_e239, max(x_1, y));
                    }
                }
            }
            bool _e245 = meets;
            float _e247 = low;
            float _e248 = high;
            if ((!(_e245) || (_e247 > _e248))) {
                continue;
            }
            uint first = n_5_.links.x;
            uint count = n_5_.links.y;
            {
                if ((~(n_5_.links.y) == 0u)) {
                    bool _e260 = in_copy;
                    uint _e275 = depth;
                    if (((((_e260 || (first >= params.tree.y)) || (n_5_.links.z >= params.counts.z)) || (n_5_.links.z == id_1)) || (_e275 >= 64u))) {
                        S1_Evidence _e279 = unknown();
                        return _e279;
                    }
                    S1_Place place = b_places[first];
                    if (!((((place.facts.y == 1.0) && (place.facts.x >= 1.0)) && (place.facts.x <= 129.0)))) {
                        S1_Evidence _e298 = unknown();
                        return _e298;
                    }
                    from = vec3((dot(place.x.xyz, world_from) + place.x.w), (dot(place.y.xyz, world_from) + place.y.w), (dot(place.z.xyz, world_from) + place.z.w));
                    way = vec3(dot(place.x.xyz, world_way), dot(place.y.xyz, world_way), dot(place.z.xyz, world_way));
                    vec3 _e328 = way;
                    way_length = length(_e328);
                    plane_error = (error * place.facts.x);
                    vec3 _e333 = from;
                    bool _e335 = within(_e333, 1000000.0);
                    float _e336 = way_length;
                    float _e340 = way_length;
                    float _e344 = plane_error;
                    float _e348 = plane_error;
                    if (!(((((_e335 && (_e336 >= 0.007751938)) && (_e340 <= 129.0)) && (_e344 >= 0.0)) && (_e348 <= 1000000.0)))) {
                        S1_Evidence _e353 = unknown();
                        return _e353;
                    }
                    in_copy = true;
                    uint _e355 = depth;
                    base = _e355;
                    uint _e356 = depth;
                    stack[_e356] = n_5_.links.z;
                    uint _e360 = depth;
                    depth = (_e360 + 1u);
                    continue;
                }
            }
            if ((count == 0u)) {
                uint _e365 = depth;
                if (((((_e365 > 62u) || (n_5_.links.z >= params.counts.z)) || (n_5_.links.w >= params.counts.z)) || (n_5_.links.z == n_5_.links.w))) {
                    S1_Evidence _e386 = unknown();
                    return _e386;
                }
                uint _e387 = depth;
                stack[_e387] = n_5_.links.z;
                uint _e391 = depth;
                stack[(_e391 + 1u)] = n_5_.links.w;
                uint _e397 = depth;
                depth = (_e397 + 2u);
                continue;
            }
            if ((((count > 8u) || (first >= params.counts.y)) || (count > (params.counts.y - first)))) {
                S1_Evidence _e411 = unknown();
                return _e411;
            }
            {
                bool _e412 = in_copy;
                if (!(_e412)) {
                    S1_Evidence _e414 = unknown();
                    return _e414;
                }
            }
            uint j_end6_ = (first + count);
            j = first;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    uint _e572 = j;
                    j = (_e572 + 1u);
                }
                loop_init_1 = false;
                uint _e417 = j;
                if ((_e417 < j_end6_)) {
                } else {
                    break;
                }
                {
                    uint _e420 = j;
                    S1_Triangle t = b_triangles[_e420];
                    if ((params.tree.w >= 3u)) {
                        if (((t.a.w != 1.0) || (t.b.w != 1.0))) {
                            S1_Evidence _e436 = unknown();
                            return _e436;
                        }
                        {
                            if ((t.c.w != 1.0)) {
                                S1_Evidence _e441 = unknown();
                                return _e441;
                            }
                        }
                    }
                    vec3 a_1 = (t.b.xyz - t.a.xyz);
                    vec3 b_1 = (t.c.xyz - t.a.xyz);
                    vec3 _e452 = way;
                    vec3 h = cross(_e452, b_1);
                    vec3 normal = cross(a_1, b_1);
                    float area = length(normal);
                    float det = dot(a_1, h);
                    if ((area > 0.0)) {
                        bool _e461 = finite(area);
                        local_6 = _e461;
                    } else {
                        local_6 = false;
                    }
                    bool _e463 = local_6;
                    if (_e463) {
                        bool _e466 = finite(det);
                        local_7 = _e466;
                    } else {
                        local_7 = false;
                    }
                    bool _e468 = local_7;
                    if (!(_e468)) {
                        S1_Evidence _e470 = unknown();
                        return _e470;
                    }
                    vec3 _e471 = from;
                    vec3 s = (_e471 - t.a.xyz);
                    float _e479 = way_length;
                    if ((abs(det) <= ((params.settings.w * area) * _e479))) {
                        vec3 _e482 = way;
                        float p0_ = (dot((s + (_e482 * start)), normal) / area);
                        vec3 _e487 = way;
                        float p1_ = (dot((s + (_e487 * end)), normal) / area);
                        bool _e492 = finite(p0_);
                        if (_e492) {
                            bool _e495 = finite(p1_);
                            local_8 = _e495;
                        } else {
                            local_8 = false;
                        }
                        bool _e497 = local_8;
                        if (!(_e497)) {
                            S1_Evidence _e499 = unknown();
                            return _e499;
                        }
)"
R"(                        float _e500 = plane_error;
                        float _e502 = plane_error;
                        float _e506 = plane_error;
                        float _e508 = plane_error;
                        if ((((p0_ <= _e500) && (p1_ >= -(_e502))) || ((p1_ <= _e506) && (p0_ >= -(_e508))))) {
                            unsure = true;
                        }
                        continue;
                    }
                    vec3 q = cross(s, a_1);
                    float u = (dot(s, h) / det);
                    vec3 _e517 = way;
                    float v_1 = (dot(_e517, q) / det);
                    float hit = (dot(b_1, q) / det);
                    bool _e522 = finite(u);
                    if (_e522) {
                        bool _e525 = finite(v_1);
                        local_9 = _e525;
                    } else {
                        local_9 = false;
                    }
                    bool _e527 = local_9;
                    if (_e527) {
                        bool _e530 = finite(hit);
                        local_10 = _e530;
                    } else {
                        local_10 = false;
                    }
                    bool _e532 = local_10;
                    if (!(_e532)) {
                        S1_Evidence _e534 = unknown();
                        return _e534;
                    }
                    float w = ((1.0 - u) - v_1);
                    if ((((((u < -(edge)) || (v_1 < -(edge))) || (w < -(edge))) || (hit < (start - error))) || (hit > (end + error)))) {
                        continue;
                    }
                    if ((((((u <= edge) || (v_1 <= edge)) || (w <= edge)) || (hit < (start + error))) || (hit > (end - error)))) {
                        unsure = true;
                        continue;
                    }
                    bool _e565 = found;
                    float _e567 = best;
                    if ((!(_e565) || (hit < _e567))) {
                        best = hit;
                        found = true;
                    }
                }
            }
        }
    }
    bool _e574 = unsure;
    if (_e574) {
        S1_Evidence _e575 = unknown();
        return _e575;
    }
    bool _e577 = found;
    if (!(_e577)) {
        return S1_Evidence(vec4(0.0), uvec4(1u, 0u, 0u, 0u));
    }
    float _e587 = best;
    float near = max(start, (_e587 - error));
    float _e590 = best;
    float far = min(end, (_e590 + error));
    if (!(((far - near) <= params.settings.y))) {
        S1_Evidence _e598 = unknown();
        return _e598;
    }
    return S1_Evidence(vec4((near + ((far - near) * 0.5)), 0.0, 0.0, 0.0), uvec4(1u, 1u, 1u, 0u));
}

)")),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    bool local = false;
    bool local_1 = false;
    Params params_1 = b_params;
    uint i = id.x;
    if ((i >= params_1.counts.x)) {
        return;
    }
    S1_Evidence _e9 = unknown();
    b_results[i] = _e9;
    {
        b_decisions[i] = 0u;
    }
    bool _e15 = right_kind(params_1.tree.w);
    if (!(_e15)) {
        return;
    }
    vec4 from_1 = b_rays[i].from;
    vec4 way_1 = b_rays[i].way;
    float long_ = length(way_1.xyz);
    if ((((((long_ > 0.999) && (long_ < 1.001)) && (way_1.w >= 0.0)) && (from_1.w > way_1.w)) && (from_1.w <= 1000000.0))) {
        bool _e51 = within((from_1.xyz - params_1.origin.xyz), 1000000.0);
        local = _e51;
    } else {
        local = false;
    }
    bool _e53 = local;
    if (!(_e53)) {
        return;
    }
    {
        S1_Ray other = b_short_rays[i];
        S1_Evidence answer = b_short_results[i];
        float hit_1 = answer.distance_.x;
        float cut = other.from.w;
        bool same = (((((((other.way.x == way_1.x) && (other.way.y == way_1.y)) && (other.way.z == way_1.z)) && (other.way.w == way_1.w)) && (other.from.x == from_1.x)) && (other.from.y == from_1.y)) && (other.from.z == from_1.z));
        bool tried = ((same && (cut > way_1.w)) && (cut < from_1.w));
        b_decisions[i] = uint((tried ? 3 : 1));
        if ((((((tried && (answer.validity.x == 1u)) && (answer.validity.y == 1u)) && (answer.validity.z == 1u)) && (answer.validity.w == 0u)) && (hit_1 > way_1.w))) {
            local_1 = ((cut - hit_1) > ((2.0 * params_1.settings.x) + (1e-5 * max(1.0, abs(hit_1)))));
        } else {
            local_1 = false;
        }
        bool _e149 = local_1;
        if (_e149) {
            b_decisions[i] = 2u;
            b_results[i] = answer;
            return;
        }
    }
    S1_Evidence _e157 = look_buf0_(params_1, from_1, way_1);
    b_results[i] = _e157;
    return;
}

)")};

inline Kernel trace() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}), 4};
}

inline Kernel traceCopies() {
    return {joined(kMetal, {0, 1, 2, 3, 14, 4, 5, 6, 15, 8, 9, 10, 11, 16, 17, 18}),
            joined(kGlsl, {0, 12, 2, 3, 4, 13, 5, 6, 14, 8, 9, 15, 11}), 5};
}

inline Kernel traceHoles() {
    return {joined(kMetal, {0, 1, 2, 19, 20, 3, 4, 5, 6, 21, 8, 9, 10, 11, 22, 23, 24, 25, 26, 27, 28}),
            joined(kGlsl, {0, 16, 2, 3, 4, 17, 18, 5, 6, 19, 8, 9, 20, 21, 22, 23, 24, 25, 26}), 6};
}

inline Kernel traceCopiesHoles() {
    return {joined(kMetal, {0, 1, 2, 19, 20, 3, 14, 4, 5, 6, 29, 8, 9, 10, 11, 16, 22, 23, 24, 25, 26, 30, 31}),
            joined(kGlsl, {0, 27, 2, 3, 4, 13, 28, 29, 5, 6, 30, 8, 9, 20, 21, 22, 23, 24, 31, 26}), 7};
}

inline Kernel traceThrough() {
    return {joined(kMetal, {0, 1, 2, 19, 20, 3, 4, 5, 6, 32, 8, 9, 10, 11, 22, 23, 24, 33, 34, 25, 35, 36, 28}),
            joined(kGlsl, {0, 16, 2, 3, 4, 17, 18, 5, 6, 32, 8, 9, 20, 21, 22, 33, 34, 23, 35, 36, 26}), 6};
}

inline Kernel traceCopiesThrough() {
    return {joined(kMetal, {0, 1, 2, 19, 20, 3, 14, 4, 5, 6, 37, 8, 9, 10, 11, 16, 22, 23, 24, 33, 34, 25, 35, 38, 31}),
            joined(kGlsl, {0, 27, 2, 3, 4, 13, 28, 29, 5, 6, 37, 8, 9, 20, 21, 22, 33, 34, 23, 35, 38, 26}), 7};
}

inline Kernel traceHint() {
    return {joined(kMetal, {0, 1, 2, 3, 14, 4, 5, 6, 15, 8, 9, 10, 11, 16, 17, 39}),
            joined(kGlsl, {0, 12, 2, 3, 4, 13, 39, 40, 41, 5, 6, 14, 8, 9, 42, 43}), 8};
}

} // namespace nemi::compute::ao_trace
