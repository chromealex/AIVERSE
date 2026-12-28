// Made by tools/fledge/shaders.py from sprite_draw.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::sprite_draw {

namespace plain {

inline constexpr const char* kVertex = R"(
struct Plain {
    mat4x4 view_projection;
    vec4 options;
};

struct Corner {
    vec4 position;
    vec2 uv;
    vec4 colour;
    vec4 team;
    vec3 place;
};

layout(std140) uniform U0 { Plain u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec2 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
layout(location = 3) in vec4 _p2vs_location3;
smooth out vec2 _vs2fs_location0;
smooth out vec4 _vs2fs_location1;
smooth out vec4 _vs2fs_location2;
smooth out vec3 _vs2fs_location3;

void main() {
    vec3 at_1 = _p2vs_location0;
    vec2 uv_1 = _p2vs_location1;
    vec4 paint_1 = _p2vs_location2;
    vec4 team_1 = _p2vs_location3;
    mat4x4 _e6 = u0.view_projection;
    Corner _tmp_return = Corner((_e6 * vec4(at_1, 1.0)), uv_1, paint_1, team_1, at_1);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.colour;
    _vs2fs_location2 = _tmp_return.team;
    _vs2fs_location3 = _tmp_return.place;
    return;
}

)";

inline constexpr const char* kFragment = R"(
struct Plain {
    mat4x4 view_projection;
    vec4 options;
};

struct Corner {
    vec4 position;
    vec2 uv;
    vec4 colour;
    vec4 team;
    vec3 place;
};

layout(std140) uniform U0 { Plain u0; };

layout(std140) uniform U2 { vec4 u2[83]; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
smooth in vec4 _vs2fs_location2;
smooth in vec3 _vs2fs_location3;
layout(location = 0) out vec4 _fs2p_location0;

float map_fade(vec2 uv_1) {
    vec2 edge_1 = min(uv_1, (vec2(1.0) - uv_1));
    return clamp((min(edge_1.x, edge_1.y) * 7.0), 0.0, 1.0);
}

#if NEMI_HDR
vec3 from_srgb(vec3 display_1) {
    vec3 c_1 = max(display_1, vec3(0.0));
    vec3 low_1 = (c_1 / vec3(12.92));
    vec3 high_1 = pow(((c_1 + vec3(0.055)) / vec3(1.055)), vec3(2.4));
    return vec3(((c_1.x <= 0.04045) ? low_1.x : high_1.x), ((c_1.y <= 0.04045) ? low_1.y : high_1.y), ((c_1.z <= 0.04045) ? low_1.z : high_1.z));
}

vec4 shown(vec4 c_1) {
    {
        vec3 _e2 = from_srgb(c_1.xyz);
        return vec4(_e2, c_1.w);
    }
}

#endif
#if !NEMI_HDR
vec4 shown(vec4 c_1) {
    return c_1;
}

#endif
vec3 in_team(vec3 c_1, vec4 team_1) {
    float much_1 = ((clamp(((min(c_1.x, c_1.z) - c_1.y) * 4.0), 0.0, 1.0) * clamp((1.0 - (abs((c_1.x - c_1.z)) * 4.0)), 0.0, 1.0)) * team_1.w);
    return mix(c_1, (team_1.xyz * max(c_1.x, c_1.z)), much_1);
}

vec2 map_uv_buf0_(vec2 place_1) {
    vec4 _e3 = u2[0];
    float _e9 = u2[0].z;
    vec2 uv_1 = ((place_1 - _e3.xy) * _e9);
    float _e19 = u2[1].z;
    return vec2(uv_1.x, ((_e19 > 0.5) ? (1.0 - uv_1.y) : uv_1.y));
}

bool are_bound_buf1_() {
    float _e3 = u2[1].y;
    return (abs((_e3 - 4.0)) < 0.01);
}

vec3 ground_light_buf2_(highp sampler2D light_map_1, vec3 place_1) {
    bool local_1 = false;
    bool _e3 = are_bound_buf1_();
    if (!(!(_e3))) {
        float _e11 = u2[0].w;
        local_1 = (_e11 < 0.5);
    } else {
        local_1 = true;
    }
    bool _e15 = local_1;
    if (_e15) {
        return vec3(0.0);
    }
    vec2 _e19 = map_uv_buf0_(place_1.xz);
    vec4 _e21 = textureLod(light_map_1, vec2(_e19), 0.0);
    float _e26 = u2[1].y;
    float _e27 = map_fade(_e19);
    return (_e21.xyz * (_e26 * _e27));
}

vec3 tint_of_day_buf3_() {
    vec4 _e4 = u2[4];
    bool _e6 = are_bound_buf1_();
    return (_e6 ? _e4.yzw : vec3(1.0));
}

void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3);
    vec4 t_1 = texture(tex0, vec2(corner_1.uv));
    float _e9 = u0.options.x;
    if ((t_1.w < _e9)) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    vec3 _e14 = tint_of_day_buf3_();
    vec3 _e18 = ground_light_buf2_(tex1, corner_1.place);
    vec3 light_1 = (_e14 + (_e18 * 0.8));
    vec3 _e24 = in_team(t_1.xyz, corner_1.team);
    vec4 _e30 = shown((vec4((_e24 * light_1), t_1.w) * corner_1.colour));
    _fs2p_location0 = _e30;
    return;
}

)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Plain {
    float4x4 view_projection;
    float4 options;
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float4 colour [[user(locn1)]];
    float4 team [[user(locn2)]];
    float3 place [[user(locn3)]];
};

struct S3_Frame {
    float4x4 view_projection;
    float4x4 sun_projection;
    float4x4 from_clip;
    float4 sun;
    float4 sun_colour;
    float4 sky;
    float4 ground;
    float4 fog;
    float4 eye;
    float4 shadow;
    float4 quality;
    float4 field;
    float4 field_height;
    float4 view;
    float4 screen_rays;
    float4x4 far_sun_projection;
    float4 far_sun;
};

struct S4_SunPlace {
    float2 uv;
    float depth;
    bool outside;
    float2 slope;
    float footprint;
};

struct S2_Shadow {
    int offset;
    int side;
    int2 texel;
    int resolution;
    float3 way;
    float3 n;
    float distance_;
    float bias_;
};

struct S2_GridLamp {
    float3 light;
    float3 way;
    float facing;
    float shines;
};

struct S2_Lit {
    float3 diffuse;
    float3 shine;
    float open;
};

struct S2_Near {
    float3 way;
    float fade;
    float distance_;
};

struct plain_vertex_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(1)]];
    float4 paint [[attribute(2)]];
    float4 team [[attribute(3)]];
};

