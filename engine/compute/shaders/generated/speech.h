// Made by tools/fledge/shaders.py from speech.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::speech {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 range;
    float4 time;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float noise(uint number) {
    uint x = (number ^ (number >> 16)) * 2146121005u;
    x = (x ^ (x >> 15)) * 2221713035u;
    x = x ^ (x >> 16);
    return float(x >> 8) * (1.0f / 8388608.0f) - 1.0f;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* frames [[buffer(0)]], const device float* partials [[buffer(1)]], const device float* taps [[buffer(2)]], device float* out [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.range.y) {
        return;
    }
    uint s = params.range.x + i;
    if (s >= params.range.w) {
        out[i] = 0.0f;
        return;
    }
    float tau = 6.2831855f;
    uint f = min(s / params.info.x, params.range.z - 1u);
    uint g = min(f + 1u, params.range.z - 1u);
    float t = float(s - (f * params.info.x)) * params.time.x;
    float part = t / params.time.y;
    float4 a = frames[f];
    float4 b = frames[g];
    float cycles = a.x + a.y * t + (a.z - a.y) * t * t / (2.0f * params.time.y);
    float voiced = 0.0f;
    for (int k = 0, k_end1 = int(params.info.y); k < k_end1; k++) {
        float from = partials[(f * params.info.y) + uint(k)];
        float loud = from + (partials[(g * params.info.y) + uint(k)] - from) * part;
        if (loud == 0.0f) {
            continue;
        }
        float c = float(k + 1) * cycles;
        voiced = voiced + loud * sin(tau * (c - floor(c)));
    }
    float breath = 0.0f;
    for (int j = 0, j_end2 = int(params.info.z); j < j_end2; j++) {
        float from = taps[(f * params.info.z) + uint(j)];
        float h = from + (taps[(g * params.info.z) + uint(j)] - from) * part;
        if (h != 0.0f) {
            breath = breath + h * noise(((s - uint(j)) * 2654435761u) ^ params.info.w);
        }
    }
    float moved = a.w + (b.w - a.w) * part;
    breath = breath * (1.0f - moved + moved * (0.5f + 0.5f * sin(tau * (cycles - floor(cycles)))));
    out[i] = voiced + breath;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    uvec4 range;
    vec4 time;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_frames[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { float b_partials[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { float b_taps[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { float b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(float noise(uint number) {
    uint x = 0u;
    x = ((number ^ (number >> 16u)) * 2146121005u);
    uint _e7 = x;
    uint _e8 = x;
    x = ((_e7 ^ (_e8 >> 15u)) * 2221713035u);
    uint _e14 = x;
    uint _e15 = x;
    x = (_e14 ^ (_e15 >> 16u));
    uint _e19 = x;
    return ((float((_e19 >> 8u)) * 1.1920929e-7) - 1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    float voiced = 0.0;
    int k = 0;
    float breath = 0.0;
    int j = 0;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.range.y)) {
        return;
    }
    uint s = (params.range.x + i);
    if ((s >= params.range.w)) {
        b_out[i] = 0.0;
        return;
    }
    uint f = min((s / params.info.x), (params.range.z - 1u));
    uint g = min((f + 1u), (params.range.z - 1u));
    float t = (float((s - (f * params.info.x))) * params.time.x);
    float part = (t / params.time.y);
    vec4 a = b_frames[f];
    vec4 b = b_frames[g];
    float cycles = ((a.x + (a.y * t)) + ((((a.z - a.y) * t) * t) / (2.0 * params.time.y)));
    int k_end1_ = int(params.info.y);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e109 = k;
            k = (_e109 + 1);
        }
        loop_init = false;
        int _e71 = k;
        if ((_e71 < k_end1_)) {
        } else {
            break;
        }
        {
            int _e77 = k;
            float from = b_partials[((f * params.info.y) + uint(_e77))];
            int _e86 = k;
            float _e90 = b_partials[((g * params.info.y) + uint(_e86))];
            float loud = (from + ((_e90 - from) * part));
            if ((loud == 0.0)) {
                continue;
            }
            int _e96 = k;
            float c = (float((_e96 + 1)) * cycles);
            float _e101 = voiced;
            voiced = (_e101 + (loud * sin((6.2831855 * (c - floor(c))))));
        }
    }
    int j_end2_ = int(params.info.z);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e156 = j;
            j = (_e156 + 1);
        }
        loop_init_1 = false;
        int _e118 = j;
        if ((_e118 < j_end2_)) {
        } else {
            break;
        }
        {
            int _e124 = j;
            float from_1 = b_taps[((f * params.info.z) + uint(_e124))];
            int _e133 = j;
            float _e137 = b_taps[((g * params.info.z) + uint(_e133))];
            float h = (from_1 + ((_e137 - from_1) * part));
            if ((h != 0.0)) {
                float _e143 = breath;
                int _e144 = j;
                float _e152 = noise((((s - uint(_e144)) * 2654435761u) ^ params.info.w));
                breath = (_e143 + (h * _e152));
            }
        }
    }
    float moved = (a.w + ((b.w - a.w) * part));
    float _e164 = breath;
    breath = (_e164 * ((1.0 - moved) + (moved * (0.5 + (0.5 * sin((6.2831855 * (cycles - floor(cycles)))))))));
    float _e180 = voiced;
    float _e181 = breath;
    b_out[i] = (_e180 + _e181);
    return;
}

)")};

inline Kernel render() {
    return {joined(kMetal, {0, 1, 2, 3}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7}), 4};
}

} // namespace nemi::compute::speech
