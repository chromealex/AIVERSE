// Made by tools/fledge/shaders.py from vivid.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::vivid {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Point {
    float4 position;
    float4 normal;
    float4 tangent;
};

)"),
NEMI_MSL_SOURCE(R"(struct Change {
    uint4 vertex_;
    float4 position;
    float4 normal;
    float4 tangent;
};

)"),
NEMI_MSL_SOURCE(R"(struct MorphParams {
    uint4 count;
    uint4 normalized;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 direction(float3 v, bool wanted) {
    float square = dot(v, v);
    return select(v, v / sqrt(max(square, 1e-30f)), wanted && (square > 1e-30f));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Point* base [[buffer(0)]], const device Change* changes [[buffer(1)]], const device uint* offsets [[buffer(2)]], const device uint2* links [[buffer(3)]], const device float* weights [[buffer(4)]], device Point* moved [[buffer(5)]], constant MorphParams& params [[buffer(8)]]) {
    uint v = id.x;
    if (v >= params.count.x) {
        return;
    }
    float3 position = base[v].position.xyz;
    float3 normal = base[v].normal.xyz;
    float3 tangent = base[v].tangent.xyz;
    uint end = min(offsets[v + 1u], params.count.w);
    for (uint i = offsets[v], i_end1 = end; i < i_end1; i++) {
        uint2 link = links[i];
        if ((link.x >= params.count.y) || (link.y >= params.count.z)) {
            continue;
        }
        float weight = weights[link.x];
        if (weight == 0.0f) {
            continue;
        }
        position = position + changes[link.y].position.xyz * weight;
        normal = normal + changes[link.y].normal.xyz * weight;
        tangent = tangent + changes[link.y].tangent.xyz * weight;
    }
    bool wanted = params.normalized.x != 0u;
    moved[v] = Point{float4(position, 0.0f), float4(direction(normal, wanted), 0.0f), float4(direction(tangent, wanted), 0.0f)};
}

)"),
NEMI_MSL_SOURCE(R"(struct PackParams {
    uint4 count;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void put_buf0(device uint* packed, uint at, float4 v) {
    packed[at] = as_type<uint>(v.x);
    packed[at + 1u] = as_type<uint>(v.y);
    packed[at + 2u] = as_type<uint>(v.z);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* original [[buffer(0)]], const device Point* moved [[buffer(1)]], device uint* packed [[buffer(2)]], constant PackParams& params [[buffer(8)]]) {
    uint v = id.x;
    if (v >= params.count.x) {
        return;
    }
    uint at = v * 15u;
    for (int i = 0, i_end1 = 15; i < i_end1; i++) {
        packed[at + uint(i)] = original[at + uint(i)];
    }
    put_buf0(packed, at, moved[v].position);
    put_buf0(packed, at + 3u, moved[v].normal);
    put_buf0(packed, at + 8u, moved[v].tangent);
}

)"),
NEMI_MSL_SOURCE(R"(struct Skin {
    uint4 joints;
    float4 weights;
};

)"),
NEMI_MSL_SOURCE(R"(struct Rows {
    float4 x;
    float4 y;
    float4 z;
};

)"),
NEMI_MSL_SOURCE(R"(struct Placed {
    float3 at;
    bool good;
};

)"),
NEMI_MSL_SOURCE(R"(struct SculptParams {
    uint4 count;
    float4x4 world;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Placed placed_buf1(const device uint* source, const device Skin* skins, const device Rows* joints, uint vertex_, uint4 count, float4x4 world) {
    if (vertex_ >= count.y) {
        return Placed{float3(0.0f), false};
    }
    uint at = vertex_ * 15u;
    float4 bind = float4(as_type<float>(source[at]), as_type<float>(source[at + 1u]), as_type<float>(source[at + 2u]), 1.0f);
    if (count.z == 0u) {
        return Placed{(world * bind).xyz, true};
    }
    float4 weights = skins[vertex_].weights / max(dot(skins[vertex_].weights, float4(1.0f)), 1e-5f);
    float4 x = float4(0.0f);
    float4 y = float4(0.0f);
    float4 z = float4(0.0f);
    for (int k = 0, k_end1 = 4; k < k_end1; k++) {
        float weight = weights[k];
        if (weight <= 0.0f) {
            continue;
        }
        uint joint = skins[vertex_].joints[k];
        if (joint >= count.w) {
            return Placed{float3(0.0f), false};
        }
        x = x + joints[joint].x * weight;
        y = y + joints[joint].y * weight;
        z = z + joints[joint].z * weight;
    }
    return Placed{(world * float4(dot(x, bind), dot(y, bind), dot(z, bind), 1.0f)).xyz, true};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* source [[buffer(0)]], const device uint2* corners [[buffer(1)]], const device Skin* skins [[buffer(2)]], const device Rows* joints [[buffer(3)]], device uint* out [[buffer(4)]], constant SculptParams& params [[buffer(8)]]) {
    if (id.x >= params.count.x) {
        return;
    }
    uint2 corner = corners[id.x];
    Placed p = placed_buf1(source, skins, joints, corner.x, params.count, params.world);
    if (!p.good) {
        return;
    }
    put_buf0(out, id.x * 4u, float4(p.at, 0.0f));
    out[(id.x * 4u) + 3u] = corner.y;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* source [[buffer(0)]], const device uint2* corners [[buffer(1)]], const device Skin* skins [[buffer(2)]], const device Rows* joints [[buffer(3)]], device uint* out [[buffer(4)]], const device float4* masks [[buffer(5)]], constant SculptParams& params [[buffer(8)]]) {
    if (id.x >= params.count.x) {
        return;
    }
    uint2 corner = corners[id.x];
    Placed p = placed_buf1(source, skins, joints, corner.x, params.count, params.world);
    if (!p.good) {
        return;
    }
    uint at = id.x * 8u;
    put_buf0(out, at, float4(p.at, 0.0f));
    out[at + 3u] = corner.y;
    put_buf0(out, at + 4u, masks[corner.x]);
    out[at + 7u] = as_type<uint>(masks[corner.x].w);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Point {
    vec4 position;
    vec4 normal;
    vec4 tangent;
};
struct Change {
    uvec4 vertex;
    vec4 position;
    vec4 normal;
    vec4 tangent;
};
struct MorphParams {
    uvec4 count;
    uvec4 normalized;
};
layout(std430, binding = 0) readonly buffer Block0 { Point b_base[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Change b_changes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_offsets[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { uvec2 b_links[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) readonly buffer Block4 { float b_weights[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) buffer Block5 { Point b_moved[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { MorphParams b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(vec3 direction(vec3 v, bool wanted) {
    float square = dot(v, v);
    return ((wanted && (square > 1e-30)) ? (v / vec3(sqrt(max(square, 1e-30)))) : v);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec3 position = vec3(0.0);
    vec3 normal = vec3(0.0);
    vec3 tangent = vec3(0.0);
    uint i = 0u;
    MorphParams params = b_params;
    uint v_4 = id.x;
    if ((v_4 >= params.count.x)) {
        return;
    }
    vec4 _e10 = b_base[v_4].position;
    position = _e10.xyz;
    vec4 _e16 = b_base[v_4].normal;
    normal = _e16.xyz;
    vec4 _e22 = b_base[v_4].tangent;
    tangent = _e22.xyz;
    uint _e29 = b_offsets[(v_4 + 1u)];
    uint i_end1_ = min(_e29, params.count.w);
    uint _e35 = b_offsets[v_4];
    i = _e35;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e86 = i;
            i = (_e86 + 1u);
        }
        loop_init = false;
        uint _e37 = i;
        if ((_e37 < i_end1_)) {
        } else {
            break;
        }
        {
            uint _e40 = i;
            uvec2 link = b_links[_e40];
            if (((link.x >= params.count.y) || (link.y >= params.count.z))) {
                continue;
            }
            float weight = b_weights[link.x];
            if ((weight == 0.0)) {
                continue;
            }
            vec3 _e58 = position;
            vec4 _e63 = b_changes[link.y].position;
            position = (_e58 + (_e63.xyz * weight));
            vec3 _e67 = normal;
            vec4 _e72 = b_changes[link.y].normal;
            normal = (_e67 + (_e72.xyz * weight));
            vec3 _e76 = tangent;
            vec4 _e81 = b_changes[link.y].tangent;
            tangent = (_e76 + (_e81.xyz * weight));
        }
    }
    bool wanted_1 = (params.normalized.x != 0u);
    vec3 _e94 = position;
    vec3 _e97 = normal;
    vec3 _e98 = direction(_e97, wanted_1);
    vec3 _e101 = tangent;
    vec3 _e102 = direction(_e101, wanted_1);
    b_moved[v_4] = Point(vec4(_e94, 0.0), vec4(_e98, 0.0), vec4(_e102, 0.0));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Point {
    vec4 position;
    vec4 normal;
    vec4 tangent;
};
struct PackParams {
    uvec4 count;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_original[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Point b_moved[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_packed[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { PackParams b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void put_buf0_(uint at, vec4 v_1) {
    b_packed[at] = floatBitsToUint(v_1.x);
    b_packed[(at + 1u)] = floatBitsToUint(v_1.y);
    b_packed[(at + 2u)] = floatBitsToUint(v_1.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    int i_1 = 0;
    uint v_4 = id_1.x;
    uint _e5 = b_params.count.x;
    if ((v_4 >= _e5)) {
        return;
    }
    uint at_3 = (v_4 * 15u);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e26 = i_1;
            i_1 = (_e26 + 1);
        }
        loop_init = false;
        int _e12 = i_1;
        if ((_e12 < 15)) {
        } else {
            break;
        }
        {
            int _e15 = i_1;
            int _e20 = i_1;
            uint _e24 = b_original[(at_3 + uint(_e20))];
            b_packed[(at_3 + uint(_e15))] = _e24;
        }
    }
    vec4 _e31 = b_moved[v_4].position;
    put_buf0_(at_3, _e31);
    vec4 _e37 = b_moved[v_4].normal;
    put_buf0_((at_3 + 3u), _e37);
    vec4 _e43 = b_moved[v_4].tangent;
    put_buf0_((at_3 + 8u), _e43);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Skin {
    uvec4 joints;
    vec4 weights;
};
struct Rows {
    vec4 x;
    vec4 y;
    vec4 z;
};
struct Placed {
    vec3 at;
    bool good;
};
struct SculptParams {
    uvec4 count;
    mat4x4 world;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_source[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec2 b_corners[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { Skin b_skins[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { Rows b_joints[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { SculptParams b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void put_buf0_res(uint at_1, vec4 v_2) {
    b_out[at_1] = floatBitsToUint(v_2.x);
    b_out[(at_1 + 1u)] = floatBitsToUint(v_2.y);
    b_out[(at_1 + 2u)] = floatBitsToUint(v_2.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(Placed placed_buf1_(uint vertex, uvec4 count, mat4x4 world) {
    vec4 x = vec4(0.0);
    vec4 y = vec4(0.0);
    vec4 z = vec4(0.0);
    int k = 0;
    if ((vertex >= count.y)) {
        return Placed(vec3(0.0), false);
    }
    uint at_3 = (vertex * 15u);
    uint _e13 = b_source[at_3];
    uint _e19 = b_source[(at_3 + 1u)];
    uint _e25 = b_source[(at_3 + 2u)];
    vec4 bind = vec4(uintBitsToFloat(_e13), uintBitsToFloat(_e19), uintBitsToFloat(_e25), 1.0);
    if ((count.z == 0u)) {
        return Placed((world * bind).xyz, true);
    }
    vec4 _e39 = b_skins[vertex].weights;
    vec4 _e43 = b_skins[vertex].weights;
    vec4 weights = (_e39 / vec4(max(dot(_e43, vec4(1.0)), 1e-5)));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e103 = k;
            k = (_e103 + 1);
        }
        loop_init = false;
        int _e63 = k;
        if ((_e63 < 4)) {
        } else {
            break;
        }
        {
            int _e65 = k;
            float weight = weights[_e65];
            if ((weight <= 0.0)) {
                continue;
            }
            int _e72 = k;
            uint joint = b_skins[vertex].joints[_e72];
            if ((joint >= count.w)) {
                return Placed(vec3(0.0), false);
            }
            vec4 _e81 = x;
            vec4 _e85 = b_joints[joint].x;
            x = (_e81 + (_e85 * weight));
            vec4 _e88 = y;
            vec4 _e92 = b_joints[joint].y;
            y = (_e88 + (_e92 * weight));
            vec4 _e95 = z;
            vec4 _e99 = b_joints[joint].z;
            z = (_e95 + (_e99 * weight));
        }
    }
    vec4 _e105 = x;
    vec4 _e107 = y;
    vec4 _e109 = z;
    return Placed((world * vec4(dot(_e105, bind), dot(_e107, bind), dot(_e109, bind), 1.0)).xyz, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    SculptParams params = b_params;
    if ((id_2.x >= params.count.x)) {
        return;
    }
    uvec2 corner = b_corners[id_2.x];
    Placed _e14 = placed_buf1_(corner.x, params.count, params.world);
    if (!(_e14.good)) {
        return;
    }
    put_buf0_res((id_2.x * 4u), vec4(_e14.at, 0.0));
    b_out[((id_2.x * 4u) + 3u)] = corner.y;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) readonly buffer Block5 { vec4 b_masks[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void put_buf0_res_res(uint at_2, vec4 v_3) {
    b_out[at_2] = floatBitsToUint(v_3.x);
    b_out[(at_2 + 1u)] = floatBitsToUint(v_3.y);
    b_out[(at_2 + 2u)] = floatBitsToUint(v_3.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(Placed placed_buf1_res(uint vertex_1, uvec4 count_1, mat4x4 world_1) {
    vec4 x_1 = vec4(0.0);
    vec4 y_1 = vec4(0.0);
    vec4 z_1 = vec4(0.0);
    int k_1 = 0;
    if ((vertex_1 >= count_1.y)) {
        return Placed(vec3(0.0), false);
    }
    uint at_3 = (vertex_1 * 15u);
    uint _e13 = b_source[at_3];
    uint _e19 = b_source[(at_3 + 1u)];
    uint _e25 = b_source[(at_3 + 2u)];
    vec4 bind = vec4(uintBitsToFloat(_e13), uintBitsToFloat(_e19), uintBitsToFloat(_e25), 1.0);
    if ((count_1.z == 0u)) {
        return Placed((world_1 * bind).xyz, true);
    }
    vec4 _e39 = b_skins[vertex_1].weights;
    vec4 _e43 = b_skins[vertex_1].weights;
    vec4 weights = (_e39 / vec4(max(dot(_e43, vec4(1.0)), 1e-5)));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e103 = k_1;
            k_1 = (_e103 + 1);
        }
        loop_init = false;
        int _e63 = k_1;
        if ((_e63 < 4)) {
        } else {
            break;
        }
        {
            int _e65 = k_1;
            float weight = weights[_e65];
            if ((weight <= 0.0)) {
                continue;
            }
            int _e72 = k_1;
            uint joint = b_skins[vertex_1].joints[_e72];
            if ((joint >= count_1.w)) {
                return Placed(vec3(0.0), false);
            }
            vec4 _e81 = x_1;
            vec4 _e85 = b_joints[joint].x;
            x_1 = (_e81 + (_e85 * weight));
            vec4 _e88 = y_1;
            vec4 _e92 = b_joints[joint].y;
            y_1 = (_e88 + (_e92 * weight));
            vec4 _e95 = z_1;
            vec4 _e99 = b_joints[joint].z;
            z_1 = (_e95 + (_e99 * weight));
        }
    }
    vec4 _e105 = x_1;
    vec4 _e107 = y_1;
    vec4 _e109 = z_1;
    return Placed((world_1 * vec4(dot(_e105, bind), dot(_e107, bind), dot(_e109, bind), 1.0)).xyz, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    SculptParams params = b_params;
    if ((id_3.x >= params.count.x)) {
        return;
    }
    uvec2 corner = b_corners[id_3.x];
    Placed _e14 = placed_buf1_res(corner.x, params.count, params.world);
    if (!(_e14.good)) {
        return;
    }
    uint at_4 = (id_3.x * 8u);
    put_buf0_res_res(at_4, vec4(_e14.at, 0.0));
    b_out[(at_4 + 3u)] = corner.y;
    vec4 _e33 = b_masks[corner.x];
    put_buf0_res_res((at_4 + 4u), _e33);
    float _e42 = b_masks[corner.x].w;
    b_out[(at_4 + 7u)] = floatBitsToUint(_e42);
    return;
}

)")};

inline Kernel morph() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}), 6};
}

inline Kernel packVertices() {
    return {joined(kMetal, {0, 1, 6, 7, 8}),
            joined(kGlsl, {0, 10, 11, 12, 13, 14, 15}), 3};
}

inline Kernel sculptCorners() {
    return {joined(kMetal, {0, 9, 10, 11, 12, 7, 13, 14}),
            joined(kGlsl, {0, 16, 17, 18, 19, 20, 21, 22, 23, 24}), 5};
}

inline Kernel sculptMaskedCorners() {
    return {joined(kMetal, {0, 9, 10, 11, 12, 7, 13, 15}),
            joined(kGlsl, {0, 16, 17, 18, 19, 20, 25, 21, 26, 27, 28}), 6};
}

} // namespace nemi::compute::vivid