vertex Corner vs_main(plain_vertex_in in_ [[stage_in]], constant Plain& view [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    float4 paint = in_.paint;
    float4 team = in_.team;
    return Corner{view.view_projection * float4(at, 1.0f), uv, paint, team, at};
}

inline __attribute__((always_inline)) float map_fade(float2 uv) {
    float2 edge = min(uv, 1.0f - uv);
    return clamp(min(edge.x, edge.y) * 7.0f, 0.0f, 1.0f);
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
inline __attribute__((always_inline)) float3 in_team(float3 c, float4 team) {
    float much = clamp((min(c.x, c.z) - c.y) * 4.0f, 0.0f, 1.0f) * clamp(1.0f - abs(c.x - c.z) * 4.0f, 0.0f, 1.0f) * team.w;
    return mix(c, team.xyz * max(c.x, c.z), much);
}

inline __attribute__((always_inline)) float2 map_uv_buf0(constant float4* lamps, float2 place) {
    float2 uv = (place - lamps[0].xy) * lamps[0].z;
    return float2(uv.x, select(uv.y, 1.0f - uv.y, lamps[1].z > 0.5f));
}

inline __attribute__((always_inline)) bool are_bound_buf1(constant float4* lamps) {
    return abs(lamps[1].y - 4.0f) < 0.01f;
}

inline __attribute__((always_inline)) float3 ground_light_buf2(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place) {
    if ((!are_bound_buf1(lamps)) || (lamps[0].w < 0.5f)) {
        return float3(0.0f);
    }
    float2 uv = map_uv_buf0(lamps, place.xz);
    return light_map.sample(light_sampler, uv, level(0.0f)).xyz * (lamps[1].y * map_fade(uv));
}

inline __attribute__((always_inline)) float3 tint_of_day_buf3(constant float4* lamps) {
    return select(float3(1.0f), lamps[4].yzw, are_bound_buf1(lamps));
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Plain& view [[buffer(1)]], constant float4* lamps [[buffer(3)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]]) {
    float4 t = picture.sample(picture_sampler, corner.uv);
    if (t.w < view.options.x) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    float3 light = tint_of_day_buf3(lamps) + ground_light_buf2(lamps, light_map, light_sampler, corner.place) * 0.8f;
    return shown(float4(in_team(t.xyz, corner.team) * light, t.w) * corner.colour);
}

inline __attribute__((always_inline)) float3 map_place(float4x4 projection, float4 shadow, float3 place) {
    float4 clip = projection * float4(place, 1.0f);
    float3 p = clip.xyz / clip.w;
    float2 uv = p.xy * 0.5f + 0.5f;
    return float3(uv.x, select(uv.y, 1.0f - uv.y, shadow.x > 0.5f), p.z * shadow.y + shadow.z);
}

inline __attribute__((always_inline)) bool is_outside(float3 p) {
    return ((((p.x <= 0.0f) || (p.x >= 1.0f)) || (p.y <= 0.0f)) || (p.y >= 1.0f)) || (p.z >= 1.0f);
}

inline __attribute__((always_inline)) float3 first_row(float4x4 m) {
    return float3(m[0].x, m[1].x, m[2].x);
}

inline __attribute__((always_inline)) float3 second_row(float4x4 m) {
    return float3(m[0].y, m[1].y, m[2].y);
}

inline __attribute__((always_inline)) float3 third_row(float4x4 m) {
    return float3(m[0].z, m[1].z, m[2].z);
}

inline __attribute__((always_inline)) float2 plane_slope(S3_Frame frame, float3 n) {
    float3 ax = 0.5f * first_row(frame.sun_projection);
    float3 up = 0.5f * second_row(frame.sun_projection);
    float3 ay = select(up, -up, frame.shadow.x > 0.5f);
    float3 az = frame.shadow.y * third_row(frame.sun_projection);
    float turned = dot(n, az);
    if (abs(turned) > 1e-8f) {
        return (-float2(dot(n, ax) / max(dot(ax, ax), 1e-12f), dot(n, ay) / max(dot(ay, ay), 1e-12f))) * dot(az, az) / turned;
    }
    return float2(0.0f);
}

inline __attribute__((always_inline)) float depth_in_metre(S3_Frame frame) {
    return length(third_row(frame.sun_projection)) * frame.shadow.y;
}

inline __attribute__((always_inline)) float uv_in_metre(S3_Frame frame) {
    return 0.5f * length(first_row(frame.sun_projection));
}

inline __attribute__((always_inline)) S4_SunPlace sun_place(S3_Frame frame, float3 place, float3 n, bool flat) {
    float back = 1.0f - clamp(dot(n, normalize(frame.sun.xyz)), 0.0f, 1.0f);
    float off = frame.quality.w;
    float3 p = map_place(frame.sun_projection, frame.shadow, place + n * off * (0.35f + back));
    bool outside = is_outside(p);
    if (((frame.quality.x < 2.0f)) || (frame.quality.y < 0.5f)) {
        return S4_SunPlace{p.xy, p.z, outside, float2(0.0f), 1.0f};
    }
    float2 dx = dfdx(p.xy);
    float2 dy = dfdy(p.xy);
    float zx = dfdx(p.z);
    float zy = dfdy(p.z);
    float det = dx.x * dy.y - dx.y * dy.x;
    float2 slope = select(float2(0.0f), float2(dy.y * zx - dx.y * zy, dx.x * zy - dy.x * zx) / det, abs(det) > 1e-10f);
    if (flat) {
        slope = plane_slope(frame, n);
    }
    float steepest = 2.0f * depth_in_metre(frame) / max(uv_in_metre(frame), 1e-6f);
    float steep = length(slope);
    if (steep > steepest) {
        slope = slope * (steepest / steep);
    }
    return S4_SunPlace{p.xy, p.z, outside, slope, max(length(dx), length(dy))};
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

inline __attribute__((always_inline)) float2 disk(int i) {
    int two = i / 2;
    float4 row = float4(0.0f);
    if (two < 4) {
        row = float4x4(float4(-0.613f, 0.617f, 0.17f, -0.04f), float4(-0.299f, 0.791f, 0.645f, 0.493f), float4(-0.651f, 0.717f, 0.421f, 0.027f), float4(-0.817f, -0.271f, -0.705f, -0.668f))[two];
    } else if (two < 8) {
        row = float4x4(float4(0.977f, -0.108f, 0.063f, -0.233f), float4(0.346f, -0.894f, -0.272f, 0.416f), float4(-0.025f, 0.919f, -0.389f, -0.144f), float4(0.733f, -0.627f, 0.282f, 0.512f))[two - 4];
    } else {
        row = float4x4(float4(-0.9f, 0.16f, 0.88f, 0.25f), float4(-0.48f, -0.86f, 0.49f, 0.86f), float4(-0.08f, -0.98f, 0.97f, -0.36f), float4(-0.96f, -0.36f, 0.41f, -0.73f))[two - 8];
    }
    return select(row.xy, row.zw, (i % 2) == 1);
}

inline __attribute__((always_inline)) float2 before_surface(texture2d<float> sun_map, float2 uv, float depth, float2 slope) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float2 sums = float2(0.0f);
    for (int i = 0, i_end1 = 4; i < i_end1; i++) {
        float2 corner = float2(float(i % 2), float(i / 2));
        float2 weight = mix(1.0f - f, f, corner);
        float2 tap = (clamp(floor(p) + corner, float2(0.0f), all_ - 1.0f) + 0.5f) / all_;
        float gap = depth + dot(slope, tap - uv) - sun_depth(sun_map, tap);
        float hidden = smoothstep(0.0f, max(2e-6f, 0.25f * dot(abs(slope), 1.0f / all_)), gap);
        sums = sums + weight.x * weight.y * hidden * float2(max(gap, 0.0f), 1.0f);
    }
    return sums;
}

inline __attribute__((always_inline)) float plane_compare(texture2d<float> sun_map, float2 uv, float depth, float2 slope) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float lit = float(0.0f);
    for (int i = 0, i_end2 = 4; i < i_end2; i++) {
        float2 corner = float2(float(i % 2), float(i / 2));
        float2 tap = (clamp(floor(p) + corner, float2(0.0f), all_ - 1.0f) + 0.5f) / all_;
        float2 weight = mix(1.0f - f, f, corner);
        lit += weight.x * weight.y * step(depth + dot(slope, tap - uv), sun_depth(sun_map, tap));
    }
    return lit;
}

inline __attribute__((always_inline)) float sun_light(S3_Frame frame, texture2d<float> sun_map, S4_SunPlace at, float2 pixel, float soft, bool flat) {
    if ((frame.quality.y < 0.5f) || at.outside) {
        return 1.0f;
    }
    if (frame.quality.x < 0.9f) {
        return step(at.depth, sun_depth(sun_map, at.uv));
    }
    if (frame.quality.x < 2.0f) {
        return sun_compare(sun_map, at.uv, at.depth);
    }
    float r = frame.quality.z;
    if (frame.quality.x < 5.0f) {
        float few = float(0.0f);
        for (int i = 0, i_end3 = 4; i < i_end3; i++) {
            float2 o = (float2(float(i % 2), float(i / 2)) - 0.5f) * r;
            few += sun_compare(sun_map, at.uv + o, at.depth + dot(at.slope, o));
        }
        return few * 0.25f;
    }
    float texel = frame.shadow.w;
    if (frame.quality.y > 1.5f) {
        bool large = flat && (at.footprint < texel);
        float search = min(r, texel * 6.0f);
        float2 found = float2(0.0f);
        for (int i = (-1), i_end4 = 16; i < i_end4; i++) {
            float2 o = float2(0.0f);
            if (i >= 0) {
                o = disk(i) * search;
            }
            if (large) {
                found = found + before_surface(sun_map, at.uv + o, at.depth + dot(at.slope, o), at.slope);
            } else {
                float2 tap = at.uv + o;
                if (flat) {
                    tap = clamp((floor(tap / texel) + 0.5f) * texel, float2(0.5f * texel), float2(1.0f - 0.5f * texel));
                }
                float gap = at.depth + dot(at.slope, tap - at.uv) - sun_depth(sun_map, tap);
                if (gap > 1e-6f) {
                    found = found + float2(gap, 1.0f);
)"
R"(                }
            }
        }
        if ((found.y == 0.0f) && (soft <= 0.0f)) {
            if (flat) {
                return plane_compare(sun_map, at.uv, at.depth, at.slope);
            }
            return 1.0f;
        }
        float half_shade = found.x / max(found.y, 1.0f) / max(depth_in_metre(frame), 1e-6f) * 0.05f * uv_in_metre(frame);
        r = min(clamp(half_shade, min(r, texel * select(0.5f, 1.5f, large)), r), search);
        if (((flat && (!large)) && (soft <= 0.0f)) && (r <= texel)) {
            return plane_compare(sun_map, at.uv, at.depth, at.slope);
        }
    }
    if (soft > 0.0f) {
        float inside = clamp(soft, 0.0f, 1.0f) * uv_in_metre(frame);
        r = sqrt(r * r + inside * inside);
    }
    float part = fract(frame.quality.x);
    if (part <= 0.25f) {
        int count = select(64, 128, frame.quality.x > 16.0f);
        float2 way = float2(1.0f, 0.0f);
        float2 turn = select(float2(0.0874257f, -0.996171f), float2(-0.7373689f, 0.6754903f), count == 128);
        float total = float(0.0f);
        for (int i = 0, i_end5 = count; i < i_end5; i++) {
            float square = 1.0f - sqrt(1.0f - (float(i * (128 / count)) + 0.5f) / 128.0f);
            float2 o = way * sqrt(square) * r;
            total += sun_compare(sun_map, at.uv + o, at.depth + dot(at.slope, o));
            way = float2(way.x * turn.x - way.y * turn.y, way.x * turn.y + way.y * turn.x);
        }
        return total / float(count);
    }
    float2 turn = float2(1.0f, 0.0f);
    if ((part <= 0.6f) && (r >= texel * 3.2f)) {
        float angle = 6.2831855f * fract(52.982918f * fract(dot(pixel, float2(0.06711056f, 0.00583715f))) + floor(frame.eye.w * 60.0f) * 0.618034f);
        turn = float2(cos(angle), sin(angle));
    }
    int count = int(frame.quality.x);
    float lit = float(0.0f);
    for (int i = 0, i_end6 = min(count, 24); i < i_end6; i++) {
        float2 p = disk(i);
        float2 o = float2(p.x * turn.x - p.y * turn.y, p.x * turn.y + p.y * turn.x) * r;
        lit += sun_compare(sun_map, at.uv + o, at.depth + dot(at.slope, o));
    }
    return lit / float(count);
}

inline __attribute__((always_inline)) float4 number(texture2d<float> light_map, int width, int i) {
    return light_map.read(uint2(int2(i % width, i / width)));
}

inline __attribute__((always_inline)) float3 axis(int i) {
    return float3(select(0.0f, 1.0f, i == 0), select(0.0f, 1.0f, i == 1), select(0.0f, 1.0f, i == 2));
}

inline __attribute__((always_inline)) bool inside_grid(float3 cell, float3 cells) {
    return (((((cell.x >= 0.0f) && (cell.y >= 0.0f)) && (cell.z >= 0.0f)) && (cell.x < cells.x)) && (cell.y < cells.y)) && (cell.z < cells.z);
}

inline __attribute__((always_inline)) int cell_number(float3 cell, float3 cells) {
    return int(cell.x + cells.x * (cell.y + cells.y * cell.z));
}

inline __attribute__((always_inline)) bool flag(float flags, int bit) {
    return ((int(flags) / bit) % 2) == 1;
}

inline __attribute__((always_inline)) float3 cube_side(float3 v) {
    float3 a = abs(v);
    if ((a.x >= a.y) && (a.x >= a.z)) {
        return float3(select(1.0f, 0.0f, v.x > 0.0f), float2(select(v.z, -v.z, v.x > 0.0f), v.y) / a.x);
    }
    if (a.y >= a.z) {
        return float3(select(3.0f, 2.0f, v.y > 0.0f), float2(v.x, select(v.z, -v.z, v.y > 0.0f)) / a.y);
    }
    return float3(select(5.0f, 4.0f, v.z > 0.0f), float2(select(-v.x, v.x, v.z > 0.0f), v.y) / a.z);
}

inline __attribute__((always_inline)) float probe_sees(float4 plane, float3 q, float distance_) {
    float square = dot(plane.yzw, plane.yzw);
    float ratio = dot(plane.yzw, q);
    if ((ratio > 0.0f) && (ratio * ratio > 0.0001f * square * distance_ * distance_)) {
        return select(0.0f, 1.0f, ratio <= 1.0f + 0.03f * sqrt(square));
    }
    return select(0.0f, 1.0f, distance_ - 0.03f <= plane.x);
}

inline __attribute__((always_inline)) float probe_shadow(texture2d<float> light_map, int width, int offset, float3 q, float distance_, bool moments) {
    float3 at = cube_side(q);
    float2 texel = (at.yz * 0.5f + 0.5f) * 4.0f - 0.5f;
    float2 f = fract(texel);
    float plain = 0.0f;
    float2 both = float2(0.0f);
    for (int i = 0, i_end7 = 4; i < i_end7; i++) {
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

inline __attribute__((always_inline)) float3 three_dots(texture2d<float> light_map, int width, int i, float4 n) {
    return float3(dot(number(light_map, width, i), n), dot(number(light_map, width, i + 1), n), dot(number(light_map, width, i + 2), n));
}

inline __attribute__((always_inline)) float3 cube_way(int side, float2 c) {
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

inline __attribute__((always_inline)) int3 cube_texel(int resolution, int side, int2 texel) {
    if ((((texel.x >= 0) && (texel.y >= 0)) && (texel.x < resolution)) && (texel.y < resolution)) {
        return int3(side, texel);
    }
    float3 at = cube_side(cube_way(side, (float2(float2(texel)) + 0.5f) * 2.0f / float(resolution) - 1.0f));
    return int3(int(at.x), clamp(int2(int2(floor((at.yz * 0.5f + 0.5f) * float(resolution)))), int2(0), int2(resolution - 1)));
}

inline __attribute__((always_inline)) int cube_place(S2_Shadow s, int3 at) {
    return s.offset + 1 + at.x * s.resolution * s.resolution + at.z * s.resolution + at.y;
}

inline __attribute__((always_inline)) float cube_lit(texture2d<float> light_map, int width, S2_Shadow s, int2 by) {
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

inline __attribute__((always_inline)) float cube_smooth(texture2d<float> light_map, int width, S2_Shadow s, int2 by, float2 f) {
    return mix(mix(cube_lit(light_map, width, s, by), cube_lit(light_map, width, s, by + int2(1, 0)), f.x), mix(cube_lit(light_map, width, s, by + int2(0, 1)), cube_lit(light_map, width, s, by + int2(1, 1)), f.x), f.y);
}

inline __attribute__((always_inline)) float spline(float x) {
    float a = abs(x);
    if (a < 1.0f) {
        return 2.0f / 3.0f - a * a + 0.5f * a * a * a;
    }
    return select(0.0f, (2.0f - a) * (2.0f - a) * (2.0f - a) / 6.0f, a < 2.0f);
}

inline __attribute__((always_inline)) float cube_shadow(texture2d<float> light_map, int width, int offset, float3 from, float3 n, float facing, int most) {
    if (offset <= 0) {
        return 1.0f;
    }
    float4 head = number(light_map, width, offset);
    int resolution = int(head.x);
    float texel = 2.0f * length(from) / float(resolution);
    float3 p = from + n * (texel * (0.5f + 1.5f * sqrt(max(1.0f - facing * facing, 0.0f))));
    float distance_ = length(p);
    float3 way = p / max(distance_, 1e-6f);
    int taps = most;
    if (head.y < 0.0f) {
        taps = min(taps, 4);
    }
    float3 at = cube_side(way);
    float2 t = (at.yz * 0.5f + 0.5f) * float(resolution) - 0.5f;
    float2 f = t - floor(t);
    int2 base = int2(int2(floor(t)));
    S2_Shadow s = S2_Shadow{offset, int(at.x), base, resolution, way, n, distance_, abs(head.y) + texel * 0.5f * (1.0f - facing)};
    if (taps <= 1) {
        return cube_smooth(light_map, width, s, int2(0), f);
    }
    float lit = 0.0f;
    if (taps < 6) {
        for (int j = 0, j_end8 = 4; j < j_end8; j++) {
            float y = select(select(1.0f, f.y, j == 3), 1.0f - f.y, j == 0);
            for (int i = 0, i_end9 = 4; i < i_end9; i++) {
                float x = select(select(1.0f, f.x, i == 3), 1.0f - f.x, i == 0);
                lit += x * y * cube_lit(light_map, width, s, int2(i - 1, j - 1));
            }
        }
        return lit / 9.0f;
    }
    float spread = 1.0f;
    float source = fract(head.x);
    if (source > 0.0f) {
        float2 before = float2(0.0f);
        for (int j = (-1), j_end10 = 3; j < j_end10; j++) {
            for (int i = (-1), i_end11 = 3; i < i_end11; i++) {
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
    for (int k = 0, k_end12 = 6; k < k_end12; k++) {
        sum = sum + float2(spline((float(k - 2) - f.x) / 1.5f), spline((float(k - 2) - f.y) / 1.5f));
    }
    for (int j = 0, j_end13 = 6; j < j_end13; j++) {
        float y = spline((float(j - 2) - f.y) / 1.5f);
        for (int i = 0, i_end14 = 6; i < i_end14; i++) {
            float x = spline((float(i - 2) - f.x) / 1.5f);
            if ((y > 0.0f) && (x > 0.0f)) {
                if (spread <= 1.0f) {
                    lit += x * y * cube_lit(light_map, width, s, int2(i - 2, j - 2));
                } else {
                    float2 q = t + (float2(float(i - 2), float(j - 2)) - f) * spread;
                    lit += x * y * cube_smooth(light_map, width, s, int2(int2(floor(q))) - base, q - floor(q));
                }
            }
        }
    }
    return lit / max(sum.x * sum.y, 1e-6f);
}

inline __attribute__((always_inline)) S2_Near near_lamp_buf0(constant float4* lamps, int i, float3 place) {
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
    return S2_Near{way, fade, sqrt(square)};
}

inline __attribute__((always_inline)) float2 map_uv_buf1(constant float4* lamps, float2 place) {
    float2 uv = (place - lamps[0].xy) * lamps[0].z;
    return float2(uv.x, select(uv.y, 1.0f - uv.y, lamps[1].z > 0.5f));
}

inline __attribute__((always_inline)) S2_GridLamp grid_lamp_buf2(constant float4* lamps, texture2d<float> light_map, int width, int at, float3 place, float3 n, bool inside, int taps) {
    S2_GridLamp lamp = S2_GridLamp{float3(0.0f), n, 0.0f, 1.0f};
    float4 source = number(light_map, width, at);
    float3 delta = source.xyz - place;
    float square = dot(delta, delta);
    if (square >= source.w * source.w) {
        return lamp;
    }
    float3 way = delta * (1.0f / sqrt(max(square, 1e-6f)));
)"
R"(    float facing = dot(n, way);
    if ((!inside) && (facing <= 0.0f)) {
        return lamp;
    }
    float fade = 1.0f - square / (source.w * source.w);
    float4 energy = number(light_map, width, at + 1);
    float emits = 1.0f;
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

inline __attribute__((always_inline)) float4 bounced_buf3(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n) {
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
    float total = 0.0f;
    float4 all_ = float4(0.0f);
    float all_total = 0.0f;
    for (int i = 0, i_end15 = 8; i < i_end15; i++) {
        if ((phone && (i == 4)) && (total >= 0.05f)) {
            break;
        }
        float3 corner = float3(float(i % 2), float((i / 2) % 2), float(i / 4));
        float weight = 0.0f;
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
        float seen = 1.0f;
        if (flag(head.w, 16)) {
            float3 to_probe = select(n, (-delta) / max(distance_, 1e-5f), distance_ > 1e-5f);
            float facing = 0.5f * dot(to_probe, n) + 0.5f;
            float3 off = delta + n * (0.24f / grid.w);
            float reach = length(off);
            float v = 1.0f;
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
        float sky = 0.0f;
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

inline __attribute__((always_inline)) S2_Lit grid_light_buf4(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float4 from_probes = bounced_buf3(lamps, light_map, place, n);
    S2_Lit lit = S2_Lit{from_probes.xyz * bounce, float3(0.0f), from_probes.w};
    float3 cell = floor((place - lamps[21].xyz) * lamps[21].w);
    if (!inside_grid(cell, lamps[22].xyz)) {
        return lit;
    }
    int width = int(lamps[22].w);
    float4 head = number(light_map, width, cell_number(cell, lamps[22].xyz));
    float power = mix(8.0f, 256.0f, (1.0f - rough) * (1.0f - rough));
    for (int i = 0, i_end16 = int(head.y); i < i_end16; i++) {
        S2_GridLamp lamp = grid_lamp_buf2(lamps, light_map, width, int(head.x) + i * 2, place, n, false, 6);
        if (lamp.facing <= 0.0f) {
            continue;
        }
        float3 between = lamp.way + eye;
        float3 half_ = between * (1.0f / sqrt(max(dot(between, between), 1e-6f)));
        lit.diffuse = lit.diffuse + lamp.light * lamp.facing;
        lit.shine = lit.shine + lamp.light * (lamp.facing * powr(max(dot(n, half_), 0.0f), power) * (power + 8.0f) * 0.04f) * lamp.shines;
    }
    return lit;
}

inline __attribute__((always_inline)) bool has_grid_buf5(constant float4* lamps) {
    return lamps[22].x > 0.0f;
}

inline __attribute__((always_inline)) float3 simple_light_buf6(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place, float3 n, float3 eye, float shine) {
    if (has_grid_buf5(lamps)) {
        S2_Lit lit = grid_light_buf4(lamps, light_map, place, n, eye, 0.5f, 1.0f);
        return lit.diffuse + lit.shine * shine;
    }
    float3 c = float3(0.0f);
    if (lamps[0].w > 0.5f) {
        float2 uv = map_uv_buf1(lamps, place.xz);
        float3 m = light_map.sample(light_sampler, uv, level(0.0f)).xyz * (lamps[1].y * map_fade(uv));
        c = m * (0.4f + 0.3f * max(n.y, 0.0f));
        if (shine > 0.6f) {
            float4 clouds = lamps[2];
            float wave = sin(place.x * 3.1f + clouds.x * 9.0f) * sin(place.z * 2.7f - clouds.y * 7.0f) + 0.6f * sin((place.x + place.z) * 4.7f - clouds.x * 13.0f);
            c = c + m * (shine * (0.25f + 0.35f * wave * wave));
        }
    }
    for (int i = 0, i_end17 = min(int(lamps[1].x), 8); i < i_end17; i++) {
        S2_Near lamp = near_lamp_buf0(lamps, i, place);
        float part = (max(dot(n, lamp.way), 0.0f) - 0.5f) * 0.6f;
        c = c + lamps[13 + i].xyz * (lamp.fade * (part + powr(max(dot(n, normalize(lamp.way + eye)), 0.0f), 40.0f) * shine));
    }
    return max(c, float3(0.0f));
}

inline __attribute__((always_inline)) float cloud_shade_buf7(constant float4* lamps, float3 place) {
    float much = lamps[3].x;
    if (much <= 0.0f) {
        return 1.0f;
    }
    float4 clouds = lamps[2];
    float2 q = place.xz * clouds.z + clouds.xy;
    float v = (sin(q.x) * sin(q.y * 1.31f) + 0.6f * sin(q.x * 2.13f + q.y * 1.71f + 1.7f) * sin(q.y * 2.37f - q.x * 0.93f)) * 0.4f + 0.5f;
    return 1.0f - smoothstep(1.0f - clouds.w, 1.25f - clouds.w, v) * much;
}

#if NEMI_HDR
inline __attribute__((always_inline)) float3 decode(float3 c) {
    {
        return from_srgb(c);
    }
}

#endif
#if !NEMI_HDR
inline __attribute__((always_inline)) float3 decode(float3 c) {
    return c * c;
}

#endif
inline __attribute__((always_inline)) float3 fogged(float3 colour, float3 fog, float density, float distance_) {
    return mix(colour, fog, 1.0f - exp((-distance_) * density));
}

#if NEMI_HDR
inline __attribute__((always_inline)) float3 encode(float3 c) {
    {
        return max(c, float3(0.0f));
    }
}

inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    {
        return max(c, float3(0.0f));
    }
}

#endif
#if !NEMI_HDR
inline __attribute__((always_inline)) float3 encode(float3 c) {
    return sqrt(c);
}

inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    if (map) {
        return clamp(c * (2.51f * c + 0.03f) / (c * (2.43f * c + 0.59f) + 0.14f), float3(0.0f), float3(1.0f));
    }
    return clamp(c, float3(0.0f), float3(1.0f));
}

#endif
inline __attribute__((always_inline)) float3 mirrored_buf0(constant float4* lamps, texture2d<float> reflection, sampler reflection_sampler, float2 pixel, float3 c, float3 place, float3 n, float3 eye, bool flat) {
    float4 sky = lamps[3];
    if (sky.y <= 0.0f) {
        return c;
    }
    float4 clouds = lamps[2];
    float2 waves = float2(sin(place.z * 3.0f + clouds.x * 11.0f), sin(place.x * 2.6f - clouds.y * 9.0f));
    float2 at = float2(1.0f - pixel.x * sky.z, pixel.y * sky.w) + select(waves * 0.006f, waves * 0.0015f + n.xz * 0.012f, flat);
    float share = select(0.08f, 0.12f, flat) + 0.45f * powr(1.0f - max(dot(n, eye), 0.0f), 3.0f);
    return mix(c, reflection.sample(reflection_sampler, at, level(0.0f)).xyz, share * sky.y);
}

inline __attribute__((always_inline)) S2_Near near_lamp_buf1(constant float4* lamps, int i, float3 place) {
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
    return S2_Near{way, fade, sqrt(square)};
}

inline __attribute__((always_inline)) float2 map_uv_buf2(constant float4* lamps, float2 place) {
    float2 uv = (place - lamps[0].xy) * lamps[0].z;
    return float2(uv.x, select(uv.y, 1.0f - uv.y, lamps[1].z > 0.5f));
}

inline __attribute__((always_inline)) S2_GridLamp grid_lamp_buf3(constant float4* lamps, texture2d<float> light_map, int width, int at, float3 place, float3 n, bool inside, int taps) {
    S2_GridLamp lamp = S2_GridLamp{float3(0.0f), n, 0.0f, 1.0f};
    float4 source = number(light_map, width, at);
    float3 delta = source.xyz - place;
    float square = dot(delta, delta);
    if (square >= source.w * source.w) {
)"
R"(        return lamp;
    }
    float3 way = delta * (1.0f / sqrt(max(square, 1e-6f)));
    float facing = dot(n, way);
    if ((!inside) && (facing <= 0.0f)) {
        return lamp;
    }
    float fade = 1.0f - square / (source.w * source.w);
    float4 energy = number(light_map, width, at + 1);
    float emits = 1.0f;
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

inline __attribute__((always_inline)) float4 bounced_buf4(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n) {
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
    float total = 0.0f;
    float4 all_ = float4(0.0f);
    float all_total = 0.0f;
    for (int i = 0, i_end18 = 8; i < i_end18; i++) {
        if ((phone && (i == 4)) && (total >= 0.05f)) {
            break;
        }
        float3 corner = float3(float(i % 2), float((i / 2) % 2), float(i / 4));
        float weight = 0.0f;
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
        float seen = 1.0f;
        if (flag(head.w, 16)) {
            float3 to_probe = select(n, (-delta) / max(distance_, 1e-5f), distance_ > 1e-5f);
            float facing = 0.5f * dot(to_probe, n) + 0.5f;
            float3 off = delta + n * (0.24f / grid.w);
            float reach = length(off);
            float v = 1.0f;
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
        float sky = 0.0f;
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

inline __attribute__((always_inline)) S2_Lit grid_light_buf5(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float4 from_probes = bounced_buf4(lamps, light_map, place, n);
    S2_Lit lit = S2_Lit{from_probes.xyz * bounce, float3(0.0f), from_probes.w};
    float3 cell = floor((place - lamps[21].xyz) * lamps[21].w);
    if (!inside_grid(cell, lamps[22].xyz)) {
        return lit;
    }
    int width = int(lamps[22].w);
    float4 head = number(light_map, width, cell_number(cell, lamps[22].xyz));
    float power = mix(8.0f, 256.0f, (1.0f - rough) * (1.0f - rough));
    for (int i = 0, i_end19 = int(head.y); i < i_end19; i++) {
        S2_GridLamp lamp = grid_lamp_buf3(lamps, light_map, width, int(head.x) + i * 2, place, n, false, 6);
        if (lamp.facing <= 0.0f) {
            continue;
        }
        float3 between = lamp.way + eye;
        float3 half_ = between * (1.0f / sqrt(max(dot(between, between), 1e-6f)));
        lit.diffuse = lit.diffuse + lamp.light * lamp.facing;
        lit.shine = lit.shine + lamp.light * (lamp.facing * powr(max(dot(n, half_), 0.0f), power) * (power + 8.0f) * 0.04f) * lamp.shines;
    }
    return lit;
}

inline __attribute__((always_inline)) bool has_grid_buf6(constant float4* lamps) {
    return lamps[22].x > 0.0f;
}

inline __attribute__((always_inline)) float3 simple_light_buf7(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place, float3 n, float3 eye, float shine) {
    if (has_grid_buf6(lamps)) {
        S2_Lit lit = grid_light_buf5(lamps, light_map, place, n, eye, 0.5f, 1.0f);
        return lit.diffuse + lit.shine * shine;
    }
    float3 c = float3(0.0f);
    if (lamps[0].w > 0.5f) {
        float2 uv = map_uv_buf2(lamps, place.xz);
        float3 m = light_map.sample(light_sampler, uv, level(0.0f)).xyz * (lamps[1].y * map_fade(uv));
        c = m * (0.4f + 0.3f * max(n.y, 0.0f));
        if (shine > 0.6f) {
            float4 clouds = lamps[2];
            float wave = sin(place.x * 3.1f + clouds.x * 9.0f) * sin(place.z * 2.7f - clouds.y * 7.0f) + 0.6f * sin((place.x + place.z) * 4.7f - clouds.x * 13.0f);
            c = c + m * (shine * (0.25f + 0.35f * wave * wave));
        }
    }
    for (int i = 0, i_end20 = min(int(lamps[1].x), 8); i < i_end20; i++) {
        S2_Near lamp = near_lamp_buf1(lamps, i, place);
        float part = (max(dot(n, lamp.way), 0.0f) - 0.5f) * 0.6f;
        c = c + lamps[13 + i].xyz * (lamp.fade * (part + powr(max(dot(n, normalize(lamp.way + eye)), 0.0f), 40.0f) * shine));
    }
    return max(c, float3(0.0f));
}

inline __attribute__((always_inline)) float cloud_shade_buf8(constant float4* lamps, float3 place) {
    float much = lamps[3].x;
    if (much <= 0.0f) {
        return 1.0f;
    }
    float4 clouds = lamps[2];
    float2 q = place.xz * clouds.z + clouds.xy;
    float v = (sin(q.x) * sin(q.y * 1.31f) + 0.6f * sin(q.x * 2.13f + q.y * 1.71f + 1.7f) * sin(q.y * 2.37f - q.x * 0.93f)) * 0.4f + 0.5f;
    return 1.0f - smoothstep(1.0f - clouds.w, 1.25f - clouds.w, v) * much;
}

)");

} // namespace plain

namespace lit {

inline constexpr const char* kVertex = R"(
struct View {
    mat4x4 view_projection;
    vec4 options;
    vec4 day;
};

struct LitCorner {
    vec4 position;
    vec2 uv;
    vec4 colour;
    vec4 team;
    vec4 place;
};

layout(std140) uniform U0 { View u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec2 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
layout(location = 3) in vec4 _p2vs_location3;
layout(location = 4) in vec4 _p2vs_location4;
smooth out vec2 _vs2fs_location0;
smooth out vec4 _vs2fs_location1;
smooth out vec4 _vs2fs_location2;
smooth out vec4 _vs2fs_location3;

void main() {
    vec3 at_1 = _p2vs_location0;
    vec2 uv_1 = _p2vs_location1;
    vec4 paint_1 = _p2vs_location2;
    vec4 team_1 = _p2vs_location3;
    vec4 place_1 = _p2vs_location4;
    mat4x4 _e7 = u0.view_projection;
    LitCorner _tmp_return = LitCorner((_e7 * vec4(at_1, 1.0)), uv_1, paint_1, team_1, place_1);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.colour;
    _vs2fs_location2 = _tmp_return.team;
    _vs2fs_location3 = _tmp_return.place;
    return;
}

)";

inline constexpr const char* kFragment = R"(
struct View {
    mat4x4 view_projection;
    vec4 options;
    vec4 day;
};

struct LitCorner {
    vec4 position;
    vec2 uv;
    vec4 colour;
    vec4 team;
    vec4 place;
};

struct S3_Frame {
    mat4x4 view_projection;
    mat4x4 sun_projection;
    mat4x4 from_clip;
    vec4 sun;
    vec4 sun_colour;
    vec4 sky;
    vec4 ground;
    vec4 fog;
    vec4 eye;
    vec4 shadow;
    vec4 quality;
    vec4 field;
    vec4 field_height;
    vec4 view;
    vec4 screen_rays;
    mat4x4 far_sun_projection;
    vec4 far_sun;
};

struct S4_SunPlace {
    vec2 uv;
    float depth;
    bool outside;
    vec2 slope;
    float footprint;
};

#if !defined(NEMI_NO_LIGHT_GRID)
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

#endif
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

layout(std140) uniform U0 { View u0; };

layout(std140) uniform U1 { S3_Frame u1; };

layout(std140) uniform U2 { vec4 u2[83]; };

#if defined(NEMI_HW_SHADOW)
uniform highp sampler2DShadow tex0;

#endif
#if !defined(NEMI_HW_SHADOW)
uniform highp sampler2D tex0;

#endif
uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
smooth in vec4 _vs2fs_location2;
smooth in vec4 _vs2fs_location3;
layout(location = 0) out vec4 _fs2p_location0;

float map_fade(vec2 uv_1) {
    vec2 edge_1 = min(uv_1, (vec2(1.0) - uv_1));
    return clamp((min(edge_1.x, edge_1.y) * 7.0), 0.0, 1.0);
}

#if NEMI_HDR
vec3 from_srgb(vec3 display_1) {
    vec3 c_1 = max(display_1, vec3(0.0));
    vec3 low_1 = (c_1 / vec3(12.92));
    vec3 high_1 = pow(((c_1 + vec3(0.055)) / vec3(1.055)), vec3(2.4));
    return vec3(((c_1.x <= 0.04045) ? low_1.x : high_1.x), ((c_1.y <= 0.04045) ? low_1.y : high_1.y), ((c_1.z <= 0.04045) ? low_1.z : high_1.z));
}

#endif
vec3 in_team(vec3 c_1, vec4 team_1) {
    float much_1 = ((clamp(((min(c_1.x, c_1.z) - c_1.y) * 4.0), 0.0, 1.0) * clamp((1.0 - (abs((c_1.x - c_1.z)) * 4.0)), 0.0, 1.0)) * team_1.w);
    return mix(c_1, (team_1.xyz * max(c_1.x, c_1.z)), much_1);
}

vec3 first_row(mat4x4 m_1) {
    return vec3(m_1[0].x, m_1[1].x, m_1[2].x);
}

vec3 third_row(mat4x4 m_1) {
    return vec3(m_1[0].z, m_1[1].z, m_1[2].z);
}

vec2 plane_slope(S3_Frame frame_1, vec3 n_1) {
    vec3 _e3 = first_row(frame_1.sun_projection);
    vec3 ax_1 = (0.5 * _e3);
    mat4x4 m_1 = frame_1.sun_projection;
    vec3 up_1 = (0.5 * vec3(m_1[0].y, m_1[1].y, m_1[2].y));
    vec3 ay_1 = ((frame_1.shadow.x > 0.5) ? -(up_1) : up_1);
    vec3 _e25 = third_row(frame_1.sun_projection);
    vec3 az_1 = (frame_1.shadow.y * _e25);
    float turned_1 = dot(n_1, az_1);
    if ((abs(turned_1) > 1e-8)) {
        return ((-(vec2((dot(n_1, ax_1) / max(dot(ax_1, ax_1), 1e-12)), (dot(n_1, ay_1) / max(dot(ay_1, ay_1), 1e-12)))) * dot(az_1, az_1)) / vec2(turned_1));
    }
    return vec2(0.0);
}

float depth_in_metre(S3_Frame frame_1) {
    vec3 _e2 = third_row(frame_1.sun_projection);
    return (length(_e2) * frame_1.shadow.y);
}

float uv_in_metre(S3_Frame frame_1) {
    vec3 _e2 = first_row(frame_1.sun_projection);
    return (0.5 * length(_e2));
}

S4_SunPlace sun_place(S3_Frame frame_1, vec3 place_1, vec3 n_1, bool flat_1) {
    float off_1 = 0.0;
    vec2 slope_1 = vec2(0.0);
    float back_1 = (1.0 - clamp(dot(n_1, normalize(frame_1.sun.xyz)), 0.0, 1.0));
    off_1 = frame_1.quality.w;
    mat4x4 projection_1 = frame_1.sun_projection;
    vec4 shadow_1 = frame_1.shadow;
    float _e38 = off_1;
    vec3 place_2 = (place_1 + ((n_1 * _e38) * (0.35 + back_1)));
    vec4 clip_1 = (projection_1 * vec4(place_2, 1.0));
    vec3 p_1 = (clip_1.xyz / vec3(clip_1.w));
    vec2 uv_1 = ((p_1.xy * 0.5) + vec2(0.5));
    vec3 p_2 = vec3(uv_1.x, ((shadow_1.x > 0.5) ? (1.0 - uv_1.y) : uv_1.y), ((p_1.z * shadow_1.y) + shadow_1.z));
    bool outside_1 = (((((p_2.x <= 0.0) || (p_2.x >= 1.0)) || (p_2.y <= 0.0)) || (p_2.y >= 1.0)) || (p_2.z >= 1.0));
    if ((((frame_1.quality.x < 2.0)) || (frame_1.quality.y < 0.5))) {
        return S4_SunPlace(p_2.xy, p_2.z, outside_1, vec2(0.0), 1.0);
    }
    vec2 dx_1 = dFdx(p_2.xy);
    vec2 dy_1 = dFdy(p_2.xy);
    float zx_1 = dFdx(p_2.z);
    float zy_1 = dFdy(p_2.z);
    float det_1 = ((dx_1.x * dy_1.y) - (dx_1.y * dy_1.x));
    slope_1 = ((abs(det_1) > 1e-10) ? (vec2(((dy_1.y * zx_1) - (dx_1.y * zy_1)), ((dx_1.x * zy_1) - (dy_1.x * zx_1))) / vec2(det_1)) : vec2(0.0));
    if (flat_1) {
        vec2 _e151 = plane_slope(frame_1, n_1);
        slope_1 = _e151;
    }
    float _e152 = depth_in_metre(frame_1);
    float _e155 = uv_in_metre(frame_1);
    float steepest_1 = ((2.0 * _e152) / max(_e155, 1e-6));
    vec2 _e159 = slope_1;
    float steep_1 = length(_e159);
    if ((steep_1 > steepest_1)) {
        vec2 _e162 = slope_1;
        slope_1 = (_e162 * (steepest_1 / steep_1));
    }
    vec2 _e167 = slope_1;
    return S4_SunPlace(p_2.xy, p_2.z, outside_1, _e167, max(length(dx_1), length(dy_1)));
}

#if defined(NEMI_HW_SHADOW)
float sun_depth(vec2 uv_1) {
    {
        return 1.0;
    }
}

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
vec2 disk(int i_1) {
    vec4 row_1 = vec4(0.0);
    int two_1 = (i_1 / 2);
    if ((two_1 < 4)) {
        row_1 = mat4x4(vec4(-0.613, 0.617, 0.17, -0.04), vec4(-0.299, 0.791, 0.645, 0.493), vec4(-0.651, 0.717, 0.421, 0.027), vec4(-0.817, -0.271, -0.705, -0.668))[two_1];
    } else {
        if ((two_1 < 8)) {
            row_1 = mat4x4(vec4(0.977, -0.108, 0.063, -0.233), vec4(0.346, -0.894, -0.272, 0.416), vec4(-0.025, 0.919, -0.389, -0.144), vec4(0.733, -0.627, 0.282, 0.512))[(two_1 - 4)];
        } else {
            row_1 = mat4x4(vec4(-0.9, 0.16, 0.88, 0.25), vec4(-0.48, -0.86, 0.49, 0.86), vec4(-0.08, -0.98, 0.97, -0.36), vec4(-0.96, -0.36, 0.41, -0.73))[(two_1 - 8)];
        }
    }
    vec4 _e80 = row_1;
    vec4 _e82 = row_1;
    return (((i_1 - 2 * (i_1 / 2)) == 1) ? _e82.zw : _e80.xy);
}

#if defined(NEMI_HW_SHADOW)
vec2 before_surface(vec2 uv_1, float depth_1, vec2 slope_1) {
    {
        return vec2(0.0);
    }
}

float plane_compare(highp sampler2DShadow sun_map_1, vec2 uv_1, float depth_1, vec2 slope_1) {
    {
        float _e5 = sun_compare(sun_map_1, uv_1, depth_1);
        return _e5;
    }
}

float sun_light(S3_Frame frame_1, highp sampler2DShadow sun_map_1, S4_SunPlace at_1, vec2 pixel_1, float soft_1, bool flat_1) {
    float r_1 = 0.0;
    float few_1 = 0.0;
    int i_1 = 0;
    vec2 found_1 = vec2(0.0);
    int i_2 = -1;
    vec2 o_1 = vec2(0.0);
    vec2 tap_1 = vec2(0.0);
    vec2 way_1 = vec2(1.0, 0.0);
    float total_1 = 0.0;
    int i_3 = 0;
    vec2 turn_1 = vec2(1.0, 0.0);
    float lit_1 = 0.0;
    int i_4 = 0;
    if (((frame_1.quality.y < 0.5) || at_1.outside)) {
        return 1.0;
    }
    if ((frame_1.quality.x < 0.9)) {
        float _e21 = sun_depth(at_1.uv);
        return step(at_1.depth, _e21);
    }
    if ((frame_1.quality.x < 2.0)) {
        float _e29 = sun_compare(sun_map_1, at_1.uv, at_1.depth);
        return _e29;
    }
    r_1 = frame_1.quality.z;
    if ((frame_1.quality.x < 5.0)) {
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e68 = i_1;
                i_1 = (_e68 + 1);
            }
            loop_init_1 = false;
            int _e42 = i_1;
            if ((_e42 < 4)) {
            } else {
                break;
            }
            {
                int _e44 = i_1;
                int _e48 = i_1;
                float _e56 = r_1;
                vec2 o_2 = ((vec2(float((_e44 - 2 * (_e44 / 2))), float((_e48 / 2))) - vec2(0.5)) * _e56);
                float _e58 = few_1;
                float _e65 = sun_compare(sun_map_1, (at_1.uv + o_2), (at_1.depth + dot(at_1.slope, o_2)));
                few_1 = (_e58 + _e65);
            }
        }
        float _e70 = few_1;
        return (_e70 * 0.25);
    }
    float texel_1 = frame_1.shadow.w;
    if ((frame_1.quality.y > 1.5)) {
        bool large_1 = (flat_1 && (at_1.footprint < texel_1));
        float _e82 = r_1;
        float search_1 = min(_e82, (texel_1 * 6.0));
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e153 = i_2;
                i_2 = (_e153 + 1);
            }
            loop_init_2 = false;
            int _e92 = i_2;
            if ((_e92 < 16)) {
            } else {
                break;
            }
            {
                o_1 = vec2(0.0);
                int _e97 = i_2;
                if ((_e97 >= 0)) {
                    int _e100 = i_2;
                    vec2 _e101 = disk(_e100);
                    o_1 = (_e101 * search_1);
                }
                if (large_1) {
                    vec2 _e103 = found_1;
                    vec2 _e105 = o_1;
                    vec2 _e109 = o_1;
                    vec2 _e113 = before_surface((at_1.uv + _e105), (at_1.depth + dot(at_1.slope, _e109)), at_1.slope);
                    found_1 = (_e103 + _e113);
                } else {
                    vec2 _e116 = o_1;
                    tap_1 = (at_1.uv + _e116);
                    if (flat_1) {
                        vec2 _e119 = tap_1;
                        tap_1 = clamp(((floor((_e119 / vec2(texel_1))) + vec2(0.5)) * texel_1), vec2((0.5 * texel_1)), vec2((1.0 - (0.5 * texel_1))));
                    }
                    vec2 _e138 = tap_1;
                    vec2 _e143 = tap_1;
                    float _e144 = sun_depth(_e143);
                    float gap_1 = ((at_1.depth + dot(at_1.slope, (_e138 - at_1.uv))) - _e144);
                    if ((gap_1 > 1e-6)) {
                        vec2 _e148 = found_1;
                        found_1 = (_e148 + vec2(gap_1, 1.0));
                    }
                }
            }
        }
        float _e156 = found_1.y;
        if (((_e156 == 0.0) && (soft_1 <= 0.0))) {
            if (flat_1) {
                float _e165 = plane_compare(sun_map_1, at_1.uv, at_1.depth, at_1.slope);
                return _e165;
            }
            return 1.0;
        }
        float _e168 = found_1.x;
        float _e170 = found_1.y;
        float _e174 = depth_in_metre(frame_1);
        float _e180 = uv_in_metre(frame_1);
        float half_shade_1 = ((((_e168 / max(_e170, 1.0)) / max(_e174, 1e-6)) * 0.05) * _e180);
        float _e182 = r_1;
        float _e188 = r_1;
        r_1 = min(clamp(half_shade_1, min(_e182, (texel_1 * (large_1 ? 1.5 : 0.5))), _e188), search_1);
)"
R"(        float _e196 = r_1;
        if ((((flat_1 && !(large_1)) && (soft_1 <= 0.0)) && (_e196 <= texel_1))) {
            float _e202 = plane_compare(sun_map_1, at_1.uv, at_1.depth, at_1.slope);
            return _e202;
        }
    }
    if ((soft_1 > 0.0)) {
        float _e208 = uv_in_metre(frame_1);
        float inside_1 = (clamp(soft_1, 0.0, 1.0) * _e208);
        float _e210 = r_1;
        float _e211 = r_1;
        r_1 = sqrt(((_e210 * _e211) + (inside_1 * inside_1)));
    }
    float part_1 = fract(frame_1.quality.x);
    if ((part_1 <= 0.25)) {
        int i_end_1 = ((frame_1.quality.x > 16.0) ? 128 : 64);
        vec2 turn_2 = ((i_end_1 == 128) ? vec2(-0.7373689, 0.6754903) : vec2(0.0874257, -0.996171));
        bool loop_init_3 = true;
        while(true) {
            if (!loop_init_3) {
                int _e295 = i_3;
                i_3 = (_e295 + 1);
            }
            loop_init_3 = false;
            int _e245 = i_3;
            if ((_e245 < i_end_1)) {
            } else {
                break;
            }
            {
                int _e247 = i_3;
                float square_1 = (1.0 - sqrt((1.0 - ((float((_e247 * (128 / i_end_1))) + 0.5) / 128.0))));
                vec2 _e261 = way_1;
                float _e264 = r_1;
                vec2 o_3 = ((_e261 * sqrt(square_1)) * _e264);
                float _e266 = total_1;
                float _e273 = sun_compare(sun_map_1, (at_1.uv + o_3), (at_1.depth + dot(at_1.slope, o_3)));
                total_1 = (_e266 + _e273);
                float _e276 = way_1.x;
                float _e280 = way_1.y;
                float _e285 = way_1.x;
                float _e289 = way_1.y;
                way_1 = vec2(((_e276 * turn_2.x) - (_e280 * turn_2.y)), ((_e285 * turn_2.y) + (_e289 * turn_2.x)));
            }
        }
        float _e297 = total_1;
        return (_e297 / float(i_end_1));
    }
    float _e306 = r_1;
    if (((part_1 <= 0.6) && (_e306 >= (texel_1 * 3.2)))) {
        float angle_1 = (6.2831855 * fract(((52.982918 * fract(dot(pixel_1, vec2(0.06711056, 0.00583715)))) + (floor((frame_1.eye.w * 60.0)) * 0.618034))));
        turn_1 = vec2(cos(angle_1), sin(angle_1));
    }
    int count_1 = int(frame_1.quality.x);
    int i_end_2 = min(count_1, 24);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e376 = i_4;
            i_4 = (_e376 + 1);
        }
        loop_init_4 = false;
        int _e341 = i_4;
        if ((_e341 < i_end_2)) {
        } else {
            break;
        }
        {
            int _e343 = i_4;
            vec2 _e344 = disk(_e343);
            float _e347 = turn_1.x;
            float _e351 = turn_1.y;
            float _e356 = turn_1.y;
            float _e360 = turn_1.x;
            float _e364 = r_1;
            vec2 o_4 = (vec2(((_e344.x * _e347) - (_e344.y * _e351)), ((_e344.x * _e356) + (_e344.y * _e360))) * _e364);
            float _e366 = lit_1;
            float _e373 = sun_compare(sun_map_1, (at_1.uv + o_4), (at_1.depth + dot(at_1.slope, o_4)));
            lit_1 = (_e366 + _e373);
        }
    }
    float _e378 = lit_1;
    return (_e378 / float(count_1));
}

#endif
#if !defined(NEMI_HW_SHADOW)
vec2 before_surface(highp sampler2D sun_map_1, vec2 uv_1, float depth_1, vec2 slope_1) {
    vec2 sums_1 = vec2(0.0);
    int i_1 = 0;
    vec2 all_1 = vec2(vec2(ivec2(uvec2(textureSize(sun_map_1, 0).xy))));
    vec2 p_1 = ((uv_1 * all_1) - vec2(0.5));
    vec2 f_1 = fract(p_1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e75 = i_1;
            i_1 = (_e75 + 1);
        }
        loop_init_1 = false;
        int _e20 = i_1;
        if ((_e20 < 4)) {
        } else {
            break;
        }
        {
            int _e22 = i_1;
            int _e26 = i_1;
            vec2 corner_1 = vec2(float((_e22 - 2 * (_e22 / 2))), float((_e26 / 2)));
            vec2 weight_1 = mix((vec2(1.0) - f_1), f_1, corner_1);
            vec2 tap_1 = ((clamp((floor(p_1) + corner_1), vec2(0.0), (all_1 - vec2(1.0))) + vec2(0.5)) / all_1);
            float _e50 = sun_depth(sun_map_1, tap_1);
            float gap_1 = ((depth_1 + dot(slope_1, (tap_1 - uv_1))) - _e50);
            float hidden_1 = smoothstep(0.0, max(2e-6, (0.25 * dot(abs(slope_1), (vec2(1.0) / all_1)))), gap_1);
            vec2 _e63 = sums_1;
            sums_1 = (_e63 + (((weight_1.x * weight_1.y) * hidden_1) * vec2(max(gap_1, 0.0), 1.0)));
        }
    }
    vec2 _e77 = sums_1;
    return _e77;
}

float plane_compare(highp sampler2D sun_map_1, vec2 uv_1, float depth_1, vec2 slope_1) {
    float lit_1 = 0.0;
    int i_1 = 0;
    vec2 all_1 = vec2(vec2(ivec2(uvec2(textureSize(sun_map_1, 0).xy))));
    vec2 p_1 = ((uv_1 * all_1) - vec2(0.5));
    vec2 f_1 = fract(p_1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e59 = i_1;
            i_1 = (_e59 + 1);
        }
        loop_init_1 = false;
        int _e20 = i_1;
        if ((_e20 < 4)) {
        } else {
            break;
        }
        {
            int _e22 = i_1;
            int _e26 = i_1;
            vec2 corner_1 = vec2(float((_e22 - 2 * (_e22 / 2))), float((_e26 / 2)));
            vec2 tap_1 = ((clamp((floor(p_1) + corner_1), vec2(0.0), (all_1 - vec2(1.0))) + vec2(0.5)) / all_1);
            vec2 weight_1 = mix((vec2(1.0) - f_1), f_1, corner_1);
            float _e47 = lit_1;
            float _e54 = sun_depth(sun_map_1, tap_1);
            lit_1 = (_e47 + ((weight_1.x * weight_1.y) * step((depth_1 + dot(slope_1, (tap_1 - uv_1))), _e54)));
        }
    }
    float _e61 = lit_1;
    return _e61;
}

float sun_light(S3_Frame frame_1, highp sampler2D sun_map_1, S4_SunPlace at_1, vec2 pixel_1, float soft_1, bool flat_1) {
    float r_1 = 0.0;
    float few_1 = 0.0;
    int i_1 = 0;
    vec2 found_1 = vec2(0.0);
    int i_2 = -1;
    vec2 o_1 = vec2(0.0);
    vec2 tap_1 = vec2(0.0);
    vec2 way_1 = vec2(1.0, 0.0);
    float total_1 = 0.0;
    int i_3 = 0;
    vec2 turn_1 = vec2(1.0, 0.0);
    float lit_1 = 0.0;
    int i_4 = 0;
    if (((frame_1.quality.y < 0.5) || at_1.outside)) {
        return 1.0;
    }
    if ((frame_1.quality.x < 0.9)) {
        float _e21 = sun_depth(sun_map_1, at_1.uv);
        return step(at_1.depth, _e21);
    }
    if ((frame_1.quality.x < 2.0)) {
        float _e29 = sun_compare(sun_map_1, at_1.uv, at_1.depth);
        return _e29;
    }
    r_1 = frame_1.quality.z;
    if ((frame_1.quality.x < 5.0)) {
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e68 = i_1;
                i_1 = (_e68 + 1);
            }
            loop_init_1 = false;
            int _e42 = i_1;
            if ((_e42 < 4)) {
            } else {
                break;
            }
            {
                int _e44 = i_1;
                int _e48 = i_1;
                float _e56 = r_1;
                vec2 o_2 = ((vec2(float((_e44 - 2 * (_e44 / 2))), float((_e48 / 2))) - vec2(0.5)) * _e56);
                float _e58 = few_1;
                float _e65 = sun_compare(sun_map_1, (at_1.uv + o_2), (at_1.depth + dot(at_1.slope, o_2)));
                few_1 = (_e58 + _e65);
            }
        }
        float _e70 = few_1;
        return (_e70 * 0.25);
    }
    float texel_1 = frame_1.shadow.w;
    if ((frame_1.quality.y > 1.5)) {
        bool large_1 = (flat_1 && (at_1.footprint < texel_1));
        float _e82 = r_1;
        float search_1 = min(_e82, (texel_1 * 6.0));
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e153 = i_2;
                i_2 = (_e153 + 1);
            }
            loop_init_2 = false;
            int _e92 = i_2;
            if ((_e92 < 16)) {
            } else {
                break;
            }
            {
                o_1 = vec2(0.0);
                int _e97 = i_2;
                if ((_e97 >= 0)) {
                    int _e100 = i_2;
                    vec2 _e101 = disk(_e100);
                    o_1 = (_e101 * search_1);
                }
                if (large_1) {
                    vec2 _e103 = found_1;
                    vec2 _e105 = o_1;
                    vec2 _e109 = o_1;
                    vec2 _e113 = before_surface(sun_map_1, (at_1.uv + _e105), (at_1.depth + dot(at_1.slope, _e109)), at_1.slope);
                    found_1 = (_e103 + _e113);
                } else {
                    vec2 _e116 = o_1;
                    tap_1 = (at_1.uv + _e116);
                    if (flat_1) {
                        vec2 _e119 = tap_1;
                        tap_1 = clamp(((floor((_e119 / vec2(texel_1))) + vec2(0.5)) * texel_1), vec2((0.5 * texel_1)), vec2((1.0 - (0.5 * texel_1))));
                    }
                    vec2 _e138 = tap_1;
                    vec2 _e143 = tap_1;
                    float _e144 = sun_depth(sun_map_1, _e143);
                    float gap_1 = ((at_1.depth + dot(at_1.slope, (_e138 - at_1.uv))) - _e144);
                    if ((gap_1 > 1e-6)) {
                        vec2 _e148 = found_1;
                        found_1 = (_e148 + vec2(gap_1, 1.0));
                    }
                }
            }
        }
        float _e156 = found_1.y;
        if (((_e156 == 0.0) && (soft_1 <= 0.0))) {
            if (flat_1) {
                float _e165 = plane_compare(sun_map_1, at_1.uv, at_1.depth, at_1.slope);
                return _e165;
            }
            return 1.0;
        }
        float _e168 = found_1.x;
        float _e170 = found_1.y;
        float _e174 = depth_in_metre(frame_1);
        float _e180 = uv_in_metre(frame_1);
        float half_shade_1 = ((((_e168 / max(_e170, 1.0)) / max(_e174, 1e-6)) * 0.05) * _e180);
        float _e182 = r_1;
        float _e188 = r_1;
        r_1 = min(clamp(half_shade_1, min(_e182, (texel_1 * (large_1 ? 1.5 : 0.5))), _e188), search_1);
        float _e196 = r_1;
        if ((((flat_1 && !(large_1)) && (soft_1 <= 0.0)) && (_e196 <= texel_1))) {
            float _e202 = plane_compare(sun_map_1, at_1.uv, at_1.depth, at_1.slope);
            return _e202;
        }
    }
    if ((soft_1 > 0.0)) {
        float _e208 = uv_in_metre(frame_1);
        float inside_1 = (clamp(soft_1, 0.0, 1.0) * _e208);
        float _e210 = r_1;
        float _e211 = r_1;
        r_1 = sqrt(((_e210 * _e211) + (inside_1 * inside_1)));
    }
    float part_1 = fract(frame_1.quality.x);
    if ((part_1 <= 0.25)) {
        int i_end_1 = ((frame_1.quality.x > 16.0) ? 128 : 64);
        vec2 turn_2 = ((i_end_1 == 128) ? vec2(-0.7373689, 0.6754903) : vec2(0.0874257, -0.996171));
        bool loop_init_3 = true;
        while(true) {
            if (!loop_init_3) {
                int _e295 = i_3;
                i_3 = (_e295 + 1);
            }
            loop_init_3 = false;
            int _e245 = i_3;
            if ((_e245 < i_end_1)) {
            } else {
                break;
            }
            {
                int _e247 = i_3;
                float square_1 = (1.0 - sqrt((1.0 - ((float((_e247 * (128 / i_end_1))) + 0.5) / 128.0))));
                vec2 _e261 = way_1;
                float _e264 = r_1;
                vec2 o_3 = ((_e261 * sqrt(square_1)) * _e264);
                float _e266 = total_1;
                float _e273 = sun_compare(sun_map_1, (at_1.uv + o_3), (at_1.depth + dot(at_1.slope, o_3)));
                total_1 = (_e266 + _e273);
                float _e276 = way_1.x;
                float _e280 = way_1.y;
                float _e285 = way_1.x;
                float _e289 = way_1.y;
                way_1 = vec2(((_e276 * turn_2.x) - (_e280 * turn_2.y)), ((_e285 * turn_2.y) + (_e289 * turn_2.x)));
            }
        }
        float _e297 = total_1;
        return (_e297 / float(i_end_1));
    }
    float _e306 = r_1;
    if (((part_1 <= 0.6) && (_e306 >= (texel_1 * 3.2)))) {
)"
R"(        float angle_1 = (6.2831855 * fract(((52.982918 * fract(dot(pixel_1, vec2(0.06711056, 0.00583715)))) + (floor((frame_1.eye.w * 60.0)) * 0.618034))));
        turn_1 = vec2(cos(angle_1), sin(angle_1));
    }
    int count_1 = int(frame_1.quality.x);
    int i_end_2 = min(count_1, 24);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e376 = i_4;
            i_4 = (_e376 + 1);
        }
        loop_init_4 = false;
        int _e341 = i_4;
        if ((_e341 < i_end_2)) {
        } else {
            break;
        }
        {
            int _e343 = i_4;
            vec2 _e344 = disk(_e343);
            float _e347 = turn_1.x;
            float _e351 = turn_1.y;
            float _e356 = turn_1.y;
            float _e360 = turn_1.x;
            float _e364 = r_1;
            vec2 o_4 = (vec2(((_e344.x * _e347) - (_e344.y * _e351)), ((_e344.x * _e356) + (_e344.y * _e360))) * _e364);
            float _e366 = lit_1;
            float _e373 = sun_compare(sun_map_1, (at_1.uv + o_4), (at_1.depth + dot(at_1.slope, o_4)));
            lit_1 = (_e366 + _e373);
        }
    }
    float _e378 = lit_1;
    return (_e378 / float(count_1));
}

#endif
#if !defined(NEMI_NO_LIGHT_GRID)
vec4 number(highp sampler2D light_map_1, int width_1, int i_1) {
    vec4 _e7 = texelFetch(light_map_1, ivec2((i_1 - width_1 * (i_1 / width_1)), (i_1 / width_1)), 0);
    return _e7;
}

vec3 axis(int i_1) {
    return vec3(((i_1 == 0) ? 1.0 : 0.0), ((i_1 == 1) ? 1.0 : 0.0), ((i_1 == 2) ? 1.0 : 0.0));
}

bool inside_grid(vec3 cell_1, vec3 cells_1) {
    return ((((((cell_1.x >= 0.0) && (cell_1.y >= 0.0)) && (cell_1.z >= 0.0)) && (cell_1.x < cells_1.x)) && (cell_1.y < cells_1.y)) && (cell_1.z < cells_1.z));
}

int cell_number(vec3 cell_1, vec3 cells_1) {
    return int((cell_1.x + (cells_1.x * (cell_1.y + (cells_1.y * cell_1.z)))));
}

bool flag(float flags_1, int bit_1) {
    int _e3 = (int(flags_1) / bit_1);
    return ((_e3 - 2 * (_e3 / 2)) == 1);
}

vec3 cube_side(vec3 v_1) {
    vec3 a_1 = abs(v_1);
    if (((a_1.x >= a_1.y) && (a_1.x >= a_1.z))) {
        return vec3(((v_1.x > 0.0) ? 0.0 : 1.0), (vec2(((v_1.x > 0.0) ? -(v_1.z) : v_1.z), v_1.y) / vec2(a_1.x)));
    }
    if ((a_1.y >= a_1.z)) {
        return vec3(((v_1.y > 0.0) ? 2.0 : 3.0), (vec2(v_1.x, ((v_1.y > 0.0) ? -(v_1.z) : v_1.z)) / vec2(a_1.y)));
    }
    return vec3(((v_1.z > 0.0) ? 4.0 : 5.0), (vec2(((v_1.z > 0.0) ? v_1.x : -(v_1.x)), v_1.y) / vec2(a_1.z)));
}

float probe_sees(vec4 plane_1, vec3 q_1, float distance_1) {
    float square_1 = dot(plane_1.yzw, plane_1.yzw);
    float ratio_1 = dot(plane_1.yzw, q_1);
    if (((ratio_1 > 0.0) && ((ratio_1 * ratio_1) > (((0.0001 * square_1) * distance_1) * distance_1)))) {
        return ((ratio_1 <= (1.0 + (0.03 * sqrt(square_1)))) ? 1.0 : 0.0);
    }
    return (((distance_1 - 0.03) <= plane_1.x) ? 1.0 : 0.0);
}

float probe_shadow(highp sampler2D light_map_1, int width_1, int offset_1, vec3 q_1, float distance_1, bool moments_1) {
    float plain_1 = 0.0;
    vec2 both_1 = vec2(0.0);
    int i_1 = 0;
    vec3 _e6 = cube_side(q_1);
    vec2 texel_1 = ((((_e6.yz * 0.5) + vec2(0.5)) * 4.0) - vec2(0.5));
    vec2 f_1 = fract(texel_1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e80 = i_1;
            i_1 = (_e80 + 1);
        }
        loop_init_1 = false;
        int _e27 = i_1;
        if ((_e27 < 4)) {
        } else {
            break;
        }
        {
            int _e29 = i_1;
            int _e33 = i_1;
            vec2 corner_1 = vec2(float((_e29 - 2 * (_e29 / 2))), float((_e33 / 2)));
            ivec2 p_1 = ivec2(ivec2(clamp((floor(texel_1) + corner_1), vec2(0.0), vec2(3.0))));
            vec2 w_1 = mix((vec2(1.0) - f_1), f_1, corner_1);
            vec4 _e64 = number(light_map_1, width_1, ((((offset_1 + 4) + (int(_e6.x) * 16)) + (p_1.y * 4)) + p_1.x));
            if (moments_1) {
                vec2 _e65 = both_1;
                both_1 = (_e65 + (_e64.xy * (w_1.x * w_1.y)));
            } else {
                float _e72 = plain_1;
                float _e76 = probe_sees(_e64, q_1, distance_1);
                plain_1 = (_e72 + ((w_1.x * w_1.y) * _e76));
            }
        }
    }
    if (!(moments_1)) {
        float _e83 = plain_1;
        return _e83;
    }
    float _e85 = both_1.x;
    if ((distance_1 <= _e85)) {
        return 1.0;
    }
    float _e89 = both_1.y;
    float _e91 = both_1.x;
    float _e93 = both_1.x;
    float spread_1 = max((_e89 - (_e91 * _e93)), 0.0001);
    float _e99 = both_1.x;
    float more_1 = (distance_1 - _e99);
    float part_1 = (spread_1 / (spread_1 + (more_1 * more_1)));
    return ((part_1 * part_1) * part_1);
}

