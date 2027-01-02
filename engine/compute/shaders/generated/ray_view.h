// Made by tools/fledge/shaders.py from ray_view.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::ray_view {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
#include <metal_raytracing>
using namespace metal;
using namespace raytracing;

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
NEMI_MSL_SOURCE(R"(struct Seen {
    bool hit;
    float t;
    uint instance;
    uint triangle;
};

)"),
NEMI_MSL_SOURCE(R"(struct View {
    float4x4 back;
    float4 eye;
    float4 params;
    float4 near;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Seen nearest(instance_acceleration_structure scene, float3 from, float3 way, uint classes) {
    fledge_rq q;
    fledge_rq_init(q, scene, from, way, 0.0f, 1e30f, 0u, classes);
    while (q.next()) {
        ray_hit c = fledge_rq_candidate(q);
        if (c.kind == 1u) {
            q.commit_triangle_intersection();
        }
    }
    ray_hit h = fledge_rq_committed(q);
    if (h.kind == 0u) {
        return Seen{false, 0.0f, 0u, 0u};
    }
    return Seen{true, h.t, h.instance_custom_index, h.primitive_index + (h.geometry_index * 65537u)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 colour_of(uint number) {
    uint v = (number * 747796405u) + 2891336453u;
    v = ((v >> ((v >> 28) + 4u)) ^ v) * 277803737u;
    v = (v >> 22) ^ v;
    return float3(float(v & 255u), float((v >> 8) & 255u), float((v >> 16) & 255u)) / 255.0f * 0.75f + 0.2f;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], instance_acceleration_structure scene [[buffer(11)]], texture2d<float, access::write> picture [[texture(0)]], constant View& params [[buffer(8)]]) {
    if ((id.x >= uint(params.params.x)) || (id.y >= uint(params.params.y))) {
        return;
    }
    float2 at = float2((float(id.x) + 0.5f) / params.params.x * 2.0f - 1.0f, 1.0f - (float(id.y) + 0.5f) / params.params.y * 2.0f);
    float4 n = params.back * float4(at, params.near.x, 1.0f);
    float4 f = params.back * float4(at, 1.0f, 1.0f);
    float3 from = n.xyz / n.w;
    float3 way = normalize(f.xyz / f.w - from);
    int what = int(params.params.z + 0.5f);
    float3 c = mix(float3(0.02f, 0.03f, 0.08f), float3(0.08f, 0.12f, 0.25f), 0.5f + 0.5f * way.y);
    Seen all_ = nearest(scene, from, way, 255u);
    if (all_.hit) {
        if (what == 2) {
            float x = clamp(all_.t / max(params.params.w, 0.001f), 0.0f, 1.0f);
            c = mix(float3(1.0f, 0.95f, 0.6f), float3(0.1f, 0.15f, 0.6f), x) * (0.85f + 0.15f * fract(all_.t));
        } else if (what == 3) {
            Seen solid = nearest(scene, from, way, 1u);
            Seen glass = nearest(scene, from, way, 2u);
            Seen holes = nearest(scene, from, way, 4u);
            float near = 0.0001f * max(1.0f, all_.t);
            c = float3(0.6f);
            if (solid.hit && (abs(solid.t - all_.t) <= near)) {
                c = float3(0.85f);
            } else if (holes.hit && (abs(holes.t - all_.t) <= near)) {
                c = float3(0.2f, 0.85f, 0.25f);
            } else if (glass.hit && (abs(glass.t - all_.t) <= near)) {
                c = float3(0.25f, 0.45f, 1.0f);
            }
        } else if (what == 4) {
            c = colour_of((all_.triangle * 2654435761u) + all_.instance);
        } else {
            c = colour_of(all_.instance + 1u);
        }
    }
    picture.write(float4(c, 1.0f), uint2(int2(int2(id.xy))));
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 17) uniform accelerationStructureEXT t_scene;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Hit {
    uint kind;
    float t;
    uint instance_custom_index;
    uint instance_index;
    uint geometry_index;
    uint primitive_index;
    vec2 barycentrics;
    bool front_face;
};
struct Seen {
    bool hit;
    float t;
    uint instance;
    uint triangle;
};
struct View {
    mat4x4 back;
    vec4 eye;
    vec4 params;
    vec4 near;
};

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 0,rgba8) writeonly uniform highp image2D t_picture;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { View b_params; };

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
NEMI_COMPUTE_GLSL(R"(Seen nearest(vec3 from_1, vec3 way_1, uint classes_1) {
    uint q_4 = 0u;
    uint _e7 = ray_begin(from_1, way_1, 0.0, 1e30, 0u, classes_1);
    q_4 = _e7;
    while(true) {
        uint _e9 = q_4;
        bool _e10 = ray_proceed(_e9);
        if (_e10) {
        } else {
            break;
        }
        {
            uint _e11 = q_4;
            S1_Hit _e12 = ray_candidate(_e11);
            if ((_e12.kind == 1u)) {
                uint _e16 = q_4;
                uint _e17 = ray_confirm(_e16);
                q_4 = _e17;
            }
        }
    }
    uint _e18 = q_4;
    S1_Hit _e19 = ray_committed(_e18);
    if ((_e19.kind == 0u)) {
        return Seen(false, 0.0, 0u, 0u);
    }
    return Seen(true, _e19.t, _e19.instance_custom_index, (_e19.primitive_index + (_e19.geometry_index * 65537u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 colour_of(uint number) {
    uint v = 0u;
    v = ((number * 747796405u) + 2891336453u);
    uint _e6 = v;
    uint _e7 = v;
    uint _e14 = v;
    v = (((_e6 >> uint(((_e7 >> 28u) + 4u))) ^ _e14) * 277803737u);
    uint _e18 = v;
    uint _e21 = v;
    v = ((_e18 >> 22u) ^ _e21);
    uint _e23 = v;
    uint _e27 = v;
    uint _e33 = v;
    return (((vec3(float((_e23 & 255u)), float(((_e27 >> 8u) & 255u)), float(((_e33 >> 16u) & 255u))) / vec3(255.0)) * 0.75) + vec3(0.2));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec3 c = vec3(0.0);
    View params = b_params;
    if (((id.x >= uint(params.params.x)) || (id.y >= uint(params.params.y)))) {
        return;
    }
    vec2 at = vec2(((((float(id.x) + 0.5) / params.params.x) * 2.0) - 1.0), (1.0 - (((float(id.y) + 0.5) / params.params.y) * 2.0)));
    vec4 n = (params.back * vec4(at, params.near.x, 1.0));
    vec4 f = (params.back * vec4(at, 1.0, 1.0));
    vec3 from_2 = (n.xyz / vec3(n.w));
    vec3 way_2 = normalize(((f.xyz / vec3(f.w)) - from_2));
    int what = int((params.params.z + 0.5));
    c = mix(vec3(0.02, 0.03, 0.08), vec3(0.08, 0.12, 0.25), (0.5 + (0.5 * way_2.y)));
    Seen _e80 = nearest(from_2, way_2, 255u);
    if (_e80.hit) {
        if ((what == 2)) {
            float x = clamp((_e80.t / max(params.params.w, 0.001)), 0.0, 1.0);
            c = (mix(vec3(1.0, 0.95, 0.6), vec3(0.1, 0.15, 0.6), x) * (0.85 + (0.15 * fract(_e80.t))));
        } else {
            if ((what == 3)) {
                Seen _e113 = nearest(from_2, way_2, 1u);
                Seen _e116 = nearest(from_2, way_2, 2u);
                Seen _e119 = nearest(from_2, way_2, 4u);
                float near_1 = (0.0001 * max(1.0, _e80.t));
                c = vec3(0.6);
                if ((_e113.hit && (abs((_e113.t - _e80.t)) <= near_1))) {
                    c = vec3(0.85);
                } else {
                    if ((_e119.hit && (abs((_e119.t - _e80.t)) <= near_1))) {
                        c = vec3(0.2, 0.85, 0.25);
                    } else {
                        if ((_e116.hit && (abs((_e116.t - _e80.t)) <= near_1))) {
                            c = vec3(0.25, 0.45, 1.0);
                        }
                    }
                }
            } else {
                if ((what == 4)) {
                    vec3 _e165 = colour_of(((_e80.triangle * 2654435761u) + _e80.instance));
                    c = _e165;
                } else {
                    vec3 _e169 = colour_of((_e80.instance + 1u));
                    c = _e169;
                }
            }
        }
    }
    vec3 _e174 = c;
    imageStore(t_picture, ivec2(ivec2(id.xy)), vec4(_e174, 1.0));
    return;
}

)")};

inline Kernel view() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8}), 0, 64, 1, 1, 0, true};
}

} // namespace nemi::compute::ray_view
