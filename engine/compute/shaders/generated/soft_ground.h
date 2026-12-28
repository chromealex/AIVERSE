// Made by tools/fledge/shaders.py from soft_ground.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::soft_ground {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    int4 size_;
    int4 limit;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device int* height [[buffer(0)]], device int* top [[buffer(1)]], device int* next [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    int c = int(id.x) + params.size_.z;
    int w = params.size_.x;
    int d = params.size_.y;
    if (c >= w * d) {
        return;
    }
    int x = c % w;
    int z = c / w;
    int own = height[c];
    int sum = 0;
    for (int k = 0, k_end1 = 9; k < k_end1; k++) {
        int dx = (k % 3) - 1;
        int dz = k / 3 - 1;
        if ((dx == 0) && (dz == 0)) {
            continue;
        }
        bool straight = (dx == 0) || (dz == 0);
        int up = height[clamp(x + dx, 0, w - 1) + w * clamp(z + dz, 0, d - 1)] - own;
        int limit = select(params.limit.y, params.limit.x, straight);
        int share = select(4, 3, straight);
        sum += (max(up - limit, 0) >> share) - (max((-up) - limit, 0) >> share);
    }
    next[c] = own + sum;
    top[c] = max(top[c] + min(sum, 0), own + sum);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    ivec4 size;
    ivec4 limit;
};
layout(std430, binding = 0) readonly buffer Block0 { int b_height[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { int b_top[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { int b_next[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    int sum = 0;
    int k = 0;
    Params params = b_params;
    int c = (int(id.x) + params.size.z);
    int w = params.size.x;
    int d = params.size.y;
    if ((c >= (w * d))) {
        return;
    }
    int x = (c - w * (c / w));
    int z = (c / w);
    int own = b_height[c];
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e85 = k;
            k = (_e85 + 1);
        }
        loop_init = false;
        int _e24 = k;
        if ((_e24 < 9)) {
        } else {
            break;
        }
        {
            int _e26 = k;
            int dx = ((_e26 - 3 * (_e26 / 3)) - 1);
            int _e31 = k;
            int dz = ((_e31 / 3) - 1);
            if (((dx == 0) && (dz == 0))) {
                continue;
            }
            bool straight = ((dx == 0) || (dz == 0));
            int _e60 = b_height[(min(max((x + dx), 0), (w - 1)) + (w * min(max((z + dz), 0), (d - 1))))];
            int up = (_e60 - own);
            int limit = (straight ? params.limit.x : params.limit.y);
            int share = (straight ? 3 : 4);
            int _e70 = sum;
            sum = (_e70 + ((max((up - limit), 0) >> uint(share)) - (max((-(up) - limit), 0) >> uint(share))));
        }
    }
    int _e89 = sum;
    b_next[c] = (own + _e89);
    int _e95 = b_top[c];
    int _e96 = sum;
    int _e100 = sum;
    b_top[c] = max((_e95 + min(_e96, 0)), (own + _e100));
    return;
}

)")};

inline Kernel slide() {
    return {joined(kMetal, {0, 1, 2}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5}), 3};
}

} // namespace nemi::compute::soft_ground