vec3 three_dots(highp sampler2D light_map_1, int width_1, int i_1, vec4 n_1) {
    vec4 _e4 = number(light_map_1, width_1, i_1);
    vec4 _e8 = number(light_map_1, width_1, (i_1 + 1));
    vec4 _e12 = number(light_map_1, width_1, (i_1 + 2));
    return vec3(dot(_e4, n_1), dot(_e8, n_1), dot(_e12, n_1));
}

vec3 cube_way(int side_1, vec2 c_1) {
    if ((side_1 == 0)) {
        return vec3(1.0, c_1.y, -(c_1.x));
    }
    if ((side_1 == 1)) {
        return vec3(-1.0, c_1.y, c_1.x);
    }
    if ((side_1 == 2)) {
        return vec3(c_1.x, 1.0, -(c_1.y));
    }
    if ((side_1 == 3)) {
        return vec3(c_1.x, -1.0, c_1.y);
    }
    if ((side_1 == 4)) {
        return vec3(c_1.x, c_1.y, 1.0);
    }
    return vec3(-(c_1.x), c_1.y, -1.0);
}

ivec3 cube_texel(int resolution_1, int side_1, ivec2 texel_1) {
    if (((((texel_1.x >= 0) && (texel_1.y >= 0)) && (texel_1.x < resolution_1)) && (texel_1.y < resolution_1))) {
        return ivec3(side_1, texel_1);
    }
    vec3 _e30 = cube_way(side_1, ((((vec2(vec2(texel_1)) + vec2(0.5)) * 2.0) / vec2(float(resolution_1))) - vec2(1.0)));
    vec3 _e31 = cube_side(_e30);
    return ivec3(int(_e31.x), min(max(ivec2(ivec2(floor((((_e31.yz * 0.5) + vec2(0.5)) * float(resolution_1))))), ivec2(0)), ivec2((resolution_1 - 1))));
}

int cube_place(S2_Shadow s_1, ivec3 at_1) {
    return ((((s_1.offset + 1) + ((at_1.x * s_1.resolution) * s_1.resolution)) + (at_1.z * s_1.resolution)) + at_1.y);
}

float cube_lit(highp sampler2D light_map_1, int width_1, S2_Shadow s_1, ivec2 by_1) {
    float depth_1 = 0.0;
    ivec3 _e8 = cube_texel(s_1.resolution, s_1.side, (s_1.texel + by_1));
    int _e9 = cube_place(s_1, _e8);
    vec4 _e10 = number(light_map_1, width_1, _e9);
    vec3 _e27 = cube_way(_e8.x, ((((vec2(vec2(_e8.yz)) + vec2(0.5)) * 2.0) / vec2(float(s_1.resolution))) - vec2(1.0)));
    vec3 ray_1 = normalize(_e27);
    float here_1 = dot(_e10.yzw, s_1.way);
    float there_1 = dot(_e10.yzw, ray_1);
    depth_1 = _e10.x;
    if ((((abs(dot(_e10.yzw, s_1.n)) > 0.8) && (abs(here_1) > 0.01)) && ((here_1 * there_1) > 0.0))) {
        float _e50 = depth_1;
        depth_1 = (_e50 * clamp((there_1 / here_1), 0.5, 2.0));
    }
    float _e59 = depth_1;
    return (((s_1.distance_ - s_1.bias) <= _e59) ? 1.0 : 0.0);
}

float cube_smooth(highp sampler2D light_map_1, int width_1, S2_Shadow s_1, ivec2 by_1, vec2 f_1) {
    float _e5 = cube_lit(light_map_1, width_1, s_1, by_1);
    float _e10 = cube_lit(light_map_1, width_1, s_1, (by_1 + ivec2(1, 0)));
    float _e17 = cube_lit(light_map_1, width_1, s_1, (by_1 + ivec2(0, 1)));
    float _e22 = cube_lit(light_map_1, width_1, s_1, (by_1 + ivec2(1, 1)));
    return mix(mix(_e5, _e10, f_1.x), mix(_e17, _e22, f_1.x), f_1.y);
}

float spline(float x_1) {
    float a_1 = abs(x_1);
    if ((a_1 < 1.0)) {
        return ((0.6666667 - (a_1 * a_1)) + (((0.5 * a_1) * a_1) * a_1));
    }
    return ((a_1 < 2.0) ? ((((2.0 - a_1) * (2.0 - a_1)) * (2.0 - a_1)) / 6.0) : 0.0);
}

float cube_shadow(highp sampler2D light_map_1, int width_1, int offset_1, vec3 from_1, vec3 n_1, float facing_1, int most_1) {
    int taps_1 = 0;
    float lit_1 = 0.0;
    int j_1 = 0;
    int i_1 = 0;
    float spread_1 = 1.0;
    vec2 before_1 = vec2(0.0);
    int j_2 = -1;
    int i_2 = 0;
    vec2 sum_1 = vec2(0.0);
    int k_1 = 0;
    int j_3 = 0;
    int i_3 = 0;
    if ((offset_1 <= 0)) {
        return 1.0;
    }
    vec4 _e10 = number(light_map_1, width_1, offset_1);
    int resolution_1 = int(_e10.x);
    float texel_1 = ((2.0 * length(from_1)) / float(resolution_1));
    vec3 p_1 = (from_1 + (n_1 * (texel_1 * (0.5 + (1.5 * sqrt(max((1.0 - (facing_1 * facing_1)), 0.0)))))));
    float distance_1 = length(p_1);
    vec3 way_1 = (p_1 / vec3(max(distance_1, 1e-6)));
    taps_1 = most_1;
    if ((_e10.y < 0.0)) {
        int _e40 = taps_1;
        taps_1 = min(_e40, 4);
    }
    vec3 _e43 = cube_side(way_1);
    vec2 t_1 = ((((_e43.yz * 0.5) + vec2(0.5)) * float(resolution_1)) - vec2(0.5));
    vec2 f_1 = (t_1 - floor(t_1));
    ivec2 base_1 = ivec2(ivec2(floor(t_1)));
    S2_Shadow s_1 = S2_Shadow(offset_1, int(_e43.x), base_1, resolution_1, way_1, n_1, distance_1, (abs(_e10.y) + ((texel_1 * 0.5) * (1.0 - facing_1))));
    int _e71 = taps_1;
    if ((_e71 <= 1)) {
        float _e76 = cube_smooth(light_map_1, width_1, s_1, ivec2(0), f_1);
        return _e76;
    }
    int _e79 = taps_1;
    if ((_e79 < 6)) {
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e134 = j_1;
                j_1 = (_e134 + 1);
            }
            loop_init_1 = false;
            int _e85 = j_1;
            if ((_e85 < 4)) {
            } else {
                break;
            }
            {
                int _e88 = j_1;
                int _e96 = j_1;
                float y_1 = ((_e96 == 0) ? (1.0 - f_1.y) : ((_e88 == 3) ? f_1.y : 1.0));
                i_1 = 0;
                bool loop_init_2 = true;
                while(true) {
                    if (!loop_init_2) {
                        int _e131 = i_1;
                        i_1 = (_e131 + 1);
                    }
                    loop_init_2 = false;
                    int _e103 = i_1;
                    if ((_e103 < 4)) {
                    } else {
                        break;
                    }
                    {
                        int _e106 = i_1;
                        int _e114 = i_1;
                        float x_1 = ((_e114 == 0) ? (1.0 - f_1.x) : ((_e106 == 3) ? f_1.x : 1.0));
                        float _e118 = lit_1;
                        int _e120 = i_1;
                        int _e123 = j_1;
                        float _e127 = cube_lit(light_map_1, width_1, s_1, ivec2((_e120 - 1), (_e123 - 1)));
                        lit_1 = (_e118 + ((x_1 * y_1) * _e127));
                    }
                }
            }
        }
        float _e136 = lit_1;
        return (_e136 / 9.0);
    }
    float source_1 = fract(_e10.x);
    if ((source_1 > 0.0)) {
        bool loop_init_3 = true;
        while(true) {
            if (!loop_init_3) {
                int _e178 = j_2;
                j_2 = (_e178 + 1);
            }
            loop_init_3 = false;
            int _e151 = j_2;
            if ((_e151 < 3)) {
            } else {
                break;
            }
            {
                i_2 = -1;
                bool loop_init_4 = true;
                while(true) {
                    if (!loop_init_4) {
                        int _e175 = i_2;
                        i_2 = (_e175 + 1);
                    }
                    loop_init_4 = false;
                    int _e156 = i_2;
                    if ((_e156 < 3)) {
                    } else {
                        break;
                    }
                    {
                        int _e159 = i_2;
                        int _e160 = j_2;
                        ivec3 _e163 = cube_texel(resolution_1, s_1.side, (base_1 + ivec2(_e159, _e160)));
                        int _e164 = cube_place(s_1, _e163);
                        vec4 _e165 = number(light_map_1, width_1, _e164);
                        float d_1 = _e165.x;
)"
R"(                        if ((d_1 < (distance_1 - s_1.bias))) {
                            vec2 _e170 = before_1;
                            before_1 = (_e170 + vec2(d_1, 1.0));
                        }
                    }
                }
            }
        }
        float _e181 = before_1.y;
        if ((_e181 > 0.0)) {
            float _e185 = before_1.x;
            float _e187 = before_1.y;
            float caster_1 = (_e185 / _e187);
            spread_1 = clamp((((source_1 * (distance_1 - caster_1)) / max(caster_1, 0.001)) / max((texel_1 * 1.5), 1e-6)), 1.0, 2.0);
        }
    }
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e232 = k_1;
            k_1 = (_e232 + 1);
        }
        loop_init_5 = false;
        int _e208 = k_1;
        if ((_e208 < 6)) {
        } else {
            break;
        }
        {
            vec2 _e210 = sum_1;
            int _e211 = k_1;
            float _e219 = spline(((float((_e211 - 2)) - f_1.x) / 1.5));
            int _e220 = k_1;
            float _e228 = spline(((float((_e220 - 2)) - f_1.y) / 1.5));
            sum_1 = (_e210 + vec2(_e219, _e228));
        }
    }
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            int _e310 = j_3;
            j_3 = (_e310 + 1);
        }
        loop_init_6 = false;
        int _e237 = j_3;
        if ((_e237 < 6)) {
        } else {
            break;
        }
        {
            int _e239 = j_3;
            float _e247 = spline(((float((_e239 - 2)) - f_1.y) / 1.5));
            i_3 = 0;
            bool loop_init_7 = true;
            while(true) {
                if (!loop_init_7) {
                    int _e307 = i_3;
                    i_3 = (_e307 + 1);
                }
                loop_init_7 = false;
                int _e251 = i_3;
                if ((_e251 < 6)) {
                } else {
                    break;
                }
                {
                    int _e253 = i_3;
                    float _e261 = spline(((float((_e253 - 2)) - f_1.x) / 1.5));
                    if (((_e247 > 0.0) && (_e261 > 0.0))) {
                        float _e267 = spread_1;
                        if ((_e267 <= 1.0)) {
                            float _e270 = lit_1;
                            int _e272 = i_3;
                            int _e275 = j_3;
                            float _e279 = cube_lit(light_map_1, width_1, s_1, ivec2((_e272 - 2), (_e275 - 2)));
                            lit_1 = (_e270 + ((_e261 * _e247) * _e279));
                        } else {
                            int _e282 = i_3;
                            int _e286 = j_3;
                            float _e292 = spread_1;
                            vec2 q_1 = (t_1 + ((vec2(float((_e282 - 2)), float((_e286 - 2))) - f_1) * _e292));
                            float _e295 = lit_1;
                            float _e303 = cube_smooth(light_map_1, width_1, s_1, (ivec2(ivec2(floor(q_1))) - base_1), (q_1 - floor(q_1)));
                            lit_1 = (_e295 + ((_e261 * _e247) * _e303));
                        }
                    }
                }
            }
        }
    }
    float _e312 = lit_1;
    float _e314 = sum_1.x;
    float _e316 = sum_1.y;
    return (_e312 / max((_e314 * _e316), 1e-6));
}

#endif
S2_Near near_lamp_buf0_(int i_1, vec3 place_1) {
    float fade_1 = 0.0;
    vec4 _e6 = u2[(5 + i_1)];
    vec3 to_1 = (_e6.xyz - place_1);
    float square_1 = dot(to_1, to_1);
    float radius_1 = u2[(5 + i_1)].w;
    float left_1 = clamp((1.0 - (square_1 / (radius_1 * radius_1))), 0.0, 1.0);
    fade_1 = (left_1 * left_1);
    vec3 way_1 = (to_1 * (1.0 / sqrt(max(square_1, 1e-6))));
    vec4 spot_1 = u2[(26 + i_1)];
    if ((spot_1.w > -1.5)) {
        float _e45 = u2[(13 + i_1)].w;
        float cone_1 = smoothstep(spot_1.w, _e45, dot(-(way_1), spot_1.xyz));
        float _e50 = fade_1;
        fade_1 = ((_e50 * cone_1) * cone_1);
    }
    float _e53 = fade_1;
    return S2_Near(way_1, _e53, sqrt(square_1));
}

vec2 map_uv_buf1_(vec2 place_1) {
    vec4 _e3 = u2[0];
    float _e9 = u2[0].z;
    vec2 uv_1 = ((place_1 - _e3.xy) * _e9);
    float _e19 = u2[1].z;
    return vec2(uv_1.x, ((_e19 > 0.5) ? (1.0 - uv_1.y) : uv_1.y));
}

#if defined(NEMI_NO_LIGHT_GRID)
S2_Lit grid_light_buf4_(vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    {
        return S2_Lit(vec3(0.0), vec3(0.0), 1.0);
    }
}

bool has_grid_buf5_() {
    {
        return false;
    }
}

vec3 simple_light_buf6_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float shine_1) {
    vec3 c_1 = vec3(0.0);
    int i_1 = 0;
    bool _e6 = has_grid_buf5_();
    if (_e6) {
        S2_Lit _e9 = grid_light_buf4_(place_1, n_1, eye_1, 0.5, 1.0);
        return (_e9.diffuse + (_e9.shine * shine_1));
    }
    float _e20 = u2[0].w;
    if ((_e20 > 0.5)) {
        vec2 _e24 = map_uv_buf1_(place_1.xz);
        vec4 _e26 = textureLod(light_map_1, vec2(_e24), 0.0);
        float _e31 = u2[1].y;
        float _e32 = map_fade(_e24);
        vec3 m_1 = (_e26.xyz * (_e31 * _e32));
        c_1 = (m_1 * (0.4 + (0.3 * max(n_1.y, 0.0))));
        if ((shine_1 > 0.6)) {
            vec4 clouds_1 = u2[2];
            float wave_1 = ((sin(((place_1.x * 3.1) + (clouds_1.x * 9.0))) * sin(((place_1.z * 2.7) - (clouds_1.y * 7.0)))) + (0.6 * sin((((place_1.x + place_1.z) * 4.7) - (clouds_1.x * 13.0)))));
            vec3 _e78 = c_1;
            c_1 = (_e78 + (m_1 * (shine_1 * (0.25 + ((0.35 * wave_1) * wave_1)))));
        }
    }
    float _e90 = u2[1].x;
    int i_end_1 = min(int(_e90), 8);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e131 = i_1;
            i_1 = (_e131 + 1);
        }
        loop_init_1 = false;
        int _e96 = i_1;
        if ((_e96 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e98 = i_1;
            S2_Near _e99 = near_lamp_buf0_(_e98, place_1);
            float part_1 = ((max(dot(n_1, _e99.way), 0.0) - 0.5) * 0.6);
            vec3 _e108 = c_1;
            int _e110 = i_1;
            vec4 _e114 = u2[(13 + _e110)];
            c_1 = (_e108 + (_e114.xyz * (_e99.fade * (part_1 + (pow(max(dot(n_1, normalize((_e99.way + eye_1))), 0.0), 40.0) * shine_1)))));
        }
    }
    vec3 _e133 = c_1;
    return max(_e133, vec3(0.0));
}

#endif
#if !defined(NEMI_NO_LIGHT_GRID)
S2_GridLamp grid_lamp_buf2_(highp sampler2D light_map_1, int width_1, int at_1, vec3 place_1, vec3 n_1, bool inside_1, int taps_1) {
    S2_GridLamp lamp_1 = S2_GridLamp(vec3(0.0), vec3(0.0), 0.0, 0.0);
    float emits_1 = 1.0;
    lamp_1 = S2_GridLamp(vec3(0.0), n_1, 0.0, 1.0);
    vec4 _e13 = number(light_map_1, width_1, at_1);
    vec3 delta_1 = (_e13.xyz - place_1);
    float square_1 = dot(delta_1, delta_1);
    if ((square_1 >= (_e13.w * _e13.w))) {
        S2_GridLamp _e21 = lamp_1;
        return _e21;
    }
    vec3 way_1 = (delta_1 * (1.0 / sqrt(max(square_1, 1e-6))));
    float facing_1 = dot(n_1, way_1);
    if ((!(inside_1) && (facing_1 <= 0.0))) {
        S2_GridLamp _e33 = lamp_1;
        return _e33;
    }
    float fade_1 = (1.0 - (square_1 / (_e13.w * _e13.w)));
    vec4 _e42 = number(light_map_1, width_1, (at_1 + 1));
    if ((_e42.w > 0.0)) {
        vec4 _e50 = number(light_map_1, width_1, int(_e42.w));
        if ((_e50.z > 0.5)) {
            lamp_1.shines = 0.0;
            vec4 _e58 = number(light_map_1, width_1, int(_e50.w));
            emits_1 = max(dot(_e58.xyz, -(way_1)), 0.0);
        }
    }
    float _e64 = emits_1;
    if ((_e64 <= 0.0)) {
        S2_GridLamp _e67 = lamp_1;
        return _e67;
    }
    float _e79 = cube_shadow(light_map_1, width_1, int(_e42.w), -(delta_1), ((facing_1 < 0.0) ? -(n_1) : n_1), (inside_1 ? max(abs(facing_1), 0.05) : facing_1), taps_1);
    vec4 _e84 = u2[23];
    float _e93 = emits_1;
    lamp_1.light = ((((_e42.xyz * _e84.xyz) * ((fade_1 * fade_1) / (1.0 + square_1))) * _e79) * _e93);
    lamp_1.way = way_1;
    lamp_1.facing = facing_1;
    S2_GridLamp _e97 = lamp_1;
    return _e97;
}

vec4 bounced_buf3_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1) {
    bool local_1 = false;
    int last_1 = 0;
    vec4 sum_1 = vec4(0.0);
    float total_1 = 0.0;
    vec4 all_1 = vec4(0.0);
    float all_total_1 = 0.0;
    int i_1 = 0;
    vec3 corner_1 = vec3(0.0);
    float weight_1 = 0.0;
    float space_1 = 0.0;
    float seen_1 = 0.0;
    float v_1 = 0.0;
    vec3 value_1 = vec3(0.0);
    bool local_2 = false;
    bool local_3 = false;
    float sky_1 = 0.0;
    vec4 result_1 = vec4(0.0);
    vec4 other_1 = vec4(0.0);
    bool local_4 = false;
    float _e6 = u2[22].w;
    int width_1 = int(_e6);
    float _e11 = u2[23].w;
    if (!((_e11 < 0.5))) {
        vec4 _e18 = number(light_map_1, width_1, 0);
        local_1 = (_e18.z <= 0.0);
    } else {
        local_1 = true;
    }
    bool _e23 = local_1;
    if (_e23) {
        return vec4(0.0, 0.0, 0.0, 1.0);
    }
    vec4 grid_1 = u2[21];
    vec4 _e34 = u2[22];
    vec3 cells_1 = _e34.xyz;
    vec3 at_1 = (((place_1 - grid_1.xyz) * grid_1.w) - vec3(0.5));
    vec3 f_1 = fract(at_1);
    float _e47 = u2[23].w;
    bool phone_1 = (_e47 < 1.5);
    int first_1 = ((f_1.x >= f_1.y) ? ((f_1.x >= f_1.z) ? 0 : 2) : ((f_1.y >= f_1.z) ? 1 : 2));
    last_1 = ((f_1.x <= f_1.y) ? ((f_1.x <= f_1.z) ? 0 : 2) : ((f_1.y <= f_1.z) ? 1 : 2));
    int _e83 = last_1;
    if ((first_1 == _e83)) {
        int _e86 = (first_1 + 2);
        last_1 = (_e86 - 3 * (_e86 / 3));
    }
    int _e91 = last_1;
    int middle_1 = ((3 - first_1) - _e91);
    vec3 _e93 = axis(first_1);
    vec3 _e94 = axis(middle_1);
    int _e95 = last_1;
    vec3 _e96 = axis(_e95);
    vec3 parts_1 = vec3(dot(f_1, _e93), dot(f_1, _e94), dot(f_1, _e96));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e396 = i_1;
            i_1 = (_e396 + 1);
        }
        loop_init_1 = false;
        int _e114 = i_1;
        if ((_e114 < 8)) {
        } else {
            break;
        }
        {
            int _e116 = i_1;
            float _e120 = total_1;
            if (((phone_1 && (_e116 == 4)) && (_e120 >= 0.05))) {
                break;
            }
            int _e124 = i_1;
            int _e128 = i_1;
            int _e130 = (_e128 / 2);
            int _e134 = i_1;
            corner_1 = vec3(float((_e124 - 2 * (_e124 / 2))), float((_e130 - 2 * (_e130 / 2))), float((_e134 / 4)));
            weight_1 = 0.0;
            if (phone_1) {
                int _e142 = i_1;
                if ((_e142 == 0)) {
                    corner_1 = vec3(0.0);
                    weight_1 = (1.0 - parts_1.x);
                }
                int _e150 = i_1;
                if ((_e150 == 1)) {
                    corner_1 = _e93;
                    weight_1 = (parts_1.x - parts_1.y);
                }
                int _e156 = i_1;
                if ((_e156 == 2)) {
                    corner_1 = (_e93 + _e94);
                    weight_1 = (parts_1.y - parts_1.z);
                }
                int _e163 = i_1;
                if ((_e163 == 3)) {
                    corner_1 = ((_e93 + _e94) + _e96);
                    weight_1 = parts_1.z;
                }
                int _e169 = i_1;
                if ((_e169 == 4)) {
                    corner_1 = _e96;
                }
                int _e172 = i_1;
                if ((_e172 == 5)) {
                    corner_1 = _e94;
                }
                int _e175 = i_1;
                if ((_e175 == 6)) {
                    corner_1 = (_e93 + _e96);
                }
                int _e179 = i_1;
                if ((_e179 == 7)) {
                    corner_1 = (_e94 + _e96);
                }
            }
            vec3 _e184 = corner_1;
            vec3 cell_1 = (floor(at_1) + _e184);
            vec3 _e189 = corner_1;
)"
R"(            vec3 w_1 = mix((vec3(1.0) - f_1), f_1, _e189);
            space_1 = ((w_1.x * w_1.y) * w_1.z);
            if (!(phone_1)) {
                float _e198 = space_1;
                weight_1 = _e198;
            }
            bool _e199 = inside_grid(cell_1, cells_1);
            float _e201 = weight_1;
            float _e202 = space_1;
            if ((!(_e199) || (max(_e201, _e202) <= 1e-6))) {
                continue;
            }
            int _e207 = cell_number(cell_1, cells_1);
            vec4 _e208 = number(light_map_1, width_1, _e207);
            int offset_1 = int(_e208.z);
            if ((offset_1 <= 0)) {
                continue;
            }
            vec3 delta_1 = (place_1 - (grid_1.xyz + ((cell_1 + vec3(0.5)) / vec3(grid_1.w))));
            float distance_1 = length(delta_1);
            seen_1 = 1.0;
            bool _e227 = flag(_e208.w, 16);
            if (_e227) {
                vec3 to_probe_1 = ((distance_1 > 1e-5) ? (-(delta_1) / vec3(max(distance_1, 1e-5))) : n_1);
                float facing_1 = ((0.5 * dot(to_probe_1, n_1)) + 0.5);
                vec3 off_1 = (delta_1 + (n_1 * (0.24 / grid_1.w)));
                float reach_1 = length(off_1);
                v_1 = 1.0;
                if ((reach_1 > 1e-5)) {
                    float _e252 = probe_shadow(light_map_1, width_1, offset_1, off_1, reach_1, true);
                    v_1 = max(_e252, 0.05);
                }
                float _e255 = v_1;
                if ((_e255 < 0.2)) {
                    float _e258 = v_1;
                    float _e259 = v_1;
                    float _e261 = v_1;
                    v_1 = (((_e258 * _e259) * _e261) * 25.0);
                }
                float _e268 = v_1;
                seen_1 = (((facing_1 * facing_1) + 0.2) * _e268);
            } else {
                if ((distance_1 > 1e-5)) {
                    float _e273 = probe_shadow(light_map_1, width_1, offset_1, delta_1, distance_1, false);
                    seen_1 = _e273;
                }
            }
            float _e274 = weight_1;
            float _e275 = seen_1;
            weight_1 = (_e274 * _e275);
            float _e277 = space_1;
            float _e278 = seen_1;
            space_1 = (_e277 * _e278);
            float _e280 = weight_1;
            float _e281 = space_1;
            if ((max(_e280, _e281) <= 0.0)) {
                continue;
            }
            vec4 side_1 = vec4(1.0, n_1);
            value_1 = vec3(0.0);
            bool _e292 = flag(_e208.w, 1);
            if (_e292) {
                vec3 _e293 = three_dots(light_map_1, width_1, offset_1, side_1);
                vec4 _e296 = u2[23];
                value_1 = (_e293 * _e296.xyz);
            }
            bool _e301 = flag(_e208.w, 2);
            if (_e301) {
                vec4 _e306 = u2[24];
                vec4 _e310 = u2[24];
                local_2 = (dot(_e306.xyz, _e310.xyz) > 0.0);
            } else {
                local_2 = false;
            }
            bool _e316 = local_2;
            if (_e316) {
                vec3 _e317 = value_1;
                vec3 _e320 = three_dots(light_map_1, width_1, (offset_1 + 100), side_1);
                vec4 _e323 = u2[24];
                value_1 = (_e317 + (_e320 * _e323.xyz));
            }
            bool _e329 = flag(_e208.w, 4);
            if (_e329) {
                vec4 _e334 = u2[25];
                vec4 _e338 = u2[25];
                local_3 = (dot(_e334.xyz, _e338.xyz) > 0.0);
            } else {
                local_3 = false;
            }
            bool _e344 = local_3;
            if (_e344) {
                vec3 _e345 = value_1;
                vec3 _e348 = three_dots(light_map_1, width_1, (offset_1 + 103), side_1);
                vec4 _e351 = u2[25];
                value_1 = (_e345 + (_e348 * _e351.xyz));
            }
            sky_1 = 0.0;
            bool _e359 = flag(_e208.w, 8);
            if (_e359) {
                vec4 _e362 = number(light_map_1, width_1, (offset_1 + 106));
                sky_1 = clamp((dot(_e362, side_1) / max(0.1, (0.5 + (0.5 * n_1.y)))), 0.0, 1.0);
            }
            vec3 _e375 = value_1;
            float _e379 = sky_1;
            vec4 light_1 = vec4(max(_e375, vec3(0.0)), _e379);
            vec4 _e381 = sum_1;
            float _e382 = weight_1;
            sum_1 = (_e381 + (light_1 * _e382));
            float _e385 = total_1;
            float _e386 = weight_1;
            total_1 = (_e385 + _e386);
            if (phone_1) {
                vec4 _e388 = all_1;
                float _e389 = space_1;
                all_1 = (_e388 + (light_1 * _e389));
                float _e392 = all_total_1;
                float _e393 = space_1;
                all_total_1 = (_e392 + _e393);
            }
        }
    }
    float _e401 = total_1;
    if ((_e401 > 1e-5)) {
        vec4 _e404 = sum_1;
        float _e405 = total_1;
        result_1 = (_e404 / vec4(_e405));
    }
    float _e408 = total_1;
    if ((phone_1 && (_e408 < 0.05))) {
        float _e415 = all_total_1;
        if ((_e415 > 1e-5)) {
            vec4 _e418 = all_1;
            float _e419 = all_total_1;
            other_1 = (_e418 / vec4(_e419));
        }
        vec4 _e422 = other_1;
        vec4 _e423 = result_1;
        float _e424 = total_1;
        result_1 = mix(_e422, _e423, smoothstep(0.005, 0.05, _e424));
    }
    vec4 _e430 = number(light_map_1, width_1, 0);
    bool _e433 = flag(_e430.w, 8);
    if (_e433) {
        bool _e440 = inside_grid(((place_1 - grid_1.xyz) * grid_1.w), cells_1);
        local_4 = _e440;
    } else {
        local_4 = false;
    }
    bool known_1 = local_4;
    vec4 _e443 = result_1;
    float _e446 = result_1.w;
    return vec4(_e443.xyz, (known_1 ? _e446 : 1.0));
}

S2_Lit grid_light_buf4_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    S2_Lit lit_1 = S2_Lit(vec3(0.0), vec3(0.0), 0.0);
    int i_1 = 0;
    vec4 _e7 = bounced_buf3_(light_map_1, place_1, n_1);
    lit_1 = S2_Lit((_e7.xyz * bounce_1), vec3(0.0), _e7.w);
    vec4 _e17 = u2[21];
    float _e23 = u2[21].w;
    vec3 cell_1 = floor(((place_1 - _e17.xyz) * _e23));
    vec4 _e28 = u2[22];
    bool _e30 = inside_grid(cell_1, _e28.xyz);
    if (!(_e30)) {
        S2_Lit _e32 = lit_1;
        return _e32;
    }
    float _e36 = u2[22].w;
    int width_1 = int(_e36);
    vec4 _e40 = u2[22];
    int _e42 = cell_number(cell_1, _e40.xyz);
    vec4 _e43 = number(light_map_1, width_1, _e42);
    float power_1 = mix(8.0, 256.0, ((1.0 - rough_1) * (1.0 - rough_1)));
    int i_end_1 = int(_e43.y);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e106 = i_1;
            i_1 = (_e106 + 1);
        }
        loop_init_1 = false;
        int _e56 = i_1;
        if ((_e56 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e60 = i_1;
            S2_GridLamp _e66 = grid_lamp_buf2_(light_map_1, width_1, (int(_e43.x) + (_e60 * 2)), place_1, n_1, false, 6);
            if ((_e66.facing <= 0.0)) {
                continue;
            }
            vec3 between_1 = (_e66.way + eye_1);
            vec3 half_1 = (between_1 * (1.0 / sqrt(max(dot(between_1, between_1), 1e-6))));
            vec3 _e81 = lit_1.diffuse;
            lit_1.diffuse = (_e81 + (_e66.light * _e66.facing));
            vec3 _e88 = lit_1.shine;
            lit_1.shine = (_e88 + ((_e66.light * (((_e66.facing * pow(max(dot(n_1, half_1), 0.0), power_1)) * (power_1 + 8.0)) * 0.04)) * _e66.shines));
        }
    }
    S2_Lit _e108 = lit_1;
    return _e108;
}

bool has_grid_buf5_() {
    float _e4 = u2[22].x;
    return (_e4 > 0.0);
}

vec3 simple_light_buf6_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float shine_1) {
    vec3 c_1 = vec3(0.0);
    int i_1 = 0;
    bool _e6 = has_grid_buf5_();
    if (_e6) {
        S2_Lit _e9 = grid_light_buf4_(light_map_1, place_1, n_1, eye_1, 0.5, 1.0);
        return (_e9.diffuse + (_e9.shine * shine_1));
    }
    float _e20 = u2[0].w;
    if ((_e20 > 0.5)) {
        vec2 _e24 = map_uv_buf1_(place_1.xz);
        vec4 _e26 = textureLod(light_map_1, vec2(_e24), 0.0);
        float _e31 = u2[1].y;
        float _e32 = map_fade(_e24);
        vec3 m_1 = (_e26.xyz * (_e31 * _e32));
        c_1 = (m_1 * (0.4 + (0.3 * max(n_1.y, 0.0))));
        if ((shine_1 > 0.6)) {
            vec4 clouds_1 = u2[2];
            float wave_1 = ((sin(((place_1.x * 3.1) + (clouds_1.x * 9.0))) * sin(((place_1.z * 2.7) - (clouds_1.y * 7.0)))) + (0.6 * sin((((place_1.x + place_1.z) * 4.7) - (clouds_1.x * 13.0)))));
            vec3 _e78 = c_1;
            c_1 = (_e78 + (m_1 * (shine_1 * (0.25 + ((0.35 * wave_1) * wave_1)))));
        }
    }
    float _e90 = u2[1].x;
    int i_end_1 = min(int(_e90), 8);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e131 = i_1;
            i_1 = (_e131 + 1);
        }
        loop_init_1 = false;
        int _e96 = i_1;
        if ((_e96 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e98 = i_1;
            S2_Near _e99 = near_lamp_buf0_(_e98, place_1);
            float part_1 = ((max(dot(n_1, _e99.way), 0.0) - 0.5) * 0.6);
            vec3 _e108 = c_1;
            int _e110 = i_1;
            vec4 _e114 = u2[(13 + _e110)];
            c_1 = (_e108 + (_e114.xyz * (_e99.fade * (part_1 + (pow(max(dot(n_1, normalize((_e99.way + eye_1))), 0.0), 40.0) * shine_1)))));
        }
    }
    vec3 _e133 = c_1;
    return max(_e133, vec3(0.0));
}

#endif
float cloud_shade_buf7_(vec3 place_1) {
    float much_1 = u2[3].x;
    if ((much_1 <= 0.0)) {
        return 1.0;
    }
    vec4 clouds_1 = u2[2];
    vec2 q_1 = ((place_1.xz * clouds_1.z) + clouds_1.xy);
    float v_1 = ((((sin(q_1.x) * sin((q_1.y * 1.31))) + ((0.6 * sin((((q_1.x * 2.13) + (q_1.y * 1.71)) + 1.7))) * sin(((q_1.y * 2.37) - (q_1.x * 0.93))))) * 0.4) + 0.5);
    return (1.0 - (smoothstep((1.0 - clouds_1.w), (1.25 - clouds_1.w), v_1) * much_1));
}

#if NEMI_HDR
void main() {
    LitCorner corner_1 = LitCorner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3);
    float open_1 = 0.0;
    vec3 light_1 = vec3(0.0);
    View view_1 = u0;
    S3_Frame frame_1 = u1;
    vec4 t_1 = texture(tex2, vec2(corner_1.uv));
    vec3 to_sun_1 = normalize(frame_1.sun.xyz);
    vec3 up_1 = vec3(0.0, 1.0, 0.0);
    bool stands_1 = (corner_1.place.w > 0.0);
    vec3 n_1 = (stands_1 ? to_sun_1 : up_1);
    vec3 place_1 = (corner_1.place.xyz + (stands_1 ? (to_sun_1 * (corner_1.place.w + (frame_1.quality.w * 3.0))) : vec3(0.0)));
    S4_SunPlace _e36 = sun_place(frame_1, place_1, n_1, false);
    if ((t_1.w < view_1.options.x)) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    float _e44 = cloud_shade_buf7_(place_1);
    open_1 = _e44;
    if ((view_1.options.y > 0.5)) {
        float _e50 = open_1;
        float _e57 = sun_light(frame_1, tex0, _e36, corner_1.position.xy, 0.0, false);
        open_1 = (_e50 * _e57);
    }
    float _e75 = open_1;
    light_1 = ((frame_1.sky.xyz * frame_1.sky.xyz) + ((frame_1.sun_colour.xyz * frame_1.sun_colour.xyz) * ((frame_1.sun.w * max(to_sun_1.y, 0.0)) * _e75)));
    vec3 _e80 = light_1;
    vec3 _e88 = simple_light_buf6_(tex1, place_1, up_1, normalize((frame_1.eye.xyz - place_1)), 0.0);
    light_1 = (_e80 + _e88);
    vec3 _e92 = in_team(t_1.xyz, corner_1.team);
    vec3 _e93 = light_1;
    vec3 share_1 = (_e93 / view_1.day.xyz);
    float a_1 = (t_1.w * corner_1.colour.w);
    {
        vec3 _e104 = from_srgb((_e92 * corner_1.colour.xyz));
        _fs2p_location0 = vec4((_e104 * min(share_1, vec3(2.56))), a_1);
        return;
    }
}

