// Made by tools/fledge/shaders.py from shape_field.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::shape_field {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S2_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Vec {
    S2_Wide x;
    S2_Wide y;
    S2_Wide z;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Sample {
    S2_Wide value;
    S1_Vec slope;
    bool ok;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Lattice {
    S1_Vec cell;
    S1_Vec fraction;
    S1_Vec fade;
    S1_Vec slope;
    S2_Wide seed;
    bool gradients;
    int dims;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Rough {
    float value;
    bool ok;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    float4 origin;
    float4 step_;
    uint4 size_;
    uint4 program;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 real3(uint4 a) {
    return float3(as_type<float>(a.x), as_type<float>(a.y), as_type<float>(a.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 real(uint4 a) {
    return float4(real3(a), as_type<float>(a.w));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float mirrored(float a, bool yes) {
    return select(a, abs(a), yes);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float repeated(float a, float step_, uint count) {
    if ((step_ <= 0.0f) || (int(count) <= 1)) {
        return a;
    }
    float last = float(int(count) - 1);
    float from = a + step_ * last * 0.5f;
    float k = from / step_;
    float near = floor(abs(k) + 0.5f);
    if (k < 0.0f) {
        near = -near;
    }
    return from - step_ * clamp(near, 0.0f, last);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool op_less(S2_Wide a, S2_Wide b) {
    if (a.high != b.high) {
        return int(a.high) < int(b.high);
    }
    return a.low < b.low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide bits(uint high, uint low) {
    return S2_Wide{low, high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool fits(S2_Wide a, int period) {
    if (op_less(a, bits(uint(4294950912u), uint(0))) || op_less(bits(uint(16384), uint(0)), a)) {
        return false;
    }
    return (period >= 0) && (period <= 100000000);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool valid(S1_Vec p, int3 period) {
    return (fits(p.x, period.x) && fits(p.y, period.y)) && fits(p.z, period.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide whole(uint low) {
    return S2_Wide{low, uint(0)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Vec vec_(S2_Wide x, S2_Wide y, S2_Wide z) {
    return S1_Vec{x, y, z};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Sample nothing() {
    S2_Wide zero = whole(uint(0));
    return S1_Sample{zero, vec_(zero, zero, zero), false};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide down(S2_Wide a, uint k) {
    uint sign_ = uint(int(a.high) >> 31);
    if (k == 32u) {
        return S2_Wide{a.high, sign_};
    }
    return S2_Wide{(a.low >> k) | (a.high << (32u - k)), (a.high >> k) | (sign_ << (32u - k))};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide op_sub(S2_Wide a, S2_Wide b) {
    return S2_Wide{a.low - b.low, (a.high - b.high) - select(uint(0), uint(1), a.low < b.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Vec noise_op_sub(S1_Vec a, S1_Vec b) {
    return vec_(op_sub(a.x, b.x), op_sub(a.y, b.y), op_sub(a.z, b.z));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide op_mul(S2_Wide a, S2_Wide b) {
    S2_Wide p = product_u32(a.low, b.low);
    return S2_Wide{p.low, (p.high + product_u32(a.low, b.high).low) + product_u32(a.high, b.low).low};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Vec noise_op_mul(S1_Vec a, S2_Wide n) {
    return vec_(op_mul(a.x, n), op_mul(a.y, n), op_mul(a.z, n));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide one() {
    return whole(uint(65536));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_negative(S2_Wide a) {
    return int(a.high) < 0;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide op_add(S2_Wide a, S2_Wide b) {
    uint low = a.low + b.low;
    return S2_Wide{low, (a.high + b.high) + select(uint(0), uint(1), low < a.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide over(S2_Wide a, uint k) {
    if (!is_negative(a)) {
        return down(a, k);
    }
    return down(op_add(a, whole(uint(4294967295u) >> (32u - k))), k);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide fade_of(S2_Wide t) {
    S2_Wide t2 = over(op_mul(t, t), uint(16));
    return over(op_mul(t2, op_sub(whole(uint(196608)), op_add(t, t))), uint(16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide slope_of(S2_Wide t) {
    return over(op_mul(op_mul(whole(uint(6)), t), op_sub(one(), t)), uint(16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide noise_between(S2_Wide a, S2_Wide b, S2_Wide t) {
    return op_add(a, over(op_mul(op_sub(b, a), t), uint(16)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Vec noise_op_add(S1_Vec a, S1_Vec b) {
    return vec_(op_add(a.x, b.x), op_add(a.y, b.y), op_add(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Sample blend(S1_Sample a, S1_Sample b, S2_Wide fade, S2_Wide slope, int axis) {
    S1_Vec s = vec_(noise_between(a.slope.x, b.slope.x, fade), noise_between(a.slope.y, b.slope.y, fade), noise_between(a.slope.z, b.slope.z, fade));
    S2_Wide more = over(op_mul(op_sub(b.value, a.value), slope), uint(16));
    S2_Wide zero = whole(uint(0));
    if (axis == 0) {
        s = noise_op_add(s, vec_(more, zero, zero));
    }
    if (axis == 1) {
        s = noise_op_add(s, vec_(zero, more, zero));
    }
    if (axis == 2) {
        s = noise_op_add(s, vec_(zero, zero, more));
    }
    return S1_Sample{noise_between(a.value, b.value, fade), s, true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide wide(int a) {
    return S2_Wide{uint(a), uint(a >> 31)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Vec vec_of(int3 a) {
    return vec_(wide(a.x), wide(a.y), wide(a.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide differing(S2_Wide a, S2_Wide b) {
    return S2_Wide{a.low ^ b.low, a.high ^ b.high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide bits_down(S2_Wide a, uint k) {
    if (k >= 32u) {
        return whole(a.high >> (k - 32u));
    }
    return S2_Wide{(a.low >> k) | (a.high << (32u - k)), a.high >> k};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide mixed(S2_Wide a) {
    S2_Wide x = op_mul(differing(a, bits_down(a, uint(30))), S2_Wide{uint(484763065), uint(3210233709u)});
    x = op_mul(differing(x, bits_down(x, uint(27))), S2_Wide{uint(321982955), uint(2496678331u)});
    return differing(x, bits_down(x, uint(31)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide golden() {
    return bits(uint(2654435769u), uint(2135587861));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide hash(S1_Vec cell, S2_Wide seed) {
    S2_Wide a = differing(mixed(seed), mixed(op_add(cell.x, golden())));
    S2_Wide b = differing(a, mixed(op_add(cell.y, bits(uint(3518319154u), uint(3516067075u)))));
    return mixed(differing(b, mixed(op_add(cell.z, bits(uint(2496678331u), uint(321982955))))));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide ratio(S2_Wide a, uint b) {
    if (a.high == 0u) {
        return S2_Wide{a.low / b, uint(0)};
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
    return S2_Wide{low, high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide op_neg(S2_Wide a) {
    return op_sub(whole(uint(0)), a);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide size(S2_Wide a) {
    if (is_negative(a)) {
        return op_neg(a);
    }
    return a;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide quotient(S2_Wide a, uint b) {
    S2_Wide q = ratio(size(a), b);
    if (is_negative(a)) {
        return op_neg(q);
    }
    return q;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide wrap_axis(S2_Wide a, int period) {
    if (period == 0) {
        return a;
    }
    S2_Wide rest = op_sub(a, op_mul(quotient(a, uint(period)), wide(period)));
    if (is_negative(rest)) {
        return op_add(rest, wide(period));
    }
    return rest;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Vec wrap(S1_Vec a, int3 period) {
    return vec_(wrap_axis(a.x, period.x), wrap_axis(a.y, period.y), wrap_axis(a.z, period.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 gradient(S2_Wide h, int dims) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide dot_(S1_Vec a, S1_Vec b) {
    return op_add(op_add(op_mul(a.x, b.x), op_mul(a.y, b.y)), op_mul(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Sample corner(S1_Lattice l, int3 period, int3 at) {
    S1_Vec step_ = vec_of(at);
    S2_Wide key = hash(wrap(noise_op_add(l.cell, step_), period), l.seed);
    if (!l.gradients) {
        return S1_Sample{op_sub(bits_down(key, uint(47)), one()), nothing().slope, true};
    }
    S1_Vec g = vec_of(gradient(key, l.dims));
    return S1_Sample{over(dot_(g, noise_op_sub(l.fraction, noise_op_mul(step_, one()))), uint(16)), g, true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Sample edge(S1_Lattice l, int3 period, int y, int z) {
    return blend(corner(l, period, int3(0, y, z)), corner(l, period, int3(1, y, z)), l.fade.x, l.slope.x, 0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Sample lattice(S1_Vec p, S2_Wide seed, int3 period, bool gradients, int dims) {
    if (!valid(p, period)) {
        return nothing();
    }
    S1_Vec cell = vec_(down(p.x, uint(16)), down(p.y, uint(16)), down(p.z, uint(16)));
    S1_Vec f = noise_op_sub(p, noise_op_mul(cell, one()));
    S1_Lattice l = S1_Lattice{cell, f, vec_(fade_of(f.x), fade_of(f.y), fade_of(f.z)), vec_(slope_of(f.x), slope_of(f.y), slope_of(f.z)), seed, gradients, dims};
    S1_Sample first = nothing();
    S1_Sample plane = nothing();
    for (int k = 0, k_end2 = select(4, 2, dims == 2); k < k_end2; k++) {
        S1_Sample e = edge(l, period, k & 1, k >> 1);
        if ((k & 1) == 0) {
            first = e;
            continue;
        }
        S1_Sample face = blend(first, e, l.fade.y, l.slope.y, 1);
        if (k == 1) {
            plane = face;
        } else {
            plane = blend(plane, face, l.fade.z, l.slope.z, 2);
        }
    }
    return plane;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide _units(float a) {
    int size_ = int(floor(abs(a) * 65536.0f + 0.5f));
    return wide(select(size_, -size_, a < 0.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Rough rough(float3 at, S2_Wide seed, int octaves) {
    float sum = float(0.0f);
    float weight = float(1.0f);
    float3 p = at;
    for (int k = 0, k_end3 = octaves; k < k_end3; k++) {
        if (!(((abs(p.x) < 32768.0f) && (abs(p.y) < 32768.0f)) && (abs(p.z) < 32768.0f))) {
            return S1_Rough{sum, false};
        }
        S1_Sample s = lattice(vec_(_units(p.x), _units(p.y), _units(p.z)), op_add(seed, whole(uint(k))), int3(0, 0, 0), false, 3);
        sum += weight * (float(int(s.value.low)) / 65536.0f);
        weight = weight * 0.5f;
        p = p * 2.0f;
    }
    return S1_Rough{sum, true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float rounded_box(float3 q, float3 size_, float radius) {
    float3 d = abs(q) - (size_ * 0.5f - float3(radius));
    return length(max(d, float3(0.0f))) + min(max(max(d.x, d.y), d.z), 0.0f) - radius;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float cone(float3 q, float height, float low, float high) {
    float h = 0.5f * height;
    float2 p = float2(length(q.xz), q.y);
    float own = high;
    if (p.y < 0.0f) {
        own = low;
    }
    float2 flat = float2(p.x - min(p.x, own), abs(p.y) - h);
    float2 along = float2(high - low, 2.0f * h);
    float t = clamp(((high - p.x) * along.x + (h - p.y) * along.y) / dot(along, along), 0.0f, 1.0f);
    float2 side = float2(p.x - high + along.x * t, p.y - h + along.y * t);
    float d = sqrt(min(dot(flat, flat), dot(side, side)));
    if ((side.x < 0.0f) && (flat.y < 0.0f)) {
        return -d;
    }
    return d;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float ellipsoid(float3 q, float3 size_) {
    float3 r = size_ * 0.5f;
    float a = length(q / r);
    float b = length(q / (r * r));
    if (b > 0.0f) {
        return a * (a - 1.0f) / b;
    }
    return -min(min(r.x, r.y), r.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float shape(uint kind, float3 q, float4 a, float4 b) {
    if (kind == 8u) {
        return rounded_box(q, b.xyz, a.w);
    }
    if (kind == 9u) {
        return length(float3(q.x, q.y - clamp(q.y, (-0.5f) * b.y, 0.5f * b.y), q.z)) - a.w;
    }
    if (kind == 10u) {
        return length(float2(length(q.xz) - a.w, q.y)) - b.w;
    }
    if (kind == 11u) {
        return cone(q, b.y, a.w, b.w);
    }
    if (kind == 12u) {
        return ellipsoid(q, b.xyz);
    }
    return q.y;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float soft_min(float a, float b, float soft) {
    float h = max(soft - abs(a - b), 0.0f) / soft;
    return min(a, b) - h * h * soft * 0.25f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float row_at_buf0(const device float* volume, uint at, float t) {
    return volume[at] + (volume[at + 1u] - volume[at]) * t;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float between_buf1(const device float* volume, uint from, int side, float3 at) {
    float3 p = clamp(at, float3(0.0f), float3(float(side - 1)));
    int x = min(int(p.x), side - 2);
    int y = min(int(p.y), side - 2);
    int z = min(int(p.z), side - 2);
    float3 t = p - float3(float(x), float(y), float(z));
    uint s = uint(side);
    uint i = (from + (((uint(z) * s) + uint(y)) * s)) + uint(x);
    float a = row_at_buf0(volume, i, t.x);
    float b = row_at_buf0(volume, i + s, t.x);
    float c = row_at_buf0(volume, i + (s * s), t.x);
    float d = row_at_buf0(volume, (i + (s * s)) + s, t.x);
    float low = a + (b - a) * t.y;
    return low + (c + (d - c) * t.y - low) * t.z;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 local_point_buf2(const device uint4* program, uint op, float3 point) {
    uint4 flags = program[op + 1u];
    float3 p = float3(mirrored(point.x, (flags.y & 1u) != 0u), mirrored(point.y, (flags.y & 2u) != 0u), mirrored(point.z, (flags.y & 4u) != 0u));
    float3 q = p - real3(program[op + 2u]);
    float4 r0 = real(program[op + 5u]);
    float4 r1 = real(program[op + 6u]);
    if (flags.z != 0u) {
        q = r0.xyz * q.x + r1.xyz * q.y + real3(program[op + 7u]) * q.z;
    }
    float3 step_ = real3(program[op + 8u]);
    uint4 count = program[op + 9u];
    q = float3(repeated(q.x, step_.x, count.x), repeated(q.y, step_.y, count.y), repeated(q.z, step_.z, count.z));
    if (r0.w != 0.0f) {
        float c = cos(r0.w * q.y);
        float s = sin(r0.w * q.y);
        q = float3(c * q.x + s * q.z, q.y, (-s) * q.x + c * q.z);
    }
    if (r1.w != 0.0f) {
        float c = cos(r1.w * q.x);
        float s = sin(r1.w * q.x);
        q = float3(c * q.x + s * q.y, (-s) * q.x + c * q.y, q.z);
    }
    return q;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* program [[buffer(0)]], const device float* volumes [[buffer(1)]], device float* values [[buffer(2)]], device uint2* out [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.size_.w) {
        return;
    }
    uint node = i + params.program.y;
    uint3 cell = uint3(node % params.size_.x, (node / params.size_.x) % params.size_.y, node / (params.size_.x * params.size_.y));
    float3 point = params.origin.xyz + float3(float3(cell)) * params.step_.xyz;
    bool on_side = (((((cell.x == 0u) || (cell.y == 0u)) || (cell.z == 0u)) || ((cell.x + 1u) == params.size_.x)) || ((cell.y + 1u) == params.size_.y)) || ((cell.z + 1u) == params.size_.z);
    uint count = params.program.x;
    uint row = i * count;
    bool ok = true;
    float v = 0.0f;
    for (int j = 0, j_end4 = int(count); j < j_end4; j++) {
        uint op = uint(j) * 12u;
        uint4 head = program[op];
        uint kind = head.x;
        float4 a = real(program[op + 2u]);
        float4 b = real(program[op + 3u]);
        float4 c = real(program[op + 4u]);
        float left = 0.0f;
        float right = 0.0f;
        if (int(head.y) >= 0) {
            left = values[row + head.y];
        }
        if (int(head.z) >= 0) {
            right = values[row + head.z];
        }
        float3 q = point - a.xyz;
        if ((kind < 3u) || ((kind >= 8u) && (kind <= 14u))) {
            q = local_point_buf2(program, op, point);
        }
        if (kind == 0u) {
            v = a.w - length(q);
        } else if (kind == 1u) {
            float3 d = b.xyz * 0.5f - abs(q);
            v = min(min(d.x, d.y), d.z);
        } else if (kind == 2u) {
            v = min(a.w - length(q.xz), 0.5f * b.y - abs(q.y));
        } else if (kind == 3u) {
            float3 at = q / b.xyz + float3(0.5f);
            float to_side = min(min(min(at.x, at.y), min(at.z, 1.0f - at.x)), min(1.0f - at.y, 1.0f - at.z));
            v = min(to_side, between_buf1(volumes, program[op + 1u].w, int(head.w), at * float(int(head.w) - 1)) / 255.0f - c.z);
        } else if (kind == 4u) {
            S1_Rough r = rough(q * c.x, wide(int(program[op + 1u].x)), 1);
            ok = ok && r.ok;
            v = left + c.y * r.value;
        } else if (kind == 5u) {
            v = max(left, right);
        } else if (kind == 6u) {
            v = min(left, -right);
        } else if (kind == 7u) {
            v = min(left, right);
        } else if (kind < 14u) {
            v = -shape(kind, q, a, b);
        } else if (kind == 14u) {
            float step_ = as_type<float>(program[op + 7u].w);
            float3 origin = real3(program[op + 10u]);
            float d = between_buf1(volumes, program[op + 1u].w, int(head.w), (q - origin) / step_);
            v = -(d + length(q - clamp(q, origin, origin + float3(step_ * float(int(head.w) - 1)))));
        } else if (kind == 15u) {
            v = -soft_min(-left, -right, c.w);
        } else if (kind == 16u) {
            v = soft_min(left, -right, c.w);
        } else if (kind == 17u) {
            v = soft_min(left, right, c.w);
        } else if (kind == 18u) {
            v = 0.5f * b.w - abs(left);
        } else if (kind == 19u) {
            v = left + a.w;
        }
        values[row + uint(j)] = v;
    }
    if ((params.program.z != 0u) && on_side) {
        v = min(0.0f, v);
    }
    out[i] = uint2(as_type<uint>(v), select(uint(0), uint(1), ok));
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S2_Wide {
    uint low;
    uint high;
};
struct S1_Vec {
    S2_Wide x;
    S2_Wide y;
    S2_Wide z;
};
struct S1_Sample {
    S2_Wide value;
    S1_Vec slope;
    bool ok;
};
struct S1_Lattice {
    S1_Vec cell;
    S1_Vec fraction;
    S1_Vec fade;
    S1_Vec slope;
    S2_Wide seed;
    bool gradients;
    int dims;
};
struct S1_Rough {
    float value;
    bool ok;
};
struct Params {
    vec4 origin;
    vec4 step_;
    uvec4 size;
    uvec4 program;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec4 b_program[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { float b_volumes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { float b_values[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uvec2 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(vec3 real3_(uvec4 a) {
    return vec3(uintBitsToFloat(a.x), uintBitsToFloat(a.y), uintBitsToFloat(a.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 real(uvec4 a_1) {
    vec3 _e1 = real3_(a_1);
    return vec4(_e1, uintBitsToFloat(a_1.w));
}

)"),
NEMI_COMPUTE_GLSL(R"(float mirrored(float a_2, bool yes) {
    return (yes ? abs(a_2) : a_2);
}

)"),
NEMI_COMPUTE_GLSL(R"(float repeated(float a_3, float step_, uint count) {
    float near = 0.0;
    if (((step_ <= 0.0) || (int(count) <= 1))) {
        return a_3;
    }
    float last_1 = float((int(count) - 1));
    float from_2 = (a_3 + ((step_ * last_1) * 0.5));
    float k_6 = (from_2 / step_);
    near = floor((abs(k_6) + 0.5));
    if ((k_6 < 0.0)) {
        float _e25 = near;
        near = -(_e25);
    }
    float _e27 = near;
    return (from_2 - (step_ * clamp(_e27, 0.0, last_1)));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S2_Wide a_4, S2_Wide b) {
    if ((a_4.high != b.high)) {
        return (int(a_4.high) < int(b.high));
    }
    return (a_4.low < b.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide bits(uint high, uint low) {
    return S2_Wide(low, high);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool fits(S2_Wide a_5, int period) {
    bool local = false;
    S2_Wide _e4 = bits(4294950912u, 0u);
    bool _e5 = op_less(a_5, _e4);
    if (!(_e5)) {
        S2_Wide _e11 = bits(16384u, 0u);
        bool _e12 = op_less(_e11, a_5);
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
NEMI_COMPUTE_GLSL(R"(bool valid(S1_Vec p, ivec3 period_1) {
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
NEMI_COMPUTE_GLSL(R"(S2_Wide whole(uint low_1) {
    return S2_Wide(low_1, 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Vec vec(S2_Wide x, S2_Wide y, S2_Wide z) {
    return S1_Vec(x, y, z);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Sample nothing() {
    S2_Wide _e1 = whole(0u);
    S1_Vec _e2 = vec(_e1, _e1, _e1);
    return S1_Sample(_e1, _e2, false);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide down(S2_Wide a_6, uint k) {
    uint sign_ = uint((int(a_6.high) >> 31u));
    if ((k == 32u)) {
        return S2_Wide(a_6.high, sign_);
    }
    return S2_Wide(((a_6.low >> uint(k)) | (a_6.high << uint((32u - k)))), ((a_6.high >> uint(k)) | (sign_ << uint((32u - k)))));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide op_sub(S2_Wide a_7, S2_Wide b_1) {
    return S2_Wide((a_7.low - b_1.low), ((a_7.high - b_1.high) - ((a_7.low < b_1.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Vec noise_op_sub(S1_Vec a_8, S1_Vec b_2) {
    S2_Wide _e4 = op_sub(a_8.x, b_2.x);
    S2_Wide _e7 = op_sub(a_8.y, b_2.y);
    S2_Wide _e10 = op_sub(a_8.z, b_2.z);
    S1_Vec _e11 = vec(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide product_u32_(uint a_9, uint b_3) {
    uint a0_ = (a_9 & 65535u);
    uint a1_ = (a_9 >> 16u);
    uint b0_ = (b_3 & 65535u);
    uint b1_ = (b_3 >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S2_Wide(((p00_ & 65535u) | (middle << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide op_mul(S2_Wide a_10, S2_Wide b_4) {
    S2_Wide _e4 = product_u32_(a_10.low, b_4.low);
    S2_Wide _e9 = product_u32_(a_10.low, b_4.high);
    S2_Wide _e14 = product_u32_(a_10.high, b_4.low);
    return S2_Wide(_e4.low, ((_e4.high + _e9.low) + _e14.low));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Vec noise_op_mul(S1_Vec a_11, S2_Wide n) {
    S2_Wide _e3 = op_mul(a_11.x, n);
    S2_Wide _e5 = op_mul(a_11.y, n);
    S2_Wide _e7 = op_mul(a_11.z, n);
    S1_Vec _e8 = vec(_e3, _e5, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide one() {
    S2_Wide _e1 = whole(65536u);
    return _e1;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_negative(S2_Wide a_12) {
    return (int(a_12.high) < 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide op_add(S2_Wide a_13, S2_Wide b_5) {
    uint low_4 = (a_13.low + b_5.low);
    return S2_Wide(low_4, ((a_13.high + b_5.high) + ((low_4 < a_13.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide over(S2_Wide a_14, uint k_1) {
    bool _e2 = is_negative(a_14);
    if (!(_e2)) {
        S2_Wide _e4 = down(a_14, k_1);
        return _e4;
    }
    S2_Wide _e10 = whole((4294967295u >> uint((32u - k_1))));
    S2_Wide _e11 = op_add(a_14, _e10);
    S2_Wide _e12 = down(_e11, k_1);
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide fade_of(S2_Wide t) {
    S2_Wide _e1 = op_mul(t, t);
    S2_Wide _e3 = over(_e1, 16u);
    S2_Wide _e5 = whole(196608u);
    S2_Wide _e6 = op_add(t, t);
    S2_Wide _e7 = op_sub(_e5, _e6);
    S2_Wide _e8 = op_mul(_e3, _e7);
    S2_Wide _e10 = over(_e8, 16u);
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide slope_of(S2_Wide t_1) {
    S2_Wide _e2 = whole(6u);
    S2_Wide _e3 = op_mul(_e2, t_1);
    S2_Wide _e4 = one();
    S2_Wide _e5 = op_sub(_e4, t_1);
    S2_Wide _e6 = op_mul(_e3, _e5);
    S2_Wide _e8 = over(_e6, 16u);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide noise_between(S2_Wide a_15, S2_Wide b_6, S2_Wide t_2) {
    S2_Wide _e3 = op_sub(b_6, a_15);
    S2_Wide _e4 = op_mul(_e3, t_2);
    S2_Wide _e6 = over(_e4, 16u);
    S2_Wide _e7 = op_add(a_15, _e6);
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Vec noise_op_add(S1_Vec a_16, S1_Vec b_7) {
    S2_Wide _e4 = op_add(a_16.x, b_7.x);
    S2_Wide _e7 = op_add(a_16.y, b_7.y);
    S2_Wide _e10 = op_add(a_16.z, b_7.z);
    S1_Vec _e11 = vec(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Sample blend(S1_Sample a_17, S1_Sample b_8, S2_Wide fade, S2_Wide slope, int axis) {
    S1_Vec s = S1_Vec(S2_Wide(0u, 0u), S2_Wide(0u, 0u), S2_Wide(0u, 0u));
    S2_Wide _e9 = noise_between(a_17.slope.x, b_8.slope.x, fade);
    S2_Wide _e14 = noise_between(a_17.slope.y, b_8.slope.y, fade);
    S2_Wide _e19 = noise_between(a_17.slope.z, b_8.slope.z, fade);
    S1_Vec _e20 = vec(_e9, _e14, _e19);
    s = _e20;
    S2_Wide _e24 = op_sub(b_8.value, a_17.value);
    S2_Wide _e25 = op_mul(_e24, slope);
    S2_Wide _e27 = over(_e25, 16u);
    S2_Wide _e29 = whole(0u);
    if ((axis == 0)) {
        S1_Vec _e32 = s;
        S1_Vec _e33 = vec(_e27, _e29, _e29);
        S1_Vec _e34 = noise_op_add(_e32, _e33);
        s = _e34;
    }
    if ((axis == 1)) {
        S1_Vec _e37 = s;
        S1_Vec _e38 = vec(_e29, _e27, _e29);
        S1_Vec _e39 = noise_op_add(_e37, _e38);
        s = _e39;
    }
    if ((axis == 2)) {
        S1_Vec _e42 = s;
        S1_Vec _e43 = vec(_e29, _e29, _e27);
        S1_Vec _e44 = noise_op_add(_e42, _e43);
        s = _e44;
    }
    S2_Wide _e47 = noise_between(a_17.value, b_8.value, fade);
    S1_Vec _e48 = s;
    return S1_Sample(_e47, _e48, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide wide(int a_18) {
    return S2_Wide(uint(a_18), uint((a_18 >> 31u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Vec vec_of(ivec3 a_19) {
    S2_Wide _e2 = wide(a_19.x);
    S2_Wide _e4 = wide(a_19.y);
    S2_Wide _e6 = wide(a_19.z);
    S1_Vec _e7 = vec(_e2, _e4, _e6);
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide differing(S2_Wide a_20, S2_Wide b_9) {
    return S2_Wide((a_20.low ^ b_9.low), (a_20.high ^ b_9.high));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide bits_down(S2_Wide a_21, uint k_2) {
    if ((k_2 >= 32u)) {
        S2_Wide _e9 = whole((a_21.high >> uint((k_2 - 32u))));
        return _e9;
    }
    return S2_Wide(((a_21.low >> uint(k_2)) | (a_21.high << uint((32u - k_2)))), (a_21.high >> uint(k_2)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide mixed(S2_Wide a_22) {
    S2_Wide x_1 = S2_Wide(0u, 0u);
    S2_Wide _e2 = bits_down(a_22, 30u);
    S2_Wide _e3 = differing(a_22, _e2);
    S2_Wide _e7 = op_mul(_e3, S2_Wide(484763065u, 3210233709u));
    x_1 = _e7;
    S2_Wide _e9 = x_1;
    S2_Wide _e10 = x_1;
    S2_Wide _e12 = bits_down(_e10, 27u);
    S2_Wide _e13 = differing(_e9, _e12);
    S2_Wide _e17 = op_mul(_e13, S2_Wide(321982955u, 2496678331u));
    x_1 = _e17;
    S2_Wide _e18 = x_1;
    S2_Wide _e19 = x_1;
    S2_Wide _e21 = bits_down(_e19, 31u);
    S2_Wide _e22 = differing(_e18, _e21);
    return _e22;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide golden() {
    S2_Wide _e2 = bits(2654435769u, 2135587861u);
    return _e2;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide hash(S1_Vec cell, S2_Wide seed) {
    S2_Wide _e2 = mixed(seed);
    S2_Wide _e4 = golden();
    S2_Wide _e5 = op_add(cell.x, _e4);
    S2_Wide _e6 = mixed(_e5);
    S2_Wide _e7 = differing(_e2, _e6);
    S2_Wide _e11 = bits(3518319154u, 3516067075u);
    S2_Wide _e12 = op_add(cell.y, _e11);
    S2_Wide _e13 = mixed(_e12);
    S2_Wide _e14 = differing(_e7, _e13);
    S2_Wide _e18 = bits(2496678331u, 321982955u);
    S2_Wide _e19 = op_add(cell.z, _e18);
    S2_Wide _e20 = mixed(_e19);
    S2_Wide _e21 = differing(_e14, _e20);
    S2_Wide _e22 = mixed(_e21);
    return _e22;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide ratio(S2_Wide a_23, uint b_10) {
    uint r = 0u;
    uint low_2 = 0u;
    int i = 0;
    if ((a_23.high == 0u)) {
        return S2_Wide((a_23.low / b_10), 0u);
    }
    uint high_2 = (a_23.high / b_10);
    uint _e11 = a_23.high;
    r = (_e11 - b_10 * (_e11 / b_10));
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
            uint k_7 = uint((31 - _e21));
            uint _e25 = r;
            uint carry = (_e25 >> 31u);
            uint _e28 = r;
            r = ((_e28 << 1u) | ((a_23.low >> uint(k_7)) & 1u));
            uint _e39 = r;
            if (((carry != 0u) || (_e39 >= b_10))) {
                uint _e42 = r;
                r = (_e42 - b_10);
                uint _e44 = low_2;
                low_2 = (_e44 | (1u << uint(k_7)));
            }
        }
    }
    uint _e52 = low_2;
    return S2_Wide(_e52, high_2);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide op_neg(S2_Wide a_24) {
    S2_Wide _e2 = whole(0u);
    S2_Wide _e3 = op_sub(_e2, a_24);
    return _e3;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide size(S2_Wide a_25) {
    bool _e1 = is_negative(a_25);
    if (_e1) {
        S2_Wide _e2 = op_neg(a_25);
        return _e2;
    }
    return a_25;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide quotient(S2_Wide a_26, uint b_11) {
    S2_Wide _e2 = size(a_26);
    S2_Wide _e3 = ratio(_e2, b_11);
    bool _e4 = is_negative(a_26);
    if (_e4) {
        S2_Wide _e5 = op_neg(_e3);
        return _e5;
    }
    return _e3;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide wrap_axis(S2_Wide a_27, int period_2) {
    if ((period_2 == 0)) {
        return a_27;
    }
    S2_Wide _e5 = quotient(a_27, uint(period_2));
    S2_Wide _e6 = wide(period_2);
    S2_Wide _e7 = op_mul(_e5, _e6);
    S2_Wide _e8 = op_sub(a_27, _e7);
    bool _e9 = is_negative(_e8);
    if (_e9) {
        S2_Wide _e10 = wide(period_2);
        S2_Wide _e11 = op_add(_e8, _e10);
        return _e11;
    }
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Vec wrap(S1_Vec a_28, ivec3 period_3) {
    S2_Wide _e4 = wrap_axis(a_28.x, period_3.x);
    S2_Wide _e7 = wrap_axis(a_28.y, period_3.y);
    S2_Wide _e10 = wrap_axis(a_28.z, period_3.z);
    S1_Vec _e11 = vec(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 gradient(S2_Wide h, int dims) {
    if ((dims == 2)) {
        uint k_8 = (h.low & 7u);
        if ((k_8 < 4u)) {
            int s_5 = (((k_8 & 1u) != 0u) ? -65536 : 65536);
            return ivec3(((k_8 < 2u) ? s_5 : 0), ((k_8 < 2u) ? 0 : s_5), 0);
        }
        return ivec3((((k_8 & 1u) != 0u) ? -46341 : 46341), (((k_8 & 2u) != 0u) ? -46341 : 46341), 0);
    }
    uint _e42 = h.high;
    uint _e47 = h.low;
    uint _e50 = (((_e42 - 12u * (_e42 / 12u)) * 4u) + (_e47 - 12u * (_e47 / 12u)));
    uint k_9 = (_e50 - 12u * (_e50 / 12u));
    int a_43 = (((k_9 & 1u) != 0u) ? -46341 : 46341);
    int b_17 = (((k_9 & 2u) != 0u) ? -46341 : 46341);
    if ((k_9 < 4u)) {
        return ivec3(a_43, b_17, 0);
    }
    if ((k_9 < 8u)) {
        return ivec3(0, a_43, b_17);
    }
    return ivec3(b_17, 0, a_43);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide dot_(S1_Vec a_29, S1_Vec b_12) {
    S2_Wide _e4 = op_mul(a_29.x, b_12.x);
    S2_Wide _e7 = op_mul(a_29.y, b_12.y);
    S2_Wide _e8 = op_add(_e4, _e7);
    S2_Wide _e11 = op_mul(a_29.z, b_12.z);
    S2_Wide _e12 = op_add(_e8, _e11);
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Sample corner(S1_Lattice l, ivec3 period_4, ivec3 at) {
    S1_Vec _e3 = vec_of(at);
    S1_Vec _e5 = noise_op_add(l.cell, _e3);
    S1_Vec _e6 = wrap(_e5, period_4);
    S2_Wide _e8 = hash(_e6, l.seed);
    if (!(l.gradients)) {
        S2_Wide _e12 = bits_down(_e8, 47u);
        S2_Wide _e13 = one();
        S2_Wide _e14 = op_sub(_e12, _e13);
        S1_Sample _e15 = nothing();
        return S1_Sample(_e14, _e15.slope, true);
    }
    ivec3 _e20 = gradient(_e8, l.dims);
    S1_Vec _e21 = vec_of(_e20);
    S2_Wide _e23 = one();
    S1_Vec _e24 = noise_op_mul(_e3, _e23);
    S1_Vec _e25 = noise_op_sub(l.fraction, _e24);
    S2_Wide _e26 = dot_(_e21, _e25);
    S2_Wide _e28 = over(_e26, 16u);
    return S1_Sample(_e28, _e21, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Sample lattice(S1_Vec p_1, S2_Wide seed_1, ivec3 period_5, bool gradients, int dims_1) {
    S1_Sample first = S1_Sample(S2_Wide(0u, 0u), S1_Vec(S2_Wide(0u, 0u), S2_Wide(0u, 0u), S2_Wide(0u, 0u)), false);
    S1_Sample plane = S1_Sample(S2_Wide(0u, 0u), S1_Vec(S2_Wide(0u, 0u), S2_Wide(0u, 0u), S2_Wide(0u, 0u)), false);
    int k_3 = 0;
    bool _e5 = valid(p_1, period_5);
    if (!(_e5)) {
        S1_Sample _e7 = nothing();
        return _e7;
    }
    S2_Wide _e10 = down(p_1.x, 16u);
    S2_Wide _e13 = down(p_1.y, 16u);
    S2_Wide _e16 = down(p_1.z, 16u);
    S1_Vec _e17 = vec(_e10, _e13, _e16);
    S2_Wide _e18 = one();
    S1_Vec _e19 = noise_op_mul(_e17, _e18);
    S1_Vec _e20 = noise_op_sub(p_1, _e19);
    S2_Wide _e22 = fade_of(_e20.x);
    S2_Wide _e24 = fade_of(_e20.y);
    S2_Wide _e26 = fade_of(_e20.z);
    S1_Vec _e27 = vec(_e22, _e24, _e26);
    S2_Wide _e29 = slope_of(_e20.x);
    S2_Wide _e31 = slope_of(_e20.y);
    S2_Wide _e33 = slope_of(_e20.z);
    S1_Vec _e34 = vec(_e29, _e31, _e33);
    S1_Lattice l_3_ = S1_Lattice(_e17, _e20, _e27, _e34, seed_1, gradients, dims_1);
    S1_Sample _e36 = nothing();
    first = _e36;
    S1_Sample _e38 = nothing();
    plane = _e38;
    int k_end2_ = ((dims_1 == 2) ? 2 : 4);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e90 = k_3;
            k_3 = (_e90 + 1);
        }
        loop_init_1 = false;
        int _e47 = k_3;
        if ((_e47 < k_end2_)) {
        } else {
            break;
        }
        {
            int _e49 = k_3;
            int y_5_ = (_e49 & 1);
            int _e52 = k_3;
            int z_6_ = (_e52 >> 1u);
            S1_Sample _e57 = corner(l_3_, period_5, ivec3(0, y_5_, z_6_));
            S1_Sample _e60 = corner(l_3_, period_5, ivec3(1, y_5_, z_6_));
            S1_Sample _e66 = blend(_e57, _e60, l_3_.fade.x, l_3_.slope.x, 0);
            int _e67 = k_3;
            if (((_e67 & 1) == 0)) {
                first = _e66;
                continue;
            }
            S1_Sample _e72 = first;
            S1_Sample _e78 = blend(_e72, _e66, l_3_.fade.y, l_3_.slope.y, 1);
            int _e79 = k_3;
            if ((_e79 == 1)) {
                plane = _e78;
            } else {
                S1_Sample _e82 = plane;
                S1_Sample _e88 = blend(_e82, _e78, l_3_.fade.z, l_3_.slope.z, 2);
                plane = _e88;
            }
        }
    }
    S1_Sample _e92 = plane;
    return _e92;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide _units(float a_30) {
    int size_2 = int(floor(((abs(a_30) * 65536.0) + 0.5)));
    S2_Wide _e12 = wide(((a_30 < 0.0) ? -(size_2) : size_2));
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Rough rough(vec3 at_1, S2_Wide seed_2, int octaves) {
    float sum_var = 0.0;
    float weight = 1.0;
    vec3 p_2 = vec3(0.0);
    int k_4 = 0;
    p_2 = at_1;
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e71 = k_4;
            k_4 = (_e71 + 1);
        }
        loop_init_2 = false;
        int _e10 = k_4;
        if ((_e10 < octaves)) {
        } else {
            break;
        }
        {
            float _e13 = p_2.x;
            float _e18 = p_2.y;
            float _e24 = p_2.z;
            if (!((((abs(_e13) < 32768.0) && (abs(_e18) < 32768.0)) && (abs(_e24) < 32768.0)))) {
                float _e30 = sum_var;
                return S1_Rough(_e30, false);
            }
            float _e34 = p_2.x;
            S2_Wide _e35 = _units(_e34);
            float _e37 = p_2.y;
            S2_Wide _e38 = _units(_e37);
            float _e40 = p_2.z;
            S2_Wide _e41 = _units(_e40);
            S1_Vec _e42 = vec(_e35, _e38, _e41);
            int _e43 = k_4;
            S2_Wide _e45 = whole(uint(_e43));
            S2_Wide _e46 = op_add(seed_2, _e45);
            S1_Sample _e53 = lattice(_e42, _e46, ivec3(0, 0, 0), false, 3);
            float _e54 = sum_var;
            float _e55 = weight;
            sum_var = (_e54 + (_e55 * (float(int(_e53.value.low)) / 65536.0)));
            float _e64 = weight;
            weight = (_e64 * 0.5);
            vec3 _e67 = p_2;
            p_2 = (_e67 * 2.0);
        }
    }
    float _e73 = sum_var;
    return S1_Rough(_e73, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(float cone(vec3 q_1, float height, float low_3, float high_1) {
    float own = 0.0;
    float h_1 = (0.5 * height);
    vec2 p_8 = vec2(length(q_1.xz), q_1.y);
    own = high_1;
    if ((p_8.y < 0.0)) {
        own = low_3;
    }
    float _e16 = own;
    vec2 flat_var = vec2((p_8.x - min(p_8.x, _e16)), (abs(p_8.y) - h_1));
    vec2 along = vec2((high_1 - low_3), (2.0 * h_1));
    float t_4 = clamp(((((high_1 - p_8.x) * along.x) + ((h_1 - p_8.y) * along.y)) / dot(along, along)), 0.0, 1.0);
    vec2 side_1 = vec2(((p_8.x - high_1) + (along.x * t_4)), ((p_8.y - h_1) + (along.y * t_4)));
    float d = sqrt(min(dot(flat_var, flat_var), dot(side_1, side_1)));
    if (((side_1.x < 0.0) && (flat_var.y < 0.0))) {
        return -(d);
    }
    return d;
}

)"),
NEMI_COMPUTE_GLSL(R"(float ellipsoid(vec3 q_2, vec3 size_1) {
    vec3 r_3 = (size_1 * 0.5);
    float a_44 = length((q_2 / r_3));
    float b_18 = length((q_2 / (r_3 * r_3)));
    if ((b_18 > 0.0)) {
        return ((a_44 * (a_44 - 1.0)) / b_18);
    }
    return -(min(min(r_3.x, r_3.y), r_3.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(float shape(uint kind, vec3 q_3, vec4 a_31, vec4 b_13) {
    if ((kind == 8u)) {
        vec3 size_9_ = b_13.xyz;
        float radius_10_ = a_31.w;
        vec3 d_11_ = (abs(q_3) - ((size_9_ * 0.5) - vec3(radius_10_)));
        return ((length(max(d_11_, vec3(0.0))) + min(max(max(d_11_.x, d_11_.y), d_11_.z), 0.0)) - radius_10_);
    }
    if ((kind == 9u)) {
        return (length(vec3(q_3.x, (q_3.y - clamp(q_3.y, (-0.5 * b_13.y), (0.5 * b_13.y))), q_3.z)) - a_31.w);
    }
    if ((kind == 10u)) {
        return (length(vec2((length(q_3.xz) - a_31.w), q_3.y)) - b_13.w);
    }
    if ((kind == 11u)) {
        float _e61 = cone(q_3, b_13.y, a_31.w, b_13.w);
        return _e61;
    }
    if ((kind == 12u)) {
        float _e65 = ellipsoid(q_3, b_13.xyz);
        return _e65;
    }
    return q_3.y;
}

)"),
NEMI_COMPUTE_GLSL(R"(float soft_min(float a_32, float b_14, float soft) {
    float h_2 = (max((soft - abs((a_32 - b_14))), 0.0) / soft);
    return (min(a_32, b_14) - (((h_2 * h_2) * soft) * 0.25));
}

)"),
NEMI_COMPUTE_GLSL(R"(float row_at_buf0_(uint at_2, float t_3) {
    float _e4 = b_volumes[at_2];
    float _e9 = b_volumes[(at_2 + 1u)];
    float _e12 = b_volumes[at_2];
    return (_e4 + ((_e9 - _e12) * t_3));
}

)"),
NEMI_COMPUTE_GLSL(R"(float between_buf1_(uint from, int side, vec3 at_3) {
    vec3 p_9 = clamp(at_3, vec3(0.0), vec3(float((side - 1))));
    int x_3 = min(int(p_9.x), (side - 2));
    int y_2 = min(int(p_9.y), (side - 2));
    int z_2 = min(int(p_9.z), (side - 2));
    vec3 t_5 = (p_9 - vec3(float(x_3), float(y_2), float(z_2)));
    uint s_6 = uint(side);
    uint i_5 = ((from + (((uint(z_2) * s_6) + uint(y_2)) * s_6)) + uint(x_3));
    float _e40 = row_at_buf0_(i_5, t_5.x);
    float _e43 = row_at_buf0_((i_5 + s_6), t_5.x);
    float _e47 = row_at_buf0_((i_5 + (s_6 * s_6)), t_5.x);
    float _e52 = row_at_buf0_(((i_5 + (s_6 * s_6)) + s_6), t_5.x);
    float low_5 = (_e40 + ((_e43 - _e40) * t_5.y));
    return (low_5 + (((_e47 + ((_e52 - _e47) * t_5.y)) - low_5) * t_5.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 local_point_buf2_(uint op, vec3 point) {
    vec3 q_4 = vec3(0.0);
    uvec4 flags = b_program[(op + 1u)];
    float _e13 = mirrored(point.x, ((flags.y & 1u) != 0u));
    float _e20 = mirrored(point.y, ((flags.y & 2u) != 0u));
    float _e27 = mirrored(point.z, ((flags.y & 4u) != 0u));
    vec3 p_10 = vec3(_e13, _e20, _e27);
    uvec4 _e33 = b_program[(op + 2u)];
    vec3 _e34 = real3_(_e33);
    q_4 = (p_10 - _e34);
    uvec4 _e41 = b_program[(op + 5u)];
    vec4 _e42 = real(_e41);
    uvec4 _e47 = b_program[(op + 6u)];
    vec4 _e48 = real(_e47);
    if ((flags.z != 0u)) {
        float _e54 = q_4.x;
        float _e58 = q_4.y;
        uvec4 _e65 = b_program[(op + 7u)];
        vec3 _e66 = real3_(_e65);
        float _e68 = q_4.z;
        q_4 = (((_e42.xyz * _e54) + (_e48.xyz * _e58)) + (_e66 * _e68));
    }
    uvec4 _e75 = b_program[(op + 8u)];
    vec3 _e76 = real3_(_e75);
    uvec4 count_1 = b_program[(op + 9u)];
    float _e83 = q_4.x;
    float _e86 = repeated(_e83, _e76.x, count_1.x);
    float _e88 = q_4.y;
    float _e91 = repeated(_e88, _e76.y, count_1.y);
    float _e93 = q_4.z;
    float _e96 = repeated(_e93, _e76.z, count_1.z);
    q_4 = vec3(_e86, _e91, _e96);
    if ((_e42.w != 0.0)) {
        float _e103 = q_4.y;
        float c_1 = cos((_e42.w * _e103));
        float _e108 = q_4.y;
        float s_7 = sin((_e42.w * _e108));
        float _e112 = q_4.x;
        float _e115 = q_4.z;
        float _e119 = q_4.y;
        float _e122 = q_4.x;
        float _e125 = q_4.z;
        q_4 = vec3(((c_1 * _e112) + (s_7 * _e115)), _e119, ((-(s_7) * _e122) + (c_1 * _e125)));
    }
    if ((_e48.w != 0.0)) {
        float _e134 = q_4.x;
        float c_2 = cos((_e48.w * _e134));
        float _e139 = q_4.x;
        float s_8 = sin((_e48.w * _e139));
        float _e143 = q_4.x;
        float _e146 = q_4.y;
        float _e151 = q_4.x;
        float _e154 = q_4.y;
        float _e158 = q_4.z;
        q_4 = vec3(((c_2 * _e143) + (s_8 * _e146)), ((-(s_8) * _e151) + (c_2 * _e154)), _e158);
    }
    vec3 _e160 = q_4;
    return _e160;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    bool ok = true;
    float v = 0.0;
    int j = 0;
    float left = 0.0;
    float right = 0.0;
    vec3 q = vec3(0.0);
    Params params_1 = b_params;
    uint i_6 = id.x;
    if ((i_6 >= params_1.size.w)) {
        return;
    }
    uint node = (i_6 + params_1.program.y);
    uint _e11 = params_1.size.x;
    uint _e15 = (node / params_1.size.x);
    uint _e17 = params_1.size.y;
    uvec3 cell_1 = uvec3((node - _e11 * (node / _e11)), (_e15 - _e17 * (_e15 / _e17)), (node / (params_1.size.x * params_1.size.y)));
    vec3 point_1 = (params_1.origin.xyz + (vec3(vec3(cell_1)) * params_1.step_.xyz));
    bool on_side = ((((((cell_1.x == 0u) || (cell_1.y == 0u)) || (cell_1.z == 0u)) || ((cell_1.x + 1u) == params_1.size.x)) || ((cell_1.y + 1u) == params_1.size.y)) || ((cell_1.z + 1u) == params_1.size.z));
    uint count_2 = params_1.program.x;
    uint row_1 = (i_6 * count_2);
    int j_end12_ = int(count_2);
    bool loop_init_7 = true;
    while(true) {
        if (!loop_init_7) {
            int _e346 = j;
            j = (_e346 + 1);
        }
        loop_init_7 = false;
        int _e76 = j;
        if ((_e76 < j_end12_)) {
        } else {
            break;
        }
        {
            int _e78 = j;
            uint op_1 = (uint(_e78) * 12u);
            uvec4 head = b_program[op_1];
            uint kind_1 = head.x;
            uvec4 _e90 = b_program[(op_1 + 2u)];
            vec4 _e91 = real(_e90);
            uvec4 _e96 = b_program[(op_1 + 3u)];
            vec4 _e97 = real(_e96);
            uvec4 _e102 = b_program[(op_1 + 4u)];
            vec4 _e103 = real(_e102);
            left = 0.0;
            right = 0.0;
            if ((int(head.y) >= 0)) {
                float _e116 = b_values[(row_1 + head.y)];
                left = _e116;
            }
            if ((int(head.z) >= 0)) {
                float _e125 = b_values[(row_1 + head.z)];
                right = _e125;
            }
            q = (point_1 - _e91.xyz);
            if (((kind_1 < 3u) || ((kind_1 >= 8u) && (kind_1 <= 14u)))) {
                vec3 _e137 = local_point_buf2_(op_1, point_1);
                q = _e137;
            }
            if ((kind_1 == 0u)) {
                vec3 _e141 = q;
                v = (_e91.w - length(_e141));
            } else {
                if ((kind_1 == 1u)) {
                    vec3 _e149 = q;
                    vec3 d_1 = ((_e97.xyz * 0.5) - abs(_e149));
                    v = min(min(d_1.x, d_1.y), d_1.z);
                } else {
                    if ((kind_1 == 2u)) {
                        vec3 _e160 = q;
                        float _e168 = q.y;
                        v = min((_e91.w - length(_e160.xz)), ((0.5 * _e97.y) - abs(_e168)));
                    } else {
                        if ((kind_1 == 3u)) {
                            vec3 _e174 = q;
                            vec3 at_5 = ((_e174 / _e97.xyz) + vec3(0.5));
                            float to_side = min(min(min(at_5.x, at_5.y), min(at_5.z, (1.0 - at_5.x))), min((1.0 - at_5.y), (1.0 - at_5.z)));
                            uint _e202 = b_program[(op_1 + 1u)].w;
                            float _e211 = between_buf1_(_e202, int(head.w), (at_5 * float((int(head.w) - 1))));
                            v = min(to_side, ((_e211 / 255.0) - _e103.z));
                        } else {
                            if ((kind_1 == 4u)) {
                                vec3 _e219 = q;
                                uint _e227 = b_program[(op_1 + 1u)].x;
                                S2_Wide _e229 = wide(int(_e227));
                                S1_Rough _e231 = rough((_e219 * _e103.x), _e229, 1);
                                bool _e232 = ok;
                                ok = (_e232 && _e231.ok);
                                float _e235 = left;
                                v = (_e235 + (_e103.y * _e231.value));
                            } else {
                                if ((kind_1 == 5u)) {
                                    float _e242 = left;
                                    float _e243 = right;
                                    v = max(_e242, _e243);
                                } else {
                                    if ((kind_1 == 6u)) {
                                        float _e247 = left;
                                        float _e248 = right;
                                        v = min(_e247, -(_e248));
                                    } else {
                                        if ((kind_1 == 7u)) {
                                            float _e253 = left;
                                            float _e254 = right;
                                            v = min(_e253, _e254);
                                        } else {
                                            if ((kind_1 < 14u)) {
                                                vec3 _e258 = q;
                                                float _e259 = shape(kind_1, _e258, _e91, _e97);
                                                v = -(_e259);
                                            } else {
                                                if ((kind_1 == 14u)) {
                                                    uint _e268 = b_program[(op_1 + 7u)].w;
                                                    float step_1 = uintBitsToFloat(_e268);
                                                    uvec4 _e274 = b_program[(op_1 + 10u)];
                                                    vec3 _e275 = real3_(_e274);
                                                    uint _e281 = b_program[(op_1 + 1u)].w;
                                                    vec3 _e284 = q;
                                                    float _e288 = between_buf1_(_e281, int(head.w), ((_e284 - _e275) / vec3(step_1)));
                                                    vec3 _e289 = q;
                                                    vec3 _e290 = q;
                                                    v = -((_e288 + length((_e289 - clamp(_e290, _e275, (_e275 + vec3((step_1 * float((int(head.w) - 1))))))))));
                                                } else {
                                                    if ((kind_1 == 15u)) {
                                                        float _e306 = left;
                                                        float _e308 = right;
                                                        float _e311 = soft_min(-(_e306), -(_e308), _e103.w);
                                                        v = -(_e311);
                                                    } else {
                                                        if ((kind_1 == 16u)) {
                                                            float _e315 = left;
                                                            float _e316 = right;
                                                            float _e319 = soft_min(_e315, -(_e316), _e103.w);
                                                            v = _e319;
                                                        } else {
                                                            if ((kind_1 == 17u)) {
                                                                float _e322 = left;
                                                                float _e323 = right;
                                                                float _e325 = soft_min(_e322, _e323, _e103.w);
                                                                v = _e325;
                                                            } else {
                                                                if ((kind_1 == 18u)) {
                                                                    float _e331 = left;
                                                                    v = ((0.5 * _e97.w) - abs(_e331));
                                                                } else {
                                                                    if ((kind_1 == 19u)) {
                                                                        float _e336 = left;
                                                                        v = (_e336 + _e91.w);
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            int _e340 = j;
            float _e344 = v;
            b_values[(row_1 + uint(_e340))] = _e344;
        }
    }
    if (((params_1.program.z != 0u) && on_side)) {
        float _e353 = v;
        v = min(0.0, _e353);
    }
    float _e358 = v;
    bool _e362 = ok;
    b_out[i_6] = uvec2(floatBitsToUint(_e358), (_e362 ? 1u : 0u));
    return;
}

)")};

inline Kernel valuesAt() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58}), 4};
}

} // namespace nemi::compute::shape_field
