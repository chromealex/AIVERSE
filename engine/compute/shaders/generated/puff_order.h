// Made by tools/fledge/shaders.py from puff_order.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::puff_order {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Key {
    float depth;
    uint puff;
};

)"),
NEMI_MSL_SOURCE(R"(struct Puff {
    float x;
    float y;
    float z;
    float u;
    float v;
    uint color;
    float a;
    float b;
    float c;
    float d;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    float4x4 projection;
    uint4 info;
    uint4 count;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool finite(float3 v) {
    for (int k = 0, k_end1 = 3; k < k_end1; k++) {
        if (((as_type<uint>(v[k]) & 2147483647u) > 2139095039u) || (!(abs(v[k]) <= 1000000000000000.0f))) {
            return false;
        }
    }
    return true;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool before(Key a, Key b) {
    return (a.depth > b.depth) || ((a.depth == b.depth) && (a.puff < b.puff));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Puff* puffs [[buffer(0)]], device Key* keys [[buffer(1)]], device Puff* sorted [[buffer(2)]], const device uint* command [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint n = params.info.y;
    if (i >= n) {
        return;
    }
    uint count = params.count.z;
    if (params.count.y != 0u) {
        count = command[1];
    }
    count = min(params.count.x, count);
    if (params.info.x == 0u) {
        float depth = -3.402823e38f;
        if (i < count) {
            Puff puff = puffs[i];
            float4x4 m = params.projection;
            float4 place = m * float4(puff.x, puff.y, puff.z, 1.0f);
            float far = place.z;
            if (length(float3(m[0].w, m[1].w, m[2].w)) > 1e-6f) {
                far = place.w;
            }
            if (finite(float3(far))) {
                depth = far;
            }
        }
        keys[i] = Key{depth, i};
    } else if (params.info.x == 1u) {
        uint other = i ^ params.info.w;
        if ((other <= i) || (other >= n)) {
            return;
        }
        Key a = keys[i];
        Key b = keys[other];
        bool swap = before(a, b);
        if ((i & params.info.z) == 0u) {
            swap = before(b, a);
        }
        if (swap) {
            keys[i] = b;
            keys[other] = a;
        }
    } else if (i < count) {
        uint puff = keys[i].puff;
        if (puff < count) {
            sorted[i] = puffs[puff];
        }
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Key {
    float depth;
    uint puff;
};
struct Puff {
    float x;
    float y;
    float z;
    float u;
    float v;
    uint color;
    float a;
    float b;
    float c;
    float d;
};
struct Params {
    mat4x4 projection;
    uvec4 info;
    uvec4 count;
};
layout(std430, binding = 0) readonly buffer Block0 { Puff b_puffs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { Key b_keys[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { Puff b_sorted[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { uint b_command[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool finite(vec3 v) {
    int k = 0;
    bool local = false;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e26 = k;
            k = (_e26 + 1);
        }
        loop_init = false;
        int _e4 = k;
        if ((_e4 < 3)) {
        } else {
            break;
        }
        {
            int _e6 = k;
            if (!(((floatBitsToUint(v[_e6]) & 2147483647u) > 2139095039u))) {
                int _e16 = k;
                local = !((abs(v[_e16]) <= 1000000000000000.0));
            } else {
                local = true;
            }
            bool _e23 = local;
            if (_e23) {
                return false;
            }
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool before(Key a, Key b) {
    return ((a.depth > b.depth) || ((a.depth == b.depth) && (a.puff < b.puff)));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint count = 0u;
    float depth = -3.402823e38;
    float far = 0.0;
    bool swap = false;
    Params params = b_params;
    uint i = id.x;
    uint n = params.info.y;
    if ((i >= n)) {
        return;
    }
    count = params.count.z;
    if ((params.count.y != 0u)) {
        uint _e16 = b_command[1];
        count = _e16;
    }
    uint _e19 = count;
    count = min(params.count.x, _e19);
    if ((params.info.x == 0u)) {
        uint _e27 = count;
        if ((i < _e27)) {
            Puff puff = b_puffs[i];
            mat4x4 m = params.projection;
            vec4 place = (m * vec4(puff.x, puff.y, puff.z, 1.0));
            far = place.z;
            if ((length(vec3(m[0].w, m[1].w, m[2].w)) > 1e-6)) {
                far = place.w;
            }
            float _e52 = far;
            bool _e54 = finite(vec3(_e52));
            if (_e54) {
                float _e55 = far;
                depth = _e55;
            }
        }
        float _e58 = depth;
        b_keys[i] = Key(_e58, i);
        return;
    } else {
        if ((params.info.x == 1u)) {
            uint other = (i ^ params.info.w);
            if (((other <= i) || (other >= n))) {
                return;
            }
            Key a_1 = b_keys[i];
            Key b_1 = b_keys[other];
            bool _e76 = before(a_1, b_1);
            swap = _e76;
            if (((i & params.info.z) == 0u)) {
                bool _e83 = before(b_1, a_1);
                swap = _e83;
            }
            bool _e84 = swap;
            if (_e84) {
                b_keys[i] = b_1;
                b_keys[other] = a_1;
                return;
            } else {
                return;
            }
        } else {
            uint _e89 = count;
            if ((i < _e89)) {
                uint puff_1 = b_keys[i].puff;
                uint _e95 = count;
                if ((puff_1 < _e95)) {
                    Puff _e101 = b_puffs[puff_1];
                    b_sorted[i] = _e101;
                    return;
                } else {
                    return;
                }
            } else {
                return;
            }
        }
    }
}

)")};

inline Kernel sortPuffs() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8}), 4};
}

} // namespace nemi::compute::puff_order
