// Made by tools/fledge/shaders.py from liqua.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::liqua {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Number {
    float v;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three three(S1_Number x, S1_Number y, S1_Number z) {
    return S1_Three{x, y, z};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool op_less(S1_Number a, S1_Number b) {
    return a.v < b.v;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number whole(int n) {
    return S1_Number{float(n)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number pick(uint4 words, uint k) {
    return S1_Number{as_type<float>(words[int(k % 4u)])};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint vector(uint k) {
    return k / 4u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int floor_int(S1_Number a) {
    return int(floor(a.v));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three nothing() {
    return three(whole(0), whole(0), whole(0));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_add(S1_Number a, S1_Number b) {
    return S1_Number{a.v + b.v};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three number_op_add(S1_Three a, S1_Three b) {
    return three(op_add(a.x, b.x), op_add(a.y, b.y), op_add(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number within(S1_Number x, S1_Number low, S1_Number high) {
    if (op_less(x, low)) {
        return low;
    }
    if (op_less(high, x)) {
        return high;
    }
    return x;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_sub(S1_Number a, S1_Number b) {
    return S1_Number{a.v - b.v};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_mul(S1_Number a, S1_Number b) {
    return S1_Number{a.v * b.v};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_div(S1_Number a, S1_Number b) {
    if (b.v == 0.0f) {
        if (a.v >= 0.0f) {
            return S1_Number{3.402823e38f};
        }
        return S1_Number{-3.402823e38f};
    }
    return S1_Number{a.v / b.v};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number root(S1_Number a) {
    if (a.v <= 0.0f) {
        return S1_Number{0.0f};
    }
    return S1_Number{sqrt(a.v)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three number_op_mul(S1_Three a, S1_Number n) {
    return three(op_mul(a.x, n), op_mul(a.y, n), op_mul(a.z, n));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_buf0(device uint* words, uint k, S1_Number a) {
    float v = a.v;
    words[k] = as_type<uint>(v);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store3_buf1(device uint* words, uint k, S1_Three a) {
    store_buf0(words, k * 3u, a.x);
    store_buf0(words, (k * 3u) + 1u, a.y);
    store_buf0(words, (k * 3u) + 2u, a.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number setting_buf2(constant uint4* c, int k) {
    return pick(c[2u + vector(uint(k))], uint(k));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three setting3_buf3(constant uint4* c, int k) {
    return three(setting_buf2(c, k), setting_buf2(c, k + 1), setting_buf2(c, k + 2));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three clamped_buf4(constant uint4* c, S1_Three p) {
    S1_Three low = setting3_buf3(c, 11);
    S1_Three high = setting3_buf3(c, 14);
    S1_Three q = three(within(p.x, low.x, high.x), within(p.y, low.y, high.y), within(p.z, low.z, high.z));
    S1_Number round_ = setting_buf2(c, 125);
    if (op_less(whole(0), round_)) {
        S1_Number radius = setting_buf2(c, 41);
        S1_Number floor_ = op_add(setting_buf2(c, 127), radius);
        if (op_less(q.y, floor_)) {
            q.y = floor_;
        }
        if (op_less(q.y, setting_buf2(c, 126))) {
            S1_Number x = setting_buf2(c, 123);
            S1_Number z = setting_buf2(c, 124);
            S1_Number dx = op_sub(q.x, x);
            S1_Number dz = op_sub(q.z, z);
            S1_Number r2 = op_add(op_mul(dx, dx), op_mul(dz, dz));
            S1_Number most = op_sub(round_, radius);
            if (op_less(op_mul(most, most), r2)) {
                S1_Number part = op_div(most, root(r2));
                q.x = op_add(x, op_mul(dx, part));
                q.z = op_add(z, op_mul(dz, part));
            }
        }
    }
    return q;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_buf5(device uint* words, uint k, S1_Number a) {
    float v = a.v;
    words[k] = as_type<uint>(v);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void put3_buf6(device uint* words, uint k, S1_Three a) {
    store_buf5(words, k, a.x);
    store_buf5(words, k + 1u, a.y);
    store_buf5(words, k + 2u, a.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf7(device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three at3_buf8(device uint* words, uint k) {
    return three(load_buf7(words, k), load_buf7(words, k + 1u), load_buf7(words, k + 2u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number material_buf9(constant uint4* c, int m, int k) {
    return setting_buf2(c, 43 + m * 10 + k);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool frozen_buf10(constant uint4* c, int m, S1_Number temperature) {
    return op_less(whole(0), material_buf9(c, m, 9)) && op_less(temperature, material_buf9(c, m, 7));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* state [[buffer(0)]], device uint* pred [[buffer(1)]], device int4* points [[buffer(2)]], constant uint4* c [[buffer(8)]]) {
    uint i = id.x;
    if (i >= c[0].x) {
        return;
    }
    S1_Three x = at3_buf8(state, i * 8u);
    S1_Three q = x;
    if (frozen_buf10(c, floor_int(load_buf7(state, (i * 8u) + 7u)), load_buf7(state, (i * 8u) + 6u))) {
        put3_buf6(state, (i * 8u) + 3u, nothing());
    } else {
        S1_Three v = number_op_add(at3_buf8(state, (i * 8u) + 3u), setting3_buf3(c, 8));
        put3_buf6(state, (i * 8u) + 3u, v);
        q = clamped_buf4(c, number_op_add(x, number_op_mul(v, setting_buf2(c, 4))));
    }
    store3_buf1(pred, i, q);
    S1_Number g = whole(4096);
    points[i] = int4(floor_int(op_mul(q.x, g)), floor_int(op_mul(q.y, g)), floor_int(op_mul(q.z, g)), 0);
}

)"),
NEMI_MSL_SOURCE(R"(struct S1_Number {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct S2_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1__Parts {
    S1_Number q;
    S1_Number r;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number _number(uint low, uint high) {
    return S1_Number{low, high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool op_less(S1_Number a, S1_Number b) {
    if (a.high != b.high) {
        return int(a.high) < int(b.high);
    }
    return a.low < b.low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number whole(int n) {
    return _number(uint(n) << 16, uint(n >> 16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number pick(uint4 words, uint k) {
    if ((k % 2u) == 0u) {
        return _number(words.x, words.y);
    }
    return _number(words.z, words.w);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint vector(uint k) {
    return k / 2u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int floor_int(S1_Number a) {
    return int((a.low >> 16) | (a.high << 16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_add(S1_Number a, S1_Number b) {
    uint low = a.low + b.low;
    return _number(low, (a.high + b.high) + select(uint(0), uint(1), low < a.low));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_sub(S1_Number a, S1_Number b) {
    return _number(a.low - b.low, (a.high - b.high) - select(uint(0), uint(1), a.low < b.low));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool _negative(S1_Number a) {
    return int(a.high) < 0;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_neg(S1_Number a) {
    return op_sub(_number(uint(0), uint(0)), a);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number _size(S1_Number a) {
    if (_negative(a)) {
        return op_neg(a);
    }
    return a;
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
    uint middle = ((p00 >> 16) + (p01 & 65535u)) + (p10 & 65535u);
    return S2_Wide{(p00 & 65535u) | (middle << 16), (((a1 * b1) + (p01 >> 16)) + (p10 >> 16)) + (middle >> 16)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint _carry(uint sum, uint part) {
    return select(uint(0), uint(1), sum < part);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool _zero(S1_Number a) {
    return (a.low | a.high) == 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool _below(S1_Number a, S1_Number b) {
    if (a.high != b.high) {
        return a.high < b.high;
    }
    return a.low < b.low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_mul(S1_Number a, S1_Number b) {
    S1_Number x = _size(a);
    S1_Number y = _size(b);
    S2_Wide p00 = product_u32(x.low, y.low);
    S2_Wide p01 = product_u32(x.low, y.high);
    S2_Wide p10 = product_u32(x.high, y.low);
    S2_Wide p11 = product_u32(x.high, y.high);
    uint s1 = p00.high + p01.low;
    uint r1 = s1 + p10.low;
    uint c2 = _carry(s1, p01.low) + _carry(r1, p10.low);
    uint r2 = ((p01.high + p10.high) + p11.low) + c2;
    S1_Number out = _number(p00.low, r1);
    uint top = r2;
    if (_negative(a) != _negative(b)) {
        out = op_neg(out);
        top = (~top) + select(uint(0), uint(1), _zero(out));
    }
    S1_Number half_ = op_add(out, _number(uint(32768), uint(0)));
    top = top + select(uint(0), uint(1), _below(half_, out));
    return _number((half_.low >> 16) | (half_.high << 16), (half_.high >> 16) | (top << 16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1__Parts _divide(S1_Number n, S1_Number d) {
    S1_Number q = _number(uint(0), uint(0));
    S1_Number r = _number(uint(0), uint(0));
    for (int i = 0, i_end1 = 64; i < i_end1; i++) {
        int b = 63 - i;
        uint bit = uint(0);
        if (b >= 32) {
            bit = (n.high >> uint(b - 32)) & 1u;
        } else {
            bit = (n.low >> uint(b)) & 1u;
        }
        r = _number((r.low << 1) | bit, (r.high << 1) | (r.low >> 31));
        if (!_below(r, d)) {
            r = op_sub(r, d);
            if (b >= 32) {
                q = _number(q.low, q.high | (uint(1) << uint(b - 32)));
            } else {
                q = _number(q.low | (uint(1) << uint(b)), q.high);
            }
        }
    }
    return S1__Parts{q, r};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1__Parts _divide_signed(S1_Number a, S1_Number b) {
    S1__Parts p = _divide(_size(a), _size(b));
    S1_Number q = p.q;
    S1_Number r = p.r;
    if (_negative(a) != _negative(b)) {
        q = op_neg(q);
    }
    if (_negative(a)) {
        r = op_neg(r);
    }
    return S1__Parts{q, r};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number _up16(S1_Number a) {
    return _number(a.low << 16, (a.high << 16) | (a.low >> 16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_div(S1_Number a, S1_Number b) {
    if (_zero(b)) {
        if (_negative(a)) {
            return _number(uint(0), uint(2147483648u));
        }
        return _number(uint(4294967295u), uint(2147483647));
    }
    S1__Parts first = _divide_signed(a, b);
    S1__Parts part = _divide_signed(_up16(first.r), b);
    return op_add(_up16(first.q), part.q);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number _half(S1_Number a) {
    return _number((a.low >> 1) | (a.high << 31), a.high >> 1);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number _square_root(S1_Number n) {
    S1_Number left = n;
    S1_Number r = _number(uint(0), uint(0));
    S1_Number bit = _number(uint(0), uint(1073741824));
    for (int i = 0, i_end2 = 32; i < i_end2; i++) {
        S1_Number next = op_add(r, bit);
        r = _half(r);
        if (!_below(left, next)) {
            left = op_sub(left, next);
            r = op_add(r, bit);
        }
        bit = _half(_half(bit));
    }
    return r;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number root(S1_Number a) {
    if (_negative(a) || _zero(a)) {
        return _number(uint(0), uint(0));
    }
    if (a.high < 32768u) {
        return _square_root(_up16(a));
    }
    S1_Number r = _square_root(a);
    return _number(r.low << 8, (r.high << 8) | (r.low >> 24));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_buf0(device uint* words, uint k, S1_Number a) {
    words[k * 2u] = a.low;
    words[(k * 2u) + 1u] = a.high;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_buf5(device uint* words, uint k, S1_Number a) {
    words[k * 2u] = a.low;
    words[(k * 2u) + 1u] = a.high;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf7(device uint* words, uint k) {
    return _number(words[k * 2u], words[(k * 2u) + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(struct Wall {
    S1_Number density;
    S1_Three slope;
};

)"),
NEMI_MSL_SOURCE(R"(struct Touch {
    bool hit;
    S1_Number distance_;
    S1_Three normal;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three number_op_sub(S1_Three a, S1_Three b) {
    return three(op_sub(a.x, b.x), op_sub(a.y, b.y), op_sub(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number dot3(S1_Three a, S1_Three b) {
    return op_add(op_add(op_mul(a.x, b.x), op_mul(a.y, b.y)), op_mul(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number poly6(S1_Number r2) {
    if (!op_less(r2, whole(1))) {
        return whole(0);
    }
    S1_Number t = op_sub(whole(1), r2);
    return op_mul(op_mul(t, t), t);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number spiky(S1_Number r2, S1_Number slope) {
    S1_Number zero = whole(0);
    if ((!op_less(r2, whole(1))) || (!op_less(zero, r2))) {
        return zero;
    }
    S1_Number r = root(r2);
    if (!op_less(zero, r)) {
        return zero;
    }
    S1_Number t = op_sub(whole(1), r);
    return op_div(op_mul(op_mul(slope, t), t), r);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_neg(S1_Number a) {
    return S1_Number{-a.v};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Touch no_touch() {
    return Touch{false, whole(0), nothing()};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int cell(S1_Number x, uint samples) {
    if (op_less(x, whole(0)) || op_less(whole(int(samples) - 1), x)) {
        return -1;
    }
    return min(floor_int(x), int(samples) - 2);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number mix_(S1_Number a, S1_Number b, S1_Number part) {
    return op_add(a, op_mul(op_sub(b, a), part));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three over(S1_Three a, S1_Number n) {
    return three(op_div(a.x, n), op_div(a.y, n), op_div(a.z, n));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void put3_buf1(device uint* words, uint k, S1_Three a) {
    store_buf0(words, k, a.x);
    store_buf0(words, k + 1u, a.y);
    store_buf0(words, k + 2u, a.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf3(device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Wall with_wall_buf4(constant uint4* c, Wall old, S1_Number distance_, S1_Three normal) {
    if (!op_less(distance_, whole(1))) {
        return old;
    }
    S1_Number d = distance_;
    if (op_less(d, whole(0))) {
        d = whole(0);
    }
    S1_Number scaled = op_mul(d, whole(16));
    int k = min(floor_int(scaled), 15);
    S1_Number first = setting_buf2(c, 20 + k);
    S1_Number step_ = op_sub(setting_buf2(c, 20 + 1 + k), first);
    return Wall{op_add(old.density, op_add(first, op_mul(step_, op_sub(scaled, whole(k))))), number_op_add(old.slope, number_op_mul(normal, op_mul(step_, whole(16))))};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf5(const device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three setting3_buf6(constant uint4* c, int k) {
    return three(setting_buf2(c, k), setting_buf2(c, k + 1), setting_buf2(c, k + 2));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Touch field_buf7(constant uint4* c, const device uint* sdf, S1_Three p) {
    uint4 dims = c[1];
    if (dims.w == 0u) {
        return no_touch();
    }
    S1_Three g = number_op_mul(number_op_sub(p, setting3_buf6(c, 37)), setting_buf2(c, 40));
    int ix = cell(g.x, dims.x);
    int iy = cell(g.y, dims.y);
    int iz = cell(g.z, dims.z);
    if (((ix < 0) || (iy < 0)) || (iz < 0)) {
        return no_touch();
    }
    S1_Number fx = op_sub(g.x, whole(ix));
    S1_Number fy = op_sub(g.y, whole(iy));
    S1_Number fz = op_sub(g.z, whole(iz));
    uint b = uint(ix) + (dims.x * (uint(iy) + (dims.y * uint(iz))));
    uint sy = dims.x;
    uint sz = dims.x * dims.y;
    S1_Number v000 = load_buf5(sdf, b);
    S1_Number v100 = load_buf5(sdf, b + 1u);
    S1_Number v010 = load_buf5(sdf, b + sy);
    S1_Number v110 = load_buf5(sdf, (b + sy) + 1u);
    S1_Number v001 = load_buf5(sdf, b + sz);
    S1_Number v101 = load_buf5(sdf, (b + sz) + 1u);
    S1_Number v011 = load_buf5(sdf, (b + sz) + sy);
    S1_Number v111 = load_buf5(sdf, ((b + sz) + sy) + 1u);
    S1_Number near = mix_(mix_(v000, v100, fx), mix_(v010, v110, fx), fy);
    S1_Number far = mix_(mix_(v001, v101, fx), mix_(v011, v111, fx), fy);
    S1_Number x = mix_(mix_(op_sub(v100, v000), op_sub(v110, v010), fy), mix_(op_sub(v101, v001), op_sub(v111, v011), fy), fz);
    S1_Number y = mix_(mix_(op_sub(v010, v000), op_sub(v110, v100), fx), mix_(op_sub(v011, v001), op_sub(v111, v101), fx), fz);
    S1_Number z = mix_(mix_(op_sub(v001, v000), op_sub(v101, v100), fx), mix_(op_sub(v011, v010), op_sub(v111, v110), fx), fy);
    S1_Three way = three(x, y, z);
    S1_Number long_ = root(dot3(way, way));
    if (!op_less(whole(0), long_)) {
        return no_touch();
    }
    return Touch{true, mix_(near, far, fz), over(way, long_)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Wall walls_buf8(constant uint4* c, const device uint* sdf, S1_Three p) {
    S1_Number zero = whole(0);
    S1_Number one = whole(1);
    Wall w = Wall{zero, nothing()};
    S1_Number round_ = setting_buf2(c, 125);
    if (!op_less(zero, setting_buf2(c, 6))) {
        w = with_wall_buf4(c, w, p.x, three(one, zero, zero));
        w = with_wall_buf4(c, w, op_sub(setting_buf2(c, 17), p.x), three(op_neg(one), zero, zero));
        w = with_wall_buf4(c, w, p.y, three(zero, one, zero));
        w = with_wall_buf4(c, w, op_sub(setting_buf2(c, 17 + 1), p.y), three(zero, op_neg(one), zero));
        w = with_wall_buf4(c, w, p.z, three(zero, zero, one));
        w = with_wall_buf4(c, w, op_sub(setting_buf2(c, 17 + 2), p.z), three(zero, zero, op_neg(one)));
    } else if (op_less(zero, round_)) {
        w = with_wall_buf4(c, w, op_sub(p.y, setting_buf2(c, 127)), three(zero, one, zero));
        if (op_less(p.y, setting_buf2(c, 126))) {
            S1_Number dx = op_sub(p.x, setting_buf2(c, 123));
            S1_Number dz = op_sub(p.z, setting_buf2(c, 124));
            S1_Number r2 = op_add(op_mul(dx, dx), op_mul(dz, dz));
            if (op_less(zero, r2)) {
                S1_Number r = root(r2);
                if (op_less(zero, r)) {
                    w = with_wall_buf4(c, w, op_sub(round_, r), three(op_neg(op_div(dx, r)), zero, op_neg(op_div(dz, r))));
                }
            }
        }
    }
    Touch touch = field_buf7(c, sdf, p);
    if (touch.hit) {
        w = with_wall_buf4(c, w, touch.distance_, touch.normal);
    }
    return w;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint neighbour_buf9(constant uint4* c, const device uint* rows, uint i, int k) {
    return rows[((i * (c[0].y + 1u)) + 1u) + uint(k)];
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf10(const device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three load3_buf11(const device uint* words, uint k) {
    return three(load_buf10(words, k * 3u), load_buf10(words, (k * 3u) + 1u), load_buf10(words, (k * 3u) + 2u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int neighbours_buf12(constant uint4* c, const device uint* rows, uint i) {
    return int(min(rows[i * (c[0].y + 1u)], c[0].y));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* pred [[buffer(0)]], const device uint* rows [[buffer(1)]], device uint* lam [[buffer(2)]], const device uint* sdf [[buffer(3)]], constant uint4* c [[buffer(8)]]) {
    uint i = id.x;
    if (i >= c[0].x) {
        return;
    }
    S1_Number one = whole(1);
    S1_Three p = load3_buf11(pred, i);
    S1_Number inverse = setting_buf2(c, 0);
    S1_Number slope = setting_buf2(c, 1);
    S1_Number density = one;
    S1_Number squares = whole(0);
    S1_Three own = nothing();
    for (int k = 0, k_end1 = neighbours_buf12(c, rows, i); k < k_end1; k++) {
        S1_Three d = number_op_sub(p, load3_buf11(pred, neighbour_buf9(c, rows, i, k)));
        S1_Number r2 = dot3(d, d);
        density = op_add(density, poly6(r2));
        S1_Three g = number_op_mul(d, op_mul(spiky(r2, slope), inverse));
        own = number_op_add(own, g);
        squares = op_add(squares, dot3(g, g));
    }
    Wall w = walls_buf8(c, sdf, p);
    density = op_add(density, w.density);
    S1_Three wall = number_op_mul(w.slope, inverse);
    own = number_op_sub(own, wall);
    S1_Number ratio = op_mul(density, inverse);
    S1_Number error = op_sub(ratio, one);
    S1_Number cohesion = op_neg(load_buf3(lam, (i * 7u) + 5u));
    if (op_less(error, cohesion)) {
        error = cohesion;
    }
    squares = op_add(squares, dot3(own, own));
    store_buf0(lam, i * 7u, op_div(op_neg(error), op_add(squares, setting_buf2(c, 5))));
    store_buf0(lam, (i * 7u) + 1u, ratio);
    put3_buf1(lam, (i * 7u) + 2u, wall);
    store_buf0(lam, (i * 7u) + 6u, w.density);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number _square_root(S1_Number n) {
    S1_Number left = n;
    S1_Number r = _number(uint(0), uint(0));
    S1_Number bit = _number(uint(0), uint(1073741824));
    for (int i = 0, i_end1 = 32; i < i_end1; i++) {
        S1_Number next = op_add(r, bit);
        r = _half(r);
        if (!_below(left, next)) {
            left = op_sub(left, next);
            r = op_add(r, bit);
        }
        bit = _half(_half(bit));
    }
    return r;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1__Parts _divide(S1_Number n, S1_Number d) {
    S1_Number q = _number(uint(0), uint(0));
    S1_Number r = _number(uint(0), uint(0));
    for (int i = 0, i_end2 = 64; i < i_end2; i++) {
        int b = 63 - i;
        uint bit = uint(0);
        if (b >= 32) {
            bit = (n.high >> uint(b - 32)) & 1u;
        } else {
            bit = (n.low >> uint(b)) & 1u;
        }
        r = _number((r.low << 1) | bit, (r.high << 1) | (r.low >> 31));
        if (!_below(r, d)) {
            r = op_sub(r, d);
            if (b >= 32) {
                q = _number(q.low, q.high | (uint(1) << uint(b - 32)));
            } else {
                q = _number(q.low | (uint(1) << uint(b)), q.high);
            }
        }
    }
    return S1__Parts{q, r};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf3(device uint* words, uint k) {
    return _number(words[k * 2u], words[(k * 2u) + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf5(const device uint* words, uint k) {
    return _number(words[k * 2u], words[(k * 2u) + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf10(const device uint* words, uint k) {
    return _number(words[k * 2u], words[(k * 2u) + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* pred [[buffer(0)]], const device uint* rows [[buffer(1)]], device uint* lam [[buffer(2)]], const device uint* sdf [[buffer(3)]], constant uint4* c [[buffer(8)]]) {
    uint i = id.x;
    if (i >= c[0].x) {
        return;
    }
    S1_Number one = whole(1);
    S1_Three p = load3_buf11(pred, i);
    S1_Number inverse = setting_buf2(c, 0);
    S1_Number slope = setting_buf2(c, 1);
    S1_Number density = one;
    S1_Number squares = whole(0);
    S1_Three own = nothing();
    for (int k = 0, k_end3 = neighbours_buf12(c, rows, i); k < k_end3; k++) {
        S1_Three d = number_op_sub(p, load3_buf11(pred, neighbour_buf9(c, rows, i, k)));
        S1_Number r2 = dot3(d, d);
        density = op_add(density, poly6(r2));
        S1_Three g = number_op_mul(d, op_mul(spiky(r2, slope), inverse));
        own = number_op_add(own, g);
        squares = op_add(squares, dot3(g, g));
    }
    Wall w = walls_buf8(c, sdf, p);
    density = op_add(density, w.density);
    S1_Three wall = number_op_mul(w.slope, inverse);
    own = number_op_sub(own, wall);
    S1_Number ratio = op_mul(density, inverse);
    S1_Number error = op_sub(ratio, one);
    S1_Number cohesion = op_neg(load_buf3(lam, (i * 7u) + 5u));
    if (op_less(error, cohesion)) {
        error = cohesion;
    }
    squares = op_add(squares, dot3(own, own));
    store_buf0(lam, i * 7u, op_div(op_neg(error), op_add(squares, setting_buf2(c, 5))));
    store_buf0(lam, (i * 7u) + 1u, ratio);
    put3_buf1(lam, (i * 7u) + 2u, wall);
    store_buf0(lam, (i * 7u) + 6u, w.density);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf0(const device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three at3_buf1(const device uint* words, uint k) {
    return three(load_buf0(words, k), load_buf0(words, k + 1u), load_buf0(words, k + 2u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_buf3(device uint* words, uint k, S1_Number a) {
    float v = a.v;
    words[k] = as_type<uint>(v);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store3_buf4(device uint* words, uint k, S1_Three a) {
    store_buf3(words, k * 3u, a.x);
    store_buf3(words, (k * 3u) + 1u, a.y);
    store_buf3(words, (k * 3u) + 2u, a.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three load3_buf6(const device uint* words, uint k) {
    return three(load_buf5(words, k * 3u), load_buf5(words, (k * 3u) + 1u), load_buf5(words, (k * 3u) + 2u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint neighbour_buf7(constant uint4* c, const device uint* rows, uint i, int k) {
    return rows[((i * (c[0].y + 1u)) + 1u) + uint(k)];
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int neighbours_buf8(constant uint4* c, const device uint* rows, uint i) {
    return int(min(rows[i * (c[0].y + 1u)], c[0].y));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* pred [[buffer(0)]], const device uint* rows [[buffer(1)]], const device uint* lam [[buffer(2)]], device uint* delta [[buffer(3)]], constant uint4* c [[buffer(8)]]) {
    uint i = id.x;
    if (i >= c[0].x) {
        return;
    }
    S1_Three p = load3_buf6(pred, i);
    S1_Number slope = setting_buf2(c, 1);
    S1_Number own = load_buf0(lam, i * 7u);
    S1_Three sum = nothing();
    for (int k = 0, k_end1 = neighbours_buf8(c, rows, i); k < k_end1; k++) {
        uint j = neighbour_buf7(c, rows, i, k);
        S1_Three d = number_op_sub(p, load3_buf6(pred, j));
        S1_Number r2 = dot3(d, d);
        S1_Number w = op_mul(poly6(r2), setting_buf2(c, 2));
        S1_Number w2 = op_mul(w, w);
        S1_Number apart = op_neg(op_mul(setting_buf2(c, 7), op_mul(w2, w2)));
        sum = number_op_add(sum, number_op_mul(d, op_mul(op_add(op_add(own, load_buf0(lam, j * 7u)), apart), spiky(r2, slope))));
    }
    store3_buf4(delta, i, number_op_add(number_op_mul(sum, op_neg(setting_buf2(c, 0))), number_op_mul(at3_buf1(lam, (i * 7u) + 2u), own)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf0(const device uint* words, uint k) {
    return _number(words[k * 2u], words[(k * 2u) + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_buf3(device uint* words, uint k, S1_Number a) {
    words[k * 2u] = a.low;
    words[(k * 2u) + 1u] = a.high;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* pred [[buffer(0)]], const device uint* rows [[buffer(1)]], const device uint* lam [[buffer(2)]], device uint* delta [[buffer(3)]], constant uint4* c [[buffer(8)]]) {
    uint i = id.x;
    if (i >= c[0].x) {
        return;
    }
    S1_Three p = load3_buf6(pred, i);
    S1_Number slope = setting_buf2(c, 1);
    S1_Number own = load_buf0(lam, i * 7u);
    S1_Three sum = nothing();
    for (int k = 0, k_end3 = neighbours_buf8(c, rows, i); k < k_end3; k++) {
        uint j = neighbour_buf7(c, rows, i, k);
        S1_Three d = number_op_sub(p, load3_buf6(pred, j));
        S1_Number r2 = dot3(d, d);
        S1_Number w = op_mul(poly6(r2), setting_buf2(c, 2));
        S1_Number w2 = op_mul(w, w);
        S1_Number apart = op_neg(op_mul(setting_buf2(c, 7), op_mul(w2, w2)));
        sum = number_op_add(sum, number_op_mul(d, op_mul(op_add(op_add(own, load_buf0(lam, j * 7u)), apart), spiky(r2, slope))));
    }
    store3_buf4(delta, i, number_op_add(number_op_mul(sum, op_neg(setting_buf2(c, 0))), number_op_mul(at3_buf1(lam, (i * 7u) + 2u), own)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number size(S1_Number a) {
    if (op_less(a, whole(0))) {
        return op_neg(a);
    }
    return a;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number outer(S1_Number x) {
    if (op_less(x, whole(0))) {
        return whole(0);
    }
    return x;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number signed_(S1_Number x, S1_Number a) {
    if (op_less(a, whole(0))) {
        return op_neg(x);
    }
    return x;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number setting_buf0(constant uint4* c, int k) {
    return pick(c[2u + vector(uint(k))], uint(k));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three setting3_buf1(constant uint4* c, int k) {
    return three(setting_buf0(c, k), setting_buf0(c, k + 1), setting_buf0(c, k + 2));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three clamped_buf2(constant uint4* c, S1_Three p) {
    S1_Three low = setting3_buf1(c, 11);
    S1_Three high = setting3_buf1(c, 14);
    S1_Three q = three(within(p.x, low.x, high.x), within(p.y, low.y, high.y), within(p.z, low.z, high.z));
    S1_Number round_ = setting_buf0(c, 125);
    if (op_less(whole(0), round_)) {
        S1_Number radius = setting_buf0(c, 41);
        S1_Number floor_ = op_add(setting_buf0(c, 127), radius);
        if (op_less(q.y, floor_)) {
            q.y = floor_;
        }
        if (op_less(q.y, setting_buf0(c, 126))) {
            S1_Number x = setting_buf0(c, 123);
            S1_Number z = setting_buf0(c, 124);
            S1_Number dx = op_sub(q.x, x);
            S1_Number dz = op_sub(q.z, z);
            S1_Number r2 = op_add(op_mul(dx, dx), op_mul(dz, dz));
            S1_Number most = op_sub(round_, radius);
            if (op_less(op_mul(most, most), r2)) {
                S1_Number part = op_div(most, root(r2));
                q.x = op_add(x, op_mul(dx, part));
                q.z = op_add(z, op_mul(dz, part));
            }
        }
    }
    return q;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf7(const device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three at3_buf8(const device uint* words, uint k) {
    return three(load_buf7(words, k), load_buf7(words, k + 1u), load_buf7(words, k + 2u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Touch body_buf9(constant uint4* c, const device uint* sdf, uint n, S1_Three p) {
    uint at = c[0].w + (n * 16u);
    S1_Number zero = whole(0);
    S1_Three r = number_op_sub(p, at3_buf8(sdf, at + 1u));
    S1_Three extent = at3_buf8(sdf, at + 4u);
    if (floor_int(load_buf7(sdf, at)) == 0) {
        S1_Number long_ = root(dot3(r, r));
        if (!op_less(zero, long_)) {
            return no_touch();
        }
        return Touch{true, op_sub(long_, extent.x), over(r, long_)};
    }
    S1_Three a0 = at3_buf8(sdf, at + 7u);
    S1_Three a1 = at3_buf8(sdf, at + 10u);
    S1_Three a2 = at3_buf8(sdf, at + 13u);
    S1_Three l = three(dot3(r, a0), dot3(r, a1), dot3(r, a2));
    S1_Three q = three(op_sub(size(l.x), extent.x), op_sub(size(l.y), extent.y), op_sub(size(l.z), extent.z));
    S1_Three o = three(outer(q.x), outer(q.y), outer(q.z));
    S1_Number outside = root(dot3(o, o));
    S1_Number distance_ = outside;
    S1_Three normal = nothing();
    if (op_less(zero, outside)) {
        normal = three(op_div(signed_(o.x, l.x), outside), op_div(signed_(o.y, l.y), outside), op_div(signed_(o.z, l.z), outside));
    } else {
        S1_Number one = whole(1);
        distance_ = q.x;
        normal.x = signed_(one, l.x);
        if (op_less(distance_, q.y)) {
            distance_ = q.y;
            normal = three(zero, signed_(one, l.y), zero);
        }
        if (op_less(distance_, q.z)) {
            distance_ = q.z;
            normal = three(zero, zero, signed_(one, l.z));
        }
    }
    return Touch{true, distance_, number_op_add(number_op_add(number_op_mul(a0, normal.x), number_op_mul(a1, normal.y)), number_op_mul(a2, normal.z))};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf10(device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three at3_buf11(device uint* words, uint k) {
    return three(load_buf10(words, k), load_buf10(words, k + 1u), load_buf10(words, k + 2u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Touch field_buf12(constant uint4* c, const device uint* sdf, S1_Three p) {
    uint4 dims = c[1];
    if (dims.w == 0u) {
        return no_touch();
    }
    S1_Three g = number_op_mul(number_op_sub(p, setting3_buf1(c, 37)), setting_buf0(c, 40));
    int ix = cell(g.x, dims.x);
    int iy = cell(g.y, dims.y);
    int iz = cell(g.z, dims.z);
    if (((ix < 0) || (iy < 0)) || (iz < 0)) {
        return no_touch();
    }
    S1_Number fx = op_sub(g.x, whole(ix));
    S1_Number fy = op_sub(g.y, whole(iy));
    S1_Number fz = op_sub(g.z, whole(iz));
    uint b = uint(ix) + (dims.x * (uint(iy) + (dims.y * uint(iz))));
    uint sy = dims.x;
    uint sz = dims.x * dims.y;
    S1_Number v000 = load_buf7(sdf, b);
    S1_Number v100 = load_buf7(sdf, b + 1u);
    S1_Number v010 = load_buf7(sdf, b + sy);
    S1_Number v110 = load_buf7(sdf, (b + sy) + 1u);
    S1_Number v001 = load_buf7(sdf, b + sz);
    S1_Number v101 = load_buf7(sdf, (b + sz) + 1u);
    S1_Number v011 = load_buf7(sdf, (b + sz) + sy);
    S1_Number v111 = load_buf7(sdf, ((b + sz) + sy) + 1u);
    S1_Number near = mix_(mix_(v000, v100, fx), mix_(v010, v110, fx), fy);
    S1_Number far = mix_(mix_(v001, v101, fx), mix_(v011, v111, fx), fy);
    S1_Number x = mix_(mix_(op_sub(v100, v000), op_sub(v110, v010), fy), mix_(op_sub(v101, v001), op_sub(v111, v011), fy), fz);
    S1_Number y = mix_(mix_(op_sub(v010, v000), op_sub(v110, v100), fx), mix_(op_sub(v011, v001), op_sub(v111, v101), fx), fz);
    S1_Number z = mix_(mix_(op_sub(v001, v000), op_sub(v101, v100), fx), mix_(op_sub(v011, v010), op_sub(v111, v110), fx), fy);
    S1_Three way = three(x, y, z);
    S1_Number long_ = root(dot3(way, way));
    if (!op_less(whole(0), long_)) {
        return no_touch();
    }
    return Touch{true, mix_(near, far, fz), over(way, long_)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf13(const device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three load3_buf14(const device uint* words, uint k) {
    return three(load_buf13(words, k * 3u), load_buf13(words, (k * 3u) + 1u), load_buf13(words, (k * 3u) + 2u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf15(device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three load3_buf16(device uint* words, uint k) {
    return three(load_buf15(words, k * 3u), load_buf15(words, (k * 3u) + 1u), load_buf15(words, (k * 3u) + 2u));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* pred [[buffer(0)]], const device uint* delta [[buffer(1)]], const device uint* sdf [[buffer(2)]], device uint* contact [[buffer(3)]], constant uint4* c [[buffer(8)]]) {
    uint i = id.x;
    if (i >= c[0].x) {
        return;
    }
    S1_Three q = number_op_add(load3_buf16(pred, i), load3_buf14(delta, i));
    S1_Number radius = setting_buf0(c, 41);
    Touch wall = field_buf12(c, sdf, q);
    if (wall.hit && op_less(wall.distance_, radius)) {
        q = number_op_add(q, number_op_mul(wall.normal, op_sub(radius, wall.distance_)));
    }
    if (c[0].z > 0u) {
        S1_Three push = at3_buf11(contact, i * 4u);
        int which = floor_int(load_buf10(contact, (i * 4u) + 3u));
        for (int b = 0, b_end1 = int(c[0].z); b < b_end1; b++) {
            Touch touch = body_buf9(c, sdf, uint(b), q);
            if ((!touch.hit) || (!op_less(touch.distance_, radius))) {
                continue;
            }
            S1_Three out = number_op_mul(touch.normal, op_sub(radius, touch.distance_));
            q = number_op_add(q, out);
            if (which == 0) {
                which = b + 1;
            }
            if (which == (b + 1)) {
                push = number_op_add(push, out);
            }
        }
        put3_buf6(contact, i * 4u, push);
        store_buf5(contact, (i * 4u) + 3u, whole(which));
    }
    store3_buf4(pred, i, clamped_buf2(c, q));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf7(const device uint* words, uint k) {
    return _number(words[k * 2u], words[(k * 2u) + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf10(device uint* words, uint k) {
    return _number(words[k * 2u], words[(k * 2u) + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf13(const device uint* words, uint k) {
    return _number(words[k * 2u], words[(k * 2u) + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf15(device uint* words, uint k) {
    return _number(words[k * 2u], words[(k * 2u) + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* pred [[buffer(0)]], const device uint* delta [[buffer(1)]], const device uint* sdf [[buffer(2)]], device uint* contact [[buffer(3)]], constant uint4* c [[buffer(8)]]) {
    uint i = id.x;
    if (i >= c[0].x) {
        return;
    }
    S1_Three q = number_op_add(load3_buf16(pred, i), load3_buf14(delta, i));
    S1_Number radius = setting_buf0(c, 41);
    Touch wall = field_buf12(c, sdf, q);
    if (wall.hit && op_less(wall.distance_, radius)) {
        q = number_op_add(q, number_op_mul(wall.normal, op_sub(radius, wall.distance_)));
    }
    if (c[0].z > 0u) {
        S1_Three push = at3_buf11(contact, i * 4u);
        int which = floor_int(load_buf10(contact, (i * 4u) + 3u));
        for (int b = 0, b_end3 = int(c[0].z); b < b_end3; b++) {
            Touch touch = body_buf9(c, sdf, uint(b), q);
            if ((!touch.hit) || (!op_less(touch.distance_, radius))) {
                continue;
            }
            S1_Three out = number_op_mul(touch.normal, op_sub(radius, touch.distance_));
            q = number_op_add(q, out);
            if (which == 0) {
                which = b + 1;
            }
            if (which == (b + 1)) {
                push = number_op_add(push, out);
            }
        }
        put3_buf6(contact, i * 4u, push);
        store_buf5(contact, (i * 4u) + 3u, whole(which));
    }
    store3_buf4(pred, i, clamped_buf2(c, q));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf2(const device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void put3_buf4(device uint* words, uint k, S1_Three a) {
    store_buf3(words, k, a.x);
    store_buf3(words, k + 1u, a.y);
    store_buf3(words, k + 2u, a.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number setting_buf5(constant uint4* c, int k) {
    return pick(c[2u + vector(uint(k))], uint(k));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number material_buf6(constant uint4* c, int m, int k) {
    return setting_buf5(c, 43 + m * 10 + k);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_buf7(device uint* words, uint k, S1_Number a) {
    float v = a.v;
    words[k] = as_type<uint>(v);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store3_buf8(device uint* words, uint k, S1_Three a) {
    store_buf7(words, k * 3u, a.x);
    store_buf7(words, (k * 3u) + 1u, a.y);
    store_buf7(words, (k * 3u) + 2u, a.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool frozen_buf9(constant uint4* c, int m, S1_Number temperature) {
    return op_less(whole(0), material_buf6(c, m, 9)) && op_less(temperature, material_buf6(c, m, 7));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three load3_buf11(device uint* words, uint k) {
    return three(load_buf10(words, k * 3u), load_buf10(words, (k * 3u) + 1u), load_buf10(words, (k * 3u) + 2u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf12(device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three at3_buf13(device uint* words, uint k) {
    return three(load_buf12(words, k), load_buf12(words, k + 1u), load_buf12(words, k + 2u));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* pred [[buffer(0)]], device uint* state [[buffer(1)]], device uint* vtmp [[buffer(2)]], const device uint* lam [[buffer(3)]], constant uint4* c [[buffer(8)]]) {
    uint i = id.x;
    if (i >= c[0].x) {
        return;
    }
    int m = floor_int(load_buf12(state, (i * 8u) + 7u));
    S1_Number temperature = load_buf12(state, (i * 8u) + 6u);
    S1_Three x = at3_buf13(state, i * 8u);
    S1_Three q = load3_buf11(pred, i);
    S1_Three v = nothing();
    S1_Number viscosity_var = whole(0);
    if (frozen_buf9(c, m, temperature)) {
        q = x;
        store3_buf8(pred, i, q);
    } else {
        v = number_op_mul(number_op_sub(q, x), setting_buf5(c, 3));
        viscosity_var = material_buf6(c, m, 0);
        S1_Number hot = material_buf6(c, m, 2);
        S1_Number cold = material_buf6(c, m, 3);
        if (op_less(cold, hot)) {
            S1_Number part = within(op_div(op_sub(hot, temperature), op_sub(hot, cold)), whole(0), whole(1));
            viscosity_var = op_add(viscosity_var, op_mul(op_sub(material_buf6(c, m, 1), viscosity_var), part));
        }
    }
    put3_buf4(vtmp, i * 5u, v);
    store_buf3(vtmp, (i * 5u) + 3u, viscosity_var);
    store_buf3(vtmp, (i * 5u) + 4u, load_buf2(lam, (i * 7u) + 6u));
    put3_buf1(state, i * 8u, q);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf2(const device uint* words, uint k) {
    return _number(words[k * 2u], words[(k * 2u) + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_buf7(device uint* words, uint k, S1_Number a) {
    words[k * 2u] = a.low;
    words[(k * 2u) + 1u] = a.high;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf12(device uint* words, uint k) {
    return _number(words[k * 2u], words[(k * 2u) + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf1(const device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_buf2(device uint* words, uint k, S1_Number a) {
    float v = a.v;
    words[k] = as_type<uint>(v);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void put3_buf3(device uint* words, uint k, S1_Three a) {
    store_buf2(words, k, a.x);
    store_buf2(words, k + 1u, a.y);
    store_buf2(words, k + 2u, a.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three at3_buf4(const device uint* words, uint k) {
    return three(load_buf1(words, k), load_buf1(words, k + 1u), load_buf1(words, k + 2u));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* pred [[buffer(0)]], const device uint* vtmp [[buffer(1)]], const device uint* rows [[buffer(2)]], device uint* state [[buffer(3)]], constant uint4* c [[buffer(8)]]) {
    uint i = id.x;
    if (i >= c[0].x) {
        return;
    }
    S1_Three p = load3_buf6(pred, i);
    S1_Three v = at3_buf4(vtmp, i * 5u);
    S1_Three sum = nothing();
    for (int k = 0, k_end1 = neighbours_buf8(c, rows, i); k < k_end1; k++) {
        uint j = neighbour_buf7(c, rows, i, k);
        S1_Three d = number_op_sub(p, load3_buf6(pred, j));
        sum = number_op_add(sum, number_op_mul(number_op_sub(at3_buf4(vtmp, j * 5u), v), poly6(dot3(d, d))));
    }
    sum = number_op_sub(sum, number_op_mul(v, load_buf1(vtmp, (i * 5u) + 4u)));
    put3_buf3(state, (i * 8u) + 3u, number_op_add(v, number_op_mul(sum, op_mul(load_buf1(vtmp, (i * 5u) + 3u), setting_buf0(c, 0)))));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf1(const device uint* words, uint k) {
    return _number(words[k * 2u], words[(k * 2u) + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_buf2(device uint* words, uint k, S1_Number a) {
    words[k * 2u] = a.low;
    words[(k * 2u) + 1u] = a.high;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number material_buf1(constant uint4* c, int m, int k) {
    return setting_buf0(c, 43 + m * 10 + k);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf3(const device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf4(const device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three load3_buf5(const device uint* words, uint k) {
    return three(load_buf4(words, k * 3u), load_buf4(words, (k * 3u) + 1u), load_buf4(words, (k * 3u) + 2u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint neighbour_buf6(constant uint4* c, const device uint* rows, uint i, int k) {
    return rows[((i * (c[0].y + 1u)) + 1u) + uint(k)];
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int neighbours_buf7(constant uint4* c, const device uint* rows, uint i) {
    return int(min(rows[i * (c[0].y + 1u)], c[0].y));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* pred [[buffer(0)]], const device uint* rows [[buffer(1)]], const device uint* state [[buffer(2)]], device uint* delta [[buffer(3)]], constant uint4* c [[buffer(8)]]) {
    uint i = id.x;
    if (i >= c[0].x) {
        return;
    }
    int m = floor_int(load_buf3(state, (i * 8u) + 7u));
    S1_Three p = load3_buf5(pred, i);
    S1_Number own = load_buf3(state, (i * 8u) + 6u);
    S1_Number sum = whole(0);
    for (int k = 0, k_end1 = neighbours_buf7(c, rows, i); k < k_end1; k++) {
        uint j = neighbour_buf6(c, rows, i, k);
        S1_Three d = number_op_sub(p, load3_buf5(pred, j));
        sum = op_add(sum, op_mul(op_sub(load_buf3(state, (j * 8u) + 6u), own), poly6(dot3(d, d))));
    }
    S1_Number shared = op_add(own, op_mul(sum, op_mul(material_buf1(c, m, 6), setting_buf0(c, 0))));
    store_buf2(delta, i * 3u, op_sub(shared, op_mul(op_mul(material_buf1(c, m, 5), setting_buf0(c, 4)), op_sub(own, setting_buf0(c, 42)))));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf3(const device uint* words, uint k) {
    return _number(words[k * 2u], words[(k * 2u) + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf4(const device uint* words, uint k) {
    return _number(words[k * 2u], words[(k * 2u) + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number material_buf3(constant uint4* c, int m, int k) {
    return setting_buf2(c, 43 + m * 10 + k);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool frozen_buf4(constant uint4* c, int m, S1_Number temperature) {
    return op_less(whole(0), material_buf3(c, m, 9)) && op_less(temperature, material_buf3(c, m, 7));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf5(device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three at3_buf6(device uint* words, uint k) {
    return three(load_buf5(words, k), load_buf5(words, k + 1u), load_buf5(words, k + 2u));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* state [[buffer(0)]], const device uint* delta [[buffer(1)]], constant uint4* c [[buffer(8)]]) {
    uint i = id.x;
    if (i >= c[0].x) {
        return;
    }
    int m = floor_int(load_buf5(state, (i * 8u) + 7u));
    S1_Number temperature = load_buf7(delta, i * 3u);
    store_buf0(state, (i * 8u) + 6u, temperature);
    S1_Three v = at3_buf6(state, (i * 8u) + 3u);
    S1_Number slow = material_buf3(c, m, 8);
    if (frozen_buf4(c, m, temperature) || (op_less(whole(0), slow) && op_less(dot3(v, v), op_mul(slow, slow)))) {
        put3_buf1(state, (i * 8u) + 3u, nothing());
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf5(device uint* words, uint k) {
    return _number(words[k * 2u], words[(k * 2u) + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* contact [[buffer(0)]], constant uint4* c [[buffer(8)]]) {
    if (id.x >= c[0].x) {
        return;
    }
    put3_buf1(contact, id.x * 4u, nothing());
    store_buf0(contact, (id.x * 4u) + 3u, whole(0));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three load3_buf3(const device uint* words, uint k) {
    return three(load_buf2(words, k * 3u), load_buf2(words, (k * 3u) + 1u), load_buf2(words, (k * 3u) + 2u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three at3_buf5(const device uint* words, uint k) {
    return three(load_buf4(words, k), load_buf4(words, k + 1u), load_buf4(words, k + 2u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf6(const device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three at3_buf7(const device uint* words, uint k) {
    return three(load_buf6(words, k), load_buf6(words, k + 1u), load_buf6(words, k + 2u));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* pred [[buffer(0)]], const device uint* contact [[buffer(1)]], const device uint* sdf [[buffer(2)]], device uint* out [[buffer(3)]], constant uint4* c [[buffer(8)]]) {
    uint i = id.x;
    if (i >= c[0].z) {
        return;
    }
    S1_Three centre = at3_buf7(sdf, (c[0].w + (i * 16u)) + 1u);
    S1_Three push = nothing();
    S1_Three turn = nothing();
    for (int n = 0, n_end1 = int(c[0].x); n < n_end1; n++) {
        uint k = uint(n);
        if (floor_int(load_buf4(contact, (k * 4u) + 3u)) != (int(i) + 1)) {
            continue;
        }
        S1_Three f = at3_buf5(contact, k * 4u);
        S1_Three r = number_op_sub(load3_buf3(pred, k), centre);
        push = number_op_add(push, f);
        turn = number_op_add(turn, three(op_sub(op_mul(r.y, f.z), op_mul(r.z, f.y)), op_sub(op_mul(r.z, f.x), op_mul(r.x, f.z)), op_sub(op_mul(r.x, f.y), op_mul(r.y, f.x))));
    }
    store3_buf1(out, i * 2u, push);
    store3_buf1(out, (i * 2u) + 1u, turn);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf6(const device uint* words, uint k) {
    return _number(words[k * 2u], words[(k * 2u) + 1u]);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Number {
    float v;
};
struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};
layout(std430, binding = 0) buffer Block0 { uint b_state[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_pred[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { ivec4 b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { uvec4 b_c[66]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three three(S1_Number x, S1_Number y, S1_Number z) {
    return S1_Three(x, y, z);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Number a, S1_Number b_1) {
    return (a.v < b_1.v);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number whole(int n_1) {
    return S1_Number(float(n_1));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number pick(uvec4 words, uint k_4) {
    return S1_Number(uintBitsToFloat(words[int((k_4 - 4u * (k_4 / 4u)))]));
}

)"),
NEMI_COMPUTE_GLSL(R"(int floor_int(S1_Number a_1) {
    return int(floor(a_1.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three nothing() {
    S1_Number _e1 = whole(0);
    S1_Number _e3 = whole(0);
    S1_Number _e5 = whole(0);
    S1_Three _e6 = three(_e1, _e3, _e5);
    return _e6;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_add(S1_Number a_2, S1_Number b_2) {
    return S1_Number((a_2.v + b_2.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three number_op_add(S1_Three a_3, S1_Three b_3) {
    S1_Number _e4 = op_add(a_3.x, b_3.x);
    S1_Number _e7 = op_add(a_3.y, b_3.y);
    S1_Number _e10 = op_add(a_3.z, b_3.z);
    S1_Three _e11 = three(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number within(S1_Number x_1, S1_Number low, S1_Number high) {
    bool _e3 = op_less(x_1, low);
    if (_e3) {
        return low;
    }
    bool _e4 = op_less(high, x_1);
    if (_e4) {
        return high;
    }
    return x_1;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_sub(S1_Number a_4, S1_Number b_4) {
    return S1_Number((a_4.v - b_4.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_mul(S1_Number a_5, S1_Number b_5) {
    return S1_Number((a_5.v * b_5.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_div(S1_Number a_6, S1_Number b_6) {
    if ((b_6.v == 0.0)) {
        if ((a_6.v >= 0.0)) {
            return S1_Number(3.402823e38);
        }
        return S1_Number(-3.402823e38);
    }
    return S1_Number((a_6.v / b_6.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number root(S1_Number a_7) {
    if ((a_7.v <= 0.0)) {
        return S1_Number(0.0);
    }
    return S1_Number(sqrt(a_7.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three number_op_mul(S1_Three a_8, S1_Number n_2) {
    S1_Number _e3 = op_mul(a_8.x, n_2);
    S1_Number _e5 = op_mul(a_8.y, n_2);
    S1_Number _e7 = op_mul(a_8.z, n_2);
    S1_Three _e8 = three(_e3, _e5, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_(uint k_5, S1_Number a_9) {
    float v_1 = a_9.v;
    b_pred[k_5] = floatBitsToUint(v_1);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store3_buf1_(uint k_6, S1_Three a_10) {
    store_buf0_((k_6 * 3u), a_10.x);
    store_buf0_(((k_6 * 3u) + 1u), a_10.y);
    store_buf0_(((k_6 * 3u) + 2u), a_10.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number setting_buf2_(int k_7) {
    uint k_1_ = uint(k_7);
    uvec4 _e8 = b_c[(2u + (k_1_ / 4u))];
    S1_Number _e10 = pick(_e8, uint(k_7));
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three setting3_buf3_(int k_8) {
    S1_Number _e1 = setting_buf2_(k_8);
    S1_Number _e4 = setting_buf2_((k_8 + 1));
    S1_Number _e7 = setting_buf2_((k_8 + 2));
    S1_Three _e8 = three(_e1, _e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three clamped_buf4_(S1_Three p) {
    S1_Three q_3 = S1_Three(S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    S1_Three _e2 = setting3_buf3_(11);
    S1_Three _e4 = setting3_buf3_(14);
    S1_Number _e8 = within(p.x, _e2.x, _e4.x);
    S1_Number _e12 = within(p.y, _e2.y, _e4.y);
    S1_Number _e16 = within(p.z, _e2.z, _e4.z);
    S1_Three _e17 = three(_e8, _e12, _e16);
    q_3 = _e17;
    S1_Number _e20 = setting_buf2_(125);
    S1_Number _e22 = whole(0);
    bool _e23 = op_less(_e22, _e20);
    if (_e23) {
        S1_Number _e25 = setting_buf2_(41);
        S1_Number _e27 = setting_buf2_(127);
        S1_Number _e28 = op_add(_e27, _e25);
        S1_Number _e30 = q_3.y;
        bool _e31 = op_less(_e30, _e28);
        if (_e31) {
            q_3.y = _e28;
        }
        S1_Number _e34 = q_3.y;
        S1_Number _e36 = setting_buf2_(126);
        bool _e37 = op_less(_e34, _e36);
        if (_e37) {
            S1_Number _e39 = setting_buf2_(123);
            S1_Number _e41 = setting_buf2_(124);
            S1_Number _e43 = q_3.x;
            S1_Number _e44 = op_sub(_e43, _e39);
            S1_Number _e46 = q_3.z;
            S1_Number _e47 = op_sub(_e46, _e41);
            S1_Number _e48 = op_mul(_e44, _e44);
            S1_Number _e49 = op_mul(_e47, _e47);
            S1_Number _e50 = op_add(_e48, _e49);
            S1_Number _e51 = op_sub(_e20, _e25);
            S1_Number _e52 = op_mul(_e51, _e51);
            bool _e53 = op_less(_e52, _e50);
            if (_e53) {
                S1_Number _e54 = root(_e50);
                S1_Number _e55 = op_div(_e51, _e54);
                S1_Number _e57 = op_mul(_e44, _e55);
                S1_Number _e58 = op_add(_e39, _e57);
                q_3.x = _e58;
                S1_Number _e60 = op_mul(_e47, _e55);
                S1_Number _e61 = op_add(_e41, _e60);
                q_3.z = _e61;
            }
        }
    }
    S1_Three _e62 = q_3;
    return _e62;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf5_(uint k_9, S1_Number a_11) {
    float v_2 = a_11.v;
    b_state[k_9] = floatBitsToUint(v_2);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put3_buf6_(uint k_10, S1_Three a_12) {
    store_buf5_(k_10, a_12.x);
    store_buf5_((k_10 + 1u), a_12.y);
    store_buf5_((k_10 + 2u), a_12.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf7_(uint k_11) {
    uint _e3 = b_state[k_11];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three at3_buf8_(uint k_12) {
    S1_Number _e1 = load_buf7_(k_12);
    S1_Number _e4 = load_buf7_((k_12 + 1u));
    S1_Number _e7 = load_buf7_((k_12 + 2u));
    S1_Three _e8 = three(_e1, _e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number material_buf9_(int m, int k_13) {
    S1_Number _e7 = setting_buf2_(((43 + (m * 10)) + k_13));
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool frozen_buf10_(int m_1, S1_Number temperature) {
    bool local_4 = false;
    S1_Number _e3 = whole(0);
    S1_Number _e5 = material_buf9_(m_1, 9);
    bool _e6 = op_less(_e3, _e5);
    if (_e6) {
        S1_Number _e10 = material_buf9_(m_1, 7);
        bool _e11 = op_less(temperature, _e10);
        local_4 = _e11;
    } else {
        local_4 = false;
    }
    bool _e13 = local_4;
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    S1_Three q = S1_Three(S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    uint i_8 = id.x;
    uint _e5 = b_c[0].x;
    if ((i_8 >= _e5)) {
        return;
    }
    S1_Three _e9 = at3_buf8_((i_8 * 8u));
    q = _e9;
    S1_Number _e15 = load_buf7_(((i_8 * 8u) + 7u));
    int _e16 = floor_int(_e15);
    S1_Number _e21 = load_buf7_(((i_8 * 8u) + 6u));
    bool _e22 = frozen_buf10_(_e16, _e21);
    if (_e22) {
        S1_Three _e27 = nothing();
        put3_buf6_(((i_8 * 8u) + 3u), _e27);
    } else {
        S1_Three _e32 = at3_buf8_(((i_8 * 8u) + 3u));
        S1_Three _e34 = setting3_buf3_(8);
        S1_Three _e35 = number_op_add(_e32, _e34);
        put3_buf6_(((i_8 * 8u) + 3u), _e35);
        S1_Number _e41 = setting_buf2_(4);
        S1_Three _e42 = number_op_mul(_e35, _e41);
        S1_Three _e43 = number_op_add(_e9, _e42);
        S1_Three _e44 = clamped_buf4_(_e43);
        q = _e44;
    }
    S1_Three _e45 = q;
    store3_buf1_(i_8, _e45);
    S1_Number _e47 = whole(4096);
    S1_Number _e51 = q.x;
    S1_Number _e52 = op_mul(_e51, _e47);
    int _e53 = floor_int(_e52);
    S1_Number _e55 = q.y;
    S1_Number _e56 = op_mul(_e55, _e47);
    int _e57 = floor_int(_e56);
    S1_Number _e59 = q.z;
    S1_Number _e60 = op_mul(_e59, _e47);
    int _e61 = floor_int(_e60);
    b_points[i_8] = ivec4(_e53, _e57, _e61, 0);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Number {
    uint low;
    uint high;
};
struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};
struct S2_Wide {
    uint low;
    uint high;
};
struct S1_Parts {
    S1_Number q;
    S1_Number r;
};
layout(std430, binding = 0) buffer Block0 { uint b_state[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _number(uint low, uint high) {
    return S1_Number(low, high);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Number a, S1_Number b_1) {
    if ((a.high != b_1.high)) {
        return (int(a.high) < int(b_1.high));
    }
    return (a.low < b_1.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number whole(int n_1) {
    S1_Number _e7 = _number((uint(n_1) << 16u), uint((n_1 >> 16u)));
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number pick(uvec4 words, uint k_4) {
    if (((k_4 - 2u * (k_4 / 2u)) == 0u)) {
        S1_Number _e8 = _number(words.x, words.y);
        return _e8;
    }
    S1_Number _e11 = _number(words.z, words.w);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(int floor_int(S1_Number a_1) {
    return int(((a_1.low >> 16u) | (a_1.high << 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_add(S1_Number a_2, S1_Number b_2) {
    uint low_2 = (a_2.low + b_2.low);
    S1_Number _e14 = _number(low_2, ((a_2.high + b_2.high) + ((low_2 < a_2.low) ? 1u : 0u)));
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number within(S1_Number x_1, S1_Number low_1, S1_Number high_1) {
    bool _e3 = op_less(x_1, low_1);
    if (_e3) {
        return low_1;
    }
    bool _e4 = op_less(high_1, x_1);
    if (_e4) {
        return high_1;
    }
    return x_1;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_sub(S1_Number a_4, S1_Number b_4) {
    S1_Number _e15 = _number((a_4.low - b_4.low), ((a_4.high - b_4.high) - ((a_4.low < b_4.low) ? 1u : 0u)));
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _negative(S1_Number a_5) {
    return (int(a_5.high) < 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_neg(S1_Number a_6) {
    S1_Number _e3 = _number(0u, 0u);
    S1_Number _e4 = op_sub(_e3, a_6);
    return _e4;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _size(S1_Number a_7) {
    bool _e1 = _negative(a_7);
    if (_e1) {
        S1_Number _e2 = op_neg(a_7);
        return _e2;
    }
    return a_7;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide product_u32_(uint a_8, uint b_5) {
    uint a0_ = (a_8 & 65535u);
    uint a1_ = (a_8 >> 16u);
    uint b0_ = (b_5 & 65535u);
    uint b1_ = (b_5 >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S2_Wide(((p00_ & 65535u) | (middle << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint _carry(uint sum_3, uint part) {
    return ((sum_3 < part) ? 1u : 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _zero(S1_Number a_9) {
    return ((a_9.low | a_9.high) == 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _below(S1_Number a_10, S1_Number b_6) {
    if ((a_10.high != b_6.high)) {
        return (a_10.high < b_6.high);
    }
    return (a_10.low < b_6.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_mul(S1_Number a_11, S1_Number b_7) {
    uint r1_ = 0u;
    S1_Number out_ = S1_Number(0u, 0u);
    uint top = 0u;
    S1_Number _e2 = _size(a_11);
    S1_Number _e3 = _size(b_7);
    S2_Wide _e6 = product_u32_(_e2.low, _e3.low);
    S2_Wide _e9 = product_u32_(_e2.low, _e3.high);
    S2_Wide _e12 = product_u32_(_e2.high, _e3.low);
    S2_Wide _e15 = product_u32_(_e2.high, _e3.high);
    uint s1_ = (_e6.high + _e9.low);
    r1_ = (s1_ + _e12.low);
    uint _e23 = _carry(s1_, _e9.low);
    uint _e24 = r1_;
    uint _e26 = _carry(_e24, _e12.low);
    uint c2_ = (_e23 + _e26);
    uint r2_2 = (((_e9.high + _e12.high) + _e15.low) + c2_);
    uint _e35 = r1_;
    S1_Number _e36 = _number(_e6.low, _e35);
    out_ = _e36;
    top = r2_2;
    bool _e39 = _negative(a_11);
    bool _e40 = _negative(b_7);
    if ((_e39 != _e40)) {
        S1_Number _e42 = out_;
        S1_Number _e43 = op_neg(_e42);
        out_ = _e43;
        uint _e44 = top;
        S1_Number _e48 = out_;
        bool _e49 = _zero(_e48);
        top = (~(_e44) + (_e49 ? 1u : 0u));
    }
    S1_Number _e52 = out_;
    S1_Number _e55 = _number(32768u, 0u);
    S1_Number _e56 = op_add(_e52, _e55);
    uint _e57 = top;
    S1_Number _e60 = out_;
    bool _e61 = _below(_e56, _e60);
    top = (_e57 + (_e61 ? 1u : 0u));
    uint _e74 = top;
    S1_Number _e78 = _number(((_e56.low >> 16u) | (_e56.high << 16u)), ((_e56.high >> 16u) | (_e74 << 16u)));
    return _e78;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Parts _divide(S1_Number n_2, S1_Number d) {
    S1_Number q_3 = S1_Number(0u, 0u);
    S1_Number r = S1_Number(0u, 0u);
    int i = 0;
    uint bit = 0u;
    S1_Number _e4 = _number(0u, 0u);
    q_3 = _e4;
    S1_Number _e8 = _number(0u, 0u);
    r = _e8;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e82 = i;
            i = (_e82 + 1);
        }
        loop_init = false;
        int _e13 = i;
        if ((_e13 < 64)) {
        } else {
            break;
        }
        {
            int _e15 = i;
            int b_13 = (63 - _e15);
            bit = 0u;
            if ((b_13 >= 32)) {
                bit = ((n_2.high >> uint(uint((b_13 - 32)))) & 1u);
            } else {
                bit = ((n_2.low >> uint(uint(b_13))) & 1u);
            }
            uint _e37 = r.low;
            uint _e40 = bit;
            uint _e43 = r.high;
            uint _e47 = r.low;
            S1_Number _e51 = _number(((_e37 << 1u) | _e40), ((_e43 << 1u) | (_e47 >> 31u)));
            r = _e51;
            S1_Number _e52 = r;
            bool _e53 = _below(_e52, d);
            if (!(_e53)) {
                S1_Number _e55 = r;
                S1_Number _e56 = op_sub(_e55, d);
                r = _e56;
                if ((b_13 >= 32)) {
                    uint _e60 = q_3.low;
                    uint _e62 = q_3.high;
                    S1_Number _e70 = _number(_e60, (_e62 | (1u << uint(uint((b_13 - 32))))));
                    q_3 = _e70;
                } else {
                    uint _e72 = q_3.low;
                    uint _e79 = q_3.high;
                    S1_Number _e80 = _number((_e72 | (1u << uint(uint(b_13)))), _e79);
                    q_3 = _e80;
                }
            }
        }
    }
    S1_Number _e84 = q_3;
    S1_Number _e85 = r;
    return S1_Parts(_e84, _e85);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Parts _divide_signed(S1_Number a_12, S1_Number b_8) {
    S1_Number q_4 = S1_Number(0u, 0u);
    S1_Number r_1 = S1_Number(0u, 0u);
    S1_Number _e2 = _size(a_12);
    S1_Number _e3 = _size(b_8);
    S1_Parts _e4 = _divide(_e2, _e3);
    q_4 = _e4.q;
    r_1 = _e4.r;
    bool _e9 = _negative(a_12);
    bool _e10 = _negative(b_8);
    if ((_e9 != _e10)) {
        S1_Number _e12 = q_4;
        S1_Number _e13 = op_neg(_e12);
        q_4 = _e13;
    }
    bool _e14 = _negative(a_12);
    if (_e14) {
        S1_Number _e15 = r_1;
        S1_Number _e16 = op_neg(_e15);
        r_1 = _e16;
    }
    S1_Number _e17 = q_4;
    S1_Number _e18 = r_1;
    return S1_Parts(_e17, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _up16_(S1_Number a_13) {
    S1_Number _e11 = _number((a_13.low << 16u), ((a_13.high << 16u) | (a_13.low >> 16u)));
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_div(S1_Number a_14, S1_Number b_9) {
    bool _e2 = _zero(b_9);
    if (_e2) {
        bool _e3 = _negative(a_14);
        if (_e3) {
            S1_Number _e6 = _number(0u, 2147483648u);
            return _e6;
        }
        S1_Number _e9 = _number(4294967295u, 2147483647u);
        return _e9;
    }
    S1_Parts _e10 = _divide_signed(a_14, b_9);
    S1_Number _e12 = _up16_(_e10.r);
    S1_Parts _e13 = _divide_signed(_e12, b_9);
    S1_Number _e15 = _up16_(_e10.q);
    S1_Number _e17 = op_add(_e15, _e13.q);
    return _e17;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _half(S1_Number a_15) {
    S1_Number _e11 = _number(((a_15.low >> 1u) | (a_15.high << 31u)), (a_15.high >> 1u));
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _square_root(S1_Number n_3) {
    S1_Number left = S1_Number(0u, 0u);
    S1_Number r_2 = S1_Number(0u, 0u);
    S1_Number bit_1 = S1_Number(0u, 0u);
    int i_1 = 0;
    left = n_3;
    S1_Number _e4 = _number(0u, 0u);
    r_2 = _e4;
    S1_Number _e8 = _number(0u, 1073741824u);
    bit_1 = _e8;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e32 = i_1;
            i_1 = (_e32 + 1);
        }
        loop_init_1 = false;
        int _e13 = i_1;
        if ((_e13 < 32)) {
        } else {
            break;
        }
        {
            S1_Number _e15 = r_2;
            S1_Number _e16 = bit_1;
            S1_Number _e17 = op_add(_e15, _e16);
            S1_Number _e18 = r_2;
            S1_Number _e19 = _half(_e18);
            r_2 = _e19;
            S1_Number _e20 = left;
            bool _e21 = _below(_e20, _e17);
            if (!(_e21)) {
                S1_Number _e23 = left;
                S1_Number _e24 = op_sub(_e23, _e17);
                left = _e24;
                S1_Number _e25 = r_2;
                S1_Number _e26 = bit_1;
                S1_Number _e27 = op_add(_e25, _e26);
                r_2 = _e27;
            }
            S1_Number _e28 = bit_1;
            S1_Number _e29 = _half(_e28);
            S1_Number _e30 = _half(_e29);
            bit_1 = _e30;
        }
    }
    S1_Number _e34 = r_2;
    return _e34;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number root(S1_Number a_16) {
    bool local_4 = false;
    bool _e1 = _negative(a_16);
    if (!(_e1)) {
        bool _e5 = _zero(a_16);
        local_4 = _e5;
    } else {
        local_4 = true;
    }
    bool _e7 = local_4;
    if (_e7) {
        S1_Number _e10 = _number(0u, 0u);
        return _e10;
    }
    if ((a_16.high < 32768u)) {
        S1_Number _e14 = _up16_(a_16);
        S1_Number _e15 = _square_root(_e14);
        return _e15;
    }
    S1_Number _e16 = _square_root(a_16);
    S1_Number _e27 = _number((_e16.low << 8u), ((_e16.high << 8u) | (_e16.low >> 24u)));
    return _e27;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three number_op_mul(S1_Three a_17, S1_Number n_4) {
    S1_Number _e3 = op_mul(a_17.x, n_4);
    S1_Number _e5 = op_mul(a_17.y, n_4);
    S1_Number _e7 = op_mul(a_17.z, n_4);
    S1_Three _e8 = three(_e3, _e5, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_(uint k_5, S1_Number a_18) {
    b_pred[(k_5 * 2u)] = a_18.low;
    b_pred[((k_5 * 2u) + 1u)] = a_18.high;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store3_buf1_(uint k_6, S1_Three a_19) {
    store_buf0_((k_6 * 3u), a_19.x);
    store_buf0_(((k_6 * 3u) + 1u), a_19.y);
    store_buf0_(((k_6 * 3u) + 2u), a_19.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number setting_buf2_(int k_7) {
    uint k_3_ = uint(k_7);
    uvec4 _e8 = b_c[(2u + (k_3_ / 2u))];
    S1_Number _e10 = pick(_e8, uint(k_7));
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three clamped_buf4_(S1_Three p) {
    S1_Three q_5 = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    S1_Three _e2 = setting3_buf3_(11);
    S1_Three _e4 = setting3_buf3_(14);
    S1_Number _e8 = within(p.x, _e2.x, _e4.x);
    S1_Number _e12 = within(p.y, _e2.y, _e4.y);
    S1_Number _e16 = within(p.z, _e2.z, _e4.z);
    S1_Three _e17 = three(_e8, _e12, _e16);
    q_5 = _e17;
    S1_Number _e20 = setting_buf2_(125);
    S1_Number _e22 = whole(0);
    bool _e23 = op_less(_e22, _e20);
    if (_e23) {
        S1_Number _e25 = setting_buf2_(41);
        S1_Number _e27 = setting_buf2_(127);
        S1_Number _e28 = op_add(_e27, _e25);
        S1_Number _e30 = q_5.y;
        bool _e31 = op_less(_e30, _e28);
        if (_e31) {
            q_5.y = _e28;
        }
        S1_Number _e34 = q_5.y;
        S1_Number _e36 = setting_buf2_(126);
        bool _e37 = op_less(_e34, _e36);
        if (_e37) {
            S1_Number _e39 = setting_buf2_(123);
            S1_Number _e41 = setting_buf2_(124);
            S1_Number _e43 = q_5.x;
            S1_Number _e44 = op_sub(_e43, _e39);
            S1_Number _e46 = q_5.z;
            S1_Number _e47 = op_sub(_e46, _e41);
            S1_Number _e48 = op_mul(_e44, _e44);
            S1_Number _e49 = op_mul(_e47, _e47);
            S1_Number _e50 = op_add(_e48, _e49);
            S1_Number _e51 = op_sub(_e20, _e25);
            S1_Number _e52 = op_mul(_e51, _e51);
            bool _e53 = op_less(_e52, _e50);
            if (_e53) {
                S1_Number _e54 = root(_e50);
                S1_Number _e55 = op_div(_e51, _e54);
                S1_Number _e57 = op_mul(_e44, _e55);
                S1_Number _e58 = op_add(_e39, _e57);
                q_5.x = _e58;
                S1_Number _e60 = op_mul(_e47, _e55);
                S1_Number _e61 = op_add(_e41, _e60);
                q_5.z = _e61;
            }
        }
    }
    S1_Three _e62 = q_5;
    return _e62;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf5_(uint k_9, S1_Number a_20) {
    b_state[(k_9 * 2u)] = a_20.low;
    b_state[((k_9 * 2u) + 1u)] = a_20.high;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put3_buf6_(uint k_10, S1_Three a_21) {
    store_buf5_(k_10, a_21.x);
    store_buf5_((k_10 + 1u), a_21.y);
    store_buf5_((k_10 + 2u), a_21.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf7_(uint k_11) {
    uint _e5 = b_state[(k_11 * 2u)];
    uint _e12 = b_state[((k_11 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool frozen_buf10_(int m_1, S1_Number temperature) {
    bool local_5 = false;
    S1_Number _e3 = whole(0);
    S1_Number _e5 = material_buf9_(m_1, 9);
    bool _e6 = op_less(_e3, _e5);
    if (_e6) {
        S1_Number _e10 = material_buf9_(m_1, 7);
        bool _e11 = op_less(temperature, _e10);
        local_5 = _e11;
    } else {
        local_5 = false;
    }
    bool _e13 = local_5;
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    S1_Three q = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    uint i_10 = id.x;
    uint _e5 = b_c[0].x;
    if ((i_10 >= _e5)) {
        return;
    }
    S1_Three _e9 = at3_buf8_((i_10 * 8u));
    q = _e9;
    S1_Number _e15 = load_buf7_(((i_10 * 8u) + 7u));
    int _e16 = floor_int(_e15);
    S1_Number _e21 = load_buf7_(((i_10 * 8u) + 6u));
    bool _e22 = frozen_buf10_(_e16, _e21);
    if (_e22) {
        S1_Three _e27 = nothing();
        put3_buf6_(((i_10 * 8u) + 3u), _e27);
    } else {
        S1_Three _e32 = at3_buf8_(((i_10 * 8u) + 3u));
        S1_Three _e34 = setting3_buf3_(8);
        S1_Three _e35 = number_op_add(_e32, _e34);
        put3_buf6_(((i_10 * 8u) + 3u), _e35);
        S1_Number _e41 = setting_buf2_(4);
        S1_Three _e42 = number_op_mul(_e35, _e41);
        S1_Three _e43 = number_op_add(_e9, _e42);
        S1_Three _e44 = clamped_buf4_(_e43);
        q = _e44;
    }
    S1_Three _e45 = q;
    store3_buf1_(i_10, _e45);
    S1_Number _e47 = whole(4096);
    S1_Number _e51 = q.x;
    S1_Number _e52 = op_mul(_e51, _e47);
    int _e53 = floor_int(_e52);
    S1_Number _e55 = q.y;
    S1_Number _e56 = op_mul(_e55, _e47);
    int _e57 = floor_int(_e56);
    S1_Number _e59 = q.z;
    S1_Number _e60 = op_mul(_e59, _e47);
    int _e61 = floor_int(_e60);
    b_points[i_10] = ivec4(_e53, _e57, _e61, 0);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Number {
    float v;
};
struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};
struct Wall {
    S1_Number density;
    S1_Three slope;
};
struct Touch {
    bool hit;
    S1_Number distance_;
    S1_Three normal;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_pred[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_rows[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_lam[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { uint b_sdf[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three number_op_sub(S1_Three a_13, S1_Three b_7) {
    S1_Number _e4 = op_sub(a_13.x, b_7.x);
    S1_Number _e7 = op_sub(a_13.y, b_7.y);
    S1_Number _e10 = op_sub(a_13.z, b_7.z);
    S1_Three _e11 = three(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number dot3_(S1_Three a_14, S1_Three b_8) {
    S1_Number _e4 = op_mul(a_14.x, b_8.x);
    S1_Number _e7 = op_mul(a_14.y, b_8.y);
    S1_Number _e8 = op_add(_e4, _e7);
    S1_Number _e11 = op_mul(a_14.z, b_8.z);
    S1_Number _e12 = op_add(_e8, _e11);
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number poly6_(S1_Number r2_) {
    S1_Number _e2 = whole(1);
    bool _e3 = op_less(r2_, _e2);
    if (!(_e3)) {
        S1_Number _e6 = whole(0);
        return _e6;
    }
    S1_Number _e8 = whole(1);
    S1_Number _e9 = op_sub(_e8, r2_);
    S1_Number _e10 = op_mul(_e9, _e9);
    S1_Number _e11 = op_mul(_e10, _e9);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number spiky(S1_Number r2_1, S1_Number slope) {
    bool local_5 = false;
    S1_Number _e3 = whole(0);
    S1_Number _e5 = whole(1);
    bool _e6 = op_less(r2_1, _e5);
    if (!(!(_e6))) {
        bool _e11 = op_less(_e3, r2_1);
        local_5 = !(_e11);
    } else {
        local_5 = true;
    }
    bool _e14 = local_5;
    if (_e14) {
        return _e3;
    }
    S1_Number _e15 = root(r2_1);
    bool _e16 = op_less(_e3, _e15);
    if (!(_e16)) {
        return _e3;
    }
    S1_Number _e19 = whole(1);
    S1_Number _e20 = op_sub(_e19, _e15);
    S1_Number _e21 = op_mul(slope, _e20);
    S1_Number _e22 = op_mul(_e21, _e20);
    S1_Number _e23 = op_div(_e22, _e15);
    return _e23;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_neg(S1_Number a_15) {
    return S1_Number(-(a_15.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(Touch no_touch() {
    S1_Number _e2 = whole(0);
    S1_Three _e3 = nothing();
    return Touch(false, _e2, _e3);
}

)"),
NEMI_COMPUTE_GLSL(R"(int cell(S1_Number x_2, uint samples) {
    bool local_6 = false;
    S1_Number _e3 = whole(0);
    bool _e4 = op_less(x_2, _e3);
    if (!(_e4)) {
        S1_Number _e11 = whole((int(samples) - 1));
        bool _e12 = op_less(_e11, x_2);
        local_6 = _e12;
    } else {
        local_6 = true;
    }
    bool _e14 = local_6;
    if (_e14) {
        return -1;
    }
    int _e16 = floor_int(x_2);
    return min(_e16, (int(samples) - 2));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number mix_(S1_Number a_16, S1_Number b_9, S1_Number part) {
    S1_Number _e3 = op_sub(b_9, a_16);
    S1_Number _e4 = op_mul(_e3, part);
    S1_Number _e5 = op_add(a_16, _e4);
    return _e5;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three over(S1_Three a_17, S1_Number n_3) {
    S1_Number _e3 = op_div(a_17.x, n_3);
    S1_Number _e5 = op_div(a_17.y, n_3);
    S1_Number _e7 = op_div(a_17.z, n_3);
    S1_Three _e8 = three(_e3, _e5, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_res(uint k_14, S1_Number a_18) {
    float v_1 = a_18.v;
    b_lam[k_14] = floatBitsToUint(v_1);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put3_buf1_(uint k_15, S1_Three a_19) {
    store_buf0_res(k_15, a_19.x);
    store_buf0_res((k_15 + 1u), a_19.y);
    store_buf0_res((k_15 + 2u), a_19.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number setting_buf2_res(int k_16) {
    uint k_2_ = uint(k_16);
    uvec4 _e8 = b_c[(2u + (k_2_ / 4u))];
    S1_Number _e10 = pick(_e8, uint(k_16));
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf3_(uint k_17) {
    uint _e3 = b_lam[k_17];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(Wall with_wall_buf4_(Wall old, S1_Number distance_, S1_Three normal) {
    S1_Number d = S1_Number(0.0);
    S1_Number _e4 = whole(1);
    bool _e5 = op_less(distance_, _e4);
    if (!(_e5)) {
        return old;
    }
    d = distance_;
    S1_Number _e8 = d;
    S1_Number _e10 = whole(0);
    bool _e11 = op_less(_e8, _e10);
    if (_e11) {
        S1_Number _e13 = whole(0);
        d = _e13;
    }
    S1_Number _e14 = d;
    S1_Number _e16 = whole(16);
    S1_Number _e17 = op_mul(_e14, _e16);
    int _e18 = floor_int(_e17);
    int k_90 = min(_e18, 15);
    S1_Number _e23 = setting_buf2_res((20 + k_90));
    S1_Number _e26 = setting_buf2_res((21 + k_90));
    S1_Number _e27 = op_sub(_e26, _e23);
    S1_Number _e29 = whole(k_90);
    S1_Number _e30 = op_sub(_e17, _e29);
    S1_Number _e31 = op_mul(_e27, _e30);
    S1_Number _e32 = op_add(_e23, _e31);
    S1_Number _e33 = op_add(old.density, _e32);
    S1_Number _e36 = whole(16);
    S1_Number _e37 = op_mul(_e27, _e36);
    S1_Three _e38 = number_op_mul(normal, _e37);
    S1_Three _e39 = number_op_add(old.slope, _e38);
    return Wall(_e33, _e39);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf5_(uint k_18) {
    uint _e3 = b_sdf[k_18];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three setting3_buf6_(int k_19) {
    S1_Number _e1 = setting_buf2_res(k_19);
    S1_Number _e4 = setting_buf2_res((k_19 + 1));
    S1_Number _e7 = setting_buf2_res((k_19 + 2));
    S1_Three _e8 = three(_e1, _e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(Touch field_buf7_(S1_Three p_1) {
    uvec4 dims = b_c[1];
    if ((dims.w == 0u)) {
        Touch _e7 = no_touch();
        return _e7;
    }
    S1_Three _e9 = setting3_buf6_(37);
    S1_Three _e10 = number_op_sub(p_1, _e9);
    S1_Number _e12 = setting_buf2_res(40);
    S1_Three _e13 = number_op_mul(_e10, _e12);
    int _e16 = cell(_e13.x, dims.x);
    int _e19 = cell(_e13.y, dims.y);
    int _e22 = cell(_e13.z, dims.z);
    if ((((_e16 < 0) || (_e19 < 0)) || (_e22 < 0))) {
        Touch _e31 = no_touch();
        return _e31;
    }
    S1_Number _e33 = whole(_e16);
    S1_Number _e34 = op_sub(_e13.x, _e33);
    S1_Number _e36 = whole(_e19);
    S1_Number _e37 = op_sub(_e13.y, _e36);
    S1_Number _e39 = whole(_e22);
    S1_Number _e40 = op_sub(_e13.z, _e39);
    uint b_10 = (uint(_e16) + (dims.x * (uint(_e19) + (dims.y * uint(_e22)))));
    uint sy = dims.x;
    uint sz = (dims.x * dims.y);
    S1_Number _e54 = load_buf5_(b_10);
    S1_Number _e57 = load_buf5_((b_10 + 1u));
    S1_Number _e59 = load_buf5_((b_10 + sy));
    S1_Number _e63 = load_buf5_(((b_10 + sy) + 1u));
    S1_Number _e65 = load_buf5_((b_10 + sz));
    S1_Number _e69 = load_buf5_(((b_10 + sz) + 1u));
    S1_Number _e72 = load_buf5_(((b_10 + sz) + sy));
    S1_Number _e77 = load_buf5_((((b_10 + sz) + sy) + 1u));
    S1_Number _e78 = mix_(_e54, _e57, _e34);
    S1_Number _e79 = mix_(_e59, _e63, _e34);
    S1_Number _e80 = mix_(_e78, _e79, _e37);
    S1_Number _e81 = mix_(_e65, _e69, _e34);
    S1_Number _e82 = mix_(_e72, _e77, _e34);
    S1_Number _e83 = mix_(_e81, _e82, _e37);
    S1_Number _e84 = op_sub(_e57, _e54);
    S1_Number _e85 = op_sub(_e63, _e59);
    S1_Number _e86 = mix_(_e84, _e85, _e37);
    S1_Number _e87 = op_sub(_e69, _e65);
    S1_Number _e88 = op_sub(_e77, _e72);
    S1_Number _e89 = mix_(_e87, _e88, _e37);
    S1_Number _e90 = mix_(_e86, _e89, _e40);
    S1_Number _e91 = op_sub(_e59, _e54);
    S1_Number _e92 = op_sub(_e63, _e57);
    S1_Number _e93 = mix_(_e91, _e92, _e34);
    S1_Number _e94 = op_sub(_e72, _e65);
    S1_Number _e95 = op_sub(_e77, _e69);
    S1_Number _e96 = mix_(_e94, _e95, _e34);
    S1_Number _e97 = mix_(_e93, _e96, _e40);
    S1_Number _e98 = op_sub(_e65, _e54);
    S1_Number _e99 = op_sub(_e69, _e57);
    S1_Number _e100 = mix_(_e98, _e99, _e34);
    S1_Number _e101 = op_sub(_e72, _e59);
    S1_Number _e102 = op_sub(_e77, _e63);
    S1_Number _e103 = mix_(_e101, _e102, _e34);
    S1_Number _e104 = mix_(_e100, _e103, _e37);
    S1_Three _e105 = three(_e90, _e97, _e104);
    S1_Number _e106 = dot3_(_e105, _e105);
    S1_Number _e107 = root(_e106);
    S1_Number _e109 = whole(0);
    bool _e110 = op_less(_e109, _e107);
    if (!(_e110)) {
        Touch _e112 = no_touch();
        return _e112;
    }
    S1_Number _e114 = mix_(_e80, _e83, _e40);
    S1_Three _e115 = over(_e105, _e107);
    return Touch(true, _e114, _e115);
}

)"),
NEMI_COMPUTE_GLSL(R"(Wall walls_buf8_(S1_Three p_2) {
    Wall w = Wall(S1_Number(0.0), S1_Three(S1_Number(0.0), S1_Number(0.0), S1_Number(0.0)));
    S1_Number _e2 = whole(0);
    S1_Number _e4 = whole(1);
    S1_Three _e5 = nothing();
    w = Wall(_e2, _e5);
    S1_Number _e9 = setting_buf2_res(125);
    S1_Number _e11 = setting_buf2_res(6);
    bool _e12 = op_less(_e2, _e11);
    if (!(_e12)) {
        Wall _e14 = w;
        S1_Three _e16 = three(_e4, _e2, _e2);
        Wall _e17 = with_wall_buf4_(_e14, p_2.x, _e16);
        w = _e17;
        Wall _e18 = w;
        S1_Number _e20 = setting_buf2_res(17);
        S1_Number _e22 = op_sub(_e20, p_2.x);
        S1_Number _e23 = op_neg(_e4);
        S1_Three _e24 = three(_e23, _e2, _e2);
        Wall _e25 = with_wall_buf4_(_e18, _e22, _e24);
        w = _e25;
        Wall _e26 = w;
        S1_Three _e28 = three(_e2, _e4, _e2);
        Wall _e29 = with_wall_buf4_(_e26, p_2.y, _e28);
        w = _e29;
        Wall _e30 = w;
        S1_Number _e32 = setting_buf2_res(18);
        S1_Number _e34 = op_sub(_e32, p_2.y);
        S1_Number _e35 = op_neg(_e4);
        S1_Three _e36 = three(_e2, _e35, _e2);
        Wall _e37 = with_wall_buf4_(_e30, _e34, _e36);
        w = _e37;
        Wall _e38 = w;
        S1_Three _e40 = three(_e2, _e2, _e4);
        Wall _e41 = with_wall_buf4_(_e38, p_2.z, _e40);
        w = _e41;
        Wall _e42 = w;
        S1_Number _e44 = setting_buf2_res(19);
        S1_Number _e46 = op_sub(_e44, p_2.z);
        S1_Number _e47 = op_neg(_e4);
        S1_Three _e48 = three(_e2, _e2, _e47);
        Wall _e49 = with_wall_buf4_(_e42, _e46, _e48);
        w = _e49;
    } else {
        bool _e50 = op_less(_e2, _e9);
        if (_e50) {
            Wall _e51 = w;
            S1_Number _e54 = setting_buf2_res(127);
            S1_Number _e55 = op_sub(p_2.y, _e54);
            S1_Three _e56 = three(_e2, _e4, _e2);
            Wall _e57 = with_wall_buf4_(_e51, _e55, _e56);
            w = _e57;
            S1_Number _e60 = setting_buf2_res(126);
            bool _e61 = op_less(p_2.y, _e60);
            if (_e61) {
                S1_Number _e64 = setting_buf2_res(123);
                S1_Number _e65 = op_sub(p_2.x, _e64);
                S1_Number _e68 = setting_buf2_res(124);
                S1_Number _e69 = op_sub(p_2.z, _e68);
                S1_Number _e70 = op_mul(_e65, _e65);
                S1_Number _e71 = op_mul(_e69, _e69);
                S1_Number _e72 = op_add(_e70, _e71);
                bool _e73 = op_less(_e2, _e72);
                if (_e73) {
                    S1_Number _e74 = root(_e72);
                    bool _e75 = op_less(_e2, _e74);
                    if (_e75) {
                        Wall _e76 = w;
                        S1_Number _e77 = op_sub(_e9, _e74);
                        S1_Number _e78 = op_div(_e65, _e74);
                        S1_Number _e79 = op_neg(_e78);
                        S1_Number _e80 = op_div(_e69, _e74);
                        S1_Number _e81 = op_neg(_e80);
                        S1_Three _e82 = three(_e79, _e2, _e81);
                        Wall _e83 = with_wall_buf4_(_e76, _e77, _e82);
                        w = _e83;
                    }
                }
            }
        }
    }
    Touch _e84 = field_buf7_(p_2);
    if (_e84.hit) {
        Wall _e86 = w;
        Wall _e89 = with_wall_buf4_(_e86, _e84.distance_, _e84.normal);
        w = _e89;
    }
    Wall _e90 = w;
    return _e90;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint neighbour_buf9_(uint i, int k_20) {
    uint _e6 = b_c[0].y;
    uint _e15 = b_rows[(((i * (_e6 + 1u)) + 1u) + uint(k_20))];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf10_(uint k_21) {
    uint _e3 = b_pred[k_21];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three load3_buf11_(uint k_22) {
    S1_Number _e3 = load_buf10_((k_22 * 3u));
    S1_Number _e8 = load_buf10_(((k_22 * 3u) + 1u));
    S1_Number _e13 = load_buf10_(((k_22 * 3u) + 2u));
    S1_Three _e14 = three(_e3, _e8, _e13);
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(int neighbours_buf12_(uint i_1) {
    uint _e5 = b_c[0].y;
    uint _e10 = b_rows[(i_1 * (_e5 + 1u))];
    uint _e14 = b_c[0].y;
    return int(min(_e10, _e14));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    S1_Number density = S1_Number(0.0);
    S1_Number squares = S1_Number(0.0);
    S1_Three own = S1_Three(S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    int k = 0;
    S1_Number error = S1_Number(0.0);
    uint i_8 = id_1.x;
    uint _e5 = b_c[0].x;
    if ((i_8 >= _e5)) {
        return;
    }
    S1_Number _e8 = whole(1);
    S1_Three _e9 = load3_buf11_(i_8);
    S1_Number _e11 = setting_buf2_res(0);
    S1_Number _e13 = setting_buf2_res(1);
    density = _e8;
    S1_Number _e16 = whole(0);
    squares = _e16;
    S1_Three _e18 = nothing();
    own = _e18;
    int _e20 = neighbours_buf12_(i_8);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e42 = k;
            k = (_e42 + 1);
        }
        loop_init = false;
        int _e23 = k;
        if ((_e23 < _e20)) {
        } else {
            break;
        }
        {
            int _e25 = k;
            uint _e26 = neighbour_buf9_(i_8, _e25);
            S1_Three _e27 = load3_buf11_(_e26);
            S1_Three _e28 = number_op_sub(_e9, _e27);
            S1_Number _e29 = dot3_(_e28, _e28);
            S1_Number _e30 = density;
            S1_Number _e31 = poly6_(_e29);
            S1_Number _e32 = op_add(_e30, _e31);
            density = _e32;
            S1_Number _e33 = spiky(_e29, _e13);
            S1_Number _e34 = op_mul(_e33, _e11);
            S1_Three _e35 = number_op_mul(_e28, _e34);
            S1_Three _e36 = own;
            S1_Three _e37 = number_op_add(_e36, _e35);
            own = _e37;
            S1_Number _e38 = squares;
            S1_Number _e39 = dot3_(_e35, _e35);
            S1_Number _e40 = op_add(_e38, _e39);
            squares = _e40;
        }
    }
    Wall _e44 = walls_buf8_(_e9);
    S1_Number _e45 = density;
    S1_Number _e47 = op_add(_e45, _e44.density);
    density = _e47;
    S1_Three _e49 = number_op_mul(_e44.slope, _e11);
    S1_Three _e50 = own;
    S1_Three _e51 = number_op_sub(_e50, _e49);
    own = _e51;
    S1_Number _e52 = density;
    S1_Number _e53 = op_mul(_e52, _e11);
    S1_Number _e54 = op_sub(_e53, _e8);
    error = _e54;
    S1_Number _e60 = load_buf3_(((i_8 * 7u) + 5u));
    S1_Number _e61 = op_neg(_e60);
    S1_Number _e62 = error;
    bool _e63 = op_less(_e62, _e61);
    if (_e63) {
        error = _e61;
    }
    S1_Number _e64 = squares;
    S1_Three _e65 = own;
    S1_Three _e66 = own;
    S1_Number _e67 = dot3_(_e65, _e66);
    S1_Number _e68 = op_add(_e64, _e67);
    squares = _e68;
    S1_Number _e71 = error;
    S1_Number _e72 = op_neg(_e71);
    S1_Number _e73 = squares;
    S1_Number _e75 = setting_buf2_res(5);
    S1_Number _e76 = op_add(_e73, _e75);
    S1_Number _e77 = op_div(_e72, _e76);
    store_buf0_res((i_8 * 7u), _e77);
    store_buf0_res(((i_8 * 7u) + 1u), _e53);
    put3_buf1_(((i_8 * 7u) + 2u), _e49);
    store_buf0_res(((i_8 * 7u) + 6u), _e44.density);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Number {
    uint low;
    uint high;
};
struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};
struct S2_Wide {
    uint low;
    uint high;
};
struct S1_Parts {
    S1_Number q;
    S1_Number r;
};
struct Wall {
    S1_Number density;
    S1_Three slope;
};
struct Touch {
    bool hit;
    S1_Number distance_;
    S1_Three normal;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_pred[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three number_op_sub(S1_Three a_22, S1_Three b_10) {
    S1_Number _e4 = op_sub(a_22.x, b_10.x);
    S1_Number _e7 = op_sub(a_22.y, b_10.y);
    S1_Number _e10 = op_sub(a_22.z, b_10.z);
    S1_Three _e11 = three(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number dot3_(S1_Three a_23, S1_Three b_11) {
    S1_Number _e4 = op_mul(a_23.x, b_11.x);
    S1_Number _e7 = op_mul(a_23.y, b_11.y);
    S1_Number _e8 = op_add(_e4, _e7);
    S1_Number _e11 = op_mul(a_23.z, b_11.z);
    S1_Number _e12 = op_add(_e8, _e11);
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number spiky(S1_Number r2_1, S1_Number slope) {
    bool local_6 = false;
    S1_Number _e3 = whole(0);
    S1_Number _e5 = whole(1);
    bool _e6 = op_less(r2_1, _e5);
    if (!(!(_e6))) {
        bool _e11 = op_less(_e3, r2_1);
        local_6 = !(_e11);
    } else {
        local_6 = true;
    }
    bool _e14 = local_6;
    if (_e14) {
        return _e3;
    }
    S1_Number _e15 = root(r2_1);
    bool _e16 = op_less(_e3, _e15);
    if (!(_e16)) {
        return _e3;
    }
    S1_Number _e19 = whole(1);
    S1_Number _e20 = op_sub(_e19, _e15);
    S1_Number _e21 = op_mul(slope, _e20);
    S1_Number _e22 = op_mul(_e21, _e20);
    S1_Number _e23 = op_div(_e22, _e15);
    return _e23;
}

)"),
NEMI_COMPUTE_GLSL(R"(int cell(S1_Number x_2, uint samples) {
    bool local_7 = false;
    S1_Number _e3 = whole(0);
    bool _e4 = op_less(x_2, _e3);
    if (!(_e4)) {
        S1_Number _e11 = whole((int(samples) - 1));
        bool _e12 = op_less(_e11, x_2);
        local_7 = _e12;
    } else {
        local_7 = true;
    }
    bool _e14 = local_7;
    if (_e14) {
        return -1;
    }
    int _e16 = floor_int(x_2);
    return min(_e16, (int(samples) - 2));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number mix_(S1_Number a_24, S1_Number b_12, S1_Number part_1) {
    S1_Number _e3 = op_sub(b_12, a_24);
    S1_Number _e4 = op_mul(_e3, part_1);
    S1_Number _e5 = op_add(a_24, _e4);
    return _e5;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three over(S1_Three a_25, S1_Number n_5) {
    S1_Number _e3 = op_div(a_25.x, n_5);
    S1_Number _e5 = op_div(a_25.y, n_5);
    S1_Number _e7 = op_div(a_25.z, n_5);
    S1_Three _e8 = three(_e3, _e5, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_res(uint k_14, S1_Number a_26) {
    b_lam[(k_14 * 2u)] = a_26.low;
    b_lam[((k_14 * 2u) + 1u)] = a_26.high;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put3_buf1_(uint k_15, S1_Three a_27) {
    store_buf0_res(k_15, a_27.x);
    store_buf0_res((k_15 + 1u), a_27.y);
    store_buf0_res((k_15 + 2u), a_27.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number setting_buf2_res(int k_16) {
    uint k_4_ = uint(k_16);
    uvec4 _e8 = b_c[(2u + (k_4_ / 2u))];
    S1_Number _e10 = pick(_e8, uint(k_16));
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf3_(uint k_17) {
    uint _e5 = b_lam[(k_17 * 2u)];
    uint _e12 = b_lam[((k_17 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(Wall with_wall_buf4_(Wall old, S1_Number distance_, S1_Three normal) {
    S1_Number d_1 = S1_Number(0u, 0u);
    S1_Number _e4 = whole(1);
    bool _e5 = op_less(distance_, _e4);
    if (!(_e5)) {
        return old;
    }
    d_1 = distance_;
    S1_Number _e8 = d_1;
    S1_Number _e10 = whole(0);
    bool _e11 = op_less(_e8, _e10);
    if (_e11) {
        S1_Number _e13 = whole(0);
        d_1 = _e13;
    }
    S1_Number _e14 = d_1;
    S1_Number _e16 = whole(16);
    S1_Number _e17 = op_mul(_e14, _e16);
    int _e18 = floor_int(_e17);
    int k_90 = min(_e18, 15);
    S1_Number _e23 = setting_buf2_res((20 + k_90));
    S1_Number _e26 = setting_buf2_res((21 + k_90));
    S1_Number _e27 = op_sub(_e26, _e23);
    S1_Number _e29 = whole(k_90);
    S1_Number _e30 = op_sub(_e17, _e29);
    S1_Number _e31 = op_mul(_e27, _e30);
    S1_Number _e32 = op_add(_e23, _e31);
    S1_Number _e33 = op_add(old.density, _e32);
    S1_Number _e36 = whole(16);
    S1_Number _e37 = op_mul(_e27, _e36);
    S1_Three _e38 = number_op_mul(normal, _e37);
    S1_Three _e39 = number_op_add(old.slope, _e38);
    return Wall(_e33, _e39);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf5_(uint k_18) {
    uint _e5 = b_sdf[(k_18 * 2u)];
    uint _e12 = b_sdf[((k_18 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(Touch field_buf7_(S1_Three p_1) {
    uvec4 dims = b_c[1];
    if ((dims.w == 0u)) {
        Touch _e7 = no_touch();
        return _e7;
    }
    S1_Three _e9 = setting3_buf6_(37);
    S1_Three _e10 = number_op_sub(p_1, _e9);
    S1_Number _e12 = setting_buf2_res(40);
    S1_Three _e13 = number_op_mul(_e10, _e12);
    int _e16 = cell(_e13.x, dims.x);
    int _e19 = cell(_e13.y, dims.y);
    int _e22 = cell(_e13.z, dims.z);
    if ((((_e16 < 0) || (_e19 < 0)) || (_e22 < 0))) {
        Touch _e31 = no_touch();
        return _e31;
    }
    S1_Number _e33 = whole(_e16);
    S1_Number _e34 = op_sub(_e13.x, _e33);
    S1_Number _e36 = whole(_e19);
    S1_Number _e37 = op_sub(_e13.y, _e36);
    S1_Number _e39 = whole(_e22);
    S1_Number _e40 = op_sub(_e13.z, _e39);
    uint b_14 = (uint(_e16) + (dims.x * (uint(_e19) + (dims.y * uint(_e22)))));
    uint sy = dims.x;
    uint sz = (dims.x * dims.y);
    S1_Number _e54 = load_buf5_(b_14);
    S1_Number _e57 = load_buf5_((b_14 + 1u));
    S1_Number _e59 = load_buf5_((b_14 + sy));
    S1_Number _e63 = load_buf5_(((b_14 + sy) + 1u));
    S1_Number _e65 = load_buf5_((b_14 + sz));
    S1_Number _e69 = load_buf5_(((b_14 + sz) + 1u));
    S1_Number _e72 = load_buf5_(((b_14 + sz) + sy));
    S1_Number _e77 = load_buf5_((((b_14 + sz) + sy) + 1u));
    S1_Number _e78 = mix_(_e54, _e57, _e34);
    S1_Number _e79 = mix_(_e59, _e63, _e34);
    S1_Number _e80 = mix_(_e78, _e79, _e37);
    S1_Number _e81 = mix_(_e65, _e69, _e34);
    S1_Number _e82 = mix_(_e72, _e77, _e34);
    S1_Number _e83 = mix_(_e81, _e82, _e37);
    S1_Number _e84 = op_sub(_e57, _e54);
    S1_Number _e85 = op_sub(_e63, _e59);
    S1_Number _e86 = mix_(_e84, _e85, _e37);
    S1_Number _e87 = op_sub(_e69, _e65);
    S1_Number _e88 = op_sub(_e77, _e72);
    S1_Number _e89 = mix_(_e87, _e88, _e37);
    S1_Number _e90 = mix_(_e86, _e89, _e40);
    S1_Number _e91 = op_sub(_e59, _e54);
    S1_Number _e92 = op_sub(_e63, _e57);
    S1_Number _e93 = mix_(_e91, _e92, _e34);
    S1_Number _e94 = op_sub(_e72, _e65);
    S1_Number _e95 = op_sub(_e77, _e69);
    S1_Number _e96 = mix_(_e94, _e95, _e34);
    S1_Number _e97 = mix_(_e93, _e96, _e40);
    S1_Number _e98 = op_sub(_e65, _e54);
    S1_Number _e99 = op_sub(_e69, _e57);
    S1_Number _e100 = mix_(_e98, _e99, _e34);
    S1_Number _e101 = op_sub(_e72, _e59);
    S1_Number _e102 = op_sub(_e77, _e63);
    S1_Number _e103 = mix_(_e101, _e102, _e34);
    S1_Number _e104 = mix_(_e100, _e103, _e37);
    S1_Three _e105 = three(_e90, _e97, _e104);
    S1_Number _e106 = dot3_(_e105, _e105);
    S1_Number _e107 = root(_e106);
    S1_Number _e109 = whole(0);
    bool _e110 = op_less(_e109, _e107);
    if (!(_e110)) {
        Touch _e112 = no_touch();
        return _e112;
    }
    S1_Number _e114 = mix_(_e80, _e83, _e40);
    S1_Three _e115 = over(_e105, _e107);
    return Touch(true, _e114, _e115);
}

)"),
NEMI_COMPUTE_GLSL(R"(Wall walls_buf8_(S1_Three p_2) {
    Wall w = Wall(S1_Number(0u, 0u), S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u)));
    S1_Number _e2 = whole(0);
    S1_Number _e4 = whole(1);
    S1_Three _e5 = nothing();
    w = Wall(_e2, _e5);
    S1_Number _e9 = setting_buf2_res(125);
    S1_Number _e11 = setting_buf2_res(6);
    bool _e12 = op_less(_e2, _e11);
    if (!(_e12)) {
        Wall _e14 = w;
        S1_Three _e16 = three(_e4, _e2, _e2);
        Wall _e17 = with_wall_buf4_(_e14, p_2.x, _e16);
        w = _e17;
        Wall _e18 = w;
        S1_Number _e20 = setting_buf2_res(17);
        S1_Number _e22 = op_sub(_e20, p_2.x);
        S1_Number _e23 = op_neg(_e4);
        S1_Three _e24 = three(_e23, _e2, _e2);
        Wall _e25 = with_wall_buf4_(_e18, _e22, _e24);
        w = _e25;
        Wall _e26 = w;
        S1_Three _e28 = three(_e2, _e4, _e2);
        Wall _e29 = with_wall_buf4_(_e26, p_2.y, _e28);
        w = _e29;
        Wall _e30 = w;
        S1_Number _e32 = setting_buf2_res(18);
        S1_Number _e34 = op_sub(_e32, p_2.y);
        S1_Number _e35 = op_neg(_e4);
        S1_Three _e36 = three(_e2, _e35, _e2);
        Wall _e37 = with_wall_buf4_(_e30, _e34, _e36);
        w = _e37;
        Wall _e38 = w;
        S1_Three _e40 = three(_e2, _e2, _e4);
        Wall _e41 = with_wall_buf4_(_e38, p_2.z, _e40);
        w = _e41;
        Wall _e42 = w;
        S1_Number _e44 = setting_buf2_res(19);
        S1_Number _e46 = op_sub(_e44, p_2.z);
        S1_Number _e47 = op_neg(_e4);
        S1_Three _e48 = three(_e2, _e2, _e47);
        Wall _e49 = with_wall_buf4_(_e42, _e46, _e48);
        w = _e49;
    } else {
        bool _e50 = op_less(_e2, _e9);
        if (_e50) {
            Wall _e51 = w;
            S1_Number _e54 = setting_buf2_res(127);
            S1_Number _e55 = op_sub(p_2.y, _e54);
            S1_Three _e56 = three(_e2, _e4, _e2);
            Wall _e57 = with_wall_buf4_(_e51, _e55, _e56);
            w = _e57;
            S1_Number _e60 = setting_buf2_res(126);
            bool _e61 = op_less(p_2.y, _e60);
            if (_e61) {
                S1_Number _e64 = setting_buf2_res(123);
                S1_Number _e65 = op_sub(p_2.x, _e64);
                S1_Number _e68 = setting_buf2_res(124);
                S1_Number _e69 = op_sub(p_2.z, _e68);
                S1_Number _e70 = op_mul(_e65, _e65);
                S1_Number _e71 = op_mul(_e69, _e69);
                S1_Number _e72 = op_add(_e70, _e71);
                bool _e73 = op_less(_e2, _e72);
                if (_e73) {
                    S1_Number _e74 = root(_e72);
                    bool _e75 = op_less(_e2, _e74);
                    if (_e75) {
                        Wall _e76 = w;
                        S1_Number _e77 = op_sub(_e9, _e74);
                        S1_Number _e78 = op_div(_e65, _e74);
                        S1_Number _e79 = op_neg(_e78);
                        S1_Number _e80 = op_div(_e69, _e74);
                        S1_Number _e81 = op_neg(_e80);
                        S1_Three _e82 = three(_e79, _e2, _e81);
                        Wall _e83 = with_wall_buf4_(_e76, _e77, _e82);
                        w = _e83;
                    }
                }
            }
        }
    }
    Touch _e84 = field_buf7_(p_2);
    if (_e84.hit) {
        Wall _e86 = w;
        Wall _e89 = with_wall_buf4_(_e86, _e84.distance_, _e84.normal);
        w = _e89;
    }
    Wall _e90 = w;
    return _e90;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint neighbour_buf9_(uint i_2, int k_20) {
    uint _e6 = b_c[0].y;
    uint _e15 = b_rows[(((i_2 * (_e6 + 1u)) + 1u) + uint(k_20))];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf10_(uint k_21) {
    uint _e5 = b_pred[(k_21 * 2u)];
    uint _e12 = b_pred[((k_21 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(int neighbours_buf12_(uint i_3) {
    uint _e5 = b_c[0].y;
    uint _e10 = b_rows[(i_3 * (_e5 + 1u))];
    uint _e14 = b_c[0].y;
    return int(min(_e10, _e14));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    S1_Number density = S1_Number(0u, 0u);
    S1_Number squares = S1_Number(0u, 0u);
    S1_Three own = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    int k = 0;
    S1_Number error = S1_Number(0u, 0u);
    uint i_10 = id_1.x;
    uint _e5 = b_c[0].x;
    if ((i_10 >= _e5)) {
        return;
    }
    S1_Number _e8 = whole(1);
    S1_Three _e9 = load3_buf11_(i_10);
    S1_Number _e11 = setting_buf2_res(0);
    S1_Number _e13 = setting_buf2_res(1);
    density = _e8;
    S1_Number _e16 = whole(0);
    squares = _e16;
    S1_Three _e18 = nothing();
    own = _e18;
    int _e20 = neighbours_buf12_(i_10);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e42 = k;
            k = (_e42 + 1);
        }
        loop_init_2 = false;
        int _e23 = k;
        if ((_e23 < _e20)) {
        } else {
            break;
        }
        {
            int _e25 = k;
            uint _e26 = neighbour_buf9_(i_10, _e25);
            S1_Three _e27 = load3_buf11_(_e26);
            S1_Three _e28 = number_op_sub(_e9, _e27);
            S1_Number _e29 = dot3_(_e28, _e28);
            S1_Number _e30 = density;
            S1_Number _e31 = poly6_(_e29);
            S1_Number _e32 = op_add(_e30, _e31);
            density = _e32;
            S1_Number _e33 = spiky(_e29, _e13);
            S1_Number _e34 = op_mul(_e33, _e11);
            S1_Three _e35 = number_op_mul(_e28, _e34);
            S1_Three _e36 = own;
            S1_Three _e37 = number_op_add(_e36, _e35);
            own = _e37;
            S1_Number _e38 = squares;
            S1_Number _e39 = dot3_(_e35, _e35);
            S1_Number _e40 = op_add(_e38, _e39);
            squares = _e40;
        }
    }
    Wall _e44 = walls_buf8_(_e9);
    S1_Number _e45 = density;
    S1_Number _e47 = op_add(_e45, _e44.density);
    density = _e47;
    S1_Three _e49 = number_op_mul(_e44.slope, _e11);
    S1_Three _e50 = own;
    S1_Three _e51 = number_op_sub(_e50, _e49);
    own = _e51;
    S1_Number _e52 = density;
    S1_Number _e53 = op_mul(_e52, _e11);
    S1_Number _e54 = op_sub(_e53, _e8);
    error = _e54;
    S1_Number _e60 = load_buf3_(((i_10 * 7u) + 5u));
    S1_Number _e61 = op_neg(_e60);
    S1_Number _e62 = error;
    bool _e63 = op_less(_e62, _e61);
    if (_e63) {
        error = _e61;
    }
    S1_Number _e64 = squares;
    S1_Three _e65 = own;
    S1_Three _e66 = own;
    S1_Number _e67 = dot3_(_e65, _e66);
    S1_Number _e68 = op_add(_e64, _e67);
    squares = _e68;
    S1_Number _e71 = error;
    S1_Number _e72 = op_neg(_e71);
    S1_Number _e73 = squares;
    S1_Number _e75 = setting_buf2_res(5);
    S1_Number _e76 = op_add(_e73, _e75);
    S1_Number _e77 = op_div(_e72, _e76);
    store_buf0_res((i_10 * 7u), _e77);
    store_buf0_res(((i_10 * 7u) + 1u), _e53);
    put3_buf1_(((i_10 * 7u) + 2u), _e49);
    store_buf0_res(((i_10 * 7u) + 6u), _e44.density);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Number {
    float v;
};
struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_pred[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_lam[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_delta[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf0_(uint k_23) {
    uint _e3 = b_lam[k_23];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three at3_buf1_(uint k_24) {
    S1_Number _e1 = load_buf0_(k_24);
    S1_Number _e4 = load_buf0_((k_24 + 1u));
    S1_Number _e7 = load_buf0_((k_24 + 2u));
    S1_Three _e8 = three(_e1, _e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number setting_buf2_res_res(int k_25) {
    uint k_4_ = uint(k_25);
    uvec4 _e8 = b_c[(2u + (k_4_ / 4u))];
    S1_Number _e10 = pick(_e8, uint(k_25));
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf3_(uint k_26, S1_Number a_20) {
    float v_1 = a_20.v;
    b_delta[k_26] = floatBitsToUint(v_1);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store3_buf4_(uint k_27, S1_Three a_21) {
    store_buf3_((k_27 * 3u), a_21.x);
    store_buf3_(((k_27 * 3u) + 1u), a_21.y);
    store_buf3_(((k_27 * 3u) + 2u), a_21.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf5_res(uint k_28) {
    uint _e3 = b_pred[k_28];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three load3_buf6_(uint k_29) {
    S1_Number _e3 = load_buf5_res((k_29 * 3u));
    S1_Number _e8 = load_buf5_res(((k_29 * 3u) + 1u));
    S1_Number _e13 = load_buf5_res(((k_29 * 3u) + 2u));
    S1_Three _e14 = three(_e3, _e8, _e13);
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint neighbour_buf7_(uint i_2, int k_30) {
    uint _e6 = b_c[0].y;
    uint _e15 = b_rows[(((i_2 * (_e6 + 1u)) + 1u) + uint(k_30))];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(int neighbours_buf8_(uint i_3) {
    uint _e5 = b_c[0].y;
    uint _e10 = b_rows[(i_3 * (_e5 + 1u))];
    uint _e14 = b_c[0].y;
    return int(min(_e10, _e14));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    S1_Three sum = S1_Three(S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    int k_1 = 0;
    uint i_8 = id_2.x;
    uint _e5 = b_c[0].x;
    if ((i_8 >= _e5)) {
        return;
    }
    S1_Three _e7 = load3_buf6_(i_8);
    S1_Number _e9 = setting_buf2_res_res(1);
    S1_Number _e12 = load_buf0_((i_8 * 7u));
    S1_Three _e13 = nothing();
    sum = _e13;
    int _e15 = neighbours_buf8_(i_8);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e46 = k_1;
            k_1 = (_e46 + 1);
        }
        loop_init = false;
        int _e18 = k_1;
        if ((_e18 < _e15)) {
        } else {
            break;
        }
        {
            int _e20 = k_1;
            uint _e21 = neighbour_buf7_(i_8, _e20);
            S1_Three _e22 = load3_buf6_(_e21);
            S1_Three _e23 = number_op_sub(_e7, _e22);
            S1_Number _e24 = dot3_(_e23, _e23);
            S1_Number _e25 = poly6_(_e24);
            S1_Number _e27 = setting_buf2_res_res(2);
            S1_Number _e28 = op_mul(_e25, _e27);
            S1_Number _e29 = op_mul(_e28, _e28);
            S1_Number _e31 = setting_buf2_res_res(7);
            S1_Number _e32 = op_mul(_e29, _e29);
            S1_Number _e33 = op_mul(_e31, _e32);
            S1_Number _e34 = op_neg(_e33);
            S1_Three _e35 = sum;
            S1_Number _e38 = load_buf0_((_e21 * 7u));
            S1_Number _e39 = op_add(_e12, _e38);
            S1_Number _e40 = op_add(_e39, _e34);
            S1_Number _e41 = spiky(_e24, _e9);
            S1_Number _e42 = op_mul(_e40, _e41);
            S1_Three _e43 = number_op_mul(_e23, _e42);
            S1_Three _e44 = number_op_add(_e35, _e43);
            sum = _e44;
        }
    }
    S1_Three _e48 = sum;
    S1_Number _e50 = setting_buf2_res_res(0);
    S1_Number _e51 = op_neg(_e50);
    S1_Three _e52 = number_op_mul(_e48, _e51);
    S1_Three _e57 = at3_buf1_(((i_8 * 7u) + 2u));
    S1_Three _e58 = number_op_mul(_e57, _e12);
    S1_Three _e59 = number_op_add(_e52, _e58);
    store3_buf4_(i_8, _e59);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Number {
    uint low;
    uint high;
};
struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};
struct S2_Wide {
    uint low;
    uint high;
};
struct S1_Parts {
    S1_Number q;
    S1_Number r;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_pred[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf0_(uint k_23) {
    uint _e5 = b_lam[(k_23 * 2u)];
    uint _e12 = b_lam[((k_23 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number setting_buf2_res_res(int k_25) {
    uint k_6_ = uint(k_25);
    uvec4 _e8 = b_c[(2u + (k_6_ / 2u))];
    S1_Number _e10 = pick(_e8, uint(k_25));
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf3_(uint k_26, S1_Number a_28) {
    b_delta[(k_26 * 2u)] = a_28.low;
    b_delta[((k_26 * 2u) + 1u)] = a_28.high;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store3_buf4_(uint k_27, S1_Three a_29) {
    store_buf3_((k_27 * 3u), a_29.x);
    store_buf3_(((k_27 * 3u) + 1u), a_29.y);
    store_buf3_(((k_27 * 3u) + 2u), a_29.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf5_res(uint k_28) {
    uint _e5 = b_pred[(k_28 * 2u)];
    uint _e12 = b_pred[((k_28 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint neighbour_buf7_(uint i_4, int k_30) {
    uint _e6 = b_c[0].y;
    uint _e15 = b_rows[(((i_4 * (_e6 + 1u)) + 1u) + uint(k_30))];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(int neighbours_buf8_(uint i_5) {
    uint _e5 = b_c[0].y;
    uint _e10 = b_rows[(i_5 * (_e5 + 1u))];
    uint _e14 = b_c[0].y;
    return int(min(_e10, _e14));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    S1_Three sum = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    int k_1 = 0;
    uint i_10 = id_2.x;
    uint _e5 = b_c[0].x;
    if ((i_10 >= _e5)) {
        return;
    }
    S1_Three _e7 = load3_buf6_(i_10);
    S1_Number _e9 = setting_buf2_res_res(1);
    S1_Number _e12 = load_buf0_((i_10 * 7u));
    S1_Three _e13 = nothing();
    sum = _e13;
    int _e15 = neighbours_buf8_(i_10);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e46 = k_1;
            k_1 = (_e46 + 1);
        }
        loop_init_2 = false;
        int _e18 = k_1;
        if ((_e18 < _e15)) {
        } else {
            break;
        }
        {
            int _e20 = k_1;
            uint _e21 = neighbour_buf7_(i_10, _e20);
            S1_Three _e22 = load3_buf6_(_e21);
            S1_Three _e23 = number_op_sub(_e7, _e22);
            S1_Number _e24 = dot3_(_e23, _e23);
            S1_Number _e25 = poly6_(_e24);
            S1_Number _e27 = setting_buf2_res_res(2);
            S1_Number _e28 = op_mul(_e25, _e27);
            S1_Number _e29 = op_mul(_e28, _e28);
            S1_Number _e31 = setting_buf2_res_res(7);
            S1_Number _e32 = op_mul(_e29, _e29);
            S1_Number _e33 = op_mul(_e31, _e32);
            S1_Number _e34 = op_neg(_e33);
            S1_Three _e35 = sum;
            S1_Number _e38 = load_buf0_((_e21 * 7u));
            S1_Number _e39 = op_add(_e12, _e38);
            S1_Number _e40 = op_add(_e39, _e34);
            S1_Number _e41 = spiky(_e24, _e9);
            S1_Number _e42 = op_mul(_e40, _e41);
            S1_Three _e43 = number_op_mul(_e23, _e42);
            S1_Three _e44 = number_op_add(_e35, _e43);
            sum = _e44;
        }
    }
    S1_Three _e48 = sum;
    S1_Number _e50 = setting_buf2_res_res(0);
    S1_Number _e51 = op_neg(_e50);
    S1_Three _e52 = number_op_mul(_e48, _e51);
    S1_Three _e57 = at3_buf1_(((i_10 * 7u) + 2u));
    S1_Three _e58 = number_op_mul(_e57, _e12);
    S1_Three _e59 = number_op_add(_e52, _e58);
    store3_buf4_(i_10, _e59);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Number {
    float v;
};
struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};
struct Touch {
    bool hit;
    S1_Number distance_;
    S1_Three normal;
};
layout(std430, binding = 0) buffer Block0 { uint b_pred[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_delta[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_sdf[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_contact[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number size(S1_Number a_22) {
    S1_Number _e2 = whole(0);
    bool _e3 = op_less(a_22, _e2);
    if (_e3) {
        S1_Number _e4 = op_neg(a_22);
        return _e4;
    }
    return a_22;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number outer(S1_Number x_3) {
    S1_Number _e2 = whole(0);
    bool _e3 = op_less(x_3, _e2);
    if (_e3) {
        S1_Number _e5 = whole(0);
        return _e5;
    }
    return x_3;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number signed(S1_Number x_4, S1_Number a_23) {
    S1_Number _e3 = whole(0);
    bool _e4 = op_less(a_23, _e3);
    if (_e4) {
        S1_Number _e5 = op_neg(x_4);
        return _e5;
    }
    return x_4;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number setting_buf0_(int k_31) {
    uint k_6_ = uint(k_31);
    uvec4 _e8 = b_c[(2u + (k_6_ / 4u))];
    S1_Number _e10 = pick(_e8, uint(k_31));
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three setting3_buf1_(int k_32) {
    S1_Number _e1 = setting_buf0_(k_32);
    S1_Number _e4 = setting_buf0_((k_32 + 1));
    S1_Number _e7 = setting_buf0_((k_32 + 2));
    S1_Three _e8 = three(_e1, _e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three clamped_buf2_(S1_Three p_3) {
    S1_Three q_4 = S1_Three(S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    S1_Three _e2 = setting3_buf1_(11);
    S1_Three _e4 = setting3_buf1_(14);
    S1_Number _e8 = within(p_3.x, _e2.x, _e4.x);
    S1_Number _e12 = within(p_3.y, _e2.y, _e4.y);
    S1_Number _e16 = within(p_3.z, _e2.z, _e4.z);
    S1_Three _e17 = three(_e8, _e12, _e16);
    q_4 = _e17;
    S1_Number _e20 = setting_buf0_(125);
    S1_Number _e22 = whole(0);
    bool _e23 = op_less(_e22, _e20);
    if (_e23) {
        S1_Number _e25 = setting_buf0_(41);
        S1_Number _e27 = setting_buf0_(127);
        S1_Number _e28 = op_add(_e27, _e25);
        S1_Number _e30 = q_4.y;
        bool _e31 = op_less(_e30, _e28);
        if (_e31) {
            q_4.y = _e28;
        }
        S1_Number _e34 = q_4.y;
        S1_Number _e36 = setting_buf0_(126);
        bool _e37 = op_less(_e34, _e36);
        if (_e37) {
            S1_Number _e39 = setting_buf0_(123);
            S1_Number _e41 = setting_buf0_(124);
            S1_Number _e43 = q_4.x;
            S1_Number _e44 = op_sub(_e43, _e39);
            S1_Number _e46 = q_4.z;
            S1_Number _e47 = op_sub(_e46, _e41);
            S1_Number _e48 = op_mul(_e44, _e44);
            S1_Number _e49 = op_mul(_e47, _e47);
            S1_Number _e50 = op_add(_e48, _e49);
            S1_Number _e51 = op_sub(_e20, _e25);
            S1_Number _e52 = op_mul(_e51, _e51);
            bool _e53 = op_less(_e52, _e50);
            if (_e53) {
                S1_Number _e54 = root(_e50);
                S1_Number _e55 = op_div(_e51, _e54);
                S1_Number _e57 = op_mul(_e44, _e55);
                S1_Number _e58 = op_add(_e39, _e57);
                q_4.x = _e58;
                S1_Number _e60 = op_mul(_e47, _e55);
                S1_Number _e61 = op_add(_e41, _e60);
                q_4.z = _e61;
            }
        }
    }
    S1_Three _e62 = q_4;
    return _e62;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf3_res(uint k_33, S1_Number a_24) {
    float v_1 = a_24.v;
    b_pred[k_33] = floatBitsToUint(v_1);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store3_buf4_res(uint k_34, S1_Three a_25) {
    store_buf3_res((k_34 * 3u), a_25.x);
    store_buf3_res(((k_34 * 3u) + 1u), a_25.y);
    store_buf3_res(((k_34 * 3u) + 2u), a_25.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf5_res(uint k_35, S1_Number a_26) {
    float v_2 = a_26.v;
    b_contact[k_35] = floatBitsToUint(v_2);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put3_buf6_res(uint k_36, S1_Three a_27) {
    store_buf5_res(k_36, a_27.x);
    store_buf5_res((k_36 + 1u), a_27.y);
    store_buf5_res((k_36 + 2u), a_27.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf7_res(uint k_37) {
    uint _e3 = b_sdf[k_37];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three at3_buf8_res(uint k_38) {
    S1_Number _e1 = load_buf7_res(k_38);
    S1_Number _e4 = load_buf7_res((k_38 + 1u));
    S1_Number _e7 = load_buf7_res((k_38 + 2u));
    S1_Three _e8 = three(_e1, _e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(Touch body_buf9_(uint n_4, S1_Three p_4) {
    S1_Number distance_1 = S1_Number(0.0);
    S1_Three normal_1 = S1_Three(S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    uint _e5 = b_c[0].w;
    uint at = (_e5 + (n_4 * 16u));
    S1_Number _e10 = whole(0);
    S1_Three _e13 = at3_buf8_res((at + 1u));
    S1_Three _e14 = number_op_sub(p_4, _e13);
    S1_Three _e17 = at3_buf8_res((at + 4u));
    S1_Number _e18 = load_buf7_res(at);
    int _e19 = floor_int(_e18);
    if ((_e19 == 0)) {
        S1_Number _e22 = dot3_(_e14, _e14);
        S1_Number _e23 = root(_e22);
        bool _e24 = op_less(_e10, _e23);
        if (!(_e24)) {
            Touch _e26 = no_touch();
            return _e26;
        }
        S1_Number _e29 = op_sub(_e23, _e17.x);
        S1_Three _e30 = over(_e14, _e23);
        return Touch(true, _e29, _e30);
    }
    S1_Three _e34 = at3_buf8_res((at + 7u));
    S1_Three _e37 = at3_buf8_res((at + 10u));
    S1_Three _e40 = at3_buf8_res((at + 13u));
    S1_Number _e41 = dot3_(_e14, _e34);
    S1_Number _e42 = dot3_(_e14, _e37);
    S1_Number _e43 = dot3_(_e14, _e40);
    S1_Three _e44 = three(_e41, _e42, _e43);
    S1_Number _e46 = size(_e44.x);
    S1_Number _e48 = op_sub(_e46, _e17.x);
    S1_Number _e50 = size(_e44.y);
    S1_Number _e52 = op_sub(_e50, _e17.y);
    S1_Number _e54 = size(_e44.z);
    S1_Number _e56 = op_sub(_e54, _e17.z);
    S1_Three _e57 = three(_e48, _e52, _e56);
    S1_Number _e59 = outer(_e57.x);
    S1_Number _e61 = outer(_e57.y);
    S1_Number _e63 = outer(_e57.z);
    S1_Three _e64 = three(_e59, _e61, _e63);
    S1_Number _e65 = dot3_(_e64, _e64);
    S1_Number _e66 = root(_e65);
    distance_1 = _e66;
    S1_Three _e68 = nothing();
    normal_1 = _e68;
    bool _e70 = op_less(_e10, _e66);
    if (_e70) {
        S1_Number _e73 = signed(_e64.x, _e44.x);
        S1_Number _e74 = op_div(_e73, _e66);
        S1_Number _e77 = signed(_e64.y, _e44.y);
        S1_Number _e78 = op_div(_e77, _e66);
        S1_Number _e81 = signed(_e64.z, _e44.z);
        S1_Number _e82 = op_div(_e81, _e66);
        S1_Three _e83 = three(_e74, _e78, _e82);
        normal_1 = _e83;
    } else {
        S1_Number _e85 = whole(1);
        distance_1 = _e57.x;
        S1_Number _e89 = signed(_e85, _e44.x);
        normal_1.x = _e89;
        S1_Number _e90 = distance_1;
        bool _e92 = op_less(_e90, _e57.y);
        if (_e92) {
            distance_1 = _e57.y;
            S1_Number _e95 = signed(_e85, _e44.y);
            S1_Three _e96 = three(_e10, _e95, _e10);
            normal_1 = _e96;
        }
        S1_Number _e97 = distance_1;
        bool _e99 = op_less(_e97, _e57.z);
        if (_e99) {
            distance_1 = _e57.z;
            S1_Number _e102 = signed(_e85, _e44.z);
            S1_Three _e103 = three(_e10, _e10, _e102);
            normal_1 = _e103;
        }
    }
    S1_Number _e105 = distance_1;
    S1_Number _e107 = normal_1.x;
    S1_Three _e108 = number_op_mul(_e34, _e107);
    S1_Number _e110 = normal_1.y;
    S1_Three _e111 = number_op_mul(_e37, _e110);
    S1_Three _e112 = number_op_add(_e108, _e111);
    S1_Number _e114 = normal_1.z;
    S1_Three _e115 = number_op_mul(_e40, _e114);
    S1_Three _e116 = number_op_add(_e112, _e115);
    return Touch(true, _e105, _e116);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf10_res(uint k_39) {
    uint _e3 = b_contact[k_39];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three at3_buf11_(uint k_40) {
    S1_Number _e1 = load_buf10_res(k_40);
    S1_Number _e4 = load_buf10_res((k_40 + 1u));
    S1_Number _e7 = load_buf10_res((k_40 + 2u));
    S1_Three _e8 = three(_e1, _e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(Touch field_buf12_(S1_Three p_5) {
    uvec4 dims = b_c[1];
    if ((dims.w == 0u)) {
        Touch _e7 = no_touch();
        return _e7;
    }
    S1_Three _e9 = setting3_buf1_(37);
    S1_Three _e10 = number_op_sub(p_5, _e9);
    S1_Number _e12 = setting_buf0_(40);
    S1_Three _e13 = number_op_mul(_e10, _e12);
    int _e16 = cell(_e13.x, dims.x);
    int _e19 = cell(_e13.y, dims.y);
    int _e22 = cell(_e13.z, dims.z);
    if ((((_e16 < 0) || (_e19 < 0)) || (_e22 < 0))) {
        Touch _e31 = no_touch();
        return _e31;
    }
    S1_Number _e33 = whole(_e16);
    S1_Number _e34 = op_sub(_e13.x, _e33);
    S1_Number _e36 = whole(_e19);
    S1_Number _e37 = op_sub(_e13.y, _e36);
    S1_Number _e39 = whole(_e22);
    S1_Number _e40 = op_sub(_e13.z, _e39);
    uint b_10 = (uint(_e16) + (dims.x * (uint(_e19) + (dims.y * uint(_e22)))));
    uint sy = dims.x;
    uint sz = (dims.x * dims.y);
    S1_Number _e54 = load_buf7_res(b_10);
    S1_Number _e57 = load_buf7_res((b_10 + 1u));
    S1_Number _e59 = load_buf7_res((b_10 + sy));
    S1_Number _e63 = load_buf7_res(((b_10 + sy) + 1u));
    S1_Number _e65 = load_buf7_res((b_10 + sz));
    S1_Number _e69 = load_buf7_res(((b_10 + sz) + 1u));
    S1_Number _e72 = load_buf7_res(((b_10 + sz) + sy));
    S1_Number _e77 = load_buf7_res((((b_10 + sz) + sy) + 1u));
    S1_Number _e78 = mix_(_e54, _e57, _e34);
    S1_Number _e79 = mix_(_e59, _e63, _e34);
    S1_Number _e80 = mix_(_e78, _e79, _e37);
    S1_Number _e81 = mix_(_e65, _e69, _e34);
    S1_Number _e82 = mix_(_e72, _e77, _e34);
    S1_Number _e83 = mix_(_e81, _e82, _e37);
    S1_Number _e84 = op_sub(_e57, _e54);
    S1_Number _e85 = op_sub(_e63, _e59);
    S1_Number _e86 = mix_(_e84, _e85, _e37);
    S1_Number _e87 = op_sub(_e69, _e65);
    S1_Number _e88 = op_sub(_e77, _e72);
    S1_Number _e89 = mix_(_e87, _e88, _e37);
    S1_Number _e90 = mix_(_e86, _e89, _e40);
    S1_Number _e91 = op_sub(_e59, _e54);
    S1_Number _e92 = op_sub(_e63, _e57);
    S1_Number _e93 = mix_(_e91, _e92, _e34);
    S1_Number _e94 = op_sub(_e72, _e65);
    S1_Number _e95 = op_sub(_e77, _e69);
    S1_Number _e96 = mix_(_e94, _e95, _e34);
    S1_Number _e97 = mix_(_e93, _e96, _e40);
    S1_Number _e98 = op_sub(_e65, _e54);
    S1_Number _e99 = op_sub(_e69, _e57);
    S1_Number _e100 = mix_(_e98, _e99, _e34);
    S1_Number _e101 = op_sub(_e72, _e59);
    S1_Number _e102 = op_sub(_e77, _e63);
    S1_Number _e103 = mix_(_e101, _e102, _e34);
    S1_Number _e104 = mix_(_e100, _e103, _e37);
    S1_Three _e105 = three(_e90, _e97, _e104);
    S1_Number _e106 = dot3_(_e105, _e105);
    S1_Number _e107 = root(_e106);
    S1_Number _e109 = whole(0);
    bool _e110 = op_less(_e109, _e107);
    if (!(_e110)) {
        Touch _e112 = no_touch();
        return _e112;
    }
    S1_Number _e114 = mix_(_e80, _e83, _e40);
    S1_Three _e115 = over(_e105, _e107);
    return Touch(true, _e114, _e115);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf13_(uint k_41) {
    uint _e3 = b_delta[k_41];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three load3_buf14_(uint k_42) {
    S1_Number _e3 = load_buf13_((k_42 * 3u));
    S1_Number _e8 = load_buf13_(((k_42 * 3u) + 1u));
    S1_Number _e13 = load_buf13_(((k_42 * 3u) + 2u));
    S1_Three _e14 = three(_e3, _e8, _e13);
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf15_(uint k_43) {
    uint _e3 = b_pred[k_43];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three load3_buf16_(uint k_44) {
    S1_Number _e3 = load_buf15_((k_44 * 3u));
    S1_Number _e8 = load_buf15_(((k_44 * 3u) + 1u));
    S1_Number _e13 = load_buf15_(((k_44 * 3u) + 2u));
    S1_Three _e14 = three(_e3, _e8, _e13);
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    S1_Three q_1 = S1_Three(S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    bool local = false;
    S1_Three push = S1_Three(S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    int which = 0;
    int b = 0;
    bool local_1 = false;
    uint i_8 = id_3.x;
    uint _e5 = b_c[0].x;
    if ((i_8 >= _e5)) {
        return;
    }
    S1_Three _e7 = load3_buf16_(i_8);
    S1_Three _e8 = load3_buf14_(i_8);
    S1_Three _e9 = number_op_add(_e7, _e8);
    q_1 = _e9;
    S1_Number _e12 = setting_buf0_(41);
    S1_Three _e13 = q_1;
    Touch _e14 = field_buf12_(_e13);
    if (_e14.hit) {
        bool _e19 = op_less(_e14.distance_, _e12);
        local = _e19;
    } else {
        local = false;
    }
    bool _e21 = local;
    if (_e21) {
        S1_Three _e22 = q_1;
        S1_Number _e25 = op_sub(_e12, _e14.distance_);
        S1_Three _e26 = number_op_mul(_e14.normal, _e25);
        S1_Three _e27 = number_op_add(_e22, _e26);
        q_1 = _e27;
    }
    uint _e31 = b_c[0].z;
    if ((_e31 > 0u)) {
        S1_Three _e36 = at3_buf11_((i_8 * 4u));
        push = _e36;
        S1_Number _e42 = load_buf10_res(((i_8 * 4u) + 3u));
        int _e43 = floor_int(_e42);
        which = _e43;
        uint _e48 = b_c[0].z;
        int b_end7_ = int(_e48);
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e88 = b;
                b = (_e88 + 1);
            }
            loop_init = false;
            int _e52 = b;
            if ((_e52 < b_end7_)) {
            } else {
                break;
            }
            {
                int _e54 = b;
                S1_Three _e56 = q_1;
                Touch _e57 = body_buf9_(uint(_e54), _e56);
                if (!(!(_e57.hit))) {
                    bool _e64 = op_less(_e57.distance_, _e12);
                    local_1 = !(_e64);
                } else {
                    local_1 = true;
                }
                bool _e67 = local_1;
                if (_e67) {
                    continue;
                }
                S1_Number _e70 = op_sub(_e12, _e57.distance_);
                S1_Three _e71 = number_op_mul(_e57.normal, _e70);
                S1_Three _e72 = q_1;
                S1_Three _e73 = number_op_add(_e72, _e71);
                q_1 = _e73;
                int _e74 = which;
                if ((_e74 == 0)) {
                    int _e77 = b;
                    which = (_e77 + 1);
                }
                int _e80 = which;
                int _e81 = b;
                if ((_e80 == (_e81 + 1))) {
                    S1_Three _e85 = push;
                    S1_Three _e86 = number_op_add(_e85, _e71);
                    push = _e86;
                }
            }
        }
        S1_Three _e92 = push;
        put3_buf6_res((i_8 * 4u), _e92);
        int _e97 = which;
        S1_Number _e98 = whole(_e97);
        store_buf5_res(((i_8 * 4u) + 3u), _e98);
    }
    S1_Three _e99 = q_1;
    S1_Three _e100 = clamped_buf2_(_e99);
    store3_buf4_res(i_8, _e100);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Number {
    uint low;
    uint high;
};
struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};
struct S2_Wide {
    uint low;
    uint high;
};
struct S1_Parts {
    S1_Number q;
    S1_Number r;
};
struct Touch {
    bool hit;
    S1_Number distance_;
    S1_Three normal;
};
layout(std430, binding = 0) buffer Block0 { uint b_pred[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number size(S1_Number a_30) {
    S1_Number _e2 = whole(0);
    bool _e3 = op_less(a_30, _e2);
    if (_e3) {
        S1_Number _e4 = op_neg(a_30);
        return _e4;
    }
    return a_30;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number signed(S1_Number x_4, S1_Number a_31) {
    S1_Number _e3 = whole(0);
    bool _e4 = op_less(a_31, _e3);
    if (_e4) {
        S1_Number _e5 = op_neg(x_4);
        return _e5;
    }
    return x_4;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number setting_buf0_(int k_31) {
    uint k_8_ = uint(k_31);
    uvec4 _e8 = b_c[(2u + (k_8_ / 2u))];
    S1_Number _e10 = pick(_e8, uint(k_31));
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three clamped_buf2_(S1_Three p_3) {
    S1_Three q_6 = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    S1_Three _e2 = setting3_buf1_(11);
    S1_Three _e4 = setting3_buf1_(14);
    S1_Number _e8 = within(p_3.x, _e2.x, _e4.x);
    S1_Number _e12 = within(p_3.y, _e2.y, _e4.y);
    S1_Number _e16 = within(p_3.z, _e2.z, _e4.z);
    S1_Three _e17 = three(_e8, _e12, _e16);
    q_6 = _e17;
    S1_Number _e20 = setting_buf0_(125);
    S1_Number _e22 = whole(0);
    bool _e23 = op_less(_e22, _e20);
    if (_e23) {
        S1_Number _e25 = setting_buf0_(41);
        S1_Number _e27 = setting_buf0_(127);
        S1_Number _e28 = op_add(_e27, _e25);
        S1_Number _e30 = q_6.y;
        bool _e31 = op_less(_e30, _e28);
        if (_e31) {
            q_6.y = _e28;
        }
        S1_Number _e34 = q_6.y;
        S1_Number _e36 = setting_buf0_(126);
        bool _e37 = op_less(_e34, _e36);
        if (_e37) {
            S1_Number _e39 = setting_buf0_(123);
            S1_Number _e41 = setting_buf0_(124);
            S1_Number _e43 = q_6.x;
            S1_Number _e44 = op_sub(_e43, _e39);
            S1_Number _e46 = q_6.z;
            S1_Number _e47 = op_sub(_e46, _e41);
            S1_Number _e48 = op_mul(_e44, _e44);
            S1_Number _e49 = op_mul(_e47, _e47);
            S1_Number _e50 = op_add(_e48, _e49);
            S1_Number _e51 = op_sub(_e20, _e25);
            S1_Number _e52 = op_mul(_e51, _e51);
            bool _e53 = op_less(_e52, _e50);
            if (_e53) {
                S1_Number _e54 = root(_e50);
                S1_Number _e55 = op_div(_e51, _e54);
                S1_Number _e57 = op_mul(_e44, _e55);
                S1_Number _e58 = op_add(_e39, _e57);
                q_6.x = _e58;
                S1_Number _e60 = op_mul(_e47, _e55);
                S1_Number _e61 = op_add(_e41, _e60);
                q_6.z = _e61;
            }
        }
    }
    S1_Three _e62 = q_6;
    return _e62;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf3_res(uint k_33, S1_Number a_32) {
    b_pred[(k_33 * 2u)] = a_32.low;
    b_pred[((k_33 * 2u) + 1u)] = a_32.high;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store3_buf4_res(uint k_34, S1_Three a_33) {
    store_buf3_res((k_34 * 3u), a_33.x);
    store_buf3_res(((k_34 * 3u) + 1u), a_33.y);
    store_buf3_res(((k_34 * 3u) + 2u), a_33.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf5_res(uint k_35, S1_Number a_34) {
    b_contact[(k_35 * 2u)] = a_34.low;
    b_contact[((k_35 * 2u) + 1u)] = a_34.high;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put3_buf6_res(uint k_36, S1_Three a_35) {
    store_buf5_res(k_36, a_35.x);
    store_buf5_res((k_36 + 1u), a_35.y);
    store_buf5_res((k_36 + 2u), a_35.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf7_res(uint k_37) {
    uint _e5 = b_sdf[(k_37 * 2u)];
    uint _e12 = b_sdf[((k_37 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(Touch body_buf9_(uint n_6, S1_Three p_4) {
    S1_Number distance_1 = S1_Number(0u, 0u);
    S1_Three normal_1 = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    uint _e5 = b_c[0].w;
    uint at = (_e5 + (n_6 * 16u));
    S1_Number _e10 = whole(0);
    S1_Three _e13 = at3_buf8_res((at + 1u));
    S1_Three _e14 = number_op_sub(p_4, _e13);
    S1_Three _e17 = at3_buf8_res((at + 4u));
    S1_Number _e18 = load_buf7_res(at);
    int _e19 = floor_int(_e18);
    if ((_e19 == 0)) {
        S1_Number _e22 = dot3_(_e14, _e14);
        S1_Number _e23 = root(_e22);
        bool _e24 = op_less(_e10, _e23);
        if (!(_e24)) {
            Touch _e26 = no_touch();
            return _e26;
        }
        S1_Number _e29 = op_sub(_e23, _e17.x);
        S1_Three _e30 = over(_e14, _e23);
        return Touch(true, _e29, _e30);
    }
    S1_Three _e34 = at3_buf8_res((at + 7u));
    S1_Three _e37 = at3_buf8_res((at + 10u));
    S1_Three _e40 = at3_buf8_res((at + 13u));
    S1_Number _e41 = dot3_(_e14, _e34);
    S1_Number _e42 = dot3_(_e14, _e37);
    S1_Number _e43 = dot3_(_e14, _e40);
    S1_Three _e44 = three(_e41, _e42, _e43);
    S1_Number _e46 = size(_e44.x);
    S1_Number _e48 = op_sub(_e46, _e17.x);
    S1_Number _e50 = size(_e44.y);
    S1_Number _e52 = op_sub(_e50, _e17.y);
    S1_Number _e54 = size(_e44.z);
    S1_Number _e56 = op_sub(_e54, _e17.z);
    S1_Three _e57 = three(_e48, _e52, _e56);
    S1_Number _e59 = outer(_e57.x);
    S1_Number _e61 = outer(_e57.y);
    S1_Number _e63 = outer(_e57.z);
    S1_Three _e64 = three(_e59, _e61, _e63);
    S1_Number _e65 = dot3_(_e64, _e64);
    S1_Number _e66 = root(_e65);
    distance_1 = _e66;
    S1_Three _e68 = nothing();
    normal_1 = _e68;
    bool _e70 = op_less(_e10, _e66);
    if (_e70) {
        S1_Number _e73 = signed(_e64.x, _e44.x);
        S1_Number _e74 = op_div(_e73, _e66);
        S1_Number _e77 = signed(_e64.y, _e44.y);
        S1_Number _e78 = op_div(_e77, _e66);
        S1_Number _e81 = signed(_e64.z, _e44.z);
        S1_Number _e82 = op_div(_e81, _e66);
        S1_Three _e83 = three(_e74, _e78, _e82);
        normal_1 = _e83;
    } else {
        S1_Number _e85 = whole(1);
        distance_1 = _e57.x;
        S1_Number _e89 = signed(_e85, _e44.x);
        normal_1.x = _e89;
        S1_Number _e90 = distance_1;
        bool _e92 = op_less(_e90, _e57.y);
        if (_e92) {
            distance_1 = _e57.y;
            S1_Number _e95 = signed(_e85, _e44.y);
            S1_Three _e96 = three(_e10, _e95, _e10);
            normal_1 = _e96;
        }
        S1_Number _e97 = distance_1;
        bool _e99 = op_less(_e97, _e57.z);
        if (_e99) {
            distance_1 = _e57.z;
            S1_Number _e102 = signed(_e85, _e44.z);
            S1_Three _e103 = three(_e10, _e10, _e102);
            normal_1 = _e103;
        }
    }
    S1_Number _e105 = distance_1;
    S1_Number _e107 = normal_1.x;
    S1_Three _e108 = number_op_mul(_e34, _e107);
    S1_Number _e110 = normal_1.y;
    S1_Three _e111 = number_op_mul(_e37, _e110);
    S1_Three _e112 = number_op_add(_e108, _e111);
    S1_Number _e114 = normal_1.z;
    S1_Three _e115 = number_op_mul(_e40, _e114);
    S1_Three _e116 = number_op_add(_e112, _e115);
    return Touch(true, _e105, _e116);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf10_res(uint k_39) {
    uint _e5 = b_contact[(k_39 * 2u)];
    uint _e12 = b_contact[((k_39 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(Touch field_buf12_(S1_Three p_5) {
    uvec4 dims = b_c[1];
    if ((dims.w == 0u)) {
        Touch _e7 = no_touch();
        return _e7;
    }
    S1_Three _e9 = setting3_buf1_(37);
    S1_Three _e10 = number_op_sub(p_5, _e9);
    S1_Number _e12 = setting_buf0_(40);
    S1_Three _e13 = number_op_mul(_e10, _e12);
    int _e16 = cell(_e13.x, dims.x);
    int _e19 = cell(_e13.y, dims.y);
    int _e22 = cell(_e13.z, dims.z);
    if ((((_e16 < 0) || (_e19 < 0)) || (_e22 < 0))) {
        Touch _e31 = no_touch();
        return _e31;
    }
    S1_Number _e33 = whole(_e16);
    S1_Number _e34 = op_sub(_e13.x, _e33);
    S1_Number _e36 = whole(_e19);
    S1_Number _e37 = op_sub(_e13.y, _e36);
    S1_Number _e39 = whole(_e22);
    S1_Number _e40 = op_sub(_e13.z, _e39);
    uint b_14 = (uint(_e16) + (dims.x * (uint(_e19) + (dims.y * uint(_e22)))));
    uint sy = dims.x;
    uint sz = (dims.x * dims.y);
    S1_Number _e54 = load_buf7_res(b_14);
    S1_Number _e57 = load_buf7_res((b_14 + 1u));
    S1_Number _e59 = load_buf7_res((b_14 + sy));
    S1_Number _e63 = load_buf7_res(((b_14 + sy) + 1u));
    S1_Number _e65 = load_buf7_res((b_14 + sz));
    S1_Number _e69 = load_buf7_res(((b_14 + sz) + 1u));
    S1_Number _e72 = load_buf7_res(((b_14 + sz) + sy));
    S1_Number _e77 = load_buf7_res((((b_14 + sz) + sy) + 1u));
    S1_Number _e78 = mix_(_e54, _e57, _e34);
    S1_Number _e79 = mix_(_e59, _e63, _e34);
    S1_Number _e80 = mix_(_e78, _e79, _e37);
    S1_Number _e81 = mix_(_e65, _e69, _e34);
    S1_Number _e82 = mix_(_e72, _e77, _e34);
    S1_Number _e83 = mix_(_e81, _e82, _e37);
    S1_Number _e84 = op_sub(_e57, _e54);
    S1_Number _e85 = op_sub(_e63, _e59);
    S1_Number _e86 = mix_(_e84, _e85, _e37);
    S1_Number _e87 = op_sub(_e69, _e65);
    S1_Number _e88 = op_sub(_e77, _e72);
    S1_Number _e89 = mix_(_e87, _e88, _e37);
    S1_Number _e90 = mix_(_e86, _e89, _e40);
    S1_Number _e91 = op_sub(_e59, _e54);
    S1_Number _e92 = op_sub(_e63, _e57);
    S1_Number _e93 = mix_(_e91, _e92, _e34);
    S1_Number _e94 = op_sub(_e72, _e65);
    S1_Number _e95 = op_sub(_e77, _e69);
    S1_Number _e96 = mix_(_e94, _e95, _e34);
    S1_Number _e97 = mix_(_e93, _e96, _e40);
    S1_Number _e98 = op_sub(_e65, _e54);
    S1_Number _e99 = op_sub(_e69, _e57);
    S1_Number _e100 = mix_(_e98, _e99, _e34);
    S1_Number _e101 = op_sub(_e72, _e59);
    S1_Number _e102 = op_sub(_e77, _e63);
    S1_Number _e103 = mix_(_e101, _e102, _e34);
    S1_Number _e104 = mix_(_e100, _e103, _e37);
    S1_Three _e105 = three(_e90, _e97, _e104);
    S1_Number _e106 = dot3_(_e105, _e105);
    S1_Number _e107 = root(_e106);
    S1_Number _e109 = whole(0);
    bool _e110 = op_less(_e109, _e107);
    if (!(_e110)) {
        Touch _e112 = no_touch();
        return _e112;
    }
    S1_Number _e114 = mix_(_e80, _e83, _e40);
    S1_Three _e115 = over(_e105, _e107);
    return Touch(true, _e114, _e115);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf13_(uint k_41) {
    uint _e5 = b_delta[(k_41 * 2u)];
    uint _e12 = b_delta[((k_41 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf15_(uint k_43) {
    uint _e5 = b_pred[(k_43 * 2u)];
    uint _e12 = b_pred[((k_43 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    S1_Three q_1 = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    bool local = false;
    S1_Three push = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    int which = 0;
    int b = 0;
    bool local_1 = false;
    uint i_10 = id_3.x;
    uint _e5 = b_c[0].x;
    if ((i_10 >= _e5)) {
        return;
    }
    S1_Three _e7 = load3_buf16_(i_10);
    S1_Three _e8 = load3_buf14_(i_10);
    S1_Three _e9 = number_op_add(_e7, _e8);
    q_1 = _e9;
    S1_Number _e12 = setting_buf0_(41);
    S1_Three _e13 = q_1;
    Touch _e14 = field_buf12_(_e13);
    if (_e14.hit) {
        bool _e19 = op_less(_e14.distance_, _e12);
        local = _e19;
    } else {
        local = false;
    }
    bool _e21 = local;
    if (_e21) {
        S1_Three _e22 = q_1;
        S1_Number _e25 = op_sub(_e12, _e14.distance_);
        S1_Three _e26 = number_op_mul(_e14.normal, _e25);
        S1_Three _e27 = number_op_add(_e22, _e26);
        q_1 = _e27;
    }
    uint _e31 = b_c[0].z;
    if ((_e31 > 0u)) {
        S1_Three _e36 = at3_buf11_((i_10 * 4u));
        push = _e36;
        S1_Number _e42 = load_buf10_res(((i_10 * 4u) + 3u));
        int _e43 = floor_int(_e42);
        which = _e43;
        uint _e48 = b_c[0].z;
        int b_end9_ = int(_e48);
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e88 = b;
                b = (_e88 + 1);
            }
            loop_init_2 = false;
            int _e52 = b;
            if ((_e52 < b_end9_)) {
            } else {
                break;
            }
            {
                int _e54 = b;
                S1_Three _e56 = q_1;
                Touch _e57 = body_buf9_(uint(_e54), _e56);
                if (!(!(_e57.hit))) {
                    bool _e64 = op_less(_e57.distance_, _e12);
                    local_1 = !(_e64);
                } else {
                    local_1 = true;
                }
                bool _e67 = local_1;
                if (_e67) {
                    continue;
                }
                S1_Number _e70 = op_sub(_e12, _e57.distance_);
                S1_Three _e71 = number_op_mul(_e57.normal, _e70);
                S1_Three _e72 = q_1;
                S1_Three _e73 = number_op_add(_e72, _e71);
                q_1 = _e73;
                int _e74 = which;
                if ((_e74 == 0)) {
                    int _e77 = b;
                    which = (_e77 + 1);
                }
                int _e80 = which;
                int _e81 = b;
                if ((_e80 == (_e81 + 1))) {
                    S1_Three _e85 = push;
                    S1_Three _e86 = number_op_add(_e85, _e71);
                    push = _e86;
                }
            }
        }
        S1_Three _e92 = push;
        put3_buf6_res((i_10 * 4u), _e92);
        int _e97 = which;
        S1_Number _e98 = whole(_e97);
        store_buf5_res(((i_10 * 4u) + 3u), _e98);
    }
    S1_Three _e99 = q_1;
    S1_Three _e100 = clamped_buf2_(_e99);
    store3_buf4_res(i_10, _e100);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Number {
    float v;
};
struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};
layout(std430, binding = 0) buffer Block0 { uint b_pred[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_state[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_vtmp[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { uint b_lam[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_res_res(uint k_45, S1_Number a_28) {
    float v_1 = a_28.v;
    b_state[k_45] = floatBitsToUint(v_1);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put3_buf1_res(uint k_46, S1_Three a_29) {
    store_buf0_res_res(k_46, a_29.x);
    store_buf0_res_res((k_46 + 1u), a_29.y);
    store_buf0_res_res((k_46 + 2u), a_29.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf2_(uint k_47) {
    uint _e3 = b_lam[k_47];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf3_res_res(uint k_48, S1_Number a_30) {
    float v_2 = a_30.v;
    b_vtmp[k_48] = floatBitsToUint(v_2);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put3_buf4_(uint k_49, S1_Three a_31) {
    store_buf3_res_res(k_49, a_31.x);
    store_buf3_res_res((k_49 + 1u), a_31.y);
    store_buf3_res_res((k_49 + 2u), a_31.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number setting_buf5_(int k_50) {
    uint k_8_ = uint(k_50);
    uvec4 _e8 = b_c[(2u + (k_8_ / 4u))];
    S1_Number _e10 = pick(_e8, uint(k_50));
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number material_buf6_(int m_2, int k_51) {
    S1_Number _e7 = setting_buf5_(((43 + (m_2 * 10)) + k_51));
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf7_(uint k_52, S1_Number a_32) {
    float v_3 = a_32.v;
    b_pred[k_52] = floatBitsToUint(v_3);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store3_buf8_(uint k_53, S1_Three a_33) {
    store_buf7_((k_53 * 3u), a_33.x);
    store_buf7_(((k_53 * 3u) + 1u), a_33.y);
    store_buf7_(((k_53 * 3u) + 2u), a_33.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool frozen_buf9_(int m_3, S1_Number temperature_1) {
    bool local_7 = false;
    S1_Number _e3 = whole(0);
    S1_Number _e5 = material_buf6_(m_3, 9);
    bool _e6 = op_less(_e3, _e5);
    if (_e6) {
        S1_Number _e10 = material_buf6_(m_3, 7);
        bool _e11 = op_less(temperature_1, _e10);
        local_7 = _e11;
    } else {
        local_7 = false;
    }
    bool _e13 = local_7;
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf10_res_res(uint k_54) {
    uint _e3 = b_pred[k_54];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three load3_buf11_res(uint k_55) {
    S1_Number _e3 = load_buf10_res_res((k_55 * 3u));
    S1_Number _e8 = load_buf10_res_res(((k_55 * 3u) + 1u));
    S1_Number _e13 = load_buf10_res_res(((k_55 * 3u) + 2u));
    S1_Three _e14 = three(_e3, _e8, _e13);
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf12_(uint k_56) {
    uint _e3 = b_state[k_56];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three at3_buf13_(uint k_57) {
    S1_Number _e1 = load_buf12_(k_57);
    S1_Number _e4 = load_buf12_((k_57 + 1u));
    S1_Number _e7 = load_buf12_((k_57 + 2u));
    S1_Three _e8 = three(_e1, _e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    S1_Three q_2 = S1_Three(S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    S1_Three v = S1_Three(S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    S1_Number viscosity_var = S1_Number(0.0);
    uint i_8 = id_4.x;
    uint _e5 = b_c[0].x;
    if ((i_8 >= _e5)) {
        return;
    }
    S1_Number _e11 = load_buf12_(((i_8 * 8u) + 7u));
    int _e12 = floor_int(_e11);
    S1_Number _e17 = load_buf12_(((i_8 * 8u) + 6u));
    S1_Three _e20 = at3_buf13_((i_8 * 8u));
    S1_Three _e21 = load3_buf11_res(i_8);
    q_2 = _e21;
    S1_Three _e23 = nothing();
    v = _e23;
    S1_Number _e26 = whole(0);
    viscosity_var = _e26;
    bool _e28 = frozen_buf9_(_e12, _e17);
    if (_e28) {
        q_2 = _e20;
        S1_Three _e29 = q_2;
        store3_buf8_(i_8, _e29);
    } else {
        S1_Three _e30 = q_2;
        S1_Three _e31 = number_op_sub(_e30, _e20);
        S1_Number _e33 = setting_buf5_(3);
        S1_Three _e34 = number_op_mul(_e31, _e33);
        v = _e34;
        S1_Number _e36 = material_buf6_(_e12, 0);
        viscosity_var = _e36;
        S1_Number _e38 = material_buf6_(_e12, 2);
        S1_Number _e40 = material_buf6_(_e12, 3);
        bool _e41 = op_less(_e40, _e38);
        if (_e41) {
            S1_Number _e42 = op_sub(_e38, _e17);
            S1_Number _e43 = op_sub(_e38, _e40);
            S1_Number _e44 = op_div(_e42, _e43);
            S1_Number _e46 = whole(0);
            S1_Number _e48 = whole(1);
            S1_Number _e49 = within(_e44, _e46, _e48);
            S1_Number _e50 = viscosity_var;
            S1_Number _e52 = material_buf6_(_e12, 1);
            S1_Number _e53 = viscosity_var;
            S1_Number _e54 = op_sub(_e52, _e53);
            S1_Number _e55 = op_mul(_e54, _e49);
            S1_Number _e56 = op_add(_e50, _e55);
            viscosity_var = _e56;
        }
    }
    S1_Three _e59 = v;
    put3_buf4_((i_8 * 5u), _e59);
    S1_Number _e64 = viscosity_var;
    store_buf3_res_res(((i_8 * 5u) + 3u), _e64);
    S1_Number _e73 = load_buf2_(((i_8 * 7u) + 6u));
    store_buf3_res_res(((i_8 * 5u) + 4u), _e73);
    S1_Three _e76 = q_2;
    put3_buf1_res((i_8 * 8u), _e76);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Number {
    uint low;
    uint high;
};
struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};
struct S2_Wide {
    uint low;
    uint high;
};
struct S1_Parts {
    S1_Number q;
    S1_Number r;
};
layout(std430, binding = 0) buffer Block0 { uint b_pred[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_res_res(uint k_45, S1_Number a_36) {
    b_state[(k_45 * 2u)] = a_36.low;
    b_state[((k_45 * 2u) + 1u)] = a_36.high;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put3_buf1_res(uint k_46, S1_Three a_37) {
    store_buf0_res_res(k_46, a_37.x);
    store_buf0_res_res((k_46 + 1u), a_37.y);
    store_buf0_res_res((k_46 + 2u), a_37.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf2_(uint k_47) {
    uint _e5 = b_lam[(k_47 * 2u)];
    uint _e12 = b_lam[((k_47 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf3_res_res(uint k_48, S1_Number a_38) {
    b_vtmp[(k_48 * 2u)] = a_38.low;
    b_vtmp[((k_48 * 2u) + 1u)] = a_38.high;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put3_buf4_(uint k_49, S1_Three a_39) {
    store_buf3_res_res(k_49, a_39.x);
    store_buf3_res_res((k_49 + 1u), a_39.y);
    store_buf3_res_res((k_49 + 2u), a_39.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number setting_buf5_(int k_50) {
    uint k_10_ = uint(k_50);
    uvec4 _e8 = b_c[(2u + (k_10_ / 2u))];
    S1_Number _e10 = pick(_e8, uint(k_50));
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf7_(uint k_52, S1_Number a_40) {
    b_pred[(k_52 * 2u)] = a_40.low;
    b_pred[((k_52 * 2u) + 1u)] = a_40.high;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store3_buf8_(uint k_53, S1_Three a_41) {
    store_buf7_((k_53 * 3u), a_41.x);
    store_buf7_(((k_53 * 3u) + 1u), a_41.y);
    store_buf7_(((k_53 * 3u) + 2u), a_41.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool frozen_buf9_(int m_3, S1_Number temperature_1) {
    bool local_8 = false;
    S1_Number _e3 = whole(0);
    S1_Number _e5 = material_buf6_(m_3, 9);
    bool _e6 = op_less(_e3, _e5);
    if (_e6) {
        S1_Number _e10 = material_buf6_(m_3, 7);
        bool _e11 = op_less(temperature_1, _e10);
        local_8 = _e11;
    } else {
        local_8 = false;
    }
    bool _e13 = local_8;
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf10_res_res(uint k_54) {
    uint _e5 = b_pred[(k_54 * 2u)];
    uint _e12 = b_pred[((k_54 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf12_(uint k_56) {
    uint _e5 = b_state[(k_56 * 2u)];
    uint _e12 = b_state[((k_56 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    S1_Three q_2 = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    S1_Three v = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    S1_Number viscosity_var = S1_Number(0u, 0u);
    uint i_10 = id_4.x;
    uint _e5 = b_c[0].x;
    if ((i_10 >= _e5)) {
        return;
    }
    S1_Number _e11 = load_buf12_(((i_10 * 8u) + 7u));
    int _e12 = floor_int(_e11);
    S1_Number _e17 = load_buf12_(((i_10 * 8u) + 6u));
    S1_Three _e20 = at3_buf13_((i_10 * 8u));
    S1_Three _e21 = load3_buf11_res(i_10);
    q_2 = _e21;
    S1_Three _e23 = nothing();
    v = _e23;
    S1_Number _e26 = whole(0);
    viscosity_var = _e26;
    bool _e28 = frozen_buf9_(_e12, _e17);
    if (_e28) {
        q_2 = _e20;
        S1_Three _e29 = q_2;
        store3_buf8_(i_10, _e29);
    } else {
        S1_Three _e30 = q_2;
        S1_Three _e31 = number_op_sub(_e30, _e20);
        S1_Number _e33 = setting_buf5_(3);
        S1_Three _e34 = number_op_mul(_e31, _e33);
        v = _e34;
        S1_Number _e36 = material_buf6_(_e12, 0);
        viscosity_var = _e36;
        S1_Number _e38 = material_buf6_(_e12, 2);
        S1_Number _e40 = material_buf6_(_e12, 3);
        bool _e41 = op_less(_e40, _e38);
        if (_e41) {
            S1_Number _e42 = op_sub(_e38, _e17);
            S1_Number _e43 = op_sub(_e38, _e40);
            S1_Number _e44 = op_div(_e42, _e43);
            S1_Number _e46 = whole(0);
            S1_Number _e48 = whole(1);
            S1_Number _e49 = within(_e44, _e46, _e48);
            S1_Number _e50 = viscosity_var;
            S1_Number _e52 = material_buf6_(_e12, 1);
            S1_Number _e53 = viscosity_var;
            S1_Number _e54 = op_sub(_e52, _e53);
            S1_Number _e55 = op_mul(_e54, _e49);
            S1_Number _e56 = op_add(_e50, _e55);
            viscosity_var = _e56;
        }
    }
    S1_Three _e59 = v;
    put3_buf4_((i_10 * 5u), _e59);
    S1_Number _e64 = viscosity_var;
    store_buf3_res_res(((i_10 * 5u) + 3u), _e64);
    S1_Number _e73 = load_buf2_(((i_10 * 7u) + 6u));
    store_buf3_res_res(((i_10 * 5u) + 4u), _e73);
    S1_Three _e76 = q_2;
    put3_buf1_res((i_10 * 8u), _e76);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_vtmp[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_rows[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_state[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number setting_buf0_res(int k_58) {
    uint k_9_ = uint(k_58);
    uvec4 _e8 = b_c[(2u + (k_9_ / 4u))];
    S1_Number _e10 = pick(_e8, uint(k_58));
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf1_(uint k_59) {
    uint _e3 = b_vtmp[k_59];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf2_(uint k_60, S1_Number a_34) {
    float v_1 = a_34.v;
    b_state[k_60] = floatBitsToUint(v_1);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put3_buf3_(uint k_61, S1_Three a_35) {
    store_buf2_(k_61, a_35.x);
    store_buf2_((k_61 + 1u), a_35.y);
    store_buf2_((k_61 + 2u), a_35.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three at3_buf4_(uint k_62) {
    S1_Number _e1 = load_buf1_(k_62);
    S1_Number _e4 = load_buf1_((k_62 + 1u));
    S1_Number _e7 = load_buf1_((k_62 + 2u));
    S1_Three _e8 = three(_e1, _e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf5_res_res(uint k_63) {
    uint _e3 = b_pred[k_63];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three load3_buf6_res(uint k_64) {
    S1_Number _e3 = load_buf5_res_res((k_64 * 3u));
    S1_Number _e8 = load_buf5_res_res(((k_64 * 3u) + 1u));
    S1_Number _e13 = load_buf5_res_res(((k_64 * 3u) + 2u));
    S1_Three _e14 = three(_e3, _e8, _e13);
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint neighbour_buf7_res(uint i_4, int k_65) {
    uint _e6 = b_c[0].y;
    uint _e15 = b_rows[(((i_4 * (_e6 + 1u)) + 1u) + uint(k_65))];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(int neighbours_buf8_res(uint i_5) {
    uint _e5 = b_c[0].y;
    uint _e10 = b_rows[(i_5 * (_e5 + 1u))];
    uint _e14 = b_c[0].y;
    return int(min(_e10, _e14));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_5 = gl_GlobalInvocationID;
    S1_Three sum_1 = S1_Three(S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    int k_2 = 0;
    uint i_8 = id_5.x;
    uint _e5 = b_c[0].x;
    if ((i_8 >= _e5)) {
        return;
    }
    S1_Three _e7 = load3_buf6_res(i_8);
    S1_Three _e10 = at3_buf4_((i_8 * 5u));
    S1_Three _e11 = nothing();
    sum_1 = _e11;
    int _e13 = neighbours_buf8_res(i_8);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e32 = k_2;
            k_2 = (_e32 + 1);
        }
        loop_init = false;
        int _e16 = k_2;
        if ((_e16 < _e13)) {
        } else {
            break;
        }
        {
            int _e18 = k_2;
            uint _e19 = neighbour_buf7_res(i_8, _e18);
            S1_Three _e20 = load3_buf6_res(_e19);
            S1_Three _e21 = number_op_sub(_e7, _e20);
            S1_Three _e22 = sum_1;
            S1_Three _e25 = at3_buf4_((_e19 * 5u));
            S1_Three _e26 = number_op_sub(_e25, _e10);
            S1_Number _e27 = dot3_(_e21, _e21);
            S1_Number _e28 = poly6_(_e27);
            S1_Three _e29 = number_op_mul(_e26, _e28);
            S1_Three _e30 = number_op_add(_e22, _e29);
            sum_1 = _e30;
        }
    }
    S1_Three _e34 = sum_1;
    S1_Number _e39 = load_buf1_(((i_8 * 5u) + 4u));
    S1_Three _e40 = number_op_mul(_e10, _e39);
    S1_Three _e41 = number_op_sub(_e34, _e40);
    sum_1 = _e41;
    S1_Three _e46 = sum_1;
    S1_Number _e51 = load_buf1_(((i_8 * 5u) + 3u));
    S1_Number _e53 = setting_buf0_res(0);
    S1_Number _e54 = op_mul(_e51, _e53);
    S1_Three _e55 = number_op_mul(_e46, _e54);
    S1_Three _e56 = number_op_add(_e10, _e55);
    put3_buf3_(((i_8 * 8u) + 3u), _e56);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Number {
    uint low;
    uint high;
};
struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};
struct S2_Wide {
    uint low;
    uint high;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_pred[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number setting_buf0_res(int k_58) {
    uint k_11_ = uint(k_58);
    uvec4 _e8 = b_c[(2u + (k_11_ / 2u))];
    S1_Number _e10 = pick(_e8, uint(k_58));
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf1_(uint k_59) {
    uint _e5 = b_vtmp[(k_59 * 2u)];
    uint _e12 = b_vtmp[((k_59 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf2_(uint k_60, S1_Number a_42) {
    b_state[(k_60 * 2u)] = a_42.low;
    b_state[((k_60 * 2u) + 1u)] = a_42.high;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put3_buf3_(uint k_61, S1_Three a_43) {
    store_buf2_(k_61, a_43.x);
    store_buf2_((k_61 + 1u), a_43.y);
    store_buf2_((k_61 + 2u), a_43.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf5_res_res(uint k_63) {
    uint _e5 = b_pred[(k_63 * 2u)];
    uint _e12 = b_pred[((k_63 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint neighbour_buf7_res(uint i_6, int k_65) {
    uint _e6 = b_c[0].y;
    uint _e15 = b_rows[(((i_6 * (_e6 + 1u)) + 1u) + uint(k_65))];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(int neighbours_buf8_res(uint i_7) {
    uint _e5 = b_c[0].y;
    uint _e10 = b_rows[(i_7 * (_e5 + 1u))];
    uint _e14 = b_c[0].y;
    return int(min(_e10, _e14));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_5 = gl_GlobalInvocationID;
    S1_Three sum_1 = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    int k_2 = 0;
    uint i_10 = id_5.x;
    uint _e5 = b_c[0].x;
    if ((i_10 >= _e5)) {
        return;
    }
    S1_Three _e7 = load3_buf6_res(i_10);
    S1_Three _e10 = at3_buf4_((i_10 * 5u));
    S1_Three _e11 = nothing();
    sum_1 = _e11;
    int _e13 = neighbours_buf8_res(i_10);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e32 = k_2;
            k_2 = (_e32 + 1);
        }
        loop_init_2 = false;
        int _e16 = k_2;
        if ((_e16 < _e13)) {
        } else {
            break;
        }
        {
            int _e18 = k_2;
            uint _e19 = neighbour_buf7_res(i_10, _e18);
            S1_Three _e20 = load3_buf6_res(_e19);
            S1_Three _e21 = number_op_sub(_e7, _e20);
            S1_Three _e22 = sum_1;
            S1_Three _e25 = at3_buf4_((_e19 * 5u));
            S1_Three _e26 = number_op_sub(_e25, _e10);
            S1_Number _e27 = dot3_(_e21, _e21);
            S1_Number _e28 = poly6_(_e27);
            S1_Three _e29 = number_op_mul(_e26, _e28);
            S1_Three _e30 = number_op_add(_e22, _e29);
            sum_1 = _e30;
        }
    }
    S1_Three _e34 = sum_1;
    S1_Number _e39 = load_buf1_(((i_10 * 5u) + 4u));
    S1_Three _e40 = number_op_mul(_e10, _e39);
    S1_Three _e41 = number_op_sub(_e34, _e40);
    sum_1 = _e41;
    S1_Three _e46 = sum_1;
    S1_Number _e51 = load_buf1_(((i_10 * 5u) + 3u));
    S1_Number _e53 = setting_buf0_res(0);
    S1_Number _e54 = op_mul(_e51, _e53);
    S1_Three _e55 = number_op_mul(_e46, _e54);
    S1_Three _e56 = number_op_add(_e10, _e55);
    put3_buf3_(((i_10 * 8u) + 3u), _e56);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_state[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number setting_buf0_res_res(int k_66) {
    uint k_11_ = uint(k_66);
    uvec4 _e8 = b_c[(2u + (k_11_ / 4u))];
    S1_Number _e10 = pick(_e8, uint(k_66));
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number material_buf1_(int m_4, int k_67) {
    S1_Number _e7 = setting_buf0_res_res(((43 + (m_4 * 10)) + k_67));
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf2_res(uint k_68, S1_Number a_36) {
    float v_1 = a_36.v;
    b_delta[k_68] = floatBitsToUint(v_1);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf3_res(uint k_69) {
    uint _e3 = b_state[k_69];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf4_(uint k_70) {
    uint _e3 = b_pred[k_70];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three load3_buf5_(uint k_71) {
    S1_Number _e3 = load_buf4_((k_71 * 3u));
    S1_Number _e8 = load_buf4_(((k_71 * 3u) + 1u));
    S1_Number _e13 = load_buf4_(((k_71 * 3u) + 2u));
    S1_Three _e14 = three(_e3, _e8, _e13);
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint neighbour_buf6_(uint i_6, int k_72) {
    uint _e6 = b_c[0].y;
    uint _e15 = b_rows[(((i_6 * (_e6 + 1u)) + 1u) + uint(k_72))];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(int neighbours_buf7_(uint i_7) {
    uint _e5 = b_c[0].y;
    uint _e10 = b_rows[(i_7 * (_e5 + 1u))];
    uint _e14 = b_c[0].y;
    return int(min(_e10, _e14));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_6 = gl_GlobalInvocationID;
    S1_Number sum_2 = S1_Number(0.0);
    int k_3 = 0;
    uint i_8 = id_6.x;
    uint _e5 = b_c[0].x;
    if ((i_8 >= _e5)) {
        return;
    }
    S1_Number _e11 = load_buf3_res(((i_8 * 8u) + 7u));
    int _e12 = floor_int(_e11);
    S1_Three _e13 = load3_buf5_(i_8);
    S1_Number _e18 = load_buf3_res(((i_8 * 8u) + 6u));
    S1_Number _e20 = whole(0);
    sum_2 = _e20;
    int _e22 = neighbours_buf7_(i_8);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e43 = k_3;
            k_3 = (_e43 + 1);
        }
        loop_init = false;
        int _e25 = k_3;
        if ((_e25 < _e22)) {
        } else {
            break;
        }
        {
            int _e27 = k_3;
            uint _e28 = neighbour_buf6_(i_8, _e27);
            S1_Three _e29 = load3_buf5_(_e28);
            S1_Three _e30 = number_op_sub(_e13, _e29);
            S1_Number _e31 = sum_2;
            S1_Number _e36 = load_buf3_res(((_e28 * 8u) + 6u));
            S1_Number _e37 = op_sub(_e36, _e18);
            S1_Number _e38 = dot3_(_e30, _e30);
            S1_Number _e39 = poly6_(_e38);
            S1_Number _e40 = op_mul(_e37, _e39);
            S1_Number _e41 = op_add(_e31, _e40);
            sum_2 = _e41;
        }
    }
    S1_Number _e45 = sum_2;
    S1_Number _e47 = material_buf1_(_e12, 6);
    S1_Number _e49 = setting_buf0_res_res(0);
    S1_Number _e50 = op_mul(_e47, _e49);
    S1_Number _e51 = op_mul(_e45, _e50);
    S1_Number _e52 = op_add(_e18, _e51);
    S1_Number _e56 = material_buf1_(_e12, 5);
    S1_Number _e58 = setting_buf0_res_res(4);
    S1_Number _e59 = op_mul(_e56, _e58);
    S1_Number _e61 = setting_buf0_res_res(42);
    S1_Number _e62 = op_sub(_e18, _e61);
    S1_Number _e63 = op_mul(_e59, _e62);
    S1_Number _e64 = op_sub(_e52, _e63);
    store_buf2_res((i_8 * 3u), _e64);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number setting_buf0_res_res(int k_66) {
    uint k_13_ = uint(k_66);
    uvec4 _e8 = b_c[(2u + (k_13_ / 2u))];
    S1_Number _e10 = pick(_e8, uint(k_66));
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf2_res(uint k_68, S1_Number a_44) {
    b_delta[(k_68 * 2u)] = a_44.low;
    b_delta[((k_68 * 2u) + 1u)] = a_44.high;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf3_res(uint k_69) {
    uint _e5 = b_state[(k_69 * 2u)];
    uint _e12 = b_state[((k_69 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf4_(uint k_70) {
    uint _e5 = b_pred[(k_70 * 2u)];
    uint _e12 = b_pred[((k_70 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint neighbour_buf6_(uint i_8, int k_72) {
    uint _e6 = b_c[0].y;
    uint _e15 = b_rows[(((i_8 * (_e6 + 1u)) + 1u) + uint(k_72))];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(int neighbours_buf7_(uint i_9) {
    uint _e5 = b_c[0].y;
    uint _e10 = b_rows[(i_9 * (_e5 + 1u))];
    uint _e14 = b_c[0].y;
    return int(min(_e10, _e14));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_6 = gl_GlobalInvocationID;
    S1_Number sum_2 = S1_Number(0u, 0u);
    int k_3 = 0;
    uint i_10 = id_6.x;
    uint _e5 = b_c[0].x;
    if ((i_10 >= _e5)) {
        return;
    }
    S1_Number _e11 = load_buf3_res(((i_10 * 8u) + 7u));
    int _e12 = floor_int(_e11);
    S1_Three _e13 = load3_buf5_(i_10);
    S1_Number _e18 = load_buf3_res(((i_10 * 8u) + 6u));
    S1_Number _e20 = whole(0);
    sum_2 = _e20;
    int _e22 = neighbours_buf7_(i_10);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e43 = k_3;
            k_3 = (_e43 + 1);
        }
        loop_init_2 = false;
        int _e25 = k_3;
        if ((_e25 < _e22)) {
        } else {
            break;
        }
        {
            int _e27 = k_3;
            uint _e28 = neighbour_buf6_(i_10, _e27);
            S1_Three _e29 = load3_buf5_(_e28);
            S1_Three _e30 = number_op_sub(_e13, _e29);
            S1_Number _e31 = sum_2;
            S1_Number _e36 = load_buf3_res(((_e28 * 8u) + 6u));
            S1_Number _e37 = op_sub(_e36, _e18);
            S1_Number _e38 = dot3_(_e30, _e30);
            S1_Number _e39 = poly6_(_e38);
            S1_Number _e40 = op_mul(_e37, _e39);
            S1_Number _e41 = op_add(_e31, _e40);
            sum_2 = _e41;
        }
    }
    S1_Number _e45 = sum_2;
    S1_Number _e47 = material_buf1_(_e12, 6);
    S1_Number _e49 = setting_buf0_res_res(0);
    S1_Number _e50 = op_mul(_e47, _e49);
    S1_Number _e51 = op_mul(_e45, _e50);
    S1_Number _e52 = op_add(_e18, _e51);
    S1_Number _e56 = material_buf1_(_e12, 5);
    S1_Number _e58 = setting_buf0_res_res(4);
    S1_Number _e59 = op_mul(_e56, _e58);
    S1_Number _e61 = setting_buf0_res_res(42);
    S1_Number _e62 = op_sub(_e18, _e61);
    S1_Number _e63 = op_mul(_e59, _e62);
    S1_Number _e64 = op_sub(_e52, _e63);
    store_buf2_res((i_10 * 3u), _e64);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_res_res_res(uint k_73, S1_Number a_37) {
    float v_1 = a_37.v;
    b_state[k_73] = floatBitsToUint(v_1);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put3_buf1_res_res(uint k_74, S1_Three a_38) {
    store_buf0_res_res_res(k_74, a_38.x);
    store_buf0_res_res_res((k_74 + 1u), a_38.y);
    store_buf0_res_res_res((k_74 + 2u), a_38.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number setting_buf2_res_res_res(int k_75) {
    uint k_13_ = uint(k_75);
    uvec4 _e8 = b_c[(2u + (k_13_ / 4u))];
    S1_Number _e10 = pick(_e8, uint(k_75));
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number material_buf3_(int m_5, int k_76) {
    S1_Number _e7 = setting_buf2_res_res_res(((43 + (m_5 * 10)) + k_76));
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool frozen_buf4_(int m_6, S1_Number temperature_2) {
    bool local_8 = false;
    S1_Number _e3 = whole(0);
    S1_Number _e5 = material_buf3_(m_6, 9);
    bool _e6 = op_less(_e3, _e5);
    if (_e6) {
        S1_Number _e10 = material_buf3_(m_6, 7);
        bool _e11 = op_less(temperature_2, _e10);
        local_8 = _e11;
    } else {
        local_8 = false;
    }
    bool _e13 = local_8;
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf5_res_res_res(uint k_77) {
    uint _e3 = b_state[k_77];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three at3_buf6_(uint k_78) {
    S1_Number _e1 = load_buf5_res_res_res(k_78);
    S1_Number _e4 = load_buf5_res_res_res((k_78 + 1u));
    S1_Number _e7 = load_buf5_res_res_res((k_78 + 2u));
    S1_Three _e8 = three(_e1, _e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf7_res_res(uint k_79) {
    uint _e3 = b_delta[k_79];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_7 = gl_GlobalInvocationID;
    bool local_2 = false;
    bool local_3 = false;
    uint i_8 = id_7.x;
    uint _e5 = b_c[0].x;
    if ((i_8 >= _e5)) {
        return;
    }
    S1_Number _e11 = load_buf5_res_res_res(((i_8 * 8u) + 7u));
    int _e12 = floor_int(_e11);
    S1_Number _e15 = load_buf7_res_res((i_8 * 3u));
    store_buf0_res_res_res(((i_8 * 8u) + 6u), _e15);
    S1_Three _e24 = at3_buf6_(((i_8 * 8u) + 3u));
    S1_Number _e26 = material_buf3_(_e12, 8);
    bool _e27 = frozen_buf4_(_e12, _e15);
    if (!(_e27)) {
        S1_Number _e32 = whole(0);
        bool _e33 = op_less(_e32, _e26);
        if (_e33) {
            S1_Number _e36 = dot3_(_e24, _e24);
            S1_Number _e37 = op_mul(_e26, _e26);
            bool _e38 = op_less(_e36, _e37);
            local_3 = _e38;
        } else {
            local_3 = false;
        }
        bool _e40 = local_3;
        local_2 = _e40;
    } else {
        local_2 = true;
    }
    bool _e42 = local_2;
    if (_e42) {
        S1_Three _e47 = nothing();
        put3_buf1_res_res(((i_8 * 8u) + 3u), _e47);
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Number {
    uint low;
    uint high;
};
struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};
struct S2_Wide {
    uint low;
    uint high;
};
layout(std430, binding = 0) buffer Block0 { uint b_state[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_res_res_res(uint k_73, S1_Number a_45) {
    b_state[(k_73 * 2u)] = a_45.low;
    b_state[((k_73 * 2u) + 1u)] = a_45.high;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put3_buf1_res_res(uint k_74, S1_Three a_46) {
    store_buf0_res_res_res(k_74, a_46.x);
    store_buf0_res_res_res((k_74 + 1u), a_46.y);
    store_buf0_res_res_res((k_74 + 2u), a_46.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number setting_buf2_res_res_res(int k_75) {
    uint k_15_ = uint(k_75);
    uvec4 _e8 = b_c[(2u + (k_15_ / 2u))];
    S1_Number _e10 = pick(_e8, uint(k_75));
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool frozen_buf4_(int m_6, S1_Number temperature_2) {
    bool local_9 = false;
    S1_Number _e3 = whole(0);
    S1_Number _e5 = material_buf3_(m_6, 9);
    bool _e6 = op_less(_e3, _e5);
    if (_e6) {
        S1_Number _e10 = material_buf3_(m_6, 7);
        bool _e11 = op_less(temperature_2, _e10);
        local_9 = _e11;
    } else {
        local_9 = false;
    }
    bool _e13 = local_9;
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf5_res_res_res(uint k_77) {
    uint _e5 = b_state[(k_77 * 2u)];
    uint _e12 = b_state[((k_77 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf7_res_res(uint k_79) {
    uint _e5 = b_delta[(k_79 * 2u)];
    uint _e12 = b_delta[((k_79 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_7 = gl_GlobalInvocationID;
    bool local_2 = false;
    bool local_3 = false;
    uint i_10 = id_7.x;
    uint _e5 = b_c[0].x;
    if ((i_10 >= _e5)) {
        return;
    }
    S1_Number _e11 = load_buf5_res_res_res(((i_10 * 8u) + 7u));
    int _e12 = floor_int(_e11);
    S1_Number _e15 = load_buf7_res_res((i_10 * 3u));
    store_buf0_res_res_res(((i_10 * 8u) + 6u), _e15);
    S1_Three _e24 = at3_buf6_(((i_10 * 8u) + 3u));
    S1_Number _e26 = material_buf3_(_e12, 8);
    bool _e27 = frozen_buf4_(_e12, _e15);
    if (!(_e27)) {
        S1_Number _e32 = whole(0);
        bool _e33 = op_less(_e32, _e26);
        if (_e33) {
            S1_Number _e36 = dot3_(_e24, _e24);
            S1_Number _e37 = op_mul(_e26, _e26);
            bool _e38 = op_less(_e36, _e37);
            local_3 = _e38;
        } else {
            local_3 = false;
        }
        bool _e40 = local_3;
        local_2 = _e40;
    } else {
        local_2 = true;
    }
    bool _e42 = local_2;
    if (_e42) {
        S1_Three _e47 = nothing();
        put3_buf1_res_res(((i_10 * 8u) + 3u), _e47);
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Number {
    float v;
};
struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};
layout(std430, binding = 0) buffer Block0 { uint b_contact[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_res_res_res_res(uint k_80, S1_Number a_39) {
    float v_1 = a_39.v;
    b_contact[k_80] = floatBitsToUint(v_1);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put3_buf1_res_res_res(uint k_81, S1_Three a_40) {
    store_buf0_res_res_res_res(k_81, a_40.x);
    store_buf0_res_res_res_res((k_81 + 1u), a_40.y);
    store_buf0_res_res_res_res((k_81 + 2u), a_40.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_8 = gl_GlobalInvocationID;
    uint _e5 = b_c[0].x;
    if ((id_8.x >= _e5)) {
        return;
    }
    S1_Three _e10 = nothing();
    put3_buf1_res_res_res((id_8.x * 4u), _e10);
    S1_Number _e17 = whole(0);
    store_buf0_res_res_res_res(((id_8.x * 4u) + 3u), _e17);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Number {
    uint low;
    uint high;
};
struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};
layout(std430, binding = 0) buffer Block0 { uint b_contact[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_res_res_res_res(uint k_80, S1_Number a_47) {
    b_contact[(k_80 * 2u)] = a_47.low;
    b_contact[((k_80 * 2u) + 1u)] = a_47.high;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put3_buf1_res_res_res(uint k_81, S1_Three a_48) {
    store_buf0_res_res_res_res(k_81, a_48.x);
    store_buf0_res_res_res_res((k_81 + 1u), a_48.y);
    store_buf0_res_res_res_res((k_81 + 2u), a_48.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_contact[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_res_res_res_res_res(uint k_82, S1_Number a_41) {
    float v_1 = a_41.v;
    b_out[k_82] = floatBitsToUint(v_1);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store3_buf1_res(uint k_83, S1_Three a_42) {
    store_buf0_res_res_res_res_res((k_83 * 3u), a_42.x);
    store_buf0_res_res_res_res_res(((k_83 * 3u) + 1u), a_42.y);
    store_buf0_res_res_res_res_res(((k_83 * 3u) + 2u), a_42.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf2_res(uint k_84) {
    uint _e3 = b_pred[k_84];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three load3_buf3_(uint k_85) {
    S1_Number _e3 = load_buf2_res((k_85 * 3u));
    S1_Number _e8 = load_buf2_res(((k_85 * 3u) + 1u));
    S1_Number _e13 = load_buf2_res(((k_85 * 3u) + 2u));
    S1_Three _e14 = three(_e3, _e8, _e13);
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf4_res(uint k_86) {
    uint _e3 = b_contact[k_86];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three at3_buf5_(uint k_87) {
    S1_Number _e1 = load_buf4_res(k_87);
    S1_Number _e4 = load_buf4_res((k_87 + 1u));
    S1_Number _e7 = load_buf4_res((k_87 + 2u));
    S1_Three _e8 = three(_e1, _e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf6_(uint k_88) {
    uint _e3 = b_sdf[k_88];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three at3_buf7_(uint k_89) {
    S1_Number _e1 = load_buf6_(k_89);
    S1_Number _e4 = load_buf6_((k_89 + 1u));
    S1_Number _e7 = load_buf6_((k_89 + 2u));
    S1_Three _e8 = three(_e1, _e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_9 = gl_GlobalInvocationID;
    S1_Three push_1 = S1_Three(S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    S1_Three turn = S1_Three(S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    int n = 0;
    uint i_8 = id_9.x;
    uint _e5 = b_c[0].z;
    if ((i_8 >= _e5)) {
        return;
    }
    uint _e10 = b_c[0].w;
    S1_Three _e16 = at3_buf7_(((_e10 + (i_8 * 16u)) + 1u));
    S1_Three _e17 = nothing();
    push_1 = _e17;
    S1_Three _e19 = nothing();
    turn = _e19;
    uint _e24 = b_c[0].x;
    int n_end14_ = int(_e24);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e74 = n;
            n = (_e74 + 1);
        }
        loop_init = false;
        int _e28 = n;
        if ((_e28 < n_end14_)) {
        } else {
            break;
        }
        {
            int _e30 = n;
            uint k_90 = uint(_e30);
            S1_Number _e36 = load_buf4_res(((k_90 * 4u) + 3u));
            int _e37 = floor_int(_e36);
            if ((_e37 != (int(i_8) + 1))) {
                continue;
            }
            S1_Three _e44 = at3_buf5_((k_90 * 4u));
            S1_Three _e45 = load3_buf3_(k_90);
            S1_Three _e46 = number_op_sub(_e45, _e16);
            S1_Three _e47 = push_1;
            S1_Three _e48 = number_op_add(_e47, _e44);
            push_1 = _e48;
            S1_Three _e49 = turn;
            S1_Number _e52 = op_mul(_e46.y, _e44.z);
            S1_Number _e55 = op_mul(_e46.z, _e44.y);
            S1_Number _e56 = op_sub(_e52, _e55);
            S1_Number _e59 = op_mul(_e46.z, _e44.x);
            S1_Number _e62 = op_mul(_e46.x, _e44.z);
            S1_Number _e63 = op_sub(_e59, _e62);
            S1_Number _e66 = op_mul(_e46.x, _e44.y);
            S1_Number _e69 = op_mul(_e46.y, _e44.x);
            S1_Number _e70 = op_sub(_e66, _e69);
            S1_Three _e71 = three(_e56, _e63, _e70);
            S1_Three _e72 = number_op_add(_e49, _e71);
            turn = _e72;
        }
    }
    S1_Three _e78 = push_1;
    store3_buf1_res((i_8 * 2u), _e78);
    S1_Three _e83 = turn;
    store3_buf1_res(((i_8 * 2u) + 1u), _e83);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_res_res_res_res_res(uint k_82, S1_Number a_49) {
    b_out[(k_82 * 2u)] = a_49.low;
    b_out[((k_82 * 2u) + 1u)] = a_49.high;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store3_buf1_res(uint k_83, S1_Three a_50) {
    store_buf0_res_res_res_res_res((k_83 * 3u), a_50.x);
    store_buf0_res_res_res_res_res(((k_83 * 3u) + 1u), a_50.y);
    store_buf0_res_res_res_res_res(((k_83 * 3u) + 2u), a_50.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf2_res(uint k_84) {
    uint _e5 = b_pred[(k_84 * 2u)];
    uint _e12 = b_pred[((k_84 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf4_res(uint k_86) {
    uint _e5 = b_contact[(k_86 * 2u)];
    uint _e12 = b_contact[((k_86 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf6_(uint k_88) {
    uint _e5 = b_sdf[(k_88 * 2u)];
    uint _e12 = b_sdf[((k_88 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_9 = gl_GlobalInvocationID;
    S1_Three push_1 = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    S1_Three turn = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    int n = 0;
    uint i_10 = id_9.x;
    uint _e5 = b_c[0].z;
    if ((i_10 >= _e5)) {
        return;
    }
    uint _e10 = b_c[0].w;
    S1_Three _e16 = at3_buf7_(((_e10 + (i_10 * 16u)) + 1u));
    S1_Three _e17 = nothing();
    push_1 = _e17;
    S1_Three _e19 = nothing();
    turn = _e19;
    uint _e24 = b_c[0].x;
    int n_end16_ = int(_e24);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e74 = n;
            n = (_e74 + 1);
        }
        loop_init_2 = false;
        int _e28 = n;
        if ((_e28 < n_end16_)) {
        } else {
            break;
        }
        {
            int _e30 = n;
            uint k_90 = uint(_e30);
            S1_Number _e36 = load_buf4_res(((k_90 * 4u) + 3u));
            int _e37 = floor_int(_e36);
            if ((_e37 != (int(i_10) + 1))) {
                continue;
            }
            S1_Three _e44 = at3_buf5_((k_90 * 4u));
            S1_Three _e45 = load3_buf3_(k_90);
            S1_Three _e46 = number_op_sub(_e45, _e16);
            S1_Three _e47 = push_1;
            S1_Three _e48 = number_op_add(_e47, _e44);
            push_1 = _e48;
            S1_Three _e49 = turn;
            S1_Number _e52 = op_mul(_e46.y, _e44.z);
            S1_Number _e55 = op_mul(_e46.z, _e44.y);
            S1_Number _e56 = op_sub(_e52, _e55);
            S1_Number _e59 = op_mul(_e46.z, _e44.x);
            S1_Number _e62 = op_mul(_e46.x, _e44.z);
            S1_Number _e63 = op_sub(_e59, _e62);
            S1_Number _e66 = op_mul(_e46.x, _e44.y);
            S1_Number _e69 = op_mul(_e46.y, _e44.x);
            S1_Number _e70 = op_sub(_e66, _e69);
            S1_Three _e71 = three(_e56, _e63, _e70);
            S1_Three _e72 = number_op_add(_e49, _e71);
            turn = _e72;
        }
    }
    S1_Three _e78 = push_1;
    store3_buf1_res((i_10 * 2u), _e78);
    S1_Three _e83 = turn;
    store3_buf1_res(((i_10 * 2u) + 1u), _e83);
    return;
}

)")};

inline Kernel predict(bool exact) {
    if (exact)
        return {joined(kMetal, {0, 30, 2, 31, 32, 3, 33, 34, 35, 36, 37, 38, 9, 39, 11, 12, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 17, 56, 19, 20, 21, 22, 57, 24, 58, 26, 27, 28, 29}),
            joined(kGlsl, {0, 31, 2, 3, 4, 5, 32, 33, 34, 35, 36, 10, 37, 12, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 22, 59, 60, 61, 62, 27, 28, 63, 64}), 3};
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30}), 3};
}

inline Kernel pressure(bool exact) {
    if (exact)
        return {joined(kMetal, {0, 30, 2, 31, 32, 59, 60, 33, 35, 3, 36, 37, 9, 40, 61, 39, 41, 42, 43, 44, 45, 46, 47, 48, 62, 34, 63, 17, 53, 82, 51, 55, 83, 50, 52, 64, 11, 38, 66, 67, 68, 69, 56, 70, 20, 84, 72, 85, 74, 75, 76, 77, 86, 79, 80, 87}),
            joined(kGlsl, {0, 92, 66, 67, 68, 4, 5, 32, 33, 34, 35, 36, 10, 37, 12, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 93, 94, 71, 95, 74, 96, 97, 98, 99, 100, 101, 102, 103, 104, 84, 105, 106, 107, 108, 89, 109, 110}), 4};
    return {joined(kMetal, {0, 1, 2, 59, 60, 5, 3, 6, 7, 9, 13, 61, 10, 14, 62, 4, 63, 17, 16, 15, 64, 11, 8, 65, 66, 67, 68, 69, 18, 70, 20, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81}),
            joined(kGlsl, {0, 65, 66, 67, 68, 4, 5, 6, 7, 8, 9, 10, 11, 12, 14, 15, 16, 17, 18, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91}), 4};
}

inline Kernel correct(bool exact) {
    if (exact)
        return {joined(kMetal, {0, 30, 2, 31, 32, 3, 33, 36, 37, 35, 9, 40, 61, 39, 41, 42, 43, 44, 45, 46, 47, 48, 62, 34, 63, 11, 17, 53, 82, 51, 55, 83, 50, 52, 64, 96, 89, 20, 97, 91, 85, 92, 93, 94, 98}),
            joined(kGlsl, {0, 124, 66, 112, 113, 4, 5, 32, 33, 34, 35, 10, 37, 12, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 93, 94, 71, 95, 125, 115, 126, 127, 128, 129, 120, 130, 131, 132}), 4};
    return {joined(kMetal, {0, 1, 2, 3, 6, 7, 5, 9, 13, 61, 10, 14, 62, 4, 63, 65, 11, 17, 16, 15, 64, 88, 89, 20, 90, 91, 73, 92, 93, 94, 95}),
            joined(kGlsl, {0, 111, 66, 112, 113, 4, 5, 6, 7, 8, 10, 11, 12, 14, 15, 16, 17, 18, 69, 70, 71, 72, 73, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123}), 4};
}

inline Kernel apply(bool exact) {
    if (exact)
        return {joined(kMetal, {0, 30, 2, 60, 31, 32, 3, 33, 39, 11, 36, 37, 35, 9, 66, 41, 40, 42, 43, 44, 45, 46, 47, 48, 17, 61, 34, 38, 67, 68, 53, 82, 51, 55, 62, 83, 50, 52, 69, 99, 100, 101, 12, 102, 103, 104, 97, 91, 57, 24, 116, 106, 107, 117, 109, 110, 118, 112, 119, 114, 120}),
            joined(kGlsl, {0, 158, 134, 135, 136, 4, 5, 32, 33, 34, 35, 36, 10, 37, 12, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 93, 94, 74, 96, 97, 98, 159, 138, 160, 161, 141, 162, 163, 164, 165, 166, 167, 148, 168, 169, 151, 170, 171, 154, 172, 156, 173}), 4};
    return {joined(kMetal, {0, 1, 2, 60, 3, 10, 11, 6, 7, 5, 9, 66, 14, 17, 13, 61, 4, 8, 67, 68, 16, 62, 15, 69, 65, 99, 100, 101, 12, 102, 103, 104, 90, 91, 23, 24, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115}),
            joined(kGlsl, {0, 133, 134, 135, 136, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 69, 70, 73, 74, 75, 76, 77, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157}), 4};
}

inline Kernel velocity(bool exact) {
    if (exact)
        return {joined(kMetal, {0, 30, 2, 31, 32, 38, 33, 3, 35, 9, 34, 36, 37, 41, 40, 42, 43, 44, 45, 46, 39, 47, 48, 17, 61, 12, 49, 50, 51, 52, 56, 70, 132, 97, 122, 123, 124, 133, 126, 127, 117, 128, 134, 130, 131}),
            joined(kGlsl, {0, 193, 175, 176, 177, 4, 5, 32, 33, 34, 35, 36, 10, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 55, 93, 194, 195, 196, 197, 198, 199, 184, 200, 201, 202, 203, 189, 204, 191, 205}), 4};
    return {joined(kMetal, {0, 1, 2, 8, 3, 5, 9, 4, 6, 7, 14, 17, 13, 61, 12, 15, 10, 18, 70, 121, 90, 122, 123, 124, 125, 126, 127, 108, 128, 129, 130, 131}),
            joined(kGlsl, {0, 174, 175, 176, 177, 4, 5, 6, 7, 8, 9, 10, 11, 13, 14, 15, 16, 18, 69, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192}), 4};
}

inline Kernel viscosity(bool exact) {
    if (exact)
        return {joined(kMetal, {0, 30, 2, 31, 3, 33, 35, 9, 40, 61, 39, 11, 41, 42, 43, 44, 45, 46, 47, 48, 17, 34, 63, 62, 36, 37, 102, 140, 141, 137, 138, 85, 92, 93, 94, 139}),
            joined(kGlsl, {0, 219, 206, 207, 208, 4, 5, 32, 33, 34, 35, 10, 37, 12, 39, 40, 41, 42, 43, 44, 45, 46, 47, 55, 93, 94, 71, 220, 221, 222, 223, 213, 224, 215, 225, 226, 227}), 4};
    return {joined(kMetal, {0, 1, 2, 3, 5, 9, 13, 61, 10, 11, 14, 17, 4, 63, 62, 6, 7, 102, 135, 136, 137, 138, 73, 92, 93, 94, 139}),
            joined(kGlsl, {0, 111, 206, 207, 208, 4, 5, 6, 7, 8, 10, 11, 12, 14, 15, 18, 69, 70, 71, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218}), 4};
}

inline Kernel heat(bool exact) {
    if (exact)
        return {joined(kMetal, {0, 30, 2, 31, 38, 33, 3, 35, 40, 61, 39, 41, 42, 43, 44, 45, 46, 47, 48, 34, 63, 62, 36, 37, 102, 142, 141, 149, 150, 145, 146, 147, 148}),
            joined(kGlsl, {0, 219, 66, 228, 113, 4, 5, 32, 33, 34, 35, 36, 37, 39, 40, 41, 42, 43, 44, 45, 46, 47, 93, 94, 71, 238, 230, 239, 240, 241, 234, 242, 243, 244}), 4};
    return {joined(kMetal, {0, 1, 2, 8, 3, 5, 13, 61, 10, 14, 4, 63, 62, 6, 7, 102, 142, 136, 143, 144, 145, 146, 147, 148}),
            joined(kGlsl, {0, 111, 66, 228, 113, 4, 5, 6, 7, 8, 9, 11, 14, 15, 69, 70, 71, 229, 230, 231, 232, 233, 234, 235, 236, 237}), 4};
}

inline Kernel settle(bool exact) {
    if (exact)
        return {joined(kMetal, {0, 30, 2, 31, 38, 33, 3, 36, 37, 34, 35, 39, 41, 40, 42, 43, 44, 45, 46, 47, 48, 62, 9, 56, 70, 20, 151, 152, 156, 154, 116, 155}),
            joined(kGlsl, {0, 254, 134, 4, 5, 32, 33, 34, 35, 36, 10, 37, 39, 40, 41, 42, 43, 44, 45, 46, 47, 94, 255, 256, 257, 248, 258, 259, 251, 260, 261}), 2};
    return {joined(kMetal, {0, 1, 2, 8, 3, 6, 7, 4, 5, 10, 14, 62, 9, 18, 70, 20, 151, 152, 153, 154, 105, 155}),
            joined(kGlsl, {0, 1, 134, 4, 5, 6, 7, 8, 9, 10, 11, 15, 70, 245, 246, 247, 248, 249, 250, 251, 252, 253}), 2};
}

inline Kernel clear(bool exact) {
    if (exact)
        return {joined(kMetal, {0, 30, 2, 3, 33, 35, 9, 56, 70, 157}),
            joined(kGlsl, {0, 266, 4, 5, 32, 34, 10, 267, 268, 265}), 1};
    return {joined(kMetal, {0, 1, 2, 3, 5, 9, 18, 70, 157}),
            joined(kGlsl, {0, 262, 4, 5, 7, 10, 263, 264, 265}), 1};
}

inline Kernel bodies(bool exact) {
    if (exact)
        return {joined(kMetal, {0, 30, 2, 31, 3, 33, 35, 9, 38, 40, 61, 39, 11, 41, 42, 43, 44, 45, 46, 47, 48, 56, 19, 132, 158, 150, 159, 163, 161, 162}),
            joined(kGlsl, {0, 219, 269, 135, 270, 4, 5, 32, 34, 36, 10, 37, 12, 39, 40, 41, 42, 43, 44, 45, 46, 47, 93, 280, 281, 282, 274, 283, 276, 284, 278, 285}), 4};
    return {joined(kMetal, {0, 1, 2, 3, 5, 9, 8, 13, 61, 10, 11, 14, 18, 19, 121, 158, 144, 159, 160, 161, 162}),
            joined(kGlsl, {0, 111, 269, 135, 270, 4, 5, 7, 9, 10, 11, 12, 14, 15, 69, 271, 272, 273, 274, 275, 276, 277, 278, 279}), 4};
}

} // namespace nemi::compute::liqua
