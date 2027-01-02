// Made by tools/fledge/shaders.py from ray_mirror.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::ray_mirror {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
#include <metal_raytracing>
using namespace metal;
struct TextureTable {
    array<texture2d<float>, NEMI_TEXTURE_TABLE_CAPACITY> textures;
};

)"),
NEMI_MSL_SOURCE(R"(using namespace raytracing;

)"),
NEMI_MSL_SOURCE(R"(struct S5_Thing {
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
NEMI_MSL_SOURCE(R"(struct S5_Material {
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
NEMI_MSL_SOURCE(R"(struct Layer {
    float t;
    uint thing;
    uint triangle;
    float2 at;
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
NEMI_MSL_SOURCE(R"(struct S5_Hit {
    bool found;
    float t;
    uint thing;
    uint triangle;
    float2 at;
    bool front;
};

)"),
NEMI_MSL_SOURCE(R"(struct Layers {
    Layer a;
    Layer b;
    Layer c;
    Layer d;
    S5_Hit behind;
};

)"),
NEMI_MSL_SOURCE(R"(struct View {
    float4x4 from_clip;
    float4 eye;
    float4 size_;
    float4 rays;
    float4 way;
    float4 sun_way;
    float4 sun;
    float4 above;
    float4 below;
    float4 start;
    float4 path;
    float4 has;
    float4 fog;
    float4 clear;
    float4 corners;
    float4 luma;
    float4 luma_from;
    float4 luma_cell;
    float4 luma_cells;
};

)"),
NEMI_MSL_SOURCE(R"(struct S5_Corner {
    float3 n;
    float2 uv;
    float4 tangent;
    float4 paint;
};

)"),
NEMI_MSL_SOURCE(R"(struct S5_Surface {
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
NEMI_MSL_SOURCE(R"(struct S1_Shadow {
    int offset;
    int side;
    int2 texel;
    int resolution;
    float3 way;
    float3 n;
    float distance_;
    float bias_;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_GridLamp {
    float3 light;
    float3 way;
    float facing;
    float shines;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Lit {
    float3 diffuse;
    float3 shine;
    float open;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Near {
    float3 way;
    float fade;
    float distance_;
};

)"),
NEMI_MSL_SOURCE(R"(struct S6_Room {
    float3 light;
    float share;
};

)"),
NEMI_MSL_SOURCE(R"(struct Seen {
    float3 body;
    float3 mirrored;
    float3 weight;
};

)"),
NEMI_MSL_SOURCE(R"(struct Way {
    float3 light;
    float rays;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 normal_of(float2 e) {
    float z = 1.0f - abs(e.x) - abs(e.y);
    float t = max(-z, 0.0f);
    return normalize(float3(e.x + select(t, -t, e.x >= 0.0f), e.y + select(t, -t, e.y >= 0.0f), z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 beside(float3 n) {
    if (abs(n.z) < 0.999f) {
        return normalize(cross(float3(0.0f, 0.0f, 1.0f), n));
    }
    return normalize(cross(float3(1.0f, 0.0f, 0.0f), n));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 seen_normal(float3 eye, float alpha, float2 by) {
    float3 v = normalize(float3(alpha * eye.x, alpha * eye.y, eye.z));
    float square = v.x * v.x + v.y * v.y;
    float3 one = float3(1.0f, 0.0f, 0.0f);
    if (square > 0.0f) {
        one = float3(-v.y, v.x, 0.0f) * rsqrt(square);
    }
    float r = sqrt(by.x);
    float turn = 2.0f * 3.1415927f * by.y;
    float a = r * cos(turn);
    float s = 0.5f * (1.0f + v.z);
    float b = (1.0f - s) * sqrt(max(1.0f - a * a, 0.0f)) + s * r * sin(turn);
    float3 n = a * one + b * cross(v, one) + sqrt(max(0.0f, 1.0f - a * a - b * b)) * v;
    return normalize(float3(alpha * n.x, alpha * n.y, max(n.z, 1e-6f)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 thrown(float3 n, float3 eye, float rough, float2 by, float mirror_var) {
    float3 r = reflect(-eye, n);
    if (rough < mirror_var) {
        return r;
    }
    float3 t = beside(n);
    float3 b = cross(n, t);
    float3 h = seen_normal(float3(dot(eye, t), dot(eye, b), dot(eye, n)), rough * rough, by);
    float3 l = reflect(-eye, t * h.x + b * h.y + n * h.z);
    if (dot(l, n) > 0.0001f) {
        return normalize(l);
    }
    return r;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float noise(float2 p) {
    return fract(52.982918f * fract(dot(p, float2(0.06711056f, 0.00583715f))));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 even(uint2 p, float frame, float sample_) {
    float f = frame + sample_ * 7.0f;
    float2 q = float2(float2(p)) + float2(5.588238f * f, 5.588238f * f * 0.7548777f);
    return fract(float2(noise(q), noise(q.yx + float2(17.0f, 59.0f))) + f * float2(0.7548777f, 0.5698403f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool has(uint flags, uint flag_var) {
    return (flags & flag_var) != 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 picture(constant TextureTable& table, sampler s, uint i, float2 uv, float level_) {
    return table.textures[i].sample(s, uv, level(level_));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 uv_in(S5_Material m, float2 uv) {
    float c = cos(m.turn);
    float s = sin(m.turn);
    float2 p = uv * m.place.zw;
    return float2(c * p.x + s * p.y, c * p.y - s * p.x) + m.place.xy;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint corner_at(S5_Thing thing, uint triangle, uint k) {
    return (thing.base + reinterpret_cast<const device uint*>(thing.indices)[(thing.first + (triangle * 3u)) + k]) * (thing.stride / 4u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 uv_of(S5_Thing thing, uint triangle, float2 at) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_there(constant TextureTable& table, sampler pictures_sampler, S5_Material m, S5_Thing thing, uint triangle, float2 at) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 place_of(S5_Thing thing, uint triangle, uint k) {
    uint i = corner_at(thing, triangle, k);
    return float3(reinterpret_cast<const device float*>(thing.corners)[i], reinterpret_cast<const device float*>(thing.corners)[i + 1u], reinterpret_cast<const device float*>(thing.corners)[i + 2u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 turned(S5_Thing thing, float3 n) {
    return float3(dot(thing.normal_x.xyz, n), dot(thing.normal_y.xyz, n), dot(thing.normal_z.xyz, n));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_front(S5_Thing thing, uint triangle, float3 way) {
    if ((thing.material == 4294967295u) || (thing.corners == 0)) {
        return true;
    }
    float3 a = place_of(thing, triangle, 0u);
    return dot(turned(thing, cross(place_of(thing, triangle, 1u) - a, place_of(thing, triangle, 2u) - a)), way) <= 0.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint2 most(View view) {
    return uint2(uint(view.clear.w), uint(view.corners.w));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Layer layer(Layers l, int i) {
    if (i == 0) {
        return l.a;
    }
    if (i == 1) {
        return l.b;
    }
    if (i == 2) {
        return l.c;
    }
    return l.d;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Surface surface_of(constant TextureTable& table, sampler pictures_sampler, S5_Material m, S5_Thing thing, S5_Corner c, bool front) {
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
    S5_Surface s = S5_Surface{base.xyz, base.w, n, clamp(form.z, 0.0f, 1.0f), clamp(form.y, 0.045f, 1.0f), glow, form.x, m.inner, !has(m.flags, uint(8))};
    if (has(m.flags, uint(8))) {
        s.glow = s.glow + s.base;
        s.base = float3(0.0f);
        s.inner.colour = float4(0.0f);
        s.inner.thin = float4(0.0f);
    }
    return s;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 paint_of(uint word) {
    return float4(float(word & 255u), float((word >> 8) & 255u), float((word >> 16) & 255u), float(word >> 24)) / 255.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Corner corner_of(S5_Thing thing, uint triangle, float2 at) {
    bool plain = has(thing.flags, uint(2));
    S5_Corner c = S5_Corner{float3(0.0f), float2(0.0f), float4(0.0f), float4(0.0f)};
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_phone() {
    return false;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 number(texture2d<float> light_map, int width, int i) {
    return light_map.read(uint2(int2(i % width, i / width)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 axis(int i) {
    return float3(select(0.0f, 1.0f, i == 0), select(0.0f, 1.0f, i == 1), select(0.0f, 1.0f, i == 2));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool inside_grid(float3 cell, float3 cells) {
    return (((((cell.x >= 0.0f) && (cell.y >= 0.0f)) && (cell.z >= 0.0f)) && (cell.x < cells.x)) && (cell.y < cells.y)) && (cell.z < cells.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int cell_number(float3 cell, float3 cells) {
    return int(cell.x + cells.x * (cell.y + cells.y * cell.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool flag(float flags, int bit) {
    return ((int(flags) / bit) % 2) == 1;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 cube_side(float3 v) {
    float3 a = abs(v);
    if ((a.x >= a.y) && (a.x >= a.z)) {
        return float3(select(1.0f, 0.0f, v.x > 0.0f), float2(select(v.z, -v.z, v.x > 0.0f), v.y) / a.x);
    }
    if (a.y >= a.z) {
        return float3(select(3.0f, 2.0f, v.y > 0.0f), float2(v.x, select(v.z, -v.z, v.y > 0.0f)) / a.y);
    }
    return float3(select(5.0f, 4.0f, v.z > 0.0f), float2(select(-v.x, v.x, v.z > 0.0f), v.y) / a.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float probe_sees(float4 plane, float3 q, float distance_) {
    float square = dot(plane.yzw, plane.yzw);
    float ratio = dot(plane.yzw, q);
    if ((ratio > 0.0f) && (ratio * ratio > 0.0001f * square * distance_ * distance_)) {
        return select(0.0f, 1.0f, ratio <= 1.0f + 0.03f * sqrt(square));
    }
    return select(0.0f, 1.0f, distance_ - 0.03f <= plane.x);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float probe_shadow(texture2d<float> light_map, int width, int offset, float3 q, float distance_, bool moments) {
    float3 at = cube_side(q);
    float2 texel = (at.yz * 0.5f + 0.5f) * 4.0f - 0.5f;
    float2 f = fract(texel);
    float plain = float(0.0f);
    float2 both = float2(0.0f);
    for (int i = 0, i_end3 = 4; i < i_end3; i++) {
        float2 corner = float2(float(i % 2), float(i / 2));
        int2 p = int2(int2(clamp(floor(texel) + corner, float2(0.0f), float2(3.0f))));
        float2 w = mix(1.0f - f, f, corner);
        float4 hit = number(light_map, width, offset + 4 + int(at.x) * 16 + p.y * 4 + p.x);
        if (moments) {
            both = both + hit.xy * (w.x * w.y);
        } else {
            plain += w.x * w.y * probe_sees(hit, q, distance_);
        }
    }
    if (!moments) {
        return plain;
    }
    if (distance_ <= both.x) {
        return 1.0f;
    }
    float spread = max(both.y - both.x * both.x, 0.0001f);
    float more = distance_ - both.x;
    float part = spread / (spread + more * more);
    return part * part * part;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 three_dots(texture2d<float> light_map, int width, int i, float4 n) {
    return float3(dot(number(light_map, width, i), n), dot(number(light_map, width, i + 1), n), dot(number(light_map, width, i + 2), n));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 cube_way(int side, float2 c) {
    if (side == 0) {
        return float3(1.0f, c.y, -c.x);
    }
    if (side == 1) {
        return float3(-1.0f, c.y, c.x);
    }
    if (side == 2) {
        return float3(c.x, 1.0f, -c.y);
    }
    if (side == 3) {
        return float3(c.x, -1.0f, c.y);
    }
    if (side == 4) {
        return float3(c.x, c.y, 1.0f);
    }
    return float3(-c.x, c.y, -1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 cube_texel(int resolution, int side, int2 texel) {
    if ((((texel.x >= 0) && (texel.y >= 0)) && (texel.x < resolution)) && (texel.y < resolution)) {
        return int3(side, texel);
    }
    float3 at = cube_side(cube_way(side, (float2(float2(texel)) + 0.5f) * 2.0f / float(resolution) - 1.0f));
    return int3(int(at.x), clamp(int2(int2(floor((at.yz * 0.5f + 0.5f) * float(resolution)))), int2(0), int2(resolution - 1)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int cube_place(S1_Shadow s, int3 at) {
    return s.offset + 1 + at.x * s.resolution * s.resolution + at.z * s.resolution + at.y;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float cube_lit(texture2d<float> light_map, int width, S1_Shadow s, int2 by) {
    int3 at = cube_texel(s.resolution, s.side, s.texel + by);
    float4 hit = number(light_map, width, cube_place(s, at));
    float3 ray = normalize(cube_way(at.x, (float2(float2(at.yz)) + 0.5f) * 2.0f / float(s.resolution) - 1.0f));
    float here = dot(hit.yzw, s.way);
    float there = dot(hit.yzw, ray);
    float depth = hit.x;
    if (((abs(dot(hit.yzw, s.n)) > 0.8f) && (abs(here) > 0.01f)) && (here * there > 0.0f)) {
        depth = depth * clamp(there / here, 0.5f, 2.0f);
    }
    return select(0.0f, 1.0f, s.distance_ - s.bias_ <= depth);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float cube_smooth(texture2d<float> light_map, int width, S1_Shadow s, int2 by, float2 f) {
    return mix(mix(cube_lit(light_map, width, s, by), cube_lit(light_map, width, s, by + int2(1, 0)), f.x), mix(cube_lit(light_map, width, s, by + int2(0, 1)), cube_lit(light_map, width, s, by + int2(1, 1)), f.x), f.y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float spline(float x) {
    float a = abs(x);
    if (a < 1.0f) {
        return 2.0f / 3.0f - a * a + 0.5f * a * a * a;
    }
    return select(0.0f, (2.0f - a) * (2.0f - a) * (2.0f - a) / 6.0f, a < 2.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float cube_shadow(texture2d<float> light_map, int width, int offset, float3 from, float3 n, float facing, int most_var) {
    if (offset <= 0) {
        return 1.0f;
    }
    float4 head = number(light_map, width, offset);
    int resolution = int(head.x);
    float texel = 2.0f * length(from) / float(resolution);
    float3 p = from + n * (texel * (0.5f + 1.5f * sqrt(max(1.0f - facing * facing, 0.0f))));
    float distance_ = length(p);
    float3 way = p / max(distance_, 1e-6f);
    int taps = most_var;
    if (head.y < 0.0f) {
        taps = min(taps, 4);
    }
    float3 at = cube_side(way);
    float2 t = (at.yz * 0.5f + 0.5f) * float(resolution) - 0.5f;
    float2 f = t - floor(t);
    int2 base = int2(int2(floor(t)));
    S1_Shadow s = S1_Shadow{offset, int(at.x), base, resolution, way, n, distance_, abs(head.y) + texel * 0.5f * (1.0f - facing)};
    if (taps <= 1) {
        return cube_smooth(light_map, width, s, int2(0), f);
    }
    float lit_var = float(0.0f);
    if (taps < 6) {
        for (int j = 0, j_end4 = 4; j < j_end4; j++) {
            float y = select(select(1.0f, f.y, j == 3), 1.0f - f.y, j == 0);
            for (int i = 0, i_end5 = 4; i < i_end5; i++) {
                float x = select(select(1.0f, f.x, i == 3), 1.0f - f.x, i == 0);
                lit_var += x * y * cube_lit(light_map, width, s, int2(i - 1, j - 1));
            }
        }
        return lit_var / 9.0f;
    }
    float spread = float(1.0f);
    float source = fract(head.x);
    if (source > 0.0f) {
        float2 before = float2(0.0f);
        for (int j = (-1), j_end6 = 3; j < j_end6; j++) {
            for (int i = (-1), i_end7 = 3; i < i_end7; i++) {
                float d = number(light_map, width, cube_place(s, cube_texel(resolution, s.side, base + int2(i, j)))).x;
                if (d < distance_ - s.bias_) {
                    before = before + float2(d, 1.0f);
                }
            }
        }
        if (before.y > 0.0f) {
            float caster = before.x / before.y;
            spread = clamp(source * (distance_ - caster) / max(caster, 0.001f) / max(texel * 1.5f, 1e-6f), 1.0f, 2.0f);
        }
    }
    float2 sum = float2(0.0f);
    for (int k = 0, k_end8 = 6; k < k_end8; k++) {
        sum = sum + float2(spline((float(k - 2) - f.x) / 1.5f), spline((float(k - 2) - f.y) / 1.5f));
    }
    for (int j = 0, j_end9 = 6; j < j_end9; j++) {
        float y = spline((float(j - 2) - f.y) / 1.5f);
        for (int i = 0, i_end10 = 6; i < i_end10; i++) {
            float x = spline((float(i - 2) - f.x) / 1.5f);
            if ((y > 0.0f) && (x > 0.0f)) {
                if (spread <= 1.0f) {
                    lit_var += x * y * cube_lit(light_map, width, s, int2(i - 2, j - 2));
                } else {
                    float2 q = t + (float2(float(i - 2), float(j - 2)) - f) * spread;
                    lit_var += x * y * cube_smooth(light_map, width, s, int2(int2(floor(q))) - base, q - floor(q));
                }
            }
        }
    }
    return lit_var / max(sum.x * sum.y, 1e-6f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float map_fade(float2 uv) {
    float2 edge = min(uv, 1.0f - uv);
    return clamp(min(edge.x, edge.y) * 7.0f, 0.0f, 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float sheet_of(S3_Inner inner, float metallic) {
    return clamp(inner.thin.x / 255.0f, 0.0f, 1.0f) * (1.0f - metallic);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_any(S3_Inner inner) {
    return (inner.colour.w > 0.0f) || (inner.thin.x > 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool model_inner_flag(S3_Inner inner, int bit) {
    return ((int(inner.map.w) / bit) % 2) == 1;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float around_edge(S3_Inner inner) {
    return clamp(inner.tint.w, 0.0f, 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float from_behind(S3_Inner inner, float3 n, float3 way) {
    return powr(max(dot(-n, way), 0.0f), select(mix(8.0f, 2.0f, around_edge(inner)), inner.thin.y, inner.thin.y > 0.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 through(S3_Inner inner, float3 way, float3 eye, float facing) {
    float3 left = inner.tint.xyz;
    float g = inner.thin.z;
    if (g != 0.0f) {
        float k = 1.0f + g * g - 2.0f * g * dot(-way, eye);
        left = left * min((1.0f - g * g) / (k * sqrt(k)), 16.0f);
    }
    if (inner.thin.w > 1.0001f) {
        float edge = (inner.thin.w - 1.0f) / (inner.thin.w + 1.0f);
        float straight = edge * edge;
        left = left * (1.0f - (straight + (1.0f - straight) * powr(1.0f - clamp(facing, 0.0f, 1.0f), 5.0f)));
    }
    return left;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 from_lamp(S3_Inner inner, float3 n, float3 way, float3 eye, float sheet, float depth, float3 tint) {
    float behind = max(-dot(n, way), 0.0f);
    if (behind <= 0.0f) {
        return float3(0.0f);
    }
    float3 sum = float3(sheet * behind);
    if (inner.colour.w > 0.0f) {
        float3 passes_var = select(float3(1.0f), exp((-inner.depth.xyz) * depth / max(inner.depth.w, 1e-6f)), inner.depth.w > 0.0f);
        sum = sum + tint * (from_behind(inner, n, way) * inner.map.x * inner.colour.w) * passes_var;
    }
    return sum * through(inner, way, eye, max(dot(n, eye), 0.0001f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Lit with_lamp(S1_Lit before, float3 light, float3 way, float fade, float3 n, float3 eye, float rough) {
    float power = mix(8.0f, 256.0f, (1.0f - rough) * (1.0f - rough));
    float facing = max(dot(n, way), 0.0f);
    return S1_Lit{before.diffuse + light * (fade * (facing - 0.5f) * 0.6f), before.shine + light * (fade * (facing * powr(max(dot(n, normalize(way + eye)), 0.0f), power) * (power + 8.0f) * 0.04f)), before.open};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 probe_boxes_axis(int i) {
    return int3(select(0, 1, i == 0), select(0, 1, i == 1), select(0, 1, i == 2));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 probe_light(texture2d<float> probes, int first, float4 n) {
    int row = first / 128;
    int x = (first % 128) * 3;
    return max(float3(dot(probes.read(uint2(int2(x, row))), n), dot(probes.read(uint2(int2(x + 1, row))), n), dot(probes.read(uint2(int2(x + 2, row))), n)), float3(0.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 luma_point(float4 place, float4 way, uint kind, float3 from) {
    if (kind != 3u) {
        return place.xyz;
    }
    return place.xyz + way.xyz * clamp(dot(from - place.xyz, way.xyz), -way.w, way.w);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float luma_size(float4 settings, uint kind) {
    return select(0.0f, settings.w, kind >= 2u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 luma_arriving(float4 place, float4 colour, float4 way, float4 settings, uint kind, float3 at, float3 normal) {
    float3 to = luma_point(place, way, kind, at) - at;
    float square = dot(to, to);
    float reach = place.w;
    if (((square <= 0.0001f) || (square >= reach * reach)) || (colour.w <= 0.0f)) {
        return float3(0.0f);
    }
    float3 l = to / sqrt(square);
    float size_ = luma_size(settings, kind);
    float d2 = max(square, size_ * size_);
    float facing = max(0.0f, dot(normal, l));
    if (facing == 0.0f) {
        return float3(0.0f);
    }
    float angular = float(1.0f);
    if (kind == 1u) {
        float cone = dot(way.xyz, -l);
        if (cone <= way.w) {
            return float3(0.0f);
        }
        if (settings.x > way.w) {
            angular = clamp((cone - way.w) / (settings.x - way.w), 0.0f, 1.0f);
        }
    }
    float left = 1.0f - d2 / (reach * reach);
    return colour.xyz * (colour.w * facing * angular * (left * left / (1.0f + d2)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 luma_reflected(float4 place, float4 colour, float4 way, float4 settings, uint kind, float3 at, float3 normal, float3 eye, float3 base, float metallic, float rough) {
    float3 arriving = luma_arriving(place, colour, way, settings, kind, at, normal);
    if (((arriving.x <= 0.0f) && (arriving.y <= 0.0f)) && (arriving.z <= 0.0f)) {
        return float3(0.0f);
    }
    float3 to = luma_point(place, way, kind, at) - at;
    float square = dot(to, to);
    if (square <= 0.0001f) {
        return float3(0.0f);
    }
    float3 l = to / sqrt(square);
    float ndl = max(dot(normal, l), 0.0f);
    float ndv = max(dot(normal, eye), 0.0f);
    if ((ndl <= 1e-5f) || (ndv <= 1e-5f)) {
        return float3(0.0f);
    }
    float3 middle = eye + l;
    float middle_square = dot(middle, middle);
    if (middle_square <= 1e-8f) {
        return float3(0.0f);
    }
    float3 h = middle / sqrt(middle_square);
    float ndh = max(dot(normal, h), 0.0f);
    float vdh = max(dot(eye, h), 0.0f);
    float narrow = max(0.045f, rough);
    float alpha = clamp(narrow + luma_size(settings, kind) / sqrt(square) * 0.5f, 0.045f, 1.0f);
    float energy = narrow * narrow / (alpha * alpha);
    float a2 = alpha * alpha * alpha * alpha;
    float d = ndh * ndh * (a2 - 1.0f) + 1.0f;
    float k = (alpha + 1.0f) * (alpha + 1.0f) * 0.125f;
    float shadowing = ndl / (ndl * (1.0f - k) + k) * (ndv / (ndv * (1.0f - k) + k));
    float3 f0 = mix(float3(0.04f), base, metallic);
    float3 f = f0 + (float3(1.0f) - f0) * powr(max(1.0f - vdh, 0.0f), 5.0f);
    float3 diffuse = base * (1.0f - metallic) * (float3(1.0f) - f) * (1.0f / 3.1415927f);
    return arriving * (diffuse + f * (energy * a2 / (3.1415927f * d * d) * shadowing / max(4.0f * ndl * ndv, 1e-5f)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 band(texture2d<float> sky, sampler sky_sampler, float4 how, float3 way, float number_var) {
    float u = fract(atan2(way.z, way.x) / 6.2831855f + 0.5f + how.x / 6.2831855f);
    float v = acos(clamp(way.y, -1.0f, 1.0f)) / 3.1415927f;
    return sky.sample(sky_sampler, float2((1.0f + u * 128.0f) / 130.0f, (number_var * 66.0f + 1.0f + v * 64.0f) / float(int2(int(sky.get_width()), int(sky.get_height())).y)), level(0.0f)).xyz * how.y;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 sky_how(View view) {
    return float4(view.below.w, view.above.w, 0.0f, 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 thrown_back_about(float facing, float rough) {
    float4 r = rough * float4(-1.0f, -0.0275f, -0.572f, 0.022f) + float4(1.0f, 0.0425f, 1.04f, -0.04f);
    float a = min(r.x * r.x, exp2((-9.28f) * facing)) * r.x + r.y;
    return float2(-1.04f, 1.04f) * a + r.zw;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 sky_light(View view, texture2d<float> sky, sampler s, float3 way, float rough) {
    float band_var = clamp(rough, 0.0f, 1.0f) * 3.0f;
    float low = floor(band_var);
    return mix(band(sky, s, sky_how(view), way, low), band(sky, s, sky_how(view), way, min(low + 1.0f, 3.0f)), fract(band_var)) * view.sun.w;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 thrown_back(texture2d<float> sky, sampler sky_sampler, float facing, float rough, float2 other) {
    int2 all_ = int2(int(sky.get_width()), int(sky.get_height()));
    float2 found = sky.sample(sky_sampler, float2((1.0f + clamp(facing, 0.0f, 1.0f) * 128.0f) / 130.0f, (331.0f + clamp(rough, 0.0f, 1.0f) * 128.0f) / 460.0f), level(0.0f)).xy;
    return select(other, found, (all_.x == 130) && (all_.y == 460));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float share_of(float3 place, float3 low, float3 high, float edge) {
    float off = length(max(max(low - place, place - high), float3(0.0f)));
    if (off <= 0.0f) {
        return 1.0f;
    }
    if (edge <= 0.0f) {
        return 0.0f;
    }
    return clamp(1.0f - off / edge, 0.0f, 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float not_zero(float x) {
    return select(x, select(1e-6f, -1e-6f, x < 0.0f), abs(x) < 1e-6f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 way_from_picture(float3 place, float3 ray, float3 low, float3 high, float3 taken, float rough) {
    float3 r = float3(not_zero(ray.x), not_zero(ray.y), not_zero(ray.z));
    float3 far = max((high - place) / r, (low - place) / r);
    float3 to = place + ray * max(min(min(far.x, far.y), far.z), 0.0f) - taken;
    float long_ = length(to);
    float3 way = select(ray, to / max(long_, 1e-5f), long_ > 1e-5f);
    float a = clamp(rough, 0.0f, 1.0f);
    float3 mixed = way + (ray - way) * (a * a);
    float size_ = length(mixed);
    return select(ray, mixed / max(size_, 1e-6f), size_ > 1e-6f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 on_ball(float3 way) {
    return float2(fract(atan2(way.z, way.x) / 6.2831855f + 0.5f), acos(clamp(way.y, -1.0f, 1.0f)) / 3.1415927f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 room_probes_band(float4 head, texture2d<float> pictures, sampler pictures_sampler, float3 way, float number_var, float picture_var) {
    float2 at = on_ball(way);
    float line = floor((picture_var + 0.5f) / head.y);
    float2 texel = float2((picture_var - line * head.y) * 130.0f + 1.0f + at.x * 128.0f, line * 264.0f + number_var * 66.0f + 1.0f + at.y * 64.0f);
    return pictures.sample(pictures_sampler, texel * head.zw, level(0.0f)).xyz;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S6_Room with_room(S6_Room before, float4 head, float4 low, float4 high, float4 taken, texture2d<float> pictures, sampler pictures_sampler, float3 place, float3 ray, float rough) {
    float w = share_of(place, low.xyz, high.xyz, high.w) * (1.0f - before.share);
    if (w <= 0.0f) {
        return before;
    }
    float at = clamp(rough, 0.0f, 1.0f) * 3.0f;
    float fine = floor(at);
    float3 way = way_from_picture(place, ray, low.xyz, high.xyz, taken.xyz, rough);
    float3 light = mix(room_probes_band(head, pictures, pictures_sampler, way, fine, taken.w), room_probes_band(head, pictures, pictures_sampler, way, min(fine + 1.0f, 3.0f), taken.w), at - fine);
    return S6_Room{before.light + light * (low.w * w), before.share + w};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 from_sun(S3_Inner inner, float3 n, float3 way, float facing, float lit_var, float behind, float3 passes_var, float3 left) {
    float around = around_edge(inner);
    float wide = max((dot(n, way) + around) / (1.0f + around), 0.0f);
    return (float3(max(wide - facing, 0.0f) * lit_var) + behind * inner.map.x * passes_var * left) * inner.colour.w;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 from_sun_and_around(S3_Inner inner, float metallic, float3 n, float3 eye, float3 way, float3 sun, float lit_var, float lit_behind, float3 around, float3 around_behind, float open) {
    float sheet = sheet_of(inner, metallic);
    float facing = max(dot(n, way), 0.0f);
    float3 left = through(inner, way, eye, max(dot(n, eye), 0.0001f));
    float3 sum = sun * (sheet * (max(-dot(n, way), 0.0f) * lit_behind * left - float3(facing * lit_var)));
    if (inner.colour.w > 0.0f) {
        float3 passes_var = select(float3(1.0f), exp((-inner.depth.xyz) * 0.5f), inner.depth.w > 0.0f);
        sum = sum + inner.colour.xyz * sun * from_sun(inner, n, way, facing, lit_var, from_behind(inner, n, way) * lit_behind, passes_var, left) * select(1.0f, open, model_inner_flag(inner, 4));
    }
    if ((sheet > 0.0f) && model_inner_flag(inner, 2)) {
        sum = sum + sheet * (around_behind * left - around) * open;
    }
    return sum;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 fogged(float3 colour, float3 fog, float density, float distance_) {
    return mix(colour, fog, 1.0f - exp((-distance_) * density));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 colour_of(uint number_var) {
    uint v = (number_var * 747796405u) + 2891336453u;
    v = ((v >> ((v >> 28) + 4u)) ^ v) * 277803737u;
    v = (v >> 22) ^ v;
    return float3(float(v & 255u), float((v >> 8) & 255u), float((v >> 16) & 255u)) / 255.0f * 0.75f + 0.2f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool can_read_buf0(const device S5_Thing* things, uint2 most_var, uint row, uint triangle) {
    if (row >= most_var.x) {
        return false;
    }
    S5_Thing thing = things[row];
    return ((((thing.material < most_var.y) && (!(thing.corners == 0))) && (!(thing.indices == 0))) && (thing.stride >= 28u)) && (triangle < thing.count / 3u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Hit trace_buf1(instance_acceleration_structure scene, const device S5_Material* materials, const device S5_Thing* things, uint2 most_var, constant TextureTable& table, sampler pictures_sampler, float3 from, float3 way, float far, uint classes, bool any_) {
    uint flags = uint(0);
    if (any_) {
        flags = 4u;
    }
    fledge_rq q;
    fledge_rq_init(q, scene, from, way, 0.0f, far, flags, classes);
    while (q.next()) {
        ray_hit c = fledge_rq_candidate(q);
        if ((c.kind == 1u) && can_read_buf0(things, most_var, c.instance_custom_index, c.primitive_index)) {
            S5_Thing thing = things[c.instance_custom_index];
            if (is_there(table, pictures_sampler, materials[thing.material], thing, c.primitive_index, c.barycentrics)) {
                q.commit_triangle_intersection();
            }
        }
    }
    ray_hit h = fledge_rq_committed(q);
    S5_Hit hit = S5_Hit{(h.kind == 1u) && can_read_buf0(things, most_var, h.instance_custom_index, h.primitive_index), h.t, h.instance_custom_index, h.primitive_index, h.barycentrics, true};
    if (hit.found && (!any_)) {
        hit.front = is_front(things[hit.thing], hit.triangle, way);
    }
    return hit;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float sun_passes_buf2(instance_acceleration_structure scene, const device S5_Material* materials, const device S5_Thing* things, constant TextureTable& table, sampler s, View view, float3 place, float3 way) {
    if (trace_buf1(scene, materials, things, most(view), table, s, place, way, 10000.0f, uint(5), true).found) {
        return 0.0f;
    }
    return 1.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S6_Room seen_in_buf3(const device float4* rows, int first, texture2d<float> pictures, sampler pictures_sampler, float3 place, float3 ray, float rough) {
    S6_Room room = S6_Room{float3(0.0f), 0.0f};
    for (int i = 0, i_end11 = min(int(rows[first].x + 0.5f), 8); i < i_end11; i++) {
        if (room.share >= 1.0f) {
            break;
        }
        int at = first + 1 + i * 3;
        room = with_room(room, rows[first], rows[at], rows[at + 1], rows[at + 2], pictures, pictures_sampler, place, ray, rough);
    }
    if (room.share > 0.0f) {
        room.light = room.light / room.share;
    }
    return room;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float passes_buf4(instance_acceleration_structure scene, const device S5_Material* materials, const device S5_Thing* things, constant TextureTable& table, sampler s, View view, float3 place, float3 way, float distance_) {
    if (view.way.w < 0.5f) {
        return 1.0f;
    }
    if (trace_buf1(scene, materials, things, most(view), table, s, place + way * 0.02f, way, max(distance_ - 0.05f, 0.0f), uint(5), true).found) {
        return 0.0f;
    }
    return 1.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint luma_word_buf5(const device float4* around, uint i) {
    return as_type<uint>(around[34 + int(i / 4u)][int(i % 4u)]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 luma_lights_buf6(instance_acceleration_structure scene, const device S5_Material* materials, const device S5_Thing* things, constant TextureTable& table, sampler s, View view, const device float4* around, S5_Surface surface, float3 place, float3 eye) {
    uint lights = uint(view.luma.y + 0.5f);
    if (lights == 0u) {
        return float3(0.0f);
    }
    uint head = lights * 5u;
    uint cells = uint(view.luma_cells.w + 0.5f);
    int3 size_ = int3(int3(view.luma_cells.xyz + 0.5f));
    int3 cell = int3(int3(floor((place - view.luma_from.xyz) / view.luma_cell.xyz)));
    uint first = uint(0);
    uint count = lights;
    bool all_ = true;
    if ((((((cell.x < 0) || (cell.y < 0)) || (cell.z < 0)) || (cell.x >= size_.x)) || (cell.y >= size_.y)) || (cell.z >= size_.z)) {
        if (view.luma_cell.w > 0.5f) {
            return float3(0.0f);
        }
    } else {
        uint c = uint(cell.x + size_.x * (cell.y + size_.y * cell.z));
        if (c >= cells) {
            return float3(0.0f);
        }
        all_ = (luma_word_buf5(around, ((head + c) * 4u) + 3u) & 1u) != 0u;
        if (!all_) {
            first = luma_word_buf5(around, (head + c) * 4u);
            count = min(luma_word_buf5(around, ((head + c) * 4u) + 1u), lights);
        }
    }
    float3 sum = float3(0.0f);
    for (int j = 0, j_end12 = int(count); j < j_end12; j++) {
        uint i = uint(j);
        if (!all_) {
            i = luma_word_buf5(around, (((head + cells) * 4u) + first) + uint(j));
        }
        if (i >= lights) {
            continue;
        }
        int row = 34 + int(i) * 5;
        float4 at = around[row];
        float4 way = around[row + 2];
        float4 settings = around[row + 3];
        uint kind = as_type<uint>(around[row + 4].z);
        float3 c = luma_reflected(at, around[row + 1], way, settings, kind, place, surface.n, eye, surface.base, surface.metallic, surface.rough);
        if (!(max(c.x, max(c.y, c.z)) > 0.0f)) {
            continue;
        }
        if (settings.z > 0.5f) {
            float3 to = luma_point(at, way, kind, place) - place;
            float d = length(to);
            if (d > 0.05f) {
                c = c * passes_buf4(scene, materials, things, table, s, view, place + surface.n * 0.02f, to / d, d);
            }
        }
        sum = sum + c;
    }
    return sum;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 box_light_buf7(const device float4* boxes, texture2d<float> probes, int box, float3 place, float3 n) {
    float4 corner = boxes[box * 3];
    float4 all_ = boxes[box * 3 + 1];
    float4 turned_var = boxes[box * 3 + 2];
    float3 at = (place - corner.xyz) * corner.w - 0.5f;
    float low = min(min(at.x, at.y), at.z);
    float3 left = all_.xyz - 0.5f - at;
    float high = min(min(left.x, left.y), left.z);
    if ((low < (-0.5f)) || (high < 0.0f)) {
        return float4(0.0f);
    }
    float edge = min(low + 0.5f, high);
    float3 inside = clamp(at, float3(0.0f), all_.xyz - 1.0f);
    int3 base = int3(int3(floor(inside)));
    float3 f = fract(inside);
    int first = select(select(2, 1, f.y >= f.z), select(2, 0, f.x >= f.z), f.x >= f.y);
    int last = select(select(2, 1, f.y <= f.z), select(2, 0, f.x <= f.z), f.x <= f.y);
    if (first == last) {
        last = (first + 2) % 3;
    }
    int3 one = probe_boxes_axis(first);
    int3 three = probe_boxes_axis(last);
    int3 two = int3(1) - one - three;
    float3 parts = float3(dot(f, float3(float3(one))), dot(f, float3(float3(two))), dot(f, float3(float3(three))));
    int3 count = int3(int3(all_.xyz));
    float3 sum = float3(0.0f);
    for (int i = 0, i_end13 = 4; i < i_end13; i++) {
        int3 by = int3(0);
        float w = 1.0f - parts.x;
        if (i == 1) {
            by = one;
            w = parts.x - parts.y;
        }
        if (i == 2) {
            by = one + two;
            w = parts.y - parts.z;
        }
        if (i == 3) {
            by = int3(1);
            w = parts.z;
        }
        if (w <= 0.0f) {
            continue;
        }
        int3 c = clamp(base + by, int3(0), count - 1) + int3(int3(turned_var.xyz));
        int3 slot = int3(c.x % count.x, c.y % count.y, c.z % count.z);
        sum = sum + w * probe_light(probes, int(all_.w) + slot.x + count.x * (slot.y + count.y * slot.z), float4(1.0f, n));
    }
    return float4(sum, clamp(edge * 2.0f, 0.0f, 1.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 boxes_light_buf8(const device float4* boxes, texture2d<float> probes, float3 place, float3 n) {
    float3 sum = float3(0.0f);
    float rest = float(1.0f);
    for (int box = 0, box_end14 = clamp(int(boxes[2].w), 1, 3); box < box_end14; box++) {
        if (rest <= 0.0f) {
            break;
        }
        float4 c = box_light_buf7(boxes, probes, box, place, n);
        sum = sum + rest * c.w * c.xyz;
        rest = rest * (1.0f - c.w);
    }
    return sum;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Near near_lamp_buf9(const device float4* lamps, int i, float3 place) {
    float3 to = lamps[5 + i].xyz - place;
    float square = dot(to, to);
    float radius = lamps[5 + i].w;
    float left = clamp(1.0f - square / (radius * radius), 0.0f, 1.0f);
    float fade = left * left;
    float3 way = to * (1.0f / sqrt(max(square, 1e-6f)));
    float4 spot = lamps[26 + i];
    if (spot.w > (-1.5f)) {
        float cone = smoothstep(spot.w, lamps[13 + i].w, dot(-way, spot.xyz));
        fade = fade * cone * cone;
    }
    return S1_Near{way, fade, sqrt(square)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_GridLamp grid_lamp_buf10(const device float4* lamps, texture2d<float> light_map, int width, int at, float3 place, float3 n, bool inside, int taps) {
    S1_GridLamp lamp = S1_GridLamp{float3(0.0f), n, 0.0f, 1.0f};
    float4 source = number(light_map, width, at);
    float3 delta = source.xyz - place;
    float square = dot(delta, delta);
    if (square >= source.w * source.w) {
        return lamp;
    }
    float3 way = delta * (1.0f / sqrt(max(square, 1e-6f)));
    float facing = dot(n, way);
    if ((!inside) && (facing <= 0.0f)) {
        return lamp;
    }
    float fade = 1.0f - square / (source.w * source.w);
    float4 energy = number(light_map, width, at + 1);
    float emits = float(1.0f);
    if (energy.w > 0.0f) {
        float4 head = number(light_map, width, int(energy.w));
        if (head.z > 0.5f) {
            lamp.shines = 0.0f;
            emits = max(dot(number(light_map, width, int(head.w)).xyz, -way), 0.0f);
        }
    }
    if (emits <= 0.0f) {
        return lamp;
    }
    float seen = cube_shadow(light_map, width, int(energy.w), -delta, select(n, -n, facing < 0.0f), select(facing, max(abs(facing), 0.05f), inside), taps);
    lamp.light = energy.xyz * lamps[23].xyz * (fade * fade / (1.0f + square)) * seen * emits;
    lamp.way = way;
    lamp.facing = facing;
    return lamp;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool has_grid_buf11(const device float4* lamps) {
    if (is_phone()) {
        return false;
    }
    return lamps[22].x > 0.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 from_lamps_buf12(S3_Inner inner, const device float4* lamps, texture2d<float> light_map, float3 place, float3 n, float3 eye, float sheet, float depth, float3 tint) {
    float3 sum = float3(0.0f);
    if (has_grid_buf11(lamps)) {
        float3 cell = floor((place - lamps[21].xyz) * lamps[21].w);
        if (!inside_grid(cell, lamps[22].xyz)) {
            return sum;
        }
        int width = int(lamps[22].w);
        float4 head = number(light_map, width, cell_number(cell, lamps[22].xyz));
        for (int i = 0, i_end15 = int(head.y); i < i_end15; i++) {
            S1_GridLamp lamp = grid_lamp_buf10(lamps, light_map, width, int(head.x) + i * 2, place, -n, false, 1);
            if (lamp.facing <= 0.0f) {
                continue;
            }
            sum = sum + lamp.light * from_lamp(inner, n, lamp.way, eye, sheet, depth, tint);
        }
        return sum;
    }
    for (int i = 0, i_end16 = min(int(lamps[1].x), 8); i < i_end16; i++) {
        S1_Near lamp = near_lamp_buf9(lamps, i, place);
        if (lamp.fade <= 0.0f) {
            continue;
        }
        sum = sum + lamps[13 + i].xyz * (lamp.fade * 0.6f) * from_lamp(inner, n, lamp.way, eye, sheet, depth, tint);
    }
    return sum;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 map_uv_buf13(const device float4* lamps, float2 place) {
    float2 uv = (place - lamps[0].xy) * lamps[0].z;
    return float2(uv.x, select(uv.y, 1.0f - uv.y, lamps[1].z > 0.5f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 bounced_buf14(const device float4* lamps, texture2d<float> light_map, float3 place, float3 n) {
    int width = int(lamps[22].w);
    if ((lamps[23].w < 0.5f) || (number(light_map, width, 0).z <= 0.0f)) {
        return float4(0.0f, 0.0f, 0.0f, 1.0f);
    }
    float4 grid = lamps[21];
    float3 cells = lamps[22].xyz;
    float3 at = (place - grid.xyz) * grid.w - 0.5f;
    float3 f = fract(at);
    bool phone = lamps[23].w < 1.5f;
    int first = select(select(2, 1, f.y >= f.z), select(2, 0, f.x >= f.z), f.x >= f.y);
    int last = select(select(2, 1, f.y <= f.z), select(2, 0, f.x <= f.z), f.x <= f.y);
    if (first == last) {
        last = (first + 2) % 3;
    }
    int middle = 3 - first - last;
    float3 one = axis(first);
    float3 two = axis(middle);
    float3 three = axis(last);
    float3 parts = float3(dot(f, one), dot(f, two), dot(f, three));
    float4 sum = float4(0.0f);
    float total = float(0.0f);
    float4 all_ = float4(0.0f);
    float all_total = float(0.0f);
    for (int i = 0, i_end17 = 8; i < i_end17; i++) {
        if ((phone && (i == 4)) && (total >= 0.05f)) {
            break;
        }
        float3 corner = float3(float(i % 2), float((i / 2) % 2), float(i / 4));
        float weight = float(0.0f);
        if (phone) {
            if (i == 0) {
                corner = float3(0.0f);
                weight = 1.0f - parts.x;
            }
            if (i == 1) {
                corner = one;
                weight = parts.x - parts.y;
            }
            if (i == 2) {
                corner = one + two;
                weight = parts.y - parts.z;
            }
            if (i == 3) {
                corner = one + two + three;
                weight = parts.z;
            }
            if (i == 4) {
                corner = three;
            }
            if (i == 5) {
                corner = two;
            }
            if (i == 6) {
                corner = one + three;
            }
            if (i == 7) {
                corner = two + three;
            }
        }
        float3 cell = floor(at) + corner;
        float3 w = mix(1.0f - f, f, corner);
        float space = w.x * w.y * w.z;
        if (!phone) {
            weight = space;
        }
        if ((!inside_grid(cell, cells)) || (max(weight, space) <= 1e-6f)) {
            continue;
        }
        float4 head = number(light_map, width, cell_number(cell, cells));
        int offset = int(head.z);
        if (offset <= 0) {
            continue;
        }
        float3 delta = place - (grid.xyz + (cell + 0.5f) / grid.w);
        float distance_ = length(delta);
        float seen = float(1.0f);
        if (flag(head.w, 16)) {
            float3 to_probe = select(n, (-delta) / max(distance_, 1e-5f), distance_ > 1e-5f);
            float facing = 0.5f * dot(to_probe, n) + 0.5f;
            float3 off = delta + n * (0.24f / grid.w);
            float reach = length(off);
            float v = float(1.0f);
            if (reach > 1e-5f) {
                v = max(probe_shadow(light_map, width, offset, off, reach, true), 0.05f);
            }
            if (v < 0.2f) {
                v = v * v * v * 25.0f;
            }
            seen = (facing * facing + 0.2f) * v;
        } else if (distance_ > 1e-5f) {
            seen = probe_shadow(light_map, width, offset, delta, distance_, false);
        }
        weight = weight * seen;
        space = space * seen;
        if (max(weight, space) <= 0.0f) {
            continue;
        }
        float4 side = float4(1.0f, n);
        float3 value = float3(0.0f);
        if (flag(head.w, 1)) {
            value = three_dots(light_map, width, offset, side) * lamps[23].xyz;
        }
        if (flag(head.w, 2) && (dot(lamps[24].xyz, lamps[24].xyz) > 0.0f)) {
            value = value + three_dots(light_map, width, offset + 100, side) * lamps[24].xyz;
        }
        if (flag(head.w, 4) && (dot(lamps[25].xyz, lamps[25].xyz) > 0.0f)) {
            value = value + three_dots(light_map, width, offset + 103, side) * lamps[25].xyz;
        }
        float sky = float(0.0f);
        if (flag(head.w, 8)) {
            sky = clamp(dot(number(light_map, width, offset + 106), side) / max(0.1f, 0.5f + 0.5f * n.y), 0.0f, 1.0f);
        }
        float4 light = float4(max(value, float3(0.0f)), sky);
        sum = sum + light * weight;
        total += weight;
        if (phone) {
            all_ = all_ + light * space;
            all_total += space;
        }
    }
    float4 result = float4(0.0f);
    if (total > 1e-5f) {
        result = sum / total;
    }
    if (phone && (total < 0.05f)) {
        float4 other = float4(0.0f);
        if (all_total > 1e-5f) {
            other = all_ / all_total;
        }
        result = mix(other, result, smoothstep(0.005f, 0.05f, total));
    }
    bool known = flag(number(light_map, width, 0).w, 8) && inside_grid((place - grid.xyz) * grid.w, cells);
    return float4(result.xyz, select(1.0f, result.w, known));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Lit grid_light_buf15(const device float4* lamps, texture2d<float> light_map, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float4 from_probes = bounced_buf14(lamps, light_map, place, n);
    S1_Lit lit_var = S1_Lit{from_probes.xyz * bounce, float3(0.0f), from_probes.w};
    float3 cell = floor((place - lamps[21].xyz) * lamps[21].w);
    if (!inside_grid(cell, lamps[22].xyz)) {
        return lit_var;
    }
    int width = int(lamps[22].w);
    float4 head = number(light_map, width, cell_number(cell, lamps[22].xyz));
    float power = mix(8.0f, 256.0f, (1.0f - rough) * (1.0f - rough));
    for (int i = 0, i_end18 = int(head.y); i < i_end18; i++) {
        S1_GridLamp lamp = grid_lamp_buf10(lamps, light_map, width, int(head.x) + i * 2, place, n, false, 6);
        if (lamp.facing <= 0.0f) {
            continue;
        }
        float3 between = lamp.way + eye;
        float3 half_ = between * (1.0f / sqrt(max(dot(between, between), 1e-6f)));
        lit_var.diffuse = lit_var.diffuse + lamp.light * lamp.facing;
        lit_var.shine = lit_var.shine + lamp.light * (lamp.facing * powr(max(dot(n, half_), 0.0f), power) * (power + 8.0f) * 0.04f) * lamp.shines;
    }
    return lit_var;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float room_distance_buf16(const device float4* lamps, int row, float3 place) {
    float4 turn = lamps[row + 3];
    float3 q = place - lamps[row].xyz;
    return length(max(abs(float3(q.x * turn.x + q.z * turn.y, q.y, q.z * turn.x - q.x * turn.y)) - lamps[row + 1].xyz, float3(0.0f)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float room_least_buf17(const device float4* lamps, float3 place) {
    float least = float(0.0f);
    for (int i = 0, i_end19 = min(int(lamps[34].x), 12); i < i_end19; i++) {
        int row = 34 + 1 + i * 4;
        float much = lamps[row + 3].z;
        if (much > 0.0f) {
            least = max(least, much * (1.0f - smoothstep(0.0f, max(lamps[row + 1].w, 0.001f), room_distance_buf16(lamps, row, place))));
        }
    }
    return least;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float room_open_buf18(const device float4* lamps, float3 place, float3 n) {
    float open = float(1.0f);
    for (int i = 0, i_end20 = min(int(lamps[34].x), 12); i < i_end20; i++) {
        int row = 34 + 1 + i * 4;
        float w = 1.0f - smoothstep(0.0f, max(lamps[row + 1].w, 0.001f), room_distance_buf16(lamps, row, place));
        if (w <= 0.0f) {
            continue;
        }
        float inside = lamps[row].w;
        float4 door = lamps[row + 2];
        if (door.w > 0.0f) {
            float3 way = door.xyz - place;
            float r = length(way);
            float near = 1.0f - smoothstep(0.0f, door.w, r);
            float facing = 0.5f + 0.5f * select(1.0f, dot(n, way) / max(r, 0.0001f), r > 0.0001f);
            inside += (1.0f - inside) * near * near * facing;
        }
        open = min(open, mix(1.0f, inside, w));
    }
    return open;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Lit light_without_lamps_buf19(const device float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float open = room_open_buf18(lamps, place, n);
    float least = room_least_buf17(lamps, place);
    if (has_grid_buf11(lamps)) {
        S1_Lit from_grid = grid_light_buf15(lamps, light_map, place, n, eye, rough, bounce);
        from_grid.open = max(from_grid.open * open, least);
        return from_grid;
    }
    S1_Lit lit_var = S1_Lit{float3(0.0f), float3(0.0f), max(open, least)};
    float gloss = 1.0f - rough;
    if (lamps[0].w > 0.5f) {
        float2 uv = map_uv_buf13(lamps, place.xz);
        float fade = lamps[1].y * map_fade(uv);
        lit_var.diffuse = light_map.sample(light_sampler, uv, level(0.0f)).xyz * fade * (0.4f + 0.3f * max(n.y, 0.0f));
        if ((lamps[4].x > 0.5f) && (gloss > 0.35f)) {
            float3 r = reflect(-eye, n);
            lit_var.shine = light_map.sample(light_sampler, map_uv_buf13(lamps, place.xz + r.xz * (1.0f + 2.0f * max(r.y, 0.0f))), level(0.0f)).xyz * (fade * (gloss - 0.35f) * 1.6f);
        }
    }
    return lit_var;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 near_light_buf20(instance_acceleration_structure scene, const device S5_Material* materials, const device S5_Thing* things, constant TextureTable& table, sampler s, View view, const device float4* lamps, const device float4* around, texture2d<float> light_map, texture2d<float> box_probes, S5_Surface surface, float3 place, float3 eye) {
    float3 n = surface.n;
    float3 body = surface.base * (1.0f - surface.metallic);
    float3 sum = float3(0.0f);
    float open = float(1.0f);
    if (view.has.x > 0.5f) {
        S1_Lit lit_var = light_without_lamps_buf19(lamps, light_map, s, place, n, eye, surface.rough, surface.open);
        float sheet = sheet_of(surface.inner, surface.metallic);
        bool inside = is_any(surface.inner) && model_inner_flag(surface.inner, 1);
        float3 behind = float3(0.0f);
        if (has_grid_buf11(lamps)) {
            if (inside) {
                behind = from_lamps_buf12(surface.inner, lamps, light_map, place, n, eye, sheet, surface.inner.depth.w * 0.5f, surface.inner.colour.xyz);
            }
        } else {
            for (int i = 0, i_end21 = min(int(lamps[1].x), 8); i < i_end21; i++) {
                S1_Near lamp = near_lamp_buf9(lamps, i, place);
                if (lamp.fade <= 0.0f) {
                    continue;
                }
                float fade = lamp.fade * passes_buf4(scene, materials, things, table, s, view, place, lamp.way, lamp.distance_);
                float3 light = lamps[13 + i].xyz;
                lit_var = with_lamp(lit_var, light, lamp.way, fade, n, eye, surface.rough);
                if (inside) {
                    behind = behind + light * (fade * 0.6f) * from_lamp(surface.inner, n, lamp.way, eye, sheet, surface.inner.depth.w * 0.5f, surface.inner.colour.xyz);
                }
            }
            lit_var.diffuse = max(lit_var.diffuse, float3(0.0f));
        }
        open = lit_var.open;
        sum = body * (lit_var.diffuse + behind) + (mix(float3(0.04f), surface.base, surface.metallic) + 0.15f * (1.0f - surface.rough) * (1.0f - surface.metallic)) * lit_var.shine;
    }
    if (view.has.y > 0.5f) {
        sum = sum + body * boxes_light_buf8(around, box_probes, place, n) * surface.open;
    }
    if (view.luma.x > 0.5f) {
        sum = sum + luma_lights_buf6(scene, materials, things, table, s, view, around, surface, place, eye);
    }
    return float4(sum, open);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Seen lit_buf21(instance_acceleration_structure scene, const device S5_Material* materials, const device S5_Thing* things, constant TextureTable& table, sampler s, View view, const device float4* lamps, const device float4* around, texture2d<float> light_map, texture2d<float> box_probes, texture2d<float> rooms, texture2d<float> sky, S5_Surface surface, float3 place, float3 eye) {
    float3 n = surface.n;
    float rough = surface.rough;
    float4 near = near_light_buf20(scene, materials, things, table, s, view, lamps, around, light_map, box_probes, surface, place, eye);
    float3 above = view.above.xyz * near.w;
    float3 below = view.below.xyz * near.w;
    float3 way = normalize(view.sun_way.xyz);
    float3 sun = view.sun.xyz * view.sun_way.w;
    float facing = max(dot(n, way), 0.0f);
    float to_eye = max(dot(n, eye), 0.0001f);
    bool shadows = view.way.w > 0.5f;
    float arrives = float(1.0f);
    if (shadows && (facing > 0.0f)) {
        arrives = sun_passes_buf2(scene, materials, things, table, s, view, place + n * 0.02f, way);
    }
    bool has_sky = view.start.x > 0.5f;
    float3 all_around = mix(below, above, n.y * 0.5f + 0.5f) * view.sun.w;
    if (has_sky) {
        all_around = band(sky, s, sky_how(view), n, 4.0f) * (view.sun.w * near.w);
    }
    float3 body = surface.base * (1.0f - surface.metallic);
    float3 straight = mix(float3(0.04f), surface.base, surface.metallic);
    float3 half_ = normalize(way + eye);
    float to_half = max(dot(n, half_), 0.0f);
    float a2 = rough * rough * rough * rough;
    float d = to_half * to_half * (a2 - 1.0f) + 1.0f;
    float k = (rough + 1.0f) * (rough + 1.0f) * 0.125f;
    float masks = 0.25f / ((facing * (1.0f - k) + k) * (to_eye * (1.0f - k) + k));
    float3 shine = (straight + (1.0f - straight) * powr(1.0f - max(dot(way, half_), 0.0f), 5.0f)) * (a2 / (3.1415927f * d * d) * masks * facing * 3.1415927f);
    float3 r = reflect(-eye, n);
    float3 env = mix(mix(below, above, clamp(r.y * 0.5f + 0.5f, 0.0f, 1.0f)), all_around, rough);
    float2 parts = thrown_back_about(to_eye, rough);
    if (has_sky) {
        env = sky_light(view, sky, s, r, rough) * near.w;
        parts = thrown_back(sky, s, to_eye, rough, parts);
    }
    if (view.has.z > 0.5f) {
        S6_Room room = seen_in_buf3(around, 9, rooms, s, place, r, rough);
        if (room.share > 0.0f) {
            env = mix(env, room.light, room.share);
        }
    }
    float3 c = body * (all_around * surface.open + sun * (facing * arrives)) + sun * shine * arrives + all_around * surface.open * surface.base * (powr(1.0f - to_eye, 3.0f) * 0.25f);
    if (is_any(surface.inner)) {
        float arrives_behind = float(1.0f);
        if (shadows && (dot(n, way) < 0.0f)) {
            arrives_behind = sun_passes_buf2(scene, materials, things, table, s, view, place - n * 0.02f, way);
        }
        float3 other = mix(below, above, (-n.y) * 0.5f + 0.5f) * view.sun.w;
        if (has_sky) {
            other = band(sky, s, sky_how(view), -n, 4.0f) * (view.sun.w * near.w);
        }
        c = c + body * from_sun_and_around(surface.inner, surface.metallic, n, eye, way, sun, arrives, arrives_behind, all_around, other, surface.open);
    }
    float3 weight = (straight * parts.x + parts.y) * surface.open;
    return Seen{c + near.xyz + surface.glow, env * weight, weight};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Surface surface_met_buf22(const device S5_Material* materials, const device S5_Thing* things, constant TextureTable& table, sampler s, uint row, uint triangle, float2 at, bool front) {
    S5_Thing thing = things[row];
    return surface_of(table, s, materials[thing.material], thing, corner_of(thing, triangle, at), front);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 through_layers_buf23(instance_acceleration_structure scene, const device S5_Material* materials, const device S5_Thing* things, constant TextureTable& table, sampler s, View view, const device float4* lamps, const device float4* around, texture2d<float> light_map, texture2d<float> box_probes, texture2d<float> rooms, texture2d<float> sky, Layers layers_, int count, float3 from, float3 way, float3 behind) {
    float3 sum = float3(0.0f);
    float3 left = float3(1.0f);
    for (int i = 0, i_end22 = count; i < i_end22; i++) {
        Layer l = layer(layers_, i);
        S5_Surface surface = surface_met_buf22(materials, things, table, s, l.thing, l.triangle, l.at, is_front(things[l.thing], l.triangle, way));
        if (dot(surface.n, way) > 0.0f) {
            surface.n = -surface.n;
        }
        float a = clamp(surface.alpha, 0.0f, 1.0f);
        Seen seen = lit_buf21(scene, materials, things, table, s, view, lamps, around, light_map, box_probes, rooms, sky, surface, from + way * l.t, -way);
        sum = sum + left * (a * seen.body + seen.mirrored);
        left = left * ((1.0f - a) * (float3(1.0f) - clamp(seen.weight, float3(0.0f), float3(1.0f))) * mix(float3(1.0f), surface.base, a * clamp(view.clear.z, 0.0f, 1.0f)));
        if (max(left.x, max(left.y, left.z)) < 0.001f) {
            return sum;
        }
    }
    return sum + left * behind;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 nothing_met_buf24(View view, const device float4* around, texture2d<float> rooms, texture2d<float> sky, sampler s, float3 from, float3 way) {
    float3 env = mix(view.below.xyz, view.above.xyz, clamp(way.y * 0.5f + 0.5f, 0.0f, 1.0f));
    if (view.start.x > 0.5f) {
        env = sky_light(view, sky, s, way, 0.0f);
    }
    if (view.has.z > 0.5f) {
        S6_Room room = seen_in_buf3(around, 9, rooms, s, from, way, 0.0f);
        if (room.share > 0.0f) {
            env = mix(env, room.light, room.share);
        }
    }
    return env;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float corner_dark_buf25(instance_acceleration_structure scene, const device S5_Material* materials, const device S5_Thing* things, constant TextureTable& table, sampler s, View view, float3 place, float3 n, uint2 p, float sample_) {
    int rays = clamp(int(view.corners.x + 0.5f), 0, 2);
    if ((rays == 0) || (view.corners.y <= 0.0f)) {
        return 1.0f;
    }
    float3 t = beside(n);
    float3 b = cross(n, t);
    float dark = float(0.0f);
    for (int k = 0, k_end23 = rays; k < k_end23; k++) {
        float2 by = even(p, view.rays.z, 17.0f + sample_ * 2.0f + float(k));
        float r = sqrt(by.x);
        float turn = 2.0f * 3.1415927f * by.y;
        float3 way = normalize(t * (r * cos(turn)) + b * (r * sin(turn)) + n * sqrt(max(1.0f - by.x, 0.0f)));
        S5_Hit h = trace_buf1(scene, materials, things, most(view), table, s, place + n * 0.01f, way, view.corners.y, uint(5), false);
        if (h.found) {
            dark += 1.0f - h.t / view.corners.y;
        }
    }
    return clamp(1.0f - view.corners.z * dark / float(rays), 0.0f, 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Way on_path_buf26(instance_acceleration_structure scene, const device S5_Material* materials, const device S5_Thing* things, constant TextureTable& table, sampler s, View view, const device float4* lamps, const device float4* around, texture2d<float> light_map, texture2d<float> box_probes, texture2d<float> rooms, texture2d<float> sky, uint2 p, float sample_, S5_Surface met, float3 at, float3 by, float so_far) {
    int most_rays = clamp(int(view.path.y + 0.5f), 1, 4);
    float roughest = view.path.z;
    S5_Surface surface = met;
    float3 place = at;
    float3 way = by;
    float distance_ = so_far;
    float3 light = float3(0.0f);
    float3 left = float3(1.0f);
    float rays = float(1.0f);
    for (int b = 1, b_end24 = 5; b < b_end24; b++) {
        Seen seen = lit_buf21(scene, materials, things, table, s, view, lamps, around, light_map, box_probes, rooms, sky, surface, place, -way);
        light = light + left * seen.body;
        float share = float(0.0f);
        if (((b < most_rays) && surface.goes_on) && (surface.rough <= roughest)) {
            share = 1.0f - smoothstep(roughest * 0.75f, roughest, surface.rough);
        }
        float3 next = left * seen.weight * share;
        if ((share <= 0.0f) || (max(next.x, max(next.y, next.z)) < view.path.w)) {
            return Way{light + left * seen.mirrored, rays};
        }
        float3 n = select(surface.n, -surface.n, dot(surface.n, way) > 0.0f);
        float3 on = thrown(n, -way, surface.rough, even(p, view.rays.z, sample_ + 4.0f * float(b)), view.rays.w);
        float3 from = place + n * (view.start.z + view.start.w * distance_);
        S5_Hit h = trace_buf1(scene, materials, things, most(view), table, s, from, on, view.rays.y, uint(5), false);
        rays += 1.0f;
        if (!h.found) {
            return Way{light + left * seen.mirrored, rays};
        }
        light = light + left * seen.mirrored * (1.0f - share);
        place = from + on * h.t;
        distance_ += h.t;
        way = on;
        surface = surface_met_buf22(materials, things, table, s, h.thing, h.triangle, h.at, h.front);
        left = next;
    }
    return Way{light, rays};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Layers trace_clear_buf27(instance_acceleration_structure scene, const device S5_Material* materials, const device S5_Thing* things, uint2 most_var, constant TextureTable& table, sampler s, float3 from, float3 way, float far) {
    Layer none = Layer{1e30f, 4294967295u, 0u, float2(0.0f)};
    Layer a = none;
    Layer b = none;
    Layer c = none;
    Layer d = none;
    uint flags = uint(0);
    fledge_rq q;
    fledge_rq_init(q, scene, from, way, 0.0f, far, flags, uint(7));
    while (q.next()) {
        ray_hit h = fledge_rq_candidate(q);
        if ((h.kind != 1u) || (!can_read_buf0(things, most_var, h.instance_custom_index, h.primitive_index))) {
            continue;
        }
        S5_Thing thing = things[h.instance_custom_index];
        if (!is_there(table, s, materials[thing.material], thing, h.primitive_index, h.barycentrics)) {
            continue;
        }
        if (!has(thing.classes, uint(2))) {
            q.commit_triangle_intersection();
            continue;
        }
        Layer one = Layer{h.t, h.instance_custom_index, h.primitive_index, h.barycentrics};
        if (one.t < a.t) {
            d = c;
            c = b;
            b = a;
            a = one;
        } else if (one.t < b.t) {
            d = c;
            c = b;
            b = one;
        } else if (one.t < c.t) {
            d = c;
            c = one;
        } else if (one.t < d.t) {
            d = one;
        }
    }
    ray_hit h = fledge_rq_committed(q);
    S5_Hit hit = S5_Hit{(h.kind == 1u) && can_read_buf0(things, most_var, h.instance_custom_index, h.primitive_index), h.t, h.instance_custom_index, h.primitive_index, h.barycentrics, true};
    if (hit.found) {
        hit.front = is_front(things[hit.thing], hit.triangle, way);
    }
    return Layers{a, b, c, d, hit};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], instance_acceleration_structure scene [[buffer(11)]], texture2d<float, access::write> colour [[texture(0)]], texture2d<float, access::write> distances [[texture(1)]], texture2d<float> depth [[texture(2)]], texture2d<float> surface [[texture(3)]], texture2d<float> screen [[texture(4)]], texture2d<float> sky [[texture(5)]], texture2d<float> light_map [[texture(6)]], texture2d<float> box_probes [[texture(7)]], texture2d<float> rooms [[texture(8)]], constant TextureTable& table [[buffer(10)]], const device S5_Material* materials [[buffer(0)]], const device S5_Thing* things [[buffer(1)]], const device float4* lamps [[buffer(2)]], const device float4* around [[buffer(3)]], constant View& view [[buffer(8)]]) {
    constexpr sampler linear_repeat(filter::linear, mip_filter::linear, address::repeat);
    uint2 p = id.xy;
    if ((p.x >= uint(view.size_.x)) || (p.y >= uint(view.size_.y))) {
        return;
    }
    int2 full = int2(int2(view.size_.zw));
    int2 pixel = clamp(int2(int2((float2(float2(p)) + 0.5f) * view.size_.zw / view.size_.xy)), int2(0), full - 1);
    float4 light = float4(0.0f);
    float4 about = float4(0.0f);
    uint first = uint(0);
    float d = depth.read(uint2(pixel)).x;
    float4 g = surface.read(uint2(pixel));
    float rough = g.z;
    if (((d < 0.99999f) && (rough > 0.02f)) && (rough <= view.rays.x)) {
        float2 uv = (float2(float2(pixel)) + 0.5f) / float2(float2(full));
        if (view.eye.w > 0.5f) {
            uv = float2(uv.x, 1.0f - uv.y);
        }
        float4 clip = view.from_clip * float4(uv * 2.0f - 1.0f, select(d * 2.0f - 1.0f, d, view.way.x > 0.5f), 1.0f);
        float3 place = clip.xyz / clip.w;
        float3 to = view.eye.xyz - place;
        float far = length(to);
        float3 eye = to / max(far, 0.0001f);
        float3 n = normal_of(g.xy);
        if (dot(n, eye) < 0.0f) {
            n = -n;
        }
        bool mixed = view.way.y < 0.5f;
        bool from_screen = mixed || (view.path.x > 0.5f);
        float4 there = float4(0.0f);
        if (from_screen) {
            there = screen.read(uint2(pixel));
        }
        float share = float(0.0f);
        if (mixed) {
            share = smoothstep(max(view.start.y - 0.4f, 0.0f), view.start.y, there.w);
            if (there.w >= view.start.y) {
                share = 1.0f;
            }
        }
        about = float4(0.0f, rough, far, 0.0f);
        if (share >= 1.0f) {
            light = float4(there.xyz, 1.0f);
            about.x = -1.0f;
        } else {
            float3 from = place + n * (view.start.z + view.start.w * far);
            int samples = clamp(int(view.way.z + 0.5f), 1, 4);
            bool many = view.path.y > 1.5f;
            float3 sum = float3(0.0f);
            float hits = float(0.0f);
            float long_ = float(0.0f);
            float rays = float(0.0f);
            for (int i = 0, i_end25 = samples; i < i_end25; i++) {
                float3 way = thrown(n, eye, rough, even(p, view.rays.z, float(i)), view.rays.w);
                S5_Hit hit = S5_Hit{false, 0.0f, 4294967295u, 0u, float2(0.0f), true};
                Layer none = Layer{1e30f, 4294967295u, 0u, float2(0.0f)};
                Layers layers_ = Layers{none, none, none, none, hit};
                int clear = int(0);
                if (view.clear.x > 0.5f) {
                    layers_ = trace_clear_buf27(scene, materials, things, most(view), table, linear_repeat, from, way, view.rays.y);
                    hit = layers_.behind;
                    float end = select(1e30f, hit.t, hit.found);
                    for (int k = 0, k_end26 = clamp(int(view.clear.y + 0.5f), 1, 4); k < k_end26; k++) {
                        if (layer(layers_, k).t < end) {
                            clear += 1;
                        }
                    }
                } else {
                    hit = trace_buf1(scene, materials, things, most(view), table, linear_repeat, from, way, view.rays.y, uint(5), false);
                }
                rays += 1.0f;
                if ((!hit.found) && (clear == 0)) {
                    continue;
                }
                if (first == 0u) {
                    first = select(hit.thing, layers_.a.thing, clear > 0) + 1u;
                }
                float3 c = float3(0.0f);
                if (hit.found) {
                    S5_Surface met = surface_met_buf22(materials, things, table, linear_repeat, hit.thing, hit.triangle, hit.at, hit.front);
                    float3 at = from + way * hit.t;
                    Way on = on_path_buf26(scene, materials, things, table, linear_repeat, view, lamps, around, light_map, box_probes, rooms, sky, p, float(i), met, at, way, far + hit.t);
                    c = on.light;
                    rays += on.rays - 1.0f;
                    if (view.corners.x > 0.5f) {
                        c = c * corner_dark_buf25(scene, materials, things, table, linear_repeat, view, at, select(met.n, -met.n, dot(met.n, way) > 0.0f), p, float(i));
                    }
                } else {
                    c = nothing_met_buf24(view, around, rooms, sky, linear_repeat, from, way);
                }
                float near = hit.t;
                if (clear > 0) {
                    near = layers_.a.t;
                    if (hit.found) {
                        c = fogged(c, view.fog.xyz, view.fog.w, hit.t - near);
                    }
                    c = through_layers_buf23(scene, materials, things, table, linear_repeat, view, lamps, around, light_map, box_probes, rooms, sky, layers_, clear, from, way, c);
                }
                sum = sum + fogged(c, view.fog.xyz, view.fog.w, near);
                hits += 1.0f;
                long_ += near;
            }
            if (hits > 0.0f) {
                float sure = hits / float(samples);
                light = float4(mix(sum / hits, there.xyz, share), mix(sure, 1.0f, share));
                about.x = long_ / hits;
            } else if (from_screen && (there.w > 0.0f)) {
                light = there;
                about.x = -1.0f;
            }
            about.w = select(1.0f, rays / float(samples), many);
        }
    }
    if (view.has.w > 0.5f) {
        light = float4(0.0f);
        if (first != 0u) {
            light = float4(colour_of(first), 1.0f);
        }
    }
    colour.write(light, uint2(int2(int2(p))));
    distances.write(about, uint2(int2(int2(p))));
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#extension GL_EXT_nonuniform_qualifier : require
#extension GL_EXT_buffer_reference : require
#extension GL_EXT_buffer_reference_uvec2 : require
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 17) uniform accelerationStructureEXT t_scene;
layout(set = 1, binding = 0) uniform sampler2D nemiTextureTable[NEMI_TEXTURE_TABLE_CAPACITY];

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
struct S6_Thing {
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
struct S6_Material {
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
struct Layer {
    float t;
    uint thing;
    uint triangle;
    vec2 at;
};
struct S6_Hit {
    bool found;
    float t;
    uint thing;
    uint triangle;
    vec2 at;
    bool front;
};
struct Layers {
    Layer a;
    Layer b;
    Layer c;
    Layer d;
    S6_Hit behind;
};
struct View {
    mat4x4 from_clip;
    vec4 eye;
    vec4 size;
    vec4 rays;
    vec4 way;
    vec4 sun_way;
    vec4 sun;
    vec4 above;
    vec4 below;
    vec4 start;
    vec4 path;
    vec4 has;
    vec4 fog;
    vec4 clear;
    vec4 corners;
    vec4 luma;
    vec4 luma_from;
    vec4 luma_cell;
    vec4 luma_cells;
};
struct S6_Corner {
    vec3 n;
    vec2 uv;
    vec4 tangent;
    vec4 paint;
};
struct S6_Surface {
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
struct S2_Shadow {
    int offset;
    int side;
    ivec2 texel;
    int resolution;
    vec3 way;
    vec3 n;
    float distance_;
    float bias;
};
struct S2_GridLamp {
    vec3 light;
    vec3 way;
    float facing;
    float shines;
};
struct S2_Lit {
    vec3 diffuse;
    vec3 shine;
    float open;
};
struct S2_Near {
    vec3 way;
    float fade;
    float distance_;
};
struct S7_Room {
    vec3 light;
    float share;
};
struct Seen {
    vec3 body;
    vec3 mirrored;
    vec3 weight;
};
struct Way {
    vec3 light;
    float rays;
};

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 0,rgba16f) writeonly uniform highp image2D t_colour;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 1,rgba16f) writeonly uniform highp image2D t_distances;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_depth;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 5) uniform highp sampler2D t_surface;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 6) uniform highp sampler2D t_screen;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 7) uniform highp sampler2D t_sky;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 8) uniform highp sampler2D t_light_map;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 9) uniform highp sampler2D t_box_probes;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 10) uniform highp sampler2D t_rooms;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) readonly buffer Block0 { S6_Material b_materials[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) readonly buffer Block1 { S6_Thing b_things[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 14) readonly buffer Block2 { vec4 b_lamps[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 15) readonly buffer Block3 { vec4 b_around[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { View b_view; };

)"),
NEMI_COMPUTE_GLSL(R"(vec3 beside(vec3 n_1) {
    if ((abs(n_1.z) < 0.999)) {
        return normalize(cross(vec3(0.0, 0.0, 1.0), n_1));
    }
    return normalize(cross(vec3(1.0, 0.0, 0.0), n_1));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 seen_normal(vec3 eye, float alpha, vec2 by) {
    vec3 one = vec3(1.0, 0.0, 0.0);
    vec3 v_3 = normalize(vec3((alpha * eye.x), (alpha * eye.y), eye.z));
    float square = ((v_3.x * v_3.x) + (v_3.y * v_3.y));
    if ((square > 0.0)) {
        one = (vec3(-(v_3.y), v_3.x, 0.0) * inversesqrt(square));
    }
    float r = sqrt(by.x);
    float turn = (6.2831855 * by.y);
    float a_1 = (r * cos(turn));
    float s_17 = (0.5 * (1.0 + v_3.z));
    float b_2 = (((1.0 - s_17) * sqrt(max((1.0 - (a_1 * a_1)), 0.0))) + ((s_17 * r) * sin(turn)));
    vec3 _e56 = one;
    vec3 _e58 = one;
    vec3 n_20 = (((a_1 * _e56) + (b_2 * cross(v_3, _e58))) + (sqrt(max(0.0, ((1.0 - (a_1 * a_1)) - (b_2 * b_2)))) * v_3));
    return normalize(vec3((alpha * n_20.x), (alpha * n_20.y), max(n_20.z, 1e-6)));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 thrown(vec3 n_2, vec3 eye_1, float rough, vec2 by_1, float mirror_var) {
    vec3 r_1 = reflect(-(eye_1), n_2);
    if ((rough < mirror_var)) {
        return r_1;
    }
    vec3 _e8 = beside(n_2);
    vec3 b_3 = cross(n_2, _e8);
    vec3 _e15 = seen_normal(vec3(dot(eye_1, _e8), dot(eye_1, b_3), dot(eye_1, n_2)), (rough * rough), by_1);
    vec3 l_1 = reflect(-(eye_1), (((_e8 * _e15.x) + (b_3 * _e15.y)) + (n_2 * _e15.z)));
    if ((dot(l_1, n_2) > 0.0001)) {
        return normalize(l_1);
    }
    return r_1;
}

)"),
NEMI_COMPUTE_GLSL(R"(float noise(vec2 p) {
    return fract((52.982918 * fract(dot(p, vec2(0.06711056, 0.00583715)))));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 even(uvec2 p_1, float frame, float sample_) {
    float f_1 = (frame + (sample_ * 7.0));
    vec2 q_8 = (vec2(vec2(p_1)) + vec2((5.588238 * f_1), ((5.588238 * f_1) * 0.7548777)));
    float _e16 = noise(q_8);
    float _e22 = noise((q_8.yx + vec2(17.0, 59.0)));
    return fract((vec2(_e16, _e22) + (f_1 * vec2(0.7548777, 0.5698403))));
}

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
NEMI_COMPUTE_GLSL(R"(layout(buffer_reference, std430, buffer_reference_align = 4) readonly buffer Wholes { uint v[]; };
layout(buffer_reference, std430, buffer_reference_align = 4) readonly buffer Numbers { float v[]; };
uint load_whole(uvec2 place, uint i) { return Wholes(place).v[i]; }
float load_number(uvec2 place, uint i) { return Numbers(place).v[i]; }
bool is_nothing(uvec2 place) { return place == uvec2(0u); }

)"),
NEMI_COMPUTE_GLSL(R"(bool has(uint flags_1, uint flag_var) {
    return ((flags_1 & flag_var) != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 picture(uint i, vec2 uv, float level) { return textureLod(nemiTextureTable[nonuniformEXT(i)], uv, level); }

)"),
NEMI_COMPUTE_GLSL(R"(vec2 uv_in(S6_Material m, vec2 uv_2) {
    float c_7 = cos(m.turn);
    float s_18 = sin(m.turn);
    vec2 p_4 = (uv_2 * m.place.zw);
    return (vec2(((c_7 * p_4.x) + (s_18 * p_4.y)), ((c_7 * p_4.y) - (s_18 * p_4.x))) + m.place.xy);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint corner_at(S6_Thing thing, uint triangle, uint k_1) {
    uint _e10 = load_whole(thing.indices, ((thing.first + (triangle * 3u)) + k_1));
    return ((thing.base + _e10) * (thing.stride / 4u));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 uv_of(S6_Thing thing_1, uint triangle_1, vec2 at) {
    vec2 uv_3 = vec2(0.0);
    int k_2 = 0;
    bool _e5 = has(thing_1.flags, 2u);
    if (_e5) {
        return vec2(0.0);
    }
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e47 = k_2;
            k_2 = (_e47 + 1);
        }
        loop_init = false;
        int _e14 = k_2;
        if ((_e14 < 3)) {
        } else {
            break;
        }
        {
            int _e16 = k_2;
            uint _e18 = corner_at(thing_1, triangle_1, uint(_e16));
            vec2 _e19 = uv_3;
            int _e22 = k_2;
            int _e31 = k_2;
            float _e38 = load_number(thing_1.corners, (_e18 + 6u));
            float _e42 = load_number(thing_1.corners, (_e18 + 7u));
            uv_3 = (_e19 + (((_e31 == 0) ? ((1.0 - at.x) - at.y) : ((_e22 == 1) ? at.x : at.y)) * vec2(_e38, _e42)));
        }
    }
    vec2 _e49 = uv_3;
    return _e49;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_there(S6_Material m_1, S6_Thing thing_2, uint triangle_2, vec2 at_1) {
    float alpha_1 = 0.0;
    bool _e8 = has(m_1.flags, 2u);
    if (!(_e8)) {
        return true;
    }
    alpha_1 = (m_1.base.w * thing_2.tint.w);
    if ((m_1.maps.x != 4294967295u)) {
        float _e21 = alpha_1;
        vec2 _e24 = uv_of(thing_2, triangle_2, at_1);
        vec2 _e25 = uv_in(m_1, _e24);
        vec4 _e27 = picture(m_1.maps.x, _e25, 0.0);
        alpha_1 = (_e21 * _e27.w);
    }
    float _e30 = alpha_1;
    return (_e30 >= m_1.glow.w);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 place_of(S6_Thing thing_3, uint triangle_3, uint k_3) {
    uint _e3 = corner_at(thing_3, triangle_3, k_3);
    float _e5 = load_number(thing_3.corners, _e3);
    float _e9 = load_number(thing_3.corners, (_e3 + 1u));
    float _e13 = load_number(thing_3.corners, (_e3 + 2u));
    return vec3(_e5, _e9, _e13);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 turned(S6_Thing thing_4, vec3 n_3) {
    return vec3(dot(thing_4.normal_x.xyz, n_3), dot(thing_4.normal_y.xyz, n_3), dot(thing_4.normal_z.xyz, n_3));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_front(S6_Thing thing_5, uint triangle_4, vec3 way_1) {
    bool local = false;
    if (!((thing_5.material == 4294967295u))) {
        bool _e10 = is_nothing(thing_5.corners);
        local = _e10;
    } else {
        local = true;
    }
    bool _e12 = local;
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
NEMI_COMPUTE_GLSL(R"(uvec2 most(View view) {
    return uvec2(uint(view.clear.w), uint(view.corners.w));
}

)"),
NEMI_COMPUTE_GLSL(R"(Layer layer(Layers l, int i_4) {
    if ((i_4 == 0)) {
        return l.a;
    }
    if ((i_4 == 1)) {
        return l.b;
    }
    if ((i_4 == 2)) {
        return l.c;
    }
    return l.d;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 from_srgb(vec3 display) {
    vec3 c_8 = max(display, vec3(0.0));
    vec3 low_2 = (c_8 / vec3(12.92));
    vec3 high_2 = pow(((c_8 + vec3(0.055)) / vec3(1.055)), vec3(2.4));
    return vec3(((c_8.x <= 0.04045) ? low_2.x : high_2.x), ((c_8.y <= 0.04045) ? low_2.y : high_2.y), ((c_8.z <= 0.04045) ? low_2.z : high_2.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(S6_Surface surface_of(S6_Material m_2, S6_Thing thing_6, S6_Corner c_1, bool front) {
    vec4 base = vec4(0.0);
    vec3 n_4 = vec3(0.0);
    vec3 form = vec3(0.0);
    vec3 glow = vec3(0.0);
    S6_Surface s_1 = S6_Surface(vec3(0.0), 0.0, vec3(0.0), 0.0, 0.0, vec3(0.0), 0.0, S4_Inner(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0)), false);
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
    base = (_e48 * thing_6.tint);
    vec3 _e52 = turned(thing_6, c_1.n);
    n_4 = normalize(_e52);
    if (!(front)) {
        vec3 _e56 = n_4;
        n_4 = -(_e56);
    }
    if ((m_2.maps.y != 4294967295u)) {
        vec3 _e64 = turned(thing_6, c_1.tangent.xyz);
        vec3 along = normalize(_e64);
        vec3 _e66 = n_4;
        vec3 _e67 = n_4;
        vec3 t = normalize((along - (_e66 * dot(_e67, along))));
        vec4 _e75 = picture(m_2.maps.y, _e7, 0.0);
        vec3 fine = ((_e75.xyz * 2.0) - vec3(1.0));
        bool _e93 = has(m_2.flags, 256u);
        float up = (_e93 ? sqrt(max(0.0, (1.0 - dot(fine.xy, fine.xy)))) : fine.z);
        vec3 _e100 = n_4;
        vec3 _e111 = n_4;
        n_4 = normalize((((t * (fine.x * m_2.form.z)) + (cross(_e100, t) * ((c_1.tangent.w * fine.y) * m_2.form.z))) + (_e111 * up)));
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
    vec3 _e171 = n_4;
    float _e173 = form.z;
    float _e178 = form.y;
    vec3 _e182 = glow;
    float _e184 = form.x;
    bool _e188 = has(m_2.flags, 8u);
    s_1 = S6_Surface(_e167.xyz, _e170, _e171, clamp(_e173, 0.0, 1.0), clamp(_e178, 0.045, 1.0), _e182, _e184, m_2.inner, !(_e188));
    bool _e194 = has(m_2.flags, 8u);
    if (_e194) {
        vec3 _e197 = s_1.glow;
        vec3 _e199 = s_1.base;
        s_1.glow = (_e197 + _e199);
        s_1.base = vec3(0.0);
        s_1.inner.colour = vec4(0.0);
        s_1.inner.thin = vec4(0.0);
    }
    S6_Surface _e212 = s_1;
    return _e212;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 paint_of(uint word) {
    return (vec4(float((word & 255u)), float(((word >> 8u) & 255u)), float(((word >> 16u) & 255u)), float((word >> 24u))) / vec4(255.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(S6_Corner corner_of(S6_Thing thing_7, uint triangle_5, vec2 at_2) {
    S6_Corner c_2 = S6_Corner(vec3(0.0), vec2(0.0), vec4(0.0), vec4(0.0));
    int k_4 = 0;
    bool _e5 = has(thing_7.flags, 2u);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e114 = k_4;
            k_4 = (_e114 + 1);
        }
        loop_init_1 = false;
        int _e19 = k_4;
        if ((_e19 < 3)) {
        } else {
            break;
        }
        {
            int _e23 = k_4;
            int _e32 = k_4;
            float w_1 = ((_e32 == 0) ? ((1.0 - at_2.x) - at_2.y) : ((_e23 == 1) ? at_2.x : at_2.y));
            int _e36 = k_4;
            uint _e38 = corner_at(thing_7, triangle_5, uint(_e36));
            vec3 _e41 = c_2.n;
            float _e45 = load_number(thing_7.corners, (_e38 + 3u));
            float _e49 = load_number(thing_7.corners, (_e38 + 4u));
            float _e53 = load_number(thing_7.corners, (_e38 + 5u));
            c_2.n = (_e41 + (w_1 * vec3(_e45, _e49, _e53)));
            if (_e5) {
                vec4 _e59 = c_2.paint;
                uint _e63 = load_whole(thing_7.corners, (_e38 + 6u));
                vec4 _e64 = paint_of(_e63);
                c_2.paint = (_e59 + (w_1 * _e64));
            } else {
                vec2 _e69 = c_2.uv;
                float _e73 = load_number(thing_7.corners, (_e38 + 6u));
                float _e77 = load_number(thing_7.corners, (_e38 + 7u));
                c_2.uv = (_e69 + (w_1 * vec2(_e73, _e77)));
                vec4 _e83 = c_2.tangent;
                float _e87 = load_number(thing_7.corners, (_e38 + 8u));
                float _e91 = load_number(thing_7.corners, (_e38 + 9u));
                float _e95 = load_number(thing_7.corners, (_e38 + 10u));
                float _e99 = load_number(thing_7.corners, (_e38 + 11u));
                c_2.tangent = (_e83 + (w_1 * vec4(_e87, _e91, _e95, _e99)));
                vec4 _e105 = c_2.paint;
                uint _e109 = load_whole(thing_7.corners, (_e38 + 12u));
                vec4 _e110 = paint_of(_e109);
                c_2.paint = (_e105 + (w_1 * _e110));
            }
        }
    }
    vec3 _e117 = c_2.n;
    vec3 _e119 = c_2.n;
    if ((dot(_e117, _e119) < 1e-12)) {
        c_2.n = vec3(0.0, 1.0, 0.0);
    }
    vec4 _e129 = c_2.tangent;
    vec4 _e132 = c_2.tangent;
    if ((dot(_e129.xyz, _e132.xyz) < 1e-12)) {
        c_2.tangent = vec4(1.0, 0.0, 0.0, 1.0);
    }
    vec4 _e145 = c_2.tangent;
    float _e149 = c_2.tangent.w;
    c_2.tangent = vec4(_e145.xyz, ((_e149 < 0.0) ? -1.0 : 1.0));
    S6_Corner _e156 = c_2;
    return _e156;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 number(highp sampler2D light_map, int width, int i_5) {
    vec4 _e7 = texelFetch(light_map, ivec2((i_5 - width * (i_5 / width)), (i_5 / width)), 0);
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 axis(int i_6) {
    return vec3(((i_6 == 0) ? 1.0 : 0.0), ((i_6 == 1) ? 1.0 : 0.0), ((i_6 == 2) ? 1.0 : 0.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool inside_grid(vec3 cell, vec3 cells) {
    return ((((((cell.x >= 0.0) && (cell.y >= 0.0)) && (cell.z >= 0.0)) && (cell.x < cells.x)) && (cell.y < cells.y)) && (cell.z < cells.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(int cell_number(vec3 cell_1, vec3 cells_1) {
    return int((cell_1.x + (cells_1.x * (cell_1.y + (cells_1.y * cell_1.z)))));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool flag(float flags_2, int bit) {
    int _e3 = (int(flags_2) / bit);
    return ((_e3 - 2 * (_e3 / 2)) == 1);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 cube_side(vec3 v) {
    vec3 a_2 = abs(v);
    if (((a_2.x >= a_2.y) && (a_2.x >= a_2.z))) {
        return vec3(((v.x > 0.0) ? 0.0 : 1.0), (vec2(((v.x > 0.0) ? -(v.z) : v.z), v.y) / vec2(a_2.x)));
    }
    if ((a_2.y >= a_2.z)) {
        return vec3(((v.y > 0.0) ? 2.0 : 3.0), (vec2(v.x, ((v.y > 0.0) ? -(v.z) : v.z)) / vec2(a_2.y)));
    }
    return vec3(((v.z > 0.0) ? 4.0 : 5.0), (vec2(((v.z > 0.0) ? v.x : -(v.x)), v.y) / vec2(a_2.z)));
}

)"),
NEMI_COMPUTE_GLSL(R"(float probe_sees(vec4 plane, vec3 q_4, float distance_) {
    float square_1 = dot(plane.yzw, plane.yzw);
    float ratio = dot(plane.yzw, q_4);
    if (((ratio > 0.0) && ((ratio * ratio) > (((0.0001 * square_1) * distance_) * distance_)))) {
        return ((ratio <= (1.0 + (0.03 * sqrt(square_1)))) ? 1.0 : 0.0);
    }
    return (((distance_ - 0.03) <= plane.x) ? 1.0 : 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(float probe_shadow(highp sampler2D light_map_1, int width_1, int offset, vec3 q_5, float distance_1, bool moments) {
    float plain = 0.0;
    vec2 both = vec2(0.0);
    int i_7 = 0;
    vec3 _e6 = cube_side(q_5);
    vec2 texel_1 = ((((_e6.yz * 0.5) + vec2(0.5)) * 4.0) - vec2(0.5));
    vec2 f_2 = fract(texel_1);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e80 = i_7;
            i_7 = (_e80 + 1);
        }
        loop_init_2 = false;
        int _e27 = i_7;
        if ((_e27 < 4)) {
        } else {
            break;
        }
        {
            int _e29 = i_7;
            int _e33 = i_7;
            vec2 corner_1 = vec2(float((_e29 - 2 * (_e29 / 2))), float((_e33 / 2)));
            ivec2 p_5 = ivec2(ivec2(clamp((floor(texel_1) + corner_1), vec2(0.0), vec2(3.0))));
            vec2 w_2 = mix((vec2(1.0) - f_2), f_2, corner_1);
            vec4 _e64 = number(light_map_1, width_1, ((((offset + 4) + (int(_e6.x) * 16)) + (p_5.y * 4)) + p_5.x));
            if (moments) {
                vec2 _e65 = both;
                both = (_e65 + (_e64.xy * (w_2.x * w_2.y)));
            } else {
                float _e72 = plain;
                float _e76 = probe_sees(_e64, q_5, distance_1);
                plain = (_e72 + ((w_2.x * w_2.y) * _e76));
            }
        }
    }
    if (!(moments)) {
        float _e83 = plain;
        return _e83;
    }
    float _e85 = both.x;
    if ((distance_1 <= _e85)) {
        return 1.0;
    }
    float _e89 = both.y;
    float _e91 = both.x;
    float _e93 = both.x;
    float spread_1 = max((_e89 - (_e91 * _e93)), 0.0001);
    float _e99 = both.x;
    float more = (distance_1 - _e99);
    float part = (spread_1 / (spread_1 + (more * more)));
    return ((part * part) * part);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 three_dots(highp sampler2D light_map_2, int width_2, int i_8, vec4 n_5) {
    vec4 _e4 = number(light_map_2, width_2, i_8);
    vec4 _e8 = number(light_map_2, width_2, (i_8 + 1));
    vec4 _e12 = number(light_map_2, width_2, (i_8 + 2));
    return vec3(dot(_e4, n_5), dot(_e8, n_5), dot(_e12, n_5));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 cube_way(int side, vec2 c_3) {
    if ((side == 0)) {
        return vec3(1.0, c_3.y, -(c_3.x));
    }
    if ((side == 1)) {
        return vec3(-1.0, c_3.y, c_3.x);
    }
    if ((side == 2)) {
        return vec3(c_3.x, 1.0, -(c_3.y));
    }
    if ((side == 3)) {
        return vec3(c_3.x, -1.0, c_3.y);
    }
    if ((side == 4)) {
        return vec3(c_3.x, c_3.y, 1.0);
    }
    return vec3(-(c_3.x), c_3.y, -1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 cube_texel(int resolution, int side_1, ivec2 texel) {
    if (((((texel.x >= 0) && (texel.y >= 0)) && (texel.x < resolution)) && (texel.y < resolution))) {
        return ivec3(side_1, texel);
    }
    vec3 _e30 = cube_way(side_1, ((((vec2(vec2(texel)) + vec2(0.5)) * 2.0) / vec2(float(resolution))) - vec2(1.0)));
    vec3 _e31 = cube_side(_e30);
    return ivec3(int(_e31.x), min(max(ivec2(ivec2(floor((((_e31.yz * 0.5) + vec2(0.5)) * float(resolution))))), ivec2(0)), ivec2((resolution - 1))));
}

)"),
NEMI_COMPUTE_GLSL(R"(int cube_place(S2_Shadow s_2, ivec3 at_3) {
    return ((((s_2.offset + 1) + ((at_3.x * s_2.resolution) * s_2.resolution)) + (at_3.z * s_2.resolution)) + at_3.y);
}

)"),
NEMI_COMPUTE_GLSL(R"(float cube_lit(highp sampler2D light_map_3, int width_3, S2_Shadow s_3, ivec2 by_2) {
    float depth = 0.0;
    ivec3 _e8 = cube_texel(s_3.resolution, s_3.side, (s_3.texel + by_2));
    int _e9 = cube_place(s_3, _e8);
    vec4 _e10 = number(light_map_3, width_3, _e9);
    vec3 _e27 = cube_way(_e8.x, ((((vec2(vec2(_e8.yz)) + vec2(0.5)) * 2.0) / vec2(float(s_3.resolution))) - vec2(1.0)));
    vec3 ray_2 = normalize(_e27);
    float here = dot(_e10.yzw, s_3.way);
    float there_1 = dot(_e10.yzw, ray_2);
    depth = _e10.x;
    if ((((abs(dot(_e10.yzw, s_3.n)) > 0.8) && (abs(here) > 0.01)) && ((here * there_1) > 0.0))) {
        float _e50 = depth;
        depth = (_e50 * clamp((there_1 / here), 0.5, 2.0));
    }
    float _e59 = depth;
    return (((s_3.distance_ - s_3.bias) <= _e59) ? 1.0 : 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(float cube_smooth(highp sampler2D light_map_4, int width_4, S2_Shadow s_4, ivec2 by_3, vec2 f) {
    float _e5 = cube_lit(light_map_4, width_4, s_4, by_3);
    float _e10 = cube_lit(light_map_4, width_4, s_4, (by_3 + ivec2(1, 0)));
    float _e17 = cube_lit(light_map_4, width_4, s_4, (by_3 + ivec2(0, 1)));
    float _e22 = cube_lit(light_map_4, width_4, s_4, (by_3 + ivec2(1, 1)));
    return mix(mix(_e5, _e10, f.x), mix(_e17, _e22, f.x), f.y);
}

)"),
NEMI_COMPUTE_GLSL(R"(float spline(float x) {
    float a_3 = abs(x);
    if ((a_3 < 1.0)) {
        return ((0.6666667 - (a_3 * a_3)) + (((0.5 * a_3) * a_3) * a_3));
    }
    return ((a_3 < 2.0) ? ((((2.0 - a_3) * (2.0 - a_3)) * (2.0 - a_3)) / 6.0) : 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(float cube_shadow(highp sampler2D light_map_5, int width_5, int offset_1, vec3 from_1, vec3 n_6, float facing, int most_var) {
    int taps = 0;
    float lit_var = 0.0;
    int j = 0;
    int i_9 = 0;
    float spread = 1.0;
    vec2 before = vec2(0.0);
    int j_1 = -1;
    int i_10 = 0;
    vec2 sum_1 = vec2(0.0);
    int k_5 = 0;
    int j_2 = 0;
    int i_11 = 0;
    if ((offset_1 <= 0)) {
        return 1.0;
    }
    vec4 _e10 = number(light_map_5, width_5, offset_1);
    int resolution_1 = int(_e10.x);
    float texel_2 = ((2.0 * length(from_1)) / float(resolution_1));
    vec3 p_6 = (from_1 + (n_6 * (texel_2 * (0.5 + (1.5 * sqrt(max((1.0 - (facing * facing)), 0.0)))))));
    float distance_5 = length(p_6);
    vec3 way_19 = (p_6 / vec3(max(distance_5, 1e-6)));
    taps = most_var;
    if ((_e10.y < 0.0)) {
        int _e40 = taps;
        taps = min(_e40, 4);
    }
    vec3 _e43 = cube_side(way_19);
    vec2 t_2 = ((((_e43.yz * 0.5) + vec2(0.5)) * float(resolution_1)) - vec2(0.5));
    vec2 f_3 = (t_2 - floor(t_2));
    ivec2 base_2 = ivec2(ivec2(floor(t_2)));
    S2_Shadow s_19 = S2_Shadow(offset_1, int(_e43.x), base_2, resolution_1, way_19, n_6, distance_5, (abs(_e10.y) + ((texel_2 * 0.5) * (1.0 - facing))));
    int _e71 = taps;
    if ((_e71 <= 1)) {
        float _e76 = cube_smooth(light_map_5, width_5, s_19, ivec2(0), f_3);
        return _e76;
    }
    int _e79 = taps;
    if ((_e79 < 6)) {
        bool loop_init_3 = true;
        while(true) {
            if (!loop_init_3) {
                int _e134 = j;
                j = (_e134 + 1);
            }
            loop_init_3 = false;
            int _e85 = j;
            if ((_e85 < 4)) {
            } else {
                break;
            }
            {
                int _e88 = j;
                int _e96 = j;
                float y = ((_e96 == 0) ? (1.0 - f_3.y) : ((_e88 == 3) ? f_3.y : 1.0));
                i_9 = 0;
                bool loop_init_4 = true;
                while(true) {
                    if (!loop_init_4) {
                        int _e131 = i_9;
                        i_9 = (_e131 + 1);
                    }
                    loop_init_4 = false;
                    int _e103 = i_9;
                    if ((_e103 < 4)) {
                    } else {
                        break;
                    }
                    {
                        int _e106 = i_9;
                        int _e114 = i_9;
                        float x_2 = ((_e114 == 0) ? (1.0 - f_3.x) : ((_e106 == 3) ? f_3.x : 1.0));
                        float _e118 = lit_var;
                        int _e120 = i_9;
                        int _e123 = j;
                        float _e127 = cube_lit(light_map_5, width_5, s_19, ivec2((_e120 - 1), (_e123 - 1)));
                        lit_var = (_e118 + ((x_2 * y) * _e127));
                    }
                }
            }
        }
        float _e136 = lit_var;
        return (_e136 / 9.0);
    }
    float source = fract(_e10.x);
    if ((source > 0.0)) {
        bool loop_init_5 = true;
        while(true) {
            if (!loop_init_5) {
                int _e178 = j_1;
                j_1 = (_e178 + 1);
            }
            loop_init_5 = false;
            int _e151 = j_1;
            if ((_e151 < 3)) {
            } else {
                break;
            }
            {
                i_10 = -1;
                bool loop_init_6 = true;
                while(true) {
                    if (!loop_init_6) {
                        int _e175 = i_10;
                        i_10 = (_e175 + 1);
                    }
                    loop_init_6 = false;
                    int _e156 = i_10;
                    if ((_e156 < 3)) {
                    } else {
                        break;
                    }
                    {
                        int _e159 = i_10;
                        int _e160 = j_1;
                        ivec3 _e163 = cube_texel(resolution_1, s_19.side, (base_2 + ivec2(_e159, _e160)));
                        int _e164 = cube_place(s_19, _e163);
                        vec4 _e165 = number(light_map_5, width_5, _e164);
                        float d_1 = _e165.x;
                        if ((d_1 < (distance_5 - s_19.bias))) {
                            vec2 _e170 = before;
                            before = (_e170 + vec2(d_1, 1.0));
                        }
                    }
                }
            }
        }
        float _e181 = before.y;
        if ((_e181 > 0.0)) {
            float _e185 = before.x;
            float _e187 = before.y;
            float caster = (_e185 / _e187);
            spread = clamp((((source * (distance_5 - caster)) / max(caster, 0.001)) / max((texel_2 * 1.5), 1e-6)), 1.0, 2.0);
        }
    }
    bool loop_init_7 = true;
    while(true) {
        if (!loop_init_7) {
            int _e232 = k_5;
            k_5 = (_e232 + 1);
        }
        loop_init_7 = false;
        int _e208 = k_5;
        if ((_e208 < 6)) {
        } else {
            break;
        }
        {
            vec2 _e210 = sum_1;
            int _e211 = k_5;
            float _e219 = spline(((float((_e211 - 2)) - f_3.x) / 1.5));
            int _e220 = k_5;
            float _e228 = spline(((float((_e220 - 2)) - f_3.y) / 1.5));
            sum_1 = (_e210 + vec2(_e219, _e228));
        }
    }
    bool loop_init_8 = true;
    while(true) {
        if (!loop_init_8) {
            int _e310 = j_2;
            j_2 = (_e310 + 1);
        }
        loop_init_8 = false;
        int _e237 = j_2;
        if ((_e237 < 6)) {
        } else {
            break;
        }
        {
            int _e239 = j_2;
            float _e247 = spline(((float((_e239 - 2)) - f_3.y) / 1.5));
            i_11 = 0;
            bool loop_init_9 = true;
            while(true) {
                if (!loop_init_9) {
                    int _e307 = i_11;
                    i_11 = (_e307 + 1);
                }
                loop_init_9 = false;
                int _e251 = i_11;
                if ((_e251 < 6)) {
                } else {
                    break;
                }
                {
                    int _e253 = i_11;
                    float _e261 = spline(((float((_e253 - 2)) - f_3.x) / 1.5));
                    if (((_e247 > 0.0) && (_e261 > 0.0))) {
                        float _e267 = spread;
                        if ((_e267 <= 1.0)) {
                            float _e270 = lit_var;
                            int _e272 = i_11;
                            int _e275 = j_2;
                            float _e279 = cube_lit(light_map_5, width_5, s_19, ivec2((_e272 - 2), (_e275 - 2)));
                            lit_var = (_e270 + ((_e261 * _e247) * _e279));
                        } else {
                            int _e282 = i_11;
                            int _e286 = j_2;
                            float _e292 = spread;
                            vec2 q_9 = (t_2 + ((vec2(float((_e282 - 2)), float((_e286 - 2))) - f_3) * _e292));
                            float _e295 = lit_var;
                            float _e303 = cube_smooth(light_map_5, width_5, s_19, (ivec2(ivec2(floor(q_9))) - base_2), (q_9 - floor(q_9)));
                            lit_var = (_e295 + ((_e261 * _e247) * _e303));
                        }
                    }
                }
            }
        }
    }
    float _e312 = lit_var;
    float _e314 = sum_1.x;
    float _e316 = sum_1.y;
    return (_e312 / max((_e314 * _e316), 1e-6));
}

)"),
NEMI_COMPUTE_GLSL(R"(float sheet_of(S4_Inner inner, float metallic) {
    return (clamp((inner.thin.x / 255.0), 0.0, 1.0) * (1.0 - metallic));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_any(S4_Inner inner_1) {
    return ((inner_1.colour.w > 0.0) || (inner_1.thin.x > 0.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool model_inner_flag(S4_Inner inner_2, int bit_1) {
    int _e5 = (int(inner_2.map.w) / bit_1);
    return ((_e5 - 2 * (_e5 / 2)) == 1);
}

)"),
NEMI_COMPUTE_GLSL(R"(float around_edge(S4_Inner inner_3) {
    return clamp(inner_3.tint.w, 0.0, 1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(float from_behind(S4_Inner inner_4, vec3 n_7, vec3 way_2) {
    float _e7 = around_edge(inner_4);
    return pow(max(dot(-(n_7), way_2), 0.0), ((inner_4.thin.y > 0.0) ? inner_4.thin.y : mix(8.0, 2.0, _e7)));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 through(S4_Inner inner_5, vec3 way_3, vec3 eye_2, float facing_1) {
    vec3 left = vec3(0.0);
    left = inner_5.tint.xyz;
    float g = inner_5.thin.z;
    if ((g != 0.0)) {
        float k_7 = ((1.0 + (g * g)) - ((2.0 * g) * dot(-(way_3), eye_2)));
        vec3 _e20 = left;
        left = (_e20 * min(((1.0 - (g * g)) / (k_7 * sqrt(k_7))), 16.0));
    }
    if ((inner_5.thin.w > 1.0001)) {
        float edge_1 = ((inner_5.thin.w - 1.0) / (inner_5.thin.w + 1.0));
        float straight = (edge_1 * edge_1);
        vec3 _e44 = left;
        left = (_e44 * (1.0 - (straight + ((1.0 - straight) * pow((1.0 - clamp(facing_1, 0.0, 1.0)), 5.0)))));
    }
    vec3 _e59 = left;
    return _e59;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 from_lamp(S4_Inner inner_6, vec3 n_8, vec3 way_4, vec3 eye_3, float sheet, float depth_1, vec3 tint) {
    vec3 sum_2 = vec3(0.0);
    float behind_2 = max(-(dot(n_8, way_4)), 0.0);
    if ((behind_2 <= 0.0)) {
        return vec3(0.0);
    }
    sum_2 = vec3((sheet * behind_2));
    if ((inner_6.colour.w > 0.0)) {
        vec3 passes_var = ((inner_6.depth.w > 0.0) ? exp(((-(inner_6.depth.xyz) * depth_1) / vec3(max(inner_6.depth.w, 1e-6)))) : vec3(1.0));
        vec3 _e40 = sum_2;
        float _e41 = from_behind(inner_6, n_8, way_4);
        sum_2 = (_e40 + ((tint * ((_e41 * inner_6.map.x) * inner_6.colour.w)) * passes_var));
    }
    vec3 _e51 = sum_2;
    vec3 _e55 = through(inner_6, way_4, eye_3, max(dot(n_8, eye_3), 0.0001));
    return (_e51 * _e55);
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 probe_boxes_axis(int i_12) {
    return ivec3(((i_12 == 0) ? 1 : 0), ((i_12 == 1) ? 1 : 0), ((i_12 == 2) ? 1 : 0));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 probe_light(highp sampler2D probes, int first_1, vec4 n_9) {
    int row_3 = (first_1 / 128);
    int x_3 = ((first_1 - 128 * (first_1 / 128)) * 3);
    vec4 _e11 = texelFetch(probes, ivec2(x_3, row_3), 0);
    vec4 _e17 = texelFetch(probes, ivec2((x_3 + 1), row_3), 0);
    vec4 _e23 = texelFetch(probes, ivec2((x_3 + 2), row_3), 0);
    return max(vec3(dot(_e11, n_9), dot(_e17, n_9), dot(_e23, n_9)), vec3(0.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 luma_point(vec4 place_3, vec4 way_5, uint kind, vec3 from_2) {
    if ((kind != 3u)) {
        return place_3.xyz;
    }
    return (place_3.xyz + (way_5.xyz * clamp(dot((from_2 - place_3.xyz), way_5.xyz), -(way_5.w), way_5.w)));
}

)"),
NEMI_COMPUTE_GLSL(R"(float luma_size(vec4 settings, uint kind_1) {
    return ((kind_1 >= 2u) ? settings.w : 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 luma_arriving(vec4 place_4, vec4 colour, vec4 way_6, vec4 settings_1, uint kind_2, vec3 at_4, vec3 normal) {
    float angular = 1.0;
    vec3 _e7 = luma_point(place_4, way_6, kind_2, at_4);
    vec3 to = (_e7 - at_4);
    float square_2 = dot(to, to);
    float reach = place_4.w;
    if ((((square_2 <= 0.0001) || (square_2 >= (reach * reach))) || (colour.w <= 0.0))) {
        return vec3(0.0);
    }
    vec3 l_2 = (to / vec3(sqrt(square_2)));
    float _e25 = luma_size(settings_1, kind_2);
    float d2_ = max(square_2, (_e25 * _e25));
    float facing_3 = max(0.0, dot(normal, l_2));
    if ((facing_3 == 0.0)) {
        return vec3(0.0);
    }
    if ((kind_2 == 1u)) {
        float cone = dot(way_6.xyz, -(l_2));
        if ((cone <= way_6.w)) {
            return vec3(0.0);
        }
        if ((settings_1.x > way_6.w)) {
            angular = clamp(((cone - way_6.w) / (settings_1.x - way_6.w)), 0.0, 1.0);
        }
    }
    float left_3 = (1.0 - (d2_ / (reach * reach)));
    float _e65 = angular;
    return (colour.xyz * (((colour.w * facing_3) * _e65) * ((left_3 * left_3) / (1.0 + d2_))));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 luma_reflected(vec4 place_5, vec4 colour_1, vec4 way_7, vec4 settings_2, uint kind_3, vec3 at_5, vec3 normal_1, vec3 eye_4, vec3 base_1, float metallic_1, float rough_1) {
    vec3 _e11 = luma_arriving(place_5, colour_1, way_7, settings_2, kind_3, at_5, normal_1);
    if ((((_e11.x <= 0.0) && (_e11.y <= 0.0)) && (_e11.z <= 0.0))) {
        return vec3(0.0);
    }
    vec3 _e25 = luma_point(place_5, way_7, kind_3, at_5);
    vec3 to_1 = (_e25 - at_5);
    float square_3 = dot(to_1, to_1);
    if ((square_3 <= 0.0001)) {
        return vec3(0.0);
    }
    vec3 l_3 = (to_1 / vec3(sqrt(square_3)));
    float ndl = max(dot(normal_1, l_3), 0.0);
    float ndv = max(dot(normal_1, eye_4), 0.0);
    if (((ndl <= 1e-5) || (ndv <= 1e-5))) {
        return vec3(0.0);
    }
    vec3 middle = (eye_4 + l_3);
    float middle_square = dot(middle, middle);
    if ((middle_square <= 1e-8)) {
        return vec3(0.0);
    }
    vec3 h = (middle / vec3(sqrt(middle_square)));
    float ndh = max(dot(normal_1, h), 0.0);
    float vdh = max(dot(eye_4, h), 0.0);
    float narrow = max(0.045, rough_1);
    float _e65 = luma_size(settings_2, kind_3);
    float alpha_2 = clamp((narrow + ((_e65 / sqrt(square_3)) * 0.5)), 0.045, 1.0);
    float energy = ((narrow * narrow) / (alpha_2 * alpha_2));
    float a2_ = (((alpha_2 * alpha_2) * alpha_2) * alpha_2);
    float d_2 = (((ndh * ndh) * (a2_ - 1.0)) + 1.0);
    float k_8 = (((alpha_2 + 1.0) * (alpha_2 + 1.0)) * 0.125);
    float shadowing = ((ndl / ((ndl * (1.0 - k_8)) + k_8)) * (ndv / ((ndv * (1.0 - k_8)) + k_8)));
    vec3 f0_ = mix(vec3(0.04), base_1, metallic_1);
    vec3 f_4 = (f0_ + ((vec3(1.0) - f0_) * pow(max((1.0 - vdh), 0.0), 5.0)));
    vec3 diffuse = (((base_1 * (1.0 - metallic_1)) * (vec3(1.0) - f_4)) * 0.31830987);
    return (_e11 * (diffuse + (f_4 * ((((energy * a2_) / ((3.1415927 * d_2) * d_2)) * shadowing) / max(((4.0 * ndl) * ndv), 1e-5)))));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 band(highp sampler2D sky, vec4 how, vec3 way_8, float number_var) {
    float u = fract((((atan(way_8.z, way_8.x) / 6.2831855) + 0.5) + (how.x / 6.2831855)));
    float v_4 = (acos(clamp(way_8.y, -1.0, 1.0)) / 3.1415927);
    vec4 _e44 = textureLod(sky, vec2(vec2(((1.0 + (u * 128.0)) / 130.0), ((((number_var * 66.0) + 1.0) + (v_4 * 64.0)) / float(ivec2(uvec2(textureSize(sky, 0).xy)).y)))), 0.0);
    return (_e44.xyz * how.y);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 sky_how(View view_1) {
    return vec4(view_1.below.w, view_1.above.w, 0.0, 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 sky_light(View view_2, highp sampler2D sky_1, vec3 way_9, float rough_2) {
    float band_var = (clamp(rough_2, 0.0, 1.0) * 3.0);
    float low_3 = floor(band_var);
    vec4 _e11 = sky_how(view_2);
    vec3 _e12 = band(sky_1, _e11, way_9, low_3);
    vec4 _e13 = sky_how(view_2);
    vec3 _e18 = band(sky_1, _e13, way_9, min((low_3 + 1.0), 3.0));
    return (mix(_e12, _e18, fract(band_var)) * view_2.sun.w);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 thrown_back(highp sampler2D sky_2, float facing_2, float rough_3, vec2 other) {
    ivec2 all_2 = ivec2(uvec2(textureSize(sky_2, 0).xy));
    vec4 _e27 = textureLod(sky_2, vec2(vec2(((1.0 + (clamp(facing_2, 0.0, 1.0) * 128.0)) / 130.0), ((331.0 + (clamp(rough_3, 0.0, 1.0) * 128.0)) / 460.0))), 0.0);
    vec2 found = _e27.xy;
    return (((all_2.x == 130) && (all_2.y == 460)) ? found : other);
}

)"),
NEMI_COMPUTE_GLSL(R"(float share_of(vec3 place_6, vec3 low, vec3 high, float edge) {
    float off = length(max(max((low - place_6), (place_6 - high)), vec3(0.0)));
    if ((off <= 0.0)) {
        return 1.0;
    }
    if ((edge <= 0.0)) {
        return 0.0;
    }
    return clamp((1.0 - (off / edge)), 0.0, 1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(float not_zero(float x_1) {
    return ((abs(x_1) < 1e-6) ? ((x_1 < 0.0) ? -1e-6 : 1e-6) : x_1);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 room_probes_band(vec4 head, highp sampler2D pictures, vec3 way_10, float number_var_1, float picture_var) {
    vec2 at_9 = vec2(fract(((atan(way_10.z, way_10.x) / 6.2831855) + 0.5)), (acos(clamp(way_10.y, -1.0, 1.0)) / 3.1415927));
    float line = floor(((picture_var + 0.5) / head.y));
    vec2 texel_3 = vec2(((((picture_var - (line * head.y)) * 130.0) + 1.0) + (at_9.x * 128.0)), ((((line * 264.0) + (number_var_1 * 66.0)) + 1.0) + (at_9.y * 64.0)));
    vec4 _e53 = textureLod(pictures, vec2((texel_3 * head.zw)), 0.0);
    return _e53.xyz;
}

)"),
NEMI_COMPUTE_GLSL(R"(S7_Room with_room(S7_Room before_1, vec4 head_1, vec4 low_1, vec4 high_1, vec4 taken, highp sampler2D pictures_1, vec3 place_7, vec3 ray, float rough_4) {
    float _e13 = share_of(place_7, low_1.xyz, high_1.xyz, high_1.w);
    float w_3 = (_e13 * (1.0 - before_1.share));
    if ((w_3 <= 0.0)) {
        return before_1;
    }
    float at_10 = (clamp(rough_4, 0.0, 1.0) * 3.0);
    float fine_1 = floor(at_10);
    vec3 low_14_ = low_1.xyz;
    vec3 high_15_ = high_1.xyz;
    vec3 taken_16_ = taken.xyz;
    float _e30 = not_zero(ray.x);
    float _e32 = not_zero(ray.y);
    float _e34 = not_zero(ray.z);
    vec3 r_18_ = vec3(_e30, _e32, _e34);
    vec3 far_19_ = max(((high_15_ - place_7) / r_18_), ((low_14_ - place_7) / r_18_));
    vec3 to_20_ = ((place_7 + (ray * max(min(min(far_19_.x, far_19_.y), far_19_.z), 0.0))) - taken_16_);
    float long_21_ = length(to_20_);
    vec3 way_22_ = ((long_21_ > 1e-5) ? (to_20_ / vec3(max(long_21_, 1e-5))) : ray);
    float a_23_ = clamp(rough_4, 0.0, 1.0);
    vec3 mixed_24_ = (way_22_ + ((ray - way_22_) * (a_23_ * a_23_)));
    float size_25_ = length(mixed_24_);
    vec3 way_20 = ((size_25_ > 1e-6) ? (mixed_24_ / vec3(max(size_25_, 1e-6))) : ray);
    vec3 _e75 = room_probes_band(head_1, pictures_1, way_20, fine_1, taken.w);
    vec3 _e81 = room_probes_band(head_1, pictures_1, way_20, min((fine_1 + 1.0), 3.0), taken.w);
    vec3 light_2 = mix(_e75, _e81, (at_10 - fine_1));
    return S7_Room((before_1.light + (light_2 * (low_1.w * w_3))), (before_1.share + w_3));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 from_sun_and_around(S4_Inner inner_7, float metallic_2, vec3 n_10, vec3 eye_5, vec3 way_11, vec3 sun, float lit_var_1, float lit_behind, vec3 around, vec3 around_behind, float open) {
    vec3 sum_3 = vec3(0.0);
    bool local_1 = false;
    float _e11 = sheet_of(inner_7, metallic_2);
    float facing_29_ = max(dot(n_10, way_11), 0.0);
    vec3 _e18 = through(inner_7, way_11, eye_5, max(dot(n_10, eye_5), 0.0001));
    sum_3 = (sun * (_e11 * (((max(-(dot(n_10, way_11)), 0.0) * lit_behind) * _e18) - vec3((facing_29_ * lit_var_1)))));
    if ((inner_7.colour.w > 0.0)) {
        vec3 passes_32_ = ((inner_7.depth.w > 0.0) ? exp((-(inner_7.depth.xyz) * 0.5)) : vec3(1.0));
        float _e48 = from_behind(inner_7, n_10, way_11);
        float behind_31_ = (_e48 * lit_behind);
        float _e50 = around_edge(inner_7);
        float wide_35_ = max(((dot(n_10, way_11) + _e50) / (1.0 + _e50)), 0.0);
        vec3 _e58 = sum_3;
        bool _e78 = model_inner_flag(inner_7, 4);
        sum_3 = (_e58 + (((inner_7.colour.xyz * sun) * ((vec3((max((wide_35_ - facing_29_), 0.0) * lit_var_1)) + (((behind_31_ * inner_7.map.x) * passes_32_) * _e18)) * inner_7.colour.w)) * (_e78 ? open : 1.0)));
    }
    if ((_e11 > 0.0)) {
        bool _e88 = model_inner_flag(inner_7, 2);
        local_1 = _e88;
    } else {
        local_1 = false;
    }
    bool _e90 = local_1;
    if (_e90) {
        vec3 _e91 = sum_3;
        sum_3 = (_e91 + ((_e11 * ((around_behind * _e18) - around)) * open));
    }
    vec3 _e97 = sum_3;
    return _e97;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 fogged(vec3 colour_2, vec3 fog, float density, float distance_2) {
    return mix(colour_2, fog, (1.0 - exp((-(distance_2) * density))));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 colour_of(uint number_var_2) {
    uint v_1 = 0u;
    v_1 = ((number_var_2 * 747796405u) + 2891336453u);
    uint _e6 = v_1;
    uint _e7 = v_1;
    uint _e14 = v_1;
    v_1 = (((_e6 >> uint(((_e7 >> 28u) + 4u))) ^ _e14) * 277803737u);
    uint _e18 = v_1;
    uint _e21 = v_1;
    v_1 = ((_e18 >> 22u) ^ _e21);
    uint _e23 = v_1;
    uint _e27 = v_1;
    uint _e33 = v_1;
    return (((vec3(float((_e23 & 255u)), float(((_e27 >> 8u) & 255u)), float(((_e33 >> 16u) & 255u))) / vec3(255.0)) * 0.75) + vec3(0.2));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool can_read_buf0_(uvec2 most_var_1, uint row, uint triangle_6) {
    bool local_2 = false;
    bool local_3 = false;
    if ((row >= most_var_1.x)) {
        return false;
    }
    S6_Thing thing_8 = b_things[row];
    if ((thing_8.material < most_var_1.y)) {
        bool _e15 = is_nothing(thing_8.corners);
        local_2 = !(_e15);
    } else {
        local_2 = false;
    }
    bool _e18 = local_2;
    if (_e18) {
        bool _e22 = is_nothing(thing_8.indices);
        local_3 = !(_e22);
    } else {
        local_3 = false;
    }
    bool _e25 = local_3;
    return ((_e25 && (thing_8.stride >= 28u)) && (triangle_6 < (thing_8.count / 3u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S6_Hit trace_buf1_(uvec2 most_var_2, vec3 from_3, vec3 way_12, float far_1, uint classes_1, bool any_) {
    uint flags_3 = 0u;
    uint q_6 = 0u;
    bool local_4 = false;
    bool local_5 = false;
    S6_Hit hit_1 = S6_Hit(false, 0.0, 0u, 0u, vec2(0.0), false);
    if (any_) {
        flags_3 = 4u;
    }
    uint _e13 = flags_3;
    uint _e14 = ray_begin(from_3, way_12, 0.0, far_1, _e13, classes_1);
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
                bool _e27 = can_read_buf0_(most_var_2, _e19.instance_custom_index, _e19.primitive_index);
                local_4 = _e27;
            } else {
                local_4 = false;
            }
            bool _e29 = local_4;
            if (_e29) {
                S6_Thing thing_9 = b_things[_e19.instance_custom_index];
                S6_Material _e37 = b_materials[thing_9.material];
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
        bool _e52 = can_read_buf0_(most_var_2, _e44.instance_custom_index, _e44.primitive_index);
        local_5 = _e52;
    } else {
        local_5 = false;
    }
    bool _e54 = local_5;
    hit_1 = S6_Hit(_e54, _e44.t, _e44.instance_custom_index, _e44.primitive_index, _e44.barycentrics, true);
    bool _e63 = hit_1.found;
    if ((_e63 && !(any_))) {
        uint _e69 = hit_1.thing;
        S6_Thing _e71 = b_things[_e69];
        uint _e73 = hit_1.triangle;
        bool _e74 = is_front(_e71, _e73, way_12);
        hit_1.front = _e74;
    }
    S6_Hit _e75 = hit_1;
    return _e75;
}

)"),
NEMI_COMPUTE_GLSL(R"(float sun_passes_buf2_(View view_3, vec3 place_8, vec3 way_13) {
    uvec2 _e6 = most(view_3);
    S6_Hit _e10 = trace_buf1_(_e6, place_8, way_13, 10000.0, 5u, true);
    if (_e10.found) {
        return 0.0;
    }
    return 1.0;
}

)"),
NEMI_COMPUTE_GLSL(R"(S7_Room seen_in_buf3_(int first_2, highp sampler2D pictures_2, vec3 place_9, vec3 ray_1, float rough_5) {
    S7_Room room = S7_Room(vec3(0.0), 0.0);
    int i_13 = 0;
    float _e14 = b_around[first_2].x;
    int i_end36_ = min(int((_e14 + 0.5)), 8);
    bool loop_init_10 = true;
    while(true) {
        if (!loop_init_10) {
            int _e53 = i_13;
            i_13 = (_e53 + 1);
        }
        loop_init_10 = false;
        int _e22 = i_13;
        if ((_e22 < i_end36_)) {
        } else {
            break;
        }
        {
            float _e25 = room.share;
            if ((_e25 >= 1.0)) {
                break;
            }
            int _e30 = i_13;
            int at_11 = ((first_2 + 1) + (_e30 * 3));
            S7_Room _e34 = room;
            vec4 _e37 = b_around[first_2];
            vec4 _e40 = b_around[at_11];
            vec4 _e45 = b_around[(at_11 + 1)];
            vec4 _e50 = b_around[(at_11 + 2)];
            S7_Room _e51 = with_room(_e34, _e37, _e40, _e45, _e50, pictures_2, place_9, ray_1, rough_5);
            room = _e51;
        }
    }
    float _e56 = room.share;
    if ((_e56 > 0.0)) {
        vec3 _e61 = room.light;
        float _e63 = room.share;
        room.light = (_e61 / vec3(_e63));
    }
    S7_Room _e66 = room;
    return _e66;
}

)"),
NEMI_COMPUTE_GLSL(R"(float passes_buf4_(View view_4, vec3 place_10, vec3 way_14, float distance_3) {
    if ((view_4.way.w < 0.5)) {
        return 1.0;
    }
    uvec2 _e12 = most(view_4);
    S6_Hit _e22 = trace_buf1_(_e12, (place_10 + (way_14 * 0.02)), way_14, max((distance_3 - 0.05), 0.0), 5u, true);
    if (_e22.found) {
        return 0.0;
    }
    return 1.0;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint luma_word_buf5_(uint i_14) {
    float _e12 = b_around[(34 + int((i_14 / 4u)))][int((i_14 - 4u * (i_14 / 4u)))];
    return floatBitsToUint(_e12);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 luma_lights_buf6_(View view_5, S6_Surface surface, vec3 place_11, vec3 eye_6) {
    uint first_3 = 0u;
    uint count = 0u;
    bool all_ = true;
    vec3 sum_4 = vec3(0.0);
    int j_3 = 0;
    uint i_15 = 0u;
    vec3 c_4 = vec3(0.0);
    uint lights = uint((view_5.luma.y + 0.5));
    if ((lights == 0u)) {
        return vec3(0.0);
    }
    uint head_2 = (lights * 5u);
    uint cells_2 = uint((view_5.luma_cells.w + 0.5));
    ivec3 size = ivec3(ivec3((view_5.luma_cells.xyz + vec3(0.5))));
    ivec3 cell_2 = ivec3(ivec3(floor(((place_11 - view_5.luma_from.xyz) / view_5.luma_cell.xyz))));
    count = lights;
    if (((((((cell_2.x < 0) || (cell_2.y < 0)) || (cell_2.z < 0)) || (cell_2.x >= size.x)) || (cell_2.y >= size.y)) || (cell_2.z >= size.z))) {
        if ((view_5.luma_cell.w > 0.5)) {
            return vec3(0.0);
        }
    } else {
        uint c_9 = uint((cell_2.x + (size.x * (cell_2.y + (size.y * cell_2.z)))));
        if ((c_9 >= cells_2)) {
            return vec3(0.0);
        }
        uint _e91 = luma_word_buf5_((((head_2 + c_9) * 4u) + 3u));
        all_ = ((_e91 & 1u) != 0u);
        bool _e96 = all_;
        if (!(_e96)) {
            uint _e101 = luma_word_buf5_(((head_2 + c_9) * 4u));
            first_3 = _e101;
            uint _e107 = luma_word_buf5_((((head_2 + c_9) * 4u) + 1u));
            count = min(_e107, lights);
        }
    }
    uint _e112 = count;
    int j_end37_ = int(_e112);
    bool loop_init_11 = true;
    while(true) {
        if (!loop_init_11) {
            int _e203 = j_3;
            j_3 = (_e203 + 1);
        }
        loop_init_11 = false;
        int _e116 = j_3;
        if ((_e116 < j_end37_)) {
        } else {
            break;
        }
        {
            int _e118 = j_3;
            i_15 = uint(_e118);
            bool _e121 = all_;
            if (!(_e121)) {
                uint _e126 = first_3;
                int _e128 = j_3;
                uint _e131 = luma_word_buf5_(((((head_2 + cells_2) * 4u) + _e126) + uint(_e128)));
                i_15 = _e131;
            }
            uint _e132 = i_15;
            if ((_e132 >= lights)) {
                continue;
            }
            uint _e134 = i_15;
            int row_4 = (34 + (int(_e134) * 5));
            vec4 at_12 = b_around[row_4];
            vec4 way_21 = b_around[(row_4 + 2)];
            vec4 settings_3 = b_around[(row_4 + 3)];
            float _e158 = b_around[(row_4 + 4)].z;
            uint kind_4 = floatBitsToUint(_e158);
            vec4 _e164 = b_around[(row_4 + 1)];
            vec3 _e169 = luma_reflected(at_12, _e164, way_21, settings_3, kind_4, place_11, surface.n, eye_6, surface.base, surface.metallic, surface.rough);
            c_4 = _e169;
            float _e172 = c_4.x;
            float _e174 = c_4.y;
            float _e176 = c_4.z;
            if (!((max(_e172, max(_e174, _e176)) > 0.0))) {
                continue;
            }
            if ((settings_3.z > 0.5)) {
                vec3 _e185 = luma_point(at_12, way_21, kind_4, place_11);
                vec3 to_2 = (_e185 - place_11);
                float d_3 = length(to_2);
                if ((d_3 > 0.05)) {
                    vec3 _e190 = c_4;
                    float _e197 = passes_buf4_(view_5, (place_11 + (surface.n * 0.02)), (to_2 / vec3(d_3)), d_3);
                    c_4 = (_e190 * _e197);
                }
            }
            vec3 _e199 = sum_4;
            vec3 _e200 = c_4;
            sum_4 = (_e199 + _e200);
        }
    }
    vec3 _e205 = sum_4;
    return _e205;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 box_light_buf7_(highp sampler2D probes_1, int box, vec3 place_12, vec3 n_11) {
    int last = 0;
    vec3 sum_5 = vec3(0.0);
    int i_16 = 0;
    ivec3 by_4 = ivec3(0);
    float w = 0.0;
    vec4 corner_2 = b_around[(box * 3)];
    vec4 all_3 = b_around[((box * 3) + 1)];
    vec4 turned_var = b_around[((box * 3) + 2)];
    vec3 at_13 = (((place_12 - corner_2.xyz) * corner_2.w) - vec3(0.5));
    float low_4 = min(min(at_13.x, at_13.y), at_13.z);
    vec3 left_4 = ((all_3.xyz - vec3(0.5)) - at_13);
    float high_3 = min(min(left_4.x, left_4.y), left_4.z);
    if (((low_4 < -0.5) || (high_3 < 0.0))) {
        return vec4(0.0);
    }
    float edge_2 = min((low_4 + 0.5), high_3);
    vec3 inside_2 = clamp(at_13, vec3(0.0), (all_3.xyz - vec3(1.0)));
    ivec3 base_3 = ivec3(ivec3(floor(inside_2)));
    vec3 f_5 = fract(inside_2);
    int first_4 = ((f_5.x >= f_5.y) ? ((f_5.x >= f_5.z) ? 0 : 2) : ((f_5.y >= f_5.z) ? 1 : 2));
    last = ((f_5.x <= f_5.y) ? ((f_5.x <= f_5.z) ? 0 : 2) : ((f_5.y <= f_5.z) ? 1 : 2));
    int _e99 = last;
    if ((first_4 == _e99)) {
        int _e102 = (first_4 + 2);
        last = (_e102 - 3 * (_e102 / 3));
    }
    ivec3 _e105 = probe_boxes_axis(first_4);
    int _e106 = last;
    ivec3 _e107 = probe_boxes_axis(_e106);
    ivec3 two = ((ivec3(1) - _e105) - _e107);
    vec3 parts_1 = vec3(dot(f_5, vec3(vec3(_e105))), dot(f_5, vec3(vec3(two))), dot(f_5, vec3(vec3(_e107))));
    ivec3 count_2 = ivec3(ivec3(all_3.xyz));
    bool loop_init_12 = true;
    while(true) {
        if (!loop_init_12) {
            int _e204 = i_16;
            i_16 = (_e204 + 1);
        }
        loop_init_12 = false;
        int _e131 = i_16;
        if ((_e131 < 4)) {
        } else {
            break;
        }
        {
            by_4 = ivec3(0);
            w = (1.0 - parts_1.x);
            int _e140 = i_16;
            if ((_e140 == 1)) {
                by_4 = _e105;
                w = (parts_1.x - parts_1.y);
            }
            int _e146 = i_16;
            if ((_e146 == 2)) {
                by_4 = (_e105 + two);
                w = (parts_1.y - parts_1.z);
            }
            int _e153 = i_16;
            if ((_e153 == 3)) {
                by_4 = ivec3(1);
                w = parts_1.z;
            }
            float _e159 = w;
            if ((_e159 <= 0.0)) {
                continue;
            }
            ivec3 _e162 = by_4;
            ivec3 c_10 = (min(max((base_3 + _e162), ivec3(0)), (count_2 - ivec3(1))) + ivec3(ivec3(turned_var.xyz)));
            int _e174 = c_10.x;
            int _e175 = count_2.x;
            int _e177 = c_10.y;
            int _e178 = count_2.y;
            int _e180 = c_10.z;
            int _e181 = count_2.z;
            ivec3 slot = ivec3((_e174 - _e175 * (_e174 / _e175)), (_e177 - _e178 * (_e177 / _e178)), (_e180 - _e181 * (_e180 / _e181)));
            vec3 _e184 = sum_5;
            float _e185 = w;
            vec3 _e200 = probe_light(probes_1, ((int(all_3.w) + slot.x) + (count_2.x * (slot.y + (count_2.y * slot.z)))), vec4(1.0, n_11));
            sum_5 = (_e184 + (_e185 * _e200));
        }
    }
    vec3 _e206 = sum_5;
    return vec4(_e206, clamp((edge_2 * 2.0), 0.0, 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 boxes_light_buf8_(highp sampler2D probes_2, vec3 place_13, vec3 n_12) {
    vec3 sum_6 = vec3(0.0);
    float rest = 1.0;
    int box_1 = 0;
    float _e11 = b_around[2].w;
    int box_end39_ = min(max(int(_e11), 1), 3);
    bool loop_init_13 = true;
    while(true) {
        if (!loop_init_13) {
            int _e38 = box_1;
            box_1 = (_e38 + 1);
        }
        loop_init_13 = false;
        int _e18 = box_1;
        if ((_e18 < box_end39_)) {
        } else {
            break;
        }
        {
            float _e20 = rest;
            if ((_e20 <= 0.0)) {
                break;
            }
            int _e23 = box_1;
            vec4 _e24 = box_light_buf7_(probes_2, _e23, place_13, n_12);
            vec3 _e25 = sum_6;
            float _e26 = rest;
            sum_6 = (_e25 + ((_e26 * _e24.w) * _e24.xyz));
            float _e32 = rest;
            rest = (_e32 * (1.0 - _e24.w));
        }
    }
    vec3 _e40 = sum_6;
    return _e40;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Near near_lamp_buf9_(int i_17, vec3 place_14) {
    float fade = 0.0;
    vec4 _e6 = b_lamps[(5 + i_17)];
    vec3 to_3 = (_e6.xyz - place_14);
    float square_4 = dot(to_3, to_3);
    float radius = b_lamps[(5 + i_17)].w;
    float left_5 = clamp((1.0 - (square_4 / (radius * radius))), 0.0, 1.0);
    fade = (left_5 * left_5);
    vec3 way_22 = (to_3 * (1.0 / sqrt(max(square_4, 1e-6))));
    vec4 spot = b_lamps[(26 + i_17)];
    if ((spot.w > -1.5)) {
        float _e45 = b_lamps[(13 + i_17)].w;
        float cone_1 = smoothstep(spot.w, _e45, dot(-(way_22), spot.xyz));
        float _e50 = fade;
        fade = ((_e50 * cone_1) * cone_1);
    }
    float _e53 = fade;
    return S2_Near(way_22, _e53, sqrt(square_4));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_GridLamp grid_lamp_buf10_(highp sampler2D light_map_6, int width_6, int at_6, vec3 place_15, vec3 n_13, bool inside, int taps_1) {
    S2_GridLamp lamp = S2_GridLamp(vec3(0.0), vec3(0.0), 0.0, 0.0);
    float emits = 1.0;
    lamp = S2_GridLamp(vec3(0.0), n_13, 0.0, 1.0);
    vec4 _e13 = number(light_map_6, width_6, at_6);
    vec3 delta = (_e13.xyz - place_15);
    float square_5 = dot(delta, delta);
    if ((square_5 >= (_e13.w * _e13.w))) {
        S2_GridLamp _e21 = lamp;
        return _e21;
    }
    vec3 way_23 = (delta * (1.0 / sqrt(max(square_5, 1e-6))));
    float facing_4 = dot(n_13, way_23);
    if ((!(inside) && (facing_4 <= 0.0))) {
        S2_GridLamp _e33 = lamp;
        return _e33;
    }
    float fade_1 = (1.0 - (square_5 / (_e13.w * _e13.w)));
    vec4 _e42 = number(light_map_6, width_6, (at_6 + 1));
    if ((_e42.w > 0.0)) {
        vec4 _e50 = number(light_map_6, width_6, int(_e42.w));
        if ((_e50.z > 0.5)) {
            lamp.shines = 0.0;
            vec4 _e58 = number(light_map_6, width_6, int(_e50.w));
            emits = max(dot(_e58.xyz, -(way_23)), 0.0);
        }
    }
    float _e64 = emits;
    if ((_e64 <= 0.0)) {
        S2_GridLamp _e67 = lamp;
        return _e67;
    }
    float _e79 = cube_shadow(light_map_6, width_6, int(_e42.w), -(delta), ((facing_4 < 0.0) ? -(n_13) : n_13), (inside ? max(abs(facing_4), 0.05) : facing_4), taps_1);
    vec4 _e84 = b_lamps[23];
    float _e93 = emits;
    lamp.light = ((((_e42.xyz * _e84.xyz) * ((fade_1 * fade_1) / (1.0 + square_5))) * _e79) * _e93);
    lamp.way = way_23;
    lamp.facing = facing_4;
    S2_GridLamp _e97 = lamp;
    return _e97;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool has_grid_buf11_() {
    if (false) {
        return false;
    }
    float _e6 = b_lamps[22].x;
    return (_e6 > 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 from_lamps_buf12_(S4_Inner inner_8, highp sampler2D light_map_7, vec3 place_16, vec3 n_14, vec3 eye_7, float sheet_1, float depth_2, vec3 tint_1) {
    vec3 sum_7 = vec3(0.0);
    int i_18 = 0;
    int i_19 = 0;
    bool _e11 = has_grid_buf11_();
    if (_e11) {
        vec4 _e14 = b_lamps[21];
        float _e20 = b_lamps[21].w;
        vec3 cell_3 = floor(((place_16 - _e14.xyz) * _e20));
        vec4 _e25 = b_lamps[22];
        bool _e27 = inside_grid(cell_3, _e25.xyz);
        if (!(_e27)) {
            vec3 _e29 = sum_7;
            return _e29;
        }
        float _e33 = b_lamps[22].w;
        int width_7 = int(_e33);
        vec4 _e37 = b_lamps[22];
        int _e39 = cell_number(cell_3, _e37.xyz);
        vec4 _e40 = number(light_map_7, width_7, _e39);
        int i_end40_ = int(_e40.y);
        bool loop_init_14 = true;
        while(true) {
            if (!loop_init_14) {
                int _e67 = i_18;
                i_18 = (_e67 + 1);
            }
            loop_init_14 = false;
            int _e45 = i_18;
            if ((_e45 < i_end40_)) {
            } else {
                break;
            }
            {
                int _e49 = i_18;
                S2_GridLamp _e56 = grid_lamp_buf10_(light_map_7, width_7, (int(_e40.x) + (_e49 * 2)), place_16, -(n_14), false, 1);
                if ((_e56.facing <= 0.0)) {
                    continue;
                }
                vec3 _e60 = sum_7;
                vec3 _e63 = from_lamp(inner_8, n_14, _e56.way, eye_7, sheet_1, depth_2, tint_1);
                sum_7 = (_e60 + (_e56.light * _e63));
            }
        }
        vec3 _e69 = sum_7;
        return _e69;
    }
    float _e73 = b_lamps[1].x;
    int i_end41_ = min(int(_e73), 8);
    bool loop_init_15 = true;
    while(true) {
        if (!loop_init_15) {
            int _e103 = i_19;
            i_19 = (_e103 + 1);
        }
        loop_init_15 = false;
        int _e79 = i_19;
        if ((_e79 < i_end41_)) {
        } else {
            break;
        }
        {
            int _e81 = i_19;
            S2_Near _e82 = near_lamp_buf9_(_e81, place_16);
            if ((_e82.fade <= 0.0)) {
                continue;
            }
            vec3 _e86 = sum_7;
            int _e88 = i_19;
            vec4 _e92 = b_lamps[(13 + _e88)];
            vec3 _e99 = from_lamp(inner_8, n_14, _e82.way, eye_7, sheet_1, depth_2, tint_1);
            sum_7 = (_e86 + ((_e92.xyz * (_e82.fade * 0.6)) * _e99));
        }
    }
    vec3 _e105 = sum_7;
    return _e105;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 map_uv_buf13_(vec2 place_17) {
    vec4 _e3 = b_lamps[0];
    float _e9 = b_lamps[0].z;
    vec2 uv_4 = ((place_17 - _e3.xy) * _e9);
    float _e19 = b_lamps[1].z;
    return vec2(uv_4.x, ((_e19 > 0.5) ? (1.0 - uv_4.y) : uv_4.y));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 bounced_buf14_(highp sampler2D light_map_8, vec3 place_18, vec3 n_15) {
    bool local_6 = false;
    int last_1 = 0;
    vec4 sum_8 = vec4(0.0);
    float total = 0.0;
    vec4 all_1 = vec4(0.0);
    float all_total = 0.0;
    int i_20 = 0;
    vec3 corner = vec3(0.0);
    float weight = 0.0;
    float space = 0.0;
    float seen = 0.0;
    float v_2 = 0.0;
    vec3 value = vec3(0.0);
    bool local_7 = false;
    bool local_8 = false;
    float sky_3 = 0.0;
    vec4 result = vec4(0.0);
    vec4 other_1 = vec4(0.0);
    bool local_9 = false;
    float _e6 = b_lamps[22].w;
    int width_8 = int(_e6);
    float _e11 = b_lamps[23].w;
    if (!((_e11 < 0.5))) {
        vec4 _e18 = number(light_map_8, width_8, 0);
        local_6 = (_e18.z <= 0.0);
    } else {
        local_6 = true;
    }
    bool _e23 = local_6;
    if (_e23) {
        return vec4(0.0, 0.0, 0.0, 1.0);
    }
    vec4 grid = b_lamps[21];
    vec4 _e34 = b_lamps[22];
    vec3 cells_3 = _e34.xyz;
    vec3 at_14 = (((place_18 - grid.xyz) * grid.w) - vec3(0.5));
    vec3 f_6 = fract(at_14);
    float _e47 = b_lamps[23].w;
    bool phone = (_e47 < 1.5);
    int first_5 = ((f_6.x >= f_6.y) ? ((f_6.x >= f_6.z) ? 0 : 2) : ((f_6.y >= f_6.z) ? 1 : 2));
    last_1 = ((f_6.x <= f_6.y) ? ((f_6.x <= f_6.z) ? 0 : 2) : ((f_6.y <= f_6.z) ? 1 : 2));
    int _e83 = last_1;
    if ((first_5 == _e83)) {
        int _e86 = (first_5 + 2);
        last_1 = (_e86 - 3 * (_e86 / 3));
    }
    int _e91 = last_1;
    int middle_1 = ((3 - first_5) - _e91);
    vec3 _e93 = axis(first_5);
    vec3 _e94 = axis(middle_1);
    int _e95 = last_1;
    vec3 _e96 = axis(_e95);
    vec3 parts_2 = vec3(dot(f_6, _e93), dot(f_6, _e94), dot(f_6, _e96));
    bool loop_init_16 = true;
    while(true) {
        if (!loop_init_16) {
            int _e396 = i_20;
            i_20 = (_e396 + 1);
        }
        loop_init_16 = false;
        int _e114 = i_20;
        if ((_e114 < 8)) {
        } else {
            break;
        }
        {
            int _e116 = i_20;
            float _e120 = total;
            if (((phone && (_e116 == 4)) && (_e120 >= 0.05))) {
                break;
            }
            int _e124 = i_20;
            int _e128 = i_20;
            int _e130 = (_e128 / 2);
            int _e134 = i_20;
            corner = vec3(float((_e124 - 2 * (_e124 / 2))), float((_e130 - 2 * (_e130 / 2))), float((_e134 / 4)));
            weight = 0.0;
            if (phone) {
                int _e142 = i_20;
                if ((_e142 == 0)) {
                    corner = vec3(0.0);
                    weight = (1.0 - parts_2.x);
                }
                int _e150 = i_20;
                if ((_e150 == 1)) {
                    corner = _e93;
                    weight = (parts_2.x - parts_2.y);
                }
                int _e156 = i_20;
                if ((_e156 == 2)) {
                    corner = (_e93 + _e94);
                    weight = (parts_2.y - parts_2.z);
                }
                int _e163 = i_20;
                if ((_e163 == 3)) {
                    corner = ((_e93 + _e94) + _e96);
                    weight = parts_2.z;
                }
                int _e169 = i_20;
                if ((_e169 == 4)) {
                    corner = _e96;
                }
                int _e172 = i_20;
                if ((_e172 == 5)) {
                    corner = _e94;
                }
                int _e175 = i_20;
                if ((_e175 == 6)) {
                    corner = (_e93 + _e96);
                }
                int _e179 = i_20;
                if ((_e179 == 7)) {
                    corner = (_e94 + _e96);
                }
            }
            vec3 _e184 = corner;
            vec3 cell_4 = (floor(at_14) + _e184);
            vec3 _e189 = corner;
            vec3 w_4 = mix((vec3(1.0) - f_6), f_6, _e189);
            space = ((w_4.x * w_4.y) * w_4.z);
            if (!(phone)) {
                float _e198 = space;
                weight = _e198;
            }
            bool _e199 = inside_grid(cell_4, cells_3);
            float _e201 = weight;
            float _e202 = space;
            if ((!(_e199) || (max(_e201, _e202) <= 1e-6))) {
                continue;
            }
            int _e207 = cell_number(cell_4, cells_3);
            vec4 _e208 = number(light_map_8, width_8, _e207);
            int offset_2 = int(_e208.z);
            if ((offset_2 <= 0)) {
                continue;
            }
            vec3 delta_1 = (place_18 - (grid.xyz + ((cell_4 + vec3(0.5)) / vec3(grid.w))));
            float distance_6 = length(delta_1);
            seen = 1.0;
            bool _e227 = flag(_e208.w, 16);
            if (_e227) {
                vec3 to_probe = ((distance_6 > 1e-5) ? (-(delta_1) / vec3(max(distance_6, 1e-5))) : n_15);
                float facing_5 = ((0.5 * dot(to_probe, n_15)) + 0.5);
                vec3 off_1 = (delta_1 + (n_15 * (0.24 / grid.w)));
                float reach_1 = length(off_1);
                v_2 = 1.0;
                if ((reach_1 > 1e-5)) {
                    float _e252 = probe_shadow(light_map_8, width_8, offset_2, off_1, reach_1, true);
                    v_2 = max(_e252, 0.05);
                }
                float _e255 = v_2;
                if ((_e255 < 0.2)) {
                    float _e258 = v_2;
                    float _e259 = v_2;
                    float _e261 = v_2;
                    v_2 = (((_e258 * _e259) * _e261) * 25.0);
                }
                float _e268 = v_2;
                seen = (((facing_5 * facing_5) + 0.2) * _e268);
            } else {
                if ((distance_6 > 1e-5)) {
                    float _e273 = probe_shadow(light_map_8, width_8, offset_2, delta_1, distance_6, false);
                    seen = _e273;
                }
            }
            float _e274 = weight;
            float _e275 = seen;
            weight = (_e274 * _e275);
            float _e277 = space;
            float _e278 = seen;
            space = (_e277 * _e278);
            float _e280 = weight;
            float _e281 = space;
            if ((max(_e280, _e281) <= 0.0)) {
                continue;
            }
            vec4 side_2 = vec4(1.0, n_15);
            value = vec3(0.0);
            bool _e292 = flag(_e208.w, 1);
            if (_e292) {
                vec3 _e293 = three_dots(light_map_8, width_8, offset_2, side_2);
                vec4 _e296 = b_lamps[23];
                value = (_e293 * _e296.xyz);
            }
            bool _e301 = flag(_e208.w, 2);
            if (_e301) {
                vec4 _e306 = b_lamps[24];
                vec4 _e310 = b_lamps[24];
                local_7 = (dot(_e306.xyz, _e310.xyz) > 0.0);
            } else {
                local_7 = false;
            }
            bool _e316 = local_7;
            if (_e316) {
                vec3 _e317 = value;
                vec3 _e320 = three_dots(light_map_8, width_8, (offset_2 + 100), side_2);
                vec4 _e323 = b_lamps[24];
                value = (_e317 + (_e320 * _e323.xyz));
            }
            bool _e329 = flag(_e208.w, 4);
            if (_e329) {
                vec4 _e334 = b_lamps[25];
                vec4 _e338 = b_lamps[25];
                local_8 = (dot(_e334.xyz, _e338.xyz) > 0.0);
            } else {
                local_8 = false;
            }
            bool _e344 = local_8;
            if (_e344) {
                vec3 _e345 = value;
                vec3 _e348 = three_dots(light_map_8, width_8, (offset_2 + 103), side_2);
                vec4 _e351 = b_lamps[25];
                value = (_e345 + (_e348 * _e351.xyz));
            }
            sky_3 = 0.0;
            bool _e359 = flag(_e208.w, 8);
            if (_e359) {
                vec4 _e362 = number(light_map_8, width_8, (offset_2 + 106));
                sky_3 = clamp((dot(_e362, side_2) / max(0.1, (0.5 + (0.5 * n_15.y)))), 0.0, 1.0);
            }
            vec3 _e375 = value;
            float _e379 = sky_3;
            vec4 light_3 = vec4(max(_e375, vec3(0.0)), _e379);
            vec4 _e381 = sum_8;
            float _e382 = weight;
            sum_8 = (_e381 + (light_3 * _e382));
            float _e385 = total;
            float _e386 = weight;
            total = (_e385 + _e386);
            if (phone) {
                vec4 _e388 = all_1;
                float _e389 = space;
                all_1 = (_e388 + (light_3 * _e389));
                float _e392 = all_total;
                float _e393 = space;
                all_total = (_e392 + _e393);
            }
        }
    }
    float _e401 = total;
    if ((_e401 > 1e-5)) {
        vec4 _e404 = sum_8;
        float _e405 = total;
        result = (_e404 / vec4(_e405));
    }
    float _e408 = total;
    if ((phone && (_e408 < 0.05))) {
        float _e415 = all_total;
        if ((_e415 > 1e-5)) {
            vec4 _e418 = all_1;
            float _e419 = all_total;
            other_1 = (_e418 / vec4(_e419));
        }
        vec4 _e422 = other_1;
        vec4 _e423 = result;
        float _e424 = total;
        result = mix(_e422, _e423, smoothstep(0.005, 0.05, _e424));
    }
    vec4 _e430 = number(light_map_8, width_8, 0);
    bool _e433 = flag(_e430.w, 8);
    if (_e433) {
        bool _e440 = inside_grid(((place_18 - grid.xyz) * grid.w), cells_3);
        local_9 = _e440;
    } else {
        local_9 = false;
    }
    bool known = local_9;
    vec4 _e443 = result;
    float _e446 = result.w;
    return vec4(_e443.xyz, (known ? _e446 : 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Lit grid_light_buf15_(highp sampler2D light_map_9, vec3 place_19, vec3 n_16, vec3 eye_8, float rough_6, float bounce) {
    S2_Lit lit_var_2 = S2_Lit(vec3(0.0), vec3(0.0), 0.0);
    int i_21 = 0;
    vec4 _e7 = bounced_buf14_(light_map_9, place_19, n_16);
    lit_var_2 = S2_Lit((_e7.xyz * bounce), vec3(0.0), _e7.w);
    vec4 _e17 = b_lamps[21];
    float _e23 = b_lamps[21].w;
    vec3 cell_5 = floor(((place_19 - _e17.xyz) * _e23));
    vec4 _e28 = b_lamps[22];
    bool _e30 = inside_grid(cell_5, _e28.xyz);
    if (!(_e30)) {
        S2_Lit _e32 = lit_var_2;
        return _e32;
    }
    float _e36 = b_lamps[22].w;
    int width_9 = int(_e36);
    vec4 _e40 = b_lamps[22];
    int _e42 = cell_number(cell_5, _e40.xyz);
    vec4 _e43 = number(light_map_9, width_9, _e42);
    float power = mix(8.0, 256.0, ((1.0 - rough_6) * (1.0 - rough_6)));
    int i_end43_ = int(_e43.y);
    bool loop_init_17 = true;
    while(true) {
        if (!loop_init_17) {
            int _e106 = i_21;
            i_21 = (_e106 + 1);
        }
        loop_init_17 = false;
        int _e56 = i_21;
        if ((_e56 < i_end43_)) {
        } else {
            break;
        }
        {
            int _e60 = i_21;
            S2_GridLamp _e66 = grid_lamp_buf10_(light_map_9, width_9, (int(_e43.x) + (_e60 * 2)), place_19, n_16, false, 6);
            if ((_e66.facing <= 0.0)) {
                continue;
            }
            vec3 between = (_e66.way + eye_8);
            vec3 half_ = (between * (1.0 / sqrt(max(dot(between, between), 1e-6))));
            vec3 _e81 = lit_var_2.diffuse;
            lit_var_2.diffuse = (_e81 + (_e66.light * _e66.facing));
            vec3 _e88 = lit_var_2.shine;
            lit_var_2.shine = (_e88 + ((_e66.light * (((_e66.facing * pow(max(dot(n_16, half_), 0.0), power)) * (power + 8.0)) * 0.04)) * _e66.shines));
        }
    }
    S2_Lit _e108 = lit_var_2;
    return _e108;
}

)"),
NEMI_COMPUTE_GLSL(R"(float room_distance_buf16_(int row_1, vec3 place_20) {
    vec4 turn_1 = b_lamps[(row_1 + 3)];
    vec4 _e9 = b_lamps[row_1];
    vec3 q_10 = (place_20 - _e9.xyz);
    vec4 _e33 = b_lamps[(row_1 + 1)];
    return length(max((abs(vec3(((q_10.x * turn_1.x) + (q_10.z * turn_1.y)), q_10.y, ((q_10.z * turn_1.x) - (q_10.x * turn_1.y)))) - _e33.xyz), vec3(0.0)));
}

)"),
NEMI_COMPUTE_GLSL(R"(float room_least_buf17_(vec3 place_21) {
    float least = 0.0;
    int i_22 = 0;
    float _e6 = b_lamps[34].x;
    int i_end44_ = min(int(_e6), 12);
    bool loop_init_18 = true;
    while(true) {
        if (!loop_init_18) {
            int _e44 = i_22;
            i_22 = (_e44 + 1);
        }
        loop_init_18 = false;
        int _e12 = i_22;
        if ((_e12 < i_end44_)) {
        } else {
            break;
        }
        {
            int _e14 = i_22;
            int row_5 = (35 + (_e14 * 4));
            float much = b_lamps[(row_5 + 3)].z;
            if ((much > 0.0)) {
                float _e27 = least;
                float _e33 = b_lamps[(row_5 + 1)].w;
                float _e36 = room_distance_buf16_(row_5, place_21);
                least = max(_e27, (much * (1.0 - smoothstep(0.0, max(_e33, 0.001), _e36))));
            }
        }
    }
    float _e46 = least;
    return _e46;
}

)"),
NEMI_COMPUTE_GLSL(R"(float room_open_buf18_(vec3 place_22, vec3 n_17) {
    float open_1 = 1.0;
    int i_23 = 0;
    float inside_1 = 0.0;
    float _e7 = b_lamps[34].x;
    int i_end45_ = min(int(_e7), 12);
    bool loop_init_19 = true;
    while(true) {
        if (!loop_init_19) {
            int _e82 = i_23;
            i_23 = (_e82 + 1);
        }
        loop_init_19 = false;
        int _e13 = i_23;
        if ((_e13 < i_end45_)) {
        } else {
            break;
        }
        {
            int _e15 = i_23;
            int row_6 = (35 + (_e15 * 4));
            float _e25 = b_lamps[(row_6 + 1)].w;
            float _e28 = room_distance_buf16_(row_6, place_22);
            float w_5 = (1.0 - smoothstep(0.0, max(_e25, 0.001), _e28));
            if ((w_5 <= 0.0)) {
                continue;
            }
            float _e38 = b_lamps[row_6].w;
            inside_1 = _e38;
            vec4 door = b_lamps[(row_6 + 2)];
            if ((door.w > 0.0)) {
                vec3 way_24 = (door.xyz - place_22);
                float r_2 = length(way_24);
                float near_2 = (1.0 - smoothstep(0.0, door.w, r_2));
                float facing_6 = (0.5 + (0.5 * ((r_2 > 0.0001) ? (dot(n_17, way_24) / max(r_2, 0.0001)) : 1.0)));
                float _e68 = inside_1;
                float _e69 = inside_1;
                inside_1 = (_e68 + ((((1.0 - _e69) * near_2) * near_2) * facing_6));
            }
            float _e76 = open_1;
            float _e77 = inside_1;
            open_1 = min(_e76, mix(1.0, _e77, w_5));
        }
    }
    float _e84 = open_1;
    return _e84;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Lit light_without_lamps_buf19_(highp sampler2D light_map_10, vec3 place_23, vec3 n_18, vec3 eye_9, float rough_7, float bounce_1) {
    S2_Lit from_grid = S2_Lit(vec3(0.0), vec3(0.0), 0.0);
    S2_Lit lit_var_3 = S2_Lit(vec3(0.0), vec3(0.0), 0.0);
    float _e7 = room_open_buf18_(place_23, n_18);
    float _e8 = room_least_buf17_(place_23);
    bool _e9 = has_grid_buf11_();
    if (_e9) {
        S2_Lit _e10 = grid_light_buf15_(light_map_10, place_23, n_18, eye_9, rough_7, bounce_1);
        from_grid = _e10;
        float _e14 = from_grid.open;
        from_grid.open = max((_e14 * _e7), _e8);
        S2_Lit _e17 = from_grid;
        return _e17;
    }
    lit_var_3 = S2_Lit(vec3(0.0), vec3(0.0), max(_e7, _e8));
    float gloss = (1.0 - rough_7);
    float _e30 = b_lamps[0].w;
    if ((_e30 > 0.5)) {
        vec2 _e34 = map_uv_buf13_(place_23.xz);
        vec2 edge_47_ = min(_e34, (vec2(1.0) - _e34));
        float _e42 = b_lamps[1].y;
        float fade_2 = (_e42 * clamp((min(edge_47_.x, edge_47_.y) * 7.0), 0.0, 1.0));
        vec4 _e54 = textureLod(light_map_10, vec2(_e34), 0.0);
        lit_var_3.diffuse = ((_e54.xyz * fade_2) * (0.4 + (0.3 * max(n_18.y, 0.0))));
        float _e68 = b_lamps[4].x;
        if (((_e68 > 0.5) && (gloss > 0.35))) {
            vec3 r_3 = reflect(-(eye_9), n_18);
            vec2 _e88 = map_uv_buf13_((place_23.xz + (r_3.xz * (1.0 + (2.0 * max(r_3.y, 0.0))))));
            vec4 _e90 = textureLod(light_map_10, vec2(_e88), 0.0);
            lit_var_3.shine = (_e90.xyz * ((fade_2 * (gloss - 0.35)) * 1.6));
        }
    }
    S2_Lit _e98 = lit_var_3;
    return _e98;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 near_light_buf20_(View view_6, highp sampler2D light_map_11, highp sampler2D box_probes, S6_Surface surface_1, vec3 place_24, vec3 eye_10) {
    vec3 sum_9 = vec3(0.0);
    float open_2 = 1.0;
    S2_Lit lit_var_4 = S2_Lit(vec3(0.0), vec3(0.0), 0.0);
    bool local_10 = false;
    vec3 behind = vec3(0.0);
    int i_24 = 0;
    vec3 n_53_ = surface_1.n;
    vec3 body = (surface_1.base * (1.0 - surface_1.metallic));
    if ((view_6.has.x > 0.5)) {
        S2_Lit _e26 = light_without_lamps_buf19_(light_map_11, place_24, n_53_, eye_10, surface_1.rough, surface_1.open);
        lit_var_4 = _e26;
        float _e30 = sheet_of(surface_1.inner, surface_1.metallic);
        bool _e32 = is_any(surface_1.inner);
        if (_e32) {
            bool _e37 = model_inner_flag(surface_1.inner, 1);
            local_10 = _e37;
        } else {
            local_10 = false;
        }
        bool inside_3 = local_10;
        bool _e43 = has_grid_buf11_();
        if (_e43) {
            if (inside_3) {
                vec3 _e53 = from_lamps_buf12_(surface_1.inner, light_map_11, place_24, n_53_, eye_10, _e30, (surface_1.inner.depth.w * 0.5), surface_1.inner.colour.xyz);
                behind = _e53;
            }
        } else {
            float _e57 = b_lamps[1].x;
            int i_end48_ = min(int(_e57), 8);
            bool loop_init_20 = true;
            while(true) {
                if (!loop_init_20) {
                    int _e140 = i_24;
                    i_24 = (_e140 + 1);
                }
                loop_init_20 = false;
                int _e63 = i_24;
                if ((_e63 < i_end48_)) {
                } else {
                    break;
                }
                {
                    int _e65 = i_24;
                    S2_Near _e66 = near_lamp_buf9_(_e65, place_24);
                    if ((_e66.fade <= 0.0)) {
                        continue;
                    }
                    float _e73 = passes_buf4_(view_6, place_24, _e66.way, _e66.distance_);
                    float fade_52_ = (_e66.fade * _e73);
                    int _e76 = i_24;
                    vec4 _e80 = b_lamps[(13 + _e76)];
                    vec3 light_50_ = _e80.xyz;
                    S2_Lit before_49_ = lit_var_4;
                    vec3 way_51_ = _e66.way;
                    float rough_55_ = surface_1.rough;
                    float power_56_ = mix(8.0, 256.0, ((1.0 - rough_55_) * (1.0 - rough_55_)));
                    float facing_57_ = max(dot(n_53_, way_51_), 0.0);
                    lit_var_4 = S2_Lit((before_49_.diffuse + (light_50_ * ((fade_52_ * (facing_57_ - 0.5)) * 0.6))), (before_49_.shine + (light_50_ * (fade_52_ * (((facing_57_ * pow(max(dot(n_53_, normalize((way_51_ + eye_10))), 0.0), power_56_)) * (power_56_ + 8.0)) * 0.04)))), before_49_.open);
                    if (inside_3) {
                        vec3 _e122 = behind;
                        vec3 _e136 = from_lamp(surface_1.inner, n_53_, _e66.way, eye_10, _e30, (surface_1.inner.depth.w * 0.5), surface_1.inner.colour.xyz);
                        behind = (_e122 + ((light_50_ * (fade_52_ * 0.6)) * _e136));
                    }
                }
            }
            vec3 _e144 = lit_var_4.diffuse;
            lit_var_4.diffuse = max(_e144, vec3(0.0));
        }
        float _e149 = lit_var_4.open;
        open_2 = _e149;
        vec3 _e151 = lit_var_4.diffuse;
        vec3 _e152 = behind;
        vec3 _e172 = lit_var_4.shine;
        sum_9 = ((body * (_e151 + _e152)) + ((mix(vec3(0.04), surface_1.base, surface_1.metallic) + vec3(((0.15 * (1.0 - surface_1.rough)) * (1.0 - surface_1.metallic)))) * _e172));
    }
    if ((view_6.has.y > 0.5)) {
        vec3 _e179 = sum_9;
        vec3 _e180 = boxes_light_buf8_(box_probes, place_24, n_53_);
        sum_9 = (_e179 + ((body * _e180) * surface_1.open));
    }
    if ((view_6.luma.x > 0.5)) {
        vec3 _e189 = sum_9;
        vec3 _e190 = luma_lights_buf6_(view_6, surface_1, place_24, eye_10);
        sum_9 = (_e189 + _e190);
    }
    vec3 _e192 = sum_9;
    float _e193 = open_2;
    return vec4(_e192, _e193);
}

)"),
NEMI_COMPUTE_GLSL(R"(Seen lit_buf21_(View view_7, highp sampler2D light_map_12, highp sampler2D box_probes_1, highp sampler2D rooms, highp sampler2D sky_4, S6_Surface surface_2, vec3 place_25, vec3 eye_11) {
    float arrives = 1.0;
    vec3 all_around = vec3(0.0);
    vec3 env = vec3(0.0);
    vec2 parts = vec2(0.0);
    vec3 c_5 = vec3(0.0);
    float arrives_behind = 1.0;
    vec3 other_2 = vec3(0.0);
    vec3 n_21 = surface_2.n;
    float rough_59_ = surface_2.rough;
    vec4 _e13 = near_light_buf20_(view_7, light_map_12, box_probes_1, surface_2, place_25, eye_11);
    vec3 above = (view_7.above.xyz * _e13.w);
    vec3 below = (view_7.below.xyz * _e13.w);
    vec3 way_25 = normalize(view_7.sun_way.xyz);
    vec3 sun_1 = (view_7.sun.xyz * view_7.sun_way.w);
    float facing_7 = max(dot(n_21, way_25), 0.0);
    float facing_58_ = max(dot(n_21, eye_11), 0.0001);
    bool shadows = (view_7.way.w > 0.5);
    if ((shadows && (facing_7 > 0.0))) {
        float _e48 = sun_passes_buf2_(view_7, (place_25 + (n_21 * 0.02)), way_25);
        arrives = _e48;
    }
    bool has_sky = (view_7.start.x > 0.5);
    all_around = (mix(below, above, ((n_21.y * 0.5) + 0.5)) * view_7.sun.w);
    if (has_sky) {
        vec4 _e63 = sky_how(view_7);
        vec3 _e65 = band(sky_4, _e63, n_21, 4.0);
        all_around = (_e65 * (view_7.sun.w * _e13.w));
    }
    vec3 body_1 = (surface_2.base * (1.0 - surface_2.metallic));
    vec3 straight_1 = mix(vec3(0.04), surface_2.base, surface_2.metallic);
    vec3 half_1 = normalize((way_25 + eye_11));
    float to_half = max(dot(n_21, half_1), 0.0);
    float a2_1 = (((rough_59_ * rough_59_) * rough_59_) * rough_59_);
    float d_4 = (((to_half * to_half) * (a2_1 - 1.0)) + 1.0);
    float k_9 = (((rough_59_ + 1.0) * (rough_59_ + 1.0)) * 0.125);
    float masks = (0.25 / (((facing_7 * (1.0 - k_9)) + k_9) * ((facing_58_ * (1.0 - k_9)) + k_9)));
    vec3 shine = ((straight_1 + ((vec3(1.0) - straight_1) * pow((1.0 - max(dot(way_25, half_1), 0.0)), 5.0))) * ((((a2_1 / ((3.1415927 * d_4) * d_4)) * masks) * facing_7) * 3.1415927));
    vec3 r_4 = reflect(-(eye_11), n_21);
    vec3 _e145 = all_around;
    env = mix(mix(below, above, clamp(((r_4.y * 0.5) + 0.5), 0.0, 1.0)), _e145, rough_59_);
    vec4 r_60_ = ((rough_59_ * vec4(-1.0, -0.0275, -0.572, 0.022)) + vec4(1.0, 0.0425, 1.04, -0.04));
    float a_61_ = ((min((r_60_.x * r_60_.x), exp2((-9.28 * facing_58_))) * r_60_.x) + r_60_.y);
    parts = ((vec2(-1.04, 1.04) * a_61_) + r_60_.zw);
    if (has_sky) {
        vec3 _e178 = sky_light(view_7, sky_4, r_4, rough_59_);
        env = (_e178 * _e13.w);
        vec2 _e181 = parts;
        vec2 _e182 = thrown_back(sky_4, facing_58_, rough_59_, _e181);
        parts = _e182;
    }
    if ((view_7.has.z > 0.5)) {
        S7_Room _e188 = seen_in_buf3_(9, rooms, place_25, r_4, rough_59_);
        if ((_e188.share > 0.0)) {
            vec3 _e192 = env;
            env = mix(_e192, _e188.light, _e188.share);
        }
    }
    vec3 _e196 = all_around;
    float _e199 = arrives;
    float _e205 = arrives;
    vec3 _e208 = all_around;
    c_5 = (((body_1 * ((_e196 * surface_2.open) + (sun_1 * (facing_7 * _e199)))) + ((sun_1 * shine) * _e205)) + (((_e208 * surface_2.open) * surface_2.base) * (pow((1.0 - facing_58_), 3.0) * 0.25)));
    bool _e223 = is_any(surface_2.inner);
    if (_e223) {
        if ((shadows && (dot(n_21, way_25) < 0.0))) {
            float _e233 = sun_passes_buf2_(view_7, (place_25 - (n_21 * 0.02)), way_25);
            arrives_behind = _e233;
        }
        other_2 = (mix(below, above, ((-(n_21.y) * 0.5) + 0.5)) * view_7.sun.w);
        if (has_sky) {
            vec4 _e245 = sky_how(view_7);
            vec3 _e248 = band(sky_4, _e245, -(n_21), 4.0);
            other_2 = (_e248 * (view_7.sun.w * _e13.w));
        }
        vec3 _e254 = c_5;
        float _e257 = arrives;
        float _e258 = arrives_behind;
        vec3 _e259 = all_around;
        vec3 _e260 = other_2;
        vec3 _e262 = from_sun_and_around(surface_2.inner, surface_2.metallic, n_21, eye_11, way_25, sun_1, _e257, _e258, _e259, _e260, surface_2.open);
        c_5 = (_e254 + (body_1 * _e262));
    }
    float _e266 = parts.x;
    float _e269 = parts.y;
    vec3 weight_1 = (((straight_1 * _e266) + vec3(_e269)) * surface_2.open);
    vec3 _e274 = c_5;
    vec3 _e279 = env;
    return Seen(((_e274 + _e13.xyz) + surface_2.glow), (_e279 * weight_1), weight_1);
}

)"),
NEMI_COMPUTE_GLSL(R"(S6_Surface surface_met_buf22_(uint row_2, uint triangle_7, vec2 at_7, bool front_1) {
    S6_Thing thing_10 = b_things[row_2];
    S6_Material _e12 = b_materials[thing_10.material];
    S6_Corner _e13 = corner_of(thing_10, triangle_7, at_7);
    S6_Surface _e14 = surface_of(_e12, thing_10, _e13, front_1);
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 through_layers_buf23_(View view_8, highp sampler2D light_map_13, highp sampler2D box_probes_2, highp sampler2D rooms_1, highp sampler2D sky_5, Layers layers_1, int count_1, vec3 from_4, vec3 way_15, vec3 behind_1) {
    vec3 sum_10 = vec3(0.0);
    vec3 left_1 = vec3(1.0);
    int i_25 = 0;
    S6_Surface surface_3 = S6_Surface(vec3(0.0), 0.0, vec3(0.0), 0.0, 0.0, vec3(0.0), 0.0, S4_Inner(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0)), false);
    bool loop_init_21 = true;
    while(true) {
        if (!loop_init_21) {
            int _e102 = i_25;
            i_25 = (_e102 + 1);
        }
        loop_init_21 = false;
        int _e21 = i_25;
        if ((_e21 < count_1)) {
        } else {
            break;
        }
        {
            int _e23 = i_25;
            Layer _e24 = layer(layers_1, _e23);
            S6_Thing _e31 = b_things[_e24.thing];
            bool _e33 = is_front(_e31, _e24.triangle, way_15);
            S6_Surface _e34 = surface_met_buf22_(_e24.thing, _e24.triangle, _e24.at, _e33);
            surface_3 = _e34;
            vec3 _e37 = surface_3.n;
            if ((dot(_e37, way_15) > 0.0)) {
                vec3 _e43 = surface_3.n;
                surface_3.n = -(_e43);
            }
            float _e46 = surface_3.alpha;
            float a_4 = clamp(_e46, 0.0, 1.0);
            S6_Surface _e50 = surface_3;
            Seen _e55 = lit_buf21_(view_8, light_map_13, box_probes_2, rooms_1, sky_5, _e50, (from_4 + (way_15 * _e24.t)), -(way_15));
            vec3 _e56 = sum_10;
            vec3 _e57 = left_1;
            sum_10 = (_e56 + (_e57 * ((a_4 * _e55.body) + _e55.mirrored)));
            vec3 _e64 = left_1;
            vec3 _e80 = surface_3.base;
            left_1 = (_e64 * (((1.0 - a_4) * (vec3(1.0) - clamp(_e55.weight, vec3(0.0), vec3(1.0)))) * mix(vec3(1.0), _e80, (a_4 * clamp(view_8.clear.z, 0.0, 1.0)))));
            float _e91 = left_1.x;
            float _e93 = left_1.y;
            float _e95 = left_1.z;
            if ((max(_e91, max(_e93, _e95)) < 0.001)) {
                vec3 _e100 = sum_10;
                return _e100;
            }
        }
    }
    vec3 _e104 = sum_10;
    vec3 _e105 = left_1;
    return (_e104 + (_e105 * behind_1));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 nothing_met_buf24_(View view_9, highp sampler2D rooms_2, highp sampler2D sky_6, vec3 from_5, vec3 way_16) {
    vec3 env_1 = vec3(0.0);
    env_1 = mix(view_9.below.xyz, view_9.above.xyz, clamp(((way_16.y * 0.5) + 0.5), 0.0, 1.0));
    if ((view_9.start.x > 0.5)) {
        vec3 _e25 = sky_light(view_9, sky_6, way_16, 0.0);
        env_1 = _e25;
    }
    if ((view_9.has.z > 0.5)) {
        S7_Room _e32 = seen_in_buf3_(9, rooms_2, from_5, way_16, 0.0);
        if ((_e32.share > 0.0)) {
            vec3 _e36 = env_1;
            env_1 = mix(_e36, _e32.light, _e32.share);
        }
    }
    vec3 _e40 = env_1;
    return _e40;
}

)"),
NEMI_COMPUTE_GLSL(R"(float corner_dark_buf25_(View view_10, vec3 place_26, vec3 n_19, uvec2 p_2, float sample_1) {
    float dark = 0.0;
    int k_6 = 0;
    int k_end63_ = min(max(int((view_10.corners.x + 0.5)), 0), 2);
    if (((k_end63_ == 0) || (view_10.corners.y <= 0.0))) {
        return 1.0;
    }
    vec3 _e24 = beside(n_19);
    vec3 b_4 = cross(n_19, _e24);
    bool loop_init_22 = true;
    while(true) {
        if (!loop_init_22) {
            int _e82 = k_6;
            k_6 = (_e82 + 1);
        }
        loop_init_22 = false;
        int _e30 = k_6;
        if ((_e30 < k_end63_)) {
        } else {
            break;
        }
        {
            int _e38 = k_6;
            vec2 _e41 = even(p_2, view_10.rays.z, ((17.0 + (sample_1 * 2.0)) + float(_e38)));
            float r_5 = sqrt(_e41.x);
            float turn_2 = (6.2831855 * _e41.y);
            vec3 way_26 = normalize((((_e24 * (r_5 * cos(turn_2))) + (b_4 * (r_5 * sin(turn_2)))) + (n_19 * sqrt(max((1.0 - _e41.x), 0.0)))));
            uvec2 _e63 = most(view_10);
            S6_Hit _e71 = trace_buf1_(_e63, (place_26 + (n_19 * 0.01)), way_26, view_10.corners.y, 5u, false);
            if (_e71.found) {
                float _e73 = dark;
                dark = (_e73 + (1.0 - (_e71.t / view_10.corners.y)));
            }
        }
    }
    float _e86 = dark;
    return clamp((1.0 - ((view_10.corners.z * _e86) / float(k_end63_))), 0.0, 1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(Way on_path_buf26_(View view_11, highp sampler2D light_map_14, highp sampler2D box_probes_3, highp sampler2D rooms_3, highp sampler2D sky_7, uvec2 p_3, float sample_2, S6_Surface met, vec3 at_8, vec3 by_5, float so_far) {
    S6_Surface surface_4 = S6_Surface(vec3(0.0), 0.0, vec3(0.0), 0.0, 0.0, vec3(0.0), 0.0, S4_Inner(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0)), false);
    vec3 place_27 = vec3(0.0);
    vec3 way_17 = vec3(0.0);
    float distance_4 = 0.0;
    vec3 light_1 = vec3(0.0);
    vec3 left_2 = vec3(1.0);
    float rays_1 = 1.0;
    int b = 1;
    float share_1 = 0.0;
    int most_rays = min(max(int((view_11.path.y + 0.5)), 1), 4);
    float roughest = view_11.path.z;
    surface_4 = met;
    place_27 = at_8;
    way_17 = by_5;
    distance_4 = so_far;
    bool loop_init_23 = true;
    while(true) {
        if (!loop_init_23) {
            int _e169 = b;
            b = (_e169 + 1);
        }
        loop_init_23 = false;
        int _e39 = b;
        if ((_e39 < 5)) {
        } else {
            break;
        }
        {
            S6_Surface _e41 = surface_4;
            vec3 _e42 = place_27;
            vec3 _e43 = way_17;
            Seen _e45 = lit_buf21_(view_11, light_map_14, box_probes_3, rooms_3, sky_7, _e41, _e42, -(_e43));
            vec3 _e46 = light_1;
            vec3 _e47 = left_2;
            light_1 = (_e46 + (_e47 * _e45.body));
            share_1 = 0.0;
            int _e53 = b;
            bool _e56 = surface_4.goes_on;
            float _e59 = surface_4.rough;
            if ((((_e53 < most_rays) && _e56) && (_e59 <= roughest))) {
                float _e65 = surface_4.rough;
                share_1 = (1.0 - smoothstep((roughest * 0.75), roughest, _e65));
            }
            vec3 _e69 = left_2;
            float _e72 = share_1;
            vec3 next = ((_e69 * _e45.weight) * _e72);
            float _e74 = share_1;
            if (((_e74 <= 0.0) || (max(next.x, max(next.y, next.z)) < view_11.path.w))) {
                vec3 _e86 = light_1;
                vec3 _e87 = left_2;
                float _e91 = rays_1;
                return Way((_e86 + (_e87 * _e45.mirrored)), _e91);
            }
            vec3 _e94 = surface_4.n;
            vec3 _e96 = surface_4.n;
            vec3 _e99 = surface_4.n;
            vec3 _e100 = way_17;
            vec3 n_22 = ((dot(_e99, _e100) > 0.0) ? -(_e96) : _e94);
            vec3 _e105 = way_17;
            float _e108 = surface_4.rough;
            int _e111 = b;
            vec2 _e116 = even(p_3, view_11.rays.z, (sample_2 + (4.0 * float(_e111))));
            vec3 _e119 = thrown(n_22, -(_e105), _e108, _e116, view_11.rays.w);
            vec3 _e120 = place_27;
            float _e125 = distance_4;
            vec3 from_7 = (_e120 + (n_22 * (view_11.start.z + (view_11.start.w * _e125))));
            uvec2 _e130 = most(view_11);
            S6_Hit _e135 = trace_buf1_(_e130, from_7, _e119, view_11.rays.y, 5u, false);
            float _e136 = rays_1;
            rays_1 = (_e136 + 1.0);
            if (!(_e135.found)) {
                vec3 _e141 = light_1;
                vec3 _e142 = left_2;
                float _e146 = rays_1;
                return Way((_e141 + (_e142 * _e45.mirrored)), _e146);
            }
            vec3 _e148 = light_1;
            vec3 _e149 = left_2;
            float _e152 = share_1;
            light_1 = (_e148 + ((_e149 * _e45.mirrored) * (1.0 - _e152)));
            place_27 = (from_7 + (_e119 * _e135.t));
            float _e160 = distance_4;
            distance_4 = (_e160 + _e135.t);
            way_17 = _e119;
            S6_Surface _e167 = surface_met_buf22_(_e135.thing, _e135.triangle, _e135.at, _e135.front);
            surface_4 = _e167;
            left_2 = next;
        }
    }
    vec3 _e171 = light_1;
    float _e172 = rays_1;
    return Way(_e171, _e172);
}

)"),
NEMI_COMPUTE_GLSL(R"(Layers trace_clear_buf27_(uvec2 most_var_3, vec3 from_6, vec3 way_18, float far_2) {
    Layer a = Layer(0.0, 0u, 0u, vec2(0.0));
    Layer b_1 = Layer(0.0, 0u, 0u, vec2(0.0));
    Layer c_6 = Layer(0.0, 0u, 0u, vec2(0.0));
    Layer d = Layer(0.0, 0u, 0u, vec2(0.0));
    uint q_7 = 0u;
    bool local_11 = false;
    bool local_12 = false;
    S6_Hit hit_2 = S6_Hit(false, 0.0, 0u, 0u, vec2(0.0), false);
    Layer none = Layer(1e30, 4294967295u, 0u, vec2(0.0));
    a = none;
    b_1 = none;
    c_6 = none;
    d = none;
    uint _e20 = ray_begin(from_6, way_18, 0.0, far_2, 0u, 7u);
    q_7 = _e20;
    while(true) {
        uint _e22 = q_7;
        bool _e23 = ray_proceed(_e22);
        if (_e23) {
        } else {
            break;
        }
        {
            uint _e24 = q_7;
            S1_Hit _e25 = ray_candidate(_e24);
            if (!((_e25.kind != 1u))) {
                bool _e34 = can_read_buf0_(most_var_3, _e25.instance_custom_index, _e25.primitive_index);
                local_11 = !(_e34);
            } else {
                local_11 = true;
            }
            bool _e37 = local_11;
            if (_e37) {
                continue;
            }
            S6_Thing thing_11 = b_things[_e25.instance_custom_index];
            S6_Material _e45 = b_materials[thing_11.material];
            bool _e48 = is_there(_e45, thing_11, _e25.primitive_index, _e25.barycentrics);
            if (!(_e48)) {
                continue;
            }
            bool _e52 = has(thing_11.classes, 2u);
            if (!(_e52)) {
                uint _e54 = q_7;
                uint _e55 = ray_confirm(_e54);
                q_7 = _e55;
                continue;
            }
            Layer one_1 = Layer(_e25.t, _e25.instance_custom_index, _e25.primitive_index, _e25.barycentrics);
            float _e63 = a.t;
            if ((one_1.t < _e63)) {
                Layer _e65 = c_6;
                d = _e65;
                Layer _e66 = b_1;
                c_6 = _e66;
                Layer _e67 = a;
                b_1 = _e67;
                a = one_1;
            } else {
                float _e70 = b_1.t;
                if ((one_1.t < _e70)) {
                    Layer _e72 = c_6;
                    d = _e72;
                    Layer _e73 = b_1;
                    c_6 = _e73;
                    b_1 = one_1;
                } else {
                    float _e76 = c_6.t;
                    if ((one_1.t < _e76)) {
                        Layer _e78 = c_6;
                        d = _e78;
                        c_6 = one_1;
                    } else {
                        float _e81 = d.t;
                        if ((one_1.t < _e81)) {
                            d = one_1;
                        }
                    }
                }
            }
        }
    }
    uint _e83 = q_7;
    S1_Hit _e84 = ray_committed(_e83);
    if ((_e84.kind == 1u)) {
        bool _e92 = can_read_buf0_(most_var_3, _e84.instance_custom_index, _e84.primitive_index);
        local_12 = _e92;
    } else {
        local_12 = false;
    }
    bool _e94 = local_12;
    hit_2 = S6_Hit(_e94, _e84.t, _e84.instance_custom_index, _e84.primitive_index, _e84.barycentrics, true);
    bool _e103 = hit_2.found;
    if (_e103) {
        uint _e107 = hit_2.thing;
        S6_Thing _e109 = b_things[_e107];
        uint _e111 = hit_2.triangle;
        bool _e112 = is_front(_e109, _e111, way_18);
        hit_2.front = _e112;
    }
    Layer _e113 = a;
    Layer _e114 = b_1;
    Layer _e115 = c_6;
    Layer _e116 = d;
    S6_Hit _e117 = hit_2;
    return Layers(_e113, _e114, _e115, _e116, _e117);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec4 light = vec4(0.0);
    vec4 about = vec4(0.0);
    uint first = 0u;
    vec2 uv = vec2(0.0);
    vec3 n = vec3(0.0);
    vec4 there = vec4(0.0);
    float share = 0.0;
    vec3 sum = vec3(0.0);
    float hits = 0.0;
    float long_ = 0.0;
    float rays = 0.0;
    int i = 0;
    S6_Hit hit = S6_Hit(false, 0.0, 0u, 0u, vec2(0.0), false);
    Layers layers = Layers(Layer(0.0, 0u, 0u, vec2(0.0)), Layer(0.0, 0u, 0u, vec2(0.0)), Layer(0.0, 0u, 0u, vec2(0.0)), Layer(0.0, 0u, 0u, vec2(0.0)), S6_Hit(false, 0.0, 0u, 0u, vec2(0.0), false));
    int clear = 0;
    int k = 0;
    vec3 c = vec3(0.0);
    float near = 0.0;
    View view_12 = b_view;
    uvec2 p_7 = id.xy;
    if (((p_7.x >= uint(view_12.size.x)) || (p_7.y >= uint(view_12.size.y)))) {
        return;
    }
    ivec2 full = ivec2(ivec2(view_12.size.zw));
    ivec2 pixel = min(max(ivec2(ivec2((((vec2(vec2(p_7)) + vec2(0.5)) * view_12.size.zw) / view_12.size.xy))), ivec2(0)), (full - ivec2(1)));
    vec4 _e48 = texelFetch(t_depth, pixel, 0);
    float d_5 = _e48.x;
    vec4 g_1 = texelFetch(t_surface, pixel, 0);
    float rough_8 = g_1.z;
    if ((((d_5 < 0.99999) && (rough_8 > 0.02)) && (rough_8 <= view_12.rays.x))) {
        uv = ((vec2(vec2(pixel)) + vec2(0.5)) / vec2(vec2(full)));
        if ((view_12.eye.w > 0.5)) {
            float _e77 = uv.x;
            float _e79 = uv.y;
            uv = vec2(_e77, (1.0 - _e79));
        }
        vec2 _e84 = uv;
        vec4 clip = (view_12.from_clip * vec4(((_e84 * 2.0) - vec2(1.0)), ((view_12.way.x > 0.5) ? d_5 : ((d_5 * 2.0) - 1.0)), 1.0));
        vec3 place_28 = (clip.xyz / vec3(clip.w));
        vec3 to_4 = (view_12.eye.xyz - place_28);
        float far_3 = length(to_4);
        vec3 eye_12 = (to_4 / vec3(max(far_3, 0.0001)));
        vec2 e_65_ = g_1.xy;
        float z_66_ = ((1.0 - abs(e_65_.x)) - abs(e_65_.y));
        float t_67_ = max(-(z_66_), 0.0);
        n = normalize(vec3((e_65_.x + ((e_65_.x >= 0.0) ? -(t_67_) : t_67_)), (e_65_.y + ((e_65_.y >= 0.0) ? -(t_67_) : t_67_)), z_66_));
        vec3 _e142 = n;
        if ((dot(_e142, eye_12) < 0.0)) {
            vec3 _e146 = n;
            n = -(_e146);
        }
        bool mixed = (view_12.way.y < 0.5);
        bool from_screen = (mixed || (view_12.path.x > 0.5));
        if (from_screen) {
            vec4 _e162 = texelFetch(t_screen, pixel, 0);
            there = _e162;
        }
        if (mixed) {
            float _e174 = there.w;
            share = smoothstep(max((view_12.start.y - 0.4), 0.0), view_12.start.y, _e174);
            float _e177 = there.w;
            if ((_e177 >= view_12.start.y)) {
                share = 1.0;
            }
        }
        about = vec4(0.0, rough_8, far_3, 0.0);
        float _e185 = share;
        if ((_e185 >= 1.0)) {
            vec4 _e188 = there;
            light = vec4(_e188.xyz, 1.0);
            about.x = -1.0;
        } else {
            vec3 _e194 = n;
            vec3 from_8 = (place_28 + (_e194 * (view_12.start.z + (view_12.start.w * far_3))));
            int i_end68_ = min(max(int((view_12.way.z + 0.5)), 1), 4);
            bool many = (view_12.path.y > 1.5);
            bool loop_init_24 = true;
            while(true) {
                if (!loop_init_24) {
                    int _e443 = i;
                    i = (_e443 + 1);
                }
                loop_init_24 = false;
                int _e226 = i;
                if ((_e226 < i_end68_)) {
                } else {
                    break;
                }
                {
                    vec3 _e228 = n;
                    int _e231 = i;
                    vec2 _e233 = even(p_7, view_12.rays.z, float(_e231));
                    vec3 _e236 = thrown(_e228, eye_12, rough_8, _e233, view_12.rays.w);
                    hit = S6_Hit(false, 0.0, 4294967295u, 0u, vec2(0.0), true);
                    Layer none_1 = Layer(1e30, 4294967295u, 0u, vec2(0.0));
                    S6_Hit _e252 = hit;
                    layers = Layers(none_1, none_1, none_1, none_1, _e252);
                    clear = 0;
                    if ((view_12.clear.x > 0.5)) {
                        uvec2 _e262 = most(view_12);
                        Layers _e267 = trace_clear_buf27_(_e262, from_8, _e236, view_12.rays.y);
                        layers = _e267;
                        S6_Hit _e269 = layers.behind;
                        hit = _e269;
                        float _e271 = hit.t;
                        bool _e273 = hit.found;
                        float end = (_e273 ? _e271 : 1e30);
                        int k_end69_ = min(max(int((view_12.clear.y + 0.5)), 1), 4);
                        k = 0;
                        bool loop_init_25 = true;
                        while(true) {
                            if (!loop_init_25) {
                                int _e297 = k;
                                k = (_e297 + 1);
                            }
                            loop_init_25 = false;
                            int _e286 = k;
                            if ((_e286 < k_end69_)) {
                            } else {
                                break;
                            }
                            {
                                Layers _e288 = layers;
                                int _e289 = k;
                                Layer _e290 = layer(_e288, _e289);
                                if ((_e290.t < end)) {
                                    int _e293 = clear;
                                    clear = (_e293 + 1);
                                }
                            }
                        }
                    } else {
                        uvec2 _e300 = most(view_12);
                        S6_Hit _e307 = trace_buf1_(_e300, from_8, _e236, view_12.rays.y, 5u, false);
                        hit = _e307;
                    }
                    float _e308 = rays;
                    rays = (_e308 + 1.0);
                    bool _e312 = hit.found;
                    int _e314 = clear;
                    if ((!(_e312) && (_e314 == 0))) {
                        continue;
                    }
                    uint _e318 = first;
                    if ((_e318 == 0u)) {
                        uint _e322 = hit.thing;
                        uint _e325 = layers.a.thing;
                        int _e326 = clear;
                        first = (((_e326 > 0) ? _e325 : _e322) + 1u);
                    }
                    c = vec3(0.0);
                    bool _e336 = hit.found;
                    if (_e336) {
                        uint _e340 = hit.thing;
                        uint _e342 = hit.triangle;
                        vec2 _e344 = hit.at;
                        bool _e346 = hit.front;
                        S6_Surface _e347 = surface_met_buf22_(_e340, _e342, _e344, _e346);
                        float _e349 = hit.t;
                        vec3 at_15 = (from_8 + (_e236 * _e349));
                        int _e359 = i;
                        float _e362 = hit.t;
                        Way _e364 = on_path_buf26_(view_12, t_light_map, t_box_probes, t_rooms, t_sky, p_7, float(_e359), _e347, at_15, _e236, (far_3 + _e362));
                        c = _e364.light;
                        float _e366 = rays;
                        rays = (_e366 + (_e364.rays - 1.0));
                        if ((view_12.corners.x > 0.5)) {
                            vec3 _e375 = c;
                            int _e387 = i;
                            float _e389 = corner_dark_buf25_(view_12, at_15, ((dot(_e347.n, _e236) > 0.0) ? -(_e347.n) : _e347.n), p_7, float(_e387));
                            c = (_e375 * _e389);
                        }
                    } else {
                        vec3 _e394 = nothing_met_buf24_(view_12, t_rooms, t_sky, from_8, _e236);
                        c = _e394;
                    }
                    float _e396 = hit.t;
                    near = _e396;
                    int _e398 = clear;
                    if ((_e398 > 0)) {
                        float _e403 = layers.a.t;
                        near = _e403;
                        bool _e405 = hit.found;
                        if (_e405) {
                            vec3 _e406 = c;
                            float _e412 = hit.t;
                            float _e413 = near;
                            vec3 _e415 = fogged(_e406, view_12.fog.xyz, view_12.fog.w, (_e412 - _e413));
                            c = _e415;
                        }
                        Layers _e423 = layers;
                        int _e424 = clear;
                        vec3 _e425 = c;
                        vec3 _e426 = through_layers_buf23_(view_12, t_light_map, t_box_probes, t_rooms, t_sky, _e423, _e424, from_8, _e236, _e425);
                        c = _e426;
                    }
                    vec3 _e427 = sum;
                    vec3 _e428 = c;
                    float _e433 = near;
                    vec3 _e434 = fogged(_e428, view_12.fog.xyz, view_12.fog.w, _e433);
                    sum = (_e427 + _e434);
                    float _e436 = hits;
                    hits = (_e436 + 1.0);
                    float _e439 = long_;
                    float _e440 = near;
                    long_ = (_e439 + _e440);
                }
            }
            float _e445 = hits;
            if ((_e445 > 0.0)) {
                float _e448 = hits;
                float sure = (_e448 / float(i_end68_));
                vec3 _e451 = sum;
                float _e452 = hits;
                vec4 _e455 = there;
                float _e457 = share;
                float _e459 = share;
                light = vec4(mix((_e451 / vec3(_e452)), _e455.xyz, _e457), mix(sure, 1.0, _e459));
                float _e464 = long_;
                float _e465 = hits;
                about.x = (_e464 / _e465);
            } else {
                float _e468 = there.w;
                if ((from_screen && (_e468 > 0.0))) {
                    vec4 _e472 = there;
                    light = _e472;
                    about.x = -1.0;
                }
            }
            float _e476 = rays;
            about.w = (many ? (_e476 / float(i_end68_)) : 1.0);
        }
    }
    if ((view_12.has.w > 0.5)) {
        light = vec4(0.0);
        uint _e487 = first;
        if ((_e487 != 0u)) {
            uint _e490 = first;
            vec3 _e491 = colour_of(_e490);
            light = vec4(_e491, 1.0);
        }
    }
    vec4 _e497 = light;
    imageStore(t_colour, ivec2(ivec2(p_7)), _e497);
    vec4 _e501 = about;
    imageStore(t_distances, ivec2(ivec2(p_7)), _e501);
    return;
}

)")};

inline Kernel mirror() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107}), 4, 64, 1, 2, 7, true};
}

} // namespace nemi::compute::ray_mirror
