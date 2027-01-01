// Made by tools/fledge/shaders.py from groups.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::groups {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Number {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct S2_Two {
    S1_Number x;
    S1_Number y;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};

)"),
NEMI_MSL_SOURCE(R"(struct S3_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1__Parts {
    S1_Number q;
    S1_Number r;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 ranges;
    uint4 others;
    uint4 aims;
    uint4 limits;
    uint4 quarter;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two two(S1_Number x, S1_Number y) {
    return S2_Two{x, y};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number of(uint low, uint high) {
    return S1_Number{low, high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two from(uint4 w) {
    return two(of(w.x, w.y), of(w.z, w.w));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number _number(uint low, uint high) {
    return S1_Number{low, high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number whole(int n) {
    return _number(uint(n) << 16, uint(n >> 16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three three(S1_Number x, S1_Number y, S1_Number z) {
    return S1_Three{x, y, z};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number zero() {
    return whole(0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three nothing() {
    return three(zero(), zero(), zero());
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool same(S1_Number a, S1_Number b) {
    return (a.low == b.low) && (a.high == b.high);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_sub(S1_Number a, S1_Number b) {
    return _number(a.low - b.low, (a.high - b.high) - select(uint(0), uint(1), a.low < b.low));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three number_op_sub(S1_Three a, S1_Three b) {
    return three(op_sub(a.x, b.x), op_sub(a.y, b.y), op_sub(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool _negative(S1_Number a) {
    return int(a.high) < 0;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool _zero(S1_Number a) {
    return (a.low | a.high) == 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_add(S1_Number a, S1_Number b) {
    uint low = a.low + b.low;
    return _number(low, (a.high + b.high) + select(uint(0), uint(1), low < a.low));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number _half(S1_Number a) {
    return _number((a.low >> 1) | (a.high << 31), a.high >> 1);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool _below(S1_Number a, S1_Number b) {
    if (a.high != b.high) {
        return a.high < b.high;
    }
    return a.low < b.low;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number _up16(S1_Number a) {
    return _number(a.low << 16, (a.high << 16) | (a.low >> 16));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Wide product_u32(uint a, uint b) {
    uint a0 = a & 65535u;
    uint a1 = a >> 16;
    uint b0 = b & 65535u;
    uint b1 = b >> 16;
    uint p00 = a0 * b0;
    uint p01 = a0 * b1;
    uint p10 = a1 * b0;
    uint middle = ((p00 >> 16) + (p01 & 65535u)) + (p10 & 65535u);
    return S3_Wide{(p00 & 65535u) | (middle << 16), (((a1 * b1) + (p01 >> 16)) + (p10 >> 16)) + (middle >> 16)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint _carry(uint sum, uint part) {
    return select(uint(0), uint(1), sum < part);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_mul(S1_Number a, S1_Number b) {
    S1_Number x = _size(a);
    S1_Number y = _size(b);
    S3_Wide p00 = product_u32(x.low, y.low);
    S3_Wide p01 = product_u32(x.low, y.high);
    S3_Wide p10 = product_u32(x.high, y.low);
    S3_Wide p11 = product_u32(x.high, y.high);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number dot3(S1_Three a, S1_Three b) {
    return op_add(op_add(op_mul(a.x, b.x), op_mul(a.y, b.y)), op_mul(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number length3(S1_Three a) {
    return root(dot3(a, a));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool op_less(S1_Number a, S1_Number b) {
    if (a.high != b.high) {
        return int(a.high) < int(b.high);
    }
    return a.low < b.low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three number_op_add(S1_Three a, S1_Three b) {
    return three(op_add(a.x, b.x), op_add(a.y, b.y), op_add(a.z, b.z));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three divided(S1_Three a, S1_Number n) {
    return three(op_div(a.x, n), op_div(a.y, n), op_div(a.z, n));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three number_op_mul(S1_Three a, S1_Number n) {
    return three(op_mul(a.x, n), op_mul(a.y, n), op_mul(a.z, n));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_zero(S1_Number a) {
    return (a.low | a.high) == 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three unit(S1_Three a) {
    S1_Number l = length3(a);
    if (is_zero(l)) {
        return nothing();
    }
    return divided(a, l);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void put_buf0(device uint4* items, uint at, S1_Three a) {
    items[at] = uint4(a.x.low, a.x.high, a.y.low, a.y.high);
    items[at + 1u] = uint4(a.z.low, a.z.high, 0u, 0u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three space_buf1(const device uint4* items, uint at) {
    uint4 a = items[at];
    return three(of(a.x, a.y), of(a.z, a.w), of(items[at + 1u].x, items[at + 1u].y));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* birds [[buffer(0)]], device uint4* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint n = params.info.x;
    if (i >= n) {
        return;
    }
    S2_Two ranges = from(params.ranges);
    S2_Two others = from(params.others);
    S2_Two aims = from(params.aims);
    S2_Two limits = from(params.limits);
    S1_Number one = whole(1);
    uint4 name = birds[9u * i];
    S1_Number me = of(name.x, name.y);
    S1_Three place = space_buf1(birds, (9u * i) + 1u);
    S1_Three apart = nothing();
    S1_Three speeds = nothing();
    S1_Three places = nothing();
    uint count = uint(0);
    for (int k = 0, k_end3 = int(n); k < k_end3; k++) {
        uint o = uint(k);
        S1_Number other = of(birds[9u * o].x, birds[9u * o].y);
        if (same(other, me)) {
            continue;
        }
        S1_Three there = space_buf1(birds, (9u * o) + 1u);
        S1_Three v = number_op_sub(place, there);
        S1_Number d = length3(v);
        if (op_less(ranges.x, d)) {
            continue;
        }
        count = count + 1u;
        speeds = number_op_add(speeds, space_buf1(birds, (9u * o) + 3u));
        places = number_op_add(places, there);
        if (op_less(d, ranges.y)) {
            S1_Number part = one;
            S1_Three way = three(one, zero(), zero());
            if (op_less(zero(), d)) {
                part = op_div(op_sub(ranges.y, d), ranges.y);
                way = divided(v, d);
            } else if (!op_less(other, me)) {
                way = three(op_neg(one), zero(), zero());
            }
            apart = number_op_add(apart, number_op_mul(way, part));
        }
    }
    S1_Three pull = number_op_add(number_op_add(number_op_mul(apart, others.x), number_op_mul(unit(number_op_sub(space_buf1(birds, (9u * i) + 5u), place)), aims.y)), number_op_mul(space_buf1(birds, (9u * i) + 7u), limits.x));
    if (count > 0u) {
        S1_Number all_ = whole(int(count));
        S1_Three turn = number_op_mul(number_op_mul(number_op_sub(divided(speeds, all_), space_buf1(birds, (9u * i) + 3u)), others.y), of(params.quarter.x, params.quarter.y));
        pull = number_op_add(pull, number_op_add(turn, number_op_mul(unit(number_op_sub(divided(places, all_), place)), aims.x)));
    }
    S1_Number l = length3(pull);
    if (op_less(limits.y, l)) {
        pull = number_op_mul(pull, op_div(limits.y, l));
    }
    put_buf0(out, 2u * i, pull);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_mul(S1_Number a, S1_Number b) {
    S1_Number x = _size(a);
    S1_Number y = _size(b);
    S3_Wide p00 = product_u32(x.low, y.low);
    S3_Wide p01 = product_u32(x.low, y.high);
    S3_Wide p10 = product_u32(x.high, y.low);
    S3_Wide p11 = product_u32(x.high, y.high);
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
    S1_Number half__var = op_add(out, _number(uint(32768), uint(0)));
    top = top + select(uint(0), uint(1), _below(half__var, out));
    return _number((half__var.low >> 16) | (half__var.high << 16), (half__var.high >> 16) | (top << 16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number size(S1_Number a) {
    if (op_less(a, whole(0))) {
        return op_neg(a);
    }
    return a;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number half_(S1_Number a) {
    S1_Number s = size(a);
    S1_Number h = of((s.low >> 1) | (s.high << 31), s.high >> 1);
    if (op_less(a, zero())) {
        return op_neg(h);
    }
    return h;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number sine_buf2(const device uint* table, uint angle) {
    uint t = angle & 65535u;
    uint quarter = t >> 14;
    uint a = t & 16383u;
    if ((quarter % 2u) == 1u) {
        a = 16384u - a;
    }
    uint step_ = a >> 4;
    uint part = a & 15u;
    uint v = table[step_];
    if (part != 0u) {
        v = v + ((((table[step_ + 1u] - v) * part) + 8u) >> 4);
    }
    S1_Number out = of(v, uint(0));
    if (quarter >= 2u) {
        return op_neg(out);
    }
    return out;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* people [[buffer(0)]], const device uint* table [[buffer(1)]], device uint4* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint4 what = people[9u * i];
    uint place = what.y;
    uint turn = people[(9u * i) + 1u].z;
    uint tilt = people[(9u * i) + 2u].x;
    S1_Number spacing = from(people[(9u * i) + 1u]).x;
    S1_Number right = zero();
    S1_Number back = zero();
    if (what.x == 2u) {
        uint row = uint(0);
        while (((row + 1u) * (row + 1u)) <= place) {
            row = row + 1u;
        }
        right = op_mul(spacing, whole(int(place - (row * row)) - int(row)));
        back = op_mul(spacing, whole(int(row)));
    } else {
        uint columns = what.z;
        if (what.x != 0u) {
            columns = uint(0);
            while ((columns * columns) < what.z) {
                columns = columns + 1u;
            }
            columns = max(columns, uint(1));
        }
        if (what.x == 3u) {
            spacing = op_add(spacing, spacing);
        }
        uint row = place / columns;
        uint in_row = min(columns, what.z - (row * columns));
        right = half_(op_mul(spacing, whole(int(2u * (place % columns)) - (int(in_row) - 1))));
        back = op_mul(spacing, whole(int(row)));
    }
    S1_Three way = space_buf1(people, (9u * i) + 3u);
    S1_Number l = length3(way);
    if (op_less(zero(), l)) {
        way = divided(way, l);
    } else {
        way = three(zero(), zero(), whole(1));
    }
    S1_Three ground = number_op_sub(number_op_add(space_buf1(people, (9u * i) + 5u), number_op_mul(three(op_neg(way.z), zero(), way.x), right)), number_op_mul(way, back));
    S1_Number sin_turn = sine_buf2(table, turn);
    S1_Number cos_turn = sine_buf2(table, turn + 16384u);
    S1_Number up = op_mul(back, sine_buf2(table, tilt));
    S1_Number along = op_mul(back, sine_buf2(table, tilt + 16384u));
    S1_Three leader = space_buf1(people, (9u * i) + 7u);
    S1_Number x = op_add(op_mul(right, cos_turn), op_mul(along, sin_turn));
    S1_Number z = op_sub(op_mul(along, cos_turn), op_mul(right, sin_turn));
    put_buf0(out, 6u * i, three(right, zero(), back));
    put_buf0(out, (6u * i) + 2u, ground);
    put_buf0(out, (6u * i) + 4u, number_op_add(leader, three(x, up, z)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint none() {
    return uint(4294967294u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint cell_buf0(const device uint* paths, uint first, uint count, uint t) {
    if (count == 0u) {
        return none();
    }
    return paths[first + min(t, count - 1u)];
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* paths [[buffer(0)]], const device uint4* pairs [[buffer(1)]], device uint4* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint4 pair = pairs[i];
    uint a = paths[pair.x];
    uint b = paths[pair.y];
    uint na = paths[pair.x + 1u] - a;
    uint nb = paths[pair.y + 1u] - b;
    uint end = max(na, nb);
    uint4 found = uint4(0u);
    for (int k = 0, k_end1 = int(end); k < k_end1; k++) {
        uint t = uint(k);
        uint xa = cell_buf0(paths, a, na, t);
        uint xb = cell_buf0(paths, b, nb, t);
        if ((xa == none()) || (xb == none())) {
            continue;
        }
        if (xa == xb) {
            found = uint4(1u, t, xa, 0u);
            break;
        }
        if ((t + 1u) < end) {
            uint ya = cell_buf0(paths, a, na, t + 1u);
            if ((xb == ya) && (xa == cell_buf0(paths, b, nb, t + 1u))) {
                found = uint4(2u, t, xa, ya);
                break;
            }
        }
    }
    out[i] = found;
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
struct S2_Two {
    S1_Number x;
    S1_Number y;
};
struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};
struct S3_Wide {
    uint low;
    uint high;
};
struct S1_Parts {
    S1_Number q;
    S1_Number r;
};
struct Params {
    uvec4 info;
    uvec4 ranges;
    uvec4 others;
    uvec4 aims;
    uvec4 limits;
    uvec4 quarter;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec4 b_birds[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uvec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number of(uint low, uint high) {
    return S1_Number(low, high);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two from(uvec4 w) {
    S1_Number _e3 = of(w.x, w.y);
    S1_Number _e6 = of(w.z, w.w);
    return S2_Two(_e3, _e6);
}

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
NEMI_COMPUTE_GLSL(R"(S1_Three three(S1_Number x, S1_Number y, S1_Number z) {
    return S1_Three(x, y, z);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number zero() {
    S1_Number _e1 = whole(0);
    return _e1;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three nothing() {
    S1_Number _e0 = zero();
    S1_Number _e1 = zero();
    S1_Number _e2 = zero();
    S1_Three _e3 = three(_e0, _e1, _e2);
    return _e3;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_sub(S1_Number a, S1_Number b) {
    S1_Number _e15 = _number((a.low - b.low), ((a.high - b.high) - ((a.low < b.low) ? 1u : 0u)));
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three number_op_sub(S1_Three a_1, S1_Three b_1) {
    S1_Number _e4 = op_sub(a_1.x, b_1.x);
    S1_Number _e7 = op_sub(a_1.y, b_1.y);
    S1_Number _e10 = op_sub(a_1.z, b_1.z);
    S1_Three _e11 = three(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _negative(S1_Number a_2) {
    return (int(a_2.high) < 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _zero(S1_Number a_3) {
    return ((a_3.low | a_3.high) == 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_add(S1_Number a_4, S1_Number b_2) {
    uint low_2 = (a_4.low + b_2.low);
    S1_Number _e14 = _number(low_2, ((a_4.high + b_2.high) + ((low_2 < a_4.low) ? 1u : 0u)));
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _half(S1_Number a_5) {
    S1_Number _e11 = _number(((a_5.low >> 1u) | (a_5.high << 31u)), (a_5.high >> 1u));
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _below(S1_Number a_6, S1_Number b_3) {
    if ((a_6.high != b_3.high)) {
        return (a_6.high < b_3.high);
    }
    return (a_6.low < b_3.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _square_root(S1_Number n_1) {
    S1_Number left = S1_Number(0u, 0u);
    S1_Number r = S1_Number(0u, 0u);
    S1_Number bit = S1_Number(0u, 0u);
    int i = 0;
    left = n_1;
    S1_Number _e4 = _number(0u, 0u);
    r = _e4;
    S1_Number _e8 = _number(0u, 1073741824u);
    bit = _e8;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e32 = i;
            i = (_e32 + 1);
        }
        loop_init = false;
        int _e13 = i;
        if ((_e13 < 32)) {
        } else {
            break;
        }
        {
            S1_Number _e15 = r;
            S1_Number _e16 = bit;
            S1_Number _e17 = op_add(_e15, _e16);
            S1_Number _e18 = r;
            S1_Number _e19 = _half(_e18);
            r = _e19;
            S1_Number _e20 = left;
            bool _e21 = _below(_e20, _e17);
            if (!(_e21)) {
                S1_Number _e23 = left;
                S1_Number _e24 = op_sub(_e23, _e17);
                left = _e24;
                S1_Number _e25 = r;
                S1_Number _e26 = bit;
                S1_Number _e27 = op_add(_e25, _e26);
                r = _e27;
            }
            S1_Number _e28 = bit;
            S1_Number _e29 = _half(_e28);
            S1_Number _e30 = _half(_e29);
            bit = _e30;
        }
    }
    S1_Number _e34 = r;
    return _e34;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _up16_(S1_Number a_7) {
    S1_Number _e11 = _number((a_7.low << 16u), ((a_7.high << 16u) | (a_7.low >> 16u)));
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number root(S1_Number a_8) {
    bool local_2 = false;
    bool _e1 = _negative(a_8);
    if (!(_e1)) {
        bool _e5 = _zero(a_8);
        local_2 = _e5;
    } else {
        local_2 = true;
    }
    bool _e7 = local_2;
    if (_e7) {
        S1_Number _e10 = _number(0u, 0u);
        return _e10;
    }
    if ((a_8.high < 32768u)) {
        S1_Number _e14 = _up16_(a_8);
        S1_Number _e15 = _square_root(_e14);
        return _e15;
    }
    S1_Number _e16 = _square_root(a_8);
    S1_Number _e27 = _number((_e16.low << 8u), ((_e16.high << 8u) | (_e16.low >> 24u)));
    return _e27;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_neg(S1_Number a_9) {
    S1_Number _e3 = _number(0u, 0u);
    S1_Number _e4 = op_sub(_e3, a_9);
    return _e4;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _size(S1_Number a_10) {
    bool _e1 = _negative(a_10);
    if (_e1) {
        S1_Number _e2 = op_neg(a_10);
        return _e2;
    }
    return a_10;
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide product_u32_(uint a_11, uint b_4) {
    uint a0_ = (a_11 & 65535u);
    uint a1_ = (a_11 >> 16u);
    uint b0_ = (b_4 & 65535u);
    uint b1_ = (b_4 >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S3_Wide(((p00_ & 65535u) | (middle << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint _carry(uint sum, uint part_1) {
    return ((sum < part_1) ? 1u : 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_mul(S1_Number a_12, S1_Number b_5) {
    uint r1_ = 0u;
    S1_Number out_ = S1_Number(0u, 0u);
    uint top = 0u;
    S1_Number _e2 = _size(a_12);
    S1_Number _e3 = _size(b_5);
    S3_Wide _e6 = product_u32_(_e2.low, _e3.low);
    S3_Wide _e9 = product_u32_(_e2.low, _e3.high);
    S3_Wide _e12 = product_u32_(_e2.high, _e3.low);
    S3_Wide _e15 = product_u32_(_e2.high, _e3.high);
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
    bool _e39 = _negative(a_12);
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
NEMI_COMPUTE_GLSL(R"(S1_Number length3_(S1_Three a_13) {
    S1_Number _e3 = op_mul(a_13.x, a_13.x);
    S1_Number _e6 = op_mul(a_13.y, a_13.y);
    S1_Number _e7 = op_add(_e3, _e6);
    S1_Number _e10 = op_mul(a_13.z, a_13.z);
    S1_Number _e11 = op_add(_e7, _e10);
    S1_Number _e12 = root(_e11);
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Number a_14, S1_Number b_6) {
    if ((a_14.high != b_6.high)) {
        return (int(a_14.high) < int(b_6.high));
    }
    return (a_14.low < b_6.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three number_op_add(S1_Three a_15, S1_Three b_7) {
    S1_Number _e4 = op_add(a_15.x, b_7.x);
    S1_Number _e7 = op_add(a_15.y, b_7.y);
    S1_Number _e10 = op_add(a_15.z, b_7.z);
    S1_Three _e11 = three(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Parts _divide(S1_Number n_2, S1_Number d) {
    S1_Number q = S1_Number(0u, 0u);
    S1_Number r_1 = S1_Number(0u, 0u);
    int i_1 = 0;
    uint bit_1 = 0u;
    S1_Number _e4 = _number(0u, 0u);
    q = _e4;
    S1_Number _e8 = _number(0u, 0u);
    r_1 = _e8;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e82 = i_1;
            i_1 = (_e82 + 1);
        }
        loop_init_1 = false;
        int _e13 = i_1;
        if ((_e13 < 64)) {
        } else {
            break;
        }
        {
            int _e15 = i_1;
            int b_10 = (63 - _e15);
            bit_1 = 0u;
            if ((b_10 >= 32)) {
                bit_1 = ((n_2.high >> uint(uint((b_10 - 32)))) & 1u);
            } else {
                bit_1 = ((n_2.low >> uint(uint(b_10))) & 1u);
            }
            uint _e37 = r_1.low;
            uint _e40 = bit_1;
            uint _e43 = r_1.high;
            uint _e47 = r_1.low;
            S1_Number _e51 = _number(((_e37 << 1u) | _e40), ((_e43 << 1u) | (_e47 >> 31u)));
            r_1 = _e51;
            S1_Number _e52 = r_1;
            bool _e53 = _below(_e52, d);
            if (!(_e53)) {
                S1_Number _e55 = r_1;
                S1_Number _e56 = op_sub(_e55, d);
                r_1 = _e56;
                if ((b_10 >= 32)) {
                    uint _e60 = q.low;
                    uint _e62 = q.high;
                    S1_Number _e70 = _number(_e60, (_e62 | (1u << uint(uint((b_10 - 32))))));
                    q = _e70;
                } else {
                    uint _e72 = q.low;
                    uint _e79 = q.high;
                    S1_Number _e80 = _number((_e72 | (1u << uint(uint(b_10)))), _e79);
                    q = _e80;
                }
            }
        }
    }
    S1_Number _e84 = q;
    S1_Number _e85 = r_1;
    return S1_Parts(_e84, _e85);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Parts _divide_signed(S1_Number a_16, S1_Number b_8) {
    S1_Number q_1 = S1_Number(0u, 0u);
    S1_Number r_2 = S1_Number(0u, 0u);
    S1_Number _e2 = _size(a_16);
    S1_Number _e3 = _size(b_8);
    S1_Parts _e4 = _divide(_e2, _e3);
    q_1 = _e4.q;
    r_2 = _e4.r;
    bool _e9 = _negative(a_16);
    bool _e10 = _negative(b_8);
    if ((_e9 != _e10)) {
        S1_Number _e12 = q_1;
        S1_Number _e13 = op_neg(_e12);
        q_1 = _e13;
    }
    bool _e14 = _negative(a_16);
    if (_e14) {
        S1_Number _e15 = r_2;
        S1_Number _e16 = op_neg(_e15);
        r_2 = _e16;
    }
    S1_Number _e17 = q_1;
    S1_Number _e18 = r_2;
    return S1_Parts(_e17, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_div(S1_Number a_17, S1_Number b_9) {
    bool _e2 = _zero(b_9);
    if (_e2) {
        bool _e3 = _negative(a_17);
        if (_e3) {
            S1_Number _e6 = _number(0u, 2147483648u);
            return _e6;
        }
        S1_Number _e9 = _number(4294967295u, 2147483647u);
        return _e9;
    }
    S1_Parts _e10 = _divide_signed(a_17, b_9);
    S1_Number _e12 = _up16_(_e10.r);
    S1_Parts _e13 = _divide_signed(_e12, b_9);
    S1_Number _e15 = _up16_(_e10.q);
    S1_Number _e17 = op_add(_e15, _e13.q);
    return _e17;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three divided(S1_Three a_18, S1_Number n_3) {
    S1_Number _e3 = op_div(a_18.x, n_3);
    S1_Number _e5 = op_div(a_18.y, n_3);
    S1_Number _e7 = op_div(a_18.z, n_3);
    S1_Three _e8 = three(_e3, _e5, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three number_op_mul(S1_Three a_19, S1_Number n_4) {
    S1_Number _e3 = op_mul(a_19.x, n_4);
    S1_Number _e5 = op_mul(a_19.y, n_4);
    S1_Number _e7 = op_mul(a_19.z, n_4);
    S1_Three _e8 = three(_e3, _e5, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three unit(S1_Three a_20) {
    S1_Number _e1 = length3_(a_20);
    if (((_e1.low | _e1.high) == 0u)) {
        S1_Three _e7 = nothing();
        return _e7;
    }
    S1_Three _e8 = divided(a_20, _e1);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put_buf0_(uint at, S1_Three a_21) {
    b_out[at] = uvec4(a_21.x.low, a_21.x.high, a_21.y.low, a_21.y.high);
    b_out[(at + 1u)] = uvec4(a_21.z.low, a_21.z.high, 0u, 0u);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three space_buf1_(uint at_1) {
    uvec4 a_26 = b_birds[at_1];
    S1_Number _e6 = of(a_26.x, a_26.y);
    S1_Number _e9 = of(a_26.z, a_26.w);
    uint _e15 = b_birds[(at_1 + 1u)].x;
    uint _e21 = b_birds[(at_1 + 1u)].y;
    S1_Number _e22 = of(_e15, _e21);
    S1_Three _e23 = three(_e6, _e9, _e22);
    return _e23;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    S1_Three apart = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    S1_Three speeds = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    S1_Three places = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    uint count = 0u;
    int k = 0;
    S1_Number part = S1_Number(0u, 0u);
    S1_Three way = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    S1_Three pull = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    Params params = b_params;
    uint i_2 = id.x;
    uint n_5 = params.info.x;
    if ((i_2 >= n_5)) {
        return;
    }
    S2_Two _e8 = from(params.ranges);
    S2_Two _e10 = from(params.others);
    S2_Two _e12 = from(params.aims);
    S2_Two _e14 = from(params.limits);
    S1_Number _e16 = whole(1);
    uvec4 name = b_birds[(9u * i_2)];
    S1_Number _e24 = of(name.x, name.y);
    S1_Three _e29 = space_buf1_(((9u * i_2) + 1u));
    S1_Three _e30 = nothing();
    apart = _e30;
    S1_Three _e32 = nothing();
    speeds = _e32;
    S1_Three _e34 = nothing();
    places = _e34;
    int k_end8_ = int(n_5);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e112 = k;
            k = (_e112 + 1);
        }
        loop_init_2 = false;
        int _e41 = k;
        if ((_e41 < k_end8_)) {
        } else {
            break;
        }
        {
            int _e43 = k;
            uint o = uint(_e43);
            uint _e50 = b_birds[(9u * o)].x;
            uint _e56 = b_birds[(9u * o)].y;
            S1_Number _e57 = of(_e50, _e56);
            if (((_e57.low == _e24.low) && (_e57.high == _e24.high))) {
                continue;
            }
            S1_Three _e69 = space_buf1_(((9u * o) + 1u));
            S1_Three _e70 = number_op_sub(_e29, _e69);
            S1_Number _e71 = length3_(_e70);
            bool _e73 = op_less(_e8.x, _e71);
            if (_e73) {
                continue;
            }
            uint _e74 = count;
            count = (_e74 + 1u);
            S1_Three _e77 = speeds;
            S1_Three _e82 = space_buf1_(((9u * o) + 3u));
            S1_Three _e83 = number_op_add(_e77, _e82);
            speeds = _e83;
            S1_Three _e84 = places;
            S1_Three _e85 = number_op_add(_e84, _e69);
            places = _e85;
            bool _e87 = op_less(_e71, _e8.y);
            if (_e87) {
                part = _e16;
                S1_Number _e89 = zero();
                S1_Number _e90 = zero();
                S1_Three _e91 = three(_e16, _e89, _e90);
                way = _e91;
                S1_Number _e93 = zero();
                bool _e94 = op_less(_e93, _e71);
                if (_e94) {
                    S1_Number _e96 = op_sub(_e8.y, _e71);
                    S1_Number _e98 = op_div(_e96, _e8.y);
                    part = _e98;
                    S1_Three _e99 = divided(_e70, _e71);
                    way = _e99;
                } else {
                    bool _e100 = op_less(_e57, _e24);
                    if (!(_e100)) {
                        S1_Number _e102 = op_neg(_e16);
                        S1_Number _e103 = zero();
                        S1_Number _e104 = zero();
                        S1_Three _e105 = three(_e102, _e103, _e104);
                        way = _e105;
                    }
                }
                S1_Three _e106 = apart;
                S1_Three _e107 = way;
                S1_Number _e108 = part;
                S1_Three _e109 = number_op_mul(_e107, _e108);
                S1_Three _e110 = number_op_add(_e106, _e109);
                apart = _e110;
            }
        }
    }
    S1_Three _e114 = apart;
    S1_Three _e116 = number_op_mul(_e114, _e10.x);
    S1_Three _e121 = space_buf1_(((9u * i_2) + 5u));
    S1_Three _e122 = number_op_sub(_e121, _e29);
    S1_Three _e123 = unit(_e122);
    S1_Three _e125 = number_op_mul(_e123, _e12.y);
    S1_Three _e126 = number_op_add(_e116, _e125);
    S1_Three _e131 = space_buf1_(((9u * i_2) + 7u));
    S1_Three _e133 = number_op_mul(_e131, _e14.x);
    S1_Three _e134 = number_op_add(_e126, _e133);
    pull = _e134;
    uint _e136 = count;
    if ((_e136 > 0u)) {
        uint _e139 = count;
        S1_Number _e141 = whole(int(_e139));
        S1_Three _e142 = speeds;
        S1_Three _e143 = divided(_e142, _e141);
        S1_Three _e148 = space_buf1_(((9u * i_2) + 3u));
        S1_Three _e149 = number_op_sub(_e143, _e148);
        S1_Three _e151 = number_op_mul(_e149, _e10.y);
        S1_Number _e156 = of(params.quarter.x, params.quarter.y);
        S1_Three _e157 = number_op_mul(_e151, _e156);
        S1_Three _e158 = pull;
        S1_Three _e159 = places;
        S1_Three _e160 = divided(_e159, _e141);
        S1_Three _e161 = number_op_sub(_e160, _e29);
        S1_Three _e162 = unit(_e161);
        S1_Three _e164 = number_op_mul(_e162, _e12.x);
        S1_Three _e165 = number_op_add(_e157, _e164);
        S1_Three _e166 = number_op_add(_e158, _e165);
        pull = _e166;
    }
    S1_Three _e167 = pull;
    S1_Number _e168 = length3_(_e167);
    bool _e170 = op_less(_e14.y, _e168);
    if (_e170) {
        S1_Three _e171 = pull;
        S1_Number _e173 = op_div(_e14.y, _e168);
        S1_Three _e174 = number_op_mul(_e171, _e173);
        pull = _e174;
    }
    S1_Three _e177 = pull;
    put_buf0_((2u * i_2), _e177);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Number {
    uint low;
    uint high;
};
struct S2_Two {
    S1_Number x;
    S1_Number y;
};
struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};
struct S3_Wide {
    uint low;
    uint high;
};
struct S1_Parts {
    S1_Number q;
    S1_Number r;
};
struct Params {
    uvec4 info;
    uvec4 ranges;
    uvec4 others;
    uvec4 aims;
    uvec4 limits;
    uvec4 quarter;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec4 b_people[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_table[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uvec4 b_out[]; };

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
NEMI_COMPUTE_GLSL(R"(S1_Number half_(S1_Number a_23) {
    S1_Number _e1 = size(a_23);
    S1_Number _e12 = of(((_e1.low >> 1u) | (_e1.high << 31u)), (_e1.high >> 1u));
    S1_Number _e13 = zero();
    bool _e14 = op_less(a_23, _e13);
    if (_e14) {
        S1_Number _e15 = op_neg(_e12);
        return _e15;
    }
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put_buf0_res(uint at_2, S1_Three a_24) {
    b_out[at_2] = uvec4(a_24.x.low, a_24.x.high, a_24.y.low, a_24.y.high);
    b_out[(at_2 + 1u)] = uvec4(a_24.z.low, a_24.z.high, 0u, 0u);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three space_buf1_res(uint at_3) {
    uvec4 a_26 = b_people[at_3];
    S1_Number _e6 = of(a_26.x, a_26.y);
    S1_Number _e9 = of(a_26.z, a_26.w);
    uint _e15 = b_people[(at_3 + 1u)].x;
    uint _e21 = b_people[(at_3 + 1u)].y;
    S1_Number _e22 = of(_e15, _e21);
    S1_Three _e23 = three(_e6, _e9, _e22);
    return _e23;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number sine_buf2_(uint angle) {
    uint a_25 = 0u;
    uint v = 0u;
    uint t_1 = (angle & 65535u);
    uint quarter = (t_1 >> 14u);
    a_25 = (t_1 & 16383u);
    if (((quarter - 2u * (quarter / 2u)) == 1u)) {
        uint _e13 = a_25;
        a_25 = (16384u - _e13);
    }
    uint _e15 = a_25;
    uint step_ = (_e15 >> 4u);
    uint _e18 = a_25;
    uint part_2 = (_e18 & 15u);
    uint _e23 = b_table[step_];
    v = _e23;
    if ((part_2 != 0u)) {
        uint _e27 = v;
        uint _e32 = b_table[(step_ + 1u)];
        uint _e33 = v;
        v = (_e27 + ((((_e32 - _e33) * part_2) + 8u) >> 4u));
    }
    uint _e41 = v;
    S1_Number _e43 = of(_e41, 0u);
    if ((quarter >= 2u)) {
        S1_Number _e46 = op_neg(_e43);
        return _e46;
    }
    return _e43;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    S1_Number spacing = S1_Number(0u, 0u);
    S1_Number right = S1_Number(0u, 0u);
    S1_Number back = S1_Number(0u, 0u);
    uint row = 0u;
    uint columns = 0u;
    uint row_1 = 0u;
    S1_Three way_1 = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    uint i_2 = id_1.x;
    uint _e5 = b_params.info.x;
    if ((i_2 >= _e5)) {
        return;
    }
    uvec4 what = b_people[(9u * i_2)];
    uint place = what.y;
    uint turn = b_people[((9u * i_2) + 1u)].z;
    uint tilt = b_people[((9u * i_2) + 2u)].x;
    uvec4 _e35 = b_people[((9u * i_2) + 1u)];
    S2_Two _e36 = from(_e35);
    spacing = _e36.x;
    S1_Number _e39 = zero();
    right = _e39;
    S1_Number _e41 = zero();
    back = _e41;
    if ((what.x == 2u)) {
        while(true) {
            uint _e48 = row;
            uint _e51 = row;
            if ((((_e48 + 1u) * (_e51 + 1u)) <= place)) {
            } else {
                break;
            }
            {
                uint _e56 = row;
                row = (_e56 + 1u);
            }
        }
        S1_Number _e59 = spacing;
        uint _e60 = row;
        uint _e61 = row;
        uint _e65 = row;
        S1_Number _e68 = whole((int((place - (_e60 * _e61))) - int(_e65)));
        S1_Number _e69 = op_mul(_e59, _e68);
        right = _e69;
        S1_Number _e70 = spacing;
        uint _e71 = row;
        S1_Number _e73 = whole(int(_e71));
        S1_Number _e74 = op_mul(_e70, _e73);
        back = _e74;
    } else {
        columns = what.z;
        if ((what.x != 0u)) {
            columns = 0u;
            while(true) {
                uint _e81 = columns;
                uint _e82 = columns;
                if (((_e81 * _e82) < what.z)) {
                } else {
                    break;
                }
                {
                    uint _e86 = columns;
                    columns = (_e86 + 1u);
                }
            }
            uint _e89 = columns;
            columns = max(_e89, 1u);
        }
        if ((what.x == 3u)) {
            S1_Number _e95 = spacing;
            S1_Number _e96 = spacing;
            S1_Number _e97 = op_add(_e95, _e96);
            spacing = _e97;
        }
        uint _e98 = columns;
        row_1 = (place / _e98);
        uint _e101 = columns;
        uint _e103 = row_1;
        uint _e104 = columns;
        uint in_row = min(_e101, (what.z - (_e103 * _e104)));
        S1_Number _e108 = spacing;
        uint _e110 = columns;
        S1_Number _e118 = whole((int((2u * (place - _e110 * (place / _e110)))) - (int(in_row) - 1)));
        S1_Number _e119 = op_mul(_e108, _e118);
        S1_Number _e120 = half_(_e119);
        right = _e120;
        S1_Number _e121 = spacing;
        uint _e122 = row_1;
        S1_Number _e124 = whole(int(_e122));
        S1_Number _e125 = op_mul(_e121, _e124);
        back = _e125;
    }
    S1_Three _e130 = space_buf1_res(((9u * i_2) + 3u));
    way_1 = _e130;
    S1_Three _e132 = way_1;
    S1_Number _e133 = length3_(_e132);
    S1_Number _e134 = zero();
    bool _e135 = op_less(_e134, _e133);
    if (_e135) {
        S1_Three _e136 = way_1;
        S1_Three _e137 = divided(_e136, _e133);
        way_1 = _e137;
    } else {
        S1_Number _e138 = zero();
        S1_Number _e139 = zero();
        S1_Number _e141 = whole(1);
        S1_Three _e142 = three(_e138, _e139, _e141);
        way_1 = _e142;
    }
    S1_Three _e147 = space_buf1_res(((9u * i_2) + 5u));
    S1_Number _e149 = way_1.z;
    S1_Number _e150 = op_neg(_e149);
    S1_Number _e151 = zero();
    S1_Number _e153 = way_1.x;
    S1_Three _e154 = three(_e150, _e151, _e153);
    S1_Number _e155 = right;
    S1_Three _e156 = number_op_mul(_e154, _e155);
    S1_Three _e157 = number_op_add(_e147, _e156);
    S1_Three _e158 = way_1;
    S1_Number _e159 = back;
    S1_Three _e160 = number_op_mul(_e158, _e159);
    S1_Three _e161 = number_op_sub(_e157, _e160);
    S1_Number _e162 = sine_buf2_(turn);
    S1_Number _e165 = sine_buf2_((turn + 16384u));
    S1_Number _e166 = back;
    S1_Number _e167 = sine_buf2_(tilt);
    S1_Number _e168 = op_mul(_e166, _e167);
    S1_Number _e169 = back;
    S1_Number _e172 = sine_buf2_((tilt + 16384u));
    S1_Number _e173 = op_mul(_e169, _e172);
    S1_Three _e178 = space_buf1_res(((9u * i_2) + 7u));
    S1_Number _e179 = right;
    S1_Number _e180 = op_mul(_e179, _e165);
    S1_Number _e181 = op_mul(_e173, _e162);
    S1_Number _e182 = op_add(_e180, _e181);
    S1_Number _e183 = op_mul(_e173, _e165);
    S1_Number _e184 = right;
    S1_Number _e185 = op_mul(_e184, _e162);
    S1_Number _e186 = op_sub(_e183, _e185);
    S1_Number _e189 = right;
    S1_Number _e190 = zero();
    S1_Number _e191 = back;
    S1_Three _e192 = three(_e189, _e190, _e191);
    put_buf0_res((6u * i_2), _e192);
    put_buf0_res(((6u * i_2) + 2u), _e161);
    S1_Three _e201 = three(_e182, _e168, _e186);
    S1_Three _e202 = number_op_add(_e178, _e201);
    put_buf0_res(((6u * i_2) + 4u), _e202);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    uvec4 ranges;
    uvec4 others;
    uvec4 aims;
    uvec4 limits;
    uvec4 quarter;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_paths[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec4 b_pairs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(uint none() {
    return 4294967294u;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint cell_buf0_(uint first, uint count_1, uint t) {
    if ((count_1 == 0u)) {
        uint _e5 = none();
        return _e5;
    }
    uint _e12 = b_paths[(first + min(t, (count_1 - 1u)))];
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    uvec4 found = uvec4(0u);
    int k_1 = 0;
    bool local = false;
    bool local_1 = false;
    uint i_2 = id_2.x;
    uint _e5 = b_params.info.x;
    if ((i_2 >= _e5)) {
        return;
    }
    uvec4 pair = b_pairs[i_2];
    uint a_26 = b_paths[pair.x];
    uint b_11 = b_paths[pair.y];
    uint _e23 = b_paths[(pair.x + 1u)];
    uint na = (_e23 - a_26);
    uint _e30 = b_paths[(pair.y + 1u)];
    uint nb = (_e30 - b_11);
    uint end = max(na, nb);
    int k_end11_ = int(end);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e76 = k_1;
            k_1 = (_e76 + 1);
        }
        loop_init_2 = false;
        int _e39 = k_1;
        if ((_e39 < k_end11_)) {
        } else {
            break;
        }
        {
            int _e41 = k_1;
            uint t_1 = uint(_e41);
            uint _e43 = cell_buf0_(a_26, na, t_1);
            uint _e44 = cell_buf0_(b_11, nb, t_1);
            uint _e45 = none();
            if (!((_e43 == _e45))) {
                uint _e50 = none();
                local = (_e44 == _e50);
            } else {
                local = true;
            }
            bool _e53 = local;
            if (_e53) {
                continue;
            }
            if ((_e43 == _e44)) {
                found = uvec4(1u, t_1, _e43, 0u);
                break;
            }
            if (((t_1 + 1u) < end)) {
                uint _e63 = cell_buf0_(a_26, na, (t_1 + 1u));
                if ((_e44 == _e63)) {
                    uint _e69 = cell_buf0_(b_11, nb, (t_1 + 1u));
                    local_1 = (_e43 == _e69);
                } else {
                    local_1 = false;
                }
                bool _e72 = local_1;
                if (_e72) {
                    found = uvec4(2u, t_1, _e43, _e63);
                    break;
                }
            }
        }
    }
    uvec4 _e80 = found;
    b_out[i_2] = _e80;
    return;
}

)")};

inline Kernel flock() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37}), 2};
}

inline Kernel slots() {
    return {joined(kMetal, {0, 1, 2, 4, 3, 5, 6, 7, 8, 9, 10, 11, 13, 18, 16, 26, 27, 28, 29, 19, 20, 22, 45, 33, 46, 47, 12, 21, 23, 24, 25, 31, 32, 35, 36, 37, 38, 17, 34, 39, 42, 43, 48, 49}),
            joined(kGlsl, {0, 38, 39, 40, 3, 4, 5, 6, 7, 8, 9, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 41, 42, 43, 44, 45, 46}), 3};
}

inline Kernel conflicts() {
    return {joined(kMetal, {0, 6, 50, 51, 52}),
            joined(kGlsl, {0, 47, 48, 40, 3, 49, 50, 51}), 3};
}

} // namespace nemi::compute::groups
