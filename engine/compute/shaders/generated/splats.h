// Made by tools/fledge/shaders.py from splats.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::splats {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Splat {
    float4 a;
    float4 b;
    float4 c;
};

)"),
NEMI_MSL_SOURCE(R"(struct Light {
    float4 probe;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Splat* splats [[buffer(0)]], const device float4* colours [[buffer(1)]], device float4* out [[buffer(2)]], constant Light& params [[buffer(8)]]) {
    uint i = id.x;
    uint lanes = params.info.y;
    if (i >= lanes) {
        return;
    }
    float4 all_ = float4(0.0f);
    float4 mx = float4(0.0f);
    float4 my = float4(0.0f);
    float4 mz = float4(0.0f);
    uint k = i;
    while (k < params.info.x) {
        Splat s = splats[k];
        float3 colour = colours[k].xyz;
        k = k + lanes;
        float dx = s.a.x - params.probe.x;
        float dy = s.a.y - params.probe.y;
        float dz = s.a.z - params.probe.z;
        float d2 = dx * dx + dy * dy + dz * dz;
        if (!(d2 > 1e-8f)) {
            continue;
        }
        float r = (s.c.x + s.c.y + s.c.z) * (1.0f / 3.0f);
        float w = min(s.a.w * 3.1415927f * r * r / d2, 2.0f * 3.1415927f);
        float inverse = 1.0f / sqrt(d2);
        float3 way = float3(dx * inverse, dy * inverse, dz * inverse);
        float3 part = colour * w;
        all_ = all_ + float4(part, w);
        mx = mx + float4(part * way.x, 0.0f);
        my = my + float4(part * way.y, 0.0f);
        mz = mz + float4(part * way.z, 0.0f);
    }
    out[i * 4u] = all_;
    out[(i * 4u) + 1u] = mx;
    out[(i * 4u) + 2u] = my;
    out[(i * 4u) + 3u] = mz;
}

)"),
NEMI_MSL_SOURCE(R"(struct Grid {
    float4 frame;
    float4 shape;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Splat* splats [[buffer(0)]], device atomic_uint* top [[buffer(1)]], device atomic_uint* count [[buffer(2)]], constant Grid& params [[buffer(8)]]) {
    if (id.x >= params.info.x) {
        return;
    }
    Splat s = splats[id.x];
    if (!(s.a.w >= params.shape.x)) {
        return;
    }
    float x = floor((s.a.x - params.frame.x) * params.frame.z);
    float z = floor((s.a.z - params.frame.y) * params.frame.z);
    if (!((((x >= 0.0f) && (z >= 0.0f)) && (x < float(params.info.y))) && (z < float(params.info.z)))) {
        return;
    }
    float4 q = s.b;
    float n2 = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
    if (!(n2 > 0.0f)) {
        return;
    }
    float r0 = 2.0f * (q.x * q.y + q.w * q.z) / n2 * s.c.x;
    float r1 = (1.0f - 2.0f * (q.x * q.x + q.z * q.z) / n2) * s.c.y;
    float r2 = 2.0f * (q.y * q.z - q.w * q.x) / n2 * s.c.z;
    float high = sqrt(r0 * r0 + r1 * r1 + r2 * r2);
    float mm = floor((s.a.y + params.shape.y * high - params.frame.w) * 1000.0f + 0.5f);
    uint cell = (uint(z) * params.info.y) + uint(x);
    atomic_fetch_max_explicit(&top[int(cell)], uint(clamp(mm, 0.0f, 2000000000.0f)) + 1u, memory_order_relaxed);
    atomic_fetch_add_explicit(&count[int(cell)], 1u, memory_order_relaxed);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Splat {
    vec4 a;
    vec4 b;
    vec4 c;
};
struct Light {
    vec4 probe;
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { Splat b_splats[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { vec4 b_colours[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { vec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Light b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec4 all_ = vec4(0.0);
    vec4 mx = vec4(0.0);
    vec4 my = vec4(0.0);
    vec4 mz = vec4(0.0);
    uint k = 0u;
    Light params = b_params;
    uint i = id.x;
    uint lanes = params.info.y;
    if ((i >= lanes)) {
        return;
    }
    k = i;
    while(true) {
        uint _e20 = k;
        if ((_e20 < params.info.x)) {
        } else {
            break;
        }
        {
            uint _e25 = k;
            Splat s = b_splats[_e25];
            uint _e29 = k;
            vec4 _e31 = b_colours[_e29];
            vec3 colour = _e31.xyz;
            uint _e33 = k;
            k = (_e33 + lanes);
            float dx = (s.a.x - params.probe.x);
            float dy = (s.a.y - params.probe.y);
            float dz = (s.a.z - params.probe.z);
            float d2_ = (((dx * dx) + (dy * dy)) + (dz * dz));
            if (!((d2_ > 1e-8))) {
                continue;
            }
            float r = (((s.c.x + s.c.y) + s.c.z) * 0.33333334);
            float w = min(((((s.a.w * 3.1415927) * r) * r) / d2_), 6.2831855);
            float inverse_ = (1.0 / sqrt(d2_));
            vec3 way = vec3((dx * inverse_), (dy * inverse_), (dz * inverse_));
            vec3 part = (colour * w);
            vec4 _e85 = all_;
            all_ = (_e85 + vec4(part, w));
            vec4 _e88 = mx;
            mx = (_e88 + vec4((part * way.x), 0.0));
            vec4 _e94 = my;
            my = (_e94 + vec4((part * way.y), 0.0));
            vec4 _e100 = mz;
            mz = (_e100 + vec4((part * way.z), 0.0));
        }
    }
    vec4 _e110 = all_;
    b_out[(i * 4u)] = _e110;
    vec4 _e117 = mx;
    b_out[((i * 4u) + 1u)] = _e117;
    vec4 _e124 = my;
    b_out[((i * 4u) + 2u)] = _e124;
    vec4 _e131 = mz;
    b_out[((i * 4u) + 3u)] = _e131;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Splat {
    vec4 a;
    vec4 b;
    vec4 c;
};
struct Grid {
    vec4 frame;
    vec4 shape;
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { Splat b_splats[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_top[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_count[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Grid b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    Grid params = b_params;
    if ((id_1.x >= params.info.x)) {
        return;
    }
    Splat s = b_splats[id_1.x];
    if (!((s.a.w >= params.shape.x))) {
        return;
    }
    float x = floor(((s.a.x - params.frame.x) * params.frame.z));
    float z = floor(((s.a.z - params.frame.y) * params.frame.z));
    if (!(((((x >= 0.0) && (z >= 0.0)) && (x < float(params.info.y))) && (z < float(params.info.z))))) {
        return;
    }
    vec4 q = s.b;
    float n2_ = ((((q.x * q.x) + (q.y * q.y)) + (q.z * q.z)) + (q.w * q.w));
    if (!((n2_ > 0.0))) {
        return;
    }
    float r0_ = (((2.0 * ((q.x * q.y) + (q.w * q.z))) / n2_) * s.c.x);
    float r1_ = ((1.0 - ((2.0 * ((q.x * q.x) + (q.z * q.z))) / n2_)) * s.c.y);
    float r2_ = (((2.0 * ((q.y * q.z) - (q.w * q.x))) / n2_) * s.c.z);
    float high = sqrt((((r0_ * r0_) + (r1_ * r1_)) + (r2_ * r2_)));
    float mm = floor(((((s.a.y + (params.shape.y * high)) - params.frame.w) * 1000.0) + 0.5));
    uint cell = ((uint(z) * params.info.y) + uint(x));
    uint _e146 = atomicMax(b_top[int(cell)], (uint(clamp(mm, 0.0, 2000000000.0)) + 1u));
    uint _e151 = atomicAdd(b_count[int(cell)], 1u);
    return;
}

)")};

inline Kernel light() {
    return {joined(kMetal, {0, 1, 2, 3}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5}), 3};
}

inline Kernel cells() {
    return {joined(kMetal, {0, 1, 4, 5}),
            joined(kGlsl, {0, 6, 7, 8, 9, 10}), 3};
}

} // namespace nemi::compute::splats
