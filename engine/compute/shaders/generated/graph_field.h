// Made by tools/fledge/shaders.py from graph_field.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::graph_field {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint none() {
    return uint(4294967295u);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* values [[buffer(0)]], device uint* counter [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i < 4u) {
        counter[i] = uint(0);
    }
    if (i < params.info.x) {
        values[i] = none();
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* goals [[buffer(0)]], device uint* values [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.z) {
        return;
    }
    uint goal = goals[id.x];
    if (goal < params.info.x) {
        values[goal] = uint(0);
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* first [[buffer(0)]], const device uint2* edges [[buffer(1)]], device atomic_uint* values [[buffer(2)]], device atomic_uint* counter [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint old = atomic_load_explicit(&values[int(i)], memory_order_relaxed);
    uint best = old;
    for (int e = int(first[i]), e_end1 = int(first[i + 1u]); e < e_end1; e++) {
        uint2 edge = edges[e];
        uint there = atomic_load_explicit(&values[int(edge.x)], memory_order_relaxed);
        if ((there == none()) || (edge.y >= (none() - there))) {
            continue;
        }
        best = min(best, there + edge.y);
    }
    if (best < old) {
        atomic_fetch_min_explicit(&values[int(i)], best, memory_order_relaxed);
        atomic_fetch_add_explicit(&counter[0], uint(1), memory_order_relaxed);
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* first [[buffer(0)]], const device uint2* edges [[buffer(1)]], const device uint* values [[buffer(2)]], device uint* next [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint here = values[i];
    uint to = none();
    if (here != none()) {
        for (int e = int(first[i]), e_end1 = int(first[i + 1u]); e < e_end1; e++) {
            uint2 edge = edges[e];
            uint there = values[edge.x];
            if ((there == none()) || (edge.y >= (none() - there))) {
                continue;
            }
            if ((there + edge.y) == here) {
                to = min(to, edge.x);
            }
        }
    }
    next[i] = to;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
};
layout(std430, binding = 0) buffer Block0 { uint b_values[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_counter[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uint none() {
    return 4294967295u;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint i = id.x;
    if ((i < 4u)) {
        b_counter[i] = 0u;
    }
    uint _e10 = b_params.info.x;
    if ((i < _e10)) {
        uint _e14 = none();
        b_values[i] = _e14;
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_goals[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_values[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    Params params = b_params;
    if ((id_1.x >= params.info.z)) {
        return;
    }
    uint goal = b_goals[id_1.x];
    if ((goal < params.info.x)) {
        b_values[goal] = 0u;
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_first[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec2 b_edges[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_values[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_counter[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    uint best = 0u;
    int e = 0;
    bool local = false;
    uint i = id_2.x;
    uint _e5 = b_params.info.x;
    if ((i >= _e5)) {
        return;
    }
    uint old = b_values[int(i)];
    best = old;
    uint _e16 = b_first[(i + 1u)];
    int e_end1_ = int(_e16);
    uint _e20 = b_first[i];
    e = int(_e20);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e50 = e;
            e = (_e50 + 1);
        }
        loop_init = false;
        int _e23 = e;
        if ((_e23 < e_end1_)) {
        } else {
            break;
        }
        {
            int _e26 = e;
            uvec2 edge = b_edges[_e26];
            uint there = b_values[int(edge.x)];
            uint _e34 = none();
            if (!((there == _e34))) {
                uint _e40 = none();
                local = (edge.y >= (_e40 - there));
            } else {
                local = true;
            }
            bool _e44 = local;
            if (_e44) {
                continue;
            }
            uint _e45 = best;
            best = min(_e45, (there + edge.y));
        }
    }
    uint _e52 = best;
    if ((_e52 < old)) {
        uint _e57 = best;
        uint _e58 = atomicMin(b_values[int(i)], _e57);
        uint _e62 = atomicAdd(b_counter[0], 1u);
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_values[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_next[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    uint to = 0u;
    int e_1 = 0;
    bool local_1 = false;
    uint i = id_3.x;
    uint _e5 = b_params.info.x;
    if ((i >= _e5)) {
        return;
    }
    uint here = b_values[i];
    uint _e10 = none();
    to = _e10;
    uint _e12 = none();
    if ((here != _e12)) {
        uint _e18 = b_first[(i + 1u)];
        int e_end2_ = int(_e18);
        uint _e22 = b_first[i];
        e_1 = int(_e22);
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e53 = e_1;
                e_1 = (_e53 + 1);
            }
            loop_init = false;
            int _e25 = e_1;
            if ((_e25 < e_end2_)) {
            } else {
                break;
            }
            {
                int _e28 = e_1;
                uvec2 edge = b_edges[_e28];
                uint there = b_values[edge.x];
                uint _e35 = none();
                if (!((there == _e35))) {
                    uint _e41 = none();
                    local_1 = (edge.y >= (_e41 - there));
                } else {
                    local_1 = true;
                }
                bool _e45 = local_1;
                if (_e45) {
                    continue;
                }
                if (((there + edge.y) == here)) {
                    uint _e49 = to;
                    to = min(_e49, edge.x);
                }
            }
        }
    }
    uint _e57 = to;
    b_next[i] = _e57;
    return;
}

)")};

inline Kernel clear() {
    return {joined(kMetal, {0, 1, 2, 3}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5}), 2};
}

inline Kernel plant() {
    return {joined(kMetal, {0, 1, 4}),
            joined(kGlsl, {0, 6, 7, 3, 8}), 2};
}

inline Kernel sweep() {
    return {joined(kMetal, {0, 1, 2, 5}),
            joined(kGlsl, {0, 9, 10, 11, 12, 3, 4, 13}), 4};
}

inline Kernel follow() {
    return {joined(kMetal, {0, 1, 2, 6}),
            joined(kGlsl, {0, 9, 10, 14, 15, 3, 4, 16}), 4};
}

} // namespace nemi::compute::graph_field
