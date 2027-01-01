// Made by tools/fledge/shaders.py from bounced_light.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::bounced_light {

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
NEMI_MSL_SOURCE(R"(struct S1_Triangle {
    float4 a;
    float4 b;
    float4 c;
    float4 albedo;
};

)"),
NEMI_MSL_SOURCE(R"(struct Seen {
    float distance_;
    int triangle;
};

)"),
NEMI_MSL_SOURCE(R"(struct Lamp {
    float4 place;
    float4 colour;
    float4 way;
    float4 inner;
};

)"),
NEMI_MSL_SOURCE(R"(struct Beam {
    float3 way;
    float far;
    float clear;
    float3 light;
};

)"),
NEMI_MSL_SOURCE(R"(struct Probe {
    uint index;
    float x;
    float y;
    float z;
};

)"),
NEMI_MSL_SOURCE(R"(struct Sky {
    uint triangles;
    uint lamps;
    uint probes;
    uint samples;
    float far;
    uint nodes;
    uint spare_a;
    uint spare_b;
    float4 sun;
    float4 sun_colour;
    float4 sky_colour;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool crosses(float3 from, float3 way, float3 low, float3 high, float far) {
    if (((low.x > high.x) || (low.y > high.y)) || (low.z > high.z)) {
        return false;
    }
    float entry = 0.0f;
    float leave = far;
    for (int axis = 0, axis_end1 = 3; axis < axis_end1; axis++) {
        float q = from[axis];
        float v = way[axis];
        if (abs(v) < 1e-10f) {
            if ((q < low[axis]) || (q > high[axis])) {
                return false;
            }
            continue;
        }
        float a = (low[axis] - q) / v;
        float b = (high[axis] - q) / v;
        entry = max(entry, min(a, b));
        leave = min(leave, max(a, b));
        if (entry > leave) {
            return false;
        }
    }
    return true;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Beam from_lamp(Lamp l, float3 at, float3 normal) {
    Beam nothing = Beam{float3(0.0f), 0.0f, 0.0f, float3(0.0f)};
    float3 to = l.place.xyz - at;
    float square = dot(to, to);
    float reach = l.place.w;
    if (((l.colour.w <= 0.0f) || (square < 0.0025f)) || (square >= reach * reach)) {
        return nothing;
    }
    float distance_ = sqrt(square);
    float3 way = to / distance_;
    float facing = max(0.0f, dot(normal, way));
    float cone = float(1.0f);
    if (l.way.w > (-1.5f)) {
        cone = clamp((dot(l.way.xyz, -way) - l.way.w) / max(l.inner.x - l.way.w, 1e-5f), 0.0f, 1.0f);
    }
    float left = 1.0f - square / (reach * reach);
    return Beam{way, distance_, distance_ - 0.03f, l.colour.xyz * (l.colour.w * facing * cone * left * left / (1.0f + square))};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Seen nearest_one_buf0(const device S1_Node* nodes, const device S1_Triangle* triangles, uint2 sizes, float3 from, float3 way, float limit) {
    Seen best = Seen{limit, -1};
    if (sizes.x == 0u) {
        return best;
    }
    uint stack[64];
    for (int i_2 = 0; i_2 < 64; i_2++) { stack[i_2] = uint(0); }
    int depth = 1;
    while (depth > 0) {
        depth -= 1;
        uint i = stack[depth];
        if (i >= sizes.x) {
            continue;
        }
        if (!crosses(from, way, nodes[i].low.xyz, nodes[i].high.xyz, best.distance_)) {
            continue;
        }
        uint4 info = nodes[i].info;
        if (info.w == 0u) {
            bool two = (~info.y) != 0u;
            if (depth + select(1, 2, two) <= 64) {
                if (two) {
                    stack[depth] = info.y;
                    depth += 1;
                }
                stack[depth] = info.x;
                depth += 1;
            }
            continue;
        }
        for (uint j = info.z, j_end3 = min(info.z + info.w, sizes.y); j < j_end3; j++) {
            float3 corner = triangles[j].a.xyz;
            float3 e1 = triangles[j].b.xyz - corner;
            float3 e2 = triangles[j].c.xyz - corner;
            float3 p = cross(way, e2);
            float det = dot(e1, p);
            if (abs(det) < 1e-10f) {
                continue;
            }
            float inverse = 1.0f / det;
            float3 s = from - corner;
            float u = dot(s, p) * inverse;
            if ((u < 0.0f) || (u > 1.0f)) {
                continue;
            }
            float3 q = cross(s, e1);
            float v = dot(way, q) * inverse;
            if ((v < 0.0f) || (u + v > 1.0f)) {
                continue;
            }
            float hit = dot(e2, q) * inverse;
            if ((hit > 0.001f) && (hit < best.distance_)) {
                best = Seen{hit, int(j)};
            }
        }
    }
    return best;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Triangle* triangles [[buffer(0)]], const device Lamp* lamps [[buffer(1)]], const device Probe* probes [[buffer(2)]], const device S1_Node* nodes [[buffer(3)]], constant Sky& sky [[buffer(8)]], texture2d<float, access::write> result [[texture(0)]]) {
    if (id.x >= sky.probes) {
        return;
    }
    Probe probe = probes[id.x];
    float3 at = float3(probe.x, probe.y, probe.z);
    uint2 sizes = uint2(sky.nodes, sky.triangles);
    float3 sum = float3(0.0f);
    float3 sum_x = float3(0.0f);
    float3 sum_y = float3(0.0f);
    float3 sum_z = float3(0.0f);
    for (uint i = 0u, i_end4 = sky.samples; i < i_end4; i++) {
        float y = 1.0f - 2.0f * (float(i) + 0.5f) / float(sky.samples);
        float turn = float(i) * 2.3999631f;
        float r = sqrt(max(0.0f, 1.0f - y * y));
        float3 way = float3(r * cos(turn), y, r * sin(turn));
        Seen seen = nearest_one_buf0(nodes, triangles, sizes, at, way, sky.far);
        if (((seen.triangle < 0) || (seen.distance_ >= sky.far)) || (seen.distance_ <= 0.05f)) {
            continue;
        }
        S1_Triangle hit = triangles[seen.triangle];
        float3 normal = normalize(cross(hit.b.xyz - hit.a.xyz, hit.c.xyz - hit.a.xyz));
        if (!(dot(normal, normal) >= 0.5f)) {
            continue;
        }
        if (dot(normal, -way) < 0.0f) {
            normal = -normal;
        }
        float3 surface = at + way * seen.distance_ + normal * 0.03f;
        float3 light = float3(0.0f);
        for (uint k = 0u, k_end5 = (sky.lamps + 2u); k < k_end5; k++) {
            Beam beam = Beam{float3(0.0f, 1.0f, 0.0f), sky.far, sky.far - 0.03f, sky.sky_colour.xyz * (max(sky.sun_colour.w, 0.0f) * max(0.0f, normal.y))};
            if (k < sky.lamps) {
                beam = from_lamp(lamps[k], surface, normal);
            }
            if (k == sky.lamps) {
                beam.way = sky.sun.xyz;
                beam.light = sky.sun_colour.xyz * (max(sky.sun.w, 0.0f) * max(0.0f, dot(normal, sky.sun.xyz)));
            }
            if (((beam.light.x == 0.0f) && (beam.light.y == 0.0f)) && (beam.light.z == 0.0f)) {
                continue;
            }
            if (nearest_one_buf0(nodes, triangles, sizes, surface, beam.way, beam.far).distance_ < beam.clear) {
                continue;
            }
            light = light + beam.light * hit.albedo.xyz;
        }
        float3 part = light / float(sky.samples);
        sum = sum + part;
        sum_x = sum_x + 2.0f * part * way.x;
        sum_y = sum_y + 2.0f * part * way.y;
        sum_z = sum_z + 2.0f * part * way.z;
    }
    for (int k = 0, k_end6 = 3; k < k_end6; k++) {
        uint place = (probe.index * 3u) + uint(k);
        result.write(float4(sum[k], sum_x[k], sum_y[k], sum_z[k]), uint2(int2(int(place % 384u), int(place / 384u))));
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Node {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct S1_Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
    vec4 albedo;
};
struct Seen {
    float distance_;
    int triangle;
};
struct Lamp {
    vec4 place;
    vec4 colour;
    vec4 way;
    vec4 inner;
};
struct Beam {
    vec3 way;
    float far;
    float clear;
    vec3 light;
};
struct Probe {
    uint index;
    float x;
    float y;
    float z;
};
struct Sky {
    uint triangles;
    uint lamps;
    uint probes;
    uint samples;
    float far;
    uint nodes;
    uint spare_a;
    uint spare_b;
    vec4 sun;
    vec4 sun_colour;
    vec4 sky_colour;
};
layout(std430, binding = 12) readonly buffer Block0 { S1_Triangle b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) readonly buffer Block1 { Lamp b_lamps[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 14) readonly buffer Block2 { Probe b_probes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 15) readonly buffer Block3 { S1_Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Sky b_sky; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 0,rgba16f) writeonly uniform highp image2D t_result;

)"),
NEMI_COMPUTE_GLSL(R"(bool crosses(vec3 from, vec3 way, vec3 low, vec3 high, float far) {
    float entry = 0.0;
    float leave = 0.0;
    int axis = 0;
    bool local = false;
    if ((((low.x > high.x) || (low.y > high.y)) || (low.z > high.z))) {
        return false;
    }
    leave = far;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e63 = axis;
            axis = (_e63 + 1);
        }
        loop_init = false;
        int _e23 = axis;
        if ((_e23 < 3)) {
        } else {
            break;
        }
        {
            int _e25 = axis;
            float q = from[_e25];
            int _e27 = axis;
            float v = way[_e27];
            if ((abs(v) < 1e-10)) {
                int _e32 = axis;
                if (!((q < low[_e32]))) {
                    int _e38 = axis;
                    local = (q > high[_e38]);
                } else {
                    local = true;
                }
                bool _e42 = local;
                if (_e42) {
                    return false;
                }
                continue;
            }
            int _e44 = axis;
            float a = ((low[_e44] - q) / v);
            int _e48 = axis;
            float b = ((high[_e48] - q) / v);
            float _e52 = entry;
            entry = max(_e52, min(a, b));
            float _e55 = leave;
            leave = min(_e55, max(a, b));
            float _e58 = entry;
            float _e59 = leave;
            if ((_e58 > _e59)) {
                return false;
            }
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(Beam from_lamp(Lamp l, vec3 at, vec3 normal_1) {
    float cone = 1.0;
    Beam nothing = Beam(vec3(0.0), 0.0, 0.0, vec3(0.0));
    vec3 to = (l.place.xyz - at);
    float square = dot(to, to);
    float reach = l.place.w;
    if ((((l.colour.w <= 0.0) || (square < 0.0025)) || (square >= (reach * reach)))) {
        return nothing;
    }
    float distance_ = sqrt(square);
    vec3 way_3 = (to / vec3(distance_));
    float facing = max(0.0, dot(normal_1, way_3));
    if ((l.way.w > -1.5)) {
        cone = clamp(((dot(l.way.xyz, -(way_3)) - l.way.w) / max((l.inner.x - l.way.w), 1e-5)), 0.0, 1.0);
    }
    float left = (1.0 - (square / (reach * reach)));
    float _e67 = cone;
    return Beam(way_3, distance_, (distance_ - 0.03), (l.colour.xyz * (((((l.colour.w * facing) * _e67) * left) * left) / (1.0 + square))));
}

)"),
NEMI_COMPUTE_GLSL(R"(Seen nearest_one_buf0_(uvec2 sizes, vec3 from_1, vec3 way_1, float limit) {
    Seen best_1 = Seen(0.0, 0);
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    int depth = 1;
    uint j = 0u;
    best_1 = Seen(limit, -1);
    if ((sizes.x == 0u)) {
        Seen _e10 = best_1;
        return _e10;
    }
    while(true) {
        int _e79 = depth;
        if ((_e79 > 0)) {
        } else {
            break;
        }
        {
            int _e82 = depth;
            depth = (_e82 - 1);
            int _e85 = depth;
            uint i_1 = stack[_e85];
            if ((i_1 >= sizes.x)) {
                continue;
            }
            vec4 _e93 = b_nodes[i_1].low;
            vec4 _e98 = b_nodes[i_1].high;
            float _e101 = best_1.distance_;
            bool _e102 = crosses(from_1, way_1, _e93.xyz, _e98.xyz, _e101);
            if (!(_e102)) {
                continue;
            }
            uvec4 info = b_nodes[i_1].info;
            if ((info.w == 0u)) {
                bool two = (~(info.y) != 0u);
                int _e115 = depth;
                if (((_e115 + (two ? 2 : 1)) <= 64)) {
                    if (two) {
                        int _e122 = depth;
                        stack[_e122] = info.y;
                        int _e125 = depth;
                        depth = (_e125 + 1);
                    }
                    int _e128 = depth;
                    stack[_e128] = info.x;
                    int _e131 = depth;
                    depth = (_e131 + 1);
                }
                continue;
            }
            uint j_end3_ = min((info.z + info.w), sizes.y);
            j = info.z;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    uint _e199 = j;
                    j = (_e199 + 1u);
                }
                loop_init_1 = false;
                uint _e141 = j;
                if ((_e141 < j_end3_)) {
                } else {
                    break;
                }
                {
                    uint _e144 = j;
                    vec4 _e147 = b_triangles[_e144].a;
                    vec3 corner = _e147.xyz;
                    uint _e150 = j;
                    vec4 _e153 = b_triangles[_e150].b;
                    vec3 e1_ = (_e153.xyz - corner);
                    uint _e157 = j;
                    vec4 _e160 = b_triangles[_e157].c;
                    vec3 e2_ = (_e160.xyz - corner);
                    vec3 p = cross(way_1, e2_);
                    float det = dot(e1_, p);
                    if ((abs(det) < 1e-10)) {
                        continue;
                    }
                    float inverse_ = (1.0 / det);
                    vec3 s = (from_1 - corner);
                    float u = (dot(s, p) * inverse_);
                    if (((u < 0.0) || (u > 1.0))) {
                        continue;
                    }
                    vec3 q_1 = cross(s, e1_);
                    float v_1 = (dot(way_1, q_1) * inverse_);
                    if (((v_1 < 0.0) || ((u + v_1) > 1.0))) {
                        continue;
                    }
                    float hit_1 = (dot(e2_, q_1) * inverse_);
                    float _e192 = best_1.distance_;
                    if (((hit_1 > 0.001) && (hit_1 < _e192))) {
                        uint _e195 = j;
                        best_1 = Seen(hit_1, int(_e195));
                    }
                }
            }
        }
    }
    Seen _e201 = best_1;
    return _e201;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec3 sum = vec3(0.0);
    vec3 sum_x = vec3(0.0);
    vec3 sum_y = vec3(0.0);
    vec3 sum_z = vec3(0.0);
    uint i = 0u;
    vec3 normal = vec3(0.0);
    vec3 light = vec3(0.0);
    uint k = 0u;
    Beam beam = Beam(vec3(0.0), 0.0, 0.0, vec3(0.0));
    int k_1 = 0;
    Sky sky = b_sky;
    if ((id.x >= sky.probes)) {
        return;
    }
    Probe probe = b_probes[id.x];
    vec3 at_1 = vec3(probe.x, probe.y, probe.z);
    uvec2 sizes_2 = uvec2(sky.nodes, sky.triangles);
    uint i_end4_ = sky.samples;
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            uint _e234 = i;
            i = (_e234 + 1u);
        }
        loop_init_2 = false;
        uint _e32 = i;
        if ((_e32 < i_end4_)) {
        } else {
            break;
        }
        {
            uint _e34 = i;
            float y = (1.0 - ((2.0 * (float(_e34) + 0.5)) / float(sky.samples)));
            uint _e45 = i;
            float turn = (float(_e45) * 2.3999631);
            float r = sqrt(max(0.0, (1.0 - (y * y))));
            vec3 way_4 = vec3((r * cos(turn)), y, (r * sin(turn)));
            Seen _e61 = nearest_one_buf0_(sizes_2, at_1, way_4, sky.far);
            if ((((_e61.triangle < 0) || (_e61.distance_ >= sky.far)) || (_e61.distance_ <= 0.05))) {
                continue;
            }
            S1_Triangle hit_2 = b_triangles[_e61.triangle];
            normal = normalize(cross((hit_2.b.xyz - hit_2.a.xyz), (hit_2.c.xyz - hit_2.a.xyz)));
            vec3 _e90 = normal;
            vec3 _e91 = normal;
            if (!((dot(_e90, _e91) >= 0.5))) {
                continue;
            }
            vec3 _e96 = normal;
            if ((dot(_e96, -(way_4)) < 0.0)) {
                vec3 _e101 = normal;
                normal = -(_e101);
            }
            vec3 _e106 = normal;
            vec3 surface = ((at_1 + (way_4 * _e61.distance_)) + (_e106 * 0.03));
            light = vec3(0.0);
            uint k_end5_ = (sky.lamps + 2u);
            k = 0u;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    uint _e206 = k;
                    k = (_e206 + 1u);
                }
                loop_init_3 = false;
                uint _e118 = k;
                if ((_e118 < k_end5_)) {
                } else {
                    break;
                }
                {
                    float _e135 = normal.y;
                    beam = Beam(vec3(0.0, 1.0, 0.0), sky.far, (sky.far - 0.03), (sky.sky_colour.xyz * (max(sky.sun_colour.w, 0.0) * max(0.0, _e135))));
                    uint _e142 = k;
                    if ((_e142 < sky.lamps)) {
                        uint _e146 = k;
                        Lamp _e148 = b_lamps[_e146];
                        vec3 _e149 = normal;
                        Beam _e150 = from_lamp(_e148, surface, _e149);
                        beam = _e150;
                    }
                    uint _e151 = k;
                    if ((_e151 == sky.lamps)) {
                        beam.way = sky.sun.xyz;
                        vec3 _e164 = normal;
                        beam.light = (sky.sun_colour.xyz * (max(sky.sun.w, 0.0) * max(0.0, dot(_e164, sky.sun.xyz))));
                    }
                    float _e174 = beam.light.x;
                    float _e179 = beam.light.y;
                    float _e185 = beam.light.z;
                    if ((((_e174 == 0.0) && (_e179 == 0.0)) && (_e185 == 0.0))) {
                        continue;
                    }
                    vec3 _e190 = beam.way;
                    float _e192 = beam.far;
                    Seen _e193 = nearest_one_buf0_(sizes_2, surface, _e190, _e192);
                    float _e196 = beam.clear;
                    if ((_e193.distance_ < _e196)) {
                        continue;
                    }
                    vec3 _e198 = light;
                    vec3 _e200 = beam.light;
                    light = (_e198 + (_e200 * hit_2.albedo.xyz));
                }
            }
            vec3 _e208 = light;
            vec3 part = (_e208 / vec3(float(sky.samples)));
            vec3 _e213 = sum;
            sum = (_e213 + part);
            vec3 _e215 = sum_x;
            sum_x = (_e215 + ((2.0 * part) * way_4.x));
            vec3 _e221 = sum_y;
            sum_y = (_e221 + ((2.0 * part) * way_4.y));
            vec3 _e227 = sum_z;
            sum_z = (_e227 + ((2.0 * part) * way_4.z));
        }
    }
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e269 = k_1;
            k_1 = (_e269 + 1);
        }
        loop_init_4 = false;
        int _e239 = k_1;
        if ((_e239 < 3)) {
        } else {
            break;
        }
        {
            int _e244 = k_1;
            uint place = ((probe.index * 3u) + uint(_e244));
            int _e255 = k_1;
            float _e257 = sum[_e255];
            int _e258 = k_1;
            float _e260 = sum_x[_e258];
            int _e261 = k_1;
            float _e263 = sum_y[_e261];
            int _e264 = k_1;
            float _e266 = sum_z[_e264];
            imageStore(t_result, ivec2(int((place - 384u * (place / 384u))), int((place / 384u))), vec4(_e257, _e260, _e263, _e266));
        }
    }
    return;
}

)")};

inline Kernel bounce() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}), 4, 64, 1, 1, 0};
}

} // namespace nemi::compute::bounced_light
