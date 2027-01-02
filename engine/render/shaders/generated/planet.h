// Made by tools/fledge/shaders.py from planet.fdg. Do not edit.
#pragma once
#include "engine/render/shaders/Program.h"

namespace nemi::render::planet {

inline constexpr const char* kGlsl[] = {
R"(struct S2_Look {
    vec4 cover;
    vec4 explored;
    vec4 edge;
    vec4 pattern;
    vec4 grade;
    vec4 tint;
    vec4 second;
};

)",
R"(struct Planet {
    mat4x4 model;
    vec4 change;
    vec4 body;
    vec4 mode;
    vec4 metres;
    mat4x4 tints;
    vec4 cliff;
    vec4 cliff_tint;
    vec4 water;
    vec4 fog;
    vec4 fog_colour;
    vec4 air;
    vec4 sun;
    vec4 baked_place;
    vec4 baked;
    vec4 detail;
    vec4 rock;
    vec4 swell;
    vec4 swell_size;
    S2_Look look;
};

)",
R"(struct S5_Frame {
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

)",
R"(struct Corner {
    vec4 position;
    vec3 n;
    vec3 place;
    vec4 colour;
    vec2 uv;
    vec4 materials;
    vec2 detail_uv;
    float over_sea;
};

)",
R"(layout(std140) uniform U0 { Planet u0; };

)",
R"(layout(std140) uniform U1 { S5_Frame u1; };

)",
R"(layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec3 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
layout(location = 3) in vec3 _p2vs_location3;
layout(location = 4) in vec2 _p2vs_location4;
layout(location = 5) in vec4 _p2vs_location5;
smooth out vec3 _vs2fs_location0;
smooth out vec3 _vs2fs_location1;
smooth out vec4 _vs2fs_location2;
smooth out vec2 _vs2fs_location3;
smooth out vec4 _vs2fs_location4;
smooth out vec2 _vs2fs_location5;
smooth out float _vs2fs_location6;

)",
R"(float swell_height(vec3 up_1, vec4 swell_1, float high_1) {
    if ((high_1 == 0.0)) {
        return 0.0;
    }
    return (high_1 * sin((6.2831855 * (swell_1.w + dot(swell_1.xyz, up_1)))));
}

)",
R"(Corner corner_of(vec3 place_1, vec3 n_1, vec4 paint_1, vec3 coarse_1, vec2 uv_1, vec4 materials_1, vec2 detail_uv_1, Planet planet_1, S5_Frame frame_1) {
    vec3 p_1 = vec3(0.0);
    vec3 way_1 = vec3(0.0);
    float over_1 = 0.0;
    p_1 = (planet_1.model * vec4(place_1, 1.0)).xyz;
    vec3 _e17 = p_1;
    float far_1 = clamp(((length((frame_1.eye.xyz - _e17)) - planet_1.change.x) / max((planet_1.change.y - planet_1.change.x), 0.001)), 0.0, 1.0);
    vec3 _e34 = p_1;
    p_1 = mix(_e34, (planet_1.model * vec4(coarse_1, 1.0)).xyz, far_1);
    way_1 = (planet_1.model * vec4(n_1, 0.0)).xyz;
    vec3 _e47 = p_1;
    over_1 = (length((_e47 - planet_1.body.xyz)) - planet_1.change.z);
    if ((planet_1.change.w > 0.5)) {
        vec3 _e60 = p_1;
        way_1 = normalize((_e60 - planet_1.body.xyz));
        vec3 _e65 = way_1;
        float _e69 = swell_height(_e65, planet_1.swell, planet_1.swell_size.x);
        float _e70 = over_1;
        over_1 = (_e70 - _e69);
        vec3 _e74 = way_1;
        p_1 = (planet_1.body.xyz + (_e74 * (planet_1.change.z + _e69)));
    }
    vec3 _e81 = p_1;
    vec3 _e85 = way_1;
    vec3 _e86 = p_1;
    float _e87 = over_1;
    return Corner((frame_1.view_projection * vec4(_e81, 1.0)), _e85, _e86, paint_1, uv_1, materials_1, detail_uv_1, _e87);
}

)",
R"(void main() {
    vec3 place_1 = _p2vs_location0;
    vec3 n_1 = _p2vs_location1;
    vec4 paint_1 = _p2vs_location2;
    vec3 coarse_1 = _p2vs_location3;
    vec2 uv_1 = _p2vs_location4;
    vec4 materials_1 = _p2vs_location5;
    Planet _e9 = u0;
    S5_Frame _e11 = u1;
    Corner _e12 = corner_of(place_1, n_1, paint_1, coarse_1, uv_1, materials_1, vec2(0.0), _e9, _e11);
    gl_Position = _e12.position;
    _vs2fs_location0 = _e12.n;
    _vs2fs_location1 = _e12.place;
    _vs2fs_location2 = _e12.colour;
    _vs2fs_location3 = _e12.uv;
    _vs2fs_location4 = _e12.materials;
    _vs2fs_location5 = _e12.detail_uv;
    _vs2fs_location6 = _e12.over_sea;
    return;
}

)",
R"(struct S6_SunPlace {
    vec2 uv;
    float depth;
    bool outside;
    vec2 slope;
    float footprint;
};

)",
R"(#if !defined(NEMI_NO_LIGHT_GRID)
struct S3_Shadow {
    int offset;
    int side;
    ivec2 texel;
    int resolution;
    vec3 way;
    vec3 n;
    float distance_;
    float bias;
};

)",
R"(struct S3_GridLamp {
    vec3 light;
    vec3 way;
    float facing;
    float shines;
};

)",
R"(#endif
struct S3_Lit {
    vec3 diffuse;
    vec3 shine;
    float open;
};

)",
R"(struct S3_Near {
    vec3 way;
    float fade;
    float distance_;
};

)",
R"(struct Lit {
    vec4 colour;
    vec3 n;
    vec4 around;
};

)",
R"(layout(std140) uniform U2 { vec4 u2[83]; };

)",
R"(#if defined(NEMI_HW_SHADOW)
uniform highp sampler2DShadow tex0;

)",
R"(#endif
#if !defined(NEMI_HW_SHADOW)
uniform highp sampler2D tex0;

)",
R"(#endif
uniform highp sampler2D tex1;

)",
R"(uniform highp sampler2D tex2;

)",
R"(uniform highp sampler2D tex4;

)",
R"(uniform highp sampler2D tex9;

)",
R"(smooth in vec3 _vs2fs_location0;
smooth in vec3 _vs2fs_location1;
smooth in vec4 _vs2fs_location2;
smooth in vec2 _vs2fs_location3;
smooth in vec4 _vs2fs_location4;
smooth in vec2 _vs2fs_location5;
smooth in float _vs2fs_location6;
layout(location = 0) out vec4 _fs2p_location0;

)",
R"(vec3 swell_normal(vec3 n_1, vec3 up_1, vec4 swell_1, float high_1, float radius_1) {
    if ((high_1 == 0.0)) {
        return n_1;
    }
    float along_1 = dot(swell_1.xyz, up_1);
    float steep_1 = ((6.2831855 * high_1) * cos((6.2831855 * (swell_1.w + along_1))));
    return normalize((n_1 - ((swell_1.xyz - (up_1 * along_1)) * (steep_1 / max(radius_1, 0.001)))));
}

)",
R"(vec3 shares(vec3 up_1) {
    vec3 w_1 = (((up_1 * up_1) * up_1) * up_1);
    return (w_1 / vec3(((w_1.x + w_1.y) + w_1.z)));
}

)",
R"(vec2 wave(vec2 p_1, float seconds_1, float bend_var_1, vec2 way_1, float often_1, float high_1) {
    return (way_1 * ((often_1 * high_1) * cos((((dot(p_1, way_1) * often_1) + ((seconds_1 * sqrt(often_1)) * 1.3)) + bend_var_1))));
}

)",
R"(float random_slope(vec2 p_1) {
    return fract((sin(dot(p_1, vec2(127.1, 311.7))) * 43758.5));
}

)",
R"(vec2 noise_slope(vec2 p_1, float seconds_1, bool bent_1) {
    vec2 q_1 = vec2(0.0);
    q_1 = ((p_1 * 0.9) + vec2((seconds_1 * 0.11), (-(seconds_1) * 0.07)));
    if (bent_1) {
        vec2 _e13 = q_1;
        q_1 = (_e13 + (vec2(sin(((p_1.y * 0.37) + (p_1.x * 0.17))), cos(((p_1.x * 0.43) - (p_1.y * 0.23)))) * 1.7));
    }
    vec2 _e34 = q_1;
    vec2 i_1 = floor(_e34);
    vec2 _e36 = q_1;
    vec2 f_1 = fract(_e36);
    vec2 s_1 = ((f_1 * f_1) * (vec2(3.0) - (2.0 * f_1)));
    float _e45 = random_slope(i_1);
    float _e50 = random_slope((i_1 + vec2(1.0, 0.0)));
    float _e55 = random_slope((i_1 + vec2(0.0, 1.0)));
    float _e60 = random_slope((i_1 + vec2(1.0, 1.0)));
    return (((vec2(mix((_e50 - _e45), (_e60 - _e55), s_1.y), mix((_e55 - _e45), (_e60 - _e50), s_1.x)) * 6.0) * f_1) * (vec2(1.0) - f_1));
}

)",
R"(vec2 slope(vec2 p_1, float seconds_1, bool bent_1) {
    vec2 sum_1 = vec2(0.0);
    float by_1 = (bent_1 ? ((0.65 * sin(((p_1.x * 0.37) + sin((p_1.y * 0.29))))) + (0.4 * sin(((p_1.y * 0.53) - (p_1.x * 0.19))))) : 0.0);
    vec2 _e32 = wave(p_1, seconds_1, by_1, vec2(0.951, 0.309), 0.61, 0.06);
    sum_1 = _e32;
    vec2 _e34 = sum_1;
    vec2 _e40 = wave(p_1, seconds_1, by_1, vec2(-0.454, 0.891), 0.97, 0.045);
    sum_1 = (_e34 + _e40);
    vec2 _e42 = sum_1;
    vec2 _e48 = wave(p_1, seconds_1, by_1, vec2(0.588, -0.809), 1.63, 0.036);
    sum_1 = (_e42 + _e48);
    vec2 _e50 = sum_1;
    vec2 _e56 = wave(p_1, seconds_1, by_1, vec2(-0.978, -0.208), 2.71, 0.026);
    sum_1 = (_e50 + _e56);
    vec2 _e58 = sum_1;
    vec2 _e64 = wave(p_1, seconds_1, by_1, vec2(0.139, 0.99), 4.37, 0.018);
    sum_1 = (_e58 + _e64);
    vec2 _e66 = sum_1;
    vec2 _e72 = wave(p_1, seconds_1, by_1, vec2(0.743, 0.669), 6.91, 0.012);
    sum_1 = (_e66 + _e72);
    vec2 _e74 = sum_1;
    vec2 _e75 = noise_slope(p_1, seconds_1, bent_1);
    return (_e74 + (_e75 * 0.09));
}

)",
R"(vec3 first_row(mat4x4 m_1) {
    return vec3(m_1[0].x, m_1[1].x, m_1[2].x);
}

)",
R"(vec3 third_row(mat4x4 m_1) {
    return vec3(m_1[0].z, m_1[1].z, m_1[2].z);
}

)",
R"(vec2 plane_slope(S5_Frame frame_1, vec3 n_1) {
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

)",
R"(float depth_in_metre(S5_Frame frame_1) {
    vec3 _e2 = third_row(frame_1.sun_projection);
    return (length(_e2) * frame_1.shadow.y);
}

)",
R"(float uv_in_metre(S5_Frame frame_1) {
    vec3 _e2 = first_row(frame_1.sun_projection);
    return (0.5 * length(_e2));
}

)",
R"(S6_SunPlace sun_place(S5_Frame frame_1, vec3 place_1, vec3 n_1, bool flat_1) {
    float off_1 = 0.0;
    vec2 slope_var_1 = vec2(0.0);
    float back_1 = (1.0 - clamp(dot(n_1, normalize(frame_1.sun.xyz)), 0.0, 1.0));
    off_1 = frame_1.quality.w;
#if defined(SKINNED) || defined(BAKED)
    {
        if ((frame_1.quality.y < 1.5)) {
            float _e21 = off_1;
            off_1 = (_e21 * clamp(((frame_1.quality.z / max(frame_1.shadow.w, 1e-7)) * 0.15), 1.0, 4.0));
        }
    }
#endif
    mat4x4 projection_1 = frame_1.sun_projection;
    vec4 shadow_1 = frame_1.shadow;
    float _e37 = off_1;
    vec3 place_2 = (place_1 + ((n_1 * _e37) * (0.35 + back_1)));
    vec4 clip_1 = (projection_1 * vec4(place_2, 1.0));
    vec3 p_1 = (clip_1.xyz / vec3(clip_1.w));
    vec2 uv_1 = ((p_1.xy * 0.5) + vec2(0.5));
    vec3 p_2 = vec3(uv_1.x, ((shadow_1.x > 0.5) ? (1.0 - uv_1.y) : uv_1.y), ((p_1.z * shadow_1.y) + shadow_1.z));
    bool outside_1 = (((((p_2.x <= 0.0) || (p_2.x >= 1.0)) || (p_2.y <= 0.0)) || (p_2.y >= 1.0)) || (p_2.z >= 1.0));
    S6_SunPlace simple_1 = S6_SunPlace(p_2.xy, p_2.z, outside_1, vec2(0.0), 1.0);
#if defined(NEMI_MOBILE_SINGLE_COMPARE)
    {
        return simple_1;
    }
#endif
    if (((frame_1.quality.x < 2.0) || (frame_1.quality.y < 0.5))) {
        return simple_1;
    }
    vec2 dx_1 = dFdx(p_2.xy);
    vec2 dy_1 = dFdy(p_2.xy);
    float zx_1 = dFdx(p_2.z);
    float zy_1 = dFdy(p_2.z);
    float det_1 = ((dx_1.x * dy_1.y) - (dx_1.y * dy_1.x));
    slope_var_1 = ((abs(det_1) > 1e-10) ? (vec2(((dy_1.y * zx_1) - (dx_1.y * zy_1)), ((dx_1.x * zy_1) - (dy_1.x * zx_1))) / vec2(det_1)) : vec2(0.0));
#if defined(SKINNED) || defined(BAKED)
    {
        if ((frame_1.quality.y < 1.5)) {
            slope_var_1 = vec2(0.0);
        }
    }
#endif
    if (flat_1) {
        vec2 _e148 = plane_slope(frame_1, n_1);
        slope_var_1 = _e148;
    }
    float _e149 = depth_in_metre(frame_1);
    float _e152 = uv_in_metre(frame_1);
    float steepest_1 = ((2.0 * _e149) / max(_e152, 1e-6));
    vec2 _e156 = slope_var_1;
    float steep_1 = length(_e156);
    if ((steep_1 > steepest_1)) {
        vec2 _e159 = slope_var_1;
        slope_var_1 = (_e159 * (steepest_1 / steep_1));
    }
    vec2 _e164 = slope_var_1;
    return S6_SunPlace(p_2.xy, p_2.z, outside_1, _e164, max(length(dx_1), length(dy_1)));
}

)",
R"(float patches(vec2 p_1, float seconds_1) {
    vec2 m_1 = ((p_1 * 0.021) + vec2((seconds_1 * 0.004), 0.0));
    return (0.5 + ((0.5 * sin(((m_1.x * 2.3) + (sin((m_1.y * 1.7)) * 2.1)))) * sin(((m_1.y * 1.9) + (sin((m_1.x * 1.3)) * 1.7)))));
}

)",
R"(float random(vec2 p_1) {
    return fract((sin(dot(p_1, vec2(127.1, 311.7))) * 43758.547));
}

)",
R"(float noise(vec2 p_1) {
    vec2 i_1 = floor(p_1);
    vec2 f_1 = fract(p_1);
    vec2 s_1 = ((f_1 * f_1) * (vec2(3.0) - (2.0 * f_1)));
    float _e10 = random(i_1);
    float _e15 = random((i_1 + vec2(1.0, 0.0)));
    float _e22 = random((i_1 + vec2(0.0, 1.0)));
    float _e27 = random((i_1 + vec2(1.0, 1.0)));
    return mix(mix(_e10, _e15, s_1.x), mix(_e22, _e27, s_1.x), s_1.y);
}

)",
R"(#if NEMI_HDR
vec3 decode(vec3 c_1) {
    {
        vec3 c_2 = max(c_1, vec3(0.0));
        vec3 low_1 = (c_2 / vec3(12.92));
        vec3 high_1 = pow(((c_2 + vec3(0.055)) / vec3(1.055)), vec3(2.4));
        return vec3(((c_2.x <= 0.04045) ? low_1.x : high_1.x), ((c_2.y <= 0.04045) ? low_1.y : high_1.y), ((c_2.z <= 0.04045) ? low_1.z : high_1.z));
    }
}

)",
R"(#endif
#if !NEMI_HDR
vec3 decode(vec3 c_1) {
    return (c_1 * c_1);
}

)",
R"(#endif
#if defined(NEMI_HW_SHADOW)
float sun_depth(highp sampler2DShadow sun_map_1, vec2 uv_1) {
    {
        return 1.0;
    }
}

)",
R"(float sun_compare(highp sampler2DShadow sun_map_1, vec2 uv_1, float depth_1) {
    {
        vec4 _e4 = vec4(texture(sun_map_1, vec3(uv_1, depth_1)));
        return _e4.x;
    }
}

)",
R"(#endif
#if !defined(NEMI_HW_SHADOW)
float sun_depth(highp sampler2D sun_map_1, vec2 uv_1) {
    ivec2 all_1 = ivec2(uvec2(textureSize(sun_map_1, 0).xy));
    vec4 _e18 = texelFetch(sun_map_1, min(max(ivec2(ivec2(floor((uv_1 * vec2(vec2(all_1)))))), ivec2(0)), (all_1 - ivec2(1))), 0);
    return _e18.x;
}

)",
R"(float compared(highp sampler2D sun_map_1, vec2 uv_1, float depth_1) {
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

)",
R"(float sun_compare(highp sampler2D sun_map_1, vec2 uv_1, float depth_1) {
    float _e5 = compared(sun_map_1, uv_1, depth_1);
    return _e5;
}

)",
R"(#endif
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

)",
R"(#if defined(NEMI_HW_SHADOW)
vec2 before_surface(highp sampler2DShadow sun_map_1, vec2 uv_1, float depth_1, vec2 slope_var_1) {
    {
        return vec2(0.0);
    }
}

)",
R"(float plane_compare(highp sampler2DShadow sun_map_1, vec2 uv_1, float depth_1, vec2 slope_var_1) {
    {
        float _e5 = sun_compare(sun_map_1, uv_1, depth_1);
        return _e5;
    }
}

)",
R"(float sun_light(S5_Frame frame_1, highp sampler2DShadow sun_map_1, S6_SunPlace at_1, vec2 pixel_1, float soft_1, bool flat_1) {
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
#if defined(NEMI_MOBILE_SINGLE_COMPARE)
    {
        float _e17 = sun_compare(sun_map_1, at_1.uv, at_1.depth);
        return _e17;
    }
#endif
    if ((frame_1.quality.x < 0.9)) {
        float _e24 = sun_depth(sun_map_1, at_1.uv);
        return step(at_1.depth, _e24);
    }
    if ((frame_1.quality.x < 2.0)) {
        float _e32 = sun_compare(sun_map_1, at_1.uv, at_1.depth);
        return _e32;
    }
    r_1 = frame_1.quality.z;
    if ((frame_1.quality.x < 5.0)) {
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e71 = i_1;
                i_1 = (_e71 + 1);
            }
            loop_init_1 = false;
            int _e45 = i_1;
            if ((_e45 < 4)) {
            } else {
                break;
            }
            {
                int _e47 = i_1;
                int _e51 = i_1;
                float _e59 = r_1;
                vec2 o_2 = ((vec2(float((_e47 - 2 * (_e47 / 2))), float((_e51 / 2))) - vec2(0.5)) * _e59);
                float _e61 = few_1;
                float _e68 = sun_compare(sun_map_1, (at_1.uv + o_2), (at_1.depth + dot(at_1.slope, o_2)));
                few_1 = (_e61 + _e68);
            }
        }
        float _e73 = few_1;
        return (_e73 * 0.25);
    }
    float texel_1 = frame_1.shadow.w;
    if ((frame_1.quality.y > 1.5)) {
        bool large_1 = (flat_1 && (at_1.footprint < texel_1));
        float _e85 = r_1;
        float search_1 = min(_e85, (texel_1 * 6.0));
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e156 = i_2;
                i_2 = (_e156 + 1);
            }
            loop_init_2 = false;
            int _e95 = i_2;
            if ((_e95 < 16)) {
            } else {
                break;
            }
            {
                o_1 = vec2(0.0);
                int _e100 = i_2;
                if ((_e100 >= 0)) {
                    int _e103 = i_2;
                    vec2 _e104 = disk(_e103);
                    o_1 = (_e104 * search_1);
                }
                if (large_1) {
                    vec2 _e106 = found_1;
                    vec2 _e108 = o_1;
                    vec2 _e112 = o_1;
                    vec2 _e116 = before_surface(sun_map_1, (at_1.uv + _e108), (at_1.depth + dot(at_1.slope, _e112)), at_1.slope);
                    found_1 = (_e106 + _e116);
                } else {
                    vec2 _e119 = o_1;
                    tap_1 = (at_1.uv + _e119);
                    if (flat_1) {
                        vec2 _e122 = tap_1;
                        tap_1 = clamp(((floor((_e122 / vec2(texel_1))) + vec2(0.5)) * texel_1), vec2((0.5 * texel_1)), vec2((1.0 - (0.5 * texel_1))));
                    }
                    vec2 _e141 = tap_1;
                    vec2 _e146 = tap_1;
                    float _e147 = sun_depth(sun_map_1, _e146);
                    float gap_1 = ((at_1.depth + dot(at_1.slope, (_e141 - at_1.uv))) - _e147);
                    if ((gap_1 > 1e-6)) {
                        vec2 _e151 = found_1;
                        found_1 = (_e151 + vec2(gap_1, 1.0));
                    }
                }
            }
        }
        float _e159 = found_1.y;
        if (((_e159 == 0.0) && (soft_1 <= 0.0))) {
            if (flat_1) {
                float _e168 = plane_compare(sun_map_1, at_1.uv, at_1.depth, at_1.slope);
                return _e168;
            }
            return 1.0;
        }
        float _e171 = found_1.x;
        float _e173 = found_1.y;
        float _e177 = depth_in_metre(frame_1);
        float _e183 = uv_in_metre(frame_1);
        float half_shade_1 = ((((_e171 / max(_e173, 1.0)) / max(_e177, 1e-6)) * 0.05) * _e183);
        float _e185 = r_1;
        float _e191 = r_1;
        r_1 = min(clamp(half_shade_1, min(_e185, (texel_1 * (large_1 ? 1.5 : 0.5))), _e191), search_1);
        float _e199 = r_1;
        if ((((flat_1 && !(large_1)) && (soft_1 <= 0.0)) && (_e199 <= texel_1))) {
            float _e205 = plane_compare(sun_map_1, at_1.uv, at_1.depth, at_1.slope);
            return _e205;
        }
    }
    if ((soft_1 > 0.0)) {
        float _e211 = uv_in_metre(frame_1);
        float inside_1 = (clamp(soft_1, 0.0, 1.0) * _e211);
        float _e213 = r_1;
        float _e214 = r_1;
        r_1 = sqrt(((_e213 * _e214) + (inside_1 * inside_1)));
    }
    float part_1 = fract(frame_1.quality.x);
    if ((part_1 <= 0.25)) {
        int i_end_1 = ((frame_1.quality.x > 16.0) ? 128 : 64);
        vec2 turn_2 = ((i_end_1 == 128) ? vec2(-0.7373689, 0.6754903) : vec2(0.0874257, -0.996171));
        bool loop_init_3 = true;
        while(true) {
            if (!loop_init_3) {
                int _e298 = i_3;
                i_3 = (_e298 + 1);
            }
            loop_init_3 = false;
            int _e248 = i_3;
            if ((_e248 < i_end_1)) {
            } else {
                break;
            }
            {
                int _e250 = i_3;
                float square_1 = (1.0 - sqrt((1.0 - ((float((_e250 * (128 / i_end_1))) + 0.5) / 128.0))));
                vec2 _e264 = way_1;
                float _e267 = r_1;
                vec2 o_3 = ((_e264 * sqrt(square_1)) * _e267);
                float _e269 = total_1;
                float _e276 = sun_compare(sun_map_1, (at_1.uv + o_3), (at_1.depth + dot(at_1.slope, o_3)));
                total_1 = (_e269 + _e276);
                float _e279 = way_1.x;
                float _e283 = way_1.y;
                float _e288 = way_1.x;
                float _e292 = way_1.y;
                way_1 = vec2(((_e279 * turn_2.x) - (_e283 * turn_2.y)), ((_e288 * turn_2.y) + (_e292 * turn_2.x)));
            }
        }
        float _e300 = total_1;
        return (_e300 / float(i_end_1));
    }
    float _e309 = r_1;
    if (((part_1 <= 0.6) && (_e309 >= (texel_1 * 3.2)))) {
        float angle_1 = (6.2831855 * fract(((52.982918 * fract(dot(pixel_1, vec2(0.06711056, 0.00583715)))) + (floor((frame_1.eye.w * 60.0)) * 0.618034))));
        turn_1 = vec2(cos(angle_1), sin(angle_1));
    }
    int count_1 = int(frame_1.quality.x);
    int i_end_2 = min(count_1, 24);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e379 = i_4;
            i_4 = (_e379 + 1);
        }
        loop_init_4 = false;
        int _e344 = i_4;
        if ((_e344 < i_end_2)) {
        } else {
            break;
        }
        {
            int _e346 = i_4;
            vec2 _e347 = disk(_e346);
            float _e350 = turn_1.x;
            float _e354 = turn_1.y;
            float _e359 = turn_1.y;
            float _e363 = turn_1.x;
            float _e367 = r_1;
            vec2 o_4 = (vec2(((_e347.x * _e350) - (_e347.y * _e354)), ((_e347.x * _e359) + (_e347.y * _e363))) * _e367);
            float _e369 = lit_1;
            float _e376 = sun_compare(sun_map_1, (at_1.uv + o_4), (at_1.depth + dot(at_1.slope, o_4)));
            lit_1 = (_e369 + _e376);
        }
    }
    float _e381 = lit_1;
    return (_e381 / float(count_1));
}

)",
R"(#endif
#if !defined(NEMI_HW_SHADOW)
vec2 before_surface(highp sampler2D sun_map_1, vec2 uv_1, float depth_1, vec2 slope_var_1) {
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
            float gap_1 = ((depth_1 + dot(slope_var_1, (tap_1 - uv_1))) - _e50);
            float hidden_1 = smoothstep(0.0, max(2e-6, (0.25 * dot(abs(slope_var_1), (vec2(1.0) / all_1)))), gap_1);
            vec2 _e63 = sums_1;
            sums_1 = (_e63 + (((weight_1.x * weight_1.y) * hidden_1) * vec2(max(gap_1, 0.0), 1.0)));
        }
    }
    vec2 _e77 = sums_1;
    return _e77;
}

)",
R"(float plane_compare(highp sampler2D sun_map_1, vec2 uv_1, float depth_1, vec2 slope_var_1) {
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
            lit_1 = (_e47 + ((weight_1.x * weight_1.y) * step((depth_1 + dot(slope_var_1, (tap_1 - uv_1))), _e54)));
        }
    }
    float _e61 = lit_1;
    return _e61;
}

)",
R"(float sun_light(S5_Frame frame_1, highp sampler2D sun_map_1, S6_SunPlace at_1, vec2 pixel_1, float soft_1, bool flat_1) {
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
#if defined(NEMI_MOBILE_SINGLE_COMPARE)
    {
        float _e17 = sun_compare(sun_map_1, at_1.uv, at_1.depth);
        return _e17;
    }
#endif
    if ((frame_1.quality.x < 0.9)) {
        float _e24 = sun_depth(sun_map_1, at_1.uv);
        return step(at_1.depth, _e24);
    }
    if ((frame_1.quality.x < 2.0)) {
        float _e32 = sun_compare(sun_map_1, at_1.uv, at_1.depth);
        return _e32;
    }
    r_1 = frame_1.quality.z;
    if ((frame_1.quality.x < 5.0)) {
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e71 = i_1;
                i_1 = (_e71 + 1);
            }
            loop_init_1 = false;
            int _e45 = i_1;
            if ((_e45 < 4)) {
            } else {
                break;
            }
            {
                int _e47 = i_1;
                int _e51 = i_1;
                float _e59 = r_1;
                vec2 o_2 = ((vec2(float((_e47 - 2 * (_e47 / 2))), float((_e51 / 2))) - vec2(0.5)) * _e59);
                float _e61 = few_1;
                float _e68 = sun_compare(sun_map_1, (at_1.uv + o_2), (at_1.depth + dot(at_1.slope, o_2)));
                few_1 = (_e61 + _e68);
            }
        }
        float _e73 = few_1;
        return (_e73 * 0.25);
    }
    float texel_1 = frame_1.shadow.w;
    if ((frame_1.quality.y > 1.5)) {
        bool large_1 = (flat_1 && (at_1.footprint < texel_1));
        float _e85 = r_1;
        float search_1 = min(_e85, (texel_1 * 6.0));
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e156 = i_2;
                i_2 = (_e156 + 1);
            }
            loop_init_2 = false;
            int _e95 = i_2;
            if ((_e95 < 16)) {
            } else {
                break;
            }
            {
                o_1 = vec2(0.0);
                int _e100 = i_2;
                if ((_e100 >= 0)) {
                    int _e103 = i_2;
                    vec2 _e104 = disk(_e103);
                    o_1 = (_e104 * search_1);
                }
                if (large_1) {
                    vec2 _e106 = found_1;
                    vec2 _e108 = o_1;
                    vec2 _e112 = o_1;
                    vec2 _e116 = before_surface(sun_map_1, (at_1.uv + _e108), (at_1.depth + dot(at_1.slope, _e112)), at_1.slope);
                    found_1 = (_e106 + _e116);
                } else {
                    vec2 _e119 = o_1;
                    tap_1 = (at_1.uv + _e119);
                    if (flat_1) {
                        vec2 _e122 = tap_1;
                        tap_1 = clamp(((floor((_e122 / vec2(texel_1))) + vec2(0.5)) * texel_1), vec2((0.5 * texel_1)), vec2((1.0 - (0.5 * texel_1))));
                    }
                    vec2 _e141 = tap_1;
                    vec2 _e146 = tap_1;
                    float _e147 = sun_depth(sun_map_1, _e146);
                    float gap_1 = ((at_1.depth + dot(at_1.slope, (_e141 - at_1.uv))) - _e147);
                    if ((gap_1 > 1e-6)) {
                        vec2 _e151 = found_1;
                        found_1 = (_e151 + vec2(gap_1, 1.0));
                    }
                }
            }
        }
        float _e159 = found_1.y;
        if (((_e159 == 0.0) && (soft_1 <= 0.0))) {
            if (flat_1) {
                float _e168 = plane_compare(sun_map_1, at_1.uv, at_1.depth, at_1.slope);
                return _e168;
            }
            return 1.0;
        }
        float _e171 = found_1.x;
        float _e173 = found_1.y;
        float _e177 = depth_in_metre(frame_1);
        float _e183 = uv_in_metre(frame_1);
        float half_shade_1 = ((((_e171 / max(_e173, 1.0)) / max(_e177, 1e-6)) * 0.05) * _e183);
        float _e185 = r_1;
        float _e191 = r_1;
        r_1 = min(clamp(half_shade_1, min(_e185, (texel_1 * (large_1 ? 1.5 : 0.5))), _e191), search_1);
        float _e199 = r_1;
        if ((((flat_1 && !(large_1)) && (soft_1 <= 0.0)) && (_e199 <= texel_1))) {
            float _e205 = plane_compare(sun_map_1, at_1.uv, at_1.depth, at_1.slope);
            return _e205;
        }
    }
    if ((soft_1 > 0.0)) {
        float _e211 = uv_in_metre(frame_1);
        float inside_1 = (clamp(soft_1, 0.0, 1.0) * _e211);
        float _e213 = r_1;
        float _e214 = r_1;
        r_1 = sqrt(((_e213 * _e214) + (inside_1 * inside_1)));
    }
    float part_1 = fract(frame_1.quality.x);
    if ((part_1 <= 0.25)) {
        int i_end_1 = ((frame_1.quality.x > 16.0) ? 128 : 64);
        vec2 turn_2 = ((i_end_1 == 128) ? vec2(-0.7373689, 0.6754903) : vec2(0.0874257, -0.996171));
        bool loop_init_3 = true;
        while(true) {
            if (!loop_init_3) {
                int _e298 = i_3;
                i_3 = (_e298 + 1);
            }
            loop_init_3 = false;
            int _e248 = i_3;
            if ((_e248 < i_end_1)) {
            } else {
                break;
            }
            {
                int _e250 = i_3;
                float square_1 = (1.0 - sqrt((1.0 - ((float((_e250 * (128 / i_end_1))) + 0.5) / 128.0))));
                vec2 _e264 = way_1;
                float _e267 = r_1;
                vec2 o_3 = ((_e264 * sqrt(square_1)) * _e267);
                float _e269 = total_1;
                float _e276 = sun_compare(sun_map_1, (at_1.uv + o_3), (at_1.depth + dot(at_1.slope, o_3)));
                total_1 = (_e269 + _e276);
                float _e279 = way_1.x;
                float _e283 = way_1.y;
                float _e288 = way_1.x;
                float _e292 = way_1.y;
                way_1 = vec2(((_e279 * turn_2.x) - (_e283 * turn_2.y)), ((_e288 * turn_2.y) + (_e292 * turn_2.x)));
            }
        }
        float _e300 = total_1;
        return (_e300 / float(i_end_1));
    }
    float _e309 = r_1;
    if (((part_1 <= 0.6) && (_e309 >= (texel_1 * 3.2)))) {
        float angle_1 = (6.2831855 * fract(((52.982918 * fract(dot(pixel_1, vec2(0.06711056, 0.00583715)))) + (floor((frame_1.eye.w * 60.0)) * 0.618034))));
        turn_1 = vec2(cos(angle_1), sin(angle_1));
    }
    int count_1 = int(frame_1.quality.x);
    int i_end_2 = min(count_1, 24);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e379 = i_4;
            i_4 = (_e379 + 1);
        }
        loop_init_4 = false;
        int _e344 = i_4;
        if ((_e344 < i_end_2)) {
        } else {
            break;
        }
        {
            int _e346 = i_4;
            vec2 _e347 = disk(_e346);
            float _e350 = turn_1.x;
            float _e354 = turn_1.y;
            float _e359 = turn_1.y;
            float _e363 = turn_1.x;
            float _e367 = r_1;
            vec2 o_4 = (vec2(((_e347.x * _e350) - (_e347.y * _e354)), ((_e347.x * _e359) + (_e347.y * _e363))) * _e367);
            float _e369 = lit_1;
            float _e376 = sun_compare(sun_map_1, (at_1.uv + o_4), (at_1.depth + dot(at_1.slope, o_4)));
            lit_1 = (_e369 + _e376);
        }
    }
    float _e381 = lit_1;
    return (_e381 / float(count_1));
}

)",
R"(#endif
#if !defined(NEMI_NO_LIGHT_GRID)
#if !defined(NEMI_NO_LIGHT_GRID)
vec4 number(highp sampler2D light_map_1, int width_1, int i_1) {
    vec4 _e7 = texelFetch(light_map_1, ivec2((i_1 - width_1 * (i_1 / width_1)), (i_1 / width_1)), 0);
    return _e7;
}
#endif

)",
R"(#if !defined(NEMI_NO_LIGHT_GRID)
vec3 axis(int i_1) {
    return vec3(((i_1 == 0) ? 1.0 : 0.0), ((i_1 == 1) ? 1.0 : 0.0), ((i_1 == 2) ? 1.0 : 0.0));
}
#endif

)",
R"(#if !defined(NEMI_NO_LIGHT_GRID)
bool inside_grid(vec3 cell_1, vec3 cells_1) {
    return ((((((cell_1.x >= 0.0) && (cell_1.y >= 0.0)) && (cell_1.z >= 0.0)) && (cell_1.x < cells_1.x)) && (cell_1.y < cells_1.y)) && (cell_1.z < cells_1.z));
}
#endif

)",
R"(#if !defined(NEMI_NO_LIGHT_GRID)
int cell_number(vec3 cell_1, vec3 cells_1) {
    return int((cell_1.x + (cells_1.x * (cell_1.y + (cells_1.y * cell_1.z)))));
}
#endif

)",
R"(#if !defined(NEMI_NO_LIGHT_GRID)
bool flag(float flags_1, int bit_1) {
    int _e3 = (int(flags_1) / bit_1);
    return ((_e3 - 2 * (_e3 / 2)) == 1);
}
#endif

)",
R"(#if !defined(NEMI_NO_LIGHT_GRID)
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
#endif

)",
R"(#if !defined(NEMI_NO_LIGHT_GRID)
float probe_sees(vec4 plane_1, vec3 q_1, float distance_1) {
    float square_1 = dot(plane_1.yzw, plane_1.yzw);
    float ratio_1 = dot(plane_1.yzw, q_1);
    if (((ratio_1 > 0.0) && ((ratio_1 * ratio_1) > (((0.0001 * square_1) * distance_1) * distance_1)))) {
        return ((ratio_1 <= (1.0 + (0.03 * sqrt(square_1)))) ? 1.0 : 0.0);
    }
    return (((distance_1 - 0.03) <= plane_1.x) ? 1.0 : 0.0);
}
#endif

)",
R"(#if !defined(NEMI_NO_LIGHT_GRID)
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
#endif

)",
R"(#if !defined(NEMI_NO_LIGHT_GRID)
vec3 three_dots(highp sampler2D light_map_1, int width_1, int i_1, vec4 n_1) {
    vec4 _e4 = number(light_map_1, width_1, i_1);
    vec4 _e8 = number(light_map_1, width_1, (i_1 + 1));
    vec4 _e12 = number(light_map_1, width_1, (i_1 + 2));
    return vec3(dot(_e4, n_1), dot(_e8, n_1), dot(_e12, n_1));
}
#endif

)",
R"(#if !defined(NEMI_NO_LIGHT_GRID)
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
#endif

)",
R"(#if !defined(NEMI_NO_LIGHT_GRID)
ivec3 cube_texel(int resolution_1, int side_1, ivec2 texel_1) {
    if (((((texel_1.x >= 0) && (texel_1.y >= 0)) && (texel_1.x < resolution_1)) && (texel_1.y < resolution_1))) {
        return ivec3(side_1, texel_1);
    }
    vec3 _e30 = cube_way(side_1, ((((vec2(vec2(texel_1)) + vec2(0.5)) * 2.0) / vec2(float(resolution_1))) - vec2(1.0)));
    vec3 _e31 = cube_side(_e30);
    return ivec3(int(_e31.x), min(max(ivec2(ivec2(floor((((_e31.yz * 0.5) + vec2(0.5)) * float(resolution_1))))), ivec2(0)), ivec2((resolution_1 - 1))));
}
#endif

)",
R"(#if !defined(NEMI_NO_LIGHT_GRID)
int cube_place(S3_Shadow s_1, ivec3 at_1) {
    return ((((s_1.offset + 1) + ((at_1.x * s_1.resolution) * s_1.resolution)) + (at_1.z * s_1.resolution)) + at_1.y);
}
#endif

)",
R"(#if !defined(NEMI_NO_LIGHT_GRID)
float cube_lit(highp sampler2D light_map_1, int width_1, S3_Shadow s_1, ivec2 by_1) {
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
#endif

)",
R"(#if !defined(NEMI_NO_LIGHT_GRID)
float cube_smooth(highp sampler2D light_map_1, int width_1, S3_Shadow s_1, ivec2 by_1, vec2 f_1) {
    float _e5 = cube_lit(light_map_1, width_1, s_1, by_1);
    float _e10 = cube_lit(light_map_1, width_1, s_1, (by_1 + ivec2(1, 0)));
    float _e17 = cube_lit(light_map_1, width_1, s_1, (by_1 + ivec2(0, 1)));
    float _e22 = cube_lit(light_map_1, width_1, s_1, (by_1 + ivec2(1, 1)));
    return mix(mix(_e5, _e10, f_1.x), mix(_e17, _e22, f_1.x), f_1.y);
}
#endif

)",
R"(#if !defined(NEMI_NO_LIGHT_GRID)
float spline(float x_1) {
    float a_1 = abs(x_1);
    if ((a_1 < 1.0)) {
        return ((0.6666667 - (a_1 * a_1)) + (((0.5 * a_1) * a_1) * a_1));
    }
    return ((a_1 < 2.0) ? ((((2.0 - a_1) * (2.0 - a_1)) * (2.0 - a_1)) / 6.0) : 0.0);
}
#endif

)",
R"(#if !defined(NEMI_NO_LIGHT_GRID)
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
    S3_Shadow s_1 = S3_Shadow(offset_1, int(_e43.x), base_1, resolution_1, way_1, n_1, distance_1, (abs(_e10.y) + ((texel_1 * 0.5) * (1.0 - facing_1))));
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

)",
R"(#endif
#if NEMI_HDR
vec3 encode(vec3 c_1) {
    {
        return max(c_1, vec3(0.0));
    }
}

)",
R"(vec3 tone(vec3 c_1, bool map_1) {
    {
        return max(c_1, vec3(0.0));
    }
}

)",
R"(#endif
#if !NEMI_HDR
vec3 encode(vec3 c_1) {
    return sqrt(c_1);
}

)",
R"(vec3 tone(vec3 c_1, bool map_1) {
    if (map_1) {
        return clamp(((c_1 * ((2.51 * c_1) + vec3(0.03))) / ((c_1 * ((2.43 * c_1) + vec3(0.59))) + vec3(0.14))), vec3(0.0), vec3(1.0));
    }
    return clamp(c_1, vec3(0.0), vec3(1.0));
}

)",
R"(#endif
float fog_of_war_random(vec2 p_1) {
    return fract((sin(dot(p_1, vec2(127.1, 311.7))) * 43758.547));
}

)",
R"(float fog_of_war_noise(vec2 p_1) {
    vec2 i_1 = floor(p_1);
    vec2 f_1 = fract(p_1);
    vec2 u_1 = ((f_1 * f_1) * (vec2(3.0) - (2.0 * f_1)));
    float _e10 = fog_of_war_random(i_1);
    float _e15 = fog_of_war_random((i_1 + vec2(1.0, 0.0)));
    float _e22 = fog_of_war_random((i_1 + vec2(0.0, 1.0)));
    float _e27 = fog_of_war_random((i_1 + vec2(1.0, 1.0)));
    return mix(mix(_e10, _e15, u_1.x), mix(_e22, _e27, u_1.x), u_1.y);
}

)",
R"(float clouds(vec2 p_1) {
    float _e1 = fog_of_war_noise(p_1);
    float _e9 = fog_of_war_noise(((p_1 * 2.03) + vec2(7.1)));
    float _e18 = fog_of_war_noise(((p_1 * 4.11) - vec2(3.7)));
    float _e27 = fog_of_war_noise(((p_1 * 8.3) + vec2(1.3)));
    return ((((_e1 * 0.5) + (_e9 * 0.27)) + (_e18 * 0.15)) + (_e27 * 0.08));
}

)",
R"(float through(float v_1, float unknown_1, float known_1) {
    return ((v_1 < 0.5) ? mix(unknown_1, known_1, (v_1 * 2.0)) : mix(known_1, 0.0, ((v_1 - 0.5) * 2.0)));
}

)",
R"(float memory(float v_1) {
    return clamp((1.0 - (abs((v_1 - 0.5)) * 2.0)), 0.0, 1.0);
}

)",
R"(vec4 covered(float field_1, vec2 p_1, vec2 pixel_1, bool can_grade_1, S2_Look look_1) {
    float v_1 = 0.0;
    float over_1 = 0.0;
    float old_1 = 0.0;
    vec3 wash_1 = vec3(0.0);
    vec3 cover_1 = vec3(0.0);
    float a_1 = 0.0;
    vec3 c_1 = vec3(0.0);
    int kind_1 = int((look_1.pattern.x + 0.5));
    float scale_1 = max(look_1.pattern.y, 0.05);
    float t_1 = look_1.pattern.w;
    v_1 = field_1;
    float _e21 = v_1;
    float _e25 = v_1;
    if ((((look_1.pattern.z > 0.0) && (_e21 > 0.01)) && (_e25 < 0.99))) {
        float _e29 = v_1;
        float _e40 = clouds((((p_1 * 0.35) / vec2(scale_1)) + vec2((t_1 * 0.05), (t_1 * 0.03))));
        v_1 = clamp((_e29 + (((_e40 - 0.5) * look_1.pattern.z) * 0.7)), 0.0, 1.0);
    }
    float _e52 = v_1;
    float _e56 = through(_e52, look_1.cover.w, 0.0);
    over_1 = _e56;
    float _e58 = v_1;
    float _e62 = through(_e58, 0.0, look_1.explored.w);
    old_1 = _e62;
    wash_1 = look_1.explored.xyz;
    if ((!(can_grade_1) && (look_1.grade.x > 0.0))) {
        float _e73 = old_1;
        float _e74 = v_1;
        float _e75 = memory(_e74);
        old_1 = max(_e73, ((_e75 * look_1.grade.x) * 0.45));
        vec3 _e82 = wash_1;
        wash_1 = mix(_e82, (look_1.tint.xyz * 0.42), look_1.grade.x);
    }
    cover_1 = look_1.cover.xyz;
    if ((kind_1 == 1)) {
        vec2 q_1 = ((p_1 / vec2((6.0 * scale_1))) + vec2((t_1 * 0.012), (t_1 * 0.007)));
        float _e105 = clouds(q_1);
        float _e110 = clouds((q_1 + vec2(0.06, 0.08)));
        float shade_1 = clamp((0.75 + ((_e105 - _e110) * 4.0)), 0.45, 1.15);
        cover_1 = (mix(look_1.second.xyz, look_1.cover.xyz, smoothstep(0.25, 0.75, _e105)) * shade_1);
        vec3 _e128 = wash_1;
        vec3 _e129 = wash_1;
        float _e138 = clouds(((p_1 / vec2((3.0 * scale_1))) - vec2((t_1 * 0.01))));
        wash_1 = mix(_e128, (_e129 * (0.8 + (0.4 * _e138))), look_1.second.w);
    } else {
        if ((kind_1 == 2)) {
            float _e155 = clouds((p_1 / vec2((4.0 * scale_1))));
            cover_1 = (look_1.cover.xyz * (0.9 + (0.2 * _e155)));
            vec3 _e161 = cover_1;
            cover_1 = mix(_e161, look_1.second.xyz, (((1.0 - smoothstep(0.0, 0.12, fract(((p_1.x + p_1.y) / (0.9 * scale_1))))) * 0.35) * look_1.second.w));
        } else {
            if ((kind_1 == 3)) {
                vec2 f_1 = fract((p_1 / vec2(scale_1)));
                float d_1 = min(min(f_1.x, (1.0 - f_1.x)), min(f_1.y, (1.0 - f_1.y)));
                cover_1 = mix(look_1.cover.xyz, look_1.second.xyz, ((1.0 - smoothstep(0.0, 0.04, d_1)) * look_1.second.w));
            } else {
                if ((kind_1 == 4)) {
                    int _e214 = int(pixel_1.x);
                    int _e218 = int(pixel_1.y);
                    ivec2 q_2 = ivec2((_e214 - 4 * (_e214 / 4)), (_e218 - 4 * (_e218 / 4)));
                    int _e222 = q_2.x;
                    int _e227 = q_2.y;
                    int order_1 = (((((_e222 - 2 * (_e222 / 2)) * 8) + ((_e227 - 2 * (_e227 / 2)) * 4)) + ((q_2.x / 2) * 2)) + (q_2.y / 2));
                    float least_1 = ((float(order_1) + 0.5) / 16.0);
                    float _e250 = over_1;
                    over_1 = (((_e250 / max(look_1.cover.w, 0.001)) > least_1) ? look_1.cover.w : 0.0);
                    float _e261 = old_1;
                    old_1 = (((_e261 / max(look_1.explored.w, 0.001)) > least_1) ? look_1.explored.w : 0.0);
                }
            }
        }
    }
    float _e274 = old_1;
    int _e279 = int(pixel_1.y);
    if ((((look_1.grade.z > 0.0) && (_e274 > 0.0)) && ((_e279 - 3 * (_e279 / 3)) == 0))) {
        float _e285 = old_1;
        old_1 = max(_e285, look_1.grade.z);
        vec3 _e289 = wash_1;
        wash_1 = (_e289 * 0.5);
    }
    float _e292 = over_1;
    float _e293 = old_1;
    float _e294 = over_1;
    a_1 = (_e292 + (_e293 * (1.0 - _e294)));
    vec3 _e300 = cover_1;
    float _e301 = over_1;
    vec3 _e303 = wash_1;
    float _e304 = old_1;
    float _e306 = over_1;
    float _e311 = a_1;
    c_1 = (((_e300 * _e301) + ((_e303 * _e304) * (1.0 - _e306))) / vec3(max(_e311, 0.0001)));
    if ((look_1.edge.w > 0.0)) {
        float w_1 = max(look_1.tint.w, 0.02);
        float _e325 = v_1;
        float d_2 = ((_e325 - 0.75) / w_1);
        float _e329 = v_1;
        float d_3 = ((_e329 - 0.25) / w_1);
        float _e336 = v_1;
        float line_1 = (max((exp((-(d_2) * d_2)) * step(0.55, _e336)), (exp((-(d_3) * d_3)) * 0.8)) * look_1.edge.w);
        vec3 _e349 = c_1;
        float _e352 = a_1;
        c_1 = mix(_e349, look_1.edge.xyz, (line_1 / max((_e352 + line_1), 0.0001)));
        float _e358 = a_1;
        a_1 = max(_e358, line_1);
    }
    vec3 _e360 = c_1;
    float _e361 = a_1;
    return vec4(_e360, _e361);
}

)",
R"(S3_Near near_lamp_buf0_(int i_1, vec3 place_1) {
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
    return S3_Near(way_1, _e53, sqrt(square_1));
}

)",
R"(vec2 map_uv_buf1_(vec2 place_1) {
    vec4 _e3 = u2[0];
    float _e9 = u2[0].z;
    vec2 uv_1 = ((place_1 - _e3.xy) * _e9);
    float _e19 = u2[1].z;
    return vec2(uv_1.x, ((_e19 > 0.5) ? (1.0 - uv_1.y) : uv_1.y));
}

)",
R"(#if defined(NEMI_NO_LIGHT_GRID)
S3_Lit grid_light_buf4_(vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    {
        return S3_Lit(vec3(0.0), vec3(0.0), 1.0);
    }
}

)",
R"(bool has_grid_buf5_() {
    {
        return false;
    }
}

)",
R"(vec3 simple_light_buf6_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float shine_1) {
    vec3 c_1 = vec3(0.0);
    int i_1 = 0;
    bool _e6 = has_grid_buf5_();
    if (_e6) {
        S3_Lit _e9 = grid_light_buf4_(place_1, n_1, eye_1, 0.5, 1.0);
        return (_e9.diffuse + (_e9.shine * shine_1));
    }
    float _e20 = u2[0].w;
    if ((_e20 > 0.5)) {
        vec2 _e24 = map_uv_buf1_(place_1.xz);
        vec2 edge_1 = min(_e24, (vec2(1.0) - _e24));
        vec4 _e30 = textureLod(light_map_1, vec2(_e24), 0.0);
        float _e35 = u2[1].y;
        vec3 m_1 = (_e30.xyz * (_e35 * clamp((min(edge_1.x, edge_1.y) * 7.0), 0.0, 1.0)));
        c_1 = (m_1 * (0.4 + (0.3 * max(n_1.y, 0.0))));
        if ((shine_1 > 0.6)) {
            vec4 clouds_var_1 = u2[2];
            float wave_var_1 = ((sin(((place_1.x * 3.1) + (clouds_var_1.x * 9.0))) * sin(((place_1.z * 2.7) - (clouds_var_1.y * 7.0)))) + (0.6 * sin((((place_1.x + place_1.z) * 4.7) - (clouds_var_1.x * 13.0)))));
            vec3 _e89 = c_1;
            c_1 = (_e89 + (m_1 * (shine_1 * (0.25 + ((0.35 * wave_var_1) * wave_var_1)))));
        }
    }
    float _e101 = u2[1].x;
    int i_end_1 = min(int(_e101), 8);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e142 = i_1;
            i_1 = (_e142 + 1);
        }
        loop_init_1 = false;
        int _e107 = i_1;
        if ((_e107 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e109 = i_1;
            S3_Near _e110 = near_lamp_buf0_(_e109, place_1);
            float part_1 = ((max(dot(n_1, _e110.way), 0.0) - 0.5) * 0.6);
            vec3 _e119 = c_1;
            int _e121 = i_1;
            vec4 _e125 = u2[(13 + _e121)];
            c_1 = (_e119 + (_e125.xyz * (_e110.fade * (part_1 + (pow(max(dot(n_1, normalize((_e110.way + eye_1))), 0.0), 40.0) * shine_1)))));
        }
    }
    vec3 _e144 = c_1;
    return max(_e144, vec3(0.0));
}

)",
R"(#endif
#if !defined(NEMI_NO_LIGHT_GRID)
S3_GridLamp grid_lamp_buf2_(highp sampler2D light_map_1, int width_1, int at_1, vec3 place_1, vec3 n_1, bool inside_1, int taps_1) {
    S3_GridLamp lamp_1 = S3_GridLamp(vec3(0.0), vec3(0.0), 0.0, 0.0);
    float emits_1 = 1.0;
    lamp_1 = S3_GridLamp(vec3(0.0), n_1, 0.0, 1.0);
    vec4 _e13 = number(light_map_1, width_1, at_1);
    vec3 delta_1 = (_e13.xyz - place_1);
    float square_1 = dot(delta_1, delta_1);
    if ((square_1 >= (_e13.w * _e13.w))) {
        S3_GridLamp _e21 = lamp_1;
        return _e21;
    }
    vec3 way_1 = (delta_1 * (1.0 / sqrt(max(square_1, 1e-6))));
    float facing_1 = dot(n_1, way_1);
    if ((!(inside_1) && (facing_1 <= 0.0))) {
        S3_GridLamp _e33 = lamp_1;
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
        S3_GridLamp _e67 = lamp_1;
        return _e67;
    }
    float _e79 = cube_shadow(light_map_1, width_1, int(_e42.w), -(delta_1), ((facing_1 < 0.0) ? -(n_1) : n_1), (inside_1 ? max(abs(facing_1), 0.05) : facing_1), taps_1);
    vec4 _e84 = u2[23];
    float _e93 = emits_1;
    lamp_1.light = ((((_e42.xyz * _e84.xyz) * ((fade_1 * fade_1) / (1.0 + square_1))) * _e79) * _e93);
    lamp_1.way = way_1;
    lamp_1.facing = facing_1;
    S3_GridLamp _e97 = lamp_1;
    return _e97;
}

)",
R"(vec4 bounced_buf3_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1) {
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

)",
R"(S3_Lit grid_light_buf4_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    S3_Lit lit_1 = S3_Lit(vec3(0.0), vec3(0.0), 0.0);
    int i_1 = 0;
    vec4 _e7 = bounced_buf3_(light_map_1, place_1, n_1);
    lit_1 = S3_Lit((_e7.xyz * bounce_1), vec3(0.0), _e7.w);
    vec4 _e17 = u2[21];
    float _e23 = u2[21].w;
    vec3 cell_1 = floor(((place_1 - _e17.xyz) * _e23));
    vec4 _e28 = u2[22];
    bool _e30 = inside_grid(cell_1, _e28.xyz);
    if (!(_e30)) {
        S3_Lit _e32 = lit_1;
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
            S3_GridLamp _e66 = grid_lamp_buf2_(light_map_1, width_1, (int(_e43.x) + (_e60 * 2)), place_1, n_1, false, 6);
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
    S3_Lit _e108 = lit_1;
    return _e108;
}

)",
R"(bool has_grid_buf5_() {
#if defined(NEMI_MOBILE_SINGLE_COMPARE)
    {
        return false;
    }
#endif
    float _e6 = u2[22].x;
    return (_e6 > 0.0);
}

)",
R"(vec3 simple_light_buf6_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float shine_1) {
    vec3 c_1 = vec3(0.0);
    int i_1 = 0;
    bool _e6 = has_grid_buf5_();
    if (_e6) {
        S3_Lit _e9 = grid_light_buf4_(light_map_1, place_1, n_1, eye_1, 0.5, 1.0);
        return (_e9.diffuse + (_e9.shine * shine_1));
    }
    float _e20 = u2[0].w;
    if ((_e20 > 0.5)) {
        vec2 _e24 = map_uv_buf1_(place_1.xz);
        vec2 edge_1 = min(_e24, (vec2(1.0) - _e24));
        vec4 _e30 = textureLod(light_map_1, vec2(_e24), 0.0);
        float _e35 = u2[1].y;
        vec3 m_1 = (_e30.xyz * (_e35 * clamp((min(edge_1.x, edge_1.y) * 7.0), 0.0, 1.0)));
        c_1 = (m_1 * (0.4 + (0.3 * max(n_1.y, 0.0))));
        if ((shine_1 > 0.6)) {
            vec4 clouds_var_1 = u2[2];
            float wave_var_1 = ((sin(((place_1.x * 3.1) + (clouds_var_1.x * 9.0))) * sin(((place_1.z * 2.7) - (clouds_var_1.y * 7.0)))) + (0.6 * sin((((place_1.x + place_1.z) * 4.7) - (clouds_var_1.x * 13.0)))));
            vec3 _e89 = c_1;
            c_1 = (_e89 + (m_1 * (shine_1 * (0.25 + ((0.35 * wave_var_1) * wave_var_1)))));
        }
    }
    float _e101 = u2[1].x;
    int i_end_1 = min(int(_e101), 8);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e142 = i_1;
            i_1 = (_e142 + 1);
        }
        loop_init_1 = false;
        int _e107 = i_1;
        if ((_e107 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e109 = i_1;
            S3_Near _e110 = near_lamp_buf0_(_e109, place_1);
            float part_1 = ((max(dot(n_1, _e110.way), 0.0) - 0.5) * 0.6);
            vec3 _e119 = c_1;
            int _e121 = i_1;
            vec4 _e125 = u2[(13 + _e121)];
            c_1 = (_e119 + (_e125.xyz * (_e110.fade * (part_1 + (pow(max(dot(n_1, normalize((_e110.way + eye_1))), 0.0), 40.0) * shine_1)))));
        }
    }
    vec3 _e144 = c_1;
    return max(_e144, vec3(0.0));
}

)",
R"(#endif
float cloud_shade_buf7_(vec3 place_1) {
    float much_1 = u2[3].x;
    if ((much_1 <= 0.0)) {
        return 1.0;
    }
    vec4 clouds_var_1 = u2[2];
    vec2 q_1 = ((place_1.xz * clouds_var_1.z) + clouds_var_1.xy);
    float v_1 = ((((sin(q_1.x) * sin((q_1.y * 1.31))) + ((0.6 * sin((((q_1.x * 2.13) + (q_1.y * 1.71)) + 1.7))) * sin(((q_1.y * 2.37) - (q_1.x * 0.93))))) * 0.4) + 0.5);
    return (1.0 - (smoothstep((1.0 - clouds_var_1.w), (1.25 - clouds_var_1.w), v_1) * much_1));
}

)",
R"(#if defined(NEMI_HW_SHADOW)
Lit planet_light_buf8_(Corner corner_1, Planet planet_1, S5_Frame frame_1, highp sampler2DShadow sun_map_1, highp sampler2D light_map_1, highp sampler2D seen_1, highp sampler2D page_1, highp sampler2D shade_1) {
    vec3 n_1 = vec3(0.0);
    float hollow_1 = 1.0;
    vec3 paint_1 = vec3(0.0);
    float foam_1 = 0.0;
    vec3 base_1 = vec3(0.0);
    float lit_1 = 1.0;
    vec3 around_1 = vec3(0.0);
    vec3 c_1 = vec3(0.0);
    vec3 out_1 = vec3(0.0);
    float alpha_1 = 1.0;
    vec4 known_1 = vec4(0.0, 0.0, 0.0, -1.0);
    vec2 uv_1 = vec2(0.0);
    bool is_sea_1 = (planet_1.change.w > 0.5);
    vec3 q_1 = (corner_1.place - planet_1.body.xyz);
    vec3 up_1 = normalize(q_1);
    vec3 qx_1 = dFdx(q_1);
    vec3 qy_1 = dFdy(q_1);
    n_1 = normalize(corner_1.n);
    vec3 _e38 = n_1;
    float steep_1 = (1.0 - dot(_e38, up_1));
    vec3 to_eye_1 = (frame_1.eye.xyz - corner_1.place);
    float distance_1 = length(to_eye_1);
    float seconds_1 = frame_1.eye.w;
    if (is_sea_1) {
        float strength_1 = clamp((1.0 - (distance_1 / 160.0)), 0.3, 1.0);
        vec3 _e56 = shares(up_1);
        vec2 _e59 = slope(q_1.zy, seconds_1, true);
        vec2 _e62 = slope(q_1.xz, seconds_1, true);
        vec2 _e65 = slope(q_1.xy, seconds_1, true);
        vec3 g_1 = (((vec3(0.0, _e59.y, _e59.x) * _e56.x) + (vec3(_e62.x, 0.0, _e62.y) * _e56.y)) + (vec3(_e65.x, _e65.y, 0.0) * _e56.z));
        vec3 _e96 = swell_normal(normalize((up_1 - ((g_1 - (up_1 * dot(g_1, up_1))) * strength_1))), up_1, planet_1.swell, planet_1.swell_size.x, length(q_1));
        n_1 = _e96;
    }
    vec3 _e98 = n_1;
    S6_SunPlace _e100 = sun_place(frame_1, corner_1.place, _e98, false);
    paint_1 = (is_sea_1 ? planet_1.water.xyz : corner_1.colour.xyz);
    if (is_sea_1) {
        vec3 shallow_1 = min(((planet_1.water.xyz * vec3(0.55, 1.2, 1.1)) + vec3(0.06, 0.12, 0.1)), vec3(1.0));
        vec3 _e126 = shares(up_1);
        float _e138 = patches(q_1.zy, seconds_1);
        float _e142 = patches(q_1.xz, seconds_1);
        float _e147 = patches(q_1.xy, seconds_1);
        paint_1 = (mix(shallow_1, planet_1.water.xyz, smoothstep(0.0, 2.5, max(-(corner_1.over_sea), 0.0))) * (0.86 + (0.2 * (((_e138 * _e126.x) + (_e142 * _e126.y)) + (_e147 * _e126.z)))));
        vec3 a_1 = abs(up_1);
        vec3 w_1 = (a_1 / vec3(((a_1.x + a_1.y) + a_1.z)));
        vec2 drift_1 = vec2((seconds_1 * 0.21), (-(seconds_1) * 0.17));
        float _e178 = noise(((q_1.zy * 2.3) + drift_1));
        float _e185 = noise(((q_1.xz * 2.3) + drift_1));
        float _e193 = noise(((q_1.xy * 2.3) + drift_1));
        foam_1 = (smoothstep(-0.3, 0.0, corner_1.over_sea) * smoothstep(0.35, 0.75, (((_e178 * w_1.x) + (_e185 * w_1.y)) + (_e193 * w_1.z))));
        vec3 _e201 = paint_1;
        float _e206 = foam_1;
        paint_1 = mix(_e201, vec3(0.88, 0.93, 0.95), (_e206 * 0.8));
    }
    vec3 _e210 = paint_1;
    vec3 _e211 = decode(_e210);
    base_1 = _e211;
    if ((!(is_sea_1) && (planet_1.rock.w > 0.5))) {
        vec3 _e219 = base_1;
        base_1 = mix(_e219, planet_1.rock.xyz, clamp(corner_1.colour.w, 0.0, 1.0));
    }
    vec3 way_1 = normalize(planet_1.sun.xyz);
    vec3 eye_1 = normalize(to_eye_1);
    vec3 _e232 = n_1;
    float facing_1 = max(dot(_e232, way_1), 0.0);
    if (((facing_1 > 0.0) && (planet_1.sun.w > 0.5))) {
        float _e249 = sun_light(frame_1, sun_map_1, _e100, corner_1.position.xy, 0.0, false);
        lit_1 = _e249;
    }
    float _e250 = lit_1;
    float _e252 = cloud_shade_buf7_(corner_1.place);
    lit_1 = (_e250 * _e252);
    float day_1 = mix(planet_1.air.w, 1.0, smoothstep(-0.25, 0.3, dot(up_1, way_1)));
    vec3 _e264 = decode(frame_1.sun_colour.xyz);
    vec3 sun_1 = (_e264 * frame_1.sun.w);
    vec3 _e270 = decode(frame_1.ground.xyz);
    vec3 _e273 = decode(frame_1.sky.xyz);
    vec3 _e274 = n_1;
    around_1 = (mix(_e270, _e273, ((dot(_e274, up_1) * 0.5) + 0.5)) * day_1);
    if ((!(is_sea_1) && (planet_1.baked.x > 0.5))) {
        vec2 uv_2 = ((corner_1.uv * planet_1.baked_place.xy) + planet_1.baked_place.zw);
        vec4 made_1 = texture(page_1, vec2(uv_2));
        around_1 = (made_1.xyz * (made_1.w * planet_1.baked.y));
        if ((planet_1.baked.x > 2.5)) {
            lit_1 = 0.0;
        } else {
            if ((planet_1.baked.x > 1.5)) {
                float _e312 = lit_1;
                vec4 _e313 = texture(shade_1, vec2(uv_2));
                lit_1 = min(_e312, _e313.x);
            }
        }
    }
    float shine_1 = (is_sea_1 ? 0.9 : planet_1.mode.x);
    vec3 _e320 = n_1;
    float glint_1 = (pow(max(dot(_e320, normalize((way_1 + eye_1))), 0.0), (is_sea_1 ? 80.0 : 40.0)) * shine_1);
    vec3 _e331 = n_1;
    float rim_1 = (pow((1.0 - max(dot(_e331, eye_1), 0.0)), 3.0) * 0.25);
    vec3 _e341 = base_1;
    vec3 _e342 = around_1;
    float _e344 = lit_1;
    float _e349 = lit_1;
    vec3 _e352 = around_1;
    vec3 _e354 = base_1;
    c_1 = (((_e341 * (_e342 + ((sun_1 * facing_1) * _e344))) + ((sun_1 * glint_1) * _e349)) + ((_e352 * rim_1) * _e354));
    vec3 _e358 = c_1;
    vec3 _e359 = base_1;
    vec3 _e361 = n_1;
    vec3 _e362 = simple_light_buf6_(light_map_1, corner_1.place, _e361, eye_1, shine_1);
    c_1 = (_e358 + (_e359 * _e362));
    vec3 colour_1 = c_1;
    vec3 _e368 = decode(frame_1.fog.xyz);
    float density_1 = frame_1.fog.w;
    c_1 = mix(colour_1, _e368, (1.0 - exp((-(distance_1) * density_1))));
    float haze_1 = ((1.0 - exp((-(distance_1) * planet_1.mode.w))) * 0.6);
    vec3 _e386 = c_1;
    vec3 _e389 = decode(planet_1.air.xyz);
    c_1 = mix(_e386, (_e389 * day_1), haze_1);
    vec3 _e392 = c_1;
    vec3 _e397 = tone(_e392, (frame_1.sky.w > 0.5));
    vec3 _e398 = encode(_e397);
    out_1 = _e398;
    if (is_sea_1) {
        vec3 _e404 = n_1;
        float _e424 = foam_1;
        alpha_1 = max((mix(planet_1.water.w, 1.0, pow((1.0 - max(dot(_e404, eye_1), 0.0)), 4.0)) * mix(0.35, 1.0, (1.0 - smoothstep(-0.35, 0.0, corner_1.over_sea)))), (_e424 * 0.9));
    }
    if ((planet_1.mode.z > 0.5)) {
        uv_1 = corner_1.uv;
        if ((planet_1.fog_colour.w > 0.5)) {
            vec2 _e444 = uv_1;
            uv_1 = ((floor((_e444 * planet_1.fog.zw)) + vec2(0.5)) / planet_1.fog.zw);
        }
        vec2 _e455 = uv_1;
        vec4 _e456 = texture(seen_1, vec2(_e455));
        float v_1 = _e456.x;
        vec2 _e458 = uv_1;
        vec4 _e466 = covered(v_1, (_e458 * planet_1.fog.zw), corner_1.position.xy, true, planet_1.look);
        vec3 c_2 = out_1;
        S2_Look look_1 = planet_1.look;
        float _e469 = memory(v_1);
        float _e470 = memory(v_1);
        float old_1 = ((v_1 < 0.5) ? max(_e470, (1.0 - (v_1 * 2.0))) : _e469);
        out_1 = mix((mix(c_2, (vec3(dot(c_2, vec3(0.299, 0.587, 0.114))) * look_1.tint.xyz), (old_1 * look_1.grade.x)) * (1.0 - (old_1 * look_1.grade.y))), _e466.xyz, _e466.w);
        float _e501 = alpha_1;
        alpha_1 = mix(_e501, 1.0, _e466.w);
    } else {
        if (!(is_sea_1)) {
            vec3 _e506 = base_1;
            vec3 _e507 = around_1;
            vec3 d_1 = (((_e506 * _e507) * exp((-(distance_1) * frame_1.fog.w))) * (1.0 - haze_1));
            float _e543 = out_1.x;
            float _e548 = out_1.y;
            float _e553 = out_1.z;
            if ((((((((((d_1.x >= 0.0) && (d_1.y >= 0.0)) && (d_1.z >= 0.0)) && (d_1.x <= 65504.0)) && (d_1.y <= 65504.0)) && (d_1.z <= 65504.0)) && (d_1.x <= _e543)) && (d_1.y <= _e548)) && (d_1.z <= _e553))) {
                known_1 = vec4(d_1, 1.0);
            }
        }
    }
    vec3 _e558 = out_1;
    float _e559 = alpha_1;
    vec3 _e561 = n_1;
    vec4 _e562 = known_1;
    return Lit(vec4(_e558, _e559), _e561, _e562);
}

)",
R"(#endif
#if !defined(NEMI_HW_SHADOW)
Lit planet_light_buf8_(Corner corner_1, Planet planet_1, S5_Frame frame_1, highp sampler2D sun_map_1, highp sampler2D light_map_1, highp sampler2D seen_1, highp sampler2D page_1, highp sampler2D shade_1) {
    vec3 n_1 = vec3(0.0);
    float hollow_1 = 1.0;
    vec3 paint_1 = vec3(0.0);
    float foam_1 = 0.0;
    vec3 base_1 = vec3(0.0);
    float lit_1 = 1.0;
    vec3 around_1 = vec3(0.0);
    vec3 c_1 = vec3(0.0);
    vec3 out_1 = vec3(0.0);
    float alpha_1 = 1.0;
    vec4 known_1 = vec4(0.0, 0.0, 0.0, -1.0);
    vec2 uv_1 = vec2(0.0);
    bool is_sea_1 = (planet_1.change.w > 0.5);
    vec3 q_1 = (corner_1.place - planet_1.body.xyz);
    vec3 up_1 = normalize(q_1);
    vec3 qx_1 = dFdx(q_1);
    vec3 qy_1 = dFdy(q_1);
    n_1 = normalize(corner_1.n);
    vec3 _e38 = n_1;
    float steep_1 = (1.0 - dot(_e38, up_1));
    vec3 to_eye_1 = (frame_1.eye.xyz - corner_1.place);
    float distance_1 = length(to_eye_1);
    float seconds_1 = frame_1.eye.w;
    if (is_sea_1) {
        float strength_1 = clamp((1.0 - (distance_1 / 160.0)), 0.3, 1.0);
        vec3 _e56 = shares(up_1);
        vec2 _e59 = slope(q_1.zy, seconds_1, true);
        vec2 _e62 = slope(q_1.xz, seconds_1, true);
        vec2 _e65 = slope(q_1.xy, seconds_1, true);
        vec3 g_1 = (((vec3(0.0, _e59.y, _e59.x) * _e56.x) + (vec3(_e62.x, 0.0, _e62.y) * _e56.y)) + (vec3(_e65.x, _e65.y, 0.0) * _e56.z));
        vec3 _e96 = swell_normal(normalize((up_1 - ((g_1 - (up_1 * dot(g_1, up_1))) * strength_1))), up_1, planet_1.swell, planet_1.swell_size.x, length(q_1));
        n_1 = _e96;
    }
    vec3 _e98 = n_1;
    S6_SunPlace _e100 = sun_place(frame_1, corner_1.place, _e98, false);
    paint_1 = (is_sea_1 ? planet_1.water.xyz : corner_1.colour.xyz);
    if (is_sea_1) {
        vec3 shallow_1 = min(((planet_1.water.xyz * vec3(0.55, 1.2, 1.1)) + vec3(0.06, 0.12, 0.1)), vec3(1.0));
        vec3 _e126 = shares(up_1);
        float _e138 = patches(q_1.zy, seconds_1);
        float _e142 = patches(q_1.xz, seconds_1);
        float _e147 = patches(q_1.xy, seconds_1);
        paint_1 = (mix(shallow_1, planet_1.water.xyz, smoothstep(0.0, 2.5, max(-(corner_1.over_sea), 0.0))) * (0.86 + (0.2 * (((_e138 * _e126.x) + (_e142 * _e126.y)) + (_e147 * _e126.z)))));
        vec3 a_1 = abs(up_1);
        vec3 w_1 = (a_1 / vec3(((a_1.x + a_1.y) + a_1.z)));
        vec2 drift_1 = vec2((seconds_1 * 0.21), (-(seconds_1) * 0.17));
        float _e178 = noise(((q_1.zy * 2.3) + drift_1));
        float _e185 = noise(((q_1.xz * 2.3) + drift_1));
        float _e193 = noise(((q_1.xy * 2.3) + drift_1));
        foam_1 = (smoothstep(-0.3, 0.0, corner_1.over_sea) * smoothstep(0.35, 0.75, (((_e178 * w_1.x) + (_e185 * w_1.y)) + (_e193 * w_1.z))));
        vec3 _e201 = paint_1;
        float _e206 = foam_1;
        paint_1 = mix(_e201, vec3(0.88, 0.93, 0.95), (_e206 * 0.8));
    }
    vec3 _e210 = paint_1;
    vec3 _e211 = decode(_e210);
    base_1 = _e211;
    if ((!(is_sea_1) && (planet_1.rock.w > 0.5))) {
        vec3 _e219 = base_1;
        base_1 = mix(_e219, planet_1.rock.xyz, clamp(corner_1.colour.w, 0.0, 1.0));
    }
    vec3 way_1 = normalize(planet_1.sun.xyz);
    vec3 eye_1 = normalize(to_eye_1);
    vec3 _e232 = n_1;
    float facing_1 = max(dot(_e232, way_1), 0.0);
    if (((facing_1 > 0.0) && (planet_1.sun.w > 0.5))) {
        float _e249 = sun_light(frame_1, sun_map_1, _e100, corner_1.position.xy, 0.0, false);
        lit_1 = _e249;
    }
    float _e250 = lit_1;
    float _e252 = cloud_shade_buf7_(corner_1.place);
    lit_1 = (_e250 * _e252);
    float day_1 = mix(planet_1.air.w, 1.0, smoothstep(-0.25, 0.3, dot(up_1, way_1)));
    vec3 _e264 = decode(frame_1.sun_colour.xyz);
    vec3 sun_1 = (_e264 * frame_1.sun.w);
    vec3 _e270 = decode(frame_1.ground.xyz);
    vec3 _e273 = decode(frame_1.sky.xyz);
    vec3 _e274 = n_1;
    around_1 = (mix(_e270, _e273, ((dot(_e274, up_1) * 0.5) + 0.5)) * day_1);
    if ((!(is_sea_1) && (planet_1.baked.x > 0.5))) {
        vec2 uv_2 = ((corner_1.uv * planet_1.baked_place.xy) + planet_1.baked_place.zw);
        vec4 made_1 = texture(page_1, vec2(uv_2));
        around_1 = (made_1.xyz * (made_1.w * planet_1.baked.y));
        if ((planet_1.baked.x > 2.5)) {
            lit_1 = 0.0;
        } else {
            if ((planet_1.baked.x > 1.5)) {
                float _e312 = lit_1;
                vec4 _e313 = texture(shade_1, vec2(uv_2));
                lit_1 = min(_e312, _e313.x);
            }
        }
    }
    float shine_1 = (is_sea_1 ? 0.9 : planet_1.mode.x);
    vec3 _e320 = n_1;
    float glint_1 = (pow(max(dot(_e320, normalize((way_1 + eye_1))), 0.0), (is_sea_1 ? 80.0 : 40.0)) * shine_1);
    vec3 _e331 = n_1;
    float rim_1 = (pow((1.0 - max(dot(_e331, eye_1), 0.0)), 3.0) * 0.25);
    vec3 _e341 = base_1;
    vec3 _e342 = around_1;
    float _e344 = lit_1;
    float _e349 = lit_1;
    vec3 _e352 = around_1;
    vec3 _e354 = base_1;
    c_1 = (((_e341 * (_e342 + ((sun_1 * facing_1) * _e344))) + ((sun_1 * glint_1) * _e349)) + ((_e352 * rim_1) * _e354));
    vec3 _e358 = c_1;
    vec3 _e359 = base_1;
    vec3 _e361 = n_1;
    vec3 _e362 = simple_light_buf6_(light_map_1, corner_1.place, _e361, eye_1, shine_1);
    c_1 = (_e358 + (_e359 * _e362));
    vec3 colour_1 = c_1;
    vec3 _e368 = decode(frame_1.fog.xyz);
    float density_1 = frame_1.fog.w;
    c_1 = mix(colour_1, _e368, (1.0 - exp((-(distance_1) * density_1))));
    float haze_1 = ((1.0 - exp((-(distance_1) * planet_1.mode.w))) * 0.6);
    vec3 _e386 = c_1;
    vec3 _e389 = decode(planet_1.air.xyz);
    c_1 = mix(_e386, (_e389 * day_1), haze_1);
    vec3 _e392 = c_1;
    vec3 _e397 = tone(_e392, (frame_1.sky.w > 0.5));
    vec3 _e398 = encode(_e397);
    out_1 = _e398;
    if (is_sea_1) {
        vec3 _e404 = n_1;
        float _e424 = foam_1;
        alpha_1 = max((mix(planet_1.water.w, 1.0, pow((1.0 - max(dot(_e404, eye_1), 0.0)), 4.0)) * mix(0.35, 1.0, (1.0 - smoothstep(-0.35, 0.0, corner_1.over_sea)))), (_e424 * 0.9));
    }
    if ((planet_1.mode.z > 0.5)) {
        uv_1 = corner_1.uv;
        if ((planet_1.fog_colour.w > 0.5)) {
            vec2 _e444 = uv_1;
            uv_1 = ((floor((_e444 * planet_1.fog.zw)) + vec2(0.5)) / planet_1.fog.zw);
        }
        vec2 _e455 = uv_1;
        vec4 _e456 = texture(seen_1, vec2(_e455));
        float v_1 = _e456.x;
        vec2 _e458 = uv_1;
        vec4 _e466 = covered(v_1, (_e458 * planet_1.fog.zw), corner_1.position.xy, true, planet_1.look);
        vec3 c_2 = out_1;
        S2_Look look_1 = planet_1.look;
        float _e469 = memory(v_1);
        float _e470 = memory(v_1);
        float old_1 = ((v_1 < 0.5) ? max(_e470, (1.0 - (v_1 * 2.0))) : _e469);
        out_1 = mix((mix(c_2, (vec3(dot(c_2, vec3(0.299, 0.587, 0.114))) * look_1.tint.xyz), (old_1 * look_1.grade.x)) * (1.0 - (old_1 * look_1.grade.y))), _e466.xyz, _e466.w);
        float _e501 = alpha_1;
        alpha_1 = mix(_e501, 1.0, _e466.w);
    } else {
        if (!(is_sea_1)) {
            vec3 _e506 = base_1;
            vec3 _e507 = around_1;
            vec3 d_1 = (((_e506 * _e507) * exp((-(distance_1) * frame_1.fog.w))) * (1.0 - haze_1));
            float _e543 = out_1.x;
            float _e548 = out_1.y;
            float _e553 = out_1.z;
            if ((((((((((d_1.x >= 0.0) && (d_1.y >= 0.0)) && (d_1.z >= 0.0)) && (d_1.x <= 65504.0)) && (d_1.y <= 65504.0)) && (d_1.z <= 65504.0)) && (d_1.x <= _e543)) && (d_1.y <= _e548)) && (d_1.z <= _e553))) {
                known_1 = vec4(d_1, 1.0);
            }
        }
    }
    vec3 _e558 = out_1;
    float _e559 = alpha_1;
    vec3 _e561 = n_1;
    vec4 _e562 = known_1;
    return Lit(vec4(_e558, _e559), _e561, _e562);
}

)",
R"(#endif
void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4, _vs2fs_location5, _vs2fs_location6);
    Planet planet_1 = u0;
    S5_Frame _e4 = u1;
    Lit _e24 = planet_light_buf8_(corner_1, planet_1, _e4, tex0, tex1, tex2, tex4, tex9);
    if (((planet_1.change.w > 0.5) && (corner_1.over_sea > 0.0))) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    _fs2p_location0 = _e24.colour;
    return;
}

)",
R"(struct Sides {
    vec3 q;
    vec3 dx;
    vec3 dy;
    vec3 w;
};

)",
R"(uniform highp sampler2D tex5;

)",
R"(uniform highp sampler2D tex6;

)",
R"(uniform highp sampler2D tex7;

)",
R"(uniform highp sampler2D tex8;

)",
R"(uniform highp sampler2D tex13;

)",
R"(vec3 three_sides(highp sampler2D picture_1, Sides s_1, float metres_1) {
    vec3 q_1 = (s_1.q / vec3(metres_1));
    vec3 x_1 = (s_1.dx / vec3(metres_1));
    vec3 y_1 = (s_1.dy / vec3(metres_1));
    vec4 _e16 = textureGrad(picture_1, vec2(q_1.zy), x_1.zy, y_1.zy);
    vec4 _e24 = textureGrad(picture_1, vec2(q_1.xz), x_1.xz, y_1.xz);
    vec4 _e33 = textureGrad(picture_1, vec2(q_1.xy), x_1.xy, y_1.xy);
    return (((_e16.xyz * s_1.w.x) + (_e24.xyz * s_1.w.y)) + (_e33.xyz * s_1.w.z));
}

)",
R"(#if defined(NEMI_HW_SHADOW)
Lit planet_light_buf8_(Corner corner_1, Planet planet_1, S5_Frame frame_1, highp sampler2DShadow sun_map_1, highp sampler2D light_map_1, highp sampler2D seen_1, highp sampler2D page_1, highp sampler2D layer_1, highp sampler2D layer_2, highp sampler2D layer_3, highp sampler2D layer_4, highp sampler2D shade_1, highp sampler2D cliff_1) {
    vec3 n_1 = vec3(0.0);
    float hollow_1 = 1.0;
    vec3 paint_1 = vec3(0.0);
    vec3 c_1 = vec3(0.0);
    float foam_1 = 0.0;
    vec3 base_1 = vec3(0.0);
    float lit_1 = 1.0;
    vec3 around_1 = vec3(0.0);
    vec3 c_2 = vec3(0.0);
    vec3 out_1 = vec3(0.0);
    float alpha_1 = 1.0;
    vec4 known_1 = vec4(0.0, 0.0, 0.0, -1.0);
    vec2 uv_1 = vec2(0.0);
    bool is_sea_1 = (planet_1.change.w > 0.5);
    vec3 q_1 = (corner_1.place - planet_1.body.xyz);
    vec3 up_1 = normalize(q_1);
    vec3 qx_1 = dFdx(q_1);
    vec3 qy_1 = dFdy(q_1);
    n_1 = normalize(corner_1.n);
    vec3 _e38 = n_1;
    float steep_1 = (1.0 - dot(_e38, up_1));
    vec3 to_eye_1 = (frame_1.eye.xyz - corner_1.place);
    float distance_1 = length(to_eye_1);
    float seconds_1 = frame_1.eye.w;
    if (is_sea_1) {
        float strength_1 = clamp((1.0 - (distance_1 / 160.0)), 0.3, 1.0);
        vec3 _e56 = shares(up_1);
        vec2 _e59 = slope(q_1.zy, seconds_1, true);
        vec2 _e62 = slope(q_1.xz, seconds_1, true);
        vec2 _e65 = slope(q_1.xy, seconds_1, true);
        vec3 g_1 = (((vec3(0.0, _e59.y, _e59.x) * _e56.x) + (vec3(_e62.x, 0.0, _e62.y) * _e56.y)) + (vec3(_e65.x, _e65.y, 0.0) * _e56.z));
        vec3 _e96 = swell_normal(normalize((up_1 - ((g_1 - (up_1 * dot(g_1, up_1))) * strength_1))), up_1, planet_1.swell, planet_1.swell_size.x, length(q_1));
        n_1 = _e96;
    }
    vec3 _e98 = n_1;
    S6_SunPlace _e100 = sun_place(frame_1, corner_1.place, _e98, false);
    paint_1 = (is_sea_1 ? planet_1.water.xyz : corner_1.colour.xyz);
    {
        if ((!(is_sea_1) && (planet_1.mode.y > 0.5))) {
            vec3 _e113 = n_1;
            vec3 _e114 = n_1;
            vec3 _e116 = n_1;
            vec3 _e118 = n_1;
            vec3 a_1 = (((_e113 * _e114) * _e116) * _e118);
            Sides s_1 = Sides(q_1, qx_1, qy_1, (a_1 / vec3(((a_1.x + a_1.y) + a_1.z))));
            vec4 w_1 = (corner_1.materials / vec4(max((((corner_1.materials.x + corner_1.materials.y) + corner_1.materials.z) + corner_1.materials.w), 0.0001)));
            if ((w_1.x > 0.002)) {
                vec3 _e150 = c_1;
                vec3 _e154 = three_sides(layer_1, s_1, planet_1.metres.x);
                c_1 = (_e150 + ((w_1.x * _e154) * planet_1.tints[0].xyz));
            }
            if ((w_1.y > 0.002)) {
                vec3 _e164 = c_1;
                vec3 _e168 = three_sides(layer_2, s_1, planet_1.metres.y);
                c_1 = (_e164 + ((w_1.y * _e168) * planet_1.tints[1].xyz));
            }
            if ((w_1.z > 0.002)) {
                vec3 _e178 = c_1;
                vec3 _e182 = three_sides(layer_3, s_1, planet_1.metres.z);
                c_1 = (_e178 + ((w_1.z * _e182) * planet_1.tints[2].xyz));
            }
            if ((w_1.w > 0.002)) {
                vec3 _e192 = c_1;
                vec3 _e196 = three_sides(layer_4, s_1, planet_1.metres.w);
                c_1 = (_e192 + ((w_1.w * _e196) * planet_1.tints[3].xyz));
            }
            float rocky_1 = smoothstep(planet_1.cliff.z, planet_1.cliff.w, steep_1);
            if ((rocky_1 > 0.002)) {
                vec3 _e210 = c_1;
                vec3 _e213 = three_sides(cliff_1, s_1, planet_1.cliff.x);
                c_1 = mix(_e210, (_e213 * planet_1.cliff_tint.xyz), rocky_1);
            }
            vec3 _e220 = c_1;
            paint_1 = mix(corner_1.colour.xyz, _e220, planet_1.cliff.y);
        }
    }
    if (is_sea_1) {
        vec3 shallow_1 = min(((planet_1.water.xyz * vec3(0.55, 1.2, 1.1)) + vec3(0.06, 0.12, 0.1)), vec3(1.0));
        vec3 _e242 = shares(up_1);
        float _e254 = patches(q_1.zy, seconds_1);
        float _e258 = patches(q_1.xz, seconds_1);
        float _e263 = patches(q_1.xy, seconds_1);
        paint_1 = (mix(shallow_1, planet_1.water.xyz, smoothstep(0.0, 2.5, max(-(corner_1.over_sea), 0.0))) * (0.86 + (0.2 * (((_e254 * _e242.x) + (_e258 * _e242.y)) + (_e263 * _e242.z)))));
        vec3 a_2 = abs(up_1);
        vec3 w_2 = (a_2 / vec3(((a_2.x + a_2.y) + a_2.z)));
        vec2 drift_1 = vec2((seconds_1 * 0.21), (-(seconds_1) * 0.17));
        float _e294 = noise(((q_1.zy * 2.3) + drift_1));
        float _e301 = noise(((q_1.xz * 2.3) + drift_1));
        float _e309 = noise(((q_1.xy * 2.3) + drift_1));
        foam_1 = (smoothstep(-0.3, 0.0, corner_1.over_sea) * smoothstep(0.35, 0.75, (((_e294 * w_2.x) + (_e301 * w_2.y)) + (_e309 * w_2.z))));
        vec3 _e317 = paint_1;
        float _e322 = foam_1;
        paint_1 = mix(_e317, vec3(0.88, 0.93, 0.95), (_e322 * 0.8));
    }
    vec3 _e326 = paint_1;
    vec3 _e327 = decode(_e326);
    base_1 = _e327;
    if ((!(is_sea_1) && (planet_1.rock.w > 0.5))) {
        vec3 _e335 = base_1;
        base_1 = mix(_e335, planet_1.rock.xyz, clamp(corner_1.colour.w, 0.0, 1.0));
    }
    vec3 way_1 = normalize(planet_1.sun.xyz);
    vec3 eye_1 = normalize(to_eye_1);
    vec3 _e348 = n_1;
    float facing_1 = max(dot(_e348, way_1), 0.0);
    if (((facing_1 > 0.0) && (planet_1.sun.w > 0.5))) {
        float _e365 = sun_light(frame_1, sun_map_1, _e100, corner_1.position.xy, 0.0, false);
        lit_1 = _e365;
    }
    float _e366 = lit_1;
    float _e368 = cloud_shade_buf7_(corner_1.place);
    lit_1 = (_e366 * _e368);
    float day_1 = mix(planet_1.air.w, 1.0, smoothstep(-0.25, 0.3, dot(up_1, way_1)));
    vec3 _e380 = decode(frame_1.sun_colour.xyz);
    vec3 sun_1 = (_e380 * frame_1.sun.w);
    vec3 _e386 = decode(frame_1.ground.xyz);
    vec3 _e389 = decode(frame_1.sky.xyz);
    vec3 _e390 = n_1;
    around_1 = (mix(_e386, _e389, ((dot(_e390, up_1) * 0.5) + 0.5)) * day_1);
    if ((!(is_sea_1) && (planet_1.baked.x > 0.5))) {
        vec2 uv_2 = ((corner_1.uv * planet_1.baked_place.xy) + planet_1.baked_place.zw);
        vec4 made_1 = texture(page_1, vec2(uv_2));
        around_1 = (made_1.xyz * (made_1.w * planet_1.baked.y));
        if ((planet_1.baked.x > 2.5)) {
            lit_1 = 0.0;
        } else {
            if ((planet_1.baked.x > 1.5)) {
                float _e428 = lit_1;
                vec4 _e429 = texture(shade_1, vec2(uv_2));
                lit_1 = min(_e428, _e429.x);
            }
        }
    }
    float shine_1 = (is_sea_1 ? 0.9 : planet_1.mode.x);
    vec3 _e436 = n_1;
    float glint_1 = (pow(max(dot(_e436, normalize((way_1 + eye_1))), 0.0), (is_sea_1 ? 80.0 : 40.0)) * shine_1);
    vec3 _e447 = n_1;
    float rim_1 = (pow((1.0 - max(dot(_e447, eye_1), 0.0)), 3.0) * 0.25);
    vec3 _e457 = base_1;
    vec3 _e458 = around_1;
    float _e460 = lit_1;
    float _e465 = lit_1;
    vec3 _e468 = around_1;
    vec3 _e470 = base_1;
    c_2 = (((_e457 * (_e458 + ((sun_1 * facing_1) * _e460))) + ((sun_1 * glint_1) * _e465)) + ((_e468 * rim_1) * _e470));
    vec3 _e474 = c_2;
    vec3 _e475 = base_1;
    vec3 _e477 = n_1;
    vec3 _e478 = simple_light_buf6_(light_map_1, corner_1.place, _e477, eye_1, shine_1);
    c_2 = (_e474 + (_e475 * _e478));
    vec3 colour_1 = c_2;
    vec3 _e484 = decode(frame_1.fog.xyz);
    float density_1 = frame_1.fog.w;
    c_2 = mix(colour_1, _e484, (1.0 - exp((-(distance_1) * density_1))));
    float haze_1 = ((1.0 - exp((-(distance_1) * planet_1.mode.w))) * 0.6);
    vec3 _e502 = c_2;
    vec3 _e505 = decode(planet_1.air.xyz);
    c_2 = mix(_e502, (_e505 * day_1), haze_1);
    vec3 _e508 = c_2;
    vec3 _e513 = tone(_e508, (frame_1.sky.w > 0.5));
    vec3 _e514 = encode(_e513);
    out_1 = _e514;
    if (is_sea_1) {
        vec3 _e520 = n_1;
        float _e540 = foam_1;
        alpha_1 = max((mix(planet_1.water.w, 1.0, pow((1.0 - max(dot(_e520, eye_1), 0.0)), 4.0)) * mix(0.35, 1.0, (1.0 - smoothstep(-0.35, 0.0, corner_1.over_sea)))), (_e540 * 0.9));
    }
    if ((planet_1.mode.z > 0.5)) {
        uv_1 = corner_1.uv;
        if ((planet_1.fog_colour.w > 0.5)) {
            vec2 _e560 = uv_1;
            uv_1 = ((floor((_e560 * planet_1.fog.zw)) + vec2(0.5)) / planet_1.fog.zw);
        }
        vec2 _e571 = uv_1;
        vec4 _e572 = texture(seen_1, vec2(_e571));
        float v_1 = _e572.x;
        vec2 _e574 = uv_1;
        vec4 _e582 = covered(v_1, (_e574 * planet_1.fog.zw), corner_1.position.xy, true, planet_1.look);
        vec3 c_3 = out_1;
        S2_Look look_1 = planet_1.look;
        float _e585 = memory(v_1);
        float _e586 = memory(v_1);
        float old_1 = ((v_1 < 0.5) ? max(_e586, (1.0 - (v_1 * 2.0))) : _e585);
        out_1 = mix((mix(c_3, (vec3(dot(c_3, vec3(0.299, 0.587, 0.114))) * look_1.tint.xyz), (old_1 * look_1.grade.x)) * (1.0 - (old_1 * look_1.grade.y))), _e582.xyz, _e582.w);
        float _e617 = alpha_1;
        alpha_1 = mix(_e617, 1.0, _e582.w);
    } else {
        if (!(is_sea_1)) {
            vec3 _e622 = base_1;
            vec3 _e623 = around_1;
            vec3 d_1 = (((_e622 * _e623) * exp((-(distance_1) * frame_1.fog.w))) * (1.0 - haze_1));
            float _e659 = out_1.x;
            float _e664 = out_1.y;
            float _e669 = out_1.z;
            if ((((((((((d_1.x >= 0.0) && (d_1.y >= 0.0)) && (d_1.z >= 0.0)) && (d_1.x <= 65504.0)) && (d_1.y <= 65504.0)) && (d_1.z <= 65504.0)) && (d_1.x <= _e659)) && (d_1.y <= _e664)) && (d_1.z <= _e669))) {
                known_1 = vec4(d_1, 1.0);
            }
        }
    }
    vec3 _e674 = out_1;
    float _e675 = alpha_1;
    vec3 _e677 = n_1;
    vec4 _e678 = known_1;
    return Lit(vec4(_e674, _e675), _e677, _e678);
}

)",
R"(#endif
#if !defined(NEMI_HW_SHADOW)
Lit planet_light_buf8_(Corner corner_1, Planet planet_1, S5_Frame frame_1, highp sampler2D sun_map_1, highp sampler2D light_map_1, highp sampler2D seen_1, highp sampler2D page_1, highp sampler2D layer_1, highp sampler2D layer_2, highp sampler2D layer_3, highp sampler2D layer_4, highp sampler2D shade_1, highp sampler2D cliff_1) {
    vec3 n_1 = vec3(0.0);
    float hollow_1 = 1.0;
    vec3 paint_1 = vec3(0.0);
    vec3 c_1 = vec3(0.0);
    float foam_1 = 0.0;
    vec3 base_1 = vec3(0.0);
    float lit_1 = 1.0;
    vec3 around_1 = vec3(0.0);
    vec3 c_2 = vec3(0.0);
    vec3 out_1 = vec3(0.0);
    float alpha_1 = 1.0;
    vec4 known_1 = vec4(0.0, 0.0, 0.0, -1.0);
    vec2 uv_1 = vec2(0.0);
    bool is_sea_1 = (planet_1.change.w > 0.5);
    vec3 q_1 = (corner_1.place - planet_1.body.xyz);
    vec3 up_1 = normalize(q_1);
    vec3 qx_1 = dFdx(q_1);
    vec3 qy_1 = dFdy(q_1);
    n_1 = normalize(corner_1.n);
    vec3 _e38 = n_1;
    float steep_1 = (1.0 - dot(_e38, up_1));
    vec3 to_eye_1 = (frame_1.eye.xyz - corner_1.place);
    float distance_1 = length(to_eye_1);
    float seconds_1 = frame_1.eye.w;
    if (is_sea_1) {
        float strength_1 = clamp((1.0 - (distance_1 / 160.0)), 0.3, 1.0);
        vec3 _e56 = shares(up_1);
        vec2 _e59 = slope(q_1.zy, seconds_1, true);
        vec2 _e62 = slope(q_1.xz, seconds_1, true);
        vec2 _e65 = slope(q_1.xy, seconds_1, true);
        vec3 g_1 = (((vec3(0.0, _e59.y, _e59.x) * _e56.x) + (vec3(_e62.x, 0.0, _e62.y) * _e56.y)) + (vec3(_e65.x, _e65.y, 0.0) * _e56.z));
        vec3 _e96 = swell_normal(normalize((up_1 - ((g_1 - (up_1 * dot(g_1, up_1))) * strength_1))), up_1, planet_1.swell, planet_1.swell_size.x, length(q_1));
        n_1 = _e96;
    }
    vec3 _e98 = n_1;
    S6_SunPlace _e100 = sun_place(frame_1, corner_1.place, _e98, false);
    paint_1 = (is_sea_1 ? planet_1.water.xyz : corner_1.colour.xyz);
    {
        if ((!(is_sea_1) && (planet_1.mode.y > 0.5))) {
            vec3 _e113 = n_1;
            vec3 _e114 = n_1;
            vec3 _e116 = n_1;
            vec3 _e118 = n_1;
            vec3 a_1 = (((_e113 * _e114) * _e116) * _e118);
            Sides s_1 = Sides(q_1, qx_1, qy_1, (a_1 / vec3(((a_1.x + a_1.y) + a_1.z))));
            vec4 w_1 = (corner_1.materials / vec4(max((((corner_1.materials.x + corner_1.materials.y) + corner_1.materials.z) + corner_1.materials.w), 0.0001)));
            if ((w_1.x > 0.002)) {
                vec3 _e150 = c_1;
                vec3 _e154 = three_sides(layer_1, s_1, planet_1.metres.x);
                c_1 = (_e150 + ((w_1.x * _e154) * planet_1.tints[0].xyz));
            }
            if ((w_1.y > 0.002)) {
                vec3 _e164 = c_1;
                vec3 _e168 = three_sides(layer_2, s_1, planet_1.metres.y);
                c_1 = (_e164 + ((w_1.y * _e168) * planet_1.tints[1].xyz));
            }
            if ((w_1.z > 0.002)) {
                vec3 _e178 = c_1;
                vec3 _e182 = three_sides(layer_3, s_1, planet_1.metres.z);
                c_1 = (_e178 + ((w_1.z * _e182) * planet_1.tints[2].xyz));
            }
            if ((w_1.w > 0.002)) {
                vec3 _e192 = c_1;
                vec3 _e196 = three_sides(layer_4, s_1, planet_1.metres.w);
                c_1 = (_e192 + ((w_1.w * _e196) * planet_1.tints[3].xyz));
            }
            float rocky_1 = smoothstep(planet_1.cliff.z, planet_1.cliff.w, steep_1);
            if ((rocky_1 > 0.002)) {
                vec3 _e210 = c_1;
                vec3 _e213 = three_sides(cliff_1, s_1, planet_1.cliff.x);
                c_1 = mix(_e210, (_e213 * planet_1.cliff_tint.xyz), rocky_1);
            }
            vec3 _e220 = c_1;
            paint_1 = mix(corner_1.colour.xyz, _e220, planet_1.cliff.y);
        }
    }
    if (is_sea_1) {
        vec3 shallow_1 = min(((planet_1.water.xyz * vec3(0.55, 1.2, 1.1)) + vec3(0.06, 0.12, 0.1)), vec3(1.0));
        vec3 _e242 = shares(up_1);
        float _e254 = patches(q_1.zy, seconds_1);
        float _e258 = patches(q_1.xz, seconds_1);
        float _e263 = patches(q_1.xy, seconds_1);
        paint_1 = (mix(shallow_1, planet_1.water.xyz, smoothstep(0.0, 2.5, max(-(corner_1.over_sea), 0.0))) * (0.86 + (0.2 * (((_e254 * _e242.x) + (_e258 * _e242.y)) + (_e263 * _e242.z)))));
        vec3 a_2 = abs(up_1);
        vec3 w_2 = (a_2 / vec3(((a_2.x + a_2.y) + a_2.z)));
        vec2 drift_1 = vec2((seconds_1 * 0.21), (-(seconds_1) * 0.17));
        float _e294 = noise(((q_1.zy * 2.3) + drift_1));
        float _e301 = noise(((q_1.xz * 2.3) + drift_1));
        float _e309 = noise(((q_1.xy * 2.3) + drift_1));
        foam_1 = (smoothstep(-0.3, 0.0, corner_1.over_sea) * smoothstep(0.35, 0.75, (((_e294 * w_2.x) + (_e301 * w_2.y)) + (_e309 * w_2.z))));
        vec3 _e317 = paint_1;
        float _e322 = foam_1;
        paint_1 = mix(_e317, vec3(0.88, 0.93, 0.95), (_e322 * 0.8));
    }
    vec3 _e326 = paint_1;
    vec3 _e327 = decode(_e326);
    base_1 = _e327;
    if ((!(is_sea_1) && (planet_1.rock.w > 0.5))) {
        vec3 _e335 = base_1;
        base_1 = mix(_e335, planet_1.rock.xyz, clamp(corner_1.colour.w, 0.0, 1.0));
    }
    vec3 way_1 = normalize(planet_1.sun.xyz);
    vec3 eye_1 = normalize(to_eye_1);
    vec3 _e348 = n_1;
    float facing_1 = max(dot(_e348, way_1), 0.0);
    if (((facing_1 > 0.0) && (planet_1.sun.w > 0.5))) {
        float _e365 = sun_light(frame_1, sun_map_1, _e100, corner_1.position.xy, 0.0, false);
        lit_1 = _e365;
    }
    float _e366 = lit_1;
    float _e368 = cloud_shade_buf7_(corner_1.place);
    lit_1 = (_e366 * _e368);
    float day_1 = mix(planet_1.air.w, 1.0, smoothstep(-0.25, 0.3, dot(up_1, way_1)));
    vec3 _e380 = decode(frame_1.sun_colour.xyz);
    vec3 sun_1 = (_e380 * frame_1.sun.w);
    vec3 _e386 = decode(frame_1.ground.xyz);
    vec3 _e389 = decode(frame_1.sky.xyz);
    vec3 _e390 = n_1;
    around_1 = (mix(_e386, _e389, ((dot(_e390, up_1) * 0.5) + 0.5)) * day_1);
    if ((!(is_sea_1) && (planet_1.baked.x > 0.5))) {
        vec2 uv_2 = ((corner_1.uv * planet_1.baked_place.xy) + planet_1.baked_place.zw);
        vec4 made_1 = texture(page_1, vec2(uv_2));
        around_1 = (made_1.xyz * (made_1.w * planet_1.baked.y));
        if ((planet_1.baked.x > 2.5)) {
            lit_1 = 0.0;
        } else {
            if ((planet_1.baked.x > 1.5)) {
                float _e428 = lit_1;
                vec4 _e429 = texture(shade_1, vec2(uv_2));
                lit_1 = min(_e428, _e429.x);
            }
        }
    }
    float shine_1 = (is_sea_1 ? 0.9 : planet_1.mode.x);
    vec3 _e436 = n_1;
    float glint_1 = (pow(max(dot(_e436, normalize((way_1 + eye_1))), 0.0), (is_sea_1 ? 80.0 : 40.0)) * shine_1);
    vec3 _e447 = n_1;
    float rim_1 = (pow((1.0 - max(dot(_e447, eye_1), 0.0)), 3.0) * 0.25);
    vec3 _e457 = base_1;
    vec3 _e458 = around_1;
    float _e460 = lit_1;
    float _e465 = lit_1;
    vec3 _e468 = around_1;
    vec3 _e470 = base_1;
    c_2 = (((_e457 * (_e458 + ((sun_1 * facing_1) * _e460))) + ((sun_1 * glint_1) * _e465)) + ((_e468 * rim_1) * _e470));
    vec3 _e474 = c_2;
    vec3 _e475 = base_1;
    vec3 _e477 = n_1;
    vec3 _e478 = simple_light_buf6_(light_map_1, corner_1.place, _e477, eye_1, shine_1);
    c_2 = (_e474 + (_e475 * _e478));
    vec3 colour_1 = c_2;
    vec3 _e484 = decode(frame_1.fog.xyz);
    float density_1 = frame_1.fog.w;
    c_2 = mix(colour_1, _e484, (1.0 - exp((-(distance_1) * density_1))));
    float haze_1 = ((1.0 - exp((-(distance_1) * planet_1.mode.w))) * 0.6);
    vec3 _e502 = c_2;
    vec3 _e505 = decode(planet_1.air.xyz);
    c_2 = mix(_e502, (_e505 * day_1), haze_1);
    vec3 _e508 = c_2;
    vec3 _e513 = tone(_e508, (frame_1.sky.w > 0.5));
    vec3 _e514 = encode(_e513);
    out_1 = _e514;
    if (is_sea_1) {
        vec3 _e520 = n_1;
        float _e540 = foam_1;
        alpha_1 = max((mix(planet_1.water.w, 1.0, pow((1.0 - max(dot(_e520, eye_1), 0.0)), 4.0)) * mix(0.35, 1.0, (1.0 - smoothstep(-0.35, 0.0, corner_1.over_sea)))), (_e540 * 0.9));
    }
    if ((planet_1.mode.z > 0.5)) {
        uv_1 = corner_1.uv;
        if ((planet_1.fog_colour.w > 0.5)) {
            vec2 _e560 = uv_1;
            uv_1 = ((floor((_e560 * planet_1.fog.zw)) + vec2(0.5)) / planet_1.fog.zw);
        }
        vec2 _e571 = uv_1;
        vec4 _e572 = texture(seen_1, vec2(_e571));
        float v_1 = _e572.x;
        vec2 _e574 = uv_1;
        vec4 _e582 = covered(v_1, (_e574 * planet_1.fog.zw), corner_1.position.xy, true, planet_1.look);
        vec3 c_3 = out_1;
        S2_Look look_1 = planet_1.look;
        float _e585 = memory(v_1);
        float _e586 = memory(v_1);
        float old_1 = ((v_1 < 0.5) ? max(_e586, (1.0 - (v_1 * 2.0))) : _e585);
        out_1 = mix((mix(c_3, (vec3(dot(c_3, vec3(0.299, 0.587, 0.114))) * look_1.tint.xyz), (old_1 * look_1.grade.x)) * (1.0 - (old_1 * look_1.grade.y))), _e582.xyz, _e582.w);
        float _e617 = alpha_1;
        alpha_1 = mix(_e617, 1.0, _e582.w);
    } else {
        if (!(is_sea_1)) {
            vec3 _e622 = base_1;
            vec3 _e623 = around_1;
            vec3 d_1 = (((_e622 * _e623) * exp((-(distance_1) * frame_1.fog.w))) * (1.0 - haze_1));
            float _e659 = out_1.x;
            float _e664 = out_1.y;
            float _e669 = out_1.z;
            if ((((((((((d_1.x >= 0.0) && (d_1.y >= 0.0)) && (d_1.z >= 0.0)) && (d_1.x <= 65504.0)) && (d_1.y <= 65504.0)) && (d_1.z <= 65504.0)) && (d_1.x <= _e659)) && (d_1.y <= _e664)) && (d_1.z <= _e669))) {
                known_1 = vec4(d_1, 1.0);
            }
        }
    }
    vec3 _e674 = out_1;
    float _e675 = alpha_1;
    vec3 _e677 = n_1;
    vec4 _e678 = known_1;
    return Lit(vec4(_e674, _e675), _e677, _e678);
}

)",
R"(#endif
void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4, _vs2fs_location5, _vs2fs_location6);
    Planet planet_1 = u0;
    S5_Frame _e4 = u1;
    Lit _e24 = planet_light_buf8_(corner_1, planet_1, _e4, tex0, tex1, tex2, tex4, tex5, tex6, tex7, tex8, tex9, tex13);
    if (((planet_1.change.w > 0.5) && (corner_1.over_sea > 0.0))) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    _fs2p_location0 = _e24.colour;
    return;
}

)",
R"(layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec3 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
layout(location = 3) in vec3 _p2vs_location3;
layout(location = 4) in vec2 _p2vs_location4;
layout(location = 5) in vec4 _p2vs_location5;
layout(location = 6) in vec2 _p2vs_location6;
smooth out vec3 _vs2fs_location0;
smooth out vec3 _vs2fs_location1;
smooth out vec4 _vs2fs_location2;
smooth out vec2 _vs2fs_location3;
smooth out vec4 _vs2fs_location4;
smooth out vec2 _vs2fs_location5;
smooth out float _vs2fs_location6;

)",
R"(void main() {
    vec3 place_1 = _p2vs_location0;
    vec3 n_1 = _p2vs_location1;
    vec4 paint_1 = _p2vs_location2;
    vec3 coarse_1 = _p2vs_location3;
    vec2 uv_1 = _p2vs_location4;
    vec4 materials_1 = _p2vs_location5;
    vec2 detail_uv_1 = _p2vs_location6;
    Planet _e8 = u0;
    S5_Frame _e10 = u1;
    Corner _e11 = corner_of(place_1, n_1, paint_1, coarse_1, uv_1, materials_1, detail_uv_1, _e8, _e10);
    gl_Position = _e11.position;
    _vs2fs_location0 = _e11.n;
    _vs2fs_location1 = _e11.place;
    _vs2fs_location2 = _e11.colour;
    _vs2fs_location3 = _e11.uv;
    _vs2fs_location4 = _e11.materials;
    _vs2fs_location5 = _e11.detail_uv;
    _vs2fs_location6 = _e11.over_sea;
    return;
}

)",
R"(uniform highp sampler2D tex3;

)",
R"(#if defined(NEMI_HW_SHADOW)
Lit planet_light_buf8_(Corner corner_1, Planet planet_1, S5_Frame frame_1, highp sampler2DShadow sun_map_1, highp sampler2D light_map_1, highp sampler2D seen_1, highp sampler2D slopes_1, highp sampler2D page_1, highp sampler2D shade_1) {
    vec3 n_1 = vec3(0.0);
    float hollow_1 = 1.0;
    vec3 paint_1 = vec3(0.0);
    float foam_1 = 0.0;
    vec3 base_1 = vec3(0.0);
    float lit_1 = 1.0;
    vec3 around_1 = vec3(0.0);
    vec3 c_1 = vec3(0.0);
    vec3 out_1 = vec3(0.0);
    float alpha_1 = 1.0;
    vec4 known_1 = vec4(0.0, 0.0, 0.0, -1.0);
    vec2 uv_1 = vec2(0.0);
    bool is_sea_1 = (planet_1.change.w > 0.5);
    vec3 q_1 = (corner_1.place - planet_1.body.xyz);
    vec3 up_1 = normalize(q_1);
    vec3 qx_1 = dFdx(q_1);
    vec3 qy_1 = dFdy(q_1);
    n_1 = normalize(corner_1.n);
    {
        vec4 t_1 = texture(slopes_1, vec2(corner_1.detail_uv));
        n_1 = normalize((planet_1.model * vec4(((t_1.xyz * 2.0) - vec3(1.0)), 0.0)).xyz);
        hollow_1 = mix(1.0, (0.55 + (0.9 * t_1.w)), planet_1.detail.x);
    }
    vec3 _e61 = n_1;
    float steep_1 = (1.0 - dot(_e61, up_1));
    vec3 to_eye_1 = (frame_1.eye.xyz - corner_1.place);
    float distance_1 = length(to_eye_1);
    float seconds_1 = frame_1.eye.w;
    if (is_sea_1) {
        float strength_1 = clamp((1.0 - (distance_1 / 160.0)), 0.3, 1.0);
        vec3 _e79 = shares(up_1);
        vec2 _e82 = slope(q_1.zy, seconds_1, true);
        vec2 _e85 = slope(q_1.xz, seconds_1, true);
        vec2 _e88 = slope(q_1.xy, seconds_1, true);
        vec3 g_1 = (((vec3(0.0, _e82.y, _e82.x) * _e79.x) + (vec3(_e85.x, 0.0, _e85.y) * _e79.y)) + (vec3(_e88.x, _e88.y, 0.0) * _e79.z));
        vec3 _e119 = swell_normal(normalize((up_1 - ((g_1 - (up_1 * dot(g_1, up_1))) * strength_1))), up_1, planet_1.swell, planet_1.swell_size.x, length(q_1));
        n_1 = _e119;
    }
    vec3 _e121 = n_1;
    S6_SunPlace _e123 = sun_place(frame_1, corner_1.place, _e121, false);
    paint_1 = (is_sea_1 ? planet_1.water.xyz : corner_1.colour.xyz);
    {
        vec3 _e131 = paint_1;
        float _e143 = hollow_1;
        paint_1 = (mix(_e131, planet_1.rock.xyz, (smoothstep(planet_1.detail.z, planet_1.detail.w, steep_1) * planet_1.detail.y)) * _e143);
    }
    if (is_sea_1) {
        vec3 shallow_1 = min(((planet_1.water.xyz * vec3(0.55, 1.2, 1.1)) + vec3(0.06, 0.12, 0.1)), vec3(1.0));
        vec3 _e162 = shares(up_1);
        float _e174 = patches(q_1.zy, seconds_1);
        float _e178 = patches(q_1.xz, seconds_1);
        float _e183 = patches(q_1.xy, seconds_1);
        paint_1 = (mix(shallow_1, planet_1.water.xyz, smoothstep(0.0, 2.5, max(-(corner_1.over_sea), 0.0))) * (0.86 + (0.2 * (((_e174 * _e162.x) + (_e178 * _e162.y)) + (_e183 * _e162.z)))));
        vec3 a_1 = abs(up_1);
        vec3 w_1 = (a_1 / vec3(((a_1.x + a_1.y) + a_1.z)));
        vec2 drift_1 = vec2((seconds_1 * 0.21), (-(seconds_1) * 0.17));
        float _e214 = noise(((q_1.zy * 2.3) + drift_1));
        float _e221 = noise(((q_1.xz * 2.3) + drift_1));
        float _e229 = noise(((q_1.xy * 2.3) + drift_1));
        foam_1 = (smoothstep(-0.3, 0.0, corner_1.over_sea) * smoothstep(0.35, 0.75, (((_e214 * w_1.x) + (_e221 * w_1.y)) + (_e229 * w_1.z))));
        vec3 _e237 = paint_1;
        float _e242 = foam_1;
        paint_1 = mix(_e237, vec3(0.88, 0.93, 0.95), (_e242 * 0.8));
    }
    vec3 _e246 = paint_1;
    vec3 _e247 = decode(_e246);
    base_1 = _e247;
    if ((!(is_sea_1) && (planet_1.rock.w > 0.5))) {
        vec3 _e255 = base_1;
        base_1 = mix(_e255, planet_1.rock.xyz, clamp(corner_1.colour.w, 0.0, 1.0));
    }
    vec3 way_1 = normalize(planet_1.sun.xyz);
    vec3 eye_1 = normalize(to_eye_1);
    vec3 _e268 = n_1;
    float facing_1 = max(dot(_e268, way_1), 0.0);
    if (((facing_1 > 0.0) && (planet_1.sun.w > 0.5))) {
        float _e285 = sun_light(frame_1, sun_map_1, _e123, corner_1.position.xy, 0.0, false);
        lit_1 = _e285;
    }
    float _e286 = lit_1;
    float _e288 = cloud_shade_buf7_(corner_1.place);
    lit_1 = (_e286 * _e288);
    float day_1 = mix(planet_1.air.w, 1.0, smoothstep(-0.25, 0.3, dot(up_1, way_1)));
    vec3 _e300 = decode(frame_1.sun_colour.xyz);
    vec3 sun_1 = (_e300 * frame_1.sun.w);
    vec3 _e306 = decode(frame_1.ground.xyz);
    vec3 _e309 = decode(frame_1.sky.xyz);
    vec3 _e310 = n_1;
    around_1 = (mix(_e306, _e309, ((dot(_e310, up_1) * 0.5) + 0.5)) * day_1);
    if ((!(is_sea_1) && (planet_1.baked.x > 0.5))) {
        vec2 uv_2 = ((corner_1.uv * planet_1.baked_place.xy) + planet_1.baked_place.zw);
        vec4 made_1 = texture(page_1, vec2(uv_2));
        around_1 = (made_1.xyz * (made_1.w * planet_1.baked.y));
        if ((planet_1.baked.x > 2.5)) {
            lit_1 = 0.0;
        } else {
            if ((planet_1.baked.x > 1.5)) {
                float _e348 = lit_1;
                vec4 _e349 = texture(shade_1, vec2(uv_2));
                lit_1 = min(_e348, _e349.x);
            }
        }
    }
    float shine_1 = (is_sea_1 ? 0.9 : planet_1.mode.x);
    vec3 _e356 = n_1;
    float glint_1 = (pow(max(dot(_e356, normalize((way_1 + eye_1))), 0.0), (is_sea_1 ? 80.0 : 40.0)) * shine_1);
    vec3 _e367 = n_1;
    float rim_1 = (pow((1.0 - max(dot(_e367, eye_1), 0.0)), 3.0) * 0.25);
    vec3 _e377 = base_1;
    vec3 _e378 = around_1;
    float _e380 = lit_1;
    float _e385 = lit_1;
    vec3 _e388 = around_1;
    vec3 _e390 = base_1;
    c_1 = (((_e377 * (_e378 + ((sun_1 * facing_1) * _e380))) + ((sun_1 * glint_1) * _e385)) + ((_e388 * rim_1) * _e390));
    vec3 _e394 = c_1;
    vec3 _e395 = base_1;
    vec3 _e397 = n_1;
    vec3 _e398 = simple_light_buf6_(light_map_1, corner_1.place, _e397, eye_1, shine_1);
    c_1 = (_e394 + (_e395 * _e398));
    vec3 colour_1 = c_1;
    vec3 _e404 = decode(frame_1.fog.xyz);
    float density_1 = frame_1.fog.w;
    c_1 = mix(colour_1, _e404, (1.0 - exp((-(distance_1) * density_1))));
    float haze_1 = ((1.0 - exp((-(distance_1) * planet_1.mode.w))) * 0.6);
    vec3 _e422 = c_1;
    vec3 _e425 = decode(planet_1.air.xyz);
    c_1 = mix(_e422, (_e425 * day_1), haze_1);
    vec3 _e428 = c_1;
    vec3 _e433 = tone(_e428, (frame_1.sky.w > 0.5));
    vec3 _e434 = encode(_e433);
    out_1 = _e434;
    if (is_sea_1) {
        vec3 _e440 = n_1;
        float _e460 = foam_1;
        alpha_1 = max((mix(planet_1.water.w, 1.0, pow((1.0 - max(dot(_e440, eye_1), 0.0)), 4.0)) * mix(0.35, 1.0, (1.0 - smoothstep(-0.35, 0.0, corner_1.over_sea)))), (_e460 * 0.9));
    }
    if ((planet_1.mode.z > 0.5)) {
        uv_1 = corner_1.uv;
        if ((planet_1.fog_colour.w > 0.5)) {
            vec2 _e480 = uv_1;
            uv_1 = ((floor((_e480 * planet_1.fog.zw)) + vec2(0.5)) / planet_1.fog.zw);
        }
        vec2 _e491 = uv_1;
        vec4 _e492 = texture(seen_1, vec2(_e491));
        float v_1 = _e492.x;
        vec2 _e494 = uv_1;
        vec4 _e502 = covered(v_1, (_e494 * planet_1.fog.zw), corner_1.position.xy, true, planet_1.look);
        vec3 c_2 = out_1;
        S2_Look look_1 = planet_1.look;
        float _e505 = memory(v_1);
        float _e506 = memory(v_1);
        float old_1 = ((v_1 < 0.5) ? max(_e506, (1.0 - (v_1 * 2.0))) : _e505);
        out_1 = mix((mix(c_2, (vec3(dot(c_2, vec3(0.299, 0.587, 0.114))) * look_1.tint.xyz), (old_1 * look_1.grade.x)) * (1.0 - (old_1 * look_1.grade.y))), _e502.xyz, _e502.w);
        float _e537 = alpha_1;
        alpha_1 = mix(_e537, 1.0, _e502.w);
    } else {
        if (!(is_sea_1)) {
            vec3 _e542 = base_1;
            vec3 _e543 = around_1;
            vec3 d_1 = (((_e542 * _e543) * exp((-(distance_1) * frame_1.fog.w))) * (1.0 - haze_1));
            float _e579 = out_1.x;
            float _e584 = out_1.y;
            float _e589 = out_1.z;
            if ((((((((((d_1.x >= 0.0) && (d_1.y >= 0.0)) && (d_1.z >= 0.0)) && (d_1.x <= 65504.0)) && (d_1.y <= 65504.0)) && (d_1.z <= 65504.0)) && (d_1.x <= _e579)) && (d_1.y <= _e584)) && (d_1.z <= _e589))) {
                known_1 = vec4(d_1, 1.0);
            }
        }
    }
    vec3 _e594 = out_1;
    float _e595 = alpha_1;
    vec3 _e597 = n_1;
    vec4 _e598 = known_1;
    return Lit(vec4(_e594, _e595), _e597, _e598);
}

)",
R"(#endif
#if !defined(NEMI_HW_SHADOW)
Lit planet_light_buf8_(Corner corner_1, Planet planet_1, S5_Frame frame_1, highp sampler2D sun_map_1, highp sampler2D light_map_1, highp sampler2D seen_1, highp sampler2D slopes_1, highp sampler2D page_1, highp sampler2D shade_1) {
    vec3 n_1 = vec3(0.0);
    float hollow_1 = 1.0;
    vec3 paint_1 = vec3(0.0);
    float foam_1 = 0.0;
    vec3 base_1 = vec3(0.0);
    float lit_1 = 1.0;
    vec3 around_1 = vec3(0.0);
    vec3 c_1 = vec3(0.0);
    vec3 out_1 = vec3(0.0);
    float alpha_1 = 1.0;
    vec4 known_1 = vec4(0.0, 0.0, 0.0, -1.0);
    vec2 uv_1 = vec2(0.0);
    bool is_sea_1 = (planet_1.change.w > 0.5);
    vec3 q_1 = (corner_1.place - planet_1.body.xyz);
    vec3 up_1 = normalize(q_1);
    vec3 qx_1 = dFdx(q_1);
    vec3 qy_1 = dFdy(q_1);
    n_1 = normalize(corner_1.n);
    {
        vec4 t_1 = texture(slopes_1, vec2(corner_1.detail_uv));
        n_1 = normalize((planet_1.model * vec4(((t_1.xyz * 2.0) - vec3(1.0)), 0.0)).xyz);
        hollow_1 = mix(1.0, (0.55 + (0.9 * t_1.w)), planet_1.detail.x);
    }
    vec3 _e61 = n_1;
    float steep_1 = (1.0 - dot(_e61, up_1));
    vec3 to_eye_1 = (frame_1.eye.xyz - corner_1.place);
    float distance_1 = length(to_eye_1);
    float seconds_1 = frame_1.eye.w;
    if (is_sea_1) {
        float strength_1 = clamp((1.0 - (distance_1 / 160.0)), 0.3, 1.0);
        vec3 _e79 = shares(up_1);
        vec2 _e82 = slope(q_1.zy, seconds_1, true);
        vec2 _e85 = slope(q_1.xz, seconds_1, true);
        vec2 _e88 = slope(q_1.xy, seconds_1, true);
        vec3 g_1 = (((vec3(0.0, _e82.y, _e82.x) * _e79.x) + (vec3(_e85.x, 0.0, _e85.y) * _e79.y)) + (vec3(_e88.x, _e88.y, 0.0) * _e79.z));
        vec3 _e119 = swell_normal(normalize((up_1 - ((g_1 - (up_1 * dot(g_1, up_1))) * strength_1))), up_1, planet_1.swell, planet_1.swell_size.x, length(q_1));
        n_1 = _e119;
    }
    vec3 _e121 = n_1;
    S6_SunPlace _e123 = sun_place(frame_1, corner_1.place, _e121, false);
    paint_1 = (is_sea_1 ? planet_1.water.xyz : corner_1.colour.xyz);
    {
        vec3 _e131 = paint_1;
        float _e143 = hollow_1;
        paint_1 = (mix(_e131, planet_1.rock.xyz, (smoothstep(planet_1.detail.z, planet_1.detail.w, steep_1) * planet_1.detail.y)) * _e143);
    }
    if (is_sea_1) {
        vec3 shallow_1 = min(((planet_1.water.xyz * vec3(0.55, 1.2, 1.1)) + vec3(0.06, 0.12, 0.1)), vec3(1.0));
        vec3 _e162 = shares(up_1);
        float _e174 = patches(q_1.zy, seconds_1);
        float _e178 = patches(q_1.xz, seconds_1);
        float _e183 = patches(q_1.xy, seconds_1);
        paint_1 = (mix(shallow_1, planet_1.water.xyz, smoothstep(0.0, 2.5, max(-(corner_1.over_sea), 0.0))) * (0.86 + (0.2 * (((_e174 * _e162.x) + (_e178 * _e162.y)) + (_e183 * _e162.z)))));
        vec3 a_1 = abs(up_1);
        vec3 w_1 = (a_1 / vec3(((a_1.x + a_1.y) + a_1.z)));
        vec2 drift_1 = vec2((seconds_1 * 0.21), (-(seconds_1) * 0.17));
        float _e214 = noise(((q_1.zy * 2.3) + drift_1));
        float _e221 = noise(((q_1.xz * 2.3) + drift_1));
        float _e229 = noise(((q_1.xy * 2.3) + drift_1));
        foam_1 = (smoothstep(-0.3, 0.0, corner_1.over_sea) * smoothstep(0.35, 0.75, (((_e214 * w_1.x) + (_e221 * w_1.y)) + (_e229 * w_1.z))));
        vec3 _e237 = paint_1;
        float _e242 = foam_1;
        paint_1 = mix(_e237, vec3(0.88, 0.93, 0.95), (_e242 * 0.8));
    }
    vec3 _e246 = paint_1;
    vec3 _e247 = decode(_e246);
    base_1 = _e247;
    if ((!(is_sea_1) && (planet_1.rock.w > 0.5))) {
        vec3 _e255 = base_1;
        base_1 = mix(_e255, planet_1.rock.xyz, clamp(corner_1.colour.w, 0.0, 1.0));
    }
    vec3 way_1 = normalize(planet_1.sun.xyz);
    vec3 eye_1 = normalize(to_eye_1);
    vec3 _e268 = n_1;
    float facing_1 = max(dot(_e268, way_1), 0.0);
    if (((facing_1 > 0.0) && (planet_1.sun.w > 0.5))) {
        float _e285 = sun_light(frame_1, sun_map_1, _e123, corner_1.position.xy, 0.0, false);
        lit_1 = _e285;
    }
    float _e286 = lit_1;
    float _e288 = cloud_shade_buf7_(corner_1.place);
    lit_1 = (_e286 * _e288);
    float day_1 = mix(planet_1.air.w, 1.0, smoothstep(-0.25, 0.3, dot(up_1, way_1)));
    vec3 _e300 = decode(frame_1.sun_colour.xyz);
    vec3 sun_1 = (_e300 * frame_1.sun.w);
    vec3 _e306 = decode(frame_1.ground.xyz);
    vec3 _e309 = decode(frame_1.sky.xyz);
    vec3 _e310 = n_1;
    around_1 = (mix(_e306, _e309, ((dot(_e310, up_1) * 0.5) + 0.5)) * day_1);
    if ((!(is_sea_1) && (planet_1.baked.x > 0.5))) {
        vec2 uv_2 = ((corner_1.uv * planet_1.baked_place.xy) + planet_1.baked_place.zw);
        vec4 made_1 = texture(page_1, vec2(uv_2));
        around_1 = (made_1.xyz * (made_1.w * planet_1.baked.y));
        if ((planet_1.baked.x > 2.5)) {
            lit_1 = 0.0;
        } else {
            if ((planet_1.baked.x > 1.5)) {
                float _e348 = lit_1;
                vec4 _e349 = texture(shade_1, vec2(uv_2));
                lit_1 = min(_e348, _e349.x);
            }
        }
    }
    float shine_1 = (is_sea_1 ? 0.9 : planet_1.mode.x);
    vec3 _e356 = n_1;
    float glint_1 = (pow(max(dot(_e356, normalize((way_1 + eye_1))), 0.0), (is_sea_1 ? 80.0 : 40.0)) * shine_1);
    vec3 _e367 = n_1;
    float rim_1 = (pow((1.0 - max(dot(_e367, eye_1), 0.0)), 3.0) * 0.25);
    vec3 _e377 = base_1;
    vec3 _e378 = around_1;
    float _e380 = lit_1;
    float _e385 = lit_1;
    vec3 _e388 = around_1;
    vec3 _e390 = base_1;
    c_1 = (((_e377 * (_e378 + ((sun_1 * facing_1) * _e380))) + ((sun_1 * glint_1) * _e385)) + ((_e388 * rim_1) * _e390));
    vec3 _e394 = c_1;
    vec3 _e395 = base_1;
    vec3 _e397 = n_1;
    vec3 _e398 = simple_light_buf6_(light_map_1, corner_1.place, _e397, eye_1, shine_1);
    c_1 = (_e394 + (_e395 * _e398));
    vec3 colour_1 = c_1;
    vec3 _e404 = decode(frame_1.fog.xyz);
    float density_1 = frame_1.fog.w;
    c_1 = mix(colour_1, _e404, (1.0 - exp((-(distance_1) * density_1))));
    float haze_1 = ((1.0 - exp((-(distance_1) * planet_1.mode.w))) * 0.6);
    vec3 _e422 = c_1;
    vec3 _e425 = decode(planet_1.air.xyz);
    c_1 = mix(_e422, (_e425 * day_1), haze_1);
    vec3 _e428 = c_1;
    vec3 _e433 = tone(_e428, (frame_1.sky.w > 0.5));
    vec3 _e434 = encode(_e433);
    out_1 = _e434;
    if (is_sea_1) {
        vec3 _e440 = n_1;
        float _e460 = foam_1;
        alpha_1 = max((mix(planet_1.water.w, 1.0, pow((1.0 - max(dot(_e440, eye_1), 0.0)), 4.0)) * mix(0.35, 1.0, (1.0 - smoothstep(-0.35, 0.0, corner_1.over_sea)))), (_e460 * 0.9));
    }
    if ((planet_1.mode.z > 0.5)) {
        uv_1 = corner_1.uv;
        if ((planet_1.fog_colour.w > 0.5)) {
            vec2 _e480 = uv_1;
            uv_1 = ((floor((_e480 * planet_1.fog.zw)) + vec2(0.5)) / planet_1.fog.zw);
        }
        vec2 _e491 = uv_1;
        vec4 _e492 = texture(seen_1, vec2(_e491));
        float v_1 = _e492.x;
        vec2 _e494 = uv_1;
        vec4 _e502 = covered(v_1, (_e494 * planet_1.fog.zw), corner_1.position.xy, true, planet_1.look);
        vec3 c_2 = out_1;
        S2_Look look_1 = planet_1.look;
        float _e505 = memory(v_1);
        float _e506 = memory(v_1);
        float old_1 = ((v_1 < 0.5) ? max(_e506, (1.0 - (v_1 * 2.0))) : _e505);
        out_1 = mix((mix(c_2, (vec3(dot(c_2, vec3(0.299, 0.587, 0.114))) * look_1.tint.xyz), (old_1 * look_1.grade.x)) * (1.0 - (old_1 * look_1.grade.y))), _e502.xyz, _e502.w);
        float _e537 = alpha_1;
        alpha_1 = mix(_e537, 1.0, _e502.w);
    } else {
        if (!(is_sea_1)) {
            vec3 _e542 = base_1;
            vec3 _e543 = around_1;
            vec3 d_1 = (((_e542 * _e543) * exp((-(distance_1) * frame_1.fog.w))) * (1.0 - haze_1));
            float _e579 = out_1.x;
            float _e584 = out_1.y;
            float _e589 = out_1.z;
            if ((((((((((d_1.x >= 0.0) && (d_1.y >= 0.0)) && (d_1.z >= 0.0)) && (d_1.x <= 65504.0)) && (d_1.y <= 65504.0)) && (d_1.z <= 65504.0)) && (d_1.x <= _e579)) && (d_1.y <= _e584)) && (d_1.z <= _e589))) {
                known_1 = vec4(d_1, 1.0);
            }
        }
    }
    vec3 _e594 = out_1;
    float _e595 = alpha_1;
    vec3 _e597 = n_1;
    vec4 _e598 = known_1;
    return Lit(vec4(_e594, _e595), _e597, _e598);
}

)",
R"(#endif
void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4, _vs2fs_location5, _vs2fs_location6);
    Planet planet_1 = u0;
    S5_Frame _e4 = u1;
    Lit _e24 = planet_light_buf8_(corner_1, planet_1, _e4, tex0, tex1, tex2, tex3, tex4, tex9);
    if (((planet_1.change.w > 0.5) && (corner_1.over_sea > 0.0))) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    _fs2p_location0 = _e24.colour;
    return;
}

)",
R"(#if defined(NEMI_HW_SHADOW)
Lit planet_light_buf8_(Corner corner_1, Planet planet_1, S5_Frame frame_1, highp sampler2DShadow sun_map_1, highp sampler2D light_map_1, highp sampler2D seen_1, highp sampler2D slopes_1, highp sampler2D page_1, highp sampler2D layer_1, highp sampler2D layer_2, highp sampler2D layer_3, highp sampler2D layer_4, highp sampler2D shade_1, highp sampler2D cliff_1) {
    vec3 n_1 = vec3(0.0);
    float hollow_1 = 1.0;
    vec3 paint_1 = vec3(0.0);
    vec3 c_1 = vec3(0.0);
    float foam_1 = 0.0;
    vec3 base_1 = vec3(0.0);
    float lit_1 = 1.0;
    vec3 around_1 = vec3(0.0);
    vec3 c_2 = vec3(0.0);
    vec3 out_1 = vec3(0.0);
    float alpha_1 = 1.0;
    vec4 known_1 = vec4(0.0, 0.0, 0.0, -1.0);
    vec2 uv_1 = vec2(0.0);
    bool is_sea_1 = (planet_1.change.w > 0.5);
    vec3 q_1 = (corner_1.place - planet_1.body.xyz);
    vec3 up_1 = normalize(q_1);
    vec3 qx_1 = dFdx(q_1);
    vec3 qy_1 = dFdy(q_1);
    n_1 = normalize(corner_1.n);
    {
        vec4 t_1 = texture(slopes_1, vec2(corner_1.detail_uv));
        n_1 = normalize((planet_1.model * vec4(((t_1.xyz * 2.0) - vec3(1.0)), 0.0)).xyz);
        hollow_1 = mix(1.0, (0.55 + (0.9 * t_1.w)), planet_1.detail.x);
    }
    vec3 _e61 = n_1;
    float steep_1 = (1.0 - dot(_e61, up_1));
    vec3 to_eye_1 = (frame_1.eye.xyz - corner_1.place);
    float distance_1 = length(to_eye_1);
    float seconds_1 = frame_1.eye.w;
    if (is_sea_1) {
        float strength_1 = clamp((1.0 - (distance_1 / 160.0)), 0.3, 1.0);
        vec3 _e79 = shares(up_1);
        vec2 _e82 = slope(q_1.zy, seconds_1, true);
        vec2 _e85 = slope(q_1.xz, seconds_1, true);
        vec2 _e88 = slope(q_1.xy, seconds_1, true);
        vec3 g_1 = (((vec3(0.0, _e82.y, _e82.x) * _e79.x) + (vec3(_e85.x, 0.0, _e85.y) * _e79.y)) + (vec3(_e88.x, _e88.y, 0.0) * _e79.z));
        vec3 _e119 = swell_normal(normalize((up_1 - ((g_1 - (up_1 * dot(g_1, up_1))) * strength_1))), up_1, planet_1.swell, planet_1.swell_size.x, length(q_1));
        n_1 = _e119;
    }
    vec3 _e121 = n_1;
    S6_SunPlace _e123 = sun_place(frame_1, corner_1.place, _e121, false);
    paint_1 = (is_sea_1 ? planet_1.water.xyz : corner_1.colour.xyz);
    {
        if ((!(is_sea_1) && (planet_1.mode.y > 0.5))) {
            vec3 _e136 = n_1;
            vec3 _e137 = n_1;
            vec3 _e139 = n_1;
            vec3 _e141 = n_1;
            vec3 a_1 = (((_e136 * _e137) * _e139) * _e141);
            Sides s_1 = Sides(q_1, qx_1, qy_1, (a_1 / vec3(((a_1.x + a_1.y) + a_1.z))));
            vec4 w_1 = (corner_1.materials / vec4(max((((corner_1.materials.x + corner_1.materials.y) + corner_1.materials.z) + corner_1.materials.w), 0.0001)));
            if ((w_1.x > 0.002)) {
                vec3 _e173 = c_1;
                vec3 _e177 = three_sides(layer_1, s_1, planet_1.metres.x);
                c_1 = (_e173 + ((w_1.x * _e177) * planet_1.tints[0].xyz));
            }
            if ((w_1.y > 0.002)) {
                vec3 _e187 = c_1;
                vec3 _e191 = three_sides(layer_2, s_1, planet_1.metres.y);
                c_1 = (_e187 + ((w_1.y * _e191) * planet_1.tints[1].xyz));
            }
            if ((w_1.z > 0.002)) {
                vec3 _e201 = c_1;
                vec3 _e205 = three_sides(layer_3, s_1, planet_1.metres.z);
                c_1 = (_e201 + ((w_1.z * _e205) * planet_1.tints[2].xyz));
            }
            if ((w_1.w > 0.002)) {
                vec3 _e215 = c_1;
                vec3 _e219 = three_sides(layer_4, s_1, planet_1.metres.w);
                c_1 = (_e215 + ((w_1.w * _e219) * planet_1.tints[3].xyz));
            }
            float rocky_1 = smoothstep(planet_1.cliff.z, planet_1.cliff.w, steep_1);
            if ((rocky_1 > 0.002)) {
                vec3 _e233 = c_1;
                vec3 _e236 = three_sides(cliff_1, s_1, planet_1.cliff.x);
                c_1 = mix(_e233, (_e236 * planet_1.cliff_tint.xyz), rocky_1);
            }
            vec3 _e243 = c_1;
            paint_1 = mix(corner_1.colour.xyz, _e243, planet_1.cliff.y);
        }
    }
    {
        vec3 _e247 = paint_1;
        float _e259 = hollow_1;
        paint_1 = (mix(_e247, planet_1.rock.xyz, (smoothstep(planet_1.detail.z, planet_1.detail.w, steep_1) * planet_1.detail.y)) * _e259);
    }
    if (is_sea_1) {
        vec3 shallow_1 = min(((planet_1.water.xyz * vec3(0.55, 1.2, 1.1)) + vec3(0.06, 0.12, 0.1)), vec3(1.0));
        vec3 _e278 = shares(up_1);
        float _e290 = patches(q_1.zy, seconds_1);
        float _e294 = patches(q_1.xz, seconds_1);
        float _e299 = patches(q_1.xy, seconds_1);
        paint_1 = (mix(shallow_1, planet_1.water.xyz, smoothstep(0.0, 2.5, max(-(corner_1.over_sea), 0.0))) * (0.86 + (0.2 * (((_e290 * _e278.x) + (_e294 * _e278.y)) + (_e299 * _e278.z)))));
        vec3 a_2 = abs(up_1);
        vec3 w_2 = (a_2 / vec3(((a_2.x + a_2.y) + a_2.z)));
        vec2 drift_1 = vec2((seconds_1 * 0.21), (-(seconds_1) * 0.17));
        float _e330 = noise(((q_1.zy * 2.3) + drift_1));
        float _e337 = noise(((q_1.xz * 2.3) + drift_1));
        float _e345 = noise(((q_1.xy * 2.3) + drift_1));
        foam_1 = (smoothstep(-0.3, 0.0, corner_1.over_sea) * smoothstep(0.35, 0.75, (((_e330 * w_2.x) + (_e337 * w_2.y)) + (_e345 * w_2.z))));
        vec3 _e353 = paint_1;
        float _e358 = foam_1;
        paint_1 = mix(_e353, vec3(0.88, 0.93, 0.95), (_e358 * 0.8));
    }
    vec3 _e362 = paint_1;
    vec3 _e363 = decode(_e362);
    base_1 = _e363;
    if ((!(is_sea_1) && (planet_1.rock.w > 0.5))) {
        vec3 _e371 = base_1;
        base_1 = mix(_e371, planet_1.rock.xyz, clamp(corner_1.colour.w, 0.0, 1.0));
    }
    vec3 way_1 = normalize(planet_1.sun.xyz);
    vec3 eye_1 = normalize(to_eye_1);
    vec3 _e384 = n_1;
    float facing_1 = max(dot(_e384, way_1), 0.0);
    if (((facing_1 > 0.0) && (planet_1.sun.w > 0.5))) {
        float _e401 = sun_light(frame_1, sun_map_1, _e123, corner_1.position.xy, 0.0, false);
        lit_1 = _e401;
    }
    float _e402 = lit_1;
    float _e404 = cloud_shade_buf7_(corner_1.place);
    lit_1 = (_e402 * _e404);
    float day_1 = mix(planet_1.air.w, 1.0, smoothstep(-0.25, 0.3, dot(up_1, way_1)));
    vec3 _e416 = decode(frame_1.sun_colour.xyz);
    vec3 sun_1 = (_e416 * frame_1.sun.w);
    vec3 _e422 = decode(frame_1.ground.xyz);
    vec3 _e425 = decode(frame_1.sky.xyz);
    vec3 _e426 = n_1;
    around_1 = (mix(_e422, _e425, ((dot(_e426, up_1) * 0.5) + 0.5)) * day_1);
    if ((!(is_sea_1) && (planet_1.baked.x > 0.5))) {
        vec2 uv_2 = ((corner_1.uv * planet_1.baked_place.xy) + planet_1.baked_place.zw);
        vec4 made_1 = texture(page_1, vec2(uv_2));
        around_1 = (made_1.xyz * (made_1.w * planet_1.baked.y));
        if ((planet_1.baked.x > 2.5)) {
            lit_1 = 0.0;
        } else {
            if ((planet_1.baked.x > 1.5)) {
                float _e464 = lit_1;
                vec4 _e465 = texture(shade_1, vec2(uv_2));
                lit_1 = min(_e464, _e465.x);
            }
        }
    }
    float shine_1 = (is_sea_1 ? 0.9 : planet_1.mode.x);
    vec3 _e472 = n_1;
    float glint_1 = (pow(max(dot(_e472, normalize((way_1 + eye_1))), 0.0), (is_sea_1 ? 80.0 : 40.0)) * shine_1);
    vec3 _e483 = n_1;
    float rim_1 = (pow((1.0 - max(dot(_e483, eye_1), 0.0)), 3.0) * 0.25);
    vec3 _e493 = base_1;
    vec3 _e494 = around_1;
    float _e496 = lit_1;
    float _e501 = lit_1;
    vec3 _e504 = around_1;
    vec3 _e506 = base_1;
    c_2 = (((_e493 * (_e494 + ((sun_1 * facing_1) * _e496))) + ((sun_1 * glint_1) * _e501)) + ((_e504 * rim_1) * _e506));
    vec3 _e510 = c_2;
    vec3 _e511 = base_1;
    vec3 _e513 = n_1;
    vec3 _e514 = simple_light_buf6_(light_map_1, corner_1.place, _e513, eye_1, shine_1);
    c_2 = (_e510 + (_e511 * _e514));
    vec3 colour_1 = c_2;
    vec3 _e520 = decode(frame_1.fog.xyz);
    float density_1 = frame_1.fog.w;
    c_2 = mix(colour_1, _e520, (1.0 - exp((-(distance_1) * density_1))));
    float haze_1 = ((1.0 - exp((-(distance_1) * planet_1.mode.w))) * 0.6);
    vec3 _e538 = c_2;
    vec3 _e541 = decode(planet_1.air.xyz);
    c_2 = mix(_e538, (_e541 * day_1), haze_1);
    vec3 _e544 = c_2;
    vec3 _e549 = tone(_e544, (frame_1.sky.w > 0.5));
    vec3 _e550 = encode(_e549);
    out_1 = _e550;
    if (is_sea_1) {
        vec3 _e556 = n_1;
        float _e576 = foam_1;
        alpha_1 = max((mix(planet_1.water.w, 1.0, pow((1.0 - max(dot(_e556, eye_1), 0.0)), 4.0)) * mix(0.35, 1.0, (1.0 - smoothstep(-0.35, 0.0, corner_1.over_sea)))), (_e576 * 0.9));
    }
    if ((planet_1.mode.z > 0.5)) {
        uv_1 = corner_1.uv;
        if ((planet_1.fog_colour.w > 0.5)) {
            vec2 _e596 = uv_1;
            uv_1 = ((floor((_e596 * planet_1.fog.zw)) + vec2(0.5)) / planet_1.fog.zw);
        }
        vec2 _e607 = uv_1;
        vec4 _e608 = texture(seen_1, vec2(_e607));
        float v_1 = _e608.x;
        vec2 _e610 = uv_1;
        vec4 _e618 = covered(v_1, (_e610 * planet_1.fog.zw), corner_1.position.xy, true, planet_1.look);
        vec3 c_3 = out_1;
        S2_Look look_1 = planet_1.look;
        float _e621 = memory(v_1);
        float _e622 = memory(v_1);
        float old_1 = ((v_1 < 0.5) ? max(_e622, (1.0 - (v_1 * 2.0))) : _e621);
        out_1 = mix((mix(c_3, (vec3(dot(c_3, vec3(0.299, 0.587, 0.114))) * look_1.tint.xyz), (old_1 * look_1.grade.x)) * (1.0 - (old_1 * look_1.grade.y))), _e618.xyz, _e618.w);
        float _e653 = alpha_1;
        alpha_1 = mix(_e653, 1.0, _e618.w);
    } else {
        if (!(is_sea_1)) {
            vec3 _e658 = base_1;
            vec3 _e659 = around_1;
            vec3 d_1 = (((_e658 * _e659) * exp((-(distance_1) * frame_1.fog.w))) * (1.0 - haze_1));
            float _e695 = out_1.x;
            float _e700 = out_1.y;
            float _e705 = out_1.z;
            if ((((((((((d_1.x >= 0.0) && (d_1.y >= 0.0)) && (d_1.z >= 0.0)) && (d_1.x <= 65504.0)) && (d_1.y <= 65504.0)) && (d_1.z <= 65504.0)) && (d_1.x <= _e695)) && (d_1.y <= _e700)) && (d_1.z <= _e705))) {
                known_1 = vec4(d_1, 1.0);
            }
        }
    }
    vec3 _e710 = out_1;
    float _e711 = alpha_1;
    vec3 _e713 = n_1;
    vec4 _e714 = known_1;
    return Lit(vec4(_e710, _e711), _e713, _e714);
}

)",
R"(#endif
#if !defined(NEMI_HW_SHADOW)
Lit planet_light_buf8_(Corner corner_1, Planet planet_1, S5_Frame frame_1, highp sampler2D sun_map_1, highp sampler2D light_map_1, highp sampler2D seen_1, highp sampler2D slopes_1, highp sampler2D page_1, highp sampler2D layer_1, highp sampler2D layer_2, highp sampler2D layer_3, highp sampler2D layer_4, highp sampler2D shade_1, highp sampler2D cliff_1) {
    vec3 n_1 = vec3(0.0);
    float hollow_1 = 1.0;
    vec3 paint_1 = vec3(0.0);
    vec3 c_1 = vec3(0.0);
    float foam_1 = 0.0;
    vec3 base_1 = vec3(0.0);
    float lit_1 = 1.0;
    vec3 around_1 = vec3(0.0);
    vec3 c_2 = vec3(0.0);
    vec3 out_1 = vec3(0.0);
    float alpha_1 = 1.0;
    vec4 known_1 = vec4(0.0, 0.0, 0.0, -1.0);
    vec2 uv_1 = vec2(0.0);
    bool is_sea_1 = (planet_1.change.w > 0.5);
    vec3 q_1 = (corner_1.place - planet_1.body.xyz);
    vec3 up_1 = normalize(q_1);
    vec3 qx_1 = dFdx(q_1);
    vec3 qy_1 = dFdy(q_1);
    n_1 = normalize(corner_1.n);
    {
        vec4 t_1 = texture(slopes_1, vec2(corner_1.detail_uv));
        n_1 = normalize((planet_1.model * vec4(((t_1.xyz * 2.0) - vec3(1.0)), 0.0)).xyz);
        hollow_1 = mix(1.0, (0.55 + (0.9 * t_1.w)), planet_1.detail.x);
    }
    vec3 _e61 = n_1;
    float steep_1 = (1.0 - dot(_e61, up_1));
    vec3 to_eye_1 = (frame_1.eye.xyz - corner_1.place);
    float distance_1 = length(to_eye_1);
    float seconds_1 = frame_1.eye.w;
    if (is_sea_1) {
        float strength_1 = clamp((1.0 - (distance_1 / 160.0)), 0.3, 1.0);
        vec3 _e79 = shares(up_1);
        vec2 _e82 = slope(q_1.zy, seconds_1, true);
        vec2 _e85 = slope(q_1.xz, seconds_1, true);
        vec2 _e88 = slope(q_1.xy, seconds_1, true);
        vec3 g_1 = (((vec3(0.0, _e82.y, _e82.x) * _e79.x) + (vec3(_e85.x, 0.0, _e85.y) * _e79.y)) + (vec3(_e88.x, _e88.y, 0.0) * _e79.z));
        vec3 _e119 = swell_normal(normalize((up_1 - ((g_1 - (up_1 * dot(g_1, up_1))) * strength_1))), up_1, planet_1.swell, planet_1.swell_size.x, length(q_1));
        n_1 = _e119;
    }
    vec3 _e121 = n_1;
    S6_SunPlace _e123 = sun_place(frame_1, corner_1.place, _e121, false);
    paint_1 = (is_sea_1 ? planet_1.water.xyz : corner_1.colour.xyz);
    {
        if ((!(is_sea_1) && (planet_1.mode.y > 0.5))) {
            vec3 _e136 = n_1;
            vec3 _e137 = n_1;
            vec3 _e139 = n_1;
            vec3 _e141 = n_1;
            vec3 a_1 = (((_e136 * _e137) * _e139) * _e141);
            Sides s_1 = Sides(q_1, qx_1, qy_1, (a_1 / vec3(((a_1.x + a_1.y) + a_1.z))));
            vec4 w_1 = (corner_1.materials / vec4(max((((corner_1.materials.x + corner_1.materials.y) + corner_1.materials.z) + corner_1.materials.w), 0.0001)));
            if ((w_1.x > 0.002)) {
                vec3 _e173 = c_1;
                vec3 _e177 = three_sides(layer_1, s_1, planet_1.metres.x);
                c_1 = (_e173 + ((w_1.x * _e177) * planet_1.tints[0].xyz));
            }
            if ((w_1.y > 0.002)) {
                vec3 _e187 = c_1;
                vec3 _e191 = three_sides(layer_2, s_1, planet_1.metres.y);
                c_1 = (_e187 + ((w_1.y * _e191) * planet_1.tints[1].xyz));
            }
            if ((w_1.z > 0.002)) {
                vec3 _e201 = c_1;
                vec3 _e205 = three_sides(layer_3, s_1, planet_1.metres.z);
                c_1 = (_e201 + ((w_1.z * _e205) * planet_1.tints[2].xyz));
            }
            if ((w_1.w > 0.002)) {
                vec3 _e215 = c_1;
                vec3 _e219 = three_sides(layer_4, s_1, planet_1.metres.w);
                c_1 = (_e215 + ((w_1.w * _e219) * planet_1.tints[3].xyz));
            }
            float rocky_1 = smoothstep(planet_1.cliff.z, planet_1.cliff.w, steep_1);
            if ((rocky_1 > 0.002)) {
                vec3 _e233 = c_1;
                vec3 _e236 = three_sides(cliff_1, s_1, planet_1.cliff.x);
                c_1 = mix(_e233, (_e236 * planet_1.cliff_tint.xyz), rocky_1);
            }
            vec3 _e243 = c_1;
            paint_1 = mix(corner_1.colour.xyz, _e243, planet_1.cliff.y);
        }
    }
    {
        vec3 _e247 = paint_1;
        float _e259 = hollow_1;
        paint_1 = (mix(_e247, planet_1.rock.xyz, (smoothstep(planet_1.detail.z, planet_1.detail.w, steep_1) * planet_1.detail.y)) * _e259);
    }
    if (is_sea_1) {
        vec3 shallow_1 = min(((planet_1.water.xyz * vec3(0.55, 1.2, 1.1)) + vec3(0.06, 0.12, 0.1)), vec3(1.0));
        vec3 _e278 = shares(up_1);
        float _e290 = patches(q_1.zy, seconds_1);
        float _e294 = patches(q_1.xz, seconds_1);
        float _e299 = patches(q_1.xy, seconds_1);
        paint_1 = (mix(shallow_1, planet_1.water.xyz, smoothstep(0.0, 2.5, max(-(corner_1.over_sea), 0.0))) * (0.86 + (0.2 * (((_e290 * _e278.x) + (_e294 * _e278.y)) + (_e299 * _e278.z)))));
        vec3 a_2 = abs(up_1);
        vec3 w_2 = (a_2 / vec3(((a_2.x + a_2.y) + a_2.z)));
        vec2 drift_1 = vec2((seconds_1 * 0.21), (-(seconds_1) * 0.17));
        float _e330 = noise(((q_1.zy * 2.3) + drift_1));
        float _e337 = noise(((q_1.xz * 2.3) + drift_1));
        float _e345 = noise(((q_1.xy * 2.3) + drift_1));
        foam_1 = (smoothstep(-0.3, 0.0, corner_1.over_sea) * smoothstep(0.35, 0.75, (((_e330 * w_2.x) + (_e337 * w_2.y)) + (_e345 * w_2.z))));
        vec3 _e353 = paint_1;
        float _e358 = foam_1;
        paint_1 = mix(_e353, vec3(0.88, 0.93, 0.95), (_e358 * 0.8));
    }
    vec3 _e362 = paint_1;
    vec3 _e363 = decode(_e362);
    base_1 = _e363;
    if ((!(is_sea_1) && (planet_1.rock.w > 0.5))) {
        vec3 _e371 = base_1;
        base_1 = mix(_e371, planet_1.rock.xyz, clamp(corner_1.colour.w, 0.0, 1.0));
    }
    vec3 way_1 = normalize(planet_1.sun.xyz);
    vec3 eye_1 = normalize(to_eye_1);
    vec3 _e384 = n_1;
    float facing_1 = max(dot(_e384, way_1), 0.0);
    if (((facing_1 > 0.0) && (planet_1.sun.w > 0.5))) {
        float _e401 = sun_light(frame_1, sun_map_1, _e123, corner_1.position.xy, 0.0, false);
        lit_1 = _e401;
    }
    float _e402 = lit_1;
    float _e404 = cloud_shade_buf7_(corner_1.place);
    lit_1 = (_e402 * _e404);
    float day_1 = mix(planet_1.air.w, 1.0, smoothstep(-0.25, 0.3, dot(up_1, way_1)));
    vec3 _e416 = decode(frame_1.sun_colour.xyz);
    vec3 sun_1 = (_e416 * frame_1.sun.w);
    vec3 _e422 = decode(frame_1.ground.xyz);
    vec3 _e425 = decode(frame_1.sky.xyz);
    vec3 _e426 = n_1;
    around_1 = (mix(_e422, _e425, ((dot(_e426, up_1) * 0.5) + 0.5)) * day_1);
    if ((!(is_sea_1) && (planet_1.baked.x > 0.5))) {
        vec2 uv_2 = ((corner_1.uv * planet_1.baked_place.xy) + planet_1.baked_place.zw);
        vec4 made_1 = texture(page_1, vec2(uv_2));
        around_1 = (made_1.xyz * (made_1.w * planet_1.baked.y));
        if ((planet_1.baked.x > 2.5)) {
            lit_1 = 0.0;
        } else {
            if ((planet_1.baked.x > 1.5)) {
                float _e464 = lit_1;
                vec4 _e465 = texture(shade_1, vec2(uv_2));
                lit_1 = min(_e464, _e465.x);
            }
        }
    }
    float shine_1 = (is_sea_1 ? 0.9 : planet_1.mode.x);
    vec3 _e472 = n_1;
    float glint_1 = (pow(max(dot(_e472, normalize((way_1 + eye_1))), 0.0), (is_sea_1 ? 80.0 : 40.0)) * shine_1);
    vec3 _e483 = n_1;
    float rim_1 = (pow((1.0 - max(dot(_e483, eye_1), 0.0)), 3.0) * 0.25);
    vec3 _e493 = base_1;
    vec3 _e494 = around_1;
    float _e496 = lit_1;
    float _e501 = lit_1;
    vec3 _e504 = around_1;
    vec3 _e506 = base_1;
    c_2 = (((_e493 * (_e494 + ((sun_1 * facing_1) * _e496))) + ((sun_1 * glint_1) * _e501)) + ((_e504 * rim_1) * _e506));
    vec3 _e510 = c_2;
    vec3 _e511 = base_1;
    vec3 _e513 = n_1;
    vec3 _e514 = simple_light_buf6_(light_map_1, corner_1.place, _e513, eye_1, shine_1);
    c_2 = (_e510 + (_e511 * _e514));
    vec3 colour_1 = c_2;
    vec3 _e520 = decode(frame_1.fog.xyz);
    float density_1 = frame_1.fog.w;
    c_2 = mix(colour_1, _e520, (1.0 - exp((-(distance_1) * density_1))));
    float haze_1 = ((1.0 - exp((-(distance_1) * planet_1.mode.w))) * 0.6);
    vec3 _e538 = c_2;
    vec3 _e541 = decode(planet_1.air.xyz);
    c_2 = mix(_e538, (_e541 * day_1), haze_1);
    vec3 _e544 = c_2;
    vec3 _e549 = tone(_e544, (frame_1.sky.w > 0.5));
    vec3 _e550 = encode(_e549);
    out_1 = _e550;
    if (is_sea_1) {
        vec3 _e556 = n_1;
        float _e576 = foam_1;
        alpha_1 = max((mix(planet_1.water.w, 1.0, pow((1.0 - max(dot(_e556, eye_1), 0.0)), 4.0)) * mix(0.35, 1.0, (1.0 - smoothstep(-0.35, 0.0, corner_1.over_sea)))), (_e576 * 0.9));
    }
    if ((planet_1.mode.z > 0.5)) {
        uv_1 = corner_1.uv;
        if ((planet_1.fog_colour.w > 0.5)) {
            vec2 _e596 = uv_1;
            uv_1 = ((floor((_e596 * planet_1.fog.zw)) + vec2(0.5)) / planet_1.fog.zw);
        }
        vec2 _e607 = uv_1;
        vec4 _e608 = texture(seen_1, vec2(_e607));
        float v_1 = _e608.x;
        vec2 _e610 = uv_1;
        vec4 _e618 = covered(v_1, (_e610 * planet_1.fog.zw), corner_1.position.xy, true, planet_1.look);
        vec3 c_3 = out_1;
        S2_Look look_1 = planet_1.look;
        float _e621 = memory(v_1);
        float _e622 = memory(v_1);
        float old_1 = ((v_1 < 0.5) ? max(_e622, (1.0 - (v_1 * 2.0))) : _e621);
        out_1 = mix((mix(c_3, (vec3(dot(c_3, vec3(0.299, 0.587, 0.114))) * look_1.tint.xyz), (old_1 * look_1.grade.x)) * (1.0 - (old_1 * look_1.grade.y))), _e618.xyz, _e618.w);
        float _e653 = alpha_1;
        alpha_1 = mix(_e653, 1.0, _e618.w);
    } else {
        if (!(is_sea_1)) {
            vec3 _e658 = base_1;
            vec3 _e659 = around_1;
            vec3 d_1 = (((_e658 * _e659) * exp((-(distance_1) * frame_1.fog.w))) * (1.0 - haze_1));
            float _e695 = out_1.x;
            float _e700 = out_1.y;
            float _e705 = out_1.z;
            if ((((((((((d_1.x >= 0.0) && (d_1.y >= 0.0)) && (d_1.z >= 0.0)) && (d_1.x <= 65504.0)) && (d_1.y <= 65504.0)) && (d_1.z <= 65504.0)) && (d_1.x <= _e695)) && (d_1.y <= _e700)) && (d_1.z <= _e705))) {
                known_1 = vec4(d_1, 1.0);
            }
        }
    }
    vec3 _e710 = out_1;
    float _e711 = alpha_1;
    vec3 _e713 = n_1;
    vec4 _e714 = known_1;
    return Lit(vec4(_e710, _e711), _e713, _e714);
}

)",
R"(#endif
void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4, _vs2fs_location5, _vs2fs_location6);
    Planet planet_1 = u0;
    S5_Frame _e4 = u1;
    Lit _e24 = planet_light_buf8_(corner_1, planet_1, _e4, tex0, tex1, tex2, tex3, tex4, tex5, tex6, tex7, tex8, tex9, tex13);
    if (((planet_1.change.w > 0.5) && (corner_1.over_sea > 0.0))) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    _fs2p_location0 = _e24.colour;
    return;
}

)",
NEMI_COMPUTE_GLSL(R"(struct Replay {
    vec4 colour;
    vec4 surface;
    vec4 around;
};

)"),
NEMI_COMPUTE_GLSL(R"(uniform highp sampler2D tex0;

)"),
NEMI_COMPUTE_GLSL(R"(uniform highp sampler2D tex1;

)"),
NEMI_COMPUTE_GLSL(R"(smooth in vec3 _vs2fs_location0;
smooth in vec3 _vs2fs_location1;
smooth in vec4 _vs2fs_location2;
smooth in vec2 _vs2fs_location3;
smooth in vec4 _vs2fs_location4;
smooth in vec2 _vs2fs_location5;
smooth in float _vs2fs_location6;
layout(location = 0) out vec4 _fs2p_location0;
layout(location = 1) out vec4 _fs2p_location1;
layout(location = 2) out vec4 _fs2p_location2;

)"),
NEMI_COMPUTE_GLSL(R"(#endif
float sun_depth(highp sampler2D sun_map_1, vec2 uv_1) {
    ivec2 all_1 = ivec2(uvec2(textureSize(sun_map_1, 0).xy));
    vec4 _e18 = texelFetch(sun_map_1, min(max(ivec2(ivec2(floor((uv_1 * vec2(vec2(all_1)))))), ivec2(0)), (all_1 - ivec2(1))), 0);
    return _e18.x;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 disk(int i_1) {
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

)"),
NEMI_COMPUTE_GLSL(R"(vec2 before_surface(highp sampler2D sun_map_1, vec2 uv_1, float depth_1, vec2 slope_var_1) {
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
            float gap_1 = ((depth_1 + dot(slope_var_1, (tap_1 - uv_1))) - _e50);
            float hidden_1 = smoothstep(0.0, max(2e-6, (0.25 * dot(abs(slope_var_1), (vec2(1.0) / all_1)))), gap_1);
            vec2 _e63 = sums_1;
            sums_1 = (_e63 + (((weight_1.x * weight_1.y) * hidden_1) * vec2(max(gap_1, 0.0), 1.0)));
        }
    }
    vec2 _e77 = sums_1;
    return _e77;
}

)"),
NEMI_COMPUTE_GLSL(R"(#if !defined(NEMI_NO_LIGHT_GRID)
#if !defined(NEMI_NO_LIGHT_GRID)
vec4 number(highp sampler2D light_map_1, int width_1, int i_1) {
    vec4 _e7 = texelFetch(light_map_1, ivec2((i_1 - width_1 * (i_1 / width_1)), (i_1 / width_1)), 0);
    return _e7;
}
#endif

)"),
NEMI_COMPUTE_GLSL(R"(#if NEMI_HDR
#if NEMI_HDR
vec2 on_octahedron(vec3 n_1) {
    vec2 p_1 = (n_1.xy / vec2(max(((abs(n_1.x) + abs(n_1.y)) + abs(n_1.z)), 1e-8)));
    if ((n_1.z >= 0.0)) {
        return p_1;
    }
    return ((vec2(1.0) - abs(p_1.yx)) * vec2(((p_1.x >= 0.0) ? 1.0 : -1.0), ((p_1.y >= 0.0) ? 1.0 : -1.0)));
}
#endif

)"),
NEMI_COMPUTE_GLSL(R"(#endif
S3_Near near_lamp_buf0_res(int i_1, vec3 place_1) {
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
    return S3_Near(way_1, _e53, sqrt(square_1));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 map_uv_buf1_res(vec2 place_1) {
    vec4 _e3 = u2[0];
    float _e9 = u2[0].z;
    vec2 uv_1 = ((place_1 - _e3.xy) * _e9);
    float _e19 = u2[1].z;
    return vec2(uv_1.x, ((_e19 > 0.5) ? (1.0 - uv_1.y) : uv_1.y));
}

)"),
NEMI_COMPUTE_GLSL(R"(#if defined(NEMI_NO_LIGHT_GRID)
S3_Lit grid_light_buf4_res(vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    {
        return S3_Lit(vec3(0.0), vec3(0.0), 1.0);
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(bool has_grid_buf5_res() {
    {
        return false;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 simple_light_buf6_res(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float shine_1) {
    vec3 c_1 = vec3(0.0);
    int i_1 = 0;
    bool _e6 = has_grid_buf5_res();
    if (_e6) {
        S3_Lit _e9 = grid_light_buf4_res(place_1, n_1, eye_1, 0.5, 1.0);
        return (_e9.diffuse + (_e9.shine * shine_1));
    }
    float _e20 = u2[0].w;
    if ((_e20 > 0.5)) {
        vec2 _e24 = map_uv_buf1_res(place_1.xz);
        vec2 edge_1 = min(_e24, (vec2(1.0) - _e24));
        vec4 _e30 = textureLod(light_map_1, vec2(_e24), 0.0);
        float _e35 = u2[1].y;
        vec3 m_1 = (_e30.xyz * (_e35 * clamp((min(edge_1.x, edge_1.y) * 7.0), 0.0, 1.0)));
        c_1 = (m_1 * (0.4 + (0.3 * max(n_1.y, 0.0))));
        if ((shine_1 > 0.6)) {
            vec4 clouds_var_1 = u2[2];
            float wave_var_1 = ((sin(((place_1.x * 3.1) + (clouds_var_1.x * 9.0))) * sin(((place_1.z * 2.7) - (clouds_var_1.y * 7.0)))) + (0.6 * sin((((place_1.x + place_1.z) * 4.7) - (clouds_var_1.x * 13.0)))));
            vec3 _e89 = c_1;
            c_1 = (_e89 + (m_1 * (shine_1 * (0.25 + ((0.35 * wave_var_1) * wave_var_1)))));
        }
    }
    float _e101 = u2[1].x;
    int i_end_1 = min(int(_e101), 8);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e142 = i_1;
            i_1 = (_e142 + 1);
        }
        loop_init_1 = false;
        int _e107 = i_1;
        if ((_e107 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e109 = i_1;
            S3_Near _e110 = near_lamp_buf0_res(_e109, place_1);
            float part_1 = ((max(dot(n_1, _e110.way), 0.0) - 0.5) * 0.6);
            vec3 _e119 = c_1;
            int _e121 = i_1;
            vec4 _e125 = u2[(13 + _e121)];
            c_1 = (_e119 + (_e125.xyz * (_e110.fade * (part_1 + (pow(max(dot(n_1, normalize((_e110.way + eye_1))), 0.0), 40.0) * shine_1)))));
        }
    }
    vec3 _e144 = c_1;
    return max(_e144, vec3(0.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(#endif
#if !defined(NEMI_NO_LIGHT_GRID)
S3_GridLamp grid_lamp_buf2_res(highp sampler2D light_map_1, int width_1, int at_1, vec3 place_1, vec3 n_1, bool inside_1, int taps_1) {
    S3_GridLamp lamp_1 = S3_GridLamp(vec3(0.0), vec3(0.0), 0.0, 0.0);
    float emits_1 = 1.0;
    lamp_1 = S3_GridLamp(vec3(0.0), n_1, 0.0, 1.0);
    vec4 _e13 = number(light_map_1, width_1, at_1);
    vec3 delta_1 = (_e13.xyz - place_1);
    float square_1 = dot(delta_1, delta_1);
    if ((square_1 >= (_e13.w * _e13.w))) {
        S3_GridLamp _e21 = lamp_1;
        return _e21;
    }
    vec3 way_1 = (delta_1 * (1.0 / sqrt(max(square_1, 1e-6))));
    float facing_1 = dot(n_1, way_1);
    if ((!(inside_1) && (facing_1 <= 0.0))) {
        S3_GridLamp _e33 = lamp_1;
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
        S3_GridLamp _e67 = lamp_1;
        return _e67;
    }
    float _e79 = cube_shadow(light_map_1, width_1, int(_e42.w), -(delta_1), ((facing_1 < 0.0) ? -(n_1) : n_1), (inside_1 ? max(abs(facing_1), 0.05) : facing_1), taps_1);
    vec4 _e84 = u2[23];
    float _e93 = emits_1;
    lamp_1.light = ((((_e42.xyz * _e84.xyz) * ((fade_1 * fade_1) / (1.0 + square_1))) * _e79) * _e93);
    lamp_1.way = way_1;
    lamp_1.facing = facing_1;
    S3_GridLamp _e97 = lamp_1;
    return _e97;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 bounced_buf3_res(highp sampler2D light_map_1, vec3 place_1, vec3 n_1) {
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

)"),
NEMI_COMPUTE_GLSL(R"(S3_Lit grid_light_buf4_res(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    S3_Lit lit_1 = S3_Lit(vec3(0.0), vec3(0.0), 0.0);
    int i_1 = 0;
    vec4 _e7 = bounced_buf3_res(light_map_1, place_1, n_1);
    lit_1 = S3_Lit((_e7.xyz * bounce_1), vec3(0.0), _e7.w);
    vec4 _e17 = u2[21];
    float _e23 = u2[21].w;
    vec3 cell_1 = floor(((place_1 - _e17.xyz) * _e23));
    vec4 _e28 = u2[22];
    bool _e30 = inside_grid(cell_1, _e28.xyz);
    if (!(_e30)) {
        S3_Lit _e32 = lit_1;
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
            S3_GridLamp _e66 = grid_lamp_buf2_res(light_map_1, width_1, (int(_e43.x) + (_e60 * 2)), place_1, n_1, false, 6);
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
    S3_Lit _e108 = lit_1;
    return _e108;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool has_grid_buf5_res() {
#if defined(NEMI_MOBILE_SINGLE_COMPARE)
    {
        return false;
    }
#endif
    float _e6 = u2[22].x;
    return (_e6 > 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 simple_light_buf6_res(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float shine_1) {
    vec3 c_1 = vec3(0.0);
    int i_1 = 0;
    bool _e6 = has_grid_buf5_res();
    if (_e6) {
        S3_Lit _e9 = grid_light_buf4_res(light_map_1, place_1, n_1, eye_1, 0.5, 1.0);
        return (_e9.diffuse + (_e9.shine * shine_1));
    }
    float _e20 = u2[0].w;
    if ((_e20 > 0.5)) {
        vec2 _e24 = map_uv_buf1_res(place_1.xz);
        vec2 edge_1 = min(_e24, (vec2(1.0) - _e24));
        vec4 _e30 = textureLod(light_map_1, vec2(_e24), 0.0);
        float _e35 = u2[1].y;
        vec3 m_1 = (_e30.xyz * (_e35 * clamp((min(edge_1.x, edge_1.y) * 7.0), 0.0, 1.0)));
        c_1 = (m_1 * (0.4 + (0.3 * max(n_1.y, 0.0))));
        if ((shine_1 > 0.6)) {
            vec4 clouds_var_1 = u2[2];
            float wave_var_1 = ((sin(((place_1.x * 3.1) + (clouds_var_1.x * 9.0))) * sin(((place_1.z * 2.7) - (clouds_var_1.y * 7.0)))) + (0.6 * sin((((place_1.x + place_1.z) * 4.7) - (clouds_var_1.x * 13.0)))));
            vec3 _e89 = c_1;
            c_1 = (_e89 + (m_1 * (shine_1 * (0.25 + ((0.35 * wave_var_1) * wave_var_1)))));
        }
    }
    float _e101 = u2[1].x;
    int i_end_1 = min(int(_e101), 8);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e142 = i_1;
            i_1 = (_e142 + 1);
        }
        loop_init_1 = false;
        int _e107 = i_1;
        if ((_e107 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e109 = i_1;
            S3_Near _e110 = near_lamp_buf0_res(_e109, place_1);
            float part_1 = ((max(dot(n_1, _e110.way), 0.0) - 0.5) * 0.6);
            vec3 _e119 = c_1;
            int _e121 = i_1;
            vec4 _e125 = u2[(13 + _e121)];
            c_1 = (_e119 + (_e125.xyz * (_e110.fade * (part_1 + (pow(max(dot(n_1, normalize((_e110.way + eye_1))), 0.0), 40.0) * shine_1)))));
        }
    }
    vec3 _e144 = c_1;
    return max(_e144, vec3(0.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(#endif
float cloud_shade_buf7_res(vec3 place_1) {
    float much_1 = u2[3].x;
    if ((much_1 <= 0.0)) {
        return 1.0;
    }
    vec4 clouds_var_1 = u2[2];
    vec2 q_1 = ((place_1.xz * clouds_var_1.z) + clouds_var_1.xy);
    float v_1 = ((((sin(q_1.x) * sin((q_1.y * 1.31))) + ((0.6 * sin((((q_1.x * 2.13) + (q_1.y * 1.71)) + 1.7))) * sin(((q_1.y * 2.37) - (q_1.x * 0.93))))) * 0.4) + 0.5);
    return (1.0 - (smoothstep((1.0 - clouds_var_1.w), (1.25 - clouds_var_1.w), v_1) * much_1));
}

)"),
NEMI_COMPUTE_GLSL(R"(Lit planet_light_buf8_res(Corner corner_1, Planet planet_1, S5_Frame frame_1, highp sampler2D sun_map_1, highp sampler2D light_map_1, highp sampler2D seen_1, highp sampler2D page_1, highp sampler2D shade_1) {
    vec3 n_1 = vec3(0.0);
    float hollow_1 = 1.0;
    vec3 paint_1 = vec3(0.0);
    float foam_1 = 0.0;
    vec3 base_1 = vec3(0.0);
    float lit_1 = 1.0;
    vec3 around_1 = vec3(0.0);
    vec3 c_1 = vec3(0.0);
    vec3 out_1 = vec3(0.0);
    float alpha_1 = 1.0;
    vec4 known_1 = vec4(0.0, 0.0, 0.0, -1.0);
    vec2 uv_1 = vec2(0.0);
    bool is_sea_1 = (planet_1.change.w > 0.5);
    vec3 q_1 = (corner_1.place - planet_1.body.xyz);
    vec3 up_1 = normalize(q_1);
    vec3 qx_1 = dFdx(q_1);
    vec3 qy_1 = dFdy(q_1);
    n_1 = normalize(corner_1.n);
    vec3 _e38 = n_1;
    float steep_1 = (1.0 - dot(_e38, up_1));
    vec3 to_eye_1 = (frame_1.eye.xyz - corner_1.place);
    float distance_1 = length(to_eye_1);
    float seconds_1 = frame_1.eye.w;
    if (is_sea_1) {
        float strength_1 = clamp((1.0 - (distance_1 / 160.0)), 0.3, 1.0);
        vec3 _e56 = shares(up_1);
        vec2 _e59 = slope(q_1.zy, seconds_1, true);
        vec2 _e62 = slope(q_1.xz, seconds_1, true);
        vec2 _e65 = slope(q_1.xy, seconds_1, true);
        vec3 g_1 = (((vec3(0.0, _e59.y, _e59.x) * _e56.x) + (vec3(_e62.x, 0.0, _e62.y) * _e56.y)) + (vec3(_e65.x, _e65.y, 0.0) * _e56.z));
        vec3 _e96 = swell_normal(normalize((up_1 - ((g_1 - (up_1 * dot(g_1, up_1))) * strength_1))), up_1, planet_1.swell, planet_1.swell_size.x, length(q_1));
        n_1 = _e96;
    }
    vec3 _e98 = n_1;
    S6_SunPlace _e100 = sun_place(frame_1, corner_1.place, _e98, false);
    paint_1 = (is_sea_1 ? planet_1.water.xyz : corner_1.colour.xyz);
    if (is_sea_1) {
        vec3 shallow_1 = min(((planet_1.water.xyz * vec3(0.55, 1.2, 1.1)) + vec3(0.06, 0.12, 0.1)), vec3(1.0));
        vec3 _e126 = shares(up_1);
        float _e138 = patches(q_1.zy, seconds_1);
        float _e142 = patches(q_1.xz, seconds_1);
        float _e147 = patches(q_1.xy, seconds_1);
        paint_1 = (mix(shallow_1, planet_1.water.xyz, smoothstep(0.0, 2.5, max(-(corner_1.over_sea), 0.0))) * (0.86 + (0.2 * (((_e138 * _e126.x) + (_e142 * _e126.y)) + (_e147 * _e126.z)))));
        vec3 a_1 = abs(up_1);
        vec3 w_1 = (a_1 / vec3(((a_1.x + a_1.y) + a_1.z)));
        vec2 drift_1 = vec2((seconds_1 * 0.21), (-(seconds_1) * 0.17));
        float _e178 = noise(((q_1.zy * 2.3) + drift_1));
        float _e185 = noise(((q_1.xz * 2.3) + drift_1));
        float _e193 = noise(((q_1.xy * 2.3) + drift_1));
        foam_1 = (smoothstep(-0.3, 0.0, corner_1.over_sea) * smoothstep(0.35, 0.75, (((_e178 * w_1.x) + (_e185 * w_1.y)) + (_e193 * w_1.z))));
        vec3 _e201 = paint_1;
        float _e206 = foam_1;
        paint_1 = mix(_e201, vec3(0.88, 0.93, 0.95), (_e206 * 0.8));
    }
    vec3 _e210 = paint_1;
    vec3 _e211 = decode(_e210);
    base_1 = _e211;
    if ((!(is_sea_1) && (planet_1.rock.w > 0.5))) {
        vec3 _e219 = base_1;
        base_1 = mix(_e219, planet_1.rock.xyz, clamp(corner_1.colour.w, 0.0, 1.0));
    }
    vec3 way_1 = normalize(planet_1.sun.xyz);
    vec3 eye_1 = normalize(to_eye_1);
    vec3 _e232 = n_1;
    float facing_1 = max(dot(_e232, way_1), 0.0);
    if (((facing_1 > 0.0) && (planet_1.sun.w > 0.5))) {
        float _e249 = sun_light(frame_1, sun_map_1, _e100, corner_1.position.xy, 0.0, false);
        lit_1 = _e249;
    }
    float _e250 = lit_1;
    float _e252 = cloud_shade_buf7_res(corner_1.place);
    lit_1 = (_e250 * _e252);
    float day_1 = mix(planet_1.air.w, 1.0, smoothstep(-0.25, 0.3, dot(up_1, way_1)));
    vec3 _e264 = decode(frame_1.sun_colour.xyz);
    vec3 sun_1 = (_e264 * frame_1.sun.w);
    vec3 _e270 = decode(frame_1.ground.xyz);
    vec3 _e273 = decode(frame_1.sky.xyz);
    vec3 _e274 = n_1;
    around_1 = (mix(_e270, _e273, ((dot(_e274, up_1) * 0.5) + 0.5)) * day_1);
    if ((!(is_sea_1) && (planet_1.baked.x > 0.5))) {
        vec2 uv_2 = ((corner_1.uv * planet_1.baked_place.xy) + planet_1.baked_place.zw);
        vec4 made_1 = texture(page_1, vec2(uv_2));
        around_1 = (made_1.xyz * (made_1.w * planet_1.baked.y));
        if ((planet_1.baked.x > 2.5)) {
            lit_1 = 0.0;
        } else {
            if ((planet_1.baked.x > 1.5)) {
                float _e312 = lit_1;
                vec4 _e313 = texture(shade_1, vec2(uv_2));
                lit_1 = min(_e312, _e313.x);
            }
        }
    }
    float shine_1 = (is_sea_1 ? 0.9 : planet_1.mode.x);
    vec3 _e320 = n_1;
    float glint_1 = (pow(max(dot(_e320, normalize((way_1 + eye_1))), 0.0), (is_sea_1 ? 80.0 : 40.0)) * shine_1);
    vec3 _e331 = n_1;
    float rim_1 = (pow((1.0 - max(dot(_e331, eye_1), 0.0)), 3.0) * 0.25);
    vec3 _e341 = base_1;
    vec3 _e342 = around_1;
    float _e344 = lit_1;
    float _e349 = lit_1;
    vec3 _e352 = around_1;
    vec3 _e354 = base_1;
    c_1 = (((_e341 * (_e342 + ((sun_1 * facing_1) * _e344))) + ((sun_1 * glint_1) * _e349)) + ((_e352 * rim_1) * _e354));
    vec3 _e358 = c_1;
    vec3 _e359 = base_1;
    vec3 _e361 = n_1;
    vec3 _e362 = simple_light_buf6_res(light_map_1, corner_1.place, _e361, eye_1, shine_1);
    c_1 = (_e358 + (_e359 * _e362));
    vec3 colour_1 = c_1;
    vec3 _e368 = decode(frame_1.fog.xyz);
    float density_1 = frame_1.fog.w;
    c_1 = mix(colour_1, _e368, (1.0 - exp((-(distance_1) * density_1))));
    float haze_1 = ((1.0 - exp((-(distance_1) * planet_1.mode.w))) * 0.6);
    vec3 _e386 = c_1;
    vec3 _e389 = decode(planet_1.air.xyz);
    c_1 = mix(_e386, (_e389 * day_1), haze_1);
    vec3 _e392 = c_1;
    vec3 _e397 = tone(_e392, (frame_1.sky.w > 0.5));
    vec3 _e398 = encode(_e397);
    out_1 = _e398;
    if (is_sea_1) {
        vec3 _e404 = n_1;
        float _e424 = foam_1;
        alpha_1 = max((mix(planet_1.water.w, 1.0, pow((1.0 - max(dot(_e404, eye_1), 0.0)), 4.0)) * mix(0.35, 1.0, (1.0 - smoothstep(-0.35, 0.0, corner_1.over_sea)))), (_e424 * 0.9));
    }
    if ((planet_1.mode.z > 0.5)) {
        uv_1 = corner_1.uv;
        if ((planet_1.fog_colour.w > 0.5)) {
            vec2 _e444 = uv_1;
            uv_1 = ((floor((_e444 * planet_1.fog.zw)) + vec2(0.5)) / planet_1.fog.zw);
        }
        vec2 _e455 = uv_1;
        vec4 _e456 = texture(seen_1, vec2(_e455));
        float v_1 = _e456.x;
        vec2 _e458 = uv_1;
        vec4 _e466 = covered(v_1, (_e458 * planet_1.fog.zw), corner_1.position.xy, true, planet_1.look);
        vec3 c_2 = out_1;
        S2_Look look_1 = planet_1.look;
        float _e469 = memory(v_1);
        float _e470 = memory(v_1);
        float old_1 = ((v_1 < 0.5) ? max(_e470, (1.0 - (v_1 * 2.0))) : _e469);
        out_1 = mix((mix(c_2, (vec3(dot(c_2, vec3(0.299, 0.587, 0.114))) * look_1.tint.xyz), (old_1 * look_1.grade.x)) * (1.0 - (old_1 * look_1.grade.y))), _e466.xyz, _e466.w);
        float _e501 = alpha_1;
        alpha_1 = mix(_e501, 1.0, _e466.w);
    } else {
        if (!(is_sea_1)) {
            vec3 _e506 = base_1;
            vec3 _e507 = around_1;
            vec3 d_1 = (((_e506 * _e507) * exp((-(distance_1) * frame_1.fog.w))) * (1.0 - haze_1));
            float _e543 = out_1.x;
            float _e548 = out_1.y;
            float _e553 = out_1.z;
            if ((((((((((d_1.x >= 0.0) && (d_1.y >= 0.0)) && (d_1.z >= 0.0)) && (d_1.x <= 65504.0)) && (d_1.y <= 65504.0)) && (d_1.z <= 65504.0)) && (d_1.x <= _e543)) && (d_1.y <= _e548)) && (d_1.z <= _e553))) {
                known_1 = vec4(d_1, 1.0);
            }
        }
    }
    vec3 _e558 = out_1;
    float _e559 = alpha_1;
    vec3 _e561 = n_1;
    vec4 _e562 = known_1;
    return Lit(vec4(_e558, _e559), _e561, _e562);
}

)"),
NEMI_COMPUTE_GLSL(R"(#if NEMI_HDR
void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4, _vs2fs_location5, _vs2fs_location6);
    Planet planet_1 = u0;
    S5_Frame _e4 = u1;
    Lit _e24 = planet_light_buf8_res(corner_1, planet_1, _e4, tex0, tex1, tex2, tex4, tex9);
    if (((planet_1.change.w > 0.5) && (corner_1.over_sea > 0.0))) {
        {
            discard;
            Replay _tmp_return = Replay(vec4(0.0), vec4(0.0), vec4(0.0));
            _fs2p_location0 = _tmp_return.colour;
            _fs2p_location1 = _tmp_return.surface;
            _fs2p_location2 = _tmp_return.around;
            return;
        }
    }
    if (((_e24.around.w > 0.0))) {
        vec2 _e49 = on_octahedron(_e24.n);
        Replay _tmp_return = Replay(_e24.colour, vec4(_e49, 0.8, 0.0), _e24.around);
        _fs2p_location0 = _tmp_return.colour;
        _fs2p_location1 = _tmp_return.surface;
        _fs2p_location2 = _tmp_return.around;
        return;
    }
    Replay _tmp_return = Replay(_e24.colour, vec4(0.0), vec4(0.0, 0.0, 0.0, -1.0));
    _fs2p_location0 = _tmp_return.colour;
    _fs2p_location1 = _tmp_return.surface;
    _fs2p_location2 = _tmp_return.around;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(#endif
#if !NEMI_HDR
void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4, _vs2fs_location5, _vs2fs_location6);
    Planet planet_1 = u0;
    S5_Frame _e4 = u1;
    Lit _e24 = planet_light_buf8_res(corner_1, planet_1, _e4, tex0, tex1, tex2, tex4, tex9);
    if (((planet_1.change.w > 0.5) && (corner_1.over_sea > 0.0))) {
        {
            discard;
            Replay _tmp_return = Replay(vec4(0.0), vec4(0.0), vec4(0.0));
            _fs2p_location0 = _tmp_return.colour;
            _fs2p_location1 = _tmp_return.surface;
            _fs2p_location2 = _tmp_return.around;
            return;
        }
    }
    Replay _tmp_return = Replay(_e24.colour, vec4(0.0), vec4(0.0, 0.0, 0.0, -1.0));
    _fs2p_location0 = _tmp_return.colour;
    _fs2p_location1 = _tmp_return.surface;
    _fs2p_location2 = _tmp_return.around;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(#endif

)"),
NEMI_COMPUTE_GLSL(R"(Lit planet_light_buf8_res(Corner corner_1, Planet planet_1, S5_Frame frame_1, highp sampler2D sun_map_1, highp sampler2D light_map_1, highp sampler2D seen_1, highp sampler2D page_1, highp sampler2D layer_1, highp sampler2D layer_2, highp sampler2D layer_3, highp sampler2D layer_4, highp sampler2D shade_1, highp sampler2D cliff_1) {
    vec3 n_1 = vec3(0.0);
    float hollow_1 = 1.0;
    vec3 paint_1 = vec3(0.0);
    vec3 c_1 = vec3(0.0);
    float foam_1 = 0.0;
    vec3 base_1 = vec3(0.0);
    float lit_1 = 1.0;
    vec3 around_1 = vec3(0.0);
    vec3 c_2 = vec3(0.0);
    vec3 out_1 = vec3(0.0);
    float alpha_1 = 1.0;
    vec4 known_1 = vec4(0.0, 0.0, 0.0, -1.0);
    vec2 uv_1 = vec2(0.0);
    bool is_sea_1 = (planet_1.change.w > 0.5);
    vec3 q_1 = (corner_1.place - planet_1.body.xyz);
    vec3 up_1 = normalize(q_1);
    vec3 qx_1 = dFdx(q_1);
    vec3 qy_1 = dFdy(q_1);
    n_1 = normalize(corner_1.n);
    vec3 _e38 = n_1;
    float steep_1 = (1.0 - dot(_e38, up_1));
    vec3 to_eye_1 = (frame_1.eye.xyz - corner_1.place);
    float distance_1 = length(to_eye_1);
    float seconds_1 = frame_1.eye.w;
    if (is_sea_1) {
        float strength_1 = clamp((1.0 - (distance_1 / 160.0)), 0.3, 1.0);
        vec3 _e56 = shares(up_1);
        vec2 _e59 = slope(q_1.zy, seconds_1, true);
        vec2 _e62 = slope(q_1.xz, seconds_1, true);
        vec2 _e65 = slope(q_1.xy, seconds_1, true);
        vec3 g_1 = (((vec3(0.0, _e59.y, _e59.x) * _e56.x) + (vec3(_e62.x, 0.0, _e62.y) * _e56.y)) + (vec3(_e65.x, _e65.y, 0.0) * _e56.z));
        vec3 _e96 = swell_normal(normalize((up_1 - ((g_1 - (up_1 * dot(g_1, up_1))) * strength_1))), up_1, planet_1.swell, planet_1.swell_size.x, length(q_1));
        n_1 = _e96;
    }
    vec3 _e98 = n_1;
    S6_SunPlace _e100 = sun_place(frame_1, corner_1.place, _e98, false);
    paint_1 = (is_sea_1 ? planet_1.water.xyz : corner_1.colour.xyz);
    {
        if ((!(is_sea_1) && (planet_1.mode.y > 0.5))) {
            vec3 _e113 = n_1;
            vec3 _e114 = n_1;
            vec3 _e116 = n_1;
            vec3 _e118 = n_1;
            vec3 a_1 = (((_e113 * _e114) * _e116) * _e118);
            Sides s_1 = Sides(q_1, qx_1, qy_1, (a_1 / vec3(((a_1.x + a_1.y) + a_1.z))));
            vec4 w_1 = (corner_1.materials / vec4(max((((corner_1.materials.x + corner_1.materials.y) + corner_1.materials.z) + corner_1.materials.w), 0.0001)));
            if ((w_1.x > 0.002)) {
                vec3 _e150 = c_1;
                vec3 _e154 = three_sides(layer_1, s_1, planet_1.metres.x);
                c_1 = (_e150 + ((w_1.x * _e154) * planet_1.tints[0].xyz));
            }
            if ((w_1.y > 0.002)) {
                vec3 _e164 = c_1;
                vec3 _e168 = three_sides(layer_2, s_1, planet_1.metres.y);
                c_1 = (_e164 + ((w_1.y * _e168) * planet_1.tints[1].xyz));
            }
            if ((w_1.z > 0.002)) {
                vec3 _e178 = c_1;
                vec3 _e182 = three_sides(layer_3, s_1, planet_1.metres.z);
                c_1 = (_e178 + ((w_1.z * _e182) * planet_1.tints[2].xyz));
            }
            if ((w_1.w > 0.002)) {
                vec3 _e192 = c_1;
                vec3 _e196 = three_sides(layer_4, s_1, planet_1.metres.w);
                c_1 = (_e192 + ((w_1.w * _e196) * planet_1.tints[3].xyz));
            }
            float rocky_1 = smoothstep(planet_1.cliff.z, planet_1.cliff.w, steep_1);
            if ((rocky_1 > 0.002)) {
                vec3 _e210 = c_1;
                vec3 _e213 = three_sides(cliff_1, s_1, planet_1.cliff.x);
                c_1 = mix(_e210, (_e213 * planet_1.cliff_tint.xyz), rocky_1);
            }
            vec3 _e220 = c_1;
            paint_1 = mix(corner_1.colour.xyz, _e220, planet_1.cliff.y);
        }
    }
    if (is_sea_1) {
        vec3 shallow_1 = min(((planet_1.water.xyz * vec3(0.55, 1.2, 1.1)) + vec3(0.06, 0.12, 0.1)), vec3(1.0));
        vec3 _e242 = shares(up_1);
        float _e254 = patches(q_1.zy, seconds_1);
        float _e258 = patches(q_1.xz, seconds_1);
        float _e263 = patches(q_1.xy, seconds_1);
        paint_1 = (mix(shallow_1, planet_1.water.xyz, smoothstep(0.0, 2.5, max(-(corner_1.over_sea), 0.0))) * (0.86 + (0.2 * (((_e254 * _e242.x) + (_e258 * _e242.y)) + (_e263 * _e242.z)))));
        vec3 a_2 = abs(up_1);
        vec3 w_2 = (a_2 / vec3(((a_2.x + a_2.y) + a_2.z)));
        vec2 drift_1 = vec2((seconds_1 * 0.21), (-(seconds_1) * 0.17));
        float _e294 = noise(((q_1.zy * 2.3) + drift_1));
        float _e301 = noise(((q_1.xz * 2.3) + drift_1));
        float _e309 = noise(((q_1.xy * 2.3) + drift_1));
        foam_1 = (smoothstep(-0.3, 0.0, corner_1.over_sea) * smoothstep(0.35, 0.75, (((_e294 * w_2.x) + (_e301 * w_2.y)) + (_e309 * w_2.z))));
        vec3 _e317 = paint_1;
        float _e322 = foam_1;
        paint_1 = mix(_e317, vec3(0.88, 0.93, 0.95), (_e322 * 0.8));
    }
    vec3 _e326 = paint_1;
    vec3 _e327 = decode(_e326);
    base_1 = _e327;
    if ((!(is_sea_1) && (planet_1.rock.w > 0.5))) {
        vec3 _e335 = base_1;
        base_1 = mix(_e335, planet_1.rock.xyz, clamp(corner_1.colour.w, 0.0, 1.0));
    }
    vec3 way_1 = normalize(planet_1.sun.xyz);
    vec3 eye_1 = normalize(to_eye_1);
    vec3 _e348 = n_1;
    float facing_1 = max(dot(_e348, way_1), 0.0);
    if (((facing_1 > 0.0) && (planet_1.sun.w > 0.5))) {
        float _e365 = sun_light(frame_1, sun_map_1, _e100, corner_1.position.xy, 0.0, false);
        lit_1 = _e365;
    }
    float _e366 = lit_1;
    float _e368 = cloud_shade_buf7_res(corner_1.place);
    lit_1 = (_e366 * _e368);
    float day_1 = mix(planet_1.air.w, 1.0, smoothstep(-0.25, 0.3, dot(up_1, way_1)));
    vec3 _e380 = decode(frame_1.sun_colour.xyz);
    vec3 sun_1 = (_e380 * frame_1.sun.w);
    vec3 _e386 = decode(frame_1.ground.xyz);
    vec3 _e389 = decode(frame_1.sky.xyz);
    vec3 _e390 = n_1;
    around_1 = (mix(_e386, _e389, ((dot(_e390, up_1) * 0.5) + 0.5)) * day_1);
    if ((!(is_sea_1) && (planet_1.baked.x > 0.5))) {
        vec2 uv_2 = ((corner_1.uv * planet_1.baked_place.xy) + planet_1.baked_place.zw);
        vec4 made_1 = texture(page_1, vec2(uv_2));
        around_1 = (made_1.xyz * (made_1.w * planet_1.baked.y));
        if ((planet_1.baked.x > 2.5)) {
            lit_1 = 0.0;
        } else {
            if ((planet_1.baked.x > 1.5)) {
                float _e428 = lit_1;
                vec4 _e429 = texture(shade_1, vec2(uv_2));
                lit_1 = min(_e428, _e429.x);
            }
        }
    }
    float shine_1 = (is_sea_1 ? 0.9 : planet_1.mode.x);
    vec3 _e436 = n_1;
    float glint_1 = (pow(max(dot(_e436, normalize((way_1 + eye_1))), 0.0), (is_sea_1 ? 80.0 : 40.0)) * shine_1);
    vec3 _e447 = n_1;
    float rim_1 = (pow((1.0 - max(dot(_e447, eye_1), 0.0)), 3.0) * 0.25);
    vec3 _e457 = base_1;
    vec3 _e458 = around_1;
    float _e460 = lit_1;
    float _e465 = lit_1;
    vec3 _e468 = around_1;
    vec3 _e470 = base_1;
    c_2 = (((_e457 * (_e458 + ((sun_1 * facing_1) * _e460))) + ((sun_1 * glint_1) * _e465)) + ((_e468 * rim_1) * _e470));
    vec3 _e474 = c_2;
    vec3 _e475 = base_1;
    vec3 _e477 = n_1;
    vec3 _e478 = simple_light_buf6_res(light_map_1, corner_1.place, _e477, eye_1, shine_1);
    c_2 = (_e474 + (_e475 * _e478));
    vec3 colour_1 = c_2;
    vec3 _e484 = decode(frame_1.fog.xyz);
    float density_1 = frame_1.fog.w;
    c_2 = mix(colour_1, _e484, (1.0 - exp((-(distance_1) * density_1))));
    float haze_1 = ((1.0 - exp((-(distance_1) * planet_1.mode.w))) * 0.6);
    vec3 _e502 = c_2;
    vec3 _e505 = decode(planet_1.air.xyz);
    c_2 = mix(_e502, (_e505 * day_1), haze_1);
    vec3 _e508 = c_2;
    vec3 _e513 = tone(_e508, (frame_1.sky.w > 0.5));
    vec3 _e514 = encode(_e513);
    out_1 = _e514;
    if (is_sea_1) {
        vec3 _e520 = n_1;
        float _e540 = foam_1;
        alpha_1 = max((mix(planet_1.water.w, 1.0, pow((1.0 - max(dot(_e520, eye_1), 0.0)), 4.0)) * mix(0.35, 1.0, (1.0 - smoothstep(-0.35, 0.0, corner_1.over_sea)))), (_e540 * 0.9));
    }
    if ((planet_1.mode.z > 0.5)) {
        uv_1 = corner_1.uv;
        if ((planet_1.fog_colour.w > 0.5)) {
            vec2 _e560 = uv_1;
            uv_1 = ((floor((_e560 * planet_1.fog.zw)) + vec2(0.5)) / planet_1.fog.zw);
        }
        vec2 _e571 = uv_1;
        vec4 _e572 = texture(seen_1, vec2(_e571));
        float v_1 = _e572.x;
        vec2 _e574 = uv_1;
        vec4 _e582 = covered(v_1, (_e574 * planet_1.fog.zw), corner_1.position.xy, true, planet_1.look);
        vec3 c_3 = out_1;
        S2_Look look_1 = planet_1.look;
        float _e585 = memory(v_1);
        float _e586 = memory(v_1);
        float old_1 = ((v_1 < 0.5) ? max(_e586, (1.0 - (v_1 * 2.0))) : _e585);
        out_1 = mix((mix(c_3, (vec3(dot(c_3, vec3(0.299, 0.587, 0.114))) * look_1.tint.xyz), (old_1 * look_1.grade.x)) * (1.0 - (old_1 * look_1.grade.y))), _e582.xyz, _e582.w);
        float _e617 = alpha_1;
        alpha_1 = mix(_e617, 1.0, _e582.w);
    } else {
        if (!(is_sea_1)) {
            vec3 _e622 = base_1;
            vec3 _e623 = around_1;
            vec3 d_1 = (((_e622 * _e623) * exp((-(distance_1) * frame_1.fog.w))) * (1.0 - haze_1));
            float _e659 = out_1.x;
            float _e664 = out_1.y;
            float _e669 = out_1.z;
            if ((((((((((d_1.x >= 0.0) && (d_1.y >= 0.0)) && (d_1.z >= 0.0)) && (d_1.x <= 65504.0)) && (d_1.y <= 65504.0)) && (d_1.z <= 65504.0)) && (d_1.x <= _e659)) && (d_1.y <= _e664)) && (d_1.z <= _e669))) {
                known_1 = vec4(d_1, 1.0);
            }
        }
    }
    vec3 _e674 = out_1;
    float _e675 = alpha_1;
    vec3 _e677 = n_1;
    vec4 _e678 = known_1;
    return Lit(vec4(_e674, _e675), _e677, _e678);
}

)"),
NEMI_COMPUTE_GLSL(R"(#if NEMI_HDR
void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4, _vs2fs_location5, _vs2fs_location6);
    Planet planet_1 = u0;
    S5_Frame _e4 = u1;
    Lit _e24 = planet_light_buf8_res(corner_1, planet_1, _e4, tex0, tex1, tex2, tex4, tex5, tex6, tex7, tex8, tex9, tex13);
    if (((planet_1.change.w > 0.5) && (corner_1.over_sea > 0.0))) {
        {
            discard;
            Replay _tmp_return = Replay(vec4(0.0), vec4(0.0), vec4(0.0));
            _fs2p_location0 = _tmp_return.colour;
            _fs2p_location1 = _tmp_return.surface;
            _fs2p_location2 = _tmp_return.around;
            return;
        }
    }
    if (((_e24.around.w > 0.0))) {
        vec2 _e49 = on_octahedron(_e24.n);
        Replay _tmp_return = Replay(_e24.colour, vec4(_e49, 0.8, 0.0), _e24.around);
        _fs2p_location0 = _tmp_return.colour;
        _fs2p_location1 = _tmp_return.surface;
        _fs2p_location2 = _tmp_return.around;
        return;
    }
    Replay _tmp_return = Replay(_e24.colour, vec4(0.0), vec4(0.0, 0.0, 0.0, -1.0));
    _fs2p_location0 = _tmp_return.colour;
    _fs2p_location1 = _tmp_return.surface;
    _fs2p_location2 = _tmp_return.around;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(#endif
#if !NEMI_HDR
void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4, _vs2fs_location5, _vs2fs_location6);
    Planet planet_1 = u0;
    S5_Frame _e4 = u1;
    Lit _e24 = planet_light_buf8_res(corner_1, planet_1, _e4, tex0, tex1, tex2, tex4, tex5, tex6, tex7, tex8, tex9, tex13);
    if (((planet_1.change.w > 0.5) && (corner_1.over_sea > 0.0))) {
        {
            discard;
            Replay _tmp_return = Replay(vec4(0.0), vec4(0.0), vec4(0.0));
            _fs2p_location0 = _tmp_return.colour;
            _fs2p_location1 = _tmp_return.surface;
            _fs2p_location2 = _tmp_return.around;
            return;
        }
    }
    Replay _tmp_return = Replay(_e24.colour, vec4(0.0), vec4(0.0, 0.0, 0.0, -1.0));
    _fs2p_location0 = _tmp_return.colour;
    _fs2p_location1 = _tmp_return.surface;
    _fs2p_location2 = _tmp_return.around;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(Lit planet_light_buf8_res(Corner corner_1, Planet planet_1, S5_Frame frame_1, highp sampler2D sun_map_1, highp sampler2D light_map_1, highp sampler2D seen_1, highp sampler2D slopes_1, highp sampler2D page_1, highp sampler2D shade_1) {
    vec3 n_1 = vec3(0.0);
    float hollow_1 = 1.0;
    vec3 paint_1 = vec3(0.0);
    float foam_1 = 0.0;
    vec3 base_1 = vec3(0.0);
    float lit_1 = 1.0;
    vec3 around_1 = vec3(0.0);
    vec3 c_1 = vec3(0.0);
    vec3 out_1 = vec3(0.0);
    float alpha_1 = 1.0;
    vec4 known_1 = vec4(0.0, 0.0, 0.0, -1.0);
    vec2 uv_1 = vec2(0.0);
    bool is_sea_1 = (planet_1.change.w > 0.5);
    vec3 q_1 = (corner_1.place - planet_1.body.xyz);
    vec3 up_1 = normalize(q_1);
    vec3 qx_1 = dFdx(q_1);
    vec3 qy_1 = dFdy(q_1);
    n_1 = normalize(corner_1.n);
    {
        vec4 t_1 = texture(slopes_1, vec2(corner_1.detail_uv));
        n_1 = normalize((planet_1.model * vec4(((t_1.xyz * 2.0) - vec3(1.0)), 0.0)).xyz);
        hollow_1 = mix(1.0, (0.55 + (0.9 * t_1.w)), planet_1.detail.x);
    }
    vec3 _e61 = n_1;
    float steep_1 = (1.0 - dot(_e61, up_1));
    vec3 to_eye_1 = (frame_1.eye.xyz - corner_1.place);
    float distance_1 = length(to_eye_1);
    float seconds_1 = frame_1.eye.w;
    if (is_sea_1) {
        float strength_1 = clamp((1.0 - (distance_1 / 160.0)), 0.3, 1.0);
        vec3 _e79 = shares(up_1);
        vec2 _e82 = slope(q_1.zy, seconds_1, true);
        vec2 _e85 = slope(q_1.xz, seconds_1, true);
        vec2 _e88 = slope(q_1.xy, seconds_1, true);
        vec3 g_1 = (((vec3(0.0, _e82.y, _e82.x) * _e79.x) + (vec3(_e85.x, 0.0, _e85.y) * _e79.y)) + (vec3(_e88.x, _e88.y, 0.0) * _e79.z));
        vec3 _e119 = swell_normal(normalize((up_1 - ((g_1 - (up_1 * dot(g_1, up_1))) * strength_1))), up_1, planet_1.swell, planet_1.swell_size.x, length(q_1));
        n_1 = _e119;
    }
    vec3 _e121 = n_1;
    S6_SunPlace _e123 = sun_place(frame_1, corner_1.place, _e121, false);
    paint_1 = (is_sea_1 ? planet_1.water.xyz : corner_1.colour.xyz);
    {
        vec3 _e131 = paint_1;
        float _e143 = hollow_1;
        paint_1 = (mix(_e131, planet_1.rock.xyz, (smoothstep(planet_1.detail.z, planet_1.detail.w, steep_1) * planet_1.detail.y)) * _e143);
    }
    if (is_sea_1) {
        vec3 shallow_1 = min(((planet_1.water.xyz * vec3(0.55, 1.2, 1.1)) + vec3(0.06, 0.12, 0.1)), vec3(1.0));
        vec3 _e162 = shares(up_1);
        float _e174 = patches(q_1.zy, seconds_1);
        float _e178 = patches(q_1.xz, seconds_1);
        float _e183 = patches(q_1.xy, seconds_1);
        paint_1 = (mix(shallow_1, planet_1.water.xyz, smoothstep(0.0, 2.5, max(-(corner_1.over_sea), 0.0))) * (0.86 + (0.2 * (((_e174 * _e162.x) + (_e178 * _e162.y)) + (_e183 * _e162.z)))));
        vec3 a_1 = abs(up_1);
        vec3 w_1 = (a_1 / vec3(((a_1.x + a_1.y) + a_1.z)));
        vec2 drift_1 = vec2((seconds_1 * 0.21), (-(seconds_1) * 0.17));
        float _e214 = noise(((q_1.zy * 2.3) + drift_1));
        float _e221 = noise(((q_1.xz * 2.3) + drift_1));
        float _e229 = noise(((q_1.xy * 2.3) + drift_1));
        foam_1 = (smoothstep(-0.3, 0.0, corner_1.over_sea) * smoothstep(0.35, 0.75, (((_e214 * w_1.x) + (_e221 * w_1.y)) + (_e229 * w_1.z))));
        vec3 _e237 = paint_1;
        float _e242 = foam_1;
        paint_1 = mix(_e237, vec3(0.88, 0.93, 0.95), (_e242 * 0.8));
    }
    vec3 _e246 = paint_1;
    vec3 _e247 = decode(_e246);
    base_1 = _e247;
    if ((!(is_sea_1) && (planet_1.rock.w > 0.5))) {
        vec3 _e255 = base_1;
        base_1 = mix(_e255, planet_1.rock.xyz, clamp(corner_1.colour.w, 0.0, 1.0));
    }
    vec3 way_1 = normalize(planet_1.sun.xyz);
    vec3 eye_1 = normalize(to_eye_1);
    vec3 _e268 = n_1;
    float facing_1 = max(dot(_e268, way_1), 0.0);
    if (((facing_1 > 0.0) && (planet_1.sun.w > 0.5))) {
        float _e285 = sun_light(frame_1, sun_map_1, _e123, corner_1.position.xy, 0.0, false);
        lit_1 = _e285;
    }
    float _e286 = lit_1;
    float _e288 = cloud_shade_buf7_res(corner_1.place);
    lit_1 = (_e286 * _e288);
    float day_1 = mix(planet_1.air.w, 1.0, smoothstep(-0.25, 0.3, dot(up_1, way_1)));
    vec3 _e300 = decode(frame_1.sun_colour.xyz);
    vec3 sun_1 = (_e300 * frame_1.sun.w);
    vec3 _e306 = decode(frame_1.ground.xyz);
    vec3 _e309 = decode(frame_1.sky.xyz);
    vec3 _e310 = n_1;
    around_1 = (mix(_e306, _e309, ((dot(_e310, up_1) * 0.5) + 0.5)) * day_1);
    if ((!(is_sea_1) && (planet_1.baked.x > 0.5))) {
        vec2 uv_2 = ((corner_1.uv * planet_1.baked_place.xy) + planet_1.baked_place.zw);
        vec4 made_1 = texture(page_1, vec2(uv_2));
        around_1 = (made_1.xyz * (made_1.w * planet_1.baked.y));
        if ((planet_1.baked.x > 2.5)) {
            lit_1 = 0.0;
        } else {
            if ((planet_1.baked.x > 1.5)) {
                float _e348 = lit_1;
                vec4 _e349 = texture(shade_1, vec2(uv_2));
                lit_1 = min(_e348, _e349.x);
            }
        }
    }
    float shine_1 = (is_sea_1 ? 0.9 : planet_1.mode.x);
    vec3 _e356 = n_1;
    float glint_1 = (pow(max(dot(_e356, normalize((way_1 + eye_1))), 0.0), (is_sea_1 ? 80.0 : 40.0)) * shine_1);
    vec3 _e367 = n_1;
    float rim_1 = (pow((1.0 - max(dot(_e367, eye_1), 0.0)), 3.0) * 0.25);
    vec3 _e377 = base_1;
    vec3 _e378 = around_1;
    float _e380 = lit_1;
    float _e385 = lit_1;
    vec3 _e388 = around_1;
    vec3 _e390 = base_1;
    c_1 = (((_e377 * (_e378 + ((sun_1 * facing_1) * _e380))) + ((sun_1 * glint_1) * _e385)) + ((_e388 * rim_1) * _e390));
    vec3 _e394 = c_1;
    vec3 _e395 = base_1;
    vec3 _e397 = n_1;
    vec3 _e398 = simple_light_buf6_res(light_map_1, corner_1.place, _e397, eye_1, shine_1);
    c_1 = (_e394 + (_e395 * _e398));
    vec3 colour_1 = c_1;
    vec3 _e404 = decode(frame_1.fog.xyz);
    float density_1 = frame_1.fog.w;
    c_1 = mix(colour_1, _e404, (1.0 - exp((-(distance_1) * density_1))));
    float haze_1 = ((1.0 - exp((-(distance_1) * planet_1.mode.w))) * 0.6);
    vec3 _e422 = c_1;
    vec3 _e425 = decode(planet_1.air.xyz);
    c_1 = mix(_e422, (_e425 * day_1), haze_1);
    vec3 _e428 = c_1;
    vec3 _e433 = tone(_e428, (frame_1.sky.w > 0.5));
    vec3 _e434 = encode(_e433);
    out_1 = _e434;
    if (is_sea_1) {
        vec3 _e440 = n_1;
        float _e460 = foam_1;
        alpha_1 = max((mix(planet_1.water.w, 1.0, pow((1.0 - max(dot(_e440, eye_1), 0.0)), 4.0)) * mix(0.35, 1.0, (1.0 - smoothstep(-0.35, 0.0, corner_1.over_sea)))), (_e460 * 0.9));
    }
    if ((planet_1.mode.z > 0.5)) {
        uv_1 = corner_1.uv;
        if ((planet_1.fog_colour.w > 0.5)) {
            vec2 _e480 = uv_1;
            uv_1 = ((floor((_e480 * planet_1.fog.zw)) + vec2(0.5)) / planet_1.fog.zw);
        }
        vec2 _e491 = uv_1;
        vec4 _e492 = texture(seen_1, vec2(_e491));
        float v_1 = _e492.x;
        vec2 _e494 = uv_1;
        vec4 _e502 = covered(v_1, (_e494 * planet_1.fog.zw), corner_1.position.xy, true, planet_1.look);
        vec3 c_2 = out_1;
        S2_Look look_1 = planet_1.look;
        float _e505 = memory(v_1);
        float _e506 = memory(v_1);
        float old_1 = ((v_1 < 0.5) ? max(_e506, (1.0 - (v_1 * 2.0))) : _e505);
        out_1 = mix((mix(c_2, (vec3(dot(c_2, vec3(0.299, 0.587, 0.114))) * look_1.tint.xyz), (old_1 * look_1.grade.x)) * (1.0 - (old_1 * look_1.grade.y))), _e502.xyz, _e502.w);
        float _e537 = alpha_1;
        alpha_1 = mix(_e537, 1.0, _e502.w);
    } else {
        if (!(is_sea_1)) {
            vec3 _e542 = base_1;
            vec3 _e543 = around_1;
            vec3 d_1 = (((_e542 * _e543) * exp((-(distance_1) * frame_1.fog.w))) * (1.0 - haze_1));
            float _e579 = out_1.x;
            float _e584 = out_1.y;
            float _e589 = out_1.z;
            if ((((((((((d_1.x >= 0.0) && (d_1.y >= 0.0)) && (d_1.z >= 0.0)) && (d_1.x <= 65504.0)) && (d_1.y <= 65504.0)) && (d_1.z <= 65504.0)) && (d_1.x <= _e579)) && (d_1.y <= _e584)) && (d_1.z <= _e589))) {
                known_1 = vec4(d_1, 1.0);
            }
        }
    }
    vec3 _e594 = out_1;
    float _e595 = alpha_1;
    vec3 _e597 = n_1;
    vec4 _e598 = known_1;
    return Lit(vec4(_e594, _e595), _e597, _e598);
}

)"),
NEMI_COMPUTE_GLSL(R"(#if NEMI_HDR
void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4, _vs2fs_location5, _vs2fs_location6);
    Planet planet_1 = u0;
    S5_Frame _e4 = u1;
    Lit _e24 = planet_light_buf8_res(corner_1, planet_1, _e4, tex0, tex1, tex2, tex3, tex4, tex9);
    if (((planet_1.change.w > 0.5) && (corner_1.over_sea > 0.0))) {
        {
            discard;
            Replay _tmp_return = Replay(vec4(0.0), vec4(0.0), vec4(0.0));
            _fs2p_location0 = _tmp_return.colour;
            _fs2p_location1 = _tmp_return.surface;
            _fs2p_location2 = _tmp_return.around;
            return;
        }
    }
    if (((_e24.around.w > 0.0))) {
        vec2 _e49 = on_octahedron(_e24.n);
        Replay _tmp_return = Replay(_e24.colour, vec4(_e49, 0.8, 0.0), _e24.around);
        _fs2p_location0 = _tmp_return.colour;
        _fs2p_location1 = _tmp_return.surface;
        _fs2p_location2 = _tmp_return.around;
        return;
    }
    Replay _tmp_return = Replay(_e24.colour, vec4(0.0), vec4(0.0, 0.0, 0.0, -1.0));
    _fs2p_location0 = _tmp_return.colour;
    _fs2p_location1 = _tmp_return.surface;
    _fs2p_location2 = _tmp_return.around;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(#endif
#if !NEMI_HDR
void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4, _vs2fs_location5, _vs2fs_location6);
    Planet planet_1 = u0;
    S5_Frame _e4 = u1;
    Lit _e24 = planet_light_buf8_res(corner_1, planet_1, _e4, tex0, tex1, tex2, tex3, tex4, tex9);
    if (((planet_1.change.w > 0.5) && (corner_1.over_sea > 0.0))) {
        {
            discard;
            Replay _tmp_return = Replay(vec4(0.0), vec4(0.0), vec4(0.0));
            _fs2p_location0 = _tmp_return.colour;
            _fs2p_location1 = _tmp_return.surface;
            _fs2p_location2 = _tmp_return.around;
            return;
        }
    }
    Replay _tmp_return = Replay(_e24.colour, vec4(0.0), vec4(0.0, 0.0, 0.0, -1.0));
    _fs2p_location0 = _tmp_return.colour;
    _fs2p_location1 = _tmp_return.surface;
    _fs2p_location2 = _tmp_return.around;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(Lit planet_light_buf8_res(Corner corner_1, Planet planet_1, S5_Frame frame_1, highp sampler2D sun_map_1, highp sampler2D light_map_1, highp sampler2D seen_1, highp sampler2D slopes_1, highp sampler2D page_1, highp sampler2D layer_1, highp sampler2D layer_2, highp sampler2D layer_3, highp sampler2D layer_4, highp sampler2D shade_1, highp sampler2D cliff_1) {
    vec3 n_1 = vec3(0.0);
    float hollow_1 = 1.0;
    vec3 paint_1 = vec3(0.0);
    vec3 c_1 = vec3(0.0);
    float foam_1 = 0.0;
    vec3 base_1 = vec3(0.0);
    float lit_1 = 1.0;
    vec3 around_1 = vec3(0.0);
    vec3 c_2 = vec3(0.0);
    vec3 out_1 = vec3(0.0);
    float alpha_1 = 1.0;
    vec4 known_1 = vec4(0.0, 0.0, 0.0, -1.0);
    vec2 uv_1 = vec2(0.0);
    bool is_sea_1 = (planet_1.change.w > 0.5);
    vec3 q_1 = (corner_1.place - planet_1.body.xyz);
    vec3 up_1 = normalize(q_1);
    vec3 qx_1 = dFdx(q_1);
    vec3 qy_1 = dFdy(q_1);
    n_1 = normalize(corner_1.n);
    {
        vec4 t_1 = texture(slopes_1, vec2(corner_1.detail_uv));
        n_1 = normalize((planet_1.model * vec4(((t_1.xyz * 2.0) - vec3(1.0)), 0.0)).xyz);
        hollow_1 = mix(1.0, (0.55 + (0.9 * t_1.w)), planet_1.detail.x);
    }
    vec3 _e61 = n_1;
    float steep_1 = (1.0 - dot(_e61, up_1));
    vec3 to_eye_1 = (frame_1.eye.xyz - corner_1.place);
    float distance_1 = length(to_eye_1);
    float seconds_1 = frame_1.eye.w;
    if (is_sea_1) {
        float strength_1 = clamp((1.0 - (distance_1 / 160.0)), 0.3, 1.0);
        vec3 _e79 = shares(up_1);
        vec2 _e82 = slope(q_1.zy, seconds_1, true);
        vec2 _e85 = slope(q_1.xz, seconds_1, true);
        vec2 _e88 = slope(q_1.xy, seconds_1, true);
        vec3 g_1 = (((vec3(0.0, _e82.y, _e82.x) * _e79.x) + (vec3(_e85.x, 0.0, _e85.y) * _e79.y)) + (vec3(_e88.x, _e88.y, 0.0) * _e79.z));
        vec3 _e119 = swell_normal(normalize((up_1 - ((g_1 - (up_1 * dot(g_1, up_1))) * strength_1))), up_1, planet_1.swell, planet_1.swell_size.x, length(q_1));
        n_1 = _e119;
    }
    vec3 _e121 = n_1;
    S6_SunPlace _e123 = sun_place(frame_1, corner_1.place, _e121, false);
    paint_1 = (is_sea_1 ? planet_1.water.xyz : corner_1.colour.xyz);
    {
        if ((!(is_sea_1) && (planet_1.mode.y > 0.5))) {
            vec3 _e136 = n_1;
            vec3 _e137 = n_1;
            vec3 _e139 = n_1;
            vec3 _e141 = n_1;
            vec3 a_1 = (((_e136 * _e137) * _e139) * _e141);
            Sides s_1 = Sides(q_1, qx_1, qy_1, (a_1 / vec3(((a_1.x + a_1.y) + a_1.z))));
            vec4 w_1 = (corner_1.materials / vec4(max((((corner_1.materials.x + corner_1.materials.y) + corner_1.materials.z) + corner_1.materials.w), 0.0001)));
            if ((w_1.x > 0.002)) {
                vec3 _e173 = c_1;
                vec3 _e177 = three_sides(layer_1, s_1, planet_1.metres.x);
                c_1 = (_e173 + ((w_1.x * _e177) * planet_1.tints[0].xyz));
            }
            if ((w_1.y > 0.002)) {
                vec3 _e187 = c_1;
                vec3 _e191 = three_sides(layer_2, s_1, planet_1.metres.y);
                c_1 = (_e187 + ((w_1.y * _e191) * planet_1.tints[1].xyz));
            }
            if ((w_1.z > 0.002)) {
                vec3 _e201 = c_1;
                vec3 _e205 = three_sides(layer_3, s_1, planet_1.metres.z);
                c_1 = (_e201 + ((w_1.z * _e205) * planet_1.tints[2].xyz));
            }
            if ((w_1.w > 0.002)) {
                vec3 _e215 = c_1;
                vec3 _e219 = three_sides(layer_4, s_1, planet_1.metres.w);
                c_1 = (_e215 + ((w_1.w * _e219) * planet_1.tints[3].xyz));
            }
            float rocky_1 = smoothstep(planet_1.cliff.z, planet_1.cliff.w, steep_1);
            if ((rocky_1 > 0.002)) {
                vec3 _e233 = c_1;
                vec3 _e236 = three_sides(cliff_1, s_1, planet_1.cliff.x);
                c_1 = mix(_e233, (_e236 * planet_1.cliff_tint.xyz), rocky_1);
            }
            vec3 _e243 = c_1;
            paint_1 = mix(corner_1.colour.xyz, _e243, planet_1.cliff.y);
        }
    }
    {
        vec3 _e247 = paint_1;
        float _e259 = hollow_1;
        paint_1 = (mix(_e247, planet_1.rock.xyz, (smoothstep(planet_1.detail.z, planet_1.detail.w, steep_1) * planet_1.detail.y)) * _e259);
    }
    if (is_sea_1) {
        vec3 shallow_1 = min(((planet_1.water.xyz * vec3(0.55, 1.2, 1.1)) + vec3(0.06, 0.12, 0.1)), vec3(1.0));
        vec3 _e278 = shares(up_1);
        float _e290 = patches(q_1.zy, seconds_1);
        float _e294 = patches(q_1.xz, seconds_1);
        float _e299 = patches(q_1.xy, seconds_1);
        paint_1 = (mix(shallow_1, planet_1.water.xyz, smoothstep(0.0, 2.5, max(-(corner_1.over_sea), 0.0))) * (0.86 + (0.2 * (((_e290 * _e278.x) + (_e294 * _e278.y)) + (_e299 * _e278.z)))));
        vec3 a_2 = abs(up_1);
        vec3 w_2 = (a_2 / vec3(((a_2.x + a_2.y) + a_2.z)));
        vec2 drift_1 = vec2((seconds_1 * 0.21), (-(seconds_1) * 0.17));
        float _e330 = noise(((q_1.zy * 2.3) + drift_1));
        float _e337 = noise(((q_1.xz * 2.3) + drift_1));
        float _e345 = noise(((q_1.xy * 2.3) + drift_1));
        foam_1 = (smoothstep(-0.3, 0.0, corner_1.over_sea) * smoothstep(0.35, 0.75, (((_e330 * w_2.x) + (_e337 * w_2.y)) + (_e345 * w_2.z))));
        vec3 _e353 = paint_1;
        float _e358 = foam_1;
        paint_1 = mix(_e353, vec3(0.88, 0.93, 0.95), (_e358 * 0.8));
    }
    vec3 _e362 = paint_1;
    vec3 _e363 = decode(_e362);
    base_1 = _e363;
    if ((!(is_sea_1) && (planet_1.rock.w > 0.5))) {
        vec3 _e371 = base_1;
        base_1 = mix(_e371, planet_1.rock.xyz, clamp(corner_1.colour.w, 0.0, 1.0));
    }
    vec3 way_1 = normalize(planet_1.sun.xyz);
    vec3 eye_1 = normalize(to_eye_1);
    vec3 _e384 = n_1;
    float facing_1 = max(dot(_e384, way_1), 0.0);
    if (((facing_1 > 0.0) && (planet_1.sun.w > 0.5))) {
        float _e401 = sun_light(frame_1, sun_map_1, _e123, corner_1.position.xy, 0.0, false);
        lit_1 = _e401;
    }
    float _e402 = lit_1;
    float _e404 = cloud_shade_buf7_res(corner_1.place);
    lit_1 = (_e402 * _e404);
    float day_1 = mix(planet_1.air.w, 1.0, smoothstep(-0.25, 0.3, dot(up_1, way_1)));
    vec3 _e416 = decode(frame_1.sun_colour.xyz);
    vec3 sun_1 = (_e416 * frame_1.sun.w);
    vec3 _e422 = decode(frame_1.ground.xyz);
    vec3 _e425 = decode(frame_1.sky.xyz);
    vec3 _e426 = n_1;
    around_1 = (mix(_e422, _e425, ((dot(_e426, up_1) * 0.5) + 0.5)) * day_1);
    if ((!(is_sea_1) && (planet_1.baked.x > 0.5))) {
        vec2 uv_2 = ((corner_1.uv * planet_1.baked_place.xy) + planet_1.baked_place.zw);
        vec4 made_1 = texture(page_1, vec2(uv_2));
        around_1 = (made_1.xyz * (made_1.w * planet_1.baked.y));
        if ((planet_1.baked.x > 2.5)) {
            lit_1 = 0.0;
        } else {
            if ((planet_1.baked.x > 1.5)) {
                float _e464 = lit_1;
                vec4 _e465 = texture(shade_1, vec2(uv_2));
                lit_1 = min(_e464, _e465.x);
            }
        }
    }
    float shine_1 = (is_sea_1 ? 0.9 : planet_1.mode.x);
    vec3 _e472 = n_1;
    float glint_1 = (pow(max(dot(_e472, normalize((way_1 + eye_1))), 0.0), (is_sea_1 ? 80.0 : 40.0)) * shine_1);
    vec3 _e483 = n_1;
    float rim_1 = (pow((1.0 - max(dot(_e483, eye_1), 0.0)), 3.0) * 0.25);
    vec3 _e493 = base_1;
    vec3 _e494 = around_1;
    float _e496 = lit_1;
    float _e501 = lit_1;
    vec3 _e504 = around_1;
    vec3 _e506 = base_1;
    c_2 = (((_e493 * (_e494 + ((sun_1 * facing_1) * _e496))) + ((sun_1 * glint_1) * _e501)) + ((_e504 * rim_1) * _e506));
    vec3 _e510 = c_2;
    vec3 _e511 = base_1;
    vec3 _e513 = n_1;
    vec3 _e514 = simple_light_buf6_res(light_map_1, corner_1.place, _e513, eye_1, shine_1);
    c_2 = (_e510 + (_e511 * _e514));
    vec3 colour_1 = c_2;
    vec3 _e520 = decode(frame_1.fog.xyz);
    float density_1 = frame_1.fog.w;
    c_2 = mix(colour_1, _e520, (1.0 - exp((-(distance_1) * density_1))));
    float haze_1 = ((1.0 - exp((-(distance_1) * planet_1.mode.w))) * 0.6);
    vec3 _e538 = c_2;
    vec3 _e541 = decode(planet_1.air.xyz);
    c_2 = mix(_e538, (_e541 * day_1), haze_1);
    vec3 _e544 = c_2;
    vec3 _e549 = tone(_e544, (frame_1.sky.w > 0.5));
    vec3 _e550 = encode(_e549);
    out_1 = _e550;
    if (is_sea_1) {
        vec3 _e556 = n_1;
        float _e576 = foam_1;
        alpha_1 = max((mix(planet_1.water.w, 1.0, pow((1.0 - max(dot(_e556, eye_1), 0.0)), 4.0)) * mix(0.35, 1.0, (1.0 - smoothstep(-0.35, 0.0, corner_1.over_sea)))), (_e576 * 0.9));
    }
    if ((planet_1.mode.z > 0.5)) {
        uv_1 = corner_1.uv;
        if ((planet_1.fog_colour.w > 0.5)) {
            vec2 _e596 = uv_1;
            uv_1 = ((floor((_e596 * planet_1.fog.zw)) + vec2(0.5)) / planet_1.fog.zw);
        }
        vec2 _e607 = uv_1;
        vec4 _e608 = texture(seen_1, vec2(_e607));
        float v_1 = _e608.x;
        vec2 _e610 = uv_1;
        vec4 _e618 = covered(v_1, (_e610 * planet_1.fog.zw), corner_1.position.xy, true, planet_1.look);
        vec3 c_3 = out_1;
        S2_Look look_1 = planet_1.look;
        float _e621 = memory(v_1);
        float _e622 = memory(v_1);
        float old_1 = ((v_1 < 0.5) ? max(_e622, (1.0 - (v_1 * 2.0))) : _e621);
        out_1 = mix((mix(c_3, (vec3(dot(c_3, vec3(0.299, 0.587, 0.114))) * look_1.tint.xyz), (old_1 * look_1.grade.x)) * (1.0 - (old_1 * look_1.grade.y))), _e618.xyz, _e618.w);
        float _e653 = alpha_1;
        alpha_1 = mix(_e653, 1.0, _e618.w);
    } else {
        if (!(is_sea_1)) {
            vec3 _e658 = base_1;
            vec3 _e659 = around_1;
            vec3 d_1 = (((_e658 * _e659) * exp((-(distance_1) * frame_1.fog.w))) * (1.0 - haze_1));
            float _e695 = out_1.x;
            float _e700 = out_1.y;
            float _e705 = out_1.z;
            if ((((((((((d_1.x >= 0.0) && (d_1.y >= 0.0)) && (d_1.z >= 0.0)) && (d_1.x <= 65504.0)) && (d_1.y <= 65504.0)) && (d_1.z <= 65504.0)) && (d_1.x <= _e695)) && (d_1.y <= _e700)) && (d_1.z <= _e705))) {
                known_1 = vec4(d_1, 1.0);
            }
        }
    }
    vec3 _e710 = out_1;
    float _e711 = alpha_1;
    vec3 _e713 = n_1;
    vec4 _e714 = known_1;
    return Lit(vec4(_e710, _e711), _e713, _e714);
}

)"),
NEMI_COMPUTE_GLSL(R"(#if NEMI_HDR
void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4, _vs2fs_location5, _vs2fs_location6);
    Planet planet_1 = u0;
    S5_Frame _e4 = u1;
    Lit _e24 = planet_light_buf8_res(corner_1, planet_1, _e4, tex0, tex1, tex2, tex3, tex4, tex5, tex6, tex7, tex8, tex9, tex13);
    if (((planet_1.change.w > 0.5) && (corner_1.over_sea > 0.0))) {
        {
            discard;
            Replay _tmp_return = Replay(vec4(0.0), vec4(0.0), vec4(0.0));
            _fs2p_location0 = _tmp_return.colour;
            _fs2p_location1 = _tmp_return.surface;
            _fs2p_location2 = _tmp_return.around;
            return;
        }
    }
    if (((_e24.around.w > 0.0))) {
        vec2 _e49 = on_octahedron(_e24.n);
        Replay _tmp_return = Replay(_e24.colour, vec4(_e49, 0.8, 0.0), _e24.around);
        _fs2p_location0 = _tmp_return.colour;
        _fs2p_location1 = _tmp_return.surface;
        _fs2p_location2 = _tmp_return.around;
        return;
    }
    Replay _tmp_return = Replay(_e24.colour, vec4(0.0), vec4(0.0, 0.0, 0.0, -1.0));
    _fs2p_location0 = _tmp_return.colour;
    _fs2p_location1 = _tmp_return.surface;
    _fs2p_location2 = _tmp_return.around;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(#endif
#if !NEMI_HDR
void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4, _vs2fs_location5, _vs2fs_location6);
    Planet planet_1 = u0;
    S5_Frame _e4 = u1;
    Lit _e24 = planet_light_buf8_res(corner_1, planet_1, _e4, tex0, tex1, tex2, tex3, tex4, tex5, tex6, tex7, tex8, tex9, tex13);
    if (((planet_1.change.w > 0.5) && (corner_1.over_sea > 0.0))) {
        {
            discard;
            Replay _tmp_return = Replay(vec4(0.0), vec4(0.0), vec4(0.0));
            _fs2p_location0 = _tmp_return.colour;
            _fs2p_location1 = _tmp_return.surface;
            _fs2p_location2 = _tmp_return.around;
            return;
        }
    }
    Replay _tmp_return = Replay(_e24.colour, vec4(0.0), vec4(0.0, 0.0, 0.0, -1.0));
    _fs2p_location0 = _tmp_return.colour;
    _fs2p_location1 = _tmp_return.surface;
    _fs2p_location2 = _tmp_return.around;
    return;
}

)")};

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(struct S2_Look {
    float4 cover;
    float4 explored;
    float4 edge;
    float4 pattern;
    float4 grade;
    float4 tint;
    float4 second;
};

)"),
NEMI_MSL_SOURCE(R"(struct Planet {
    float4x4 model;
    float4 change;
    float4 body;
    float4 mode;
    float4 metres;
    float4x4 tints;
    float4 cliff;
    float4 cliff_tint;
    float4 water;
    float4 fog;
    float4 fog_colour;
    float4 air;
    float4 sun;
    float4 baked_place;
    float4 baked;
    float4 detail;
    float4 rock;
    float4 swell;
    float4 swell_size;
    S2_Look look;
};

)"),
NEMI_MSL_SOURCE(R"(struct S5_Frame {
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

)"),
NEMI_MSL_SOURCE(R"(struct Corner {
    float4 position [[position]];
    float3 n [[user(locn0)]];
    float3 place [[user(locn1)]];
    float4 colour [[user(locn2)]];
    float2 uv [[user(locn3)]];
    float4 materials [[user(locn4)]];
    float2 detail_uv [[user(locn5)]];
    float over_sea [[user(locn6)]];
};

)"),
NEMI_MSL_SOURCE(R"(struct S6_SunPlace {
    float2 uv;
    float depth;
    bool outside;
    float2 slope;
    float footprint;
};

)"),
NEMI_MSL_SOURCE(R"(struct S3_Shadow {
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
NEMI_MSL_SOURCE(R"(struct S3_GridLamp {
    float3 light;
    float3 way;
    float facing;
    float shines;
};

)"),
NEMI_MSL_SOURCE(R"(struct S3_Lit {
    float3 diffuse;
    float3 shine;
    float open;
};

)"),
NEMI_MSL_SOURCE(R"(struct S3_Near {
    float3 way;
    float fade;
    float distance_;
};

)"),
NEMI_MSL_SOURCE(R"(struct Lit {
    float4 colour;
    float3 n;
    float4 around;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float swell_height(float3 up, float4 swell, float high) {
    if (high == 0.0f) {
        return 0.0f;
    }
    return high * sin(6.2831855f * (swell.w + dot(swell.xyz, up)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Corner corner_of(float3 place, float3 n, float4 paint, float3 coarse, float2 uv, float4 materials, float2 detail_uv, Planet planet, S5_Frame frame) {
    float3 p = (planet.model * float4(place, 1.0f)).xyz;
    float far = clamp((length(frame.eye.xyz - p) - planet.change.x) / max(planet.change.y - planet.change.x, 0.001f), 0.0f, 1.0f);
    p = mix(p, (planet.model * float4(coarse, 1.0f)).xyz, far);
    float3 way = (planet.model * float4(n, 0.0f)).xyz;
    float over = length(p - planet.body.xyz) - planet.change.z;
    if (planet.change.w > 0.5f) {
        way = normalize(p - planet.body.xyz);
        float high = swell_height(way, planet.swell, planet.swell_size.x);
        over -= high;
        p = planet.body.xyz + way * (planet.change.z + high);
    }
    return Corner{frame.view_projection * float4(p, 1.0f), way, p, paint, uv, materials, detail_uv, over};
}

)"),
NEMI_MSL_SOURCE(R"(struct planet_vertex_in {
    float3 place [[attribute(0)]];
    float3 n [[attribute(1)]];
    float4 paint [[attribute(2)]];
    float3 coarse [[attribute(3)]];
    float2 uv [[attribute(4)]];
    float4 materials [[attribute(5)]];
};

)"),
NEMI_MSL_SOURCE(R"(vertex Corner vs_main(planet_vertex_in in_ [[stage_in]], constant Planet& planet [[buffer(1)]], constant S5_Frame& frame [[buffer(2)]]) {
    float3 place = in_.place;
    float3 n = in_.n;
    float4 paint = in_.paint;
    float3 coarse = in_.coarse;
    float2 uv = in_.uv;
    float4 materials = in_.materials;
    return corner_of(place, n, paint, coarse, uv, materials, float2(0.0f), planet, frame);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 swell_normal(float3 n, float3 up, float4 swell, float high, float radius) {
    if (high == 0.0f) {
        return n;
    }
    float along = dot(swell.xyz, up);
    float steep = 6.2831855f * high * cos(6.2831855f * (swell.w + along));
    return normalize(n - (swell.xyz - up * along) * (steep / max(radius, 0.001f)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 shares(float3 up) {
    float3 w = up * up * up * up;
    return w / (w.x + w.y + w.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float bend(float2 p) {
    return 0.65f * sin(p.x * 0.37f + sin(p.y * 0.29f)) + 0.4f * sin(p.y * 0.53f - p.x * 0.19f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 wave(float2 p, float seconds, float bend_var, float2 way, float often, float high) {
    return way * (often * high * cos(dot(p, way) * often + seconds * sqrt(often) * 1.3f + bend_var));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float random_slope(float2 p) {
    return fract(sin(dot(p, float2(127.1f, 311.7f))) * 43758.5f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 noise_slope(float2 p, float seconds, bool bent) {
    float2 q = p * 0.9f + float2(seconds * 0.11f, (-seconds) * 0.07f);
    if (bent) {
        q = q + float2(sin(p.y * 0.37f + p.x * 0.17f), cos(p.x * 0.43f - p.y * 0.23f)) * 1.7f;
    }
    float2 i = floor(q);
    float2 f = fract(q);
    float2 s = f * f * (3.0f - 2.0f * f);
    float a = random_slope(i);
    float b = random_slope(i + float2(1.0f, 0.0f));
    float c = random_slope(i + float2(0.0f, 1.0f));
    float d = random_slope(i + float2(1.0f, 1.0f));
    return float2(mix(b - a, d - c, s.y), mix(c - a, d - b, s.x)) * 6.0f * f * (1.0f - f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 slope(float2 p, float seconds, bool bent) {
    float by = select(0.0f, bend(p), bent);
    float2 sum = wave(p, seconds, by, float2(0.951f, 0.309f), 0.61f, 0.06f);
    sum = sum + wave(p, seconds, by, float2(-0.454f, 0.891f), 0.97f, 0.045f);
    sum = sum + wave(p, seconds, by, float2(0.588f, -0.809f), 1.63f, 0.036f);
    sum = sum + wave(p, seconds, by, float2(-0.978f, -0.208f), 2.71f, 0.026f);
    sum = sum + wave(p, seconds, by, float2(0.139f, 0.99f), 4.37f, 0.018f);
    sum = sum + wave(p, seconds, by, float2(0.743f, 0.669f), 6.91f, 0.012f);
    return sum + noise_slope(p, seconds, bent) * 0.09f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 round_normal(float3 q, float3 up, float seconds, float strength) {
    float3 w = shares(up);
    float2 x = slope(q.zy, seconds, true);
    float2 y = slope(q.xz, seconds, true);
    float2 z = slope(q.xy, seconds, true);
    float3 g = float3(0.0f, x.y, x.x) * w.x + float3(y.x, 0.0f, y.y) * w.y + float3(z.x, z.y, 0.0f) * w.z;
    return normalize(up - (g - up * dot(g, up)) * strength);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 map_place(float4x4 projection, float4 shadow, float3 place) {
    float4 clip = projection * float4(place, 1.0f);
    float3 p = clip.xyz / clip.w;
    float2 uv = p.xy * 0.5f + 0.5f;
    return float3(uv.x, select(uv.y, 1.0f - uv.y, shadow.x > 0.5f), p.z * shadow.y + shadow.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_outside(float3 p) {
    return ((((p.x <= 0.0f) || (p.x >= 1.0f)) || (p.y <= 0.0f)) || (p.y >= 1.0f)) || (p.z >= 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 first_row(float4x4 m) {
    return float3(m[0].x, m[1].x, m[2].x);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 second_row(float4x4 m) {
    return float3(m[0].y, m[1].y, m[2].y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 third_row(float4x4 m) {
    return float3(m[0].z, m[1].z, m[2].z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 plane_slope(S5_Frame frame, float3 n) {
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

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float depth_in_metre(S5_Frame frame) {
    return length(third_row(frame.sun_projection)) * frame.shadow.y;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float uv_in_metre(S5_Frame frame) {
    return 0.5f * length(first_row(frame.sun_projection));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S6_SunPlace sun_place(S5_Frame frame, float3 place, float3 n, bool flat) {
    float back = 1.0f - clamp(dot(n, normalize(frame.sun.xyz)), 0.0f, 1.0f);
    float off = frame.quality.w;
#if defined(SKINNED) || defined(BAKED)
    {
        if (frame.quality.y < 1.5f) {
            off = off * clamp(frame.quality.z / max(frame.shadow.w, 1e-7f) * 0.15f, 1.0f, 4.0f);
        }
    }
#endif
    float3 p = map_place(frame.sun_projection, frame.shadow, place + n * off * (0.35f + back));
    bool outside = is_outside(p);
    S6_SunPlace simple = S6_SunPlace{p.xy, p.z, outside, float2(0.0f), 1.0f};
#if defined(NEMI_MOBILE_SINGLE_COMPARE)
    {
        return simple;
    }
#endif
    if ((frame.quality.x < 2.0f) || (frame.quality.y < 0.5f)) {
        return simple;
    }
    float2 dx = dfdx(p.xy);
    float2 dy = dfdy(p.xy);
    float zx = dfdx(p.z);
    float zy = dfdy(p.z);
    float det = dx.x * dy.y - dx.y * dy.x;
    float2 slope_var = select(float2(0.0f), float2(dy.y * zx - dx.y * zy, dx.x * zy - dy.x * zx) / det, abs(det) > 1e-10f);
#if defined(SKINNED) || defined(BAKED)
    {
        if (frame.quality.y < 1.5f) {
            slope_var = float2(0.0f);
        }
    }
#endif
    if (flat) {
        slope_var = plane_slope(frame, n);
    }
    float steepest = 2.0f * depth_in_metre(frame) / max(uv_in_metre(frame), 1e-6f);
    float steep = length(slope_var);
    if (steep > steepest) {
        slope_var = slope_var * (steepest / steep);
    }
    return S6_SunPlace{p.xy, p.z, outside, slope_var, max(length(dx), length(dy))};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float patches(float2 p, float seconds) {
    float2 m = p * 0.021f + float2(seconds * 0.004f, 0.0f);
    return 0.5f + 0.5f * sin(m.x * 2.3f + sin(m.y * 1.7f) * 2.1f) * sin(m.y * 1.9f + sin(m.x * 1.3f) * 1.7f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float round_patches(float3 q, float3 up, float seconds) {
    float3 w = shares(up);
    return patches(q.zy, seconds) * w.x + patches(q.xz, seconds) * w.y + patches(q.xy, seconds) * w.z;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float random(float2 p) {
    return fract(sin(dot(p, float2(127.1f, 311.7f))) * 43758.547f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float noise(float2 p) {
    float2 i = floor(p);
    float2 f = fract(p);
    float2 s = f * f * (3.0f - 2.0f * f);
    return mix(mix(random(i), random(i + float2(1.0f, 0.0f)), s.x), mix(random(i + float2(0.0f, 1.0f)), random(i + float2(1.0f, 1.0f)), s.x), s.y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float round_foam(float3 q, float3 up, float seconds) {
    float3 a = abs(up);
    float3 w = a / (a.x + a.y + a.z);
    float2 drift = float2(seconds * 0.21f, (-seconds) * 0.17f);
    return noise(q.zy * 2.3f + drift) * w.x + noise(q.xz * 2.3f + drift) * w.y + noise(q.xy * 2.3f + drift) * w.z;
}

)"),
NEMI_MSL_SOURCE(R"(#if NEMI_HDR
inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 decode(float3 c) {
    {
        return from_srgb(c);
    }
}

)"),
NEMI_MSL_SOURCE(R"(#endif
#if !NEMI_HDR
inline __attribute__((always_inline)) float3 decode(float3 c) {
    return c * c;
}

)"),
NEMI_MSL_SOURCE(R"(#endif
inline __attribute__((always_inline)) float sun_depth(texture2d<float> sun_map, float2 uv) {
    int2 all_ = int2(int(sun_map.get_width()), int(sun_map.get_height()));
    return sun_map.read(uint2(clamp(int2(int2(floor(uv * float2(float2(all_))))), int2(0), all_ - 1))).x;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float compared(texture2d<float> sun_map, float2 uv, float depth) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float2 base = (floor(p) + 0.5f) / all_;
    float2 t = 1.0f / all_;
    return mix(mix(step(depth, sun_depth(sun_map, base)), step(depth, sun_depth(sun_map, base + float2(t.x, 0.0f))), f.x), mix(step(depth, sun_depth(sun_map, base + float2(0.0f, t.y))), step(depth, sun_depth(sun_map, base + t)), f.x), f.y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float sun_compare(texture2d<float> sun_map, float2 uv, float depth) {
    return compared(sun_map, uv, depth);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 disk(int i) {
    int two = i / 2;
    float4 row = float4(0.0f);
    if (two < 4) {
        row = float4x4(float4(-0.613f, 0.617f, 0.17f, -0.04f), float4(-0.299f, 0.791f, 0.645f, 0.493f), float4(-0.651f, 0.717f, 0.421f, 0.027f), float4(-0.817f, -0.271f, -0.705f, -0.668f))[two];
    } else {
        if (two < 8) {
            row = float4x4(float4(0.977f, -0.108f, 0.063f, -0.233f), float4(0.346f, -0.894f, -0.272f, 0.416f), float4(-0.025f, 0.919f, -0.389f, -0.144f), float4(0.733f, -0.627f, 0.282f, 0.512f))[two - 4];
        } else {
            row = float4x4(float4(-0.9f, 0.16f, 0.88f, 0.25f), float4(-0.48f, -0.86f, 0.49f, 0.86f), float4(-0.08f, -0.98f, 0.97f, -0.36f), float4(-0.96f, -0.36f, 0.41f, -0.73f))[two - 8];
        }
    }
    return select(row.xy, row.zw, (i % 2) == 1);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 before_surface(texture2d<float> sun_map, float2 uv, float depth, float2 slope_var) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float2 sums = float2(0.0f);
    for (int i = 0, i_end1 = 4; i < i_end1; i++) {
        float2 corner = float2(float(i % 2), float(i / 2));
        float2 weight = mix(1.0f - f, f, corner);
        float2 tap = (clamp(floor(p) + corner, float2(0.0f), all_ - 1.0f) + 0.5f) / all_;
        float gap = depth + dot(slope_var, tap - uv) - sun_depth(sun_map, tap);
        float hidden = smoothstep(0.0f, max(2e-6f, 0.25f * dot(abs(slope_var), 1.0f / all_)), gap);
        sums = sums + weight.x * weight.y * hidden * float2(max(gap, 0.0f), 1.0f);
    }
    return sums;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float plane_compare(texture2d<float> sun_map, float2 uv, float depth, float2 slope_var) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float lit = float(0.0f);
    for (int i = 0, i_end2 = 4; i < i_end2; i++) {
        float2 corner = float2(float(i % 2), float(i / 2));
        float2 tap = (clamp(floor(p) + corner, float2(0.0f), all_ - 1.0f) + 0.5f) / all_;
        float2 weight = mix(1.0f - f, f, corner);
        lit += weight.x * weight.y * step(depth + dot(slope_var, tap - uv), sun_depth(sun_map, tap));
    }
    return lit;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float sun_light(S5_Frame frame, texture2d<float> sun_map, S6_SunPlace at, float2 pixel, float soft, bool flat) {
    if ((frame.quality.y < 0.5f) || at.outside) {
        return 1.0f;
    }
#if defined(NEMI_MOBILE_SINGLE_COMPARE)
    {
        return sun_compare(sun_map, at.uv, at.depth);
    }
#endif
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int cube_place(S3_Shadow s, int3 at) {
    return s.offset + 1 + at.x * s.resolution * s.resolution + at.z * s.resolution + at.y;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float cube_lit(texture2d<float> light_map, int width, S3_Shadow s, int2 by) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float cube_smooth(texture2d<float> light_map, int width, S3_Shadow s, int2 by, float2 f) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float cube_shadow(texture2d<float> light_map, int width, int offset, float3 from, float3 n, float facing, int most) {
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
    S3_Shadow s = S3_Shadow{offset, int(at.x), base, resolution, way, n, distance_, abs(head.y) + texel * 0.5f * (1.0f - facing)};
    if (taps <= 1) {
        return cube_smooth(light_map, width, s, int2(0), f);
    }
    float lit = float(0.0f);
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
    float spread = float(1.0f);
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

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float map_fade(float2 uv) {
    float2 edge = min(uv, 1.0f - uv);
    return clamp(min(edge.x, edge.y) * 7.0f, 0.0f, 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 fogged(float3 colour, float3 fog, float density, float distance_) {
    return mix(colour, fog, 1.0f - exp((-distance_) * density));
}

)"),
NEMI_MSL_SOURCE(R"(#if NEMI_HDR
inline __attribute__((always_inline)) float3 encode(float3 c) {
    {
        return max(c, float3(0.0f));
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    {
        return max(c, float3(0.0f));
    }
}

)"),
NEMI_MSL_SOURCE(R"(#endif
#if !NEMI_HDR
inline __attribute__((always_inline)) float3 encode(float3 c) {
    return sqrt(c);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    if (map) {
        return clamp(c * (2.51f * c + 0.03f) / (c * (2.43f * c + 0.59f) + 0.14f), float3(0.0f), float3(1.0f));
    }
    return clamp(c, float3(0.0f), float3(1.0f));
}

)"),
NEMI_MSL_SOURCE(R"(#endif
inline __attribute__((always_inline)) float fog_of_war_random(float2 p) {
    return fract(sin(dot(p, float2(127.1f, 311.7f))) * 43758.547f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float fog_of_war_noise(float2 p) {
    float2 i = floor(p);
    float2 f = fract(p);
    float2 u = f * f * (3.0f - 2.0f * f);
    return mix(mix(fog_of_war_random(i), fog_of_war_random(i + float2(1.0f, 0.0f)), u.x), mix(fog_of_war_random(i + float2(0.0f, 1.0f)), fog_of_war_random(i + float2(1.0f, 1.0f)), u.x), u.y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float clouds(float2 p) {
    return fog_of_war_noise(p) * 0.5f + fog_of_war_noise(p * 2.03f + 7.1f) * 0.27f + fog_of_war_noise(p * 4.11f - 3.7f) * 0.15f + fog_of_war_noise(p * 8.3f + 1.3f) * 0.08f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float through(float v, float unknown, float known) {
    return select(mix(known, 0.0f, (v - 0.5f) * 2.0f), mix(unknown, known, v * 2.0f), v < 0.5f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float memory(float v) {
    return clamp(1.0f - abs(v - 0.5f) * 2.0f, 0.0f, 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 covered(float field, float2 p, float2 pixel, bool can_grade, S2_Look look) {
    int kind = int(look.pattern.x + 0.5f);
    float scale = max(look.pattern.y, 0.05f);
    float t = look.pattern.w;
    float v = field;
    if (((look.pattern.z > 0.0f) && (v > 0.01f)) && (v < 0.99f)) {
        v = clamp(v + (clouds(p * 0.35f / scale + float2(t * 0.05f, t * 0.03f)) - 0.5f) * look.pattern.z * 0.7f, 0.0f, 1.0f);
    }
    float over = through(v, look.cover.w, 0.0f);
    float old = through(v, 0.0f, look.explored.w);
    float3 wash = look.explored.xyz;
    if ((!can_grade) && (look.grade.x > 0.0f)) {
        old = max(old, memory(v) * look.grade.x * 0.45f);
        wash = mix(wash, look.tint.xyz * 0.42f, look.grade.x);
    }
    float3 cover = look.cover.xyz;
    if (kind == 1) {
        float2 q = p / (6.0f * scale) + float2(t * 0.012f, t * 0.007f);
        float n = clouds(q);
        float shade = clamp(0.75f + (n - clouds(q + float2(0.06f, 0.08f))) * 4.0f, 0.45f, 1.15f);
        cover = mix(look.second.xyz, look.cover.xyz, smoothstep(0.25f, 0.75f, n)) * shade;
        wash = mix(wash, wash * (0.8f + 0.4f * clouds(p / (3.0f * scale) - t * 0.01f)), look.second.w);
    } else {
        if (kind == 2) {
            cover = look.cover.xyz * (0.9f + 0.2f * clouds(p / (4.0f * scale)));
            cover = mix(cover, look.second.xyz, (1.0f - smoothstep(0.0f, 0.12f, fract((p.x + p.y) / (0.9f * scale)))) * 0.35f * look.second.w);
        } else if (kind == 3) {
            float2 f = fract(p / scale);
            float d = min(min(f.x, 1.0f - f.x), min(f.y, 1.0f - f.y));
            cover = mix(look.cover.xyz, look.second.xyz, (1.0f - smoothstep(0.0f, 0.04f, d)) * look.second.w);
        } else if (kind == 4) {
            int2 q = int2(int(pixel.x) % 4, int(pixel.y) % 4);
            int order = (q.x % 2) * 8 + (q.y % 2) * 4 + q.x / 2 * 2 + q.y / 2;
            float least = (float(order) + 0.5f) / 16.0f;
            over = select(0.0f, look.cover.w, over / max(look.cover.w, 0.001f) > least);
            old = select(0.0f, look.explored.w, old / max(look.explored.w, 0.001f) > least);
        }
    }
    if (((look.grade.z > 0.0f) && (old > 0.0f)) && ((int(pixel.y) % 3) == 0)) {
        old = max(old, look.grade.z);
        wash = wash * 0.5f;
    }
    float a = over + old * (1.0f - over);
    float3 c = (cover * over + wash * old * (1.0f - over)) / max(a, 0.0001f);
    if (look.edge.w > 0.0f) {
        float w = max(look.tint.w, 0.02f);
        float d1 = (v - 0.75f) / w;
        float d2 = (v - 0.25f) / w;
        float line = max(exp((-d1) * d1) * step(0.55f, v), exp((-d2) * d2) * 0.8f) * look.edge.w;
        c = mix(c, look.edge.xyz, line / max(a + line, 0.0001f));
        a = max(a, line);
    }
    return float4(c, a);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 graded(float3 c, float v, S2_Look look) {
    float old = select(memory(v), max(memory(v), 1.0f - v * 2.0f), v < 0.5f);
    return mix(c, float3(dot(c, float3(0.299f, 0.587f, 0.114f))) * look.tint.xyz, old * look.grade.x) * (1.0f - old * look.grade.y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Near near_lamp_buf0(constant float4* lamps, int i, float3 place) {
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
    return S3_Near{way, fade, sqrt(square)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 map_uv_buf1(constant float4* lamps, float2 place) {
    float2 uv = (place - lamps[0].xy) * lamps[0].z;
    return float2(uv.x, select(uv.y, 1.0f - uv.y, lamps[1].z > 0.5f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_GridLamp grid_lamp_buf2(constant float4* lamps, texture2d<float> light_map, int width, int at, float3 place, float3 n, bool inside, int taps) {
    S3_GridLamp lamp = S3_GridLamp{float3(0.0f), n, 0.0f, 1.0f};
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 bounced_buf3(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n) {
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
    for (int i = 0, i_end15 = 8; i < i_end15; i++) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Lit grid_light_buf4(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float4 from_probes = bounced_buf3(lamps, light_map, place, n);
    S3_Lit lit = S3_Lit{from_probes.xyz * bounce, float3(0.0f), from_probes.w};
    float3 cell = floor((place - lamps[21].xyz) * lamps[21].w);
    if (!inside_grid(cell, lamps[22].xyz)) {
        return lit;
    }
    int width = int(lamps[22].w);
    float4 head = number(light_map, width, cell_number(cell, lamps[22].xyz));
    float power = mix(8.0f, 256.0f, (1.0f - rough) * (1.0f - rough));
    for (int i = 0, i_end16 = int(head.y); i < i_end16; i++) {
        S3_GridLamp lamp = grid_lamp_buf2(lamps, light_map, width, int(head.x) + i * 2, place, n, false, 6);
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

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool has_grid_buf5(constant float4* lamps) {
#if defined(NEMI_MOBILE_SINGLE_COMPARE)
    {
        return false;
    }
#endif
    return lamps[22].x > 0.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 simple_light_buf6(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place, float3 n, float3 eye, float shine) {
    if (has_grid_buf5(lamps)) {
        S3_Lit lit = grid_light_buf4(lamps, light_map, place, n, eye, 0.5f, 1.0f);
        return lit.diffuse + lit.shine * shine;
    }
    float3 c = float3(0.0f);
    if (lamps[0].w > 0.5f) {
        float2 uv = map_uv_buf1(lamps, place.xz);
        float3 m = light_map.sample(light_sampler, uv, level(0.0f)).xyz * (lamps[1].y * map_fade(uv));
        c = m * (0.4f + 0.3f * max(n.y, 0.0f));
        if (shine > 0.6f) {
            float4 clouds_var = lamps[2];
            float wave_var = sin(place.x * 3.1f + clouds_var.x * 9.0f) * sin(place.z * 2.7f - clouds_var.y * 7.0f) + 0.6f * sin((place.x + place.z) * 4.7f - clouds_var.x * 13.0f);
            c = c + m * (shine * (0.25f + 0.35f * wave_var * wave_var));
        }
    }
    for (int i = 0, i_end17 = min(int(lamps[1].x), 8); i < i_end17; i++) {
        S3_Near lamp = near_lamp_buf0(lamps, i, place);
        float part = (max(dot(n, lamp.way), 0.0f) - 0.5f) * 0.6f;
        c = c + lamps[13 + i].xyz * (lamp.fade * (part + powr(max(dot(n, normalize(lamp.way + eye)), 0.0f), 40.0f) * shine));
    }
    return max(c, float3(0.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float cloud_shade_buf7(constant float4* lamps, float3 place) {
    float much = lamps[3].x;
    if (much <= 0.0f) {
        return 1.0f;
    }
    float4 clouds_var = lamps[2];
    float2 q = place.xz * clouds_var.z + clouds_var.xy;
    float v = (sin(q.x) * sin(q.y * 1.31f) + 0.6f * sin(q.x * 2.13f + q.y * 1.71f + 1.7f) * sin(q.y * 2.37f - q.x * 0.93f)) * 0.4f + 0.5f;
    return 1.0f - smoothstep(1.0f - clouds_var.w, 1.25f - clouds_var.w, v) * much;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Lit planet_light_buf8(Corner corner, Planet planet, S5_Frame frame, constant float4* lamps, texture2d<float> sun_map, texture2d<float> light_map, sampler light_sampler, texture2d<float> seen, sampler seen_sampler, texture2d<float> page, sampler page_sampler, texture2d<float> shade, sampler shade_sampler) {
    bool is_sea = planet.change.w > 0.5f;
    float3 q = corner.place - planet.body.xyz;
    float3 up = normalize(q);
    float3 qx = dfdx(q);
    float3 qy = dfdy(q);
    float3 n = normalize(corner.n);
    float hollow = float(1.0f);
    float steep = 1.0f - dot(n, up);
    float3 to_eye = frame.eye.xyz - corner.place;
    float distance_ = length(to_eye);
    float seconds = frame.eye.w;
    if (is_sea) {
        n = swell_normal(round_normal(q, up, seconds, clamp(1.0f - distance_ / 160.0f, 0.3f, 1.0f)), up, planet.swell, planet.swell_size.x, length(q));
    }
    S6_SunPlace at = sun_place(frame, corner.place, n, false);
    float3 paint = select(corner.colour.xyz, planet.water.xyz, is_sea);
    float foam = float(0.0f);
    if (is_sea) {
        float3 shallow = min(planet.water.xyz * float3(0.55f, 1.2f, 1.1f) + float3(0.06f, 0.12f, 0.1f), float3(1.0f));
        paint = mix(shallow, planet.water.xyz, smoothstep(0.0f, 2.5f, max(-corner.over_sea, 0.0f))) * (0.86f + 0.2f * round_patches(q, up, seconds));
        foam = smoothstep(-0.3f, 0.0f, corner.over_sea) * smoothstep(0.35f, 0.75f, round_foam(q, up, seconds));
        paint = mix(paint, float3(0.88f, 0.93f, 0.95f), foam * 0.8f);
    }
    float3 base = decode(paint);
    if ((!is_sea) && (planet.rock.w > 0.5f)) {
        base = mix(base, planet.rock.xyz, clamp(corner.colour.w, 0.0f, 1.0f));
    }
    float3 way = normalize(planet.sun.xyz);
    float3 eye = normalize(to_eye);
    float facing = max(dot(n, way), 0.0f);
    float lit = float(1.0f);
    if ((facing > 0.0f) && (planet.sun.w > 0.5f)) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    lit = lit * cloud_shade_buf7(lamps, corner.place);
    float day = mix(planet.air.w, 1.0f, smoothstep(-0.25f, 0.3f, dot(up, way)));
    float3 sun = decode(frame.sun_colour.xyz) * frame.sun.w;
    float3 around = mix(decode(frame.ground.xyz), decode(frame.sky.xyz), dot(n, up) * 0.5f + 0.5f) * day;
    if ((!is_sea) && (planet.baked.x > 0.5f)) {
        float2 uv = corner.uv * planet.baked_place.xy + planet.baked_place.zw;
        float4 made = page.sample(page_sampler, uv);
        around = made.xyz * (made.w * planet.baked.y);
        if (planet.baked.x > 2.5f) {
            lit = 0.0f;
        } else if (planet.baked.x > 1.5f) {
            lit = min(lit, shade.sample(shade_sampler, uv).x);
        }
    }
    float shine = select(planet.mode.x, 0.9f, is_sea);
    float glint = powr(max(dot(n, normalize(way + eye)), 0.0f), select(40.0f, 80.0f, is_sea)) * shine;
    float rim = powr(1.0f - max(dot(n, eye), 0.0f), 3.0f) * 0.25f;
    float3 c = base * (around + sun * facing * lit) + sun * glint * lit + around * rim * base;
    c = c + base * simple_light_buf6(lamps, light_map, light_sampler, corner.place, n, eye, shine);
    c = fogged(c, decode(frame.fog.xyz), frame.fog.w, distance_);
    float haze = (1.0f - exp((-distance_) * planet.mode.w)) * 0.6f;
    c = mix(c, decode(planet.air.xyz) * day, haze);
    float3 out = encode(tone(c, frame.sky.w > 0.5f));
    float alpha = float(1.0f);
    if (is_sea) {
        alpha = max(mix(planet.water.w, 1.0f, powr(1.0f - max(dot(n, eye), 0.0f), 4.0f)) * mix(0.35f, 1.0f, 1.0f - smoothstep(-0.35f, 0.0f, corner.over_sea)), foam * 0.9f);
    }
    float4 known = float4(0.0f, 0.0f, 0.0f, -1.0f);
    if (planet.mode.z > 0.5f) {
        float2 uv = corner.uv;
        if (planet.fog_colour.w > 0.5f) {
            uv = (floor(uv * planet.fog.zw) + 0.5f) / planet.fog.zw;
        }
        float v = seen.sample(seen_sampler, uv).x;
        float4 fog = covered(v, uv * planet.fog.zw, corner.position.xy, true, planet.look);
        out = mix(graded(out, v, planet.look), fog.xyz, fog.w);
        alpha = mix(alpha, 1.0f, fog.w);
    } else {
        if (!is_sea) {
            float3 d = base * around * exp((-distance_) * frame.fog.w) * (1.0f - haze);
            if (((((((((d.x >= 0.0f) && (d.y >= 0.0f)) && (d.z >= 0.0f)) && (d.x <= 65504.0f)) && (d.y <= 65504.0f)) && (d.z <= 65504.0f)) && (d.x <= out.x)) && (d.y <= out.y)) && (d.z <= out.z)) {
                known = float4(d, 1.0f);
            }
        }
    }
    return Lit{float4(out, alpha), n, known};
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Planet& planet [[buffer(1)]], constant S5_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> seen [[texture(2)]], sampler seen_sampler [[sampler(2)]], texture2d<float> page [[texture(4)]], sampler page_sampler [[sampler(4)]], texture2d<float> shade [[texture(9)]], sampler shade_sampler [[sampler(9)]]) {
    Lit lit = planet_light_buf8(corner, planet, frame, lamps, sun_map, light_map, light_sampler, seen, seen_sampler, page, page_sampler, shade, shade_sampler);
    if ((planet.change.w > 0.5f) && (corner.over_sea > 0.0f)) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    return lit.colour;
}

)"),
NEMI_MSL_SOURCE(R"(struct Sides {
    float3 q;
    float3 dx;
    float3 dy;
    float3 w;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 three_sides(texture2d<float> picture, sampler picture_sampler, Sides s, float metres) {
    float3 q = s.q / metres;
    float3 x = s.dx / metres;
    float3 y = s.dy / metres;
    return picture.sample(picture_sampler, q.zy, gradient2d(x.zy, y.zy)).xyz * s.w.x + picture.sample(picture_sampler, q.xz, gradient2d(x.xz, y.xz)).xyz * s.w.y + picture.sample(picture_sampler, q.xy, gradient2d(x.xy, y.xy)).xyz * s.w.z;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Lit planet_light_buf8(Corner corner, Planet planet, S5_Frame frame, constant float4* lamps, texture2d<float> sun_map, texture2d<float> light_map, sampler light_sampler, texture2d<float> seen, sampler seen_sampler, texture2d<float> page, sampler page_sampler, texture2d<float> layer0, texture2d<float> layer1, texture2d<float> layer2, texture2d<float> layer3, sampler layer_sampler, texture2d<float> shade, sampler shade_sampler, texture2d<float> cliff, sampler cliff_sampler) {
    bool is_sea = planet.change.w > 0.5f;
    float3 q = corner.place - planet.body.xyz;
    float3 up = normalize(q);
    float3 qx = dfdx(q);
    float3 qy = dfdy(q);
    float3 n = normalize(corner.n);
    float hollow = float(1.0f);
    float steep = 1.0f - dot(n, up);
    float3 to_eye = frame.eye.xyz - corner.place;
    float distance_ = length(to_eye);
    float seconds = frame.eye.w;
    if (is_sea) {
        n = swell_normal(round_normal(q, up, seconds, clamp(1.0f - distance_ / 160.0f, 0.3f, 1.0f)), up, planet.swell, planet.swell_size.x, length(q));
    }
    S6_SunPlace at = sun_place(frame, corner.place, n, false);
    float3 paint = select(corner.colour.xyz, planet.water.xyz, is_sea);
    {
        if ((!is_sea) && (planet.mode.y > 0.5f)) {
            float3 a = n * n * n * n;
            Sides s = Sides{q, qx, qy, a / (a.x + a.y + a.z)};
            float4 w = corner.materials / max(corner.materials.x + corner.materials.y + corner.materials.z + corner.materials.w, 0.0001f);
            float3 c = float3(0.0f);
            if (w.x > 0.002f) {
                c = c + w.x * three_sides(layer0, layer_sampler, s, planet.metres.x) * planet.tints[0].xyz;
            }
            if (w.y > 0.002f) {
                c = c + w.y * three_sides(layer1, layer_sampler, s, planet.metres.y) * planet.tints[1].xyz;
            }
            if (w.z > 0.002f) {
                c = c + w.z * three_sides(layer2, layer_sampler, s, planet.metres.z) * planet.tints[2].xyz;
            }
            if (w.w > 0.002f) {
                c = c + w.w * three_sides(layer3, layer_sampler, s, planet.metres.w) * planet.tints[3].xyz;
            }
            float rocky = smoothstep(planet.cliff.z, planet.cliff.w, steep);
            if (rocky > 0.002f) {
                c = mix(c, three_sides(cliff, cliff_sampler, s, planet.cliff.x) * planet.cliff_tint.xyz, rocky);
            }
            paint = mix(corner.colour.xyz, c, planet.cliff.y);
        }
    }
    float foam = float(0.0f);
    if (is_sea) {
        float3 shallow = min(planet.water.xyz * float3(0.55f, 1.2f, 1.1f) + float3(0.06f, 0.12f, 0.1f), float3(1.0f));
        paint = mix(shallow, planet.water.xyz, smoothstep(0.0f, 2.5f, max(-corner.over_sea, 0.0f))) * (0.86f + 0.2f * round_patches(q, up, seconds));
        foam = smoothstep(-0.3f, 0.0f, corner.over_sea) * smoothstep(0.35f, 0.75f, round_foam(q, up, seconds));
        paint = mix(paint, float3(0.88f, 0.93f, 0.95f), foam * 0.8f);
    }
    float3 base = decode(paint);
    if ((!is_sea) && (planet.rock.w > 0.5f)) {
        base = mix(base, planet.rock.xyz, clamp(corner.colour.w, 0.0f, 1.0f));
    }
    float3 way = normalize(planet.sun.xyz);
    float3 eye = normalize(to_eye);
    float facing = max(dot(n, way), 0.0f);
    float lit = float(1.0f);
    if ((facing > 0.0f) && (planet.sun.w > 0.5f)) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    lit = lit * cloud_shade_buf7(lamps, corner.place);
    float day = mix(planet.air.w, 1.0f, smoothstep(-0.25f, 0.3f, dot(up, way)));
    float3 sun = decode(frame.sun_colour.xyz) * frame.sun.w;
    float3 around = mix(decode(frame.ground.xyz), decode(frame.sky.xyz), dot(n, up) * 0.5f + 0.5f) * day;
    if ((!is_sea) && (planet.baked.x > 0.5f)) {
        float2 uv = corner.uv * planet.baked_place.xy + planet.baked_place.zw;
        float4 made = page.sample(page_sampler, uv);
        around = made.xyz * (made.w * planet.baked.y);
        if (planet.baked.x > 2.5f) {
            lit = 0.0f;
        } else if (planet.baked.x > 1.5f) {
            lit = min(lit, shade.sample(shade_sampler, uv).x);
        }
    }
    float shine = select(planet.mode.x, 0.9f, is_sea);
    float glint = powr(max(dot(n, normalize(way + eye)), 0.0f), select(40.0f, 80.0f, is_sea)) * shine;
    float rim = powr(1.0f - max(dot(n, eye), 0.0f), 3.0f) * 0.25f;
    float3 c = base * (around + sun * facing * lit) + sun * glint * lit + around * rim * base;
    c = c + base * simple_light_buf6(lamps, light_map, light_sampler, corner.place, n, eye, shine);
    c = fogged(c, decode(frame.fog.xyz), frame.fog.w, distance_);
    float haze = (1.0f - exp((-distance_) * planet.mode.w)) * 0.6f;
    c = mix(c, decode(planet.air.xyz) * day, haze);
    float3 out = encode(tone(c, frame.sky.w > 0.5f));
    float alpha = float(1.0f);
    if (is_sea) {
        alpha = max(mix(planet.water.w, 1.0f, powr(1.0f - max(dot(n, eye), 0.0f), 4.0f)) * mix(0.35f, 1.0f, 1.0f - smoothstep(-0.35f, 0.0f, corner.over_sea)), foam * 0.9f);
    }
    float4 known = float4(0.0f, 0.0f, 0.0f, -1.0f);
    if (planet.mode.z > 0.5f) {
        float2 uv = corner.uv;
        if (planet.fog_colour.w > 0.5f) {
            uv = (floor(uv * planet.fog.zw) + 0.5f) / planet.fog.zw;
        }
        float v = seen.sample(seen_sampler, uv).x;
        float4 fog = covered(v, uv * planet.fog.zw, corner.position.xy, true, planet.look);
        out = mix(graded(out, v, planet.look), fog.xyz, fog.w);
        alpha = mix(alpha, 1.0f, fog.w);
    } else {
        if (!is_sea) {
            float3 d = base * around * exp((-distance_) * frame.fog.w) * (1.0f - haze);
            if (((((((((d.x >= 0.0f) && (d.y >= 0.0f)) && (d.z >= 0.0f)) && (d.x <= 65504.0f)) && (d.y <= 65504.0f)) && (d.z <= 65504.0f)) && (d.x <= out.x)) && (d.y <= out.y)) && (d.z <= out.z)) {
                known = float4(d, 1.0f);
            }
        }
    }
    return Lit{float4(out, alpha), n, known};
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Planet& planet [[buffer(1)]], constant S5_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> seen [[texture(2)]], sampler seen_sampler [[sampler(2)]], texture2d<float> page [[texture(4)]], sampler page_sampler [[sampler(4)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> shade [[texture(9)]], sampler shade_sampler [[sampler(9)]], texture2d<float> cliff [[texture(13)]], sampler cliff_sampler [[sampler(13)]]) {
    Lit lit = planet_light_buf8(corner, planet, frame, lamps, sun_map, light_map, light_sampler, seen, seen_sampler, page, page_sampler, layer0, layer1, layer2, layer3, layer_sampler, shade, shade_sampler, cliff, cliff_sampler);
    if ((planet.change.w > 0.5f) && (corner.over_sea > 0.0f)) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    return lit.colour;
}

)"),
NEMI_MSL_SOURCE(R"(struct detail_vertex_in {
    float3 place [[attribute(0)]];
    float3 n [[attribute(1)]];
    float4 paint [[attribute(2)]];
    float3 coarse [[attribute(3)]];
    float2 uv [[attribute(4)]];
    float4 materials [[attribute(5)]];
    float2 detail_uv [[attribute(6)]];
};

)"),
NEMI_MSL_SOURCE(R"(vertex Corner vs_main(detail_vertex_in in_ [[stage_in]], constant Planet& planet [[buffer(1)]], constant S5_Frame& frame [[buffer(2)]]) {
    float3 place = in_.place;
    float3 n = in_.n;
    float4 paint = in_.paint;
    float3 coarse = in_.coarse;
    float2 uv = in_.uv;
    float4 materials = in_.materials;
    float2 detail_uv = in_.detail_uv;
    return corner_of(place, n, paint, coarse, uv, materials, detail_uv, planet, frame);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Lit planet_light_buf8(Corner corner, Planet planet, S5_Frame frame, constant float4* lamps, texture2d<float> sun_map, texture2d<float> light_map, sampler light_sampler, texture2d<float> seen, sampler seen_sampler, texture2d<float> slopes, sampler slopes_sampler, texture2d<float> page, sampler page_sampler, texture2d<float> shade, sampler shade_sampler) {
    bool is_sea = planet.change.w > 0.5f;
    float3 q = corner.place - planet.body.xyz;
    float3 up = normalize(q);
    float3 qx = dfdx(q);
    float3 qy = dfdy(q);
    float3 n = normalize(corner.n);
    float hollow = float(1.0f);
    {
        float4 t = slopes.sample(slopes_sampler, corner.detail_uv);
        n = normalize((planet.model * float4(t.xyz * 2.0f - 1.0f, 0.0f)).xyz);
        hollow = mix(1.0f, 0.55f + 0.9f * t.w, planet.detail.x);
    }
    float steep = 1.0f - dot(n, up);
    float3 to_eye = frame.eye.xyz - corner.place;
    float distance_ = length(to_eye);
    float seconds = frame.eye.w;
    if (is_sea) {
        n = swell_normal(round_normal(q, up, seconds, clamp(1.0f - distance_ / 160.0f, 0.3f, 1.0f)), up, planet.swell, planet.swell_size.x, length(q));
    }
    S6_SunPlace at = sun_place(frame, corner.place, n, false);
    float3 paint = select(corner.colour.xyz, planet.water.xyz, is_sea);
    {
        paint = mix(paint, planet.rock.xyz, smoothstep(planet.detail.z, planet.detail.w, steep) * planet.detail.y) * hollow;
    }
    float foam = float(0.0f);
    if (is_sea) {
        float3 shallow = min(planet.water.xyz * float3(0.55f, 1.2f, 1.1f) + float3(0.06f, 0.12f, 0.1f), float3(1.0f));
        paint = mix(shallow, planet.water.xyz, smoothstep(0.0f, 2.5f, max(-corner.over_sea, 0.0f))) * (0.86f + 0.2f * round_patches(q, up, seconds));
        foam = smoothstep(-0.3f, 0.0f, corner.over_sea) * smoothstep(0.35f, 0.75f, round_foam(q, up, seconds));
        paint = mix(paint, float3(0.88f, 0.93f, 0.95f), foam * 0.8f);
    }
    float3 base = decode(paint);
    if ((!is_sea) && (planet.rock.w > 0.5f)) {
        base = mix(base, planet.rock.xyz, clamp(corner.colour.w, 0.0f, 1.0f));
    }
    float3 way = normalize(planet.sun.xyz);
    float3 eye = normalize(to_eye);
    float facing = max(dot(n, way), 0.0f);
    float lit = float(1.0f);
    if ((facing > 0.0f) && (planet.sun.w > 0.5f)) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    lit = lit * cloud_shade_buf7(lamps, corner.place);
    float day = mix(planet.air.w, 1.0f, smoothstep(-0.25f, 0.3f, dot(up, way)));
    float3 sun = decode(frame.sun_colour.xyz) * frame.sun.w;
    float3 around = mix(decode(frame.ground.xyz), decode(frame.sky.xyz), dot(n, up) * 0.5f + 0.5f) * day;
    if ((!is_sea) && (planet.baked.x > 0.5f)) {
        float2 uv = corner.uv * planet.baked_place.xy + planet.baked_place.zw;
        float4 made = page.sample(page_sampler, uv);
        around = made.xyz * (made.w * planet.baked.y);
        if (planet.baked.x > 2.5f) {
            lit = 0.0f;
        } else if (planet.baked.x > 1.5f) {
            lit = min(lit, shade.sample(shade_sampler, uv).x);
        }
    }
    float shine = select(planet.mode.x, 0.9f, is_sea);
    float glint = powr(max(dot(n, normalize(way + eye)), 0.0f), select(40.0f, 80.0f, is_sea)) * shine;
    float rim = powr(1.0f - max(dot(n, eye), 0.0f), 3.0f) * 0.25f;
    float3 c = base * (around + sun * facing * lit) + sun * glint * lit + around * rim * base;
    c = c + base * simple_light_buf6(lamps, light_map, light_sampler, corner.place, n, eye, shine);
    c = fogged(c, decode(frame.fog.xyz), frame.fog.w, distance_);
    float haze = (1.0f - exp((-distance_) * planet.mode.w)) * 0.6f;
    c = mix(c, decode(planet.air.xyz) * day, haze);
    float3 out = encode(tone(c, frame.sky.w > 0.5f));
    float alpha = float(1.0f);
    if (is_sea) {
        alpha = max(mix(planet.water.w, 1.0f, powr(1.0f - max(dot(n, eye), 0.0f), 4.0f)) * mix(0.35f, 1.0f, 1.0f - smoothstep(-0.35f, 0.0f, corner.over_sea)), foam * 0.9f);
    }
    float4 known = float4(0.0f, 0.0f, 0.0f, -1.0f);
    if (planet.mode.z > 0.5f) {
        float2 uv = corner.uv;
        if (planet.fog_colour.w > 0.5f) {
            uv = (floor(uv * planet.fog.zw) + 0.5f) / planet.fog.zw;
        }
        float v = seen.sample(seen_sampler, uv).x;
        float4 fog = covered(v, uv * planet.fog.zw, corner.position.xy, true, planet.look);
        out = mix(graded(out, v, planet.look), fog.xyz, fog.w);
        alpha = mix(alpha, 1.0f, fog.w);
    } else {
        if (!is_sea) {
            float3 d = base * around * exp((-distance_) * frame.fog.w) * (1.0f - haze);
            if (((((((((d.x >= 0.0f) && (d.y >= 0.0f)) && (d.z >= 0.0f)) && (d.x <= 65504.0f)) && (d.y <= 65504.0f)) && (d.z <= 65504.0f)) && (d.x <= out.x)) && (d.y <= out.y)) && (d.z <= out.z)) {
                known = float4(d, 1.0f);
            }
        }
    }
    return Lit{float4(out, alpha), n, known};
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Planet& planet [[buffer(1)]], constant S5_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> seen [[texture(2)]], sampler seen_sampler [[sampler(2)]], texture2d<float> slopes [[texture(3)]], sampler slopes_sampler [[sampler(3)]], texture2d<float> page [[texture(4)]], sampler page_sampler [[sampler(4)]], texture2d<float> shade [[texture(9)]], sampler shade_sampler [[sampler(9)]]) {
    Lit lit = planet_light_buf8(corner, planet, frame, lamps, sun_map, light_map, light_sampler, seen, seen_sampler, slopes, slopes_sampler, page, page_sampler, shade, shade_sampler);
    if ((planet.change.w > 0.5f) && (corner.over_sea > 0.0f)) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    return lit.colour;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Lit planet_light_buf8(Corner corner, Planet planet, S5_Frame frame, constant float4* lamps, texture2d<float> sun_map, texture2d<float> light_map, sampler light_sampler, texture2d<float> seen, sampler seen_sampler, texture2d<float> slopes, sampler slopes_sampler, texture2d<float> page, sampler page_sampler, texture2d<float> layer0, texture2d<float> layer1, texture2d<float> layer2, texture2d<float> layer3, sampler layer_sampler, texture2d<float> shade, sampler shade_sampler, texture2d<float> cliff, sampler cliff_sampler) {
    bool is_sea = planet.change.w > 0.5f;
    float3 q = corner.place - planet.body.xyz;
    float3 up = normalize(q);
    float3 qx = dfdx(q);
    float3 qy = dfdy(q);
    float3 n = normalize(corner.n);
    float hollow = float(1.0f);
    {
        float4 t = slopes.sample(slopes_sampler, corner.detail_uv);
        n = normalize((planet.model * float4(t.xyz * 2.0f - 1.0f, 0.0f)).xyz);
        hollow = mix(1.0f, 0.55f + 0.9f * t.w, planet.detail.x);
    }
    float steep = 1.0f - dot(n, up);
    float3 to_eye = frame.eye.xyz - corner.place;
    float distance_ = length(to_eye);
    float seconds = frame.eye.w;
    if (is_sea) {
        n = swell_normal(round_normal(q, up, seconds, clamp(1.0f - distance_ / 160.0f, 0.3f, 1.0f)), up, planet.swell, planet.swell_size.x, length(q));
    }
    S6_SunPlace at = sun_place(frame, corner.place, n, false);
    float3 paint = select(corner.colour.xyz, planet.water.xyz, is_sea);
    {
        if ((!is_sea) && (planet.mode.y > 0.5f)) {
            float3 a = n * n * n * n;
            Sides s = Sides{q, qx, qy, a / (a.x + a.y + a.z)};
            float4 w = corner.materials / max(corner.materials.x + corner.materials.y + corner.materials.z + corner.materials.w, 0.0001f);
            float3 c = float3(0.0f);
            if (w.x > 0.002f) {
                c = c + w.x * three_sides(layer0, layer_sampler, s, planet.metres.x) * planet.tints[0].xyz;
            }
            if (w.y > 0.002f) {
                c = c + w.y * three_sides(layer1, layer_sampler, s, planet.metres.y) * planet.tints[1].xyz;
            }
            if (w.z > 0.002f) {
                c = c + w.z * three_sides(layer2, layer_sampler, s, planet.metres.z) * planet.tints[2].xyz;
            }
            if (w.w > 0.002f) {
                c = c + w.w * three_sides(layer3, layer_sampler, s, planet.metres.w) * planet.tints[3].xyz;
            }
            float rocky = smoothstep(planet.cliff.z, planet.cliff.w, steep);
            if (rocky > 0.002f) {
                c = mix(c, three_sides(cliff, cliff_sampler, s, planet.cliff.x) * planet.cliff_tint.xyz, rocky);
            }
            paint = mix(corner.colour.xyz, c, planet.cliff.y);
        }
    }
    {
        paint = mix(paint, planet.rock.xyz, smoothstep(planet.detail.z, planet.detail.w, steep) * planet.detail.y) * hollow;
    }
    float foam = float(0.0f);
    if (is_sea) {
        float3 shallow = min(planet.water.xyz * float3(0.55f, 1.2f, 1.1f) + float3(0.06f, 0.12f, 0.1f), float3(1.0f));
        paint = mix(shallow, planet.water.xyz, smoothstep(0.0f, 2.5f, max(-corner.over_sea, 0.0f))) * (0.86f + 0.2f * round_patches(q, up, seconds));
        foam = smoothstep(-0.3f, 0.0f, corner.over_sea) * smoothstep(0.35f, 0.75f, round_foam(q, up, seconds));
        paint = mix(paint, float3(0.88f, 0.93f, 0.95f), foam * 0.8f);
    }
    float3 base = decode(paint);
    if ((!is_sea) && (planet.rock.w > 0.5f)) {
        base = mix(base, planet.rock.xyz, clamp(corner.colour.w, 0.0f, 1.0f));
    }
    float3 way = normalize(planet.sun.xyz);
    float3 eye = normalize(to_eye);
    float facing = max(dot(n, way), 0.0f);
    float lit = float(1.0f);
    if ((facing > 0.0f) && (planet.sun.w > 0.5f)) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    lit = lit * cloud_shade_buf7(lamps, corner.place);
    float day = mix(planet.air.w, 1.0f, smoothstep(-0.25f, 0.3f, dot(up, way)));
    float3 sun = decode(frame.sun_colour.xyz) * frame.sun.w;
    float3 around = mix(decode(frame.ground.xyz), decode(frame.sky.xyz), dot(n, up) * 0.5f + 0.5f) * day;
    if ((!is_sea) && (planet.baked.x > 0.5f)) {
        float2 uv = corner.uv * planet.baked_place.xy + planet.baked_place.zw;
        float4 made = page.sample(page_sampler, uv);
        around = made.xyz * (made.w * planet.baked.y);
        if (planet.baked.x > 2.5f) {
            lit = 0.0f;
        } else if (planet.baked.x > 1.5f) {
            lit = min(lit, shade.sample(shade_sampler, uv).x);
        }
    }
    float shine = select(planet.mode.x, 0.9f, is_sea);
    float glint = powr(max(dot(n, normalize(way + eye)), 0.0f), select(40.0f, 80.0f, is_sea)) * shine;
    float rim = powr(1.0f - max(dot(n, eye), 0.0f), 3.0f) * 0.25f;
    float3 c = base * (around + sun * facing * lit) + sun * glint * lit + around * rim * base;
    c = c + base * simple_light_buf6(lamps, light_map, light_sampler, corner.place, n, eye, shine);
    c = fogged(c, decode(frame.fog.xyz), frame.fog.w, distance_);
    float haze = (1.0f - exp((-distance_) * planet.mode.w)) * 0.6f;
    c = mix(c, decode(planet.air.xyz) * day, haze);
    float3 out = encode(tone(c, frame.sky.w > 0.5f));
    float alpha = float(1.0f);
    if (is_sea) {
        alpha = max(mix(planet.water.w, 1.0f, powr(1.0f - max(dot(n, eye), 0.0f), 4.0f)) * mix(0.35f, 1.0f, 1.0f - smoothstep(-0.35f, 0.0f, corner.over_sea)), foam * 0.9f);
    }
    float4 known = float4(0.0f, 0.0f, 0.0f, -1.0f);
    if (planet.mode.z > 0.5f) {
        float2 uv = corner.uv;
        if (planet.fog_colour.w > 0.5f) {
            uv = (floor(uv * planet.fog.zw) + 0.5f) / planet.fog.zw;
        }
        float v = seen.sample(seen_sampler, uv).x;
        float4 fog = covered(v, uv * planet.fog.zw, corner.position.xy, true, planet.look);
        out = mix(graded(out, v, planet.look), fog.xyz, fog.w);
        alpha = mix(alpha, 1.0f, fog.w);
    } else {
        if (!is_sea) {
            float3 d = base * around * exp((-distance_) * frame.fog.w) * (1.0f - haze);
            if (((((((((d.x >= 0.0f) && (d.y >= 0.0f)) && (d.z >= 0.0f)) && (d.x <= 65504.0f)) && (d.y <= 65504.0f)) && (d.z <= 65504.0f)) && (d.x <= out.x)) && (d.y <= out.y)) && (d.z <= out.z)) {
                known = float4(d, 1.0f);
            }
        }
    }
    return Lit{float4(out, alpha), n, known};
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Planet& planet [[buffer(1)]], constant S5_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> seen [[texture(2)]], sampler seen_sampler [[sampler(2)]], texture2d<float> slopes [[texture(3)]], sampler slopes_sampler [[sampler(3)]], texture2d<float> page [[texture(4)]], sampler page_sampler [[sampler(4)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> shade [[texture(9)]], sampler shade_sampler [[sampler(9)]], texture2d<float> cliff [[texture(13)]], sampler cliff_sampler [[sampler(13)]]) {
    Lit lit = planet_light_buf8(corner, planet, frame, lamps, sun_map, light_map, light_sampler, seen, seen_sampler, slopes, slopes_sampler, page, page_sampler, layer0, layer1, layer2, layer3, layer_sampler, shade, shade_sampler, cliff, cliff_sampler);
    if ((planet.change.w > 0.5f) && (corner.over_sea > 0.0f)) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    return lit.colour;
}

)"),
NEMI_MSL_SOURCE(R"(struct Replay {
    float4 colour [[color(0)]];
    float4 surface [[color(1)]];
    float4 around [[color(2)]];
};

)"),
NEMI_MSL_SOURCE(R"(#if NEMI_HDR
inline __attribute__((always_inline)) float2 on_octahedron(float3 n) {
    float2 p = n.xy / max(abs(n.x) + abs(n.y) + abs(n.z), 1e-8f);
    if (n.z >= 0.0f) {
        return p;
    }
    return (1.0f - abs(p.yx)) * float2(select(-1.0f, 1.0f, p.x >= 0.0f), select(-1.0f, 1.0f, p.y >= 0.0f));
}

)"),
NEMI_MSL_SOURCE(R"(#endif
inline __attribute__((always_inline)) S3_Near near_lamp_buf0_res(constant float4* lamps, int i, float3 place) {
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
    return S3_Near{way, fade, sqrt(square)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 map_uv_buf1_res(constant float4* lamps, float2 place) {
    float2 uv = (place - lamps[0].xy) * lamps[0].z;
    return float2(uv.x, select(uv.y, 1.0f - uv.y, lamps[1].z > 0.5f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_GridLamp grid_lamp_buf2_res(constant float4* lamps, texture2d<float> light_map, int width, int at, float3 place, float3 n, bool inside, int taps) {
    S3_GridLamp lamp = S3_GridLamp{float3(0.0f), n, 0.0f, 1.0f};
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 bounced_buf3_res(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n) {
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
    for (int i = 0, i_end18 = 8; i < i_end18; i++) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Lit grid_light_buf4_res(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float4 from_probes = bounced_buf3_res(lamps, light_map, place, n);
    S3_Lit lit = S3_Lit{from_probes.xyz * bounce, float3(0.0f), from_probes.w};
    float3 cell = floor((place - lamps[21].xyz) * lamps[21].w);
    if (!inside_grid(cell, lamps[22].xyz)) {
        return lit;
    }
    int width = int(lamps[22].w);
    float4 head = number(light_map, width, cell_number(cell, lamps[22].xyz));
    float power = mix(8.0f, 256.0f, (1.0f - rough) * (1.0f - rough));
    for (int i = 0, i_end19 = int(head.y); i < i_end19; i++) {
        S3_GridLamp lamp = grid_lamp_buf2_res(lamps, light_map, width, int(head.x) + i * 2, place, n, false, 6);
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

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool has_grid_buf5_res(constant float4* lamps) {
#if defined(NEMI_MOBILE_SINGLE_COMPARE)
    {
        return false;
    }
#endif
    return lamps[22].x > 0.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 simple_light_buf6_res(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place, float3 n, float3 eye, float shine) {
    if (has_grid_buf5_res(lamps)) {
        S3_Lit lit = grid_light_buf4_res(lamps, light_map, place, n, eye, 0.5f, 1.0f);
        return lit.diffuse + lit.shine * shine;
    }
    float3 c = float3(0.0f);
    if (lamps[0].w > 0.5f) {
        float2 uv = map_uv_buf1_res(lamps, place.xz);
        float3 m = light_map.sample(light_sampler, uv, level(0.0f)).xyz * (lamps[1].y * map_fade(uv));
        c = m * (0.4f + 0.3f * max(n.y, 0.0f));
        if (shine > 0.6f) {
            float4 clouds_var = lamps[2];
            float wave_var = sin(place.x * 3.1f + clouds_var.x * 9.0f) * sin(place.z * 2.7f - clouds_var.y * 7.0f) + 0.6f * sin((place.x + place.z) * 4.7f - clouds_var.x * 13.0f);
            c = c + m * (shine * (0.25f + 0.35f * wave_var * wave_var));
        }
    }
    for (int i = 0, i_end20 = min(int(lamps[1].x), 8); i < i_end20; i++) {
        S3_Near lamp = near_lamp_buf0_res(lamps, i, place);
        float part = (max(dot(n, lamp.way), 0.0f) - 0.5f) * 0.6f;
        c = c + lamps[13 + i].xyz * (lamp.fade * (part + powr(max(dot(n, normalize(lamp.way + eye)), 0.0f), 40.0f) * shine));
    }
    return max(c, float3(0.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float cloud_shade_buf7_res(constant float4* lamps, float3 place) {
    float much = lamps[3].x;
    if (much <= 0.0f) {
        return 1.0f;
    }
    float4 clouds_var = lamps[2];
    float2 q = place.xz * clouds_var.z + clouds_var.xy;
    float v = (sin(q.x) * sin(q.y * 1.31f) + 0.6f * sin(q.x * 2.13f + q.y * 1.71f + 1.7f) * sin(q.y * 2.37f - q.x * 0.93f)) * 0.4f + 0.5f;
    return 1.0f - smoothstep(1.0f - clouds_var.w, 1.25f - clouds_var.w, v) * much;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Lit planet_light_buf8_res(Corner corner, Planet planet, S5_Frame frame, constant float4* lamps, texture2d<float> sun_map, texture2d<float> light_map, sampler light_sampler, texture2d<float> seen, sampler seen_sampler, texture2d<float> page, sampler page_sampler, texture2d<float> shade, sampler shade_sampler) {
    bool is_sea = planet.change.w > 0.5f;
    float3 q = corner.place - planet.body.xyz;
    float3 up = normalize(q);
    float3 qx = dfdx(q);
    float3 qy = dfdy(q);
    float3 n = normalize(corner.n);
    float hollow = float(1.0f);
    float steep = 1.0f - dot(n, up);
    float3 to_eye = frame.eye.xyz - corner.place;
    float distance_ = length(to_eye);
    float seconds = frame.eye.w;
    if (is_sea) {
        n = swell_normal(round_normal(q, up, seconds, clamp(1.0f - distance_ / 160.0f, 0.3f, 1.0f)), up, planet.swell, planet.swell_size.x, length(q));
    }
    S6_SunPlace at = sun_place(frame, corner.place, n, false);
    float3 paint = select(corner.colour.xyz, planet.water.xyz, is_sea);
    float foam = float(0.0f);
    if (is_sea) {
        float3 shallow = min(planet.water.xyz * float3(0.55f, 1.2f, 1.1f) + float3(0.06f, 0.12f, 0.1f), float3(1.0f));
        paint = mix(shallow, planet.water.xyz, smoothstep(0.0f, 2.5f, max(-corner.over_sea, 0.0f))) * (0.86f + 0.2f * round_patches(q, up, seconds));
        foam = smoothstep(-0.3f, 0.0f, corner.over_sea) * smoothstep(0.35f, 0.75f, round_foam(q, up, seconds));
        paint = mix(paint, float3(0.88f, 0.93f, 0.95f), foam * 0.8f);
    }
    float3 base = decode(paint);
    if ((!is_sea) && (planet.rock.w > 0.5f)) {
        base = mix(base, planet.rock.xyz, clamp(corner.colour.w, 0.0f, 1.0f));
    }
    float3 way = normalize(planet.sun.xyz);
    float3 eye = normalize(to_eye);
    float facing = max(dot(n, way), 0.0f);
    float lit = float(1.0f);
    if ((facing > 0.0f) && (planet.sun.w > 0.5f)) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    lit = lit * cloud_shade_buf7_res(lamps, corner.place);
    float day = mix(planet.air.w, 1.0f, smoothstep(-0.25f, 0.3f, dot(up, way)));
    float3 sun = decode(frame.sun_colour.xyz) * frame.sun.w;
    float3 around = mix(decode(frame.ground.xyz), decode(frame.sky.xyz), dot(n, up) * 0.5f + 0.5f) * day;
    if ((!is_sea) && (planet.baked.x > 0.5f)) {
        float2 uv = corner.uv * planet.baked_place.xy + planet.baked_place.zw;
        float4 made = page.sample(page_sampler, uv);
        around = made.xyz * (made.w * planet.baked.y);
        if (planet.baked.x > 2.5f) {
            lit = 0.0f;
        } else if (planet.baked.x > 1.5f) {
            lit = min(lit, shade.sample(shade_sampler, uv).x);
        }
    }
    float shine = select(planet.mode.x, 0.9f, is_sea);
    float glint = powr(max(dot(n, normalize(way + eye)), 0.0f), select(40.0f, 80.0f, is_sea)) * shine;
    float rim = powr(1.0f - max(dot(n, eye), 0.0f), 3.0f) * 0.25f;
    float3 c = base * (around + sun * facing * lit) + sun * glint * lit + around * rim * base;
    c = c + base * simple_light_buf6_res(lamps, light_map, light_sampler, corner.place, n, eye, shine);
    c = fogged(c, decode(frame.fog.xyz), frame.fog.w, distance_);
    float haze = (1.0f - exp((-distance_) * planet.mode.w)) * 0.6f;
    c = mix(c, decode(planet.air.xyz) * day, haze);
    float3 out = encode(tone(c, frame.sky.w > 0.5f));
    float alpha = float(1.0f);
    if (is_sea) {
        alpha = max(mix(planet.water.w, 1.0f, powr(1.0f - max(dot(n, eye), 0.0f), 4.0f)) * mix(0.35f, 1.0f, 1.0f - smoothstep(-0.35f, 0.0f, corner.over_sea)), foam * 0.9f);
    }
    float4 known = float4(0.0f, 0.0f, 0.0f, -1.0f);
    if (planet.mode.z > 0.5f) {
        float2 uv = corner.uv;
        if (planet.fog_colour.w > 0.5f) {
            uv = (floor(uv * planet.fog.zw) + 0.5f) / planet.fog.zw;
        }
        float v = seen.sample(seen_sampler, uv).x;
        float4 fog = covered(v, uv * planet.fog.zw, corner.position.xy, true, planet.look);
        out = mix(graded(out, v, planet.look), fog.xyz, fog.w);
        alpha = mix(alpha, 1.0f, fog.w);
    } else {
        if (!is_sea) {
            float3 d = base * around * exp((-distance_) * frame.fog.w) * (1.0f - haze);
            if (((((((((d.x >= 0.0f) && (d.y >= 0.0f)) && (d.z >= 0.0f)) && (d.x <= 65504.0f)) && (d.y <= 65504.0f)) && (d.z <= 65504.0f)) && (d.x <= out.x)) && (d.y <= out.y)) && (d.z <= out.z)) {
                known = float4(d, 1.0f);
            }
        }
    }
    return Lit{float4(out, alpha), n, known};
}

)"),
NEMI_MSL_SOURCE(R"(#if NEMI_HDR
fragment Replay fs_main(Corner corner [[stage_in]], constant Planet& planet [[buffer(1)]], constant S5_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> seen [[texture(2)]], sampler seen_sampler [[sampler(2)]], texture2d<float> page [[texture(4)]], sampler page_sampler [[sampler(4)]], texture2d<float> shade [[texture(9)]], sampler shade_sampler [[sampler(9)]]) {
    Lit lit = planet_light_buf8_res(corner, planet, frame, lamps, sun_map, light_map, light_sampler, seen, seen_sampler, page, page_sampler, shade, shade_sampler);
    if ((planet.change.w > 0.5f) && (corner.over_sea > 0.0f)) {
        {
            discard_fragment();
            return Replay{float4(0.0f), float4(0.0f), float4(0.0f)};
        }
    }
    if ((lit.around.w > 0.0f)) {
        return Replay{lit.colour, float4(on_octahedron(lit.n), 0.8f, 0.0f), lit.around};
    }
    return Replay{lit.colour, float4(0.0f), float4(0.0f, 0.0f, 0.0f, -1.0f)};
}

)"),
NEMI_MSL_SOURCE(R"(#endif
#if !NEMI_HDR
fragment Replay fs_main(Corner corner [[stage_in]], constant Planet& planet [[buffer(1)]], constant S5_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> seen [[texture(2)]], sampler seen_sampler [[sampler(2)]], texture2d<float> page [[texture(4)]], sampler page_sampler [[sampler(4)]], texture2d<float> shade [[texture(9)]], sampler shade_sampler [[sampler(9)]]) {
    Lit lit = planet_light_buf8_res(corner, planet, frame, lamps, sun_map, light_map, light_sampler, seen, seen_sampler, page, page_sampler, shade, shade_sampler);
    if ((planet.change.w > 0.5f) && (corner.over_sea > 0.0f)) {
        {
            discard_fragment();
            return Replay{float4(0.0f), float4(0.0f), float4(0.0f)};
        }
    }
    return Replay{lit.colour, float4(0.0f), float4(0.0f, 0.0f, 0.0f, -1.0f)};
}

)"),
NEMI_MSL_SOURCE(R"(#endif

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Lit planet_light_buf8_res(Corner corner, Planet planet, S5_Frame frame, constant float4* lamps, texture2d<float> sun_map, texture2d<float> light_map, sampler light_sampler, texture2d<float> seen, sampler seen_sampler, texture2d<float> page, sampler page_sampler, texture2d<float> layer0, texture2d<float> layer1, texture2d<float> layer2, texture2d<float> layer3, sampler layer_sampler, texture2d<float> shade, sampler shade_sampler, texture2d<float> cliff, sampler cliff_sampler) {
    bool is_sea = planet.change.w > 0.5f;
    float3 q = corner.place - planet.body.xyz;
    float3 up = normalize(q);
    float3 qx = dfdx(q);
    float3 qy = dfdy(q);
    float3 n = normalize(corner.n);
    float hollow = float(1.0f);
    float steep = 1.0f - dot(n, up);
    float3 to_eye = frame.eye.xyz - corner.place;
    float distance_ = length(to_eye);
    float seconds = frame.eye.w;
    if (is_sea) {
        n = swell_normal(round_normal(q, up, seconds, clamp(1.0f - distance_ / 160.0f, 0.3f, 1.0f)), up, planet.swell, planet.swell_size.x, length(q));
    }
    S6_SunPlace at = sun_place(frame, corner.place, n, false);
    float3 paint = select(corner.colour.xyz, planet.water.xyz, is_sea);
    {
        if ((!is_sea) && (planet.mode.y > 0.5f)) {
            float3 a = n * n * n * n;
            Sides s = Sides{q, qx, qy, a / (a.x + a.y + a.z)};
            float4 w = corner.materials / max(corner.materials.x + corner.materials.y + corner.materials.z + corner.materials.w, 0.0001f);
            float3 c = float3(0.0f);
            if (w.x > 0.002f) {
                c = c + w.x * three_sides(layer0, layer_sampler, s, planet.metres.x) * planet.tints[0].xyz;
            }
            if (w.y > 0.002f) {
                c = c + w.y * three_sides(layer1, layer_sampler, s, planet.metres.y) * planet.tints[1].xyz;
            }
            if (w.z > 0.002f) {
                c = c + w.z * three_sides(layer2, layer_sampler, s, planet.metres.z) * planet.tints[2].xyz;
            }
            if (w.w > 0.002f) {
                c = c + w.w * three_sides(layer3, layer_sampler, s, planet.metres.w) * planet.tints[3].xyz;
            }
            float rocky = smoothstep(planet.cliff.z, planet.cliff.w, steep);
            if (rocky > 0.002f) {
                c = mix(c, three_sides(cliff, cliff_sampler, s, planet.cliff.x) * planet.cliff_tint.xyz, rocky);
            }
            paint = mix(corner.colour.xyz, c, planet.cliff.y);
        }
    }
    float foam = float(0.0f);
    if (is_sea) {
        float3 shallow = min(planet.water.xyz * float3(0.55f, 1.2f, 1.1f) + float3(0.06f, 0.12f, 0.1f), float3(1.0f));
        paint = mix(shallow, planet.water.xyz, smoothstep(0.0f, 2.5f, max(-corner.over_sea, 0.0f))) * (0.86f + 0.2f * round_patches(q, up, seconds));
        foam = smoothstep(-0.3f, 0.0f, corner.over_sea) * smoothstep(0.35f, 0.75f, round_foam(q, up, seconds));
        paint = mix(paint, float3(0.88f, 0.93f, 0.95f), foam * 0.8f);
    }
    float3 base = decode(paint);
    if ((!is_sea) && (planet.rock.w > 0.5f)) {
        base = mix(base, planet.rock.xyz, clamp(corner.colour.w, 0.0f, 1.0f));
    }
    float3 way = normalize(planet.sun.xyz);
    float3 eye = normalize(to_eye);
    float facing = max(dot(n, way), 0.0f);
    float lit = float(1.0f);
    if ((facing > 0.0f) && (planet.sun.w > 0.5f)) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    lit = lit * cloud_shade_buf7_res(lamps, corner.place);
    float day = mix(planet.air.w, 1.0f, smoothstep(-0.25f, 0.3f, dot(up, way)));
    float3 sun = decode(frame.sun_colour.xyz) * frame.sun.w;
    float3 around = mix(decode(frame.ground.xyz), decode(frame.sky.xyz), dot(n, up) * 0.5f + 0.5f) * day;
    if ((!is_sea) && (planet.baked.x > 0.5f)) {
        float2 uv = corner.uv * planet.baked_place.xy + planet.baked_place.zw;
        float4 made = page.sample(page_sampler, uv);
        around = made.xyz * (made.w * planet.baked.y);
        if (planet.baked.x > 2.5f) {
            lit = 0.0f;
        } else if (planet.baked.x > 1.5f) {
            lit = min(lit, shade.sample(shade_sampler, uv).x);
        }
    }
    float shine = select(planet.mode.x, 0.9f, is_sea);
    float glint = powr(max(dot(n, normalize(way + eye)), 0.0f), select(40.0f, 80.0f, is_sea)) * shine;
    float rim = powr(1.0f - max(dot(n, eye), 0.0f), 3.0f) * 0.25f;
    float3 c = base * (around + sun * facing * lit) + sun * glint * lit + around * rim * base;
    c = c + base * simple_light_buf6_res(lamps, light_map, light_sampler, corner.place, n, eye, shine);
    c = fogged(c, decode(frame.fog.xyz), frame.fog.w, distance_);
    float haze = (1.0f - exp((-distance_) * planet.mode.w)) * 0.6f;
    c = mix(c, decode(planet.air.xyz) * day, haze);
    float3 out = encode(tone(c, frame.sky.w > 0.5f));
    float alpha = float(1.0f);
    if (is_sea) {
        alpha = max(mix(planet.water.w, 1.0f, powr(1.0f - max(dot(n, eye), 0.0f), 4.0f)) * mix(0.35f, 1.0f, 1.0f - smoothstep(-0.35f, 0.0f, corner.over_sea)), foam * 0.9f);
    }
    float4 known = float4(0.0f, 0.0f, 0.0f, -1.0f);
    if (planet.mode.z > 0.5f) {
        float2 uv = corner.uv;
        if (planet.fog_colour.w > 0.5f) {
            uv = (floor(uv * planet.fog.zw) + 0.5f) / planet.fog.zw;
        }
        float v = seen.sample(seen_sampler, uv).x;
        float4 fog = covered(v, uv * planet.fog.zw, corner.position.xy, true, planet.look);
        out = mix(graded(out, v, planet.look), fog.xyz, fog.w);
        alpha = mix(alpha, 1.0f, fog.w);
    } else {
        if (!is_sea) {
            float3 d = base * around * exp((-distance_) * frame.fog.w) * (1.0f - haze);
            if (((((((((d.x >= 0.0f) && (d.y >= 0.0f)) && (d.z >= 0.0f)) && (d.x <= 65504.0f)) && (d.y <= 65504.0f)) && (d.z <= 65504.0f)) && (d.x <= out.x)) && (d.y <= out.y)) && (d.z <= out.z)) {
                known = float4(d, 1.0f);
            }
        }
    }
    return Lit{float4(out, alpha), n, known};
}

)"),
NEMI_MSL_SOURCE(R"(#if NEMI_HDR
fragment Replay fs_main(Corner corner [[stage_in]], constant Planet& planet [[buffer(1)]], constant S5_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> seen [[texture(2)]], sampler seen_sampler [[sampler(2)]], texture2d<float> page [[texture(4)]], sampler page_sampler [[sampler(4)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> shade [[texture(9)]], sampler shade_sampler [[sampler(9)]], texture2d<float> cliff [[texture(13)]], sampler cliff_sampler [[sampler(13)]]) {
    Lit lit = planet_light_buf8_res(corner, planet, frame, lamps, sun_map, light_map, light_sampler, seen, seen_sampler, page, page_sampler, layer0, layer1, layer2, layer3, layer_sampler, shade, shade_sampler, cliff, cliff_sampler);
    if ((planet.change.w > 0.5f) && (corner.over_sea > 0.0f)) {
        {
            discard_fragment();
            return Replay{float4(0.0f), float4(0.0f), float4(0.0f)};
        }
    }
    if ((lit.around.w > 0.0f)) {
        return Replay{lit.colour, float4(on_octahedron(lit.n), 0.8f, 0.0f), lit.around};
    }
    return Replay{lit.colour, float4(0.0f), float4(0.0f, 0.0f, 0.0f, -1.0f)};
}

)"),
NEMI_MSL_SOURCE(R"(#endif
#if !NEMI_HDR
fragment Replay fs_main(Corner corner [[stage_in]], constant Planet& planet [[buffer(1)]], constant S5_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> seen [[texture(2)]], sampler seen_sampler [[sampler(2)]], texture2d<float> page [[texture(4)]], sampler page_sampler [[sampler(4)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> shade [[texture(9)]], sampler shade_sampler [[sampler(9)]], texture2d<float> cliff [[texture(13)]], sampler cliff_sampler [[sampler(13)]]) {
    Lit lit = planet_light_buf8_res(corner, planet, frame, lamps, sun_map, light_map, light_sampler, seen, seen_sampler, page, page_sampler, layer0, layer1, layer2, layer3, layer_sampler, shade, shade_sampler, cliff, cliff_sampler);
    if ((planet.change.w > 0.5f) && (corner.over_sea > 0.0f)) {
        {
            discard_fragment();
            return Replay{float4(0.0f), float4(0.0f), float4(0.0f)};
        }
    }
    return Replay{lit.colour, float4(0.0f), float4(0.0f, 0.0f, 0.0f, -1.0f)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Lit planet_light_buf8_res(Corner corner, Planet planet, S5_Frame frame, constant float4* lamps, texture2d<float> sun_map, texture2d<float> light_map, sampler light_sampler, texture2d<float> seen, sampler seen_sampler, texture2d<float> slopes, sampler slopes_sampler, texture2d<float> page, sampler page_sampler, texture2d<float> shade, sampler shade_sampler) {
    bool is_sea = planet.change.w > 0.5f;
    float3 q = corner.place - planet.body.xyz;
    float3 up = normalize(q);
    float3 qx = dfdx(q);
    float3 qy = dfdy(q);
    float3 n = normalize(corner.n);
    float hollow = float(1.0f);
    {
        float4 t = slopes.sample(slopes_sampler, corner.detail_uv);
        n = normalize((planet.model * float4(t.xyz * 2.0f - 1.0f, 0.0f)).xyz);
        hollow = mix(1.0f, 0.55f + 0.9f * t.w, planet.detail.x);
    }
    float steep = 1.0f - dot(n, up);
    float3 to_eye = frame.eye.xyz - corner.place;
    float distance_ = length(to_eye);
    float seconds = frame.eye.w;
    if (is_sea) {
        n = swell_normal(round_normal(q, up, seconds, clamp(1.0f - distance_ / 160.0f, 0.3f, 1.0f)), up, planet.swell, planet.swell_size.x, length(q));
    }
    S6_SunPlace at = sun_place(frame, corner.place, n, false);
    float3 paint = select(corner.colour.xyz, planet.water.xyz, is_sea);
    {
        paint = mix(paint, planet.rock.xyz, smoothstep(planet.detail.z, planet.detail.w, steep) * planet.detail.y) * hollow;
    }
    float foam = float(0.0f);
    if (is_sea) {
        float3 shallow = min(planet.water.xyz * float3(0.55f, 1.2f, 1.1f) + float3(0.06f, 0.12f, 0.1f), float3(1.0f));
        paint = mix(shallow, planet.water.xyz, smoothstep(0.0f, 2.5f, max(-corner.over_sea, 0.0f))) * (0.86f + 0.2f * round_patches(q, up, seconds));
        foam = smoothstep(-0.3f, 0.0f, corner.over_sea) * smoothstep(0.35f, 0.75f, round_foam(q, up, seconds));
        paint = mix(paint, float3(0.88f, 0.93f, 0.95f), foam * 0.8f);
    }
    float3 base = decode(paint);
    if ((!is_sea) && (planet.rock.w > 0.5f)) {
        base = mix(base, planet.rock.xyz, clamp(corner.colour.w, 0.0f, 1.0f));
    }
    float3 way = normalize(planet.sun.xyz);
    float3 eye = normalize(to_eye);
    float facing = max(dot(n, way), 0.0f);
    float lit = float(1.0f);
    if ((facing > 0.0f) && (planet.sun.w > 0.5f)) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    lit = lit * cloud_shade_buf7_res(lamps, corner.place);
    float day = mix(planet.air.w, 1.0f, smoothstep(-0.25f, 0.3f, dot(up, way)));
    float3 sun = decode(frame.sun_colour.xyz) * frame.sun.w;
    float3 around = mix(decode(frame.ground.xyz), decode(frame.sky.xyz), dot(n, up) * 0.5f + 0.5f) * day;
    if ((!is_sea) && (planet.baked.x > 0.5f)) {
        float2 uv = corner.uv * planet.baked_place.xy + planet.baked_place.zw;
        float4 made = page.sample(page_sampler, uv);
        around = made.xyz * (made.w * planet.baked.y);
        if (planet.baked.x > 2.5f) {
            lit = 0.0f;
        } else if (planet.baked.x > 1.5f) {
            lit = min(lit, shade.sample(shade_sampler, uv).x);
        }
    }
    float shine = select(planet.mode.x, 0.9f, is_sea);
    float glint = powr(max(dot(n, normalize(way + eye)), 0.0f), select(40.0f, 80.0f, is_sea)) * shine;
    float rim = powr(1.0f - max(dot(n, eye), 0.0f), 3.0f) * 0.25f;
    float3 c = base * (around + sun * facing * lit) + sun * glint * lit + around * rim * base;
    c = c + base * simple_light_buf6_res(lamps, light_map, light_sampler, corner.place, n, eye, shine);
    c = fogged(c, decode(frame.fog.xyz), frame.fog.w, distance_);
    float haze = (1.0f - exp((-distance_) * planet.mode.w)) * 0.6f;
    c = mix(c, decode(planet.air.xyz) * day, haze);
    float3 out = encode(tone(c, frame.sky.w > 0.5f));
    float alpha = float(1.0f);
    if (is_sea) {
        alpha = max(mix(planet.water.w, 1.0f, powr(1.0f - max(dot(n, eye), 0.0f), 4.0f)) * mix(0.35f, 1.0f, 1.0f - smoothstep(-0.35f, 0.0f, corner.over_sea)), foam * 0.9f);
    }
    float4 known = float4(0.0f, 0.0f, 0.0f, -1.0f);
    if (planet.mode.z > 0.5f) {
        float2 uv = corner.uv;
        if (planet.fog_colour.w > 0.5f) {
            uv = (floor(uv * planet.fog.zw) + 0.5f) / planet.fog.zw;
        }
        float v = seen.sample(seen_sampler, uv).x;
        float4 fog = covered(v, uv * planet.fog.zw, corner.position.xy, true, planet.look);
        out = mix(graded(out, v, planet.look), fog.xyz, fog.w);
        alpha = mix(alpha, 1.0f, fog.w);
    } else {
        if (!is_sea) {
            float3 d = base * around * exp((-distance_) * frame.fog.w) * (1.0f - haze);
            if (((((((((d.x >= 0.0f) && (d.y >= 0.0f)) && (d.z >= 0.0f)) && (d.x <= 65504.0f)) && (d.y <= 65504.0f)) && (d.z <= 65504.0f)) && (d.x <= out.x)) && (d.y <= out.y)) && (d.z <= out.z)) {
                known = float4(d, 1.0f);
            }
        }
    }
    return Lit{float4(out, alpha), n, known};
}

)"),
NEMI_MSL_SOURCE(R"(#if NEMI_HDR
fragment Replay fs_main(Corner corner [[stage_in]], constant Planet& planet [[buffer(1)]], constant S5_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> seen [[texture(2)]], sampler seen_sampler [[sampler(2)]], texture2d<float> slopes [[texture(3)]], sampler slopes_sampler [[sampler(3)]], texture2d<float> page [[texture(4)]], sampler page_sampler [[sampler(4)]], texture2d<float> shade [[texture(9)]], sampler shade_sampler [[sampler(9)]]) {
    Lit lit = planet_light_buf8_res(corner, planet, frame, lamps, sun_map, light_map, light_sampler, seen, seen_sampler, slopes, slopes_sampler, page, page_sampler, shade, shade_sampler);
    if ((planet.change.w > 0.5f) && (corner.over_sea > 0.0f)) {
        {
            discard_fragment();
            return Replay{float4(0.0f), float4(0.0f), float4(0.0f)};
        }
    }
    if ((lit.around.w > 0.0f)) {
        return Replay{lit.colour, float4(on_octahedron(lit.n), 0.8f, 0.0f), lit.around};
    }
    return Replay{lit.colour, float4(0.0f), float4(0.0f, 0.0f, 0.0f, -1.0f)};
}

)"),
NEMI_MSL_SOURCE(R"(#endif
#if !NEMI_HDR
fragment Replay fs_main(Corner corner [[stage_in]], constant Planet& planet [[buffer(1)]], constant S5_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> seen [[texture(2)]], sampler seen_sampler [[sampler(2)]], texture2d<float> slopes [[texture(3)]], sampler slopes_sampler [[sampler(3)]], texture2d<float> page [[texture(4)]], sampler page_sampler [[sampler(4)]], texture2d<float> shade [[texture(9)]], sampler shade_sampler [[sampler(9)]]) {
    Lit lit = planet_light_buf8_res(corner, planet, frame, lamps, sun_map, light_map, light_sampler, seen, seen_sampler, slopes, slopes_sampler, page, page_sampler, shade, shade_sampler);
    if ((planet.change.w > 0.5f) && (corner.over_sea > 0.0f)) {
        {
            discard_fragment();
            return Replay{float4(0.0f), float4(0.0f), float4(0.0f)};
        }
    }
    return Replay{lit.colour, float4(0.0f), float4(0.0f, 0.0f, 0.0f, -1.0f)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Lit planet_light_buf8_res(Corner corner, Planet planet, S5_Frame frame, constant float4* lamps, texture2d<float> sun_map, texture2d<float> light_map, sampler light_sampler, texture2d<float> seen, sampler seen_sampler, texture2d<float> slopes, sampler slopes_sampler, texture2d<float> page, sampler page_sampler, texture2d<float> layer0, texture2d<float> layer1, texture2d<float> layer2, texture2d<float> layer3, sampler layer_sampler, texture2d<float> shade, sampler shade_sampler, texture2d<float> cliff, sampler cliff_sampler) {
    bool is_sea = planet.change.w > 0.5f;
    float3 q = corner.place - planet.body.xyz;
    float3 up = normalize(q);
    float3 qx = dfdx(q);
    float3 qy = dfdy(q);
    float3 n = normalize(corner.n);
    float hollow = float(1.0f);
    {
        float4 t = slopes.sample(slopes_sampler, corner.detail_uv);
        n = normalize((planet.model * float4(t.xyz * 2.0f - 1.0f, 0.0f)).xyz);
        hollow = mix(1.0f, 0.55f + 0.9f * t.w, planet.detail.x);
    }
    float steep = 1.0f - dot(n, up);
    float3 to_eye = frame.eye.xyz - corner.place;
    float distance_ = length(to_eye);
    float seconds = frame.eye.w;
    if (is_sea) {
        n = swell_normal(round_normal(q, up, seconds, clamp(1.0f - distance_ / 160.0f, 0.3f, 1.0f)), up, planet.swell, planet.swell_size.x, length(q));
    }
    S6_SunPlace at = sun_place(frame, corner.place, n, false);
    float3 paint = select(corner.colour.xyz, planet.water.xyz, is_sea);
    {
        if ((!is_sea) && (planet.mode.y > 0.5f)) {
            float3 a = n * n * n * n;
            Sides s = Sides{q, qx, qy, a / (a.x + a.y + a.z)};
            float4 w = corner.materials / max(corner.materials.x + corner.materials.y + corner.materials.z + corner.materials.w, 0.0001f);
            float3 c = float3(0.0f);
            if (w.x > 0.002f) {
                c = c + w.x * three_sides(layer0, layer_sampler, s, planet.metres.x) * planet.tints[0].xyz;
            }
            if (w.y > 0.002f) {
                c = c + w.y * three_sides(layer1, layer_sampler, s, planet.metres.y) * planet.tints[1].xyz;
            }
            if (w.z > 0.002f) {
                c = c + w.z * three_sides(layer2, layer_sampler, s, planet.metres.z) * planet.tints[2].xyz;
            }
            if (w.w > 0.002f) {
                c = c + w.w * three_sides(layer3, layer_sampler, s, planet.metres.w) * planet.tints[3].xyz;
            }
            float rocky = smoothstep(planet.cliff.z, planet.cliff.w, steep);
            if (rocky > 0.002f) {
                c = mix(c, three_sides(cliff, cliff_sampler, s, planet.cliff.x) * planet.cliff_tint.xyz, rocky);
            }
            paint = mix(corner.colour.xyz, c, planet.cliff.y);
        }
    }
    {
        paint = mix(paint, planet.rock.xyz, smoothstep(planet.detail.z, planet.detail.w, steep) * planet.detail.y) * hollow;
    }
    float foam = float(0.0f);
    if (is_sea) {
        float3 shallow = min(planet.water.xyz * float3(0.55f, 1.2f, 1.1f) + float3(0.06f, 0.12f, 0.1f), float3(1.0f));
        paint = mix(shallow, planet.water.xyz, smoothstep(0.0f, 2.5f, max(-corner.over_sea, 0.0f))) * (0.86f + 0.2f * round_patches(q, up, seconds));
        foam = smoothstep(-0.3f, 0.0f, corner.over_sea) * smoothstep(0.35f, 0.75f, round_foam(q, up, seconds));
        paint = mix(paint, float3(0.88f, 0.93f, 0.95f), foam * 0.8f);
    }
    float3 base = decode(paint);
    if ((!is_sea) && (planet.rock.w > 0.5f)) {
        base = mix(base, planet.rock.xyz, clamp(corner.colour.w, 0.0f, 1.0f));
    }
    float3 way = normalize(planet.sun.xyz);
    float3 eye = normalize(to_eye);
    float facing = max(dot(n, way), 0.0f);
    float lit = float(1.0f);
    if ((facing > 0.0f) && (planet.sun.w > 0.5f)) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    lit = lit * cloud_shade_buf7_res(lamps, corner.place);
    float day = mix(planet.air.w, 1.0f, smoothstep(-0.25f, 0.3f, dot(up, way)));
    float3 sun = decode(frame.sun_colour.xyz) * frame.sun.w;
    float3 around = mix(decode(frame.ground.xyz), decode(frame.sky.xyz), dot(n, up) * 0.5f + 0.5f) * day;
    if ((!is_sea) && (planet.baked.x > 0.5f)) {
        float2 uv = corner.uv * planet.baked_place.xy + planet.baked_place.zw;
        float4 made = page.sample(page_sampler, uv);
        around = made.xyz * (made.w * planet.baked.y);
        if (planet.baked.x > 2.5f) {
            lit = 0.0f;
        } else if (planet.baked.x > 1.5f) {
            lit = min(lit, shade.sample(shade_sampler, uv).x);
        }
    }
    float shine = select(planet.mode.x, 0.9f, is_sea);
    float glint = powr(max(dot(n, normalize(way + eye)), 0.0f), select(40.0f, 80.0f, is_sea)) * shine;
    float rim = powr(1.0f - max(dot(n, eye), 0.0f), 3.0f) * 0.25f;
    float3 c = base * (around + sun * facing * lit) + sun * glint * lit + around * rim * base;
    c = c + base * simple_light_buf6_res(lamps, light_map, light_sampler, corner.place, n, eye, shine);
    c = fogged(c, decode(frame.fog.xyz), frame.fog.w, distance_);
    float haze = (1.0f - exp((-distance_) * planet.mode.w)) * 0.6f;
    c = mix(c, decode(planet.air.xyz) * day, haze);
    float3 out = encode(tone(c, frame.sky.w > 0.5f));
    float alpha = float(1.0f);
    if (is_sea) {
        alpha = max(mix(planet.water.w, 1.0f, powr(1.0f - max(dot(n, eye), 0.0f), 4.0f)) * mix(0.35f, 1.0f, 1.0f - smoothstep(-0.35f, 0.0f, corner.over_sea)), foam * 0.9f);
    }
    float4 known = float4(0.0f, 0.0f, 0.0f, -1.0f);
    if (planet.mode.z > 0.5f) {
        float2 uv = corner.uv;
        if (planet.fog_colour.w > 0.5f) {
            uv = (floor(uv * planet.fog.zw) + 0.5f) / planet.fog.zw;
        }
        float v = seen.sample(seen_sampler, uv).x;
        float4 fog = covered(v, uv * planet.fog.zw, corner.position.xy, true, planet.look);
        out = mix(graded(out, v, planet.look), fog.xyz, fog.w);
        alpha = mix(alpha, 1.0f, fog.w);
    } else {
        if (!is_sea) {
            float3 d = base * around * exp((-distance_) * frame.fog.w) * (1.0f - haze);
            if (((((((((d.x >= 0.0f) && (d.y >= 0.0f)) && (d.z >= 0.0f)) && (d.x <= 65504.0f)) && (d.y <= 65504.0f)) && (d.z <= 65504.0f)) && (d.x <= out.x)) && (d.y <= out.y)) && (d.z <= out.z)) {
                known = float4(d, 1.0f);
            }
        }
    }
    return Lit{float4(out, alpha), n, known};
}

)"),
NEMI_MSL_SOURCE(R"(#if NEMI_HDR
fragment Replay fs_main(Corner corner [[stage_in]], constant Planet& planet [[buffer(1)]], constant S5_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> seen [[texture(2)]], sampler seen_sampler [[sampler(2)]], texture2d<float> slopes [[texture(3)]], sampler slopes_sampler [[sampler(3)]], texture2d<float> page [[texture(4)]], sampler page_sampler [[sampler(4)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> shade [[texture(9)]], sampler shade_sampler [[sampler(9)]], texture2d<float> cliff [[texture(13)]], sampler cliff_sampler [[sampler(13)]]) {
    Lit lit = planet_light_buf8_res(corner, planet, frame, lamps, sun_map, light_map, light_sampler, seen, seen_sampler, slopes, slopes_sampler, page, page_sampler, layer0, layer1, layer2, layer3, layer_sampler, shade, shade_sampler, cliff, cliff_sampler);
    if ((planet.change.w > 0.5f) && (corner.over_sea > 0.0f)) {
        {
            discard_fragment();
            return Replay{float4(0.0f), float4(0.0f), float4(0.0f)};
        }
    }
    if ((lit.around.w > 0.0f)) {
        return Replay{lit.colour, float4(on_octahedron(lit.n), 0.8f, 0.0f), lit.around};
    }
    return Replay{lit.colour, float4(0.0f), float4(0.0f, 0.0f, 0.0f, -1.0f)};
}

)"),
NEMI_MSL_SOURCE(R"(#endif
#if !NEMI_HDR
fragment Replay fs_main(Corner corner [[stage_in]], constant Planet& planet [[buffer(1)]], constant S5_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> seen [[texture(2)]], sampler seen_sampler [[sampler(2)]], texture2d<float> slopes [[texture(3)]], sampler slopes_sampler [[sampler(3)]], texture2d<float> page [[texture(4)]], sampler page_sampler [[sampler(4)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> shade [[texture(9)]], sampler shade_sampler [[sampler(9)]], texture2d<float> cliff [[texture(13)]], sampler cliff_sampler [[sampler(13)]]) {
    Lit lit = planet_light_buf8_res(corner, planet, frame, lamps, sun_map, light_map, light_sampler, seen, seen_sampler, slopes, slopes_sampler, page, page_sampler, layer0, layer1, layer2, layer3, layer_sampler, shade, shade_sampler, cliff, cliff_sampler);
    if ((planet.change.w > 0.5f) && (corner.over_sea > 0.0f)) {
        {
            discard_fragment();
            return Replay{float4(0.0f), float4(0.0f), float4(0.0f)};
        }
    }
    return Replay{lit.colour, float4(0.0f), float4(0.0f, 0.0f, 0.0f, -1.0f)};
}

)")};

inline Program plain() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}),
            compute::joined(kGlsl, {0, 1, 2, 3, 10, 11, 12, 13, 14, 15, 4, 5, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84})};
}

inline Program textured() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}),
            compute::joined(kGlsl, {0, 1, 2, 3, 10, 93, 11, 12, 13, 14, 15, 4, 5, 16, 17, 18, 19, 20, 21, 94, 95, 96, 97, 22, 98, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 99, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 100, 101, 102}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 85, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 86, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 87, 88})};
}

inline Program detail() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 103, 7, 8, 104}),
            compute::joined(kGlsl, {0, 1, 2, 3, 10, 11, 12, 13, 14, 15, 4, 5, 16, 17, 18, 19, 20, 105, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 106, 107, 108}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 89, 90, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 91, 92})};
}

inline Program detail_textured() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 103, 7, 8, 104}),
            compute::joined(kGlsl, {0, 1, 2, 3, 10, 93, 11, 12, 13, 14, 15, 4, 5, 16, 17, 18, 19, 20, 105, 21, 94, 95, 96, 97, 22, 98, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 99, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 109, 110, 111}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 85, 5, 6, 7, 8, 9, 10, 11, 89, 90, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 86, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 93, 94})};
}

inline Program replay() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}),
            compute::joined(kGlsl, {0, 1, 2, 3, 10, 11, 12, 13, 14, 15, 112, 4, 5, 16, 113, 114, 20, 21, 22, 115, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 116, 44, 45, 117, 118, 51, 52, 119, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 95, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108})};
}

inline Program replay_textured() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}),
            compute::joined(kGlsl, {0, 1, 2, 3, 10, 93, 11, 12, 13, 14, 15, 112, 4, 5, 16, 113, 114, 20, 21, 94, 95, 96, 97, 22, 98, 115, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 99, 36, 37, 38, 39, 40, 116, 44, 45, 117, 118, 51, 52, 119, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 136, 137, 138, 135}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 85, 5, 6, 7, 8, 9, 95, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 86, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 96, 97, 98, 99, 100, 101, 102, 103, 104, 109, 110, 111, 108})};
}

inline Program replay_detail() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 103, 7, 8, 104}),
            compute::joined(kGlsl, {0, 1, 2, 3, 10, 11, 12, 13, 14, 15, 112, 4, 5, 16, 113, 114, 20, 105, 21, 22, 115, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 116, 44, 45, 117, 118, 51, 52, 119, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 139, 140, 141, 135}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 95, 10, 11, 89, 90, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 96, 97, 98, 99, 100, 101, 102, 103, 104, 112, 113, 114, 108})};
}

inline Program replay_detail_textured() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 103, 7, 8, 104}),
            compute::joined(kGlsl, {0, 1, 2, 3, 10, 93, 11, 12, 13, 14, 15, 112, 4, 5, 16, 113, 114, 20, 105, 21, 94, 95, 96, 97, 22, 98, 115, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 99, 36, 37, 38, 39, 40, 116, 44, 45, 117, 118, 51, 52, 119, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 142, 143, 144, 135}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 85, 5, 6, 7, 8, 9, 95, 10, 11, 89, 90, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 86, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 96, 97, 98, 99, 100, 101, 102, 103, 104, 115, 116, 117, 108})};
}

} // namespace nemi::render::planet
