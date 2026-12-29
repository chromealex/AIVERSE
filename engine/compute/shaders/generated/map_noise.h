// Made by tools/fledge/shaders.py from map_noise.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::map_noise {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct Point {
    S1_Wide x;
    S1_Wide y;
    S1_Wide z;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 seed;
    int4 shape;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide down(S1_Wide a, uint k) {
    uint sign_ = uint(int(a.high) >> 31);
    if (k == 32u) {
        return S1_Wide{a.high, sign_};
    }
    return S1_Wide{(a.low >> k) | (a.high << (32u - k)), (a.high >> k) | (sign_ << (32u - k))};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int cell_of(S1_Wide a) {
    return int(down(a, uint(16)).low);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide whole(uint low) {
    return S1_Wide{low, uint(0)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide fraction(S1_Wide a) {
    return whole(a.low & 65535u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide op_add(S1_Wide a, S1_Wide b) {
    uint low = a.low + b.low;
    return S1_Wide{low, (a.high + b.high) + select(uint(0), uint(1), low < a.low)};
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide op_mul(S1_Wide a, S1_Wide b) {
    S1_Wide p = product_u32(a.low, b.low);
    return S1_Wide{p.low, (p.high + product_u32(a.low, b.high).low) + product_u32(a.high, b.low).low};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide times(S1_Wide a, S1_Wide b) {
    return down(op_mul(a, b), uint(16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide op_sub(S1_Wide a, S1_Wide b) {
    return S1_Wide{a.low - b.low, (a.high - b.high) - select(uint(0), uint(1), a.low < b.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide wide(int a) {
    return S1_Wide{uint(a), uint(a >> 31)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide fade(S1_Wide t) {
    S1_Wide inner = op_add(times(t, op_sub(op_mul(wide(6), t), wide(983040))), wide(655360));
    return times(times(times(t, t), t), inner);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide blend(S1_Wide a, S1_Wide b, uint use_b) {
    uint m = uint(0) - use_b;
    return S1_Wide{(a.low & (~m)) | (b.low & m), (a.high & (~m)) | (b.high & m)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide op_neg(S1_Wide a) {
    return op_sub(whole(uint(0)), a);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide gradient3(uint h, S1_Wide x, S1_Wide y, S1_Wide z) {
    uint k = h - ((product_u32(h, uint(2863311531u)).high >> 3) * 12u);
    S1_Wide a = blend(x, y, uint(k >= 8u));
    S1_Wide b = blend(z, y, uint(k < 4u));
    return times(op_add(blend(a, op_neg(a), k & 1u), blend(b, op_neg(b), (k >> 1) & 1u)), wide(46341));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint mix_bits(uint a) {
    uint x = (a ^ (a >> 16)) * 2146121005u;
    x = (x ^ (x >> 15)) * 2221713035u;
    return x ^ (x >> 16);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint hash(int3 cell, uint seed) {
    uint h = mix_bits(seed ^ 2654435769u);
    h = mix_bits(h ^ (uint(cell.x) * 668265261u));
    h = mix_bits(h ^ (uint(cell.y) * 374761393u));
    return mix_bits(h ^ (uint(cell.z) * 3550635116u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide between(S1_Wide a, S1_Wide b, S1_Wide t) {
    return op_add(a, times(op_sub(b, a), t));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool op_less(S1_Wide a, S1_Wide b) {
    if (a.high != b.high) {
        return int(a.high) < int(b.high);
    }
    return a.low < b.low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int clamped(S1_Wide a) {
    if (op_less(a, wide(-65536))) {
        return -65536;
    }
    if (op_less(wide(65536), a)) {
        return 65536;
    }
    return int(a.low);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide bits_down(S1_Wide a, uint k) {
    if (k >= 32u) {
        return whole(a.high >> (k - 32u));
    }
    return S1_Wide{(a.low >> k) | (a.high << (32u - k)), a.high >> k};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide scaled(S1_Wide a, uint by) {
    uint n = a.high >> 31;
    S1_Wide p = op_mul(blend(a, op_neg(a), n), whole(by));
    return blend(bits_down(p, uint(16)), op_neg(bits_down(op_add(p, whole(uint(65535))), uint(16))), n);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int space_noise(S1_Wide x, S1_Wide y, S1_Wide z, uint seed) {
    int3 cell = int3(cell_of(x), cell_of(y), cell_of(z));
    S1_Wide fx = fraction(x);
    S1_Wide u = fade(fx);
    S1_Wide v = fade(fraction(y));
    S1_Wide line = u;
    S1_Wide plane = u;
    S1_Wide all_ = u;
    for (int k = 0, k_end1 = 4; k < k_end1; k++) {
        int3 at = int3(0, k & 1, k >> 1);
        S1_Wide fy = op_sub(fraction(y), wide(at.y * 65536));
        S1_Wide fz = op_sub(fraction(z), wide(at.z * 65536));
        S1_Wide a = gradient3(hash(cell + at, seed), fx, fy, fz);
        S1_Wide b = gradient3(hash(cell + at + int3(1, 0, 0), seed), op_sub(fx, wide(65536)), fy, fz);
        S1_Wide e = between(a, b, u);
        if (at.y == 0) {
            line = e;
            continue;
        }
        S1_Wide face = between(line, e, v);
        if (at.z == 0) {
            plane = face;
        } else {
            all_ = between(plane, face, fade(fraction(z)));
        }
    }
    return clamped(scaled(all_, uint(80000)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int value_noise(S1_Wide x, S1_Wide y, uint seed) {
    int cx = cell_of(x);
    int cy = cell_of(y);
    S1_Wide a = wide(int(hash(int3(cx, cy, 0), seed) >> 15) - 65536);
    S1_Wide b = wide(int(hash(int3(cx + 1, cy, 0), seed) >> 15) - 65536);
    S1_Wide c = wide(int(hash(int3(cx, cy + 1, 0), seed) >> 15) - 65536);
    S1_Wide d = wide(int(hash(int3(cx + 1, cy + 1, 0), seed) >> 15) - 65536);
    S1_Wide u = fade(fraction(x));
    return clamped(between(between(a, b, u), between(c, d, u), fade(fraction(y))));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide gradient2(uint h, S1_Wide x, S1_Wide y) {
    uint k = h & 7u;
    if (k == 0u) {
        return x;
    }
    if (k == 1u) {
        return op_neg(x);
    }
    if (k == 2u) {
        return y;
    }
    if (k == 3u) {
        return op_neg(y);
    }
    S1_Wide a = blend(x, op_neg(x), k & 1u);
    S1_Wide b = blend(y, op_neg(y), (k >> 1) & 1u);
    return times(op_add(a, b), wide(46341));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int gradient_noise(S1_Wide x, S1_Wide y, uint seed) {
    int cx = cell_of(x);
    int cy = cell_of(y);
    S1_Wide fx = fraction(x);
    S1_Wide fy = fraction(y);
    S1_Wide one = wide(65536);
    S1_Wide a = gradient2(hash(int3(cx, cy, 0), seed), fx, fy);
    S1_Wide b = gradient2(hash(int3(cx + 1, cy, 0), seed), op_sub(fx, one), fy);
    S1_Wide c = gradient2(hash(int3(cx, cy + 1, 0), seed), fx, op_sub(fy, one));
    S1_Wide d = gradient2(hash(int3(cx + 1, cy + 1, 0), seed), op_sub(fx, one), op_sub(fy, one));
    S1_Wide u = fade(fx);
    return clamped(times(between(between(a, b, u), between(c, d, u), fade(fy)), wide(92682)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int plain(Point p, uint seed, int dims, bool values) {
    if (dims == 3) {
        return space_noise(p.x, p.y, p.z, seed);
    }
    if (values) {
        return value_noise(p.x, p.y, seed);
    }
    return gradient_noise(p.x, p.y, seed);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide ratio(S1_Wide a, uint b) {
    if (a.high == 0u) {
        return S1_Wide{a.low / b, uint(0)};
    }
    uint high = a.high / b;
    uint r = a.high % b;
    uint low = uint(0);
    for (int i = 0, i_end2 = 32; i < i_end2; i++) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide size(S1_Wide a) {
    if (is_negative(a)) {
        return op_neg(a);
    }
    return a;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide quotient(S1_Wide a, uint b) {
    S1_Wide q = ratio(size(a), b);
    if (is_negative(a)) {
        return op_neg(q);
    }
    return q;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide shift(Point at, int3 by, uint seed, int dims, bool values) {
    Point p = Point{op_add(at.x, wide(by.x)), op_add(at.y, wide(by.y)), op_add(at.z, wide(by.z))};
    S1_Wide sum = wide(0);
    for (int o = 0, o_end3 = 3; o < o_end3; o++) {
        sum = op_add(sum, times(wide(plain(p, seed + (uint(o) * 2654435769u), dims, values)), whole(uint(65536) >> uint(o))));
        p = Point{op_add(p.x, p.x), op_add(p.y, p.y), op_add(p.z, p.z)};
    }
    return wide(clamped(quotient(op_mul(sum, wide(65536)), uint(114688))));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide ridge(S1_Wide n, int part) {
    if (part <= 0) {
        return n;
    }
    S1_Wide a = op_sub(wide(65536), size(n));
    S1_Wide square = times(a, a);
    return op_add(n, times(op_sub(op_sub(op_add(square, square), wide(65536)), n), wide(part)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_zero(S1_Wide a) {
    return (a.low | a.high) == 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_positive(S1_Wide a) {
    return (!is_negative(a)) && (!is_zero(a));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int octaves(Point at, uint seed, int count, int gain, int ridged, int dims, bool values) {
    Point p = at;
    S1_Wide sum = wide(0);
    S1_Wide norm = wide(0);
    S1_Wide weight = wide(65536);
    for (int o = 0, o_end4 = count; o < o_end4; o++) {
        S1_Wide n = ridge(wide(plain(p, seed + (uint(o) * 2654435769u), dims, values)), ridged);
        sum = op_add(sum, times(n, weight));
        norm = op_add(norm, weight);
        weight = times(weight, wide(gain));
        p = Point{op_add(p.x, p.x), op_add(p.y, p.y), op_add(p.z, p.z)};
        if (!is_positive(weight)) {
            break;
        }
    }
    if (!is_positive(norm)) {
        return 0;
    }
    return clamped(quotient(op_mul(sum, wide(65536)), norm.low));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint2* points [[buffer(0)]], device int* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint2 a = points[3u * i];
    uint2 b = points[(3u * i) + 1u];
    uint2 c = points[(3u * i) + 2u];
    Point p = Point{S1_Wide{a.x, a.y}, S1_Wide{b.x, b.y}, S1_Wide{c.x, c.y}};
    uint kind = params.info.y;
    uint seed = params.seed.x;
    int dims = select(2, 3, (kind == 2u) || (kind == 4u));
    if (kind < 3u) {
        out[i] = plain(p, seed, dims, kind == 0u);
        return;
    }
    bool values = params.info.w != 0u;
    if (params.shape.z > 0) {
        S1_Wide far = wide(params.shape.z);
        S1_Wide x = shift(p, int3(340787, 85197, 22113), seed ^ 5369127u, dims, values);
        S1_Wide y = shift(p, int3(128451, 612399, 90001), seed ^ 2890556u, dims, values);
        S1_Wide z = wide(0);
        if (dims == 3) {
            z = shift(p, int3(777013, 31337, 450071), seed ^ 31249u, dims, values);
        }
        p = Point{op_add(p.x, times(x, far)), op_add(p.y, times(y, far)), op_add(p.z, times(z, far))};
    }
    out[i] = octaves(p, seed, int(params.info.z), params.shape.x, params.shape.y, dims, values);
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
struct Point {
    S1_Wide x;
    S1_Wide y;
    S1_Wide z;
};
struct Params {
    uvec4 info;
    uvec4 seed;
    ivec4 shape;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec2 b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { int b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide down(S1_Wide a, uint k) {
    uint sign_ = uint((int(a.high) >> 31u));
    if ((k == 32u)) {
        return S1_Wide(a.high, sign_);
    }
    return S1_Wide(((a.low >> uint(k)) | (a.high << uint((32u - k)))), ((a.high >> uint(k)) | (sign_ << uint((32u - k)))));
}

)"),
NEMI_COMPUTE_GLSL(R"(int cell_of(S1_Wide a_1) {
    S1_Wide _e2 = down(a_1, 16u);
    return int(_e2.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide whole(uint low) {
    return S1_Wide(low, 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide fraction(S1_Wide a_2) {
    S1_Wide _e4 = whole((a_2.low & 65535u));
    return _e4;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide op_add(S1_Wide a_3, S1_Wide b) {
    uint low_2 = (a_3.low + b.low);
    return S1_Wide(low_2, ((a_3.high + b.high) + ((low_2 < a_3.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide product_u32_(uint a_4, uint b_1) {
    uint a0_ = (a_4 & 65535u);
    uint a1_ = (a_4 >> 16u);
    uint b0_ = (b_1 & 65535u);
    uint b1_ = (b_1 >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S1_Wide(((p00_ & 65535u) | (middle << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide op_mul(S1_Wide a_5, S1_Wide b_2) {
    S1_Wide _e4 = product_u32_(a_5.low, b_2.low);
    S1_Wide _e9 = product_u32_(a_5.low, b_2.high);
    S1_Wide _e14 = product_u32_(a_5.high, b_2.low);
    return S1_Wide(_e4.low, ((_e4.high + _e9.low) + _e14.low));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide times(S1_Wide a_6, S1_Wide b_3) {
    S1_Wide _e2 = op_mul(a_6, b_3);
    S1_Wide _e4 = down(_e2, 16u);
    return _e4;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide op_sub(S1_Wide a_7, S1_Wide b_4) {
    return S1_Wide((a_7.low - b_4.low), ((a_7.high - b_4.high) - ((a_7.low < b_4.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide wide(int a_8) {
    return S1_Wide(uint(a_8), uint((a_8 >> 31u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide fade(S1_Wide t) {
    S1_Wide _e2 = wide(6);
    S1_Wide _e3 = op_mul(_e2, t);
    S1_Wide _e5 = wide(983040);
    S1_Wide _e6 = op_sub(_e3, _e5);
    S1_Wide _e7 = times(t, _e6);
    S1_Wide _e9 = wide(655360);
    S1_Wide _e10 = op_add(_e7, _e9);
    S1_Wide _e11 = times(t, t);
    S1_Wide _e12 = times(_e11, t);
    S1_Wide _e13 = times(_e12, _e10);
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide blend(S1_Wide a_9, S1_Wide b_5, uint use_b) {
    uint m = (0u - use_b);
    return S1_Wide(((a_9.low & ~(m)) | (b_5.low & m)), ((a_9.high & ~(m)) | (b_5.high & m)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide op_neg(S1_Wide a_10) {
    S1_Wide _e2 = whole(0u);
    S1_Wide _e3 = op_sub(_e2, a_10);
    return _e3;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide gradient3_(uint h, S1_Wide x, S1_Wide y, S1_Wide z_1) {
    S1_Wide _e5 = product_u32_(h, 2863311531u);
    uint k_3 = (h - ((_e5.high >> 3u) * 12u));
    S1_Wide _e15 = blend(x, y, uint((k_3 >= 8u)));
    S1_Wide _e19 = blend(z_1, y, uint((k_3 < 4u)));
    S1_Wide _e20 = op_neg(_e15);
    S1_Wide _e23 = blend(_e15, _e20, (k_3 & 1u));
    S1_Wide _e24 = op_neg(_e19);
    S1_Wide _e29 = blend(_e19, _e24, ((k_3 >> 1u) & 1u));
    S1_Wide _e30 = op_add(_e23, _e29);
    S1_Wide _e32 = wide(46341);
    S1_Wide _e33 = times(_e30, _e32);
    return _e33;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint mix_bits(uint a_11) {
    uint x_1 = 0u;
    x_1 = ((a_11 ^ (a_11 >> 16u)) * 2146121005u);
    uint _e7 = x_1;
    uint _e8 = x_1;
    x_1 = ((_e7 ^ (_e8 >> 15u)) * 2221713035u);
    uint _e14 = x_1;
    uint _e15 = x_1;
    return (_e14 ^ (_e15 >> 16u));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint hash(ivec3 cell, uint seed) {
    uint h_1 = 0u;
    uint _e4 = mix_bits((seed ^ 2654435769u));
    h_1 = _e4;
    uint _e6 = h_1;
    uint _e12 = mix_bits((_e6 ^ (uint(cell.x) * 668265261u)));
    h_1 = _e12;
    uint _e13 = h_1;
    uint _e19 = mix_bits((_e13 ^ (uint(cell.y) * 374761393u)));
    h_1 = _e19;
    uint _e20 = h_1;
    uint _e26 = mix_bits((_e20 ^ (uint(cell.z) * 3550635116u)));
    return _e26;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide between(S1_Wide a_12, S1_Wide b_6, S1_Wide t_1) {
    S1_Wide _e3 = op_sub(b_6, a_12);
    S1_Wide _e4 = times(_e3, t_1);
    S1_Wide _e5 = op_add(a_12, _e4);
    return _e5;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Wide a_13, S1_Wide b_7) {
    if ((a_13.high != b_7.high)) {
        return (int(a_13.high) < int(b_7.high));
    }
    return (a_13.low < b_7.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(int clamped(S1_Wide a_14) {
    S1_Wide _e2 = wide(-65536);
    bool _e3 = op_less(a_14, _e2);
    if (_e3) {
        return -65536;
    }
    S1_Wide _e6 = wide(65536);
    bool _e7 = op_less(_e6, a_14);
    if (_e7) {
        return 65536;
    }
    return int(a_14.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide bits_down(S1_Wide a_15, uint k_1) {
    if ((k_1 >= 32u)) {
        S1_Wide _e9 = whole((a_15.high >> uint((k_1 - 32u))));
        return _e9;
    }
    return S1_Wide(((a_15.low >> uint(k_1)) | (a_15.high << uint((32u - k_1)))), (a_15.high >> uint(k_1)));
}

)"),
NEMI_COMPUTE_GLSL(R"(int space_noise(S1_Wide x_2, S1_Wide y_1, S1_Wide z_2, uint seed_1) {
    S1_Wide line = S1_Wide(0u, 0u);
    S1_Wide plane = S1_Wide(0u, 0u);
    S1_Wide all_ = S1_Wide(0u, 0u);
    int k_2 = 0;
    int _e4 = cell_of(x_2);
    int _e5 = cell_of(y_1);
    int _e6 = cell_of(z_2);
    ivec3 cell_1 = ivec3(_e4, _e5, _e6);
    S1_Wide _e8 = fraction(x_2);
    S1_Wide _e9 = fade(_e8);
    S1_Wide _e10 = fraction(y_1);
    S1_Wide _e11 = fade(_e10);
    line = _e9;
    plane = _e9;
    all_ = _e9;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e68 = k_2;
            k_2 = (_e68 + 1);
        }
        loop_init = false;
        int _e18 = k_2;
        if ((_e18 < 4)) {
        } else {
            break;
        }
        {
            int _e20 = k_2;
            int _e23 = k_2;
            ivec3 at_2 = ivec3(0, (_e20 & 1), (_e23 >> 1u));
            S1_Wide _e28 = fraction(y_1);
            S1_Wide _e32 = wide((at_2.y * 65536));
            S1_Wide _e33 = op_sub(_e28, _e32);
            S1_Wide _e34 = fraction(z_2);
            S1_Wide _e38 = wide((at_2.z * 65536));
            S1_Wide _e39 = op_sub(_e34, _e38);
            uint _e41 = hash((cell_1 + at_2), seed_1);
            S1_Wide _e42 = gradient3_(_e41, _e8, _e33, _e39);
            uint _e49 = hash(((cell_1 + at_2) + ivec3(1, 0, 0)), seed_1);
            S1_Wide _e51 = wide(65536);
            S1_Wide _e52 = op_sub(_e8, _e51);
            S1_Wide _e53 = gradient3_(_e49, _e52, _e33, _e39);
            S1_Wide _e54 = between(_e42, _e53, _e9);
            if ((at_2.y == 0)) {
                line = _e54;
                continue;
            }
            S1_Wide _e58 = line;
            S1_Wide _e59 = between(_e58, _e54, _e11);
            if ((at_2.z == 0)) {
                plane = _e59;
            } else {
                S1_Wide _e63 = plane;
                S1_Wide _e64 = fraction(z_2);
                S1_Wide _e65 = fade(_e64);
                S1_Wide _e66 = between(_e63, _e59, _e65);
                all_ = _e66;
            }
        }
    }
    S1_Wide a_2_ = all_;
    uint n_4_ = (a_2_.high >> 31u);
    S1_Wide _e75 = op_neg(a_2_);
    S1_Wide _e76 = blend(a_2_, _e75, n_4_);
    S1_Wide _e77 = whole(80000u);
    S1_Wide _e78 = op_mul(_e76, _e77);
    S1_Wide _e80 = bits_down(_e78, 16u);
    S1_Wide _e82 = whole(65535u);
    S1_Wide _e83 = op_add(_e78, _e82);
    S1_Wide _e85 = bits_down(_e83, 16u);
    S1_Wide _e86 = op_neg(_e85);
    S1_Wide _e87 = blend(_e80, _e86, n_4_);
    int _e88 = clamped(_e87);
    return _e88;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide gradient2_(uint h_2, S1_Wide x_3, S1_Wide y_2) {
    uint k_4 = (h_2 & 7u);
    if ((k_4 == 0u)) {
        return x_3;
    }
    if ((k_4 == 1u)) {
        S1_Wide _e9 = op_neg(x_3);
        return _e9;
    }
    if ((k_4 == 2u)) {
        return y_2;
    }
    if ((k_4 == 3u)) {
        S1_Wide _e14 = op_neg(y_2);
        return _e14;
    }
    S1_Wide _e15 = op_neg(x_3);
    S1_Wide _e18 = blend(x_3, _e15, (k_4 & 1u));
    S1_Wide _e19 = op_neg(y_2);
    S1_Wide _e24 = blend(y_2, _e19, ((k_4 >> 1u) & 1u));
    S1_Wide _e25 = op_add(_e18, _e24);
    S1_Wide _e27 = wide(46341);
    S1_Wide _e28 = times(_e25, _e27);
    return _e28;
}

)"),
NEMI_COMPUTE_GLSL(R"(int plain(Point p_1, uint seed_2, int dims, bool values) {
    if ((dims == 3)) {
        int _e9 = space_noise(p_1.x, p_1.y, p_1.z, seed_2);
        return _e9;
    }
    if (values) {
        S1_Wide x_6_ = p_1.x;
        S1_Wide y_7_ = p_1.y;
        int _e12 = cell_of(x_6_);
        int _e13 = cell_of(y_7_);
        uint _e16 = hash(ivec3(_e12, _e13, 0), seed_2);
        S1_Wide _e22 = wide((int((_e16 >> 15u)) - 65536));
        uint _e27 = hash(ivec3((_e12 + 1), _e13, 0), seed_2);
        S1_Wide _e33 = wide((int((_e27 >> 15u)) - 65536));
        uint _e38 = hash(ivec3(_e12, (_e13 + 1), 0), seed_2);
        S1_Wide _e44 = wide((int((_e38 >> 15u)) - 65536));
        uint _e51 = hash(ivec3((_e12 + 1), (_e13 + 1), 0), seed_2);
        S1_Wide _e57 = wide((int((_e51 >> 15u)) - 65536));
        S1_Wide _e58 = fraction(x_6_);
        S1_Wide _e59 = fade(_e58);
        S1_Wide _e60 = between(_e22, _e33, _e59);
        S1_Wide _e61 = between(_e44, _e57, _e59);
        S1_Wide _e62 = fraction(y_7_);
        S1_Wide _e63 = fade(_e62);
        S1_Wide _e64 = between(_e60, _e61, _e63);
        int _e65 = clamped(_e64);
        return _e65;
    }
    S1_Wide x_16_ = p_1.x;
    S1_Wide y_17_ = p_1.y;
    int _e68 = cell_of(x_16_);
    int _e69 = cell_of(y_17_);
    S1_Wide _e70 = fraction(x_16_);
    S1_Wide _e71 = fraction(y_17_);
    S1_Wide _e73 = wide(65536);
    uint _e76 = hash(ivec3(_e68, _e69, 0), seed_2);
    S1_Wide _e77 = gradient2_(_e76, _e70, _e71);
    uint _e82 = hash(ivec3((_e68 + 1), _e69, 0), seed_2);
    S1_Wide _e83 = op_sub(_e70, _e73);
    S1_Wide _e84 = gradient2_(_e82, _e83, _e71);
    uint _e89 = hash(ivec3(_e68, (_e69 + 1), 0), seed_2);
    S1_Wide _e90 = op_sub(_e71, _e73);
    S1_Wide _e91 = gradient2_(_e89, _e70, _e90);
    uint _e98 = hash(ivec3((_e68 + 1), (_e69 + 1), 0), seed_2);
    S1_Wide _e99 = op_sub(_e70, _e73);
    S1_Wide _e100 = op_sub(_e71, _e73);
    S1_Wide _e101 = gradient2_(_e98, _e99, _e100);
    S1_Wide _e102 = fade(_e70);
    S1_Wide _e103 = between(_e77, _e84, _e102);
    S1_Wide _e104 = between(_e91, _e101, _e102);
    S1_Wide _e105 = fade(_e71);
    S1_Wide _e106 = between(_e103, _e104, _e105);
    S1_Wide _e108 = wide(92682);
    S1_Wide _e109 = times(_e106, _e108);
    int _e110 = clamped(_e109);
    return _e110;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide ratio(S1_Wide a_16, uint b_8) {
    uint r = 0u;
    uint low_1 = 0u;
    int i = 0;
    if ((a_16.high == 0u)) {
        return S1_Wide((a_16.low / b_8), 0u);
    }
    uint high = (a_16.high / b_8);
    uint _e11 = a_16.high;
    r = (_e11 - b_8 * (_e11 / b_8));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e50 = i;
            i = (_e50 + 1);
        }
        loop_init_1 = false;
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
            r = ((_e28 << 1u) | ((a_16.low >> uint(k_5)) & 1u));
            uint _e39 = r;
            if (((carry != 0u) || (_e39 >= b_8))) {
                uint _e42 = r;
                r = (_e42 - b_8);
                uint _e44 = low_1;
                low_1 = (_e44 | (1u << uint(k_5)));
            }
        }
    }
    uint _e52 = low_1;
    return S1_Wide(_e52, high);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_negative(S1_Wide a_17) {
    return (int(a_17.high) < 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide size(S1_Wide a_18) {
    bool _e1 = is_negative(a_18);
    if (_e1) {
        S1_Wide _e2 = op_neg(a_18);
        return _e2;
    }
    return a_18;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide quotient(S1_Wide a_19, uint b_9) {
    S1_Wide _e2 = size(a_19);
    S1_Wide _e3 = ratio(_e2, b_9);
    bool _e4 = is_negative(a_19);
    if (_e4) {
        S1_Wide _e5 = op_neg(_e3);
        return _e5;
    }
    return _e3;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide shift(Point at, ivec3 by, uint seed_3, int dims_1, bool values_1) {
    Point p_2 = Point(S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u));
    S1_Wide sum = S1_Wide(0u, 0u);
    int o = 0;
    S1_Wide _e7 = wide(by.x);
    S1_Wide _e8 = op_add(at.x, _e7);
    S1_Wide _e11 = wide(by.y);
    S1_Wide _e12 = op_add(at.y, _e11);
    S1_Wide _e15 = wide(by.z);
    S1_Wide _e16 = op_add(at.z, _e15);
    p_2 = Point(_e8, _e12, _e16);
    S1_Wide _e20 = wide(0);
    sum = _e20;
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e61 = o;
            o = (_e61 + 1);
        }
        loop_init_2 = false;
        int _e25 = o;
        if ((_e25 < 3)) {
        } else {
            break;
        }
        {
            S1_Wide _e27 = sum;
            Point _e28 = p_2;
            int _e29 = o;
            int _e34 = plain(_e28, (seed_3 + (uint(_e29) * 2654435769u)), dims_1, values_1);
            S1_Wide _e35 = wide(_e34);
            int _e37 = o;
            S1_Wide _e41 = whole((65536u >> uint(uint(_e37))));
            S1_Wide _e42 = times(_e35, _e41);
            S1_Wide _e43 = op_add(_e27, _e42);
            sum = _e43;
            S1_Wide _e45 = p_2.x;
            S1_Wide _e47 = p_2.x;
            S1_Wide _e48 = op_add(_e45, _e47);
            S1_Wide _e50 = p_2.y;
            S1_Wide _e52 = p_2.y;
            S1_Wide _e53 = op_add(_e50, _e52);
            S1_Wide _e55 = p_2.z;
            S1_Wide _e57 = p_2.z;
            S1_Wide _e58 = op_add(_e55, _e57);
            p_2 = Point(_e48, _e53, _e58);
        }
    }
    S1_Wide _e63 = sum;
    S1_Wide _e65 = wide(65536);
    S1_Wide _e66 = op_mul(_e63, _e65);
    S1_Wide _e68 = quotient(_e66, 114688u);
    int _e69 = clamped(_e68);
    S1_Wide _e70 = wide(_e69);
    return _e70;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide ridge(S1_Wide n, int part) {
    if ((part <= 0)) {
        return n;
    }
    S1_Wide _e5 = wide(65536);
    S1_Wide _e6 = size(n);
    S1_Wide _e7 = op_sub(_e5, _e6);
    S1_Wide _e8 = times(_e7, _e7);
    S1_Wide _e9 = op_add(_e8, _e8);
    S1_Wide _e11 = wide(65536);
    S1_Wide _e12 = op_sub(_e9, _e11);
    S1_Wide _e13 = op_sub(_e12, n);
    S1_Wide _e14 = wide(part);
    S1_Wide _e15 = times(_e13, _e14);
    S1_Wide _e16 = op_add(n, _e15);
    return _e16;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_positive(S1_Wide a_20) {
    bool local = false;
    bool _e1 = is_negative(a_20);
    if (!(_e1)) {
        local = !(((a_20.low | a_20.high) == 0u));
    } else {
        local = false;
    }
    bool _e12 = local;
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(int octaves(Point at_1, uint seed_4, int count, int gain, int ridged, int dims_2, bool values_2) {
    Point p_3 = Point(S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u));
    S1_Wide sum_1 = S1_Wide(0u, 0u);
    S1_Wide norm = S1_Wide(0u, 0u);
    S1_Wide weight = S1_Wide(0u, 0u);
    int o_1 = 0;
    p_3 = at_1;
    S1_Wide _e9 = wide(0);
    sum_1 = _e9;
    S1_Wide _e12 = wide(0);
    norm = _e12;
    S1_Wide _e15 = wide(65536);
    weight = _e15;
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e60 = o_1;
            o_1 = (_e60 + 1);
        }
        loop_init_3 = false;
        int _e19 = o_1;
        if ((_e19 < count)) {
        } else {
            break;
        }
        {
            Point _e21 = p_3;
            int _e22 = o_1;
            int _e27 = plain(_e21, (seed_4 + (uint(_e22) * 2654435769u)), dims_2, values_2);
            S1_Wide _e28 = wide(_e27);
            S1_Wide _e29 = ridge(_e28, ridged);
            S1_Wide _e30 = sum_1;
            S1_Wide _e31 = weight;
            S1_Wide _e32 = times(_e29, _e31);
            S1_Wide _e33 = op_add(_e30, _e32);
            sum_1 = _e33;
            S1_Wide _e34 = norm;
            S1_Wide _e35 = weight;
            S1_Wide _e36 = op_add(_e34, _e35);
            norm = _e36;
            S1_Wide _e37 = weight;
            S1_Wide _e38 = wide(gain);
            S1_Wide _e39 = times(_e37, _e38);
            weight = _e39;
            S1_Wide _e41 = p_3.x;
            S1_Wide _e43 = p_3.x;
            S1_Wide _e44 = op_add(_e41, _e43);
            S1_Wide _e46 = p_3.y;
            S1_Wide _e48 = p_3.y;
            S1_Wide _e49 = op_add(_e46, _e48);
            S1_Wide _e51 = p_3.z;
            S1_Wide _e53 = p_3.z;
            S1_Wide _e54 = op_add(_e51, _e53);
            p_3 = Point(_e44, _e49, _e54);
            S1_Wide _e56 = weight;
            bool _e57 = is_positive(_e56);
            if (!(_e57)) {
                break;
            }
        }
    }
    S1_Wide _e62 = norm;
    bool _e63 = is_positive(_e62);
    if (!(_e63)) {
        return 0;
    }
    S1_Wide _e66 = sum_1;
    S1_Wide _e68 = wide(65536);
    S1_Wide _e69 = op_mul(_e66, _e68);
    uint _e71 = norm.low;
    S1_Wide _e72 = quotient(_e69, _e71);
    int _e73 = clamped(_e72);
    return _e73;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    Point p = Point(S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u));
    S1_Wide z = S1_Wide(0u, 0u);
    Params params = b_params;
    uint i_1 = id.x;
    if ((i_1 >= params.info.x)) {
        return;
    }
    uvec2 a_21 = b_points[(3u * i_1)];
    uvec2 b_10 = b_points[((3u * i_1) + 1u)];
    uvec2 c = b_points[((3u * i_1) + 2u)];
    p = Point(S1_Wide(a_21.x, a_21.y), S1_Wide(b_10.x, b_10.y), S1_Wide(c.x, c.y));
    uint kind = params.info.y;
    uint seed_5 = params.seed.x;
    int dims_3 = (((kind == 2u) || (kind == 4u)) ? 3 : 2);
    if ((kind < 3u)) {
        Point _e53 = p;
        int _e56 = plain(_e53, seed_5, dims_3, (kind == 0u));
        b_out[i_1] = _e56;
        return;
    }
    bool values_3 = (params.info.w != 0u);
    if ((params.shape.z > 0)) {
        S1_Wide _e67 = wide(params.shape.z);
        Point _e68 = p;
        S1_Wide _e75 = shift(_e68, ivec3(340787, 85197, 22113), (seed_5 ^ 5369127u), dims_3, values_3);
        Point _e76 = p;
        S1_Wide _e83 = shift(_e76, ivec3(128451, 612399, 90001), (seed_5 ^ 2890556u), dims_3, values_3);
        S1_Wide _e85 = wide(0);
        z = _e85;
        if ((dims_3 == 3)) {
            Point _e89 = p;
            S1_Wide _e96 = shift(_e89, ivec3(777013, 31337, 450071), (seed_5 ^ 31249u), dims_3, values_3);
            z = _e96;
        }
        S1_Wide _e98 = p.x;
        S1_Wide _e99 = times(_e75, _e67);
        S1_Wide _e100 = op_add(_e98, _e99);
        S1_Wide _e102 = p.y;
        S1_Wide _e103 = times(_e83, _e67);
        S1_Wide _e104 = op_add(_e102, _e103);
        S1_Wide _e106 = p.z;
        S1_Wide _e107 = z;
        S1_Wide _e108 = times(_e107, _e67);
        S1_Wide _e109 = op_add(_e106, _e108);
        p = Point(_e100, _e104, _e109);
    }
    Point _e113 = p;
    int _e121 = octaves(_e113, seed_5, int(params.info.z), params.shape.x, params.shape.y, dims_3, values_3);
    b_out[i_1] = _e121;
    return;
}

)")};

inline Kernel noise() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35}), 2};
}

} // namespace nemi::compute::map_noise
