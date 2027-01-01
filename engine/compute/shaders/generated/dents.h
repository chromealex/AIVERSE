// Made by tools/fledge/shaders.py from dents.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::dents {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint vertices;
    uint pushes;
    uint unused0;
    uint unused1;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* vertices [[buffer(0)]], const device float4* pushes [[buffer(1)]], device float4* moved [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.vertices) {
        return;
    }
    uint at = 3u * id.x;
    float3 place = vertices[at].xyz;
    float3 tangent = vertices[at + 1u].xyz;
    float3 bitangent = vertices[at + 2u].xyz;
    float3 p = place;
    float3 t = tangent;
    float3 b = bitangent;
    for (int n = 0, n_end1 = int(params.pushes); n < n_end1; n++) {
        float4 center = pushes[2 * n];
        float3 push = pushes[2 * n + 1].xyz;
        float3 d = place - center.xyz;
        float inverse = 1.0f / (center.w * center.w);
        float weight = max(0.0f, 1.0f - dot(d, d) * inverse);
        p = p + push * (weight * weight);
        float3 slope = d * ((-4.0f) * weight * inverse);
        t = t + push * dot(slope, tangent);
        b = b + push * dot(slope, bitangent);
    }
    moved[at] = float4(p, 1.0f);
    moved[at + 1u] = float4(t, 0.0f);
    moved[at + 2u] = float4(b, 0.0f);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uint vertices;
    uint pushes;
    uint unused0_;
    uint unused1_;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_vertices[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { vec4 b_pushes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { vec4 b_moved[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec3 p = vec3(0.0);
    vec3 t = vec3(0.0);
    vec3 b = vec3(0.0);
    int n = 0;
    Params params = b_params;
    if ((id.x >= params.vertices)) {
        return;
    }
    uint at = (3u * id.x);
    vec4 _e11 = b_vertices[at];
    vec3 place = _e11.xyz;
    vec4 _e17 = b_vertices[(at + 1u)];
    vec3 tangent = _e17.xyz;
    vec4 _e23 = b_vertices[(at + 2u)];
    vec3 bitangent = _e23.xyz;
    p = place;
    t = tangent;
    b = bitangent;
    int n_end1_ = int(params.pushes);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e79 = n;
            n = (_e79 + 1);
        }
        loop_init = false;
        int _e32 = n;
        if ((_e32 < n_end1_)) {
        } else {
            break;
        }
        {
            int _e35 = n;
            vec4 center = b_pushes[(2 * _e35)];
            int _e41 = n;
            vec4 _e47 = b_pushes[((2 * _e41) + 1)];
            vec3 push = _e47.xyz;
            vec3 d = (place - center.xyz);
            float inverse_ = (1.0 / (center.w * center.w));
            float weight = max(0.0, (1.0 - (dot(d, d) * inverse_)));
            vec3 _e62 = p;
            p = (_e62 + (push * (weight * weight)));
            vec3 slope = (d * ((-4.0 * weight) * inverse_));
            vec3 _e70 = t;
            t = (_e70 + (push * dot(slope, tangent)));
            vec3 _e74 = b;
            b = (_e74 + (push * dot(slope, bitangent)));
        }
    }
    vec3 _e83 = p;
    b_moved[at] = vec4(_e83, 1.0);
    vec3 _e90 = t;
    b_moved[(at + 1u)] = vec4(_e90, 0.0);
    vec3 _e97 = b;
    b_moved[(at + 2u)] = vec4(_e97, 0.0);
    return;
}

)")};

inline Kernel pushPoints() {
    return {joined(kMetal, {0, 1, 2}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5}), 3};
}

} // namespace nemi::compute::dents
