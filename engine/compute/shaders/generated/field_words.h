// Made by tools/fledge/shaders.py from field_words.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::field_words {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 counts;
    float4 settings;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float far() {
    return as_type<float>(uint(2139095039));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint word_of(float value, float scale) {
    float q = value / scale;
    if ((q >= 0.0f) && (q <= 32767.0f)) {
        return uint(floor(q));
    }
    return 32768u;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* values [[buffer(0)]], device uint* words [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint count = params.counts.x;
    if (params.counts.y == 0u) {
        if (i != 0u) {
            return;
        }
        float most = float(0.0f);
        uint wrong = uint(0);
        for (uint j = 0u, j_end1 = count; j < j_end1; j++) {
            float d = values[j];
            if ((d >= 0.0f) && (d <= far())) {
                most = max(most, d);
            } else {
                wrong = wrong + 1u;
            }
        }
        words[0] = as_type<uint>(most);
        words[1] = wrong;
        return;
    }
    if (i >= (count + 1u) / 2u) {
        return;
    }
    uint word = word_of(values[i * 2u], params.settings.x);
    if (((i * 2u) + 1u) < count) {
        word = word | (word_of(values[(i * 2u) + 1u], params.settings.x) << 16);
    }
    words[i] = word;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* values [[buffer(0)]], device uint* words [[buffer(1)]], const device uint* facts_ [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint count = params.counts.x;
    if (i >= (count + 1u) / 2u) {
        return;
    }
    float scale = as_type<float>(facts_[0]);
    bool right = (((facts_[2] == 0u) && (facts_[3] == count)) && (scale > 0.0f)) && (scale <= far());
    uint low = uint(32768);
    uint high = uint(32768);
    if (right) {
        low = word_of(values[i * 2u], scale);
        if (((i * 2u) + 1u) < count) {
            high = word_of(values[(i * 2u) + 1u], scale);
        }
    }
    if (((i * 2u) + 1u) >= count) {
        high = 0u;
    }
    words[i] = low | (high << 16);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float scale_for(float largest) {
    return max(largest / 32760.0f, as_type<float>(uint(8388608)));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 lane [[thread_position_in_threadgroup]], const device float* values [[buffer(0)]], device uint* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    threadgroup float most[64];
    threadgroup uint wrong[64];
    uint own = lane.x;
    uint count = params.counts.x;
    float m = float(0.0f);
    uint bad = uint(0);
    for (uint k = 0u, k_end1 = (((count + 63u) - own) / 64u); k < k_end1; k++) {
        float d = values[own + (k * 64u)];
        if ((d >= 0.0f) && (d <= far())) {
            m = max(m, d);
        } else {
            bad = bad + 1u;
        }
    }
    most[own] = m;
    wrong[own] = bad;
    threadgroup_barrier(mem_flags::mem_threadgroup);
    for (int level_ = 0, level__end2 = 6; level_ < level__end2; level_++) {
        uint stride = uint(32) >> uint(level_);
        if (own < stride) {
            most[own] = max(most[own], most[own + stride]);
            wrong[own] = wrong[own] + wrong[own + stride];
        }
        threadgroup_barrier(mem_flags::mem_threadgroup);
    }
    if (own == 0u) {
        out[0] = as_type<uint>(scale_for(most[0]));
        out[1] = as_type<uint>(params.settings.x);
        out[2] = wrong[0];
        out[3] = count;
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 lane [[thread_position_in_threadgroup]], const device float2* pairs [[buffer(0)]], device float* values [[buffer(1)]], device uint* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    threadgroup float most[64];
    threadgroup float widest[64];
    threadgroup uint wrong[64];
    uint own = lane.x;
    uint count = params.counts.x;
    float m = float(0.0f);
    float w = float(0.0f);
    uint bad = uint(0);
    for (uint k = 0u, k_end1 = (((count + 63u) - own) / 64u); k < k_end1; k++) {
        uint j = own + (k * 64u);
        float2 d = pairs[j];
        if (((d.x >= 0.0f) && (d.y >= d.x)) && (d.y < far())) {
            values[j] = d.y;
            m = max(m, d.y);
            w = max(w, d.y - d.x);
        } else {
            values[j] = -1.0f;
            bad = bad + 1u;
        }
    }
    most[own] = m;
    widest[own] = w;
    wrong[own] = bad;
    threadgroup_barrier(mem_flags::mem_threadgroup);
    for (int level_ = 0, level__end2 = 6; level_ < level__end2; level_++) {
        uint stride = uint(32) >> uint(level_);
        if (own < stride) {
            most[own] = max(most[own], most[own + stride]);
            widest[own] = max(widest[own], widest[own + stride]);
            wrong[own] = wrong[own] + wrong[own + stride];
        }
        threadgroup_barrier(mem_flags::mem_threadgroup);
    }
    if (own == 0u) {
        float error = widest[0] + params.settings.x;
        out[0] = as_type<uint>(scale_for(most[0]));
        out[1] = as_type<uint>(error);
        out[2] = wrong[0] + select(uint(1), uint(0), (error >= 0.0f) && (error < far()));
        out[3] = count;
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool right_pair(float2 v) {
    return ((v.x <= v.y) && (abs(v.x) < far())) && (abs(v.y) < far());
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint signed_word(float2 v, float scale) {
    if (!right_pair(v)) {
        return 32768u;
    }
    return uint(int(clamp(round((v.x * 0.5f + v.y * 0.5f) / scale), -32760.0f, 32760.0f))) & 65535u;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 lane [[thread_position_in_threadgroup]], const device float2* pairs [[buffer(0)]], device uint* words [[buffer(1)]], device uint* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    threadgroup float most[64];
    threadgroup float widest[64];
    threadgroup uint wrong[64];
    uint own = lane.x;
    uint count = params.counts.x;
    float m = float(0.0f);
    float w = float(0.0f);
    uint bad = uint(0);
    for (uint k = 0u, k_end1 = (((count + 63u) - own) / 64u); k < k_end1; k++) {
        float2 v = pairs[own + (k * 64u)];
        if (right_pair(v)) {
            m = max(m, max(abs(v.x), abs(v.y)));
            w = max(w, abs(v.y * 0.5f - v.x * 0.5f));
        } else {
            bad = bad + 1u;
        }
    }
    most[own] = m;
    widest[own] = w;
    wrong[own] = bad;
    threadgroup_barrier(mem_flags::mem_threadgroup);
    for (int level_ = 0, level__end2 = 6; level_ < level__end2; level_++) {
        uint stride = uint(32) >> uint(level_);
        if (own < stride) {
            most[own] = max(most[own], most[own + stride]);
            widest[own] = max(widest[own], widest[own + stride]);
            wrong[own] = wrong[own] + wrong[own + stride];
        }
        threadgroup_barrier(mem_flags::mem_threadgroup);
    }
    float scale = scale_for(most[0]);
    float error = widest[0] + 2.0f * scale + params.settings.x;
    bool right = (error >= 0.0f) && (error < far());
    uint all_ = (count + 1u) / 2u;
    for (uint n = 0u, n_end3 = (((all_ + 63u) - own) / 64u); n < n_end3; n++) {
        uint k = own + (n * 64u);
        uint low = uint(32768);
        uint high = uint(32768);
        if (right) {
            low = signed_word(pairs[k * 2u], scale);
            if (((k * 2u) + 1u) < count) {
                high = signed_word(pairs[(k * 2u) + 1u], scale);
            }
        }
        words[k] = low | (high << 16);
    }
    if (own == 0u) {
        out[0] = as_type<uint>(scale);
        out[1] = as_type<uint>(error);
        out[2] = select(count, wrong[0], right);
        out[3] = count;
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct Page {
    uint4 a;
    uint4 b;
    uint4 c;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool known(uint half_) {
    return half_ <= 32767u;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* words [[buffer(0)]], const device uint* facts_ [[buffer(1)]], device uint* pages [[buffer(2)]], constant Page& params [[buffer(8)]]) {
    uint count = params.a.z;
    if ((((id.x != 0u) || (params.a.x >= params.a.w)) || (count == 0u)) || (count > 42875u)) {
        return;
    }
    uint at = params.a.x * 8u;
    uint making = uint(2);
    uint ready = uint(1);
    if ((((((pages[at] != params.a.y) || (pages[at + 1u] != params.b.x)) || (pages[at + 2u] != params.b.y)) || (pages[at + 6u] != params.b.z)) || (pages[at + 7u] != params.b.w)) || (pages[at + 3u] != making)) {
        return;
    }
    uint n = (count + 1u) / 2u;
    if ((params.c.x > params.c.y) || (n > (params.c.y - params.c.x))) {
        return;
    }
    float scale = as_type<float>(facts_[0]);
    float error = as_type<float>(facts_[1]);
    float bound = error + scale * 2.0f;
    bool right = (((((((facts_[2] == 0u) && (facts_[3] == count)) && (scale > 0.0f)) && (scale <= far())) && (error >= 0.0f)) && (error <= far())) && (bound >= error)) && (bound <= far());
    if (right) {
        for (uint j = 0u, j_end1 = n; j < j_end1; j++) {
            uint w = words[params.c.x + j];
            if ((!known(w & 65535u)) || ((((j * 2u) + 1u) < count) && (!known(w >> 16)))) {
                right = false;
                break;
            }
        }
    }
    if (!right) {
        pages[at + 3u] = 0u;
        return;
    }
    pages[at + 4u] = as_type<uint>(scale);
    pages[at + 5u] = as_type<uint>(bound);
    pages[at + 3u] = ready;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool known(uint half_) {
    {
        return (half_ <= 32760u) || (half_ >= 32776u);
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* words [[buffer(0)]], const device uint* facts_ [[buffer(1)]], device uint* pages [[buffer(2)]], constant Page& params [[buffer(8)]]) {
    uint count = params.a.z;
    if ((((id.x != 0u) || (params.a.x >= params.a.w)) || (count == 0u)) || (count > 42875u)) {
        return;
    }
    uint at = params.a.x * 8u;
    uint making = uint(2);
    uint ready = uint(1);
    {
        making = 4u;
        ready = 5u;
    }
    if ((((((pages[at] != params.a.y) || (pages[at + 1u] != params.b.x)) || (pages[at + 2u] != params.b.y)) || (pages[at + 6u] != params.b.z)) || (pages[at + 7u] != params.b.w)) || (pages[at + 3u] != making)) {
        return;
    }
    uint n = (count + 1u) / 2u;
    if ((params.c.x > params.c.y) || (n > (params.c.y - params.c.x))) {
        return;
    }
    float scale = as_type<float>(facts_[0]);
    float error = as_type<float>(facts_[1]);
    float bound = error + scale * 2.0f;
    bool right = (((((((facts_[2] == 0u) && (facts_[3] == count)) && (scale > 0.0f)) && (scale <= far())) && (error >= 0.0f)) && (error <= far())) && (bound >= error)) && (bound <= far());
    if (right) {
        for (uint j = 0u, j_end1 = n; j < j_end1; j++) {
            uint w = words[params.c.x + j];
            if ((!known(w & 65535u)) || ((((j * 2u) + 1u) < count) && (!known(w >> 16)))) {
                right = false;
                break;
            }
        }
    }
    if (!right) {
        pages[at + 3u] = 0u;
        return;
    }
    pages[at + 4u] = as_type<uint>(scale);
    pages[at + 5u] = as_type<uint>(bound);
    pages[at + 3u] = ready;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 counts;
    vec4 settings;
};
layout(std430, binding = 0) readonly buffer Block0 { float b_values[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_words[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(float far() {
    return uintBitsToFloat(2139095039u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint word_of(float value, float scale) {
    float q = (value / scale);
    if (((q >= 0.0) && (q <= 32767.0))) {
        return uint(floor(q));
    }
    return 32768u;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    float most = 0.0;
    uint wrong = 0u;
    uint j = 0u;
    bool local = false;
    uint word = 0u;
    Params params = b_params;
    uint i = id.x;
    uint j_end1_ = params.counts.x;
    if ((params.counts.y == 0u)) {
        if ((i != 0u)) {
            return;
        }
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                uint _e38 = j;
                j = (_e38 + 1u);
            }
            loop_init = false;
            uint _e18 = j;
            if ((_e18 < j_end1_)) {
            } else {
                break;
            }
            {
                uint _e21 = j;
                float d = b_values[_e21];
                if ((d >= 0.0)) {
                    float _e28 = far();
                    local = (d <= _e28);
                } else {
                    local = false;
                }
                bool _e31 = local;
                if (_e31) {
                    float _e32 = most;
                    most = max(_e32, d);
                } else {
                    uint _e34 = wrong;
                    wrong = (_e34 + 1u);
                }
            }
        }
        float _e42 = most;
        b_words[0] = floatBitsToUint(_e42);
        uint _e46 = wrong;
        b_words[1] = _e46;
        return;
    }
    if ((i >= ((j_end1_ + 1u) / 2u))) {
        return;
    }
    float _e56 = b_values[(i * 2u)];
    uint _e59 = word_of(_e56, params.settings.x);
    word = _e59;
    if ((((i * 2u) + 1u) < j_end1_)) {
        uint _e66 = word;
        float _e73 = b_values[((i * 2u) + 1u)];
        uint _e76 = word_of(_e73, params.settings.x);
        word = (_e66 | (_e76 << 16u));
    }
    uint _e82 = word;
    b_words[i] = _e82;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_facts_[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    bool local_1 = false;
    bool local_2 = false;
    uint low = 32768u;
    uint high = 32768u;
    uint i = id_1.x;
    uint count = b_params.counts.x;
    if ((i >= ((count + 1u) / 2u))) {
        return;
    }
    uint _e13 = b_facts_[0];
    float scale_2 = uintBitsToFloat(_e13);
    uint _e17 = b_facts_[2];
    if ((_e17 == 0u)) {
        uint _e24 = b_facts_[3];
        local_1 = (_e24 == count);
    } else {
        local_1 = false;
    }
    bool _e27 = local_1;
    if ((_e27 && (scale_2 > 0.0))) {
        float _e33 = far();
        local_2 = (scale_2 <= _e33);
    } else {
        local_2 = false;
    }
    bool right_1 = local_2;
    if (right_1) {
        float _e45 = b_values[(i * 2u)];
        uint _e46 = word_of(_e45, scale_2);
        low = _e46;
        if ((((i * 2u) + 1u) < count)) {
            float _e58 = b_values[((i * 2u) + 1u)];
            uint _e59 = word_of(_e58, scale_2);
            high = _e59;
        }
    }
    if ((((i * 2u) + 1u) >= count)) {
        high = 0u;
    }
    uint _e68 = low;
    uint _e69 = high;
    b_words[i] = (_e68 | (_e69 << 16u));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(shared float facts_most[64];

)"),
NEMI_COMPUTE_GLSL(R"(shared uint facts_wrong[64];

)"),
NEMI_COMPUTE_GLSL(R"(float scale_for(float largest) {
    return max((largest / 32760.0), uintBitsToFloat(8388608u));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 lane = gl_LocalInvocationID;
    float m = 0.0;
    uint bad = 0u;
    uint k = 0u;
    bool local_3 = false;
    int level = 0;
    Params params = b_params;
    uint own = lane.x;
    uint count = params.counts.x;
    uint k_end2_ = (((count + 63u) - own) / 64u);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e40 = k;
            k = (_e40 + 1u);
        }
        loop_init = false;
        uint _e17 = k;
        if ((_e17 < k_end2_)) {
        } else {
            break;
        }
        {
            uint _e20 = k;
            float d = b_values[(own + (_e20 * 64u))];
            if ((d >= 0.0)) {
                float _e30 = far();
                local_3 = (d <= _e30);
            } else {
                local_3 = false;
            }
            bool _e33 = local_3;
            if (_e33) {
                float _e34 = m;
                m = max(_e34, d);
            } else {
                uint _e36 = bad;
                bad = (_e36 + 1u);
            }
        }
    }
    float _e44 = m;
    facts_most[own] = _e44;
    uint _e47 = bad;
    facts_wrong[own] = _e47;
    memoryBarrierShared();
    barrier();
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e80 = level;
            level = (_e80 + 1);
        }
        loop_init_1 = false;
        int _e51 = level;
        if ((_e51 < 6)) {
        } else {
            break;
        }
        {
            int _e54 = level;
            uint stride = (32u >> uint(uint(_e54)));
            if ((own < stride)) {
                float _e63 = facts_most[own];
                float _e67 = facts_most[(own + stride)];
                facts_most[own] = max(_e63, _e67);
                uint _e73 = facts_wrong[own];
                uint _e77 = facts_wrong[(own + stride)];
                facts_wrong[own] = (_e73 + _e77);
            }
            memoryBarrierShared();
            barrier();
        }
    }
    if ((own == 0u)) {
        float _e88 = facts_most[0];
        float _e89 = scale_for(_e88);
        b_out[0] = floatBitsToUint(_e89);
        b_out[1] = floatBitsToUint(params.settings.x);
        uint _e100 = facts_wrong[0];
        b_out[2] = _e100;
        b_out[3] = count;
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 counts;
    vec4 settings;
};
layout(std430, binding = 0) readonly buffer Block0 { vec2 b_pairs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { float b_values[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(shared float pair_facts_most[64];

)"),
NEMI_COMPUTE_GLSL(R"(shared float pair_facts_widest[64];

)"),
NEMI_COMPUTE_GLSL(R"(shared uint pair_facts_wrong[64];

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 lane_1 = gl_LocalInvocationID;
    float m_1 = 0.0;
    float w = 0.0;
    uint bad_1 = 0u;
    uint k_1 = 0u;
    bool local_4 = false;
    int level_1 = 0;
    bool local_5 = false;
    Params params = b_params;
    uint own = lane_1.x;
    uint count = params.counts.x;
    uint k_end4_ = (((count + 63u) - own) / 64u);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e60 = k_1;
            k_1 = (_e60 + 1u);
        }
        loop_init = false;
        uint _e19 = k_1;
        if ((_e19 < k_end4_)) {
        } else {
            break;
        }
        {
            uint _e21 = k_1;
            uint j_2 = (own + (_e21 * 64u));
            vec2 d = b_pairs[j_2];
            if (((d.x >= 0.0) && (d.y >= d.x))) {
                float _e38 = far();
                local_4 = (d.y < _e38);
            } else {
                local_4 = false;
            }
            bool _e41 = local_4;
            if (_e41) {
                b_values[j_2] = d.y;
                float _e45 = m_1;
                m_1 = max(_e45, d.y);
                float _e48 = w;
                w = max(_e48, (d.y - d.x));
            } else {
                b_values[j_2] = -1.0;
                uint _e56 = bad_1;
                bad_1 = (_e56 + 1u);
            }
        }
    }
    float _e64 = m_1;
    pair_facts_most[own] = _e64;
    float _e67 = w;
    pair_facts_widest[own] = _e67;
    uint _e70 = bad_1;
    pair_facts_wrong[own] = _e70;
    memoryBarrierShared();
    barrier();
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e113 = level_1;
            level_1 = (_e113 + 1);
        }
        loop_init_1 = false;
        int _e74 = level_1;
        if ((_e74 < 6)) {
        } else {
            break;
        }
        {
            int _e77 = level_1;
            uint stride = (32u >> uint(uint(_e77)));
            if ((own < stride)) {
                float _e86 = pair_facts_most[own];
                float _e90 = pair_facts_most[(own + stride)];
                pair_facts_most[own] = max(_e86, _e90);
                float _e96 = pair_facts_widest[own];
                float _e100 = pair_facts_widest[(own + stride)];
                pair_facts_widest[own] = max(_e96, _e100);
                uint _e106 = pair_facts_wrong[own];
                uint _e110 = pair_facts_wrong[(own + stride)];
                pair_facts_wrong[own] = (_e106 + _e110);
            }
            memoryBarrierShared();
            barrier();
        }
    }
    if ((own == 0u)) {
        float _e119 = pair_facts_widest[0];
        float error = (_e119 + params.settings.x);
        float _e127 = pair_facts_most[0];
        float _e128 = scale_for(_e127);
        b_out[0] = floatBitsToUint(_e128);
        b_out[1] = floatBitsToUint(error);
        uint _e137 = pair_facts_wrong[0];
        if ((error >= 0.0)) {
            float _e144 = far();
            local_5 = (error < _e144);
        } else {
            local_5 = false;
        }
        bool _e147 = local_5;
        b_out[2] = (_e137 + (_e147 ? 0u : 1u));
        b_out[3] = count;
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(shared float pack_signed_most[64];

)"),
NEMI_COMPUTE_GLSL(R"(shared float pack_signed_widest[64];

)"),
NEMI_COMPUTE_GLSL(R"(shared uint pack_signed_wrong[64];

)"),
NEMI_COMPUTE_GLSL(R"(bool right_pair(vec2 v) {
    bool local_18 = false;
    bool local_19 = false;
    if ((v.x <= v.y)) {
        float _e8 = far();
        local_18 = (abs(v.x) < _e8);
    } else {
        local_18 = false;
    }
    bool _e11 = local_18;
    if (_e11) {
        float _e16 = far();
        local_19 = (abs(v.y) < _e16);
    } else {
        local_19 = false;
    }
    bool _e19 = local_19;
    return _e19;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint signed_word(vec2 v_1, float scale_1) {
    bool _e2 = right_pair(v_1);
    if (!(_e2)) {
        return 32768u;
    }
    return (uint(int(clamp(roundEven((((v_1.x * 0.5) + (v_1.y * 0.5)) / scale_1)), -32760.0, 32760.0))) & 65535u);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 lane_2 = gl_LocalInvocationID;
    float m_2 = 0.0;
    float w_1 = 0.0;
    uint bad_2 = 0u;
    uint k_2 = 0u;
    int level_2 = 0;
    bool local_6 = false;
    uint n = 0u;
    uint low_1 = 0u;
    uint high_1 = 0u;
    Params params = b_params;
    uint own = lane_2.x;
    uint count = params.counts.x;
    uint k_end6_ = (((count + 63u) - own) / 64u);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e50 = k_2;
            k_2 = (_e50 + 1u);
        }
        loop_init = false;
        uint _e19 = k_2;
        if ((_e19 < k_end6_)) {
        } else {
            break;
        }
        {
            uint _e22 = k_2;
            vec2 v_2 = b_pairs[(own + (_e22 * 64u))];
            bool _e28 = right_pair(v_2);
            if (_e28) {
                float _e29 = m_2;
                m_2 = max(_e29, max(abs(v_2.x), abs(v_2.y)));
                float _e36 = w_1;
                w_1 = max(_e36, abs(((v_2.y * 0.5) - (v_2.x * 0.5))));
            } else {
                uint _e46 = bad_2;
                bad_2 = (_e46 + 1u);
            }
        }
    }
    float _e54 = m_2;
    pack_signed_most[own] = _e54;
    float _e57 = w_1;
    pack_signed_widest[own] = _e57;
    uint _e60 = bad_2;
    pack_signed_wrong[own] = _e60;
    memoryBarrierShared();
    barrier();
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e103 = level_2;
            level_2 = (_e103 + 1);
        }
        loop_init_1 = false;
        int _e64 = level_2;
        if ((_e64 < 6)) {
        } else {
            break;
        }
        {
            int _e67 = level_2;
            uint stride = (32u >> uint(uint(_e67)));
            if ((own < stride)) {
                float _e76 = pack_signed_most[own];
                float _e80 = pack_signed_most[(own + stride)];
                pack_signed_most[own] = max(_e76, _e80);
                float _e86 = pack_signed_widest[own];
                float _e90 = pack_signed_widest[(own + stride)];
                pack_signed_widest[own] = max(_e86, _e90);
                uint _e96 = pack_signed_wrong[own];
                uint _e100 = pack_signed_wrong[(own + stride)];
                pack_signed_wrong[own] = (_e96 + _e100);
            }
            memoryBarrierShared();
            barrier();
        }
    }
    float _e107 = pack_signed_most[0];
    float _e108 = scale_for(_e107);
    float _e111 = pack_signed_widest[0];
    float error = ((_e111 + (2.0 * _e108)) + params.settings.x);
    if ((error >= 0.0)) {
        float _e122 = far();
        local_6 = (error < _e122);
    } else {
        local_6 = false;
    }
    bool right_1 = local_6;
    uint all_ = ((count + 1u) / 2u);
    uint n_end8_ = (((all_ + 63u) - own) / 64u);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            uint _e174 = n;
            n = (_e174 + 1u);
        }
        loop_init_2 = false;
        uint _e137 = n;
        if ((_e137 < n_end8_)) {
        } else {
            break;
        }
        {
            uint _e139 = n;
            uint k_3 = (own + (_e139 * 64u));
            low_1 = 32768u;
            high_1 = 32768u;
            if (right_1) {
                vec2 _e151 = b_pairs[(k_3 * 2u)];
                uint _e152 = signed_word(_e151, _e108);
                low_1 = _e152;
                if ((((k_3 * 2u) + 1u) < count)) {
                    vec2 _e164 = b_pairs[((k_3 * 2u) + 1u)];
                    uint _e165 = signed_word(_e164, _e108);
                    high_1 = _e165;
                }
            }
            uint _e168 = low_1;
            uint _e169 = high_1;
            b_words[k_3] = (_e168 | (_e169 << 16u));
        }
    }
    if ((own == 0u)) {
        b_out[0] = floatBitsToUint(_e108);
        b_out[1] = floatBitsToUint(error);
        uint _e188 = pack_signed_wrong[0];
        b_out[2] = (right_1 ? _e188 : count);
        b_out[3] = count;
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Page {
    uvec4 a;
    uvec4 b;
    uvec4 c;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_words[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_facts_[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_pages[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Page b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool known(uint half_) {
    return (half_ <= 32767u);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    uint making = 2u;
    uint ready = 1u;
    bool local_7 = false;
    bool local_8 = false;
    bool local_9 = false;
    bool local_10 = false;
    bool local_11 = false;
    bool local_12 = false;
    bool local_13 = false;
    bool local_14 = false;
    bool local_15 = false;
    bool right = false;
    uint j_1 = 0u;
    bool local_16 = false;
    bool local_17 = false;
    Page params = b_params;
    uint count = params.a.z;
    if (((((id_2.x != 0u) || (params.a.x >= params.a.w)) || (count == 0u)) || (count > 42875u))) {
        return;
    }
    uint at = (params.a.x * 8u);
    uint _e31 = b_pages[at];
    if (!((_e31 != params.a.y))) {
        uint _e42 = b_pages[(at + 1u)];
        local_7 = (_e42 != params.b.x);
    } else {
        local_7 = true;
    }
    bool _e47 = local_7;
    if (!(_e47)) {
        uint _e55 = b_pages[(at + 2u)];
        local_8 = (_e55 != params.b.y);
    } else {
        local_8 = true;
    }
    bool _e60 = local_8;
    if (!(_e60)) {
        uint _e68 = b_pages[(at + 6u)];
        local_9 = (_e68 != params.b.z);
    } else {
        local_9 = true;
    }
    bool _e73 = local_9;
    if (!(_e73)) {
        uint _e81 = b_pages[(at + 7u)];
        local_10 = (_e81 != params.b.w);
    } else {
        local_10 = true;
    }
    bool _e86 = local_10;
    if (!(_e86)) {
        uint _e94 = b_pages[(at + 3u)];
        uint _e95 = making;
        local_11 = (_e94 != _e95);
    } else {
        local_11 = true;
    }
    bool _e98 = local_11;
    if (_e98) {
        return;
    }
    uint j_end9_ = ((count + 1u) / 2u);
    if (((params.c.x > params.c.y) || (j_end9_ > (params.c.y - params.c.x)))) {
        return;
    }
    uint _e117 = b_facts_[0];
    float scale_2 = uintBitsToFloat(_e117);
    uint _e121 = b_facts_[1];
    float error = uintBitsToFloat(_e121);
    float bound = (error + (scale_2 * 2.0));
    uint _e128 = b_facts_[2];
    if ((_e128 == 0u)) {
        uint _e135 = b_facts_[3];
        local_12 = (_e135 == count);
    } else {
        local_12 = false;
    }
    bool _e138 = local_12;
    if ((_e138 && (scale_2 > 0.0))) {
        float _e144 = far();
        local_13 = (scale_2 <= _e144);
    } else {
        local_13 = false;
    }
    bool _e147 = local_13;
    if ((_e147 && (error >= 0.0))) {
        float _e153 = far();
        local_14 = (error <= _e153);
    } else {
        local_14 = false;
    }
    bool _e156 = local_14;
    if ((_e156 && (bound >= error))) {
        float _e161 = far();
        local_15 = (bound <= _e161);
    } else {
        local_15 = false;
    }
    bool _e164 = local_15;
    right = _e164;
    bool _e166 = right;
    if (_e166) {
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                uint _e203 = j_1;
                j_1 = (_e203 + 1u);
            }
            loop_init = false;
            uint _e169 = j_1;
            if ((_e169 < j_end9_)) {
            } else {
                break;
            }
            {
                uint _e174 = j_1;
                uint w_2 = b_words[(params.c.x + _e174)];
                bool _e180 = known((w_2 & 65535u));
                if (!(!(_e180))) {
                    uint _e185 = j_1;
                    if ((((_e185 * 2u) + 1u) < count)) {
                        bool _e195 = known((w_2 >> 16u));
                        local_17 = !(_e195);
                    } else {
                        local_17 = false;
                    }
                    bool _e198 = local_17;
                    local_16 = _e198;
                } else {
                    local_16 = true;
                }
                bool _e200 = local_16;
                if (_e200) {
                    right = false;
                    break;
                }
            }
        }
    }
    bool _e205 = right;
    if (!(_e205)) {
        b_pages[(at + 3u)] = 0u;
        return;
    }
    b_pages[(at + 4u)] = floatBitsToUint(scale_2);
    b_pages[(at + 5u)] = floatBitsToUint(bound);
    uint _e226 = ready;
    b_pages[(at + 3u)] = _e226;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool known(uint half_) {
    {
        return ((half_ <= 32760u) || (half_ >= 32776u));
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    uint making = 2u;
    uint ready = 1u;
    bool local_7 = false;
    bool local_8 = false;
    bool local_9 = false;
    bool local_10 = false;
    bool local_11 = false;
    bool local_12 = false;
    bool local_13 = false;
    bool local_14 = false;
    bool local_15 = false;
    bool right = false;
    uint j_1 = 0u;
    bool local_16 = false;
    bool local_17 = false;
    Page params = b_params;
    uint count = params.a.z;
    if (((((id_2.x != 0u) || (params.a.x >= params.a.w)) || (count == 0u)) || (count > 42875u))) {
        return;
    }
    uint at = (params.a.x * 8u);
    {
        making = 4u;
        ready = 5u;
    }
    uint _e32 = b_pages[at];
    if (!((_e32 != params.a.y))) {
        uint _e43 = b_pages[(at + 1u)];
        local_7 = (_e43 != params.b.x);
    } else {
        local_7 = true;
    }
    bool _e48 = local_7;
    if (!(_e48)) {
        uint _e56 = b_pages[(at + 2u)];
        local_8 = (_e56 != params.b.y);
    } else {
        local_8 = true;
    }
    bool _e61 = local_8;
    if (!(_e61)) {
        uint _e69 = b_pages[(at + 6u)];
        local_9 = (_e69 != params.b.z);
    } else {
        local_9 = true;
    }
    bool _e74 = local_9;
    if (!(_e74)) {
        uint _e82 = b_pages[(at + 7u)];
        local_10 = (_e82 != params.b.w);
    } else {
        local_10 = true;
    }
    bool _e87 = local_10;
    if (!(_e87)) {
        uint _e95 = b_pages[(at + 3u)];
        uint _e96 = making;
        local_11 = (_e95 != _e96);
    } else {
        local_11 = true;
    }
    bool _e99 = local_11;
    if (_e99) {
        return;
    }
    uint j_end9_ = ((count + 1u) / 2u);
    if (((params.c.x > params.c.y) || (j_end9_ > (params.c.y - params.c.x)))) {
        return;
    }
    uint _e118 = b_facts_[0];
    float scale_2 = uintBitsToFloat(_e118);
    uint _e122 = b_facts_[1];
    float error = uintBitsToFloat(_e122);
    float bound = (error + (scale_2 * 2.0));
    uint _e129 = b_facts_[2];
    if ((_e129 == 0u)) {
        uint _e136 = b_facts_[3];
        local_12 = (_e136 == count);
    } else {
        local_12 = false;
    }
    bool _e139 = local_12;
    if ((_e139 && (scale_2 > 0.0))) {
        float _e145 = far();
        local_13 = (scale_2 <= _e145);
    } else {
        local_13 = false;
    }
    bool _e148 = local_13;
    if ((_e148 && (error >= 0.0))) {
        float _e154 = far();
        local_14 = (error <= _e154);
    } else {
        local_14 = false;
    }
    bool _e157 = local_14;
    if ((_e157 && (bound >= error))) {
        float _e162 = far();
        local_15 = (bound <= _e162);
    } else {
        local_15 = false;
    }
    bool _e165 = local_15;
    right = _e165;
    bool _e167 = right;
    if (_e167) {
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                uint _e204 = j_1;
                j_1 = (_e204 + 1u);
            }
            loop_init = false;
            uint _e170 = j_1;
            if ((_e170 < j_end9_)) {
            } else {
                break;
            }
            {
                uint _e175 = j_1;
                uint w_2 = b_words[(params.c.x + _e175)];
                bool _e181 = known((w_2 & 65535u));
                if (!(!(_e181))) {
                    uint _e186 = j_1;
                    if ((((_e186 * 2u) + 1u) < count)) {
                        bool _e196 = known((w_2 >> 16u));
                        local_17 = !(_e196);
                    } else {
                        local_17 = false;
                    }
                    bool _e199 = local_17;
                    local_16 = _e199;
                } else {
                    local_16 = true;
                }
                bool _e201 = local_16;
                if (_e201) {
                    right = false;
                    break;
                }
            }
        }
    }
    bool _e206 = right;
    if (!(_e206)) {
        b_pages[(at + 3u)] = 0u;
        return;
    }
    b_pages[(at + 4u)] = floatBitsToUint(scale_2);
    b_pages[(at + 5u)] = floatBitsToUint(bound);
    uint _e227 = ready;
    b_pages[(at + 3u)] = _e227;
    return;
}

)")};

inline Kernel packValues() {
    return {joined(kMetal, {0, 1, 2, 3, 4}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6}), 2};
}

inline Kernel packWithFacts() {
    return {joined(kMetal, {0, 1, 2, 3, 5}),
            joined(kGlsl, {0, 1, 2, 7, 3, 4, 5, 8}), 3};
}

inline Kernel facts() {
    return {joined(kMetal, {0, 1, 2, 6, 7}),
            joined(kGlsl, {0, 1, 9, 10, 11, 3, 4, 12, 13}), 2};
}

inline Kernel pairFacts() {
    return {joined(kMetal, {0, 1, 2, 6, 8}),
            joined(kGlsl, {0, 14, 15, 16, 17, 18, 19, 3, 4, 12, 20}), 3};
}

inline Kernel packSigned() {
    return {joined(kMetal, {0, 1, 2, 9, 6, 10, 11}),
            joined(kGlsl, {0, 14, 2, 16, 21, 22, 23, 3, 4, 12, 24, 25, 26}), 3};
}

inline Kernel publish() {
    return {joined(kMetal, {0, 12, 2, 13, 14}),
            joined(kGlsl, {0, 27, 28, 29, 30, 4, 31, 32}), 3};
}

inline Kernel publishSigned() {
    return {joined(kMetal, {0, 12, 2, 15, 16}),
            joined(kGlsl, {0, 27, 28, 29, 30, 4, 33, 34}), 3};
}

} // namespace nemi::compute::field_words