#endif
#if !NEMI_HDR
void main() {
)"
R"(    LitCorner corner_1 = LitCorner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3);
    float open_1 = 0.0;
    vec3 light_1 = vec3(0.0);
    View view_1 = u0;
    S3_Frame frame_1 = u1;
    vec4 t_1 = texture(tex2, vec2(corner_1.uv));
    vec3 to_sun_1 = normalize(frame_1.sun.xyz);
    vec3 up_1 = vec3(0.0, 1.0, 0.0);
    bool stands_1 = (corner_1.place.w > 0.0);
    vec3 n_1 = (stands_1 ? to_sun_1 : up_1);
    vec3 place_1 = (corner_1.place.xyz + (stands_1 ? (to_sun_1 * (corner_1.place.w + (frame_1.quality.w * 3.0))) : vec3(0.0)));
    S4_SunPlace _e36 = sun_place(frame_1, place_1, n_1, false);
    if ((t_1.w < view_1.options.x)) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    float _e44 = cloud_shade_buf7_(place_1);
    open_1 = _e44;
    if ((view_1.options.y > 0.5)) {
        float _e50 = open_1;
        float _e57 = sun_light(frame_1, tex0, _e36, corner_1.position.xy, 0.0, false);
        open_1 = (_e50 * _e57);
    }
    float _e75 = open_1;
    light_1 = ((frame_1.sky.xyz * frame_1.sky.xyz) + ((frame_1.sun_colour.xyz * frame_1.sun_colour.xyz) * ((frame_1.sun.w * max(to_sun_1.y, 0.0)) * _e75)));
    vec3 _e80 = light_1;
    vec3 _e88 = simple_light_buf6_(tex1, place_1, up_1, normalize((frame_1.eye.xyz - place_1)), 0.0);
    light_1 = (_e80 + _e88);
    vec3 _e92 = in_team(t_1.xyz, corner_1.team);
    vec3 _e93 = light_1;
    vec3 share_1 = (_e93 / view_1.day.xyz);
    float a_1 = (t_1.w * corner_1.colour.w);
    _fs2p_location0 = vec4(((_e92 * min(sqrt(share_1), vec3(1.6))) * corner_1.colour.xyz), a_1);
    return;
}

#endif
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct View {
    float4x4 view_projection;
    float4 options;
    float4 day;
};

struct LitCorner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float4 colour [[user(locn1)]];
    float4 team [[user(locn2)]];
    float4 place [[user(locn3)]];
};

struct S3_Frame {
    float4x4 view_projection;
    float4x4 sun_projection;
    float4x4 from_clip;
    float4 sun;
    float4 sun_colour;
    float4 sky;
    float4 ground;
    float4 fog;
    float4 eye;
    float4 shadow;
    float4 quality;
    float4 field;
    float4 field_height;
    float4 view;
    float4 screen_rays;
    float4x4 far_sun_projection;
    float4 far_sun;
};

struct S4_SunPlace {
    float2 uv;
    float depth;
    bool outside;
    float2 slope;
    float footprint;
};

struct S2_Shadow {
    int offset;
    int side;
    int2 texel;
    int resolution;
    float3 way;
    float3 n;
    float distance_;
    float bias_;
};

struct S2_GridLamp {
    float3 light;
    float3 way;
    float facing;
    float shines;
};

struct S2_Lit {
    float3 diffuse;
    float3 shine;
    float open;
};

struct S2_Near {
    float3 way;
    float fade;
    float distance_;
};

inline __attribute__((always_inline)) float map_fade(float2 uv) {
    float2 edge = min(uv, 1.0f - uv);
    return clamp(min(edge.x, edge.y) * 7.0f, 0.0f, 1.0f);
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
inline __attribute__((always_inline)) float3 in_team(float3 c, float4 team) {
    float much = clamp((min(c.x, c.z) - c.y) * 4.0f, 0.0f, 1.0f) * clamp(1.0f - abs(c.x - c.z) * 4.0f, 0.0f, 1.0f) * team.w;
    return mix(c, team.xyz * max(c.x, c.z), much);
}

inline __attribute__((always_inline)) float2 map_uv_buf0(constant float4* lamps, float2 place) {
    float2 uv = (place - lamps[0].xy) * lamps[0].z;
    return float2(uv.x, select(uv.y, 1.0f - uv.y, lamps[1].z > 0.5f));
}

inline __attribute__((always_inline)) bool are_bound_buf1(constant float4* lamps) {
    return abs(lamps[1].y - 4.0f) < 0.01f;
}

inline __attribute__((always_inline)) float3 ground_light_buf2(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place) {
    if ((!are_bound_buf1(lamps)) || (lamps[0].w < 0.5f)) {
        return float3(0.0f);
    }
    float2 uv = map_uv_buf0(lamps, place.xz);
    return light_map.sample(light_sampler, uv, level(0.0f)).xyz * (lamps[1].y * map_fade(uv));
}

inline __attribute__((always_inline)) float3 tint_of_day_buf3(constant float4* lamps) {
    return select(float3(1.0f), lamps[4].yzw, are_bound_buf1(lamps));
}

struct lit_vertex_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(1)]];
    float4 paint [[attribute(2)]];
    float4 team [[attribute(3)]];
    float4 place [[attribute(4)]];
};

vertex LitCorner vs_main(lit_vertex_in in_ [[stage_in]], constant View& view [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    float4 paint = in_.paint;
    float4 team = in_.team;
    float4 place = in_.place;
    return LitCorner{view.view_projection * float4(at, 1.0f), uv, paint, team, place};
}

inline __attribute__((always_inline)) float3 map_place(float4x4 projection, float4 shadow, float3 place) {
    float4 clip = projection * float4(place, 1.0f);
    float3 p = clip.xyz / clip.w;
    float2 uv = p.xy * 0.5f + 0.5f;
    return float3(uv.x, select(uv.y, 1.0f - uv.y, shadow.x > 0.5f), p.z * shadow.y + shadow.z);
}

inline __attribute__((always_inline)) bool is_outside(float3 p) {
    return ((((p.x <= 0.0f) || (p.x >= 1.0f)) || (p.y <= 0.0f)) || (p.y >= 1.0f)) || (p.z >= 1.0f);
}

inline __attribute__((always_inline)) float3 first_row(float4x4 m) {
    return float3(m[0].x, m[1].x, m[2].x);
}

inline __attribute__((always_inline)) float3 second_row(float4x4 m) {
    return float3(m[0].y, m[1].y, m[2].y);
}

inline __attribute__((always_inline)) float3 third_row(float4x4 m) {
    return float3(m[0].z, m[1].z, m[2].z);
}

inline __attribute__((always_inline)) float2 plane_slope(S3_Frame frame, float3 n) {
    float3 ax = 0.5f * first_row(frame.sun_projection);
    float3 up = 0.5f * second_row(frame.sun_projection);
    float3 ay = select(up, -up, frame.shadow.x > 0.5f);
    float3 az = frame.shadow.y * third_row(frame.sun_projection);
    float turned = dot(n, az);
    if (abs(turned) > 1e-8f) {
        return (-float2(dot(n, ax) / max(dot(ax, ax), 1e-12f), dot(n, ay) / max(dot(ay, ay), 1e-12f))) * dot(az, az) / turned;
    }
    return float2(0.0f);
}

inline __attribute__((always_inline)) float depth_in_metre(S3_Frame frame) {
    return length(third_row(frame.sun_projection)) * frame.shadow.y;
}

inline __attribute__((always_inline)) float uv_in_metre(S3_Frame frame) {
    return 0.5f * length(first_row(frame.sun_projection));
}

inline __attribute__((always_inline)) S4_SunPlace sun_place(S3_Frame frame, float3 place, float3 n, bool flat) {
    float back = 1.0f - clamp(dot(n, normalize(frame.sun.xyz)), 0.0f, 1.0f);
    float off = frame.quality.w;
    float3 p = map_place(frame.sun_projection, frame.shadow, place + n * off * (0.35f + back));
    bool outside = is_outside(p);
    if (((frame.quality.x < 2.0f)) || (frame.quality.y < 0.5f)) {
        return S4_SunPlace{p.xy, p.z, outside, float2(0.0f), 1.0f};
    }
    float2 dx = dfdx(p.xy);
    float2 dy = dfdy(p.xy);
    float zx = dfdx(p.z);
    float zy = dfdy(p.z);
    float det = dx.x * dy.y - dx.y * dy.x;
    float2 slope = select(float2(0.0f), float2(dy.y * zx - dx.y * zy, dx.x * zy - dy.x * zx) / det, abs(det) > 1e-10f);
    if (flat) {
        slope = plane_slope(frame, n);
    }
    float steepest = 2.0f * depth_in_metre(frame) / max(uv_in_metre(frame), 1e-6f);
    float steep = length(slope);
    if (steep > steepest) {
        slope = slope * (steepest / steep);
    }
    return S4_SunPlace{p.xy, p.z, outside, slope, max(length(dx), length(dy))};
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

inline __attribute__((always_inline)) float2 disk(int i) {
    int two = i / 2;
    float4 row = float4(0.0f);
    if (two < 4) {
        row = float4x4(float4(-0.613f, 0.617f, 0.17f, -0.04f), float4(-0.299f, 0.791f, 0.645f, 0.493f), float4(-0.651f, 0.717f, 0.421f, 0.027f), float4(-0.817f, -0.271f, -0.705f, -0.668f))[two];
    } else if (two < 8) {
        row = float4x4(float4(0.977f, -0.108f, 0.063f, -0.233f), float4(0.346f, -0.894f, -0.272f, 0.416f), float4(-0.025f, 0.919f, -0.389f, -0.144f), float4(0.733f, -0.627f, 0.282f, 0.512f))[two - 4];
    } else {
        row = float4x4(float4(-0.9f, 0.16f, 0.88f, 0.25f), float4(-0.48f, -0.86f, 0.49f, 0.86f), float4(-0.08f, -0.98f, 0.97f, -0.36f), float4(-0.96f, -0.36f, 0.41f, -0.73f))[two - 8];
    }
    return select(row.xy, row.zw, (i % 2) == 1);
}

inline __attribute__((always_inline)) float2 before_surface(texture2d<float> sun_map, float2 uv, float depth, float2 slope) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float2 sums = float2(0.0f);
    for (int i = 0, i_end1 = 4; i < i_end1; i++) {
        float2 corner = float2(float(i % 2), float(i / 2));
        float2 weight = mix(1.0f - f, f, corner);
        float2 tap = (clamp(floor(p) + corner, float2(0.0f), all_ - 1.0f) + 0.5f) / all_;
        float gap = depth + dot(slope, tap - uv) - sun_depth(sun_map, tap);
        float hidden = smoothstep(0.0f, max(2e-6f, 0.25f * dot(abs(slope), 1.0f / all_)), gap);
        sums = sums + weight.x * weight.y * hidden * float2(max(gap, 0.0f), 1.0f);
    }
    return sums;
}

inline __attribute__((always_inline)) float plane_compare(texture2d<float> sun_map, float2 uv, float depth, float2 slope) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float lit = float(0.0f);
    for (int i = 0, i_end2 = 4; i < i_end2; i++) {
        float2 corner = float2(float(i % 2), float(i / 2));
        float2 tap = (clamp(floor(p) + corner, float2(0.0f), all_ - 1.0f) + 0.5f) / all_;
        float2 weight = mix(1.0f - f, f, corner);
        lit += weight.x * weight.y * step(depth + dot(slope, tap - uv), sun_depth(sun_map, tap));
    }
    return lit;
}

inline __attribute__((always_inline)) float sun_light(S3_Frame frame, texture2d<float> sun_map, S4_SunPlace at, float2 pixel, float soft, bool flat) {
    if ((frame.quality.y < 0.5f) || at.outside) {
        return 1.0f;
    }
    if (frame.quality.x < 0.9f) {
        return step(at.depth, sun_depth(sun_map, at.uv));
    }
    if (frame.quality.x < 2.0f) {
        return sun_compare(sun_map, at.uv, at.depth);
    }
    float r = frame.quality.z;
    if (frame.quality.x < 5.0f) {
        float few = float(0.0f);
        for (int i = 0, i_end3 = 4; i < i_end3; i++) {
            float2 o = (float2(float(i % 2), float(i / 2)) - 0.5f) * r;
            few += sun_compare(sun_map, at.uv + o, at.depth + dot(at.slope, o));
        }
        return few * 0.25f;
    }
    float texel = frame.shadow.w;
    if (frame.quality.y > 1.5f) {
        bool large = flat && (at.footprint < texel);
        float search = min(r, texel * 6.0f);
        float2 found = float2(0.0f);
        for (int i = (-1), i_end4 = 16; i < i_end4; i++) {
            float2 o = float2(0.0f);
            if (i >= 0) {
                o = disk(i) * search;
            }
            if (large) {
                found = found + before_surface(sun_map, at.uv + o, at.depth + dot(at.slope, o), at.slope);
            } else {
                float2 tap = at.uv + o;
                if (flat) {
                    tap = clamp((floor(tap / texel) + 0.5f) * texel, float2(0.5f * texel), float2(1.0f - 0.5f * texel));
                }
                float gap = at.depth + dot(at.slope, tap - at.uv) - sun_depth(sun_map, tap);
                if (gap > 1e-6f) {
                    found = found + float2(gap, 1.0f);
                }
            }
        }
        if ((found.y == 0.0f) && (soft <= 0.0f)) {
            if (flat) {
                return plane_compare(sun_map, at.uv, at.depth, at.slope);
            }
            return 1.0f;
        }
        float half_shade = found.x / max(found.y, 1.0f) / max(depth_in_metre(frame), 1e-6f) * 0.05f * uv_in_metre(frame);
        r = min(clamp(half_shade, min(r, texel * select(0.5f, 1.5f, large)), r), search);
        if (((flat && (!large)) && (soft <= 0.0f)) && (r <= texel)) {
            return plane_compare(sun_map, at.uv, at.depth, at.slope);
)"
R"(        }
    }
    if (soft > 0.0f) {
        float inside = clamp(soft, 0.0f, 1.0f) * uv_in_metre(frame);
        r = sqrt(r * r + inside * inside);
    }
    float part = fract(frame.quality.x);
    if (part <= 0.25f) {
        int count = select(64, 128, frame.quality.x > 16.0f);
        float2 way = float2(1.0f, 0.0f);
        float2 turn = select(float2(0.0874257f, -0.996171f), float2(-0.7373689f, 0.6754903f), count == 128);
        float total = float(0.0f);
        for (int i = 0, i_end5 = count; i < i_end5; i++) {
            float square = 1.0f - sqrt(1.0f - (float(i * (128 / count)) + 0.5f) / 128.0f);
            float2 o = way * sqrt(square) * r;
            total += sun_compare(sun_map, at.uv + o, at.depth + dot(at.slope, o));
            way = float2(way.x * turn.x - way.y * turn.y, way.x * turn.y + way.y * turn.x);
        }
        return total / float(count);
    }
    float2 turn = float2(1.0f, 0.0f);
    if ((part <= 0.6f) && (r >= texel * 3.2f)) {
        float angle = 6.2831855f * fract(52.982918f * fract(dot(pixel, float2(0.06711056f, 0.00583715f))) + floor(frame.eye.w * 60.0f) * 0.618034f);
        turn = float2(cos(angle), sin(angle));
    }
    int count = int(frame.quality.x);
    float lit = float(0.0f);
    for (int i = 0, i_end6 = min(count, 24); i < i_end6; i++) {
        float2 p = disk(i);
        float2 o = float2(p.x * turn.x - p.y * turn.y, p.x * turn.y + p.y * turn.x) * r;
        lit += sun_compare(sun_map, at.uv + o, at.depth + dot(at.slope, o));
    }
    return lit / float(count);
}

inline __attribute__((always_inline)) float4 number(texture2d<float> light_map, int width, int i) {
    return light_map.read(uint2(int2(i % width, i / width)));
}

inline __attribute__((always_inline)) float3 axis(int i) {
    return float3(select(0.0f, 1.0f, i == 0), select(0.0f, 1.0f, i == 1), select(0.0f, 1.0f, i == 2));
}

inline __attribute__((always_inline)) bool inside_grid(float3 cell, float3 cells) {
    return (((((cell.x >= 0.0f) && (cell.y >= 0.0f)) && (cell.z >= 0.0f)) && (cell.x < cells.x)) && (cell.y < cells.y)) && (cell.z < cells.z);
}

inline __attribute__((always_inline)) int cell_number(float3 cell, float3 cells) {
    return int(cell.x + cells.x * (cell.y + cells.y * cell.z));
}

inline __attribute__((always_inline)) bool flag(float flags, int bit) {
    return ((int(flags) / bit) % 2) == 1;
}

inline __attribute__((always_inline)) float3 cube_side(float3 v) {
    float3 a = abs(v);
    if ((a.x >= a.y) && (a.x >= a.z)) {
        return float3(select(1.0f, 0.0f, v.x > 0.0f), float2(select(v.z, -v.z, v.x > 0.0f), v.y) / a.x);
    }
    if (a.y >= a.z) {
        return float3(select(3.0f, 2.0f, v.y > 0.0f), float2(v.x, select(v.z, -v.z, v.y > 0.0f)) / a.y);
    }
    return float3(select(5.0f, 4.0f, v.z > 0.0f), float2(select(-v.x, v.x, v.z > 0.0f), v.y) / a.z);
}

inline __attribute__((always_inline)) float probe_sees(float4 plane, float3 q, float distance_) {
    float square = dot(plane.yzw, plane.yzw);
    float ratio = dot(plane.yzw, q);
    if ((ratio > 0.0f) && (ratio * ratio > 0.0001f * square * distance_ * distance_)) {
        return select(0.0f, 1.0f, ratio <= 1.0f + 0.03f * sqrt(square));
    }
    return select(0.0f, 1.0f, distance_ - 0.03f <= plane.x);
}

