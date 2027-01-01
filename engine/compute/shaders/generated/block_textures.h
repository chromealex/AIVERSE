// Made by tools/fledge/shaders.py from block_textures.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::block_textures {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 extra;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int channel(uint pixel_var, uint k) {
    return int((pixel_var >> (8u * k)) & 255u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 rgb(uint pixel_var) {
    return int3(channel(pixel_var, uint(0)), channel(pixel_var, uint(1)), channel(pixel_var, uint(2)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint to_565(int3 c) {
    return uint(((((c.x * 31 + 127) / 255) << 11) | (((c.y * 63 + 127) / 255) << 5)) | ((c.z * 31 + 127) / 255));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 from_565(uint a) {
    int r = int(a >> 11);
    int g = int((a >> 5) & 63u);
    int b = int(a & 31u);
    return int3((r << 3) | (r >> 2), (g << 2) | (g >> 4), (b << 3) | (b >> 2));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int far(int3 a, int3 b) {
    int3 d = a - b;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint pixel_buf0(const device uint* pixels, Params params, uint block, int k) {
    uint across = (params.info.x + 3u) / 4u;
    uint x = min(((block % across) * 4u) + uint(k & 3), params.info.x - 1u);
    uint y = min((block / across * 4u) + uint(k >> 2), params.info.y - 1u);
    return pixels[(y * params.info.x) + x];
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint2 channel_block_buf1(const device uint* pixels, Params params, uint block, uint k) {
    int low = 255;
    int high = 0;
    for (int i = 0, i_end1 = 16; i < i_end1; i++) {
        int v = channel(pixel_buf0(pixels, params, block, i), k);
        low = min(low, v);
        high = max(high, v);
    }
    uint a = uint(high) | (uint(low) << 8);
    uint b = uint(0);
    for (int i = 0, i_end2 = 16; i < i_end2; i++) {
        int v = channel(pixel_buf0(pixels, params, block, i), k);
        uint best = uint(0);
        int error = 256;
        for (int j = 0, j_end3 = 8; j < j_end3; j++) {
            int step_ = high;
            if (j == 1) {
                step_ = low;
            }
            if ((j > 1) && (high > low)) {
                step_ = ((8 - j) * high + (j - 1) * low) / 7;
            }
            if ((j > 5) && (high <= low)) {
                step_ = (j - 6) * 255;
            }
            if (abs(v - step_) < error) {
                error = abs(v - step_);
                best = uint(j);
            }
        }
        int bit = 16 + 3 * i;
        if (bit < 32) {
            a = a | (best << uint(bit));
            if (bit > 29) {
                b = b | (best >> uint(32 - bit));
            }
        } else {
            b = b | (best << uint(bit - 32));
        }
    }
    return uint2(a, b);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint2 color_block_buf2(const device uint* pixels, Params params, uint block) {
    int3 low = int3(255, 255, 255);
    int3 high = int3(0, 0, 0);
    for (int k = 0, k_end4 = 16; k < k_end4; k++) {
        int3 c = rgb(pixel_buf0(pixels, params, block, k));
        low = min(low, c);
        high = max(high, c);
    }
    uint from = to_565(high);
    uint to = to_565(low);
    uint a = max(from, to);
    uint b = min(from, to);
    if (a == b) {
        if (a < 65535u) {
            a = a + 1u;
        } else {
            b = b - 1u;
        }
    }
    int3 first = from_565(a);
    int3 last = from_565(b);
    int3 near_first = (first * 2 + last) / 3;
    int3 near_last = (first + last * 2) / 3;
    uint bits = uint(0);
    for (int k = 0, k_end5 = 16; k < k_end5; k++) {
        int3 c = rgb(pixel_buf0(pixels, params, block, k));
        int error = far(c, first);
        uint best = uint(0);
        if (far(c, last) < error) {
            error = far(c, last);
            best = 1u;
        }
        if (far(c, near_first) < error) {
            error = far(c, near_first);
            best = 2u;
        }
        if (far(c, near_last) < error) {
            best = 3u;
        }
        bits = bits | (best << uint(2 * k));
    }
    return uint2(a | (b << 16), bits);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* pixels [[buffer(0)]], device uint* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= ((params.info.x + 3u) / 4u * ((params.info.y + 3u) / 4u))) {
        return;
    }
    uint format = params.info.z;
    uint2 first = uint2(0u, 0u);
    if (format == 0u) {
        first = color_block_buf2(pixels, params, i);
    } else {
        first = channel_block_buf1(pixels, params, i, select(uint(0), uint(3), format == 1u));
    }
    if ((format == 0u) || (format == 2u)) {
        out[params.extra.x + (i * 2u)] = first.x;
        out[(params.extra.x + (i * 2u)) + 1u] = first.y;
        return;
    }
    uint2 second = uint2(0u, 0u);
    if (format == 1u) {
        second = color_block_buf2(pixels, params, i);
    } else {
        second = channel_block_buf1(pixels, params, i, uint(1));
    }
    out[params.extra.x + (i * 4u)] = first.x;
    out[(params.extra.x + (i * 4u)) + 1u] = first.y;
    out[(params.extra.x + (i * 4u)) + 2u] = second.x;
    out[(params.extra.x + (i * 4u)) + 3u] = second.y;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int channel(uint pixel, uint k) {
    return int((pixel >> (8u * k)) & 255u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 rgb(uint pixel) {
    return int3(channel(pixel, uint(0)), channel(pixel, uint(1)), channel(pixel, uint(2)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float to_light(float v) {
    if (v <= 0.04045f) {
        return v / 12.92f;
    }
    return powr((v + 0.055f) / 1.055f, 2.4f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float from_light(float v) {
    if (v <= 0.0031308f) {
        return v * 12.92f;
    }
    return 1.055f * powr(v, 1.0f / 2.4f) - 0.055f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint to_byte(float v) {
    return uint(floor(clamp(v, 0.0f, 1.0f) * 255.0f + 0.5f));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* pixels [[buffer(0)]], device uint* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint2 size_ = params.info.xy;
    uint2 next = params.info.zw;
    if (i >= (next.x * next.y)) {
        return;
    }
    uint2 at = uint2(i % next.x, i / next.x);
    uint2 from = at * size_ / next;
    uint2 to = (at + uint2(1u, 1u)) * size_ / next;
    float count = float((to.x - from.x) * (to.y - from.y));
    float alpha = 0.0f;
    float3 sum = float3(0.0f);
    for (int y = int(from.y), y_end1 = int(to.y); y < y_end1; y++) {
        for (int x = int(from.x), x_end2 = int(to.x); x < x_end2; x++) {
            uint p = pixels[(uint(y) * size_.x) + uint(x)];
            float a = float(p >> 24) / 255.0f;
            float3 v = float3(float3(rgb(p))) / 255.0f;
            alpha += a;
            if (params.extra.x == 1u) {
                sum = sum + float3(to_light(v.x), to_light(v.y), to_light(v.z)) * a;
            } else if (params.extra.x == 2u) {
                sum = sum + (v * 2.0f - float3(1.0f));
            } else {
                sum = sum + v;
            }
        }
    }
    float3 c = sum / count;
    if (params.extra.x == 2u) {
        float l = length(sum);
        c = float3(0.5f, 0.5f, 1.0f);
        if (l > 1e-6f) {
            c = sum * 0.5f / l + float3(0.5f);
        }
    } else if (params.extra.x == 1u) {
        float3 mean = sum / max(alpha, 1e-6f);
        c = float3(from_light(mean.x), from_light(mean.y), from_light(mean.z));
    }
    out[i] = ((to_byte(c.x) | (to_byte(c.y) << 8)) | (to_byte(c.z) << 16)) | (to_byte(alpha / count) << 24);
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
layout(std430, binding = 0) readonly buffer Block0 { uint b_pixels[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(int channel(uint pixel_var, uint k) {
    return int(((pixel_var >> uint((8u * k))) & 255u));
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 rgb(uint pixel_var_1) {
    int _e2 = channel(pixel_var_1, 0u);
    int _e4 = channel(pixel_var_1, 1u);
    int _e6 = channel(pixel_var_1, 2u);
    return ivec3(_e2, _e4, _e6);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint to_565_(ivec3 c_1) {
    return uint(((((((c_1.x * 31) + 127) / 255) << 11u) | ((((c_1.y * 63) + 127) / 255) << 5u)) | (((c_1.z * 31) + 127) / 255)));
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 from_565_(uint a) {
    int r = int((a >> 11u));
    int g = int(((a >> 5u) & 63u));
    int b_3 = int((a & 31u));
    return ivec3(((r << 3u) | (r >> 2u)), ((g << 2u) | (g >> 4u)), ((b_3 << 3u) | (b_3 >> 2u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(int far(ivec3 a_1, ivec3 b) {
    ivec3 d = (a_1 - b);
    return (((d.x * d.x) + (d.y * d.y)) + (d.z * d.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint pixel_buf0_(Params params, uint block, int k_1) {
    uint across = ((params.info.x + 3u) / 4u);
    uint x_1 = min((((block - across * (block / across)) * 4u) + uint((k_1 & 3))), (params.info.x - 1u));
    uint y_1 = min((((block / across) * 4u) + uint((k_1 >> 2u))), (params.info.y - 1u));
    uint _e39 = b_pixels[((y_1 * params.info.x) + x_1)];
    return _e39;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 channel_block_buf1_(Params params_1, uint block_1, uint k_2) {
    int low = 255;
    int high = 0;
    int i = 0;
    uint a_2 = 0u;
    uint b_1 = 0u;
    int i_1 = 0;
    uint best = 0u;
    int error = 0;
    int j = 0;
    int step_ = 0;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e20 = i;
            i = (_e20 + 1);
        }
        loop_init = false;
        int _e10 = i;
        if ((_e10 < 16)) {
        } else {
            break;
        }
        {
            int _e12 = i;
            uint _e13 = pixel_buf0_(params_1, block_1, _e12);
            int _e14 = channel(_e13, k_2);
            int _e15 = low;
            low = min(_e15, _e14);
            int _e17 = high;
            high = max(_e17, _e14);
        }
    }
    int _e22 = high;
    int _e24 = low;
    a_2 = (uint(_e22) | (uint(_e24) << 8u));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e132 = i_1;
            i_1 = (_e132 + 1);
        }
        loop_init_1 = false;
        int _e35 = i_1;
        if ((_e35 < 16)) {
        } else {
            break;
        }
        {
            int _e37 = i_1;
            uint _e38 = pixel_buf0_(params_1, block_1, _e37);
            int _e39 = channel(_e38, k_2);
            best = 0u;
            error = 256;
            j = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e98 = j;
                    j = (_e98 + 1);
                }
                loop_init_2 = false;
                int _e47 = j;
                if ((_e47 < 8)) {
                } else {
                    break;
                }
                {
                    int _e49 = high;
                    step_ = _e49;
                    int _e51 = j;
                    if ((_e51 == 1)) {
                        int _e54 = low;
                        step_ = _e54;
                    }
                    int _e55 = j;
                    int _e58 = high;
                    int _e59 = low;
                    if (((_e55 > 1) && (_e58 > _e59))) {
                        int _e62 = j;
                        int _e65 = high;
                        int _e67 = j;
                        int _e70 = low;
                        step_ = ((((8 - _e62) * _e65) + ((_e67 - 1) * _e70)) / 7);
                    }
                    int _e75 = j;
                    int _e78 = high;
                    int _e79 = low;
                    if (((_e75 > 5) && (_e78 <= _e79))) {
                        int _e82 = j;
                        step_ = ((_e82 - 6) * 255);
                    }
                    int _e87 = step_;
                    int _e90 = error;
                    if ((abs((_e39 - _e87)) < _e90)) {
                        int _e92 = step_;
                        error = abs((_e39 - _e92));
                        int _e95 = j;
                        best = uint(_e95);
                    }
                }
            }
            int _e100 = i_1;
            int bit = (16 + (3 * _e100));
            if ((bit < 32)) {
                uint _e107 = a_2;
                uint _e108 = best;
                a_2 = (_e107 | (_e108 << uint(uint(bit))));
                if ((bit > 29)) {
                    uint _e115 = b_1;
                    uint _e116 = best;
                    b_1 = (_e115 | (_e116 >> uint(uint((32 - bit)))));
                }
            } else {
                uint _e123 = b_1;
                uint _e124 = best;
                b_1 = (_e123 | (_e124 << uint(uint((bit - 32)))));
            }
        }
    }
    uint _e134 = a_2;
    uint _e135 = b_1;
    return uvec2(_e134, _e135);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 color_block_buf2_(Params params_2, uint block_2) {
    ivec3 low_1 = ivec3(255, 255, 255);
    ivec3 high_1 = ivec3(0, 0, 0);
    int k_3 = 0;
    uint a_3 = 0u;
    uint b_2 = 0u;
    uint bits = 0u;
    int k_4 = 0;
    int error_1 = 0;
    uint best_1 = 0u;
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e25 = k_3;
            k_3 = (_e25 + 1);
        }
        loop_init_3 = false;
        int _e15 = k_3;
        if ((_e15 < 16)) {
        } else {
            break;
        }
        {
            int _e17 = k_3;
            uint _e18 = pixel_buf0_(params_2, block_2, _e17);
            ivec3 _e19 = rgb(_e18);
            ivec3 _e20 = low_1;
            low_1 = min(_e20, _e19);
            ivec3 _e22 = high_1;
            high_1 = max(_e22, _e19);
        }
    }
    ivec3 _e27 = high_1;
    uint _e28 = to_565_(_e27);
    ivec3 _e29 = low_1;
    uint _e30 = to_565_(_e29);
    a_3 = max(_e28, _e30);
    b_2 = min(_e28, _e30);
    uint _e35 = a_3;
    uint _e36 = b_2;
    if ((_e35 == _e36)) {
        uint _e38 = a_3;
        if ((_e38 < 65535u)) {
            uint _e41 = a_3;
            a_3 = (_e41 + 1u);
        } else {
            uint _e44 = b_2;
            b_2 = (_e44 - 1u);
        }
    }
    uint _e47 = a_3;
    ivec3 _e48 = from_565_(_e47);
    uint _e49 = b_2;
    ivec3 _e50 = from_565_(_e49);
    ivec3 near_first = (((_e48 * 2) + _e50) / ivec3(3));
    ivec3 near_last = ((_e48 + (_e50 * 2)) / ivec3(3));
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e101 = k_4;
            k_4 = (_e101 + 1);
        }
        loop_init_4 = false;
        int _e68 = k_4;
        if ((_e68 < 16)) {
        } else {
            break;
        }
        {
            int _e70 = k_4;
            uint _e71 = pixel_buf0_(params_2, block_2, _e70);
            ivec3 _e72 = rgb(_e71);
            int _e73 = far(_e72, _e48);
            error_1 = _e73;
            best_1 = 0u;
            int _e77 = far(_e72, _e50);
            int _e78 = error_1;
            if ((_e77 < _e78)) {
                int _e80 = far(_e72, _e50);
                error_1 = _e80;
                best_1 = 1u;
            }
            int _e82 = far(_e72, near_first);
            int _e83 = error_1;
            if ((_e82 < _e83)) {
                int _e85 = far(_e72, near_first);
                error_1 = _e85;
                best_1 = 2u;
            }
            int _e87 = far(_e72, near_last);
            int _e88 = error_1;
            if ((_e87 < _e88)) {
                best_1 = 3u;
            }
            uint _e91 = bits;
            uint _e92 = best_1;
            int _e93 = k_4;
            bits = (_e91 | (_e92 << uint(uint((2 * _e93)))));
        }
    }
    uint _e103 = a_3;
    uint _e104 = b_2;
    uint _e108 = bits;
    return uvec2((_e103 | (_e104 << 16u)), _e108);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uvec2 first = uvec2(0u, 0u);
    uvec2 second = uvec2(0u, 0u);
    Params params_3 = b_params;
    uint i_2 = id.x;
    if ((i_2 >= (((params_3.info.x + 3u) / 4u) * ((params_3.info.y + 3u) / 4u)))) {
        return;
    }
    uint format = params_3.info.z;
    if ((format == 0u)) {
        uvec2 _e26 = color_block_buf2_(params_3, i_2);
        first = _e26;
    } else {
        uvec2 _e32 = channel_block_buf1_(params_3, i_2, ((format == 1u) ? 3u : 0u));
        first = _e32;
    }
    if (((format == 0u) || (format == 2u))) {
        uint _e46 = first.x;
        b_out[(params_3.extra.x + (i_2 * 2u))] = _e46;
        uint _e57 = first.y;
        b_out[((params_3.extra.x + (i_2 * 2u)) + 1u)] = _e57;
        return;
    }
    if ((format == 1u)) {
        uvec2 _e64 = color_block_buf2_(params_3, i_2);
        second = _e64;
    } else {
        uvec2 _e66 = channel_block_buf1_(params_3, i_2, 1u);
        second = _e66;
    }
    uint _e75 = first.x;
    b_out[(params_3.extra.x + (i_2 * 4u))] = _e75;
    uint _e86 = first.y;
    b_out[((params_3.extra.x + (i_2 * 4u)) + 1u)] = _e86;
    uint _e97 = second.x;
    b_out[((params_3.extra.x + (i_2 * 4u)) + 2u)] = _e97;
    uint _e108 = second.y;
    b_out[((params_3.extra.x + (i_2 * 4u)) + 3u)] = _e108;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(float to_light(float v) {
    if ((v <= 0.04045)) {
        return (v / 12.92);
    }
    return pow(((v + 0.055) / 1.055), 2.4);
}

)"),
NEMI_COMPUTE_GLSL(R"(float from_light(float v_1) {
    if ((v_1 <= 0.0031308)) {
        return (v_1 * 12.92);
    }
    return ((1.055 * pow(v_1, 0.41666666)) - 0.055);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint to_byte(float v_2) {
    return uint(floor(((clamp(v_2, 0.0, 1.0) * 255.0) + 0.5)));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    float alpha = 0.0;
    vec3 sum = vec3(0.0);
    int y = 0;
    int x = 0;
    vec3 c = vec3(0.0);
    Params params_3 = b_params;
    uint i_2 = id_1.x;
    uvec2 size = params_3.info.xy;
    uvec2 next = params_3.info.zw;
    if ((i_2 >= (next.x * next.y))) {
        return;
    }
    uint _e12 = next.x;
    uvec2 at = uvec2((i_2 - _e12 * (i_2 / _e12)), (i_2 / next.x));
    uvec2 from = ((at * size) / next);
    uvec2 to = (((at + uvec2(1u, 1u)) * size) / next);
    float count = float(((to.x - from.x) * (to.y - from.y)));
    int y_end6_ = int(to.y);
    y = int(from.y);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e106 = y;
            y = (_e106 + 1);
        }
        loop_init = false;
        int _e43 = y;
        if ((_e43 < y_end6_)) {
        } else {
            break;
        }
        {
            int x_end7_ = int(to.x);
            x = int(from.x);
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e103 = x;
                    x = (_e103 + 1);
                }
                loop_init_1 = false;
                int _e50 = x;
                if ((_e50 < x_end7_)) {
                } else {
                    break;
                }
                {
                    int _e53 = y;
                    int _e57 = x;
                    uint p = b_pixels[((uint(_e53) * size.x) + uint(_e57))];
                    float a_4 = (float((p >> 24u)) / 255.0);
                    ivec3 _e67 = rgb(p);
                    vec3 v_3 = (vec3(vec3(_e67)) / vec3(255.0));
                    float _e73 = alpha;
                    alpha = (_e73 + a_4);
                    if ((params_3.extra.x == 1u)) {
                        vec3 _e79 = sum;
                        float _e81 = to_light(v_3.x);
                        float _e83 = to_light(v_3.y);
                        float _e85 = to_light(v_3.z);
                        sum = (_e79 + (vec3(_e81, _e83, _e85) * a_4));
                    } else {
                        if ((params_3.extra.x == 2u)) {
                            vec3 _e93 = sum;
                            sum = (_e93 + ((v_3 * 2.0) - vec3(1.0)));
                        } else {
                            vec3 _e100 = sum;
                            sum = (_e100 + v_3);
                        }
                    }
                }
            }
        }
    }
    vec3 _e108 = sum;
    c = (_e108 / vec3(count));
    if ((params_3.extra.x == 2u)) {
        vec3 _e116 = sum;
        float l = length(_e116);
        c = vec3(0.5, 0.5, 1.0);
        if ((l > 1e-6)) {
            vec3 _e124 = sum;
            c = (((_e124 * 0.5) / vec3(l)) + vec3(0.5));
        }
    } else {
        if ((params_3.extra.x == 1u)) {
            vec3 _e136 = sum;
            float _e137 = alpha;
            vec3 mean = (_e136 / vec3(max(_e137, 1e-6)));
            float _e143 = from_light(mean.x);
            float _e145 = from_light(mean.y);
            float _e147 = from_light(mean.z);
            c = vec3(_e143, _e145, _e147);
        }
    }
    float _e152 = c.x;
    uint _e153 = to_byte(_e152);
    float _e155 = c.y;
    uint _e156 = to_byte(_e155);
    float _e161 = c.z;
    uint _e162 = to_byte(_e161);
    float _e166 = alpha;
    uint _e168 = to_byte((_e166 / count));
    b_out[i_2] = (((_e153 | (_e156 << 8u)) | (_e162 << 16u)) | (_e168 << 24u));
    return;
}

)")};

inline Kernel packBlocks() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}), 2};
}

inline Kernel halve() {
    return {joined(kMetal, {0, 1, 11, 12, 13, 14, 15, 16}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 13, 14, 15, 16}), 2};
}

} // namespace nemi::compute::block_textures
