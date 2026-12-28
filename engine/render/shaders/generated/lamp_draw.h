// Made by tools/fledge/shaders.py from lamp_draw.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::lamp_draw {

namespace ground {

inline constexpr const char* kVertex = R"(
struct Ground {
    vec4 position;
    vec2 uv;
    vec3 light;
    vec4 way;
    vec4 cone;
    vec4 from;
};

layout(location = 0) in vec2 _p2vs_location0;
layout(location = 1) in vec2 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
layout(location = 3) in vec4 _p2vs_location3;
layout(location = 4) in vec4 _p2vs_location4;
layout(location = 5) in vec4 _p2vs_location5;
smooth out vec2 _vs2fs_location0;
smooth out vec3 _vs2fs_location1;
smooth out vec4 _vs2fs_location2;
smooth out vec4 _vs2fs_location3;
smooth out vec4 _vs2fs_location4;

void main() {
    vec2 at_1 = _p2vs_location0;
    vec2 uv_1 = _p2vs_location1;
    vec4 light_1 = _p2vs_location2;
    vec4 way_1 = _p2vs_location3;
    vec4 cone_1 = _p2vs_location4;
    vec4 from_1 = _p2vs_location5;
    Ground _tmp_return = Ground(vec4(at_1, 0.0, 1.0), uv_1, light_1.xyz, way_1, cone_1, from_1);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.light;
    _vs2fs_location2 = _tmp_return.way;
    _vs2fs_location3 = _tmp_return.cone;
    _vs2fs_location4 = _tmp_return.from;
    return;
}

)";

inline constexpr const char* kFragment = R"(
struct Ground {
    vec4 position;
    vec2 uv;
    vec3 light;
    vec4 way;
    vec4 cone;
    vec4 from;
};

layout(std140) uniform U0 { vec4 u0[5]; };

#if defined(NEMI_HW_SHADOW)
uniform highp sampler2DShadow tex0;

#endif
#if !defined(NEMI_HW_SHADOW)
uniform highp sampler2D tex0;

#endif
smooth in vec2 _vs2fs_location0;
smooth in vec3 _vs2fs_location1;
smooth in vec4 _vs2fs_location2;
smooth in vec4 _vs2fs_location3;
smooth in vec4 _vs2fs_location4;
layout(location = 0) out vec4 _fs2p_location0;

vec3 ground_place(Ground corner_1) {
    return vec3((corner_1.from.x + (corner_1.uv.x * corner_1.cone.z)), (corner_1.from.z + 0.05), (corner_1.from.y + (corner_1.uv.y * corner_1.cone.z)));
}

#if defined(NEMI_HW_SHADOW)
float sun_compare(highp sampler2DShadow sun_map_1, vec2 uv_1, float depth_1) {
    {
        vec4 _e4 = vec4(texture(sun_map_1, vec3(uv_1, depth_1)));
        return _e4.x;
    }
}

vec4 ground_light_buf0_(Ground corner_1, float open_1, highp sampler2DShadow sun_map_1) {
    float f_1 = 0.0;
    float reach_1 = corner_1.cone.z;
    vec3 _e6 = ground_place(corner_1);
    f_1 = clamp((1.0 - dot(corner_1.uv, corner_1.uv)), 0.0, 1.0);
    if ((corner_1.cone.x > -1.5)) {
        vec3 p_1 = vec3((corner_1.uv.x * reach_1), -(corner_1.way.w), (corner_1.uv.y * reach_1));
        float k_1 = clamp((1.0 - (length(p_1) / reach_1)), 0.0, 1.0);
        float edge_1 = smoothstep(corner_1.cone.x, corner_1.cone.y, dot(normalize(p_1), corner_1.way.xyz));
        f_1 = (((k_1 * sqrt(k_1)) * edge_1) * edge_1);
        float _e57 = f_1;
        if ((((open_1 < 0.0) && (corner_1.from.w > 0.5)) && (_e57 > 0.0))) {
            vec4 _e63 = u0[0];
            vec4 _e68 = u0[1];
            vec4 _e74 = u0[2];
            vec4 _e80 = u0[3];
            vec4 lp_1 = ((((_e63 * _e6.x) + (_e68 * _e6.y)) + (_e74 * _e6.z)) + _e80);
            vec3 q_1 = (lp_1.xyz / vec3(lp_1.w));
            vec4 how_1 = u0[4];
            vec2 at_1 = ((q_1.xy * 0.5) + vec2(0.5));
            vec2 uv_1 = vec2(at_1.x, ((how_1.z > 0.5) ? (1.0 - at_1.y) : at_1.y));
            float d_1 = (((q_1.z * how_1.x) + how_1.y) - 0.0015);
            float t_1 = (how_1.w * 1.5);
            float _e115 = f_1;
            float _e120 = sun_compare(sun_map_1, (uv_1 + vec2(-(t_1), -(t_1))), d_1);
            float _e124 = sun_compare(sun_map_1, (uv_1 + vec2(t_1, -(t_1))), d_1);
            float _e129 = sun_compare(sun_map_1, (uv_1 + vec2(-(t_1), t_1)), d_1);
            float _e133 = sun_compare(sun_map_1, (uv_1 + vec2(t_1, t_1)), d_1);
            f_1 = (_e115 * (0.25 * (((_e120 + _e124) + _e129) + _e133)));
        }
    } else {
        float _e138 = f_1;
        float _e139 = f_1;
        f_1 = (_e138 * _e139);
    }
    if ((open_1 >= 0.0)) {
        float _e143 = f_1;
        f_1 = (_e143 * open_1);
    }
    float _e146 = f_1;
    return vec4((corner_1.light * _e146), 1.0);
}

#endif
#if !defined(NEMI_HW_SHADOW)
float sun_depth(highp sampler2D sun_map_1, vec2 uv_1) {
    ivec2 all_1 = ivec2(uvec2(textureSize(sun_map_1, 0).xy));
    vec4 _e18 = texelFetch(sun_map_1, min(max(ivec2(ivec2(floor((uv_1 * vec2(vec2(all_1)))))), ivec2(0)), (all_1 - ivec2(1))), 0);
    return _e18.x;
}

float compared(highp sampler2D sun_map_1, vec2 uv_1, float depth_1) {
    vec2 all_1 = vec2(vec2(ivec2(uvec2(textureSize(sun_map_1, 0).xy))));
    vec2 p_1 = ((uv_1 * all_1) - vec2(0.5));
    vec2 f_1 = fract(p_1);
    vec2 base_1 = ((floor(p_1) + vec2(0.5)) / all_1);
    vec2 t_1 = (vec2(1.0) / all_1);
    float _e20 = sun_depth(sun_map_1, base_1);
    float _e26 = sun_depth(sun_map_1, (base_1 + vec2(t_1.x, 0.0)));
    float _e34 = sun_depth(sun_map_1, (base_1 + vec2(0.0, t_1.y)));
    float _e37 = sun_depth(sun_map_1, (base_1 + t_1));
    return mix(mix(step(depth_1, _e20), step(depth_1, _e26), f_1.x), mix(step(depth_1, _e34), step(depth_1, _e37), f_1.x), f_1.y);
}

float sun_compare(highp sampler2D sun_map_1, vec2 uv_1, float depth_1) {
    float _e5 = compared(sun_map_1, uv_1, depth_1);
    return _e5;
}

vec4 ground_light_buf0_(Ground corner_1, float open_1, highp sampler2D sun_map_1) {
    float f_1 = 0.0;
    float reach_1 = corner_1.cone.z;
    vec3 _e6 = ground_place(corner_1);
    f_1 = clamp((1.0 - dot(corner_1.uv, corner_1.uv)), 0.0, 1.0);
    if ((corner_1.cone.x > -1.5)) {
        vec3 p_1 = vec3((corner_1.uv.x * reach_1), -(corner_1.way.w), (corner_1.uv.y * reach_1));
        float k_1 = clamp((1.0 - (length(p_1) / reach_1)), 0.0, 1.0);
        float edge_1 = smoothstep(corner_1.cone.x, corner_1.cone.y, dot(normalize(p_1), corner_1.way.xyz));
        f_1 = (((k_1 * sqrt(k_1)) * edge_1) * edge_1);
        float _e57 = f_1;
        if ((((open_1 < 0.0) && (corner_1.from.w > 0.5)) && (_e57 > 0.0))) {
            vec4 _e63 = u0[0];
            vec4 _e68 = u0[1];
            vec4 _e74 = u0[2];
            vec4 _e80 = u0[3];
            vec4 lp_1 = ((((_e63 * _e6.x) + (_e68 * _e6.y)) + (_e74 * _e6.z)) + _e80);
            vec3 q_1 = (lp_1.xyz / vec3(lp_1.w));
            vec4 how_1 = u0[4];
            vec2 at_1 = ((q_1.xy * 0.5) + vec2(0.5));
            vec2 uv_1 = vec2(at_1.x, ((how_1.z > 0.5) ? (1.0 - at_1.y) : at_1.y));
            float d_1 = (((q_1.z * how_1.x) + how_1.y) - 0.0015);
            float t_1 = (how_1.w * 1.5);
            float _e115 = f_1;
            float _e120 = sun_compare(sun_map_1, (uv_1 + vec2(-(t_1), -(t_1))), d_1);
            float _e124 = sun_compare(sun_map_1, (uv_1 + vec2(t_1, -(t_1))), d_1);
            float _e129 = sun_compare(sun_map_1, (uv_1 + vec2(-(t_1), t_1)), d_1);
            float _e133 = sun_compare(sun_map_1, (uv_1 + vec2(t_1, t_1)), d_1);
            f_1 = (_e115 * (0.25 * (((_e120 + _e124) + _e129) + _e133)));
        }
    } else {
        float _e138 = f_1;
        float _e139 = f_1;
        f_1 = (_e138 * _e139);
    }
    if ((open_1 >= 0.0)) {
        float _e143 = f_1;
        f_1 = (_e143 * open_1);
    }
    float _e146 = f_1;
    return vec4((corner_1.light * _e146), 1.0);
}

#endif
void main() {
    Ground corner_1 = Ground(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    vec4 _e4 = ground_light_buf0_(corner_1, -1.0, tex0);
    _fs2p_location0 = _e4;
    return;
}

)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Ground {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float3 light [[user(locn1)]];
    float4 way [[user(locn2)]];
    float4 cone [[user(locn3)]];
    float4 from [[user(locn4)]];
};

struct S2_Seen {
    float2 uv;
    float depth;
};

struct ground_vertex_in {
    float2 at [[attribute(0)]];
    float2 uv [[attribute(1)]];
    float4 light [[attribute(2)]];
    float4 way [[attribute(3)]];
    float4 cone [[attribute(4)]];
    float4 from [[attribute(5)]];
};

vertex Ground vs_main(ground_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    float2 uv = in_.uv;
    float4 light = in_.light;
    float4 way = in_.way;
    float4 cone = in_.cone;
    float4 from = in_.from;
    return Ground{float4(at, 0.0f, 1.0f), uv, light.xyz, way, cone, from};
}

inline __attribute__((always_inline)) float3 ground_place(Ground corner) {
    return float3(corner.from.x + corner.uv.x * corner.cone.z, corner.from.z + 0.05f, corner.from.y + corner.uv.y * corner.cone.z);
}

inline __attribute__((always_inline)) float sun_depth(texture2d<float> sun_map, float2 uv) {
    int2 all_ = int2(int(sun_map.get_width()), int(sun_map.get_height()));
    return sun_map.read(uint2(clamp(int2(int2(floor(uv * float2(float2(all_))))), int2(0), all_ - 1))).x;
}

