// Made by tools/fledge/shaders.py from liqua_lattice.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::liqua_lattice {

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
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 shape;
    int4 dirs[19];
    uint4 c[3];
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 cell_of(uint i, uint3 shape) {
    return int3(int(i % shape.x), int((i / shape.x) % shape.y), int(i / (shape.x * shape.y)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number whole(int n) {
    return S1_Number{float(n)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three three(S1_Number x, S1_Number y, S1_Number z) {
    return S1_Three{x, y, z};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint at(uint3 p, uint3 shape) {
    return p.x + (shape.x * (p.y + (shape.y * p.z)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool outside(uint3 p, uint3 shape) {
    return ((p.x >= shape.x) || (p.y >= shape.y)) || (p.z >= shape.z);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_mul(S1_Number a, S1_Number b) {
    return S1_Number{a.v * b.v};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three number_op_mul(S1_Three a, S1_Number n) {
    return three(op_mul(a.x, n), op_mul(a.y, n), op_mul(a.z, n));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three direction(int4 d) {
    return three(whole(d.x), whole(d.y), whole(d.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool op_less(S1_Number a, S1_Number b) {
    return a.v < b.v;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three over(S1_Three a, S1_Number n) {
    return three(op_div(a.x, n), op_div(a.y, n), op_div(a.z, n));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_sub(S1_Number a, S1_Number b) {
    return S1_Number{a.v - b.v};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number dot3(S1_Three a, S1_Three b) {
    return op_add(op_add(op_mul(a.x, b.x), op_mul(a.y, b.y)), op_mul(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three number_op_sub(S1_Three a, S1_Three b) {
    return three(op_sub(a.x, b.x), op_sub(a.y, b.y), op_sub(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_neg(S1_Number a) {
    return S1_Number{-a.v};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number size(S1_Number a) {
    if (op_less(a, whole(0))) {
        return op_neg(a);
    }
    return a;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_buf0(device uint* words, uint k, S1_Number a) {
    float v = a.v;
    words[k] = as_type<uint>(v);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf1(const device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* before [[buffer(0)]], const device uint* obstacle [[buffer(1)]], device uint* after [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.shape.w) {
        return;
    }
    uint row = i * 19u;
    if (obstacle[i] != 0u) {
        for (int q = 0, q_end1 = 19; q < q_end1; q++) {
            store_buf0(after, row + uint(q), load_buf1(before, row + uint(q)));
        }
        return;
    }
    uint3 shape = params.shape.xyz;
    int3 cell = cell_of(i, shape);
    S1_Number zero = whole(0);
    S1_Three nothing = three(zero, zero, zero);
    S1_Number f[19];
    for (int i_2 = 0; i_2 < 19; i_2++) { f[i_2] = zero; }
    S1_Number density = zero;
    S1_Three momentum = nothing;
    for (int q = 0, q_end3 = 19; q < q_end3; q++) {
        int4 d = params.dirs[q];
        uint3 from = uint3(uint3(cell - d.xyz));
        uint j = at(from, shape);
        bool wall = outside(from, shape);
        if (!wall) {
            wall = obstacle[j] != 0u;
        }
        uint k = select((j * 19u) + uint(q), row + uint(d.w), wall);
        f[q] = load_buf1(before, k);
        density = op_add(density, f[q]);
        momentum = number_op_add(momentum, number_op_mul(direction(d), f[q]));
    }
    S1_Three speed = nothing;
    if (op_less(zero, density)) {
        speed = over(momentum, density);
    }
    S1_Number settle = pick(params.c[0], 0u);
    S1_Number straight = pick(params.c[vector(1u)], 1u);
    S1_Number slanted = pick(params.c[vector(2u)], 2u);
    S1_Number base = op_sub(whole(1), op_mul(pick(params.c[vector(3u)], 3u), dot3(speed, speed)));
    S1_Number square = pick(params.c[vector(4u)], 4u);
    S1_Number result[19];
    for (int i_4 = 0; i_4 < 19; i_4++) { result[i_4] = zero; }
    S1_Number moving = zero;
    S1_Three sum = nothing;
    bool valid = true;
    for (int q = 1, q_end5 = 19; q < q_end5; q++) {
        S1_Three v = direction(params.dirs[q]);
        S1_Number along = dot3(v, speed);
        S1_Number factor = op_add(op_add(base, op_mul(whole(3), along)), op_mul(square, op_mul(along, along)));
        S1_Number weight = slanted;
        if (q <= 6) {
            weight = straight;
        }
        S1_Number rest = op_mul(op_mul(density, weight), factor);
        S1_Number there = op_add(f[q], op_mul(settle, op_sub(rest, f[q])));
        if (op_less(there, zero)) {
            valid = false;
        }
        result[q] = there;
        moving = op_add(moving, there);
        sum = number_op_add(sum, number_op_mul(v, there));
    }
    S1_Three error = number_op_sub(momentum, sum);
    for (int a = 0, a_end6 = 3; a < a_end6; a++) {
        S1_Number part = error.z;
        if (a == 0) {
            part = error.x;
        }
        if (a == 1) {
            part = error.y;
        }
        int q = 1 + 2 * a;
        if (op_less(part, zero)) {
            q += 1;
        }
        result[q] = op_add(result[q], size(part));
        moving = op_add(moving, size(part));
    }
    if (op_less(density, moving)) {
        valid = false;
    }
    result[0] = op_sub(density, moving);
    for (int q = 0, q_end7 = 19; q < q_end7; q++) {
        S1_Number there = f[q];
        if (valid) {
            there = result[q];
        }
        store_buf0(after, row + uint(q), there);
    }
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number whole(int n) {
    return _number(uint(n) << 16, uint(n >> 16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_add(S1_Number a, S1_Number b) {
    uint low = a.low + b.low;
    return _number(low, (a.high + b.high) + select(uint(0), uint(1), low < a.low));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool _negative(S1_Number a) {
    return int(a.high) < 0;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_sub(S1_Number a, S1_Number b) {
    return _number(a.low - b.low, (a.high - b.high) - select(uint(0), uint(1), a.low < b.low));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool op_less(S1_Number a, S1_Number b) {
    if (a.high != b.high) {
        return int(a.high) < int(b.high);
    }
    return a.low < b.low;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_buf0(device uint* words, uint k, S1_Number a) {
    words[k * 2u] = a.low;
    words[(k * 2u) + 1u] = a.high;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf1(const device uint* words, uint k) {
    return _number(words[k * 2u], words[(k * 2u) + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* before [[buffer(0)]], const device uint* obstacle [[buffer(1)]], device uint* after [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.shape.w) {
        return;
    }
    uint row = i * 19u;
    if (obstacle[i] != 0u) {
        for (int q = 0, q_end2 = 19; q < q_end2; q++) {
            store_buf0(after, row + uint(q), load_buf1(before, row + uint(q)));
        }
        return;
    }
    uint3 shape = params.shape.xyz;
    int3 cell = cell_of(i, shape);
    S1_Number zero = whole(0);
    S1_Three nothing = three(zero, zero, zero);
    S1_Number f[19];
    for (int i_3 = 0; i_3 < 19; i_3++) { f[i_3] = zero; }
    S1_Number density = zero;
    S1_Three momentum = nothing;
    for (int q = 0, q_end4 = 19; q < q_end4; q++) {
        int4 d = params.dirs[q];
        uint3 from = uint3(uint3(cell - d.xyz));
        uint j = at(from, shape);
        bool wall = outside(from, shape);
        if (!wall) {
            wall = obstacle[j] != 0u;
        }
        uint k = select((j * 19u) + uint(q), row + uint(d.w), wall);
        f[q] = load_buf1(before, k);
        density = op_add(density, f[q]);
        momentum = number_op_add(momentum, number_op_mul(direction(d), f[q]));
    }
    S1_Three speed = nothing;
    if (op_less(zero, density)) {
        speed = over(momentum, density);
    }
    S1_Number settle = pick(params.c[0], 0u);
    S1_Number straight = pick(params.c[vector(1u)], 1u);
    S1_Number slanted = pick(params.c[vector(2u)], 2u);
    S1_Number base = op_sub(whole(1), op_mul(pick(params.c[vector(3u)], 3u), dot3(speed, speed)));
    S1_Number square = pick(params.c[vector(4u)], 4u);
    S1_Number result[19];
    for (int i_5 = 0; i_5 < 19; i_5++) { result[i_5] = zero; }
    S1_Number moving = zero;
    S1_Three sum = nothing;
    bool valid = true;
    for (int q = 1, q_end6 = 19; q < q_end6; q++) {
        S1_Three v = direction(params.dirs[q]);
        S1_Number along = dot3(v, speed);
        S1_Number factor = op_add(op_add(base, op_mul(whole(3), along)), op_mul(square, op_mul(along, along)));
        S1_Number weight = slanted;
        if (q <= 6) {
            weight = straight;
        }
        S1_Number rest = op_mul(op_mul(density, weight), factor);
        S1_Number there = op_add(f[q], op_mul(settle, op_sub(rest, f[q])));
        if (op_less(there, zero)) {
            valid = false;
        }
        result[q] = there;
        moving = op_add(moving, there);
        sum = number_op_add(sum, number_op_mul(v, there));
    }
    S1_Three error = number_op_sub(momentum, sum);
    for (int a = 0, a_end7 = 3; a < a_end7; a++) {
        S1_Number part = error.z;
        if (a == 0) {
            part = error.x;
        }
        if (a == 1) {
            part = error.y;
        }
        int q = 1 + 2 * a;
        if (op_less(part, zero)) {
            q += 1;
        }
        result[q] = op_add(result[q], size(part));
        moving = op_add(moving, size(part));
    }
    if (op_less(density, moving)) {
        valid = false;
    }
    result[0] = op_sub(density, moving);
    for (int q = 0, q_end8 = 19; q < q_end8; q++) {
        S1_Number there = f[q];
        if (valid) {
            there = result[q];
        }
        store_buf0(after, row + uint(q), there);
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number flux(S1_Number mass, S1_Number speed) {
    S1_Number most = op_div(whole(1), whole(8));
    S1_Number along = speed;
    if (op_less(most, speed)) {
        along = most;
    }
    if (op_less(speed, whole(0))) {
        along = whole(0);
    }
    return op_mul(mass, op_add(op_div(whole(1), whole(32)), along));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf2(const device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* fluid [[buffer(0)]], const device uint* wall [[buffer(1)]], const device uint* before [[buffer(2)]], device uint* after [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.shape.w) {
        return;
    }
    S1_Number initial = load_buf1(before, i);
    if (wall[i] != 0u) {
        store_buf0(after, i, initial);
        return;
    }
    uint3 shape = params.shape.xyz;
    int3 cell = cell_of(i, shape);
    S1_Number zero = whole(0);
    S1_Three origin = three(zero, zero, zero);
    S1_Number value = initial;
    for (int q = 0, q_end1 = 7; q < q_end1; q++) {
        int4 d = params.dirs[q];
        uint3 from = uint3(uint3(cell + d.xyz));
        if (outside(from, shape)) {
            continue;
        }
        uint j = at(from, shape);
        if (wall[j] != 0u) {
            continue;
        }
        S1_Number density = zero;
        S1_Three v = three(zero, zero, zero);
        for (int k = 0, k_end2 = 19; k < k_end2; k++) {
            S1_Number f = load_buf2(fluid, (j * 19u) + uint(k));
            density = op_add(density, f);
            v = number_op_add(v, number_op_mul(direction(params.dirs[k]), f));
        }
        if (op_less(zero, density)) {
            v = over(v, density);
        }
        if (q == 0) {
            origin = v;
            continue;
        }
        S1_Three way = direction(d);
        S1_Number incoming = flux(load_buf1(before, j), op_neg(dot3(v, way)));
        S1_Number outgoing = flux(initial, dot3(origin, way));
        value = op_add(value, op_sub(incoming, outgoing));
    }
    store_buf0(after, i, value);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf2(const device uint* words, uint k) {
    return _number(words[k * 2u], words[(k * 2u) + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* fluid [[buffer(0)]], const device uint* wall [[buffer(1)]], const device uint* before [[buffer(2)]], device uint* after [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.shape.w) {
        return;
    }
    S1_Number initial = load_buf1(before, i);
    if (wall[i] != 0u) {
        store_buf0(after, i, initial);
        return;
    }
    uint3 shape = params.shape.xyz;
    int3 cell = cell_of(i, shape);
    S1_Number zero = whole(0);
    S1_Three origin = three(zero, zero, zero);
    S1_Number value = initial;
    for (int q = 0, q_end2 = 7; q < q_end2; q++) {
        int4 d = params.dirs[q];
        uint3 from = uint3(uint3(cell + d.xyz));
        if (outside(from, shape)) {
            continue;
        }
        uint j = at(from, shape);
        if (wall[j] != 0u) {
            continue;
        }
        S1_Number density = zero;
        S1_Three v = three(zero, zero, zero);
        for (int k = 0, k_end3 = 19; k < k_end3; k++) {
            S1_Number f = load_buf2(fluid, (j * 19u) + uint(k));
            density = op_add(density, f);
            v = number_op_add(v, number_op_mul(direction(params.dirs[k]), f));
        }
        if (op_less(zero, density)) {
            v = over(v, density);
        }
        if (q == 0) {
            origin = v;
            continue;
        }
        S1_Three way = direction(d);
        S1_Number incoming = flux(load_buf1(before, j), op_neg(dot3(v, way)));
        S1_Number outgoing = flux(initial, dot3(origin, way));
        value = op_add(value, op_sub(incoming, outgoing));
    }
    store_buf0(after, i, value);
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
struct Params {
    uvec4 shape;
    ivec4 dirs[19];
    uvec4 c[3];
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_before[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_obstacle[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_after[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 cell_of(uint i, uvec3 shape) {
    uint _e2 = shape.x;
    uint _e6 = (i / shape.x);
    uint _e7 = shape.y;
    return ivec3(int((i - _e2 * (i / _e2))), int((_e6 - _e7 * (_e6 / _e7))), int((i / (shape.x * shape.y))));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number whole(int n) {
    return S1_Number(float(n));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three three(S1_Number x, S1_Number y, S1_Number z) {
    return S1_Three(x, y, z);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint at(uvec3 p, uvec3 shape_1) {
    return (p.x + (shape_1.x * (p.y + (shape_1.y * p.z))));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool outside(uvec3 p_1, uvec3 shape_2) {
    return (((p_1.x >= shape_2.x) || (p_1.y >= shape_2.y)) || (p_1.z >= shape_2.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_add(S1_Number a_1, S1_Number b) {
    return S1_Number((a_1.v + b.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three number_op_add(S1_Three a_2, S1_Three b_1) {
    S1_Number _e4 = op_add(a_2.x, b_1.x);
    S1_Number _e7 = op_add(a_2.y, b_1.y);
    S1_Number _e10 = op_add(a_2.z, b_1.z);
    S1_Three _e11 = three(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_mul(S1_Number a_3, S1_Number b_2) {
    return S1_Number((a_3.v * b_2.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three number_op_mul(S1_Three a_4, S1_Number n_1) {
    S1_Number _e3 = op_mul(a_4.x, n_1);
    S1_Number _e5 = op_mul(a_4.y, n_1);
    S1_Number _e7 = op_mul(a_4.z, n_1);
    S1_Three _e8 = three(_e3, _e5, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three direction(ivec4 d) {
    S1_Number _e2 = whole(d.x);
    S1_Number _e4 = whole(d.y);
    S1_Number _e6 = whole(d.z);
    S1_Three _e7 = three(_e2, _e4, _e6);
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Number a_5, S1_Number b_3) {
    return (a_5.v < b_3.v);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_div(S1_Number a_6, S1_Number b_4) {
    if ((b_4.v == 0.0)) {
        if ((a_6.v >= 0.0)) {
            return S1_Number(3.402823e38);
        }
        return S1_Number(-3.402823e38);
    }
    return S1_Number((a_6.v / b_4.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three over(S1_Three a_7, S1_Number n_2) {
    S1_Number _e3 = op_div(a_7.x, n_2);
    S1_Number _e5 = op_div(a_7.y, n_2);
    S1_Number _e7 = op_div(a_7.z, n_2);
    S1_Three _e8 = three(_e3, _e5, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number pick(uvec4 words, uint k_1) {
    return S1_Number(uintBitsToFloat(words[int((k_1 - 4u * (k_1 / 4u)))]));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint vector(uint k_2) {
    return (k_2 / 4u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_sub(S1_Number a_8, S1_Number b_5) {
    return S1_Number((a_8.v - b_5.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number dot3_(S1_Three a_9, S1_Three b_6) {
    S1_Number _e4 = op_mul(a_9.x, b_6.x);
    S1_Number _e7 = op_mul(a_9.y, b_6.y);
    S1_Number _e8 = op_add(_e4, _e7);
    S1_Number _e11 = op_mul(a_9.z, b_6.z);
    S1_Number _e12 = op_add(_e8, _e11);
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_neg(S1_Number a_10) {
    return S1_Number(-(a_10.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number size(S1_Number a_11) {
    S1_Number _e2 = whole(0);
    bool _e3 = op_less(a_11, _e2);
    if (_e3) {
        S1_Number _e4 = op_neg(a_11);
        return _e4;
    }
    return a_11;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_(uint k_3, S1_Number a_12) {
    float v_1 = a_12.v;
    b_after[k_3] = floatBitsToUint(v_1);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf1_(uint k_4) {
    uint _e3 = b_before[k_4];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    int q = 0;
    S1_Number f[19] = S1_Number[19](S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    S1_Number density = S1_Number(0.0);
    S1_Three momentum = S1_Three(S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    int q_1 = 0;
    bool wall = false;
    S1_Three speed = S1_Three(S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    S1_Number result[19] = S1_Number[19](S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    S1_Number moving = S1_Number(0.0);
    S1_Three sum = S1_Three(S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    bool valid = true;
    int q_2 = 1;
    S1_Number weight = S1_Number(0.0);
    S1_Number there = S1_Number(0.0);
    int a = 0;
    S1_Number part = S1_Number(0.0);
    int q_3 = 0;
    int q_4 = 0;
    S1_Number there_1 = S1_Number(0.0);
    uint i_1 = id.x;
    uint _e5 = b_params.shape.w;
    if ((i_1 >= _e5)) {
        return;
    }
    uint row = (i_1 * 19u);
    uint _e11 = b_obstacle[i_1];
    if ((_e11 != 0u)) {
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e27 = q;
                q = (_e27 + 1);
            }
            loop_init = false;
            int _e17 = q;
            if ((_e17 < 19)) {
            } else {
                break;
            }
            {
                int _e19 = q;
                int _e22 = q;
                S1_Number _e25 = load_buf1_((row + uint(_e22)));
                store_buf0_((row + uint(_e19)), _e25);
            }
        }
        return;
    }
    uvec4 _e31 = b_params.shape;
    uvec3 shape_3 = _e31.xyz;
    ivec3 _e33 = cell_of(i_1, shape_3);
    S1_Number _e35 = whole(0);
    S1_Three _e36 = three(_e35, _e35, _e35);
    f = S1_Number[19](_e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35);
    density = _e35;
    momentum = _e36;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e91 = q_1;
            q_1 = (_e91 + 1);
        }
        loop_init_1 = false;
        int _e44 = q_1;
        if ((_e44 < 19)) {
        } else {
            break;
        }
        {
            int _e48 = q_1;
            ivec4 d_1 = b_params.dirs[_e48];
            uvec3 from = uvec3(uvec3((_e33 - d_1.xyz)));
            uint _e55 = at(from, shape_3);
            bool _e56 = outside(from, shape_3);
            wall = _e56;
            bool _e58 = wall;
            if (!(_e58)) {
                uint _e62 = b_obstacle[_e55];
                wall = (_e62 != 0u);
            }
            int _e67 = q_1;
            bool _e73 = wall;
            uint k_8 = (_e73 ? (row + uint(d_1.w)) : ((_e55 * 19u) + uint(_e67)));
            int _e75 = q_1;
            S1_Number _e77 = load_buf1_(k_8);
            f[_e75] = _e77;
            S1_Number _e78 = density;
            int _e79 = q_1;
            S1_Number _e81 = f[_e79];
            S1_Number _e82 = op_add(_e78, _e81);
            density = _e82;
            S1_Three _e83 = momentum;
            S1_Three _e84 = direction(d_1);
            int _e85 = q_1;
            S1_Number _e87 = f[_e85];
            S1_Three _e88 = number_op_mul(_e84, _e87);
            S1_Three _e89 = number_op_add(_e83, _e88);
            momentum = _e89;
        }
    }
    speed = _e36;
    S1_Number _e94 = density;
    bool _e95 = op_less(_e35, _e94);
    if (_e95) {
        S1_Three _e96 = momentum;
        S1_Number _e97 = density;
        S1_Three _e98 = over(_e96, _e97);
        speed = _e98;
    }
    uvec4 _e102 = b_params.c[0];
    S1_Number _e104 = pick(_e102, 0u);
    uint _e108 = vector(1u);
    uvec4 _e110 = b_params.c[_e108];
    S1_Number _e112 = pick(_e110, 1u);
    uint _e116 = vector(2u);
    uvec4 _e118 = b_params.c[_e116];
    S1_Number _e120 = pick(_e118, 2u);
    S1_Number _e122 = whole(1);
    uint _e126 = vector(3u);
    uvec4 _e128 = b_params.c[_e126];
    S1_Number _e130 = pick(_e128, 3u);
    S1_Three _e131 = speed;
    S1_Three _e132 = speed;
    S1_Number _e133 = dot3_(_e131, _e132);
    S1_Number _e134 = op_mul(_e130, _e133);
    S1_Number _e135 = op_sub(_e122, _e134);
    uint _e139 = vector(4u);
    uvec4 _e141 = b_params.c[_e139];
    S1_Number _e143 = pick(_e141, 4u);
    result = S1_Number[19](_e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35);
    moving = _e35;
    sum = _e36;
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e202 = q_2;
            q_2 = (_e202 + 1);
        }
        loop_init_2 = false;
        int _e153 = q_2;
        if ((_e153 < 19)) {
        } else {
            break;
        }
        {
            int _e157 = q_2;
            ivec4 _e159 = b_params.dirs[_e157];
            S1_Three _e160 = direction(_e159);
            S1_Three _e161 = speed;
            S1_Number _e162 = dot3_(_e160, _e161);
            S1_Number _e164 = whole(3);
            S1_Number _e165 = op_mul(_e164, _e162);
            S1_Number _e166 = op_add(_e135, _e165);
            S1_Number _e167 = op_mul(_e162, _e162);
            S1_Number _e168 = op_mul(_e143, _e167);
            S1_Number _e169 = op_add(_e166, _e168);
            weight = _e120;
            int _e171 = q_2;
            if ((_e171 <= 6)) {
                weight = _e112;
            }
            S1_Number _e174 = density;
            S1_Number _e175 = weight;
            S1_Number _e176 = op_mul(_e174, _e175);
            S1_Number _e177 = op_mul(_e176, _e169);
            int _e178 = q_2;
            S1_Number _e180 = f[_e178];
            int _e181 = q_2;
            S1_Number _e183 = f[_e181];
            S1_Number _e184 = op_sub(_e177, _e183);
            S1_Number _e185 = op_mul(_e104, _e184);
            S1_Number _e186 = op_add(_e180, _e185);
            there = _e186;
            S1_Number _e188 = there;
            bool _e189 = op_less(_e188, _e35);
            if (_e189) {
                valid = false;
            }
            int _e191 = q_2;
            S1_Number _e193 = there;
            result[_e191] = _e193;
            S1_Number _e194 = moving;
            S1_Number _e195 = there;
            S1_Number _e196 = op_add(_e194, _e195);
            moving = _e196;
            S1_Three _e197 = sum;
            S1_Number _e198 = there;
            S1_Three _e199 = number_op_mul(_e160, _e198);
            S1_Three _e200 = number_op_add(_e197, _e199);
            sum = _e200;
        }
    }
    S1_Three a_6_ = momentum;
    S1_Three b_7_ = sum;
    S1_Number _e208 = op_sub(a_6_.x, b_7_.x);
    S1_Number _e211 = op_sub(a_6_.y, b_7_.y);
    S1_Number _e214 = op_sub(a_6_.z, b_7_.z);
    S1_Three _e215 = three(_e208, _e211, _e214);
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e255 = a;
            a = (_e255 + 1);
        }
        loop_init_3 = false;
        int _e219 = a;
        if ((_e219 < 3)) {
        } else {
            break;
        }
        {
            part = _e215.z;
            int _e223 = a;
            if ((_e223 == 0)) {
                part = _e215.x;
            }
            int _e227 = a;
            if ((_e227 == 1)) {
                part = _e215.y;
            }
            int _e231 = a;
            q_3 = (1 + (2 * _e231));
            S1_Number _e237 = part;
            bool _e238 = op_less(_e237, _e35);
            if (_e238) {
                int _e239 = q_3;
                q_3 = (_e239 + 1);
            }
            int _e242 = q_3;
            int _e244 = q_3;
            S1_Number _e246 = result[_e244];
            S1_Number _e247 = part;
            S1_Number _e248 = size(_e247);
            S1_Number _e249 = op_add(_e246, _e248);
            result[_e242] = _e249;
            S1_Number _e250 = moving;
            S1_Number _e251 = part;
            S1_Number _e252 = size(_e251);
            S1_Number _e253 = op_add(_e250, _e252);
            moving = _e253;
        }
    }
    S1_Number _e257 = density;
    S1_Number _e258 = moving;
    bool _e259 = op_less(_e257, _e258);
    if (_e259) {
        valid = false;
    }
    S1_Number _e262 = density;
    S1_Number _e263 = moving;
    S1_Number _e264 = op_sub(_e262, _e263);
    result[0] = _e264;
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e283 = q_4;
            q_4 = (_e283 + 1);
        }
        loop_init_4 = false;
        int _e268 = q_4;
        if ((_e268 < 19)) {
        } else {
            break;
        }
        {
            int _e270 = q_4;
            S1_Number _e272 = f[_e270];
            there_1 = _e272;
            bool _e274 = valid;
            if (_e274) {
                int _e275 = q_4;
                S1_Number _e277 = result[_e275];
                there_1 = _e277;
            }
            int _e278 = q_4;
            S1_Number _e281 = there_1;
            store_buf0_((row + uint(_e278)), _e281);
        }
    }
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
struct Params {
    uvec4 shape;
    ivec4 dirs[19];
    uvec4 c[3];
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_before[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _number(uint low, uint high) {
    return S1_Number(low, high);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number whole(int n) {
    S1_Number _e7 = _number((uint(n) << 16u), uint((n >> 16u)));
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_add(S1_Number a_1, S1_Number b) {
    uint low_1 = (a_1.low + b.low);
    S1_Number _e14 = _number(low_1, ((a_1.high + b.high) + ((low_1 < a_1.low) ? 1u : 0u)));
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _negative(S1_Number a_3) {
    return (int(a_3.high) < 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_sub(S1_Number a_4, S1_Number b_2) {
    S1_Number _e15 = _number((a_4.low - b_2.low), ((a_4.high - b_2.high) - ((a_4.low < b_2.low) ? 1u : 0u)));
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_neg(S1_Number a_5) {
    S1_Number _e3 = _number(0u, 0u);
    S1_Number _e4 = op_sub(_e3, a_5);
    return _e4;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _size(S1_Number a_6) {
    bool _e1 = _negative(a_6);
    if (_e1) {
        S1_Number _e2 = op_neg(a_6);
        return _e2;
    }
    return a_6;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide product_u32_(uint a_7, uint b_3) {
    uint a0_ = (a_7 & 65535u);
    uint a1_ = (a_7 >> 16u);
    uint b0_ = (b_3 & 65535u);
    uint b1_ = (b_3 >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S2_Wide(((p00_ & 65535u) | (middle << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint _carry(uint sum_1, uint part_1) {
    return ((sum_1 < part_1) ? 1u : 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _zero(S1_Number a_8) {
    return ((a_8.low | a_8.high) == 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _below(S1_Number a_9, S1_Number b_4) {
    if ((a_9.high != b_4.high)) {
        return (a_9.high < b_4.high);
    }
    return (a_9.low < b_4.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_mul(S1_Number a_10, S1_Number b_5) {
    uint r1_ = 0u;
    S1_Number out_ = S1_Number(0u, 0u);
    uint top = 0u;
    S1_Number _e2 = _size(a_10);
    S1_Number _e3 = _size(b_5);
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
    uint r2_ = (((_e9.high + _e12.high) + _e15.low) + c2_);
    uint _e35 = r1_;
    S1_Number _e36 = _number(_e6.low, _e35);
    out_ = _e36;
    top = r2_;
    bool _e39 = _negative(a_10);
    bool _e40 = _negative(b_5);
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
NEMI_COMPUTE_GLSL(R"(S1_Three number_op_mul(S1_Three a_11, S1_Number n_1) {
    S1_Number _e3 = op_mul(a_11.x, n_1);
    S1_Number _e5 = op_mul(a_11.y, n_1);
    S1_Number _e7 = op_mul(a_11.z, n_1);
    S1_Three _e8 = three(_e3, _e5, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Number a_12, S1_Number b_6) {
    if ((a_12.high != b_6.high)) {
        return (int(a_12.high) < int(b_6.high));
    }
    return (a_12.low < b_6.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Parts _divide(S1_Number n_2, S1_Number d_1) {
    S1_Number q_6 = S1_Number(0u, 0u);
    S1_Number r = S1_Number(0u, 0u);
    int i_1 = 0;
    uint bit = 0u;
    S1_Number _e4 = _number(0u, 0u);
    q_6 = _e4;
    S1_Number _e8 = _number(0u, 0u);
    r = _e8;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e82 = i_1;
            i_1 = (_e82 + 1);
        }
        loop_init = false;
        int _e13 = i_1;
        if ((_e13 < 64)) {
        } else {
            break;
        }
        {
            int _e15 = i_1;
            int b_10 = (63 - _e15);
            bit = 0u;
            if ((b_10 >= 32)) {
                bit = ((n_2.high >> uint(uint((b_10 - 32)))) & 1u);
            } else {
                bit = ((n_2.low >> uint(uint(b_10))) & 1u);
            }
            uint _e37 = r.low;
            uint _e40 = bit;
            uint _e43 = r.high;
            uint _e47 = r.low;
            S1_Number _e51 = _number(((_e37 << 1u) | _e40), ((_e43 << 1u) | (_e47 >> 31u)));
            r = _e51;
            S1_Number _e52 = r;
            bool _e53 = _below(_e52, d_1);
            if (!(_e53)) {
                S1_Number _e55 = r;
                S1_Number _e56 = op_sub(_e55, d_1);
                r = _e56;
                if ((b_10 >= 32)) {
                    uint _e60 = q_6.low;
                    uint _e62 = q_6.high;
                    S1_Number _e70 = _number(_e60, (_e62 | (1u << uint(uint((b_10 - 32))))));
                    q_6 = _e70;
                } else {
                    uint _e72 = q_6.low;
                    uint _e79 = q_6.high;
                    S1_Number _e80 = _number((_e72 | (1u << uint(uint(b_10)))), _e79);
                    q_6 = _e80;
                }
            }
        }
    }
    S1_Number _e84 = q_6;
    S1_Number _e85 = r;
    return S1_Parts(_e84, _e85);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Parts _divide_signed(S1_Number a_13, S1_Number b_7) {
    S1_Number q_7 = S1_Number(0u, 0u);
    S1_Number r_1 = S1_Number(0u, 0u);
    S1_Number _e2 = _size(a_13);
    S1_Number _e3 = _size(b_7);
    S1_Parts _e4 = _divide(_e2, _e3);
    q_7 = _e4.q;
    r_1 = _e4.r;
    bool _e9 = _negative(a_13);
    bool _e10 = _negative(b_7);
    if ((_e9 != _e10)) {
        S1_Number _e12 = q_7;
        S1_Number _e13 = op_neg(_e12);
        q_7 = _e13;
    }
    bool _e14 = _negative(a_13);
    if (_e14) {
        S1_Number _e15 = r_1;
        S1_Number _e16 = op_neg(_e15);
        r_1 = _e16;
    }
    S1_Number _e17 = q_7;
    S1_Number _e18 = r_1;
    return S1_Parts(_e17, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _up16_(S1_Number a_14) {
    S1_Number _e11 = _number((a_14.low << 16u), ((a_14.high << 16u) | (a_14.low >> 16u)));
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_div(S1_Number a_15, S1_Number b_8) {
    bool _e2 = _zero(b_8);
    if (_e2) {
        bool _e3 = _negative(a_15);
        if (_e3) {
            S1_Number _e6 = _number(0u, 2147483648u);
            return _e6;
        }
        S1_Number _e9 = _number(4294967295u, 2147483647u);
        return _e9;
    }
    S1_Parts _e10 = _divide_signed(a_15, b_8);
    S1_Number _e12 = _up16_(_e10.r);
    S1_Parts _e13 = _divide_signed(_e12, b_8);
    S1_Number _e15 = _up16_(_e10.q);
    S1_Number _e17 = op_add(_e15, _e13.q);
    return _e17;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three over(S1_Three a_16, S1_Number n_3) {
    S1_Number _e3 = op_div(a_16.x, n_3);
    S1_Number _e5 = op_div(a_16.y, n_3);
    S1_Number _e7 = op_div(a_16.z, n_3);
    S1_Three _e8 = three(_e3, _e5, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number pick(uvec4 words, uint k_1) {
    if (((k_1 - 2u * (k_1 / 2u)) == 0u)) {
        S1_Number _e8 = _number(words.x, words.y);
        return _e8;
    }
    S1_Number _e11 = _number(words.z, words.w);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint vector(uint k_2) {
    return (k_2 / 2u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number dot3_(S1_Three a_17, S1_Three b_9) {
    S1_Number _e4 = op_mul(a_17.x, b_9.x);
    S1_Number _e7 = op_mul(a_17.y, b_9.y);
    S1_Number _e8 = op_add(_e4, _e7);
    S1_Number _e11 = op_mul(a_17.z, b_9.z);
    S1_Number _e12 = op_add(_e8, _e11);
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number size(S1_Number a_18) {
    S1_Number _e2 = whole(0);
    bool _e3 = op_less(a_18, _e2);
    if (_e3) {
        S1_Number _e4 = op_neg(a_18);
        return _e4;
    }
    return a_18;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_(uint k_3, S1_Number a_19) {
    b_after[(k_3 * 2u)] = a_19.low;
    b_after[((k_3 * 2u) + 1u)] = a_19.high;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf1_(uint k_4) {
    uint _e5 = b_before[(k_4 * 2u)];
    uint _e12 = b_before[((k_4 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    int q = 0;
    S1_Number f[19] = S1_Number[19](S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    S1_Number density = S1_Number(0u, 0u);
    S1_Three momentum = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    int q_1 = 0;
    bool wall = false;
    S1_Three speed = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    S1_Number result[19] = S1_Number[19](S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    S1_Number moving = S1_Number(0u, 0u);
    S1_Three sum = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    bool valid = true;
    int q_2 = 1;
    S1_Number weight = S1_Number(0u, 0u);
    S1_Number there = S1_Number(0u, 0u);
    int a = 0;
    S1_Number part = S1_Number(0u, 0u);
    int q_3 = 0;
    int q_4 = 0;
    S1_Number there_1 = S1_Number(0u, 0u);
    uint i_2 = id.x;
    uint _e5 = b_params.shape.w;
    if ((i_2 >= _e5)) {
        return;
    }
    uint row = (i_2 * 19u);
    uint _e11 = b_obstacle[i_2];
    if ((_e11 != 0u)) {
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e27 = q;
                q = (_e27 + 1);
            }
            loop_init_1 = false;
            int _e17 = q;
            if ((_e17 < 19)) {
            } else {
                break;
            }
            {
                int _e19 = q;
                int _e22 = q;
                S1_Number _e25 = load_buf1_((row + uint(_e22)));
                store_buf0_((row + uint(_e19)), _e25);
            }
        }
        return;
    }
    uvec4 _e31 = b_params.shape;
    uvec3 shape_3 = _e31.xyz;
    ivec3 _e33 = cell_of(i_2, shape_3);
    S1_Number _e35 = whole(0);
    S1_Three _e36 = three(_e35, _e35, _e35);
    f = S1_Number[19](_e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35);
    density = _e35;
    momentum = _e36;
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e91 = q_1;
            q_1 = (_e91 + 1);
        }
        loop_init_2 = false;
        int _e44 = q_1;
        if ((_e44 < 19)) {
        } else {
            break;
        }
        {
            int _e48 = q_1;
            ivec4 d_2 = b_params.dirs[_e48];
            uvec3 from = uvec3(uvec3((_e33 - d_2.xyz)));
            uint _e55 = at(from, shape_3);
            bool _e56 = outside(from, shape_3);
            wall = _e56;
            bool _e58 = wall;
            if (!(_e58)) {
                uint _e62 = b_obstacle[_e55];
                wall = (_e62 != 0u);
            }
            int _e67 = q_1;
            bool _e73 = wall;
            uint k_8 = (_e73 ? (row + uint(d_2.w)) : ((_e55 * 19u) + uint(_e67)));
            int _e75 = q_1;
            S1_Number _e77 = load_buf1_(k_8);
            f[_e75] = _e77;
            S1_Number _e78 = density;
            int _e79 = q_1;
            S1_Number _e81 = f[_e79];
            S1_Number _e82 = op_add(_e78, _e81);
            density = _e82;
            S1_Three _e83 = momentum;
            S1_Three _e84 = direction(d_2);
            int _e85 = q_1;
            S1_Number _e87 = f[_e85];
            S1_Three _e88 = number_op_mul(_e84, _e87);
            S1_Three _e89 = number_op_add(_e83, _e88);
            momentum = _e89;
        }
    }
    speed = _e36;
    S1_Number _e94 = density;
    bool _e95 = op_less(_e35, _e94);
    if (_e95) {
        S1_Three _e96 = momentum;
        S1_Number _e97 = density;
        S1_Three _e98 = over(_e96, _e97);
        speed = _e98;
    }
    uvec4 _e102 = b_params.c[0];
    S1_Number _e104 = pick(_e102, 0u);
    uint _e108 = vector(1u);
    uvec4 _e110 = b_params.c[_e108];
    S1_Number _e112 = pick(_e110, 1u);
    uint _e116 = vector(2u);
    uvec4 _e118 = b_params.c[_e116];
    S1_Number _e120 = pick(_e118, 2u);
    S1_Number _e122 = whole(1);
    uint _e126 = vector(3u);
    uvec4 _e128 = b_params.c[_e126];
    S1_Number _e130 = pick(_e128, 3u);
    S1_Three _e131 = speed;
    S1_Three _e132 = speed;
    S1_Number _e133 = dot3_(_e131, _e132);
    S1_Number _e134 = op_mul(_e130, _e133);
    S1_Number _e135 = op_sub(_e122, _e134);
    uint _e139 = vector(4u);
    uvec4 _e141 = b_params.c[_e139];
    S1_Number _e143 = pick(_e141, 4u);
    result = S1_Number[19](_e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35, _e35);
    moving = _e35;
    sum = _e36;
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e202 = q_2;
            q_2 = (_e202 + 1);
        }
        loop_init_3 = false;
        int _e153 = q_2;
        if ((_e153 < 19)) {
        } else {
            break;
        }
        {
            int _e157 = q_2;
            ivec4 _e159 = b_params.dirs[_e157];
            S1_Three _e160 = direction(_e159);
            S1_Three _e161 = speed;
            S1_Number _e162 = dot3_(_e160, _e161);
            S1_Number _e164 = whole(3);
            S1_Number _e165 = op_mul(_e164, _e162);
            S1_Number _e166 = op_add(_e135, _e165);
            S1_Number _e167 = op_mul(_e162, _e162);
            S1_Number _e168 = op_mul(_e143, _e167);
            S1_Number _e169 = op_add(_e166, _e168);
            weight = _e120;
            int _e171 = q_2;
            if ((_e171 <= 6)) {
                weight = _e112;
            }
            S1_Number _e174 = density;
            S1_Number _e175 = weight;
            S1_Number _e176 = op_mul(_e174, _e175);
            S1_Number _e177 = op_mul(_e176, _e169);
            int _e178 = q_2;
            S1_Number _e180 = f[_e178];
            int _e181 = q_2;
            S1_Number _e183 = f[_e181];
            S1_Number _e184 = op_sub(_e177, _e183);
            S1_Number _e185 = op_mul(_e104, _e184);
            S1_Number _e186 = op_add(_e180, _e185);
            there = _e186;
            S1_Number _e188 = there;
            bool _e189 = op_less(_e188, _e35);
            if (_e189) {
                valid = false;
            }
            int _e191 = q_2;
            S1_Number _e193 = there;
            result[_e191] = _e193;
            S1_Number _e194 = moving;
            S1_Number _e195 = there;
            S1_Number _e196 = op_add(_e194, _e195);
            moving = _e196;
            S1_Three _e197 = sum;
            S1_Number _e198 = there;
            S1_Three _e199 = number_op_mul(_e160, _e198);
            S1_Three _e200 = number_op_add(_e197, _e199);
            sum = _e200;
        }
    }
    S1_Three a_7_ = momentum;
    S1_Three b_8_ = sum;
    S1_Number _e208 = op_sub(a_7_.x, b_8_.x);
    S1_Number _e211 = op_sub(a_7_.y, b_8_.y);
    S1_Number _e214 = op_sub(a_7_.z, b_8_.z);
    S1_Three _e215 = three(_e208, _e211, _e214);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e255 = a;
            a = (_e255 + 1);
        }
        loop_init_4 = false;
        int _e219 = a;
        if ((_e219 < 3)) {
        } else {
            break;
        }
        {
            part = _e215.z;
            int _e223 = a;
            if ((_e223 == 0)) {
                part = _e215.x;
            }
            int _e227 = a;
            if ((_e227 == 1)) {
                part = _e215.y;
            }
            int _e231 = a;
            q_3 = (1 + (2 * _e231));
            S1_Number _e237 = part;
            bool _e238 = op_less(_e237, _e35);
            if (_e238) {
                int _e239 = q_3;
                q_3 = (_e239 + 1);
            }
            int _e242 = q_3;
            int _e244 = q_3;
            S1_Number _e246 = result[_e244];
            S1_Number _e247 = part;
            S1_Number _e248 = size(_e247);
            S1_Number _e249 = op_add(_e246, _e248);
            result[_e242] = _e249;
            S1_Number _e250 = moving;
            S1_Number _e251 = part;
            S1_Number _e252 = size(_e251);
            S1_Number _e253 = op_add(_e250, _e252);
            moving = _e253;
        }
    }
    S1_Number _e257 = density;
    S1_Number _e258 = moving;
    bool _e259 = op_less(_e257, _e258);
    if (_e259) {
        valid = false;
    }
    S1_Number _e262 = density;
    S1_Number _e263 = moving;
    S1_Number _e264 = op_sub(_e262, _e263);
    result[0] = _e264;
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e283 = q_4;
            q_4 = (_e283 + 1);
        }
        loop_init_5 = false;
        int _e268 = q_4;
        if ((_e268 < 19)) {
        } else {
            break;
        }
        {
            int _e270 = q_4;
            S1_Number _e272 = f[_e270];
            there_1 = _e272;
            bool _e274 = valid;
            if (_e274) {
                int _e275 = q_4;
                S1_Number _e277 = result[_e275];
                there_1 = _e277;
            }
            int _e278 = q_4;
            S1_Number _e281 = there_1;
            store_buf0_((row + uint(_e278)), _e281);
        }
    }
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
struct Params {
    uvec4 shape;
    ivec4 dirs[19];
    uvec4 c[3];
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_fluid[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_wall[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_before[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_after[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number flux(S1_Number mass, S1_Number speed_1) {
    S1_Number along = S1_Number(0.0);
    S1_Number _e3 = whole(1);
    S1_Number _e5 = whole(8);
    S1_Number _e6 = op_div(_e3, _e5);
    along = speed_1;
    bool _e8 = op_less(_e6, speed_1);
    if (_e8) {
        along = _e6;
    }
    S1_Number _e10 = whole(0);
    bool _e11 = op_less(speed_1, _e10);
    if (_e11) {
        S1_Number _e13 = whole(0);
        along = _e13;
    }
    S1_Number _e15 = whole(1);
    S1_Number _e17 = whole(32);
    S1_Number _e18 = op_div(_e15, _e17);
    S1_Number _e19 = along;
    S1_Number _e20 = op_add(_e18, _e19);
    S1_Number _e21 = op_mul(mass, _e20);
    return _e21;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_res(uint k_5, S1_Number a_13) {
    float v_1 = a_13.v;
    b_after[k_5] = floatBitsToUint(v_1);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf1_res(uint k_6) {
    uint _e3 = b_before[k_6];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf2_(uint k_7) {
    uint _e3 = b_fluid[k_7];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    S1_Three origin = S1_Three(S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    S1_Number value = S1_Number(0.0);
    int q_5 = 0;
    S1_Number density_1 = S1_Number(0.0);
    S1_Three v = S1_Three(S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    int k = 0;
    uint i_1 = id_1.x;
    uint _e5 = b_params.shape.w;
    if ((i_1 >= _e5)) {
        return;
    }
    S1_Number _e7 = load_buf1_res(i_1);
    uint _e10 = b_wall[i_1];
    if ((_e10 != 0u)) {
        store_buf0_res(i_1, _e7);
        return;
    }
    uvec4 _e15 = b_params.shape;
    uvec3 shape_3 = _e15.xyz;
    ivec3 _e17 = cell_of(i_1, shape_3);
    S1_Number _e19 = whole(0);
    S1_Three _e20 = three(_e19, _e19, _e19);
    origin = _e20;
    value = _e7;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e94 = q_5;
            q_5 = (_e94 + 1);
        }
        loop_init = false;
        int _e26 = q_5;
        if ((_e26 < 7)) {
        } else {
            break;
        }
        {
            int _e30 = q_5;
            ivec4 d_1 = b_params.dirs[_e30];
            uvec3 from = uvec3(uvec3((_e17 + d_1.xyz)));
            bool _e37 = outside(from, shape_3);
            if (_e37) {
                continue;
            }
            uint _e38 = at(from, shape_3);
            uint _e41 = b_wall[_e38];
            if ((_e41 != 0u)) {
                continue;
            }
            density_1 = _e19;
            S1_Three _e45 = three(_e19, _e19, _e19);
            v = _e45;
            k = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e70 = k;
                    k = (_e70 + 1);
                }
                loop_init_1 = false;
                int _e50 = k;
                if ((_e50 < 19)) {
                } else {
                    break;
                }
                {
                    int _e54 = k;
                    S1_Number _e57 = load_buf2_(((_e38 * 19u) + uint(_e54)));
                    S1_Number _e58 = density_1;
                    S1_Number _e59 = op_add(_e58, _e57);
                    density_1 = _e59;
                    S1_Three _e60 = v;
                    int _e63 = k;
                    ivec4 _e65 = b_params.dirs[_e63];
                    S1_Three _e66 = direction(_e65);
                    S1_Three _e67 = number_op_mul(_e66, _e57);
                    S1_Three _e68 = number_op_add(_e60, _e67);
                    v = _e68;
                }
            }
            S1_Number _e72 = density_1;
            bool _e73 = op_less(_e19, _e72);
            if (_e73) {
                S1_Three _e74 = v;
                S1_Number _e75 = density_1;
                S1_Three _e76 = over(_e74, _e75);
                v = _e76;
            }
            int _e77 = q_5;
            if ((_e77 == 0)) {
                S1_Three _e80 = v;
                origin = _e80;
                continue;
            }
            S1_Three _e81 = direction(d_1);
            S1_Number _e82 = load_buf1_res(_e38);
            S1_Three _e83 = v;
            S1_Number _e84 = dot3_(_e83, _e81);
            S1_Number _e85 = op_neg(_e84);
            S1_Number _e86 = flux(_e82, _e85);
            S1_Three _e87 = origin;
            S1_Number _e88 = dot3_(_e87, _e81);
            S1_Number _e89 = flux(_e7, _e88);
            S1_Number _e90 = value;
            S1_Number _e91 = op_sub(_e86, _e89);
            S1_Number _e92 = op_add(_e90, _e91);
            value = _e92;
        }
    }
    S1_Number _e96 = value;
    store_buf0_res(i_1, _e96);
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
struct Params {
    uvec4 shape;
    ivec4 dirs[19];
    uvec4 c[3];
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_fluid[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number flux(S1_Number mass, S1_Number speed_1) {
    S1_Number along = S1_Number(0u, 0u);
    S1_Number _e3 = whole(1);
    S1_Number _e5 = whole(8);
    S1_Number _e6 = op_div(_e3, _e5);
    along = speed_1;
    bool _e8 = op_less(_e6, speed_1);
    if (_e8) {
        along = _e6;
    }
    S1_Number _e10 = whole(0);
    bool _e11 = op_less(speed_1, _e10);
    if (_e11) {
        S1_Number _e13 = whole(0);
        along = _e13;
    }
    S1_Number _e15 = whole(1);
    S1_Number _e17 = whole(32);
    S1_Number _e18 = op_div(_e15, _e17);
    S1_Number _e19 = along;
    S1_Number _e20 = op_add(_e18, _e19);
    S1_Number _e21 = op_mul(mass, _e20);
    return _e21;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_res(uint k_5, S1_Number a_20) {
    b_after[(k_5 * 2u)] = a_20.low;
    b_after[((k_5 * 2u) + 1u)] = a_20.high;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf1_res(uint k_6) {
    uint _e5 = b_before[(k_6 * 2u)];
    uint _e12 = b_before[((k_6 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf2_(uint k_7) {
    uint _e5 = b_fluid[(k_7 * 2u)];
    uint _e12 = b_fluid[((k_7 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    S1_Three origin = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    S1_Number value = S1_Number(0u, 0u);
    int q_5 = 0;
    S1_Number density_1 = S1_Number(0u, 0u);
    S1_Three v = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    int k = 0;
    uint i_2 = id_1.x;
    uint _e5 = b_params.shape.w;
    if ((i_2 >= _e5)) {
        return;
    }
    S1_Number _e7 = load_buf1_res(i_2);
    uint _e10 = b_wall[i_2];
    if ((_e10 != 0u)) {
        store_buf0_res(i_2, _e7);
        return;
    }
    uvec4 _e15 = b_params.shape;
    uvec3 shape_3 = _e15.xyz;
    ivec3 _e17 = cell_of(i_2, shape_3);
    S1_Number _e19 = whole(0);
    S1_Three _e20 = three(_e19, _e19, _e19);
    origin = _e20;
    value = _e7;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e94 = q_5;
            q_5 = (_e94 + 1);
        }
        loop_init_1 = false;
        int _e26 = q_5;
        if ((_e26 < 7)) {
        } else {
            break;
        }
        {
            int _e30 = q_5;
            ivec4 d_2 = b_params.dirs[_e30];
            uvec3 from = uvec3(uvec3((_e17 + d_2.xyz)));
            bool _e37 = outside(from, shape_3);
            if (_e37) {
                continue;
            }
            uint _e38 = at(from, shape_3);
            uint _e41 = b_wall[_e38];
            if ((_e41 != 0u)) {
                continue;
            }
            density_1 = _e19;
            S1_Three _e45 = three(_e19, _e19, _e19);
            v = _e45;
            k = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e70 = k;
                    k = (_e70 + 1);
                }
                loop_init_2 = false;
                int _e50 = k;
                if ((_e50 < 19)) {
                } else {
                    break;
                }
                {
                    int _e54 = k;
                    S1_Number _e57 = load_buf2_(((_e38 * 19u) + uint(_e54)));
                    S1_Number _e58 = density_1;
                    S1_Number _e59 = op_add(_e58, _e57);
                    density_1 = _e59;
                    S1_Three _e60 = v;
                    int _e63 = k;
                    ivec4 _e65 = b_params.dirs[_e63];
                    S1_Three _e66 = direction(_e65);
                    S1_Three _e67 = number_op_mul(_e66, _e57);
                    S1_Three _e68 = number_op_add(_e60, _e67);
                    v = _e68;
                }
            }
            S1_Number _e72 = density_1;
            bool _e73 = op_less(_e19, _e72);
            if (_e73) {
                S1_Three _e74 = v;
                S1_Number _e75 = density_1;
                S1_Three _e76 = over(_e74, _e75);
                v = _e76;
            }
            int _e77 = q_5;
            if ((_e77 == 0)) {
                S1_Three _e80 = v;
                origin = _e80;
                continue;
            }
            S1_Three _e81 = direction(d_2);
            S1_Number _e82 = load_buf1_res(_e38);
            S1_Three _e83 = v;
            S1_Number _e84 = dot3_(_e83, _e81);
            S1_Number _e85 = op_neg(_e84);
            S1_Number _e86 = flux(_e82, _e85);
            S1_Three _e87 = origin;
            S1_Number _e88 = dot3_(_e87, _e81);
            S1_Number _e89 = flux(_e7, _e88);
            S1_Number _e90 = value;
            S1_Number _e91 = op_sub(_e86, _e89);
            S1_Number _e92 = op_add(_e90, _e91);
            value = _e92;
        }
    }
    S1_Number _e96 = value;
    store_buf0_res(i_2, _e96);
    return;
}

)")};

inline Kernel flow(bool exact) {
    if (exact)
        return {joined(kMetal, {0, 27, 2, 28, 29, 3, 30, 4, 31, 6, 7, 8, 32, 10, 33, 34, 35, 36, 37, 38, 39, 40, 41, 12, 13, 42, 43, 44, 45, 46, 16, 47, 48, 20, 21, 23, 49, 50, 51}),
            joined(kGlsl, {0, 27, 2, 3, 4, 28, 5, 29, 7, 8, 9, 30, 11, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 14, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53}), 3};
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26}), 3};
}

inline Kernel smoke(bool exact) {
    if (exact)
        return {joined(kMetal, {0, 27, 2, 28, 29, 3, 30, 4, 31, 6, 8, 7, 32, 10, 33, 34, 35, 36, 37, 38, 39, 40, 41, 12, 13, 42, 43, 44, 45, 46, 16, 52, 20, 49, 50, 55, 56}),
            joined(kGlsl, {0, 63, 55, 56, 57, 4, 28, 5, 29, 7, 8, 9, 30, 11, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 14, 41, 42, 43, 44, 45, 46, 49, 64, 65, 66, 67, 68}), 4};
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 8, 7, 9, 10, 11, 12, 13, 14, 15, 16, 52, 22, 20, 19, 24, 25, 53, 54}),
            joined(kGlsl, {0, 54, 55, 56, 57, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 20, 21, 22, 58, 59, 60, 61, 62}), 4};
}

} // namespace nemi::compute::liqua_lattice
