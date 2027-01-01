// Made by tools/fledge/shaders.py from parts.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::parts {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Part {
    float4 a;
    float4 b;
    float4 c;
    float4 d;
};

)"),
NEMI_MSL_SOURCE(R"(struct Vertex {
    float3 place;
    float3 normal;
    float u;
    float v;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 corners;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 corner(Part p, uint i, uint4 corners) {
    uint code = corners[int(i / 8u)] >> ((i % 8u) * 3u);
    float x = select(-1.0f, 1.0f, (code & 1u) != 0u);
    float y = select(-1.0f, 1.0f, (code & 2u) != 0u);
    float z = select(-1.0f, 1.0f, (code & 4u) != 0u);
    if (y > 0.0f) {
        x = x * p.c.y + p.c.w;
        z = z * p.c.z + p.d.x;
    }
    return float3(x * p.a.w * 0.5f, y * p.b.x * 0.5f, z * p.b.y * 0.5f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 turned(float3 angles, float3 v) {
    float3 c = cos(angles);
    float3 s = sin(angles);
    float3 a = float3(v.x, c.x * v.y - s.x * v.z, s.x * v.y + c.x * v.z);
    float3 b = float3(c.y * a.x + s.y * a.z, a.y, c.y * a.z - s.y * a.x);
    return float3(c.z * b.x - s.z * b.y, s.z * b.x + c.z * b.y, b.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 unit(float3 v) {
    float l = length(v);
    if (l > 1e-12f) {
        return v / l;
    }
    return float3(0.0f, 1.0f, 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float across(uint corner_var) {
    return select(0.0f, 1.0f, (corner_var == 1u) || (corner_var == 2u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float up(uint corner_var) {
    return select(0.0f, 1.0f, corner_var >= 2u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Vertex box(Part p, uint k, uint4 corners) {
    uint face = k / 4u;
    float3 angles = float3(p.b.z, p.b.w, p.c.x);
    uint first = face * 4u;
    float3 a = corner(p, first, corners);
    float3 b = corner(p, first + 1u, corners);
    float3 c = corner(p, first + 2u, corners);
    float3 d = corner(p, first + 3u, corners);
    float3 normal = cross(c - a, d - b);
    if (!(dot(normal, normal) > 1e-20f)) {
        float side = select(1.0f, -1.0f, (face & 1u) != 0u);
        normal = float3(0.0f, 0.0f, side);
        if (face < 2u) {
            normal = float3(side, 0.0f, 0.0f);
        } else if (face < 4u) {
            normal = float3(0.0f, side, 0.0f);
        }
    }
    uint own = k % 4u;
    return Vertex{p.a.xyz + turned(angles, corner(p, k, corners)), unit(turned(angles, normal)), across(own), up(own)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 side_of(float3 a) {
    if (abs(a.y) < 0.99f) {
        return unit(cross(float3(0.0f, 1.0f, 0.0f), a));
    }
    return unit(cross(float3(1.0f, 0.0f, 0.0f), a));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Vertex tube(Part p, uint k, uint sides) {
    uint j = k % (sides + 1u);
    float3 d = float3(p.a.w, p.b.xy) - p.a.xyz;
    float l = length(d);
    float3 axis = unit(d);
    float3 beside = side_of(axis);
    float angle = 6.2831855f * float(j) / float(sides);
    float3 out = beside * cos(angle) + cross(axis, beside) * sin(angle);
    float slope = 0.0f;
    if (l > 1e-12f) {
        slope = (p.b.z - p.b.w) / l;
    }
    float3 normal = unit(out + axis * slope);
    float u = float(j) / float(sides);
    if (k > sides) {
        return Vertex{float3(p.a.w, p.b.xy) + out * p.b.w, normal, u, l};
    }
    return Vertex{p.a.xyz + out * p.b.z, normal, u, 0.0f};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Vertex card(Part p, uint k) {
    uint own = k % 4u;
    float3 axis = unit(float3(p.a.w, p.b.xy));
    float3 beside = side_of(axis);
    float angle = p.b.w + 1.0471976f * float(k / 8u);
    float3 way = beside * cos(angle) + cross(axis, beside) * sin(angle);
    if (((k / 4u) % 2u) != 0u) {
        way = -way;
    }
    float half_ = p.b.z * 0.5f;
    float x = select(-half_, half_, (own == 1u) || (own == 2u));
    float y = select(-half_, half_, own >= 2u);
    return Vertex{p.a.xyz + way * x + axis * y, unit(cross(way, axis)), across(own), up(own)};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* parts [[buffer(0)]], device float4* places [[buffer(1)]], device float4* normals [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint at = i / params.info.w * 4u;
    uint k = i % params.info.w;
    Part p = Part{parts[at], parts[at + 1u], parts[at + 2u], parts[at + 3u]};
    Vertex v = Vertex{float3(0.0f), float3(0.0f), 0.0f, 0.0f};
    if (params.info.y == 0u) {
        v = box(p, k, params.corners);
    } else if (params.info.y == 1u) {
        v = tube(p, k, params.info.z);
    } else {
        v = card(p, k);
    }
    places[i] = float4(v.place, v.u);
    normals[i] = float4(v.normal, v.v);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Part {
    vec4 a;
    vec4 b;
    vec4 c;
    vec4 d;
};
struct Vertex {
    vec3 place;
    vec3 normal;
    float u;
    float v;
};
struct Params {
    uvec4 info;
    uvec4 corners;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_parts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { vec4 b_places[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { vec4 b_normals[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(vec3 corner(Part p, uint i, uvec4 corners) {
    float x = 0.0;
    float z = 0.0;
    uint code = (corners[int((i / 8u))] >> uint(((i - 8u * (i / 8u)) * 3u)));
    x = (((code & 1u) != 0u) ? 1.0 : -1.0);
    float y = (((code & 2u) != 0u) ? 1.0 : -1.0);
    z = (((code & 4u) != 0u) ? 1.0 : -1.0);
    if ((y > 0.0)) {
        float _e38 = x;
        x = ((_e38 * p.c.y) + p.c.w);
        float _e45 = z;
        z = ((_e45 * p.c.z) + p.d.x);
    }
    float _e52 = x;
    float _e63 = z;
    return vec3(((_e52 * p.a.w) * 0.5), ((y * p.b.x) * 0.5), ((_e63 * p.b.y) * 0.5));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 turned(vec3 angles, vec3 v_1) {
    vec3 c = cos(angles);
    vec3 s = sin(angles);
    vec3 a_1 = vec3(v_1.x, ((c.x * v_1.y) - (s.x * v_1.z)), ((s.x * v_1.y) + (c.x * v_1.z)));
    vec3 b = vec3(((c.y * a_1.x) + (s.y * a_1.z)), a_1.y, ((c.y * a_1.z) - (s.y * a_1.x)));
    return vec3(((c.z * b.x) - (s.z * b.y)), ((s.z * b.x) + (c.z * b.y)), b.z);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 unit(vec3 v_2) {
    float l = length(v_2);
    if ((l > 1e-12)) {
        return (v_2 / vec3(l));
    }
    return vec3(0.0, 1.0, 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(float across(uint corner_var) {
    return (((corner_var == 1u) || (corner_var == 2u)) ? 1.0 : 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(float up(uint corner_var_1) {
    return ((corner_var_1 >= 2u) ? 1.0 : 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(Vertex box(Part p_1, uint k, uvec4 corners_1) {
    vec3 normal = vec3(0.0);
    uint face = (k / 4u);
    vec3 angles_1 = vec3(p_1.b.z, p_1.b.w, p_1.c.x);
    uint first = (face * 4u);
    vec3 _e14 = corner(p_1, first, corners_1);
    vec3 _e17 = corner(p_1, (first + 1u), corners_1);
    vec3 _e20 = corner(p_1, (first + 2u), corners_1);
    vec3 _e23 = corner(p_1, (first + 3u), corners_1);
    normal = cross((_e20 - _e14), (_e23 - _e17));
    vec3 _e28 = normal;
    vec3 _e29 = normal;
    if (!((dot(_e28, _e29) > 1e-20))) {
        float side = (((face & 1u) != 0u) ? -1.0 : 1.0);
        normal = vec3(0.0, 0.0, side);
        if ((face < 2u)) {
            normal = vec3(side, 0.0, 0.0);
        } else {
            if ((face < 4u)) {
                normal = vec3(0.0, side, 0.0);
            }
        }
    }
    uint own = (k - 4u * (k / 4u));
    vec3 _e58 = corner(p_1, k, corners_1);
    vec3 _e59 = turned(angles_1, _e58);
    vec3 _e61 = normal;
    vec3 _e62 = turned(angles_1, _e61);
    vec3 _e63 = unit(_e62);
    float _e64 = across(own);
    float _e65 = up(own);
    return Vertex((p_1.a.xyz + _e59), _e63, _e64, _e65);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 side_of(vec3 a) {
    if ((abs(a.y) < 0.99)) {
        vec3 _e10 = unit(cross(vec3(0.0, 1.0, 0.0), a));
        return _e10;
    }
    vec3 _e16 = unit(cross(vec3(1.0, 0.0, 0.0), a));
    return _e16;
}

)"),
NEMI_COMPUTE_GLSL(R"(Vertex tube(Part p_2, uint k_1, uint sides) {
    float slope = 0.0;
    uint _e4 = (sides + 1u);
    uint j = (k_1 - _e4 * (k_1 / _e4));
    vec3 d = (vec3(p_2.a.w, p_2.b.xy) - p_2.a.xyz);
    float l_1 = length(d);
    vec3 _e15 = unit(d);
    vec3 _e16 = side_of(_e15);
    float angle = ((6.2831855 * float(j)) / float(sides));
    vec3 out_ = ((_e16 * cos(angle)) + (cross(_e15, _e16) * sin(angle)));
    if ((l_1 > 1e-12)) {
        slope = ((p_2.b.z - p_2.b.w) / l_1);
    }
    float _e38 = slope;
    vec3 _e41 = unit((out_ + (_e15 * _e38)));
    float u = (float(j) / float(sides));
    if ((k_1 > sides)) {
        return Vertex((vec3(p_2.a.w, p_2.b.xy) + (out_ * p_2.b.w)), _e41, u, l_1);
    }
    return Vertex((p_2.a.xyz + (out_ * p_2.b.z)), _e41, u, 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(Vertex card(Part p_3, uint k_2) {
    vec3 way = vec3(0.0);
    uint own_1 = (k_2 - 4u * (k_2 / 4u));
    vec3 _e9 = unit(vec3(p_3.a.w, p_3.b.xy));
    vec3 _e10 = side_of(_e9);
    float angle_1 = (p_3.b.w + (1.0471976 * float((k_2 / 8u))));
    way = ((_e10 * cos(angle_1)) + (cross(_e9, _e10) * sin(angle_1)));
    uint _e27 = (k_2 / 4u);
    if (((_e27 - 2u * (_e27 / 2u)) != 0u)) {
        vec3 _e32 = way;
        way = -(_e32);
    }
    float half_ = (p_3.b.z * 0.5);
    float x_1 = (((own_1 == 1u) || (own_1 == 2u)) ? half_ : -(half_));
    float y_1 = ((own_1 >= 2u) ? half_ : -(half_));
    vec3 _e51 = way;
    vec3 _e56 = way;
    vec3 _e58 = unit(cross(_e56, _e9));
    float _e59 = across(own_1);
    float _e60 = up(own_1);
    return Vertex(((p_3.a.xyz + (_e51 * x_1)) + (_e9 * y_1)), _e58, _e59, _e60);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    Vertex v = Vertex(vec3(0.0), vec3(0.0), 0.0, 0.0);
    Params params = b_params;
    uint i_1 = id.x;
    if ((i_1 >= params.info.x)) {
        return;
    }
    uint at = ((i_1 / params.info.w) * 4u);
    uint _e13 = params.info.w;
    uint k_3 = (i_1 - _e13 * (i_1 / _e13));
    vec4 _e17 = b_parts[at];
    vec4 _e22 = b_parts[(at + 1u)];
    vec4 _e27 = b_parts[(at + 2u)];
    vec4 _e32 = b_parts[(at + 3u)];
    Part p_4 = Part(_e17, _e22, _e27, _e32);
    if ((params.info.y == 0u)) {
        Vertex _e47 = box(p_4, k_3, params.corners);
        v = _e47;
    } else {
        if ((params.info.y == 1u)) {
            Vertex _e54 = tube(p_4, k_3, params.info.z);
            v = _e54;
        } else {
            Vertex _e55 = card(p_4, k_3);
            v = _e55;
        }
    }
    vec3 _e59 = v.place;
    float _e61 = v.u;
    b_places[i_1] = vec4(_e59, _e61);
    vec3 _e66 = v.normal;
    float _e68 = v.v;
    b_normals[i_1] = vec4(_e66, _e68);
    return;
}

)")};

inline Kernel make() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14}), 3};
}

} // namespace nemi::compute::parts
