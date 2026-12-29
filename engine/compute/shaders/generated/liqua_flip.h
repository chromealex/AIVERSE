// Made by tools/fledge/shaders.py from liqua_flip.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::liqua_flip {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Number {
    float v;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 dims;
    uint4 stride;
    uint4 c[6];
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number whole(int n) {
    return S1_Number{float(n)};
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int floor_int(S1_Number a) {
    return int(floor(a.v));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_sub(S1_Number a, S1_Number b) {
    return S1_Number{a.v - b.v};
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_mul(S1_Number a, S1_Number b) {
    return S1_Number{a.v * b.v};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_add(S1_Number a, S1_Number b) {
    return S1_Number{a.v + b.v};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_buf0(device uint* words, uint k, S1_Number a) {
    float v = a.v;
    words[k] = as_type<uint>(v);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_buf1(device uint* words, uint k, S1_Number a) {
    float v = a.v;
    words[k] = as_type<uint>(v);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf2(const device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* particles [[buffer(0)]], device uint* grid [[buffer(1)]], device uint* pressure [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.dims.w) {
        return;
    }
    uint width = params.c[5].w;
    S1_Number zero = whole(0);
    S1_Number one = whole(1);
    S1_Number half_cell = op_div(one, whole(2));
    S1_Number fluid = zero;
    S1_Number sum[3];
    for (int i_1 = 0; i_1 < 3; i_1++) { sum[i_1] = zero; }
    S1_Number weight[3];
    for (int i_2 = 0; i_2 < 3; i_2++) { weight[i_2] = zero; }
    for (int n = 0, n_end3 = int(params.stride.w); n < n_end3; n++) {
        uint at = uint(n) * width;
        uint cell = uint(0);
        S1_Number f[3];
        for (int i_4 = 0; i_4 < 3; i_4++) { f[i_4] = zero; }
        for (int a = 0, a_end5 = 3; a < a_end5; a++) {
            S1_Number x = load_buf2(particles, at + uint(a));
            int k = floor_int(x);
            cell = cell + (uint(k) * params.stride[a]);
            f[a] = op_sub(x, whole(k));
        }
        if (cell == i) {
            fluid = one;
        }
        for (int a = 0, a_end6 = 3; a < a_end6; a++) {
            uint stride = params.stride[a];
            if ((((i / stride) % params.dims[a]) + 1u) >= params.dims[a]) {
                continue;
            }
            if (width == 15u) {
                S1_Number u = load_buf2(particles, (at + 3u) + uint(a));
                S1_Number w = one;
                for (int t = 0, t_end7 = 3; t < t_end7; t++) {
                    S1_Number x = load_buf2(particles, at + uint(t));
                    S1_Number shift = half_cell;
                    if (a == t) {
                        shift = one;
                    }
                    S1_Number pos = op_sub(x, shift);
                    S1_Number last = whole(int(params.dims[t] - 1u));
                    if (a != t) {
                        if (op_less(pos, zero)) {
                            pos = zero;
                        }
                        if (op_less(last, pos)) {
                            pos = last;
                        }
                    }
                    S1_Number k = whole(int((i / params.stride[t]) % params.dims[t]));
                    S1_Number far = size(op_sub(pos, k));
                    if (!op_less(far, one)) {
                        w = zero;
                        break;
                    }
                    w = op_mul(w, op_sub(one, far));
                    u = op_add(u, op_mul(load_buf2(particles, (at + 6u) + uint(a * 3 + t)), op_sub(op_add(k, shift), x)));
                }
                weight[a] = op_add(weight[a], w);
                sum[a] = op_add(sum[a], op_mul(u, w));
                continue;
            }
            if ((cell != i) && (cell != (i + stride))) {
                continue;
            }
            S1_Number w = op_sub(one, f[a]);
            if (cell == i) {
                w = f[a];
            }
            weight[a] = op_add(weight[a], w);
            sum[a] = op_add(sum[a], op_mul(load_buf2(particles, (at + 3u) + uint(a)), w));
        }
    }
    for (int a = 0, a_end8 = 3; a < a_end8; a++) {
        S1_Number v = zero;
        if (op_less(zero, weight[a])) {
            v = op_div(sum[a], weight[a]);
        }
        store_buf1(grid, (i * 4u) + uint(a), v);
    }
    store_buf1(grid, (i * 4u) + 3u, fluid);
    store_buf0(pressure, i, zero);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number whole(int n) {
    return _number(uint(n) << 16, uint(n >> 16));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int floor_int(S1_Number a) {
    return int((a.low >> 16) | (a.high << 16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool op_less(S1_Number a, S1_Number b) {
    if (a.high != b.high) {
        return int(a.high) < int(b.high);
    }
    return a.low < b.low;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_buf0(device uint* words, uint k, S1_Number a) {
    words[k * 2u] = a.low;
    words[(k * 2u) + 1u] = a.high;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_buf1(device uint* words, uint k, S1_Number a) {
    words[k * 2u] = a.low;
    words[(k * 2u) + 1u] = a.high;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf2(const device uint* words, uint k) {
    return _number(words[k * 2u], words[(k * 2u) + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* particles [[buffer(0)]], device uint* grid [[buffer(1)]], device uint* pressure [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.dims.w) {
        return;
    }
    uint width = params.c[5].w;
    S1_Number zero = whole(0);
    S1_Number one = whole(1);
    S1_Number half_cell = op_div(one, whole(2));
    S1_Number fluid = zero;
    S1_Number sum[3];
    for (int i_2 = 0; i_2 < 3; i_2++) { sum[i_2] = zero; }
    S1_Number weight[3];
    for (int i_3 = 0; i_3 < 3; i_3++) { weight[i_3] = zero; }
    for (int n = 0, n_end4 = int(params.stride.w); n < n_end4; n++) {
        uint at = uint(n) * width;
        uint cell = uint(0);
        S1_Number f[3];
        for (int i_5 = 0; i_5 < 3; i_5++) { f[i_5] = zero; }
        for (int a = 0, a_end6 = 3; a < a_end6; a++) {
            S1_Number x = load_buf2(particles, at + uint(a));
            int k = floor_int(x);
            cell = cell + (uint(k) * params.stride[a]);
            f[a] = op_sub(x, whole(k));
        }
        if (cell == i) {
            fluid = one;
        }
        for (int a = 0, a_end7 = 3; a < a_end7; a++) {
            uint stride = params.stride[a];
            if ((((i / stride) % params.dims[a]) + 1u) >= params.dims[a]) {
                continue;
            }
            if (width == 15u) {
                S1_Number u = load_buf2(particles, (at + 3u) + uint(a));
                S1_Number w = one;
                for (int t = 0, t_end8 = 3; t < t_end8; t++) {
                    S1_Number x = load_buf2(particles, at + uint(t));
                    S1_Number shift = half_cell;
                    if (a == t) {
                        shift = one;
                    }
                    S1_Number pos = op_sub(x, shift);
                    S1_Number last = whole(int(params.dims[t] - 1u));
                    if (a != t) {
                        if (op_less(pos, zero)) {
                            pos = zero;
                        }
                        if (op_less(last, pos)) {
                            pos = last;
                        }
                    }
                    S1_Number k = whole(int((i / params.stride[t]) % params.dims[t]));
                    S1_Number far = size(op_sub(pos, k));
                    if (!op_less(far, one)) {
                        w = zero;
                        break;
                    }
                    w = op_mul(w, op_sub(one, far));
                    u = op_add(u, op_mul(load_buf2(particles, (at + 6u) + uint(a * 3 + t)), op_sub(op_add(k, shift), x)));
                }
                weight[a] = op_add(weight[a], w);
                sum[a] = op_add(sum[a], op_mul(u, w));
                continue;
            }
            if ((cell != i) && (cell != (i + stride))) {
                continue;
            }
            S1_Number w = op_sub(one, f[a]);
            if (cell == i) {
                w = f[a];
            }
            weight[a] = op_add(weight[a], w);
            sum[a] = op_add(sum[a], op_mul(load_buf2(particles, (at + 3u) + uint(a)), w));
        }
    }
    for (int a = 0, a_end9 = 3; a < a_end9; a++) {
        S1_Number v = zero;
        if (op_less(zero, weight[a])) {
            v = op_div(sum[a], weight[a]);
        }
        store_buf1(grid, (i * 4u) + uint(a), v);
    }
    store_buf1(grid, (i * 4u) + 3u, fluid);
    store_buf0(pressure, i, zero);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf1(const device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* grid [[buffer(0)]], const device uint* pressure [[buffer(1)]], device uint* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.dims.w) {
        return;
    }
    S1_Number zero = whole(0);
    int count = 0;
    S1_Number left = zero;
    if (op_less(zero, load_buf2(grid, (i * 4u) + 3u))) {
        for (int a = 0, a_end1 = 3; a < a_end1; a++) {
            uint k = params.stride[a];
            uint c = (i / k) % params.dims[a];
            uint axis = uint(a);
            S1_Number push = pick(params.c[vector(axis)], axis);
            if ((c + 1u) < params.dims[a]) {
                S1_Number face = op_add(load_buf2(grid, (i * 4u) + axis), push);
                left = op_add(left, op_sub(load_buf1(pressure, i + k), face));
                count += 1;
            }
            if (c > 0u) {
                S1_Number face = op_add(load_buf2(grid, ((i - k) * 4u) + axis), push);
                left = op_add(left, op_add(load_buf1(pressure, i - k), face));
                count += 1;
            }
        }
    }
    S1_Number value = zero;
    if (count > 0) {
        S1_Number jacobi = op_div(left, whole(count));
        value = op_div(op_add(load_buf1(pressure, i), op_mul(jacobi, whole(2))), whole(3));
    }
    store_buf0(out, i, value);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf1(const device uint* words, uint k) {
    return _number(words[k * 2u], words[(k * 2u) + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* grid [[buffer(0)]], const device uint* pressure [[buffer(1)]], device uint* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.dims.w) {
        return;
    }
    S1_Number zero = whole(0);
    int count = 0;
    S1_Number left = zero;
    if (op_less(zero, load_buf2(grid, (i * 4u) + 3u))) {
        for (int a = 0, a_end2 = 3; a < a_end2; a++) {
            uint k = params.stride[a];
            uint c = (i / k) % params.dims[a];
            uint axis = uint(a);
            S1_Number push = pick(params.c[vector(axis)], axis);
            if ((c + 1u) < params.dims[a]) {
                S1_Number face = op_add(load_buf2(grid, (i * 4u) + axis), push);
                left = op_add(left, op_sub(load_buf1(pressure, i + k), face));
                count += 1;
            }
            if (c > 0u) {
                S1_Number face = op_add(load_buf2(grid, ((i - k) * 4u) + axis), push);
                left = op_add(left, op_add(load_buf1(pressure, i - k), face));
                count += 1;
            }
        }
    }
    S1_Number value = zero;
    if (count > 0) {
        S1_Number jacobi = op_div(left, whole(count));
        value = op_div(op_add(load_buf1(pressure, i), op_mul(jacobi, whole(2))), whole(3));
    }
    store_buf0(out, i, value);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf3(const device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* particles [[buffer(0)]], const device uint* grid [[buffer(1)]], const device uint* pressure [[buffer(2)]], device uint* out [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.stride.w) {
        return;
    }
    uint width = params.c[5].w;
    S1_Number zero = whole(0);
    S1_Number one = whole(1);
    S1_Number half_cell = op_div(one, whole(2));
    uint cell = uint(0);
    S1_Number f[3];
    for (int i_1 = 0; i_1 < 3; i_1++) { f[i_1] = zero; }
    for (int a = 0, a_end2 = 3; a < a_end2; a++) {
        S1_Number x = load_buf1(particles, (i * width) + uint(a));
        int k = floor_int(x);
        cell = cell + (uint(k) * params.stride[a]);
        f[a] = op_sub(x, whole(k));
    }
    if (cell >= params.dims.w) {
        return;
    }
    for (int a = 0, a_end3 = 3; a < a_end3; a++) {
        uint axis = uint(a);
        uint k = params.stride[a];
        S1_Number push = pick(params.c[vector(axis)], axis);
        S1_Number v = load_buf1(particles, ((i * width) + 3u) + axis);
        if (width == 15u) {
            int base[3];
            for (int i_4 = 0; i_4 < 3; i_4++) { base[i_4] = 0; }
            S1_Number part[3];
            for (int i_5 = 0; i_5 < 3; i_5++) { part[i_5] = zero; }
            S1_Number slope[3];
            for (int i_6 = 0; i_6 < 3; i_6++) { slope[i_6] = zero; }
            S1_Number gradient[3];
            for (int i_7 = 0; i_7 < 3; i_7++) { gradient[i_7] = zero; }
            for (int t = 0, t_end8 = 3; t < t_end8; t++) {
                S1_Number shift = half_cell;
                if (a == t) {
                    shift = one;
                }
                S1_Number pos = op_sub(load_buf1(particles, (i * width) + uint(t)), shift);
                S1_Number last = whole(int(params.dims[t] - 1u));
                if ((a == t) || (op_less(zero, pos) && op_less(pos, last))) {
                    slope[t] = one;
                }
                if (a != t) {
                    if (op_less(pos, zero)) {
                        pos = zero;
                    }
                    if (op_less(last, pos)) {
                        pos = last;
                    }
                }
                base[t] = floor_int(pos);
                if (op_less(pos, zero)) {
                    base[t] = -1;
                }
                part[t] = op_sub(pos, whole(base[t]));
            }
            v = zero;
            for (int corner = 0, corner_end9 = 8; corner < corner_end9; corner++) {
                uint j = uint(0);
                S1_Number w[3];
                for (int i_10 = 0; i_10 < 3; i_10++) { w[i_10] = zero; }
                S1_Number dw[3];
                for (int i_11 = 0; i_11 < 3; i_11++) { dw[i_11] = zero; }
                bool valid = true;
                for (int t = 0, t_end12 = 3; t < t_end12; t++) {
                    int high = (corner >> t) & 1;
                    int index = base[t] + high;
                    if ((index < 0) || (index + select(0, 1, a == t) >= int(params.dims[t]))) {
                        valid = false;
                        break;
                    }
                    j = j + (uint(index) * params.stride[t]);
                    if (high != 0) {
                        w[t] = part[t];
                        dw[t] = slope[t];
                    } else {
                        w[t] = op_sub(one, part[t]);
                        dw[t] = op_neg(slope[t]);
                    }
                }
                if (!valid) {
                    continue;
                }
                S1_Number change = op_add(push, op_sub(load_buf3(pressure, j), load_buf3(pressure, j + k)));
                S1_Number face = op_add(load_buf2(grid, (j * 4u) + axis), change);
                v = op_add(v, op_mul(face, op_mul(op_mul(w[0], w[1]), w[2])));
                gradient[0] = op_add(gradient[0], op_mul(face, op_mul(op_mul(dw[0], w[1]), w[2])));
                gradient[1] = op_add(gradient[1], op_mul(face, op_mul(op_mul(w[0], dw[1]), w[2])));
                gradient[2] = op_add(gradient[2], op_mul(face, op_mul(op_mul(w[0], w[1]), dw[2])));
            }
            for (int t = 0, t_end13 = 3; t < t_end13; t++) {
                store_buf0(out, ((i * width) + 6u) + uint(a * 3 + t), gradient[t]);
            }
        } else {
            S1_Number before = zero;
            S1_Number more = zero;
            uint c = (cell / k) % params.dims[a];
            for (int side = 0, side_end14 = 2; side < side_end14; side++) {
                if (((side == 0) && ((c + 1u) >= params.dims[a])) || ((side == 1) && (c == 0u))) {
                    continue;
                }
                uint j = cell;
                S1_Number w = f[a];
                if (side == 1) {
                    j = cell - k;
                    w = op_sub(one, f[a]);
                }
                S1_Number change = op_add(push, op_sub(load_buf3(pressure, j), load_buf3(pressure, j + k)));
                before = op_add(before, op_mul(load_buf2(grid, (j * 4u) + axis), w));
                more = op_add(more, op_mul(change, w));
            }
            v = op_add(v, op_add(more, op_mul(op_sub(before, v), pick(params.c[vector(10u)], 10u))));
        }
        S1_Number low = pick(params.c[vector(axis + 3u)], axis + 3u);
        S1_Number high = pick(params.c[vector(axis + 6u)], axis + 6u);
        S1_Number x = op_add(load_buf1(particles, (i * width) + axis), op_mul(v, pick(params.c[vector(9u)], 9u)));
        if (op_less(x, low)) {
            x = low;
            v = zero;
        }
        if (op_less(high, x)) {
            x = high;
            v = zero;
        }
        store_buf0(out, (i * width) + axis, x);
        store_buf0(out, ((i * width) + 3u) + axis, v);
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf3(const device uint* words, uint k) {
    return _number(words[k * 2u], words[(k * 2u) + 1u]);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* particles [[buffer(0)]], const device uint* grid [[buffer(1)]], const device uint* pressure [[buffer(2)]], device uint* out [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.stride.w) {
        return;
    }
    uint width = params.c[5].w;
    S1_Number zero = whole(0);
    S1_Number one = whole(1);
    S1_Number half_cell = op_div(one, whole(2));
    uint cell = uint(0);
    S1_Number f[3];
    for (int i_2 = 0; i_2 < 3; i_2++) { f[i_2] = zero; }
    for (int a = 0, a_end3 = 3; a < a_end3; a++) {
        S1_Number x = load_buf1(particles, (i * width) + uint(a));
        int k = floor_int(x);
        cell = cell + (uint(k) * params.stride[a]);
        f[a] = op_sub(x, whole(k));
    }
    if (cell >= params.dims.w) {
        return;
    }
    for (int a = 0, a_end4 = 3; a < a_end4; a++) {
        uint axis = uint(a);
        uint k = params.stride[a];
        S1_Number push = pick(params.c[vector(axis)], axis);
        S1_Number v = load_buf1(particles, ((i * width) + 3u) + axis);
        if (width == 15u) {
            int base[3];
            for (int i_5 = 0; i_5 < 3; i_5++) { base[i_5] = 0; }
            S1_Number part[3];
            for (int i_6 = 0; i_6 < 3; i_6++) { part[i_6] = zero; }
            S1_Number slope[3];
            for (int i_7 = 0; i_7 < 3; i_7++) { slope[i_7] = zero; }
            S1_Number gradient[3];
            for (int i_8 = 0; i_8 < 3; i_8++) { gradient[i_8] = zero; }
            for (int t = 0, t_end9 = 3; t < t_end9; t++) {
                S1_Number shift = half_cell;
                if (a == t) {
                    shift = one;
                }
                S1_Number pos = op_sub(load_buf1(particles, (i * width) + uint(t)), shift);
                S1_Number last = whole(int(params.dims[t] - 1u));
                if ((a == t) || (op_less(zero, pos) && op_less(pos, last))) {
                    slope[t] = one;
                }
                if (a != t) {
                    if (op_less(pos, zero)) {
                        pos = zero;
                    }
                    if (op_less(last, pos)) {
                        pos = last;
                    }
                }
                base[t] = floor_int(pos);
                if (op_less(pos, zero)) {
                    base[t] = -1;
                }
                part[t] = op_sub(pos, whole(base[t]));
            }
            v = zero;
            for (int corner = 0, corner_end10 = 8; corner < corner_end10; corner++) {
                uint j = uint(0);
                S1_Number w[3];
                for (int i_11 = 0; i_11 < 3; i_11++) { w[i_11] = zero; }
                S1_Number dw[3];
                for (int i_12 = 0; i_12 < 3; i_12++) { dw[i_12] = zero; }
                bool valid = true;
                for (int t = 0, t_end13 = 3; t < t_end13; t++) {
                    int high = (corner >> t) & 1;
                    int index = base[t] + high;
                    if ((index < 0) || (index + select(0, 1, a == t) >= int(params.dims[t]))) {
                        valid = false;
                        break;
                    }
                    j = j + (uint(index) * params.stride[t]);
                    if (high != 0) {
                        w[t] = part[t];
                        dw[t] = slope[t];
                    } else {
                        w[t] = op_sub(one, part[t]);
                        dw[t] = op_neg(slope[t]);
                    }
                }
                if (!valid) {
                    continue;
                }
                S1_Number change = op_add(push, op_sub(load_buf3(pressure, j), load_buf3(pressure, j + k)));
                S1_Number face = op_add(load_buf2(grid, (j * 4u) + axis), change);
                v = op_add(v, op_mul(face, op_mul(op_mul(w[0], w[1]), w[2])));
                gradient[0] = op_add(gradient[0], op_mul(face, op_mul(op_mul(dw[0], w[1]), w[2])));
                gradient[1] = op_add(gradient[1], op_mul(face, op_mul(op_mul(w[0], dw[1]), w[2])));
                gradient[2] = op_add(gradient[2], op_mul(face, op_mul(op_mul(w[0], w[1]), dw[2])));
            }
            for (int t = 0, t_end14 = 3; t < t_end14; t++) {
                store_buf0(out, ((i * width) + 6u) + uint(a * 3 + t), gradient[t]);
            }
        } else {
            S1_Number before = zero;
            S1_Number more = zero;
            uint c = (cell / k) % params.dims[a];
            for (int side = 0, side_end15 = 2; side < side_end15; side++) {
                if (((side == 0) && ((c + 1u) >= params.dims[a])) || ((side == 1) && (c == 0u))) {
                    continue;
                }
                uint j = cell;
                S1_Number w = f[a];
                if (side == 1) {
                    j = cell - k;
                    w = op_sub(one, f[a]);
                }
                S1_Number change = op_add(push, op_sub(load_buf3(pressure, j), load_buf3(pressure, j + k)));
                before = op_add(before, op_mul(load_buf2(grid, (j * 4u) + axis), w));
                more = op_add(more, op_mul(change, w));
            }
            v = op_add(v, op_add(more, op_mul(op_sub(before, v), pick(params.c[vector(10u)], 10u))));
        }
        S1_Number low = pick(params.c[vector(axis + 3u)], axis + 3u);
        S1_Number high = pick(params.c[vector(axis + 6u)], axis + 6u);
        S1_Number x = op_add(load_buf1(particles, (i * width) + axis), op_mul(v, pick(params.c[vector(9u)], 9u)));
        if (op_less(x, low)) {
            x = low;
            v = zero;
        }
        if (op_less(high, x)) {
            x = high;
            v = zero;
        }
        store_buf0(out, (i * width) + axis, x);
        store_buf0(out, ((i * width) + 3u) + axis, v);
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
struct Params {
    uvec4 dims;
    uvec4 stride;
    uvec4 c[6];
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_particles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_grid[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_pressure[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number whole(int n_1) {
    return S1_Number(float(n_1));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_div(S1_Number a_6, S1_Number b) {
    if ((b.v == 0.0)) {
        if ((a_6.v >= 0.0)) {
            return S1_Number(3.402823e38);
        }
        return S1_Number(-3.402823e38);
    }
    return S1_Number((a_6.v / b.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(int floor_int(S1_Number a_7) {
    return int(floor(a_7.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_sub(S1_Number a_8, S1_Number b_1) {
    return S1_Number((a_8.v - b_1.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Number a_9, S1_Number b_2) {
    return (a_9.v < b_2.v);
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
NEMI_COMPUTE_GLSL(R"(S1_Number op_mul(S1_Number a_12, S1_Number b_3) {
    return S1_Number((a_12.v * b_3.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_add(S1_Number a_13, S1_Number b_4) {
    return S1_Number((a_13.v + b_4.v));
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_(uint k, S1_Number a_14) {
    float v_2 = a_14.v;
    b_pressure[k] = floatBitsToUint(v_2);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf1_(uint k_1, S1_Number a_15) {
    float v_3 = a_15.v;
    b_grid[k_1] = floatBitsToUint(v_3);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf2_(uint k_2) {
    uint _e3 = b_particles[k_2];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    S1_Number fluid = S1_Number(0.0);
    S1_Number sum[3] = S1_Number[3](S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    S1_Number weight[3] = S1_Number[3](S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    int n = 0;
    uint cell = 0u;
    S1_Number f[3] = S1_Number[3](S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    int a = 0;
    int a_1 = 0;
    S1_Number u = S1_Number(0.0);
    S1_Number w = S1_Number(0.0);
    int t = 0;
    S1_Number shift = S1_Number(0.0);
    S1_Number pos = S1_Number(0.0);
    S1_Number w_1 = S1_Number(0.0);
    int a_2 = 0;
    S1_Number v = S1_Number(0.0);
    uint i = id.x;
    uint _e5 = b_params.dims.w;
    if ((i >= _e5)) {
        return;
    }
    uint width = b_params.c[5].w;
    S1_Number _e13 = whole(0);
    S1_Number _e15 = whole(1);
    S1_Number _e17 = whole(2);
    S1_Number _e18 = op_div(_e15, _e17);
    fluid = _e13;
    sum = S1_Number[3](_e13, _e13, _e13);
    weight = S1_Number[3](_e13, _e13, _e13);
    uint _e27 = b_params.stride.w;
    int n_end3_ = int(_e27);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e233 = n;
            n = (_e233 + 1);
        }
        loop_init = false;
        int _e31 = n;
        if ((_e31 < n_end3_)) {
        } else {
            break;
        }
        {
            int _e33 = n;
            uint at = (uint(_e33) * width);
            cell = 0u;
            f = S1_Number[3](_e13, _e13, _e13);
            a = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e64 = a;
                    a = (_e64 + 1);
                }
                loop_init_1 = false;
                int _e43 = a;
                if ((_e43 < 3)) {
                } else {
                    break;
                }
                {
                    int _e45 = a;
                    S1_Number _e48 = load_buf2_((at + uint(_e45)));
                    int _e49 = floor_int(_e48);
                    uint _e50 = cell;
                    int _e54 = a;
                    uint _e56 = b_params.stride[_e54];
                    cell = (_e50 + (uint(_e49) * _e56));
                    int _e59 = a;
                    S1_Number _e61 = whole(_e49);
                    S1_Number _e62 = op_sub(_e48, _e61);
                    f[_e59] = _e62;
                }
            }
            uint _e66 = cell;
            if ((_e66 == i)) {
                fluid = _e15;
            }
            a_1 = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e230 = a_1;
                    a_1 = (_e230 + 1);
                }
                loop_init_2 = false;
                int _e71 = a_1;
                if ((_e71 < 3)) {
                } else {
                    break;
                }
                {
                    int _e75 = a_1;
                    uint stride = b_params.stride[_e75];
                    uint _e78 = (i / stride);
                    int _e81 = a_1;
                    uint _e83 = b_params.dims[_e81];
                    int _e89 = a_1;
                    uint _e91 = b_params.dims[_e89];
                    if ((((_e78 - _e83 * (_e78 / _e83)) + 1u) >= _e91)) {
                        continue;
                    }
                    if ((width == 15u)) {
                        int _e97 = a_1;
                        S1_Number _e100 = load_buf2_(((at + 3u) + uint(_e97)));
                        u = _e100;
                        w = _e15;
                        t = 0;
                        bool loop_init_3 = true;
                        while(true) {
                            if (!loop_init_3) {
                                int _e174 = t;
                                t = (_e174 + 1);
                            }
                            loop_init_3 = false;
                            int _e106 = t;
                            if ((_e106 < 3)) {
                            } else {
                                break;
                            }
                            {
                                int _e108 = t;
                                S1_Number _e111 = load_buf2_((at + uint(_e108)));
                                shift = _e18;
                                int _e113 = a_1;
                                int _e114 = t;
                                if ((_e113 == _e114)) {
                                    shift = _e15;
                                }
                                S1_Number _e116 = shift;
                                S1_Number _e117 = op_sub(_e111, _e116);
                                pos = _e117;
                                int _e121 = t;
                                uint _e123 = b_params.dims[_e121];
                                S1_Number _e127 = whole(int((_e123 - 1u)));
                                int _e128 = a_1;
                                int _e129 = t;
                                if ((_e128 != _e129)) {
                                    S1_Number _e131 = pos;
                                    bool _e132 = op_less(_e131, _e13);
                                    if (_e132) {
                                        pos = _e13;
                                    }
                                    S1_Number _e133 = pos;
                                    bool _e134 = op_less(_e127, _e133);
                                    if (_e134) {
                                        pos = _e127;
                                    }
                                }
                                int _e137 = t;
                                uint _e139 = b_params.stride[_e137];
                                uint _e140 = (i / _e139);
                                int _e143 = t;
                                uint _e145 = b_params.dims[_e143];
                                S1_Number _e148 = whole(int((_e140 - _e145 * (_e140 / _e145))));
                                S1_Number _e149 = pos;
                                S1_Number _e150 = op_sub(_e149, _e148);
                                S1_Number _e151 = size(_e150);
                                bool _e152 = op_less(_e151, _e15);
                                if (!(_e152)) {
                                    w = _e13;
                                    break;
                                }
                                S1_Number _e154 = w;
                                S1_Number _e155 = op_sub(_e15, _e151);
                                S1_Number _e156 = op_mul(_e154, _e155);
                                w = _e156;
                                S1_Number _e157 = u;
                                int _e160 = a_1;
                                int _e163 = t;
                                S1_Number _e167 = load_buf2_(((at + 6u) + uint(((_e160 * 3) + _e163))));
                                S1_Number _e168 = shift;
                                S1_Number _e169 = op_add(_e148, _e168);
                                S1_Number _e170 = op_sub(_e169, _e111);
                                S1_Number _e171 = op_mul(_e167, _e170);
                                S1_Number _e172 = op_add(_e157, _e171);
                                u = _e172;
                            }
                        }
                        int _e176 = a_1;
                        int _e178 = a_1;
                        S1_Number _e180 = weight[_e178];
                        S1_Number _e181 = w;
                        S1_Number _e182 = op_add(_e180, _e181);
                        weight[_e176] = _e182;
                        int _e183 = a_1;
                        int _e185 = a_1;
                        S1_Number _e187 = sum[_e185];
                        S1_Number _e188 = u;
                        S1_Number _e189 = w;
                        S1_Number _e190 = op_mul(_e188, _e189);
                        S1_Number _e191 = op_add(_e187, _e190);
                        sum[_e183] = _e191;
                        continue;
                    }
                    uint _e192 = cell;
                    uint _e194 = cell;
                    if (((_e192 != i) && (_e194 != (i + stride)))) {
                        continue;
                    }
                    int _e198 = a_1;
                    S1_Number _e200 = f[_e198];
                    S1_Number _e201 = op_sub(_e15, _e200);
                    w_1 = _e201;
                    uint _e203 = cell;
                    if ((_e203 == i)) {
                        int _e205 = a_1;
                        S1_Number _e207 = f[_e205];
                        w_1 = _e207;
                    }
                    int _e208 = a_1;
                    int _e210 = a_1;
                    S1_Number _e212 = weight[_e210];
                    S1_Number _e213 = w_1;
                    S1_Number _e214 = op_add(_e212, _e213);
                    weight[_e208] = _e214;
                    int _e215 = a_1;
                    int _e217 = a_1;
                    S1_Number _e219 = sum[_e217];
                    int _e222 = a_1;
                    S1_Number _e225 = load_buf2_(((at + 3u) + uint(_e222)));
                    S1_Number _e226 = w_1;
                    S1_Number _e227 = op_mul(_e225, _e226);
                    S1_Number _e228 = op_add(_e219, _e227);
                    sum[_e215] = _e228;
                }
            }
        }
    }
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e259 = a_2;
            a_2 = (_e259 + 1);
        }
        loop_init_4 = false;
        int _e238 = a_2;
        if ((_e238 < 3)) {
        } else {
            break;
        }
        {
            v = _e13;
            int _e241 = a_2;
            S1_Number _e243 = weight[_e241];
            bool _e244 = op_less(_e13, _e243);
            if (_e244) {
                int _e245 = a_2;
                S1_Number _e247 = sum[_e245];
                int _e248 = a_2;
                S1_Number _e250 = weight[_e248];
                S1_Number _e251 = op_div(_e247, _e250);
                v = _e251;
            }
            int _e254 = a_2;
            S1_Number _e257 = v;
            store_buf1_(((i * 4u) + uint(_e254)), _e257);
        }
    }
    S1_Number _e265 = fluid;
    store_buf1_(((i * 4u) + 3u), _e265);
    store_buf0_(i, _e13);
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
struct S2_Wide {
    uint low;
    uint high;
};
struct Params {
    uvec4 dims;
    uvec4 stride;
    uvec4 c[6];
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_particles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _number(uint low, uint high) {
    return S1_Number(low, high);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number whole(int n_1) {
    S1_Number _e7 = _number((uint(n_1) << 16u), uint((n_1 >> 16u)));
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _zero(S1_Number a_6) {
    return ((a_6.low | a_6.high) == 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _negative(S1_Number a_7) {
    return (int(a_7.high) < 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _below(S1_Number a_8, S1_Number b) {
    if ((a_8.high != b.high)) {
        return (a_8.high < b.high);
    }
    return (a_8.low < b.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_sub(S1_Number a_9, S1_Number b_1) {
    S1_Number _e15 = _number((a_9.low - b_1.low), ((a_9.high - b_1.high) - ((a_9.low < b_1.low) ? 1u : 0u)));
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Parts _divide(S1_Number n_2, S1_Number d) {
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
                bit = ((n_2.high >> uint(uint((b_8 - 32)))) & 1u);
            } else {
                bit = ((n_2.low >> uint(uint(b_8))) & 1u);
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
NEMI_COMPUTE_GLSL(R"(S1_Number op_neg(S1_Number a_10) {
    S1_Number _e3 = _number(0u, 0u);
    S1_Number _e4 = op_sub(_e3, a_10);
    return _e4;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _size(S1_Number a_11) {
    bool _e1 = _negative(a_11);
    if (_e1) {
        S1_Number _e2 = op_neg(a_11);
        return _e2;
    }
    return a_11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Parts _divide_signed(S1_Number a_12, S1_Number b_2) {
    S1_Number q_1 = S1_Number(0u, 0u);
    S1_Number r_1 = S1_Number(0u, 0u);
    S1_Number _e2 = _size(a_12);
    S1_Number _e3 = _size(b_2);
    S1_Parts _e4 = _divide(_e2, _e3);
    q_1 = _e4.q;
    r_1 = _e4.r;
    bool _e9 = _negative(a_12);
    bool _e10 = _negative(b_2);
    if ((_e9 != _e10)) {
        S1_Number _e12 = q_1;
        S1_Number _e13 = op_neg(_e12);
        q_1 = _e13;
    }
    bool _e14 = _negative(a_12);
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
NEMI_COMPUTE_GLSL(R"(S1_Number _up16_(S1_Number a_13) {
    S1_Number _e11 = _number((a_13.low << 16u), ((a_13.high << 16u) | (a_13.low >> 16u)));
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_add(S1_Number a_14, S1_Number b_3) {
    uint low_1 = (a_14.low + b_3.low);
    S1_Number _e14 = _number(low_1, ((a_14.high + b_3.high) + ((low_1 < a_14.low) ? 1u : 0u)));
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_div(S1_Number a_15, S1_Number b_4) {
    bool _e2 = _zero(b_4);
    if (_e2) {
        bool _e3 = _negative(a_15);
        if (_e3) {
            S1_Number _e6 = _number(0u, 2147483648u);
            return _e6;
        }
        S1_Number _e9 = _number(4294967295u, 2147483647u);
        return _e9;
    }
    S1_Parts _e10 = _divide_signed(a_15, b_4);
    S1_Number _e12 = _up16_(_e10.r);
    S1_Parts _e13 = _divide_signed(_e12, b_4);
    S1_Number _e15 = _up16_(_e10.q);
    S1_Number _e17 = op_add(_e15, _e13.q);
    return _e17;
}

)"),
NEMI_COMPUTE_GLSL(R"(int floor_int(S1_Number a_16) {
    return int(((a_16.low >> 16u) | (a_16.high << 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Number a_17, S1_Number b_5) {
    if ((a_17.high != b_5.high)) {
        return (int(a_17.high) < int(b_5.high));
    }
    return (a_17.low < b_5.low);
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
NEMI_COMPUTE_GLSL(R"(S2_Wide product_u32_(uint a_19, uint b_6) {
    uint a0_ = (a_19 & 65535u);
    uint a1_ = (a_19 >> 16u);
    uint b0_ = (b_6 & 65535u);
    uint b1_ = (b_6 >> 16u);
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
NEMI_COMPUTE_GLSL(R"(S1_Number op_mul(S1_Number a_20, S1_Number b_7) {
    uint r1_ = 0u;
    S1_Number out_ = S1_Number(0u, 0u);
    uint top = 0u;
    S1_Number _e2 = _size(a_20);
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
    uint r2_ = (((_e9.high + _e12.high) + _e15.low) + c2_);
    uint _e35 = r1_;
    S1_Number _e36 = _number(_e6.low, _e35);
    out_ = _e36;
    top = r2_;
    bool _e39 = _negative(a_20);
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
NEMI_COMPUTE_GLSL(R"(void store_buf0_(uint k, S1_Number a_21) {
    b_pressure[(k * 2u)] = a_21.low;
    b_pressure[((k * 2u) + 1u)] = a_21.high;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf1_(uint k_1, S1_Number a_22) {
    b_grid[(k_1 * 2u)] = a_22.low;
    b_grid[((k_1 * 2u) + 1u)] = a_22.high;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf2_(uint k_2) {
    uint _e5 = b_particles[(k_2 * 2u)];
    uint _e12 = b_particles[((k_2 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    S1_Number fluid = S1_Number(0u, 0u);
    S1_Number sum[3] = S1_Number[3](S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    S1_Number weight[3] = S1_Number[3](S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    int n = 0;
    uint cell = 0u;
    S1_Number f[3] = S1_Number[3](S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    int a = 0;
    int a_1 = 0;
    S1_Number u = S1_Number(0u, 0u);
    S1_Number w = S1_Number(0u, 0u);
    int t = 0;
    S1_Number shift = S1_Number(0u, 0u);
    S1_Number pos = S1_Number(0u, 0u);
    S1_Number w_1 = S1_Number(0u, 0u);
    int a_2 = 0;
    S1_Number v = S1_Number(0u, 0u);
    uint i_1 = id.x;
    uint _e5 = b_params.dims.w;
    if ((i_1 >= _e5)) {
        return;
    }
    uint width = b_params.c[5].w;
    S1_Number _e13 = whole(0);
    S1_Number _e15 = whole(1);
    S1_Number _e17 = whole(2);
    S1_Number _e18 = op_div(_e15, _e17);
    fluid = _e13;
    sum = S1_Number[3](_e13, _e13, _e13);
    weight = S1_Number[3](_e13, _e13, _e13);
    uint _e27 = b_params.stride.w;
    int n_end4_ = int(_e27);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e233 = n;
            n = (_e233 + 1);
        }
        loop_init_1 = false;
        int _e31 = n;
        if ((_e31 < n_end4_)) {
        } else {
            break;
        }
        {
            int _e33 = n;
            uint at = (uint(_e33) * width);
            cell = 0u;
            f = S1_Number[3](_e13, _e13, _e13);
            a = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e64 = a;
                    a = (_e64 + 1);
                }
                loop_init_2 = false;
                int _e43 = a;
                if ((_e43 < 3)) {
                } else {
                    break;
                }
                {
                    int _e45 = a;
                    S1_Number _e48 = load_buf2_((at + uint(_e45)));
                    int _e49 = floor_int(_e48);
                    uint _e50 = cell;
                    int _e54 = a;
                    uint _e56 = b_params.stride[_e54];
                    cell = (_e50 + (uint(_e49) * _e56));
                    int _e59 = a;
                    S1_Number _e61 = whole(_e49);
                    S1_Number _e62 = op_sub(_e48, _e61);
                    f[_e59] = _e62;
                }
            }
            uint _e66 = cell;
            if ((_e66 == i_1)) {
                fluid = _e15;
            }
            a_1 = 0;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e230 = a_1;
                    a_1 = (_e230 + 1);
                }
                loop_init_3 = false;
                int _e71 = a_1;
                if ((_e71 < 3)) {
                } else {
                    break;
                }
                {
                    int _e75 = a_1;
                    uint stride = b_params.stride[_e75];
                    uint _e78 = (i_1 / stride);
                    int _e81 = a_1;
                    uint _e83 = b_params.dims[_e81];
                    int _e89 = a_1;
                    uint _e91 = b_params.dims[_e89];
                    if ((((_e78 - _e83 * (_e78 / _e83)) + 1u) >= _e91)) {
                        continue;
                    }
                    if ((width == 15u)) {
                        int _e97 = a_1;
                        S1_Number _e100 = load_buf2_(((at + 3u) + uint(_e97)));
                        u = _e100;
                        w = _e15;
                        t = 0;
                        bool loop_init_4 = true;
                        while(true) {
                            if (!loop_init_4) {
                                int _e174 = t;
                                t = (_e174 + 1);
                            }
                            loop_init_4 = false;
                            int _e106 = t;
                            if ((_e106 < 3)) {
                            } else {
                                break;
                            }
                            {
                                int _e108 = t;
                                S1_Number _e111 = load_buf2_((at + uint(_e108)));
                                shift = _e18;
                                int _e113 = a_1;
                                int _e114 = t;
                                if ((_e113 == _e114)) {
                                    shift = _e15;
                                }
                                S1_Number _e116 = shift;
                                S1_Number _e117 = op_sub(_e111, _e116);
                                pos = _e117;
                                int _e121 = t;
                                uint _e123 = b_params.dims[_e121];
                                S1_Number _e127 = whole(int((_e123 - 1u)));
                                int _e128 = a_1;
                                int _e129 = t;
                                if ((_e128 != _e129)) {
                                    S1_Number _e131 = pos;
                                    bool _e132 = op_less(_e131, _e13);
                                    if (_e132) {
                                        pos = _e13;
                                    }
                                    S1_Number _e133 = pos;
                                    bool _e134 = op_less(_e127, _e133);
                                    if (_e134) {
                                        pos = _e127;
                                    }
                                }
                                int _e137 = t;
                                uint _e139 = b_params.stride[_e137];
                                uint _e140 = (i_1 / _e139);
                                int _e143 = t;
                                uint _e145 = b_params.dims[_e143];
                                S1_Number _e148 = whole(int((_e140 - _e145 * (_e140 / _e145))));
                                S1_Number _e149 = pos;
                                S1_Number _e150 = op_sub(_e149, _e148);
                                S1_Number _e151 = size(_e150);
                                bool _e152 = op_less(_e151, _e15);
                                if (!(_e152)) {
                                    w = _e13;
                                    break;
                                }
                                S1_Number _e154 = w;
                                S1_Number _e155 = op_sub(_e15, _e151);
                                S1_Number _e156 = op_mul(_e154, _e155);
                                w = _e156;
                                S1_Number _e157 = u;
                                int _e160 = a_1;
                                int _e163 = t;
                                S1_Number _e167 = load_buf2_(((at + 6u) + uint(((_e160 * 3) + _e163))));
                                S1_Number _e168 = shift;
                                S1_Number _e169 = op_add(_e148, _e168);
                                S1_Number _e170 = op_sub(_e169, _e111);
                                S1_Number _e171 = op_mul(_e167, _e170);
                                S1_Number _e172 = op_add(_e157, _e171);
                                u = _e172;
                            }
                        }
                        int _e176 = a_1;
                        int _e178 = a_1;
                        S1_Number _e180 = weight[_e178];
                        S1_Number _e181 = w;
                        S1_Number _e182 = op_add(_e180, _e181);
                        weight[_e176] = _e182;
                        int _e183 = a_1;
                        int _e185 = a_1;
                        S1_Number _e187 = sum[_e185];
                        S1_Number _e188 = u;
                        S1_Number _e189 = w;
                        S1_Number _e190 = op_mul(_e188, _e189);
                        S1_Number _e191 = op_add(_e187, _e190);
                        sum[_e183] = _e191;
                        continue;
                    }
                    uint _e192 = cell;
                    uint _e194 = cell;
                    if (((_e192 != i_1) && (_e194 != (i_1 + stride)))) {
                        continue;
                    }
                    int _e198 = a_1;
                    S1_Number _e200 = f[_e198];
                    S1_Number _e201 = op_sub(_e15, _e200);
                    w_1 = _e201;
                    uint _e203 = cell;
                    if ((_e203 == i_1)) {
                        int _e205 = a_1;
                        S1_Number _e207 = f[_e205];
                        w_1 = _e207;
                    }
                    int _e208 = a_1;
                    int _e210 = a_1;
                    S1_Number _e212 = weight[_e210];
                    S1_Number _e213 = w_1;
                    S1_Number _e214 = op_add(_e212, _e213);
                    weight[_e208] = _e214;
                    int _e215 = a_1;
                    int _e217 = a_1;
                    S1_Number _e219 = sum[_e217];
                    int _e222 = a_1;
                    S1_Number _e225 = load_buf2_(((at + 3u) + uint(_e222)));
                    S1_Number _e226 = w_1;
                    S1_Number _e227 = op_mul(_e225, _e226);
                    S1_Number _e228 = op_add(_e219, _e227);
                    sum[_e215] = _e228;
                }
            }
        }
    }
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e259 = a_2;
            a_2 = (_e259 + 1);
        }
        loop_init_5 = false;
        int _e238 = a_2;
        if ((_e238 < 3)) {
        } else {
            break;
        }
        {
            v = _e13;
            int _e241 = a_2;
            S1_Number _e243 = weight[_e241];
            bool _e244 = op_less(_e13, _e243);
            if (_e244) {
                int _e245 = a_2;
                S1_Number _e247 = sum[_e245];
                int _e248 = a_2;
                S1_Number _e250 = weight[_e248];
                S1_Number _e251 = op_div(_e247, _e250);
                v = _e251;
            }
            int _e254 = a_2;
            S1_Number _e257 = v;
            store_buf1_(((i_1 * 4u) + uint(_e254)), _e257);
        }
    }
    S1_Number _e265 = fluid;
    store_buf1_(((i_1 * 4u) + 3u), _e265);
    store_buf0_(i_1, _e13);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Number {
    float v;
};
struct Params {
    uvec4 dims;
    uvec4 stride;
    uvec4 c[6];
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_grid[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_pressure[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number pick(uvec4 words, uint k_3) {
    return S1_Number(uintBitsToFloat(words[int((k_3 - 4u * (k_3 / 4u)))]));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint vector(uint k_4) {
    return (k_4 / 4u);
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_res(uint k_5, S1_Number a_16) {
    float v_2 = a_16.v;
    b_out[k_5] = floatBitsToUint(v_2);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf1_(uint k_6) {
    uint _e3 = b_pressure[k_6];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf2_res(uint k_7) {
    uint _e3 = b_grid[k_7];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    int count = 0;
    S1_Number left = S1_Number(0.0);
    int a_3 = 0;
    S1_Number value = S1_Number(0.0);
    uint i = id_1.x;
    uint _e5 = b_params.dims.w;
    if ((i >= _e5)) {
        return;
    }
    S1_Number _e8 = whole(0);
    left = _e8;
    S1_Number _e16 = load_buf2_res(((i * 4u) + 3u));
    bool _e17 = op_less(_e8, _e16);
    if (_e17) {
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e81 = a_3;
                a_3 = (_e81 + 1);
            }
            loop_init = false;
            int _e21 = a_3;
            if ((_e21 < 3)) {
            } else {
                break;
            }
            {
                int _e25 = a_3;
                uint k_12 = b_params.stride[_e25];
                uint _e28 = (i / k_12);
                int _e31 = a_3;
                uint _e33 = b_params.dims[_e31];
                uint c = (_e28 - _e33 * (_e28 / _e33));
                int _e35 = a_3;
                uint axis = uint(_e35);
                uint _e39 = vector(axis);
                uvec4 _e41 = b_params.c[_e39];
                S1_Number _e42 = pick(_e41, axis);
                int _e47 = a_3;
                uint _e49 = b_params.dims[_e47];
                if (((c + 1u) < _e49)) {
                    S1_Number _e54 = load_buf2_res(((i * 4u) + axis));
                    S1_Number _e55 = op_add(_e54, _e42);
                    S1_Number _e56 = left;
                    S1_Number _e58 = load_buf1_((i + k_12));
                    S1_Number _e59 = op_sub(_e58, _e55);
                    S1_Number _e60 = op_add(_e56, _e59);
                    left = _e60;
                    int _e61 = count;
                    count = (_e61 + 1);
                }
                if ((c > 0u)) {
                    S1_Number _e70 = load_buf2_res((((i - k_12) * 4u) + axis));
                    S1_Number _e71 = op_add(_e70, _e42);
                    S1_Number _e72 = left;
                    S1_Number _e74 = load_buf1_((i - k_12));
                    S1_Number _e75 = op_add(_e74, _e71);
                    S1_Number _e76 = op_add(_e72, _e75);
                    left = _e76;
                    int _e77 = count;
                    count = (_e77 + 1);
                }
            }
        }
    }
    value = _e8;
    int _e84 = count;
    if ((_e84 > 0)) {
        S1_Number _e87 = left;
        int _e88 = count;
        S1_Number _e89 = whole(_e88);
        S1_Number _e90 = op_div(_e87, _e89);
        S1_Number _e91 = load_buf1_(i);
        S1_Number _e93 = whole(2);
        S1_Number _e94 = op_mul(_e90, _e93);
        S1_Number _e95 = op_add(_e91, _e94);
        S1_Number _e97 = whole(3);
        S1_Number _e98 = op_div(_e95, _e97);
        value = _e98;
    }
    S1_Number _e99 = value;
    store_buf0_res(i, _e99);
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
struct S2_Wide {
    uint low;
    uint high;
};
struct Params {
    uvec4 dims;
    uvec4 stride;
    uvec4 c[6];
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_grid[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number pick(uvec4 words, uint k_3) {
    if (((k_3 - 2u * (k_3 / 2u)) == 0u)) {
        S1_Number _e8 = _number(words.x, words.y);
        return _e8;
    }
    S1_Number _e11 = _number(words.z, words.w);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint vector(uint k_4) {
    return (k_4 / 2u);
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_res(uint k_5, S1_Number a_23) {
    b_out[(k_5 * 2u)] = a_23.low;
    b_out[((k_5 * 2u) + 1u)] = a_23.high;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf1_(uint k_6) {
    uint _e5 = b_pressure[(k_6 * 2u)];
    uint _e12 = b_pressure[((k_6 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf2_res(uint k_7) {
    uint _e5 = b_grid[(k_7 * 2u)];
    uint _e12 = b_grid[((k_7 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    int count = 0;
    S1_Number left = S1_Number(0u, 0u);
    int a_3 = 0;
    S1_Number value = S1_Number(0u, 0u);
    uint i_1 = id_1.x;
    uint _e5 = b_params.dims.w;
    if ((i_1 >= _e5)) {
        return;
    }
    S1_Number _e8 = whole(0);
    left = _e8;
    S1_Number _e16 = load_buf2_res(((i_1 * 4u) + 3u));
    bool _e17 = op_less(_e8, _e16);
    if (_e17) {
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e81 = a_3;
                a_3 = (_e81 + 1);
            }
            loop_init_1 = false;
            int _e21 = a_3;
            if ((_e21 < 3)) {
            } else {
                break;
            }
            {
                int _e25 = a_3;
                uint k_12 = b_params.stride[_e25];
                uint _e28 = (i_1 / k_12);
                int _e31 = a_3;
                uint _e33 = b_params.dims[_e31];
                uint c = (_e28 - _e33 * (_e28 / _e33));
                int _e35 = a_3;
                uint axis = uint(_e35);
                uint _e39 = vector(axis);
                uvec4 _e41 = b_params.c[_e39];
                S1_Number _e42 = pick(_e41, axis);
                int _e47 = a_3;
                uint _e49 = b_params.dims[_e47];
                if (((c + 1u) < _e49)) {
                    S1_Number _e54 = load_buf2_res(((i_1 * 4u) + axis));
                    S1_Number _e55 = op_add(_e54, _e42);
                    S1_Number _e56 = left;
                    S1_Number _e58 = load_buf1_((i_1 + k_12));
                    S1_Number _e59 = op_sub(_e58, _e55);
                    S1_Number _e60 = op_add(_e56, _e59);
                    left = _e60;
                    int _e61 = count;
                    count = (_e61 + 1);
                }
                if ((c > 0u)) {
                    S1_Number _e70 = load_buf2_res((((i_1 - k_12) * 4u) + axis));
                    S1_Number _e71 = op_add(_e70, _e42);
                    S1_Number _e72 = left;
                    S1_Number _e74 = load_buf1_((i_1 - k_12));
                    S1_Number _e75 = op_add(_e74, _e71);
                    S1_Number _e76 = op_add(_e72, _e75);
                    left = _e76;
                    int _e77 = count;
                    count = (_e77 + 1);
                }
            }
        }
    }
    value = _e8;
    int _e84 = count;
    if ((_e84 > 0)) {
        S1_Number _e87 = left;
        int _e88 = count;
        S1_Number _e89 = whole(_e88);
        S1_Number _e90 = op_div(_e87, _e89);
        S1_Number _e91 = load_buf1_(i_1);
        S1_Number _e93 = whole(2);
        S1_Number _e94 = op_mul(_e90, _e93);
        S1_Number _e95 = op_add(_e91, _e94);
        S1_Number _e97 = whole(3);
        S1_Number _e98 = op_div(_e95, _e97);
        value = _e98;
    }
    S1_Number _e99 = value;
    store_buf0_res(i_1, _e99);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_grid[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_pressure[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_res_res(uint k_8, S1_Number a_17) {
    float v_2 = a_17.v;
    b_out[k_8] = floatBitsToUint(v_2);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf1_res(uint k_9) {
    uint _e3 = b_particles[k_9];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf2_res_res(uint k_10) {
    uint _e3 = b_grid[k_10];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf3_(uint k_11) {
    uint _e3 = b_pressure[k_11];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL((R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    uint cell_1 = 0u;
    S1_Number f_1[3] = S1_Number[3](S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    int a_4 = 0;
    S1_Number x = S1_Number(0.0);
    int a_5 = 0;
    S1_Number v_1 = S1_Number(0.0);
    int base[3] = int[3](0, 0, 0);
    S1_Number part[3] = S1_Number[3](S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    S1_Number slope[3] = S1_Number[3](S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    S1_Number gradient[3] = S1_Number[3](S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    int t_1 = 0;
    S1_Number shift_1 = S1_Number(0.0);
    S1_Number pos_1 = S1_Number(0.0);
    bool local = false;
    bool local_1 = false;
    int corner = 0;
    uint j = 0u;
    S1_Number w_2[3] = S1_Number[3](S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    S1_Number dw[3] = S1_Number[3](S1_Number(0.0), S1_Number(0.0), S1_Number(0.0));
    bool valid = false;
    int t_2 = 0;
    bool local_2 = false;
    int t_3 = 0;
    S1_Number before = S1_Number(0.0);
    S1_Number more = S1_Number(0.0);
    int side = 0;
    bool local_3 = false;
    uint j_1 = 0u;
    S1_Number w_3 = S1_Number(0.0);
    S1_Number x_1 = S1_Number(0.0);
    uint i = id_2.x;
    uint _e5 = b_params.stride.w;
    if ((i >= _e5)) {
        return;
    }
    uint width = b_params.c[5].w;
    S1_Number _e13 = whole(0);
    S1_Number _e15 = whole(1);
    S1_Number _e17 = whole(2);
    S1_Number _e18 = op_div(_e15, _e17);
    f_1 = S1_Number[3](_e13, _e13, _e13);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e51 = a_4;
            a_4 = (_e51 + 1);
        }
        loop_init = false;
        int _e26 = a_4;
        if ((_e26 < 3)) {
        } else {
            break;
        }
        {
            int _e29 = a_4;
            S1_Number _e32 = load_buf1_res(((i * width) + uint(_e29)));
            x = _e32;
            S1_Number _e34 = x;
            int _e35 = floor_int(_e34);
            uint _e36 = cell_1;
            int _e40 = a_4;
            uint _e42 = b_params.stride[_e40];
            cell_1 = (_e36 + (uint(_e35) * _e42));
            int _e45 = a_4;
            S1_Number _e47 = x;
            S1_Number _e48 = whole(_e35);
            S1_Number _e49 = op_sub(_e47, _e48);
            f_1[_e45] = _e49;
        }
    }
    uint _e53 = cell_1;
    uint _e57 = b_params.dims.w;
    if ((_e53 >= _e57)) {
        return;
    }
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e481 = a_5;
            a_5 = (_e481 + 1);
        }
        loop_init_1 = false;
        int _e62 = a_5;
        if ((_e62 < 3)) {
        } else {
            break;
        }
        {
            int _e64 = a_5;
            uint axis = uint(_e64);
            int _e68 = a_5;
            uint k_12 = b_params.stride[_e68];
            uint _e73 = vector(axis);
            uvec4 _e75 = b_params.c[_e73];
            S1_Number _e76 = pick(_e75, axis);
            S1_Number _e81 = load_buf1_res((((i * width) + 3u) + axis));
            v_1 = _e81;
            if ((width == 15u)) {
                base = int[3](0, 0, 0);
                part = S1_Number[3](_e13, _e13, _e13);
                slope = S1_Number[3](_e13, _e13, _e13);
                gradient = S1_Number[3](_e13, _e13, _e13);
                t_1 = 0;
                bool loop_init_2 = true;
                while(true) {
                    if (!loop_init_2) {
                        int _e165 = t_1;
                        t_1 = (_e165 + 1);
                    }
                    loop_init_2 = false;
                    int _e99 = t_1;
                    if ((_e99 < 3)) {
                    } else {
                        break;
                    }
                    {
                        shift_1 = _e18;
                        int _e102 = a_5;
                        int _e103 = t_1;
                        if ((_e102 == _e103)) {
                            shift_1 = _e15;
                        }
                        int _e106 = t_1;
                        S1_Number _e109 = load_buf1_res(((i * width) + uint(_e106)));
                        S1_Number _e110 = shift_1;
                        S1_Number _e111 = op_sub(_e109, _e110);
                        pos_1 = _e111;
                        int _e115 = t_1;
                        uint _e117 = b_params.dims[_e115];
                        S1_Number _e121 = whole(int((_e117 - 1u)));
                        int _e122 = a_5;
                        int _e123 = t_1;
                        if (!((_e122 == _e123))) {
                            S1_Number _e128 = pos_1;
                            bool _e129 = op_less(_e13, _e128);
                            if (_e129) {
                                S1_Number _e132 = pos_1;
                                bool _e133 = op_less(_e132, _e121);
                                local_1 = _e133;
                            } else {
                                local_1 = false;
                            }
                            bool _e135 = local_1;
                            local = _e135;
                        } else {
                            local = true;
                        }
                        bool _e137 = local;
                        if (_e137) {
                            int _e138 = t_1;
                            slope[_e138] = _e15;
                        }
                        int _e140 = a_5;
                        int _e141 = t_1;
                        if ((_e140 != _e141)) {
                            S1_Number _e143 = pos_1;
                            bool _e144 = op_less(_e143, _e13);
                            if (_e144) {
                                pos_1 = _e13;
                            }
                            S1_Number _e145 = pos_1;
                            bool _e146 = op_less(_e121, _e145);
                            if (_e146) {
                                pos_1 = _e121;
                            }
                        }
                        int _e147 = t_1;
                        S1_Number _e149 = pos_1;
                        int _e150 = floor_int(_e149);
                        base[_e147] = _e150;
                        S1_Number _e151 = pos_1;
                        bool _e152 = op_less(_e151, _e13);
                        if (_e152) {
                            int _e153 = t_1;
                            base[_e153] = -1;
                        }
                        int _e156 = t_1;
                        S1_Number _e158 = pos_1;
                        int _e159 = t_1;
                        int _e161 = base[_e159];
                        S1_Number _e162 = whole(_e161);
                        S1_Number _e163 = op_sub(_e158, _e162);
                        part[_e156] = _e163;
                    }
                }
                v_1 = _e13;
                corner = 0;
                bool loop_init_3 = true;
                while(true) {
                    if (!loop_init_3) {
                        int _e319 = corner;
                        corner = (_e319 + 1);
                    }
                    loop_init_3 = false;
                    int _e170 = corner;
                    if ((_e170 < 8)) {
                    } else {
                        break;
                    }
                    {
                        j = 0u;
                        w_2 = S1_Number[3](_e13, _e13, _e13);
                        dw = S1_Number[3](_e13, _e13, _e13);
                        valid = true;
                        t_2 = 0;
                        bool loop_init_4 = true;
                        while(true) {
                            if (!loop_init_4) {
                                int _e251 = t_2;
                                t_2 = (_e251 + 1);
                            }
                            loop_init_4 = false;
                            int _e183 = t_2;
                            if ((_e183 < 3)) {
                            } else {
                                break;
                            }
                            {
                                int _e185 = corner;
                                int _e186 = t_2;
                                int high = ((_e185 >> uint(_e186)) & 1);
                                int _e191 = t_2;
                                int _e193 = base[_e191];
                                int index = (_e193 + high);
                                if (!((index < 0))) {
                                    int _e200 = a_5;
                                    int _e201 = t_2;
                                    int _e209 = t_2;
                                    uint _e211 = b_params.dims[_e209];
                                    local_2 = ((index + ((_e200 == _e201) ? 1 : 0)) >= int(_e211));
                                } else {
                                    local_2 = true;
                                }
                                bool _e215 = local_2;
                                if (_e215) {
                                    valid = false;
                                    break;
                                }
                                uint _e217 = j;
                                int _e221 = t_2;
                                uint _e223 = b_params.stride[_e221];
                                j = (_e217 + (uint(index) * _e223));
                                if ((high != 0)) {
                                    int _e228 = t_2;
                                    int _e230 = t_2;
                                    S1_Number _e232 = part[_e230];
                                    w_2[_e228] = _e232;
                                    int _e233 = t_2;
                                    int _e235 = t_2;
                                    S1_Number _e237 = slope[_e235];
                                    dw[_e233] = _e237;
                                } else {
                                    int _e238 = t_2;
                                    int _e240 = t_2;
                                    S1_Number _e242 = part[_e240];
                                    S1_Number _e243 = op_sub(_e15, _e242);
                                    w_2[_e238] = _e243;
                                    int _e244 = t_2;
                                    int _e246 = t_2;
                                    S1_Number _e248 = slope[_e246];
                                    S1_Number _e249 = op_neg(_e248);
                                    dw[_e244] = _e249;
                                }
                            }
                        }
                        bool _e253 = valid;
                        if (!(_e253)) {
                            continue;
                        }
                        uint _e255 = j;
                        S1_Number _e256 = load_buf3_(_e255);
                        uint _e257 = j;
                        S1_Number _e259 = load_buf3_((_e257 + k_12));
                        S1_Number _e260 = op_sub(_e256, _e259);
                        S1_Number _e261 = op_add(_e76, _e260);
                        uint _e262 = j;
                        S1_Number _e266 = load_buf2_res_res(((_e262 * 4u) + axis));
                        S1_Number _e267 = op_add(_e266, _e261);
                        S1_Number _e268 = v_1;
                        S1_Number _e270 = w_2[0];
                        S1_Number _e272 = w_2[1];
                        S1_Number _e273 = op_mul(_e270, _e272);
                        S1_Number _e275 = w_2[2];
                        S1_Number _e276 = op_mul(_e273, _e275);
                        S1_Number _e277 = op_mul(_e267, _e276);
                        S1_Number _e278 = op_add(_e268, _e277);
                        v_1 = _e278;
                        S1_Number _e281 = gradient[0];
)"
R"(                        S1_Number _e283 = dw[0];
                        S1_Number _e285 = w_2[1];
                        S1_Number _e286 = op_mul(_e283, _e285);
                        S1_Number _e288 = w_2[2];
                        S1_Number _e289 = op_mul(_e286, _e288);
                        S1_Number _e290 = op_mul(_e267, _e289);
                        S1_Number _e291 = op_add(_e281, _e290);
                        gradient[0] = _e291;
                        S1_Number _e294 = gradient[1];
                        S1_Number _e296 = w_2[0];
                        S1_Number _e298 = dw[1];
                        S1_Number _e299 = op_mul(_e296, _e298);
                        S1_Number _e301 = w_2[2];
                        S1_Number _e302 = op_mul(_e299, _e301);
                        S1_Number _e303 = op_mul(_e267, _e302);
                        S1_Number _e304 = op_add(_e294, _e303);
                        gradient[1] = _e304;
                        S1_Number _e307 = gradient[2];
                        S1_Number _e309 = w_2[0];
                        S1_Number _e311 = w_2[1];
                        S1_Number _e312 = op_mul(_e309, _e311);
                        S1_Number _e314 = dw[2];
                        S1_Number _e315 = op_mul(_e312, _e314);
                        S1_Number _e316 = op_mul(_e267, _e315);
                        S1_Number _e317 = op_add(_e307, _e316);
                        gradient[2] = _e317;
                    }
                }
                t_3 = 0;
                bool loop_init_5 = true;
                while(true) {
                    if (!loop_init_5) {
                        int _e340 = t_3;
                        t_3 = (_e340 + 1);
                    }
                    loop_init_5 = false;
                    int _e324 = t_3;
                    if ((_e324 < 3)) {
                    } else {
                        break;
                    }
                    {
                        int _e329 = a_5;
                        int _e332 = t_3;
                        int _e336 = t_3;
                        S1_Number _e338 = gradient[_e336];
                        store_buf0_res_res((((i * width) + 6u) + uint(((_e329 * 3) + _e332))), _e338);
                    }
                }
            } else {
                before = _e13;
                more = _e13;
                uint _e344 = cell_1;
                uint _e345 = (_e344 / k_12);
                int _e348 = a_5;
                uint _e350 = b_params.dims[_e348];
                uint c = (_e345 - _e350 * (_e345 / _e350));
                side = 0;
                bool loop_init_6 = true;
                while(true) {
                    if (!loop_init_6) {
                        int _e415 = side;
                        side = (_e415 + 1);
                    }
                    loop_init_6 = false;
                    int _e355 = side;
                    if ((_e355 < 2)) {
                    } else {
                        break;
                    }
                    {
                        int _e357 = side;
                        if ((_e357 == 0)) {
                            int _e366 = a_5;
                            uint _e368 = b_params.dims[_e366];
                            local_3 = ((c + 1u) >= _e368);
                        } else {
                            local_3 = false;
                        }
                        bool _e371 = local_3;
                        int _e372 = side;
                        if ((_e371 || ((_e372 == 1) && (c == 0u)))) {
                            continue;
                        }
                        uint _e379 = cell_1;
                        j_1 = _e379;
                        int _e381 = a_5;
                        S1_Number _e383 = f_1[_e381];
                        w_3 = _e383;
                        int _e385 = side;
                        if ((_e385 == 1)) {
                            uint _e388 = cell_1;
                            j_1 = (_e388 - k_12);
                            int _e390 = a_5;
                            S1_Number _e392 = f_1[_e390];
                            S1_Number _e393 = op_sub(_e15, _e392);
                            w_3 = _e393;
                        }
                        uint _e394 = j_1;
                        S1_Number _e395 = load_buf3_(_e394);
                        uint _e396 = j_1;
                        S1_Number _e398 = load_buf3_((_e396 + k_12));
                        S1_Number _e399 = op_sub(_e395, _e398);
                        S1_Number _e400 = op_add(_e76, _e399);
                        S1_Number _e401 = before;
                        uint _e402 = j_1;
                        S1_Number _e406 = load_buf2_res_res(((_e402 * 4u) + axis));
                        S1_Number _e407 = w_3;
                        S1_Number _e408 = op_mul(_e406, _e407);
                        S1_Number _e409 = op_add(_e401, _e408);
                        before = _e409;
                        S1_Number _e410 = more;
                        S1_Number _e411 = w_3;
                        S1_Number _e412 = op_mul(_e400, _e411);
                        S1_Number _e413 = op_add(_e410, _e412);
                        more = _e413;
                    }
                }
                S1_Number _e417 = v_1;
                S1_Number _e418 = more;
                S1_Number _e419 = before;
                S1_Number _e420 = v_1;
                S1_Number _e421 = op_sub(_e419, _e420);
                uint _e425 = vector(10u);
                uvec4 _e427 = b_params.c[_e425];
                S1_Number _e429 = pick(_e427, 10u);
                S1_Number _e430 = op_mul(_e421, _e429);
                S1_Number _e431 = op_add(_e418, _e430);
                S1_Number _e432 = op_add(_e417, _e431);
                v_1 = _e432;
            }
            uint _e437 = vector((axis + 3u));
            uvec4 _e439 = b_params.c[_e437];
            S1_Number _e442 = pick(_e439, (axis + 3u));
            uint _e447 = vector((axis + 6u));
            uvec4 _e449 = b_params.c[_e447];
            S1_Number _e452 = pick(_e449, (axis + 6u));
            S1_Number _e455 = load_buf1_res(((i * width) + axis));
            S1_Number _e456 = v_1;
            uint _e460 = vector(9u);
            uvec4 _e462 = b_params.c[_e460];
            S1_Number _e464 = pick(_e462, 9u);
            S1_Number _e465 = op_mul(_e456, _e464);
            S1_Number _e466 = op_add(_e455, _e465);
            x_1 = _e466;
            S1_Number _e468 = x_1;
            bool _e469 = op_less(_e468, _e442);
            if (_e469) {
                x_1 = _e442;
                v_1 = _e13;
            }
            S1_Number _e470 = x_1;
            bool _e471 = op_less(_e452, _e470);
            if (_e471) {
                x_1 = _e452;
                v_1 = _e13;
            }
            S1_Number _e474 = x_1;
            store_buf0_res_res(((i * width) + axis), _e474);
            S1_Number _e479 = v_1;
            store_buf0_res_res((((i * width) + 3u) + axis), _e479);
        }
    }
    return;
}

)")),
NEMI_COMPUTE_GLSL(R"(void store_buf0_res_res(uint k_8, S1_Number a_24) {
    b_out[(k_8 * 2u)] = a_24.low;
    b_out[((k_8 * 2u) + 1u)] = a_24.high;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf1_res(uint k_9) {
    uint _e5 = b_particles[(k_9 * 2u)];
    uint _e12 = b_particles[((k_9 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf2_res_res(uint k_10) {
    uint _e5 = b_grid[(k_10 * 2u)];
    uint _e12 = b_grid[((k_10 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf3_(uint k_11) {
    uint _e5 = b_pressure[(k_11 * 2u)];
    uint _e12 = b_pressure[((k_11 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL((R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    uint cell_1 = 0u;
    S1_Number f_1[3] = S1_Number[3](S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    int a_4 = 0;
    S1_Number x = S1_Number(0u, 0u);
    int a_5 = 0;
    S1_Number v_1 = S1_Number(0u, 0u);
    int base[3] = int[3](0, 0, 0);
    S1_Number part[3] = S1_Number[3](S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    S1_Number slope[3] = S1_Number[3](S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    S1_Number gradient[3] = S1_Number[3](S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    int t_1 = 0;
    S1_Number shift_1 = S1_Number(0u, 0u);
    S1_Number pos_1 = S1_Number(0u, 0u);
    bool local = false;
    bool local_1 = false;
    int corner = 0;
    uint j = 0u;
    S1_Number w_2[3] = S1_Number[3](S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    S1_Number dw[3] = S1_Number[3](S1_Number(0u, 0u), S1_Number(0u, 0u), S1_Number(0u, 0u));
    bool valid = false;
    int t_2 = 0;
    bool local_2 = false;
    int t_3 = 0;
    S1_Number before = S1_Number(0u, 0u);
    S1_Number more = S1_Number(0u, 0u);
    int side = 0;
    bool local_3 = false;
    uint j_1 = 0u;
    S1_Number w_3 = S1_Number(0u, 0u);
    S1_Number x_1 = S1_Number(0u, 0u);
    uint i_1 = id_2.x;
    uint _e5 = b_params.stride.w;
    if ((i_1 >= _e5)) {
        return;
    }
    uint width = b_params.c[5].w;
    S1_Number _e13 = whole(0);
    S1_Number _e15 = whole(1);
    S1_Number _e17 = whole(2);
    S1_Number _e18 = op_div(_e15, _e17);
    f_1 = S1_Number[3](_e13, _e13, _e13);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e51 = a_4;
            a_4 = (_e51 + 1);
        }
        loop_init_1 = false;
        int _e26 = a_4;
        if ((_e26 < 3)) {
        } else {
            break;
        }
        {
            int _e29 = a_4;
            S1_Number _e32 = load_buf1_res(((i_1 * width) + uint(_e29)));
            x = _e32;
            S1_Number _e34 = x;
            int _e35 = floor_int(_e34);
            uint _e36 = cell_1;
            int _e40 = a_4;
            uint _e42 = b_params.stride[_e40];
            cell_1 = (_e36 + (uint(_e35) * _e42));
            int _e45 = a_4;
            S1_Number _e47 = x;
            S1_Number _e48 = whole(_e35);
            S1_Number _e49 = op_sub(_e47, _e48);
            f_1[_e45] = _e49;
        }
    }
    uint _e53 = cell_1;
    uint _e57 = b_params.dims.w;
    if ((_e53 >= _e57)) {
        return;
    }
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e481 = a_5;
            a_5 = (_e481 + 1);
        }
        loop_init_2 = false;
        int _e62 = a_5;
        if ((_e62 < 3)) {
        } else {
            break;
        }
        {
            int _e64 = a_5;
            uint axis = uint(_e64);
            int _e68 = a_5;
            uint k_12 = b_params.stride[_e68];
            uint _e73 = vector(axis);
            uvec4 _e75 = b_params.c[_e73];
            S1_Number _e76 = pick(_e75, axis);
            S1_Number _e81 = load_buf1_res((((i_1 * width) + 3u) + axis));
            v_1 = _e81;
            if ((width == 15u)) {
                base = int[3](0, 0, 0);
                part = S1_Number[3](_e13, _e13, _e13);
                slope = S1_Number[3](_e13, _e13, _e13);
                gradient = S1_Number[3](_e13, _e13, _e13);
                t_1 = 0;
                bool loop_init_3 = true;
                while(true) {
                    if (!loop_init_3) {
                        int _e165 = t_1;
                        t_1 = (_e165 + 1);
                    }
                    loop_init_3 = false;
                    int _e99 = t_1;
                    if ((_e99 < 3)) {
                    } else {
                        break;
                    }
                    {
                        shift_1 = _e18;
                        int _e102 = a_5;
                        int _e103 = t_1;
                        if ((_e102 == _e103)) {
                            shift_1 = _e15;
                        }
                        int _e106 = t_1;
                        S1_Number _e109 = load_buf1_res(((i_1 * width) + uint(_e106)));
                        S1_Number _e110 = shift_1;
                        S1_Number _e111 = op_sub(_e109, _e110);
                        pos_1 = _e111;
                        int _e115 = t_1;
                        uint _e117 = b_params.dims[_e115];
                        S1_Number _e121 = whole(int((_e117 - 1u)));
                        int _e122 = a_5;
                        int _e123 = t_1;
                        if (!((_e122 == _e123))) {
                            S1_Number _e128 = pos_1;
                            bool _e129 = op_less(_e13, _e128);
                            if (_e129) {
                                S1_Number _e132 = pos_1;
                                bool _e133 = op_less(_e132, _e121);
                                local_1 = _e133;
                            } else {
                                local_1 = false;
                            }
                            bool _e135 = local_1;
                            local = _e135;
                        } else {
                            local = true;
                        }
                        bool _e137 = local;
                        if (_e137) {
                            int _e138 = t_1;
                            slope[_e138] = _e15;
                        }
                        int _e140 = a_5;
                        int _e141 = t_1;
                        if ((_e140 != _e141)) {
                            S1_Number _e143 = pos_1;
                            bool _e144 = op_less(_e143, _e13);
                            if (_e144) {
                                pos_1 = _e13;
                            }
                            S1_Number _e145 = pos_1;
                            bool _e146 = op_less(_e121, _e145);
                            if (_e146) {
                                pos_1 = _e121;
                            }
                        }
                        int _e147 = t_1;
                        S1_Number _e149 = pos_1;
                        int _e150 = floor_int(_e149);
                        base[_e147] = _e150;
                        S1_Number _e151 = pos_1;
                        bool _e152 = op_less(_e151, _e13);
                        if (_e152) {
                            int _e153 = t_1;
                            base[_e153] = -1;
                        }
                        int _e156 = t_1;
                        S1_Number _e158 = pos_1;
                        int _e159 = t_1;
                        int _e161 = base[_e159];
                        S1_Number _e162 = whole(_e161);
                        S1_Number _e163 = op_sub(_e158, _e162);
                        part[_e156] = _e163;
                    }
                }
                v_1 = _e13;
                corner = 0;
                bool loop_init_4 = true;
                while(true) {
                    if (!loop_init_4) {
                        int _e319 = corner;
                        corner = (_e319 + 1);
                    }
                    loop_init_4 = false;
                    int _e170 = corner;
                    if ((_e170 < 8)) {
                    } else {
                        break;
                    }
                    {
                        j = 0u;
                        w_2 = S1_Number[3](_e13, _e13, _e13);
                        dw = S1_Number[3](_e13, _e13, _e13);
                        valid = true;
                        t_2 = 0;
                        bool loop_init_5 = true;
                        while(true) {
                            if (!loop_init_5) {
                                int _e251 = t_2;
                                t_2 = (_e251 + 1);
                            }
                            loop_init_5 = false;
                            int _e183 = t_2;
                            if ((_e183 < 3)) {
                            } else {
                                break;
                            }
                            {
                                int _e185 = corner;
                                int _e186 = t_2;
                                int high_1 = ((_e185 >> uint(_e186)) & 1);
                                int _e191 = t_2;
                                int _e193 = base[_e191];
                                int index = (_e193 + high_1);
                                if (!((index < 0))) {
                                    int _e200 = a_5;
                                    int _e201 = t_2;
                                    int _e209 = t_2;
                                    uint _e211 = b_params.dims[_e209];
                                    local_2 = ((index + ((_e200 == _e201) ? 1 : 0)) >= int(_e211));
                                } else {
                                    local_2 = true;
                                }
                                bool _e215 = local_2;
                                if (_e215) {
                                    valid = false;
                                    break;
                                }
                                uint _e217 = j;
                                int _e221 = t_2;
                                uint _e223 = b_params.stride[_e221];
                                j = (_e217 + (uint(index) * _e223));
                                if ((high_1 != 0)) {
                                    int _e228 = t_2;
                                    int _e230 = t_2;
                                    S1_Number _e232 = part[_e230];
                                    w_2[_e228] = _e232;
                                    int _e233 = t_2;
                                    int _e235 = t_2;
                                    S1_Number _e237 = slope[_e235];
                                    dw[_e233] = _e237;
                                } else {
                                    int _e238 = t_2;
                                    int _e240 = t_2;
                                    S1_Number _e242 = part[_e240];
                                    S1_Number _e243 = op_sub(_e15, _e242);
                                    w_2[_e238] = _e243;
                                    int _e244 = t_2;
                                    int _e246 = t_2;
                                    S1_Number _e248 = slope[_e246];
                                    S1_Number _e249 = op_neg(_e248);
                                    dw[_e244] = _e249;
                                }
                            }
                        }
                        bool _e253 = valid;
                        if (!(_e253)) {
                            continue;
                        }
                        uint _e255 = j;
                        S1_Number _e256 = load_buf3_(_e255);
                        uint _e257 = j;
                        S1_Number _e259 = load_buf3_((_e257 + k_12));
                        S1_Number _e260 = op_sub(_e256, _e259);
                        S1_Number _e261 = op_add(_e76, _e260);
                        uint _e262 = j;
                        S1_Number _e266 = load_buf2_res_res(((_e262 * 4u) + axis));
                        S1_Number _e267 = op_add(_e266, _e261);
                        S1_Number _e268 = v_1;
                        S1_Number _e270 = w_2[0];
                        S1_Number _e272 = w_2[1];
                        S1_Number _e273 = op_mul(_e270, _e272);
                        S1_Number _e275 = w_2[2];
                        S1_Number _e276 = op_mul(_e273, _e275);
                        S1_Number _e277 = op_mul(_e267, _e276);
                        S1_Number _e278 = op_add(_e268, _e277);
)"
R"(                        v_1 = _e278;
                        S1_Number _e281 = gradient[0];
                        S1_Number _e283 = dw[0];
                        S1_Number _e285 = w_2[1];
                        S1_Number _e286 = op_mul(_e283, _e285);
                        S1_Number _e288 = w_2[2];
                        S1_Number _e289 = op_mul(_e286, _e288);
                        S1_Number _e290 = op_mul(_e267, _e289);
                        S1_Number _e291 = op_add(_e281, _e290);
                        gradient[0] = _e291;
                        S1_Number _e294 = gradient[1];
                        S1_Number _e296 = w_2[0];
                        S1_Number _e298 = dw[1];
                        S1_Number _e299 = op_mul(_e296, _e298);
                        S1_Number _e301 = w_2[2];
                        S1_Number _e302 = op_mul(_e299, _e301);
                        S1_Number _e303 = op_mul(_e267, _e302);
                        S1_Number _e304 = op_add(_e294, _e303);
                        gradient[1] = _e304;
                        S1_Number _e307 = gradient[2];
                        S1_Number _e309 = w_2[0];
                        S1_Number _e311 = w_2[1];
                        S1_Number _e312 = op_mul(_e309, _e311);
                        S1_Number _e314 = dw[2];
                        S1_Number _e315 = op_mul(_e312, _e314);
                        S1_Number _e316 = op_mul(_e267, _e315);
                        S1_Number _e317 = op_add(_e307, _e316);
                        gradient[2] = _e317;
                    }
                }
                t_3 = 0;
                bool loop_init_6 = true;
                while(true) {
                    if (!loop_init_6) {
                        int _e340 = t_3;
                        t_3 = (_e340 + 1);
                    }
                    loop_init_6 = false;
                    int _e324 = t_3;
                    if ((_e324 < 3)) {
                    } else {
                        break;
                    }
                    {
                        int _e329 = a_5;
                        int _e332 = t_3;
                        int _e336 = t_3;
                        S1_Number _e338 = gradient[_e336];
                        store_buf0_res_res((((i_1 * width) + 6u) + uint(((_e329 * 3) + _e332))), _e338);
                    }
                }
            } else {
                before = _e13;
                more = _e13;
                uint _e344 = cell_1;
                uint _e345 = (_e344 / k_12);
                int _e348 = a_5;
                uint _e350 = b_params.dims[_e348];
                uint c = (_e345 - _e350 * (_e345 / _e350));
                side = 0;
                bool loop_init_7 = true;
                while(true) {
                    if (!loop_init_7) {
                        int _e415 = side;
                        side = (_e415 + 1);
                    }
                    loop_init_7 = false;
                    int _e355 = side;
                    if ((_e355 < 2)) {
                    } else {
                        break;
                    }
                    {
                        int _e357 = side;
                        if ((_e357 == 0)) {
                            int _e366 = a_5;
                            uint _e368 = b_params.dims[_e366];
                            local_3 = ((c + 1u) >= _e368);
                        } else {
                            local_3 = false;
                        }
                        bool _e371 = local_3;
                        int _e372 = side;
                        if ((_e371 || ((_e372 == 1) && (c == 0u)))) {
                            continue;
                        }
                        uint _e379 = cell_1;
                        j_1 = _e379;
                        int _e381 = a_5;
                        S1_Number _e383 = f_1[_e381];
                        w_3 = _e383;
                        int _e385 = side;
                        if ((_e385 == 1)) {
                            uint _e388 = cell_1;
                            j_1 = (_e388 - k_12);
                            int _e390 = a_5;
                            S1_Number _e392 = f_1[_e390];
                            S1_Number _e393 = op_sub(_e15, _e392);
                            w_3 = _e393;
                        }
                        uint _e394 = j_1;
                        S1_Number _e395 = load_buf3_(_e394);
                        uint _e396 = j_1;
                        S1_Number _e398 = load_buf3_((_e396 + k_12));
                        S1_Number _e399 = op_sub(_e395, _e398);
                        S1_Number _e400 = op_add(_e76, _e399);
                        S1_Number _e401 = before;
                        uint _e402 = j_1;
                        S1_Number _e406 = load_buf2_res_res(((_e402 * 4u) + axis));
                        S1_Number _e407 = w_3;
                        S1_Number _e408 = op_mul(_e406, _e407);
                        S1_Number _e409 = op_add(_e401, _e408);
                        before = _e409;
                        S1_Number _e410 = more;
                        S1_Number _e411 = w_3;
                        S1_Number _e412 = op_mul(_e400, _e411);
                        S1_Number _e413 = op_add(_e410, _e412);
                        more = _e413;
                    }
                }
                S1_Number _e417 = v_1;
                S1_Number _e418 = more;
                S1_Number _e419 = before;
                S1_Number _e420 = v_1;
                S1_Number _e421 = op_sub(_e419, _e420);
                uint _e425 = vector(10u);
                uvec4 _e427 = b_params.c[_e425];
                S1_Number _e429 = pick(_e427, 10u);
                S1_Number _e430 = op_mul(_e421, _e429);
                S1_Number _e431 = op_add(_e418, _e430);
                S1_Number _e432 = op_add(_e417, _e431);
                v_1 = _e432;
            }
            uint _e437 = vector((axis + 3u));
            uvec4 _e439 = b_params.c[_e437];
            S1_Number _e442 = pick(_e439, (axis + 3u));
            uint _e447 = vector((axis + 6u));
            uvec4 _e449 = b_params.c[_e447];
            S1_Number _e452 = pick(_e449, (axis + 6u));
            S1_Number _e455 = load_buf1_res(((i_1 * width) + axis));
            S1_Number _e456 = v_1;
            uint _e460 = vector(9u);
            uvec4 _e462 = b_params.c[_e460];
            S1_Number _e464 = pick(_e462, 9u);
            S1_Number _e465 = op_mul(_e456, _e464);
            S1_Number _e466 = op_add(_e455, _e465);
            x_1 = _e466;
            S1_Number _e468 = x_1;
            bool _e469 = op_less(_e468, _e442);
            if (_e469) {
                x_1 = _e442;
                v_1 = _e13;
            }
            S1_Number _e470 = x_1;
            bool _e471 = op_less(_e452, _e470);
            if (_e471) {
                x_1 = _e452;
                v_1 = _e13;
            }
            S1_Number _e474 = x_1;
            store_buf0_res_res(((i_1 * width) + axis), _e474);
            S1_Number _e479 = v_1;
            store_buf0_res_res((((i_1 * width) + 3u) + axis), _e479);
        }
    }
    return;
}

)"))};

inline Kernel gather(bool exact) {
    if (exact)
        return {joined(kMetal, {0, 16, 17, 18, 2, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 9, 34, 35, 36, 37, 38, 39, 40}),
            joined(kGlsl, {0, 18, 2, 3, 4, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41}), 3};
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17}), 3};
}

inline Kernel relax(bool exact) {
    if (exact)
        return {joined(kMetal, {0, 16, 17, 18, 2, 19, 20, 33, 45, 46, 30, 24, 21, 22, 23, 25, 26, 27, 28, 29, 31, 34, 35, 36, 37, 47, 39, 48}),
            joined(kGlsl, {0, 51, 43, 44, 4, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 33, 35, 36, 37, 52, 53, 54, 55, 56, 57}), 3};
    return {joined(kMetal, {0, 1, 2, 3, 7, 41, 42, 11, 6, 4, 10, 12, 43, 14, 44}),
            joined(kGlsl, {0, 42, 43, 44, 4, 5, 6, 8, 9, 12, 13, 45, 46, 47, 48, 49, 50}), 3};
}

inline Kernel advance(bool exact) {
    if (exact)
        return {joined(kMetal, {0, 16, 17, 18, 2, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 45, 46, 33, 34, 35, 36, 37, 47, 39, 51, 52}),
            joined(kGlsl, {0, 18, 58, 59, 60, 4, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 35, 36, 37, 52, 53, 66, 67, 68, 69, 70}), 4};
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 41, 42, 7, 8, 11, 10, 12, 43, 14, 49, 50}),
            joined(kGlsl, {0, 1, 58, 59, 60, 4, 5, 6, 7, 8, 9, 10, 12, 13, 45, 46, 61, 62, 63, 64, 65}), 4};
}

} // namespace nemi::compute::liqua_flip
