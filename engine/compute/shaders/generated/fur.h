// Made by tools/fledge/shaders.py from fur.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::fur {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 tile;
    float4 style;
    float4 depth;
};

)"),
NEMI_MSL_SOURCE(R"(struct Coat {
    float2 at;
    float hidden;
    float2 bend;
    float shade;
    float tufts;
    float fine;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint mixed(uint a) {
    uint x = a;
    x = (x ^ (x >> 16)) * 2146121005u;
    x = (x ^ (x >> 15)) * 2221713035u;
    return x ^ (x >> 16);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float value(int i, int j, uint columns, uint rows, uint seed) {
    uint key = ((uint(j + int(rows)) % rows) * columns) + (uint(i + int(columns)) % columns);
    return float(mixed(key ^ seed) >> 8) / 8388608.0f - 1.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float noise(float2 at, uint columns, uint rows, uint seed) {
    float2 p = float2(at.x * float(columns), at.y * float(rows));
    int i = int(floor(p.x));
    int j = int(floor(p.y));
    float2 f = p - float2(float(i), float(j));
    float x = f.x * (f.x * (3.0f - 2.0f * f.x));
    float y = f.y * (f.y * (3.0f - 2.0f * f.y));
    float low = (1.0f - x) * value(i, j, columns, rows, seed) + x * value(i + 1, j, columns, rows, seed);
    float high = (1.0f - x) * value(i, j + 1, columns, rows, seed) + x * value(i + 1, j + 1, columns, rows, seed);
    return (1.0f - y) * low + y * high;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float hidden_by(float2 at, float2 step_, float height, uint seed) {
    float near = noise(at + step_, uint(22), uint(6), seed) - height;
    float far = noise(at + step_ * 3.0f, uint(22), uint(6), seed) - height;
    float slope = max(0.0f, max(3.6f * near, 1.2f * far));
    return slope * slope / (1.0f + slope * slope);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Coat coat(Params params, float2 place, float2 at) {
    uint seed = params.tile.w;
    float kind = params.style.w;
    float drift = noise(at, uint(5), uint(4), seed + 7u) + 0.28f * noise(at, uint(14), uint(9), seed + 12u);
    float bend = 0.024f * drift;
    if (kind == 3.0f) {
        bend = 0.058f * drift;
    }
    float2 moved = float2(at.x + bend, at.y);
    float tuft = noise(moved, uint(22), uint(6), seed + 23u);
    float strength = params.depth.x * params.style.x;
    float hidden = 0.0f;
    float2 lean = float2(0.0f);
    if (strength > 0.0f) {
        float west = hidden_by(moved, float2(-0.014f, 0.0f), tuft, seed + 23u);
        float east = hidden_by(moved, float2(0.014f, 0.0f), tuft, seed + 23u);
        float south = hidden_by(moved, float2(0.0f, -0.038f), tuft, seed + 23u);
        float north = hidden_by(moved, float2(0.0f, 0.038f), tuft, seed + 23u);
        hidden = strength * (0.34f * (west + east) + 0.16f * (south + north));
        lean = float2(strength * (west - east), 0.55f * strength * (south - north));
    }
    float strands = noise(float2(moved.x + 0.005f * tuft, at.y), uint(73), uint(11), seed + 47u);
    float tufts = 0.56f * tuft + 0.44f * strands;
    float fine = noise(float2(moved.x + 0.004f * strands, at.y), uint(196), uint(19), seed + 92u);
    float shade = 1.0f;
    if (kind == 2.0f) {
        float spot = noise(float2(at.x + 0.4f * bend, at.y), uint(7), uint(5), seed + 61u) + 0.21f * tufts + 0.13f * fine;
        shade = 0.028f + 0.972f * clamp(0.85f - 3.2f * spot, 0.0f, 1.0f);
    }
    return Coat{float2((moved.x + 0.0045f * tuft) * float(params.tile.y), place.y + 0.55f * strands), hidden, lean, shade, tufts, fine};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float byte(uint h, uint shift) {
    return float((h >> shift) & 255u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 hairs(Params params, float2 at) {
    uint columns = params.tile.y;
    uint rows = params.tile.z;
    bool long_ = params.style.w > 0.0f;
    int ix = int(floor(at.x));
    int iy = int(floor(at.y));
    float4 sum = float4(0.0f);
    for (int j = (iy - 1), j_end1 = (iy + 2); j < j_end1; j++) {
        uint row = uint(j + 2 * int(rows)) % rows;
        for (int i = (ix - 1), i_end2 = (ix + 2); i < i_end2; i++) {
            uint column = uint(i + 2 * int(columns)) % columns;
            for (int lane = 0, lane_end3 = 3; lane < lane_end3; lane++) {
                uint h = mixed(params.tile.w ^ ((((row * columns) + column) * 3u) + uint(lane)));
                float shorter = 1.25f + 0.5f * float(h >> 24) / 255.0f;
                float spread = 0.52f;
                float thick = 0.16f + 0.14f * params.style.x;
                if (long_) {
                    shorter = 0.9f + 0.54f * float(h >> 24) / 255.0f;
                    spread = 1.34f;
                    thick = 0.13f + 0.13f * params.style.x;
                }
                float v = (at.y - float(j) - 0.1f - 0.8f * float(h & 255u) / 255.0f) * shorter;
                if (abs(v) >= 1.0f) {
                    continue;
                }
                float lean = params.style.y * 0.45f + (byte(h, uint(16)) / 255.0f - 0.5f) * spread;
                float curve = 0.0f;
                if (long_) {
                    curve = 0.24f * float(lane - 1) * (1.0f - v * v);
                }
                float u = at.x - float(i) - 0.1f - 0.8f * byte(h, uint(8)) / 255.0f - lean * v - curve;
                float width = thick * (1.0f - v * v);
                if (abs(u) >= width) {
                    continue;
                }
                float r = u / width;
                float w = (1.0f - r * r) * (1.0f - v * v) * params.style.x * 3.0f;
                float color = clamp(0.75f + 0.22f * v + params.style.z * (float(h >> 24) / 255.0f - 0.5f) * 0.5f, 0.2f, 1.0f);
                if (long_) {
                    float shine = byte(h, uint(3)) / 255.0f;
                    color = 0.38f + 0.24f * v + params.style.z * (shine * shine - 0.33f);
                }
                sum = sum + float4(w, w * color, w * r, w * (v * 0.25f - r * lean));
            }
        }
    }
    return sum;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device float4* pixels [[buffer(0)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint size_ = params.tile.x;
    if (i >= (size_ * size_)) {
        return;
    }
    float2 count = float2(float(params.tile.y), float(params.tile.z));
    float4 mean = float4(0.0f);
    for (int k = 0, k_end4 = 4; k < k_end4; k++) {
        float2 part = float2(float(i % size_) + 0.25f + 0.5f * float(k & 1), float(i / size_) + 0.25f + 0.5f * float(k >> 1)) / float(size_);
        float2 place = part * count;
        Coat c = Coat{place, 0.0f, float2(0.0f), 1.0f, 0.0f, 0.0f};
        if (params.style.w > 0.0f) {
            c = coat(params, place, place / count);
        }
        float4 hair = hairs(params, c.at);
        float covered = 1.0f - exp(-hair.x);
        float factor = covered / max(hair.x, 1e-6f);
        float tone = 0.32f * (1.0f - covered) + hair.y * factor;
        if (params.style.w > 0.0f) {
            float color = 0.075f * (1.0f - covered) + hair.y * factor;
            float light = 0.66f + params.style.z * (0.5f * c.tufts + 0.25f * c.fine);
            tone = c.shade * (0.038f + 1.82f * max(0.02f, color) * light * light);
        }
        mean = mean + float4(clamp(tone, 0.0f, 1.0f) * (1.0f - c.hidden), covered, hair.z * factor + c.bend.x, hair.w * factor + c.bend.y) * 0.25f;
    }
    pixels[i] = mean;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 tile;
    vec4 style;
    vec4 depth;
};
struct Coat {
    vec2 at;
    float hidden;
    vec2 bend;
    float shade;
    float tufts;
    float fine;
};
layout(std430, binding = 0) buffer Block0 { vec4 b_pixels[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uint mixed(uint a) {
    uint x = 0u;
    x = a;
    uint _e2 = x;
    uint _e3 = x;
    x = ((_e2 ^ (_e3 >> 16u)) * 2146121005u);
    uint _e9 = x;
    uint _e10 = x;
    x = ((_e9 ^ (_e10 >> 15u)) * 2221713035u);
    uint _e16 = x;
    uint _e17 = x;
    return (_e16 ^ (_e17 >> 16u));
}

)"),
NEMI_COMPUTE_GLSL(R"(float value(int i, int j, uint columns, uint rows, uint seed) {
    uint _e7 = uint((j + int(rows)));
    uint _e12 = uint((i + int(columns)));
    uint key = (((_e7 - rows * (_e7 / rows)) * columns) + (_e12 - columns * (_e12 / columns)));
    uint _e16 = mixed((key ^ seed));
    return ((float((_e16 >> 8u)) / 8388608.0) - 1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(float noise(vec2 at, uint columns_1, uint rows_1, uint seed_1) {
    vec2 p = vec2((at.x * float(columns_1)), (at.y * float(rows_1)));
    int i_2 = int(floor(p.x));
    int j_2 = int(floor(p.y));
    vec2 f = (p - vec2(float(i_2), float(j_2)));
    float x_1 = (f.x * (f.x * (3.0 - (2.0 * f.x))));
    float y = (f.y * (f.y * (3.0 - (2.0 * f.y))));
    float _e41 = value(i_2, j_2, columns_1, rows_1, seed_1);
    float _e45 = value((i_2 + 1), j_2, columns_1, rows_1, seed_1);
    float low = (((1.0 - x_1) * _e41) + (x_1 * _e45));
    float _e52 = value(i_2, (j_2 + 1), columns_1, rows_1, seed_1);
    float _e58 = value((i_2 + 1), (j_2 + 1), columns_1, rows_1, seed_1);
    float high = (((1.0 - x_1) * _e52) + (x_1 * _e58));
    return (((1.0 - y) * low) + (y * high));
}

)"),
NEMI_COMPUTE_GLSL(R"(float hidden_by(vec2 at_1, vec2 step_, float height, uint seed_2) {
    float _e7 = noise((at_1 + step_), 22u, 6u, seed_2);
    float near = (_e7 - height);
    float _e14 = noise((at_1 + (step_ * 3.0)), 22u, 6u, seed_2);
    float far = (_e14 - height);
    float slope = max(0.0, max((3.6 * near), (1.2 * far)));
    return ((slope * slope) / (1.0 + (slope * slope)));
}

)"),
NEMI_COMPUTE_GLSL(R"(Coat coat(Params params, vec2 place, vec2 at_2) {
    float bend = 0.0;
    float hidden = 0.0;
    vec2 lean = vec2(0.0);
    float shade = 1.0;
    uint seed_3 = params.tile.w;
    float kind = params.style.w;
    float _e11 = noise(at_2, 5u, 4u, (seed_3 + 7u));
    float _e16 = noise(at_2, 14u, 9u, (seed_3 + 12u));
    float drift = (_e11 + (0.28 * _e16));
    bend = (0.024 * drift);
    if ((kind == 3.0)) {
        bend = (0.058 * drift);
    }
    float _e28 = bend;
    vec2 moved = vec2((at_2.x + _e28), at_2.y);
    float _e36 = noise(moved, 22u, 6u, (seed_3 + 23u));
    float strength = (params.depth.x * params.style.x);
    if ((strength > 0.0)) {
        float _e54 = hidden_by(moved, vec2(-0.014, 0.0), _e36, (seed_3 + 23u));
        float _e60 = hidden_by(moved, vec2(0.014, 0.0), _e36, (seed_3 + 23u));
        float _e66 = hidden_by(moved, vec2(0.0, -0.038), _e36, (seed_3 + 23u));
        float _e72 = hidden_by(moved, vec2(0.0, 0.038), _e36, (seed_3 + 23u));
        hidden = (strength * ((0.34 * (_e54 + _e60)) + (0.16 * (_e66 + _e72))));
        lean = vec2((strength * (_e54 - _e60)), ((0.55 * strength) * (_e66 - _e72)));
    }
    float _e98 = noise(vec2((moved.x + (0.005 * _e36)), at_2.y), 73u, 11u, (seed_3 + 47u));
    float tufts = ((0.56 * _e36) + (0.44 * _e98));
    float _e114 = noise(vec2((moved.x + (0.004 * _e98)), at_2.y), 196u, 19u, (seed_3 + 92u));
    if ((kind == 2.0)) {
        float _e120 = bend;
        float _e130 = noise(vec2((at_2.x + (0.4 * _e120)), at_2.y), 7u, 5u, (seed_3 + 61u));
        float spot = ((_e130 + (0.21 * tufts)) + (0.13 * _e114));
        shade = (0.028 + (0.972 * clamp((0.85 - (3.2 * spot)), 0.0, 1.0)));
    }
    float _e161 = hidden;
    vec2 _e162 = lean;
    float _e163 = shade;
    return Coat(vec2(((moved.x + (0.0045 * _e36)) * float(params.tile.y)), (place.y + (0.55 * _e98))), _e161, _e162, _e163, tufts, _e114);
}

)"),
NEMI_COMPUTE_GLSL(R"(float byte(uint h, uint shift) {
    return float(((h >> uint(shift)) & 255u));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 hairs(Params params_1, vec2 at_3) {
    vec4 sum = vec4(0.0);
    int j_1 = 0;
    int i_1 = 0;
    int lane = 0;
    float shorter = 0.0;
    float spread = 0.0;
    float thick = 0.0;
    float curve = 0.0;
    float color = 0.0;
    uint columns_2 = params_1.tile.y;
    uint rows_2 = params_1.tile.z;
    bool long_ = (params_1.style.w > 0.0);
    int ix = int(floor(at_3.x));
    int iy = int(floor(at_3.y));
    int j_end1_ = (iy + 2);
    j_1 = (iy - 1);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e233 = j_1;
            j_1 = (_e233 + 1);
        }
        loop_init = false;
        int _e24 = j_1;
        if ((_e24 < j_end1_)) {
        } else {
            break;
        }
        {
            int _e26 = j_1;
            uint _e31 = uint((_e26 + (2 * int(rows_2))));
            uint row = (_e31 - rows_2 * (_e31 / rows_2));
            int i_end2_ = (ix + 2);
            i_1 = (ix - 1);
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e230 = i_1;
                    i_1 = (_e230 + 1);
                }
                loop_init_1 = false;
                int _e38 = i_1;
                if ((_e38 < i_end2_)) {
                } else {
                    break;
                }
                {
                    int _e40 = i_1;
                    uint _e45 = uint((_e40 + (2 * int(columns_2))));
                    uint column = (_e45 - columns_2 * (_e45 / columns_2));
                    lane = 0;
                    bool loop_init_2 = true;
                    while(true) {
                        if (!loop_init_2) {
                            int _e227 = lane;
                            lane = (_e227 + 1);
                        }
                        loop_init_2 = false;
                        int _e50 = lane;
                        if ((_e50 < 3)) {
                        } else {
                            break;
                        }
                        {
                            int _e58 = lane;
                            uint _e62 = mixed((params_1.tile.w ^ ((((row * columns_2) + column) * 3u) + uint(_e58))));
                            shorter = (1.25 + ((0.5 * float((_e62 >> 24u))) / 255.0));
                            spread = 0.52;
                            thick = (0.16 + (0.14 * params_1.style.x));
                            if (long_) {
                                shorter = (0.9 + ((0.54 * float((_e62 >> 24u))) / 255.0));
                                spread = 1.34;
                                thick = (0.13 + (0.13 * params_1.style.x));
                            }
                            int _e99 = j_1;
                            float _e112 = shorter;
                            float v = ((((at_3.y - float(_e99)) - 0.1) - ((0.8 * float((_e62 & 255u))) / 255.0)) * _e112);
                            if ((abs(v) >= 1.0)) {
                                continue;
                            }
                            float _e122 = byte(_e62, 16u);
                            float _e127 = spread;
                            float lean_1 = ((params_1.style.y * 0.45) + (((_e122 / 255.0) - 0.5) * _e127));
                            curve = 0.0;
                            if (long_) {
                                int _e132 = lane;
                                curve = ((0.24 * float((_e132 - 1))) * (1.0 - (v * v)));
                            }
                            int _e143 = i_1;
                            float _e149 = byte(_e62, 8u);
                            float _e157 = curve;
                            float u = (((((at_3.x - float(_e143)) - 0.1) - ((0.8 * _e149) / 255.0)) - (lean_1 * v)) - _e157);
                            float _e159 = thick;
                            float width = (_e159 * (1.0 - (v * v)));
                            if ((abs(u) >= width)) {
                                continue;
                            }
                            float r = (u / width);
                            float w = ((((1.0 - (r * r)) * (1.0 - (v * v))) * params_1.style.x) * 3.0);
                            color = clamp(((0.75 + (0.22 * v)) + ((params_1.style.z * ((float((_e62 >> 24u)) / 255.0) - 0.5)) * 0.5)), 0.2, 1.0);
                            if (long_) {
                                float _e201 = byte(_e62, 3u);
                                float shine = (_e201 / 255.0);
                                color = ((0.38 + (0.24 * v)) + (params_1.style.z * ((shine * shine) - 0.33)));
                            }
                            vec4 _e215 = sum;
                            float _e216 = color;
                            sum = (_e215 + vec4(w, (w * _e216), (w * r), (w * ((v * 0.25) - (r * lean_1)))));
                        }
                    }
                }
            }
        }
    }
    vec4 _e235 = sum;
    return _e235;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec4 mean = vec4(0.0);
    int k = 0;
    Coat c = Coat(vec2(0.0), 0.0, vec2(0.0), 0.0, 0.0, 0.0);
    float tone = 0.0;
    Params params_2 = b_params;
    uint i_3 = id.x;
    uint size = params_2.tile.x;
    if ((i_3 >= (size * size))) {
        return;
    }
    vec2 count = vec2(float(params_2.tile.y), float(params_2.tile.z));
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e147 = k;
            k = (_e147 + 1);
        }
        loop_init_3 = false;
        int _e21 = k;
        if ((_e21 < 4)) {
        } else {
            break;
        }
        {
            int _e27 = k;
            int _e38 = k;
            vec2 part = (vec2(((float((i_3 - size * (i_3 / size))) + 0.25) + (0.5 * float((_e27 & 1)))), ((float((i_3 / size)) + 0.25) + (0.5 * float((_e38 >> 1u))))) / vec2(float(size)));
            vec2 place_1 = (part * count);
            c = Coat(place_1, 0.0, vec2(0.0), 1.0, 0.0, 0.0);
            if ((params_2.style.w > 0.0)) {
                Coat _e63 = coat(params_2, place_1, (place_1 / count));
                c = _e63;
            }
            vec2 _e65 = c.at;
            vec4 _e66 = hairs(params_2, _e65);
            float covered = (1.0 - exp(-(_e66.x)));
            float factor = (covered / max(_e66.x, 1e-6));
            tone = ((0.32 * (1.0 - covered)) + (_e66.y * factor));
            if ((params_2.style.w > 0.0)) {
                float color_1 = ((0.075 * (1.0 - covered)) + (_e66.y * factor));
                float _e98 = c.tufts;
                float _e102 = c.fine;
                float light = (0.66 + (params_2.style.z * ((0.5 * _e98) + (0.25 * _e102))));
                float _e110 = c.shade;
                tone = (_e110 * (0.038 + (((1.82 * max(0.02, color_1)) * light) * light)));
            }
            vec4 _e120 = mean;
            float _e121 = tone;
            float _e126 = c.hidden;
            float _e134 = c.bend.x;
            float _e140 = c.bend.y;
            mean = (_e120 + (vec4((clamp(_e121, 0.0, 1.0) * (1.0 - _e126)), covered, ((_e66.z * factor) + _e134), ((_e66.w * factor) + _e140)) * 0.25));
        }
    }
    vec4 _e151 = mean;
    b_pixels[i_3] = _e151;
    return;
}

)")};

inline Kernel undercoat() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}), 1};
}

} // namespace nemi::compute::fur
