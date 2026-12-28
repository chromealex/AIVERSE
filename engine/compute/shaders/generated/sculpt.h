// Made by tools/fledge/shaders.py from sculpt.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::sculpt {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    float4 center;
    float4 normal;
    float4 extra;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool on_side(uint sides, int axis, float a) {
    uint side = (sides >> (2u * uint(axis))) & 3u;
    return !(((side == 1u) && (!(a >= 0.0f))) || ((side == 2u) && (!(a < 0.0f))));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* before [[buffer(0)]], const device uint* starts [[buffer(1)]], const device uint* neighbours [[buffer(2)]], device float4* after [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    float4 v = before[i];
    uint brush = params.info.y;
    after[i] = v;
    if (brush >= 4u) {
        float kept = 0.0f;
        if (brush == 4u) {
            kept = 1.0f - v.w;
        }
        after[i] = float4(v.xyz, kept);
        return;
    }
    if (((!on_side(params.info.z, 0, v.x)) || (!on_side(params.info.z, 1, v.y))) || (!on_side(params.info.z, 2, v.z))) {
        return;
    }
    float radius = params.center.w;
    float3 d = v.xyz - params.center.xyz;
    float d2 = dot(d, d);
    if (!(d2 < radius * radius)) {
        return;
    }
    float q = 1.0f - d2 / (radius * radius);
    float force = params.normal.w * q * q;
    float way = params.extra.x;
    float3 normal = params.normal.xyz;
    if (brush == 3u) {
        after[i] = float4(v.xyz, clamp(v.w + way * force, 0.0f, 1.0f));
        return;
    }
    float w = force * (1.0f - v.w);
    if (brush == 0u) {
        after[i] = float4(v.xyz + normal * (way * w * radius * 0.1f), v.w);
    } else if (brush == 2u) {
        after[i] = float4(v.xyz - normal * (dot(d, normal) * w), v.w);
    } else {
        uint first = starts[i];
        uint end = starts[i + 1u];
        if (first == end) {
            return;
        }
        float3 sum = float3(0.0f);
        for (int k = int(first), k_end1 = int(end); k < k_end1; k++) {
            sum = sum + before[neighbours[k]].xyz;
        }
        after[i] = float4(v.xyz + (sum * (1.0f / float(end - first)) - v.xyz) * w, v.w);
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    vec4 center;
    vec4 normal;
    vec4 extra;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_before[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_starts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_neighbours[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { vec4 b_after[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool on_side(uint sides, int axis, float a) {
    uint side = ((sides >> uint((2u * uint(axis)))) & 3u);
    return !((((side == 1u) && !((a >= 0.0))) || ((side == 2u) && !((a < 0.0)))));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    float kept = 0.0;
    bool local = false;
    bool local_1 = false;
    vec3 sum = vec3(0.0);
    int k = 0;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.x)) {
        return;
    }
    vec4 v = b_before[i];
    uint brush = params.info.y;
    b_after[i] = v;
    if ((brush >= 4u)) {
        if ((brush == 4u)) {
            kept = (1.0 - v.w);
        }
        float _e26 = kept;
        b_after[i] = vec4(v.xyz, _e26);
        return;
    }
    bool _e32 = on_side(params.info.z, 0, v.x);
    if (!(!(_e32))) {
        bool _e41 = on_side(params.info.z, 1, v.y);
        local = !(_e41);
    } else {
        local = true;
    }
    bool _e44 = local;
    if (!(_e44)) {
        bool _e52 = on_side(params.info.z, 2, v.z);
        local_1 = !(_e52);
    } else {
        local_1 = true;
    }
    bool _e55 = local_1;
    if (_e55) {
        return;
    }
    float radius = params.center.w;
    vec3 d = (v.xyz - params.center.xyz);
    float d2_ = dot(d, d);
    if (!((d2_ < (radius * radius)))) {
        return;
    }
    float q = (1.0 - (d2_ / (radius * radius)));
    float force = ((params.normal.w * q) * q);
    float way = params.extra.x;
    vec3 normal = params.normal.xyz;
    if ((brush == 3u)) {
        b_after[i] = vec4(v.xyz, clamp((v.w + (way * force)), 0.0, 1.0));
        return;
    }
    float w = (force * (1.0 - v.w));
    if ((brush == 0u)) {
        b_after[i] = vec4((v.xyz + (normal * (((way * w) * radius) * 0.1))), v.w);
        return;
    } else {
        if ((brush == 2u)) {
            b_after[i] = vec4((v.xyz - (normal * (dot(d, normal) * w))), v.w);
            return;
        } else {
            uint first = b_starts[i];
            uint end = b_starts[(i + 1u)];
            if ((first == end)) {
                return;
            }
            int k_end1_ = int(end);
            k = int(first);
            bool loop_init = true;
            while(true) {
                if (!loop_init) {
                    int _e146 = k;
                    k = (_e146 + 1);
                }
                loop_init = false;
                int _e133 = k;
                if ((_e133 < k_end1_)) {
                } else {
                    break;
                }
                {
                    vec3 _e135 = sum;
                    int _e138 = k;
                    uint _e140 = b_neighbours[_e138];
                    vec4 _e142 = b_before[_e140];
                    sum = (_e135 + _e142.xyz);
                }
            }
            vec3 _e151 = sum;
            b_after[i] = vec4((v.xyz + (((_e151 * (1.0 / float((end - first)))) - v.xyz) * w)), v.w);
            return;
        }
    }
}

)")};

inline Kernel touch() {
    return {joined(kMetal, {0, 1, 2, 3}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7}), 4};
}

} // namespace nemi::compute::sculpt
