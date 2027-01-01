// Made by tools/fledge/shaders.py from sphere_route.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::sphere_route {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Number {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};

)"),
NEMI_MSL_SOURCE(R"(struct Piece {
    S1_Three a;
    S1_Three b;
    S1_Three c;
    S1_Number weight;
    uint kind;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1__Parts {
    S1_Number q;
    S1_Number r;
};

)"),
NEMI_MSL_SOURCE(R"(struct S6_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 extra;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number of(uint low, uint high) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three three(S1_Number x, S1_Number y, S1_Number z) {
    return S1_Three{x, y, z};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool same(S1_Number a, S1_Number b) {
    return (a.low == b.low) && (a.high == b.high);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool _zero(S1_Number a) {
    return (a.low | a.high) == 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool _negative(S1_Number a) {
    return int(a.high) < 0;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool _below(S1_Number a, S1_Number b) {
    if (a.high != b.high) {
        return a.high < b.high;
    }
    return a.low < b.low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_sub(S1_Number a, S1_Number b) {
    return _number(a.low - b.low, (a.high - b.high) - select(uint(0), uint(1), a.low < b.low));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_add(S1_Number a, S1_Number b) {
    uint low = a.low + b.low;
    return _number(low, (a.high + b.high) + select(uint(0), uint(1), low < a.low));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S6_Wide product_u32(uint a, uint b) {
    uint a0 = a & 65535u;
    uint a1 = a >> 16;
    uint b0 = b & 65535u;
    uint b1 = b >> 16;
    uint p00 = a0 * b0;
    uint p01 = a0 * b1;
    uint p10 = a1 * b0;
    uint middle = ((p00 >> 16) + (p01 & 65535u)) + (p10 & 65535u);
    return S6_Wide{(p00 & 65535u) | (middle << 16), (((a1 * b1) + (p01 >> 16)) + (p10 >> 16)) + (middle >> 16)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint _carry(uint sum, uint part) {
    return select(uint(0), uint(1), sum < part);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_mul(S1_Number a, S1_Number b) {
    S1_Number x = _size(a);
    S1_Number y = _size(b);
    S6_Wide p00 = product_u32(x.low, y.low);
    S6_Wide p01 = product_u32(x.low, y.high);
    S6_Wide p10 = product_u32(x.high, y.low);
    S6_Wide p11 = product_u32(x.high, y.high);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number dot3(S1_Three a, S1_Three b) {
    return op_add(op_add(op_mul(a.x, b.x), op_mul(a.y, b.y)), op_mul(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three unit(S1_Three a) {
    S1_Number l = root(dot3(a, a));
    S1_Number zero = whole(0);
    if (same(l, zero)) {
        return three(zero, zero, zero);
    }
    return three(op_div(a.x, l), op_div(a.y, l), op_div(a.z, l));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three number_op_add(S1_Three a, S1_Three b) {
    return three(op_add(a.x, b.x), op_add(a.y, b.y), op_add(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three number_op_mul(S1_Three a, S1_Number n) {
    return three(op_mul(a.x, n), op_mul(a.y, n), op_mul(a.z, n));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three point(Piece p, S1_Number t) {
    S1_Number rest = op_sub(whole(1), t);
    if (p.kind != 1u) {
        return number_op_add(number_op_mul(p.a, rest), number_op_mul(p.c, t));
    }
    S1_Number middle = op_mul(op_mul(t, rest), p.weight);
    return number_op_add(number_op_add(number_op_mul(p.a, op_mul(rest, rest)), number_op_mul(p.b, op_add(middle, middle))), number_op_mul(p.c, op_mul(t, t)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three number_op_sub(S1_Three a, S1_Three b) {
    return three(op_sub(a.x, b.x), op_sub(a.y, b.y), op_sub(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three cross_(S1_Three a, S1_Three b) {
    return three(op_sub(op_mul(a.y, b.z), op_mul(a.z, b.y)), op_sub(op_mul(a.z, b.x), op_mul(a.x, b.z)), op_sub(op_mul(a.x, b.y), op_mul(a.y, b.x)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number at_buf0(const device uint* route, uint word) {
    return of(route[word], route[word + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three three_at_buf1(const device uint* route, uint word) {
    return three(at_buf0(route, word), at_buf0(route, word + 2u), at_buf0(route, word + 4u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Piece piece_buf2(const device uint* route, uint word) {
    return Piece{three_at_buf1(route, word), three_at_buf1(route, word + 6u), three_at_buf1(route, word + 12u), at_buf0(route, word + 24u), route[word + 34u]};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* route [[buffer(0)]], const device uint4* distances [[buffer(1)]], device uint4* results [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    S1_Number one = whole(1);
    S1_Number total = of(params.extra.x, params.extra.y);
    S1_Number s = of(distances[i].x, distances[i].y);
    if (op_less(s, whole(0))) {
        s = whole(0);
    }
    if (op_less(total, s)) {
        s = total;
    }
    uint low = uint(0);
    uint high = params.info.y - 1u;
    while (low < high) {
        uint middle = ((low + high) + 1u) / 2u;
        if (op_less(s, at_buf0(route, (middle * 36u) + 30u))) {
            high = middle - 1u;
        } else {
            low = middle;
        }
    }
    uint word = low * 36u;
    Piece p = piece_buf2(route, word);
    S1_Number first = at_buf0(route, word + 26u);
    S1_Number length_ = at_buf0(route, word + 32u);
    S1_Number part = whole(0);
    if (!same(length_, part)) {
        part = op_div(op_sub(s, at_buf0(route, word + 30u)), length_);
    }
    if (op_less(one, part)) {
        part = one;
    }
    S1_Number t = op_add(first, op_mul(op_sub(at_buf0(route, word + 28u), first), part));
    S1_Three d = unit(point(p, t));
    S1_Three h = d;
    if (p.kind == 1u) {
        S1_Number k = whole(256);
        S1_Three q = number_op_mul(p.b, op_mul(p.weight, k));
        S1_Three e = number_op_add(number_op_mul(number_op_sub(q, number_op_mul(p.a, k)), op_sub(one, t)), number_op_mul(number_op_sub(number_op_mul(p.c, k), q), t));
        h = number_op_sub(e, number_op_mul(d, dot3(d, e)));
    } else {
        h = cross_(three_at_buf1(route, word + 18u), d);
    }
    h = unit(h);
    results[i * 4u] = uint4(d.x.low, d.x.high, d.y.low, d.y.high);
    results[(i * 4u) + 1u] = uint4(d.z.low, d.z.high, h.x.low, h.x.high);
    results[(i * 4u) + 2u] = uint4(h.y.low, h.y.high, h.z.low, h.z.high);
    results[(i * 4u) + 3u] = uint4(low, select(uint(1), uint(0), op_less(s, total)) | (p.kind << 1), uint(0), uint(0));
}

)"),
NEMI_MSL_SOURCE(R"(struct S5_Walk {
    uint cell;
    uint cost;
    uint entered;
    bool clear;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Walk walk(uint cell) {
    return S5_Walk{cell, uint(0), uint(0), true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number size(S1_Number a) {
    if (op_less(a, whole(0))) {
        return op_neg(a);
    }
    return a;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 result(S5_Walk w, uint goal) {
    return uint4(select(uint(0), uint(1), w.clear && (w.cell == goal)), w.cell, w.cost, w.entered);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three on_piece_buf3(const device uint* route, uint word, uint k, uint n) {
    S1_Number first = at_buf0(route, word + 26u);
    S1_Number part = op_div(op_mul(op_sub(at_buf0(route, word + 28u), first), whole(int(k))), whole(int(n)));
    return point(piece_buf2(route, word), op_add(first, part));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number edge_buf4(const device uint2* warp, int k) {
    return of(warp[k].x, warp[k].y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int place_buf5(const device uint2* warp, int n, S1_Number x) {
    S1_Number at_var = x;
    if (op_less(at_var, edge_buf4(warp, 0))) {
        at_var = edge_buf4(warp, 0);
    }
    if (!op_less(at_var, edge_buf4(warp, n))) {
        at_var = edge_buf4(warp, n);
    }
    int low = 0;
    int high = n;
    while (high - low > 1) {
        int middle = (low + high) / 2;
        if (op_less(at_var, edge_buf4(warp, middle))) {
            high = middle;
        } else {
            low = middle;
        }
    }
    return low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint cell_of_buf6(const device uint2* warp, int n, S1_Three d) {
    S1_Number ax = size(d.x);
    S1_Number ay = size(d.y);
    S1_Number az = size(d.z);
    S1_Number zero = whole(0);
    if ((((((!op_less(zero, ax)) && (!op_less(zero, ay))) && (!op_less(zero, az))) && same(ax, zero)) && same(ay, zero)) && same(az, zero)) {
        return uint(n / 2 * n + n / 2);
    }
    int face = 0;
    S1_Number depth = ax;
    S1_Number u = d.z;
    S1_Number v = op_neg(d.y);
    if ((!op_less(ax, ay)) && (!op_less(ax, az))) {
        if (op_less(d.x, zero)) {
            face = 1;
        } else {
            u = op_neg(d.z);
        }
    } else if (!op_less(ay, az)) {
        depth = ay;
        u = d.x;
        v = d.z;
        face = 2;
        if (op_less(d.y, zero)) {
            face = 3;
            v = op_neg(d.z);
        }
    } else {
        depth = az;
        u = d.x;
        face = 4;
        if (op_less(d.z, zero)) {
            face = 5;
            u = op_neg(d.x);
        }
    }
    int x = place_buf5(warp, n, op_div(u, depth));
    int y = place_buf5(warp, n, op_div(v, depth));
    return uint(face * n * n + y * n + x);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Walk enter_buf7(const device uint* steps, S5_Walk w, uint cell) {
    if (cell == w.cell) {
        return w;
    }
    uint k = steps[w.cell];
    while (k < steps[w.cell + 1u]) {
        if (steps[k] == cell) {
            return S5_Walk{cell, w.cost + steps[k + 1u], w.entered + 1u, true};
        }
        k = k + 2u;
    }
    return S5_Walk{w.cell, w.cost, w.entered, false};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint samples_buf8(const device uint* route, uint word, uint4 info) {
    return (route[word + 32u] * info.w) / info.z + 1u;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* route [[buffer(0)]], const device uint* steps [[buffer(1)]], const device uint2* warp [[buffer(2)]], device uint4* results [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint way = params.info.y + (i * 4u);
    S5_Walk w = walk(route[way + 2u]);
    uint piece_var = uint(0);
    while (w.clear && (piece_var < route[way + 1u])) {
        uint word = (route[way] + piece_var) * 36u;
        piece_var = piece_var + 1u;
        if (route[word + 34u] == 2u) {
            continue;
        }
        uint n = samples_buf8(route, word, params.info);
        uint k = uint(1);
        while (w.clear && (k <= n)) {
            w = enter_buf7(steps, w, cell_of_buf6(warp, int(params.extra.x), on_piece_buf3(route, word, k, n)));
            k = k + 1u;
        }
    }
    results[i] = result(w, route[way + 3u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool op_less(S6_Wide a, S6_Wide b) {
    if (a.high != b.high) {
        return int(a.high) < int(b.high);
    }
    return a.low < b.low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S6_Wide wide(int a) {
    return S6_Wide{uint(a), uint(a >> 31)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool large(S6_Wide a) {
    S6_Wide most = S6_Wide{uint(16777216), uint(0)};
    return (!op_less(a, most)) || (!op_less(wide(-16777216), a));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S6_Wide halved(S6_Wide a) {
    return S6_Wide{(a.low >> 1) | (a.high << 31), uint(int(a.high) >> 1)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S6_Wide wide_op_add(S6_Wide a, S6_Wide b) {
    uint low = a.low + b.low;
    return S6_Wide{low, (a.high + b.high) + select(uint(0), uint(1), low < a.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S6_Wide product(int a, int b) {
    S6_Wide p = product_u32(uint(a), uint(b));
    return S6_Wide{p.low, (p.high - select(uint(0), uint(b), a < 0)) - select(uint(0), uint(a), b < 0)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S6_Wide along(uint4 a, int3 d) {
    return wide_op_add(wide_op_add(product(int(a.x), d.x), product(int(a.y), d.y)), product(int(a.z), d.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int most_steps(uint cells_var) {
    uint r = uint(sqrt(float(cells_var)));
    for (int k = 0, k_end2 = 2; k < k_end2; k++) {
        if ((r * r) > cells_var) {
            r = r - 1u;
        }
    }
    for (int k = 0, k_end3 = 2; k < k_end3; k++) {
        if (((r + 1u) * (r + 1u)) <= cells_var) {
            r = r + 1u;
        }
    }
    return int(r / 2u + 16u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Walk enter_buf0(const device uint* steps, S5_Walk w, uint cell) {
    if (cell == w.cell) {
        return w;
    }
    uint k = steps[w.cell];
    while (k < steps[w.cell + 1u]) {
        if (steps[k] == cell) {
            return S5_Walk{cell, w.cost + steps[k + 1u], w.entered + 1u, true};
        }
        k = k + 2u;
    }
    return S5_Walk{w.cell, w.cost, w.entered, false};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint cell_of_buf1(const device uint4* centres, const device uint4* faces, const device uint* first, const device uint* neighbours, uint count, uint4 low, uint4 high) {
    S6_Wide x = S6_Wide{low.x, low.y};
    S6_Wide y = S6_Wide{low.z, low.w};
    S6_Wide z = S6_Wide{high.x, high.y};
    for (int k = 0, k_end4 = 64; k < k_end4; k++) {
        if ((large(x) || large(y)) || large(z)) {
            x = halved(x);
            y = halved(y);
            z = halved(z);
        }
    }
    int3 d = int3(int(x.low), int(y.low), int(z.low));
    int face = 0;
    S6_Wide best = along(faces[0], d);
    for (int f = 1, f_end5 = 20; f < f_end5; f++) {
        S6_Wide s = along(faces[f], d);
        if (op_less(best, s)) {
            best = s;
            face = f;
        }
    }
    uint last = count - 1u;
    uint cell = min(faces[face].w, last);
    S6_Wide near = along(centres[cell], d);
    bool moving = true;
    for (int step_ = 0, step__end6 = most_steps(count); step_ < step__end6; step_++) {
        if (!moving) {
            break;
        }
        uint next = cell;
        S6_Wide nearer = near;
        uint start = first[cell];
        uint end = min(first[cell + 1u], start + 6u);
        for (int t = 0, t_end7 = 6; t < t_end7; t++) {
            uint j = start + uint(t);
            if (j >= end) {
                continue;
            }
            uint other = neighbours[j];
            if (other > last) {
                continue;
            }
            S6_Wide s = along(centres[other], d);
            if (op_less(nearer, s) || ((!op_less(s, nearer)) && (other < next))) {
                next = other;
                nearer = s;
            }
        }
        moving = next != cell;
        cell = next;
        near = nearer;
    }
    return cell;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number at_buf2(const device uint* route, uint word) {
    return of(route[word], route[word + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three three_at_buf3(const device uint* route, uint word) {
    return three(at_buf2(route, word), at_buf2(route, word + 2u), at_buf2(route, word + 4u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Piece piece_buf4(const device uint* route, uint word) {
    return Piece{three_at_buf3(route, word), three_at_buf3(route, word + 6u), three_at_buf3(route, word + 12u), at_buf2(route, word + 24u), route[word + 34u]};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three on_piece_buf5(const device uint* route, uint word, uint k, uint n) {
    S1_Number first = at_buf2(route, word + 26u);
    S1_Number part = op_div(op_mul(op_sub(at_buf2(route, word + 28u), first), whole(int(k))), whole(int(n)));
    return point(piece_buf4(route, word), op_add(first, part));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint samples_buf6(const device uint* route, uint word, uint4 info) {
    return (route[word + 32u] * info.w) / info.z + 1u;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* centres [[buffer(0)]], const device uint* route [[buffer(1)]], const device uint* steps [[buffer(2)]], const device uint4* faces [[buffer(3)]], const device uint* first [[buffer(4)]], const device uint* neighbours [[buffer(5)]], device uint4* results [[buffer(6)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint way = params.info.y + (i * 4u);
    S5_Walk w = walk(route[way + 2u]);
    uint piece_var = uint(0);
    while (w.clear && (piece_var < route[way + 1u])) {
        uint word = (route[way] + piece_var) * 36u;
        piece_var = piece_var + 1u;
        if (route[word + 34u] == 2u) {
            continue;
        }
        uint n = samples_buf6(route, word, params.info);
        uint k = uint(1);
        while (w.clear && (k <= n)) {
            S1_Three p = on_piece_buf5(route, word, k, n);
            uint cell = cell_of_buf1(centres, faces, first, neighbours, params.extra.x, uint4(p.x.low, p.x.high, p.y.low, p.y.high), uint4(p.z.low, p.z.high, uint(0), uint(0)));
            w = enter_buf0(steps, w, cell);
            k = k + 1u;
        }
    }
    results[i] = result(w, route[way + 3u]);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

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
struct Piece {
    S1_Three a;
    S1_Three b;
    S1_Three c;
    S1_Number weight;
    uint kind;
};
struct S1_Parts {
    S1_Number q;
    S1_Number r;
};
struct S6_Wide {
    uint low;
    uint high;
};
struct Params {
    uvec4 info;
    uvec4 extra;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_route[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec4 b_distances[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uvec4 b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _number(uint low_1, uint high_1) {
    return S1_Number(low_1, high_1);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number whole(int n) {
    S1_Number _e7 = _number((uint(n) << 16u), uint((n >> 16u)));
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number of(uint low_2, uint high_2) {
    return S1_Number(low_2, high_2);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Number a, S1_Number b) {
    if ((a.high != b.high)) {
        return (int(a.high) < int(b.high));
    }
    return (a.low < b.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three three(S1_Number x, S1_Number y, S1_Number z) {
    return S1_Three(x, y, z);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool same(S1_Number a_1, S1_Number b_1) {
    return ((a_1.low == b_1.low) && (a_1.high == b_1.high));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _zero(S1_Number a_2) {
    return ((a_2.low | a_2.high) == 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _negative(S1_Number a_3) {
    return (int(a_3.high) < 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _below(S1_Number a_4, S1_Number b_2) {
    if ((a_4.high != b_2.high)) {
        return (a_4.high < b_2.high);
    }
    return (a_4.low < b_2.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_sub(S1_Number a_5, S1_Number b_3) {
    S1_Number _e15 = _number((a_5.low - b_3.low), ((a_5.high - b_3.high) - ((a_5.low < b_3.low) ? 1u : 0u)));
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Parts _divide(S1_Number n_1, S1_Number d) {
    S1_Number q = S1_Number(0u, 0u);
    S1_Number r = S1_Number(0u, 0u);
    int i = 0;
    uint bit = 0u;
    S1_Number _e4 = _number(0u, 0u);
    q = _e4;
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
            int b_16 = (63 - _e15);
            bit = 0u;
            if ((b_16 >= 32)) {
                bit = ((n_1.high >> uint(uint((b_16 - 32)))) & 1u);
            } else {
                bit = ((n_1.low >> uint(uint(b_16))) & 1u);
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
                if ((b_16 >= 32)) {
                    uint _e60 = q.low;
                    uint _e62 = q.high;
                    S1_Number _e70 = _number(_e60, (_e62 | (1u << uint(uint((b_16 - 32))))));
                    q = _e70;
                } else {
                    uint _e72 = q.low;
                    uint _e79 = q.high;
                    S1_Number _e80 = _number((_e72 | (1u << uint(uint(b_16)))), _e79);
                    q = _e80;
                }
            }
        }
    }
    S1_Number _e84 = q;
    S1_Number _e85 = r;
    return S1_Parts(_e84, _e85);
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
NEMI_COMPUTE_GLSL(R"(S1_Parts _divide_signed(S1_Number a_8, S1_Number b_4) {
    S1_Number q_1 = S1_Number(0u, 0u);
    S1_Number r_1 = S1_Number(0u, 0u);
    S1_Number _e2 = _size(a_8);
    S1_Number _e3 = _size(b_4);
    S1_Parts _e4 = _divide(_e2, _e3);
    q_1 = _e4.q;
    r_1 = _e4.r;
    bool _e9 = _negative(a_8);
    bool _e10 = _negative(b_4);
    if ((_e9 != _e10)) {
        S1_Number _e12 = q_1;
        S1_Number _e13 = op_neg(_e12);
        q_1 = _e13;
    }
    bool _e14 = _negative(a_8);
    if (_e14) {
        S1_Number _e15 = r_1;
        S1_Number _e16 = op_neg(_e15);
        r_1 = _e16;
    }
    S1_Number _e17 = q_1;
    S1_Number _e18 = r_1;
    return S1_Parts(_e17, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _up16_(S1_Number a_9) {
    S1_Number _e11 = _number((a_9.low << 16u), ((a_9.high << 16u) | (a_9.low >> 16u)));
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_add(S1_Number a_10, S1_Number b_5) {
    uint low_7 = (a_10.low + b_5.low);
    S1_Number _e14 = _number(low_7, ((a_10.high + b_5.high) + ((low_7 < a_10.low) ? 1u : 0u)));
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_div(S1_Number a_11, S1_Number b_6) {
    bool _e2 = _zero(b_6);
    if (_e2) {
        bool _e3 = _negative(a_11);
        if (_e3) {
            S1_Number _e6 = _number(0u, 2147483648u);
            return _e6;
        }
        S1_Number _e9 = _number(4294967295u, 2147483647u);
        return _e9;
    }
    S1_Parts _e10 = _divide_signed(a_11, b_6);
    S1_Number _e12 = _up16_(_e10.r);
    S1_Parts _e13 = _divide_signed(_e12, b_6);
    S1_Number _e15 = _up16_(_e10.q);
    S1_Number _e17 = op_add(_e15, _e13.q);
    return _e17;
}

)"),
NEMI_COMPUTE_GLSL(R"(S6_Wide product_u32_(uint a_12, uint b_7) {
    uint a0_ = (a_12 & 65535u);
    uint a1_ = (a_12 >> 16u);
    uint b0_ = (b_7 & 65535u);
    uint b1_ = (b_7 >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S6_Wide(((p00_ & 65535u) | (middle << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint _carry(uint sum, uint part_1) {
    return ((sum < part_1) ? 1u : 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_mul(S1_Number a_13, S1_Number b_8) {
    uint r1_ = 0u;
    S1_Number out_ = S1_Number(0u, 0u);
    uint top = 0u;
    S1_Number _e2 = _size(a_13);
    S1_Number _e3 = _size(b_8);
    S6_Wide _e6 = product_u32_(_e2.low, _e3.low);
    S6_Wide _e9 = product_u32_(_e2.low, _e3.high);
    S6_Wide _e12 = product_u32_(_e2.high, _e3.low);
    S6_Wide _e15 = product_u32_(_e2.high, _e3.high);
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
    bool _e39 = _negative(a_13);
    bool _e40 = _negative(b_8);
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
NEMI_COMPUTE_GLSL(R"(S1_Number _half(S1_Number a_14) {
    S1_Number _e11 = _number(((a_14.low >> 1u) | (a_14.high << 31u)), (a_14.high >> 1u));
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _square_root(S1_Number n_2) {
    S1_Number left = S1_Number(0u, 0u);
    S1_Number r_2 = S1_Number(0u, 0u);
    S1_Number bit_1 = S1_Number(0u, 0u);
    int i_1 = 0;
    left = n_2;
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
NEMI_COMPUTE_GLSL(R"(S1_Number root(S1_Number a_15) {
    bool local_2 = false;
    bool _e1 = _negative(a_15);
    if (!(_e1)) {
        bool _e5 = _zero(a_15);
        local_2 = _e5;
    } else {
        local_2 = true;
    }
    bool _e7 = local_2;
    if (_e7) {
        S1_Number _e10 = _number(0u, 0u);
        return _e10;
    }
    if ((a_15.high < 32768u)) {
        S1_Number _e14 = _up16_(a_15);
        S1_Number _e15 = _square_root(_e14);
        return _e15;
    }
    S1_Number _e16 = _square_root(a_15);
    S1_Number _e27 = _number((_e16.low << 8u), ((_e16.high << 8u) | (_e16.low >> 24u)));
    return _e27;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number dot3_(S1_Three a_16, S1_Three b_9) {
    S1_Number _e4 = op_mul(a_16.x, b_9.x);
    S1_Number _e7 = op_mul(a_16.y, b_9.y);
    S1_Number _e8 = op_add(_e4, _e7);
    S1_Number _e11 = op_mul(a_16.z, b_9.z);
    S1_Number _e12 = op_add(_e8, _e11);
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three unit(S1_Three a_17) {
    S1_Number _e1 = dot3_(a_17, a_17);
    S1_Number _e2 = root(_e1);
    S1_Number _e4 = whole(0);
    bool _e5 = same(_e2, _e4);
    if (_e5) {
        S1_Three _e6 = three(_e4, _e4, _e4);
        return _e6;
    }
    S1_Number _e8 = op_div(a_17.x, _e2);
    S1_Number _e10 = op_div(a_17.y, _e2);
    S1_Number _e12 = op_div(a_17.z, _e2);
    S1_Three _e13 = three(_e8, _e10, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three number_op_add(S1_Three a_18, S1_Three b_10) {
    S1_Number _e4 = op_add(a_18.x, b_10.x);
    S1_Number _e7 = op_add(a_18.y, b_10.y);
    S1_Number _e10 = op_add(a_18.z, b_10.z);
    S1_Three _e11 = three(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three number_op_mul(S1_Three a_19, S1_Number n_3) {
    S1_Number _e3 = op_mul(a_19.x, n_3);
    S1_Number _e5 = op_mul(a_19.y, n_3);
    S1_Number _e7 = op_mul(a_19.z, n_3);
    S1_Three _e8 = three(_e3, _e5, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three point(Piece p, S1_Number t) {
    S1_Number _e3 = whole(1);
    S1_Number _e4 = op_sub(_e3, t);
    if ((p.kind != 1u)) {
        S1_Three _e9 = number_op_mul(p.a, _e4);
        S1_Three _e11 = number_op_mul(p.c, t);
        S1_Three _e12 = number_op_add(_e9, _e11);
        return _e12;
    }
    S1_Number _e13 = op_mul(t, _e4);
    S1_Number _e15 = op_mul(_e13, p.weight);
    S1_Number _e17 = op_mul(_e4, _e4);
    S1_Three _e18 = number_op_mul(p.a, _e17);
    S1_Number _e20 = op_add(_e15, _e15);
    S1_Three _e21 = number_op_mul(p.b, _e20);
    S1_Three _e22 = number_op_add(_e18, _e21);
    S1_Number _e24 = op_mul(t, t);
    S1_Three _e25 = number_op_mul(p.c, _e24);
    S1_Three _e26 = number_op_add(_e22, _e25);
    return _e26;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three number_op_sub(S1_Three a_20, S1_Three b_11) {
    S1_Number _e4 = op_sub(a_20.x, b_11.x);
    S1_Number _e7 = op_sub(a_20.y, b_11.y);
    S1_Number _e10 = op_sub(a_20.z, b_11.z);
    S1_Three _e11 = three(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three cross_(S1_Three a_21, S1_Three b_12) {
    S1_Number _e4 = op_mul(a_21.y, b_12.z);
    S1_Number _e7 = op_mul(a_21.z, b_12.y);
    S1_Number _e8 = op_sub(_e4, _e7);
    S1_Number _e11 = op_mul(a_21.z, b_12.x);
    S1_Number _e14 = op_mul(a_21.x, b_12.z);
    S1_Number _e15 = op_sub(_e11, _e14);
    S1_Number _e18 = op_mul(a_21.x, b_12.y);
    S1_Number _e21 = op_mul(a_21.y, b_12.x);
    S1_Number _e22 = op_sub(_e18, _e21);
    S1_Three _e23 = three(_e8, _e15, _e22);
    return _e23;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number at_buf0_(uint word) {
    uint _e3 = b_route[word];
    uint _e8 = b_route[(word + 1u)];
    S1_Number _e9 = of(_e3, _e8);
    return _e9;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three three_at_buf1_(uint word_1) {
    S1_Number _e1 = at_buf0_(word_1);
    S1_Number _e4 = at_buf0_((word_1 + 2u));
    S1_Number _e7 = at_buf0_((word_1 + 4u));
    S1_Three _e8 = three(_e1, _e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(Piece piece_buf2_(uint word_2) {
    S1_Three _e1 = three_at_buf1_(word_2);
    S1_Three _e4 = three_at_buf1_((word_2 + 6u));
    S1_Three _e7 = three_at_buf1_((word_2 + 12u));
    S1_Number _e10 = at_buf0_((word_2 + 24u));
    uint _e15 = b_route[(word_2 + 34u)];
    return Piece(_e1, _e4, _e7, _e10, _e15);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    S1_Number s = S1_Number(0u, 0u);
    uint low = 0u;
    uint high = 0u;
    S1_Number part = S1_Number(0u, 0u);
    S1_Three h = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    Params params = b_params;
    uint i_2 = id.x;
    if ((i_2 >= params.info.x)) {
        return;
    }
    S1_Number _e8 = whole(1);
    S1_Number _e13 = of(params.extra.x, params.extra.y);
    uint _e17 = b_distances[i_2].x;
    uint _e21 = b_distances[i_2].y;
    S1_Number _e22 = of(_e17, _e21);
    s = _e22;
    S1_Number _e24 = s;
    S1_Number _e26 = whole(0);
    bool _e27 = op_less(_e24, _e26);
    if (_e27) {
        S1_Number _e29 = whole(0);
        s = _e29;
    }
    S1_Number _e30 = s;
    bool _e31 = op_less(_e13, _e30);
    if (_e31) {
        s = _e13;
    }
    high = (params.info.y - 1u);
    while(true) {
        uint _e39 = low;
        uint _e40 = high;
        if ((_e39 < _e40)) {
        } else {
            break;
        }
        {
            uint _e42 = low;
            uint _e43 = high;
            uint middle_1 = (((_e42 + _e43) + 1u) / 2u);
            S1_Number _e49 = s;
            S1_Number _e54 = at_buf0_(((middle_1 * 36u) + 30u));
            bool _e55 = op_less(_e49, _e54);
            if (_e55) {
                high = (middle_1 - 1u);
            } else {
                low = middle_1;
            }
        }
    }
    uint _e58 = low;
    uint word_13 = (_e58 * 36u);
    Piece _e61 = piece_buf2_(word_13);
    S1_Number _e64 = at_buf0_((word_13 + 26u));
    S1_Number _e67 = at_buf0_((word_13 + 32u));
    S1_Number _e69 = whole(0);
    part = _e69;
    S1_Number _e71 = part;
    bool _e72 = same(_e67, _e71);
    if (!(_e72)) {
        S1_Number _e74 = s;
        S1_Number _e77 = at_buf0_((word_13 + 30u));
        S1_Number _e78 = op_sub(_e74, _e77);
        S1_Number _e79 = op_div(_e78, _e67);
        part = _e79;
    }
    S1_Number _e80 = part;
    bool _e81 = op_less(_e8, _e80);
    if (_e81) {
        part = _e8;
    }
    S1_Number _e84 = at_buf0_((word_13 + 28u));
    S1_Number _e85 = op_sub(_e84, _e64);
    S1_Number _e86 = part;
    S1_Number _e87 = op_mul(_e85, _e86);
    S1_Number _e88 = op_add(_e64, _e87);
    S1_Three _e89 = point(_e61, _e88);
    S1_Three _e90 = unit(_e89);
    h = _e90;
    if ((_e61.kind == 1u)) {
        S1_Number _e96 = whole(256);
        S1_Number _e99 = op_mul(_e61.weight, _e96);
        S1_Three _e100 = number_op_mul(_e61.b, _e99);
        S1_Three _e102 = number_op_mul(_e61.a, _e96);
        S1_Three _e103 = number_op_sub(_e100, _e102);
        S1_Number _e104 = op_sub(_e8, _e88);
        S1_Three _e105 = number_op_mul(_e103, _e104);
        S1_Three _e107 = number_op_mul(_e61.c, _e96);
        S1_Three _e108 = number_op_sub(_e107, _e100);
        S1_Three _e109 = number_op_mul(_e108, _e88);
        S1_Three _e110 = number_op_add(_e105, _e109);
        S1_Number _e111 = dot3_(_e90, _e110);
        S1_Three _e112 = number_op_mul(_e90, _e111);
        S1_Three _e113 = number_op_sub(_e110, _e112);
        h = _e113;
    } else {
        S1_Three _e116 = three_at_buf1_((word_13 + 18u));
        S1_Three _e117 = cross_(_e116, _e90);
        h = _e117;
    }
    S1_Three _e118 = h;
    S1_Three _e119 = unit(_e118);
    h = _e119;
    b_results[(i_2 * 4u)] = uvec4(_e90.x.low, _e90.x.high, _e90.y.low, _e90.y.high);
    uint _e145 = h.x.low;
    uint _e148 = h.x.high;
    b_results[((i_2 * 4u) + 1u)] = uvec4(_e90.z.low, _e90.z.high, _e145, _e148);
    uint _e158 = h.y.low;
    uint _e161 = h.y.high;
    uint _e164 = h.z.low;
    uint _e167 = h.z.high;
    b_results[((i_2 * 4u) + 2u)] = uvec4(_e158, _e161, _e164, _e167);
    uint _e175 = low;
    S1_Number _e178 = s;
    bool _e179 = op_less(_e178, _e13);
    b_results[((i_2 * 4u) + 3u)] = uvec4(_e175, ((_e179 ? 0u : 1u) | (_e61.kind << 1u)), 0u, 0u);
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
struct Piece {
    S1_Three a;
    S1_Three b;
    S1_Three c;
    S1_Number weight;
    uint kind;
};
struct S1_Parts {
    S1_Number q;
    S1_Number r;
};
struct S6_Wide {
    uint low;
    uint high;
};
struct Params {
    uvec4 info;
    uvec4 extra;
};
struct S5_Walk {
    uint cell;
    uint cost;
    uint entered;
    bool clear;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_route[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_steps[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uvec2 b_warp[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uvec4 b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S5_Walk walk(uint cell) {
    return S5_Walk(cell, 0u, 0u, true);
}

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
NEMI_COMPUTE_GLSL(R"(uvec4 result(S5_Walk w_2, uint goal) {
    return uvec4(((w_2.clear && (w_2.cell == goal)) ? 1u : 0u), w_2.cell, w_2.cost, w_2.entered);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number at_buf0_res(uint word_3) {
    uint _e3 = b_route[word_3];
    uint _e8 = b_route[(word_3 + 1u)];
    S1_Number _e9 = of(_e3, _e8);
    return _e9;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three three_at_buf1_res(uint word_4) {
    S1_Number _e1 = at_buf0_res(word_4);
    S1_Number _e4 = at_buf0_res((word_4 + 2u));
    S1_Number _e7 = at_buf0_res((word_4 + 4u));
    S1_Three _e8 = three(_e1, _e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(Piece piece_buf2_res(uint word_5) {
    S1_Three _e1 = three_at_buf1_res(word_5);
    S1_Three _e4 = three_at_buf1_res((word_5 + 6u));
    S1_Three _e7 = three_at_buf1_res((word_5 + 12u));
    S1_Number _e10 = at_buf0_res((word_5 + 24u));
    uint _e15 = b_route[(word_5 + 34u)];
    return Piece(_e1, _e4, _e7, _e10, _e15);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three on_piece_buf3_(uint word_6, uint k_2, uint n_4) {
    S1_Number _e5 = at_buf0_res((word_6 + 26u));
    S1_Number _e8 = at_buf0_res((word_6 + 28u));
    S1_Number _e9 = op_sub(_e8, _e5);
    S1_Number _e11 = whole(int(k_2));
    S1_Number _e12 = op_mul(_e9, _e11);
    S1_Number _e14 = whole(int(n_4));
    S1_Number _e15 = op_div(_e12, _e14);
    Piece _e16 = piece_buf2_res(word_6);
    S1_Number _e17 = op_add(_e5, _e15);
    S1_Three _e18 = point(_e16, _e17);
    return _e18;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number edge_buf4_(int k_3) {
    uint _e4 = b_warp[k_3].x;
    uint _e8 = b_warp[k_3].y;
    S1_Number _e9 = of(_e4, _e8);
    return _e9;
}

)"),
NEMI_COMPUTE_GLSL(R"(int place_buf5_(int n_5, S1_Number x_1) {
    S1_Number at_var = S1_Number(0u, 0u);
    int low_3 = 0;
    int high_3 = 0;
    at_var = x_1;
    S1_Number _e3 = at_var;
    S1_Number _e5 = edge_buf4_(0);
    bool _e6 = op_less(_e3, _e5);
    if (_e6) {
        S1_Number _e8 = edge_buf4_(0);
        at_var = _e8;
    }
    S1_Number _e9 = at_var;
    S1_Number _e10 = edge_buf4_(n_5);
    bool _e11 = op_less(_e9, _e10);
    if (!(_e11)) {
        S1_Number _e13 = edge_buf4_(n_5);
        at_var = _e13;
    }
    high_3 = n_5;
    while(true) {
        int _e17 = high_3;
        int _e18 = low_3;
        if (((_e17 - _e18) > 1)) {
        } else {
            break;
        }
        {
            int _e22 = low_3;
            int _e23 = high_3;
            int middle_1 = ((_e22 + _e23) / 2);
            S1_Number _e27 = at_var;
            S1_Number _e28 = edge_buf4_(middle_1);
            bool _e29 = op_less(_e27, _e28);
            if (_e29) {
                high_3 = middle_1;
            } else {
                low_3 = middle_1;
            }
        }
    }
    int _e30 = low_3;
    return _e30;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint cell_of_buf6_(int n_6, S1_Three d_1) {
    bool local_3 = false;
    bool local_4 = false;
    bool local_5 = false;
    bool local_6 = false;
    bool local_7 = false;
    int face = 0;
    S1_Number depth = S1_Number(0u, 0u);
    S1_Number u = S1_Number(0u, 0u);
    S1_Number v = S1_Number(0u, 0u);
    bool local_8 = false;
    S1_Number _e3 = size(d_1.x);
    S1_Number _e5 = size(d_1.y);
    S1_Number _e7 = size(d_1.z);
    S1_Number _e9 = whole(0);
    bool _e10 = op_less(_e9, _e3);
    if (!(_e10)) {
        bool _e14 = op_less(_e9, _e5);
        local_3 = !(_e14);
    } else {
        local_3 = false;
    }
    bool _e17 = local_3;
    if (_e17) {
        bool _e20 = op_less(_e9, _e7);
        local_4 = !(_e20);
    } else {
        local_4 = false;
    }
    bool _e23 = local_4;
    if (_e23) {
        bool _e26 = same(_e3, _e9);
        local_5 = _e26;
    } else {
        local_5 = false;
    }
    bool _e28 = local_5;
    if (_e28) {
        bool _e31 = same(_e5, _e9);
        local_6 = _e31;
    } else {
        local_6 = false;
    }
    bool _e33 = local_6;
    if (_e33) {
        bool _e36 = same(_e7, _e9);
        local_7 = _e36;
    } else {
        local_7 = false;
    }
    bool _e38 = local_7;
    if (_e38) {
        return uint((((n_6 / 2) * n_6) + (n_6 / 2)));
    }
    depth = _e3;
    u = d_1.z;
    S1_Number _e52 = op_neg(d_1.y);
    v = _e52;
    bool _e54 = op_less(_e3, _e5);
    if (!(_e54)) {
        bool _e58 = op_less(_e3, _e7);
        local_8 = !(_e58);
    } else {
        local_8 = false;
    }
    bool _e61 = local_8;
    if (_e61) {
        bool _e63 = op_less(d_1.x, _e9);
        if (_e63) {
            face = 1;
        } else {
            S1_Number _e66 = op_neg(d_1.z);
            u = _e66;
        }
    } else {
        bool _e67 = op_less(_e5, _e7);
        if (!(_e67)) {
            depth = _e5;
            u = d_1.x;
            v = d_1.z;
            face = 2;
            bool _e73 = op_less(d_1.y, _e9);
            if (_e73) {
                face = 3;
                S1_Number _e76 = op_neg(d_1.z);
                v = _e76;
            }
        } else {
            depth = _e7;
            u = d_1.x;
            face = 4;
            bool _e80 = op_less(d_1.z, _e9);
            if (_e80) {
                face = 5;
                S1_Number _e83 = op_neg(d_1.x);
                u = _e83;
            }
        }
    }
    S1_Number _e84 = u;
    S1_Number _e85 = depth;
    S1_Number _e86 = op_div(_e84, _e85);
    int _e87 = place_buf5_(n_6, _e86);
    S1_Number _e88 = v;
    S1_Number _e89 = depth;
    S1_Number _e90 = op_div(_e88, _e89);
    int _e91 = place_buf5_(n_6, _e90);
    int _e92 = face;
    return uint(((((_e92 * n_6) * n_6) + (_e91 * n_6)) + _e87));
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Walk enter_buf7_(S5_Walk w_3, uint cell_1) {
    uint k_4 = 0u;
    if ((cell_1 == w_3.cell)) {
        return w_3;
    }
    uint _e7 = b_steps[w_3.cell];
    k_4 = _e7;
    while(true) {
        uint _e9 = k_4;
        uint _e15 = b_steps[(w_3.cell + 1u)];
        if ((_e9 < _e15)) {
        } else {
            break;
        }
        {
            uint _e18 = k_4;
            uint _e20 = b_steps[_e18];
            if ((_e20 == cell_1)) {
                uint _e24 = k_4;
                uint _e28 = b_steps[(_e24 + 1u)];
                return S5_Walk(cell_1, (w_3.cost + _e28), (w_3.entered + 1u), true);
            }
            uint _e35 = k_4;
            k_4 = (_e35 + 2u);
        }
    }
    return S5_Walk(w_3.cell, w_3.cost, w_3.entered, false);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint samples_buf8_(uint word_7, uvec4 info) {
    uint _e6 = b_route[(word_7 + 32u)];
    return (((_e6 * info.w) / info.z) + 1u);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    S5_Walk w = S5_Walk(0u, 0u, 0u, false);
    uint piece_var = 0u;
    bool local = false;
    uint k = 0u;
    Params params = b_params;
    uint i_2 = id_1.x;
    if ((i_2 >= params.info.x)) {
        return;
    }
    uint way = (params.info.y + (i_2 * 4u));
    uint _e16 = b_route[(way + 2u)];
    S5_Walk _e17 = walk(_e16);
    w = _e17;
    while(true) {
        bool _e22 = w.clear;
        if (_e22) {
            uint _e25 = piece_var;
            uint _e30 = b_route[(way + 1u)];
            local = (_e25 < _e30);
        } else {
            local = false;
        }
        bool _e33 = local;
        if (_e33) {
        } else {
            break;
        }
        {
            uint _e36 = b_route[way];
            uint _e37 = piece_var;
            uint word_13 = ((_e36 + _e37) * 36u);
            uint _e41 = piece_var;
            piece_var = (_e41 + 1u);
            uint _e48 = b_route[(word_13 + 34u)];
            if ((_e48 == 2u)) {
                continue;
            }
            uint _e52 = samples_buf8_(word_13, params.info);
            k = 1u;
            while(true) {
                bool _e56 = w.clear;
                uint _e57 = k;
                if ((_e56 && (_e57 <= _e52))) {
                } else {
                    break;
                }
                {
                    S5_Walk _e60 = w;
                    uint _e64 = k;
                    S1_Three _e65 = on_piece_buf3_(word_13, _e64, _e52);
                    uint _e66 = cell_of_buf6_(int(params.extra.x), _e65);
                    S5_Walk _e67 = enter_buf7_(_e60, _e66);
                    w = _e67;
                    uint _e68 = k;
                    k = (_e68 + 1u);
                }
            }
        }
    }
    S5_Walk _e73 = w;
    uint _e78 = b_route[(way + 3u)];
    uvec4 _e79 = result(_e73, _e78);
    b_results[i_2] = _e79;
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
struct Piece {
    S1_Three a;
    S1_Three b;
    S1_Three c;
    S1_Number weight;
    uint kind;
};
struct S1_Parts {
    S1_Number q;
    S1_Number r;
};
struct S6_Wide {
    uint low;
    uint high;
};
struct Params {
    uvec4 info;
    uvec4 extra;
};
struct S5_Walk {
    uint cell;
    uint cost;
    uint entered;
    bool clear;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec4 b_centres[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_route[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_steps[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { uvec4 b_faces[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) readonly buffer Block4 { uint b_first[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) readonly buffer Block5 { uint b_neighbours[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 6) buffer Block6 { uvec4 b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(bool wide_op_less(S6_Wide a_23, S6_Wide b_13) {
    if ((a_23.high != b_13.high)) {
        return (int(a_23.high) < int(b_13.high));
    }
    return (a_23.low < b_13.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool large(S6_Wide a_24) {
    bool local_9 = false;
    S6_Wide most = S6_Wide(16777216u, 0u);
    bool _e5 = wide_op_less(a_24, most);
    if (!(!(_e5))) {
        bool _e15 = wide_op_less(S6_Wide(uint(-16777216), uint((-16777216 >> 31u))), a_24);
        local_9 = !(_e15);
    } else {
        local_9 = true;
    }
    bool _e18 = local_9;
    return _e18;
}

)"),
NEMI_COMPUTE_GLSL(R"(S6_Wide halved(S6_Wide a_25) {
    return S6_Wide(((a_25.low >> 1u) | (a_25.high << 31u)), uint((int(a_25.high) >> 1u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S6_Wide wide_op_add(S6_Wide a_26, S6_Wide b_14) {
    uint low_8 = (a_26.low + b_14.low);
    return S6_Wide(low_8, ((a_26.high + b_14.high) + ((low_8 < a_26.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S6_Wide product(int a_27, int b_15) {
    S6_Wide _e4 = product_u32_(uint(a_27), uint(b_15));
    return S6_Wide(_e4.low, ((_e4.high - ((a_27 < 0) ? uint(b_15) : 0u)) - ((b_15 < 0) ? uint(a_27) : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S6_Wide along(uvec4 a_28, ivec3 d_2) {
    S6_Wide _e5 = product(int(a_28.x), d_2.x);
    S6_Wide _e9 = product(int(a_28.y), d_2.y);
    S6_Wide _e10 = wide_op_add(_e5, _e9);
    S6_Wide _e14 = product(int(a_28.z), d_2.z);
    S6_Wide _e15 = wide_op_add(_e10, _e14);
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(int most_steps(uint cells_var) {
    uint r_3 = 0u;
    int k_5 = 0;
    int k_6 = 0;
    r_3 = uint(sqrt(float(cells_var)));
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e18 = k_5;
            k_5 = (_e18 + 1);
        }
        loop_init_2 = false;
        int _e8 = k_5;
        if ((_e8 < 2)) {
        } else {
            break;
        }
        {
            uint _e10 = r_3;
            uint _e11 = r_3;
            if (((_e10 * _e11) > cells_var)) {
                uint _e14 = r_3;
                r_3 = (_e14 - 1u);
            }
        }
    }
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e37 = k_6;
            k_6 = (_e37 + 1);
        }
        loop_init_3 = false;
        int _e23 = k_6;
        if ((_e23 < 2)) {
        } else {
            break;
        }
        {
            uint _e25 = r_3;
            uint _e28 = r_3;
            if ((((_e25 + 1u) * (_e28 + 1u)) <= cells_var)) {
                uint _e33 = r_3;
                r_3 = (_e33 + 1u);
            }
        }
    }
    uint _e39 = r_3;
    return int(((_e39 / 2u) + 16u));
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Walk enter_buf0_(S5_Walk w_4, uint cell_2) {
    uint k_7 = 0u;
    if ((cell_2 == w_4.cell)) {
        return w_4;
    }
    uint _e7 = b_steps[w_4.cell];
    k_7 = _e7;
    while(true) {
        uint _e9 = k_7;
        uint _e15 = b_steps[(w_4.cell + 1u)];
        if ((_e9 < _e15)) {
        } else {
            break;
        }
        {
            uint _e18 = k_7;
            uint _e20 = b_steps[_e18];
            if ((_e20 == cell_2)) {
                uint _e24 = k_7;
                uint _e28 = b_steps[(_e24 + 1u)];
                return S5_Walk(cell_2, (w_4.cost + _e28), (w_4.entered + 1u), true);
            }
            uint _e35 = k_7;
            k_7 = (_e35 + 2u);
        }
    }
    return S5_Walk(w_4.cell, w_4.cost, w_4.entered, false);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint geodesic_sphere_cell_of_buf1_(uint count, uvec4 low_4, uvec4 high_4) {
    S6_Wide x_2 = S6_Wide(0u, 0u);
    S6_Wide y_1 = S6_Wide(0u, 0u);
    S6_Wide z_1 = S6_Wide(0u, 0u);
    int k_8 = 0;
    bool local_10 = false;
    bool local_11 = false;
    int face_1 = 0;
    S6_Wide best = S6_Wide(0u, 0u);
    int f = 1;
    uint cell_3 = 0u;
    S6_Wide near = S6_Wide(0u, 0u);
    bool moving = true;
    int step_ = 0;
    uint next = 0u;
    S6_Wide nearer = S6_Wide(0u, 0u);
    int t_1 = 0;
    bool local_12 = false;
    x_2 = S6_Wide(low_4.x, low_4.y);
    y_1 = S6_Wide(low_4.z, low_4.w);
    z_1 = S6_Wide(high_4.x, high_4.y);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e43 = k_8;
            k_8 = (_e43 + 1);
        }
        loop_init_4 = false;
        int _e18 = k_8;
        if ((_e18 < 64)) {
        } else {
            break;
        }
        {
            S6_Wide _e20 = x_2;
            bool _e21 = large(_e20);
            if (!(_e21)) {
                S6_Wide _e25 = y_1;
                bool _e26 = large(_e25);
                local_10 = _e26;
            } else {
                local_10 = true;
            }
            bool _e28 = local_10;
            if (!(_e28)) {
                S6_Wide _e32 = z_1;
                bool _e33 = large(_e32);
                local_11 = _e33;
            } else {
                local_11 = true;
            }
            bool _e35 = local_11;
            if (_e35) {
                S6_Wide _e36 = x_2;
                S6_Wide _e37 = halved(_e36);
                x_2 = _e37;
                S6_Wide _e38 = y_1;
                S6_Wide _e39 = halved(_e38);
                y_1 = _e39;
                S6_Wide _e40 = z_1;
                S6_Wide _e41 = halved(_e40);
                z_1 = _e41;
            }
        }
    }
    uint _e46 = x_2.low;
    uint _e49 = y_1.low;
    uint _e52 = z_1.low;
    ivec3 d_4 = ivec3(int(_e46), int(_e49), int(_e52));
    uvec4 _e59 = b_faces[0];
    S6_Wide _e60 = along(_e59, d_4);
    best = _e60;
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e76 = f;
            f = (_e76 + 1);
        }
        loop_init_5 = false;
        int _e65 = f;
        if ((_e65 < 20)) {
        } else {
            break;
        }
        {
            int _e68 = f;
            uvec4 _e70 = b_faces[_e68];
            S6_Wide _e71 = along(_e70, d_4);
            S6_Wide _e72 = best;
            bool _e73 = wide_op_less(_e72, _e71);
            if (_e73) {
                best = _e71;
                int _e74 = f;
                face_1 = _e74;
            }
        }
    }
    uint last = (count - 1u);
    int _e81 = face_1;
    uint _e84 = b_faces[_e81].w;
    cell_3 = min(_e84, last);
    uint _e88 = cell_3;
    uvec4 _e90 = b_centres[_e88];
    S6_Wide _e91 = along(_e90, d_4);
    near = _e91;
    int _e95 = most_steps(count);
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            int _e158 = step_;
            step_ = (_e158 + 1);
        }
        loop_init_6 = false;
        int _e98 = step_;
        if ((_e98 < _e95)) {
        } else {
            break;
        }
        {
            bool _e100 = moving;
            if (!(_e100)) {
                break;
            }
            uint _e102 = cell_3;
            next = _e102;
            S6_Wide _e104 = near;
            nearer = _e104;
            uint _e107 = cell_3;
            uint start = b_first[_e107];
            uint _e111 = cell_3;
            uint _e115 = b_first[(_e111 + 1u)];
            uint end = min(_e115, (start + 6u));
            t_1 = 0;
            bool loop_init_7 = true;
            while(true) {
                if (!loop_init_7) {
                    int _e150 = t_1;
                    t_1 = (_e150 + 1);
                }
                loop_init_7 = false;
                int _e122 = t_1;
                if ((_e122 < 6)) {
                } else {
                    break;
                }
                {
                    int _e124 = t_1;
                    uint j = (start + uint(_e124));
                    if ((j >= end)) {
                        continue;
                    }
                    uint other = b_neighbours[j];
                    if ((other > last)) {
                        continue;
                    }
                    uvec4 _e134 = b_centres[other];
                    S6_Wide _e135 = along(_e134, d_4);
                    S6_Wide _e136 = nearer;
                    bool _e137 = wide_op_less(_e136, _e135);
                    if (!(_e137)) {
                        S6_Wide _e141 = nearer;
                        bool _e142 = wide_op_less(_e135, _e141);
                        uint _e144 = next;
                        local_12 = (!(_e142) && (other < _e144));
                    } else {
                        local_12 = true;
                    }
                    bool _e148 = local_12;
                    if (_e148) {
                        next = other;
                        nearer = _e135;
                    }
                }
            }
            uint _e152 = next;
            uint _e153 = cell_3;
            moving = (_e152 != _e153);
            uint _e155 = next;
            cell_3 = _e155;
            S6_Wide _e156 = nearer;
            near = _e156;
        }
    }
    uint _e160 = cell_3;
    return _e160;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number at_buf2_(uint word_8) {
    uint _e3 = b_route[word_8];
    uint _e8 = b_route[(word_8 + 1u)];
    S1_Number _e9 = of(_e3, _e8);
    return _e9;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three three_at_buf3_(uint word_9) {
    S1_Number _e1 = at_buf2_(word_9);
    S1_Number _e4 = at_buf2_((word_9 + 2u));
    S1_Number _e7 = at_buf2_((word_9 + 4u));
    S1_Three _e8 = three(_e1, _e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(Piece piece_buf4_(uint word_10) {
    S1_Three _e1 = three_at_buf3_(word_10);
    S1_Three _e4 = three_at_buf3_((word_10 + 6u));
    S1_Three _e7 = three_at_buf3_((word_10 + 12u));
    S1_Number _e10 = at_buf2_((word_10 + 24u));
    uint _e15 = b_route[(word_10 + 34u)];
    return Piece(_e1, _e4, _e7, _e10, _e15);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three on_piece_buf5_(uint word_11, uint k_9, uint n_7) {
    S1_Number _e5 = at_buf2_((word_11 + 26u));
    S1_Number _e8 = at_buf2_((word_11 + 28u));
    S1_Number _e9 = op_sub(_e8, _e5);
    S1_Number _e11 = whole(int(k_9));
    S1_Number _e12 = op_mul(_e9, _e11);
    S1_Number _e14 = whole(int(n_7));
    S1_Number _e15 = op_div(_e12, _e14);
    Piece _e16 = piece_buf4_(word_11);
    S1_Number _e17 = op_add(_e5, _e15);
    S1_Three _e18 = point(_e16, _e17);
    return _e18;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint samples_buf6_(uint word_12, uvec4 info_1) {
    uint _e6 = b_route[(word_12 + 32u)];
    return (((_e6 * info_1.w) / info_1.z) + 1u);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    S5_Walk w_1 = S5_Walk(0u, 0u, 0u, false);
    uint piece_var_1 = 0u;
    bool local_1 = false;
    uint k_1 = 0u;
    Params params = b_params;
    uint i_2 = id_2.x;
    if ((i_2 >= params.info.x)) {
        return;
    }
    uint way = (params.info.y + (i_2 * 4u));
    uint _e16 = b_route[(way + 2u)];
    S5_Walk _e17 = walk(_e16);
    w_1 = _e17;
    while(true) {
        bool _e22 = w_1.clear;
        if (_e22) {
            uint _e25 = piece_var_1;
            uint _e30 = b_route[(way + 1u)];
            local_1 = (_e25 < _e30);
        } else {
            local_1 = false;
        }
        bool _e33 = local_1;
        if (_e33) {
        } else {
            break;
        }
        {
            uint _e36 = b_route[way];
            uint _e37 = piece_var_1;
            uint word_13 = ((_e36 + _e37) * 36u);
            uint _e41 = piece_var_1;
            piece_var_1 = (_e41 + 1u);
            uint _e48 = b_route[(word_13 + 34u)];
            if ((_e48 == 2u)) {
                continue;
            }
            uint _e52 = samples_buf6_(word_13, params.info);
            k_1 = 1u;
            while(true) {
                bool _e56 = w_1.clear;
                uint _e57 = k_1;
                if ((_e56 && (_e57 <= _e52))) {
                } else {
                    break;
                }
                {
                    uint _e60 = k_1;
                    S1_Three _e61 = on_piece_buf5_(word_13, _e60, _e52);
                    uint _e80 = geodesic_sphere_cell_of_buf1_(params.extra.x, uvec4(_e61.x.low, _e61.x.high, _e61.y.low, _e61.y.high), uvec4(_e61.z.low, _e61.z.high, 0u, 0u));
                    S5_Walk _e81 = w_1;
                    S5_Walk _e82 = enter_buf0_(_e81, _e80);
                    w_1 = _e82;
                    uint _e83 = k_1;
                    k_1 = (_e83 + 1u);
                }
            }
        }
    }
    S5_Walk _e88 = w_1;
    uint _e93 = b_route[(way + 3u)];
    uvec4 _e94 = result(_e88, _e93);
    b_results[i_2] = _e94;
    return;
}

)")};

inline Kernel places() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38}), 3};
}

inline Kernel walkCube() {
    return {joined(kMetal, {0, 41, 1, 4, 2, 5, 3, 6, 42, 10, 7, 8, 16, 18, 43, 12, 9, 13, 14, 15, 17, 19, 20, 21, 22, 23, 24, 25, 26, 11, 32, 33, 34, 44, 37, 38, 39, 45, 46, 47, 48, 49, 50, 51}),
            joined(kGlsl, {0, 39, 40, 41, 42, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 30, 31, 32, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55}), 4};
}

inline Kernel walkGeodesic() {
    return {joined(kMetal, {0, 41, 1, 4, 5, 2, 3, 6, 42, 9, 13, 14, 7, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 8, 11, 32, 33, 34, 52, 53, 54, 55, 56, 57, 58, 59, 44, 60, 61, 62, 63, 64, 65, 66, 67}),
            joined(kGlsl, {0, 56, 57, 58, 59, 60, 61, 62, 4, 5, 6, 7, 9, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 30, 31, 32, 43, 45, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77}), 7};
}

} // namespace nemi::compute::sphere_route