inline __attribute__((always_inline)) float compared(texture2d<float> sun_map, float2 uv, float depth) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float2 base = (floor(p) + 0.5f) / all_;
    float2 t = 1.0f / all_;
    return mix(mix(step(depth, sun_depth(sun_map, base)), step(depth, sun_depth(sun_map, base + float2(t.x, 0.0f))), f.x), mix(step(depth, sun_depth(sun_map, base + float2(0.0f, t.y))), step(depth, sun_depth(sun_map, base + t)), f.x), f.y);
}

inline __attribute__((always_inline)) float sun_compare(texture2d<float> sun_map, float2 uv, float depth) {
    return compared(sun_map, uv, depth);
}

inline __attribute__((always_inline)) float4 ground_light_buf0(Ground corner, float open, constant float4* rows, texture2d<float> sun_map) {
    float reach = corner.cone.z;
    float3 place = ground_place(corner);
    float f = clamp(1.0f - dot(corner.uv, corner.uv), 0.0f, 1.0f);
    if (corner.cone.x > (-1.5f)) {
        float3 p = float3(corner.uv.x * reach, -corner.way.w, corner.uv.y * reach);
        float k = clamp(1.0f - length(p) / reach, 0.0f, 1.0f);
        float edge = smoothstep(corner.cone.x, corner.cone.y, dot(normalize(p), corner.way.xyz));
        f = k * sqrt(k) * edge * edge;
        if (((open < 0.0f) && (corner.from.w > 0.5f)) && (f > 0.0f)) {
            float4 lp = rows[0] * place.x + rows[1] * place.y + rows[2] * place.z + rows[3];
            float3 q = lp.xyz / lp.w;
            float4 how = rows[4];
            float2 at = q.xy * 0.5f + 0.5f;
            float2 uv = float2(at.x, select(at.y, 1.0f - at.y, how.z > 0.5f));
            float d = q.z * how.x + how.y - 0.0015f;
            float t = how.w * 1.5f;
            f *= 0.25f * (sun_compare(sun_map, uv + float2(-t, -t), d) + sun_compare(sun_map, uv + float2(t, -t), d) + sun_compare(sun_map, uv + float2(-t, t), d) + sun_compare(sun_map, uv + float2(t, t), d));
        }
    } else {
        f *= f;
    }
    if (open >= 0.0f) {
        f *= open;
    }
    return float4(corner.light * f, 1.0f);
}

fragment float4 fs_main(Ground corner [[stage_in]], constant float4* rows [[buffer(1)]], texture2d<float> sun_map [[texture(0)]]) {
    return ground_light_buf0(corner, -1.0f, rows, sun_map);
}

inline __attribute__((always_inline)) bool is_finite(float3 v) {
    return max(max(abs(v.x), abs(v.y)), abs(v.z)) <= 3.4e38f;
}

inline __attribute__((always_inline)) int side_of(float3 d) {
    float3 a = abs(d);
    if ((!is_finite(d)) || (max(max(a.x, a.y), a.z) <= 0.0f)) {
        return -1;
    }
    if ((a.x >= a.y) && (a.x >= a.z)) {
        return select(1, 0, d.x >= 0.0f);
    }
    if (a.y >= a.z) {
        return select(3, 2, d.y >= 0.0f);
    }
    return select(5, 4, d.z >= 0.0f);
}

inline __attribute__((always_inline)) float stored(float4 layout, int layer, int2 texel, texture2d<float> atlas, texture2d_array<float> table) {
    if ((((((layer < 0) || (layer >= 16)) || (texel.x < 0)) || (texel.y < 0)) || (texel.x >= 16384)) || (texel.y >= 16384)) {
        return -1.0f;
    }
    int2 page = texel / 128;
    int2 inside = texel - page * 128;
    int4 entry = int4(int4(floor(table.read(uint2(page), uint(layer)) * 255.0f + 0.5f)));
    int place = entry.x + entry.y * 256;
    int columns = int(layout.x);
    int all_ = int(layout.y);
    if ((((((columns < 1) || (all_ < 1)) || (entry.w < 128)) || (entry.z != 0)) || (place >= int(layout.z))) || (place >= columns * all_)) {
        return -1.0f;
    }
    int top = place / columns;
    float z = atlas.read(uint2(int2((place % columns) * 128 + inside.x, select((all_ - 1 - top) * 128 + inside.y, top * 128 + 127 - inside.y, layout.w > 0.5f)))).x;
    if ((z >= 0.0f) && (z <= 1.0f)) {
        return z;
    }
    return -1.0f;
}

inline __attribute__((always_inline)) float4 ground_light_buf0_res(Ground corner, float open, constant float4* rows, texture2d<float> sun_map) {
    float reach = corner.cone.z;
    float3 place = ground_place(corner);
    float f = clamp(1.0f - dot(corner.uv, corner.uv), 0.0f, 1.0f);
    if (corner.cone.x > (-1.5f)) {
        float3 p = float3(corner.uv.x * reach, -corner.way.w, corner.uv.y * reach);
        float k = clamp(1.0f - length(p) / reach, 0.0f, 1.0f);
        float edge = smoothstep(corner.cone.x, corner.cone.y, dot(normalize(p), corner.way.xyz));
        f = k * sqrt(k) * edge * edge;
        if (((open < 0.0f) && (corner.from.w > 0.5f)) && (f > 0.0f)) {
            float4 lp = rows[0] * place.x + rows[1] * place.y + rows[2] * place.z + rows[3];
            float3 q = lp.xyz / lp.w;
            float4 how = rows[4];
            float2 at = q.xy * 0.5f + 0.5f;
            float2 uv = float2(at.x, select(at.y, 1.0f - at.y, how.z > 0.5f));
            float d = q.z * how.x + how.y - 0.0015f;
            float t = how.w * 1.5f;
            f *= 0.25f * (sun_compare(sun_map, uv + float2(-t, -t), d) + sun_compare(sun_map, uv + float2(t, -t), d) + sun_compare(sun_map, uv + float2(-t, t), d) + sun_compare(sun_map, uv + float2(t, t), d));
        }
    } else {
        f *= f;
    }
    if (open >= 0.0f) {
        f *= open;
    }
    return float4(corner.light * f, 1.0f);
}

inline __attribute__((always_inline)) S2_Seen seen_from_buf1(constant float4* rows, int side, float3 d) {
    float4 lens = rows[side + 3];
    float z = dot(rows[side + 2].xyz, d);
    S2_Seen none = S2_Seen{float2(0.0f), -1.0f};
    if ((lens.w < 0.0f) || (!(((((z >= lens.x) && (z <= lens.y)) && (lens.x > 0.0f)) && (lens.y > lens.x)) && (lens.z > 0.0f)))) {
        return none;
    }
    float2 uv = float2(dot(rows[side].xyz, d), dot(rows[side + 1].xyz, d)) / (z * lens.z) * 0.5f + 0.5f;
    float depth = lens.y / (lens.y - lens.x) * (1.0f - lens.x / z);
    if (!is_finite(float3(uv, depth))) {
        return none;
    }
    return S2_Seen{uv, max(depth, 0.0f)};
}

inline __attribute__((always_inline)) float visible_buf2(constant float4* rows, int first, float3 place, float bias_, texture2d<float> atlas, texture2d_array<float> table) {
    float4 lamp = rows[first];
    float4 layout = rows[first + 1];
    if ((((lamp.w != 1.0f) && (lamp.w != 2.0f)) || (!is_finite(place))) || (!((bias_ >= 0.0f) && (bias_ <= 0.05f)))) {
        return -1.0f;
    }
    float3 delta = place - lamp.xyz;
    bool everywhere = lamp.w == 2.0f;
    int side = 0;
    if (everywhere) {
        side = side_of(delta);
    }
    if (side < 0) {
        return -1.0f;
    }
    int from = first + 2 + side * 4;
    S2_Seen seen = seen_from_buf1(rows, from, delta);
    if (((((seen.depth < 0.0f) || (seen.uv.x < 0.0f)) || (seen.uv.y < 0.0f)) || (seen.uv.x > 1.0f)) || (seen.uv.y > 1.0f)) {
        return -1.0f;
    }
    float radius = length(delta);
    float2 middle = seen.uv * 16384.0f - 0.5f;
    int2 base = int2(int2(floor(middle)));
    float result = float(0.0f);
    float weight = float(0.0f);
    for (int y = (-1), y_end1 = 3; y < y_end1; y++) {
        for (int x = (-1), x_end2 = 3; x < x_end2; x++) {
            int2 tap = base + int2(x, y);
            float2 w = max(float2(0.0f), 2.0f - abs(float2(float2(tap)) - middle));
            float a = w.x * w.y;
            if (a <= 0.0f) {
                continue;
            }
            int target = from;
            float compare = seen.depth;
            if (everywhere) {
                float2 q = 2.0f * (float2(float2(tap)) + 0.5f) / 16384.0f - 1.0f;
                float3 ray = rows[from + 2].xyz + rows[from].xyz * q.x + rows[from + 1].xyz * q.y;
                int next = side_of(ray);
                if (next < 0) {
                    return -1.0f;
                }
                target = first + 2 + next * 4;
                S2_Seen there = seen_from_buf1(rows, target, normalize(ray) * radius);
                if (there.depth < 0.0f) {
                    return -1.0f;
                }
                compare = there.depth;
                if (target != from) {
                    tap = int2(int2(clamp(there.uv * 16384.0f, float2(0.0f), float2(16383.0f))));
                }
            }
            float depth = stored(layout, int(rows[target + 3].w), tap, atlas, table);
            if ((depth < 0.0f) || (!((compare >= 0.0f) && (compare <= 1.0f)))) {
                return -1.0f;
            }
            result += step(compare - bias_, depth) * a;
            weight += a;
        }
    }
    if (weight > 0.0f) {
        return result / weight;
    }
    return -1.0f;
}

#if NEMI_HDR
inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float4 shown(float4 c) {
    {
        return float4(from_srgb(c.xyz), c.w);
    }
}

#endif
#if !NEMI_HDR
inline __attribute__((always_inline)) float4 shown(float4 c) {
    return c;
}

#endif
)");

} // namespace ground

namespace ground_pages {

inline constexpr const char* kVertex = R"(
struct Ground {
    vec4 position;
    vec2 uv;
    vec3 light;
    vec4 way;
    vec4 cone;
    vec4 from;
};

layout(location = 0) in vec2 _p2vs_location0;
layout(location = 1) in vec2 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
layout(location = 3) in vec4 _p2vs_location3;
layout(location = 4) in vec4 _p2vs_location4;
layout(location = 5) in vec4 _p2vs_location5;
smooth out vec2 _vs2fs_location0;
smooth out vec3 _vs2fs_location1;
smooth out vec4 _vs2fs_location2;
smooth out vec4 _vs2fs_location3;
smooth out vec4 _vs2fs_location4;

void main() {
    vec2 at_1 = _p2vs_location0;
    vec2 uv_1 = _p2vs_location1;
    vec4 light_1 = _p2vs_location2;
    vec4 way_1 = _p2vs_location3;
    vec4 cone_1 = _p2vs_location4;
    vec4 from_1 = _p2vs_location5;
    Ground _tmp_return = Ground(vec4(at_1, 0.0, 1.0), uv_1, light_1.xyz, way_1, cone_1, from_1);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.light;
    _vs2fs_location2 = _tmp_return.way;
    _vs2fs_location3 = _tmp_return.cone;
    _vs2fs_location4 = _tmp_return.from;
    return;
}

)";

inline constexpr const char* kFragment = R"(
struct Ground {
    vec4 position;
    vec2 uv;
    vec3 light;
    vec4 way;
    vec4 cone;
    vec4 from;
};

