// Made by tools/fledge/shaders.py from caves.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::caves {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S2_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Vec {
    S2_Wide x;
    S2_Wide y;
    S2_Wide z;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 chance;
    uint4 band;
    uint4 chunk;
    uint4 origin;
    uint4 origin_z;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint2 words(S2_Wide a) {
    return uint2(a.low, a.high);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide bits(uint high, uint low) {
    return S2_Wide{low, high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool op_less(S2_Wide a, S2_Wide b) {
    if (a.high != b.high) {
        return int(a.high) < int(b.high);
    }
    return a.low < b.low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide wide(int a) {
    return S2_Wide{uint(a), uint(a >> 31)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Vec vec_(S2_Wide x, S2_Wide y, S2_Wide z) {
    return S1_Vec{x, y, z};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool fits_int(S2_Wide a) {
    return a.high == uint(int(a.low) >> 31);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_negative(S2_Wide a) {
    return int(a.high) < 0;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide ratio(S2_Wide a, uint b) {
    if (a.high == 0u) {
        return S2_Wide{a.low / b, uint(0)};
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
    return S2_Wide{low, high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide op_sub(S2_Wide a, S2_Wide b) {
    return S2_Wide{a.low - b.low, (a.high - b.high) - select(uint(0), uint(1), a.low < b.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide whole(uint low) {
    return S2_Wide{low, uint(0)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide op_neg(S2_Wide a) {
    return op_sub(whole(uint(0)), a);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide size(S2_Wide a) {
    if (is_negative(a)) {
        return op_neg(a);
    }
    return a;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide wide_quotient(S2_Wide a, uint b) {
    S2_Wide q = ratio(size(a), b);
    if (is_negative(a)) {
        return op_neg(q);
    }
    return q;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide op_add(S2_Wide a, S2_Wide b) {
    uint low = a.low + b.low;
    return S2_Wide{low, (a.high + b.high) + select(uint(0), uint(1), low < a.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide cell_of(S2_Wide a, uint size_) {
    if (fits_int(a)) {
        int v = int(a.low);
        if (v >= 0) {
            return wide(int(uint(v) / size_));
        }
        return wide((-1) - int(uint((-1) - v) / size_));
    }
    if (!is_negative(a)) {
        return wide_quotient(a, size_);
    }
    return op_sub(wide_quotient(op_add(a, whole(uint(1))), size_), whole(uint(1)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Vec noise_op_add(S1_Vec a, S1_Vec b) {
    return vec_(op_add(a.x, b.x), op_add(a.y, b.y), op_add(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide product_u32(uint a, uint b) {
    uint a0 = a & 65535u;
    uint a1 = a >> 16;
    uint b0 = b & 65535u;
    uint b1 = b >> 16;
    uint p00 = a0 * b0;
    uint p01 = a0 * b1;
    uint p10 = a1 * b0;
    uint middle_var = ((p00 >> 16) + (p01 & 65535u)) + (p10 & 65535u);
    return S2_Wide{(p00 & 65535u) | (middle_var << 16), (((a1 * b1) + (p01 >> 16)) + (p10 >> 16)) + (middle_var >> 16)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide op_mul(S2_Wide a, S2_Wide b) {
    S2_Wide p = product_u32(a.low, b.low);
    return S2_Wide{p.low, (p.high + product_u32(a.low, b.high).low) + product_u32(a.high, b.low).low};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide differing(S2_Wide a, S2_Wide b) {
    return S2_Wide{a.low ^ b.low, a.high ^ b.high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide bits_down(S2_Wide a, uint k) {
    if (k >= 32u) {
        return whole(a.high >> (k - 32u));
    }
    return S2_Wide{(a.low >> k) | (a.high << (32u - k)), a.high >> k};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide mixed(S2_Wide a) {
    S2_Wide x = op_mul(differing(a, bits_down(a, uint(30))), S2_Wide{uint(484763065), uint(3210233709u)});
    x = op_mul(differing(x, bits_down(x, uint(27))), S2_Wide{uint(321982955), uint(2496678331u)});
    return differing(x, bits_down(x, uint(31)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide axis_hash(S2_Wide a, int axis) {
    if (axis == 0) {
        return mixed(op_add(a, bits(uint(2654435769u), uint(2135587861))));
    }
    if (axis == 1) {
        return mixed(op_add(a, bits(uint(3518319154u), uint(3516067075u))));
    }
    return mixed(op_add(a, bits(uint(2496678331u), uint(321982955))));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide hash(S2_Wide cell, S2_Wide purpose) {
    return mixed(differing(cell, purpose));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int quotient(int a, uint b) {
    int q = int(uint(abs(a)) / b);
    return select(q, -q, a < 0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide shifted(S2_Wide cell, S2_Wide h, int size_) {
    return op_add(op_mul(cell, wide(size_)), wide(size_ / 2 + quotient((int(h.low & 65535u) * 2 - 65535) * (size_ / 8), uint(65535))));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Vec middle(S1_Vec cell, S2_Wide cell_hash, int size_) {
    S2_Wide h = hash(cell_hash, bits(uint(878893128), uint(4114266989u)));
    return vec_(shifted(cell.x, h, size_), shifted(cell.y, hash(h, whole(uint(17))), size_), shifted(cell.z, hash(h, whole(uint(31))), size_));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint roll(S2_Wide h) {
    return (((h.high % 1000u) * 296u) + (h.low % 1000u)) % 1000u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Vec noise_op_sub(S1_Vec a, S1_Vec b) {
    return vec_(op_sub(a.x, b.x), op_sub(a.y, b.y), op_sub(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide dot_(S1_Vec a, S1_Vec b) {
    return op_add(op_add(op_mul(a.x, b.x), op_mul(a.y, b.y)), op_mul(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int sign_of(S2_Wide a) {
    if (int(a.high) < 0) {
        return -1;
    }
    return select(0, 1, (a.low | a.high) != 0u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_zero(S2_Wide a) {
    return (a.low | a.high) == 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide down(S2_Wide a, uint k) {
    uint sign_ = uint(int(a.high) >> 31);
    if (k == 32u) {
        return S2_Wide{a.high, sign_};
    }
    return S2_Wide{(a.low >> k) | (a.high << (32u - k)), (a.high >> k) | (sign_ << (32u - k))};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide over(S2_Wide a, uint k) {
    if (!is_negative(a)) {
        return down(a, k);
    }
    return down(op_add(a, whole(uint(4294967295u) >> (32u - k))), k);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Vec vec_over(S1_Vec a, uint k) {
    return vec_(over(a.x, k), over(a.y, k), over(a.z, k));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Vec noise_op_mul(S1_Vec a, S2_Wide n) {
    return vec_(op_mul(a.x, n), op_mul(a.y, n), op_mul(a.z, n));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int inside(S1_Vec p, S1_Vec a, S1_Vec b, int r) {
    S1_Vec d = noise_op_sub(b, a);
    S1_Vec v = noise_op_sub(p, a);
    S2_Wide length2 = dot_(d, d);
    S2_Wide along = dot_(v, d);
    uint t = uint(0);
    if ((sign_of(along) > 0) && (!is_zero(length2))) {
        if (!op_less(along, length2)) {
            t = 65536u;
        } else if ((length2.high == 0u) && (length2.low < 2147483648u)) {
            uint rest = along.low;
            for (int k = 0, k_end2 = 16; k < k_end2; k++) {
                rest = rest << 1;
                t = t << 1;
                if (rest >= length2.low) {
                    rest = rest - length2.low;
                    t = t | 1u;
                }
            }
        } else {
            S2_Wide rest = along;
            for (int k = 0, k_end3 = 16; k < k_end3; k++) {
                rest = op_add(rest, rest);
                t = t << 1;
                if (!op_less(rest, length2)) {
                    rest = op_sub(rest, length2);
                    t = t | 1u;
                }
            }
        }
    }
    S1_Vec e = noise_op_sub(v, vec_over(noise_op_mul(d, whole(t)), uint(16)));
    S2_Wide rest = op_sub(wide(r * r), dot_(e, e));
    int limit = 100000 * (2 * r);
    if (!op_less(wide(-limit), rest)) {
        return -100000;
    }
    if (!op_less(rest, wide(limit))) {
        return 100000;
    }
    return quotient(int(rest.low), uint(2 * r));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide tunnel_use(int axis) {
    if (axis == 0) {
        return bits(uint(2815722967u), uint(1192428311));
    }
    if (axis == 1) {
        return bits(uint(2537389945u), uint(4236371955u));
    }
    return bits(uint(1370940944), uint(3952516489u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide field(Params params, S1_Vec p) {
    S2_Wide low = bits(params.band.y, params.band.x);
    S2_Wide high = bits(params.band.w, params.band.z);
    if (op_less(p.y, low) || (!op_less(p.y, high))) {
        return wide(-100000);
    }
    uint size_ = params.info.y;
    S1_Vec own = vec_(cell_of(p.x, size_), cell_of(p.y, size_), cell_of(p.z, size_));
    S2_Wide seed = bits(params.chance.w, params.chance.z);
    int best = -100000;
    for (int k = 0, k_end4 = 27; k < k_end4; k++) {
        S1_Vec cell = noise_op_add(own, vec_(wide((k % 3) - 1), wide(((k / 3) % 3) - 1), wide(k / 9 - 1)));
        S2_Wide hx = axis_hash(cell.x, 0);
        S2_Wide hy = axis_hash(cell.y, 1);
        S2_Wide hz = axis_hash(cell.z, 2);
        S2_Wide cell_hash = differing(differing(differing(seed, hx), hy), hz);
        S1_Vec a = middle(cell, cell_hash, int(size_));
        if (roll(hash(cell_hash, bits(uint(3813285584u), uint(2554460247u)))) < params.chance.y) {
            best = max(best, inside(p, a, a, int(params.info.w)));
        }
        for (int axis = 0, axis_end5 = 3; axis < axis_end5; axis++) {
            if (roll(hash(cell_hash, tunnel_use(axis))) >= params.chance.x) {
                continue;
            }
            S2_Wide one = whole(uint(1));
            S1_Vec next = cell;
            S2_Wide from = hx;
            S2_Wide to = hx;
            if (axis == 0) {
                next.x = op_add(cell.x, one);
                to = axis_hash(next.x, 0);
            } else if (axis == 1) {
                next.y = op_add(cell.y, one);
                from = hy;
                to = axis_hash(next.y, 1);
            } else {
                next.z = op_add(cell.z, one);
                from = hz;
                to = axis_hash(next.z, 2);
            }
            S1_Vec b = middle(next, differing(differing(cell_hash, from), to), int(size_));
            best = max(best, inside(p, a, b, int(params.info.z)));
        }
    }
    S2_Wide r = wide(best);
    S2_Wide above = op_sub(p.y, low);
    S2_Wide below = op_sub(high, p.y);
    if (op_less(above, r)) {
        r = above;
    }
    if (op_less(below, r)) {
        r = below;
    }
    return r;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide from_words(uint2 a) {
    return bits(a.y, a.x);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint2* points [[buffer(0)]], device uint2* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    out[i] = words(field(params, vec_(from_words(points[i * 3u]), from_words(points[(i * 3u) + 1u]), from_words(points[(i * 3u) + 2u]))));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Vec start(Params params) {
    return vec_(from_words(params.origin.xy), from_words(params.origin.zw), from_words(params.origin_z.xy));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Vec vec_of(int3 a) {
    return vec_(wide(a.x), wide(a.y), wide(a.z));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint2* out [[buffer(0)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x + params.chunk.z;
    uint side = params.chunk.x + 1u;
    if ((i >= params.chunk.w) || (i >= ((side * side) * side))) {
        return;
    }
    int3 cell = int3(int(i % side), int((i / side) % side), int(i / (side * side)));
    out[i] = words(field(params, noise_op_add(start(params), vec_of(cell * int(params.chunk.y)))));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint3 corner(uint k) {
    return uint3(((k + 1u) >> 1) & 1u, (k >> 1) & 1u, k >> 2);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_inside(uint2 a) {
    return (int(a.y) >= 0) && ((a.x | a.y) != 0u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint3 cube_of(uint i, uint cells) {
    return uint3(i % cells, (i / cells) % cells, i / (cells * cells));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint2 tetrahedron(int k) {
    if (k == 0) {
        return uint2(1u, 2u);
    }
    if (k == 1) {
        return uint2(2u, 3u);
    }
    if (k == 2) {
        return uint2(3u, 7u);
    }
    if (k == 3) {
        return uint2(7u, 4u);
    }
    if (k == 4) {
        return uint2(4u, 5u);
    }
    return uint2(5u, 1u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint corners_inside_buf0(const device uint2* samples, uint3 cube, uint side) {
    uint mask = uint(0);
    for (int k = 0, k_end1 = 8; k < k_end1; k++) {
        uint3 c = cube + corner(uint(k));
        if (is_inside(samples[(((c.z * side) + c.y) * side) + c.x])) {
            mask = mask | (uint(1) << uint(k));
        }
    }
    return mask;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint2* samples [[buffer(0)]], device uint* counts [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint cells = params.chunk.x;
    if (i >= ((cells * cells) * cells)) {
        return;
    }
    uint mask = corners_inside_buf0(samples, cube_of(i, cells), cells + 1u);
    uint sum = uint(0);
    for (int t = 0, t_end2 = 6; t < t_end2; t++) {
        uint2 c = tetrahedron(t);
        uint inner = (((mask & 1u) + ((mask >> c.x) & 1u)) + ((mask >> c.y) & 1u)) + ((mask >> 6) & 1u);
        if (inner == 2u) {
            sum = sum + 2u;
        } else if ((inner == 1u) || (inner == 3u)) {
            sum = sum + 1u;
        }
    }
    counts[i] = sum;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint3 edge(uint k) {
    if (k < 3u) {
        return uint3(select(uint(0), uint(1), k == 0u), select(uint(0), uint(1), k == 1u), select(uint(0), uint(1), k == 2u));
    }
    return uint3(select(uint(1), uint(0), k == 5u), select(uint(1), uint(0), k == 4u), select(uint(1), uint(0), k == 3u));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint2* samples [[buffer(0)]], device uint* masks [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint side = params.chunk.x + 1u;
    if (i >= ((side * side) * side)) {
        return;
    }
    uint3 at = cube_of(i, side);
    bool own = is_inside(samples[i]);
    uint mask = uint(0);
    for (int k = 0, k_end1 = 7; k < k_end1; k++) {
        uint3 to = at + edge(uint(k));
        if (((to.x >= side) || (to.y >= side)) || (to.z >= side)) {
            continue;
        }
        if (is_inside(samples[(((to.z * side) + to.y) * side) + to.x]) != own) {
            mask = mask | (uint(1) << uint(k));
        }
    }
    masks[i] = mask;
}

)"),
NEMI_MSL_SOURCE(R"(struct Crossing {
    int3 at;
    bool half_;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int rounded(S2_Wide origin, int from, int a, int b) {
    int num = select(a, -a, b < 0);
    int den = abs(b);
    int q = quotient(num, uint(den));
    int rest = num - q * den;
    if (rest < 0) {
        q -= 1;
        rest += den;
    }
    int at = from + q;
    if ((2 * rest < den) || (((2 * rest) == den) && is_negative(op_add(origin, wide(at))))) {
        return at;
    }
    return at + 1;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_half(int a, int b) {
    return (2u * (uint(abs(a)) % uint(abs(b)))) == uint(abs(b));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Crossing crossing(uint4 chunk, S1_Vec origin, uint id, int a, int b) {
    int size_ = int(chunk.y);
    int3 from = int3(int3(cube_of(id >> 3, chunk.x + 1u))) * size_;
    int3 way = int3(int3(edge(id & 7u))) * size_;
    int d = a - b;
    int3 at = from;
    bool half_ = false;
    if (way.x != 0) {
        at.x = rounded(origin.x, from.x, way.x * a, d);
        half_ = is_half(way.x * a, d);
    }
    if (way.y != 0) {
        at.y = rounded(origin.y, from.y, way.y * a, d);
        half_ = half_ || is_half(way.y * a, d);
    }
    if (way.z != 0) {
        at.z = rounded(origin.z, from.z, way.z * a, d);
        half_ = half_ || is_half(way.z * a, d);
    }
    return Crossing{at, half_};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint other_end(uint id, uint side) {
    uint3 e = edge(id & 7u);
    return ((id >> 3) + (((e.z * side) + e.y) * side)) + e.x;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Vec beside(S1_Vec p, int k, int d) {
    S2_Wide step_ = wide(select(d, -d, (k & 1) != 0));
    if (k < 2) {
        return vec_(op_add(p.x, step_), p.y, p.z);
    }
    if (k < 4) {
        return vec_(p.x, op_add(p.y, step_), p.z);
    }
    return vec_(p.x, p.y, op_add(p.z, step_));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_vertex_buf0(device int* out, uint i, Crossing c, int3 slope, uint id, bool half_) {
    out[i * 8u] = c.at.x;
    out[(i * 8u) + 1u] = c.at.y;
    out[(i * 8u) + 2u] = c.at.z;
    out[(i * 8u) + 3u] = slope.x;
    out[(i * 8u) + 4u] = slope.y;
    out[(i * 8u) + 5u] = slope.z;
    out[(i * 8u) + 6u] = int(id);
    out[(i * 8u) + 7u] = select(0, 1, half_);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint2* samples [[buffer(0)]], const device uint* edges [[buffer(1)]], device int* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x + params.chunk.z;
    if (i >= params.chunk.w) {
        return;
    }
    uint edge_id = edges[i];
    S1_Vec origin = start(params);
    Crossing c = crossing(params.chunk, origin, edge_id, int(samples[edge_id >> 3].x), int(samples[other_end(edge_id, params.chunk.x + 1u)].x));
    S1_Vec p = noise_op_add(origin, vec_of(c.at));
    int d = max(1, int(params.chunk.y) / 2);
    int3 slope = int3(0, 0, 0);
    int first = 0;
    for (int k = 0, k_end6 = 6; k < k_end6; k++) {
        int v = int(field(params, beside(p, k, d)).low);
        if ((k & 1) == 0) {
            first = v;
        } else if (k == 1) {
            slope.x = first - v;
        } else if (k == 3) {
            slope.y = first - v;
        } else {
            slope.z = first - v;
        }
    }
    store_vertex_buf0(out, i, c, slope, edge_id, c.half_);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint nibble(uint list, uint k) {
    return (list >> (4u * k)) & 15u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint edge_number(uint3 d) {
    uint code = (d.x + (2u * d.y)) + (4u * d.z);
    if (code == 4u) {
        return 2u;
    }
    if (code < 4u) {
        return select(code - 1u, code, code == 3u);
    }
    return code - 1u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint set_bits(uint mask) {
    uint a = mask - ((mask >> 1) & 85u);
    uint b = (a & 51u) + ((a >> 2) & 51u);
    return (b + (b >> 4)) & 15u;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint2* samples [[buffer(0)]], const device uint* firsts [[buffer(1)]], const device uint* table [[buffer(2)]], device int* out [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint cells = params.chunk.x;
    if (i >= ((cells * cells) * cells)) {
        return;
    }
    uint side = cells + 1u;
    uint3 cube = cube_of(i, cells);
    uint mask = corners_inside_buf0(samples, cube, side);
    if ((mask == 0u) || (mask == 255u)) {
        return;
    }
    uint slot = firsts[i];
    for (int t = 0, t_end2 = 6; t < t_end2; t++) {
        uint2 two = tetrahedron(t);
        uint all_ = ((two.x << 4) | (two.y << 8)) | 24576u;
        uint ins = uint(0);
        uint outs = uint(0);
        uint inner = uint(0);
        uint outer = uint(0);
        for (int k = 0, k_end3 = 4; k < k_end3; k++) {
            uint c = nibble(all_, uint(k));
            if (((mask >> c) & 1u) != 0u) {
                ins = ins | (c << (4u * inner));
                inner = inner + 1u;
            } else {
                outs = outs | (c << (4u * outer));
                outer = outer + 1u;
            }
        }
        if ((inner == 0u) || (inner == 4u)) {
            continue;
        }
        uint in0 = nibble(ins, uint(0));
        uint in1 = nibble(ins, uint(1));
        uint out0 = nibble(outs, uint(0));
        uint out1 = nibble(outs, uint(1));
        uint order = in0 | (outs << 4);
        if (inner == 3u) {
            order = out0 | (ins << 4);
        }
        if (inner == 2u) {
            order = ((in0 | (out0 << 4)) | (out1 << 8)) | (in1 << 12);
        }
        int3 from = int3(int3(corner(nibble(order, uint(0)))));
        int3 a1 = int3(int3(corner(nibble(order, uint(1))))) - from;
        int3 a2 = int3(int3(corner(nibble(order, uint(2))))) - from;
        int3 a3 = int3(int3(corner(nibble(order, uint(3))))) - from;
        int volume = a1.x * (a2.y * a3.z - a2.z * a3.y) - a1.y * (a2.x * a3.z - a2.z * a3.x) + a1.z * (a2.x * a3.y - a2.y * a3.x);
        bool turns = ((inner == 3u) && (volume > 0)) || ((inner != 3u) && (volume < 0));
        for (int k = 0, k_end4 = select(1, 2, inner == 2u); k < k_end4; k++) {
            uint a = in0 * 273u;
            uint b = outs;
            if (inner == 3u) {
                a = out0 * 273u;
                b = ins;
            }
            if (inner == 2u) {
                a = (in0 * 17u) | (in1 << 8);
                b = (out0 * 257u) | (out1 << 4);
                if (k == 1) {
                    a = in0 | (in1 * 272u);
                    b = (out1 * 17u) | (out0 << 8);
                }
            }
            for (int m = 0, m_end5 = 3; m < m_end5; m++) {
                uint3 ca = corner(nibble(a, uint(m)));
                uint3 cb = corner(nibble(b, uint(m)));
                uint3 low = min(ca, cb);
                uint3 at = cube + low;
                uint entry = table[(((at.z * side) + at.y) * side) + at.x];
                uint number = edge_number(max(ca, cb) - low);
                uint vertex_ = (entry >> 7) + set_bits((entry & 127u) & ((uint(1) << number) - 1u));
                int place = m;
                if (turns && (m != 0)) {
                    place = 3 - m;
                }
                out[(slot * 3u) + uint(place)] = int((vertex_ * 2u) + select(uint(0), uint(1), ((ca.x + ca.y) + ca.z) > ((cb.x + cb.y) + cb.z)));
            }
            slot = slot + 1u;
        }
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S2_Wide {
    uint low;
    uint high;
};
struct S1_Vec {
    S2_Wide x;
    S2_Wide y;
    S2_Wide z;
};
struct Params {
    uvec4 info;
    uvec4 chance;
    uvec4 band;
    uvec4 chunk;
    uvec4 origin;
    uvec4 origin_z;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec2 b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uvec2 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 words(S2_Wide a_1) {
    return uvec2(a_1.low, a_1.high);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide bits(uint high, uint low) {
    return S2_Wide(low, high);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S2_Wide a_2, S2_Wide b_1) {
    if ((a_2.high != b_1.high)) {
        return (int(a_2.high) < int(b_1.high));
    }
    return (a_2.low < b_1.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide wide(int a_3) {
    return S2_Wide(uint(a_3), uint((a_3 >> 31u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Vec vec(S2_Wide x, S2_Wide y, S2_Wide z) {
    return S1_Vec(x, y, z);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_negative(S2_Wide a_4) {
    return (int(a_4.high) < 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide ratio(S2_Wide a_5, uint b_2) {
    uint r = 0u;
    uint low_1 = 0u;
    int i = 0;
    if ((a_5.high == 0u)) {
        return S2_Wide((a_5.low / b_2), 0u);
    }
    uint high_2 = (a_5.high / b_2);
    uint _e11 = a_5.high;
    r = (_e11 - b_2 * (_e11 / b_2));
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
            uint k_19 = uint((31 - _e21));
            uint _e25 = r;
            uint carry = (_e25 >> 31u);
            uint _e28 = r;
            r = ((_e28 << 1u) | ((a_5.low >> uint(k_19)) & 1u));
            uint _e39 = r;
            if (((carry != 0u) || (_e39 >= b_2))) {
                uint _e42 = r;
                r = (_e42 - b_2);
                uint _e44 = low_1;
                low_1 = (_e44 | (1u << uint(k_19)));
            }
        }
    }
    uint _e52 = low_1;
    return S2_Wide(_e52, high_2);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide op_sub(S2_Wide a_6, S2_Wide b_3) {
    return S2_Wide((a_6.low - b_3.low), ((a_6.high - b_3.high) - ((a_6.low < b_3.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide whole(uint low_2) {
    return S2_Wide(low_2, 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide op_neg(S2_Wide a_7) {
    S2_Wide _e2 = whole(0u);
    S2_Wide _e3 = op_sub(_e2, a_7);
    return _e3;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide size(S2_Wide a_8) {
    bool _e1 = is_negative(a_8);
    if (_e1) {
        S2_Wide _e2 = op_neg(a_8);
        return _e2;
    }
    return a_8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide wide_quotient(S2_Wide a_9, uint b_4) {
    S2_Wide _e2 = size(a_9);
    S2_Wide _e3 = ratio(_e2, b_4);
    bool _e4 = is_negative(a_9);
    if (_e4) {
        S2_Wide _e5 = op_neg(_e3);
        return _e5;
    }
    return _e3;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide op_add(S2_Wide a_10, S2_Wide b_5) {
    uint low_4 = (a_10.low + b_5.low);
    return S2_Wide(low_4, ((a_10.high + b_5.high) + ((low_4 < a_10.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide cell_of(S2_Wide a_11, uint size_1) {
    if ((a_11.high == uint((int(a_11.low) >> 31u)))) {
        int v = int(a_11.low);
        if ((v >= 0)) {
            S2_Wide _e16 = wide(int((uint(v) / size_1)));
            return _e16;
        }
        S2_Wide _e24 = wide((-1 - int((uint((-1 - v)) / size_1))));
        return _e24;
    }
    bool _e25 = is_negative(a_11);
    if (!(_e25)) {
        S2_Wide _e27 = wide_quotient(a_11, size_1);
        return _e27;
    }
    S2_Wide _e29 = whole(1u);
    S2_Wide _e30 = op_add(a_11, _e29);
    S2_Wide _e31 = wide_quotient(_e30, size_1);
    S2_Wide _e33 = whole(1u);
    S2_Wide _e34 = op_sub(_e31, _e33);
    return _e34;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Vec noise_op_add(S1_Vec a_12, S1_Vec b_6) {
    S2_Wide _e4 = op_add(a_12.x, b_6.x);
    S2_Wide _e7 = op_add(a_12.y, b_6.y);
    S2_Wide _e10 = op_add(a_12.z, b_6.z);
    S1_Vec _e11 = vec(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide product_u32_(uint a_13, uint b_7) {
    uint a0_ = (a_13 & 65535u);
    uint a1_ = (a_13 >> 16u);
    uint b0_ = (b_7 & 65535u);
    uint b1_ = (b_7 >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle_var = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S2_Wide(((p00_ & 65535u) | (middle_var << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle_var >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide op_mul(S2_Wide a_14, S2_Wide b_8) {
    S2_Wide _e4 = product_u32_(a_14.low, b_8.low);
    S2_Wide _e9 = product_u32_(a_14.low, b_8.high);
    S2_Wide _e14 = product_u32_(a_14.high, b_8.low);
    return S2_Wide(_e4.low, ((_e4.high + _e9.low) + _e14.low));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide differing(S2_Wide a_15, S2_Wide b_9) {
    return S2_Wide((a_15.low ^ b_9.low), (a_15.high ^ b_9.high));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide bits_down(S2_Wide a_16, uint k_4) {
    if ((k_4 >= 32u)) {
        S2_Wide _e9 = whole((a_16.high >> uint((k_4 - 32u))));
        return _e9;
    }
    return S2_Wide(((a_16.low >> uint(k_4)) | (a_16.high << uint((32u - k_4)))), (a_16.high >> uint(k_4)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide mixed(S2_Wide a_17) {
    S2_Wide x_1 = S2_Wide(0u, 0u);
    S2_Wide _e2 = bits_down(a_17, 30u);
    S2_Wide _e3 = differing(a_17, _e2);
    S2_Wide _e7 = op_mul(_e3, S2_Wide(484763065u, 3210233709u));
    x_1 = _e7;
    S2_Wide _e9 = x_1;
    S2_Wide _e10 = x_1;
    S2_Wide _e12 = bits_down(_e10, 27u);
    S2_Wide _e13 = differing(_e9, _e12);
    S2_Wide _e17 = op_mul(_e13, S2_Wide(321982955u, 2496678331u));
    x_1 = _e17;
    S2_Wide _e18 = x_1;
    S2_Wide _e19 = x_1;
    S2_Wide _e21 = bits_down(_e19, 31u);
    S2_Wide _e22 = differing(_e18, _e21);
    return _e22;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide axis_hash(S2_Wide a_18, int axis) {
    if ((axis == 0)) {
        S2_Wide _e6 = bits(2654435769u, 2135587861u);
        S2_Wide _e7 = op_add(a_18, _e6);
        S2_Wide _e8 = mixed(_e7);
        return _e8;
    }
    if ((axis == 1)) {
        S2_Wide _e13 = bits(3518319154u, 3516067075u);
        S2_Wide _e14 = op_add(a_18, _e13);
        S2_Wide _e15 = mixed(_e14);
        return _e15;
    }
    S2_Wide _e18 = bits(2496678331u, 321982955u);
    S2_Wide _e19 = op_add(a_18, _e18);
    S2_Wide _e20 = mixed(_e19);
    return _e20;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide hash(S2_Wide cell, S2_Wide purpose) {
    S2_Wide _e2 = differing(cell, purpose);
    S2_Wide _e3 = mixed(_e2);
    return _e3;
}

)"),
NEMI_COMPUTE_GLSL(R"(int quotient(int a_19, uint b_10) {
    int q_1 = int((uint(abs(a_19)) / b_10));
    return ((a_19 < 0) ? -(q_1) : q_1);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide shifted(S2_Wide cell_1, S2_Wide h, int size_2) {
    S2_Wide _e3 = wide(size_2);
    S2_Wide _e4 = op_mul(cell_1, _e3);
    int _e19 = quotient((((int((h.low & 65535u)) * 2) - 65535) * (size_2 / 8)), 65535u);
    S2_Wide _e21 = wide(((size_2 / 2) + _e19));
    S2_Wide _e22 = op_add(_e4, _e21);
    return _e22;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Vec middle(S1_Vec cell_2, S2_Wide cell_hash, int size_3) {
    S2_Wide _e5 = bits(878893128u, 4114266989u);
    S2_Wide _e6 = hash(cell_hash, _e5);
    S2_Wide _e8 = shifted(cell_2.x, _e6, size_3);
    S2_Wide _e11 = whole(17u);
    S2_Wide _e12 = hash(_e6, _e11);
    S2_Wide _e13 = shifted(cell_2.y, _e12, size_3);
    S2_Wide _e16 = whole(31u);
    S2_Wide _e17 = hash(_e6, _e16);
    S2_Wide _e18 = shifted(cell_2.z, _e17, size_3);
    S1_Vec _e19 = vec(_e8, _e13, _e18);
    return _e19;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint roll(S2_Wide h_1) {
    uint _e1 = h_1.high;
    uint _e6 = h_1.low;
    uint _e9 = (((_e1 - 1000u * (_e1 / 1000u)) * 296u) + (_e6 - 1000u * (_e6 / 1000u)));
    return (_e9 - 1000u * (_e9 / 1000u));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Vec noise_op_sub(S1_Vec a_20, S1_Vec b_11) {
    S2_Wide _e4 = op_sub(a_20.x, b_11.x);
    S2_Wide _e7 = op_sub(a_20.y, b_11.y);
    S2_Wide _e10 = op_sub(a_20.z, b_11.z);
    S1_Vec _e11 = vec(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide dot_(S1_Vec a_21, S1_Vec b_12) {
    S2_Wide _e4 = op_mul(a_21.x, b_12.x);
    S2_Wide _e7 = op_mul(a_21.y, b_12.y);
    S2_Wide _e8 = op_add(_e4, _e7);
    S2_Wide _e11 = op_mul(a_21.z, b_12.z);
    S2_Wide _e12 = op_add(_e8, _e11);
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(int sign_of(S2_Wide a_22) {
    if ((int(a_22.high) < 0)) {
        return -1;
    }
    return (((a_22.low | a_22.high) != 0u) ? 1 : 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_zero(S2_Wide a_23) {
    return ((a_23.low | a_23.high) == 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide down(S2_Wide a_24, uint k_5) {
    uint sign_ = uint((int(a_24.high) >> 31u));
    if ((k_5 == 32u)) {
        return S2_Wide(a_24.high, sign_);
    }
    return S2_Wide(((a_24.low >> uint(k_5)) | (a_24.high << uint((32u - k_5)))), ((a_24.high >> uint(k_5)) | (sign_ << uint((32u - k_5)))));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide over(S2_Wide a_25, uint k_6) {
    bool _e2 = is_negative(a_25);
    if (!(_e2)) {
        S2_Wide _e4 = down(a_25, k_6);
        return _e4;
    }
    S2_Wide _e10 = whole((4294967295u >> uint((32u - k_6))));
    S2_Wide _e11 = op_add(a_25, _e10);
    S2_Wide _e12 = down(_e11, k_6);
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Vec vec_over(S1_Vec a_26, uint k_7) {
    S2_Wide _e3 = over(a_26.x, k_7);
    S2_Wide _e5 = over(a_26.y, k_7);
    S2_Wide _e7 = over(a_26.z, k_7);
    S1_Vec _e8 = vec(_e3, _e5, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Vec noise_op_mul(S1_Vec a_27, S2_Wide n) {
    S2_Wide _e3 = op_mul(a_27.x, n);
    S2_Wide _e5 = op_mul(a_27.y, n);
    S2_Wide _e7 = op_mul(a_27.z, n);
    S1_Vec _e8 = vec(_e3, _e5, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(int inside(S1_Vec p, S1_Vec a_28, S1_Vec b_13, int r_1) {
    uint t_2 = 0u;
    bool local = false;
    uint rest = 0u;
    int k_8 = 0;
    S2_Wide rest_1 = S2_Wide(0u, 0u);
    int k_9 = 0;
    S2_Wide rest_2 = S2_Wide(0u, 0u);
    S1_Vec _e4 = noise_op_sub(b_13, a_28);
    S1_Vec _e5 = noise_op_sub(p, a_28);
    S2_Wide _e6 = dot_(_e4, _e4);
    S2_Wide _e7 = dot_(_e5, _e4);
    int _e10 = sign_of(_e7);
    if ((_e10 > 0)) {
        bool _e15 = is_zero(_e6);
        local = !(_e15);
    } else {
        local = false;
    }
    bool _e18 = local;
    if (_e18) {
        bool _e19 = op_less(_e7, _e6);
        if (!(_e19)) {
            t_2 = 65536u;
        } else {
            if (((_e6.high == 0u) && (_e6.low < 2147483648u))) {
                rest = _e7.low;
                bool loop_init_1 = true;
                while(true) {
                    if (!loop_init_1) {
                        int _e52 = k_8;
                        k_8 = (_e52 + 1);
                    }
                    loop_init_1 = false;
                    int _e34 = k_8;
                    if ((_e34 < 16)) {
                    } else {
                        break;
                    }
                    {
                        uint _e36 = rest;
                        rest = (_e36 << 1u);
                        uint _e39 = t_2;
                        t_2 = (_e39 << 1u);
                        uint _e42 = rest;
                        if ((_e42 >= _e6.low)) {
                            uint _e45 = rest;
                            rest = (_e45 - _e6.low);
                            uint _e48 = t_2;
                            t_2 = (_e48 | 1u);
                        }
                    }
                }
            } else {
                rest_1 = _e7;
                bool loop_init_2 = true;
                while(true) {
                    if (!loop_init_2) {
                        int _e75 = k_9;
                        k_9 = (_e75 + 1);
                    }
                    loop_init_2 = false;
                    int _e58 = k_9;
                    if ((_e58 < 16)) {
                    } else {
                        break;
                    }
                    {
                        S2_Wide _e60 = rest_1;
                        S2_Wide _e61 = rest_1;
                        S2_Wide _e62 = op_add(_e60, _e61);
                        rest_1 = _e62;
                        uint _e63 = t_2;
                        t_2 = (_e63 << 1u);
                        S2_Wide _e66 = rest_1;
                        bool _e67 = op_less(_e66, _e6);
                        if (!(_e67)) {
                            S2_Wide _e69 = rest_1;
                            S2_Wide _e70 = op_sub(_e69, _e6);
                            rest_1 = _e70;
                            uint _e71 = t_2;
                            t_2 = (_e71 | 1u);
                        }
                    }
                }
            }
        }
    }
    uint _e77 = t_2;
    S2_Wide _e78 = whole(_e77);
    S1_Vec _e79 = noise_op_mul(_e4, _e78);
    S1_Vec _e81 = vec_over(_e79, 16u);
    S1_Vec _e82 = noise_op_sub(_e5, _e81);
    S2_Wide _e84 = wide((r_1 * r_1));
    S2_Wide _e85 = dot_(_e82, _e82);
    S2_Wide _e86 = op_sub(_e84, _e85);
    rest_2 = _e86;
    int limit_1 = (100000 * (2 * r_1));
    S2_Wide _e93 = wide(-(limit_1));
    S2_Wide _e94 = rest_2;
    bool _e95 = op_less(_e93, _e94);
    if (!(_e95)) {
        return -100000;
    }
    S2_Wide _e98 = rest_2;
    S2_Wide _e99 = wide(limit_1);
    bool _e100 = op_less(_e98, _e99);
    if (!(_e100)) {
        return 100000;
    }
    uint _e104 = rest_2.low;
    int _e109 = quotient(int(_e104), uint((2 * r_1)));
    return _e109;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide tunnel_use(int axis_1) {
    if ((axis_1 == 0)) {
        S2_Wide _e5 = bits(2815722967u, 1192428311u);
        return _e5;
    }
    if ((axis_1 == 1)) {
        S2_Wide _e10 = bits(2537389945u, 4236371955u);
        return _e10;
    }
    S2_Wide _e13 = bits(1370940944u, 3952516489u);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide field(Params params, S1_Vec p_1) {
    bool local_1 = false;
    int best = -100000;
    int k_10 = 0;
    int axis_2 = 0;
    S1_Vec next = S1_Vec(S2_Wide(0u, 0u), S2_Wide(0u, 0u), S2_Wide(0u, 0u));
    S2_Wide from = S2_Wide(0u, 0u);
    S2_Wide to = S2_Wide(0u, 0u);
    S2_Wide r_2 = S2_Wide(0u, 0u);
    S2_Wide _e6 = bits(params.band.y, params.band.x);
    S2_Wide _e11 = bits(params.band.w, params.band.z);
    bool _e13 = op_less(p_1.y, _e6);
    if (!(_e13)) {
        bool _e18 = op_less(p_1.y, _e11);
        local_1 = !(_e18);
    } else {
        local_1 = true;
    }
    bool _e21 = local_1;
    if (_e21) {
        S2_Wide _e23 = wide(-100000);
        return _e23;
    }
    uint size_4 = params.info.y;
    S2_Wide _e27 = cell_of(p_1.x, size_4);
    S2_Wide _e29 = cell_of(p_1.y, size_4);
    S2_Wide _e31 = cell_of(p_1.z, size_4);
    S1_Vec _e32 = vec(_e27, _e29, _e31);
    S2_Wide _e37 = bits(params.chance.w, params.chance.z);
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e156 = k_10;
            k_10 = (_e156 + 1);
        }
        loop_init_3 = false;
        int _e43 = k_10;
        if ((_e43 < 27)) {
        } else {
            break;
        }
        {
            int _e45 = k_10;
            S2_Wide _e50 = wide(((_e45 - 3 * (_e45 / 3)) - 1));
            int _e51 = k_10;
            int _e53 = (_e51 / 3);
            S2_Wide _e58 = wide(((_e53 - 3 * (_e53 / 3)) - 1));
            int _e59 = k_10;
            S2_Wide _e64 = wide(((_e59 / 9) - 1));
            S1_Vec _e65 = vec(_e50, _e58, _e64);
            S1_Vec _e66 = noise_op_add(_e32, _e65);
            S2_Wide _e69 = axis_hash(_e66.x, 0);
            S2_Wide _e72 = axis_hash(_e66.y, 1);
            S2_Wide _e75 = axis_hash(_e66.z, 2);
            S2_Wide _e76 = differing(_e37, _e69);
            S2_Wide _e77 = differing(_e76, _e72);
            S2_Wide _e78 = differing(_e77, _e75);
            S1_Vec _e80 = middle(_e66, _e78, int(size_4));
            S2_Wide _e83 = bits(3813285584u, 2554460247u);
            S2_Wide _e84 = hash(_e78, _e83);
            uint _e85 = roll(_e84);
            if ((_e85 < params.chance.y)) {
                int _e89 = best;
                int _e93 = inside(p_1, _e80, _e80, int(params.info.w));
                best = max(_e89, _e93);
            }
            axis_2 = 0;
            bool loop_init_4 = true;
            while(true) {
                if (!loop_init_4) {
                    int _e153 = axis_2;
                    axis_2 = (_e153 + 1);
                }
                loop_init_4 = false;
                int _e98 = axis_2;
                if ((_e98 < 3)) {
                } else {
                    break;
                }
                {
                    int _e100 = axis_2;
                    S2_Wide _e101 = tunnel_use(_e100);
                    S2_Wide _e102 = hash(_e78, _e101);
                    uint _e103 = roll(_e102);
                    if ((_e103 >= params.chance.x)) {
                        continue;
                    }
                    S2_Wide _e108 = whole(1u);
                    next = _e66;
                    from = _e69;
                    to = _e69;
                    int _e112 = axis_2;
                    if ((_e112 == 0)) {
                        S2_Wide _e117 = op_add(_e66.x, _e108);
                        next.x = _e117;
                        S2_Wide _e119 = next.x;
                        S2_Wide _e121 = axis_hash(_e119, 0);
                        to = _e121;
                    } else {
                        int _e122 = axis_2;
                        if ((_e122 == 1)) {
                            S2_Wide _e127 = op_add(_e66.y, _e108);
                            next.y = _e127;
                            from = _e72;
                            S2_Wide _e129 = next.y;
                            S2_Wide _e131 = axis_hash(_e129, 1);
                            to = _e131;
                        } else {
                            S2_Wide _e134 = op_add(_e66.z, _e108);
                            next.z = _e134;
                            from = _e75;
                            S2_Wide _e136 = next.z;
                            S2_Wide _e138 = axis_hash(_e136, 2);
                            to = _e138;
                        }
                    }
                    S1_Vec _e139 = next;
                    S2_Wide _e140 = from;
                    S2_Wide _e141 = differing(_e78, _e140);
                    S2_Wide _e142 = to;
                    S2_Wide _e143 = differing(_e141, _e142);
                    S1_Vec _e145 = middle(_e139, _e143, int(size_4));
                    int _e146 = best;
                    int _e150 = inside(p_1, _e80, _e145, int(params.info.z));
                    best = max(_e146, _e150);
                }
            }
        }
    }
    int _e158 = best;
    S2_Wide _e159 = wide(_e158);
    r_2 = _e159;
    S2_Wide _e162 = op_sub(p_1.y, _e6);
    S2_Wide _e164 = op_sub(_e11, p_1.y);
    S2_Wide _e165 = r_2;
    bool _e166 = op_less(_e162, _e165);
    if (_e166) {
        r_2 = _e162;
    }
    S2_Wide _e167 = r_2;
    bool _e168 = op_less(_e164, _e167);
    if (_e168) {
        r_2 = _e164;
    }
    S2_Wide _e169 = r_2;
    return _e169;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide from_words(uvec2 a_29) {
    S2_Wide _e3 = bits(a_29.y, a_29.x);
    return _e3;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    Params params_3 = b_params;
    uint i_7 = id.x;
    if ((i_7 >= params_3.info.x)) {
        return;
    }
    uvec2 _e13 = b_points[(i_7 * 3u)];
    S2_Wide _e14 = from_words(_e13);
    uvec2 _e21 = b_points[((i_7 * 3u) + 1u)];
    S2_Wide _e22 = from_words(_e21);
    uvec2 _e29 = b_points[((i_7 * 3u) + 2u)];
    S2_Wide _e30 = from_words(_e29);
    S1_Vec _e31 = vec(_e14, _e22, _e30);
    S2_Wide _e32 = field(params_3, _e31);
    uvec2 _e33 = words(_e32);
    b_out[i_7] = _e33;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S2_Wide {
    uint low;
    uint high;
};
struct S1_Vec {
    S2_Wide x;
    S2_Wide y;
    S2_Wide z;
};
struct Params {
    uvec4 info;
    uvec4 chance;
    uvec4 band;
    uvec4 chunk;
    uvec4 origin;
    uvec4 origin_z;
};
layout(std430, binding = 0) buffer Block0 { uvec2 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Vec start(Params params_1) {
    S2_Wide _e3 = from_words(params_1.origin.xy);
    S2_Wide _e6 = from_words(params_1.origin.zw);
    S2_Wide _e9 = from_words(params_1.origin_z.xy);
    S1_Vec _e10 = vec(_e3, _e6, _e9);
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Vec vec_of(ivec3 a_30) {
    S2_Wide _e2 = wide(a_30.x);
    S2_Wide _e4 = wide(a_30.y);
    S2_Wide _e6 = wide(a_30.z);
    S1_Vec _e7 = vec(_e2, _e4, _e6);
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    Params params_3 = b_params;
    uint i_7 = (id_1.x + params_3.chunk.z);
    uint side_2 = (params_3.chunk.x + 1u);
    if (((i_7 >= params_3.chunk.w) || (i_7 >= ((side_2 * side_2) * side_2)))) {
        return;
    }
    uint _e20 = (i_7 / side_2);
    ivec3 cell_4 = ivec3(int((i_7 - side_2 * (i_7 / side_2))), int((_e20 - side_2 * (_e20 / side_2))), int((i_7 / (side_2 * side_2))));
    S1_Vec _e29 = start(params_3);
    S1_Vec _e34 = vec_of((cell_4 * int(params_3.chunk.y)));
    S1_Vec _e35 = noise_op_add(_e29, _e34);
    S2_Wide _e36 = field(params_3, _e35);
    uvec2 _e37 = words(_e36);
    b_out[i_7] = _e37;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    uvec4 chance;
    uvec4 band;
    uvec4 chunk;
    uvec4 origin;
    uvec4 origin_z;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec2 b_samples[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_counts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(uvec3 corner(uint k_11) {
    return uvec3((((k_11 + 1u) >> 1u) & 1u), ((k_11 >> 1u) & 1u), (k_11 >> 2u));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_inside(uvec2 a_31) {
    return ((int(a_31.y) >= 0) && ((a_31.x | a_31.y) != 0u));
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec3 cube_of(uint i_1, uint cells_var) {
    uint _e3 = (i_1 / cells_var);
    return uvec3((i_1 - cells_var * (i_1 / cells_var)), (_e3 - cells_var * (_e3 / cells_var)), (i_1 / (cells_var * cells_var)));
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 tetrahedron(int k_12) {
    if ((k_12 == 0)) {
        return uvec2(1u, 2u);
    }
    if ((k_12 == 1)) {
        return uvec2(2u, 3u);
    }
    if ((k_12 == 2)) {
        return uvec2(3u, 7u);
    }
    if ((k_12 == 3)) {
        return uvec2(7u, 4u);
    }
    if ((k_12 == 4)) {
        return uvec2(4u, 5u);
    }
    return uvec2(5u, 1u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint corners_inside_buf0_(uvec3 cube, uint side) {
    uint mask_1 = 0u;
    int k_13 = 0;
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e32 = k_13;
            k_13 = (_e32 + 1);
        }
        loop_init_5 = false;
        int _e7 = k_13;
        if ((_e7 < 8)) {
        } else {
            break;
        }
        {
            int _e9 = k_13;
            uvec3 _e11 = corner(uint(_e9));
            uvec3 c_2 = (cube + _e11);
            uvec2 _e22 = b_samples[((((c_2.z * side) + c_2.y) * side) + c_2.x)];
            bool _e23 = is_inside(_e22);
            if (_e23) {
                uint _e24 = mask_1;
                int _e26 = k_13;
                mask_1 = (_e24 | (1u << uint(uint(_e26))));
            }
        }
    }
    uint _e34 = mask_1;
    return _e34;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    uint sum_var = 0u;
    int t = 0;
    uint i_7 = id_2.x;
    uint cells_var_1 = b_params.chunk.x;
    if ((i_7 >= ((cells_var_1 * cells_var_1) * cells_var_1))) {
        return;
    }
    uvec3 _e9 = cube_of(i_7, cells_var_1);
    uint _e12 = corners_inside_buf0_(_e9, (cells_var_1 + 1u));
    bool loop_init_11 = true;
    while(true) {
        if (!loop_init_11) {
            int _e55 = t;
            t = (_e55 + 1);
        }
        loop_init_11 = false;
        int _e18 = t;
        if ((_e18 < 6)) {
        } else {
            break;
        }
        {
            int _e20 = t;
            uvec2 _e21 = tetrahedron(_e20);
            uint inner_1 = ((((_e12 & 1u) + ((_e12 >> uint(_e21.x)) & 1u)) + ((_e12 >> uint(_e21.y)) & 1u)) + ((_e12 >> 6u) & 1u));
            if ((inner_1 == 2u)) {
                uint _e43 = sum_var;
                sum_var = (_e43 + 2u);
            } else {
                if (((inner_1 == 1u) || (inner_1 == 3u))) {
                    uint _e51 = sum_var;
                    sum_var = (_e51 + 1u);
                }
            }
        }
    }
    uint _e59 = sum_var;
    b_counts[i_7] = _e59;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_masks[]; };

)"),
NEMI_COMPUTE_GLSL(R"(uvec3 edge(uint k_14) {
    if ((k_14 < 3u)) {
        return uvec3(((k_14 == 0u) ? 1u : 0u), ((k_14 == 1u) ? 1u : 0u), ((k_14 == 2u) ? 1u : 0u));
    }
    return uvec3(((k_14 == 5u) ? 0u : 1u), ((k_14 == 4u) ? 0u : 1u), ((k_14 == 3u) ? 0u : 1u));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    uint mask = 0u;
    int k = 0;
    uint i_7 = id_3.x;
    uint _e5 = b_params.chunk.x;
    uint side_2 = (_e5 + 1u);
    if ((i_7 >= ((side_2 * side_2) * side_2))) {
        return;
    }
    uvec3 _e11 = cube_of(i_7, side_2);
    uvec2 _e14 = b_samples[i_7];
    bool _e15 = is_inside(_e14);
    bool loop_init_10 = true;
    while(true) {
        if (!loop_init_10) {
            int _e55 = k;
            k = (_e55 + 1);
        }
        loop_init_10 = false;
        int _e21 = k;
        if ((_e21 < 7)) {
        } else {
            break;
        }
        {
            int _e23 = k;
            uvec3 _e25 = edge(uint(_e23));
            uvec3 to_1 = (_e11 + _e25);
            if ((((to_1.x >= side_2) || (to_1.y >= side_2)) || (to_1.z >= side_2))) {
                continue;
            }
            uvec2 _e44 = b_samples[((((to_1.z * side_2) + to_1.y) * side_2) + to_1.x)];
            bool _e45 = is_inside(_e44);
            if ((_e45 != _e15)) {
                uint _e47 = mask;
                int _e49 = k;
                mask = (_e47 | (1u << uint(uint(_e49))));
            }
        }
    }
    uint _e59 = mask;
    b_masks[i_7] = _e59;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S2_Wide {
    uint low;
    uint high;
};
struct S1_Vec {
    S2_Wide x;
    S2_Wide y;
    S2_Wide z;
};
struct Params {
    uvec4 info;
    uvec4 chance;
    uvec4 band;
    uvec4 chunk;
    uvec4 origin;
    uvec4 origin_z;
};
struct Crossing {
    ivec3 at;
    bool half_;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec2 b_samples[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_edges[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { int b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(int rounded(S2_Wide origin, int from_1, int a_32, int b_14) {
    int q = 0;
    int rest_3 = 0;
    bool local_2 = false;
    bool local_3 = false;
    int num = ((b_14 < 0) ? -(a_32) : a_32);
    int den = abs(b_14);
    int _e10 = quotient(num, uint(den));
    q = _e10;
    int _e12 = q;
    rest_3 = (num - (_e12 * den));
    int _e16 = rest_3;
    if ((_e16 < 0)) {
        int _e19 = q;
        q = (_e19 - 1);
        int _e22 = rest_3;
        rest_3 = (_e22 + den);
    }
    int _e24 = q;
    int at_3 = (from_1 + _e24);
    int _e26 = rest_3;
    if (!(((2 * _e26) < den))) {
        int _e33 = rest_3;
        if (((2 * _e33) == den)) {
            S2_Wide _e39 = wide(at_3);
            S2_Wide _e40 = op_add(origin, _e39);
            bool _e41 = is_negative(_e40);
            local_3 = _e41;
        } else {
            local_3 = false;
        }
        bool _e43 = local_3;
        local_2 = _e43;
    } else {
        local_2 = true;
    }
    bool _e45 = local_2;
    if (_e45) {
        return at_3;
    }
    return (at_3 + 1);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_half(int a_33, int b_15) {
    uint _e4 = uint(abs(a_33));
    uint _e6 = uint(abs(b_15));
    return ((2u * (_e4 - _e6 * (_e4 / _e6))) == uint(abs(b_15)));
}

)"),
NEMI_COMPUTE_GLSL(R"(Crossing crossing(uvec4 chunk, S1_Vec origin_1, uint id_8, int a_34, int b_16) {
    ivec3 at = ivec3(0);
    bool half_ = false;
    bool local_4 = false;
    bool local_5 = false;
    int size_5 = int(chunk.y);
    uvec3 _e12 = cube_of((id_8 >> 3u), (chunk.x + 1u));
    ivec3 from_3 = (ivec3(ivec3(_e12)) * size_5);
    uvec3 _e18 = edge((id_8 & 7u));
    ivec3 way = (ivec3(ivec3(_e18)) * size_5);
    int d_2 = (a_34 - b_16);
    at = from_3;
    if ((way.x != 0)) {
        int _e34 = rounded(origin_1.x, from_3.x, (way.x * a_34), d_2);
        at.x = _e34;
        bool _e37 = is_half((way.x * a_34), d_2);
        half_ = _e37;
    }
    if ((way.y != 0)) {
        int _e46 = rounded(origin_1.y, from_3.y, (way.y * a_34), d_2);
        at.y = _e46;
        bool _e47 = half_;
        if (!(_e47)) {
            bool _e53 = is_half((way.y * a_34), d_2);
            local_4 = _e53;
        } else {
            local_4 = true;
        }
        bool _e55 = local_4;
        half_ = _e55;
    }
    if ((way.z != 0)) {
        int _e64 = rounded(origin_1.z, from_3.z, (way.z * a_34), d_2);
        at.z = _e64;
        bool _e65 = half_;
        if (!(_e65)) {
            bool _e71 = is_half((way.z * a_34), d_2);
            local_5 = _e71;
        } else {
            local_5 = true;
        }
        bool _e73 = local_5;
        half_ = _e73;
    }
    ivec3 _e74 = at;
    bool _e75 = half_;
    return Crossing(_e74, _e75);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Vec beside(S1_Vec p_2, int k_15, int d) {
    S2_Wide _e9 = wide((((k_15 & 1) != 0) ? -(d) : d));
    if ((k_15 < 2)) {
        S2_Wide _e13 = op_add(p_2.x, _e9);
        S1_Vec _e16 = vec(_e13, p_2.y, p_2.z);
        return _e16;
    }
    if ((k_15 < 4)) {
        S2_Wide _e21 = op_add(p_2.y, _e9);
        S1_Vec _e23 = vec(p_2.x, _e21, p_2.z);
        return _e23;
    }
    S2_Wide _e27 = op_add(p_2.z, _e9);
    S1_Vec _e28 = vec(p_2.x, p_2.y, _e27);
    return _e28;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_vertex_buf0_(uint i_2, Crossing c, ivec3 slope_1, uint id_9, bool half_1) {
    b_out[(i_2 * 8u)] = c.at.x;
    b_out[((i_2 * 8u) + 1u)] = c.at.y;
    b_out[((i_2 * 8u) + 2u)] = c.at.z;
    b_out[((i_2 * 8u) + 3u)] = slope_1.x;
    b_out[((i_2 * 8u) + 4u)] = slope_1.y;
    b_out[((i_2 * 8u) + 5u)] = slope_1.z;
    b_out[((i_2 * 8u) + 6u)] = int(id_9);
    b_out[((i_2 * 8u) + 7u)] = (half_1 ? 1 : 0);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    ivec3 slope = ivec3(0, 0, 0);
    int first = 0;
    int k_1 = 0;
    Params params_3 = b_params;
    uint i_7 = (id_4.x + params_3.chunk.z);
    if ((i_7 >= params_3.chunk.w)) {
        return;
    }
    uint id_10_ = b_edges[i_7];
    S1_Vec _e13 = start(params_3);
    uint side_11_ = (params_3.chunk.x + 1u);
    uvec3 _e20 = edge((id_10_ & 7u));
    uint _e27 = b_samples[(id_10_ >> 3u)].x;
    uint _e42 = b_samples[(((id_10_ >> 3u) + (((_e20.z * side_11_) + _e20.y) * side_11_)) + _e20.x)].x;
    Crossing _e44 = crossing(params_3.chunk, _e13, id_10_, int(_e27), int(_e42));
    S1_Vec _e46 = vec_of(_e44.at);
    S1_Vec _e47 = noise_op_add(_e13, _e46);
    int d_3 = max(1, (int(params_3.chunk.y) / 2));
    bool loop_init_10 = true;
    while(true) {
        if (!loop_init_10) {
            int _e93 = k_1;
            k_1 = (_e93 + 1);
        }
        loop_init_10 = false;
        int _e65 = k_1;
        if ((_e65 < 6)) {
        } else {
            break;
        }
        {
            int _e67 = k_1;
            S1_Vec _e68 = beside(_e47, _e67, d_3);
            S2_Wide _e69 = field(params_3, _e68);
            int v_1 = int(_e69.low);
            int _e72 = k_1;
            if (((_e72 & 1) == 0)) {
                first = v_1;
            } else {
                int _e77 = k_1;
                if ((_e77 == 1)) {
                    int _e81 = first;
                    slope.x = (_e81 - v_1);
                } else {
                    int _e83 = k_1;
                    if ((_e83 == 3)) {
                        int _e87 = first;
                        slope.y = (_e87 - v_1);
                    } else {
                        int _e90 = first;
                        slope.z = (_e90 - v_1);
                    }
                }
            }
        }
    }
    ivec3 _e95 = slope;
    store_vertex_buf0_(i_7, _e44, _e95, id_10_, _e44.half_);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_firsts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_table[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { int b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(uint nibble(uint list, uint k_16) {
    return ((list >> uint((4u * k_16))) & 15u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint edge_number(uvec3 d_1) {
    uint code = ((d_1.x + (2u * d_1.y)) + (4u * d_1.z));
    if ((code == 4u)) {
        return 2u;
    }
    if ((code < 4u)) {
        return ((code == 3u) ? code : (code - 1u));
    }
    return (code - 1u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint corners_inside_buf0_res(uvec3 cube_1, uint side_1) {
    uint mask_2 = 0u;
    int k_17 = 0;
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e32 = k_17;
            k_17 = (_e32 + 1);
        }
        loop_init_5 = false;
        int _e7 = k_17;
        if ((_e7 < 8)) {
        } else {
            break;
        }
        {
            int _e9 = k_17;
            uvec3 _e11 = corner(uint(_e9));
            uvec3 c_2 = (cube_1 + _e11);
            uvec2 _e22 = b_samples[((((c_2.z * side_1) + c_2.y) * side_1) + c_2.x)];
            bool _e23 = is_inside(_e22);
            if (_e23) {
                uint _e24 = mask_2;
                int _e26 = k_17;
                mask_2 = (_e24 | (1u << uint(uint(_e26))));
            }
        }
    }
    uint _e34 = mask_2;
    return _e34;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_5 = gl_GlobalInvocationID;
    uint slot = 0u;
    int t_1 = 0;
    uint ins = 0u;
    uint outs = 0u;
    uint inner = 0u;
    uint outer = 0u;
    int k_2 = 0;
    uint order = 0u;
    int k_3 = 0;
    uint a = 0u;
    uint b = 0u;
    int m = 0;
    int place = 0;
    uint i_7 = id_5.x;
    uint cells_var_1 = b_params.chunk.x;
    if ((i_7 >= ((cells_var_1 * cells_var_1) * cells_var_1))) {
        return;
    }
    uint side_2 = (cells_var_1 + 1u);
    uvec3 _e11 = cube_of(i_7, cells_var_1);
    uint _e12 = corners_inside_buf0_res(_e11, side_2);
    if (((_e12 == 0u) || (_e12 == 255u))) {
        return;
    }
    uint _e20 = b_firsts[i_7];
    slot = _e20;
    bool loop_init_11 = true;
    while(true) {
        if (!loop_init_11) {
            int _e343 = t_1;
            t_1 = (_e343 + 1);
        }
        loop_init_11 = false;
        int _e25 = t_1;
        if ((_e25 < 6)) {
        } else {
            break;
        }
        {
            int _e27 = t_1;
            uvec2 _e28 = tetrahedron(_e27);
            uint all_ = (((_e28.x << 4u) | (_e28.y << 8u)) | 24576u);
            ins = 0u;
            outs = 0u;
            inner = 0u;
            outer = 0u;
            k_2 = 0;
            bool loop_init_12 = true;
            while(true) {
                if (!loop_init_12) {
                    int _e81 = k_2;
                    k_2 = (_e81 + 1);
                }
                loop_init_12 = false;
                int _e49 = k_2;
                if ((_e49 < 4)) {
                } else {
                    break;
                }
                {
                    int _e51 = k_2;
                    uint _e53 = nibble(all_, uint(_e51));
                    if ((((_e12 >> uint(_e53)) & 1u) != 0u)) {
                        uint _e60 = ins;
                        uint _e62 = inner;
                        ins = (_e60 | (_e53 << uint((4u * _e62))));
                        uint _e67 = inner;
                        inner = (_e67 + 1u);
                    } else {
                        uint _e70 = outs;
                        uint _e72 = outer;
                        outs = (_e70 | (_e53 << uint((4u * _e72))));
                        uint _e77 = outer;
                        outer = (_e77 + 1u);
                    }
                }
            }
            uint _e83 = inner;
            uint _e86 = inner;
            if (((_e83 == 0u) || (_e86 == 4u))) {
                continue;
            }
            uint _e90 = ins;
            uint _e92 = nibble(_e90, 0u);
            uint _e93 = ins;
            uint _e95 = nibble(_e93, 1u);
            uint _e96 = outs;
            uint _e98 = nibble(_e96, 0u);
            uint _e99 = outs;
            uint _e101 = nibble(_e99, 1u);
            uint _e102 = outs;
            order = (_e92 | (_e102 << 4u));
            uint _e107 = inner;
            if ((_e107 == 3u)) {
                uint _e110 = ins;
                order = (_e98 | (_e110 << 4u));
            }
            uint _e114 = inner;
            if ((_e114 == 2u)) {
                order = (((_e92 | (_e98 << 4u)) | (_e101 << 8u)) | (_e95 << 12u));
            }
            uint _e126 = order;
            uint _e128 = nibble(_e126, 0u);
            uvec3 _e129 = corner(_e128);
            ivec3 from_4 = ivec3(ivec3(_e129));
            uint _e132 = order;
            uint _e134 = nibble(_e132, 1u);
            uvec3 _e135 = corner(_e134);
            ivec3 a1_1 = (ivec3(ivec3(_e135)) - from_4);
            uint _e139 = order;
            uint _e141 = nibble(_e139, 2u);
            uvec3 _e142 = corner(_e141);
            ivec3 a2_ = (ivec3(ivec3(_e142)) - from_4);
            uint _e146 = order;
            uint _e148 = nibble(_e146, 3u);
            uvec3 _e149 = corner(_e148);
            ivec3 a3_ = (ivec3(ivec3(_e149)) - from_4);
            int volume = (((a1_1.x * ((a2_.y * a3_.z) - (a2_.z * a3_.y))) - (a1_1.y * ((a2_.x * a3_.z) - (a2_.z * a3_.x)))) + (a1_1.z * ((a2_.x * a3_.y) - (a2_.y * a3_.x))));
            uint _e182 = inner;
            uint _e188 = inner;
            bool turns = (((_e182 == 3u) && (volume > 0)) || ((_e188 != 3u) && (volume < 0)));
            uint _e195 = inner;
            int k_end17_ = ((_e195 == 2u) ? 2 : 1);
            k_3 = 0;
            bool loop_init_13 = true;
            while(true) {
                if (!loop_init_13) {
                    int _e340 = k_3;
                    k_3 = (_e340 + 1);
                }
                loop_init_13 = false;
                int _e203 = k_3;
                if ((_e203 < k_end17_)) {
                } else {
                    break;
                }
                {
                    a = (_e92 * 273u);
                    uint _e208 = outs;
                    b = _e208;
                    uint _e210 = inner;
                    if ((_e210 == 3u)) {
                        a = (_e98 * 273u);
                        uint _e215 = ins;
                        b = _e215;
                    }
                    uint _e216 = inner;
                    if ((_e216 == 2u)) {
                        a = ((_e92 * 17u) | (_e95 << 8u));
                        b = ((_e98 * 257u) | (_e101 << 4u));
                        int _e229 = k_3;
                        if ((_e229 == 1)) {
                            a = (_e92 | (_e95 * 272u));
                            b = ((_e101 * 17u) | (_e98 << 8u));
                        }
                    }
                    m = 0;
                    bool loop_init_14 = true;
                    while(true) {
                        if (!loop_init_14) {
                            int _e334 = m;
                            m = (_e334 + 1);
                        }
                        loop_init_14 = false;
                        int _e243 = m;
                        if ((_e243 < 3)) {
                        } else {
                            break;
                        }
                        {
                            uint _e245 = a;
                            int _e246 = m;
                            uint _e248 = nibble(_e245, uint(_e246));
                            uvec3 _e249 = corner(_e248);
                            uint _e250 = b;
                            int _e251 = m;
                            uint _e253 = nibble(_e250, uint(_e251));
                            uvec3 _e254 = corner(_e253);
                            uvec3 low_5 = min(_e249, _e254);
                            uvec3 at_4 = (_e11 + low_5);
                            uint entry = b_table[((((at_4.z * side_2) + at_4.y) * side_2) + at_4.x)];
                            uint _e269 = edge_number((max(_e249, _e254) - low_5));
                            uint mask_19_ = ((entry & 127u) & ((1u << uint(_e269)) - 1u));
                            uint a_20_ = (mask_19_ - ((mask_19_ >> 1u) & 85u));
                            uint b_21_ = ((a_20_ & 51u) + ((a_20_ >> 2u) & 51u));
                            uint vertex = ((entry >> 7u) + ((b_21_ + (b_21_ >> 4u)) & 15u));
                            int _e298 = m;
                            place = _e298;
                            int _e300 = m;
                            if ((turns && (_e300 != 0))) {
                                int _e304 = m;
                                place = (3 - _e304);
                            }
                            uint _e308 = slot;
                            int _e311 = place;
                            b_out[((_e308 * 3u) + uint(_e311))] = int(((vertex * 2u) + ((((_e249.x + _e249.y) + _e249.z) > ((_e254.x + _e254.y) + _e254.z)) ? 1u : 0u)));
                        }
                    }
                    uint _e336 = slot;
                    slot = (_e336 + 1u);
                }
            }
        }
    }
    return;
}

)")};

inline Kernel atPoints() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42}), 2};
}

inline Kernel onGrid() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 44, 45, 46}),
            joined(kGlsl, {0, 43, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 44, 45, 46}), 1};
}

inline Kernel count() {
    return {joined(kMetal, {0, 3, 47, 48, 49, 50, 51, 52}),
            joined(kGlsl, {0, 47, 48, 3, 49, 50, 51, 52, 53, 54}), 2};
}

inline Kernel crossedEdges() {
    return {joined(kMetal, {0, 3, 49, 48, 53, 54}),
            joined(kGlsl, {0, 47, 55, 3, 50, 51, 56, 57}), 2};
}

inline Kernel vertices() {
    return {joined(kMetal, {0, 1, 2, 3, 55, 8, 5, 42, 44, 49, 53, 27, 10, 17, 7, 56, 57, 58, 59, 19, 45, 6, 9, 11, 12, 13, 14, 15, 16, 18, 20, 21, 22, 23, 24, 25, 26, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 60, 61, 62}),
            joined(kGlsl, {0, 58, 59, 60, 3, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 44, 45, 51, 56, 61, 62, 63, 64, 65, 66}), 3};
}

inline Kernel triangles() {
    return {joined(kMetal, {0, 3, 49, 47, 48, 50, 63, 64, 65, 51, 66}),
            joined(kGlsl, {0, 47, 67, 68, 69, 3, 49, 50, 51, 52, 70, 71, 72, 73}), 4};
}

} // namespace nemi::compute::caves
