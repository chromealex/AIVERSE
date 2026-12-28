// Made by tools/fledge/shaders.py from radix_sort.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::radix_sort {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 sort;
    uint4 scan;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 local [[thread_position_in_threadgroup]], uint3 group [[threadgroup_position_in_grid]], const device uint2* pairs [[buffer(0)]], device uint* counts [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    threadgroup uint digits[1024];
    uint t = local.x;
    for (int d = 0, d_end1 = 16; d < d_end1; d++) {
        digits[(t * 16u) + uint(d)] = uint(0);
    }
    for (int k = 0, k_end2 = 4; k < k_end2; k++) {
        uint j = ((group.x * 256u) + (t * 4u)) + uint(k);
        if (j < params.sort.x) {
            uint at = (t * 16u) + ((pairs[j].x >> params.sort.z) & 15u);
            digits[at] = digits[at] + 1u;
        }
    }
    threadgroup_barrier(mem_flags::mem_threadgroup);
    if (t < 16u) {
        uint sum = uint(0);
        for (int q = 0, q_end3 = 64; q < q_end3; q++) {
            sum = sum + digits[(uint(q) * 16u) + t];
        }
        counts[(t * params.sort.y) + group.x] = sum;
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 local [[thread_position_in_threadgroup]], uint3 group [[threadgroup_position_in_grid]], device uint* counts [[buffer(0)]], constant Params& params [[buffer(8)]]) {
    threadgroup uint parts[64];
    uint t = local.x;
    uint first = (group.x * 256u) + (t * 4u);
    uint4 v = uint4(0u);
    for (int k = 0, k_end1 = 4; k < k_end1; k++) {
        if ((first + uint(k)) < params.scan.y) {
            v[k] = counts[(params.scan.x + first) + uint(k)];
        }
    }
    parts[t] = ((v.x + v.y) + v.z) + v.w;
    threadgroup_barrier(mem_flags::mem_threadgroup);
    if (t == 0u) {
        uint sum = uint(0);
        for (int q = 0, q_end2 = 64; q < q_end2; q++) {
            uint x = parts[q];
            parts[q] = sum;
            sum = sum + x;
        }
        if (params.scan.z != 4294967295u) {
            counts[params.scan.z + group.x] = sum;
        }
    }
    threadgroup_barrier(mem_flags::mem_threadgroup);
    uint sum = parts[t];
    for (int k = 0, k_end3 = 4; k < k_end3; k++) {
        if ((first + uint(k)) < params.scan.y) {
            counts[(params.scan.x + first) + uint(k)] = sum;
        }
        sum = sum + v[k];
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* counts [[buffer(0)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i < params.scan.y) {
        counts[params.scan.x + i] = counts[params.scan.x + i] + counts[params.scan.z + i / 256u];
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 local [[thread_position_in_threadgroup]], uint3 group [[threadgroup_position_in_grid]], const device uint2* pairs [[buffer(0)]], device uint2* sorted [[buffer(1)]], const device uint* counts [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    threadgroup uint digits[1024];
    uint t = local.x;
    for (int d = 0, d_end1 = 16; d < d_end1; d++) {
        digits[(t * 16u) + uint(d)] = uint(0);
    }
    uint2 mine[4];
    for (int i_2 = 0; i_2 < 4; i_2++) { mine[i_2] = uint2(0u); }
    uint4 digit = uint4(16u);
    for (int k = 0, k_end3 = 4; k < k_end3; k++) {
        uint j = ((group.x * 256u) + (t * 4u)) + uint(k);
        if (j < params.sort.x) {
            mine[k] = pairs[j];
            uint d = (mine[k].x >> params.sort.z) & 15u;
            digit[k] = d;
            digits[(t * 16u) + d] = digits[(t * 16u) + d] + 1u;
        }
    }
    threadgroup_barrier(mem_flags::mem_threadgroup);
    if (t < 16u) {
        uint sum = uint(0);
        for (int q = 0, q_end4 = 64; q < q_end4; q++) {
            uint at = (uint(q) * 16u) + t;
            uint x = digits[at];
            digits[at] = sum;
            sum = sum + x;
        }
    }
    threadgroup_barrier(mem_flags::mem_threadgroup);
    for (int k = 0, k_end5 = 4; k < k_end5; k++) {
        uint d = digit[k];
        if (d == 16u) {
            continue;
        }
        uint rank = digits[(t * 16u) + d];
        digits[(t * 16u) + d] = rank + 1u;
        sorted[counts[(d * params.sort.y) + group.x] + rank] = mine[k];
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 sort;
    uvec4 scan;
};
shared uint count_digits[1024];

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 0) readonly buffer Block0 { uvec2 b_pairs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_counts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 local = gl_LocalInvocationID;
    uvec3 group = gl_WorkGroupID;
    int d = 0;
    int k = 0;
    uint sum = 0u;
    int q = 0;
    Params params = b_params;
    uint t = local.x;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e19 = d;
            d = (_e19 + 1);
        }
        loop_init = false;
        int _e8 = d;
        if ((_e8 < 16)) {
        } else {
            break;
        }
        {
            int _e13 = d;
            count_digits[((t * 16u) + uint(_e13))] = 0u;
        }
    }
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e59 = k;
            k = (_e59 + 1);
        }
        loop_init_1 = false;
        int _e24 = k;
        if ((_e24 < 4)) {
        } else {
            break;
        }
        {
            int _e32 = k;
            uint j = (((group.x * 256u) + (t * 4u)) + uint(_e32));
            if ((j < params.sort.x)) {
                uint _e43 = b_pairs[j].x;
                uint at = ((t * 16u) + ((_e43 >> uint(params.sort.z)) & 15u));
                uint _e55 = count_digits[at];
                count_digits[at] = (_e55 + 1u);
            }
        }
    }
    memoryBarrierShared();
    barrier();
    if ((t < 16u)) {
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e81 = q;
                q = (_e81 + 1);
            }
            loop_init_2 = false;
            int _e68 = q;
            if ((_e68 < 64)) {
            } else {
                break;
            }
            {
                uint _e70 = sum;
                int _e72 = q;
                uint _e78 = count_digits[((uint(_e72) * 16u) + t)];
                sum = (_e70 + _e78);
            }
        }
        uint _e90 = sum;
        b_counts[((t * params.sort.y) + group.x)] = _e90;
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 sort;
    uvec4 scan;
};
shared uint scan_parts[64];

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 0) buffer Block0 { uint b_counts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 local_1 = gl_LocalInvocationID;
    uvec3 group_1 = gl_WorkGroupID;
    uvec4 v = uvec4(0u);
    int k_1 = 0;
    uint sum_1 = 0u;
    int q_1 = 0;
    uint sum_2 = 0u;
    int k_2 = 0;
    Params params = b_params;
    uint t = local_1.x;
    uint first = ((group_1.x * 256u) + (t * 4u));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e37 = k_1;
            k_1 = (_e37 + 1);
        }
        loop_init = false;
        int _e17 = k_1;
        if ((_e17 < 4)) {
        } else {
            break;
        }
        {
            int _e19 = k_1;
            if (((first + uint(_e19)) < params.scan.y)) {
                int _e25 = k_1;
                int _e31 = k_1;
                uint _e35 = b_counts[((params.scan.x + first) + uint(_e31))];
                v[_e25] = _e35;
            }
        }
    }
    uint _e42 = v.x;
    uint _e44 = v.y;
    uint _e47 = v.z;
    uint _e50 = v.w;
    scan_parts[t] = (((_e42 + _e44) + _e47) + _e50);
    memoryBarrierShared();
    barrier();
    if ((t == 0u)) {
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e72 = q_1;
                q_1 = (_e72 + 1);
            }
            loop_init_1 = false;
            int _e59 = q_1;
            if ((_e59 < 64)) {
            } else {
                break;
            }
            {
                int _e62 = q_1;
                uint x = scan_parts[_e62];
                int _e66 = q_1;
                uint _e68 = sum_1;
                scan_parts[_e66] = _e68;
                uint _e69 = sum_1;
                sum_1 = (_e69 + x);
            }
        }
        if ((params.scan.z != 4294967295u)) {
            uint _e84 = sum_1;
            b_counts[(params.scan.z + group_1.x)] = _e84;
        }
    }
    memoryBarrierShared();
    barrier();
    uint _e87 = scan_parts[t];
    sum_2 = _e87;
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e115 = k_2;
            k_2 = (_e115 + 1);
        }
        loop_init_2 = false;
        int _e92 = k_2;
        if ((_e92 < 4)) {
        } else {
            break;
        }
        {
            int _e94 = k_2;
            if (((first + uint(_e94)) < params.scan.y)) {
                int _e104 = k_2;
                uint _e108 = sum_2;
                b_counts[((params.scan.x + first) + uint(_e104))] = _e108;
            }
            uint _e109 = sum_2;
            int _e110 = k_2;
            uint _e112 = v[_e110];
            sum_2 = (_e109 + _e112);
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 sort;
    uvec4 scan;
};
layout(std430, binding = 0) buffer Block0 { uint b_counts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    Params params = b_params;
    uint i = id.x;
    if ((i < params.scan.y)) {
        uint _e17 = b_counts[(params.scan.x + i)];
        uint _e25 = b_counts[(params.scan.z + (i / 256u))];
        b_counts[(params.scan.x + i)] = (_e17 + _e25);
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 sort;
    uvec4 scan;
};
shared uint scatter_digits[1024];

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uvec2 b_sorted[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_counts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 local_2 = gl_LocalInvocationID;
    uvec3 group_2 = gl_WorkGroupID;
    int d_1 = 0;
    uvec2 mine[4] = uvec2[4](uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u));
    uvec4 digit = uvec4(16u);
    int k_3 = 0;
    uint sum_3 = 0u;
    int q_2 = 0;
    int k_4 = 0;
    Params params = b_params;
    uint t = local_2.x;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e19 = d_1;
            d_1 = (_e19 + 1);
        }
        loop_init = false;
        int _e8 = d_1;
        if ((_e8 < 16)) {
        } else {
            break;
        }
        {
            int _e13 = d_1;
            scatter_digits[((t * 16u) + uint(_e13))] = 0u;
        }
    }
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e82 = k_3;
            k_3 = (_e82 + 1);
        }
        loop_init_1 = false;
        int _e37 = k_3;
        if ((_e37 < 4)) {
        } else {
            break;
        }
        {
            int _e45 = k_3;
            uint j = (((group_2.x * 256u) + (t * 4u)) + uint(_e45));
            if ((j < params.sort.x)) {
                int _e51 = k_3;
                uvec2 _e55 = b_pairs[j];
                mine[_e51] = _e55;
                int _e56 = k_3;
                uint _e59 = mine[_e56].x;
                uint d_2 = ((_e59 >> uint(params.sort.z)) & 15u);
                int _e66 = k_3;
                digit[_e66] = d_2;
                uint _e78 = scatter_digits[((t * 16u) + d_2)];
                scatter_digits[((t * 16u) + d_2)] = (_e78 + 1u);
            }
        }
    }
    memoryBarrierShared();
    barrier();
    if ((t < 16u)) {
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e107 = q_2;
                q_2 = (_e107 + 1);
            }
            loop_init_2 = false;
            int _e91 = q_2;
            if ((_e91 < 64)) {
            } else {
                break;
            }
            {
                int _e93 = q_2;
                uint at = ((uint(_e93) * 16u) + t);
                uint x = scatter_digits[at];
                uint _e103 = sum_3;
                scatter_digits[at] = _e103;
                uint _e104 = sum_3;
                sum_3 = (_e104 + x);
            }
        }
    }
    memoryBarrierShared();
    barrier();
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e147 = k_4;
            k_4 = (_e147 + 1);
        }
        loop_init_3 = false;
        int _e112 = k_4;
        if ((_e112 < 4)) {
        } else {
            break;
        }
        {
            int _e114 = k_4;
            uint d_3 = digit[_e114];
            if ((d_3 == 16u)) {
                continue;
            }
            uint rank = scatter_digits[((t * 16u) + d_3)];
            scatter_digits[((t * 16u) + d_3)] = (rank + 1u);
            uint _e140 = b_counts[((d_3 * params.sort.y) + group_2.x)];
            int _e143 = k_4;
            uvec2 _e145 = mine[_e143];
            b_sorted[(_e140 + rank)] = _e145;
        }
    }
    return;
}

)")};

inline Kernel count() {
    return {joined(kMetal, {0, 1, 2}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5}), 2};
}

inline Kernel scan() {
    return {joined(kMetal, {0, 1, 3}),
            joined(kGlsl, {0, 6, 7, 4, 8}), 1};
}

inline Kernel add() {
    return {joined(kMetal, {0, 1, 4}),
            joined(kGlsl, {0, 9, 4, 10}), 1};
}

inline Kernel scatter() {
    return {joined(kMetal, {0, 1, 5}),
            joined(kGlsl, {0, 11, 2, 12, 13, 4, 14}), 3};
}

} // namespace nemi::compute::radix_sort
