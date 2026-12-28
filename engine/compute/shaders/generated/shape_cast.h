// Made by tools/fledge/shaders.py from shape_cast.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::shape_cast {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Hit {
    bool hit;
    float t;
};

)"),
NEMI_MSL_SOURCE(R"(struct Shape {
    float4 origin;
    float4 way;
    float4 extent;
};

)"),
NEMI_MSL_SOURCE(R"(struct Node {
    float4 low;
    float4 high;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(struct Body {
    float4 low;
    float4 high;
    uint4 info;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Hit edge(float3 o, float3 d, int axis, float p, float q, float low, float high, float radius, float from, float to) {
    int next = (axis + 1) % 3;
    int after = (axis + 2) % 3;
    float x = o[next] - p;
    float y = o[after] - q;
    float outside = x * x + y * y - radius * radius;
    if (outside <= 0.0f) {
        if ((o[axis] >= low) && (o[axis] <= high)) {
            return at(from);
        }
        return miss();
    }
    float a = d[next] * d[next] + d[after] * d[after];
    if (!(a > 0.0f)) {
        return miss();
    }
    float b = x * d[next] + y * d[after];
    float root = b * b - a * outside;
    if ((b >= 0.0f) || (root < 0.0f)) {
        return miss();
    }
    float t = ((-b) - sqrt(root)) / a;
    if (!(t <= to)) {
        return miss();
    }
    float first = max(t, from);
    float along = o[axis] + d[axis] * first;
    if ((along < low) || (along > high)) {
        return miss();
    }
    return at(first);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Hit ball(float3 o, float3 d, float3 centre, float radius, float from, float to) {
    float3 c = o - centre;
    float outside = c.x * c.x + c.y * c.y + c.z * c.z - radius * radius;
    if (outside <= 0.0f) {
        return at(from);
    }
    float a = d.x * d.x + d.y * d.y + d.z * d.z;
    if (!(a > 0.0f)) {
        return miss();
    }
    float b = c.x * d.x + c.y * d.y + c.z * d.z;
    float root = b * b - a * outside;
    if ((b >= 0.0f) || (root < 0.0f)) {
        return miss();
    }
    float t = ((-b) - sqrt(root)) / a;
    if (!(t <= to)) {
        return miss();
    }
    return at(max(t, from));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Hit cast(Shape s, float3 box_low, float3 box_high, float to) {
    if (!(((box_low.x <= box_high.x) && (box_low.y <= box_high.y)) && (box_low.z <= box_high.z))) {
        return miss();
    }
    float3 o = s.origin.xyz;
    float3 d = s.way.xyz;
    float from = s.origin.w;
    float radius = s.extent.w;
    float3 low = box_low - s.extent.xyz;
    float3 high = box_high + s.extent.xyz;
    S1_Hit best = S1_Hit{false, to};
    for (int a = 0, a_end2 = 3; a < a_end2; a++) {
        float3 l = low;
        float3 h = high;
        l[a] = l[a] - radius;
        h[a] = h[a] + radius;
        S1_Hit hit = enter(o, d, l, h, from, best.t);
        if (hit.hit && (hit.t <= best.t)) {
            best = hit;
        }
    }
    if (radius > 0.0f) {
        for (int a = 0, a_end3 = 3; a < a_end3; a++) {
            int next = (a + 1) % 3;
            int after = (a + 2) % 3;
            for (int k = 0, k_end4 = 4; k < k_end4; k++) {
                S1_Hit hit = edge(o, d, a, select(low[next], high[next], (k & 1) != 0), select(low[after], high[after], (k & 2) != 0), low[a], high[a], radius, from, best.t);
                if (hit.hit && (hit.t <= best.t)) {
                    best = hit;
                }
            }
        }
        for (int k = 0, k_end5 = 8; k < k_end5; k++) {
            float3 corner = float3(select(low.x, high.x, (k & 1) != 0), select(low.y, high.y, (k & 2) != 0), select(low.z, high.z, (k & 4) != 0));
            S1_Hit hit = ball(o, d, corner, radius, from, best.t);
            if (hit.hit && (hit.t <= best.t)) {
                best = hit;
            }
        }
    }
    return best;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Node* nodes [[buffer(0)]], const device Body* bodies [[buffer(1)]], const device Shape* shapes [[buffer(2)]], device uint2* hits [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    Shape s = shapes[i];
    uint best = uint(4294967295u);
    float best_t = s.way.w;
    hits[i] = uint2(best, uint(0));
    if (!((s.origin.w <= s.way.w) && (min(min(s.extent.x, s.extent.y), min(s.extent.z, s.extent.w)) >= 0.0f))) {
        return;
    }
    float3 grow = s.extent.xyz + float3(s.extent.w);
    for (int root = 0, root_end6 = int(params.info.w); root < root_end6; root++) {
        uint node = nodes[root].info.x;
        uint end = nodes[root].info.z;
        if (((node < params.info.w) || (node >= end)) || (end > params.info.z)) {
            continue;
        }
        for (int step_ = 0, step__end7 = 127; step_ < step__end7; step_++) {
            if (node >= end) {
                break;
            }
            uint4 info = nodes[node].info;
            if (info.w == 0u) {
                if (!enter(s.origin.xyz, s.way.xyz, nodes[node].low.xyz - grow, nodes[node].high.xyz + grow, s.origin.w, best_t).hit) {
                    node = info.z;
                    continue;
                }
            }
            if (info.y == 0u) {
                node = node + 1u;
                continue;
            }
            for (int j = int(info.x), j_end8 = int(min(info.x + info.y, params.info.y)); j < j_end8; j++) {
                S1_Hit hit = cast(s, bodies[j].low.xyz, bodies[j].high.xyz, best_t);
                uint body = bodies[j].info.x;
                if (hit.hit && (((best == 4294967295u) || (hit.t < best_t)) || ((hit.t == best_t) && (body < best)))) {
                    best = body;
                    best_t = hit.t;
                }
            }
            node = info.z;
        }
    }
    if (best != 4294967295u) {
        hits[i] = uint2(best, as_type<uint>(best_t));
    }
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
struct Shape {
    vec4 origin;
    vec4 way;
    vec4 extent;
};
struct Node {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct Body {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Body b_bodies[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { Shape b_shapes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uvec2 b_hits[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Hit miss() {
    return S1_Hit(false, 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Hit at(float t) {
    return S1_Hit(true, t);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Hit enter(vec3 o, vec3 d, vec3 low, vec3 high, float from, float to) {
    float near = 0.0;
    float far = 0.0;
    int a = 0;
    bool local_2 = false;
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
                    local_2 = (o[_e32] > high[_e34]);
                } else {
                    local_2 = true;
                }
                bool _e38 = local_2;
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
    float _e70 = near;
    S1_Hit _e71 = at(_e70);
    return _e71;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Hit edge(vec3 o_1, vec3 d_1, int axis, float p, float q, float low_1, float high_1, float radius, float from_1, float to_1) {
    bool local_3 = false;
    int _e11 = (axis + 1);
    int next = (_e11 - 3 * (_e11 / 3));
    int _e15 = (axis + 2);
    int after = (_e15 - 3 * (_e15 / 3));
    float x = (o_1[next] - p);
    float y = (o_1[after] - q);
    float outside = (((x * x) + (y * y)) - (radius * radius));
    if ((outside <= 0.0)) {
        if ((o_1[axis] >= low_1)) {
            local_3 = (o_1[axis] <= high_1);
        } else {
            local_3 = false;
        }
        bool _e36 = local_3;
        if (_e36) {
            S1_Hit _e37 = at(from_1);
            return _e37;
        }
        S1_Hit _e38 = miss();
        return _e38;
    }
    float a_3 = ((d_1[next] * d_1[next]) + (d_1[after] * d_1[after]));
    if (!((a_3 > 0.0))) {
        S1_Hit _e49 = miss();
        return _e49;
    }
    float b = ((x * d_1[next]) + (y * d_1[after]));
    float root_1 = ((b * b) - (a_3 * outside));
    if (((b >= 0.0) || (root_1 < 0.0))) {
        S1_Hit _e63 = miss();
        return _e63;
    }
    float t_1 = ((-(b) - sqrt(root_1)) / a_3);
    if (!((t_1 <= to_1))) {
        S1_Hit _e70 = miss();
        return _e70;
    }
    float first = max(t_1, from_1);
    float along = (o_1[axis] + (d_1[axis] * first));
    if (((along < low_1) || (along > high_1))) {
        S1_Hit _e79 = miss();
        return _e79;
    }
    S1_Hit _e80 = at(first);
    return _e80;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Hit ball(vec3 o_2, vec3 d_2, vec3 centre, float radius_1, float from_2, float to_2) {
    vec3 c = (o_2 - centre);
    float outside_1 = ((((c.x * c.x) + (c.y * c.y)) + (c.z * c.z)) - (radius_1 * radius_1));
    if ((outside_1 <= 0.0)) {
        S1_Hit _e22 = at(from_2);
        return _e22;
    }
    float a_4 = (((d_2.x * d_2.x) + (d_2.y * d_2.y)) + (d_2.z * d_2.z));
    if (!((a_4 > 0.0))) {
        S1_Hit _e37 = miss();
        return _e37;
    }
    float b_1 = (((c.x * d_2.x) + (c.y * d_2.y)) + (c.z * d_2.z));
    float root_2 = ((b_1 * b_1) - (a_4 * outside_1));
    if (((b_1 >= 0.0) || (root_2 < 0.0))) {
        S1_Hit _e57 = miss();
        return _e57;
    }
    float t_2 = ((-(b_1) - sqrt(root_2)) / a_4);
    if (!((t_2 <= to_2))) {
        S1_Hit _e64 = miss();
        return _e64;
    }
    S1_Hit _e66 = at(max(t_2, from_2));
    return _e66;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Hit cast_(Shape s, vec3 box_low, vec3 box_high, float to_3) {
    S1_Hit best_1 = S1_Hit(false, 0.0);
    int a_1 = 0;
    vec3 l = vec3(0.0);
    vec3 h = vec3(0.0);
    int a_2 = 0;
    int k = 0;
    int k_1 = 0;
    if (!((((box_low.x <= box_high.x) && (box_low.y <= box_high.y)) && (box_low.z <= box_high.z)))) {
        S1_Hit _e16 = miss();
        return _e16;
    }
    vec3 o_3 = s.origin.xyz;
    vec3 d_3 = s.way.xyz;
    float from_3 = s.origin.w;
    float radius_2 = s.extent.w;
    vec3 low_2 = (box_low - s.extent.xyz);
    vec3 high_2 = (box_high + s.extent.xyz);
    best_1 = S1_Hit(false, to_3);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e65 = a_1;
            a_1 = (_e65 + 1);
        }
        loop_init_1 = false;
        int _e37 = a_1;
        if ((_e37 < 3)) {
        } else {
            break;
        }
        {
            l = low_2;
            h = high_2;
            int _e41 = a_1;
            int _e43 = a_1;
            float _e45 = l[_e43];
            l[_e41] = (_e45 - radius_2);
            int _e47 = a_1;
            int _e49 = a_1;
            float _e51 = h[_e49];
            h[_e47] = (_e51 + radius_2);
            vec3 _e53 = l;
            vec3 _e54 = h;
            float _e56 = best_1.t;
            S1_Hit _e57 = enter(o_3, d_3, _e53, _e54, from_3, _e56);
            float _e61 = best_1.t;
            if ((_e57.hit && (_e57.t <= _e61))) {
                best_1 = _e57;
            }
        }
    }
    if ((radius_2 > 0.0)) {
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e123 = a_2;
                a_2 = (_e123 + 1);
            }
            loop_init_2 = false;
            int _e72 = a_2;
            if ((_e72 < 3)) {
            } else {
                break;
            }
            {
                int _e74 = a_2;
                int _e76 = (_e74 + 1);
                int next_1 = (_e76 - 3 * (_e76 / 3));
                int _e79 = a_2;
                int _e81 = (_e79 + 2);
                int after_1 = (_e81 - 3 * (_e81 / 3));
                k = 0;
                bool loop_init_3 = true;
                while(true) {
                    if (!loop_init_3) {
                        int _e120 = k;
                        k = (_e120 + 1);
                    }
                    loop_init_3 = false;
                    int _e87 = k;
                    if ((_e87 < 4)) {
                    } else {
                        break;
                    }
                    {
                        int _e89 = a_2;
                        int _e92 = k;
                        int _e100 = k;
                        int _e106 = a_2;
                        int _e108 = a_2;
                        float _e111 = best_1.t;
                        S1_Hit _e112 = edge(o_3, d_3, _e89, (((_e92 & 1) != 0) ? high_2[next_1] : low_2[next_1]), (((_e100 & 2) != 0) ? high_2[after_1] : low_2[after_1]), low_2[_e106], high_2[_e108], radius_2, from_3, _e111);
                        float _e116 = best_1.t;
                        if ((_e112.hit && (_e112.t <= _e116))) {
                            best_1 = _e112;
                        }
                    }
                }
            }
        }
        bool loop_init_4 = true;
        while(true) {
            if (!loop_init_4) {
                int _e165 = k_1;
                k_1 = (_e165 + 1);
            }
            loop_init_4 = false;
            int _e128 = k_1;
            if ((_e128 < 8)) {
            } else {
                break;
            }
            {
                int _e132 = k_1;
                int _e140 = k_1;
                int _e148 = k_1;
                vec3 corner = vec3((((_e132 & 1) != 0) ? high_2.x : low_2.x), (((_e140 & 2) != 0) ? high_2.y : low_2.y), (((_e148 & 4) != 0) ? high_2.z : low_2.z));
                float _e156 = best_1.t;
                S1_Hit _e157 = ball(o_3, d_3, corner, radius_2, from_3, _e156);
                float _e161 = best_1.t;
                if ((_e157.hit && (_e157.t <= _e161))) {
                    best_1 = _e157;
                }
            }
        }
    }
    S1_Hit _e167 = best_1;
    return _e167;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint best = 4294967295u;
    float best_t = 0.0;
    bool local = false;
    int root = 0;
    uint node = 0u;
    int step_ = 0;
    int j = 0;
    bool local_1 = false;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.x)) {
        return;
    }
    Shape s_1 = b_shapes[i];
    best_t = s_1.way.w;
    uint _e17 = best;
    b_hits[i] = uvec2(_e17, 0u);
    if ((s_1.origin.w <= s_1.way.w)) {
        local = (min(min(s_1.extent.x, s_1.extent.y), min(s_1.extent.z, s_1.extent.w)) >= 0.0);
    } else {
        local = false;
    }
    bool _e41 = local;
    if (!(_e41)) {
        return;
    }
    vec3 grow = (s_1.extent.xyz + vec3(s_1.extent.w));
    int root_end6_ = int(params.info.w);
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e186 = root;
            root = (_e186 + 1);
        }
        loop_init_5 = false;
        int _e54 = root;
        if ((_e54 < root_end6_)) {
        } else {
            break;
        }
        {
            int _e57 = root;
            uint _e61 = b_nodes[_e57].info.x;
            node = _e61;
            int _e64 = root;
            uint end = b_nodes[_e64].info.z;
            uint _e69 = node;
            uint _e73 = node;
            if ((((_e69 < params.info.w) || (_e73 >= end)) || (end > params.info.z))) {
                continue;
            }
            step_ = 0;
            bool loop_init_6 = true;
            while(true) {
                if (!loop_init_6) {
                    int _e183 = step_;
                    step_ = (_e183 + 1);
                }
                loop_init_6 = false;
                int _e83 = step_;
                if ((_e83 < 127)) {
                } else {
                    break;
                }
                {
                    uint _e85 = node;
                    if ((_e85 >= end)) {
                        break;
                    }
                    uint _e88 = node;
                    uvec4 info = b_nodes[_e88].info;
                    if ((info.w == 0u)) {
                        uint _e100 = node;
                        vec4 _e103 = b_nodes[_e100].low;
                        uint _e107 = node;
                        vec4 _e110 = b_nodes[_e107].high;
                        float _e115 = best_t;
                        S1_Hit _e116 = enter(s_1.origin.xyz, s_1.way.xyz, (_e103.xyz - grow), (_e110.xyz + grow), s_1.origin.w, _e115);
                        if (!(_e116.hit)) {
                            node = info.z;
                            continue;
                        }
                    }
                    if ((info.y == 0u)) {
                        uint _e123 = node;
                        node = (_e123 + 1u);
                        continue;
                    }
                    int j_end8_ = int(min((info.x + info.y), params.info.y));
                    j = int(info.x);
                    bool loop_init_7 = true;
                    while(true) {
                        if (!loop_init_7) {
                            int _e179 = j;
                            j = (_e179 + 1);
                        }
                        loop_init_7 = false;
                        int _e136 = j;
                        if ((_e136 < j_end8_)) {
                        } else {
                            break;
                        }
                        {
                            int _e139 = j;
                            vec4 _e142 = b_bodies[_e139].low;
                            int _e145 = j;
                            vec4 _e148 = b_bodies[_e145].high;
                            float _e150 = best_t;
                            S1_Hit _e151 = cast_(s_1, _e142.xyz, _e148.xyz, _e150);
                            int _e153 = j;
                            uint body = b_bodies[_e153].info.x;
                            if (_e151.hit) {
                                uint _e161 = best;
                                float _e165 = best_t;
                                float _e169 = best_t;
                                uint _e171 = best;
                                local_1 = (((_e161 == 4294967295u) || (_e151.t < _e165)) || ((_e151.t == _e169) && (body < _e171)));
                            } else {
                                local_1 = false;
                            }
                            bool _e176 = local_1;
                            if (_e176) {
                                best = body;
                                best_t = _e151.t;
                            }
                        }
                    }
                    node = info.z;
                }
            }
        }
    }
    uint _e188 = best;
    if ((_e188 != 4294967295u)) {
        uint _e193 = best;
        float _e194 = best_t;
        b_hits[i] = uvec2(_e193, floatBitsToUint(_e194));
        return;
    } else {
        return;
    }
}

)")};

inline Kernel firstHits() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}), 4};
}

} // namespace nemi::compute::shape_cast
