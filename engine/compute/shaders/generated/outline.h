// Made by tools/fledge/shaders.py from outline.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::outline {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* vertices [[buffer(0)]], const device uint* is_smooth [[buffer(1)]], const device float4* profile [[buffer(2)]], device float4* places [[buffer(3)]], device float4* normals_before [[buffer(4)]], device float4* normals_after [[buffer(5)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.z) {
        return;
    }
    uint v = i % params.info.x;
    float4 ring = profile[i / params.info.x];
    float4 place = vertices[v * 2u];
    float4 normals = vertices[(v * 2u) + 1u];
    float2 before = normals.xy;
    float2 after = normals.zw;
    if (is_smooth[v] != 0u) {
        float2 sum = before + after;
        float l = sqrt(sum.x * sum.x + sum.y * sum.y);
        float scale = 0.0f;
        if (l > 1e-12f) {
            scale = 1.0f / l;
        }
        before = sum * scale;
        after = before;
    }
    places[i] = float4(place.xy * (1.0f - ring.x) + place.zw * ring.x, ring.y, 0.0f);
    normals_before[i] = float4(before * ring.z, ring.w, 0.0f);
    normals_after[i] = float4(after * ring.z, ring.w, 0.0f);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_vertices[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_is_smooth[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { vec4 b_profile[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { vec4 b_places[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { vec4 b_normals_before[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) buffer Block5 { vec4 b_normals_after[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec2 before = vec2(0.0);
    vec2 after = vec2(0.0);
    float scale = 0.0;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.z)) {
        return;
    }
    uint _e8 = params.info.x;
    uint v = (i - _e8 * (i / _e8));
    vec4 ring = b_profile[(i / params.info.x)];
    vec4 place = b_vertices[(v * 2u)];
    vec4 normals = b_vertices[((v * 2u) + 1u)];
    before = normals.xy;
    after = normals.zw;
    uint _e34 = b_is_smooth[v];
    if ((_e34 != 0u)) {
        vec2 _e37 = before;
        vec2 _e38 = after;
        vec2 sum = (_e37 + _e38);
        float l = sqrt(((sum.x * sum.x) + (sum.y * sum.y)));
        if ((l > 1e-12)) {
            scale = (1.0 / l);
        }
        float _e54 = scale;
        before = (sum * _e54);
        vec2 _e56 = before;
        after = _e56;
    }
    b_places[i] = vec4(((place.xy * (1.0 - ring.x)) + (place.zw * ring.x)), ring.y, 0.0);
    vec2 _e73 = before;
    b_normals_before[i] = vec4((_e73 * ring.z), ring.w, 0.0);
    vec2 _e81 = after;
    b_normals_after[i] = vec4((_e81 * ring.z), ring.w, 0.0);
    return;
}

)")};

inline Kernel rings() {
    return {joined(kMetal, {0, 1, 2}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8}), 6};
}

} // namespace nemi::compute::outline
