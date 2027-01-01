// Made by tools/fledge/shaders.py from noise.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::noise {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct Vec {
    S1_Wide x;
    S1_Wide y;
    S1_Wide z;
};

)"),
NEMI_MSL_SOURCE(R"(struct Sample {
    S1_Wide value;
    Vec slope;
    bool ok;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 seed;
    int4 period;
    uint4 carrier;
    uint4 carrier_limit;
    uint4 displacement;
    uint4 displacement_limit;
    int4 warp;
};

)"),
NEMI_MSL_SOURCE(R"(struct Moved {
    S1_Wide by;
    bool ok;
};

)"),
NEMI_MSL_SOURCE(R"(struct Row {
    Vec v;
    bool ok;
};

)"),
NEMI_MSL_SOURCE(R"(struct Lattice {
    Vec cell;
    Vec fraction;
    Vec fade;
    Vec slope;
    S1_Wide seed;
    bool gradients;
    int dims;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide whole(uint low) {
    return S1_Wide{low, uint(0)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Vec vec_(S1_Wide x, S1_Wide y, S1_Wide z) {
    return Vec{x, y, z};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Sample nothing() {
    S1_Wide zero = whole(uint(0));
    return Sample{zero, vec_(zero, zero, zero), false};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint2 words(S1_Wide a) {
    return uint2(a.low, a.high);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide bits(uint high, uint low) {
    return S1_Wide{low, high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool op_less(S1_Wide a, S1_Wide b) {
    if (a.high != b.high) {
        return int(a.high) < int(b.high);
    }
    return a.low < b.low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool fits(S1_Wide a, int period) {
    if (op_less(a, bits(uint(4294950912u), uint(0))) || op_less(bits(uint(16384), uint(0)), a)) {
        return false;
    }
    return (period >= 0) && (period <= 100000000);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool valid(Vec p, int3 period) {
    return (fits(p.x, period.x) && fits(p.y, period.y)) && fits(p.z, period.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide down(S1_Wide a, uint k) {
    uint sign_ = uint(int(a.high) >> 31);
    if (k == 32u) {
        return S1_Wide{a.high, sign_};
    }
    return S1_Wide{(a.low >> k) | (a.high << (32u - k)), (a.high >> k) | (sign_ << (32u - k))};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide wide_op_sub(S1_Wide a, S1_Wide b) {
    return S1_Wide{a.low - b.low, (a.high - b.high) - select(uint(0), uint(1), a.low < b.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Vec op_sub(Vec a, Vec b) {
    return vec_(wide_op_sub(a.x, b.x), wide_op_sub(a.y, b.y), wide_op_sub(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide product_u32(uint a, uint b) {
    uint a0 = a & 65535u;
    uint a1 = a >> 16;
    uint b0 = b & 65535u;
    uint b1 = b >> 16;
    uint p00 = a0 * b0;
    uint p01 = a0 * b1;
    uint p10 = a1 * b0;
    uint middle = ((p00 >> 16) + (p01 & 65535u)) + (p10 & 65535u);
    return S1_Wide{(p00 & 65535u) | (middle << 16), (((a1 * b1) + (p01 >> 16)) + (p10 >> 16)) + (middle >> 16)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide wide_op_mul(S1_Wide a, S1_Wide b) {
    S1_Wide p = product_u32(a.low, b.low);
    return S1_Wide{p.low, (p.high + product_u32(a.low, b.high).low) + product_u32(a.high, b.low).low};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Vec op_mul(Vec a, S1_Wide n) {
    return vec_(wide_op_mul(a.x, n), wide_op_mul(a.y, n), wide_op_mul(a.z, n));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide one() {
    return whole(uint(65536));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide wide_op_add(S1_Wide a, S1_Wide b) {
    uint low = a.low + b.low;
    return S1_Wide{low, (a.high + b.high) + select(uint(0), uint(1), low < a.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide sum(Vec a) {
    return wide_op_add(wide_op_add(a.x, a.y), a.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int comes_after(S1_Wide a, S1_Wide b, bool b_is_first) {
    return select(0, 1, op_less(a, b) || (b_is_first && (!op_less(b, a))));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide wide(int a) {
    return S1_Wide{uint(a), uint(a >> 31)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Vec vec_of(int3 a) {
    return vec_(wide(a.x), wide(a.y), wide(a.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide ratio(S1_Wide a, uint b) {
    if (a.high == 0u) {
        return S1_Wide{a.low / b, uint(0)};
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
    return S1_Wide{low, high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_negative(S1_Wide a) {
    return int(a.high) < 0;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide wide_op_neg(S1_Wide a) {
    return wide_op_sub(whole(uint(0)), a);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide size(S1_Wide a) {
    if (is_negative(a)) {
        return wide_op_neg(a);
    }
    return a;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide quotient(S1_Wide a, uint b) {
    S1_Wide q = ratio(size(a), b);
    if (is_negative(a)) {
        return wide_op_neg(q);
    }
    return q;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint skew_up(int dims) {
    return select(uint(1), uint(23988), dims == 2);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint skew_down(int dims) {
    return select(uint(6), uint(113512), dims == 2);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Vec flat(Vec a, int dims) {
    if (dims == 2) {
        return vec_(a.x, a.y, whole(uint(0)));
    }
    return a;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide dot_(Vec a, Vec b) {
    return wide_op_add(wide_op_add(wide_op_mul(a.x, b.x), wide_op_mul(a.y, b.y)), wide_op_mul(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 gradient(S1_Wide h, int dims) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide differing(S1_Wide a, S1_Wide b) {
    return S1_Wide{a.low ^ b.low, a.high ^ b.high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide bits_down(S1_Wide a, uint k) {
    if (k >= 32u) {
        return whole(a.high >> (k - 32u));
    }
    return S1_Wide{(a.low >> k) | (a.high << (32u - k)), a.high >> k};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide mixed(S1_Wide a) {
    S1_Wide x = wide_op_mul(differing(a, bits_down(a, uint(30))), S1_Wide{uint(484763065), uint(3210233709u)});
    x = wide_op_mul(differing(x, bits_down(x, uint(27))), S1_Wide{uint(321982955), uint(2496678331u)});
    return differing(x, bits_down(x, uint(31)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide golden() {
    return bits(uint(2654435769u), uint(2135587861));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide hash(Vec cell, S1_Wide seed) {
    S1_Wide a = differing(mixed(seed), mixed(wide_op_add(cell.x, golden())));
    S1_Wide b = differing(a, mixed(wide_op_add(cell.y, bits(uint(3518319154u), uint(3516067075u)))));
    return mixed(differing(b, mixed(wide_op_add(cell.z, bits(uint(2496678331u), uint(321982955))))));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide wrap_axis(S1_Wide a, int period) {
    if (period == 0) {
        return a;
    }
    S1_Wide rest = wide_op_sub(a, wide_op_mul(quotient(a, uint(period)), wide(period)));
    if (is_negative(rest)) {
        return wide_op_add(rest, wide(period));
    }
    return rest;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Vec wrap(Vec a, int3 period) {
    return vec_(wrap_axis(a.x, period.x), wrap_axis(a.y, period.y), wrap_axis(a.z, period.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Vec op_add(Vec a, Vec b) {
    return vec_(wide_op_add(a.x, b.x), wide_op_add(a.y, b.y), wide_op_add(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide over(S1_Wide a, uint k) {
    if (!is_negative(a)) {
        return down(a, k);
    }
    return down(wide_op_add(a, whole(uint(4294967295u) >> (32u - k))), k);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Vec vec_over(Vec a, uint k) {
    return vec_(over(a.x, k), over(a.y, k), over(a.z, k));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide scaled(S1_Wide a) {
    S1_Wide m = down(wide_op_mul(size(a), whole(uint(48))), uint(14));
    if (is_negative(a)) {
        return wide_op_neg(m);
    }
    return m;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Sample simplex_at(Vec skewed, S1_Wide seed, int3 period, int dims) {
    S1_Wide radius = whole(uint(2146959360));
    Vec cell = vec_(down(skewed.x, uint(16)), down(skewed.y, uint(16)), down(skewed.z, uint(16)));
    Vec f = op_sub(skewed, op_mul(cell, one()));
    S1_Wide all_ = sum(f);
    int3 order = int3(comes_after(f.x, f.y, false) + comes_after(f.x, f.z, false), comes_after(f.y, f.x, true) + comes_after(f.y, f.z, false), comes_after(f.z, f.x, true) + comes_after(f.z, f.y, true));
    S1_Wide value = whole(uint(0));
    Vec slope = vec_(value, value, value);
    for (int c = 0, c_end2 = (dims + 1); c < c_end2; c++) {
        Vec step_ = vec_of(int3(select(0, 1, order.x < c), select(0, 1, order.y < c), select(0, 1, order.z < c)));
        S1_Wide back = quotient(wide_op_mul(wide_op_sub(all_, wide_op_mul(wide(c), one())), whole(skew_up(dims))), skew_down(dims));
        Vec d = flat(op_sub(op_sub(f, op_mul(step_, one())), vec_(back, back, back)), dims);
        S1_Wide square = dot_(d, d);
        if (!op_less(square, radius)) {
            continue;
        }
        Vec g = vec_of(gradient(hash(wrap(op_add(cell, step_), period), seed), dims));
        S1_Wide along = dot_(g, d);
        S1_Wide t = over(wide_op_sub(radius, square), uint(2));
        S1_Wide t2 = over(wide_op_mul(t, t), uint(30));
        S1_Wide t3 = over(wide_op_mul(t2, t), uint(30));
        S1_Wide t4 = over(wide_op_mul(t3, t), uint(30));
        value = wide_op_add(value, over(wide_op_mul(t4, along), uint(32)));
        Vec towards = vec_over(op_mul(d, along), uint(16));
        slope = op_sub(op_add(slope, vec_over(op_mul(g, t4), uint(16))), op_mul(vec_over(op_mul(towards, t3), uint(32)), whole(uint(8))));
    }
    return Sample{scaled(value), vec_(scaled(slope.x), scaled(slope.y), scaled(slope.z)), true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Sample simplex_on_cubes(Vec p, S1_Wide seed, int3 period, int dims) {
    if (!valid(p, period)) {
        return nothing();
    }
    Sample s = simplex_at(p, seed, period, dims);
    S1_Wide less = quotient(wide_op_mul(sum(s.slope), whole(skew_up(dims))), skew_down(dims));
    return Sample{s.value, flat(op_sub(s.slope, vec_(less, less, less)), dims), true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Sample cells(Vec p, S1_Wide seed, int3 period, int dims) {
    if (!valid(p, period)) {
        return nothing();
    }
    Vec base = vec_(down(p.x, uint(16)), down(p.y, uint(16)), down(p.z, uint(16)));
    S1_Wide first = bits(uint(2147483647), uint(4294967295u));
    S1_Wide second = first;
    for (int i = 0, i_end3 = select(343, 49, dims == 2); i < i_end3; i++) {
        Vec c = op_add(base, vec_of(int3((i % 7) - 3, ((i / 7) % 7) - 3, select(i / 49 - 3, 0, dims == 2))));
        S1_Wide key = hash(wrap(c, period), seed);
        Vec d = flat(op_sub(op_add(op_mul(c, one()), vec_(whole(key.low & 65535u), whole(key.low >> 16), whole(key.high & 65535u))), p), dims);
        S1_Wide square = dot_(d, d);
        if (op_less(square, first)) {
            second = first;
            first = square;
        } else if (op_less(square, second)) {
            second = square;
        }
    }
    S1_Wide zero = whole(uint(0));
    return Sample{first, vec_(second, zero, zero), true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool has_axes(uint kind, Params params, int dims) {
    return (((kind == 5u) && (params.warp.x != 0)) || ((kind == 7u) && (dims == 3))) || (kind == 8u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide seed_for(S1_Wide seed, S1_Wide domain, uint number) {
    S1_Wide a = differing(mixed(wide_op_add(seed, golden())), mixed(domain));
    return mixed(differing(a, mixed(wide_op_add(whole(number), bits(uint(3518319154u), uint(3516067075u))))));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool far(S1_Wide a, S1_Wide limit) {
    return op_less(limit, a) || op_less(a, wide_op_neg(limit));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Moved product(S1_Wide a, S1_Wide b) {
    S1_Wide bound = bits(uint(64), uint(0));
    if (far(a, bound) || far(b, bound)) {
        return Moved{whole(uint(0)), false};
    }
    S1_Wide q = over(a, uint(16));
    return Moved{wide_op_add(wide_op_mul(q, b), over(wide_op_mul(wide_op_sub(a, wide_op_mul(q, one())), b), uint(16))), true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Row moves(Vec slope, S1_Wide strength, Vec own) {
    Moved x = product(slope.x, strength);
    Moved y = product(slope.y, strength);
    Moved z = product(slope.z, strength);
    return Row{op_add(vec_(x.by, y.by, z.by), own), (x.ok && y.ok) && z.ok};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Sample simplex(Vec p, S1_Wide seed, int dims) {
    int3 never = int3(0, 0, 0);
    if (!valid(p, never)) {
        return nothing();
    }
    S1_Wide a = wide_op_mul(sum(p), whole(skew_up(dims)));
    S1_Wide shift = down(a, uint(16));
    if (dims == 3) {
        shift = quotient(a, uint(3));
        if (is_negative(wide_op_sub(a, wide_op_mul(shift, whole(uint(3)))))) {
            shift = wide_op_sub(shift, whole(uint(1)));
        }
    }
    return simplex_at(flat(op_add(p, vec_(shift, shift, shift)), dims), seed, never, dims);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide fade_of(S1_Wide t) {
    S1_Wide t2 = over(wide_op_mul(t, t), uint(16));
    return over(wide_op_mul(t2, wide_op_sub(whole(uint(196608)), wide_op_add(t, t))), uint(16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide slope_of(S1_Wide t) {
    return over(wide_op_mul(wide_op_mul(whole(uint(6)), t), wide_op_sub(one(), t)), uint(16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide between(S1_Wide a, S1_Wide b, S1_Wide t) {
    return wide_op_add(a, over(wide_op_mul(wide_op_sub(b, a), t), uint(16)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Sample blend(Sample a, Sample b, S1_Wide fade, S1_Wide slope, int axis) {
    Vec s = vec_(between(a.slope.x, b.slope.x, fade), between(a.slope.y, b.slope.y, fade), between(a.slope.z, b.slope.z, fade));
    S1_Wide more = over(wide_op_mul(wide_op_sub(b.value, a.value), slope), uint(16));
    S1_Wide zero = whole(uint(0));
    if (axis == 0) {
        s = op_add(s, vec_(more, zero, zero));
    }
    if (axis == 1) {
        s = op_add(s, vec_(zero, more, zero));
    }
    if (axis == 2) {
        s = op_add(s, vec_(zero, zero, more));
    }
    return Sample{between(a.value, b.value, fade), s, true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Sample corner(Lattice l, int3 period, int3 at) {
    Vec step_ = vec_of(at);
    S1_Wide key = hash(wrap(op_add(l.cell, step_), period), l.seed);
    if (!l.gradients) {
        return Sample{wide_op_sub(bits_down(key, uint(47)), one()), nothing().slope, true};
    }
    Vec g = vec_of(gradient(key, l.dims));
    return Sample{over(dot_(g, op_sub(l.fraction, op_mul(step_, one()))), uint(16)), g, true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Sample edge(Lattice l, int3 period, int y, int z) {
    return blend(corner(l, period, int3(0, y, z)), corner(l, period, int3(1, y, z)), l.fade.x, l.slope.x, 0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Sample lattice(Vec p, S1_Wide seed, int3 period, bool gradients, int dims) {
    if (!valid(p, period)) {
        return nothing();
    }
    Vec cell = vec_(down(p.x, uint(16)), down(p.y, uint(16)), down(p.z, uint(16)));
    Vec f = op_sub(p, op_mul(cell, one()));
    Lattice l = Lattice{cell, f, vec_(fade_of(f.x), fade_of(f.y), fade_of(f.z)), vec_(slope_of(f.x), slope_of(f.y), slope_of(f.z)), seed, gradients, dims};
    Sample first = nothing();
    Sample plane = nothing();
    for (int k = 0, k_end4 = select(4, 2, dims == 2); k < k_end4; k++) {
        Sample e = edge(l, period, k & 1, k >> 1);
        if ((k & 1) == 0) {
            first = e;
            continue;
        }
        Sample face = blend(first, e, l.fade.y, l.slope.y, 1);
        if (k == 1) {
            plane = face;
        } else {
            plane = blend(plane, face, l.fade.z, l.slope.z, 2);
        }
    }
    return plane;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Vec op_neg(Vec a) {
    return vec_(wide_op_neg(a.x), wide_op_neg(a.y), wide_op_neg(a.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_zero(S1_Wide a) {
    return (a.low | a.high) == 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Sample shaped(Sample s, uint mode) {
    if (mode == 0u) {
        return s;
    }
    S1_Wide value = size(s.value);
    Vec slope = s.slope;
    if (is_negative(s.value)) {
        slope = op_neg(slope);
    }
    if (is_zero(s.value)) {
        slope = nothing().slope;
    }
    if (mode == 3u) {
        value = wide_op_sub(wide_op_add(value, value), one());
        slope = op_add(slope, slope);
    }
    if (mode == 2u) {
        if (op_less(value, one())) {
            value = wide_op_sub(one(), value);
            slope = op_neg(slope);
        } else {
            value = whole(uint(0));
            slope = nothing().slope;
        }
    }
    return Sample{value, slope, true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Vec vec_quotient(Vec a, uint n) {
    return vec_(quotient(a.x, n), quotient(a.y, n), quotient(a.z, n));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Sample fractal(Vec at, S1_Wide seed, int3 repeat, uint4 options, uint4 bound, int dims) {
    if (!valid(at, repeat)) {
        return nothing();
    }
    S1_Wide finer = whole(options.y);
    uint basis = options.w & 255u;
    S1_Wide limit = bits(bound.y, bound.x);
    Vec p = at;
    int3 period = repeat;
    S1_Wide total = whole(uint(0));
    S1_Wide weight = one();
    S1_Wide frequency = whole(uint(1));
    S1_Wide value = whole(uint(0));
    Vec slope = vec_(value, value, value);
    for (int i = 0, i_end5 = int(options.x); i < i_end5; i++) {
        S1_Wide own = seed;
        if (i != 0) {
            own = seed_for(seed, bits(uint(1313818963), uint(1162232397)), uint(i));
        }
        Sample s = nothing();
        if (basis == 2u) {
            s = simplex(p, own, dims);
        } else {
            s = lattice(p, own, period, basis == 1u, dims);
        }
        if (!s.ok) {
            return s;
        }
        s = shaped(s, options.w >> 8);
        value = wide_op_add(value, wide_op_mul(s.value, weight));
        slope = op_add(slope, op_mul(op_mul(s.slope, frequency), weight));
        total = wide_op_add(total, weight);
        if ((uint(i) + 1u) == options.x) {
            break;
        }
        frequency = wide_op_mul(frequency, finer);
        if ((far(p.x, limit) || far(p.y, limit)) || far(p.z, limit)) {
            return nothing();
        }
        p = op_mul(p, finer);
        period = period * int(options.y);
        weight = over(wide_op_mul(weight, whole(options.z)), uint(16));
    }
    return Sample{quotient(value, total.low), vec_quotient(slope, total.low), true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Row times(S1_Wide a, Vec row) {
    Moved x = product(a, row.x);
    Moved y = product(a, row.y);
    Moved z = product(a, row.z);
    return Row{vec_(x.by, y.by, z.by), (x.ok && y.ok) && z.ok};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Sample noise(Vec p, Params params, int dims) {
    S1_Wide seed = bits(params.seed.y, params.seed.x);
    int3 period = params.period.xyz;
    uint kind = params.info.y;
    if (kind == 3u) {
        return simplex_on_cubes(p, seed, period, dims);
    }
    if (kind == 6u) {
        return cells(p, seed, period, dims);
    }
    if (!valid(p, period)) {
        return nothing();
    }
    S1_Wide zero = whole(uint(0));
    Sample x = nothing();
    Sample y = nothing();
    Sample z = nothing();
    Sample last = nothing();
    Vec from = p;
    Vec move_x = vec_(zero, zero, zero);
    Vec move_y = move_x;
    Vec move_z = move_x;
    for (int round_ = 0, round__end6 = 4; round_ < round__end6; round_++) {
        if ((round_ < 3) && ((round_ >= dims) || (!has_axes(kind, params, dims)))) {
            continue;
        }
        if ((round_ == 3) && ((kind == 8u) || ((kind == 7u) && (dims == 3)))) {
            break;
        }
        uint4 options = params.carrier;
        uint4 bound = params.carrier_limit;
        S1_Wide own = seed;
        if (round_ < 3) {
            if (kind == 5u) {
                options = params.displacement;
                bound = params.displacement_limit;
                own = seed_for(seed, bits(uint(1313818963), uint(1163346258)), uint(0));
            }
            own = seed_for(own, bits(uint(1313818963), uint(1163281731)), uint(round_));
        }
        if (kind < 3u) {
            options = uint4(1u, 1u, 0u, kind);
        }
        if (((round_ == 3) && (kind == 5u)) && (params.warp.x != 0)) {
            S1_Wide strength = wide(params.warp.x);
            S1_Wide most = whole(uint(524288));
            if ((far(x.value, most) || far(y.value, most)) || far(z.value, most)) {
                return nothing();
            }
            Row a = moves(x.slope, strength, vec_(one(), zero, zero));
            Row b = moves(y.slope, strength, vec_(zero, one(), zero));
            Row c = moves(z.slope, strength, vec_(zero, zero, one()));
            if (((!a.ok) || (!b.ok)) || (!c.ok)) {
                return nothing();
            }
            move_x = a.v;
            move_y = b.v;
            move_z = c.v;
            from = op_add(p, vec_over(op_mul(vec_(x.value, y.value, z.value), strength), uint(16)));
        }
        Sample s = fractal(from, own, period, options, bound, dims);
        if (!s.ok) {
            return s;
        }
        if (round_ == 0) {
            x = s;
        }
        if (round_ == 1) {
            y = s;
        }
        if (round_ == 2) {
            z = s;
        }
        if (round_ == 3) {
            last = s;
        }
    }
    if (kind == 8u) {
        return Sample{zero, vec_(x.value, y.value, z.value), true};
    }
    if (kind == 7u) {
        if (dims == 2) {
            return Sample{zero, vec_(last.slope.y, wide_op_neg(last.slope.x), zero), true};
        }
        return Sample{zero, vec_(wide_op_sub(z.slope.y, y.slope.z), wide_op_sub(x.slope.z, z.slope.x), wide_op_sub(y.slope.x, x.slope.y)), true};
    }
    if ((kind != 5u) || (params.warp.x == 0)) {
        return last;
    }
    Row a = times(last.slope.x, move_x);
    Row b = times(last.slope.y, move_y);
    Row c = times(last.slope.z, move_z);
    if (((!a.ok) || (!b.ok)) || (!c.ok)) {
        return nothing();
    }
    return Sample{last.value, flat(op_add(op_add(a.v, b.v), c.v), dims), true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void write_buf0(device uint2* out, uint i, Sample s) {
    Sample r = s;
    if (!s.ok) {
        r = nothing();
    }
    out[5u * i] = uint2(select(uint(0), uint(1), r.ok), 0u);
    out[(5u * i) + 1u] = words(r.value);
    out[(5u * i) + 2u] = words(r.slope.x);
    out[(5u * i) + 3u] = words(r.slope.y);
    out[(5u * i) + 4u] = words(r.slope.z);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint2* points [[buffer(0)]], device uint2* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint2 x = points[3u * i];
    uint2 y = points[(3u * i) + 1u];
    write_buf0(out, i, noise(vec_(bits(x.y, x.x), bits(y.y, y.x), whole(uint(0))), params, 2));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint2* points [[buffer(0)]], device uint2* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint2 x = points[3u * i];
    uint2 y = points[(3u * i) + 1u];
    uint2 z = points[(3u * i) + 2u];
    write_buf0(out, i, noise(vec_(bits(x.y, x.x), bits(y.y, y.x), bits(z.y, z.x)), params, 3));
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Wide {
    uint low;
    uint high;
};
struct Vec {
    S1_Wide x;
    S1_Wide y;
    S1_Wide z;
};
struct Sample {
    S1_Wide value;
    Vec slope;
    bool ok;
};
struct Params {
    uvec4 info;
    uvec4 seed;
    ivec4 period;
    uvec4 carrier;
    uvec4 carrier_limit;
    uvec4 displacement;
    uvec4 displacement_limit;
    ivec4 warp;
};
struct Moved {
    S1_Wide by;
    bool ok;
};
struct Row {
    Vec v;
    bool ok;
};
struct Lattice {
    Vec cell;
    Vec fraction;
    Vec fade;
    Vec slope;
    S1_Wide seed;
    bool gradients;
    int dims;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec2 b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uvec2 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide whole(uint low) {
    return S1_Wide(low, 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(Vec vec(S1_Wide x, S1_Wide y, S1_Wide z) {
    return Vec(x, y, z);
}

)"),
NEMI_COMPUTE_GLSL(R"(Sample nothing() {
    S1_Wide _e1 = whole(0u);
    Vec _e2 = vec(_e1, _e1, _e1);
    return Sample(_e1, _e2, false);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 words(S1_Wide a) {
    return uvec2(a.low, a.high);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide bits(uint high, uint low_1) {
    return S1_Wide(low_1, high);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Wide a_1, S1_Wide b) {
    if ((a_1.high != b.high)) {
        return (int(a_1.high) < int(b.high));
    }
    return (a_1.low < b.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool fits(S1_Wide a_2, int period) {
    bool local = false;
    S1_Wide _e4 = bits(4294950912u, 0u);
    bool _e5 = op_less(a_2, _e4);
    if (!(_e5)) {
        S1_Wide _e11 = bits(16384u, 0u);
        bool _e12 = op_less(_e11, a_2);
        local = _e12;
    } else {
        local = true;
    }
    bool _e14 = local;
    if (_e14) {
        return false;
    }
    return ((period >= 0) && (period <= 100000000));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool valid(Vec p, ivec3 period_1) {
    bool local_1 = false;
    bool local_2 = false;
    bool _e4 = fits(p.x, period_1.x);
    if (_e4) {
        bool _e9 = fits(p.y, period_1.y);
        local_1 = _e9;
    } else {
        local_1 = false;
    }
    bool _e11 = local_1;
    if (_e11) {
        bool _e16 = fits(p.z, period_1.z);
        local_2 = _e16;
    } else {
        local_2 = false;
    }
    bool _e18 = local_2;
    return _e18;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide down(S1_Wide a_3, uint k) {
    uint sign_ = uint((int(a_3.high) >> 31u));
    if ((k == 32u)) {
        return S1_Wide(a_3.high, sign_);
    }
    return S1_Wide(((a_3.low >> uint(k)) | (a_3.high << uint((32u - k)))), ((a_3.high >> uint(k)) | (sign_ << uint((32u - k)))));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide wide_op_sub(S1_Wide a_4, S1_Wide b_1) {
    return S1_Wide((a_4.low - b_1.low), ((a_4.high - b_1.high) - ((a_4.low < b_1.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(Vec op_sub(Vec a_5, Vec b_2) {
    S1_Wide _e4 = wide_op_sub(a_5.x, b_2.x);
    S1_Wide _e7 = wide_op_sub(a_5.y, b_2.y);
    S1_Wide _e10 = wide_op_sub(a_5.z, b_2.z);
    Vec _e11 = vec(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide product_u32_(uint a_6, uint b_3) {
    uint a0_ = (a_6 & 65535u);
    uint a1_ = (a_6 >> 16u);
    uint b0_ = (b_3 & 65535u);
    uint b1_ = (b_3 >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S1_Wide(((p00_ & 65535u) | (middle << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide wide_op_mul(S1_Wide a_7, S1_Wide b_4) {
    S1_Wide _e4 = product_u32_(a_7.low, b_4.low);
    S1_Wide _e9 = product_u32_(a_7.low, b_4.high);
    S1_Wide _e14 = product_u32_(a_7.high, b_4.low);
    return S1_Wide(_e4.low, ((_e4.high + _e9.low) + _e14.low));
}

)"),
NEMI_COMPUTE_GLSL(R"(Vec op_mul(Vec a_8, S1_Wide n) {
    S1_Wide _e3 = wide_op_mul(a_8.x, n);
    S1_Wide _e5 = wide_op_mul(a_8.y, n);
    S1_Wide _e7 = wide_op_mul(a_8.z, n);
    Vec _e8 = vec(_e3, _e5, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide one() {
    S1_Wide _e1 = whole(65536u);
    return _e1;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide wide_op_add(S1_Wide a_9, S1_Wide b_5) {
    uint low_3 = (a_9.low + b_5.low);
    return S1_Wide(low_3, ((a_9.high + b_5.high) + ((low_3 < a_9.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide sum(Vec a_10) {
    S1_Wide _e3 = wide_op_add(a_10.x, a_10.y);
    S1_Wide _e5 = wide_op_add(_e3, a_10.z);
    return _e5;
}

)"),
NEMI_COMPUTE_GLSL(R"(int comes_after(S1_Wide a_11, S1_Wide b_6, bool b_is_first) {
    bool local_3 = false;
    bool local_4 = false;
    bool _e3 = op_less(a_11, b_6);
    if (!(_e3)) {
        if (b_is_first) {
            bool _e9 = op_less(b_6, a_11);
            local_4 = !(_e9);
        } else {
            local_4 = false;
        }
        bool _e12 = local_4;
        local_3 = _e12;
    } else {
        local_3 = true;
    }
    bool _e14 = local_3;
    return (_e14 ? 1 : 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide wide(int a_12) {
    return S1_Wide(uint(a_12), uint((a_12 >> 31u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(Vec vec_of(ivec3 a_13) {
    S1_Wide _e2 = wide(a_13.x);
    S1_Wide _e4 = wide(a_13.y);
    S1_Wide _e6 = wide(a_13.z);
    Vec _e7 = vec(_e2, _e4, _e6);
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide ratio(S1_Wide a_14, uint b_7) {
    uint r = 0u;
    uint low_2 = 0u;
    int i = 0;
    if ((a_14.high == 0u)) {
        return S1_Wide((a_14.low / b_7), 0u);
    }
    uint high_1 = (a_14.high / b_7);
    uint _e11 = a_14.high;
    r = (_e11 - b_7 * (_e11 / b_7));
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
            uint k_5 = uint((31 - _e21));
            uint _e25 = r;
            uint carry = (_e25 >> 31u);
            uint _e28 = r;
            r = ((_e28 << 1u) | ((a_14.low >> uint(k_5)) & 1u));
            uint _e39 = r;
            if (((carry != 0u) || (_e39 >= b_7))) {
                uint _e42 = r;
                r = (_e42 - b_7);
                uint _e44 = low_2;
                low_2 = (_e44 | (1u << uint(k_5)));
            }
        }
    }
    uint _e52 = low_2;
    return S1_Wide(_e52, high_1);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_negative(S1_Wide a_15) {
    return (int(a_15.high) < 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide wide_op_neg(S1_Wide a_16) {
    S1_Wide _e2 = whole(0u);
    S1_Wide _e3 = wide_op_sub(_e2, a_16);
    return _e3;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide size(S1_Wide a_17) {
    bool _e1 = is_negative(a_17);
    if (_e1) {
        S1_Wide _e2 = wide_op_neg(a_17);
        return _e2;
    }
    return a_17;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide quotient(S1_Wide a_18, uint b_8) {
    S1_Wide _e2 = size(a_18);
    S1_Wide _e3 = ratio(_e2, b_8);
    bool _e4 = is_negative(a_18);
    if (_e4) {
        S1_Wide _e5 = wide_op_neg(_e3);
        return _e5;
    }
    return _e3;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint skew_up(int dims) {
    return ((dims == 2) ? 23988u : 1u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint skew_down(int dims_1) {
    return ((dims_1 == 2) ? 113512u : 6u);
}

)"),
NEMI_COMPUTE_GLSL(R"(Vec flat_(Vec a_19, int dims_2) {
    if ((dims_2 == 2)) {
        S1_Wide _e7 = whole(0u);
        Vec _e8 = vec(a_19.x, a_19.y, _e7);
        return _e8;
    }
    return a_19;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide dot_(Vec a_20, Vec b_9) {
    S1_Wide _e4 = wide_op_mul(a_20.x, b_9.x);
    S1_Wide _e7 = wide_op_mul(a_20.y, b_9.y);
    S1_Wide _e8 = wide_op_add(_e4, _e7);
    S1_Wide _e11 = wide_op_mul(a_20.z, b_9.z);
    S1_Wide _e12 = wide_op_add(_e8, _e11);
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 gradient(S1_Wide h, int dims_3) {
    if ((dims_3 == 2)) {
        uint k_6 = (h.low & 7u);
        if ((k_6 < 4u)) {
            int s_5 = (((k_6 & 1u) != 0u) ? -65536 : 65536);
            return ivec3(((k_6 < 2u) ? s_5 : 0), ((k_6 < 2u) ? 0 : s_5), 0);
        }
        return ivec3((((k_6 & 1u) != 0u) ? -46341 : 46341), (((k_6 & 2u) != 0u) ? -46341 : 46341), 0);
    }
    uint _e42 = h.high;
    uint _e47 = h.low;
    uint _e50 = (((_e42 - 12u * (_e42 / 12u)) * 4u) + (_e47 - 12u * (_e47 / 12u)));
    uint k_7 = (_e50 - 12u * (_e50 / 12u));
    int a_36 = (((k_7 & 1u) != 0u) ? -46341 : 46341);
    int b_15 = (((k_7 & 2u) != 0u) ? -46341 : 46341);
    if ((k_7 < 4u)) {
        return ivec3(a_36, b_15, 0);
    }
    if ((k_7 < 8u)) {
        return ivec3(0, a_36, b_15);
    }
    return ivec3(b_15, 0, a_36);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide differing(S1_Wide a_21, S1_Wide b_10) {
    return S1_Wide((a_21.low ^ b_10.low), (a_21.high ^ b_10.high));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide bits_down(S1_Wide a_22, uint k_1) {
    if ((k_1 >= 32u)) {
        S1_Wide _e9 = whole((a_22.high >> uint((k_1 - 32u))));
        return _e9;
    }
    return S1_Wide(((a_22.low >> uint(k_1)) | (a_22.high << uint((32u - k_1)))), (a_22.high >> uint(k_1)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide mixed(S1_Wide a_23) {
    S1_Wide x_1 = S1_Wide(0u, 0u);
    S1_Wide _e2 = bits_down(a_23, 30u);
    S1_Wide _e3 = differing(a_23, _e2);
    S1_Wide _e7 = wide_op_mul(_e3, S1_Wide(484763065u, 3210233709u));
    x_1 = _e7;
    S1_Wide _e9 = x_1;
    S1_Wide _e10 = x_1;
    S1_Wide _e12 = bits_down(_e10, 27u);
    S1_Wide _e13 = differing(_e9, _e12);
    S1_Wide _e17 = wide_op_mul(_e13, S1_Wide(321982955u, 2496678331u));
    x_1 = _e17;
    S1_Wide _e18 = x_1;
    S1_Wide _e19 = x_1;
    S1_Wide _e21 = bits_down(_e19, 31u);
    S1_Wide _e22 = differing(_e18, _e21);
    return _e22;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide golden() {
    S1_Wide _e2 = bits(2654435769u, 2135587861u);
    return _e2;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide hash(Vec cell, S1_Wide seed) {
    S1_Wide _e2 = mixed(seed);
    S1_Wide _e4 = golden();
    S1_Wide _e5 = wide_op_add(cell.x, _e4);
    S1_Wide _e6 = mixed(_e5);
    S1_Wide _e7 = differing(_e2, _e6);
    S1_Wide _e11 = bits(3518319154u, 3516067075u);
    S1_Wide _e12 = wide_op_add(cell.y, _e11);
    S1_Wide _e13 = mixed(_e12);
    S1_Wide _e14 = differing(_e7, _e13);
    S1_Wide _e18 = bits(2496678331u, 321982955u);
    S1_Wide _e19 = wide_op_add(cell.z, _e18);
    S1_Wide _e20 = mixed(_e19);
    S1_Wide _e21 = differing(_e14, _e20);
    S1_Wide _e22 = mixed(_e21);
    return _e22;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide wrap_axis(S1_Wide a_24, int period_2) {
    if ((period_2 == 0)) {
        return a_24;
    }
    S1_Wide _e5 = quotient(a_24, uint(period_2));
    S1_Wide _e6 = wide(period_2);
    S1_Wide _e7 = wide_op_mul(_e5, _e6);
    S1_Wide _e8 = wide_op_sub(a_24, _e7);
    bool _e9 = is_negative(_e8);
    if (_e9) {
        S1_Wide _e10 = wide(period_2);
        S1_Wide _e11 = wide_op_add(_e8, _e10);
        return _e11;
    }
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(Vec wrap(Vec a_25, ivec3 period_3) {
    S1_Wide _e4 = wrap_axis(a_25.x, period_3.x);
    S1_Wide _e7 = wrap_axis(a_25.y, period_3.y);
    S1_Wide _e10 = wrap_axis(a_25.z, period_3.z);
    Vec _e11 = vec(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(Vec op_add(Vec a_26, Vec b_11) {
    S1_Wide _e4 = wide_op_add(a_26.x, b_11.x);
    S1_Wide _e7 = wide_op_add(a_26.y, b_11.y);
    S1_Wide _e10 = wide_op_add(a_26.z, b_11.z);
    Vec _e11 = vec(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide over(S1_Wide a_27, uint k_2) {
    bool _e2 = is_negative(a_27);
    if (!(_e2)) {
        S1_Wide _e4 = down(a_27, k_2);
        return _e4;
    }
    S1_Wide _e10 = whole((4294967295u >> uint((32u - k_2))));
    S1_Wide _e11 = wide_op_add(a_27, _e10);
    S1_Wide _e12 = down(_e11, k_2);
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(Vec vec_over(Vec a_28, uint k_3) {
    S1_Wide _e3 = over(a_28.x, k_3);
    S1_Wide _e5 = over(a_28.y, k_3);
    S1_Wide _e7 = over(a_28.z, k_3);
    Vec _e8 = vec(_e3, _e5, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide scaled(S1_Wide a_29) {
    S1_Wide _e1 = size(a_29);
    S1_Wide _e3 = whole(48u);
    S1_Wide _e4 = wide_op_mul(_e1, _e3);
    S1_Wide _e6 = down(_e4, 14u);
    bool _e7 = is_negative(a_29);
    if (_e7) {
        S1_Wide _e8 = wide_op_neg(_e6);
        return _e8;
    }
    return _e6;
}

)"),
NEMI_COMPUTE_GLSL(R"(Sample simplex_at(Vec skewed, S1_Wide seed_1, ivec3 period_4, int dims_4) {
    S1_Wide value = S1_Wide(0u, 0u);
    Vec slope = Vec(S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u));
    int c = 0;
    S1_Wide _e5 = whole(2146959360u);
    S1_Wide _e8 = down(skewed.x, 16u);
    S1_Wide _e11 = down(skewed.y, 16u);
    S1_Wide _e14 = down(skewed.z, 16u);
    Vec _e15 = vec(_e8, _e11, _e14);
    S1_Wide _e16 = one();
    Vec _e17 = op_mul(_e15, _e16);
    Vec _e18 = op_sub(skewed, _e17);
    S1_Wide _e19 = sum(_e18);
    int _e23 = comes_after(_e18.x, _e18.y, false);
    int _e27 = comes_after(_e18.x, _e18.z, false);
    int _e32 = comes_after(_e18.y, _e18.x, true);
    int _e36 = comes_after(_e18.y, _e18.z, false);
    int _e41 = comes_after(_e18.z, _e18.x, true);
    int _e45 = comes_after(_e18.z, _e18.y, true);
    ivec3 order = ivec3((_e23 + _e27), (_e32 + _e36), (_e41 + _e45));
    S1_Wide _e49 = whole(0u);
    value = _e49;
    S1_Wide _e51 = value;
    S1_Wide _e52 = value;
    S1_Wide _e53 = value;
    Vec _e54 = vec(_e51, _e52, _e53);
    slope = _e54;
    int c_end2_ = (dims_4 + 1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e140 = c;
            c = (_e140 + 1);
        }
        loop_init_1 = false;
        int _e60 = c;
        if ((_e60 < c_end2_)) {
        } else {
            break;
        }
        {
            int _e63 = c;
            int _e69 = c;
            int _e75 = c;
            Vec _e81 = vec_of(ivec3(((order.x < _e63) ? 1 : 0), ((order.y < _e69) ? 1 : 0), ((order.z < _e75) ? 1 : 0)));
            int _e82 = c;
            S1_Wide _e83 = wide(_e82);
            S1_Wide _e84 = one();
            S1_Wide _e85 = wide_op_mul(_e83, _e84);
            S1_Wide _e86 = wide_op_sub(_e19, _e85);
            uint _e87 = skew_up(dims_4);
            S1_Wide _e88 = whole(_e87);
            S1_Wide _e89 = wide_op_mul(_e86, _e88);
            uint _e90 = skew_down(dims_4);
            S1_Wide _e91 = quotient(_e89, _e90);
            S1_Wide _e92 = one();
            Vec _e93 = op_mul(_e81, _e92);
            Vec _e94 = op_sub(_e18, _e93);
            Vec _e95 = vec(_e91, _e91, _e91);
            Vec _e96 = op_sub(_e94, _e95);
            Vec _e97 = flat_(_e96, dims_4);
            S1_Wide _e98 = dot_(_e97, _e97);
            bool _e99 = op_less(_e98, _e5);
            if (!(_e99)) {
                continue;
            }
            Vec _e101 = op_add(_e15, _e81);
            Vec _e102 = wrap(_e101, period_4);
            S1_Wide _e103 = hash(_e102, seed_1);
            ivec3 _e104 = gradient(_e103, dims_4);
            Vec _e105 = vec_of(_e104);
            S1_Wide _e106 = dot_(_e105, _e97);
            S1_Wide _e107 = wide_op_sub(_e5, _e98);
            S1_Wide _e109 = over(_e107, 2u);
            S1_Wide _e110 = wide_op_mul(_e109, _e109);
            S1_Wide _e112 = over(_e110, 30u);
            S1_Wide _e113 = wide_op_mul(_e112, _e109);
            S1_Wide _e115 = over(_e113, 30u);
            S1_Wide _e116 = wide_op_mul(_e115, _e109);
            S1_Wide _e118 = over(_e116, 30u);
            S1_Wide _e119 = value;
            S1_Wide _e120 = wide_op_mul(_e118, _e106);
            S1_Wide _e122 = over(_e120, 32u);
            S1_Wide _e123 = wide_op_add(_e119, _e122);
            value = _e123;
            Vec _e124 = op_mul(_e97, _e106);
            Vec _e126 = vec_over(_e124, 16u);
            Vec _e127 = slope;
            Vec _e128 = op_mul(_e105, _e118);
            Vec _e130 = vec_over(_e128, 16u);
            Vec _e131 = op_add(_e127, _e130);
            Vec _e132 = op_mul(_e126, _e115);
            Vec _e134 = vec_over(_e132, 32u);
            S1_Wide _e136 = whole(8u);
            Vec _e137 = op_mul(_e134, _e136);
            Vec _e138 = op_sub(_e131, _e137);
            slope = _e138;
        }
    }
    S1_Wide _e142 = value;
    S1_Wide _e143 = scaled(_e142);
    S1_Wide _e145 = slope.x;
    S1_Wide _e146 = scaled(_e145);
    S1_Wide _e148 = slope.y;
    S1_Wide _e149 = scaled(_e148);
    S1_Wide _e151 = slope.z;
    S1_Wide _e152 = scaled(_e151);
    Vec _e153 = vec(_e146, _e149, _e152);
    return Sample(_e143, _e153, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(Sample simplex_on_cubes(Vec p_1, S1_Wide seed_2, ivec3 period_5, int dims_5) {
    bool _e4 = valid(p_1, period_5);
    if (!(_e4)) {
        Sample _e6 = nothing();
        return _e6;
    }
    Sample _e7 = simplex_at(p_1, seed_2, period_5, dims_5);
    S1_Wide _e9 = sum(_e7.slope);
    uint _e10 = skew_up(dims_5);
    S1_Wide _e11 = whole(_e10);
    S1_Wide _e12 = wide_op_mul(_e9, _e11);
    uint _e13 = skew_down(dims_5);
    S1_Wide _e14 = quotient(_e12, _e13);
    Vec _e17 = vec(_e14, _e14, _e14);
    Vec _e18 = op_sub(_e7.slope, _e17);
    Vec _e19 = flat_(_e18, dims_5);
    return Sample(_e7.value, _e19, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(Sample cells(Vec p_2, S1_Wide seed_3, ivec3 period_6, int dims_6) {
    S1_Wide first = S1_Wide(0u, 0u);
    S1_Wide second = S1_Wide(0u, 0u);
    int i_1 = 0;
    bool _e4 = valid(p_2, period_6);
    if (!(_e4)) {
        Sample _e6 = nothing();
        return _e6;
    }
    S1_Wide _e9 = down(p_2.x, 16u);
    S1_Wide _e12 = down(p_2.y, 16u);
    S1_Wide _e15 = down(p_2.z, 16u);
    Vec _e16 = vec(_e9, _e12, _e15);
    S1_Wide _e19 = bits(2147483647u, 4294967295u);
    first = _e19;
    S1_Wide _e21 = first;
    second = _e21;
    int i_end3_ = ((dims_6 == 2) ? 49 : 343);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e83 = i_1;
            i_1 = (_e83 + 1);
        }
        loop_init_2 = false;
        int _e30 = i_1;
        if ((_e30 < i_end3_)) {
        } else {
            break;
        }
        {
            int _e32 = i_1;
            int _e37 = i_1;
            int _e39 = (_e37 / 7);
            int _e44 = i_1;
            Vec _e54 = vec_of(ivec3(((_e32 - 7 * (_e32 / 7)) - 3), ((_e39 - 7 * (_e39 / 7)) - 3), ((dims_6 == 2) ? 0 : ((_e44 / 49) - 3))));
            Vec _e55 = op_add(_e16, _e54);
            Vec _e56 = wrap(_e55, period_6);
            S1_Wide _e57 = hash(_e56, seed_3);
            S1_Wide _e58 = one();
            Vec _e59 = op_mul(_e55, _e58);
            S1_Wide _e63 = whole((_e57.low & 65535u));
            S1_Wide _e67 = whole((_e57.low >> 16u));
            S1_Wide _e71 = whole((_e57.high & 65535u));
            Vec _e72 = vec(_e63, _e67, _e71);
            Vec _e73 = op_add(_e59, _e72);
            Vec _e74 = op_sub(_e73, p_2);
            Vec _e75 = flat_(_e74, dims_6);
            S1_Wide _e76 = dot_(_e75, _e75);
            S1_Wide _e77 = first;
            bool _e78 = op_less(_e76, _e77);
            if (_e78) {
                S1_Wide _e79 = first;
                second = _e79;
                first = _e76;
            } else {
                S1_Wide _e80 = second;
                bool _e81 = op_less(_e76, _e80);
                if (_e81) {
                    second = _e76;
                }
            }
        }
    }
    S1_Wide _e86 = whole(0u);
    S1_Wide _e87 = first;
    S1_Wide _e88 = second;
    Vec _e89 = vec(_e88, _e86, _e86);
    return Sample(_e87, _e89, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide seed_for(S1_Wide seed_4, S1_Wide domain, uint number) {
    S1_Wide _e3 = golden();
    S1_Wide _e4 = wide_op_add(seed_4, _e3);
    S1_Wide _e5 = mixed(_e4);
    S1_Wide _e6 = mixed(domain);
    S1_Wide _e7 = differing(_e5, _e6);
    S1_Wide _e8 = whole(number);
    S1_Wide _e11 = bits(3518319154u, 3516067075u);
    S1_Wide _e12 = wide_op_add(_e8, _e11);
    S1_Wide _e13 = mixed(_e12);
    S1_Wide _e14 = differing(_e7, _e13);
    S1_Wide _e15 = mixed(_e14);
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool far(S1_Wide a_30, S1_Wide limit) {
    bool local_5 = false;
    bool _e2 = op_less(limit, a_30);
    if (!(_e2)) {
        S1_Wide _e6 = wide_op_neg(limit);
        bool _e7 = op_less(a_30, _e6);
        local_5 = _e7;
    } else {
        local_5 = true;
    }
    bool _e9 = local_5;
    return _e9;
}

)"),
NEMI_COMPUTE_GLSL(R"(Moved product(S1_Wide a_31, S1_Wide b_12) {
    bool local_6 = false;
    S1_Wide _e4 = bits(64u, 0u);
    bool _e5 = far(a_31, _e4);
    if (!(_e5)) {
        bool _e9 = far(b_12, _e4);
        local_6 = _e9;
    } else {
        local_6 = true;
    }
    bool _e11 = local_6;
    if (_e11) {
        S1_Wide _e13 = whole(0u);
        return Moved(_e13, false);
    }
    S1_Wide _e17 = over(a_31, 16u);
    S1_Wide _e18 = wide_op_mul(_e17, b_12);
    S1_Wide _e19 = one();
    S1_Wide _e20 = wide_op_mul(_e17, _e19);
    S1_Wide _e21 = wide_op_sub(a_31, _e20);
    S1_Wide _e22 = wide_op_mul(_e21, b_12);
    S1_Wide _e24 = over(_e22, 16u);
    S1_Wide _e25 = wide_op_add(_e18, _e24);
    return Moved(_e25, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(Row moves(Vec slope_1, S1_Wide strength, Vec own) {
    Moved _e4 = product(slope_1.x, strength);
    Moved _e6 = product(slope_1.y, strength);
    Moved _e8 = product(slope_1.z, strength);
    Vec _e12 = vec(_e4.by, _e6.by, _e8.by);
    Vec _e13 = op_add(_e12, own);
    return Row(_e13, ((_e4.ok && _e6.ok) && _e8.ok));
}

)"),
NEMI_COMPUTE_GLSL(R"(Sample simplex(Vec p_3, S1_Wide seed_5, int dims_7) {
    S1_Wide shift = S1_Wide(0u, 0u);
    ivec3 never = ivec3(0, 0, 0);
    bool _e7 = valid(p_3, never);
    if (!(_e7)) {
        Sample _e9 = nothing();
        return _e9;
    }
    S1_Wide _e10 = sum(p_3);
    uint _e11 = skew_up(dims_7);
    S1_Wide _e12 = whole(_e11);
    S1_Wide _e13 = wide_op_mul(_e10, _e12);
    S1_Wide _e15 = down(_e13, 16u);
    shift = _e15;
    if ((dims_7 == 3)) {
        S1_Wide _e20 = quotient(_e13, 3u);
        shift = _e20;
        S1_Wide _e21 = shift;
        S1_Wide _e23 = whole(3u);
        S1_Wide _e24 = wide_op_mul(_e21, _e23);
        S1_Wide _e25 = wide_op_sub(_e13, _e24);
        bool _e26 = is_negative(_e25);
        if (_e26) {
            S1_Wide _e27 = shift;
            S1_Wide _e29 = whole(1u);
            S1_Wide _e30 = wide_op_sub(_e27, _e29);
            shift = _e30;
        }
    }
    S1_Wide _e31 = shift;
    S1_Wide _e32 = shift;
    S1_Wide _e33 = shift;
    Vec _e34 = vec(_e31, _e32, _e33);
    Vec _e35 = op_add(p_3, _e34);
    Vec _e36 = flat_(_e35, dims_7);
    Sample _e37 = simplex_at(_e36, seed_5, never, dims_7);
    return _e37;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide fade_of(S1_Wide t) {
    S1_Wide _e1 = wide_op_mul(t, t);
    S1_Wide _e3 = over(_e1, 16u);
    S1_Wide _e5 = whole(196608u);
    S1_Wide _e6 = wide_op_add(t, t);
    S1_Wide _e7 = wide_op_sub(_e5, _e6);
    S1_Wide _e8 = wide_op_mul(_e3, _e7);
    S1_Wide _e10 = over(_e8, 16u);
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide slope_of(S1_Wide t_1) {
    S1_Wide _e2 = whole(6u);
    S1_Wide _e3 = wide_op_mul(_e2, t_1);
    S1_Wide _e4 = one();
    S1_Wide _e5 = wide_op_sub(_e4, t_1);
    S1_Wide _e6 = wide_op_mul(_e3, _e5);
    S1_Wide _e8 = over(_e6, 16u);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide between(S1_Wide a_32, S1_Wide b_13, S1_Wide t_2) {
    S1_Wide _e3 = wide_op_sub(b_13, a_32);
    S1_Wide _e4 = wide_op_mul(_e3, t_2);
    S1_Wide _e6 = over(_e4, 16u);
    S1_Wide _e7 = wide_op_add(a_32, _e6);
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(Sample blend(Sample a_33, Sample b_14, S1_Wide fade, S1_Wide slope_2, int axis) {
    Vec s = Vec(S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u));
    S1_Wide _e9 = between(a_33.slope.x, b_14.slope.x, fade);
    S1_Wide _e14 = between(a_33.slope.y, b_14.slope.y, fade);
    S1_Wide _e19 = between(a_33.slope.z, b_14.slope.z, fade);
    Vec _e20 = vec(_e9, _e14, _e19);
    s = _e20;
    S1_Wide _e24 = wide_op_sub(b_14.value, a_33.value);
    S1_Wide _e25 = wide_op_mul(_e24, slope_2);
    S1_Wide _e27 = over(_e25, 16u);
    S1_Wide _e29 = whole(0u);
    if ((axis == 0)) {
        Vec _e32 = s;
        Vec _e33 = vec(_e27, _e29, _e29);
        Vec _e34 = op_add(_e32, _e33);
        s = _e34;
    }
    if ((axis == 1)) {
        Vec _e37 = s;
        Vec _e38 = vec(_e29, _e27, _e29);
        Vec _e39 = op_add(_e37, _e38);
        s = _e39;
    }
    if ((axis == 2)) {
        Vec _e42 = s;
        Vec _e43 = vec(_e29, _e29, _e27);
        Vec _e44 = op_add(_e42, _e43);
        s = _e44;
    }
    S1_Wide _e47 = between(a_33.value, b_14.value, fade);
    Vec _e48 = s;
    return Sample(_e47, _e48, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(Sample corner(Lattice l, ivec3 period_7, ivec3 at) {
    Vec _e3 = vec_of(at);
    Vec _e5 = op_add(l.cell, _e3);
    Vec _e6 = wrap(_e5, period_7);
    S1_Wide _e8 = hash(_e6, l.seed);
    if (!(l.gradients)) {
        S1_Wide _e12 = bits_down(_e8, 47u);
        S1_Wide _e13 = one();
        S1_Wide _e14 = wide_op_sub(_e12, _e13);
        Sample _e15 = nothing();
        return Sample(_e14, _e15.slope, true);
    }
    ivec3 _e20 = gradient(_e8, l.dims);
    Vec _e21 = vec_of(_e20);
    S1_Wide _e23 = one();
    Vec _e24 = op_mul(_e3, _e23);
    Vec _e25 = op_sub(l.fraction, _e24);
    S1_Wide _e26 = dot_(_e21, _e25);
    S1_Wide _e28 = over(_e26, 16u);
    return Sample(_e28, _e21, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(Sample lattice(Vec p_4, S1_Wide seed_6, ivec3 period_8, bool gradients, int dims_8) {
    Sample first_1 = Sample(S1_Wide(0u, 0u), Vec(S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u)), false);
    Sample plane = Sample(S1_Wide(0u, 0u), Vec(S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u)), false);
    int k_4 = 0;
    bool _e5 = valid(p_4, period_8);
    if (!(_e5)) {
        Sample _e7 = nothing();
        return _e7;
    }
    S1_Wide _e10 = down(p_4.x, 16u);
    S1_Wide _e13 = down(p_4.y, 16u);
    S1_Wide _e16 = down(p_4.z, 16u);
    Vec _e17 = vec(_e10, _e13, _e16);
    S1_Wide _e18 = one();
    Vec _e19 = op_mul(_e17, _e18);
    Vec _e20 = op_sub(p_4, _e19);
    S1_Wide _e22 = fade_of(_e20.x);
    S1_Wide _e24 = fade_of(_e20.y);
    S1_Wide _e26 = fade_of(_e20.z);
    Vec _e27 = vec(_e22, _e24, _e26);
    S1_Wide _e29 = slope_of(_e20.x);
    S1_Wide _e31 = slope_of(_e20.y);
    S1_Wide _e33 = slope_of(_e20.z);
    Vec _e34 = vec(_e29, _e31, _e33);
    Lattice l_5_ = Lattice(_e17, _e20, _e27, _e34, seed_6, gradients, dims_8);
    Sample _e36 = nothing();
    first_1 = _e36;
    Sample _e38 = nothing();
    plane = _e38;
    int k_end4_ = ((dims_8 == 2) ? 2 : 4);
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e90 = k_4;
            k_4 = (_e90 + 1);
        }
        loop_init_3 = false;
        int _e47 = k_4;
        if ((_e47 < k_end4_)) {
        } else {
            break;
        }
        {
            int _e49 = k_4;
            int y_7_ = (_e49 & 1);
            int _e52 = k_4;
            int z_8_ = (_e52 >> 1u);
            Sample _e57 = corner(l_5_, period_8, ivec3(0, y_7_, z_8_));
            Sample _e60 = corner(l_5_, period_8, ivec3(1, y_7_, z_8_));
            Sample _e66 = blend(_e57, _e60, l_5_.fade.x, l_5_.slope.x, 0);
            int _e67 = k_4;
            if (((_e67 & 1) == 0)) {
                first_1 = _e66;
                continue;
            }
            Sample _e72 = first_1;
            Sample _e78 = blend(_e72, _e66, l_5_.fade.y, l_5_.slope.y, 1);
            int _e79 = k_4;
            if ((_e79 == 1)) {
                plane = _e78;
            } else {
                Sample _e82 = plane;
                Sample _e88 = blend(_e82, _e78, l_5_.fade.z, l_5_.slope.z, 2);
                plane = _e88;
            }
        }
    }
    Sample _e92 = plane;
    return _e92;
}

)"),
NEMI_COMPUTE_GLSL(R"(Vec op_neg(Vec a_34) {
    S1_Wide _e2 = wide_op_neg(a_34.x);
    S1_Wide _e4 = wide_op_neg(a_34.y);
    S1_Wide _e6 = wide_op_neg(a_34.z);
    Vec _e7 = vec(_e2, _e4, _e6);
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(Sample shaped(Sample s_1, uint mode) {
    S1_Wide value_1 = S1_Wide(0u, 0u);
    Vec slope_3 = Vec(S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u));
    if ((mode == 0u)) {
        return s_1;
    }
    S1_Wide _e5 = size(s_1.value);
    value_1 = _e5;
    slope_3 = s_1.slope;
    bool _e10 = is_negative(s_1.value);
    if (_e10) {
        Vec _e11 = slope_3;
        Vec _e12 = op_neg(_e11);
        slope_3 = _e12;
    }
    S1_Wide a_9_ = s_1.value;
    if (((a_9_.low | a_9_.high) == 0u)) {
        Sample _e19 = nothing();
        slope_3 = _e19.slope;
    }
    if ((mode == 3u)) {
        S1_Wide _e23 = value_1;
        S1_Wide _e24 = value_1;
        S1_Wide _e25 = wide_op_add(_e23, _e24);
        S1_Wide _e26 = one();
        S1_Wide _e27 = wide_op_sub(_e25, _e26);
        value_1 = _e27;
        Vec _e28 = slope_3;
        Vec _e29 = slope_3;
        Vec _e30 = op_add(_e28, _e29);
        slope_3 = _e30;
    }
    if ((mode == 2u)) {
        S1_Wide _e33 = value_1;
        S1_Wide _e34 = one();
        bool _e35 = op_less(_e33, _e34);
        if (_e35) {
            S1_Wide _e36 = one();
            S1_Wide _e37 = value_1;
            S1_Wide _e38 = wide_op_sub(_e36, _e37);
            value_1 = _e38;
            Vec _e39 = slope_3;
            Vec _e40 = op_neg(_e39);
            slope_3 = _e40;
        } else {
            S1_Wide _e42 = whole(0u);
            value_1 = _e42;
            Sample _e43 = nothing();
            slope_3 = _e43.slope;
        }
    }
    S1_Wide _e45 = value_1;
    Vec _e46 = slope_3;
    return Sample(_e45, _e46, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(Sample fractal(Vec at_1, S1_Wide seed_7, ivec3 repeat, uvec4 options, uvec4 bound, int dims_9) {
    Vec p_5 = Vec(S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u));
    ivec3 period_9 = ivec3(0);
    S1_Wide total = S1_Wide(0u, 0u);
    S1_Wide weight = S1_Wide(0u, 0u);
    S1_Wide frequency = S1_Wide(0u, 0u);
    S1_Wide value_2 = S1_Wide(0u, 0u);
    Vec slope_4 = Vec(S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u));
    int i_2 = 0;
    S1_Wide own_1 = S1_Wide(0u, 0u);
    Sample s_2 = Sample(S1_Wide(0u, 0u), Vec(S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u)), false);
    bool local_7 = false;
    bool local_8 = false;
    bool _e6 = valid(at_1, repeat);
    if (!(_e6)) {
        Sample _e8 = nothing();
        return _e8;
    }
    S1_Wide _e10 = whole(options.y);
    uint basis = (options.w & 255u);
    S1_Wide _e16 = bits(bound.y, bound.x);
    p_5 = at_1;
    period_9 = repeat;
    S1_Wide _e20 = whole(0u);
    total = _e20;
    S1_Wide _e22 = one();
    weight = _e22;
    S1_Wide _e25 = whole(1u);
    frequency = _e25;
    S1_Wide _e28 = whole(0u);
    value_2 = _e28;
    S1_Wide _e30 = value_2;
    S1_Wide _e31 = value_2;
    S1_Wide _e32 = value_2;
    Vec _e33 = vec(_e30, _e31, _e32);
    slope_4 = _e33;
    int i_end10_ = int(options.x);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e131 = i_2;
            i_2 = (_e131 + 1);
        }
        loop_init_4 = false;
        int _e39 = i_2;
        if ((_e39 < i_end10_)) {
        } else {
            break;
        }
        {
            own_1 = seed_7;
            int _e42 = i_2;
            if ((_e42 != 0)) {
                S1_Wide _e47 = bits(1313818963u, 1162232397u);
                int _e48 = i_2;
                S1_Wide _e50 = seed_for(seed_7, _e47, uint(_e48));
                own_1 = _e50;
            }
            Sample _e51 = nothing();
            s_2 = _e51;
            if ((basis == 2u)) {
                Vec _e55 = p_5;
                S1_Wide _e56 = own_1;
                Sample _e57 = simplex(_e55, _e56, dims_9);
                s_2 = _e57;
            } else {
                Vec _e58 = p_5;
                S1_Wide _e59 = own_1;
                ivec3 _e60 = period_9;
                Sample _e63 = lattice(_e58, _e59, _e60, (basis == 1u), dims_9);
                s_2 = _e63;
            }
            bool _e65 = s_2.ok;
            if (!(_e65)) {
                Sample _e67 = s_2;
                return _e67;
            }
            Sample _e68 = s_2;
            Sample _e72 = shaped(_e68, (options.w >> 8u));
            s_2 = _e72;
            S1_Wide _e73 = value_2;
            S1_Wide _e75 = s_2.value;
            S1_Wide _e76 = weight;
            S1_Wide _e77 = wide_op_mul(_e75, _e76);
            S1_Wide _e78 = wide_op_add(_e73, _e77);
            value_2 = _e78;
            Vec _e79 = slope_4;
            Vec _e81 = s_2.slope;
            S1_Wide _e82 = frequency;
            Vec _e83 = op_mul(_e81, _e82);
            S1_Wide _e84 = weight;
            Vec _e85 = op_mul(_e83, _e84);
            Vec _e86 = op_add(_e79, _e85);
            slope_4 = _e86;
            S1_Wide _e87 = total;
            S1_Wide _e88 = weight;
            S1_Wide _e89 = wide_op_add(_e87, _e88);
            total = _e89;
            int _e90 = i_2;
            if (((uint(_e90) + 1u) == options.x)) {
                break;
            }
            S1_Wide _e96 = frequency;
            S1_Wide _e97 = wide_op_mul(_e96, _e10);
            frequency = _e97;
            S1_Wide _e99 = p_5.x;
            bool _e100 = far(_e99, _e16);
            if (!(_e100)) {
                S1_Wide _e105 = p_5.y;
                bool _e106 = far(_e105, _e16);
                local_7 = _e106;
            } else {
                local_7 = true;
            }
            bool _e108 = local_7;
            if (!(_e108)) {
                S1_Wide _e113 = p_5.z;
                bool _e114 = far(_e113, _e16);
                local_8 = _e114;
            } else {
                local_8 = true;
            }
            bool _e116 = local_8;
            if (_e116) {
                Sample _e117 = nothing();
                return _e117;
            }
            Vec _e118 = p_5;
            Vec _e119 = op_mul(_e118, _e10);
            p_5 = _e119;
            ivec3 _e120 = period_9;
            period_9 = (_e120 * int(options.y));
            S1_Wide _e124 = weight;
            S1_Wide _e126 = whole(options.z);
            S1_Wide _e127 = wide_op_mul(_e124, _e126);
            S1_Wide _e129 = over(_e127, 16u);
            weight = _e129;
        }
    }
    Vec a_11_ = slope_4;
    uint n_12_ = total.low;
    S1_Wide _e136 = value_2;
    uint _e138 = total.low;
    S1_Wide _e139 = quotient(_e136, _e138);
    S1_Wide _e141 = quotient(a_11_.x, n_12_);
    S1_Wide _e143 = quotient(a_11_.y, n_12_);
    S1_Wide _e145 = quotient(a_11_.z, n_12_);
    Vec _e146 = vec(_e141, _e143, _e145);
    return Sample(_e139, _e146, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(Row times(S1_Wide a_35, Vec row) {
    Moved _e3 = product(a_35, row.x);
    Moved _e5 = product(a_35, row.y);
    Moved _e7 = product(a_35, row.z);
    Vec _e11 = vec(_e3.by, _e5.by, _e7.by);
    return Row(_e11, ((_e3.ok && _e5.ok) && _e7.ok));
}

)"),
NEMI_COMPUTE_GLSL(R"(Sample noise(Vec p_6, Params params, int dims_10) {
    Sample x_2 = Sample(S1_Wide(0u, 0u), Vec(S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u)), false);
    Sample y_1 = Sample(S1_Wide(0u, 0u), Vec(S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u)), false);
    Sample z_1 = Sample(S1_Wide(0u, 0u), Vec(S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u)), false);
    Sample last = Sample(S1_Wide(0u, 0u), Vec(S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u)), false);
    Vec from = Vec(S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u));
    Vec move_x = Vec(S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u));
    Vec move_y = Vec(S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u));
    Vec move_z = Vec(S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u));
    int round_ = 0;
    bool local_9 = false;
    bool local_10 = false;
    uvec4 options_1 = uvec4(0u);
    uvec4 bound_1 = uvec4(0u);
    S1_Wide own_2 = S1_Wide(0u, 0u);
    bool local_11 = false;
    bool local_12 = false;
    S1_Wide _e7 = bits(params.seed.y, params.seed.x);
    ivec3 period_10 = params.period.xyz;
    uint kind_14_ = params.info.y;
    if ((kind_14_ == 3u)) {
        Sample _e14 = simplex_on_cubes(p_6, _e7, period_10, dims_10);
        return _e14;
    }
    if ((kind_14_ == 6u)) {
        Sample _e17 = cells(p_6, _e7, period_10, dims_10);
        return _e17;
    }
    bool _e18 = valid(p_6, period_10);
    if (!(_e18)) {
        Sample _e20 = nothing();
        return _e20;
    }
    S1_Wide _e22 = whole(0u);
    Sample _e23 = nothing();
    x_2 = _e23;
    Sample _e25 = nothing();
    y_1 = _e25;
    Sample _e27 = nothing();
    z_1 = _e27;
    Sample _e29 = nothing();
    last = _e29;
    from = p_6;
    Vec _e32 = vec(_e22, _e22, _e22);
    move_x = _e32;
    Vec _e34 = move_x;
    move_y = _e34;
    Vec _e36 = move_x;
    move_z = _e36;
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e210 = round_;
            round_ = (_e210 + 1);
        }
        loop_init_5 = false;
        int _e41 = round_;
        if ((_e41 < 4)) {
        } else {
            break;
        }
        {
            int _e43 = round_;
            if ((_e43 < 3)) {
                int _e48 = round_;
                if (!((_e48 >= dims_10))) {
                    local_10 = !(((((kind_14_ == 5u) && (params.warp.x != 0)) || ((kind_14_ == 7u) && (dims_10 == 3))) || (kind_14_ == 8u)));
                } else {
                    local_10 = true;
                }
                bool _e71 = local_10;
                local_9 = _e71;
            } else {
                local_9 = false;
            }
            bool _e73 = local_9;
            if (_e73) {
                continue;
            }
            int _e74 = round_;
            if (((_e74 == 3) && ((kind_14_ == 8u) || ((kind_14_ == 7u) && (dims_10 == 3))))) {
                break;
            }
            options_1 = params.carrier;
            bound_1 = params.carrier_limit;
            own_2 = _e7;
            int _e91 = round_;
            if ((_e91 < 3)) {
                if ((kind_14_ == 5u)) {
                    options_1 = params.displacement;
                    bound_1 = params.displacement_limit;
                    S1_Wide _e100 = bits(1313818963u, 1163346258u);
                    S1_Wide _e102 = seed_for(_e7, _e100, 0u);
                    own_2 = _e102;
                }
                S1_Wide _e103 = own_2;
                S1_Wide _e106 = bits(1313818963u, 1163281731u);
                int _e107 = round_;
                S1_Wide _e109 = seed_for(_e103, _e106, uint(_e107));
                own_2 = _e109;
            }
            if ((kind_14_ < 3u)) {
                options_1 = uvec4(1u, 1u, 0u, kind_14_);
            }
            int _e116 = round_;
            if ((((_e116 == 3) && (kind_14_ == 5u)) && (params.warp.x != 0))) {
                S1_Wide _e129 = wide(params.warp.x);
                S1_Wide _e131 = whole(524288u);
                S1_Wide _e133 = x_2.value;
                bool _e134 = far(_e133, _e131);
                if (!(_e134)) {
                    S1_Wide _e139 = y_1.value;
                    bool _e140 = far(_e139, _e131);
                    local_11 = _e140;
                } else {
                    local_11 = true;
                }
                bool _e142 = local_11;
                if (!(_e142)) {
                    S1_Wide _e147 = z_1.value;
                    bool _e148 = far(_e147, _e131);
                    local_12 = _e148;
                } else {
                    local_12 = true;
                }
                bool _e150 = local_12;
                if (_e150) {
                    Sample _e151 = nothing();
                    return _e151;
                }
                Vec _e153 = x_2.slope;
                S1_Wide _e154 = one();
                Vec _e155 = vec(_e154, _e22, _e22);
                Row _e156 = moves(_e153, _e129, _e155);
                Vec _e158 = y_1.slope;
                S1_Wide _e159 = one();
                Vec _e160 = vec(_e22, _e159, _e22);
                Row _e161 = moves(_e158, _e129, _e160);
                Vec _e163 = z_1.slope;
                S1_Wide _e164 = one();
                Vec _e165 = vec(_e22, _e22, _e164);
                Row _e166 = moves(_e163, _e129, _e165);
                if (((!(_e156.ok) || !(_e161.ok)) || !(_e166.ok))) {
                    Sample _e175 = nothing();
                    return _e175;
                }
                move_x = _e156.v;
                move_y = _e161.v;
                move_z = _e166.v;
                S1_Wide _e180 = x_2.value;
                S1_Wide _e182 = y_1.value;
                S1_Wide _e184 = z_1.value;
                Vec _e185 = vec(_e180, _e182, _e184);
                Vec _e186 = op_mul(_e185, _e129);
                Vec _e188 = vec_over(_e186, 16u);
                Vec _e189 = op_add(p_6, _e188);
                from = _e189;
            }
            Vec _e190 = from;
            S1_Wide _e191 = own_2;
            uvec4 _e192 = options_1;
            uvec4 _e193 = bound_1;
            Sample _e194 = fractal(_e190, _e191, period_10, _e192, _e193, dims_10);
            if (!(_e194.ok)) {
                return _e194;
            }
            int _e197 = round_;
            if ((_e197 == 0)) {
                x_2 = _e194;
            }
            int _e200 = round_;
            if ((_e200 == 1)) {
                y_1 = _e194;
            }
            int _e203 = round_;
            if ((_e203 == 2)) {
                z_1 = _e194;
            }
            int _e206 = round_;
            if ((_e206 == 3)) {
                last = _e194;
            }
        }
    }
    if ((kind_14_ == 8u)) {
        S1_Wide _e215 = x_2.value;
        S1_Wide _e217 = y_1.value;
        S1_Wide _e219 = z_1.value;
        Vec _e220 = vec(_e215, _e217, _e219);
        return Sample(_e22, _e220, true);
    }
    if ((kind_14_ == 7u)) {
        if ((dims_10 == 2)) {
            S1_Wide _e229 = last.slope.y;
            S1_Wide _e232 = last.slope.x;
            S1_Wide _e233 = wide_op_neg(_e232);
            Vec _e234 = vec(_e229, _e233, _e22);
            return Sample(_e22, _e234, true);
        }
        S1_Wide _e239 = z_1.slope.y;
        S1_Wide _e242 = y_1.slope.z;
        S1_Wide _e243 = wide_op_sub(_e239, _e242);
        S1_Wide _e246 = x_2.slope.z;
        S1_Wide _e249 = z_1.slope.x;
        S1_Wide _e250 = wide_op_sub(_e246, _e249);
        S1_Wide _e253 = y_1.slope.x;
        S1_Wide _e256 = x_2.slope.y;
        S1_Wide _e257 = wide_op_sub(_e253, _e256);
        Vec _e258 = vec(_e243, _e250, _e257);
        return Sample(_e22, _e258, true);
    }
    if (((kind_14_ != 5u) || (params.warp.x == 0))) {
        Sample _e268 = last;
        return _e268;
    }
    S1_Wide _e271 = last.slope.x;
    Vec _e272 = move_x;
    Row _e273 = times(_e271, _e272);
    S1_Wide _e276 = last.slope.y;
    Vec _e277 = move_y;
    Row _e278 = times(_e276, _e277);
    S1_Wide _e281 = last.slope.z;
    Vec _e282 = move_z;
    Row _e283 = times(_e281, _e282);
    if (((!(_e273.ok) || !(_e278.ok)) || !(_e283.ok))) {
        Sample _e292 = nothing();
        return _e292;
    }
    S1_Wide _e294 = last.value;
    Vec _e297 = op_add(_e273.v, _e278.v);
    Vec _e299 = op_add(_e297, _e283.v);
    Vec _e300 = flat_(_e299, dims_10);
    return Sample(_e294, _e300, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(void write_buf0_(uint i_3, Sample s_3) {
    Sample r_1 = Sample(S1_Wide(0u, 0u), Vec(S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u)), false);
    r_1 = s_3;
    if (!(s_3.ok)) {
        Sample _e5 = nothing();
        r_1 = _e5;
    }
    bool _e13 = r_1.ok;
    b_out[(5u * i_3)] = uvec2((_e13 ? 1u : 0u), 0u);
    S1_Wide _e24 = r_1.value;
    uvec2 _e25 = words(_e24);
    b_out[((5u * i_3) + 1u)] = _e25;
    S1_Wide _e34 = r_1.slope.x;
    uvec2 _e35 = words(_e34);
    b_out[((5u * i_3) + 2u)] = _e35;
    S1_Wide _e44 = r_1.slope.y;
    uvec2 _e45 = words(_e44);
    b_out[((5u * i_3) + 3u)] = _e45;
    S1_Wide _e54 = r_1.slope.z;
    uvec2 _e55 = words(_e54);
    b_out[((5u * i_3) + 4u)] = _e55;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    Params params_1 = b_params;
    uint i_5 = id.x;
    if ((i_5 >= params_1.info.x)) {
        return;
    }
    uvec2 x_3 = b_points[(3u * i_5)];
    uvec2 y_2 = b_points[((3u * i_5) + 1u)];
    S1_Wide _e21 = bits(x_3.y, x_3.x);
    S1_Wide _e24 = bits(y_2.y, y_2.x);
    S1_Wide _e26 = whole(0u);
    Vec _e27 = vec(_e21, _e24, _e26);
    Sample _e29 = noise(_e27, params_1, 2);
    write_buf0_(i_5, _e29);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void write_buf0_res(uint i_4, Sample s_4) {
    Sample r_2 = Sample(S1_Wide(0u, 0u), Vec(S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u)), false);
    r_2 = s_4;
    if (!(s_4.ok)) {
        Sample _e5 = nothing();
        r_2 = _e5;
    }
    bool _e13 = r_2.ok;
    b_out[(5u * i_4)] = uvec2((_e13 ? 1u : 0u), 0u);
    S1_Wide _e24 = r_2.value;
    uvec2 _e25 = words(_e24);
    b_out[((5u * i_4) + 1u)] = _e25;
    S1_Wide _e34 = r_2.slope.x;
    uvec2 _e35 = words(_e34);
    b_out[((5u * i_4) + 2u)] = _e35;
    S1_Wide _e44 = r_2.slope.y;
    uvec2 _e45 = words(_e44);
    b_out[((5u * i_4) + 3u)] = _e45;
    S1_Wide _e54 = r_2.slope.z;
    uvec2 _e55 = words(_e54);
    b_out[((5u * i_4) + 4u)] = _e55;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    Params params_1 = b_params;
    uint i_5 = id_1.x;
    if ((i_5 >= params_1.info.x)) {
        return;
    }
    uvec2 x_3 = b_points[(3u * i_5)];
    uvec2 y_2 = b_points[((3u * i_5) + 1u)];
    uvec2 z_2 = b_points[((3u * i_5) + 2u)];
    S1_Wide _e28 = bits(x_3.y, x_3.x);
    S1_Wide _e31 = bits(y_2.y, y_2.x);
    S1_Wide _e34 = bits(z_2.y, z_2.x);
    Vec _e35 = vec(_e28, _e31, _e34);
    Sample _e37 = noise(_e35, params_1, 3);
    write_buf0_res(i_5, _e37);
    return;
}

)")};

inline Kernel onPlane() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65}), 2};
}

inline Kernel inSpace() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 74}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 66, 67}), 2};
}

} // namespace nemi::compute::noise
