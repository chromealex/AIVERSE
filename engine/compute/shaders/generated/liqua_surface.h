// Made by tools/fledge/shaders.py from liqua_surface.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::liqua_surface {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 size_;
    float4 origin;
    float level_;
    uint particles;
    uint2 unused;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* particles [[buffer(0)]], device float4* field [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.size_.w) {
        return;
    }
    uint nx = params.size_.x;
    uint ny = params.size_.y;
    float3 at = params.origin.xyz + float3(float(i % nx), float((i / nx) % ny), float(i / (nx * ny))) * params.origin.w;
    float4 sum = float4(0.0f);
    for (int k = 0, k_end1 = int(params.particles); k < k_end1; k++) {
        float4 particle = particles[2 * k];
        float4 speed = particles[2 * k + 1];
        float3 v = speed.xyz * speed.w;
        float v2 = dot(v, v);
        float longer = 1.0f + min(3.0f, v2);
        float3 axis = v * rsqrt(max(1.0f, v2 / 3.0f));
        float3 d = at - particle.xyz;
        float3 slope = (d - axis * (dot(axis, d) / longer)) * (1.0f / (particle.w * particle.w));
        float w = max(0.0f, 1.0f - dot(d, slope));
        float scale = w * w * rsqrt(longer);
        sum = sum + float4(slope * (6.0f * scale), scale * w);
    }
    field[i] = sum;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint corner(uint k, uint nx, uint ny) {
    return ((k & 1u) + (((k >> 1) & 1u) * nx)) + (((k >> 2) * nx) * ny);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* field [[buffer(0)]], const device uint* cases [[buffer(1)]], device float4* vertices [[buffer(2)]], device uint* out [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.size_.w) {
        return;
    }
    uint nx = params.size_.x;
    uint ny = params.size_.y;
    float level_ = params.level_;
    uint3 cell = uint3(i % nx, (i / nx) % ny, i / (nx * ny));
    float3 start = params.origin.xyz + float3(float3(cell)) * params.origin.w;
    float4 a = field[i];
    bool inner = true;
    for (int axis = 0, axis_end1 = 3; axis < axis_end1; axis++) {
        uint to = ((i * 3u) + uint(axis)) * 2u;
        vertices[to] = float4(0.0f);
        vertices[to + 1u] = float4(0.0f);
        if ((cell[axis] + 1u) >= params.size_[axis]) {
            inner = false;
            continue;
        }
        float4 b = field[i + corner(uint(1) << uint(axis), nx, ny)];
        if ((a.w >= level_) == (b.w >= level_)) {
            continue;
        }
        float t = (level_ - a.w) / (b.w - a.w);
        uint3 next = uint3(cell.x + select(uint(0), uint(1), axis == 0), cell.y + select(uint(0), uint(1), axis == 1), cell.z + select(uint(0), uint(1), axis == 2));
        float3 end = params.origin.xyz + float3(float3(next)) * params.origin.w;
        float3 slope = a.xyz + (b.xyz - a.xyz) * t;
        float l = length(slope);
        float3 normal = float3(0.0f, 1.0f, 0.0f);
        if (l > 1e-8f) {
            normal = slope / l;
        }
        vertices[to] = float4(start + (end - start) * t, 1.0f);
        vertices[to + 1u] = float4(normal, 0.0f);
    }
    uint at = i * 31u;
    for (int j = 0, j_end2 = 31; j < j_end2; j++) {
        out[at + uint(j)] = 0u;
    }
    if (!inner) {
        return;
    }
    uint code = uint(0);
    for (int k = 0, k_end3 = 8; k < k_end3; k++) {
        if (field[i + corner(uint(k), nx, ny)].w >= level_) {
            code = code | (uint(1) << uint(k));
        }
    }
    uint row = code * 11u;
    uint count = min(cases[row], uint(10));
    out[at] = count;
    for (int k = 0, k_end4 = (int(count) * 3); k < k_end4; k++) {
        uint edge = (cases[(row + 1u) + uint(k / 3)] >> (4u * (uint(k) % 3u))) & 15u;
        uint q = edge & 3u;
        uint low = q;
        if (edge < 4u) {
            low = 2u * q;
        } else if (edge < 8u) {
            low = (q & 1u) + (4u * (q >> 1));
        }
        out[(at + uint(k)) + 1u] = ((i + corner(low, nx, ny)) * 3u) + edge / 4u;
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* edges [[buffer(0)]], const device uint* cells [[buffer(1)]], device uint* vertices [[buffer(2)]], device uint* indices [[buffer(3)]], constant uint4& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.x) {
        return;
    }
    for (int k = 0, k_end1 = 3; k < k_end1; k++) {
        uint v = (i * 3u) + uint(k);
        for (int j = 0, j_end2 = 3; j < j_end2; j++) {
            vertices[(7u * v) + uint(j)] = as_type<uint>(edges[v * 2u][j]);
            vertices[((7u * v) + 3u) + uint(j)] = as_type<uint>(edges[(v * 2u) + 1u][j]);
        }
        vertices[(7u * v) + 6u] = params.y;
    }
    for (int j = 0, j_end3 = 30; j < j_end3; j++) {
        indices[(30u * i) + uint(j)] = cells[((31u * i) + 1u) + uint(j)];
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 size;
    vec4 origin;
    float level;
    uint particles;
    uvec2 unused;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_particles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { vec4 b_field[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec4 sum = vec4(0.0);
    int k = 0;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.size.w)) {
        return;
    }
    uint nx_1 = params.size.x;
    uint ny_1 = params.size.y;
    uint _e15 = (i / nx_1);
    vec3 at = (params.origin.xyz + (vec3(float((i - nx_1 * (i / nx_1))), float((_e15 - ny_1 * (_e15 / ny_1))), float((i / (nx_1 * ny_1)))) * params.origin.w));
    int k_end1_ = int(params.particles);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e91 = k;
            k = (_e91 + 1);
        }
        loop_init = false;
        int _e33 = k;
        if ((_e33 < k_end1_)) {
        } else {
            break;
        }
        {
            int _e36 = k;
            vec4 particle = b_particles[(2 * _e36)];
            int _e42 = k;
            vec4 speed = b_particles[((2 * _e42) + 1)];
            vec3 v = (speed.xyz * speed.w);
            float v2_ = dot(v, v);
            float longer = (1.0 + min(3.0, v2_));
            vec3 axis_1 = (v * inversesqrt(max(1.0, (v2_ / 3.0))));
            vec3 d = (at - particle.xyz);
            vec3 slope = ((d - (axis_1 * (dot(axis_1, d) / longer))) * (1.0 / (particle.w * particle.w)));
            float w = max(0.0, (1.0 - dot(d, slope)));
            float scale = ((w * w) * inversesqrt(longer));
            vec4 _e83 = sum;
            sum = (_e83 + vec4((slope * (6.0 * scale)), (scale * w)));
        }
    }
    vec4 _e95 = sum;
    b_field[i] = _e95;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 size;
    vec4 origin;
    float level;
    uint particles;
    uvec2 unused;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_field[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_cases[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { vec4 b_vertices[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(uint corner(uint k_4, uint nx, uint ny) {
    return (((k_4 & 1u) + (((k_4 >> 1u) & 1u) * nx)) + (((k_4 >> 2u) * nx) * ny));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    bool inner = true;
    int axis = 0;
    vec3 normal = vec3(0.0);
    int j = 0;
    uint code = 0u;
    int k_1 = 0;
    int k_2 = 0;
    uint low = 0u;
    Params params = b_params;
    uint i = id_1.x;
    if ((i >= params.size.w)) {
        return;
    }
    uint nx_1 = params.size.x;
    uint ny_1 = params.size.y;
    float level = params.level;
    uint _e13 = (i / nx_1);
    uvec3 cell = uvec3((i - nx_1 * (i / nx_1)), (_e13 - ny_1 * (_e13 / ny_1)), (i / (nx_1 * ny_1)));
    vec3 start = (params.origin.xyz + (vec3(vec3(cell)) * params.origin.w));
    vec4 a = b_field[i];
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e147 = axis;
            axis = (_e147 + 1);
        }
        loop_init = false;
        int _e34 = axis;
        if ((_e34 < 3)) {
        } else {
            break;
        }
        {
            int _e38 = axis;
            uint to = (((i * 3u) + uint(_e38)) * 2u);
            b_vertices[to] = vec4(0.0);
            b_vertices[(to + 1u)] = vec4(0.0);
            int _e53 = axis;
            int _e58 = axis;
            if (((cell[_e53] + 1u) >= params.size[_e58])) {
                inner = false;
                continue;
            }
            int _e64 = axis;
            uint _e68 = corner((1u << uint(uint(_e64))), nx_1, ny_1);
            vec4 b = b_field[(i + _e68)];
            if (((a.w >= level) == (b.w >= level))) {
                continue;
            }
            float t = ((level - a.w) / (b.w - a.w));
            int _e86 = axis;
            int _e94 = axis;
            int _e102 = axis;
            uvec3 next = uvec3((cell.x + ((_e86 == 0) ? 1u : 0u)), (cell.y + ((_e94 == 1) ? 1u : 0u)), (cell.z + ((_e102 == 2) ? 1u : 0u)));
            vec3 end = (params.origin.xyz + (vec3(vec3(next)) * params.origin.w));
            vec3 slope = (a.xyz + ((b.xyz - a.xyz) * t));
            float l = length(slope);
            normal = vec3(0.0, 1.0, 0.0);
            if ((l > 1e-8)) {
                normal = (slope / vec3(l));
            }
            b_vertices[to] = vec4((start + ((end - start) * t)), 1.0);
            vec3 _e143 = normal;
            b_vertices[(to + 1u)] = vec4(_e143, 0.0);
        }
    }
    uint at = (i * 31u);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e163 = j;
            j = (_e163 + 1);
        }
        loop_init_1 = false;
        int _e154 = j;
        if ((_e154 < 31)) {
        } else {
            break;
        }
        {
            int _e157 = j;
            b_out[(at + uint(_e157))] = 0u;
        }
    }
    bool _e165 = inner;
    if (!(_e165)) {
        return;
    }
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e191 = k_1;
            k_1 = (_e191 + 1);
        }
        loop_init_2 = false;
        int _e172 = k_1;
        if ((_e172 < 8)) {
        } else {
            break;
        }
        {
            int _e175 = k_1;
            uint _e177 = corner(uint(_e175), nx_1, ny_1);
            float _e181 = b_field[(i + _e177)].w;
            if ((_e181 >= level)) {
                uint _e183 = code;
                int _e185 = k_1;
                code = (_e183 | (1u << uint(uint(_e185))));
            }
        }
    }
    uint _e193 = code;
    uint row = (_e193 * 11u);
    uint _e198 = b_cases[row];
    uint count = min(_e198, 10u);
    b_out[at] = count;
    int k_end5_ = (int(count) * 3);
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e262 = k_2;
            k_2 = (_e262 + 1);
        }
        loop_init_3 = false;
        int _e208 = k_2;
        if ((_e208 < k_end5_)) {
        } else {
            break;
        }
        {
            int _e213 = k_2;
            uint _e219 = b_cases[((row + 1u) + uint((_e213 / 3)))];
            int _e221 = k_2;
            uint _e222 = uint(_e221);
            uint edge = ((_e219 >> uint((4u * (_e222 - 3u * (_e222 / 3u))))) & 15u);
            uint q = (edge & 3u);
            low = q;
            if ((edge < 4u)) {
                low = (2u * q);
            } else {
                if ((edge < 8u)) {
                    low = ((q & 1u) + (4u * (q >> 1u)));
                }
            }
            int _e247 = k_2;
            uint _e253 = low;
            uint _e254 = corner(_e253, nx_1, ny_1);
            b_out[((at + uint(_e247)) + 1u)] = (((i + _e254) * 3u) + (edge / 4u));
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 0) readonly buffer Block0 { vec4 b_edges[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_cells[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_vertices[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_indices[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { uvec4 b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    int k_3 = 0;
    int j_1 = 0;
    int j_2 = 0;
    uint i = id_2.x;
    uint _e4 = b_params.x;
    if ((i >= _e4)) {
        return;
    }
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e68 = k_3;
            k_3 = (_e68 + 1);
        }
        loop_init = false;
        int _e9 = k_3;
        if ((_e9 < 3)) {
        } else {
            break;
        }
        {
            int _e13 = k_3;
            uint v = ((i * 3u) + uint(_e13));
            j_1 = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e56 = j_1;
                    j_1 = (_e56 + 1);
                }
                loop_init_1 = false;
                int _e19 = j_1;
                if ((_e19 < 3)) {
                } else {
                    break;
                }
                {
                    int _e24 = j_1;
                    int _e32 = j_1;
                    float _e34 = b_edges[(v * 2u)][_e32];
                    b_vertices[((7u * v) + uint(_e24))] = floatBitsToUint(_e34);
                    int _e41 = j_1;
                    int _e51 = j_1;
                    float _e53 = b_edges[((v * 2u) + 1u)][_e51];
                    b_vertices[(((7u * v) + 3u) + uint(_e41))] = floatBitsToUint(_e53);
                }
            }
            uint _e66 = b_params.y;
            b_vertices[((7u * v) + 6u)] = _e66;
        }
    }
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e93 = j_2;
            j_2 = (_e93 + 1);
        }
        loop_init_2 = false;
        int _e73 = j_2;
        if ((_e73 < 30)) {
        } else {
            break;
        }
        {
            int _e78 = j_2;
            int _e87 = j_2;
            uint _e91 = b_cells[(((31u * i) + 1u) + uint(_e87))];
            b_indices[((30u * i) + uint(_e78))] = _e91;
        }
    }
    return;
}

)")};

inline Kernel amount() {
    return {joined(kMetal, {0, 1, 2}),
            joined(kGlsl, {0, 1, 2, 3, 4}), 2};
}

inline Kernel triangles() {
    return {joined(kMetal, {0, 1, 3, 4}),
            joined(kGlsl, {0, 5, 6, 7, 8, 3, 9, 10}), 4};
}

inline Kernel toDraw() {
    return {joined(kMetal, {0, 5}),
            joined(kGlsl, {0, 11, 12, 13, 14, 15, 16}), 4};
}

} // namespace nemi::compute::liqua_surface
