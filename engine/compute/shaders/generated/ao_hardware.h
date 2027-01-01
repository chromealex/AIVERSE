// Made by tools/fledge/shaders.py from ao_hardware.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::ao_hardware {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Triangle {
    float4 a;
    float4 b;
    float4 c;
};

)"),
NEMI_MSL_SOURCE(R"(struct Counts {
    uint4 count;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool finite(float x) {
    return (as_type<uint>(x) & 2147483647u) <= 2139095039u;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Triangle* triangles [[buffer(0)]], device uint* indices [[buffer(1)]], device uint* right [[buffer(2)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (((i >= params.count.y) || (params.count.x >= params.count.z)) || (i >= (params.count.z - params.count.x))) {
        return;
    }
    uint j = params.count.x + i;
    S1_Triangle t = triangles[j];
    float area = length(cross(t.b.xyz - t.a.xyz, t.c.xyz - t.a.xyz));
    right[j] = select(uint(0), uint(1), ((((t.a.w == 1.0f) && (t.b.w == 1.0f)) && (t.c.w == 1.0f)) && (area > 0.0f)) && finite(area));
    for (uint k = 0u, k_end1 = uint(3); k < k_end1; k++) {
        indices[(j * 3u) + k] = (i * 3u) + k;
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* from [[buffer(0)]], device uint* to [[buffer(1)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.count.y) {
        return;
    }
    uint right = uint(1);
    for (uint j = (i * 128u), j_end1 = min((i * 128u) + 128u, params.count.x); j < j_end1; j++) {
        if (from[j] != 1u) {
            right = 0u;
        }
    }
    to[i] = right;
}

)"),
NEMI_MSL_SOURCE(R"(struct S1_Ray {
    float4 from;
    float4 way;
};

)"),
NEMI_MSL_SOURCE(R"(struct Hit {
    float4 place;
    uint4 status;
};

)"),
NEMI_MSL_SOURCE(R"(struct Limits {
    uint4 count;
    float4 settings;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool within(float3 v, float limit) {
    return ((abs(v.x) <= limit) && (abs(v.y) <= limit)) && (abs(v.z) <= limit);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool right_ray(S1_Ray r) {
    float long_ = length(r.way.xyz);
    return (((((long_ > 0.999f) && (long_ < 1.001f)) && (r.way.w >= 0.0f)) && (r.from.w > r.way.w)) && (r.from.w <= 1000000.0f)) && within(r.from.xyz, 1000000.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool inside(Hit h, S1_Ray r, float error, float edge) {
    float u = h.place.y;
    float v = h.place.z;
    float w = 1.0f - u - v;
    return (((((((h.place.x > r.way.w + error) && (h.place.x < r.from.w - error)) && (u > edge)) && (v > edge)) && (w > edge)) && (u <= 1.0f)) && (v <= 1.0f)) && (w <= 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Ray* rays [[buffer(0)]], const device Hit* hits [[buffer(1)]], device S1_Ray* results [[buffer(2)]], constant Limits& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.count.x) {
        return;
    }
    S1_Ray r = rays[i];
    Hit h = hits[i];
    S1_Ray out = S1_Ray{float4(0.0f), float4(0.0f)};
    if (((((((h.status.x == 1u) && (h.status.w == 0u)) && (h.status.y != 0u)) && (h.status.y <= params.count.y)) && (h.status.z < params.count.z)) && right_ray(r)) && inside(h, r, params.settings.x, params.settings.y)) {
        float hit = h.place.x;
        float cut = hit + max(4.0f * params.settings.x, 0.0001f * max(1.0f, abs(hit)));
        if (((cut > hit) && (cut < r.from.w)) && (cut - r.way.w < 0.9f * (r.from.w - r.way.w))) {
            out = S1_Ray{float4(r.from.xyz, cut), r.way};
        }
    }
    results[i] = out;
}

)"),
NEMI_MSL_SOURCE(R"(struct S1_Evidence {
    float4 distance_;
    uint4 validity;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Ray* rays [[buffer(0)]], const device Hit* hits [[buffer(1)]], const device S1_Evidence* reference [[buffer(2)]], const device uint* right [[buffer(3)]], device S1_Evidence* results [[buffer(4)]], constant Limits& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.count.x) {
        return;
    }
    results[i] = S1_Evidence{float4(0.0f), uint4(0u)};
    S1_Ray r = rays[i];
    Hit h = hits[i];
    S1_Evidence e = reference[i];
    if ((((((right[0] != 1u) || (!right_ray(r))) || (e.validity.x != 1u)) || (e.validity.w != 0u)) || (e.validity.y > 1u)) || (h.status.w != 0u)) {
        return;
    }
    bool hit = e.validity.y == 1u;
    if (hit && ((e.validity.z != 1u) || (!((e.distance_.x >= r.way.w) && (e.distance_.x <= r.from.w))))) {
        return;
    }
    if ((!hit) && (e.validity.z != 0u)) {
        return;
    }
    bool same = false;
    bool comparable = false;
    if (((h.status.x == 2u) && (h.status.y == 0u)) && (h.status.z == 0u)) {
        comparable = true;
        same = !hit;
    }
    if (((((h.status.x == 1u) && (h.status.y > 0u)) && (h.status.y <= params.count.y)) && (h.status.z < params.count.z)) && inside(h, r, params.settings.x, params.settings.z)) {
        comparable = true;
        same = hit && (abs(h.place.x - e.distance_.x) <= params.settings.y);
    }
    if (same) {
        results[i] = e;
    } else if (comparable) {
        results[i] = S1_Evidence{float4(0.0f), uint4(0u, 0u, 0u, 1u)};
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 four_buf0(const device uint* words, uint j) {
    return uint4(words[j * 4u], words[(j * 4u) + 1u], words[(j * 4u) + 2u], words[(j * 4u) + 3u]);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* words [[buffer(0)]], device uint4* results [[buffer(1)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.count.y) {
        return;
    }
    uint4 sum = uint4(0u);
    for (uint j = (i * 128u), j_end1 = min((i * 128u) + 128u, params.count.x); j < j_end1; j++) {
        if (params.count.z == 0u) {
            uint v = words[j];
            if (v < 4u) {
                int once_4605_0 = int(v);
                sum[once_4605_0] = sum[once_4605_0] + 1u;
            }
        } else {
            sum = sum + four_buf0(words, j);
        }
    }
    results[i] = sum;
    if (params.count.y == 1u) {
        results[1] = uint4(params.count.w, 0u, 0u, 0u);
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* words [[buffer(0)]], device uint4* results [[buffer(1)]], const device uint* right [[buffer(2)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.count.y) {
        return;
    }
    uint4 sum = uint4(0u);
    for (uint j = (i * 128u), j_end1 = min((i * 128u) + 128u, params.count.x); j < j_end1; j++) {
        if (params.count.z != 0u) {
            sum = sum + four_buf0(words, j);
            continue;
        }
        uint4 v = four_buf0(words, (j * 2u) + 1u);
        if (v.w != 0u) {
            sum.z = sum.z + 1u;
        } else if (((v.x == 1u) && (v.y == 1u)) && (v.z == 1u)) {
            sum.x = sum.x + 1u;
        } else if (((v.x == 1u) && (v.y == 0u)) && (v.z == 0u)) {
            sum.y = sum.y + 1u;
        } else {
            sum.w = sum.w + 1u;
        }
    }
    results[i] = sum;
    if (params.count.y == 1u) {
        results[1] = uint4(right[0], params.count.w, 0u, 0u);
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
};
struct Counts {
    uvec4 count;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Triangle b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_indices[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_right[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Counts b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    bool local = false;
    uint k = 0u;
    Counts params = b_params;
    uint i = id.x;
    if ((((i >= params.count.y) || (params.count.x >= params.count.z)) || (i >= (params.count.z - params.count.x)))) {
        return;
    }
    uint j_5 = (params.count.x + i);
    S1_Triangle t = b_triangles[j_5];
    float x_1_ = length(cross((t.b.xyz - t.a.xyz), (t.c.xyz - t.a.xyz)));
    if (((((t.a.w == 1.0) && (t.b.w == 1.0)) && (t.c.w == 1.0)) && (x_1_ > 0.0))) {
        local = ((floatBitsToUint(x_1_) & 2147483647u) <= 2139095039u);
    } else {
        local = false;
    }
    bool _e67 = local;
    b_right[j_5] = (_e67 ? 1u : 0u);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e85 = k;
            k = (_e85 + 1u);
        }
        loop_init = false;
        uint _e72 = k;
        if ((_e72 < 3u)) {
        } else {
            break;
        }
        {
            uint _e77 = k;
            uint _e82 = k;
            b_indices[((j_5 * 3u) + _e77)] = ((i * 3u) + _e82);
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Counts {
    uvec4 count;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_from[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_to[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint right = 1u;
    uint j = 0u;
    Counts params = b_params;
    uint i = id_1.x;
    if ((i >= params.count.y)) {
        return;
    }
    uint j_end3_ = min(((i * 128u) + 128u), params.count.x);
    j = (i * 128u);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e29 = j;
            j = (_e29 + 1u);
        }
        loop_init = false;
        uint _e19 = j;
        if ((_e19 < j_end3_)) {
        } else {
            break;
        }
        {
            uint _e22 = j;
            uint _e24 = b_from[_e22];
            if ((_e24 != 1u)) {
                right = 0u;
            }
        }
    }
    uint _e33 = right;
    b_to[i] = _e33;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Ray {
    vec4 from;
    vec4 way;
};
struct Hit {
    vec4 place;
    uvec4 status;
};
struct Limits {
    uvec4 count;
    vec4 settings;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Ray b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Hit b_hits[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { S1_Ray b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Limits b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool right_ray(S1_Ray r) {
    bool local_8 = false;
    float long_ = length(r.way.xyz);
    vec3 v_4_ = r.from.xyz;
    if ((((((long_ > 0.999) && (long_ < 1.001)) && (r.way.w >= 0.0)) && (r.from.w > r.way.w)) && (r.from.w <= 1000000.0))) {
        local_8 = (((abs(v_4_.x) <= 1000000.0) && (abs(v_4_.y) <= 1000000.0)) && (abs(v_4_.z) <= 1000000.0));
    } else {
        local_8 = false;
    }
    bool _e42 = local_8;
    return _e42;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool inside(Hit h, S1_Ray r_1, float error, float edge) {
    float u = h.place.y;
    float v = h.place.z;
    float w = ((1.0 - u) - v);
    return ((((((((h.place.x > (r_1.way.w + error)) && (h.place.x < (r_1.from.w - error))) && (u > edge)) && (v > edge)) && (w > edge)) && (u <= 1.0)) && (v <= 1.0)) && (w <= 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    S1_Ray out_ = S1_Ray(vec4(0.0), vec4(0.0));
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    Limits params = b_params;
    uint i = id_2.x;
    if ((i >= params.count.x)) {
        return;
    }
    S1_Ray r_2 = b_rays[i];
    Hit h_1 = b_hits[i];
    if ((((((h_1.status.x == 1u) && (h_1.status.w == 0u)) && (h_1.status.y != 0u)) && (h_1.status.y <= params.count.y)) && (h_1.status.z < params.count.z))) {
        bool _e47 = right_ray(r_2);
        local_1 = _e47;
    } else {
        local_1 = false;
    }
    bool _e49 = local_1;
    if (_e49) {
        bool _e56 = inside(h_1, r_2, params.settings.x, params.settings.y);
        local_2 = _e56;
    } else {
        local_2 = false;
    }
    bool _e58 = local_2;
    if (_e58) {
        float hit = h_1.place.x;
        float cut = (hit + max((4.0 * params.settings.x), (0.0001 * max(1.0, abs(hit)))));
        if (((cut > hit) && (cut < r_2.from.w))) {
            local_3 = ((cut - r_2.way.w) < (0.9 * (r_2.from.w - r_2.way.w)));
        } else {
            local_3 = false;
        }
        bool _e91 = local_3;
        if (_e91) {
            out_ = S1_Ray(vec4(r_2.from.xyz, cut), r_2.way);
        }
    }
    S1_Ray _e99 = out_;
    b_results[i] = _e99;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Ray {
    vec4 from;
    vec4 way;
};
struct Hit {
    vec4 place;
    uvec4 status;
};
struct Limits {
    uvec4 count;
    vec4 settings;
};
struct S1_Evidence {
    vec4 distance_;
    uvec4 validity;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Ray b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { S1_Evidence b_reference[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { uint b_right[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { S1_Evidence b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    bool local_4 = false;
    bool local_5 = false;
    bool local_6 = false;
    bool same = false;
    bool comparable = false;
    bool local_7 = false;
    Limits params = b_params;
    uint i = id_3.x;
    if ((i >= params.count.x)) {
        return;
    }
    b_results[i] = S1_Evidence(vec4(0.0), uvec4(0u));
    S1_Ray r_2 = b_rays[i];
    Hit h_1 = b_hits[i];
    S1_Evidence e = b_reference[i];
    uint _e25 = b_right[0];
    if (!((_e25 != 1u))) {
        bool _e31 = right_ray(r_2);
        local_4 = !(_e31);
    } else {
        local_4 = true;
    }
    bool _e34 = local_4;
    if (((((_e34 || (e.validity.x != 1u)) || (e.validity.w != 0u)) || (e.validity.y > 1u)) || (h_1.status.w != 0u))) {
        return;
    }
    bool hit = (e.validity.y == 1u);
    if (hit) {
        if (!((e.validity.z != 1u))) {
            local_6 = !(((e.distance_.x >= r_2.way.w) && (e.distance_.x <= r_2.from.w)));
        } else {
            local_6 = true;
        }
        bool _e81 = local_6;
        local_5 = _e81;
    } else {
        local_5 = false;
    }
    bool _e83 = local_5;
    if (_e83) {
        return;
    }
    if ((!(hit) && (e.validity.z != 0u))) {
        return;
    }
    if ((((h_1.status.x == 2u) && (h_1.status.y == 0u)) && (h_1.status.z == 0u))) {
        comparable = true;
        same = !(hit);
    }
    if (((((h_1.status.x == 1u) && (h_1.status.y > 0u)) && (h_1.status.y <= params.count.y)) && (h_1.status.z < params.count.z))) {
        bool _e137 = inside(h_1, r_2, params.settings.x, params.settings.z);
        local_7 = _e137;
    } else {
        local_7 = false;
    }
    bool _e139 = local_7;
    if (_e139) {
        comparable = true;
        same = (hit && (abs((h_1.place.x - e.distance_.x)) <= params.settings.y));
    }
    bool _e151 = same;
    if (_e151) {
        b_results[i] = e;
        return;
    } else {
        bool _e154 = comparable;
        if (_e154) {
            b_results[i] = S1_Evidence(vec4(0.0), uvec4(0u, 0u, 0u, 1u));
            return;
        } else {
            return;
        }
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Counts {
    uvec4 count;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_words[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uvec4 b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 four_buf0_(uint j_3) {
    uint _e5 = b_words[(j_3 * 4u)];
    uint _e12 = b_words[((j_3 * 4u) + 1u)];
    uint _e19 = b_words[((j_3 * 4u) + 2u)];
    uint _e26 = b_words[((j_3 * 4u) + 3u)];
    return uvec4(_e5, _e12, _e19, _e26);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    uvec4 sum = uvec4(0u);
    uint j_1 = 0u;
    Counts params = b_params;
    uint i = id_4.x;
    if ((i >= params.count.y)) {
        return;
    }
    uint j_end6_ = min(((i * 128u) + 128u), params.count.x);
    j_1 = (i * 128u);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e43 = j_1;
            j_1 = (_e43 + 1u);
        }
        loop_init = false;
        uint _e20 = j_1;
        if ((_e20 < j_end6_)) {
        } else {
            break;
        }
        {
            if ((params.count.z == 0u)) {
                uint _e27 = j_1;
                uint v_1 = b_words[_e27];
                if ((v_1 < 4u)) {
                    int once_4605_0_ = int(v_1);
                    uint _e35 = sum[once_4605_0_];
                    sum[once_4605_0_] = (_e35 + 1u);
                }
            } else {
                uvec4 _e38 = sum;
                uint _e39 = j_1;
                uvec4 _e40 = four_buf0_(_e39);
                sum = (_e38 + _e40);
            }
        }
    }
    uvec4 _e47 = sum;
    b_results[i] = _e47;
    if ((params.count.y == 1u)) {
        b_results[1] = uvec4(params.count.w, 0u, 0u, 0u);
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_right[]; };

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 four_buf0_res(uint j_4) {
    uint _e5 = b_words[(j_4 * 4u)];
    uint _e12 = b_words[((j_4 * 4u) + 1u)];
    uint _e19 = b_words[((j_4 * 4u) + 2u)];
    uint _e26 = b_words[((j_4 * 4u) + 3u)];
    return uvec4(_e5, _e12, _e19, _e26);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_5 = gl_GlobalInvocationID;
    uvec4 sum_1 = uvec4(0u);
    uint j_2 = 0u;
    Counts params = b_params;
    uint i = id_5.x;
    if ((i >= params.count.y)) {
        return;
    }
    uint j_end7_ = min(((i * 128u) + 128u), params.count.x);
    j_2 = (i * 128u);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e82 = j_2;
            j_2 = (_e82 + 1u);
        }
        loop_init = false;
        uint _e20 = j_2;
        if ((_e20 < j_end7_)) {
        } else {
            break;
        }
        {
            if ((params.count.z != 0u)) {
                uvec4 _e26 = sum_1;
                uint _e27 = j_2;
                uvec4 _e28 = four_buf0_res(_e27);
                sum_1 = (_e26 + _e28);
                continue;
            }
            uint _e30 = j_2;
            uvec4 _e35 = four_buf0_res(((_e30 * 2u) + 1u));
            if ((_e35.w != 0u)) {
                uint _e41 = sum_1.z;
                sum_1.z = (_e41 + 1u);
            } else {
                if ((((_e35.x == 1u) && (_e35.y == 1u)) && (_e35.z == 1u))) {
                    uint _e57 = sum_1.x;
                    sum_1.x = (_e57 + 1u);
                } else {
                    if ((((_e35.x == 1u) && (_e35.y == 0u)) && (_e35.z == 0u))) {
                        uint _e73 = sum_1.y;
                        sum_1.y = (_e73 + 1u);
                    } else {
                        uint _e78 = sum_1.w;
                        sum_1.w = (_e78 + 1u);
                    }
                }
            }
        }
    }
    uvec4 _e86 = sum_1;
    b_results[i] = _e86;
    if ((params.count.y == 1u)) {
        uint _e95 = b_right[0];
        b_results[1] = uvec4(_e95, params.count.w, 0u, 0u);
        return;
    } else {
        return;
    }
}

)")};

inline Kernel indexTriangles() {
    return {joined(kMetal, {0, 1, 2, 3, 4}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5}), 3};
}

inline Kernel allRight() {
    return {joined(kMetal, {0, 2, 5}),
            joined(kGlsl, {0, 6, 7, 4, 8}), 2};
}

inline Kernel shorter() {
    return {joined(kMetal, {0, 6, 7, 8, 9, 10, 11, 12}),
            joined(kGlsl, {0, 9, 10, 11, 12, 13, 14, 15}), 3};
}

inline Kernel compare() {
    return {joined(kMetal, {0, 6, 7, 13, 8, 9, 10, 11, 14}),
            joined(kGlsl, {0, 16, 10, 17, 18, 19, 12, 13, 14, 20}), 5};
}

inline Kernel decisions() {
    return {joined(kMetal, {0, 2, 15, 16}),
            joined(kGlsl, {0, 21, 22, 4, 23, 24}), 2};
}

inline Kernel answers() {
    return {joined(kMetal, {0, 2, 15, 17}),
            joined(kGlsl, {0, 21, 22, 25, 4, 26, 27}), 3};
}

} // namespace nemi::compute::ao_hardware
