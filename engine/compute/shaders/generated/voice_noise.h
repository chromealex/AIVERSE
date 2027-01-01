// Made by tools/fledge/shaders.py from voice_noise.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::voice_noise {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    float4 shape;
    float4 strength;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device float4* state [[buffer(0)]], const device float* powers [[buffer(1)]], device float* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint bands = params.info.x;
    if (i >= bands) {
        return;
    }
    float4 shape = params.shape;
    float4 old = state[i];
    float noise = old.x;
    float smooth = old.y;
    float gain = old.z;
    float ratio = old.w;
    for (int frame = 0, frame_end1 = int(params.info.y); frame < frame_end1; frame++) {
        uint k = (uint(frame) * bands) + i;
        float power = powers[k];
        smooth = shape.z * smooth + (1.0f - shape.z) * power;
        if (smooth < noise) {
            noise = smooth;
        } else {
            noise = noise * shape.w;
        }
        float now = min(power / max(noise * params.strength.x, 1e-12f), 10000.0f);
        float clean = shape.y * gain * gain * ratio + (1.0f - shape.y) * max(now - 1.0f, 0.0f);
        gain = max(clean / (1.0f + clean), shape.x);
        ratio = now;
        out[k] = gain;
    }
    state[i] = float4(noise, smooth, gain, ratio);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    vec4 shape;
    vec4 strength;
    uvec4 info;
};
layout(std430, binding = 0) buffer Block0 { vec4 b_state[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { float b_powers[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { float b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    float noise = 0.0;
    float smooth_ = 0.0;
    float gain = 0.0;
    float ratio = 0.0;
    int frame = 0;
    Params params = b_params;
    uint i = id.x;
    uint bands = params.info.x;
    if ((i >= bands)) {
        return;
    }
    vec4 shape = params.shape;
    vec4 old = b_state[i];
    noise = old.x;
    smooth_ = old.y;
    gain = old.z;
    ratio = old.w;
    int frame_end1_ = int(params.info.y);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e82 = frame;
            frame = (_e82 + 1);
        }
        loop_init = false;
        int _e24 = frame;
        if ((_e24 < frame_end1_)) {
        } else {
            break;
        }
        {
            int _e26 = frame;
            uint k = ((uint(_e26) * bands) + i);
            float power = b_powers[k];
            float _e34 = smooth_;
            smooth_ = ((shape.z * _e34) + ((1.0 - shape.z) * power));
            float _e41 = smooth_;
            float _e42 = noise;
            if ((_e41 < _e42)) {
                float _e44 = smooth_;
                noise = _e44;
            } else {
                float _e45 = noise;
                noise = (_e45 * shape.w);
            }
            float _e48 = noise;
            float now = min((power / max((_e48 * params.strength.x), 1e-12)), 10000.0);
            float _e58 = gain;
            float _e60 = gain;
            float _e62 = ratio;
            float clean = ((((shape.y * _e58) * _e60) * _e62) + ((1.0 - shape.y) * max((now - 1.0), 0.0)));
            gain = max((clean / (1.0 + clean)), shape.x);
            ratio = now;
            float _e80 = gain;
            b_out[k] = _e80;
        }
    }
    float _e86 = noise;
    float _e87 = smooth_;
    float _e88 = gain;
    float _e89 = ratio;
    b_state[i] = vec4(_e86, _e87, _e88, _e89);
    return;
}

)")};

inline Kernel gains() {
    return {joined(kMetal, {0, 1, 2}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5}), 3};
}

} // namespace nemi::compute::voice_noise