inline __attribute__((always_inline)) float probe_shadow(texture2d<float> light_map, int width, int offset, float3 q, float distance_, bool moments) {
    float3 at = cube_side(q);
    float2 texel = (at.yz * 0.5f + 0.5f) * 4.0f - 0.5f;
    float2 f = fract(texel);
    float plain = 0.0f;
    float2 both = float2(0.0f);
    for (int i = 0, i_end7 = 4; i < i_end7; i++) {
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

inline __attribute__((always_inline)) float3 three_dots(texture2d<float> light_map, int width, int i, float4 n) {
    return float3(dot(number(light_map, width, i), n), dot(number(light_map, width, i + 1), n), dot(number(light_map, width, i + 2), n));
}

inline __attribute__((always_inline)) float3 cube_way(int side, float2 c) {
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

inline __attribute__((always_inline)) int3 cube_texel(int resolution, int side, int2 texel) {
    if ((((texel.x >= 0) && (texel.y >= 0)) && (texel.x < resolution)) && (texel.y < resolution)) {
        return int3(side, texel);
    }
    float3 at = cube_side(cube_way(side, (float2(float2(texel)) + 0.5f) * 2.0f / float(resolution) - 1.0f));
    return int3(int(at.x), clamp(int2(int2(floor((at.yz * 0.5f + 0.5f) * float(resolution)))), int2(0), int2(resolution - 1)));
}

inline __attribute__((always_inline)) int cube_place(S2_Shadow s, int3 at) {
    return s.offset + 1 + at.x * s.resolution * s.resolution + at.z * s.resolution + at.y;
}

inline __attribute__((always_inline)) float cube_lit(texture2d<float> light_map, int width, S2_Shadow s, int2 by) {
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

inline __attribute__((always_inline)) float cube_smooth(texture2d<float> light_map, int width, S2_Shadow s, int2 by, float2 f) {
    return mix(mix(cube_lit(light_map, width, s, by), cube_lit(light_map, width, s, by + int2(1, 0)), f.x), mix(cube_lit(light_map, width, s, by + int2(0, 1)), cube_lit(light_map, width, s, by + int2(1, 1)), f.x), f.y);
}

inline __attribute__((always_inline)) float spline(float x) {
    float a = abs(x);
    if (a < 1.0f) {
        return 2.0f / 3.0f - a * a + 0.5f * a * a * a;
    }
    return select(0.0f, (2.0f - a) * (2.0f - a) * (2.0f - a) / 6.0f, a < 2.0f);
}

inline __attribute__((always_inline)) float cube_shadow(texture2d<float> light_map, int width, int offset, float3 from, float3 n, float facing, int most) {
    if (offset <= 0) {
        return 1.0f;
    }
    float4 head = number(light_map, width, offset);
    int resolution = int(head.x);
    float texel = 2.0f * length(from) / float(resolution);
    float3 p = from + n * (texel * (0.5f + 1.5f * sqrt(max(1.0f - facing * facing, 0.0f))));
    float distance_ = length(p);
    float3 way = p / max(distance_, 1e-6f);
    int taps = most;
    if (head.y < 0.0f) {
        taps = min(taps, 4);
    }
    float3 at = cube_side(way);
    float2 t = (at.yz * 0.5f + 0.5f) * float(resolution) - 0.5f;
    float2 f = t - floor(t);
    int2 base = int2(int2(floor(t)));
    S2_Shadow s = S2_Shadow{offset, int(at.x), base, resolution, way, n, distance_, abs(head.y) + texel * 0.5f * (1.0f - facing)};
    if (taps <= 1) {
        return cube_smooth(light_map, width, s, int2(0), f);
    }
    float lit = 0.0f;
    if (taps < 6) {
        for (int j = 0, j_end8 = 4; j < j_end8; j++) {
            float y = select(select(1.0f, f.y, j == 3), 1.0f - f.y, j == 0);
            for (int i = 0, i_end9 = 4; i < i_end9; i++) {
                float x = select(select(1.0f, f.x, i == 3), 1.0f - f.x, i == 0);
                lit += x * y * cube_lit(light_map, width, s, int2(i - 1, j - 1));
            }
        }
        return lit / 9.0f;
    }
    float spread = 1.0f;
    float source = fract(head.x);
    if (source > 0.0f) {
        float2 before = float2(0.0f);
        for (int j = (-1), j_end10 = 3; j < j_end10; j++) {
            for (int i = (-1), i_end11 = 3; i < i_end11; i++) {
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
    for (int k = 0, k_end12 = 6; k < k_end12; k++) {
        sum = sum + float2(spline((float(k - 2) - f.x) / 1.5f), spline((float(k - 2) - f.y) / 1.5f));
    }
    for (int j = 0, j_end13 = 6; j < j_end13; j++) {
        float y = spline((float(j - 2) - f.y) / 1.5f);
        for (int i = 0, i_end14 = 6; i < i_end14; i++) {
            float x = spline((float(i - 2) - f.x) / 1.5f);
            if ((y > 0.0f) && (x > 0.0f)) {
                if (spread <= 1.0f) {
                    lit += x * y * cube_lit(light_map, width, s, int2(i - 2, j - 2));
                } else {
                    float2 q = t + (float2(float(i - 2), float(j - 2)) - f) * spread;
                    lit += x * y * cube_smooth(light_map, width, s, int2(int2(floor(q))) - base, q - floor(q));
                }
            }
        }
    }
    return lit / max(sum.x * sum.y, 1e-6f);
}

inline __attribute__((always_inline)) S2_Near near_lamp_buf0(constant float4* lamps, int i, float3 place) {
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
    return S2_Near{way, fade, sqrt(square)};
}

inline __attribute__((always_inline)) float2 map_uv_buf1(constant float4* lamps, float2 place) {
    float2 uv = (place - lamps[0].xy) * lamps[0].z;
    return float2(uv.x, select(uv.y, 1.0f - uv.y, lamps[1].z > 0.5f));
}

inline __attribute__((always_inline)) S2_GridLamp grid_lamp_buf2(constant float4* lamps, texture2d<float> light_map, int width, int at, float3 place, float3 n, bool inside, int taps) {
    S2_GridLamp lamp = S2_GridLamp{float3(0.0f), n, 0.0f, 1.0f};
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
    float emits = 1.0f;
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
)"
R"(    float seen = cube_shadow(light_map, width, int(energy.w), -delta, select(n, -n, facing < 0.0f), select(facing, max(abs(facing), 0.05f), inside), taps);
    lamp.light = energy.xyz * lamps[23].xyz * (fade * fade / (1.0f + square)) * seen * emits;
    lamp.way = way;
    lamp.facing = facing;
    return lamp;
}

inline __attribute__((always_inline)) float4 bounced_buf3(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n) {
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
    float total = 0.0f;
    float4 all_ = float4(0.0f);
    float all_total = 0.0f;
    for (int i = 0, i_end15 = 8; i < i_end15; i++) {
        if ((phone && (i == 4)) && (total >= 0.05f)) {
            break;
        }
        float3 corner = float3(float(i % 2), float((i / 2) % 2), float(i / 4));
        float weight = 0.0f;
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
        float seen = 1.0f;
        if (flag(head.w, 16)) {
            float3 to_probe = select(n, (-delta) / max(distance_, 1e-5f), distance_ > 1e-5f);
            float facing = 0.5f * dot(to_probe, n) + 0.5f;
            float3 off = delta + n * (0.24f / grid.w);
            float reach = length(off);
            float v = 1.0f;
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
        float sky = 0.0f;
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

inline __attribute__((always_inline)) S2_Lit grid_light_buf4(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float4 from_probes = bounced_buf3(lamps, light_map, place, n);
    S2_Lit lit = S2_Lit{from_probes.xyz * bounce, float3(0.0f), from_probes.w};
    float3 cell = floor((place - lamps[21].xyz) * lamps[21].w);
    if (!inside_grid(cell, lamps[22].xyz)) {
        return lit;
    }
    int width = int(lamps[22].w);
    float4 head = number(light_map, width, cell_number(cell, lamps[22].xyz));
    float power = mix(8.0f, 256.0f, (1.0f - rough) * (1.0f - rough));
    for (int i = 0, i_end16 = int(head.y); i < i_end16; i++) {
        S2_GridLamp lamp = grid_lamp_buf2(lamps, light_map, width, int(head.x) + i * 2, place, n, false, 6);
        if (lamp.facing <= 0.0f) {
            continue;
        }
        float3 between = lamp.way + eye;
        float3 half_ = between * (1.0f / sqrt(max(dot(between, between), 1e-6f)));
        lit.diffuse = lit.diffuse + lamp.light * lamp.facing;
        lit.shine = lit.shine + lamp.light * (lamp.facing * powr(max(dot(n, half_), 0.0f), power) * (power + 8.0f) * 0.04f) * lamp.shines;
    }
    return lit;
}

inline __attribute__((always_inline)) bool has_grid_buf5(constant float4* lamps) {
    return lamps[22].x > 0.0f;
}

inline __attribute__((always_inline)) float3 simple_light_buf6(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place, float3 n, float3 eye, float shine) {
    if (has_grid_buf5(lamps)) {
        S2_Lit lit = grid_light_buf4(lamps, light_map, place, n, eye, 0.5f, 1.0f);
        return lit.diffuse + lit.shine * shine;
    }
    float3 c = float3(0.0f);
    if (lamps[0].w > 0.5f) {
        float2 uv = map_uv_buf1(lamps, place.xz);
        float3 m = light_map.sample(light_sampler, uv, level(0.0f)).xyz * (lamps[1].y * map_fade(uv));
        c = m * (0.4f + 0.3f * max(n.y, 0.0f));
        if (shine > 0.6f) {
            float4 clouds = lamps[2];
            float wave = sin(place.x * 3.1f + clouds.x * 9.0f) * sin(place.z * 2.7f - clouds.y * 7.0f) + 0.6f * sin((place.x + place.z) * 4.7f - clouds.x * 13.0f);
            c = c + m * (shine * (0.25f + 0.35f * wave * wave));
        }
    }
    for (int i = 0, i_end17 = min(int(lamps[1].x), 8); i < i_end17; i++) {
        S2_Near lamp = near_lamp_buf0(lamps, i, place);
        float part = (max(dot(n, lamp.way), 0.0f) - 0.5f) * 0.6f;
        c = c + lamps[13 + i].xyz * (lamp.fade * (part + powr(max(dot(n, normalize(lamp.way + eye)), 0.0f), 40.0f) * shine));
    }
    return max(c, float3(0.0f));
}

inline __attribute__((always_inline)) float cloud_shade_buf7(constant float4* lamps, float3 place) {
    float much = lamps[3].x;
    if (much <= 0.0f) {
        return 1.0f;
    }
    float4 clouds = lamps[2];
    float2 q = place.xz * clouds.z + clouds.xy;
    float v = (sin(q.x) * sin(q.y * 1.31f) + 0.6f * sin(q.x * 2.13f + q.y * 1.71f + 1.7f) * sin(q.y * 2.37f - q.x * 0.93f)) * 0.4f + 0.5f;
    return 1.0f - smoothstep(1.0f - clouds.w, 1.25f - clouds.w, v) * much;
}

#if NEMI_HDR
fragment float4 fs_main(LitCorner corner [[stage_in]], constant View& view [[buffer(1)]], constant S3_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> picture [[texture(2)]], sampler picture_sampler [[sampler(2)]]) {
    float4 t = picture.sample(picture_sampler, corner.uv);
    float3 to_sun = normalize(frame.sun.xyz);
    float3 up = float3(0.0f, 1.0f, 0.0f);
    bool stands = corner.place.w > 0.0f;
    float3 n = select(up, to_sun, stands);
    float3 place = corner.place.xyz + select(float3(0.0f), to_sun * (corner.place.w + frame.quality.w * 3.0f), stands);
    S4_SunPlace at = sun_place(frame, place, n, false);
    if (t.w < view.options.x) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    float open = cloud_shade_buf7(lamps, place);
    if (view.options.y > 0.5f) {
        open = open * sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    float3 light = frame.sky.xyz * frame.sky.xyz + frame.sun_colour.xyz * frame.sun_colour.xyz * (frame.sun.w * max(to_sun.y, 0.0f) * open);
    light = light + simple_light_buf6(lamps, light_map, light_sampler, place, up, normalize(frame.eye.xyz - place), 0.0f);
    float3 c = in_team(t.xyz, corner.team);
    float3 share = light / view.day.xyz;
    float a = t.w * corner.colour.w;
    {
        return float4(from_srgb(c * corner.colour.xyz) * min(share, float3(2.56f)), a);
    }
}

inline __attribute__((always_inline)) float3 decode(float3 c) {
    {
        return from_srgb(c);
    }
}

#endif
#if !NEMI_HDR
fragment float4 fs_main(LitCorner corner [[stage_in]], constant View& view [[buffer(1)]], constant S3_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> picture [[texture(2)]], sampler picture_sampler [[sampler(2)]]) {
    float4 t = picture.sample(picture_sampler, corner.uv);
    float3 to_sun = normalize(frame.sun.xyz);
    float3 up = float3(0.0f, 1.0f, 0.0f);
    bool stands = corner.place.w > 0.0f;
    float3 n = select(up, to_sun, stands);
    float3 place = corner.place.xyz + select(float3(0.0f), to_sun * (corner.place.w + frame.quality.w * 3.0f), stands);
    S4_SunPlace at = sun_place(frame, place, n, false);
    if (t.w < view.options.x) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    float open = cloud_shade_buf7(lamps, place);
    if (view.options.y > 0.5f) {
        open = open * sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    float3 light = frame.sky.xyz * frame.sky.xyz + frame.sun_colour.xyz * frame.sun_colour.xyz * (frame.sun.w * max(to_sun.y, 0.0f) * open);
    light = light + simple_light_buf6(lamps, light_map, light_sampler, place, up, normalize(frame.eye.xyz - place), 0.0f);
    float3 c = in_team(t.xyz, corner.team);
    float3 share = light / view.day.xyz;
    float a = t.w * corner.colour.w;
    return float4(c * min(sqrt(share), float3(1.6f)) * corner.colour.xyz, a);
}

inline __attribute__((always_inline)) float3 decode(float3 c) {
    return c * c;
}

#endif
inline __attribute__((always_inline)) float3 fogged(float3 colour, float3 fog, float density, float distance_) {
    return mix(colour, fog, 1.0f - exp((-distance_) * density));
}

#if NEMI_HDR
)"
R"(inline __attribute__((always_inline)) float3 encode(float3 c) {
    {
        return max(c, float3(0.0f));
    }
}

inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    {
        return max(c, float3(0.0f));
    }
}

#endif
#if !NEMI_HDR
inline __attribute__((always_inline)) float3 encode(float3 c) {
    return sqrt(c);
}

inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    if (map) {
        return clamp(c * (2.51f * c + 0.03f) / (c * (2.43f * c + 0.59f) + 0.14f), float3(0.0f), float3(1.0f));
    }
    return clamp(c, float3(0.0f), float3(1.0f));
}

#endif
inline __attribute__((always_inline)) float3 mirrored_buf0(constant float4* lamps, texture2d<float> reflection, sampler reflection_sampler, float2 pixel, float3 c, float3 place, float3 n, float3 eye, bool flat) {
    float4 sky = lamps[3];
    if (sky.y <= 0.0f) {
        return c;
    }
    float4 clouds = lamps[2];
    float2 waves = float2(sin(place.z * 3.0f + clouds.x * 11.0f), sin(place.x * 2.6f - clouds.y * 9.0f));
    float2 at = float2(1.0f - pixel.x * sky.z, pixel.y * sky.w) + select(waves * 0.006f, waves * 0.0015f + n.xz * 0.012f, flat);
    float share = select(0.08f, 0.12f, flat) + 0.45f * powr(1.0f - max(dot(n, eye), 0.0f), 3.0f);
    return mix(c, reflection.sample(reflection_sampler, at, level(0.0f)).xyz, share * sky.y);
}

inline __attribute__((always_inline)) S2_Near near_lamp_buf1(constant float4* lamps, int i, float3 place) {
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
    return S2_Near{way, fade, sqrt(square)};
}

inline __attribute__((always_inline)) float2 map_uv_buf2(constant float4* lamps, float2 place) {
    float2 uv = (place - lamps[0].xy) * lamps[0].z;
    return float2(uv.x, select(uv.y, 1.0f - uv.y, lamps[1].z > 0.5f));
}

inline __attribute__((always_inline)) S2_GridLamp grid_lamp_buf3(constant float4* lamps, texture2d<float> light_map, int width, int at, float3 place, float3 n, bool inside, int taps) {
    S2_GridLamp lamp = S2_GridLamp{float3(0.0f), n, 0.0f, 1.0f};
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
    float emits = 1.0f;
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

inline __attribute__((always_inline)) float4 bounced_buf4(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n) {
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
    float total = 0.0f;
    float4 all_ = float4(0.0f);
    float all_total = 0.0f;
    for (int i = 0, i_end18 = 8; i < i_end18; i++) {
        if ((phone && (i == 4)) && (total >= 0.05f)) {
            break;
        }
        float3 corner = float3(float(i % 2), float((i / 2) % 2), float(i / 4));
        float weight = 0.0f;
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
        float seen = 1.0f;
        if (flag(head.w, 16)) {
            float3 to_probe = select(n, (-delta) / max(distance_, 1e-5f), distance_ > 1e-5f);
            float facing = 0.5f * dot(to_probe, n) + 0.5f;
            float3 off = delta + n * (0.24f / grid.w);
            float reach = length(off);
            float v = 1.0f;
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
        float sky = 0.0f;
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

inline __attribute__((always_inline)) S2_Lit grid_light_buf5(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float4 from_probes = bounced_buf4(lamps, light_map, place, n);
    S2_Lit lit = S2_Lit{from_probes.xyz * bounce, float3(0.0f), from_probes.w};
    float3 cell = floor((place - lamps[21].xyz) * lamps[21].w);
    if (!inside_grid(cell, lamps[22].xyz)) {
        return lit;
    }
    int width = int(lamps[22].w);
    float4 head = number(light_map, width, cell_number(cell, lamps[22].xyz));
    float power = mix(8.0f, 256.0f, (1.0f - rough) * (1.0f - rough));
    for (int i = 0, i_end19 = int(head.y); i < i_end19; i++) {
        S2_GridLamp lamp = grid_lamp_buf3(lamps, light_map, width, int(head.x) + i * 2, place, n, false, 6);
        if (lamp.facing <= 0.0f) {
            continue;
        }
        float3 between = lamp.way + eye;
        float3 half_ = between * (1.0f / sqrt(max(dot(between, between), 1e-6f)));
        lit.diffuse = lit.diffuse + lamp.light * lamp.facing;
        lit.shine = lit.shine + lamp.light * (lamp.facing * powr(max(dot(n, half_), 0.0f), power) * (power + 8.0f) * 0.04f) * lamp.shines;
    }
    return lit;
}

inline __attribute__((always_inline)) bool has_grid_buf6(constant float4* lamps) {
    return lamps[22].x > 0.0f;
}

inline __attribute__((always_inline)) float3 simple_light_buf7(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place, float3 n, float3 eye, float shine) {
    if (has_grid_buf6(lamps)) {
        S2_Lit lit = grid_light_buf5(lamps, light_map, place, n, eye, 0.5f, 1.0f);
        return lit.diffuse + lit.shine * shine;
    }
    float3 c = float3(0.0f);
    if (lamps[0].w > 0.5f) {
        float2 uv = map_uv_buf2(lamps, place.xz);
        float3 m = light_map.sample(light_sampler, uv, level(0.0f)).xyz * (lamps[1].y * map_fade(uv));
        c = m * (0.4f + 0.3f * max(n.y, 0.0f));
        if (shine > 0.6f) {
            float4 clouds = lamps[2];
            float wave = sin(place.x * 3.1f + clouds.x * 9.0f) * sin(place.z * 2.7f - clouds.y * 7.0f) + 0.6f * sin((place.x + place.z) * 4.7f - clouds.x * 13.0f);
            c = c + m * (shine * (0.25f + 0.35f * wave * wave));
        }
    }
    for (int i = 0, i_end20 = min(int(lamps[1].x), 8); i < i_end20; i++) {
        S2_Near lamp = near_lamp_buf1(lamps, i, place);
        float part = (max(dot(n, lamp.way), 0.0f) - 0.5f) * 0.6f;
        c = c + lamps[13 + i].xyz * (lamp.fade * (part + powr(max(dot(n, normalize(lamp.way + eye)), 0.0f), 40.0f) * shine));
    }
    return max(c, float3(0.0f));
}

inline __attribute__((always_inline)) float cloud_shade_buf8(constant float4* lamps, float3 place) {
    float much = lamps[3].x;
    if (much <= 0.0f) {
        return 1.0f;
    }
    float4 clouds = lamps[2];
    float2 q = place.xz * clouds.z + clouds.xy;
    float v = (sin(q.x) * sin(q.y * 1.31f) + 0.6f * sin(q.x * 2.13f + q.y * 1.71f + 1.7f) * sin(q.y * 2.37f - q.x * 0.93f)) * 0.4f + 0.5f;
    return 1.0f - smoothstep(1.0f - clouds.w, 1.25f - clouds.w, v) * much;
}

)");

} // namespace lit

namespace water {

inline constexpr const char* kVertex = R"(
struct View {
    mat4x4 view_projection;
    vec4 options;
    vec4 day;
};

struct LitCorner {
    vec4 position;
    vec2 uv;
    vec4 colour;
    vec4 team;
    vec4 place;
};

layout(std140) uniform U0 { View u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec2 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
layout(location = 3) in vec4 _p2vs_location3;
layout(location = 4) in vec4 _p2vs_location4;
smooth out vec2 _vs2fs_location0;
smooth out vec4 _vs2fs_location1;
smooth out vec4 _vs2fs_location2;
smooth out vec4 _vs2fs_location3;

void main() {
    vec3 at_1 = _p2vs_location0;
    vec2 uv_1 = _p2vs_location1;
    vec4 paint_1 = _p2vs_location2;
    vec4 team_1 = _p2vs_location3;
    vec4 place_1 = _p2vs_location4;
    mat4x4 _e7 = u0.view_projection;
    LitCorner _tmp_return = LitCorner((_e7 * vec4(at_1, 1.0)), uv_1, paint_1, team_1, place_1);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.colour;
    _vs2fs_location2 = _tmp_return.team;
    _vs2fs_location3 = _tmp_return.place;
    return;
}

)";

inline constexpr const char* kFragment = R"(
struct View {
    mat4x4 view_projection;
    vec4 options;
    vec4 day;
};

struct LitCorner {
    vec4 position;
    vec2 uv;
    vec4 colour;
    vec4 team;
    vec4 place;
};

struct S3_Frame {
    mat4x4 view_projection;
    mat4x4 sun_projection;
    mat4x4 from_clip;
    vec4 sun;
    vec4 sun_colour;
    vec4 sky;
    vec4 ground;
    vec4 fog;
    vec4 eye;
    vec4 shadow;
    vec4 quality;
    vec4 field;
    vec4 field_height;
    vec4 view;
    vec4 screen_rays;
    mat4x4 far_sun_projection;
    vec4 far_sun;
};

struct S4_SunPlace {
    vec2 uv;
    float depth;
    bool outside;
    vec2 slope;
    float footprint;
};

#if !defined(NEMI_NO_LIGHT_GRID)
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

#endif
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

layout(std140) uniform U0 { View u0; };

layout(std140) uniform U1 { S3_Frame u1; };

layout(std140) uniform U2 { vec4 u2[83]; };

#if defined(NEMI_HW_SHADOW)
uniform highp sampler2DShadow tex0;

#endif
#if !defined(NEMI_HW_SHADOW)
uniform highp sampler2D tex0;

#endif
uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

uniform highp sampler2D tex3;

smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
smooth in vec4 _vs2fs_location2;
smooth in vec4 _vs2fs_location3;
layout(location = 0) out vec4 _fs2p_location0;

float map_fade(vec2 uv_1) {
    vec2 edge_1 = min(uv_1, (vec2(1.0) - uv_1));
    return clamp((min(edge_1.x, edge_1.y) * 7.0), 0.0, 1.0);
}

#if NEMI_HDR
vec3 from_srgb(vec3 display_1) {
    vec3 c_1 = max(display_1, vec3(0.0));
    vec3 low_1 = (c_1 / vec3(12.92));
    vec3 high_1 = pow(((c_1 + vec3(0.055)) / vec3(1.055)), vec3(2.4));
    return vec3(((c_1.x <= 0.04045) ? low_1.x : high_1.x), ((c_1.y <= 0.04045) ? low_1.y : high_1.y), ((c_1.z <= 0.04045) ? low_1.z : high_1.z));
}

#endif
vec3 first_row(mat4x4 m_1) {
    return vec3(m_1[0].x, m_1[1].x, m_1[2].x);
}

vec3 third_row(mat4x4 m_1) {
    return vec3(m_1[0].z, m_1[1].z, m_1[2].z);
}

vec2 plane_slope(S3_Frame frame_1, vec3 n_1) {
    vec3 _e3 = first_row(frame_1.sun_projection);
    vec3 ax_1 = (0.5 * _e3);
    mat4x4 m_1 = frame_1.sun_projection;
    vec3 up_1 = (0.5 * vec3(m_1[0].y, m_1[1].y, m_1[2].y));
    vec3 ay_1 = ((frame_1.shadow.x > 0.5) ? -(up_1) : up_1);
    vec3 _e25 = third_row(frame_1.sun_projection);
    vec3 az_1 = (frame_1.shadow.y * _e25);
    float turned_1 = dot(n_1, az_1);
    if ((abs(turned_1) > 1e-8)) {
        return ((-(vec2((dot(n_1, ax_1) / max(dot(ax_1, ax_1), 1e-12)), (dot(n_1, ay_1) / max(dot(ay_1, ay_1), 1e-12)))) * dot(az_1, az_1)) / vec2(turned_1));
    }
    return vec2(0.0);
}

float depth_in_metre(S3_Frame frame_1) {
    vec3 _e2 = third_row(frame_1.sun_projection);
    return (length(_e2) * frame_1.shadow.y);
}

float uv_in_metre(S3_Frame frame_1) {
    vec3 _e2 = first_row(frame_1.sun_projection);
    return (0.5 * length(_e2));
}

S4_SunPlace sun_place(S3_Frame frame_1, vec3 place_1, vec3 n_1, bool flat_1) {
    float off_1 = 0.0;
    vec2 slope_1 = vec2(0.0);
    float back_1 = (1.0 - clamp(dot(n_1, normalize(frame_1.sun.xyz)), 0.0, 1.0));
    off_1 = frame_1.quality.w;
    mat4x4 projection_1 = frame_1.sun_projection;
    vec4 shadow_1 = frame_1.shadow;
    float _e38 = off_1;
    vec3 place_2 = (place_1 + ((n_1 * _e38) * (0.35 + back_1)));
    vec4 clip_1 = (projection_1 * vec4(place_2, 1.0));
    vec3 p_1 = (clip_1.xyz / vec3(clip_1.w));
    vec2 uv_1 = ((p_1.xy * 0.5) + vec2(0.5));
    vec3 p_2 = vec3(uv_1.x, ((shadow_1.x > 0.5) ? (1.0 - uv_1.y) : uv_1.y), ((p_1.z * shadow_1.y) + shadow_1.z));
    bool outside_1 = (((((p_2.x <= 0.0) || (p_2.x >= 1.0)) || (p_2.y <= 0.0)) || (p_2.y >= 1.0)) || (p_2.z >= 1.0));
    if ((((frame_1.quality.x < 2.0)) || (frame_1.quality.y < 0.5))) {
        return S4_SunPlace(p_2.xy, p_2.z, outside_1, vec2(0.0), 1.0);
    }
    vec2 dx_1 = dFdx(p_2.xy);
    vec2 dy_1 = dFdy(p_2.xy);
    float zx_1 = dFdx(p_2.z);
    float zy_1 = dFdy(p_2.z);
    float det_1 = ((dx_1.x * dy_1.y) - (dx_1.y * dy_1.x));
    slope_1 = ((abs(det_1) > 1e-10) ? (vec2(((dy_1.y * zx_1) - (dx_1.y * zy_1)), ((dx_1.x * zy_1) - (dy_1.x * zx_1))) / vec2(det_1)) : vec2(0.0));
    if (flat_1) {
        vec2 _e151 = plane_slope(frame_1, n_1);
        slope_1 = _e151;
    }
    float _e152 = depth_in_metre(frame_1);
    float _e155 = uv_in_metre(frame_1);
    float steepest_1 = ((2.0 * _e152) / max(_e155, 1e-6));
    vec2 _e159 = slope_1;
    float steep_1 = length(_e159);
    if ((steep_1 > steepest_1)) {
        vec2 _e162 = slope_1;
        slope_1 = (_e162 * (steepest_1 / steep_1));
    }
    vec2 _e167 = slope_1;
    return S4_SunPlace(p_2.xy, p_2.z, outside_1, _e167, max(length(dx_1), length(dy_1)));
}

#if defined(NEMI_HW_SHADOW)
float sun_depth(vec2 uv_1) {
    {
        return 1.0;
    }
}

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
vec2 disk(int i_1) {
    vec4 row_1 = vec4(0.0);
    int two_1 = (i_1 / 2);
    if ((two_1 < 4)) {
        row_1 = mat4x4(vec4(-0.613, 0.617, 0.17, -0.04), vec4(-0.299, 0.791, 0.645, 0.493), vec4(-0.651, 0.717, 0.421, 0.027), vec4(-0.817, -0.271, -0.705, -0.668))[two_1];
    } else {
        if ((two_1 < 8)) {
            row_1 = mat4x4(vec4(0.977, -0.108, 0.063, -0.233), vec4(0.346, -0.894, -0.272, 0.416), vec4(-0.025, 0.919, -0.389, -0.144), vec4(0.733, -0.627, 0.282, 0.512))[(two_1 - 4)];
        } else {
            row_1 = mat4x4(vec4(-0.9, 0.16, 0.88, 0.25), vec4(-0.48, -0.86, 0.49, 0.86), vec4(-0.08, -0.98, 0.97, -0.36), vec4(-0.96, -0.36, 0.41, -0.73))[(two_1 - 8)];
        }
    }
    vec4 _e80 = row_1;
    vec4 _e82 = row_1;
    return (((i_1 - 2 * (i_1 / 2)) == 1) ? _e82.zw : _e80.xy);
}

#if defined(NEMI_HW_SHADOW)
vec2 before_surface(vec2 uv_1, float depth_1, vec2 slope_1) {
    {
        return vec2(0.0);
    }
}

float plane_compare(highp sampler2DShadow sun_map_1, vec2 uv_1, float depth_1, vec2 slope_1) {
    {
        float _e5 = sun_compare(sun_map_1, uv_1, depth_1);
        return _e5;
    }
}

float sun_light(S3_Frame frame_1, highp sampler2DShadow sun_map_1, S4_SunPlace at_1, vec2 pixel_1, float soft_1, bool flat_1) {
    float r_1 = 0.0;
    float few_1 = 0.0;
    int i_1 = 0;
    vec2 found_1 = vec2(0.0);
    int i_2 = -1;
    vec2 o_1 = vec2(0.0);
    vec2 tap_1 = vec2(0.0);
    vec2 way_1 = vec2(1.0, 0.0);
    float total_1 = 0.0;
    int i_3 = 0;
    vec2 turn_1 = vec2(1.0, 0.0);
    float lit_1 = 0.0;
    int i_4 = 0;
    if (((frame_1.quality.y < 0.5) || at_1.outside)) {
        return 1.0;
    }
    if ((frame_1.quality.x < 0.9)) {
        float _e21 = sun_depth(at_1.uv);
        return step(at_1.depth, _e21);
    }
    if ((frame_1.quality.x < 2.0)) {
        float _e29 = sun_compare(sun_map_1, at_1.uv, at_1.depth);
        return _e29;
    }
    r_1 = frame_1.quality.z;
    if ((frame_1.quality.x < 5.0)) {
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e68 = i_1;
                i_1 = (_e68 + 1);
            }
            loop_init_1 = false;
            int _e42 = i_1;
            if ((_e42 < 4)) {
            } else {
                break;
            }
            {
                int _e44 = i_1;
                int _e48 = i_1;
                float _e56 = r_1;
                vec2 o_2 = ((vec2(float((_e44 - 2 * (_e44 / 2))), float((_e48 / 2))) - vec2(0.5)) * _e56);
                float _e58 = few_1;
                float _e65 = sun_compare(sun_map_1, (at_1.uv + o_2), (at_1.depth + dot(at_1.slope, o_2)));
                few_1 = (_e58 + _e65);
            }
        }
        float _e70 = few_1;
        return (_e70 * 0.25);
    }
    float texel_1 = frame_1.shadow.w;
    if ((frame_1.quality.y > 1.5)) {
        bool large_1 = (flat_1 && (at_1.footprint < texel_1));
        float _e82 = r_1;
        float search_1 = min(_e82, (texel_1 * 6.0));
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e153 = i_2;
                i_2 = (_e153 + 1);
            }
            loop_init_2 = false;
            int _e92 = i_2;
            if ((_e92 < 16)) {
            } else {
                break;
            }
            {
                o_1 = vec2(0.0);
                int _e97 = i_2;
                if ((_e97 >= 0)) {
                    int _e100 = i_2;
                    vec2 _e101 = disk(_e100);
                    o_1 = (_e101 * search_1);
                }
                if (large_1) {
                    vec2 _e103 = found_1;
                    vec2 _e105 = o_1;
                    vec2 _e109 = o_1;
                    vec2 _e113 = before_surface((at_1.uv + _e105), (at_1.depth + dot(at_1.slope, _e109)), at_1.slope);
                    found_1 = (_e103 + _e113);
                } else {
                    vec2 _e116 = o_1;
                    tap_1 = (at_1.uv + _e116);
                    if (flat_1) {
                        vec2 _e119 = tap_1;
                        tap_1 = clamp(((floor((_e119 / vec2(texel_1))) + vec2(0.5)) * texel_1), vec2((0.5 * texel_1)), vec2((1.0 - (0.5 * texel_1))));
                    }
                    vec2 _e138 = tap_1;
                    vec2 _e143 = tap_1;
                    float _e144 = sun_depth(_e143);
                    float gap_1 = ((at_1.depth + dot(at_1.slope, (_e138 - at_1.uv))) - _e144);
                    if ((gap_1 > 1e-6)) {
                        vec2 _e148 = found_1;
                        found_1 = (_e148 + vec2(gap_1, 1.0));
                    }
                }
            }
        }
        float _e156 = found_1.y;
        if (((_e156 == 0.0) && (soft_1 <= 0.0))) {
            if (flat_1) {
                float _e165 = plane_compare(sun_map_1, at_1.uv, at_1.depth, at_1.slope);
                return _e165;
            }
            return 1.0;
        }
        float _e168 = found_1.x;
        float _e170 = found_1.y;
        float _e174 = depth_in_metre(frame_1);
        float _e180 = uv_in_metre(frame_1);
        float half_shade_1 = ((((_e168 / max(_e170, 1.0)) / max(_e174, 1e-6)) * 0.05) * _e180);
        float _e182 = r_1;
        float _e188 = r_1;
        r_1 = min(clamp(half_shade_1, min(_e182, (texel_1 * (large_1 ? 1.5 : 0.5))), _e188), search_1);
        float _e196 = r_1;
        if ((((flat_1 && !(large_1)) && (soft_1 <= 0.0)) && (_e196 <= texel_1))) {
            float _e202 = plane_compare(sun_map_1, at_1.uv, at_1.depth, at_1.slope);
            return _e202;
        }
)"
R"(    }
    if ((soft_1 > 0.0)) {
        float _e208 = uv_in_metre(frame_1);
        float inside_1 = (clamp(soft_1, 0.0, 1.0) * _e208);
        float _e210 = r_1;
        float _e211 = r_1;
        r_1 = sqrt(((_e210 * _e211) + (inside_1 * inside_1)));
    }
    float part_1 = fract(frame_1.quality.x);
    if ((part_1 <= 0.25)) {
        int i_end_1 = ((frame_1.quality.x > 16.0) ? 128 : 64);
        vec2 turn_2 = ((i_end_1 == 128) ? vec2(-0.7373689, 0.6754903) : vec2(0.0874257, -0.996171));
        bool loop_init_3 = true;
        while(true) {
            if (!loop_init_3) {
                int _e295 = i_3;
                i_3 = (_e295 + 1);
            }
            loop_init_3 = false;
            int _e245 = i_3;
            if ((_e245 < i_end_1)) {
            } else {
                break;
            }
            {
                int _e247 = i_3;
                float square_1 = (1.0 - sqrt((1.0 - ((float((_e247 * (128 / i_end_1))) + 0.5) / 128.0))));
                vec2 _e261 = way_1;
                float _e264 = r_1;
                vec2 o_3 = ((_e261 * sqrt(square_1)) * _e264);
                float _e266 = total_1;
                float _e273 = sun_compare(sun_map_1, (at_1.uv + o_3), (at_1.depth + dot(at_1.slope, o_3)));
                total_1 = (_e266 + _e273);
                float _e276 = way_1.x;
                float _e280 = way_1.y;
                float _e285 = way_1.x;
                float _e289 = way_1.y;
                way_1 = vec2(((_e276 * turn_2.x) - (_e280 * turn_2.y)), ((_e285 * turn_2.y) + (_e289 * turn_2.x)));
            }
        }
        float _e297 = total_1;
        return (_e297 / float(i_end_1));
    }
    float _e306 = r_1;
    if (((part_1 <= 0.6) && (_e306 >= (texel_1 * 3.2)))) {
        float angle_1 = (6.2831855 * fract(((52.982918 * fract(dot(pixel_1, vec2(0.06711056, 0.00583715)))) + (floor((frame_1.eye.w * 60.0)) * 0.618034))));
        turn_1 = vec2(cos(angle_1), sin(angle_1));
    }
    int count_1 = int(frame_1.quality.x);
    int i_end_2 = min(count_1, 24);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e376 = i_4;
            i_4 = (_e376 + 1);
        }
        loop_init_4 = false;
        int _e341 = i_4;
        if ((_e341 < i_end_2)) {
        } else {
            break;
        }
        {
            int _e343 = i_4;
            vec2 _e344 = disk(_e343);
            float _e347 = turn_1.x;
            float _e351 = turn_1.y;
            float _e356 = turn_1.y;
            float _e360 = turn_1.x;
            float _e364 = r_1;
            vec2 o_4 = (vec2(((_e344.x * _e347) - (_e344.y * _e351)), ((_e344.x * _e356) + (_e344.y * _e360))) * _e364);
            float _e366 = lit_1;
            float _e373 = sun_compare(sun_map_1, (at_1.uv + o_4), (at_1.depth + dot(at_1.slope, o_4)));
            lit_1 = (_e366 + _e373);
        }
    }
    float _e378 = lit_1;
    return (_e378 / float(count_1));
}

#endif
#if !defined(NEMI_HW_SHADOW)
vec2 before_surface(highp sampler2D sun_map_1, vec2 uv_1, float depth_1, vec2 slope_1) {
    vec2 sums_1 = vec2(0.0);
    int i_1 = 0;
    vec2 all_1 = vec2(vec2(ivec2(uvec2(textureSize(sun_map_1, 0).xy))));
    vec2 p_1 = ((uv_1 * all_1) - vec2(0.5));
    vec2 f_1 = fract(p_1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e75 = i_1;
            i_1 = (_e75 + 1);
        }
        loop_init_1 = false;
        int _e20 = i_1;
        if ((_e20 < 4)) {
        } else {
            break;
        }
        {
            int _e22 = i_1;
            int _e26 = i_1;
            vec2 corner_1 = vec2(float((_e22 - 2 * (_e22 / 2))), float((_e26 / 2)));
            vec2 weight_1 = mix((vec2(1.0) - f_1), f_1, corner_1);
            vec2 tap_1 = ((clamp((floor(p_1) + corner_1), vec2(0.0), (all_1 - vec2(1.0))) + vec2(0.5)) / all_1);
            float _e50 = sun_depth(sun_map_1, tap_1);
            float gap_1 = ((depth_1 + dot(slope_1, (tap_1 - uv_1))) - _e50);
            float hidden_1 = smoothstep(0.0, max(2e-6, (0.25 * dot(abs(slope_1), (vec2(1.0) / all_1)))), gap_1);
            vec2 _e63 = sums_1;
            sums_1 = (_e63 + (((weight_1.x * weight_1.y) * hidden_1) * vec2(max(gap_1, 0.0), 1.0)));
        }
    }
    vec2 _e77 = sums_1;
    return _e77;
}

float plane_compare(highp sampler2D sun_map_1, vec2 uv_1, float depth_1, vec2 slope_1) {
    float lit_1 = 0.0;
    int i_1 = 0;
    vec2 all_1 = vec2(vec2(ivec2(uvec2(textureSize(sun_map_1, 0).xy))));
    vec2 p_1 = ((uv_1 * all_1) - vec2(0.5));
    vec2 f_1 = fract(p_1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e59 = i_1;
            i_1 = (_e59 + 1);
        }
        loop_init_1 = false;
        int _e20 = i_1;
        if ((_e20 < 4)) {
        } else {
            break;
        }
        {
            int _e22 = i_1;
            int _e26 = i_1;
            vec2 corner_1 = vec2(float((_e22 - 2 * (_e22 / 2))), float((_e26 / 2)));
            vec2 tap_1 = ((clamp((floor(p_1) + corner_1), vec2(0.0), (all_1 - vec2(1.0))) + vec2(0.5)) / all_1);
            vec2 weight_1 = mix((vec2(1.0) - f_1), f_1, corner_1);
            float _e47 = lit_1;
            float _e54 = sun_depth(sun_map_1, tap_1);
            lit_1 = (_e47 + ((weight_1.x * weight_1.y) * step((depth_1 + dot(slope_1, (tap_1 - uv_1))), _e54)));
        }
    }
    float _e61 = lit_1;
    return _e61;
}

float sun_light(S3_Frame frame_1, highp sampler2D sun_map_1, S4_SunPlace at_1, vec2 pixel_1, float soft_1, bool flat_1) {
    float r_1 = 0.0;
    float few_1 = 0.0;
    int i_1 = 0;
    vec2 found_1 = vec2(0.0);
    int i_2 = -1;
    vec2 o_1 = vec2(0.0);
    vec2 tap_1 = vec2(0.0);
    vec2 way_1 = vec2(1.0, 0.0);
    float total_1 = 0.0;
    int i_3 = 0;
    vec2 turn_1 = vec2(1.0, 0.0);
    float lit_1 = 0.0;
    int i_4 = 0;
    if (((frame_1.quality.y < 0.5) || at_1.outside)) {
        return 1.0;
    }
    if ((frame_1.quality.x < 0.9)) {
        float _e21 = sun_depth(sun_map_1, at_1.uv);
        return step(at_1.depth, _e21);
    }
    if ((frame_1.quality.x < 2.0)) {
        float _e29 = sun_compare(sun_map_1, at_1.uv, at_1.depth);
        return _e29;
    }
    r_1 = frame_1.quality.z;
    if ((frame_1.quality.x < 5.0)) {
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e68 = i_1;
                i_1 = (_e68 + 1);
            }
            loop_init_1 = false;
            int _e42 = i_1;
            if ((_e42 < 4)) {
            } else {
                break;
            }
            {
                int _e44 = i_1;
                int _e48 = i_1;
                float _e56 = r_1;
                vec2 o_2 = ((vec2(float((_e44 - 2 * (_e44 / 2))), float((_e48 / 2))) - vec2(0.5)) * _e56);
                float _e58 = few_1;
                float _e65 = sun_compare(sun_map_1, (at_1.uv + o_2), (at_1.depth + dot(at_1.slope, o_2)));
                few_1 = (_e58 + _e65);
            }
        }
        float _e70 = few_1;
        return (_e70 * 0.25);
    }
    float texel_1 = frame_1.shadow.w;
    if ((frame_1.quality.y > 1.5)) {
        bool large_1 = (flat_1 && (at_1.footprint < texel_1));
        float _e82 = r_1;
        float search_1 = min(_e82, (texel_1 * 6.0));
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e153 = i_2;
                i_2 = (_e153 + 1);
            }
            loop_init_2 = false;
            int _e92 = i_2;
            if ((_e92 < 16)) {
            } else {
                break;
            }
            {
                o_1 = vec2(0.0);
                int _e97 = i_2;
                if ((_e97 >= 0)) {
                    int _e100 = i_2;
                    vec2 _e101 = disk(_e100);
                    o_1 = (_e101 * search_1);
                }
                if (large_1) {
                    vec2 _e103 = found_1;
                    vec2 _e105 = o_1;
                    vec2 _e109 = o_1;
                    vec2 _e113 = before_surface(sun_map_1, (at_1.uv + _e105), (at_1.depth + dot(at_1.slope, _e109)), at_1.slope);
                    found_1 = (_e103 + _e113);
                } else {
                    vec2 _e116 = o_1;
                    tap_1 = (at_1.uv + _e116);
                    if (flat_1) {
                        vec2 _e119 = tap_1;
                        tap_1 = clamp(((floor((_e119 / vec2(texel_1))) + vec2(0.5)) * texel_1), vec2((0.5 * texel_1)), vec2((1.0 - (0.5 * texel_1))));
                    }
                    vec2 _e138 = tap_1;
                    vec2 _e143 = tap_1;
                    float _e144 = sun_depth(sun_map_1, _e143);
                    float gap_1 = ((at_1.depth + dot(at_1.slope, (_e138 - at_1.uv))) - _e144);
                    if ((gap_1 > 1e-6)) {
                        vec2 _e148 = found_1;
                        found_1 = (_e148 + vec2(gap_1, 1.0));
                    }
                }
            }
        }
        float _e156 = found_1.y;
        if (((_e156 == 0.0) && (soft_1 <= 0.0))) {
            if (flat_1) {
                float _e165 = plane_compare(sun_map_1, at_1.uv, at_1.depth, at_1.slope);
                return _e165;
            }
            return 1.0;
        }
        float _e168 = found_1.x;
        float _e170 = found_1.y;
        float _e174 = depth_in_metre(frame_1);
        float _e180 = uv_in_metre(frame_1);
        float half_shade_1 = ((((_e168 / max(_e170, 1.0)) / max(_e174, 1e-6)) * 0.05) * _e180);
        float _e182 = r_1;
        float _e188 = r_1;
        r_1 = min(clamp(half_shade_1, min(_e182, (texel_1 * (large_1 ? 1.5 : 0.5))), _e188), search_1);
        float _e196 = r_1;
        if ((((flat_1 && !(large_1)) && (soft_1 <= 0.0)) && (_e196 <= texel_1))) {
            float _e202 = plane_compare(sun_map_1, at_1.uv, at_1.depth, at_1.slope);
            return _e202;
        }
    }
    if ((soft_1 > 0.0)) {
        float _e208 = uv_in_metre(frame_1);
        float inside_1 = (clamp(soft_1, 0.0, 1.0) * _e208);
        float _e210 = r_1;
        float _e211 = r_1;
        r_1 = sqrt(((_e210 * _e211) + (inside_1 * inside_1)));
    }
    float part_1 = fract(frame_1.quality.x);
    if ((part_1 <= 0.25)) {
        int i_end_1 = ((frame_1.quality.x > 16.0) ? 128 : 64);
        vec2 turn_2 = ((i_end_1 == 128) ? vec2(-0.7373689, 0.6754903) : vec2(0.0874257, -0.996171));
        bool loop_init_3 = true;
        while(true) {
            if (!loop_init_3) {
                int _e295 = i_3;
                i_3 = (_e295 + 1);
            }
            loop_init_3 = false;
            int _e245 = i_3;
            if ((_e245 < i_end_1)) {
            } else {
                break;
            }
            {
                int _e247 = i_3;
                float square_1 = (1.0 - sqrt((1.0 - ((float((_e247 * (128 / i_end_1))) + 0.5) / 128.0))));
                vec2 _e261 = way_1;
                float _e264 = r_1;
                vec2 o_3 = ((_e261 * sqrt(square_1)) * _e264);
                float _e266 = total_1;
                float _e273 = sun_compare(sun_map_1, (at_1.uv + o_3), (at_1.depth + dot(at_1.slope, o_3)));
                total_1 = (_e266 + _e273);
                float _e276 = way_1.x;
                float _e280 = way_1.y;
                float _e285 = way_1.x;
                float _e289 = way_1.y;
                way_1 = vec2(((_e276 * turn_2.x) - (_e280 * turn_2.y)), ((_e285 * turn_2.y) + (_e289 * turn_2.x)));
            }
        }
        float _e297 = total_1;
        return (_e297 / float(i_end_1));
    }
    float _e306 = r_1;
    if (((part_1 <= 0.6) && (_e306 >= (texel_1 * 3.2)))) {
        float angle_1 = (6.2831855 * fract(((52.982918 * fract(dot(pixel_1, vec2(0.06711056, 0.00583715)))) + (floor((frame_1.eye.w * 60.0)) * 0.618034))));
        turn_1 = vec2(cos(angle_1), sin(angle_1));
    }
    int count_1 = int(frame_1.quality.x);
    int i_end_2 = min(count_1, 24);
)"
R"(    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e376 = i_4;
            i_4 = (_e376 + 1);
        }
        loop_init_4 = false;
        int _e341 = i_4;
        if ((_e341 < i_end_2)) {
        } else {
            break;
        }
        {
            int _e343 = i_4;
            vec2 _e344 = disk(_e343);
            float _e347 = turn_1.x;
            float _e351 = turn_1.y;
            float _e356 = turn_1.y;
            float _e360 = turn_1.x;
            float _e364 = r_1;
            vec2 o_4 = (vec2(((_e344.x * _e347) - (_e344.y * _e351)), ((_e344.x * _e356) + (_e344.y * _e360))) * _e364);
            float _e366 = lit_1;
            float _e373 = sun_compare(sun_map_1, (at_1.uv + o_4), (at_1.depth + dot(at_1.slope, o_4)));
            lit_1 = (_e366 + _e373);
        }
    }
    float _e378 = lit_1;
    return (_e378 / float(count_1));
}

#endif
#if !defined(NEMI_NO_LIGHT_GRID)
vec4 number(highp sampler2D light_map_1, int width_1, int i_1) {
    vec4 _e7 = texelFetch(light_map_1, ivec2((i_1 - width_1 * (i_1 / width_1)), (i_1 / width_1)), 0);
    return _e7;
}

vec3 axis(int i_1) {
    return vec3(((i_1 == 0) ? 1.0 : 0.0), ((i_1 == 1) ? 1.0 : 0.0), ((i_1 == 2) ? 1.0 : 0.0));
}

bool inside_grid(vec3 cell_1, vec3 cells_1) {
    return ((((((cell_1.x >= 0.0) && (cell_1.y >= 0.0)) && (cell_1.z >= 0.0)) && (cell_1.x < cells_1.x)) && (cell_1.y < cells_1.y)) && (cell_1.z < cells_1.z));
}

int cell_number(vec3 cell_1, vec3 cells_1) {
    return int((cell_1.x + (cells_1.x * (cell_1.y + (cells_1.y * cell_1.z)))));
}

bool flag(float flags_1, int bit_1) {
    int _e3 = (int(flags_1) / bit_1);
    return ((_e3 - 2 * (_e3 / 2)) == 1);
}

vec3 cube_side(vec3 v_1) {
    vec3 a_1 = abs(v_1);
    if (((a_1.x >= a_1.y) && (a_1.x >= a_1.z))) {
        return vec3(((v_1.x > 0.0) ? 0.0 : 1.0), (vec2(((v_1.x > 0.0) ? -(v_1.z) : v_1.z), v_1.y) / vec2(a_1.x)));
    }
    if ((a_1.y >= a_1.z)) {
        return vec3(((v_1.y > 0.0) ? 2.0 : 3.0), (vec2(v_1.x, ((v_1.y > 0.0) ? -(v_1.z) : v_1.z)) / vec2(a_1.y)));
    }
    return vec3(((v_1.z > 0.0) ? 4.0 : 5.0), (vec2(((v_1.z > 0.0) ? v_1.x : -(v_1.x)), v_1.y) / vec2(a_1.z)));
}

float probe_sees(vec4 plane_1, vec3 q_1, float distance_1) {
    float square_1 = dot(plane_1.yzw, plane_1.yzw);
    float ratio_1 = dot(plane_1.yzw, q_1);
    if (((ratio_1 > 0.0) && ((ratio_1 * ratio_1) > (((0.0001 * square_1) * distance_1) * distance_1)))) {
        return ((ratio_1 <= (1.0 + (0.03 * sqrt(square_1)))) ? 1.0 : 0.0);
    }
    return (((distance_1 - 0.03) <= plane_1.x) ? 1.0 : 0.0);
}

float probe_shadow(highp sampler2D light_map_1, int width_1, int offset_1, vec3 q_1, float distance_1, bool moments_1) {
    float plain_1 = 0.0;
    vec2 both_1 = vec2(0.0);
    int i_1 = 0;
    vec3 _e6 = cube_side(q_1);
    vec2 texel_1 = ((((_e6.yz * 0.5) + vec2(0.5)) * 4.0) - vec2(0.5));
    vec2 f_1 = fract(texel_1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e80 = i_1;
            i_1 = (_e80 + 1);
        }
        loop_init_1 = false;
        int _e27 = i_1;
        if ((_e27 < 4)) {
        } else {
            break;
        }
        {
            int _e29 = i_1;
            int _e33 = i_1;
            vec2 corner_1 = vec2(float((_e29 - 2 * (_e29 / 2))), float((_e33 / 2)));
            ivec2 p_1 = ivec2(ivec2(clamp((floor(texel_1) + corner_1), vec2(0.0), vec2(3.0))));
            vec2 w_1 = mix((vec2(1.0) - f_1), f_1, corner_1);
            vec4 _e64 = number(light_map_1, width_1, ((((offset_1 + 4) + (int(_e6.x) * 16)) + (p_1.y * 4)) + p_1.x));
            if (moments_1) {
                vec2 _e65 = both_1;
                both_1 = (_e65 + (_e64.xy * (w_1.x * w_1.y)));
            } else {
                float _e72 = plain_1;
                float _e76 = probe_sees(_e64, q_1, distance_1);
                plain_1 = (_e72 + ((w_1.x * w_1.y) * _e76));
            }
        }
    }
    if (!(moments_1)) {
        float _e83 = plain_1;
        return _e83;
    }
    float _e85 = both_1.x;
    if ((distance_1 <= _e85)) {
        return 1.0;
    }
    float _e89 = both_1.y;
    float _e91 = both_1.x;
    float _e93 = both_1.x;
    float spread_1 = max((_e89 - (_e91 * _e93)), 0.0001);
    float _e99 = both_1.x;
    float more_1 = (distance_1 - _e99);
    float part_1 = (spread_1 / (spread_1 + (more_1 * more_1)));
    return ((part_1 * part_1) * part_1);
}

vec3 three_dots(highp sampler2D light_map_1, int width_1, int i_1, vec4 n_1) {
    vec4 _e4 = number(light_map_1, width_1, i_1);
    vec4 _e8 = number(light_map_1, width_1, (i_1 + 1));
    vec4 _e12 = number(light_map_1, width_1, (i_1 + 2));
    return vec3(dot(_e4, n_1), dot(_e8, n_1), dot(_e12, n_1));
}

