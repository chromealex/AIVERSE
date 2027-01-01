// Made by tools/fledge/shaders.py from volume_mesh.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::volume_mesh {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S3_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 chance;
    uint4 band;
    uint4 chunk;
    uint4 origin;
    uint4 origin_z;
    uint4 volume;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint3 cube_of(uint i, uint cells) {
    return uint3(i % cells, (i / cells) % cells, i / (cells * cells));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint2 words(S3_Wide a) {
    return uint2(a.low, a.high);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Wide whole(uint low) {
    return S3_Wide{low, uint(0)};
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Wide op_add(S3_Wide a, S3_Wide b) {
    uint low = a.low + b.low;
    return S3_Wide{low, (a.high + b.high) + select(uint(0), uint(1), low < a.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Wide bits_down(S3_Wide a, uint k) {
    if (k >= 32u) {
        return whole(a.high >> (k - 32u));
    }
    return S3_Wide{(a.low >> k) | (a.high << (32u - k)), a.high >> k};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Wide power(uint k) {
    if (k >= 32u) {
        return S3_Wide{uint(0), uint(1) << (k - 32u)};
    }
    return whole(uint(1) << k);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Wide op_sub(S3_Wide a, S3_Wide b) {
    return S3_Wide{a.low - b.low, (a.high - b.high) - select(uint(0), uint(1), a.low < b.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Wide op_neg(S3_Wide a) {
    return op_sub(whole(uint(0)), a);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Wide millionths(float a) {
    uint bits = as_type<uint>(a);
    int exponent = int((bits >> 23) & 255u);
    if ((exponent == 0) || (exponent == 255)) {
        return whole(uint(0));
    }
    S3_Wide r = product_u32((bits & 8388607u) | 8388608u, uint(1000000));
    if (exponent >= 150) {
        for (int k = 0, k_end1 = min(exponent - 150, 19); k < k_end1; k++) {
            r = op_add(r, r);
        }
    } else {
        uint k = uint(150 - exponent);
        if (k >= 45u) {
            return whole(uint(0));
        }
        r = bits_down(op_add(r, power(k - 1u)), k);
    }
    if ((bits >> 31) != 0u) {
        return op_neg(r);
    }
    return r;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float point_buf0(const device float* volume, int x, int y, int z, int cells) {
    uint side = uint(cells + 1);
    return volume[(((uint(clamp(z, 0, cells)) * side) + uint(clamp(y, 0, cells))) * side) + uint(clamp(x, 0, cells))];
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* volume [[buffer(0)]], device uint2* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint side = params.chunk.x + 1u;
    if (i >= ((side * side) * side)) {
        return;
    }
    int3 cell = int3(int(params.origin.x / 100u), int(params.origin.z / 100u), int(params.origin_z.x / 100u)) + int3(int3(cube_of(i, side)));
    out[i] = words(millionths(point_buf0(volume, cell.x, cell.y, cell.z, int(params.volume.x))));
}

)"),
NEMI_MSL_SOURCE(R"(struct S2_Vec {
    S3_Wide x;
    S3_Wide y;
    S3_Wide z;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Crossing {
    int3 at;
    bool half_;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint3 edge(uint k) {
    if (k < 3u) {
        return uint3(select(uint(0), uint(1), k == 0u), select(uint(0), uint(1), k == 1u), select(uint(0), uint(1), k == 2u));
    }
    return uint3(select(uint(1), uint(0), k == 5u), select(uint(1), uint(0), k == 4u), select(uint(1), uint(0), k == 3u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint other_end(uint id, uint side) {
    uint3 e = edge(id & 7u);
    return ((id >> 3) + (((e.z * side) + e.y) * side)) + e.x;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool fits_int(S3_Wide a) {
    return a.high == uint(int(a.low) >> 31);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Wide bits(uint high, uint low) {
    return S3_Wide{low, high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Wide from_words(uint2 a) {
    return bits(a.y, a.x);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_small(uint2 a) {
    return fits_int(from_words(a)) && (abs(int(a.x)) <= 20000000);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Vec vec_(S3_Wide x, S3_Wide y, S3_Wide z) {
    return S2_Vec{x, y, z};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int quotient(int a, uint b) {
    int q = int(uint(abs(a)) / b);
    return select(q, -q, a < 0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_negative(S3_Wide a) {
    return int(a.high) < 0;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Wide wide(int a) {
    return S3_Wide{uint(a), uint(a >> 31)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int rounded(S3_Wide origin, int from, int a, int b) {
    int num = select(a, -a, b < 0);
    int den = abs(b);
    int q = quotient(num, uint(den));
    int rest = num - q * den;
    if (rest < 0) {
        q -= 1;
        rest += den;
    }
    int at = from + q;
    if ((2 * rest < den) || (((2 * rest) == den) && is_negative(op_add(origin, wide(at))))) {
        return at;
    }
    return at + 1;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_half(int a, int b) {
    return (2u * (uint(abs(a)) % uint(abs(b)))) == uint(abs(b));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Crossing crossing(uint4 chunk, S2_Vec origin, uint id, int a, int b) {
    int size_ = int(chunk.y);
    int3 from = int3(int3(cube_of(id >> 3, chunk.x + 1u))) * size_;
    int3 way = int3(int3(edge(id & 7u))) * size_;
    int d = a - b;
    int3 at = from;
    bool half_ = false;
    if (way.x != 0) {
        at.x = rounded(origin.x, from.x, way.x * a, d);
        half_ = is_half(way.x * a, d);
    }
    if (way.y != 0) {
        at.y = rounded(origin.y, from.y, way.y * a, d);
        half_ = half_ || is_half(way.y * a, d);
    }
    if (way.z != 0) {
        at.z = rounded(origin.z, from.z, way.z * a, d);
        half_ = half_ || is_half(way.z * a, d);
    }
    return S1_Crossing{at, half_};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Vec noise_op_add(S2_Vec a, S2_Vec b) {
    return vec_(op_add(a.x, b.x), op_add(a.y, b.y), op_add(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Vec vec_of(int3 a) {
    return vec_(wide(a.x), wide(a.y), wide(a.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float between(float a, float b, float t) {
    if (((a <= 0.0f) && (b >= 0.0f)) || ((a >= 0.0f) && (b <= 0.0f))) {
        return t * b + (1.0f - t) * a;
    }
    if (t == 1.0f) {
        return b;
    }
    float x = a + t * (b - a);
    if ((t > 1.0f) == (b > a)) {
        return select(b, x, b < x);
    }
    return select(b, x, x < b);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Wide millionths(float a) {
    uint bits_var = as_type<uint>(a);
    int exponent = int((bits_var >> 23) & 255u);
    if ((exponent == 0) || (exponent == 255)) {
        return whole(uint(0));
    }
    S3_Wide r = product_u32((bits_var & 8388607u) | 8388608u, uint(1000000));
    if (exponent >= 150) {
        for (int k = 0, k_end1 = min(exponent - 150, 19); k < k_end1; k++) {
            r = op_add(r, r);
        }
    } else {
        uint k = uint(150 - exponent);
        if (k >= 45u) {
            return whole(uint(0));
        }
        r = bits_down(op_add(r, power(k - 1u)), k);
    }
    if ((bits_var >> 31) != 0u) {
        return op_neg(r);
    }
    return r;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Vec beside(S2_Vec p, int k, int d) {
    S3_Wide step_ = wide(select(d, -d, (k & 1) != 0));
    if (k < 2) {
        return vec_(op_add(p.x, step_), p.y, p.z);
    }
    if (k < 4) {
        return vec_(p.x, op_add(p.y, step_), p.z);
    }
    return vec_(p.x, p.y, op_add(p.z, step_));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_vertex_buf0(device int* out, uint i, S1_Crossing c, int3 slope, uint id, bool half_) {
    out[i * 8u] = c.at.x;
    out[(i * 8u) + 1u] = c.at.y;
    out[(i * 8u) + 2u] = c.at.z;
    out[(i * 8u) + 3u] = slope.x;
    out[(i * 8u) + 4u] = slope.y;
    out[(i * 8u) + 5u] = slope.z;
    out[(i * 8u) + 6u] = int(id);
    out[(i * 8u) + 7u] = select(0, 1, half_);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float point_buf1(const device float* volume, int x, int y, int z, int cells) {
    uint side = uint(cells + 1);
    return volume[(((uint(clamp(z, 0, cells)) * side) + uint(clamp(y, 0, cells))) * side) + uint(clamp(x, 0, cells))];
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float along_x_buf2(const device float* volume, int x, int y, int z, int cells, float t) {
    return between(point_buf1(volume, x, y, z, cells), point_buf1(volume, x + 1, y, z, cells), t);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Wide value_at_buf3(const device float* volume, S2_Vec p, int cells) {
    float last = float(cells);
    float3 at = clamp(float3(float(int(p.x.low)), float(int(p.y.low)), float(int(p.z.low))) * 0.01f, float3(0.0f), float3(last));
    int x = min(int(at.x), cells - 1);
    int y = min(int(at.y), cells - 1);
    int z = min(int(at.z), cells - 1);
    float3 t = at - float3(float(x), float(y), float(z));
    float low = between(along_x_buf2(volume, x, y, z, cells, t.x), along_x_buf2(volume, x, y + 1, z, cells, t.x), t.y);
    float high = between(along_x_buf2(volume, x, y, z + 1, cells, t.x), along_x_buf2(volume, x, y + 1, z + 1, cells, t.x), t.y);
    return millionths(between(low, high, t.z));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint2* samples [[buffer(0)]], const device uint* edges [[buffer(1)]], device int* out [[buffer(2)]], const device float* volume [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x + params.chunk.z;
    if (i >= params.chunk.w) {
        return;
    }
    uint edge_var = edges[i];
    uint2 a = samples[edge_var >> 3];
    uint2 b = samples[other_end(edge_var, params.chunk.x + 1u)];
    bool small = is_small(a) && is_small(b);
    S2_Vec origin = vec_(from_words(params.origin.xy), from_words(params.origin.zw), from_words(params.origin_z.xy));
    S1_Crossing c = crossing(params.chunk, origin, edge_var, select(1, int(a.x), small), select(-1, int(b.x), small));
    S2_Vec p = noise_op_add(origin, vec_of(c.at));
    int d = max(1, int(params.chunk.y) / 2);
    int3 slope = int3(0, 0, 0);
    int first = 0;
    for (int k = 0, k_end2 = 6; k < k_end2; k++) {
        int v = int(value_at_buf3(volume, beside(p, k, d), int(params.volume.x)).low);
        if ((k & 1) == 0) {
            first = v;
        } else if (k == 1) {
            slope.x = first - v;
        } else if (k == 3) {
            slope.y = first - v;
        } else {
            slope.z = first - v;
        }
    }
    store_vertex_buf0(out, i, c, slope, edge_var, c.half_ || (!small));
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S3_Wide {
    uint low;
    uint high;
};
struct Params {
    uvec4 info;
    uvec4 chance;
    uvec4 band;
    uvec4 chunk;
    uvec4 origin;
    uvec4 origin_z;
    uvec4 volume;
};
layout(std430, binding = 0) readonly buffer Block0 { float b_volume[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uvec2 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uvec3 cube_of(uint i, uint cells_var) {
    uint _e3 = (i / cells_var);
    return uvec3((i - cells_var * (i / cells_var)), (_e3 - cells_var * (_e3 / cells_var)), (i / (cells_var * cells_var)));
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 words(S3_Wide a_1) {
    return uvec2(a_1.low, a_1.high);
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide whole(uint low) {
    return S3_Wide(low, 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide product_u32_(uint a_2, uint b_1) {
    uint a0_ = (a_2 & 65535u);
    uint a1_ = (a_2 >> 16u);
    uint b0_ = (b_1 & 65535u);
    uint b1_ = (b_1 >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle_var = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S3_Wide(((p00_ & 65535u) | (middle_var << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle_var >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide op_add(S3_Wide a_3, S3_Wide b_2) {
    uint low_4 = (a_3.low + b_2.low);
    return S3_Wide(low_4, ((a_3.high + b_2.high) + ((low_4 < a_3.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide bits_down(S3_Wide a_4, uint k_5) {
    if ((k_5 >= 32u)) {
        S3_Wide _e9 = whole((a_4.high >> uint((k_5 - 32u))));
        return _e9;
    }
    return S3_Wide(((a_4.low >> uint(k_5)) | (a_4.high << uint((32u - k_5)))), (a_4.high >> uint(k_5)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide power(uint k_6) {
    if ((k_6 >= 32u)) {
        return S3_Wide(0u, (1u << uint((k_6 - 32u))));
    }
    S3_Wide _e13 = whole((1u << uint(k_6)));
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide op_sub(S3_Wide a_5, S3_Wide b_3) {
    return S3_Wide((a_5.low - b_3.low), ((a_5.high - b_3.high) - ((a_5.low < b_3.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide op_neg(S3_Wide a_6) {
    S3_Wide _e2 = whole(0u);
    S3_Wide _e3 = op_sub(_e2, a_6);
    return _e3;
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide millionths(float a_7) {
    S3_Wide r = S3_Wide(0u, 0u);
    int k_7 = 0;
    uint bits_var = floatBitsToUint(a_7);
    int exponent = int(((bits_var >> 23u) & 255u));
    if (((exponent == 0) || (exponent == 255))) {
        S3_Wide _e13 = whole(0u);
        return _e13;
    }
    S3_Wide _e19 = product_u32_(((bits_var & 8388607u) | 8388608u), 1000000u);
    r = _e19;
    if ((exponent >= 150)) {
        int k_end1_ = min((exponent - 150), 19);
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e35 = k_7;
                k_7 = (_e35 + 1);
            }
            loop_init = false;
            int _e29 = k_7;
            if ((_e29 < k_end1_)) {
            } else {
                break;
            }
            {
                S3_Wide _e31 = r;
                S3_Wide _e32 = r;
                S3_Wide _e33 = op_add(_e31, _e32);
                r = _e33;
            }
        }
    } else {
        uint k_22 = uint((150 - exponent));
        if ((k_22 >= 45u)) {
            S3_Wide _e43 = whole(0u);
            return _e43;
        }
        S3_Wide _e44 = r;
        S3_Wide _e47 = power((k_22 - 1u));
        S3_Wide _e48 = op_add(_e44, _e47);
        S3_Wide _e49 = bits_down(_e48, k_22);
        r = _e49;
    }
    if (((bits_var >> 31u) != 0u)) {
        S3_Wide _e54 = r;
        S3_Wide _e55 = op_neg(_e54);
        return _e55;
    }
    S3_Wide _e56 = r;
    return _e56;
}

)"),
NEMI_COMPUTE_GLSL(R"(float point_buf0_(int x, int y, int z, int cells_var_1) {
    uint side_3 = uint((cells_var_1 + 1));
    float _e22 = b_volume[((((uint(min(max(z, 0), cells_var_1)) * side_3) + uint(min(max(y, 0), cells_var_1))) * side_3) + uint(min(max(x, 0), cells_var_1)))];
    return _e22;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    Params params_3 = b_params;
    uint i_8 = id.x;
    uint side_4 = (params_3.chunk.x + 1u);
    if ((i_8 >= ((side_4 * side_4) * side_4))) {
        return;
    }
    uvec3 _e27 = cube_of(i_8, side_4);
    ivec3 cell_4 = (ivec3(int((params_3.origin.x / 100u)), int((params_3.origin.z / 100u)), int((params_3.origin_z.x / 100u))) + ivec3(ivec3(_e27)));
    float _e39 = point_buf0_(cell_4.x, cell_4.y, cell_4.z, int(params_3.volume.x));
    S3_Wide _e40 = millionths(_e39);
    uvec2 _e41 = words(_e40);
    b_out[i_8] = _e41;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S3_Wide {
    uint low;
    uint high;
};
struct Params {
    uvec4 info;
    uvec4 chance;
    uvec4 band;
    uvec4 chunk;
    uvec4 origin;
    uvec4 origin_z;
    uvec4 volume;
};
struct S2_Vec {
    S3_Wide x;
    S3_Wide y;
    S3_Wide z;
};
struct S1_Crossing {
    ivec3 at;
    bool half_;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec2 b_samples[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_edges[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { int b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { float b_volume[]; };

)"),
NEMI_COMPUTE_GLSL(R"(uvec3 edge(uint k_8) {
    if ((k_8 < 3u)) {
        return uvec3(((k_8 == 0u) ? 1u : 0u), ((k_8 == 1u) ? 1u : 0u), ((k_8 == 2u) ? 1u : 0u));
    }
    return uvec3(((k_8 == 5u) ? 0u : 1u), ((k_8 == 4u) ? 0u : 1u), ((k_8 == 3u) ? 0u : 1u));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint other_end(uint id_10, uint side) {
    uvec3 _e4 = edge((id_10 & 7u));
    return (((id_10 >> 3u) + (((_e4.z * side) + _e4.y) * side)) + _e4.x);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool fits_int(S3_Wide a_8) {
    return (a_8.high == uint((int(a_8.low) >> 31u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide bits(uint high, uint low_1) {
    return S3_Wide(low_1, high);
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide from_words(uvec2 a_9) {
    S3_Wide _e3 = bits(a_9.y, a_9.x);
    return _e3;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_small(uvec2 a_10) {
    S3_Wide _e1 = from_words(a_10);
    bool _e2 = fits_int(_e1);
    return (_e2 && (abs(int(a_10.x)) <= 20000000));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Vec vec(S3_Wide x_1, S3_Wide y_1, S3_Wide z_1) {
    return S2_Vec(x_1, y_1, z_1);
}

)"),
NEMI_COMPUTE_GLSL(R"(int quotient(int a_11, uint b_4) {
    int q_1 = int((uint(abs(a_11)) / b_4));
    return ((a_11 < 0) ? -(q_1) : q_1);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_negative(S3_Wide a_12) {
    return (int(a_12.high) < 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide wide(int a_13) {
    return S3_Wide(uint(a_13), uint((a_13 >> 31u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(int rounded(S3_Wide origin, int from, int a_14, int b_5) {
    int q = 0;
    int rest = 0;
    bool local_1 = false;
    bool local_2 = false;
    int num = ((b_5 < 0) ? -(a_14) : a_14);
    int den = abs(b_5);
    int _e10 = quotient(num, uint(den));
    q = _e10;
    int _e12 = q;
    rest = (num - (_e12 * den));
    int _e16 = rest;
    if ((_e16 < 0)) {
        int _e19 = q;
        q = (_e19 - 1);
        int _e22 = rest;
        rest = (_e22 + den);
    }
    int _e24 = q;
    int at_3 = (from + _e24);
    int _e26 = rest;
    if (!(((2 * _e26) < den))) {
        int _e33 = rest;
        if (((2 * _e33) == den)) {
            S3_Wide _e39 = wide(at_3);
            S3_Wide _e40 = op_add(origin, _e39);
            bool _e41 = is_negative(_e40);
            local_2 = _e41;
        } else {
            local_2 = false;
        }
        bool _e43 = local_2;
        local_1 = _e43;
    } else {
        local_1 = true;
    }
    bool _e45 = local_1;
    if (_e45) {
        return at_3;
    }
    return (at_3 + 1);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_half(int a_15, int b_6) {
    uint _e4 = uint(abs(a_15));
    uint _e6 = uint(abs(b_6));
    return ((2u * (_e4 - _e6 * (_e4 / _e6))) == uint(abs(b_6)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Crossing crossing(uvec4 chunk, S2_Vec origin_1, uint id_11, int a_16, int b_7) {
    ivec3 at = ivec3(0);
    bool half_ = false;
    bool local_3 = false;
    bool local_4 = false;
    int size_4 = int(chunk.y);
    uvec3 _e12 = cube_of((id_11 >> 3u), (chunk.x + 1u));
    ivec3 from_3 = (ivec3(ivec3(_e12)) * size_4);
    uvec3 _e18 = edge((id_11 & 7u));
    ivec3 way = (ivec3(ivec3(_e18)) * size_4);
    int d_2 = (a_16 - b_7);
    at = from_3;
    if ((way.x != 0)) {
        int _e34 = rounded(origin_1.x, from_3.x, (way.x * a_16), d_2);
        at.x = _e34;
        bool _e37 = is_half((way.x * a_16), d_2);
        half_ = _e37;
    }
    if ((way.y != 0)) {
        int _e46 = rounded(origin_1.y, from_3.y, (way.y * a_16), d_2);
        at.y = _e46;
        bool _e47 = half_;
        if (!(_e47)) {
            bool _e53 = is_half((way.y * a_16), d_2);
            local_3 = _e53;
        } else {
            local_3 = true;
        }
        bool _e55 = local_3;
        half_ = _e55;
    }
    if ((way.z != 0)) {
        int _e64 = rounded(origin_1.z, from_3.z, (way.z * a_16), d_2);
        at.z = _e64;
        bool _e65 = half_;
        if (!(_e65)) {
            bool _e71 = is_half((way.z * a_16), d_2);
            local_4 = _e71;
        } else {
            local_4 = true;
        }
        bool _e73 = local_4;
        half_ = _e73;
    }
    ivec3 _e74 = at;
    bool _e75 = half_;
    return S1_Crossing(_e74, _e75);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Vec noise_op_add(S2_Vec a_17, S2_Vec b_8) {
    S3_Wide _e4 = op_add(a_17.x, b_8.x);
    S3_Wide _e7 = op_add(a_17.y, b_8.y);
    S3_Wide _e10 = op_add(a_17.z, b_8.z);
    S2_Vec _e11 = vec(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Vec vec_of(ivec3 a_18) {
    S3_Wide _e2 = wide(a_18.x);
    S3_Wide _e4 = wide(a_18.y);
    S3_Wide _e6 = wide(a_18.z);
    S2_Vec _e7 = vec(_e2, _e4, _e6);
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(float between(float a_19, float b_9, float t_2) {
    if ((((a_19 <= 0.0) && (b_9 >= 0.0)) || ((a_19 >= 0.0) && (b_9 <= 0.0)))) {
        return ((t_2 * b_9) + ((1.0 - t_2) * a_19));
    }
    if ((t_2 == 1.0)) {
        return b_9;
    }
    float x_6 = (a_19 + (t_2 * (b_9 - a_19)));
    if (((t_2 > 1.0) == (b_9 > a_19))) {
        return ((b_9 < x_6) ? x_6 : b_9);
    }
    return ((x_6 < b_9) ? x_6 : b_9);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Vec beside(S2_Vec p, int k_9, int d) {
    S3_Wide _e9 = wide((((k_9 & 1) != 0) ? -(d) : d));
    if ((k_9 < 2)) {
        S3_Wide _e13 = op_add(p.x, _e9);
        S2_Vec _e16 = vec(_e13, p.y, p.z);
        return _e16;
    }
    if ((k_9 < 4)) {
        S3_Wide _e21 = op_add(p.y, _e9);
        S2_Vec _e23 = vec(p.x, _e21, p.z);
        return _e23;
    }
    S3_Wide _e27 = op_add(p.z, _e9);
    S2_Vec _e28 = vec(p.x, p.y, _e27);
    return _e28;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_vertex_buf0_(uint i_1, S1_Crossing c, ivec3 slope_2, uint id_12, bool half_1) {
    b_out[(i_1 * 8u)] = c.at.x;
    b_out[((i_1 * 8u) + 1u)] = c.at.y;
    b_out[((i_1 * 8u) + 2u)] = c.at.z;
    b_out[((i_1 * 8u) + 3u)] = slope_2.x;
    b_out[((i_1 * 8u) + 4u)] = slope_2.y;
    b_out[((i_1 * 8u) + 5u)] = slope_2.z;
    b_out[((i_1 * 8u) + 6u)] = int(id_12);
    b_out[((i_1 * 8u) + 7u)] = (half_1 ? 1 : 0);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(float point_buf1_(int x_2, int y_2, int z_2, int cells_var_2) {
    uint side_3 = uint((cells_var_2 + 1));
    float _e22 = b_volume[((((uint(min(max(z_2, 0), cells_var_2)) * side_3) + uint(min(max(y_2, 0), cells_var_2))) * side_3) + uint(min(max(x_2, 0), cells_var_2)))];
    return _e22;
}

)"),
NEMI_COMPUTE_GLSL(R"(float along_x_buf2_(int x_3, int y_3, int z_3, int cells_var_3, float t_3) {
    float _e5 = point_buf1_(x_3, y_3, z_3, cells_var_3);
    float _e8 = point_buf1_((x_3 + 1), y_3, z_3, cells_var_3);
    float _e9 = between(_e5, _e8, t_3);
    return _e9;
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide value_at_buf3_(S2_Vec p_1, int cells_var_4) {
    float last_1 = float(cells_var_4);
    vec3 at_4 = clamp((vec3(float(int(p_1.x.low)), float(int(p_1.y.low)), float(int(p_1.z.low))) * 0.01), vec3(0.0), vec3(last_1));
    int x_7 = min(int(at_4.x), (cells_var_4 - 1));
    int y_5 = min(int(at_4.y), (cells_var_4 - 1));
    int z_5 = min(int(at_4.z), (cells_var_4 - 1));
    vec3 t_8 = (at_4 - vec3(float(x_7), float(y_5), float(z_5)));
    float _e43 = along_x_buf2_(x_7, y_5, z_5, cells_var_4, t_8.x);
    float _e47 = along_x_buf2_(x_7, (y_5 + 1), z_5, cells_var_4, t_8.x);
    float _e49 = between(_e43, _e47, t_8.y);
    float _e53 = along_x_buf2_(x_7, y_5, (z_5 + 1), cells_var_4, t_8.x);
    float _e59 = along_x_buf2_(x_7, (y_5 + 1), (z_5 + 1), cells_var_4, t_8.x);
    float _e61 = between(_e53, _e59, t_8.y);
    float _e63 = between(_e49, _e61, t_8.z);
    S3_Wide _e64 = millionths(_e63);
    return _e64;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    bool local = false;
    ivec3 slope = ivec3(0, 0, 0);
    int first = 0;
    int k = 0;
    Params params_3 = b_params;
    uint i_8 = (id_1.x + params_3.chunk.z);
    if ((i_8 >= params_3.chunk.w)) {
        return;
    }
    uint edge_var = b_edges[i_8];
    uvec2 a_54 = b_samples[(edge_var >> 3u)];
    uint _e23 = other_end(edge_var, (params_3.chunk.x + 1u));
    uvec2 b_23 = b_samples[_e23];
    bool _e26 = is_small(a_54);
    if (_e26) {
        bool _e29 = is_small(b_23);
        local = _e29;
    } else {
        local = false;
    }
    bool small = local;
    S3_Wide _e34 = from_words(params_3.origin.xy);
    S3_Wide _e37 = from_words(params_3.origin.zw);
    S3_Wide _e40 = from_words(params_3.origin_z.xy);
    S2_Vec _e41 = vec(_e34, _e37, _e40);
    S1_Crossing _e51 = crossing(params_3.chunk, _e41, edge_var, (small ? int(a_54.x) : 1), (small ? int(b_23.x) : -1));
    S2_Vec _e53 = vec_of(_e51.at);
    S2_Vec _e54 = noise_op_add(_e41, _e53);
    int d_3 = max(1, (int(params_3.chunk.y) / 2));
    bool loop_init_11 = true;
    while(true) {
        if (!loop_init_11) {
            int _e103 = k;
            k = (_e103 + 1);
        }
        loop_init_11 = false;
        int _e72 = k;
        if ((_e72 < 6)) {
        } else {
            break;
        }
        {
            int _e74 = k;
            S2_Vec _e75 = beside(_e54, _e74, d_3);
            S3_Wide _e79 = value_at_buf3_(_e75, int(params_3.volume.x));
            int v_1 = int(_e79.low);
            int _e82 = k;
            if (((_e82 & 1) == 0)) {
                first = v_1;
            } else {
                int _e87 = k;
                if ((_e87 == 1)) {
                    int _e91 = first;
                    slope.x = (_e91 - v_1);
                } else {
                    int _e93 = k;
                    if ((_e93 == 3)) {
                        int _e97 = first;
                        slope.y = (_e97 - v_1);
                    } else {
                        int _e100 = first;
                        slope.z = (_e100 - v_1);
                    }
                }
            }
        }
    }
    ivec3 _e105 = slope;
    store_vertex_buf0_(i_8, _e51, _e105, edge_var, (_e51.half_ || !(small)));
    return;
}

)")};

inline Kernel samplesOf() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}), 2};
}

inline Kernel vertices() {
    return {joined(kMetal, {0, 1, 15, 16, 2, 17, 18, 19, 20, 21, 22, 23, 3, 24, 25, 7, 26, 27, 28, 29, 30, 31, 32, 5, 6, 8, 9, 10, 11, 33, 34, 35, 36, 37, 38, 39}),
            joined(kGlsl, {0, 16, 17, 18, 19, 3, 4, 6, 7, 8, 9, 10, 11, 12, 13, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41}), 4};
}

} // namespace nemi::compute::volume_mesh
