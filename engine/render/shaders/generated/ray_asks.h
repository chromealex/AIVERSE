// Made by tools/fledge/shaders.py from ray_asks.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::ray_asks {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
#include <metal_raytracing>
using namespace metal;
using namespace raytracing;

)"),
NEMI_MSL_SOURCE(R"(struct Answer {
    float4 place;
    uint4 state;
};

)"),
NEMI_MSL_SOURCE(R"(struct Ray {
    float4 from;
    float4 way;
};

)"),
NEMI_MSL_SOURCE(R"(struct ray_hit {
    uint kind;
    float t;
    uint instance_custom_index;
    uint instance_index;
    uint geometry_index;
    uint primitive_index;
    float2 barycentrics;
    bool front_face;
};

)"),
NEMI_MSL_SOURCE(R"(struct Counts {
    uint4 counts;
};

)"),
NEMI_MSL_SOURCE(R"(typedef intersection_query<triangle_data, instancing> fledge_rq;

)"),
NEMI_MSL_SOURCE(R"(static void fledge_rq_init(thread fledge_rq& q, instance_acceleration_structure a, float3 o, float3 d, float tmin, float tmax, uint flags, uint mask) {
    intersection_params p;
    p.assume_geometry_type(geometry_type::triangle);
    if (flags & 1u) p.force_opacity(forced_opacity::opaque);
    if (flags & 2u) p.force_opacity(forced_opacity::non_opaque);
    if (flags & 4u) p.accept_any_intersection(true);
    if (flags & 16u) p.set_triangle_cull_mode(triangle_cull_mode::back);
    if (flags & 32u) p.set_triangle_cull_mode(triangle_cull_mode::front);
    if (flags & 64u) p.set_opacity_cull_mode(opacity_cull_mode::opaque);
    if (flags & 128u) p.set_opacity_cull_mode(opacity_cull_mode::non_opaque);
    q.reset(ray(o, d, tmin, tmax), a, mask, p);
}

)"),
NEMI_MSL_SOURCE(R"(static ray_hit fledge_rq_committed(thread fledge_rq& q) {
    ray_hit h;
    intersection_type k = q.get_committed_intersection_type();
    h.kind = k == intersection_type::none ? 0u : k == intersection_type::triangle ? 1u : 2u;
    h.t = q.get_committed_distance();
    h.instance_custom_index = q.get_committed_user_instance_id();
    h.instance_index = q.get_committed_instance_id();
    h.geometry_index = q.get_committed_geometry_id();
    h.primitive_index = q.get_committed_primitive_id();
    h.barycentrics = q.get_committed_triangle_barycentric_coord();
    h.front_face = q.is_committed_triangle_front_facing();
    return h;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Answer unknown() {
    return Answer{float4(0.0f), uint4(0u)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_right(Ray r) {
    float size_ = length(r.way.xyz);
    float3 a = abs(r.from.xyz);
    return (((((((size_ > 0.999f) && (size_ < 1.001f)) && (r.way.w >= 0.0f)) && (r.from.w > r.way.w)) && (r.from.w <= 1000000.0f)) && (a.x <= 1000000.0f)) && (a.y <= 1000000.0f)) && (a.z <= 1000000.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Answer nearest(instance_acceleration_structure scene, Ray r, uint classes) {
    uint flags = uint(1);
    fledge_rq q;
    fledge_rq_init(q, scene, r.from.xyz, r.way.xyz, r.way.w, r.from.w, flags, classes);
    while (q.next()) {
    }
    ray_hit h = fledge_rq_committed(q);
    if (h.kind != 1u) {
        return Answer{float4(0.0f), uint4(2u, 0u, 0u, 0u)};
    }
    return Answer{float4(h.t, h.barycentrics, 0.0f), uint4(1u, h.instance_custom_index, h.primitive_index, 0u)};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], instance_acceleration_structure scene [[buffer(11)]], const device Ray* rays [[buffer(0)]], device Answer* answers [[buffer(1)]], constant Counts& params [[buffer(8)]]) {
    if (id.x >= params.counts.x) {
        return;
    }
    Ray r = rays[id.x];
    Answer a = unknown();
    if (is_right(r)) {
        a = nearest(scene, r, params.counts.y);
    }
    answers[id.x] = a;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], instance_acceleration_structure scene [[buffer(11)]], const device Ray* rays [[buffer(0)]], device Answer* answers [[buffer(1)]], const device uint* right [[buffer(2)]], constant Counts& params [[buffer(8)]]) {
    if (id.x >= params.counts.x) {
        return;
    }
    Ray r = rays[id.x];
    Answer a = unknown();
    if ((right[0] == 1u) && is_right(r)) {
        a = nearest(scene, r, params.counts.y);
        if ((a.state.x == 1u) && (((a.state.y == 0u) || (a.state.y > params.counts.z)) || (a.state.z >= params.counts.w))) {
            a = unknown();
        }
    }
    answers[id.x] = a;
}

)"),
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
#include <metal_raytracing>
using namespace metal;
struct TextureTable {
    array<texture2d<float>, NEMI_TEXTURE_TABLE_CAPACITY> textures;
};

)"),
NEMI_MSL_SOURCE(R"(using namespace raytracing;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Thing {
    float4 normal_x;
    float4 normal_y;
    float4 normal_z;
    float4 tint;
    ulong corners;
    ulong indices;
    uint material;
    uint classes;
    uint first;
    uint count;
    uint base;
    uint stride;
    uint flags;
    uint unused;
};

)"),
NEMI_MSL_SOURCE(R"(struct S3_Inner {
    float4 colour;
    float4 tint;
    float4 depth;
    float4 thin;
    float4 map;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Material {
    float4 base;
    float4 glow;
    float4 form;
    uint4 maps;
    float4 place;
    float turn;
    uint flags;
    uint unused_a;
    uint unused_b;
    S3_Inner inner;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Hit {
    bool found;
    float t;
    uint thing;
    uint triangle;
    float2 at;
    bool front;
};

)"),
NEMI_MSL_SOURCE(R"(struct Limits {
    float4 clear;
    float4 corners;
    uint4 counts;
};

)"),
NEMI_MSL_SOURCE(R"(static ray_hit fledge_rq_candidate(thread fledge_rq& q) {
    ray_hit h;
    intersection_type k = q.get_candidate_intersection_type();
    h.kind = k == intersection_type::triangle ? 1u : k == intersection_type::bounding_box ? 3u : 0u;
    h.t = q.get_candidate_triangle_distance();
    h.instance_custom_index = q.get_candidate_user_instance_id();
    h.instance_index = q.get_candidate_instance_id();
    h.geometry_index = q.get_candidate_geometry_id();
    h.primitive_index = q.get_candidate_primitive_id();
    h.barycentrics = q.get_candidate_triangle_barycentric_coord();
    h.front_face = q.is_candidate_triangle_front_facing();
    return h;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool has(uint flags, uint flag) {
    return (flags & flag) != 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 picture(constant TextureTable& table, sampler s, uint i, float2 uv, float level_) {
    return table.textures[i].sample(s, uv, level(level_));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 uv_in(S1_Material m, float2 uv) {
    float c = cos(m.turn);
    float s = sin(m.turn);
    float2 p = uv * m.place.zw;
    return float2(c * p.x + s * p.y, c * p.y - s * p.x) + m.place.xy;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint corner_at(S1_Thing thing, uint triangle, uint k) {
    return (thing.base + reinterpret_cast<const device uint*>(thing.indices)[(thing.first + (triangle * 3u)) + k]) * (thing.stride / 4u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 uv_of(S1_Thing thing, uint triangle, float2 at) {
    if (has(thing.flags, uint(2))) {
        return float2(0.0f);
    }
    float2 uv = float2(0.0f);
    for (int k = 0, k_end1 = 3; k < k_end1; k++) {
        uint i = corner_at(thing, triangle, uint(k));
        uv = uv + select(select(at.y, at.x, k == 1), 1.0f - at.x - at.y, k == 0) * float2(reinterpret_cast<const device float*>(thing.corners)[i + 6u], reinterpret_cast<const device float*>(thing.corners)[i + 7u]);
    }
    return uv;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_there(constant TextureTable& table, sampler pictures_sampler, S1_Material m, S1_Thing thing, uint triangle, float2 at) {
    if (!has(m.flags, uint(2))) {
        return true;
    }
    float alpha = m.base.w * thing.tint.w;
    if (m.maps.x != 4294967295u) {
        alpha = alpha * picture(table, pictures_sampler, m.maps.x, uv_in(m, uv_of(thing, triangle, at)), 0.0f).w;
    }
    return alpha >= m.glow.w;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 place_of(S1_Thing thing, uint triangle, uint k) {
    uint i = corner_at(thing, triangle, k);
    return float3(reinterpret_cast<const device float*>(thing.corners)[i], reinterpret_cast<const device float*>(thing.corners)[i + 1u], reinterpret_cast<const device float*>(thing.corners)[i + 2u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 turned(S1_Thing thing, float3 n) {
    return float3(dot(thing.normal_x.xyz, n), dot(thing.normal_y.xyz, n), dot(thing.normal_z.xyz, n));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_front(S1_Thing thing, uint triangle, float3 way) {
    if ((thing.material == 4294967295u) || (thing.corners == 0)) {
        return true;
    }
    float3 a = place_of(thing, triangle, 0u);
    return dot(turned(thing, cross(place_of(thing, triangle, 1u) - a, place_of(thing, triangle, 2u) - a)), way) <= 0.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool can_read_buf0(const device S1_Thing* things, uint2 most, uint row, uint triangle) {
    if (row >= most.x) {
        return false;
    }
    S1_Thing thing = things[row];
    return ((((thing.material < most.y) && (!(thing.corners == 0))) && (!(thing.indices == 0))) && (thing.stride >= 28u)) && (triangle < thing.count / 3u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Hit trace_buf1(instance_acceleration_structure scene, const device S1_Material* materials, const device S1_Thing* things, uint2 most, constant TextureTable& table, sampler pictures_sampler, float3 from, float3 way, float far, uint classes, bool any_) {
    uint flags = uint(0);
    if (any_) {
        flags = 4u;
    }
    fledge_rq q;
    fledge_rq_init(q, scene, from, way, 0.0f, far, flags, classes);
    while (q.next()) {
        ray_hit c = fledge_rq_candidate(q);
        if ((c.kind == 1u) && can_read_buf0(things, most, c.instance_custom_index, c.primitive_index)) {
            S1_Thing thing = things[c.instance_custom_index];
            if (is_there(table, pictures_sampler, materials[thing.material], thing, c.primitive_index, c.barycentrics)) {
                q.commit_triangle_intersection();
            }
        }
    }
    ray_hit h = fledge_rq_committed(q);
    S1_Hit hit = S1_Hit{(h.kind == 1u) && can_read_buf0(things, most, h.instance_custom_index, h.primitive_index), h.t, h.instance_custom_index, h.primitive_index, h.barycentrics, true};
    if (hit.found && (!any_)) {
        hit.front = is_front(things[hit.thing], hit.triangle, way);
    }
    return hit;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], instance_acceleration_structure scene [[buffer(11)]], constant TextureTable& table [[buffer(10)]], const device S1_Material* materials [[buffer(0)]], const device S1_Thing* things [[buffer(1)]], const device Ray* rays [[buffer(2)]], device Answer* answers [[buffer(3)]], constant Limits& params [[buffer(8)]]) {
    constexpr sampler linear_repeat(filter::linear, mip_filter::linear, address::repeat);
    if (id.x >= params.counts.x) {
        return;
    }
    Ray r = rays[id.x];
    Answer a = unknown();
    if (is_right(r)) {
        S1_Hit h = trace_buf1(scene, materials, things, uint2(uint(params.clear.w), uint(params.corners.w)), table, linear_repeat, r.from.xyz + r.way.xyz * r.way.w, r.way.xyz, r.from.w - r.way.w, params.counts.y, false);
        a.state = uint4(2u, 0u, 0u, 0u);
        if (h.found) {
            a = Answer{float4(h.t + r.way.w, h.at, 0.0f), uint4(1u, h.thing, h.triangle, 0u)};
        }
    }
    answers[id.x] = a;
}

)"),
NEMI_MSL_SOURCE(R"(struct S1_Corner {
    float3 n;
    float2 uv;
    float4 tangent;
    float4 paint;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Surface {
    float3 base;
    float alpha;
    float3 n;
    float metallic;
    float rough;
    float3 glow;
    float open;
    S3_Inner inner;
    bool goes_on;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 paint_of(uint word) {
    return float4(float(word & 255u), float((word >> 8) & 255u), float((word >> 16) & 255u), float(word >> 24)) / 255.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Corner corner_of(S1_Thing thing, uint triangle, float2 at) {
    bool plain = has(thing.flags, uint(2));
    S1_Corner c = S1_Corner{float3(0.0f), float2(0.0f), float4(0.0f), float4(0.0f)};
    for (int k = 0, k_end2 = 3; k < k_end2; k++) {
        float w = select(select(at.y, at.x, k == 1), 1.0f - at.x - at.y, k == 0);
        uint i = corner_at(thing, triangle, uint(k));
        c.n = c.n + w * float3(reinterpret_cast<const device float*>(thing.corners)[i + 3u], reinterpret_cast<const device float*>(thing.corners)[i + 4u], reinterpret_cast<const device float*>(thing.corners)[i + 5u]);
        if (plain) {
            c.paint = c.paint + w * paint_of(reinterpret_cast<const device uint*>(thing.corners)[i + 6u]);
        } else {
            c.uv = c.uv + w * float2(reinterpret_cast<const device float*>(thing.corners)[i + 6u], reinterpret_cast<const device float*>(thing.corners)[i + 7u]);
            c.tangent = c.tangent + w * float4(reinterpret_cast<const device float*>(thing.corners)[i + 8u], reinterpret_cast<const device float*>(thing.corners)[i + 9u], reinterpret_cast<const device float*>(thing.corners)[i + 10u], reinterpret_cast<const device float*>(thing.corners)[i + 11u]);
            c.paint = c.paint + w * paint_of(reinterpret_cast<const device uint*>(thing.corners)[i + 12u]);
        }
    }
    if (dot(c.n, c.n) < 1e-12f) {
        c.n = float3(0.0f, 1.0f, 0.0f);
    }
    if (dot(c.tangent.xyz, c.tangent.xyz) < 1e-12f) {
        c.tangent = float4(1.0f, 0.0f, 0.0f, 1.0f);
    }
    c.tangent = float4(c.tangent.xyz, select(1.0f, -1.0f, c.tangent.w < 0.0f));
    return c;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Surface surface_of(constant TextureTable& table, sampler pictures_sampler, S1_Material m, S1_Thing thing, S1_Corner c, bool front) {
    float2 uv = uv_in(m, c.uv);
    float4 base = m.base;
    if (m.maps.x != 4294967295u) {
        float4 t = picture(table, pictures_sampler, m.maps.x, uv, 0.0f);
        if (has(m.flags, uint(64))) {
            base = base * float4(clamp(t.xyz, float3(0.0f), float3(1.0f)), t.w);
        } else {
            base = base * float4(from_srgb(t.xyz), t.w);
        }
    }
    if (has(m.flags, uint(32))) {
        base = float4(base.xyz * c.paint.xyz, base.w);
    }
    base = base * thing.tint;
    float3 n = normalize(turned(thing, c.n));
    if (!front) {
        n = -n;
    }
    if (m.maps.y != 4294967295u) {
        float3 along = normalize(turned(thing, c.tangent.xyz));
        float3 t = normalize(along - n * dot(n, along));
        float3 fine = picture(table, pictures_sampler, m.maps.y, uv, 0.0f).xyz * 2.0f - 1.0f;
        float up = select(fine.z, sqrt(max(0.0f, 1.0f - dot(fine.xy, fine.xy))), has(m.flags, uint(256)));
        n = normalize(t * (fine.x * m.form.z) + cross(n, t) * (c.tangent.w * fine.y * m.form.z) + n * up);
    }
    float3 form = float3(1.0f, m.form.y, m.form.x);
    if (m.maps.z != 4294967295u) {
        float4 t = picture(table, pictures_sampler, m.maps.z, uv, 0.0f);
        form = float3(mix(1.0f, t.x, m.form.w), form.y * t.y, form.z * t.z);
    }
    float3 glow = m.glow.xyz;
    if (m.maps.w != 4294967295u) {
        float3 t = picture(table, pictures_sampler, m.maps.w, uv, 0.0f).xyz;
        if (has(m.flags, uint(128))) {
            glow = glow * max(t, float3(0.0f));
        } else {
            glow = glow * from_srgb(t);
        }
    }
    S1_Surface s = S1_Surface{base.xyz, base.w, n, clamp(form.z, 0.0f, 1.0f), clamp(form.y, 0.045f, 1.0f), glow, form.x, m.inner, !has(m.flags, uint(8))};
    if (has(m.flags, uint(8))) {
        s.glow = s.glow + s.base;
        s.base = float3(0.0f);
        s.inner.colour = float4(0.0f);
        s.inner.thin = float4(0.0f);
    }
    return s;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], instance_acceleration_structure scene [[buffer(11)]], constant TextureTable& table [[buffer(10)]], const device S1_Material* materials [[buffer(0)]], const device S1_Thing* things [[buffer(1)]], const device Ray* rays [[buffer(2)]], device float4* rows [[buffer(3)]], constant Limits& params [[buffer(8)]]) {
    constexpr sampler linear_repeat(filter::linear, mip_filter::linear, address::repeat);
    if (id.x >= params.counts.x) {
        return;
    }
    Ray r = rays[id.x];
    S1_Hit h = trace_buf1(scene, materials, things, uint2(uint(params.clear.w), uint(params.corners.w)), table, linear_repeat, r.from.xyz, r.way.xyz, r.from.w, params.counts.y, false);
    rows[id.x * 2u] = float4(-1.0f);
    rows[(id.x * 2u) + 1u] = float4(-1.0f);
    if (!h.found) {
        return;
    }
    S1_Thing thing = things[h.thing];
    S1_Corner c = corner_of(thing, h.triangle, h.at);
    S1_Surface s = surface_of(table, linear_repeat, materials[thing.material], thing, c, h.front);
    rows[id.x * 2u] = float4(s.base, float(h.thing));
    rows[(id.x * 2u) + 1u] = float4(h.t, c.uv, s.n.z);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#extension GL_EXT_buffer_reference : require
#extension GL_EXT_buffer_reference_uvec2 : require
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 17) uniform accelerationStructureEXT t_scene;

)"),
NEMI_COMPUTE_GLSL(R"(struct Answer {
    vec4 place;
    uvec4 state;
};
struct Ray {
    vec4 from;
    vec4 way;
};
struct S1_Hit {
    uint kind;
    float t;
    uint instance_custom_index;
    uint instance_index;
    uint geometry_index;
    uint primitive_index;
    vec2 barycentrics;
    bool front_face;
};
struct Counts {
    uvec4 counts;
};
layout(std430, binding = 12) readonly buffer Block0 { Ray b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) buffer Block1 { Answer b_answers[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Counts b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(Answer unknown() {
    return Answer(vec4(0.0), uvec4(0u));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_right(Ray r) {
    float size = length(r.way.xyz);
    vec3 a_3 = abs(r.from.xyz);
    return ((((((((size > 0.999) && (size < 1.001)) && (r.way.w >= 0.0)) && (r.from.w > r.way.w)) && (r.from.w <= 1000000.0)) && (a_3.x <= 1000000.0)) && (a_3.y <= 1000000.0)) && (a_3.z <= 1000000.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(rayQueryEXT t_ray;
S1_Hit ray_committed(uint q) {
    if (rayQueryGetIntersectionTypeEXT(t_ray, true) != gl_RayQueryCommittedIntersectionTriangleEXT) return S1_Hit(0u, 0.0, 0u, 0u, 0u, 0u, vec2(0.0), false);
    return S1_Hit(1u, rayQueryGetIntersectionTEXT(t_ray, true), uint(rayQueryGetIntersectionInstanceCustomIndexEXT(t_ray, true)), uint(rayQueryGetIntersectionInstanceIdEXT(t_ray, true)),
                 uint(rayQueryGetIntersectionGeometryIndexEXT(t_ray, true)), uint(rayQueryGetIntersectionPrimitiveIndexEXT(t_ray, true)), rayQueryGetIntersectionBarycentricsEXT(t_ray, true),
                 rayQueryGetIntersectionFrontFaceEXT(t_ray, true));
}
uint ray_begin(vec3 from, vec3 way, float near, float far, uint flags, uint classes) {
    rayQueryInitializeEXT(t_ray, t_scene, flags, classes, from, near, way, far);
    return 0u;
}
bool ray_proceed(uint q) { return rayQueryProceedEXT(t_ray); }
uint ray_confirm(uint q) { rayQueryConfirmIntersectionEXT(t_ray); return q; }

)"),
NEMI_COMPUTE_GLSL(R"(Answer nearest(Ray r_1, uint classes_1) {
    uint q_2 = 0u;
    uint _e12 = ray_begin(r_1.from.xyz, r_1.way.xyz, r_1.way.w, r_1.from.w, 1u, classes_1);
    q_2 = _e12;
    while(true) {
        uint _e14 = q_2;
        bool _e15 = ray_proceed(_e14);
        if (_e15) {
        } else {
            break;
        }
        {
        }
    }
    uint _e16 = q_2;
    S1_Hit _e17 = ray_committed(_e16);
    if ((_e17.kind != 1u)) {
        return Answer(vec4(0.0), uvec4(2u, 0u, 0u, 0u));
    }
    return Answer(vec4(_e17.t, _e17.barycentrics, 0.0), uvec4(1u, _e17.instance_custom_index, _e17.primitive_index, 0u));
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(buffer_reference, std430, buffer_reference_align = 4) readonly buffer Wholes { uint v[]; };
layout(buffer_reference, std430, buffer_reference_align = 4) readonly buffer Numbers { float v[]; };
uint load_whole(uvec2 place, uint i) { return Wholes(place).v[i]; }
float load_number(uvec2 place, uint i) { return Numbers(place).v[i]; }
bool is_nothing(uvec2 place) { return place == uvec2(0u); }

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    Answer a = Answer(vec4(0.0), uvec4(0u));
    Counts params = b_params;
    if ((id.x >= params.counts.x)) {
        return;
    }
    Ray r_2 = b_rays[id.x];
    Answer _e11 = unknown();
    a = _e11;
    bool _e13 = is_right(r_2);
    if (_e13) {
        Answer _e17 = nearest(r_2, params.counts.y);
        a = _e17;
    }
    Answer _e21 = a;
    b_answers[id.x] = _e21;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 14) readonly buffer Block2 { uint b_right[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    Answer a_1 = Answer(vec4(0.0), uvec4(0u));
    bool local = false;
    bool local_1 = false;
    Counts params = b_params;
    if ((id_1.x >= params.counts.x)) {
        return;
    }
    Ray r_2 = b_rays[id_1.x];
    Answer _e11 = unknown();
    a_1 = _e11;
    uint _e15 = b_right[0];
    if ((_e15 == 1u)) {
        bool _e20 = is_right(r_2);
        local = _e20;
    } else {
        local = false;
    }
    bool _e22 = local;
    if (_e22) {
        Answer _e26 = nearest(r_2, params.counts.y);
        a_1 = _e26;
        uint _e29 = a_1.state.x;
        if ((_e29 == 1u)) {
            uint _e36 = a_1.state.y;
            uint _e41 = a_1.state.y;
            uint _e48 = a_1.state.z;
            local_1 = (((_e36 == 0u) || (_e41 > params.counts.z)) || (_e48 >= params.counts.w));
        } else {
            local_1 = false;
        }
        bool _e54 = local_1;
        if (_e54) {
            Answer _e55 = unknown();
            a_1 = _e55;
        }
    }
    Answer _e59 = a_1;
    b_answers[id_1.x] = _e59;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(#extension GL_EXT_nonuniform_qualifier : require
#extension GL_EXT_buffer_reference : require
#extension GL_EXT_buffer_reference_uvec2 : require
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 17) uniform accelerationStructureEXT t_scene;
layout(set = 1, binding = 0) uniform sampler2D nemiTextureTable[NEMI_TEXTURE_TABLE_CAPACITY];

)"),
NEMI_COMPUTE_GLSL(R"(struct Answer {
    vec4 place;
    uvec4 state;
};
struct Ray {
    vec4 from;
    vec4 way;
};
struct S1_Hit {
    uint kind;
    float t;
    uint instance_custom_index;
    uint instance_index;
    uint geometry_index;
    uint primitive_index;
    vec2 barycentrics;
    bool front_face;
};
struct S2_Thing {
    vec4 normal_x;
    vec4 normal_y;
    vec4 normal_z;
    vec4 tint;
    uvec2 corners;
    uvec2 indices;
    uint material;
    uint classes;
    uint first;
    uint count;
    uint base;
    uint stride;
    uint flags;
    uint unused;
};
struct S4_Inner {
    vec4 colour;
    vec4 tint;
    vec4 depth;
    vec4 thin;
    vec4 map;
};
struct S2_Material {
    vec4 base;
    vec4 glow;
    vec4 form;
    uvec4 maps;
    vec4 place;
    float turn;
    uint flags;
    uint unused_a;
    uint unused_b;
    S4_Inner inner;
};
struct S2_Hit {
    bool found;
    float t;
    uint thing;
    uint triangle;
    vec2 at;
    bool front;
};
struct Limits {
    vec4 clear;
    vec4 corners;
    uvec4 counts;
};
layout(std430, binding = 12) readonly buffer Block0 { S2_Material b_materials[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) readonly buffer Block1 { S2_Thing b_things[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 14) readonly buffer Block2 { Ray b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 15) buffer Block3 { Answer b_answers[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Limits b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(rayQueryEXT t_ray;
S1_Hit ray_candidate(uint q) {
    const uint kind = rayQueryGetIntersectionTypeEXT(t_ray, false) == gl_RayQueryCandidateIntersectionTriangleEXT ? 1u : 3u;
    return S1_Hit(kind, kind == 1u ? rayQueryGetIntersectionTEXT(t_ray, false) : 0.0, uint(rayQueryGetIntersectionInstanceCustomIndexEXT(t_ray, false)),
                 uint(rayQueryGetIntersectionInstanceIdEXT(t_ray, false)), uint(rayQueryGetIntersectionGeometryIndexEXT(t_ray, false)), uint(rayQueryGetIntersectionPrimitiveIndexEXT(t_ray, false)),
                 kind == 1u ? rayQueryGetIntersectionBarycentricsEXT(t_ray, false) : vec2(0.0), kind == 1u && rayQueryGetIntersectionFrontFaceEXT(t_ray, false));
}
S1_Hit ray_committed(uint q) {
    if (rayQueryGetIntersectionTypeEXT(t_ray, true) != gl_RayQueryCommittedIntersectionTriangleEXT) return S1_Hit(0u, 0.0, 0u, 0u, 0u, 0u, vec2(0.0), false);
    return S1_Hit(1u, rayQueryGetIntersectionTEXT(t_ray, true), uint(rayQueryGetIntersectionInstanceCustomIndexEXT(t_ray, true)), uint(rayQueryGetIntersectionInstanceIdEXT(t_ray, true)),
                 uint(rayQueryGetIntersectionGeometryIndexEXT(t_ray, true)), uint(rayQueryGetIntersectionPrimitiveIndexEXT(t_ray, true)), rayQueryGetIntersectionBarycentricsEXT(t_ray, true),
                 rayQueryGetIntersectionFrontFaceEXT(t_ray, true));
}
uint ray_begin(vec3 from, vec3 way, float near, float far, uint flags, uint classes) {
    rayQueryInitializeEXT(t_ray, t_scene, flags, classes, from, near, way, far);
    return 0u;
}
bool ray_proceed(uint q) { return rayQueryProceedEXT(t_ray); }
uint ray_confirm(uint q) { rayQueryConfirmIntersectionEXT(t_ray); return q; }

)"),
NEMI_COMPUTE_GLSL(R"(bool has(uint flags_1, uint flag) {
    return ((flags_1 & flag) != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 picture(uint i, vec2 uv, float level) { return textureLod(nemiTextureTable[nonuniformEXT(i)], uv, level); }

)"),
NEMI_COMPUTE_GLSL(R"(vec2 uv_in(S2_Material m, vec2 uv_1) {
    float c_2 = cos(m.turn);
    float s_2 = sin(m.turn);
    vec2 p = (uv_1 * m.place.zw);
    return (vec2(((c_2 * p.x) + (s_2 * p.y)), ((c_2 * p.y) - (s_2 * p.x))) + m.place.xy);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint corner_at(S2_Thing thing, uint triangle, uint k) {
    uint _e10 = load_whole(thing.indices, ((thing.first + (triangle * 3u)) + k));
    return ((thing.base + _e10) * (thing.stride / 4u));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 uv_of(S2_Thing thing_1, uint triangle_1, vec2 at) {
    vec2 uv_2 = vec2(0.0);
    int k_1 = 0;
    bool _e5 = has(thing_1.flags, 2u);
    if (_e5) {
        return vec2(0.0);
    }
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e47 = k_1;
            k_1 = (_e47 + 1);
        }
        loop_init = false;
        int _e14 = k_1;
        if ((_e14 < 3)) {
        } else {
            break;
        }
        {
            int _e16 = k_1;
            uint _e18 = corner_at(thing_1, triangle_1, uint(_e16));
            vec2 _e19 = uv_2;
            int _e22 = k_1;
            int _e31 = k_1;
            float _e38 = load_number(thing_1.corners, (_e18 + 6u));
            float _e42 = load_number(thing_1.corners, (_e18 + 7u));
            uv_2 = (_e19 + (((_e31 == 0) ? ((1.0 - at.x) - at.y) : ((_e22 == 1) ? at.x : at.y)) * vec2(_e38, _e42)));
        }
    }
    vec2 _e49 = uv_2;
    return _e49;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_there(S2_Material m_1, S2_Thing thing_2, uint triangle_2, vec2 at_1) {
    float alpha = 0.0;
    bool _e8 = has(m_1.flags, 2u);
    if (!(_e8)) {
        return true;
    }
    alpha = (m_1.base.w * thing_2.tint.w);
    if ((m_1.maps.x != 4294967295u)) {
        float _e21 = alpha;
        vec2 _e24 = uv_of(thing_2, triangle_2, at_1);
        vec2 _e25 = uv_in(m_1, _e24);
        vec4 _e27 = picture(m_1.maps.x, _e25, 0.0);
        alpha = (_e21 * _e27.w);
    }
    float _e30 = alpha;
    return (_e30 >= m_1.glow.w);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 place_of(S2_Thing thing_3, uint triangle_3, uint k_2) {
    uint _e3 = corner_at(thing_3, triangle_3, k_2);
    float _e5 = load_number(thing_3.corners, _e3);
    float _e9 = load_number(thing_3.corners, (_e3 + 1u));
    float _e13 = load_number(thing_3.corners, (_e3 + 2u));
    return vec3(_e5, _e9, _e13);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 turned(S2_Thing thing_4, vec3 n) {
    return vec3(dot(thing_4.normal_x.xyz, n), dot(thing_4.normal_y.xyz, n), dot(thing_4.normal_z.xyz, n));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_front(S2_Thing thing_5, uint triangle_4, vec3 way_1) {
    bool local_2 = false;
    if (!((thing_5.material == 4294967295u))) {
        bool _e10 = is_nothing(thing_5.corners);
        local_2 = _e10;
    } else {
        local_2 = true;
    }
    bool _e12 = local_2;
    if (_e12) {
        return true;
    }
    vec3 _e15 = place_of(thing_5, triangle_4, 0u);
    vec3 _e17 = place_of(thing_5, triangle_4, 1u);
    vec3 _e20 = place_of(thing_5, triangle_4, 2u);
    vec3 _e23 = turned(thing_5, cross((_e17 - _e15), (_e20 - _e15)));
    return (dot(_e23, way_1) <= 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool can_read_buf0_(uvec2 most, uint row, uint triangle_5) {
    bool local_3 = false;
    bool local_4 = false;
    if ((row >= most.x)) {
        return false;
    }
    S2_Thing thing_8 = b_things[row];
    if ((thing_8.material < most.y)) {
        bool _e15 = is_nothing(thing_8.corners);
        local_3 = !(_e15);
    } else {
        local_3 = false;
    }
    bool _e18 = local_3;
    if (_e18) {
        bool _e22 = is_nothing(thing_8.indices);
        local_4 = !(_e22);
    } else {
        local_4 = false;
    }
    bool _e25 = local_4;
    return ((_e25 && (thing_8.stride >= 28u)) && (triangle_5 < (thing_8.count / 3u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Hit trace_buf1_(uvec2 most_1, vec3 from_1, vec3 way_2, float far_1, uint classes_2, bool any_) {
    uint flags_2 = 0u;
    uint q_5 = 0u;
    bool local_5 = false;
    bool local_6 = false;
    S2_Hit hit = S2_Hit(false, 0.0, 0u, 0u, vec2(0.0), false);
    if (any_) {
        flags_2 = 4u;
    }
    uint _e13 = flags_2;
    uint _e14 = ray_begin(from_1, way_2, 0.0, far_1, _e13, classes_2);
    q_5 = _e14;
    while(true) {
        uint _e16 = q_5;
        bool _e17 = ray_proceed(_e16);
        if (_e17) {
        } else {
            break;
        }
        {
            uint _e18 = q_5;
            S1_Hit _e19 = ray_candidate(_e18);
            if ((_e19.kind == 1u)) {
                bool _e27 = can_read_buf0_(most_1, _e19.instance_custom_index, _e19.primitive_index);
                local_5 = _e27;
            } else {
                local_5 = false;
            }
            bool _e29 = local_5;
            if (_e29) {
                S2_Thing thing_9 = b_things[_e19.instance_custom_index];
                S2_Material _e37 = b_materials[thing_9.material];
                bool _e40 = is_there(_e37, thing_9, _e19.primitive_index, _e19.barycentrics);
                if (_e40) {
                    uint _e41 = q_5;
                    uint _e42 = ray_confirm(_e41);
                    q_5 = _e42;
                }
            }
        }
    }
    uint _e43 = q_5;
    S1_Hit _e44 = ray_committed(_e43);
    if ((_e44.kind == 1u)) {
        bool _e52 = can_read_buf0_(most_1, _e44.instance_custom_index, _e44.primitive_index);
        local_6 = _e52;
    } else {
        local_6 = false;
    }
    bool _e54 = local_6;
    hit = S2_Hit(_e54, _e44.t, _e44.instance_custom_index, _e44.primitive_index, _e44.barycentrics, true);
    bool _e63 = hit.found;
    if ((_e63 && !(any_))) {
        uint _e69 = hit.thing;
        S2_Thing _e71 = b_things[_e69];
        uint _e73 = hit.triangle;
        bool _e74 = is_front(_e71, _e73, way_2);
        hit.front = _e74;
    }
    S2_Hit _e75 = hit;
    return _e75;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    Answer a_2 = Answer(vec4(0.0), uvec4(0u));
    Limits params = b_params;
    if ((id_2.x >= params.counts.x)) {
        return;
    }
    Ray r_2 = b_rays[id_2.x];
    Answer _e11 = unknown();
    a_2 = _e11;
    bool _e13 = is_right(r_2);
    if (_e13) {
        S2_Hit _e42 = trace_buf1_(uvec2(uint(params.clear.w), uint(params.corners.w)), (r_2.from.xyz + (r_2.way.xyz * r_2.way.w)), r_2.way.xyz, (r_2.from.w - r_2.way.w), params.counts.y, false);
        a_2.state = uvec4(2u, 0u, 0u, 0u);
        if (_e42.found) {
            a_2 = Answer(vec4((_e42.t + r_2.way.w), _e42.at, 0.0), uvec4(1u, _e42.thing, _e42.triangle, 0u));
        }
    }
    Answer _e66 = a_2;
    b_answers[id_2.x] = _e66;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Ray {
    vec4 from;
    vec4 way;
};
struct S1_Hit {
    uint kind;
    float t;
    uint instance_custom_index;
    uint instance_index;
    uint geometry_index;
    uint primitive_index;
    vec2 barycentrics;
    bool front_face;
};
struct S2_Thing {
    vec4 normal_x;
    vec4 normal_y;
    vec4 normal_z;
    vec4 tint;
    uvec2 corners;
    uvec2 indices;
    uint material;
    uint classes;
    uint first;
    uint count;
    uint base;
    uint stride;
    uint flags;
    uint unused;
};
struct S4_Inner {
    vec4 colour;
    vec4 tint;
    vec4 depth;
    vec4 thin;
    vec4 map;
};
struct S2_Material {
    vec4 base;
    vec4 glow;
    vec4 form;
    uvec4 maps;
    vec4 place;
    float turn;
    uint flags;
    uint unused_a;
    uint unused_b;
    S4_Inner inner;
};
struct S2_Hit {
    bool found;
    float t;
    uint thing;
    uint triangle;
    vec2 at;
    bool front;
};
struct Limits {
    vec4 clear;
    vec4 corners;
    uvec4 counts;
};
struct S2_Corner {
    vec3 n;
    vec2 uv;
    vec4 tangent;
    vec4 paint;
};
struct S2_Surface {
    vec3 base;
    float alpha;
    vec3 n;
    float metallic;
    float rough;
    vec3 glow;
    float open;
    S4_Inner inner;
    bool goes_on;
};

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) readonly buffer Block0 { S2_Material b_materials[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 15) buffer Block3 { vec4 b_rows[]; };

)"),
NEMI_COMPUTE_GLSL(R"(vec4 paint_of(uint word) {
    return (vec4(float((word & 255u)), float(((word >> 8u) & 255u)), float(((word >> 16u) & 255u)), float((word >> 24u))) / vec4(255.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Corner corner_of(S2_Thing thing_6, uint triangle_6, vec2 at_2) {
    S2_Corner c = S2_Corner(vec3(0.0), vec2(0.0), vec4(0.0), vec4(0.0));
    int k_3 = 0;
    bool _e5 = has(thing_6.flags, 2u);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e114 = k_3;
            k_3 = (_e114 + 1);
        }
        loop_init_1 = false;
        int _e19 = k_3;
        if ((_e19 < 3)) {
        } else {
            break;
        }
        {
            int _e23 = k_3;
            int _e32 = k_3;
            float w = ((_e32 == 0) ? ((1.0 - at_2.x) - at_2.y) : ((_e23 == 1) ? at_2.x : at_2.y));
            int _e36 = k_3;
            uint _e38 = corner_at(thing_6, triangle_6, uint(_e36));
            vec3 _e41 = c.n;
            float _e45 = load_number(thing_6.corners, (_e38 + 3u));
            float _e49 = load_number(thing_6.corners, (_e38 + 4u));
            float _e53 = load_number(thing_6.corners, (_e38 + 5u));
            c.n = (_e41 + (w * vec3(_e45, _e49, _e53)));
            if (_e5) {
                vec4 _e59 = c.paint;
                uint _e63 = load_whole(thing_6.corners, (_e38 + 6u));
                vec4 _e64 = paint_of(_e63);
                c.paint = (_e59 + (w * _e64));
            } else {
                vec2 _e69 = c.uv;
                float _e73 = load_number(thing_6.corners, (_e38 + 6u));
                float _e77 = load_number(thing_6.corners, (_e38 + 7u));
                c.uv = (_e69 + (w * vec2(_e73, _e77)));
                vec4 _e83 = c.tangent;
                float _e87 = load_number(thing_6.corners, (_e38 + 8u));
                float _e91 = load_number(thing_6.corners, (_e38 + 9u));
                float _e95 = load_number(thing_6.corners, (_e38 + 10u));
                float _e99 = load_number(thing_6.corners, (_e38 + 11u));
                c.tangent = (_e83 + (w * vec4(_e87, _e91, _e95, _e99)));
                vec4 _e105 = c.paint;
                uint _e109 = load_whole(thing_6.corners, (_e38 + 12u));
                vec4 _e110 = paint_of(_e109);
                c.paint = (_e105 + (w * _e110));
            }
        }
    }
    vec3 _e117 = c.n;
    vec3 _e119 = c.n;
    if ((dot(_e117, _e119) < 1e-12)) {
        c.n = vec3(0.0, 1.0, 0.0);
    }
    vec4 _e129 = c.tangent;
    vec4 _e132 = c.tangent;
    if ((dot(_e129.xyz, _e132.xyz) < 1e-12)) {
        c.tangent = vec4(1.0, 0.0, 0.0, 1.0);
    }
    vec4 _e145 = c.tangent;
    float _e149 = c.tangent.w;
    c.tangent = vec4(_e145.xyz, ((_e149 < 0.0) ? -1.0 : 1.0));
    S2_Corner _e156 = c;
    return _e156;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 from_srgb(vec3 display) {
    vec3 c_3 = max(display, vec3(0.0));
    vec3 low = (c_3 / vec3(12.92));
    vec3 high = pow(((c_3 + vec3(0.055)) / vec3(1.055)), vec3(2.4));
    return vec3(((c_3.x <= 0.04045) ? low.x : high.x), ((c_3.y <= 0.04045) ? low.y : high.y), ((c_3.z <= 0.04045) ? low.z : high.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Surface surface_of(S2_Material m_2, S2_Thing thing_7, S2_Corner c_1, bool front) {
    vec4 base = vec4(0.0);
    vec3 n_1 = vec3(0.0);
    vec3 form = vec3(0.0);
    vec3 glow = vec3(0.0);
    S2_Surface s_1 = S2_Surface(vec3(0.0), 0.0, vec3(0.0), 0.0, 0.0, vec3(0.0), 0.0, S4_Inner(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0)), false);
    vec2 _e7 = uv_in(m_2, c_1.uv);
    base = m_2.base;
    if ((m_2.maps.x != 4294967295u)) {
        vec4 _e17 = picture(m_2.maps.x, _e7, 0.0);
        bool _e20 = has(m_2.flags, 64u);
        if (_e20) {
            vec4 _e21 = base;
            base = (_e21 * vec4(clamp(_e17.xyz, vec3(0.0), vec3(1.0)), _e17.w));
        } else {
            vec4 _e31 = base;
            vec3 _e33 = from_srgb(_e17.xyz);
            base = (_e31 * vec4(_e33, _e17.w));
        }
    }
    bool _e39 = has(m_2.flags, 32u);
    if (_e39) {
        vec4 _e40 = base;
        float _e46 = base.w;
        base = vec4((_e40.xyz * c_1.paint.xyz), _e46);
    }
    vec4 _e48 = base;
    base = (_e48 * thing_7.tint);
    vec3 _e52 = turned(thing_7, c_1.n);
    n_1 = normalize(_e52);
    if (!(front)) {
        vec3 _e56 = n_1;
        n_1 = -(_e56);
    }
    if ((m_2.maps.y != 4294967295u)) {
        vec3 _e64 = turned(thing_7, c_1.tangent.xyz);
        vec3 along = normalize(_e64);
        vec3 _e66 = n_1;
        vec3 _e67 = n_1;
        vec3 t = normalize((along - (_e66 * dot(_e67, along))));
        vec4 _e75 = picture(m_2.maps.y, _e7, 0.0);
        vec3 fine = ((_e75.xyz * 2.0) - vec3(1.0));
        bool _e93 = has(m_2.flags, 256u);
        float up = (_e93 ? sqrt(max(0.0, (1.0 - dot(fine.xy, fine.xy)))) : fine.z);
        vec3 _e100 = n_1;
        vec3 _e111 = n_1;
        n_1 = normalize((((t * (fine.x * m_2.form.z)) + (cross(_e100, t) * ((c_1.tangent.w * fine.y) * m_2.form.z))) + (_e111 * up)));
    }
    form = vec3(1.0, m_2.form.y, m_2.form.x);
    if ((m_2.maps.z != 4294967295u)) {
        vec4 _e129 = picture(m_2.maps.z, _e7, 0.0);
        float _e136 = form.y;
        float _e140 = form.z;
        form = vec3(mix(1.0, _e129.x, m_2.form.w), (_e136 * _e129.y), (_e140 * _e129.z));
    }
    glow = m_2.glow.xyz;
    if ((m_2.maps.w != 4294967295u)) {
        vec4 _e154 = picture(m_2.maps.w, _e7, 0.0);
        vec3 t_1 = _e154.xyz;
        bool _e158 = has(m_2.flags, 128u);
        if (_e158) {
            vec3 _e159 = glow;
            glow = (_e159 * max(t_1, vec3(0.0)));
        } else {
            vec3 _e164 = glow;
            vec3 _e165 = from_srgb(t_1);
            glow = (_e164 * _e165);
        }
    }
    vec4 _e167 = base;
    float _e170 = base.w;
    vec3 _e171 = n_1;
    float _e173 = form.z;
    float _e178 = form.y;
    vec3 _e182 = glow;
    float _e184 = form.x;
    bool _e188 = has(m_2.flags, 8u);
    s_1 = S2_Surface(_e167.xyz, _e170, _e171, clamp(_e173, 0.0, 1.0), clamp(_e178, 0.045, 1.0), _e182, _e184, m_2.inner, !(_e188));
    bool _e194 = has(m_2.flags, 8u);
    if (_e194) {
        vec3 _e197 = s_1.glow;
        vec3 _e199 = s_1.base;
        s_1.glow = (_e197 + _e199);
        s_1.base = vec3(0.0);
        s_1.inner.colour = vec4(0.0);
        s_1.inner.thin = vec4(0.0);
    }
    S2_Surface _e212 = s_1;
    return _e212;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool can_read_buf0_res(uvec2 most_2, uint row_1, uint triangle_7) {
    bool local_7 = false;
    bool local_8 = false;
    if ((row_1 >= most_2.x)) {
        return false;
    }
    S2_Thing thing_8 = b_things[row_1];
    if ((thing_8.material < most_2.y)) {
        bool _e15 = is_nothing(thing_8.corners);
        local_7 = !(_e15);
    } else {
        local_7 = false;
    }
    bool _e18 = local_7;
    if (_e18) {
        bool _e22 = is_nothing(thing_8.indices);
        local_8 = !(_e22);
    } else {
        local_8 = false;
    }
    bool _e25 = local_8;
    return ((_e25 && (thing_8.stride >= 28u)) && (triangle_7 < (thing_8.count / 3u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Hit trace_buf1_res(uvec2 most_3, vec3 from_2, vec3 way_3, float far_2, uint classes_3, bool any_1) {
    uint flags_3 = 0u;
    uint q_6 = 0u;
    bool local_9 = false;
    bool local_10 = false;
    S2_Hit hit_1 = S2_Hit(false, 0.0, 0u, 0u, vec2(0.0), false);
    if (any_1) {
        flags_3 = 4u;
    }
    uint _e13 = flags_3;
    uint _e14 = ray_begin(from_2, way_3, 0.0, far_2, _e13, classes_3);
    q_6 = _e14;
    while(true) {
        uint _e16 = q_6;
        bool _e17 = ray_proceed(_e16);
        if (_e17) {
        } else {
            break;
        }
        {
            uint _e18 = q_6;
            S1_Hit _e19 = ray_candidate(_e18);
            if ((_e19.kind == 1u)) {
                bool _e27 = can_read_buf0_res(most_3, _e19.instance_custom_index, _e19.primitive_index);
                local_9 = _e27;
            } else {
                local_9 = false;
            }
            bool _e29 = local_9;
            if (_e29) {
                S2_Thing thing_9 = b_things[_e19.instance_custom_index];
                S2_Material _e37 = b_materials[thing_9.material];
                bool _e40 = is_there(_e37, thing_9, _e19.primitive_index, _e19.barycentrics);
                if (_e40) {
                    uint _e41 = q_6;
                    uint _e42 = ray_confirm(_e41);
                    q_6 = _e42;
                }
            }
        }
    }
    uint _e43 = q_6;
    S1_Hit _e44 = ray_committed(_e43);
    if ((_e44.kind == 1u)) {
        bool _e52 = can_read_buf0_res(most_3, _e44.instance_custom_index, _e44.primitive_index);
        local_10 = _e52;
    } else {
        local_10 = false;
    }
    bool _e54 = local_10;
    hit_1 = S2_Hit(_e54, _e44.t, _e44.instance_custom_index, _e44.primitive_index, _e44.barycentrics, true);
    bool _e63 = hit_1.found;
    if ((_e63 && !(any_1))) {
        uint _e69 = hit_1.thing;
        S2_Thing _e71 = b_things[_e69];
        uint _e73 = hit_1.triangle;
        bool _e74 = is_front(_e71, _e73, way_3);
        hit_1.front = _e74;
    }
    S2_Hit _e75 = hit_1;
    return _e75;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    Limits params = b_params;
    if ((id_3.x >= params.counts.x)) {
        return;
    }
    Ray r_2 = b_rays[id_3.x];
    S2_Hit _e30 = trace_buf1_res(uvec2(uint(params.clear.w), uint(params.corners.w)), r_2.from.xyz, r_2.way.xyz, r_2.from.w, params.counts.y, false);
    b_rows[(id_3.x * 2u)] = vec4(-1.0);
    b_rows[((id_3.x * 2u) + 1u)] = vec4(-1.0);
    if (!(_e30.found)) {
        return;
    }
    S2_Thing thing_10 = b_things[_e30.thing];
    S2_Corner _e55 = corner_of(thing_10, _e30.triangle, _e30.at);
    S2_Material _e61 = b_materials[thing_10.material];
    S2_Surface _e63 = surface_of(_e61, thing_10, _e55, _e30.front);
    b_rows[(id_3.x * 2u)] = vec4(_e63.base, float(_e30.thing));
    b_rows[((id_3.x * 2u) + 1u)] = vec4(_e30.t, _e55.uv, _e63.n.z);
    return;
}

)")};

inline Kernel triangles() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}), 2, 64, 1, 0, 0, true};
}

inline Kernel trianglesChecked() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12}),
            joined(kGlsl, {0, 1, 2, 3, 11, 4, 5, 6, 7, 8, 9, 12}), 3, 64, 1, 0, 0, true};
}

inline Kernel thingsMet() {
    return {joined(kMetal, {13, 14, 1, 2, 15, 16, 17, 3, 18, 19, 5, 6, 7, 20, 8, 9, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32}),
            joined(kGlsl, {13, 14, 15, 16, 17, 18, 19, 5, 6, 20, 9, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32}), 4, 64, 1, 0, 0, true};
}

inline Kernel surfacesMet() {
    return {joined(kMetal, {13, 14, 15, 16, 17, 3, 18, 33, 34, 2, 19, 5, 6, 7, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 35, 36, 37, 38, 30, 31, 39}),
            joined(kGlsl, {13, 14, 33, 34, 16, 17, 35, 19, 20, 9, 21, 22, 23, 24, 25, 26, 27, 28, 29, 36, 37, 38, 39, 40, 41, 42}), 4, 64, 1, 0, 0, true};
}

} // namespace nemi::compute::ray_asks