struct S2_Seen {
    vec2 uv;
    float depth;
};

layout(std140) uniform U0 { vec4 u0[31]; };

#if defined(NEMI_HW_SHADOW)
uniform highp sampler2DShadow tex0;

#endif
#if !defined(NEMI_HW_SHADOW)
uniform highp sampler2D tex0;

#endif
uniform highp sampler2D tex1;

uniform highp sampler2DArray tex2;

smooth in vec2 _vs2fs_location0;
smooth in vec3 _vs2fs_location1;
smooth in vec4 _vs2fs_location2;
smooth in vec4 _vs2fs_location3;
smooth in vec4 _vs2fs_location4;
layout(location = 0) out vec4 _fs2p_location0;

vec3 ground_place(Ground corner_1) {
    return vec3((corner_1.from.x + (corner_1.uv.x * corner_1.cone.z)), (corner_1.from.z + 0.05), (corner_1.from.y + (corner_1.uv.y * corner_1.cone.z)));
}

#if defined(NEMI_HW_SHADOW)
float sun_compare(highp sampler2DShadow sun_map_1, vec2 uv_1, float depth_1) {
    {
        vec4 _e4 = vec4(texture(sun_map_1, vec3(uv_1, depth_1)));
        return _e4.x;
    }
}

#endif
#if !defined(NEMI_HW_SHADOW)
float sun_depth(highp sampler2D sun_map_1, vec2 uv_1) {
    ivec2 all_1 = ivec2(uvec2(textureSize(sun_map_1, 0).xy));
    vec4 _e18 = texelFetch(sun_map_1, min(max(ivec2(ivec2(floor((uv_1 * vec2(vec2(all_1)))))), ivec2(0)), (all_1 - ivec2(1))), 0);
    return _e18.x;
}

float compared(highp sampler2D sun_map_1, vec2 uv_1, float depth_1) {
    vec2 all_1 = vec2(vec2(ivec2(uvec2(textureSize(sun_map_1, 0).xy))));
    vec2 p_1 = ((uv_1 * all_1) - vec2(0.5));
    vec2 f_1 = fract(p_1);
    vec2 base_1 = ((floor(p_1) + vec2(0.5)) / all_1);
    vec2 t_1 = (vec2(1.0) / all_1);
    float _e20 = sun_depth(sun_map_1, base_1);
    float _e26 = sun_depth(sun_map_1, (base_1 + vec2(t_1.x, 0.0)));
    float _e34 = sun_depth(sun_map_1, (base_1 + vec2(0.0, t_1.y)));
    float _e37 = sun_depth(sun_map_1, (base_1 + t_1));
    return mix(mix(step(depth_1, _e20), step(depth_1, _e26), f_1.x), mix(step(depth_1, _e34), step(depth_1, _e37), f_1.x), f_1.y);
}

float sun_compare(highp sampler2D sun_map_1, vec2 uv_1, float depth_1) {
    float _e5 = compared(sun_map_1, uv_1, depth_1);
    return _e5;
}

#endif
bool is_finite(vec3 v_1) {
    return (max(max(abs(v_1.x), abs(v_1.y)), abs(v_1.z)) <= 3.4e38);
}

int side_of(vec3 d_1) {
    vec3 a_1 = abs(d_1);
    bool _e2 = is_finite(d_1);
    if ((!(_e2) || (max(max(a_1.x, a_1.y), a_1.z) <= 0.0))) {
        return -1;
    }
    if (((a_1.x >= a_1.y) && (a_1.x >= a_1.z))) {
        return ((d_1.x >= 0.0) ? 0 : 1);
    }
    if ((a_1.y >= a_1.z)) {
        return ((d_1.y >= 0.0) ? 2 : 3);
    }
    return ((d_1.z >= 0.0) ? 4 : 5);
}

float stored(vec4 u_layout_1, int layer_1, ivec2 texel_1, highp sampler2D atlas_1, highp sampler2DArray table_1) {
    if (((((((layer_1 < 0) || (layer_1 >= 16)) || (texel_1.x < 0)) || (texel_1.y < 0)) || (texel_1.x >= 16384)) || (texel_1.y >= 16384))) {
        return -1.0;
    }
    ivec2 page_1 = (texel_1 / ivec2(128));
    ivec2 inside_1 = (texel_1 - (page_1 * 128));
    vec4 _e34 = texelFetch(table_1, ivec3(page_1, layer_1), 0);
    ivec4 entry_1 = ivec4(ivec4(floor(((_e34 * 255.0) + vec4(0.5)))));
    int place_1 = (entry_1.x + (entry_1.y * 256));
    int columns_1 = int(u_layout_1.x);
    int all_1 = int(u_layout_1.y);
    if (((((((columns_1 < 1) || (all_1 < 1)) || (entry_1.w < 128)) || (entry_1.z != 0)) || (place_1 >= int(u_layout_1.z))) || (place_1 >= (columns_1 * all_1)))) {
        return -1.0;
    }
    int top_1 = (place_1 / columns_1);
    vec4 _e98 = texelFetch(atlas_1, ivec2((((place_1 - columns_1 * (place_1 / columns_1)) * 128) + inside_1.x), ((u_layout_1.w > 0.5) ? (((top_1 * 128) + 127) - inside_1.y) : ((((all_1 - 1) - top_1) * 128) + inside_1.y))), 0);
    float z_1 = _e98.x;
    if (((z_1 >= 0.0) && (z_1 <= 1.0))) {
        return z_1;
    }
    return -1.0;
}

#if defined(NEMI_HW_SHADOW)
vec4 ground_light_buf0_res(Ground corner_1, float open_1, highp sampler2DShadow sun_map_1) {
    float f_1 = 0.0;
    float reach_1 = corner_1.cone.z;
    vec3 _e6 = ground_place(corner_1);
    f_1 = clamp((1.0 - dot(corner_1.uv, corner_1.uv)), 0.0, 1.0);
    if ((corner_1.cone.x > -1.5)) {
        vec3 p_1 = vec3((corner_1.uv.x * reach_1), -(corner_1.way.w), (corner_1.uv.y * reach_1));
        float k_1 = clamp((1.0 - (length(p_1) / reach_1)), 0.0, 1.0);
        float edge_1 = smoothstep(corner_1.cone.x, corner_1.cone.y, dot(normalize(p_1), corner_1.way.xyz));
        f_1 = (((k_1 * sqrt(k_1)) * edge_1) * edge_1);
        float _e57 = f_1;
        if ((((open_1 < 0.0) && (corner_1.from.w > 0.5)) && (_e57 > 0.0))) {
            vec4 _e63 = u0[0];
            vec4 _e68 = u0[1];
            vec4 _e74 = u0[2];
            vec4 _e80 = u0[3];
            vec4 lp_1 = ((((_e63 * _e6.x) + (_e68 * _e6.y)) + (_e74 * _e6.z)) + _e80);
            vec3 q_1 = (lp_1.xyz / vec3(lp_1.w));
            vec4 how_1 = u0[4];
            vec2 at_1 = ((q_1.xy * 0.5) + vec2(0.5));
            vec2 uv_1 = vec2(at_1.x, ((how_1.z > 0.5) ? (1.0 - at_1.y) : at_1.y));
            float d_1 = (((q_1.z * how_1.x) + how_1.y) - 0.0015);
            float t_1 = (how_1.w * 1.5);
            float _e115 = f_1;
            float _e120 = sun_compare(sun_map_1, (uv_1 + vec2(-(t_1), -(t_1))), d_1);
            float _e124 = sun_compare(sun_map_1, (uv_1 + vec2(t_1, -(t_1))), d_1);
            float _e129 = sun_compare(sun_map_1, (uv_1 + vec2(-(t_1), t_1)), d_1);
            float _e133 = sun_compare(sun_map_1, (uv_1 + vec2(t_1, t_1)), d_1);
            f_1 = (_e115 * (0.25 * (((_e120 + _e124) + _e129) + _e133)));
        }
    } else {
        float _e138 = f_1;
        float _e139 = f_1;
        f_1 = (_e138 * _e139);
    }
    if ((open_1 >= 0.0)) {
        float _e143 = f_1;
        f_1 = (_e143 * open_1);
    }
    float _e146 = f_1;
    return vec4((corner_1.light * _e146), 1.0);
}

#endif
#if !defined(NEMI_HW_SHADOW)
vec4 ground_light_buf0_res(Ground corner_1, float open_1, highp sampler2D sun_map_1) {
    float f_1 = 0.0;
    float reach_1 = corner_1.cone.z;
    vec3 _e6 = ground_place(corner_1);
    f_1 = clamp((1.0 - dot(corner_1.uv, corner_1.uv)), 0.0, 1.0);
    if ((corner_1.cone.x > -1.5)) {
        vec3 p_1 = vec3((corner_1.uv.x * reach_1), -(corner_1.way.w), (corner_1.uv.y * reach_1));
        float k_1 = clamp((1.0 - (length(p_1) / reach_1)), 0.0, 1.0);
        float edge_1 = smoothstep(corner_1.cone.x, corner_1.cone.y, dot(normalize(p_1), corner_1.way.xyz));
        f_1 = (((k_1 * sqrt(k_1)) * edge_1) * edge_1);
        float _e57 = f_1;
        if ((((open_1 < 0.0) && (corner_1.from.w > 0.5)) && (_e57 > 0.0))) {
            vec4 _e63 = u0[0];
            vec4 _e68 = u0[1];
            vec4 _e74 = u0[2];
            vec4 _e80 = u0[3];
            vec4 lp_1 = ((((_e63 * _e6.x) + (_e68 * _e6.y)) + (_e74 * _e6.z)) + _e80);
            vec3 q_1 = (lp_1.xyz / vec3(lp_1.w));
            vec4 how_1 = u0[4];
            vec2 at_1 = ((q_1.xy * 0.5) + vec2(0.5));
            vec2 uv_1 = vec2(at_1.x, ((how_1.z > 0.5) ? (1.0 - at_1.y) : at_1.y));
            float d_1 = (((q_1.z * how_1.x) + how_1.y) - 0.0015);
            float t_1 = (how_1.w * 1.5);
            float _e115 = f_1;
            float _e120 = sun_compare(sun_map_1, (uv_1 + vec2(-(t_1), -(t_1))), d_1);
            float _e124 = sun_compare(sun_map_1, (uv_1 + vec2(t_1, -(t_1))), d_1);
            float _e129 = sun_compare(sun_map_1, (uv_1 + vec2(-(t_1), t_1)), d_1);
            float _e133 = sun_compare(sun_map_1, (uv_1 + vec2(t_1, t_1)), d_1);
            f_1 = (_e115 * (0.25 * (((_e120 + _e124) + _e129) + _e133)));
        }
    } else {
        float _e138 = f_1;
        float _e139 = f_1;
        f_1 = (_e138 * _e139);
    }
    if ((open_1 >= 0.0)) {
        float _e143 = f_1;
        f_1 = (_e143 * open_1);
    }
    float _e146 = f_1;
    return vec4((corner_1.light * _e146), 1.0);
}

