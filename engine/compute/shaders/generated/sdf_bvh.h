// Made by tools/fledge/shaders.py from sdf_bvh.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::sdf_bvh {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Node {
    float4 low;
    float4 high;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(struct Body {
    float4 a;
    float4 b;
    float4 c;
};

)"),
NEMI_MSL_SOURCE(R"(struct Found {
    float distance_;
    uint body;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    float4 trace;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint none() {
    return uint(4294967295u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float to_box(S1_Node n, float3 p) {
    float3 d = p - clamp(p, n.low.xyz, n.high.xyz);
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float length_of(float3 d) {
    return sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float to_body(Body s, float3 p) {
    uint kind = uint(s.a.w);
    if (kind == 1u) {
        float outside = 0.0f;
        float inside = -3.4e38f;
        for (int k = 0, k_end1 = 3; k < k_end1; k++) {
            float q = abs(p[k] - s.a[k]) - s.b[k];
            float m = max(q, 0.0f);
            outside += m * m;
            inside = max(inside, q);
        }
        return sqrt(outside) + min(inside, 0.0f) - s.c.x;
    }
    if (kind == 2u) {
        float3 pa = p - s.a.xyz;
        float3 ba = s.b.xyz - s.a.xyz;
        float along = pa.x * ba.x + pa.y * ba.y + pa.z * ba.z;
        float whole = ba.x * ba.x + ba.y * ba.y + ba.z * ba.z;
        float h = 0.0f;
        if (whole > 0.0f) {
            h = clamp(along / whole, 0.0f, 1.0f);
        }
        return length_of(pa - ba * h) - s.c.x;
    }
    return length_of(p - s.a.xyz) - s.c.x;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Found nearest_buf0(const device S1_Node* nodes, const device uint* order, const device Body* bodies, uint count, float3 p) {
    float best = 3.4e38f;
    uint body = none();
    uint stack[64];
    for (int i_2 = 0; i_2 < 64; i_2++) { stack[i_2] = uint(0); }
    int top = 0;
    if (count > 0u) {
        top = 1;
    }
    while (top > 0) {
        top -= 1;
        S1_Node n = nodes[stack[top]];
        if (sqrt(to_box(n, p)) > best) {
            continue;
        }
        if (n.info.z == none()) {
            for (int j = 0, j_end3 = int(n.info.y); j < j_end3; j++) {
                uint which = order[n.info.x + uint(j)];
                float d = to_body(bodies[which], p);
                if ((d < best) || ((d == best) && (which < body))) {
                    best = d;
                    body = which;
                }
            }
            continue;
        }
        if (top + 2 > 64) {
            break;
        }
        bool z_first = to_box(nodes[n.info.z], p) <= to_box(nodes[n.info.w], p);
        stack[top] = select(n.info.z, n.info.w, z_first);
        stack[top + 1] = select(n.info.w, n.info.z, z_first);
        top += 2;
    }
    return Found{best, body};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Node* nodes [[buffer(0)]], const device uint* order [[buffer(1)]], const device Body* bodies [[buffer(2)]], const device float4* queries [[buffer(3)]], device float4* results [[buffer(4)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    float3 from = queries[2u * i].xyz;
    float4 ray = queries[(2u * i) + 1u];
    if (params.info.z == 0u) {
        Found r = nearest_buf0(nodes, order, bodies, params.info.y, from);
        results[i] = float4(r.distance_, as_type<float>(r.body), 0.0f, 0.0f);
        return;
    }
    float t = 0.0f;
    float hit = -1.0f;
    uint step_ = uint(0);
    while ((step_ < params.info.w) && (t <= ray.w)) {
        Found r = nearest_buf0(nodes, order, bodies, params.info.y, from + ray.xyz * t);
        if (r.distance_ <= params.trace.x) {
            hit = t;
            break;
        }
        t += max(r.distance_, params.trace.x);
        step_ = step_ + 1u;
    }
    results[i] = float4(hit, 0.0f, 0.0f, 0.0f);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Node {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct Body {
    vec4 a;
    vec4 b;
    vec4 c;
};
struct Found {
    float distance_;
    uint body;
};
struct Params {
    uvec4 info;
    vec4 trace;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_order[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { Body b_bodies[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { vec4 b_queries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { vec4 b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uint none() {
    return 4294967295u;
}

)"),
NEMI_COMPUTE_GLSL(R"(float to_box(S1_Node n, vec3 p) {
    vec3 d_1 = (p - clamp(p, n.low.xyz, n.high.xyz));
    return (((d_1.x * d_1.x) + (d_1.y * d_1.y)) + (d_1.z * d_1.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(float length_of(vec3 d) {
    return sqrt((((d.x * d.x) + (d.y * d.y)) + (d.z * d.z)));
}

)"),
NEMI_COMPUTE_GLSL(R"(float to_body(Body s, vec3 p_1) {
    float outside = 0.0;
    float inside = -3.4e38;
    int k = 0;
    float h = 0.0;
    uint kind = uint(s.a.w);
    if ((kind == 1u)) {
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e35 = k;
                k = (_e35 + 1);
            }
            loop_init = false;
            int _e14 = k;
            if ((_e14 < 3)) {
            } else {
                break;
            }
            {
                int _e16 = k;
                int _e19 = k;
                int _e24 = k;
                float q = (abs((p_1[_e16] - s.a[_e19])) - s.b[_e24]);
                float m = max(q, 0.0);
                float _e29 = outside;
                outside = (_e29 + (m * m));
                float _e32 = inside;
                inside = max(_e32, q);
            }
        }
        float _e37 = outside;
        float _e39 = inside;
        return ((sqrt(_e37) + min(_e39, 0.0)) - s.c.x);
    }
    if ((kind == 2u)) {
        vec3 pa = (p_1 - s.a.xyz);
        vec3 ba = (s.b.xyz - s.a.xyz);
        float along = (((pa.x * ba.x) + (pa.y * ba.y)) + (pa.z * ba.z));
        float whole = (((ba.x * ba.x) + (ba.y * ba.y)) + (ba.z * ba.z));
        if ((whole > 0.0)) {
            h = clamp((along / whole), 0.0, 1.0);
        }
        float _e86 = h;
        float _e89 = length_of((pa - (ba * _e86)));
        return (_e89 - s.c.x);
    }
    float _e96 = length_of((p_1 - s.a.xyz));
    return (_e96 - s.c.x);
}

)"),
NEMI_COMPUTE_GLSL(R"(Found nearest_buf0_(uint count, vec3 p_2) {
    float best = 3.4e38;
    uint body = 0u;
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    int top = 0;
    int j = 0;
    uint _e4 = none();
    body = _e4;
    if ((count > 0u)) {
        top = 1;
    }
    while(true) {
        int _e77 = top;
        if ((_e77 > 0)) {
        } else {
            break;
        }
        {
            int _e80 = top;
            top = (_e80 - 1);
            int _e84 = top;
            uint _e86 = stack[_e84];
            S1_Node n_1 = b_nodes[_e86];
            float _e89 = to_box(n_1, p_2);
            float _e91 = best;
            if ((sqrt(_e89) > _e91)) {
                continue;
            }
            uint _e95 = none();
            if ((n_1.info.z == _e95)) {
                int j_end3_ = int(n_1.info.y);
                j = 0;
                bool loop_init_1 = true;
                while(true) {
                    if (!loop_init_1) {
                        int _e125 = j;
                        j = (_e125 + 1);
                    }
                    loop_init_1 = false;
                    int _e102 = j;
                    if ((_e102 < j_end3_)) {
                    } else {
                        break;
                    }
                    {
                        int _e107 = j;
                        uint which = b_order[(n_1.info.x + uint(_e107))];
                        Body _e114 = b_bodies[which];
                        float _e115 = to_body(_e114, p_2);
                        float _e116 = best;
                        float _e118 = best;
                        uint _e120 = body;
                        if (((_e115 < _e116) || ((_e115 == _e118) && (which < _e120)))) {
                            best = _e115;
                            body = which;
                        }
                    }
                }
                continue;
            }
            int _e127 = top;
            if (((_e127 + 2) > 64)) {
                break;
            }
            S1_Node _e136 = b_nodes[n_1.info.z];
            float _e137 = to_box(_e136, p_2);
            S1_Node _e142 = b_nodes[n_1.info.w];
            float _e143 = to_box(_e142, p_2);
            bool z_first = (_e137 <= _e143);
            int _e145 = top;
            stack[_e145] = (z_first ? n_1.info.w : n_1.info.z);
            int _e152 = top;
            stack[(_e152 + 1)] = (z_first ? n_1.info.z : n_1.info.w);
            int _e161 = top;
            top = (_e161 + 2);
        }
    }
    float _e164 = best;
    uint _e165 = body;
    return Found(_e164, _e165);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    float t = 0.0;
    float hit = -1.0;
    uint step_ = 0u;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.x)) {
        return;
    }
    vec4 _e11 = b_queries[(2u * i)];
    vec3 from = _e11.xyz;
    vec4 ray = b_queries[((2u * i) + 1u)];
    if ((params.info.z == 0u)) {
        Found _e26 = nearest_buf0_(params.info.y, from);
        b_results[i] = vec4(_e26.distance_, uintBitsToFloat(_e26.body), 0.0, 0.0);
        return;
    }
    while(true) {
        uint _e41 = step_;
        float _e45 = t;
        if (((_e41 < params.info.w) && (_e45 <= ray.w))) {
        } else {
            break;
        }
        {
            float _e52 = t;
            Found _e55 = nearest_buf0_(params.info.y, (from + (ray.xyz * _e52)));
            if ((_e55.distance_ <= params.trace.x)) {
                float _e60 = t;
                hit = _e60;
                break;
            }
            float _e61 = t;
            t = (_e61 + max(_e55.distance_, params.trace.x));
            uint _e67 = step_;
            step_ = (_e67 + 1u);
        }
    }
    float _e72 = hit;
    b_results[i] = vec4(_e72, 0.0, 0.0, 0.0);
    return;
}

)")};

inline Kernel query() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}), 5};
}

} // namespace nemi::compute::sdf_bvh