vec3 cube_way(int side_1, vec2 c_1) {
    if ((side_1 == 0)) {
        return vec3(1.0, c_1.y, -(c_1.x));
    }
    if ((side_1 == 1)) {
        return vec3(-1.0, c_1.y, c_1.x);
    }
    if ((side_1 == 2)) {
        return vec3(c_1.x, 1.0, -(c_1.y));
    }
    if ((side_1 == 3)) {
        return vec3(c_1.x, -1.0, c_1.y);
    }
    if ((side_1 == 4)) {
        return vec3(c_1.x, c_1.y, 1.0);
    }
    return vec3(-(c_1.x), c_1.y, -1.0);
}

ivec3 cube_texel(int resolution_1, int side_1, ivec2 texel_1) {
    if (((((texel_1.x >= 0) && (texel_1.y >= 0)) && (texel_1.x < resolution_1)) && (texel_1.y < resolution_1))) {
        return ivec3(side_1, texel_1);
    }
    vec3 _e30 = cube_way(side_1, ((((vec2(vec2(texel_1)) + vec2(0.5)) * 2.0) / vec2(float(resolution_1))) - vec2(1.0)));
    vec3 _e31 = cube_side(_e30);
    return ivec3(int(_e31.x), min(max(ivec2(ivec2(floor((((_e31.yz * 0.5) + vec2(0.5)) * float(resolution_1))))), ivec2(0)), ivec2((resolution_1 - 1))));
}

int cube_place(S2_Shadow s_1, ivec3 at_1) {
    return ((((s_1.offset + 1) + ((at_1.x * s_1.resolution) * s_1.resolution)) + (at_1.z * s_1.resolution)) + at_1.y);
}

float cube_lit(highp sampler2D light_map_1, int width_1, S2_Shadow s_1, ivec2 by_1) {
    float depth_1 = 0.0;
    ivec3 _e8 = cube_texel(s_1.resolution, s_1.side, (s_1.texel + by_1));
    int _e9 = cube_place(s_1, _e8);
    vec4 _e10 = number(light_map_1, width_1, _e9);
    vec3 _e27 = cube_way(_e8.x, ((((vec2(vec2(_e8.yz)) + vec2(0.5)) * 2.0) / vec2(float(s_1.resolution))) - vec2(1.0)));
    vec3 ray_1 = normalize(_e27);
    float here_1 = dot(_e10.yzw, s_1.way);
    float there_1 = dot(_e10.yzw, ray_1);
    depth_1 = _e10.x;
    if ((((abs(dot(_e10.yzw, s_1.n)) > 0.8) && (abs(here_1) > 0.01)) && ((here_1 * there_1) > 0.0))) {
        float _e50 = depth_1;
        depth_1 = (_e50 * clamp((there_1 / here_1), 0.5, 2.0));
    }
    float _e59 = depth_1;
    return (((s_1.distance_ - s_1.bias) <= _e59) ? 1.0 : 0.0);
}

float cube_smooth(highp sampler2D light_map_1, int width_1, S2_Shadow s_1, ivec2 by_1, vec2 f_1) {
    float _e5 = cube_lit(light_map_1, width_1, s_1, by_1);
    float _e10 = cube_lit(light_map_1, width_1, s_1, (by_1 + ivec2(1, 0)));
    float _e17 = cube_lit(light_map_1, width_1, s_1, (by_1 + ivec2(0, 1)));
    float _e22 = cube_lit(light_map_1, width_1, s_1, (by_1 + ivec2(1, 1)));
    return mix(mix(_e5, _e10, f_1.x), mix(_e17, _e22, f_1.x), f_1.y);
}

float spline(float x_1) {
    float a_1 = abs(x_1);
    if ((a_1 < 1.0)) {
        return ((0.6666667 - (a_1 * a_1)) + (((0.5 * a_1) * a_1) * a_1));
    }
    return ((a_1 < 2.0) ? ((((2.0 - a_1) * (2.0 - a_1)) * (2.0 - a_1)) / 6.0) : 0.0);
}

float cube_shadow(highp sampler2D light_map_1, int width_1, int offset_1, vec3 from_1, vec3 n_1, float facing_1, int most_1) {
    int taps_1 = 0;
    float lit_1 = 0.0;
    int j_1 = 0;
    int i_1 = 0;
    float spread_1 = 1.0;
    vec2 before_1 = vec2(0.0);
    int j_2 = -1;
    int i_2 = 0;
    vec2 sum_1 = vec2(0.0);
    int k_1 = 0;
    int j_3 = 0;
    int i_3 = 0;
    if ((offset_1 <= 0)) {
        return 1.0;
    }
    vec4 _e10 = number(light_map_1, width_1, offset_1);
    int resolution_1 = int(_e10.x);
    float texel_1 = ((2.0 * length(from_1)) / float(resolution_1));
    vec3 p_1 = (from_1 + (n_1 * (texel_1 * (0.5 + (1.5 * sqrt(max((1.0 - (facing_1 * facing_1)), 0.0)))))));
    float distance_1 = length(p_1);
    vec3 way_1 = (p_1 / vec3(max(distance_1, 1e-6)));
    taps_1 = most_1;
    if ((_e10.y < 0.0)) {
        int _e40 = taps_1;
        taps_1 = min(_e40, 4);
    }
    vec3 _e43 = cube_side(way_1);
    vec2 t_1 = ((((_e43.yz * 0.5) + vec2(0.5)) * float(resolution_1)) - vec2(0.5));
    vec2 f_1 = (t_1 - floor(t_1));
    ivec2 base_1 = ivec2(ivec2(floor(t_1)));
    S2_Shadow s_1 = S2_Shadow(offset_1, int(_e43.x), base_1, resolution_1, way_1, n_1, distance_1, (abs(_e10.y) + ((texel_1 * 0.5) * (1.0 - facing_1))));
    int _e71 = taps_1;
    if ((_e71 <= 1)) {
        float _e76 = cube_smooth(light_map_1, width_1, s_1, ivec2(0), f_1);
        return _e76;
    }
    int _e79 = taps_1;
    if ((_e79 < 6)) {
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e134 = j_1;
                j_1 = (_e134 + 1);
            }
            loop_init_1 = false;
            int _e85 = j_1;
            if ((_e85 < 4)) {
            } else {
                break;
            }
            {
                int _e88 = j_1;
                int _e96 = j_1;
                float y_1 = ((_e96 == 0) ? (1.0 - f_1.y) : ((_e88 == 3) ? f_1.y : 1.0));
                i_1 = 0;
                bool loop_init_2 = true;
                while(true) {
                    if (!loop_init_2) {
                        int _e131 = i_1;
                        i_1 = (_e131 + 1);
                    }
                    loop_init_2 = false;
                    int _e103 = i_1;
                    if ((_e103 < 4)) {
                    } else {
                        break;
                    }
                    {
                        int _e106 = i_1;
                        int _e114 = i_1;
                        float x_1 = ((_e114 == 0) ? (1.0 - f_1.x) : ((_e106 == 3) ? f_1.x : 1.0));
                        float _e118 = lit_1;
                        int _e120 = i_1;
                        int _e123 = j_1;
                        float _e127 = cube_lit(light_map_1, width_1, s_1, ivec2((_e120 - 1), (_e123 - 1)));
                        lit_1 = (_e118 + ((x_1 * y_1) * _e127));
                    }
                }
            }
        }
        float _e136 = lit_1;
        return (_e136 / 9.0);
    }
    float source_1 = fract(_e10.x);
    if ((source_1 > 0.0)) {
        bool loop_init_3 = true;
        while(true) {
            if (!loop_init_3) {
                int _e178 = j_2;
                j_2 = (_e178 + 1);
            }
            loop_init_3 = false;
            int _e151 = j_2;
            if ((_e151 < 3)) {
            } else {
                break;
            }
            {
                i_2 = -1;
                bool loop_init_4 = true;
                while(true) {
                    if (!loop_init_4) {
                        int _e175 = i_2;
                        i_2 = (_e175 + 1);
                    }
                    loop_init_4 = false;
                    int _e156 = i_2;
                    if ((_e156 < 3)) {
                    } else {
                        break;
                    }
                    {
                        int _e159 = i_2;
                        int _e160 = j_2;
                        ivec3 _e163 = cube_texel(resolution_1, s_1.side, (base_1 + ivec2(_e159, _e160)));
                        int _e164 = cube_place(s_1, _e163);
                        vec4 _e165 = number(light_map_1, width_1, _e164);
                        float d_1 = _e165.x;
                        if ((d_1 < (distance_1 - s_1.bias))) {
                            vec2 _e170 = before_1;
                            before_1 = (_e170 + vec2(d_1, 1.0));
                        }
                    }
                }
            }
        }
        float _e181 = before_1.y;
        if ((_e181 > 0.0)) {
)"
R"(            float _e185 = before_1.x;
            float _e187 = before_1.y;
            float caster_1 = (_e185 / _e187);
            spread_1 = clamp((((source_1 * (distance_1 - caster_1)) / max(caster_1, 0.001)) / max((texel_1 * 1.5), 1e-6)), 1.0, 2.0);
        }
    }
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e232 = k_1;
            k_1 = (_e232 + 1);
        }
        loop_init_5 = false;
        int _e208 = k_1;
        if ((_e208 < 6)) {
        } else {
            break;
        }
        {
            vec2 _e210 = sum_1;
            int _e211 = k_1;
            float _e219 = spline(((float((_e211 - 2)) - f_1.x) / 1.5));
            int _e220 = k_1;
            float _e228 = spline(((float((_e220 - 2)) - f_1.y) / 1.5));
            sum_1 = (_e210 + vec2(_e219, _e228));
        }
    }
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            int _e310 = j_3;
            j_3 = (_e310 + 1);
        }
        loop_init_6 = false;
        int _e237 = j_3;
        if ((_e237 < 6)) {
        } else {
            break;
        }
        {
            int _e239 = j_3;
            float _e247 = spline(((float((_e239 - 2)) - f_1.y) / 1.5));
            i_3 = 0;
            bool loop_init_7 = true;
            while(true) {
                if (!loop_init_7) {
                    int _e307 = i_3;
                    i_3 = (_e307 + 1);
                }
                loop_init_7 = false;
                int _e251 = i_3;
                if ((_e251 < 6)) {
                } else {
                    break;
                }
                {
                    int _e253 = i_3;
                    float _e261 = spline(((float((_e253 - 2)) - f_1.x) / 1.5));
                    if (((_e247 > 0.0) && (_e261 > 0.0))) {
                        float _e267 = spread_1;
                        if ((_e267 <= 1.0)) {
                            float _e270 = lit_1;
                            int _e272 = i_3;
                            int _e275 = j_3;
                            float _e279 = cube_lit(light_map_1, width_1, s_1, ivec2((_e272 - 2), (_e275 - 2)));
                            lit_1 = (_e270 + ((_e261 * _e247) * _e279));
                        } else {
                            int _e282 = i_3;
                            int _e286 = j_3;
                            float _e292 = spread_1;
                            vec2 q_1 = (t_1 + ((vec2(float((_e282 - 2)), float((_e286 - 2))) - f_1) * _e292));
                            float _e295 = lit_1;
                            float _e303 = cube_smooth(light_map_1, width_1, s_1, (ivec2(ivec2(floor(q_1))) - base_1), (q_1 - floor(q_1)));
                            lit_1 = (_e295 + ((_e261 * _e247) * _e303));
                        }
                    }
                }
            }
        }
    }
    float _e312 = lit_1;
    float _e314 = sum_1.x;
    float _e316 = sum_1.y;
    return (_e312 / max((_e314 * _e316), 1e-6));
}

#endif
#if NEMI_HDR
vec3 decode(vec3 c_1) {
    {
        vec3 _e1 = from_srgb(c_1);
        return _e1;
    }
}

vec3 encode(vec3 c_1) {
    {
        return max(c_1, vec3(0.0));
    }
}

vec3 tone(vec3 c_1, bool map_1) {
    {
        return max(c_1, vec3(0.0));
    }
}

#endif
#if !NEMI_HDR
vec3 decode(vec3 c_1) {
    return (c_1 * c_1);
}

vec3 encode(vec3 c_1) {
    return sqrt(c_1);
}

vec3 tone(vec3 c_1, bool map_1) {
    if (map_1) {
        return clamp(((c_1 * ((2.51 * c_1) + vec3(0.03))) / ((c_1 * ((2.43 * c_1) + vec3(0.59))) + vec3(0.14))), vec3(0.0), vec3(1.0));
    }
    return clamp(c_1, vec3(0.0), vec3(1.0));
}

#endif
vec3 mirrored_buf0_(highp sampler2D reflection_1, vec2 pixel_1, vec3 c_1, vec3 place_1, vec3 n_1, vec3 eye_1, bool flat_1) {
    vec4 sky_1 = u2[3];
    if ((sky_1.y <= 0.0)) {
        return c_1;
    }
    vec4 clouds_1 = u2[2];
    vec2 waves_1 = vec2(sin(((place_1.z * 3.0) + (clouds_1.x * 11.0))), sin(((place_1.x * 2.6) - (clouds_1.y * 9.0))));
    vec2 at_1 = (vec2((1.0 - (pixel_1.x * sky_1.z)), (pixel_1.y * sky_1.w)) + (flat_1 ? ((waves_1 * 0.0015) + (n_1.xz * 0.012)) : (waves_1 * 0.006)));
    float share_1 = ((flat_1 ? 0.12 : 0.08) + (0.45 * pow((1.0 - max(dot(n_1, eye_1), 0.0)), 3.0)));
    vec4 _e67 = textureLod(reflection_1, vec2(at_1), 0.0);
    return mix(c_1, _e67.xyz, (share_1 * sky_1.y));
}

S2_Near near_lamp_buf1_(int i_1, vec3 place_1) {
    float fade_1 = 0.0;
    vec4 _e6 = u2[(5 + i_1)];
    vec3 to_1 = (_e6.xyz - place_1);
    float square_1 = dot(to_1, to_1);
    float radius_1 = u2[(5 + i_1)].w;
    float left_1 = clamp((1.0 - (square_1 / (radius_1 * radius_1))), 0.0, 1.0);
    fade_1 = (left_1 * left_1);
    vec3 way_1 = (to_1 * (1.0 / sqrt(max(square_1, 1e-6))));
    vec4 spot_1 = u2[(26 + i_1)];
    if ((spot_1.w > -1.5)) {
        float _e45 = u2[(13 + i_1)].w;
        float cone_1 = smoothstep(spot_1.w, _e45, dot(-(way_1), spot_1.xyz));
        float _e50 = fade_1;
        fade_1 = ((_e50 * cone_1) * cone_1);
    }
    float _e53 = fade_1;
    return S2_Near(way_1, _e53, sqrt(square_1));
}

vec2 map_uv_buf2_(vec2 place_1) {
    vec4 _e3 = u2[0];
    float _e9 = u2[0].z;
    vec2 uv_1 = ((place_1 - _e3.xy) * _e9);
    float _e19 = u2[1].z;
    return vec2(uv_1.x, ((_e19 > 0.5) ? (1.0 - uv_1.y) : uv_1.y));
}

#if defined(NEMI_NO_LIGHT_GRID)
S2_Lit grid_light_buf5_(vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    {
        return S2_Lit(vec3(0.0), vec3(0.0), 1.0);
    }
}

bool has_grid_buf6_() {
    {
        return false;
    }
}

vec3 simple_light_buf7_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float shine_1) {
    vec3 c_1 = vec3(0.0);
    int i_1 = 0;
    bool _e6 = has_grid_buf6_();
    if (_e6) {
        S2_Lit _e9 = grid_light_buf5_(place_1, n_1, eye_1, 0.5, 1.0);
        return (_e9.diffuse + (_e9.shine * shine_1));
    }
    float _e20 = u2[0].w;
    if ((_e20 > 0.5)) {
        vec2 _e24 = map_uv_buf2_(place_1.xz);
        vec4 _e26 = textureLod(light_map_1, vec2(_e24), 0.0);
        float _e31 = u2[1].y;
        float _e32 = map_fade(_e24);
        vec3 m_1 = (_e26.xyz * (_e31 * _e32));
        c_1 = (m_1 * (0.4 + (0.3 * max(n_1.y, 0.0))));
        if ((shine_1 > 0.6)) {
            vec4 clouds_1 = u2[2];
            float wave_1 = ((sin(((place_1.x * 3.1) + (clouds_1.x * 9.0))) * sin(((place_1.z * 2.7) - (clouds_1.y * 7.0)))) + (0.6 * sin((((place_1.x + place_1.z) * 4.7) - (clouds_1.x * 13.0)))));
            vec3 _e78 = c_1;
            c_1 = (_e78 + (m_1 * (shine_1 * (0.25 + ((0.35 * wave_1) * wave_1)))));
        }
    }
    float _e90 = u2[1].x;
    int i_end_1 = min(int(_e90), 8);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e131 = i_1;
            i_1 = (_e131 + 1);
        }
        loop_init_1 = false;
        int _e96 = i_1;
        if ((_e96 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e98 = i_1;
            S2_Near _e99 = near_lamp_buf1_(_e98, place_1);
            float part_1 = ((max(dot(n_1, _e99.way), 0.0) - 0.5) * 0.6);
            vec3 _e108 = c_1;
            int _e110 = i_1;
            vec4 _e114 = u2[(13 + _e110)];
            c_1 = (_e108 + (_e114.xyz * (_e99.fade * (part_1 + (pow(max(dot(n_1, normalize((_e99.way + eye_1))), 0.0), 40.0) * shine_1)))));
        }
    }
    vec3 _e133 = c_1;
    return max(_e133, vec3(0.0));
}

#endif
#if !defined(NEMI_NO_LIGHT_GRID)
S2_GridLamp grid_lamp_buf3_(highp sampler2D light_map_1, int width_1, int at_1, vec3 place_1, vec3 n_1, bool inside_1, int taps_1) {
    S2_GridLamp lamp_1 = S2_GridLamp(vec3(0.0), vec3(0.0), 0.0, 0.0);
    float emits_1 = 1.0;
    lamp_1 = S2_GridLamp(vec3(0.0), n_1, 0.0, 1.0);
    vec4 _e13 = number(light_map_1, width_1, at_1);
    vec3 delta_1 = (_e13.xyz - place_1);
    float square_1 = dot(delta_1, delta_1);
    if ((square_1 >= (_e13.w * _e13.w))) {
        S2_GridLamp _e21 = lamp_1;
        return _e21;
    }
    vec3 way_1 = (delta_1 * (1.0 / sqrt(max(square_1, 1e-6))));
    float facing_1 = dot(n_1, way_1);
    if ((!(inside_1) && (facing_1 <= 0.0))) {
        S2_GridLamp _e33 = lamp_1;
        return _e33;
    }
    float fade_1 = (1.0 - (square_1 / (_e13.w * _e13.w)));
    vec4 _e42 = number(light_map_1, width_1, (at_1 + 1));
    if ((_e42.w > 0.0)) {
        vec4 _e50 = number(light_map_1, width_1, int(_e42.w));
        if ((_e50.z > 0.5)) {
            lamp_1.shines = 0.0;
            vec4 _e58 = number(light_map_1, width_1, int(_e50.w));
            emits_1 = max(dot(_e58.xyz, -(way_1)), 0.0);
        }
    }
    float _e64 = emits_1;
    if ((_e64 <= 0.0)) {
        S2_GridLamp _e67 = lamp_1;
        return _e67;
    }
    float _e79 = cube_shadow(light_map_1, width_1, int(_e42.w), -(delta_1), ((facing_1 < 0.0) ? -(n_1) : n_1), (inside_1 ? max(abs(facing_1), 0.05) : facing_1), taps_1);
    vec4 _e84 = u2[23];
    float _e93 = emits_1;
    lamp_1.light = ((((_e42.xyz * _e84.xyz) * ((fade_1 * fade_1) / (1.0 + square_1))) * _e79) * _e93);
    lamp_1.way = way_1;
    lamp_1.facing = facing_1;
    S2_GridLamp _e97 = lamp_1;
    return _e97;
}

vec4 bounced_buf4_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1) {
    bool local_1 = false;
    int last_1 = 0;
    vec4 sum_1 = vec4(0.0);
    float total_1 = 0.0;
    vec4 all_1 = vec4(0.0);
    float all_total_1 = 0.0;
    int i_1 = 0;
    vec3 corner_1 = vec3(0.0);
    float weight_1 = 0.0;
    float space_1 = 0.0;
    float seen_1 = 0.0;
    float v_1 = 0.0;
    vec3 value_1 = vec3(0.0);
    bool local_2 = false;
    bool local_3 = false;
    float sky_1 = 0.0;
    vec4 result_1 = vec4(0.0);
    vec4 other_1 = vec4(0.0);
    bool local_4 = false;
    float _e6 = u2[22].w;
    int width_1 = int(_e6);
    float _e11 = u2[23].w;
    if (!((_e11 < 0.5))) {
        vec4 _e18 = number(light_map_1, width_1, 0);
        local_1 = (_e18.z <= 0.0);
    } else {
        local_1 = true;
    }
    bool _e23 = local_1;
    if (_e23) {
        return vec4(0.0, 0.0, 0.0, 1.0);
    }
    vec4 grid_1 = u2[21];
    vec4 _e34 = u2[22];
    vec3 cells_1 = _e34.xyz;
    vec3 at_1 = (((place_1 - grid_1.xyz) * grid_1.w) - vec3(0.5));
    vec3 f_1 = fract(at_1);
    float _e47 = u2[23].w;
    bool phone_1 = (_e47 < 1.5);
    int first_1 = ((f_1.x >= f_1.y) ? ((f_1.x >= f_1.z) ? 0 : 2) : ((f_1.y >= f_1.z) ? 1 : 2));
    last_1 = ((f_1.x <= f_1.y) ? ((f_1.x <= f_1.z) ? 0 : 2) : ((f_1.y <= f_1.z) ? 1 : 2));
    int _e83 = last_1;
    if ((first_1 == _e83)) {
        int _e86 = (first_1 + 2);
        last_1 = (_e86 - 3 * (_e86 / 3));
    }
    int _e91 = last_1;
    int middle_1 = ((3 - first_1) - _e91);
    vec3 _e93 = axis(first_1);
    vec3 _e94 = axis(middle_1);
    int _e95 = last_1;
    vec3 _e96 = axis(_e95);
    vec3 parts_1 = vec3(dot(f_1, _e93), dot(f_1, _e94), dot(f_1, _e96));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e396 = i_1;
            i_1 = (_e396 + 1);
        }
        loop_init_1 = false;
        int _e114 = i_1;
        if ((_e114 < 8)) {
        } else {
            break;
        }
        {
            int _e116 = i_1;
            float _e120 = total_1;
            if (((phone_1 && (_e116 == 4)) && (_e120 >= 0.05))) {
                break;
            }
            int _e124 = i_1;
            int _e128 = i_1;
            int _e130 = (_e128 / 2);
            int _e134 = i_1;
            corner_1 = vec3(float((_e124 - 2 * (_e124 / 2))), float((_e130 - 2 * (_e130 / 2))), float((_e134 / 4)));
            weight_1 = 0.0;
            if (phone_1) {
                int _e142 = i_1;
                if ((_e142 == 0)) {
                    corner_1 = vec3(0.0);
                    weight_1 = (1.0 - parts_1.x);
                }
                int _e150 = i_1;
                if ((_e150 == 1)) {
                    corner_1 = _e93;
                    weight_1 = (parts_1.x - parts_1.y);
                }
)"
R"(                int _e156 = i_1;
                if ((_e156 == 2)) {
                    corner_1 = (_e93 + _e94);
                    weight_1 = (parts_1.y - parts_1.z);
                }
                int _e163 = i_1;
                if ((_e163 == 3)) {
                    corner_1 = ((_e93 + _e94) + _e96);
                    weight_1 = parts_1.z;
                }
                int _e169 = i_1;
                if ((_e169 == 4)) {
                    corner_1 = _e96;
                }
                int _e172 = i_1;
                if ((_e172 == 5)) {
                    corner_1 = _e94;
                }
                int _e175 = i_1;
                if ((_e175 == 6)) {
                    corner_1 = (_e93 + _e96);
                }
                int _e179 = i_1;
                if ((_e179 == 7)) {
                    corner_1 = (_e94 + _e96);
                }
            }
            vec3 _e184 = corner_1;
            vec3 cell_1 = (floor(at_1) + _e184);
            vec3 _e189 = corner_1;
            vec3 w_1 = mix((vec3(1.0) - f_1), f_1, _e189);
            space_1 = ((w_1.x * w_1.y) * w_1.z);
            if (!(phone_1)) {
                float _e198 = space_1;
                weight_1 = _e198;
            }
            bool _e199 = inside_grid(cell_1, cells_1);
            float _e201 = weight_1;
            float _e202 = space_1;
            if ((!(_e199) || (max(_e201, _e202) <= 1e-6))) {
                continue;
            }
            int _e207 = cell_number(cell_1, cells_1);
            vec4 _e208 = number(light_map_1, width_1, _e207);
            int offset_1 = int(_e208.z);
            if ((offset_1 <= 0)) {
                continue;
            }
            vec3 delta_1 = (place_1 - (grid_1.xyz + ((cell_1 + vec3(0.5)) / vec3(grid_1.w))));
            float distance_1 = length(delta_1);
            seen_1 = 1.0;
            bool _e227 = flag(_e208.w, 16);
            if (_e227) {
                vec3 to_probe_1 = ((distance_1 > 1e-5) ? (-(delta_1) / vec3(max(distance_1, 1e-5))) : n_1);
                float facing_1 = ((0.5 * dot(to_probe_1, n_1)) + 0.5);
                vec3 off_1 = (delta_1 + (n_1 * (0.24 / grid_1.w)));
                float reach_1 = length(off_1);
                v_1 = 1.0;
                if ((reach_1 > 1e-5)) {
                    float _e252 = probe_shadow(light_map_1, width_1, offset_1, off_1, reach_1, true);
                    v_1 = max(_e252, 0.05);
                }
                float _e255 = v_1;
                if ((_e255 < 0.2)) {
                    float _e258 = v_1;
                    float _e259 = v_1;
                    float _e261 = v_1;
                    v_1 = (((_e258 * _e259) * _e261) * 25.0);
                }
                float _e268 = v_1;
                seen_1 = (((facing_1 * facing_1) + 0.2) * _e268);
            } else {
                if ((distance_1 > 1e-5)) {
                    float _e273 = probe_shadow(light_map_1, width_1, offset_1, delta_1, distance_1, false);
                    seen_1 = _e273;
                }
            }
            float _e274 = weight_1;
            float _e275 = seen_1;
            weight_1 = (_e274 * _e275);
            float _e277 = space_1;
            float _e278 = seen_1;
            space_1 = (_e277 * _e278);
            float _e280 = weight_1;
            float _e281 = space_1;
            if ((max(_e280, _e281) <= 0.0)) {
                continue;
            }
            vec4 side_1 = vec4(1.0, n_1);
            value_1 = vec3(0.0);
            bool _e292 = flag(_e208.w, 1);
            if (_e292) {
                vec3 _e293 = three_dots(light_map_1, width_1, offset_1, side_1);
                vec4 _e296 = u2[23];
                value_1 = (_e293 * _e296.xyz);
            }
            bool _e301 = flag(_e208.w, 2);
            if (_e301) {
                vec4 _e306 = u2[24];
                vec4 _e310 = u2[24];
                local_2 = (dot(_e306.xyz, _e310.xyz) > 0.0);
            } else {
                local_2 = false;
            }
            bool _e316 = local_2;
            if (_e316) {
                vec3 _e317 = value_1;
                vec3 _e320 = three_dots(light_map_1, width_1, (offset_1 + 100), side_1);
                vec4 _e323 = u2[24];
                value_1 = (_e317 + (_e320 * _e323.xyz));
            }
            bool _e329 = flag(_e208.w, 4);
            if (_e329) {
                vec4 _e334 = u2[25];
                vec4 _e338 = u2[25];
                local_3 = (dot(_e334.xyz, _e338.xyz) > 0.0);
            } else {
                local_3 = false;
            }
            bool _e344 = local_3;
            if (_e344) {
                vec3 _e345 = value_1;
                vec3 _e348 = three_dots(light_map_1, width_1, (offset_1 + 103), side_1);
                vec4 _e351 = u2[25];
                value_1 = (_e345 + (_e348 * _e351.xyz));
            }
            sky_1 = 0.0;
            bool _e359 = flag(_e208.w, 8);
            if (_e359) {
                vec4 _e362 = number(light_map_1, width_1, (offset_1 + 106));
                sky_1 = clamp((dot(_e362, side_1) / max(0.1, (0.5 + (0.5 * n_1.y)))), 0.0, 1.0);
            }
            vec3 _e375 = value_1;
            float _e379 = sky_1;
            vec4 light_1 = vec4(max(_e375, vec3(0.0)), _e379);
            vec4 _e381 = sum_1;
            float _e382 = weight_1;
            sum_1 = (_e381 + (light_1 * _e382));
            float _e385 = total_1;
            float _e386 = weight_1;
            total_1 = (_e385 + _e386);
            if (phone_1) {
                vec4 _e388 = all_1;
                float _e389 = space_1;
                all_1 = (_e388 + (light_1 * _e389));
                float _e392 = all_total_1;
                float _e393 = space_1;
                all_total_1 = (_e392 + _e393);
            }
        }
    }
    float _e401 = total_1;
    if ((_e401 > 1e-5)) {
        vec4 _e404 = sum_1;
        float _e405 = total_1;
        result_1 = (_e404 / vec4(_e405));
    }
    float _e408 = total_1;
    if ((phone_1 && (_e408 < 0.05))) {
        float _e415 = all_total_1;
        if ((_e415 > 1e-5)) {
            vec4 _e418 = all_1;
            float _e419 = all_total_1;
            other_1 = (_e418 / vec4(_e419));
        }
        vec4 _e422 = other_1;
        vec4 _e423 = result_1;
        float _e424 = total_1;
        result_1 = mix(_e422, _e423, smoothstep(0.005, 0.05, _e424));
    }
    vec4 _e430 = number(light_map_1, width_1, 0);
    bool _e433 = flag(_e430.w, 8);
    if (_e433) {
        bool _e440 = inside_grid(((place_1 - grid_1.xyz) * grid_1.w), cells_1);
        local_4 = _e440;
    } else {
        local_4 = false;
    }
    bool known_1 = local_4;
    vec4 _e443 = result_1;
    float _e446 = result_1.w;
    return vec4(_e443.xyz, (known_1 ? _e446 : 1.0));
}

S2_Lit grid_light_buf5_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    S2_Lit lit_1 = S2_Lit(vec3(0.0), vec3(0.0), 0.0);
    int i_1 = 0;
    vec4 _e7 = bounced_buf4_(light_map_1, place_1, n_1);
    lit_1 = S2_Lit((_e7.xyz * bounce_1), vec3(0.0), _e7.w);
    vec4 _e17 = u2[21];
    float _e23 = u2[21].w;
    vec3 cell_1 = floor(((place_1 - _e17.xyz) * _e23));
    vec4 _e28 = u2[22];
    bool _e30 = inside_grid(cell_1, _e28.xyz);
    if (!(_e30)) {
        S2_Lit _e32 = lit_1;
        return _e32;
    }
    float _e36 = u2[22].w;
    int width_1 = int(_e36);
    vec4 _e40 = u2[22];
    int _e42 = cell_number(cell_1, _e40.xyz);
    vec4 _e43 = number(light_map_1, width_1, _e42);
    float power_1 = mix(8.0, 256.0, ((1.0 - rough_1) * (1.0 - rough_1)));
    int i_end_1 = int(_e43.y);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e106 = i_1;
            i_1 = (_e106 + 1);
        }
        loop_init_1 = false;
        int _e56 = i_1;
        if ((_e56 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e60 = i_1;
            S2_GridLamp _e66 = grid_lamp_buf3_(light_map_1, width_1, (int(_e43.x) + (_e60 * 2)), place_1, n_1, false, 6);
            if ((_e66.facing <= 0.0)) {
                continue;
            }
            vec3 between_1 = (_e66.way + eye_1);
            vec3 half_1 = (between_1 * (1.0 / sqrt(max(dot(between_1, between_1), 1e-6))));
            vec3 _e81 = lit_1.diffuse;
            lit_1.diffuse = (_e81 + (_e66.light * _e66.facing));
            vec3 _e88 = lit_1.shine;
            lit_1.shine = (_e88 + ((_e66.light * (((_e66.facing * pow(max(dot(n_1, half_1), 0.0), power_1)) * (power_1 + 8.0)) * 0.04)) * _e66.shines));
        }
    }
    S2_Lit _e108 = lit_1;
    return _e108;
}

bool has_grid_buf6_() {
    float _e4 = u2[22].x;
    return (_e4 > 0.0);
}

vec3 simple_light_buf7_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float shine_1) {
    vec3 c_1 = vec3(0.0);
    int i_1 = 0;
    bool _e6 = has_grid_buf6_();
    if (_e6) {
        S2_Lit _e9 = grid_light_buf5_(light_map_1, place_1, n_1, eye_1, 0.5, 1.0);
        return (_e9.diffuse + (_e9.shine * shine_1));
    }
    float _e20 = u2[0].w;
    if ((_e20 > 0.5)) {
        vec2 _e24 = map_uv_buf2_(place_1.xz);
        vec4 _e26 = textureLod(light_map_1, vec2(_e24), 0.0);
        float _e31 = u2[1].y;
        float _e32 = map_fade(_e24);
        vec3 m_1 = (_e26.xyz * (_e31 * _e32));
        c_1 = (m_1 * (0.4 + (0.3 * max(n_1.y, 0.0))));
        if ((shine_1 > 0.6)) {
            vec4 clouds_1 = u2[2];
            float wave_1 = ((sin(((place_1.x * 3.1) + (clouds_1.x * 9.0))) * sin(((place_1.z * 2.7) - (clouds_1.y * 7.0)))) + (0.6 * sin((((place_1.x + place_1.z) * 4.7) - (clouds_1.x * 13.0)))));
            vec3 _e78 = c_1;
            c_1 = (_e78 + (m_1 * (shine_1 * (0.25 + ((0.35 * wave_1) * wave_1)))));
        }
    }
    float _e90 = u2[1].x;
    int i_end_1 = min(int(_e90), 8);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e131 = i_1;
            i_1 = (_e131 + 1);
        }
        loop_init_1 = false;
        int _e96 = i_1;
        if ((_e96 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e98 = i_1;
            S2_Near _e99 = near_lamp_buf1_(_e98, place_1);
            float part_1 = ((max(dot(n_1, _e99.way), 0.0) - 0.5) * 0.6);
            vec3 _e108 = c_1;
            int _e110 = i_1;
            vec4 _e114 = u2[(13 + _e110)];
            c_1 = (_e108 + (_e114.xyz * (_e99.fade * (part_1 + (pow(max(dot(n_1, normalize((_e99.way + eye_1))), 0.0), 40.0) * shine_1)))));
        }
    }
    vec3 _e133 = c_1;
    return max(_e133, vec3(0.0));
}

#endif
float cloud_shade_buf8_(vec3 place_1) {
    float much_1 = u2[3].x;
    if ((much_1 <= 0.0)) {
        return 1.0;
    }
    vec4 clouds_1 = u2[2];
    vec2 q_1 = ((place_1.xz * clouds_1.z) + clouds_1.xy);
    float v_1 = ((((sin(q_1.x) * sin((q_1.y * 1.31))) + ((0.6 * sin((((q_1.x * 2.13) + (q_1.y * 1.71)) + 1.7))) * sin(((q_1.y * 2.37) - (q_1.x * 0.93))))) * 0.4) + 0.5);
    return (1.0 - (smoothstep((1.0 - clouds_1.w), (1.25 - clouds_1.w), v_1) * much_1));
}

