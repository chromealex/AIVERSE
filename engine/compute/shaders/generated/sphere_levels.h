// Made by tools/fledge/shaders.py from sphere_levels.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::sphere_levels {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* members [[buffer(0)]], const device uint* fine [[buffer(1)]], device uint* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint first = members[i];
    uint count = members[i + 1u] - first;
    uint open = uint(0);
    uint sum = uint(0);
    for (int k = 0, k_end1 = int(count); k < k_end1; k++) {
        uint cost = fine[members[first + uint(k)]];
        if (cost != 0u) {
            open = open + 1u;
            sum = sum + cost;
        }
    }
    uint cost = uint(0);
    if (open > 0u) {
        cost = min(uint(255), (((((sum + open) - 1u) / open * count) + open) - 1u) / open);
    }
    out[i] = cost;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* neighbours [[buffer(0)]], const device uint* marked [[buffer(1)]], device uint* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint m = marked[i];
    uint k = neighbours[i];
    while ((m == 0u) && (k < neighbours[i + 1u])) {
        if (marked[neighbours[k]] != 0u) {
            m = 1u;
        }
        k = k + 1u;
    }
    out[i] = m;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* steps [[buffer(0)]], const device uint* coarse [[buffer(1)]], const device uint* marked [[buffer(2)]], device uint* out [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    out[i] = steps[i];
    if ((i + 1u) == params.info.x) {
        out[i + 1u] = steps[i + 1u];
    }
    bool inside = marked[coarse[i]] != 0u;
    uint w = steps[i];
    while (w < steps[i + 1u]) {
        uint to = i;
        if (inside) {
            if (marked[coarse[steps[w]]] != 0u) {
                to = steps[w];
            }
        }
        out[w] = to;
        out[w + 1u] = steps[w + 1u];
        w = w + 2u;
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_members[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_fine[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint open = 0u;
    uint sum = 0u;
    int k = 0;
    uint cost = 0u;
    uint cost_1 = 0u;
    uint i = id.x;
    uint _e5 = b_params.info.x;
    if ((i >= _e5)) {
        return;
    }
    uint first = b_members[i];
    uint _e14 = b_members[(i + 1u)];
    uint count = (_e14 - first);
    int k_end1_ = int(count);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e45 = k;
            k = (_e45 + 1);
        }
        loop_init = false;
        int _e23 = k;
        if ((_e23 < k_end1_)) {
        } else {
            break;
        }
        {
            int _e27 = k;
            uint _e31 = b_members[(first + uint(_e27))];
            uint _e33 = b_fine[_e31];
            cost = _e33;
            uint _e35 = cost;
            if ((_e35 != 0u)) {
                uint _e38 = open;
                open = (_e38 + 1u);
                uint _e41 = sum;
                uint _e42 = cost;
                sum = (_e41 + _e42);
            }
        }
    }
    uint _e49 = open;
    if ((_e49 > 0u)) {
        uint _e53 = sum;
        uint _e54 = open;
        uint _e58 = open;
        uint _e61 = open;
        uint _e65 = open;
        cost_1 = min(255u, (((((((_e53 + _e54) - 1u) / _e58) * count) + _e61) - 1u) / _e65));
    }
    uint _e70 = cost_1;
    b_out[i] = _e70;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_neighbours[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_marked[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint m = 0u;
    uint k_1 = 0u;
    bool local = false;
    uint i = id_1.x;
    uint _e5 = b_params.info.x;
    if ((i >= _e5)) {
        return;
    }
    uint _e9 = b_marked[i];
    m = _e9;
    uint _e13 = b_neighbours[i];
    k_1 = _e13;
    while(true) {
        uint _e15 = m;
        if ((_e15 == 0u)) {
            uint _e20 = k_1;
            uint _e25 = b_neighbours[(i + 1u)];
            local = (_e20 < _e25);
        } else {
            local = false;
        }
        bool _e28 = local;
        if (_e28) {
        } else {
            break;
        }
        {
            uint _e31 = k_1;
            uint _e33 = b_neighbours[_e31];
            uint _e35 = b_marked[_e33];
            if ((_e35 != 0u)) {
                m = 1u;
            }
            uint _e39 = k_1;
            k_1 = (_e39 + 1u);
        }
    }
    uint _e44 = m;
    b_out[i] = _e44;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_steps[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_coarse[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_marked[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    uint w = 0u;
    uint to = 0u;
    Params params = b_params;
    uint i = id_2.x;
    if ((i >= params.info.x)) {
        return;
    }
    uint _e11 = b_steps[i];
    b_out[i] = _e11;
    if (((i + 1u) == params.info.x)) {
        uint _e25 = b_steps[(i + 1u)];
        b_out[(i + 1u)] = _e25;
    }
    uint _e29 = b_coarse[i];
    uint _e31 = b_marked[_e29];
    bool inside = (_e31 != 0u);
    uint _e36 = b_steps[i];
    w = _e36;
    while(true) {
        uint _e38 = w;
        uint _e43 = b_steps[(i + 1u)];
        if ((_e38 < _e43)) {
        } else {
            break;
        }
        {
            to = i;
            if (inside) {
                uint _e49 = w;
                uint _e51 = b_steps[_e49];
                uint _e53 = b_coarse[_e51];
                uint _e55 = b_marked[_e53];
                if ((_e55 != 0u)) {
                    uint _e59 = w;
                    uint _e61 = b_steps[_e59];
                    to = _e61;
                }
            }
            uint _e63 = w;
            uint _e65 = to;
            b_out[_e63] = _e65;
            uint _e67 = w;
            uint _e72 = w;
            uint _e76 = b_steps[(_e72 + 1u)];
            b_out[(_e67 + 1u)] = _e76;
            uint _e77 = w;
            w = (_e77 + 2u);
        }
    }
    return;
}

)")};

inline Kernel aggregate() {
    return {joined(kMetal, {0, 1, 2}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5}), 3};
}

inline Kernel dilate() {
    return {joined(kMetal, {0, 1, 3}),
            joined(kGlsl, {0, 6, 7, 3, 4, 8}), 3};
}

inline Kernel mask() {
    return {joined(kMetal, {0, 1, 4}),
            joined(kGlsl, {0, 9, 10, 11, 12, 4, 13}), 4};
}

} // namespace nemi::compute::sphere_levels
