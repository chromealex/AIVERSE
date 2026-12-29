// Made by tools/fledge/shaders.py from mesh_points.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::mesh_points {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    float4 values;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* before [[buffer(0)]], const device uint* starts [[buffer(1)]], const device uint* neighbours [[buffer(2)]], const device uint* on_edge [[buffer(3)]], device float4* after [[buffer(4)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    float3 own = before[i].xyz;
    uint first = starts[i];
    uint end = starts[i + 1u];
    if ((first == end) || ((params.info.y != 0u) && (on_edge[i] != 0u))) {
        after[i] = before[i];
        return;
    }
    float3 sum = float3(0.0f);
    for (int k = int(first), k_end1 = int(end); k < k_end1; k++) {
        sum = sum + before[neighbours[k]].xyz;
    }
    after[i] = float4(own + (sum * (1.0f / float(end - first)) - own) * params.values.x, 0.0f);
}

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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide between(S2_Wide a, S2_Wide b, S2_Wide t) {
    return op_add(a, over(op_mul(op_sub(b, a), t), uint(16)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Vec noise_op_add(S1_Vec a, S1_Vec b) {
    return vec_(op_add(a.x, b.x), op_add(a.y, b.y), op_add(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Sample blend(S1_Sample a, S1_Sample b, S2_Wide fade, S2_Wide slope, int axis) {
    S1_Vec s = vec_(between(a.slope.x, b.slope.x, fade), between(a.slope.y, b.slope.y, fade), between(a.slope.z, b.slope.z, fade));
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
    return S1_Sample{between(a.value, b.value, fade), s, true};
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
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* before [[buffer(0)]], const device float4* normals [[buffer(1)]], device float4* after [[buffer(2)]], device uint* ok [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    float far = params.values.x;
    bool good = true;
    if (params.info.y != 0u) {
        S1_Rough r = rough(before[i].xyz * params.values.y, wide(int(params.info.w)), int(params.info.z));
        far = params.values.x * r.value;
        good = r.ok;
    }
    after[i] = float4(before[i].xyz + normals[i].xyz * far, 0.0f);
    ok[i] = select(uint(0), uint(1), good);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    vec4 values;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_before[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_starts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_neighbours[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { uint b_on_edge[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { vec4 b_after[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    bool local = false;
    bool local_1 = false;
    vec3 sum_var = vec3(0.0);
    int k = 0;
    Params params_1 = b_params;
    uint i_5 = id.x;
    if ((i_5 >= params_1.info.x)) {
        return;
    }
    vec4 _e9 = b_before[i_5];
    vec3 own_3 = _e9.xyz;
    uint first_2 = b_starts[i_5];
    uint end = b_starts[(i_5 + 1u)];
    if (!((first_2 == end))) {
        if ((params_1.info.y != 0u)) {
            uint _e31 = b_on_edge[i_5];
            local_1 = (_e31 != 0u);
        } else {
            local_1 = false;
        }
        bool _e35 = local_1;
        local = _e35;
    } else {
        local = true;
    }
    bool _e37 = local;
    if (_e37) {
        vec4 _e42 = b_before[i_5];
        b_after[i_5] = _e42;
        return;
    }
    int k_end1_ = int(end);
    k = int(first_2);
    bool loop_init_7 = true;
    while(true) {
        if (!loop_init_7) {
            int _e62 = k;
            k = (_e62 + 1);
        }
        loop_init_7 = false;
        int _e49 = k;
        if ((_e49 < k_end1_)) {
        } else {
            break;
        }
        {
            vec3 _e51 = sum_var;
            int _e54 = k;
            uint _e56 = b_neighbours[_e54];
            vec4 _e58 = b_before[_e56];
            sum_var = (_e51 + _e58.xyz);
        }
    }
    vec3 _e66 = sum_var;
    b_after[i_5] = vec4((own_3 + (((_e66 * (1.0 / float((end - first_2)))) - own_3) * params_1.values.x)), 0.0);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    vec4 values;
};
struct S2_Wide {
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
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_before[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { vec4 b_normals[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { vec4 b_after[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_ok[]; };

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S2_Wide a, S2_Wide b) {
    if ((a.high != b.high)) {
        return (int(a.high) < int(b.high));
    }
    return (a.low < b.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide bits(uint high, uint low) {
    return S2_Wide(low, high);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool fits(S2_Wide a_1, int period) {
    bool local_2 = false;
    S2_Wide _e4 = bits(4294950912u, 0u);
    bool _e5 = op_less(a_1, _e4);
    if (!(_e5)) {
        S2_Wide _e11 = bits(16384u, 0u);
        bool _e12 = op_less(_e11, a_1);
        local_2 = _e12;
    } else {
        local_2 = true;
    }
    bool _e14 = local_2;
    if (_e14) {
        return false;
    }
    return ((period >= 0) && (period <= 100000000));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool valid(S1_Vec p, ivec3 period_1) {
    bool local_3 = false;
    bool local_4 = false;
    bool _e4 = fits(p.x, period_1.x);
    if (_e4) {
        bool _e9 = fits(p.y, period_1.y);
        local_3 = _e9;
    } else {
        local_3 = false;
    }
    bool _e11 = local_3;
    if (_e11) {
        bool _e16 = fits(p.z, period_1.z);
        local_4 = _e16;
    } else {
        local_4 = false;
    }
    bool _e18 = local_4;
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
NEMI_COMPUTE_GLSL(R"(S2_Wide down(S2_Wide a_2, uint k_1) {
    uint sign_ = uint((int(a_2.high) >> 31u));
    if ((k_1 == 32u)) {
        return S2_Wide(a_2.high, sign_);
    }
    return S2_Wide(((a_2.low >> uint(k_1)) | (a_2.high << uint((32u - k_1)))), ((a_2.high >> uint(k_1)) | (sign_ << uint((32u - k_1)))));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide op_sub(S2_Wide a_3, S2_Wide b_1) {
    return S2_Wide((a_3.low - b_1.low), ((a_3.high - b_1.high) - ((a_3.low < b_1.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Vec noise_op_sub(S1_Vec a_4, S1_Vec b_2) {
    S2_Wide _e4 = op_sub(a_4.x, b_2.x);
    S2_Wide _e7 = op_sub(a_4.y, b_2.y);
    S2_Wide _e10 = op_sub(a_4.z, b_2.z);
    S1_Vec _e11 = vec(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide product_u32_(uint a_5, uint b_3) {
    uint a0_ = (a_5 & 65535u);
    uint a1_ = (a_5 >> 16u);
    uint b0_ = (b_3 & 65535u);
    uint b1_ = (b_3 >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S2_Wide(((p00_ & 65535u) | (middle << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide op_mul(S2_Wide a_6, S2_Wide b_4) {
    S2_Wide _e4 = product_u32_(a_6.low, b_4.low);
    S2_Wide _e9 = product_u32_(a_6.low, b_4.high);
    S2_Wide _e14 = product_u32_(a_6.high, b_4.low);
    return S2_Wide(_e4.low, ((_e4.high + _e9.low) + _e14.low));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Vec noise_op_mul(S1_Vec a_7, S2_Wide n) {
    S2_Wide _e3 = op_mul(a_7.x, n);
    S2_Wide _e5 = op_mul(a_7.y, n);
    S2_Wide _e7 = op_mul(a_7.z, n);
    S1_Vec _e8 = vec(_e3, _e5, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide one() {
    S2_Wide _e1 = whole(65536u);
    return _e1;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_negative(S2_Wide a_8) {
    return (int(a_8.high) < 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide op_add(S2_Wide a_9, S2_Wide b_5) {
    uint low_3 = (a_9.low + b_5.low);
    return S2_Wide(low_3, ((a_9.high + b_5.high) + ((low_3 < a_9.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide over(S2_Wide a_10, uint k_2) {
    bool _e2 = is_negative(a_10);
    if (!(_e2)) {
        S2_Wide _e4 = down(a_10, k_2);
        return _e4;
    }
    S2_Wide _e10 = whole((4294967295u >> uint((32u - k_2))));
    S2_Wide _e11 = op_add(a_10, _e10);
    S2_Wide _e12 = down(_e11, k_2);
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
NEMI_COMPUTE_GLSL(R"(S2_Wide between(S2_Wide a_11, S2_Wide b_6, S2_Wide t_2) {
    S2_Wide _e3 = op_sub(b_6, a_11);
    S2_Wide _e4 = op_mul(_e3, t_2);
    S2_Wide _e6 = over(_e4, 16u);
    S2_Wide _e7 = op_add(a_11, _e6);
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Vec noise_op_add(S1_Vec a_12, S1_Vec b_7) {
    S2_Wide _e4 = op_add(a_12.x, b_7.x);
    S2_Wide _e7 = op_add(a_12.y, b_7.y);
    S2_Wide _e10 = op_add(a_12.z, b_7.z);
    S1_Vec _e11 = vec(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Sample blend(S1_Sample a_13, S1_Sample b_8, S2_Wide fade, S2_Wide slope, int axis) {
    S1_Vec s = S1_Vec(S2_Wide(0u, 0u), S2_Wide(0u, 0u), S2_Wide(0u, 0u));
    S2_Wide _e9 = between(a_13.slope.x, b_8.slope.x, fade);
    S2_Wide _e14 = between(a_13.slope.y, b_8.slope.y, fade);
    S2_Wide _e19 = between(a_13.slope.z, b_8.slope.z, fade);
    S1_Vec _e20 = vec(_e9, _e14, _e19);
    s = _e20;
    S2_Wide _e24 = op_sub(b_8.value, a_13.value);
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
    S2_Wide _e47 = between(a_13.value, b_8.value, fade);
    S1_Vec _e48 = s;
    return S1_Sample(_e47, _e48, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide wide(int a_14) {
    return S2_Wide(uint(a_14), uint((a_14 >> 31u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Vec vec_of(ivec3 a_15) {
    S2_Wide _e2 = wide(a_15.x);
    S2_Wide _e4 = wide(a_15.y);
    S2_Wide _e6 = wide(a_15.z);
    S1_Vec _e7 = vec(_e2, _e4, _e6);
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide differing(S2_Wide a_16, S2_Wide b_9) {
    return S2_Wide((a_16.low ^ b_9.low), (a_16.high ^ b_9.high));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide bits_down(S2_Wide a_17, uint k_3) {
    if ((k_3 >= 32u)) {
        S2_Wide _e9 = whole((a_17.high >> uint((k_3 - 32u))));
        return _e9;
    }
    return S2_Wide(((a_17.low >> uint(k_3)) | (a_17.high << uint((32u - k_3)))), (a_17.high >> uint(k_3)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide mixed(S2_Wide a_18) {
    S2_Wide x_1 = S2_Wide(0u, 0u);
    S2_Wide _e2 = bits_down(a_18, 30u);
    S2_Wide _e3 = differing(a_18, _e2);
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
NEMI_COMPUTE_GLSL(R"(S2_Wide ratio(S2_Wide a_19, uint b_10) {
    uint r = 0u;
    uint low_2 = 0u;
    int i = 0;
    if ((a_19.high == 0u)) {
        return S2_Wide((a_19.low / b_10), 0u);
    }
    uint high_1 = (a_19.high / b_10);
    uint _e11 = a_19.high;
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
            r = ((_e28 << 1u) | ((a_19.low >> uint(k_7)) & 1u));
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
    return S2_Wide(_e52, high_1);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide op_neg(S2_Wide a_20) {
    S2_Wide _e2 = whole(0u);
    S2_Wide _e3 = op_sub(_e2, a_20);
    return _e3;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide size(S2_Wide a_21) {
    bool _e1 = is_negative(a_21);
    if (_e1) {
        S2_Wide _e2 = op_neg(a_21);
        return _e2;
    }
    return a_21;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide quotient(S2_Wide a_22, uint b_11) {
    S2_Wide _e2 = size(a_22);
    S2_Wide _e3 = ratio(_e2, b_11);
    bool _e4 = is_negative(a_22);
    if (_e4) {
        S2_Wide _e5 = op_neg(_e3);
        return _e5;
    }
    return _e3;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide wrap_axis(S2_Wide a_23, int period_2) {
    if ((period_2 == 0)) {
        return a_23;
    }
    S2_Wide _e5 = quotient(a_23, uint(period_2));
    S2_Wide _e6 = wide(period_2);
    S2_Wide _e7 = op_mul(_e5, _e6);
    S2_Wide _e8 = op_sub(a_23, _e7);
    bool _e9 = is_negative(_e8);
    if (_e9) {
        S2_Wide _e10 = wide(period_2);
        S2_Wide _e11 = op_add(_e8, _e10);
        return _e11;
    }
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Vec wrap(S1_Vec a_24, ivec3 period_3) {
    S2_Wide _e4 = wrap_axis(a_24.x, period_3.x);
    S2_Wide _e7 = wrap_axis(a_24.y, period_3.y);
    S2_Wide _e10 = wrap_axis(a_24.z, period_3.z);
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
    int a_37 = (((k_9 & 1u) != 0u) ? -46341 : 46341);
    int b_15 = (((k_9 & 2u) != 0u) ? -46341 : 46341);
    if ((k_9 < 4u)) {
        return ivec3(a_37, b_15, 0);
    }
    if ((k_9 < 8u)) {
        return ivec3(0, a_37, b_15);
    }
    return ivec3(b_15, 0, a_37);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide dot_(S1_Vec a_25, S1_Vec b_12) {
    S2_Wide _e4 = op_mul(a_25.x, b_12.x);
    S2_Wide _e7 = op_mul(a_25.y, b_12.y);
    S2_Wide _e8 = op_add(_e4, _e7);
    S2_Wide _e11 = op_mul(a_25.z, b_12.z);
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
    int k_4 = 0;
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
    S1_Lattice l_4_ = S1_Lattice(_e17, _e20, _e27, _e34, seed_1, gradients, dims_1);
    S1_Sample _e36 = nothing();
    first = _e36;
    S1_Sample _e38 = nothing();
    plane = _e38;
    int k_end3_ = ((dims_1 == 2) ? 2 : 4);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e90 = k_4;
            k_4 = (_e90 + 1);
        }
        loop_init_1 = false;
        int _e47 = k_4;
        if ((_e47 < k_end3_)) {
        } else {
            break;
        }
        {
            int _e49 = k_4;
            int y_6_ = (_e49 & 1);
            int _e52 = k_4;
            int z_7_ = (_e52 >> 1u);
            S1_Sample _e57 = corner(l_4_, period_5, ivec3(0, y_6_, z_7_));
            S1_Sample _e60 = corner(l_4_, period_5, ivec3(1, y_6_, z_7_));
            S1_Sample _e66 = blend(_e57, _e60, l_4_.fade.x, l_4_.slope.x, 0);
            int _e67 = k_4;
            if (((_e67 & 1) == 0)) {
                first = _e66;
                continue;
            }
            S1_Sample _e72 = first;
            S1_Sample _e78 = blend(_e72, _e66, l_4_.fade.y, l_4_.slope.y, 1);
            int _e79 = k_4;
            if ((_e79 == 1)) {
                plane = _e78;
            } else {
                S1_Sample _e82 = plane;
                S1_Sample _e88 = blend(_e82, _e78, l_4_.fade.z, l_4_.slope.z, 2);
                plane = _e88;
            }
        }
    }
    S1_Sample _e92 = plane;
    return _e92;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide _units(float a_26) {
    int size_1 = int(floor(((abs(a_26) * 65536.0) + 0.5)));
    S2_Wide _e12 = wide(((a_26 < 0.0) ? -(size_1) : size_1));
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Rough rough(vec3 at_1, S2_Wide seed_2, int octaves) {
    float sum_var_1 = 0.0;
    float weight = 1.0;
    vec3 p_2 = vec3(0.0);
    int k_5 = 0;
    p_2 = at_1;
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e71 = k_5;
            k_5 = (_e71 + 1);
        }
        loop_init_2 = false;
        int _e10 = k_5;
        if ((_e10 < octaves)) {
        } else {
            break;
        }
        {
            float _e13 = p_2.x;
            float _e18 = p_2.y;
            float _e24 = p_2.z;
            if (!((((abs(_e13) < 32768.0) && (abs(_e18) < 32768.0)) && (abs(_e24) < 32768.0)))) {
                float _e30 = sum_var_1;
                return S1_Rough(_e30, false);
            }
            float _e34 = p_2.x;
            S2_Wide _e35 = _units(_e34);
            float _e37 = p_2.y;
            S2_Wide _e38 = _units(_e37);
            float _e40 = p_2.z;
            S2_Wide _e41 = _units(_e40);
            S1_Vec _e42 = vec(_e35, _e38, _e41);
            int _e43 = k_5;
            S2_Wide _e45 = whole(uint(_e43));
            S2_Wide _e46 = op_add(seed_2, _e45);
            S1_Sample _e53 = lattice(_e42, _e46, ivec3(0, 0, 0), false, 3);
            float _e54 = sum_var_1;
            float _e55 = weight;
            sum_var_1 = (_e54 + (_e55 * (float(int(_e53.value.low)) / 65536.0)));
            float _e64 = weight;
            weight = (_e64 * 0.5);
            vec3 _e67 = p_2;
            p_2 = (_e67 * 2.0);
        }
    }
    float _e73 = sum_var_1;
    return S1_Rough(_e73, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    float far_var = 0.0;
    bool good = true;
    Params params_1 = b_params;
    uint i_5 = id_1.x;
    if ((i_5 >= params_1.info.x)) {
        return;
    }
    far_var = params_1.values.x;
    if ((params_1.info.y != 0u)) {
        vec4 _e18 = b_before[i_5];
        S2_Wide _e26 = wide(int(params_1.info.w));
        S1_Rough _e30 = rough((_e18.xyz * params_1.values.y), _e26, int(params_1.info.z));
        far_var = (params_1.values.x * _e30.value);
        good = _e30.ok;
    }
    vec4 _e40 = b_before[i_5];
    vec4 _e44 = b_normals[i_5];
    float _e46 = far_var;
    b_after[i_5] = vec4((_e40.xyz + (_e44.xyz * _e46)), 0.0);
    bool _e55 = good;
    b_ok[i_5] = (_e55 ? 1u : 0u);
    return;
}

)")};

inline Kernel smoothPoints() {
    return {joined(kMetal, {0, 1, 2}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7}), 5};
}

inline Kernel movePoints() {
    return {joined(kMetal, {0, 3, 4, 5, 6, 7, 1, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50}),
            joined(kGlsl, {0, 8, 9, 10, 11, 6, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53}), 4};
}

} // namespace nemi::compute::mesh_points