#endif
S2_Seen seen_from_buf1_(int side_1, vec3 d_1) {
    bool local_1 = false;
    vec4 lens_1 = u0[(side_1 + 3)];
    vec4 _e11 = u0[(side_1 + 2)];
    float z_1 = dot(_e11.xyz, d_1);
    S2_Seen none_1 = S2_Seen(vec2(0.0), -1.0);
    if (!((lens_1.w < 0.0))) {
        local_1 = !((((((z_1 >= lens_1.x) && (z_1 <= lens_1.y)) && (lens_1.x > 0.0)) && (lens_1.y > lens_1.x)) && (lens_1.z > 0.0)));
    } else {
        local_1 = true;
    }
    bool _e43 = local_1;
    if (_e43) {
        return none_1;
    }
    vec4 _e46 = u0[side_1];
    vec4 _e53 = u0[(side_1 + 1)];
    vec2 uv_1 = (((vec2(dot(_e46.xyz, d_1), dot(_e53.xyz, d_1)) / vec2((z_1 * lens_1.z))) * 0.5) + vec2(0.5));
    float depth_1 = ((lens_1.y / (lens_1.y - lens_1.x)) * (1.0 - (lens_1.x / z_1)));
    bool _e77 = is_finite(vec3(uv_1, depth_1));
    if (!(_e77)) {
        return none_1;
    }
    return S2_Seen(uv_1, max(depth_1, 0.0));
}

float visible_buf2_(int first_1, vec3 place_1, float bias_1, highp sampler2D atlas_1, highp sampler2DArray table_1) {
    bool local_1 = false;
    int side_1 = 0;
    float result_1 = 0.0;
    float weight_1 = 0.0;
    int y_1 = -1;
    int x_1 = 0;
    ivec2 tap_1 = ivec2(0);
    int target_1 = 0;
    float compare_1 = 0.0;
    vec4 lamp_1 = u0[first_1];
    vec4 u_layout_1 = u0[(first_1 + 1)];
    if (!(((lamp_1.w != 1.0) && (lamp_1.w != 2.0)))) {
        bool _e23 = is_finite(place_1);
        local_1 = !(_e23);
    } else {
        local_1 = true;
    }
    bool _e26 = local_1;
    if ((_e26 || !(((bias_1 >= 0.0) && (bias_1 <= 0.05))))) {
        return -1.0;
    }
    vec3 delta_1 = (place_1 - lamp_1.xyz);
    bool everywhere_1 = (lamp_1.w == 2.0);
    if (everywhere_1) {
        int _e42 = side_of(delta_1);
        side_1 = _e42;
    }
    int _e43 = side_1;
    if ((_e43 < 0)) {
        return -1.0;
    }
    int _e49 = side_1;
    int from_1 = ((first_1 + 2) + (_e49 * 4));
    S2_Seen _e53 = seen_from_buf1_(from_1, delta_1);
    if ((((((_e53.depth < 0.0) || (_e53.uv.x < 0.0)) || (_e53.uv.y < 0.0)) || (_e53.uv.x > 1.0)) || (_e53.uv.y > 1.0))) {
        return -1.0;
    }
    float radius_1 = length(delta_1);
    vec2 middle_1 = ((_e53.uv * 16384.0) - vec2(0.5));
    ivec2 base_1 = ivec2(ivec2(floor(middle_1)));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e226 = y_1;
            y_1 = (_e226 + 1);
        }
        loop_init_1 = false;
        int _e95 = y_1;
        if ((_e95 < 3)) {
        } else {
            break;
        }
        {
            x_1 = -1;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e223 = x_1;
                    x_1 = (_e223 + 1);
                }
                loop_init_2 = false;
                int _e100 = x_1;
                if ((_e100 < 3)) {
                } else {
                    break;
                }
                {
                    int _e102 = x_1;
                    int _e103 = y_1;
                    tap_1 = (base_1 + ivec2(_e102, _e103));
                    ivec2 _e109 = tap_1;
                    vec2 w_1 = max(vec2(0.0), (vec2(2.0) - abs((vec2(vec2(_e109)) - middle_1))));
                    float a_1 = (w_1.x * w_1.y);
                    if ((a_1 <= 0.0)) {
                        continue;
                    }
                    target_1 = from_1;
                    compare_1 = _e53.depth;
                    if (everywhere_1) {
                        ivec2 _e126 = tap_1;
                        vec2 q_1 = (((2.0 * (vec2(vec2(_e126)) + vec2(0.5))) / vec2(16384.0)) - vec2(1.0));
                        vec4 _e144 = u0[(from_1 + 2)];
                        vec4 _e148 = u0[from_1];
                        vec4 _e157 = u0[(from_1 + 1)];
                        vec3 ray_1 = ((_e144.xyz + (_e148.xyz * q_1.x)) + (_e157.xyz * q_1.y));
                        int _e162 = side_of(ray_1);
                        if ((_e162 < 0)) {
                            return -1.0;
                        }
                        target_1 = ((first_1 + 2) + (_e162 * 4));
)"
R"(                        int _e171 = target_1;
                        S2_Seen _e174 = seen_from_buf1_(_e171, (normalize(ray_1) * radius_1));
                        if ((_e174.depth < 0.0)) {
                            return -1.0;
                        }
                        compare_1 = _e174.depth;
                        int _e180 = target_1;
                        if ((_e180 != from_1)) {
                            tap_1 = ivec2(ivec2(clamp((_e174.uv * 16384.0), vec2(0.0), vec2(16383.0))));
                        }
                    }
                    int _e193 = target_1;
                    float _e198 = u0[(_e193 + 3)].w;
                    ivec2 _e200 = tap_1;
                    float _e201 = stored(u_layout_1, int(_e198), _e200, atlas_1, table_1);
                    float _e204 = compare_1;
                    float _e207 = compare_1;
                    if (((_e201 < 0.0) || !(((_e204 >= 0.0) && (_e207 <= 1.0))))) {
                        return -1.0;
                    }
                    float _e214 = result_1;
                    float _e215 = compare_1;
                    result_1 = (_e214 + (step((_e215 - bias_1), _e201) * a_1));
                    float _e220 = weight_1;
                    weight_1 = (_e220 + a_1);
                }
            }
        }
    }
    float _e228 = weight_1;
    if ((_e228 > 0.0)) {
        float _e231 = result_1;
        float _e232 = weight_1;
        return (_e231 / _e232);
    }
    return -1.0;
}

void main() {
    Ground corner_1 = Ground(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float open_1 = -1.0;
    if ((dot(corner_1.uv, corner_1.uv) < 1.0)) {
        vec3 _e9 = ground_place(corner_1);
        float _e13 = visible_buf2_(5, _e9, 0.0, tex1, tex2);
        open_1 = _e13;
    }
    float _e14 = open_1;
    vec4 _e17 = ground_light_buf0_res(corner_1, _e14, tex0);
    _fs2p_location0 = _e17;
    return;
}

)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Ground {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float3 light [[user(locn1)]];
    float4 way [[user(locn2)]];
    float4 cone [[user(locn3)]];
    float4 from [[user(locn4)]];
};

struct S2_Seen {
    float2 uv;
    float depth;
};

struct ground_vertex_in {
    float2 at [[attribute(0)]];
    float2 uv [[attribute(1)]];
    float4 light [[attribute(2)]];
    float4 way [[attribute(3)]];
    float4 cone [[attribute(4)]];
    float4 from [[attribute(5)]];
};

vertex Ground vs_main(ground_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    float2 uv = in_.uv;
    float4 light = in_.light;
    float4 way = in_.way;
    float4 cone = in_.cone;
    float4 from = in_.from;
    return Ground{float4(at, 0.0f, 1.0f), uv, light.xyz, way, cone, from};
}

inline __attribute__((always_inline)) float3 ground_place(Ground corner) {
    return float3(corner.from.x + corner.uv.x * corner.cone.z, corner.from.z + 0.05f, corner.from.y + corner.uv.y * corner.cone.z);
}

inline __attribute__((always_inline)) float sun_depth(texture2d<float> sun_map, float2 uv) {
    int2 all_ = int2(int(sun_map.get_width()), int(sun_map.get_height()));
    return sun_map.read(uint2(clamp(int2(int2(floor(uv * float2(float2(all_))))), int2(0), all_ - 1))).x;
}

inline __attribute__((always_inline)) float compared(texture2d<float> sun_map, float2 uv, float depth) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float2 base = (floor(p) + 0.5f) / all_;
    float2 t = 1.0f / all_;
    return mix(mix(step(depth, sun_depth(sun_map, base)), step(depth, sun_depth(sun_map, base + float2(t.x, 0.0f))), f.x), mix(step(depth, sun_depth(sun_map, base + float2(0.0f, t.y))), step(depth, sun_depth(sun_map, base + t)), f.x), f.y);
}

inline __attribute__((always_inline)) float sun_compare(texture2d<float> sun_map, float2 uv, float depth) {
    return compared(sun_map, uv, depth);
}

inline __attribute__((always_inline)) float4 ground_light_buf0(Ground corner, float open, constant float4* rows, texture2d<float> sun_map) {
    float reach = corner.cone.z;
    float3 place = ground_place(corner);
    float f = clamp(1.0f - dot(corner.uv, corner.uv), 0.0f, 1.0f);
    if (corner.cone.x > (-1.5f)) {
        float3 p = float3(corner.uv.x * reach, -corner.way.w, corner.uv.y * reach);
        float k = clamp(1.0f - length(p) / reach, 0.0f, 1.0f);
        float edge = smoothstep(corner.cone.x, corner.cone.y, dot(normalize(p), corner.way.xyz));
        f = k * sqrt(k) * edge * edge;
        if (((open < 0.0f) && (corner.from.w > 0.5f)) && (f > 0.0f)) {
            float4 lp = rows[0] * place.x + rows[1] * place.y + rows[2] * place.z + rows[3];
            float3 q = lp.xyz / lp.w;
            float4 how = rows[4];
            float2 at = q.xy * 0.5f + 0.5f;
            float2 uv = float2(at.x, select(at.y, 1.0f - at.y, how.z > 0.5f));
            float d = q.z * how.x + how.y - 0.0015f;
            float t = how.w * 1.5f;
            f *= 0.25f * (sun_compare(sun_map, uv + float2(-t, -t), d) + sun_compare(sun_map, uv + float2(t, -t), d) + sun_compare(sun_map, uv + float2(-t, t), d) + sun_compare(sun_map, uv + float2(t, t), d));
        }
    } else {
        f *= f;
    }
    if (open >= 0.0f) {
        f *= open;
    }
    return float4(corner.light * f, 1.0f);
}

inline __attribute__((always_inline)) bool is_finite(float3 v) {
    return max(max(abs(v.x), abs(v.y)), abs(v.z)) <= 3.4e38f;
}

inline __attribute__((always_inline)) int side_of(float3 d) {
    float3 a = abs(d);
    if ((!is_finite(d)) || (max(max(a.x, a.y), a.z) <= 0.0f)) {
        return -1;
    }
    if ((a.x >= a.y) && (a.x >= a.z)) {
        return select(1, 0, d.x >= 0.0f);
    }
    if (a.y >= a.z) {
        return select(3, 2, d.y >= 0.0f);
    }
    return select(5, 4, d.z >= 0.0f);
}

inline __attribute__((always_inline)) float stored(float4 layout, int layer, int2 texel, texture2d<float> atlas, texture2d_array<float> table) {
    if ((((((layer < 0) || (layer >= 16)) || (texel.x < 0)) || (texel.y < 0)) || (texel.x >= 16384)) || (texel.y >= 16384)) {
        return -1.0f;
    }
    int2 page = texel / 128;
    int2 inside = texel - page * 128;
    int4 entry = int4(int4(floor(table.read(uint2(page), uint(layer)) * 255.0f + 0.5f)));
    int place = entry.x + entry.y * 256;
    int columns = int(layout.x);
    int all_ = int(layout.y);
    if ((((((columns < 1) || (all_ < 1)) || (entry.w < 128)) || (entry.z != 0)) || (place >= int(layout.z))) || (place >= columns * all_)) {
        return -1.0f;
    }
    int top = place / columns;
    float z = atlas.read(uint2(int2((place % columns) * 128 + inside.x, select((all_ - 1 - top) * 128 + inside.y, top * 128 + 127 - inside.y, layout.w > 0.5f)))).x;
    if ((z >= 0.0f) && (z <= 1.0f)) {
        return z;
    }
    return -1.0f;
}

