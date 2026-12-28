// Made by tools/fledge/shaders.py from depth_levels.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::depth_levels {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint reversed;
    uint smaller;
    uint shift;
    uint padding;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 8 8 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> level_ [[texture(0)]], texture2d<float> depth [[texture(1)]], constant Params& params [[buffer(8)]]) {
    int2 p = int2(int2(id.xy));
    if ((p.x >= int2(int(level_.get_width()), int(level_.get_height())).x) || (p.y >= int2(int(level_.get_width()), int(level_.get_height())).y)) {
        return;
    }
    int2 side = int2(int(depth.get_width()), int(depth.get_height()));
    int block = int(1u << params.shift);
    float far = 0.0f;
    for (int y = 0, y_end1 = block; y < y_end1; y++) {
        for (int x = 0, x_end2 = block; x < x_end2; x++) {
            int2 q = p * block + int2(x, y);
            if ((q.x >= side.x) || (q.y >= side.y)) {
                continue;
            }
            float z = depth.read(uint2(q)).x;
            far = max(far, select(1.0f, z, (z >= 0.0f) && (z <= 1.0f)));
        }
    }
    level_.write(float4(far), uint2(p));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 8 8 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> level_ [[texture(0)]], texture2d<float> depth [[texture(1)]], constant Params& params [[buffer(8)]]) {
    int2 p = int2(int2(id.xy));
    if ((p.x >= int2(int(level_.get_width()), int(level_.get_height())).x) || (p.y >= int2(int(level_.get_width()), int(level_.get_height())).y)) {
        return;
    }
    if (params.smaller == 0u) {
        float z = depth.read(uint2(p)).x;
        level_.write(float4(float2(select(z, 1.0f - z, params.reversed != 0u)), 0.0f, 0.0f), uint2(p));
        return;
    }
    int2 side = int2(int(depth.get_width()), int(depth.get_height()));
    float2 range = float2(1.0f, 0.0f);
    for (int y = 0, y_end1 = 2; y < y_end1; y++) {
        for (int x = 0, x_end2 = 2; x < x_end2; x++) {
            int2 q = p * 2 + int2(x, y);
            if ((q.x >= side.x) || (q.y >= side.y)) {
                continue;
            }
            float2 d = depth.read(uint2(q)).xy;
            range = float2(min(range.x, d.x), max(range.y, d.y));
        }
    }
    level_.write(float4(range, 0.0f, 0.0f), uint2(p));
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(layout(local_size_x = 8, local_size_y = 8) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uint reversed;
    uint smaller;
    uint shift;
    uint padding;
};
layout(binding = 0,r32f) writeonly uniform highp image2D t_level;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_depth;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    bool local = false;
    float far = 0.0;
    int y = 0;
    int x = 0;
    ivec2 p = ivec2(ivec2(id.xy));
    if (!((p.x >= ivec2(uvec2(imageSize(t_level).xy)).x))) {
        local = (p.y >= ivec2(uvec2(imageSize(t_level).xy)).y);
    } else {
        local = true;
    }
    bool _e20 = local;
    if (_e20) {
        return;
    }
    ivec2 side = ivec2(uvec2(textureSize(t_depth, 0).xy));
    uint _e27 = b_params.shift;
    int x_end2_ = int((1u << uint(_e27)));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e70 = y;
            y = (_e70 + 1);
        }
        loop_init = false;
        int _e35 = y;
        if ((_e35 < x_end2_)) {
        } else {
            break;
        }
        {
            x = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e67 = x;
                    x = (_e67 + 1);
                }
                loop_init_1 = false;
                int _e39 = x;
                if ((_e39 < x_end2_)) {
                } else {
                    break;
                }
                {
                    int _e42 = x;
                    int _e43 = y;
                    ivec2 q = ((p * x_end2_) + ivec2(_e42, _e43));
                    if (((q.x >= side.x) || (q.y >= side.y))) {
                        continue;
                    }
                    vec4 _e55 = texelFetch(t_depth, q, 0);
                    float z = _e55.x;
                    float _e57 = far;
                    far = max(_e57, (((z >= 0.0) && (z <= 1.0)) ? z : 1.0));
                }
            }
        }
    }
    float _e73 = far;
    imageStore(t_level, p, vec4(_e73));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uint reversed;
    uint smaller;
    uint shift;
    uint padding;
};
layout(binding = 0,rg32f) writeonly uniform highp image2D t_level;

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    bool local_1 = false;
    vec2 range = vec2(1.0, 0.0);
    int y_1 = 0;
    int x_1 = 0;
    Params params = b_params;
    ivec2 p = ivec2(ivec2(id_1.xy));
    if (!((p.x >= ivec2(uvec2(imageSize(t_level).xy)).x))) {
        local_1 = (p.y >= ivec2(uvec2(imageSize(t_level).xy)).y);
    } else {
        local_1 = true;
    }
    bool _e22 = local_1;
    if (_e22) {
        return;
    }
    if ((params.smaller == 0u)) {
        vec4 _e28 = texelFetch(t_depth, p, 0);
        float z = _e28.x;
        imageStore(t_level, p, vec4(vec2(((params.reversed != 0u) ? (1.0 - z) : z)), 0.0, 0.0));
        return;
    }
    ivec2 side = ivec2(uvec2(textureSize(t_depth, 0).xy));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e88 = y_1;
            y_1 = (_e88 + 1);
        }
        loop_init = false;
        int _e51 = y_1;
        if ((_e51 < 2)) {
        } else {
            break;
        }
        {
            x_1 = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e85 = x_1;
                    x_1 = (_e85 + 1);
                }
                loop_init_1 = false;
                int _e56 = x_1;
                if ((_e56 < 2)) {
                } else {
                    break;
                }
                {
                    int _e60 = x_1;
                    int _e61 = y_1;
                    ivec2 q = ((p * 2) + ivec2(_e60, _e61));
                    if (((q.x >= side.x) || (q.y >= side.y))) {
                        continue;
                    }
                    vec4 _e73 = texelFetch(t_depth, q, 0);
                    vec2 d = _e73.xy;
                    float _e76 = range.x;
                    float _e80 = range.y;
                    range = vec2(min(_e76, d.x), max(_e80, d.y));
                }
            }
        }
    }
    vec2 _e91 = range;
    imageStore(t_level, p, vec4(_e91, 0.0, 0.0));
    return;
}

)")};

inline Kernel farthest() {
    return {joined(kMetal, {0, 1, 2}),
            joined(kGlsl, {0, 1, 2, 3, 4}), 0, 8, 8, 1, 1};
}

inline Kernel nearestAndFarthest() {
    return {joined(kMetal, {0, 1, 3}),
            joined(kGlsl, {0, 5, 2, 3, 6}), 0, 8, 8, 1, 1};
}

} // namespace nemi::compute::depth_levels