void main() {
    LitCorner corner_1 = LitCorner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3);
    float open_1 = 0.0;
    vec3 c_1 = vec3(0.0);
    View view_1 = u0;
    S3_Frame frame_1 = u1;
    vec4 t_1 = texture(tex2, vec2(corner_1.uv));
    float a_1 = (t_1.w * corner_1.colour.w);
    vec3 place_1 = corner_1.place.xyz;
    S4_SunPlace _e20 = sun_place(frame_1, place_1, vec3(0.0, 1.0, 0.0), false);
    if ((a_1 < view_1.options.x)) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    vec4 clouds_1 = u2[2];
    vec3 n_1 = normalize(vec3((sin(((place_1.z * 19.0) + (clouds_1.x * 13.0))) * 0.03), 1.0, (sin(((place_1.x * 17.0) - (clouds_1.y * 11.0))) * 0.03)));
    vec3 to_eye_1 = (frame_1.eye.xyz - place_1);
    vec3 eye_1 = normalize(to_eye_1);
)"
R"(    vec3 to_sun_1 = normalize(frame_1.sun.xyz);
    float _e60 = cloud_shade_buf8_(place_1);
    open_1 = _e60;
    if ((view_1.options.y > 0.5)) {
        float _e66 = open_1;
        float _e73 = sun_light(frame_1, tex0, _e20, corner_1.position.xy, 0.0, false);
        open_1 = (_e66 * _e73);
    }
    vec3 _e77 = decode(frame_1.sun_colour.xyz);
    float _e80 = open_1;
    vec3 sun_1 = (_e77 * (frame_1.sun.w * _e80));
    vec3 _e85 = decode(frame_1.sky.xyz);
    float shine_1 = max(dot(n_1, normalize((to_sun_1 + eye_1))), 0.0);
    vec3 _e95 = decode((t_1.xyz * corner_1.colour.xyz));
    c_1 = ((_e95 * (_e85 + (sun_1 * max(to_sun_1.y, 0.0)))) * 0.35);
    vec3 _e105 = c_1;
    c_1 = (_e105 + (_e85 * ((0.1 + (0.55 * pow((1.0 - max(dot(n_1, eye_1), 0.0)), 4.0))) * 0.55)));
    vec3 _e121 = c_1;
    c_1 = (_e121 + (sun_1 * ((pow(shine_1, 220.0) * 2.0) + (pow(shine_1, 40.0) * 0.08))));
    vec3 _e133 = c_1;
    vec3 _e137 = simple_light_buf7_(tex1, place_1, n_1, eye_1, 0.95);
    c_1 = (_e133 + (_e137 * 0.7));
    vec3 colour_1 = c_1;
    vec3 _e144 = decode(frame_1.fog.xyz);
    float density_1 = frame_1.fog.w;
    float distance_1 = length(to_eye_1);
    c_1 = mix(colour_1, _e144, (1.0 - exp((-(distance_1) * density_1))));
    vec3 _e154 = c_1;
    vec3 _e159 = tone(_e154, (frame_1.sky.w > 0.5));
    vec3 _e160 = encode(_e159);
    c_1 = _e160;
    vec3 _e165 = c_1;
    vec3 _e171 = mirrored_buf0_(tex3, corner_1.position.xy, _e165, vec3(place_1.x, 0.0, place_1.z), n_1, eye_1, true);
    _fs2p_location0 = vec4(_e171, a_1);
    return;
}

)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct View {
    float4x4 view_projection;
    float4 options;
    float4 day;
};

struct LitCorner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float4 colour [[user(locn1)]];
    float4 team [[user(locn2)]];
    float4 place [[user(locn3)]];
};

struct S3_Frame {
    float4x4 view_projection;
    float4x4 sun_projection;
    float4x4 from_clip;
    float4 sun;
    float4 sun_colour;
    float4 sky;
    float4 ground;
    float4 fog;
    float4 eye;
    float4 shadow;
    float4 quality;
    float4 field;
    float4 field_height;
    float4 view;
    float4 screen_rays;
    float4x4 far_sun_projection;
    float4 far_sun;
};

struct S4_SunPlace {
    float2 uv;
    float depth;
    bool outside;
    float2 slope;
    float footprint;
};

struct S2_Shadow {
    int offset;
    int side;
    int2 texel;
    int resolution;
    float3 way;
    float3 n;
    float distance_;
    float bias_;
};

struct S2_GridLamp {
    float3 light;
    float3 way;
    float facing;
    float shines;
};

struct S2_Lit {
    float3 diffuse;
    float3 shine;
    float open;
};

struct S2_Near {
    float3 way;
    float fade;
    float distance_;
};

inline __attribute__((always_inline)) float map_fade(float2 uv) {
    float2 edge = min(uv, 1.0f - uv);
    return clamp(min(edge.x, edge.y) * 7.0f, 0.0f, 1.0f);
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
inline __attribute__((always_inline)) float3 in_team(float3 c, float4 team) {
    float much = clamp((min(c.x, c.z) - c.y) * 4.0f, 0.0f, 1.0f) * clamp(1.0f - abs(c.x - c.z) * 4.0f, 0.0f, 1.0f) * team.w;
    return mix(c, team.xyz * max(c.x, c.z), much);
}

inline __attribute__((always_inline)) float2 map_uv_buf0(constant float4* lamps, float2 place) {
    float2 uv = (place - lamps[0].xy) * lamps[0].z;
    return float2(uv.x, select(uv.y, 1.0f - uv.y, lamps[1].z > 0.5f));
}

inline __attribute__((always_inline)) bool are_bound_buf1(constant float4* lamps) {
    return abs(lamps[1].y - 4.0f) < 0.01f;
}

inline __attribute__((always_inline)) float3 ground_light_buf2(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place) {
    if ((!are_bound_buf1(lamps)) || (lamps[0].w < 0.5f)) {
        return float3(0.0f);
    }
    float2 uv = map_uv_buf0(lamps, place.xz);
    return light_map.sample(light_sampler, uv, level(0.0f)).xyz * (lamps[1].y * map_fade(uv));
}

inline __attribute__((always_inline)) float3 tint_of_day_buf3(constant float4* lamps) {
    return select(float3(1.0f), lamps[4].yzw, are_bound_buf1(lamps));
}

struct lit_vertex_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(1)]];
    float4 paint [[attribute(2)]];
    float4 team [[attribute(3)]];
    float4 place [[attribute(4)]];
};

vertex LitCorner vs_main(lit_vertex_in in_ [[stage_in]], constant View& view [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    float4 paint = in_.paint;
    float4 team = in_.team;
    float4 place = in_.place;
    return LitCorner{view.view_projection * float4(at, 1.0f), uv, paint, team, place};
}

inline __attribute__((always_inline)) float3 map_place(float4x4 projection, float4 shadow, float3 place) {
    float4 clip = projection * float4(place, 1.0f);
    float3 p = clip.xyz / clip.w;
    float2 uv = p.xy * 0.5f + 0.5f;
    return float3(uv.x, select(uv.y, 1.0f - uv.y, shadow.x > 0.5f), p.z * shadow.y + shadow.z);
}

inline __attribute__((always_inline)) bool is_outside(float3 p) {
    return ((((p.x <= 0.0f) || (p.x >= 1.0f)) || (p.y <= 0.0f)) || (p.y >= 1.0f)) || (p.z >= 1.0f);
}

inline __attribute__((always_inline)) float3 first_row(float4x4 m) {
    return float3(m[0].x, m[1].x, m[2].x);
}

inline __attribute__((always_inline)) float3 second_row(float4x4 m) {
    return float3(m[0].y, m[1].y, m[2].y);
}

inline __attribute__((always_inline)) float3 third_row(float4x4 m) {
    return float3(m[0].z, m[1].z, m[2].z);
}

inline __attribute__((always_inline)) float2 plane_slope(S3_Frame frame, float3 n) {
    float3 ax = 0.5f * first_row(frame.sun_projection);
    float3 up = 0.5f * second_row(frame.sun_projection);
    float3 ay = select(up, -up, frame.shadow.x > 0.5f);
    float3 az = frame.shadow.y * third_row(frame.sun_projection);
    float turned = dot(n, az);
    if (abs(turned) > 1e-8f) {
        return (-float2(dot(n, ax) / max(dot(ax, ax), 1e-12f), dot(n, ay) / max(dot(ay, ay), 1e-12f))) * dot(az, az) / turned;
    }
    return float2(0.0f);
}

inline __attribute__((always_inline)) float depth_in_metre(S3_Frame frame) {
    return length(third_row(frame.sun_projection)) * frame.shadow.y;
}

inline __attribute__((always_inline)) float uv_in_metre(S3_Frame frame) {
    return 0.5f * length(first_row(frame.sun_projection));
}

inline __attribute__((always_inline)) S4_SunPlace sun_place(S3_Frame frame, float3 place, float3 n, bool flat) {
    float back = 1.0f - clamp(dot(n, normalize(frame.sun.xyz)), 0.0f, 1.0f);
    float off = frame.quality.w;
    float3 p = map_place(frame.sun_projection, frame.shadow, place + n * off * (0.35f + back));
    bool outside = is_outside(p);
    if (((frame.quality.x < 2.0f)) || (frame.quality.y < 0.5f)) {
        return S4_SunPlace{p.xy, p.z, outside, float2(0.0f), 1.0f};
    }
    float2 dx = dfdx(p.xy);
    float2 dy = dfdy(p.xy);
    float zx = dfdx(p.z);
    float zy = dfdy(p.z);
    float det = dx.x * dy.y - dx.y * dy.x;
    float2 slope = select(float2(0.0f), float2(dy.y * zx - dx.y * zy, dx.x * zy - dy.x * zx) / det, abs(det) > 1e-10f);
    if (flat) {
        slope = plane_slope(frame, n);
    }
    float steepest = 2.0f * depth_in_metre(frame) / max(uv_in_metre(frame), 1e-6f);
    float steep = length(slope);
    if (steep > steepest) {
        slope = slope * (steepest / steep);
    }
    return S4_SunPlace{p.xy, p.z, outside, slope, max(length(dx), length(dy))};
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

inline __attribute__((always_inline)) float2 disk(int i) {
    int two = i / 2;
    float4 row = float4(0.0f);
    if (two < 4) {
        row = float4x4(float4(-0.613f, 0.617f, 0.17f, -0.04f), float4(-0.299f, 0.791f, 0.645f, 0.493f), float4(-0.651f, 0.717f, 0.421f, 0.027f), float4(-0.817f, -0.271f, -0.705f, -0.668f))[two];
    } else if (two < 8) {
        row = float4x4(float4(0.977f, -0.108f, 0.063f, -0.233f), float4(0.346f, -0.894f, -0.272f, 0.416f), float4(-0.025f, 0.919f, -0.389f, -0.144f), float4(0.733f, -0.627f, 0.282f, 0.512f))[two - 4];
    } else {
        row = float4x4(float4(-0.9f, 0.16f, 0.88f, 0.25f), float4(-0.48f, -0.86f, 0.49f, 0.86f), float4(-0.08f, -0.98f, 0.97f, -0.36f), float4(-0.96f, -0.36f, 0.41f, -0.73f))[two - 8];
    }
    return select(row.xy, row.zw, (i % 2) == 1);
}

inline __attribute__((always_inline)) float2 before_surface(texture2d<float> sun_map, float2 uv, float depth, float2 slope) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float2 sums = float2(0.0f);
    for (int i = 0, i_end1 = 4; i < i_end1; i++) {
        float2 corner = float2(float(i % 2), float(i / 2));
        float2 weight = mix(1.0f - f, f, corner);
        float2 tap = (clamp(floor(p) + corner, float2(0.0f), all_ - 1.0f) + 0.5f) / all_;
        float gap = depth + dot(slope, tap - uv) - sun_depth(sun_map, tap);
        float hidden = smoothstep(0.0f, max(2e-6f, 0.25f * dot(abs(slope), 1.0f / all_)), gap);
        sums = sums + weight.x * weight.y * hidden * float2(max(gap, 0.0f), 1.0f);
    }
    return sums;
}

inline __attribute__((always_inline)) float plane_compare(texture2d<float> sun_map, float2 uv, float depth, float2 slope) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float lit = float(0.0f);
    for (int i = 0, i_end2 = 4; i < i_end2; i++) {
        float2 corner = float2(float(i % 2), float(i / 2));
        float2 tap = (clamp(floor(p) + corner, float2(0.0f), all_ - 1.0f) + 0.5f) / all_;
        float2 weight = mix(1.0f - f, f, corner);
        lit += weight.x * weight.y * step(depth + dot(slope, tap - uv), sun_depth(sun_map, tap));
    }
    return lit;
}

inline __attribute__((always_inline)) float sun_light(S3_Frame frame, texture2d<float> sun_map, S4_SunPlace at, float2 pixel, float soft, bool flat) {
    if ((frame.quality.y < 0.5f) || at.outside) {
        return 1.0f;
    }
    if (frame.quality.x < 0.9f) {
        return step(at.depth, sun_depth(sun_map, at.uv));
    }
    if (frame.quality.x < 2.0f) {
        return sun_compare(sun_map, at.uv, at.depth);
    }
    float r = frame.quality.z;
    if (frame.quality.x < 5.0f) {
        float few = float(0.0f);
        for (int i = 0, i_end3 = 4; i < i_end3; i++) {
            float2 o = (float2(float(i % 2), float(i / 2)) - 0.5f) * r;
            few += sun_compare(sun_map, at.uv + o, at.depth + dot(at.slope, o));
        }
        return few * 0.25f;
    }
    float texel = frame.shadow.w;
    if (frame.quality.y > 1.5f) {
        bool large = flat && (at.footprint < texel);
        float search = min(r, texel * 6.0f);
        float2 found = float2(0.0f);
        for (int i = (-1), i_end4 = 16; i < i_end4; i++) {
            float2 o = float2(0.0f);
            if (i >= 0) {
                o = disk(i) * search;
            }
            if (large) {
                found = found + before_surface(sun_map, at.uv + o, at.depth + dot(at.slope, o), at.slope);
            } else {
                float2 tap = at.uv + o;
                if (flat) {
                    tap = clamp((floor(tap / texel) + 0.5f) * texel, float2(0.5f * texel), float2(1.0f - 0.5f * texel));
                }
                float gap = at.depth + dot(at.slope, tap - at.uv) - sun_depth(sun_map, tap);
                if (gap > 1e-6f) {
                    found = found + float2(gap, 1.0f);
                }
            }
        }
        if ((found.y == 0.0f) && (soft <= 0.0f)) {
            if (flat) {
                return plane_compare(sun_map, at.uv, at.depth, at.slope);
            }
            return 1.0f;
        }
        float half_shade = found.x / max(found.y, 1.0f) / max(depth_in_metre(frame), 1e-6f) * 0.05f * uv_in_metre(frame);
        r = min(clamp(half_shade, min(r, texel * select(0.5f, 1.5f, large)), r), search);
        if (((flat && (!large)) && (soft <= 0.0f)) && (r <= texel)) {
            return plane_compare(sun_map, at.uv, at.depth, at.slope);
)"
R"(        }
    }
    if (soft > 0.0f) {
        float inside = clamp(soft, 0.0f, 1.0f) * uv_in_metre(frame);
        r = sqrt(r * r + inside * inside);
    }
    float part = fract(frame.quality.x);
    if (part <= 0.25f) {
        int count = select(64, 128, frame.quality.x > 16.0f);
        float2 way = float2(1.0f, 0.0f);
        float2 turn = select(float2(0.0874257f, -0.996171f), float2(-0.7373689f, 0.6754903f), count == 128);
        float total = float(0.0f);
        for (int i = 0, i_end5 = count; i < i_end5; i++) {
            float square = 1.0f - sqrt(1.0f - (float(i * (128 / count)) + 0.5f) / 128.0f);
            float2 o = way * sqrt(square) * r;
            total += sun_compare(sun_map, at.uv + o, at.depth + dot(at.slope, o));
            way = float2(way.x * turn.x - way.y * turn.y, way.x * turn.y + way.y * turn.x);
        }
        return total / float(count);
    }
    float2 turn = float2(1.0f, 0.0f);
    if ((part <= 0.6f) && (r >= texel * 3.2f)) {
        float angle = 6.2831855f * fract(52.982918f * fract(dot(pixel, float2(0.06711056f, 0.00583715f))) + floor(frame.eye.w * 60.0f) * 0.618034f);
        turn = float2(cos(angle), sin(angle));
    }
    int count = int(frame.quality.x);
    float lit = float(0.0f);
    for (int i = 0, i_end6 = min(count, 24); i < i_end6; i++) {
        float2 p = disk(i);
        float2 o = float2(p.x * turn.x - p.y * turn.y, p.x * turn.y + p.y * turn.x) * r;
        lit += sun_compare(sun_map, at.uv + o, at.depth + dot(at.slope, o));
    }
    return lit / float(count);
}

inline __attribute__((always_inline)) float4 number(texture2d<float> light_map, int width, int i) {
    return light_map.read(uint2(int2(i % width, i / width)));
}

inline __attribute__((always_inline)) float3 axis(int i) {
    return float3(select(0.0f, 1.0f, i == 0), select(0.0f, 1.0f, i == 1), select(0.0f, 1.0f, i == 2));
}

inline __attribute__((always_inline)) bool inside_grid(float3 cell, float3 cells) {
    return (((((cell.x >= 0.0f) && (cell.y >= 0.0f)) && (cell.z >= 0.0f)) && (cell.x < cells.x)) && (cell.y < cells.y)) && (cell.z < cells.z);
}

inline __attribute__((always_inline)) int cell_number(float3 cell, float3 cells) {
    return int(cell.x + cells.x * (cell.y + cells.y * cell.z));
}

inline __attribute__((always_inline)) bool flag(float flags, int bit) {
    return ((int(flags) / bit) % 2) == 1;
}

inline __attribute__((always_inline)) float3 cube_side(float3 v) {
    float3 a = abs(v);
    if ((a.x >= a.y) && (a.x >= a.z)) {
        return float3(select(1.0f, 0.0f, v.x > 0.0f), float2(select(v.z, -v.z, v.x > 0.0f), v.y) / a.x);
    }
    if (a.y >= a.z) {
        return float3(select(3.0f, 2.0f, v.y > 0.0f), float2(v.x, select(v.z, -v.z, v.y > 0.0f)) / a.y);
    }
    return float3(select(5.0f, 4.0f, v.z > 0.0f), float2(select(-v.x, v.x, v.z > 0.0f), v.y) / a.z);
}

inline __attribute__((always_inline)) float probe_sees(float4 plane, float3 q, float distance_) {
    float square = dot(plane.yzw, plane.yzw);
    float ratio = dot(plane.yzw, q);
    if ((ratio > 0.0f) && (ratio * ratio > 0.0001f * square * distance_ * distance_)) {
        return select(0.0f, 1.0f, ratio <= 1.0f + 0.03f * sqrt(square));
    }
    return select(0.0f, 1.0f, distance_ - 0.03f <= plane.x);
}