inline __attribute__((always_inline)) float4 ground_light_buf0_res(Ground corner, float open, constant float4* rows, texture2d<float> sun_map) {
    float reach = corner.cone.z;
    float3 place = ground_place(corner);
    float f = clamp(1.0f - dot(corner.uv, corner.uv), 0.0f, 1.0f);
    if (corner.cone.x > (-1.5f)) {
        float3 p = float3(corner.uv.x * reach, -corner.way.w, corner.uv.y * reach);
        float k = clamp(1.0f - length(p) / reach, 0.0f, 1.0f);
        float edge = smoothstep(corner.cone.x, corner.cone.y, dot(normalize(p), corner.way.xyz));
        f = k * sqrt(k) * edge * edge;
        if (((open < 0.0f) && (corner.from.w > 0.5f)) && (f > 0.0f)) {
            float4 lp = rows[0] * place.x + rows[1] * place.y + rows[2] * place.z + rows[3];
            float3 q = lp.xyz / lp.w;
            float4 how = rows[4];
            float2 at = q.xy * 0.5f + 0.5f;
            float2 uv = float2(at.x, select(at.y, 1.0f - at.y, how.z > 0.5f));
            float d = q.z * how.x + how.y - 0.0015f;
            float t = how.w * 1.5f;
            f *= 0.25f * (sun_compare(sun_map, uv + float2(-t, -t), d) + sun_compare(sun_map, uv + float2(t, -t), d) + sun_compare(sun_map, uv + float2(-t, t), d) + sun_compare(sun_map, uv + float2(t, t), d));
        }
    } else {
        f *= f;
    }
    if (open >= 0.0f) {
        f *= open;
    }
    return float4(corner.light * f, 1.0f);
}

inline __attribute__((always_inline)) S2_Seen seen_from_buf1(constant float4* rows, int side, float3 d) {
    float4 lens = rows[side + 3];
    float z = dot(rows[side + 2].xyz, d);
    S2_Seen none = S2_Seen{float2(0.0f), -1.0f};
    if ((lens.w < 0.0f) || (!(((((z >= lens.x) && (z <= lens.y)) && (lens.x > 0.0f)) && (lens.y > lens.x)) && (lens.z > 0.0f)))) {
        return none;
    }
    float2 uv = float2(dot(rows[side].xyz, d), dot(rows[side + 1].xyz, d)) / (z * lens.z) * 0.5f + 0.5f;
    float depth = lens.y / (lens.y - lens.x) * (1.0f - lens.x / z);
    if (!is_finite(float3(uv, depth))) {
        return none;
    }
    return S2_Seen{uv, max(depth, 0.0f)};
}

inline __attribute__((always_inline)) float visible_buf2(constant float4* rows, int first, float3 place, float bias_, texture2d<float> atlas, texture2d_array<float> table) {
    float4 lamp = rows[first];
    float4 layout = rows[first + 1];
    if ((((lamp.w != 1.0f) && (lamp.w != 2.0f)) || (!is_finite(place))) || (!((bias_ >= 0.0f) && (bias_ <= 0.05f)))) {
        return -1.0f;
    }
    float3 delta = place - lamp.xyz;
    bool everywhere = lamp.w == 2.0f;
    int side = 0;
    if (everywhere) {
        side = side_of(delta);
    }
    if (side < 0) {
        return -1.0f;
    }
    int from = first + 2 + side * 4;
    S2_Seen seen = seen_from_buf1(rows, from, delta);
    if (((((seen.depth < 0.0f) || (seen.uv.x < 0.0f)) || (seen.uv.y < 0.0f)) || (seen.uv.x > 1.0f)) || (seen.uv.y > 1.0f)) {
        return -1.0f;
    }
    float radius = length(delta);
    float2 middle = seen.uv * 16384.0f - 0.5f;
    int2 base = int2(int2(floor(middle)));
    float result = float(0.0f);
    float weight = float(0.0f);
    for (int y = (-1), y_end1 = 3; y < y_end1; y++) {
        for (int x = (-1), x_end2 = 3; x < x_end2; x++) {
            int2 tap = base + int2(x, y);
            float2 w = max(float2(0.0f), 2.0f - abs(float2(float2(tap)) - middle));
            float a = w.x * w.y;
            if (a <= 0.0f) {
                continue;
            }
            int target = from;
            float compare = seen.depth;
            if (everywhere) {
                float2 q = 2.0f * (float2(float2(tap)) + 0.5f) / 16384.0f - 1.0f;
                float3 ray = rows[from + 2].xyz + rows[from].xyz * q.x + rows[from + 1].xyz * q.y;
                int next = side_of(ray);
                if (next < 0) {
                    return -1.0f;
                }
                target = first + 2 + next * 4;
                S2_Seen there = seen_from_buf1(rows, target, normalize(ray) * radius);
                if (there.depth < 0.0f) {
                    return -1.0f;
                }
                compare = there.depth;
                if (target != from) {
                    tap = int2(int2(clamp(there.uv * 16384.0f, float2(0.0f), float2(16383.0f))));
                }
            }
            float depth = stored(layout, int(rows[target + 3].w), tap, atlas, table);
            if ((depth < 0.0f) || (!((compare >= 0.0f) && (compare <= 1.0f)))) {
                return -1.0f;
            }
            result += step(compare - bias_, depth) * a;
            weight += a;
        }
    }
    if (weight > 0.0f) {
        return result / weight;
    }
    return -1.0f;
}

fragment float4 fs_main(Ground corner [[stage_in]], constant float4* rows [[buffer(1)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> atlas [[texture(1)]], texture2d_array<float> table [[texture(2)]]) {
    float open = float(-1.0f);
    if (dot(corner.uv, corner.uv) < 1.0f) {
        open = visible_buf2(rows, 5, ground_place(corner), 0.0f, atlas, table);
    }
    return ground_light_buf0_res(corner, open, rows, sun_map);
}

#if NEMI_HDR
inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float4 shown(float4 c) {
    {
        return float4(from_srgb(c.xyz), c.w);
    }
}

#endif
#if !NEMI_HDR
inline __attribute__((always_inline)) float4 shown(float4 c) {
    return c;
}

#endif
)");

} // namespace ground_pages

namespace glow {

inline constexpr const char* kVertex = R"(
struct Quad {
    vec4 position;
    vec2 uv;
    vec4 light;
};

layout(std140) uniform U0 { mat4x4 u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec2 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
smooth out vec2 _vs2fs_location0;
smooth out vec4 _vs2fs_location1;

void main() {
    vec3 at_1 = _p2vs_location0;
    vec2 uv_1 = _p2vs_location1;
    vec4 light_1 = _p2vs_location2;
    mat4x4 _e4 = u0;
    Quad _tmp_return = Quad((_e4 * vec4(at_1, 1.0)), uv_1, light_1);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.light;
    return;
}

)";

inline constexpr const char* kFragment = R"(
struct Quad {
    vec4 position;
    vec2 uv;
    vec4 light;
};

smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

#if NEMI_HDR
vec4 shown(vec4 c_1) {
    {
        vec3 display_1 = c_1.xyz;
        vec3 c_2 = max(display_1, vec3(0.0));
        vec3 low_1 = (c_2 / vec3(12.92));
        vec3 high_1 = pow(((c_2 + vec3(0.055)) / vec3(1.055)), vec3(2.4));
        return vec4(vec3(((c_2.x <= 0.04045) ? low_1.x : high_1.x), ((c_2.y <= 0.04045) ? low_1.y : high_1.y), ((c_2.z <= 0.04045) ? low_1.z : high_1.z)), c_1.w);
    }
}

#endif
#if !NEMI_HDR
vec4 shown(vec4 c_1) {
    return c_1;
}

#endif
void main() {
    Quad corner_1 = Quad(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    float d_1 = dot(corner_1.uv, corner_1.uv);
    float f_1 = clamp((1.0 - d_1), 0.0, 1.0);
    float g_1 = (((f_1 * f_1) * 0.55) + (exp((-(d_1) * 18.0)) * 0.6));
    vec4 _e27 = shown(vec4((corner_1.light.xyz * (g_1 * corner_1.light.w)), 1.0));
    _fs2p_location0 = _e27;
    return;
}

)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Ground {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float3 light [[user(locn1)]];
    float4 way [[user(locn2)]];
    float4 cone [[user(locn3)]];
    float4 from [[user(locn4)]];
};

struct S2_Seen {
    float2 uv;
    float depth;
};

struct Quad {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float4 light [[user(locn1)]];
};

inline __attribute__((always_inline)) float3 ground_place(Ground corner) {
    return float3(corner.from.x + corner.uv.x * corner.cone.z, corner.from.z + 0.05f, corner.from.y + corner.uv.y * corner.cone.z);
}

inline __attribute__((always_inline)) float sun_depth(texture2d<float> sun_map, float2 uv) {
    int2 all_ = int2(int(sun_map.get_width()), int(sun_map.get_height()));
    return sun_map.read(uint2(clamp(int2(int2(floor(uv * float2(float2(all_))))), int2(0), all_ - 1))).x;
}

inline __attribute__((always_inline)) float compared(texture2d<float> sun_map, float2 uv, float depth) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float2 base = (floor(p) + 0.5f) / all_;
    float2 t = 1.0f / all_;
    return mix(mix(step(depth, sun_depth(sun_map, base)), step(depth, sun_depth(sun_map, base + float2(t.x, 0.0f))), f.x), mix(step(depth, sun_depth(sun_map, base + float2(0.0f, t.y))), step(depth, sun_depth(sun_map, base + t)), f.x), f.y);
}

inline __attribute__((always_inline)) float sun_compare(texture2d<float> sun_map, float2 uv, float depth) {
    return compared(sun_map, uv, depth);
}

inline __attribute__((always_inline)) float4 ground_light_buf0(Ground corner, float open, constant float4* rows, texture2d<float> sun_map) {
    float reach = corner.cone.z;
    float3 place = ground_place(corner);
    float f = clamp(1.0f - dot(corner.uv, corner.uv), 0.0f, 1.0f);
    if (corner.cone.x > (-1.5f)) {
        float3 p = float3(corner.uv.x * reach, -corner.way.w, corner.uv.y * reach);
        float k = clamp(1.0f - length(p) / reach, 0.0f, 1.0f);
        float edge = smoothstep(corner.cone.x, corner.cone.y, dot(normalize(p), corner.way.xyz));
        f = k * sqrt(k) * edge * edge;
        if (((open < 0.0f) && (corner.from.w > 0.5f)) && (f > 0.0f)) {
            float4 lp = rows[0] * place.x + rows[1] * place.y + rows[2] * place.z + rows[3];
            float3 q = lp.xyz / lp.w;
            float4 how = rows[4];
            float2 at = q.xy * 0.5f + 0.5f;
            float2 uv = float2(at.x, select(at.y, 1.0f - at.y, how.z > 0.5f));
            float d = q.z * how.x + how.y - 0.0015f;
            float t = how.w * 1.5f;
            f *= 0.25f * (sun_compare(sun_map, uv + float2(-t, -t), d) + sun_compare(sun_map, uv + float2(t, -t), d) + sun_compare(sun_map, uv + float2(-t, t), d) + sun_compare(sun_map, uv + float2(t, t), d));
        }
    } else {
        f *= f;
    }
    if (open >= 0.0f) {
        f *= open;
    }
    return float4(corner.light * f, 1.0f);
}

