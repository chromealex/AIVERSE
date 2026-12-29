// Made by tools/fledge/shaders.py from terrain_brush.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::terrain_brush {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    int4 rect;
    float4 brush;
    float4 shape;
    uint4 stamp;
    float4 cell;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float distance_to(Params params, int x, int z) {
    float dx = float(x) - params.brush.x;
    float dz = float(z) - params.brush.y;
    return sqrt(dx * dx + dz * dz);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float fall(float d, float radius, float hardness) {
    float t = clamp((1.0f - d / radius) / max(1.0f - hardness, 0.01f), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device int* grid [[buffer(0)]], device float* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    if (id.x != 0u) {
        return;
    }
    float sum = 0.0f;
    float weights = 0.0f;
    for (int z = params.rect.y, z_end1 = (params.rect.w + 1); z < z_end1; z++) {
        for (int x = params.rect.x, x_end2 = (params.rect.z + 1); x < x_end2; x++) {
            float d = distance_to(params, x, z);
            if (d > params.brush.z) {
                continue;
            }
            float w = fall(d, params.brush.z, params.shape.x);
            sum = sum + float(grid[z * int(params.info.y) + x]) / 16.0f * w;
            weights = weights + w;
        }
    }
    float mean = 0.0f;
    if (weights > 0.0f) {
        mean = sum / weights;
    }
    out[0] = mean;
}

)"),
NEMI_MSL_SOURCE(R"(struct Place {
    int x;
    int z;
    uint at;
    bool on;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Place place(Params params, uint i) {
    int width = params.rect.z - params.rect.x + 1;
    int height_var = params.rect.w - params.rect.y + 1;
    if (((width <= 0) || (height_var <= 0)) || (int(i) >= width * height_var)) {
        return Place{0, 0, uint(0), false};
    }
    int x = params.rect.x + (int(i) % width);
    int z = params.rect.y + int(i) / width;
    return Place{x, z, uint(z * int(params.info.y) + x), true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float value(int x, int y, uint seed) {
    uint h = ((uint(x) * 374761393u) + (uint(y) * 668265263u)) + (seed * 2246822519u);
    h = (h ^ (h >> 13)) * 1274126177u;
    return float((h ^ (h >> 16)) & 65535u) * (2.0f / 65535.0f) - 1.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float noise(float2 p, uint seed) {
    int xi = int(floor(p.x));
    int yi = int(floor(p.y));
    float fx = p.x - float(xi);
    float fy = p.y - float(yi);
    fx = fx * fx * (3.0f - 2.0f * fx);
    fy = fy * fy * (3.0f - 2.0f * fy);
    float a = value(xi, yi, seed);
    float b = value(xi, yi + 1, seed);
    float low = a + (value(xi + 1, yi, seed) - a) * fx;
    float high = b + (value(xi + 1, yi + 1, seed) - b) * fx;
    return low + (high - low) * fy;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int quantized(float h) {
    float v = clamp(h * 16.0f, -32768.0f, 32767.0f);
    int q = int(floor(v + 0.5f));
    if (v < 0.0f) {
        q = -int(floor((-v) + 0.5f));
    }
    return clamp(q, -32768, 32767);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float height_buf0(const device int* grid, Params params, int x, int z) {
    int width = int(params.info.y);
    return float(grid[clamp(z, 0, int(params.info.z) - 1) * width + clamp(x, 0, width - 1)]) / 16.0f;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device int* grid [[buffer(0)]], device int* out [[buffer(1)]], const device float* stamp [[buffer(2)]], const device float* mean [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    Place p = place(params, id.x);
    if (!p.on) {
        return;
    }
    int old = grid[p.at];
    float radius = params.brush.z;
    float strength = params.brush.w;
    float d = distance_to(params, p.x, p.z);
    if (d > radius) {
        out[p.at] = old;
        return;
    }
    float f = fall(d, radius, params.shape.x);
    float part = clamp(strength, 0.0f, 1.0f);
    float h = float(old) / 16.0f;
    float x = float(p.x) * params.cell.x;
    float z = float(p.z) * params.cell.x;
    uint what = params.info.x;
    uint seed = params.info.w;
    int2 low = params.rect.xy;
    int2 high = params.rect.zw;
    if (what == 0u) {
        h = h + strength * f;
    } else if (what == 1u) {
        h = h - strength * f;
    } else if (what == 5u) {
        h = h + (strength - h) * f;
    } else if (what == 3u) {
        h = h + (mean[0] - h) * f * part;
    } else if (what == 4u) {
        float fine = params.shape.y;
        float n = noise(float2(x * fine, z * fine), seed) * 0.6f + noise(float2(x * fine * 3.1f, z * fine * 3.1f), seed + 5u) * 0.3f + (1.0f - abs(noise(float2(x * fine * 7.3f, z * fine * 7.3f), seed + 9u))) * 0.1f;
        h = h + strength * f * n;
    } else if (what == 2u) {
        float sum = 0.0f;
        for (int b = (-1), b_end1 = 2; b < b_end1; b++) {
            for (int a = (-1), a_end2 = 2; a < a_end2; a++) {
                sum = sum + height_buf0(grid, params, clamp(p.x + a, low.x - 1, high.x + 1), clamp(p.z + b, low.y - 1, high.y + 1));
            }
        }
        h = h + (sum / 9.0f - h) * f * part;
    } else if (what == 6u) {
        float steep = 0.6f * params.cell.x;
        float flow = 0.0f;
        for (int k = 0, k_end3 = 4; k < k_end3; k++) {
            int a = select(0, 1 - 2 * k, k < 2);
            int b = select(0, 5 - 2 * k, k >= 2);
            float there = height_buf0(grid, params, clamp(p.x + a, low.x - 2, high.x + 2), clamp(p.z + b, low.y - 2, high.y + 2));
            float down = h - there;
            if (down > steep) {
                flow = flow - (down - steep) * 0.25f;
            }
            float up = there - h;
            if (up > steep) {
                flow = flow + (up - steep) * 0.2f;
            }
        }
        flow = flow * (1.0f + 0.5f * noise(float2(x * 4.0f, z * 4.0f), seed + 17u));
        h = h + flow * f * part;
    } else if ((what == 7u) && (params.stamp.z != 0u)) {
        int width = int(params.stamp.x);
        int rows = int(params.stamp.y);
        float c = params.shape.z;
        float s = params.shape.w;
        float u = (float(p.x) - params.brush.x) / radius;
        float v = (float(p.z) - params.brush.y) / radius;
        float su = (c * u - s * v) * 0.5f + 0.5f;
        float sv = (s * u + c * v) * 0.5f + 0.5f;
        if (!((((su < 0.0f) || (sv < 0.0f)) || (su > 1.0f)) || (sv > 1.0f))) {
            float px = su * float(width - 1);
            float py = sv * float(rows - 1);
            int a0 = int(px);
            int b0 = int(py);
            int a1 = min(a0 + 1, width - 1);
            int b1 = min(b0 + 1, rows - 1);
            float fx = px - float(a0);
            float fy = py - float(b0);
            float upper = stamp[b0 * width + a0] * (1.0f - fx) + stamp[b0 * width + a1] * fx;
            float lower = stamp[b1 * width + a0] * (1.0f - fx) + stamp[b1 * width + a1] * fx;
            h = h + strength * (upper * (1.0f - fy) + lower * fy) * min(1.0f, f * 4.0f);
        }
    }
    out[p.at] = quantized(h);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Place place(Params params, uint i) {
    int width = params.rect.z - params.rect.x + 1;
    int height = params.rect.w - params.rect.y + 1;
    if (((width <= 0) || (height <= 0)) || (int(i) >= width * height)) {
        return Place{0, 0, uint(0), false};
    }
    int x = params.rect.x + (int(i) % width);
    int z = params.rect.y + int(i) / width;
    return Place{x, z, uint(z * int(params.info.y) + x), true};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device int* from [[buffer(0)]], device int* grid [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    Place p = place(params, id.x);
    if (p.on) {
        grid[p.at] = from[p.at];
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* weights [[buffer(0)]], constant Params& params [[buffer(8)]]) {
    Place p = place(params, id.x);
    if (!p.on) {
        return;
    }
    float d = distance_to(params, p.x, p.z);
    if (d > params.brush.z) {
        return;
    }
    float t = fall(d, params.brush.z, params.shape.x) * clamp(params.brush.w, 0.0f, 1.0f);
    uint old = weights[p.at];
    uint word = uint(0);
    for (int k = 0, k_end1 = 4; k < k_end1; k++) {
        uint shift = uint(8 * k);
        float v = float((old >> shift) & 255u) / 255.0f;
        float target = select(0.0f, 1.0f, uint(k) == params.info.x);
        word = word | (uint(clamp((v + (target - v) * t) * 255.0f + 0.5f, 0.0f, 255.0f)) << shift);
    }
    weights[p.at] = word;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    ivec4 rect;
    vec4 brush;
    vec4 shape;
    uvec4 stamp;
    vec4 cell;
};
layout(std430, binding = 0) readonly buffer Block0 { int b_grid[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { float b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(float distance_to(Params params, int x_1, int z_1) {
    float dx = (float(x_1) - params.brush.x);
    float dz = (float(z_1) - params.brush.y);
    return sqrt(((dx * dx) + (dz * dz)));
}

)"),
NEMI_COMPUTE_GLSL(R"(float fall(float d, float radius, float hardness) {
    float t = clamp(((1.0 - (d / radius)) / max((1.0 - hardness), 0.01)), 0.0, 1.0);
    return ((t * t) * (3.0 - (2.0 * t)));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    float sum = 0.0;
    float weights = 0.0;
    int z = 0;
    int x = 0;
    float mean = 0.0;
    Params params_3 = b_params;
    if ((id.x != 0u)) {
        return;
    }
    int z_end1_ = (params_3.rect.w + 1);
    z = params_3.rect.y;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e61 = z;
            z = (_e61 + 1);
        }
        loop_init = false;
        int _e17 = z;
        if ((_e17 < z_end1_)) {
        } else {
            break;
        }
        {
            int x_end2_ = (params_3.rect.z + 1);
            x = params_3.rect.x;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e58 = x;
                    x = (_e58 + 1);
                }
                loop_init_1 = false;
                int _e26 = x;
                if ((_e26 < x_end2_)) {
                } else {
                    break;
                }
                {
                    int _e28 = x;
                    int _e29 = z;
                    float _e30 = distance_to(params_3, _e28, _e29);
                    if ((_e30 > params_3.brush.z)) {
                        continue;
                    }
                    float _e38 = fall(_e30, params_3.brush.z, params_3.shape.x);
                    float _e39 = sum;
                    int _e41 = z;
                    int _e46 = x;
                    int _e49 = b_grid[((_e41 * int(params_3.info.y)) + _e46)];
                    sum = (_e39 + ((float(_e49) / 16.0) * _e38));
                    float _e55 = weights;
                    weights = (_e55 + _e38);
                }
            }
        }
    }
    float _e65 = weights;
    if ((_e65 > 0.0)) {
        float _e68 = sum;
        float _e69 = weights;
        mean = (_e68 / _e69);
    }
    float _e73 = mean;
    b_out[0] = _e73;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    ivec4 rect;
    vec4 brush;
    vec4 shape;
    uvec4 stamp;
    vec4 cell;
};
struct Place {
    int x;
    int z;
    uint at;
    bool on;
};
layout(std430, binding = 0) readonly buffer Block0 { int b_grid[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { int b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { float b_stamp[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { float b_mean[]; };

)"),
NEMI_COMPUTE_GLSL(R"(Place place(Params params_1, uint i) {
    int width = ((params_1.rect.z - params_1.rect.x) + 1);
    int height_var = ((params_1.rect.w - params_1.rect.y) + 1);
    if ((((width <= 0) || (height_var <= 0)) || (int(i) >= (width * height_var)))) {
        return Place(0, 0, 0u, false);
    }
    int _e32 = int(i);
    int x_4 = (params_1.rect.x + (_e32 - width * (_e32 / width)));
    int z_3 = (params_1.rect.y + (int(i) / width));
    return Place(x_4, z_3, uint(((z_3 * int(params_1.info.y)) + x_4)), true);
}

)"),
NEMI_COMPUTE_GLSL(R"(float value(int x_2, int y, uint seed) {
    uint h_1 = 0u;
    h_1 = (((uint(x_2) * 374761393u) + (uint(y) * 668265263u)) + (seed * 2246822519u));
    uint _e14 = h_1;
    uint _e15 = h_1;
    h_1 = ((_e14 ^ (_e15 >> 13u)) * 1274126177u);
    uint _e21 = h_1;
    uint _e22 = h_1;
    return ((float(((_e21 ^ (_e22 >> 16u)) & 65535u)) * 3.0518044e-5) - 1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(float noise(vec2 p, uint seed_1) {
    float fx = 0.0;
    float fy = 0.0;
    int xi = int(floor(p.x));
    int yi = int(floor(p.y));
    fx = (p.x - float(xi));
    fy = (p.y - float(yi));
    float _e16 = fx;
    float _e17 = fx;
    float _e19 = fx;
    fx = ((_e16 * _e17) * (3.0 - (2.0 * _e19)));
    float _e25 = fy;
    float _e26 = fy;
    float _e28 = fy;
    fy = ((_e25 * _e26) * (3.0 - (2.0 * _e28)));
    float _e34 = value(xi, yi, seed_1);
    float _e37 = value(xi, (yi + 1), seed_1);
    float _e40 = value((xi + 1), yi, seed_1);
    float _e42 = fx;
    float low = (_e34 + ((_e40 - _e34) * _e42));
    float _e49 = value((xi + 1), (yi + 1), seed_1);
    float _e51 = fx;
    float high = (_e37 + ((_e49 - _e37) * _e51));
    float _e55 = fy;
    return (low + ((high - low) * _e55));
}

)"),
NEMI_COMPUTE_GLSL(R"(int quantized(float h_2) {
    int q = 0;
    float v = clamp((h_2 * 16.0), -32768.0, 32767.0);
    q = int(floor((v + 0.5)));
    if ((v < 0.0)) {
        q = -(int(floor((-(v) + 0.5))));
    }
    int _e19 = q;
    return min(max(_e19, -32768), 32767);
}

)"),
NEMI_COMPUTE_GLSL(R"(float height_buf0_(Params params_2, int x_3, int z_2) {
    int width_1 = int(params_2.info.y);
    int _e21 = b_grid[((min(max(z_2, 0), (int(params_2.info.z) - 1)) * width_1) + min(max(x_3, 0), (width_1 - 1)))];
    return (float(_e21) / 16.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    float h = 0.0;
    float sum_1 = 0.0;
    int b = -1;
    int a = 0;
    float flow = 0.0;
    int k = 0;
    Params params_3 = b_params;
    Place _e4 = place(params_3, id_1.x);
    if (!(_e4.on)) {
        return;
    }
    int old = b_grid[_e4.at];
    float radius_1 = params_3.brush.z;
    float strength = params_3.brush.w;
    float _e17 = distance_to(params_3, _e4.x, _e4.z);
    if ((_e17 > radius_1)) {
        b_out[_e4.at] = old;
        return;
    }
    float _e24 = fall(_e17, radius_1, params_3.shape.x);
    float part = clamp(strength, 0.0, 1.0);
    h = (float(old) / 16.0);
    float x_5 = (float(_e4.x) * params_3.cell.x);
    float z_4 = (float(_e4.z) * params_3.cell.x);
    uint what = params_3.info.x;
    uint seed_2 = params_3.info.w;
    ivec2 low_1 = params_3.rect.xy;
    ivec2 high_1 = params_3.rect.zw;
    if ((what == 0u)) {
        float _e52 = h;
        h = (_e52 + (strength * _e24));
    } else {
        if ((what == 1u)) {
            float _e57 = h;
            h = (_e57 - (strength * _e24));
        } else {
            if ((what == 5u)) {
                float _e62 = h;
                float _e63 = h;
                h = (_e62 + ((strength - _e63) * _e24));
            } else {
                if ((what == 3u)) {
                    float _e69 = h;
                    float _e72 = b_mean[0];
                    float _e73 = h;
                    h = (_e69 + (((_e72 - _e73) * _e24) * part));
                } else {
                    if ((what == 4u)) {
                        float fine = params_3.shape.y;
                        float _e85 = noise(vec2((x_5 * fine), (z_4 * fine)), seed_2);
                        float _e97 = noise(vec2(((x_5 * fine) * 3.1), ((z_4 * fine) * 3.1)), (seed_2 + 5u));
                        float _e110 = noise(vec2(((x_5 * fine) * 7.3), ((z_4 * fine) * 7.3)), (seed_2 + 9u));
                        float n = (((_e85 * 0.6) + (_e97 * 0.3)) + ((1.0 - abs(_e110)) * 0.1));
                        float _e117 = h;
                        h = (_e117 + ((strength * _e24) * n));
                    } else {
                        if ((what == 2u)) {
                            bool loop_init = true;
                            while(true) {
                                if (!loop_init) {
                                    int _e162 = b;
                                    b = (_e162 + 1);
                                }
                                loop_init = false;
                                int _e128 = b;
                                if ((_e128 < 2)) {
                                } else {
                                    break;
                                }
                                {
                                    a = -1;
                                    bool loop_init_1 = true;
                                    while(true) {
                                        if (!loop_init_1) {
                                            int _e159 = a;
                                            a = (_e159 + 1);
                                        }
                                        loop_init_1 = false;
                                        int _e133 = a;
                                        if ((_e133 < 2)) {
                                        } else {
                                            break;
                                        }
                                        {
                                            float _e135 = sum_1;
                                            int _e137 = a;
                                            int _e147 = b;
                                            float _e156 = height_buf0_(params_3, min(max((_e4.x + _e137), (low_1.x - 1)), (high_1.x + 1)), min(max((_e4.z + _e147), (low_1.y - 1)), (high_1.y + 1)));
                                            sum_1 = (_e135 + _e156);
                                        }
                                    }
                                }
                            }
                            float _e164 = h;
                            float _e165 = sum_1;
                            float _e168 = h;
                            h = (_e164 + ((((_e165 / 9.0) - _e168) * _e24) * part));
                        } else {
                            if ((what == 6u)) {
                                float steep = (0.6 * params_3.cell.x);
                                bool loop_init_2 = true;
                                while(true) {
                                    if (!loop_init_2) {
                                        int _e242 = k;
                                        k = (_e242 + 1);
                                    }
                                    loop_init_2 = false;
                                    int _e184 = k;
                                    if ((_e184 < 4)) {
                                    } else {
                                        break;
                                    }
                                    {
                                        int _e186 = k;
                                        int _e191 = k;
                                        int a_1 = ((_e191 < 2) ? (1 - (2 * _e186)) : 0);
                                        int _e196 = k;
                                        int _e201 = k;
                                        int b_1 = ((_e201 >= 2) ? (5 - (2 * _e196)) : 0);
                                        float _e224 = height_buf0_(params_3, min(max((_e4.x + a_1), (low_1.x - 2)), (high_1.x + 2)), min(max((_e4.z + b_1), (low_1.y - 2)), (high_1.y + 2)));
                                        float _e225 = h;
                                        float down = (_e225 - _e224);
                                        if ((down > steep)) {
                                            float _e228 = flow;
                                            flow = (_e228 - ((down - steep) * 0.25));
                                        }
                                        float _e233 = h;
                                        float up = (_e224 - _e233);
                                        if ((up > steep)) {
                                            float _e236 = flow;
                                            flow = (_e236 + ((up - steep) * 0.2));
                                        }
                                    }
                                }
                                float _e244 = flow;
                                float _e252 = noise(vec2((x_5 * 4.0), (z_4 * 4.0)), (seed_2 + 17u));
                                flow = (_e244 * (1.0 + (0.5 * _e252)));
                                float _e258 = h;
                                float _e259 = flow;
                                h = (_e258 + ((_e259 * _e24) * part));
                            } else {
                                if (((what == 7u) && (params_3.stamp.z != 0u))) {
                                    int width_2 = int(params_3.stamp.x);
                                    int rows = int(params_3.stamp.y);
                                    float c = params_3.shape.z;
                                    float s = params_3.shape.w;
                                    float u = ((float(_e4.x) - params_3.brush.x) / radius_1);
                                    float v_1 = ((float(_e4.z) - params_3.brush.y) / radius_1);
                                    float su = ((((c * u) - (s * v_1)) * 0.5) + 0.5);
                                    float sv = ((((s * u) + (c * v_1)) * 0.5) + 0.5);
                                    if (!(((((su < 0.0) || (sv < 0.0)) || (su > 1.0)) || (sv > 1.0)))) {
                                        float px = (su * float((width_2 - 1)));
                                        float py = (sv * float((rows - 1)));
                                        int a0_ = int(px);
                                        int b0_ = int(py);
                                        int a1_ = min((a0_ + 1), (width_2 - 1));
                                        int b1_ = min((b0_ + 1), (rows - 1));
                                        float fx_1 = (px - float(a0_));
                                        float fy_1 = (py - float(b0_));
                                        float _e346 = b_stamp[((b0_ * width_2) + a0_)];
                                        float _e354 = b_stamp[((b0_ * width_2) + a1_)];
                                        float upper = ((_e346 * (1.0 - fx_1)) + (_e354 * fx_1));
                                        float _e361 = b_stamp[((b1_ * width_2) + a0_)];
                                        float _e369 = b_stamp[((b1_ * width_2) + a1_)];
                                        float lower = ((_e361 * (1.0 - fx_1)) + (_e369 * fx_1));
                                        float _e372 = h;
                                        h = (_e372 + ((strength * ((upper * (1.0 - fy_1)) + (lower * fy_1))) * min(1.0, (_e24 * 4.0))));
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    float _e388 = h;
    int _e389 = quantized(_e388);
    b_out[_e4.at] = _e389;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    ivec4 rect;
    vec4 brush;
    vec4 shape;
    uvec4 stamp;
    vec4 cell;
};
struct Place {
    int x;
    int z;
    uint at;
    bool on;
};
layout(std430, binding = 0) readonly buffer Block0 { int b_from[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { int b_grid[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    Params _e2 = b_params;
    Place _e4 = place(_e2, id_2.x);
    if (_e4.on) {
        int _e12 = b_from[_e4.at];
        b_grid[_e4.at] = _e12;
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    ivec4 rect;
    vec4 brush;
    vec4 shape;
    uvec4 stamp;
    vec4 cell;
};
struct Place {
    int x;
    int z;
    uint at;
    bool on;
};
layout(std430, binding = 0) buffer Block0 { uint b_weights[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    uint word = 0u;
    int k_1 = 0;
    Params params_3 = b_params;
    Place _e4 = place(params_3, id_3.x);
    if (!(_e4.on)) {
        return;
    }
    float _e9 = distance_to(params_3, _e4.x, _e4.z);
    if ((_e9 > params_3.brush.z)) {
        return;
    }
    float _e17 = fall(_e9, params_3.brush.z, params_3.shape.x);
    float t_1 = (_e17 * clamp(params_3.brush.w, 0.0, 1.0));
    uint old = b_weights[_e4.at];
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e70 = k_1;
            k_1 = (_e70 + 1);
        }
        loop_init = false;
        int _e33 = k_1;
        if ((_e33 < 4)) {
        } else {
            break;
        }
        {
            int _e35 = k_1;
            uint shift = uint((8 * _e35));
            float v_1 = (float(((old >> uint(shift)) & 255u)) / 255.0);
            int _e46 = k_1;
            float target = ((uint(_e46) == params_3.info.x) ? 1.0 : 0.0);
            uint _e54 = word;
            word = (_e54 | (uint(clamp((((v_1 + ((target - v_1) * t_1)) * 255.0) + 0.5), 0.0, 255.0)) << uint(shift)));
        }
    }
    uint _e75 = word;
    b_weights[_e4.at] = _e75;
    return;
}

)")};

inline Kernel measure() {
    return {joined(kMetal, {0, 1, 2, 3, 4}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6}), 2};
}

inline Kernel sculpt() {
    return {joined(kMetal, {0, 1, 5, 6, 2, 3, 7, 8, 9, 10, 11}),
            joined(kGlsl, {0, 7, 8, 9, 10, 3, 4, 5, 11, 12, 13, 14, 15, 16}), 4};
}

inline Kernel keep() {
    return {joined(kMetal, {0, 1, 5, 12, 13}),
            joined(kGlsl, {0, 17, 18, 3, 11, 19}), 2};
}

inline Kernel paint() {
    return {joined(kMetal, {0, 1, 5, 12, 2, 3, 14}),
            joined(kGlsl, {0, 20, 3, 4, 5, 11, 21}), 1};
}

} // namespace nemi::compute::terrain_brush
