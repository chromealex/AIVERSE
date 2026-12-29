// Made by tools/fledge/shaders.py from umbra.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::umbra {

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
    uint4 count;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number whole(int n) {
    return S1_Number{float(n)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three three(S1_Number x, S1_Number y, S1_Number z) {
    return S1_Three{x, y, z};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_sub(S1_Number a, S1_Number b) {
    return S1_Number{a.v - b.v};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three number_op_sub(S1_Three a, S1_Three b) {
    return three(op_sub(a.x, b.x), op_sub(a.y, b.y), op_sub(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_mul(S1_Number a, S1_Number b) {
    return S1_Number{a.v * b.v};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number cross2(S1_Three a, S1_Three b) {
    return op_sub(op_mul(a.x, b.y), op_mul(a.y, b.x));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool op_less(S1_Number a, S1_Number b) {
    return a.v < b.v;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_neg(S1_Number a) {
    return S1_Number{-a.v};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_add(S1_Number a, S1_Number b) {
    return S1_Number{a.v + b.v};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number size(S1_Number a) {
    if (op_less(a, whole(0))) {
        return op_neg(a);
    }
    return a;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool edge(S1_Three a, S1_Three b, S1_Three foot, S1_Number radius, bool turned) {
    S1_Three d = number_op_sub(b, a);
    S1_Number side = cross2(d, number_op_sub(foot, a));
    if (turned) {
        side = op_neg(side);
    }
    return !op_less(side, op_mul(op_add(size(d.x), size(d.y)), radius));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool fits(S1_Three a, S1_Three b, S1_Three c, S1_Three foot, S1_Number radius, bool turned) {
    return (edge(a, b, foot, radius, turned) && edge(b, c, foot, radius, turned)) && edge(c, a, foot, radius, turned);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three number_op_add(S1_Three a, S1_Three b) {
    return three(op_add(a.x, b.x), op_add(a.y, b.y), op_add(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three number_op_mul(S1_Three a, S1_Number n) {
    return three(op_mul(a.x, n), op_mul(a.y, n), op_mul(a.z, n));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf0(const device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_buf1(device uint* words, uint k, S1_Number a) {
    float v = a.v;
    words[k] = as_type<uint>(v);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three point_buf2(const device uint* words, uint k) {
    return three(load_buf0(words, k), load_buf0(words, k + 1u), whole(0));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three moved_buf3(const device uint* words, uint n) {
    S1_Number zero = whole(0);
    S1_Three a = point_buf2(words, n);
    S1_Three b = point_buf2(words, n + 2u);
    S1_Three c = point_buf2(words, n + 4u);
    S1_Three x = point_buf2(words, n + 6u);
    S1_Three y = point_buf2(words, n + 8u);
    S1_Three z = point_buf2(words, n + 10u);
    S1_Three foot = point_buf2(words, n + 12u);
    S1_Number radius = load_buf0(words, n + 14u);
    S1_Three e = number_op_sub(b, a);
    S1_Three f = number_op_sub(c, a);
    S1_Number area = cross2(e, f);
    bool turned = op_less(area, zero);
    S1_Three none = three(zero, zero, zero);
    if ((op_less(cross2(number_op_sub(y, x), number_op_sub(z, x)), zero) != turned) || (!fits(a, b, c, foot, radius, turned))) {
        return none;
    }
    S1_Number u = op_div(cross2(number_op_sub(foot, a), f), area);
    S1_Number v = op_div(cross2(e, number_op_sub(foot, a)), area);
    S1_Three d = number_op_sub(x, a);
    S1_Three way = number_op_add(number_op_add(d, number_op_mul(number_op_sub(number_op_sub(y, b), d), u)), number_op_mul(number_op_sub(number_op_sub(z, c), d), v));
    if (!fits(x, y, z, number_op_add(foot, way), radius, turned)) {
        return none;
    }
    return three(way.x, way.y, whole(1));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store3_buf4(device uint* words, uint k, S1_Three a) {
    store_buf1(words, k * 3u, a.x);
    store_buf1(words, (k * 3u) + 1u, a.y);
    store_buf1(words, (k * 3u) + 2u, a.z);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* triangles [[buffer(0)]], device uint* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.count.x) {
        return;
    }
    if (params.count.y != 0u) {
        store3_buf4(out, id.x, moved_buf3(triangles, id.x * 15u));
        return;
    }
    uint k = id.x * 12u;
    S1_Number light_x = load_buf0(triangles, k);
    S1_Number light_z = load_buf0(triangles, k + 1u);
    S1_Number height = load_buf0(triangles, k + 2u);
    for (int j = 0, j_end1 = 3; j < j_end1; j++) {
        uint at = (k + 3u) + (uint(j) * 3u);
        S1_Number scale = op_div(height, load_buf0(triangles, at + 2u));
        store_buf1(out, (id.x * 6u) + (uint(j) * 2u), op_add(light_x, op_mul(load_buf0(triangles, at), scale)));
        store_buf1(out, ((id.x * 6u) + (uint(j) * 2u)) + 1u, op_add(light_z, op_mul(load_buf0(triangles, at + 1u), scale)));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_add(S1_Number a, S1_Number b) {
    uint low = a.low + b.low;
    return _number(low, (a.high + b.high) + select(uint(0), uint(1), low < a.low));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf0(const device uint* words, uint k) {
    return _number(words[k * 2u], words[(k * 2u) + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_buf1(device uint* words, uint k, S1_Number a) {
    words[k * 2u] = a.low;
    words[(k * 2u) + 1u] = a.high;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* triangles [[buffer(0)]], device uint* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.count.x) {
        return;
    }
    if (params.count.y != 0u) {
        store3_buf4(out, id.x, moved_buf3(triangles, id.x * 15u));
        return;
    }
    uint k = id.x * 12u;
    S1_Number light_x = load_buf0(triangles, k);
    S1_Number light_z = load_buf0(triangles, k + 1u);
    S1_Number height = load_buf0(triangles, k + 2u);
    for (int j = 0, j_end2 = 3; j < j_end2; j++) {
        uint at = (k + 3u) + (uint(j) * 3u);
        S1_Number scale = op_div(height, load_buf0(triangles, at + 2u));
        store_buf1(out, (id.x * 6u) + (uint(j) * 2u), op_add(light_x, op_mul(load_buf0(triangles, at), scale)));
        store_buf1(out, ((id.x * 6u) + (uint(j) * 2u)) + 1u, op_add(light_z, op_mul(load_buf0(triangles, at + 1u), scale)));
    }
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
    uvec4 count;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number whole(int n) {
    return S1_Number(float(n));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three three(S1_Number x, S1_Number y, S1_Number z) {
    return S1_Three(x, y, z);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_sub(S1_Number a, S1_Number b) {
    return S1_Number((a.v - b.v));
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
NEMI_COMPUTE_GLSL(R"(S1_Number op_mul(S1_Number a_2, S1_Number b_2) {
    return S1_Number((a_2.v * b_2.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number cross2_(S1_Three a_3, S1_Three b_3) {
    S1_Number _e4 = op_mul(a_3.x, b_3.y);
    S1_Number _e7 = op_mul(a_3.y, b_3.x);
    S1_Number _e8 = op_sub(_e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Number a_4, S1_Number b_4) {
    return (a_4.v < b_4.v);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_neg(S1_Number a_5) {
    return S1_Number(-(a_5.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_add(S1_Number a_6, S1_Number b_5) {
    return S1_Number((a_6.v + b_5.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number size(S1_Number a_7) {
    S1_Number _e2 = whole(0);
    bool _e3 = op_less(a_7, _e2);
    if (_e3) {
        S1_Number _e4 = op_neg(a_7);
        return _e4;
    }
    return a_7;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool edge(S1_Three a_8, S1_Three b_6, S1_Three foot, S1_Number radius, bool turned) {
    S1_Number side = S1_Number(0.0);
    S1_Three _e5 = number_op_sub(b_6, a_8);
    S1_Three _e6 = number_op_sub(foot, a_8);
    S1_Number _e7 = cross2_(_e5, _e6);
    side = _e7;
    if (turned) {
        S1_Number _e9 = side;
        S1_Number _e10 = op_neg(_e9);
        side = _e10;
    }
    S1_Number _e11 = side;
    S1_Number _e13 = size(_e5.x);
    S1_Number _e15 = size(_e5.y);
    S1_Number _e16 = op_add(_e13, _e15);
    S1_Number _e17 = op_mul(_e16, radius);
    bool _e18 = op_less(_e11, _e17);
    return !(_e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool fits(S1_Three a_9, S1_Three b_7, S1_Three c, S1_Three foot_1, S1_Number radius_1, bool turned_1) {
    bool local = false;
    bool local_1 = false;
    bool _e6 = edge(a_9, b_7, foot_1, radius_1, turned_1);
    if (_e6) {
        bool _e9 = edge(b_7, c, foot_1, radius_1, turned_1);
        local = _e9;
    } else {
        local = false;
    }
    bool _e11 = local;
    if (_e11) {
        bool _e14 = edge(c, a_9, foot_1, radius_1, turned_1);
        local_1 = _e14;
    } else {
        local_1 = false;
    }
    bool _e16 = local_1;
    return _e16;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_div(S1_Number a_10, S1_Number b_8) {
    if ((b_8.v == 0.0)) {
        if ((a_10.v >= 0.0)) {
            return S1_Number(3.402823e38);
        }
        return S1_Number(-3.402823e38);
    }
    return S1_Number((a_10.v / b_8.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three number_op_add(S1_Three a_11, S1_Three b_9) {
    S1_Number _e4 = op_add(a_11.x, b_9.x);
    S1_Number _e7 = op_add(a_11.y, b_9.y);
    S1_Number _e10 = op_add(a_11.z, b_9.z);
    S1_Three _e11 = three(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three number_op_mul(S1_Three a_12, S1_Number n_1) {
    S1_Number _e3 = op_mul(a_12.x, n_1);
    S1_Number _e5 = op_mul(a_12.y, n_1);
    S1_Number _e7 = op_mul(a_12.z, n_1);
    S1_Three _e8 = three(_e3, _e5, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf0_(uint k) {
    uint _e3 = b_triangles[k];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf1_(uint k_1, S1_Number a_13) {
    float v = a_13.v;
    b_out[k_1] = floatBitsToUint(v);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three point_buf2_(uint k_2) {
    S1_Number _e1 = load_buf0_(k_2);
    S1_Number _e4 = load_buf0_((k_2 + 1u));
    S1_Number _e6 = whole(0);
    S1_Three _e7 = three(_e1, _e4, _e6);
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three moved_buf3_(uint n_2) {
    bool local_2 = false;
    S1_Number _e2 = whole(0);
    S1_Three _e3 = point_buf2_(n_2);
    S1_Three _e6 = point_buf2_((n_2 + 2u));
    S1_Three _e9 = point_buf2_((n_2 + 4u));
    S1_Three _e12 = point_buf2_((n_2 + 6u));
    S1_Three _e15 = point_buf2_((n_2 + 8u));
    S1_Three _e18 = point_buf2_((n_2 + 10u));
    S1_Three _e21 = point_buf2_((n_2 + 12u));
    S1_Number _e24 = load_buf0_((n_2 + 14u));
    S1_Three _e25 = number_op_sub(_e6, _e3);
    S1_Three _e26 = number_op_sub(_e9, _e3);
    S1_Number _e27 = cross2_(_e25, _e26);
    bool _e28 = op_less(_e27, _e2);
    S1_Three _e29 = three(_e2, _e2, _e2);
    S1_Three _e30 = number_op_sub(_e15, _e12);
    S1_Three _e31 = number_op_sub(_e18, _e12);
    S1_Number _e32 = cross2_(_e30, _e31);
    bool _e33 = op_less(_e32, _e2);
    if (!((_e33 != _e28))) {
        bool _e38 = fits(_e3, _e6, _e9, _e21, _e24, _e28);
        local_2 = !(_e38);
    } else {
        local_2 = true;
    }
    bool _e41 = local_2;
    if (_e41) {
        return _e29;
    }
    S1_Three _e42 = number_op_sub(_e21, _e3);
    S1_Number _e43 = cross2_(_e42, _e26);
    S1_Number _e44 = op_div(_e43, _e27);
    S1_Three _e45 = number_op_sub(_e21, _e3);
    S1_Number _e46 = cross2_(_e25, _e45);
    S1_Number _e47 = op_div(_e46, _e27);
    S1_Three _e48 = number_op_sub(_e12, _e3);
    S1_Three _e49 = number_op_sub(_e15, _e6);
    S1_Three _e50 = number_op_sub(_e49, _e48);
    S1_Three _e51 = number_op_mul(_e50, _e44);
    S1_Three _e52 = number_op_add(_e48, _e51);
    S1_Three _e53 = number_op_sub(_e18, _e9);
    S1_Three _e54 = number_op_sub(_e53, _e48);
    S1_Three _e55 = number_op_mul(_e54, _e47);
    S1_Three _e56 = number_op_add(_e52, _e55);
    S1_Three _e57 = number_op_add(_e21, _e56);
    bool _e58 = fits(_e12, _e15, _e18, _e57, _e24, _e28);
    if (!(_e58)) {
        return _e29;
    }
    S1_Number _e63 = whole(1);
    S1_Three _e64 = three(_e56.x, _e56.y, _e63);
    return _e64;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store3_buf4_(uint k_3, S1_Three a_14) {
    store_buf1_((k_3 * 3u), a_14.x);
    store_buf1_(((k_3 * 3u) + 1u), a_14.y);
    store_buf1_(((k_3 * 3u) + 2u), a_14.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    int j = 0;
    Params params = b_params;
    if ((id.x >= params.count.x)) {
        return;
    }
    if ((params.count.y != 0u)) {
        S1_Three _e15 = moved_buf3_((id.x * 15u));
        store3_buf4_(id.x, _e15);
        return;
    }
    uint k_4 = (id.x * 12u);
    S1_Number _e19 = load_buf0_(k_4);
    S1_Number _e22 = load_buf0_((k_4 + 1u));
    S1_Number _e25 = load_buf0_((k_4 + 2u));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e69 = j;
            j = (_e69 + 1);
        }
        loop_init = false;
        int _e29 = j;
        if ((_e29 < 3)) {
        } else {
            break;
        }
        {
            int _e33 = j;
            uint at = ((k_4 + 3u) + (uint(_e33) * 3u));
            S1_Number _e40 = load_buf0_((at + 2u));
            S1_Number _e41 = op_div(_e25, _e40);
            int _e45 = j;
            S1_Number _e50 = load_buf0_(at);
            S1_Number _e51 = op_mul(_e50, _e41);
            S1_Number _e52 = op_add(_e19, _e51);
            store_buf1_(((id.x * 6u) + (uint(_e45) * 2u)), _e52);
            int _e56 = j;
            S1_Number _e65 = load_buf0_((at + 1u));
            S1_Number _e66 = op_mul(_e65, _e41);
            S1_Number _e67 = op_add(_e22, _e66);
            store_buf1_((((id.x * 6u) + (uint(_e56) * 2u)) + 1u), _e67);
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
    uvec4 count;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_triangles[]; };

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
NEMI_COMPUTE_GLSL(R"(S1_Number op_sub(S1_Number a, S1_Number b) {
    S1_Number _e15 = _number((a.low - b.low), ((a.high - b.high) - ((a.low < b.low) ? 1u : 0u)));
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _negative(S1_Number a_2) {
    return (int(a_2.high) < 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_neg(S1_Number a_3) {
    S1_Number _e3 = _number(0u, 0u);
    S1_Number _e4 = op_sub(_e3, a_3);
    return _e4;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _size(S1_Number a_4) {
    bool _e1 = _negative(a_4);
    if (_e1) {
        S1_Number _e2 = op_neg(a_4);
        return _e2;
    }
    return a_4;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide product_u32_(uint a_5, uint b_2) {
    uint a0_ = (a_5 & 65535u);
    uint a1_ = (a_5 >> 16u);
    uint b0_ = (b_2 & 65535u);
    uint b1_ = (b_2 >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S2_Wide(((p00_ & 65535u) | (middle << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint _carry(uint sum, uint part) {
    return ((sum < part) ? 1u : 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _zero(S1_Number a_6) {
    return ((a_6.low | a_6.high) == 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_add(S1_Number a_7, S1_Number b_3) {
    uint low_1 = (a_7.low + b_3.low);
    S1_Number _e14 = _number(low_1, ((a_7.high + b_3.high) + ((low_1 < a_7.low) ? 1u : 0u)));
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _below(S1_Number a_8, S1_Number b_4) {
    if ((a_8.high != b_4.high)) {
        return (a_8.high < b_4.high);
    }
    return (a_8.low < b_4.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_mul(S1_Number a_9, S1_Number b_5) {
    uint r1_ = 0u;
    S1_Number out_ = S1_Number(0u, 0u);
    uint top = 0u;
    S1_Number _e2 = _size(a_9);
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
    bool _e39 = _negative(a_9);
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
NEMI_COMPUTE_GLSL(R"(S1_Number cross2_(S1_Three a_10, S1_Three b_6) {
    S1_Number _e4 = op_mul(a_10.x, b_6.y);
    S1_Number _e7 = op_mul(a_10.y, b_6.x);
    S1_Number _e8 = op_sub(_e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Number a_11, S1_Number b_7) {
    if ((a_11.high != b_7.high)) {
        return (int(a_11.high) < int(b_7.high));
    }
    return (a_11.low < b_7.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number size(S1_Number a_12) {
    S1_Number _e2 = whole(0);
    bool _e3 = op_less(a_12, _e2);
    if (_e3) {
        S1_Number _e4 = op_neg(a_12);
        return _e4;
    }
    return a_12;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool edge(S1_Three a_13, S1_Three b_8, S1_Three foot, S1_Number radius, bool turned) {
    S1_Number side = S1_Number(0u, 0u);
    S1_Three _e5 = number_op_sub(b_8, a_13);
    S1_Three _e6 = number_op_sub(foot, a_13);
    S1_Number _e7 = cross2_(_e5, _e6);
    side = _e7;
    if (turned) {
        S1_Number _e9 = side;
        S1_Number _e10 = op_neg(_e9);
        side = _e10;
    }
    S1_Number _e11 = side;
    S1_Number _e13 = size(_e5.x);
    S1_Number _e15 = size(_e5.y);
    S1_Number _e16 = op_add(_e13, _e15);
    S1_Number _e17 = op_mul(_e16, radius);
    bool _e18 = op_less(_e11, _e17);
    return !(_e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool fits(S1_Three a_14, S1_Three b_9, S1_Three c, S1_Three foot_1, S1_Number radius_1, bool turned_1) {
    bool local = false;
    bool local_1 = false;
    bool _e6 = edge(a_14, b_9, foot_1, radius_1, turned_1);
    if (_e6) {
        bool _e9 = edge(b_9, c, foot_1, radius_1, turned_1);
        local = _e9;
    } else {
        local = false;
    }
    bool _e11 = local;
    if (_e11) {
        bool _e14 = edge(c, a_14, foot_1, radius_1, turned_1);
        local_1 = _e14;
    } else {
        local_1 = false;
    }
    bool _e16 = local_1;
    return _e16;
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
            int b_13 = (63 - _e15);
            bit = 0u;
            if ((b_13 >= 32)) {
                bit = ((n_1.high >> uint(uint((b_13 - 32)))) & 1u);
            } else {
                bit = ((n_1.low >> uint(uint(b_13))) & 1u);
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
    S1_Number _e85 = r;
    return S1_Parts(_e84, _e85);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Parts _divide_signed(S1_Number a_15, S1_Number b_10) {
    S1_Number q_1 = S1_Number(0u, 0u);
    S1_Number r_1 = S1_Number(0u, 0u);
    S1_Number _e2 = _size(a_15);
    S1_Number _e3 = _size(b_10);
    S1_Parts _e4 = _divide(_e2, _e3);
    q_1 = _e4.q;
    r_1 = _e4.r;
    bool _e9 = _negative(a_15);
    bool _e10 = _negative(b_10);
    if ((_e9 != _e10)) {
        S1_Number _e12 = q_1;
        S1_Number _e13 = op_neg(_e12);
        q_1 = _e13;
    }
    bool _e14 = _negative(a_15);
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
NEMI_COMPUTE_GLSL(R"(S1_Number _up16_(S1_Number a_16) {
    S1_Number _e11 = _number((a_16.low << 16u), ((a_16.high << 16u) | (a_16.low >> 16u)));
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_div(S1_Number a_17, S1_Number b_11) {
    bool _e2 = _zero(b_11);
    if (_e2) {
        bool _e3 = _negative(a_17);
        if (_e3) {
            S1_Number _e6 = _number(0u, 2147483648u);
            return _e6;
        }
        S1_Number _e9 = _number(4294967295u, 2147483647u);
        return _e9;
    }
    S1_Parts _e10 = _divide_signed(a_17, b_11);
    S1_Number _e12 = _up16_(_e10.r);
    S1_Parts _e13 = _divide_signed(_e12, b_11);
    S1_Number _e15 = _up16_(_e10.q);
    S1_Number _e17 = op_add(_e15, _e13.q);
    return _e17;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three number_op_add(S1_Three a_18, S1_Three b_12) {
    S1_Number _e4 = op_add(a_18.x, b_12.x);
    S1_Number _e7 = op_add(a_18.y, b_12.y);
    S1_Number _e10 = op_add(a_18.z, b_12.z);
    S1_Three _e11 = three(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three number_op_mul(S1_Three a_19, S1_Number n_2) {
    S1_Number _e3 = op_mul(a_19.x, n_2);
    S1_Number _e5 = op_mul(a_19.y, n_2);
    S1_Number _e7 = op_mul(a_19.z, n_2);
    S1_Three _e8 = three(_e3, _e5, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf0_(uint k) {
    uint _e5 = b_triangles[(k * 2u)];
    uint _e12 = b_triangles[((k * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf1_(uint k_1, S1_Number a_20) {
    b_out[(k_1 * 2u)] = a_20.low;
    b_out[((k_1 * 2u) + 1u)] = a_20.high;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three moved_buf3_(uint n_3) {
    bool local_2 = false;
    S1_Number _e2 = whole(0);
    S1_Three _e3 = point_buf2_(n_3);
    S1_Three _e6 = point_buf2_((n_3 + 2u));
    S1_Three _e9 = point_buf2_((n_3 + 4u));
    S1_Three _e12 = point_buf2_((n_3 + 6u));
    S1_Three _e15 = point_buf2_((n_3 + 8u));
    S1_Three _e18 = point_buf2_((n_3 + 10u));
    S1_Three _e21 = point_buf2_((n_3 + 12u));
    S1_Number _e24 = load_buf0_((n_3 + 14u));
    S1_Three _e25 = number_op_sub(_e6, _e3);
    S1_Three _e26 = number_op_sub(_e9, _e3);
    S1_Number _e27 = cross2_(_e25, _e26);
    bool _e28 = op_less(_e27, _e2);
    S1_Three _e29 = three(_e2, _e2, _e2);
    S1_Three _e30 = number_op_sub(_e15, _e12);
    S1_Three _e31 = number_op_sub(_e18, _e12);
    S1_Number _e32 = cross2_(_e30, _e31);
    bool _e33 = op_less(_e32, _e2);
    if (!((_e33 != _e28))) {
        bool _e38 = fits(_e3, _e6, _e9, _e21, _e24, _e28);
        local_2 = !(_e38);
    } else {
        local_2 = true;
    }
    bool _e41 = local_2;
    if (_e41) {
        return _e29;
    }
    S1_Three _e42 = number_op_sub(_e21, _e3);
    S1_Number _e43 = cross2_(_e42, _e26);
    S1_Number _e44 = op_div(_e43, _e27);
    S1_Three _e45 = number_op_sub(_e21, _e3);
    S1_Number _e46 = cross2_(_e25, _e45);
    S1_Number _e47 = op_div(_e46, _e27);
    S1_Three _e48 = number_op_sub(_e12, _e3);
    S1_Three _e49 = number_op_sub(_e15, _e6);
    S1_Three _e50 = number_op_sub(_e49, _e48);
    S1_Three _e51 = number_op_mul(_e50, _e44);
    S1_Three _e52 = number_op_add(_e48, _e51);
    S1_Three _e53 = number_op_sub(_e18, _e9);
    S1_Three _e54 = number_op_sub(_e53, _e48);
    S1_Three _e55 = number_op_mul(_e54, _e47);
    S1_Three _e56 = number_op_add(_e52, _e55);
    S1_Three _e57 = number_op_add(_e21, _e56);
    bool _e58 = fits(_e12, _e15, _e18, _e57, _e24, _e28);
    if (!(_e58)) {
        return _e29;
    }
    S1_Number _e63 = whole(1);
    S1_Three _e64 = three(_e56.x, _e56.y, _e63);
    return _e64;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store3_buf4_(uint k_3, S1_Three a_21) {
    store_buf1_((k_3 * 3u), a_21.x);
    store_buf1_(((k_3 * 3u) + 1u), a_21.y);
    store_buf1_(((k_3 * 3u) + 2u), a_21.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    int j = 0;
    Params params = b_params;
    if ((id.x >= params.count.x)) {
        return;
    }
    if ((params.count.y != 0u)) {
        S1_Three _e15 = moved_buf3_((id.x * 15u));
        store3_buf4_(id.x, _e15);
        return;
    }
    uint k_4 = (id.x * 12u);
    S1_Number _e19 = load_buf0_(k_4);
    S1_Number _e22 = load_buf0_((k_4 + 1u));
    S1_Number _e25 = load_buf0_((k_4 + 2u));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e69 = j;
            j = (_e69 + 1);
        }
        loop_init_1 = false;
        int _e29 = j;
        if ((_e29 < 3)) {
        } else {
            break;
        }
        {
            int _e33 = j;
            uint at = ((k_4 + 3u) + (uint(_e33) * 3u));
            S1_Number _e40 = load_buf0_((at + 2u));
            S1_Number _e41 = op_div(_e25, _e40);
            int _e45 = j;
            S1_Number _e50 = load_buf0_(at);
            S1_Number _e51 = op_mul(_e50, _e41);
            S1_Number _e52 = op_add(_e19, _e51);
            store_buf1_(((id.x * 6u) + (uint(_e45) * 2u)), _e52);
            int _e56 = j;
            S1_Number _e65 = load_buf0_((at + 1u));
            S1_Number _e66 = op_mul(_e65, _e41);
            S1_Number _e67 = op_add(_e22, _e66);
            store_buf1_((((id.x * 6u) + (uint(_e56) * 2u)) + 1u), _e67);
        }
    }
    return;
}

)")};

inline Kernel shadows(bool exact) {
    if (exact)
        return {joined(kMetal, {0, 25, 2, 26, 27, 3, 28, 29, 5, 30, 7, 31, 32, 33, 34, 35, 36, 37, 38, 39, 9, 40, 13, 14, 15, 41, 42, 43, 44, 17, 18, 45, 46, 21, 22, 23, 47}),
            joined(kGlsl, {0, 25, 2, 3, 26, 27, 5, 28, 7, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 21, 51, 52, 53}), 2};
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24}), 2};
}

} // namespace nemi::compute::umbra
