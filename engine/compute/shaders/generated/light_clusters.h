// Made by tools/fledge/shaders.py from light_clusters.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::light_clusters {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Light {
    float4 ball;
    float4 apex;
    float4 axis;
    float4 cone;
};

)"),
NEMI_MSL_SOURCE(R"(struct Box {
    float4 low;
    float4 high;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool reaches(float3 low, float3 high, Light l) {
    float radius = l.ball.w;
    float scale = radius;
    float far = 0.0f;
    for (int k = 0, k_end1 = 3; k < k_end1; k++) {
        float c = l.ball[k];
        float d = min(max(c, low[k]), high[k]) - c;
        far += d * d;
        scale += abs(c);
    }
    float r = radius + 1e-5f * scale;
    if (far > r * r) {
        return false;
    }
    if (l.cone.y == 0.0f) {
        return true;
    }
    float3 v = (low + high) * 0.5f - l.apex.xyz;
    float3 e = (high - low) * 0.5f;
    float size_ = sqrt(e.x * e.x + e.y * e.y + e.z * e.z);
    float3 a = l.axis.xyz;
    float along = v.x * a.x + v.y * a.y + v.z * a.z;
    float cx = v.y * a.z - v.z * a.y;
    float cy = v.z * a.x - v.x * a.z;
    float cz = v.x * a.y - v.y * a.x;
    float across = sqrt(cx * cx + cy * cy + cz * cz);
    float margin = 1e-5f * (abs(v.x) + abs(v.y) + abs(v.z) + size_ + l.apex.w);
    return ((!(along > l.apex.w + size_ + margin)) && (!(along < (-(size_ + margin))))) && (!(l.axis.w * across - along * l.cone.x > size_ + margin));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Box* boxes [[buffer(0)]], const device Light* lights [[buffer(1)]], device uint* counts [[buffer(2)]], device uint* lists [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    float3 low = boxes[i].low.xyz;
    float3 high = boxes[i].high.xyz;
    bool write = params.info.w != 0u;
    uint first = counts[i];
    uint base = (4u + (2u * params.info.x)) + first;
    uint count = uint(0);
    for (int n = 0, n_end2 = int(params.info.y); n < n_end2; n++) {
        if (!reaches(low, high, lights[n])) {
            continue;
        }
        if (write && ((first + count) < params.info.z)) {
            lists[base + count] = uint(n);
        }
        count = count + 1u;
    }
    if (!write) {
        counts[i] = count;
        return;
    }
    lists[4u + (2u * i)] = first;
    lists[5u + (2u * i)] = count;
    if ((i + 1u) == params.info.x) {
        uint all_ = first + count;
        lists[0] = all_;
        lists[1] = select(uint(0), uint(1), all_ > params.info.z);
        lists[2] = params.info.z;
        lists[3] = params.info.x;
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Light {
    vec4 ball;
    vec4 apex;
    vec4 axis;
    vec4 cone;
};
struct Box {
    vec4 low;
    vec4 high;
};
struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { Box b_boxes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Light b_lights[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_counts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_lists[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool reaches(vec3 low, vec3 high, Light l) {
    float scale = 0.0;
    float far = 0.0;
    int k = 0;
    bool local = false;
    float radius = l.ball.w;
    scale = radius;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e30 = k;
            k = (_e30 + 1);
        }
        loop_init = false;
        int _e11 = k;
        if ((_e11 < 3)) {
        } else {
            break;
        }
        {
            int _e14 = k;
            float c = l.ball[_e14];
            int _e16 = k;
            int _e19 = k;
            float d = (min(max(c, low[_e16]), high[_e19]) - c);
            float _e23 = far;
            far = (_e23 + (d * d));
            float _e26 = scale;
            scale = (_e26 + abs(c));
        }
    }
    float _e32 = scale;
    float r = (radius + (1e-5 * _e32));
    float _e36 = far;
    if ((_e36 > (r * r))) {
        return false;
    }
    if ((l.cone.y == 0.0)) {
        return true;
    }
    vec3 v = (((low + high) * 0.5) - l.apex.xyz);
    vec3 e = ((high - low) * 0.5);
    float size = sqrt((((e.x * e.x) + (e.y * e.y)) + (e.z * e.z)));
    vec3 a = l.axis.xyz;
    float along = (((v.x * a.x) + (v.y * a.y)) + (v.z * a.z));
    float cx = ((v.y * a.z) - (v.z * a.y));
    float cy = ((v.z * a.x) - (v.x * a.z));
    float cz = ((v.x * a.y) - (v.y * a.x));
    float across = sqrt((((cx * cx) + (cy * cy)) + (cz * cz)));
    float margin = (1e-5 * ((((abs(v.x) + abs(v.y)) + abs(v.z)) + size) + l.apex.w));
    if ((!((along > ((l.apex.w + size) + margin))) && !((along < -((size + margin)))))) {
        local = !((((l.axis.w * across) - (along * l.cone.x)) > (size + margin)));
    } else {
        local = false;
    }
    bool _e144 = local;
    return _e144;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint count = 0u;
    int n = 0;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.x)) {
        return;
    }
    vec4 _e10 = b_boxes[i].low;
    vec3 low_1 = _e10.xyz;
    vec4 _e15 = b_boxes[i].high;
    vec3 high_1 = _e15.xyz;
    bool write = (params.info.w != 0u);
    uint first = b_counts[i];
    uint base = ((4u + (2u * params.info.x)) + first);
    int n_end2_ = int(params.info.y);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e62 = n;
            n = (_e62 + 1);
        }
        loop_init_1 = false;
        int _e38 = n;
        if ((_e38 < n_end2_)) {
        } else {
            break;
        }
        {
            int _e41 = n;
            Light _e43 = b_lights[_e41];
            bool _e44 = reaches(low_1, high_1, _e43);
            if (!(_e44)) {
                continue;
            }
            uint _e46 = count;
            if ((write && ((first + _e46) < params.info.z))) {
                uint _e53 = count;
                int _e56 = n;
                b_lists[(base + _e53)] = uint(_e56);
            }
            uint _e58 = count;
            count = (_e58 + 1u);
        }
    }
    if (!(write)) {
        uint _e67 = count;
        b_counts[i] = _e67;
        return;
    }
    b_lists[(4u + (2u * i))] = first;
    uint _e80 = count;
    b_lists[(5u + (2u * i))] = _e80;
    if (((i + 1u) == params.info.x)) {
        uint _e86 = count;
        uint all_ = (first + _e86);
        b_lists[0] = all_;
        b_lists[1] = ((all_ > params.info.z) ? 1u : 0u);
        b_lists[2] = params.info.z;
        b_lists[3] = params.info.x;
        return;
    } else {
        return;
    }
}

)")};

inline Kernel assign() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7}), 4};
}

} // namespace nemi::compute::light_clusters
