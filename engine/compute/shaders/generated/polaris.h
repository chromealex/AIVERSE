// Made by tools/fledge/shaders.py from polaris.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::polaris {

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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three three(S1_Number x, S1_Number y, S1_Number z) {
    return S1_Three{x, y, z};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_sub(S1_Number a, S1_Number b) {
    return S1_Number{a.v - b.v};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number whole(int n) {
    return S1_Number{float(n)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_add(S1_Number a, S1_Number b) {
    return S1_Number{a.v + b.v};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_mul(S1_Number a, S1_Number b) {
    return S1_Number{a.v * b.v};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number dot3(S1_Three a, S1_Three b) {
    return op_add(op_add(op_mul(a.x, b.x), op_mul(a.y, b.y)), op_mul(a.z, b.z));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number size(S1_Number a) {
    if (op_less(a, whole(0))) {
        return op_neg(a);
    }
    return a;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number part(S1_Number x, S1_Number gain, S1_Number limit) {
    S1_Number zero = whole(0);
    S1_Number force = op_mul(size(x), gain);
    if (op_less(x, zero) != op_less(limit, zero)) {
        return op_neg(force);
    }
    return force;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf2(const device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* pairs [[buffer(0)]], device uint* forces [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.count.x) {
        return;
    }
    uint k = id.x * 7u;
    S1_Number radius = load_buf2(pairs, k + 3u);
    S1_Number limit = load_buf2(pairs, k + 4u);
    S1_Number x = op_div(load_buf2(pairs, k), radius);
    S1_Number y = op_div(load_buf2(pairs, k + 1u), radius);
    S1_Number z = op_div(load_buf2(pairs, k + 2u), radius);
    S1_Three way = three(x, y, z);
    S1_Number near = op_sub(op_div(whole(8191), whole(8192)), dot3(way, way));
    S1_Three force = three(whole(0), whole(0), whole(0));
    if (op_less(whole(0), near)) {
        S1_Number answer = op_mul(load_buf2(pairs, k + 5u), load_buf2(pairs, k + 6u));
        S1_Number gain = op_mul(op_mul(size(limit), answer), op_add(near, near));
        force = three(part(x, gain, limit), part(y, gain, limit), part(z, gain, limit));
    }
    store3_buf1(forces, id.x, force);
}

)"),
NEMI_MSL_SOURCE(R"(struct S1_Number {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1__Parts {
    S1_Number q;
    S1_Number r;
};

)"),
NEMI_MSL_SOURCE(R"(struct S2_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number _number(uint low, uint high) {
    return S1_Number{low, high};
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
    S1__Parts part_var = _divide_signed(_up16(first.r), b);
    return op_add(_up16(first.q), part_var.q);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number whole(int n) {
    return _number(uint(n) << 16, uint(n >> 16));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint _carry(uint sum, uint part_var) {
    return select(uint(0), uint(1), sum < part_var);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_buf0(device uint* words, uint k, S1_Number a) {
    words[k * 2u] = a.low;
    words[(k * 2u) + 1u] = a.high;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf2(const device uint* words, uint k) {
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
struct Params {
    uvec4 count;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_pairs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_forces[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_div(S1_Number a, S1_Number b) {
    if ((b.v == 0.0)) {
        if ((a.v >= 0.0)) {
            return S1_Number(3.402823e38);
        }
        return S1_Number(-3.402823e38);
    }
    return S1_Number((a.v / b.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three three(S1_Number x, S1_Number y, S1_Number z) {
    return S1_Three(x, y, z);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number whole(int n) {
    return S1_Number(float(n));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_add(S1_Number a_1, S1_Number b_1) {
    return S1_Number((a_1.v + b_1.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_mul(S1_Number a_2, S1_Number b_2) {
    return S1_Number((a_2.v * b_2.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Number a_3, S1_Number b_3) {
    return (a_3.v < b_3.v);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_neg(S1_Number a_4) {
    return S1_Number(-(a_4.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number size(S1_Number a_5) {
    S1_Number _e2 = whole(0);
    bool _e3 = op_less(a_5, _e2);
    if (_e3) {
        S1_Number _e4 = op_neg(a_5);
        return _e4;
    }
    return a_5;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number part(S1_Number x_1, S1_Number gain, S1_Number limit) {
    S1_Number _e4 = whole(0);
    S1_Number _e5 = size(x_1);
    S1_Number _e6 = op_mul(_e5, gain);
    bool _e7 = op_less(x_1, _e4);
    bool _e8 = op_less(limit, _e4);
    if ((_e7 != _e8)) {
        S1_Number _e10 = op_neg(_e6);
        return _e10;
    }
    return _e6;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_(uint k, S1_Number a_6) {
    float v = a_6.v;
    b_forces[k] = floatBitsToUint(v);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store3_buf1_(uint k_1, S1_Three a_7) {
    store_buf0_((k_1 * 3u), a_7.x);
    store_buf0_(((k_1 * 3u) + 1u), a_7.y);
    store_buf0_(((k_1 * 3u) + 2u), a_7.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf2_(uint k_2) {
    uint _e3 = b_pairs[k_2];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    S1_Three force = S1_Three(S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    uint _e5 = b_params.count.x;
    if ((id.x >= _e5)) {
        return;
    }
    uint k_3 = (id.x * 7u);
    S1_Number _e12 = load_buf2_((k_3 + 3u));
    S1_Number _e15 = load_buf2_((k_3 + 4u));
    S1_Number _e16 = load_buf2_(k_3);
    S1_Number _e17 = op_div(_e16, _e12);
    S1_Number _e20 = load_buf2_((k_3 + 1u));
    S1_Number _e21 = op_div(_e20, _e12);
    S1_Number _e24 = load_buf2_((k_3 + 2u));
    S1_Number _e25 = op_div(_e24, _e12);
    S1_Three _e26 = three(_e17, _e21, _e25);
    S1_Number _e28 = whole(8191);
    S1_Number _e30 = whole(8192);
    S1_Number _e31 = op_div(_e28, _e30);
    S1_Number _e34 = op_mul(_e26.x, _e26.x);
    S1_Number _e37 = op_mul(_e26.y, _e26.y);
    S1_Number _e38 = op_add(_e34, _e37);
    S1_Number _e41 = op_mul(_e26.z, _e26.z);
    S1_Number _e42 = op_add(_e38, _e41);
    S1_Number near = S1_Number((_e31.v - _e42.v));
    S1_Number _e48 = whole(0);
    S1_Number _e50 = whole(0);
    S1_Number _e52 = whole(0);
    S1_Three _e53 = three(_e48, _e50, _e52);
    force = _e53;
    S1_Number _e56 = whole(0);
    bool _e57 = op_less(_e56, near);
    if (_e57) {
        S1_Number _e60 = load_buf2_((k_3 + 5u));
        S1_Number _e63 = load_buf2_((k_3 + 6u));
        S1_Number _e64 = op_mul(_e60, _e63);
        S1_Number _e65 = size(_e15);
        S1_Number _e66 = op_mul(_e65, _e64);
        S1_Number _e67 = op_add(near, near);
        S1_Number _e68 = op_mul(_e66, _e67);
        S1_Number _e69 = part(_e17, _e68, _e15);
        S1_Number _e70 = part(_e21, _e68, _e15);
        S1_Number _e71 = part(_e25, _e68, _e15);
        S1_Three _e72 = three(_e69, _e70, _e71);
        force = _e72;
    }
    S1_Three _e74 = force;
    store3_buf1_(id.x, _e74);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Number {
    uint low;
    uint high;
};
struct S1_Parts {
    S1_Number q;
    S1_Number r;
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
struct Params {
    uvec4 count;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_pairs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _number(uint low, uint high) {
    return S1_Number(low, high);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _zero(S1_Number a) {
    return ((a.low | a.high) == 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _negative(S1_Number a_1) {
    return (int(a_1.high) < 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _below(S1_Number a_2, S1_Number b) {
    if ((a_2.high != b.high)) {
        return (a_2.high < b.high);
    }
    return (a_2.low < b.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_sub(S1_Number a_3, S1_Number b_1) {
    S1_Number _e15 = _number((a_3.low - b_1.low), ((a_3.high - b_1.high) - ((a_3.low < b_1.low) ? 1u : 0u)));
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Parts _divide(S1_Number n, S1_Number d) {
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
            int b_8 = (63 - _e15);
            bit = 0u;
            if ((b_8 >= 32)) {
                bit = ((n.high >> uint(uint((b_8 - 32)))) & 1u);
            } else {
                bit = ((n.low >> uint(uint(b_8))) & 1u);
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
                if ((b_8 >= 32)) {
                    uint _e60 = q.low;
                    uint _e62 = q.high;
                    S1_Number _e70 = _number(_e60, (_e62 | (1u << uint(uint((b_8 - 32))))));
                    q = _e70;
                } else {
                    uint _e72 = q.low;
                    uint _e79 = q.high;
                    S1_Number _e80 = _number((_e72 | (1u << uint(uint(b_8)))), _e79);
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
NEMI_COMPUTE_GLSL(R"(S1_Number op_neg(S1_Number a_4) {
    S1_Number _e3 = _number(0u, 0u);
    S1_Number _e4 = op_sub(_e3, a_4);
    return _e4;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _size(S1_Number a_5) {
    bool _e1 = _negative(a_5);
    if (_e1) {
        S1_Number _e2 = op_neg(a_5);
        return _e2;
    }
    return a_5;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Parts _divide_signed(S1_Number a_6, S1_Number b_2) {
    S1_Number q_1 = S1_Number(0u, 0u);
    S1_Number r_1 = S1_Number(0u, 0u);
    S1_Number _e2 = _size(a_6);
    S1_Number _e3 = _size(b_2);
    S1_Parts _e4 = _divide(_e2, _e3);
    q_1 = _e4.q;
    r_1 = _e4.r;
    bool _e9 = _negative(a_6);
    bool _e10 = _negative(b_2);
    if ((_e9 != _e10)) {
        S1_Number _e12 = q_1;
        S1_Number _e13 = op_neg(_e12);
        q_1 = _e13;
    }
    bool _e14 = _negative(a_6);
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
NEMI_COMPUTE_GLSL(R"(S1_Number _up16_(S1_Number a_7) {
    S1_Number _e11 = _number((a_7.low << 16u), ((a_7.high << 16u) | (a_7.low >> 16u)));
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_add(S1_Number a_8, S1_Number b_3) {
    uint low_1 = (a_8.low + b_3.low);
    S1_Number _e14 = _number(low_1, ((a_8.high + b_3.high) + ((low_1 < a_8.low) ? 1u : 0u)));
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_div(S1_Number a_9, S1_Number b_4) {
    bool _e2 = _zero(b_4);
    if (_e2) {
        bool _e3 = _negative(a_9);
        if (_e3) {
            S1_Number _e6 = _number(0u, 2147483648u);
            return _e6;
        }
        S1_Number _e9 = _number(4294967295u, 2147483647u);
        return _e9;
    }
    S1_Parts _e10 = _divide_signed(a_9, b_4);
    S1_Number _e12 = _up16_(_e10.r);
    S1_Parts _e13 = _divide_signed(_e12, b_4);
    S1_Number _e15 = _up16_(_e10.q);
    S1_Number _e17 = op_add(_e15, _e13.q);
    return _e17;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number whole(int n_1) {
    S1_Number _e7 = _number((uint(n_1) << 16u), uint((n_1 >> 16u)));
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide product_u32_(uint a_10, uint b_5) {
    uint a0_ = (a_10 & 65535u);
    uint a1_ = (a_10 >> 16u);
    uint b0_ = (b_5 & 65535u);
    uint b1_ = (b_5 >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S2_Wide(((p00_ & 65535u) | (middle << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint _carry(uint sum, uint part_var) {
    return ((sum < part_var) ? 1u : 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_mul(S1_Number a_11, S1_Number b_6) {
    uint r1_ = 0u;
    S1_Number out_ = S1_Number(0u, 0u);
    uint top = 0u;
    S1_Number _e2 = _size(a_11);
    S1_Number _e3 = _size(b_6);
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
    bool _e39 = _negative(a_11);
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
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Number a_12, S1_Number b_7) {
    if ((a_12.high != b_7.high)) {
        return (int(a_12.high) < int(b_7.high));
    }
    return (a_12.low < b_7.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number size(S1_Number a_13) {
    S1_Number _e2 = whole(0);
    bool _e3 = op_less(a_13, _e2);
    if (_e3) {
        S1_Number _e4 = op_neg(a_13);
        return _e4;
    }
    return a_13;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_(uint k, S1_Number a_14) {
    b_forces[(k * 2u)] = a_14.low;
    b_forces[((k * 2u) + 1u)] = a_14.high;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store3_buf1_(uint k_1, S1_Three a_15) {
    store_buf0_((k_1 * 3u), a_15.x);
    store_buf0_(((k_1 * 3u) + 1u), a_15.y);
    store_buf0_(((k_1 * 3u) + 2u), a_15.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf2_(uint k_2) {
    uint _e5 = b_pairs[(k_2 * 2u)];
    uint _e12 = b_pairs[((k_2 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    S1_Three force = S1_Three(S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    uint _e5 = b_params.count.x;
    if ((id.x >= _e5)) {
        return;
    }
    uint k_3 = (id.x * 7u);
    S1_Number _e12 = load_buf2_((k_3 + 3u));
    S1_Number _e15 = load_buf2_((k_3 + 4u));
    S1_Number _e16 = load_buf2_(k_3);
    S1_Number _e17 = op_div(_e16, _e12);
    S1_Number _e20 = load_buf2_((k_3 + 1u));
    S1_Number _e21 = op_div(_e20, _e12);
    S1_Number _e24 = load_buf2_((k_3 + 2u));
    S1_Number _e25 = op_div(_e24, _e12);
    S1_Three _e26 = three(_e17, _e21, _e25);
    S1_Number _e28 = whole(8191);
    S1_Number _e30 = whole(8192);
    S1_Number _e31 = op_div(_e28, _e30);
    S1_Number _e34 = op_mul(_e26.x, _e26.x);
    S1_Number _e37 = op_mul(_e26.y, _e26.y);
    S1_Number _e38 = op_add(_e34, _e37);
    S1_Number _e41 = op_mul(_e26.z, _e26.z);
    S1_Number _e42 = op_add(_e38, _e41);
    S1_Number _e43 = op_sub(_e31, _e42);
    S1_Number _e45 = whole(0);
    S1_Number _e47 = whole(0);
    S1_Number _e49 = whole(0);
    S1_Three _e50 = three(_e45, _e47, _e49);
    force = _e50;
    S1_Number _e53 = whole(0);
    bool _e54 = op_less(_e53, _e43);
    if (_e54) {
        S1_Number _e57 = load_buf2_((k_3 + 5u));
        S1_Number _e60 = load_buf2_((k_3 + 6u));
        S1_Number _e61 = op_mul(_e57, _e60);
        S1_Number _e62 = size(_e15);
        S1_Number _e63 = op_mul(_e62, _e61);
        S1_Number _e64 = op_add(_e43, _e43);
        S1_Number _e65 = op_mul(_e63, _e64);
        S1_Number _e66 = part(_e17, _e65, _e15);
        S1_Number _e67 = part(_e21, _e65, _e15);
        S1_Number _e68 = part(_e25, _e65, _e15);
        S1_Three _e69 = three(_e66, _e67, _e68);
        force = _e69;
    }
    S1_Three _e71 = force;
    store3_buf1_(id.x, _e71);
    return;
}

)")};

inline Kernel pairForces(bool exact) {
    if (exact)
        return {joined(kMetal, {0, 19, 20, 2, 21, 3, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 5, 34, 35, 36, 37, 10, 38, 13, 14, 39, 16, 40, 18}),
            joined(kGlsl, {0, 17, 2, 3, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 5, 30, 31, 32, 33, 34, 35, 12, 36, 37, 38, 39}), 2};
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}), 2};
}

} // namespace nemi::compute::polaris