inline __attribute__((always_inline)) float probe_shadow(texture2d<float> light_map, int width, int offset, float3 q, float distance_, bool moments) {
    float3 at = cube_side(q);
    float2 texel = (at.yz * 0.5f + 0.5f) * 4.0f - 0.5f;
    float2 f = fract(texel);
    float plain = 0.0f;
    float2 both = float2(0.0f);
    for (int i = 0, i_end7 = 4; i < i_end7; i++) {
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

inline __attribute__((always_inline)) float3 three_dots(texture2d<float> light_map, int width, int i, float4 n) {
    return float3(dot(number(light_map, width, i), n), dot(number(light_map, width, i + 1), n), dot(number(light_map, width, i + 2), n));
}

inline __attribute__((always_inline)) float3 cube_way(int side, float2 c) {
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

inline __attribute__((always_inline)) int3 cube_texel(int resolution, int side, int2 texel) {
    if ((((texel.x >= 0) && (texel.y >= 0)) && (texel.x < resolution)) && (texel.y < resolution)) {
        return int3(side, texel);
    }
    float3 at = cube_side(cube_way(side, (float2(float2(texel)) + 0.5f) * 2.0f / float(resolution) - 1.0f));
    return int3(int(at.x), clamp(int2(int2(floor((at.yz * 0.5f + 0.5f) * float(resolution)))), int2(0), int2(resolution - 1)));
}

inline __attribute__((always_inline)) int cube_place(S2_Shadow s, int3 at) {
    return s.offset + 1 + at.x * s.resolution * s.resolution + at.z * s.resolution + at.y;
}

inline __attribute__((always_inline)) float cube_lit(texture2d<float> light_map, int width, S2_Shadow s, int2 by) {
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

inline __attribute__((always_inline)) float cube_smooth(texture2d<float> light_map, int width, S2_Shadow s, int2 by, float2 f) {
    return mix(mix(cube_lit(light_map, width, s, by), cube_lit(light_map, width, s, by + int2(1, 0)), f.x), mix(cube_lit(light_map, width, s, by + int2(0, 1)), cube_lit(light_map, width, s, by + int2(1, 1)), f.x), f.y);
}

inline __attribute__((always_inline)) float spline(float x) {
    float a = abs(x);
    if (a < 1.0f) {
        return 2.0f / 3.0f - a * a + 0.5f * a * a * a;
    }
    return select(0.0f, (2.0f - a) * (2.0f - a) * (2.0f - a) / 6.0f, a < 2.0f);
}

inline __attribute__((always_inline)) float cube_shadow(texture2d<float> light_map, int width, int offset, float3 from, float3 n, float facing, int most) {
    if (offset <= 0) {
        return 1.0f;
    }
    float4 head = number(light_map, width, offset);
    int resolution = int(head.x);
    float texel = 2.0f * length(from) / float(resolution);
    float3 p = from + n * (texel * (0.5f + 1.5f * sqrt(max(1.0f - facing * facing, 0.0f))));
    float distance_ = length(p);
    float3 way = p / max(distance_, 1e-6f);
    int taps = most;
    if (head.y < 0.0f) {
        taps = min(taps, 4);
    }
    float3 at = cube_side(way);
    float2 t = (at.yz * 0.5f + 0.5f) * float(resolution) - 0.5f;
    float2 f = t - floor(t);
    int2 base = int2(int2(floor(t)));
    S2_Shadow s = S2_Shadow{offset, int(at.x), base, resolution, way, n, distance_, abs(head.y) + texel * 0.5f * (1.0f - facing)};
    if (taps <= 1) {
        return cube_smooth(light_map, width, s, int2(0), f);
    }
    float lit = 0.0f;
    if (taps < 6) {
        for (int j = 0, j_end8 = 4; j < j_end8; j++) {
            float y = select(select(1.0f, f.y, j == 3), 1.0f - f.y, j == 0);
            for (int i = 0, i_end9 = 4; i < i_end9; i++) {
                float x = select(select(1.0f, f.x, i == 3), 1.0f - f.x, i == 0);
                lit += x * y * cube_lit(light_map, width, s, int2(i - 1, j - 1));
            }
        }
        return lit / 9.0f;
    }
    float spread = 1.0f;
    float source = fract(head.x);
    if (source > 0.0f) {
        float2 before = float2(0.0f);
        for (int j = (-1), j_end10 = 3; j < j_end10; j++) {
            for (int i = (-1), i_end11 = 3; i < i_end11; i++) {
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
    for (int k = 0, k_end12 = 6; k < k_end12; k++) {
        sum = sum + float2(spline((float(k - 2) - f.x) / 1.5f), spline((float(k - 2) - f.y) / 1.5f));
    }
    for (int j = 0, j_end13 = 6; j < j_end13; j++) {
        float y = spline((float(j - 2) - f.y) / 1.5f);
        for (int i = 0, i_end14 = 6; i < i_end14; i++) {
            float x = spline((float(i - 2) - f.x) / 1.5f);
            if ((y > 0.0f) && (x > 0.0f)) {
                if (spread <= 1.0f) {
                    lit += x * y * cube_lit(light_map, width, s, int2(i - 2, j - 2));
                } else {
                    float2 q = t + (float2(float(i - 2), float(j - 2)) - f) * spread;
                    lit += x * y * cube_smooth(light_map, width, s, int2(int2(floor(q))) - base, q - floor(q));
                }
            }
        }
    }
    return lit / max(sum.x * sum.y, 1e-6f);
}

inline __attribute__((always_inline)) S2_Near near_lamp_buf0(constant float4* lamps, int i, float3 place) {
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
    return S2_Near{way, fade, sqrt(square)};
}

inline __attribute__((always_inline)) float2 map_uv_buf1(constant float4* lamps, float2 place) {
    float2 uv = (place - lamps[0].xy) * lamps[0].z;
    return float2(uv.x, select(uv.y, 1.0f - uv.y, lamps[1].z > 0.5f));
}

inline __attribute__((always_inline)) S2_GridLamp grid_lamp_buf2(constant float4* lamps, texture2d<float> light_map, int width, int at, float3 place, float3 n, bool inside, int taps) {
    S2_GridLamp lamp = S2_GridLamp{float3(0.0f), n, 0.0f, 1.0f};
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
    float emits = 1.0f;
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
)"
R"(    float seen = cube_shadow(light_map, width, int(energy.w), -delta, select(n, -n, facing < 0.0f), select(facing, max(abs(facing), 0.05f), inside), taps);
    lamp.light = energy.xyz * lamps[23].xyz * (fade * fade / (1.0f + square)) * seen * emits;
    lamp.way = way;
    lamp.facing = facing;
    return lamp;
}

inline __attribute__((always_inline)) float4 bounced_buf3(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n) {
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
    float total = 0.0f;
    float4 all_ = float4(0.0f);
    float all_total = 0.0f;
    for (int i = 0, i_end15 = 8; i < i_end15; i++) {
        if ((phone && (i == 4)) && (total >= 0.05f)) {
            break;
        }
        float3 corner = float3(float(i % 2), float((i / 2) % 2), float(i / 4));
        float weight = 0.0f;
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
        float seen = 1.0f;
        if (flag(head.w, 16)) {
            float3 to_probe = select(n, (-delta) / max(distance_, 1e-5f), distance_ > 1e-5f);
            float facing = 0.5f * dot(to_probe, n) + 0.5f;
            float3 off = delta + n * (0.24f / grid.w);
            float reach = length(off);
            float v = 1.0f;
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
        float sky = 0.0f;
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

inline __attribute__((always_inline)) S2_Lit grid_light_buf4(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float4 from_probes = bounced_buf3(lamps, light_map, place, n);
    S2_Lit lit = S2_Lit{from_probes.xyz * bounce, float3(0.0f), from_probes.w};
    float3 cell = floor((place - lamps[21].xyz) * lamps[21].w);
    if (!inside_grid(cell, lamps[22].xyz)) {
        return lit;
    }
    int width = int(lamps[22].w);
    float4 head = number(light_map, width, cell_number(cell, lamps[22].xyz));
    float power = mix(8.0f, 256.0f, (1.0f - rough) * (1.0f - rough));
    for (int i = 0, i_end16 = int(head.y); i < i_end16; i++) {
        S2_GridLamp lamp = grid_lamp_buf2(lamps, light_map, width, int(head.x) + i * 2, place, n, false, 6);
        if (lamp.facing <= 0.0f) {
            continue;
        }
        float3 between = lamp.way + eye;
        float3 half_ = between * (1.0f / sqrt(max(dot(between, between), 1e-6f)));
        lit.diffuse = lit.diffuse + lamp.light * lamp.facing;
        lit.shine = lit.shine + lamp.light * (lamp.facing * powr(max(dot(n, half_), 0.0f), power) * (power + 8.0f) * 0.04f) * lamp.shines;
    }
    return lit;
}

inline __attribute__((always_inline)) bool has_grid_buf5(constant float4* lamps) {
    return lamps[22].x > 0.0f;
}

inline __attribute__((always_inline)) float3 simple_light_buf6(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place, float3 n, float3 eye, float shine) {
    if (has_grid_buf5(lamps)) {
        S2_Lit lit = grid_light_buf4(lamps, light_map, place, n, eye, 0.5f, 1.0f);
        return lit.diffuse + lit.shine * shine;
    }
    float3 c = float3(0.0f);
    if (lamps[0].w > 0.5f) {
        float2 uv = map_uv_buf1(lamps, place.xz);
        float3 m = light_map.sample(light_sampler, uv, level(0.0f)).xyz * (lamps[1].y * map_fade(uv));
        c = m * (0.4f + 0.3f * max(n.y, 0.0f));
        if (shine > 0.6f) {
            float4 clouds = lamps[2];
            float wave = sin(place.x * 3.1f + clouds.x * 9.0f) * sin(place.z * 2.7f - clouds.y * 7.0f) + 0.6f * sin((place.x + place.z) * 4.7f - clouds.x * 13.0f);
            c = c + m * (shine * (0.25f + 0.35f * wave * wave));
        }
    }
    for (int i = 0, i_end17 = min(int(lamps[1].x), 8); i < i_end17; i++) {
        S2_Near lamp = near_lamp_buf0(lamps, i, place);
        float part = (max(dot(n, lamp.way), 0.0f) - 0.5f) * 0.6f;
        c = c + lamps[13 + i].xyz * (lamp.fade * (part + powr(max(dot(n, normalize(lamp.way + eye)), 0.0f), 40.0f) * shine));
    }
    return max(c, float3(0.0f));
}

inline __attribute__((always_inline)) float cloud_shade_buf7(constant float4* lamps, float3 place) {
    float much = lamps[3].x;
    if (much <= 0.0f) {
        return 1.0f;
    }
    float4 clouds = lamps[2];
    float2 q = place.xz * clouds.z + clouds.xy;
    float v = (sin(q.x) * sin(q.y * 1.31f) + 0.6f * sin(q.x * 2.13f + q.y * 1.71f + 1.7f) * sin(q.y * 2.37f - q.x * 0.93f)) * 0.4f + 0.5f;
    return 1.0f - smoothstep(1.0f - clouds.w, 1.25f - clouds.w, v) * much;
}

#if NEMI_HDR
inline __attribute__((always_inline)) float3 decode(float3 c) {
    {
        return from_srgb(c);
    }
}

#endif
#if !NEMI_HDR
inline __attribute__((always_inline)) float3 decode(float3 c) {
    return c * c;
}

#endif
inline __attribute__((always_inline)) float3 fogged(float3 colour, float3 fog, float density, float distance_) {
    return mix(colour, fog, 1.0f - exp((-distance_) * density));
}

#if NEMI_HDR
inline __attribute__((always_inline)) float3 encode(float3 c) {
    {
        return max(c, float3(0.0f));
    }
}

inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    {
        return max(c, float3(0.0f));
    }
}

#endif
#if !NEMI_HDR
inline __attribute__((always_inline)) float3 encode(float3 c) {
    return sqrt(c);
}

inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    if (map) {
        return clamp(c * (2.51f * c + 0.03f) / (c * (2.43f * c + 0.59f) + 0.14f), float3(0.0f), float3(1.0f));
    }
    return clamp(c, float3(0.0f), float3(1.0f));
}

#endif
inline __attribute__((always_inline)) float3 mirrored_buf0(constant float4* lamps, texture2d<float> reflection, sampler reflection_sampler, float2 pixel, float3 c, float3 place, float3 n, float3 eye, bool flat) {
    float4 sky = lamps[3];
    if (sky.y <= 0.0f) {
        return c;
    }
    float4 clouds = lamps[2];
    float2 waves = float2(sin(place.z * 3.0f + clouds.x * 11.0f), sin(place.x * 2.6f - clouds.y * 9.0f));
    float2 at = float2(1.0f - pixel.x * sky.z, pixel.y * sky.w) + select(waves * 0.006f, waves * 0.0015f + n.xz * 0.012f, flat);
    float share = select(0.08f, 0.12f, flat) + 0.45f * powr(1.0f - max(dot(n, eye), 0.0f), 3.0f);
    return mix(c, reflection.sample(reflection_sampler, at, level(0.0f)).xyz, share * sky.y);
}

inline __attribute__((always_inline)) S2_Near near_lamp_buf1(constant float4* lamps, int i, float3 place) {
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
    return S2_Near{way, fade, sqrt(square)};
}

inline __attribute__((always_inline)) float2 map_uv_buf2(constant float4* lamps, float2 place) {
    float2 uv = (place - lamps[0].xy) * lamps[0].z;
    return float2(uv.x, select(uv.y, 1.0f - uv.y, lamps[1].z > 0.5f));
}

inline __attribute__((always_inline)) S2_GridLamp grid_lamp_buf3(constant float4* lamps, texture2d<float> light_map, int width, int at, float3 place, float3 n, bool inside, int taps) {
    S2_GridLamp lamp = S2_GridLamp{float3(0.0f), n, 0.0f, 1.0f};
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
    float emits = 1.0f;
    if (energy.w > 0.0f) {
        float4 head = number(light_map, width, int(energy.w));
        if (head.z > 0.5f) {
            lamp.shines = 0.0f;
)"
R"(            emits = max(dot(number(light_map, width, int(head.w)).xyz, -way), 0.0f);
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

inline __attribute__((always_inline)) float4 bounced_buf4(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n) {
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
    float total = 0.0f;
    float4 all_ = float4(0.0f);
    float all_total = 0.0f;
    for (int i = 0, i_end18 = 8; i < i_end18; i++) {
        if ((phone && (i == 4)) && (total >= 0.05f)) {
            break;
        }
        float3 corner = float3(float(i % 2), float((i / 2) % 2), float(i / 4));
        float weight = 0.0f;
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
        float seen = 1.0f;
        if (flag(head.w, 16)) {
            float3 to_probe = select(n, (-delta) / max(distance_, 1e-5f), distance_ > 1e-5f);
            float facing = 0.5f * dot(to_probe, n) + 0.5f;
            float3 off = delta + n * (0.24f / grid.w);
            float reach = length(off);
            float v = 1.0f;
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
        float sky = 0.0f;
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

inline __attribute__((always_inline)) S2_Lit grid_light_buf5(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float4 from_probes = bounced_buf4(lamps, light_map, place, n);
    S2_Lit lit = S2_Lit{from_probes.xyz * bounce, float3(0.0f), from_probes.w};
    float3 cell = floor((place - lamps[21].xyz) * lamps[21].w);
    if (!inside_grid(cell, lamps[22].xyz)) {
        return lit;
    }
    int width = int(lamps[22].w);
    float4 head = number(light_map, width, cell_number(cell, lamps[22].xyz));
    float power = mix(8.0f, 256.0f, (1.0f - rough) * (1.0f - rough));
    for (int i = 0, i_end19 = int(head.y); i < i_end19; i++) {
        S2_GridLamp lamp = grid_lamp_buf3(lamps, light_map, width, int(head.x) + i * 2, place, n, false, 6);
        if (lamp.facing <= 0.0f) {
            continue;
        }
        float3 between = lamp.way + eye;
        float3 half_ = between * (1.0f / sqrt(max(dot(between, between), 1e-6f)));
        lit.diffuse = lit.diffuse + lamp.light * lamp.facing;
        lit.shine = lit.shine + lamp.light * (lamp.facing * powr(max(dot(n, half_), 0.0f), power) * (power + 8.0f) * 0.04f) * lamp.shines;
    }
    return lit;
}

inline __attribute__((always_inline)) bool has_grid_buf6(constant float4* lamps) {
    return lamps[22].x > 0.0f;
}

inline __attribute__((always_inline)) float3 simple_light_buf7(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place, float3 n, float3 eye, float shine) {
    if (has_grid_buf6(lamps)) {
        S2_Lit lit = grid_light_buf5(lamps, light_map, place, n, eye, 0.5f, 1.0f);
        return lit.diffuse + lit.shine * shine;
    }
    float3 c = float3(0.0f);
    if (lamps[0].w > 0.5f) {
        float2 uv = map_uv_buf2(lamps, place.xz);
        float3 m = light_map.sample(light_sampler, uv, level(0.0f)).xyz * (lamps[1].y * map_fade(uv));
        c = m * (0.4f + 0.3f * max(n.y, 0.0f));
        if (shine > 0.6f) {
            float4 clouds = lamps[2];
            float wave = sin(place.x * 3.1f + clouds.x * 9.0f) * sin(place.z * 2.7f - clouds.y * 7.0f) + 0.6f * sin((place.x + place.z) * 4.7f - clouds.x * 13.0f);
            c = c + m * (shine * (0.25f + 0.35f * wave * wave));
        }
    }
    for (int i = 0, i_end20 = min(int(lamps[1].x), 8); i < i_end20; i++) {
        S2_Near lamp = near_lamp_buf1(lamps, i, place);
        float part = (max(dot(n, lamp.way), 0.0f) - 0.5f) * 0.6f;
        c = c + lamps[13 + i].xyz * (lamp.fade * (part + powr(max(dot(n, normalize(lamp.way + eye)), 0.0f), 40.0f) * shine));
    }
    return max(c, float3(0.0f));
}

inline __attribute__((always_inline)) float cloud_shade_buf8(constant float4* lamps, float3 place) {
    float much = lamps[3].x;
    if (much <= 0.0f) {
        return 1.0f;
    }
    float4 clouds = lamps[2];
    float2 q = place.xz * clouds.z + clouds.xy;
    float v = (sin(q.x) * sin(q.y * 1.31f) + 0.6f * sin(q.x * 2.13f + q.y * 1.71f + 1.7f) * sin(q.y * 2.37f - q.x * 0.93f)) * 0.4f + 0.5f;
    return 1.0f - smoothstep(1.0f - clouds.w, 1.25f - clouds.w, v) * much;
}

fragment float4 fs_main(LitCorner corner [[stage_in]], constant View& view [[buffer(1)]], constant S3_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> picture [[texture(2)]], sampler picture_sampler [[sampler(2)]], texture2d<float> reflection [[texture(3)]], sampler reflection_sampler [[sampler(3)]]) {
    float4 t = picture.sample(picture_sampler, corner.uv);
    float a = t.w * corner.colour.w;
    float3 place = corner.place.xyz;
    S4_SunPlace at = sun_place(frame, place, float3(0.0f, 1.0f, 0.0f), false);
    if (a < view.options.x) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    float4 clouds = lamps[2];
    float3 n = normalize(float3(sin(place.z * 19.0f + clouds.x * 13.0f) * 0.03f, 1.0f, sin(place.x * 17.0f - clouds.y * 11.0f) * 0.03f));
    float3 to_eye = frame.eye.xyz - place;
    float3 eye = normalize(to_eye);
    float3 to_sun = normalize(frame.sun.xyz);
    float open = cloud_shade_buf8(lamps, place);
    if (view.options.y > 0.5f) {
        open = open * sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    float3 sun = decode(frame.sun_colour.xyz) * (frame.sun.w * open);
    float3 sky = decode(frame.sky.xyz);
    float shine = max(dot(n, normalize(to_sun + eye)), 0.0f);
    float3 c = decode(t.xyz * corner.colour.xyz) * (sky + sun * max(to_sun.y, 0.0f)) * 0.35f;
    c = c + sky * ((0.1f + 0.55f * powr(1.0f - max(dot(n, eye), 0.0f), 4.0f)) * 0.55f);
    c = c + sun * (powr(shine, 220.0f) * 2.0f + powr(shine, 40.0f) * 0.08f);
    c = c + simple_light_buf7(lamps, light_map, light_sampler, place, n, eye, 0.95f) * 0.7f;
    c = fogged(c, decode(frame.fog.xyz), frame.fog.w, length(to_eye));
    c = encode(tone(c, frame.sky.w > 0.5f));
    return float4(mirrored_buf0(lamps, reflection, reflection_sampler, corner.position.xy, c, float3(place.x, 0.0f, place.z), n, eye, true), a);
}

)");

} // namespace water

namespace caster {

inline constexpr const char* kVertex = R"(
struct Plain {
    mat4x4 view_projection;
    vec4 options;
};

struct CasterCorner {
    vec4 position;
    vec2 uv;
};

layout(std140) uniform U0 { Plain u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec2 _p2vs_location1;
smooth out vec2 _vs2fs_location0;

void main() {
    vec3 at_1 = _p2vs_location0;
    vec2 uv_1 = _p2vs_location1;
    mat4x4 _e4 = u0.view_projection;
    CasterCorner _tmp_return = CasterCorner((_e4 * vec4(at_1, 1.0)), uv_1);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    return;
}

)";

inline constexpr const char* kFragment = R"(
struct Plain {
    mat4x4 view_projection;
    vec4 options;
};

struct CasterCorner {
    vec4 position;
    vec2 uv;
};

layout(std140) uniform U0 { Plain u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;

void main() {
    CasterCorner corner_1 = CasterCorner(gl_FragCoord, _vs2fs_location0);
    vec4 _e4 = texture(tex0, vec2(corner_1.uv));
    float _e9 = u0.options.x;
    if ((_e4.w < _e9)) {
        {
            discard;
            return;
        }
    } else {
        return;
    }
}

)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Plain {
    float4x4 view_projection;
    float4 options;
};

struct S3_Frame {
    float4x4 view_projection;
    float4x4 sun_projection;
    float4x4 from_clip;
    float4 sun;
    float4 sun_colour;
    float4 sky;
    float4 ground;
    float4 fog;
    float4 eye;
    float4 shadow;
    float4 quality;
    float4 field;
    float4 field_height;
    float4 view;
    float4 screen_rays;
    float4x4 far_sun_projection;
    float4 far_sun;
};

struct S4_SunPlace {
    float2 uv;
    float depth;
    bool outside;
    float2 slope;
    float footprint;
};

struct S2_Shadow {
    int offset;
    int side;
    int2 texel;
    int resolution;
    float3 way;
    float3 n;
    float distance_;
    float bias_;
};

struct S2_GridLamp {
    float3 light;
    float3 way;
    float facing;
    float shines;
};

struct S2_Lit {
    float3 diffuse;
    float3 shine;
    float open;
};

struct S2_Near {
    float3 way;
    float fade;
    float distance_;
};

struct CasterCorner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

inline __attribute__((always_inline)) float map_fade(float2 uv) {
    float2 edge = min(uv, 1.0f - uv);
    return clamp(min(edge.x, edge.y) * 7.0f, 0.0f, 1.0f);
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
inline __attribute__((always_inline)) float3 in_team(float3 c, float4 team) {
    float much = clamp((min(c.x, c.z) - c.y) * 4.0f, 0.0f, 1.0f) * clamp(1.0f - abs(c.x - c.z) * 4.0f, 0.0f, 1.0f) * team.w;
    return mix(c, team.xyz * max(c.x, c.z), much);
}

inline __attribute__((always_inline)) float2 map_uv_buf0(constant float4* lamps, float2 place) {
    float2 uv = (place - lamps[0].xy) * lamps[0].z;
    return float2(uv.x, select(uv.y, 1.0f - uv.y, lamps[1].z > 0.5f));
}

inline __attribute__((always_inline)) bool are_bound_buf1(constant float4* lamps) {
    return abs(lamps[1].y - 4.0f) < 0.01f;
}

inline __attribute__((always_inline)) float3 ground_light_buf2(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place) {
    if ((!are_bound_buf1(lamps)) || (lamps[0].w < 0.5f)) {
        return float3(0.0f);
    }
    float2 uv = map_uv_buf0(lamps, place.xz);
    return light_map.sample(light_sampler, uv, level(0.0f)).xyz * (lamps[1].y * map_fade(uv));
}

inline __attribute__((always_inline)) float3 tint_of_day_buf3(constant float4* lamps) {
    return select(float3(1.0f), lamps[4].yzw, are_bound_buf1(lamps));
}

inline __attribute__((always_inline)) float3 map_place(float4x4 projection, float4 shadow, float3 place) {
    float4 clip = projection * float4(place, 1.0f);
    float3 p = clip.xyz / clip.w;
    float2 uv = p.xy * 0.5f + 0.5f;
    return float3(uv.x, select(uv.y, 1.0f - uv.y, shadow.x > 0.5f), p.z * shadow.y + shadow.z);
}

inline __attribute__((always_inline)) bool is_outside(float3 p) {
    return ((((p.x <= 0.0f) || (p.x >= 1.0f)) || (p.y <= 0.0f)) || (p.y >= 1.0f)) || (p.z >= 1.0f);
}

inline __attribute__((always_inline)) float3 first_row(float4x4 m) {
    return float3(m[0].x, m[1].x, m[2].x);
}

inline __attribute__((always_inline)) float3 second_row(float4x4 m) {
    return float3(m[0].y, m[1].y, m[2].y);
}

inline __attribute__((always_inline)) float3 third_row(float4x4 m) {
    return float3(m[0].z, m[1].z, m[2].z);
}

inline __attribute__((always_inline)) float2 plane_slope(S3_Frame frame, float3 n) {
    float3 ax = 0.5f * first_row(frame.sun_projection);
    float3 up = 0.5f * second_row(frame.sun_projection);
    float3 ay = select(up, -up, frame.shadow.x > 0.5f);
    float3 az = frame.shadow.y * third_row(frame.sun_projection);
    float turned = dot(n, az);
    if (abs(turned) > 1e-8f) {
        return (-float2(dot(n, ax) / max(dot(ax, ax), 1e-12f), dot(n, ay) / max(dot(ay, ay), 1e-12f))) * dot(az, az) / turned;
    }
    return float2(0.0f);
}

inline __attribute__((always_inline)) float depth_in_metre(S3_Frame frame) {
    return length(third_row(frame.sun_projection)) * frame.shadow.y;
}

inline __attribute__((always_inline)) float uv_in_metre(S3_Frame frame) {
    return 0.5f * length(first_row(frame.sun_projection));
}

inline __attribute__((always_inline)) S4_SunPlace sun_place(S3_Frame frame, float3 place, float3 n, bool flat) {
    float back = 1.0f - clamp(dot(n, normalize(frame.sun.xyz)), 0.0f, 1.0f);
    float off = frame.quality.w;
    float3 p = map_place(frame.sun_projection, frame.shadow, place + n * off * (0.35f + back));
    bool outside = is_outside(p);
    if (((frame.quality.x < 2.0f)) || (frame.quality.y < 0.5f)) {
        return S4_SunPlace{p.xy, p.z, outside, float2(0.0f), 1.0f};
    }
    float2 dx = dfdx(p.xy);
    float2 dy = dfdy(p.xy);
    float zx = dfdx(p.z);
    float zy = dfdy(p.z);
    float det = dx.x * dy.y - dx.y * dy.x;
    float2 slope = select(float2(0.0f), float2(dy.y * zx - dx.y * zy, dx.x * zy - dy.x * zx) / det, abs(det) > 1e-10f);
    if (flat) {
        slope = plane_slope(frame, n);
    }
    float steepest = 2.0f * depth_in_metre(frame) / max(uv_in_metre(frame), 1e-6f);
    float steep = length(slope);
    if (steep > steepest) {
        slope = slope * (steepest / steep);
    }
    return S4_SunPlace{p.xy, p.z, outside, slope, max(length(dx), length(dy))};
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

inline __attribute__((always_inline)) float2 disk(int i) {
    int two = i / 2;
    float4 row = float4(0.0f);
    if (two < 4) {
        row = float4x4(float4(-0.613f, 0.617f, 0.17f, -0.04f), float4(-0.299f, 0.791f, 0.645f, 0.493f), float4(-0.651f, 0.717f, 0.421f, 0.027f), float4(-0.817f, -0.271f, -0.705f, -0.668f))[two];
    } else if (two < 8) {
        row = float4x4(float4(0.977f, -0.108f, 0.063f, -0.233f), float4(0.346f, -0.894f, -0.272f, 0.416f), float4(-0.025f, 0.919f, -0.389f, -0.144f), float4(0.733f, -0.627f, 0.282f, 0.512f))[two - 4];
    } else {
        row = float4x4(float4(-0.9f, 0.16f, 0.88f, 0.25f), float4(-0.48f, -0.86f, 0.49f, 0.86f), float4(-0.08f, -0.98f, 0.97f, -0.36f), float4(-0.96f, -0.36f, 0.41f, -0.73f))[two - 8];
    }
    return select(row.xy, row.zw, (i % 2) == 1);
}

inline __attribute__((always_inline)) float2 before_surface(texture2d<float> sun_map, float2 uv, float depth, float2 slope) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float2 sums = float2(0.0f);
    for (int i = 0, i_end1 = 4; i < i_end1; i++) {
        float2 corner = float2(float(i % 2), float(i / 2));
        float2 weight = mix(1.0f - f, f, corner);
        float2 tap = (clamp(floor(p) + corner, float2(0.0f), all_ - 1.0f) + 0.5f) / all_;
        float gap = depth + dot(slope, tap - uv) - sun_depth(sun_map, tap);
        float hidden = smoothstep(0.0f, max(2e-6f, 0.25f * dot(abs(slope), 1.0f / all_)), gap);
        sums = sums + weight.x * weight.y * hidden * float2(max(gap, 0.0f), 1.0f);
    }
    return sums;
}

inline __attribute__((always_inline)) float plane_compare(texture2d<float> sun_map, float2 uv, float depth, float2 slope) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float lit = float(0.0f);
    for (int i = 0, i_end2 = 4; i < i_end2; i++) {
        float2 corner = float2(float(i % 2), float(i / 2));
        float2 tap = (clamp(floor(p) + corner, float2(0.0f), all_ - 1.0f) + 0.5f) / all_;
        float2 weight = mix(1.0f - f, f, corner);
        lit += weight.x * weight.y * step(depth + dot(slope, tap - uv), sun_depth(sun_map, tap));
    }
    return lit;
}

inline __attribute__((always_inline)) float sun_light(S3_Frame frame, texture2d<float> sun_map, S4_SunPlace at, float2 pixel, float soft, bool flat) {
    if ((frame.quality.y < 0.5f) || at.outside) {
        return 1.0f;
    }
    if (frame.quality.x < 0.9f) {
        return step(at.depth, sun_depth(sun_map, at.uv));
    }
    if (frame.quality.x < 2.0f) {
        return sun_compare(sun_map, at.uv, at.depth);
    }
    float r = frame.quality.z;
    if (frame.quality.x < 5.0f) {
        float few = float(0.0f);
        for (int i = 0, i_end3 = 4; i < i_end3; i++) {
            float2 o = (float2(float(i % 2), float(i / 2)) - 0.5f) * r;
            few += sun_compare(sun_map, at.uv + o, at.depth + dot(at.slope, o));
        }
        return few * 0.25f;
    }
    float texel = frame.shadow.w;
    if (frame.quality.y > 1.5f) {
        bool large = flat && (at.footprint < texel);
        float search = min(r, texel * 6.0f);
        float2 found = float2(0.0f);
        for (int i = (-1), i_end4 = 16; i < i_end4; i++) {
            float2 o = float2(0.0f);
            if (i >= 0) {
                o = disk(i) * search;
            }
            if (large) {
                found = found + before_surface(sun_map, at.uv + o, at.depth + dot(at.slope, o), at.slope);
            } else {
                float2 tap = at.uv + o;
                if (flat) {
                    tap = clamp((floor(tap / texel) + 0.5f) * texel, float2(0.5f * texel), float2(1.0f - 0.5f * texel));
                }
                float gap = at.depth + dot(at.slope, tap - at.uv) - sun_depth(sun_map, tap);
                if (gap > 1e-6f) {
                    found = found + float2(gap, 1.0f);
                }
            }
        }
        if ((found.y == 0.0f) && (soft <= 0.0f)) {
            if (flat) {
                return plane_compare(sun_map, at.uv, at.depth, at.slope);
            }
            return 1.0f;
        }
        float half_shade = found.x / max(found.y, 1.0f) / max(depth_in_metre(frame), 1e-6f) * 0.05f * uv_in_metre(frame);
        r = min(clamp(half_shade, min(r, texel * select(0.5f, 1.5f, large)), r), search);
        if (((flat && (!large)) && (soft <= 0.0f)) && (r <= texel)) {
            return plane_compare(sun_map, at.uv, at.depth, at.slope);
        }
    }
    if (soft > 0.0f) {
        float inside = clamp(soft, 0.0f, 1.0f) * uv_in_metre(frame);
        r = sqrt(r * r + inside * inside);
    }
    float part = fract(frame.quality.x);
    if (part <= 0.25f) {
        int count = select(64, 128, frame.quality.x > 16.0f);
        float2 way = float2(1.0f, 0.0f);
        float2 turn = select(float2(0.0874257f, -0.996171f), float2(-0.7373689f, 0.6754903f), count == 128);
        float total = float(0.0f);
        for (int i = 0, i_end5 = count; i < i_end5; i++) {
            float square = 1.0f - sqrt(1.0f - (float(i * (128 / count)) + 0.5f) / 128.0f);
)"
R"(            float2 o = way * sqrt(square) * r;
            total += sun_compare(sun_map, at.uv + o, at.depth + dot(at.slope, o));
            way = float2(way.x * turn.x - way.y * turn.y, way.x * turn.y + way.y * turn.x);
        }
        return total / float(count);
    }
    float2 turn = float2(1.0f, 0.0f);
    if ((part <= 0.6f) && (r >= texel * 3.2f)) {
        float angle = 6.2831855f * fract(52.982918f * fract(dot(pixel, float2(0.06711056f, 0.00583715f))) + floor(frame.eye.w * 60.0f) * 0.618034f);
        turn = float2(cos(angle), sin(angle));
    }
    int count = int(frame.quality.x);
    float lit = float(0.0f);
    for (int i = 0, i_end6 = min(count, 24); i < i_end6; i++) {
        float2 p = disk(i);
        float2 o = float2(p.x * turn.x - p.y * turn.y, p.x * turn.y + p.y * turn.x) * r;
        lit += sun_compare(sun_map, at.uv + o, at.depth + dot(at.slope, o));
    }
    return lit / float(count);
}

inline __attribute__((always_inline)) float4 number(texture2d<float> light_map, int width, int i) {
    return light_map.read(uint2(int2(i % width, i / width)));
}

inline __attribute__((always_inline)) float3 axis(int i) {
    return float3(select(0.0f, 1.0f, i == 0), select(0.0f, 1.0f, i == 1), select(0.0f, 1.0f, i == 2));
}

inline __attribute__((always_inline)) bool inside_grid(float3 cell, float3 cells) {
    return (((((cell.x >= 0.0f) && (cell.y >= 0.0f)) && (cell.z >= 0.0f)) && (cell.x < cells.x)) && (cell.y < cells.y)) && (cell.z < cells.z);
}

inline __attribute__((always_inline)) int cell_number(float3 cell, float3 cells) {
    return int(cell.x + cells.x * (cell.y + cells.y * cell.z));
}

inline __attribute__((always_inline)) bool flag(float flags, int bit) {
    return ((int(flags) / bit) % 2) == 1;
}

inline __attribute__((always_inline)) float3 cube_side(float3 v) {
    float3 a = abs(v);
    if ((a.x >= a.y) && (a.x >= a.z)) {
        return float3(select(1.0f, 0.0f, v.x > 0.0f), float2(select(v.z, -v.z, v.x > 0.0f), v.y) / a.x);
    }
    if (a.y >= a.z) {
        return float3(select(3.0f, 2.0f, v.y > 0.0f), float2(v.x, select(v.z, -v.z, v.y > 0.0f)) / a.y);
    }
    return float3(select(5.0f, 4.0f, v.z > 0.0f), float2(select(-v.x, v.x, v.z > 0.0f), v.y) / a.z);
}

inline __attribute__((always_inline)) float probe_sees(float4 plane, float3 q, float distance_) {
    float square = dot(plane.yzw, plane.yzw);
    float ratio = dot(plane.yzw, q);
    if ((ratio > 0.0f) && (ratio * ratio > 0.0001f * square * distance_ * distance_)) {
        return select(0.0f, 1.0f, ratio <= 1.0f + 0.03f * sqrt(square));
    }
    return select(0.0f, 1.0f, distance_ - 0.03f <= plane.x);
}

inline __attribute__((always_inline)) float probe_shadow(texture2d<float> light_map, int width, int offset, float3 q, float distance_, bool moments) {
    float3 at = cube_side(q);
    float2 texel = (at.yz * 0.5f + 0.5f) * 4.0f - 0.5f;
    float2 f = fract(texel);
    float plain = 0.0f;
    float2 both = float2(0.0f);
    for (int i = 0, i_end7 = 4; i < i_end7; i++) {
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

inline __attribute__((always_inline)) float3 three_dots(texture2d<float> light_map, int width, int i, float4 n) {
    return float3(dot(number(light_map, width, i), n), dot(number(light_map, width, i + 1), n), dot(number(light_map, width, i + 2), n));
}

inline __attribute__((always_inline)) float3 cube_way(int side, float2 c) {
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

inline __attribute__((always_inline)) int3 cube_texel(int resolution, int side, int2 texel) {
    if ((((texel.x >= 0) && (texel.y >= 0)) && (texel.x < resolution)) && (texel.y < resolution)) {
        return int3(side, texel);
    }
    float3 at = cube_side(cube_way(side, (float2(float2(texel)) + 0.5f) * 2.0f / float(resolution) - 1.0f));
    return int3(int(at.x), clamp(int2(int2(floor((at.yz * 0.5f + 0.5f) * float(resolution)))), int2(0), int2(resolution - 1)));
}

inline __attribute__((always_inline)) int cube_place(S2_Shadow s, int3 at) {
    return s.offset + 1 + at.x * s.resolution * s.resolution + at.z * s.resolution + at.y;
}

inline __attribute__((always_inline)) float cube_lit(texture2d<float> light_map, int width, S2_Shadow s, int2 by) {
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

inline __attribute__((always_inline)) float cube_smooth(texture2d<float> light_map, int width, S2_Shadow s, int2 by, float2 f) {
    return mix(mix(cube_lit(light_map, width, s, by), cube_lit(light_map, width, s, by + int2(1, 0)), f.x), mix(cube_lit(light_map, width, s, by + int2(0, 1)), cube_lit(light_map, width, s, by + int2(1, 1)), f.x), f.y);
}

inline __attribute__((always_inline)) float spline(float x) {
    float a = abs(x);
    if (a < 1.0f) {
        return 2.0f / 3.0f - a * a + 0.5f * a * a * a;
    }
    return select(0.0f, (2.0f - a) * (2.0f - a) * (2.0f - a) / 6.0f, a < 2.0f);
}

inline __attribute__((always_inline)) float cube_shadow(texture2d<float> light_map, int width, int offset, float3 from, float3 n, float facing, int most) {
    if (offset <= 0) {
        return 1.0f;
    }
    float4 head = number(light_map, width, offset);
    int resolution = int(head.x);
    float texel = 2.0f * length(from) / float(resolution);
    float3 p = from + n * (texel * (0.5f + 1.5f * sqrt(max(1.0f - facing * facing, 0.0f))));
    float distance_ = length(p);
    float3 way = p / max(distance_, 1e-6f);
    int taps = most;
    if (head.y < 0.0f) {
        taps = min(taps, 4);
    }
    float3 at = cube_side(way);
    float2 t = (at.yz * 0.5f + 0.5f) * float(resolution) - 0.5f;
    float2 f = t - floor(t);
    int2 base = int2(int2(floor(t)));
    S2_Shadow s = S2_Shadow{offset, int(at.x), base, resolution, way, n, distance_, abs(head.y) + texel * 0.5f * (1.0f - facing)};
    if (taps <= 1) {
        return cube_smooth(light_map, width, s, int2(0), f);
    }
    float lit = 0.0f;
    if (taps < 6) {
        for (int j = 0, j_end8 = 4; j < j_end8; j++) {
            float y = select(select(1.0f, f.y, j == 3), 1.0f - f.y, j == 0);
            for (int i = 0, i_end9 = 4; i < i_end9; i++) {
                float x = select(select(1.0f, f.x, i == 3), 1.0f - f.x, i == 0);
                lit += x * y * cube_lit(light_map, width, s, int2(i - 1, j - 1));
            }
        }
        return lit / 9.0f;
    }
    float spread = 1.0f;
    float source = fract(head.x);
    if (source > 0.0f) {
        float2 before = float2(0.0f);
        for (int j = (-1), j_end10 = 3; j < j_end10; j++) {
            for (int i = (-1), i_end11 = 3; i < i_end11; i++) {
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
    for (int k = 0, k_end12 = 6; k < k_end12; k++) {
        sum = sum + float2(spline((float(k - 2) - f.x) / 1.5f), spline((float(k - 2) - f.y) / 1.5f));
    }
    for (int j = 0, j_end13 = 6; j < j_end13; j++) {
        float y = spline((float(j - 2) - f.y) / 1.5f);
        for (int i = 0, i_end14 = 6; i < i_end14; i++) {
            float x = spline((float(i - 2) - f.x) / 1.5f);
            if ((y > 0.0f) && (x > 0.0f)) {
                if (spread <= 1.0f) {
                    lit += x * y * cube_lit(light_map, width, s, int2(i - 2, j - 2));
                } else {
                    float2 q = t + (float2(float(i - 2), float(j - 2)) - f) * spread;
                    lit += x * y * cube_smooth(light_map, width, s, int2(int2(floor(q))) - base, q - floor(q));
                }
            }
        }
    }
    return lit / max(sum.x * sum.y, 1e-6f);
}

inline __attribute__((always_inline)) S2_Near near_lamp_buf0(constant float4* lamps, int i, float3 place) {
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
    return S2_Near{way, fade, sqrt(square)};
}

inline __attribute__((always_inline)) float2 map_uv_buf1(constant float4* lamps, float2 place) {
    float2 uv = (place - lamps[0].xy) * lamps[0].z;
    return float2(uv.x, select(uv.y, 1.0f - uv.y, lamps[1].z > 0.5f));
}

inline __attribute__((always_inline)) S2_GridLamp grid_lamp_buf2(constant float4* lamps, texture2d<float> light_map, int width, int at, float3 place, float3 n, bool inside, int taps) {
    S2_GridLamp lamp = S2_GridLamp{float3(0.0f), n, 0.0f, 1.0f};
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
    float emits = 1.0f;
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

inline __attribute__((always_inline)) float4 bounced_buf3(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n) {
    int width = int(lamps[22].w);
    if ((lamps[23].w < 0.5f) || (number(light_map, width, 0).z <= 0.0f)) {
        return float4(0.0f, 0.0f, 0.0f, 1.0f);
    }
    float4 grid = lamps[21];
    float3 cells = lamps[22].xyz;
)"
R"(    float3 at = (place - grid.xyz) * grid.w - 0.5f;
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
    float total = 0.0f;
    float4 all_ = float4(0.0f);
    float all_total = 0.0f;
    for (int i = 0, i_end15 = 8; i < i_end15; i++) {
        if ((phone && (i == 4)) && (total >= 0.05f)) {
            break;
        }
        float3 corner = float3(float(i % 2), float((i / 2) % 2), float(i / 4));
        float weight = 0.0f;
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
        float seen = 1.0f;
        if (flag(head.w, 16)) {
            float3 to_probe = select(n, (-delta) / max(distance_, 1e-5f), distance_ > 1e-5f);
            float facing = 0.5f * dot(to_probe, n) + 0.5f;
            float3 off = delta + n * (0.24f / grid.w);
            float reach = length(off);
            float v = 1.0f;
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
        float sky = 0.0f;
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

inline __attribute__((always_inline)) S2_Lit grid_light_buf4(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float4 from_probes = bounced_buf3(lamps, light_map, place, n);
    S2_Lit lit = S2_Lit{from_probes.xyz * bounce, float3(0.0f), from_probes.w};
    float3 cell = floor((place - lamps[21].xyz) * lamps[21].w);
    if (!inside_grid(cell, lamps[22].xyz)) {
        return lit;
    }
    int width = int(lamps[22].w);
    float4 head = number(light_map, width, cell_number(cell, lamps[22].xyz));
    float power = mix(8.0f, 256.0f, (1.0f - rough) * (1.0f - rough));
    for (int i = 0, i_end16 = int(head.y); i < i_end16; i++) {
        S2_GridLamp lamp = grid_lamp_buf2(lamps, light_map, width, int(head.x) + i * 2, place, n, false, 6);
        if (lamp.facing <= 0.0f) {
            continue;
        }
        float3 between = lamp.way + eye;
        float3 half_ = between * (1.0f / sqrt(max(dot(between, between), 1e-6f)));
        lit.diffuse = lit.diffuse + lamp.light * lamp.facing;
        lit.shine = lit.shine + lamp.light * (lamp.facing * powr(max(dot(n, half_), 0.0f), power) * (power + 8.0f) * 0.04f) * lamp.shines;
    }
    return lit;
}

inline __attribute__((always_inline)) bool has_grid_buf5(constant float4* lamps) {
    return lamps[22].x > 0.0f;
}

inline __attribute__((always_inline)) float3 simple_light_buf6(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place, float3 n, float3 eye, float shine) {
    if (has_grid_buf5(lamps)) {
        S2_Lit lit = grid_light_buf4(lamps, light_map, place, n, eye, 0.5f, 1.0f);
        return lit.diffuse + lit.shine * shine;
    }
    float3 c = float3(0.0f);
    if (lamps[0].w > 0.5f) {
        float2 uv = map_uv_buf1(lamps, place.xz);
        float3 m = light_map.sample(light_sampler, uv, level(0.0f)).xyz * (lamps[1].y * map_fade(uv));
        c = m * (0.4f + 0.3f * max(n.y, 0.0f));
        if (shine > 0.6f) {
            float4 clouds = lamps[2];
            float wave = sin(place.x * 3.1f + clouds.x * 9.0f) * sin(place.z * 2.7f - clouds.y * 7.0f) + 0.6f * sin((place.x + place.z) * 4.7f - clouds.x * 13.0f);
            c = c + m * (shine * (0.25f + 0.35f * wave * wave));
        }
    }
    for (int i = 0, i_end17 = min(int(lamps[1].x), 8); i < i_end17; i++) {
        S2_Near lamp = near_lamp_buf0(lamps, i, place);
        float part = (max(dot(n, lamp.way), 0.0f) - 0.5f) * 0.6f;
        c = c + lamps[13 + i].xyz * (lamp.fade * (part + powr(max(dot(n, normalize(lamp.way + eye)), 0.0f), 40.0f) * shine));
    }
    return max(c, float3(0.0f));
}

inline __attribute__((always_inline)) float cloud_shade_buf7(constant float4* lamps, float3 place) {
    float much = lamps[3].x;
    if (much <= 0.0f) {
        return 1.0f;
    }
    float4 clouds = lamps[2];
    float2 q = place.xz * clouds.z + clouds.xy;
    float v = (sin(q.x) * sin(q.y * 1.31f) + 0.6f * sin(q.x * 2.13f + q.y * 1.71f + 1.7f) * sin(q.y * 2.37f - q.x * 0.93f)) * 0.4f + 0.5f;
    return 1.0f - smoothstep(1.0f - clouds.w, 1.25f - clouds.w, v) * much;
}

#if NEMI_HDR
inline __attribute__((always_inline)) float3 decode(float3 c) {
    {
        return from_srgb(c);
    }
}

#endif
#if !NEMI_HDR
inline __attribute__((always_inline)) float3 decode(float3 c) {
    return c * c;
}

#endif
inline __attribute__((always_inline)) float3 fogged(float3 colour, float3 fog, float density, float distance_) {
    return mix(colour, fog, 1.0f - exp((-distance_) * density));
}

#if NEMI_HDR
inline __attribute__((always_inline)) float3 encode(float3 c) {
    {
        return max(c, float3(0.0f));
    }
}

inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    {
        return max(c, float3(0.0f));
    }
}

#endif
#if !NEMI_HDR
inline __attribute__((always_inline)) float3 encode(float3 c) {
    return sqrt(c);
}

inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    if (map) {
        return clamp(c * (2.51f * c + 0.03f) / (c * (2.43f * c + 0.59f) + 0.14f), float3(0.0f), float3(1.0f));
    }
    return clamp(c, float3(0.0f), float3(1.0f));
}

#endif
inline __attribute__((always_inline)) float3 mirrored_buf0(constant float4* lamps, texture2d<float> reflection, sampler reflection_sampler, float2 pixel, float3 c, float3 place, float3 n, float3 eye, bool flat) {
    float4 sky = lamps[3];
    if (sky.y <= 0.0f) {
        return c;
    }
    float4 clouds = lamps[2];
    float2 waves = float2(sin(place.z * 3.0f + clouds.x * 11.0f), sin(place.x * 2.6f - clouds.y * 9.0f));
    float2 at = float2(1.0f - pixel.x * sky.z, pixel.y * sky.w) + select(waves * 0.006f, waves * 0.0015f + n.xz * 0.012f, flat);
    float share = select(0.08f, 0.12f, flat) + 0.45f * powr(1.0f - max(dot(n, eye), 0.0f), 3.0f);
    return mix(c, reflection.sample(reflection_sampler, at, level(0.0f)).xyz, share * sky.y);
}

inline __attribute__((always_inline)) S2_Near near_lamp_buf1(constant float4* lamps, int i, float3 place) {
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
    return S2_Near{way, fade, sqrt(square)};
}

inline __attribute__((always_inline)) float2 map_uv_buf2(constant float4* lamps, float2 place) {
    float2 uv = (place - lamps[0].xy) * lamps[0].z;
    return float2(uv.x, select(uv.y, 1.0f - uv.y, lamps[1].z > 0.5f));
}

inline __attribute__((always_inline)) S2_GridLamp grid_lamp_buf3(constant float4* lamps, texture2d<float> light_map, int width, int at, float3 place, float3 n, bool inside, int taps) {
    S2_GridLamp lamp = S2_GridLamp{float3(0.0f), n, 0.0f, 1.0f};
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
    float emits = 1.0f;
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

inline __attribute__((always_inline)) float4 bounced_buf4(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n) {
    int width = int(lamps[22].w);
    if ((lamps[23].w < 0.5f) || (number(light_map, width, 0).z <= 0.0f)) {
)"
R"(        return float4(0.0f, 0.0f, 0.0f, 1.0f);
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
    float total = 0.0f;
    float4 all_ = float4(0.0f);
    float all_total = 0.0f;
    for (int i = 0, i_end18 = 8; i < i_end18; i++) {
        if ((phone && (i == 4)) && (total >= 0.05f)) {
            break;
        }
        float3 corner = float3(float(i % 2), float((i / 2) % 2), float(i / 4));
        float weight = 0.0f;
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
        float seen = 1.0f;
        if (flag(head.w, 16)) {
            float3 to_probe = select(n, (-delta) / max(distance_, 1e-5f), distance_ > 1e-5f);
            float facing = 0.5f * dot(to_probe, n) + 0.5f;
            float3 off = delta + n * (0.24f / grid.w);
            float reach = length(off);
            float v = 1.0f;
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
        float sky = 0.0f;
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

inline __attribute__((always_inline)) S2_Lit grid_light_buf5(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float4 from_probes = bounced_buf4(lamps, light_map, place, n);
    S2_Lit lit = S2_Lit{from_probes.xyz * bounce, float3(0.0f), from_probes.w};
    float3 cell = floor((place - lamps[21].xyz) * lamps[21].w);
    if (!inside_grid(cell, lamps[22].xyz)) {
        return lit;
    }
    int width = int(lamps[22].w);
    float4 head = number(light_map, width, cell_number(cell, lamps[22].xyz));
    float power = mix(8.0f, 256.0f, (1.0f - rough) * (1.0f - rough));
    for (int i = 0, i_end19 = int(head.y); i < i_end19; i++) {
        S2_GridLamp lamp = grid_lamp_buf3(lamps, light_map, width, int(head.x) + i * 2, place, n, false, 6);
        if (lamp.facing <= 0.0f) {
            continue;
        }
        float3 between = lamp.way + eye;
        float3 half_ = between * (1.0f / sqrt(max(dot(between, between), 1e-6f)));
        lit.diffuse = lit.diffuse + lamp.light * lamp.facing;
        lit.shine = lit.shine + lamp.light * (lamp.facing * powr(max(dot(n, half_), 0.0f), power) * (power + 8.0f) * 0.04f) * lamp.shines;
    }
    return lit;
}

inline __attribute__((always_inline)) bool has_grid_buf6(constant float4* lamps) {
    return lamps[22].x > 0.0f;
}

inline __attribute__((always_inline)) float3 simple_light_buf7(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place, float3 n, float3 eye, float shine) {
    if (has_grid_buf6(lamps)) {
        S2_Lit lit = grid_light_buf5(lamps, light_map, place, n, eye, 0.5f, 1.0f);
        return lit.diffuse + lit.shine * shine;
    }
    float3 c = float3(0.0f);
    if (lamps[0].w > 0.5f) {
        float2 uv = map_uv_buf2(lamps, place.xz);
        float3 m = light_map.sample(light_sampler, uv, level(0.0f)).xyz * (lamps[1].y * map_fade(uv));
        c = m * (0.4f + 0.3f * max(n.y, 0.0f));
        if (shine > 0.6f) {
            float4 clouds = lamps[2];
            float wave = sin(place.x * 3.1f + clouds.x * 9.0f) * sin(place.z * 2.7f - clouds.y * 7.0f) + 0.6f * sin((place.x + place.z) * 4.7f - clouds.x * 13.0f);
            c = c + m * (shine * (0.25f + 0.35f * wave * wave));
        }
    }
    for (int i = 0, i_end20 = min(int(lamps[1].x), 8); i < i_end20; i++) {
        S2_Near lamp = near_lamp_buf1(lamps, i, place);
        float part = (max(dot(n, lamp.way), 0.0f) - 0.5f) * 0.6f;
        c = c + lamps[13 + i].xyz * (lamp.fade * (part + powr(max(dot(n, normalize(lamp.way + eye)), 0.0f), 40.0f) * shine));
    }
    return max(c, float3(0.0f));
}

inline __attribute__((always_inline)) float cloud_shade_buf8(constant float4* lamps, float3 place) {
    float much = lamps[3].x;
    if (much <= 0.0f) {
        return 1.0f;
    }
    float4 clouds = lamps[2];
    float2 q = place.xz * clouds.z + clouds.xy;
    float v = (sin(q.x) * sin(q.y * 1.31f) + 0.6f * sin(q.x * 2.13f + q.y * 1.71f + 1.7f) * sin(q.y * 2.37f - q.x * 0.93f)) * 0.4f + 0.5f;
    return 1.0f - smoothstep(1.0f - clouds.w, 1.25f - clouds.w, v) * much;
}

struct caster_vertex_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(1)]];
};

vertex CasterCorner vs_main(caster_vertex_in in_ [[stage_in]], constant Plain& view [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    return CasterCorner{view.view_projection * float4(at, 1.0f), uv};
}

fragment void fs_main(CasterCorner corner [[stage_in]], constant Plain& view [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    if (picture.sample(picture_sampler, corner.uv).w < view.options.x) {
        {
            discard_fragment();
            return;
        }
    }
}

)");

} // namespace caster

} // namespace nemi::render::sprite_draw
