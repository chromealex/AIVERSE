// Made by tools/fledge/shaders.py from shadow_casters.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::shadow_casters {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Cascade {
    float4 light;
    float4 u;
    float4 v;
    float4 hull[4];
};

)"),
NEMI_MSL_SOURCE(R"(struct Range {
    float low;
    float high;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Range along_hull_buf0(const device Cascade* cascades, uint c, uint corners, float2 axis) {
    Range r = Range{3.4e38f, -3.4e38f};
    for (int k = 0, k_end1 = int(corners); k < k_end1; k++) {
        float4 two = cascades[c].hull[k >> 1];
        float s = dot(axis, select(two.xy, two.zw, (k & 1) != 0));
        r = Range{min(r.low, s), max(r.high, s)};
    }
    return r;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Box* boxes [[buffer(0)]], const device Cascade* cascades [[buffer(1)]], device uint* masks [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    float3 low = boxes[i].low.xyz;
    float3 high = boxes[i].high.xyz;
    uint mask = uint(0);
    for (int n = 0, n_end2 = int(params.info.y); n < n_end2; n++) {
        uint c = uint(n);
        float4 light = cascades[c].light;
        float4 u = cascades[c].u;
        float4 v = cascades[c].v;
        float slack = u.w;
        float2 points[8];
        for (int i_3 = 0; i_3 < 8; i_3++) { points[i_3] = float2(0.0f); }
        float nearest = 3.4e38f;
        for (int k = 0, k_end4 = 8; k < k_end4; k++) {
            float3 q = float3(select(low.x, high.x, (k & 1) != 0), select(low.y, high.y, (k & 2) != 0), select(low.z, high.z, (k & 4) != 0));
            points[k] = float2(dot(q, u.xyz), dot(q, v.xyz));
            nearest = min(nearest, dot(q, light.xyz));
        }
        if (nearest > light.w + slack) {
            continue;
        }
        uint corners = uint(v.w);
        bool apart = false;
        for (int e = 0, e_end5 = int(corners); e < e_end5; e++) {
            float4 at = cascades[c].hull[e >> 1];
            float2 a = select(at.xy, at.zw, (e & 1) != 0);
            uint next = (uint(e) + 1u) % corners;
            float4 to = cascades[c].hull[next >> 1];
            float2 b = select(to.xy, to.zw, (next & 1u) != 0u);
            float2 axis = float2(b.y - a.y, a.x - b.x);
            float box_low = 3.4e38f;
            for (int k = 0, k_end6 = 8; k < k_end6; k++) {
                box_low = min(box_low, dot(axis, points[k]));
            }
            if (box_low > along_hull_buf0(cascades, c, corners, axis).high + slack * length(axis)) {
                apart = true;
                break;
            }
        }
        for (int a = 0, a_end7 = 3; a < a_end7; a++) {
            if (apart) {
                break;
            }
            float2 axis = float2(v[a], -u[a]);
            float l = length(axis);
            if (l < 1e-6f) {
                continue;
            }
            Range hull = along_hull_buf0(cascades, c, corners, axis);
            Range box = Range{3.4e38f, -3.4e38f};
            for (int k = 0, k_end8 = 8; k < k_end8; k++) {
                float s = dot(axis, points[k]);
                box = Range{min(box.low, s), max(box.high, s)};
            }
            if ((box.low > hull.high + slack * l) || (hull.low > box.high + slack * l)) {
                apart = true;
            }
        }
        if (!apart) {
            mask = mask | (uint(1) << c);
        }
    }
    masks[i] = mask;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Cascade {
    vec4 light;
    vec4 u;
    vec4 v;
    vec4 hull[4];
};
struct Range {
    float low;
    float high;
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
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Cascade b_cascades[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_masks[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(Range along_hull_buf0_(uint c, uint corners, vec2 axis) {
    Range r = Range(3.4e38, -3.4e38);
    int k_3 = 0;
    int k_end1_ = int(corners);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e37 = k_3;
            k_3 = (_e37 + 1);
        }
        loop_init = false;
        int _e10 = k_3;
        if ((_e10 < k_end1_)) {
        } else {
            break;
        }
        {
            int _e15 = k_3;
            vec4 two = b_cascades[c].hull[(_e15 >> 1u)];
            int _e22 = k_3;
            float s = dot(axis, (((_e22 & 1) != 0) ? two.zw : two.xy));
            float _e30 = r.low;
            float _e33 = r.high;
            r = Range(min(_e30, s), max(_e33, s));
        }
    }
    Range _e39 = r;
    return _e39;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint mask = 0u;
    int n = 0;
    vec2 points[8] = vec2[8](vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0));
    float nearest = 0.0;
    int k = 0;
    bool apart = false;
    int e = 0;
    float box_low = 0.0;
    int k_1 = 0;
    int a = 0;
    Range box = Range(0.0, 0.0);
    int k_2 = 0;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.x)) {
        return;
    }
    vec4 _e10 = b_boxes[i].low;
    vec3 low = _e10.xyz;
    vec4 _e15 = b_boxes[i].high;
    vec3 high = _e15.xyz;
    int n_end2_ = int(params.info.y);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e251 = n;
            n = (_e251 + 1);
        }
        loop_init_1 = false;
        int _e24 = n;
        if ((_e24 < n_end2_)) {
        } else {
            break;
        }
        {
            int _e26 = n;
            uint c_1 = uint(_e26);
            vec4 light = b_cascades[c_1].light;
            vec4 u = b_cascades[c_1].u;
            vec4 v = b_cascades[c_1].v;
            float slack = u.w;
            points = vec2[8](vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0));
            nearest = 3.4e38;
            k = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e103 = k;
                    k = (_e103 + 1);
                }
                loop_init_2 = false;
                int _e64 = k;
                if ((_e64 < 8)) {
                } else {
                    break;
                }
                {
                    int _e68 = k;
                    int _e76 = k;
                    int _e84 = k;
                    vec3 q = vec3((((_e68 & 1) != 0) ? high.x : low.x), (((_e76 & 2) != 0) ? high.y : low.y), (((_e84 & 4) != 0) ? high.z : low.z));
                    int _e91 = k;
                    points[_e91] = vec2(dot(q, u.xyz), dot(q, v.xyz));
                    float _e98 = nearest;
                    nearest = min(_e98, dot(q, light.xyz));
                }
            }
            float _e105 = nearest;
            if ((_e105 > (light.w + slack))) {
                continue;
            }
            uint corners_1 = uint(v.w);
            apart = false;
            int e_end5_ = int(corners_1);
            e = 0;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e185 = e;
                    e = (_e185 + 1);
                }
                loop_init_3 = false;
                int _e116 = e;
                if ((_e116 < e_end5_)) {
                } else {
                    break;
                }
                {
                    int _e121 = e;
                    vec4 at = b_cascades[c_1].hull[(_e121 >> 1u)];
                    int _e128 = e;
                    vec2 a_1 = (((_e128 & 1) != 0) ? at.zw : at.xy);
                    int _e134 = e;
                    uint _e137 = (uint(_e134) + 1u);
                    uint next = (_e137 - corners_1 * (_e137 / corners_1));
                    vec4 to = b_cascades[c_1].hull[(next >> 1u)];
                    vec2 b = (((next & 1u) != 0u) ? to.zw : to.xy);
                    vec2 axis_1 = vec2((b.y - a_1.y), (a_1.x - b.x));
                    box_low = 3.4e38;
                    k_1 = 0;
                    bool loop_init_4 = true;
                    while(true) {
                        if (!loop_init_4) {
                            int _e174 = k_1;
                            k_1 = (_e174 + 1);
                        }
                        loop_init_4 = false;
                        int _e165 = k_1;
                        if ((_e165 < 8)) {
                        } else {
                            break;
                        }
                        {
                            float _e167 = box_low;
                            int _e168 = k_1;
                            vec2 _e170 = points[_e168];
                            box_low = min(_e167, dot(axis_1, _e170));
                        }
                    }
                    float _e176 = box_low;
                    Range _e177 = along_hull_buf0_(c_1, corners_1, axis_1);
                    if ((_e176 > (_e177.high + (slack * length(axis_1))))) {
                        apart = true;
                        break;
                    }
                }
            }
            a = 0;
            bool loop_init_5 = true;
            while(true) {
                if (!loop_init_5) {
                    int _e241 = a;
                    a = (_e241 + 1);
                }
                loop_init_5 = false;
                int _e190 = a;
                if ((_e190 < 3)) {
                } else {
                    break;
                }
                {
                    bool _e192 = apart;
                    if (_e192) {
                        break;
                    }
                    int _e193 = a;
                    int _e195 = a;
                    vec2 axis_2 = vec2(v[_e193], -(u[_e195]));
                    float l = length(axis_2);
                    if ((l < 1e-6)) {
                        continue;
                    }
                    Range _e202 = along_hull_buf0_(c_1, corners_1, axis_2);
                    box = Range(3.4e38, -3.4e38);
                    k_2 = 0;
                    bool loop_init_6 = true;
                    while(true) {
                        if (!loop_init_6) {
                            int _e224 = k_2;
                            k_2 = (_e224 + 1);
                        }
                        loop_init_6 = false;
                        int _e210 = k_2;
                        if ((_e210 < 8)) {
                        } else {
                            break;
                        }
                        {
                            int _e212 = k_2;
                            vec2 _e214 = points[_e212];
                            float s_1 = dot(axis_2, _e214);
                            float _e217 = box.low;
                            float _e220 = box.high;
                            box = Range(min(_e217, s_1), max(_e220, s_1));
                        }
                    }
                    float _e227 = box.low;
                    float _e234 = box.high;
                    if (((_e227 > (_e202.high + (slack * l))) || (_e202.low > (_e234 + (slack * l))))) {
                        apart = true;
                    }
                }
            }
            bool _e243 = apart;
            if (!(_e243)) {
                uint _e245 = mask;
                mask = (_e245 | (1u << uint(c_1)));
            }
        }
    }
    uint _e255 = mask;
    b_masks[i] = _e255;
    return;
}

)")};

inline Kernel casters() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6}), 3};
}

} // namespace nemi::compute::shadow_casters