inline __attribute__((always_inline)) bool is_finite(float3 v) {
    return max(max(abs(v.x), abs(v.y)), abs(v.z)) <= 3.4e38f;
}

inline __attribute__((always_inline)) int side_of(float3 d) {
    float3 a = abs(d);
    if ((!is_finite(d)) || (max(max(a.x, a.y), a.z) <= 0.0f)) {
        return -1;
    }
    if ((a.x >= a.y) && (a.x >= a.z)) {
        return select(1, 0, d.x >= 0.0f);
    }
    if (a.y >= a.z) {
        return select(3, 2, d.y >= 0.0f);
    }
    return select(5, 4, d.z >= 0.0f);
}

inline __attribute__((always_inline)) float stored(float4 layout, int layer, int2 texel, texture2d<float> atlas, texture2d_array<float> table) {
    if ((((((layer < 0) || (layer >= 16)) || (texel.x < 0)) || (texel.y < 0)) || (texel.x >= 16384)) || (texel.y >= 16384)) {
        return -1.0f;
    }
    int2 page = texel / 128;
    int2 inside = texel - page * 128;
    int4 entry = int4(int4(floor(table.read(uint2(page), uint(layer)) * 255.0f + 0.5f)));
    int place = entry.x + entry.y * 256;
    int columns = int(layout.x);
    int all_ = int(layout.y);
    if ((((((columns < 1) || (all_ < 1)) || (entry.w < 128)) || (entry.z != 0)) || (place >= int(layout.z))) || (place >= columns * all_)) {
        return -1.0f;
    }
    int top = place / columns;
    float z = atlas.read(uint2(int2((place % columns) * 128 + inside.x, select((all_ - 1 - top) * 128 + inside.y, top * 128 + 127 - inside.y, layout.w > 0.5f)))).x;
    if ((z >= 0.0f) && (z <= 1.0f)) {
        return z;
    }
    return -1.0f;
}

inline __attribute__((always_inline)) float4 ground_light_buf0_res(Ground corner, float open, constant float4* rows, texture2d<float> sun_map) {
    float reach = corner.cone.z;
    float3 place = ground_place(corner);
    float f = clamp(1.0f - dot(corner.uv, corner.uv), 0.0f, 1.0f);
    if (corner.cone.x > (-1.5f)) {
        float3 p = float3(corner.uv.x * reach, -corner.way.w, corner.uv.y * reach);
        float k = clamp(1.0f - length(p) / reach, 0.0f, 1.0f);
        float edge = smoothstep(corner.cone.x, corner.cone.y, dot(normalize(p), corner.way.xyz));
        f = k * sqrt(k) * edge * edge;
        if (((open < 0.0f) && (corner.from.w > 0.5f)) && (f > 0.0f)) {
            float4 lp = rows[0] * place.x + rows[1] * place.y + rows[2] * place.z + rows[3];
            float3 q = lp.xyz / lp.w;
            float4 how = rows[4];
            float2 at = q.xy * 0.5f + 0.5f;
            float2 uv = float2(at.x, select(at.y, 1.0f - at.y, how.z > 0.5f));
            float d = q.z * how.x + how.y - 0.0015f;
            float t = how.w * 1.5f;
            f *= 0.25f * (sun_compare(sun_map, uv + float2(-t, -t), d) + sun_compare(sun_map, uv + float2(t, -t), d) + sun_compare(sun_map, uv + float2(-t, t), d) + sun_compare(sun_map, uv + float2(t, t), d));
        }
    } else {
        f *= f;
    }
    if (open >= 0.0f) {
        f *= open;
    }
    return float4(corner.light * f, 1.0f);
}

inline __attribute__((always_inline)) S2_Seen seen_from_buf1(constant float4* rows, int side, float3 d) {
    float4 lens = rows[side + 3];
    float z = dot(rows[side + 2].xyz, d);
    S2_Seen none = S2_Seen{float2(0.0f), -1.0f};
    if ((lens.w < 0.0f) || (!(((((z >= lens.x) && (z <= lens.y)) && (lens.x > 0.0f)) && (lens.y > lens.x)) && (lens.z > 0.0f)))) {
        return none;
    }
    float2 uv = float2(dot(rows[side].xyz, d), dot(rows[side + 1].xyz, d)) / (z * lens.z) * 0.5f + 0.5f;
    float depth = lens.y / (lens.y - lens.x) * (1.0f - lens.x / z);
    if (!is_finite(float3(uv, depth))) {
        return none;
    }
    return S2_Seen{uv, max(depth, 0.0f)};
}

inline __attribute__((always_inline)) float visible_buf2(constant float4* rows, int first, float3 place, float bias_, texture2d<float> atlas, texture2d_array<float> table) {
    float4 lamp = rows[first];
    float4 layout = rows[first + 1];
    if ((((lamp.w != 1.0f) && (lamp.w != 2.0f)) || (!is_finite(place))) || (!((bias_ >= 0.0f) && (bias_ <= 0.05f)))) {
        return -1.0f;
    }
    float3 delta = place - lamp.xyz;
    bool everywhere = lamp.w == 2.0f;
    int side = 0;
    if (everywhere) {
        side = side_of(delta);
    }
    if (side < 0) {
        return -1.0f;
    }
    int from = first + 2 + side * 4;
    S2_Seen seen = seen_from_buf1(rows, from, delta);
    if (((((seen.depth < 0.0f) || (seen.uv.x < 0.0f)) || (seen.uv.y < 0.0f)) || (seen.uv.x > 1.0f)) || (seen.uv.y > 1.0f)) {
        return -1.0f;
    }
    float radius = length(delta);
    float2 middle = seen.uv * 16384.0f - 0.5f;
    int2 base = int2(int2(floor(middle)));
    float result = float(0.0f);
    float weight = float(0.0f);
    for (int y = (-1), y_end1 = 3; y < y_end1; y++) {
        for (int x = (-1), x_end2 = 3; x < x_end2; x++) {
            int2 tap = base + int2(x, y);
            float2 w = max(float2(0.0f), 2.0f - abs(float2(float2(tap)) - middle));
            float a = w.x * w.y;
            if (a <= 0.0f) {
                continue;
            }
            int target = from;
            float compare = seen.depth;
            if (everywhere) {
                float2 q = 2.0f * (float2(float2(tap)) + 0.5f) / 16384.0f - 1.0f;
                float3 ray = rows[from + 2].xyz + rows[from].xyz * q.x + rows[from + 1].xyz * q.y;
                int next = side_of(ray);
                if (next < 0) {
                    return -1.0f;
                }
                target = first + 2 + next * 4;
                S2_Seen there = seen_from_buf1(rows, target, normalize(ray) * radius);
                if (there.depth < 0.0f) {
                    return -1.0f;
                }
                compare = there.depth;
                if (target != from) {
                    tap = int2(int2(clamp(there.uv * 16384.0f, float2(0.0f), float2(16383.0f))));
                }
            }
            float depth = stored(layout, int(rows[target + 3].w), tap, atlas, table);
            if ((depth < 0.0f) || (!((compare >= 0.0f) && (compare <= 1.0f)))) {
                return -1.0f;
            }
            result += step(compare - bias_, depth) * a;
            weight += a;
        }
    }
    if (weight > 0.0f) {
        return result / weight;
    }
    return -1.0f;
}

struct quad_vertex_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(1)]];
    float4 light [[attribute(2)]];
};

vertex Quad vs_main(quad_vertex_in in_ [[stage_in]], constant float4x4& view_projection [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    float4 light = in_.light;
    return Quad{view_projection * float4(at, 1.0f), uv, light};
}

#if NEMI_HDR
inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float4 shown(float4 c) {
    {
        return float4(from_srgb(c.xyz), c.w);
    }
}

#endif
#if !NEMI_HDR
inline __attribute__((always_inline)) float4 shown(float4 c) {
    return c;
}

#endif
fragment float4 fs_main(Quad corner [[stage_in]]) {
    float d2 = dot(corner.uv, corner.uv);
    float f = clamp(1.0f - d2, 0.0f, 1.0f);
    float g = f * f * 0.55f + exp((-d2) * 18.0f) * 0.6f;
    return shown(float4(corner.light.xyz * (g * corner.light.w), 1.0f));
}

)");

} // namespace glow

namespace contact {

inline constexpr const char* kVertex = R"(
struct Quad {
    vec4 position;
    vec2 uv;
    vec4 light;
};

layout(std140) uniform U0 { mat4x4 u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec2 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
smooth out vec2 _vs2fs_location0;
smooth out vec4 _vs2fs_location1;

void main() {
    vec3 at_1 = _p2vs_location0;
    vec2 uv_1 = _p2vs_location1;
    vec4 light_1 = _p2vs_location2;
    mat4x4 _e4 = u0;
    Quad _tmp_return = Quad((_e4 * vec4(at_1, 1.0)), uv_1, light_1);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.light;
    return;
}

)";

inline constexpr const char* kFragment = R"(
struct Quad {
    vec4 position;
    vec2 uv;
    vec4 light;
};

smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    Quad corner_1 = Quad(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    float f_1 = 0.0;
    float d_1 = dot(corner_1.uv, corner_1.uv);
    vec2 a_1 = abs(corner_1.uv);
    f_1 = clamp((1.0 - d_1), 0.0, 1.0);
    if ((corner_1.light.x < 0.5)) {
        float _e16 = f_1;
        float _e17 = f_1;
        f_1 = (_e16 * _e17);
    } else {
        f_1 = ((1.0 - smoothstep((1.0 - corner_1.light.y), 1.0, max(a_1.x, a_1.y))) * (1.0 - ((0.35 * d_1) * 0.5)));
    }
    float _e37 = f_1;
    _fs2p_location0 = vec4(0.0, 0.0, 0.0, (_e37 * corner_1.light.w));
    return;
}

)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Ground {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float3 light [[user(locn1)]];
    float4 way [[user(locn2)]];
    float4 cone [[user(locn3)]];
    float4 from [[user(locn4)]];
};

struct S2_Seen {
    float2 uv;
    float depth;
};

struct Quad {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float4 light [[user(locn1)]];
};

inline __attribute__((always_inline)) float3 ground_place(Ground corner) {
    return float3(corner.from.x + corner.uv.x * corner.cone.z, corner.from.z + 0.05f, corner.from.y + corner.uv.y * corner.cone.z);
}

inline __attribute__((always_inline)) float sun_depth(texture2d<float> sun_map, float2 uv) {
    int2 all_ = int2(int(sun_map.get_width()), int(sun_map.get_height()));
    return sun_map.read(uint2(clamp(int2(int2(floor(uv * float2(float2(all_))))), int2(0), all_ - 1))).x;
}

inline __attribute__((always_inline)) float compared(texture2d<float> sun_map, float2 uv, float depth) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float2 base = (floor(p) + 0.5f) / all_;
    float2 t = 1.0f / all_;
    return mix(mix(step(depth, sun_depth(sun_map, base)), step(depth, sun_depth(sun_map, base + float2(t.x, 0.0f))), f.x), mix(step(depth, sun_depth(sun_map, base + float2(0.0f, t.y))), step(depth, sun_depth(sun_map, base + t)), f.x), f.y);
}

inline __attribute__((always_inline)) float sun_compare(texture2d<float> sun_map, float2 uv, float depth) {
    return compared(sun_map, uv, depth);
}

