// Made by tools/fledge/shaders.py from ray_boxes.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::ray_boxes {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Hit {
    bool hit;
    float t;
};

)"),
NEMI_MSL_SOURCE(R"(struct Node {
    float4 low;
    float4 high;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(struct Box {
    float4 low;
    float4 high;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(struct Ray {
    float4 origin;
    float4 way;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Hit miss() {
    return S1_Hit{false, 0.0f};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Hit at(float t) {
    return S1_Hit{true, t};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Hit enter(float3 o, float3 d, float3 low, float3 high, float from, float to) {
    float near = from;
    float far = to;
    for (int a = 0, a_end1 = 3; a < a_end1; a++) {
        if (!(low[a] <= high[a])) {
            return miss();
        }
        if (d[a] == 0.0f) {
            if ((o[a] < low[a]) || (o[a] > high[a])) {
                return miss();
            }
            continue;
        }
        float t1 = (low[a] - o[a]) / d[a];
        float t2 = (high[a] - o[a]) / d[a];
        near = max(near, min(t1, t2));
        far = min(far, max(t1, t2));
    }
    if (!(near <= far)) {
        return miss();
    }
    return at(near);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Node* nodes [[buffer(0)]], const device Box* boxes [[buffer(1)]], const device Ray* rays [[buffer(2)]], device uint2* hits [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    float4 o = rays[i].origin;
    float4 d = rays[i].way;
    uint best = uint(4294967295u);
    float best_t = d.w;
    for (int root = 0, root_end2 = int(params.info.w); root < root_end2; root++) {
        uint node = nodes[root].info.x;
        uint end = nodes[root].info.z;
        if (((node < params.info.w) || (node >= end)) || (end > params.info.z)) {
            continue;
        }
        for (int step_ = 0, step__end3 = 127; step_ < step__end3; step_++) {
            if (node >= end) {
                break;
            }
            uint4 info = nodes[node].info;
            if (info.w == 0u) {
                if (!enter(o.xyz, d.xyz, nodes[node].low.xyz, nodes[node].high.xyz, o.w, best_t).hit) {
                    node = info.z;
                    continue;
                }
            }
            if (info.y == 0u) {
                node = node + 1u;
                continue;
            }
            for (int j = int(info.x), j_end4 = int(min(info.x + info.y, params.info.y)); j < j_end4; j++) {
                S1_Hit hit = enter(o.xyz, d.xyz, boxes[j].low.xyz, boxes[j].high.xyz, o.w, best_t);
                uint number = boxes[j].info.x;
                if (hit.hit && (((best == 4294967295u) || (hit.t < best_t)) || ((hit.t == best_t) && (number < best)))) {
                    best = number;
                    best_t = hit.t;
                }
            }
            node = info.z;
        }
    }
    hits[i] = uint2(best, select(as_type<uint>(best_t), uint(0), best == 4294967295u));
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Hit {
    bool hit;
    float t;
};
struct Node {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct Box {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct Ray {
    vec4 origin;
    vec4 way;
};
struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Box b_boxes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { Ray b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uvec2 b_hits[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Hit miss() {
    return S1_Hit(false, 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Hit enter(vec3 o, vec3 d, vec3 low, vec3 high, float from, float to) {
    float near = 0.0;
    float far = 0.0;
    int a = 0;
    bool local_1 = false;
    near = from;
    far = to;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e63 = a;
            a = (_e63 + 1);
        }
        loop_init = false;
        int _e11 = a;
        if ((_e11 < 3)) {
        } else {
            break;
        }
        {
            int _e13 = a;
            int _e15 = a;
            if (!((low[_e13] <= high[_e15]))) {
                S1_Hit _e19 = miss();
                return _e19;
            }
            int _e20 = a;
            if ((d[_e20] == 0.0)) {
                int _e24 = a;
                int _e26 = a;
                if (!((o[_e24] < low[_e26]))) {
                    int _e32 = a;
                    int _e34 = a;
                    local_1 = (o[_e32] > high[_e34]);
                } else {
                    local_1 = true;
                }
                bool _e38 = local_1;
                if (_e38) {
                    S1_Hit _e39 = miss();
                    return _e39;
                }
                continue;
            }
            int _e40 = a;
            int _e42 = a;
            int _e45 = a;
            float t1_ = ((low[_e40] - o[_e42]) / d[_e45]);
            int _e48 = a;
            int _e50 = a;
            int _e53 = a;
            float t2_ = ((high[_e48] - o[_e50]) / d[_e53]);
            float _e56 = near;
            near = max(_e56, min(t1_, t2_));
            float _e59 = far;
            far = min(_e59, max(t1_, t2_));
        }
    }
    float _e65 = near;
    float _e66 = far;
    if (!((_e65 <= _e66))) {
        S1_Hit _e69 = miss();
        return _e69;
    }
    float t_2_ = near;
    return S1_Hit(true, t_2_);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint best = 4294967295u;
    float best_t = 0.0;
    int root = 0;
    uint node = 0u;
    int step_ = 0;
    int j = 0;
    bool local = false;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.x)) {
        return;
    }
    vec4 o_1 = b_rays[i].origin;
    vec4 d_1 = b_rays[i].way;
    best_t = d_1.w;
    int root_end3_ = int(params.info.w);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e154 = root;
            root = (_e154 + 1);
        }
        loop_init_1 = false;
        int _e24 = root;
        if ((_e24 < root_end3_)) {
        } else {
            break;
        }
        {
            int _e27 = root;
            uint _e31 = b_nodes[_e27].info.x;
            node = _e31;
            int _e34 = root;
            uint end = b_nodes[_e34].info.z;
            uint _e39 = node;
            uint _e43 = node;
            if ((((_e39 < params.info.w) || (_e43 >= end)) || (end > params.info.z))) {
                continue;
            }
            step_ = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e151 = step_;
                    step_ = (_e151 + 1);
                }
                loop_init_2 = false;
                int _e53 = step_;
                if ((_e53 < 127)) {
                } else {
                    break;
                }
                {
                    uint _e55 = node;
                    if ((_e55 >= end)) {
                        break;
                    }
                    uint _e58 = node;
                    uvec4 info = b_nodes[_e58].info;
                    if ((info.w == 0u)) {
                        uint _e68 = node;
                        vec4 _e71 = b_nodes[_e68].low;
                        uint _e74 = node;
                        vec4 _e77 = b_nodes[_e74].high;
                        float _e80 = best_t;
                        S1_Hit _e81 = enter(o_1.xyz, d_1.xyz, _e71.xyz, _e77.xyz, o_1.w, _e80);
                        if (!(_e81.hit)) {
                            node = info.z;
                            continue;
                        }
                    }
                    if ((info.y == 0u)) {
                        uint _e88 = node;
                        node = (_e88 + 1u);
                        continue;
                    }
                    int j_end5_ = int(min((info.x + info.y), params.info.y));
                    j = int(info.x);
                    bool loop_init_3 = true;
                    while(true) {
                        if (!loop_init_3) {
                            int _e147 = j;
                            j = (_e147 + 1);
                        }
                        loop_init_3 = false;
                        int _e101 = j;
                        if ((_e101 < j_end5_)) {
                        } else {
                            break;
                        }
                        {
                            int _e106 = j;
                            vec4 _e109 = b_boxes[_e106].low;
                            int _e112 = j;
                            vec4 _e115 = b_boxes[_e112].high;
                            float _e118 = best_t;
                            S1_Hit _e119 = enter(o_1.xyz, d_1.xyz, _e109.xyz, _e115.xyz, o_1.w, _e118);
                            int _e121 = j;
                            uint number = b_boxes[_e121].info.x;
                            if (_e119.hit) {
                                uint _e129 = best;
                                float _e133 = best_t;
                                float _e137 = best_t;
                                uint _e139 = best;
                                local = (((_e129 == 4294967295u) || (_e119.t < _e133)) || ((_e119.t == _e137) && (number < _e139)));
                            } else {
                                local = false;
                            }
                            bool _e144 = local;
                            if (_e144) {
                                best = number;
                                best_t = _e119.t;
                            }
                        }
                    }
                    node = info.z;
                }
            }
        }
    }
    uint _e158 = best;
    float _e159 = best_t;
    uint _e162 = best;
    b_hits[i] = uvec2(_e158, ((_e162 == 4294967295u) ? 0u : floatBitsToUint(_e159)));
    return;
}

)")};

inline Kernel firstHits() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8}), 4};
}

} // namespace nemi::compute::ray_boxes
