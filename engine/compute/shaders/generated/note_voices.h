// Made by tools/fledge/shaders.py from note_voices.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::note_voices {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Instrument {
    float4 shape;
    float4 motion;
    float4 mix_;
    float4 partials0;
    float4 partials1;
    float4 partials2;
    float4 partials3;
};

)"),
NEMI_MSL_SOURCE(R"(struct Note {
    uint start;
    uint gate;
    uint instrument;
    uint seed;
    float hertz;
    float velocity;
    float pan;
    uint turn;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    float4 rate;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float level_(float4 shape, float t) {
    if (t < shape.x) {
        return t / shape.x;
    }
    if (t < shape.x + shape.y) {
        return 1.0f - (1.0f - shape.z) * ((t - shape.x) / shape.y);
    }
    return shape.z;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float partial(Instrument instrument, int i) {
    float4 four = instrument.partials3;
    if (i < 4) {
        four = instrument.partials0;
    } else if (i < 8) {
        four = instrument.partials1;
    } else if (i < 12) {
        four = instrument.partials2;
    }
    int k = i % 4;
    if (k == 0) {
        return four.x;
    }
    if (k == 1) {
        return four.y;
    }
    if (k == 2) {
        return four.z;
    }
    return four.w;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float hiss(uint seed, uint frame) {
    uint h = seed ^ (frame * 2654435769u);
    h = (h ^ (h >> 16)) * 2146121005u;
    h = (h ^ (h >> 15)) * 2221713035u;
    h = h ^ (h >> 16);
    return float(h >> 8) * (1.0f / 8388608.0f) - 1.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float voice(Note note, Instrument instrument, uint frame, float rate) {
    float tau = 6.2831855f;
    float4 motion = instrument.motion;
    float t = float(frame) / rate;
    float gate = float(note.gate) / rate;
    float loud = 0.0f;
    if (t < gate) {
        loud = level_(instrument.shape, t);
    } else {
        float faded = 1.0f;
        if (instrument.shape.w > 0.0f) {
            faded = (t - gate) / instrument.shape.w;
        }
        float left = max(0.0f, 1.0f - faded);
        loud = level_(instrument.shape, gate) * left * left;
    }
    float cycles = float(frame * note.turn) * (1.0f / 4294967300.0f);
    if (motion.x > 0.0f) {
        cycles += note.hertz * motion.x * motion.y * (1.0f - exp((-t) / motion.y));
    }
    if (motion.z > 0.0f) {
        float swing = tau * motion.z;
        cycles += note.hertz * motion.w * (1.0f - cos(swing * t)) / swing;
    }
    float phase = cycles - floor(cycles);
    float tone = 0.0f;
    for (int i = 0, i_end1 = int(instrument.mix_.w); i < i_end1; i++) {
        float k = 1.0f + float(i) * instrument.mix_.z;
        if (k * note.hertz >= 0.45f * rate) {
            break;
        }
        float q = k * phase;
        tone += partial(instrument, i) * sin(tau * (q - floor(q)));
    }
    float noise = instrument.mix_.x;
    if (noise > 0.0f) {
        tone = (1.0f - noise) * tone + noise * hiss(note.seed, frame);
    }
    return tone * loud * note.velocity * instrument.mix_.y;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Note* notes [[buffer(0)]], const device uint* lengths [[buffer(1)]], const device Instrument* instruments [[buffer(2)]], const device uint* firsts [[buffer(3)]], const device uint* block_notes [[buffer(4)]], device float2* out [[buffer(5)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.w) {
        return;
    }
    uint frame = params.info.x + id.x;
    if (frame >= params.info.y) {
        return;
    }
    uint block = frame / 256u;
    float left = 0.0f;
    float right = 0.0f;
    if (block < params.info.z) {
        for (int k = int(firsts[block]), k_end2 = int(firsts[block + 1u]); k < k_end2; k++) {
            uint number = block_notes[k];
            Note note = notes[number];
            if (frame < note.start) {
                continue;
            }
            uint local = frame - note.start;
            if (local >= lengths[number]) {
                continue;
            }
            float v = voice(note, instruments[note.instrument], local, params.rate.x);
            left += v * min(1.0f, 1.0f - note.pan);
            right += v * min(1.0f, 1.0f + note.pan);
        }
    }
    out[frame] = float2(left, right);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Instrument {
    vec4 shape;
    vec4 motion;
    vec4 mix_;
    vec4 partials0_;
    vec4 partials1_;
    vec4 partials2_;
    vec4 partials3_;
};
struct Note {
    uint start;
    uint gate;
    uint instrument;
    uint seed;
    float hertz;
    float velocity;
    float pan;
    uint turn;
};
struct Params {
    uvec4 info;
    vec4 rate;
};
layout(std430, binding = 0) readonly buffer Block0 { Note b_notes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_lengths[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { Instrument b_instruments[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { uint b_firsts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) readonly buffer Block4 { uint b_block_notes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) buffer Block5 { vec2 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(float level(vec4 shape, float t) {
    if ((t < shape.x)) {
        return (t / shape.x);
    }
    if ((t < (shape.x + shape.y))) {
        return (1.0 - ((1.0 - shape.z) * ((t - shape.x) / shape.y)));
    }
    return shape.z;
}

)"),
NEMI_COMPUTE_GLSL(R"(float partial(Instrument instrument, int i) {
    vec4 four = vec4(0.0);
    four = instrument.partials3_;
    if ((i < 4)) {
        four = instrument.partials0_;
    } else {
        if ((i < 8)) {
            four = instrument.partials1_;
        } else {
            if ((i < 12)) {
                four = instrument.partials2_;
            }
        }
    }
    int k_1 = (i - 4 * (i / 4));
    if ((k_1 == 0)) {
        float _e18 = four.x;
        return _e18;
    }
    if ((k_1 == 1)) {
        float _e22 = four.y;
        return _e22;
    }
    if ((k_1 == 2)) {
        float _e26 = four.z;
        return _e26;
    }
    float _e28 = four.w;
    return _e28;
}

)"),
NEMI_COMPUTE_GLSL(R"(float hiss(uint seed, uint frame) {
    uint h = 0u;
    h = (seed ^ (frame * 2654435769u));
    uint _e6 = h;
    uint _e7 = h;
    h = ((_e6 ^ (_e7 >> 16u)) * 2146121005u);
    uint _e13 = h;
    uint _e14 = h;
    h = ((_e13 ^ (_e14 >> 15u)) * 2221713035u);
    uint _e20 = h;
    uint _e21 = h;
    h = (_e20 ^ (_e21 >> 16u));
    uint _e25 = h;
    return ((float((_e25 >> 8u)) * 1.1920929e-7) - 1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(float voice(Note note, Instrument instrument_1, uint frame_1, float rate) {
    float loud = 0.0;
    float faded = 1.0;
    float cycles = 0.0;
    float tone = 0.0;
    int i_1 = 0;
    vec4 motion = instrument_1.motion;
    float t_1 = (float(frame_1) / rate);
    float gate = (float(note.gate) / rate);
    if ((t_1 < gate)) {
        float _e15 = level(instrument_1.shape, t_1);
        loud = _e15;
    } else {
        if ((instrument_1.shape.w > 0.0)) {
            faded = ((t_1 - gate) / instrument_1.shape.w);
        }
        float _e26 = faded;
        float left_1 = max(0.0, (1.0 - _e26));
        float _e32 = level(instrument_1.shape, gate);
        loud = ((_e32 * left_1) * left_1);
    }
    cycles = (float((frame_1 * note.turn)) * 2.3283064e-10);
    if ((motion.x > 0.0)) {
        float _e44 = cycles;
        cycles = (_e44 + (((note.hertz * motion.x) * motion.y) * (1.0 - exp((-(t_1) / motion.y)))));
    }
    if ((motion.z > 0.0)) {
        float swing = (6.2831855 * motion.z);
        float _e63 = cycles;
        cycles = (_e63 + (((note.hertz * motion.w) * (1.0 - cos((swing * t_1)))) / swing));
    }
    float _e74 = cycles;
    float _e75 = cycles;
    float phase = (_e74 - floor(_e75));
    int i_end1_ = int(instrument_1.mix_.w);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e110 = i_1;
            i_1 = (_e110 + 1);
        }
        loop_init = false;
        int _e85 = i_1;
        if ((_e85 < i_end1_)) {
        } else {
            break;
        }
        {
            int _e87 = i_1;
            float k_2 = (1.0 + (float(_e87) * instrument_1.mix_.z));
            if (((k_2 * note.hertz) >= (0.45 * rate))) {
                break;
            }
            float q = (k_2 * phase);
            float _e100 = tone;
            int _e101 = i_1;
            float _e102 = partial(instrument_1, _e101);
            tone = (_e100 + (_e102 * sin((6.2831855 * (q - floor(q))))));
        }
    }
    float noise = instrument_1.mix_.x;
    if ((noise > 0.0)) {
        float _e118 = tone;
        float _e121 = hiss(note.seed, frame_1);
        tone = (((1.0 - noise) * _e118) + (noise * _e121));
    }
    float _e124 = tone;
    float _e125 = loud;
    return (((_e124 * _e125) * note.velocity) * instrument_1.mix_.y);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    float left = 0.0;
    float right = 0.0;
    int k = 0;
    Params params = b_params;
    if ((id.x >= params.info.w)) {
        return;
    }
    uint frame_2 = (params.info.x + id.x);
    if ((frame_2 >= params.info.y)) {
        return;
    }
    uint block = (frame_2 / 256u);
    if ((block < params.info.z)) {
        uint _e27 = b_firsts[(block + 1u)];
        int k_end2_ = int(_e27);
        uint _e31 = b_firsts[block];
        k = int(_e31);
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e75 = k;
                k = (_e75 + 1);
            }
            loop_init_1 = false;
            int _e34 = k;
            if ((_e34 < k_end2_)) {
            } else {
                break;
            }
            {
                int _e37 = k;
                uint number = b_block_notes[_e37];
                Note note_1 = b_notes[number];
                if ((frame_2 < note_1.start)) {
                    continue;
                }
                uint local = (frame_2 - note_1.start);
                uint _e49 = b_lengths[number];
                if ((local >= _e49)) {
                    continue;
                }
                Instrument _e54 = b_instruments[note_1.instrument];
                float _e57 = voice(note_1, _e54, local, params.rate.x);
                float _e58 = left;
                left = (_e58 + (_e57 * min(1.0, (1.0 - note_1.pan))));
                float _e66 = right;
                right = (_e66 + (_e57 * min(1.0, (1.0 + note_1.pan))));
            }
        }
    }
    float _e79 = left;
    float _e80 = right;
    b_out[frame_2] = vec2(_e79, _e80);
    return;
}

)")};

inline Kernel render() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}), 6};
}

} // namespace nemi::compute::note_voices
