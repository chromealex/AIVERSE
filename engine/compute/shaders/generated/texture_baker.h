// Made by tools/fledge/shaders.py from texture_baker.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::texture_baker {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S4_Meet {
    float t;
    float u;
    float v;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Node {
    float4 low;
    float4 high;
    uint4 info;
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
    float4 bend;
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
NEMI_MSL_SOURCE(R"(struct Texel {
    float4 place;
    float4 normal;
    float4 along;
    uint4 key;
};

)"),
NEMI_MSL_SOURCE(R"(struct Sample {
    float4 normal;
    float4 surface;
    float4 place;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    float4 values;
};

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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S4_Meet triangle_none() {
    return S4_Meet{-1.0f, 0.0f, 0.0f};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S4_Meet meet(float3 from, float3 way, float3 corner, float3 edge1, float3 edge2) {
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
    return S4_Meet{dot(edge2, q) * scale, u, v};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 unit(float3 a) {
    float l = length(a);
    if (l > 1e-8f) {
        return a * (1.0f / l);
    }
    return float3(0.0f, 0.0f, 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint mixed(uint a) {
    uint x = a;
    x = (x ^ (x >> 16)) * 2146121005u;
    x = (x ^ (x >> 15)) * 2221713035u;
    return x ^ (x >> 16);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Hit trace_buf0(const device S1_Node* nodes, const device Triangle* triangles, uint count, float3 from, float3 way, float far, bool any_) {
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
            if (!any_) {
                if (dot(triangles[i].normal0.xyz + triangles[i].normal1.xyz + triangles[i].normal2.xyz, way) >= 0.0f) {
                    continue;
                }
            }
            S4_Meet m = meet(from, way, triangles[i].corner.xyz, triangles[i].edge1.xyz, triangles[i].edge2.xyz);
            if ((m.t <= 0.0f) || (m.t >= hit.t)) {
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
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Node* nodes [[buffer(0)]], const device Triangle* triangles [[buffer(1)]], const device float4* ways [[buffer(2)]], const device float4* turns [[buffer(3)]], const device Texel* texels [[buffer(4)]], device Sample* out [[buffer(5)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.x) {
        return;
    }
    uint i = params.info.y + id.x;
    float3 n = texels[i].normal.xyz;
    float3 from = texels[i].place.xyz + n * params.values.x;
    Hit hit = trace_buf0(nodes, triangles, params.info.w, from, -n, params.values.x * 2.0f, false);
    float3 place = texels[i].place.xyz;
    float3 normal = n;
    float bend = 0.0f;
    float height = 0.0f;
    float open = 1.0f;
    if (hit.ok) {
        uint t = hit.item;
        float w = 1.0f - hit.u - hit.v;
        place = from - n * hit.t;
        normal = unit(triangles[t].normal0.xyz * w + triangles[t].normal1.xyz * hit.u + triangles[t].normal2.xyz * hit.v);
        bend = triangles[t].bend.x * w + triangles[t].bend.y * hit.u + triangles[t].bend.z * hit.v;
        height = params.values.x - hit.t;
        float3 face = triangles[t].face.xyz;
        if (dot(face, normal) < 0.0f) {
            face = -face;
        }
        float s = select(-1.0f, 1.0f, normal.z >= 0.0f);
        float a = (-1.0f) / (s + normal.z);
        float b = normal.x * normal.y * a;
        float3 side = float3(1.0f + s * normal.x * normal.x * a, s * b, (-s) * normal.x);
        float3 up = float3(b, s + normal.y * normal.y * a, -normal.y);
        float4 turn = turns[mixed(texels[i].key.x) % 64u];
        int used = 0;
        int hidden = 0;
        for (int k = 0, k_end3 = int(params.info.z); k < k_end3; k++) {
            float4 way = ways[k];
            float3 d = side * (way.x * turn.x - way.y * turn.y) + up * (way.x * turn.y + way.y * turn.x) + normal * way.z;
            if (dot(d, face) <= 0.0f) {
                continue;
            }
            used += 1;
            if (trace_buf0(nodes, triangles, params.info.w, place + face * params.values.z, d, params.values.y, true).ok) {
                hidden += 1;
            }
        }
        if (used > 0) {
            open = 1.0f - float(hidden) / float(used);
        }
    }
    float3 along = unit(texels[i].along.xyz - n * dot(n, texels[i].along.xyz));
    float3 across = cross(n, along);
    if (texels[i].along.w < 0.0f) {
        across = -across;
    }
    out[i].normal = float4(unit(float3(dot(normal, along), dot(normal, across), dot(normal, n))), select(0.0f, 1.0f, hit.ok));
    out[i].surface = float4(open, bend, height, 0.0f);
    out[i].place = float4(place, 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(struct S5_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct S2_Vec {
    S5_Wide x;
    S5_Wide y;
    S5_Wide z;
};

)"),
NEMI_MSL_SOURCE(R"(struct S2_Sample {
    S5_Wide value;
    S2_Vec slope;
    bool ok;
};

)"),
NEMI_MSL_SOURCE(R"(struct S2_Lattice {
    S2_Vec cell;
    S2_Vec fraction;
    S2_Vec fade;
    S2_Vec slope;
    S5_Wide seed;
    bool gradients;
    int dims;
};

)"),
NEMI_MSL_SOURCE(R"(struct S2_Rough {
    float value;
    bool ok;
};

)"),
NEMI_MSL_SOURCE(R"(struct Worn {
    float4 color;
    float4 extra;
};

)"),
NEMI_MSL_SOURCE(R"(struct Wear {
    uint4 info;
    float4 base;
    float4 base_more;
    float4 edge;
    float4 edge_more;
    float4 dirt;
    float4 dirt_more;
    float4 chip;
    float4 chip_more;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool op_less(S5_Wide a, S5_Wide b) {
    if (a.high != b.high) {
        return int(a.high) < int(b.high);
    }
    return a.low < b.low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide bits(uint high, uint low) {
    return S5_Wide{low, high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool fits(S5_Wide a, int period) {
    if (op_less(a, bits(uint(4294950912u), uint(0))) || op_less(bits(uint(16384), uint(0)), a)) {
        return false;
    }
    return (period >= 0) && (period <= 100000000);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool valid(S2_Vec p, int3 period) {
    return (fits(p.x, period.x) && fits(p.y, period.y)) && fits(p.z, period.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide whole(uint low) {
    return S5_Wide{low, uint(0)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Vec vec_(S5_Wide x, S5_Wide y, S5_Wide z) {
    return S2_Vec{x, y, z};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Sample nothing() {
    S5_Wide zero = whole(uint(0));
    return S2_Sample{zero, vec_(zero, zero, zero), false};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide down(S5_Wide a, uint k) {
    uint sign_ = uint(int(a.high) >> 31);
    if (k == 32u) {
        return S5_Wide{a.high, sign_};
    }
    return S5_Wide{(a.low >> k) | (a.high << (32u - k)), (a.high >> k) | (sign_ << (32u - k))};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide op_sub(S5_Wide a, S5_Wide b) {
    return S5_Wide{a.low - b.low, (a.high - b.high) - select(uint(0), uint(1), a.low < b.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Vec noise_op_sub(S2_Vec a, S2_Vec b) {
    return vec_(op_sub(a.x, b.x), op_sub(a.y, b.y), op_sub(a.z, b.z));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Vec noise_op_mul(S2_Vec a, S5_Wide n) {
    return vec_(op_mul(a.x, n), op_mul(a.y, n), op_mul(a.z, n));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide one() {
    return whole(uint(65536));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_negative(S5_Wide a) {
    return int(a.high) < 0;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide op_add(S5_Wide a, S5_Wide b) {
    uint low = a.low + b.low;
    return S5_Wide{low, (a.high + b.high) + select(uint(0), uint(1), low < a.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide over(S5_Wide a, uint k) {
    if (!is_negative(a)) {
        return down(a, k);
    }
    return down(op_add(a, whole(uint(4294967295u) >> (32u - k))), k);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide fade_of(S5_Wide t) {
    S5_Wide t2 = over(op_mul(t, t), uint(16));
    return over(op_mul(t2, op_sub(whole(uint(196608)), op_add(t, t))), uint(16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide slope_of(S5_Wide t) {
    return over(op_mul(op_mul(whole(uint(6)), t), op_sub(one(), t)), uint(16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide between(S5_Wide a, S5_Wide b, S5_Wide t) {
    return op_add(a, over(op_mul(op_sub(b, a), t), uint(16)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Vec noise_op_add(S2_Vec a, S2_Vec b) {
    return vec_(op_add(a.x, b.x), op_add(a.y, b.y), op_add(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Sample blend(S2_Sample a, S2_Sample b, S5_Wide fade, S5_Wide slope, int axis) {
    S2_Vec s = vec_(between(a.slope.x, b.slope.x, fade), between(a.slope.y, b.slope.y, fade), between(a.slope.z, b.slope.z, fade));
    S5_Wide more = over(op_mul(op_sub(b.value, a.value), slope), uint(16));
    S5_Wide zero = whole(uint(0));
    if (axis == 0) {
        s = noise_op_add(s, vec_(more, zero, zero));
    }
    if (axis == 1) {
        s = noise_op_add(s, vec_(zero, more, zero));
    }
    if (axis == 2) {
        s = noise_op_add(s, vec_(zero, zero, more));
    }
    return S2_Sample{between(a.value, b.value, fade), s, true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide wide(int a) {
    return S5_Wide{uint(a), uint(a >> 31)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Vec vec_of(int3 a) {
    return vec_(wide(a.x), wide(a.y), wide(a.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide differing(S5_Wide a, S5_Wide b) {
    return S5_Wide{a.low ^ b.low, a.high ^ b.high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide bits_down(S5_Wide a, uint k) {
    if (k >= 32u) {
        return whole(a.high >> (k - 32u));
    }
    return S5_Wide{(a.low >> k) | (a.high << (32u - k)), a.high >> k};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide mixed(S5_Wide a) {
    S5_Wide x = op_mul(differing(a, bits_down(a, uint(30))), S5_Wide{uint(484763065), uint(3210233709u)});
    x = op_mul(differing(x, bits_down(x, uint(27))), S5_Wide{uint(321982955), uint(2496678331u)});
    return differing(x, bits_down(x, uint(31)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide golden() {
    return bits(uint(2654435769u), uint(2135587861));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide hash(S2_Vec cell, S5_Wide seed) {
    S5_Wide a = differing(mixed(seed), mixed(op_add(cell.x, golden())));
    S5_Wide b = differing(a, mixed(op_add(cell.y, bits(uint(3518319154u), uint(3516067075u)))));
    return mixed(differing(b, mixed(op_add(cell.z, bits(uint(2496678331u), uint(321982955))))));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide ratio(S5_Wide a, uint b) {
    if (a.high == 0u) {
        return S5_Wide{a.low / b, uint(0)};
    }
    uint high = a.high / b;
    uint r = a.high % b;
    uint low = uint(0);
    for (int i = 0, i_end1 = 32; i < i_end1; i++) {
        uint k = uint(31 - i);
        uint carry = r >> 31;
        r = (r << 1) | ((a.low >> k) & 1u);
        if ((carry != 0u) || (r >= b)) {
            r = r - b;
            low = low | (uint(1) << k);
        }
    }
    return S5_Wide{low, high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide op_neg(S5_Wide a) {
    return op_sub(whole(uint(0)), a);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide size(S5_Wide a) {
    if (is_negative(a)) {
        return op_neg(a);
    }
    return a;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide quotient(S5_Wide a, uint b) {
    S5_Wide q = ratio(size(a), b);
    if (is_negative(a)) {
        return op_neg(q);
    }
    return q;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide wrap_axis(S5_Wide a, int period) {
    if (period == 0) {
        return a;
    }
    S5_Wide rest = op_sub(a, op_mul(quotient(a, uint(period)), wide(period)));
    if (is_negative(rest)) {
        return op_add(rest, wide(period));
    }
    return rest;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Vec wrap(S2_Vec a, int3 period) {
    return vec_(wrap_axis(a.x, period.x), wrap_axis(a.y, period.y), wrap_axis(a.z, period.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 gradient(S5_Wide h, int dims) {
    if (dims == 2) {
        uint k = h.low & 7u;
        if (k < 4u) {
            int s = select(65536, -65536, (k & 1u) != 0u);
            return int3(select(0, s, k < 2u), select(s, 0, k < 2u), 0);
        }
        return int3(select(46341, -46341, (k & 1u) != 0u), select(46341, -46341, (k & 2u) != 0u), 0);
    }
    uint k = (((h.high % 12u) * 4u) + (h.low % 12u)) % 12u;
    int a = select(46341, -46341, (k & 1u) != 0u);
    int b = select(46341, -46341, (k & 2u) != 0u);
    if (k < 4u) {
        return int3(a, b, 0);
    }
    if (k < 8u) {
        return int3(0, a, b);
    }
    return int3(b, 0, a);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide dot_(S2_Vec a, S2_Vec b) {
    return op_add(op_add(op_mul(a.x, b.x), op_mul(a.y, b.y)), op_mul(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Sample corner(S2_Lattice l, int3 period, int3 at) {
    S2_Vec step_ = vec_of(at);
    S5_Wide key = hash(wrap(noise_op_add(l.cell, step_), period), l.seed);
    if (!l.gradients) {
        return S2_Sample{op_sub(bits_down(key, uint(47)), one()), nothing().slope, true};
    }
    S2_Vec g = vec_of(gradient(key, l.dims));
    return S2_Sample{over(dot_(g, noise_op_sub(l.fraction, noise_op_mul(step_, one()))), uint(16)), g, true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Sample edge(S2_Lattice l, int3 period, int y, int z) {
    return blend(corner(l, period, int3(0, y, z)), corner(l, period, int3(1, y, z)), l.fade.x, l.slope.x, 0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Sample lattice(S2_Vec p, S5_Wide seed, int3 period, bool gradients, int dims) {
    if (!valid(p, period)) {
        return nothing();
    }
    S2_Vec cell = vec_(down(p.x, uint(16)), down(p.y, uint(16)), down(p.z, uint(16)));
    S2_Vec f = noise_op_sub(p, noise_op_mul(cell, one()));
    S2_Lattice l = S2_Lattice{cell, f, vec_(fade_of(f.x), fade_of(f.y), fade_of(f.z)), vec_(slope_of(f.x), slope_of(f.y), slope_of(f.z)), seed, gradients, dims};
    S2_Sample first = nothing();
    S2_Sample plane = nothing();
    for (int k = 0, k_end2 = select(4, 2, dims == 2); k < k_end2; k++) {
        S2_Sample e = edge(l, period, k & 1, k >> 1);
        if ((k & 1) == 0) {
            first = e;
            continue;
        }
        S2_Sample face = blend(first, e, l.fade.y, l.slope.y, 1);
        if (k == 1) {
            plane = face;
        } else {
            plane = blend(plane, face, l.fade.z, l.slope.z, 2);
        }
    }
    return plane;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide _units(float a) {
    int size_ = int(floor(abs(a) * 65536.0f + 0.5f));
    return wide(select(size_, -size_, a < 0.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Rough rough(float3 at, S5_Wide seed, int octaves) {
    float sum = float(0.0f);
    float weight = float(1.0f);
    float3 p = at;
    for (int k = 0, k_end3 = octaves; k < k_end3; k++) {
        if (!(((abs(p.x) < 32768.0f) && (abs(p.y) < 32768.0f)) && (abs(p.z) < 32768.0f))) {
            return S2_Rough{sum, false};
        }
        S2_Sample s = lattice(vec_(_units(p.x), _units(p.y), _units(p.z)), op_add(seed, whole(uint(k))), int3(0, 0, 0), false, 3);
        sum += weight * (float(int(s.value.low)) / 65536.0f);
        weight = weight * 0.5f;
        p = p * 2.0f;
    }
    return S2_Rough{sum, true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float noise_at(float3 place, float frequency, int seed) {
    S2_Rough r = rough(place * frequency, wide(seed), 2);
    if (!r.ok) {
        return 0.5f;
    }
    return 0.5f + 0.5f * clamp(r.value, -1.0f, 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float rising(float from, float to, float x) {
    float t = clamp((x - from) / (to - from), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Sample* samples [[buffer(0)]], device Worn* out [[buffer(1)]], constant Wear& params [[buffer(8)]]) {
    if (id.x >= params.info.x) {
        return;
    }
    uint i = params.info.y + id.x;
    float3 place = samples[i].place.xyz;
    float bend = clamp(samples[i].surface.y * params.base_more.y, -1.0f, 1.0f);
    int seed = int(params.info.z);
    float3 found = float3(0.0f);
    for (int k = 0, k_end4 = 3; k < k_end4; k++) {
        float frequency = params.base_more.z;
        int own = seed;
        if (k == 1) {
            frequency = frequency * 1.7f;
            own += 11;
        }
        if (k == 2) {
            frequency = params.base_more.w;
            own += 23;
        }
        float r = noise_at(place, frequency, own);
        if (k == 0) {
            found.x = r;
        } else if (k == 1) {
            found.y = r;
        } else {
            found.z = r;
        }
    }
    float edge_var = clamp(params.edge.w * rising(1.0f - params.edge_more.z, 1.0f, bend) * (0.5f + 0.5f * found.x), 0.0f, 1.0f);
    float dirt = clamp(params.dirt.w * (1.0f - samples[i].surface.x + max(-bend, 0.0f)) * (0.6f + 0.4f * found.y), 0.0f, 1.0f);
    bool has_chip = ((params.chip.w > 0.0f) && (bend > 0.1f)) && (found.z > 1.0f - params.chip.w * rising(0.1f, 1.0f, bend));
    float chip = select(0.0f, 1.0f, has_chip);
    float4 color = params.base;
    float metal_ = params.base_more.x;
    color = color + (float4(params.edge.xyz, params.edge_more.x) - color) * edge_var;
    metal_ = metal_ + (params.edge_more.y - metal_) * edge_var;
    color = color + (float4(params.chip.xyz, params.chip_more.x) - color) * chip;
    metal_ = metal_ + (params.chip_more.y - metal_) * chip;
    color = color + (float4(params.dirt.xyz, params.dirt_more.x) - color) * dirt;
    out[i].color = color;
    out[i].extra = float4(metal_ * (1.0f - dirt), edge_var, dirt, chip);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S4_Meet {
    float t;
    float u;
    float v;
};
struct S1_Node {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct Triangle {
    vec4 corner;
    vec4 edge1_;
    vec4 edge2_;
    vec4 normal0_;
    vec4 normal1_;
    vec4 normal2_;
    vec4 face;
    vec4 bend;
};
struct Hit {
    float t;
    float u;
    float v;
    uint item;
    bool ok;
};
struct Texel {
    vec4 place;
    vec4 normal;
    vec4 along;
    uvec4 key;
};
struct Sample {
    vec4 normal;
    vec4 surface;
    vec4 place;
};
struct Params {
    uvec4 info;
    vec4 values;
};
struct S5_Wide {
    uint low;
    uint high;
};
struct S2_Vec {
    S5_Wide x;
    S5_Wide y;
    S5_Wide z;
};
struct S2_Sample {
    S5_Wide value;
    S2_Vec slope;
    bool ok;
};
struct S2_Lattice {
    S2_Vec cell;
    S2_Vec fraction;
    S2_Vec fade;
    S2_Vec slope;
    S5_Wide seed;
    bool gradients;
    int dims;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Triangle b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { vec4 b_ways[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { vec4 b_turns[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) readonly buffer Block4 { Texel b_texels[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) buffer Block5 { Sample b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(float _not_zero(float a) {
    return ((abs(a) > 1e-12) ? a : 1e-12);
}

)"),
NEMI_COMPUTE_GLSL(R"(S4_Meet triangle_none() {
    return S4_Meet(-1.0, 0.0, 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S4_Meet meet(vec3 from, vec3 way, vec3 corner_var, vec3 edge1_, vec3 edge2_) {
    vec3 p_8 = cross(way, edge2_);
    float det = dot(edge1_, p_8);
    if ((abs(det) < 1e-12)) {
        S4_Meet _e10 = triangle_none();
        return _e10;
    }
    float scale = (1.0 / det);
    vec3 s_5 = (from - corner_var);
    float u = (dot(s_5, p_8) * scale);
    if (((u < 0.0) || (u > 1.0))) {
        S4_Meet _e21 = triangle_none();
        return _e21;
    }
    vec3 q = cross(s_5, edge1_);
    float v = (dot(way, q) * scale);
    if (((v < 0.0) || ((u + v) > 1.0))) {
        S4_Meet _e31 = triangle_none();
        return _e31;
    }
    return S4_Meet((dot(edge2_, q) * scale), u, v);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 unit(vec3 a_1) {
    float l_1 = length(a_1);
    if ((l_1 > 1e-8)) {
        return (a_1 * (1.0 / l_1));
    }
    return vec3(0.0, 0.0, 1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint mixed(uint a_2) {
    uint x = 0u;
    x = a_2;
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
NEMI_COMPUTE_GLSL(R"(Hit trace_buf0_(uint count, vec3 from_1, vec3 way_1, float far_var, bool any_) {
    Hit hit = Hit(0.0, 0.0, 0.0, 0u, false);
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    int depth = 1;
    int k_2 = 0;
    hit = Hit(far_var, 0.0, 0.0, 0u, false);
    if ((count == 0u)) {
        Hit _e13 = hit;
        return _e13;
    }
    float _e15 = _not_zero(way_1.x);
    float _e19 = _not_zero(way_1.y);
    float _e23 = _not_zero(way_1.z);
    vec3 inverse_way_6_ = vec3((1.0 / _e15), (1.0 / _e19), (1.0 / _e23));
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
            vec3 low_3_ = _e107.xyz;
            vec4 _e112 = b_nodes[node].high;
            vec3 high_4_ = _e112.xyz;
            float far_7_ = hit.t;
            vec3 a_8_ = ((low_3_ - from_1) * inverse_way_6_);
            vec3 b_9_ = ((high_4_ - from_1) * inverse_way_6_);
            vec3 near_10_ = min(a_8_, b_9_);
            vec3 end_11_ = (max(a_8_, b_9_) * 1.0000004);
            if (!((max(max(max(0.0, near_10_.x), near_10_.y), near_10_.z) <= min(min(min(far_7_, end_11_.x), end_11_.y), end_11_.z)))) {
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
            int k_end12_ = int(info.y);
            k_2 = 0;
            bool loop_init = true;
            while(true) {
                if (!loop_init) {
                    int _e222 = k_2;
                    k_2 = (_e222 + 1);
                }
                loop_init = false;
                int _e164 = k_2;
                if ((_e164 < k_end12_)) {
                } else {
                    break;
                }
                {
                    int _e167 = k_2;
                    uint i_5 = (info.x + uint(_e167));
                    if (!(any_)) {
                        vec4 _e174 = b_triangles[i_5].normal0_;
                        vec4 _e179 = b_triangles[i_5].normal1_;
                        vec4 _e185 = b_triangles[i_5].normal2_;
                        if ((dot(((_e174.xyz + _e179.xyz) + _e185.xyz), way_1) >= 0.0)) {
                            continue;
                        }
                    }
                    vec4 _e194 = b_triangles[i_5].corner;
                    vec4 _e199 = b_triangles[i_5].edge1_;
                    vec4 _e204 = b_triangles[i_5].edge2_;
                    S4_Meet _e206 = meet(from_1, way_1, _e194.xyz, _e199.xyz, _e204.xyz);
                    float _e212 = hit.t;
                    if (((_e206.t <= 0.0) || (_e206.t >= _e212))) {
                        continue;
                    }
                    hit = Hit(_e206.t, _e206.u, _e206.v, i_5, true);
                    if (any_) {
                        Hit _e220 = hit;
                        return _e220;
                    }
                }
            }
        }
    }
    Hit _e224 = hit;
    return _e224;
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide bits(uint high, uint low) {
    return S5_Wide(low, high);
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide whole(uint low_1) {
    return S5_Wide(low_1, 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Vec vec(S5_Wide x_1, S5_Wide y, S5_Wide z) {
    return S2_Vec(x_1, y, z);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Sample nothing() {
    S5_Wide _e1 = whole(0u);
    S2_Vec _e2 = vec(_e1, _e1, _e1);
    return S2_Sample(_e1, _e2, false);
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide down(S5_Wide a_5, uint k_3) {
    uint sign_ = uint((int(a_5.high) >> 31u));
    if ((k_3 == 32u)) {
        return S5_Wide(a_5.high, sign_);
    }
    return S5_Wide(((a_5.low >> uint(k_3)) | (a_5.high << uint((32u - k_3)))), ((a_5.high >> uint(k_3)) | (sign_ << uint((32u - k_3)))));
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide op_sub(S5_Wide a_6, S5_Wide b_1) {
    return S5_Wide((a_6.low - b_1.low), ((a_6.high - b_1.high) - ((a_6.low < b_1.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Vec noise_op_sub(S2_Vec a_7, S2_Vec b_2) {
    S5_Wide _e4 = op_sub(a_7.x, b_2.x);
    S5_Wide _e7 = op_sub(a_7.y, b_2.y);
    S5_Wide _e10 = op_sub(a_7.z, b_2.z);
    S2_Vec _e11 = vec(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide product_u32_(uint a_8, uint b_3) {
    uint a0_ = (a_8 & 65535u);
    uint a1_ = (a_8 >> 16u);
    uint b0_ = (b_3 & 65535u);
    uint b1_ = (b_3 >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S5_Wide(((p00_ & 65535u) | (middle << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide op_mul(S5_Wide a_9, S5_Wide b_4) {
    S5_Wide _e4 = product_u32_(a_9.low, b_4.low);
    S5_Wide _e9 = product_u32_(a_9.low, b_4.high);
    S5_Wide _e14 = product_u32_(a_9.high, b_4.low);
    return S5_Wide(_e4.low, ((_e4.high + _e9.low) + _e14.low));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Vec noise_op_mul(S2_Vec a_10, S5_Wide n) {
    S5_Wide _e3 = op_mul(a_10.x, n);
    S5_Wide _e5 = op_mul(a_10.y, n);
    S5_Wide _e7 = op_mul(a_10.z, n);
    S2_Vec _e8 = vec(_e3, _e5, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide one() {
    S5_Wide _e1 = whole(65536u);
    return _e1;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_negative(S5_Wide a_11) {
    return (int(a_11.high) < 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide op_add(S5_Wide a_12, S5_Wide b_5) {
    uint low_3 = (a_12.low + b_5.low);
    return S5_Wide(low_3, ((a_12.high + b_5.high) + ((low_3 < a_12.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide over(S5_Wide a_13, uint k_4) {
    bool _e2 = is_negative(a_13);
    if (!(_e2)) {
        S5_Wide _e4 = down(a_13, k_4);
        return _e4;
    }
    S5_Wide _e10 = whole((4294967295u >> uint((32u - k_4))));
    S5_Wide _e11 = op_add(a_13, _e10);
    S5_Wide _e12 = down(_e11, k_4);
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Vec noise_op_add(S2_Vec a_15, S2_Vec b_7) {
    S5_Wide _e4 = op_add(a_15.x, b_7.x);
    S5_Wide _e7 = op_add(a_15.y, b_7.y);
    S5_Wide _e10 = op_add(a_15.z, b_7.z);
    S2_Vec _e11 = vec(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide wide(int a_17) {
    return S5_Wide(uint(a_17), uint((a_17 >> 31u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Vec vec_of(ivec3 a_18) {
    S5_Wide _e2 = wide(a_18.x);
    S5_Wide _e4 = wide(a_18.y);
    S5_Wide _e6 = wide(a_18.z);
    S2_Vec _e7 = vec(_e2, _e4, _e6);
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide differing(S5_Wide a_19, S5_Wide b_9) {
    return S5_Wide((a_19.low ^ b_9.low), (a_19.high ^ b_9.high));
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide bits_down(S5_Wide a_20, uint k_5) {
    if ((k_5 >= 32u)) {
        S5_Wide _e9 = whole((a_20.high >> uint((k_5 - 32u))));
        return _e9;
    }
    return S5_Wide(((a_20.low >> uint(k_5)) | (a_20.high << uint((32u - k_5)))), (a_20.high >> uint(k_5)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide wide_mixed(S5_Wide a_21) {
    S5_Wide x_2 = S5_Wide(0u, 0u);
    S5_Wide _e2 = bits_down(a_21, 30u);
    S5_Wide _e3 = differing(a_21, _e2);
    S5_Wide _e7 = op_mul(_e3, S5_Wide(484763065u, 3210233709u));
    x_2 = _e7;
    S5_Wide _e9 = x_2;
    S5_Wide _e10 = x_2;
    S5_Wide _e12 = bits_down(_e10, 27u);
    S5_Wide _e13 = differing(_e9, _e12);
    S5_Wide _e17 = op_mul(_e13, S5_Wide(321982955u, 2496678331u));
    x_2 = _e17;
    S5_Wide _e18 = x_2;
    S5_Wide _e19 = x_2;
    S5_Wide _e21 = bits_down(_e19, 31u);
    S5_Wide _e22 = differing(_e18, _e21);
    return _e22;
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide golden() {
    S5_Wide _e2 = bits(2654435769u, 2135587861u);
    return _e2;
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide hash(S2_Vec cell, S5_Wide seed) {
    S5_Wide _e2 = wide_mixed(seed);
    S5_Wide _e4 = golden();
    S5_Wide _e5 = op_add(cell.x, _e4);
    S5_Wide _e6 = wide_mixed(_e5);
    S5_Wide _e7 = differing(_e2, _e6);
    S5_Wide _e11 = bits(3518319154u, 3516067075u);
    S5_Wide _e12 = op_add(cell.y, _e11);
    S5_Wide _e13 = wide_mixed(_e12);
    S5_Wide _e14 = differing(_e7, _e13);
    S5_Wide _e18 = bits(2496678331u, 321982955u);
    S5_Wide _e19 = op_add(cell.z, _e18);
    S5_Wide _e20 = wide_mixed(_e19);
    S5_Wide _e21 = differing(_e14, _e20);
    S5_Wide _e22 = wide_mixed(_e21);
    return _e22;
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide ratio(S5_Wide a_22, uint b_10) {
    uint r = 0u;
    uint low_2 = 0u;
    int i = 0;
    if ((a_22.high == 0u)) {
        return S5_Wide((a_22.low / b_10), 0u);
    }
    uint high_1 = (a_22.high / b_10);
    uint _e11 = a_22.high;
    r = (_e11 - b_10 * (_e11 / b_10));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e50 = i;
            i = (_e50 + 1);
        }
        loop_init_1 = false;
        int _e19 = i;
        if ((_e19 < 32)) {
        } else {
            break;
        }
        {
            int _e21 = i;
            uint k_9 = uint((31 - _e21));
            uint _e25 = r;
            uint carry = (_e25 >> 31u);
            uint _e28 = r;
            r = ((_e28 << 1u) | ((a_22.low >> uint(k_9)) & 1u));
            uint _e39 = r;
            if (((carry != 0u) || (_e39 >= b_10))) {
                uint _e42 = r;
                r = (_e42 - b_10);
                uint _e44 = low_2;
                low_2 = (_e44 | (1u << uint(k_9)));
            }
        }
    }
    uint _e52 = low_2;
    return S5_Wide(_e52, high_1);
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide op_neg(S5_Wide a_23) {
    S5_Wide _e2 = whole(0u);
    S5_Wide _e3 = op_sub(_e2, a_23);
    return _e3;
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide size(S5_Wide a_24) {
    bool _e1 = is_negative(a_24);
    if (_e1) {
        S5_Wide _e2 = op_neg(a_24);
        return _e2;
    }
    return a_24;
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide quotient(S5_Wide a_25, uint b_11) {
    S5_Wide _e2 = size(a_25);
    S5_Wide _e3 = ratio(_e2, b_11);
    bool _e4 = is_negative(a_25);
    if (_e4) {
        S5_Wide _e5 = op_neg(_e3);
        return _e5;
    }
    return _e3;
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide wrap_axis(S5_Wide a_26, int period_2) {
    if ((period_2 == 0)) {
        return a_26;
    }
    S5_Wide _e5 = quotient(a_26, uint(period_2));
    S5_Wide _e6 = wide(period_2);
    S5_Wide _e7 = op_mul(_e5, _e6);
    S5_Wide _e8 = op_sub(a_26, _e7);
    bool _e9 = is_negative(_e8);
    if (_e9) {
        S5_Wide _e10 = wide(period_2);
        S5_Wide _e11 = op_add(_e8, _e10);
        return _e11;
    }
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Vec wrap(S2_Vec a_27, ivec3 period_3) {
    S5_Wide _e4 = wrap_axis(a_27.x, period_3.x);
    S5_Wide _e7 = wrap_axis(a_27.y, period_3.y);
    S5_Wide _e10 = wrap_axis(a_27.z, period_3.z);
    S2_Vec _e11 = vec(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 gradient(S5_Wide h, int dims) {
    if ((dims == 2)) {
        uint k_10 = (h.low & 7u);
        if ((k_10 < 4u)) {
            int s_6 = (((k_10 & 1u) != 0u) ? -65536 : 65536);
            return ivec3(((k_10 < 2u) ? s_6 : 0), ((k_10 < 2u) ? 0 : s_6), 0);
        }
        return ivec3((((k_10 & 1u) != 0u) ? -46341 : 46341), (((k_10 & 2u) != 0u) ? -46341 : 46341), 0);
    }
    uint _e42 = h.high;
    uint _e47 = h.low;
    uint _e50 = (((_e42 - 12u * (_e42 / 12u)) * 4u) + (_e47 - 12u * (_e47 / 12u)));
    uint k_11 = (_e50 - 12u * (_e50 / 12u));
    int a_40 = (((k_11 & 1u) != 0u) ? -46341 : 46341);
    int b_15 = (((k_11 & 2u) != 0u) ? -46341 : 46341);
    if ((k_11 < 4u)) {
        return ivec3(a_40, b_15, 0);
    }
    if ((k_11 < 8u)) {
        return ivec3(0, a_40, b_15);
    }
    return ivec3(b_15, 0, a_40);
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide dot_(S2_Vec a_28, S2_Vec b_12) {
    S5_Wide _e4 = op_mul(a_28.x, b_12.x);
    S5_Wide _e7 = op_mul(a_28.y, b_12.y);
    S5_Wide _e8 = op_add(_e4, _e7);
    S5_Wide _e11 = op_mul(a_28.z, b_12.z);
    S5_Wide _e12 = op_add(_e8, _e11);
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Sample corner(S2_Lattice l, ivec3 period_4, ivec3 at) {
    S2_Vec _e3 = vec_of(at);
    S2_Vec _e5 = noise_op_add(l.cell, _e3);
    S2_Vec _e6 = wrap(_e5, period_4);
    S5_Wide _e8 = hash(_e6, l.seed);
    if (!(l.gradients)) {
        S5_Wide _e12 = bits_down(_e8, 47u);
        S5_Wide _e13 = one();
        S5_Wide _e14 = op_sub(_e12, _e13);
        S2_Sample _e15 = nothing();
        return S2_Sample(_e14, _e15.slope, true);
    }
    ivec3 _e20 = gradient(_e8, l.dims);
    S2_Vec _e21 = vec_of(_e20);
    S5_Wide _e23 = one();
    S2_Vec _e24 = noise_op_mul(_e3, _e23);
    S2_Vec _e25 = noise_op_sub(l.fraction, _e24);
    S5_Wide _e26 = dot_(_e21, _e25);
    S5_Wide _e28 = over(_e26, 16u);
    return S2_Sample(_e28, _e21, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec3 place = vec3(0.0);
    vec3 normal = vec3(0.0);
    float bend = 0.0;
    float height = 0.0;
    float open = 1.0;
    vec3 face = vec3(0.0);
    int used = 0;
    int hidden = 0;
    int k = 0;
    vec3 across = vec3(0.0);
    Params params_1 = b_params;
    if ((id.x >= params_1.info.x)) {
        return;
    }
    uint i_6 = (params_1.info.y + id.x);
    vec4 _e14 = b_texels[i_6].normal;
    vec3 n_1 = _e14.xyz;
    vec4 _e19 = b_texels[i_6].place;
    vec3 from_4 = (_e19.xyz + (n_1 * params_1.values.x));
    Hit _e33 = trace_buf0_(params_1.info.w, from_4, -(n_1), (params_1.values.x * 2.0), false);
    vec4 _e37 = b_texels[i_6].place;
    place = _e37.xyz;
    normal = n_1;
    if (_e33.ok) {
        uint t_4 = _e33.item;
        float w = ((1.0 - _e33.u) - _e33.v);
        place = (from_4 - (n_1 * _e33.t));
        vec4 _e60 = b_triangles[t_4].normal0_;
        vec4 _e66 = b_triangles[t_4].normal1_;
        vec4 _e74 = b_triangles[t_4].normal2_;
        vec3 _e79 = unit((((_e60.xyz * w) + (_e66.xyz * _e33.u)) + (_e74.xyz * _e33.v)));
        normal = _e79;
        float _e84 = b_triangles[t_4].bend.x;
        float _e90 = b_triangles[t_4].bend.y;
        float _e98 = b_triangles[t_4].bend.z;
        bend = (((_e84 * w) + (_e90 * _e33.u)) + (_e98 * _e33.v));
        height = (params_1.values.x - _e33.t);
        vec4 _e109 = b_triangles[t_4].face;
        face = _e109.xyz;
        vec3 _e112 = face;
        vec3 _e113 = normal;
        if ((dot(_e112, _e113) < 0.0)) {
            vec3 _e117 = face;
            face = -(_e117);
        }
        float _e120 = normal.z;
        float s_7 = ((_e120 >= 0.0) ? 1.0 : -1.0);
        float _e127 = normal.z;
        float a_41 = (-1.0 / (s_7 + _e127));
        float _e132 = normal.x;
        float _e134 = normal.y;
        float b_16 = ((_e132 * _e134) * a_41);
        float _e138 = normal.x;
        float _e141 = normal.x;
        float _e149 = normal.x;
        vec3 side = vec3((1.0 + (((s_7 * _e138) * _e141) * a_41)), (s_7 * b_16), (-(s_7) * _e149));
        float _e153 = normal.y;
        float _e155 = normal.y;
        float _e160 = normal.y;
        vec3 up = vec3(b_16, (s_7 + ((_e153 * _e155) * a_41)), -(_e160));
        uint _e168 = b_texels[i_6].key.x;
        uint _e169 = mixed(_e168);
        vec4 turn = b_turns[(_e169 - 64u * (_e169 / 64u))];
        int k_end13_ = int(params_1.info.z);
        bool loop_init_8 = true;
        while(true) {
            if (!loop_init_8) {
                int _e234 = k;
                k = (_e234 + 1);
            }
            loop_init_8 = false;
            int _e183 = k;
            if ((_e183 < k_end13_)) {
            } else {
                break;
            }
            {
                int _e186 = k;
                vec4 way_2 = b_ways[_e186];
                vec3 _e206 = normal;
                vec3 d = (((side * ((way_2.x * turn.x) - (way_2.y * turn.y))) + (up * ((way_2.x * turn.y) + (way_2.y * turn.x)))) + (_e206 * way_2.z));
                vec3 _e210 = face;
                if ((dot(d, _e210) <= 0.0)) {
                    continue;
                }
                int _e214 = used;
                used = (_e214 + 1);
                vec3 _e219 = place;
                vec3 _e220 = face;
                Hit _e228 = trace_buf0_(params_1.info.w, (_e219 + (_e220 * params_1.values.z)), d, params_1.values.y, true);
                if (_e228.ok) {
                    int _e230 = hidden;
                    hidden = (_e230 + 1);
                }
            }
        }
        int _e236 = used;
        if ((_e236 > 0)) {
            int _e239 = hidden;
            int _e241 = used;
            open = (1.0 - (float(_e239) / float(_e241)));
        }
    }
    vec4 _e249 = b_texels[i_6].along;
    vec4 _e254 = b_texels[i_6].along;
    vec3 _e259 = unit((_e249.xyz - (n_1 * dot(n_1, _e254.xyz))));
    across = cross(n_1, _e259);
    float _e266 = b_texels[i_6].along.w;
    if ((_e266 < 0.0)) {
        vec3 _e269 = across;
        across = -(_e269);
    }
    vec3 _e274 = normal;
    vec3 _e276 = normal;
    vec3 _e277 = across;
    vec3 _e279 = normal;
    vec3 _e282 = unit(vec3(dot(_e274, _e259), dot(_e276, _e277), dot(_e279, n_1)));
    b_out[i_6].normal = vec4(_e282, (_e33.ok ? 1.0 : 0.0));
    float _e291 = open;
    float _e292 = bend;
    float _e293 = height;
    b_out[i_6].surface = vec4(_e291, _e292, _e293, 0.0);
    vec3 _e299 = place;
    b_out[i_6].place = vec4(_e299, 0.0);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Sample {
    vec4 normal;
    vec4 surface;
    vec4 place;
};
struct S5_Wide {
    uint low;
    uint high;
};
struct S2_Vec {
    S5_Wide x;
    S5_Wide y;
    S5_Wide z;
};
struct S2_Sample {
    S5_Wide value;
    S2_Vec slope;
    bool ok;
};
struct S2_Lattice {
    S2_Vec cell;
    S2_Vec fraction;
    S2_Vec fade;
    S2_Vec slope;
    S5_Wide seed;
    bool gradients;
    int dims;
};
struct S2_Rough {
    float value;
    bool ok;
};
struct Worn {
    vec4 color;
    vec4 extra;
};
struct Wear {
    uvec4 info;
    vec4 base;
    vec4 base_more;
    vec4 edge;
    vec4 edge_more;
    vec4 dirt;
    vec4 dirt_more;
    vec4 chip;
    vec4 chip_more;
};
layout(std430, binding = 0) readonly buffer Block0 { Sample b_samples[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { Worn b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Wear b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S5_Wide a_3, S5_Wide b) {
    if ((a_3.high != b.high)) {
        return (int(a_3.high) < int(b.high));
    }
    return (a_3.low < b.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool fits(S5_Wide a_4, int period) {
    bool local_1 = false;
    S5_Wide _e4 = bits(4294950912u, 0u);
    bool _e5 = op_less(a_4, _e4);
    if (!(_e5)) {
        S5_Wide _e11 = bits(16384u, 0u);
        bool _e12 = op_less(_e11, a_4);
        local_1 = _e12;
    } else {
        local_1 = true;
    }
    bool _e14 = local_1;
    if (_e14) {
        return false;
    }
    return ((period >= 0) && (period <= 100000000));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool valid(S2_Vec p, ivec3 period_1) {
    bool local_2 = false;
    bool local_3 = false;
    bool _e4 = fits(p.x, period_1.x);
    if (_e4) {
        bool _e9 = fits(p.y, period_1.y);
        local_2 = _e9;
    } else {
        local_2 = false;
    }
    bool _e11 = local_2;
    if (_e11) {
        bool _e16 = fits(p.z, period_1.z);
        local_3 = _e16;
    } else {
        local_3 = false;
    }
    bool _e18 = local_3;
    return _e18;
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide fade_of(S5_Wide t) {
    S5_Wide _e1 = op_mul(t, t);
    S5_Wide _e3 = over(_e1, 16u);
    S5_Wide _e5 = whole(196608u);
    S5_Wide _e6 = op_add(t, t);
    S5_Wide _e7 = op_sub(_e5, _e6);
    S5_Wide _e8 = op_mul(_e3, _e7);
    S5_Wide _e10 = over(_e8, 16u);
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide slope_of(S5_Wide t_1) {
    S5_Wide _e2 = whole(6u);
    S5_Wide _e3 = op_mul(_e2, t_1);
    S5_Wide _e4 = one();
    S5_Wide _e5 = op_sub(_e4, t_1);
    S5_Wide _e6 = op_mul(_e3, _e5);
    S5_Wide _e8 = over(_e6, 16u);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide between(S5_Wide a_14, S5_Wide b_6, S5_Wide t_2) {
    S5_Wide _e3 = op_sub(b_6, a_14);
    S5_Wide _e4 = op_mul(_e3, t_2);
    S5_Wide _e6 = over(_e4, 16u);
    S5_Wide _e7 = op_add(a_14, _e6);
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Sample blend(S2_Sample a_16, S2_Sample b_8, S5_Wide fade, S5_Wide slope, int axis) {
    S2_Vec s = S2_Vec(S5_Wide(0u, 0u), S5_Wide(0u, 0u), S5_Wide(0u, 0u));
    S5_Wide _e9 = between(a_16.slope.x, b_8.slope.x, fade);
    S5_Wide _e14 = between(a_16.slope.y, b_8.slope.y, fade);
    S5_Wide _e19 = between(a_16.slope.z, b_8.slope.z, fade);
    S2_Vec _e20 = vec(_e9, _e14, _e19);
    s = _e20;
    S5_Wide _e24 = op_sub(b_8.value, a_16.value);
    S5_Wide _e25 = op_mul(_e24, slope);
    S5_Wide _e27 = over(_e25, 16u);
    S5_Wide _e29 = whole(0u);
    if ((axis == 0)) {
        S2_Vec _e32 = s;
        S2_Vec _e33 = vec(_e27, _e29, _e29);
        S2_Vec _e34 = noise_op_add(_e32, _e33);
        s = _e34;
    }
    if ((axis == 1)) {
        S2_Vec _e37 = s;
        S2_Vec _e38 = vec(_e29, _e27, _e29);
        S2_Vec _e39 = noise_op_add(_e37, _e38);
        s = _e39;
    }
    if ((axis == 2)) {
        S2_Vec _e42 = s;
        S2_Vec _e43 = vec(_e29, _e29, _e27);
        S2_Vec _e44 = noise_op_add(_e42, _e43);
        s = _e44;
    }
    S5_Wide _e47 = between(a_16.value, b_8.value, fade);
    S2_Vec _e48 = s;
    return S2_Sample(_e47, _e48, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide ratio(S5_Wide a_22, uint b_10) {
    uint r = 0u;
    uint low_2 = 0u;
    int i = 0;
    if ((a_22.high == 0u)) {
        return S5_Wide((a_22.low / b_10), 0u);
    }
    uint high_1 = (a_22.high / b_10);
    uint _e11 = a_22.high;
    r = (_e11 - b_10 * (_e11 / b_10));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e50 = i;
            i = (_e50 + 1);
        }
        loop_init = false;
        int _e19 = i;
        if ((_e19 < 32)) {
        } else {
            break;
        }
        {
            int _e21 = i;
            uint k_9 = uint((31 - _e21));
            uint _e25 = r;
            uint carry = (_e25 >> 31u);
            uint _e28 = r;
            r = ((_e28 << 1u) | ((a_22.low >> uint(k_9)) & 1u));
            uint _e39 = r;
            if (((carry != 0u) || (_e39 >= b_10))) {
                uint _e42 = r;
                r = (_e42 - b_10);
                uint _e44 = low_2;
                low_2 = (_e44 | (1u << uint(k_9)));
            }
        }
    }
    uint _e52 = low_2;
    return S5_Wide(_e52, high_1);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Sample lattice(S2_Vec p_1, S5_Wide seed_1, ivec3 period_5, bool gradients, int dims_1) {
    S2_Sample first = S2_Sample(S5_Wide(0u, 0u), S2_Vec(S5_Wide(0u, 0u), S5_Wide(0u, 0u), S5_Wide(0u, 0u)), false);
    S2_Sample plane = S2_Sample(S5_Wide(0u, 0u), S2_Vec(S5_Wide(0u, 0u), S5_Wide(0u, 0u), S5_Wide(0u, 0u)), false);
    int k_6 = 0;
    bool _e5 = valid(p_1, period_5);
    if (!(_e5)) {
        S2_Sample _e7 = nothing();
        return _e7;
    }
    S5_Wide _e10 = down(p_1.x, 16u);
    S5_Wide _e13 = down(p_1.y, 16u);
    S5_Wide _e16 = down(p_1.z, 16u);
    S2_Vec _e17 = vec(_e10, _e13, _e16);
    S5_Wide _e18 = one();
    S2_Vec _e19 = noise_op_mul(_e17, _e18);
    S2_Vec _e20 = noise_op_sub(p_1, _e19);
    S5_Wide _e22 = fade_of(_e20.x);
    S5_Wide _e24 = fade_of(_e20.y);
    S5_Wide _e26 = fade_of(_e20.z);
    S2_Vec _e27 = vec(_e22, _e24, _e26);
    S5_Wide _e29 = slope_of(_e20.x);
    S5_Wide _e31 = slope_of(_e20.y);
    S5_Wide _e33 = slope_of(_e20.z);
    S2_Vec _e34 = vec(_e29, _e31, _e33);
    S2_Lattice l_16_ = S2_Lattice(_e17, _e20, _e27, _e34, seed_1, gradients, dims_1);
    S2_Sample _e36 = nothing();
    first = _e36;
    S2_Sample _e38 = nothing();
    plane = _e38;
    int k_end15_ = ((dims_1 == 2) ? 2 : 4);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e90 = k_6;
            k_6 = (_e90 + 1);
        }
        loop_init_1 = false;
        int _e47 = k_6;
        if ((_e47 < k_end15_)) {
        } else {
            break;
        }
        {
            int _e49 = k_6;
            int y_18_ = (_e49 & 1);
            int _e52 = k_6;
            int z_19_ = (_e52 >> 1u);
            S2_Sample _e57 = corner(l_16_, period_5, ivec3(0, y_18_, z_19_));
            S2_Sample _e60 = corner(l_16_, period_5, ivec3(1, y_18_, z_19_));
            S2_Sample _e66 = blend(_e57, _e60, l_16_.fade.x, l_16_.slope.x, 0);
            int _e67 = k_6;
            if (((_e67 & 1) == 0)) {
                first = _e66;
                continue;
            }
            S2_Sample _e72 = first;
            S2_Sample _e78 = blend(_e72, _e66, l_16_.fade.y, l_16_.slope.y, 1);
            int _e79 = k_6;
            if ((_e79 == 1)) {
                plane = _e78;
            } else {
                S2_Sample _e82 = plane;
                S2_Sample _e88 = blend(_e82, _e78, l_16_.fade.z, l_16_.slope.z, 2);
                plane = _e88;
            }
        }
    }
    S2_Sample _e92 = plane;
    return _e92;
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide _units(float a_29) {
    int size_1 = int(floor(((abs(a_29) * 65536.0) + 0.5)));
    S5_Wide _e12 = wide(((a_29 < 0.0) ? -(size_1) : size_1));
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Rough rough(vec3 at_1, S5_Wide seed_2, int octaves) {
    float sum_var = 0.0;
    float weight = 1.0;
    vec3 p_2 = vec3(0.0);
    int k_7 = 0;
    p_2 = at_1;
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e71 = k_7;
            k_7 = (_e71 + 1);
        }
        loop_init_2 = false;
        int _e10 = k_7;
        if ((_e10 < octaves)) {
        } else {
            break;
        }
        {
            float _e13 = p_2.x;
            float _e18 = p_2.y;
            float _e24 = p_2.z;
            if (!((((abs(_e13) < 32768.0) && (abs(_e18) < 32768.0)) && (abs(_e24) < 32768.0)))) {
                float _e30 = sum_var;
                return S2_Rough(_e30, false);
            }
            float _e34 = p_2.x;
            S5_Wide _e35 = _units(_e34);
            float _e37 = p_2.y;
            S5_Wide _e38 = _units(_e37);
            float _e40 = p_2.z;
            S5_Wide _e41 = _units(_e40);
            S2_Vec _e42 = vec(_e35, _e38, _e41);
            int _e43 = k_7;
            S5_Wide _e45 = whole(uint(_e43));
            S5_Wide _e46 = op_add(seed_2, _e45);
            S2_Sample _e53 = lattice(_e42, _e46, ivec3(0, 0, 0), false, 3);
            float _e54 = sum_var;
            float _e55 = weight;
            sum_var = (_e54 + (_e55 * (float(int(_e53.value.low)) / 65536.0)));
            float _e64 = weight;
            weight = (_e64 * 0.5);
            vec3 _e67 = p_2;
            p_2 = (_e67 * 2.0);
        }
    }
    float _e73 = sum_var;
    return S2_Rough(_e73, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(float noise_at(vec3 place_1, float frequency_1, int seed_3) {
    S5_Wide _e4 = wide(seed_3);
    S2_Rough _e6 = rough((place_1 * frequency_1), _e4, 2);
    if (!(_e6.ok)) {
        return 0.5;
    }
    return (0.5 + (0.5 * clamp(_e6.value, -1.0, 1.0)));
}

)"),
NEMI_COMPUTE_GLSL(R"(float rising(float from_2, float to, float x_3) {
    float t_3 = clamp(((x_3 - from_2) / (to - from_2)), 0.0, 1.0);
    return ((t_3 * t_3) * (3.0 - (2.0 * t_3)));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    vec3 found = vec3(0.0);
    int k_1 = 0;
    float frequency = 0.0;
    int own = 0;
    bool local = false;
    vec4 color = vec4(0.0);
    float metal = 0.0;
    Wear params_1 = b_params;
    if ((id_1.x >= params_1.info.x)) {
        return;
    }
    uint i_5 = (params_1.info.y + id_1.x);
    vec4 _e14 = b_samples[i_5].place;
    vec3 place_2 = _e14.xyz;
    float _e20 = b_samples[i_5].surface.y;
    float bend_1 = clamp((_e20 * params_1.base_more.y), -1.0, 1.0);
    int seed_10 = int(params_1.info.z);
    bool loop_init_7 = true;
    while(true) {
        if (!loop_init_7) {
            int _e72 = k_1;
            k_1 = (_e72 + 1);
        }
        loop_init_7 = false;
        int _e36 = k_1;
        if ((_e36 < 3)) {
        } else {
            break;
        }
        {
            frequency = params_1.base_more.z;
            own = seed_10;
            int _e42 = k_1;
            if ((_e42 == 1)) {
                float _e45 = frequency;
                frequency = (_e45 * 1.7);
                int _e48 = own;
                own = (_e48 + 11);
            }
            int _e51 = k_1;
            if ((_e51 == 2)) {
                frequency = params_1.base_more.w;
                int _e56 = own;
                own = (_e56 + 23);
            }
            float _e59 = frequency;
            int _e60 = own;
            float _e61 = noise_at(place_2, _e59, _e60);
            int _e62 = k_1;
            if ((_e62 == 0)) {
                found.x = _e61;
            } else {
                int _e66 = k_1;
                if ((_e66 == 1)) {
                    found.y = _e61;
                } else {
                    found.z = _e61;
                }
            }
        }
    }
    float _e81 = rising((1.0 - params_1.edge_more.z), 1.0, bend_1);
    float _e84 = found.x;
    float edge_var = clamp(((params_1.edge.w * _e81) * (0.5 + (0.5 * _e84))), 0.0, 1.0);
    float _e99 = b_samples[i_5].surface.x;
    float _e108 = found.y;
    float dirt = clamp(((params_1.dirt.w * ((1.0 - _e99) + max(-(bend_1), 0.0))) * (0.6 + (0.4 * _e108))), 0.0, 1.0);
    if (((params_1.chip.w > 0.0) && (bend_1 > 0.1))) {
        float _e127 = found.z;
        float _e132 = rising(0.1, 1.0, bend_1);
        local = (_e127 > (1.0 - (params_1.chip.w * _e132)));
    } else {
        local = false;
    }
    bool has_chip = local;
    float chip = (has_chip ? 1.0 : 0.0);
    color = params_1.base;
    metal = params_1.base_more.x;
    vec4 _e147 = color;
    vec4 _e153 = color;
    color = (_e147 + ((vec4(params_1.edge.xyz, params_1.edge_more.x) - _e153) * edge_var));
    float _e157 = metal;
    float _e160 = metal;
    metal = (_e157 + ((params_1.edge_more.y - _e160) * edge_var));
    vec4 _e164 = color;
    vec4 _e170 = color;
    color = (_e164 + ((vec4(params_1.chip.xyz, params_1.chip_more.x) - _e170) * chip));
    float _e174 = metal;
    float _e177 = metal;
    metal = (_e174 + ((params_1.chip_more.y - _e177) * chip));
    vec4 _e181 = color;
    vec4 _e187 = color;
    color = (_e181 + ((vec4(params_1.dirt.xyz, params_1.dirt_more.x) - _e187) * dirt));
    vec4 _e194 = color;
    b_out[i_5].color = _e194;
    float _e198 = metal;
    b_out[i_5].extra = vec4((_e198 * (1.0 - dirt)), edge_var, dirt, chip);
    return;
}

)")};

inline Kernel look() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45}), 6};
}

inline Kernel wear() {
    return {joined(kMetal, {0, 18, 19, 20, 21, 22, 6, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69}),
            joined(kGlsl, {0, 46, 47, 48, 49, 14, 50, 51, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 52, 53, 54, 28, 55, 29, 30, 31, 32, 33, 34, 35, 56, 37, 38, 39, 40, 41, 42, 43, 44, 57, 58, 59, 60, 61, 62}), 2};
}

} // namespace nemi::compute::texture_baker
