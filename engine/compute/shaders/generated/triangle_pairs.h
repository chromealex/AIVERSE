// Made by tools/fledge/shaders.py from triangle_pairs.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::triangle_pairs {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Triangle {
    float3 a;
    float3 b;
    float3 c;
};

)"),
NEMI_MSL_SOURCE(R"(struct Apart {
    float3 axis;
    float gap;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 edge(Triangle t, int k) {
    if (k == 0) {
        return t.b - t.a;
    }
    if (k == 1) {
        return t.c - t.b;
    }
    return t.a - t.c;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Apart apart(Triangle a, Triangle b, float3 centers) {
    float3 na = normalize(cross(a.b - a.a, a.c - a.a));
    float3 nb = normalize(cross(b.b - b.a, b.c - b.a));
    float3 turn = cross(na, nb);
    bool is_parallel = dot(turn, turn) < 1e-10f;
    float3 beside = cross(na, centers);
    bool flat = (is_parallel && (abs(dot(na, b.a - a.a)) < 1e-6f)) && (dot(beside, beside) > 1e-10f);
    Apart best = Apart{na, -1e30f};
    int first = 0;
    if (flat) {
        first = 1;
    }
    int last = 11;
    if (is_parallel) {
        last = 7;
    }
    for (int k = first, k_end1 = last; k < k_end1; k++) {
        float3 axis = na;
        if (is_parallel) {
            if (k > 3) {
                axis = cross(na, edge(b, k - 4));
            } else if (k > 0) {
                axis = cross(na, edge(a, k - 1));
            }
        } else if (k == 1) {
            axis = nb;
        } else if (k > 1) {
            axis = cross(edge(a, (k - 2) / 3), edge(b, (k - 2) % 3));
        }
        if (dot(axis, axis) < 1e-20f) {
            continue;
        }
        axis = normalize(axis);
        float3 pa = float3(dot(axis, a.a), dot(axis, a.b), dot(axis, a.c));
        float3 pb = float3(dot(axis, b.a), dot(axis, b.b), dot(axis, b.c));
        float ahead = min(pb.x, min(pb.y, pb.z)) - max(pa.x, max(pa.y, pa.z));
        float behind = min(pa.x, min(pa.y, pa.z)) - max(pb.x, max(pb.y, pb.z));
        float gap = max(ahead, behind);
        if (gap > best.gap) {
            bool turned = behind > ahead;
            if (abs(ahead - behind) < 1e-6f) {
                turned = dot(axis, centers) < 0.0f;
            }
            if (turned) {
                axis = -axis;
            }
            best = Apart{axis, gap};
        }
    }
    return best;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Triangle triangle_buf0(const device float4* points, uint at) {
    return Triangle{points[at].xyz, points[at + 1u].xyz, points[at + 2u].xyz};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* pairs [[buffer(0)]], device float4* found [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.x) {
        return;
    }
    uint at = 7u * id.x;
    Apart best = apart(triangle_buf0(pairs, at), triangle_buf0(pairs, at + 3u), pairs[at + 6u].xyz);
    found[id.x] = float4(best.axis, best.gap);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Triangle part_way(Triangle from, Triangle to, float t) {
    return Triangle{mix(from.a, to.a, t), mix(from.b, to.b, t), mix(from.c, to.c, t)};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* pairs [[buffer(0)]], device float4* found [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.x) {
        return;
    }
    uint at = 12u * id.x;
    float skin = pairs[at].w;
    Triangle a0 = triangle_buf0(pairs, at);
    Triangle b0 = triangle_buf0(pairs, at + 3u);
    Triangle a1 = triangle_buf0(pairs, at + 6u);
    Triangle b1 = triangle_buf0(pairs, at + 9u);
    float time = 0.0f;
    float part = 1.0f;
    float3 axis = float3(0.0f);
    for (int n = 0, n_end2 = 64; n < n_end2; n++) {
        Triangle a = part_way(a0, a1, time);
        Triangle b = part_way(b0, b1, time);
        Apart best = apart(a, b, b.a - a.a);
        axis = best.axis;
        float fastest = max(max(dot(axis, a1.a - a0.a), dot(axis, a1.b - a0.b)), dot(axis, a1.c - a0.c));
        float slowest = min(min(dot(axis, b1.a - b0.a), dot(axis, b1.b - b0.b)), dot(axis, b1.c - b0.c));
        float closing = fastest - slowest;
        if (best.gap <= skin + 1e-6f) {
            if ((time > 0.0f) || ((best.gap > 0.0f) && (closing > 0.0f))) {
                part = time;
            }
            break;
        }
        if (closing <= 0.0f) {
            break;
        }
        float next = time + (best.gap - skin) / closing;
        if (next >= 1.0f) {
            break;
        }
        if ((next <= time) || (n == 63)) {
            part = time;
            break;
        }
        time = next;
    }
    found[id.x] = float4(axis, part);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* pairs [[buffer(0)]], device float4* found [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.x) {
        return;
    }
    uint at = 5u * id.x;
    float3 v = pairs[at].xyz;
    float mass = pairs[at].w;
    float3 axis = pairs[at + 1u].xyz;
    float4 a = pairs[at + 2u];
    float4 b = pairs[at + 3u];
    float into = dot(v, axis);
    float3 turn_a = cross(a.xyz, axis);
    float3 turn_b = cross(b.xyz, axis);
    float weight = mass + a.w * dot(turn_a, turn_a) + b.w * dot(turn_b, turn_b);
    float hit = 0.0f;
    if ((weight > 0.0f) && (into < 0.0f)) {
        hit = (-(1.0f + pairs[at + 4u].x)) * into / weight;
    }
    float3 impulse = hit * axis;
    float3 after = v + (hit * mass * axis + hit * a.w * cross(turn_a, a.xyz) + hit * b.w * cross(turn_b, b.xyz));
    float3 slip = after - dot(after, axis) * axis;
    float speed = length(slip);
    float friction = pairs[at + 4u].y;
    if (((speed > 1e-6f) && (friction > 0.0f)) && (hit > 0.0f)) {
        float3 t = 1.0f / speed * slip;
        float3 ta = cross(a.xyz, t);
        float3 tb = cross(b.xyz, t);
        impulse = impulse - min(friction * hit, speed / (mass + a.w * dot(ta, ta) + b.w * dot(tb, tb))) * t;
    }
    found[id.x] = float4(impulse, hit);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Triangle {
    vec3 a;
    vec3 b;
    vec3 c;
};
struct Apart {
    vec3 axis;
    float gap;
};
struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_pairs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { vec4 b_found[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(vec3 edge(Triangle t, int k) {
    if ((k == 0)) {
        return (t.b - t.a);
    }
    if ((k == 1)) {
        return (t.c - t.b);
    }
    return (t.a - t.c);
}

)"),
NEMI_COMPUTE_GLSL(R"(Apart apart(Triangle a, Triangle b, vec3 centers) {
    Apart best = Apart(vec3(0.0), 0.0);
    int first = 0;
    int last = 11;
    int k_1 = 0;
    vec3 axis_1 = vec3(0.0);
    bool turned = false;
    vec3 na = normalize(cross((a.b - a.a), (a.c - a.a)));
    vec3 nb = normalize(cross((b.b - b.a), (b.c - b.a)));
    vec3 turn = cross(na, nb);
    bool is_parallel = (dot(turn, turn) < 1e-10);
    vec3 beside = cross(na, centers);
    bool flat_ = ((is_parallel && (abs(dot(na, (b.a - a.a))) < 1e-6)) && (dot(beside, beside) > 1e-10));
    best = Apart(na, -1e30);
    if (flat_) {
        first = 1;
    }
    if (is_parallel) {
        last = 7;
    }
    int k_end1_ = last;
    int _e46 = first;
    k_1 = _e46;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e155 = k_1;
            k_1 = (_e155 + 1);
        }
        loop_init = false;
        int _e48 = k_1;
        if ((_e48 < k_end1_)) {
        } else {
            break;
        }
        {
            axis_1 = na;
            if (is_parallel) {
                int _e51 = k_1;
                if ((_e51 > 3)) {
                    int _e54 = k_1;
                    vec3 _e57 = edge(b, (_e54 - 4));
                    axis_1 = cross(na, _e57);
                } else {
                    int _e59 = k_1;
                    if ((_e59 > 0)) {
                        int _e62 = k_1;
                        vec3 _e65 = edge(a, (_e62 - 1));
                        axis_1 = cross(na, _e65);
                    }
                }
            } else {
                int _e67 = k_1;
                if ((_e67 == 1)) {
                    axis_1 = nb;
                } else {
                    int _e70 = k_1;
                    if ((_e70 > 1)) {
                        int _e73 = k_1;
                        vec3 _e78 = edge(a, ((_e73 - 2) / 3));
                        int _e79 = k_1;
                        int _e81 = (_e79 - 2);
                        vec3 _e84 = edge(b, (_e81 - 3 * (_e81 / 3)));
                        axis_1 = cross(_e78, _e84);
                    }
                }
            }
            vec3 _e86 = axis_1;
            vec3 _e87 = axis_1;
            if ((dot(_e86, _e87) < 1e-20)) {
                continue;
            }
            vec3 _e91 = axis_1;
            axis_1 = normalize(_e91);
            vec3 _e93 = axis_1;
            vec3 _e96 = axis_1;
            vec3 _e99 = axis_1;
            vec3 pa = vec3(dot(_e93, a.a), dot(_e96, a.b), dot(_e99, a.c));
            vec3 _e103 = axis_1;
            vec3 _e106 = axis_1;
            vec3 _e109 = axis_1;
            vec3 pb = vec3(dot(_e103, b.a), dot(_e106, b.b), dot(_e109, b.c));
            float ahead = (min(pb.x, min(pb.y, pb.z)) - max(pa.x, max(pa.y, pa.z)));
            float behind = (min(pa.x, min(pa.y, pa.z)) - max(pb.x, max(pb.y, pb.z)));
            float gap = max(ahead, behind);
            float _e137 = best.gap;
            if ((gap > _e137)) {
                turned = (behind > ahead);
                if ((abs((ahead - behind)) < 1e-6)) {
                    vec3 _e145 = axis_1;
                    turned = (dot(_e145, centers) < 0.0);
                }
                bool _e149 = turned;
                if (_e149) {
                    vec3 _e150 = axis_1;
                    axis_1 = -(_e150);
                }
                vec3 _e152 = axis_1;
                best = Apart(_e152, gap);
            }
        }
    }
    Apart _e157 = best;
    return _e157;
}

)"),
NEMI_COMPUTE_GLSL(R"(Triangle triangle_buf0_(uint at) {
    vec4 _e3 = b_pairs[at];
    vec4 _e9 = b_pairs[(at + 1u)];
    vec4 _e15 = b_pairs[(at + 2u)];
    return Triangle(_e3.xyz, _e9.xyz, _e15.xyz);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint _e5 = b_params.info.x;
    if ((id.x >= _e5)) {
        return;
    }
    uint at_2 = (7u * id.x);
    Triangle _e10 = triangle_buf0_(at_2);
    Triangle _e13 = triangle_buf0_((at_2 + 3u));
    vec4 _e18 = b_pairs[(at_2 + 6u)];
    Apart _e20 = apart(_e10, _e13, _e18.xyz);
    b_found[id.x] = vec4(_e20.axis, _e20.gap);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(Triangle part_way(Triangle from, Triangle to, float t_1) {
    return Triangle(mix(from.a, to.a, t_1), mix(from.b, to.b, t_1), mix(from.c, to.c, t_1));
}

)"),
NEMI_COMPUTE_GLSL(R"(Triangle triangle_buf0_res(uint at_1) {
    vec4 _e3 = b_pairs[at_1];
    vec4 _e9 = b_pairs[(at_1 + 1u)];
    vec4 _e15 = b_pairs[(at_1 + 2u)];
    return Triangle(_e3.xyz, _e9.xyz, _e15.xyz);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    float time = 0.0;
    float part = 1.0;
    vec3 axis = vec3(0.0);
    int n = 0;
    uint _e5 = b_params.info.x;
    if ((id_1.x >= _e5)) {
        return;
    }
    uint at_2 = (12u * id_1.x);
    float skin = b_pairs[at_2].w;
    Triangle _e14 = triangle_buf0_res(at_2);
    Triangle _e17 = triangle_buf0_res((at_2 + 3u));
    Triangle _e20 = triangle_buf0_res((at_2 + 6u));
    Triangle _e23 = triangle_buf0_res((at_2 + 9u));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e112 = n;
            n = (_e112 + 1);
        }
        loop_init_1 = false;
        int _e34 = n;
        if ((_e34 < 64)) {
        } else {
            break;
        }
        {
            float _e36 = time;
            Triangle _e37 = part_way(_e14, _e20, _e36);
            float _e38 = time;
            Triangle _e39 = part_way(_e17, _e23, _e38);
            Apart _e43 = apart(_e37, _e39, (_e39.a - _e37.a));
            axis = _e43.axis;
            vec3 _e45 = axis;
            vec3 _e50 = axis;
            vec3 _e56 = axis;
            float fastest = max(max(dot(_e45, (_e20.a - _e14.a)), dot(_e50, (_e20.b - _e14.b))), dot(_e56, (_e20.c - _e14.c)));
            vec3 _e62 = axis;
            vec3 _e67 = axis;
            vec3 _e73 = axis;
            float slowest = min(min(dot(_e62, (_e23.a - _e17.a)), dot(_e67, (_e23.b - _e17.b))), dot(_e73, (_e23.c - _e17.c)));
            float closing = (fastest - slowest);
            if ((_e43.gap <= (skin + 1e-6))) {
                float _e84 = time;
                if (((_e84 > 0.0) || ((_e43.gap > 0.0) && (closing > 0.0)))) {
                    float _e94 = time;
                    part = _e94;
                }
                break;
            }
            if ((closing <= 0.0)) {
                break;
            }
            float _e97 = time;
            float next = (_e97 + ((_e43.gap - skin) / closing));
            if ((next >= 1.0)) {
                break;
            }
            float _e104 = time;
            int _e106 = n;
            if (((next <= _e104) || (_e106 == 63))) {
                float _e110 = time;
                part = _e110;
                break;
            }
            time = next;
        }
    }
    vec3 _e117 = axis;
    float _e118 = part;
    b_found[id_1.x] = vec4(_e117, _e118);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_pairs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    float hit = 0.0;
    vec3 impulse = vec3(0.0);
    uint _e5 = b_params.info.x;
    if ((id_2.x >= _e5)) {
        return;
    }
    uint at_2 = (5u * id_2.x);
    vec4 _e12 = b_pairs[at_2];
    vec3 v = _e12.xyz;
    float mass = b_pairs[at_2].w;
    vec4 _e22 = b_pairs[(at_2 + 1u)];
    vec3 axis_2 = _e22.xyz;
    vec4 a_1 = b_pairs[(at_2 + 2u)];
    vec4 b_1 = b_pairs[(at_2 + 3u)];
    float into = dot(v, axis_2);
    vec3 turn_a = cross(a_1.xyz, axis_2);
    vec3 turn_b = cross(b_1.xyz, axis_2);
    float weight = ((mass + (a_1.w * dot(turn_a, turn_a))) + (b_1.w * dot(turn_b, turn_b)));
    if (((weight > 0.0) && (into < 0.0))) {
        float _e59 = b_pairs[(at_2 + 4u)].x;
        hit = ((-((1.0 + _e59)) * into) / weight);
    }
    float _e65 = hit;
    impulse = (_e65 * axis_2);
    float _e68 = hit;
    float _e71 = hit;
    float _e78 = hit;
    vec3 after = (v + ((((_e68 * mass) * axis_2) + ((_e71 * a_1.w) * cross(turn_a, a_1.xyz))) + ((_e78 * b_1.w) * cross(turn_b, b_1.xyz))));
    vec3 slip = (after - (dot(after, axis_2) * axis_2));
    float speed = length(slip);
    float friction = b_pairs[(at_2 + 4u)].y;
    float _e101 = hit;
    if ((((speed > 1e-6) && (friction > 0.0)) && (_e101 > 0.0))) {
        vec3 t_2 = ((1.0 / speed) * slip);
        vec3 ta = cross(a_1.xyz, t_2);
        vec3 tb = cross(b_1.xyz, t_2);
        vec3 _e112 = impulse;
        float _e113 = hit;
        impulse = (_e112 - (min((friction * _e113), (speed / ((mass + (a_1.w * dot(ta, ta))) + (b_1.w * dot(tb, tb))))) * t_2));
    }
    vec3 _e130 = impulse;
    float _e131 = hit;
    b_found[id_2.x] = vec4(_e130, _e131);
    return;
}

)")};

inline Kernel separate() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7}), 2};
}

inline Kernel meet() {
    return {joined(kMetal, {0, 1, 2, 3, 8, 4, 5, 6, 9}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 8, 9, 10}), 2};
}

inline Kernel bounce() {
    return {joined(kMetal, {0, 3, 10}),
            joined(kGlsl, {0, 11, 2, 3, 12}), 2};
}

} // namespace nemi::compute::triangle_pairs