inline __attribute__((always_inline)) float4 ground_light_buf0(Ground corner, float open, constant float4* rows, texture2d<float> sun_map) {
    float reach = corner.cone.z;
    float3 place = ground_place(corner);
    float f = clamp(1.0f - dot(corner.uv, corner.uv), 0.0f, 1.0f);
    if (corner.cone.x > (-1.5f)) {
        float3 p = float3(corner.uv.x * reach, -corner.way.w, corner.uv.y * reach);
        float k = clamp(1.0f - length(p) / reach, 0.0f, 1.0f);
        float edge = smoothstep(corner.cone.x, corner.cone.y, dot(normalize(p), corner.way.xyz));
        f = k * sqrt(k) * edge * edge;
        if (((open < 0.0f) && (corner.from.w > 0.5f)) && (f > 0.0f)) {
            float4 lp = rows[0] * place.x + rows[1] * place.y + rows[2] * place.z + rows[3];
            float3 q = lp.xyz / lp.w;
            float4 how = rows[4];
            float2 at = q.xy * 0.5f + 0.5f;
            float2 uv = float2(at.x, select(at.y, 1.0f - at.y, how.z > 0.5f));
            float d = q.z * how.x + how.y - 0.0015f;
            float t = how.w * 1.5f;
            f *= 0.25f * (sun_compare(sun_map, uv + float2(-t, -t), d) + sun_compare(sun_map, uv + float2(t, -t), d) + sun_compare(sun_map, uv + float2(-t, t), d) + sun_compare(sun_map, uv + float2(t, t), d));
        }
    } else {
        f *= f;
    }
    if (open >= 0.0f) {
        f *= open;
    }
    return float4(corner.light * f, 1.0f);
}

inline __attribute__((always_inline)) bool is_finite(float3 v) {
    return max(max(abs(v.x), abs(v.y)), abs(v.z)) <= 3.4e38f;
}

inline __attribute__((always_inline)) int side_of(float3 d) {
    float3 a = abs(d);
    if ((!is_finite(d)) || (max(max(a.x, a.y), a.z) <= 0.0f)) {
        return -1;
    }
    if ((a.x >= a.y) && (a.x >= a.z)) {
        return select(1, 0, d.x >= 0.0f);
    }
    if (a.y >= a.z) {
        return select(3, 2, d.y >= 0.0f);
    }
    return select(5, 4, d.z >= 0.0f);
}

inline __attribute__((always_inline)) float stored(float4 layout, int layer, int2 texel, texture2d<float> atlas, texture2d_array<float> table) {
    if ((((((layer < 0) || (layer >= 16)) || (texel.x < 0)) || (texel.y < 0)) || (texel.x >= 16384)) || (texel.y >= 16384)) {
        return -1.0f;
    }
    int2 page = texel / 128;
    int2 inside = texel - page * 128;
    int4 entry = int4(int4(floor(table.read(uint2(page), uint(layer)) * 255.0f + 0.5f)));
    int place = entry.x + entry.y * 256;
    int columns = int(layout.x);
    int all_ = int(layout.y);
    if ((((((columns < 1) || (all_ < 1)) || (entry.w < 128)) || (entry.z != 0)) || (place >= int(layout.z))) || (place >= columns * all_)) {
        return -1.0f;
    }
    int top = place / columns;
    float z = atlas.read(uint2(int2((place % columns) * 128 + inside.x, select((all_ - 1 - top) * 128 + inside.y, top * 128 + 127 - inside.y, layout.w > 0.5f)))).x;
    if ((z >= 0.0f) && (z <= 1.0f)) {
        return z;
    }
    return -1.0f;
}

inline __attribute__((always_inline)) float4 ground_light_buf0_res(Ground corner, float open, constant float4* rows, texture2d<float> sun_map) {
    float reach = corner.cone.z;
    float3 place = ground_place(corner);
    float f = clamp(1.0f - dot(corner.uv, corner.uv), 0.0f, 1.0f);
    if (corner.cone.x > (-1.5f)) {
        float3 p = float3(corner.uv.x * reach, -corner.way.w, corner.uv.y * reach);
        float k = clamp(1.0f - length(p) / reach, 0.0f, 1.0f);
        float edge = smoothstep(corner.cone.x, corner.cone.y, dot(normalize(p), corner.way.xyz));
        f = k * sqrt(k) * edge * edge;
        if (((open < 0.0f) && (corner.from.w > 0.5f)) && (f > 0.0f)) {
            float4 lp = rows[0] * place.x + rows[1] * place.y + rows[2] * place.z + rows[3];
            float3 q = lp.xyz / lp.w;
            float4 how = rows[4];
            float2 at = q.xy * 0.5f + 0.5f;
            float2 uv = float2(at.x, select(at.y, 1.0f - at.y, how.z > 0.5f));
            float d = q.z * how.x + how.y - 0.0015f;
            float t = how.w * 1.5f;
            f *= 0.25f * (sun_compare(sun_map, uv + float2(-t, -t), d) + sun_compare(sun_map, uv + float2(t, -t), d) + sun_compare(sun_map, uv + float2(-t, t), d) + sun_compare(sun_map, uv + float2(t, t), d));
        }
    } else {
        f *= f;
    }
    if (open >= 0.0f) {
        f *= open;
    }
    return float4(corner.light * f, 1.0f);
}

inline __attribute__((always_inline)) S2_Seen seen_from_buf1(constant float4* rows, int side, float3 d) {
    float4 lens = rows[side + 3];
    float z = dot(rows[side + 2].xyz, d);
    S2_Seen none = S2_Seen{float2(0.0f), -1.0f};
    if ((lens.w < 0.0f) || (!(((((z >= lens.x) && (z <= lens.y)) && (lens.x > 0.0f)) && (lens.y > lens.x)) && (lens.z > 0.0f)))) {
        return none;
    }
    float2 uv = float2(dot(rows[side].xyz, d), dot(rows[side + 1].xyz, d)) / (z * lens.z) * 0.5f + 0.5f;
    float depth = lens.y / (lens.y - lens.x) * (1.0f - lens.x / z);
    if (!is_finite(float3(uv, depth))) {
        return none;
    }
    return S2_Seen{uv, max(depth, 0.0f)};
}

inline __attribute__((always_inline)) float visible_buf2(constant float4* rows, int first, float3 place, float bias_, texture2d<float> atlas, texture2d_array<float> table) {
    float4 lamp = rows[first];
    float4 layout = rows[first + 1];
    if ((((lamp.w != 1.0f) && (lamp.w != 2.0f)) || (!is_finite(place))) || (!((bias_ >= 0.0f) && (bias_ <= 0.05f)))) {
        return -1.0f;
    }
    float3 delta = place - lamp.xyz;
    bool everywhere = lamp.w == 2.0f;
    int side = 0;
    if (everywhere) {
        side = side_of(delta);
    }
    if (side < 0) {
        return -1.0f;
    }
    int from = first + 2 + side * 4;
    S2_Seen seen = seen_from_buf1(rows, from, delta);
    if (((((seen.depth < 0.0f) || (seen.uv.x < 0.0f)) || (seen.uv.y < 0.0f)) || (seen.uv.x > 1.0f)) || (seen.uv.y > 1.0f)) {
        return -1.0f;
    }
    float radius = length(delta);
    float2 middle = seen.uv * 16384.0f - 0.5f;
    int2 base = int2(int2(floor(middle)));
    float result = float(0.0f);
    float weight = float(0.0f);
    for (int y = (-1), y_end1 = 3; y < y_end1; y++) {
        for (int x = (-1), x_end2 = 3; x < x_end2; x++) {
            int2 tap = base + int2(x, y);
            float2 w = max(float2(0.0f), 2.0f - abs(float2(float2(tap)) - middle));
            float a = w.x * w.y;
            if (a <= 0.0f) {
                continue;
            }
            int target = from;
            float compare = seen.depth;
            if (everywhere) {
                float2 q = 2.0f * (float2(float2(tap)) + 0.5f) / 16384.0f - 1.0f;
                float3 ray = rows[from + 2].xyz + rows[from].xyz * q.x + rows[from + 1].xyz * q.y;
                int next = side_of(ray);
                if (next < 0) {
                    return -1.0f;
                }
                target = first + 2 + next * 4;
                S2_Seen there = seen_from_buf1(rows, target, normalize(ray) * radius);
                if (there.depth < 0.0f) {
                    return -1.0f;
                }
                compare = there.depth;
                if (target != from) {
                    tap = int2(int2(clamp(there.uv * 16384.0f, float2(0.0f), float2(16383.0f))));
                }
            }
            float depth = stored(layout, int(rows[target + 3].w), tap, atlas, table);
            if ((depth < 0.0f) || (!((compare >= 0.0f) && (compare <= 1.0f)))) {
                return -1.0f;
            }
            result += step(compare - bias_, depth) * a;
            weight += a;
        }
    }
    if (weight > 0.0f) {
        return result / weight;
    }
    return -1.0f;
}

struct quad_vertex_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(1)]];
    float4 light [[attribute(2)]];
};

vertex Quad vs_main(quad_vertex_in in_ [[stage_in]], constant float4x4& view_projection [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    float4 light = in_.light;
    return Quad{view_projection * float4(at, 1.0f), uv, light};
}

#if NEMI_HDR
inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float4 shown(float4 c) {
    {
        return float4(from_srgb(c.xyz), c.w);
    }
}

#endif
#if !NEMI_HDR
inline __attribute__((always_inline)) float4 shown(float4 c) {
    return c;
}

#endif
fragment float4 fs_main(Quad corner [[stage_in]]) {
    float d2 = dot(corner.uv, corner.uv);
    float2 a = abs(corner.uv);
    float f = clamp(1.0f - d2, 0.0f, 1.0f);
    if (corner.light.x < 0.5f) {
        f *= f;
    } else {
        f = (1.0f - smoothstep(1.0f - corner.light.y, 1.0f, max(a.x, a.y))) * (1.0f - 0.35f * d2 * 0.5f);
    }
    return float4(0.0f, 0.0f, 0.0f, f * corner.light.w);
}

)");

} // namespace contact

namespace beam {

inline constexpr const char* kVertex = R"(
struct Quad {
    vec4 position;
    vec2 uv;
    vec4 light;
};

layout(std140) uniform U0 { mat4x4 u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec2 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
smooth out vec2 _vs2fs_location0;
smooth out vec4 _vs2fs_location1;

void main() {
    vec3 at_1 = _p2vs_location0;
    vec2 uv_1 = _p2vs_location1;
    vec4 light_1 = _p2vs_location2;
    mat4x4 _e4 = u0;
    Quad _tmp_return = Quad((_e4 * vec4(at_1, 1.0)), uv_1, light_1);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.light;
    return;
}

)";

inline constexpr const char* kFragment = R"(
struct Quad {
    vec4 position;
    vec2 uv;
    vec4 light;
};

smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

#if NEMI_HDR
vec4 shown(vec4 c_1) {
    {
        vec3 display_1 = c_1.xyz;
        vec3 c_2 = max(display_1, vec3(0.0));
        vec3 low_1 = (c_2 / vec3(12.92));
        vec3 high_1 = pow(((c_2 + vec3(0.055)) / vec3(1.055)), vec3(2.4));
        return vec4(vec3(((c_2.x <= 0.04045) ? low_1.x : high_1.x), ((c_2.y <= 0.04045) ? low_1.y : high_1.y), ((c_2.z <= 0.04045) ? low_1.z : high_1.z)), c_1.w);
    }
}

#endif
#if !NEMI_HDR
vec4 shown(vec4 c_1) {
    return c_1;
}

#endif
void main() {
    Quad corner_1 = Quad(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    float across_1 = (1.0 - abs(corner_1.uv.x));
    float g_1 = (((across_1 * (0.35 + (0.65 * (1.0 - corner_1.uv.y)))) * smoothstep(0.0, 0.1, corner_1.uv.y)) * (1.0 - smoothstep(0.7, 1.0, corner_1.uv.y)));
    vec4 _e37 = shown(vec4((corner_1.light.xyz * (g_1 * corner_1.light.w)), 1.0));
    _fs2p_location0 = _e37;
    return;
}

)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Ground {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float3 light [[user(locn1)]];
    float4 way [[user(locn2)]];
    float4 cone [[user(locn3)]];
    float4 from [[user(locn4)]];
};

struct S2_Seen {
    float2 uv;
    float depth;
};

struct Quad {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float4 light [[user(locn1)]];
};

inline __attribute__((always_inline)) float3 ground_place(Ground corner) {
    return float3(corner.from.x + corner.uv.x * corner.cone.z, corner.from.z + 0.05f, corner.from.y + corner.uv.y * corner.cone.z);
}

inline __attribute__((always_inline)) float sun_depth(texture2d<float> sun_map, float2 uv) {
    int2 all_ = int2(int(sun_map.get_width()), int(sun_map.get_height()));
    return sun_map.read(uint2(clamp(int2(int2(floor(uv * float2(float2(all_))))), int2(0), all_ - 1))).x;
}

inline __attribute__((always_inline)) float compared(texture2d<float> sun_map, float2 uv, float depth) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float2 base = (floor(p) + 0.5f) / all_;
    float2 t = 1.0f / all_;
    return mix(mix(step(depth, sun_depth(sun_map, base)), step(depth, sun_depth(sun_map, base + float2(t.x, 0.0f))), f.x), mix(step(depth, sun_depth(sun_map, base + float2(0.0f, t.y))), step(depth, sun_depth(sun_map, base + t)), f.x), f.y);
}

