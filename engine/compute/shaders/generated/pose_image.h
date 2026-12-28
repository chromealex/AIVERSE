// Made by tools/fledge/shaders.py from pose_image.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::pose_image {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 size_;
    uint4 info;
    float4 box;
    float4 mean;
    float4 deviation;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float channel_buf0(const device uint* picture, uint4 size_, int x, int y, int c) {
    if ((((x < 0) || (y < 0)) || (x >= int(size_.z))) || (y >= int(size_.w))) {
        return 0.0f;
    }
    return float((picture[(uint(y) * size_.z) + uint(x)] >> (8u * uint(c))) & 255u);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* picture [[buffer(0)]], device float* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.w) {
        return;
    }
    uint t = params.info.z + id.x;
    uint4 size_ = params.size_;
    if (t >= (size_.x * size_.y)) {
        return;
    }
    float4 box = params.box;
    float x = box.x - 0.5f * box.z + (float(t % size_.x) + 0.5f) * box.z / float(size_.x);
    float y = box.y - 0.5f * box.w + (float(t / size_.x) + 0.5f) * box.w / float(size_.y);
    float u = x;
    float v = y;
    if (params.info.x == 90u) {
        u = y;
        v = float(int(size_.w) - 1) - x;
    } else if (params.info.x == 180u) {
        u = float(int(size_.z) - 1) - x;
        v = float(int(size_.w) - 1) - y;
    } else if (params.info.x == 270u) {
        u = float(int(size_.z) - 1) - y;
        v = x;
    }
    int x0 = int(floor(u));
    int y0 = int(floor(v));
    float ax = u - floor(u);
    float ay = v - floor(v);
    for (int c = 0, c_end1 = 3; c < c_end1; c++) {
        int from = select(c, 2 - c, params.info.y != 0u);
        float a = channel_buf0(picture, size_, x0, y0, from);
        float b = channel_buf0(picture, size_, x0, y0 + 1, from);
        float high = a + (channel_buf0(picture, size_, x0 + 1, y0, from) - a) * ax;
        float low = b + (channel_buf0(picture, size_, x0 + 1, y0 + 1, from) - b) * ax;
        float mean = params.mean.z;
        float deviation = params.deviation.z;
        if (from == 0) {
            mean = params.mean.x;
            deviation = params.deviation.x;
        } else if (from == 1) {
            mean = params.mean.y;
            deviation = params.deviation.y;
        }
        out[((uint(c) * size_.x) * size_.y) + t] = (high + (low - high) * ay - mean) / deviation;
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float nudge(float d) {
    return 0.25f * sign(d);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* maps [[buffer(0)]], device float4* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.w) {
        return;
    }
    uint k = params.info.z + id.x;
    if (k >= params.size_.x) {
        return;
    }
    uint height = params.size_.y;
    uint width = params.size_.z;
    uint base = (k * width) * height;
    uint best = uint(0);
    for (int j = 1, j_end1 = int(width * height); j < j_end1; j++) {
        if (maps[base + uint(j)] > maps[base + best]) {
            best = uint(j);
        }
    }
    uint x = best % width;
    uint y = best / width;
    float top = maps[base + best];
    float fx = float(x);
    float fy = float(y);
    if ((x > 0u) && ((x + 1u) < width)) {
        fx += nudge(maps[(base + best) + 1u] - maps[(base + best) - 1u]);
    }
    if ((y > 0u) && ((y + 1u) < height)) {
        fy += nudge(maps[(base + best) + width] - maps[(base + best) - width]);
    }
    out[k] = float4((fx + 0.5f) * params.box.x / float(width) - 0.5f, (fy + 0.5f) * params.box.y / float(height) - 0.5f, top, 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint highest_buf0(const device float* lines_var, uint base, uint count) {
    uint best = uint(0);
    for (int j = 1, j_end1 = int(count); j < j_end1; j++) {
        if (lines_var[base + uint(j)] > lines_var[base + best]) {
            best = uint(j);
        }
    }
    return best;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint highest_buf1(const device float* lines_var, uint base, uint count) {
    uint best = uint(0);
    for (int j = 1, j_end2 = int(count); j < j_end2; j++) {
        if (lines_var[base + uint(j)] > lines_var[base + best]) {
            best = uint(j);
        }
    }
    return best;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* across [[buffer(0)]], const device float* down [[buffer(1)]], device float4* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.w) {
        return;
    }
    uint k = params.info.z + id.x;
    if (k >= params.size_.x) {
        return;
    }
    uint x = highest_buf1(across, k * params.size_.y, params.size_.y);
    uint y = highest_buf0(down, k * params.size_.z, params.size_.z);
    float height = min(across[(k * params.size_.y) + x], down[(k * params.size_.z) + y]);
    out[k] = float4(float(x) / params.box.z, float(y) / params.box.z, height, 0.0f);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 size;
    uvec4 info;
    vec4 box;
    vec4 mean;
    vec4 deviation;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_picture[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { float b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(float channel_buf0_(uvec4 size, int x, int y, int c_1) {
    if (((((x < 0) || (y < 0)) || (x >= int(size.z))) || (y >= int(size.w)))) {
        return 0.0;
    }
    uint _e25 = b_picture[((uint(y) * size.z) + uint(x))];
    return float(((_e25 >> uint((8u * uint(c_1)))) & 255u));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    float u = 0.0;
    float v = 0.0;
    int c = 0;
    float mean = 0.0;
    float deviation = 0.0;
    Params params = b_params;
    if ((id.x >= params.info.w)) {
        return;
    }
    uint t = (params.info.z + id.x);
    uvec4 size_1 = params.size;
    if ((t >= (size_1.x * size_1.y))) {
        return;
    }
    vec4 box = params.box;
    uint _e22 = size_1.x;
    float x_1 = ((box.x - (0.5 * box.z)) + (((float((t - _e22 * (t / _e22))) + 0.5) * box.z) / float(size_1.x)));
    float y_1 = ((box.y - (0.5 * box.w)) + (((float((t / size_1.x)) + 0.5) * box.w) / float(size_1.y)));
    u = x_1;
    v = y_1;
    if ((params.info.x == 90u)) {
        u = y_1;
        v = (float((int(size_1.w) - 1)) - x_1);
    } else {
        if ((params.info.x == 180u)) {
            u = (float((int(size_1.z) - 1)) - x_1);
            v = (float((int(size_1.w) - 1)) - y_1);
        } else {
            if ((params.info.x == 270u)) {
                u = (float((int(size_1.z) - 1)) - y_1);
                v = x_1;
            }
        }
    }
    float _e87 = u;
    int x0_ = int(floor(_e87));
    float _e90 = v;
    int y0_ = int(floor(_e90));
    float _e93 = u;
    float _e94 = u;
    float ax = (_e93 - floor(_e94));
    float _e97 = v;
    float _e98 = v;
    float ay = (_e97 - floor(_e98));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e168 = c;
            c = (_e168 + 1);
        }
        loop_init = false;
        int _e104 = c;
        if ((_e104 < 3)) {
        } else {
            break;
        }
        {
            int _e106 = c;
            int _e107 = c;
            int from = ((params.info.y != 0u) ? (2 - _e107) : _e106);
            float _e115 = channel_buf0_(size_1, x0_, y0_, from);
            float _e118 = channel_buf0_(size_1, x0_, (y0_ + 1), from);
            float _e121 = channel_buf0_(size_1, (x0_ + 1), y0_, from);
            float high = (_e115 + ((_e121 - _e115) * ax));
            float _e129 = channel_buf0_(size_1, (x0_ + 1), (y0_ + 1), from);
            float low = (_e118 + ((_e129 - _e118) * ax));
            mean = params.mean.z;
            deviation = params.deviation.z;
            if ((from == 0)) {
                mean = params.mean.x;
                deviation = params.deviation.x;
            } else {
                if ((from == 1)) {
                    mean = params.mean.y;
                    deviation = params.deviation.y;
                }
            }
            int _e152 = c;
            float _e163 = mean;
            float _e165 = deviation;
            b_out[(((uint(_e152) * size_1.x) * size_1.y) + t)] = (((high + ((low - high) * ay)) - _e163) / _e165);
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 size;
    uvec4 info;
    vec4 box;
    vec4 mean;
    vec4 deviation;
};
layout(std430, binding = 0) readonly buffer Block0 { float b_maps[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { vec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(float nudge(float d) {
    return (0.25 * sign(d));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint best = 0u;
    int j = 1;
    float fx = 0.0;
    float fy = 0.0;
    Params params = b_params;
    if ((id_1.x >= params.info.w)) {
        return;
    }
    uint k = (params.info.z + id_1.x);
    if ((k >= params.size.x)) {
        return;
    }
    uint height = params.size.y;
    uint width = params.size.z;
    uint base_2 = ((k * width) * height);
    int j_end2_ = int((width * height));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e43 = j;
            j = (_e43 + 1);
        }
        loop_init = false;
        int _e26 = j;
        if ((_e26 < j_end2_)) {
        } else {
            break;
        }
        {
            int _e29 = j;
            float _e33 = b_maps[(base_2 + uint(_e29))];
            uint _e35 = best;
            float _e38 = b_maps[(base_2 + _e35)];
            if ((_e33 > _e38)) {
                int _e40 = j;
                best = uint(_e40);
            }
        }
    }
    uint _e45 = best;
    uint x_1 = (_e45 - width * (_e45 / width));
    uint _e47 = best;
    uint y_1 = (_e47 / width);
    uint _e50 = best;
    float top = b_maps[(base_2 + _e50)];
    fx = float(x_1);
    fy = float(y_1);
    if (((x_1 > 0u) && ((x_1 + 1u) < width))) {
        float _e64 = fx;
        uint _e66 = best;
        float _e71 = b_maps[((base_2 + _e66) + 1u)];
        uint _e73 = best;
        float _e78 = b_maps[((base_2 + _e73) - 1u)];
        float _e80 = nudge((_e71 - _e78));
        fx = (_e64 + _e80);
    }
    if (((y_1 > 0u) && ((y_1 + 1u) < height))) {
        float _e88 = fy;
        uint _e90 = best;
        float _e94 = b_maps[((base_2 + _e90) + width)];
        uint _e96 = best;
        float _e100 = b_maps[((base_2 + _e96) - width)];
        float _e102 = nudge((_e94 - _e100));
        fy = (_e88 + _e102);
    }
    float _e106 = fx;
    float _e116 = fy;
    b_out[k] = vec4(((((_e106 + 0.5) * params.box.x) / float(width)) - 0.5), ((((_e116 + 0.5) * params.box.y) / float(height)) - 0.5), top, 0.0);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 size;
    uvec4 info;
    vec4 box;
    vec4 mean;
    vec4 deviation;
};
layout(std430, binding = 0) readonly buffer Block0 { float b_across[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { float b_down[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { vec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(uint highest_buf0_(uint base, uint count) {
    uint best_1 = 0u;
    int j_1 = 1;
    int j_end3_ = int(count);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e24 = j_1;
            j_1 = (_e24 + 1);
        }
        loop_init = false;
        int _e7 = j_1;
        if ((_e7 < j_end3_)) {
        } else {
            break;
        }
        {
            int _e10 = j_1;
            float _e14 = b_down[(base + uint(_e10))];
            uint _e16 = best_1;
            float _e19 = b_down[(base + _e16)];
            if ((_e14 > _e19)) {
                int _e21 = j_1;
                best_1 = uint(_e21);
            }
        }
    }
    uint _e26 = best_1;
    return _e26;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint highest_buf1_(uint base_1, uint count_1) {
    uint best_2 = 0u;
    int j_2 = 1;
    int j_end4_ = int(count_1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e24 = j_2;
            j_2 = (_e24 + 1);
        }
        loop_init_1 = false;
        int _e7 = j_2;
        if ((_e7 < j_end4_)) {
        } else {
            break;
        }
        {
            int _e10 = j_2;
            float _e14 = b_across[(base_1 + uint(_e10))];
            uint _e16 = best_2;
            float _e19 = b_across[(base_1 + _e16)];
            if ((_e14 > _e19)) {
                int _e21 = j_2;
                best_2 = uint(_e21);
            }
        }
    }
    uint _e26 = best_2;
    return _e26;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    Params params = b_params;
    if ((id_2.x >= params.info.w)) {
        return;
    }
    uint k = (params.info.z + id_2.x);
    if ((k >= params.size.x)) {
        return;
    }
    uint _e19 = highest_buf1_((k * params.size.y), params.size.y);
    uint _e25 = highest_buf0_((k * params.size.z), params.size.z);
    float _e32 = b_across[((k * params.size.y) + _e19)];
    float _e39 = b_down[((k * params.size.z) + _e25)];
    float height = min(_e32, _e39);
    b_out[k] = vec4((float(_e19) / params.box.z), (float(_e25) / params.box.z), height, 0.0);
    return;
}

)")};

inline Kernel crop() {
    return {joined(kMetal, {0, 1, 2, 3}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5}), 2};
}

inline Kernel peaks() {
    return {joined(kMetal, {0, 1, 4, 5}),
            joined(kGlsl, {0, 6, 7, 3, 8, 9}), 2};
}

inline Kernel lines() {
    return {joined(kMetal, {0, 1, 6, 7, 8}),
            joined(kGlsl, {0, 10, 11, 12, 3, 13, 14, 15}), 3};
}

} // namespace nemi::compute::pose_image
