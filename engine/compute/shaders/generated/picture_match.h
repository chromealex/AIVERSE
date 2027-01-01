// Made by tools/fledge/shaders.py from picture_match.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::picture_match {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 extra;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint none() {
    return uint(4294967295u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float side(float2 a, float2 b, float2 p) {
    return (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* corners [[buffer(0)]], device uint* depths [[buffer(1)]], device uint* triangles [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint width = params.info.x;
    if (i >= (width * params.info.y)) {
        return;
    }
    float2 p = float2(float(i % width) + 0.5f, float(i / width) + 0.5f);
    float best = 0.0f;
    uint found = none();
    for (int t = 0, t_end1 = int(params.info.z); t < t_end1; t++) {
        float4 bounds = corners[t * 4 + 3];
        if ((((p.x < bounds.x) || (p.x > bounds.z)) || (p.y < bounds.y)) || (p.y > bounds.w)) {
            continue;
        }
        float4 a = corners[t * 4];
        float4 b = corners[t * 4 + 1];
        float4 c = corners[t * 4 + 2];
        float e0 = side(a.xy, b.xy, p);
        float e1 = side(b.xy, c.xy, p);
        float e2 = side(c.xy, a.xy, p);
        float area = e0 + e1 + e2;
        if (area > 0.0f) {
            if (((e0 < 0.0f) || (e1 < 0.0f)) || (e2 < 0.0f)) {
                continue;
            }
        } else if (area < 0.0f) {
            if (((e0 > 0.0f) || (e1 > 0.0f)) || (e2 > 0.0f)) {
                continue;
            }
        } else {
            continue;
        }
        float z = (e1 * a.z + e2 * b.z + e0 * c.z) / area;
        if ((z < 0.0f) || (z > 1.0f)) {
            continue;
        }
        if ((found == none()) || (z < best)) {
            best = z;
            found = uint(t);
        }
    }
    triangles[i] = found;
    if (found == none()) {
        depths[i] = 2139095040u;
    } else {
        depths[i] = as_type<uint>(best);
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int channel(uint c, uint shift) {
    return int((c >> shift) & 255u);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* pixels [[buffer(0)]], device uint* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.x) {
        return;
    }
    uint c = pixels[id.x];
    uint back = params.info.z;
    int r = channel(c, uint(0)) - channel(back, uint(0));
    int g = channel(c, uint(8)) - channel(back, uint(8));
    int b = channel(c, uint(16)) - channel(back, uint(16));
    bool differs = (params.info.y != 0u) || (uint(r * r + g * g + b * b) > params.info.w);
    out[id.x] = select(uint(0), uint(1), ((c >> 24) >= params.extra.x) && differs);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void reach_buf0(device atomic_uint* ends, uint at, uint k) {
    atomic_fetch_min_explicit(&ends[int(at)], k, memory_order_relaxed);
    atomic_fetch_max_explicit(&ends[int(at + 1u)], k, memory_order_relaxed);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void reach_buf1(device atomic_uint* ends, uint at, uint k) {
    atomic_fetch_min_explicit(&ends[int(at)], k, memory_order_relaxed);
    atomic_fetch_max_explicit(&ends[int(at + 1u)], k, memory_order_relaxed);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* model [[buffer(0)]], const device uint* picture [[buffer(1)]], const device uint* columns [[buffer(2)]], const device uint* lines [[buffer(3)]], device uint* classes [[buffer(4)]], device atomic_uint* counts [[buffer(5)]], device atomic_uint* row_ends [[buffer(6)]], device atomic_uint* column_ends [[buffer(7)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint width = params.info.x;
    if (i >= (width * params.info.y)) {
        return;
    }
    uint x = i % width;
    uint y = i / width;
    bool in_model = model[i] != 0u;
    bool in_picture = false;
    if ((columns[x] != none()) && (lines[y] != none())) {
        in_picture = picture[(lines[y] * params.info.z) + columns[x]] != 0u;
    }
    uint kind = uint(0);
    if (in_model) {
        kind = select(uint(2), uint(1), in_picture);
        reach_buf1(row_ends, y * 4u, x + 1u);
        reach_buf0(column_ends, x * 4u, y + 1u);
    } else if (in_picture) {
        kind = 3u;
    }
    if (in_picture) {
        reach_buf1(row_ends, (y * 4u) + 2u, x + 1u);
        reach_buf0(column_ends, (x * 4u) + 2u, y + 1u);
    }
    classes[i] = kind;
    atomic_fetch_add_explicit(&counts[int(kind)], 1u, memory_order_relaxed);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    uvec4 extra;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_corners[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_depths[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uint none() {
    return 4294967295u;
}

)"),
NEMI_COMPUTE_GLSL(R"(float side(vec2 a, vec2 b, vec2 p) {
    return (((b.x - a.x) * (p.y - a.y)) - ((b.y - a.y) * (p.x - a.x)));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    float best = 0.0;
    uint found = 0u;
    int t = 0;
    Params params = b_params;
    uint i = id.x;
    uint width = params.info.x;
    if ((i >= (width * params.info.y))) {
        return;
    }
    vec2 p_1 = vec2((float((i - width * (i / width))) + 0.5), (float((i / width)) + 0.5));
    uint _e21 = none();
    found = _e21;
    int t_end1_ = int(params.info.z);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e129 = t;
            t = (_e129 + 1);
        }
        loop_init = false;
        int _e28 = t;
        if ((_e28 < t_end1_)) {
        } else {
            break;
        }
        {
            int _e31 = t;
            vec4 bounds = b_corners[((_e31 * 4) + 3)];
            if (((((p_1.x < bounds.x) || (p_1.x > bounds.z)) || (p_1.y < bounds.y)) || (p_1.y > bounds.w))) {
                continue;
            }
            int _e54 = t;
            vec4 a_1 = b_corners[(_e54 * 4)];
            int _e60 = t;
            vec4 b_1 = b_corners[((_e60 * 4) + 1)];
            int _e68 = t;
            vec4 c_1 = b_corners[((_e68 * 4) + 2)];
            float _e77 = side(a_1.xy, b_1.xy, p_1);
            float _e80 = side(b_1.xy, c_1.xy, p_1);
            float _e83 = side(c_1.xy, a_1.xy, p_1);
            float area = ((_e77 + _e80) + _e83);
            if ((area > 0.0)) {
                if ((((_e77 < 0.0) || (_e80 < 0.0)) || (_e83 < 0.0))) {
                    continue;
                }
            } else {
                if ((area < 0.0)) {
                    if ((((_e77 > 0.0) || (_e80 > 0.0)) || (_e83 > 0.0))) {
                        continue;
                    }
                } else {
                    continue;
                }
            }
            float z = ((((_e80 * a_1.z) + (_e83 * b_1.z)) + (_e77 * c_1.z)) / area);
            if (((z < 0.0) || (z > 1.0))) {
                continue;
            }
            uint _e120 = found;
            uint _e121 = none();
            float _e123 = best;
            if (((_e120 == _e121) || (z < _e123))) {
                best = z;
                int _e126 = t;
                found = uint(_e126);
            }
        }
    }
    uint _e133 = found;
    b_triangles[i] = _e133;
    uint _e134 = found;
    uint _e135 = none();
    if ((_e134 == _e135)) {
        b_depths[i] = 2139095040u;
        return;
    } else {
        float _e142 = best;
        b_depths[i] = floatBitsToUint(_e142);
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    uvec4 extra;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_pixels[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(int channel(uint c, uint shift) {
    return int(((c >> uint(shift)) & 255u));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    bool local = false;
    Params params = b_params;
    if ((id_1.x >= params.info.x)) {
        return;
    }
    uint c_1 = b_pixels[id_1.x];
    uint back = params.info.z;
    int _e14 = channel(c_1, 0u);
    int _e16 = channel(back, 0u);
    int r = (_e14 - _e16);
    int _e19 = channel(c_1, 8u);
    int _e21 = channel(back, 8u);
    int g = (_e19 - _e21);
    int _e24 = channel(c_1, 16u);
    int _e26 = channel(back, 16u);
    int b_1 = (_e24 - _e26);
    if (!((params.info.y != 0u))) {
        local = (uint((((r * r) + (g * g)) + (b_1 * b_1))) > params.info.w);
    } else {
        local = true;
    }
    bool differs = local;
    b_out[id_1.x] = ((((c_1 >> 24u) >= params.extra.x) && differs) ? 1u : 0u);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    uvec4 extra;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_model[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_picture[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_columns[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { uint b_lines[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { uint b_classes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) buffer Block5 { uint b_counts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 6) buffer Block6 { uint b_row_ends[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 7) buffer Block7 { uint b_column_ends[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void reach_buf0_(uint at, uint k) {
    uint _e5 = atomicMin(b_column_ends[int(at)], k);
    uint _e11 = atomicMax(b_column_ends[int((at + 1u))], k);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void reach_buf1_(uint at_1, uint k_1) {
    uint _e5 = atomicMin(b_row_ends[int(at_1)], k_1);
    uint _e11 = atomicMax(b_row_ends[int((at_1 + 1u))], k_1);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    bool in_picture = false;
    bool local_1 = false;
    uint kind = 0u;
    Params params = b_params;
    uint i = id_2.x;
    uint width = params.info.x;
    if ((i >= (width * params.info.y))) {
        return;
    }
    uint x = (i - width * (i / width));
    uint y = (i / width);
    uint _e14 = b_model[i];
    bool in_model = (_e14 != 0u);
    uint _e21 = b_columns[x];
    uint _e22 = none();
    if ((_e21 != _e22)) {
        uint _e28 = b_lines[y];
        uint _e29 = none();
        local_1 = (_e28 != _e29);
    } else {
        local_1 = false;
    }
    bool _e32 = local_1;
    if (_e32) {
        uint _e36 = b_lines[y];
        uint _e42 = b_columns[x];
        uint _e45 = b_picture[((_e36 * params.info.z) + _e42)];
        in_picture = (_e45 != 0u);
    }
    if (in_model) {
        bool _e52 = in_picture;
        kind = (_e52 ? 1u : 2u);
        reach_buf1_((y * 4u), (x + 1u));
        reach_buf0_((x * 4u), (y + 1u));
    } else {
        bool _e62 = in_picture;
        if (_e62) {
            kind = 3u;
        }
    }
    bool _e64 = in_picture;
    if (_e64) {
        reach_buf1_(((y * 4u) + 2u), (x + 1u));
        reach_buf0_(((x * 4u) + 2u), (y + 1u));
    }
    uint _e79 = kind;
    b_classes[i] = _e79;
    uint _e81 = kind;
    uint _e85 = atomicAdd(b_counts[int(_e81)], 1u);
    return;
}

)")};

inline Kernel draw() {
    return {joined(kMetal, {0, 1, 2, 3, 4}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7}), 3};
}

inline Kernel mask() {
    return {joined(kMetal, {0, 1, 5, 6}),
            joined(kGlsl, {0, 8, 9, 4, 10, 11}), 2};
}

inline Kernel compare() {
    return {joined(kMetal, {0, 1, 2, 7, 8, 9}),
            joined(kGlsl, {0, 12, 13, 14, 15, 16, 17, 18, 19, 4, 5, 20, 21, 22}), 8};
}

} // namespace nemi::compute::picture_match
