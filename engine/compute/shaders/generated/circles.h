// Made by tools/fledge/shaders.py from circles.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::circles {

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
NEMI_MSL_SOURCE(R"(struct Touch {
    bool found;
    S2_Two way;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 skin;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number of(uint low, uint high) {
    return S1_Number{low, high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint none() {
    return uint(4294967295u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two two(S1_Number x, S1_Number y) {
    return S2_Two{x, y};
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number zero() {
    return whole(0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_sub(S1_Number a, S1_Number b) {
    return _number(a.low - b.low, (a.high - b.high) - select(uint(0), uint(1), a.low < b.low));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two plane_op_sub(S2_Two a, S2_Two b) {
    return two(op_sub(a.x, b.x), op_sub(a.y, b.y));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two from(uint4 w) {
    return two(of(w.x, w.y), of(w.z, w.w));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number dot2(S2_Two a, S2_Two b) {
    return op_add(op_mul(a.x, b.x), op_mul(a.y, b.y));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number length2(S2_Two a) {
    return root(dot2(a, a));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool op_less(S1_Number a, S1_Number b) {
    if (a.high != b.high) {
        return int(a.high) < int(b.high);
    }
    return a.low < b.low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number size(S1_Number a) {
    if (op_less(a, whole(0))) {
        return op_neg(a);
    }
    return a;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two plane_op_mul(S2_Two a, S1_Number n) {
    return two(op_mul(a.x, n), op_mul(a.y, n));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two turned(S2_Two a) {
    return two(op_neg(a.y), a.x);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two plane_op_add(S2_Two a, S2_Two b) {
    return two(op_add(a.x, b.x), op_add(a.y, b.y));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Touch touch(S2_Two u, S1_Number d, S1_Number k, bool other) {
    if (!op_less(size(k), d)) {
        return Touch{false, u};
    }
    S1_Number c = op_div(k, d);
    S1_Number s = root(op_sub(whole(1), op_mul(c, c)));
    S2_Two a = plane_op_mul(u, c);
    S2_Two b = plane_op_mul(turned(u), s);
    if (other) {
        return Touch{true, plane_op_sub(a, b)};
    }
    return Touch{true, plane_op_add(a, b)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two plane_op_div(S2_Two a, S1_Number n) {
    return two(op_div(a.x, n), op_div(a.y, n));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_zero(S1_Number a) {
    return (a.low | a.high) == 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number shifted(S1_Number a, uint bits) {
    if (bits == 0u) {
        return a;
    }
    return of((a.low >> bits) | (a.high << (32u - bits)), uint(int(a.high) >> int(bits)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int small_angle(int k) {
    int4 four = int4(134217728, 79233351, 41864727, 21251189);
    if (k >= 16) {
        four = int4(2608, 1304, 652, 326);
        if (k >= 28) {
            four = int4(1, 0, 0, 0);
        } else if (k >= 24) {
            four = int4(10, 5, 3, 1);
        } else if (k >= 20) {
            four = int4(163, 81, 41, 20);
        }
    } else if (k >= 12) {
        four = int4(41722, 20861, 10430, 5215);
    } else if (k >= 8) {
        four = int4(667541, 333772, 166886, 83443);
    } else if (k >= 4) {
        four = int4(10666833, 5338616, 2669960, 1335061);
    }
    return four[k % 4];
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int angle_of(S2_Two a) {
    S1_Number x = a.x;
    S1_Number y = a.y;
    if (is_zero(x) && is_zero(y)) {
        return 0;
    }
    int angle = 0;
    if (op_less(x, zero())) {
        S1_Number t = x;
        if (op_less(y, zero())) {
            x = op_neg(y);
            y = t;
            angle = -268435456;
        } else {
            x = y;
            y = op_neg(t);
            angle = 268435456;
        }
    }
    for (int g = 0, g_end3 = 64; g < g_end3; g++) {
        if ((size(x).high < 512u) && (size(y).high < 512u)) {
            break;
        }
        x = shifted(x, uint(1));
        y = shifted(y, uint(1));
    }
    for (int g = 0, g_end4 = 64; g < g_end4; g++) {
        if ((size(x).high >= 256u) || (size(y).high >= 256u)) {
            break;
        }
        x = op_add(x, x);
        y = op_add(y, y);
    }
    for (int k = 0, k_end5 = 31; k < k_end5; k++) {
        S1_Number dx = shifted(x, uint(k));
        S1_Number dy = shifted(y, uint(k));
        if (op_less(zero(), y)) {
            x = op_add(x, dy);
            y = op_sub(y, dx);
            angle += small_angle(k);
        } else if (op_less(y, zero())) {
            x = op_sub(x, dy);
            y = op_add(y, dx);
            angle -= small_angle(k);
        } else {
            break;
        }
    }
    int turns = (angle + 8192) >> 14;
    if (turns <= (-32768)) {
        return turns + 65536;
    }
    if (turns > 32768) {
        return turns - 65536;
    }
    return turns;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 _words(S2_Two a) {
    return uint4(a.x.low, a.x.high, a.y.low, a.y.high);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two center_buf0(const device uint4* input, uint c) {
    return from(input[2u * c]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number radius_buf1(const device uint4* input, uint c) {
    return of(input[(2u * c) + 1u].x, input[(2u * c) + 1u].y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool inside_buf2(const device uint4* input, uint circles, S2_Two p, S1_Number skin) {
    for (int c = 0, c_end6 = int(circles); c < c_end6; c++) {
        S1_Number r = op_sub(radius_buf1(input, uint(c)), skin);
        S2_Two d = plane_op_sub(p, center_buf0(input, uint(c)));
        if (op_less(zero(), r) && op_less(dot2(d, d), op_mul(r, r))) {
            return true;
        }
    }
    return false;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* input [[buffer(0)]], device uint4* nodes [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.z) {
        return;
    }
    uint n = params.info.x;
    S1_Number skin = of(params.skin.x, params.skin.y);
    uint of_pairs = (4u * n) * (n - 1u);
    uint free = of_pairs + ((2u * n) * params.info.y);
    uint circle = none();
    S2_Two way = two(zero(), zero());
    if (i < of_pairs) {
        uint line = i / 2u;
        bool second = (i % 2u) == 1u;
        uint k = line % 4u;
        uint a = uint(0);
        uint rest = line / 4u;
        while (rest >= ((n - 1u) - a)) {
            rest = rest - ((n - 1u) - a);
            a = a + 1u;
        }
        uint b = (a + 1u) + rest;
        S2_Two v = plane_op_sub(center_buf0(input, b), center_buf0(input, a));
        S1_Number d = length2(v);
        if (op_less(zero(), d)) {
            bool across = k >= 2u;
            S1_Number ra = radius_buf1(input, a);
            S1_Number rb = radius_buf1(input, b);
            S1_Number r = op_sub(ra, rb);
            if (across) {
                r = op_add(ra, rb);
            }
            Touch t = touch(plane_op_div(v, d), d, r, (k % 2u) == 1u);
            if (t.found) {
                circle = select(a, b, second);
                way = t.way;
                if (second && across) {
                    way = plane_op_sub(two(zero(), zero()), way);
                }
            }
        }
    } else if (i < free) {
        uint t = i - of_pairs;
        uint c = (t / 2u) % n;
        S2_Two v = plane_op_sub(from(input[(2u * n) + t / 2u / n]), center_buf0(input, c));
        S1_Number d = length2(v);
        if (op_less(zero(), d)) {
            Touch found = touch(plane_op_div(v, d), d, radius_buf1(input, c), (t % 2u) == 1u);
            if (found.found) {
                circle = c;
                way = found.way;
            }
        }
    }
    S2_Two point = two(zero(), zero());
    int angle = 0;
    bool good = false;
    if (i >= free) {
        point = from(input[(2u * n) + (i - free)]);
        good = true;
    } else if (circle != none()) {
        S2_Two at = center_buf0(input, circle);
        point = plane_op_add(at, plane_op_mul(way, radius_buf1(input, circle)));
        angle = angle_of(plane_op_sub(point, at));
        good = true;
    }
    if (good) {
        good = !inside_buf2(input, n, point, skin);
    }
    nodes[2u * i] = _words(point);
    nodes[(2u * i) + 1u] = uint4(uint(angle), circle, select(uint(0), uint(1), good), 0u);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint cost_of(S1_Number length_) {
    if (op_less(length_, zero())) {
        return uint(1);
    }
    S1_Number v = op_add(length_, of(uint(255), uint(0)));
    uint c = (v.low >> 8) | (v.high << 24);
    return select(c, uint(1), ((v.high >> 8) == 0u) && (c == 0u));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool clear_buf2(const device uint4* input, uint circles, S2_Two a, S2_Two b, S1_Number skin) {
    S2_Two d = plane_op_sub(b, a);
    S1_Number dd = dot2(d, d);
    for (int c = 0, c_end3 = int(circles); c < c_end3; c++) {
        S1_Number r = op_sub(radius_buf1(input, uint(c)), skin);
        if (!op_less(zero(), r)) {
            continue;
        }
        S2_Two at = center_buf0(input, uint(c));
        S1_Number t = zero();
        if (op_less(zero(), dd)) {
            t = op_div(dot2(plane_op_sub(at, a), d), dd);
            if (op_less(t, zero())) {
                t = zero();
            }
            if (op_less(whole(1), t)) {
                t = whole(1);
            }
        }
        S2_Two off = plane_op_sub(at, plane_op_add(a, plane_op_mul(d, t)));
        if (op_less(dot2(off, off), op_mul(r, r))) {
            return false;
        }
    }
    return true;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* input [[buffer(0)]], const device uint4* nodes [[buffer(1)]], device uint* costs [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.w) {
        return;
    }
    uint n = params.info.x;
    uint m = params.info.y;
    uint of_pairs = (4u * n) * (n - 1u);
    uint free = of_pairs + ((2u * n) * m);
    uint a = 2u * i;
    uint b = (2u * i) + 1u;
    if (i >= of_pairs / 2u) {
        uint t = i - of_pairs / 2u;
        if (t < ((2u * n) * m)) {
            a = free + t / 2u / n;
            b = of_pairs + t;
        } else {
            uint rest = t - ((2u * n) * m);
            uint p = uint(0);
            while (rest >= ((m - 1u) - p)) {
                rest = rest - ((m - 1u) - p);
                p = p + 1u;
            }
            a = free + p;
            b = ((free + p) + 1u) + rest;
        }
    }
    uint cost = uint(0);
    if ((nodes[(2u * a) + 1u].z != 0u) && (nodes[(2u * b) + 1u].z != 0u)) {
        S2_Two from_var = from(nodes[2u * a]);
        S2_Two to = from(nodes[2u * b]);
        if (clear_buf2(input, n, from_var, to, of(params.skin.x, params.skin.y))) {
            cost = cost_of(length2(plane_op_sub(to, from_var)));
        }
    }
    costs[i] = cost;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* input [[buffer(0)]], device uint4* blocks [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint n = params.info.x;
    if (id.x >= (n * n)) {
        return;
    }
    uint i = id.x / n;
    uint j = id.x % n;
    uint4 block = uint4(0u);
    if (i != j) {
        S1_Number ri = radius_buf1(input, i);
        S1_Number rj = radius_buf1(input, j);
        S2_Two v = plane_op_sub(center_buf0(input, j), center_buf0(input, i));
        S1_Number d = length2(v);
        if ((op_less(zero(), d) && op_less(d, op_add(ri, rj))) && op_less(size(op_sub(ri, rj)), d)) {
            S2_Two u = plane_op_div(v, d);
            S1_Number along = op_div(op_sub(op_add(op_mul(d, d), op_mul(ri, ri)), op_mul(rj, rj)), op_add(d, d));
            S2_Two a = plane_op_mul(u, along);
            S2_Two b = plane_op_mul(turned(u), root(op_sub(op_mul(ri, ri), op_mul(along, along))));
            block = uint4(1u, uint(angle_of(plane_op_add(a, b))), uint(angle_of(plane_op_sub(a, b))), 0u);
        }
    }
    blocks[id.x] = block;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint pair_number(uint i, uint j, uint n) {
    return ((i * n) - (i * (i + 1u)) / 2u) + ((j - i) - 1u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool inside_buf2(const device uint4* input, uint circles, S2_Two p, S1_Number skin) {
    for (int c = 0, c_end3 = int(circles); c < c_end3; c++) {
        S1_Number r = op_sub(radius_buf1(input, uint(c)), skin);
        S2_Two d = plane_op_sub(p, center_buf0(input, uint(c)));
        if (op_less(zero(), r) && op_less(dot2(d, d), op_mul(r, r))) {
            return true;
        }
    }
    return false;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* input [[buffer(0)]], const device uint4* nodes [[buffer(1)]], const device uint4* blocks [[buffer(2)]], device uint* out [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.z) {
        return;
    }
    uint n = params.info.x;
    uint of_pairs = (4u * n) * (n - 1u);
    uint4 node = nodes[(2u * i) + 1u];
    uint next = none();
    uint cost = uint(0);
    if ((node.z != 0u) && (node.y != none())) {
        uint circle = node.y;
        int here = int(node.x);
        uint first = none();
        int first_angle = 0;
        int next_angle = 0;
        uint of_others = (n - 1u) * 4u;
        for (int e = 0, e_end4 = int(of_others + (2u * params.info.y)); e < e_end4; e++) {
            uint o = uint(0);
            if (uint(e) < of_others) {
                uint j = uint(e) / 4u;
                if (j >= circle) {
                    j = j + 1u;
                }
                uint low = min(circle, j);
                o = (2u * ((pair_number(low, max(circle, j), n) * 4u) + (uint(e) % 4u))) + select(uint(1), uint(0), circle == low);
            } else {
                uint t = uint(e) - of_others;
                o = (of_pairs + (((t / 2u * n) + circle) * 2u)) + (t % 2u);
            }
            uint4 other = nodes[(2u * o) + 1u];
            if (((other.z == 0u) || (other.y != circle)) || (o == i)) {
                continue;
            }
            int angle = int(other.x);
            if (((first == none()) || (angle < first_angle)) || ((angle == first_angle) && (o < first))) {
                first = o;
                first_angle = angle;
            }
            if (((angle > here) || ((angle == here) && (o > i))) && (((next == none()) || (angle < next_angle)) || ((angle == next_angle) && (o < next)))) {
                next = o;
                next_angle = angle;
            }
        }
        if (first != none()) {
            int size_ = next_angle - here;
            if (next == none()) {
                next = first;
                size_ = first_angle - here + 65536;
            }
            bool free = true;
            for (int j = 0, j_end5 = int(n); j < j_end5; j++) {
                if (!free) {
                    break;
                }
                if (uint(j) == circle) {
                    continue;
                }
                uint4 block = blocks[(circle * n) + uint(j)];
                if (block.x == 0u) {
                    continue;
                }
                for (int s = 0, s_end6 = 2; s < s_end6; s++) {
                    int x = int(select(block.z, block.y, s == 0)) - here;
                    if (x < 0) {
                        x += 65536;
                    }
                    if ((x > 0) && (x < size_)) {
                        free = false;
                    }
                }
            }
            S2_Two at = center_buf0(input, circle);
            S1_Number r = radius_buf1(input, circle);
            if (free) {
                S2_Two a = plane_op_sub(from(nodes[2u * i]), at);
                S2_Two middle = plane_op_add(a, plane_op_sub(from(nodes[2u * next]), at));
                if ((size_ == 32768) || is_zero(dot2(middle, middle))) {
                    middle = turned(a);
                } else if (size_ > 32768) {
                    middle = plane_op_sub(two(zero(), zero()), middle);
                }
                S1_Number l = length2(middle);
                if (op_less(zero(), l)) {
                    if (inside_buf2(input, n, plane_op_add(at, plane_op_mul(middle, op_div(r, l))), of(params.skin.x, params.skin.y))) {
                        free = false;
                    }
                }
            }
            if (free) {
                cost = cost_of(op_mul(op_mul(r, of(uint(size_), uint(size_ >> 31))), of(uint(411775), uint(0))));
            }
        }
    }
    out[2u * i] = next;
    out[(2u * i) + 1u] = cost;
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
struct S3_Wide {
    uint low;
    uint high;
};
struct S1_Parts {
    S1_Number q;
    S1_Number r;
};
struct Touch {
    bool found;
    S2_Two way;
};
struct Params {
    uvec4 info;
    uvec4 skin;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec4 b_input[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uvec4 b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number of(uint low, uint high) {
    return S1_Number(low, high);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint none() {
    return 4294967295u;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two two(S1_Number x_1, S1_Number y) {
    return S2_Two(x_1, y);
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
NEMI_COMPUTE_GLSL(R"(S1_Number zero() {
    S1_Number _e1 = whole(0);
    return _e1;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_sub(S1_Number a_2, S1_Number b_1) {
    S1_Number _e15 = _number((a_2.low - b_1.low), ((a_2.high - b_1.high) - ((a_2.low < b_1.low) ? 1u : 0u)));
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two plane_op_sub(S2_Two a_3, S2_Two b_2) {
    S1_Number _e4 = op_sub(a_3.x, b_2.x);
    S1_Number _e7 = op_sub(a_3.y, b_2.y);
    S2_Two _e8 = two(_e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two from(uvec4 w) {
    S1_Number _e3 = of(w.x, w.y);
    S1_Number _e6 = of(w.z, w.w);
    S2_Two _e7 = two(_e3, _e6);
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _negative(S1_Number a_4) {
    return (int(a_4.high) < 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _zero(S1_Number a_5) {
    return ((a_5.low | a_5.high) == 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_add(S1_Number a_6, S1_Number b_3) {
    uint low_2 = (a_6.low + b_3.low);
    S1_Number _e14 = _number(low_2, ((a_6.high + b_3.high) + ((low_2 < a_6.low) ? 1u : 0u)));
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _half(S1_Number a_7) {
    S1_Number _e11 = _number(((a_7.low >> 1u) | (a_7.high << 31u)), (a_7.high >> 1u));
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _below(S1_Number a_8, S1_Number b_4) {
    if ((a_8.high != b_4.high)) {
        return (a_8.high < b_4.high);
    }
    return (a_8.low < b_4.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _square_root(S1_Number n_1) {
    S1_Number left = S1_Number(0u, 0u);
    S1_Number r_1 = S1_Number(0u, 0u);
    S1_Number bit = S1_Number(0u, 0u);
    int i = 0;
    left = n_1;
    S1_Number _e4 = _number(0u, 0u);
    r_1 = _e4;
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
            S1_Number _e15 = r_1;
            S1_Number _e16 = bit;
            S1_Number _e17 = op_add(_e15, _e16);
            S1_Number _e18 = r_1;
            S1_Number _e19 = _half(_e18);
            r_1 = _e19;
            S1_Number _e20 = left;
            bool _e21 = _below(_e20, _e17);
            if (!(_e21)) {
                S1_Number _e23 = left;
                S1_Number _e24 = op_sub(_e23, _e17);
                left = _e24;
                S1_Number _e25 = r_1;
                S1_Number _e26 = bit;
                S1_Number _e27 = op_add(_e25, _e26);
                r_1 = _e27;
            }
            S1_Number _e28 = bit;
            S1_Number _e29 = _half(_e28);
            S1_Number _e30 = _half(_e29);
            bit = _e30;
        }
    }
    S1_Number _e34 = r_1;
    return _e34;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _up16_(S1_Number a_9) {
    S1_Number _e11 = _number((a_9.low << 16u), ((a_9.high << 16u) | (a_9.low >> 16u)));
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number root(S1_Number a_10) {
    bool local_6 = false;
    bool _e1 = _negative(a_10);
    if (!(_e1)) {
        bool _e5 = _zero(a_10);
        local_6 = _e5;
    } else {
        local_6 = true;
    }
    bool _e7 = local_6;
    if (_e7) {
        S1_Number _e10 = _number(0u, 0u);
        return _e10;
    }
    if ((a_10.high < 32768u)) {
        S1_Number _e14 = _up16_(a_10);
        S1_Number _e15 = _square_root(_e14);
        return _e15;
    }
    S1_Number _e16 = _square_root(a_10);
    S1_Number _e27 = _number((_e16.low << 8u), ((_e16.high << 8u) | (_e16.low >> 24u)));
    return _e27;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_neg(S1_Number a_11) {
    S1_Number _e3 = _number(0u, 0u);
    S1_Number _e4 = op_sub(_e3, a_11);
    return _e4;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _size(S1_Number a_12) {
    bool _e1 = _negative(a_12);
    if (_e1) {
        S1_Number _e2 = op_neg(a_12);
        return _e2;
    }
    return a_12;
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide product_u32_(uint a_13, uint b_5) {
    uint a0_ = (a_13 & 65535u);
    uint a1_ = (a_13 >> 16u);
    uint b0_ = (b_5 & 65535u);
    uint b1_ = (b_5 >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle_1 = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S3_Wide(((p00_ & 65535u) | (middle_1 << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle_1 >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint _carry(uint sum, uint part) {
    return ((sum < part) ? 1u : 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_mul(S1_Number a_14, S1_Number b_6) {
    uint r1_ = 0u;
    S1_Number out_ = S1_Number(0u, 0u);
    uint top = 0u;
    S1_Number _e2 = _size(a_14);
    S1_Number _e3 = _size(b_6);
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
    bool _e39 = _negative(a_14);
    bool _e40 = _negative(b_6);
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
NEMI_COMPUTE_GLSL(R"(S1_Number dot2_(S2_Two a_15, S2_Two b_7) {
    S1_Number _e4 = op_mul(a_15.x, b_7.x);
    S1_Number _e7 = op_mul(a_15.y, b_7.y);
    S1_Number _e8 = op_add(_e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number length2_(S2_Two a_16) {
    S1_Number _e1 = dot2_(a_16, a_16);
    S1_Number _e2 = root(_e1);
    return _e2;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Number a_17, S1_Number b_8) {
    if ((a_17.high != b_8.high)) {
        return (int(a_17.high) < int(b_8.high));
    }
    return (a_17.low < b_8.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number size_1(S1_Number a_18) {
    S1_Number _e2 = whole(0);
    bool _e3 = op_less(a_18, _e2);
    if (_e3) {
        S1_Number _e4 = op_neg(a_18);
        return _e4;
    }
    return a_18;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Parts _divide(S1_Number n_2, S1_Number d) {
    S1_Number q = S1_Number(0u, 0u);
    S1_Number r_2 = S1_Number(0u, 0u);
    int i_1 = 0;
    uint bit_1 = 0u;
    S1_Number _e4 = _number(0u, 0u);
    q = _e4;
    S1_Number _e8 = _number(0u, 0u);
    r_2 = _e8;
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
            int b_13 = (63 - _e15);
            bit_1 = 0u;
            if ((b_13 >= 32)) {
                bit_1 = ((n_2.high >> uint(uint((b_13 - 32)))) & 1u);
            } else {
                bit_1 = ((n_2.low >> uint(uint(b_13))) & 1u);
            }
            uint _e37 = r_2.low;
            uint _e40 = bit_1;
            uint _e43 = r_2.high;
            uint _e47 = r_2.low;
            S1_Number _e51 = _number(((_e37 << 1u) | _e40), ((_e43 << 1u) | (_e47 >> 31u)));
            r_2 = _e51;
            S1_Number _e52 = r_2;
            bool _e53 = _below(_e52, d);
            if (!(_e53)) {
                S1_Number _e55 = r_2;
                S1_Number _e56 = op_sub(_e55, d);
                r_2 = _e56;
                if ((b_13 >= 32)) {
                    uint _e60 = q.low;
                    uint _e62 = q.high;
                    S1_Number _e70 = _number(_e60, (_e62 | (1u << uint(uint((b_13 - 32))))));
                    q = _e70;
                } else {
                    uint _e72 = q.low;
                    uint _e79 = q.high;
                    S1_Number _e80 = _number((_e72 | (1u << uint(uint(b_13)))), _e79);
                    q = _e80;
                }
            }
        }
    }
    S1_Number _e84 = q;
    S1_Number _e85 = r_2;
    return S1_Parts(_e84, _e85);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Parts _divide_signed(S1_Number a_19, S1_Number b_9) {
    S1_Number q_1 = S1_Number(0u, 0u);
    S1_Number r_3 = S1_Number(0u, 0u);
    S1_Number _e2 = _size(a_19);
    S1_Number _e3 = _size(b_9);
    S1_Parts _e4 = _divide(_e2, _e3);
    q_1 = _e4.q;
    r_3 = _e4.r;
    bool _e9 = _negative(a_19);
    bool _e10 = _negative(b_9);
    if ((_e9 != _e10)) {
        S1_Number _e12 = q_1;
        S1_Number _e13 = op_neg(_e12);
        q_1 = _e13;
    }
    bool _e14 = _negative(a_19);
    if (_e14) {
        S1_Number _e15 = r_3;
        S1_Number _e16 = op_neg(_e15);
        r_3 = _e16;
    }
    S1_Number _e17 = q_1;
    S1_Number _e18 = r_3;
    return S1_Parts(_e17, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_div(S1_Number a_20, S1_Number b_10) {
    bool _e2 = _zero(b_10);
    if (_e2) {
        bool _e3 = _negative(a_20);
        if (_e3) {
            S1_Number _e6 = _number(0u, 2147483648u);
            return _e6;
        }
        S1_Number _e9 = _number(4294967295u, 2147483647u);
        return _e9;
    }
    S1_Parts _e10 = _divide_signed(a_20, b_10);
    S1_Number _e12 = _up16_(_e10.r);
    S1_Parts _e13 = _divide_signed(_e12, b_10);
    S1_Number _e15 = _up16_(_e10.q);
    S1_Number _e17 = op_add(_e15, _e13.q);
    return _e17;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two plane_op_mul(S2_Two a_21, S1_Number n_3) {
    S1_Number _e3 = op_mul(a_21.x, n_3);
    S1_Number _e5 = op_mul(a_21.y, n_3);
    S2_Two _e6 = two(_e3, _e5);
    return _e6;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two turned(S2_Two a_22) {
    S1_Number _e2 = op_neg(a_22.y);
    S2_Two _e4 = two(_e2, a_22.x);
    return _e4;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two plane_op_add(S2_Two a_23, S2_Two b_11) {
    S1_Number _e4 = op_add(a_23.x, b_11.x);
    S1_Number _e7 = op_add(a_23.y, b_11.y);
    S2_Two _e8 = two(_e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(Touch touch(S2_Two u, S1_Number d_1, S1_Number k, bool other) {
    S1_Number _e4 = size_1(k);
    bool _e5 = op_less(_e4, d_1);
    if (!(_e5)) {
        return Touch(false, u);
    }
    S1_Number _e9 = op_div(k, d_1);
    S1_Number _e11 = whole(1);
    S1_Number _e12 = op_mul(_e9, _e9);
    S1_Number _e13 = op_sub(_e11, _e12);
    S1_Number _e14 = root(_e13);
    S2_Two _e15 = plane_op_mul(u, _e9);
    S2_Two _e16 = turned(u);
    S2_Two _e17 = plane_op_mul(_e16, _e14);
    if (other) {
        S2_Two _e19 = plane_op_sub(_e15, _e17);
        return Touch(true, _e19);
    }
    S2_Two _e22 = plane_op_add(_e15, _e17);
    return Touch(true, _e22);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two plane_op_div(S2_Two a_24, S1_Number n_4) {
    S1_Number _e3 = op_div(a_24.x, n_4);
    S1_Number _e5 = op_div(a_24.y, n_4);
    S2_Two _e6 = two(_e3, _e5);
    return _e6;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_zero(S1_Number a_25) {
    return ((a_25.low | a_25.high) == 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number shifted(S1_Number a_26, uint bits) {
    if ((bits == 0u)) {
        return a_26;
    }
    S1_Number _e19 = of(((a_26.low >> uint(bits)) | (a_26.high << uint((32u - bits)))), uint((int(a_26.high) >> uint(int(bits)))));
    return _e19;
}

)"),
NEMI_COMPUTE_GLSL(R"(int small_angle(int k_1) {
    ivec4 four = ivec4(134217728, 79233351, 41864727, 21251189);
    if ((k_1 >= 16)) {
        four = ivec4(2608, 1304, 652, 326);
        if ((k_1 >= 28)) {
            four = ivec4(1, 0, 0, 0);
        } else {
            if ((k_1 >= 24)) {
                four = ivec4(10, 5, 3, 1);
            } else {
                if ((k_1 >= 20)) {
                    four = ivec4(163, 81, 41, 20);
                }
            }
        }
    } else {
        if ((k_1 >= 12)) {
            four = ivec4(41722, 20861, 10430, 5215);
        } else {
            if ((k_1 >= 8)) {
                four = ivec4(667541, 333772, 166886, 83443);
            } else {
                if ((k_1 >= 4)) {
                    four = ivec4(10666833, 5338616, 2669960, 1335061);
                }
            }
        }
    }
    int _e59 = four[(k_1 - 4 * (k_1 / 4))];
    return _e59;
}

)"),
NEMI_COMPUTE_GLSL(R"(int angle_of(S2_Two a_27) {
    S1_Number x_2 = S1_Number(0u, 0u);
    S1_Number y_1 = S1_Number(0u, 0u);
    bool local_7 = false;
    int angle_1 = 0;
    int g = 0;
    bool local_8 = false;
    int g_1 = 0;
    bool local_9 = false;
    int k_2 = 0;
    x_2 = a_27.x;
    y_1 = a_27.y;
    S1_Number _e5 = x_2;
    bool _e6 = is_zero(_e5);
    if (_e6) {
        S1_Number _e9 = y_1;
        bool _e10 = is_zero(_e9);
        local_7 = _e10;
    } else {
        local_7 = false;
    }
    bool _e12 = local_7;
    if (_e12) {
        return 0;
    }
    S1_Number _e16 = x_2;
    S1_Number _e17 = zero();
    bool _e18 = op_less(_e16, _e17);
    if (_e18) {
        S1_Number t_1 = x_2;
        S1_Number _e20 = y_1;
        S1_Number _e21 = zero();
        bool _e22 = op_less(_e20, _e21);
        if (_e22) {
            S1_Number _e23 = y_1;
            S1_Number _e24 = op_neg(_e23);
            x_2 = _e24;
            y_1 = t_1;
            angle_1 = -268435456;
        } else {
            S1_Number _e26 = y_1;
            x_2 = _e26;
            S1_Number _e27 = op_neg(t_1);
            y_1 = _e27;
            angle_1 = 268435456;
        }
    }
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e55 = g;
            g = (_e55 + 1);
        }
        loop_init_2 = false;
        int _e32 = g;
        if ((_e32 < 64)) {
        } else {
            break;
        }
        {
            S1_Number _e34 = x_2;
            S1_Number _e35 = size_1(_e34);
            if ((_e35.high < 512u)) {
                S1_Number _e41 = y_1;
                S1_Number _e42 = size_1(_e41);
                local_8 = (_e42.high < 512u);
            } else {
                local_8 = false;
            }
            bool _e47 = local_8;
            if (_e47) {
                break;
            }
            S1_Number _e48 = x_2;
            S1_Number _e50 = shifted(_e48, 1u);
            x_2 = _e50;
            S1_Number _e51 = y_1;
            S1_Number _e53 = shifted(_e51, 1u);
            y_1 = _e53;
        }
    }
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e84 = g_1;
            g_1 = (_e84 + 1);
        }
        loop_init_3 = false;
        int _e60 = g_1;
        if ((_e60 < 64)) {
        } else {
            break;
        }
        {
            S1_Number _e62 = x_2;
            S1_Number _e63 = size_1(_e62);
            if (!((_e63.high >= 256u))) {
                S1_Number _e70 = y_1;
                S1_Number _e71 = size_1(_e70);
                local_9 = (_e71.high >= 256u);
            } else {
                local_9 = true;
            }
            bool _e76 = local_9;
            if (_e76) {
                break;
            }
            S1_Number _e77 = x_2;
            S1_Number _e78 = x_2;
            S1_Number _e79 = op_add(_e77, _e78);
            x_2 = _e79;
            S1_Number _e80 = y_1;
            S1_Number _e81 = y_1;
            S1_Number _e82 = op_add(_e80, _e81);
            y_1 = _e82;
        }
    }
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e122 = k_2;
            k_2 = (_e122 + 1);
        }
        loop_init_4 = false;
        int _e89 = k_2;
        if ((_e89 < 31)) {
        } else {
            break;
        }
        {
            S1_Number _e91 = x_2;
            int _e92 = k_2;
            S1_Number _e94 = shifted(_e91, uint(_e92));
            S1_Number _e95 = y_1;
            int _e96 = k_2;
            S1_Number _e98 = shifted(_e95, uint(_e96));
            S1_Number _e99 = zero();
            S1_Number _e100 = y_1;
            bool _e101 = op_less(_e99, _e100);
            if (_e101) {
                S1_Number _e102 = x_2;
                S1_Number _e103 = op_add(_e102, _e98);
                x_2 = _e103;
                S1_Number _e104 = y_1;
                S1_Number _e105 = op_sub(_e104, _e94);
                y_1 = _e105;
                int _e106 = angle_1;
                int _e107 = k_2;
                int _e108 = small_angle(_e107);
                angle_1 = (_e106 + _e108);
            } else {
                S1_Number _e110 = y_1;
                S1_Number _e111 = zero();
                bool _e112 = op_less(_e110, _e111);
                if (_e112) {
                    S1_Number _e113 = x_2;
                    S1_Number _e114 = op_sub(_e113, _e98);
                    x_2 = _e114;
                    S1_Number _e115 = y_1;
                    S1_Number _e116 = op_add(_e115, _e94);
                    y_1 = _e116;
                    int _e117 = angle_1;
                    int _e118 = k_2;
                    int _e119 = small_angle(_e118);
                    angle_1 = (_e117 - _e119);
                } else {
                    break;
                }
            }
        }
    }
    int _e124 = angle_1;
    int turns = ((_e124 + 8192) >> 14u);
    if ((turns <= -32768)) {
        return (turns + 65536);
    }
    if ((turns > 32768)) {
        return (turns - 65536);
    }
    return turns;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two center_buf0_(uint c) {
    uvec4 _e5 = b_input[(2u * c)];
    S2_Two _e6 = from(_e5);
    return _e6;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number radius_buf1_(uint c_1) {
    uint _e8 = b_input[((2u * c_1) + 1u)].x;
    uint _e16 = b_input[((2u * c_1) + 1u)].y;
    S1_Number _e17 = of(_e8, _e16);
    return _e17;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool inside_buf2_(uint circles, S2_Two p_1, S1_Number skin) {
    int c_2 = 0;
    bool local_10 = false;
    int c_end6_ = int(circles);
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e27 = c_2;
            c_2 = (_e27 + 1);
        }
        loop_init_5 = false;
        int _e6 = c_2;
        if ((_e6 < c_end6_)) {
        } else {
            break;
        }
        {
            int _e8 = c_2;
            S1_Number _e10 = radius_buf1_(uint(_e8));
            S1_Number _e11 = op_sub(_e10, skin);
            int _e12 = c_2;
            S2_Two _e14 = center_buf0_(uint(_e12));
            S2_Two _e15 = plane_op_sub(p_1, _e14);
            S1_Number _e16 = zero();
            bool _e17 = op_less(_e16, _e11);
            if (_e17) {
                S1_Number _e20 = dot2_(_e15, _e15);
                S1_Number _e21 = op_mul(_e11, _e11);
                bool _e22 = op_less(_e20, _e21);
                local_10 = _e22;
            } else {
                local_10 = false;
            }
            bool _e24 = local_10;
            if (_e24) {
                return true;
            }
        }
    }
    return false;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint circle = 0u;
    S2_Two way = S2_Two(S1_Number(0u, 0u), S1_Number(0u, 0u));
    uint a = 0u;
    uint rest = 0u;
    S1_Number r = S1_Number(0u, 0u);
    S2_Two point = S2_Two(S1_Number(0u, 0u), S1_Number(0u, 0u));
    int angle = 0;
    bool good = false;
    Params params = b_params;
    uint i_2 = id.x;
    if ((i_2 >= params.info.z)) {
        return;
    }
    uint n_5 = params.info.x;
    S1_Number _e13 = of(params.skin.x, params.skin.y);
    uint of_pairs = ((4u * n_5) * (n_5 - 1u));
    uint free_1 = (of_pairs + ((2u * n_5) * params.info.y));
    uint _e25 = none();
    circle = _e25;
    S1_Number _e27 = zero();
    S1_Number _e28 = zero();
    S2_Two _e29 = two(_e27, _e28);
    way = _e29;
    if ((i_2 < of_pairs)) {
        uint line = (i_2 / 2u);
        bool second = ((i_2 - 2u * (i_2 / 2u)) == 1u);
        uint k_3 = (line - 4u * (line / 4u));
        rest = (line / 4u);
        while(true) {
            uint _e45 = rest;
            uint _e48 = a;
            if ((_e45 >= ((n_5 - 1u) - _e48))) {
            } else {
                break;
            }
            {
                uint _e51 = rest;
                uint _e54 = a;
                rest = (_e51 - ((n_5 - 1u) - _e54));
                uint _e57 = a;
                a = (_e57 + 1u);
            }
        }
        uint _e60 = a;
        uint _e63 = rest;
        uint b_14 = ((_e60 + 1u) + _e63);
        S2_Two _e65 = center_buf0_(b_14);
        uint _e66 = a;
        S2_Two _e67 = center_buf0_(_e66);
        S2_Two _e68 = plane_op_sub(_e65, _e67);
        S1_Number _e69 = length2_(_e68);
        S1_Number _e70 = zero();
        bool _e71 = op_less(_e70, _e69);
        if (_e71) {
            bool across = (k_3 >= 2u);
            uint _e74 = a;
            S1_Number _e75 = radius_buf1_(_e74);
            S1_Number _e76 = radius_buf1_(b_14);
            S1_Number _e77 = op_sub(_e75, _e76);
            r = _e77;
            if (across) {
                S1_Number _e79 = op_add(_e75, _e76);
                r = _e79;
            }
            S2_Two _e80 = plane_op_div(_e68, _e69);
            S1_Number _e81 = r;
            Touch _e86 = touch(_e80, _e69, _e81, ((k_3 - 2u * (k_3 / 2u)) == 1u));
            if (_e86.found) {
                uint _e88 = a;
                circle = (second ? b_14 : _e88);
                way = _e86.way;
                if ((second && across)) {
                    S1_Number _e92 = zero();
                    S1_Number _e93 = zero();
                    S2_Two _e94 = two(_e92, _e93);
                    S2_Two _e95 = way;
                    S2_Two _e96 = plane_op_sub(_e94, _e95);
                    way = _e96;
                }
            }
        }
    } else {
        if ((i_2 < free_1)) {
            uint t_2 = (i_2 - of_pairs);
            uint _e100 = (t_2 / 2u);
            uint c_12 = (_e100 - n_5 * (_e100 / n_5));
            uvec4 _e110 = b_input[((2u * n_5) + ((t_2 / 2u) / n_5))];
            S2_Two _e111 = from(_e110);
            S2_Two _e112 = center_buf0_(c_12);
            S2_Two _e113 = plane_op_sub(_e111, _e112);
            S1_Number _e114 = length2_(_e113);
            S1_Number _e115 = zero();
            bool _e116 = op_less(_e115, _e114);
            if (_e116) {
                S2_Two _e117 = plane_op_div(_e113, _e114);
                S1_Number _e118 = radius_buf1_(c_12);
                Touch _e123 = touch(_e117, _e114, _e118, ((t_2 - 2u * (t_2 / 2u)) == 1u));
                if (_e123.found) {
                    circle = c_12;
                    way = _e123.way;
                }
            }
        }
    }
    S1_Number _e126 = zero();
    S1_Number _e127 = zero();
    S2_Two _e128 = two(_e126, _e127);
    point = _e128;
    if ((i_2 >= free_1)) {
        uvec4 _e141 = b_input[((2u * n_5) + (i_2 - free_1))];
        S2_Two _e142 = from(_e141);
        point = _e142;
        good = true;
    } else {
        uint _e144 = circle;
        uint _e145 = none();
        if ((_e144 != _e145)) {
            uint _e147 = circle;
            S2_Two _e148 = center_buf0_(_e147);
            S2_Two _e149 = way;
            uint _e150 = circle;
            S1_Number _e151 = radius_buf1_(_e150);
            S2_Two _e152 = plane_op_mul(_e149, _e151);
            S2_Two _e153 = plane_op_add(_e148, _e152);
            point = _e153;
            S2_Two _e154 = point;
            S2_Two _e155 = plane_op_sub(_e154, _e148);
            int _e156 = angle_of(_e155);
            angle = _e156;
            good = true;
        }
    }
    bool _e158 = good;
    if (_e158) {
        S2_Two _e159 = point;
        bool _e160 = inside_buf2_(n_5, _e159, _e13);
        good = !(_e160);
    }
    S2_Two a_7_ = point;
    b_nodes[(2u * i_2)] = uvec4(a_7_.x.low, a_7_.x.high, a_7_.y.low, a_7_.y.high);
    int _e182 = angle;
    uint _e184 = circle;
    bool _e187 = good;
    b_nodes[((2u * i_2) + 1u)] = uvec4(uint(_e182), _e184, (_e187 ? 1u : 0u), 0u);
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
    uvec4 skin;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec4 b_input[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec4 b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_costs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(uint cost_of(S1_Number length_) {
    S1_Number _e1 = zero();
    bool _e2 = op_less(length_, _e1);
    if (_e2) {
        return 1u;
    }
    S1_Number _e6 = of(255u, 0u);
    S1_Number _e7 = op_add(length_, _e6);
    uint c_11 = ((_e7.low >> 8u) | (_e7.high << 24u));
    return ((((_e7.high >> 8u) == 0u) && (c_11 == 0u)) ? 1u : c_11);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two center_buf0_res(uint c_3) {
    uvec4 _e5 = b_input[(2u * c_3)];
    S2_Two _e6 = from(_e5);
    return _e6;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number radius_buf1_res(uint c_4) {
    uint _e8 = b_input[((2u * c_4) + 1u)].x;
    uint _e16 = b_input[((2u * c_4) + 1u)].y;
    S1_Number _e17 = of(_e8, _e16);
    return _e17;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool clear_buf2_(uint circles_1, S2_Two a_28, S2_Two b_12, S1_Number skin_1) {
    int c_5 = 0;
    S1_Number t = S1_Number(0u, 0u);
    S2_Two _e4 = plane_op_sub(b_12, a_28);
    S1_Number _e5 = dot2_(_e4, _e4);
    int c_end8_ = int(circles_1);
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e47 = c_5;
            c_5 = (_e47 + 1);
        }
        loop_init_5 = false;
        int _e9 = c_5;
        if ((_e9 < c_end8_)) {
        } else {
            break;
        }
        {
            int _e11 = c_5;
            S1_Number _e13 = radius_buf1_res(uint(_e11));
            S1_Number _e14 = op_sub(_e13, skin_1);
            S1_Number _e15 = zero();
            bool _e16 = op_less(_e15, _e14);
            if (!(_e16)) {
                continue;
            }
            int _e18 = c_5;
            S2_Two _e20 = center_buf0_res(uint(_e18));
            S1_Number _e21 = zero();
            t = _e21;
            S1_Number _e23 = zero();
            bool _e24 = op_less(_e23, _e5);
            if (_e24) {
                S2_Two _e25 = plane_op_sub(_e20, a_28);
                S1_Number _e26 = dot2_(_e25, _e4);
                S1_Number _e27 = op_div(_e26, _e5);
                t = _e27;
                S1_Number _e28 = t;
                S1_Number _e29 = zero();
                bool _e30 = op_less(_e28, _e29);
                if (_e30) {
                    S1_Number _e31 = zero();
                    t = _e31;
                }
                S1_Number _e33 = whole(1);
                S1_Number _e34 = t;
                bool _e35 = op_less(_e33, _e34);
                if (_e35) {
                    S1_Number _e37 = whole(1);
                    t = _e37;
                }
            }
            S1_Number _e38 = t;
            S2_Two _e39 = plane_op_mul(_e4, _e38);
            S2_Two _e40 = plane_op_add(a_28, _e39);
            S2_Two _e41 = plane_op_sub(_e20, _e40);
            S1_Number _e42 = dot2_(_e41, _e41);
            S1_Number _e43 = op_mul(_e14, _e14);
            bool _e44 = op_less(_e42, _e43);
            if (_e44) {
                return false;
            }
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint a_1 = 0u;
    uint b = 0u;
    uint rest_1 = 0u;
    uint p = 0u;
    uint cost = 0u;
    bool local = false;
    Params params = b_params;
    uint i_2 = id_1.x;
    if ((i_2 >= params.info.w)) {
        return;
    }
    uint n_5 = params.info.x;
    uint m = params.info.y;
    uint of_pairs = ((4u * n_5) * (n_5 - 1u));
    uint free_1 = (of_pairs + ((2u * n_5) * m));
    a_1 = (2u * i_2);
    b = ((2u * i_2) + 1u);
    if ((i_2 >= (of_pairs / 2u))) {
        uint t_2 = (i_2 - (of_pairs / 2u));
        if ((t_2 < ((2u * n_5) * m))) {
            a_1 = (free_1 + ((t_2 / 2u) / n_5));
            b = (of_pairs + t_2);
        } else {
            rest_1 = (t_2 - ((2u * n_5) * m));
            while(true) {
                uint _e50 = rest_1;
                uint _e53 = p;
                if ((_e50 >= ((m - 1u) - _e53))) {
                } else {
                    break;
                }
                {
                    uint _e56 = rest_1;
                    uint _e59 = p;
                    rest_1 = (_e56 - ((m - 1u) - _e59));
                    uint _e62 = p;
                    p = (_e62 + 1u);
                }
            }
            uint _e65 = p;
            a_1 = (free_1 + _e65);
            uint _e67 = p;
            uint _e71 = rest_1;
            b = (((free_1 + _e67) + 1u) + _e71);
        }
    }
    uint _e77 = a_1;
    uint _e83 = b_nodes[((2u * _e77) + 1u)].z;
    if ((_e83 != 0u)) {
        uint _e90 = b;
        uint _e96 = b_nodes[((2u * _e90) + 1u)].z;
        local = (_e96 != 0u);
    } else {
        local = false;
    }
    bool _e100 = local;
    if (_e100) {
        uint _e103 = a_1;
        uvec4 _e106 = b_nodes[(2u * _e103)];
        S2_Two _e107 = from(_e106);
        uint _e110 = b;
        uvec4 _e113 = b_nodes[(2u * _e110)];
        S2_Two _e114 = from(_e113);
        S1_Number _e119 = of(params.skin.x, params.skin.y);
        bool _e120 = clear_buf2_(n_5, _e107, _e114, _e119);
        if (_e120) {
            S2_Two _e121 = plane_op_sub(_e114, _e107);
            S1_Number _e122 = length2_(_e121);
            uint _e123 = cost_of(_e122);
            cost = _e123;
        }
    }
    uint _e126 = cost;
    b_costs[i_2] = _e126;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uvec4 b_blocks[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two center_buf0_res_res(uint c_6) {
    uvec4 _e5 = b_input[(2u * c_6)];
    S2_Two _e6 = from(_e5);
    return _e6;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number radius_buf1_res_res(uint c_7) {
    uint _e8 = b_input[((2u * c_7) + 1u)].x;
    uint _e16 = b_input[((2u * c_7) + 1u)].y;
    S1_Number _e17 = of(_e8, _e16);
    return _e17;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    uvec4 block = uvec4(0u);
    bool local_1 = false;
    bool local_2 = false;
    uint n_5 = b_params.info.x;
    if ((id_2.x >= (n_5 * n_5))) {
        return;
    }
    uint i_2 = (id_2.x / n_5);
    uint _e10 = id_2.x;
    uint j_2 = (_e10 - n_5 * (_e10 / n_5));
    if ((i_2 != j_2)) {
        S1_Number _e16 = radius_buf1_res_res(i_2);
        S1_Number _e17 = radius_buf1_res_res(j_2);
        S2_Two _e18 = center_buf0_res_res(j_2);
        S2_Two _e19 = center_buf0_res_res(i_2);
        S2_Two _e20 = plane_op_sub(_e18, _e19);
        S1_Number _e21 = length2_(_e20);
        S1_Number _e22 = zero();
        bool _e23 = op_less(_e22, _e21);
        if (_e23) {
            S1_Number _e26 = op_add(_e16, _e17);
            bool _e27 = op_less(_e21, _e26);
            local_1 = _e27;
        } else {
            local_1 = false;
        }
        bool _e29 = local_1;
        if (_e29) {
            S1_Number _e32 = op_sub(_e16, _e17);
            S1_Number _e33 = size_1(_e32);
            bool _e34 = op_less(_e33, _e21);
            local_2 = _e34;
        } else {
            local_2 = false;
        }
        bool _e36 = local_2;
        if (_e36) {
            S2_Two _e37 = plane_op_div(_e20, _e21);
            S1_Number _e38 = op_mul(_e21, _e21);
            S1_Number _e39 = op_mul(_e16, _e16);
            S1_Number _e40 = op_add(_e38, _e39);
            S1_Number _e41 = op_mul(_e17, _e17);
            S1_Number _e42 = op_sub(_e40, _e41);
            S1_Number _e43 = op_add(_e21, _e21);
            S1_Number _e44 = op_div(_e42, _e43);
            S2_Two _e45 = plane_op_mul(_e37, _e44);
            S2_Two _e46 = turned(_e37);
            S1_Number _e47 = op_mul(_e16, _e16);
            S1_Number _e48 = op_mul(_e44, _e44);
            S1_Number _e49 = op_sub(_e47, _e48);
            S1_Number _e50 = root(_e49);
            S2_Two _e51 = plane_op_mul(_e46, _e50);
            S2_Two _e53 = plane_op_add(_e45, _e51);
            int _e54 = angle_of(_e53);
            S2_Two _e56 = plane_op_sub(_e45, _e51);
            int _e57 = angle_of(_e56);
            block = uvec4(1u, uint(_e54), uint(_e57), 0u);
        }
    }
    uvec4 _e64 = block;
    b_blocks[id_2.x] = _e64;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uvec4 b_blocks[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two center_buf0_res_res_res(uint c_8) {
    uvec4 _e5 = b_input[(2u * c_8)];
    S2_Two _e6 = from(_e5);
    return _e6;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number radius_buf1_res_res_res(uint c_9) {
    uint _e8 = b_input[((2u * c_9) + 1u)].x;
    uint _e16 = b_input[((2u * c_9) + 1u)].y;
    S1_Number _e17 = of(_e8, _e16);
    return _e17;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool inside_buf2_res(uint circles_2, S2_Two p_2, S1_Number skin_2) {
    int c_10 = 0;
    bool local_11 = false;
    int c_end9_ = int(circles_2);
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e27 = c_10;
            c_10 = (_e27 + 1);
        }
        loop_init_5 = false;
        int _e6 = c_10;
        if ((_e6 < c_end9_)) {
        } else {
            break;
        }
        {
            int _e8 = c_10;
            S1_Number _e10 = radius_buf1_res_res_res(uint(_e8));
            S1_Number _e11 = op_sub(_e10, skin_2);
            int _e12 = c_10;
            S2_Two _e14 = center_buf0_res_res_res(uint(_e12));
            S2_Two _e15 = plane_op_sub(p_2, _e14);
            S1_Number _e16 = zero();
            bool _e17 = op_less(_e16, _e11);
            if (_e17) {
                S1_Number _e20 = dot2_(_e15, _e15);
                S1_Number _e21 = op_mul(_e11, _e11);
                bool _e22 = op_less(_e20, _e21);
                local_11 = _e22;
            } else {
                local_11 = false;
            }
            bool _e24 = local_11;
            if (_e24) {
                return true;
            }
        }
    }
    return false;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    uint next = 0u;
    uint cost_1 = 0u;
    bool local_3 = false;
    uint first = 0u;
    int first_angle = 0;
    int next_angle = 0;
    int e = 0;
    uint o = 0u;
    uint j = 0u;
    bool local_4 = false;
    int size = 0;
    bool free = true;
    int j_1 = 0;
    int s = 0;
    int x = 0;
    S2_Two middle = S2_Two(S1_Number(0u, 0u), S1_Number(0u, 0u));
    bool local_5 = false;
    Params params = b_params;
    uint i_2 = id_3.x;
    if ((i_2 >= params.info.z)) {
        return;
    }
    uint n_13_ = params.info.x;
    uint of_pairs = ((4u * n_13_) * (n_13_ - 1u));
    uvec4 node = b_nodes[((2u * i_2) + 1u)];
    uint _e21 = none();
    next = _e21;
    if ((node.z != 0u)) {
        uint _e31 = none();
        local_3 = (node.y != _e31);
    } else {
        local_3 = false;
    }
    bool _e34 = local_3;
    if (_e34) {
        uint circle_1 = node.y;
        int here = int(node.x);
        uint _e38 = none();
        first = _e38;
        uint of_others = ((n_13_ - 1u) * 4u);
        int e_end10_ = int((of_others + (2u * params.info.y)));
        bool loop_init_6 = true;
        while(true) {
            if (!loop_init_6) {
                int _e173 = e;
                e = (_e173 + 1);
            }
            loop_init_6 = false;
            int _e56 = e;
            if ((_e56 < e_end10_)) {
            } else {
                break;
            }
            {
                o = 0u;
                int _e60 = e;
                if ((uint(_e60) < of_others)) {
                    int _e63 = e;
                    j = (uint(_e63) / 4u);
                    uint _e68 = j;
                    if ((_e68 >= circle_1)) {
                        uint _e70 = j;
                        j = (_e70 + 1u);
                    }
                    uint _e73 = j;
                    uint i_11_ = min(circle_1, _e73);
                    uint _e75 = j;
                    uint j_12_ = max(circle_1, _e75);
                    int _e91 = e;
                    uint _e92 = uint(_e91);
                    o = ((2u * (((((i_11_ * n_13_) - ((i_11_ * (i_11_ + 1u)) / 2u)) + ((j_12_ - i_11_) - 1u)) * 4u) + (_e92 - 4u * (_e92 / 4u)))) + ((circle_1 == i_11_) ? 0u : 1u));
                } else {
                    int _e102 = e;
                    uint t_2 = (uint(_e102) - of_others);
                    o = ((of_pairs + ((((t_2 / 2u) * n_13_) + circle_1) * 2u)) + (t_2 - 2u * (t_2 / 2u)));
                }
                uint _e117 = o;
                uvec4 other_1 = b_nodes[((2u * _e117) + 1u)];
                uint _e129 = o;
                if ((((other_1.z == 0u) || (other_1.y != circle_1)) || (_e129 == i_2))) {
                    continue;
                }
                int angle_2 = int(other_1.x);
                uint _e134 = first;
                uint _e135 = none();
                int _e137 = first_angle;
                int _e140 = first_angle;
                uint _e142 = o;
                uint _e143 = first;
                if ((((_e134 == _e135) || (angle_2 < _e137)) || ((angle_2 == _e140) && (_e142 < _e143)))) {
                    uint _e147 = o;
                    first = _e147;
                    first_angle = angle_2;
                }
                uint _e150 = o;
                if (((angle_2 > here) || ((angle_2 == here) && (_e150 > i_2)))) {
                    uint _e156 = next;
                    uint _e157 = none();
                    int _e159 = next_angle;
                    int _e162 = next_angle;
                    uint _e164 = o;
                    uint _e165 = next;
                    local_4 = (((_e156 == _e157) || (angle_2 < _e159)) || ((angle_2 == _e162) && (_e164 < _e165)));
                } else {
                    local_4 = false;
                }
                bool _e170 = local_4;
                if (_e170) {
                    uint _e171 = o;
                    next = _e171;
                    next_angle = angle_2;
                }
            }
        }
        uint _e175 = first;
        uint _e176 = none();
        if ((_e175 != _e176)) {
            int _e178 = next_angle;
            size = (_e178 - here);
            uint _e181 = next;
            uint _e182 = none();
            if ((_e181 == _e182)) {
                uint _e184 = first;
                next = _e184;
                int _e185 = first_angle;
                size = ((_e185 - here) + 65536);
            }
            int j_end14_ = int(n_13_);
            bool loop_init_7 = true;
            while(true) {
                if (!loop_init_7) {
                    int _e243 = j_1;
                    j_1 = (_e243 + 1);
                }
                loop_init_7 = false;
                int _e194 = j_1;
                if ((_e194 < j_end14_)) {
                } else {
                    break;
                }
                {
                    bool _e196 = free;
                    if (!(_e196)) {
                        break;
                    }
                    int _e198 = j_1;
                    if ((uint(_e198) == circle_1)) {
                        continue;
                    }
                    int _e203 = j_1;
                    uvec4 block_1 = b_blocks[((circle_1 * n_13_) + uint(_e203))];
                    if ((block_1.x == 0u)) {
                        continue;
                    }
                    s = 0;
                    bool loop_init_8 = true;
                    while(true) {
                        if (!loop_init_8) {
                            int _e240 = s;
                            s = (_e240 + 1);
                        }
                        loop_init_8 = false;
                        int _e214 = s;
                        if ((_e214 < 2)) {
                        } else {
                            break;
                        }
                        {
                            int _e218 = s;
                            x = (int(((_e218 == 0) ? block_1.y : block_1.z)) - here);
                            int _e225 = x;
                            if ((_e225 < 0)) {
                                int _e228 = x;
                                x = (_e228 + 65536);
                            }
                            int _e231 = x;
                            int _e234 = x;
                            int _e235 = size;
                            if (((_e231 > 0) && (_e234 < _e235))) {
                                free = false;
                            }
                        }
                    }
                }
            }
            S2_Two _e245 = center_buf0_res_res_res(circle_1);
            S1_Number _e246 = radius_buf1_res_res_res(circle_1);
            bool _e247 = free;
            if (_e247) {
                uvec4 _e252 = b_nodes[(2u * i_2)];
                S2_Two _e253 = from(_e252);
                S2_Two _e254 = plane_op_sub(_e253, _e245);
                uint _e257 = next;
                uvec4 _e260 = b_nodes[(2u * _e257)];
                S2_Two _e261 = from(_e260);
                S2_Two _e262 = plane_op_sub(_e261, _e245);
                S2_Two _e263 = plane_op_add(_e254, _e262);
                middle = _e263;
                int _e265 = size;
                if (!((_e265 == 32768))) {
                    S2_Two _e271 = middle;
                    S2_Two _e272 = middle;
                    S1_Number _e273 = dot2_(_e271, _e272);
                    bool _e274 = is_zero(_e273);
                    local_5 = _e274;
                } else {
                    local_5 = true;
                }
                bool _e276 = local_5;
                if (_e276) {
                    S2_Two _e277 = turned(_e254);
                    middle = _e277;
                } else {
                    int _e278 = size;
                    if ((_e278 > 32768)) {
                        S1_Number _e281 = zero();
                        S1_Number _e282 = zero();
                        S2_Two _e283 = two(_e281, _e282);
                        S2_Two _e284 = middle;
                        S2_Two _e285 = plane_op_sub(_e283, _e284);
                        middle = _e285;
                    }
                }
                S2_Two _e286 = middle;
                S1_Number _e287 = length2_(_e286);
                S1_Number _e288 = zero();
                bool _e289 = op_less(_e288, _e287);
                if (_e289) {
                    S2_Two _e290 = middle;
                    S1_Number _e291 = op_div(_e246, _e287);
                    S2_Two _e292 = plane_op_mul(_e290, _e291);
                    S2_Two _e293 = plane_op_add(_e245, _e292);
                    S1_Number _e298 = of(params.skin.x, params.skin.y);
                    bool _e299 = inside_buf2_res(n_13_, _e293, _e298);
                    if (_e299) {
                        free = false;
                    }
                }
            }
            bool _e301 = free;
            if (_e301) {
                int _e302 = size;
                int _e304 = size;
                S1_Number _e308 = of(uint(_e302), uint((_e304 >> 31u)));
                S1_Number _e309 = op_mul(_e246, _e308);
                S1_Number _e312 = of(411775u, 0u);
                S1_Number _e313 = op_mul(_e309, _e312);
                uint _e314 = cost_of(_e313);
                cost_1 = _e314;
            }
        }
    }
    uint _e319 = next;
    b_out[(2u * i_2)] = _e319;
    uint _e326 = cost_1;
    b_out[((2u * i_2) + 1u)] = _e326;
    return;
}

)")};

inline Kernel points() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45}), 2};
}

inline Kernel lines() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 6, 9, 7, 15, 10, 13, 14, 18, 16, 24, 25, 26, 27, 17, 20, 28, 29, 31, 11, 12, 50, 34, 22, 35, 38, 36, 51, 19, 52, 23, 30, 46, 47, 53, 54}),
            joined(kGlsl, {0, 46, 47, 48, 3, 4, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 30, 31, 32, 33, 35, 49, 50, 51, 52, 53}), 3};
}

inline Kernel crossings() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 6, 7, 9, 10, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 11, 12, 32, 33, 34, 35, 40, 36, 37, 41, 42, 43, 44, 38, 46, 47, 55}),
            joined(kGlsl, {0, 46, 54, 3, 4, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 37, 38, 39, 40, 41, 55, 56, 57}), 2};
}

inline Kernel arcs() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 6, 8, 56, 9, 7, 15, 10, 13, 14, 18, 38, 41, 16, 24, 25, 26, 27, 17, 20, 28, 29, 37, 11, 12, 19, 21, 22, 23, 30, 31, 36, 33, 34, 35, 51, 46, 47, 57, 58}),
            joined(kGlsl, {0, 46, 47, 58, 59, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 30, 31, 32, 33, 34, 35, 38, 49, 60, 61, 62, 63}), 4};
}

} // namespace nemi::compute::circles
