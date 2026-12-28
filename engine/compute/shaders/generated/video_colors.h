// Made by tools/fledge/shaders.py from video_colors.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::video_colors {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    int4 size_;
    int4 a;
    int4 b;
    int4 c;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int bytes_buf0(const device uint* words, int k) {
    return int((words[k >> 2] >> (uint(k & 3) * 8u)) & 255u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int bytes_buf1(const device uint* words, int k) {
    return int((words[k >> 2] >> (uint(k & 3) * 8u)) & 255u);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* brightness [[buffer(0)]], const device uint* colours [[buffer(1)]], device uint* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    int i = int(id.x) + params.c.x;
    int width = params.size_.x;
    if (i >= width * params.size_.y) {
        return;
    }
    int x = i % width;
    int y = i / width;
    int row = y / 2 * params.size_.w;
    int at_u = row + x / 2 * 2;
    int at_v = at_u + 1;
    if (params.a.x != 0) {
        at_u = row + x / 2;
        at_v = at_u + params.a.y;
    }
    int u = bytes_buf1(colours, at_u) - 128;
    int v = bytes_buf1(colours, at_v) - 128;
    int l = (bytes_buf0(brightness, y * params.size_.z + x) - params.a.z) * params.a.w + 8192;
    int r = clamp((l + params.b.x * v) >> 14, 0, 255);
    int g = clamp((l - params.b.y * u - params.b.z * v) >> 14, 0, 255);
    int b = clamp((l + params.b.w * u) >> 14, 0, 255);
    out[i] = ((uint(r) | (uint(g) << 8)) | (uint(b) << 16)) | 4278190080u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int by(int3 a, int4 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 rgb(uint word) {
    return int3(int(word & 255u), int((word >> 8) & 255u), int((word >> 16) & 255u));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* pixels [[buffer(0)]], device uint* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    int i = int(id.x) + params.c.w;
    int row = params.size_.z / 4;
    if (i >= row * params.size_.y) {
        return;
    }
    int y = min(i / row, params.size_.y - 1);
    uint word = uint(0);
    for (int k = 0, k_end1 = 4; k < k_end1; k++) {
        int x = min((i % row) * 4 + k, params.size_.x - 1);
        int l = ((by(rgb(pixels[y * params.size_.x + x]), params.a) + 8192) >> 14) + params.a.w;
        word = word | (uint(clamp(l, 0, 255)) << uint(8 * k));
    }
    out[i] = word;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* pixels [[buffer(0)]], device uint* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    int i = int(id.x) + params.c.w;
    int row = params.size_.w / 4;
    if (i >= row * ((params.size_.y + 1) / 2)) {
        return;
    }
    int y = i / row;
    uint word = uint(0);
    for (int block = 0, block_end1 = 2; block < block_end1; block++) {
        int u = 32768;
        int v = 32768;
        for (int k = 0, k_end2 = 4; k < k_end2; k++) {
            int x = min(((i % row) * 2 + block) * 2 + (k & 1), params.size_.x - 1);
            int3 pixel = rgb(pixels[min(y * 2 + (k >> 1), params.size_.y - 1) * params.size_.x + x]);
            u += by(pixel, params.b);
            v += by(pixel, params.c);
        }
        uint pair = uint(clamp((u >> 16) + 128, 0, 255)) | (uint(clamp((v >> 16) + 128, 0, 255)) << 8);
        word = word | (pair << uint(16 * block));
    }
    out[i] = word;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* pixels [[buffer(0)]], device uint* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    int i = int(id.x) + params.c.x;
    int width = (params.size_.x + 1) / 2;
    if (i >= width * ((params.size_.y + 1) / 2)) {
        return;
    }
    int x = (i % width) * 2;
    int y = i / width * 2;
    int right = min(x + 1, params.size_.x - 1);
    int below = min(y + 1, params.size_.y - 1);
    uint a = pixels[y * params.size_.x + x];
    uint b = pixels[y * params.size_.x + right];
    uint c = pixels[below * params.size_.x + x];
    uint d = pixels[below * params.size_.x + right];
    uint word = uint(0);
    for (int k = 0, k_end1 = 4; k < k_end1; k++) {
        uint s = uint(8 * k);
        uint sum = ((((a >> s) & 255u) + ((b >> s) & 255u)) + ((c >> s) & 255u)) + ((d >> s) & 255u);
        word = word | (((sum + 2u) >> 2) << s);
    }
    out[i] = word;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    ivec4 size;
    ivec4 a;
    ivec4 b;
    ivec4 c;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_brightness[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_colours[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(int bytes_buf0_(int k_3) {
    uint _e5 = b_brightness[(k_3 >> 2u)];
    return int(((_e5 >> uint((uint((k_3 & 3)) * 8u))) & 255u));
}

)"),
NEMI_COMPUTE_GLSL(R"(int bytes_buf1_(int k_4) {
    uint _e5 = b_colours[(k_4 >> 2u)];
    return int(((_e5 >> uint((uint((k_4 & 3)) * 8u))) & 255u));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    int at_u = 0;
    int at_v = 0;
    Params params = b_params;
    int i = (int(id.x) + params.c.x);
    int width = params.size.x;
    if ((i >= (width * params.size.y))) {
        return;
    }
    int x = (i - width * (i / width));
    int y = (i / width);
    int row = ((y / 2) * params.size.w);
    at_u = (row + ((x / 2) * 2));
    int _e27 = at_u;
    at_v = (_e27 + 1);
    if ((params.a.x != 0)) {
        at_u = (row + (x / 2));
        int _e38 = at_u;
        at_v = (_e38 + params.a.y);
    }
    int _e42 = at_u;
    int _e43 = bytes_buf1_(_e42);
    int u_1 = (_e43 - 128);
    int _e46 = at_v;
    int _e47 = bytes_buf1_(_e46);
    int v_1 = (_e47 - 128);
    int _e54 = bytes_buf0_(((y * params.size.z) + x));
    int l = (((_e54 - params.a.z) * params.a.w) + 8192);
    int r = min(max(((l + (params.b.x * v_1)) >> 14u), 0), 255);
    int g = min(max((((l - (params.b.y * u_1)) - (params.b.z * v_1)) >> 14u), 0), 255);
    int b_1 = min(max(((l + (params.b.w * u_1)) >> 14u), 0), 255);
    b_out[i] = (((uint(r) | (uint(g) << 8u)) | (uint(b_1) << 16u)) | 4278190080u);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    ivec4 size;
    ivec4 a;
    ivec4 b;
    ivec4 c;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_pixels[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(int by(ivec3 a, ivec4 b) {
    return (((a.x * b.x) + (a.y * b.y)) + (a.z * b.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 rgb(uint word_3) {
    return ivec3(int((word_3 & 255u)), int(((word_3 >> 8u) & 255u)), int(((word_3 >> 16u) & 255u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint word = 0u;
    int k = 0;
    Params params = b_params;
    int i = (int(id_1.x) + params.c.w);
    int row = (params.size.z / 4);
    if ((i >= (row * params.size.y))) {
        return;
    }
    int y = min((i / row), (params.size.y - 1));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e69 = k;
            k = (_e69 + 1);
        }
        loop_init = false;
        int _e27 = k;
        if ((_e27 < 4)) {
        } else {
            break;
        }
        {
            int _e32 = k;
            int x = min((((i - row * (i / row)) * 4) + _e32), (params.size.x - 1));
            uint _e45 = b_pixels[((y * params.size.x) + x)];
            ivec3 _e46 = rgb(_e45);
            int _e48 = by(_e46, params.a);
            int l = (((_e48 + 8192) >> 14u) + params.a.w);
            uint _e56 = word;
            int _e61 = k;
            word = (_e56 | (uint(min(max(l, 0), 255)) << uint(uint((8 * _e61)))));
        }
    }
    uint _e73 = word;
    b_out[i] = _e73;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    uint word_1 = 0u;
    int block = 0;
    int u = 0;
    int v = 0;
    int k_1 = 0;
    Params params = b_params;
    int i = (int(id_2.x) + params.c.w);
    int row = (params.size.w / 4);
    if ((i >= (row * ((params.size.y + 1) / 2)))) {
        return;
    }
    int y = (i / row);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e113 = block;
            block = (_e113 + 1);
        }
        loop_init = false;
        int _e26 = block;
        if ((_e26 < 2)) {
        } else {
            break;
        }
        {
            u = 32768;
            v = 32768;
            k_1 = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e81 = k_1;
                    k_1 = (_e81 + 1);
                }
                loop_init_1 = false;
                int _e35 = k_1;
                if ((_e35 < 4)) {
                } else {
                    break;
                }
                {
                    int _e40 = block;
                    int _e44 = k_1;
                    int x = min((((((i - row * (i / row)) * 2) + _e40) * 2) + (_e44 & 1)), (params.size.x - 1));
                    int _e56 = k_1;
                    uint _e70 = b_pixels[((min(((y * 2) + (_e56 >> 1u)), (params.size.y - 1)) * params.size.x) + x)];
                    ivec3 _e71 = rgb(_e70);
                    int _e72 = u;
                    int _e74 = by(_e71, params.b);
                    u = (_e72 + _e74);
                    int _e76 = v;
                    int _e78 = by(_e71, params.c);
                    v = (_e76 + _e78);
                }
            }
            int _e83 = u;
            int _e92 = v;
            uint pair = (uint(min(max(((_e83 >> 16u) + 128), 0), 255)) | (uint(min(max(((_e92 >> 16u) + 128), 0), 255)) << 8u));
            uint _e104 = word_1;
            int _e105 = block;
            word_1 = (_e104 | (pair << uint(uint((16 * _e105)))));
        }
    }
    uint _e117 = word_1;
    b_out[i] = _e117;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    uint word_2 = 0u;
    int k_2 = 0;
    Params params = b_params;
    int i = (int(id_3.x) + params.c.x);
    int width = ((params.size.x + 1) / 2);
    if ((i >= (width * ((params.size.y + 1) / 2)))) {
        return;
    }
    int x = ((i - width * (i / width)) * 2);
    int y = ((i / width) * 2);
    int right = min((x + 1), (params.size.x - 1));
    int below = min((y + 1), (params.size.y - 1));
    uint a_1 = b_pixels[((y * params.size.x) + x)];
    uint b_1 = b_pixels[((y * params.size.x) + right)];
    uint c = b_pixels[((below * params.size.x) + x)];
    uint d = b_pixels[((below * params.size.x) + right)];
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e109 = k_2;
            k_2 = (_e109 + 1);
        }
        loop_init = false;
        int _e75 = k_2;
        if ((_e75 < 4)) {
        } else {
            break;
        }
        {
            int _e77 = k_2;
            uint s = uint((8 * _e77));
            uint sum = (((((a_1 >> uint(s)) & 255u) + ((b_1 >> uint(s)) & 255u)) + ((c >> uint(s)) & 255u)) + ((d >> uint(s)) & 255u));
            uint _e100 = word_2;
            word_2 = (_e100 | (((sum + 2u) >> 2u) << uint(s)));
        }
    }
    uint _e113 = word_2;
    b_out[i] = _e113;
    return;
}

)")};

inline Kernel toRgba() {
    return {joined(kMetal, {0, 1, 2, 3, 4}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7}), 3};
}

inline Kernel toBrightness() {
    return {joined(kMetal, {0, 1, 5, 6, 7}),
            joined(kGlsl, {0, 8, 9, 4, 10, 11, 12}), 2};
}

inline Kernel toColours() {
    return {joined(kMetal, {0, 1, 6, 5, 8}),
            joined(kGlsl, {0, 8, 9, 4, 10, 11, 13}), 2};
}

inline Kernel halve() {
    return {joined(kMetal, {0, 1, 9}),
            joined(kGlsl, {0, 8, 9, 4, 14}), 2};
}

} // namespace nemi::compute::video_colors