inline __attribute__((always_inline)) float sun_compare(texture2d<float> sun_map, float2 uv, float depth) {
    return compared(sun_map, uv, depth);
}

inline __attribute__((always_inline)) float4 ground_light_buf0(Ground corner, float open, constant float4* rows, texture2d<float> sun_map) {
    float reach = corner.cone.z;
    float3 place = ground_place(corner);
    float f = clamp(1.0f - dot(corner.uv, corner.uv), 0.0f, 1.0f);
    if (corner.cone.x > (-1.5f)) {
        float3 p = float3(corner.uv.x * reach, -corner.way.w, corner.uv.y * reach);
        float k = clamp(1.0f - length(p) / reach, 0.0f, 1.0f);
        float edge = smoothstep(corner.cone.x, corner.cone.y, dot(normalize(p), corner.way.xyz));
        f = k * sqrt(k) * edge * edge;
        if (((open < 0.0f) && (corner.from.w > 0.5f)) && (f > 0.0f)) {
            float4 lp = rows[0] * place.x + rows[1] * place.y + rows[2] * place.z + rows[3];
            float3 q = lp.xyz / lp.w;
            float4 how = rows[4];
            float2 at = q.xy * 0.5f + 0.5f;
            float2 uv = float2(at.x, select(at.y, 1.0f - at.y, how.z > 0.5f));
            float d = q.z * how.x + how.y - 0.0015f;
            float t = how.w * 1.5f;
            f *= 0.25f * (sun_compare(sun_map, uv + float2(-t, -t), d) + sun_compare(sun_map, uv + float2(t, -t), d) + sun_compare(sun_map, uv + float2(-t, t), d) + sun_compare(sun_map, uv + float2(t, t), d));
        }
    } else {
        f *= f;
    }
    if (open >= 0.0f) {
        f *= open;
    }
    return float4(corner.light * f, 1.0f);
}

inline __attribute__((always_inline)) bool is_finite(float3 v) {
    return max(max(abs(v.x), abs(v.y)), abs(v.z)) <= 3.4e38f;
}

inline __attribute__((always_inline)) int side_of(float3 d) {
    float3 a = abs(d);
    if ((!is_finite(d)) || (max(max(a.x, a.y), a.z) <= 0.0f)) {
        return -1;
    }
    if ((a.x >= a.y) && (a.x >= a.z)) {
        return select(1, 0, d.x >= 0.0f);
    }
    if (a.y >= a.z) {
        return select(3, 2, d.y >= 0.0f);
    }
    return select(5, 4, d.z >= 0.0f);
}

inline __attribute__((always_inline)) float stored(float4 layout, int layer, int2 texel, texture2d<float> atlas, texture2d_array<float> table) {
    if ((((((layer < 0) || (layer >= 16)) || (texel.x < 0)) || (texel.y < 0)) || (texel.x >= 16384)) || (texel.y >= 16384)) {
        return -1.0f;
    }
    int2 page = texel / 128;
    int2 inside = texel - page * 128;
    int4 entry = int4(int4(floor(table.read(uint2(page), uint(layer)) * 255.0f + 0.5f)));
    int place = entry.x + entry.y * 256;
    int columns = int(layout.x);
    int all_ = int(layout.y);
    if ((((((columns < 1) || (all_ < 1)) || (entry.w < 128)) || (entry.z != 0)) || (place >= int(layout.z))) || (place >= columns * all_)) {
        return -1.0f;
    }
    int top = place / columns;
    float z = atlas.read(uint2(int2((place % columns) * 128 + inside.x, select((all_ - 1 - top) * 128 + inside.y, top * 128 + 127 - inside.y, layout.w > 0.5f)))).x;
    if ((z >= 0.0f) && (z <= 1.0f)) {
        return z;
    }
    return -1.0f;
}

inline __attribute__((always_inline)) float4 ground_light_buf0_res(Ground corner, float open, constant float4* rows, texture2d<float> sun_map) {
    float reach = corner.cone.z;
    float3 place = ground_place(corner);
    float f = clamp(1.0f - dot(corner.uv, corner.uv), 0.0f, 1.0f);
    if (corner.cone.x > (-1.5f)) {
        float3 p = float3(corner.uv.x * reach, -corner.way.w, corner.uv.y * reach);
        float k = clamp(1.0f - length(p) / reach, 0.0f, 1.0f);
        float edge = smoothstep(corner.cone.x, corner.cone.y, dot(normalize(p), corner.way.xyz));
        f = k * sqrt(k) * edge * edge;
        if (((open < 0.0f) && (corner.from.w > 0.5f)) && (f > 0.0f)) {
            float4 lp = rows[0] * place.x + rows[1] * place.y + rows[2] * place.z + rows[3];
            float3 q = lp.xyz / lp.w;
            float4 how = rows[4];
            float2 at = q.xy * 0.5f + 0.5f;
            float2 uv = float2(at.x, select(at.y, 1.0f - at.y, how.z > 0.5f));
            float d = q.z * how.x + how.y - 0.0015f;
            float t = how.w * 1.5f;
            f *= 0.25f * (sun_compare(sun_map, uv + float2(-t, -t), d) + sun_compare(sun_map, uv + float2(t, -t), d) + sun_compare(sun_map, uv + float2(-t, t), d) + sun_compare(sun_map, uv + float2(t, t), d));
        }
    } else {
        f *= f;
    }
    if (open >= 0.0f) {
        f *= open;
    }
    return float4(corner.light * f, 1.0f);
}

inline __attribute__((always_inline)) S2_Seen seen_from_buf1(constant float4* rows, int side, float3 d) {
    float4 lens = rows[side + 3];
    float z = dot(rows[side + 2].xyz, d);
    S2_Seen none = S2_Seen{float2(0.0f), -1.0f};
    if ((lens.w < 0.0f) || (!(((((z >= lens.x) && (z <= lens.y)) && (lens.x > 0.0f)) && (lens.y > lens.x)) && (lens.z > 0.0f)))) {
        return none;
    }
    float2 uv = float2(dot(rows[side].xyz, d), dot(rows[side + 1].xyz, d)) / (z * lens.z) * 0.5f + 0.5f;
    float depth = lens.y / (lens.y - lens.x) * (1.0f - lens.x / z);
    if (!is_finite(float3(uv, depth))) {
        return none;
    }
    return S2_Seen{uv, max(depth, 0.0f)};
}

inline __attribute__((always_inline)) float visible_buf2(constant float4* rows, int first, float3 place, float bias_, texture2d<float> atlas, texture2d_array<float> table) {
    float4 lamp = rows[first];
    float4 layout = rows[first + 1];
    if ((((lamp.w != 1.0f) && (lamp.w != 2.0f)) || (!is_finite(place))) || (!((bias_ >= 0.0f) && (bias_ <= 0.05f)))) {
        return -1.0f;
    }
    float3 delta = place - lamp.xyz;
    bool everywhere = lamp.w == 2.0f;
    int side = 0;
    if (everywhere) {
        side = side_of(delta);
    }
    if (side < 0) {
        return -1.0f;
    }
    int from = first + 2 + side * 4;
    S2_Seen seen = seen_from_buf1(rows, from, delta);
    if (((((seen.depth < 0.0f) || (seen.uv.x < 0.0f)) || (seen.uv.y < 0.0f)) || (seen.uv.x > 1.0f)) || (seen.uv.y > 1.0f)) {
        return -1.0f;
    }
    float radius = length(delta);
    float2 middle = seen.uv * 16384.0f - 0.5f;
    int2 base = int2(int2(floor(middle)));
    float result = float(0.0f);
    float weight = float(0.0f);
    for (int y = (-1), y_end1 = 3; y < y_end1; y++) {
        for (int x = (-1), x_end2 = 3; x < x_end2; x++) {
            int2 tap = base + int2(x, y);
            float2 w = max(float2(0.0f), 2.0f - abs(float2(float2(tap)) - middle));
            float a = w.x * w.y;
            if (a <= 0.0f) {
                continue;
            }
            int target = from;
            float compare = seen.depth;
            if (everywhere) {
                float2 q = 2.0f * (float2(float2(tap)) + 0.5f) / 16384.0f - 1.0f;
                float3 ray = rows[from + 2].xyz + rows[from].xyz * q.x + rows[from + 1].xyz * q.y;
                int next = side_of(ray);
                if (next < 0) {
                    return -1.0f;
                }
                target = first + 2 + next * 4;
                S2_Seen there = seen_from_buf1(rows, target, normalize(ray) * radius);
                if (there.depth < 0.0f) {
                    return -1.0f;
                }
                compare = there.depth;
                if (target != from) {
                    tap = int2(int2(clamp(there.uv * 16384.0f, float2(0.0f), float2(16383.0f))));
                }
            }
            float depth = stored(layout, int(rows[target + 3].w), tap, atlas, table);
            if ((depth < 0.0f) || (!((compare >= 0.0f) && (compare <= 1.0f)))) {
                return -1.0f;
            }
            result += step(compare - bias_, depth) * a;
            weight += a;
        }
    }
    if (weight > 0.0f) {
        return result / weight;
    }
    return -1.0f;
}

struct quad_vertex_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(1)]];
    float4 light [[attribute(2)]];
};

vertex Quad vs_main(quad_vertex_in in_ [[stage_in]], constant float4x4& view_projection [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    float4 light = in_.light;
    return Quad{view_projection * float4(at, 1.0f), uv, light};
}

#if NEMI_HDR
inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float4 shown(float4 c) {
    {
        return float4(from_srgb(c.xyz), c.w);
    }
}

#endif
#if !NEMI_HDR
inline __attribute__((always_inline)) float4 shown(float4 c) {
    return c;
}

#endif
fragment float4 fs_main(Quad corner [[stage_in]]) {
    float across = 1.0f - abs(corner.uv.x);
    float g = across * (0.35f + 0.65f * (1.0f - corner.uv.y)) * smoothstep(0.0f, 0.1f, corner.uv.y) * (1.0f - smoothstep(0.7f, 1.0f, corner.uv.y));
    return shown(float4(corner.light.xyz * (g * corner.light.w), 1.0f));
}

)");

} // namespace beam

} // namespace nemi::render::lamp_draw
