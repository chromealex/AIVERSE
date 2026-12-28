// Made by tools/fledge/shaders.py from terrain.fdg. Do not edit.
#pragma once
#include "engine/render/shaders/Program.h"

namespace nemi::render::terrain {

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
R"(struct Terrain {
    vec4 map;
    vec4 mode;
    vec4 metres;
    vec4 cliff;
    vec4 fog;
    mat4x4 tints;
    vec4 cliff_tint;
    vec4 fog_colour;
    vec4 grid;
    vec4 detail;
    vec4 rock;
    vec4 blend;
    vec4 material;
    vec4 cover;
    vec4 snow;
    vec4 ice;
    vec4 cover_level;
    vec4 cover_band;
    S2_Look look;
};

)",
R"(struct S7_Frame {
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
    vec3 colour;
    vec3 change;
    vec3 cover;
};

)",
R"(struct S5_Tiles {
    vec2 uv0_;
    vec2 uv1_;
    vec2 uv2_;
    ivec3 turn;
    vec3 weight;
    float gain;
};

)",
R"(layout(std140) uniform U0 { Terrain u0; };

)",
R"(layout(std140) uniform U1 { S7_Frame u1; };

)",
R"(uniform highp sampler2D tex2;

)",
R"(uniform highp sampler2D tex3;

)",
R"(layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec3 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
layout(location = 3) in vec2 _p2vs_location3;
smooth out vec3 _vs2fs_location0;
smooth out vec3 _vs2fs_location1;
smooth out vec3 _vs2fs_location2;
smooth out vec3 _vs2fs_location3;
smooth out vec3 _vs2fs_location4;

)",
R"(vec3 cell_change(ivec2 cell_1, highp sampler2D cells_1, highp sampler2D changes_1) {
    vec4 now_1 = texelFetch(changes_1, cell_1, 0);
    vec4 _e6 = texelFetch(cells_1, cell_1, 0);
    vec3 before_1 = _e6.xyz;
    vec3 ore_1 = ((now_1.y < 0.25) ? vec3(0.86, 0.62, 0.2) : ((now_1.y < 0.75) ? vec3(0.3, 0.78, 0.86) : vec3(0.8, 0.36, 0.76)));
    vec3 with_ore_1 = mix(before_1, ore_1, max(now_1.x, 0.0));
    return (((now_1.z > 0.5) ? ((with_ore_1 * 0.45) + vec3(0.19800001, 0.088, 0.187)) : with_ore_1) - before_1);
}

)",
R"(vec3 cell_cover(Terrain terrain_1, int value_1) {
    float ice_1 = 0.0;
    int amount_1 = (value_1 - 128 * (value_1 / 128));
    float least_1 = (float((amount_1 - 1)) / 126.0);
    if ((value_1 >= 128)) {
        ice_1 = (float(amount_1) / 127.0);
        if ((terrain_1.cover_level.w > 0.0)) {
            ice_1 = ((amount_1 == 0) ? 0.0 : smoothstep(terrain_1.cover_band.z, terrain_1.cover_band.w, (terrain_1.cover_level.y - (least_1 * terrain_1.cover_level.w))));
        }
        float _e34 = ice_1;
        return vec3(0.0, _e34, -1.0);
    }
    if ((terrain_1.cover_level.z <= 0.0)) {
        return vec3((float(amount_1) / 127.0), 0.0, -1.0);
    }
    if ((amount_1 == 0)) {
        return vec3(0.0, 0.0, -1.0);
    }
    float over_1 = (terrain_1.cover_level.x - (least_1 * terrain_1.cover_level.z));
    return vec3(smoothstep(terrain_1.cover_band.x, terrain_1.cover_band.y, over_1), 0.0, over_1);
}

)",
R"(Corner corner_of(vec3 place_1, vec3 n_1, vec4 paint_1, vec2 coarse_1, Terrain terrain_1, S7_Frame frame_1, highp sampler2D cells_1, highp sampler2D changes_1) {
    vec3 p_1 = vec3(0.0);
    vec3 change_1 = vec3(0.0);
    float count_1 = 0.0;
    int i_1 = 0;
    vec3 cover_1 = vec3(0.0, 0.0, -1.0);
    vec3 normal_1 = vec3(0.0);
    int i_2 = 0;
    p_1 = place_1;
    vec3 _e11 = p_1;
    float far_1 = clamp(((length((frame_1.eye.xyz - _e11)) - terrain_1.map.x) / max((terrain_1.map.y - terrain_1.map.x), 0.001)), 0.0, 1.0);
    float _e30 = p_1.y;
    p_1.y = mix(_e30, coarse_1.x, far_1);
    ivec2 last_1 = (ivec2(ivec2(terrain_1.map.zw)) - ivec2(1));
    int around_1 = int(((paint_1.w * 255.0) + 0.5));
    if (((around_1 > 0) && (around_1 < 16))) {
        ivec2 corner_1 = ivec2(ivec2(floor((place_1.xz + vec2(0.5)))));
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e96 = i_1;
                i_1 = (_e96 + 1);
            }
            loop_init_1 = false;
            int _e66 = i_1;
            if ((_e66 < 4)) {
            } else {
                break;
            }
            {
                int _e68 = i_1;
                int _e70 = (around_1 >> uint(_e68));
                if (((_e70 - 2 * (_e70 / 2)) == 1)) {
                    vec3 _e75 = change_1;
                    int _e76 = i_1;
                    int _e79 = i_1;
                    vec3 _e90 = cell_change(min(max(((corner_1 + ivec2((_e76 - 2 * (_e76 / 2)), (_e79 / 2))) - ivec2(1)), ivec2(0)), last_1), cells_1, changes_1);
                    change_1 = (_e75 + _e90);
                    float _e92 = count_1;
                    count_1 = (_e92 + 1.0);
                }
            }
        }
        vec3 _e98 = change_1;
        float _e99 = count_1;
        change_1 = (_e98 / vec3(max(_e99, 1.0)));
    }
    normal_1 = n_1;
    if ((terrain_1.cover.x > 0.5)) {
        vec2 at_1 = (place_1.xz - vec2(0.5));
        ivec2 first_1 = ivec2(ivec2(floor(at_1)));
        vec2 part_1 = (at_1 - floor(at_1));
        cover_1 = vec3(0.0);
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e171 = i_2;
                i_2 = (_e171 + 1);
            }
            loop_init_2 = false;
            int _e128 = i_2;
            if ((_e128 < 4)) {
            } else {
                break;
            }
            {
                int _e130 = i_2;
                int _e133 = i_2;
                ivec2 by_1 = ivec2((_e130 - 2 * (_e130 / 2)), (_e133 / 2));
                float w_1 = (((by_1.x == 1) ? part_1.x : (1.0 - part_1.x)) * ((by_1.y == 1) ? part_1.y : (1.0 - part_1.y)));
                vec3 _e154 = cover_1;
                vec4 _e160 = texelFetch(changes_1, min(max((first_1 + by_1), ivec2(0)), last_1), 0);
                vec3 _e167 = cell_cover(terrain_1, int(((_e160.w * 255.0) + 0.5)));
                cover_1 = (_e154 + (w_1 * _e167));
            }
        }
        float _e175 = p_1.y;
        float _e179 = cover_1.x;
        p_1.y = (_e175 + (terrain_1.cover.y * _e179));
        float _e183 = cover_1.y;
        float ice_1 = clamp(_e183, 0.0, 1.0);
        float _e188 = p_1.y;
        if ((_e188 < terrain_1.cover.z)) {
            float _e194 = p_1.y;
            p_1.y = mix(_e194, terrain_1.cover.z, ice_1);
        }
        vec3 _e198 = normal_1;
        normal_1 = normalize(mix(_e198, vec3(0.0, 1.0, 0.0), ice_1));
    }
    vec3 _e206 = p_1;
    vec3 _e210 = normal_1;
    vec3 _e211 = p_1;
    vec3 _e213 = change_1;
    vec3 _e214 = cover_1;
    return Corner((frame_1.view_projection * vec4(_e206, 1.0)), _e210, _e211, paint_1.xyz, _e213, _e214);
}

)",
R"(vec2 turned(vec2 p_1, int turn_1) {
    if ((turn_1 == 1)) {
        return vec2(-(p_1.y), p_1.x);
    }
    if ((turn_1 == 2)) {
        return -(p_1);
    }
    if ((turn_1 == 3)) {
        return vec2(p_1.y, -(p_1.x));
    }
    return p_1;
}

)",
R"(vec4 colour(highp sampler2D picture_1, S5_Tiles t_1, vec2 dx_1, vec2 dy_1) {
    vec2 _e10 = turned(dx_1, t_1.turn.x);
    vec2 _e13 = turned(dy_1, t_1.turn.x);
    vec4 _e14 = textureGrad(picture_1, vec2(t_1.uv0_), _e10, _e13);
    vec2 _e21 = turned(dx_1, t_1.turn.y);
    vec2 _e24 = turned(dy_1, t_1.turn.y);
    vec4 _e25 = textureGrad(picture_1, vec2(t_1.uv1_), _e21, _e24);
    vec2 _e33 = turned(dx_1, t_1.turn.z);
    vec2 _e36 = turned(dy_1, t_1.turn.z);
    vec4 _e37 = textureGrad(picture_1, vec2(t_1.uv2_), _e33, _e36);
    vec4 mixed_1 = (((t_1.weight.x * _e14) + (t_1.weight.y * _e25)) + (t_1.weight.z * _e37));
    vec4 mean_1 = textureLod(picture_1, vec2(vec2(0.5)), 32.0);
    return clamp((mean_1 + ((mixed_1 - mean_1) * t_1.gain)), vec4(0.0), vec4(1.0));
}

)",
R"(float field(highp sampler2D seen_1, vec2 uv_1) {
    vec2 all_1 = vec2(vec2(ivec2(uvec2(textureSize(seen_1, 0).xy))));
    vec2 at_1 = ((uv_1 * all_1) - vec2(0.5));
    vec2 i_1 = floor(at_1);
    vec2 f_1 = (at_1 - i_1);
    vec2 f_2 = (f_1 * f_1);
    vec2 f_3 = (f_2 * f_1);
    vec2 w_1 = (((vec2(4.0) - (6.0 * f_2)) + (3.0 * f_3)) / vec2(6.0));
    vec2 w_2 = (f_3 / vec2(6.0));
    vec2 a_1 = (((((vec2(1.0) - (3.0 * f_1)) + (3.0 * f_2)) - f_3) / vec2(6.0)) + w_1);
    vec2 c_1 = (((i_1 - vec2(0.5)) + (w_1 / a_1)) / all_1);
    vec2 c_2 = (((i_1 + vec2(1.5)) + (w_2 / (((((vec2(1.0) + (3.0 * f_1)) + (3.0 * f_2)) - (3.0 * f_3)) / vec2(6.0)) + w_2))) / all_1);
    vec4 _e72 = textureLod(seen_1, vec2(c_1), 0.0);
    vec4 _e82 = textureLod(seen_1, vec2(vec2(c_2.x, c_1.y)), 0.0);
    vec4 _e95 = textureLod(seen_1, vec2(vec2(c_1.x, c_2.y)), 0.0);
    vec4 _e102 = textureLod(seen_1, vec2(c_2), 0.0);
    return ((a_1.y * ((a_1.x * _e72.x) + ((1.0 - a_1.x) * _e82.x))) + ((1.0 - a_1.y) * ((a_1.x * _e95.x) + ((1.0 - a_1.x) * _e102.x))));
}

)",
R"(void main() {
    vec3 place_1 = _p2vs_location0;
    vec3 n_1 = _p2vs_location1;
    vec4 paint_1 = _p2vs_location2;
    vec2 coarse_1 = _p2vs_location3;
    Terrain _e5 = u0;
    S7_Frame _e7 = u1;
    Corner _e10 = corner_of(place_1, n_1, paint_1, coarse_1, _e5, _e7, tex2, tex3);
    gl_Position = _e10.position;
    _vs2fs_location0 = _e10.n;
    _vs2fs_location1 = _e10.place;
    _vs2fs_location2 = _e10.colour;
    _vs2fs_location3 = _e10.change;
    _vs2fs_location4 = _e10.cover;
    return;
}

)",
R"(struct Ground {
    vec3 colour;
    vec3 n;
    float rough;
    float open;
    float shine;
};

)",
R"(struct S9_SunPlace {
    vec2 uv;
    float depth;
    bool outside;
    vec2 slope;
    float footprint;
};

)",
R"(struct Baked {
    vec4 place;
    vec4 mode;
    vec4 shade;
};

)",
R"(#if !defined(NEMI_NO_LIGHT_GRID)
struct S4_Shadow {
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
R"(struct S4_GridLamp {
    vec3 light;
    vec3 way;
    float facing;
    float shines;
};

)",
R"(#endif
struct S4_Lit {
    vec3 diffuse;
    vec3 shine;
    float open;
};

)",
R"(struct S4_Near {
    vec3 way;
    float fade;
    float distance_;
};

)",
R"(layout(std140) uniform U2 { vec4 u2[83]; };

)",
R"(layout(std140) uniform U3 { Baked u3; };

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
R"(uniform highp sampler2D tex15;

)",
R"(uniform highp sampler2D tex18;

)",
R"(uniform highp sampler2D tex19;

)",
R"(uniform highp sampler2D tex20;

)",
R"(smooth in vec3 _vs2fs_location0;
smooth in vec3 _vs2fs_location1;
smooth in vec3 _vs2fs_location2;
smooth in vec3 _vs2fs_location3;
smooth in vec3 _vs2fs_location4;
layout(location = 0) out vec4 _fs2p_location0;

)",
R"(Ground ground(Corner corner_1, Terrain terrain_1) {
    Ground g_1 = Ground(vec3(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    vec3 slope_n_1 = vec3(0.0);
    float patches_1 = 1.0;
    float blur_1 = 0.0;
    vec4 w_1 = vec4(0.0);
    vec4 c_1 = vec4(0.0);
    vec4 c_2 = vec4(0.0);
    vec4 c_3 = vec4(0.0);
    vec4 c_4 = vec4(0.0);
    vec3 s_1 = vec3(0.0);
    vec4 r_1 = vec4(0.0);
    vec4 r_2 = vec4(0.0);
    vec4 r_3 = vec4(0.0);
    vec4 r_4 = vec4(0.0);
    vec4 c_5 = vec4(0.0);
    float detail_1 = 0.0;
    float edge_1 = 0.0;
    vec3 place_1 = corner_1.place;
    g_1 = Ground(corner_1.colour, normalize(corner_1.n), terrain_1.material.y, 1.0, terrain_1.mode.x);
    vec3 _e32 = g_1.n;
    slope_n_1 = _e32;
    if ((terrain_1.cover.x > 0.5)) {
        float _e484 = edge_1;
        float over_1 = (corner_1.cover.z + (_e484 * 0.6));
        float snow_by_level_1 = (smoothstep(0.0, 0.12, terrain_1.cover_level.x) * ((0.18 * smoothstep(-0.17, 0.03, over_1)) + (0.82 * smoothstep(-0.055, 0.065, over_1))));
        float _e507 = edge_1;
        float snow_by_cells_1 = smoothstep(0.04, 0.42, (corner_1.cover.x + (_e507 * min((corner_1.cover.x * 4.0), 1.0))));
        float _e531 = slope_n_1.y;
        float snow_1 = (((terrain_1.cover_level.z > 0.0) ? snow_by_level_1 : snow_by_cells_1) * (1.0 - smoothstep(terrain_1.cover.w, (terrain_1.cover.w + 0.2), (1.0 - _e531))));
        float ice_1 = smoothstep(0.05, 0.45, corner_1.cover.y);
        vec3 _e545 = g_1.colour;
        float _e548 = edge_1;
        float _e557 = edge_1;
        g_1.colour = mix(mix(_e545, (terrain_1.snow.xyz * (1.0 + (_e548 * 0.12))), snow_1), (terrain_1.ice.xyz * (1.0 + (_e557 * 0.2))), ice_1);
        vec3 _e566 = g_1.n;
        vec3 _e567 = slope_n_1;
        g_1.n = normalize(mix(normalize(mix(_e566, _e567, (snow_1 * 0.6))), vec3(0.0, 1.0, 0.0), ice_1));
        float _e580 = g_1.shine;
        g_1.shine = mix(mix(_e580, terrain_1.snow.w, snow_1), terrain_1.ice.w, ice_1);
    }
    vec3 _e589 = g_1.colour;
    g_1.colour = (_e589 + corner_1.change);
    Ground _e592 = g_1;
    return _e592;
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
R"(vec2 plane_slope(S7_Frame frame_1, vec3 n_1) {
    vec3 _e3 = first_row(frame_1.sun_projection);
    vec3 ax_1 = (0.5 * _e3);
    mat4x4 m_1 = frame_1.sun_projection;
    vec3 up_1 = (0.5 * vec3(m_1[0].y, m_1[1].y, m_1[2].y));
    vec3 ay_1 = ((frame_1.shadow.x > 0.5) ? -(up_1) : up_1);
    vec3 _e25 = third_row(frame_1.sun_projection);
    vec3 az_1 = (frame_1.shadow.y * _e25);
    float turned_var_1 = dot(n_1, az_1);
    if ((abs(turned_var_1) > 1e-8)) {
        return ((-(vec2((dot(n_1, ax_1) / max(dot(ax_1, ax_1), 1e-12)), (dot(n_1, ay_1) / max(dot(ay_1, ay_1), 1e-12)))) * dot(az_1, az_1)) / vec2(turned_var_1));
    }
    return vec2(0.0);
}

)",
R"(float depth_in_metre(S7_Frame frame_1) {
    vec3 _e2 = third_row(frame_1.sun_projection);
    return (length(_e2) * frame_1.shadow.y);
}

)",
R"(float uv_in_metre(S7_Frame frame_1) {
    vec3 _e2 = first_row(frame_1.sun_projection);
    return (0.5 * length(_e2));
}

)",
R"(S9_SunPlace sun_place(S7_Frame frame_1, vec3 place_1, vec3 n_1, bool flat_1) {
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
        return S9_SunPlace(p_2.xy, p_2.z, outside_1, vec2(0.0), 1.0);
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
    return S9_SunPlace(p_2.xy, p_2.z, outside_1, _e167, max(length(dx_1), length(dy_1)));
}

)",
R"(#if defined(NEMI_HW_SHADOW)
float sun_depth(vec2 uv_1) {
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
vec2 before_surface(vec2 uv_1, float depth_1, vec2 slope_1) {
    {
        return vec2(0.0);
    }
}

)",
R"(float plane_compare(highp sampler2DShadow sun_map_1, vec2 uv_1, float depth_1, vec2 slope_1) {
    {
        float _e5 = sun_compare(sun_map_1, uv_1, depth_1);
        return _e5;
    }
}

)",
R"(float sun_light(S7_Frame frame_1, highp sampler2DShadow sun_map_1, S9_SunPlace at_1, vec2 pixel_1, float soft_1, bool flat_1) {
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

)",
R"(#endif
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

)",
R"(float plane_compare(highp sampler2D sun_map_1, vec2 uv_1, float depth_1, vec2 slope_1) {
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

)",
R"(float sun_light(S7_Frame frame_1, highp sampler2D sun_map_1, S9_SunPlace at_1, vec2 pixel_1, float soft_1, bool flat_1) {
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

)",
R"(#endif
float height(S7_Frame frame_1, highp sampler2D heights_1, vec2 place_1) {
    vec2 uv_1 = ((place_1 - frame_1.field.xy) * frame_1.field.zw);
    if (((((uv_1.x < 0.0) || (uv_1.y < 0.0)) || (uv_1.x > 1.0)) || (uv_1.y > 1.0))) {
        return (frame_1.field_height.x - 10000.0);
    }
    vec4 t_1 = textureLod(heights_1, vec2(uv_1), 0.0);
    return (frame_1.field_height.x + ((frame_1.field_height.y * ((t_1.x * 65280.0) + (t_1.y * 255.0))) / 65535.0));
}

)",
R"(float hill_shadow(S7_Frame frame_1, highp sampler2D heights_1, vec3 place_1) {
    float d_1 = 0.6;
    float dark_1 = 0.0;
    int i_1 = 0;
    if ((frame_1.field_height.y <= 0.0)) {
        return 1.0;
    }
    vec2 uv_1 = ((place_1.xz - frame_1.field.xy) * frame_1.field.zw);
    if (((((uv_1.x < 0.0) || (uv_1.y < 0.0)) || (uv_1.x > 1.0)) || (uv_1.y > 1.0))) {
        return 1.0;
    }
    vec3 sun_1 = normalize(frame_1.sun.xyz);
    float across_1 = length(sun_1.xz);
    if (((sun_1.y <= 0.02) || (across_1 < 0.05))) {
        return 1.0;
    }
    vec2 way_1 = (sun_1.xz / vec2(across_1));
    float rise_1 = (sun_1.y / across_1);
    float grow_1 = pow((frame_1.field_height.z / 0.6), 0.05);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e90 = i_1;
            i_1 = (_e90 + 1);
        }
        loop_init_1 = false;
        int _e62 = i_1;
        if ((_e62 < 20)) {
        } else {
            break;
        }
        {
            float _e65 = d_1;
            float _e68 = height(frame_1, heights_1, (place_1.xz + (way_1 * _e65)));
            float _e73 = d_1;
            float over_1 = (_e68 - ((place_1.y + frame_1.screen_rays.w) + (rise_1 * _e73)));
            float _e77 = dark_1;
            float _e78 = d_1;
            dark_1 = max(_e77, (over_1 / (_e78 * frame_1.field_height.w)));
            float _e84 = dark_1;
            if ((_e84 >= 1.0)) {
                break;
            }
            float _e87 = d_1;
            d_1 = (_e87 * grow_1);
        }
    }
    float _e92 = dark_1;
    return (1.0 - clamp(_e92, 0.0, 1.0));
}

)",
R"(#if NEMI_HDR
vec3 from_srgb(vec3 display_1) {
    vec3 c_1 = max(display_1, vec3(0.0));
    vec3 low_1 = (c_1 / vec3(12.92));
    vec3 high_1 = pow(((c_1 + vec3(0.055)) / vec3(1.055)), vec3(2.4));
    return vec3(((c_1.x <= 0.04045) ? low_1.x : high_1.x), ((c_1.y <= 0.04045) ? low_1.y : high_1.y), ((c_1.z <= 0.04045) ? low_1.z : high_1.z));
}

)",
R"(vec3 decode(vec3 c_1) {
    {
        vec3 _e1 = from_srgb(c_1);
        return _e1;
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
vec4 baked_light(Baked baked_1, highp sampler2D page_1, highp sampler2D shade_1, vec3 place_1, vec3 sun_1, float lit_1) {
    vec2 uv_1 = ((place_1.xz * baked_1.place.xy) + baked_1.place.zw);
    vec4 s_1 = textureLod(page_1, vec2(uv_1), 0.0);
    vec3 light_1 = ((s_1.xyz * s_1.w) * baked_1.mode.y);
    int mode_1 = int((baked_1.mode.z + 0.5));
    if ((mode_1 == 2)) {
        vec4 _e30 = textureLod(shade_1, vec2(uv_1), 0.0);
        return vec4(light_1, min(lit_1, _e30.x));
    }
    if ((mode_1 == 3)) {
        return vec4(max((light_1 - (sun_1 * (1.0 - lit_1))), min(light_1, baked_1.shade.xyz)), 0.0);
    }
    return vec4(light_1, lit_1);
}

)",
R"(vec3 material_light(vec3 base_1, vec3 n_1, vec3 way_1, vec3 eye_1, vec3 sun_1, vec3 around_1, float lit_1, float rough_1, float open_1) {
    float r_1 = clamp(rough_1, 0.045, 1.0);
    float nl_1 = max(dot(n_1, way_1), 0.0);
    float nv_1 = max(dot(n_1, eye_1), 0.0001);
    vec3 h_1 = normalize((way_1 + eye_1));
    float nh_1 = max(dot(n_1, h_1), 0.0);
    float a_1 = (((r_1 * r_1) * r_1) * r_1);
    float d_1 = (((nh_1 * nh_1) * (a_1 - 1.0)) + 1.0);
    float k_1 = (((r_1 + 1.0) * (r_1 + 1.0)) * 0.125);
    float seen_1 = (0.25 / (((nl_1 * (1.0 - k_1)) + k_1) * ((nv_1 * (1.0 - k_1)) + k_1)));
    vec3 f_1 = (vec3(0.04) + (vec3(0.96) * pow((1.0 - max(dot(way_1, h_1), 0.0)), 5.0)));
    return ((((base_1 * around_1) * open_1) * 0.96) + ((sun_1 * lit_1) * ((((vec3(1.0) - f_1) * base_1) * nl_1) + ((((a_1 / (d_1 * d_1)) * seen_1) * f_1) * nl_1))));
}

)",
R"(#if !defined(NEMI_NO_LIGHT_GRID)
vec4 number(highp sampler2D light_map_1, int width_1, int i_1) {
    vec4 _e7 = texelFetch(light_map_1, ivec2((i_1 - width_1 * (i_1 / width_1)), (i_1 / width_1)), 0);
    return _e7;
}

)",
R"(vec3 axis(int i_1) {
    return vec3(((i_1 == 0) ? 1.0 : 0.0), ((i_1 == 1) ? 1.0 : 0.0), ((i_1 == 2) ? 1.0 : 0.0));
}

)",
R"(bool inside_grid(vec3 cell_1, vec3 cells_1) {
    return ((((((cell_1.x >= 0.0) && (cell_1.y >= 0.0)) && (cell_1.z >= 0.0)) && (cell_1.x < cells_1.x)) && (cell_1.y < cells_1.y)) && (cell_1.z < cells_1.z));
}

)",
R"(int cell_number(vec3 cell_1, vec3 cells_1) {
    return int((cell_1.x + (cells_1.x * (cell_1.y + (cells_1.y * cell_1.z)))));
}

)",
R"(bool flag(float flags_1, int bit_1) {
    int _e3 = (int(flags_1) / bit_1);
    return ((_e3 - 2 * (_e3 / 2)) == 1);
}

)",
R"(vec3 cube_side(vec3 v_1) {
    vec3 a_1 = abs(v_1);
    if (((a_1.x >= a_1.y) && (a_1.x >= a_1.z))) {
        return vec3(((v_1.x > 0.0) ? 0.0 : 1.0), (vec2(((v_1.x > 0.0) ? -(v_1.z) : v_1.z), v_1.y) / vec2(a_1.x)));
    }
    if ((a_1.y >= a_1.z)) {
        return vec3(((v_1.y > 0.0) ? 2.0 : 3.0), (vec2(v_1.x, ((v_1.y > 0.0) ? -(v_1.z) : v_1.z)) / vec2(a_1.y)));
    }
    return vec3(((v_1.z > 0.0) ? 4.0 : 5.0), (vec2(((v_1.z > 0.0) ? v_1.x : -(v_1.x)), v_1.y) / vec2(a_1.z)));
}

)",
R"(float probe_sees(vec4 plane_1, vec3 q_1, float distance_1) {
    float square_1 = dot(plane_1.yzw, plane_1.yzw);
    float ratio_1 = dot(plane_1.yzw, q_1);
    if (((ratio_1 > 0.0) && ((ratio_1 * ratio_1) > (((0.0001 * square_1) * distance_1) * distance_1)))) {
        return ((ratio_1 <= (1.0 + (0.03 * sqrt(square_1)))) ? 1.0 : 0.0);
    }
    return (((distance_1 - 0.03) <= plane_1.x) ? 1.0 : 0.0);
}

)",
R"(float probe_shadow(highp sampler2D light_map_1, int width_1, int offset_1, vec3 q_1, float distance_1, bool moments_1) {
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
    float spread_var_1 = max((_e89 - (_e91 * _e93)), 0.0001);
    float _e99 = both_1.x;
    float more_1 = (distance_1 - _e99);
    float part_1 = (spread_var_1 / (spread_var_1 + (more_1 * more_1)));
    return ((part_1 * part_1) * part_1);
}

)",
R"(vec3 three_dots(highp sampler2D light_map_1, int width_1, int i_1, vec4 n_1) {
    vec4 _e4 = number(light_map_1, width_1, i_1);
    vec4 _e8 = number(light_map_1, width_1, (i_1 + 1));
    vec4 _e12 = number(light_map_1, width_1, (i_1 + 2));
    return vec3(dot(_e4, n_1), dot(_e8, n_1), dot(_e12, n_1));
}

)",
R"(vec3 cube_way(int side_1, vec2 c_1) {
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

)",
R"(ivec3 cube_texel(int resolution_1, int side_1, ivec2 texel_1) {
    if (((((texel_1.x >= 0) && (texel_1.y >= 0)) && (texel_1.x < resolution_1)) && (texel_1.y < resolution_1))) {
        return ivec3(side_1, texel_1);
    }
    vec3 _e30 = cube_way(side_1, ((((vec2(vec2(texel_1)) + vec2(0.5)) * 2.0) / vec2(float(resolution_1))) - vec2(1.0)));
    vec3 _e31 = cube_side(_e30);
    return ivec3(int(_e31.x), min(max(ivec2(ivec2(floor((((_e31.yz * 0.5) + vec2(0.5)) * float(resolution_1))))), ivec2(0)), ivec2((resolution_1 - 1))));
}

)",
R"(int cube_place(S4_Shadow s_1, ivec3 at_1) {
    return ((((s_1.offset + 1) + ((at_1.x * s_1.resolution) * s_1.resolution)) + (at_1.z * s_1.resolution)) + at_1.y);
}

)",
R"(float cube_lit(highp sampler2D light_map_1, int width_1, S4_Shadow s_1, ivec2 by_1) {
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

)",
R"(float cube_smooth(highp sampler2D light_map_1, int width_1, S4_Shadow s_1, ivec2 by_1, vec2 f_1) {
    float _e5 = cube_lit(light_map_1, width_1, s_1, by_1);
    float _e10 = cube_lit(light_map_1, width_1, s_1, (by_1 + ivec2(1, 0)));
    float _e17 = cube_lit(light_map_1, width_1, s_1, (by_1 + ivec2(0, 1)));
    float _e22 = cube_lit(light_map_1, width_1, s_1, (by_1 + ivec2(1, 1)));
    return mix(mix(_e5, _e10, f_1.x), mix(_e17, _e22, f_1.x), f_1.y);
}

)",
R"(float spline(float x_1) {
    float a_1 = abs(x_1);
    if ((a_1 < 1.0)) {
        return ((0.6666667 - (a_1 * a_1)) + (((0.5 * a_1) * a_1) * a_1));
    }
    return ((a_1 < 2.0) ? ((((2.0 - a_1) * (2.0 - a_1)) * (2.0 - a_1)) / 6.0) : 0.0);
}

)",
R"(float cube_shadow(highp sampler2D light_map_1, int width_1, int offset_1, vec3 from_1, vec3 n_1, float facing_1, int most_1) {
    int taps_1 = 0;
    float lit_1 = 0.0;
    int j_1 = 0;
    int i_1 = 0;
    float spread_var_1 = 1.0;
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
    S4_Shadow s_1 = S4_Shadow(offset_1, int(_e43.x), base_1, resolution_1, way_1, n_1, distance_1, (abs(_e10.y) + ((texel_1 * 0.5) * (1.0 - facing_1))));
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
            spread_var_1 = clamp((((source_1 * (distance_1 - caster_1)) / max(caster_1, 0.001)) / max((texel_1 * 1.5), 1e-6)), 1.0, 2.0);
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
                        float _e267 = spread_var_1;
                        if ((_e267 <= 1.0)) {
                            float _e270 = lit_1;
                            int _e272 = i_3;
                            int _e275 = j_3;
                            float _e279 = cube_lit(light_map_1, width_1, s_1, ivec2((_e272 - 2), (_e275 - 2)));
                            lit_1 = (_e270 + ((_e261 * _e247) * _e279));
                        } else {
                            int _e282 = i_3;
                            int _e286 = j_3;
                            float _e292 = spread_var_1;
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
float field(highp sampler2D seen_1, vec2 uv_1) {
    vec2 all_1 = vec2(vec2(ivec2(uvec2(textureSize(seen_1, 0).xy))));
    vec2 at_1 = ((uv_1 * all_1) - vec2(0.5));
    vec2 i_1 = floor(at_1);
    vec2 f_1 = (at_1 - i_1);
    vec2 f_2 = (f_1 * f_1);
    vec2 f_3 = (f_2 * f_1);
    vec2 w_1 = (((vec2(4.0) - (6.0 * f_2)) + (3.0 * f_3)) / vec2(6.0));
    vec2 w_2 = (f_3 / vec2(6.0));
    vec2 a_1 = (((((vec2(1.0) - (3.0 * f_1)) + (3.0 * f_2)) - f_3) / vec2(6.0)) + w_1);
    vec2 c_1 = (((i_1 - vec2(0.5)) + (w_1 / a_1)) / all_1);
    vec2 c_2 = (((i_1 + vec2(1.5)) + (w_2 / (((((vec2(1.0) + (3.0 * f_1)) + (3.0 * f_2)) - (3.0 * f_3)) / vec2(6.0)) + w_2))) / all_1);
    vec4 _e72 = textureLod(seen_1, vec2(c_1), 0.0);
    vec4 _e82 = textureLod(seen_1, vec2(vec2(c_2.x, c_1.y)), 0.0);
    vec4 _e95 = textureLod(seen_1, vec2(vec2(c_1.x, c_2.y)), 0.0);
    vec4 _e102 = textureLod(seen_1, vec2(c_2), 0.0);
    return ((a_1.y * ((a_1.x * _e72.x) + ((1.0 - a_1.x) * _e82.x))) + ((1.0 - a_1.y) * ((a_1.x * _e95.x) + ((1.0 - a_1.x) * _e102.x))));
}

)",
R"(float memory(float v_1) {
    return clamp((1.0 - (abs((v_1 - 0.5)) * 2.0)), 0.0, 1.0);
}

)",
R"(float fog_of_war_random(vec2 p_1) {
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
R"(vec4 covered(float field_var_1, vec2 p_1, vec2 pixel_1, bool can_grade_1, S2_Look look_1) {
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
    v_1 = field_var_1;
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
R"(#if NEMI_HDR
vec4 shown(vec4 c_1) {
    {
        vec3 _e2 = from_srgb(c_1.xyz);
        return vec4(_e2, c_1.w);
    }
}

)",
R"(#endif
#if !NEMI_HDR
vec4 shown(vec4 c_1) {
    return c_1;
}

)",
R"(#endif
vec3 under_fog(Terrain terrain_1, vec2 place_1, vec2 pixel_1, vec3 c_1, highp sampler2D seen_1) {
    vec2 uv_1 = vec2(0.0);
    float v_1 = 0.0;
    vec3 over_1 = vec3(0.0);
    float a_1 = 0.0;
    uv_1 = (place_1 / terrain_1.map.zw);
    bool hard_1 = (terrain_1.fog_colour.w > 0.5);
    if (hard_1) {
        uv_1 = ((floor(place_1) + vec2(0.5)) / terrain_1.map.zw);
        vec2 _e23 = uv_1;
        vec4 _e25 = textureLod(seen_1, vec2(_e23), 0.0);
        v_1 = _e25.x;
    } else {
        vec2 _e27 = uv_1;
        float _e28 = field(seen_1, _e27);
        v_1 = _e28;
    }
    vec2 _e29 = uv_1;
    vec2 _e31 = uv_1;
    vec2 past_1 = (max(max(-(_e29), (_e31 - vec2(1.0))), vec2(0.0)) * terrain_1.map.zw);
    float outside_1 = max(past_1.x, past_1.y);
    float _e45 = v_1;
    v_1 = (_e45 * (hard_1 ? step(outside_1, 0.0) : (1.0 - smoothstep(0.0, 1.5, outside_1))));
    float v_2 = v_1;
    S2_Look look_1 = terrain_1.look;
    float _e57 = memory(v_2);
    float _e58 = memory(v_2);
    float old_1 = ((v_2 < 0.5) ? max(_e58, (1.0 - (v_2 * 2.0))) : _e57);
    vec3 old_2 = (mix(c_1, (vec3(dot(c_1, vec3(0.299, 0.587, 0.114))) * look_1.tint.xyz), (old_1 * look_1.grade.x)) * (1.0 - (old_1 * look_1.grade.y)));
    float _e86 = v_1;
    vec4 _e89 = covered(_e86, place_1, pixel_1, true, terrain_1.look);
    over_1 = _e89.xyz;
    a_1 = _e89.w;
    float _e105 = a_1;
    if ((((terrain_1.grid.w > 0.0) && (outside_1 <= 0.0)) && ((terrain_1.fog.z > 0.5) || (_e105 > 0.01)))) {
        vec2 f_1 = fract(place_1);
        float line_1 = (terrain_1.grid.w * (1.0 - smoothstep(0.015, 0.05, min(min(f_1.x, (1.0 - f_1.x)), min(f_1.y, (1.0 - f_1.y))))));
        vec3 _e130 = over_1;
        float _e133 = a_1;
        over_1 = mix(_e130, terrain_1.grid.xyz, (line_1 / max((_e133 + line_1), 0.001)));
        float _e139 = a_1;
        a_1 = max(_e139, line_1);
    }
    vec3 _e141 = over_1;
    vec4 _e144 = shown(vec4(_e141, 1.0));
    float _e146 = a_1;
    return mix(old_2, _e144.xyz, _e146);
}

)",
R"(S4_Near near_lamp_buf0_(int i_1, vec3 place_1) {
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
    return S4_Near(way_1, _e53, sqrt(square_1));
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
S4_Lit grid_light_buf4_(vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    {
        return S4_Lit(vec3(0.0), vec3(0.0), 1.0);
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
        S4_Lit _e9 = grid_light_buf4_(place_1, n_1, eye_1, 0.5, 1.0);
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
            float wave_1 = ((sin(((place_1.x * 3.1) + (clouds_var_1.x * 9.0))) * sin(((place_1.z * 2.7) - (clouds_var_1.y * 7.0)))) + (0.6 * sin((((place_1.x + place_1.z) * 4.7) - (clouds_var_1.x * 13.0)))));
            vec3 _e89 = c_1;
            c_1 = (_e89 + (m_1 * (shine_1 * (0.25 + ((0.35 * wave_1) * wave_1)))));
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
            S4_Near _e110 = near_lamp_buf0_(_e109, place_1);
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
S4_GridLamp grid_lamp_buf2_(highp sampler2D light_map_1, int width_1, int at_1, vec3 place_1, vec3 n_1, bool inside_1, int taps_1) {
    S4_GridLamp lamp_1 = S4_GridLamp(vec3(0.0), vec3(0.0), 0.0, 0.0);
    float emits_1 = 1.0;
    lamp_1 = S4_GridLamp(vec3(0.0), n_1, 0.0, 1.0);
    vec4 _e13 = number(light_map_1, width_1, at_1);
    vec3 delta_1 = (_e13.xyz - place_1);
    float square_1 = dot(delta_1, delta_1);
    if ((square_1 >= (_e13.w * _e13.w))) {
        S4_GridLamp _e21 = lamp_1;
        return _e21;
    }
    vec3 way_1 = (delta_1 * (1.0 / sqrt(max(square_1, 1e-6))));
    float facing_1 = dot(n_1, way_1);
    if ((!(inside_1) && (facing_1 <= 0.0))) {
        S4_GridLamp _e33 = lamp_1;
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
        S4_GridLamp _e67 = lamp_1;
        return _e67;
    }
    float _e79 = cube_shadow(light_map_1, width_1, int(_e42.w), -(delta_1), ((facing_1 < 0.0) ? -(n_1) : n_1), (inside_1 ? max(abs(facing_1), 0.05) : facing_1), taps_1);
    vec4 _e84 = u2[23];
    float _e93 = emits_1;
    lamp_1.light = ((((_e42.xyz * _e84.xyz) * ((fade_1 * fade_1) / (1.0 + square_1))) * _e79) * _e93);
    lamp_1.way = way_1;
    lamp_1.facing = facing_1;
    S4_GridLamp _e97 = lamp_1;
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
R"(S4_Lit grid_light_buf4_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    S4_Lit lit_1 = S4_Lit(vec3(0.0), vec3(0.0), 0.0);
    int i_1 = 0;
    vec4 _e7 = bounced_buf3_(light_map_1, place_1, n_1);
    lit_1 = S4_Lit((_e7.xyz * bounce_1), vec3(0.0), _e7.w);
    vec4 _e17 = u2[21];
    float _e23 = u2[21].w;
    vec3 cell_1 = floor(((place_1 - _e17.xyz) * _e23));
    vec4 _e28 = u2[22];
    bool _e30 = inside_grid(cell_1, _e28.xyz);
    if (!(_e30)) {
        S4_Lit _e32 = lit_1;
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
            S4_GridLamp _e66 = grid_lamp_buf2_(light_map_1, width_1, (int(_e43.x) + (_e60 * 2)), place_1, n_1, false, 6);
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
    S4_Lit _e108 = lit_1;
    return _e108;
}

)",
R"(bool has_grid_buf5_() {
    float _e4 = u2[22].x;
    return (_e4 > 0.0);
}

)",
R"(vec3 simple_light_buf6_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float shine_1) {
    vec3 c_1 = vec3(0.0);
    int i_1 = 0;
    bool _e6 = has_grid_buf5_();
    if (_e6) {
        S4_Lit _e9 = grid_light_buf4_(light_map_1, place_1, n_1, eye_1, 0.5, 1.0);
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
            float wave_1 = ((sin(((place_1.x * 3.1) + (clouds_var_1.x * 9.0))) * sin(((place_1.z * 2.7) - (clouds_var_1.y * 7.0)))) + (0.6 * sin((((place_1.x + place_1.z) * 4.7) - (clouds_var_1.x * 13.0)))));
            vec3 _e89 = c_1;
            c_1 = (_e89 + (m_1 * (shine_1 * (0.25 + ((0.35 * wave_1) * wave_1)))));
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
            S4_Near _e110 = near_lamp_buf0_(_e109, place_1);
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
R"(vec4 shaded_buf8_(Ground g_1, Corner corner_1, Terrain terrain_1, S7_Frame frame_1, highp sampler2D light_map_1, float shadow_1, highp sampler2D seen_1, highp sampler2D heights_1, highp sampler2D page_1, highp sampler2D shade_1, Baked baked_1) {
    float lit_1 = 0.0;
    vec3 around_1 = vec3(0.0);
    vec3 c_1 = vec3(0.0);
    vec3 place_1 = corner_1.place;
    vec3 base_1 = (g_1.colour * g_1.colour);
    vec3 way_1 = normalize(frame_1.sun.xyz);
    vec3 to_eye_1 = (frame_1.eye.xyz - place_1);
    vec3 eye_1 = normalize(to_eye_1);
    float facing_1 = max(dot(g_1.n, way_1), 0.0);
    lit_1 = shadow_1;
    if (((facing_1 > 0.0))) {
        float _e35 = lit_1;
        float _e36 = hill_shadow(frame_1, heights_1, place_1);
        lit_1 = min(_e35, _e36);
    }
    float _e38 = lit_1;
    float _e39 = cloud_shade_buf7_(place_1);
    lit_1 = (_e38 * _e39);
    vec3 _e43 = decode(frame_1.sun_colour.xyz);
    vec3 sun_1 = (_e43 * frame_1.sun.w);
    vec3 _e49 = decode(frame_1.ground.xyz);
    vec3 _e52 = decode(frame_1.sky.xyz);
    around_1 = mix(_e49, _e52, ((g_1.n.y * 0.5) + 0.5));
    if (((baked_1.mode.x >= 0.5))) {
        float _e68 = lit_1;
        vec4 _e69 = baked_light(baked_1, page_1, shade_1, place_1, (sun_1 * facing_1), _e68);
        around_1 = _e69.xyz;
        lit_1 = _e69.w;
    }
    if ((terrain_1.material.x > 0.5)) {
        vec3 _e80 = around_1;
        float _e81 = lit_1;
        vec3 _e84 = material_light(base_1, g_1.n, way_1, eye_1, sun_1, _e80, _e81, g_1.rough, g_1.open);
        vec3 _e89 = simple_light_buf6_(light_map_1, place_1, g_1.n, eye_1, 0.0);
        c_1 = (_e84 + ((base_1 * 0.96) * _e89));
    } else {
        float shine_1 = (pow(max(dot(g_1.n, normalize((way_1 + eye_1))), 0.0), 40.0) * g_1.shine);
        float rim_1 = (pow((1.0 - max(dot(g_1.n, eye_1), 0.0)), 3.0) * 0.25);
        vec3 _e112 = around_1;
        float _e117 = lit_1;
        vec3 _e123 = simple_light_buf6_(light_map_1, place_1, g_1.n, eye_1, terrain_1.mode.x);
        float _e127 = lit_1;
        c_1 = ((base_1 * (((_e112 * (1.0 + rim_1)) + ((sun_1 * facing_1) * _e117)) + _e123)) + ((sun_1 * shine_1) * _e127));
    }
    vec3 colour_1 = c_1;
    vec3 _e134 = decode(frame_1.fog.xyz);
    float density_1 = frame_1.fog.w;
    float distance_1 = length(to_eye_1);
    c_1 = mix(colour_1, _e134, (1.0 - exp((-(distance_1) * density_1))));
    vec3 _e144 = c_1;
    vec3 _e149 = tone(_e144, (frame_1.sky.w > 0.5));
    vec3 _e150 = encode(_e149);
    if ((terrain_1.mode.w <= 0.5)) {
        return vec4(_e150, 1.0);
    }
    vec3 _e160 = under_fog(terrain_1, place_1.xz, corner_1.position.xy, _e150, seen_1);
    return vec4(_e160, 1.0);
}

)",
R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S7_Frame frame_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1);
    S9_SunPlace _e27 = sun_place(frame_1, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, frame_1.sun.xyz) > 0.0)) {
        float _e42 = sun_light(frame_1, tex0, _e27, corner_1.position.xy, 0.0, false);
        lit_1 = _e42;
    }
    float _e45 = lit_1;
    Baked _e53 = u3;
    vec4 _e55 = shaded_buf8_(_e23, corner_1, terrain_1, frame_1, tex1, _e45, tex15, tex18, tex19, tex20, _e53);
    _fs2p_location0 = _e55;
    return;
}

)",
R"(S9_SunPlace sun_place(S7_Frame frame_1, vec3 place_1, vec3 n_1, bool flat_1) {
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
    {
        return S9_SunPlace(p_2.xy, p_2.z, outside_1, vec2(0.0), 1.0);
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
    return S9_SunPlace(p_2.xy, p_2.z, outside_1, _e167, max(length(dx_1), length(dy_1)));
}

)",
R"(#if defined(NEMI_HW_SHADOW)
float sun_compare(highp sampler2DShadow sun_map_1, vec2 uv_1, float depth_1) {
    {
        vec4 _e4 = vec4(texture(sun_map_1, vec3(uv_1, depth_1)));
        return _e4.x;
    }
}

)",
R"(float sun_light(S7_Frame frame_1, highp sampler2DShadow sun_map_1, S9_SunPlace at_1, vec2 pixel_1, float soft_1, bool flat_1) {
    if (((frame_1.quality.y < 0.5) || at_1.outside)) {
        return 1.0;
    }
    {
        float _e16 = sun_compare(sun_map_1, at_1.uv, at_1.depth);
        return _e16;
    }
}

)",
R"(float sun_light(S7_Frame frame_1, highp sampler2D sun_map_1, S9_SunPlace at_1, vec2 pixel_1, float soft_1, bool flat_1) {
    if (((frame_1.quality.y < 0.5) || at_1.outside)) {
        return 1.0;
    }
    {
        float _e16 = sun_compare(sun_map_1, at_1.uv, at_1.depth);
        return _e16;
    }
}

)",
R"(#endif
bool has_grid_buf5_() {
    {
        return false;
    }
}

)",
R"(#if defined(NEMI_NO_LIGHT_GRID)
vec3 simple_light_buf6_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float shine_1) {
    vec3 c_1 = vec3(0.0);
    int i_1 = 0;
    bool _e6 = has_grid_buf5_();
    if (_e6) {
        S4_Lit _e9 = grid_light_buf4_(place_1, n_1, eye_1, 0.5, 1.0);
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
            float wave_1 = ((sin(((place_1.x * 3.1) + (clouds_var_1.x * 9.0))) * sin(((place_1.z * 2.7) - (clouds_var_1.y * 7.0)))) + (0.6 * sin((((place_1.x + place_1.z) * 4.7) - (clouds_var_1.x * 13.0)))));
            vec3 _e89 = c_1;
            c_1 = (_e89 + (m_1 * (shine_1 * (0.25 + ((0.35 * wave_1) * wave_1)))));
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
            S4_Near _e110 = near_lamp_buf0_(_e109, place_1);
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
vec3 simple_light_buf6_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float shine_1) {
    vec3 c_1 = vec3(0.0);
    int i_1 = 0;
    bool _e6 = has_grid_buf5_();
    if (_e6) {
        S4_Lit _e9 = grid_light_buf4_(light_map_1, place_1, n_1, eye_1, 0.5, 1.0);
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
            float wave_1 = ((sin(((place_1.x * 3.1) + (clouds_var_1.x * 9.0))) * sin(((place_1.z * 2.7) - (clouds_var_1.y * 7.0)))) + (0.6 * sin((((place_1.x + place_1.z) * 4.7) - (clouds_var_1.x * 13.0)))));
            vec3 _e89 = c_1;
            c_1 = (_e89 + (m_1 * (shine_1 * (0.25 + ((0.35 * wave_1) * wave_1)))));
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
            S4_Near _e110 = near_lamp_buf0_(_e109, place_1);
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
R"(layout(std140) uniform U6 { vec4 u6[9]; };

)",
R"(uniform highp sampler2D tex8;

)",
R"(#endif
#if NEMI_HDR
vec3 from_srgb(vec3 display_1) {
    vec3 c_1 = max(display_1, vec3(0.0));
    vec3 low_1 = (c_1 / vec3(12.92));
    vec3 high_1 = pow(((c_1 + vec3(0.055)) / vec3(1.055)), vec3(2.4));
    return vec3(((c_1.x <= 0.04045) ? low_1.x : high_1.x), ((c_1.y <= 0.04045) ? low_1.y : high_1.y), ((c_1.z <= 0.04045) ? low_1.z : high_1.z));
}

)",
R"(#endif
vec3 material_light(vec3 base_1, vec3 n_1, vec3 way_1, vec3 eye_1, vec3 sun_1, vec3 around_1, float lit_1, float rough_1, float open_1) {
    float r_1 = clamp(rough_1, 0.045, 1.0);
    float nl_1 = max(dot(n_1, way_1), 0.0);
    float nv_1 = max(dot(n_1, eye_1), 0.0001);
    vec3 h_1 = normalize((way_1 + eye_1));
    float nh_1 = max(dot(n_1, h_1), 0.0);
    float a_1 = (((r_1 * r_1) * r_1) * r_1);
    float d_1 = (((nh_1 * nh_1) * (a_1 - 1.0)) + 1.0);
    float k_1 = (((r_1 + 1.0) * (r_1 + 1.0)) * 0.125);
    float seen_1 = (0.25 / (((nl_1 * (1.0 - k_1)) + k_1) * ((nv_1 * (1.0 - k_1)) + k_1)));
    vec3 f_1 = (vec3(0.04) + (vec3(0.96) * pow((1.0 - max(dot(way_1, h_1), 0.0)), 5.0)));
    return ((((base_1 * around_1) * open_1) * 0.96) + ((sun_1 * lit_1) * ((((vec3(1.0) - f_1) * base_1) * nl_1) + ((((a_1 / (d_1 * d_1)) * seen_1) * f_1) * nl_1))));
}

)",
R"(#endif
ivec3 probe_boxes_axis(int i_1) {
    return ivec3(((i_1 == 0) ? 1 : 0), ((i_1 == 1) ? 1 : 0), ((i_1 == 2) ? 1 : 0));
}

)",
R"(vec3 probe_light(highp sampler2D probes_1, int first_1, vec4 n_1) {
    int row_1 = (first_1 / 128);
    int x_1 = ((first_1 - 128 * (first_1 / 128)) * 3);
    vec4 _e11 = texelFetch(probes_1, ivec2(x_1, row_1), 0);
    vec4 _e17 = texelFetch(probes_1, ivec2((x_1 + 1), row_1), 0);
    vec4 _e23 = texelFetch(probes_1, ivec2((x_1 + 2), row_1), 0);
    return max(vec3(dot(_e11, n_1), dot(_e17, n_1), dot(_e23, n_1)), vec3(0.0));
}

)",
R"(#if NEMI_HDR
vec3 encode(vec3 c_1) {
    {
        return max(c_1, vec3(0.0));
    }
}

)",
R"(vec4 box_light_buf0_(highp sampler2D probes_1, int box_1, vec3 place_1, vec3 n_1) {
    int last_1 = 0;
    vec3 sum_1 = vec3(0.0);
    int i_1 = 0;
    ivec3 by_1 = ivec3(0);
    float w_1 = 0.0;
    vec4 corner_1 = u6[(box_1 * 3)];
    vec4 all_1 = u6[((box_1 * 3) + 1)];
    vec4 turned_var_1 = u6[((box_1 * 3) + 2)];
    vec3 at_1 = (((place_1 - corner_1.xyz) * corner_1.w) - vec3(0.5));
    float low_1 = min(min(at_1.x, at_1.y), at_1.z);
    vec3 left_1 = ((all_1.xyz - vec3(0.5)) - at_1);
    float high_1 = min(min(left_1.x, left_1.y), left_1.z);
    if (((low_1 < -0.5) || (high_1 < 0.0))) {
        return vec4(0.0);
    }
    float edge_1 = min((low_1 + 0.5), high_1);
    vec3 inside_1 = clamp(at_1, vec3(0.0), (all_1.xyz - vec3(1.0)));
    ivec3 base_1 = ivec3(ivec3(floor(inside_1)));
    vec3 f_1 = fract(inside_1);
    int first_1 = ((f_1.x >= f_1.y) ? ((f_1.x >= f_1.z) ? 0 : 2) : ((f_1.y >= f_1.z) ? 1 : 2));
    last_1 = ((f_1.x <= f_1.y) ? ((f_1.x <= f_1.z) ? 0 : 2) : ((f_1.y <= f_1.z) ? 1 : 2));
    int _e99 = last_1;
    if ((first_1 == _e99)) {
        int _e102 = (first_1 + 2);
        last_1 = (_e102 - 3 * (_e102 / 3));
    }
    ivec3 _e105 = probe_boxes_axis(first_1);
    int _e106 = last_1;
    ivec3 _e107 = probe_boxes_axis(_e106);
    ivec3 two_1 = ((ivec3(1) - _e105) - _e107);
    vec3 parts_1 = vec3(dot(f_1, vec3(vec3(_e105))), dot(f_1, vec3(vec3(two_1))), dot(f_1, vec3(vec3(_e107))));
    ivec3 count_1 = ivec3(ivec3(all_1.xyz));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e204 = i_1;
            i_1 = (_e204 + 1);
        }
        loop_init_1 = false;
        int _e131 = i_1;
        if ((_e131 < 4)) {
        } else {
            break;
        }
        {
            by_1 = ivec3(0);
            w_1 = (1.0 - parts_1.x);
            int _e140 = i_1;
            if ((_e140 == 1)) {
                by_1 = _e105;
                w_1 = (parts_1.x - parts_1.y);
            }
            int _e146 = i_1;
            if ((_e146 == 2)) {
                by_1 = (_e105 + two_1);
                w_1 = (parts_1.y - parts_1.z);
            }
            int _e153 = i_1;
            if ((_e153 == 3)) {
                by_1 = ivec3(1);
                w_1 = parts_1.z;
            }
            float _e159 = w_1;
            if ((_e159 <= 0.0)) {
                continue;
            }
            ivec3 _e162 = by_1;
            ivec3 c_1 = (min(max((base_1 + _e162), ivec3(0)), (count_1 - ivec3(1))) + ivec3(ivec3(turned_var_1.xyz)));
            int _e174 = c_1.x;
            int _e175 = count_1.x;
            int _e177 = c_1.y;
            int _e178 = count_1.y;
            int _e180 = c_1.z;
            int _e181 = count_1.z;
            ivec3 slot_1 = ivec3((_e174 - _e175 * (_e174 / _e175)), (_e177 - _e178 * (_e177 / _e178)), (_e180 - _e181 * (_e180 / _e181)));
            vec3 _e184 = sum_1;
            float _e185 = w_1;
            vec3 _e200 = probe_light(probes_1, ((int(all_1.w) + slot_1.x) + (count_1.x * (slot_1.y + (count_1.y * slot_1.z)))), vec4(1.0, n_1));
            sum_1 = (_e184 + (_e185 * _e200));
        }
    }
    vec3 _e206 = sum_1;
    return vec4(_e206, clamp((edge_1 * 2.0), 0.0, 1.0));
}

)",
R"(vec3 boxes_light_buf1_(highp sampler2D probes_1, vec3 place_1, vec3 n_1) {
    vec3 sum_1 = vec3(0.0);
    float rest_1 = 1.0;
    int box_1 = 0;
    float _e11 = u6[2].w;
    int box_end_1 = min(max(int(_e11), 1), 3);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e38 = box_1;
            box_1 = (_e38 + 1);
        }
        loop_init_1 = false;
        int _e18 = box_1;
        if ((_e18 < box_end_1)) {
        } else {
            break;
        }
        {
            float _e20 = rest_1;
            if ((_e20 <= 0.0)) {
                break;
            }
            int _e23 = box_1;
            vec4 _e24 = box_light_buf0_(probes_1, _e23, place_1, n_1);
            vec3 _e25 = sum_1;
            float _e26 = rest_1;
            sum_1 = (_e25 + ((_e26 * _e24.w) * _e24.xyz));
            float _e32 = rest_1;
            rest_1 = (_e32 * (1.0 - _e24.w));
        }
    }
    vec3 _e40 = sum_1;
    return _e40;
}

)",
R"(S4_Near near_lamp_buf2_(int i_1, vec3 place_1) {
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
    return S4_Near(way_1, _e53, sqrt(square_1));
}

)",
R"(vec2 map_uv_buf3_(vec2 place_1) {
    vec4 _e3 = u2[0];
    float _e9 = u2[0].z;
    vec2 uv_1 = ((place_1 - _e3.xy) * _e9);
    float _e19 = u2[1].z;
    return vec2(uv_1.x, ((_e19 > 0.5) ? (1.0 - uv_1.y) : uv_1.y));
}

)",
R"(#if defined(NEMI_NO_LIGHT_GRID)
S4_Lit grid_light_buf6_(vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    {
        return S4_Lit(vec3(0.0), vec3(0.0), 1.0);
    }
}

)",
R"(bool has_grid_buf7_() {
    {
        return false;
    }
}

)",
R"(vec3 simple_light_buf8_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float shine_1) {
    vec3 c_1 = vec3(0.0);
    int i_1 = 0;
    bool _e6 = has_grid_buf7_();
    if (_e6) {
        S4_Lit _e9 = grid_light_buf6_(place_1, n_1, eye_1, 0.5, 1.0);
        return (_e9.diffuse + (_e9.shine * shine_1));
    }
    float _e20 = u2[0].w;
    if ((_e20 > 0.5)) {
        vec2 _e24 = map_uv_buf3_(place_1.xz);
        vec2 edge_1 = min(_e24, (vec2(1.0) - _e24));
        vec4 _e30 = textureLod(light_map_1, vec2(_e24), 0.0);
        float _e35 = u2[1].y;
        vec3 m_1 = (_e30.xyz * (_e35 * clamp((min(edge_1.x, edge_1.y) * 7.0), 0.0, 1.0)));
        c_1 = (m_1 * (0.4 + (0.3 * max(n_1.y, 0.0))));
        if ((shine_1 > 0.6)) {
            vec4 clouds_var_1 = u2[2];
            float wave_1 = ((sin(((place_1.x * 3.1) + (clouds_var_1.x * 9.0))) * sin(((place_1.z * 2.7) - (clouds_var_1.y * 7.0)))) + (0.6 * sin((((place_1.x + place_1.z) * 4.7) - (clouds_var_1.x * 13.0)))));
            vec3 _e89 = c_1;
            c_1 = (_e89 + (m_1 * (shine_1 * (0.25 + ((0.35 * wave_1) * wave_1)))));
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
            S4_Near _e110 = near_lamp_buf2_(_e109, place_1);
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
S4_GridLamp grid_lamp_buf4_(highp sampler2D light_map_1, int width_1, int at_1, vec3 place_1, vec3 n_1, bool inside_1, int taps_1) {
    S4_GridLamp lamp_1 = S4_GridLamp(vec3(0.0), vec3(0.0), 0.0, 0.0);
    float emits_1 = 1.0;
    lamp_1 = S4_GridLamp(vec3(0.0), n_1, 0.0, 1.0);
    vec4 _e13 = number(light_map_1, width_1, at_1);
    vec3 delta_1 = (_e13.xyz - place_1);
    float square_1 = dot(delta_1, delta_1);
    if ((square_1 >= (_e13.w * _e13.w))) {
        S4_GridLamp _e21 = lamp_1;
        return _e21;
    }
    vec3 way_1 = (delta_1 * (1.0 / sqrt(max(square_1, 1e-6))));
    float facing_1 = dot(n_1, way_1);
    if ((!(inside_1) && (facing_1 <= 0.0))) {
        S4_GridLamp _e33 = lamp_1;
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
        S4_GridLamp _e67 = lamp_1;
        return _e67;
    }
    float _e79 = cube_shadow(light_map_1, width_1, int(_e42.w), -(delta_1), ((facing_1 < 0.0) ? -(n_1) : n_1), (inside_1 ? max(abs(facing_1), 0.05) : facing_1), taps_1);
    vec4 _e84 = u2[23];
    float _e93 = emits_1;
    lamp_1.light = ((((_e42.xyz * _e84.xyz) * ((fade_1 * fade_1) / (1.0 + square_1))) * _e79) * _e93);
    lamp_1.way = way_1;
    lamp_1.facing = facing_1;
    S4_GridLamp _e97 = lamp_1;
    return _e97;
}

)",
R"(vec4 bounced_buf5_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1) {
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
R"(S4_Lit grid_light_buf6_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    S4_Lit lit_1 = S4_Lit(vec3(0.0), vec3(0.0), 0.0);
    int i_1 = 0;
    vec4 _e7 = bounced_buf5_(light_map_1, place_1, n_1);
    lit_1 = S4_Lit((_e7.xyz * bounce_1), vec3(0.0), _e7.w);
    vec4 _e17 = u2[21];
    float _e23 = u2[21].w;
    vec3 cell_1 = floor(((place_1 - _e17.xyz) * _e23));
    vec4 _e28 = u2[22];
    bool _e30 = inside_grid(cell_1, _e28.xyz);
    if (!(_e30)) {
        S4_Lit _e32 = lit_1;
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
            S4_GridLamp _e66 = grid_lamp_buf4_(light_map_1, width_1, (int(_e43.x) + (_e60 * 2)), place_1, n_1, false, 6);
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
    S4_Lit _e108 = lit_1;
    return _e108;
}

)",
R"(bool has_grid_buf7_() {
    float _e4 = u2[22].x;
    return (_e4 > 0.0);
}

)",
R"(vec3 simple_light_buf8_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float shine_1) {
    vec3 c_1 = vec3(0.0);
    int i_1 = 0;
    bool _e6 = has_grid_buf7_();
    if (_e6) {
        S4_Lit _e9 = grid_light_buf6_(light_map_1, place_1, n_1, eye_1, 0.5, 1.0);
        return (_e9.diffuse + (_e9.shine * shine_1));
    }
    float _e20 = u2[0].w;
    if ((_e20 > 0.5)) {
        vec2 _e24 = map_uv_buf3_(place_1.xz);
        vec2 edge_1 = min(_e24, (vec2(1.0) - _e24));
        vec4 _e30 = textureLod(light_map_1, vec2(_e24), 0.0);
        float _e35 = u2[1].y;
        vec3 m_1 = (_e30.xyz * (_e35 * clamp((min(edge_1.x, edge_1.y) * 7.0), 0.0, 1.0)));
        c_1 = (m_1 * (0.4 + (0.3 * max(n_1.y, 0.0))));
        if ((shine_1 > 0.6)) {
            vec4 clouds_var_1 = u2[2];
            float wave_1 = ((sin(((place_1.x * 3.1) + (clouds_var_1.x * 9.0))) * sin(((place_1.z * 2.7) - (clouds_var_1.y * 7.0)))) + (0.6 * sin((((place_1.x + place_1.z) * 4.7) - (clouds_var_1.x * 13.0)))));
            vec3 _e89 = c_1;
            c_1 = (_e89 + (m_1 * (shine_1 * (0.25 + ((0.35 * wave_1) * wave_1)))));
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
            S4_Near _e110 = near_lamp_buf2_(_e109, place_1);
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
float cloud_shade_buf9_(vec3 place_1) {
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
R"(vec4 shaded_buf10_(Ground g_1, Corner corner_1, Terrain terrain_1, S7_Frame frame_1, highp sampler2D light_map_1, float shadow_1, highp sampler2D seen_1, Baked baked_1, highp sampler2D probes_1) {
    float lit_1 = 0.0;
    vec3 around_1 = vec3(0.0);
    vec3 c_1 = vec3(0.0);
    vec3 place_1 = corner_1.place;
    vec3 base_1 = (g_1.colour * g_1.colour);
    vec3 way_1 = normalize(frame_1.sun.xyz);
    vec3 to_eye_1 = (frame_1.eye.xyz - place_1);
    vec3 eye_1 = normalize(to_eye_1);
    float facing_1 = max(dot(g_1.n, way_1), 0.0);
    lit_1 = shadow_1;
    float _e38 = lit_1;
    float _e39 = cloud_shade_buf9_(place_1);
    lit_1 = (_e38 * _e39);
    vec3 _e43 = decode(frame_1.sun_colour.xyz);
    vec3 sun_1 = (_e43 * frame_1.sun.w);
    vec3 _e49 = decode(frame_1.ground.xyz);
    vec3 _e52 = decode(frame_1.sky.xyz);
    around_1 = mix(_e49, _e52, ((g_1.n.y * 0.5) + 0.5));
    if ((terrain_1.material.x > 0.5)) {
        vec3 _e80 = around_1;
        float _e81 = lit_1;
        vec3 _e84 = material_light(base_1, g_1.n, way_1, eye_1, sun_1, _e80, _e81, g_1.rough, g_1.open);
        vec3 _e89 = simple_light_buf8_(light_map_1, place_1, g_1.n, eye_1, 0.0);
        c_1 = (_e84 + ((base_1 * 0.96) * _e89));
    } else {
        float shine_1 = (pow(max(dot(g_1.n, normalize((way_1 + eye_1))), 0.0), 40.0) * g_1.shine);
        float rim_1 = (pow((1.0 - max(dot(g_1.n, eye_1), 0.0)), 3.0) * 0.25);
        vec3 _e112 = around_1;
        float _e117 = lit_1;
        vec3 _e123 = simple_light_buf8_(light_map_1, place_1, g_1.n, eye_1, terrain_1.mode.x);
        float _e127 = lit_1;
        c_1 = ((base_1 * (((_e112 * (1.0 + rim_1)) + ((sun_1 * facing_1) * _e117)) + _e123)) + ((sun_1 * shine_1) * _e127));
    }
    {
        vec3 _e130 = c_1;
        vec3 _e132 = boxes_light_buf1_(probes_1, place_1, g_1.n);
        c_1 = (_e130 + (base_1 * _e132));
    }
    vec3 colour_1 = c_1;
    vec3 _e138 = decode(frame_1.fog.xyz);
    float density_1 = frame_1.fog.w;
    float distance_1 = length(to_eye_1);
    c_1 = mix(colour_1, _e138, (1.0 - exp((-(distance_1) * density_1))));
    vec3 _e148 = c_1;
    vec3 _e153 = tone(_e148, (frame_1.sky.w > 0.5));
    vec3 _e154 = encode(_e153);
    if ((terrain_1.mode.w <= 0.5)) {
        return vec4(_e154, 1.0);
    }
    vec3 _e164 = under_fog(terrain_1, place_1.xz, corner_1.position.xy, _e154, seen_1);
    return vec4(_e164, 1.0);
}

)",
R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S7_Frame frame_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1);
    S9_SunPlace _e27 = sun_place(frame_1, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, frame_1.sun.xyz) > 0.0)) {
        float _e42 = sun_light(frame_1, tex0, _e27, corner_1.position.xy, 0.0, false);
        lit_1 = _e42;
    }
    float _e45 = lit_1;
    Baked _e53 = u3;
    vec4 _e55 = shaded_buf10_(_e23, corner_1, terrain_1, frame_1, tex1, _e45, tex15, _e53, tex8);
    _fs2p_location0 = _e55;
    return;
}

)",
R"(struct S5_Site {
    vec2 uv;
    int turn;
};

)",
R"(uniform highp sampler2D tex4;

)",
R"(uniform highp sampler2D tex5;

)",
R"(uniform highp sampler2D tex6;

)",
R"(uniform highp sampler2D tex7;

)",
R"(uniform highp sampler2D tex13;

)",
R"(bool is_loose(Terrain terrain_1, int layer_1) {
    int _e9 = (int((terrain_1.material.z + 0.5)) >> uint(layer_1));
    return (false);
}

)",
R"(uint hash(ivec2 site_1, uint seed_1) {
    uint v_1 = 0u;
    v_1 = (((uint(site_1.x) * 2654435769u) ^ (uint(site_1.y) * 2246822507u)) ^ (seed_1 * 3266489909u));
    uint _e15 = v_1;
    uint _e16 = v_1;
    v_1 = (_e15 ^ (_e16 >> 16u));
    uint _e20 = v_1;
    v_1 = (_e20 * 2146121005u);
    uint _e23 = v_1;
    uint _e24 = v_1;
    v_1 = (_e23 ^ (_e24 >> 15u));
    uint _e28 = v_1;
    v_1 = (_e28 * 2221713035u);
    uint _e31 = v_1;
    uint _e32 = v_1;
    return (_e31 ^ (_e32 >> 16u));
}

)",
R"(S5_Site site_uv(ivec2 origin_1, ivec2 site_1, vec2 uv_1, uint seed_1) {
    uint _e5 = hash((origin_1 + site_1), seed_1);
    int turn_1 = int((_e5 >> 30u));
    vec2 middle_1 = vec2(((float(site_1.x) + (0.5 * float(site_1.y))) / 1.75), (0.5 * float(site_1.y)));
    vec2 _e24 = turned((uv_1 - middle_1), turn_1);
    return S5_Site((_e24 + (vec2(float((_e5 & 32767u)), float(((_e5 >> 15u) & 32767u))) / vec2(32768.0))), turn_1);
}

)",
R"(S5_Tiles tiles(ivec2 origin_1, vec2 uv_1, float footprint_1, uint seed_1) {
    vec2 grid_1 = vec2(((1.75 * uv_1.x) - uv_1.y), (2.0 * uv_1.y));
    vec2 cell_1 = floor(grid_1);
    vec2 part_1 = (grid_1 - cell_1);
    bool upper_1 = ((part_1.x + part_1.y) > 1.0);
    ivec2 corner_1 = (ivec2(ivec2(cell_1)) + ivec2((upper_1 ? 1 : 0)));
    int one_1 = (upper_1 ? -1 : 1);
    vec2 f_1 = (upper_1 ? (vec2(1.0) - part_1) : part_1);
    vec3 near_1 = max(vec3(((1.0 - f_1.x) - f_1.y), f_1.x, f_1.y), vec3(0.0));
    vec3 square_1 = (near_1 * near_1);
    vec3 weight_1 = (square_1 / vec3(max(((square_1.x + square_1.y) + square_1.z), 1e-6)));
    float gain_1 = (1.0 / sqrt(max(dot(weight_1, weight_1), 0.33333334)));
    S5_Site _e61 = site_uv(origin_1, corner_1, uv_1, seed_1);
    S5_Site _e65 = site_uv(origin_1, (corner_1 + ivec2(one_1, 0)), uv_1, seed_1);
    S5_Site _e69 = site_uv(origin_1, (corner_1 + ivec2(0, one_1)), uv_1, seed_1);
    return S5_Tiles(_e61.uv, _e65.uv, _e69.uv, ivec3(_e61.turn, _e65.turn, _e69.turn), weight_1, mix(gain_1, 1.0, smoothstep(0.03125, 0.125, footprint_1)));
}

)",
R"(vec4 layer_colour(Terrain terrain_1, highp sampler2D picture_1, int layer_1, vec2 uv_1, vec2 dx_1, vec2 dy_1) {
    bool _e7 = is_loose(terrain_1, layer_1);
    if (_e7) {
        S5_Tiles _e14 = tiles(ivec2(0), uv_1, max(length(dx_1), length(dy_1)), uint(layer_1));
        vec4 _e15 = colour(picture_1, _e14, dx_1, dy_1);
        return _e15;
    }
    vec4 _e16 = textureGrad(picture_1, vec2(uv_1), dx_1, dy_1);
    return _e16;
}

)",
R"(float random(vec3 p_1) {
    vec3 a_1 = fract((p_1 * 0.1031));
    vec3 b_1 = (a_1 + vec3(dot(a_1, (a_1.yzx + vec3(33.33)))));
    return fract(((b_1.x + b_1.y) * b_1.z));
}

)",
R"(float grains(vec3 p_1, float scale_1) {
    vec3 p_2 = (p_1 * scale_1);
    vec3 i_1 = floor(p_2);
    vec3 part_1 = fract(p_2);
    vec3 f_1 = ((part_1 * part_1) * (vec3(3.0) - (2.0 * part_1)));
    float _e12 = random(i_1);
    float _e18 = random((i_1 + vec3(1.0, 0.0, 0.0)));
    float _e26 = random((i_1 + vec3(0.0, 1.0, 0.0)));
    float _e32 = random((i_1 + vec3(1.0, 1.0, 0.0)));
    float _e42 = random((i_1 + vec3(0.0, 0.0, 1.0)));
    float _e48 = random((i_1 + vec3(1.0, 0.0, 1.0)));
    float _e56 = random((i_1 + vec3(0.0, 1.0, 1.0)));
    float _e60 = random((i_1 + vec3(1.0)));
    vec3 _e69 = dFdx(p_2);
    vec3 _e71 = dFdy(p_2);
    return ((mix(mix(mix(_e12, _e18, f_1.x), mix(_e26, _e32, f_1.x), f_1.y), mix(mix(_e42, _e48, f_1.x), mix(_e56, _e60, f_1.x), f_1.y), f_1.z) - 0.5) * (1.0 - smoothstep(0.35, 1.0, max(length(_e69), length(_e71)))));
}

)",
R"(Ground ground(Corner corner_1, Terrain terrain_1, highp sampler2D weights_1, highp sampler2D layer_1, highp sampler2D layer_2, highp sampler2D layer_3, highp sampler2D layer_4, highp sampler2D cliff_1) {
    Ground g_1 = Ground(vec3(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    vec3 slope_n_1 = vec3(0.0);
    float patches_1 = 1.0;
    float blur_1 = 0.0;
    vec4 w_1 = vec4(0.0);
    vec4 c_1 = vec4(0.0);
    vec4 c_2 = vec4(0.0);
    vec4 c_3 = vec4(0.0);
    vec4 c_4 = vec4(0.0);
    vec3 s_1 = vec3(0.0);
    vec4 r_1 = vec4(0.0);
    vec4 r_2 = vec4(0.0);
    vec4 r_3 = vec4(0.0);
    vec4 r_4 = vec4(0.0);
    vec4 c_5 = vec4(0.0);
    float detail_1 = 0.0;
    float edge_1 = 0.0;
    vec3 place_1 = corner_1.place;
    g_1 = Ground(corner_1.colour, normalize(corner_1.n), terrain_1.material.y, 1.0, terrain_1.mode.x);
    vec3 _e32 = g_1.n;
    slope_n_1 = _e32;
    if (((terrain_1.mode.y > 0.5))) {
        {
            vec4 _e51 = texture(weights_1, vec2((place_1.xz / terrain_1.map.zw)));
            w_1 = _e51;
        }
        vec4 v_1 = w_1;
        vec4 _e53 = w_1;
        w_1 = (_e53 / vec4(max((((v_1.x + v_1.y) + v_1.z) + v_1.w), 0.0001)));
        vec2 p_1 = place_1.xz;
        vec2 dx_1 = dFdx(p_1);
        vec2 dy_1 = dFdy(p_1);
        vec4 m_1 = terrain_1.metres;
        float _e83 = w_1.x;
        if (((_e83 > 0.002))) {
            vec4 _e97 = layer_colour(terrain_1, layer_1, 0, (p_1 / vec2(m_1.x)), (dx_1 / vec2(m_1.x)), (dy_1 / vec2(m_1.x)));
            c_1 = (_e97 * vec4(terrain_1.tints[0].xyz, 1.0));
        }
        float _e106 = w_1.y;
        if (((_e106 > 0.002))) {
            vec4 _e120 = layer_colour(terrain_1, layer_2, 1, (p_1 / vec2(m_1.y)), (dx_1 / vec2(m_1.y)), (dy_1 / vec2(m_1.y)));
            c_2 = (_e120 * vec4(terrain_1.tints[1].xyz, 1.0));
        }
        float _e129 = w_1.z;
        if (((_e129 > 0.002))) {
            vec4 _e143 = layer_colour(terrain_1, layer_3, 2, (p_1 / vec2(m_1.z)), (dx_1 / vec2(m_1.z)), (dy_1 / vec2(m_1.z)));
            c_3 = (_e143 * vec4(terrain_1.tints[2].xyz, 1.0));
        }
        float _e152 = w_1.w;
        if (((_e152 > 0.002))) {
            vec4 _e166 = layer_colour(terrain_1, layer_4, 3, (p_1 / vec2(m_1.w)), (dx_1 / vec2(m_1.w)), (dy_1 / vec2(m_1.w)));
            c_4 = (_e166 * vec4(terrain_1.tints[3].xyz, 1.0));
        }
        float _e174 = c_1.w;
        float _e176 = c_2.w;
        float _e178 = c_3.w;
        float _e180 = c_4.w;
        vec4 open_1 = vec4(_e174, _e176, _e178, _e180);
        float _e184 = w_1.x;
        vec4 _e185 = c_1;
        float _e189 = w_1.y;
        vec4 _e190 = c_2;
        float _e195 = w_1.z;
        vec4 _e196 = c_3;
        float _e201 = w_1.w;
        vec4 _e202 = c_4;
        s_1 = ((((_e184 * _e185.xyz) + (_e189 * _e190.xyz)) + (_e195 * _e196.xyz)) + (_e201 * _e202.xyz));
        bool is_material_1 = ((terrain_1.material.x > 0.5) && (terrain_1.material.w > 0.5));
        float _e392 = slope_n_1.y;
        float steep_1 = smoothstep(terrain_1.cliff.z, terrain_1.cliff.w, (1.0 - abs(_e392)));
        vec3 q_1 = (place_1 / vec3(terrain_1.cliff.x));
        vec3 qx_1 = dFdx(q_1);
        vec3 qy_1 = dFdy(q_1);
        if ((steep_1 > 0.002)) {
            vec3 _e405 = slope_n_1;
            vec3 a_1 = abs(_e405);
            {
                if ((a_1.y > max(a_1.x, a_1.z))) {
                    vec4 _e418 = textureGrad(cliff_1, vec2(q_1.xz), qx_1.xz, qy_1.xz);
                    c_5 = _e418;
                } else {
                    if ((a_1.x > a_1.z)) {
                        vec4 _e425 = textureGrad(cliff_1, vec2(q_1.zy), qx_1.zy, qy_1.zy);
                        c_5 = _e425;
                    } else {
                        vec4 _e429 = textureGrad(cliff_1, vec2(q_1.xy), qx_1.xy, qy_1.xy);
                        c_5 = _e429;
                    }
                }
            }
            vec3 _e430 = s_1;
            vec4 _e431 = c_5;
            s_1 = mix(_e430, (_e431.xyz * terrain_1.cliff_tint.xyz), steep_1);
        }
        vec3 _e439 = g_1.colour;
        vec3 _e440 = s_1;
        float _e441 = patches_1;
        g_1.colour = mix(_e439, (_e440 * _e441), terrain_1.cliff.y);
    }
    if (((terrain_1.mode.y < 0.5))) {
        float _e458 = grains((place_1 + vec3(17.0, 3.0, 29.0)), 4.0);
        float _e460 = grains(place_1, 0.7);
        detail_1 = ((_e460 * 0.12) + (_e458 * 0.18));
        vec3 _e470 = g_1.colour;
        float _e471 = detail_1;
        g_1.colour = (_e470 * (1.0 + _e471));
    }
    if ((terrain_1.cover.x > 0.5)) {
        {
            float _e482 = grains(place_1, 1.3);
            float _e491 = grains((place_1 + vec3(5.0, 0.0, 9.0)), 5.0);
            edge_1 = ((_e482 * 0.35) + (_e491 * 0.15));
        }
        float _e497 = edge_1;
        float over_1 = (corner_1.cover.z + (_e497 * 0.6));
        float snow_by_level_1 = (smoothstep(0.0, 0.12, terrain_1.cover_level.x) * ((0.18 * smoothstep(-0.17, 0.03, over_1)) + (0.82 * smoothstep(-0.055, 0.065, over_1))));
        float _e520 = edge_1;
        float snow_by_cells_1 = smoothstep(0.04, 0.42, (corner_1.cover.x + (_e520 * min((corner_1.cover.x * 4.0), 1.0))));
        float _e544 = slope_n_1.y;
        float snow_1 = (((terrain_1.cover_level.z > 0.0) ? snow_by_level_1 : snow_by_cells_1) * (1.0 - smoothstep(terrain_1.cover.w, (terrain_1.cover.w + 0.2), (1.0 - _e544))));
        float ice_1 = smoothstep(0.05, 0.45, corner_1.cover.y);
        vec3 _e558 = g_1.colour;
        float _e561 = edge_1;
        float _e570 = edge_1;
        g_1.colour = mix(mix(_e558, (terrain_1.snow.xyz * (1.0 + (_e561 * 0.12))), snow_1), (terrain_1.ice.xyz * (1.0 + (_e570 * 0.2))), ice_1);
        vec3 _e579 = g_1.n;
        vec3 _e580 = slope_n_1;
        g_1.n = normalize(mix(normalize(mix(_e579, _e580, (snow_1 * 0.6))), vec3(0.0, 1.0, 0.0), ice_1));
        float _e593 = g_1.shine;
        g_1.shine = mix(mix(_e593, terrain_1.snow.w, snow_1), terrain_1.ice.w, ice_1);
    }
    vec3 _e602 = g_1.colour;
    g_1.colour = (_e602 + corner_1.change);
    Ground _e605 = g_1;
    return _e605;
}

)",
R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S7_Frame frame_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex4, tex5, tex6, tex7, tex8, tex13);
    S9_SunPlace _e27 = sun_place(frame_1, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, frame_1.sun.xyz) > 0.0)) {
        float _e42 = sun_light(frame_1, tex0, _e27, corner_1.position.xy, 0.0, false);
        lit_1 = _e42;
    }
    float _e45 = lit_1;
    Baked _e53 = u3;
    vec4 _e55 = shaded_buf8_(_e23, corner_1, terrain_1, frame_1, tex1, _e45, tex15, tex18, tex19, tex20, _e53);
    _fs2p_location0 = _e55;
    return;
}

)",
R"(uniform highp sampler2D tex9;

)",
R"(uniform highp sampler2D tex10;

)",
R"(uniform highp sampler2D tex11;

)",
R"(uniform highp sampler2D tex12;

)",
R"(uniform highp sampler2D tex14;

)",
R"(bool is_loose(Terrain terrain_1, int layer_1) {
    int _e9 = (int((terrain_1.material.z + 0.5)) >> uint(layer_1));
    return (((_e9 - 2 * (_e9 / 2)) == 1));
}

)",
R"(vec4 relief(Terrain terrain_1, highp sampler2D picture_1, int layer_1, vec2 uv_1, vec2 dx_1, vec2 dy_1) {
    vec4 t_1 = vec4(0.0);
    {
        vec4 _e10 = textureGrad(picture_1, vec2(uv_1), dx_1, dy_1);
        t_1 = _e10;
    }
    vec4 _e11 = t_1;
    float _e19 = t_1.w;
    return vec4(((_e11.xyz * 2.0) - vec3(1.0)), _e19);
}

)",
R"(vec4 turned_relief(Terrain terrain_1, highp sampler2D picture_1, int layer_1, vec2 uv_1, vec2 dx_1, vec2 dy_1, int turn_1) {
    vec2 _e8 = turned(dx_1, turn_1);
    vec2 _e9 = turned(dy_1, turn_1);
    vec4 _e10 = relief(terrain_1, picture_1, layer_1, uv_1, _e8, _e9);
    vec2 _e12 = turned(_e10.xy, turn_1);
    return vec4(_e12, _e10.zw);
}

)",
R"(vec4 layer_relief(Terrain terrain_1, highp sampler2D picture_1, int layer_1, vec2 uv_1, vec2 dx_1, vec2 dy_1) {
    bool _e7 = is_loose(terrain_1, layer_1);
    if (!(_e7)) {
        vec4 _e9 = relief(terrain_1, picture_1, layer_1, uv_1, dx_1, dy_1);
        return _e9;
    }
    S5_Tiles _e16 = tiles(ivec2(0), uv_1, max(length(dx_1), length(dy_1)), uint(layer_1));
    vec4 _e22 = turned_relief(terrain_1, picture_1, layer_1, _e16.uv0_, dx_1, dy_1, _e16.turn.x);
    vec4 _e29 = turned_relief(terrain_1, picture_1, layer_1, _e16.uv1_, dx_1, dy_1, _e16.turn.y);
    vec4 _e37 = turned_relief(terrain_1, picture_1, layer_1, _e16.uv2_, dx_1, dy_1, _e16.turn.z);
    vec4 sum_1 = (((_e16.weight.x * _e22) + (_e16.weight.y * _e29)) + (_e16.weight.z * _e37));
    return vec4((sum_1.xy * _e16.gain), sum_1.zw);
}

)",
R"(vec3 mixed_relief(float strength_1, vec4 relief_var_1) {
    return mix(vec3(0.0, 0.0, 1.0), relief_var_1.xyz, strength_1);
}

)",
R"(vec4 three_sides(highp sampler2D picture_1, vec3 q_1, vec3 dx_1, vec3 dy_1, vec3 w_1) {
    vec4 _e9 = textureGrad(picture_1, vec2(q_1.zy), dx_1.zy, dy_1.zy);
    vec4 _e15 = textureGrad(picture_1, vec2(q_1.xz), dx_1.xz, dy_1.xz);
    vec4 _e22 = textureGrad(picture_1, vec2(q_1.xy), dx_1.xy, dy_1.xy);
    return (((_e9 * w_1.x) + (_e15 * w_1.y)) + (_e22 * w_1.z));
}

)",
R"(Ground ground(Corner corner_1, Terrain terrain_1, highp sampler2D weights_1, highp sampler2D layer_1, highp sampler2D layer_2, highp sampler2D layer_3, highp sampler2D layer_4, highp sampler2D relief_1, highp sampler2D relief_2, highp sampler2D relief_3, highp sampler2D relief_4, highp sampler2D cliff_1, highp sampler2D cliff_relief_1) {
    Ground g_1 = Ground(vec3(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    vec3 slope_n_1 = vec3(0.0);
    float patches_1 = 1.0;
    float blur_1 = 0.0;
    vec4 w_1 = vec4(0.0);
    vec4 c_1 = vec4(0.0);
    vec4 c_2 = vec4(0.0);
    vec4 c_3 = vec4(0.0);
    vec4 c_4 = vec4(0.0);
    vec3 s_1 = vec3(0.0);
    vec4 r_1 = vec4(0.0);
    vec4 r_2 = vec4(0.0);
    vec4 r_3 = vec4(0.0);
    vec4 r_4 = vec4(0.0);
    vec4 c_5 = vec4(0.0);
    float rough_1 = 0.0;
    float detail_1 = 0.0;
    float edge_1 = 0.0;
    vec3 place_1 = corner_1.place;
    g_1 = Ground(corner_1.colour, normalize(corner_1.n), terrain_1.material.y, 1.0, terrain_1.mode.x);
    vec3 _e32 = g_1.n;
    slope_n_1 = _e32;
    if (((terrain_1.mode.y > 0.5))) {
        {
            vec4 _e51 = texture(weights_1, vec2((place_1.xz / terrain_1.map.zw)));
            w_1 = _e51;
        }
        vec4 v_1 = w_1;
        vec4 _e53 = w_1;
        w_1 = (_e53 / vec4(max((((v_1.x + v_1.y) + v_1.z) + v_1.w), 0.0001)));
        vec2 p_1 = place_1.xz;
        vec2 dx_1 = dFdx(p_1);
        vec2 dy_1 = dFdy(p_1);
        vec4 m_1 = terrain_1.metres;
        float _e83 = w_1.x;
        if (((_e83 > 0.002))) {
            vec4 _e97 = layer_colour(terrain_1, layer_1, 0, (p_1 / vec2(m_1.x)), (dx_1 / vec2(m_1.x)), (dy_1 / vec2(m_1.x)));
            c_1 = (_e97 * vec4(terrain_1.tints[0].xyz, 1.0));
        }
        float _e106 = w_1.y;
        if (((_e106 > 0.002))) {
            vec4 _e120 = layer_colour(terrain_1, layer_2, 1, (p_1 / vec2(m_1.y)), (dx_1 / vec2(m_1.y)), (dy_1 / vec2(m_1.y)));
            c_2 = (_e120 * vec4(terrain_1.tints[1].xyz, 1.0));
        }
        float _e129 = w_1.z;
        if (((_e129 > 0.002))) {
            vec4 _e143 = layer_colour(terrain_1, layer_3, 2, (p_1 / vec2(m_1.z)), (dx_1 / vec2(m_1.z)), (dy_1 / vec2(m_1.z)));
            c_3 = (_e143 * vec4(terrain_1.tints[2].xyz, 1.0));
        }
        float _e152 = w_1.w;
        if (((_e152 > 0.002))) {
            vec4 _e166 = layer_colour(terrain_1, layer_4, 3, (p_1 / vec2(m_1.w)), (dx_1 / vec2(m_1.w)), (dy_1 / vec2(m_1.w)));
            c_4 = (_e166 * vec4(terrain_1.tints[3].xyz, 1.0));
        }
        float _e174 = c_1.w;
        float _e176 = c_2.w;
        float _e178 = c_3.w;
        float _e180 = c_4.w;
        vec4 open_1 = vec4(_e174, _e176, _e178, _e180);
        float _e184 = w_1.x;
        vec4 _e185 = c_1;
        float _e189 = w_1.y;
        vec4 _e190 = c_2;
        float _e195 = w_1.z;
        vec4 _e196 = c_3;
        float _e201 = w_1.w;
        vec4 _e202 = c_4;
        s_1 = ((((_e184 * _e185.xyz) + (_e189 * _e190.xyz)) + (_e195 * _e196.xyz)) + (_e201 * _e202.xyz));
        bool is_material_1 = ((terrain_1.material.x > 0.5) && (terrain_1.material.w > 0.5));
        if ((((terrain_1.mode.z > 0.5) || is_material_1))) {
            float _e236 = w_1.x;
            if ((_e236 > 0.002)) {
                vec4 _e249 = layer_relief(terrain_1, relief_1, 0, (p_1 / vec2(m_1.x)), (dx_1 / vec2(m_1.x)), (dy_1 / vec2(m_1.x)));
                r_1 = _e249;
            }
            {
                float _e251 = w_1.y;
                if ((_e251 > 0.002)) {
                    vec4 _e264 = layer_relief(terrain_1, relief_2, 1, (p_1 / vec2(m_1.y)), (dx_1 / vec2(m_1.y)), (dy_1 / vec2(m_1.y)));
                    r_2 = _e264;
                }
                float _e266 = w_1.z;
                if ((_e266 > 0.002)) {
                    vec4 _e279 = layer_relief(terrain_1, relief_3, 2, (p_1 / vec2(m_1.z)), (dx_1 / vec2(m_1.z)), (dy_1 / vec2(m_1.z)));
                    r_3 = _e279;
                }
                float _e281 = w_1.w;
                if ((_e281 > 0.002)) {
                    vec4 _e294 = layer_relief(terrain_1, relief_4, 3, (p_1 / vec2(m_1.w)), (dx_1 / vec2(m_1.w)), (dy_1 / vec2(m_1.w)));
                    r_4 = _e294;
                }
            }
            vec4 strength_1 = vec4(terrain_1.tints[0].w, terrain_1.tints[1].w, terrain_1.tints[2].w, terrain_1.tints[3].w);
            if ((terrain_1.mode.z > 0.5)) {
                vec4 _e312 = w_1;
                vec4 _e315 = w_1;
                vec4 part_1 = (_e312 * step(vec4(0.002), _e315));
                vec4 _e320 = r_1;
                vec3 _e321 = mixed_relief(strength_1.x, _e320);
                vec4 _e325 = r_2;
                vec3 _e326 = mixed_relief(strength_1.y, _e325);
                vec4 _e331 = r_3;
                vec3 _e332 = mixed_relief(strength_1.z, _e331);
                vec4 _e337 = r_4;
                vec3 _e338 = mixed_relief(strength_1.w, _e337);
                vec3 way_1 = ((((part_1.x * _e321) + (part_1.y * _e326)) + (part_1.z * _e332)) + (part_1.w * _e338));
                vec3 n_1 = g_1.n;
                vec3 way_2 = normalize((way_1 + vec3(0.0, 0.0, 0.001)));
                vec3 along_1 = normalize((vec3(1.0, 0.0, 0.0) - (n_1 * n_1.x)));
                g_1.n = normalize((((along_1 * way_2.x) - (cross(along_1, n_1) * way_2.y)) + (n_1 * way_2.z)));
            }
            if (is_material_1) {
                vec4 _e369 = w_1;
                g_1.open = dot(_e369, open_1);
                vec4 _e372 = w_1;
                float _e377 = r_1.w;
                float _e379 = r_2.w;
                float _e381 = r_3.w;
                float _e383 = r_4.w;
                g_1.rough = dot(_e372, mix(vec4(terrain_1.material.y), vec4(_e377, _e379, _e381, _e383), strength_1));
            }
        }
        float _e392 = slope_n_1.y;
        float steep_1 = smoothstep(terrain_1.cliff.z, terrain_1.cliff.w, (1.0 - abs(_e392)));
        vec3 q_1 = (place_1 / vec3(terrain_1.cliff.x));
        vec3 qx_1 = dFdx(q_1);
        vec3 qy_1 = dFdy(q_1);
        if ((steep_1 > 0.002)) {
            vec3 _e405 = slope_n_1;
            vec3 a_1 = abs(_e405);
            {
                vec3 power_1 = (((a_1 * a_1) * a_1) * a_1);
                vec3 side_1 = (power_1 / vec3(((power_1.x + power_1.y) + power_1.z)));
                vec4 _e420 = three_sides(cliff_1, q_1, qx_1, qy_1, side_1);
                c_5 = _e420;
                rough_1 = terrain_1.material.y;
                if ((terrain_1.cliff_tint.w > 0.5)) {
                    vec4 tx_1 = textureGrad(cliff_relief_1, vec2(q_1.zy), qx_1.zy, qy_1.zy);
                    vec4 ty_1 = textureGrad(cliff_relief_1, vec2(q_1.xz), qx_1.xz, qy_1.xz);
                    vec4 tz_1 = textureGrad(cliff_relief_1, vec2(q_1.xy), qx_1.xy, qy_1.xy);
                    vec3 bent_1 = (((vec3(0.0, ((tx_1.y * 2.0) - 1.0), ((tx_1.x * 2.0) - 1.0)) * side_1.x) + (vec3(((ty_1.x * 2.0) - 1.0), 0.0, ((ty_1.y * 2.0) - 1.0)) * side_1.y)) + (vec3(((tz_1.x * 2.0) - 1.0), ((tz_1.y * 2.0) - 1.0), 0.0) * side_1.z));
                    vec3 _e486 = g_1.n;
                    vec3 _e487 = slope_n_1;
                    g_1.n = normalize(mix(_e486, normalize((bent_1 + _e487)), steep_1));
                    rough_1 = (((tx_1.w * side_1.x) + (ty_1.w * side_1.y)) + (tz_1.w * side_1.z));
                }
                if (is_material_1) {
                    float _e505 = g_1.open;
                    float _e507 = c_5.w;
                    g_1.open = mix(_e505, _e507, steep_1);
                    float _e511 = g_1.rough;
                    float _e512 = rough_1;
                    g_1.rough = mix(_e511, _e512, steep_1);
                }
            }
            vec3 _e514 = s_1;
            vec4 _e515 = c_5;
            s_1 = mix(_e514, (_e515.xyz * terrain_1.cliff_tint.xyz), steep_1);
        }
        vec3 _e523 = g_1.colour;
        vec3 _e524 = s_1;
        float _e525 = patches_1;
        g_1.colour = mix(_e523, (_e524 * _e525), terrain_1.cliff.y);
    }
    if (((terrain_1.mode.y < 0.5))) {
        float _e542 = grains((place_1 + vec3(17.0, 3.0, 29.0)), 4.0);
        float _e544 = grains(place_1, 0.7);
        detail_1 = ((_e544 * 0.12) + (_e542 * 0.18));
        {
            float _e551 = detail_1;
            float _e558 = grains((place_1 + vec3(7.0, 19.0, 11.0)), 12.0);
            detail_1 = (_e551 + (_e558 * 0.1));
            vec3 px_1 = dFdx(place_1);
            vec3 py_1 = dFdy(place_1);
            vec3 _e565 = g_1.n;
            vec3 rx_1 = cross(py_1, _e565);
            float det_1 = dot(px_1, rx_1);
            float _e568 = dFdx(_e542);
            float _e570 = dFdy(_e542);
            vec3 _e572 = g_1.n;
            vec3 up_1 = (((((_e568 * rx_1) + (_e570 * cross(_e572, px_1))) * sign(det_1)) / vec3(max(abs(det_1), 1e-6))) * 0.016);
            vec3 _e587 = g_1.n;
            g_1.n = normalize((_e587 - (up_1 / vec3(max(1.0, (length(up_1) / 0.1))))));
        }
        vec3 _e599 = g_1.colour;
        float _e600 = detail_1;
        g_1.colour = (_e599 * (1.0 + _e600));
    }
    if ((terrain_1.cover.x > 0.5)) {
        {
            float _e611 = grains(place_1, 1.3);
            float _e620 = grains((place_1 + vec3(5.0, 0.0, 9.0)), 5.0);
            edge_1 = ((_e611 * 0.35) + (_e620 * 0.15));
        }
        float _e626 = edge_1;
        float over_1 = (corner_1.cover.z + (_e626 * 0.6));
        float snow_by_level_1 = (smoothstep(0.0, 0.12, terrain_1.cover_level.x) * ((0.18 * smoothstep(-0.17, 0.03, over_1)) + (0.82 * smoothstep(-0.055, 0.065, over_1))));
        float _e649 = edge_1;
        float snow_by_cells_1 = smoothstep(0.04, 0.42, (corner_1.cover.x + (_e649 * min((corner_1.cover.x * 4.0), 1.0))));
        float _e673 = slope_n_1.y;
        float snow_1 = (((terrain_1.cover_level.z > 0.0) ? snow_by_level_1 : snow_by_cells_1) * (1.0 - smoothstep(terrain_1.cover.w, (terrain_1.cover.w + 0.2), (1.0 - _e673))));
        float ice_1 = smoothstep(0.05, 0.45, corner_1.cover.y);
        vec3 _e687 = g_1.colour;
        float _e690 = edge_1;
        float _e699 = edge_1;
        g_1.colour = mix(mix(_e687, (terrain_1.snow.xyz * (1.0 + (_e690 * 0.12))), snow_1), (terrain_1.ice.xyz * (1.0 + (_e699 * 0.2))), ice_1);
        vec3 _e708 = g_1.n;
        vec3 _e709 = slope_n_1;
        g_1.n = normalize(mix(normalize(mix(_e708, _e709, (snow_1 * 0.6))), vec3(0.0, 1.0, 0.0), ice_1));
        float _e722 = g_1.shine;
        g_1.shine = mix(mix(_e722, terrain_1.snow.w, snow_1), terrain_1.ice.w, ice_1);
    }
    vec3 _e731 = g_1.colour;
    g_1.colour = (_e731 + corner_1.change);
    Ground _e734 = g_1;
    return _e734;
}

)",
R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S7_Frame frame_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex4, tex5, tex6, tex7, tex8, tex9, tex10, tex11, tex12, tex13, tex14);
    S9_SunPlace _e27 = sun_place(frame_1, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, frame_1.sun.xyz) > 0.0)) {
        float _e42 = sun_light(frame_1, tex0, _e27, corner_1.position.xy, 0.0, false);
        lit_1 = _e42;
    }
    float _e45 = lit_1;
    Baked _e53 = u3;
    vec4 _e55 = shaded_buf8_(_e23, corner_1, terrain_1, frame_1, tex1, _e45, tex15, tex18, tex19, tex20, _e53);
    _fs2p_location0 = _e55;
    return;
}

)",
R"(vec4 relief(Terrain terrain_1, highp sampler2D picture_1, int layer_1, vec2 uv_1, vec2 dx_1, vec2 dy_1) {
    vec4 t_1 = vec4(0.0);
    {
        float scale_1 = terrain_1.blend.w;
        vec2 at_1 = (((vec2(float((layer_1 - 2 * (layer_1 / 2))), float((layer_1 / 2))) * 0.5) + vec2(((0.5 - scale_1) * 0.5))) + (fract(uv_1) * scale_1));
        vec4 _e32 = textureGrad(picture_1, vec2(at_1), (dx_1 * scale_1), (dy_1 * scale_1));
        t_1 = _e32;
    }
    vec4 _e33 = t_1;
    float _e41 = t_1.w;
    return vec4(((_e33.xyz * 2.0) - vec3(1.0)), _e41);
}

)",
R"(Ground ground(Corner corner_1, Terrain terrain_1, highp sampler2D weights_1, highp sampler2D layer_1, highp sampler2D layer_2, highp sampler2D layer_3, highp sampler2D layer_4, highp sampler2D relief_1, highp sampler2D cliff_1, highp sampler2D cliff_relief_1) {
    Ground g_1 = Ground(vec3(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    vec3 slope_n_1 = vec3(0.0);
    float patches_1 = 1.0;
    float blur_1 = 0.0;
    vec4 w_1 = vec4(0.0);
    vec4 c_1 = vec4(0.0);
    vec4 c_2 = vec4(0.0);
    vec4 c_3 = vec4(0.0);
    vec4 c_4 = vec4(0.0);
    vec3 s_1 = vec3(0.0);
    vec4 r_1 = vec4(0.0);
    vec4 r_2 = vec4(0.0);
    vec4 r_3 = vec4(0.0);
    vec4 r_4 = vec4(0.0);
    vec4 c_5 = vec4(0.0);
    float rough_1 = 0.0;
    float detail_1 = 0.0;
    float edge_1 = 0.0;
    vec3 place_1 = corner_1.place;
    g_1 = Ground(corner_1.colour, normalize(corner_1.n), terrain_1.material.y, 1.0, terrain_1.mode.x);
    vec3 _e32 = g_1.n;
    slope_n_1 = _e32;
    if (((terrain_1.mode.y > 0.5))) {
        {
            vec4 _e51 = texture(weights_1, vec2((place_1.xz / terrain_1.map.zw)));
            w_1 = _e51;
        }
        vec4 v_1 = w_1;
        vec4 _e53 = w_1;
        w_1 = (_e53 / vec4(max((((v_1.x + v_1.y) + v_1.z) + v_1.w), 0.0001)));
        vec2 p_1 = place_1.xz;
        vec2 dx_1 = dFdx(p_1);
        vec2 dy_1 = dFdy(p_1);
        vec4 m_1 = terrain_1.metres;
        float _e83 = w_1.x;
        if (((_e83 > 0.002))) {
            vec4 _e97 = layer_colour(terrain_1, layer_1, 0, (p_1 / vec2(m_1.x)), (dx_1 / vec2(m_1.x)), (dy_1 / vec2(m_1.x)));
            c_1 = (_e97 * vec4(terrain_1.tints[0].xyz, 1.0));
        }
        float _e106 = w_1.y;
        if (((_e106 > 0.002))) {
            vec4 _e120 = layer_colour(terrain_1, layer_2, 1, (p_1 / vec2(m_1.y)), (dx_1 / vec2(m_1.y)), (dy_1 / vec2(m_1.y)));
            c_2 = (_e120 * vec4(terrain_1.tints[1].xyz, 1.0));
        }
        float _e129 = w_1.z;
        if (((_e129 > 0.002))) {
            vec4 _e143 = layer_colour(terrain_1, layer_3, 2, (p_1 / vec2(m_1.z)), (dx_1 / vec2(m_1.z)), (dy_1 / vec2(m_1.z)));
            c_3 = (_e143 * vec4(terrain_1.tints[2].xyz, 1.0));
        }
        float _e152 = w_1.w;
        if (((_e152 > 0.002))) {
            vec4 _e166 = layer_colour(terrain_1, layer_4, 3, (p_1 / vec2(m_1.w)), (dx_1 / vec2(m_1.w)), (dy_1 / vec2(m_1.w)));
            c_4 = (_e166 * vec4(terrain_1.tints[3].xyz, 1.0));
        }
        float _e174 = c_1.w;
        float _e176 = c_2.w;
        float _e178 = c_3.w;
        float _e180 = c_4.w;
        vec4 open_1 = vec4(_e174, _e176, _e178, _e180);
        float _e184 = w_1.x;
        vec4 _e185 = c_1;
        float _e189 = w_1.y;
        vec4 _e190 = c_2;
        float _e195 = w_1.z;
        vec4 _e196 = c_3;
        float _e201 = w_1.w;
        vec4 _e202 = c_4;
        s_1 = ((((_e184 * _e185.xyz) + (_e189 * _e190.xyz)) + (_e195 * _e196.xyz)) + (_e201 * _e202.xyz));
        bool is_material_1 = ((terrain_1.material.x > 0.5) && (terrain_1.material.w > 0.5));
        if ((((terrain_1.mode.z > 0.5) || is_material_1))) {
            float _e236 = w_1.x;
            if ((_e236 > 0.002)) {
                vec4 _e249 = layer_relief(terrain_1, relief_1, 0, (p_1 / vec2(m_1.x)), (dx_1 / vec2(m_1.x)), (dy_1 / vec2(m_1.x)));
                r_1 = _e249;
            }
            {
                float _e251 = w_1.y;
                if ((_e251 > 0.002)) {
                    vec4 _e264 = layer_relief(terrain_1, relief_1, 1, (p_1 / vec2(m_1.y)), (dx_1 / vec2(m_1.y)), (dy_1 / vec2(m_1.y)));
                    r_2 = _e264;
                }
                float _e266 = w_1.z;
                if ((_e266 > 0.002)) {
                    vec4 _e279 = layer_relief(terrain_1, relief_1, 2, (p_1 / vec2(m_1.z)), (dx_1 / vec2(m_1.z)), (dy_1 / vec2(m_1.z)));
                    r_3 = _e279;
                }
                float _e281 = w_1.w;
                if ((_e281 > 0.002)) {
                    vec4 _e294 = layer_relief(terrain_1, relief_1, 3, (p_1 / vec2(m_1.w)), (dx_1 / vec2(m_1.w)), (dy_1 / vec2(m_1.w)));
                    r_4 = _e294;
                }
            }
            vec4 strength_1 = vec4(terrain_1.tints[0].w, terrain_1.tints[1].w, terrain_1.tints[2].w, terrain_1.tints[3].w);
            if ((terrain_1.mode.z > 0.5)) {
                vec4 _e312 = w_1;
                vec4 _e315 = w_1;
                vec4 part_1 = (_e312 * step(vec4(0.002), _e315));
                vec4 _e320 = r_1;
                vec3 _e321 = mixed_relief(strength_1.x, _e320);
                vec4 _e325 = r_2;
                vec3 _e326 = mixed_relief(strength_1.y, _e325);
                vec4 _e331 = r_3;
                vec3 _e332 = mixed_relief(strength_1.z, _e331);
                vec4 _e337 = r_4;
                vec3 _e338 = mixed_relief(strength_1.w, _e337);
                vec3 way_1 = ((((part_1.x * _e321) + (part_1.y * _e326)) + (part_1.z * _e332)) + (part_1.w * _e338));
                vec3 n_1 = g_1.n;
                vec3 way_2 = normalize((way_1 + vec3(0.0, 0.0, 0.001)));
                vec3 along_1 = normalize((vec3(1.0, 0.0, 0.0) - (n_1 * n_1.x)));
                g_1.n = normalize((((along_1 * way_2.x) - (cross(along_1, n_1) * way_2.y)) + (n_1 * way_2.z)));
            }
            if (is_material_1) {
                vec4 _e369 = w_1;
                g_1.open = dot(_e369, open_1);
                vec4 _e372 = w_1;
                float _e377 = r_1.w;
                float _e379 = r_2.w;
                float _e381 = r_3.w;
                float _e383 = r_4.w;
                g_1.rough = dot(_e372, mix(vec4(terrain_1.material.y), vec4(_e377, _e379, _e381, _e383), strength_1));
            }
        }
        float _e392 = slope_n_1.y;
        float steep_1 = smoothstep(terrain_1.cliff.z, terrain_1.cliff.w, (1.0 - abs(_e392)));
        vec3 q_1 = (place_1 / vec3(terrain_1.cliff.x));
        vec3 qx_1 = dFdx(q_1);
        vec3 qy_1 = dFdy(q_1);
        if ((steep_1 > 0.002)) {
            vec3 _e405 = slope_n_1;
            vec3 a_1 = abs(_e405);
            {
                vec3 power_1 = (((a_1 * a_1) * a_1) * a_1);
                vec3 side_1 = (power_1 / vec3(((power_1.x + power_1.y) + power_1.z)));
                vec4 _e420 = three_sides(cliff_1, q_1, qx_1, qy_1, side_1);
                c_5 = _e420;
                rough_1 = terrain_1.material.y;
                if ((terrain_1.cliff_tint.w > 0.5)) {
                    vec4 tx_1 = textureGrad(cliff_relief_1, vec2(q_1.zy), qx_1.zy, qy_1.zy);
                    vec4 ty_1 = textureGrad(cliff_relief_1, vec2(q_1.xz), qx_1.xz, qy_1.xz);
                    vec4 tz_1 = textureGrad(cliff_relief_1, vec2(q_1.xy), qx_1.xy, qy_1.xy);
                    vec3 bent_1 = (((vec3(0.0, ((tx_1.y * 2.0) - 1.0), ((tx_1.x * 2.0) - 1.0)) * side_1.x) + (vec3(((ty_1.x * 2.0) - 1.0), 0.0, ((ty_1.y * 2.0) - 1.0)) * side_1.y)) + (vec3(((tz_1.x * 2.0) - 1.0), ((tz_1.y * 2.0) - 1.0), 0.0) * side_1.z));
                    vec3 _e486 = g_1.n;
                    vec3 _e487 = slope_n_1;
                    g_1.n = normalize(mix(_e486, normalize((bent_1 + _e487)), steep_1));
                    rough_1 = (((tx_1.w * side_1.x) + (ty_1.w * side_1.y)) + (tz_1.w * side_1.z));
                }
                if (is_material_1) {
                    float _e505 = g_1.open;
                    float _e507 = c_5.w;
                    g_1.open = mix(_e505, _e507, steep_1);
                    float _e511 = g_1.rough;
                    float _e512 = rough_1;
                    g_1.rough = mix(_e511, _e512, steep_1);
                }
            }
            vec3 _e514 = s_1;
            vec4 _e515 = c_5;
            s_1 = mix(_e514, (_e515.xyz * terrain_1.cliff_tint.xyz), steep_1);
        }
        vec3 _e523 = g_1.colour;
        vec3 _e524 = s_1;
        float _e525 = patches_1;
        g_1.colour = mix(_e523, (_e524 * _e525), terrain_1.cliff.y);
    }
    if (((terrain_1.mode.y < 0.5))) {
        float _e542 = grains((place_1 + vec3(17.0, 3.0, 29.0)), 4.0);
        float _e544 = grains(place_1, 0.7);
        detail_1 = ((_e544 * 0.12) + (_e542 * 0.18));
        {
            float _e551 = detail_1;
            float _e558 = grains((place_1 + vec3(7.0, 19.0, 11.0)), 12.0);
            detail_1 = (_e551 + (_e558 * 0.1));
            vec3 px_1 = dFdx(place_1);
            vec3 py_1 = dFdy(place_1);
            vec3 _e565 = g_1.n;
            vec3 rx_1 = cross(py_1, _e565);
            float det_1 = dot(px_1, rx_1);
            float _e568 = dFdx(_e542);
            float _e570 = dFdy(_e542);
            vec3 _e572 = g_1.n;
            vec3 up_1 = (((((_e568 * rx_1) + (_e570 * cross(_e572, px_1))) * sign(det_1)) / vec3(max(abs(det_1), 1e-6))) * 0.016);
            vec3 _e587 = g_1.n;
            g_1.n = normalize((_e587 - (up_1 / vec3(max(1.0, (length(up_1) / 0.1))))));
        }
        vec3 _e599 = g_1.colour;
        float _e600 = detail_1;
        g_1.colour = (_e599 * (1.0 + _e600));
    }
    if ((terrain_1.cover.x > 0.5)) {
        {
            float _e611 = grains(place_1, 1.3);
            float _e620 = grains((place_1 + vec3(5.0, 0.0, 9.0)), 5.0);
            edge_1 = ((_e611 * 0.35) + (_e620 * 0.15));
        }
        float _e626 = edge_1;
        float over_1 = (corner_1.cover.z + (_e626 * 0.6));
        float snow_by_level_1 = (smoothstep(0.0, 0.12, terrain_1.cover_level.x) * ((0.18 * smoothstep(-0.17, 0.03, over_1)) + (0.82 * smoothstep(-0.055, 0.065, over_1))));
        float _e649 = edge_1;
        float snow_by_cells_1 = smoothstep(0.04, 0.42, (corner_1.cover.x + (_e649 * min((corner_1.cover.x * 4.0), 1.0))));
        float _e673 = slope_n_1.y;
        float snow_1 = (((terrain_1.cover_level.z > 0.0) ? snow_by_level_1 : snow_by_cells_1) * (1.0 - smoothstep(terrain_1.cover.w, (terrain_1.cover.w + 0.2), (1.0 - _e673))));
        float ice_1 = smoothstep(0.05, 0.45, corner_1.cover.y);
        vec3 _e687 = g_1.colour;
        float _e690 = edge_1;
        float _e699 = edge_1;
        g_1.colour = mix(mix(_e687, (terrain_1.snow.xyz * (1.0 + (_e690 * 0.12))), snow_1), (terrain_1.ice.xyz * (1.0 + (_e699 * 0.2))), ice_1);
        vec3 _e708 = g_1.n;
        vec3 _e709 = slope_n_1;
        g_1.n = normalize(mix(normalize(mix(_e708, _e709, (snow_1 * 0.6))), vec3(0.0, 1.0, 0.0), ice_1));
        float _e722 = g_1.shine;
        g_1.shine = mix(mix(_e722, terrain_1.snow.w, snow_1), terrain_1.ice.w, ice_1);
    }
    vec3 _e731 = g_1.colour;
    g_1.colour = (_e731 + corner_1.change);
    Ground _e734 = g_1;
    return _e734;
}

)",
R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S7_Frame frame_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex4, tex5, tex6, tex7, tex8, tex9, tex13, tex14);
    S9_SunPlace _e27 = sun_place(frame_1, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, frame_1.sun.xyz) > 0.0)) {
        float _e42 = sun_light(frame_1, tex0, _e27, corner_1.position.xy, 0.0, false);
        lit_1 = _e42;
    }
    float _e45 = lit_1;
    Baked _e53 = u3;
    vec4 _e55 = shaded_buf8_(_e23, corner_1, terrain_1, frame_1, tex1, _e45, tex15, tex18, tex19, tex20, _e53);
    _fs2p_location0 = _e55;
    return;
}

)",
R"(uniform highp sampler2D tex16;

)",
R"(Ground ground(Corner corner_1, Terrain terrain_1, highp sampler2D cliff_1, highp sampler2D detail_normals_1) {
    Ground g_1 = Ground(vec3(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    vec3 slope_n_1 = vec3(0.0);
    float patches_1 = 1.0;
    float blur_1 = 0.0;
    vec4 w_1 = vec4(0.0);
    vec4 c_1 = vec4(0.0);
    vec4 c_2 = vec4(0.0);
    vec4 c_3 = vec4(0.0);
    vec4 c_4 = vec4(0.0);
    vec3 s_1 = vec3(0.0);
    vec4 r_1 = vec4(0.0);
    vec4 r_2 = vec4(0.0);
    vec4 r_3 = vec4(0.0);
    vec4 r_4 = vec4(0.0);
    vec4 c_5 = vec4(0.0);
    float detail_1 = 0.0;
    float edge_1 = 0.0;
    vec3 place_1 = corner_1.place;
    g_1 = Ground(corner_1.colour, normalize(corner_1.n), terrain_1.material.y, 1.0, terrain_1.mode.x);
    vec3 _e32 = g_1.n;
    slope_n_1 = _e32;
    {
        vec2 out_1 = max(max(-(place_1.xz), (place_1.xz - terrain_1.map.zw)), vec2(0.0));
        float far_1 = clamp((max(out_1.x, out_1.y) * 0.5), 0.0, 1.0);
        blur_1 = (far_1 * 7.0);
        float _e65 = blur_1;
        vec4 t_1 = texture(detail_normals_1, vec2(((place_1.xz * terrain_1.detail.xy) + terrain_1.detail.zw)), _e65);
        vec2 flat_1 = ((t_1.xy * 2.0) - vec2(1.0));
        float to_edge_1 = min(min(place_1.x, place_1.z), min((terrain_1.map.z - place_1.x), (terrain_1.map.w - place_1.z)));
        float _e88 = g_1.n.y;
        bool is_border_1 = ((_e88 < 0.3) && (to_edge_1 < 0.02));
        if (!(is_border_1)) {
            vec3 _e107 = g_1.n;
            g_1.n = normalize(mix(normalize(vec3(flat_1.x, sqrt(max((1.0 - dot(flat_1, flat_1)), 0.0)), flat_1.y)), _e107, far_1));
        }
        vec3 _e111 = g_1.n;
        slope_n_1 = _e111;
        patches_1 = ((1.0 + ((t_1.w - 0.5) * terrain_1.blend.y)) * mix(1.0, (0.55 + (0.9 * mix(t_1.z, 0.5, far_1))), terrain_1.blend.z));
        float _e138 = g_1.n.y;
        float rocks_1 = (smoothstep(terrain_1.cliff.z, terrain_1.cliff.w, (1.0 - _e138)) * terrain_1.rock.w);
        vec3 _e147 = g_1.colour;
        float _e157 = patches_1;
        g_1.colour = (mix(_e147, (terrain_1.rock.xyz * (0.85 + (0.3 * t_1.w))), rocks_1) * _e157);
    }
    if ((terrain_1.cover.x > 0.5)) {
        float _e661 = edge_1;
        float over_1 = (corner_1.cover.z + (_e661 * 0.6));
        float snow_by_level_1 = (smoothstep(0.0, 0.12, terrain_1.cover_level.x) * ((0.18 * smoothstep(-0.17, 0.03, over_1)) + (0.82 * smoothstep(-0.055, 0.065, over_1))));
        float _e684 = edge_1;
        float snow_by_cells_1 = smoothstep(0.04, 0.42, (corner_1.cover.x + (_e684 * min((corner_1.cover.x * 4.0), 1.0))));
        float _e708 = slope_n_1.y;
        float snow_1 = (((terrain_1.cover_level.z > 0.0) ? snow_by_level_1 : snow_by_cells_1) * (1.0 - smoothstep(terrain_1.cover.w, (terrain_1.cover.w + 0.2), (1.0 - _e708))));
        float ice_1 = smoothstep(0.05, 0.45, corner_1.cover.y);
        vec3 _e722 = g_1.colour;
        float _e725 = edge_1;
        float _e734 = edge_1;
        g_1.colour = mix(mix(_e722, (terrain_1.snow.xyz * (1.0 + (_e725 * 0.12))), snow_1), (terrain_1.ice.xyz * (1.0 + (_e734 * 0.2))), ice_1);
        vec3 _e743 = g_1.n;
        vec3 _e744 = slope_n_1;
        g_1.n = normalize(mix(normalize(mix(_e743, _e744, (snow_1 * 0.6))), vec3(0.0, 1.0, 0.0), ice_1));
        float _e757 = g_1.shine;
        g_1.shine = mix(mix(_e757, terrain_1.snow.w, snow_1), terrain_1.ice.w, ice_1);
    }
    vec3 _e766 = g_1.colour;
    g_1.colour = (_e766 + corner_1.change);
    Ground _e769 = g_1;
    return _e769;
}

)",
R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S7_Frame frame_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex13, tex16);
    S9_SunPlace _e27 = sun_place(frame_1, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, frame_1.sun.xyz) > 0.0)) {
        float _e42 = sun_light(frame_1, tex0, _e27, corner_1.position.xy, 0.0, false);
        lit_1 = _e42;
    }
    float _e45 = lit_1;
    Baked _e53 = u3;
    vec4 _e55 = shaded_buf8_(_e23, corner_1, terrain_1, frame_1, tex1, _e45, tex15, tex18, tex19, tex20, _e53);
    _fs2p_location0 = _e55;
    return;
}

)",
R"(uniform highp sampler2D tex17;

)",
R"(float sum_of(vec4 v_1) {
    return (((v_1.x + v_1.y) + v_1.z) + v_1.w);
}

)",
R"(Ground ground(Corner corner_1, Terrain terrain_1, highp sampler2D layer_1, highp sampler2D layer_2, highp sampler2D layer_3, highp sampler2D layer_4, highp sampler2D cliff_1, highp sampler2D detail_normals_1, highp sampler2D detail_weights_1) {
    Ground g_1 = Ground(vec3(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    vec3 slope_n_1 = vec3(0.0);
    float patches_1 = 1.0;
    float blur_1 = 0.0;
    vec4 w_1 = vec4(0.0);
    vec4 c_1 = vec4(0.0);
    vec4 c_2 = vec4(0.0);
    vec4 c_3 = vec4(0.0);
    vec4 c_4 = vec4(0.0);
    vec3 s_1 = vec3(0.0);
    vec4 r_1 = vec4(0.0);
    vec4 r_2 = vec4(0.0);
    vec4 r_3 = vec4(0.0);
    vec4 r_4 = vec4(0.0);
    vec4 c_5 = vec4(0.0);
    float detail_1 = 0.0;
    float edge_1 = 0.0;
    vec3 place_1 = corner_1.place;
    g_1 = Ground(corner_1.colour, normalize(corner_1.n), terrain_1.material.y, 1.0, terrain_1.mode.x);
    vec3 _e32 = g_1.n;
    slope_n_1 = _e32;
    {
        vec2 out_1 = max(max(-(place_1.xz), (place_1.xz - terrain_1.map.zw)), vec2(0.0));
        float far_1 = clamp((max(out_1.x, out_1.y) * 0.5), 0.0, 1.0);
        blur_1 = (far_1 * 7.0);
        float _e65 = blur_1;
        vec4 t_1 = texture(detail_normals_1, vec2(((place_1.xz * terrain_1.detail.xy) + terrain_1.detail.zw)), _e65);
        vec2 flat_1 = ((t_1.xy * 2.0) - vec2(1.0));
        float to_edge_1 = min(min(place_1.x, place_1.z), min((terrain_1.map.z - place_1.x), (terrain_1.map.w - place_1.z)));
        float _e88 = g_1.n.y;
        bool is_border_1 = ((_e88 < 0.3) && (to_edge_1 < 0.02));
        if (!(is_border_1)) {
            vec3 _e107 = g_1.n;
            g_1.n = normalize(mix(normalize(vec3(flat_1.x, sqrt(max((1.0 - dot(flat_1, flat_1)), 0.0)), flat_1.y)), _e107, far_1));
        }
        vec3 _e111 = g_1.n;
        slope_n_1 = _e111;
        patches_1 = ((1.0 + ((t_1.w - 0.5) * terrain_1.blend.y)) * mix(1.0, (0.55 + (0.9 * mix(t_1.z, 0.5, far_1))), terrain_1.blend.z));
        float _e138 = g_1.n.y;
        float rocks_1 = (smoothstep(terrain_1.cliff.z, terrain_1.cliff.w, (1.0 - _e138)) * terrain_1.rock.w);
        vec3 _e147 = g_1.colour;
        float _e157 = patches_1;
        g_1.colour = (mix(_e147, (terrain_1.rock.xyz * (0.85 + (0.3 * t_1.w))), rocks_1) * _e157);
    }
    if (((terrain_1.mode.y > 0.5))) {
        {
            float _e175 = blur_1;
            vec4 _e176 = texture(detail_weights_1, vec2(((place_1.xz * terrain_1.detail.xy) + terrain_1.detail.zw)), _e175);
            w_1 = _e176;
        }
        vec4 _e177 = w_1;
        vec4 _e178 = w_1;
        float _e179 = sum_of(_e178);
        w_1 = (_e177 / vec4(max(_e179, 0.0001)));
        vec2 p_1 = place_1.xz;
        vec2 dx_1 = dFdx(p_1);
        vec2 dy_1 = dFdy(p_1);
        vec4 m_1 = terrain_1.metres;
        float _e202 = w_1.x;
        {
            vec4 _e216 = layer_colour(terrain_1, layer_1, 0, (p_1 / vec2(m_1.x)), (dx_1 / vec2(m_1.x)), (dy_1 / vec2(m_1.x)));
            c_1 = (_e216 * vec4(terrain_1.tints[0].xyz, 1.0));
        }
        float _e225 = w_1.y;
        {
            vec4 _e239 = layer_colour(terrain_1, layer_2, 1, (p_1 / vec2(m_1.y)), (dx_1 / vec2(m_1.y)), (dy_1 / vec2(m_1.y)));
            c_2 = (_e239 * vec4(terrain_1.tints[1].xyz, 1.0));
        }
        float _e248 = w_1.z;
        {
            vec4 _e262 = layer_colour(terrain_1, layer_3, 2, (p_1 / vec2(m_1.z)), (dx_1 / vec2(m_1.z)), (dy_1 / vec2(m_1.z)));
            c_3 = (_e262 * vec4(terrain_1.tints[2].xyz, 1.0));
        }
        float _e271 = w_1.w;
        {
            vec4 _e285 = layer_colour(terrain_1, layer_4, 3, (p_1 / vec2(m_1.w)), (dx_1 / vec2(m_1.w)), (dy_1 / vec2(m_1.w)));
            c_4 = (_e285 * vec4(terrain_1.tints[3].xyz, 1.0));
        }
        float _e293 = c_1.w;
        float _e295 = c_2.w;
        float _e297 = c_3.w;
        float _e299 = c_4.w;
        vec4 open_1 = vec4(_e293, _e295, _e297, _e299);
        {
            vec3 third_1 = vec3(0.33);
            vec4 _e304 = w_1;
            vec4 _e307 = c_1;
            vec4 _e310 = c_2;
            vec4 _e313 = c_3;
            vec4 _e316 = c_4;
            vec4 heights_1 = (_e304 + (terrain_1.blend.x * (vec4(dot(_e307.xyz, third_1), dot(_e310.xyz, third_1), dot(_e313.xyz, third_1), dot(_e316.xyz, third_1)) - vec4(0.5))));
            float least_1 = (max(max(heights_1.x, heights_1.y), max(heights_1.z, heights_1.w)) - (0.25 * (1.0 - (0.5 * terrain_1.blend.x))));
            vec4 _e348 = w_1;
            vec4 on_top_1 = (max((heights_1 - vec4(least_1)), vec4(0.0)) * step(vec4(0.002), _e348));
            vec4 _e351 = w_1;
            float _e352 = sum_of(on_top_1);
            w_1 = mix(_e351, (on_top_1 / vec4(max(_e352, 0.0001))), terrain_1.blend.x);
        }
        float _e361 = w_1.x;
        vec4 _e362 = c_1;
        float _e366 = w_1.y;
        vec4 _e367 = c_2;
        float _e372 = w_1.z;
        vec4 _e373 = c_3;
        float _e378 = w_1.w;
        vec4 _e379 = c_4;
        s_1 = ((((_e361 * _e362.xyz) + (_e366 * _e367.xyz)) + (_e372 * _e373.xyz)) + (_e378 * _e379.xyz));
        bool is_material_1 = ((terrain_1.material.x > 0.5) && (terrain_1.material.w > 0.5));
        float _e569 = slope_n_1.y;
        float steep_1 = smoothstep(terrain_1.cliff.z, terrain_1.cliff.w, (1.0 - abs(_e569)));
        vec3 q_1 = (place_1 / vec3(terrain_1.cliff.x));
        vec3 qx_1 = dFdx(q_1);
        vec3 qy_1 = dFdy(q_1);
        if ((steep_1 > 0.002)) {
            vec3 _e582 = slope_n_1;
            vec3 a_1 = abs(_e582);
            {
                if ((a_1.y > max(a_1.x, a_1.z))) {
                    vec4 _e595 = textureGrad(cliff_1, vec2(q_1.xz), qx_1.xz, qy_1.xz);
                    c_5 = _e595;
                } else {
                    if ((a_1.x > a_1.z)) {
                        vec4 _e602 = textureGrad(cliff_1, vec2(q_1.zy), qx_1.zy, qy_1.zy);
                        c_5 = _e602;
                    } else {
                        vec4 _e606 = textureGrad(cliff_1, vec2(q_1.xy), qx_1.xy, qy_1.xy);
                        c_5 = _e606;
                    }
                }
            }
            vec3 _e607 = s_1;
            vec4 _e608 = c_5;
            s_1 = mix(_e607, (_e608.xyz * terrain_1.cliff_tint.xyz), steep_1);
        }
        vec3 _e616 = g_1.colour;
        vec3 _e617 = s_1;
        float _e618 = patches_1;
        g_1.colour = mix(_e616, (_e617 * _e618), terrain_1.cliff.y);
    }
    if (((terrain_1.mode.y < 0.5))) {
        float _e635 = grains((place_1 + vec3(17.0, 3.0, 29.0)), 4.0);
        float _e637 = grains(place_1, 0.7);
        detail_1 = ((_e637 * 0.12) + (_e635 * 0.18));
        vec3 _e647 = g_1.colour;
        float _e648 = detail_1;
        g_1.colour = (_e647 * (1.0 + _e648));
    }
    if ((terrain_1.cover.x > 0.5)) {
        {
            float _e659 = grains(place_1, 1.3);
            float _e668 = grains((place_1 + vec3(5.0, 0.0, 9.0)), 5.0);
            edge_1 = ((_e659 * 0.35) + (_e668 * 0.15));
        }
        float _e674 = edge_1;
        float over_1 = (corner_1.cover.z + (_e674 * 0.6));
        float snow_by_level_1 = (smoothstep(0.0, 0.12, terrain_1.cover_level.x) * ((0.18 * smoothstep(-0.17, 0.03, over_1)) + (0.82 * smoothstep(-0.055, 0.065, over_1))));
        float _e697 = edge_1;
        float snow_by_cells_1 = smoothstep(0.04, 0.42, (corner_1.cover.x + (_e697 * min((corner_1.cover.x * 4.0), 1.0))));
        float _e721 = slope_n_1.y;
        float snow_1 = (((terrain_1.cover_level.z > 0.0) ? snow_by_level_1 : snow_by_cells_1) * (1.0 - smoothstep(terrain_1.cover.w, (terrain_1.cover.w + 0.2), (1.0 - _e721))));
        float ice_1 = smoothstep(0.05, 0.45, corner_1.cover.y);
        vec3 _e735 = g_1.colour;
        float _e738 = edge_1;
        float _e747 = edge_1;
        g_1.colour = mix(mix(_e735, (terrain_1.snow.xyz * (1.0 + (_e738 * 0.12))), snow_1), (terrain_1.ice.xyz * (1.0 + (_e747 * 0.2))), ice_1);
        vec3 _e756 = g_1.n;
        vec3 _e757 = slope_n_1;
        g_1.n = normalize(mix(normalize(mix(_e756, _e757, (snow_1 * 0.6))), vec3(0.0, 1.0, 0.0), ice_1));
        float _e770 = g_1.shine;
        g_1.shine = mix(mix(_e770, terrain_1.snow.w, snow_1), terrain_1.ice.w, ice_1);
    }
    vec3 _e779 = g_1.colour;
    g_1.colour = (_e779 + corner_1.change);
    Ground _e782 = g_1;
    return _e782;
}

)",
R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S7_Frame frame_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex5, tex6, tex7, tex8, tex13, tex16, tex17);
    S9_SunPlace _e27 = sun_place(frame_1, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, frame_1.sun.xyz) > 0.0)) {
        float _e42 = sun_light(frame_1, tex0, _e27, corner_1.position.xy, 0.0, false);
        lit_1 = _e42;
    }
    float _e45 = lit_1;
    Baked _e53 = u3;
    vec4 _e55 = shaded_buf8_(_e23, corner_1, terrain_1, frame_1, tex1, _e45, tex15, tex18, tex19, tex20, _e53);
    _fs2p_location0 = _e55;
    return;
}

)",
R"(Ground ground(Corner corner_1, Terrain terrain_1, highp sampler2D layer_1, highp sampler2D layer_2, highp sampler2D layer_3, highp sampler2D layer_4, highp sampler2D relief_1, highp sampler2D relief_2, highp sampler2D relief_3, highp sampler2D relief_4, highp sampler2D cliff_1, highp sampler2D cliff_relief_1, highp sampler2D detail_normals_1, highp sampler2D detail_weights_1) {
    Ground g_1 = Ground(vec3(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    vec3 slope_n_1 = vec3(0.0);
    float patches_1 = 1.0;
    float blur_1 = 0.0;
    vec4 w_1 = vec4(0.0);
    vec4 c_1 = vec4(0.0);
    vec4 c_2 = vec4(0.0);
    vec4 c_3 = vec4(0.0);
    vec4 c_4 = vec4(0.0);
    vec3 s_1 = vec3(0.0);
    vec4 r_1 = vec4(0.0);
    vec4 r_2 = vec4(0.0);
    vec4 r_3 = vec4(0.0);
    vec4 r_4 = vec4(0.0);
    vec4 c_5 = vec4(0.0);
    float rough_1 = 0.0;
    float detail_1 = 0.0;
    float edge_1 = 0.0;
    vec3 place_1 = corner_1.place;
    g_1 = Ground(corner_1.colour, normalize(corner_1.n), terrain_1.material.y, 1.0, terrain_1.mode.x);
    vec3 _e32 = g_1.n;
    slope_n_1 = _e32;
    {
        vec2 out_1 = max(max(-(place_1.xz), (place_1.xz - terrain_1.map.zw)), vec2(0.0));
        float far_1 = clamp((max(out_1.x, out_1.y) * 0.5), 0.0, 1.0);
        blur_1 = (far_1 * 7.0);
        float _e65 = blur_1;
        vec4 t_1 = texture(detail_normals_1, vec2(((place_1.xz * terrain_1.detail.xy) + terrain_1.detail.zw)), _e65);
        vec2 flat_1 = ((t_1.xy * 2.0) - vec2(1.0));
        float to_edge_1 = min(min(place_1.x, place_1.z), min((terrain_1.map.z - place_1.x), (terrain_1.map.w - place_1.z)));
        float _e88 = g_1.n.y;
        bool is_border_1 = ((_e88 < 0.3) && (to_edge_1 < 0.02));
        if (!(is_border_1)) {
            vec3 _e107 = g_1.n;
            g_1.n = normalize(mix(normalize(vec3(flat_1.x, sqrt(max((1.0 - dot(flat_1, flat_1)), 0.0)), flat_1.y)), _e107, far_1));
        }
        vec3 _e111 = g_1.n;
        slope_n_1 = _e111;
        patches_1 = ((1.0 + ((t_1.w - 0.5) * terrain_1.blend.y)) * mix(1.0, (0.55 + (0.9 * mix(t_1.z, 0.5, far_1))), terrain_1.blend.z));
        float _e138 = g_1.n.y;
        float rocks_1 = (smoothstep(terrain_1.cliff.z, terrain_1.cliff.w, (1.0 - _e138)) * terrain_1.rock.w);
        vec3 _e147 = g_1.colour;
        float _e157 = patches_1;
        g_1.colour = (mix(_e147, (terrain_1.rock.xyz * (0.85 + (0.3 * t_1.w))), rocks_1) * _e157);
    }
    if (((terrain_1.mode.y > 0.5))) {
        {
            float _e175 = blur_1;
            vec4 _e176 = texture(detail_weights_1, vec2(((place_1.xz * terrain_1.detail.xy) + terrain_1.detail.zw)), _e175);
            w_1 = _e176;
        }
        vec4 _e177 = w_1;
        vec4 _e178 = w_1;
        float _e179 = sum_of(_e178);
        w_1 = (_e177 / vec4(max(_e179, 0.0001)));
        vec2 p_1 = place_1.xz;
        vec2 dx_1 = dFdx(p_1);
        vec2 dy_1 = dFdy(p_1);
        vec4 m_1 = terrain_1.metres;
        float _e202 = w_1.x;
        {
            vec4 _e216 = layer_colour(terrain_1, layer_1, 0, (p_1 / vec2(m_1.x)), (dx_1 / vec2(m_1.x)), (dy_1 / vec2(m_1.x)));
            c_1 = (_e216 * vec4(terrain_1.tints[0].xyz, 1.0));
        }
        float _e225 = w_1.y;
        {
            vec4 _e239 = layer_colour(terrain_1, layer_2, 1, (p_1 / vec2(m_1.y)), (dx_1 / vec2(m_1.y)), (dy_1 / vec2(m_1.y)));
            c_2 = (_e239 * vec4(terrain_1.tints[1].xyz, 1.0));
        }
        float _e248 = w_1.z;
        {
            vec4 _e262 = layer_colour(terrain_1, layer_3, 2, (p_1 / vec2(m_1.z)), (dx_1 / vec2(m_1.z)), (dy_1 / vec2(m_1.z)));
            c_3 = (_e262 * vec4(terrain_1.tints[2].xyz, 1.0));
        }
        float _e271 = w_1.w;
        {
            vec4 _e285 = layer_colour(terrain_1, layer_4, 3, (p_1 / vec2(m_1.w)), (dx_1 / vec2(m_1.w)), (dy_1 / vec2(m_1.w)));
            c_4 = (_e285 * vec4(terrain_1.tints[3].xyz, 1.0));
        }
        float _e293 = c_1.w;
        float _e295 = c_2.w;
        float _e297 = c_3.w;
        float _e299 = c_4.w;
        vec4 open_1 = vec4(_e293, _e295, _e297, _e299);
        {
            {
                vec2 q_1 = (vec2(((0.8 * p_1.x) - (0.6 * p_1.y)), ((0.6 * p_1.x) + (0.8 * p_1.y))) / vec2(3.7));
                bool _e320 = is_loose(terrain_1, 0);
                bool _e325 = is_loose(terrain_1, 1);
                bool _e330 = is_loose(terrain_1, 2);
                bool _e335 = is_loose(terrain_1, 3);
                vec4 much_1 = vec4((_e320 ? 0.0 : 0.35), (_e325 ? 0.0 : 0.35), (_e330 ? 0.0 : 0.35), (_e335 ? 0.0 : 0.35));
                vec4 _e340 = c_1;
                vec4 _e344 = texture(layer_1, vec2((q_1 / vec2(m_1.x))));
                c_1 = mix(_e340, (_e344 * terrain_1.tints[0]), much_1.x);
                vec4 _e350 = c_2;
                vec4 _e354 = texture(layer_2, vec2((q_1 / vec2(m_1.y))));
                c_2 = mix(_e350, (_e354 * terrain_1.tints[1]), much_1.y);
                vec4 _e360 = c_3;
                vec4 _e364 = texture(layer_3, vec2((q_1 / vec2(m_1.z))));
                c_3 = mix(_e360, (_e364 * terrain_1.tints[2]), much_1.z);
                vec4 _e370 = c_4;
                vec4 _e374 = texture(layer_4, vec2((q_1 / vec2(m_1.w))));
                c_4 = mix(_e370, (_e374 * terrain_1.tints[3]), much_1.w);
            }
            vec3 third_1 = vec3(0.33);
            vec4 _e382 = w_1;
            vec4 _e385 = c_1;
            vec4 _e388 = c_2;
            vec4 _e391 = c_3;
            vec4 _e394 = c_4;
            vec4 heights_1 = (_e382 + (terrain_1.blend.x * (vec4(dot(_e385.xyz, third_1), dot(_e388.xyz, third_1), dot(_e391.xyz, third_1), dot(_e394.xyz, third_1)) - vec4(0.5))));
            float least_1 = (max(max(heights_1.x, heights_1.y), max(heights_1.z, heights_1.w)) - (0.25 * (1.0 - (0.5 * terrain_1.blend.x))));
            vec4 _e426 = w_1;
            vec4 on_top_1 = (max((heights_1 - vec4(least_1)), vec4(0.0)) * step(vec4(0.002), _e426));
            vec4 _e429 = w_1;
            float _e430 = sum_of(on_top_1);
            w_1 = mix(_e429, (on_top_1 / vec4(max(_e430, 0.0001))), terrain_1.blend.x);
        }
        float _e439 = w_1.x;
        vec4 _e440 = c_1;
        float _e444 = w_1.y;
        vec4 _e445 = c_2;
        float _e450 = w_1.z;
        vec4 _e451 = c_3;
        float _e456 = w_1.w;
        vec4 _e457 = c_4;
        s_1 = ((((_e439 * _e440.xyz) + (_e444 * _e445.xyz)) + (_e450 * _e451.xyz)) + (_e456 * _e457.xyz));
        bool is_material_1 = ((terrain_1.material.x > 0.5) && (terrain_1.material.w > 0.5));
        if ((((terrain_1.mode.z > 0.5) || is_material_1))) {
            float _e491 = w_1.x;
            if ((_e491 > 0.002)) {
                vec4 _e504 = layer_relief(terrain_1, relief_1, 0, (p_1 / vec2(m_1.x)), (dx_1 / vec2(m_1.x)), (dy_1 / vec2(m_1.x)));
                r_1 = _e504;
            }
            {
                float _e506 = w_1.y;
                if ((_e506 > 0.002)) {
                    vec4 _e519 = layer_relief(terrain_1, relief_2, 1, (p_1 / vec2(m_1.y)), (dx_1 / vec2(m_1.y)), (dy_1 / vec2(m_1.y)));
                    r_2 = _e519;
                }
                float _e521 = w_1.z;
                if ((_e521 > 0.002)) {
                    vec4 _e534 = layer_relief(terrain_1, relief_3, 2, (p_1 / vec2(m_1.z)), (dx_1 / vec2(m_1.z)), (dy_1 / vec2(m_1.z)));
                    r_3 = _e534;
                }
                float _e536 = w_1.w;
                if ((_e536 > 0.002)) {
                    vec4 _e549 = layer_relief(terrain_1, relief_4, 3, (p_1 / vec2(m_1.w)), (dx_1 / vec2(m_1.w)), (dy_1 / vec2(m_1.w)));
                    r_4 = _e549;
                }
            }
            vec4 strength_1 = vec4(terrain_1.tints[0].w, terrain_1.tints[1].w, terrain_1.tints[2].w, terrain_1.tints[3].w);
            if ((terrain_1.mode.z > 0.5)) {
                vec4 _e567 = w_1;
                vec4 _e570 = w_1;
                vec4 part_1 = (_e567 * step(vec4(0.002), _e570));
                vec4 _e575 = r_1;
                vec3 _e576 = mixed_relief(strength_1.x, _e575);
                vec4 _e580 = r_2;
                vec3 _e581 = mixed_relief(strength_1.y, _e580);
                vec4 _e586 = r_3;
                vec3 _e587 = mixed_relief(strength_1.z, _e586);
                vec4 _e592 = r_4;
                vec3 _e593 = mixed_relief(strength_1.w, _e592);
                vec3 way_1 = ((((part_1.x * _e576) + (part_1.y * _e581)) + (part_1.z * _e587)) + (part_1.w * _e593));
                vec3 n_1 = g_1.n;
                vec3 way_2 = normalize((way_1 + vec3(0.0, 0.0, 0.001)));
                vec3 along_1 = normalize((vec3(1.0, 0.0, 0.0) - (n_1 * n_1.x)));
                g_1.n = normalize((((along_1 * way_2.x) - (cross(along_1, n_1) * way_2.y)) + (n_1 * way_2.z)));
            }
            if (is_material_1) {
                vec4 _e624 = w_1;
                g_1.open = dot(_e624, open_1);
                vec4 _e627 = w_1;
                float _e632 = r_1.w;
                float _e634 = r_2.w;
                float _e636 = r_3.w;
                float _e638 = r_4.w;
                g_1.rough = dot(_e627, mix(vec4(terrain_1.material.y), vec4(_e632, _e634, _e636, _e638), strength_1));
            }
        }
        float _e647 = slope_n_1.y;
        float steep_1 = smoothstep(terrain_1.cliff.z, terrain_1.cliff.w, (1.0 - abs(_e647)));
        vec3 q_2 = (place_1 / vec3(terrain_1.cliff.x));
        vec3 qx_1 = dFdx(q_2);
        vec3 qy_1 = dFdy(q_2);
        if ((steep_1 > 0.002)) {
            vec3 _e660 = slope_n_1;
            vec3 a_1 = abs(_e660);
            {
                vec3 power_1 = (((a_1 * a_1) * a_1) * a_1);
                vec3 side_1 = (power_1 / vec3(((power_1.x + power_1.y) + power_1.z)));
                vec4 _e675 = three_sides(cliff_1, q_2, qx_1, qy_1, side_1);
                c_5 = _e675;
                rough_1 = terrain_1.material.y;
                if ((terrain_1.cliff_tint.w > 0.5)) {
                    vec4 tx_1 = textureGrad(cliff_relief_1, vec2(q_2.zy), qx_1.zy, qy_1.zy);
                    vec4 ty_1 = textureGrad(cliff_relief_1, vec2(q_2.xz), qx_1.xz, qy_1.xz);
                    vec4 tz_1 = textureGrad(cliff_relief_1, vec2(q_2.xy), qx_1.xy, qy_1.xy);
                    vec3 bent_1 = (((vec3(0.0, ((tx_1.y * 2.0) - 1.0), ((tx_1.x * 2.0) - 1.0)) * side_1.x) + (vec3(((ty_1.x * 2.0) - 1.0), 0.0, ((ty_1.y * 2.0) - 1.0)) * side_1.y)) + (vec3(((tz_1.x * 2.0) - 1.0), ((tz_1.y * 2.0) - 1.0), 0.0) * side_1.z));
                    vec3 _e741 = g_1.n;
                    vec3 _e742 = slope_n_1;
                    g_1.n = normalize(mix(_e741, normalize((bent_1 + _e742)), steep_1));
                    rough_1 = (((tx_1.w * side_1.x) + (ty_1.w * side_1.y)) + (tz_1.w * side_1.z));
                }
                if (is_material_1) {
                    float _e760 = g_1.open;
                    float _e762 = c_5.w;
                    g_1.open = mix(_e760, _e762, steep_1);
                    float _e766 = g_1.rough;
                    float _e767 = rough_1;
                    g_1.rough = mix(_e766, _e767, steep_1);
                }
            }
            vec3 _e769 = s_1;
            vec4 _e770 = c_5;
            s_1 = mix(_e769, (_e770.xyz * terrain_1.cliff_tint.xyz), steep_1);
        }
        vec3 _e778 = g_1.colour;
        vec3 _e779 = s_1;
        float _e780 = patches_1;
        g_1.colour = mix(_e778, (_e779 * _e780), terrain_1.cliff.y);
    }
    if (((terrain_1.mode.y < 0.5))) {
        float _e797 = grains((place_1 + vec3(17.0, 3.0, 29.0)), 4.0);
        float _e799 = grains(place_1, 0.7);
        detail_1 = ((_e799 * 0.12) + (_e797 * 0.18));
        {
            float _e806 = detail_1;
            float _e813 = grains((place_1 + vec3(7.0, 19.0, 11.0)), 12.0);
            detail_1 = (_e806 + (_e813 * 0.1));
            vec3 px_1 = dFdx(place_1);
            vec3 py_1 = dFdy(place_1);
            vec3 _e820 = g_1.n;
            vec3 rx_1 = cross(py_1, _e820);
            float det_1 = dot(px_1, rx_1);
)"
R"(            float _e823 = dFdx(_e797);
            float _e825 = dFdy(_e797);
            vec3 _e827 = g_1.n;
            vec3 up_1 = (((((_e823 * rx_1) + (_e825 * cross(_e827, px_1))) * sign(det_1)) / vec3(max(abs(det_1), 1e-6))) * 0.016);
            vec3 _e842 = g_1.n;
            g_1.n = normalize((_e842 - (up_1 / vec3(max(1.0, (length(up_1) / 0.1))))));
        }
        vec3 _e854 = g_1.colour;
        float _e855 = detail_1;
        g_1.colour = (_e854 * (1.0 + _e855));
    }
    if ((terrain_1.cover.x > 0.5)) {
        {
            float _e866 = grains(place_1, 1.3);
            float _e875 = grains((place_1 + vec3(5.0, 0.0, 9.0)), 5.0);
            edge_1 = ((_e866 * 0.35) + (_e875 * 0.15));
        }
        float _e881 = edge_1;
        float over_1 = (corner_1.cover.z + (_e881 * 0.6));
        float snow_by_level_1 = (smoothstep(0.0, 0.12, terrain_1.cover_level.x) * ((0.18 * smoothstep(-0.17, 0.03, over_1)) + (0.82 * smoothstep(-0.055, 0.065, over_1))));
        float _e904 = edge_1;
        float snow_by_cells_1 = smoothstep(0.04, 0.42, (corner_1.cover.x + (_e904 * min((corner_1.cover.x * 4.0), 1.0))));
        float _e928 = slope_n_1.y;
        float snow_1 = (((terrain_1.cover_level.z > 0.0) ? snow_by_level_1 : snow_by_cells_1) * (1.0 - smoothstep(terrain_1.cover.w, (terrain_1.cover.w + 0.2), (1.0 - _e928))));
        float ice_1 = smoothstep(0.05, 0.45, corner_1.cover.y);
        vec3 _e942 = g_1.colour;
        float _e945 = edge_1;
        float _e954 = edge_1;
        g_1.colour = mix(mix(_e942, (terrain_1.snow.xyz * (1.0 + (_e945 * 0.12))), snow_1), (terrain_1.ice.xyz * (1.0 + (_e954 * 0.2))), ice_1);
        vec3 _e963 = g_1.n;
        vec3 _e964 = slope_n_1;
        g_1.n = normalize(mix(normalize(mix(_e963, _e964, (snow_1 * 0.6))), vec3(0.0, 1.0, 0.0), ice_1));
        float _e977 = g_1.shine;
        g_1.shine = mix(mix(_e977, terrain_1.snow.w, snow_1), terrain_1.ice.w, ice_1);
    }
    vec3 _e986 = g_1.colour;
    g_1.colour = (_e986 + corner_1.change);
    Ground _e989 = g_1;
    return _e989;
}

)",
R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S7_Frame frame_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex5, tex6, tex7, tex8, tex9, tex10, tex11, tex12, tex13, tex14, tex16, tex17);
    S9_SunPlace _e27 = sun_place(frame_1, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, frame_1.sun.xyz) > 0.0)) {
        float _e42 = sun_light(frame_1, tex0, _e27, corner_1.position.xy, 0.0, false);
        lit_1 = _e42;
    }
    float _e45 = lit_1;
    Baked _e53 = u3;
    vec4 _e55 = shaded_buf8_(_e23, corner_1, terrain_1, frame_1, tex1, _e45, tex15, tex18, tex19, tex20, _e53);
    _fs2p_location0 = _e55;
    return;
}

)",
R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S7_Frame frame_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex13, tex14);
    S9_SunPlace _e27 = sun_place(frame_1, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, frame_1.sun.xyz) > 0.0)) {
        float _e42 = sun_light(frame_1, tex0, _e27, corner_1.position.xy, 0.0, false);
        lit_1 = _e42;
    }
    float _e45 = lit_1;
    Baked _e53 = u3;
    vec4 _e55 = shaded_buf8_(_e23, corner_1, terrain_1, frame_1, tex1, _e45, tex15, tex18, tex19, tex20, _e53);
    _fs2p_location0 = _e55;
    return;
}

)",
R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S7_Frame frame_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex5, tex6, tex7, tex8, tex13, tex14, tex4);
    S9_SunPlace _e27 = sun_place(frame_1, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, frame_1.sun.xyz) > 0.0)) {
        float _e42 = sun_light(frame_1, tex0, _e27, corner_1.position.xy, 0.0, false);
        lit_1 = _e42;
    }
    float _e45 = lit_1;
    Baked _e53 = u3;
    vec4 _e55 = shaded_buf8_(_e23, corner_1, terrain_1, frame_1, tex1, _e45, tex15, tex18, tex19, tex20, _e53);
    _fs2p_location0 = _e55;
    return;
}

)",
NEMI_COMPUTE_GLSL(R"(uniform highp sampler2D tex0;

)"),
NEMI_COMPUTE_GLSL(R"(uniform highp sampler2D tex1;

)"),
NEMI_COMPUTE_GLSL(R"(uniform highp sampler2D tex21;

)"),
NEMI_COMPUTE_GLSL(R"(float sun_depth(highp sampler2D sun_map_1, vec2 uv_1) {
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
NEMI_COMPUTE_GLSL(R"(vec2 before_surface(highp sampler2D sun_map_1, vec2 uv_1, float depth_1, vec2 slope_1) {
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

)"),
NEMI_COMPUTE_GLSL(R"(float height(S7_Frame frame_1, highp sampler2D heights_1, vec2 place_1) {
    vec2 uv_1 = ((place_1 - frame_1.field.xy) * frame_1.field.zw);
    if (((((uv_1.x < 0.0) || (uv_1.y < 0.0)) || (uv_1.x > 1.0)) || (uv_1.y > 1.0))) {
        return (frame_1.field_height.x - 10000.0);
    }
    vec4 t_1 = textureLod(heights_1, vec2(uv_1), 0.0);
    return (frame_1.field_height.x + ((frame_1.field_height.y * ((t_1.x * 65280.0) + (t_1.y * 255.0))) / 65535.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 shaded_buf10_(Ground g_1, Corner corner_1, Terrain terrain_1, S7_Frame frame_1, highp sampler2D light_map_1, float shadow_1, highp sampler2D seen_1, highp sampler2D heights_1, highp sampler2D page_1, highp sampler2D shade_1, Baked baked_1, highp sampler2D probes_1) {
    float lit_1 = 0.0;
    vec3 around_1 = vec3(0.0);
    vec3 c_1 = vec3(0.0);
    vec3 place_1 = corner_1.place;
    vec3 base_1 = (g_1.colour * g_1.colour);
    vec3 way_1 = normalize(frame_1.sun.xyz);
    vec3 to_eye_1 = (frame_1.eye.xyz - place_1);
    vec3 eye_1 = normalize(to_eye_1);
    float facing_1 = max(dot(g_1.n, way_1), 0.0);
    lit_1 = shadow_1;
    if (((facing_1 > 0.0))) {
        float _e35 = lit_1;
        float _e36 = hill_shadow(frame_1, heights_1, place_1);
        lit_1 = min(_e35, _e36);
    }
    float _e38 = lit_1;
    float _e39 = cloud_shade_buf9_(place_1);
    lit_1 = (_e38 * _e39);
    vec3 _e43 = decode(frame_1.sun_colour.xyz);
    vec3 sun_1 = (_e43 * frame_1.sun.w);
    vec3 _e49 = decode(frame_1.ground.xyz);
    vec3 _e52 = decode(frame_1.sky.xyz);
    around_1 = mix(_e49, _e52, ((g_1.n.y * 0.5) + 0.5));
    if (((baked_1.mode.x >= 0.5))) {
        float _e68 = lit_1;
        vec4 _e69 = baked_light(baked_1, page_1, shade_1, place_1, (sun_1 * facing_1), _e68);
        around_1 = _e69.xyz;
        lit_1 = _e69.w;
    }
    if ((terrain_1.material.x > 0.5)) {
        vec3 _e80 = around_1;
        float _e81 = lit_1;
        vec3 _e84 = material_light(base_1, g_1.n, way_1, eye_1, sun_1, _e80, _e81, g_1.rough, g_1.open);
        vec3 _e89 = simple_light_buf8_(light_map_1, place_1, g_1.n, eye_1, 0.0);
        c_1 = (_e84 + ((base_1 * 0.96) * _e89));
    } else {
        float shine_1 = (pow(max(dot(g_1.n, normalize((way_1 + eye_1))), 0.0), 40.0) * g_1.shine);
        float rim_1 = (pow((1.0 - max(dot(g_1.n, eye_1), 0.0)), 3.0) * 0.25);
        vec3 _e112 = around_1;
        float _e117 = lit_1;
        vec3 _e123 = simple_light_buf8_(light_map_1, place_1, g_1.n, eye_1, terrain_1.mode.x);
        float _e127 = lit_1;
        c_1 = ((base_1 * (((_e112 * (1.0 + rim_1)) + ((sun_1 * facing_1) * _e117)) + _e123)) + ((sun_1 * shine_1) * _e127));
    }
    {
        vec3 _e130 = c_1;
        vec3 _e132 = boxes_light_buf1_(probes_1, place_1, g_1.n);
        c_1 = (_e130 + (base_1 * _e132));
    }
    vec3 colour_1 = c_1;
    vec3 _e138 = decode(frame_1.fog.xyz);
    float density_1 = frame_1.fog.w;
    float distance_1 = length(to_eye_1);
    c_1 = mix(colour_1, _e138, (1.0 - exp((-(distance_1) * density_1))));
    vec3 _e148 = c_1;
    vec3 _e153 = tone(_e148, (frame_1.sky.w > 0.5));
    vec3 _e154 = encode(_e153);
    if ((terrain_1.mode.w <= 0.5)) {
        return vec4(_e154, 1.0);
    }
    vec3 _e164 = under_fog(terrain_1, place_1.xz, corner_1.position.xy, _e154, seen_1);
    return vec4(_e164, 1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S7_Frame frame_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1);
    S9_SunPlace _e27 = sun_place(frame_1, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, frame_1.sun.xyz) > 0.0)) {
        float _e42 = sun_light(frame_1, tex0, _e27, corner_1.position.xy, 0.0, false);
        lit_1 = _e42;
    }
    float _e45 = lit_1;
    Baked _e53 = u3;
    vec4 _e55 = shaded_buf10_(_e23, corner_1, terrain_1, frame_1, tex1, _e45, tex15, tex18, tex19, tex20, _e53, tex21);
    _fs2p_location0 = _e55;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S7_Frame frame_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex4, tex5, tex6, tex7, tex8, tex13);
    S9_SunPlace _e27 = sun_place(frame_1, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, frame_1.sun.xyz) > 0.0)) {
        float _e42 = sun_light(frame_1, tex0, _e27, corner_1.position.xy, 0.0, false);
        lit_1 = _e42;
    }
    float _e45 = lit_1;
    Baked _e53 = u3;
    vec4 _e55 = shaded_buf10_(_e23, corner_1, terrain_1, frame_1, tex1, _e45, tex15, tex18, tex19, tex20, _e53, tex21);
    _fs2p_location0 = _e55;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S7_Frame frame_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex4, tex5, tex6, tex7, tex8, tex9, tex10, tex11, tex12, tex13, tex14);
    S9_SunPlace _e27 = sun_place(frame_1, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, frame_1.sun.xyz) > 0.0)) {
        float _e42 = sun_light(frame_1, tex0, _e27, corner_1.position.xy, 0.0, false);
        lit_1 = _e42;
    }
    float _e45 = lit_1;
    Baked _e53 = u3;
    vec4 _e55 = shaded_buf10_(_e23, corner_1, terrain_1, frame_1, tex1, _e45, tex15, tex18, tex19, tex20, _e53, tex21);
    _fs2p_location0 = _e55;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S7_Frame frame_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex13, tex16);
    S9_SunPlace _e27 = sun_place(frame_1, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, frame_1.sun.xyz) > 0.0)) {
        float _e42 = sun_light(frame_1, tex0, _e27, corner_1.position.xy, 0.0, false);
        lit_1 = _e42;
    }
    float _e45 = lit_1;
    Baked _e53 = u3;
    vec4 _e55 = shaded_buf10_(_e23, corner_1, terrain_1, frame_1, tex1, _e45, tex15, tex18, tex19, tex20, _e53, tex21);
    _fs2p_location0 = _e55;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S7_Frame frame_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex5, tex6, tex7, tex8, tex13, tex16, tex17);
    S9_SunPlace _e27 = sun_place(frame_1, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, frame_1.sun.xyz) > 0.0)) {
        float _e42 = sun_light(frame_1, tex0, _e27, corner_1.position.xy, 0.0, false);
        lit_1 = _e42;
    }
    float _e45 = lit_1;
    Baked _e53 = u3;
    vec4 _e55 = shaded_buf10_(_e23, corner_1, terrain_1, frame_1, tex1, _e45, tex15, tex18, tex19, tex20, _e53, tex21);
    _fs2p_location0 = _e55;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S7_Frame frame_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex5, tex6, tex7, tex8, tex9, tex10, tex11, tex12, tex13, tex14, tex16, tex17);
    S9_SunPlace _e27 = sun_place(frame_1, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, frame_1.sun.xyz) > 0.0)) {
        float _e42 = sun_light(frame_1, tex0, _e27, corner_1.position.xy, 0.0, false);
        lit_1 = _e42;
    }
    float _e45 = lit_1;
    Baked _e53 = u3;
    vec4 _e55 = shaded_buf10_(_e23, corner_1, terrain_1, frame_1, tex1, _e45, tex15, tex18, tex19, tex20, _e53, tex21);
    _fs2p_location0 = _e55;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S8_Pages {
    vec4 right;
    vec4 up;
    vec4 sun;
    vec4 range;
    vec4 source;
    vec4 u_layout;
    mat4x4 near_levels;
    mat4x4 far_levels;
};

)"),
NEMI_COMPUTE_GLSL(R"(struct S8_PagedFrame {
    S7_Frame frame;
    mat4x4 probes0_;
    mat4x4 probes1_;
    mat4x4 probes2_;
    mat4x4 probes3_;
    mat4x4 probes4_;
    mat4x4 probes5_;
    vec4 probes6_;
    S8_Pages pages;
};

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140) uniform U1 { S8_PagedFrame u1; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    vec3 place_1 = _p2vs_location0;
    vec3 n_1 = _p2vs_location1;
    vec4 paint_1 = _p2vs_location2;
    vec2 coarse_1 = _p2vs_location3;
    Terrain _e5 = u0;
    S7_Frame _e8 = u1.frame;
    Corner _e11 = corner_of(place_1, n_1, paint_1, coarse_1, _e5, _e8, tex2, tex3);
    gl_Position = _e11.position;
    _vs2fs_location0 = _e11.n;
    _vs2fs_location1 = _e11.place;
    _vs2fs_location2 = _e11.colour;
    _vs2fs_location3 = _e11.change;
    _vs2fs_location4 = _e11.cover;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uniform highp sampler2D tex25;

)"),
NEMI_COMPUTE_GLSL(R"(uniform highp sampler2DArray tex26;

)"),
NEMI_COMPUTE_GLSL(R"(bool is_finite(float x_1) {
    return (abs(x_1) <= 3.4e38);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool are_finite(vec4 v_1) {
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool _e2 = is_finite(v_1.x);
    if (_e2) {
        bool _e6 = is_finite(v_1.y);
        local_1 = _e6;
    } else {
        local_1 = false;
    }
    bool _e8 = local_1;
    if (_e8) {
        bool _e12 = is_finite(v_1.z);
        local_2 = _e12;
    } else {
        local_2 = false;
    }
    bool _e14 = local_2;
    if (_e14) {
        bool _e18 = is_finite(v_1.w);
        local_3 = _e18;
    } else {
        local_3 = false;
    }
    bool _e20 = local_3;
    return _e20;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 as_light(S8_Pages pages_1, vec3 place_1) {
    return vec3(dot(pages_1.right.xyz, place_1), dot(pages_1.up.xyz, place_1), dot(pages_1.sun.xyz, place_1));
}

)"),
NEMI_COMPUTE_GLSL(R"(float largest_texel(float distance_1) {
    if ((distance_1 <= 50.0)) {
        return 0.02;
    }
    if ((distance_1 <= 400.0)) {
        return (0.02 + ((distance_1 - 50.0) * 0.000114285715));
    }
    return (0.06 * (distance_1 / 400.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 level_of(S8_Pages pages_1, int i_1) {
    if ((i_1 < 4)) {
        return pages_1.near_levels[i_1];
    }
    return pages_1.far_levels[(i_1 - 4)];
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_inside(vec2 p_1, float edge_1) {
    return ((((p_1.x >= edge_1) && (p_1.y >= edge_1)) && (p_1.x < (128.0 - edge_1))) && (p_1.y < (128.0 - edge_1)));
}

)"),
NEMI_COMPUTE_GLSL(R"(int choose_level(S8_Pages pages_1, vec2 q_1, float distance_1, float footprint_1) {
    int first_1 = -1;
    int best_1 = -1;
    int i_1 = 0;
    bool _e5 = are_finite(vec4(q_1, distance_1, footprint_1));
    if (((!(_e5) || (distance_1 < 0.0)) || (footprint_1 < 0.0))) {
        return -1;
    }
    float _e14 = largest_texel(distance_1);
    float wanted_1 = min(footprint_1, _e14);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e43 = i_1;
            i_1 = (_e43 + 1);
        }
        loop_init_1 = false;
        int _e23 = i_1;
        if ((_e23 < 8)) {
        } else {
            break;
        }
        {
            int _e25 = i_1;
            vec4 _e26 = level_of(pages_1, _e25);
            bool _e34 = is_inside((floor((q_1 / vec2(_e26.z))) - _e26.xy), 1.0);
            if (_e34) {
                int _e35 = first_1;
                if ((_e35 < 0)) {
                    int _e38 = i_1;
                    first_1 = _e38;
                }
                if ((_e26.w <= wanted_1)) {
                    int _e41 = i_1;
                    best_1 = _e41;
                }
            }
        }
    }
    int _e45 = best_1;
    int _e46 = first_1;
    int _e47 = best_1;
    return ((_e47 < 0) ? _e46 : _e45);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 surface_slope(S8_Pages pages_1, vec3 n_1) {
    float range_1 = (pages_1.range.y - pages_1.range.x);
    float facing_1 = dot(n_1, pages_1.sun.xyz);
    if (((abs(facing_1) < 1e-7) || (range_1 <= 0.0))) {
        return vec2(0.0);
    }
    vec2 slope_1 = ((vec2(dot(n_1, pages_1.right.xyz), dot(n_1, pages_1.up.xyz)) / vec2(facing_1)) / vec2(range_1));
    float steep_1 = length(slope_1);
    bool _e30 = is_finite(steep_1);
    if (!(_e30)) {
        return vec2(0.0);
    }
    return (slope_1 * min(1.0, ((2.0 / range_1) / max(steep_1, 1e-12))));
}

)"),
NEMI_COMPUTE_GLSL(R"(int page_place(S8_Pages pages_1, ivec2 page_1, int level_1, highp sampler2DArray table_1) {
    vec4 _e4 = level_of(pages_1, level_1);
    bool _e10 = is_inside((vec2(vec2(page_1)) - _e4.xy), 0.0);
    if (!(_e10)) {
        return -1;
    }
    vec4 _e21 = texelFetch(table_1, ivec3(ivec2((page_1.x & 127), (page_1.y & 127)), level_1), 0);
    ivec4 entry_1 = ivec4(ivec4(floor(((_e21 * 255.0) + vec4(0.5)))));
    int place_1 = (entry_1.x + (256 * entry_1.y));
    if ((((entry_1.w < 128) || (entry_1.z != 0)) || (place_1 >= int(pages_1.u_layout.z)))) {
        return -1;
    }
    return place_1;
}

)"),
NEMI_COMPUTE_GLSL(R"(float stored(S8_Pages pages_1, ivec2 texel_1, int place_1, highp sampler2D picture_1) {
    int columns_1 = int(pages_1.u_layout.x);
    int rows_1 = int(pages_1.u_layout.y);
    if (((columns_1 < 1) || (rows_1 < 1))) {
        return -1.0;
    }
    int row_1 = (place_1 / columns_1);
    int y_1 = ((pages_1.u_layout.w > 0.5) ? (((row_1 * 128) + 127) - texel_1.y) : ((((rows_1 - 1) - row_1) * 128) + texel_1.y));
    vec4 _e42 = texelFetch(picture_1, ivec2((((place_1 - columns_1 * (place_1 / columns_1)) * 128) + texel_1.x), y_1), 0);
    float z_1 = _e42.x;
    return (((z_1 >= 0.0) && (z_1 <= 1.0)) ? z_1 : -1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(float filtered(S8_Pages pages_1, vec2 q_1, float depth_1, vec2 slope_1, int level_1, highp sampler2D picture_1, highp sampler2DArray table_1) {
    int places_1[4] = int[4](-2, -2, -2, -2);
    int moving_places_1[4] = int[4](-2, -2, -2, -2);
    float sum_1 = 0.0;
    float all_1 = 0.0;
    int i_1 = 0;
    float z_1 = 0.0;
    if ((((pages_1.source.w == 1.0) != false) || (pages_1.source.w != floor(pages_1.source.w)))) {
        return -1.0;
    }
    vec4 _e23 = level_of(pages_1, level_1);
    bool _e31 = is_inside((floor((q_1 / vec2(_e23.z))) - _e23.xy), 1.0);
    if ((!(_e31) || !(((depth_1 >= 0.0) && (depth_1 <= 1.0))))) {
        return -1.0;
    }
    vec2 middle_1 = ((q_1 / vec2(_e23.w)) - vec2(0.5));
    if (!(((abs(middle_1.x) <= 4194300.0) && (abs(middle_1.y) <= 4194300.0)))) {
        return -1.0;
    }
    ivec2 base_1 = ivec2(ivec2(floor(middle_1)));
    ivec2 first_1 = (base_1 - ivec2(1));
    ivec2 page_1 = ivec2(ivec2(floor((vec2(vec2(first_1)) / vec2(128.0)))));
    ivec2 start_1 = (first_1 - (page_1 * 128));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e166 = i_1;
            i_1 = (_e166 + 1);
        }
        loop_init_1 = false;
        int _e93 = i_1;
        if ((_e93 < 16)) {
        } else {
            break;
        }
        {
            int _e95 = i_1;
            int _e98 = i_1;
            ivec2 by_1 = ivec2((_e95 - 4 * (_e95 / 4)), (_e98 / 4));
            vec2 off_1 = (vec2(vec2(((base_1 + by_1) - ivec2(1)))) - middle_1);
            vec2 w_1 = max(vec2(0.0), (vec2(2.0) - abs(off_1)));
            float a_1 = (w_1.x * w_1.y);
            if ((a_1 <= 0.0001)) {
                continue;
            }
            ivec2 at_1 = (start_1 + by_1);
            ivec2 next_1 = (at_1 / ivec2(128));
            int key_1 = (next_1.x + (2 * next_1.y));
            int _e131 = places_1[key_1];
            if ((_e131 == -2)) {
                int _e136 = page_place(pages_1, (page_1 + next_1), level_1, table_1);
                places_1[key_1] = _e136;
                int _e138 = places_1[key_1];
                if ((_e138 < 0)) {
                    return -1.0;
                }
            }
            int _e146 = places_1[key_1];
            float _e147 = stored(pages_1, (at_1 - (next_1 * 128)), _e146, picture_1);
            z_1 = _e147;
            float _e149 = z_1;
            if ((_e149 < 0.0)) {
                return -1.0;
            }
            float _e154 = sum_1;
            float _e159 = z_1;
            sum_1 = (_e154 + (step((depth_1 + dot(slope_1, (off_1 * _e23.w))), _e159) * a_1));
            float _e163 = all_1;
            all_1 = (_e163 + a_1);
        }
    }
    float _e168 = sum_1;
    float _e169 = all_1;
    float _e173 = all_1;
    return ((_e173 > 0.0) ? (_e168 / max(_e169, 0.0001)) : -1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(float visible(S8_Pages pages_1, vec3 place_1, vec3 n_1, float distance_1, float footprint_1, highp sampler2D picture_1, highp sampler2DArray table_1) {
    bool local_1 = false;
    bool local_2 = false;
    int i_1 = 0;
    float long_1 = length(n_1);
    float range_1 = (pages_1.range.y - pages_1.range.x);
    if (!((pages_1.range.w < 0.5))) {
        bool _e23 = are_finite(vec4(place_1, footprint_1));
        local_1 = !(_e23);
    } else {
        local_1 = true;
    }
    bool _e26 = local_1;
    if (!(_e26)) {
        bool _e30 = is_finite(long_1);
        local_2 = !(_e30);
    } else {
        local_2 = true;
    }
    bool _e33 = local_2;
    if ((_e33 || !(((long_1 > 1e-7) && (range_1 > 0.0))))) {
        return -1.0;
    }
    vec3 normal_1 = (n_1 / vec3(long_1));
    vec3 _e44 = as_light(pages_1, place_1);
    if (((_e44.z < pages_1.range.x) || (_e44.z > pages_1.range.y))) {
        return -1.0;
    }
    int _e56 = choose_level(pages_1, _e44.xy, distance_1, footprint_1);
    if ((_e56 < 0)) {
        return -1.0;
    }
    vec2 _e60 = surface_slope(pages_1, normal_1);
    float back_1 = (1.0 - clamp(dot(normal_1, pages_1.sun.xyz), 0.0, 1.0));
    int i_end_1 = min((_e56 + 3), 8);
    i_1 = _e56;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e103 = i_1;
            i_1 = (_e103 + 1);
        }
        loop_init_1 = false;
        int _e74 = i_1;
        if ((_e74 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e76 = i_1;
            vec4 _e77 = level_of(pages_1, _e76);
            float texel_1 = _e77.w;
            vec3 _e87 = as_light(pages_1, (place_1 + (normal_1 * ((texel_1 * pages_1.range.z) * (0.35 + back_1)))));
            int _e98 = i_1;
            float _e99 = filtered(pages_1, _e87.xy, (((pages_1.range.y - _e87.z) / range_1) - ((0.25 * texel_1) / range_1)), _e60, _e98, picture_1, table_1);
            if ((_e99 >= 0.0)) {
                return _e99;
            }
        }
    }
    return -1.0;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 from_screen(S8_Pages pages_1, mat4x4 from_clip_1, vec2 uv_1, float depth_1) {
    return (from_clip_1 * vec4(((uv_1 * 2.0) - vec2(1.0)), ((pages_1.source.z > 0.5) ? depth_1 : ((2.0 * depth_1) - 1.0)), 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(float pixel_size(S8_Pages pages_1, S7_Frame frame_1, vec3 place_1) {
    bool local_1 = false;
    bool local_2 = false;
    if (((pages_1.source.x < 1.0) || (pages_1.source.y < 1.0))) {
        return -1.0;
    }
    vec4 clip_1 = (frame_1.view_projection * vec4(place_1, 1.0));
    bool _e17 = are_finite(clip_1);
    if ((!(_e17) || (clip_1.w <= 1e-8))) {
        return -1.0;
    }
    vec3 p_1 = (clip_1.xyz / vec3(clip_1.w));
    vec2 uv_1 = ((p_1.xy * 0.5) + vec2(0.5));
    float depth_1 = ((pages_1.source.z > 0.5) ? p_1.z : ((p_1.z * 0.5) + 0.5));
    if (!(((depth_1 >= 0.0) && (depth_1 < 1.0)))) {
        return -1.0;
    }
    vec4 _e53 = from_screen(pages_1, frame_1.from_clip, uv_1, depth_1);
    vec4 _e62 = from_screen(pages_1, frame_1.from_clip, (uv_1 + vec2((1.0 / pages_1.source.x), 0.0)), depth_1);
    vec4 _e71 = from_screen(pages_1, frame_1.from_clip, (uv_1 + vec2(0.0, (1.0 / pages_1.source.y))), depth_1);
    bool _e72 = are_finite(_e53);
    if (!(!(_e72))) {
        bool _e77 = are_finite(_e62);
        local_1 = !(_e77);
    } else {
        local_1 = true;
    }
    bool _e80 = local_1;
    if (!(_e80)) {
        bool _e84 = are_finite(_e71);
        local_2 = !(_e84);
    } else {
        local_2 = true;
    }
    bool _e87 = local_2;
    if ((_e87 || (min(min(_e53.w, _e62.w), _e71.w) <= 1e-8))) {
        return -1.0;
    }
    vec3 _e101 = as_light(pages_1, (_e53.xyz / vec3(_e53.w)));
    vec2 q_1 = _e101.xy;
    vec3 _e107 = as_light(pages_1, (_e62.xyz / vec3(_e62.w)));
    vec3 _e115 = as_light(pages_1, (_e71.xyz / vec3(_e71.w)));
    return max(length((_e107.xy - q_1)), length((_e115.xy - q_1)));
}

)"),
NEMI_COMPUTE_GLSL(R"(float page_light(S8_Pages pages_1, S7_Frame frame_1, vec3 place_1, vec3 n_1, float other_1, highp sampler2D picture_1, highp sampler2DArray table_1) {
    if (((frame_1.quality.y < 0.5) || (pages_1.range.w < 0.5))) {
        return other_1;
    }
    float _e22 = pixel_size(pages_1, frame_1, place_1);
    float _e23 = visible(pages_1, place_1, n_1, length((place_1 - frame_1.eye.xyz)), _e22, picture_1, table_1);
    return ((_e23 >= 0.0) ? _e23 : other_1);
}

)"),
NEMI_COMPUTE_GLSL(R"(S4_Near near_lamp_buf0_res(int i_1, vec3 place_1) {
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
    return S4_Near(way_1, _e53, sqrt(square_1));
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
S4_Lit grid_light_buf4_res(vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    {
        return S4_Lit(vec3(0.0), vec3(0.0), 1.0);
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
        S4_Lit _e9 = grid_light_buf4_res(place_1, n_1, eye_1, 0.5, 1.0);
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
            float wave_1 = ((sin(((place_1.x * 3.1) + (clouds_var_1.x * 9.0))) * sin(((place_1.z * 2.7) - (clouds_var_1.y * 7.0)))) + (0.6 * sin((((place_1.x + place_1.z) * 4.7) - (clouds_var_1.x * 13.0)))));
            vec3 _e89 = c_1;
            c_1 = (_e89 + (m_1 * (shine_1 * (0.25 + ((0.35 * wave_1) * wave_1)))));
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
            S4_Near _e110 = near_lamp_buf0_res(_e109, place_1);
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
S4_GridLamp grid_lamp_buf2_res(highp sampler2D light_map_1, int width_1, int at_1, vec3 place_1, vec3 n_1, bool inside_1, int taps_1) {
    S4_GridLamp lamp_1 = S4_GridLamp(vec3(0.0), vec3(0.0), 0.0, 0.0);
    float emits_1 = 1.0;
    lamp_1 = S4_GridLamp(vec3(0.0), n_1, 0.0, 1.0);
    vec4 _e13 = number(light_map_1, width_1, at_1);
    vec3 delta_1 = (_e13.xyz - place_1);
    float square_1 = dot(delta_1, delta_1);
    if ((square_1 >= (_e13.w * _e13.w))) {
        S4_GridLamp _e21 = lamp_1;
        return _e21;
    }
    vec3 way_1 = (delta_1 * (1.0 / sqrt(max(square_1, 1e-6))));
    float facing_1 = dot(n_1, way_1);
    if ((!(inside_1) && (facing_1 <= 0.0))) {
        S4_GridLamp _e33 = lamp_1;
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
        S4_GridLamp _e67 = lamp_1;
        return _e67;
    }
    float _e79 = cube_shadow(light_map_1, width_1, int(_e42.w), -(delta_1), ((facing_1 < 0.0) ? -(n_1) : n_1), (inside_1 ? max(abs(facing_1), 0.05) : facing_1), taps_1);
    vec4 _e84 = u2[23];
    float _e93 = emits_1;
    lamp_1.light = ((((_e42.xyz * _e84.xyz) * ((fade_1 * fade_1) / (1.0 + square_1))) * _e79) * _e93);
    lamp_1.way = way_1;
    lamp_1.facing = facing_1;
    S4_GridLamp _e97 = lamp_1;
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
NEMI_COMPUTE_GLSL(R"(S4_Lit grid_light_buf4_res(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    S4_Lit lit_1 = S4_Lit(vec3(0.0), vec3(0.0), 0.0);
    int i_1 = 0;
    vec4 _e7 = bounced_buf3_res(light_map_1, place_1, n_1);
    lit_1 = S4_Lit((_e7.xyz * bounce_1), vec3(0.0), _e7.w);
    vec4 _e17 = u2[21];
    float _e23 = u2[21].w;
    vec3 cell_1 = floor(((place_1 - _e17.xyz) * _e23));
    vec4 _e28 = u2[22];
    bool _e30 = inside_grid(cell_1, _e28.xyz);
    if (!(_e30)) {
        S4_Lit _e32 = lit_1;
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
            S4_GridLamp _e66 = grid_lamp_buf2_res(light_map_1, width_1, (int(_e43.x) + (_e60 * 2)), place_1, n_1, false, 6);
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
    S4_Lit _e108 = lit_1;
    return _e108;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool has_grid_buf5_res() {
    float _e4 = u2[22].x;
    return (_e4 > 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 simple_light_buf6_res(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float shine_1) {
    vec3 c_1 = vec3(0.0);
    int i_1 = 0;
    bool _e6 = has_grid_buf5_res();
    if (_e6) {
        S4_Lit _e9 = grid_light_buf4_res(light_map_1, place_1, n_1, eye_1, 0.5, 1.0);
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
            float wave_1 = ((sin(((place_1.x * 3.1) + (clouds_var_1.x * 9.0))) * sin(((place_1.z * 2.7) - (clouds_var_1.y * 7.0)))) + (0.6 * sin((((place_1.x + place_1.z) * 4.7) - (clouds_var_1.x * 13.0)))));
            vec3 _e89 = c_1;
            c_1 = (_e89 + (m_1 * (shine_1 * (0.25 + ((0.35 * wave_1) * wave_1)))));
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
            S4_Near _e110 = near_lamp_buf0_res(_e109, place_1);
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
NEMI_COMPUTE_GLSL(R"(vec4 shaded_buf8_res(Ground g_1, Corner corner_1, Terrain terrain_1, S7_Frame frame_1, highp sampler2D light_map_1, float shadow_1, highp sampler2D seen_1, highp sampler2D heights_1, highp sampler2D page_1, highp sampler2D shade_1, Baked baked_1) {
    float lit_1 = 0.0;
    vec3 around_1 = vec3(0.0);
    vec3 c_1 = vec3(0.0);
    vec3 place_1 = corner_1.place;
    vec3 base_1 = (g_1.colour * g_1.colour);
    vec3 way_1 = normalize(frame_1.sun.xyz);
    vec3 to_eye_1 = (frame_1.eye.xyz - place_1);
    vec3 eye_1 = normalize(to_eye_1);
    float facing_1 = max(dot(g_1.n, way_1), 0.0);
    lit_1 = shadow_1;
    if (((facing_1 > 0.0))) {
        float _e35 = lit_1;
        float _e36 = hill_shadow(frame_1, heights_1, place_1);
        lit_1 = min(_e35, _e36);
    }
    float _e38 = lit_1;
    float _e39 = cloud_shade_buf7_res(place_1);
    lit_1 = (_e38 * _e39);
    vec3 _e43 = decode(frame_1.sun_colour.xyz);
    vec3 sun_1 = (_e43 * frame_1.sun.w);
    vec3 _e49 = decode(frame_1.ground.xyz);
    vec3 _e52 = decode(frame_1.sky.xyz);
    around_1 = mix(_e49, _e52, ((g_1.n.y * 0.5) + 0.5));
    if (((baked_1.mode.x >= 0.5))) {
        float _e68 = lit_1;
        vec4 _e69 = baked_light(baked_1, page_1, shade_1, place_1, (sun_1 * facing_1), _e68);
        around_1 = _e69.xyz;
        lit_1 = _e69.w;
    }
    if ((terrain_1.material.x > 0.5)) {
        vec3 _e80 = around_1;
        float _e81 = lit_1;
        vec3 _e84 = material_light(base_1, g_1.n, way_1, eye_1, sun_1, _e80, _e81, g_1.rough, g_1.open);
        vec3 _e89 = simple_light_buf6_res(light_map_1, place_1, g_1.n, eye_1, 0.0);
        c_1 = (_e84 + ((base_1 * 0.96) * _e89));
    } else {
        float shine_1 = (pow(max(dot(g_1.n, normalize((way_1 + eye_1))), 0.0), 40.0) * g_1.shine);
        float rim_1 = (pow((1.0 - max(dot(g_1.n, eye_1), 0.0)), 3.0) * 0.25);
        vec3 _e112 = around_1;
        float _e117 = lit_1;
        vec3 _e123 = simple_light_buf6_res(light_map_1, place_1, g_1.n, eye_1, terrain_1.mode.x);
        float _e127 = lit_1;
        c_1 = ((base_1 * (((_e112 * (1.0 + rim_1)) + ((sun_1 * facing_1) * _e117)) + _e123)) + ((sun_1 * shine_1) * _e127));
    }
    vec3 colour_1 = c_1;
    vec3 _e134 = decode(frame_1.fog.xyz);
    float density_1 = frame_1.fog.w;
    float distance_1 = length(to_eye_1);
    c_1 = mix(colour_1, _e134, (1.0 - exp((-(distance_1) * density_1))));
    vec3 _e144 = c_1;
    vec3 _e149 = tone(_e144, (frame_1.sky.w > 0.5));
    vec3 _e150 = encode(_e149);
    if ((terrain_1.mode.w <= 0.5)) {
        return vec4(_e150, 1.0);
    }
    vec3 _e160 = under_fog(terrain_1, place_1.xz, corner_1.position.xy, _e150, seen_1);
    return vec4(_e160, 1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S8_PagedFrame whole_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1);
    S9_SunPlace _e28 = sun_place(whole_1.frame, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, whole_1.frame.sun.xyz) > 0.0)) {
        float _e45 = sun_light(whole_1.frame, tex0, _e28, corner_1.position.xy, 0.0, false);
        lit_1 = _e45;
        float _e50 = lit_1;
        float _e55 = page_light(whole_1.pages, whole_1.frame, corner_1.place, _e23.n, _e50, tex25, tex26);
        lit_1 = _e55;
    }
    float _e59 = lit_1;
    Baked _e67 = u3;
    vec4 _e69 = shaded_buf8_res(_e23, corner_1, terrain_1, whole_1.frame, tex1, _e59, tex15, tex18, tex19, tex20, _e67);
    _fs2p_location0 = _e69;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S8_PagedFrame whole_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex4, tex5, tex6, tex7, tex8, tex13);
    S9_SunPlace _e28 = sun_place(whole_1.frame, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, whole_1.frame.sun.xyz) > 0.0)) {
        float _e45 = sun_light(whole_1.frame, tex0, _e28, corner_1.position.xy, 0.0, false);
        lit_1 = _e45;
        float _e50 = lit_1;
        float _e55 = page_light(whole_1.pages, whole_1.frame, corner_1.place, _e23.n, _e50, tex25, tex26);
        lit_1 = _e55;
    }
    float _e59 = lit_1;
    Baked _e67 = u3;
    vec4 _e69 = shaded_buf8_res(_e23, corner_1, terrain_1, whole_1.frame, tex1, _e59, tex15, tex18, tex19, tex20, _e67);
    _fs2p_location0 = _e69;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S8_PagedFrame whole_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex4, tex5, tex6, tex7, tex8, tex9, tex10, tex11, tex12, tex13, tex14);
    S9_SunPlace _e28 = sun_place(whole_1.frame, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, whole_1.frame.sun.xyz) > 0.0)) {
        float _e45 = sun_light(whole_1.frame, tex0, _e28, corner_1.position.xy, 0.0, false);
        lit_1 = _e45;
        float _e50 = lit_1;
        float _e55 = page_light(whole_1.pages, whole_1.frame, corner_1.place, _e23.n, _e50, tex25, tex26);
        lit_1 = _e55;
    }
    float _e59 = lit_1;
    Baked _e67 = u3;
    vec4 _e69 = shaded_buf8_res(_e23, corner_1, terrain_1, whole_1.frame, tex1, _e59, tex15, tex18, tex19, tex20, _e67);
    _fs2p_location0 = _e69;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S8_PagedFrame whole_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex13, tex16);
    S9_SunPlace _e28 = sun_place(whole_1.frame, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, whole_1.frame.sun.xyz) > 0.0)) {
        float _e45 = sun_light(whole_1.frame, tex0, _e28, corner_1.position.xy, 0.0, false);
        lit_1 = _e45;
        float _e50 = lit_1;
        float _e55 = page_light(whole_1.pages, whole_1.frame, corner_1.place, _e23.n, _e50, tex25, tex26);
        lit_1 = _e55;
    }
    float _e59 = lit_1;
    Baked _e67 = u3;
    vec4 _e69 = shaded_buf8_res(_e23, corner_1, terrain_1, whole_1.frame, tex1, _e59, tex15, tex18, tex19, tex20, _e67);
    _fs2p_location0 = _e69;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S8_PagedFrame whole_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex5, tex6, tex7, tex8, tex13, tex16, tex17);
    S9_SunPlace _e28 = sun_place(whole_1.frame, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, whole_1.frame.sun.xyz) > 0.0)) {
        float _e45 = sun_light(whole_1.frame, tex0, _e28, corner_1.position.xy, 0.0, false);
        lit_1 = _e45;
        float _e50 = lit_1;
        float _e55 = page_light(whole_1.pages, whole_1.frame, corner_1.place, _e23.n, _e50, tex25, tex26);
        lit_1 = _e55;
    }
    float _e59 = lit_1;
    Baked _e67 = u3;
    vec4 _e69 = shaded_buf8_res(_e23, corner_1, terrain_1, whole_1.frame, tex1, _e59, tex15, tex18, tex19, tex20, _e67);
    _fs2p_location0 = _e69;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S8_PagedFrame whole_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex5, tex6, tex7, tex8, tex9, tex10, tex11, tex12, tex13, tex14, tex16, tex17);
    S9_SunPlace _e28 = sun_place(whole_1.frame, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, whole_1.frame.sun.xyz) > 0.0)) {
        float _e45 = sun_light(whole_1.frame, tex0, _e28, corner_1.position.xy, 0.0, false);
        lit_1 = _e45;
        float _e50 = lit_1;
        float _e55 = page_light(whole_1.pages, whole_1.frame, corner_1.place, _e23.n, _e50, tex25, tex26);
        lit_1 = _e55;
    }
    float _e59 = lit_1;
    Baked _e67 = u3;
    vec4 _e69 = shaded_buf8_res(_e23, corner_1, terrain_1, whole_1.frame, tex1, _e59, tex15, tex18, tex19, tex20, _e67);
    _fs2p_location0 = _e69;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uniform highp sampler2D tex27;

)"),
NEMI_COMPUTE_GLSL(R"(uniform highp sampler2DArray tex28;

)"),
NEMI_COMPUTE_GLSL(R"(float filtered(S8_Pages pages_1, vec2 q_1, float depth_1, vec2 slope_1, int level_1, highp sampler2D picture_1, highp sampler2DArray table_1, highp sampler2D moving_1, highp sampler2DArray moving_table_1) {
    int places_1[4] = int[4](-2, -2, -2, -2);
    int moving_places_1[4] = int[4](-2, -2, -2, -2);
    float sum_1 = 0.0;
    float all_1 = 0.0;
    int i_1 = 0;
    float z_1 = 0.0;
    if ((((pages_1.source.w == 1.0) != true) || (pages_1.source.w != floor(pages_1.source.w)))) {
        return -1.0;
    }
    vec4 _e23 = level_of(pages_1, level_1);
    bool _e31 = is_inside((floor((q_1 / vec2(_e23.z))) - _e23.xy), 1.0);
    if ((!(_e31) || !(((depth_1 >= 0.0) && (depth_1 <= 1.0))))) {
        return -1.0;
    }
    vec2 middle_1 = ((q_1 / vec2(_e23.w)) - vec2(0.5));
    if (!(((abs(middle_1.x) <= 4194300.0) && (abs(middle_1.y) <= 4194300.0)))) {
        return -1.0;
    }
    ivec2 base_1 = ivec2(ivec2(floor(middle_1)));
    ivec2 first_1 = (base_1 - ivec2(1));
    ivec2 page_1 = ivec2(ivec2(floor((vec2(vec2(first_1)) / vec2(128.0)))));
    ivec2 start_1 = (first_1 - (page_1 * 128));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e189 = i_1;
            i_1 = (_e189 + 1);
        }
        loop_init_1 = false;
        int _e94 = i_1;
        if ((_e94 < 16)) {
        } else {
            break;
        }
        {
            int _e96 = i_1;
            int _e99 = i_1;
            ivec2 by_1 = ivec2((_e96 - 4 * (_e96 / 4)), (_e99 / 4));
            vec2 off_1 = (vec2(vec2(((base_1 + by_1) - ivec2(1)))) - middle_1);
            vec2 w_1 = max(vec2(0.0), (vec2(2.0) - abs(off_1)));
            float a_1 = (w_1.x * w_1.y);
            if ((a_1 <= 0.0001)) {
                continue;
            }
            ivec2 at_1 = (start_1 + by_1);
            ivec2 next_1 = (at_1 / ivec2(128));
            int key_1 = (next_1.x + (2 * next_1.y));
            int _e132 = places_1[key_1];
            if ((_e132 == -2)) {
                int _e137 = page_place(pages_1, (page_1 + next_1), level_1, table_1);
                places_1[key_1] = _e137;
                int _e139 = places_1[key_1];
                if ((_e139 < 0)) {
                    return -1.0;
                }
            }
            int _e147 = places_1[key_1];
            float _e148 = stored(pages_1, (at_1 - (next_1 * 128)), _e147, picture_1);
            z_1 = _e148;
            float _e150 = z_1;
            if ((_e150 < 0.0)) {
                return -1.0;
            }
            {
                int _e155 = moving_places_1[key_1];
                if ((_e155 == -2)) {
                    int _e160 = page_place(pages_1, (page_1 + next_1), level_1, moving_table_1);
                    moving_places_1[key_1] = _e160;
                    int _e162 = moving_places_1[key_1];
                    if ((_e162 < 0)) {
                        return -1.0;
                    }
                }
                int _e170 = moving_places_1[key_1];
                float _e171 = stored(pages_1, (at_1 - (next_1 * 128)), _e170, moving_1);
                if ((_e171 < 0.0)) {
                    return -1.0;
                }
                float _e175 = z_1;
                z_1 = min(_e175, _e171);
            }
            float _e177 = sum_1;
            float _e182 = z_1;
            sum_1 = (_e177 + (step((depth_1 + dot(slope_1, (off_1 * _e23.w))), _e182) * a_1));
            float _e186 = all_1;
            all_1 = (_e186 + a_1);
        }
    }
    float _e191 = sum_1;
    float _e192 = all_1;
    float _e196 = all_1;
    return ((_e196 > 0.0) ? (_e191 / max(_e192, 0.0001)) : -1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(float visible(S8_Pages pages_1, vec3 place_1, vec3 n_1, float distance_1, float footprint_1, highp sampler2D picture_1, highp sampler2DArray table_1, highp sampler2D moving_1, highp sampler2DArray moving_table_1) {
    bool local_1 = false;
    bool local_2 = false;
    int i_1 = 0;
    float long_1 = length(n_1);
    float range_1 = (pages_1.range.y - pages_1.range.x);
    if (!((pages_1.range.w < 0.5))) {
        bool _e23 = are_finite(vec4(place_1, footprint_1));
        local_1 = !(_e23);
    } else {
        local_1 = true;
    }
    bool _e26 = local_1;
    if (!(_e26)) {
        bool _e30 = is_finite(long_1);
        local_2 = !(_e30);
    } else {
        local_2 = true;
    }
    bool _e33 = local_2;
    if ((_e33 || !(((long_1 > 1e-7) && (range_1 > 0.0))))) {
        return -1.0;
    }
    vec3 normal_1 = (n_1 / vec3(long_1));
    vec3 _e44 = as_light(pages_1, place_1);
    if (((_e44.z < pages_1.range.x) || (_e44.z > pages_1.range.y))) {
        return -1.0;
    }
    int _e56 = choose_level(pages_1, _e44.xy, distance_1, footprint_1);
    if ((_e56 < 0)) {
        return -1.0;
    }
    vec2 _e60 = surface_slope(pages_1, normal_1);
    float back_1 = (1.0 - clamp(dot(normal_1, pages_1.sun.xyz), 0.0, 1.0));
    int i_end_1 = min((_e56 + 3), 8);
    i_1 = _e56;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e103 = i_1;
            i_1 = (_e103 + 1);
        }
        loop_init_1 = false;
        int _e74 = i_1;
        if ((_e74 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e76 = i_1;
            vec4 _e77 = level_of(pages_1, _e76);
            float texel_1 = _e77.w;
            vec3 _e87 = as_light(pages_1, (place_1 + (normal_1 * ((texel_1 * pages_1.range.z) * (0.35 + back_1)))));
            int _e98 = i_1;
            float _e99 = filtered(pages_1, _e87.xy, (((pages_1.range.y - _e87.z) / range_1) - ((0.25 * texel_1) / range_1)), _e60, _e98, picture_1, table_1, moving_1, moving_table_1);
            if ((_e99 >= 0.0)) {
                return _e99;
            }
        }
    }
    return -1.0;
}

)"),
NEMI_COMPUTE_GLSL(R"(float page_light(S8_Pages pages_1, S7_Frame frame_1, vec3 place_1, vec3 n_1, float other_1, highp sampler2D picture_1, highp sampler2DArray table_1, highp sampler2D moving_1, highp sampler2DArray moving_table_1) {
    if (((frame_1.quality.y < 0.5) || (pages_1.range.w < 0.5))) {
        return other_1;
    }
    float _e22 = pixel_size(pages_1, frame_1, place_1);
    float _e23 = visible(pages_1, place_1, n_1, length((place_1 - frame_1.eye.xyz)), _e22, picture_1, table_1, moving_1, moving_table_1);
    return ((_e23 >= 0.0) ? _e23 : other_1);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S8_PagedFrame whole_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1);
    S9_SunPlace _e28 = sun_place(whole_1.frame, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, whole_1.frame.sun.xyz) > 0.0)) {
        float _e45 = sun_light(whole_1.frame, tex0, _e28, corner_1.position.xy, 0.0, false);
        lit_1 = _e45;
        float _e50 = lit_1;
        float _e55 = page_light(whole_1.pages, whole_1.frame, corner_1.place, _e23.n, _e50, tex25, tex26, tex27, tex28);
        lit_1 = _e55;
    }
    float _e59 = lit_1;
    Baked _e67 = u3;
    vec4 _e69 = shaded_buf8_res(_e23, corner_1, terrain_1, whole_1.frame, tex1, _e59, tex15, tex18, tex19, tex20, _e67);
    _fs2p_location0 = _e69;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S8_PagedFrame whole_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex4, tex5, tex6, tex7, tex8, tex13);
    S9_SunPlace _e28 = sun_place(whole_1.frame, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, whole_1.frame.sun.xyz) > 0.0)) {
        float _e45 = sun_light(whole_1.frame, tex0, _e28, corner_1.position.xy, 0.0, false);
        lit_1 = _e45;
        float _e50 = lit_1;
        float _e55 = page_light(whole_1.pages, whole_1.frame, corner_1.place, _e23.n, _e50, tex25, tex26, tex27, tex28);
        lit_1 = _e55;
    }
    float _e59 = lit_1;
    Baked _e67 = u3;
    vec4 _e69 = shaded_buf8_res(_e23, corner_1, terrain_1, whole_1.frame, tex1, _e59, tex15, tex18, tex19, tex20, _e67);
    _fs2p_location0 = _e69;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S8_PagedFrame whole_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex4, tex5, tex6, tex7, tex8, tex9, tex10, tex11, tex12, tex13, tex14);
    S9_SunPlace _e28 = sun_place(whole_1.frame, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, whole_1.frame.sun.xyz) > 0.0)) {
        float _e45 = sun_light(whole_1.frame, tex0, _e28, corner_1.position.xy, 0.0, false);
        lit_1 = _e45;
        float _e50 = lit_1;
        float _e55 = page_light(whole_1.pages, whole_1.frame, corner_1.place, _e23.n, _e50, tex25, tex26, tex27, tex28);
        lit_1 = _e55;
    }
    float _e59 = lit_1;
    Baked _e67 = u3;
    vec4 _e69 = shaded_buf8_res(_e23, corner_1, terrain_1, whole_1.frame, tex1, _e59, tex15, tex18, tex19, tex20, _e67);
    _fs2p_location0 = _e69;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S8_PagedFrame whole_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex13, tex16);
    S9_SunPlace _e28 = sun_place(whole_1.frame, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, whole_1.frame.sun.xyz) > 0.0)) {
        float _e45 = sun_light(whole_1.frame, tex0, _e28, corner_1.position.xy, 0.0, false);
        lit_1 = _e45;
        float _e50 = lit_1;
        float _e55 = page_light(whole_1.pages, whole_1.frame, corner_1.place, _e23.n, _e50, tex25, tex26, tex27, tex28);
        lit_1 = _e55;
    }
    float _e59 = lit_1;
    Baked _e67 = u3;
    vec4 _e69 = shaded_buf8_res(_e23, corner_1, terrain_1, whole_1.frame, tex1, _e59, tex15, tex18, tex19, tex20, _e67);
    _fs2p_location0 = _e69;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S8_PagedFrame whole_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex5, tex6, tex7, tex8, tex13, tex16, tex17);
    S9_SunPlace _e28 = sun_place(whole_1.frame, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, whole_1.frame.sun.xyz) > 0.0)) {
        float _e45 = sun_light(whole_1.frame, tex0, _e28, corner_1.position.xy, 0.0, false);
        lit_1 = _e45;
        float _e50 = lit_1;
        float _e55 = page_light(whole_1.pages, whole_1.frame, corner_1.place, _e23.n, _e50, tex25, tex26, tex27, tex28);
        lit_1 = _e55;
    }
    float _e59 = lit_1;
    Baked _e67 = u3;
    vec4 _e69 = shaded_buf8_res(_e23, corner_1, terrain_1, whole_1.frame, tex1, _e59, tex15, tex18, tex19, tex20, _e67);
    _fs2p_location0 = _e69;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    float lit_1 = 1.0;
    Terrain terrain_1 = u0;
    S8_PagedFrame whole_1 = u1;
    Ground _e23 = ground(corner_1, terrain_1, tex5, tex6, tex7, tex8, tex9, tex10, tex11, tex12, tex13, tex14, tex16, tex17);
    S9_SunPlace _e28 = sun_place(whole_1.frame, corner_1.place, _e23.n, false);
    if ((dot(_e23.n, whole_1.frame.sun.xyz) > 0.0)) {
        float _e45 = sun_light(whole_1.frame, tex0, _e28, corner_1.position.xy, 0.0, false);
        lit_1 = _e45;
        float _e50 = lit_1;
        float _e55 = page_light(whole_1.pages, whole_1.frame, corner_1.place, _e23.n, _e50, tex25, tex26, tex27, tex28);
        lit_1 = _e55;
    }
    float _e59 = lit_1;
    Baked _e67 = u3;
    vec4 _e69 = shaded_buf8_res(_e23, corner_1, terrain_1, whole_1.frame, tex1, _e59, tex15, tex18, tex19, tex20, _e67);
    _fs2p_location0 = _e69;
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
NEMI_MSL_SOURCE(R"(struct Terrain {
    float4 map;
    float4 mode;
    float4 metres;
    float4 cliff;
    float4 fog;
    float4x4 tints;
    float4 cliff_tint;
    float4 fog_colour;
    float4 grid;
    float4 detail;
    float4 rock;
    float4 blend;
    float4 material;
    float4 cover;
    float4 snow;
    float4 ice;
    float4 cover_level;
    float4 cover_band;
    S2_Look look;
};

)"),
NEMI_MSL_SOURCE(R"(struct S7_Frame {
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
    float3 colour [[user(locn2)]];
    float3 change [[user(locn3)]];
    float3 cover [[user(locn4)]];
};

)"),
NEMI_MSL_SOURCE(R"(struct S8_Pages {
    float4 right;
    float4 up;
    float4 sun;
    float4 range;
    float4 source;
    float4 layout;
    float4x4 near_levels;
    float4x4 far_levels;
};

)"),
NEMI_MSL_SOURCE(R"(struct S5_Tiles {
    float2 uv0;
    float2 uv1;
    float2 uv2;
    int3 turn;
    float3 weight;
    float gain;
};

)"),
NEMI_MSL_SOURCE(R"(struct S5_Site {
    float2 uv;
    int turn;
};

)"),
NEMI_MSL_SOURCE(R"(struct Ground {
    float3 colour;
    float3 n;
    float rough;
    float open;
    float shine;
};

)"),
NEMI_MSL_SOURCE(R"(struct S9_SunPlace {
    float2 uv;
    float depth;
    bool outside;
    float2 slope;
    float footprint;
};

)"),
NEMI_MSL_SOURCE(R"(struct Baked {
    float4 place;
    float4 mode;
    float4 shade;
};

)"),
NEMI_MSL_SOURCE(R"(struct S4_Shadow {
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
NEMI_MSL_SOURCE(R"(struct S4_GridLamp {
    float3 light;
    float3 way;
    float facing;
    float shines;
};

)"),
NEMI_MSL_SOURCE(R"(struct S4_Lit {
    float3 diffuse;
    float3 shine;
    float open;
};

)"),
NEMI_MSL_SOURCE(R"(struct S4_Near {
    float3 way;
    float fade;
    float distance_;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 cell_change(int2 cell, texture2d<float> cells, texture2d<float> changes) {
    float4 now = changes.read(uint2(cell));
    float3 before = cells.read(uint2(cell)).xyz;
    float3 ore = select(select(float3(0.8f, 0.36f, 0.76f), float3(0.3f, 0.78f, 0.86f), now.y < 0.75f), float3(0.86f, 0.62f, 0.2f), now.y < 0.25f);
    float3 with_ore = mix(before, ore, max(now.x, 0.0f));
    return select(with_ore, with_ore * 0.45f + float3(0.36f, 0.16f, 0.34f) * 0.55f, now.z > 0.5f) - before;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 cell_cover(Terrain terrain, int value) {
    int amount = value % 128;
    float least = float(amount - 1) / 126.0f;
    if (value >= 128) {
        float ice = float(amount) / 127.0f;
        if (terrain.cover_level.w > 0.0f) {
            ice = select(smoothstep(terrain.cover_band.z, terrain.cover_band.w, terrain.cover_level.y - least * terrain.cover_level.w), 0.0f, amount == 0);
        }
        return float3(0.0f, ice, -1.0f);
    }
    if (terrain.cover_level.z <= 0.0f) {
        return float3(float(amount) / 127.0f, 0.0f, -1.0f);
    }
    if (amount == 0) {
        return float3(0.0f, 0.0f, -1.0f);
    }
    float over = terrain.cover_level.x - least * terrain.cover_level.z;
    return float3(smoothstep(terrain.cover_band.x, terrain.cover_band.y, over), 0.0f, over);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Corner corner_of(float3 place, float3 n, float4 paint, float2 coarse, Terrain terrain, S7_Frame frame, texture2d<float> cells, texture2d<float> changes) {
    float3 p = place;
    float far = clamp((length(frame.eye.xyz - p) - terrain.map.x) / max(terrain.map.y - terrain.map.x, 0.001f), 0.0f, 1.0f);
    p.y = mix(p.y, coarse.x, far);
    int2 last = int2(int2(terrain.map.zw)) - 1;
    float3 change = float3(0.0f);
    int around = int(paint.w * 255.0f + 0.5f);
    if ((around > 0) && (around < 16)) {
        int2 corner = int2(int2(floor(place.xz + 0.5f)));
        float count = 0.0f;
        for (int i = 0, i_end1 = 4; i < i_end1; i++) {
            if (((around >> i) % 2) == 1) {
                change = change + cell_change(clamp(corner + int2(i % 2, i / 2) - 1, int2(0), last), cells, changes);
                count += 1.0f;
            }
        }
        change = change / max(count, 1.0f);
    }
    float3 cover = float3(0.0f, 0.0f, -1.0f);
    float3 normal = n;
    if (terrain.cover.x > 0.5f) {
        float2 at = place.xz - 0.5f;
        int2 first = int2(int2(floor(at)));
        float2 part = at - floor(at);
        cover = float3(0.0f);
        for (int i = 0, i_end2 = 4; i < i_end2; i++) {
            int2 by = int2(i % 2, i / 2);
            float w = select(1.0f - part.x, part.x, by.x == 1) * select(1.0f - part.y, part.y, by.y == 1);
            cover = cover + w * cell_cover(terrain, int(changes.read(uint2(clamp(first + by, int2(0), last))).w * 255.0f + 0.5f));
        }
        p.y = p.y + terrain.cover.y * cover.x;
        float ice = clamp(cover.y, 0.0f, 1.0f);
        if (p.y < terrain.cover.z) {
            p.y = mix(p.y, terrain.cover.z, ice);
        }
        normal = normalize(mix(normal, float3(0.0f, 1.0f, 0.0f), ice));
    }
    return Corner{frame.view_projection * float4(p, 1.0f), normal, p, paint.xyz, change, cover};
}

)"),
NEMI_MSL_SOURCE(R"(struct ground_vertex_in {
    float3 place [[attribute(0)]];
    float3 n [[attribute(1)]];
    float4 paint [[attribute(2)]];
    float2 coarse [[attribute(3)]];
};

)"),
NEMI_MSL_SOURCE(R"(vertex Corner vs_main(ground_vertex_in in_ [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S7_Frame& frame [[buffer(2)]], texture2d<float> cells [[texture(2)]], texture2d<float> changes [[texture(3)]]) {
    float3 place = in_.place;
    float3 n = in_.n;
    float4 paint = in_.paint;
    float2 coarse = in_.coarse;
    return corner_of(place, n, paint, coarse, terrain, frame, cells, changes);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float sum_of(float4 v) {
    return v.x + v.y + v.z + v.w;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_loose(Terrain terrain, int layer) {
    return false && (((int(terrain.material.z + 0.5f) >> layer) % 2) == 1);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 turned(float2 p, int turn) {
    if (turn == 1) {
        return float2(-p.y, p.x);
    }
    if (turn == 2) {
        return -p;
    }
    if (turn == 3) {
        return float2(p.y, -p.x);
    }
    return p;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 spread(S5_Tiles t, float4 mixed, float4 mean) {
    return mean + (mixed - mean) * t.gain;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 colour(texture2d<float> picture, sampler picture_sampler, S5_Tiles t, float2 dx, float2 dy) {
    float4 sum = t.weight.x * picture.sample(picture_sampler, t.uv0, gradient2d(turned(dx, t.turn.x), turned(dy, t.turn.x))) + t.weight.y * picture.sample(picture_sampler, t.uv1, gradient2d(turned(dx, t.turn.y), turned(dy, t.turn.y))) + t.weight.z * picture.sample(picture_sampler, t.uv2, gradient2d(turned(dx, t.turn.z), turned(dy, t.turn.z)));
    return clamp(spread(t, sum, picture.sample(picture_sampler, float2(0.5f), level(32.0f))), float4(0.0f), float4(1.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint hash(int2 site, uint seed) {
    uint v = ((uint(site.x) * 2654435769u) ^ (uint(site.y) * 2246822507u)) ^ (seed * 3266489909u);
    v = v ^ (v >> 16);
    v = v * 2146121005u;
    v = v ^ (v >> 15);
    v = v * 2221713035u;
    return v ^ (v >> 16);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Site site_uv(int2 origin, int2 site, float2 uv, uint seed) {
    uint h = hash(origin + site, seed);
    int turn = int(h >> 30);
    float2 middle = float2((float(site.x) + 0.5f * float(site.y)) / 1.75f, 0.5f * float(site.y));
    return S5_Site{turned(uv - middle, turn) + float2(float(h & 32767u), float((h >> 15) & 32767u)) / 32768.0f, turn};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Tiles tiles(int2 origin, float2 uv, float footprint, uint seed) {
    float2 grid = float2(1.75f * uv.x - uv.y, 2.0f * uv.y);
    float2 cell = floor(grid);
    float2 part = grid - cell;
    bool upper = part.x + part.y > 1.0f;
    int2 corner = int2(int2(cell)) + select(0, 1, upper);
    int one = select(1, -1, upper);
    float2 f = select(part, 1.0f - part, upper);
    float3 near = max(float3(1.0f - f.x - f.y, f.x, f.y), float3(0.0f));
    float3 square = near * near;
    float3 weight = square / max(square.x + square.y + square.z, 1e-6f);
    float gain = 1.0f / sqrt(max(dot(weight, weight), 1.0f / 3.0f));
    S5_Site a = site_uv(origin, corner, uv, seed);
    S5_Site b = site_uv(origin, corner + int2(one, 0), uv, seed);
    S5_Site c = site_uv(origin, corner + int2(0, one), uv, seed);
    return S5_Tiles{a.uv, b.uv, c.uv, int3(a.turn, b.turn, c.turn), weight, mix(gain, 1.0f, smoothstep(0.03125f, 0.125f, footprint))};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 layer_colour(Terrain terrain, texture2d<float> picture, sampler picture_sampler, int layer, float2 uv, float2 dx, float2 dy) {
    if (is_loose(terrain, layer)) {
        return colour(picture, picture_sampler, tiles(int2(0), uv, max(length(dx), length(dy)), uint(layer)), dx, dy);
    }
    return picture.sample(picture_sampler, uv, gradient2d(dx, dy));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 relief(Terrain terrain, texture2d<float> picture, sampler picture_sampler, int layer, float2 uv, float2 dx, float2 dy) {
    float4 t = float4(0.0f);
    {
        t = picture.sample(picture_sampler, uv, gradient2d(dx, dy));
    }
    return float4(t.xyz * 2.0f - 1.0f, t.w);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 turned_relief(Terrain terrain, texture2d<float> picture, sampler picture_sampler, int layer, float2 uv, float2 dx, float2 dy, int turn) {
    float4 t = relief(terrain, picture, picture_sampler, layer, uv, turned(dx, turn), turned(dy, turn));
    return float4(turned(t.xy, turn), t.zw);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 layer_relief(Terrain terrain, texture2d<float> picture, sampler picture_sampler, int layer, float2 uv, float2 dx, float2 dy) {
    if (!is_loose(terrain, layer)) {
        return relief(terrain, picture, picture_sampler, layer, uv, dx, dy);
    }
    S5_Tiles t = tiles(int2(0), uv, max(length(dx), length(dy)), uint(layer));
    float4 sum = t.weight.x * turned_relief(terrain, picture, picture_sampler, layer, t.uv0, dx, dy, t.turn.x) + t.weight.y * turned_relief(terrain, picture, picture_sampler, layer, t.uv1, dx, dy, t.turn.y) + t.weight.z * turned_relief(terrain, picture, picture_sampler, layer, t.uv2, dx, dy, t.turn.z);
    return float4(sum.xy * t.gain, sum.zw);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 mixed_relief(float strength, float4 relief_var) {
    return mix(float3(0.0f, 0.0f, 1.0f), relief_var.xyz, strength);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 flat_relief(float3 n, float3 way) {
    float3 along = normalize(float3(1.0f, 0.0f, 0.0f) - n * n.x);
    return normalize(along * way.x - cross(along, n) * way.y + n * way.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float random(float3 p) {
    float3 a = fract(p * 0.1031f);
    float3 b = a + dot(a, a.yzx + 33.33f);
    return fract((b.x + b.y) * b.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float noise(float3 p) {
    float3 i = floor(p);
    float3 part = fract(p);
    float3 f = part * part * (3.0f - 2.0f * part);
    return mix(mix(mix(random(i), random(i + float3(1.0f, 0.0f, 0.0f)), f.x), mix(random(i + float3(0.0f, 1.0f, 0.0f)), random(i + float3(1.0f, 1.0f, 0.0f)), f.x), f.y), mix(mix(random(i + float3(0.0f, 0.0f, 1.0f)), random(i + float3(1.0f, 0.0f, 1.0f)), f.x), mix(random(i + float3(0.0f, 1.0f, 1.0f)), random(i + float3(1.0f)), f.x), f.y), f.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float grains(float3 p, float scale) {
    float3 q = p * scale;
    return (noise(q) - 0.5f) * (1.0f - smoothstep(0.35f, 1.0f, max(length(dfdx(q)), length(dfdy(q)))));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Ground ground(Corner corner, Terrain terrain) {
    float3 place = corner.place;
    Ground g = Ground{corner.colour, normalize(corner.n), terrain.material.y, 1.0f, terrain.mode.x};
    float3 slope_n = g.n;
    float patches = float(1.0f);
    float blur = float(0.0f);
    if (terrain.cover.x > 0.5f) {
        float edge = float(0.0f);
        float over = corner.cover.z + edge * 0.6f;
        float snow_by_level = smoothstep(0.0f, 0.12f, terrain.cover_level.x) * (0.18f * smoothstep(-0.17f, 0.03f, over) + 0.82f * smoothstep(-0.055f, 0.065f, over));
        float snow_by_cells = smoothstep(0.04f, 0.42f, corner.cover.x + edge * min(corner.cover.x * 4.0f, 1.0f));
        float snow = select(snow_by_cells, snow_by_level, terrain.cover_level.z > 0.0f) * (1.0f - smoothstep(terrain.cover.w, terrain.cover.w + 0.2f, 1.0f - slope_n.y));
        float ice = smoothstep(0.05f, 0.45f, corner.cover.y);
        g.colour = mix(mix(g.colour, terrain.snow.xyz * (1.0f + edge * 0.12f), snow), terrain.ice.xyz * (1.0f + edge * 0.2f), ice);
        g.n = normalize(mix(normalize(mix(g.n, slope_n, snow * 0.6f)), float3(0.0f, 1.0f, 0.0f), ice));
        g.shine = mix(mix(g.shine, terrain.snow.w, snow), terrain.ice.w, ice);
    }
    g.colour = g.colour + corner.change;
    return g;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 plane_slope(S7_Frame frame, float3 n) {
    float3 ax = 0.5f * first_row(frame.sun_projection);
    float3 up = 0.5f * second_row(frame.sun_projection);
    float3 ay = select(up, -up, frame.shadow.x > 0.5f);
    float3 az = frame.shadow.y * third_row(frame.sun_projection);
    float turned_var = dot(n, az);
    if (abs(turned_var) > 1e-8f) {
        return (-float2(dot(n, ax) / max(dot(ax, ax), 1e-12f), dot(n, ay) / max(dot(ay, ay), 1e-12f))) * dot(az, az) / turned_var;
    }
    return float2(0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float depth_in_metre(S7_Frame frame) {
    return length(third_row(frame.sun_projection)) * frame.shadow.y;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float uv_in_metre(S7_Frame frame) {
    return 0.5f * length(first_row(frame.sun_projection));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S9_SunPlace sun_place(S7_Frame frame, float3 place, float3 n, bool flat) {
    float back = 1.0f - clamp(dot(n, normalize(frame.sun.xyz)), 0.0f, 1.0f);
    float off = frame.quality.w;
    float3 p = map_place(frame.sun_projection, frame.shadow, place + n * off * (0.35f + back));
    bool outside = is_outside(p);
    if (((frame.quality.x < 2.0f)) || (frame.quality.y < 0.5f)) {
        return S9_SunPlace{p.xy, p.z, outside, float2(0.0f), 1.0f};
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
    return S9_SunPlace{p.xy, p.z, outside, slope, max(length(dx), length(dy))};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float sun_depth(texture2d<float> sun_map, float2 uv) {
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
    } else if (two < 8) {
        row = float4x4(float4(0.977f, -0.108f, 0.063f, -0.233f), float4(0.346f, -0.894f, -0.272f, 0.416f), float4(-0.025f, 0.919f, -0.389f, -0.144f), float4(0.733f, -0.627f, 0.282f, 0.512f))[two - 4];
    } else {
        row = float4x4(float4(-0.9f, 0.16f, 0.88f, 0.25f), float4(-0.48f, -0.86f, 0.49f, 0.86f), float4(-0.08f, -0.98f, 0.97f, -0.36f), float4(-0.96f, -0.36f, 0.41f, -0.73f))[two - 8];
    }
    return select(row.xy, row.zw, (i % 2) == 1);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 before_surface(texture2d<float> sun_map, float2 uv, float depth, float2 slope) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float2 sums = float2(0.0f);
    for (int i = 0, i_end3 = 4; i < i_end3; i++) {
        float2 corner = float2(float(i % 2), float(i / 2));
        float2 weight = mix(1.0f - f, f, corner);
        float2 tap = (clamp(floor(p) + corner, float2(0.0f), all_ - 1.0f) + 0.5f) / all_;
        float gap = depth + dot(slope, tap - uv) - sun_depth(sun_map, tap);
        float hidden = smoothstep(0.0f, max(2e-6f, 0.25f * dot(abs(slope), 1.0f / all_)), gap);
        sums = sums + weight.x * weight.y * hidden * float2(max(gap, 0.0f), 1.0f);
    }
    return sums;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float plane_compare(texture2d<float> sun_map, float2 uv, float depth, float2 slope) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float lit = float(0.0f);
    for (int i = 0, i_end4 = 4; i < i_end4; i++) {
        float2 corner = float2(float(i % 2), float(i / 2));
        float2 tap = (clamp(floor(p) + corner, float2(0.0f), all_ - 1.0f) + 0.5f) / all_;
        float2 weight = mix(1.0f - f, f, corner);
        lit += weight.x * weight.y * step(depth + dot(slope, tap - uv), sun_depth(sun_map, tap));
    }
    return lit;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float sun_light(S7_Frame frame, texture2d<float> sun_map, S9_SunPlace at, float2 pixel, float soft, bool flat) {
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
        for (int i = 0, i_end5 = 4; i < i_end5; i++) {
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
        for (int i = (-1), i_end6 = 16; i < i_end6; i++) {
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
        for (int i = 0, i_end7 = count; i < i_end7; i++) {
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
    for (int i = 0, i_end8 = min(count, 24); i < i_end8; i++) {
        float2 p = disk(i);
        float2 o = float2(p.x * turn.x - p.y * turn.y, p.x * turn.y + p.y * turn.x) * r;
        lit += sun_compare(sun_map, at.uv + o, at.depth + dot(at.slope, o));
    }
    return lit / float(count);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float height(S7_Frame frame, texture2d<float> heights, sampler height_sampler, float2 place) {
    float2 uv = (place - frame.field.xy) * frame.field.zw;
    if ((((uv.x < 0.0f) || (uv.y < 0.0f)) || (uv.x > 1.0f)) || (uv.y > 1.0f)) {
        return frame.field_height.x - 10000.0f;
    }
    float4 t = heights.sample(height_sampler, uv, level(0.0f));
    return frame.field_height.x + frame.field_height.y * (t.x * 65280.0f + t.y * 255.0f) / 65535.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float hill_shadow(S7_Frame frame, texture2d<float> heights, sampler height_sampler, float3 place) {
    if (frame.field_height.y <= 0.0f) {
        return 1.0f;
    }
    float2 uv = (place.xz - frame.field.xy) * frame.field.zw;
    if ((((uv.x < 0.0f) || (uv.y < 0.0f)) || (uv.x > 1.0f)) || (uv.y > 1.0f)) {
        return 1.0f;
    }
    float3 sun = normalize(frame.sun.xyz);
    float across = length(sun.xz);
    if ((sun.y <= 0.02f) || (across < 0.05f)) {
        return 1.0f;
    }
    float2 way = sun.xz / across;
    float rise = sun.y / across;
    float grow = powr(frame.field_height.z / 0.6f, 1.0f / 20.0f);
    float d = float(0.6f);
    float dark = float(0.0f);
    for (int i = 0, i_end9 = 20; i < i_end9; i++) {
        float over = height(frame, heights, height_sampler, place.xz + way * d) - (place.y + frame.screen_rays.w + rise * d);
        dark = max(dark, over / (d * frame.field_height.w));
        if (dark >= 1.0f) {
            break;
        }
        d = d * grow;
    }
    return 1.0f - clamp(dark, 0.0f, 1.0f);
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
inline __attribute__((always_inline)) float4 baked_light(Baked baked, texture2d<float> page, texture2d<float> shade, sampler linear_clamp, float3 place, float3 sun, float lit) {
    float2 uv = place.xz * baked.place.xy + baked.place.zw;
    float4 s = page.sample(linear_clamp, uv, level(0.0f));
    float3 light = s.xyz * s.w * baked.mode.y;
    int mode = int(baked.mode.z + 0.5f);
    if (mode == 2) {
        return float4(light, min(lit, shade.sample(linear_clamp, uv, level(0.0f)).x));
    }
    if (mode == 3) {
        return float4(max(light - sun * (1.0f - lit), min(light, baked.shade.xyz)), 0.0f);
    }
    return float4(light, lit);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 material_light(float3 base, float3 n, float3 way, float3 eye, float3 sun, float3 around, float lit, float rough, float open) {
    float r = clamp(rough, 0.045f, 1.0f);
    float nl = max(dot(n, way), 0.0f);
    float nv = max(dot(n, eye), 0.0001f);
    float3 h = normalize(way + eye);
    float nh = max(dot(n, h), 0.0f);
    float a2 = r * r * r * r;
    float d = nh * nh * (a2 - 1.0f) + 1.0f;
    float k = (r + 1.0f) * (r + 1.0f) * 0.125f;
    float seen = 0.25f / ((nl * (1.0f - k) + k) * (nv * (1.0f - k) + k));
    float3 f = float3(0.04f) + float3(0.96f) * powr(1.0f - max(dot(way, h), 0.0f), 5.0f);
    return base * around * open * 0.96f + sun * lit * ((1.0f - f) * base * nl + a2 / (d * d) * seen * f * nl);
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
    float plain = 0.0f;
    float2 both = float2(0.0f);
    for (int i = 0, i_end10 = 4; i < i_end10; i++) {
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
    float spread_var = max(both.y - both.x * both.x, 0.0001f);
    float more = distance_ - both.x;
    float part = spread_var / (spread_var + more * more);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int cube_place(S4_Shadow s, int3 at) {
    return s.offset + 1 + at.x * s.resolution * s.resolution + at.z * s.resolution + at.y;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float cube_lit(texture2d<float> light_map, int width, S4_Shadow s, int2 by) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float cube_smooth(texture2d<float> light_map, int width, S4_Shadow s, int2 by, float2 f) {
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
    S4_Shadow s = S4_Shadow{offset, int(at.x), base, resolution, way, n, distance_, abs(head.y) + texel * 0.5f * (1.0f - facing)};
    if (taps <= 1) {
        return cube_smooth(light_map, width, s, int2(0), f);
    }
    float lit = 0.0f;
    if (taps < 6) {
        for (int j = 0, j_end11 = 4; j < j_end11; j++) {
            float y = select(select(1.0f, f.y, j == 3), 1.0f - f.y, j == 0);
            for (int i = 0, i_end12 = 4; i < i_end12; i++) {
                float x = select(select(1.0f, f.x, i == 3), 1.0f - f.x, i == 0);
                lit += x * y * cube_lit(light_map, width, s, int2(i - 1, j - 1));
            }
        }
        return lit / 9.0f;
    }
    float spread_var = 1.0f;
    float source = fract(head.x);
    if (source > 0.0f) {
        float2 before = float2(0.0f);
        for (int j = (-1), j_end13 = 3; j < j_end13; j++) {
            for (int i = (-1), i_end14 = 3; i < i_end14; i++) {
                float d = number(light_map, width, cube_place(s, cube_texel(resolution, s.side, base + int2(i, j)))).x;
                if (d < distance_ - s.bias_) {
                    before = before + float2(d, 1.0f);
                }
            }
        }
        if (before.y > 0.0f) {
            float caster = before.x / before.y;
            spread_var = clamp(source * (distance_ - caster) / max(caster, 0.001f) / max(texel * 1.5f, 1e-6f), 1.0f, 2.0f);
        }
    }
    float2 sum = float2(0.0f);
    for (int k = 0, k_end15 = 6; k < k_end15; k++) {
        sum = sum + float2(spline((float(k - 2) - f.x) / 1.5f), spline((float(k - 2) - f.y) / 1.5f));
    }
    for (int j = 0, j_end16 = 6; j < j_end16; j++) {
        float y = spline((float(j - 2) - f.y) / 1.5f);
        for (int i = 0, i_end17 = 6; i < i_end17; i++) {
            float x = spline((float(i - 2) - f.x) / 1.5f);
            if ((y > 0.0f) && (x > 0.0f)) {
                if (spread_var <= 1.0f) {
                    lit += x * y * cube_lit(light_map, width, s, int2(i - 2, j - 2));
                } else {
                    float2 q = t + (float2(float(i - 2), float(j - 2)) - f) * spread_var;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 fogged(float3 colour_var, float3 fog, float density, float distance_) {
    return mix(colour_var, fog, 1.0f - exp((-distance_) * density));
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
inline __attribute__((always_inline)) float field(texture2d<float> seen, sampler seen_sampler, float2 uv) {
    float2 all_ = float2(float2(int2(int(seen.get_width()), int(seen.get_height()))));
    float2 at = uv * all_ - 0.5f;
    float2 i = floor(at);
    float2 f = at - i;
    float2 f2 = f * f;
    float2 f3 = f2 * f;
    float2 w1 = (4.0f - 6.0f * f2 + 3.0f * f3) / 6.0f;
    float2 w3 = f3 / 6.0f;
    float2 a = (1.0f - 3.0f * f + 3.0f * f2 - f3) / 6.0f + w1;
    float2 c0 = (i - 0.5f + w1 / a) / all_;
    float2 c1 = (i + 1.5f + w3 / ((1.0f + 3.0f * f + 3.0f * f2 - 3.0f * f3) / 6.0f + w3)) / all_;
    return a.y * (a.x * seen.sample(seen_sampler, c0, level(0.0f)).x + (1.0f - a.x) * seen.sample(seen_sampler, float2(c1.x, c0.y), level(0.0f)).x) + (1.0f - a.y) * (a.x * seen.sample(seen_sampler, float2(c0.x, c1.y), level(0.0f)).x + (1.0f - a.x) * seen.sample(seen_sampler, c1, level(0.0f)).x);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float memory(float v) {
    return clamp(1.0f - abs(v - 0.5f) * 2.0f, 0.0f, 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 graded(float3 c, float v, S2_Look look) {
    float old = select(memory(v), max(memory(v), 1.0f - v * 2.0f), v < 0.5f);
    return mix(c, float3(dot(c, float3(0.299f, 0.587f, 0.114f))) * look.tint.xyz, old * look.grade.x) * (1.0f - old * look.grade.y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float fog_of_war_random(float2 p) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 covered(float field_var, float2 p, float2 pixel, bool can_grade, S2_Look look) {
    int kind = int(look.pattern.x + 0.5f);
    float scale = max(look.pattern.y, 0.05f);
    float t = look.pattern.w;
    float v = field_var;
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
    } else if (kind == 2) {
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
NEMI_MSL_SOURCE(R"(#if NEMI_HDR
inline __attribute__((always_inline)) float4 shown(float4 c) {
    {
        return float4(from_srgb(c.xyz), c.w);
    }
}

)"),
NEMI_MSL_SOURCE(R"(#endif
#if !NEMI_HDR
inline __attribute__((always_inline)) float4 shown(float4 c) {
    return c;
}

)"),
NEMI_MSL_SOURCE(R"(#endif
inline __attribute__((always_inline)) float3 under_fog(Terrain terrain, float2 place, float2 pixel, float3 c, texture2d<float> seen, sampler seen_sampler) {
    float2 uv = place / terrain.map.zw;
    float v = float(0.0f);
    bool hard = terrain.fog_colour.w > 0.5f;
    if (hard) {
        uv = (floor(place) + 0.5f) / terrain.map.zw;
        v = seen.sample(seen_sampler, uv, level(0.0f)).x;
    } else {
        v = field(seen, seen_sampler, uv);
    }
    float2 past = max(max(-uv, uv - 1.0f), float2(0.0f)) * terrain.map.zw;
    float outside = max(past.x, past.y);
    v = v * select(1.0f - smoothstep(0.0f, 1.5f, outside), step(outside, 0.0f), hard);
    float3 old = graded(c, v, terrain.look);
    float4 fog = covered(v, place, pixel, true, terrain.look);
    float3 over = fog.xyz;
    float a = fog.w;
    if (((terrain.grid.w > 0.0f) && (outside <= 0.0f)) && ((terrain.fog.z > 0.5f) || (a > 0.01f))) {
        float2 f = fract(place);
        float line = terrain.grid.w * (1.0f - smoothstep(0.015f, 0.05f, min(min(f.x, 1.0f - f.x), min(f.y, 1.0f - f.y))));
        over = mix(over, terrain.grid.xyz, line / max(a + line, 0.001f));
        a = max(a, line);
    }
    return mix(old, shown(float4(over, 1.0f)).xyz, a);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S4_Near near_lamp_buf0(constant float4* lamps, int i, float3 place) {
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
    return S4_Near{way, fade, sqrt(square)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 map_uv_buf1(constant float4* lamps, float2 place) {
    float2 uv = (place - lamps[0].xy) * lamps[0].z;
    return float2(uv.x, select(uv.y, 1.0f - uv.y, lamps[1].z > 0.5f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S4_GridLamp grid_lamp_buf2(constant float4* lamps, texture2d<float> light_map, int width, int at, float3 place, float3 n, bool inside, int taps) {
    S4_GridLamp lamp = S4_GridLamp{float3(0.0f), n, 0.0f, 1.0f};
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

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S4_Lit grid_light_buf4(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float4 from_probes = bounced_buf3(lamps, light_map, place, n);
    S4_Lit lit = S4_Lit{from_probes.xyz * bounce, float3(0.0f), from_probes.w};
    float3 cell = floor((place - lamps[21].xyz) * lamps[21].w);
    if (!inside_grid(cell, lamps[22].xyz)) {
        return lit;
    }
    int width = int(lamps[22].w);
    float4 head = number(light_map, width, cell_number(cell, lamps[22].xyz));
    float power = mix(8.0f, 256.0f, (1.0f - rough) * (1.0f - rough));
    for (int i = 0, i_end19 = int(head.y); i < i_end19; i++) {
        S4_GridLamp lamp = grid_lamp_buf2(lamps, light_map, width, int(head.x) + i * 2, place, n, false, 6);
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
    return lamps[22].x > 0.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 simple_light_buf6(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place, float3 n, float3 eye, float shine) {
    if (has_grid_buf5(lamps)) {
        S4_Lit lit = grid_light_buf4(lamps, light_map, place, n, eye, 0.5f, 1.0f);
        return lit.diffuse + lit.shine * shine;
    }
    float3 c = float3(0.0f);
    if (lamps[0].w > 0.5f) {
        float2 uv = map_uv_buf1(lamps, place.xz);
        float3 m = light_map.sample(light_sampler, uv, level(0.0f)).xyz * (lamps[1].y * map_fade(uv));
        c = m * (0.4f + 0.3f * max(n.y, 0.0f));
        if (shine > 0.6f) {
            float4 clouds_var = lamps[2];
            float wave = sin(place.x * 3.1f + clouds_var.x * 9.0f) * sin(place.z * 2.7f - clouds_var.y * 7.0f) + 0.6f * sin((place.x + place.z) * 4.7f - clouds_var.x * 13.0f);
            c = c + m * (shine * (0.25f + 0.35f * wave * wave));
        }
    }
    for (int i = 0, i_end20 = min(int(lamps[1].x), 8); i < i_end20; i++) {
        S4_Near lamp = near_lamp_buf0(lamps, i, place);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 shaded_buf8(Ground g, Corner corner, Terrain terrain, S7_Frame frame, constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float shadow, texture2d<float> seen, sampler seen_sampler, texture2d<float> heights, texture2d<float> page, texture2d<float> shade, sampler linear_clamp, Baked baked, constant float4* boxes) {
    float3 place = corner.place;
    float3 base = g.colour * g.colour;
    float3 way = normalize(frame.sun.xyz);
    float3 to_eye = frame.eye.xyz - place;
    float3 eye = normalize(to_eye);
    float facing = max(dot(g.n, way), 0.0f);
    float lit = shadow;
    if ((facing > 0.0f)) {
        lit = min(lit, hill_shadow(frame, heights, linear_clamp, place));
    }
    lit = lit * cloud_shade_buf7(lamps, place);
    float3 sun = decode(frame.sun_colour.xyz) * frame.sun.w;
    float3 around = mix(decode(frame.ground.xyz), decode(frame.sky.xyz), g.n.y * 0.5f + 0.5f);
    if ((baked.mode.x >= 0.5f)) {
        float4 made = baked_light(baked, page, shade, linear_clamp, place, sun * facing, lit);
        around = made.xyz;
        lit = made.w;
    }
    float3 c = float3(0.0f);
    if (terrain.material.x > 0.5f) {
        c = material_light(base, g.n, way, eye, sun, around, lit, g.rough, g.open) + base * 0.96f * simple_light_buf6(lamps, light_map, light_sampler, place, g.n, eye, 0.0f);
    } else {
        float shine = powr(max(dot(g.n, normalize(way + eye)), 0.0f), 40.0f) * g.shine;
        float rim = powr(1.0f - max(dot(g.n, eye), 0.0f), 3.0f) * 0.25f;
        c = base * (around * (1.0f + rim) + sun * facing * lit + simple_light_buf6(lamps, light_map, light_sampler, place, g.n, eye, terrain.mode.x)) + sun * shine * lit;
    }
    c = fogged(c, decode(frame.fog.xyz), frame.fog.w, length(to_eye));
    float3 out = encode(tone(c, frame.sky.w > 0.5f));
    if (terrain.mode.w <= 0.5f) {
        return float4(out, 1.0f);
    }
    return float4(under_fog(terrain, place.xz, corner.position.xy, out, seen, seen_sampler), 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S7_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain);
    S9_SunPlace at = sun_place(frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, frame.sun.xyz) > 0.0f) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    return shaded_buf8(g, corner, terrain, frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_finite(float x) {
    return abs(x) <= 3.4e38f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool are_finite(float4 v) {
    return ((is_finite(v.x) && is_finite(v.y)) && is_finite(v.z)) && is_finite(v.w);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 as_light(S8_Pages pages, float3 place) {
    return float3(dot(pages.right.xyz, place), dot(pages.up.xyz, place), dot(pages.sun.xyz, place));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float largest_texel(float distance_) {
    if (distance_ <= 50.0f) {
        return 0.02f;
    }
    if (distance_ <= 400.0f) {
        return 0.02f + (distance_ - 50.0f) * (0.04f / 350.0f);
    }
    return 0.06f * (distance_ / 400.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 level_of(S8_Pages pages, int i) {
    if (i < 4) {
        return pages.near_levels[i];
    }
    return pages.far_levels[i - 4];
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_inside(float2 p, float edge) {
    return (((p.x >= edge) && (p.y >= edge)) && (p.x < 128.0f - edge)) && (p.y < 128.0f - edge);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int choose_level(S8_Pages pages, float2 q, float distance_, float footprint) {
    if (((!are_finite(float4(q, distance_, footprint))) || (distance_ < 0.0f)) || (footprint < 0.0f)) {
        return -1;
    }
    float wanted = min(footprint, largest_texel(distance_));
    int first = -1;
    int best = -1;
    for (int i = 0, i_end21 = 8; i < i_end21; i++) {
        float4 l = level_of(pages, i);
        if (is_inside(floor(q / l.z) - l.xy, 1.0f)) {
            if (first < 0) {
                first = i;
            }
            if (l.w <= wanted) {
                best = i;
            }
        }
    }
    return select(best, first, best < 0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 surface_slope(S8_Pages pages, float3 n) {
    float range = pages.range.y - pages.range.x;
    float facing = dot(n, pages.sun.xyz);
    if ((abs(facing) < 1e-7f) || (range <= 0.0f)) {
        return float2(0.0f);
    }
    float2 slope = float2(dot(n, pages.right.xyz), dot(n, pages.up.xyz)) / facing / range;
    float steep = length(slope);
    if (!is_finite(steep)) {
        return float2(0.0f);
    }
    return slope * min(1.0f, 2.0f / range / max(steep, 1e-12f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int page_place(S8_Pages pages, int2 page, int level_, texture2d_array<float> table) {
    float4 l = level_of(pages, level_);
    if (!is_inside(float2(float2(page)) - l.xy, 0.0f)) {
        return -1;
    }
    int4 entry = int4(int4(floor(table.read(uint2(int2(page.x & 127, page.y & 127)), uint(level_)) * 255.0f + 0.5f)));
    int place = entry.x + 256 * entry.y;
    if (((entry.w < 128) || (entry.z != 0)) || (place >= int(pages.layout.z))) {
        return -1;
    }
    return place;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float stored(S8_Pages pages, int2 texel, int place, texture2d<float> picture) {
    int columns = int(pages.layout.x);
    int rows = int(pages.layout.y);
    if ((columns < 1) || (rows < 1)) {
        return -1.0f;
    }
    int row = place / columns;
    int y = select((rows - 1 - row) * 128 + texel.y, row * 128 + 127 - texel.y, pages.layout.w > 0.5f);
    float z = picture.read(uint2(int2((place % columns) * 128 + texel.x, y))).x;
    return select(-1.0f, z, (z >= 0.0f) && (z <= 1.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float filtered(S8_Pages pages, float2 q, float depth, float2 slope, int level_, texture2d<float> picture, texture2d_array<float> table) {
    if (((pages.source.w == 1.0f) != false) || (pages.source.w != floor(pages.source.w))) {
        return -1.0f;
    }
    float4 l = level_of(pages, level_);
    if ((!is_inside(floor(q / l.z) - l.xy, 1.0f)) || (!((depth >= 0.0f) && (depth <= 1.0f)))) {
        return -1.0f;
    }
    float2 middle = q / l.w - 0.5f;
    if (!((abs(middle.x) <= 4194300.0f) && (abs(middle.y) <= 4194300.0f))) {
        return -1.0f;
    }
    int2 base = int2(int2(floor(middle)));
    int2 first = base - 1;
    int2 page = int2(int2(floor(float2(float2(first)) / 128.0f)));
    int2 start = first - page * 128;
    int places[4];
    for (int i_22 = 0; i_22 < 4; i_22++) { places[i_22] = -2; }
    int moving_places[4];
    for (int i_23 = 0; i_23 < 4; i_23++) { moving_places[i_23] = -2; }
    float sum = float(0.0f);
    float all_ = float(0.0f);
    for (int i = 0, i_end24 = 16; i < i_end24; i++) {
        int2 by = int2(i % 4, i / 4);
        float2 off = float2(float2(base + by - 1)) - middle;
        float2 w = max(float2(0.0f), 2.0f - abs(off));
        float a = w.x * w.y;
        if (a <= 0.0001f) {
            continue;
        }
        int2 at = start + by;
        int2 next = at / 128;
        int key = next.x + 2 * next.y;
        if (places[key] == (-2)) {
            places[key] = page_place(pages, page + next, level_, table);
            if (places[key] < 0) {
                return -1.0f;
            }
        }
        float z = stored(pages, at - next * 128, places[key], picture);
        if (z < 0.0f) {
            return -1.0f;
        }
        sum += step(depth + dot(slope, off * l.w), z) * a;
        all_ += a;
    }
    return select(-1.0f, sum / max(all_, 0.0001f), all_ > 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float visible(S8_Pages pages, float3 place, float3 n, float distance_, float footprint, texture2d<float> picture, texture2d_array<float> table) {
    float long_ = length(n);
    float range = pages.range.y - pages.range.x;
    if ((((pages.range.w < 0.5f) || (!are_finite(float4(place, footprint)))) || (!is_finite(long_))) || (!((long_ > 1e-7f) && (range > 0.0f)))) {
        return -1.0f;
    }
    float3 normal = n / long_;
    float3 q = as_light(pages, place);
    if ((q.z < pages.range.x) || (q.z > pages.range.y)) {
        return -1.0f;
    }
    int level_ = choose_level(pages, q.xy, distance_, footprint);
    if (level_ < 0) {
        return -1.0f;
    }
    float2 slope = surface_slope(pages, normal);
    float back = 1.0f - clamp(dot(normal, pages.sun.xyz), 0.0f, 1.0f);
    for (int i = level_, i_end25 = min(level_ + 3, 8); i < i_end25; i++) {
        float texel = level_of(pages, i).w;
        float3 p = as_light(pages, place + normal * (texel * pages.range.z * (0.35f + back)));
        float lit = filtered(pages, p.xy, (pages.range.y - p.z) / range - 0.25f * texel / range, slope, i, picture, table);
        if (lit >= 0.0f) {
            return lit;
        }
    }
    return -1.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 from_screen(S8_Pages pages, float4x4 from_clip, float2 uv, float depth) {
    return from_clip * float4(uv * 2.0f - 1.0f, select(2.0f * depth - 1.0f, depth, pages.source.z > 0.5f), 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float pixel_size(S8_Pages pages, S7_Frame frame, float3 place) {
    if ((pages.source.x < 1.0f) || (pages.source.y < 1.0f)) {
        return -1.0f;
    }
    float4 clip = frame.view_projection * float4(place, 1.0f);
    if ((!are_finite(clip)) || (clip.w <= 1e-8f)) {
        return -1.0f;
    }
    float3 p = clip.xyz / clip.w;
    float2 uv = p.xy * 0.5f + 0.5f;
    float depth = select(p.z * 0.5f + 0.5f, p.z, pages.source.z > 0.5f);
    if (!((depth >= 0.0f) && (depth < 1.0f))) {
        return -1.0f;
    }
    float4 h = from_screen(pages, frame.from_clip, uv, depth);
    float4 hx = from_screen(pages, frame.from_clip, uv + float2(1.0f / pages.source.x, 0.0f), depth);
    float4 hy = from_screen(pages, frame.from_clip, uv + float2(0.0f, 1.0f / pages.source.y), depth);
    if ((((!are_finite(h)) || (!are_finite(hx))) || (!are_finite(hy))) || (min(min(h.w, hx.w), hy.w) <= 1e-8f)) {
        return -1.0f;
    }
    float2 q = as_light(pages, h.xyz / h.w).xy;
    return max(length(as_light(pages, hx.xyz / hx.w).xy - q), length(as_light(pages, hy.xyz / hy.w).xy - q));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float page_light(S8_Pages pages, S7_Frame frame, float3 place, float3 n, float other, texture2d<float> picture, texture2d_array<float> table) {
    if ((frame.quality.y < 0.5f) || (pages.range.w < 0.5f)) {
        return other;
    }
    float lit = visible(pages, place, n, length(place - frame.eye.xyz), pixel_size(pages, frame, place), picture, table);
    return select(other, lit, lit >= 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S4_Near near_lamp_buf0_res(constant float4* lamps, int i, float3 place) {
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
    return S4_Near{way, fade, sqrt(square)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 map_uv_buf1_res(constant float4* lamps, float2 place) {
    float2 uv = (place - lamps[0].xy) * lamps[0].z;
    return float2(uv.x, select(uv.y, 1.0f - uv.y, lamps[1].z > 0.5f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S4_GridLamp grid_lamp_buf2_res(constant float4* lamps, texture2d<float> light_map, int width, int at, float3 place, float3 n, bool inside, int taps) {
    S4_GridLamp lamp = S4_GridLamp{float3(0.0f), n, 0.0f, 1.0f};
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
    float total = 0.0f;
    float4 all_ = float4(0.0f);
    float all_total = 0.0f;
    for (int i = 0, i_end26 = 8; i < i_end26; i++) {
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

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S4_Lit grid_light_buf4_res(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float4 from_probes = bounced_buf3_res(lamps, light_map, place, n);
    S4_Lit lit = S4_Lit{from_probes.xyz * bounce, float3(0.0f), from_probes.w};
    float3 cell = floor((place - lamps[21].xyz) * lamps[21].w);
    if (!inside_grid(cell, lamps[22].xyz)) {
        return lit;
    }
    int width = int(lamps[22].w);
    float4 head = number(light_map, width, cell_number(cell, lamps[22].xyz));
    float power = mix(8.0f, 256.0f, (1.0f - rough) * (1.0f - rough));
    for (int i = 0, i_end27 = int(head.y); i < i_end27; i++) {
        S4_GridLamp lamp = grid_lamp_buf2_res(lamps, light_map, width, int(head.x) + i * 2, place, n, false, 6);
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
    return lamps[22].x > 0.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 simple_light_buf6_res(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place, float3 n, float3 eye, float shine) {
    if (has_grid_buf5_res(lamps)) {
        S4_Lit lit = grid_light_buf4_res(lamps, light_map, place, n, eye, 0.5f, 1.0f);
        return lit.diffuse + lit.shine * shine;
    }
    float3 c = float3(0.0f);
    if (lamps[0].w > 0.5f) {
        float2 uv = map_uv_buf1_res(lamps, place.xz);
        float3 m = light_map.sample(light_sampler, uv, level(0.0f)).xyz * (lamps[1].y * map_fade(uv));
        c = m * (0.4f + 0.3f * max(n.y, 0.0f));
        if (shine > 0.6f) {
            float4 clouds_var = lamps[2];
            float wave = sin(place.x * 3.1f + clouds_var.x * 9.0f) * sin(place.z * 2.7f - clouds_var.y * 7.0f) + 0.6f * sin((place.x + place.z) * 4.7f - clouds_var.x * 13.0f);
            c = c + m * (shine * (0.25f + 0.35f * wave * wave));
        }
    }
    for (int i = 0, i_end28 = min(int(lamps[1].x), 8); i < i_end28; i++) {
        S4_Near lamp = near_lamp_buf0_res(lamps, i, place);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 shaded_buf8_res(Ground g, Corner corner, Terrain terrain, S7_Frame frame, constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float shadow, texture2d<float> seen, sampler seen_sampler, texture2d<float> heights, texture2d<float> page, texture2d<float> shade, sampler linear_clamp, Baked baked, constant float4* boxes) {
    float3 place = corner.place;
    float3 base = g.colour * g.colour;
    float3 way = normalize(frame.sun.xyz);
    float3 to_eye = frame.eye.xyz - place;
    float3 eye = normalize(to_eye);
    float facing = max(dot(g.n, way), 0.0f);
    float lit = shadow;
    if ((facing > 0.0f)) {
        lit = min(lit, hill_shadow(frame, heights, linear_clamp, place));
    }
    lit = lit * cloud_shade_buf7_res(lamps, place);
    float3 sun = decode(frame.sun_colour.xyz) * frame.sun.w;
    float3 around = mix(decode(frame.ground.xyz), decode(frame.sky.xyz), g.n.y * 0.5f + 0.5f);
    if ((baked.mode.x >= 0.5f)) {
        float4 made = baked_light(baked, page, shade, linear_clamp, place, sun * facing, lit);
        around = made.xyz;
        lit = made.w;
    }
    float3 c = float3(0.0f);
    if (terrain.material.x > 0.5f) {
        c = material_light(base, g.n, way, eye, sun, around, lit, g.rough, g.open) + base * 0.96f * simple_light_buf6_res(lamps, light_map, light_sampler, place, g.n, eye, 0.0f);
    } else {
        float shine = powr(max(dot(g.n, normalize(way + eye)), 0.0f), 40.0f) * g.shine;
        float rim = powr(1.0f - max(dot(g.n, eye), 0.0f), 3.0f) * 0.25f;
        c = base * (around * (1.0f + rim) + sun * facing * lit + simple_light_buf6_res(lamps, light_map, light_sampler, place, g.n, eye, terrain.mode.x)) + sun * shine * lit;
    }
    c = fogged(c, decode(frame.fog.xyz), frame.fog.w, length(to_eye));
    float3 out = encode(tone(c, frame.sky.w > 0.5f));
    if (terrain.mode.w <= 0.5f) {
        return float4(out, 1.0f);
    }
    return float4(under_fog(terrain, place.xz, corner.position.xy, out, seen, seen_sampler), 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S9_SunPlace sun_place(S7_Frame frame, float3 place, float3 n, bool flat) {
    float back = 1.0f - clamp(dot(n, normalize(frame.sun.xyz)), 0.0f, 1.0f);
    float off = frame.quality.w;
    float3 p = map_place(frame.sun_projection, frame.shadow, place + n * off * (0.35f + back));
    bool outside = is_outside(p);
    {
        return S9_SunPlace{p.xy, p.z, outside, float2(0.0f), 1.0f};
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
    return S9_SunPlace{p.xy, p.z, outside, slope, max(length(dx), length(dy))};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float sun_light(S7_Frame frame, texture2d<float> sun_map, S9_SunPlace at, float2 pixel, float soft, bool flat) {
    if ((frame.quality.y < 0.5f) || at.outside) {
        return 1.0f;
    }
    {
        return sun_compare(sun_map, at.uv, at.depth);
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float hill_shadow(S7_Frame frame, texture2d<float> heights, sampler height_sampler, float3 place) {
    if (frame.field_height.y <= 0.0f) {
        return 1.0f;
    }
    float2 uv = (place.xz - frame.field.xy) * frame.field.zw;
    if ((((uv.x < 0.0f) || (uv.y < 0.0f)) || (uv.x > 1.0f)) || (uv.y > 1.0f)) {
        return 1.0f;
    }
    float3 sun = normalize(frame.sun.xyz);
    float across = length(sun.xz);
    if ((sun.y <= 0.02f) || (across < 0.05f)) {
        return 1.0f;
    }
    float2 way = sun.xz / across;
    float rise = sun.y / across;
    float grow = powr(frame.field_height.z / 0.6f, 1.0f / 20.0f);
    float d = float(0.6f);
    float dark = float(0.0f);
    for (int i = 0, i_end5 = 20; i < i_end5; i++) {
        float over = height(frame, heights, height_sampler, place.xz + way * d) - (place.y + frame.screen_rays.w + rise * d);
        dark = max(dark, over / (d * frame.field_height.w));
        if (dark >= 1.0f) {
            break;
        }
        d = d * grow;
    }
    return 1.0f - clamp(dark, 0.0f, 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float probe_shadow(texture2d<float> light_map, int width, int offset, float3 q, float distance_, bool moments) {
    float3 at = cube_side(q);
    float2 texel = (at.yz * 0.5f + 0.5f) * 4.0f - 0.5f;
    float2 f = fract(texel);
    float plain = 0.0f;
    float2 both = float2(0.0f);
    for (int i = 0, i_end6 = 4; i < i_end6; i++) {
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
    float spread_var = max(both.y - both.x * both.x, 0.0001f);
    float more = distance_ - both.x;
    float part = spread_var / (spread_var + more * more);
    return part * part * part;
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
    S4_Shadow s = S4_Shadow{offset, int(at.x), base, resolution, way, n, distance_, abs(head.y) + texel * 0.5f * (1.0f - facing)};
    if (taps <= 1) {
        return cube_smooth(light_map, width, s, int2(0), f);
    }
    float lit = 0.0f;
    if (taps < 6) {
        for (int j = 0, j_end7 = 4; j < j_end7; j++) {
            float y = select(select(1.0f, f.y, j == 3), 1.0f - f.y, j == 0);
            for (int i = 0, i_end8 = 4; i < i_end8; i++) {
                float x = select(select(1.0f, f.x, i == 3), 1.0f - f.x, i == 0);
                lit += x * y * cube_lit(light_map, width, s, int2(i - 1, j - 1));
            }
        }
        return lit / 9.0f;
    }
    float spread_var = 1.0f;
    float source = fract(head.x);
    if (source > 0.0f) {
        float2 before = float2(0.0f);
        for (int j = (-1), j_end9 = 3; j < j_end9; j++) {
            for (int i = (-1), i_end10 = 3; i < i_end10; i++) {
                float d = number(light_map, width, cube_place(s, cube_texel(resolution, s.side, base + int2(i, j)))).x;
                if (d < distance_ - s.bias_) {
                    before = before + float2(d, 1.0f);
                }
            }
        }
        if (before.y > 0.0f) {
            float caster = before.x / before.y;
            spread_var = clamp(source * (distance_ - caster) / max(caster, 0.001f) / max(texel * 1.5f, 1e-6f), 1.0f, 2.0f);
        }
    }
    float2 sum = float2(0.0f);
    for (int k = 0, k_end11 = 6; k < k_end11; k++) {
        sum = sum + float2(spline((float(k - 2) - f.x) / 1.5f), spline((float(k - 2) - f.y) / 1.5f));
    }
    for (int j = 0, j_end12 = 6; j < j_end12; j++) {
        float y = spline((float(j - 2) - f.y) / 1.5f);
        for (int i = 0, i_end13 = 6; i < i_end13; i++) {
            float x = spline((float(i - 2) - f.x) / 1.5f);
            if ((y > 0.0f) && (x > 0.0f)) {
                if (spread_var <= 1.0f) {
                    lit += x * y * cube_lit(light_map, width, s, int2(i - 2, j - 2));
                } else {
                    float2 q = t + (float2(float(i - 2), float(j - 2)) - f) * spread_var;
                    lit += x * y * cube_smooth(light_map, width, s, int2(int2(floor(q))) - base, q - floor(q));
                }
            }
        }
    }
    return lit / max(sum.x * sum.y, 1e-6f);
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
    float total = 0.0f;
    float4 all_ = float4(0.0f);
    float all_total = 0.0f;
    for (int i = 0, i_end14 = 8; i < i_end14; i++) {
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

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S4_Lit grid_light_buf4(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float4 from_probes = bounced_buf3(lamps, light_map, place, n);
    S4_Lit lit = S4_Lit{from_probes.xyz * bounce, float3(0.0f), from_probes.w};
    float3 cell = floor((place - lamps[21].xyz) * lamps[21].w);
    if (!inside_grid(cell, lamps[22].xyz)) {
        return lit;
    }
    int width = int(lamps[22].w);
    float4 head = number(light_map, width, cell_number(cell, lamps[22].xyz));
    float power = mix(8.0f, 256.0f, (1.0f - rough) * (1.0f - rough));
    for (int i = 0, i_end15 = int(head.y); i < i_end15; i++) {
        S4_GridLamp lamp = grid_lamp_buf2(lamps, light_map, width, int(head.x) + i * 2, place, n, false, 6);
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
    {
        return false;
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 simple_light_buf6(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place, float3 n, float3 eye, float shine) {
    if (has_grid_buf5(lamps)) {
        S4_Lit lit = grid_light_buf4(lamps, light_map, place, n, eye, 0.5f, 1.0f);
        return lit.diffuse + lit.shine * shine;
    }
    float3 c = float3(0.0f);
    if (lamps[0].w > 0.5f) {
        float2 uv = map_uv_buf1(lamps, place.xz);
        float3 m = light_map.sample(light_sampler, uv, level(0.0f)).xyz * (lamps[1].y * map_fade(uv));
        c = m * (0.4f + 0.3f * max(n.y, 0.0f));
        if (shine > 0.6f) {
            float4 clouds_var = lamps[2];
            float wave = sin(place.x * 3.1f + clouds_var.x * 9.0f) * sin(place.z * 2.7f - clouds_var.y * 7.0f) + 0.6f * sin((place.x + place.z) * 4.7f - clouds_var.x * 13.0f);
            c = c + m * (shine * (0.25f + 0.35f * wave * wave));
        }
    }
    for (int i = 0, i_end16 = min(int(lamps[1].x), 8); i < i_end16; i++) {
        S4_Near lamp = near_lamp_buf0(lamps, i, place);
        float part = (max(dot(n, lamp.way), 0.0f) - 0.5f) * 0.6f;
        c = c + lamps[13 + i].xyz * (lamp.fade * (part + powr(max(dot(n, normalize(lamp.way + eye)), 0.0f), 40.0f) * shine));
    }
    return max(c, float3(0.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int choose_level(S8_Pages pages, float2 q, float distance_, float footprint) {
    if (((!are_finite(float4(q, distance_, footprint))) || (distance_ < 0.0f)) || (footprint < 0.0f)) {
        return -1;
    }
    float wanted = min(footprint, largest_texel(distance_));
    int first = -1;
    int best = -1;
    for (int i = 0, i_end17 = 8; i < i_end17; i++) {
        float4 l = level_of(pages, i);
        if (is_inside(floor(q / l.z) - l.xy, 1.0f)) {
            if (first < 0) {
                first = i;
            }
            if (l.w <= wanted) {
                best = i;
            }
        }
    }
    return select(best, first, best < 0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float filtered(S8_Pages pages, float2 q, float depth, float2 slope, int level_, texture2d<float> picture, texture2d_array<float> table) {
    if (((pages.source.w == 1.0f) != false) || (pages.source.w != floor(pages.source.w))) {
        return -1.0f;
    }
    float4 l = level_of(pages, level_);
    if ((!is_inside(floor(q / l.z) - l.xy, 1.0f)) || (!((depth >= 0.0f) && (depth <= 1.0f)))) {
        return -1.0f;
    }
    float2 middle = q / l.w - 0.5f;
    if (!((abs(middle.x) <= 4194300.0f) && (abs(middle.y) <= 4194300.0f))) {
        return -1.0f;
    }
    int2 base = int2(int2(floor(middle)));
    int2 first = base - 1;
    int2 page = int2(int2(floor(float2(float2(first)) / 128.0f)));
    int2 start = first - page * 128;
    int places[4];
    for (int i_18 = 0; i_18 < 4; i_18++) { places[i_18] = -2; }
    int moving_places[4];
    for (int i_19 = 0; i_19 < 4; i_19++) { moving_places[i_19] = -2; }
    float sum = float(0.0f);
    float all_ = float(0.0f);
    for (int i = 0, i_end20 = 16; i < i_end20; i++) {
        int2 by = int2(i % 4, i / 4);
        float2 off = float2(float2(base + by - 1)) - middle;
        float2 w = max(float2(0.0f), 2.0f - abs(off));
        float a = w.x * w.y;
        if (a <= 0.0001f) {
            continue;
        }
        int2 at = start + by;
        int2 next = at / 128;
        int key = next.x + 2 * next.y;
        if (places[key] == (-2)) {
            places[key] = page_place(pages, page + next, level_, table);
            if (places[key] < 0) {
                return -1.0f;
            }
        }
        float z = stored(pages, at - next * 128, places[key], picture);
        if (z < 0.0f) {
            return -1.0f;
        }
        sum += step(depth + dot(slope, off * l.w), z) * a;
        all_ += a;
    }
    return select(-1.0f, sum / max(all_, 0.0001f), all_ > 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float visible(S8_Pages pages, float3 place, float3 n, float distance_, float footprint, texture2d<float> picture, texture2d_array<float> table) {
    float long_ = length(n);
    float range = pages.range.y - pages.range.x;
    if ((((pages.range.w < 0.5f) || (!are_finite(float4(place, footprint)))) || (!is_finite(long_))) || (!((long_ > 1e-7f) && (range > 0.0f)))) {
        return -1.0f;
    }
    float3 normal = n / long_;
    float3 q = as_light(pages, place);
    if ((q.z < pages.range.x) || (q.z > pages.range.y)) {
        return -1.0f;
    }
    int level_ = choose_level(pages, q.xy, distance_, footprint);
    if (level_ < 0) {
        return -1.0f;
    }
    float2 slope = surface_slope(pages, normal);
    float back = 1.0f - clamp(dot(normal, pages.sun.xyz), 0.0f, 1.0f);
    for (int i = level_, i_end21 = min(level_ + 3, 8); i < i_end21; i++) {
        float texel = level_of(pages, i).w;
        float3 p = as_light(pages, place + normal * (texel * pages.range.z * (0.35f + back)));
        float lit = filtered(pages, p.xy, (pages.range.y - p.z) / range - 0.25f * texel / range, slope, i, picture, table);
        if (lit >= 0.0f) {
            return lit;
        }
    }
    return -1.0f;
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
    float total = 0.0f;
    float4 all_ = float4(0.0f);
    float all_total = 0.0f;
    for (int i = 0, i_end22 = 8; i < i_end22; i++) {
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

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S4_Lit grid_light_buf4_res(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float4 from_probes = bounced_buf3_res(lamps, light_map, place, n);
    S4_Lit lit = S4_Lit{from_probes.xyz * bounce, float3(0.0f), from_probes.w};
    float3 cell = floor((place - lamps[21].xyz) * lamps[21].w);
    if (!inside_grid(cell, lamps[22].xyz)) {
        return lit;
    }
    int width = int(lamps[22].w);
    float4 head = number(light_map, width, cell_number(cell, lamps[22].xyz));
    float power = mix(8.0f, 256.0f, (1.0f - rough) * (1.0f - rough));
    for (int i = 0, i_end23 = int(head.y); i < i_end23; i++) {
        S4_GridLamp lamp = grid_lamp_buf2_res(lamps, light_map, width, int(head.x) + i * 2, place, n, false, 6);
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
    {
        return false;
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 simple_light_buf6_res(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place, float3 n, float3 eye, float shine) {
    if (has_grid_buf5_res(lamps)) {
        S4_Lit lit = grid_light_buf4_res(lamps, light_map, place, n, eye, 0.5f, 1.0f);
        return lit.diffuse + lit.shine * shine;
    }
    float3 c = float3(0.0f);
    if (lamps[0].w > 0.5f) {
        float2 uv = map_uv_buf1_res(lamps, place.xz);
        float3 m = light_map.sample(light_sampler, uv, level(0.0f)).xyz * (lamps[1].y * map_fade(uv));
        c = m * (0.4f + 0.3f * max(n.y, 0.0f));
        if (shine > 0.6f) {
            float4 clouds_var = lamps[2];
            float wave = sin(place.x * 3.1f + clouds_var.x * 9.0f) * sin(place.z * 2.7f - clouds_var.y * 7.0f) + 0.6f * sin((place.x + place.z) * 4.7f - clouds_var.x * 13.0f);
            c = c + m * (shine * (0.25f + 0.35f * wave * wave));
        }
    }
    for (int i = 0, i_end24 = min(int(lamps[1].x), 8); i < i_end24; i++) {
        S4_Near lamp = near_lamp_buf0_res(lamps, i, place);
        float part = (max(dot(n, lamp.way), 0.0f) - 0.5f) * 0.6f;
        c = c + lamps[13 + i].xyz * (lamp.fade * (part + powr(max(dot(n, normalize(lamp.way + eye)), 0.0f), 40.0f) * shine));
    }
    return max(c, float3(0.0f));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 box_light_buf0(constant float4* boxes, texture2d<float> probes, int box, float3 place, float3 n) {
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
    for (int i = 0, i_end18 = 4; i < i_end18; i++) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 boxes_light_buf1(constant float4* boxes, texture2d<float> probes, float3 place, float3 n) {
    float3 sum = float3(0.0f);
    float rest = float(1.0f);
    for (int box = 0, box_end19 = clamp(int(boxes[2].w), 1, 3); box < box_end19; box++) {
        if (rest <= 0.0f) {
            break;
        }
        float4 c = box_light_buf0(boxes, probes, box, place, n);
        sum = sum + rest * c.w * c.xyz;
        rest = rest * (1.0f - c.w);
    }
    return sum;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S4_Near near_lamp_buf2(constant float4* lamps, int i, float3 place) {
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
    return S4_Near{way, fade, sqrt(square)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 map_uv_buf3(constant float4* lamps, float2 place) {
    float2 uv = (place - lamps[0].xy) * lamps[0].z;
    return float2(uv.x, select(uv.y, 1.0f - uv.y, lamps[1].z > 0.5f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S4_GridLamp grid_lamp_buf4(constant float4* lamps, texture2d<float> light_map, int width, int at, float3 place, float3 n, bool inside, int taps) {
    S4_GridLamp lamp = S4_GridLamp{float3(0.0f), n, 0.0f, 1.0f};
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

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 bounced_buf5(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n) {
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
    for (int i = 0, i_end20 = 8; i < i_end20; i++) {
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

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S4_Lit grid_light_buf6(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float4 from_probes = bounced_buf5(lamps, light_map, place, n);
    S4_Lit lit = S4_Lit{from_probes.xyz * bounce, float3(0.0f), from_probes.w};
    float3 cell = floor((place - lamps[21].xyz) * lamps[21].w);
    if (!inside_grid(cell, lamps[22].xyz)) {
        return lit;
    }
    int width = int(lamps[22].w);
    float4 head = number(light_map, width, cell_number(cell, lamps[22].xyz));
    float power = mix(8.0f, 256.0f, (1.0f - rough) * (1.0f - rough));
    for (int i = 0, i_end21 = int(head.y); i < i_end21; i++) {
        S4_GridLamp lamp = grid_lamp_buf4(lamps, light_map, width, int(head.x) + i * 2, place, n, false, 6);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool has_grid_buf7(constant float4* lamps) {
    return lamps[22].x > 0.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 simple_light_buf8(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place, float3 n, float3 eye, float shine) {
    if (has_grid_buf7(lamps)) {
        S4_Lit lit = grid_light_buf6(lamps, light_map, place, n, eye, 0.5f, 1.0f);
        return lit.diffuse + lit.shine * shine;
    }
    float3 c = float3(0.0f);
    if (lamps[0].w > 0.5f) {
        float2 uv = map_uv_buf3(lamps, place.xz);
        float3 m = light_map.sample(light_sampler, uv, level(0.0f)).xyz * (lamps[1].y * map_fade(uv));
        c = m * (0.4f + 0.3f * max(n.y, 0.0f));
        if (shine > 0.6f) {
            float4 clouds_var = lamps[2];
            float wave = sin(place.x * 3.1f + clouds_var.x * 9.0f) * sin(place.z * 2.7f - clouds_var.y * 7.0f) + 0.6f * sin((place.x + place.z) * 4.7f - clouds_var.x * 13.0f);
            c = c + m * (shine * (0.25f + 0.35f * wave * wave));
        }
    }
    for (int i = 0, i_end22 = min(int(lamps[1].x), 8); i < i_end22; i++) {
        S4_Near lamp = near_lamp_buf2(lamps, i, place);
        float part = (max(dot(n, lamp.way), 0.0f) - 0.5f) * 0.6f;
        c = c + lamps[13 + i].xyz * (lamp.fade * (part + powr(max(dot(n, normalize(lamp.way + eye)), 0.0f), 40.0f) * shine));
    }
    return max(c, float3(0.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float cloud_shade_buf9(constant float4* lamps, float3 place) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 shaded_buf10(Ground g, Corner corner, Terrain terrain, S7_Frame frame, constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float shadow, texture2d<float> seen, sampler seen_sampler, Baked baked, constant float4* boxes, texture2d<float> probes) {
    float3 place = corner.place;
    float3 base = g.colour * g.colour;
    float3 way = normalize(frame.sun.xyz);
    float3 to_eye = frame.eye.xyz - place;
    float3 eye = normalize(to_eye);
    float facing = max(dot(g.n, way), 0.0f);
    float lit = shadow;
    lit = lit * cloud_shade_buf9(lamps, place);
    float3 sun = decode(frame.sun_colour.xyz) * frame.sun.w;
    float3 around = mix(decode(frame.ground.xyz), decode(frame.sky.xyz), g.n.y * 0.5f + 0.5f);
    float3 c = float3(0.0f);
    if (terrain.material.x > 0.5f) {
        c = material_light(base, g.n, way, eye, sun, around, lit, g.rough, g.open) + base * 0.96f * simple_light_buf8(lamps, light_map, light_sampler, place, g.n, eye, 0.0f);
    } else {
        float shine = powr(max(dot(g.n, normalize(way + eye)), 0.0f), 40.0f) * g.shine;
        float rim = powr(1.0f - max(dot(g.n, eye), 0.0f), 3.0f) * 0.25f;
        c = base * (around * (1.0f + rim) + sun * facing * lit + simple_light_buf8(lamps, light_map, light_sampler, place, g.n, eye, terrain.mode.x)) + sun * shine * lit;
    }
    {
        c = c + base * boxes_light_buf1(boxes, probes, place, g.n);
    }
    c = fogged(c, decode(frame.fog.xyz), frame.fog.w, length(to_eye));
    float3 out = encode(tone(c, frame.sky.w > 0.5f));
    if (terrain.mode.w <= 0.5f) {
        return float4(out, 1.0f);
    }
    return float4(under_fog(terrain, place.xz, corner.position.xy, out, seen, seen_sampler), 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S7_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> probes [[texture(8)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain);
    S9_SunPlace at = sun_place(frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, frame.sun.xyz) > 0.0f) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    return shaded_buf10(g, corner, terrain, frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, baked, boxes, probes);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int choose_level(S8_Pages pages, float2 q, float distance_, float footprint) {
    if (((!are_finite(float4(q, distance_, footprint))) || (distance_ < 0.0f)) || (footprint < 0.0f)) {
        return -1;
    }
    float wanted = min(footprint, largest_texel(distance_));
    int first = -1;
    int best = -1;
    for (int i = 0, i_end23 = 8; i < i_end23; i++) {
        float4 l = level_of(pages, i);
        if (is_inside(floor(q / l.z) - l.xy, 1.0f)) {
            if (first < 0) {
                first = i;
            }
            if (l.w <= wanted) {
                best = i;
            }
        }
    }
    return select(best, first, best < 0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float filtered(S8_Pages pages, float2 q, float depth, float2 slope, int level_, texture2d<float> picture, texture2d_array<float> table) {
    if (((pages.source.w == 1.0f) != false) || (pages.source.w != floor(pages.source.w))) {
        return -1.0f;
    }
    float4 l = level_of(pages, level_);
    if ((!is_inside(floor(q / l.z) - l.xy, 1.0f)) || (!((depth >= 0.0f) && (depth <= 1.0f)))) {
        return -1.0f;
    }
    float2 middle = q / l.w - 0.5f;
    if (!((abs(middle.x) <= 4194300.0f) && (abs(middle.y) <= 4194300.0f))) {
        return -1.0f;
    }
    int2 base = int2(int2(floor(middle)));
    int2 first = base - 1;
    int2 page = int2(int2(floor(float2(float2(first)) / 128.0f)));
    int2 start = first - page * 128;
    int places[4];
    for (int i_24 = 0; i_24 < 4; i_24++) { places[i_24] = -2; }
    int moving_places[4];
    for (int i_25 = 0; i_25 < 4; i_25++) { moving_places[i_25] = -2; }
    float sum = float(0.0f);
    float all_ = float(0.0f);
    for (int i = 0, i_end26 = 16; i < i_end26; i++) {
        int2 by = int2(i % 4, i / 4);
        float2 off = float2(float2(base + by - 1)) - middle;
        float2 w = max(float2(0.0f), 2.0f - abs(off));
        float a = w.x * w.y;
        if (a <= 0.0001f) {
            continue;
        }
        int2 at = start + by;
        int2 next = at / 128;
        int key = next.x + 2 * next.y;
        if (places[key] == (-2)) {
            places[key] = page_place(pages, page + next, level_, table);
            if (places[key] < 0) {
                return -1.0f;
            }
        }
        float z = stored(pages, at - next * 128, places[key], picture);
        if (z < 0.0f) {
            return -1.0f;
        }
        sum += step(depth + dot(slope, off * l.w), z) * a;
        all_ += a;
    }
    return select(-1.0f, sum / max(all_, 0.0001f), all_ > 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float visible(S8_Pages pages, float3 place, float3 n, float distance_, float footprint, texture2d<float> picture, texture2d_array<float> table) {
    float long_ = length(n);
    float range = pages.range.y - pages.range.x;
    if ((((pages.range.w < 0.5f) || (!are_finite(float4(place, footprint)))) || (!is_finite(long_))) || (!((long_ > 1e-7f) && (range > 0.0f)))) {
        return -1.0f;
    }
    float3 normal = n / long_;
    float3 q = as_light(pages, place);
    if ((q.z < pages.range.x) || (q.z > pages.range.y)) {
        return -1.0f;
    }
    int level_ = choose_level(pages, q.xy, distance_, footprint);
    if (level_ < 0) {
        return -1.0f;
    }
    float2 slope = surface_slope(pages, normal);
    float back = 1.0f - clamp(dot(normal, pages.sun.xyz), 0.0f, 1.0f);
    for (int i = level_, i_end27 = min(level_ + 3, 8); i < i_end27; i++) {
        float texel = level_of(pages, i).w;
        float3 p = as_light(pages, place + normal * (texel * pages.range.z * (0.35f + back)));
        float lit = filtered(pages, p.xy, (pages.range.y - p.z) / range - 0.25f * texel / range, slope, i, picture, table);
        if (lit >= 0.0f) {
            return lit;
        }
    }
    return -1.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 box_light_buf0_res(constant float4* boxes, texture2d<float> probes, int box, float3 place, float3 n) {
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
    for (int i = 0, i_end28 = 4; i < i_end28; i++) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 boxes_light_buf1_res(constant float4* boxes, texture2d<float> probes, float3 place, float3 n) {
    float3 sum = float3(0.0f);
    float rest = float(1.0f);
    for (int box = 0, box_end29 = clamp(int(boxes[2].w), 1, 3); box < box_end29; box++) {
        if (rest <= 0.0f) {
            break;
        }
        float4 c = box_light_buf0_res(boxes, probes, box, place, n);
        sum = sum + rest * c.w * c.xyz;
        rest = rest * (1.0f - c.w);
    }
    return sum;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S4_Near near_lamp_buf2_res(constant float4* lamps, int i, float3 place) {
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
    return S4_Near{way, fade, sqrt(square)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 map_uv_buf3_res(constant float4* lamps, float2 place) {
    float2 uv = (place - lamps[0].xy) * lamps[0].z;
    return float2(uv.x, select(uv.y, 1.0f - uv.y, lamps[1].z > 0.5f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S4_GridLamp grid_lamp_buf4_res(constant float4* lamps, texture2d<float> light_map, int width, int at, float3 place, float3 n, bool inside, int taps) {
    S4_GridLamp lamp = S4_GridLamp{float3(0.0f), n, 0.0f, 1.0f};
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

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 bounced_buf5_res(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n) {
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
    for (int i = 0, i_end30 = 8; i < i_end30; i++) {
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

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S4_Lit grid_light_buf6_res(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float4 from_probes = bounced_buf5_res(lamps, light_map, place, n);
    S4_Lit lit = S4_Lit{from_probes.xyz * bounce, float3(0.0f), from_probes.w};
    float3 cell = floor((place - lamps[21].xyz) * lamps[21].w);
    if (!inside_grid(cell, lamps[22].xyz)) {
        return lit;
    }
    int width = int(lamps[22].w);
    float4 head = number(light_map, width, cell_number(cell, lamps[22].xyz));
    float power = mix(8.0f, 256.0f, (1.0f - rough) * (1.0f - rough));
    for (int i = 0, i_end31 = int(head.y); i < i_end31; i++) {
        S4_GridLamp lamp = grid_lamp_buf4_res(lamps, light_map, width, int(head.x) + i * 2, place, n, false, 6);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool has_grid_buf7_res(constant float4* lamps) {
    return lamps[22].x > 0.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 simple_light_buf8_res(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place, float3 n, float3 eye, float shine) {
    if (has_grid_buf7_res(lamps)) {
        S4_Lit lit = grid_light_buf6_res(lamps, light_map, place, n, eye, 0.5f, 1.0f);
        return lit.diffuse + lit.shine * shine;
    }
    float3 c = float3(0.0f);
    if (lamps[0].w > 0.5f) {
        float2 uv = map_uv_buf3_res(lamps, place.xz);
        float3 m = light_map.sample(light_sampler, uv, level(0.0f)).xyz * (lamps[1].y * map_fade(uv));
        c = m * (0.4f + 0.3f * max(n.y, 0.0f));
        if (shine > 0.6f) {
            float4 clouds_var = lamps[2];
            float wave = sin(place.x * 3.1f + clouds_var.x * 9.0f) * sin(place.z * 2.7f - clouds_var.y * 7.0f) + 0.6f * sin((place.x + place.z) * 4.7f - clouds_var.x * 13.0f);
            c = c + m * (shine * (0.25f + 0.35f * wave * wave));
        }
    }
    for (int i = 0, i_end32 = min(int(lamps[1].x), 8); i < i_end32; i++) {
        S4_Near lamp = near_lamp_buf2_res(lamps, i, place);
        float part = (max(dot(n, lamp.way), 0.0f) - 0.5f) * 0.6f;
        c = c + lamps[13 + i].xyz * (lamp.fade * (part + powr(max(dot(n, normalize(lamp.way + eye)), 0.0f), 40.0f) * shine));
    }
    return max(c, float3(0.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float cloud_shade_buf9_res(constant float4* lamps, float3 place) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 shaded_buf10_res(Ground g, Corner corner, Terrain terrain, S7_Frame frame, constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float shadow, texture2d<float> seen, sampler seen_sampler, Baked baked, constant float4* boxes, texture2d<float> probes) {
    float3 place = corner.place;
    float3 base = g.colour * g.colour;
    float3 way = normalize(frame.sun.xyz);
    float3 to_eye = frame.eye.xyz - place;
    float3 eye = normalize(to_eye);
    float facing = max(dot(g.n, way), 0.0f);
    float lit = shadow;
    lit = lit * cloud_shade_buf9_res(lamps, place);
    float3 sun = decode(frame.sun_colour.xyz) * frame.sun.w;
    float3 around = mix(decode(frame.ground.xyz), decode(frame.sky.xyz), g.n.y * 0.5f + 0.5f);
    float3 c = float3(0.0f);
    if (terrain.material.x > 0.5f) {
        c = material_light(base, g.n, way, eye, sun, around, lit, g.rough, g.open) + base * 0.96f * simple_light_buf8_res(lamps, light_map, light_sampler, place, g.n, eye, 0.0f);
    } else {
        float shine = powr(max(dot(g.n, normalize(way + eye)), 0.0f), 40.0f) * g.shine;
        float rim = powr(1.0f - max(dot(g.n, eye), 0.0f), 3.0f) * 0.25f;
        c = base * (around * (1.0f + rim) + sun * facing * lit + simple_light_buf8_res(lamps, light_map, light_sampler, place, g.n, eye, terrain.mode.x)) + sun * shine * lit;
    }
    {
        c = c + base * boxes_light_buf1_res(boxes, probes, place, g.n);
    }
    c = fogged(c, decode(frame.fog.xyz), frame.fog.w, length(to_eye));
    float3 out = encode(tone(c, frame.sky.w > 0.5f));
    if (terrain.mode.w <= 0.5f) {
        return float4(out, 1.0f);
    }
    return float4(under_fog(terrain, place.xz, corner.position.xy, out, seen, seen_sampler), 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Ground ground(Corner corner, Terrain terrain, texture2d<float> weights, sampler weights_sampler, texture2d<float> layer0, texture2d<float> layer1, texture2d<float> layer2, texture2d<float> layer3, sampler layer_sampler, texture2d<float> cliff, sampler cliff_sampler) {
    float3 place = corner.place;
    Ground g = Ground{corner.colour, normalize(corner.n), terrain.material.y, 1.0f, terrain.mode.x};
    float3 slope_n = g.n;
    float patches = float(1.0f);
    float blur = float(0.0f);
    if ((terrain.mode.y > 0.5f)) {
        float4 w = float4(0.0f);
        {
            w = weights.sample(weights_sampler, place.xz / terrain.map.zw);
        }
        w = w / max(sum_of(w), 0.0001f);
        float2 p = place.xz;
        float2 dx = dfdx(p);
        float2 dy = dfdy(p);
        float4 m = terrain.metres;
        float4 c0 = float4(0.0f);
        float4 c1 = float4(0.0f);
        float4 c2 = float4(0.0f);
        float4 c3 = float4(0.0f);
        if ((w.x > 0.002f)) {
            c0 = layer_colour(terrain, layer0, layer_sampler, 0, p / m.x, dx / m.x, dy / m.x) * float4(terrain.tints[0].xyz, 1.0f);
        }
        if ((w.y > 0.002f)) {
            c1 = layer_colour(terrain, layer1, layer_sampler, 1, p / m.y, dx / m.y, dy / m.y) * float4(terrain.tints[1].xyz, 1.0f);
        }
        if ((w.z > 0.002f)) {
            c2 = layer_colour(terrain, layer2, layer_sampler, 2, p / m.z, dx / m.z, dy / m.z) * float4(terrain.tints[2].xyz, 1.0f);
        }
        if ((w.w > 0.002f)) {
            c3 = layer_colour(terrain, layer3, layer_sampler, 3, p / m.w, dx / m.w, dy / m.w) * float4(terrain.tints[3].xyz, 1.0f);
        }
        float4 open = float4(c0.w, c1.w, c2.w, c3.w);
        float3 s = w.x * c0.xyz + w.y * c1.xyz + w.z * c2.xyz + w.w * c3.xyz;
        bool is_material = (terrain.material.x > 0.5f) && (terrain.material.w > 0.5f);
        float steep = smoothstep(terrain.cliff.z, terrain.cliff.w, 1.0f - abs(slope_n.y));
        float3 q = place / terrain.cliff.x;
        float3 qx = dfdx(q);
        float3 qy = dfdy(q);
        if (steep > 0.002f) {
            float3 a = abs(slope_n);
            float4 c = float4(0.0f);
            {
                if (a.y > max(a.x, a.z)) {
                    c = cliff.sample(cliff_sampler, q.xz, gradient2d(qx.xz, qy.xz));
                } else if (a.x > a.z) {
                    c = cliff.sample(cliff_sampler, q.zy, gradient2d(qx.zy, qy.zy));
                } else {
                    c = cliff.sample(cliff_sampler, q.xy, gradient2d(qx.xy, qy.xy));
                }
            }
            s = mix(s, c.xyz * terrain.cliff_tint.xyz, steep);
        }
        g.colour = mix(g.colour, s * patches, terrain.cliff.y);
    }
    if ((terrain.mode.y < 0.5f)) {
        float small = grains(place + float3(17.0f, 3.0f, 29.0f), 4.0f);
        float detail = grains(place, 0.7f) * 0.12f + small * 0.18f;
        g.colour = g.colour * (1.0f + detail);
    }
    if (terrain.cover.x > 0.5f) {
        float edge = float(0.0f);
        {
            edge = grains(place, 1.3f) * 0.35f + grains(place + float3(5.0f, 0.0f, 9.0f), 5.0f) * 0.15f;
        }
        float over = corner.cover.z + edge * 0.6f;
        float snow_by_level = smoothstep(0.0f, 0.12f, terrain.cover_level.x) * (0.18f * smoothstep(-0.17f, 0.03f, over) + 0.82f * smoothstep(-0.055f, 0.065f, over));
        float snow_by_cells = smoothstep(0.04f, 0.42f, corner.cover.x + edge * min(corner.cover.x * 4.0f, 1.0f));
        float snow = select(snow_by_cells, snow_by_level, terrain.cover_level.z > 0.0f) * (1.0f - smoothstep(terrain.cover.w, terrain.cover.w + 0.2f, 1.0f - slope_n.y));
        float ice = smoothstep(0.05f, 0.45f, corner.cover.y);
        g.colour = mix(mix(g.colour, terrain.snow.xyz * (1.0f + edge * 0.12f), snow), terrain.ice.xyz * (1.0f + edge * 0.2f), ice);
        g.n = normalize(mix(normalize(mix(g.n, slope_n, snow * 0.6f)), float3(0.0f, 1.0f, 0.0f), ice));
        g.shine = mix(mix(g.shine, terrain.snow.w, snow), terrain.ice.w, ice);
    }
    g.colour = g.colour + corner.change;
    return g;
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S7_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> weights [[texture(4)]], sampler weights_sampler [[sampler(4)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> cliff [[texture(13)]], sampler cliff_sampler [[sampler(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, weights, weights_sampler, layer0, layer1, layer2, layer3, layer_sampler, cliff, cliff_sampler);
    S9_SunPlace at = sun_place(frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, frame.sun.xyz) > 0.0f) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    return shaded_buf8(g, corner, terrain, frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_loose(Terrain terrain, int layer) {
    return true && (((int(terrain.material.z + 0.5f) >> layer) % 2) == 1);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 three_sides(texture2d<float> picture, sampler picture_sampler, float3 q, float3 dx, float3 dy, float3 w) {
    return picture.sample(picture_sampler, q.zy, gradient2d(dx.zy, dy.zy)) * w.x + picture.sample(picture_sampler, q.xz, gradient2d(dx.xz, dy.xz)) * w.y + picture.sample(picture_sampler, q.xy, gradient2d(dx.xy, dy.xy)) * w.z;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Ground ground(Corner corner, Terrain terrain, texture2d<float> weights, sampler weights_sampler, texture2d<float> layer0, texture2d<float> layer1, texture2d<float> layer2, texture2d<float> layer3, sampler layer_sampler, texture2d<float> relief0, texture2d<float> relief1, texture2d<float> relief2, texture2d<float> relief3, sampler relief_sampler, texture2d<float> cliff, texture2d<float> cliff_relief, sampler cliff_sampler) {
    float3 place = corner.place;
    Ground g = Ground{corner.colour, normalize(corner.n), terrain.material.y, 1.0f, terrain.mode.x};
    float3 slope_n = g.n;
    float patches = float(1.0f);
    float blur = float(0.0f);
    if ((terrain.mode.y > 0.5f)) {
        float4 w = float4(0.0f);
        {
            w = weights.sample(weights_sampler, place.xz / terrain.map.zw);
        }
        w = w / max(sum_of(w), 0.0001f);
        float2 p = place.xz;
        float2 dx = dfdx(p);
        float2 dy = dfdy(p);
        float4 m = terrain.metres;
        float4 c0 = float4(0.0f);
        float4 c1 = float4(0.0f);
        float4 c2 = float4(0.0f);
        float4 c3 = float4(0.0f);
        if ((w.x > 0.002f)) {
            c0 = layer_colour(terrain, layer0, layer_sampler, 0, p / m.x, dx / m.x, dy / m.x) * float4(terrain.tints[0].xyz, 1.0f);
        }
        if ((w.y > 0.002f)) {
            c1 = layer_colour(terrain, layer1, layer_sampler, 1, p / m.y, dx / m.y, dy / m.y) * float4(terrain.tints[1].xyz, 1.0f);
        }
        if ((w.z > 0.002f)) {
            c2 = layer_colour(terrain, layer2, layer_sampler, 2, p / m.z, dx / m.z, dy / m.z) * float4(terrain.tints[2].xyz, 1.0f);
        }
        if ((w.w > 0.002f)) {
            c3 = layer_colour(terrain, layer3, layer_sampler, 3, p / m.w, dx / m.w, dy / m.w) * float4(terrain.tints[3].xyz, 1.0f);
        }
        float4 open = float4(c0.w, c1.w, c2.w, c3.w);
        float3 s = w.x * c0.xyz + w.y * c1.xyz + w.z * c2.xyz + w.w * c3.xyz;
        bool is_material = (terrain.material.x > 0.5f) && (terrain.material.w > 0.5f);
        if (((terrain.mode.z > 0.5f) || is_material)) {
            float4 r0 = float4(0.0f);
            float4 r1 = float4(0.0f);
            float4 r2 = float4(0.0f);
            float4 r3 = float4(0.0f);
            if (w.x > 0.002f) {
                r0 = layer_relief(terrain, relief0, relief_sampler, 0, p / m.x, dx / m.x, dy / m.x);
            }
            {
                if (w.y > 0.002f) {
                    r1 = layer_relief(terrain, relief1, relief_sampler, 1, p / m.y, dx / m.y, dy / m.y);
                }
                if (w.z > 0.002f) {
                    r2 = layer_relief(terrain, relief2, relief_sampler, 2, p / m.z, dx / m.z, dy / m.z);
                }
                if (w.w > 0.002f) {
                    r3 = layer_relief(terrain, relief3, relief_sampler, 3, p / m.w, dx / m.w, dy / m.w);
                }
            }
            float4 strength = float4(terrain.tints[0].w, terrain.tints[1].w, terrain.tints[2].w, terrain.tints[3].w);
            if (terrain.mode.z > 0.5f) {
                float4 part = w * step(float4(0.002f), w);
                float3 way = part.x * mixed_relief(strength.x, r0) + part.y * mixed_relief(strength.y, r1) + part.z * mixed_relief(strength.z, r2) + part.w * mixed_relief(strength.w, r3);
                g.n = flat_relief(g.n, normalize(way + float3(0.0f, 0.0f, 0.001f)));
            }
            if (is_material) {
                g.open = dot(w, open);
                g.rough = dot(w, mix(float4(terrain.material.y), float4(r0.w, r1.w, r2.w, r3.w), strength));
            }
        }
        float steep = smoothstep(terrain.cliff.z, terrain.cliff.w, 1.0f - abs(slope_n.y));
        float3 q = place / terrain.cliff.x;
        float3 qx = dfdx(q);
        float3 qy = dfdy(q);
        if (steep > 0.002f) {
            float3 a = abs(slope_n);
            float4 c = float4(0.0f);
            {
                float3 power = a * a * a * a;
                float3 side = power / (power.x + power.y + power.z);
                c = three_sides(cliff, cliff_sampler, q, qx, qy, side);
                float rough = terrain.material.y;
                if (terrain.cliff_tint.w > 0.5f) {
                    float4 tx = cliff_relief.sample(cliff_sampler, q.zy, gradient2d(qx.zy, qy.zy));
                    float4 ty = cliff_relief.sample(cliff_sampler, q.xz, gradient2d(qx.xz, qy.xz));
                    float4 tz = cliff_relief.sample(cliff_sampler, q.xy, gradient2d(qx.xy, qy.xy));
                    float3 bent = float3(0.0f, tx.y * 2.0f - 1.0f, tx.x * 2.0f - 1.0f) * side.x + float3(ty.x * 2.0f - 1.0f, 0.0f, ty.y * 2.0f - 1.0f) * side.y + float3(tz.x * 2.0f - 1.0f, tz.y * 2.0f - 1.0f, 0.0f) * side.z;
                    g.n = normalize(mix(g.n, normalize(bent + slope_n), steep));
                    rough = tx.w * side.x + ty.w * side.y + tz.w * side.z;
                }
                if (is_material) {
                    g.open = mix(g.open, c.w, steep);
                    g.rough = mix(g.rough, rough, steep);
                }
            }
            s = mix(s, c.xyz * terrain.cliff_tint.xyz, steep);
        }
        g.colour = mix(g.colour, s * patches, terrain.cliff.y);
    }
    if ((terrain.mode.y < 0.5f)) {
        float small = grains(place + float3(17.0f, 3.0f, 29.0f), 4.0f);
        float detail = grains(place, 0.7f) * 0.12f + small * 0.18f;
        {
            detail += grains(place + float3(7.0f, 19.0f, 11.0f), 12.0f) * 0.1f;
            float3 px = dfdx(place);
            float3 py = dfdy(place);
            float3 rx = cross(py, g.n);
            float det = dot(px, rx);
            float3 up = (dfdx(small) * rx + dfdy(small) * cross(g.n, px)) * sign(det) / max(abs(det), 1e-6f) * 0.016f;
            g.n = normalize(g.n - up / max(1.0f, length(up) / 0.1f));
        }
        g.colour = g.colour * (1.0f + detail);
    }
    if (terrain.cover.x > 0.5f) {
        float edge = float(0.0f);
        {
            edge = grains(place, 1.3f) * 0.35f + grains(place + float3(5.0f, 0.0f, 9.0f), 5.0f) * 0.15f;
        }
        float over = corner.cover.z + edge * 0.6f;
        float snow_by_level = smoothstep(0.0f, 0.12f, terrain.cover_level.x) * (0.18f * smoothstep(-0.17f, 0.03f, over) + 0.82f * smoothstep(-0.055f, 0.065f, over));
        float snow_by_cells = smoothstep(0.04f, 0.42f, corner.cover.x + edge * min(corner.cover.x * 4.0f, 1.0f));
        float snow = select(snow_by_cells, snow_by_level, terrain.cover_level.z > 0.0f) * (1.0f - smoothstep(terrain.cover.w, terrain.cover.w + 0.2f, 1.0f - slope_n.y));
        float ice = smoothstep(0.05f, 0.45f, corner.cover.y);
        g.colour = mix(mix(g.colour, terrain.snow.xyz * (1.0f + edge * 0.12f), snow), terrain.ice.xyz * (1.0f + edge * 0.2f), ice);
        g.n = normalize(mix(normalize(mix(g.n, slope_n, snow * 0.6f)), float3(0.0f, 1.0f, 0.0f), ice));
        g.shine = mix(mix(g.shine, terrain.snow.w, snow), terrain.ice.w, ice);
    }
    g.colour = g.colour + corner.change;
    return g;
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S7_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> weights [[texture(4)]], sampler weights_sampler [[sampler(4)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> relief0 [[texture(9)]], texture2d<float> relief1 [[texture(10)]], texture2d<float> relief2 [[texture(11)]], texture2d<float> relief3 [[texture(12)]], sampler relief_sampler [[sampler(9)]], texture2d<float> cliff [[texture(13)]], texture2d<float> cliff_relief [[texture(14)]], sampler cliff_sampler [[sampler(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, weights, weights_sampler, layer0, layer1, layer2, layer3, layer_sampler, relief0, relief1, relief2, relief3, relief_sampler, cliff, cliff_relief, cliff_sampler);
    S9_SunPlace at = sun_place(frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, frame.sun.xyz) > 0.0f) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    return shaded_buf8(g, corner, terrain, frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 relief(Terrain terrain, texture2d<float> picture, sampler picture_sampler, int layer, float2 uv, float2 dx, float2 dy) {
    float4 t = float4(0.0f);
    {
        float scale = terrain.blend.w;
        float2 at = float2(float(layer % 2), float(layer / 2)) * 0.5f + (0.5f - scale) * 0.5f + fract(uv) * scale;
        t = picture.sample(picture_sampler, at, gradient2d(dx * scale, dy * scale));
    }
    return float4(t.xyz * 2.0f - 1.0f, t.w);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Ground ground(Corner corner, Terrain terrain, texture2d<float> weights, sampler weights_sampler, texture2d<float> layer0, texture2d<float> layer1, texture2d<float> layer2, texture2d<float> layer3, sampler layer_sampler, texture2d<float> relief0, sampler relief_sampler, texture2d<float> cliff, texture2d<float> cliff_relief, sampler cliff_sampler) {
    float3 place = corner.place;
    Ground g = Ground{corner.colour, normalize(corner.n), terrain.material.y, 1.0f, terrain.mode.x};
    float3 slope_n = g.n;
    float patches = float(1.0f);
    float blur = float(0.0f);
    if ((terrain.mode.y > 0.5f)) {
        float4 w = float4(0.0f);
        {
            w = weights.sample(weights_sampler, place.xz / terrain.map.zw);
        }
        w = w / max(sum_of(w), 0.0001f);
        float2 p = place.xz;
        float2 dx = dfdx(p);
        float2 dy = dfdy(p);
        float4 m = terrain.metres;
        float4 c0 = float4(0.0f);
        float4 c1 = float4(0.0f);
        float4 c2 = float4(0.0f);
        float4 c3 = float4(0.0f);
        if ((w.x > 0.002f)) {
            c0 = layer_colour(terrain, layer0, layer_sampler, 0, p / m.x, dx / m.x, dy / m.x) * float4(terrain.tints[0].xyz, 1.0f);
        }
        if ((w.y > 0.002f)) {
            c1 = layer_colour(terrain, layer1, layer_sampler, 1, p / m.y, dx / m.y, dy / m.y) * float4(terrain.tints[1].xyz, 1.0f);
        }
        if ((w.z > 0.002f)) {
            c2 = layer_colour(terrain, layer2, layer_sampler, 2, p / m.z, dx / m.z, dy / m.z) * float4(terrain.tints[2].xyz, 1.0f);
        }
        if ((w.w > 0.002f)) {
            c3 = layer_colour(terrain, layer3, layer_sampler, 3, p / m.w, dx / m.w, dy / m.w) * float4(terrain.tints[3].xyz, 1.0f);
        }
        float4 open = float4(c0.w, c1.w, c2.w, c3.w);
        float3 s = w.x * c0.xyz + w.y * c1.xyz + w.z * c2.xyz + w.w * c3.xyz;
        bool is_material = (terrain.material.x > 0.5f) && (terrain.material.w > 0.5f);
        if (((terrain.mode.z > 0.5f) || is_material)) {
            float4 r0 = float4(0.0f);
            float4 r1 = float4(0.0f);
            float4 r2 = float4(0.0f);
            float4 r3 = float4(0.0f);
            if (w.x > 0.002f) {
                r0 = layer_relief(terrain, relief0, relief_sampler, 0, p / m.x, dx / m.x, dy / m.x);
            }
            {
                if (w.y > 0.002f) {
                    r1 = layer_relief(terrain, relief0, relief_sampler, 1, p / m.y, dx / m.y, dy / m.y);
                }
                if (w.z > 0.002f) {
                    r2 = layer_relief(terrain, relief0, relief_sampler, 2, p / m.z, dx / m.z, dy / m.z);
                }
                if (w.w > 0.002f) {
                    r3 = layer_relief(terrain, relief0, relief_sampler, 3, p / m.w, dx / m.w, dy / m.w);
                }
            }
            float4 strength = float4(terrain.tints[0].w, terrain.tints[1].w, terrain.tints[2].w, terrain.tints[3].w);
            if (terrain.mode.z > 0.5f) {
                float4 part = w * step(float4(0.002f), w);
                float3 way = part.x * mixed_relief(strength.x, r0) + part.y * mixed_relief(strength.y, r1) + part.z * mixed_relief(strength.z, r2) + part.w * mixed_relief(strength.w, r3);
                g.n = flat_relief(g.n, normalize(way + float3(0.0f, 0.0f, 0.001f)));
            }
            if (is_material) {
                g.open = dot(w, open);
                g.rough = dot(w, mix(float4(terrain.material.y), float4(r0.w, r1.w, r2.w, r3.w), strength));
            }
        }
        float steep = smoothstep(terrain.cliff.z, terrain.cliff.w, 1.0f - abs(slope_n.y));
        float3 q = place / terrain.cliff.x;
        float3 qx = dfdx(q);
        float3 qy = dfdy(q);
        if (steep > 0.002f) {
            float3 a = abs(slope_n);
            float4 c = float4(0.0f);
            {
                float3 power = a * a * a * a;
                float3 side = power / (power.x + power.y + power.z);
                c = three_sides(cliff, cliff_sampler, q, qx, qy, side);
                float rough = terrain.material.y;
                if (terrain.cliff_tint.w > 0.5f) {
                    float4 tx = cliff_relief.sample(cliff_sampler, q.zy, gradient2d(qx.zy, qy.zy));
                    float4 ty = cliff_relief.sample(cliff_sampler, q.xz, gradient2d(qx.xz, qy.xz));
                    float4 tz = cliff_relief.sample(cliff_sampler, q.xy, gradient2d(qx.xy, qy.xy));
                    float3 bent = float3(0.0f, tx.y * 2.0f - 1.0f, tx.x * 2.0f - 1.0f) * side.x + float3(ty.x * 2.0f - 1.0f, 0.0f, ty.y * 2.0f - 1.0f) * side.y + float3(tz.x * 2.0f - 1.0f, tz.y * 2.0f - 1.0f, 0.0f) * side.z;
                    g.n = normalize(mix(g.n, normalize(bent + slope_n), steep));
                    rough = tx.w * side.x + ty.w * side.y + tz.w * side.z;
                }
                if (is_material) {
                    g.open = mix(g.open, c.w, steep);
                    g.rough = mix(g.rough, rough, steep);
                }
            }
            s = mix(s, c.xyz * terrain.cliff_tint.xyz, steep);
        }
        g.colour = mix(g.colour, s * patches, terrain.cliff.y);
    }
    if ((terrain.mode.y < 0.5f)) {
        float small = grains(place + float3(17.0f, 3.0f, 29.0f), 4.0f);
        float detail = grains(place, 0.7f) * 0.12f + small * 0.18f;
        {
            detail += grains(place + float3(7.0f, 19.0f, 11.0f), 12.0f) * 0.1f;
            float3 px = dfdx(place);
            float3 py = dfdy(place);
            float3 rx = cross(py, g.n);
            float det = dot(px, rx);
            float3 up = (dfdx(small) * rx + dfdy(small) * cross(g.n, px)) * sign(det) / max(abs(det), 1e-6f) * 0.016f;
            g.n = normalize(g.n - up / max(1.0f, length(up) / 0.1f));
        }
        g.colour = g.colour * (1.0f + detail);
    }
    if (terrain.cover.x > 0.5f) {
        float edge = float(0.0f);
        {
            edge = grains(place, 1.3f) * 0.35f + grains(place + float3(5.0f, 0.0f, 9.0f), 5.0f) * 0.15f;
        }
        float over = corner.cover.z + edge * 0.6f;
        float snow_by_level = smoothstep(0.0f, 0.12f, terrain.cover_level.x) * (0.18f * smoothstep(-0.17f, 0.03f, over) + 0.82f * smoothstep(-0.055f, 0.065f, over));
        float snow_by_cells = smoothstep(0.04f, 0.42f, corner.cover.x + edge * min(corner.cover.x * 4.0f, 1.0f));
        float snow = select(snow_by_cells, snow_by_level, terrain.cover_level.z > 0.0f) * (1.0f - smoothstep(terrain.cover.w, terrain.cover.w + 0.2f, 1.0f - slope_n.y));
        float ice = smoothstep(0.05f, 0.45f, corner.cover.y);
        g.colour = mix(mix(g.colour, terrain.snow.xyz * (1.0f + edge * 0.12f), snow), terrain.ice.xyz * (1.0f + edge * 0.2f), ice);
        g.n = normalize(mix(normalize(mix(g.n, slope_n, snow * 0.6f)), float3(0.0f, 1.0f, 0.0f), ice));
        g.shine = mix(mix(g.shine, terrain.snow.w, snow), terrain.ice.w, ice);
    }
    g.colour = g.colour + corner.change;
    return g;
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S7_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> weights [[texture(4)]], sampler weights_sampler [[sampler(4)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> relief0 [[texture(9)]], sampler relief_sampler [[sampler(9)]], texture2d<float> cliff [[texture(13)]], texture2d<float> cliff_relief [[texture(14)]], sampler cliff_sampler [[sampler(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, weights, weights_sampler, layer0, layer1, layer2, layer3, layer_sampler, relief0, relief_sampler, cliff, cliff_relief, cliff_sampler);
    S9_SunPlace at = sun_place(frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, frame.sun.xyz) > 0.0f) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    return shaded_buf8(g, corner, terrain, frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Ground ground(Corner corner, Terrain terrain, texture2d<float> cliff, texture2d<float> detail_normals, sampler linear_clamp) {
    float3 place = corner.place;
    Ground g = Ground{corner.colour, normalize(corner.n), terrain.material.y, 1.0f, terrain.mode.x};
    float3 slope_n = g.n;
    float patches = float(1.0f);
    float blur = float(0.0f);
    {
        float2 out = max(max(-place.xz, place.xz - terrain.map.zw), float2(0.0f));
        float far = clamp(max(out.x, out.y) * 0.5f, 0.0f, 1.0f);
        blur = far * 7.0f;
        float4 t = detail_normals.sample(linear_clamp, place.xz * terrain.detail.xy + terrain.detail.zw, bias(blur));
        float2 flat = t.xy * 2.0f - 1.0f;
        float to_edge = min(min(place.x, place.z), min(terrain.map.z - place.x, terrain.map.w - place.z));
        bool is_border = (g.n.y < 0.3f) && (to_edge < 0.02f);
        if (!is_border) {
            g.n = normalize(mix(normalize(float3(flat.x, sqrt(max(1.0f - dot(flat, flat), 0.0f)), flat.y)), g.n, far));
        }
        slope_n = g.n;
        patches = (1.0f + (t.w - 0.5f) * terrain.blend.y) * mix(1.0f, 0.55f + 0.9f * mix(t.z, 0.5f, far), terrain.blend.z);
        float rocks = smoothstep(terrain.cliff.z, terrain.cliff.w, 1.0f - g.n.y) * terrain.rock.w;
        g.colour = mix(g.colour, terrain.rock.xyz * (0.85f + 0.3f * t.w), rocks) * patches;
    }
    if (terrain.cover.x > 0.5f) {
        float edge = float(0.0f);
        float over = corner.cover.z + edge * 0.6f;
        float snow_by_level = smoothstep(0.0f, 0.12f, terrain.cover_level.x) * (0.18f * smoothstep(-0.17f, 0.03f, over) + 0.82f * smoothstep(-0.055f, 0.065f, over));
        float snow_by_cells = smoothstep(0.04f, 0.42f, corner.cover.x + edge * min(corner.cover.x * 4.0f, 1.0f));
        float snow = select(snow_by_cells, snow_by_level, terrain.cover_level.z > 0.0f) * (1.0f - smoothstep(terrain.cover.w, terrain.cover.w + 0.2f, 1.0f - slope_n.y));
        float ice = smoothstep(0.05f, 0.45f, corner.cover.y);
        g.colour = mix(mix(g.colour, terrain.snow.xyz * (1.0f + edge * 0.12f), snow), terrain.ice.xyz * (1.0f + edge * 0.2f), ice);
        g.n = normalize(mix(normalize(mix(g.n, slope_n, snow * 0.6f)), float3(0.0f, 1.0f, 0.0f), ice));
        g.shine = mix(mix(g.shine, terrain.snow.w, snow), terrain.ice.w, ice);
    }
    g.colour = g.colour + corner.change;
    return g;
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S7_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> cliff [[texture(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> detail_normals [[texture(16)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, cliff, detail_normals, linear_clamp);
    S9_SunPlace at = sun_place(frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, frame.sun.xyz) > 0.0f) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    return shaded_buf8(g, corner, terrain, frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Ground ground(Corner corner, Terrain terrain, texture2d<float> layer0, texture2d<float> layer1, texture2d<float> layer2, texture2d<float> layer3, sampler layer_sampler, texture2d<float> cliff, sampler cliff_sampler, texture2d<float> detail_normals, texture2d<float> detail_weights, sampler linear_clamp) {
    float3 place = corner.place;
    Ground g = Ground{corner.colour, normalize(corner.n), terrain.material.y, 1.0f, terrain.mode.x};
    float3 slope_n = g.n;
    float patches = float(1.0f);
    float blur = float(0.0f);
    {
        float2 out = max(max(-place.xz, place.xz - terrain.map.zw), float2(0.0f));
        float far = clamp(max(out.x, out.y) * 0.5f, 0.0f, 1.0f);
        blur = far * 7.0f;
        float4 t = detail_normals.sample(linear_clamp, place.xz * terrain.detail.xy + terrain.detail.zw, bias(blur));
        float2 flat = t.xy * 2.0f - 1.0f;
        float to_edge = min(min(place.x, place.z), min(terrain.map.z - place.x, terrain.map.w - place.z));
        bool is_border = (g.n.y < 0.3f) && (to_edge < 0.02f);
        if (!is_border) {
            g.n = normalize(mix(normalize(float3(flat.x, sqrt(max(1.0f - dot(flat, flat), 0.0f)), flat.y)), g.n, far));
        }
        slope_n = g.n;
        patches = (1.0f + (t.w - 0.5f) * terrain.blend.y) * mix(1.0f, 0.55f + 0.9f * mix(t.z, 0.5f, far), terrain.blend.z);
        float rocks = smoothstep(terrain.cliff.z, terrain.cliff.w, 1.0f - g.n.y) * terrain.rock.w;
        g.colour = mix(g.colour, terrain.rock.xyz * (0.85f + 0.3f * t.w), rocks) * patches;
    }
    if ((terrain.mode.y > 0.5f)) {
        float4 w = float4(0.0f);
        {
            w = detail_weights.sample(linear_clamp, place.xz * terrain.detail.xy + terrain.detail.zw, bias(blur));
        }
        w = w / max(sum_of(w), 0.0001f);
        float2 p = place.xz;
        float2 dx = dfdx(p);
        float2 dy = dfdy(p);
        float4 m = terrain.metres;
        float4 c0 = float4(0.0f);
        float4 c1 = float4(0.0f);
        float4 c2 = float4(0.0f);
        float4 c3 = float4(0.0f);
        {
            c0 = layer_colour(terrain, layer0, layer_sampler, 0, p / m.x, dx / m.x, dy / m.x) * float4(terrain.tints[0].xyz, 1.0f);
        }
        {
            c1 = layer_colour(terrain, layer1, layer_sampler, 1, p / m.y, dx / m.y, dy / m.y) * float4(terrain.tints[1].xyz, 1.0f);
        }
        {
            c2 = layer_colour(terrain, layer2, layer_sampler, 2, p / m.z, dx / m.z, dy / m.z) * float4(terrain.tints[2].xyz, 1.0f);
        }
        {
            c3 = layer_colour(terrain, layer3, layer_sampler, 3, p / m.w, dx / m.w, dy / m.w) * float4(terrain.tints[3].xyz, 1.0f);
        }
        float4 open = float4(c0.w, c1.w, c2.w, c3.w);
        {
            float3 third = float3(0.33f);
            float4 heights = w + terrain.blend.x * (float4(dot(c0.xyz, third), dot(c1.xyz, third), dot(c2.xyz, third), dot(c3.xyz, third)) - 0.5f);
            float least = max(max(heights.x, heights.y), max(heights.z, heights.w)) - 0.25f * (1.0f - 0.5f * terrain.blend.x);
            float4 on_top = max(heights - least, float4(0.0f)) * step(float4(0.002f), w);
            w = mix(w, on_top / max(sum_of(on_top), 0.0001f), terrain.blend.x);
        }
        float3 s = w.x * c0.xyz + w.y * c1.xyz + w.z * c2.xyz + w.w * c3.xyz;
        bool is_material = (terrain.material.x > 0.5f) && (terrain.material.w > 0.5f);
        float steep = smoothstep(terrain.cliff.z, terrain.cliff.w, 1.0f - abs(slope_n.y));
        float3 q = place / terrain.cliff.x;
        float3 qx = dfdx(q);
        float3 qy = dfdy(q);
        if (steep > 0.002f) {
            float3 a = abs(slope_n);
            float4 c = float4(0.0f);
            {
                if (a.y > max(a.x, a.z)) {
                    c = cliff.sample(cliff_sampler, q.xz, gradient2d(qx.xz, qy.xz));
                } else if (a.x > a.z) {
                    c = cliff.sample(cliff_sampler, q.zy, gradient2d(qx.zy, qy.zy));
                } else {
                    c = cliff.sample(cliff_sampler, q.xy, gradient2d(qx.xy, qy.xy));
                }
            }
            s = mix(s, c.xyz * terrain.cliff_tint.xyz, steep);
        }
        g.colour = mix(g.colour, s * patches, terrain.cliff.y);
    }
    if ((terrain.mode.y < 0.5f)) {
        float small = grains(place + float3(17.0f, 3.0f, 29.0f), 4.0f);
        float detail = grains(place, 0.7f) * 0.12f + small * 0.18f;
        g.colour = g.colour * (1.0f + detail);
    }
    if (terrain.cover.x > 0.5f) {
        float edge = float(0.0f);
        {
            edge = grains(place, 1.3f) * 0.35f + grains(place + float3(5.0f, 0.0f, 9.0f), 5.0f) * 0.15f;
        }
        float over = corner.cover.z + edge * 0.6f;
        float snow_by_level = smoothstep(0.0f, 0.12f, terrain.cover_level.x) * (0.18f * smoothstep(-0.17f, 0.03f, over) + 0.82f * smoothstep(-0.055f, 0.065f, over));
        float snow_by_cells = smoothstep(0.04f, 0.42f, corner.cover.x + edge * min(corner.cover.x * 4.0f, 1.0f));
        float snow = select(snow_by_cells, snow_by_level, terrain.cover_level.z > 0.0f) * (1.0f - smoothstep(terrain.cover.w, terrain.cover.w + 0.2f, 1.0f - slope_n.y));
        float ice = smoothstep(0.05f, 0.45f, corner.cover.y);
        g.colour = mix(mix(g.colour, terrain.snow.xyz * (1.0f + edge * 0.12f), snow), terrain.ice.xyz * (1.0f + edge * 0.2f), ice);
        g.n = normalize(mix(normalize(mix(g.n, slope_n, snow * 0.6f)), float3(0.0f, 1.0f, 0.0f), ice));
        g.shine = mix(mix(g.shine, terrain.snow.w, snow), terrain.ice.w, ice);
    }
    g.colour = g.colour + corner.change;
    return g;
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S7_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> cliff [[texture(13)]], sampler cliff_sampler [[sampler(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> detail_normals [[texture(16)]], texture2d<float> detail_weights [[texture(17)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, layer0, layer1, layer2, layer3, layer_sampler, cliff, cliff_sampler, detail_normals, detail_weights, linear_clamp);
    S9_SunPlace at = sun_place(frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, frame.sun.xyz) > 0.0f) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    return shaded_buf8(g, corner, terrain, frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Ground ground(Corner corner, Terrain terrain, texture2d<float> layer0, texture2d<float> layer1, texture2d<float> layer2, texture2d<float> layer3, sampler layer_sampler, texture2d<float> relief0, texture2d<float> relief1, texture2d<float> relief2, texture2d<float> relief3, sampler relief_sampler, texture2d<float> cliff, texture2d<float> cliff_relief, sampler cliff_sampler, texture2d<float> detail_normals, texture2d<float> detail_weights, sampler linear_clamp) {
    float3 place = corner.place;
    Ground g = Ground{corner.colour, normalize(corner.n), terrain.material.y, 1.0f, terrain.mode.x};
    float3 slope_n = g.n;
    float patches = float(1.0f);
    float blur = float(0.0f);
    {
        float2 out = max(max(-place.xz, place.xz - terrain.map.zw), float2(0.0f));
        float far = clamp(max(out.x, out.y) * 0.5f, 0.0f, 1.0f);
        blur = far * 7.0f;
        float4 t = detail_normals.sample(linear_clamp, place.xz * terrain.detail.xy + terrain.detail.zw, bias(blur));
        float2 flat = t.xy * 2.0f - 1.0f;
        float to_edge = min(min(place.x, place.z), min(terrain.map.z - place.x, terrain.map.w - place.z));
        bool is_border = (g.n.y < 0.3f) && (to_edge < 0.02f);
        if (!is_border) {
            g.n = normalize(mix(normalize(float3(flat.x, sqrt(max(1.0f - dot(flat, flat), 0.0f)), flat.y)), g.n, far));
        }
        slope_n = g.n;
        patches = (1.0f + (t.w - 0.5f) * terrain.blend.y) * mix(1.0f, 0.55f + 0.9f * mix(t.z, 0.5f, far), terrain.blend.z);
        float rocks = smoothstep(terrain.cliff.z, terrain.cliff.w, 1.0f - g.n.y) * terrain.rock.w;
        g.colour = mix(g.colour, terrain.rock.xyz * (0.85f + 0.3f * t.w), rocks) * patches;
    }
    if ((terrain.mode.y > 0.5f)) {
        float4 w = float4(0.0f);
        {
            w = detail_weights.sample(linear_clamp, place.xz * terrain.detail.xy + terrain.detail.zw, bias(blur));
        }
        w = w / max(sum_of(w), 0.0001f);
        float2 p = place.xz;
        float2 dx = dfdx(p);
        float2 dy = dfdy(p);
        float4 m = terrain.metres;
        float4 c0 = float4(0.0f);
        float4 c1 = float4(0.0f);
        float4 c2 = float4(0.0f);
        float4 c3 = float4(0.0f);
        {
            c0 = layer_colour(terrain, layer0, layer_sampler, 0, p / m.x, dx / m.x, dy / m.x) * float4(terrain.tints[0].xyz, 1.0f);
        }
        {
            c1 = layer_colour(terrain, layer1, layer_sampler, 1, p / m.y, dx / m.y, dy / m.y) * float4(terrain.tints[1].xyz, 1.0f);
        }
        {
            c2 = layer_colour(terrain, layer2, layer_sampler, 2, p / m.z, dx / m.z, dy / m.z) * float4(terrain.tints[2].xyz, 1.0f);
        }
        {
            c3 = layer_colour(terrain, layer3, layer_sampler, 3, p / m.w, dx / m.w, dy / m.w) * float4(terrain.tints[3].xyz, 1.0f);
        }
        float4 open = float4(c0.w, c1.w, c2.w, c3.w);
        {
            {
                float2 q = float2(0.8f * p.x - 0.6f * p.y, 0.6f * p.x + 0.8f * p.y) / 3.7f;
                float4 much = float4(select(0.35f, 0.0f, is_loose(terrain, 0)), select(0.35f, 0.0f, is_loose(terrain, 1)), select(0.35f, 0.0f, is_loose(terrain, 2)), select(0.35f, 0.0f, is_loose(terrain, 3)));
                c0 = mix(c0, layer0.sample(layer_sampler, q / m.x) * terrain.tints[0], much.x);
                c1 = mix(c1, layer1.sample(layer_sampler, q / m.y) * terrain.tints[1], much.y);
                c2 = mix(c2, layer2.sample(layer_sampler, q / m.z) * terrain.tints[2], much.z);
                c3 = mix(c3, layer3.sample(layer_sampler, q / m.w) * terrain.tints[3], much.w);
            }
            float3 third = float3(0.33f);
            float4 heights = w + terrain.blend.x * (float4(dot(c0.xyz, third), dot(c1.xyz, third), dot(c2.xyz, third), dot(c3.xyz, third)) - 0.5f);
            float least = max(max(heights.x, heights.y), max(heights.z, heights.w)) - 0.25f * (1.0f - 0.5f * terrain.blend.x);
            float4 on_top = max(heights - least, float4(0.0f)) * step(float4(0.002f), w);
            w = mix(w, on_top / max(sum_of(on_top), 0.0001f), terrain.blend.x);
        }
        float3 s = w.x * c0.xyz + w.y * c1.xyz + w.z * c2.xyz + w.w * c3.xyz;
        bool is_material = (terrain.material.x > 0.5f) && (terrain.material.w > 0.5f);
        if (((terrain.mode.z > 0.5f) || is_material)) {
            float4 r0 = float4(0.0f);
            float4 r1 = float4(0.0f);
            float4 r2 = float4(0.0f);
            float4 r3 = float4(0.0f);
            if (w.x > 0.002f) {
                r0 = layer_relief(terrain, relief0, relief_sampler, 0, p / m.x, dx / m.x, dy / m.x);
            }
            {
                if (w.y > 0.002f) {
                    r1 = layer_relief(terrain, relief1, relief_sampler, 1, p / m.y, dx / m.y, dy / m.y);
                }
                if (w.z > 0.002f) {
                    r2 = layer_relief(terrain, relief2, relief_sampler, 2, p / m.z, dx / m.z, dy / m.z);
                }
                if (w.w > 0.002f) {
                    r3 = layer_relief(terrain, relief3, relief_sampler, 3, p / m.w, dx / m.w, dy / m.w);
                }
            }
            float4 strength = float4(terrain.tints[0].w, terrain.tints[1].w, terrain.tints[2].w, terrain.tints[3].w);
            if (terrain.mode.z > 0.5f) {
                float4 part = w * step(float4(0.002f), w);
                float3 way = part.x * mixed_relief(strength.x, r0) + part.y * mixed_relief(strength.y, r1) + part.z * mixed_relief(strength.z, r2) + part.w * mixed_relief(strength.w, r3);
                g.n = flat_relief(g.n, normalize(way + float3(0.0f, 0.0f, 0.001f)));
            }
            if (is_material) {
                g.open = dot(w, open);
                g.rough = dot(w, mix(float4(terrain.material.y), float4(r0.w, r1.w, r2.w, r3.w), strength));
            }
        }
        float steep = smoothstep(terrain.cliff.z, terrain.cliff.w, 1.0f - abs(slope_n.y));
        float3 q = place / terrain.cliff.x;
        float3 qx = dfdx(q);
        float3 qy = dfdy(q);
        if (steep > 0.002f) {
            float3 a = abs(slope_n);
            float4 c = float4(0.0f);
            {
                float3 power = a * a * a * a;
                float3 side = power / (power.x + power.y + power.z);
                c = three_sides(cliff, cliff_sampler, q, qx, qy, side);
                float rough = terrain.material.y;
                if (terrain.cliff_tint.w > 0.5f) {
                    float4 tx = cliff_relief.sample(cliff_sampler, q.zy, gradient2d(qx.zy, qy.zy));
                    float4 ty = cliff_relief.sample(cliff_sampler, q.xz, gradient2d(qx.xz, qy.xz));
                    float4 tz = cliff_relief.sample(cliff_sampler, q.xy, gradient2d(qx.xy, qy.xy));
                    float3 bent = float3(0.0f, tx.y * 2.0f - 1.0f, tx.x * 2.0f - 1.0f) * side.x + float3(ty.x * 2.0f - 1.0f, 0.0f, ty.y * 2.0f - 1.0f) * side.y + float3(tz.x * 2.0f - 1.0f, tz.y * 2.0f - 1.0f, 0.0f) * side.z;
                    g.n = normalize(mix(g.n, normalize(bent + slope_n), steep));
                    rough = tx.w * side.x + ty.w * side.y + tz.w * side.z;
                }
                if (is_material) {
                    g.open = mix(g.open, c.w, steep);
                    g.rough = mix(g.rough, rough, steep);
                }
            }
            s = mix(s, c.xyz * terrain.cliff_tint.xyz, steep);
        }
        g.colour = mix(g.colour, s * patches, terrain.cliff.y);
    }
    if ((terrain.mode.y < 0.5f)) {
        float small = grains(place + float3(17.0f, 3.0f, 29.0f), 4.0f);
        float detail = grains(place, 0.7f) * 0.12f + small * 0.18f;
        {
            detail += grains(place + float3(7.0f, 19.0f, 11.0f), 12.0f) * 0.1f;
            float3 px = dfdx(place);
            float3 py = dfdy(place);
            float3 rx = cross(py, g.n);
            float det = dot(px, rx);
            float3 up = (dfdx(small) * rx + dfdy(small) * cross(g.n, px)) * sign(det) / max(abs(det), 1e-6f) * 0.016f;
            g.n = normalize(g.n - up / max(1.0f, length(up) / 0.1f));
        }
        g.colour = g.colour * (1.0f + detail);
    }
    if (terrain.cover.x > 0.5f) {
        float edge = float(0.0f);
        {
            edge = grains(place, 1.3f) * 0.35f + grains(place + float3(5.0f, 0.0f, 9.0f), 5.0f) * 0.15f;
        }
        float over = corner.cover.z + edge * 0.6f;
        float snow_by_level = smoothstep(0.0f, 0.12f, terrain.cover_level.x) * (0.18f * smoothstep(-0.17f, 0.03f, over) + 0.82f * smoothstep(-0.055f, 0.065f, over));
        float snow_by_cells = smoothstep(0.04f, 0.42f, corner.cover.x + edge * min(corner.cover.x * 4.0f, 1.0f));
        float snow = select(snow_by_cells, snow_by_level, terrain.cover_level.z > 0.0f) * (1.0f - smoothstep(terrain.cover.w, terrain.cover.w + 0.2f, 1.0f - slope_n.y));
        float ice = smoothstep(0.05f, 0.45f, corner.cover.y);
        g.colour = mix(mix(g.colour, terrain.snow.xyz * (1.0f + edge * 0.12f), snow), terrain.ice.xyz * (1.0f + edge * 0.2f), ice);
        g.n = normalize(mix(normalize(mix(g.n, slope_n, snow * 0.6f)), float3(0.0f, 1.0f, 0.0f), ice));
        g.shine = mix(mix(g.shine, terrain.snow.w, snow), terrain.ice.w, ice);
    }
    g.colour = g.colour + corner.change;
    return g;
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S7_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> relief0 [[texture(9)]], texture2d<float> relief1 [[texture(10)]], texture2d<float> relief2 [[texture(11)]], texture2d<float> relief3 [[texture(12)]], sampler relief_sampler [[sampler(9)]], texture2d<float> cliff [[texture(13)]], texture2d<float> cliff_relief [[texture(14)]], sampler cliff_sampler [[sampler(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> detail_normals [[texture(16)]], texture2d<float> detail_weights [[texture(17)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, layer0, layer1, layer2, layer3, layer_sampler, relief0, relief1, relief2, relief3, relief_sampler, cliff, cliff_relief, cliff_sampler, detail_normals, detail_weights, linear_clamp);
    S9_SunPlace at = sun_place(frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, frame.sun.xyz) > 0.0f) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    return shaded_buf8(g, corner, terrain, frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes);
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S7_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> cliff [[texture(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> detail_normals [[texture(14)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, cliff, detail_normals, linear_clamp);
    S9_SunPlace at = sun_place(frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, frame.sun.xyz) > 0.0f) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    return shaded_buf8(g, corner, terrain, frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes);
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S7_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> cliff [[texture(13)]], sampler cliff_sampler [[sampler(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> detail_normals [[texture(14)]], texture2d<float> detail_weights [[texture(4)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, layer0, layer1, layer2, layer3, layer_sampler, cliff, cliff_sampler, detail_normals, detail_weights, linear_clamp);
    S9_SunPlace at = sun_place(frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, frame.sun.xyz) > 0.0f) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    return shaded_buf8(g, corner, terrain, frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 shaded_buf10(Ground g, Corner corner, Terrain terrain, S7_Frame frame, constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float shadow, texture2d<float> seen, sampler seen_sampler, texture2d<float> heights, texture2d<float> page, texture2d<float> shade, sampler linear_clamp, Baked baked, constant float4* boxes, texture2d<float> probes) {
    float3 place = corner.place;
    float3 base = g.colour * g.colour;
    float3 way = normalize(frame.sun.xyz);
    float3 to_eye = frame.eye.xyz - place;
    float3 eye = normalize(to_eye);
    float facing = max(dot(g.n, way), 0.0f);
    float lit = shadow;
    if ((facing > 0.0f)) {
        lit = min(lit, hill_shadow(frame, heights, linear_clamp, place));
    }
    lit = lit * cloud_shade_buf9(lamps, place);
    float3 sun = decode(frame.sun_colour.xyz) * frame.sun.w;
    float3 around = mix(decode(frame.ground.xyz), decode(frame.sky.xyz), g.n.y * 0.5f + 0.5f);
    if ((baked.mode.x >= 0.5f)) {
        float4 made = baked_light(baked, page, shade, linear_clamp, place, sun * facing, lit);
        around = made.xyz;
        lit = made.w;
    }
    float3 c = float3(0.0f);
    if (terrain.material.x > 0.5f) {
        c = material_light(base, g.n, way, eye, sun, around, lit, g.rough, g.open) + base * 0.96f * simple_light_buf8(lamps, light_map, light_sampler, place, g.n, eye, 0.0f);
    } else {
        float shine = powr(max(dot(g.n, normalize(way + eye)), 0.0f), 40.0f) * g.shine;
        float rim = powr(1.0f - max(dot(g.n, eye), 0.0f), 3.0f) * 0.25f;
        c = base * (around * (1.0f + rim) + sun * facing * lit + simple_light_buf8(lamps, light_map, light_sampler, place, g.n, eye, terrain.mode.x)) + sun * shine * lit;
    }
    {
        c = c + base * boxes_light_buf1(boxes, probes, place, g.n);
    }
    c = fogged(c, decode(frame.fog.xyz), frame.fog.w, length(to_eye));
    float3 out = encode(tone(c, frame.sky.w > 0.5f));
    if (terrain.mode.w <= 0.5f) {
        return float4(out, 1.0f);
    }
    return float4(under_fog(terrain, place.xz, corner.position.xy, out, seen, seen_sampler), 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S7_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]], texture2d<float> probes [[texture(21)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain);
    S9_SunPlace at = sun_place(frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, frame.sun.xyz) > 0.0f) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    return shaded_buf10(g, corner, terrain, frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes, probes);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 shaded_buf10_res(Ground g, Corner corner, Terrain terrain, S7_Frame frame, constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float shadow, texture2d<float> seen, sampler seen_sampler, texture2d<float> heights, texture2d<float> page, texture2d<float> shade, sampler linear_clamp, Baked baked, constant float4* boxes, texture2d<float> probes) {
    float3 place = corner.place;
    float3 base = g.colour * g.colour;
    float3 way = normalize(frame.sun.xyz);
    float3 to_eye = frame.eye.xyz - place;
    float3 eye = normalize(to_eye);
    float facing = max(dot(g.n, way), 0.0f);
    float lit = shadow;
    if ((facing > 0.0f)) {
        lit = min(lit, hill_shadow(frame, heights, linear_clamp, place));
    }
    lit = lit * cloud_shade_buf9_res(lamps, place);
    float3 sun = decode(frame.sun_colour.xyz) * frame.sun.w;
    float3 around = mix(decode(frame.ground.xyz), decode(frame.sky.xyz), g.n.y * 0.5f + 0.5f);
    if ((baked.mode.x >= 0.5f)) {
        float4 made = baked_light(baked, page, shade, linear_clamp, place, sun * facing, lit);
        around = made.xyz;
        lit = made.w;
    }
    float3 c = float3(0.0f);
    if (terrain.material.x > 0.5f) {
        c = material_light(base, g.n, way, eye, sun, around, lit, g.rough, g.open) + base * 0.96f * simple_light_buf8_res(lamps, light_map, light_sampler, place, g.n, eye, 0.0f);
    } else {
        float shine = powr(max(dot(g.n, normalize(way + eye)), 0.0f), 40.0f) * g.shine;
        float rim = powr(1.0f - max(dot(g.n, eye), 0.0f), 3.0f) * 0.25f;
        c = base * (around * (1.0f + rim) + sun * facing * lit + simple_light_buf8_res(lamps, light_map, light_sampler, place, g.n, eye, terrain.mode.x)) + sun * shine * lit;
    }
    {
        c = c + base * boxes_light_buf1_res(boxes, probes, place, g.n);
    }
    c = fogged(c, decode(frame.fog.xyz), frame.fog.w, length(to_eye));
    float3 out = encode(tone(c, frame.sky.w > 0.5f));
    if (terrain.mode.w <= 0.5f) {
        return float4(out, 1.0f);
    }
    return float4(under_fog(terrain, place.xz, corner.position.xy, out, seen, seen_sampler), 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S7_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> weights [[texture(4)]], sampler weights_sampler [[sampler(4)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> cliff [[texture(13)]], sampler cliff_sampler [[sampler(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]], texture2d<float> probes [[texture(21)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, weights, weights_sampler, layer0, layer1, layer2, layer3, layer_sampler, cliff, cliff_sampler);
    S9_SunPlace at = sun_place(frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, frame.sun.xyz) > 0.0f) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    return shaded_buf10(g, corner, terrain, frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes, probes);
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S7_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> weights [[texture(4)]], sampler weights_sampler [[sampler(4)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> relief0 [[texture(9)]], texture2d<float> relief1 [[texture(10)]], texture2d<float> relief2 [[texture(11)]], texture2d<float> relief3 [[texture(12)]], sampler relief_sampler [[sampler(9)]], texture2d<float> cliff [[texture(13)]], texture2d<float> cliff_relief [[texture(14)]], sampler cliff_sampler [[sampler(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]], texture2d<float> probes [[texture(21)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, weights, weights_sampler, layer0, layer1, layer2, layer3, layer_sampler, relief0, relief1, relief2, relief3, relief_sampler, cliff, cliff_relief, cliff_sampler);
    S9_SunPlace at = sun_place(frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, frame.sun.xyz) > 0.0f) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    return shaded_buf10(g, corner, terrain, frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes, probes);
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S7_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> cliff [[texture(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> detail_normals [[texture(16)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]], texture2d<float> probes [[texture(21)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, cliff, detail_normals, linear_clamp);
    S9_SunPlace at = sun_place(frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, frame.sun.xyz) > 0.0f) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    return shaded_buf10(g, corner, terrain, frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes, probes);
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S7_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> cliff [[texture(13)]], sampler cliff_sampler [[sampler(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> detail_normals [[texture(16)]], texture2d<float> detail_weights [[texture(17)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]], texture2d<float> probes [[texture(21)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, layer0, layer1, layer2, layer3, layer_sampler, cliff, cliff_sampler, detail_normals, detail_weights, linear_clamp);
    S9_SunPlace at = sun_place(frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, frame.sun.xyz) > 0.0f) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    return shaded_buf10(g, corner, terrain, frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes, probes);
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S7_Frame& frame [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> relief0 [[texture(9)]], texture2d<float> relief1 [[texture(10)]], texture2d<float> relief2 [[texture(11)]], texture2d<float> relief3 [[texture(12)]], sampler relief_sampler [[sampler(9)]], texture2d<float> cliff [[texture(13)]], texture2d<float> cliff_relief [[texture(14)]], sampler cliff_sampler [[sampler(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> detail_normals [[texture(16)]], texture2d<float> detail_weights [[texture(17)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]], texture2d<float> probes [[texture(21)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, layer0, layer1, layer2, layer3, layer_sampler, relief0, relief1, relief2, relief3, relief_sampler, cliff, cliff_relief, cliff_sampler, detail_normals, detail_weights, linear_clamp);
    S9_SunPlace at = sun_place(frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, frame.sun.xyz) > 0.0f) {
        lit = sun_light(frame, sun_map, at, corner.position.xy, 0.0f, false);
    }
    return shaded_buf10(g, corner, terrain, frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes, probes);
}

)"),
NEMI_MSL_SOURCE(R"(struct S8_PagedFrame {
    S7_Frame frame;
    float4x4 probes0;
    float4x4 probes1;
    float4x4 probes2;
    float4x4 probes3;
    float4x4 probes4;
    float4x4 probes5;
    float4 probes6;
    S8_Pages pages;
};

)"),
NEMI_MSL_SOURCE(R"(struct paged_vertex_in {
    float3 place [[attribute(0)]];
    float3 n [[attribute(1)]];
    float4 paint [[attribute(2)]];
    float2 coarse [[attribute(3)]];
};

)"),
NEMI_MSL_SOURCE(R"(vertex Corner vs_main(paged_vertex_in in_ [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S8_PagedFrame& whole [[buffer(2)]], texture2d<float> cells [[texture(2)]], texture2d<float> changes [[texture(3)]]) {
    float3 place = in_.place;
    float3 n = in_.n;
    float4 paint = in_.paint;
    float2 coarse = in_.coarse;
    return corner_of(place, n, paint, coarse, terrain, whole.frame, cells, changes);
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S8_PagedFrame& whole [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]], texture2d<float> sun_pages_map [[texture(25)]], texture2d_array<float> page_table [[texture(26)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain);
    S9_SunPlace at = sun_place(whole.frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, whole.frame.sun.xyz) > 0.0f) {
        lit = sun_light(whole.frame, sun_map, at, corner.position.xy, 0.0f, false);
        lit = page_light(whole.pages, whole.frame, corner.place, g.n, lit, sun_pages_map, page_table);
    }
    return shaded_buf8_res(g, corner, terrain, whole.frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes);
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S8_PagedFrame& whole [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> weights [[texture(4)]], sampler weights_sampler [[sampler(4)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> cliff [[texture(13)]], sampler cliff_sampler [[sampler(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]], texture2d<float> sun_pages_map [[texture(25)]], texture2d_array<float> page_table [[texture(26)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, weights, weights_sampler, layer0, layer1, layer2, layer3, layer_sampler, cliff, cliff_sampler);
    S9_SunPlace at = sun_place(whole.frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, whole.frame.sun.xyz) > 0.0f) {
        lit = sun_light(whole.frame, sun_map, at, corner.position.xy, 0.0f, false);
        lit = page_light(whole.pages, whole.frame, corner.place, g.n, lit, sun_pages_map, page_table);
    }
    return shaded_buf8_res(g, corner, terrain, whole.frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes);
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S8_PagedFrame& whole [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> weights [[texture(4)]], sampler weights_sampler [[sampler(4)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> relief0 [[texture(9)]], texture2d<float> relief1 [[texture(10)]], texture2d<float> relief2 [[texture(11)]], texture2d<float> relief3 [[texture(12)]], sampler relief_sampler [[sampler(9)]], texture2d<float> cliff [[texture(13)]], texture2d<float> cliff_relief [[texture(14)]], sampler cliff_sampler [[sampler(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]], texture2d<float> sun_pages_map [[texture(25)]], texture2d_array<float> page_table [[texture(26)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, weights, weights_sampler, layer0, layer1, layer2, layer3, layer_sampler, relief0, relief1, relief2, relief3, relief_sampler, cliff, cliff_relief, cliff_sampler);
    S9_SunPlace at = sun_place(whole.frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, whole.frame.sun.xyz) > 0.0f) {
        lit = sun_light(whole.frame, sun_map, at, corner.position.xy, 0.0f, false);
        lit = page_light(whole.pages, whole.frame, corner.place, g.n, lit, sun_pages_map, page_table);
    }
    return shaded_buf8_res(g, corner, terrain, whole.frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes);
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S8_PagedFrame& whole [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> cliff [[texture(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> detail_normals [[texture(16)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]], texture2d<float> sun_pages_map [[texture(25)]], texture2d_array<float> page_table [[texture(26)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, cliff, detail_normals, linear_clamp);
    S9_SunPlace at = sun_place(whole.frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, whole.frame.sun.xyz) > 0.0f) {
        lit = sun_light(whole.frame, sun_map, at, corner.position.xy, 0.0f, false);
        lit = page_light(whole.pages, whole.frame, corner.place, g.n, lit, sun_pages_map, page_table);
    }
    return shaded_buf8_res(g, corner, terrain, whole.frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes);
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S8_PagedFrame& whole [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> cliff [[texture(13)]], sampler cliff_sampler [[sampler(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> detail_normals [[texture(16)]], texture2d<float> detail_weights [[texture(17)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]], texture2d<float> sun_pages_map [[texture(25)]], texture2d_array<float> page_table [[texture(26)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, layer0, layer1, layer2, layer3, layer_sampler, cliff, cliff_sampler, detail_normals, detail_weights, linear_clamp);
    S9_SunPlace at = sun_place(whole.frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, whole.frame.sun.xyz) > 0.0f) {
        lit = sun_light(whole.frame, sun_map, at, corner.position.xy, 0.0f, false);
        lit = page_light(whole.pages, whole.frame, corner.place, g.n, lit, sun_pages_map, page_table);
    }
    return shaded_buf8_res(g, corner, terrain, whole.frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes);
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S8_PagedFrame& whole [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> relief0 [[texture(9)]], texture2d<float> relief1 [[texture(10)]], texture2d<float> relief2 [[texture(11)]], texture2d<float> relief3 [[texture(12)]], sampler relief_sampler [[sampler(9)]], texture2d<float> cliff [[texture(13)]], texture2d<float> cliff_relief [[texture(14)]], sampler cliff_sampler [[sampler(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> detail_normals [[texture(16)]], texture2d<float> detail_weights [[texture(17)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]], texture2d<float> sun_pages_map [[texture(25)]], texture2d_array<float> page_table [[texture(26)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, layer0, layer1, layer2, layer3, layer_sampler, relief0, relief1, relief2, relief3, relief_sampler, cliff, cliff_relief, cliff_sampler, detail_normals, detail_weights, linear_clamp);
    S9_SunPlace at = sun_place(whole.frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, whole.frame.sun.xyz) > 0.0f) {
        lit = sun_light(whole.frame, sun_map, at, corner.position.xy, 0.0f, false);
        lit = page_light(whole.pages, whole.frame, corner.place, g.n, lit, sun_pages_map, page_table);
    }
    return shaded_buf8_res(g, corner, terrain, whole.frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float filtered(S8_Pages pages, float2 q, float depth, float2 slope, int level_, texture2d<float> picture, texture2d_array<float> table, texture2d<float> moving, texture2d_array<float> moving_table) {
    if (((pages.source.w == 1.0f) != true) || (pages.source.w != floor(pages.source.w))) {
        return -1.0f;
    }
    float4 l = level_of(pages, level_);
    if ((!is_inside(floor(q / l.z) - l.xy, 1.0f)) || (!((depth >= 0.0f) && (depth <= 1.0f)))) {
        return -1.0f;
    }
    float2 middle = q / l.w - 0.5f;
    if (!((abs(middle.x) <= 4194300.0f) && (abs(middle.y) <= 4194300.0f))) {
        return -1.0f;
    }
    int2 base = int2(int2(floor(middle)));
    int2 first = base - 1;
    int2 page = int2(int2(floor(float2(float2(first)) / 128.0f)));
    int2 start = first - page * 128;
    int places[4];
    for (int i_22 = 0; i_22 < 4; i_22++) { places[i_22] = -2; }
    int moving_places[4];
    for (int i_23 = 0; i_23 < 4; i_23++) { moving_places[i_23] = -2; }
    float sum = float(0.0f);
    float all_ = float(0.0f);
    for (int i = 0, i_end24 = 16; i < i_end24; i++) {
        int2 by = int2(i % 4, i / 4);
        float2 off = float2(float2(base + by - 1)) - middle;
        float2 w = max(float2(0.0f), 2.0f - abs(off));
        float a = w.x * w.y;
        if (a <= 0.0001f) {
            continue;
        }
        int2 at = start + by;
        int2 next = at / 128;
        int key = next.x + 2 * next.y;
        if (places[key] == (-2)) {
            places[key] = page_place(pages, page + next, level_, table);
            if (places[key] < 0) {
                return -1.0f;
            }
        }
        float z = stored(pages, at - next * 128, places[key], picture);
        if (z < 0.0f) {
            return -1.0f;
        }
        {
            if (moving_places[key] == (-2)) {
                moving_places[key] = page_place(pages, page + next, level_, moving_table);
                if (moving_places[key] < 0) {
                    return -1.0f;
                }
            }
            float other = stored(pages, at - next * 128, moving_places[key], moving);
            if (other < 0.0f) {
                return -1.0f;
            }
            z = min(z, other);
        }
        sum += step(depth + dot(slope, off * l.w), z) * a;
        all_ += a;
    }
    return select(-1.0f, sum / max(all_, 0.0001f), all_ > 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float visible(S8_Pages pages, float3 place, float3 n, float distance_, float footprint, texture2d<float> picture, texture2d_array<float> table, texture2d<float> moving, texture2d_array<float> moving_table) {
    float long_ = length(n);
    float range = pages.range.y - pages.range.x;
    if ((((pages.range.w < 0.5f) || (!are_finite(float4(place, footprint)))) || (!is_finite(long_))) || (!((long_ > 1e-7f) && (range > 0.0f)))) {
        return -1.0f;
    }
    float3 normal = n / long_;
    float3 q = as_light(pages, place);
    if ((q.z < pages.range.x) || (q.z > pages.range.y)) {
        return -1.0f;
    }
    int level_ = choose_level(pages, q.xy, distance_, footprint);
    if (level_ < 0) {
        return -1.0f;
    }
    float2 slope = surface_slope(pages, normal);
    float back = 1.0f - clamp(dot(normal, pages.sun.xyz), 0.0f, 1.0f);
    for (int i = level_, i_end25 = min(level_ + 3, 8); i < i_end25; i++) {
        float texel = level_of(pages, i).w;
        float3 p = as_light(pages, place + normal * (texel * pages.range.z * (0.35f + back)));
        float lit = filtered(pages, p.xy, (pages.range.y - p.z) / range - 0.25f * texel / range, slope, i, picture, table, moving, moving_table);
        if (lit >= 0.0f) {
            return lit;
        }
    }
    return -1.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float page_light(S8_Pages pages, S7_Frame frame, float3 place, float3 n, float other, texture2d<float> picture, texture2d_array<float> table, texture2d<float> moving, texture2d_array<float> moving_table) {
    if ((frame.quality.y < 0.5f) || (pages.range.w < 0.5f)) {
        return other;
    }
    float lit = visible(pages, place, n, length(place - frame.eye.xyz), pixel_size(pages, frame, place), picture, table, moving, moving_table);
    return select(other, lit, lit >= 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S8_PagedFrame& whole [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]], texture2d<float> sun_pages_map [[texture(25)]], texture2d_array<float> page_table [[texture(26)]], texture2d<float> moving_map [[texture(27)]], texture2d_array<float> moving_table [[texture(28)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain);
    S9_SunPlace at = sun_place(whole.frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, whole.frame.sun.xyz) > 0.0f) {
        lit = sun_light(whole.frame, sun_map, at, corner.position.xy, 0.0f, false);
        lit = page_light(whole.pages, whole.frame, corner.place, g.n, lit, sun_pages_map, page_table, moving_map, moving_table);
    }
    return shaded_buf8_res(g, corner, terrain, whole.frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes);
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S8_PagedFrame& whole [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> weights [[texture(4)]], sampler weights_sampler [[sampler(4)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> cliff [[texture(13)]], sampler cliff_sampler [[sampler(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]], texture2d<float> sun_pages_map [[texture(25)]], texture2d_array<float> page_table [[texture(26)]], texture2d<float> moving_map [[texture(27)]], texture2d_array<float> moving_table [[texture(28)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, weights, weights_sampler, layer0, layer1, layer2, layer3, layer_sampler, cliff, cliff_sampler);
    S9_SunPlace at = sun_place(whole.frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, whole.frame.sun.xyz) > 0.0f) {
        lit = sun_light(whole.frame, sun_map, at, corner.position.xy, 0.0f, false);
        lit = page_light(whole.pages, whole.frame, corner.place, g.n, lit, sun_pages_map, page_table, moving_map, moving_table);
    }
    return shaded_buf8_res(g, corner, terrain, whole.frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes);
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S8_PagedFrame& whole [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> weights [[texture(4)]], sampler weights_sampler [[sampler(4)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> relief0 [[texture(9)]], texture2d<float> relief1 [[texture(10)]], texture2d<float> relief2 [[texture(11)]], texture2d<float> relief3 [[texture(12)]], sampler relief_sampler [[sampler(9)]], texture2d<float> cliff [[texture(13)]], texture2d<float> cliff_relief [[texture(14)]], sampler cliff_sampler [[sampler(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]], texture2d<float> sun_pages_map [[texture(25)]], texture2d_array<float> page_table [[texture(26)]], texture2d<float> moving_map [[texture(27)]], texture2d_array<float> moving_table [[texture(28)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, weights, weights_sampler, layer0, layer1, layer2, layer3, layer_sampler, relief0, relief1, relief2, relief3, relief_sampler, cliff, cliff_relief, cliff_sampler);
    S9_SunPlace at = sun_place(whole.frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, whole.frame.sun.xyz) > 0.0f) {
        lit = sun_light(whole.frame, sun_map, at, corner.position.xy, 0.0f, false);
        lit = page_light(whole.pages, whole.frame, corner.place, g.n, lit, sun_pages_map, page_table, moving_map, moving_table);
    }
    return shaded_buf8_res(g, corner, terrain, whole.frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes);
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S8_PagedFrame& whole [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> cliff [[texture(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> detail_normals [[texture(16)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]], texture2d<float> sun_pages_map [[texture(25)]], texture2d_array<float> page_table [[texture(26)]], texture2d<float> moving_map [[texture(27)]], texture2d_array<float> moving_table [[texture(28)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, cliff, detail_normals, linear_clamp);
    S9_SunPlace at = sun_place(whole.frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, whole.frame.sun.xyz) > 0.0f) {
        lit = sun_light(whole.frame, sun_map, at, corner.position.xy, 0.0f, false);
        lit = page_light(whole.pages, whole.frame, corner.place, g.n, lit, sun_pages_map, page_table, moving_map, moving_table);
    }
    return shaded_buf8_res(g, corner, terrain, whole.frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes);
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S8_PagedFrame& whole [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> cliff [[texture(13)]], sampler cliff_sampler [[sampler(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> detail_normals [[texture(16)]], texture2d<float> detail_weights [[texture(17)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]], texture2d<float> sun_pages_map [[texture(25)]], texture2d_array<float> page_table [[texture(26)]], texture2d<float> moving_map [[texture(27)]], texture2d_array<float> moving_table [[texture(28)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, layer0, layer1, layer2, layer3, layer_sampler, cliff, cliff_sampler, detail_normals, detail_weights, linear_clamp);
    S9_SunPlace at = sun_place(whole.frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, whole.frame.sun.xyz) > 0.0f) {
        lit = sun_light(whole.frame, sun_map, at, corner.position.xy, 0.0f, false);
        lit = page_light(whole.pages, whole.frame, corner.place, g.n, lit, sun_pages_map, page_table, moving_map, moving_table);
    }
    return shaded_buf8_res(g, corner, terrain, whole.frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes);
}

)"),
NEMI_MSL_SOURCE(R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Terrain& terrain [[buffer(1)]], constant S8_PagedFrame& whole [[buffer(2)]], constant float4* lamps [[buffer(3)]], constant Baked& baked [[buffer(4)]], constant float4* boxes [[buffer(7)]], texture2d<float> sun_map [[texture(0)]], texture2d<float> light_map [[texture(1)]], sampler light_sampler [[sampler(1)]], texture2d<float> layer0 [[texture(5)]], texture2d<float> layer1 [[texture(6)]], texture2d<float> layer2 [[texture(7)]], texture2d<float> layer3 [[texture(8)]], sampler layer_sampler [[sampler(5)]], texture2d<float> relief0 [[texture(9)]], texture2d<float> relief1 [[texture(10)]], texture2d<float> relief2 [[texture(11)]], texture2d<float> relief3 [[texture(12)]], sampler relief_sampler [[sampler(9)]], texture2d<float> cliff [[texture(13)]], texture2d<float> cliff_relief [[texture(14)]], sampler cliff_sampler [[sampler(13)]], texture2d<float> seen [[texture(15)]], sampler seen_sampler [[sampler(15)]], texture2d<float> detail_normals [[texture(16)]], texture2d<float> detail_weights [[texture(17)]], texture2d<float> heights [[texture(18)]], texture2d<float> page [[texture(19)]], texture2d<float> shade [[texture(20)]], texture2d<float> sun_pages_map [[texture(25)]], texture2d_array<float> page_table [[texture(26)]], texture2d<float> moving_map [[texture(27)]], texture2d_array<float> moving_table [[texture(28)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    Ground g = ground(corner, terrain, layer0, layer1, layer2, layer3, layer_sampler, relief0, relief1, relief2, relief3, relief_sampler, cliff, cliff_relief, cliff_sampler, detail_normals, detail_weights, linear_clamp);
    S9_SunPlace at = sun_place(whole.frame, corner.place, g.n, false);
    float lit = float(1.0f);
    if (dot(g.n, whole.frame.sun.xyz) > 0.0f) {
        lit = sun_light(whole.frame, sun_map, at, corner.position.xy, 0.0f, false);
        lit = page_light(whole.pages, whole.frame, corner.place, g.n, lit, sun_pages_map, page_table, moving_map, moving_table);
    }
    return shaded_buf8_res(g, corner, terrain, whole.frame, lamps, light_map, light_sampler, lit, seen, seen_sampler, heights, page, shade, linear_clamp, baked, boxes);
}

)")};

inline Program plain() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}),
            compute::joined(kGlsl, {0, 1, 2, 3, 4, 17, 18, 19, 20, 21, 22, 23, 5, 6, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 13, 14, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126})};
}

inline Program single() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}),
            compute::joined(kGlsl, {0, 1, 2, 3, 4, 17, 18, 19, 20, 21, 22, 23, 5, 6, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 13, 14, 34, 35, 36, 37, 38, 39, 103, 104, 105, 43, 44, 45, 106, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 95, 96, 97, 107, 108, 109, 100, 101, 102}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 127, 46, 47, 48, 49, 50, 51, 128, 53, 129, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 130, 68, 69, 70, 71, 72, 73, 74, 131, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 132, 133, 134, 135, 100, 101, 102, 103, 104, 105, 106, 107, 108, 136, 110, 111, 112, 137, 138, 115, 116, 117, 118, 119, 120, 139, 140, 141, 142, 125, 126})};
}

inline Program compact() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}),
            compute::joined(kGlsl, {0, 1, 2, 3, 4, 17, 18, 19, 20, 21, 22, 23, 5, 6, 24, 25, 110, 26, 27, 28, 111, 29, 33, 13, 14, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 112, 56, 57, 113, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 114, 115, 116, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 143, 144, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 103, 104, 105, 106, 107, 108, 157, 110, 111, 112, 158, 159, 115, 116, 117, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170})};
}

inline Program textured() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}),
            compute::joined(kGlsl, {0, 1, 2, 3, 4, 132, 17, 18, 19, 20, 21, 22, 23, 5, 6, 24, 25, 26, 27, 28, 133, 134, 135, 136, 111, 137, 29, 30, 31, 32, 33, 138, 13, 14, 139, 140, 141, 142, 143, 144, 145, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 146}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 171, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 172, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126})};
}

inline Program fine() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}),
            compute::joined(kGlsl, {0, 1, 2, 3, 4, 132, 17, 18, 19, 20, 21, 22, 23, 5, 6, 24, 25, 26, 27, 28, 133, 134, 135, 136, 111, 147, 148, 149, 150, 137, 151, 29, 30, 31, 32, 33, 152, 13, 14, 139, 140, 141, 142, 153, 154, 155, 156, 157, 143, 144, 158, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 159}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 173, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 174, 33, 34, 35, 175, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 176, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126})};
}

inline Program fine_atlas() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}),
            compute::joined(kGlsl, {0, 1, 2, 3, 4, 132, 17, 18, 19, 20, 21, 22, 23, 5, 6, 24, 25, 26, 27, 28, 133, 134, 135, 136, 111, 147, 137, 151, 29, 30, 31, 32, 33, 152, 13, 14, 139, 140, 141, 142, 160, 154, 155, 156, 157, 143, 144, 161, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 162}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 173, 21, 22, 23, 24, 25, 26, 27, 177, 29, 30, 31, 32, 174, 33, 34, 35, 178, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 179, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126})};
}

inline Program detail() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}),
            compute::joined(kGlsl, {0, 1, 2, 3, 4, 17, 18, 19, 20, 21, 22, 23, 5, 6, 24, 25, 26, 27, 28, 137, 29, 163, 30, 31, 32, 33, 13, 14, 164, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 165}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 180, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 181, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126})};
}

inline Program detail_textured() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}),
            compute::joined(kGlsl, {0, 1, 2, 3, 4, 132, 17, 18, 19, 20, 21, 22, 23, 5, 6, 24, 25, 26, 27, 28, 134, 135, 136, 111, 137, 29, 163, 166, 30, 31, 32, 33, 167, 138, 13, 14, 139, 140, 141, 142, 143, 144, 168, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 169}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 182, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 183, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126})};
}

inline Program detail_fine() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}),
            compute::joined(kGlsl, {0, 1, 2, 3, 4, 132, 17, 18, 19, 20, 21, 22, 23, 5, 6, 24, 25, 26, 27, 28, 134, 135, 136, 111, 147, 148, 149, 150, 137, 151, 29, 163, 166, 30, 31, 32, 33, 167, 152, 13, 14, 139, 140, 141, 142, 153, 154, 155, 156, 157, 143, 144, 170, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 171}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 173, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 174, 33, 34, 35, 184, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 185, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126})};
}

inline Program shared() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}),
            compute::joined(kGlsl, {0, 1, 2, 3, 4, 17, 18, 19, 20, 21, 22, 23, 5, 6, 24, 25, 26, 27, 28, 137, 151, 29, 30, 31, 32, 33, 13, 14, 164, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 172}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 180, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 186, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126})};
}

inline Program shared_textured() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}),
            compute::joined(kGlsl, {0, 1, 2, 3, 4, 132, 17, 18, 19, 20, 21, 22, 23, 5, 6, 24, 25, 26, 27, 28, 133, 134, 135, 136, 111, 137, 151, 29, 30, 31, 32, 33, 167, 138, 13, 14, 139, 140, 141, 142, 143, 144, 168, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 173}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 182, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 187, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126})};
}

inline Program bounce() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}),
            compute::joined(kGlsl, {0, 1, 2, 3, 4, 17, 18, 19, 20, 21, 22, 23, 5, 6, 24, 25, 110, 174, 175, 29, 30, 31, 32, 176, 33, 13, 14, 34, 35, 36, 37, 38, 39, 40, 177, 44, 45, 178, 179, 51, 52, 180, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 114, 115, 116, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 181, 182}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 143, 144, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 188, 189, 103, 104, 105, 106, 107, 108, 157, 110, 111, 112, 158, 159, 115, 116, 117, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 190})};
}

inline Program bounce_textured() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}),
            compute::joined(kGlsl, {0, 1, 2, 3, 4, 132, 17, 18, 19, 20, 21, 22, 23, 5, 6, 24, 25, 110, 174, 175, 133, 134, 135, 136, 111, 137, 29, 30, 31, 32, 176, 33, 138, 13, 14, 139, 140, 141, 142, 143, 144, 145, 35, 36, 37, 38, 39, 40, 177, 44, 45, 178, 179, 51, 52, 180, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 114, 115, 116, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 181, 183}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 171, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 143, 144, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 188, 191, 103, 104, 105, 106, 107, 108, 157, 110, 111, 112, 158, 159, 115, 116, 117, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 190})};
}

inline Program bounce_fine() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}),
            compute::joined(kGlsl, {0, 1, 2, 3, 4, 132, 17, 18, 19, 20, 21, 22, 23, 5, 6, 24, 25, 110, 174, 175, 133, 134, 135, 136, 111, 147, 148, 149, 150, 137, 151, 29, 30, 31, 32, 176, 33, 152, 13, 14, 139, 140, 141, 142, 153, 154, 155, 156, 157, 143, 144, 158, 35, 36, 37, 38, 39, 40, 177, 44, 45, 178, 179, 51, 52, 180, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 114, 115, 116, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 181, 184}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 173, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 174, 33, 34, 35, 175, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 143, 144, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 188, 192, 103, 104, 105, 106, 107, 108, 157, 110, 111, 112, 158, 159, 115, 116, 117, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 190})};
}

inline Program bounce_detail() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}),
            compute::joined(kGlsl, {0, 1, 2, 3, 4, 17, 18, 19, 20, 21, 22, 23, 5, 6, 24, 25, 110, 174, 175, 137, 29, 163, 30, 31, 32, 176, 33, 13, 14, 164, 35, 36, 37, 38, 39, 40, 177, 44, 45, 178, 179, 51, 52, 180, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 114, 115, 116, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 181, 185}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 180, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 143, 144, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 188, 193, 103, 104, 105, 106, 107, 108, 157, 110, 111, 112, 158, 159, 115, 116, 117, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 190})};
}

inline Program bounce_detail_textured() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}),
            compute::joined(kGlsl, {0, 1, 2, 3, 4, 132, 17, 18, 19, 20, 21, 22, 23, 5, 6, 24, 25, 110, 174, 175, 134, 135, 136, 111, 137, 29, 163, 166, 30, 31, 32, 176, 33, 167, 138, 13, 14, 139, 140, 141, 142, 143, 144, 168, 35, 36, 37, 38, 39, 40, 177, 44, 45, 178, 179, 51, 52, 180, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 114, 115, 116, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 181, 186}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 182, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 143, 144, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 188, 194, 103, 104, 105, 106, 107, 108, 157, 110, 111, 112, 158, 159, 115, 116, 117, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 190})};
}

inline Program bounce_detail_fine() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}),
            compute::joined(kGlsl, {0, 1, 2, 3, 4, 132, 17, 18, 19, 20, 21, 22, 23, 5, 6, 24, 25, 110, 174, 175, 134, 135, 136, 111, 147, 148, 149, 150, 137, 151, 29, 163, 166, 30, 31, 32, 176, 33, 167, 152, 13, 14, 139, 140, 141, 142, 153, 154, 155, 156, 157, 143, 144, 170, 35, 36, 37, 38, 39, 40, 177, 44, 45, 178, 179, 51, 52, 180, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 114, 115, 116, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 181, 187}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 173, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 174, 33, 34, 35, 184, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 143, 144, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 188, 195, 103, 104, 105, 106, 107, 108, 157, 110, 111, 112, 158, 159, 115, 116, 117, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 190})};
}

inline Program pages() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 5, 190, 7, 8, 9, 10, 11, 12, 13, 14, 15, 191}),
            compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 17, 18, 19, 20, 21, 22, 23, 5, 190, 24, 25, 174, 175, 29, 30, 31, 32, 192, 193, 33, 13, 14, 34, 35, 36, 37, 38, 39, 40, 177, 44, 45, 178, 179, 51, 52, 180, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 196, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 197, 198, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 199})};
}

inline Program pages_textured() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 5, 190, 7, 8, 9, 10, 11, 12, 13, 14, 15, 191}),
            compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 132, 17, 18, 19, 20, 21, 22, 23, 5, 190, 24, 25, 174, 175, 133, 134, 135, 136, 111, 137, 29, 30, 31, 32, 192, 193, 33, 138, 13, 14, 139, 140, 141, 142, 143, 144, 145, 35, 36, 37, 38, 39, 40, 177, 44, 45, 178, 179, 51, 52, 180, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 222}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 196, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 197, 198, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 171, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 200})};
}

inline Program pages_fine() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 5, 190, 7, 8, 9, 10, 11, 12, 13, 14, 15, 191}),
            compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 132, 17, 18, 19, 20, 21, 22, 23, 5, 190, 24, 25, 174, 175, 133, 134, 135, 136, 111, 147, 148, 149, 150, 137, 151, 29, 30, 31, 32, 192, 193, 33, 152, 13, 14, 139, 140, 141, 142, 153, 154, 155, 156, 157, 143, 144, 158, 35, 36, 37, 38, 39, 40, 177, 44, 45, 178, 179, 51, 52, 180, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 223}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 196, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 197, 198, 19, 173, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 174, 33, 34, 35, 175, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 201})};
}

inline Program pages_detail() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 5, 190, 7, 8, 9, 10, 11, 12, 13, 14, 15, 191}),
            compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 17, 18, 19, 20, 21, 22, 23, 5, 190, 24, 25, 174, 175, 137, 29, 163, 30, 31, 32, 192, 193, 33, 13, 14, 164, 35, 36, 37, 38, 39, 40, 177, 44, 45, 178, 179, 51, 52, 180, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 224}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 196, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 197, 198, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 180, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 202})};
}

inline Program pages_detail_textured() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 5, 190, 7, 8, 9, 10, 11, 12, 13, 14, 15, 191}),
            compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 132, 17, 18, 19, 20, 21, 22, 23, 5, 190, 24, 25, 174, 175, 134, 135, 136, 111, 137, 29, 163, 166, 30, 31, 32, 192, 193, 33, 167, 138, 13, 14, 139, 140, 141, 142, 143, 144, 168, 35, 36, 37, 38, 39, 40, 177, 44, 45, 178, 179, 51, 52, 180, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 225}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 196, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 197, 198, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 182, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 203})};
}

inline Program pages_detail_fine() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 5, 190, 7, 8, 9, 10, 11, 12, 13, 14, 15, 191}),
            compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 132, 17, 18, 19, 20, 21, 22, 23, 5, 190, 24, 25, 174, 175, 134, 135, 136, 111, 147, 148, 149, 150, 137, 151, 29, 163, 166, 30, 31, 32, 192, 193, 33, 167, 152, 13, 14, 139, 140, 141, 142, 153, 154, 155, 156, 157, 143, 144, 170, 35, 36, 37, 38, 39, 40, 177, 44, 45, 178, 179, 51, 52, 180, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 226}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 196, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 197, 198, 19, 173, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 174, 33, 34, 35, 184, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 204})};
}

inline Program split() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 5, 190, 7, 8, 9, 10, 11, 12, 13, 14, 15, 191}),
            compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 17, 18, 19, 20, 21, 22, 23, 5, 190, 24, 25, 174, 175, 29, 30, 31, 32, 192, 193, 227, 228, 33, 13, 14, 34, 35, 36, 37, 38, 39, 40, 177, 44, 45, 178, 179, 51, 52, 180, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 229, 230, 206, 207, 231, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 232}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 196, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 197, 198, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 205, 206, 115, 116, 207, 118, 119, 120, 121, 122, 123, 124, 125, 126, 208})};
}

inline Program split_textured() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 5, 190, 7, 8, 9, 10, 11, 12, 13, 14, 15, 191}),
            compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 132, 17, 18, 19, 20, 21, 22, 23, 5, 190, 24, 25, 174, 175, 133, 134, 135, 136, 111, 137, 29, 30, 31, 32, 192, 193, 227, 228, 33, 138, 13, 14, 139, 140, 141, 142, 143, 144, 145, 35, 36, 37, 38, 39, 40, 177, 44, 45, 178, 179, 51, 52, 180, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 229, 230, 206, 207, 231, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 233}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 196, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 197, 198, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 171, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 205, 206, 115, 116, 207, 118, 119, 120, 121, 122, 123, 124, 125, 126, 209})};
}

inline Program split_fine() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 5, 190, 7, 8, 9, 10, 11, 12, 13, 14, 15, 191}),
            compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 132, 17, 18, 19, 20, 21, 22, 23, 5, 190, 24, 25, 174, 175, 133, 134, 135, 136, 111, 147, 148, 149, 150, 137, 151, 29, 30, 31, 32, 192, 193, 227, 228, 33, 152, 13, 14, 139, 140, 141, 142, 153, 154, 155, 156, 157, 143, 144, 158, 35, 36, 37, 38, 39, 40, 177, 44, 45, 178, 179, 51, 52, 180, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 229, 230, 206, 207, 231, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 234}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 196, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 197, 198, 19, 173, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 174, 33, 34, 35, 175, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 205, 206, 115, 116, 207, 118, 119, 120, 121, 122, 123, 124, 125, 126, 210})};
}

inline Program split_detail() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 5, 190, 7, 8, 9, 10, 11, 12, 13, 14, 15, 191}),
            compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 17, 18, 19, 20, 21, 22, 23, 5, 190, 24, 25, 174, 175, 137, 29, 163, 30, 31, 32, 192, 193, 227, 228, 33, 13, 14, 164, 35, 36, 37, 38, 39, 40, 177, 44, 45, 178, 179, 51, 52, 180, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 229, 230, 206, 207, 231, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 235}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 196, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 197, 198, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 180, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 205, 206, 115, 116, 207, 118, 119, 120, 121, 122, 123, 124, 125, 126, 211})};
}

inline Program split_detail_textured() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 5, 190, 7, 8, 9, 10, 11, 12, 13, 14, 15, 191}),
            compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 132, 17, 18, 19, 20, 21, 22, 23, 5, 190, 24, 25, 174, 175, 134, 135, 136, 111, 137, 29, 163, 166, 30, 31, 32, 192, 193, 227, 228, 33, 167, 138, 13, 14, 139, 140, 141, 142, 143, 144, 168, 35, 36, 37, 38, 39, 40, 177, 44, 45, 178, 179, 51, 52, 180, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 229, 230, 206, 207, 231, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 236}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 196, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 197, 198, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 182, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 205, 206, 115, 116, 207, 118, 119, 120, 121, 122, 123, 124, 125, 126, 212})};
}

inline Program split_detail_fine() {
    return {compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 5, 190, 7, 8, 9, 10, 11, 12, 13, 14, 15, 191}),
            compute::joined(kGlsl, {0, 1, 2, 3, 188, 189, 4, 132, 17, 18, 19, 20, 21, 22, 23, 5, 190, 24, 25, 174, 175, 134, 135, 136, 111, 147, 148, 149, 150, 137, 151, 29, 163, 166, 30, 31, 32, 192, 193, 227, 228, 33, 167, 152, 13, 14, 139, 140, 141, 142, 153, 154, 155, 156, 157, 143, 144, 170, 35, 36, 37, 38, 39, 40, 177, 44, 45, 178, 179, 51, 52, 180, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 229, 230, 206, 207, 231, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 237}),
            compute::joined(kMetal, {0, 1, 2, 3, 4, 196, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 197, 198, 19, 173, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 174, 33, 34, 35, 184, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 205, 206, 115, 116, 207, 118, 119, 120, 121, 122, 123, 124, 125, 126, 213})};
}

} // namespace nemi::render::terrain
