// Made by tools/fledge/shaders.py from liqua_flood.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::liqua_flood {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Number {
    float v;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 count;
    uint4 c[3];
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number pick(uint4 words, uint k) {
    return S1_Number{as_type<float>(words[int(k % 4u)])};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint vector(uint k) {
    return k / 4u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool op_less(S1_Number a, S1_Number b) {
    return a.v < b.v;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf0(const device uint* words, uint k) {
    return S1_Number{as_type<float>(words[k])};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* points [[buffer(0)]], device uint* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.count.x) {
        return;
    }
    bool hit = true;
    for (int i = 0, i_end1 = 3; i < i_end1; i++) {
        uint axis = uint(i);
        S1_Number x = load_buf0(points, (id.x * 3u) + axis);
        S1_Number low = pick(params.c[vector(axis)], axis);
        S1_Number high = pick(params.c[vector(axis + 3u)], axis + 3u);
        if (op_less(x, low) || (!op_less(x, high))) {
            hit = false;
        }
    }
    out[id.x] = select(uint(0), uint(1), hit);
}

)"),
NEMI_MSL_SOURCE(R"(struct S1_Number {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number _number(uint low, uint high) {
    return S1_Number{low, high};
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool op_less(S1_Number a, S1_Number b) {
    if (a.high != b.high) {
        return int(a.high) < int(b.high);
    }
    return a.low < b.low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number load_buf0(const device uint* words, uint k) {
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
struct Params {
    uvec4 count;
    uvec4 c[3];
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number pick(uvec4 words, uint k) {
    return S1_Number(uintBitsToFloat(words[int((k - 4u * (k / 4u)))]));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint vector(uint k_1) {
    return (k_1 / 4u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Number a, S1_Number b) {
    return (a.v < b.v);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf0_(uint k_2) {
    uint _e3 = b_points[k_2];
    return S1_Number(uintBitsToFloat(_e3));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    bool hit = true;
    int i = 0;
    bool local = false;
    uint _e5 = b_params.count.x;
    if ((id.x >= _e5)) {
        return;
    }
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e47 = i;
            i = (_e47 + 1);
        }
        loop_init = false;
        int _e12 = i;
        if ((_e12 < 3)) {
        } else {
            break;
        }
        {
            int _e14 = i;
            uint axis = uint(_e14);
            S1_Number _e20 = load_buf0_(((id.x * 3u) + axis));
            uint _e23 = vector(axis);
            uvec4 _e25 = b_params.c[_e23];
            S1_Number _e26 = pick(_e25, axis);
            uint _e31 = vector((axis + 3u));
            uvec4 _e33 = b_params.c[_e31];
            S1_Number _e36 = pick(_e33, (axis + 3u));
            bool _e37 = op_less(_e20, _e26);
            if (!(_e37)) {
                bool _e41 = op_less(_e20, _e36);
                local = !(_e41);
            } else {
                local = true;
            }
            bool _e44 = local;
            if (_e44) {
                hit = false;
            }
        }
    }
    bool _e54 = hit;
    b_out[id.x] = (_e54 ? 1u : 0u);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Number {
    uint low;
    uint high;
};
struct Params {
    uvec4 count;
    uvec4 c[3];
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _number(uint low, uint high) {
    return S1_Number(low, high);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number pick(uvec4 words, uint k) {
    if (((k - 2u * (k / 2u)) == 0u)) {
        S1_Number _e8 = _number(words.x, words.y);
        return _e8;
    }
    S1_Number _e11 = _number(words.z, words.w);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint vector(uint k_1) {
    return (k_1 / 2u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Number a, S1_Number b) {
    if ((a.high != b.high)) {
        return (int(a.high) < int(b.high));
    }
    return (a.low < b.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number load_buf0_(uint k_2) {
    uint _e5 = b_points[(k_2 * 2u)];
    uint _e12 = b_points[((k_2 * 2u) + 1u)];
    S1_Number _e13 = _number(_e5, _e12);
    return _e13;
}

)")};

inline Kernel inside(bool exact) {
    if (exact)
        return {joined(kMetal, {0, 8, 2, 9, 10, 11, 12, 13, 7}),
            joined(kGlsl, {0, 9, 2, 3, 10, 11, 12, 13, 14, 8}), 2};
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8}), 2};
}

} // namespace nemi::compute::liqua_flood
