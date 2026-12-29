// Made by tools/fledge/shaders.py from luma_rays.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::luma_rays {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Node {
    float4 low;
    float4 high;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(struct Triangle {
    float4 a;
    float4 b;
    float4 c;
    float4 albedo;
};

)"),
NEMI_MSL_SOURCE(R"(struct Rays {
    uint4 count;
};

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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float trace_buf0(const device Node* nodes, const device Triangle* triangles, uint count, float3 from, float3 way, float limit, float2 cone, bool any_) {
    float best = limit;
    if (count == 0u) {
        return best;
    }
    uint head = head_of(count);
    float padding = 0.0f;
    uint stack[64];
    for (int i_2 = 0; i_2 < 64; i_2++) { stack[i_2] = uint(0); }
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
        for (uint j = info.z, j_end3 = (info.z + info.w); j < j_end3; j++) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool usable_buf1(const device Node* nodes, uint count, uint2 sizes) {
    return true;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Triangle* triangles [[buffer(0)]], const device Node* nodes [[buffer(1)]], const device float4* rays [[buffer(2)]], device float* distance_ [[buffer(3)]], constant Rays& params [[buffer(8)]]) {
    if (id.x >= params.count.y) {
        return;
    }
    float4 from = rays[id.x * 2u];
    float4 way = rays[(id.x * 2u) + 1u];
    float best = from.w;
    if (usable_buf1(nodes, params.count.x, params.count.zw)) {
        best = trace_buf0(nodes, triangles, params.count.x, from.xyz, way.xyz, from.w, float2(way.w), false);
    }
    distance_[id.x] = best;
}

)"),
NEMI_MSL_SOURCE(R"(struct Heights {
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
NEMI_MSL_SOURCE(R"(struct Raised {
    float raised;
    float most;
    bool grains;
    bool on_heights;
    Heights d;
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
NEMI_MSL_SOURCE(R"(struct Axes {
    float3 u;
    float3 v;
    bool ok;
};

)"),
NEMI_MSL_SOURCE(R"(struct Meeting {
    float3 way;
    float2 uv;
    bool ok;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float wide_at(float2 cone, float hit, float limit) {
    return mix(cone.x, cone.y, clamp(hit / max(limit, 1e-6f), 0.0f, 1.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool real(float x) {
    return (as_type<uint>(x) & 2147483647u) <= 2139095039u;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Heights no_heights() {
    return Heights{0u, 0u, 0u, 0u, 0u, 0u, float2(0.0f), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, false};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Raised flat() {
    return Raised{0.0f, 1e30f, false, false, no_heights(), int2(0, 0), float2(0.0f), float2(0.0f), float2(0.0f), float2(0.0f), float3(0.0f), 0.0f, 0.0f, 0.0f};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool real3(float3 v) {
    return (real(v.x) && real(v.y)) && real(v.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Axes axes(float3 e1, float3 e2, float2 du, float2 dv, float3 normal) {
    Axes none = Axes{float3(0.0f), float3(0.0f), false};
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
    return Axes{u, v, true};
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint word_buf0(const device Node* nodes, uint head, uint i) {
    return nodes[(head + 1u) + i / 4u].info[int(i % 4u)];
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint byte_of_buf1(const device Node* nodes, uint head, uint base, uint i) {
    return (word_buf0(nodes, head, base + i / 4u) >> (8u * (i % 4u))) & 255u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float height_buf2(const device Node* nodes, uint head, Heights d, int x, int y) {
    uint i = ((uint(wrapped(y, int(d.high), true)) * d.wide) + uint(wrapped(x, int(d.wide), true))) * (d.encoding + 1u);
    uint first = byte_of_buf1(nodes, head, d.data, i);
    if (d.encoding == 0u) {
        return clamp((float(first) * (1.0f / 255.0f) * 2.0f - 1.0f) * d.bound, -d.bound, d.bound);
    }
    int code = int((first << 8) | byte_of_buf1(nodes, head, d.data, i + 1u)) - 32768;
    return clamp(float(clamp(code, -32767, 32767)) * (d.bound / 32767.0f), -d.bound, d.bound);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float smooth_height_buf3(const device Node* nodes, uint head, Heights d, float2 uv) {
    float2 place = fract(uv) * float2(float(d.wide), float(d.high)) - float2(0.5f);
    float2 low = floor(place);
    float2 f = place - low;
    int x = int(low.x);
    int y = int(low.y);
    float upper = mix(height_buf2(nodes, head, d, x, y), height_buf2(nodes, head, d, x + 1, y), f.x);
    return mix(upper, mix(height_buf2(nodes, head, d, x, y + 1), height_buf2(nodes, head, d, x + 1, y + 1), f.x), f.y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float with_grains_buf4(const device Node* nodes, uint head, Raised s) {
    Heights d = s.d;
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
    for (int i = 0, i_end2 = (wide.x * wide.y); i < i_end2; i++) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float number_buf5(const device Node* nodes, uint head, uint i) {
    return as_type<float>(word_buf0(nodes, head, i));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 pair_buf6(const device Node* nodes, uint head, uint i) {
    return float2(number_buf5(nodes, head, i), number_buf5(nodes, head, i + 1u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Meeting meeting_buf7(const device Node* nodes, uint head, uint at, float u, float v, float2 scale, float3 e1, float3 e2, float3 way) {
    Meeting none = Meeting{float3(0.0f), float2(0.0f), false};
    float2 a = pair_buf6(nodes, head, at + 1u);
    float2 b = pair_buf6(nodes, head, at + 3u);
    float2 c = pair_buf6(nodes, head, at + 5u);
    float3 face = cross(e1, e2);
    float n2 = dot(face, face);
    if ((!real(n2)) || (!(n2 > 1e-20f))) {
        return none;
    }
    float3 normal = face / sqrt(n2);
    Axes by = axes(e1, e2, (b - a) * scale, (c - a) * scale, normal);
    if (!by.ok) {
        return none;
    }
    float3 back = float3(dot(-way, by.u), dot(-way, by.v), dot(-way, normal));
    if (((!real3(back)) || (back.z < 0.6f)) || (abs(dot(back, back) - 1.0f) > 0.001f)) {
        return none;
    }
    return Meeting{back, a * (1.0f - u - v) + b * u + c * v, true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Raised over_plane_buf8(const device Node* nodes, uint head, uint triangle, float u, float v, float base, float limit, float2 cone, float3 e1, float3 e2, float3 way) {
    Raised s = flat();
    uint at = triangle * 12u;
    if (triangle >= nodes[head].info.y) {
        return s;
    }
    Meeting m = meeting_buf7(nodes, head, at, u, v, float2(1.0f), e1, e2, way);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float lifted_buf9(const device Node* nodes, uint head, uint triangle, float u, float v, float base, float limit, float padding, float2 cone, float3 corner, float3 e1, float3 e2, float3 way) {
    uint kind = ~word_buf0(nodes, head, triangle * 12u);
    Raised s = flat();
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float texel_buf10(const device Node* nodes, uint head, uint level_, int x, int y, uint flags) {
    uint wide = word_buf0(nodes, head, level_);
    int column = wrapped(x, int(wide), (flags & 4u) != 0u);
    int row = wrapped(y, int(word_buf0(nodes, head, level_ + 1u)), (flags & 8u) != 0u);
    return float(byte_of_buf1(nodes, head, word_buf0(nodes, head, level_ + 2u), (uint(row) * wide) + uint(column))) * (1.0f / 255.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float picture_buf11(const device Node* nodes, uint head, uint level_, float2 uv, uint flags) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool there_buf12(const device Node* nodes, uint head, uint triangle, float u, float v, float hit, float limit, float2 cone, float3 e1, float3 e2, float3 way) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float trace_buf13(const device Node* nodes, const device Triangle* triangles, uint count, float3 from, float3 way, float limit, float2 cone, bool any_) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool usable_buf14(const device Node* nodes, uint count, uint2 sizes) {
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
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Triangle* triangles [[buffer(0)]], const device Node* nodes [[buffer(1)]], const device float4* rays [[buffer(2)]], device float* distance_ [[buffer(3)]], constant Rays& params [[buffer(8)]]) {
    if (id.x >= params.count.y) {
        return;
    }
    float4 from = rays[id.x * 2u];
    float4 way = rays[(id.x * 2u) + 1u];
    float best = from.w;
    if (usable_buf14(nodes, params.count.x, params.count.zw)) {
        best = trace_buf13(nodes, triangles, params.count.x, from.xyz, way.xyz, from.w, float2(way.w), false);
    }
    distance_[id.x] = best;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool right_grains(Heights d) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float out_of_heights_buf9(const device Node* nodes, uint head, Heights d, float2 uv, float3 way, float fade, float farthest) {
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
    for (int i = 0, i_end3 = 64; i < i_end3; i++) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Heights heights_at_buf10(const device Node* nodes, uint head, uint at) {
    Heights d = no_heights();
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Raised over_heights_buf11(const device Node* nodes, uint head, uint triangle, float u, float v, float base, float limit, float2 cone, float3 e1, float3 e2, float3 way) {
    Raised s = flat();
    uint4 info = nodes[head].info;
    uint at = triangle * 12u;
    if (((triangle >= info.y) || (!inside(at, 12u, info.w))) || ((~word_buf0(nodes, head, at)) != 2u)) {
        return s;
    }
    Heights d = heights_at_buf10(nodes, head, word_buf0(nodes, head, at + 7u));
    if (!d.ok) {
        return s;
    }
    Meeting m = meeting_buf7(nodes, head, at, u, v, d.metric, e1, e2, way);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float lifted_buf12(const device Node* nodes, uint head, uint triangle, float u, float v, float base, float limit, float padding, float2 cone, float3 corner, float3 e1, float3 e2, float3 way) {
    uint kind = ~word_buf0(nodes, head, triangle * 12u);
    Raised s = flat();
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float texel_buf13(const device Node* nodes, uint head, uint level_, int x, int y, uint flags) {
    uint wide = word_buf0(nodes, head, level_);
    int column = wrapped(x, int(wide), (flags & 4u) != 0u);
    int row = wrapped(y, int(word_buf0(nodes, head, level_ + 1u)), (flags & 8u) != 0u);
    return float(byte_of_buf1(nodes, head, word_buf0(nodes, head, level_ + 2u), (uint(row) * wide) + uint(column))) * (1.0f / 255.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float picture_buf14(const device Node* nodes, uint head, uint level_, float2 uv, uint flags) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool there_buf15(const device Node* nodes, uint head, uint triangle, float u, float v, float hit, float limit, float2 cone, float3 e1, float3 e2, float3 way) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float trace_buf16(const device Node* nodes, const device Triangle* triangles, uint count, float3 from, float3 way, float limit, float2 cone, bool any_) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool usable_buf17(const device Node* nodes, uint count, uint2 sizes) {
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
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Triangle* triangles [[buffer(0)]], const device Node* nodes [[buffer(1)]], const device float4* rays [[buffer(2)]], device float* distance_ [[buffer(3)]], constant Rays& params [[buffer(8)]]) {
    if (id.x >= params.count.y) {
        return;
    }
    float4 from = rays[id.x * 2u];
    float4 way = rays[(id.x * 2u) + 1u];
    float best = from.w;
    if (usable_buf17(nodes, params.count.x, params.count.zw)) {
        best = trace_buf16(nodes, triangles, params.count.x, from.xyz, way.xyz, from.w, float2(way.w), false);
    }
    distance_[id.x] = best;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint head_of(uint count) {
    {
        return count + 1u;
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool usable_buf17(const device Node* nodes, uint count, uint2 sizes) {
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
NEMI_MSL_SOURCE(R"(struct Ground {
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
NEMI_MSL_SOURCE(R"(struct Slot {
    Heights d;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool detailed(Slot s, float2 p, float print, float travel) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float texel_buf12(const device Node* nodes, uint head, uint level_, int x, int y, uint flags) {
    uint wide = word_buf0(nodes, head, level_);
    int column = wrapped(x, int(wide), (flags & 4u) != 0u);
    int row = wrapped(y, int(word_buf0(nodes, head, level_ + 1u)), (flags & 8u) != 0u);
    return float(byte_of_buf1(nodes, head, word_buf0(nodes, head, level_ + 2u), (uint(row) * wide) + uint(column))) * (1.0f / 255.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float picture_buf13(const device Node* nodes, uint head, uint level_, float2 uv, uint flags) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float contrast_buf14(const device Node* nodes, uint head, Slot s, float2 uv) {
    uint low = uint(floor(s.level_));
    uint high = min(low + 1u, s.level_count - 1u);
    float a = picture_buf13(nodes, head, s.levels + (low * 4u), uv, 13u);
    if (high == low) {
        return a;
    }
    return mix(a, picture_buf13(nodes, head, s.levels + (high * 4u), uv, 13u), s.level_ - float(low));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 material_buf15(const device Node* nodes, uint head, Slot s, bool plain, bool blend, float2 p) {
    float2 uv = s.phase + turned(s.rows, p);
    float2 advance = floor(uv * 0.25f);
    float2 phase = uv - advance * 4.0f;
    uint2 corner = uint2(s.patch_.x + uint(int(advance.x)), s.patch_.y + uint(int(advance.y)));
    float2 f = float2(smoothstep(0.0f, 4.0f, phase.x), smoothstep(0.0f, 4.0f, phase.y));
    float h = 0.0f;
    float b = 0.0f;
    for (uint i = uint(0), i_end4 = 4u; i < i_end4; i++) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float field_buf16(const device Node* nodes, uint head, Slot a, Slot b, bool both, bool plain, float weight, float strength, float2 p, float bound) {
    float2 one = float2(0.0f);
    float2 two = float2(0.0f);
    for (int k = 0, k_end5 = select(1, 2, both); k < k_end5; k++) {
        Slot s = a;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Slot prepared_buf17(const device Node* nodes, uint head, Slot slot, uint scale, bool plain, float2 p, float print, float unsure) {
    Slot s = slot;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float out_of_ground_buf18(const device Node* nodes, uint head, Slot slot_a, Slot slot_b, bool both, bool plain, uint scale, float weight, float strength, float2 p, float3 way, float rise, float print, float unsure, float2 part, float spacing, float farthest) {
    Slot a = prepared_buf17(nodes, head, slot_a, scale, plain, p, print, unsure);
    if (!a.ok) {
        return 0.0f;
    }
    Slot b = a;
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
    for (int i_6 = 0; i_6 < 24; i_6++) { later[i_6] = float4(0.0f); }
    int waiting = 0;
    float above = -1.0f;
    for (int round_ = 0, round__end7 = 160; round_ < round__end7; round_++) {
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
                    float seen = select(select(-1.0f, now.x, now.z > error), now.y, now.w > error);
                    if (((seen > 0.0f) && (above > seen)) && (above - seen <= tolerance)) {
                        return seen;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Slot slot_at_buf19(const device Node* nodes, uint head, Ground g, uint index, uint turn, uint scale) {
    Slot s = Slot{no_heights(), 0u, index, 0u, 0u, 0u, float2(0.0f), float2(0.0f), int2(0, 0), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, float4(0.0f), float2(0.0f), uint2(0u, 0u), false};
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
        for (uint i = uint(0), i_end8 = s.level_count; i < i_end8; i++) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Ground ground_at_buf20(const device Node* nodes, uint head, uint at) {
    Ground g = Ground{0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, int2(0, 0), int2(0, 0), float2(0.0f), 0.0f, 0.0f, false};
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Raised over_ground_buf21(const device Node* nodes, uint head, uint triangle, float u, float v, float base, float limit, float2 cone, float3 corner, float3 e1, float3 e2, float3 way) {
    Raised s = flat();
    uint4 info = nodes[head].info;
    uint at = triangle * 12u;
    if (((triangle >= info.y) || (!inside(at, 12u, info.w))) || ((~word_buf0(nodes, head, at)) != 3u)) {
        return s;
    }
    Ground g = ground_at_buf20(nodes, head, word_buf0(nodes, head, at + 7u));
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
    Slot slot = slot_at_buf19(nodes, head, g, select(under, over, weight == 255u), turn, scale);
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
        Slot other = slot;
        if (both) {
            other = slot_at_buf19(nodes, head, g, over, turn, scale);
            if (!other.ok) {
                return s;
            }
        }
        s.raised = out_of_ground_buf18(nodes, head, slot, other, both, plain, scale, float(weight) / 255.0f, select(0.0f, g.strength, both), p, toward, up / normal.y, print, unsure, part, spacing, s.farthest);
        return s;
    }
    Heights d = slot.d;
    s.d = d;
    s.uv = slot.phase + turned(slot.rows, p);
    if ((slot.flags & 1u) != 0u) {
        float pitch = min(d.metric.x / float(d.wide), d.metric.y / float(d.high));
        if (((unsure >= pitch * 0.125f) || (!margin(part, d.bound / 0.6f + print + unsure, spacing))) || (!detailed(slot, p, print, d.bound / 0.6f))) {
            return s;
        }
        Axes by = axes(e1, e2, turned(slot.rows, e1.xz) * d.metric, turned(slot.rows, e2.xz) * d.metric, normal);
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
            Axes by = axes(e1, e2, e1.xz, e2.xz, normal);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float lifted_buf22(const device Node* nodes, uint head, uint triangle, float u, float v, float base, float limit, float padding, float2 cone, float3 corner, float3 e1, float3 e2, float3 way) {
    uint kind = ~word_buf0(nodes, head, triangle * 12u);
    Raised s = flat();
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool there_buf23(const device Node* nodes, uint head, uint triangle, float u, float v, float hit, float limit, float2 cone, float3 e1, float3 e2, float3 way) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float trace_buf24(const device Node* nodes, const device Triangle* triangles, uint count, float3 from, float3 way, float limit, float2 cone, bool any_) {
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
    for (int i_9 = 0; i_9 < 64; i_9++) { stack[i_9] = uint(0); }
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
        for (uint j = info.z, j_end10 = (info.z + info.w); j < j_end10; j++) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool usable_buf25(const device Node* nodes, uint count, uint2 sizes) {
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
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Triangle* triangles [[buffer(0)]], const device Node* nodes [[buffer(1)]], const device float4* rays [[buffer(2)]], device float* distance_ [[buffer(3)]], constant Rays& params [[buffer(8)]]) {
    if (id.x >= params.count.y) {
        return;
    }
    float4 from = rays[id.x * 2u];
    float4 way = rays[(id.x * 2u) + 1u];
    float best = from.w;
    if (usable_buf25(nodes, params.count.x, params.count.zw)) {
        best = trace_buf24(nodes, triangles, params.count.x, from.xyz, way.xyz, from.w, float2(way.w), false);
    }
    distance_[id.x] = best;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool usable_buf25(const device Node* nodes, uint count, uint2 sizes) {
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

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Node {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
    vec4 albedo;
};
struct Rays {
    uvec4 count;
};
layout(std430, binding = 0) readonly buffer Block0 { Triangle b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { vec4 b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { float b_distance_[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Rays b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uint head_of(uint count) {
    return count;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool crosses(vec3 from, vec3 way, vec3 low, vec3 high, float far) {
    float entry = 0.0;
    float leave = 0.0;
    int axis = 0;
    bool local = false;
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
            float q = from[_e25];
            int _e27 = axis;
            float v = way[_e27];
            if ((abs(v) < 1e-10)) {
                int _e32 = axis;
                if (!((q < low[_e32]))) {
                    int _e38 = axis;
                    local = (q > high[_e38]);
                } else {
                    local = true;
                }
                bool _e42 = local;
                if (_e42) {
                    return false;
                }
                continue;
            }
            int _e44 = axis;
            float a = ((low[_e44] - q) / v);
            int _e48 = axis;
            float b = ((high[_e48] - q) / v);
            float _e52 = entry;
            entry = max(_e52, min(a, b));
            float _e55 = leave;
            leave = min(_e55, max(a, b));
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
NEMI_COMPUTE_GLSL(R"(float trace_buf0_(uint count_1, vec3 from_1, vec3 way_1, float limit, vec2 cone, bool any_) {
    float best_1 = 0.0;
    float padding = 0.0;
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    int depth = 1;
    uint j = 0u;
    float hit = 0.0;
    best_1 = limit;
    if ((count_1 == 0u)) {
        float _e9 = best_1;
        return _e9;
    }
    uint _e10 = head_of(count_1);
    while(true) {
        int _e82 = depth;
        if ((_e82 > 0)) {
        } else {
            break;
        }
        {
            int _e85 = depth;
            depth = (_e85 - 1);
            int _e88 = depth;
            uint i = stack[_e88];
            if ((i >= count_1)) {
                continue;
            }
            vec4 _e95 = b_nodes[i].low;
            vec4 _e100 = b_nodes[i].high;
            float _e102 = best_1;
            float _e103 = padding;
            bool _e105 = crosses(from_1, way_1, _e95.xyz, _e100.xyz, (_e102 + _e103));
            if (!(_e105)) {
                continue;
            }
            uvec4 info = b_nodes[i].info;
            if ((info.w == 0u)) {
                bool two = (~(info.y) != 0u);
                int _e118 = depth;
                if (((_e118 + (two ? 2 : 1)) <= 64)) {
                    if (two) {
                        int _e125 = depth;
                        stack[_e125] = info.y;
                        int _e128 = depth;
                        depth = (_e128 + 1);
                    }
                    int _e131 = depth;
                    stack[_e131] = info.x;
                    int _e134 = depth;
                    depth = (_e134 + 1);
                }
                continue;
            }
            uint j_end3_ = (info.z + info.w);
            j = info.z;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    uint _e213 = j;
                    j = (_e213 + 1u);
                }
                loop_init_1 = false;
                uint _e143 = j;
                if ((_e143 < j_end3_)) {
                } else {
                    break;
                }
                {
                    uint _e146 = j;
                    vec4 _e149 = b_triangles[_e146].a;
                    vec3 corner = _e149.xyz;
                    uint _e152 = j;
                    vec4 _e155 = b_triangles[_e152].b;
                    vec3 e1_ = (_e155.xyz - corner);
                    uint _e159 = j;
                    vec4 _e162 = b_triangles[_e159].c;
                    vec3 e2_ = (_e162.xyz - corner);
                    vec3 p = cross(way_1, e2_);
                    float det = dot(e1_, p);
                    if ((abs(det) < 1e-10)) {
                        continue;
                    }
                    float inverse_ = (1.0 / det);
                    vec3 s = (from_1 - corner);
                    float u = (dot(s, p) * inverse_);
                    if (((u < -5e-7) || (u > 1.0000005))) {
                        continue;
                    }
                    vec3 q_1 = cross(s, e1_);
                    float v_1 = (dot(way_1, q_1) * inverse_);
                    if (((v_1 < -5e-7) || ((u + v_1) > 1.0000005))) {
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
NEMI_COMPUTE_GLSL(R"(bool usable_buf1_(uint count_2, uvec2 sizes) {
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    float best = 0.0;
    Rays params = b_params;
    if ((id.x >= params.count.y)) {
        return;
    }
    vec4 from_2 = b_rays[(id.x * 2u)];
    vec4 way_2 = b_rays[((id.x * 2u) + 1u)];
    best = from_2.w;
    bool _e27 = usable_buf1_(params.count.x, params.count.zw);
    if (_e27) {
        float _e36 = trace_buf0_(params.count.x, from_2.xyz, way_2.xyz, from_2.w, vec2(way_2.w), false);
        best = _e36;
    }
    float _e40 = best;
    b_distance_[id.x] = _e40;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Node {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct Heights {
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
struct Raised {
    float raised;
    float most;
    bool grains;
    bool on_heights;
    Heights d;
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
struct Axes {
    vec3 u;
    vec3 v;
    bool ok;
};
struct Meeting {
    vec3 way;
    vec2 uv;
    bool ok;
};
struct Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
    vec4 albedo;
};
struct Rays {
    uvec4 count;
};
layout(std430, binding = 0) readonly buffer Block0 { Triangle b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(bool crosses(vec3 from, vec3 way, vec3 low, vec3 high, float far) {
    float entry = 0.0;
    float leave = 0.0;
    int axis = 0;
    bool local = false;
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
            float q = from[_e25];
            int _e27 = axis;
            float v_7 = way[_e27];
            if ((abs(v_7) < 1e-10)) {
                int _e32 = axis;
                if (!((q < low[_e32]))) {
                    int _e38 = axis;
                    local = (q > high[_e38]);
                } else {
                    local = true;
                }
                bool _e42 = local;
                if (_e42) {
                    return false;
                }
                continue;
            }
            int _e44 = axis;
            float a_1 = ((low[_e44] - q) / v_7);
            int _e48 = axis;
            float b = ((high[_e48] - q) / v_7);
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
NEMI_COMPUTE_GLSL(R"(float wide_at(vec2 cone, float hit, float limit) {
    return mix(cone.x, cone.y, clamp((hit / max(limit, 1e-6)), 0.0, 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool real(float x) {
    return ((floatBitsToUint(x) & 2147483647u) <= 2139095039u);
}

)"),
NEMI_COMPUTE_GLSL(R"(float level_of(vec3 e1_, vec3 e2_, vec3 way_1, vec2 du, vec2 dv, vec2 size, float hit_1, float limit_1, vec2 cone_1) {
    vec3 n_1 = cross(e1_, e2_);
    float n2_ = dot(n_1, n_1);
    if ((n2_ <= 1e-20)) {
        return 0.0;
    }
    vec3 gu = (((cross(e2_, n_1) * du.x) + (cross(n_1, e1_) * dv.x)) / vec3(n2_));
    vec3 gv = (((cross(e2_, n_1) * du.y) + (cross(n_1, e1_) * dv.y)) / vec3(n2_));
    float slant = max((abs(dot(n_1, way_1)) / sqrt(n2_)), 0.1);
    float _e45 = wide_at(vec2(max(cone_1.x, 0.0), max(cone_1.y, 0.0)), hit_1, limit_1);
    float rho = (((_e45 * 2.0) * max((length(gu) * size.x), (length(gv) * size.y))) / slant);
    bool _e57 = real(rho);
    if (!(_e57)) {
        return 32.0;
    }
    return log2(max(1.0, rho));
}

)"),
NEMI_COMPUTE_GLSL(R"(int wrapped(int i, int n, bool repeats) {
    if (!(repeats)) {
        return min(max(i, 0), (n - 1));
    }
    int m = (i - n * (i / n));
    return ((m < 0) ? (m + n) : m);
}

)"),
NEMI_COMPUTE_GLSL(R"(Raised flat_() {
    return Raised(0.0, 1e30, false, false, Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), ivec2(0, 0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), 0.0, 0.0, 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool real3_(vec3 v) {
    bool local_1 = false;
    bool local_2 = false;
    bool _e2 = real(v.x);
    if (_e2) {
        bool _e6 = real(v.y);
        local_1 = _e6;
    } else {
        local_1 = false;
    }
    bool _e8 = local_1;
    if (_e8) {
        bool _e12 = real(v.z);
        local_2 = _e12;
    } else {
        local_2 = false;
    }
    bool _e14 = local_2;
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(Axes axes(vec3 e1_1, vec3 e2_1, vec2 du_1, vec2 dv_1, vec3 normal) {
    bool local_3 = false;
    Axes none = Axes(vec3(0.0), vec3(0.0), false);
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
        local_3 = !(_e49);
    } else {
        local_3 = true;
    }
    bool _e52 = local_3;
    if ((((_e52 || (abs((dot(across, across) - 1.0)) > 0.02)) || (abs((dot(along, along) - 1.0)) > 0.02)) || (abs(dot(across, along)) > 0.02))) {
        return none;
    }
    vec3 u_4 = normalize(across);
    vec3 v_8 = normalize((along - (u_4 * dot(u_4, along))));
    if ((abs(dot(normalize(cross(u_4, v_8)), normal)) < 0.995)) {
        return none;
    }
    return Axes(u_4, v_8, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool real2_(vec2 v_1) {
    bool local_4 = false;
    bool _e2 = real(v_1.x);
    if (_e2) {
        bool _e6 = real(v_1.y);
        local_4 = _e6;
    } else {
        local_4 = false;
    }
    bool _e8 = local_4;
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(float largest(vec2 v_2) {
    return max(abs(v_2.x), abs(v_2.y));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint mixed(uint a) {
    uint x_1 = 0u;
    x_1 = a;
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
NEMI_COMPUTE_GLSL(R"(float random(uint seed, ivec2 cell, uint channel) {
    uint _e5 = mixed(uint(cell.x));
    uint _e11 = mixed((uint(cell.y) ^ 2839729435u));
    uint _e13 = mixed(channel);
    uint _e15 = mixed((((seed ^ _e5) ^ _e11) ^ _e13));
    return (float((_e15 >> 8u)) * 5.960465e-8);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint word_buf0_(uint head, uint i_1) {
    uint _e14 = b_nodes[((head + 1u) + (i_1 / 4u))].info[int((i_1 - 4u * (i_1 / 4u)))];
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint byte_of_buf1_(uint head_1, uint base, uint i_2) {
    uint _e6 = word_buf0_(head_1, (base + (i_2 / 4u)));
    return ((_e6 >> uint((8u * (i_2 - 4u * (i_2 / 4u))))) & 255u);
}

)"),
NEMI_COMPUTE_GLSL(R"(float height_buf2_(uint head_2, Heights d, int x_2, int y) {
    int _e7 = wrapped(y, int(d.high), true);
    int _e14 = wrapped(x_2, int(d.wide), true);
    uint i_6 = (((uint(_e7) * d.wide) + uint(_e14)) * (d.encoding + 1u));
    uint _e22 = byte_of_buf1_(head_2, d.data, i_6);
    if ((d.encoding == 0u)) {
        return clamp(((((float(_e22) * 0.003921569) * 2.0) - 1.0) * d.bound), -(d.bound), d.bound);
    }
    uint _e44 = byte_of_buf1_(head_2, d.data, (i_6 + 1u));
    int code = (int(((_e22 << 8u) | _e44)) - 32768);
    return clamp((float(min(max(code, -32767), 32767)) * (d.bound / 32767.0)), -(d.bound), d.bound);
}

)"),
NEMI_COMPUTE_GLSL(R"(float smooth_height_buf3_(uint head_3, Heights d_1, vec2 uv) {
    vec2 place = ((fract(uv) * vec2(float(d_1.wide), float(d_1.high))) - vec2(0.5));
    vec2 low_2 = floor(place);
    vec2 f = (place - low_2);
    int x_4 = int(low_2.x);
    int y_2 = int(low_2.y);
    float _e19 = height_buf2_(head_3, d_1, x_4, y_2);
    float _e22 = height_buf2_(head_3, d_1, (x_4 + 1), y_2);
    float upper = mix(_e19, _e22, f.x);
    float _e27 = height_buf2_(head_3, d_1, x_4, (y_2 + 1));
    float _e32 = height_buf2_(head_3, d_1, (x_4 + 1), (y_2 + 1));
    return mix(upper, mix(_e27, _e32, f.x), f.y);
}

)"),
NEMI_COMPUTE_GLSL(R"(float with_grains_buf4_(uint head_4, Raised s) {
    bool local_5 = false;
    ivec2 low_1 = ivec2(-1, -1);
    ivec2 wide = ivec2(3, 3);
    bool local_6 = false;
    float best_1 = 0.0;
    int i_3 = 0;
    bool local_7 = false;
    float z = 0.0;
    float h = 0.0;
    bool local_8 = false;
    Heights d_2 = s.d;
    float ground = s.raised;
    bool _e5 = real2_(s.lattice);
    if (!(!(_e5))) {
        float _e11 = largest(s.lattice);
        local_5 = (_e11 >= 1048576.0);
    } else {
        local_5 = true;
    }
    bool _e15 = local_5;
    if (_e15) {
        return ground;
    }
    float _e20 = largest(s.lattice);
    float print = max(max((s.print / d_2.cell), (_e20 * 2.3841858e-7)), 1e-8);
    float tall = ((d_2.grain / d_2.cell) * smoothstep(2.0, 8.0, ((d_2.large / d_2.cell) / print)));
    if (!((tall > 1e-6))) {
        return ground;
    }
    vec2 corner_1 = floor(s.lattice);
    vec2 part = (s.lattice - corner_1);
    float total = (d_2.bound / d_2.cell);
    float farthest = (s.farthest / d_2.cell);
    if (s.on_heights) {
        vec2 sweep = (s.way.xy * min(farthest, (min(total, ((total * s.fade) + tall)) / s.way.z)));
        bool _e70 = real2_(sweep);
        if (!(!(_e70))) {
            float _e75 = largest(sweep);
            local_6 = (_e75 > 64.0);
        } else {
            local_6 = true;
        }
        bool _e79 = local_6;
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
    best_1 = (ground / d_2.cell);
    int _e149 = wide.x;
    int _e151 = wide.y;
    int i_end2_ = (_e149 * _e151);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e363 = i_3;
            i_3 = (_e363 + 1);
        }
        loop_init_1 = false;
        int _e155 = i_3;
        if ((_e155 < i_end2_)) {
        } else {
            break;
        }
        {
            int _e158 = low_1.x;
            int _e159 = i_3;
            int _e161 = wide.x;
            int x_5 = (_e158 + (_e159 - _e161 * (_e159 / _e161)));
            int _e165 = low_1.y;
            int _e166 = i_3;
            int _e168 = wide.x;
            int y_3 = (_e165 + (_e166 / _e168));
            ivec2 key = ivec2(((s.key.x + int(corner_1.x)) + x_5), ((s.key.y + int(corner_1.y)) + y_3));
            if ((d_2.density < 1.0)) {
                float _e191 = random(d_2.seed, key, 0u);
                local_7 = (_e191 >= d_2.density);
            } else {
                local_7 = false;
            }
            bool _e195 = local_7;
            if (_e195) {
                continue;
            }
            float _e203 = random(d_2.seed, key, 1u);
            float _e206 = random(d_2.seed, key, 2u);
            vec2 centre = ((vec2(float(x_5), float(y_3)) + (vec2(0.35) + (vec2(_e203, _e206) * 0.3))) - part);
            z = 0.0;
            h = tall;
            if (s.on_heights) {
                if ((s.fade > 0.0)) {
                    vec2 at_1 = (s.uv + (((s.across * centre.x) + (s.along * centre.y)) * d_2.cell));
                    bool _e231 = real2_(at_1);
                    if (!(!(_e231))) {
                        float _e242 = largest((at_1 * vec2(float(d_2.wide), float(d_2.high))));
                        local_8 = (_e242 >= 1048576.0);
                    } else {
                        local_8 = true;
                    }
                    bool _e246 = local_8;
                    if (_e246) {
                        return ground;
                    }
                    float _e247 = smooth_height_buf3_(head_4, d_2, at_1);
                    bool _e248 = real(_e247);
                    if ((!(_e248) || (abs(_e247) > (d_2.bound * 1.000001)))) {
                        return ground;
                    }
                    z = clamp(((_e247 / d_2.cell) * s.fade), -(total), total);
                }
                float _e262 = z;
                h = min(tall, (total - _e262));
            }
            float _e265 = h;
            float _e268 = z;
            float _e269 = h;
            if (((_e265 <= 1e-6) || ((_e268 + _e269) <= 0.0))) {
                continue;
            }
            float _e280 = random(d_2.seed, key, 3u);
            float ru = ((0.5 * (d_2.small + ((d_2.large - d_2.small) * _e280))) / d_2.cell);
            float _e293 = random(d_2.seed, key, 4u);
            float rv = (ru * (d_2.aspect + ((1.0 - d_2.aspect) * _e293)));
            if (((ru <= 1e-6) || (rv <= 1e-6))) {
                continue;
            }
            float _e302 = z;
            float start = (_e302 / s.way.z);
            if ((start >= farthest)) {
                continue;
            }
            vec3 q_1 = vec3((((s.way.xy * start) - centre) / vec2(ru, rv)), 0.0);
            float _e316 = h;
            vec3 e = (s.way / vec3(ru, rv, _e316));
            float a_2 = dot(e, e);
            float b_1 = dot(q_1, e);
            float inner = ((b_1 * b_1) - (a_2 * (dot(q_1, q_1) - 1.0)));
            bool _e327 = real(inner);
            if ((!(_e327) || !(((inner >= 0.0) && (a_2 > 0.0))))) {
                continue;
            }
            float more = ((sqrt(inner) - b_1) / a_2);
            float t = (start + more);
            bool _e340 = real(t);
            float _e342 = best_1;
            if ((((!(_e340) || (t <= _e342)) || (t >= farthest)) || ((q_1.z + (e.z * more)) < 0.0))) {
                continue;
            }
            if ((s.on_heights && ((t * s.way.z) > (total * 1.000001)))) {
                continue;
            }
            best_1 = t;
        }
    }
    float _e365 = best_1;
    return (_e365 * d_2.cell);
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
NEMI_COMPUTE_GLSL(R"(Meeting meeting_buf7_(uint head_7, uint at, float u, float v_3, vec2 scale, vec3 e1_2, vec3 e2_2, vec3 way_2) {
    Meeting none_1 = Meeting(vec3(0.0), vec2(0.0), false);
    vec2 _e16 = pair_buf6_(head_7, (at + 1u));
    vec2 _e19 = pair_buf6_(head_7, (at + 3u));
    vec2 _e22 = pair_buf6_(head_7, (at + 5u));
    vec3 face = cross(e1_2, e2_2);
    float n2_1 = dot(face, face);
    bool _e25 = real(n2_1);
    if ((!(_e25) || !((n2_1 > 1e-20)))) {
        return none_1;
    }
    vec3 normal_1 = (face / vec3(sqrt(n2_1)));
    Axes _e38 = axes(e1_2, e2_2, ((_e19 - _e16) * scale), ((_e22 - _e16) * scale), normal_1);
    if (!(_e38.ok)) {
        return none_1;
    }
    vec3 back = vec3(dot(-(way_2), _e38.u), dot(-(way_2), _e38.v), dot(-(way_2), normal_1));
    bool _e50 = real3_(back);
    if (((!(_e50) || (back.z < 0.6)) || (abs((dot(back, back) - 1.0)) > 0.001))) {
        return none_1;
    }
    return Meeting(back, (((_e16 * ((1.0 - u) - v_3)) + (_e19 * u)) + (_e22 * v_3)), true);
}

)"),
NEMI_COMPUTE_GLSL(R"(Raised over_plane_buf8_(uint head_8, uint triangle, float u_1, float v_4, float base_1, float limit_2, vec2 cone_2, vec3 e1_3, vec3 e2_3, vec3 way_3) {
    Raised s_1 = Raised(0.0, 0.0, false, false, Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), ivec2(0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    Raised _e10 = flat_();
    s_1 = _e10;
    uint at_2 = (triangle * 12u);
    uint _e18 = b_nodes[head_8].info.y;
    if ((triangle >= _e18)) {
        Raised _e20 = s_1;
        return _e20;
    }
    Meeting _e23 = meeting_buf7_(head_8, at_2, u_1, v_4, vec2(1.0), e1_3, e2_3, way_3);
    if (!(_e23.ok)) {
        Raised _e26 = s_1;
        return _e26;
    }
    uint _e29 = word_buf0_(head_8, (at_2 + 7u));
    uint _e32 = word_buf0_(head_8, _e29);
    s_1.d.seed = _e32;
    float _e37 = number_buf5_(head_8, (_e29 + 1u));
    s_1.d.cell = _e37;
    float _e42 = number_buf5_(head_8, (_e29 + 2u));
    s_1.d.small = _e42;
    float _e47 = number_buf5_(head_8, (_e29 + 3u));
    s_1.d.large = _e47;
    float _e52 = number_buf5_(head_8, (_e29 + 4u));
    s_1.d.grain = _e52;
    float _e57 = number_buf5_(head_8, (_e29 + 5u));
    s_1.d.aspect = _e57;
    float _e62 = number_buf5_(head_8, (_e29 + 6u));
    s_1.d.density = _e62;
    float _e67 = s_1.d.cell;
    s_1.lattice = (_e23.uv / vec2(_e67));
    s_1.way = _e23.way;
    float _e73 = wide_at(cone_2, base_1, limit_2);
    s_1.print = ((2.0 * _e73) / _e23.way.z);
    s_1.farthest = (base_1 - 0.001);
    s_1.grains = true;
    Raised _e84 = s_1;
    return _e84;
}

)"),
NEMI_COMPUTE_GLSL(R"(float lifted_buf9_(uint head_9, uint triangle_1, float u_2, float v_5, float base_2, float limit_3, float padding, vec2 cone_3, vec3 corner, vec3 e1_4, vec3 e2_4, vec3 way_4) {
    Raised s_2 = Raised(0.0, 0.0, false, false, Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), ivec2(0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    float raised = 0.0;
    uint _e14 = word_buf0_(head_9, (triangle_1 * 12u));
    uint kind = ~(_e14);
    Raised _e16 = flat_();
    s_2 = _e16;
    if (((kind == 1u) && (padding > 0.0))) {
        Raised _e25 = over_plane_buf8_(head_9, triangle_1, u_2, v_5, base_2, limit_3, cone_3, e1_4, e2_4, way_4);
        s_2 = _e25;
    }
    float _e27 = s_2.raised;
    raised = _e27;
    bool _e30 = s_2.grains;
    if (_e30) {
        Raised _e31 = s_2;
        float _e32 = with_grains_buf4_(head_9, _e31);
        raised = _e32;
    }
    float _e33 = raised;
    bool _e34 = real(_e33);
    float _e36 = raised;
    float _e40 = raised;
    float _e42 = s_2.most;
    if (((!(_e34) || (_e36 <= 0.0)) || (_e40 > _e42))) {
        return base_2;
    }
    float _e45 = raised;
    float right = (base_2 - _e45);
    return (((right > 0.001) && (right <= base_2)) ? right : base_2);
}

)"),
NEMI_COMPUTE_GLSL(R"(float texel_buf10_(uint head_10, uint level, int x_3, int y_1, uint flags) {
    uint _e5 = word_buf0_(head_10, level);
    int _e11 = wrapped(x_3, int(_e5), ((flags & 4u) != 0u));
    uint _e14 = word_buf0_(head_10, (level + 1u));
    int _e20 = wrapped(y_1, int(_e14), ((flags & 8u) != 0u));
    uint _e23 = word_buf0_(head_10, (level + 2u));
    uint _e28 = byte_of_buf1_(head_10, _e23, ((uint(_e20) * _e5) + uint(_e11)));
    return (float(_e28) * 0.003921569);
}

)"),
NEMI_COMPUTE_GLSL(R"(float picture_buf11_(uint head_11, uint level_1, vec2 uv_1, uint flags_1) {
    vec2 at_3 = vec2((((flags_1 & 4u) != 0u) ? (uv_1.x - floor(uv_1.x)) : clamp(uv_1.x, 0.0, 1.0)), (((flags_1 & 8u) != 0u) ? (uv_1.y - floor(uv_1.y)) : clamp(uv_1.y, 0.0, 1.0)));
    uint _e31 = word_buf0_(head_11, level_1);
    uint _e35 = word_buf0_(head_11, (level_1 + 1u));
    vec2 place_1 = (at_3 * vec2(float(_e31), float(_e35)));
    if (((flags_1 & 3u) == 0u)) {
        float _e49 = texel_buf10_(head_11, level_1, int(floor(place_1.x)), int(floor(place_1.y)), flags_1);
        return _e49;
    }
    vec2 low_3 = floor((place_1 - vec2(0.5)));
    vec2 f_1 = ((place_1 - vec2(0.5)) - low_3);
    int x_6 = int(low_3.x);
    int y_4 = int(low_3.y);
    float _e62 = texel_buf10_(head_11, level_1, x_6, y_4, flags_1);
    float _e65 = texel_buf10_(head_11, level_1, (x_6 + 1), y_4, flags_1);
    float upper_1 = mix(_e62, _e65, f_1.x);
    float _e70 = texel_buf10_(head_11, level_1, x_6, (y_4 + 1), flags_1);
    float _e75 = texel_buf10_(head_11, level_1, (x_6 + 1), (y_4 + 1), flags_1);
    return mix(upper_1, mix(_e70, _e75, f_1.x), f_1.y);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool there_buf12_(uint head_12, uint triangle_2, float u_3, float v_6, float hit_2, float limit_4, vec2 cone_4, vec3 e1_5, vec3 e2_5, vec3 way_5) {
    float level_2 = 0.0;
    float alpha = 0.0;
    uvec4 info = b_nodes[head_12].info;
    if ((triangle_2 >= info.y)) {
        return false;
    }
    uint at_4 = (triangle_2 * 12u);
    uint _e19 = word_buf0_(head_12, at_4);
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
    vec2 _e58 = pair_buf6_(head_12, (at_4 + 1u));
    vec2 _e61 = pair_buf6_(head_12, (at_4 + 3u));
    vec2 _e64 = pair_buf6_(head_12, (at_4 + 5u));
    vec2 uv_2 = (((_e58 * ((1.0 - u_3) - v_6)) + (_e61 * u_3)) + (_e64 * v_6));
    float _e75 = number_buf5_(head_12, (at_4 + 7u));
    float _e82 = number_buf5_(head_12, (at_4 + 8u));
    float _e87 = number_buf5_(head_12, (at_4 + 9u));
    float own = clamp((((_e75 * ((1.0 - u_3) - v_6)) + (_e82 * u_3)) + (_e87 * v_6)), 0.0, 1.0);
    if ((((_e55 & 3u) == 2u) && (_e52 > 1u))) {
        uint _e102 = word_buf0_(head_12, _e49);
        uint _e106 = word_buf0_(head_12, (_e49 + 1u));
        vec2 size_1 = vec2(float(_e102), float(_e106));
        float _e111 = level_of(e1_5, e2_5, way_5, (_e61 - _e58), (_e64 - _e58), size_1, hit_2, limit_4, cone_4);
        level_2 = clamp(_e111, 0.0, float((_e52 - 1u)));
    }
    float _e117 = level_2;
    uint low_4 = uint(floor(_e117));
    uint high_1 = min((low_4 + 1u), (_e52 - 1u));
    float _e128 = picture_buf11_(head_12, (_e49 + (low_4 * 4u)), uv_2, _e55);
    alpha = _e128;
    if ((high_1 != low_4)) {
        float _e131 = alpha;
        float _e135 = picture_buf11_(head_12, (_e49 + (high_1 * 4u)), uv_2, _e55);
        float _e136 = level_2;
        alpha = mix(_e131, _e135, (_e136 - float(low_4)));
    }
    float _e140 = alpha;
    float _e144 = number_buf5_(head_12, (at_4 + 10u));
    float _e148 = number_buf5_(head_12, (at_4 + 11u));
    return (((_e140 * own) * _e144) >= _e148);
}

)"),
NEMI_COMPUTE_GLSL(R"(float trace_buf13_(uint count_1, vec3 from_1, vec3 way_6, float limit_5, vec2 cone_5, bool any_) {
    float best_2 = 0.0;
    float padding_1 = 0.0;
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    int depth = 1;
    uint j = 0u;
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
        int _e86 = depth;
        if ((_e86 > 0)) {
        } else {
            break;
        }
        {
            int _e89 = depth;
            depth = (_e89 - 1);
            int _e92 = depth;
            uint i_7 = stack[_e92];
            if ((i_7 >= count_1)) {
                continue;
            }
            vec4 _e99 = b_nodes[i_7].low;
            vec4 _e104 = b_nodes[i_7].high;
            float _e106 = best_2;
            float _e107 = padding_1;
            bool _e109 = crosses(from_1, way_6, _e99.xyz, _e104.xyz, (_e106 + _e107));
            if (!(_e109)) {
                continue;
            }
            uvec4 info_1 = b_nodes[i_7].info;
            if ((info_1.w == 0u)) {
                bool two = (~(info_1.y) != 0u);
                int _e122 = depth;
                if (((_e122 + (two ? 2 : 1)) <= 64)) {
                    if (two) {
                        int _e129 = depth;
                        stack[_e129] = info_1.y;
                        int _e132 = depth;
                        depth = (_e132 + 1);
                    }
                    int _e135 = depth;
                    stack[_e135] = info_1.x;
                    int _e138 = depth;
                    depth = (_e138 + 1);
                }
                continue;
            }
            uint j_end4_ = (info_1.z + info_1.w);
            j = info_1.z;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    uint _e224 = j;
                    j = (_e224 + 1u);
                }
                loop_init_2 = false;
                uint _e147 = j;
                if ((_e147 < j_end4_)) {
                } else {
                    break;
                }
                {
                    uint _e150 = j;
                    vec4 _e153 = b_triangles[_e150].a;
                    vec3 corner_2 = _e153.xyz;
                    uint _e156 = j;
                    vec4 _e159 = b_triangles[_e156].b;
                    vec3 e1_6 = (_e159.xyz - corner_2);
                    uint _e163 = j;
                    vec4 _e166 = b_triangles[_e163].c;
                    vec3 e2_6 = (_e166.xyz - corner_2);
                    vec3 p = cross(way_6, e2_6);
                    float det = dot(e1_6, p);
                    if ((abs(det) < 1e-10)) {
                        continue;
                    }
                    float inverse_ = (1.0 / det);
                    vec3 s_3 = (from_1 - corner_2);
                    float u_5 = (dot(s_3, p) * inverse_);
                    if (((u_5 < -5e-7) || (u_5 > 1.0000005))) {
                        continue;
                    }
                    vec3 q_2 = cross(s_3, e1_6);
                    float v_9 = (dot(way_6, q_2) * inverse_);
                    if (((v_9 < -5e-7) || ((u_5 + v_9) > 1.0000005))) {
                        continue;
                    }
                    hit_3 = (dot(e2_6, q_2) * inverse_);
                    float _e196 = hit_3;
                    float _e199 = hit_3;
                    float _e200 = best_2;
                    float _e201 = padding_1;
                    if (!(((_e196 > 0.001) && (_e199 < (_e200 + _e201))))) {
                        continue;
                    }
                    {
                        uint _e206 = j;
                        float _e207 = hit_3;
                        bool _e208 = there_buf12_(_e10, _e206, u_5, v_9, _e207, limit_5, cone_5, e1_6, e2_6, way_6);
                        if (!(_e208)) {
                            continue;
                        }
                        uint _e210 = j;
                        float _e211 = hit_3;
                        float _e212 = padding_1;
                        float _e213 = lifted_buf9_(_e10, _e210, u_5, v_9, _e211, limit_5, _e212, cone_5, corner_2, e1_6, e2_6, way_6);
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
NEMI_COMPUTE_GLSL(R"(bool usable_buf14_(uint count_2, uvec2 sizes) {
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
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    float best = 0.0;
    Rays params = b_params;
    if ((id.x >= params.count.y)) {
        return;
    }
    vec4 from_2 = b_rays[(id.x * 2u)];
    vec4 way_7 = b_rays[((id.x * 2u) + 1u)];
    best = from_2.w;
    bool _e27 = usable_buf14_(params.count.x, params.count.zw);
    if (_e27) {
        float _e36 = trace_buf13_(params.count.x, from_2.xyz, way_7.xyz, from_2.w, vec2(way_7.w), false);
        best = _e36;
    }
    float _e40 = best;
    b_distance_[id.x] = _e40;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool crosses(vec3 from, vec3 way, vec3 low, vec3 high, float far) {
    float entry = 0.0;
    float leave = 0.0;
    int axis = 0;
    bool local = false;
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
            float q = from[_e25];
            int _e27 = axis;
            float v_8 = way[_e27];
            if ((abs(v_8) < 1e-10)) {
                int _e32 = axis;
                if (!((q < low[_e32]))) {
                    int _e38 = axis;
                    local = (q > high[_e38]);
                } else {
                    local = true;
                }
                bool _e42 = local;
                if (_e42) {
                    return false;
                }
                continue;
            }
            int _e44 = axis;
            float a_2 = ((low[_e44] - q) / v_8);
            int _e48 = axis;
            float b_1 = ((high[_e48] - q) / v_8);
            float _e52 = entry;
            entry = max(_e52, min(a_2, b_1));
            float _e55 = leave;
            leave = min(_e55, max(a_2, b_1));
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
NEMI_COMPUTE_GLSL(R"(Heights no_heights() {
    return Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false);
}

)"),
NEMI_COMPUTE_GLSL(R"(Raised flat_() {
    Heights _e2 = no_heights();
    return Raised(0.0, 1e30, false, false, _e2, ivec2(0, 0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), 0.0, 0.0, 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool inside(uint from_1, uint count_1, uint words) {
    return ((from_1 <= words) && (count_1 <= (words - from_1)));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool real2_(vec2 v) {
    bool local_1 = false;
    bool _e2 = real(v.x);
    if (_e2) {
        bool _e6 = real(v.y);
        local_1 = _e6;
    } else {
        local_1 = false;
    }
    bool _e8 = local_1;
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool real3_(vec3 v_1) {
    bool local_2 = false;
    bool local_3 = false;
    bool _e2 = real(v_1.x);
    if (_e2) {
        bool _e6 = real(v_1.y);
        local_2 = _e6;
    } else {
        local_2 = false;
    }
    bool _e8 = local_2;
    if (_e8) {
        bool _e12 = real(v_1.z);
        local_3 = _e12;
    } else {
        local_3 = false;
    }
    bool _e14 = local_3;
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(Axes axes(vec3 e1_1, vec3 e2_1, vec2 du_1, vec2 dv_1, vec3 normal) {
    bool local_4 = false;
    Axes none = Axes(vec3(0.0), vec3(0.0), false);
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
        local_4 = !(_e49);
    } else {
        local_4 = true;
    }
    bool _e52 = local_4;
    if ((((_e52 || (abs((dot(across, across) - 1.0)) > 0.02)) || (abs((dot(along, along) - 1.0)) > 0.02)) || (abs(dot(across, along)) > 0.02))) {
        return none;
    }
    vec3 u_5 = normalize(across);
    vec3 v_9 = normalize((along - (u_5 * dot(u_5, along))));
    if ((abs(dot(normalize(cross(u_5, v_9)), normal)) < 0.995)) {
        return none;
    }
    return Axes(u_5, v_9, true);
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
NEMI_COMPUTE_GLSL(R"(float last_root(float a, float b, float c, float start_1, float step_1, float farthest_1) {
    float best_1 = -1.0;
    float scale_2 = max(abs(a), max(abs(b), abs(c)));
    if (!((scale_2 > 0.0))) {
        return -1.0;
    }
    float x_5 = (a / scale_2);
    float y_3 = (b / scale_2);
    float z_1 = (c / scale_2);
    if ((abs(x_5) <= 1e-7)) {
        if ((abs(y_3) <= 1e-7)) {
            return -1.0;
        }
        bool _e32 = taken((-(z_1) / y_3), start_1, step_1, farthest_1);
        return (_e32 ? clamp((-(z_1) / y_3), 0.0, 1.0) : -1.0);
    }
    float inner = ((y_3 * y_3) - ((4.0 * x_5) * z_1));
    if ((inner < 0.0)) {
        return -1.0;
    }
    float s_4 = sqrt(inner);
    float q_1 = (-0.5 * (y_3 + ((y_3 < 0.0) ? -(s_4) : s_4)));
    float first = ((q_1 == 0.0) ? (-(y_3) / (2.0 * x_5)) : (q_1 / x_5));
    float second = ((q_1 == 0.0) ? first : (z_1 / q_1));
    bool _e65 = taken(first, start_1, step_1, farthest_1);
    if (_e65) {
        best_1 = clamp(first, 0.0, 1.0);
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
    uint x_1 = 0u;
    x_1 = a_1;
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
NEMI_COMPUTE_GLSL(R"(float height_buf2_(uint head_2, Heights d, int x_2, int y) {
    int _e7 = wrapped(y, int(d.high), true);
    int _e14 = wrapped(x_2, int(d.wide), true);
    uint i_7 = (((uint(_e7) * d.wide) + uint(_e14)) * (d.encoding + 1u));
    uint _e22 = byte_of_buf1_(head_2, d.data, i_7);
    if ((d.encoding == 0u)) {
        return clamp(((((float(_e22) * 0.003921569) * 2.0) - 1.0) * d.bound), -(d.bound), d.bound);
    }
    uint _e44 = byte_of_buf1_(head_2, d.data, (i_7 + 1u));
    int code = (int(((_e22 << 8u) | _e44)) - 32768);
    return clamp((float(min(max(code, -32767), 32767)) * (d.bound / 32767.0)), -(d.bound), d.bound);
}

)"),
NEMI_COMPUTE_GLSL(R"(float smooth_height_buf3_(uint head_3, Heights d_1, vec2 uv) {
    vec2 place = ((fract(uv) * vec2(float(d_1.wide), float(d_1.high))) - vec2(0.5));
    vec2 low_2 = floor(place);
    vec2 f = (place - low_2);
    int x_6 = int(low_2.x);
    int y_4 = int(low_2.y);
    float _e19 = height_buf2_(head_3, d_1, x_6, y_4);
    float _e22 = height_buf2_(head_3, d_1, (x_6 + 1), y_4);
    float upper = mix(_e19, _e22, f.x);
    float _e27 = height_buf2_(head_3, d_1, x_6, (y_4 + 1));
    float _e32 = height_buf2_(head_3, d_1, (x_6 + 1), (y_4 + 1));
    return mix(upper, mix(_e27, _e32, f.x), f.y);
}

)"),
NEMI_COMPUTE_GLSL(R"(float with_grains_buf4_(uint head_4, Raised s) {
    bool local_5 = false;
    ivec2 low_1 = ivec2(-1, -1);
    ivec2 wide = ivec2(3, 3);
    bool local_6 = false;
    float best_2 = 0.0;
    int i_3 = 0;
    bool local_7 = false;
    float z = 0.0;
    float h = 0.0;
    bool local_8 = false;
    Heights d_4 = s.d;
    float ground = s.raised;
    bool _e5 = real2_(s.lattice);
    if (!(!(_e5))) {
        float _e11 = largest(s.lattice);
        local_5 = (_e11 >= 1048576.0);
    } else {
        local_5 = true;
    }
    bool _e15 = local_5;
    if (_e15) {
        return ground;
    }
    float _e20 = largest(s.lattice);
    float print = max(max((s.print / d_4.cell), (_e20 * 2.3841858e-7)), 1e-8);
    float tall = ((d_4.grain / d_4.cell) * smoothstep(2.0, 8.0, ((d_4.large / d_4.cell) / print)));
    if (!((tall > 1e-6))) {
        return ground;
    }
    vec2 corner_1 = floor(s.lattice);
    vec2 part = (s.lattice - corner_1);
    float total = (d_4.bound / d_4.cell);
    float farthest_3 = (s.farthest / d_4.cell);
    if (s.on_heights) {
        vec2 sweep = (s.way.xy * min(farthest_3, (min(total, ((total * s.fade) + tall)) / s.way.z)));
        bool _e70 = real2_(sweep);
        if (!(!(_e70))) {
            float _e75 = largest(sweep);
            local_6 = (_e75 > 64.0);
        } else {
            local_6 = true;
        }
        bool _e79 = local_6;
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
    best_2 = (ground / d_4.cell);
    int _e149 = wide.x;
    int _e151 = wide.y;
    int i_end2_ = (_e149 * _e151);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e363 = i_3;
            i_3 = (_e363 + 1);
        }
        loop_init_1 = false;
        int _e155 = i_3;
        if ((_e155 < i_end2_)) {
        } else {
            break;
        }
        {
            int _e158 = low_1.x;
            int _e159 = i_3;
            int _e161 = wide.x;
            int x_7 = (_e158 + (_e159 - _e161 * (_e159 / _e161)));
            int _e165 = low_1.y;
            int _e166 = i_3;
            int _e168 = wide.x;
            int y_5 = (_e165 + (_e166 / _e168));
            ivec2 key = ivec2(((s.key.x + int(corner_1.x)) + x_7), ((s.key.y + int(corner_1.y)) + y_5));
            if ((d_4.density < 1.0)) {
                float _e191 = random(d_4.seed, key, 0u);
                local_7 = (_e191 >= d_4.density);
            } else {
                local_7 = false;
            }
            bool _e195 = local_7;
            if (_e195) {
                continue;
            }
            float _e203 = random(d_4.seed, key, 1u);
            float _e206 = random(d_4.seed, key, 2u);
            vec2 centre = ((vec2(float(x_7), float(y_5)) + (vec2(0.35) + (vec2(_e203, _e206) * 0.3))) - part);
            z = 0.0;
            h = tall;
            if (s.on_heights) {
                if ((s.fade > 0.0)) {
                    vec2 at_2 = (s.uv + (((s.across * centre.x) + (s.along * centre.y)) * d_4.cell));
                    bool _e231 = real2_(at_2);
                    if (!(!(_e231))) {
                        float _e242 = largest((at_2 * vec2(float(d_4.wide), float(d_4.high))));
                        local_8 = (_e242 >= 1048576.0);
                    } else {
                        local_8 = true;
                    }
                    bool _e246 = local_8;
                    if (_e246) {
                        return ground;
                    }
                    float _e247 = smooth_height_buf3_(head_4, d_4, at_2);
                    bool _e248 = real(_e247);
                    if ((!(_e248) || (abs(_e247) > (d_4.bound * 1.000001)))) {
                        return ground;
                    }
                    z = clamp(((_e247 / d_4.cell) * s.fade), -(total), total);
                }
                float _e262 = z;
                h = min(tall, (total - _e262));
            }
            float _e265 = h;
            float _e268 = z;
            float _e269 = h;
            if (((_e265 <= 1e-6) || ((_e268 + _e269) <= 0.0))) {
                continue;
            }
            float _e280 = random(d_4.seed, key, 3u);
            float ru = ((0.5 * (d_4.small + ((d_4.large - d_4.small) * _e280))) / d_4.cell);
            float _e293 = random(d_4.seed, key, 4u);
            float rv = (ru * (d_4.aspect + ((1.0 - d_4.aspect) * _e293)));
            if (((ru <= 1e-6) || (rv <= 1e-6))) {
                continue;
            }
            float _e302 = z;
            float start_3 = (_e302 / s.way.z);
            if ((start_3 >= farthest_3)) {
                continue;
            }
            vec3 q_2 = vec3((((s.way.xy * start_3) - centre) / vec2(ru, rv)), 0.0);
            float _e316 = h;
            vec3 e = (s.way / vec3(ru, rv, _e316));
            float a_3 = dot(e, e);
            float b_2 = dot(q_2, e);
            float inner_1 = ((b_2 * b_2) - (a_3 * (dot(q_2, q_2) - 1.0)));
            bool _e327 = real(inner_1);
            if ((!(_e327) || !(((inner_1 >= 0.0) && (a_3 > 0.0))))) {
                continue;
            }
            float more = ((sqrt(inner_1) - b_2) / a_3);
            float t_1 = (start_3 + more);
            bool _e340 = real(t_1);
            float _e342 = best_2;
            if ((((!(_e340) || (t_1 <= _e342)) || (t_1 >= farthest_3)) || ((q_2.z + (e.z * more)) < 0.0))) {
                continue;
            }
            if ((s.on_heights && ((t_1 * s.way.z) > (total * 1.000001)))) {
                continue;
            }
            best_2 = t_1;
        }
    }
    float _e365 = best_2;
    return (_e365 * d_4.cell);
}

)"),
NEMI_COMPUTE_GLSL(R"(Raised over_plane_buf8_(uint head_8, uint triangle, float u_1, float v_4, float base_1, float limit_2, vec2 cone_2, vec3 e1_3, vec3 e2_3, vec3 way_3) {
    Raised s_1 = Raised(0.0, 0.0, false, false, Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), ivec2(0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    Raised _e10 = flat_();
    s_1 = _e10;
    uint at_3 = (triangle * 12u);
    uint _e18 = b_nodes[head_8].info.y;
    if ((triangle >= _e18)) {
        Raised _e20 = s_1;
        return _e20;
    }
    Meeting _e23 = meeting_buf7_(head_8, at_3, u_1, v_4, vec2(1.0), e1_3, e2_3, way_3);
    if (!(_e23.ok)) {
        Raised _e26 = s_1;
        return _e26;
    }
    uint _e29 = word_buf0_(head_8, (at_3 + 7u));
    uint _e32 = word_buf0_(head_8, _e29);
    s_1.d.seed = _e32;
    float _e37 = number_buf5_(head_8, (_e29 + 1u));
    s_1.d.cell = _e37;
    float _e42 = number_buf5_(head_8, (_e29 + 2u));
    s_1.d.small = _e42;
    float _e47 = number_buf5_(head_8, (_e29 + 3u));
    s_1.d.large = _e47;
    float _e52 = number_buf5_(head_8, (_e29 + 4u));
    s_1.d.grain = _e52;
    float _e57 = number_buf5_(head_8, (_e29 + 5u));
    s_1.d.aspect = _e57;
    float _e62 = number_buf5_(head_8, (_e29 + 6u));
    s_1.d.density = _e62;
    float _e67 = s_1.d.cell;
    s_1.lattice = (_e23.uv / vec2(_e67));
    s_1.way = _e23.way;
    float _e73 = wide_at(cone_2, base_1, limit_2);
    s_1.print = ((2.0 * _e73) / _e23.way.z);
    s_1.farthest = (base_1 - 0.001);
    s_1.grains = true;
    Raised _e84 = s_1;
    return _e84;
}

)"),
NEMI_COMPUTE_GLSL(R"(float out_of_heights_buf9_(uint head_9, Heights d_2, vec2 uv_1, vec3 way_4, float fade, float farthest_2) {
    bool local_9 = false;
    int x_3 = 0;
    int y_1 = 0;
    float start_2 = 0.0;
    float best_3 = 0.0;
    int i_6 = 0;
    if (!((fade > 0.0))) {
        return 0.0;
    }
    vec2 size_1 = vec2(float(d_2.wide), float(d_2.high));
    vec2 speed = ((size_1 / d_2.metric) * way_4.xy);
    vec2 from_3 = ((fract(uv_1) * size_1) - vec2(0.5));
    float limit_7 = min(((d_2.bound * fade) / way_4.z), farthest_2);
    if (!(!((limit_7 > 0.0)))) {
        bool _e35 = real2_(speed);
        local_9 = !(_e35);
    } else {
        local_9 = true;
    }
    bool _e38 = local_9;
    if (_e38) {
        return -1.0;
    }
    x_3 = int(floor(from_3.x));
    y_1 = int(floor(from_3.y));
    int _e52 = x_3;
    if (((speed.x < 0.0) && (from_3.x == float(_e52)))) {
        int _e56 = x_3;
        x_3 = (_e56 - 1);
    }
    int _e63 = y_1;
    if (((speed.y < 0.0) && (from_3.y == float(_e63)))) {
        int _e67 = y_1;
        y_1 = (_e67 - 1);
    }
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e230 = i_6;
            i_6 = (_e230 + 1);
        }
        loop_init_2 = false;
        int _e77 = i_6;
        if ((_e77 < 64)) {
        } else {
            break;
        }
        {
            int _e79 = x_3;
            float tx = ((speed.x == 0.0) ? limit_7 : ((float((_e79 + ((speed.x > 0.0) ? 1 : 0))) - from_3.x) / speed.x));
            int _e96 = y_1;
            float ty = ((speed.y == 0.0) ? limit_7 : ((float((_e96 + ((speed.y > 0.0) ? 1 : 0))) - from_3.y) / speed.y));
            float end = min(limit_7, min(tx, ty));
            bool _e115 = real(end);
            float _e117 = start_2;
            if ((!(_e115) || (end < _e117))) {
                return -1.0;
            }
            int _e121 = x_3;
            int _e122 = y_1;
            float _e123 = height_buf2_(head_9, d_2, _e121, _e122);
            int _e124 = x_3;
            int _e127 = y_1;
            float _e128 = height_buf2_(head_9, d_2, (_e124 + 1), _e127);
            float a_4 = (_e128 - _e123);
            int _e130 = x_3;
            int _e131 = y_1;
            float _e134 = height_buf2_(head_9, d_2, _e130, (_e131 + 1));
            float b_3 = (_e134 - _e123);
            int _e136 = x_3;
            int _e139 = y_1;
            float _e142 = height_buf2_(head_9, d_2, (_e136 + 1), (_e139 + 1));
            float c_1 = ((_e142 - a_4) - _e134);
            float _e145 = start_2;
            float part_1 = (end - _e145);
            if ((part_1 > 0.0)) {
                float _e149 = start_2;
                int _e152 = x_3;
                int _e154 = y_1;
                vec2 f_1 = ((from_3 + (speed * _e149)) - vec2(float(_e152), float(_e154)));
                vec2 e_1 = (speed * part_1);
                float _e195 = start_2;
                float _e198 = start_2;
                float _e199 = last_root((((fade * c_1) * e_1.x) * e_1.y), ((fade * (((a_4 * e_1.x) + (b_3 * e_1.y)) + (c_1 * ((f_1.x * e_1.y) + (f_1.y * e_1.x))))) - (way_4.z * part_1)), ((fade * (((_e123 + (a_4 * f_1.x)) + (b_3 * f_1.y)) + ((c_1 * f_1.x) * f_1.y))) - (way_4.z * _e195)), _e198, part_1, farthest_2);
                if ((_e199 >= 0.0)) {
                    float _e202 = start_2;
                    float t_2 = (_e202 + (_e199 * part_1));
                    float _e205 = best_3;
                    if (((t_2 > _e205) && (t_2 < farthest_2))) {
                        best_3 = t_2;
                    }
                }
            }
            if ((end >= limit_7)) {
                float _e210 = best_3;
                return _e210;
            }
            if ((tx <= end)) {
                int _e212 = x_3;
                x_3 = (_e212 + ((speed.x > 0.0) ? 1 : -1));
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
NEMI_COMPUTE_GLSL(R"(Heights heights_at_buf10_(uint head_10, uint at_1) {
    Heights d_3 = Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false);
    bool local_10 = false;
    bool local_11 = false;
    bool local_12 = false;
    bool local_13 = false;
    bool local_14 = false;
    Heights _e2 = no_heights();
    d_3 = _e2;
    uint words_1 = b_nodes[head_10].info.w;
    bool _e10 = inside(at_1, 16u, words_1);
    if (!(_e10)) {
        Heights _e12 = d_3;
        return _e12;
    }
    uint _e14 = word_buf0_(head_10, at_1);
    d_3.encoding = _e14;
    uint _e18 = word_buf0_(head_10, (at_1 + 1u));
    d_3.wide = _e18;
    uint _e22 = word_buf0_(head_10, (at_1 + 2u));
    d_3.high = _e22;
    uint _e26 = word_buf0_(head_10, (at_1 + 3u));
    d_3.data = _e26;
    vec2 _e30 = pair_buf6_(head_10, (at_1 + 4u));
    d_3.metric = _e30;
    float _e34 = number_buf5_(head_10, (at_1 + 6u));
    d_3.bound = _e34;
    uint _e38 = word_buf0_(head_10, (at_1 + 7u));
    d_3.mode = _e38;
    uint _e40 = d_3.encoding;
    uint _e44 = d_3.mode;
    uint _e49 = d_3.wide;
    uint _e54 = d_3.high;
    uint _e59 = d_3.wide;
    uint _e64 = d_3.high;
    if (((((((_e40 > 1u) || (_e44 > 1u)) || (_e49 < 2u)) || (_e54 < 2u)) || (_e59 > 512u)) || (_e64 > 512u))) {
        Heights _e68 = d_3;
        return _e68;
    }
    vec2 m_4_ = d_3.metric;
    bool _e71 = real2_(m_4_);
    if (!(!(((((_e71 && (m_4_.x >= 1e-5)) && (m_4_.y >= 1e-5)) && (m_4_.x <= 10000.0)) && (m_4_.y <= 10000.0))))) {
        float _e93 = d_3.bound;
        bool _e94 = real(_e93);
        local_10 = !(_e94);
    } else {
        local_10 = true;
    }
    bool _e97 = local_10;
    float _e99 = d_3.bound;
    float _e105 = d_3.bound;
    if (((_e97 || !((_e99 > 0.0))) || (_e105 > 10.0))) {
        Heights _e109 = d_3;
        return _e109;
    }
    uint _e111 = d_3.wide;
    uint _e113 = d_3.high;
    uint _e116 = d_3.encoding;
    uint bytes = ((_e111 * _e113) * (_e116 + 1u));
    uint _e122 = word_buf0_(head_10, (at_1 + 15u));
    if (!((_e122 != bytes))) {
        uint _e128 = d_3.data;
        bool _e133 = inside(_e128, ((bytes + 3u) / 4u), words_1);
        local_11 = !(_e133);
    } else {
        local_11 = true;
    }
    bool _e136 = local_11;
    if (_e136) {
        Heights _e137 = d_3;
        return _e137;
    }
    uint _e141 = word_buf0_(head_10, (at_1 + 8u));
    d_3.seed = _e141;
    float _e145 = number_buf5_(head_10, (at_1 + 9u));
    d_3.cell = _e145;
    float _e149 = number_buf5_(head_10, (at_1 + 10u));
    d_3.small = _e149;
    float _e153 = number_buf5_(head_10, (at_1 + 11u));
    d_3.large = _e153;
    float _e157 = number_buf5_(head_10, (at_1 + 12u));
    d_3.grain = _e157;
    float _e161 = number_buf5_(head_10, (at_1 + 13u));
    d_3.aspect = _e161;
    float _e165 = number_buf5_(head_10, (at_1 + 14u));
    d_3.density = _e165;
    Heights d_5_ = d_3;
    vec4 v_6_ = vec4(d_5_.cell, d_5_.small, d_5_.large, d_5_.grain);
    uint _e174 = d_3.mode;
    if (!((_e174 == 0u))) {
        bool _e181 = real2_(v_6_.xy);
        if (_e181) {
            bool _e185 = real2_(v_6_.zw);
            local_13 = _e185;
        } else {
            local_13 = false;
        }
        bool _e187 = local_13;
        if (_e187) {
            bool _e193 = real2_(vec2(d_5_.aspect, d_5_.density));
            local_14 = _e193;
        } else {
            local_14 = false;
        }
        bool _e195 = local_14;
        float _e237 = d_3.grain;
        float _e239 = d_3.bound;
        float _e242 = d_3.cell;
        local_12 = (((((((((((_e195 && (d_5_.cell >= 1e-6)) && (d_5_.cell <= 1000.0)) && (d_5_.small > 0.0)) && (d_5_.large >= d_5_.small)) && (d_5_.large <= d_5_.cell)) && (d_5_.grain > 0.0)) && (d_5_.aspect > 0.0)) && (d_5_.aspect <= 1.0)) && (d_5_.density > 0.0)) && (d_5_.density <= 1.0)) && (min(_e237, _e239) <= (0.5 * _e242)));
    } else {
        local_12 = true;
    }
    bool _e248 = local_12;
    d_3.ok = _e248;
    Heights _e249 = d_3;
    return _e249;
}

)"),
NEMI_COMPUTE_GLSL(R"(Raised over_heights_buf11_(uint head_11, uint triangle_1, float u_2, float v_5, float base_2, float limit_3, vec2 cone_3, vec3 e1_4, vec3 e2_4, vec3 way_5) {
    Raised s_2 = Raised(0.0, 0.0, false, false, Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), ivec2(0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    bool local_15 = false;
    bool local_16 = false;
    bool local_17 = false;
    float scale_1 = 0.0;
    Raised _e10 = flat_();
    s_2 = _e10;
    uvec4 info = b_nodes[head_11].info;
    uint at_4 = (triangle_1 * 12u);
    if (!((triangle_1 >= info.y))) {
        bool _e25 = inside(at_4, 12u, info.w);
        local_15 = !(_e25);
    } else {
        local_15 = true;
    }
    bool _e28 = local_15;
    if (!(_e28)) {
        uint _e32 = word_buf0_(head_11, at_4);
        local_16 = (~(_e32) != 2u);
    } else {
        local_16 = true;
    }
    bool _e37 = local_16;
    if (_e37) {
        Raised _e38 = s_2;
        return _e38;
    }
    uint _e41 = word_buf0_(head_11, (at_4 + 7u));
    Heights _e42 = heights_at_buf10_(head_11, _e41);
    if (!(_e42.ok)) {
        Raised _e45 = s_2;
        return _e45;
    }
    Meeting _e47 = meeting_buf7_(head_11, at_4, u_2, v_5, _e42.metric, e1_4, e2_4, way_5);
    if (!(_e47.ok)) {
        Raised _e50 = s_2;
        return _e50;
    }
    vec2 size_2 = vec2(float(_e42.wide), float(_e42.high));
    bool _e58 = real2_((_e47.uv * size_2));
    if (!(!(_e58))) {
        float _e65 = largest((_e47.uv * size_2));
        local_17 = (_e65 >= 1048576.0);
    } else {
        local_17 = true;
    }
    bool _e69 = local_17;
    if (_e69) {
        Raised _e70 = s_2;
        return _e70;
    }
    float _e71 = wide_at(cone_3, base_2, limit_3);
    float _e80 = largest((_e47.uv * _e42.metric));
    float print_1 = max(((2.0 * _e71) / _e47.way.z), (_e80 * 2.3841858e-7));
    bool _e84 = real(print_1);
    if ((!(_e84) || (print_1 < 0.0))) {
        Raised _e89 = s_2;
        return _e89;
    }
    vec2 fine = (size_2 / _e42.metric);
    float still = (1.0 - smoothstep(0.25, 1.0, (print_1 * max(fine.x, fine.y))));
    vec2 travel = (abs(_e47.way.xy) * ((_e42.bound * still) / _e47.way.z));
    scale_1 = (60.0 / max(60.0, dot(travel, fine)));
    if ((_e42.mode == 1u)) {
        float _e119 = scale_1;
        scale_1 = min(_e119, ((8.0 * _e42.cell) / max((8.0 * _e42.cell), (travel.x + travel.y))));
    }
    s_2.farthest = (base_2 - 0.001);
    float _e136 = s_2.farthest;
    if (!((_e136 > 0.0))) {
        Raised _e140 = s_2;
        return _e140;
    }
    float _e142 = scale_1;
    s_2.fade = (still * _e142);
    float _e148 = s_2.fade;
    float _e150 = s_2.farthest;
    float _e151 = out_of_heights_buf9_(head_11, _e42, _e47.uv, _e47.way, _e148, _e150);
    s_2.raised = _e151;
    float _e153 = s_2.raised;
    if ((_e153 < 0.0)) {
        Raised _e156 = s_2;
        return _e156;
    }
    s_2.most = (2.0 * _e42.bound);
    s_2.grains = (_e42.mode == 1u);
    s_2.on_heights = true;
    s_2.d = _e42;
    s_2.d.grain = min(_e42.grain, _e42.bound);
    s_2.lattice = ((_e47.uv * _e42.metric) / vec2(_e42.cell));
    s_2.uv = _e47.uv;
    s_2.across = vec2((1.0 / _e42.metric.x), 0.0);
    s_2.along = vec2(0.0, (1.0 / _e42.metric.y));
    s_2.way = _e47.way;
    s_2.print = print_1;
    Raised _e199 = s_2;
    return _e199;
}

)"),
NEMI_COMPUTE_GLSL(R"(float lifted_buf12_(uint head_12, uint triangle_2, float u_3, float v_6, float base_3, float limit_4, float padding, vec2 cone_4, vec3 corner, vec3 e1_5, vec3 e2_5, vec3 way_6) {
    Raised s_3 = Raised(0.0, 0.0, false, false, Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), ivec2(0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    float raised = 0.0;
    uint _e14 = word_buf0_(head_12, (triangle_2 * 12u));
    uint kind = ~(_e14);
    Raised _e16 = flat_();
    s_3 = _e16;
    {
        if ((kind == 2u)) {
            Raised _e21 = over_heights_buf11_(head_12, triangle_2, u_3, v_6, base_3, limit_4, cone_4, e1_5, e2_5, way_6);
            s_3 = _e21;
        }
    }
    if (((kind == 1u) && (padding > 0.0))) {
        Raised _e27 = over_plane_buf8_(head_12, triangle_2, u_3, v_6, base_3, limit_4, cone_4, e1_5, e2_5, way_6);
        s_3 = _e27;
    }
    float _e29 = s_3.raised;
    raised = _e29;
    bool _e32 = s_3.grains;
    if (_e32) {
        Raised _e33 = s_3;
        float _e34 = with_grains_buf4_(head_12, _e33);
        raised = _e34;
    }
    float _e35 = raised;
    bool _e36 = real(_e35);
    float _e38 = raised;
    float _e42 = raised;
    float _e44 = s_3.most;
    if (((!(_e36) || (_e38 <= 0.0)) || (_e42 > _e44))) {
        return base_3;
    }
    float _e47 = raised;
    float right = (base_3 - _e47);
    return (((right > 0.001) && (right <= base_3)) ? right : base_3);
}

)"),
NEMI_COMPUTE_GLSL(R"(float texel_buf13_(uint head_13, uint level, int x_4, int y_2, uint flags) {
    uint _e5 = word_buf0_(head_13, level);
    int _e11 = wrapped(x_4, int(_e5), ((flags & 4u) != 0u));
    uint _e14 = word_buf0_(head_13, (level + 1u));
    int _e20 = wrapped(y_2, int(_e14), ((flags & 8u) != 0u));
    uint _e23 = word_buf0_(head_13, (level + 2u));
    uint _e28 = byte_of_buf1_(head_13, _e23, ((uint(_e20) * _e5) + uint(_e11)));
    return (float(_e28) * 0.003921569);
}

)"),
NEMI_COMPUTE_GLSL(R"(float picture_buf14_(uint head_14, uint level_1, vec2 uv_2, uint flags_1) {
    vec2 at_5 = vec2((((flags_1 & 4u) != 0u) ? (uv_2.x - floor(uv_2.x)) : clamp(uv_2.x, 0.0, 1.0)), (((flags_1 & 8u) != 0u) ? (uv_2.y - floor(uv_2.y)) : clamp(uv_2.y, 0.0, 1.0)));
    uint _e31 = word_buf0_(head_14, level_1);
    uint _e35 = word_buf0_(head_14, (level_1 + 1u));
    vec2 place_1 = (at_5 * vec2(float(_e31), float(_e35)));
    if (((flags_1 & 3u) == 0u)) {
        float _e49 = texel_buf13_(head_14, level_1, int(floor(place_1.x)), int(floor(place_1.y)), flags_1);
        return _e49;
    }
    vec2 low_3 = floor((place_1 - vec2(0.5)));
    vec2 f_2 = ((place_1 - vec2(0.5)) - low_3);
    int x_8 = int(low_3.x);
    int y_6 = int(low_3.y);
    float _e62 = texel_buf13_(head_14, level_1, x_8, y_6, flags_1);
    float _e65 = texel_buf13_(head_14, level_1, (x_8 + 1), y_6, flags_1);
    float upper_1 = mix(_e62, _e65, f_2.x);
    float _e70 = texel_buf13_(head_14, level_1, x_8, (y_6 + 1), flags_1);
    float _e75 = texel_buf13_(head_14, level_1, (x_8 + 1), (y_6 + 1), flags_1);
    return mix(upper_1, mix(_e70, _e75, f_2.x), f_2.y);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool there_buf15_(uint head_15, uint triangle_3, float u_4, float v_7, float hit_2, float limit_5, vec2 cone_5, vec3 e1_6, vec3 e2_6, vec3 way_7) {
    float level_2 = 0.0;
    float alpha = 0.0;
    uvec4 info_1 = b_nodes[head_15].info;
    if ((triangle_3 >= info_1.y)) {
        return false;
    }
    uint at_6 = (triangle_3 * 12u);
    uint _e19 = word_buf0_(head_15, at_6);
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
    vec2 _e58 = pair_buf6_(head_15, (at_6 + 1u));
    vec2 _e61 = pair_buf6_(head_15, (at_6 + 3u));
    vec2 _e64 = pair_buf6_(head_15, (at_6 + 5u));
    vec2 uv_3 = (((_e58 * ((1.0 - u_4) - v_7)) + (_e61 * u_4)) + (_e64 * v_7));
    float _e75 = number_buf5_(head_15, (at_6 + 7u));
    float _e82 = number_buf5_(head_15, (at_6 + 8u));
    float _e87 = number_buf5_(head_15, (at_6 + 9u));
    float own = clamp((((_e75 * ((1.0 - u_4) - v_7)) + (_e82 * u_4)) + (_e87 * v_7)), 0.0, 1.0);
    if ((((_e55 & 3u) == 2u) && (_e52 > 1u))) {
        uint _e102 = word_buf0_(head_15, _e49);
        uint _e106 = word_buf0_(head_15, (_e49 + 1u));
        vec2 size_3 = vec2(float(_e102), float(_e106));
        float _e111 = level_of(e1_6, e2_6, way_7, (_e61 - _e58), (_e64 - _e58), size_3, hit_2, limit_5, cone_5);
        level_2 = clamp(_e111, 0.0, float((_e52 - 1u)));
    }
    float _e117 = level_2;
    uint low_4 = uint(floor(_e117));
    uint high_1 = min((low_4 + 1u), (_e52 - 1u));
    float _e128 = picture_buf14_(head_15, (_e49 + (low_4 * 4u)), uv_3, _e55);
    alpha = _e128;
    if ((high_1 != low_4)) {
        float _e131 = alpha;
        float _e135 = picture_buf14_(head_15, (_e49 + (high_1 * 4u)), uv_3, _e55);
        float _e136 = level_2;
        alpha = mix(_e131, _e135, (_e136 - float(low_4)));
    }
    float _e140 = alpha;
    float _e144 = number_buf5_(head_15, (at_6 + 10u));
    float _e148 = number_buf5_(head_15, (at_6 + 11u));
    return (((_e140 * own) * _e144) >= _e148);
}

)"),
NEMI_COMPUTE_GLSL(R"(float trace_buf16_(uint count_2, vec3 from_2, vec3 way_8, float limit_6, vec2 cone_6, bool any_) {
    float best_4 = 0.0;
    float padding_1 = 0.0;
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    int depth = 1;
    uint j = 0u;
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
        int _e86 = depth;
        if ((_e86 > 0)) {
        } else {
            break;
        }
        {
            int _e89 = depth;
            depth = (_e89 - 1);
            int _e92 = depth;
            uint i_8 = stack[_e92];
            if ((i_8 >= count_2)) {
                continue;
            }
            vec4 _e99 = b_nodes[i_8].low;
            vec4 _e104 = b_nodes[i_8].high;
            float _e106 = best_4;
            float _e107 = padding_1;
            bool _e109 = crosses(from_2, way_8, _e99.xyz, _e104.xyz, (_e106 + _e107));
            if (!(_e109)) {
                continue;
            }
            uvec4 info_2 = b_nodes[i_8].info;
            if ((info_2.w == 0u)) {
                bool two = (~(info_2.y) != 0u);
                int _e122 = depth;
                if (((_e122 + (two ? 2 : 1)) <= 64)) {
                    if (two) {
                        int _e129 = depth;
                        stack[_e129] = info_2.y;
                        int _e132 = depth;
                        depth = (_e132 + 1);
                    }
                    int _e135 = depth;
                    stack[_e135] = info_2.x;
                    int _e138 = depth;
                    depth = (_e138 + 1);
                }
                continue;
            }
            uint j_end8_ = (info_2.z + info_2.w);
            j = info_2.z;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    uint _e224 = j;
                    j = (_e224 + 1u);
                }
                loop_init_3 = false;
                uint _e147 = j;
                if ((_e147 < j_end8_)) {
                } else {
                    break;
                }
                {
                    uint _e150 = j;
                    vec4 _e153 = b_triangles[_e150].a;
                    vec3 corner_2 = _e153.xyz;
                    uint _e156 = j;
                    vec4 _e159 = b_triangles[_e156].b;
                    vec3 e1_7 = (_e159.xyz - corner_2);
                    uint _e163 = j;
                    vec4 _e166 = b_triangles[_e163].c;
                    vec3 e2_7 = (_e166.xyz - corner_2);
                    vec3 p = cross(way_8, e2_7);
                    float det = dot(e1_7, p);
                    if ((abs(det) < 1e-10)) {
                        continue;
                    }
                    float inverse_ = (1.0 / det);
                    vec3 s_5 = (from_2 - corner_2);
                    float u_6 = (dot(s_5, p) * inverse_);
                    if (((u_6 < -5e-7) || (u_6 > 1.0000005))) {
                        continue;
                    }
                    vec3 q_3 = cross(s_5, e1_7);
                    float v_10 = (dot(way_8, q_3) * inverse_);
                    if (((v_10 < -5e-7) || ((u_6 + v_10) > 1.0000005))) {
                        continue;
                    }
                    hit_3 = (dot(e2_7, q_3) * inverse_);
                    float _e196 = hit_3;
                    float _e199 = hit_3;
                    float _e200 = best_4;
                    float _e201 = padding_1;
                    if (!(((_e196 > 0.001) && (_e199 < (_e200 + _e201))))) {
                        continue;
                    }
                    {
                        uint _e206 = j;
                        float _e207 = hit_3;
                        bool _e208 = there_buf15_(_e10, _e206, u_6, v_10, _e207, limit_6, cone_6, e1_7, e2_7, way_8);
                        if (!(_e208)) {
                            continue;
                        }
                        uint _e210 = j;
                        float _e211 = hit_3;
                        float _e212 = padding_1;
                        float _e213 = lifted_buf12_(_e10, _e210, u_6, v_10, _e211, limit_6, _e212, cone_6, corner_2, e1_7, e2_7, way_8);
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
NEMI_COMPUTE_GLSL(R"(bool usable_buf17_(uint count_3, uvec2 sizes) {
    bool local_18 = false;
    bool local_19 = false;
    {
        uint _e3 = head_of(count_3);
        if (((count_3 == 0u) || (_e3 >= sizes.x))) {
            return false;
        }
        uvec4 info_3 = b_nodes[_e3].info;
        {
            if (false) {
                local_18 = (((((info_3.x != 1095520819u) || (count_3 > 135168u)) || (info_3.y > 65536u)) || (info_3.z > 256u)) || (info_3.w > 6000000u));
            } else {
                local_18 = false;
            }
            bool _e36 = local_18;
            if (_e36) {
                return false;
            }
            if (((((true && (info_3.x != 1095520818u)) || (info_3.y == 0u)) || (info_3.y > sizes.y)) || (info_3.y > (info_3.w / 12u)))) {
                return false;
            }
            if ((info_3.z > ((info_3.w - (info_3.y * 12u)) / 4u))) {
                return false;
            }
            float low_5 = b_nodes[_e3].low.x;
            uint _e78 = info_3.w;
            if ((((info_3.w / 4u) + (((_e78 - 4u * (_e78 / 4u)) != 0u) ? 1u : 0u)) <= ((sizes.x - _e3) - 1u))) {
                bool _e92 = real(low_5);
                local_19 = _e92;
            } else {
                local_19 = false;
            }
            bool _e94 = local_19;
            return ((_e94 && (low_5 >= 0.0)) && (low_5 <= 20.0));
        }
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    float best = 0.0;
    Rays params = b_params;
    if ((id.x >= params.count.y)) {
        return;
    }
    vec4 from_4 = b_rays[(id.x * 2u)];
    vec4 way_9 = b_rays[((id.x * 2u) + 1u)];
    best = from_4.w;
    bool _e27 = usable_buf17_(params.count.x, params.count.zw);
    if (_e27) {
        float _e36 = trace_buf16_(params.count.x, from_4.xyz, way_9.xyz, from_4.w, vec2(way_9.w), false);
        best = _e36;
    }
    float _e40 = best;
    b_distance_[id.x] = _e40;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint head_of(uint count) {
    {
        return (count + 1u);
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(bool usable_buf17_(uint count_3, uvec2 sizes) {
    bool local_18 = false;
    bool local_19 = false;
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
                local_18 = (((((info_3.x != 1095520819u) || (count_3 > 135168u)) || (info_3.y > 65536u)) || (info_3.z > 256u)) || (info_3.w > 6000000u));
            } else {
                local_18 = false;
            }
            bool _e49 = local_18;
            if (_e49) {
                return false;
            }
            if (((((true && (info_3.x != 1095520818u)) || (info_3.y == 0u)) || (info_3.y > sizes.y)) || (info_3.y > (info_3.w / 12u)))) {
                return false;
            }
            if ((info_3.z > ((info_3.w - (info_3.y * 12u)) / 4u))) {
                return false;
            }
            float low_5 = b_nodes[_e16].low.x;
            uint _e91 = info_3.w;
            if ((((info_3.w / 4u) + (((_e91 - 4u * (_e91 / 4u)) != 0u) ? 1u : 0u)) <= ((sizes.x - _e16) - 1u))) {
                bool _e105 = real(low_5);
                local_19 = _e105;
            } else {
                local_19 = false;
            }
            bool _e107 = local_19;
            return ((_e107 && (low_5 >= 0.0)) && (low_5 <= 20.0));
        }
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Node {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct Heights {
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
struct Raised {
    float raised;
    float most;
    bool grains;
    bool on_heights;
    Heights d;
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
struct Ground {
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
struct Slot {
    Heights d;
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
struct Axes {
    vec3 u;
    vec3 v;
    bool ok;
};
struct Meeting {
    vec3 way;
    vec2 uv;
    bool ok;
};
struct Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
    vec4 albedo;
};
struct Rays {
    uvec4 count;
};
layout(std430, binding = 0) readonly buffer Block0 { Triangle b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(bool crosses(vec3 from, vec3 way, vec3 low, vec3 high, float far) {
    float entry = 0.0;
    float leave = 0.0;
    int axis = 0;
    bool local = false;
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
            float q = from[_e25];
            int _e27 = axis;
            float v_10 = way[_e27];
            if ((abs(v_10) < 1e-10)) {
                int _e32 = axis;
                if (!((q < low[_e32]))) {
                    int _e38 = axis;
                    local = (q > high[_e38]);
                } else {
                    local = true;
                }
                bool _e42 = local;
                if (_e42) {
                    return false;
                }
                continue;
            }
            int _e44 = axis;
            float a_3 = ((low[_e44] - q) / v_10);
            int _e48 = axis;
            float b_4 = ((high[_e48] - q) / v_10);
            float _e52 = entry;
            entry = max(_e52, min(a_3, b_4));
            float _e55 = leave;
            leave = min(_e55, max(a_3, b_4));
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
NEMI_COMPUTE_GLSL(R"(int wrapped(int i, int n, bool repeats) {
    if (!(repeats)) {
        return min(max(i, 0), (n - 1));
    }
    int m_1 = (i - n * (i / n));
    return ((m_1 < 0) ? (m_1 + n) : m_1);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool far_cell(ivec2 c) {
    return ((((c.x < -100000001) || (c.y < -100000001)) || (c.x > 100000001)) || (c.y > 100000001));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool real2_(vec2 v_1) {
    bool local_3 = false;
    bool _e2 = real(v_1.x);
    if (_e2) {
        bool _e6 = real(v_1.y);
        local_3 = _e6;
    } else {
        local_3 = false;
    }
    bool _e8 = local_3;
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool right_metric(vec2 m) {
    bool _e1 = real2_(m);
    return ((((_e1 && (m.x >= 1e-5)) && (m.y >= 1e-5)) && (m.x <= 10000.0)) && (m.y <= 10000.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool real4_(vec4 v_3) {
    bool local_4 = false;
    bool _e2 = real2_(v_3.xy);
    if (_e2) {
        bool _e6 = real2_(v_3.zw);
        local_4 = _e6;
    } else {
        local_4 = false;
    }
    bool _e8 = local_4;
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool right_grains(Heights d) {
    bool local_5 = false;
    bool _e6 = real4_(vec4(d.cell, d.small, d.large, d.grain));
    if (_e6) {
        bool _e12 = real2_(vec2(d.aspect, d.density));
        local_5 = _e12;
    } else {
        local_5 = false;
    }
    bool _e14 = local_5;
    return ((((((((((_e14 && (d.cell >= 1e-6)) && (d.cell <= 1000.0)) && (d.small > 0.0)) && (d.large >= d.small)) && (d.large <= d.cell)) && (d.grain > 0.0)) && (d.aspect > 0.0)) && (d.aspect <= 1.0)) && (d.density > 0.0)) && (d.density <= 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 turned(vec4 rows, vec2 p) {
    return vec2(dot(rows.xy, p), dot(rows.zw, p));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool detailed(Slot s, vec2 p_1, float print, float travel) {
    bool local_6 = false;
    vec2 _e6 = turned(s.rows, p_1);
    vec2 uv_5 = (s.phase + _e6);
    bool _e8 = real2_(uv_5);
    if (_e8) {
        float _e11 = largest(uv_5);
        local_6 = ((_e11 + (travel * s.frequency)) < 1024.0);
    } else {
        local_6 = false;
    }
    bool _e18 = local_6;
    return (_e18 && ((print * s.frequency) <= 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool margin(vec2 part, float metres, float spacing) {
    float m_2 = (metres / spacing);
    return (((((m_2 < 0.5) && (part.x > m_2)) && (part.y > m_2)) && (part.x < (1.0 - m_2))) && (part.y < (1.0 - m_2)));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 quarter(vec2 uv, uint turn) {
    if ((turn == 1u)) {
        return vec2(-(uv.y), uv.x);
    }
    if ((turn == 2u)) {
        return -(uv);
    }
    if ((turn == 3u)) {
        return vec2(uv.y, -(uv.x));
    }
    return uv;
}

)"),
NEMI_COMPUTE_GLSL(R"(Axes axes(vec3 e1_1, vec3 e2_1, vec2 du_1, vec2 dv_1, vec3 normal) {
    bool local_7 = false;
    Axes none = Axes(vec3(0.0), vec3(0.0), false);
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
        local_7 = !(_e49);
    } else {
        local_7 = true;
    }
    bool _e52 = local_7;
    if ((((_e52 || (abs((dot(across, across) - 1.0)) > 0.02)) || (abs((dot(along, along) - 1.0)) > 0.02)) || (abs(dot(across, along)) > 0.02))) {
        return none;
    }
    vec3 u_6 = normalize(across);
    vec3 v_11 = normalize((along - (u_6 * dot(u_6, along))));
    if ((abs(dot(normalize(cross(u_6, v_11)), normal)) < 0.995)) {
        return none;
    }
    return Axes(u_6, v_11, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool taken(float r, float start, float step_, float farthest) {
    if (!(((r >= -1e-5) && (r <= 1.00001)))) {
        return false;
    }
    float t_1 = (start + (clamp(r, 0.0, 1.0) * step_));
    return ((t_1 > 0.0) && (t_1 < farthest));
}

)"),
NEMI_COMPUTE_GLSL(R"(float last_root(float a_1, float b, float c_1, float start_1, float step_1, float farthest_1) {
    float best_1 = -1.0;
    float scale_5 = max(abs(a_1), max(abs(b), abs(c_1)));
    if (!((scale_5 > 0.0))) {
        return -1.0;
    }
    float x_5 = (a_1 / scale_5);
    float y_3 = (b / scale_5);
    float z_1 = (c_1 / scale_5);
    if ((abs(x_5) <= 1e-7)) {
        if ((abs(y_3) <= 1e-7)) {
            return -1.0;
        }
        bool _e32 = taken((-(z_1) / y_3), start_1, step_1, farthest_1);
        return (_e32 ? clamp((-(z_1) / y_3), 0.0, 1.0) : -1.0);
    }
    float inner = ((y_3 * y_3) - ((4.0 * x_5) * z_1));
    if ((inner < 0.0)) {
        return -1.0;
    }
    float s_11 = sqrt(inner);
    float q_1 = (-0.5 * (y_3 + ((y_3 < 0.0) ? -(s_11) : s_11)));
    float first_1 = ((q_1 == 0.0) ? (-(y_3) / (2.0 * x_5)) : (q_1 / x_5));
    float second = ((q_1 == 0.0) ? first_1 : (z_1 / q_1));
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
NEMI_COMPUTE_GLSL(R"(float height_buf2_(uint head_2, Heights d_1, int x_2, int y) {
    int _e7 = wrapped(y, int(d_1.high), true);
    int _e14 = wrapped(x_2, int(d_1.wide), true);
    uint i_9 = (((uint(_e7) * d_1.wide) + uint(_e14)) * (d_1.encoding + 1u));
    uint _e22 = byte_of_buf1_(head_2, d_1.data, i_9);
    if ((d_1.encoding == 0u)) {
        return clamp(((((float(_e22) * 0.003921569) * 2.0) - 1.0) * d_1.bound), -(d_1.bound), d_1.bound);
    }
    uint _e44 = byte_of_buf1_(head_2, d_1.data, (i_9 + 1u));
    int code = (int(((_e22 << 8u) | _e44)) - 32768);
    return clamp((float(min(max(code, -32767), 32767)) * (d_1.bound / 32767.0)), -(d_1.bound), d_1.bound);
}

)"),
NEMI_COMPUTE_GLSL(R"(float smooth_height_buf3_(uint head_3, Heights d_2, vec2 uv_1) {
    vec2 place = ((fract(uv_1) * vec2(float(d_2.wide), float(d_2.high))) - vec2(0.5));
    vec2 low_3 = floor(place);
    vec2 f = (place - low_3);
    int x_6 = int(low_3.x);
    int y_4 = int(low_3.y);
    float _e19 = height_buf2_(head_3, d_2, x_6, y_4);
    float _e22 = height_buf2_(head_3, d_2, (x_6 + 1), y_4);
    float upper = mix(_e19, _e22, f.x);
    float _e27 = height_buf2_(head_3, d_2, x_6, (y_4 + 1));
    float _e32 = height_buf2_(head_3, d_2, (x_6 + 1), (y_4 + 1));
    return mix(upper, mix(_e27, _e32, f.x), f.y);
}

)"),
NEMI_COMPUTE_GLSL(R"(float with_grains_buf4_(uint head_4, Raised s_1) {
    bool local_8 = false;
    ivec2 low_1 = ivec2(-1, -1);
    ivec2 wide = ivec2(3, 3);
    bool local_9 = false;
    float best_2 = 0.0;
    int i_3 = 0;
    bool local_10 = false;
    float z = 0.0;
    float h = 0.0;
    bool local_11 = false;
    Heights d_5 = s_1.d;
    float ground = s_1.raised;
    bool _e5 = real2_(s_1.lattice);
    if (!(!(_e5))) {
        float _e11 = largest(s_1.lattice);
        local_8 = (_e11 >= 1048576.0);
    } else {
        local_8 = true;
    }
    bool _e15 = local_8;
    if (_e15) {
        return ground;
    }
    float _e20 = largest(s_1.lattice);
    float print_3 = max(max((s_1.print / d_5.cell), (_e20 * 2.3841858e-7)), 1e-8);
    float tall = ((d_5.grain / d_5.cell) * smoothstep(2.0, 8.0, ((d_5.large / d_5.cell) / print_3)));
    if (!((tall > 1e-6))) {
        return ground;
    }
    vec2 corner_2 = floor(s_1.lattice);
    vec2 part_2 = (s_1.lattice - corner_2);
    float total = (d_5.bound / d_5.cell);
    float farthest_4 = (s_1.farthest / d_5.cell);
    if (s_1.on_heights) {
        vec2 sweep = (s_1.way.xy * min(farthest_4, (min(total, ((total * s_1.fade) + tall)) / s_1.way.z)));
        bool _e70 = real2_(sweep);
        if (!(!(_e70))) {
            float _e75 = largest(sweep);
            local_9 = (_e75 > 64.0);
        } else {
            local_9 = true;
        }
        bool _e79 = local_9;
        if (_e79) {
            return ground;
        }
        low_1 = ivec2(int(floor((min(part_2.x, (part_2.x + sweep.x)) - 0.5))), int(floor((min(part_2.y, (part_2.y + sweep.y)) - 0.5))));
        int _e109 = low_1.x;
        int _e123 = low_1.y;
        wide = ivec2(((int(floor((max(part_2.x, (part_2.x + sweep.x)) + 0.5))) - _e109) + 1), ((int(floor((max(part_2.y, (part_2.y + sweep.y)) + 0.5))) - _e123) + 1));
        int _e129 = wide.x;
        int _e133 = wide.y;
        int _e138 = wide.x;
        int _e140 = wide.y;
        if ((((_e129 <= 0) || (_e133 <= 0)) || ((_e138 * _e140) > 64))) {
            return ground;
        }
    }
    best_2 = (ground / d_5.cell);
    int _e149 = wide.x;
    int _e151 = wide.y;
    int i_end2_ = (_e149 * _e151);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e363 = i_3;
            i_3 = (_e363 + 1);
        }
        loop_init_1 = false;
        int _e155 = i_3;
        if ((_e155 < i_end2_)) {
        } else {
            break;
        }
        {
            int _e158 = low_1.x;
            int _e159 = i_3;
            int _e161 = wide.x;
            int x_7 = (_e158 + (_e159 - _e161 * (_e159 / _e161)));
            int _e165 = low_1.y;
            int _e166 = i_3;
            int _e168 = wide.x;
            int y_5 = (_e165 + (_e166 / _e168));
            ivec2 key = ivec2(((s_1.key.x + int(corner_2.x)) + x_7), ((s_1.key.y + int(corner_2.y)) + y_5));
            if ((d_5.density < 1.0)) {
                float _e191 = random(d_5.seed, key, 0u);
                local_10 = (_e191 >= d_5.density);
            } else {
                local_10 = false;
            }
            bool _e195 = local_10;
            if (_e195) {
                continue;
            }
            float _e203 = random(d_5.seed, key, 1u);
            float _e206 = random(d_5.seed, key, 2u);
            vec2 centre = ((vec2(float(x_7), float(y_5)) + (vec2(0.35) + (vec2(_e203, _e206) * 0.3))) - part_2);
            z = 0.0;
            h = tall;
            if (s_1.on_heights) {
                if ((s_1.fade > 0.0)) {
                    vec2 at_3 = (s_1.uv + (((s_1.across * centre.x) + (s_1.along * centre.y)) * d_5.cell));
                    bool _e231 = real2_(at_3);
                    if (!(!(_e231))) {
                        float _e242 = largest((at_3 * vec2(float(d_5.wide), float(d_5.high))));
                        local_11 = (_e242 >= 1048576.0);
                    } else {
                        local_11 = true;
                    }
                    bool _e246 = local_11;
                    if (_e246) {
                        return ground;
                    }
                    float _e247 = smooth_height_buf3_(head_4, d_5, at_3);
                    bool _e248 = real(_e247);
                    if ((!(_e248) || (abs(_e247) > (d_5.bound * 1.000001)))) {
                        return ground;
                    }
                    z = clamp(((_e247 / d_5.cell) * s_1.fade), -(total), total);
                }
                float _e262 = z;
                h = min(tall, (total - _e262));
            }
            float _e265 = h;
            float _e268 = z;
            float _e269 = h;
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
            float start_3 = (_e302 / s_1.way.z);
            if ((start_3 >= farthest_4)) {
                continue;
            }
            vec3 q_2 = vec3((((s_1.way.xy * start_3) - centre) / vec2(ru, rv)), 0.0);
            float _e316 = h;
            vec3 e = (s_1.way / vec3(ru, rv, _e316));
            float a_4 = dot(e, e);
            float b_5 = dot(q_2, e);
            float inner_1 = ((b_5 * b_5) - (a_4 * (dot(q_2, q_2) - 1.0)));
            bool _e327 = real(inner_1);
            if ((!(_e327) || !(((inner_1 >= 0.0) && (a_4 > 0.0))))) {
                continue;
            }
            float more = ((sqrt(inner_1) - b_5) / a_4);
            float t_2 = (start_3 + more);
            bool _e340 = real(t_2);
            float _e342 = best_2;
            if ((((!(_e340) || (t_2 <= _e342)) || (t_2 >= farthest_4)) || ((q_2.z + (e.z * more)) < 0.0))) {
                continue;
            }
            if ((s_1.on_heights && ((t_2 * s_1.way.z) > (total * 1.000001)))) {
                continue;
            }
            best_2 = t_2;
        }
    }
    float _e365 = best_2;
    return (_e365 * d_5.cell);
}

)"),
NEMI_COMPUTE_GLSL(R"(Meeting meeting_buf7_(uint head_7, uint at, float u, float v_4, vec2 scale, vec3 e1_2, vec3 e2_2, vec3 way_2) {
    Meeting none_1 = Meeting(vec3(0.0), vec2(0.0), false);
    vec2 _e16 = pair_buf6_(head_7, (at + 1u));
    vec2 _e19 = pair_buf6_(head_7, (at + 3u));
    vec2 _e22 = pair_buf6_(head_7, (at + 5u));
    vec3 face = cross(e1_2, e2_2);
    float n2_1 = dot(face, face);
    bool _e25 = real(n2_1);
    if ((!(_e25) || !((n2_1 > 1e-20)))) {
        return none_1;
    }
    vec3 normal_1 = (face / vec3(sqrt(n2_1)));
    Axes _e38 = axes(e1_2, e2_2, ((_e19 - _e16) * scale), ((_e22 - _e16) * scale), normal_1);
    if (!(_e38.ok)) {
        return none_1;
    }
    vec3 back = vec3(dot(-(way_2), _e38.u), dot(-(way_2), _e38.v), dot(-(way_2), normal_1));
    bool _e50 = real3_(back);
    if (((!(_e50) || (back.z < 0.6)) || (abs((dot(back, back) - 1.0)) > 0.001))) {
        return none_1;
    }
    return Meeting(back, (((_e16 * ((1.0 - u) - v_4)) + (_e19 * u)) + (_e22 * v_4)), true);
}

)"),
NEMI_COMPUTE_GLSL(R"(Raised over_plane_buf8_(uint head_8, uint triangle, float u_1, float v_5, float base_1, float limit_2, vec2 cone_2, vec3 e1_3, vec3 e2_3, vec3 way_3) {
    Raised s_2 = Raised(0.0, 0.0, false, false, Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), ivec2(0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    Raised _e10 = flat_();
    s_2 = _e10;
    uint at_4 = (triangle * 12u);
    uint _e18 = b_nodes[head_8].info.y;
    if ((triangle >= _e18)) {
        Raised _e20 = s_2;
        return _e20;
    }
    Meeting _e23 = meeting_buf7_(head_8, at_4, u_1, v_5, vec2(1.0), e1_3, e2_3, way_3);
    if (!(_e23.ok)) {
        Raised _e26 = s_2;
        return _e26;
    }
    uint _e29 = word_buf0_(head_8, (at_4 + 7u));
    uint _e32 = word_buf0_(head_8, _e29);
    s_2.d.seed = _e32;
    float _e37 = number_buf5_(head_8, (_e29 + 1u));
    s_2.d.cell = _e37;
    float _e42 = number_buf5_(head_8, (_e29 + 2u));
    s_2.d.small = _e42;
    float _e47 = number_buf5_(head_8, (_e29 + 3u));
    s_2.d.large = _e47;
    float _e52 = number_buf5_(head_8, (_e29 + 4u));
    s_2.d.grain = _e52;
    float _e57 = number_buf5_(head_8, (_e29 + 5u));
    s_2.d.aspect = _e57;
    float _e62 = number_buf5_(head_8, (_e29 + 6u));
    s_2.d.density = _e62;
    float _e67 = s_2.d.cell;
    s_2.lattice = (_e23.uv / vec2(_e67));
    s_2.way = _e23.way;
    float _e73 = wide_at(cone_2, base_1, limit_2);
    s_2.print = ((2.0 * _e73) / _e23.way.z);
    s_2.farthest = (base_1 - 0.001);
    s_2.grains = true;
    Raised _e84 = s_2;
    return _e84;
}

)"),
NEMI_COMPUTE_GLSL(R"(float out_of_heights_buf9_(uint head_9, Heights d_3, vec2 uv_2, vec3 way_4, float fade, float farthest_2) {
    bool local_12 = false;
    int x_3 = 0;
    int y_1 = 0;
    float start_2 = 0.0;
    float best_3 = 0.0;
    int i_6 = 0;
    if (!((fade > 0.0))) {
        return 0.0;
    }
    vec2 size_1 = vec2(float(d_3.wide), float(d_3.high));
    vec2 speed = ((size_1 / d_3.metric) * way_4.xy);
    vec2 from_3 = ((fract(uv_2) * size_1) - vec2(0.5));
    float limit_8 = min(((d_3.bound * fade) / way_4.z), farthest_2);
    if (!(!((limit_8 > 0.0)))) {
        bool _e35 = real2_(speed);
        local_12 = !(_e35);
    } else {
        local_12 = true;
    }
    bool _e38 = local_12;
    if (_e38) {
        return -1.0;
    }
    x_3 = int(floor(from_3.x));
    y_1 = int(floor(from_3.y));
    int _e52 = x_3;
    if (((speed.x < 0.0) && (from_3.x == float(_e52)))) {
        int _e56 = x_3;
        x_3 = (_e56 - 1);
    }
    int _e63 = y_1;
    if (((speed.y < 0.0) && (from_3.y == float(_e63)))) {
        int _e67 = y_1;
        y_1 = (_e67 - 1);
    }
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e230 = i_6;
            i_6 = (_e230 + 1);
        }
        loop_init_2 = false;
        int _e77 = i_6;
        if ((_e77 < 64)) {
        } else {
            break;
        }
        {
            int _e79 = x_3;
            float tx = ((speed.x == 0.0) ? limit_8 : ((float((_e79 + ((speed.x > 0.0) ? 1 : 0))) - from_3.x) / speed.x));
            int _e96 = y_1;
            float ty = ((speed.y == 0.0) ? limit_8 : ((float((_e96 + ((speed.y > 0.0) ? 1 : 0))) - from_3.y) / speed.y));
            float end = min(limit_8, min(tx, ty));
            bool _e115 = real(end);
            float _e117 = start_2;
            if ((!(_e115) || (end < _e117))) {
                return -1.0;
            }
            int _e121 = x_3;
            int _e122 = y_1;
            float _e123 = height_buf2_(head_9, d_3, _e121, _e122);
            int _e124 = x_3;
            int _e127 = y_1;
            float _e128 = height_buf2_(head_9, d_3, (_e124 + 1), _e127);
            float a_5 = (_e128 - _e123);
            int _e130 = x_3;
            int _e131 = y_1;
            float _e134 = height_buf2_(head_9, d_3, _e130, (_e131 + 1));
            float b_6 = (_e134 - _e123);
            int _e136 = x_3;
            int _e139 = y_1;
            float _e142 = height_buf2_(head_9, d_3, (_e136 + 1), (_e139 + 1));
            float c_2 = ((_e142 - a_5) - _e134);
            float _e145 = start_2;
            float part_3 = (end - _e145);
            if ((part_3 > 0.0)) {
                float _e149 = start_2;
                int _e152 = x_3;
                int _e154 = y_1;
                vec2 f_1 = ((from_3 + (speed * _e149)) - vec2(float(_e152), float(_e154)));
                vec2 e_1 = (speed * part_3);
                float _e195 = start_2;
                float _e198 = start_2;
                float _e199 = last_root((((fade * c_2) * e_1.x) * e_1.y), ((fade * (((a_5 * e_1.x) + (b_6 * e_1.y)) + (c_2 * ((f_1.x * e_1.y) + (f_1.y * e_1.x))))) - (way_4.z * part_3)), ((fade * (((_e123 + (a_5 * f_1.x)) + (b_6 * f_1.y)) + ((c_2 * f_1.x) * f_1.y))) - (way_4.z * _e195)), _e198, part_3, farthest_2);
                if ((_e199 >= 0.0)) {
                    float _e202 = start_2;
                    float t_3 = (_e202 + (_e199 * part_3));
                    float _e205 = best_3;
                    if (((t_3 > _e205) && (t_3 < farthest_2))) {
                        best_3 = t_3;
                    }
                }
            }
            if ((end >= limit_8)) {
                float _e210 = best_3;
                return _e210;
            }
            if ((tx <= end)) {
                int _e212 = x_3;
                x_3 = (_e212 + ((speed.x > 0.0) ? 1 : -1));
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
NEMI_COMPUTE_GLSL(R"(Heights heights_at_buf10_(uint head_10, uint at_1) {
    Heights d_4 = Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false);
    bool local_13 = false;
    bool local_14 = false;
    bool local_15 = false;
    Heights _e2 = no_heights();
    d_4 = _e2;
    uint words_1 = b_nodes[head_10].info.w;
    bool _e10 = inside(at_1, 16u, words_1);
    if (!(_e10)) {
        Heights _e12 = d_4;
        return _e12;
    }
    uint _e14 = word_buf0_(head_10, at_1);
    d_4.encoding = _e14;
    uint _e18 = word_buf0_(head_10, (at_1 + 1u));
    d_4.wide = _e18;
    uint _e22 = word_buf0_(head_10, (at_1 + 2u));
    d_4.high = _e22;
    uint _e26 = word_buf0_(head_10, (at_1 + 3u));
    d_4.data = _e26;
    vec2 _e30 = pair_buf6_(head_10, (at_1 + 4u));
    d_4.metric = _e30;
    float _e34 = number_buf5_(head_10, (at_1 + 6u));
    d_4.bound = _e34;
    uint _e38 = word_buf0_(head_10, (at_1 + 7u));
    d_4.mode = _e38;
    uint _e40 = d_4.encoding;
    uint _e44 = d_4.mode;
    uint _e49 = d_4.wide;
    uint _e54 = d_4.high;
    uint _e59 = d_4.wide;
    uint _e64 = d_4.high;
    if (((((((_e40 > 1u) || (_e44 > 1u)) || (_e49 < 2u)) || (_e54 < 2u)) || (_e59 > 512u)) || (_e64 > 512u))) {
        Heights _e68 = d_4;
        return _e68;
    }
    vec2 _e70 = d_4.metric;
    bool _e71 = right_metric(_e70);
    if (!(!(_e71))) {
        float _e77 = d_4.bound;
        bool _e78 = real(_e77);
        local_13 = !(_e78);
    } else {
        local_13 = true;
    }
    bool _e81 = local_13;
    float _e83 = d_4.bound;
    float _e89 = d_4.bound;
    if (((_e81 || !((_e83 > 0.0))) || (_e89 > 10.0))) {
        Heights _e93 = d_4;
        return _e93;
    }
    uint _e95 = d_4.wide;
    uint _e97 = d_4.high;
    uint _e100 = d_4.encoding;
    uint bytes = ((_e95 * _e97) * (_e100 + 1u));
    uint _e106 = word_buf0_(head_10, (at_1 + 15u));
    if (!((_e106 != bytes))) {
        uint _e112 = d_4.data;
        bool _e117 = inside(_e112, ((bytes + 3u) / 4u), words_1);
        local_14 = !(_e117);
    } else {
        local_14 = true;
    }
    bool _e120 = local_14;
    if (_e120) {
        Heights _e121 = d_4;
        return _e121;
    }
    uint _e125 = word_buf0_(head_10, (at_1 + 8u));
    d_4.seed = _e125;
    float _e129 = number_buf5_(head_10, (at_1 + 9u));
    d_4.cell = _e129;
    float _e133 = number_buf5_(head_10, (at_1 + 10u));
    d_4.small = _e133;
    float _e137 = number_buf5_(head_10, (at_1 + 11u));
    d_4.large = _e137;
    float _e141 = number_buf5_(head_10, (at_1 + 12u));
    d_4.grain = _e141;
    float _e145 = number_buf5_(head_10, (at_1 + 13u));
    d_4.aspect = _e145;
    float _e149 = number_buf5_(head_10, (at_1 + 14u));
    d_4.density = _e149;
    uint _e152 = d_4.mode;
    if (!((_e152 == 0u))) {
        Heights _e158 = d_4;
        bool _e159 = right_grains(_e158);
        float _e161 = d_4.grain;
        float _e163 = d_4.bound;
        float _e166 = d_4.cell;
        local_15 = (_e159 && (min(_e161, _e163) <= (0.5 * _e166)));
    } else {
        local_15 = true;
    }
    bool _e172 = local_15;
    d_4.ok = _e172;
    Heights _e173 = d_4;
    return _e173;
}

)"),
NEMI_COMPUTE_GLSL(R"(Raised over_heights_buf11_(uint head_11, uint triangle_1, float u_2, float v_6, float base_2, float limit_3, vec2 cone_3, vec3 e1_4, vec3 e2_4, vec3 way_5) {
    Raised s_3 = Raised(0.0, 0.0, false, false, Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), ivec2(0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    bool local_16 = false;
    bool local_17 = false;
    bool local_18 = false;
    float scale_1 = 0.0;
    Raised _e10 = flat_();
    s_3 = _e10;
    uvec4 info = b_nodes[head_11].info;
    uint at_5 = (triangle_1 * 12u);
    if (!((triangle_1 >= info.y))) {
        bool _e25 = inside(at_5, 12u, info.w);
        local_16 = !(_e25);
    } else {
        local_16 = true;
    }
    bool _e28 = local_16;
    if (!(_e28)) {
        uint _e32 = word_buf0_(head_11, at_5);
        local_17 = (~(_e32) != 2u);
    } else {
        local_17 = true;
    }
    bool _e37 = local_17;
    if (_e37) {
        Raised _e38 = s_3;
        return _e38;
    }
    uint _e41 = word_buf0_(head_11, (at_5 + 7u));
    Heights _e42 = heights_at_buf10_(head_11, _e41);
    if (!(_e42.ok)) {
        Raised _e45 = s_3;
        return _e45;
    }
    Meeting _e47 = meeting_buf7_(head_11, at_5, u_2, v_6, _e42.metric, e1_4, e2_4, way_5);
    if (!(_e47.ok)) {
        Raised _e50 = s_3;
        return _e50;
    }
    vec2 size_2 = vec2(float(_e42.wide), float(_e42.high));
    bool _e58 = real2_((_e47.uv * size_2));
    if (!(!(_e58))) {
        float _e65 = largest((_e47.uv * size_2));
        local_18 = (_e65 >= 1048576.0);
    } else {
        local_18 = true;
    }
    bool _e69 = local_18;
    if (_e69) {
        Raised _e70 = s_3;
        return _e70;
    }
    float _e71 = wide_at(cone_3, base_2, limit_3);
    float _e80 = largest((_e47.uv * _e42.metric));
    float print_4 = max(((2.0 * _e71) / _e47.way.z), (_e80 * 2.3841858e-7));
    bool _e84 = real(print_4);
    if ((!(_e84) || (print_4 < 0.0))) {
        Raised _e89 = s_3;
        return _e89;
    }
    vec2 fine = (size_2 / _e42.metric);
    float still = (1.0 - smoothstep(0.25, 1.0, (print_4 * max(fine.x, fine.y))));
    vec2 travel_1 = (abs(_e47.way.xy) * ((_e42.bound * still) / _e47.way.z));
    scale_1 = (60.0 / max(60.0, dot(travel_1, fine)));
    if ((_e42.mode == 1u)) {
        float _e119 = scale_1;
        scale_1 = min(_e119, ((8.0 * _e42.cell) / max((8.0 * _e42.cell), (travel_1.x + travel_1.y))));
    }
    s_3.farthest = (base_2 - 0.001);
    float _e136 = s_3.farthest;
    if (!((_e136 > 0.0))) {
        Raised _e140 = s_3;
        return _e140;
    }
    float _e142 = scale_1;
    s_3.fade = (still * _e142);
    float _e148 = s_3.fade;
    float _e150 = s_3.farthest;
    float _e151 = out_of_heights_buf9_(head_11, _e42, _e47.uv, _e47.way, _e148, _e150);
    s_3.raised = _e151;
    float _e153 = s_3.raised;
    if ((_e153 < 0.0)) {
        Raised _e156 = s_3;
        return _e156;
    }
    s_3.most = (2.0 * _e42.bound);
    s_3.grains = (_e42.mode == 1u);
    s_3.on_heights = true;
    s_3.d = _e42;
    s_3.d.grain = min(_e42.grain, _e42.bound);
    s_3.lattice = ((_e47.uv * _e42.metric) / vec2(_e42.cell));
    s_3.uv = _e47.uv;
    s_3.across = vec2((1.0 / _e42.metric.x), 0.0);
    s_3.along = vec2(0.0, (1.0 / _e42.metric.y));
    s_3.way = _e47.way;
    s_3.print = print_4;
    Raised _e199 = s_3;
    return _e199;
}

)"),
NEMI_COMPUTE_GLSL(R"(float texel_buf12_(uint head_12, uint level, int x_4, int y_2, uint flags) {
    uint _e5 = word_buf0_(head_12, level);
    int _e11 = wrapped(x_4, int(_e5), ((flags & 4u) != 0u));
    uint _e14 = word_buf0_(head_12, (level + 1u));
    int _e20 = wrapped(y_2, int(_e14), ((flags & 8u) != 0u));
    uint _e23 = word_buf0_(head_12, (level + 2u));
    uint _e28 = byte_of_buf1_(head_12, _e23, ((uint(_e20) * _e5) + uint(_e11)));
    return (float(_e28) * 0.003921569);
}

)"),
NEMI_COMPUTE_GLSL(R"(float picture_buf13_(uint head_13, uint level_1, vec2 uv_3, uint flags_1) {
    vec2 at_6 = vec2((((flags_1 & 4u) != 0u) ? (uv_3.x - floor(uv_3.x)) : clamp(uv_3.x, 0.0, 1.0)), (((flags_1 & 8u) != 0u) ? (uv_3.y - floor(uv_3.y)) : clamp(uv_3.y, 0.0, 1.0)));
    uint _e31 = word_buf0_(head_13, level_1);
    uint _e35 = word_buf0_(head_13, (level_1 + 1u));
    vec2 place_1 = (at_6 * vec2(float(_e31), float(_e35)));
    if (((flags_1 & 3u) == 0u)) {
        float _e49 = texel_buf12_(head_13, level_1, int(floor(place_1.x)), int(floor(place_1.y)), flags_1);
        return _e49;
    }
    vec2 low_4 = floor((place_1 - vec2(0.5)));
    vec2 f_2 = ((place_1 - vec2(0.5)) - low_4);
    int x_8 = int(low_4.x);
    int y_6 = int(low_4.y);
    float _e62 = texel_buf12_(head_13, level_1, x_8, y_6, flags_1);
    float _e65 = texel_buf12_(head_13, level_1, (x_8 + 1), y_6, flags_1);
    float upper_1 = mix(_e62, _e65, f_2.x);
    float _e70 = texel_buf12_(head_13, level_1, x_8, (y_6 + 1), flags_1);
    float _e75 = texel_buf12_(head_13, level_1, (x_8 + 1), (y_6 + 1), flags_1);
    return mix(upper_1, mix(_e70, _e75, f_2.x), f_2.y);
}

)"),
NEMI_COMPUTE_GLSL(R"(float contrast_buf14_(uint head_14, Slot s_4, vec2 uv_4) {
    uint low_5 = uint(floor(s_4.level));
    uint high_2 = min((low_5 + 1u), (s_4.level_count - 1u));
    float _e17 = picture_buf13_(head_14, (s_4.levels + (low_5 * 4u)), uv_4, 13u);
    if ((high_2 == low_5)) {
        return _e17;
    }
    float _e24 = picture_buf13_(head_14, (s_4.levels + (high_2 * 4u)), uv_4, 13u);
    return mix(_e17, _e24, (s_4.level - float(low_5)));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 material_buf15_(uint head_15, Slot s_5, bool plain, bool blend, vec2 p_2) {
    float h_1 = 0.0;
    float b_1 = 0.0;
    uint i_7 = 0u;
    vec2 _e7 = turned(s_5.rows, p_2);
    vec2 uv_6 = (s_5.phase + _e7);
    vec2 advance = floor((uv_6 * 0.25));
    vec2 phase = (uv_6 - (advance * 4.0));
    uvec2 corner_3 = uvec2((s_5.patch_.x + uint(int(advance.x))), (s_5.patch_.y + uint(int(advance.y))));
    vec2 f_3 = vec2(smoothstep(0.0, 4.0, phase.x), smoothstep(0.0, 4.0, phase.y));
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            uint _e132 = i_7;
            i_7 = (_e132 + 1u);
        }
        loop_init_3 = false;
        uint _e44 = i_7;
        if ((_e44 < 4u)) {
        } else {
            break;
        }
        {
            uint _e46 = i_7;
            uint x_9 = (_e46 & 1u);
            uint _e49 = i_7;
            uint y_7 = (_e49 >> 1u);
            uint _e67 = i_7;
            float weight_2 = (plain ? ((_e67 == 0u) ? 1.0 : 0.0) : (((x_9 != 0u) ? f_3.x : (1.0 - f_3.x)) * ((y_7 != 0u) ? f_3.y : (1.0 - f_3.y))));
            if ((weight_2 <= 0.0)) {
                continue;
            }
            uint _e89 = mixed(((((corner_3.x + x_9) * 2654435769u) ^ ((corner_3.y + y_7) * 2246822507u)) ^ (s_5.index * 3266489909u)));
            uint hash = (plain ? 0u : _e89);
            vec2 _e100 = quarter((phase - (vec2(float(x_9), float(y_7)) * 4.0)), (hash & 3u));
            vec2 at_7 = (_e100 + (vec2(float(((hash >> 8u) & 255u)), float(((hash >> 16u) & 255u))) / vec2(256.0)));
            float _e116 = h_1;
            float _e118 = smooth_height_buf3_(head_15, s_5.d, at_7);
            h_1 = (_e116 + (weight_2 * clamp((_e118 * s_5.amplitude), -(s_5.bound), s_5.bound)));
            if (blend) {
                float _e127 = b_1;
                float _e128 = contrast_buf14_(head_15, s_5, at_7);
                b_1 = (_e127 + (weight_2 * _e128));
            }
        }
    }
    float _e134 = h_1;
    float _e139 = b_1;
    return vec2(clamp(_e134, -(s_5.bound), s_5.bound), clamp(_e139, 0.0, 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(float field_buf16_(uint head_16, Slot a_2, Slot b_2, bool both, bool plain_1, float weight, float strength, vec2 p_3, float bound) {
    vec2 one = vec2(0.0);
    vec2 two = vec2(0.0);
    int k = 0;
    Slot s_6 = Slot(Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), 0u, 0u, 0u, 0u, 0u, vec2(0.0), vec2(0.0), ivec2(0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, vec4(0.0), vec2(0.0), uvec2(0u), false);
    float share = 0.0;
    int k_end5_ = (both ? 2 : 1);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e34 = k;
            k = (_e34 + 1);
        }
        loop_init_4 = false;
        int _e20 = k;
        if ((_e20 < k_end5_)) {
        } else {
            break;
        }
        {
            s_6 = a_2;
            int _e23 = k;
            if ((_e23 == 1)) {
                s_6 = b_2;
            }
            Slot _e26 = s_6;
            vec2 _e29 = material_buf15_(head_16, _e26, plain_1, (strength > 0.0), p_3);
            int _e30 = k;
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
    share = weight;
    if ((strength > 0.0)) {
        float _e45 = one.y;
        float low_6 = ((1.0 - weight) * exp2((strength * _e45)));
        float _e50 = two.y;
        float high_3 = (weight * exp2((strength * _e50)));
        share = (high_3 / (low_6 + high_3));
    }
    float _e57 = one.x;
    float _e59 = two.x;
    float _e60 = share;
    return clamp(mix(_e57, _e59, _e60), -(bound), bound);
}

)"),
NEMI_COMPUTE_GLSL(R"(Slot prepared_buf17_(uint head_17, Slot slot, uint scale_2, bool plain_2, vec2 p_4, float print_1, float unsure) {
    Slot s_7 = Slot(Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), 0u, 0u, 0u, 0u, 0u, vec2(0.0), vec2(0.0), ivec2(0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, vec4(0.0), vec2(0.0), uvec2(0u), false);
    bool local_19 = false;
    bool local_20 = false;
    bool local_21 = false;
    bool local_22 = false;
    bool local_23 = false;
    s_7 = slot;
    s_7.ok = false;
    uint _e11 = s_7.flags;
    if (!(((_e11 & 1u) == 0u))) {
        Slot _e19 = s_7;
        bool _e21 = detailed(_e19, p_4, print_1, 0.0);
        local_19 = !(_e21);
    } else {
        local_19 = true;
    }
    bool _e24 = local_19;
    if (_e24) {
        Slot _e25 = s_7;
        return _e25;
    }
    vec2 _e27 = s_7.phase;
    vec4 _e29 = s_7.rows;
    vec2 _e30 = turned(_e29, p_4);
    vec2 uv_7 = (_e27 + _e30);
    float factor = exp2(((3.0 - float(scale_2)) * 0.5));
    float _e41 = s_7.d.metric.x;
    uint _e44 = s_7.d.wide;
    float _e50 = s_7.d.metric.y;
    uint _e53 = s_7.d.high;
    float pitch = (min((_e41 / float(_e44)), (_e50 / float(_e53))) * factor);
    if (!((!((pitch > 0.0)) || (unsure >= (pitch * 0.125))))) {
        float _e68 = largest(uv_7);
        uint _e73 = s_7.d.wide;
        uint _e76 = s_7.d.high;
        local_20 = (((_e68 * 2.3841858e-7) * float(max(_e73, _e76))) >= 0.125);
    } else {
        local_20 = true;
    }
    bool _e83 = local_20;
    if (_e83) {
        Slot _e84 = s_7;
        return _e84;
    }
    s_7.amplitude = (factor * (1.0 - smoothstep(0.25, 1.0, (max(print_1, unsure) / pitch))));
    float _e97 = s_7.d.bound;
    float _e99 = s_7.amplitude;
    s_7.bound = (_e97 * min(1.0, _e99));
    float _e106 = s_7.slope.x;
    float _e109 = s_7.slope.y;
    float _e112 = s_7.amplitude;
    float _e115 = s_7.bound;
    float _e122 = s_7.frequency;
    s_7.slope_metres = (((((_e106 + _e109) * _e112) + (plain_2 ? 0.0 : (1.5 * _e115))) * _e122) * 1.0001);
    uint _e127 = s_7.flags;
    if (((_e127 & 8u) != 0u)) {
        uint _e133 = s_7.levels;
        uint _e134 = word_buf0_(head_17, _e133);
        uint _e136 = s_7.levels;
        uint _e139 = word_buf0_(head_17, (_e136 + 1u));
        float extent_1 = float(max(_e134, _e139));
        float _e150 = s_7.frequency;
        s_7.blend_slope = ((((2.0 * extent_1) + (plain_2 ? 0.0 : 0.75)) * _e150) * 1.0001);
        float _e156 = s_7.frequency;
        uint _e163 = s_7.level_count;
        s_7.level = clamp(log2(max(1.0, ((print_1 * _e156) * extent_1))), 0.0, float((_e163 - 1u)));
    }
    float _e171 = s_7.bound;
    bool _e172 = real(_e171);
    if (_e172) {
        float _e176 = s_7.slope_metres;
        bool _e177 = real(_e176);
        local_21 = _e177;
    } else {
        local_21 = false;
    }
    bool _e179 = local_21;
    if (_e179) {
        float _e183 = s_7.blend_slope;
        bool _e184 = real(_e183);
        local_22 = _e184;
    } else {
        local_22 = false;
    }
    bool _e186 = local_22;
    if (_e186) {
        float _e190 = s_7.level;
        bool _e191 = real(_e190);
        local_23 = _e191;
    } else {
        local_23 = false;
    }
    bool _e193 = local_23;
    s_7.ok = _e193;
    Slot _e194 = s_7;
    return _e194;
}

)"),
NEMI_COMPUTE_GLSL((R"(float out_of_ground_buf18_(uint head_18, Slot slot_a, Slot slot_b, bool both_1, bool plain_3, uint scale_3, float weight_1, float strength_1, vec2 p_5, vec3 way_6, float rise, float print_2, float unsure_1, vec2 part_1, float spacing_1, float farthest_3) {
    Slot b_3 = Slot(Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), 0u, 0u, 0u, 0u, 0u, vec2(0.0), vec2(0.0), ivec2(0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, vec4(0.0), vec2(0.0), uvec2(0u), false);
    bool local_24 = false;
    bool local_25 = false;
    bool local_26 = false;
    bool local_27 = false;
    float extent = 0.0;
    float steep = 0.0;
    float error = 0.0;
    float tolerance = 0.0;
    bool local_28 = false;
    bool local_29 = false;
    bool local_30 = false;
    bool local_31 = false;
    bool local_32 = false;
    int stage = 0;
    float t = 0.0;
    float first = 0.0;
    float low_2 = 0.0;
    float high_1 = 0.0;
    int turns = 0;
    vec4 now = vec4(0.0);
    vec4 later[24] = vec4[24](vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
    int waiting = 0;
    float above = -1.0;
    int round_ = 0;
    bool halve = false;
    Slot _e16 = prepared_buf17_(head_18, slot_a, scale_3, plain_3, p_5, print_2, unsure_1);
    if (!(_e16.ok)) {
        return 0.0;
    }
    b_3 = _e16;
    if (both_1) {
        Slot _e21 = prepared_buf17_(head_18, slot_b, scale_3, plain_3, p_5, print_2, unsure_1);
        b_3 = _e21;
        bool _e23 = b_3.ok;
        if (!(_e23)) {
            return 0.0;
        }
    }
    if ((strength_1 > 0.0)) {
        uint _e36 = b_3.flags;
        local_24 = (((_e16.flags & 8u) == 0u) || ((_e36 & 8u) == 0u));
    } else {
        local_24 = false;
    }
    bool _e43 = local_24;
    if (_e43) {
        return 0.0;
    }
    float _e47 = b_3.bound;
    float bound_1 = max(_e16.bound, _e47);
    float _e51 = b_3.slope_metres;
    float _e55 = b_3.bound;
    float _e62 = b_3.blend_slope;
    float slope = (max(_e16.slope_metres, _e51) + ((((_e16.bound + _e55) * 0.174) * strength_1) * (_e16.blend_slope + _e62)));
    float rate = length(way_6.xz);
    if (!(!((bound_1 > 0.0)))) {
        bool _e74 = real(slope);
        local_25 = !(_e74);
    } else {
        local_25 = true;
    }
    bool _e77 = local_25;
    if (!(_e77)) {
        bool _e81 = real(rate);
        local_26 = !(_e81);
    } else {
        local_26 = true;
    }
    bool _e84 = local_26;
    if (!(_e84)) {
        bool _e88 = real(rise);
        local_27 = !(_e88);
    } else {
        local_27 = true;
    }
    bool _e91 = local_27;
    if ((_e91 || (rise <= 0.0))) {
        return 0.0;
    }
    bool one_way = (rise > ((1.1 * slope) * rate));
    extent = min(((bound_1 * 1.0001) / rise), (farthest_3 * 0.99999));
    if (!(one_way)) {
        float _e120 = b_3.frequency;
        error = (((bound_1 * 2e-6) + (((4.0 * unsure_1) + (2e-6 / min(_e16.frequency, _e120))) * slope)) + ((4.0 * unsure_1) * rise));
        float _e131 = error;
        extent = (((bound_1 + (4.0 * _e131)) * 1.0001) / rise);
        steep = (((slope * rate) + rise) * 1.0001);
        float _e142 = extent;
        float _e145 = error;
        tolerance = max((_e142 * 0.0001), ((8.0 * _e145) / rise));
        float _e150 = error;
        bool _e152 = real4_(vec4(bound_1, slope, farthest_3, _e150));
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
            local_28 = !(_e193);
        } else {
            local_28 = true;
        }
        bool _e196 = local_28;
        if (_e196) {
            return 0.0;
        }
    }
    float _e198 = extent;
    if (!(!((_e198 > 0.0)))) {
        float _e205 = extent;
        bool _e206 = real(_e205);
        local_29 = !(_e206);
    } else {
        local_29 = true;
    }
    bool _e209 = local_29;
    if (!(_e209)) {
        float _e213 = extent;
        bool _e217 = margin(part_1, (((_e213 * rate) + print_2) + unsure_1), spacing_1);
        local_30 = !(_e217);
    } else {
        local_30 = true;
    }
    bool _e220 = local_30;
    if (!(_e220)) {
        float _e224 = extent;
        bool _e226 = detailed(_e16, p_5, print_2, (_e224 * rate));
        local_31 = !(_e226);
    } else {
        local_31 = true;
    }
    bool _e229 = local_31;
    if (!(_e229)) {
        Slot _e233 = b_3;
        float _e234 = extent;
        bool _e236 = detailed(_e233, p_5, print_2, (_e234 * rate));
        local_32 = !(_e236);
    } else {
        local_32 = true;
    }
    bool _e239 = local_32;
    if (_e239) {
        return 0.0;
    }
    float _e249 = extent;
    high_1 = _e249;
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e538 = round_;
            round_ = (_e538 + 1);
        }
        loop_init_5 = false;
        int _e313 = round_;
        if ((_e313 < 160)) {
        } else {
            break;
        }
        {
            Slot _e315 = b_3;
            float _e317 = t;
            float _e320 = field_buf16_(head_18, _e16, _e315, both_1, plain_3, weight_1, strength_1, (p_5 + (way_6.xz * _e317)), bound_1);
            float _e321 = t;
            float f_4 = (_e320 - (rise * _e321));
            bool _e324 = real(f_4);
            if (!(_e324)) {
                return 0.0;
            }
            int _e327 = stage;
            if ((_e327 == 0)) {
                if ((one_way && (f_4 <= 0.0))) {
                    return 0.0;
                }
                first = f_4;
                float _e334 = extent;
                t = _e334;
                stage = 1;
                continue;
            }
            int _e336 = stage;
            if ((_e336 == 1)) {
                float _e342 = error;
                if (((f_4 > 0.0) || (!(one_way) && (f_4 >= -(_e342))))) {
                    return 0.0;
                }
                float _e348 = extent;
                float _e349 = first;
                now = vec4(0.0, _e348, _e349, f_4);
                stage = (one_way ? 2 : 3);
            } else {
                int _e355 = stage;
                if ((_e355 == 2)) {
                    int _e358 = turns;
                    turns = (_e358 + 1);
                    if ((f_4 > 0.0)) {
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
                    later[_e365] = vec4(_e368, _e369, _e371, f_4);
                    int _e373 = waiting;
                    waiting = (_e373 + 1);
                    float _e376 = t;
                    float _e378 = now.y;
                    float _e380 = now.w;
                    now = vec4(_e376, _e378, f_4, _e380);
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
                            float seen = ((_e506 > _e507) ? _e504 : ((_e498 > _e499) ? _e496 : -1.0));
                            float _e512 = above;
                            float _e515 = above;
                            float _e517 = tolerance;
                            if ((((seen > 0.0) && (_e512 > seen)) && ((_e515 - seen) <= _e517))) {
                                return seen;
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
                        waiting = (_e531 - 1);
)"
R"(                        int _e534 = waiting;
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
NEMI_COMPUTE_GLSL(R"(Slot slot_at_buf19_(uint head_19, Ground g, uint index, uint turn_1, uint scale_4) {
    Slot s_8 = Slot(Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), 0u, 0u, 0u, 0u, 0u, vec2(0.0), vec2(0.0), ivec2(0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, vec4(0.0), vec2(0.0), uvec2(0u), false);
    bool local_33 = false;
    bool local_34 = false;
    bool local_35 = false;
    bool local_36 = false;
    bool local_37 = false;
    bool local_38 = false;
    uint w = 0u;
    uint h_2 = 0u;
    uint i_8 = 0u;
    bool local_39 = false;
    bool local_40 = false;
    bool local_41 = false;
    bool local_42 = false;
    bool local_43 = false;
    bool local_44 = false;
    Heights _e5 = no_heights();
    s_8 = Slot(_e5, 0u, index, 0u, 0u, 0u, vec2(0.0), vec2(0.0), ivec2(0, 0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, vec4(0.0), vec2(0.0), uvec2(0u, 0u), false);
    if ((index >= 32u)) {
        Slot _e35 = s_8;
        return _e35;
    }
    if ((((g.used >> uint(index)) & 1u) == 0u)) {
        Slot _e43 = s_8;
        return _e43;
    }
    uint at_8 = (g.slots + (index * 28u));
    uint words_2 = b_nodes[head_19].info.w;
    uint _e54 = word_buf0_(head_19, at_8);
    s_8.flags = _e54;
    uint _e58 = word_buf0_(head_19, (at_8 + 23u));
    s_8.detail = _e58;
    uint _e60 = s_8.flags;
    bool heights = ((_e60 & 1u) != 0u);
    uint _e66 = s_8.flags;
    bool grained = ((_e66 & 2u) != 0u);
    uint _e72 = s_8.flags;
    uint _e80 = s_8.detail;
    uint _e85 = s_8.detail;
    uint _e90 = s_8.flags;
    uint _e99 = s_8.detail;
    uint _e105 = s_8.flags;
    if ((((((((_e72 > 31u) || (!(heights) && !(grained))) || (_e80 < 2u)) || (_e85 > g.detail)) || (((_e90 & 4u) != 0u) != (heights && grained))) || (grained && (_e99 != 3u))) || (((_e105 & 24u) != 0u) && !(heights)))) {
        Slot _e113 = s_8;
        return _e113;
    }
    s_8.d.encoding = 1u;
    uint _e122 = s_8.flags;
    s_8.d.mode = (((_e122 & 4u) != 0u) ? 1u : 0u);
    uint _e132 = word_buf0_(head_19, (at_8 + 1u));
    s_8.d.wide = _e132;
    uint _e137 = word_buf0_(head_19, (at_8 + 2u));
    s_8.d.high = _e137;
    uint _e142 = word_buf0_(head_19, (at_8 + 3u));
    s_8.d.data = _e142;
    vec2 _e147 = pair_buf6_(head_19, (at_8 + 5u));
    s_8.d.metric = _e147;
    float _e152 = number_buf5_(head_19, (at_8 + 7u));
    s_8.d.bound = _e152;
    vec2 _e156 = pair_buf6_(head_19, (at_8 + 8u));
    s_8.slope = _e156;
    vec2 _e159 = s_8.d.metric;
    bool _e160 = right_metric(_e159);
    if (!(!(_e160))) {
        float _e167 = s_8.d.bound;
        bool _e168 = real(_e167);
        local_33 = !(_e168);
    } else {
        local_33 = true;
    }
    bool _e171 = local_33;
    float _e174 = s_8.d.bound;
    float _e180 = s_8.d.bound;
    float _e186 = s_8.d.bound;
    if ((((_e171 || (_e174 <= 0.0)) || (_e180 > 10.0)) || ((2.0 * _e186) > g.padding))) {
        Slot _e192 = s_8;
        return _e192;
    }
    if (heights) {
        uint _e195 = s_8.d.wide;
        uint _e200 = s_8.d.high;
        uint _e206 = s_8.d.wide;
        uint _e212 = s_8.d.high;
        if (!(((((_e195 < 2u) || (_e200 < 2u)) || (_e206 > 512u)) || (_e212 > 512u)))) {
            vec2 _e220 = s_8.slope;
            bool _e221 = real2_(_e220);
            local_34 = !(_e221);
        } else {
            local_34 = true;
        }
        bool _e224 = local_34;
        float _e227 = s_8.slope.x;
        float _e233 = s_8.slope.y;
        if (((_e224 || (_e227 <= 0.0)) || (_e233 <= 0.0))) {
            Slot _e237 = s_8;
            return _e237;
        }
        uint _e240 = s_8.d.wide;
        uint _e243 = s_8.d.high;
        uint bytes_1 = ((_e240 * _e243) * 2u);
        uint _e249 = word_buf0_(head_19, (at_8 + 4u));
        if (!((_e249 != bytes_1))) {
            uint _e256 = s_8.d.data;
            bool _e261 = inside(_e256, ((bytes_1 + 3u) / 4u), words_2);
            local_35 = !(_e261);
        } else {
            local_35 = true;
        }
        bool _e264 = local_35;
        if (_e264) {
            Slot _e265 = s_8;
            return _e265;
        }
    }
    if (grained) {
        uint _e270 = word_buf0_(head_19, (at_8 + 10u));
        s_8.d.seed = _e270;
        float _e275 = number_buf5_(head_19, (at_8 + 11u));
        s_8.d.cell = _e275;
        float _e280 = number_buf5_(head_19, (at_8 + 12u));
        s_8.d.small = _e280;
        float _e285 = number_buf5_(head_19, (at_8 + 13u));
        s_8.d.large = _e285;
        float _e290 = number_buf5_(head_19, (at_8 + 14u));
        s_8.d.grain = _e290;
        float _e295 = number_buf5_(head_19, (at_8 + 15u));
        s_8.d.aspect = _e295;
        float _e300 = number_buf5_(head_19, (at_8 + 16u));
        s_8.d.density = _e300;
        uint _e304 = word_buf0_(head_19, (at_8 + 17u));
        uint _e308 = word_buf0_(head_19, (at_8 + 18u));
        s_8.grain_key = ivec2(int(_e304), int(_e308));
        vec2 _e314 = pair_buf6_(head_19, (at_8 + 19u));
        s_8.grain_phase = _e314;
        Heights _e316 = s_8.d;
        bool _e317 = right_grains(_e316);
        if (!(!(_e317))) {
            float _e324 = s_8.d.grain;
            float _e327 = s_8.d.bound;
            float _e330 = s_8.d.cell;
            local_36 = (_e324 > min(_e327, (0.5 * _e330)));
        } else {
            local_36 = true;
        }
        bool _e336 = local_36;
        if (!(_e336)) {
            vec2 _e341 = s_8.grain_phase;
            bool _e342 = real2_(_e341);
            local_37 = !(_e342);
        } else {
            local_37 = true;
        }
        bool _e345 = local_37;
        float _e348 = s_8.grain_phase.x;
        float _e354 = s_8.grain_phase.y;
        float _e360 = s_8.grain_phase.x;
        float _e366 = s_8.grain_phase.y;
        if (((((_e345 || (_e348 < 0.0)) || (_e354 < 0.0)) || (_e360 >= 1.0)) || (_e366 >= 1.0))) {
            Slot _e370 = s_8;
            return _e370;
        }
    }
    uint _e374 = word_buf0_(head_19, (at_8 + 21u));
    s_8.levels = _e374;
    uint _e378 = word_buf0_(head_19, (at_8 + 22u));
    s_8.level_count = _e378;
    uint _e380 = s_8.flags;
    if (((_e380 & 8u) != 0u)) {
        uint _e389 = s_8.level_count;
        uint _e394 = s_8.level_count;
        if (!((((g.flags != 1u) || (_e389 == 0u)) || (_e394 > 14u)))) {
            uint _e402 = s_8.levels;
            uint _e404 = s_8.level_count;
            bool _e407 = inside(_e402, (_e404 * 4u), words_2);
            local_38 = !(_e407);
        } else {
            local_38 = true;
        }
        bool _e410 = local_38;
        if (_e410) {
            Slot _e411 = s_8;
            return _e411;
        }
        uint _e413 = s_8.levels;
        uint _e414 = word_buf0_(head_19, _e413);
        w = _e414;
        uint _e417 = s_8.levels;
        uint _e420 = word_buf0_(head_19, (_e417 + 1u));
        h_2 = _e420;
        uint _e422 = w;
        uint _e425 = h_2;
        uint _e429 = w;
        uint _e433 = h_2;
        if (((((_e422 == 0u) || (_e425 == 0u)) || (_e429 > 8192u)) || (_e433 > 8192u))) {
            Slot _e437 = s_8;
            return _e437;
        }
        uint i_end8_ = s_8.level_count;
        bool loop_init_6 = true;
        while(true) {
            if (!loop_init_6) {
                uint _e520 = i_8;
                i_8 = (_e520 + 1u);
            }
            loop_init_6 = false;
            uint _e442 = i_8;
            if ((_e442 < i_end8_)) {
            } else {
                break;
            }
            {
                uint _e445 = s_8.levels;
                uint _e447 = i_8;
                uint row = (_e445 + (4u * _e447));
                uint _e450 = w;
                uint _e451 = h_2;
                uint bytes_2 = (_e450 * _e451);
                uint _e453 = word_buf0_(head_19, row);
                uint _e454 = w;
                if (!((_e453 != _e454))) {
                    uint _e461 = word_buf0_(head_19, (row + 1u));
                    uint _e462 = h_2;
                    local_39 = (_e461 != _e462);
                } else {
                    local_39 = true;
                }
                bool _e465 = local_39;
                if (!(_e465)) {
                    uint _e471 = word_buf0_(head_19, (row + 3u));
                    local_40 = (_e471 != bytes_2);
                } else {
                    local_40 = true;
                }
                bool _e474 = local_40;
                if (!(_e474)) {
                    uint _e480 = word_buf0_(head_19, (row + 2u));
                    bool _e485 = inside(_e480, ((bytes_2 + 3u) / 4u), words_2);
                    local_41 = !(_e485);
                } else {
                    local_41 = true;
                }
                bool _e488 = local_41;
                if (!(_e488)) {
                    uint _e492 = w;
                    uint _e495 = h_2;
                    uint _e499 = i_8;
                    uint _e503 = s_8.level_count;
                    local_42 = (((_e492 == 1u) && (_e495 == 1u)) != ((_e499 + 1u) == _e503));
                } else {
                    local_42 = true;
                }
                bool _e507 = local_42;
                if (_e507) {
                    Slot _e508 = s_8;
                    return _e508;
                }
                uint _e510 = w;
                w = max(1u, (_e510 / 2u));
                uint _e515 = h_2;
                h_2 = max(1u, (_e515 / 2u));
            }
        }
    } else {
        uint _e523 = s_8.level_count;
        if ((_e523 != 0u)) {
            Slot _e526 = s_8;
            return _e526;
        }
    }
    uint phase_1 = (g.phases + ((((index * 128u) + (turn_1 * 8u)) + scale_4) * 8u));
    vec2 _e538 = pair_buf6_(head_19, phase_1);
    vec2 _e541 = pair_buf6_(head_19, (phase_1 + 2u));
    s_8.rows = vec4(_e538, _e541);
    vec2 _e546 = pair_buf6_(head_19, (phase_1 + 4u));
    s_8.phase = _e546;
    uint _e550 = word_buf0_(head_19, (phase_1 + 6u));
    uint _e553 = word_buf0_(head_19, (phase_1 + 7u));
    s_8.patch_ = uvec2(_e550, _e553);
    vec4 _e557 = s_8.rows;
    s_8.frequency = length(_e557.xy);
    vec4 _e562 = s_8.rows;
    bool _e563 = real4_(_e562);
    if (_e563) {
        vec2 _e567 = s_8.phase;
        bool _e568 = real2_(_e567);
        local_43 = _e568;
    } else {
        local_43 = false;
    }
    bool _e570 = local_43;
    float _e573 = s_8.phase.x;
    float _e579 = s_8.phase.y;
    float _e585 = s_8.phase.x;
    float _e591 = s_8.phase.y;
    if (((((_e570 && (_e573 >= 0.0)) && (_e579 >= 0.0)) && (_e585 < 4.0)) && (_e591 < 4.0))) {
        float _e598 = s_8.frequency;
        bool _e599 = real(_e598);
        local_44 = _e599;
    } else {
        local_44 = false;
    }
    bool _e601 = local_44;
    float _e603 = s_8.frequency;
    s_8.ok = (_e601 && (_e603 > 0.0));
    Slot _e607 = s_8;
    return _e607;
}

)"),
NEMI_COMPUTE_GLSL(R"(Ground ground_at_buf20_(uint head_20, uint at_2) {
    Ground g_1 = Ground(0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, ivec2(0, 0), ivec2(0, 0), vec2(0.0), 0.0, 0.0, false);
    bool local_45 = false;
    bool local_46 = false;
    bool local_47 = false;
    bool local_48 = false;
    bool local_49 = false;
    bool local_50 = false;
    bool local_51 = false;
    bool local_52 = false;
    bool local_53 = false;
    bool local_54 = false;
    bool local_55 = false;
    bool local_56 = false;
    uint words_3 = b_nodes[head_20].info.w;
    bool _e29 = inside(at_2, 24u, words_3);
    if (!(!(_e29))) {
        uint _e34 = word_buf0_(head_20, at_2);
        local_45 = (_e34 != 1u);
    } else {
        local_45 = true;
    }
    bool _e38 = local_45;
    if (_e38) {
        Ground _e39 = g_1;
        return _e39;
    }
    uint _e43 = word_buf0_(head_20, (at_2 + 1u));
    g_1.cells = _e43;
    uint _e46 = word_buf0_(head_20, (at_2 + 2u));
    uint _e50 = word_buf0_(head_20, (at_2 + 3u));
    g_1.side = _e50;
    uint _e54 = word_buf0_(head_20, (at_2 + 4u));
    uint _e58 = word_buf0_(head_20, (at_2 + 5u));
    g_1.first = ivec2(int(_e54), int(_e58));
    uint _e64 = word_buf0_(head_20, (at_2 + 6u));
    g_1.spacing = _e64;
    uint _e68 = word_buf0_(head_20, (at_2 + 7u));
    uint _e72 = word_buf0_(head_20, (at_2 + 8u));
    g_1.shown = ivec2(int(_e68), int(_e72));
    uint _e78 = word_buf0_(head_20, (at_2 + 9u));
    uint _e82 = word_buf0_(head_20, (at_2 + 10u));
    g_1.phase = vec2(float(_e78), float(_e82));
    uint _e88 = word_buf0_(head_20, (at_2 + 12u));
    g_1.used = _e88;
    float _e92 = number_buf5_(head_20, (at_2 + 13u));
    g_1.strength = _e92;
    uint _e96 = word_buf0_(head_20, (at_2 + 14u));
    g_1.detail = _e96;
    uint _e100 = word_buf0_(head_20, (at_2 + 15u));
    g_1.slots = _e100;
    uint _e104 = word_buf0_(head_20, (at_2 + 18u));
    g_1.phases = _e104;
    uint _e108 = word_buf0_(head_20, (at_2 + 21u));
    g_1.flags = _e108;
    float _e112 = number_buf5_(head_20, (at_2 + 22u));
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
        local_46 = _e144;
    } else {
        local_46 = true;
    }
    bool _e146 = local_46;
    if (!(_e146)) {
        ivec2 _e151 = g_1.shown;
        bool _e152 = far_cell(_e151);
        local_47 = _e152;
    } else {
        local_47 = true;
    }
    bool _e154 = local_47;
    if (_e154) {
        Ground _e155 = g_1;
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
        local_48 = !(_e181);
    } else {
        local_48 = true;
    }
    bool _e184 = local_48;
    float _e186 = g_1.strength;
    float _e191 = g_1.strength;
    if (((_e184 || (_e186 < 0.0)) || (_e191 > 8.0))) {
        Ground _e195 = g_1;
        return _e195;
    }
    uint _e197 = g_1.detail;
    uint _e201 = g_1.detail;
    uint _e206 = g_1.flags;
    if (!((((_e197 < 2u) || (_e201 > 3u)) || (_e206 > 1u)))) {
        float _e214 = g_1.padding;
        bool _e215 = real(_e214);
        local_49 = !(_e215);
    } else {
        local_49 = true;
    }
    bool _e218 = local_49;
    float _e220 = g_1.padding;
    if (!((_e218 || (_e220 <= 0.0)))) {
        float _e228 = g_1.padding;
        float _e233 = b_nodes[head_20].low.x;
        local_50 = (_e228 > _e233);
    } else {
        local_50 = true;
    }
    bool _e236 = local_50;
    if (!(_e236)) {
        uint _e242 = word_buf0_(head_20, (at_2 + 23u));
        local_51 = (_e242 != 0u);
    } else {
        local_51 = true;
    }
    bool _e246 = local_51;
    if (_e246) {
        Ground _e247 = g_1;
        return _e247;
    }
    uint _e250 = word_buf0_(head_20, (at_2 + 16u));
    if (!((_e250 != 32u))) {
        uint _e258 = word_buf0_(head_20, (at_2 + 17u));
        local_52 = (_e258 != 28u);
    } else {
        local_52 = true;
    }
    bool _e262 = local_52;
    if (!(_e262)) {
        uint _e268 = word_buf0_(head_20, (at_2 + 19u));
        local_53 = (_e268 != 4096u);
    } else {
        local_53 = true;
    }
    bool _e272 = local_53;
    if (!(_e272)) {
        uint _e278 = word_buf0_(head_20, (at_2 + 20u));
        local_54 = (_e278 != 8u);
    } else {
        local_54 = true;
    }
    bool _e282 = local_54;
    if (_e282) {
        Ground _e283 = g_1;
        return _e283;
    }
    uint _e286 = g_1.cells;
    bool _e287 = inside(_e286, _e46, words_3);
    if (_e287) {
        uint _e291 = g_1.slots;
        bool _e293 = inside(_e291, 896u, words_3);
        local_55 = _e293;
    } else {
        local_55 = false;
    }
    bool _e295 = local_55;
    if (_e295) {
        uint _e299 = g_1.phases;
        bool _e301 = inside(_e299, 32768u, words_3);
        local_56 = _e301;
    } else {
        local_56 = false;
    }
    bool _e303 = local_56;
    g_1.ok = _e303;
    Ground _e304 = g_1;
    return _e304;
}

)"),
NEMI_COMPUTE_GLSL(R"(Raised over_ground_buf21_(uint head_21, uint triangle_2, float u_3, float v_7, float base_3, float limit_4, vec2 cone_4, vec3 corner, vec3 e1_5, vec3 e2_5, vec3 way_7) {
    Raised s_9 = Raised(0.0, 0.0, false, false, Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), ivec2(0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    bool local_57 = false;
    bool local_58 = false;
    bool local_59 = false;
    bool local_60 = false;
    Slot other = Slot(Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), 0u, 0u, 0u, 0u, 0u, vec2(0.0), vec2(0.0), ivec2(0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, vec4(0.0), vec2(0.0), uvec2(0u), false);
    bool local_61 = false;
    bool local_62 = false;
    bool local_63 = false;
    bool local_64 = false;
    Raised _e11 = flat_();
    s_9 = _e11;
    uvec4 info_1 = b_nodes[head_21].info;
    uint at_9 = (triangle_2 * 12u);
    if (!((triangle_2 >= info_1.y))) {
        bool _e26 = inside(at_9, 12u, info_1.w);
        local_57 = !(_e26);
    } else {
        local_57 = true;
    }
    bool _e29 = local_57;
    if (!(_e29)) {
        uint _e33 = word_buf0_(head_21, at_9);
        local_58 = (~(_e33) != 3u);
    } else {
        local_58 = true;
    }
    bool _e38 = local_58;
    if (_e38) {
        Raised _e39 = s_9;
        return _e39;
    }
    uint _e42 = word_buf0_(head_21, (at_9 + 7u));
    Ground _e43 = ground_at_buf20_(head_21, _e42);
    if (!(_e43.ok)) {
        Raised _e46 = s_9;
        return _e46;
    }
    vec3 face_1 = cross(e1_5, e2_5);
    float n2_2 = dot(face_1, face_1);
    bool _e49 = real(n2_2);
    if ((!(_e49) || (n2_2 <= 1e-20))) {
        Raised _e54 = s_9;
        return _e54;
    }
    vec3 normal_2 = (face_1 / vec3(sqrt(n2_2)));
    vec3 toward = -(way_7);
    float up = dot(toward, normal_2);
    if (!(((normal_2.y <= 0.99) || (up < 0.6)))) {
        bool _e69 = real3_(toward);
        local_59 = !(_e69);
    } else {
        local_59 = true;
    }
    bool _e72 = local_59;
    if ((_e72 || (abs((dot(toward, toward) - 1.0)) > 0.001))) {
        Raised _e80 = s_9;
        return _e80;
    }
    vec2 p_6 = ((corner + (e1_5 * u_3)) + (e2_5 * v_7)).xz;
    float spacing_2 = (float(_e43.spacing) * 0.01);
    vec2 place_2 = ((p_6 + (_e43.phase * 0.01)) / vec2(spacing_2));
    vec2 cell_1 = floor(place_2);
    vec2 part_4 = (place_2 - cell_1);
    bool _e98 = real2_(place_2);
    if (!(!(_e98))) {
        float _e103 = largest(cell_1);
        local_60 = (_e103 > 200000000.0);
    } else {
        local_60 = true;
    }
    bool _e107 = local_60;
    if (_e107) {
        Raised _e108 = s_9;
        return _e108;
    }
    int x_10 = ((int(cell_1.x) + _e43.shown.x) - _e43.first.x);
    int y_8 = ((int(cell_1.y) + _e43.shown.y) - _e43.first.y);
    if (((((x_10 < 0) || (y_8 < 0)) || (x_10 >= int(_e43.side))) || (y_8 >= int(_e43.side)))) {
        Raised _e138 = s_9;
        return _e138;
    }
    uint _e146 = word_buf0_(head_21, ((_e43.cells + (uint(y_8) * _e43.side)) + uint(x_10)));
    if ((_e146 > 67108863u)) {
        Raised _e149 = s_9;
        return _e149;
    }
    uint under = (_e146 & 31u);
    uint over = ((_e146 >> 5u) & 31u);
    uint weight_3 = ((_e146 >> 10u) & 255u);
    uint turn_2 = ((_e146 >> 18u) & 15u);
    uint scale_6 = ((_e146 >> 22u) & 7u);
    bool plain_4 = ((_e146 & 33554432u) != 0u);
    bool both_2 = (((weight_3 > 0u) && (weight_3 < 255u)) && (under != over));
    if (((((_e43.used >> uint(under)) & 1u) == 0u) || (((_e43.used >> uint(over)) & 1u) == 0u))) {
        Raised _e194 = s_9;
        return _e194;
    }
    Slot _e198 = slot_at_buf19_(head_21, _e43, ((weight_3 == 255u) ? over : under), turn_2, scale_6);
    if (!(_e198.ok)) {
        Raised _e201 = s_9;
        return _e201;
    }
    float _e202 = largest(p_6);
    float unsure_2 = (_e202 * 2.3841858e-7);
    float _e205 = wide_at(cone_4, base_3, limit_4);
    float print_5 = max(((2.0 * _e205) / up), unsure_2);
    s_9.farthest = (base_3 - 0.001);
    bool _e213 = real(print_5);
    float _e219 = s_9.farthest;
    if (((!(_e213) || (print_5 < 0.0)) || (_e219 <= 0.0))) {
        Raised _e223 = s_9;
        return _e223;
    }
    s_9.most = _e43.padding;
    if (((both_2 || !(plain_4)) || (scale_6 != 3u))) {
        other = _e198;
        if (both_2) {
            Slot _e232 = slot_at_buf19_(head_21, _e43, over, turn_2, scale_6);
            other = _e232;
            bool _e234 = other.ok;
            if (!(_e234)) {
                Raised _e236 = s_9;
                return _e236;
            }
        }
        Slot _e238 = other;
        float _e248 = s_9.farthest;
        float _e249 = out_of_ground_buf18_(head_21, _e198, _e238, both_2, plain_4, scale_6, (float(weight_3) / 255.0), (both_2 ? _e43.strength : 0.0), p_6, toward, (up / normal_2.y), print_5, unsure_2, part_4, spacing_2, _e248);
        s_9.raised = _e249;
        Raised _e250 = s_9;
        return _e250;
    }
    Heights d_6 = _e198.d;
    s_9.d = d_6;
    vec2 _e256 = turned(_e198.rows, p_6);
    s_9.uv = (_e198.phase + _e256);
    if (((_e198.flags & 1u) != 0u)) {
        float pitch_1 = min((d_6.metric.x / float(d_6.wide)), (d_6.metric.y / float(d_6.high)));
        if (!((unsure_2 >= (pitch_1 * 0.125)))) {
            bool _e285 = margin(part_4, (((d_6.bound / 0.6) + print_5) + unsure_2), spacing_2);
            local_61 = !(_e285);
        } else {
            local_61 = true;
        }
        bool _e288 = local_61;
        if (!(_e288)) {
            bool _e295 = detailed(_e198, p_6, print_5, (d_6.bound / 0.6));
            local_62 = !(_e295);
        } else {
            local_62 = true;
        }
        bool _e298 = local_62;
        if (_e298) {
            Raised _e299 = s_9;
            return _e299;
        }
        vec2 _e302 = turned(_e198.rows, e1_5.xz);
        vec2 _e307 = turned(_e198.rows, e2_5.xz);
        Axes _e310 = axes(e1_5, e2_5, (_e302 * d_6.metric), (_e307 * d_6.metric), normal_2);
        if (!(_e310.ok)) {
            Raised _e313 = s_9;
            return _e313;
        }
        vec2 _e316 = s_9.uv;
        float _e319 = largest((_e316 * d_6.metric));
        s_9.fade = (1.0 - smoothstep(0.25, 1.0, (max(print_5, (_e319 * 2.3841858e-7)) / pitch_1)));
        vec2 _e331 = s_9.uv;
        float _e338 = s_9.fade;
        float _e340 = s_9.farthest;
        float _e341 = out_of_heights_buf9_(head_21, d_6, _e331, vec3(dot(toward, _e310.u), dot(toward, _e310.v), up), _e338, _e340);
        s_9.raised = _e341;
        float _e343 = s_9.raised;
        if ((_e343 < 0.0)) {
            Raised _e346 = s_9;
            return _e346;
        }
    }
    if (((((_e198.flags & 2u) != 0u) && (turn_2 == 0u)) && (normal_2.y > 0.99999))) {
        float guard = ((2.0 * d_6.cell) + (((_e198.flags & 4u) != 0u) ? (d_6.bound / 0.6) : 0.0));
        if ((unsure_2 < (d_6.cell * 0.125))) {
            bool _e381 = margin(part_4, ((guard + print_5) + unsure_2), spacing_2);
            local_63 = _e381;
        } else {
            local_63 = false;
        }
        bool _e383 = local_63;
        if (_e383) {
            Axes _e386 = axes(e1_5, e2_5, e1_5.xz, e2_5.xz, normal_2);
            s_9.way = vec3(dot(toward, _e386.u), dot(toward, _e386.v), up);
            if (_e386.ok) {
                vec3 _e397 = s_9.way;
                bool _e398 = real3_(_e397);
                local_64 = _e398;
            } else {
                local_64 = false;
            }
            bool _e400 = local_64;
            vec3 _e402 = s_9.way;
            vec3 _e404 = s_9.way;
            if ((_e400 && (abs((dot(_e402, _e404) - 1.0)) <= 0.001))) {
                s_9.grains = true;
                s_9.on_heights = ((_e198.flags & 4u) != 0u);
                s_9.key = _e198.grain_key;
                s_9.lattice = ((p_6 / vec2(d_6.cell)) + _e198.grain_phase);
                vec2 _e432 = turned(_e198.rows, _e386.u.xz);
                s_9.across = _e432;
                vec2 _e437 = turned(_e198.rows, _e386.v.xz);
                s_9.along = _e437;
                s_9.print = print_5;
            }
        }
    }
    Raised _e439 = s_9;
    return _e439;
}

)"),
NEMI_COMPUTE_GLSL(R"(float lifted_buf22_(uint head_22, uint triangle_3, float u_4, float v_8, float base_4, float limit_5, float padding, vec2 cone_5, vec3 corner_1, vec3 e1_6, vec3 e2_6, vec3 way_8) {
    Raised s_10 = Raised(0.0, 0.0, false, false, Heights(0u, 0u, 0u, 0u, 0u, 0u, vec2(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false), ivec2(0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    float raised = 0.0;
    uint _e14 = word_buf0_(head_22, (triangle_3 * 12u));
    uint kind = ~(_e14);
    Raised _e16 = flat_();
    s_10 = _e16;
    {
        if ((kind == 3u)) {
            Raised _e20 = over_ground_buf21_(head_22, triangle_3, u_4, v_8, base_4, limit_5, cone_5, corner_1, e1_6, e2_6, way_8);
            s_10 = _e20;
        }
    }
    {
        if ((kind == 2u)) {
            Raised _e23 = over_heights_buf11_(head_22, triangle_3, u_4, v_8, base_4, limit_5, cone_5, e1_6, e2_6, way_8);
            s_10 = _e23;
        }
    }
    if (((kind == 1u) && (padding > 0.0))) {
        Raised _e29 = over_plane_buf8_(head_22, triangle_3, u_4, v_8, base_4, limit_5, cone_5, e1_6, e2_6, way_8);
        s_10 = _e29;
    }
    float _e31 = s_10.raised;
    raised = _e31;
    bool _e34 = s_10.grains;
    if (_e34) {
        Raised _e35 = s_10;
        float _e36 = with_grains_buf4_(head_22, _e35);
        raised = _e36;
    }
    float _e37 = raised;
    bool _e38 = real(_e37);
    float _e40 = raised;
    float _e44 = raised;
    float _e46 = s_10.most;
    if (((!(_e38) || (_e40 <= 0.0)) || (_e44 > _e46))) {
        return base_4;
    }
    float _e49 = raised;
    float right = (base_4 - _e49);
    return (((right > 0.001) && (right <= base_4)) ? right : base_4);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool there_buf23_(uint head_23, uint triangle_4, float u_5, float v_9, float hit_2, float limit_6, vec2 cone_6, vec3 e1_7, vec3 e2_7, vec3 way_9) {
    float level_2 = 0.0;
    float alpha = 0.0;
    uvec4 info_2 = b_nodes[head_23].info;
    if ((triangle_4 >= info_2.y)) {
        return false;
    }
    uint at_10 = (triangle_4 * 12u);
    uint _e19 = word_buf0_(head_23, at_10);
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
    vec2 _e58 = pair_buf6_(head_23, (at_10 + 1u));
    vec2 _e61 = pair_buf6_(head_23, (at_10 + 3u));
    vec2 _e64 = pair_buf6_(head_23, (at_10 + 5u));
    vec2 uv_8 = (((_e58 * ((1.0 - u_5) - v_9)) + (_e61 * u_5)) + (_e64 * v_9));
    float _e75 = number_buf5_(head_23, (at_10 + 7u));
    float _e82 = number_buf5_(head_23, (at_10 + 8u));
    float _e87 = number_buf5_(head_23, (at_10 + 9u));
    float own = clamp((((_e75 * ((1.0 - u_5) - v_9)) + (_e82 * u_5)) + (_e87 * v_9)), 0.0, 1.0);
    if ((((_e55 & 3u) == 2u) && (_e52 > 1u))) {
        uint _e102 = word_buf0_(head_23, _e49);
        uint _e106 = word_buf0_(head_23, (_e49 + 1u));
        vec2 size_3 = vec2(float(_e102), float(_e106));
        float _e111 = level_of(e1_7, e2_7, way_9, (_e61 - _e58), (_e64 - _e58), size_3, hit_2, limit_6, cone_6);
        level_2 = clamp(_e111, 0.0, float((_e52 - 1u)));
    }
    float _e117 = level_2;
    uint low_7 = uint(floor(_e117));
    uint high_4 = min((low_7 + 1u), (_e52 - 1u));
    float _e128 = picture_buf13_(head_23, (_e49 + (low_7 * 4u)), uv_8, _e55);
    alpha = _e128;
    if ((high_4 != low_7)) {
        float _e131 = alpha;
        float _e135 = picture_buf13_(head_23, (_e49 + (high_4 * 4u)), uv_8, _e55);
        float _e136 = level_2;
        alpha = mix(_e131, _e135, (_e136 - float(low_7)));
    }
    float _e140 = alpha;
    float _e144 = number_buf5_(head_23, (at_10 + 10u));
    float _e148 = number_buf5_(head_23, (at_10 + 11u));
    return (((_e140 * own) * _e144) >= _e148);
}

)"),
NEMI_COMPUTE_GLSL(R"(float trace_buf24_(uint count_2, vec3 from_2, vec3 way_10, float limit_7, vec2 cone_7, bool any_) {
    float best_4 = 0.0;
    float padding_1 = 0.0;
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    int depth = 1;
    uint j = 0u;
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
        int _e86 = depth;
        if ((_e86 > 0)) {
        } else {
            break;
        }
        {
            int _e89 = depth;
            depth = (_e89 - 1);
            int _e92 = depth;
            uint i_10 = stack[_e92];
            if ((i_10 >= count_2)) {
                continue;
            }
            vec4 _e99 = b_nodes[i_10].low;
            vec4 _e104 = b_nodes[i_10].high;
            float _e106 = best_4;
            float _e107 = padding_1;
            bool _e109 = crosses(from_2, way_10, _e99.xyz, _e104.xyz, (_e106 + _e107));
            if (!(_e109)) {
                continue;
            }
            uvec4 info_3 = b_nodes[i_10].info;
            if ((info_3.w == 0u)) {
                bool two_1 = (~(info_3.y) != 0u);
                int _e122 = depth;
                if (((_e122 + (two_1 ? 2 : 1)) <= 64)) {
                    if (two_1) {
                        int _e129 = depth;
                        stack[_e129] = info_3.y;
                        int _e132 = depth;
                        depth = (_e132 + 1);
                    }
                    int _e135 = depth;
                    stack[_e135] = info_3.x;
                    int _e138 = depth;
                    depth = (_e138 + 1);
                }
                continue;
            }
            {
                uint total_1 = b_nodes[_e10].info.y;
                if (((info_3.z > total_1) || (info_3.w > (total_1 - info_3.z)))) {
                    continue;
                }
            }
            uint j_end10_ = (info_3.z + info_3.w);
            j = info_3.z;
            bool loop_init_7 = true;
            while(true) {
                if (!loop_init_7) {
                    uint _e235 = j;
                    j = (_e235 + 1u);
                }
                loop_init_7 = false;
                uint _e158 = j;
                if ((_e158 < j_end10_)) {
                } else {
                    break;
                }
                {
                    uint _e161 = j;
                    vec4 _e164 = b_triangles[_e161].a;
                    vec3 corner_4 = _e164.xyz;
                    uint _e167 = j;
                    vec4 _e170 = b_triangles[_e167].b;
                    vec3 e1_8 = (_e170.xyz - corner_4);
                    uint _e174 = j;
                    vec4 _e177 = b_triangles[_e174].c;
                    vec3 e2_8 = (_e177.xyz - corner_4);
                    vec3 p_7 = cross(way_10, e2_8);
                    float det = dot(e1_8, p_7);
                    if ((abs(det) < 1e-10)) {
                        continue;
                    }
                    float inverse_ = (1.0 / det);
                    vec3 s_12 = (from_2 - corner_4);
                    float u_7 = (dot(s_12, p_7) * inverse_);
                    if (((u_7 < -5e-7) || (u_7 > 1.0000005))) {
                        continue;
                    }
                    vec3 q_3 = cross(s_12, e1_8);
                    float v_12 = (dot(way_10, q_3) * inverse_);
                    if (((v_12 < -5e-7) || ((u_7 + v_12) > 1.0000005))) {
                        continue;
                    }
                    hit_3 = (dot(e2_8, q_3) * inverse_);
                    float _e207 = hit_3;
                    float _e210 = hit_3;
                    float _e211 = best_4;
                    float _e212 = padding_1;
                    if (!(((_e207 > 0.001) && (_e210 < (_e211 + _e212))))) {
                        continue;
                    }
                    {
                        uint _e217 = j;
                        float _e218 = hit_3;
                        bool _e219 = there_buf23_(_e10, _e217, u_7, v_12, _e218, limit_7, cone_7, e1_8, e2_8, way_10);
                        if (!(_e219)) {
                            continue;
                        }
                        uint _e221 = j;
                        float _e222 = hit_3;
                        float _e223 = padding_1;
                        float _e224 = lifted_buf22_(_e10, _e221, u_7, v_12, _e222, limit_7, _e223, cone_7, corner_4, e1_8, e2_8, way_10);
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
NEMI_COMPUTE_GLSL(R"(bool usable_buf25_(uint count_3, uvec2 sizes) {
    bool local_65 = false;
    bool local_66 = false;
    {
        uint _e3 = head_of(count_3);
        if (((count_3 == 0u) || (_e3 >= sizes.x))) {
            return false;
        }
        uvec4 info_4 = b_nodes[_e3].info;
        {
            if (true) {
                local_65 = (((((info_4.x != 1095520819u) || (count_3 > 135168u)) || (info_4.y > 65536u)) || (info_4.z > 256u)) || (info_4.w > 6000000u));
            } else {
                local_65 = false;
            }
            bool _e36 = local_65;
            if (_e36) {
                return false;
            }
            if (((((false && (info_4.x != 1095520818u)) || (info_4.y == 0u)) || (info_4.y > sizes.y)) || (info_4.y > (info_4.w / 12u)))) {
                return false;
            }
            if ((info_4.z > ((info_4.w - (info_4.y * 12u)) / 4u))) {
                return false;
            }
            float low_8 = b_nodes[_e3].low.x;
            uint _e78 = info_4.w;
            if ((((info_4.w / 4u) + (((_e78 - 4u * (_e78 / 4u)) != 0u) ? 1u : 0u)) <= ((sizes.x - _e3) - 1u))) {
                bool _e92 = real(low_8);
                local_66 = _e92;
            } else {
                local_66 = false;
            }
            bool _e94 = local_66;
            return ((_e94 && (low_8 >= 0.0)) && (low_8 <= 20.0));
        }
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    float best = 0.0;
    Rays params = b_params;
    if ((id.x >= params.count.y)) {
        return;
    }
    vec4 from_4 = b_rays[(id.x * 2u)];
    vec4 way_11 = b_rays[((id.x * 2u) + 1u)];
    best = from_4.w;
    bool _e27 = usable_buf25_(params.count.x, params.count.zw);
    if (_e27) {
        float _e36 = trace_buf24_(params.count.x, from_4.xyz, way_11.xyz, from_4.w, vec2(way_11.w), false);
        best = _e36;
    }
    float _e40 = best;
    b_distance_[id.x] = _e40;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool usable_buf25_(uint count_3, uvec2 sizes) {
    bool local_65 = false;
    bool local_66 = false;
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
                local_65 = (((((info_4.x != 1095520819u) || (count_3 > 135168u)) || (info_4.y > 65536u)) || (info_4.z > 256u)) || (info_4.w > 6000000u));
            } else {
                local_65 = false;
            }
            bool _e49 = local_65;
            if (_e49) {
                return false;
            }
            if (((((false && (info_4.x != 1095520818u)) || (info_4.y == 0u)) || (info_4.y > sizes.y)) || (info_4.y > (info_4.w / 12u)))) {
                return false;
            }
            if ((info_4.z > ((info_4.w - (info_4.y * 12u)) / 4u))) {
                return false;
            }
            float low_8 = b_nodes[_e16].low.x;
            uint _e91 = info_4.w;
            if ((((info_4.w / 4u) + (((_e91 - 4u * (_e91 / 4u)) != 0u) ? 1u : 0u)) <= ((sizes.x - _e16) - 1u))) {
                bool _e105 = real(low_8);
                local_66 = _e105;
            } else {
                local_66 = false;
            }
            bool _e107 = local_66;
            return ((_e107 && (low_8 >= 0.0)) && (low_8 <= 20.0));
        }
    }
}

)")};

inline Kernel distances() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}), 4};
}

inline Kernel distancesAlpha() {
    return {joined(kMetal, {0, 1, 9, 10, 11, 12, 2, 3, 4, 5, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40}),
            joined(kGlsl, {0, 11, 2, 3, 4, 5, 6, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39}), 4};
}

inline Kernel distancesRelief() {
    return {joined(kMetal, {0, 1, 9, 10, 11, 12, 2, 3, 4, 14, 5, 13, 15, 16, 17, 18, 41, 21, 42, 43, 44, 19, 20, 22, 45, 46, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56}),
            joined(kGlsl, {0, 11, 2, 3, 4, 5, 6, 14, 40, 13, 15, 16, 41, 42, 43, 44, 45, 46, 21, 47, 48, 49, 23, 24, 25, 50, 51, 52, 29, 30, 31, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63}), 4};
}

inline Kernel distancesReliefStatus() {
    return {joined(kMetal, {0, 1, 9, 10, 11, 12, 2, 3, 57, 14, 5, 13, 15, 16, 17, 18, 41, 21, 42, 43, 44, 19, 20, 22, 45, 46, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 47, 48, 49, 50, 51, 52, 53, 54, 58, 56}),
            joined(kGlsl, {0, 11, 2, 3, 4, 5, 64, 14, 40, 13, 15, 16, 41, 42, 43, 44, 45, 46, 21, 47, 48, 49, 23, 24, 25, 50, 51, 52, 29, 30, 31, 53, 54, 55, 56, 57, 58, 59, 60, 61, 65, 63}), 4};
}

inline Kernel distancesTerrain() {
    return {joined(kMetal, {0, 1, 9, 10, 59, 60, 11, 12, 2, 3, 4, 14, 5, 13, 15, 16, 17, 18, 41, 61, 19, 21, 22, 42, 43, 44, 62, 63, 64, 23, 65, 20, 45, 46, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 47, 48, 49, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80}),
            joined(kGlsl, {0, 66, 2, 3, 4, 5, 6, 14, 67, 13, 15, 68, 41, 42, 43, 69, 18, 70, 21, 71, 72, 73, 74, 75, 76, 22, 77, 78, 79, 80, 23, 24, 25, 81, 82, 83, 29, 30, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103}), 4};
}

inline Kernel distancesTerrainStatus() {
    return {joined(kMetal, {0, 1, 9, 10, 59, 60, 11, 12, 2, 3, 57, 14, 5, 13, 15, 16, 17, 18, 41, 61, 19, 21, 22, 42, 43, 44, 62, 63, 64, 23, 65, 20, 45, 46, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 47, 48, 49, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 81, 80}),
            joined(kGlsl, {0, 66, 2, 3, 4, 5, 64, 14, 67, 13, 15, 68, 41, 42, 43, 69, 18, 70, 21, 71, 72, 73, 74, 75, 76, 22, 77, 78, 79, 80, 23, 24, 25, 81, 82, 83, 29, 30, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 104, 103}), 4};
}

} // namespace nemi::compute::luma_rays
