// Made by tools/fledge/shaders.py from sea_scene.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::sea_scene {

namespace surface {

inline constexpr const char* kVertex = R"(
struct S2_Lens {
    mat4x4 clip;
    vec4 wide;
    vec4 x;
    vec4 y;
    vec4 z;
    vec4 depth;
    vec4 up;
    vec4 a;
    vec4 b;
    vec4 sun;
    vec4 grid;
    vec4 size;
    vec4 down;
    vec4 lost;
    vec4 more;
    vec4 rows;
    vec4 tint;
};
struct S4_Corner {
    vec4 position;
    vec3 still;
    vec3 moved;
    vec3 beach;
};
struct S4_Place {
    vec3 at;
    vec3 still;
    vec3 eye;
    vec3 up;
    vec2 uv;
    float mesh;
    float wet;
    float dist;
    float mu;
};
struct S2_Far {
    vec4 sheet;
    float shore;
};
struct S4_Shore {
    vec4 sheet;
    float height;
    vec3 under;
    bool none;
};
layout(std140) uniform U0 { S2_Lens u0; };

layout(std140) uniform U1 { vec4 u1[29]; };

layout(std140) uniform U3 { vec4 u3[6]; };

uniform highp sampler2DArray tex0;

uniform highp sampler2D tex2;

smooth out vec3 _vs2fs_location0;
smooth out vec3 _vs2fs_location1;
smooth out vec3 _vs2fs_location2;

float level_of(vec2 q, float step_) {
    float d_11 = max(abs(q.x), abs(q.y));
    return clamp(max(((log2((max(d_11, 1.0) / 104.0)) * 0.5) + 1.0), (log2((max(step_, 2.0) / 2.0)) * 0.5)), 0.0, 5.0);
}

vec4 cell(highp sampler2D bed, int x, int y, int l) {
    vec4 _e13 = texelFetch(bed, ivec2(((x & 127) + (l * 128)), (y & 127)), 0);
    return _e13;
}

uint hashed(ivec3 p, uint seed) {
    uint h = 0u;
    h = (seed * 2654435761u);
    uint _e5 = h;
    h = ((_e5 ^ uint(p.x)) * 2246822519u);
    uint _e11 = h;
    uint _e12 = h;
    h = (_e11 ^ (_e12 >> 15u));
    uint _e16 = h;
    h = ((_e16 ^ uint(p.y)) * 3266489917u);
    uint _e22 = h;
    uint _e23 = h;
    h = (_e22 ^ (_e23 >> 13u));
    uint _e27 = h;
    h = ((_e27 ^ uint(p.z)) * 668265263u);
    uint _e33 = h;
    uint _e34 = h;
    h = (_e33 ^ (_e34 >> 16u));
    uint _e38 = h;
    uint _e41 = h;
    return ((_e38 * 374761393u) ^ (_e41 >> 11u));
}

float noise(ivec3 cell_var, vec3 f, uint seed_1) {
    float v = 0.0;
    int k = 0;
    vec3 whole = floor(f);
    ivec3 from = (cell_var + ivec3(ivec3(whole)));
    vec3 w_2 = (f - whole);
    vec3 u = (((w_2 * w_2) * w_2) * ((w_2 * ((w_2 * 6.0) - vec3(15.0))) + vec3(10.0)));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e80 = k;
            k = (_e80 + 1);
        }
        loop_init = false;
        int _e25 = k;
        if ((_e25 < 8)) {
        } else {
            break;
        }
        {
            int _e27 = k;
            int _e30 = k;
            int _e35 = k;
            ivec3 c_6 = ivec3((_e27 & 1), ((_e30 >> 1u) & 1), (_e35 >> 2u));
            vec3 at_3 = vec3(vec3(c_6));
            vec3 m_3 = mix((vec3(1.0) - u), u, at_3);
            uint _e46 = hashed((from + c_6), seed_1);
            float _e47 = v;
            v = (_e47 + (((m_3.x * m_3.y) * m_3.z) * dot((((vec3(float((_e46 & 1023u)), float(((_e46 >> 10u) & 1023u)), float(((_e46 >> 20u) & 1023u))) / vec3(1023.0)) * 2.0) - vec3(1.0)), (w_2 - at_3))));
        }
    }
    float _e82 = v;
    return (_e82 * 1.5);
}

float reach_buf0_(float slope, float surf_var) {
    float _e5 = u1[2].x;
    return (((surf_var * _e5) * clamp((4.5 * slope), 0.08, 0.42)) * smoothstep(0.6, 0.3, slope));
}

float sea_waves_noise_buf1_(vec2 q_1, int which, vec2 wide, float t, uint seed_2) {
    vec4 _e9 = u1[(21 + which)];
    vec4 _e19 = u1[(13 + which)];
    float _e24 = noise(ivec3(ivec2(ivec2(_e9.xy)), 0), vec3((_e19.xy + (q_1 / wide)), t), seed_2);
    return _e24;
}

vec4 front_buf2_(vec2 q_2, float soft_var, float wide_1) {
    float grow = 0.0;
    float _e13 = u1[2].x;
    float share_1 = ((smoothstep(8.0, 3.0, soft_var) * smoothstep(-0.35, 0.05, soft_var)) * _e13);
    if ((share_1 <= 0.0)) {
        return vec4(0.0);
    }
    float _e24 = sea_waves_noise_buf1_(q_2, 2, vec2(137.0), 0.5, 411u);
    float _e30 = sea_waves_noise_buf1_(q_2, 3, vec2(41.0), 0.5, 413u);
    float n_1 = (_e24 + (0.4 * _e30));
    float _e37 = u1[0].w;
    float _e43 = u1[1].w;
    float _e51 = u1[2].z;
    float phase_1 = (((_e37 + ((2.0 * sqrt((max(soft_var, 0.0) / _e43))) / _e51)) / 8.98246) + (n_1 * 0.55));
    float u_1 = fract(phase_1);
    float low = max(soft_var, 0.0);
    float _e68 = sea_waves_noise_buf1_(q_2, 4, vec2(71.0), (phase_1 * 0.61), 412u);
    float _e79 = sea_waves_noise_buf1_(q_2, 5, vec2(19.0), (phase_1 * 0.83), 414u);
    float set_1 = clamp(((0.8 + (1.15 * _e68)) + (0.6 * _e79)), 0.06, 1.4);
    float high_1 = ((min(((0.42 * low) + 0.1), 0.8) * set_1) * share_1);
    float face = smoothstep((1.0 - wide_1), 1.0, u_1);
    float back_2 = exp((-(u_1) * 4.6));
    float breaks = (smoothstep(2.3, 1.0, low) * smoothstep(0.2, 0.6, set_1));
    float e = clamp((((u_1 - 1.0) + wide_1) / wide_1), 0.0, 1.0);
    if ((soft_var > 0.02)) {
        float _e133 = u1[1].w;
        float _e139 = u1[2].z;
        grow = ((high_1 * ((((6.0 * e) * (1.0 - e)) / wide_1) - (4.6 * back_2))) / ((sqrt((_e133 * soft_var)) * _e139) * 8.98246));
    }
    float wash = (smoothstep(0.55, 0.12, soft_var) * (0.3 + (0.62 * exp((-(u_1) * 2.6)))));
    float _e182 = grow;
    return vec4((high_1 * ((face + back_2) - 0.22)), (share_1 * max(((breaks * min((set_1 * 1.25), 1.2)) * (max((face * face), exp((-(u_1) * 6.5))) + 0.05)), (wash * 1.1))), (share_1 * max(breaks, (wash * 8.0))), _e182);
}

float shoal_buf3_(int band, float d, float open_var) {
    float _e11 = u1[(3 + band)].w;
    return ((1.0 - exp((-(max(d, 0.0)) / _e11))) * ((band > 2) ? mix(0.4, 1.0, open_var) : open_var));
}

vec2 sheet_uv_buf4_(vec2 q_3, int band_1) {
    vec4 r_4 = u1[(3 + band_1)];
    vec4 _e11 = u1[(8 + band_1)];
    return (_e11.xy + vec2(((r_4.x * q_3.x) + (r_4.y * q_3.y)), ((r_4.x * q_3.y) - (r_4.y * q_3.x))));
}

float gust_buf5_(vec2 q_4, float pixel) {
    float g = 0.0;
    float a = smoothstep(400.0, 130.0, pixel);
    float b_2 = smoothstep(90.0, 30.0, pixel);
    if ((a > 0.0)) {
        float _e12 = g;
        float _e22 = u1[0].w;
        float _e26 = sea_waves_noise_buf1_(q_4, 0, vec2(1900.0, 900.0), (_e22 * 0.004), 401u);
        g = (_e12 + ((0.3 * a) * _e26));
    }
    if ((b_2 > 0.0)) {
        float _e31 = g;
        float _e41 = u1[0].w;
        float _e45 = sea_waves_noise_buf1_(q_4, 1, vec2(430.0, 270.0), (_e41 * 0.012), 402u);
        g = (_e31 + ((0.35 * b_2) * _e45));
    }
    float _e48 = g;
    return clamp((1.0 + _e48), 0.5, 1.5);
}

vec3 moved_buf6_(highp sampler2DArray sheet, vec2 q_5, float d_1, float soft_var_1, float spacing, vec2 open_var_1, float slope_1) {
    vec3 m = vec3(0.0);
    int band_2 = 0;
    float _e11 = gust_buf5_(q_5, spacing);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e52 = band_2;
            band_2 = (_e52 + 1);
        }
        loop_init_1 = false;
        int _e15 = band_2;
        if ((_e15 < 5)) {
        } else {
            break;
        }
        {
            int _e18 = band_2;
            float _e23 = u1[(3 + _e18)].z;
            float lod_1 = (log2(max((spacing * _e23), 0.001)) + 1.5);
            if ((lod_1 <= 7.0)) {
                vec3 _e32 = m;
                int _e33 = band_2;
                vec2 _e34 = sheet_uv_buf4_(q_5, _e33);
                int _e35 = band_2;
                vec4 _e38 = textureLod(sheet, vec3(_e34, _e35), max(lod_1, 0.0));
                int _e40 = band_2;
                float _e42 = shoal_buf3_(_e40, d_1, open_var_1.x);
                int _e44 = band_2;
                m = (_e32 + ((_e38.xyz * _e42) * ((_e44 > 2) ? _e11 : 1.0)));
            }
        }
    }
    vec3 _e54 = m;
    float _e58 = u1[2].x;
    m = (_e54 * _e58);
    if (((spacing < 8.0) && (soft_var_1 < 14.0))) {
        float _e71 = u1[1].w;
        float _e79 = u1[2].z;
        float wide_4 = max(0.12, (((3.0 * spacing) * slope_1) / ((sqrt((_e71 * max(soft_var_1, 0.05))) * _e79) * 8.98246)));
        float _e87 = m.z;
        vec4 _e90 = front_buf2_(q_5, soft_var_1, min(wide_4, 0.6));
        m.z = (_e87 + (((_e90.x * open_var_1.y) * smoothstep(8.0, 2.5, spacing)) * smoothstep(0.9, 0.4, wide_4)));
    }
    float _e105 = m.z;
    m.z = max(_e105, (-0.6 * max(d_1, 0.0)));
    vec3 _e111 = m;
    return _e111;
}

vec4 level_at_buf7_(highp sampler2D bed_1, vec2 q_6, int l_1) {
    vec4 _e13 = u3[l_1];
    vec2 u_2 = ((q_6 / vec2((2.0 * exp2(float((2 * l_1)))))) + _e13.xy);
    vec2 f_2 = floor(u_2);
    vec4 _e21 = u3[l_1];
    ivec2 i_9 = ((ivec2(ivec2(f_2)) + ivec2(ivec2(_e21.zw))) + ivec2(128));
    vec2 w_3 = (u_2 - f_2);
    vec4 _e32 = cell(bed_1, i_9.x, i_9.y, l_1);
    vec4 _e37 = cell(bed_1, (i_9.x + 1), i_9.y, l_1);
    vec4 near_1 = mix(_e32, _e37, w_3.x);
    vec4 _e44 = cell(bed_1, i_9.x, (i_9.y + 1), l_1);
    vec4 _e51 = cell(bed_1, (i_9.x + 1), (i_9.y + 1), l_1);
    vec4 far_var_1 = mix(_e44, _e51, w_3.x);
    return mix(near_1, far_var_1, w_3.y);
}

vec4 both_buf8_(highp sampler2D bed_2, vec2 q_7, float level) {
    int l_5 = int(floor(level));
    float t_4 = smoothstep(0.65, 1.0, (level - float(l_5)));
    vec4 _e10 = level_at_buf7_(bed_2, q_7, l_5);
    if (((t_4 > 0.0) && (l_5 < 5))) {
        vec4 _e18 = level_at_buf7_(bed_2, q_7, (l_5 + 1));
        return mix(_e10, _e18, t_4);
    }
    return _e10;
}

vec2 open_buf9_(highp sampler2D bed_3, vec2 q_8, float level_1, vec2 rise) {
    vec4 _e4 = both_buf8_(bed_3, q_8, level_1);
    return vec2(_e4.y, (smoothstep(0.35, 0.8, _e4.y) * smoothstep(-0.7, 0.5, (-(dot(rise, _e4.zw)) / (length(rise) + 0.004)))));
}

vec2 beach_open_buf10_(highp sampler2D bed_4, vec2 q_9, float level_2, vec2 rise_1, float h_1) {
    vec2 o = vec2(0.0);
    int i = 0;
    float b_3 = max(length(rise_1), 0.03);
    float far_var_2 = ((clamp(h_1, 0.0, 2.0) / b_3) + 6.0);
    vec2 a_1 = (-(rise_1) / vec2(b_3));
    vec2 s_4 = vec2(-(a_1.y), a_1.x);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e55 = i;
            i = (_e55 + 1);
        }
        loop_init_2 = false;
        int _e27 = i;
        if ((_e27 < 5)) {
        } else {
            break;
        }
        {
            int _e29 = i;
            float k_2 = (float(_e29) - 2.0);
            vec2 _e33 = o;
            vec2 _e52 = open_buf9_(bed_4, (q_9 + ((((a_1 * (1.0 - ((0.09 * k_2) * k_2))) + ((s_4 * k_2) * 0.45)) * far_var_2) * (1.0 + (0.2 * abs(k_2))))), level_2, rise_1);
            o = (_e33 + _e52);
        }
    }
    vec2 _e57 = o;
    return (_e57 * 0.2);
}

float height_buf11_(highp sampler2D bed_5, vec2 q_10, float level_3) {
    vec4 _e3 = both_buf8_(bed_5, q_10, level_3);
    return _e3.x;
}

vec3 soft_buf12_(highp sampler2D bed_6, vec2 q_11, float level_4) {
    float e_1 = exp2((2.0 * floor(level_4)));
    float _e11 = height_buf11_(bed_6, (q_11 + vec2(-(e_1), -(e_1))), level_4);
    float _e15 = height_buf11_(bed_6, (q_11 + vec2(e_1, -(e_1))), level_4);
    float _e19 = height_buf11_(bed_6, (q_11 + vec2(-(e_1), e_1)), level_4);
    float _e22 = height_buf11_(bed_6, (q_11 + vec2(e_1, e_1)), level_4);
    return vec3(((((_e11 + _e15) + _e19) + _e22) * 0.25), ((((_e15 + _e22) - _e11) - _e19) / (4.0 * e_1)), ((((_e19 + _e22) - _e11) - _e15) / (4.0 * e_1)));
}

vec2 place_buf13_(vec3 p_1) {
    vec4 _e3 = u1[0];
    vec4 _e8 = u1[1];
    return vec2(dot(p_1, _e3.xyz), dot(p_1, _e8.xyz));
}

S4_Corner corner_buf14_(S2_Lens lens, highp sampler2DArray moves, highp sampler2D bed_7, int index, int instance) {
    float nearer = 0.0;
    vec3 m_1 = vec3(0.0);
    vec3 beach_var = vec3(0.0, 0.0, 1.0);
    float soft_var_2 = 20.0;
    vec2 rise_2 = vec2(0.0);
    vec2 open_var_2 = vec2(0.0);
    float lie = 0.0;
    vec4 at = vec4(0.0);
    int r_5 = (index / 33);
    int s_5 = ((index - 33 * (index / 33)) + ((int(lens.grid.w) + instance) * 32));
    float arc = ((r_5 == 0) ? 0.0 : min(exp(((lens.grid.y + float(r_5)) * lens.grid.x)), lens.grid.z));
    float turn = ((6.2831855 * float(s_5)) / lens.size.z);
    float radius = lens.a.w;
    float t_5 = (arc / radius);
    float t2_ = (t_5 * t_5);
)"
R"(    float along_var_1 = ((t_5 < 0.25) ? (arc * (1.0 - ((t2_ * (1.0 - (t2_ * 0.05))) / 6.0))) : (radius * sin(t_5)));
    float down = ((t_5 < 0.25) ? (((arc * t_5) * 0.5) * (1.0 - ((t2_ * (1.0 - (t2_ / 30.0))) / 12.0))) : (radius * (1.0 - cos(t_5))));
    vec3 side_1 = ((lens.a.xyz * cos(turn)) + (lens.b.xyz * sin(turn)));
    vec3 p_7 = ((side_1 * along_var_1) - (lens.up.xyz * (lens.up.w + down)));
    vec3 up_5 = normalize(((lens.up.xyz * (radius - down)) + (side_1 * along_var_1)));
    float l_6 = length(p_7);
    float space = max((arc * lens.grid.x), 0.02);
    if (((l_6 < 20000.0) && (lens.more.z > 0.0))) {
        vec2 _e124 = place_buf13_(p_7);
        float _e125 = level_of(_e124, space);
        float _e126 = height_buf11_(bed_7, _e124, _e125);
        float d_12 = -(_e126);
        if (((d_12 < 20.0) && (space < 8.0))) {
            vec3 _e142 = soft_buf12_(bed_7, _e124, min((_e125 + 1.0), 5.0));
            soft_var_2 = -(_e142.x);
            rise_2 = _e142.yz;
        }
        if ((d_12 < 0.3)) {
            vec2 _e151 = rise_2;
            vec2 _e153 = beach_open_buf10_(bed_7, _e124, _e125, _e151, -(d_12));
            open_var_2 = _e153;
        } else {
            vec2 _e154 = rise_2;
            vec2 _e155 = open_buf9_(bed_7, _e124, _e125, _e154);
            open_var_2 = _e155;
        }
        float _e156 = soft_var_2;
        vec2 _e157 = open_var_2;
        vec2 _e158 = rise_2;
        vec3 _e160 = moved_buf6_(moves, _e124, d_12, _e156, space, _e157, length(_e158));
        m_1 = (_e160 * smoothstep(20000.0, 8000.0, l_6));
        if ((((d_12 < 0.9) && (space < 8.0)) && (lens.more.x > 0.0))) {
            vec2 _e175 = rise_2;
            float b_4 = length(_e175);
            float _e178 = open_var_2.y;
            float _e179 = reach_buf0_(b_4, _e178);
            float top = ((((1.0 - lens.rows.z) * 2.6) * _e179) * smoothstep(16.0, 9.0, (((l_6 * l_6) * lens.b.w) / max(lens.up.w, 0.3))));
            float z_2 = -(d_12);
            float lift = smoothstep(0.008, 0.02, _e179);
            float share_2 = smoothstep(0.02, 0.05, _e179);
            float _e208 = m_1.z;
            beach_var = vec3(0.0, (_e208 * (1.0 - share_2)), share_2);
            if ((((lift > 0.0) && (top > 0.01)) && (z_2 < top))) {
                float on = (smoothstep(0.4, 0.1, d_12) * lift);
                beach_var.x = (smoothstep(0.7, 0.4, d_12) + smoothstep(0.1, -0.05, d_12));
                float _e234 = m_1.x;
                m_1.x = (_e234 * (1.0 - on));
                float _e239 = m_1.y;
                m_1.y = (_e239 * (1.0 - on));
                lie = (z_2 + ((0.08 + (space * (0.03 + (0.6 * min(b_4, 0.3))))) * on));
                float eye_1 = (lens.up.w - 0.03);
                if ((z_2 < eye_1)) {
                    float _e260 = lie;
                    lie = min(_e260, mix(z_2, eye_1, 0.7));
                }
                float _e266 = m_1.z;
                float _e268 = m_1.z;
                float _e269 = lie;
                m_1.z = mix(_e266, max(_e268, _e269), lift);
                nearer = ((lift * mix((0.5 * smoothstep(0.9, 0.5, d_12)), 1.0, on)) * min((0.3 + (0.02 * l_6)), (0.3 * l_6)));
            }
        }
    }
    vec4 _e290 = u1[0];
    float _e293 = m_1.x;
    vec4 _e298 = u1[1];
    float _e301 = m_1.y;
    float _e305 = m_1.z;
    vec3 moved_var = (((p_7 + (_e290.xyz * _e293)) + (_e298.xyz * _e301)) + (up_5 * _e305));
    float _e308 = nearer;
    vec3 p_5_ = ((moved_var * (1.0 - (_e308 / max(length(moved_var), 0.001)))) / vec3(lens.depth.w));
    at = (lens.clip * vec4(p_5_, 1.0));
    float _e326 = at.z;
    float _e328 = at.w;
    at.z = (_e326 - ((_e328 * 8e-7) * smoothstep(800.0, 3000.0, l_6)));
    float _e338 = at.z;
    float _e340 = at.w;
    at.z = min(_e338, (_e340 * 0.9999995));
    vec4 _e344 = at;
    vec3 _e345 = beach_var;
    return S4_Corner(_e344, p_7, moved_var, _e345);
}

float back_at(highp sampler2D depth, ivec2 i_1, ivec2 last) {
    vec4 _e7 = texelFetch(depth, min(max(i_1, ivec2(0)), last), 0);
    return (1.0 - _e7.x);
}

float far(S2_Lens lens_1, float back, float along_var) {
    if ((back <= 0.0)) {
        return 1e30;
    }
    float d_6_ = ((lens_1.depth.x / (back + lens_1.depth.y)) / along_var);
    return (d_6_ * lens_1.depth.w);
}

float along(S2_Lens lens_2, vec3 d_2) {
    return max(-(dot(d_2, lens_2.z.xyz)), 0.0001);
}

float ground_far(S2_Lens lens_3, highp sampler2D depth_1, vec2 uv, vec3 d_3) {
    float b = 0.0;
    ivec2 z_3 = ivec2(uvec2(textureSize(depth_1, 0).xy));
    vec2 at_4 = ((uv * vec2(vec2(z_3))) - vec2(0.5));
    vec2 f_3 = floor(at_4);
    vec2 q_29 = (at_4 - f_3);
    ivec2 i_10 = ivec2(ivec2(f_3));
    float _e19 = back_at(depth_1, i_10, (z_3 - ivec2(1)));
    float _e27 = back_at(depth_1, (i_10 + ivec2(1, 0)), (z_3 - ivec2(1)));
    float _e35 = back_at(depth_1, (i_10 + ivec2(0, 1)), (z_3 - ivec2(1)));
    float _e43 = back_at(depth_1, (i_10 + ivec2(1, 1)), (z_3 - ivec2(1)));
    vec4 h_8 = vec4(_e19, _e27, _e35, _e43);
    float low_1 = min(min(h_8.x, h_8.y), min(h_8.z, h_8.w));
    float high_2 = max(max(h_8.x, h_8.y), max(h_8.z, h_8.w));
    b = mix(mix(h_8.x, h_8.y, q_29.x), mix(h_8.z, h_8.w, q_29.x), q_29.y);
    if ((high_2 > (low_1 * 1.15))) {
        b = ((q_29.y < 0.5) ? ((q_29.x < 0.5) ? h_8.x : h_8.y) : ((q_29.x < 0.5) ? h_8.z : h_8.w));
    }
    float _e89 = b;
    float _e90 = along(lens_3, d_3);
    float _e91 = far(lens_3, _e89, _e90);
    return _e91;
}

vec3 ray(S2_Lens lens_5, vec2 uv_1) {
    vec2 s_6 = ((((uv_1 * 2.0) - vec2(1.0)) - lens_5.wide.zw) * lens_5.wide.xy);
    return normalize((((lens_5.x.xyz * s_6.x) + (lens_5.y.xyz * s_6.y)) - lens_5.z.xyz));
}

vec2 rows(S2_Lens lens_6, vec2 uv_2) {
    return ((lens_6.rows.x > 0.5) ? vec2(uv_2.x, (1.0 - uv_2.y)) : uv_2);
}

float depth_height(S2_Lens lens_7, highp sampler2D depth_3, ivec2 at_2) {
    ivec2 z_4 = ivec2(uvec2(textureSize(depth_3, 0).xy));
    ivec2 i_11 = min(max(at_2, ivec2(0)), (z_4 - ivec2(1)));
    vec2 _e19 = rows(lens_7, ((vec2(vec2(i_11)) + vec2(0.5)) / vec2(vec2(z_4))));
    vec3 _e20 = ray(lens_7, _e19);
    vec4 _e22 = texelFetch(depth_3, i_11, 0);
    float back_3 = (1.0 - _e22.x);
    if ((back_3 <= 1e-7)) {
        return 60000.0;
    }
    float _e29 = along(lens_7, _e20);
    float _e30 = far(lens_7, back_3, _e29);
    float c_7 = (dot(_e20, lens_7.up.xyz) * _e30);
    return ((lens_7.up.w + c_7) + (((_e30 * _e30) - (c_7 * c_7)) / (2.0 * lens_7.a.w)));
}

vec4 sheet_at(S2_Lens lens_8, highp sampler2D depth_4, highp sampler2D sheet_1, vec2 uv_3) {
    vec4 s_7 = textureLod(sheet_1, vec2(uv_3), 0.0);
    {
        float _e15 = depth_height(lens_8, depth_4, ivec2(ivec2((uv_3 * vec2(vec2(ivec2(uvec2(textureSize(depth_4, 0).xy))))))));
        return vec4(s_7.xyz, _e15);
    }
}

bool tells(S2_Lens lens_9, highp sampler2D depth_5, vec2 uv_4, float h_2, vec3 d_4, float dist) {
    if ((h_2 > 50000.0)) {
        return false;
    }
    if (((h_2 < -90.0) || (dist > 200000.0))) {
        return true;
    }
    ivec2 z_5 = ivec2(uvec2(textureSize(depth_5, 0).xy));
    float steep = max(-(dot(d_4, normalize(((lens_9.up.xyz * (lens_9.up.w + lens_9.a.w)) + (d_4 * dist))))), 0.002);
    float _e40 = back_at(depth_5, ivec2(ivec2((uv_4 * vec2(vec2(z_5))))), (z_5 - ivec2(1)));
    float _e41 = along(lens_9, d_4);
    float _e42 = far(lens_9, _e40, _e41);
    if (((h_2 > 0.0) && (_e42 < (dist * ((h_2 > 4.0) ? 0.985 : 0.85))))) {
        return false;
    }
    return (_e42 < ((dist * 1.05) + ((max(-(h_2), 0.0) * 1.3) / steep)));
}

vec4 corners(highp sampler2D depth_6, highp sampler2D sheet_2, vec2 uv_5) {
    ivec2 z = ivec2(0);
    z = ivec2(uvec2(textureSize(sheet_2, 0).xy));
    {
        z = ivec2(uvec2(textureSize(depth_6, 0).xy));
    }
    ivec2 _e8 = z;
    vec2 at_5 = ((uv_5 * vec2(vec2(_e8))) - vec2(0.5));
    return vec4(floor(at_5), (at_5 - floor(at_5)));
}

float corner_height(S2_Lens lens_10, highp sampler2D depth_7, ivec2 i_2) {
    {
        float _e4 = depth_height(lens_10, depth_7, i_2);
        return _e4;
    }
}

float shore_mix(vec4 h_3, vec2 q_12) {
    vec4 w_4 = (vec4(((1.0 - q_12.x) * (1.0 - q_12.y)), (q_12.x * (1.0 - q_12.y)), ((1.0 - q_12.x) * q_12.y), (q_12.x * q_12.y)) * (vec4(1.0) - step(vec4(50000.0), h_3)));
    float n_2 = (((w_4.x + w_4.y) + w_4.z) + w_4.w);
    if ((n_2 < 0.001)) {
        return -61.0;
    }
    return (dot(clamp(h_3, vec4(-60.0), vec4(60.0)), w_4) / n_2);
}

float shore_at(S2_Lens lens_11, highp sampler2D depth_8, highp sampler2D sheet_4, vec2 uv_6) {
    vec4 _e4 = corners(depth_8, sheet_4, uv_6);
    ivec2 i_12 = ivec2(ivec2(_e4.xy));
    float _e8 = corner_height(lens_11, depth_8, i_12);
    float _e13 = corner_height(lens_11, depth_8, (i_12 + ivec2(1, 0)));
    float _e18 = corner_height(lens_11, depth_8, (i_12 + ivec2(0, 1)));
    float _e23 = corner_height(lens_11, depth_8, (i_12 + ivec2(1, 1)));
    vec4 h_9 = vec4(_e8, _e13, _e18, _e23);
    float _e26 = shore_mix(h_9, _e4.zw);
    return _e26;
}

S2_Far sheet_far(S2_Lens lens_12, highp sampler2D depth_9, highp sampler2D sheet_5, vec2 uv_7, vec3 d_5, float dist_1) {
    vec4 s = vec4(0.0);
    {
        vec4 _e7 = sheet_at(lens_12, depth_9, sheet_5, uv_7);
        s = _e7;
        float _e10 = s.w;
        bool _e11 = tells(lens_12, depth_9, uv_7, _e10, d_5, dist_1);
        if (_e11) {
            vec4 _e12 = s;
            float _e13 = shore_at(lens_12, depth_9, sheet_5, uv_7);
            return S2_Far(_e12, _e13);
        }
        return S2_Far(vec4(0.0, 0.0, 0.0, 60000.0), -61.0);
    }
}

bool land_before(S2_Lens lens_13, highp sampler2D depth_10, vec2 uv_8, vec3 d_6, float dist_2) {
    ivec2 z_6 = ivec2(uvec2(textureSize(depth_10, 0).xy));
    float _e15 = back_at(depth_10, ivec2(ivec2((uv_8 * vec2(vec2(z_6))))), (z_6 - ivec2(1)));
    float _e16 = along(lens_13, d_6);
    float _e17 = far(lens_13, _e15, _e16);
    return (_e17 < (dist_2 * 0.85));
}

vec2 seen_at(S2_Lens lens_14, vec3 p_2) {
    return (((((vec2(dot(p_2, lens_14.x.xyz), dot(p_2, lens_14.y.xyz)) / vec2(max(-(dot(p_2, lens_14.z.xyz)), 0.001))) / lens_14.wide.xy) + lens_14.wide.zw) * 0.5) + vec2(0.5));
}

vec3 bed_under(S2_Lens lens_15, highp sampler2D depth_11, highp sampler2D sheet_6, vec3 p_3, vec3 up, float height_var, vec2 uv_9) {
    vec2 r = vec2(0.0);
    float inside = 0.0;
    vec3 b_1 = vec3(0.0);
    float h_4 = 0.0;
    int pass = 0;
    r = uv_9;
    b_1 = p_3;
    h_4 = ((height_var > 50000.0) ? -60.0 : min(height_var, -0.5));
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e60 = pass;
            pass = (_e60 + 1);
        }
        loop_init_3 = false;
        int _e22 = pass;
        if ((_e22 < 3)) {
        } else {
            break;
        }
        {
            float _e24 = h_4;
            b_1 = (p_3 + (up * _e24));
            vec3 _e27 = b_1;
            vec2 _e28 = seen_at(lens_15, _e27);
            vec2 e_2 = min(_e28, (vec2(1.0) - _e28));
            inside = smoothstep(0.002, 0.05, min(e_2.x, e_2.y));
            float _e39 = inside;
            if ((_e39 <= 0.0)) {
                return vec3(uv_9, 0.0);
            }
            vec2 _e44 = rows(lens_15, _e28);
            r = clamp(_e44, vec2(0.002), vec2(0.998));
            vec2 _e50 = r;
            vec4 _e51 = sheet_at(lens_15, depth_11, sheet_6, _e50);
            float a_2 = _e51.w;
            if ((a_2 > -0.02)) {
                return vec3(uv_9, 0.0);
            }
            h_4 = max(a_2, -9000.0);
        }
    }
    vec2 _e62 = r;
    float _e63 = inside;
    vec2 _e64 = r;
    vec3 _e65 = b_1;
    float _e67 = ground_far(lens_15, depth_11, _e64, normalize(_e65));
    vec3 _e68 = b_1;
    return vec3(_e62, (_e63 * smoothstep(0.35, 0.15, abs(((_e67 / length(_e68)) - 1.0)))));
}

S4_Shore shore(S2_Lens lens_16, highp sampler2D depth_12, highp sampler2D sheet_7, S4_Place place_var) {
    vec4 s_1 = vec4(0.0);
    float h_5 = -60.0;
    vec3 below = vec3(0.0);
)"
R"(    bool local = false;
    bool local_1 = false;
    below = vec3(place_var.uv, 0.0);
    if ((lens_16.more.x > 0.0)) {
        if ((place_var.dist > 80.0)) {
            S2_Far _e25 = sheet_far(lens_16, depth_12, sheet_7, place_var.uv, -(place_var.eye), place_var.dist);
            s_1 = _e25.sheet;
            h_5 = _e25.shore;
            float _e29 = shore_at(lens_16, depth_12, sheet_7, place_var.uv);
            if ((_e29 > 0.0)) {
                local = (ivec2(uvec2(textureSize(depth_12, 0).xy)).x >= int((lens_16.size.x * 0.9)));
            } else {
                local = false;
            }
            bool _e44 = local;
            if (_e44) {
                bool _e51 = land_before(lens_16, depth_12, place_var.uv, -(place_var.eye), place_var.dist);
                local_1 = _e51;
            } else {
                local_1 = false;
            }
            bool _e53 = local_1;
            if (_e53) {
                s_1.w = _e29;
                h_5 = _e29;
            }
        } else {
            vec4 _e56 = sheet_at(lens_16, depth_12, sheet_7, place_var.uv);
            s_1 = _e56;
            float _e58 = shore_at(lens_16, depth_12, sheet_7, place_var.uv);
            h_5 = _e58;
        }
        if ((place_var.dist > 200.0)) {
            float _e65 = s_1.w;
            vec3 _e67 = bed_under(lens_16, depth_12, sheet_7, place_var.still, place_var.up, _e65, place_var.uv);
            below = _e67;
            float _e69 = below.z;
            below.z = (_e69 * smoothstep(200.0, 500.0, place_var.dist));
            float _e76 = below.z;
            if ((_e76 > 0.0)) {
                vec3 _e79 = below;
                vec4 _e81 = sheet_at(lens_16, depth_12, sheet_7, _e79.xy);
                float _e83 = s_1.w;
                if ((_e83 > 50000.0)) {
                    s_1 = _e81;
                } else {
                    vec4 _e86 = s_1;
                    float _e88 = below.z;
                    s_1 = mix(_e86, _e81, _e88);
                }
            }
        }
    }
    float _e91 = s_1.w;
    bool none = (_e91 > 50000.0);
    if (none) {
        s_1 = vec4(0.0, 0.0, 0.0, -4000.0);
    }
    vec4 _e99 = s_1;
    float _e100 = h_5;
    vec3 _e101 = below;
    return S4_Shore(_e99, _e100, _e101, none);
}

void main() {
    uint index_in = uint(gl_VertexID);
    uint instance_in = uint(gl_InstanceID);
    int index_1 = int(index_in);
    int instance_1 = int(instance_in);
    S2_Lens _e5 = u0;
    S4_Corner _e9 = corner_buf14_(_e5, tex0, tex2, index_1, instance_1);
    gl_Position = _e9.position;
    _vs2fs_location0 = _e9.still;
    _vs2fs_location1 = _e9.moved;
    _vs2fs_location2 = _e9.beach;
    return;
}
)";

inline constexpr const char* kFragment = R"(
#if NEMI_HDR
struct S2_Lens {
    mat4x4 clip;
    vec4 wide;
    vec4 x;
    vec4 y;
    vec4 z;
    vec4 depth;
    vec4 up;
    vec4 a;
    vec4 b;
    vec4 sun;
    vec4 grid;
    vec4 size;
    vec4 down;
    vec4 lost;
    vec4 more;
    vec4 rows;
    vec4 tint;
};
struct S4_Corner {
    vec4 position;
    vec3 still;
    vec3 moved;
    vec3 beach;
};
struct S4_Place {
    vec3 at;
    vec3 still;
    vec3 eye;
    vec3 up;
    vec2 uv;
    float mesh;
    float wet;
    float dist;
    float mu;
};
struct Air {
    vec4 sun;
    vec4 sky;
    vec4 fog;
    vec4 zenith;
    vec4 glow;
};
struct S2_Far {
    vec4 sheet;
    float shore;
};
struct S4_Shore {
    vec4 sheet;
    float height;
    vec3 under;
    bool none;
};
struct S5_Slope {
    vec2 seen;
    vec2 rough;
    float foam;
};
struct S4_Light {
    vec3 sun;
    vec3 sky;
    vec3 lamp;
};
struct S5_Swash {
    vec4 film;
    vec2 slip;
};
struct S4_Foam {
    float wide;
    float middle;
    float fine;
};
struct S4_Seen {
    vec4 light;
    vec4 beach;
    float share;
    float fade;
    vec3 normal;
    float sharp;
    float air;
};
layout(std140) uniform U0 { S2_Lens u0; };

layout(std140) uniform U1 { vec4 u1[29]; };

layout(std140) uniform U2 { Air u2; };

layout(std140) uniform U3 { vec4 u3[6]; };

uniform highp sampler2DArray tex0;

uniform highp sampler2DArray tex1;

uniform highp sampler2D tex2;

uniform highp sampler2D tex3;

uniform highp sampler2D tex4;

uniform highp sampler2D tex5;

uniform highp sampler2D tex6;

uniform highp sampler2D tex7;

smooth in vec3 _vs2fs_location0;
smooth in vec3 _vs2fs_location1;
smooth in vec3 _vs2fs_location2;
layout(location = 0) out vec4 _fs2p_location0;

float level_of(vec2 q, float step_) {
    float d_11 = max(abs(q.x), abs(q.y));
    return clamp(max(((log2((max(d_11, 1.0) / 104.0)) * 0.5) + 1.0), (log2((max(step_, 2.0) / 2.0)) * 0.5)), 0.0, 5.0);
}

vec4 cell(highp sampler2D bed, int x, int y, int l) {
    vec4 _e13 = texelFetch(bed, ivec2(((x & 127) + (l * 128)), (y & 127)), 0);
    return _e13;
}

uint hashed(ivec3 p, uint seed) {
    uint h = 0u;
    h = (seed * 2654435761u);
    uint _e5 = h;
    h = ((_e5 ^ uint(p.x)) * 2246822519u);
    uint _e11 = h;
    uint _e12 = h;
    h = (_e11 ^ (_e12 >> 15u));
    uint _e16 = h;
    h = ((_e16 ^ uint(p.y)) * 3266489917u);
    uint _e22 = h;
    uint _e23 = h;
    h = (_e22 ^ (_e23 >> 13u));
    uint _e27 = h;
    h = ((_e27 ^ uint(p.z)) * 668265263u);
    uint _e33 = h;
    uint _e34 = h;
    h = (_e33 ^ (_e34 >> 16u));
    uint _e38 = h;
    uint _e41 = h;
    return ((_e38 * 374761393u) ^ (_e41 >> 11u));
}

float noise(ivec3 cell_var, vec3 f, uint seed_1) {
    float v = 0.0;
    int k = 0;
    vec3 whole = floor(f);
    ivec3 from = (cell_var + ivec3(ivec3(whole)));
    vec3 w_2 = (f - whole);
    vec3 u = (((w_2 * w_2) * w_2) * ((w_2 * ((w_2 * 6.0) - vec3(15.0))) + vec3(10.0)));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e80 = k;
            k = (_e80 + 1);
        }
        loop_init = false;
        int _e25 = k;
        if ((_e25 < 8)) {
        } else {
            break;
        }
        {
            int _e27 = k;
            int _e30 = k;
            int _e35 = k;
            ivec3 c_6 = ivec3((_e27 & 1), ((_e30 >> 1u) & 1), (_e35 >> 2u));
            vec3 at_3 = vec3(vec3(c_6));
            vec3 m_3 = mix((vec3(1.0) - u), u, at_3);
            uint _e46 = hashed((from + c_6), seed_1);
            float _e47 = v;
            v = (_e47 + (((m_3.x * m_3.y) * m_3.z) * dot((((vec3(float((_e46 & 1023u)), float(((_e46 >> 10u) & 1023u)), float(((_e46 >> 20u) & 1023u))) / vec3(1023.0)) * 2.0) - vec3(1.0)), (w_2 - at_3))));
        }
    }
    float _e82 = v;
    return (_e82 * 1.5);
}

float back_at(highp sampler2D depth, ivec2 i_1, ivec2 last) {
    vec4 _e7 = texelFetch(depth, min(max(i_1, ivec2(0)), last), 0);
    return (1.0 - _e7.x);
}

float far(S2_Lens lens_1, float back, float along_var) {
    if ((back <= 0.0)) {
        return 1e30;
    }
    float d_6_ = ((lens_1.depth.x / (back + lens_1.depth.y)) / along_var);
    return (d_6_ * lens_1.depth.w);
}

float along(S2_Lens lens_2, vec3 d_2) {
    return max(-(dot(d_2, lens_2.z.xyz)), 0.0001);
}

float ground_far(S2_Lens lens_3, highp sampler2D depth_1, vec2 uv, vec3 d_3) {
    float b = 0.0;
    ivec2 z_2 = ivec2(uvec2(textureSize(depth_1, 0).xy));
    vec2 at_4 = ((uv * vec2(vec2(z_2))) - vec2(0.5));
    vec2 f_2 = floor(at_4);
    vec2 q_29 = (at_4 - f_2);
    ivec2 i_9 = ivec2(ivec2(f_2));
    float _e19 = back_at(depth_1, i_9, (z_2 - ivec2(1)));
    float _e27 = back_at(depth_1, (i_9 + ivec2(1, 0)), (z_2 - ivec2(1)));
    float _e35 = back_at(depth_1, (i_9 + ivec2(0, 1)), (z_2 - ivec2(1)));
    float _e43 = back_at(depth_1, (i_9 + ivec2(1, 1)), (z_2 - ivec2(1)));
    vec4 h_8 = vec4(_e19, _e27, _e35, _e43);
    float low = min(min(h_8.x, h_8.y), min(h_8.z, h_8.w));
    float high_1 = max(max(h_8.x, h_8.y), max(h_8.z, h_8.w));
    b = mix(mix(h_8.x, h_8.y, q_29.x), mix(h_8.z, h_8.w, q_29.x), q_29.y);
    if ((high_1 > (low * 1.15))) {
        b = ((q_29.y < 0.5) ? ((q_29.x < 0.5) ? h_8.x : h_8.y) : ((q_29.x < 0.5) ? h_8.z : h_8.w));
    }
    float _e89 = b;
    float _e90 = along(lens_3, d_3);
    float _e91 = far(lens_3, _e89, _e90);
    return _e91;
}

S4_Place under(S2_Lens lens_4, S4_Corner corner_var_3, highp sampler2D depth_2) {
    vec3 at_1 = vec3(0.0);
    vec3 still = vec3(0.0);
    float wet = 1.0;
    vec3 up_5 = normalize(((lens_4.up.xyz * (lens_4.up.w + lens_4.a.w)) + corner_var_3.still));
    vec3 eye_1 = -(normalize(corner_var_3.moved));
    vec2 uv_12 = (corner_var_3.position.xy / lens_4.size.xy);
    float mesh = length(corner_var_3.moved);
    float flat_ = dot(up_5, eye_1);
    float sea = (max((lens_4.up.w - corner_var_3.beach.y), 0.01) / max(flat_, 0.002));
    float _e36 = ground_far(lens_4, depth_2, uv_12, -(eye_1));
    float over = (sea - _e36);
    float _e38 = fwidth(over);
    float w_3 = clamp(_e38, 0.002, 1.0);
    at_1 = corner_var_3.moved;
    still = corner_var_3.still;
    if (((corner_var_3.beach.x > 0.0) && (lens_4.lost.w < 0.5))) {
        float s_4 = smoothstep(1.0, 1.9, corner_var_3.beach.x);
        float t_4 = min(sea, _e36);
        wet = (1.0 - (s_4 * smoothstep(-(w_3), w_3, ((flat_ < 0.002) ? 1000.0 : over))));
        if ((t_4 > mesh)) {
            at_1 = (-(eye_1) * mix(mesh, t_4, s_4));
            still = mix(corner_var_3.still, (-(eye_1) * t_4), s_4);
        }
    }
    vec3 _e80 = at_1;
    vec3 _e81 = still;
    float _e82 = wet;
    vec3 _e83 = at_1;
    return S4_Place(_e80, _e81, eye_1, up_5, uv_12, mesh, _e82, length(_e83), dot(up_5, lens_4.sun.xyz));
}

vec3 decode(vec3 c) {
    {
        vec3 c_8_ = max(c, vec3(0.0));
        vec3 low_9_ = (c_8_ / vec3(12.92));
        vec3 high_10_ = pow(((c_8_ + vec3(0.055)) / vec3(1.055)), vec3(2.4));
        return vec3(((c_8_.x <= 0.04045) ? low_9_.x : high_10_.x), ((c_8_.y <= 0.04045) ? low_9_.y : high_10_.y), ((c_8_.z <= 0.04045) ? low_9_.z : high_10_.z));
    }
}

vec3 sun_light(Air air) {
    vec3 _e3 = decode(air.sun.xyz);
    return ((_e3 * air.sun.w) * 3.14159);
}

vec3 sky_light(Air air_1) {
    vec3 _e3 = decode(air_1.sky.xyz);
    return (mix(_e3, vec3(dot(_e3, vec3(0.3, 0.6, 0.1))), 0.45) * 3.14159);
}

vec3 ray(S2_Lens lens_5, vec2 uv_1) {
    vec2 s_5 = ((((uv_1 * 2.0) - vec2(1.0)) - lens_5.wide.zw) * lens_5.wide.xy);
    return normalize((((lens_5.x.xyz * s_5.x) + (lens_5.y.xyz * s_5.y)) - lens_5.z.xyz));
}

vec2 rows(S2_Lens lens_6, vec2 uv_2) {
    return ((lens_6.rows.x > 0.5) ? vec2(uv_2.x, (1.0 - uv_2.y)) : uv_2);
}

float depth_height(S2_Lens lens_7, highp sampler2D depth_3, ivec2 at_2) {
    ivec2 z_3 = ivec2(uvec2(textureSize(depth_3, 0).xy));
    ivec2 i_10 = min(max(at_2, ivec2(0)), (z_3 - ivec2(1)));
    vec2 _e19 = rows(lens_7, ((vec2(vec2(i_10)) + vec2(0.5)) / vec2(vec2(z_3))));
    vec3 _e20 = ray(lens_7, _e19);
    vec4 _e22 = texelFetch(depth_3, i_10, 0);
    float back_2 = (1.0 - _e22.x);
    if ((back_2 <= 1e-7)) {
        return 60000.0;
    }
    float _e29 = along(lens_7, _e20);
    float _e30 = far(lens_7, back_2, _e29);
    float c_7 = (dot(_e20, lens_7.up.xyz) * _e30);
    return ((lens_7.up.w + c_7) + (((_e30 * _e30) - (c_7 * c_7)) / (2.0 * lens_7.a.w)));
}

vec4 sheet_at(S2_Lens lens_8, highp sampler2D depth_4, highp sampler2D sheet_1, vec2 uv_3) {
    vec4 s_6 = textureLod(sheet_1, vec2(uv_3), 0.0);
    {
        float _e15 = depth_height(lens_8, depth_4, ivec2(ivec2((uv_3 * vec2(vec2(ivec2(uvec2(textureSize(depth_4, 0).xy))))))));
        return vec4(s_6.xyz, _e15);
    }
}

bool tells(S2_Lens lens_9, highp sampler2D depth_5, vec2 uv_4, float h_2, vec3 d_4, float dist) {
    if ((h_2 > 50000.0)) {
        return false;
    }
    if (((h_2 < -90.0) || (dist > 200000.0))) {
        return true;
    }
    ivec2 z_4 = ivec2(uvec2(textureSize(depth_5, 0).xy));
    float steep = max(-(dot(d_4, normalize(((lens_9.up.xyz * (lens_9.up.w + lens_9.a.w)) + (d_4 * dist))))), 0.002);
    float _e40 = back_at(depth_5, ivec2(ivec2((uv_4 * vec2(vec2(z_4))))), (z_4 - ivec2(1)));
    float _e41 = along(lens_9, d_4);
    float _e42 = far(lens_9, _e40, _e41);
    if (((h_2 > 0.0) && (_e42 < (dist * ((h_2 > 4.0) ? 0.985 : 0.85))))) {
        return false;
    }
    return (_e42 < ((dist * 1.05) + ((max(-(h_2), 0.0) * 1.3) / steep)));
}

vec4 corners(highp sampler2D depth_6, highp sampler2D sheet_2, vec2 uv_5) {
    ivec2 z = ivec2(0);
    z = ivec2(uvec2(textureSize(sheet_2, 0).xy));
    {
        z = ivec2(uvec2(textureSize(depth_6, 0).xy));
    }
    ivec2 _e8 = z;
    vec2 at_5 = ((uv_5 * vec2(vec2(_e8))) - vec2(0.5));
    return vec4(floor(at_5), (at_5 - floor(at_5)));
}

float corner_height(S2_Lens lens_10, highp sampler2D depth_7, ivec2 i_2) {
    {
        float _e4 = depth_height(lens_10, depth_7, i_2);
        return _e4;
    }
}

float shore_mix(vec4 h_3, vec2 q_12) {
    vec4 w_4 = (vec4(((1.0 - q_12.x) * (1.0 - q_12.y)), (q_12.x * (1.0 - q_12.y)), ((1.0 - q_12.x) * q_12.y), (q_12.x * q_12.y)) * (vec4(1.0) - step(vec4(50000.0), h_3)));
    float n_1 = (((w_4.x + w_4.y) + w_4.z) + w_4.w);
    if ((n_1 < 0.001)) {
        return -61.0;
    }
    return (dot(clamp(h_3, vec4(-60.0), vec4(60.0)), w_4) / n_1);
}

float shore_at(S2_Lens lens_11, highp sampler2D depth_8, highp sampler2D sheet_4, vec2 uv_6) {
    vec4 _e4 = corners(depth_8, sheet_4, uv_6);
    ivec2 i_11 = ivec2(ivec2(_e4.xy));
    float _e8 = corner_height(lens_11, depth_8, i_11);
    float _e13 = corner_height(lens_11, depth_8, (i_11 + ivec2(1, 0)));
    float _e18 = corner_height(lens_11, depth_8, (i_11 + ivec2(0, 1)));
    float _e23 = corner_height(lens_11, depth_8, (i_11 + ivec2(1, 1)));
    vec4 h_9 = vec4(_e8, _e13, _e18, _e23);
    float _e26 = shore_mix(h_9, _e4.zw);
    return _e26;
}

S2_Far sheet_far(S2_Lens lens_12, highp sampler2D depth_9, highp sampler2D sheet_5, vec2 uv_7, vec3 d_5, float dist_1) {
    vec4 s = vec4(0.0);
    {
        vec4 _e7 = sheet_at(lens_12, depth_9, sheet_5, uv_7);
        s = _e7;
        float _e10 = s.w;
        bool _e11 = tells(lens_12, depth_9, uv_7, _e10, d_5, dist_1);
        if (_e11) {
            vec4 _e12 = s;
            float _e13 = shore_at(lens_12, depth_9, sheet_5, uv_7);
            return S2_Far(_e12, _e13);
        }
        return S2_Far(vec4(0.0, 0.0, 0.0, 60000.0), -61.0);
    }
}

bool land_before(S2_Lens lens_13, highp sampler2D depth_10, vec2 uv_8, vec3 d_6, float dist_2) {
    ivec2 z_5 = ivec2(uvec2(textureSize(depth_10, 0).xy));
    float _e15 = back_at(depth_10, ivec2(ivec2((uv_8 * vec2(vec2(z_5))))), (z_5 - ivec2(1)));
    float _e16 = along(lens_13, d_6);
    float _e17 = far(lens_13, _e15, _e16);
    return (_e17 < (dist_2 * 0.85));
}

vec2 seen_at(S2_Lens lens_14, vec3 p_2) {
)"
R"(    return (((((vec2(dot(p_2, lens_14.x.xyz), dot(p_2, lens_14.y.xyz)) / vec2(max(-(dot(p_2, lens_14.z.xyz)), 0.001))) / lens_14.wide.xy) + lens_14.wide.zw) * 0.5) + vec2(0.5));
}

vec3 bed_under(S2_Lens lens_15, highp sampler2D depth_11, highp sampler2D sheet_6, vec3 p_3, vec3 up, float height_var, vec2 uv_9) {
    vec2 r = vec2(0.0);
    float inside = 0.0;
    vec3 b_1 = vec3(0.0);
    float h_4 = 0.0;
    int pass = 0;
    r = uv_9;
    b_1 = p_3;
    h_4 = ((height_var > 50000.0) ? -60.0 : min(height_var, -0.5));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e60 = pass;
            pass = (_e60 + 1);
        }
        loop_init_1 = false;
        int _e22 = pass;
        if ((_e22 < 3)) {
        } else {
            break;
        }
        {
            float _e24 = h_4;
            b_1 = (p_3 + (up * _e24));
            vec3 _e27 = b_1;
            vec2 _e28 = seen_at(lens_15, _e27);
            vec2 e = min(_e28, (vec2(1.0) - _e28));
            inside = smoothstep(0.002, 0.05, min(e.x, e.y));
            float _e39 = inside;
            if ((_e39 <= 0.0)) {
                return vec3(uv_9, 0.0);
            }
            vec2 _e44 = rows(lens_15, _e28);
            r = clamp(_e44, vec2(0.002), vec2(0.998));
            vec2 _e50 = r;
            vec4 _e51 = sheet_at(lens_15, depth_11, sheet_6, _e50);
            float a = _e51.w;
            if ((a > -0.02)) {
                return vec3(uv_9, 0.0);
            }
            h_4 = max(a, -9000.0);
        }
    }
    vec2 _e62 = r;
    float _e63 = inside;
    vec2 _e64 = r;
    vec3 _e65 = b_1;
    float _e67 = ground_far(lens_15, depth_11, _e64, normalize(_e65));
    vec3 _e68 = b_1;
    return vec3(_e62, (_e63 * smoothstep(0.35, 0.15, abs(((_e67 / length(_e68)) - 1.0)))));
}

S4_Shore shore(S2_Lens lens_16, highp sampler2D depth_12, highp sampler2D sheet_7, S4_Place place_var) {
    vec4 s_1 = vec4(0.0);
    float h_5 = -60.0;
    vec3 below = vec3(0.0);
    bool local = false;
    bool local_1 = false;
    below = vec3(place_var.uv, 0.0);
    if ((lens_16.more.x > 0.0)) {
        if ((place_var.dist > 80.0)) {
            S2_Far _e25 = sheet_far(lens_16, depth_12, sheet_7, place_var.uv, -(place_var.eye), place_var.dist);
            s_1 = _e25.sheet;
            h_5 = _e25.shore;
            float _e29 = shore_at(lens_16, depth_12, sheet_7, place_var.uv);
            if ((_e29 > 0.0)) {
                local = (ivec2(uvec2(textureSize(depth_12, 0).xy)).x >= int((lens_16.size.x * 0.9)));
            } else {
                local = false;
            }
            bool _e44 = local;
            if (_e44) {
                bool _e51 = land_before(lens_16, depth_12, place_var.uv, -(place_var.eye), place_var.dist);
                local_1 = _e51;
            } else {
                local_1 = false;
            }
            bool _e53 = local_1;
            if (_e53) {
                s_1.w = _e29;
                h_5 = _e29;
            }
        } else {
            vec4 _e56 = sheet_at(lens_16, depth_12, sheet_7, place_var.uv);
            s_1 = _e56;
            float _e58 = shore_at(lens_16, depth_12, sheet_7, place_var.uv);
            h_5 = _e58;
        }
        if ((place_var.dist > 200.0)) {
            float _e65 = s_1.w;
            vec3 _e67 = bed_under(lens_16, depth_12, sheet_7, place_var.still, place_var.up, _e65, place_var.uv);
            below = _e67;
            float _e69 = below.z;
            below.z = (_e69 * smoothstep(200.0, 500.0, place_var.dist));
            float _e76 = below.z;
            if ((_e76 > 0.0)) {
                vec3 _e79 = below;
                vec4 _e81 = sheet_at(lens_16, depth_12, sheet_7, _e79.xy);
                float _e83 = s_1.w;
                if ((_e83 > 50000.0)) {
                    s_1 = _e81;
                } else {
                    vec4 _e86 = s_1;
                    float _e88 = below.z;
                    s_1 = mix(_e86, _e81, _e88);
                }
            }
        }
    }
    float _e91 = s_1.w;
    bool none = (_e91 > 50000.0);
    if (none) {
        s_1 = vec4(0.0, 0.0, 0.0, -4000.0);
    }
    vec4 _e99 = s_1;
    float _e100 = h_5;
    vec3 _e101 = below;
    return S4_Shore(_e99, _e100, _e101, none);
}

float shore_far(S2_Lens lens_17, highp sampler2D depth_13, highp sampler2D sheet_8, vec2 uv_10, vec3 d_7, float dist_3) {
    vec4 h_6 = vec4(60000.0);
    int i_3 = 0;
    vec2 z_6 = vec2(vec2(ivec2(uvec2(textureSize(sheet_8, 0).xy))));
    vec2 at_6 = ((uv_10 * z_6) - vec2(0.5));
    vec2 f_3 = floor(at_6);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e50 = i_3;
            i_3 = (_e50 + 1);
        }
        loop_init_2 = false;
        int _e22 = i_3;
        if ((_e22 < 4)) {
        } else {
            break;
        }
        {
            int _e24 = i_3;
            int _e28 = i_3;
            vec2 c_8 = ((clamp((f_3 + vec2(float((_e24 & 1)), float((_e28 >> 1u)))), vec2(0.0), (z_6 - vec2(1.0))) + vec2(0.5)) / z_6);
            vec4 _e44 = sheet_at(lens_17, depth_13, sheet_8, c_8);
            float a_1 = _e44.w;
            bool _e46 = tells(lens_17, depth_13, c_8, a_1, d_7, dist_3);
            if (_e46) {
                int _e47 = i_3;
                h_6[_e47] = a_1;
            }
        }
    }
    vec4 _e52 = h_6;
    float _e54 = shore_mix(_e52, (at_6 - f_3));
    return _e54;
}

vec3 daylight(vec3 sun, vec3 sky, float mu) {
    return (((sun * max(mu, 0.0)) * 0.95) + sky);
}

vec3 sun_under(S2_Lens lens_18, vec3 up_1) {
    float mu_2 = dot(up_1, lens_18.sun.xyz);
    vec3 s_7 = ((lens_18.sun.xyz - (up_1 * mu_2)) * 0.75);
    return normalize((s_7 + (up_1 * sqrt(max((1.0 - dot(s_7, s_7)), 0.05)))));
}

vec3 glow(S2_Lens lens_19, vec3 d_8, float t_1, float depth_14, vec3 up_2, vec3 day) {
    vec3 light_6 = (day * exp((-(lens_19.down.xyz) * depth_14)));
    vec3 e_1 = max((lens_19.lost.xyz - (lens_19.down.xyz * dot(d_8, up_2))), (lens_19.lost.xyz * 0.12));
    vec3 b_2 = ((lens_19.lost.xyz * lens_19.tint.xyz) * exp(((1.25 * dot(d_8, up_2)) / (1.0 + max(dot(d_8, up_2), 0.0)))));
    vec3 _e46 = sun_under(lens_19, up_2);
    float k_2 = ((1.0 + (0.86 * 0.86)) - ((2.0 * 0.86) * dot(d_8, _e46)));
    float beam = ((0.78 * exp((-(depth_14) * 0.018))) * smoothstep(0.02, 0.3, dot(up_2, lens_19.sun.xyz)));
    return (((((light_6 * b_2) * (1.0 + (((beam * (1.0 - (0.86 * 0.86))) / (k_2 * sqrt(k_2))) * 0.24))) * (vec3(1.0) - exp((-(e_1) * t_1)))) / e_1) * 0.0796);
}

vec3 sky_at(S2_Lens lens_20, highp sampler2D sky_1, vec3 r_1, vec3 up_3, float lod) {
    float z_7 = dot(r_1, up_3);
    vec3 h_10 = (r_1 - (up_3 * z_7));
    vec3 s_8 = (lens_20.sun.xyz - (up_3 * dot(lens_20.sun.xyz, up_3)));
    float a_2 = (acos(clamp((dot(h_10, s_8) / max((length(h_10) * length(s_8)), 1e-6)), -1.0, 1.0)) / 3.1415927);
    vec4 _e37 = textureLod(sky_1, vec2(vec2(a_2, sqrt((asin(clamp(z_7, 0.0004, 1.0)) / 1.5707963)))), lod);
    return _e37.xyz;
}

vec3 from_below(S2_Lens lens_21, S4_Light light, highp sampler2D sky_2, S4_Place place_var_1, vec3 m_2, float rough) {
    vec3 back_1 = vec3(0.0);
    vec3 side = vec3(0.0);
    vec3 sum = vec3(0.0);
    int i_4 = 0;
    vec3 l_2 = vec3(0.0);
    vec3 d_12 = -(place_var_1.eye);
    vec3 up_6 = place_var_1.up;
    vec3 _e13 = daylight(light.sun, light.sky, place_var_1.mu);
    back_1 = reflect(d_12, m_2);
    vec3 _e16 = back_1;
    vec3 _e17 = back_1;
    back_1 = (_e16 - (up_6 * max((dot(_e17, up_6) + 0.02), 0.0)));
    vec3 _e25 = back_1;
    vec3 _e29 = glow(lens_21, normalize(_e25), 1000.0, 0.0, up_6, _e13);
    vec3 deep_1 = (_e29 * 1.15);
    side = (d_12 - (up_6 * dot(d_12, up_6)));
    vec3 _e36 = side;
    vec3 _e37 = side;
    side = (_e36 / vec3(max(length(_e37), 0.0001)));
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e130 = i_4;
            i_4 = (_e130 + 1);
        }
        loop_init_3 = false;
        int _e49 = i_4;
        if ((_e49 < 5)) {
        } else {
            break;
        }
        {
            vec3 _e51 = side;
            int _e52 = i_4;
            vec3 n_2 = normalize((m_2 + (((_e51 * (float(_e52) - 2.0)) * rough) * 0.8)));
            vec3 r_4 = refract(d_12, -(n_2), 1.333);
            l_2 = deep_1;
            if ((dot(r_4, r_4) > 0.5)) {
                float ci = max(dot(d_12, n_2), 0.0);
                float ct = dot(r_4, n_2);
                float a_3 = (((1.333 * ci) - ct) / ((1.333 * ci) + ct));
                float b_3 = (((1.333 * ct) - ci) / ((1.333 * ct) + ci));
                float cs = max(dot(r_4, lens_21.sun.xyz), 0.0);
                vec3 _e93 = sky_at(lens_21, sky_2, r_4, up_6, 1.0);
                vec3 above = (_e93 + ((light.sun * 0.3183) * (((pow(cs, 900.0) * 60.0) + (pow(cs, 60.0) * 2.6)) + (pow(cs, 8.0) * 0.3))));
                l_2 = mix((above * 1.07), deep_1, clamp((0.5 * ((a_3 * a_3) + (b_3 * b_3))), 0.0, 1.0));
            }
            vec3 _e124 = sum;
            vec3 _e125 = l_2;
            sum = (_e124 + (_e125 * 0.2));
        }
    }
    vec3 _e132 = sum;
    vec3 _e143 = glow(lens_21, d_12, place_var_1.dist, lens_21.down.w, up_6, _e13);
    return ((_e132 * exp((-(lens_21.lost.xyz) * place_var_1.dist))) + _e143);
}

S4_Foam foam_at(highp sampler2D picture, vec2 p_4, vec2 dx, vec2 dy, vec2 shift, vec2 shift_dx, vec2 shift_dy) {
    vec4 _e20 = textureGrad(picture, vec2(((p_4 / vec2(3.0)) + shift)), ((dx / vec2(3.0)) + shift_dx), ((dy / vec2(3.0)) + shift_dy));
    vec4 _e37 = textureGrad(picture, vec2(((p_4.yx / vec2(12.0)) + vec2(0.3))), (dx.yx / vec2(12.0)), (dy.yx / vec2(12.0)));
    vec4 _e48 = textureGrad(picture, vec2((p_4 / vec2(0.75))), (dx / vec2(0.75)), (dy / vec2(0.75)));
    return S4_Foam(_e20.x, _e37.x, _e48.y);
}

vec2 covered(S4_Foam f_1, float much, float pixel_1) {
    float near_1 = smoothstep(0.02, 0.004, pixel_1);
    float w_5 = mix(((f_1.wide * 0.62) + (f_1.middle * 0.38)), (((f_1.wide * 0.5) + (f_1.middle * 0.3)) + (f_1.fine * 0.28)), near_1);
    float c_9 = (smoothstep((0.95 - much), (1.25 - (much * 0.85)), (w_5 + 0.1)) * smoothstep(0.0, 0.12, much));
    return vec2(mix(c_9, (((much * much) * 0.8) * (0.45 + f_1.middle)), smoothstep(0.6, 3.0, pixel_1)), mix(0.85, (((0.58 + ((0.45 * w_5) * w_5)) + ((0.2 * f_1.middle) * f_1.fine)) + (0.12 * f_1.wide)), smoothstep(0.15, 0.03, pixel_1)));
}

vec3 bed_light(vec3 rgb, vec3 light_1, bool toned) {
    {
        return rgb;
    }
}

vec3 encode(vec3 c_1) {
    {
        return max(c_1, vec3(0.0));
    }
}

vec3 tone(vec3 c_2, bool map) {
    {
        return max(c_2, vec3(0.0));
    }
}

vec3 kept(Air air_2, vec3 light_2) {
    vec3 _e6 = tone(light_2, (air_2.sky.w > 0.5));
    vec3 _e7 = encode(_e6);
    return _e7;
}

vec3 through(Air air_3, vec3 light_3, float metres) {
    float k_3 = exp((-(metres) * air_3.fog.w));
    vec3 _e11 = decode(air_3.fog.xyz);
    return ((light_3 * k_3) + (_e11 * (1.0 - k_3)));
}

float reach_buf0_res(float slope_2, float surf_var_1) {
    float _e5 = u1[2].x;
    return (((surf_var_1 * _e5) * clamp((4.5 * slope_2), 0.08, 0.42)) * smoothstep(0.6, 0.3, slope_2));
}

vec2 place_buf1_(vec3 p_5) {
    vec4 _e3 = u1[0];
    vec4 _e8 = u1[1];
    return vec2(dot(p_5, _e3.xyz), dot(p_5, _e8.xyz));
}

vec2 sheet_uv_buf2_(vec2 q_13, int band_3) {
    vec4 r_5 = u1[(3 + band_3)];
    vec4 _e11 = u1[(8 + band_3)];
    return (_e11.xy + vec2(((r_5.x * q_13.x) + (r_5.y * q_13.y)), ((r_5.x * q_13.y) - (r_5.y * q_13.x))));
}

float caustic_buf3_(highp sampler2DArray slopes, vec2 q_14, float dw, float foot) {
    vec2 c_3 = vec2(0.0);
    int pass_1 = 0;
    vec2 east = vec2(1.0, 0.0);
    vec2 north = vec2(0.0, 1.0);
    int band_4 = 2;
    float _e12 = u1[2].x;
    float bend = ((0.25 * min(dw, 40.0)) * _e12);
    float wide_4 = max(foot, (dw * 0.03));
    float _e20 = u1[5].z;
    float _e28 = u1[6].z;
)"
R"(    vec2 lod_1 = vec2(log2(max((wide_4 * _e20), 1.0)), log2(max((wide_4 * _e28), 1.0)));
    c_3 = q_14;
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e58 = pass_1;
            pass_1 = (_e58 + 1);
        }
        loop_init_4 = false;
        int _e38 = pass_1;
        if ((_e38 < 3)) {
        } else {
            break;
        }
        {
            vec2 _e40 = c_3;
            vec2 _e42 = sheet_uv_buf2_(_e40, 2);
            vec4 _e45 = textureLod(slopes, vec3(_e42, 2), lod_1.x);
            vec2 _e47 = c_3;
            vec2 _e49 = sheet_uv_buf2_(_e47, 3);
            vec4 _e52 = textureLod(slopes, vec3(_e49, 3), lod_1.y);
            c_3 = (q_14 + (bend * (_e45.xy + _e52.xy)));
        }
    }
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e124 = band_4;
            band_4 = (_e124 + 1);
        }
        loop_init_5 = false;
        int _e71 = band_4;
        if ((_e71 < 4)) {
        } else {
            break;
        }
        {
            int _e75 = band_4;
            float l_5 = ((_e75 == 2) ? lod_1.x : lod_1.y);
            int _e79 = band_4;
            float e_2 = ((((_e79 == 2) ? 58.7 : 9.31) / 170.0) * exp2(l_5));
            vec2 _e89 = c_3;
            int _e90 = band_4;
            vec2 _e91 = sheet_uv_buf2_(_e89, _e90);
            int _e92 = band_4;
            vec4 _e93 = textureLod(slopes, vec3(_e91, _e92), l_5);
            vec2 at_7 = _e93.xy;
            vec2 _e95 = c_3;
            int _e99 = band_4;
            vec2 _e100 = sheet_uv_buf2_((_e95 + vec2(e_2, 0.0)), _e99);
            int _e101 = band_4;
            vec4 _e102 = textureLod(slopes, vec3(_e100, _e101), l_5);
            vec2 b_4 = _e102.xy;
            vec2 _e104 = c_3;
            int _e108 = band_4;
            vec2 _e109 = sheet_uv_buf2_((_e104 + vec2(0.0, e_2)), _e108);
            int _e110 = band_4;
            vec4 _e111 = textureLod(slopes, vec3(_e109, _e110), l_5);
            vec2 d_13 = _e111.xy;
            vec2 _e113 = east;
            east = (_e113 - ((b_4 - at_7) * (bend / e_2)));
            vec2 _e118 = north;
            north = (_e118 - ((d_13 - at_7) * (bend / e_2)));
        }
    }
    float _e131 = east.x;
    float _e133 = north.y;
    float _e136 = east.y;
    float _e138 = north.x;
    return (0.42 + (0.62 * min((1.0 / ((max((foot * 2.0), 0.0) + abs(((_e131 * _e133) - (_e136 * _e138)))) + 0.13)), 4.0)));
}

vec4 beach_buf4_(S2_Lens lens_22, S4_Light light_4, highp sampler2D sky_3, S4_Foam bubbles, vec2 slope_3, vec4 film, float pixel_2, vec3 eye, vec3 up_4, float mu_1) {
    vec3 r_2 = vec3(0.0);
    float c_4 = 0.0;
    float thick = 0.8;
    float shines = smoothstep(-0.02, 0.02, mu_1);
    vec4 _e16 = u1[0];
    vec4 _e23 = u1[1];
    vec3 n_3 = normalize(((up_4 - (_e16.xyz * slope_3.x)) - (_e23.xyz * slope_3.y)));
    vec3 ambient = (light_4.sky + light_4.lamp);
    float nv = clamp(dot(n_3, eye), 0.004, 1.0);
    float mirror = ((0.02 + (0.98 * pow((1.0 - nv), 5.0))) * film.w);
    r_2 = reflect(-(eye), n_3);
    vec3 _e49 = r_2;
    vec3 _e50 = r_2;
    r_2 = normalize((_e49 + ((up_4 * max(0.0, (0.01 - dot(_e50, up_4)))) * 1.4)));
    vec3 half_ = normalize((eye + lens_22.sun.xyz));
    float ch = max(dot(n_3, half_), 0.001);
    float c2_ = (ch * ch);
    float a2_ = mix(0.03, 0.006, film.w);
    float spread = (exp((-((1.0 - c2_)) / (c2_ * a2_))) / (((3.14159 * a2_) * c2_) * c2_));
    float glint = min((((spread * (0.02 + (0.98 * pow((1.0 - max(dot(eye, half_), 0.0)), 5.0)))) / ((4.0 * max(nv, 0.1)) * max(mu_1, 0.1))) * max(dot(n_3, lens_22.sun.xyz), 0.0)), 6.0);
    vec3 _e112 = r_2;
    vec3 _e114 = sky_at(lens_22, sky_3, _e112, up_4, 1.5);
    vec3 shine = ((_e114 * mirror) + (((light_4.sun * glint) * shines) * film.w));
    float much_1 = min(film.y, 1.0);
    if ((much_1 > 0.004)) {
        vec2 _e131 = covered(bubbles, much_1, pixel_2);
        c_4 = (_e131.x * 0.94);
        thick = _e131.y;
    }
    float _e140 = thick;
    vec3 white = (((vec3(0.62, 0.64, 0.65) * _e140) * (((light_4.sun * max(((mu_1 * 0.72) + 0.28), 0.0)) * shines) + ambient)) / vec3(3.14159));
    vec3 silt = ((vec3(0.2, 0.2, 0.16) * ((light_4.sun * max(mu_1, 0.0)) + ambient)) / vec3(3.14159));
    float mud = (1.0 - exp((-(film.x) * 6.0)));
    float dark = (1.0 - (0.42 * film.z));
    float _e189 = c_4;
    float a_4 = (1.0 - (((dark * (1.0 - mud)) * (1.0 - min(mirror, 1.0))) * (1.0 - _e189)));
    if ((a_4 <= 0.002)) {
        return vec4(0.0);
    }
    float _e204 = c_4;
    float _e208 = c_4;
    return vec4(((((((silt * mud) * (1.0 - mirror)) + shine) * (1.0 - _e204)) + (white * _e208)) / vec3(a_4)), a_4);
}

vec4 level_at_buf5_(highp sampler2D bed_8, vec2 q_15, int l_3) {
    vec4 _e13 = u3[l_3];
    vec2 u_1 = ((q_15 / vec2((2.0 * exp2(float((2 * l_3)))))) + _e13.xy);
    vec2 f_4 = floor(u_1);
    vec4 _e21 = u3[l_3];
    ivec2 i_12 = ((ivec2(ivec2(f_4)) + ivec2(ivec2(_e21.zw))) + ivec2(128));
    vec2 w_6 = (u_1 - f_4);
    vec4 _e32 = cell(bed_8, i_12.x, i_12.y, l_3);
    vec4 _e37 = cell(bed_8, (i_12.x + 1), i_12.y, l_3);
    vec4 near_2 = mix(_e32, _e37, w_6.x);
    vec4 _e44 = cell(bed_8, i_12.x, (i_12.y + 1), l_3);
    vec4 _e51 = cell(bed_8, (i_12.x + 1), (i_12.y + 1), l_3);
    vec4 far_var_1 = mix(_e44, _e51, w_6.x);
    return mix(near_2, far_var_1, w_6.y);
}

vec4 both_buf6_(highp sampler2D bed_9, vec2 q_16, float level_5) {
    int l_6 = int(floor(level_5));
    float t_5 = smoothstep(0.65, 1.0, (level_5 - float(l_6)));
    vec4 _e10 = level_at_buf5_(bed_9, q_16, l_6);
    if (((t_5 > 0.0) && (l_6 < 5))) {
        vec4 _e18 = level_at_buf5_(bed_9, q_16, (l_6 + 1));
        return mix(_e10, _e18, t_5);
    }
    return _e10;
}

vec2 open_buf7_(highp sampler2D bed_10, vec2 q_17, float level_6, vec2 rise_3) {
    vec4 _e4 = both_buf6_(bed_10, q_17, level_6);
    return vec2(_e4.y, (smoothstep(0.35, 0.8, _e4.y) * smoothstep(-0.7, 0.5, (-(dot(rise_3, _e4.zw)) / (length(rise_3) + 0.004)))));
}

vec2 beach_open_buf8_(highp sampler2D bed_11, vec2 q_18, float level_7, vec2 rise_4, float h_7) {
    vec2 o_1 = vec2(0.0);
    int i_5 = 0;
    float b_5 = max(length(rise_4), 0.03);
    float far_var_2 = ((clamp(h_7, 0.0, 2.0) / b_5) + 6.0);
    vec2 a_5 = (-(rise_4) / vec2(b_5));
    vec2 s_9 = vec2(-(a_5.y), a_5.x);
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            int _e55 = i_5;
            i_5 = (_e55 + 1);
        }
        loop_init_6 = false;
        int _e27 = i_5;
        if ((_e27 < 5)) {
        } else {
            break;
        }
        {
            int _e29 = i_5;
            float k_4 = (float(_e29) - 2.0);
            vec2 _e33 = o_1;
            vec2 _e52 = open_buf7_(bed_11, (q_18 + ((((a_5 * (1.0 - ((0.09 * k_4) * k_4))) + ((s_9 * k_4) * 0.45)) * far_var_2) * (1.0 + (0.2 * abs(k_4))))), level_7, rise_4);
            o_1 = (_e33 + _e52);
        }
    }
    vec2 _e57 = o_1;
    return (_e57 * 0.2);
}

float sea_waves_noise_buf9_(vec2 q_19, int which_1, vec2 wide_2, float t_2, uint seed_3) {
    vec4 _e9 = u1[(21 + which_1)];
    vec4 _e19 = u1[(13 + which_1)];
    float _e24 = noise(ivec3(ivec2(ivec2(_e9.xy)), 0), vec3((_e19.xy + (q_19 / wide_2)), t_2), seed_3);
    return _e24;
}

S5_Swash swash_buf10_(vec2 q_20, float z_1, vec2 rise_5, float surf_var_2, float pixel_3) {
    float phase = 0.0;
    float set = 0.0;
    float b_6 = length(rise_5);
    float _e6 = reach_buf0_res(b_6, surf_var_2);
    if (((_e6 < 0.004) || (z_1 > (_e6 * 2.2)))) {
        return S5_Swash(vec4(0.0), vec2(0.0));
    }
    float _e23 = sea_waves_noise_buf9_(q_20, 2, vec2(137.0), 0.5, 411u);
    float _e29 = sea_waves_noise_buf9_(q_20, 3, vec2(41.0), 0.5, 413u);
    float n_4 = (_e23 + (0.4 * _e29));
    float _e36 = u1[0].w;
    phase = ((_e36 / 8.98246) + (n_4 * 0.55));
    float near_3 = smoothstep(2.0, 0.5, pixel_3);
    float _e49 = phase;
    float _e53 = sea_waves_noise_buf9_(q_20, 4, vec2(71.0), (_e49 * 0.61), 412u);
    float _e61 = phase;
    float _e65 = sea_waves_noise_buf9_(q_20, 5, vec2(19.0), (_e61 * 0.83), 414u);
    set = clamp(((0.85 + (0.55 * _e53)) + (0.3 * _e65)), 0.35, 1.45);
    if ((near_3 > 0.0)) {
        float _e75 = phase;
        float _e81 = phase;
        float _e85 = sea_waves_noise_buf9_(q_20, 6, vec2(12.0), (_e81 * 0.3), 415u);
        phase = (_e75 + ((0.05 * near_3) * _e85));
        float _e88 = set;
        float _e92 = phase;
        float _e96 = sea_waves_noise_buf9_(q_20, 6, vec2(12.0), (_e92 * 0.4), 416u);
        float _e102 = phase;
        float _e106 = sea_waves_noise_buf9_(q_20, 7, vec2(6.0), (_e102 * 0.6), 417u);
        set = (_e88 * (1.0 + (near_3 * ((0.2 * _e96) + (0.13 * _e106)))));
    }
    float _e114 = phase;
    float u_2 = fract(_e114);
    float x_1 = pow(min((u_2 / 0.93), 1.0), 0.65);
    float way_var_1 = ((4.0 * x_1) * (1.0 - x_1));
    float up_7 = (smoothstep(0.0, 0.05, u_2) * (1.0 - smoothstep(0.22, 0.42, u_2)));
    float _e136 = set;
    float top = ((_e6 * _e136) * ((way_var_1 * 1.06) - 0.06));
    float s_10 = ((top - z_1) / max(b_6, 0.02));
    float wall = max((pixel_3 * 0.7), 0.03);
    float share_1 = smoothstep(-(wall), wall, s_10);
    float film_2 = (max((top - z_1), 0.0) * mix(0.22, 0.5, up_7));
    float foam_2 = (share_1 * ((mix(0.42, 1.05, up_7) * exp((-(max(s_10, 0.0)) / mix(0.22, 1.1, up_7)))) + ((mix(0.16, 0.62, up_7) * (1.0 - (0.45 * u_2))) * exp((-(max(s_10, 0.0)) / 7.0)))));
    float _e194 = sea_waves_noise_buf9_(q_20, 5, vec2(19.0), 0.5, 418u);
    float edge_3 = (_e6 * (1.28 + (0.18 * _e194)));
    float wet_2 = smoothstep((edge_3 * 1.12), (edge_3 * 0.9), z_1);
    return S5_Swash(vec4(film_2, foam_2, max(wet_2, share_1), max(share_1, ((wet_2 * mix(0.8, 0.3, up_7)) * exp(((-2.5 * max((z_1 - max(top, 0.0)), 0.0)) / _e6))))), ((rise_5 / vec2(max(b_6, 0.001))) * ((_e6 / max(b_6, 0.05)) * way_var_1)));
}

float height_buf11_res(highp sampler2D bed_12, vec2 q_21, float level_8) {
    vec4 _e3 = both_buf6_(bed_12, q_21, level_8);
    return _e3.x;
}

vec3 soft_buf12_res(highp sampler2D bed_13, vec2 q_22, float level_9) {
    float e_3 = exp2((2.0 * floor(level_9)));
    float _e11 = height_buf11_res(bed_13, (q_22 + vec2(-(e_3), -(e_3))), level_9);
    float _e15 = height_buf11_res(bed_13, (q_22 + vec2(e_3, -(e_3))), level_9);
    float _e19 = height_buf11_res(bed_13, (q_22 + vec2(-(e_3), e_3)), level_9);
    float _e22 = height_buf11_res(bed_13, (q_22 + vec2(e_3, e_3)), level_9);
    return vec3(((((_e11 + _e15) + _e19) + _e22) * 0.25), ((((_e15 + _e22) - _e11) - _e19) / (4.0 * e_3)), ((((_e19 + _e22) - _e11) - _e15) / (4.0 * e_3)));
}

vec4 front_buf13_(vec2 q_23, float soft_var_3, float wide_3) {
    float grow_1 = 0.0;
    float _e13 = u1[2].x;
    float share_2 = ((smoothstep(8.0, 3.0, soft_var_3) * smoothstep(-0.35, 0.05, soft_var_3)) * _e13);
    if ((share_2 <= 0.0)) {
        return vec4(0.0);
    }
    float _e24 = sea_waves_noise_buf9_(q_23, 2, vec2(137.0), 0.5, 411u);
    float _e30 = sea_waves_noise_buf9_(q_23, 3, vec2(41.0), 0.5, 413u);
    float n_5 = (_e24 + (0.4 * _e30));
    float _e37 = u1[0].w;
    float _e43 = u1[1].w;
    float _e51 = u1[2].z;
    float phase_1 = (((_e37 + ((2.0 * sqrt((max(soft_var_3, 0.0) / _e43))) / _e51)) / 8.98246) + (n_5 * 0.55));
    float u_3 = fract(phase_1);
    float low_1 = max(soft_var_3, 0.0);
    float _e68 = sea_waves_noise_buf9_(q_23, 4, vec2(71.0), (phase_1 * 0.61), 412u);
    float _e79 = sea_waves_noise_buf9_(q_23, 5, vec2(19.0), (phase_1 * 0.83), 414u);
    float set_1 = clamp(((0.8 + (1.15 * _e68)) + (0.6 * _e79)), 0.06, 1.4);
    float high_2 = ((min(((0.42 * low_1) + 0.1), 0.8) * set_1) * share_2);
    float face = smoothstep((1.0 - wide_3), 1.0, u_3);
    float back_3 = exp((-(u_3) * 4.6));
    float breaks = (smoothstep(2.3, 1.0, low_1) * smoothstep(0.2, 0.6, set_1));
    float e_4 = clamp((((u_3 - 1.0) + wide_3) / wide_3), 0.0, 1.0);
    if ((soft_var_3 > 0.02)) {
)"
R"(        float _e133 = u1[1].w;
        float _e139 = u1[2].z;
        grow_1 = ((high_2 * ((((6.0 * e_4) * (1.0 - e_4)) / wide_3) - (4.6 * back_3))) / ((sqrt((_e133 * soft_var_3)) * _e139) * 8.98246));
    }
    float wash = (smoothstep(0.55, 0.12, soft_var_3) * (0.3 + (0.62 * exp((-(u_3) * 2.6)))));
    float _e182 = grow_1;
    return vec4((high_2 * ((face + back_3) - 0.22)), (share_2 * max(((breaks * min((set_1 * 1.25), 1.2)) * (max((face * face), exp((-(u_3) * 6.5))) + 0.05)), (wash * 1.1))), (share_2 * max(breaks, (wash * 8.0))), _e182);
}

vec4 surf_buf14_(vec2 q_24, float soft_var_4) {
    vec4 _e3 = front_buf13_(q_24, soft_var_4, 0.12);
    return _e3;
}

float shoal_buf15_(int band_5, float d_9, float open_var_3) {
    float _e11 = u1[(3 + band_5)].w;
    return ((1.0 - exp((-(max(d_9, 0.0)) / _e11))) * ((band_5 > 2) ? mix(0.4, 1.0, open_var_3) : open_var_3));
}

float gust_buf16_(vec2 q_25, float pixel_4) {
    float g_1 = 0.0;
    float a_6 = smoothstep(400.0, 130.0, pixel_4);
    float b_7 = smoothstep(90.0, 30.0, pixel_4);
    if ((a_6 > 0.0)) {
        float _e12 = g_1;
        float _e22 = u1[0].w;
        float _e26 = sea_waves_noise_buf9_(q_25, 0, vec2(1900.0, 900.0), (_e22 * 0.004), 401u);
        g_1 = (_e12 + ((0.3 * a_6) * _e26));
    }
    if ((b_7 > 0.0)) {
        float _e31 = g_1;
        float _e41 = u1[0].w;
        float _e45 = sea_waves_noise_buf9_(q_25, 1, vec2(430.0, 270.0), (_e41 * 0.012), 402u);
        g_1 = (_e31 + ((0.35 * b_7) * _e45));
    }
    float _e48 = g_1;
    return clamp((1.0 + _e48), 0.5, 1.5);
}

S5_Slope sloped_buf17_(highp sampler2DArray moves_1, highp sampler2DArray slopes_1, vec2 q_26, float d_10, float pixel_5, float open_var_4) {
    vec2 s_2 = vec2(0.0);
    vec2 v_1 = vec2(0.0);
    float foam = 0.0;
    int band_6 = 0;
    float _e14 = u1[2].y;
    v_1 = vec2(_e14);
    float _e19 = gust_buf16_(q_26, pixel_5);
    bool loop_init_7 = true;
    while(true) {
        if (!loop_init_7) {
            int _e93 = band_6;
            band_6 = (_e93 + 1);
        }
        loop_init_7 = false;
        int _e23 = band_6;
        if ((_e23 < 5)) {
        } else {
            break;
        }
        {
            int _e25 = band_6;
            float _e26 = shoal_buf15_(_e25, d_10, open_var_4);
            int _e27 = band_6;
            float a_7 = (_e26 * ((_e27 > 2) ? _e19 : 1.0));
            int _e33 = band_6;
            vec2 _e34 = sheet_uv_buf2_(q_26, _e33);
            int _e36 = band_6;
            float _e41 = u1[(3 + _e36)].z;
            float mean = smoothstep(24.0, 64.0, (pixel_5 * _e41));
            int _e46 = band_6;
            vec4 _e47 = texture(slopes_1, vec3(_e34, _e46));
            int _e50 = band_6;
            vec4 _e52 = textureLod(slopes_1, vec3(vec2(0.5), _e50), 16.0);
            vec4 t_6 = mix(_e47, vec4(0.0, 0.0, _e52.zw), mean);
            vec2 _e58 = s_2;
            s_2 = (_e58 + (t_6.xy * a_7));
            vec2 _e62 = v_1;
            v_1 = (_e62 + ((max((t_6.zw - (t_6.xy * t_6.xy)), vec2(0.0)) * a_7) * a_7));
            int _e74 = band_6;
            if ((_e74 < 3)) {
                float _e77 = foam;
                int _e78 = band_6;
                vec4 _e79 = texture(moves_1, vec3(_e34, _e78));
                int _e83 = band_6;
                vec4 _e85 = textureLod(moves_1, vec3(vec2(0.5), _e83), 16.0);
                foam = (_e77 + (((mix(_e79.w, _e85.w, mean) * a_7) * a_7) * _e19));
            }
        }
    }
    vec2 _e95 = s_2;
    float _e99 = u1[2].x;
    vec2 _e101 = v_1;
    float _e105 = u1[2].x;
    float _e110 = foam;
    return S5_Slope((_e95 * _e99), ((_e101 * _e105) + vec2(2e-5)), _e110);
}

S4_Seen surface_buf18_(S2_Lens lens_23, highp sampler2DArray moves_2, highp sampler2DArray slopes_2, highp sampler2D bed_14, highp sampler2D sky_4, highp sampler2D bubbles_1, highp sampler2D depth_15, highp sampler2D sheet_9, highp sampler2D marks, S4_Corner corner_var_4, S4_Place place_var_2, S4_Light light_5, bool toned_1) {
    vec4 ground = vec4(0.0);
    float far_var = 0.0;
    float high = 0.0;
    float deep = 4000.0;
    float soft_var_5 = 4000.0;
    vec2 rise_6 = vec2(0.0);
    vec2 open_var_5 = vec2(1.0);
    vec2 way_var = vec2(0.0);
    float around = 0.0;
    int i_6 = 0;
    vec4 mark = vec4(0.0, 0.0, 0.0, 1.0);
    float foam_1 = 0.0;
    vec4 bed_there = vec4(0.0);
    float share = 0.0;
    float fade = 0.0;
    vec4 film_1 = vec4(0.0);
    float wet_1 = 0.0;
    float edge = 0.0;
    float cover = 1.0;
    float w = 0.0;
    float edge_1 = 0.0;
    int i_7 = 0;
    bool local_2 = false;
    vec3 level_eye = vec3(0.0);
    vec3 w_1 = vec3(0.0);
    vec3 r_3 = vec3(0.0);
    vec3 k_1 = vec3(0.34, 0.055, 0.022);
    vec3 deep_colour = vec3(0.0);
    float clear = 1.0;
    vec3 water = vec3(0.0);
    float skin = 1.0;
    float t_3 = 0.12;
    float was = 0.0;
    float hit = -1.0;
    float edge_2 = 1.0;
    vec4 s_3 = vec4(0.0);
    int i_8 = 0;
    bool local_3 = false;
    float sure = 0.0;
    vec3 lit = vec3(0.0);
    float near = 0.0;
    float net = 1.0;
    vec3 l_4 = vec3(0.0);
    float sag = 0.0;
    vec3 eye_2 = place_var_2.eye;
    vec3 up_8 = place_var_2.up;
    vec2 uv_13 = place_var_2.uv;
    float dist_4 = place_var_2.dist;
    float mu_3 = place_var_2.mu;
    float pixel_6 = (dist_4 * lens_23.b.w);
    vec2 _e28 = place_buf1_(place_var_2.still);
    bool below_1 = (lens_23.lost.w > 0.5);
    bool has_sheet = (lens_23.more.x > 0.0);
    S4_Shore _e37 = shore(lens_23, depth_15, sheet_9, place_var_2);
    ground = _e37.sheet;
    float nu = max(dot(up_8, eye_2), 0.002);
    if (has_sheet) {
        high = (smoothstep(0.12, 0.35, dot(up_8, eye_2)) * smoothstep(80.0, 300.0, dist_4));
        if (_e37.none) {
            high = 0.0;
        }
        float _e64 = high;
        far_var = max(max(smoothstep(4000.0, 8000.0, dist_4), (1.0 - lens_23.more.z)), _e64);
    }
    if ((lens_23.rows.y > 0.5)) {
        far_var = 1.0;
    }
    float _e81 = level_of(_e28, pixel_6);
    float smooth_ = min((max(_e81, 0.5) + 1.0), 5.0);
    float _e88 = far_var;
    if ((_e88 < 1.0)) {
        float _e91 = height_buf11_res(bed_14, _e28, _e81);
        deep = -(_e91);
        float _e93 = deep;
        if (((_e93 < 20.0) && (dist_4 < 4000.0))) {
            vec3 _e99 = soft_buf12_res(bed_14, _e28, smooth_);
            soft_var_5 = -(_e99.x);
            rise_6 = _e99.yz;
        }
    }
    if ((((lens_23.rows.y <= 0.5) && (lens_23.more.z > 0.0)) && (dist_4 < 20000.0))) {
        if ((dist_4 < 4000.0)) {
            vec3 _e120 = soft_buf12_res(bed_14, _e28, smooth_);
            way_var = _e120.yz;
        }
        vec2 _e122 = way_var;
        vec2 _e123 = open_buf7_(bed_14, _e28, _e81, _e122);
        open_var_5 = mix(_e123, vec2(1.0), smoothstep(10000.0, 20000.0, dist_4));
    }
    if (!(has_sheet)) {
        float _e131 = deep;
        ground = vec4(0.32, 0.27, 0.19, -(_e131));
    }
    float _e137 = far_var;
    if ((_e137 > 0.0)) {
        float _e140 = deep;
        float _e142 = ground.w;
        float _e144 = far_var;
        deep = mix(_e140, -(_e142), _e144);
        vec2 z_8 = (vec2(3.5) / vec2(vec2(ivec2(uvec2(textureSize(sheet_9, 0).xy)))));
        bool loop_init_8 = true;
        while(true) {
            if (!loop_init_8) {
                int _e182 = i_6;
                i_6 = (_e182 + 1);
            }
            loop_init_8 = false;
            int _e158 = i_6;
            if ((_e158 < 4)) {
            } else {
                break;
            }
            {
                int _e160 = i_6;
                int _e166 = i_6;
                vec2 to = vec2(((_e160 < 2) ? 1.0 : -1.0), (((_e166 & 1) == 0) ? 1.0 : -1.0));
                float _e175 = around;
                float _e179 = shore_far(lens_23, depth_15, sheet_9, (uv_13 + (z_8 * to)), -(eye_2), dist_4);
                around = (_e175 + _e179);
            }
        }
        float _e184 = soft_var_5;
        float _e185 = around;
        float _e188 = far_var;
        soft_var_5 = mix(_e184, (-0.25 * _e185), _e188);
    }
    if ((lens_23.more.y > 0.0)) {
        vec4 _e201 = textureLod(marks, vec2(uv_13), 0.0);
        mark = _e201;
    }
    float _e203 = mark.x;
    float still_1 = (1.0 - smoothstep(0.0, 0.35, _e203));
    float _e209 = deep;
    float _e219 = open_var_5.x;
    S5_Slope _e220 = sloped_buf17_(moves_2, slopes_2, _e28, max(_e209, ((60.0 * smoothstep(20.0, 200.0, pixel_6)) + 0.02)), pixel_6, _e219);
    float _e221 = soft_var_5;
    vec4 _e222 = surf_buf14_(_e28, _e221);
    float _e224 = open_var_5.y;
    vec4 surf_var_3 = (_e222 * _e224);
    vec2 _e226 = rise_6;
    float _e238 = far_var;
    vec2 lean_in = ((clamp((_e226 * surf_var_3.w), vec2(-0.7), vec2(0.7)) * smoothstep(3.0, 0.6, pixel_6)) * (1.0 - _e238));
    vec2 bent = ((_e220.seen - lean_in) * still_1);
    vec2 rough_1 = (_e220.rough * still_1);
    float _e247 = deep;
    float _e248 = fwidth(_e247);
    float _e249 = soft_var_5;
    float _e250 = fwidth(_e249);
    float fall = max(_e248, _e250);
    float _e257 = far_var;
    float calm = (still_1 * mix(1.0, smoothstep(1.2, 0.5, ((fall * nu) / pixel_6)), _e257));
    float _e264 = u1[1].w;
    float _e265 = soft_var_5;
    float face_1 = (((1.0776 * sqrt((_e264 * max(_e265, 0.02)))) * max(nu, 0.05)) / pixel_6);
    foam_1 = ((_e220.foam + (mix((0.1 * surf_var_3.z), surf_var_3.y, smoothstep(0.5, 2.0, face_1)) * smoothstep(6.0, 1.5, pixel_6))) * calm);
    vec4 _e294 = u1[0];
    vec4 _e301 = u1[1];
    vec3 m_4 = normalize(((up_8 - (_e294.xyz * bent.x)) - (_e301.xyz * bent.y)));
    float _e308 = ground_far(lens_23, depth_15, uv_13, -(eye_2));
    vec3 ground_at = (-(eye_2) * _e308);
    vec3 _e311 = dFdx(ground_at);
    vec3 _e312 = dFdy(ground_at);
    vec3 wall_1 = cross(_e311, _e312);
    float gentle = smoothstep(0.72, 0.88, (abs(dot(wall_1, up_8)) / max(length(wall_1), 1e-12)));
    vec2 _e323 = place_buf1_(ground_at);
    vec2 sand_dx = dFdx(_e323);
    vec2 sand_dy = dFdy(_e323);
    vec2 q_dx = dFdx(_e28);
    vec2 q_dy = dFdy(_e28);
    vec2 _e328 = dFdx(bent);
    vec2 bent_dx = (_e328 * 0.03);
    vec2 _e331 = dFdy(bent);
    vec2 bent_dy = (_e331 * 0.03);
    float shore_width = fwidth(_e37.height);
    float gap = (_e308 - dist_4);
    float gap_width = fwidth(gap);
    float swell = dot((place_var_2.at - place_var_2.still), up_8);
    float _e342 = deep;
    float d1_ = max(_e342, 0.0);
    vec3 down = refract(-(eye_2), m_4, 0.75);
    float steep_1 = max(-(dot(down, up_8)), 0.25);
    vec4 _e352 = ground;
    bed_there = _e352;
    if ((((dist_4 < 2600.0) && has_sheet) && !(below_1))) {
        vec2 _e368 = seen_at(lens_23, (place_var_2.at + (down * min((max((d1_ + swell), 0.0) / steep_1), 60.0))));
        vec2 e_5 = min(_e368, (vec2(1.0) - _e368));
        vec2 _e373 = rows(lens_23, _e368);
        vec2 there = mix(uv_13, clamp(_e373, vec2(0.002), vec2(0.998)), smoothstep(0.002, 0.05, min(e_5.x, e_5.y)));
        vec4 _e386 = sheet_at(lens_23, depth_15, sheet_9, there);
        bed_there = _e386;
        float _e388 = bed_there.w;
        if ((_e388 > swell)) {
            vec4 _e390 = ground;
            bed_there = _e390;
        }
    }
    float _e392 = bed_there.w;
    float dv = max((swell - _e392), 0.0);
    float bed_way = (dv / steep_1);
    vec2 _e400 = place_buf1_((place_var_2.at + (down * bed_way)));
    vec2 bed_step = fwidth(_e400);
    if (below_1) {
        vec3 _e410 = from_below(lens_23, light_5, sky_4, place_var_2, m_4, (sqrt(((rough_1.x + rough_1.y) * 0.5)) + 0.01));
        return S4_Seen(vec4(_e410, 1.0), vec4(0.0), 0.0, 0.0, m_4, 0.0, 0.0);
    }
    wet_1 = place_var_2.wet;
    if (((((has_sheet && (lens_23.more.z > 0.0)) && !(_e37.none)) && (corner_var_4.beach.x > 0.0)) && (_e37.height > -0.17))) {
        float wide_5 = (_e308 * lens_23.b.w);
        float _e449 = level_of(_e323, wide_5);
        vec3 _e456 = soft_buf12_res(bed_14, _e323, min((max(_e449, 0.5) + 1.0), 5.0));
)"
R"(        vec2 slant = _e456.yz;
        float _e459 = height_buf11_res(bed_14, _e323, _e449);
        float h_11 = mix(_e37.height, _e459, 0.8);
        vec2 _e462 = beach_open_buf8_(bed_14, _e323, _e449, slant, h_11);
        S5_Swash _e464 = swash_buf10_(_e323, h_11, slant, _e462.y, wide_5);
        share = (smoothstep(-0.17, 0.03, _e37.height) * smoothstep(0.0, 0.3, corner_var_4.beach.x));
        edge = max(((length(slant) * wide_5) * 2.0), 0.004);
        float _e482 = wet_1;
        float _e483 = share;
        float _e484 = edge;
        float _e486 = edge;
        wet_1 = (_e482 * (1.0 - (_e483 * smoothstep(-(_e484), _e486, (_e37.height - corner_var_4.beach.y)))));
        float _e496 = share;
        share = (_e496 * corner_var_4.beach.z);
        float _e500 = share;
        if ((_e500 > 0.0)) {
            vec4 _e507 = u1[19];
            S4_Foam _e518 = foam_at(bubbles_1, ((_e323 - _e464.slip) + (_e507.xy * 12.0)), sand_dx, sand_dy, vec2(0.0), vec2(0.0), vec2(0.0));
            vec4 _e530 = beach_buf4_(lens_23, light_5, sky_4, _e518, (slant + ((bent * 0.12) * min((_e464.film.x * 12.0), 1.0))), _e464.film, wide_5, eye_2, up_8, mu_3);
            film_1 = _e530;
        }
        fade = (smoothstep(8.5, 5.0, (((place_var_2.mesh * place_var_2.mesh) * lens_23.b.w) / max(lens_23.up.w, 0.3))) * gentle);
    }
    float _e546 = share;
    if ((_e546 >= 1.0)) {
        vec4 _e551 = film_1;
        float _e552 = fade;
        return S4_Seen(vec4(0.0), _e551, 1.0, _e552, m_4, 0.0, dist_4);
    }
    if (has_sheet) {
        w = clamp((shore_width * 0.6), 0.02, 30.0);
        edge_1 = _e37.height;
        if ((dist_4 > 30000.0)) {
            vec2 z_9 = (vec2(1.2) / vec2(vec2(ivec2(uvec2(textureSize(sheet_9, 0).xy)))));
            bool loop_init_9 = true;
            while(true) {
                if (!loop_init_9) {
                    int _e603 = i_7;
                    i_7 = (_e603 + 1);
                }
                loop_init_9 = false;
                int _e578 = i_7;
                if ((_e578 < 4)) {
                } else {
                    break;
                }
                {
                    int _e580 = i_7;
                    int _e586 = i_7;
                    float _e597 = shore_at(lens_23, depth_15, sheet_9, (uv_13 + (z_9 * vec2(((_e580 < 2) ? 1.0 : -1.0), (((_e586 & 1) == 0) ? 1.0 : -1.0)))));
                    if ((_e597 > -60.5)) {
                        float _e600 = edge_1;
                        edge_1 = min(_e600, _e597);
                    }
                }
            }
            float _e605 = w;
            w = clamp(_e605, 0.02, 8.0);
        }
        float _e609 = w;
        float _e610 = w;
        float _e612 = edge_1;
        cover = mix(1.0, smoothstep(_e609, -(_e610), _e612), smoothstep(500.0, 2600.0, dist_4));
        if (((dist_4 < 500.0) && !(_e37.none))) {
            local_2 = (ivec2(uvec2(textureSize(depth_15, 0).xy)).x >= int((lens_23.size.x * 0.9)));
        } else {
            local_2 = false;
        }
        bool _e636 = local_2;
        if (_e636) {
            float g_2 = min(gap_width, (pixel_6 / max(dot(up_8, eye_2), 0.002)));
            float _e642 = cover;
            cover = (_e642 * mix(smoothstep(0.0, max(g_2, 0.0001), gap), 1.0, smoothstep(300.0, 500.0, dist_4)));
        }
        float _e653 = cover;
        float _e654 = wet_1;
        cover = (_e653 * _e654);
        float _e656 = cover;
        if ((_e656 <= 0.0)) {
            vec4 _e661 = film_1;
            float _e662 = share;
            float _e663 = fade;
            return S4_Seen(vec4(0.0), _e661, _e662, _e663, m_4, 0.0, dist_4);
        }
    }
    float spread_1 = ((rough_1.x + rough_1.y) + 1e-5);
    float sg = sqrt((spread_1 * 0.5));
    vec3 sun_1 = light_5.sun;
    vec3 ambient_1 = (light_5.sky + light_5.lamp);
    float shines_1 = smoothstep(-0.02, 0.02, mu_3);
    float mv = dot(m_4, eye_2);
    level_eye = (eye_2 - (up_8 * dot(eye_2, up_8)));
    vec3 _e686 = level_eye;
    vec3 _e687 = level_eye;
    level_eye = (_e686 / vec3(max(length(_e687), 0.0001)));
    vec3 _e693 = level_eye;
    w_1 = normalize((m_4 + (_e693 * (((spread_1 * 0.5) / ((max(mv, 0.0) + (sg * 0.8)) + 0.0001)) + (max((0.01 - mv), 0.0) * 1.1)))));
    vec3 _e715 = w_1;
    float nv_1 = clamp(dot(_e715, eye_2), 0.004, 1.0);
    float mirror_1 = (0.02 + ((0.98 * pow((1.0 - nv_1), (5.0 * exp((-2.69 * sg))))) / (1.0 + (22.7 * pow(sg, 1.5)))));
    vec3 _e740 = w_1;
    r_3 = reflect(-(eye_2), _e740);
    vec3 _e743 = r_3;
    vec3 _e744 = r_3;
    r_3 = normalize((_e743 + ((up_8 * max(0.0, (0.01 - dot(_e744, up_8)))) * 1.4)));
    vec3 _e755 = r_3;
    vec3 _e764 = sky_at(lens_23, sky_4, _e755, up_8, clamp(log2((1.0 + (sg * 28.0))), 0.0, 4.0));
    float a2_1 = (spread_1 + 3e-5);
    vec3 half_1 = normalize((eye_2 + lens_23.sun.xyz));
    float ch_1 = max(dot(m_4, half_1), 0.001);
    float c2_1 = (ch_1 * ch_1);
    float lobe = (exp((-((1.0 - c2_1)) / (c2_1 * a2_1))) / (((3.14159 * a2_1) * c2_1) * c2_1));
    float ns = dot(m_4, lens_23.sun.xyz);
    float part = (0.02 + (0.98 * pow((1.0 - max(dot(eye_2, half_1), 0.0)), 5.0)));
    vec3 glitter = ((sun_1 * min(((((part * lobe) * step(0.0, (ns + (sg * 2.0)))) / (((4.0 * max(nu, (sg * 0.75))) * max(mu_3, (sg * 0.75))) + 0.004)) * max(max(ns, 0.0), (sg * 0.35))), 24.0)) * shines_1);
    vec3 day_1 = (((sun_1 * max(mu_3, 0.0)) * 0.95) + ambient_1);
    float _e850 = deep;
    deep_colour = (vec3(0.0028, 0.0125, 0.0245) * mix(vec3(1.0), vec3(1.5, 1.6, 0.95), smoothstep(120.0, 8.0, _e850)));
    float _e870 = u1[2].x;
    float crest = (clamp(((swell + 0.25) * 1.1), 0.0, 1.6) * _e870);
    float _e901 = clear;
    vec3 thin = ((((vec3(0.004, 0.034, 0.026) * crest) * ((pow(max(dot(-(eye_2), normalize(((lens_23.sun.xyz - (up_8 * mu_3)) + vec3(0.0001)))), 0.0), 3.0) * 1.1) + 0.12)) * (1.0 - (0.6 * nv_1))) * _e901);
    vec3 _e903 = deep_colour;
    float _e908 = foam_1;
    vec3 body = ((((_e903 + ((vec3(0.02, 0.075, 0.07) * clamp(_e908, 0.0, 1.0)) * 0.45)) / vec3(3.14159)) * day_1) + ((thin * (sun_1 + ambient_1)) / vec3(3.14159)));
    water = body;
    float _e937 = ground.w;
    float _e942 = ground.w;
    float _e947 = mark.w;
    if ((((((lens_23.more.y > 0.0) && (dist_4 < 6000.0)) && (_e937 > -3000.0)) && (_e942 < 4.0)) && (_e947 < 0.5))) {
        vec3 to_1 = refract(-(eye_2), normalize(mix(m_4, up_8, mix(0.6, 1.0, smoothstep(20.0, 400.0, dist_4)))), 0.75);
        while(true) {
            int _e975 = i_8;
            if ((_e975 < 20)) {
            } else {
                break;
            }
            {
                float _e979 = t_3;
                vec3 b_8 = (place_var_2.at + (to_1 * _e979));
                vec2 _e982 = seen_at(lens_23, b_8);
                if (((((_e982.x < 0.0) || (_e982.y < 0.0)) || (_e982.x > 1.0)) || (_e982.y > 1.0))) {
                    break;
                }
                vec2 _e998 = rows(lens_23, _e982);
                vec4 _e1000 = textureLod(marks, vec2(_e998), 0.0);
                if ((_e1000.w < 0.5)) {
                    float _e1008 = ground_far(lens_23, depth_15, _e998, normalize(b_8));
                    local_3 = (length(b_8) > _e1008);
                } else {
                    local_3 = false;
                }
                bool within = local_3;
                if (within) {
                    vec4 _e1012 = sheet_at(lens_23, depth_15, sheet_9, _e998);
                    s_3 = _e1012;
                    float _e1013 = t_3;
                    hit = _e1013;
                    edge_2 = min(min(_e982.x, (1.0 - _e982.x)), min(_e982.y, (1.0 - _e982.y)));
                }
                int _e1025 = i_8;
                int _e1028 = i_8;
                if (((_e1025 > 13) || (within && (_e1028 < 13)))) {
                    int _e1033 = i_8;
                    i_8 = max(_e1033, 13);
                    if (within) {
                        float _e1036 = was;
                        float _e1037 = t_3;
                        t_3 = ((_e1036 + _e1037) * 0.5);
                    } else {
                        float _e1041 = t_3;
                        was = _e1041;
                        float _e1042 = hit;
                        if ((_e1042 > 0.0)) {
                            float _e1045 = t_3;
                            float _e1046 = hit;
                            t_3 = ((_e1045 + _e1046) * 0.5);
                        }
                    }
                    float _e1050 = hit;
                    if ((_e1050 < 0.0)) {
                        break;
                    }
                } else {
                    float _e1053 = t_3;
                    was = _e1053;
                    float _e1054 = t_3;
                    t_3 = (_e1054 * 1.65);
                    float _e1057 = t_3;
                    if ((_e1057 > 70.0)) {
                        break;
                    }
                }
                int _e1060 = i_8;
                i_8 = (_e1060 + 1);
            }
        }
        float _e1065 = ground_far(lens_23, depth_15, uv_13, normalize(place_var_2.at));
        float back_4 = clamp((_e1065 - dist_4), 0.05, 70.0);
        float _e1072 = hit;
        if ((_e1072 > 0.0)) {
            float _e1075 = edge_2;
            sure = smoothstep(0.0, 0.08, _e1075);
        }
        vec4 _e1079 = ground;
        vec4 _e1080 = s_3;
        float _e1081 = sure;
        s_3 = mix(_e1079, _e1080, _e1081);
        float _e1083 = hit;
        float _e1084 = sure;
        hit = mix(back_4, _e1083, _e1084);
        float _e1087 = s_3.w;
        float dv_1 = max((swell - max(_e1087, -80.0)), 0.0);
        vec4 _e1093 = s_3;
        vec3 _e1095 = bed_light(_e1093.xyz, day_1, toned_1);
        vec3 _e1098 = k_1;
        float _e1107 = hit;
        float _e1110 = hit;
        float _e1117 = hit;
        vec3 _e1122 = k_1;
        float _e1129 = hit;
        water = ((((_e1095 * 0.8) * exp(((-((_e1098 + vec3(0.0, 0.006, 0.016))) * ((dv_1 * 1.1) + _e1107)) - vec3((0.02 * _e1110))))) * smoothstep(60.0, 8.0, _e1117)) + (body * (vec3(1.0) - exp((-(((_e1122 * 2.0) + vec3(0.03))) * max(dv_1, (_e1129 * 0.5)))))));
    } else {
        float _e1140 = deep;
        float _e1144 = ground.w;
        if (((_e1140 < 90.0) || (_e1144 > -90.0))) {
            lit = (vec3(0.10185924, 0.08594374, 0.060478926) * day_1);
            float _e1155 = ground.w;
            if ((_e1155 >= -3000.0)) {
                vec4 _e1158 = ground;
                vec3 _e1160 = bed_light(_e1158.xyz, day_1, toned_1);
                lit = _e1160;
            }
            vec3 _e1161 = lit;
            vec3 _e1162 = k_1;
            vec3 _e1169 = k_1;
            water = ((_e1161 * exp(((-(_e1162) * 2.1) * d1_))) + (body * (vec3(1.0) - exp((-(((_e1169 * 2.0) + vec3(0.03))) * d1_)))));
            near = (smoothstep(2600.0, 1200.0, dist_4) * lens_23.more.x);
            float _e1190 = near;
            if ((_e1190 > 0.0)) {
                float _e1194 = bed_there.w;
                if ((_e1194 < -3000.0)) {
                    near = 0.0;
                }
                float dm = max((d1_ + swell), 0.0);
                float _e1201 = near;
                near = (_e1201 * (smoothstep(3.0, 1.6, (dv / (dm + 0.4))) * max(smoothstep(0.02, 0.2, (dv / (dm + 0.05))), smoothstep(0.6, 0.2, dm))));
                float foot_2 = clamp((max(bed_step.x, bed_step.y) * 0.7), ((((dist_4 + bed_way) * lens_23.b.w) * 0.5) / max(nu, 0.08)), 1.0);
                if (((dv > 0.02) && (foot_2 < 0.35))) {
                    vec2 _e1245 = place_buf1_(lens_23.sun.xyz);
                    float _e1250 = caustic_buf3_(slopes_2, (_e400 + ((_e1245 * dv) * 0.75)), dv, foot_2);
                    net = mix(1.0, _e1250, (((smoothstep(0.35, 0.06, foot_2) * smoothstep(0.0, 0.25, dv)) * exp((-(dv) * 0.06))) * smoothstep(0.02, 0.2, mu_3)));
                }
                float _e1275 = near;
                skin = mix(1.0, smoothstep(0.0, (0.03 + (pixel_6 * 0.5)), dv), _e1275);
)"
R"(                float _e1278 = foam_1;
                float _e1286 = near;
                float _e1288 = deep;
                vec2 _e1292 = rise_6;
                float _e1295 = open_var_5.y;
                float _e1296 = reach_buf0_res(length(_e1292), _e1295);
                foam_1 = (_e1278 + ((((smoothstep(0.1, 0.015, dv) * surf_var_3.z) * 0.55) * _e1286) * (1.0 - (smoothstep(0.45, 0.25, _e1288) * smoothstep(0.01, 0.05, _e1296)))));
                vec4 _e1305 = bed_there;
                vec3 _e1307 = bed_light(_e1305.xyz, day_1, toned_1);
                float _e1308 = net;
                vec3 _e1317 = k_1;
                vec3 _e1322 = k_1;
                vec3 bed_seen = (((_e1307 * _e1308) * mix(1.0, 0.62, smoothstep(0.0, 0.05, dv))) * exp((((-(_e1317) * dv) * 1.1) - ((_e1322 + vec3(0.02)) * bed_way))));
                vec3 _e1330 = water;
                vec3 _e1331 = k_1;
                float _e1345 = near;
                water = mix(_e1330, (bed_seen + (body * (vec3(1.0) - exp((-(((_e1331 * 2.0) + vec3(0.03))) * dv))))), _e1345);
            }
        }
    }
    vec3 _e1347 = water;
    float _e1353 = skin;
    l_4 = ((_e1347 * (1.0 - mirror_1)) + (((_e764 * mirror_1) + glitter) * mix(0.35, 1.0, _e1353)));
    float _e1360 = foam_1;
    float much_2 = min(max(_e1360, 0.0), mix(0.86, 1.0, smoothstep(0.01, 0.2, pixel_6)));
    if ((much_2 > 0.004)) {
        vec4 _e1374 = u1[19];
        S4_Foam _e1381 = foam_at(bubbles_1, (_e28 + (_e1374.xy * 12.0)), q_dx, q_dy, (bent * 0.03), bent_dx, bent_dy);
        vec2 _e1382 = covered(_e1381, much_2, pixel_6);
        vec3 n_6 = normalize(mix(up_8, m_4, 1.3));
        vec3 _e1386 = l_4;
        l_4 = mix(_e1386, (((vec3(0.62, 0.64, 0.65) * _e1382.y) * (((sun_1 * max(((dot(n_6, lens_23.sun.xyz) * 0.72) + 0.28), 0.0)) * shines_1) + ambient_1)) / vec3(3.14159)), (_e1382.x * 0.94));
    }
    vec3 _e1413 = l_4;
    float _e1423 = mark.x;
    l_4 = mix(_e1413, ((vec3(0.62, 0.68, 0.72) * day_1) / vec3(3.14159)), (_e1423 * smoothstep(0.5, 4.0, pixel_6)));
    float radius = lens_23.a.w;
    if ((radius < 500000000.0)) {
        sag = (((radius - length(((lens_23.up.xyz * (lens_23.up.w + radius)) + place_var_2.still))) / max(dot(up_8, eye_2), 0.12)) * smoothstep(20000.0, 100000.0, dist_4));
    }
    vec3 _e1453 = l_4;
    float _e1454 = cover;
    vec4 _e1456 = film_1;
    float _e1457 = share;
    float _e1458 = fade;
    float _e1464 = sag;
    return S4_Seen(vec4(_e1453, _e1454), _e1456, _e1457, _e1458, m_4, clamp((1.0 / spread_1), 12.0, 400.0), max((dist_4 - _e1464), (dist_4 * 0.5)));
}

void main() {
    S4_Corner corner_var = S4_Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2);
    S2_Lens lens_25 = u0;
    Air air_4 = u2;
    S4_Place _e6 = under(lens_25, corner_var, tex5);
    vec3 _e7 = sun_light(air_4);
    vec3 _e8 = sky_light(air_4);
    S4_Light light_7 = S4_Light(_e7, _e8, vec3(0.0));
    S4_Seen _e30 = surface_buf18_(lens_25, tex0, tex1, tex2, tex3, tex4, tex5, tex6, tex7, corner_var, _e6, light_7, (air_4.sky.w > 0.5));
    vec3 _e34 = through(air_4, _e30.light.xyz, _e30.air);
    vec3 _e35 = kept(air_4, _e34);
    vec3 _e39 = through(air_4, _e30.beach.xyz, _e6.dist);
    vec3 _e40 = kept(air_4, _e39);
    vec4 run_23_ = (vec4((_e40 * _e30.beach.w), _e30.beach.w) * _e30.fade);
    vec4 shown = mix(vec4((_e35 * _e30.light.w), _e30.light.w), run_23_, _e30.share);
    if (((_e30.light.w <= 0.0) && (shown.w <= 0.002))) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    _fs2p_location0 = shown;
    return;
}
#else
struct S2_Lens {
    mat4x4 clip;
    vec4 wide;
    vec4 x;
    vec4 y;
    vec4 z;
    vec4 depth;
    vec4 up;
    vec4 a;
    vec4 b;
    vec4 sun;
    vec4 grid;
    vec4 size;
    vec4 down;
    vec4 lost;
    vec4 more;
    vec4 rows;
    vec4 tint;
};
struct S4_Corner {
    vec4 position;
    vec3 still;
    vec3 moved;
    vec3 beach;
};
struct S4_Place {
    vec3 at;
    vec3 still;
    vec3 eye;
    vec3 up;
    vec2 uv;
    float mesh;
    float wet;
    float dist;
    float mu;
};
struct Air {
    vec4 sun;
    vec4 sky;
    vec4 fog;
    vec4 zenith;
    vec4 glow;
};
struct S2_Far {
    vec4 sheet;
    float shore;
};
struct S4_Shore {
    vec4 sheet;
    float height;
    vec3 under;
    bool none;
};
struct S5_Slope {
    vec2 seen;
    vec2 rough;
    float foam;
};
struct S4_Light {
    vec3 sun;
    vec3 sky;
    vec3 lamp;
};
struct S5_Swash {
    vec4 film;
    vec2 slip;
};
struct S4_Foam {
    float wide;
    float middle;
    float fine;
};
struct S4_Seen {
    vec4 light;
    vec4 beach;
    float share;
    float fade;
    vec3 normal;
    float sharp;
    float air;
};
layout(std140) uniform U0 { S2_Lens u0; };

layout(std140) uniform U1 { vec4 u1[29]; };

layout(std140) uniform U2 { Air u2; };

layout(std140) uniform U3 { vec4 u3[6]; };

uniform highp sampler2DArray tex0;

uniform highp sampler2DArray tex1;

uniform highp sampler2D tex2;

uniform highp sampler2D tex3;

uniform highp sampler2D tex4;

uniform highp sampler2D tex5;

uniform highp sampler2D tex6;

uniform highp sampler2D tex7;

smooth in vec3 _vs2fs_location0;
smooth in vec3 _vs2fs_location1;
smooth in vec3 _vs2fs_location2;
layout(location = 0) out vec4 _fs2p_location0;

float level_of(vec2 q, float step_) {
    float d_11 = max(abs(q.x), abs(q.y));
    return clamp(max(((log2((max(d_11, 1.0) / 104.0)) * 0.5) + 1.0), (log2((max(step_, 2.0) / 2.0)) * 0.5)), 0.0, 5.0);
}

vec4 cell(highp sampler2D bed, int x, int y, int l) {
    vec4 _e13 = texelFetch(bed, ivec2(((x & 127) + (l * 128)), (y & 127)), 0);
    return _e13;
}

uint hashed(ivec3 p, uint seed) {
    uint h = 0u;
    h = (seed * 2654435761u);
    uint _e5 = h;
    h = ((_e5 ^ uint(p.x)) * 2246822519u);
    uint _e11 = h;
    uint _e12 = h;
    h = (_e11 ^ (_e12 >> 15u));
    uint _e16 = h;
    h = ((_e16 ^ uint(p.y)) * 3266489917u);
    uint _e22 = h;
    uint _e23 = h;
    h = (_e22 ^ (_e23 >> 13u));
    uint _e27 = h;
    h = ((_e27 ^ uint(p.z)) * 668265263u);
    uint _e33 = h;
    uint _e34 = h;
    h = (_e33 ^ (_e34 >> 16u));
    uint _e38 = h;
    uint _e41 = h;
    return ((_e38 * 374761393u) ^ (_e41 >> 11u));
}

float noise(ivec3 cell_var, vec3 f, uint seed_1) {
    float v = 0.0;
    int k = 0;
    vec3 whole = floor(f);
    ivec3 from = (cell_var + ivec3(ivec3(whole)));
    vec3 w_2 = (f - whole);
    vec3 u = (((w_2 * w_2) * w_2) * ((w_2 * ((w_2 * 6.0) - vec3(15.0))) + vec3(10.0)));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e80 = k;
            k = (_e80 + 1);
        }
        loop_init = false;
        int _e25 = k;
        if ((_e25 < 8)) {
        } else {
            break;
        }
        {
            int _e27 = k;
            int _e30 = k;
            int _e35 = k;
            ivec3 c_6 = ivec3((_e27 & 1), ((_e30 >> 1u) & 1), (_e35 >> 2u));
            vec3 at_3 = vec3(vec3(c_6));
            vec3 m_3 = mix((vec3(1.0) - u), u, at_3);
            uint _e46 = hashed((from + c_6), seed_1);
            float _e47 = v;
            v = (_e47 + (((m_3.x * m_3.y) * m_3.z) * dot((((vec3(float((_e46 & 1023u)), float(((_e46 >> 10u) & 1023u)), float(((_e46 >> 20u) & 1023u))) / vec3(1023.0)) * 2.0) - vec3(1.0)), (w_2 - at_3))));
        }
    }
    float _e82 = v;
    return (_e82 * 1.5);
}

float back_at(highp sampler2D depth, ivec2 i_1, ivec2 last) {
    vec4 _e7 = texelFetch(depth, min(max(i_1, ivec2(0)), last), 0);
    return (1.0 - _e7.x);
}

float far(S2_Lens lens_1, float back, float along_var) {
    if ((back <= 0.0)) {
        return 1e30;
    }
    float d_6_ = ((lens_1.depth.x / (back + lens_1.depth.y)) / along_var);
    return (d_6_ * lens_1.depth.w);
}

float along(S2_Lens lens_2, vec3 d_2) {
    return max(-(dot(d_2, lens_2.z.xyz)), 0.0001);
}

float ground_far(S2_Lens lens_3, highp sampler2D depth_1, vec2 uv, vec3 d_3) {
    float b = 0.0;
    ivec2 z_2 = ivec2(uvec2(textureSize(depth_1, 0).xy));
    vec2 at_4 = ((uv * vec2(vec2(z_2))) - vec2(0.5));
    vec2 f_2 = floor(at_4);
    vec2 q_29 = (at_4 - f_2);
    ivec2 i_9 = ivec2(ivec2(f_2));
    float _e19 = back_at(depth_1, i_9, (z_2 - ivec2(1)));
    float _e27 = back_at(depth_1, (i_9 + ivec2(1, 0)), (z_2 - ivec2(1)));
    float _e35 = back_at(depth_1, (i_9 + ivec2(0, 1)), (z_2 - ivec2(1)));
    float _e43 = back_at(depth_1, (i_9 + ivec2(1, 1)), (z_2 - ivec2(1)));
    vec4 h_8 = vec4(_e19, _e27, _e35, _e43);
    float low = min(min(h_8.x, h_8.y), min(h_8.z, h_8.w));
    float high_1 = max(max(h_8.x, h_8.y), max(h_8.z, h_8.w));
    b = mix(mix(h_8.x, h_8.y, q_29.x), mix(h_8.z, h_8.w, q_29.x), q_29.y);
    if ((high_1 > (low * 1.15))) {
        b = ((q_29.y < 0.5) ? ((q_29.x < 0.5) ? h_8.x : h_8.y) : ((q_29.x < 0.5) ? h_8.z : h_8.w));
    }
    float _e89 = b;
    float _e90 = along(lens_3, d_3);
    float _e91 = far(lens_3, _e89, _e90);
    return _e91;
}

S4_Place under(S2_Lens lens_4, S4_Corner corner_var_3, highp sampler2D depth_2) {
    vec3 at_1 = vec3(0.0);
    vec3 still = vec3(0.0);
    float wet = 1.0;
    vec3 up_5 = normalize(((lens_4.up.xyz * (lens_4.up.w + lens_4.a.w)) + corner_var_3.still));
    vec3 eye_1 = -(normalize(corner_var_3.moved));
    vec2 uv_12 = (corner_var_3.position.xy / lens_4.size.xy);
    float mesh = length(corner_var_3.moved);
    float flat_ = dot(up_5, eye_1);
    float sea = (max((lens_4.up.w - corner_var_3.beach.y), 0.01) / max(flat_, 0.002));
    float _e36 = ground_far(lens_4, depth_2, uv_12, -(eye_1));
    float over = (sea - _e36);
    float _e38 = fwidth(over);
    float w_3 = clamp(_e38, 0.002, 1.0);
    at_1 = corner_var_3.moved;
    still = corner_var_3.still;
    if (((corner_var_3.beach.x > 0.0) && (lens_4.lost.w < 0.5))) {
        float s_4 = smoothstep(1.0, 1.9, corner_var_3.beach.x);
        float t_4 = min(sea, _e36);
        wet = (1.0 - (s_4 * smoothstep(-(w_3), w_3, ((flat_ < 0.002) ? 1000.0 : over))));
        if ((t_4 > mesh)) {
            at_1 = (-(eye_1) * mix(mesh, t_4, s_4));
            still = mix(corner_var_3.still, (-(eye_1) * t_4), s_4);
        }
    }
    vec3 _e80 = at_1;
    vec3 _e81 = still;
    float _e82 = wet;
    vec3 _e83 = at_1;
    return S4_Place(_e80, _e81, eye_1, up_5, uv_12, mesh, _e82, length(_e83), dot(up_5, lens_4.sun.xyz));
}

vec3 decode(vec3 c) {
    return (c * c);
}

vec3 sun_light(Air air) {
    vec3 _e3 = decode(air.sun.xyz);
    return ((_e3 * air.sun.w) * 3.14159);
}

vec3 sky_light(Air air_1) {
    vec3 _e3 = decode(air_1.sky.xyz);
    return (mix(_e3, vec3(dot(_e3, vec3(0.3, 0.6, 0.1))), 0.45) * 3.14159);
}

vec3 ray(S2_Lens lens_5, vec2 uv_1) {
    vec2 s_5 = ((((uv_1 * 2.0) - vec2(1.0)) - lens_5.wide.zw) * lens_5.wide.xy);
    return normalize((((lens_5.x.xyz * s_5.x) + (lens_5.y.xyz * s_5.y)) - lens_5.z.xyz));
}

vec2 rows(S2_Lens lens_6, vec2 uv_2) {
    return ((lens_6.rows.x > 0.5) ? vec2(uv_2.x, (1.0 - uv_2.y)) : uv_2);
}

float depth_height(S2_Lens lens_7, highp sampler2D depth_3, ivec2 at_2) {
    ivec2 z_3 = ivec2(uvec2(textureSize(depth_3, 0).xy));
    ivec2 i_10 = min(max(at_2, ivec2(0)), (z_3 - ivec2(1)));
    vec2 _e19 = rows(lens_7, ((vec2(vec2(i_10)) + vec2(0.5)) / vec2(vec2(z_3))));
    vec3 _e20 = ray(lens_7, _e19);
    vec4 _e22 = texelFetch(depth_3, i_10, 0);
    float back_2 = (1.0 - _e22.x);
    if ((back_2 <= 1e-7)) {
        return 60000.0;
    }
    float _e29 = along(lens_7, _e20);
    float _e30 = far(lens_7, back_2, _e29);
    float c_7 = (dot(_e20, lens_7.up.xyz) * _e30);
    return ((lens_7.up.w + c_7) + (((_e30 * _e30) - (c_7 * c_7)) / (2.0 * lens_7.a.w)));
}

vec4 sheet_at(S2_Lens lens_8, highp sampler2D depth_4, highp sampler2D sheet_1, vec2 uv_3) {
    vec4 s_6 = textureLod(sheet_1, vec2(uv_3), 0.0);
    {
        float _e15 = depth_height(lens_8, depth_4, ivec2(ivec2((uv_3 * vec2(vec2(ivec2(uvec2(textureSize(depth_4, 0).xy))))))));
        return vec4(s_6.xyz, _e15);
    }
}

)"
R"(bool tells(S2_Lens lens_9, highp sampler2D depth_5, vec2 uv_4, float h_2, vec3 d_4, float dist) {
    if ((h_2 > 50000.0)) {
        return false;
    }
    if (((h_2 < -90.0) || (dist > 200000.0))) {
        return true;
    }
    ivec2 z_4 = ivec2(uvec2(textureSize(depth_5, 0).xy));
    float steep = max(-(dot(d_4, normalize(((lens_9.up.xyz * (lens_9.up.w + lens_9.a.w)) + (d_4 * dist))))), 0.002);
    float _e40 = back_at(depth_5, ivec2(ivec2((uv_4 * vec2(vec2(z_4))))), (z_4 - ivec2(1)));
    float _e41 = along(lens_9, d_4);
    float _e42 = far(lens_9, _e40, _e41);
    if (((h_2 > 0.0) && (_e42 < (dist * ((h_2 > 4.0) ? 0.985 : 0.85))))) {
        return false;
    }
    return (_e42 < ((dist * 1.05) + ((max(-(h_2), 0.0) * 1.3) / steep)));
}

vec4 corners(highp sampler2D depth_6, highp sampler2D sheet_2, vec2 uv_5) {
    ivec2 z = ivec2(0);
    z = ivec2(uvec2(textureSize(sheet_2, 0).xy));
    {
        z = ivec2(uvec2(textureSize(depth_6, 0).xy));
    }
    ivec2 _e8 = z;
    vec2 at_5 = ((uv_5 * vec2(vec2(_e8))) - vec2(0.5));
    return vec4(floor(at_5), (at_5 - floor(at_5)));
}

float corner_height(S2_Lens lens_10, highp sampler2D depth_7, ivec2 i_2) {
    {
        float _e4 = depth_height(lens_10, depth_7, i_2);
        return _e4;
    }
}

float shore_mix(vec4 h_3, vec2 q_12) {
    vec4 w_4 = (vec4(((1.0 - q_12.x) * (1.0 - q_12.y)), (q_12.x * (1.0 - q_12.y)), ((1.0 - q_12.x) * q_12.y), (q_12.x * q_12.y)) * (vec4(1.0) - step(vec4(50000.0), h_3)));
    float n_1 = (((w_4.x + w_4.y) + w_4.z) + w_4.w);
    if ((n_1 < 0.001)) {
        return -61.0;
    }
    return (dot(clamp(h_3, vec4(-60.0), vec4(60.0)), w_4) / n_1);
}

float shore_at(S2_Lens lens_11, highp sampler2D depth_8, highp sampler2D sheet_4, vec2 uv_6) {
    vec4 _e4 = corners(depth_8, sheet_4, uv_6);
    ivec2 i_11 = ivec2(ivec2(_e4.xy));
    float _e8 = corner_height(lens_11, depth_8, i_11);
    float _e13 = corner_height(lens_11, depth_8, (i_11 + ivec2(1, 0)));
    float _e18 = corner_height(lens_11, depth_8, (i_11 + ivec2(0, 1)));
    float _e23 = corner_height(lens_11, depth_8, (i_11 + ivec2(1, 1)));
    vec4 h_9 = vec4(_e8, _e13, _e18, _e23);
    float _e26 = shore_mix(h_9, _e4.zw);
    return _e26;
}

S2_Far sheet_far(S2_Lens lens_12, highp sampler2D depth_9, highp sampler2D sheet_5, vec2 uv_7, vec3 d_5, float dist_1) {
    vec4 s = vec4(0.0);
    {
        vec4 _e7 = sheet_at(lens_12, depth_9, sheet_5, uv_7);
        s = _e7;
        float _e10 = s.w;
        bool _e11 = tells(lens_12, depth_9, uv_7, _e10, d_5, dist_1);
        if (_e11) {
            vec4 _e12 = s;
            float _e13 = shore_at(lens_12, depth_9, sheet_5, uv_7);
            return S2_Far(_e12, _e13);
        }
        return S2_Far(vec4(0.0, 0.0, 0.0, 60000.0), -61.0);
    }
}

bool land_before(S2_Lens lens_13, highp sampler2D depth_10, vec2 uv_8, vec3 d_6, float dist_2) {
    ivec2 z_5 = ivec2(uvec2(textureSize(depth_10, 0).xy));
    float _e15 = back_at(depth_10, ivec2(ivec2((uv_8 * vec2(vec2(z_5))))), (z_5 - ivec2(1)));
    float _e16 = along(lens_13, d_6);
    float _e17 = far(lens_13, _e15, _e16);
    return (_e17 < (dist_2 * 0.85));
}

vec2 seen_at(S2_Lens lens_14, vec3 p_2) {
    return (((((vec2(dot(p_2, lens_14.x.xyz), dot(p_2, lens_14.y.xyz)) / vec2(max(-(dot(p_2, lens_14.z.xyz)), 0.001))) / lens_14.wide.xy) + lens_14.wide.zw) * 0.5) + vec2(0.5));
}

vec3 bed_under(S2_Lens lens_15, highp sampler2D depth_11, highp sampler2D sheet_6, vec3 p_3, vec3 up, float height_var, vec2 uv_9) {
    vec2 r = vec2(0.0);
    float inside = 0.0;
    vec3 b_1 = vec3(0.0);
    float h_4 = 0.0;
    int pass = 0;
    r = uv_9;
    b_1 = p_3;
    h_4 = ((height_var > 50000.0) ? -60.0 : min(height_var, -0.5));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e60 = pass;
            pass = (_e60 + 1);
        }
        loop_init_1 = false;
        int _e22 = pass;
        if ((_e22 < 3)) {
        } else {
            break;
        }
        {
            float _e24 = h_4;
            b_1 = (p_3 + (up * _e24));
            vec3 _e27 = b_1;
            vec2 _e28 = seen_at(lens_15, _e27);
            vec2 e = min(_e28, (vec2(1.0) - _e28));
            inside = smoothstep(0.002, 0.05, min(e.x, e.y));
            float _e39 = inside;
            if ((_e39 <= 0.0)) {
                return vec3(uv_9, 0.0);
            }
            vec2 _e44 = rows(lens_15, _e28);
            r = clamp(_e44, vec2(0.002), vec2(0.998));
            vec2 _e50 = r;
            vec4 _e51 = sheet_at(lens_15, depth_11, sheet_6, _e50);
            float a = _e51.w;
            if ((a > -0.02)) {
                return vec3(uv_9, 0.0);
            }
            h_4 = max(a, -9000.0);
        }
    }
    vec2 _e62 = r;
    float _e63 = inside;
    vec2 _e64 = r;
    vec3 _e65 = b_1;
    float _e67 = ground_far(lens_15, depth_11, _e64, normalize(_e65));
    vec3 _e68 = b_1;
    return vec3(_e62, (_e63 * smoothstep(0.35, 0.15, abs(((_e67 / length(_e68)) - 1.0)))));
}

S4_Shore shore(S2_Lens lens_16, highp sampler2D depth_12, highp sampler2D sheet_7, S4_Place place_var) {
    vec4 s_1 = vec4(0.0);
    float h_5 = -60.0;
    vec3 below = vec3(0.0);
    bool local = false;
    bool local_1 = false;
    below = vec3(place_var.uv, 0.0);
    if ((lens_16.more.x > 0.0)) {
        if ((place_var.dist > 80.0)) {
            S2_Far _e25 = sheet_far(lens_16, depth_12, sheet_7, place_var.uv, -(place_var.eye), place_var.dist);
            s_1 = _e25.sheet;
            h_5 = _e25.shore;
            float _e29 = shore_at(lens_16, depth_12, sheet_7, place_var.uv);
            if ((_e29 > 0.0)) {
                local = (ivec2(uvec2(textureSize(depth_12, 0).xy)).x >= int((lens_16.size.x * 0.9)));
            } else {
                local = false;
            }
            bool _e44 = local;
            if (_e44) {
                bool _e51 = land_before(lens_16, depth_12, place_var.uv, -(place_var.eye), place_var.dist);
                local_1 = _e51;
            } else {
                local_1 = false;
            }
            bool _e53 = local_1;
            if (_e53) {
                s_1.w = _e29;
                h_5 = _e29;
            }
        } else {
            vec4 _e56 = sheet_at(lens_16, depth_12, sheet_7, place_var.uv);
            s_1 = _e56;
            float _e58 = shore_at(lens_16, depth_12, sheet_7, place_var.uv);
            h_5 = _e58;
        }
        if ((place_var.dist > 200.0)) {
            float _e65 = s_1.w;
            vec3 _e67 = bed_under(lens_16, depth_12, sheet_7, place_var.still, place_var.up, _e65, place_var.uv);
            below = _e67;
            float _e69 = below.z;
            below.z = (_e69 * smoothstep(200.0, 500.0, place_var.dist));
            float _e76 = below.z;
            if ((_e76 > 0.0)) {
                vec3 _e79 = below;
                vec4 _e81 = sheet_at(lens_16, depth_12, sheet_7, _e79.xy);
                float _e83 = s_1.w;
                if ((_e83 > 50000.0)) {
                    s_1 = _e81;
                } else {
                    vec4 _e86 = s_1;
                    float _e88 = below.z;
                    s_1 = mix(_e86, _e81, _e88);
                }
            }
        }
    }
    float _e91 = s_1.w;
    bool none = (_e91 > 50000.0);
    if (none) {
        s_1 = vec4(0.0, 0.0, 0.0, -4000.0);
    }
    vec4 _e99 = s_1;
    float _e100 = h_5;
    vec3 _e101 = below;
    return S4_Shore(_e99, _e100, _e101, none);
}

float shore_far(S2_Lens lens_17, highp sampler2D depth_13, highp sampler2D sheet_8, vec2 uv_10, vec3 d_7, float dist_3) {
    vec4 h_6 = vec4(60000.0);
    int i_3 = 0;
    vec2 z_6 = vec2(vec2(ivec2(uvec2(textureSize(sheet_8, 0).xy))));
    vec2 at_6 = ((uv_10 * z_6) - vec2(0.5));
    vec2 f_3 = floor(at_6);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e50 = i_3;
            i_3 = (_e50 + 1);
        }
        loop_init_2 = false;
        int _e22 = i_3;
        if ((_e22 < 4)) {
        } else {
            break;
        }
        {
            int _e24 = i_3;
            int _e28 = i_3;
            vec2 c_8 = ((clamp((f_3 + vec2(float((_e24 & 1)), float((_e28 >> 1u)))), vec2(0.0), (z_6 - vec2(1.0))) + vec2(0.5)) / z_6);
            vec4 _e44 = sheet_at(lens_17, depth_13, sheet_8, c_8);
            float a_1 = _e44.w;
            bool _e46 = tells(lens_17, depth_13, c_8, a_1, d_7, dist_3);
            if (_e46) {
                int _e47 = i_3;
                h_6[_e47] = a_1;
            }
        }
    }
    vec4 _e52 = h_6;
    float _e54 = shore_mix(_e52, (at_6 - f_3));
    return _e54;
}

vec3 daylight(vec3 sun, vec3 sky, float mu) {
    return (((sun * max(mu, 0.0)) * 0.95) + sky);
}

vec3 sun_under(S2_Lens lens_18, vec3 up_1) {
    float mu_2 = dot(up_1, lens_18.sun.xyz);
    vec3 s_7 = ((lens_18.sun.xyz - (up_1 * mu_2)) * 0.75);
    return normalize((s_7 + (up_1 * sqrt(max((1.0 - dot(s_7, s_7)), 0.05)))));
}

vec3 glow(S2_Lens lens_19, vec3 d_8, float t_1, float depth_14, vec3 up_2, vec3 day) {
    vec3 light_6 = (day * exp((-(lens_19.down.xyz) * depth_14)));
    vec3 e_1 = max((lens_19.lost.xyz - (lens_19.down.xyz * dot(d_8, up_2))), (lens_19.lost.xyz * 0.12));
    vec3 b_2 = ((lens_19.lost.xyz * lens_19.tint.xyz) * exp(((1.25 * dot(d_8, up_2)) / (1.0 + max(dot(d_8, up_2), 0.0)))));
    vec3 _e46 = sun_under(lens_19, up_2);
    float k_2 = ((1.0 + (0.86 * 0.86)) - ((2.0 * 0.86) * dot(d_8, _e46)));
    float beam = ((0.78 * exp((-(depth_14) * 0.018))) * smoothstep(0.02, 0.3, dot(up_2, lens_19.sun.xyz)));
    return (((((light_6 * b_2) * (1.0 + (((beam * (1.0 - (0.86 * 0.86))) / (k_2 * sqrt(k_2))) * 0.24))) * (vec3(1.0) - exp((-(e_1) * t_1)))) / e_1) * 0.0796);
}

vec3 sky_at(S2_Lens lens_20, highp sampler2D sky_1, vec3 r_1, vec3 up_3, float lod) {
    float z_7 = dot(r_1, up_3);
    vec3 h_10 = (r_1 - (up_3 * z_7));
    vec3 s_8 = (lens_20.sun.xyz - (up_3 * dot(lens_20.sun.xyz, up_3)));
    float a_2 = (acos(clamp((dot(h_10, s_8) / max((length(h_10) * length(s_8)), 1e-6)), -1.0, 1.0)) / 3.1415927);
    vec4 _e37 = textureLod(sky_1, vec2(vec2(a_2, sqrt((asin(clamp(z_7, 0.0004, 1.0)) / 1.5707963)))), lod);
    return _e37.xyz;
}

vec3 from_below(S2_Lens lens_21, S4_Light light, highp sampler2D sky_2, S4_Place place_var_1, vec3 m_2, float rough) {
    vec3 back_1 = vec3(0.0);
    vec3 side = vec3(0.0);
    vec3 sum = vec3(0.0);
    int i_4 = 0;
    vec3 l_2 = vec3(0.0);
    vec3 d_12 = -(place_var_1.eye);
    vec3 up_6 = place_var_1.up;
    vec3 _e13 = daylight(light.sun, light.sky, place_var_1.mu);
    back_1 = reflect(d_12, m_2);
    vec3 _e16 = back_1;
    vec3 _e17 = back_1;
    back_1 = (_e16 - (up_6 * max((dot(_e17, up_6) + 0.02), 0.0)));
    vec3 _e25 = back_1;
    vec3 _e29 = glow(lens_21, normalize(_e25), 1000.0, 0.0, up_6, _e13);
    vec3 deep_1 = (_e29 * 1.15);
    side = (d_12 - (up_6 * dot(d_12, up_6)));
    vec3 _e36 = side;
    vec3 _e37 = side;
    side = (_e36 / vec3(max(length(_e37), 0.0001)));
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e130 = i_4;
            i_4 = (_e130 + 1);
        }
        loop_init_3 = false;
        int _e49 = i_4;
        if ((_e49 < 5)) {
        } else {
            break;
        }
        {
            vec3 _e51 = side;
            int _e52 = i_4;
            vec3 n_2 = normalize((m_2 + (((_e51 * (float(_e52) - 2.0)) * rough) * 0.8)));
            vec3 r_4 = refract(d_12, -(n_2), 1.333);
            l_2 = deep_1;
            if ((dot(r_4, r_4) > 0.5)) {
                float ci = max(dot(d_12, n_2), 0.0);
                float ct = dot(r_4, n_2);
                float a_3 = (((1.333 * ci) - ct) / ((1.333 * ci) + ct));
                float b_3 = (((1.333 * ct) - ci) / ((1.333 * ct) + ci));
                float cs = max(dot(r_4, lens_21.sun.xyz), 0.0);
                vec3 _e93 = sky_at(lens_21, sky_2, r_4, up_6, 1.0);
)"
R"(                vec3 above = (_e93 + ((light.sun * 0.3183) * (((pow(cs, 900.0) * 60.0) + (pow(cs, 60.0) * 2.6)) + (pow(cs, 8.0) * 0.3))));
                l_2 = mix((above * 1.07), deep_1, clamp((0.5 * ((a_3 * a_3) + (b_3 * b_3))), 0.0, 1.0));
            }
            vec3 _e124 = sum;
            vec3 _e125 = l_2;
            sum = (_e124 + (_e125 * 0.2));
        }
    }
    vec3 _e132 = sum;
    vec3 _e143 = glow(lens_21, d_12, place_var_1.dist, lens_21.down.w, up_6, _e13);
    return ((_e132 * exp((-(lens_21.lost.xyz) * place_var_1.dist))) + _e143);
}

S4_Foam foam_at(highp sampler2D picture, vec2 p_4, vec2 dx, vec2 dy, vec2 shift, vec2 shift_dx, vec2 shift_dy) {
    vec4 _e20 = textureGrad(picture, vec2(((p_4 / vec2(3.0)) + shift)), ((dx / vec2(3.0)) + shift_dx), ((dy / vec2(3.0)) + shift_dy));
    vec4 _e37 = textureGrad(picture, vec2(((p_4.yx / vec2(12.0)) + vec2(0.3))), (dx.yx / vec2(12.0)), (dy.yx / vec2(12.0)));
    vec4 _e48 = textureGrad(picture, vec2((p_4 / vec2(0.75))), (dx / vec2(0.75)), (dy / vec2(0.75)));
    return S4_Foam(_e20.x, _e37.x, _e48.y);
}

vec2 covered(S4_Foam f_1, float much, float pixel_1) {
    float near_1 = smoothstep(0.02, 0.004, pixel_1);
    float w_5 = mix(((f_1.wide * 0.62) + (f_1.middle * 0.38)), (((f_1.wide * 0.5) + (f_1.middle * 0.3)) + (f_1.fine * 0.28)), near_1);
    float c_9 = (smoothstep((0.95 - much), (1.25 - (much * 0.85)), (w_5 + 0.1)) * smoothstep(0.0, 0.12, much));
    return vec2(mix(c_9, (((much * much) * 0.8) * (0.45 + f_1.middle)), smoothstep(0.6, 3.0, pixel_1)), mix(0.85, (((0.58 + ((0.45 * w_5) * w_5)) + ((0.2 * f_1.middle) * f_1.fine)) + (0.12 * f_1.wide)), smoothstep(0.15, 0.03, pixel_1)));
}

vec3 bed_light(vec3 rgb, vec3 light_1, bool toned) {
    vec3 c_10 = (rgb * rgb);
    if (!(toned)) {
        return c_10;
    }
    vec3 y_1 = min(c_10, vec3(0.98));
    vec3 a_4 = (vec3(2.51) - (2.43 * y_1));
    vec3 b_4 = (vec3(0.03) - (0.59 * y_1));
    return ((sqrt(((b_4 * b_4) + ((0.56 * y_1) * a_4))) - b_4) / (2.0 * a_4));
}

vec3 encode(vec3 c_1) {
    return sqrt(c_1);
}

vec3 tone(vec3 c_2, bool map) {
    if (map) {
        return clamp(((c_2 * ((2.51 * c_2) + vec3(0.03))) / ((c_2 * ((2.43 * c_2) + vec3(0.59))) + vec3(0.14))), vec3(0.0), vec3(1.0));
    }
    return clamp(c_2, vec3(0.0), vec3(1.0));
}

vec3 kept(Air air_2, vec3 light_2) {
    vec3 _e6 = tone(light_2, (air_2.sky.w > 0.5));
    vec3 _e7 = encode(_e6);
    return _e7;
}

vec3 through(Air air_3, vec3 light_3, float metres) {
    float k_3 = exp((-(metres) * air_3.fog.w));
    vec3 _e11 = decode(air_3.fog.xyz);
    return ((light_3 * k_3) + (_e11 * (1.0 - k_3)));
}

float reach_buf0_res(float slope_2, float surf_var_1) {
    float _e5 = u1[2].x;
    return (((surf_var_1 * _e5) * clamp((4.5 * slope_2), 0.08, 0.42)) * smoothstep(0.6, 0.3, slope_2));
}

vec2 place_buf1_(vec3 p_5) {
    vec4 _e3 = u1[0];
    vec4 _e8 = u1[1];
    return vec2(dot(p_5, _e3.xyz), dot(p_5, _e8.xyz));
}

vec2 sheet_uv_buf2_(vec2 q_13, int band_3) {
    vec4 r_5 = u1[(3 + band_3)];
    vec4 _e11 = u1[(8 + band_3)];
    return (_e11.xy + vec2(((r_5.x * q_13.x) + (r_5.y * q_13.y)), ((r_5.x * q_13.y) - (r_5.y * q_13.x))));
}

float caustic_buf3_(highp sampler2DArray slopes, vec2 q_14, float dw, float foot) {
    vec2 c_3 = vec2(0.0);
    int pass_1 = 0;
    vec2 east = vec2(1.0, 0.0);
    vec2 north = vec2(0.0, 1.0);
    int band_4 = 2;
    float _e12 = u1[2].x;
    float bend = ((0.25 * min(dw, 40.0)) * _e12);
    float wide_4 = max(foot, (dw * 0.03));
    float _e20 = u1[5].z;
    float _e28 = u1[6].z;
    vec2 lod_1 = vec2(log2(max((wide_4 * _e20), 1.0)), log2(max((wide_4 * _e28), 1.0)));
    c_3 = q_14;
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e58 = pass_1;
            pass_1 = (_e58 + 1);
        }
        loop_init_4 = false;
        int _e38 = pass_1;
        if ((_e38 < 3)) {
        } else {
            break;
        }
        {
            vec2 _e40 = c_3;
            vec2 _e42 = sheet_uv_buf2_(_e40, 2);
            vec4 _e45 = textureLod(slopes, vec3(_e42, 2), lod_1.x);
            vec2 _e47 = c_3;
            vec2 _e49 = sheet_uv_buf2_(_e47, 3);
            vec4 _e52 = textureLod(slopes, vec3(_e49, 3), lod_1.y);
            c_3 = (q_14 + (bend * (_e45.xy + _e52.xy)));
        }
    }
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e124 = band_4;
            band_4 = (_e124 + 1);
        }
        loop_init_5 = false;
        int _e71 = band_4;
        if ((_e71 < 4)) {
        } else {
            break;
        }
        {
            int _e75 = band_4;
            float l_5 = ((_e75 == 2) ? lod_1.x : lod_1.y);
            int _e79 = band_4;
            float e_2 = ((((_e79 == 2) ? 58.7 : 9.31) / 170.0) * exp2(l_5));
            vec2 _e89 = c_3;
            int _e90 = band_4;
            vec2 _e91 = sheet_uv_buf2_(_e89, _e90);
            int _e92 = band_4;
            vec4 _e93 = textureLod(slopes, vec3(_e91, _e92), l_5);
            vec2 at_7 = _e93.xy;
            vec2 _e95 = c_3;
            int _e99 = band_4;
            vec2 _e100 = sheet_uv_buf2_((_e95 + vec2(e_2, 0.0)), _e99);
            int _e101 = band_4;
            vec4 _e102 = textureLod(slopes, vec3(_e100, _e101), l_5);
            vec2 b_5 = _e102.xy;
            vec2 _e104 = c_3;
            int _e108 = band_4;
            vec2 _e109 = sheet_uv_buf2_((_e104 + vec2(0.0, e_2)), _e108);
            int _e110 = band_4;
            vec4 _e111 = textureLod(slopes, vec3(_e109, _e110), l_5);
            vec2 d_13 = _e111.xy;
            vec2 _e113 = east;
            east = (_e113 - ((b_5 - at_7) * (bend / e_2)));
            vec2 _e118 = north;
            north = (_e118 - ((d_13 - at_7) * (bend / e_2)));
        }
    }
    float _e131 = east.x;
    float _e133 = north.y;
    float _e136 = east.y;
    float _e138 = north.x;
    return (0.42 + (0.62 * min((1.0 / ((max((foot * 2.0), 0.0) + abs(((_e131 * _e133) - (_e136 * _e138)))) + 0.13)), 4.0)));
}

vec4 beach_buf4_(S2_Lens lens_22, S4_Light light_4, highp sampler2D sky_3, S4_Foam bubbles, vec2 slope_3, vec4 film, float pixel_2, vec3 eye, vec3 up_4, float mu_1) {
    vec3 r_2 = vec3(0.0);
    float c_4 = 0.0;
    float thick = 0.8;
    float shines = smoothstep(-0.02, 0.02, mu_1);
    vec4 _e16 = u1[0];
    vec4 _e23 = u1[1];
    vec3 n_3 = normalize(((up_4 - (_e16.xyz * slope_3.x)) - (_e23.xyz * slope_3.y)));
    vec3 ambient = (light_4.sky + light_4.lamp);
    float nv = clamp(dot(n_3, eye), 0.004, 1.0);
    float mirror = ((0.02 + (0.98 * pow((1.0 - nv), 5.0))) * film.w);
    r_2 = reflect(-(eye), n_3);
    vec3 _e49 = r_2;
    vec3 _e50 = r_2;
    r_2 = normalize((_e49 + ((up_4 * max(0.0, (0.01 - dot(_e50, up_4)))) * 1.4)));
    vec3 half_ = normalize((eye + lens_22.sun.xyz));
    float ch = max(dot(n_3, half_), 0.001);
    float c2_ = (ch * ch);
    float a2_ = mix(0.03, 0.006, film.w);
    float spread = (exp((-((1.0 - c2_)) / (c2_ * a2_))) / (((3.14159 * a2_) * c2_) * c2_));
    float glint = min((((spread * (0.02 + (0.98 * pow((1.0 - max(dot(eye, half_), 0.0)), 5.0)))) / ((4.0 * max(nv, 0.1)) * max(mu_1, 0.1))) * max(dot(n_3, lens_22.sun.xyz), 0.0)), 6.0);
    vec3 _e112 = r_2;
    vec3 _e114 = sky_at(lens_22, sky_3, _e112, up_4, 1.5);
    vec3 shine = ((_e114 * mirror) + (((light_4.sun * glint) * shines) * film.w));
    float much_1 = min(film.y, 1.0);
    if ((much_1 > 0.004)) {
        vec2 _e131 = covered(bubbles, much_1, pixel_2);
        c_4 = (_e131.x * 0.94);
        thick = _e131.y;
    }
    float _e140 = thick;
    vec3 white = (((vec3(0.62, 0.64, 0.65) * _e140) * (((light_4.sun * max(((mu_1 * 0.72) + 0.28), 0.0)) * shines) + ambient)) / vec3(3.14159));
    vec3 silt = ((vec3(0.2, 0.2, 0.16) * ((light_4.sun * max(mu_1, 0.0)) + ambient)) / vec3(3.14159));
    float mud = (1.0 - exp((-(film.x) * 6.0)));
    float dark = (1.0 - (0.42 * film.z));
    float _e189 = c_4;
    float a_5 = (1.0 - (((dark * (1.0 - mud)) * (1.0 - min(mirror, 1.0))) * (1.0 - _e189)));
    if ((a_5 <= 0.002)) {
        return vec4(0.0);
    }
    float _e204 = c_4;
    float _e208 = c_4;
    return vec4(((((((silt * mud) * (1.0 - mirror)) + shine) * (1.0 - _e204)) + (white * _e208)) / vec3(a_5)), a_5);
}

vec4 level_at_buf5_(highp sampler2D bed_8, vec2 q_15, int l_3) {
    vec4 _e13 = u3[l_3];
    vec2 u_1 = ((q_15 / vec2((2.0 * exp2(float((2 * l_3)))))) + _e13.xy);
    vec2 f_4 = floor(u_1);
    vec4 _e21 = u3[l_3];
    ivec2 i_12 = ((ivec2(ivec2(f_4)) + ivec2(ivec2(_e21.zw))) + ivec2(128));
    vec2 w_6 = (u_1 - f_4);
    vec4 _e32 = cell(bed_8, i_12.x, i_12.y, l_3);
    vec4 _e37 = cell(bed_8, (i_12.x + 1), i_12.y, l_3);
    vec4 near_2 = mix(_e32, _e37, w_6.x);
    vec4 _e44 = cell(bed_8, i_12.x, (i_12.y + 1), l_3);
    vec4 _e51 = cell(bed_8, (i_12.x + 1), (i_12.y + 1), l_3);
    vec4 far_var_1 = mix(_e44, _e51, w_6.x);
    return mix(near_2, far_var_1, w_6.y);
}

vec4 both_buf6_(highp sampler2D bed_9, vec2 q_16, float level_5) {
    int l_6 = int(floor(level_5));
    float t_5 = smoothstep(0.65, 1.0, (level_5 - float(l_6)));
    vec4 _e10 = level_at_buf5_(bed_9, q_16, l_6);
    if (((t_5 > 0.0) && (l_6 < 5))) {
        vec4 _e18 = level_at_buf5_(bed_9, q_16, (l_6 + 1));
        return mix(_e10, _e18, t_5);
    }
    return _e10;
}

vec2 open_buf7_(highp sampler2D bed_10, vec2 q_17, float level_6, vec2 rise_3) {
    vec4 _e4 = both_buf6_(bed_10, q_17, level_6);
    return vec2(_e4.y, (smoothstep(0.35, 0.8, _e4.y) * smoothstep(-0.7, 0.5, (-(dot(rise_3, _e4.zw)) / (length(rise_3) + 0.004)))));
}

vec2 beach_open_buf8_(highp sampler2D bed_11, vec2 q_18, float level_7, vec2 rise_4, float h_7) {
    vec2 o_1 = vec2(0.0);
    int i_5 = 0;
    float b_6 = max(length(rise_4), 0.03);
    float far_var_2 = ((clamp(h_7, 0.0, 2.0) / b_6) + 6.0);
    vec2 a_6 = (-(rise_4) / vec2(b_6));
    vec2 s_9 = vec2(-(a_6.y), a_6.x);
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            int _e55 = i_5;
            i_5 = (_e55 + 1);
        }
        loop_init_6 = false;
        int _e27 = i_5;
        if ((_e27 < 5)) {
        } else {
            break;
        }
        {
            int _e29 = i_5;
            float k_4 = (float(_e29) - 2.0);
            vec2 _e33 = o_1;
            vec2 _e52 = open_buf7_(bed_11, (q_18 + ((((a_6 * (1.0 - ((0.09 * k_4) * k_4))) + ((s_9 * k_4) * 0.45)) * far_var_2) * (1.0 + (0.2 * abs(k_4))))), level_7, rise_4);
            o_1 = (_e33 + _e52);
        }
    }
    vec2 _e57 = o_1;
    return (_e57 * 0.2);
}

float sea_waves_noise_buf9_(vec2 q_19, int which_1, vec2 wide_2, float t_2, uint seed_3) {
    vec4 _e9 = u1[(21 + which_1)];
    vec4 _e19 = u1[(13 + which_1)];
    float _e24 = noise(ivec3(ivec2(ivec2(_e9.xy)), 0), vec3((_e19.xy + (q_19 / wide_2)), t_2), seed_3);
    return _e24;
}

S5_Swash swash_buf10_(vec2 q_20, float z_1, vec2 rise_5, float surf_var_2, float pixel_3) {
    float phase = 0.0;
    float set = 0.0;
    float b_7 = length(rise_5);
    float _e6 = reach_buf0_res(b_7, surf_var_2);
    if (((_e6 < 0.004) || (z_1 > (_e6 * 2.2)))) {
        return S5_Swash(vec4(0.0), vec2(0.0));
    }
    float _e23 = sea_waves_noise_buf9_(q_20, 2, vec2(137.0), 0.5, 411u);
    float _e29 = sea_waves_noise_buf9_(q_20, 3, vec2(41.0), 0.5, 413u);
    float n_4 = (_e23 + (0.4 * _e29));
    float _e36 = u1[0].w;
    phase = ((_e36 / 8.98246) + (n_4 * 0.55));
    float near_3 = smoothstep(2.0, 0.5, pixel_3);
    float _e49 = phase;
    float _e53 = sea_waves_noise_buf9_(q_20, 4, vec2(71.0), (_e49 * 0.61), 412u);
    float _e61 = phase;
    float _e65 = sea_waves_noise_buf9_(q_20, 5, vec2(19.0), (_e61 * 0.83), 414u);
    set = clamp(((0.85 + (0.55 * _e53)) + (0.3 * _e65)), 0.35, 1.45);
    if ((near_3 > 0.0)) {
        float _e75 = phase;
        float _e81 = phase;
        float _e85 = sea_waves_noise_buf9_(q_20, 6, vec2(12.0), (_e81 * 0.3), 415u);
        phase = (_e75 + ((0.05 * near_3) * _e85));
        float _e88 = set;
)"
R"(        float _e92 = phase;
        float _e96 = sea_waves_noise_buf9_(q_20, 6, vec2(12.0), (_e92 * 0.4), 416u);
        float _e102 = phase;
        float _e106 = sea_waves_noise_buf9_(q_20, 7, vec2(6.0), (_e102 * 0.6), 417u);
        set = (_e88 * (1.0 + (near_3 * ((0.2 * _e96) + (0.13 * _e106)))));
    }
    float _e114 = phase;
    float u_2 = fract(_e114);
    float x_1 = pow(min((u_2 / 0.93), 1.0), 0.65);
    float way_var_1 = ((4.0 * x_1) * (1.0 - x_1));
    float up_7 = (smoothstep(0.0, 0.05, u_2) * (1.0 - smoothstep(0.22, 0.42, u_2)));
    float _e136 = set;
    float top = ((_e6 * _e136) * ((way_var_1 * 1.06) - 0.06));
    float s_10 = ((top - z_1) / max(b_7, 0.02));
    float wall = max((pixel_3 * 0.7), 0.03);
    float share_1 = smoothstep(-(wall), wall, s_10);
    float film_2 = (max((top - z_1), 0.0) * mix(0.22, 0.5, up_7));
    float foam_2 = (share_1 * ((mix(0.42, 1.05, up_7) * exp((-(max(s_10, 0.0)) / mix(0.22, 1.1, up_7)))) + ((mix(0.16, 0.62, up_7) * (1.0 - (0.45 * u_2))) * exp((-(max(s_10, 0.0)) / 7.0)))));
    float _e194 = sea_waves_noise_buf9_(q_20, 5, vec2(19.0), 0.5, 418u);
    float edge_3 = (_e6 * (1.28 + (0.18 * _e194)));
    float wet_2 = smoothstep((edge_3 * 1.12), (edge_3 * 0.9), z_1);
    return S5_Swash(vec4(film_2, foam_2, max(wet_2, share_1), max(share_1, ((wet_2 * mix(0.8, 0.3, up_7)) * exp(((-2.5 * max((z_1 - max(top, 0.0)), 0.0)) / _e6))))), ((rise_5 / vec2(max(b_7, 0.001))) * ((_e6 / max(b_7, 0.05)) * way_var_1)));
}

float height_buf11_res(highp sampler2D bed_12, vec2 q_21, float level_8) {
    vec4 _e3 = both_buf6_(bed_12, q_21, level_8);
    return _e3.x;
}

vec3 soft_buf12_res(highp sampler2D bed_13, vec2 q_22, float level_9) {
    float e_3 = exp2((2.0 * floor(level_9)));
    float _e11 = height_buf11_res(bed_13, (q_22 + vec2(-(e_3), -(e_3))), level_9);
    float _e15 = height_buf11_res(bed_13, (q_22 + vec2(e_3, -(e_3))), level_9);
    float _e19 = height_buf11_res(bed_13, (q_22 + vec2(-(e_3), e_3)), level_9);
    float _e22 = height_buf11_res(bed_13, (q_22 + vec2(e_3, e_3)), level_9);
    return vec3(((((_e11 + _e15) + _e19) + _e22) * 0.25), ((((_e15 + _e22) - _e11) - _e19) / (4.0 * e_3)), ((((_e19 + _e22) - _e11) - _e15) / (4.0 * e_3)));
}

vec4 front_buf13_(vec2 q_23, float soft_var_3, float wide_3) {
    float grow_1 = 0.0;
    float _e13 = u1[2].x;
    float share_2 = ((smoothstep(8.0, 3.0, soft_var_3) * smoothstep(-0.35, 0.05, soft_var_3)) * _e13);
    if ((share_2 <= 0.0)) {
        return vec4(0.0);
    }
    float _e24 = sea_waves_noise_buf9_(q_23, 2, vec2(137.0), 0.5, 411u);
    float _e30 = sea_waves_noise_buf9_(q_23, 3, vec2(41.0), 0.5, 413u);
    float n_5 = (_e24 + (0.4 * _e30));
    float _e37 = u1[0].w;
    float _e43 = u1[1].w;
    float _e51 = u1[2].z;
    float phase_1 = (((_e37 + ((2.0 * sqrt((max(soft_var_3, 0.0) / _e43))) / _e51)) / 8.98246) + (n_5 * 0.55));
    float u_3 = fract(phase_1);
    float low_1 = max(soft_var_3, 0.0);
    float _e68 = sea_waves_noise_buf9_(q_23, 4, vec2(71.0), (phase_1 * 0.61), 412u);
    float _e79 = sea_waves_noise_buf9_(q_23, 5, vec2(19.0), (phase_1 * 0.83), 414u);
    float set_1 = clamp(((0.8 + (1.15 * _e68)) + (0.6 * _e79)), 0.06, 1.4);
    float high_2 = ((min(((0.42 * low_1) + 0.1), 0.8) * set_1) * share_2);
    float face = smoothstep((1.0 - wide_3), 1.0, u_3);
    float back_3 = exp((-(u_3) * 4.6));
    float breaks = (smoothstep(2.3, 1.0, low_1) * smoothstep(0.2, 0.6, set_1));
    float e_4 = clamp((((u_3 - 1.0) + wide_3) / wide_3), 0.0, 1.0);
    if ((soft_var_3 > 0.02)) {
        float _e133 = u1[1].w;
        float _e139 = u1[2].z;
        grow_1 = ((high_2 * ((((6.0 * e_4) * (1.0 - e_4)) / wide_3) - (4.6 * back_3))) / ((sqrt((_e133 * soft_var_3)) * _e139) * 8.98246));
    }
    float wash = (smoothstep(0.55, 0.12, soft_var_3) * (0.3 + (0.62 * exp((-(u_3) * 2.6)))));
    float _e182 = grow_1;
    return vec4((high_2 * ((face + back_3) - 0.22)), (share_2 * max(((breaks * min((set_1 * 1.25), 1.2)) * (max((face * face), exp((-(u_3) * 6.5))) + 0.05)), (wash * 1.1))), (share_2 * max(breaks, (wash * 8.0))), _e182);
}

vec4 surf_buf14_(vec2 q_24, float soft_var_4) {
    vec4 _e3 = front_buf13_(q_24, soft_var_4, 0.12);
    return _e3;
}

float shoal_buf15_(int band_5, float d_9, float open_var_3) {
    float _e11 = u1[(3 + band_5)].w;
    return ((1.0 - exp((-(max(d_9, 0.0)) / _e11))) * ((band_5 > 2) ? mix(0.4, 1.0, open_var_3) : open_var_3));
}

float gust_buf16_(vec2 q_25, float pixel_4) {
    float g_1 = 0.0;
    float a_7 = smoothstep(400.0, 130.0, pixel_4);
    float b_8 = smoothstep(90.0, 30.0, pixel_4);
    if ((a_7 > 0.0)) {
        float _e12 = g_1;
        float _e22 = u1[0].w;
        float _e26 = sea_waves_noise_buf9_(q_25, 0, vec2(1900.0, 900.0), (_e22 * 0.004), 401u);
        g_1 = (_e12 + ((0.3 * a_7) * _e26));
    }
    if ((b_8 > 0.0)) {
        float _e31 = g_1;
        float _e41 = u1[0].w;
        float _e45 = sea_waves_noise_buf9_(q_25, 1, vec2(430.0, 270.0), (_e41 * 0.012), 402u);
        g_1 = (_e31 + ((0.35 * b_8) * _e45));
    }
    float _e48 = g_1;
    return clamp((1.0 + _e48), 0.5, 1.5);
}

S5_Slope sloped_buf17_(highp sampler2DArray moves_1, highp sampler2DArray slopes_1, vec2 q_26, float d_10, float pixel_5, float open_var_4) {
    vec2 s_2 = vec2(0.0);
    vec2 v_1 = vec2(0.0);
    float foam = 0.0;
    int band_6 = 0;
    float _e14 = u1[2].y;
    v_1 = vec2(_e14);
    float _e19 = gust_buf16_(q_26, pixel_5);
    bool loop_init_7 = true;
    while(true) {
        if (!loop_init_7) {
            int _e93 = band_6;
            band_6 = (_e93 + 1);
        }
        loop_init_7 = false;
        int _e23 = band_6;
        if ((_e23 < 5)) {
        } else {
            break;
        }
        {
            int _e25 = band_6;
            float _e26 = shoal_buf15_(_e25, d_10, open_var_4);
            int _e27 = band_6;
            float a_8 = (_e26 * ((_e27 > 2) ? _e19 : 1.0));
            int _e33 = band_6;
            vec2 _e34 = sheet_uv_buf2_(q_26, _e33);
            int _e36 = band_6;
            float _e41 = u1[(3 + _e36)].z;
            float mean = smoothstep(24.0, 64.0, (pixel_5 * _e41));
            int _e46 = band_6;
            vec4 _e47 = texture(slopes_1, vec3(_e34, _e46));
            int _e50 = band_6;
            vec4 _e52 = textureLod(slopes_1, vec3(vec2(0.5), _e50), 16.0);
            vec4 t_6 = mix(_e47, vec4(0.0, 0.0, _e52.zw), mean);
            vec2 _e58 = s_2;
            s_2 = (_e58 + (t_6.xy * a_8));
            vec2 _e62 = v_1;
            v_1 = (_e62 + ((max((t_6.zw - (t_6.xy * t_6.xy)), vec2(0.0)) * a_8) * a_8));
            int _e74 = band_6;
            if ((_e74 < 3)) {
                float _e77 = foam;
                int _e78 = band_6;
                vec4 _e79 = texture(moves_1, vec3(_e34, _e78));
                int _e83 = band_6;
                vec4 _e85 = textureLod(moves_1, vec3(vec2(0.5), _e83), 16.0);
                foam = (_e77 + (((mix(_e79.w, _e85.w, mean) * a_8) * a_8) * _e19));
            }
        }
    }
    vec2 _e95 = s_2;
    float _e99 = u1[2].x;
    vec2 _e101 = v_1;
    float _e105 = u1[2].x;
    float _e110 = foam;
    return S5_Slope((_e95 * _e99), ((_e101 * _e105) + vec2(2e-5)), _e110);
}

S4_Seen surface_buf18_(S2_Lens lens_23, highp sampler2DArray moves_2, highp sampler2DArray slopes_2, highp sampler2D bed_14, highp sampler2D sky_4, highp sampler2D bubbles_1, highp sampler2D depth_15, highp sampler2D sheet_9, highp sampler2D marks, S4_Corner corner_var_4, S4_Place place_var_2, S4_Light light_5, bool toned_1) {
    vec4 ground = vec4(0.0);
    float far_var = 0.0;
    float high = 0.0;
    float deep = 4000.0;
    float soft_var_5 = 4000.0;
    vec2 rise_6 = vec2(0.0);
    vec2 open_var_5 = vec2(1.0);
    vec2 way_var = vec2(0.0);
    float around = 0.0;
    int i_6 = 0;
    vec4 mark = vec4(0.0, 0.0, 0.0, 1.0);
    float foam_1 = 0.0;
    vec4 bed_there = vec4(0.0);
    float share = 0.0;
    float fade = 0.0;
    vec4 film_1 = vec4(0.0);
    float wet_1 = 0.0;
    float edge = 0.0;
    float cover = 1.0;
    float w = 0.0;
    float edge_1 = 0.0;
    int i_7 = 0;
    bool local_2 = false;
    vec3 level_eye = vec3(0.0);
    vec3 w_1 = vec3(0.0);
    vec3 r_3 = vec3(0.0);
    vec3 k_1 = vec3(0.34, 0.055, 0.022);
    vec3 deep_colour = vec3(0.0);
    float clear = 1.0;
    vec3 water = vec3(0.0);
    float skin = 1.0;
    float t_3 = 0.12;
    float was = 0.0;
    float hit = -1.0;
    float edge_2 = 1.0;
    vec4 s_3 = vec4(0.0);
    int i_8 = 0;
    bool local_3 = false;
    float sure = 0.0;
    vec3 lit = vec3(0.0);
    float near = 0.0;
    float net = 1.0;
    vec3 l_4 = vec3(0.0);
    float sag = 0.0;
    vec3 eye_2 = place_var_2.eye;
    vec3 up_8 = place_var_2.up;
    vec2 uv_13 = place_var_2.uv;
    float dist_4 = place_var_2.dist;
    float mu_3 = place_var_2.mu;
    float pixel_6 = (dist_4 * lens_23.b.w);
    vec2 _e28 = place_buf1_(place_var_2.still);
    bool below_1 = (lens_23.lost.w > 0.5);
    bool has_sheet = (lens_23.more.x > 0.0);
    S4_Shore _e37 = shore(lens_23, depth_15, sheet_9, place_var_2);
    ground = _e37.sheet;
    float nu = max(dot(up_8, eye_2), 0.002);
    if (has_sheet) {
        high = (smoothstep(0.12, 0.35, dot(up_8, eye_2)) * smoothstep(80.0, 300.0, dist_4));
        if (_e37.none) {
            high = 0.0;
        }
        float _e64 = high;
        far_var = max(max(smoothstep(4000.0, 8000.0, dist_4), (1.0 - lens_23.more.z)), _e64);
    }
    if ((lens_23.rows.y > 0.5)) {
        far_var = 1.0;
    }
    float _e81 = level_of(_e28, pixel_6);
    float smooth_ = min((max(_e81, 0.5) + 1.0), 5.0);
    float _e88 = far_var;
    if ((_e88 < 1.0)) {
        float _e91 = height_buf11_res(bed_14, _e28, _e81);
        deep = -(_e91);
        float _e93 = deep;
        if (((_e93 < 20.0) && (dist_4 < 4000.0))) {
            vec3 _e99 = soft_buf12_res(bed_14, _e28, smooth_);
            soft_var_5 = -(_e99.x);
            rise_6 = _e99.yz;
        }
    }
    if ((((lens_23.rows.y <= 0.5) && (lens_23.more.z > 0.0)) && (dist_4 < 20000.0))) {
        if ((dist_4 < 4000.0)) {
            vec3 _e120 = soft_buf12_res(bed_14, _e28, smooth_);
            way_var = _e120.yz;
        }
        vec2 _e122 = way_var;
        vec2 _e123 = open_buf7_(bed_14, _e28, _e81, _e122);
        open_var_5 = mix(_e123, vec2(1.0), smoothstep(10000.0, 20000.0, dist_4));
    }
    if (!(has_sheet)) {
        float _e131 = deep;
        ground = vec4(0.32, 0.27, 0.19, -(_e131));
    }
    float _e137 = far_var;
    if ((_e137 > 0.0)) {
        float _e140 = deep;
        float _e142 = ground.w;
        float _e144 = far_var;
        deep = mix(_e140, -(_e142), _e144);
        vec2 z_8 = (vec2(3.5) / vec2(vec2(ivec2(uvec2(textureSize(sheet_9, 0).xy)))));
        bool loop_init_8 = true;
        while(true) {
            if (!loop_init_8) {
                int _e182 = i_6;
                i_6 = (_e182 + 1);
            }
            loop_init_8 = false;
            int _e158 = i_6;
            if ((_e158 < 4)) {
            } else {
                break;
            }
            {
                int _e160 = i_6;
                int _e166 = i_6;
                vec2 to = vec2(((_e160 < 2) ? 1.0 : -1.0), (((_e166 & 1) == 0) ? 1.0 : -1.0));
                float _e175 = around;
                float _e179 = shore_far(lens_23, depth_15, sheet_9, (uv_13 + (z_8 * to)), -(eye_2), dist_4);
                around = (_e175 + _e179);
            }
        }
        float _e184 = soft_var_5;
        float _e185 = around;
        float _e188 = far_var;
        soft_var_5 = mix(_e184, (-0.25 * _e185), _e188);
    }
    if ((lens_23.more.y > 0.0)) {
        vec4 _e201 = textureLod(marks, vec2(uv_13), 0.0);
        mark = _e201;
    }
    float _e203 = mark.x;
    float still_1 = (1.0 - smoothstep(0.0, 0.35, _e203));
    float _e209 = deep;
    float _e219 = open_var_5.x;
)"
R"(    S5_Slope _e220 = sloped_buf17_(moves_2, slopes_2, _e28, max(_e209, ((60.0 * smoothstep(20.0, 200.0, pixel_6)) + 0.02)), pixel_6, _e219);
    float _e221 = soft_var_5;
    vec4 _e222 = surf_buf14_(_e28, _e221);
    float _e224 = open_var_5.y;
    vec4 surf_var_3 = (_e222 * _e224);
    vec2 _e226 = rise_6;
    float _e238 = far_var;
    vec2 lean_in = ((clamp((_e226 * surf_var_3.w), vec2(-0.7), vec2(0.7)) * smoothstep(3.0, 0.6, pixel_6)) * (1.0 - _e238));
    vec2 bent = ((_e220.seen - lean_in) * still_1);
    vec2 rough_1 = (_e220.rough * still_1);
    float _e247 = deep;
    float _e248 = fwidth(_e247);
    float _e249 = soft_var_5;
    float _e250 = fwidth(_e249);
    float fall = max(_e248, _e250);
    float _e257 = far_var;
    float calm = (still_1 * mix(1.0, smoothstep(1.2, 0.5, ((fall * nu) / pixel_6)), _e257));
    float _e264 = u1[1].w;
    float _e265 = soft_var_5;
    float face_1 = (((1.0776 * sqrt((_e264 * max(_e265, 0.02)))) * max(nu, 0.05)) / pixel_6);
    foam_1 = ((_e220.foam + (mix((0.1 * surf_var_3.z), surf_var_3.y, smoothstep(0.5, 2.0, face_1)) * smoothstep(6.0, 1.5, pixel_6))) * calm);
    vec4 _e294 = u1[0];
    vec4 _e301 = u1[1];
    vec3 m_4 = normalize(((up_8 - (_e294.xyz * bent.x)) - (_e301.xyz * bent.y)));
    float _e308 = ground_far(lens_23, depth_15, uv_13, -(eye_2));
    vec3 ground_at = (-(eye_2) * _e308);
    vec3 _e311 = dFdx(ground_at);
    vec3 _e312 = dFdy(ground_at);
    vec3 wall_1 = cross(_e311, _e312);
    float gentle = smoothstep(0.72, 0.88, (abs(dot(wall_1, up_8)) / max(length(wall_1), 1e-12)));
    vec2 _e323 = place_buf1_(ground_at);
    vec2 sand_dx = dFdx(_e323);
    vec2 sand_dy = dFdy(_e323);
    vec2 q_dx = dFdx(_e28);
    vec2 q_dy = dFdy(_e28);
    vec2 _e328 = dFdx(bent);
    vec2 bent_dx = (_e328 * 0.03);
    vec2 _e331 = dFdy(bent);
    vec2 bent_dy = (_e331 * 0.03);
    float shore_width = fwidth(_e37.height);
    float gap = (_e308 - dist_4);
    float gap_width = fwidth(gap);
    float swell = dot((place_var_2.at - place_var_2.still), up_8);
    float _e342 = deep;
    float d1_ = max(_e342, 0.0);
    vec3 down = refract(-(eye_2), m_4, 0.75);
    float steep_1 = max(-(dot(down, up_8)), 0.25);
    vec4 _e352 = ground;
    bed_there = _e352;
    if ((((dist_4 < 2600.0) && has_sheet) && !(below_1))) {
        vec2 _e368 = seen_at(lens_23, (place_var_2.at + (down * min((max((d1_ + swell), 0.0) / steep_1), 60.0))));
        vec2 e_5 = min(_e368, (vec2(1.0) - _e368));
        vec2 _e373 = rows(lens_23, _e368);
        vec2 there = mix(uv_13, clamp(_e373, vec2(0.002), vec2(0.998)), smoothstep(0.002, 0.05, min(e_5.x, e_5.y)));
        vec4 _e386 = sheet_at(lens_23, depth_15, sheet_9, there);
        bed_there = _e386;
        float _e388 = bed_there.w;
        if ((_e388 > swell)) {
            vec4 _e390 = ground;
            bed_there = _e390;
        }
    }
    float _e392 = bed_there.w;
    float dv = max((swell - _e392), 0.0);
    float bed_way = (dv / steep_1);
    vec2 _e400 = place_buf1_((place_var_2.at + (down * bed_way)));
    vec2 bed_step = fwidth(_e400);
    if (below_1) {
        vec3 _e410 = from_below(lens_23, light_5, sky_4, place_var_2, m_4, (sqrt(((rough_1.x + rough_1.y) * 0.5)) + 0.01));
        return S4_Seen(vec4(_e410, 1.0), vec4(0.0), 0.0, 0.0, m_4, 0.0, 0.0);
    }
    wet_1 = place_var_2.wet;
    if (((((has_sheet && (lens_23.more.z > 0.0)) && !(_e37.none)) && (corner_var_4.beach.x > 0.0)) && (_e37.height > -0.17))) {
        float wide_5 = (_e308 * lens_23.b.w);
        float _e449 = level_of(_e323, wide_5);
        vec3 _e456 = soft_buf12_res(bed_14, _e323, min((max(_e449, 0.5) + 1.0), 5.0));
        vec2 slant = _e456.yz;
        float _e459 = height_buf11_res(bed_14, _e323, _e449);
        float h_11 = mix(_e37.height, _e459, 0.8);
        vec2 _e462 = beach_open_buf8_(bed_14, _e323, _e449, slant, h_11);
        S5_Swash _e464 = swash_buf10_(_e323, h_11, slant, _e462.y, wide_5);
        share = (smoothstep(-0.17, 0.03, _e37.height) * smoothstep(0.0, 0.3, corner_var_4.beach.x));
        edge = max(((length(slant) * wide_5) * 2.0), 0.004);
        float _e482 = wet_1;
        float _e483 = share;
        float _e484 = edge;
        float _e486 = edge;
        wet_1 = (_e482 * (1.0 - (_e483 * smoothstep(-(_e484), _e486, (_e37.height - corner_var_4.beach.y)))));
        float _e496 = share;
        share = (_e496 * corner_var_4.beach.z);
        float _e500 = share;
        if ((_e500 > 0.0)) {
            vec4 _e507 = u1[19];
            S4_Foam _e518 = foam_at(bubbles_1, ((_e323 - _e464.slip) + (_e507.xy * 12.0)), sand_dx, sand_dy, vec2(0.0), vec2(0.0), vec2(0.0));
            vec4 _e530 = beach_buf4_(lens_23, light_5, sky_4, _e518, (slant + ((bent * 0.12) * min((_e464.film.x * 12.0), 1.0))), _e464.film, wide_5, eye_2, up_8, mu_3);
            film_1 = _e530;
        }
        fade = (smoothstep(8.5, 5.0, (((place_var_2.mesh * place_var_2.mesh) * lens_23.b.w) / max(lens_23.up.w, 0.3))) * gentle);
    }
    float _e546 = share;
    if ((_e546 >= 1.0)) {
        vec4 _e551 = film_1;
        float _e552 = fade;
        return S4_Seen(vec4(0.0), _e551, 1.0, _e552, m_4, 0.0, dist_4);
    }
    if (has_sheet) {
        w = clamp((shore_width * 0.6), 0.02, 30.0);
        edge_1 = _e37.height;
        if ((dist_4 > 30000.0)) {
            vec2 z_9 = (vec2(1.2) / vec2(vec2(ivec2(uvec2(textureSize(sheet_9, 0).xy)))));
            bool loop_init_9 = true;
            while(true) {
                if (!loop_init_9) {
                    int _e603 = i_7;
                    i_7 = (_e603 + 1);
                }
                loop_init_9 = false;
                int _e578 = i_7;
                if ((_e578 < 4)) {
                } else {
                    break;
                }
                {
                    int _e580 = i_7;
                    int _e586 = i_7;
                    float _e597 = shore_at(lens_23, depth_15, sheet_9, (uv_13 + (z_9 * vec2(((_e580 < 2) ? 1.0 : -1.0), (((_e586 & 1) == 0) ? 1.0 : -1.0)))));
                    if ((_e597 > -60.5)) {
                        float _e600 = edge_1;
                        edge_1 = min(_e600, _e597);
                    }
                }
            }
            float _e605 = w;
            w = clamp(_e605, 0.02, 8.0);
        }
        float _e609 = w;
        float _e610 = w;
        float _e612 = edge_1;
        cover = mix(1.0, smoothstep(_e609, -(_e610), _e612), smoothstep(500.0, 2600.0, dist_4));
        if (((dist_4 < 500.0) && !(_e37.none))) {
            local_2 = (ivec2(uvec2(textureSize(depth_15, 0).xy)).x >= int((lens_23.size.x * 0.9)));
        } else {
            local_2 = false;
        }
        bool _e636 = local_2;
        if (_e636) {
            float g_2 = min(gap_width, (pixel_6 / max(dot(up_8, eye_2), 0.002)));
            float _e642 = cover;
            cover = (_e642 * mix(smoothstep(0.0, max(g_2, 0.0001), gap), 1.0, smoothstep(300.0, 500.0, dist_4)));
        }
        float _e653 = cover;
        float _e654 = wet_1;
        cover = (_e653 * _e654);
        float _e656 = cover;
        if ((_e656 <= 0.0)) {
            vec4 _e661 = film_1;
            float _e662 = share;
            float _e663 = fade;
            return S4_Seen(vec4(0.0), _e661, _e662, _e663, m_4, 0.0, dist_4);
        }
    }
    float spread_1 = ((rough_1.x + rough_1.y) + 1e-5);
    float sg = sqrt((spread_1 * 0.5));
    vec3 sun_1 = light_5.sun;
    vec3 ambient_1 = (light_5.sky + light_5.lamp);
    float shines_1 = smoothstep(-0.02, 0.02, mu_3);
    float mv = dot(m_4, eye_2);
    level_eye = (eye_2 - (up_8 * dot(eye_2, up_8)));
    vec3 _e686 = level_eye;
    vec3 _e687 = level_eye;
    level_eye = (_e686 / vec3(max(length(_e687), 0.0001)));
    vec3 _e693 = level_eye;
    w_1 = normalize((m_4 + (_e693 * (((spread_1 * 0.5) / ((max(mv, 0.0) + (sg * 0.8)) + 0.0001)) + (max((0.01 - mv), 0.0) * 1.1)))));
    vec3 _e715 = w_1;
    float nv_1 = clamp(dot(_e715, eye_2), 0.004, 1.0);
    float mirror_1 = (0.02 + ((0.98 * pow((1.0 - nv_1), (5.0 * exp((-2.69 * sg))))) / (1.0 + (22.7 * pow(sg, 1.5)))));
    vec3 _e740 = w_1;
    r_3 = reflect(-(eye_2), _e740);
    vec3 _e743 = r_3;
    vec3 _e744 = r_3;
    r_3 = normalize((_e743 + ((up_8 * max(0.0, (0.01 - dot(_e744, up_8)))) * 1.4)));
    vec3 _e755 = r_3;
    vec3 _e764 = sky_at(lens_23, sky_4, _e755, up_8, clamp(log2((1.0 + (sg * 28.0))), 0.0, 4.0));
    float a2_1 = (spread_1 + 3e-5);
    vec3 half_1 = normalize((eye_2 + lens_23.sun.xyz));
    float ch_1 = max(dot(m_4, half_1), 0.001);
    float c2_1 = (ch_1 * ch_1);
    float lobe = (exp((-((1.0 - c2_1)) / (c2_1 * a2_1))) / (((3.14159 * a2_1) * c2_1) * c2_1));
    float ns = dot(m_4, lens_23.sun.xyz);
    float part = (0.02 + (0.98 * pow((1.0 - max(dot(eye_2, half_1), 0.0)), 5.0)));
    vec3 glitter = ((sun_1 * min(((((part * lobe) * step(0.0, (ns + (sg * 2.0)))) / (((4.0 * max(nu, (sg * 0.75))) * max(mu_3, (sg * 0.75))) + 0.004)) * max(max(ns, 0.0), (sg * 0.35))), 24.0)) * shines_1);
    vec3 day_1 = (((sun_1 * max(mu_3, 0.0)) * 0.95) + ambient_1);
    float _e850 = deep;
    deep_colour = (vec3(0.0028, 0.0125, 0.0245) * mix(vec3(1.0), vec3(1.5, 1.6, 0.95), smoothstep(120.0, 8.0, _e850)));
    float _e870 = u1[2].x;
    float crest = (clamp(((swell + 0.25) * 1.1), 0.0, 1.6) * _e870);
    float _e901 = clear;
    vec3 thin = ((((vec3(0.004, 0.034, 0.026) * crest) * ((pow(max(dot(-(eye_2), normalize(((lens_23.sun.xyz - (up_8 * mu_3)) + vec3(0.0001)))), 0.0), 3.0) * 1.1) + 0.12)) * (1.0 - (0.6 * nv_1))) * _e901);
    vec3 _e903 = deep_colour;
    float _e908 = foam_1;
    vec3 body = ((((_e903 + ((vec3(0.02, 0.075, 0.07) * clamp(_e908, 0.0, 1.0)) * 0.45)) / vec3(3.14159)) * day_1) + ((thin * (sun_1 + ambient_1)) / vec3(3.14159)));
    water = body;
    float _e937 = ground.w;
    float _e942 = ground.w;
    float _e947 = mark.w;
    if ((((((lens_23.more.y > 0.0) && (dist_4 < 6000.0)) && (_e937 > -3000.0)) && (_e942 < 4.0)) && (_e947 < 0.5))) {
        vec3 to_1 = refract(-(eye_2), normalize(mix(m_4, up_8, mix(0.6, 1.0, smoothstep(20.0, 400.0, dist_4)))), 0.75);
        while(true) {
            int _e975 = i_8;
            if ((_e975 < 20)) {
            } else {
                break;
            }
            {
                float _e979 = t_3;
                vec3 b_9 = (place_var_2.at + (to_1 * _e979));
                vec2 _e982 = seen_at(lens_23, b_9);
                if (((((_e982.x < 0.0) || (_e982.y < 0.0)) || (_e982.x > 1.0)) || (_e982.y > 1.0))) {
                    break;
                }
                vec2 _e998 = rows(lens_23, _e982);
                vec4 _e1000 = textureLod(marks, vec2(_e998), 0.0);
                if ((_e1000.w < 0.5)) {
                    float _e1008 = ground_far(lens_23, depth_15, _e998, normalize(b_9));
                    local_3 = (length(b_9) > _e1008);
                } else {
                    local_3 = false;
                }
                bool within = local_3;
                if (within) {
                    vec4 _e1012 = sheet_at(lens_23, depth_15, sheet_9, _e998);
                    s_3 = _e1012;
                    float _e1013 = t_3;
                    hit = _e1013;
                    edge_2 = min(min(_e982.x, (1.0 - _e982.x)), min(_e982.y, (1.0 - _e982.y)));
                }
                int _e1025 = i_8;
                int _e1028 = i_8;
                if (((_e1025 > 13) || (within && (_e1028 < 13)))) {
                    int _e1033 = i_8;
                    i_8 = max(_e1033, 13);
                    if (within) {
                        float _e1036 = was;
                        float _e1037 = t_3;
                        t_3 = ((_e1036 + _e1037) * 0.5);
                    } else {
                        float _e1041 = t_3;
                        was = _e1041;
                        float _e1042 = hit;
                        if ((_e1042 > 0.0)) {
                            float _e1045 = t_3;
                            float _e1046 = hit;
)"
R"(                            t_3 = ((_e1045 + _e1046) * 0.5);
                        }
                    }
                    float _e1050 = hit;
                    if ((_e1050 < 0.0)) {
                        break;
                    }
                } else {
                    float _e1053 = t_3;
                    was = _e1053;
                    float _e1054 = t_3;
                    t_3 = (_e1054 * 1.65);
                    float _e1057 = t_3;
                    if ((_e1057 > 70.0)) {
                        break;
                    }
                }
                int _e1060 = i_8;
                i_8 = (_e1060 + 1);
            }
        }
        float _e1065 = ground_far(lens_23, depth_15, uv_13, normalize(place_var_2.at));
        float back_4 = clamp((_e1065 - dist_4), 0.05, 70.0);
        float _e1072 = hit;
        if ((_e1072 > 0.0)) {
            float _e1075 = edge_2;
            sure = smoothstep(0.0, 0.08, _e1075);
        }
        vec4 _e1079 = ground;
        vec4 _e1080 = s_3;
        float _e1081 = sure;
        s_3 = mix(_e1079, _e1080, _e1081);
        float _e1083 = hit;
        float _e1084 = sure;
        hit = mix(back_4, _e1083, _e1084);
        float _e1087 = s_3.w;
        float dv_1 = max((swell - max(_e1087, -80.0)), 0.0);
        vec4 _e1093 = s_3;
        vec3 _e1095 = bed_light(_e1093.xyz, day_1, toned_1);
        vec3 _e1098 = k_1;
        float _e1107 = hit;
        float _e1110 = hit;
        float _e1117 = hit;
        vec3 _e1122 = k_1;
        float _e1129 = hit;
        water = ((((_e1095 * 0.8) * exp(((-((_e1098 + vec3(0.0, 0.006, 0.016))) * ((dv_1 * 1.1) + _e1107)) - vec3((0.02 * _e1110))))) * smoothstep(60.0, 8.0, _e1117)) + (body * (vec3(1.0) - exp((-(((_e1122 * 2.0) + vec3(0.03))) * max(dv_1, (_e1129 * 0.5)))))));
    } else {
        float _e1140 = deep;
        float _e1144 = ground.w;
        if (((_e1140 < 90.0) || (_e1144 > -90.0))) {
            lit = (vec3(0.10185924, 0.08594374, 0.060478926) * day_1);
            float _e1155 = ground.w;
            if ((_e1155 >= -3000.0)) {
                vec4 _e1158 = ground;
                vec3 _e1160 = bed_light(_e1158.xyz, day_1, toned_1);
                lit = _e1160;
            }
            vec3 _e1161 = lit;
            vec3 _e1162 = k_1;
            vec3 _e1169 = k_1;
            water = ((_e1161 * exp(((-(_e1162) * 2.1) * d1_))) + (body * (vec3(1.0) - exp((-(((_e1169 * 2.0) + vec3(0.03))) * d1_)))));
            near = (smoothstep(2600.0, 1200.0, dist_4) * lens_23.more.x);
            float _e1190 = near;
            if ((_e1190 > 0.0)) {
                float _e1194 = bed_there.w;
                if ((_e1194 < -3000.0)) {
                    near = 0.0;
                }
                float dm = max((d1_ + swell), 0.0);
                float _e1201 = near;
                near = (_e1201 * (smoothstep(3.0, 1.6, (dv / (dm + 0.4))) * max(smoothstep(0.02, 0.2, (dv / (dm + 0.05))), smoothstep(0.6, 0.2, dm))));
                float foot_2 = clamp((max(bed_step.x, bed_step.y) * 0.7), ((((dist_4 + bed_way) * lens_23.b.w) * 0.5) / max(nu, 0.08)), 1.0);
                if (((dv > 0.02) && (foot_2 < 0.35))) {
                    vec2 _e1245 = place_buf1_(lens_23.sun.xyz);
                    float _e1250 = caustic_buf3_(slopes_2, (_e400 + ((_e1245 * dv) * 0.75)), dv, foot_2);
                    net = mix(1.0, _e1250, (((smoothstep(0.35, 0.06, foot_2) * smoothstep(0.0, 0.25, dv)) * exp((-(dv) * 0.06))) * smoothstep(0.02, 0.2, mu_3)));
                }
                float _e1275 = near;
                skin = mix(1.0, smoothstep(0.0, (0.03 + (pixel_6 * 0.5)), dv), _e1275);
                float _e1278 = foam_1;
                float _e1286 = near;
                float _e1288 = deep;
                vec2 _e1292 = rise_6;
                float _e1295 = open_var_5.y;
                float _e1296 = reach_buf0_res(length(_e1292), _e1295);
                foam_1 = (_e1278 + ((((smoothstep(0.1, 0.015, dv) * surf_var_3.z) * 0.55) * _e1286) * (1.0 - (smoothstep(0.45, 0.25, _e1288) * smoothstep(0.01, 0.05, _e1296)))));
                vec4 _e1305 = bed_there;
                vec3 _e1307 = bed_light(_e1305.xyz, day_1, toned_1);
                float _e1308 = net;
                vec3 _e1317 = k_1;
                vec3 _e1322 = k_1;
                vec3 bed_seen = (((_e1307 * _e1308) * mix(1.0, 0.62, smoothstep(0.0, 0.05, dv))) * exp((((-(_e1317) * dv) * 1.1) - ((_e1322 + vec3(0.02)) * bed_way))));
                vec3 _e1330 = water;
                vec3 _e1331 = k_1;
                float _e1345 = near;
                water = mix(_e1330, (bed_seen + (body * (vec3(1.0) - exp((-(((_e1331 * 2.0) + vec3(0.03))) * dv))))), _e1345);
            }
        }
    }
    vec3 _e1347 = water;
    float _e1353 = skin;
    l_4 = ((_e1347 * (1.0 - mirror_1)) + (((_e764 * mirror_1) + glitter) * mix(0.35, 1.0, _e1353)));
    float _e1360 = foam_1;
    float much_2 = min(max(_e1360, 0.0), mix(0.86, 1.0, smoothstep(0.01, 0.2, pixel_6)));
    if ((much_2 > 0.004)) {
        vec4 _e1374 = u1[19];
        S4_Foam _e1381 = foam_at(bubbles_1, (_e28 + (_e1374.xy * 12.0)), q_dx, q_dy, (bent * 0.03), bent_dx, bent_dy);
        vec2 _e1382 = covered(_e1381, much_2, pixel_6);
        vec3 n_6 = normalize(mix(up_8, m_4, 1.3));
        vec3 _e1386 = l_4;
        l_4 = mix(_e1386, (((vec3(0.62, 0.64, 0.65) * _e1382.y) * (((sun_1 * max(((dot(n_6, lens_23.sun.xyz) * 0.72) + 0.28), 0.0)) * shines_1) + ambient_1)) / vec3(3.14159)), (_e1382.x * 0.94));
    }
    vec3 _e1413 = l_4;
    float _e1423 = mark.x;
    l_4 = mix(_e1413, ((vec3(0.62, 0.68, 0.72) * day_1) / vec3(3.14159)), (_e1423 * smoothstep(0.5, 4.0, pixel_6)));
    float radius = lens_23.a.w;
    if ((radius < 500000000.0)) {
        sag = (((radius - length(((lens_23.up.xyz * (lens_23.up.w + radius)) + place_var_2.still))) / max(dot(up_8, eye_2), 0.12)) * smoothstep(20000.0, 100000.0, dist_4));
    }
    vec3 _e1453 = l_4;
    float _e1454 = cover;
    vec4 _e1456 = film_1;
    float _e1457 = share;
    float _e1458 = fade;
    float _e1464 = sag;
    return S4_Seen(vec4(_e1453, _e1454), _e1456, _e1457, _e1458, m_4, clamp((1.0 / spread_1), 12.0, 400.0), max((dist_4 - _e1464), (dist_4 * 0.5)));
}

void main() {
    S4_Corner corner_var = S4_Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2);
    S2_Lens lens_25 = u0;
    Air air_4 = u2;
    S4_Place _e6 = under(lens_25, corner_var, tex5);
    vec3 _e7 = sun_light(air_4);
    vec3 _e8 = sky_light(air_4);
    S4_Light light_7 = S4_Light(_e7, _e8, vec3(0.0));
    S4_Seen _e30 = surface_buf18_(lens_25, tex0, tex1, tex2, tex3, tex4, tex5, tex6, tex7, corner_var, _e6, light_7, (air_4.sky.w > 0.5));
    vec3 _e34 = through(air_4, _e30.light.xyz, _e30.air);
    vec3 _e35 = kept(air_4, _e34);
    vec3 _e39 = through(air_4, _e30.beach.xyz, _e6.dist);
    vec3 _e40 = kept(air_4, _e39);
    vec4 run_19_ = (vec4((_e40 * _e30.beach.w), _e30.beach.w) * _e30.fade);
    vec4 shown = mix(vec4((_e35 * _e30.light.w), _e30.light.w), run_19_, _e30.share);
    if (((_e30.light.w <= 0.0) && (shown.w <= 0.002))) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    _fs2p_location0 = shown;
    return;
}
#endif
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if NEMI_HDR
struct S2_Lens {
    float4x4 clip;
    float4 wide;
    float4 x;
    float4 y;
    float4 z;
    float4 depth;
    float4 up;
    float4 a;
    float4 b;
    float4 sun;
    float4 grid;
    float4 size_;
    float4 down;
    float4 lost;
    float4 more;
    float4 rows;
    float4 tint;
};

struct S4_Corner {
    float4 position [[position]];
    float3 still [[user(locn0)]];
    float3 moved [[user(locn1)]];
    float3 beach [[user(locn2)]];
};

struct S4_Place {
    float3 at;
    float3 still;
    float3 eye;
    float3 up;
    float2 uv;
    float mesh_;
    float wet;
    float dist;
    float mu;
};

struct Air {
    float4 sun;
    float4 sky;
    float4 fog;
    float4 zenith;
    float4 glow;
};

struct S2_Far {
    float4 sheet;
    float shore;
};

struct S4_Shore {
    float4 sheet;
    float height;
    float3 under;
    bool none;
};

struct S5_Slope {
    float2 seen;
    float2 rough;
    float foam;
};

struct S4_Light {
    float3 sun;
    float3 sky;
    float3 lamp;
};

struct S5_Swash {
    float4 film;
    float2 slip;
};

struct S4_Foam {
    float wide;
    float middle;
    float fine;
};

struct S4_Seen {
    float4 light;
    float4 beach;
    float share;
    float fade;
    float3 normal;
    float sharp;
    float air;
};

inline __attribute__((always_inline)) float level_of(float2 q, float step_) {
    float d = max(abs(q.x), abs(q.y));
    return clamp(max(log2(max(d, 1.0f) / 104.0f) * 0.5f + 1.0f, log2(max(step_, 2.0f) / 2.0f) * 0.5f), 0.0f, 5.0f);
}

inline __attribute__((always_inline)) float4 cell(texture2d<float> bed, int x, int y, int l) {
    return bed.read(uint2(int2((x & 127) + l * 128, y & 127)));
}

inline __attribute__((always_inline)) float3 three(uint h) {
    return float3(float(h & 1023u), float((h >> 10) & 1023u), float((h >> 20) & 1023u)) / 1023.0f;
}

inline __attribute__((always_inline)) uint hashed(int3 p, uint seed) {
    uint h = seed * uint(2654435761u);
    h = (h ^ uint(p.x)) * uint(2246822519u);
    h = h ^ (h >> 15);
    h = (h ^ uint(p.y)) * uint(3266489917u);
    h = h ^ (h >> 13);
    h = (h ^ uint(p.z)) * uint(668265263);
    h = h ^ (h >> 16);
    return (h * uint(374761393)) ^ (h >> 11);
}

inline __attribute__((always_inline)) float noise(int3 cell_var, float3 f, uint seed) {
    float3 whole = floor(f);
    int3 from = cell_var + int3(int3(whole));
    float3 w = f - whole;
    float3 u = w * w * w * (w * (w * 6.0f - 15.0f) + 10.0f);
    float v = float(0.0f);
    for (int k = 0, k_end1 = 8; k < k_end1; k++) {
        int3 c = int3(k & 1, (k >> 1) & 1, k >> 2);
        float3 at = float3(float3(c));
        float3 m = mix(1.0f - u, u, at);
        v += m.x * m.y * m.z * dot(three(hashed(from + c, seed)) * 2.0f - 1.0f, w - at);
    }
    return v * 1.5f;
}

inline __attribute__((always_inline)) float3 sea_space_place(float3 p) {
    return p;
}

inline __attribute__((always_inline)) float reach_buf0(constant float4* waves, float slope, float surf_var) {
    return surf_var * waves[2].x * clamp(4.5f * slope, 0.08f, 0.42f) * smoothstep(0.6f, 0.3f, slope);
}

inline __attribute__((always_inline)) float sea_waves_noise_buf1(constant float4* waves, float2 q, int which, float2 wide, float t, uint seed) {
    return noise(int3(int2(int2(waves[21 + which].xy)), 0), float3(waves[13 + which].xy + q / wide, t), seed);
}

inline __attribute__((always_inline)) float4 front_buf2(constant float4* waves, float2 q, float soft_var, float wide) {
    float share = smoothstep(8.0f, 3.0f, soft_var) * smoothstep(-0.35f, 0.05f, soft_var) * waves[2].x;
    if (share <= 0.0f) {
        return float4(0.0f);
    }
    float n = sea_waves_noise_buf1(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf1(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = (waves[0].w + 2.0f * sqrt(max(soft_var, 0.0f) / waves[1].w) / waves[2].z) / 8.98246f + n * 0.55f;
    float u = fract(phase);
    float low = max(soft_var, 0.0f);
    float set = clamp(0.8f + 1.15f * sea_waves_noise_buf1(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.6f * sea_waves_noise_buf1(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.06f, 1.4f);
    float high = min(0.42f * low + 0.1f, 0.8f) * set * share;
    float face = smoothstep(1.0f - wide, 1.0f, u);
    float back = exp((-u) * 4.6f);
    float breaks = smoothstep(2.3f, 1.0f, low) * smoothstep(0.2f, 0.6f, set);
    float e = clamp((u - 1.0f + wide) / wide, 0.0f, 1.0f);
    float grow = float(0.0f);
    if (soft_var > 0.02f) {
        grow = high * (6.0f * e * (1.0f - e) / wide - 4.6f * back) / (sqrt(waves[1].w * soft_var) * waves[2].z * 8.98246f);
    }
    float wash = smoothstep(0.55f, 0.12f, soft_var) * (0.3f + 0.62f * exp((-u) * 2.6f));
    return float4(high * (face + back - 0.22f), share * max(breaks * min(set * 1.25f, 1.2f) * (max(face * face, exp((-u) * 6.5f)) + 0.05f), wash * 1.1f), share * max(breaks, wash * 8.0f), grow);
}

inline __attribute__((always_inline)) float shoal_buf3(constant float4* waves, int band, float d, float open_var) {
    return (1.0f - exp((-max(d, 0.0f)) / waves[3 + band].w)) * select(open_var, mix(0.4f, 1.0f, open_var), band > 2);
}

inline __attribute__((always_inline)) float2 sheet_uv_buf4(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float gust_buf5(constant float4* waves, float2 q, float pixel) {
    float a = smoothstep(400.0f, 130.0f, pixel);
    float b = smoothstep(90.0f, 30.0f, pixel);
    float g = float(0.0f);
    if (a > 0.0f) {
        g += 0.3f * a * sea_waves_noise_buf1(waves, q, 0, float2(1900.0f, 900.0f), waves[0].w * 0.004f, 401u);
    }
    if (b > 0.0f) {
        g += 0.35f * b * sea_waves_noise_buf1(waves, q, 1, float2(430.0f, 270.0f), waves[0].w * 0.012f, 402u);
    }
    return clamp(1.0f + g, 0.5f, 1.5f);
}

inline __attribute__((always_inline)) float3 moved_buf6(constant float4* waves, texture2d_array<float> sheet, sampler sheet_sampler, float2 q, float d, float soft_var, float spacing, float2 open_var, float slope) {
    float3 m = float3(0.0f);
    float g = gust_buf5(waves, q, spacing);
    for (int band = 0, band_end2 = 5; band < band_end2; band++) {
        float lod = log2(max(spacing * waves[3 + band].z, 0.001f)) + 1.5f;
        if (lod <= 7.0f) {
            m = m + sheet.sample(sheet_sampler, sheet_uv_buf4(waves, q, band), uint(band), level(max(lod, 0.0f))).xyz * shoal_buf3(waves, band, d, open_var.x) * select(1.0f, g, band > 2);
        }
    }
    m = m * waves[2].x;
    if ((spacing < 8.0f) && (soft_var < 14.0f)) {
        float wide = max(0.12f, 3.0f * spacing * slope / (sqrt(waves[1].w * max(soft_var, 0.05f)) * waves[2].z * 8.98246f));
        m.z += front_buf2(waves, q, soft_var, min(wide, 0.6f)).x * open_var.y * smoothstep(8.0f, 2.5f, spacing) * smoothstep(0.9f, 0.4f, wide);
    }
    m.z = max(m.z, (-0.6f) * max(d, 0.0f));
    return m;
}

inline __attribute__((always_inline)) float4 level_at_buf7(constant float4* levels, texture2d<float> bed, float2 q, int l) {
    float2 u = q / (2.0f * exp2(float(2 * l))) + levels[l].xy;
    float2 f = floor(u);
    int2 i = int2(int2(f)) + int2(int2(levels[l].zw)) + 128;
    float2 w = u - f;
    float4 near = mix(cell(bed, i.x, i.y, l), cell(bed, i.x + 1, i.y, l), w.x);
    float4 far_var = mix(cell(bed, i.x, i.y + 1, l), cell(bed, i.x + 1, i.y + 1, l), w.x);
    return mix(near, far_var, w.y);
}

inline __attribute__((always_inline)) float4 both_buf8(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    int l = int(floor(level_));
    float t = smoothstep(0.65f, 1.0f, level_ - float(l));
    float4 h = level_at_buf7(levels, bed, q, l);
    if ((t > 0.0f) && (l < 5)) {
        return mix(h, level_at_buf7(levels, bed, q, l + 1), t);
    }
    return h;
}

inline __attribute__((always_inline)) float2 open_buf9(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise) {
    float4 o = both_buf8(levels, bed, q, level_);
    return float2(o.y, smoothstep(0.35f, 0.8f, o.y) * smoothstep(-0.7f, 0.5f, (-dot(rise, o.zw)) / (length(rise) + 0.004f)));
}

inline __attribute__((always_inline)) float2 beach_open_buf10(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise, float h) {
    float b = max(length(rise), 0.03f);
    float far_var = clamp(h, 0.0f, 2.0f) / b + 6.0f;
    float2 a = (-rise) / b;
    float2 s = float2(-a.y, a.x);
    float2 o = float2(0.0f);
    for (int i = 0, i_end3 = 5; i < i_end3; i++) {
        float k = float(i) - 2.0f;
        o = o + open_buf9(levels, bed, q + (a * (1.0f - 0.09f * k * k) + s * k * 0.45f) * far_var * (1.0f + 0.2f * abs(k)), level_, rise);
    }
    return o * 0.2f;
}

inline __attribute__((always_inline)) float height_buf11(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    return both_buf8(levels, bed, q, level_).x;
}

inline __attribute__((always_inline)) float3 soft_buf12(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    float e = exp2(2.0f * floor(level_));
    float a = height_buf11(levels, bed, q + float2(-e, -e), level_);
    float b = height_buf11(levels, bed, q + float2(e, -e), level_);
    float c = height_buf11(levels, bed, q + float2(-e, e), level_);
    float d = height_buf11(levels, bed, q + float2(e, e), level_);
    return float3((a + b + c + d) * 0.25f, (b + d - a - c) / (4.0f * e), (c + d - a - b) / (4.0f * e));
}

inline __attribute__((always_inline)) float2 place_buf13(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

inline __attribute__((always_inline)) S4_Corner corner_buf14(S2_Lens lens, constant float4* waves, constant float4* levels, texture2d_array<float> moves, sampler moves_sampler, texture2d<float> bed, int index, int instance) {
    int r = index / 33;
    int s = (index % 33) + (int(lens.grid.w) + instance) * 32;
    float arc = select(min(exp((lens.grid.y + float(r)) * lens.grid.x), lens.grid.z), 0.0f, r == 0);
    float turn = 6.2831855f * float(s) / lens.size_.z;
    float radius = lens.a.w;
    float t = arc / radius;
    float t2 = t * t;
    float along_var = select(radius * sin(t), arc * (1.0f - t2 * (1.0f - t2 * 0.05f) / 6.0f), t < 0.25f);
    float down = select(radius * (1.0f - cos(t)), arc * t * 0.5f * (1.0f - t2 * (1.0f - t2 / 30.0f) / 12.0f), t < 0.25f);
    float3 side = lens.a.xyz * cos(turn) + lens.b.xyz * sin(turn);
    float3 p = side * along_var - lens.up.xyz * (lens.up.w + down);
    float3 up = normalize(lens.up.xyz * (radius - down) + side * along_var);
    float l = length(p);
    float space = max(arc * lens.grid.x, 0.02f);
    float nearer = float(0.0f);
    float3 m = float3(0.0f);
    float3 beach_var = float3(0.0f, 0.0f, 1.0f);
    if ((l < 20000.0f) && (lens.more.z > 0.0f)) {
        float2 q = place_buf13(waves, p);
        float level_ = level_of(q, space);
        float d = -height_buf11(levels, bed, q, level_);
        float soft_var = float(20.0f);
        float2 rise = float2(0.0f);
        if ((d < 20.0f) && (space < 8.0f)) {
            float3 b = soft_buf12(levels, bed, q, min(level_ + 1.0f, 5.0f));
            soft_var = -b.x;
            rise = b.yz;
        }
        float2 open_var = float2(0.0f);
        if (d < 0.3f) {
            open_var = beach_open_buf10(levels, bed, q, level_, rise, -d);
        } else {
            open_var = open_buf9(levels, bed, q, level_, rise);
        }
        m = moved_buf6(waves, moves, moves_sampler, q, d, soft_var, space, open_var, length(rise)) * smoothstep(20000.0f, 8000.0f, l);
        if (((d < 0.9f) && (space < 8.0f)) && (lens.more.x > 0.0f)) {
            float b = length(rise);
            float reach_var = reach_buf0(waves, b, open_var.y);
            float top = (1.0f - lens.rows.z) * 2.6f * reach_var * smoothstep(16.0f, 9.0f, l * l * lens.b.w / max(lens.up.w, 0.3f));
)"
R"(            float z = -d;
            float lift = smoothstep(0.008f, 0.02f, reach_var);
            float share = smoothstep(0.02f, 0.05f, reach_var);
            beach_var = float3(0.0f, m.z * (1.0f - share), share);
            if (((lift > 0.0f) && (top > 0.01f)) && (z < top)) {
                float on = smoothstep(0.4f, 0.1f, d) * lift;
                beach_var.x = smoothstep(0.7f, 0.4f, d) + smoothstep(0.1f, -0.05f, d);
                m.x *= 1.0f - on;
                m.y *= 1.0f - on;
                float lie = z + (0.08f + space * (0.03f + 0.6f * min(b, 0.3f))) * on;
                float eye = lens.up.w - 0.03f;
                if (z < eye) {
                    lie = min(lie, mix(z, eye, 0.7f));
                }
                m.z = mix(m.z, max(m.z, lie), lift);
                nearer = lift * mix(0.5f * smoothstep(0.9f, 0.5f, d), 1.0f, on) * min(0.3f + 0.02f * l, 0.3f * l);
            }
        }
    }
    float3 moved_var = p + waves[0].xyz * m.x + waves[1].xyz * m.y + up * m.z;
    float4 at = lens.clip * float4(sea_space_place(moved_var * (1.0f - nearer / max(length(moved_var), 0.001f)) / lens.depth.w), 1.0f);
    at.z -= at.w * 8e-7f * smoothstep(800.0f, 3000.0f, l);
    at.z = min(at.z, at.w * 0.9999995f);
    return S4_Corner{at, p, moved_var, beach_var};
}

vertex S4_Corner vs_main(uint index_in [[vertex_id]], uint instance_in [[instance_id]], constant S2_Lens& lens [[buffer(1)]], constant float4* waves [[buffer(2)]], constant float4* levels [[buffer(4)]], texture2d_array<float> moves [[texture(0)]], sampler moves_sampler [[sampler(0)]], texture2d<float> bed [[texture(2)]]) {
    int index = int(index_in);
    int instance = int(instance_in);
    return corner_buf14(lens, waves, levels, moves, moves_sampler, bed, index, instance);
}

inline __attribute__((always_inline)) float back_at(texture2d<float> depth, int2 i, int2 last) {
    return 1.0f - depth.read(uint2(clamp(i, int2(0), last))).x;
}

inline __attribute__((always_inline)) float way(float d) {
    return d;
}

inline __attribute__((always_inline)) float far(S2_Lens lens, float back, float along_var) {
    if (back <= 0.0f) {
        return 1e30f;
    }
    return way(lens.depth.x / (back + lens.depth.y) / along_var) * lens.depth.w;
}

inline __attribute__((always_inline)) float along(S2_Lens lens, float3 d) {
    return max(-dot(d, lens.z.xyz), 0.0001f);
}

inline __attribute__((always_inline)) float ground_far(S2_Lens lens, texture2d<float> depth, float2 uv, float3 d) {
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    float2 at = uv * float2(float2(z)) - 0.5f;
    float2 f = floor(at);
    float2 q = at - f;
    int2 i = int2(int2(f));
    float4 h = float4(back_at(depth, i, z - 1), back_at(depth, i + int2(1, 0), z - 1), back_at(depth, i + int2(0, 1), z - 1), back_at(depth, i + int2(1, 1), z - 1));
    float low = min(min(h.x, h.y), min(h.z, h.w));
    float high = max(max(h.x, h.y), max(h.z, h.w));
    float b = mix(mix(h.x, h.y, q.x), mix(h.z, h.w, q.x), q.y);
    if (high > low * 1.15f) {
        b = select(select(h.w, h.z, q.x < 0.5f), select(h.y, h.x, q.x < 0.5f), q.y < 0.5f);
    }
    return far(lens, b, along(lens, d));
}

inline __attribute__((always_inline)) S4_Place under(S2_Lens lens, S4_Corner corner_var, texture2d<float> depth) {
    float3 up = normalize(lens.up.xyz * (lens.up.w + lens.a.w) + corner_var.still);
    float3 eye = -normalize(corner_var.moved);
    float2 uv = corner_var.position.xy / lens.size_.xy;
    float mesh_ = length(corner_var.moved);
    float flat = dot(up, eye);
    float sea = max(lens.up.w - corner_var.beach.y, 0.01f) / max(flat, 0.002f);
    float bank = ground_far(lens, depth, uv, -eye);
    float over = sea - bank;
    float w = clamp(fwidth(over), 0.002f, 1.0f);
    float3 at = corner_var.moved;
    float3 still = corner_var.still;
    float wet = float(1.0f);
    if ((corner_var.beach.x > 0.0f) && (lens.lost.w < 0.5f)) {
        float s = smoothstep(1.0f, 1.9f, corner_var.beach.x);
        float t = min(sea, bank);
        wet = 1.0f - s * smoothstep(-w, w, select(over, 1000.0f, flat < 0.002f));
        if (t > mesh_) {
            at = (-eye) * mix(mesh_, t, s);
            still = mix(corner_var.still, (-eye) * t, s);
        }
    }
    return S4_Place{at, still, eye, up, uv, mesh_, wet, length(at), dot(up, lens.sun.xyz)};
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float3 decode(float3 c) {
    {
        return from_srgb(c);
    }
}

inline __attribute__((always_inline)) float3 sun_light(Air air) {
    return decode(air.sun.xyz) * air.sun.w * 3.14159f;
}

inline __attribute__((always_inline)) float3 sky_light(Air air) {
    float3 c = decode(air.sky.xyz);
    return mix(c, float3(dot(c, float3(0.3f, 0.6f, 0.1f))), 0.45f) * 3.14159f;
}

inline __attribute__((always_inline)) float3 ray(S2_Lens lens, float2 uv) {
    float2 s = (uv * 2.0f - 1.0f - lens.wide.zw) * lens.wide.xy;
    return normalize(lens.x.xyz * s.x + lens.y.xyz * s.y - lens.z.xyz);
}

inline __attribute__((always_inline)) float2 rows(S2_Lens lens, float2 uv) {
    return select(uv, float2(uv.x, 1.0f - uv.y), lens.rows.x > 0.5f);
}

inline __attribute__((always_inline)) float depth_height(S2_Lens lens, texture2d<float> depth, int2 at) {
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    int2 i = clamp(at, int2(0), z - 1);
    float3 d = ray(lens, rows(lens, (float2(float2(i)) + 0.5f) / float2(float2(z))));
    float back = 1.0f - depth.read(uint2(i)).x;
    if (back <= 1e-7f) {
        return 60000.0f;
    }
    float t = far(lens, back, along(lens, d));
    float c = dot(d, lens.up.xyz) * t;
    return lens.up.w + c + (t * t - c * c) / (2.0f * lens.a.w);
}

inline __attribute__((always_inline)) float4 sheet_at(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float2 uv) {
    float4 s = sheet.sample(sheet_sampler, uv, level(0.0f));
    {
        return float4(s.xyz, depth_height(lens, depth, int2(int2(uv * float2(float2(int2(int(depth.get_width()), int(depth.get_height()))))))));
    }
}

inline __attribute__((always_inline)) bool tells(S2_Lens lens, texture2d<float> depth, float2 uv, float h, float3 d, float dist) {
    if (h > 50000.0f) {
        return false;
    }
    if ((h < (-90.0f)) || (dist > 200000.0f)) {
        return true;
    }
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    float steep = max(-dot(d, normalize(lens.up.xyz * (lens.up.w + lens.a.w) + d * dist)), 0.002f);
    float t = far(lens, back_at(depth, int2(int2(uv * float2(float2(z)))), z - 1), along(lens, d));
    if ((h > 0.0f) && (t < dist * select(0.85f, 0.985f, h > 4.0f))) {
        return false;
    }
    return t < dist * 1.05f + max(-h, 0.0f) * 1.3f / steep;
}

inline __attribute__((always_inline)) float4 corners(texture2d<float> depth, texture2d<float> sheet, float2 uv) {
    int2 z = int2(int(sheet.get_width()), int(sheet.get_height()));
    {
        z = int2(int(depth.get_width()), int(depth.get_height()));
    }
    float2 at = uv * float2(float2(z)) - 0.5f;
    return float4(floor(at), at - floor(at));
}

inline __attribute__((always_inline)) float corner_height(S2_Lens lens, texture2d<float> depth, int2 i) {
    {
        return depth_height(lens, depth, i);
    }
}

inline __attribute__((always_inline)) float shore_mix(float4 h, float2 q) {
    float4 w = float4((1.0f - q.x) * (1.0f - q.y), q.x * (1.0f - q.y), (1.0f - q.x) * q.y, q.x * q.y) * (1.0f - step(float4(50000.0f), h));
    float n = w.x + w.y + w.z + w.w;
    if (n < 0.001f) {
        return -61.0f;
    }
    return dot(clamp(h, float4(-60.0f), float4(60.0f)), w) / n;
}

inline __attribute__((always_inline)) float shore_at(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, float2 uv) {
    float4 at = corners(depth, sheet, uv);
    int2 i = int2(int2(at.xy));
    float4 h = float4(corner_height(lens, depth, i), corner_height(lens, depth, i + int2(1, 0)), corner_height(lens, depth, i + int2(0, 1)), corner_height(lens, depth, i + int2(1, 1)));
    return shore_mix(h, at.zw);
}

inline __attribute__((always_inline)) S2_Far sheet_far(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float2 uv, float3 d, float dist) {
    {
        float4 s = sheet_at(lens, depth, sheet, sheet_sampler, uv);
        if (tells(lens, depth, uv, s.w, d, dist)) {
            return S2_Far{s, shore_at(lens, depth, sheet, uv)};
        }
        return S2_Far{float4(0.0f, 0.0f, 0.0f, 60000.0f), -61.0f};
    }
}

inline __attribute__((always_inline)) bool land_before(S2_Lens lens, texture2d<float> depth, float2 uv, float3 d, float dist) {
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    return far(lens, back_at(depth, int2(int2(uv * float2(float2(z)))), z - 1), along(lens, d)) < dist * 0.85f;
}

inline __attribute__((always_inline)) float2 seen_at(S2_Lens lens, float3 p) {
    return (float2(dot(p, lens.x.xyz), dot(p, lens.y.xyz)) / max(-dot(p, lens.z.xyz), 0.001f) / lens.wide.xy + lens.wide.zw) * 0.5f + 0.5f;
}

inline __attribute__((always_inline)) float3 bed_under(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float3 p, float3 up, float height_var, float2 uv) {
    float2 r = uv;
    float inside = float(0.0f);
    float3 b = p;
    float h = select(min(height_var, -0.5f), -60.0f, height_var > 50000.0f);
    for (int pass = 0, pass_end4 = 3; pass < pass_end4; pass++) {
        b = p + up * h;
        float2 u = seen_at(lens, b);
        float2 e = min(u, 1.0f - u);
        inside = smoothstep(0.002f, 0.05f, min(e.x, e.y));
        if (inside <= 0.0f) {
            return float3(uv, 0.0f);
        }
        r = clamp(rows(lens, u), float2(0.002f), float2(0.998f));
        float a = sheet_at(lens, depth, sheet, sheet_sampler, r).w;
        if (a > (-0.02f)) {
            return float3(uv, 0.0f);
        }
        h = max(a, -9000.0f);
    }
    return float3(r, inside * smoothstep(0.35f, 0.15f, abs(ground_far(lens, depth, r, normalize(b)) / length(b) - 1.0f)));
}

inline __attribute__((always_inline)) S4_Shore shore(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, S4_Place place_var) {
    float4 s = float4(0.0f);
    float h = float(-60.0f);
    float3 below = float3(place_var.uv, 0.0f);
    if (lens.more.x > 0.0f) {
        if (place_var.dist > 80.0f) {
            S2_Far far_var = sheet_far(lens, depth, sheet, sheet_sampler, place_var.uv, -place_var.eye, place_var.dist);
            s = far_var.sheet;
            h = far_var.shore;
            float own = shore_at(lens, depth, sheet, place_var.uv);
            if (((own > 0.0f) && (int2(int(depth.get_width()), int(depth.get_height())).x >= int(lens.size_.x * 0.9f))) && land_before(lens, depth, place_var.uv, -place_var.eye, place_var.dist)) {
                s.w = own;
                h = own;
            }
        } else {
            s = sheet_at(lens, depth, sheet, sheet_sampler, place_var.uv);
            h = shore_at(lens, depth, sheet, place_var.uv);
        }
        if (place_var.dist > 200.0f) {
            below = bed_under(lens, depth, sheet, sheet_sampler, place_var.still, place_var.up, s.w, place_var.uv);
            below.z *= smoothstep(200.0f, 500.0f, place_var.dist);
            if (below.z > 0.0f) {
                float4 there = sheet_at(lens, depth, sheet, sheet_sampler, below.xy);
                if (s.w > 50000.0f) {
                    s = there;
                } else {
                    s = mix(s, there, below.z);
                }
            }
        }
    }
    bool none = s.w > 50000.0f;
)"
R"(    if (none) {
        s = float4(0.0f, 0.0f, 0.0f, -4000.0f);
    }
    return S4_Shore{s, h, below, none};
}

inline __attribute__((always_inline)) float shore_far(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float2 uv, float3 d, float dist) {
    float2 z = float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
    float2 at = uv * z - 0.5f;
    float2 f = floor(at);
    float4 h = float4(60000.0f);
    for (int i = 0, i_end5 = 4; i < i_end5; i++) {
        float2 c = (clamp(f + float2(float(i & 1), float(i >> 1)), float2(0.0f), z - 1.0f) + 0.5f) / z;
        float a = sheet_at(lens, depth, sheet, sheet_sampler, c).w;
        if (tells(lens, depth, c, a, d, dist)) {
            h[i] = a;
        }
    }
    return shore_mix(h, at - f);
}

inline __attribute__((always_inline)) float3 daylight(float3 sun, float3 sky, float mu) {
    return sun * max(mu, 0.0f) * 0.95f + sky;
}

inline __attribute__((always_inline)) float3 sun_under(S2_Lens lens, float3 up) {
    float mu = dot(up, lens.sun.xyz);
    float3 s = (lens.sun.xyz - up * mu) * 0.75f;
    return normalize(s + up * sqrt(max(1.0f - dot(s, s), 0.05f)));
}

inline __attribute__((always_inline)) float3 glow(S2_Lens lens, float3 d, float t, float depth, float3 up, float3 day) {
    float3 light = day * exp((-lens.down.xyz) * depth);
    float3 e = max(lens.lost.xyz - lens.down.xyz * dot(d, up), lens.lost.xyz * 0.12f);
    float3 b = lens.lost.xyz * lens.tint.xyz * exp(1.25f * dot(d, up) / (1.0f + max(dot(d, up), 0.0f)));
    float g = float(0.86f);
    float k = 1.0f + g * g - 2.0f * g * dot(d, sun_under(lens, up));
    float beam = 0.78f * exp((-depth) * 0.018f) * smoothstep(0.02f, 0.3f, dot(up, lens.sun.xyz));
    return light * b * (1.0f + beam * (1.0f - g * g) / (k * sqrt(k)) * 0.24f) * (1.0f - exp((-e) * t)) / e * 0.0796f;
}

inline __attribute__((always_inline)) float3 sky_at(S2_Lens lens, texture2d<float> sky, sampler sky_sampler, float3 r, float3 up, float lod) {
    float z = dot(r, up);
    float3 h = r - up * z;
    float3 s = lens.sun.xyz - up * dot(lens.sun.xyz, up);
    float a = acos(clamp(dot(h, s) / max(length(h) * length(s), 1e-6f), -1.0f, 1.0f)) / 3.1415927f;
    return sky.sample(sky_sampler, float2(a, sqrt(asin(clamp(z, 0.0004f, 1.0f)) / 1.5707963f)), level(lod)).xyz;
}

inline __attribute__((always_inline)) float3 from_below(S2_Lens lens, S4_Light light, texture2d<float> sky, sampler sky_sampler, S4_Place place_var, float3 m, float rough) {
    float3 d = -place_var.eye;
    float3 up = place_var.up;
    float3 day = daylight(light.sun, light.sky, place_var.mu);
    float3 back = reflect(d, m);
    back = back - up * max(dot(back, up) + 0.02f, 0.0f);
    float3 deep = glow(lens, normalize(back), 1000.0f, 0.0f, up, day) * 1.15f;
    float3 side = d - up * dot(d, up);
    side = side / max(length(side), 0.0001f);
    float3 sum = float3(0.0f);
    for (int i = 0, i_end6 = 5; i < i_end6; i++) {
        float3 n = normalize(m + side * (float(i) - 2.0f) * rough * 0.8f);
        float3 r = refract(d, -n, 1.333f);
        float3 l = deep;
        if (dot(r, r) > 0.5f) {
            float ci = max(dot(d, n), 0.0f);
            float ct = dot(r, n);
            float a = (1.333f * ci - ct) / (1.333f * ci + ct);
            float b = (1.333f * ct - ci) / (1.333f * ct + ci);
            float cs = max(dot(r, lens.sun.xyz), 0.0f);
            float3 above = sky_at(lens, sky, sky_sampler, r, up, 1.0f) + light.sun * 0.3183f * (powr(cs, 900.0f) * 60.0f + powr(cs, 60.0f) * 2.6f + powr(cs, 8.0f) * 0.3f);
            l = mix(above * 1.07f, deep, clamp(0.5f * (a * a + b * b), 0.0f, 1.0f));
        }
        sum = sum + l * 0.2f;
    }
    return sum * exp((-lens.lost.xyz) * place_var.dist) + glow(lens, d, place_var.dist, lens.down.w, up, day);
}

inline __attribute__((always_inline)) S4_Foam foam_at(texture2d<float> picture, sampler picture_sampler, float2 p, float2 dx, float2 dy, float2 shift, float2 shift_dx, float2 shift_dy) {
    return S4_Foam{picture.sample(picture_sampler, p / 3.0f + shift, gradient2d(dx / 3.0f + shift_dx, dy / 3.0f + shift_dy)).x, picture.sample(picture_sampler, p.yx / 12.0f + 0.3f, gradient2d(dx.yx / 12.0f, dy.yx / 12.0f)).x, picture.sample(picture_sampler, p / 0.75f, gradient2d(dx / 0.75f, dy / 0.75f)).y};
}

inline __attribute__((always_inline)) float2 covered(S4_Foam f, float much, float pixel) {
    float near = smoothstep(0.02f, 0.004f, pixel);
    float w = mix(f.wide * 0.62f + f.middle * 0.38f, f.wide * 0.5f + f.middle * 0.3f + f.fine * 0.28f, near);
    float c = smoothstep(0.95f - much, 1.25f - much * 0.85f, w + 0.1f) * smoothstep(0.0f, 0.12f, much);
    return float2(mix(c, much * much * 0.8f * (0.45f + f.middle), smoothstep(0.6f, 3.0f, pixel)), mix(0.85f, 0.58f + 0.45f * w * w + 0.2f * f.middle * f.fine + 0.12f * f.wide, smoothstep(0.15f, 0.03f, pixel)));
}

inline __attribute__((always_inline)) float3 bed_light(float3 rgb, float3 light, bool toned) {
    {
        return rgb;
    }
}

inline __attribute__((always_inline)) float4 finished(S4_Seen seen, float3 water, float3 beach_var) {
    float4 run = float4(beach_var * seen.beach.w, seen.beach.w) * seen.fade;
    return mix(float4(water * seen.light.w, seen.light.w), run, seen.share);
}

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

inline __attribute__((always_inline)) float3 kept(Air air, float3 light) {
    return encode(tone(light, air.sky.w > 0.5f));
}

inline __attribute__((always_inline)) float3 through(Air air, float3 light, float metres) {
    float k = exp((-metres) * air.fog.w);
    return light * k + decode(air.fog.xyz) * (1.0f - k);
}

inline __attribute__((always_inline)) float reach_buf0_res(constant float4* waves, float slope, float surf_var) {
    return surf_var * waves[2].x * clamp(4.5f * slope, 0.08f, 0.42f) * smoothstep(0.6f, 0.3f, slope);
}

inline __attribute__((always_inline)) float2 place_buf1(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

inline __attribute__((always_inline)) float2 sheet_uv_buf2(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float caustic_buf3(constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float dw, float foot) {
    float bend = 0.25f * min(dw, 40.0f) * waves[2].x;
    float wide = max(foot, dw * 0.03f);
    float2 lod = float2(log2(max(wide * waves[5].z, 1.0f)), log2(max(wide * waves[6].z, 1.0f)));
    float2 c = q;
    for (int pass = 0, pass_end7 = 3; pass < pass_end7; pass++) {
        c = q + bend * (slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, 2), uint(2), level(lod.x)).xy + slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, 3), uint(3), level(lod.y)).xy);
    }
    float2 east = float2(1.0f, 0.0f);
    float2 north = float2(0.0f, 1.0f);
    for (int band = 2, band_end8 = 4; band < band_end8; band++) {
        float l = select(lod.y, lod.x, band == 2);
        float e = select(9.31f, 58.7f, band == 2) / 170.0f * exp2(l);
        float2 at = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, band), uint(band), level(l)).xy;
        float2 b = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c + float2(e, 0.0f), band), uint(band), level(l)).xy;
        float2 d = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c + float2(0.0f, e), band), uint(band), level(l)).xy;
        east = east - (b - at) * (bend / e);
        north = north - (d - at) * (bend / e);
    }
    return 0.42f + 0.62f * min(1.0f / (max(foot * 2.0f, 0.0f) + abs(east.x * north.y - east.y * north.x) + 0.13f), 4.0f);
}

inline __attribute__((always_inline)) float4 beach_buf4(S2_Lens lens, constant float4* waves, S4_Light light, texture2d<float> sky, sampler sky_sampler, S4_Foam bubbles, float2 slope, float4 film, float pixel, float3 eye, float3 up, float mu) {
    float shines = smoothstep(-0.02f, 0.02f, mu);
    float3 n = normalize(up - waves[0].xyz * slope.x - waves[1].xyz * slope.y);
    float3 ambient = light.sky + light.lamp;
    float nv = clamp(dot(n, eye), 0.004f, 1.0f);
    float mirror = (0.02f + 0.98f * powr(1.0f - nv, 5.0f)) * film.w;
    float3 r = reflect(-eye, n);
    r = normalize(r + up * max(0.0f, 0.01f - dot(r, up)) * 1.4f);
    float3 half_ = normalize(eye + lens.sun.xyz);
    float ch = max(dot(n, half_), 0.001f);
    float c2 = ch * ch;
    float a2 = mix(0.03f, 0.006f, film.w);
    float spread = exp((-(1.0f - c2)) / (c2 * a2)) / (3.14159f * a2 * c2 * c2);
    float glint = min(spread * (0.02f + 0.98f * powr(1.0f - max(dot(eye, half_), 0.0f), 5.0f)) / (4.0f * max(nv, 0.1f) * max(mu, 0.1f)) * max(dot(n, lens.sun.xyz), 0.0f), 6.0f);
    float3 shine = sky_at(lens, sky, sky_sampler, r, up, 1.5f) * mirror + light.sun * glint * shines * film.w;
    float much = min(film.y, 1.0f);
    float c = float(0.0f);
    float thick = float(0.8f);
    if (much > 0.004f) {
        float2 foam = covered(bubbles, much, pixel);
        c = foam.x * 0.94f;
        thick = foam.y;
    }
    float3 white = float3(0.62f, 0.64f, 0.65f) * thick * (light.sun * max(mu * 0.72f + 0.28f, 0.0f) * shines + ambient) / 3.14159f;
    float3 silt = float3(0.2f, 0.2f, 0.16f) * (light.sun * max(mu, 0.0f) + ambient) / 3.14159f;
    float mud = 1.0f - exp((-film.x) * 6.0f);
    float dark = 1.0f - 0.42f * film.z;
    float a = 1.0f - dark * (1.0f - mud) * (1.0f - min(mirror, 1.0f)) * (1.0f - c);
    if (a <= 0.002f) {
        return float4(0.0f);
    }
    return float4(((silt * mud * (1.0f - mirror) + shine) * (1.0f - c) + white * c) / a, a);
}

inline __attribute__((always_inline)) float4 level_at_buf5(constant float4* levels, texture2d<float> bed, float2 q, int l) {
    float2 u = q / (2.0f * exp2(float(2 * l))) + levels[l].xy;
    float2 f = floor(u);
    int2 i = int2(int2(f)) + int2(int2(levels[l].zw)) + 128;
    float2 w = u - f;
    float4 near = mix(cell(bed, i.x, i.y, l), cell(bed, i.x + 1, i.y, l), w.x);
    float4 far_var = mix(cell(bed, i.x, i.y + 1, l), cell(bed, i.x + 1, i.y + 1, l), w.x);
    return mix(near, far_var, w.y);
}

inline __attribute__((always_inline)) float4 both_buf6(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    int l = int(floor(level_));
    float t = smoothstep(0.65f, 1.0f, level_ - float(l));
    float4 h = level_at_buf5(levels, bed, q, l);
    if ((t > 0.0f) && (l < 5)) {
        return mix(h, level_at_buf5(levels, bed, q, l + 1), t);
    }
    return h;
}

inline __attribute__((always_inline)) float2 open_buf7(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise) {
    float4 o = both_buf6(levels, bed, q, level_);
    return float2(o.y, smoothstep(0.35f, 0.8f, o.y) * smoothstep(-0.7f, 0.5f, (-dot(rise, o.zw)) / (length(rise) + 0.004f)));
}

inline __attribute__((always_inline)) float2 beach_open_buf8(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise, float h) {
    float b = max(length(rise), 0.03f);
    float far_var = clamp(h, 0.0f, 2.0f) / b + 6.0f;
    float2 a = (-rise) / b;
    float2 s = float2(-a.y, a.x);
    float2 o = float2(0.0f);
    for (int i = 0, i_end9 = 5; i < i_end9; i++) {
        float k = float(i) - 2.0f;
        o = o + open_buf7(levels, bed, q + (a * (1.0f - 0.09f * k * k) + s * k * 0.45f) * far_var * (1.0f + 0.2f * abs(k)), level_, rise);
    }
    return o * 0.2f;
}

inline __attribute__((always_inline)) float sea_waves_noise_buf9(constant float4* waves, float2 q, int which, float2 wide, float t, uint seed) {
    return noise(int3(int2(int2(waves[21 + which].xy)), 0), float3(waves[13 + which].xy + q / wide, t), seed);
}

)"
R"(inline __attribute__((always_inline)) S5_Swash swash_buf10(constant float4* waves, float2 q, float z, float2 rise, float surf_var, float pixel) {
    float b = length(rise);
    float mean = reach_buf0_res(waves, b, surf_var);
    if ((mean < 0.004f) || (z > mean * 2.2f)) {
        return S5_Swash{float4(0.0f), float2(0.0f)};
    }
    float n = sea_waves_noise_buf9(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf9(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = waves[0].w / 8.98246f + n * 0.55f;
    float near = smoothstep(2.0f, 0.5f, pixel);
    float set = clamp(0.85f + 0.55f * sea_waves_noise_buf9(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.3f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.35f, 1.45f);
    if (near > 0.0f) {
        phase += 0.05f * near * sea_waves_noise_buf9(waves, q, 6, float2(12.0f), phase * 0.3f, 415u);
        set *= 1.0f + near * (0.2f * sea_waves_noise_buf9(waves, q, 6, float2(12.0f), phase * 0.4f, 416u) + 0.13f * sea_waves_noise_buf9(waves, q, 7, float2(6.0f), phase * 0.6f, 417u));
    }
    float u = fract(phase);
    float x = powr(min(u / 0.93f, 1.0f), 0.65f);
    float way_var = 4.0f * x * (1.0f - x);
    float up = smoothstep(0.0f, 0.05f, u) * (1.0f - smoothstep(0.22f, 0.42f, u));
    float top = mean * set * (way_var * 1.06f - 0.06f);
    float s = (top - z) / max(b, 0.02f);
    float wall = max(pixel * 0.7f, 0.03f);
    float share = smoothstep(-wall, wall, s);
    float film = max(top - z, 0.0f) * mix(0.22f, 0.5f, up);
    float foam = share * (mix(0.42f, 1.05f, up) * exp((-max(s, 0.0f)) / mix(0.22f, 1.1f, up)) + mix(0.16f, 0.62f, up) * (1.0f - 0.45f * u) * exp((-max(s, 0.0f)) / 7.0f));
    float edge = mean * (1.28f + 0.18f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), 0.5f, 418u));
    float wet = smoothstep(edge * 1.12f, edge * 0.9f, z);
    return S5_Swash{float4(film, foam, max(wet, share), max(share, wet * mix(0.8f, 0.3f, up) * exp((-2.5f) * max(z - max(top, 0.0f), 0.0f) / mean))), rise / max(b, 0.001f) * (mean / max(b, 0.05f) * way_var)};
}

inline __attribute__((always_inline)) float height_buf11_res(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    return both_buf6(levels, bed, q, level_).x;
}

inline __attribute__((always_inline)) float3 soft_buf12_res(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    float e = exp2(2.0f * floor(level_));
    float a = height_buf11_res(levels, bed, q + float2(-e, -e), level_);
    float b = height_buf11_res(levels, bed, q + float2(e, -e), level_);
    float c = height_buf11_res(levels, bed, q + float2(-e, e), level_);
    float d = height_buf11_res(levels, bed, q + float2(e, e), level_);
    return float3((a + b + c + d) * 0.25f, (b + d - a - c) / (4.0f * e), (c + d - a - b) / (4.0f * e));
}

inline __attribute__((always_inline)) float4 front_buf13(constant float4* waves, float2 q, float soft_var, float wide) {
    float share = smoothstep(8.0f, 3.0f, soft_var) * smoothstep(-0.35f, 0.05f, soft_var) * waves[2].x;
    if (share <= 0.0f) {
        return float4(0.0f);
    }
    float n = sea_waves_noise_buf9(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf9(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = (waves[0].w + 2.0f * sqrt(max(soft_var, 0.0f) / waves[1].w) / waves[2].z) / 8.98246f + n * 0.55f;
    float u = fract(phase);
    float low = max(soft_var, 0.0f);
    float set = clamp(0.8f + 1.15f * sea_waves_noise_buf9(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.6f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.06f, 1.4f);
    float high = min(0.42f * low + 0.1f, 0.8f) * set * share;
    float face = smoothstep(1.0f - wide, 1.0f, u);
    float back = exp((-u) * 4.6f);
    float breaks = smoothstep(2.3f, 1.0f, low) * smoothstep(0.2f, 0.6f, set);
    float e = clamp((u - 1.0f + wide) / wide, 0.0f, 1.0f);
    float grow = float(0.0f);
    if (soft_var > 0.02f) {
        grow = high * (6.0f * e * (1.0f - e) / wide - 4.6f * back) / (sqrt(waves[1].w * soft_var) * waves[2].z * 8.98246f);
    }
    float wash = smoothstep(0.55f, 0.12f, soft_var) * (0.3f + 0.62f * exp((-u) * 2.6f));
    return float4(high * (face + back - 0.22f), share * max(breaks * min(set * 1.25f, 1.2f) * (max(face * face, exp((-u) * 6.5f)) + 0.05f), wash * 1.1f), share * max(breaks, wash * 8.0f), grow);
}

inline __attribute__((always_inline)) float4 surf_buf14(constant float4* waves, float2 q, float soft_var) {
    return front_buf13(waves, q, soft_var, 0.12f);
}

inline __attribute__((always_inline)) float shoal_buf15(constant float4* waves, int band, float d, float open_var) {
    return (1.0f - exp((-max(d, 0.0f)) / waves[3 + band].w)) * select(open_var, mix(0.4f, 1.0f, open_var), band > 2);
}

inline __attribute__((always_inline)) float gust_buf16(constant float4* waves, float2 q, float pixel) {
    float a = smoothstep(400.0f, 130.0f, pixel);
    float b = smoothstep(90.0f, 30.0f, pixel);
    float g = float(0.0f);
    if (a > 0.0f) {
        g += 0.3f * a * sea_waves_noise_buf9(waves, q, 0, float2(1900.0f, 900.0f), waves[0].w * 0.004f, 401u);
    }
    if (b > 0.0f) {
        g += 0.35f * b * sea_waves_noise_buf9(waves, q, 1, float2(430.0f, 270.0f), waves[0].w * 0.012f, 402u);
    }
    return clamp(1.0f + g, 0.5f, 1.5f);
}

inline __attribute__((always_inline)) S5_Slope sloped_buf17(constant float4* waves, texture2d_array<float> moves, sampler moves_sampler, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float d, float pixel, float open_var) {
    float2 s = float2(0.0f);
    float2 v = float2(waves[2].y);
    float foam = float(0.0f);
    float g = gust_buf16(waves, q, pixel);
    for (int band = 0, band_end10 = 5; band < band_end10; band++) {
        float a = shoal_buf15(waves, band, d, open_var) * select(1.0f, g, band > 2);
        float2 u = sheet_uv_buf2(waves, q, band);
        float mean = smoothstep(24.0f, 64.0f, pixel * waves[3 + band].z);
        float4 t = mix(slopes.sample(slopes_sampler, u, uint(band)), float4(0.0f, 0.0f, slopes.sample(slopes_sampler, float2(0.5f), uint(band), level(16.0f)).zw), mean);
        s = s + t.xy * a;
        v = v + max(t.zw - t.xy * t.xy, float2(0.0f)) * a * a;
        if (band < 3) {
            foam += mix(moves.sample(moves_sampler, u, uint(band)).w, moves.sample(moves_sampler, float2(0.5f), uint(band), level(16.0f)).w, mean) * a * a * g;
        }
    }
    return S5_Slope{s * waves[2].x, v * waves[2].x + 2e-5f, foam};
}

inline __attribute__((always_inline)) S4_Seen surface_buf18(S2_Lens lens, constant float4* waves, constant float4* levels, texture2d_array<float> moves, sampler moves_sampler, texture2d_array<float> slopes, sampler slopes_sampler, texture2d<float> bed, texture2d<float> sky, sampler sky_sampler, texture2d<float> bubbles, sampler bubbles_sampler, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, texture2d<float> marks, sampler marks_sampler, S4_Corner corner_var, S4_Place place_var, S4_Light light, bool toned) {
    float3 eye = place_var.eye;
    float3 up = place_var.up;
    float2 uv = place_var.uv;
    float dist = place_var.dist;
    float mu = place_var.mu;
    float pixel = dist * lens.b.w;
    float2 q = place_buf1(waves, place_var.still);
    bool below = lens.lost.w > 0.5f;
    bool has_sheet = lens.more.x > 0.0f;
    S4_Shore coast = shore(lens, depth, sheet, sheet_sampler, place_var);
    float4 ground = coast.sheet;
    float nu = max(dot(up, eye), 0.002f);
    float far_var = float(0.0f);
    if (has_sheet) {
        float high = smoothstep(0.12f, 0.35f, dot(up, eye)) * smoothstep(80.0f, 300.0f, dist);
        if (coast.none) {
            high = 0.0f;
        }
        far_var = max(max(smoothstep(4000.0f, 8000.0f, dist), 1.0f - lens.more.z), high);
    }
    if (lens.rows.y > 0.5f) {
        far_var = 1.0f;
    }
    float deep = float(4000.0f);
    float soft_var = float(4000.0f);
    float2 rise = float2(0.0f);
    float2 open_var = float2(1.0f);
    float level_ = level_of(q, pixel);
    float smooth = min(max(level_, 0.5f) + 1.0f, 5.0f);
    if (far_var < 1.0f) {
        deep = -height_buf11_res(levels, bed, q, level_);
        if ((deep < 20.0f) && (dist < 4000.0f)) {
            float3 b = soft_buf12_res(levels, bed, q, smooth);
            soft_var = -b.x;
            rise = b.yz;
        }
    }
    if (((lens.rows.y <= 0.5f) && (lens.more.z > 0.0f)) && (dist < 20000.0f)) {
        float2 way_var = float2(0.0f);
        if (dist < 4000.0f) {
            way_var = soft_buf12_res(levels, bed, q, smooth).yz;
        }
        open_var = mix(open_buf7(levels, bed, q, level_, way_var), float2(1.0f), smoothstep(10000.0f, 20000.0f, dist));
    }
    if (!has_sheet) {
        ground = float4(0.32f, 0.27f, 0.19f, -deep);
    }
    if (far_var > 0.0f) {
        deep = mix(deep, -ground.w, far_var);
        float2 z = 3.5f / float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
        float around = float(0.0f);
        for (int i = 0, i_end11 = 4; i < i_end11; i++) {
            float2 to = float2(select(-1.0f, 1.0f, i < 2), select(-1.0f, 1.0f, (i & 1) == 0));
            around += shore_far(lens, depth, sheet, sheet_sampler, uv + z * to, -eye, dist);
        }
        soft_var = mix(soft_var, (-0.25f) * around, far_var);
    }
    float4 mark = float4(0.0f, 0.0f, 0.0f, 1.0f);
    if (lens.more.y > 0.0f) {
        mark = marks.sample(marks_sampler, uv, level(0.0f));
    }
    float still = 1.0f - smoothstep(0.0f, 0.35f, mark.x);
    S5_Slope slope = sloped_buf17(waves, moves, moves_sampler, slopes, slopes_sampler, q, max(deep, 60.0f * smoothstep(20.0f, 200.0f, pixel) + 0.02f), pixel, open_var.x);
    float4 surf_var = surf_buf14(waves, q, soft_var) * open_var.y;
    float2 lean_in = clamp(rise * surf_var.w, float2(-0.7f), float2(0.7f)) * smoothstep(3.0f, 0.6f, pixel) * (1.0f - far_var);
    float2 bent = (slope.seen - lean_in) * still;
    float2 rough = slope.rough * still;
    float fall = max(fwidth(deep), fwidth(soft_var));
    float calm = still * mix(1.0f, smoothstep(1.2f, 0.5f, fall * nu / pixel), far_var);
    float face = 0.12f * 8.98f * sqrt(waves[1].w * max(soft_var, 0.02f)) * max(nu, 0.05f) / pixel;
    float foam = (slope.foam + mix(0.1f * surf_var.z, surf_var.y, smoothstep(0.5f, 2.0f, face)) * smoothstep(6.0f, 1.5f, pixel)) * calm;
    float3 m = normalize(up - waves[0].xyz * bent.x - waves[1].xyz * bent.y);
    float behind = ground_far(lens, depth, uv, -eye);
    float3 ground_at = (-eye) * behind;
    float3 wall = cross(dfdx(ground_at), dfdy(ground_at));
    float gentle = smoothstep(0.72f, 0.88f, abs(dot(wall, up)) / max(length(wall), 1e-12f));
    float2 sand_at = place_buf1(waves, ground_at);
    float2 sand_dx = dfdx(sand_at);
    float2 sand_dy = dfdy(sand_at);
    float2 q_dx = dfdx(q);
    float2 q_dy = dfdy(q);
    float2 bent_dx = dfdx(bent) * 0.03f;
    float2 bent_dy = dfdy(bent) * 0.03f;
    float shore_width = fwidth(coast.height);
    float gap = behind - dist;
    float gap_width = fwidth(gap);
    float swell = dot(place_var.at - place_var.still, up);
    float d1 = max(deep, 0.0f);
    float3 down = refract(-eye, m, 0.75f);
    float steep = max(-dot(down, up), 0.25f);
    float4 bed_there = ground;
    if (((dist < 2600.0f) && has_sheet) && (!below)) {
        float2 u = seen_at(lens, place_var.at + down * min(max(d1 + swell, 0.0f) / steep, 60.0f));
        float2 e = min(u, 1.0f - u);
        float2 there = mix(uv, clamp(rows(lens, u), float2(0.002f), float2(0.998f)), smoothstep(0.002f, 0.05f, min(e.x, e.y)));
        bed_there = sheet_at(lens, depth, sheet, sheet_sampler, there);
        if (bed_there.w > swell) {
            bed_there = ground;
        }
    }
    float bed_depth = max(swell - bed_there.w, 0.0f);
    float bed_way = bed_depth / steep;
    float2 bed_at = place_buf1(waves, place_var.at + down * bed_way);
    float2 bed_step = fwidth(bed_at);
)"
R"(    if (below) {
        return S4_Seen{float4(from_below(lens, light, sky, sky_sampler, place_var, m, sqrt((rough.x + rough.y) * 0.5f) + 0.01f), 1.0f), float4(0.0f), 0.0f, 0.0f, m, 0.0f, 0.0f};
    }
    float share = float(0.0f);
    float fade = float(0.0f);
    float4 film = float4(0.0f);
    float wet = place_var.wet;
    if ((((has_sheet && (lens.more.z > 0.0f)) && (!coast.none)) && (corner_var.beach.x > 0.0f)) && (coast.height > (-0.17f))) {
        float2 g = sand_at;
        float wide = behind * lens.b.w;
        float l = level_of(g, wide);
        float2 slant = soft_buf12_res(levels, bed, g, min(max(l, 0.5f) + 1.0f, 5.0f)).yz;
        float h = mix(coast.height, height_buf11_res(levels, bed, g, l), 0.8f);
        S5_Swash swash_var = swash_buf10(waves, g, h, slant, beach_open_buf8(levels, bed, g, l, slant, h).y, wide);
        share = smoothstep(-0.17f, 0.03f, coast.height) * smoothstep(0.0f, 0.3f, corner_var.beach.x);
        float edge = max(length(slant) * wide * 2.0f, 0.004f);
        wet *= 1.0f - share * smoothstep(-edge, edge, coast.height - corner_var.beach.y);
        share *= corner_var.beach.z;
        if (share > 0.0f) {
            S4_Foam picture = foam_at(bubbles, bubbles_sampler, g - swash_var.slip + waves[19].xy * 12.0f, sand_dx, sand_dy, float2(0.0f), float2(0.0f), float2(0.0f));
            film = beach_buf4(lens, waves, light, sky, sky_sampler, picture, slant + bent * 0.12f * min(swash_var.film.x * 12.0f, 1.0f), swash_var.film, wide, eye, up, mu);
        }
        fade = smoothstep(8.5f, 5.0f, place_var.mesh_ * place_var.mesh_ * lens.b.w / max(lens.up.w, 0.3f)) * gentle;
    }
    if (share >= 1.0f) {
        return S4_Seen{float4(0.0f), film, 1.0f, fade, m, 0.0f, dist};
    }
    float cover = float(1.0f);
    if (has_sheet) {
        float w = clamp(shore_width * 0.6f, 0.02f, 30.0f);
        float edge = coast.height;
        if (dist > 30000.0f) {
            float2 z = 1.2f / float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
            for (int i = 0, i_end12 = 4; i < i_end12; i++) {
                float e = shore_at(lens, depth, sheet, uv + z * float2(select(-1.0f, 1.0f, i < 2), select(-1.0f, 1.0f, (i & 1) == 0)));
                if (e > (-60.5f)) {
                    edge = min(edge, e);
                }
            }
            w = clamp(w, 0.02f, 8.0f);
        }
        cover = mix(1.0f, smoothstep(w, -w, edge), smoothstep(500.0f, 2600.0f, dist));
        if (((dist < 500.0f) && (!coast.none)) && (int2(int(depth.get_width()), int(depth.get_height())).x >= int(lens.size_.x * 0.9f))) {
            float g = min(gap_width, pixel / max(dot(up, eye), 0.002f));
            cover *= mix(smoothstep(0.0f, max(g, 0.0001f), gap), 1.0f, smoothstep(300.0f, 500.0f, dist));
        }
        cover *= wet;
        if (cover <= 0.0f) {
            return S4_Seen{float4(0.0f), film, share, fade, m, 0.0f, dist};
        }
    }
    float spread = rough.x + rough.y + 1e-5f;
    float sg = sqrt(spread * 0.5f);
    float3 sun = light.sun;
    float3 ambient = light.sky + light.lamp;
    float shines = smoothstep(-0.02f, 0.02f, mu);
    float mv = dot(m, eye);
    float3 level_eye = eye - up * dot(eye, up);
    level_eye = level_eye / max(length(level_eye), 0.0001f);
    float3 w = normalize(m + level_eye * (spread * 0.5f / (max(mv, 0.0f) + sg * 0.8f + 0.0001f) + max(0.01f - mv, 0.0f) * 1.1f));
    float nv = clamp(dot(w, eye), 0.004f, 1.0f);
    float mirror = 0.02f + 0.98f * powr(1.0f - nv, 5.0f * exp((-2.69f) * sg)) / (1.0f + 22.7f * powr(sg, 1.5f));
    float3 r = reflect(-eye, w);
    r = normalize(r + up * max(0.0f, 0.01f - dot(r, up)) * 1.4f);
    float3 mirrored = sky_at(lens, sky, sky_sampler, r, up, clamp(log2(1.0f + sg * 28.0f), 0.0f, 4.0f));
    float a2 = spread + 3e-5f;
    float3 half_ = normalize(eye + lens.sun.xyz);
    float ch = max(dot(m, half_), 0.001f);
    float c2 = ch * ch;
    float lobe = exp((-(1.0f - c2)) / (c2 * a2)) / (3.14159f * a2 * c2 * c2);
    float ns = dot(m, lens.sun.xyz);
    float part = 0.02f + 0.98f * powr(1.0f - max(dot(eye, half_), 0.0f), 5.0f);
    float3 glitter = sun * min(part * lobe * step(0.0f, ns + sg * 2.0f) / (4.0f * max(nu, sg * 0.75f) * max(mu, sg * 0.75f) + 0.004f) * max(max(ns, 0.0f), sg * 0.35f), 24.0f) * shines;
    float3 day = sun * max(mu, 0.0f) * 0.95f + ambient;
    float3 k = float3(0.34f, 0.055f, 0.022f);
    float3 deep_colour = float3(0.0028f, 0.0125f, 0.0245f) * mix(float3(1.0f), float3(1.5f, 1.6f, 0.95f), smoothstep(120.0f, 8.0f, deep));
    float clear = float(1.0f);
    float crest = clamp((swell + 0.25f) * 1.1f, 0.0f, 1.6f) * waves[2].x;
    float3 thin = float3(0.004f, 0.034f, 0.026f) * crest * (powr(max(dot(-eye, normalize(lens.sun.xyz - up * mu + 0.0001f)), 0.0f), 3.0f) * 1.1f + 0.12f) * (1.0f - 0.6f * nv) * clear;
    float3 body = (deep_colour + float3(0.02f, 0.075f, 0.07f) * clamp(foam, 0.0f, 1.0f) * 0.45f) / 3.14159f * day + thin * (sun + ambient) / 3.14159f;
    float3 water = body;
    float skin = float(1.0f);
    if (((((lens.more.y > 0.0f) && (dist < 6000.0f)) && (ground.w > (-3000.0f))) && (ground.w < 4.0f)) && (mark.w < 0.5f)) {
        float3 to = refract(-eye, normalize(mix(m, up, mix(0.6f, 1.0f, smoothstep(20.0f, 400.0f, dist)))), 0.75f);
        float t = float(0.12f);
        float was = float(0.0f);
        float hit = float(-1.0f);
        float edge = float(1.0f);
        float4 s = float4(0.0f);
        int i = 0;
        while (i < 20) {
            float3 b = place_var.at + to * t;
            float2 u1 = seen_at(lens, b);
            if ((((u1.x < 0.0f) || (u1.y < 0.0f)) || (u1.x > 1.0f)) || (u1.y > 1.0f)) {
                break;
            }
            float2 u2 = rows(lens, u1);
            bool within = (marks.sample(marks_sampler, u2, level(0.0f)).w < 0.5f) && (length(b) > ground_far(lens, depth, u2, normalize(b)));
            if (within) {
                s = sheet_at(lens, depth, sheet, sheet_sampler, u2);
                hit = t;
                edge = min(min(u1.x, 1.0f - u1.x), min(u1.y, 1.0f - u1.y));
            }
            if ((i > 13) || (within && (i < 13))) {
                i = max(i, 13);
                if (within) {
                    t = (was + t) * 0.5f;
                } else {
                    was = t;
                    if (hit > 0.0f) {
                        t = (t + hit) * 0.5f;
                    }
                }
                if (hit < 0.0f) {
                    break;
                }
            } else {
                was = t;
                t *= 1.65f;
                if (t > 70.0f) {
                    break;
                }
            }
            i += 1;
        }
        float back = clamp(ground_far(lens, depth, uv, normalize(place_var.at)) - dist, 0.05f, 70.0f);
        float sure = float(0.0f);
        if (hit > 0.0f) {
            sure = smoothstep(0.0f, 0.08f, edge);
        }
        s = mix(ground, s, sure);
        hit = mix(back, hit, sure);
        float dv = max(swell - max(s.w, -80.0f), 0.0f);
        water = bed_light(s.xyz, day, toned) * 0.8f * exp((-(k + float3(0.0f, 0.006f, 0.016f))) * (dv * 1.1f + hit) - 0.02f * hit) * smoothstep(60.0f, 8.0f, hit) + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * max(dv, hit * 0.5f)));
    } else if ((deep < 90.0f) || (ground.w > (-90.0f))) {
        float3 lit = float3(0.32f, 0.27f, 0.19f) / 3.14159f * day;
        if (ground.w >= (-3000.0f)) {
            lit = bed_light(ground.xyz, day, toned);
        }
        water = lit * exp((-k) * 2.1f * d1) + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * d1));
        float near = smoothstep(2600.0f, 1200.0f, dist) * lens.more.x;
        if (near > 0.0f) {
            float dv = bed_depth;
            if (bed_there.w < (-3000.0f)) {
                near = 0.0f;
            }
            float dm = max(d1 + swell, 0.0f);
            near *= smoothstep(3.0f, 1.6f, dv / (dm + 0.4f)) * max(smoothstep(0.02f, 0.2f, dv / (dm + 0.05f)), smoothstep(0.6f, 0.2f, dm));
            float foot = clamp(max(bed_step.x, bed_step.y) * 0.7f, (dist + bed_way) * lens.b.w * 0.5f / max(nu, 0.08f), 1.0f);
            float net = float(1.0f);
            if ((dv > 0.02f) && (foot < 0.35f)) {
                float gathered = caustic_buf3(waves, slopes, slopes_sampler, bed_at + place_buf1(waves, lens.sun.xyz) * dv * 0.75f, dv, foot);
                net = mix(1.0f, gathered, smoothstep(0.35f, 0.06f, foot) * smoothstep(0.0f, 0.25f, dv) * exp((-dv) * 0.06f) * smoothstep(0.02f, 0.2f, mu));
            }
            skin = mix(1.0f, smoothstep(0.0f, 0.03f + pixel * 0.5f, dv), near);
            foam += smoothstep(0.1f, 0.015f, dv) * surf_var.z * 0.55f * near * (1.0f - smoothstep(0.45f, 0.25f, deep) * smoothstep(0.01f, 0.05f, reach_buf0_res(waves, length(rise), open_var.y)));
            float3 bed_seen = bed_light(bed_there.xyz, day, toned) * net * mix(1.0f, 0.62f, smoothstep(0.0f, 0.05f, dv)) * exp((-k) * dv * 1.1f - (k + 0.02f) * bed_way);
            water = mix(water, bed_seen + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * dv)), near);
        }
    }
    float3 l = water * (1.0f - mirror) + (mirrored * mirror + glitter) * mix(0.35f, 1.0f, skin);
    float much = min(max(foam, 0.0f), mix(0.86f, 1.0f, smoothstep(0.01f, 0.2f, pixel)));
    if (much > 0.004f) {
        float2 c = covered(foam_at(bubbles, bubbles_sampler, q + waves[19].xy * 12.0f, q_dx, q_dy, bent * 0.03f, bent_dx, bent_dy), much, pixel);
        float3 n = normalize(mix(up, m, 1.3f));
        l = mix(l, float3(0.62f, 0.64f, 0.65f) * c.y * (sun * max(dot(n, lens.sun.xyz) * 0.72f + 0.28f, 0.0f) * shines + ambient) / 3.14159f, c.x * 0.94f);
    }
    l = mix(l, float3(0.62f, 0.68f, 0.72f) * day / 3.14159f, mark.x * smoothstep(0.5f, 4.0f, pixel));
    float radius = lens.a.w;
    float sag = float(0.0f);
    if (radius < 500000000.0f) {
        sag = (radius - length(lens.up.xyz * (lens.up.w + radius) + place_var.still)) / max(dot(up, eye), 0.12f) * smoothstep(20000.0f, 100000.0f, dist);
    }
    return S4_Seen{float4(l, cover), film, share, fade, m, clamp(1.0f / spread, 12.0f, 400.0f), max(dist - sag, dist * 0.5f)};
}

fragment float4 fs_main(S4_Corner corner_var [[stage_in]], constant S2_Lens& lens [[buffer(1)]], constant float4* waves [[buffer(2)]], constant Air& air [[buffer(3)]], constant float4* levels [[buffer(4)]], texture2d_array<float> moves [[texture(0)]], sampler moves_sampler [[sampler(0)]], texture2d_array<float> slopes [[texture(1)]], sampler slopes_sampler [[sampler(1)]], texture2d<float> bed [[texture(2)]], texture2d<float> sky [[texture(3)]], sampler sky_sampler [[sampler(3)]], texture2d<float> bubbles [[texture(4)]], sampler bubbles_sampler [[sampler(4)]], texture2d<float> depth [[texture(5)]], texture2d<float> sheet [[texture(6)]], sampler sheet_sampler [[sampler(6)]], texture2d<float> marks [[texture(7)]], sampler marks_sampler [[sampler(7)]]) {
    S4_Place place_var = under(lens, corner_var, depth);
    S4_Light light = S4_Light{sun_light(air), sky_light(air), float3(0.0f)};
    S4_Seen seen = surface_buf18(lens, waves, levels, moves, moves_sampler, slopes, slopes_sampler, bed, sky, sky_sampler, bubbles, bubbles_sampler, depth, sheet, sheet_sampler, marks, marks_sampler, corner_var, place_var, light, air.sky.w > 0.5f);
    float4 shown = finished(seen, kept(air, through(air, seen.light.xyz, seen.air)), kept(air, through(air, seen.beach.xyz, place_var.dist)));
    if ((seen.light.w <= 0.0f) && (shown.w <= 0.002f)) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    return shown;
}

inline __attribute__((always_inline)) float2 place_buf0(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

inline __attribute__((always_inline)) float2 sheet_uv_buf1(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

)"
R"(inline __attribute__((always_inline)) float caustic_buf2(constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float dw, float foot) {
    float bend = 0.25f * min(dw, 40.0f) * waves[2].x;
    float wide = max(foot, dw * 0.03f);
    float2 lod = float2(log2(max(wide * waves[5].z, 1.0f)), log2(max(wide * waves[6].z, 1.0f)));
    float2 c = q;
    for (int pass = 0, pass_end13 = 3; pass < pass_end13; pass++) {
        c = q + bend * (slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, 2), uint(2), level(lod.x)).xy + slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, 3), uint(3), level(lod.y)).xy);
    }
    float2 east = float2(1.0f, 0.0f);
    float2 north = float2(0.0f, 1.0f);
    for (int band = 2, band_end14 = 4; band < band_end14; band++) {
        float l = select(lod.y, lod.x, band == 2);
        float e = select(9.31f, 58.7f, band == 2) / 170.0f * exp2(l);
        float2 at = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, band), uint(band), level(l)).xy;
        float2 b = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c + float2(e, 0.0f), band), uint(band), level(l)).xy;
        float2 d = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c + float2(0.0f, e), band), uint(band), level(l)).xy;
        east = east - (b - at) * (bend / e);
        north = north - (d - at) * (bend / e);
    }
    return 0.42f + 0.62f * min(1.0f / (max(foot * 2.0f, 0.0f) + abs(east.x * north.y - east.y * north.x) + 0.13f), 4.0f);
}

inline __attribute__((always_inline)) float3 left_buf3(S2_Lens lens, constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, texture2d<float> depth, float2 uv) {
    float3 d = ray(lens, uv);
    float t = min(ground_far(lens, depth, rows(lens, uv), d), 10000.0f);
    float3 p = d * t;
    float3 up = lens.up.xyz;
    float z = max(lens.down.w - dot(p, up), 0.0f);
    float foot = t * lens.b.w;
    float3 s = sun_under(lens, up);
    float3 n = cross(dfdx(p), dfdy(p));
    n = n * (select(1.0f, -1.0f, dot(n, d) > 0.0f) / max(length(n), 1e-9f));
    float net = float(1.0f);
    if (((z > 0.05f) && (z < 60.0f)) && (t < 200.0f)) {
        float gathered = caustic_buf2(waves, slopes, slopes_sampler, place_buf0(waves, p + s * (z / max(dot(s, up), 0.35f))), z, foot);
        net = mix(1.0f, gathered, smoothstep(0.0f, 0.4f, z) * exp((-z) * (0.03f + 0.15f * lens.lost.y)) * smoothstep(0.6f, 0.15f, foot) * smoothstep(0.02f, 0.2f, lens.sun.w) * smoothstep(-0.2f, 0.3f, dot(n, up)) * smoothstep(0.0f, 0.25f, dot(n, s)));
    }
    return exp((-lens.lost.xyz) * t - lens.down.xyz * z) * net;
}

inline __attribute__((always_inline)) float3 sky_way(float2 uv) {
    float turn = uv.x * 3.1415927f;
    float high = uv.y * uv.y * 1.5707963f;
    return float3(cos(high) * cos(turn), sin(high), cos(high) * sin(turn));
}

inline __attribute__((always_inline)) float3 sky_star(float mu) {
    return float3(sqrt(max(0.0f, 1.0f - mu * mu)), mu, 0.0f);
}
#else
struct S2_Lens {
    float4x4 clip;
    float4 wide;
    float4 x;
    float4 y;
    float4 z;
    float4 depth;
    float4 up;
    float4 a;
    float4 b;
    float4 sun;
    float4 grid;
    float4 size_;
    float4 down;
    float4 lost;
    float4 more;
    float4 rows;
    float4 tint;
};

struct S4_Corner {
    float4 position [[position]];
    float3 still [[user(locn0)]];
    float3 moved [[user(locn1)]];
    float3 beach [[user(locn2)]];
};

struct S4_Place {
    float3 at;
    float3 still;
    float3 eye;
    float3 up;
    float2 uv;
    float mesh_;
    float wet;
    float dist;
    float mu;
};

struct Air {
    float4 sun;
    float4 sky;
    float4 fog;
    float4 zenith;
    float4 glow;
};

struct S2_Far {
    float4 sheet;
    float shore;
};

struct S4_Shore {
    float4 sheet;
    float height;
    float3 under;
    bool none;
};

struct S5_Slope {
    float2 seen;
    float2 rough;
    float foam;
};

struct S4_Light {
    float3 sun;
    float3 sky;
    float3 lamp;
};

struct S5_Swash {
    float4 film;
    float2 slip;
};

struct S4_Foam {
    float wide;
    float middle;
    float fine;
};

struct S4_Seen {
    float4 light;
    float4 beach;
    float share;
    float fade;
    float3 normal;
    float sharp;
    float air;
};

inline __attribute__((always_inline)) float level_of(float2 q, float step_) {
    float d = max(abs(q.x), abs(q.y));
    return clamp(max(log2(max(d, 1.0f) / 104.0f) * 0.5f + 1.0f, log2(max(step_, 2.0f) / 2.0f) * 0.5f), 0.0f, 5.0f);
}

inline __attribute__((always_inline)) float4 cell(texture2d<float> bed, int x, int y, int l) {
    return bed.read(uint2(int2((x & 127) + l * 128, y & 127)));
}

inline __attribute__((always_inline)) float3 three(uint h) {
    return float3(float(h & 1023u), float((h >> 10) & 1023u), float((h >> 20) & 1023u)) / 1023.0f;
}

inline __attribute__((always_inline)) uint hashed(int3 p, uint seed) {
    uint h = seed * uint(2654435761u);
    h = (h ^ uint(p.x)) * uint(2246822519u);
    h = h ^ (h >> 15);
    h = (h ^ uint(p.y)) * uint(3266489917u);
    h = h ^ (h >> 13);
    h = (h ^ uint(p.z)) * uint(668265263);
    h = h ^ (h >> 16);
    return (h * uint(374761393)) ^ (h >> 11);
}

inline __attribute__((always_inline)) float noise(int3 cell_var, float3 f, uint seed) {
    float3 whole = floor(f);
    int3 from = cell_var + int3(int3(whole));
    float3 w = f - whole;
    float3 u = w * w * w * (w * (w * 6.0f - 15.0f) + 10.0f);
    float v = float(0.0f);
    for (int k = 0, k_end1 = 8; k < k_end1; k++) {
        int3 c = int3(k & 1, (k >> 1) & 1, k >> 2);
        float3 at = float3(float3(c));
        float3 m = mix(1.0f - u, u, at);
        v += m.x * m.y * m.z * dot(three(hashed(from + c, seed)) * 2.0f - 1.0f, w - at);
    }
    return v * 1.5f;
}

inline __attribute__((always_inline)) float3 sea_space_place(float3 p) {
    return p;
}

inline __attribute__((always_inline)) float reach_buf0(constant float4* waves, float slope, float surf_var) {
    return surf_var * waves[2].x * clamp(4.5f * slope, 0.08f, 0.42f) * smoothstep(0.6f, 0.3f, slope);
}

inline __attribute__((always_inline)) float sea_waves_noise_buf1(constant float4* waves, float2 q, int which, float2 wide, float t, uint seed) {
    return noise(int3(int2(int2(waves[21 + which].xy)), 0), float3(waves[13 + which].xy + q / wide, t), seed);
}

inline __attribute__((always_inline)) float4 front_buf2(constant float4* waves, float2 q, float soft_var, float wide) {
    float share = smoothstep(8.0f, 3.0f, soft_var) * smoothstep(-0.35f, 0.05f, soft_var) * waves[2].x;
    if (share <= 0.0f) {
        return float4(0.0f);
    }
    float n = sea_waves_noise_buf1(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf1(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = (waves[0].w + 2.0f * sqrt(max(soft_var, 0.0f) / waves[1].w) / waves[2].z) / 8.98246f + n * 0.55f;
    float u = fract(phase);
    float low = max(soft_var, 0.0f);
    float set = clamp(0.8f + 1.15f * sea_waves_noise_buf1(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.6f * sea_waves_noise_buf1(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.06f, 1.4f);
    float high = min(0.42f * low + 0.1f, 0.8f) * set * share;
    float face = smoothstep(1.0f - wide, 1.0f, u);
    float back = exp((-u) * 4.6f);
    float breaks = smoothstep(2.3f, 1.0f, low) * smoothstep(0.2f, 0.6f, set);
    float e = clamp((u - 1.0f + wide) / wide, 0.0f, 1.0f);
    float grow = float(0.0f);
    if (soft_var > 0.02f) {
        grow = high * (6.0f * e * (1.0f - e) / wide - 4.6f * back) / (sqrt(waves[1].w * soft_var) * waves[2].z * 8.98246f);
    }
    float wash = smoothstep(0.55f, 0.12f, soft_var) * (0.3f + 0.62f * exp((-u) * 2.6f));
    return float4(high * (face + back - 0.22f), share * max(breaks * min(set * 1.25f, 1.2f) * (max(face * face, exp((-u) * 6.5f)) + 0.05f), wash * 1.1f), share * max(breaks, wash * 8.0f), grow);
}

inline __attribute__((always_inline)) float shoal_buf3(constant float4* waves, int band, float d, float open_var) {
    return (1.0f - exp((-max(d, 0.0f)) / waves[3 + band].w)) * select(open_var, mix(0.4f, 1.0f, open_var), band > 2);
}

inline __attribute__((always_inline)) float2 sheet_uv_buf4(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float gust_buf5(constant float4* waves, float2 q, float pixel) {
    float a = smoothstep(400.0f, 130.0f, pixel);
    float b = smoothstep(90.0f, 30.0f, pixel);
    float g = float(0.0f);
    if (a > 0.0f) {
        g += 0.3f * a * sea_waves_noise_buf1(waves, q, 0, float2(1900.0f, 900.0f), waves[0].w * 0.004f, 401u);
    }
    if (b > 0.0f) {
        g += 0.35f * b * sea_waves_noise_buf1(waves, q, 1, float2(430.0f, 270.0f), waves[0].w * 0.012f, 402u);
    }
    return clamp(1.0f + g, 0.5f, 1.5f);
}

inline __attribute__((always_inline)) float3 moved_buf6(constant float4* waves, texture2d_array<float> sheet, sampler sheet_sampler, float2 q, float d, float soft_var, float spacing, float2 open_var, float slope) {
    float3 m = float3(0.0f);
    float g = gust_buf5(waves, q, spacing);
    for (int band = 0, band_end2 = 5; band < band_end2; band++) {
        float lod = log2(max(spacing * waves[3 + band].z, 0.001f)) + 1.5f;
        if (lod <= 7.0f) {
            m = m + sheet.sample(sheet_sampler, sheet_uv_buf4(waves, q, band), uint(band), level(max(lod, 0.0f))).xyz * shoal_buf3(waves, band, d, open_var.x) * select(1.0f, g, band > 2);
        }
    }
    m = m * waves[2].x;
    if ((spacing < 8.0f) && (soft_var < 14.0f)) {
        float wide = max(0.12f, 3.0f * spacing * slope / (sqrt(waves[1].w * max(soft_var, 0.05f)) * waves[2].z * 8.98246f));
        m.z += front_buf2(waves, q, soft_var, min(wide, 0.6f)).x * open_var.y * smoothstep(8.0f, 2.5f, spacing) * smoothstep(0.9f, 0.4f, wide);
    }
    m.z = max(m.z, (-0.6f) * max(d, 0.0f));
    return m;
}

inline __attribute__((always_inline)) float4 level_at_buf7(constant float4* levels, texture2d<float> bed, float2 q, int l) {
    float2 u = q / (2.0f * exp2(float(2 * l))) + levels[l].xy;
    float2 f = floor(u);
    int2 i = int2(int2(f)) + int2(int2(levels[l].zw)) + 128;
    float2 w = u - f;
    float4 near = mix(cell(bed, i.x, i.y, l), cell(bed, i.x + 1, i.y, l), w.x);
    float4 far_var = mix(cell(bed, i.x, i.y + 1, l), cell(bed, i.x + 1, i.y + 1, l), w.x);
    return mix(near, far_var, w.y);
}

inline __attribute__((always_inline)) float4 both_buf8(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    int l = int(floor(level_));
    float t = smoothstep(0.65f, 1.0f, level_ - float(l));
    float4 h = level_at_buf7(levels, bed, q, l);
    if ((t > 0.0f) && (l < 5)) {
        return mix(h, level_at_buf7(levels, bed, q, l + 1), t);
    }
    return h;
}

inline __attribute__((always_inline)) float2 open_buf9(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise) {
    float4 o = both_buf8(levels, bed, q, level_);
    return float2(o.y, smoothstep(0.35f, 0.8f, o.y) * smoothstep(-0.7f, 0.5f, (-dot(rise, o.zw)) / (length(rise) + 0.004f)));
}

inline __attribute__((always_inline)) float2 beach_open_buf10(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise, float h) {
    float b = max(length(rise), 0.03f);
    float far_var = clamp(h, 0.0f, 2.0f) / b + 6.0f;
    float2 a = (-rise) / b;
    float2 s = float2(-a.y, a.x);
    float2 o = float2(0.0f);
    for (int i = 0, i_end3 = 5; i < i_end3; i++) {
        float k = float(i) - 2.0f;
        o = o + open_buf9(levels, bed, q + (a * (1.0f - 0.09f * k * k) + s * k * 0.45f) * far_var * (1.0f + 0.2f * abs(k)), level_, rise);
    }
    return o * 0.2f;
}

inline __attribute__((always_inline)) float height_buf11(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    return both_buf8(levels, bed, q, level_).x;
}

)"
R"(inline __attribute__((always_inline)) float3 soft_buf12(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    float e = exp2(2.0f * floor(level_));
    float a = height_buf11(levels, bed, q + float2(-e, -e), level_);
    float b = height_buf11(levels, bed, q + float2(e, -e), level_);
    float c = height_buf11(levels, bed, q + float2(-e, e), level_);
    float d = height_buf11(levels, bed, q + float2(e, e), level_);
    return float3((a + b + c + d) * 0.25f, (b + d - a - c) / (4.0f * e), (c + d - a - b) / (4.0f * e));
}

inline __attribute__((always_inline)) float2 place_buf13(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

inline __attribute__((always_inline)) S4_Corner corner_buf14(S2_Lens lens, constant float4* waves, constant float4* levels, texture2d_array<float> moves, sampler moves_sampler, texture2d<float> bed, int index, int instance) {
    int r = index / 33;
    int s = (index % 33) + (int(lens.grid.w) + instance) * 32;
    float arc = select(min(exp((lens.grid.y + float(r)) * lens.grid.x), lens.grid.z), 0.0f, r == 0);
    float turn = 6.2831855f * float(s) / lens.size_.z;
    float radius = lens.a.w;
    float t = arc / radius;
    float t2 = t * t;
    float along_var = select(radius * sin(t), arc * (1.0f - t2 * (1.0f - t2 * 0.05f) / 6.0f), t < 0.25f);
    float down = select(radius * (1.0f - cos(t)), arc * t * 0.5f * (1.0f - t2 * (1.0f - t2 / 30.0f) / 12.0f), t < 0.25f);
    float3 side = lens.a.xyz * cos(turn) + lens.b.xyz * sin(turn);
    float3 p = side * along_var - lens.up.xyz * (lens.up.w + down);
    float3 up = normalize(lens.up.xyz * (radius - down) + side * along_var);
    float l = length(p);
    float space = max(arc * lens.grid.x, 0.02f);
    float nearer = float(0.0f);
    float3 m = float3(0.0f);
    float3 beach_var = float3(0.0f, 0.0f, 1.0f);
    if ((l < 20000.0f) && (lens.more.z > 0.0f)) {
        float2 q = place_buf13(waves, p);
        float level_ = level_of(q, space);
        float d = -height_buf11(levels, bed, q, level_);
        float soft_var = float(20.0f);
        float2 rise = float2(0.0f);
        if ((d < 20.0f) && (space < 8.0f)) {
            float3 b = soft_buf12(levels, bed, q, min(level_ + 1.0f, 5.0f));
            soft_var = -b.x;
            rise = b.yz;
        }
        float2 open_var = float2(0.0f);
        if (d < 0.3f) {
            open_var = beach_open_buf10(levels, bed, q, level_, rise, -d);
        } else {
            open_var = open_buf9(levels, bed, q, level_, rise);
        }
        m = moved_buf6(waves, moves, moves_sampler, q, d, soft_var, space, open_var, length(rise)) * smoothstep(20000.0f, 8000.0f, l);
        if (((d < 0.9f) && (space < 8.0f)) && (lens.more.x > 0.0f)) {
            float b = length(rise);
            float reach_var = reach_buf0(waves, b, open_var.y);
            float top = (1.0f - lens.rows.z) * 2.6f * reach_var * smoothstep(16.0f, 9.0f, l * l * lens.b.w / max(lens.up.w, 0.3f));
            float z = -d;
            float lift = smoothstep(0.008f, 0.02f, reach_var);
            float share = smoothstep(0.02f, 0.05f, reach_var);
            beach_var = float3(0.0f, m.z * (1.0f - share), share);
            if (((lift > 0.0f) && (top > 0.01f)) && (z < top)) {
                float on = smoothstep(0.4f, 0.1f, d) * lift;
                beach_var.x = smoothstep(0.7f, 0.4f, d) + smoothstep(0.1f, -0.05f, d);
                m.x *= 1.0f - on;
                m.y *= 1.0f - on;
                float lie = z + (0.08f + space * (0.03f + 0.6f * min(b, 0.3f))) * on;
                float eye = lens.up.w - 0.03f;
                if (z < eye) {
                    lie = min(lie, mix(z, eye, 0.7f));
                }
                m.z = mix(m.z, max(m.z, lie), lift);
                nearer = lift * mix(0.5f * smoothstep(0.9f, 0.5f, d), 1.0f, on) * min(0.3f + 0.02f * l, 0.3f * l);
            }
        }
    }
    float3 moved_var = p + waves[0].xyz * m.x + waves[1].xyz * m.y + up * m.z;
    float4 at = lens.clip * float4(sea_space_place(moved_var * (1.0f - nearer / max(length(moved_var), 0.001f)) / lens.depth.w), 1.0f);
    at.z -= at.w * 8e-7f * smoothstep(800.0f, 3000.0f, l);
    at.z = min(at.z, at.w * 0.9999995f);
    return S4_Corner{at, p, moved_var, beach_var};
}

vertex S4_Corner vs_main(uint index_in [[vertex_id]], uint instance_in [[instance_id]], constant S2_Lens& lens [[buffer(1)]], constant float4* waves [[buffer(2)]], constant float4* levels [[buffer(4)]], texture2d_array<float> moves [[texture(0)]], sampler moves_sampler [[sampler(0)]], texture2d<float> bed [[texture(2)]]) {
    int index = int(index_in);
    int instance = int(instance_in);
    return corner_buf14(lens, waves, levels, moves, moves_sampler, bed, index, instance);
}

inline __attribute__((always_inline)) float back_at(texture2d<float> depth, int2 i, int2 last) {
    return 1.0f - depth.read(uint2(clamp(i, int2(0), last))).x;
}

inline __attribute__((always_inline)) float way(float d) {
    return d;
}

inline __attribute__((always_inline)) float far(S2_Lens lens, float back, float along_var) {
    if (back <= 0.0f) {
        return 1e30f;
    }
    return way(lens.depth.x / (back + lens.depth.y) / along_var) * lens.depth.w;
}

inline __attribute__((always_inline)) float along(S2_Lens lens, float3 d) {
    return max(-dot(d, lens.z.xyz), 0.0001f);
}

inline __attribute__((always_inline)) float ground_far(S2_Lens lens, texture2d<float> depth, float2 uv, float3 d) {
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    float2 at = uv * float2(float2(z)) - 0.5f;
    float2 f = floor(at);
    float2 q = at - f;
    int2 i = int2(int2(f));
    float4 h = float4(back_at(depth, i, z - 1), back_at(depth, i + int2(1, 0), z - 1), back_at(depth, i + int2(0, 1), z - 1), back_at(depth, i + int2(1, 1), z - 1));
    float low = min(min(h.x, h.y), min(h.z, h.w));
    float high = max(max(h.x, h.y), max(h.z, h.w));
    float b = mix(mix(h.x, h.y, q.x), mix(h.z, h.w, q.x), q.y);
    if (high > low * 1.15f) {
        b = select(select(h.w, h.z, q.x < 0.5f), select(h.y, h.x, q.x < 0.5f), q.y < 0.5f);
    }
    return far(lens, b, along(lens, d));
}

inline __attribute__((always_inline)) S4_Place under(S2_Lens lens, S4_Corner corner_var, texture2d<float> depth) {
    float3 up = normalize(lens.up.xyz * (lens.up.w + lens.a.w) + corner_var.still);
    float3 eye = -normalize(corner_var.moved);
    float2 uv = corner_var.position.xy / lens.size_.xy;
    float mesh_ = length(corner_var.moved);
    float flat = dot(up, eye);
    float sea = max(lens.up.w - corner_var.beach.y, 0.01f) / max(flat, 0.002f);
    float bank = ground_far(lens, depth, uv, -eye);
    float over = sea - bank;
    float w = clamp(fwidth(over), 0.002f, 1.0f);
    float3 at = corner_var.moved;
    float3 still = corner_var.still;
    float wet = float(1.0f);
    if ((corner_var.beach.x > 0.0f) && (lens.lost.w < 0.5f)) {
        float s = smoothstep(1.0f, 1.9f, corner_var.beach.x);
        float t = min(sea, bank);
        wet = 1.0f - s * smoothstep(-w, w, select(over, 1000.0f, flat < 0.002f));
        if (t > mesh_) {
            at = (-eye) * mix(mesh_, t, s);
            still = mix(corner_var.still, (-eye) * t, s);
        }
    }
    return S4_Place{at, still, eye, up, uv, mesh_, wet, length(at), dot(up, lens.sun.xyz)};
}

inline __attribute__((always_inline)) float3 decode(float3 c) {
    return c * c;
}

inline __attribute__((always_inline)) float3 sun_light(Air air) {
    return decode(air.sun.xyz) * air.sun.w * 3.14159f;
}

inline __attribute__((always_inline)) float3 sky_light(Air air) {
    float3 c = decode(air.sky.xyz);
    return mix(c, float3(dot(c, float3(0.3f, 0.6f, 0.1f))), 0.45f) * 3.14159f;
}

inline __attribute__((always_inline)) float3 ray(S2_Lens lens, float2 uv) {
    float2 s = (uv * 2.0f - 1.0f - lens.wide.zw) * lens.wide.xy;
    return normalize(lens.x.xyz * s.x + lens.y.xyz * s.y - lens.z.xyz);
}

inline __attribute__((always_inline)) float2 rows(S2_Lens lens, float2 uv) {
    return select(uv, float2(uv.x, 1.0f - uv.y), lens.rows.x > 0.5f);
}

inline __attribute__((always_inline)) float depth_height(S2_Lens lens, texture2d<float> depth, int2 at) {
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    int2 i = clamp(at, int2(0), z - 1);
    float3 d = ray(lens, rows(lens, (float2(float2(i)) + 0.5f) / float2(float2(z))));
    float back = 1.0f - depth.read(uint2(i)).x;
    if (back <= 1e-7f) {
        return 60000.0f;
    }
    float t = far(lens, back, along(lens, d));
    float c = dot(d, lens.up.xyz) * t;
    return lens.up.w + c + (t * t - c * c) / (2.0f * lens.a.w);
}

inline __attribute__((always_inline)) float4 sheet_at(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float2 uv) {
    float4 s = sheet.sample(sheet_sampler, uv, level(0.0f));
    {
        return float4(s.xyz, depth_height(lens, depth, int2(int2(uv * float2(float2(int2(int(depth.get_width()), int(depth.get_height()))))))));
    }
}

inline __attribute__((always_inline)) bool tells(S2_Lens lens, texture2d<float> depth, float2 uv, float h, float3 d, float dist) {
    if (h > 50000.0f) {
        return false;
    }
    if ((h < (-90.0f)) || (dist > 200000.0f)) {
        return true;
    }
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    float steep = max(-dot(d, normalize(lens.up.xyz * (lens.up.w + lens.a.w) + d * dist)), 0.002f);
    float t = far(lens, back_at(depth, int2(int2(uv * float2(float2(z)))), z - 1), along(lens, d));
    if ((h > 0.0f) && (t < dist * select(0.85f, 0.985f, h > 4.0f))) {
        return false;
    }
    return t < dist * 1.05f + max(-h, 0.0f) * 1.3f / steep;
}

inline __attribute__((always_inline)) float4 corners(texture2d<float> depth, texture2d<float> sheet, float2 uv) {
    int2 z = int2(int(sheet.get_width()), int(sheet.get_height()));
    {
        z = int2(int(depth.get_width()), int(depth.get_height()));
    }
    float2 at = uv * float2(float2(z)) - 0.5f;
    return float4(floor(at), at - floor(at));
}

inline __attribute__((always_inline)) float corner_height(S2_Lens lens, texture2d<float> depth, int2 i) {
    {
        return depth_height(lens, depth, i);
    }
}

inline __attribute__((always_inline)) float shore_mix(float4 h, float2 q) {
    float4 w = float4((1.0f - q.x) * (1.0f - q.y), q.x * (1.0f - q.y), (1.0f - q.x) * q.y, q.x * q.y) * (1.0f - step(float4(50000.0f), h));
    float n = w.x + w.y + w.z + w.w;
    if (n < 0.001f) {
        return -61.0f;
    }
    return dot(clamp(h, float4(-60.0f), float4(60.0f)), w) / n;
}

inline __attribute__((always_inline)) float shore_at(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, float2 uv) {
    float4 at = corners(depth, sheet, uv);
    int2 i = int2(int2(at.xy));
    float4 h = float4(corner_height(lens, depth, i), corner_height(lens, depth, i + int2(1, 0)), corner_height(lens, depth, i + int2(0, 1)), corner_height(lens, depth, i + int2(1, 1)));
    return shore_mix(h, at.zw);
}

inline __attribute__((always_inline)) S2_Far sheet_far(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float2 uv, float3 d, float dist) {
    {
        float4 s = sheet_at(lens, depth, sheet, sheet_sampler, uv);
        if (tells(lens, depth, uv, s.w, d, dist)) {
            return S2_Far{s, shore_at(lens, depth, sheet, uv)};
        }
        return S2_Far{float4(0.0f, 0.0f, 0.0f, 60000.0f), -61.0f};
    }
}

inline __attribute__((always_inline)) bool land_before(S2_Lens lens, texture2d<float> depth, float2 uv, float3 d, float dist) {
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    return far(lens, back_at(depth, int2(int2(uv * float2(float2(z)))), z - 1), along(lens, d)) < dist * 0.85f;
}

inline __attribute__((always_inline)) float2 seen_at(S2_Lens lens, float3 p) {
)"
R"(    return (float2(dot(p, lens.x.xyz), dot(p, lens.y.xyz)) / max(-dot(p, lens.z.xyz), 0.001f) / lens.wide.xy + lens.wide.zw) * 0.5f + 0.5f;
}

inline __attribute__((always_inline)) float3 bed_under(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float3 p, float3 up, float height_var, float2 uv) {
    float2 r = uv;
    float inside = float(0.0f);
    float3 b = p;
    float h = select(min(height_var, -0.5f), -60.0f, height_var > 50000.0f);
    for (int pass = 0, pass_end4 = 3; pass < pass_end4; pass++) {
        b = p + up * h;
        float2 u = seen_at(lens, b);
        float2 e = min(u, 1.0f - u);
        inside = smoothstep(0.002f, 0.05f, min(e.x, e.y));
        if (inside <= 0.0f) {
            return float3(uv, 0.0f);
        }
        r = clamp(rows(lens, u), float2(0.002f), float2(0.998f));
        float a = sheet_at(lens, depth, sheet, sheet_sampler, r).w;
        if (a > (-0.02f)) {
            return float3(uv, 0.0f);
        }
        h = max(a, -9000.0f);
    }
    return float3(r, inside * smoothstep(0.35f, 0.15f, abs(ground_far(lens, depth, r, normalize(b)) / length(b) - 1.0f)));
}

inline __attribute__((always_inline)) S4_Shore shore(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, S4_Place place_var) {
    float4 s = float4(0.0f);
    float h = float(-60.0f);
    float3 below = float3(place_var.uv, 0.0f);
    if (lens.more.x > 0.0f) {
        if (place_var.dist > 80.0f) {
            S2_Far far_var = sheet_far(lens, depth, sheet, sheet_sampler, place_var.uv, -place_var.eye, place_var.dist);
            s = far_var.sheet;
            h = far_var.shore;
            float own = shore_at(lens, depth, sheet, place_var.uv);
            if (((own > 0.0f) && (int2(int(depth.get_width()), int(depth.get_height())).x >= int(lens.size_.x * 0.9f))) && land_before(lens, depth, place_var.uv, -place_var.eye, place_var.dist)) {
                s.w = own;
                h = own;
            }
        } else {
            s = sheet_at(lens, depth, sheet, sheet_sampler, place_var.uv);
            h = shore_at(lens, depth, sheet, place_var.uv);
        }
        if (place_var.dist > 200.0f) {
            below = bed_under(lens, depth, sheet, sheet_sampler, place_var.still, place_var.up, s.w, place_var.uv);
            below.z *= smoothstep(200.0f, 500.0f, place_var.dist);
            if (below.z > 0.0f) {
                float4 there = sheet_at(lens, depth, sheet, sheet_sampler, below.xy);
                if (s.w > 50000.0f) {
                    s = there;
                } else {
                    s = mix(s, there, below.z);
                }
            }
        }
    }
    bool none = s.w > 50000.0f;
    if (none) {
        s = float4(0.0f, 0.0f, 0.0f, -4000.0f);
    }
    return S4_Shore{s, h, below, none};
}

inline __attribute__((always_inline)) float shore_far(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float2 uv, float3 d, float dist) {
    float2 z = float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
    float2 at = uv * z - 0.5f;
    float2 f = floor(at);
    float4 h = float4(60000.0f);
    for (int i = 0, i_end5 = 4; i < i_end5; i++) {
        float2 c = (clamp(f + float2(float(i & 1), float(i >> 1)), float2(0.0f), z - 1.0f) + 0.5f) / z;
        float a = sheet_at(lens, depth, sheet, sheet_sampler, c).w;
        if (tells(lens, depth, c, a, d, dist)) {
            h[i] = a;
        }
    }
    return shore_mix(h, at - f);
}

inline __attribute__((always_inline)) float3 daylight(float3 sun, float3 sky, float mu) {
    return sun * max(mu, 0.0f) * 0.95f + sky;
}

inline __attribute__((always_inline)) float3 sun_under(S2_Lens lens, float3 up) {
    float mu = dot(up, lens.sun.xyz);
    float3 s = (lens.sun.xyz - up * mu) * 0.75f;
    return normalize(s + up * sqrt(max(1.0f - dot(s, s), 0.05f)));
}

inline __attribute__((always_inline)) float3 glow(S2_Lens lens, float3 d, float t, float depth, float3 up, float3 day) {
    float3 light = day * exp((-lens.down.xyz) * depth);
    float3 e = max(lens.lost.xyz - lens.down.xyz * dot(d, up), lens.lost.xyz * 0.12f);
    float3 b = lens.lost.xyz * lens.tint.xyz * exp(1.25f * dot(d, up) / (1.0f + max(dot(d, up), 0.0f)));
    float g = float(0.86f);
    float k = 1.0f + g * g - 2.0f * g * dot(d, sun_under(lens, up));
    float beam = 0.78f * exp((-depth) * 0.018f) * smoothstep(0.02f, 0.3f, dot(up, lens.sun.xyz));
    return light * b * (1.0f + beam * (1.0f - g * g) / (k * sqrt(k)) * 0.24f) * (1.0f - exp((-e) * t)) / e * 0.0796f;
}

inline __attribute__((always_inline)) float3 sky_at(S2_Lens lens, texture2d<float> sky, sampler sky_sampler, float3 r, float3 up, float lod) {
    float z = dot(r, up);
    float3 h = r - up * z;
    float3 s = lens.sun.xyz - up * dot(lens.sun.xyz, up);
    float a = acos(clamp(dot(h, s) / max(length(h) * length(s), 1e-6f), -1.0f, 1.0f)) / 3.1415927f;
    return sky.sample(sky_sampler, float2(a, sqrt(asin(clamp(z, 0.0004f, 1.0f)) / 1.5707963f)), level(lod)).xyz;
}

inline __attribute__((always_inline)) float3 from_below(S2_Lens lens, S4_Light light, texture2d<float> sky, sampler sky_sampler, S4_Place place_var, float3 m, float rough) {
    float3 d = -place_var.eye;
    float3 up = place_var.up;
    float3 day = daylight(light.sun, light.sky, place_var.mu);
    float3 back = reflect(d, m);
    back = back - up * max(dot(back, up) + 0.02f, 0.0f);
    float3 deep = glow(lens, normalize(back), 1000.0f, 0.0f, up, day) * 1.15f;
    float3 side = d - up * dot(d, up);
    side = side / max(length(side), 0.0001f);
    float3 sum = float3(0.0f);
    for (int i = 0, i_end6 = 5; i < i_end6; i++) {
        float3 n = normalize(m + side * (float(i) - 2.0f) * rough * 0.8f);
        float3 r = refract(d, -n, 1.333f);
        float3 l = deep;
        if (dot(r, r) > 0.5f) {
            float ci = max(dot(d, n), 0.0f);
            float ct = dot(r, n);
            float a = (1.333f * ci - ct) / (1.333f * ci + ct);
            float b = (1.333f * ct - ci) / (1.333f * ct + ci);
            float cs = max(dot(r, lens.sun.xyz), 0.0f);
            float3 above = sky_at(lens, sky, sky_sampler, r, up, 1.0f) + light.sun * 0.3183f * (powr(cs, 900.0f) * 60.0f + powr(cs, 60.0f) * 2.6f + powr(cs, 8.0f) * 0.3f);
            l = mix(above * 1.07f, deep, clamp(0.5f * (a * a + b * b), 0.0f, 1.0f));
        }
        sum = sum + l * 0.2f;
    }
    return sum * exp((-lens.lost.xyz) * place_var.dist) + glow(lens, d, place_var.dist, lens.down.w, up, day);
}

inline __attribute__((always_inline)) S4_Foam foam_at(texture2d<float> picture, sampler picture_sampler, float2 p, float2 dx, float2 dy, float2 shift, float2 shift_dx, float2 shift_dy) {
    return S4_Foam{picture.sample(picture_sampler, p / 3.0f + shift, gradient2d(dx / 3.0f + shift_dx, dy / 3.0f + shift_dy)).x, picture.sample(picture_sampler, p.yx / 12.0f + 0.3f, gradient2d(dx.yx / 12.0f, dy.yx / 12.0f)).x, picture.sample(picture_sampler, p / 0.75f, gradient2d(dx / 0.75f, dy / 0.75f)).y};
}

inline __attribute__((always_inline)) float2 covered(S4_Foam f, float much, float pixel) {
    float near = smoothstep(0.02f, 0.004f, pixel);
    float w = mix(f.wide * 0.62f + f.middle * 0.38f, f.wide * 0.5f + f.middle * 0.3f + f.fine * 0.28f, near);
    float c = smoothstep(0.95f - much, 1.25f - much * 0.85f, w + 0.1f) * smoothstep(0.0f, 0.12f, much);
    return float2(mix(c, much * much * 0.8f * (0.45f + f.middle), smoothstep(0.6f, 3.0f, pixel)), mix(0.85f, 0.58f + 0.45f * w * w + 0.2f * f.middle * f.fine + 0.12f * f.wide, smoothstep(0.15f, 0.03f, pixel)));
}

inline __attribute__((always_inline)) float3 bed_light(float3 rgb, float3 light, bool toned) {
    float3 c = rgb * rgb;
    if (!toned) {
        return c;
    }
    float3 y = min(c, float3(0.98f));
    float3 a = 2.51f - 2.43f * y;
    float3 b = 0.03f - 0.59f * y;
    return (sqrt(b * b + 0.56f * y * a) - b) / (2.0f * a);
}

inline __attribute__((always_inline)) float4 finished(S4_Seen seen, float3 water, float3 beach_var) {
    float4 run = float4(beach_var * seen.beach.w, seen.beach.w) * seen.fade;
    return mix(float4(water * seen.light.w, seen.light.w), run, seen.share);
}

inline __attribute__((always_inline)) float3 encode(float3 c) {
    return sqrt(c);
}

inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    if (map) {
        return clamp(c * (2.51f * c + 0.03f) / (c * (2.43f * c + 0.59f) + 0.14f), float3(0.0f), float3(1.0f));
    }
    return clamp(c, float3(0.0f), float3(1.0f));
}

inline __attribute__((always_inline)) float3 kept(Air air, float3 light) {
    return encode(tone(light, air.sky.w > 0.5f));
}

inline __attribute__((always_inline)) float3 through(Air air, float3 light, float metres) {
    float k = exp((-metres) * air.fog.w);
    return light * k + decode(air.fog.xyz) * (1.0f - k);
}

inline __attribute__((always_inline)) float reach_buf0_res(constant float4* waves, float slope, float surf_var) {
    return surf_var * waves[2].x * clamp(4.5f * slope, 0.08f, 0.42f) * smoothstep(0.6f, 0.3f, slope);
}

inline __attribute__((always_inline)) float2 place_buf1(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

inline __attribute__((always_inline)) float2 sheet_uv_buf2(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float caustic_buf3(constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float dw, float foot) {
    float bend = 0.25f * min(dw, 40.0f) * waves[2].x;
    float wide = max(foot, dw * 0.03f);
    float2 lod = float2(log2(max(wide * waves[5].z, 1.0f)), log2(max(wide * waves[6].z, 1.0f)));
    float2 c = q;
    for (int pass = 0, pass_end7 = 3; pass < pass_end7; pass++) {
        c = q + bend * (slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, 2), uint(2), level(lod.x)).xy + slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, 3), uint(3), level(lod.y)).xy);
    }
    float2 east = float2(1.0f, 0.0f);
    float2 north = float2(0.0f, 1.0f);
    for (int band = 2, band_end8 = 4; band < band_end8; band++) {
        float l = select(lod.y, lod.x, band == 2);
        float e = select(9.31f, 58.7f, band == 2) / 170.0f * exp2(l);
        float2 at = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, band), uint(band), level(l)).xy;
        float2 b = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c + float2(e, 0.0f), band), uint(band), level(l)).xy;
        float2 d = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c + float2(0.0f, e), band), uint(band), level(l)).xy;
        east = east - (b - at) * (bend / e);
        north = north - (d - at) * (bend / e);
    }
    return 0.42f + 0.62f * min(1.0f / (max(foot * 2.0f, 0.0f) + abs(east.x * north.y - east.y * north.x) + 0.13f), 4.0f);
}

inline __attribute__((always_inline)) float4 beach_buf4(S2_Lens lens, constant float4* waves, S4_Light light, texture2d<float> sky, sampler sky_sampler, S4_Foam bubbles, float2 slope, float4 film, float pixel, float3 eye, float3 up, float mu) {
    float shines = smoothstep(-0.02f, 0.02f, mu);
    float3 n = normalize(up - waves[0].xyz * slope.x - waves[1].xyz * slope.y);
    float3 ambient = light.sky + light.lamp;
    float nv = clamp(dot(n, eye), 0.004f, 1.0f);
    float mirror = (0.02f + 0.98f * powr(1.0f - nv, 5.0f)) * film.w;
    float3 r = reflect(-eye, n);
    r = normalize(r + up * max(0.0f, 0.01f - dot(r, up)) * 1.4f);
    float3 half_ = normalize(eye + lens.sun.xyz);
    float ch = max(dot(n, half_), 0.001f);
    float c2 = ch * ch;
    float a2 = mix(0.03f, 0.006f, film.w);
    float spread = exp((-(1.0f - c2)) / (c2 * a2)) / (3.14159f * a2 * c2 * c2);
)"
R"(    float glint = min(spread * (0.02f + 0.98f * powr(1.0f - max(dot(eye, half_), 0.0f), 5.0f)) / (4.0f * max(nv, 0.1f) * max(mu, 0.1f)) * max(dot(n, lens.sun.xyz), 0.0f), 6.0f);
    float3 shine = sky_at(lens, sky, sky_sampler, r, up, 1.5f) * mirror + light.sun * glint * shines * film.w;
    float much = min(film.y, 1.0f);
    float c = float(0.0f);
    float thick = float(0.8f);
    if (much > 0.004f) {
        float2 foam = covered(bubbles, much, pixel);
        c = foam.x * 0.94f;
        thick = foam.y;
    }
    float3 white = float3(0.62f, 0.64f, 0.65f) * thick * (light.sun * max(mu * 0.72f + 0.28f, 0.0f) * shines + ambient) / 3.14159f;
    float3 silt = float3(0.2f, 0.2f, 0.16f) * (light.sun * max(mu, 0.0f) + ambient) / 3.14159f;
    float mud = 1.0f - exp((-film.x) * 6.0f);
    float dark = 1.0f - 0.42f * film.z;
    float a = 1.0f - dark * (1.0f - mud) * (1.0f - min(mirror, 1.0f)) * (1.0f - c);
    if (a <= 0.002f) {
        return float4(0.0f);
    }
    return float4(((silt * mud * (1.0f - mirror) + shine) * (1.0f - c) + white * c) / a, a);
}

inline __attribute__((always_inline)) float4 level_at_buf5(constant float4* levels, texture2d<float> bed, float2 q, int l) {
    float2 u = q / (2.0f * exp2(float(2 * l))) + levels[l].xy;
    float2 f = floor(u);
    int2 i = int2(int2(f)) + int2(int2(levels[l].zw)) + 128;
    float2 w = u - f;
    float4 near = mix(cell(bed, i.x, i.y, l), cell(bed, i.x + 1, i.y, l), w.x);
    float4 far_var = mix(cell(bed, i.x, i.y + 1, l), cell(bed, i.x + 1, i.y + 1, l), w.x);
    return mix(near, far_var, w.y);
}

inline __attribute__((always_inline)) float4 both_buf6(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    int l = int(floor(level_));
    float t = smoothstep(0.65f, 1.0f, level_ - float(l));
    float4 h = level_at_buf5(levels, bed, q, l);
    if ((t > 0.0f) && (l < 5)) {
        return mix(h, level_at_buf5(levels, bed, q, l + 1), t);
    }
    return h;
}

inline __attribute__((always_inline)) float2 open_buf7(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise) {
    float4 o = both_buf6(levels, bed, q, level_);
    return float2(o.y, smoothstep(0.35f, 0.8f, o.y) * smoothstep(-0.7f, 0.5f, (-dot(rise, o.zw)) / (length(rise) + 0.004f)));
}

inline __attribute__((always_inline)) float2 beach_open_buf8(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise, float h) {
    float b = max(length(rise), 0.03f);
    float far_var = clamp(h, 0.0f, 2.0f) / b + 6.0f;
    float2 a = (-rise) / b;
    float2 s = float2(-a.y, a.x);
    float2 o = float2(0.0f);
    for (int i = 0, i_end9 = 5; i < i_end9; i++) {
        float k = float(i) - 2.0f;
        o = o + open_buf7(levels, bed, q + (a * (1.0f - 0.09f * k * k) + s * k * 0.45f) * far_var * (1.0f + 0.2f * abs(k)), level_, rise);
    }
    return o * 0.2f;
}

inline __attribute__((always_inline)) float sea_waves_noise_buf9(constant float4* waves, float2 q, int which, float2 wide, float t, uint seed) {
    return noise(int3(int2(int2(waves[21 + which].xy)), 0), float3(waves[13 + which].xy + q / wide, t), seed);
}

inline __attribute__((always_inline)) S5_Swash swash_buf10(constant float4* waves, float2 q, float z, float2 rise, float surf_var, float pixel) {
    float b = length(rise);
    float mean = reach_buf0_res(waves, b, surf_var);
    if ((mean < 0.004f) || (z > mean * 2.2f)) {
        return S5_Swash{float4(0.0f), float2(0.0f)};
    }
    float n = sea_waves_noise_buf9(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf9(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = waves[0].w / 8.98246f + n * 0.55f;
    float near = smoothstep(2.0f, 0.5f, pixel);
    float set = clamp(0.85f + 0.55f * sea_waves_noise_buf9(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.3f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.35f, 1.45f);
    if (near > 0.0f) {
        phase += 0.05f * near * sea_waves_noise_buf9(waves, q, 6, float2(12.0f), phase * 0.3f, 415u);
        set *= 1.0f + near * (0.2f * sea_waves_noise_buf9(waves, q, 6, float2(12.0f), phase * 0.4f, 416u) + 0.13f * sea_waves_noise_buf9(waves, q, 7, float2(6.0f), phase * 0.6f, 417u));
    }
    float u = fract(phase);
    float x = powr(min(u / 0.93f, 1.0f), 0.65f);
    float way_var = 4.0f * x * (1.0f - x);
    float up = smoothstep(0.0f, 0.05f, u) * (1.0f - smoothstep(0.22f, 0.42f, u));
    float top = mean * set * (way_var * 1.06f - 0.06f);
    float s = (top - z) / max(b, 0.02f);
    float wall = max(pixel * 0.7f, 0.03f);
    float share = smoothstep(-wall, wall, s);
    float film = max(top - z, 0.0f) * mix(0.22f, 0.5f, up);
    float foam = share * (mix(0.42f, 1.05f, up) * exp((-max(s, 0.0f)) / mix(0.22f, 1.1f, up)) + mix(0.16f, 0.62f, up) * (1.0f - 0.45f * u) * exp((-max(s, 0.0f)) / 7.0f));
    float edge = mean * (1.28f + 0.18f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), 0.5f, 418u));
    float wet = smoothstep(edge * 1.12f, edge * 0.9f, z);
    return S5_Swash{float4(film, foam, max(wet, share), max(share, wet * mix(0.8f, 0.3f, up) * exp((-2.5f) * max(z - max(top, 0.0f), 0.0f) / mean))), rise / max(b, 0.001f) * (mean / max(b, 0.05f) * way_var)};
}

inline __attribute__((always_inline)) float height_buf11_res(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    return both_buf6(levels, bed, q, level_).x;
}

inline __attribute__((always_inline)) float3 soft_buf12_res(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    float e = exp2(2.0f * floor(level_));
    float a = height_buf11_res(levels, bed, q + float2(-e, -e), level_);
    float b = height_buf11_res(levels, bed, q + float2(e, -e), level_);
    float c = height_buf11_res(levels, bed, q + float2(-e, e), level_);
    float d = height_buf11_res(levels, bed, q + float2(e, e), level_);
    return float3((a + b + c + d) * 0.25f, (b + d - a - c) / (4.0f * e), (c + d - a - b) / (4.0f * e));
}

inline __attribute__((always_inline)) float4 front_buf13(constant float4* waves, float2 q, float soft_var, float wide) {
    float share = smoothstep(8.0f, 3.0f, soft_var) * smoothstep(-0.35f, 0.05f, soft_var) * waves[2].x;
    if (share <= 0.0f) {
        return float4(0.0f);
    }
    float n = sea_waves_noise_buf9(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf9(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = (waves[0].w + 2.0f * sqrt(max(soft_var, 0.0f) / waves[1].w) / waves[2].z) / 8.98246f + n * 0.55f;
    float u = fract(phase);
    float low = max(soft_var, 0.0f);
    float set = clamp(0.8f + 1.15f * sea_waves_noise_buf9(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.6f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.06f, 1.4f);
    float high = min(0.42f * low + 0.1f, 0.8f) * set * share;
    float face = smoothstep(1.0f - wide, 1.0f, u);
    float back = exp((-u) * 4.6f);
    float breaks = smoothstep(2.3f, 1.0f, low) * smoothstep(0.2f, 0.6f, set);
    float e = clamp((u - 1.0f + wide) / wide, 0.0f, 1.0f);
    float grow = float(0.0f);
    if (soft_var > 0.02f) {
        grow = high * (6.0f * e * (1.0f - e) / wide - 4.6f * back) / (sqrt(waves[1].w * soft_var) * waves[2].z * 8.98246f);
    }
    float wash = smoothstep(0.55f, 0.12f, soft_var) * (0.3f + 0.62f * exp((-u) * 2.6f));
    return float4(high * (face + back - 0.22f), share * max(breaks * min(set * 1.25f, 1.2f) * (max(face * face, exp((-u) * 6.5f)) + 0.05f), wash * 1.1f), share * max(breaks, wash * 8.0f), grow);
}

inline __attribute__((always_inline)) float4 surf_buf14(constant float4* waves, float2 q, float soft_var) {
    return front_buf13(waves, q, soft_var, 0.12f);
}

inline __attribute__((always_inline)) float shoal_buf15(constant float4* waves, int band, float d, float open_var) {
    return (1.0f - exp((-max(d, 0.0f)) / waves[3 + band].w)) * select(open_var, mix(0.4f, 1.0f, open_var), band > 2);
}

inline __attribute__((always_inline)) float gust_buf16(constant float4* waves, float2 q, float pixel) {
    float a = smoothstep(400.0f, 130.0f, pixel);
    float b = smoothstep(90.0f, 30.0f, pixel);
    float g = float(0.0f);
    if (a > 0.0f) {
        g += 0.3f * a * sea_waves_noise_buf9(waves, q, 0, float2(1900.0f, 900.0f), waves[0].w * 0.004f, 401u);
    }
    if (b > 0.0f) {
        g += 0.35f * b * sea_waves_noise_buf9(waves, q, 1, float2(430.0f, 270.0f), waves[0].w * 0.012f, 402u);
    }
    return clamp(1.0f + g, 0.5f, 1.5f);
}

inline __attribute__((always_inline)) S5_Slope sloped_buf17(constant float4* waves, texture2d_array<float> moves, sampler moves_sampler, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float d, float pixel, float open_var) {
    float2 s = float2(0.0f);
    float2 v = float2(waves[2].y);
    float foam = float(0.0f);
    float g = gust_buf16(waves, q, pixel);
    for (int band = 0, band_end10 = 5; band < band_end10; band++) {
        float a = shoal_buf15(waves, band, d, open_var) * select(1.0f, g, band > 2);
        float2 u = sheet_uv_buf2(waves, q, band);
        float mean = smoothstep(24.0f, 64.0f, pixel * waves[3 + band].z);
        float4 t = mix(slopes.sample(slopes_sampler, u, uint(band)), float4(0.0f, 0.0f, slopes.sample(slopes_sampler, float2(0.5f), uint(band), level(16.0f)).zw), mean);
        s = s + t.xy * a;
        v = v + max(t.zw - t.xy * t.xy, float2(0.0f)) * a * a;
        if (band < 3) {
            foam += mix(moves.sample(moves_sampler, u, uint(band)).w, moves.sample(moves_sampler, float2(0.5f), uint(band), level(16.0f)).w, mean) * a * a * g;
        }
    }
    return S5_Slope{s * waves[2].x, v * waves[2].x + 2e-5f, foam};
}

inline __attribute__((always_inline)) S4_Seen surface_buf18(S2_Lens lens, constant float4* waves, constant float4* levels, texture2d_array<float> moves, sampler moves_sampler, texture2d_array<float> slopes, sampler slopes_sampler, texture2d<float> bed, texture2d<float> sky, sampler sky_sampler, texture2d<float> bubbles, sampler bubbles_sampler, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, texture2d<float> marks, sampler marks_sampler, S4_Corner corner_var, S4_Place place_var, S4_Light light, bool toned) {
    float3 eye = place_var.eye;
    float3 up = place_var.up;
    float2 uv = place_var.uv;
    float dist = place_var.dist;
    float mu = place_var.mu;
    float pixel = dist * lens.b.w;
    float2 q = place_buf1(waves, place_var.still);
    bool below = lens.lost.w > 0.5f;
    bool has_sheet = lens.more.x > 0.0f;
    S4_Shore coast = shore(lens, depth, sheet, sheet_sampler, place_var);
    float4 ground = coast.sheet;
    float nu = max(dot(up, eye), 0.002f);
    float far_var = float(0.0f);
    if (has_sheet) {
        float high = smoothstep(0.12f, 0.35f, dot(up, eye)) * smoothstep(80.0f, 300.0f, dist);
        if (coast.none) {
            high = 0.0f;
        }
        far_var = max(max(smoothstep(4000.0f, 8000.0f, dist), 1.0f - lens.more.z), high);
    }
    if (lens.rows.y > 0.5f) {
        far_var = 1.0f;
    }
    float deep = float(4000.0f);
    float soft_var = float(4000.0f);
    float2 rise = float2(0.0f);
    float2 open_var = float2(1.0f);
    float level_ = level_of(q, pixel);
    float smooth = min(max(level_, 0.5f) + 1.0f, 5.0f);
    if (far_var < 1.0f) {
        deep = -height_buf11_res(levels, bed, q, level_);
        if ((deep < 20.0f) && (dist < 4000.0f)) {
            float3 b = soft_buf12_res(levels, bed, q, smooth);
            soft_var = -b.x;
            rise = b.yz;
        }
    }
    if (((lens.rows.y <= 0.5f) && (lens.more.z > 0.0f)) && (dist < 20000.0f)) {
        float2 way_var = float2(0.0f);
        if (dist < 4000.0f) {
            way_var = soft_buf12_res(levels, bed, q, smooth).yz;
        }
        open_var = mix(open_buf7(levels, bed, q, level_, way_var), float2(1.0f), smoothstep(10000.0f, 20000.0f, dist));
    }
    if (!has_sheet) {
        ground = float4(0.32f, 0.27f, 0.19f, -deep);
    }
)"
R"(    if (far_var > 0.0f) {
        deep = mix(deep, -ground.w, far_var);
        float2 z = 3.5f / float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
        float around = float(0.0f);
        for (int i = 0, i_end11 = 4; i < i_end11; i++) {
            float2 to = float2(select(-1.0f, 1.0f, i < 2), select(-1.0f, 1.0f, (i & 1) == 0));
            around += shore_far(lens, depth, sheet, sheet_sampler, uv + z * to, -eye, dist);
        }
        soft_var = mix(soft_var, (-0.25f) * around, far_var);
    }
    float4 mark = float4(0.0f, 0.0f, 0.0f, 1.0f);
    if (lens.more.y > 0.0f) {
        mark = marks.sample(marks_sampler, uv, level(0.0f));
    }
    float still = 1.0f - smoothstep(0.0f, 0.35f, mark.x);
    S5_Slope slope = sloped_buf17(waves, moves, moves_sampler, slopes, slopes_sampler, q, max(deep, 60.0f * smoothstep(20.0f, 200.0f, pixel) + 0.02f), pixel, open_var.x);
    float4 surf_var = surf_buf14(waves, q, soft_var) * open_var.y;
    float2 lean_in = clamp(rise * surf_var.w, float2(-0.7f), float2(0.7f)) * smoothstep(3.0f, 0.6f, pixel) * (1.0f - far_var);
    float2 bent = (slope.seen - lean_in) * still;
    float2 rough = slope.rough * still;
    float fall = max(fwidth(deep), fwidth(soft_var));
    float calm = still * mix(1.0f, smoothstep(1.2f, 0.5f, fall * nu / pixel), far_var);
    float face = 0.12f * 8.98f * sqrt(waves[1].w * max(soft_var, 0.02f)) * max(nu, 0.05f) / pixel;
    float foam = (slope.foam + mix(0.1f * surf_var.z, surf_var.y, smoothstep(0.5f, 2.0f, face)) * smoothstep(6.0f, 1.5f, pixel)) * calm;
    float3 m = normalize(up - waves[0].xyz * bent.x - waves[1].xyz * bent.y);
    float behind = ground_far(lens, depth, uv, -eye);
    float3 ground_at = (-eye) * behind;
    float3 wall = cross(dfdx(ground_at), dfdy(ground_at));
    float gentle = smoothstep(0.72f, 0.88f, abs(dot(wall, up)) / max(length(wall), 1e-12f));
    float2 sand_at = place_buf1(waves, ground_at);
    float2 sand_dx = dfdx(sand_at);
    float2 sand_dy = dfdy(sand_at);
    float2 q_dx = dfdx(q);
    float2 q_dy = dfdy(q);
    float2 bent_dx = dfdx(bent) * 0.03f;
    float2 bent_dy = dfdy(bent) * 0.03f;
    float shore_width = fwidth(coast.height);
    float gap = behind - dist;
    float gap_width = fwidth(gap);
    float swell = dot(place_var.at - place_var.still, up);
    float d1 = max(deep, 0.0f);
    float3 down = refract(-eye, m, 0.75f);
    float steep = max(-dot(down, up), 0.25f);
    float4 bed_there = ground;
    if (((dist < 2600.0f) && has_sheet) && (!below)) {
        float2 u = seen_at(lens, place_var.at + down * min(max(d1 + swell, 0.0f) / steep, 60.0f));
        float2 e = min(u, 1.0f - u);
        float2 there = mix(uv, clamp(rows(lens, u), float2(0.002f), float2(0.998f)), smoothstep(0.002f, 0.05f, min(e.x, e.y)));
        bed_there = sheet_at(lens, depth, sheet, sheet_sampler, there);
        if (bed_there.w > swell) {
            bed_there = ground;
        }
    }
    float bed_depth = max(swell - bed_there.w, 0.0f);
    float bed_way = bed_depth / steep;
    float2 bed_at = place_buf1(waves, place_var.at + down * bed_way);
    float2 bed_step = fwidth(bed_at);
    if (below) {
        return S4_Seen{float4(from_below(lens, light, sky, sky_sampler, place_var, m, sqrt((rough.x + rough.y) * 0.5f) + 0.01f), 1.0f), float4(0.0f), 0.0f, 0.0f, m, 0.0f, 0.0f};
    }
    float share = float(0.0f);
    float fade = float(0.0f);
    float4 film = float4(0.0f);
    float wet = place_var.wet;
    if ((((has_sheet && (lens.more.z > 0.0f)) && (!coast.none)) && (corner_var.beach.x > 0.0f)) && (coast.height > (-0.17f))) {
        float2 g = sand_at;
        float wide = behind * lens.b.w;
        float l = level_of(g, wide);
        float2 slant = soft_buf12_res(levels, bed, g, min(max(l, 0.5f) + 1.0f, 5.0f)).yz;
        float h = mix(coast.height, height_buf11_res(levels, bed, g, l), 0.8f);
        S5_Swash swash_var = swash_buf10(waves, g, h, slant, beach_open_buf8(levels, bed, g, l, slant, h).y, wide);
        share = smoothstep(-0.17f, 0.03f, coast.height) * smoothstep(0.0f, 0.3f, corner_var.beach.x);
        float edge = max(length(slant) * wide * 2.0f, 0.004f);
        wet *= 1.0f - share * smoothstep(-edge, edge, coast.height - corner_var.beach.y);
        share *= corner_var.beach.z;
        if (share > 0.0f) {
            S4_Foam picture = foam_at(bubbles, bubbles_sampler, g - swash_var.slip + waves[19].xy * 12.0f, sand_dx, sand_dy, float2(0.0f), float2(0.0f), float2(0.0f));
            film = beach_buf4(lens, waves, light, sky, sky_sampler, picture, slant + bent * 0.12f * min(swash_var.film.x * 12.0f, 1.0f), swash_var.film, wide, eye, up, mu);
        }
        fade = smoothstep(8.5f, 5.0f, place_var.mesh_ * place_var.mesh_ * lens.b.w / max(lens.up.w, 0.3f)) * gentle;
    }
    if (share >= 1.0f) {
        return S4_Seen{float4(0.0f), film, 1.0f, fade, m, 0.0f, dist};
    }
    float cover = float(1.0f);
    if (has_sheet) {
        float w = clamp(shore_width * 0.6f, 0.02f, 30.0f);
        float edge = coast.height;
        if (dist > 30000.0f) {
            float2 z = 1.2f / float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
            for (int i = 0, i_end12 = 4; i < i_end12; i++) {
                float e = shore_at(lens, depth, sheet, uv + z * float2(select(-1.0f, 1.0f, i < 2), select(-1.0f, 1.0f, (i & 1) == 0)));
                if (e > (-60.5f)) {
                    edge = min(edge, e);
                }
            }
            w = clamp(w, 0.02f, 8.0f);
        }
        cover = mix(1.0f, smoothstep(w, -w, edge), smoothstep(500.0f, 2600.0f, dist));
        if (((dist < 500.0f) && (!coast.none)) && (int2(int(depth.get_width()), int(depth.get_height())).x >= int(lens.size_.x * 0.9f))) {
            float g = min(gap_width, pixel / max(dot(up, eye), 0.002f));
            cover *= mix(smoothstep(0.0f, max(g, 0.0001f), gap), 1.0f, smoothstep(300.0f, 500.0f, dist));
        }
        cover *= wet;
        if (cover <= 0.0f) {
            return S4_Seen{float4(0.0f), film, share, fade, m, 0.0f, dist};
        }
    }
    float spread = rough.x + rough.y + 1e-5f;
    float sg = sqrt(spread * 0.5f);
    float3 sun = light.sun;
    float3 ambient = light.sky + light.lamp;
    float shines = smoothstep(-0.02f, 0.02f, mu);
    float mv = dot(m, eye);
    float3 level_eye = eye - up * dot(eye, up);
    level_eye = level_eye / max(length(level_eye), 0.0001f);
    float3 w = normalize(m + level_eye * (spread * 0.5f / (max(mv, 0.0f) + sg * 0.8f + 0.0001f) + max(0.01f - mv, 0.0f) * 1.1f));
    float nv = clamp(dot(w, eye), 0.004f, 1.0f);
    float mirror = 0.02f + 0.98f * powr(1.0f - nv, 5.0f * exp((-2.69f) * sg)) / (1.0f + 22.7f * powr(sg, 1.5f));
    float3 r = reflect(-eye, w);
    r = normalize(r + up * max(0.0f, 0.01f - dot(r, up)) * 1.4f);
    float3 mirrored = sky_at(lens, sky, sky_sampler, r, up, clamp(log2(1.0f + sg * 28.0f), 0.0f, 4.0f));
    float a2 = spread + 3e-5f;
    float3 half_ = normalize(eye + lens.sun.xyz);
    float ch = max(dot(m, half_), 0.001f);
    float c2 = ch * ch;
    float lobe = exp((-(1.0f - c2)) / (c2 * a2)) / (3.14159f * a2 * c2 * c2);
    float ns = dot(m, lens.sun.xyz);
    float part = 0.02f + 0.98f * powr(1.0f - max(dot(eye, half_), 0.0f), 5.0f);
    float3 glitter = sun * min(part * lobe * step(0.0f, ns + sg * 2.0f) / (4.0f * max(nu, sg * 0.75f) * max(mu, sg * 0.75f) + 0.004f) * max(max(ns, 0.0f), sg * 0.35f), 24.0f) * shines;
    float3 day = sun * max(mu, 0.0f) * 0.95f + ambient;
    float3 k = float3(0.34f, 0.055f, 0.022f);
    float3 deep_colour = float3(0.0028f, 0.0125f, 0.0245f) * mix(float3(1.0f), float3(1.5f, 1.6f, 0.95f), smoothstep(120.0f, 8.0f, deep));
    float clear = float(1.0f);
    float crest = clamp((swell + 0.25f) * 1.1f, 0.0f, 1.6f) * waves[2].x;
    float3 thin = float3(0.004f, 0.034f, 0.026f) * crest * (powr(max(dot(-eye, normalize(lens.sun.xyz - up * mu + 0.0001f)), 0.0f), 3.0f) * 1.1f + 0.12f) * (1.0f - 0.6f * nv) * clear;
    float3 body = (deep_colour + float3(0.02f, 0.075f, 0.07f) * clamp(foam, 0.0f, 1.0f) * 0.45f) / 3.14159f * day + thin * (sun + ambient) / 3.14159f;
    float3 water = body;
    float skin = float(1.0f);
    if (((((lens.more.y > 0.0f) && (dist < 6000.0f)) && (ground.w > (-3000.0f))) && (ground.w < 4.0f)) && (mark.w < 0.5f)) {
        float3 to = refract(-eye, normalize(mix(m, up, mix(0.6f, 1.0f, smoothstep(20.0f, 400.0f, dist)))), 0.75f);
        float t = float(0.12f);
        float was = float(0.0f);
        float hit = float(-1.0f);
        float edge = float(1.0f);
        float4 s = float4(0.0f);
        int i = 0;
        while (i < 20) {
            float3 b = place_var.at + to * t;
            float2 u1 = seen_at(lens, b);
            if ((((u1.x < 0.0f) || (u1.y < 0.0f)) || (u1.x > 1.0f)) || (u1.y > 1.0f)) {
                break;
            }
            float2 u2 = rows(lens, u1);
            bool within = (marks.sample(marks_sampler, u2, level(0.0f)).w < 0.5f) && (length(b) > ground_far(lens, depth, u2, normalize(b)));
            if (within) {
                s = sheet_at(lens, depth, sheet, sheet_sampler, u2);
                hit = t;
                edge = min(min(u1.x, 1.0f - u1.x), min(u1.y, 1.0f - u1.y));
            }
            if ((i > 13) || (within && (i < 13))) {
                i = max(i, 13);
                if (within) {
                    t = (was + t) * 0.5f;
                } else {
                    was = t;
                    if (hit > 0.0f) {
                        t = (t + hit) * 0.5f;
                    }
                }
                if (hit < 0.0f) {
                    break;
                }
            } else {
                was = t;
                t *= 1.65f;
                if (t > 70.0f) {
                    break;
                }
            }
            i += 1;
        }
        float back = clamp(ground_far(lens, depth, uv, normalize(place_var.at)) - dist, 0.05f, 70.0f);
        float sure = float(0.0f);
        if (hit > 0.0f) {
            sure = smoothstep(0.0f, 0.08f, edge);
        }
        s = mix(ground, s, sure);
        hit = mix(back, hit, sure);
        float dv = max(swell - max(s.w, -80.0f), 0.0f);
        water = bed_light(s.xyz, day, toned) * 0.8f * exp((-(k + float3(0.0f, 0.006f, 0.016f))) * (dv * 1.1f + hit) - 0.02f * hit) * smoothstep(60.0f, 8.0f, hit) + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * max(dv, hit * 0.5f)));
    } else if ((deep < 90.0f) || (ground.w > (-90.0f))) {
        float3 lit = float3(0.32f, 0.27f, 0.19f) / 3.14159f * day;
        if (ground.w >= (-3000.0f)) {
            lit = bed_light(ground.xyz, day, toned);
        }
        water = lit * exp((-k) * 2.1f * d1) + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * d1));
        float near = smoothstep(2600.0f, 1200.0f, dist) * lens.more.x;
        if (near > 0.0f) {
            float dv = bed_depth;
            if (bed_there.w < (-3000.0f)) {
                near = 0.0f;
            }
            float dm = max(d1 + swell, 0.0f);
            near *= smoothstep(3.0f, 1.6f, dv / (dm + 0.4f)) * max(smoothstep(0.02f, 0.2f, dv / (dm + 0.05f)), smoothstep(0.6f, 0.2f, dm));
            float foot = clamp(max(bed_step.x, bed_step.y) * 0.7f, (dist + bed_way) * lens.b.w * 0.5f / max(nu, 0.08f), 1.0f);
            float net = float(1.0f);
            if ((dv > 0.02f) && (foot < 0.35f)) {
                float gathered = caustic_buf3(waves, slopes, slopes_sampler, bed_at + place_buf1(waves, lens.sun.xyz) * dv * 0.75f, dv, foot);
                net = mix(1.0f, gathered, smoothstep(0.35f, 0.06f, foot) * smoothstep(0.0f, 0.25f, dv) * exp((-dv) * 0.06f) * smoothstep(0.02f, 0.2f, mu));
            }
            skin = mix(1.0f, smoothstep(0.0f, 0.03f + pixel * 0.5f, dv), near);
            foam += smoothstep(0.1f, 0.015f, dv) * surf_var.z * 0.55f * near * (1.0f - smoothstep(0.45f, 0.25f, deep) * smoothstep(0.01f, 0.05f, reach_buf0_res(waves, length(rise), open_var.y)));
)"
R"(            float3 bed_seen = bed_light(bed_there.xyz, day, toned) * net * mix(1.0f, 0.62f, smoothstep(0.0f, 0.05f, dv)) * exp((-k) * dv * 1.1f - (k + 0.02f) * bed_way);
            water = mix(water, bed_seen + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * dv)), near);
        }
    }
    float3 l = water * (1.0f - mirror) + (mirrored * mirror + glitter) * mix(0.35f, 1.0f, skin);
    float much = min(max(foam, 0.0f), mix(0.86f, 1.0f, smoothstep(0.01f, 0.2f, pixel)));
    if (much > 0.004f) {
        float2 c = covered(foam_at(bubbles, bubbles_sampler, q + waves[19].xy * 12.0f, q_dx, q_dy, bent * 0.03f, bent_dx, bent_dy), much, pixel);
        float3 n = normalize(mix(up, m, 1.3f));
        l = mix(l, float3(0.62f, 0.64f, 0.65f) * c.y * (sun * max(dot(n, lens.sun.xyz) * 0.72f + 0.28f, 0.0f) * shines + ambient) / 3.14159f, c.x * 0.94f);
    }
    l = mix(l, float3(0.62f, 0.68f, 0.72f) * day / 3.14159f, mark.x * smoothstep(0.5f, 4.0f, pixel));
    float radius = lens.a.w;
    float sag = float(0.0f);
    if (radius < 500000000.0f) {
        sag = (radius - length(lens.up.xyz * (lens.up.w + radius) + place_var.still)) / max(dot(up, eye), 0.12f) * smoothstep(20000.0f, 100000.0f, dist);
    }
    return S4_Seen{float4(l, cover), film, share, fade, m, clamp(1.0f / spread, 12.0f, 400.0f), max(dist - sag, dist * 0.5f)};
}

fragment float4 fs_main(S4_Corner corner_var [[stage_in]], constant S2_Lens& lens [[buffer(1)]], constant float4* waves [[buffer(2)]], constant Air& air [[buffer(3)]], constant float4* levels [[buffer(4)]], texture2d_array<float> moves [[texture(0)]], sampler moves_sampler [[sampler(0)]], texture2d_array<float> slopes [[texture(1)]], sampler slopes_sampler [[sampler(1)]], texture2d<float> bed [[texture(2)]], texture2d<float> sky [[texture(3)]], sampler sky_sampler [[sampler(3)]], texture2d<float> bubbles [[texture(4)]], sampler bubbles_sampler [[sampler(4)]], texture2d<float> depth [[texture(5)]], texture2d<float> sheet [[texture(6)]], sampler sheet_sampler [[sampler(6)]], texture2d<float> marks [[texture(7)]], sampler marks_sampler [[sampler(7)]]) {
    S4_Place place_var = under(lens, corner_var, depth);
    S4_Light light = S4_Light{sun_light(air), sky_light(air), float3(0.0f)};
    S4_Seen seen = surface_buf18(lens, waves, levels, moves, moves_sampler, slopes, slopes_sampler, bed, sky, sky_sampler, bubbles, bubbles_sampler, depth, sheet, sheet_sampler, marks, marks_sampler, corner_var, place_var, light, air.sky.w > 0.5f);
    float4 shown = finished(seen, kept(air, through(air, seen.light.xyz, seen.air)), kept(air, through(air, seen.beach.xyz, place_var.dist)));
    if ((seen.light.w <= 0.0f) && (shown.w <= 0.002f)) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    return shown;
}

inline __attribute__((always_inline)) float2 place_buf0(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

inline __attribute__((always_inline)) float2 sheet_uv_buf1(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float caustic_buf2(constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float dw, float foot) {
    float bend = 0.25f * min(dw, 40.0f) * waves[2].x;
    float wide = max(foot, dw * 0.03f);
    float2 lod = float2(log2(max(wide * waves[5].z, 1.0f)), log2(max(wide * waves[6].z, 1.0f)));
    float2 c = q;
    for (int pass = 0, pass_end13 = 3; pass < pass_end13; pass++) {
        c = q + bend * (slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, 2), uint(2), level(lod.x)).xy + slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, 3), uint(3), level(lod.y)).xy);
    }
    float2 east = float2(1.0f, 0.0f);
    float2 north = float2(0.0f, 1.0f);
    for (int band = 2, band_end14 = 4; band < band_end14; band++) {
        float l = select(lod.y, lod.x, band == 2);
        float e = select(9.31f, 58.7f, band == 2) / 170.0f * exp2(l);
        float2 at = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, band), uint(band), level(l)).xy;
        float2 b = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c + float2(e, 0.0f), band), uint(band), level(l)).xy;
        float2 d = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c + float2(0.0f, e), band), uint(band), level(l)).xy;
        east = east - (b - at) * (bend / e);
        north = north - (d - at) * (bend / e);
    }
    return 0.42f + 0.62f * min(1.0f / (max(foot * 2.0f, 0.0f) + abs(east.x * north.y - east.y * north.x) + 0.13f), 4.0f);
}

inline __attribute__((always_inline)) float3 left_buf3(S2_Lens lens, constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, texture2d<float> depth, float2 uv) {
    float3 d = ray(lens, uv);
    float t = min(ground_far(lens, depth, rows(lens, uv), d), 10000.0f);
    float3 p = d * t;
    float3 up = lens.up.xyz;
    float z = max(lens.down.w - dot(p, up), 0.0f);
    float foot = t * lens.b.w;
    float3 s = sun_under(lens, up);
    float3 n = cross(dfdx(p), dfdy(p));
    n = n * (select(1.0f, -1.0f, dot(n, d) > 0.0f) / max(length(n), 1e-9f));
    float net = float(1.0f);
    if (((z > 0.05f) && (z < 60.0f)) && (t < 200.0f)) {
        float gathered = caustic_buf2(waves, slopes, slopes_sampler, place_buf0(waves, p + s * (z / max(dot(s, up), 0.35f))), z, foot);
        net = mix(1.0f, gathered, smoothstep(0.0f, 0.4f, z) * exp((-z) * (0.03f + 0.15f * lens.lost.y)) * smoothstep(0.6f, 0.15f, foot) * smoothstep(0.02f, 0.2f, lens.sun.w) * smoothstep(-0.2f, 0.3f, dot(n, up)) * smoothstep(0.0f, 0.25f, dot(n, s)));
    }
    return exp((-lens.lost.xyz) * t - lens.down.xyz * z) * net;
}

inline __attribute__((always_inline)) float3 sky_way(float2 uv) {
    float turn = uv.x * 3.1415927f;
    float high = uv.y * uv.y * 1.5707963f;
    return float3(cos(high) * cos(turn), sin(high), cos(high) * sin(turn));
}

inline __attribute__((always_inline)) float3 sky_star(float mu) {
    return float3(sqrt(max(0.0f, 1.0f - mu * mu)), mu, 0.0f);
}
#endif
)");

} // namespace surface

namespace dim {

inline constexpr const char* kVertex = R"(
struct S2_Lens {
    mat4x4 clip;
    vec4 wide;
    vec4 x;
    vec4 y;
    vec4 z;
    vec4 depth;
    vec4 up;
    vec4 a;
    vec4 b;
    vec4 sun;
    vec4 grid;
    vec4 size;
    vec4 down;
    vec4 lost;
    vec4 more;
    vec4 rows;
    vec4 tint;
};
struct S4_Place {
    vec3 at;
    vec3 still;
    vec3 eye;
    vec3 up;
    vec2 uv;
    float mesh;
    float wet;
    float dist;
    float mu;
};
struct S2_Far {
    vec4 sheet;
    float shore;
};
struct S4_Shore {
    vec4 sheet;
    float height;
    vec3 under;
    bool none;
};
struct Corner {
    vec4 position;
    vec2 uv;
};
smooth out vec2 _vs2fs_location0;

float back_at(highp sampler2D depth, ivec2 i_1, ivec2 last) {
    vec4 _e7 = texelFetch(depth, min(max(i_1, ivec2(0)), last), 0);
    return (1.0 - _e7.x);
}

float far(S2_Lens lens_1, float back, float along_var) {
    if ((back <= 0.0)) {
        return 1e30;
    }
    float d_6_ = ((lens_1.depth.x / (back + lens_1.depth.y)) / along_var);
    return (d_6_ * lens_1.depth.w);
}

float along(S2_Lens lens_2, vec3 d_2) {
    return max(-(dot(d_2, lens_2.z.xyz)), 0.0001);
}

float ground_far(S2_Lens lens_3, highp sampler2D depth_1, vec2 uv, vec3 d_3) {
    float b = 0.0;
    ivec2 z_2 = ivec2(uvec2(textureSize(depth_1, 0).xy));
    vec2 at_4 = ((uv * vec2(vec2(z_2))) - vec2(0.5));
    vec2 f_2 = floor(at_4);
    vec2 q_29 = (at_4 - f_2);
    ivec2 i_9 = ivec2(ivec2(f_2));
    float _e19 = back_at(depth_1, i_9, (z_2 - ivec2(1)));
    float _e27 = back_at(depth_1, (i_9 + ivec2(1, 0)), (z_2 - ivec2(1)));
    float _e35 = back_at(depth_1, (i_9 + ivec2(0, 1)), (z_2 - ivec2(1)));
    float _e43 = back_at(depth_1, (i_9 + ivec2(1, 1)), (z_2 - ivec2(1)));
    vec4 h_8 = vec4(_e19, _e27, _e35, _e43);
    float low = min(min(h_8.x, h_8.y), min(h_8.z, h_8.w));
    float high_1 = max(max(h_8.x, h_8.y), max(h_8.z, h_8.w));
    b = mix(mix(h_8.x, h_8.y, q_29.x), mix(h_8.z, h_8.w, q_29.x), q_29.y);
    if ((high_1 > (low * 1.15))) {
        b = ((q_29.y < 0.5) ? ((q_29.x < 0.5) ? h_8.x : h_8.y) : ((q_29.x < 0.5) ? h_8.z : h_8.w));
    }
    float _e89 = b;
    float _e90 = along(lens_3, d_3);
    float _e91 = far(lens_3, _e89, _e90);
    return _e91;
}

vec3 ray(S2_Lens lens_5, vec2 uv_1) {
    vec2 s_4 = ((((uv_1 * 2.0) - vec2(1.0)) - lens_5.wide.zw) * lens_5.wide.xy);
    return normalize((((lens_5.x.xyz * s_4.x) + (lens_5.y.xyz * s_4.y)) - lens_5.z.xyz));
}

vec2 rows(S2_Lens lens_6, vec2 uv_2) {
    return ((lens_6.rows.x > 0.5) ? vec2(uv_2.x, (1.0 - uv_2.y)) : uv_2);
}

float depth_height(S2_Lens lens_7, highp sampler2D depth_3, ivec2 at_2) {
    ivec2 z_3 = ivec2(uvec2(textureSize(depth_3, 0).xy));
    ivec2 i_10 = min(max(at_2, ivec2(0)), (z_3 - ivec2(1)));
    vec2 _e19 = rows(lens_7, ((vec2(vec2(i_10)) + vec2(0.5)) / vec2(vec2(z_3))));
    vec3 _e20 = ray(lens_7, _e19);
    vec4 _e22 = texelFetch(depth_3, i_10, 0);
    float back_2 = (1.0 - _e22.x);
    if ((back_2 <= 1e-7)) {
        return 60000.0;
    }
    float _e29 = along(lens_7, _e20);
    float _e30 = far(lens_7, back_2, _e29);
    float c_7 = (dot(_e20, lens_7.up.xyz) * _e30);
    return ((lens_7.up.w + c_7) + (((_e30 * _e30) - (c_7 * c_7)) / (2.0 * lens_7.a.w)));
}

vec4 sheet_at(S2_Lens lens_8, highp sampler2D depth_4, highp sampler2D sheet_1, vec2 uv_3) {
    vec4 s_5 = textureLod(sheet_1, vec2(uv_3), 0.0);
    {
        float _e15 = depth_height(lens_8, depth_4, ivec2(ivec2((uv_3 * vec2(vec2(ivec2(uvec2(textureSize(depth_4, 0).xy))))))));
        return vec4(s_5.xyz, _e15);
    }
}

bool tells(S2_Lens lens_9, highp sampler2D depth_5, vec2 uv_4, float h_2, vec3 d_4, float dist) {
    if ((h_2 > 50000.0)) {
        return false;
    }
    if (((h_2 < -90.0) || (dist > 200000.0))) {
        return true;
    }
    ivec2 z_4 = ivec2(uvec2(textureSize(depth_5, 0).xy));
    float steep = max(-(dot(d_4, normalize(((lens_9.up.xyz * (lens_9.up.w + lens_9.a.w)) + (d_4 * dist))))), 0.002);
    float _e40 = back_at(depth_5, ivec2(ivec2((uv_4 * vec2(vec2(z_4))))), (z_4 - ivec2(1)));
    float _e41 = along(lens_9, d_4);
    float _e42 = far(lens_9, _e40, _e41);
    if (((h_2 > 0.0) && (_e42 < (dist * ((h_2 > 4.0) ? 0.985 : 0.85))))) {
        return false;
    }
    return (_e42 < ((dist * 1.05) + ((max(-(h_2), 0.0) * 1.3) / steep)));
}

vec4 corners(highp sampler2D depth_6, highp sampler2D sheet_2, vec2 uv_5) {
    ivec2 z = ivec2(0);
    z = ivec2(uvec2(textureSize(sheet_2, 0).xy));
    {
        z = ivec2(uvec2(textureSize(depth_6, 0).xy));
    }
    ivec2 _e8 = z;
    vec2 at_5 = ((uv_5 * vec2(vec2(_e8))) - vec2(0.5));
    return vec4(floor(at_5), (at_5 - floor(at_5)));
}

float corner_height(S2_Lens lens_10, highp sampler2D depth_7, ivec2 i_2) {
    {
        float _e4 = depth_height(lens_10, depth_7, i_2);
        return _e4;
    }
}

float shore_mix(vec4 h_3, vec2 q_12) {
    vec4 w_3 = (vec4(((1.0 - q_12.x) * (1.0 - q_12.y)), (q_12.x * (1.0 - q_12.y)), ((1.0 - q_12.x) * q_12.y), (q_12.x * q_12.y)) * (vec4(1.0) - step(vec4(50000.0), h_3)));
    float n_1 = (((w_3.x + w_3.y) + w_3.z) + w_3.w);
    if ((n_1 < 0.001)) {
        return -61.0;
    }
    return (dot(clamp(h_3, vec4(-60.0), vec4(60.0)), w_3) / n_1);
}

float shore_at(S2_Lens lens_11, highp sampler2D depth_8, highp sampler2D sheet_4, vec2 uv_6) {
    vec4 _e4 = corners(depth_8, sheet_4, uv_6);
    ivec2 i_11 = ivec2(ivec2(_e4.xy));
    float _e8 = corner_height(lens_11, depth_8, i_11);
    float _e13 = corner_height(lens_11, depth_8, (i_11 + ivec2(1, 0)));
    float _e18 = corner_height(lens_11, depth_8, (i_11 + ivec2(0, 1)));
    float _e23 = corner_height(lens_11, depth_8, (i_11 + ivec2(1, 1)));
    vec4 h_9 = vec4(_e8, _e13, _e18, _e23);
    float _e26 = shore_mix(h_9, _e4.zw);
    return _e26;
}

S2_Far sheet_far(S2_Lens lens_12, highp sampler2D depth_9, highp sampler2D sheet_5, vec2 uv_7, vec3 d_5, float dist_1) {
    vec4 s = vec4(0.0);
    {
        vec4 _e7 = sheet_at(lens_12, depth_9, sheet_5, uv_7);
        s = _e7;
        float _e10 = s.w;
        bool _e11 = tells(lens_12, depth_9, uv_7, _e10, d_5, dist_1);
        if (_e11) {
            vec4 _e12 = s;
            float _e13 = shore_at(lens_12, depth_9, sheet_5, uv_7);
            return S2_Far(_e12, _e13);
        }
        return S2_Far(vec4(0.0, 0.0, 0.0, 60000.0), -61.0);
    }
}

bool land_before(S2_Lens lens_13, highp sampler2D depth_10, vec2 uv_8, vec3 d_6, float dist_2) {
    ivec2 z_5 = ivec2(uvec2(textureSize(depth_10, 0).xy));
    float _e15 = back_at(depth_10, ivec2(ivec2((uv_8 * vec2(vec2(z_5))))), (z_5 - ivec2(1)));
    float _e16 = along(lens_13, d_6);
    float _e17 = far(lens_13, _e15, _e16);
    return (_e17 < (dist_2 * 0.85));
}

vec2 seen_at(S2_Lens lens_14, vec3 p_2) {
    return (((((vec2(dot(p_2, lens_14.x.xyz), dot(p_2, lens_14.y.xyz)) / vec2(max(-(dot(p_2, lens_14.z.xyz)), 0.001))) / lens_14.wide.xy) + lens_14.wide.zw) * 0.5) + vec2(0.5));
}

vec3 bed_under(S2_Lens lens_15, highp sampler2D depth_11, highp sampler2D sheet_6, vec3 p_3, vec3 up, float height_var, vec2 uv_9) {
    vec2 r = vec2(0.0);
    float inside = 0.0;
    vec3 b_1 = vec3(0.0);
    float h_4 = 0.0;
    int pass = 0;
    r = uv_9;
    b_1 = p_3;
    h_4 = ((height_var > 50000.0) ? -60.0 : min(height_var, -0.5));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e60 = pass;
            pass = (_e60 + 1);
        }
        loop_init_1 = false;
        int _e22 = pass;
        if ((_e22 < 3)) {
        } else {
            break;
        }
        {
            float _e24 = h_4;
            b_1 = (p_3 + (up * _e24));
            vec3 _e27 = b_1;
            vec2 _e28 = seen_at(lens_15, _e27);
            vec2 e = min(_e28, (vec2(1.0) - _e28));
            inside = smoothstep(0.002, 0.05, min(e.x, e.y));
            float _e39 = inside;
            if ((_e39 <= 0.0)) {
                return vec3(uv_9, 0.0);
            }
            vec2 _e44 = rows(lens_15, _e28);
            r = clamp(_e44, vec2(0.002), vec2(0.998));
            vec2 _e50 = r;
            vec4 _e51 = sheet_at(lens_15, depth_11, sheet_6, _e50);
            float a = _e51.w;
            if ((a > -0.02)) {
                return vec3(uv_9, 0.0);
            }
            h_4 = max(a, -9000.0);
        }
    }
    vec2 _e62 = r;
    float _e63 = inside;
    vec2 _e64 = r;
    vec3 _e65 = b_1;
    float _e67 = ground_far(lens_15, depth_11, _e64, normalize(_e65));
    vec3 _e68 = b_1;
    return vec3(_e62, (_e63 * smoothstep(0.35, 0.15, abs(((_e67 / length(_e68)) - 1.0)))));
}

S4_Shore shore(S2_Lens lens_16, highp sampler2D depth_12, highp sampler2D sheet_7, S4_Place place_var) {
    vec4 s_1 = vec4(0.0);
    float h_5 = -60.0;
    vec3 below = vec3(0.0);
    bool local = false;
    bool local_1 = false;
    below = vec3(place_var.uv, 0.0);
    if ((lens_16.more.x > 0.0)) {
        if ((place_var.dist > 80.0)) {
            S2_Far _e25 = sheet_far(lens_16, depth_12, sheet_7, place_var.uv, -(place_var.eye), place_var.dist);
            s_1 = _e25.sheet;
            h_5 = _e25.shore;
            float _e29 = shore_at(lens_16, depth_12, sheet_7, place_var.uv);
            if ((_e29 > 0.0)) {
                local = (ivec2(uvec2(textureSize(depth_12, 0).xy)).x >= int((lens_16.size.x * 0.9)));
            } else {
                local = false;
            }
            bool _e44 = local;
            if (_e44) {
                bool _e51 = land_before(lens_16, depth_12, place_var.uv, -(place_var.eye), place_var.dist);
                local_1 = _e51;
            } else {
                local_1 = false;
            }
            bool _e53 = local_1;
            if (_e53) {
                s_1.w = _e29;
                h_5 = _e29;
            }
        } else {
            vec4 _e56 = sheet_at(lens_16, depth_12, sheet_7, place_var.uv);
            s_1 = _e56;
            float _e58 = shore_at(lens_16, depth_12, sheet_7, place_var.uv);
            h_5 = _e58;
        }
        if ((place_var.dist > 200.0)) {
            float _e65 = s_1.w;
            vec3 _e67 = bed_under(lens_16, depth_12, sheet_7, place_var.still, place_var.up, _e65, place_var.uv);
            below = _e67;
            float _e69 = below.z;
            below.z = (_e69 * smoothstep(200.0, 500.0, place_var.dist));
            float _e76 = below.z;
            if ((_e76 > 0.0)) {
                vec3 _e79 = below;
                vec4 _e81 = sheet_at(lens_16, depth_12, sheet_7, _e79.xy);
                float _e83 = s_1.w;
                if ((_e83 > 50000.0)) {
                    s_1 = _e81;
                } else {
                    vec4 _e86 = s_1;
                    float _e88 = below.z;
                    s_1 = mix(_e86, _e81, _e88);
                }
            }
        }
    }
    float _e91 = s_1.w;
    bool none = (_e91 > 50000.0);
    if (none) {
        s_1 = vec4(0.0, 0.0, 0.0, -4000.0);
    }
    vec4 _e99 = s_1;
    float _e100 = h_5;
    vec3 _e101 = below;
    return S4_Shore(_e99, _e100, _e101, none);
}

void main() {
    uint i_in = uint(gl_VertexID);
    int i_12 = int(i_in);
    vec2 uv_12 = vec2(float(((i_12 << 1u) & 2)), float((i_12 & 2)));
    Corner _tmp_return = Corner(vec4(((uv_12 * 2.0) - vec2(1.0)), 0.0, 1.0), uv_12);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    return;
}
)";

inline constexpr const char* kFragment = R"(
#if NEMI_HDR
struct S2_Lens {
    mat4x4 clip;
    vec4 wide;
    vec4 x;
    vec4 y;
    vec4 z;
    vec4 depth;
    vec4 up;
    vec4 a;
    vec4 b;
    vec4 sun;
    vec4 grid;
    vec4 size;
    vec4 down;
    vec4 lost;
    vec4 more;
    vec4 rows;
    vec4 tint;
};
struct S4_Corner {
    vec4 position;
    vec3 still;
    vec3 moved;
    vec3 beach;
};
struct S4_Place {
    vec3 at;
    vec3 still;
    vec3 eye;
    vec3 up;
    vec2 uv;
    float mesh;
    float wet;
    float dist;
    float mu;
};
struct S2_Far {
    vec4 sheet;
    float shore;
};
struct S4_Shore {
    vec4 sheet;
    float height;
    vec3 under;
    bool none;
};
struct Corner {
    vec4 position;
    vec2 uv;
};
layout(std140) uniform U0 { S2_Lens u0; };

layout(std140) uniform U1 { vec4 u1[29]; };

uniform highp sampler2DArray tex1;

uniform highp sampler2D tex5;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

float back_at(highp sampler2D depth, ivec2 i_1, ivec2 last) {
    vec4 _e7 = texelFetch(depth, min(max(i_1, ivec2(0)), last), 0);
    return (1.0 - _e7.x);
}

float far(S2_Lens lens_1, float back, float along_var) {
    if ((back <= 0.0)) {
        return 1e30;
    }
    float d_6_ = ((lens_1.depth.x / (back + lens_1.depth.y)) / along_var);
    return (d_6_ * lens_1.depth.w);
}

float along(S2_Lens lens_2, vec3 d_2) {
    return max(-(dot(d_2, lens_2.z.xyz)), 0.0001);
}

float ground_far(S2_Lens lens_3, highp sampler2D depth_1, vec2 uv, vec3 d_3) {
    float b = 0.0;
    ivec2 z_2 = ivec2(uvec2(textureSize(depth_1, 0).xy));
    vec2 at_4 = ((uv * vec2(vec2(z_2))) - vec2(0.5));
    vec2 f_2 = floor(at_4);
    vec2 q_29 = (at_4 - f_2);
    ivec2 i_9 = ivec2(ivec2(f_2));
    float _e19 = back_at(depth_1, i_9, (z_2 - ivec2(1)));
    float _e27 = back_at(depth_1, (i_9 + ivec2(1, 0)), (z_2 - ivec2(1)));
    float _e35 = back_at(depth_1, (i_9 + ivec2(0, 1)), (z_2 - ivec2(1)));
    float _e43 = back_at(depth_1, (i_9 + ivec2(1, 1)), (z_2 - ivec2(1)));
    vec4 h_8 = vec4(_e19, _e27, _e35, _e43);
    float low = min(min(h_8.x, h_8.y), min(h_8.z, h_8.w));
    float high_1 = max(max(h_8.x, h_8.y), max(h_8.z, h_8.w));
    b = mix(mix(h_8.x, h_8.y, q_29.x), mix(h_8.z, h_8.w, q_29.x), q_29.y);
    if ((high_1 > (low * 1.15))) {
        b = ((q_29.y < 0.5) ? ((q_29.x < 0.5) ? h_8.x : h_8.y) : ((q_29.x < 0.5) ? h_8.z : h_8.w));
    }
    float _e89 = b;
    float _e90 = along(lens_3, d_3);
    float _e91 = far(lens_3, _e89, _e90);
    return _e91;
}

S4_Place under(S2_Lens lens_4, S4_Corner corner_var_3, highp sampler2D depth_2) {
    vec3 at_1 = vec3(0.0);
    vec3 still = vec3(0.0);
    float wet = 1.0;
    vec3 up_5 = normalize(((lens_4.up.xyz * (lens_4.up.w + lens_4.a.w)) + corner_var_3.still));
    vec3 eye_1 = -(normalize(corner_var_3.moved));
    vec2 uv_12 = (corner_var_3.position.xy / lens_4.size.xy);
    float mesh = length(corner_var_3.moved);
    float flat_ = dot(up_5, eye_1);
    float sea = (max((lens_4.up.w - corner_var_3.beach.y), 0.01) / max(flat_, 0.002));
    float _e36 = ground_far(lens_4, depth_2, uv_12, -(eye_1));
    float over = (sea - _e36);
    float _e38 = fwidth(over);
    float w_3 = clamp(_e38, 0.002, 1.0);
    at_1 = corner_var_3.moved;
    still = corner_var_3.still;
    if (((corner_var_3.beach.x > 0.0) && (lens_4.lost.w < 0.5))) {
        float s_4 = smoothstep(1.0, 1.9, corner_var_3.beach.x);
        float t_4 = min(sea, _e36);
        wet = (1.0 - (s_4 * smoothstep(-(w_3), w_3, ((flat_ < 0.002) ? 1000.0 : over))));
        if ((t_4 > mesh)) {
            at_1 = (-(eye_1) * mix(mesh, t_4, s_4));
            still = mix(corner_var_3.still, (-(eye_1) * t_4), s_4);
        }
    }
    vec3 _e80 = at_1;
    vec3 _e81 = still;
    float _e82 = wet;
    vec3 _e83 = at_1;
    return S4_Place(_e80, _e81, eye_1, up_5, uv_12, mesh, _e82, length(_e83), dot(up_5, lens_4.sun.xyz));
}

vec3 ray(S2_Lens lens_5, vec2 uv_1) {
    vec2 s_5 = ((((uv_1 * 2.0) - vec2(1.0)) - lens_5.wide.zw) * lens_5.wide.xy);
    return normalize((((lens_5.x.xyz * s_5.x) + (lens_5.y.xyz * s_5.y)) - lens_5.z.xyz));
}

vec2 rows(S2_Lens lens_6, vec2 uv_2) {
    return ((lens_6.rows.x > 0.5) ? vec2(uv_2.x, (1.0 - uv_2.y)) : uv_2);
}

float depth_height(S2_Lens lens_7, highp sampler2D depth_3, ivec2 at_2) {
    ivec2 z_3 = ivec2(uvec2(textureSize(depth_3, 0).xy));
    ivec2 i_10 = min(max(at_2, ivec2(0)), (z_3 - ivec2(1)));
    vec2 _e19 = rows(lens_7, ((vec2(vec2(i_10)) + vec2(0.5)) / vec2(vec2(z_3))));
    vec3 _e20 = ray(lens_7, _e19);
    vec4 _e22 = texelFetch(depth_3, i_10, 0);
    float back_2 = (1.0 - _e22.x);
    if ((back_2 <= 1e-7)) {
        return 60000.0;
    }
    float _e29 = along(lens_7, _e20);
    float _e30 = far(lens_7, back_2, _e29);
    float c_7 = (dot(_e20, lens_7.up.xyz) * _e30);
    return ((lens_7.up.w + c_7) + (((_e30 * _e30) - (c_7 * c_7)) / (2.0 * lens_7.a.w)));
}

vec4 sheet_at(S2_Lens lens_8, highp sampler2D depth_4, highp sampler2D sheet_1, vec2 uv_3) {
    vec4 s_6 = textureLod(sheet_1, vec2(uv_3), 0.0);
    {
        float _e15 = depth_height(lens_8, depth_4, ivec2(ivec2((uv_3 * vec2(vec2(ivec2(uvec2(textureSize(depth_4, 0).xy))))))));
        return vec4(s_6.xyz, _e15);
    }
}

bool tells(S2_Lens lens_9, highp sampler2D depth_5, vec2 uv_4, float h_2, vec3 d_4, float dist) {
    if ((h_2 > 50000.0)) {
        return false;
    }
    if (((h_2 < -90.0) || (dist > 200000.0))) {
        return true;
    }
    ivec2 z_4 = ivec2(uvec2(textureSize(depth_5, 0).xy));
    float steep = max(-(dot(d_4, normalize(((lens_9.up.xyz * (lens_9.up.w + lens_9.a.w)) + (d_4 * dist))))), 0.002);
    float _e40 = back_at(depth_5, ivec2(ivec2((uv_4 * vec2(vec2(z_4))))), (z_4 - ivec2(1)));
    float _e41 = along(lens_9, d_4);
    float _e42 = far(lens_9, _e40, _e41);
    if (((h_2 > 0.0) && (_e42 < (dist * ((h_2 > 4.0) ? 0.985 : 0.85))))) {
        return false;
    }
    return (_e42 < ((dist * 1.05) + ((max(-(h_2), 0.0) * 1.3) / steep)));
}

vec4 corners(highp sampler2D depth_6, highp sampler2D sheet_2, vec2 uv_5) {
    ivec2 z = ivec2(0);
    z = ivec2(uvec2(textureSize(sheet_2, 0).xy));
    {
        z = ivec2(uvec2(textureSize(depth_6, 0).xy));
    }
    ivec2 _e8 = z;
    vec2 at_5 = ((uv_5 * vec2(vec2(_e8))) - vec2(0.5));
    return vec4(floor(at_5), (at_5 - floor(at_5)));
}

float corner_height(S2_Lens lens_10, highp sampler2D depth_7, ivec2 i_2) {
    {
        float _e4 = depth_height(lens_10, depth_7, i_2);
        return _e4;
    }
}

float shore_mix(vec4 h_3, vec2 q_12) {
    vec4 w_4 = (vec4(((1.0 - q_12.x) * (1.0 - q_12.y)), (q_12.x * (1.0 - q_12.y)), ((1.0 - q_12.x) * q_12.y), (q_12.x * q_12.y)) * (vec4(1.0) - step(vec4(50000.0), h_3)));
    float n_1 = (((w_4.x + w_4.y) + w_4.z) + w_4.w);
    if ((n_1 < 0.001)) {
        return -61.0;
    }
    return (dot(clamp(h_3, vec4(-60.0), vec4(60.0)), w_4) / n_1);
}

float shore_at(S2_Lens lens_11, highp sampler2D depth_8, highp sampler2D sheet_4, vec2 uv_6) {
    vec4 _e4 = corners(depth_8, sheet_4, uv_6);
    ivec2 i_11 = ivec2(ivec2(_e4.xy));
    float _e8 = corner_height(lens_11, depth_8, i_11);
    float _e13 = corner_height(lens_11, depth_8, (i_11 + ivec2(1, 0)));
    float _e18 = corner_height(lens_11, depth_8, (i_11 + ivec2(0, 1)));
    float _e23 = corner_height(lens_11, depth_8, (i_11 + ivec2(1, 1)));
    vec4 h_9 = vec4(_e8, _e13, _e18, _e23);
    float _e26 = shore_mix(h_9, _e4.zw);
    return _e26;
}

S2_Far sheet_far(S2_Lens lens_12, highp sampler2D depth_9, highp sampler2D sheet_5, vec2 uv_7, vec3 d_5, float dist_1) {
    vec4 s = vec4(0.0);
    {
        vec4 _e7 = sheet_at(lens_12, depth_9, sheet_5, uv_7);
        s = _e7;
        float _e10 = s.w;
        bool _e11 = tells(lens_12, depth_9, uv_7, _e10, d_5, dist_1);
        if (_e11) {
            vec4 _e12 = s;
            float _e13 = shore_at(lens_12, depth_9, sheet_5, uv_7);
            return S2_Far(_e12, _e13);
        }
        return S2_Far(vec4(0.0, 0.0, 0.0, 60000.0), -61.0);
    }
}

bool land_before(S2_Lens lens_13, highp sampler2D depth_10, vec2 uv_8, vec3 d_6, float dist_2) {
    ivec2 z_5 = ivec2(uvec2(textureSize(depth_10, 0).xy));
    float _e15 = back_at(depth_10, ivec2(ivec2((uv_8 * vec2(vec2(z_5))))), (z_5 - ivec2(1)));
    float _e16 = along(lens_13, d_6);
    float _e17 = far(lens_13, _e15, _e16);
    return (_e17 < (dist_2 * 0.85));
}

vec2 seen_at(S2_Lens lens_14, vec3 p_2) {
    return (((((vec2(dot(p_2, lens_14.x.xyz), dot(p_2, lens_14.y.xyz)) / vec2(max(-(dot(p_2, lens_14.z.xyz)), 0.001))) / lens_14.wide.xy) + lens_14.wide.zw) * 0.5) + vec2(0.5));
}

vec3 bed_under(S2_Lens lens_15, highp sampler2D depth_11, highp sampler2D sheet_6, vec3 p_3, vec3 up, float height_var, vec2 uv_9) {
    vec2 r = vec2(0.0);
    float inside = 0.0;
    vec3 b_1 = vec3(0.0);
    float h_4 = 0.0;
    int pass = 0;
    r = uv_9;
    b_1 = p_3;
    h_4 = ((height_var > 50000.0) ? -60.0 : min(height_var, -0.5));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e60 = pass;
            pass = (_e60 + 1);
        }
        loop_init_1 = false;
        int _e22 = pass;
        if ((_e22 < 3)) {
        } else {
            break;
        }
        {
            float _e24 = h_4;
            b_1 = (p_3 + (up * _e24));
            vec3 _e27 = b_1;
            vec2 _e28 = seen_at(lens_15, _e27);
            vec2 e = min(_e28, (vec2(1.0) - _e28));
            inside = smoothstep(0.002, 0.05, min(e.x, e.y));
            float _e39 = inside;
            if ((_e39 <= 0.0)) {
                return vec3(uv_9, 0.0);
            }
            vec2 _e44 = rows(lens_15, _e28);
            r = clamp(_e44, vec2(0.002), vec2(0.998));
            vec2 _e50 = r;
            vec4 _e51 = sheet_at(lens_15, depth_11, sheet_6, _e50);
            float a = _e51.w;
            if ((a > -0.02)) {
                return vec3(uv_9, 0.0);
            }
            h_4 = max(a, -9000.0);
        }
    }
    vec2 _e62 = r;
    float _e63 = inside;
    vec2 _e64 = r;
    vec3 _e65 = b_1;
    float _e67 = ground_far(lens_15, depth_11, _e64, normalize(_e65));
    vec3 _e68 = b_1;
    return vec3(_e62, (_e63 * smoothstep(0.35, 0.15, abs(((_e67 / length(_e68)) - 1.0)))));
}

S4_Shore shore(S2_Lens lens_16, highp sampler2D depth_12, highp sampler2D sheet_7, S4_Place place_var) {
    vec4 s_1 = vec4(0.0);
    float h_5 = -60.0;
    vec3 below = vec3(0.0);
    bool local = false;
    bool local_1 = false;
    below = vec3(place_var.uv, 0.0);
    if ((lens_16.more.x > 0.0)) {
        if ((place_var.dist > 80.0)) {
            S2_Far _e25 = sheet_far(lens_16, depth_12, sheet_7, place_var.uv, -(place_var.eye), place_var.dist);
            s_1 = _e25.sheet;
            h_5 = _e25.shore;
            float _e29 = shore_at(lens_16, depth_12, sheet_7, place_var.uv);
            if ((_e29 > 0.0)) {
                local = (ivec2(uvec2(textureSize(depth_12, 0).xy)).x >= int((lens_16.size.x * 0.9)));
            } else {
                local = false;
            }
            bool _e44 = local;
            if (_e44) {
                bool _e51 = land_before(lens_16, depth_12, place_var.uv, -(place_var.eye), place_var.dist);
                local_1 = _e51;
            } else {
                local_1 = false;
            }
            bool _e53 = local_1;
            if (_e53) {
                s_1.w = _e29;
                h_5 = _e29;
            }
        } else {
            vec4 _e56 = sheet_at(lens_16, depth_12, sheet_7, place_var.uv);
            s_1 = _e56;
            float _e58 = shore_at(lens_16, depth_12, sheet_7, place_var.uv);
            h_5 = _e58;
        }
        if ((place_var.dist > 200.0)) {
            float _e65 = s_1.w;
            vec3 _e67 = bed_under(lens_16, depth_12, sheet_7, place_var.still, place_var.up, _e65, place_var.uv);
            below = _e67;
            float _e69 = below.z;
            below.z = (_e69 * smoothstep(200.0, 500.0, place_var.dist));
            float _e76 = below.z;
)"
R"(            if ((_e76 > 0.0)) {
                vec3 _e79 = below;
                vec4 _e81 = sheet_at(lens_16, depth_12, sheet_7, _e79.xy);
                float _e83 = s_1.w;
                if ((_e83 > 50000.0)) {
                    s_1 = _e81;
                } else {
                    vec4 _e86 = s_1;
                    float _e88 = below.z;
                    s_1 = mix(_e86, _e81, _e88);
                }
            }
        }
    }
    float _e91 = s_1.w;
    bool none = (_e91 > 50000.0);
    if (none) {
        s_1 = vec4(0.0, 0.0, 0.0, -4000.0);
    }
    vec4 _e99 = s_1;
    float _e100 = h_5;
    vec3 _e101 = below;
    return S4_Shore(_e99, _e100, _e101, none);
}

vec3 sun_under(S2_Lens lens_18, vec3 up_1) {
    float mu_2 = dot(up_1, lens_18.sun.xyz);
    vec3 s_7 = ((lens_18.sun.xyz - (up_1 * mu_2)) * 0.75);
    return normalize((s_7 + (up_1 * sqrt(max((1.0 - dot(s_7, s_7)), 0.05)))));
}

vec3 encode(vec3 c_1) {
    {
        return max(c_1, vec3(0.0));
    }
}

vec2 place_buf0_(vec3 p_6) {
    vec4 _e3 = u1[0];
    vec4 _e8 = u1[1];
    return vec2(dot(p_6, _e3.xyz), dot(p_6, _e8.xyz));
}

vec2 sheet_uv_buf1_(vec2 q_27, int band_7) {
    vec4 r_5 = u1[(3 + band_7)];
    vec4 _e11 = u1[(8 + band_7)];
    return (_e11.xy + vec2(((r_5.x * q_27.x) + (r_5.y * q_27.y)), ((r_5.x * q_27.y) - (r_5.y * q_27.x))));
}

float caustic_buf2_(highp sampler2DArray slopes_3, vec2 q_28, float dw_1, float foot_1) {
    vec2 c_5 = vec2(0.0);
    int pass_2 = 0;
    vec2 east_1 = vec2(1.0, 0.0);
    vec2 north_1 = vec2(0.0, 1.0);
    int band_8 = 2;
    float _e12 = u1[2].x;
    float bend = ((0.25 * min(dw_1, 40.0)) * _e12);
    float wide_4 = max(foot_1, (dw_1 * 0.03));
    float _e20 = u1[5].z;
    float _e28 = u1[6].z;
    vec2 lod_1 = vec2(log2(max((wide_4 * _e20), 1.0)), log2(max((wide_4 * _e28), 1.0)));
    c_5 = q_28;
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e58 = pass_2;
            pass_2 = (_e58 + 1);
        }
        loop_init_4 = false;
        int _e38 = pass_2;
        if ((_e38 < 3)) {
        } else {
            break;
        }
        {
            vec2 _e40 = c_5;
            vec2 _e42 = sheet_uv_buf1_(_e40, 2);
            vec4 _e45 = textureLod(slopes_3, vec3(_e42, 2), lod_1.x);
            vec2 _e47 = c_5;
            vec2 _e49 = sheet_uv_buf1_(_e47, 3);
            vec4 _e52 = textureLod(slopes_3, vec3(_e49, 3), lod_1.y);
            c_5 = (q_28 + (bend * (_e45.xy + _e52.xy)));
        }
    }
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e124 = band_8;
            band_8 = (_e124 + 1);
        }
        loop_init_5 = false;
        int _e71 = band_8;
        if ((_e71 < 4)) {
        } else {
            break;
        }
        {
            int _e75 = band_8;
            float l_5 = ((_e75 == 2) ? lod_1.x : lod_1.y);
            int _e79 = band_8;
            float e_2 = ((((_e79 == 2) ? 58.7 : 9.31) / 170.0) * exp2(l_5));
            vec2 _e89 = c_5;
            int _e90 = band_8;
            vec2 _e91 = sheet_uv_buf1_(_e89, _e90);
            int _e92 = band_8;
            vec4 _e93 = textureLod(slopes_3, vec3(_e91, _e92), l_5);
            vec2 at_7 = _e93.xy;
            vec2 _e95 = c_5;
            int _e99 = band_8;
            vec2 _e100 = sheet_uv_buf1_((_e95 + vec2(e_2, 0.0)), _e99);
            int _e101 = band_8;
            vec4 _e102 = textureLod(slopes_3, vec3(_e100, _e101), l_5);
            vec2 b_4 = _e102.xy;
            vec2 _e104 = c_5;
            int _e108 = band_8;
            vec2 _e109 = sheet_uv_buf1_((_e104 + vec2(0.0, e_2)), _e108);
            int _e110 = band_8;
            vec4 _e111 = textureLod(slopes_3, vec3(_e109, _e110), l_5);
            vec2 d_13 = _e111.xy;
            vec2 _e113 = east_1;
            east_1 = (_e113 - ((b_4 - at_7) * (bend / e_2)));
            vec2 _e118 = north_1;
            north_1 = (_e118 - ((d_13 - at_7) * (bend / e_2)));
        }
    }
    float _e131 = east_1.x;
    float _e133 = north_1.y;
    float _e136 = east_1.y;
    float _e138 = north_1.x;
    return (0.42 + (0.62 * min((1.0 / ((max((foot_1 * 2.0), 0.0) + abs(((_e131 * _e133) - (_e136 * _e138)))) + 0.13)), 4.0)));
}

vec3 left_buf3_(S2_Lens lens_24, highp sampler2DArray slopes_4, highp sampler2D depth_16, vec2 uv_11) {
    vec3 n = vec3(0.0);
    float net_1 = 1.0;
    vec3 _e5 = ray(lens_24, uv_11);
    vec2 _e6 = rows(lens_24, uv_11);
    float _e7 = ground_far(lens_24, depth_16, _e6, _e5);
    float t_5 = min(_e7, 10000.0);
    vec3 p_7 = (_e5 * t_5);
    vec3 up_7 = lens_24.up.xyz;
    float z_8 = max((lens_24.down.w - dot(p_7, up_7)), 0.0);
    float foot_2 = (t_5 * lens_24.b.w);
    vec3 _e22 = sun_under(lens_24, up_7);
    vec3 _e23 = dFdx(p_7);
    vec3 _e24 = dFdy(p_7);
    n = cross(_e23, _e24);
    vec3 _e27 = n;
    vec3 _e28 = n;
    vec3 _e35 = n;
    n = (_e27 * (((dot(_e28, _e5) > 0.0) ? -1.0 : 1.0) / max(length(_e35), 1e-9)));
    if ((((z_8 > 0.05) && (z_8 < 60.0)) && (t_5 < 200.0))) {
        vec2 _e57 = place_buf0_((p_7 + (_e22 * (z_8 / max(dot(_e22, up_7), 0.35)))));
        float _e58 = caustic_buf2_(slopes_4, _e57, z_8, foot_2);
        vec3 _e82 = n;
        vec3 _e88 = n;
        net_1 = mix(1.0, _e58, (((((smoothstep(0.0, 0.4, z_8) * exp((-(z_8) * (0.03 + (0.15 * lens_24.lost.y))))) * smoothstep(0.6, 0.15, foot_2)) * smoothstep(0.02, 0.2, lens_24.sun.w)) * smoothstep(-0.2, 0.3, dot(_e82, up_7))) * smoothstep(0.0, 0.25, dot(_e88, _e22))));
    }
    float _e105 = net_1;
    return (exp(((-(lens_24.lost.xyz) * t_5) - (lens_24.down.xyz * z_8))) * _e105);
}

void main() {
    Corner corner_var_1 = Corner(gl_FragCoord, _vs2fs_location0);
    S2_Lens _e2 = u0;
    vec3 _e7 = left_buf3_(_e2, tex1, tex5, corner_var_1.uv);
    vec3 _e8 = encode(_e7);
    _fs2p_location0 = vec4(_e8, 1.0);
    return;
}
#else
struct S2_Lens {
    mat4x4 clip;
    vec4 wide;
    vec4 x;
    vec4 y;
    vec4 z;
    vec4 depth;
    vec4 up;
    vec4 a;
    vec4 b;
    vec4 sun;
    vec4 grid;
    vec4 size;
    vec4 down;
    vec4 lost;
    vec4 more;
    vec4 rows;
    vec4 tint;
};
struct S4_Corner {
    vec4 position;
    vec3 still;
    vec3 moved;
    vec3 beach;
};
struct S4_Place {
    vec3 at;
    vec3 still;
    vec3 eye;
    vec3 up;
    vec2 uv;
    float mesh;
    float wet;
    float dist;
    float mu;
};
struct S2_Far {
    vec4 sheet;
    float shore;
};
struct S4_Shore {
    vec4 sheet;
    float height;
    vec3 under;
    bool none;
};
struct Corner {
    vec4 position;
    vec2 uv;
};
layout(std140) uniform U0 { S2_Lens u0; };

layout(std140) uniform U1 { vec4 u1[29]; };

uniform highp sampler2DArray tex1;

uniform highp sampler2D tex5;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

float back_at(highp sampler2D depth, ivec2 i_1, ivec2 last) {
    vec4 _e7 = texelFetch(depth, min(max(i_1, ivec2(0)), last), 0);
    return (1.0 - _e7.x);
}

float far(S2_Lens lens_1, float back, float along_var) {
    if ((back <= 0.0)) {
        return 1e30;
    }
    float d_6_ = ((lens_1.depth.x / (back + lens_1.depth.y)) / along_var);
    return (d_6_ * lens_1.depth.w);
}

float along(S2_Lens lens_2, vec3 d_2) {
    return max(-(dot(d_2, lens_2.z.xyz)), 0.0001);
}

float ground_far(S2_Lens lens_3, highp sampler2D depth_1, vec2 uv, vec3 d_3) {
    float b = 0.0;
    ivec2 z_2 = ivec2(uvec2(textureSize(depth_1, 0).xy));
    vec2 at_4 = ((uv * vec2(vec2(z_2))) - vec2(0.5));
    vec2 f_2 = floor(at_4);
    vec2 q_29 = (at_4 - f_2);
    ivec2 i_9 = ivec2(ivec2(f_2));
    float _e19 = back_at(depth_1, i_9, (z_2 - ivec2(1)));
    float _e27 = back_at(depth_1, (i_9 + ivec2(1, 0)), (z_2 - ivec2(1)));
    float _e35 = back_at(depth_1, (i_9 + ivec2(0, 1)), (z_2 - ivec2(1)));
    float _e43 = back_at(depth_1, (i_9 + ivec2(1, 1)), (z_2 - ivec2(1)));
    vec4 h_8 = vec4(_e19, _e27, _e35, _e43);
    float low = min(min(h_8.x, h_8.y), min(h_8.z, h_8.w));
    float high_1 = max(max(h_8.x, h_8.y), max(h_8.z, h_8.w));
    b = mix(mix(h_8.x, h_8.y, q_29.x), mix(h_8.z, h_8.w, q_29.x), q_29.y);
    if ((high_1 > (low * 1.15))) {
        b = ((q_29.y < 0.5) ? ((q_29.x < 0.5) ? h_8.x : h_8.y) : ((q_29.x < 0.5) ? h_8.z : h_8.w));
    }
    float _e89 = b;
    float _e90 = along(lens_3, d_3);
    float _e91 = far(lens_3, _e89, _e90);
    return _e91;
}

S4_Place under(S2_Lens lens_4, S4_Corner corner_var_3, highp sampler2D depth_2) {
    vec3 at_1 = vec3(0.0);
    vec3 still = vec3(0.0);
    float wet = 1.0;
    vec3 up_5 = normalize(((lens_4.up.xyz * (lens_4.up.w + lens_4.a.w)) + corner_var_3.still));
    vec3 eye_1 = -(normalize(corner_var_3.moved));
    vec2 uv_12 = (corner_var_3.position.xy / lens_4.size.xy);
    float mesh = length(corner_var_3.moved);
    float flat_ = dot(up_5, eye_1);
    float sea = (max((lens_4.up.w - corner_var_3.beach.y), 0.01) / max(flat_, 0.002));
    float _e36 = ground_far(lens_4, depth_2, uv_12, -(eye_1));
    float over = (sea - _e36);
    float _e38 = fwidth(over);
    float w_3 = clamp(_e38, 0.002, 1.0);
    at_1 = corner_var_3.moved;
    still = corner_var_3.still;
    if (((corner_var_3.beach.x > 0.0) && (lens_4.lost.w < 0.5))) {
        float s_4 = smoothstep(1.0, 1.9, corner_var_3.beach.x);
        float t_4 = min(sea, _e36);
        wet = (1.0 - (s_4 * smoothstep(-(w_3), w_3, ((flat_ < 0.002) ? 1000.0 : over))));
        if ((t_4 > mesh)) {
            at_1 = (-(eye_1) * mix(mesh, t_4, s_4));
            still = mix(corner_var_3.still, (-(eye_1) * t_4), s_4);
        }
    }
    vec3 _e80 = at_1;
    vec3 _e81 = still;
    float _e82 = wet;
    vec3 _e83 = at_1;
    return S4_Place(_e80, _e81, eye_1, up_5, uv_12, mesh, _e82, length(_e83), dot(up_5, lens_4.sun.xyz));
}

vec3 ray(S2_Lens lens_5, vec2 uv_1) {
    vec2 s_5 = ((((uv_1 * 2.0) - vec2(1.0)) - lens_5.wide.zw) * lens_5.wide.xy);
    return normalize((((lens_5.x.xyz * s_5.x) + (lens_5.y.xyz * s_5.y)) - lens_5.z.xyz));
}

vec2 rows(S2_Lens lens_6, vec2 uv_2) {
    return ((lens_6.rows.x > 0.5) ? vec2(uv_2.x, (1.0 - uv_2.y)) : uv_2);
}

float depth_height(S2_Lens lens_7, highp sampler2D depth_3, ivec2 at_2) {
    ivec2 z_3 = ivec2(uvec2(textureSize(depth_3, 0).xy));
    ivec2 i_10 = min(max(at_2, ivec2(0)), (z_3 - ivec2(1)));
    vec2 _e19 = rows(lens_7, ((vec2(vec2(i_10)) + vec2(0.5)) / vec2(vec2(z_3))));
    vec3 _e20 = ray(lens_7, _e19);
    vec4 _e22 = texelFetch(depth_3, i_10, 0);
    float back_2 = (1.0 - _e22.x);
    if ((back_2 <= 1e-7)) {
        return 60000.0;
    }
    float _e29 = along(lens_7, _e20);
    float _e30 = far(lens_7, back_2, _e29);
    float c_7 = (dot(_e20, lens_7.up.xyz) * _e30);
    return ((lens_7.up.w + c_7) + (((_e30 * _e30) - (c_7 * c_7)) / (2.0 * lens_7.a.w)));
}

vec4 sheet_at(S2_Lens lens_8, highp sampler2D depth_4, highp sampler2D sheet_1, vec2 uv_3) {
    vec4 s_6 = textureLod(sheet_1, vec2(uv_3), 0.0);
    {
        float _e15 = depth_height(lens_8, depth_4, ivec2(ivec2((uv_3 * vec2(vec2(ivec2(uvec2(textureSize(depth_4, 0).xy))))))));
        return vec4(s_6.xyz, _e15);
    }
}

bool tells(S2_Lens lens_9, highp sampler2D depth_5, vec2 uv_4, float h_2, vec3 d_4, float dist) {
    if ((h_2 > 50000.0)) {
        return false;
    }
    if (((h_2 < -90.0) || (dist > 200000.0))) {
        return true;
    }
    ivec2 z_4 = ivec2(uvec2(textureSize(depth_5, 0).xy));
    float steep = max(-(dot(d_4, normalize(((lens_9.up.xyz * (lens_9.up.w + lens_9.a.w)) + (d_4 * dist))))), 0.002);
    float _e40 = back_at(depth_5, ivec2(ivec2((uv_4 * vec2(vec2(z_4))))), (z_4 - ivec2(1)));
    float _e41 = along(lens_9, d_4);
    float _e42 = far(lens_9, _e40, _e41);
    if (((h_2 > 0.0) && (_e42 < (dist * ((h_2 > 4.0) ? 0.985 : 0.85))))) {
        return false;
    }
    return (_e42 < ((dist * 1.05) + ((max(-(h_2), 0.0) * 1.3) / steep)));
}

vec4 corners(highp sampler2D depth_6, highp sampler2D sheet_2, vec2 uv_5) {
    ivec2 z = ivec2(0);
    z = ivec2(uvec2(textureSize(sheet_2, 0).xy));
    {
)"
R"(        z = ivec2(uvec2(textureSize(depth_6, 0).xy));
    }
    ivec2 _e8 = z;
    vec2 at_5 = ((uv_5 * vec2(vec2(_e8))) - vec2(0.5));
    return vec4(floor(at_5), (at_5 - floor(at_5)));
}

float corner_height(S2_Lens lens_10, highp sampler2D depth_7, ivec2 i_2) {
    {
        float _e4 = depth_height(lens_10, depth_7, i_2);
        return _e4;
    }
}

float shore_mix(vec4 h_3, vec2 q_12) {
    vec4 w_4 = (vec4(((1.0 - q_12.x) * (1.0 - q_12.y)), (q_12.x * (1.0 - q_12.y)), ((1.0 - q_12.x) * q_12.y), (q_12.x * q_12.y)) * (vec4(1.0) - step(vec4(50000.0), h_3)));
    float n_1 = (((w_4.x + w_4.y) + w_4.z) + w_4.w);
    if ((n_1 < 0.001)) {
        return -61.0;
    }
    return (dot(clamp(h_3, vec4(-60.0), vec4(60.0)), w_4) / n_1);
}

float shore_at(S2_Lens lens_11, highp sampler2D depth_8, highp sampler2D sheet_4, vec2 uv_6) {
    vec4 _e4 = corners(depth_8, sheet_4, uv_6);
    ivec2 i_11 = ivec2(ivec2(_e4.xy));
    float _e8 = corner_height(lens_11, depth_8, i_11);
    float _e13 = corner_height(lens_11, depth_8, (i_11 + ivec2(1, 0)));
    float _e18 = corner_height(lens_11, depth_8, (i_11 + ivec2(0, 1)));
    float _e23 = corner_height(lens_11, depth_8, (i_11 + ivec2(1, 1)));
    vec4 h_9 = vec4(_e8, _e13, _e18, _e23);
    float _e26 = shore_mix(h_9, _e4.zw);
    return _e26;
}

S2_Far sheet_far(S2_Lens lens_12, highp sampler2D depth_9, highp sampler2D sheet_5, vec2 uv_7, vec3 d_5, float dist_1) {
    vec4 s = vec4(0.0);
    {
        vec4 _e7 = sheet_at(lens_12, depth_9, sheet_5, uv_7);
        s = _e7;
        float _e10 = s.w;
        bool _e11 = tells(lens_12, depth_9, uv_7, _e10, d_5, dist_1);
        if (_e11) {
            vec4 _e12 = s;
            float _e13 = shore_at(lens_12, depth_9, sheet_5, uv_7);
            return S2_Far(_e12, _e13);
        }
        return S2_Far(vec4(0.0, 0.0, 0.0, 60000.0), -61.0);
    }
}

bool land_before(S2_Lens lens_13, highp sampler2D depth_10, vec2 uv_8, vec3 d_6, float dist_2) {
    ivec2 z_5 = ivec2(uvec2(textureSize(depth_10, 0).xy));
    float _e15 = back_at(depth_10, ivec2(ivec2((uv_8 * vec2(vec2(z_5))))), (z_5 - ivec2(1)));
    float _e16 = along(lens_13, d_6);
    float _e17 = far(lens_13, _e15, _e16);
    return (_e17 < (dist_2 * 0.85));
}

vec2 seen_at(S2_Lens lens_14, vec3 p_2) {
    return (((((vec2(dot(p_2, lens_14.x.xyz), dot(p_2, lens_14.y.xyz)) / vec2(max(-(dot(p_2, lens_14.z.xyz)), 0.001))) / lens_14.wide.xy) + lens_14.wide.zw) * 0.5) + vec2(0.5));
}

vec3 bed_under(S2_Lens lens_15, highp sampler2D depth_11, highp sampler2D sheet_6, vec3 p_3, vec3 up, float height_var, vec2 uv_9) {
    vec2 r = vec2(0.0);
    float inside = 0.0;
    vec3 b_1 = vec3(0.0);
    float h_4 = 0.0;
    int pass = 0;
    r = uv_9;
    b_1 = p_3;
    h_4 = ((height_var > 50000.0) ? -60.0 : min(height_var, -0.5));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e60 = pass;
            pass = (_e60 + 1);
        }
        loop_init_1 = false;
        int _e22 = pass;
        if ((_e22 < 3)) {
        } else {
            break;
        }
        {
            float _e24 = h_4;
            b_1 = (p_3 + (up * _e24));
            vec3 _e27 = b_1;
            vec2 _e28 = seen_at(lens_15, _e27);
            vec2 e = min(_e28, (vec2(1.0) - _e28));
            inside = smoothstep(0.002, 0.05, min(e.x, e.y));
            float _e39 = inside;
            if ((_e39 <= 0.0)) {
                return vec3(uv_9, 0.0);
            }
            vec2 _e44 = rows(lens_15, _e28);
            r = clamp(_e44, vec2(0.002), vec2(0.998));
            vec2 _e50 = r;
            vec4 _e51 = sheet_at(lens_15, depth_11, sheet_6, _e50);
            float a = _e51.w;
            if ((a > -0.02)) {
                return vec3(uv_9, 0.0);
            }
            h_4 = max(a, -9000.0);
        }
    }
    vec2 _e62 = r;
    float _e63 = inside;
    vec2 _e64 = r;
    vec3 _e65 = b_1;
    float _e67 = ground_far(lens_15, depth_11, _e64, normalize(_e65));
    vec3 _e68 = b_1;
    return vec3(_e62, (_e63 * smoothstep(0.35, 0.15, abs(((_e67 / length(_e68)) - 1.0)))));
}

S4_Shore shore(S2_Lens lens_16, highp sampler2D depth_12, highp sampler2D sheet_7, S4_Place place_var) {
    vec4 s_1 = vec4(0.0);
    float h_5 = -60.0;
    vec3 below = vec3(0.0);
    bool local = false;
    bool local_1 = false;
    below = vec3(place_var.uv, 0.0);
    if ((lens_16.more.x > 0.0)) {
        if ((place_var.dist > 80.0)) {
            S2_Far _e25 = sheet_far(lens_16, depth_12, sheet_7, place_var.uv, -(place_var.eye), place_var.dist);
            s_1 = _e25.sheet;
            h_5 = _e25.shore;
            float _e29 = shore_at(lens_16, depth_12, sheet_7, place_var.uv);
            if ((_e29 > 0.0)) {
                local = (ivec2(uvec2(textureSize(depth_12, 0).xy)).x >= int((lens_16.size.x * 0.9)));
            } else {
                local = false;
            }
            bool _e44 = local;
            if (_e44) {
                bool _e51 = land_before(lens_16, depth_12, place_var.uv, -(place_var.eye), place_var.dist);
                local_1 = _e51;
            } else {
                local_1 = false;
            }
            bool _e53 = local_1;
            if (_e53) {
                s_1.w = _e29;
                h_5 = _e29;
            }
        } else {
            vec4 _e56 = sheet_at(lens_16, depth_12, sheet_7, place_var.uv);
            s_1 = _e56;
            float _e58 = shore_at(lens_16, depth_12, sheet_7, place_var.uv);
            h_5 = _e58;
        }
        if ((place_var.dist > 200.0)) {
            float _e65 = s_1.w;
            vec3 _e67 = bed_under(lens_16, depth_12, sheet_7, place_var.still, place_var.up, _e65, place_var.uv);
            below = _e67;
            float _e69 = below.z;
            below.z = (_e69 * smoothstep(200.0, 500.0, place_var.dist));
            float _e76 = below.z;
            if ((_e76 > 0.0)) {
                vec3 _e79 = below;
                vec4 _e81 = sheet_at(lens_16, depth_12, sheet_7, _e79.xy);
                float _e83 = s_1.w;
                if ((_e83 > 50000.0)) {
                    s_1 = _e81;
                } else {
                    vec4 _e86 = s_1;
                    float _e88 = below.z;
                    s_1 = mix(_e86, _e81, _e88);
                }
            }
        }
    }
    float _e91 = s_1.w;
    bool none = (_e91 > 50000.0);
    if (none) {
        s_1 = vec4(0.0, 0.0, 0.0, -4000.0);
    }
    vec4 _e99 = s_1;
    float _e100 = h_5;
    vec3 _e101 = below;
    return S4_Shore(_e99, _e100, _e101, none);
}

vec3 sun_under(S2_Lens lens_18, vec3 up_1) {
    float mu_2 = dot(up_1, lens_18.sun.xyz);
    vec3 s_7 = ((lens_18.sun.xyz - (up_1 * mu_2)) * 0.75);
    return normalize((s_7 + (up_1 * sqrt(max((1.0 - dot(s_7, s_7)), 0.05)))));
}

vec3 encode(vec3 c_1) {
    return sqrt(c_1);
}

vec2 place_buf0_(vec3 p_6) {
    vec4 _e3 = u1[0];
    vec4 _e8 = u1[1];
    return vec2(dot(p_6, _e3.xyz), dot(p_6, _e8.xyz));
}

vec2 sheet_uv_buf1_(vec2 q_27, int band_7) {
    vec4 r_5 = u1[(3 + band_7)];
    vec4 _e11 = u1[(8 + band_7)];
    return (_e11.xy + vec2(((r_5.x * q_27.x) + (r_5.y * q_27.y)), ((r_5.x * q_27.y) - (r_5.y * q_27.x))));
}

float caustic_buf2_(highp sampler2DArray slopes_3, vec2 q_28, float dw_1, float foot_1) {
    vec2 c_5 = vec2(0.0);
    int pass_2 = 0;
    vec2 east_1 = vec2(1.0, 0.0);
    vec2 north_1 = vec2(0.0, 1.0);
    int band_8 = 2;
    float _e12 = u1[2].x;
    float bend = ((0.25 * min(dw_1, 40.0)) * _e12);
    float wide_4 = max(foot_1, (dw_1 * 0.03));
    float _e20 = u1[5].z;
    float _e28 = u1[6].z;
    vec2 lod_1 = vec2(log2(max((wide_4 * _e20), 1.0)), log2(max((wide_4 * _e28), 1.0)));
    c_5 = q_28;
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e58 = pass_2;
            pass_2 = (_e58 + 1);
        }
        loop_init_4 = false;
        int _e38 = pass_2;
        if ((_e38 < 3)) {
        } else {
            break;
        }
        {
            vec2 _e40 = c_5;
            vec2 _e42 = sheet_uv_buf1_(_e40, 2);
            vec4 _e45 = textureLod(slopes_3, vec3(_e42, 2), lod_1.x);
            vec2 _e47 = c_5;
            vec2 _e49 = sheet_uv_buf1_(_e47, 3);
            vec4 _e52 = textureLod(slopes_3, vec3(_e49, 3), lod_1.y);
            c_5 = (q_28 + (bend * (_e45.xy + _e52.xy)));
        }
    }
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e124 = band_8;
            band_8 = (_e124 + 1);
        }
        loop_init_5 = false;
        int _e71 = band_8;
        if ((_e71 < 4)) {
        } else {
            break;
        }
        {
            int _e75 = band_8;
            float l_5 = ((_e75 == 2) ? lod_1.x : lod_1.y);
            int _e79 = band_8;
            float e_2 = ((((_e79 == 2) ? 58.7 : 9.31) / 170.0) * exp2(l_5));
            vec2 _e89 = c_5;
            int _e90 = band_8;
            vec2 _e91 = sheet_uv_buf1_(_e89, _e90);
            int _e92 = band_8;
            vec4 _e93 = textureLod(slopes_3, vec3(_e91, _e92), l_5);
            vec2 at_7 = _e93.xy;
            vec2 _e95 = c_5;
            int _e99 = band_8;
            vec2 _e100 = sheet_uv_buf1_((_e95 + vec2(e_2, 0.0)), _e99);
            int _e101 = band_8;
            vec4 _e102 = textureLod(slopes_3, vec3(_e100, _e101), l_5);
            vec2 b_5 = _e102.xy;
            vec2 _e104 = c_5;
            int _e108 = band_8;
            vec2 _e109 = sheet_uv_buf1_((_e104 + vec2(0.0, e_2)), _e108);
            int _e110 = band_8;
            vec4 _e111 = textureLod(slopes_3, vec3(_e109, _e110), l_5);
            vec2 d_13 = _e111.xy;
            vec2 _e113 = east_1;
            east_1 = (_e113 - ((b_5 - at_7) * (bend / e_2)));
            vec2 _e118 = north_1;
            north_1 = (_e118 - ((d_13 - at_7) * (bend / e_2)));
        }
    }
    float _e131 = east_1.x;
    float _e133 = north_1.y;
    float _e136 = east_1.y;
    float _e138 = north_1.x;
    return (0.42 + (0.62 * min((1.0 / ((max((foot_1 * 2.0), 0.0) + abs(((_e131 * _e133) - (_e136 * _e138)))) + 0.13)), 4.0)));
}

vec3 left_buf3_(S2_Lens lens_24, highp sampler2DArray slopes_4, highp sampler2D depth_16, vec2 uv_11) {
    vec3 n = vec3(0.0);
    float net_1 = 1.0;
    vec3 _e5 = ray(lens_24, uv_11);
    vec2 _e6 = rows(lens_24, uv_11);
    float _e7 = ground_far(lens_24, depth_16, _e6, _e5);
    float t_5 = min(_e7, 10000.0);
    vec3 p_7 = (_e5 * t_5);
    vec3 up_7 = lens_24.up.xyz;
    float z_8 = max((lens_24.down.w - dot(p_7, up_7)), 0.0);
    float foot_2 = (t_5 * lens_24.b.w);
    vec3 _e22 = sun_under(lens_24, up_7);
    vec3 _e23 = dFdx(p_7);
    vec3 _e24 = dFdy(p_7);
    n = cross(_e23, _e24);
    vec3 _e27 = n;
    vec3 _e28 = n;
    vec3 _e35 = n;
    n = (_e27 * (((dot(_e28, _e5) > 0.0) ? -1.0 : 1.0) / max(length(_e35), 1e-9)));
    if ((((z_8 > 0.05) && (z_8 < 60.0)) && (t_5 < 200.0))) {
        vec2 _e57 = place_buf0_((p_7 + (_e22 * (z_8 / max(dot(_e22, up_7), 0.35)))));
        float _e58 = caustic_buf2_(slopes_4, _e57, z_8, foot_2);
        vec3 _e82 = n;
        vec3 _e88 = n;
        net_1 = mix(1.0, _e58, (((((smoothstep(0.0, 0.4, z_8) * exp((-(z_8) * (0.03 + (0.15 * lens_24.lost.y))))) * smoothstep(0.6, 0.15, foot_2)) * smoothstep(0.02, 0.2, lens_24.sun.w)) * smoothstep(-0.2, 0.3, dot(_e82, up_7))) * smoothstep(0.0, 0.25, dot(_e88, _e22))));
    }
    float _e105 = net_1;
    return (exp(((-(lens_24.lost.xyz) * t_5) - (lens_24.down.xyz * z_8))) * _e105);
}

void main() {
    Corner corner_var_1 = Corner(gl_FragCoord, _vs2fs_location0);
    S2_Lens _e2 = u0;
    vec3 _e7 = left_buf3_(_e2, tex1, tex5, corner_var_1.uv);
    vec3 _e8 = encode(_e7);
    _fs2p_location0 = vec4(_e8, 1.0);
    return;
}
#endif
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if NEMI_HDR
struct S2_Lens {
    float4x4 clip;
    float4 wide;
    float4 x;
    float4 y;
    float4 z;
    float4 depth;
    float4 up;
    float4 a;
    float4 b;
    float4 sun;
    float4 grid;
    float4 size_;
    float4 down;
    float4 lost;
    float4 more;
    float4 rows;
    float4 tint;
};

struct S4_Corner {
    float4 position [[position]];
    float3 still [[user(locn0)]];
    float3 moved [[user(locn1)]];
    float3 beach [[user(locn2)]];
};

struct S4_Place {
    float3 at;
    float3 still;
    float3 eye;
    float3 up;
    float2 uv;
    float mesh_;
    float wet;
    float dist;
    float mu;
};

struct Air {
    float4 sun;
    float4 sky;
    float4 fog;
    float4 zenith;
    float4 glow;
};

struct S2_Far {
    float4 sheet;
    float shore;
};

struct S4_Shore {
    float4 sheet;
    float height;
    float3 under;
    bool none;
};

struct S5_Slope {
    float2 seen;
    float2 rough;
    float foam;
};

struct S4_Light {
    float3 sun;
    float3 sky;
    float3 lamp;
};

struct S5_Swash {
    float4 film;
    float2 slip;
};

struct S4_Foam {
    float wide;
    float middle;
    float fine;
};

struct S4_Seen {
    float4 light;
    float4 beach;
    float share;
    float fade;
    float3 normal;
    float sharp;
    float air;
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

inline __attribute__((always_inline)) float level_of(float2 q, float step_) {
    float d = max(abs(q.x), abs(q.y));
    return clamp(max(log2(max(d, 1.0f) / 104.0f) * 0.5f + 1.0f, log2(max(step_, 2.0f) / 2.0f) * 0.5f), 0.0f, 5.0f);
}

inline __attribute__((always_inline)) float4 cell(texture2d<float> bed, int x, int y, int l) {
    return bed.read(uint2(int2((x & 127) + l * 128, y & 127)));
}

inline __attribute__((always_inline)) float3 three(uint h) {
    return float3(float(h & 1023u), float((h >> 10) & 1023u), float((h >> 20) & 1023u)) / 1023.0f;
}

inline __attribute__((always_inline)) uint hashed(int3 p, uint seed) {
    uint h = seed * uint(2654435761u);
    h = (h ^ uint(p.x)) * uint(2246822519u);
    h = h ^ (h >> 15);
    h = (h ^ uint(p.y)) * uint(3266489917u);
    h = h ^ (h >> 13);
    h = (h ^ uint(p.z)) * uint(668265263);
    h = h ^ (h >> 16);
    return (h * uint(374761393)) ^ (h >> 11);
}

inline __attribute__((always_inline)) float noise(int3 cell_var, float3 f, uint seed) {
    float3 whole = floor(f);
    int3 from = cell_var + int3(int3(whole));
    float3 w = f - whole;
    float3 u = w * w * w * (w * (w * 6.0f - 15.0f) + 10.0f);
    float v = float(0.0f);
    for (int k = 0, k_end1 = 8; k < k_end1; k++) {
        int3 c = int3(k & 1, (k >> 1) & 1, k >> 2);
        float3 at = float3(float3(c));
        float3 m = mix(1.0f - u, u, at);
        v += m.x * m.y * m.z * dot(three(hashed(from + c, seed)) * 2.0f - 1.0f, w - at);
    }
    return v * 1.5f;
}

inline __attribute__((always_inline)) float3 sea_space_place(float3 p) {
    return p;
}

inline __attribute__((always_inline)) float reach_buf0(constant float4* waves, float slope, float surf_var) {
    return surf_var * waves[2].x * clamp(4.5f * slope, 0.08f, 0.42f) * smoothstep(0.6f, 0.3f, slope);
}

inline __attribute__((always_inline)) float sea_waves_noise_buf1(constant float4* waves, float2 q, int which, float2 wide, float t, uint seed) {
    return noise(int3(int2(int2(waves[21 + which].xy)), 0), float3(waves[13 + which].xy + q / wide, t), seed);
}

inline __attribute__((always_inline)) float4 front_buf2(constant float4* waves, float2 q, float soft_var, float wide) {
    float share = smoothstep(8.0f, 3.0f, soft_var) * smoothstep(-0.35f, 0.05f, soft_var) * waves[2].x;
    if (share <= 0.0f) {
        return float4(0.0f);
    }
    float n = sea_waves_noise_buf1(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf1(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = (waves[0].w + 2.0f * sqrt(max(soft_var, 0.0f) / waves[1].w) / waves[2].z) / 8.98246f + n * 0.55f;
    float u = fract(phase);
    float low = max(soft_var, 0.0f);
    float set = clamp(0.8f + 1.15f * sea_waves_noise_buf1(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.6f * sea_waves_noise_buf1(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.06f, 1.4f);
    float high = min(0.42f * low + 0.1f, 0.8f) * set * share;
    float face = smoothstep(1.0f - wide, 1.0f, u);
    float back = exp((-u) * 4.6f);
    float breaks = smoothstep(2.3f, 1.0f, low) * smoothstep(0.2f, 0.6f, set);
    float e = clamp((u - 1.0f + wide) / wide, 0.0f, 1.0f);
    float grow = float(0.0f);
    if (soft_var > 0.02f) {
        grow = high * (6.0f * e * (1.0f - e) / wide - 4.6f * back) / (sqrt(waves[1].w * soft_var) * waves[2].z * 8.98246f);
    }
    float wash = smoothstep(0.55f, 0.12f, soft_var) * (0.3f + 0.62f * exp((-u) * 2.6f));
    return float4(high * (face + back - 0.22f), share * max(breaks * min(set * 1.25f, 1.2f) * (max(face * face, exp((-u) * 6.5f)) + 0.05f), wash * 1.1f), share * max(breaks, wash * 8.0f), grow);
}

inline __attribute__((always_inline)) float shoal_buf3(constant float4* waves, int band, float d, float open_var) {
    return (1.0f - exp((-max(d, 0.0f)) / waves[3 + band].w)) * select(open_var, mix(0.4f, 1.0f, open_var), band > 2);
}

inline __attribute__((always_inline)) float2 sheet_uv_buf4(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float gust_buf5(constant float4* waves, float2 q, float pixel) {
    float a = smoothstep(400.0f, 130.0f, pixel);
    float b = smoothstep(90.0f, 30.0f, pixel);
    float g = float(0.0f);
    if (a > 0.0f) {
        g += 0.3f * a * sea_waves_noise_buf1(waves, q, 0, float2(1900.0f, 900.0f), waves[0].w * 0.004f, 401u);
    }
    if (b > 0.0f) {
        g += 0.35f * b * sea_waves_noise_buf1(waves, q, 1, float2(430.0f, 270.0f), waves[0].w * 0.012f, 402u);
    }
    return clamp(1.0f + g, 0.5f, 1.5f);
}

inline __attribute__((always_inline)) float3 moved_buf6(constant float4* waves, texture2d_array<float> sheet, sampler sheet_sampler, float2 q, float d, float soft_var, float spacing, float2 open_var, float slope) {
    float3 m = float3(0.0f);
    float g = gust_buf5(waves, q, spacing);
    for (int band = 0, band_end2 = 5; band < band_end2; band++) {
        float lod = log2(max(spacing * waves[3 + band].z, 0.001f)) + 1.5f;
        if (lod <= 7.0f) {
            m = m + sheet.sample(sheet_sampler, sheet_uv_buf4(waves, q, band), uint(band), level(max(lod, 0.0f))).xyz * shoal_buf3(waves, band, d, open_var.x) * select(1.0f, g, band > 2);
        }
    }
    m = m * waves[2].x;
    if ((spacing < 8.0f) && (soft_var < 14.0f)) {
        float wide = max(0.12f, 3.0f * spacing * slope / (sqrt(waves[1].w * max(soft_var, 0.05f)) * waves[2].z * 8.98246f));
        m.z += front_buf2(waves, q, soft_var, min(wide, 0.6f)).x * open_var.y * smoothstep(8.0f, 2.5f, spacing) * smoothstep(0.9f, 0.4f, wide);
    }
    m.z = max(m.z, (-0.6f) * max(d, 0.0f));
    return m;
}

inline __attribute__((always_inline)) float4 level_at_buf7(constant float4* levels, texture2d<float> bed, float2 q, int l) {
    float2 u = q / (2.0f * exp2(float(2 * l))) + levels[l].xy;
    float2 f = floor(u);
    int2 i = int2(int2(f)) + int2(int2(levels[l].zw)) + 128;
    float2 w = u - f;
    float4 near = mix(cell(bed, i.x, i.y, l), cell(bed, i.x + 1, i.y, l), w.x);
    float4 far_var = mix(cell(bed, i.x, i.y + 1, l), cell(bed, i.x + 1, i.y + 1, l), w.x);
    return mix(near, far_var, w.y);
}

inline __attribute__((always_inline)) float4 both_buf8(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    int l = int(floor(level_));
    float t = smoothstep(0.65f, 1.0f, level_ - float(l));
    float4 h = level_at_buf7(levels, bed, q, l);
    if ((t > 0.0f) && (l < 5)) {
        return mix(h, level_at_buf7(levels, bed, q, l + 1), t);
    }
    return h;
}

inline __attribute__((always_inline)) float2 open_buf9(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise) {
    float4 o = both_buf8(levels, bed, q, level_);
    return float2(o.y, smoothstep(0.35f, 0.8f, o.y) * smoothstep(-0.7f, 0.5f, (-dot(rise, o.zw)) / (length(rise) + 0.004f)));
}

inline __attribute__((always_inline)) float2 beach_open_buf10(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise, float h) {
    float b = max(length(rise), 0.03f);
    float far_var = clamp(h, 0.0f, 2.0f) / b + 6.0f;
    float2 a = (-rise) / b;
    float2 s = float2(-a.y, a.x);
    float2 o = float2(0.0f);
    for (int i = 0, i_end3 = 5; i < i_end3; i++) {
        float k = float(i) - 2.0f;
        o = o + open_buf9(levels, bed, q + (a * (1.0f - 0.09f * k * k) + s * k * 0.45f) * far_var * (1.0f + 0.2f * abs(k)), level_, rise);
    }
    return o * 0.2f;
}

inline __attribute__((always_inline)) float height_buf11(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    return both_buf8(levels, bed, q, level_).x;
}

inline __attribute__((always_inline)) float3 soft_buf12(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    float e = exp2(2.0f * floor(level_));
    float a = height_buf11(levels, bed, q + float2(-e, -e), level_);
    float b = height_buf11(levels, bed, q + float2(e, -e), level_);
    float c = height_buf11(levels, bed, q + float2(-e, e), level_);
    float d = height_buf11(levels, bed, q + float2(e, e), level_);
    return float3((a + b + c + d) * 0.25f, (b + d - a - c) / (4.0f * e), (c + d - a - b) / (4.0f * e));
}

inline __attribute__((always_inline)) float2 place_buf13(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

inline __attribute__((always_inline)) S4_Corner corner_buf14(S2_Lens lens, constant float4* waves, constant float4* levels, texture2d_array<float> moves, sampler moves_sampler, texture2d<float> bed, int index, int instance) {
    int r = index / 33;
    int s = (index % 33) + (int(lens.grid.w) + instance) * 32;
    float arc = select(min(exp((lens.grid.y + float(r)) * lens.grid.x), lens.grid.z), 0.0f, r == 0);
    float turn = 6.2831855f * float(s) / lens.size_.z;
    float radius = lens.a.w;
    float t = arc / radius;
    float t2 = t * t;
    float along_var = select(radius * sin(t), arc * (1.0f - t2 * (1.0f - t2 * 0.05f) / 6.0f), t < 0.25f);
    float down = select(radius * (1.0f - cos(t)), arc * t * 0.5f * (1.0f - t2 * (1.0f - t2 / 30.0f) / 12.0f), t < 0.25f);
    float3 side = lens.a.xyz * cos(turn) + lens.b.xyz * sin(turn);
    float3 p = side * along_var - lens.up.xyz * (lens.up.w + down);
    float3 up = normalize(lens.up.xyz * (radius - down) + side * along_var);
    float l = length(p);
    float space = max(arc * lens.grid.x, 0.02f);
    float nearer = float(0.0f);
    float3 m = float3(0.0f);
    float3 beach_var = float3(0.0f, 0.0f, 1.0f);
    if ((l < 20000.0f) && (lens.more.z > 0.0f)) {
        float2 q = place_buf13(waves, p);
        float level_ = level_of(q, space);
        float d = -height_buf11(levels, bed, q, level_);
        float soft_var = float(20.0f);
        float2 rise = float2(0.0f);
        if ((d < 20.0f) && (space < 8.0f)) {
            float3 b = soft_buf12(levels, bed, q, min(level_ + 1.0f, 5.0f));
            soft_var = -b.x;
            rise = b.yz;
        }
        float2 open_var = float2(0.0f);
        if (d < 0.3f) {
            open_var = beach_open_buf10(levels, bed, q, level_, rise, -d);
        } else {
            open_var = open_buf9(levels, bed, q, level_, rise);
        }
        m = moved_buf6(waves, moves, moves_sampler, q, d, soft_var, space, open_var, length(rise)) * smoothstep(20000.0f, 8000.0f, l);
        if (((d < 0.9f) && (space < 8.0f)) && (lens.more.x > 0.0f)) {
            float b = length(rise);
            float reach_var = reach_buf0(waves, b, open_var.y);
)"
R"(            float top = (1.0f - lens.rows.z) * 2.6f * reach_var * smoothstep(16.0f, 9.0f, l * l * lens.b.w / max(lens.up.w, 0.3f));
            float z = -d;
            float lift = smoothstep(0.008f, 0.02f, reach_var);
            float share = smoothstep(0.02f, 0.05f, reach_var);
            beach_var = float3(0.0f, m.z * (1.0f - share), share);
            if (((lift > 0.0f) && (top > 0.01f)) && (z < top)) {
                float on = smoothstep(0.4f, 0.1f, d) * lift;
                beach_var.x = smoothstep(0.7f, 0.4f, d) + smoothstep(0.1f, -0.05f, d);
                m.x *= 1.0f - on;
                m.y *= 1.0f - on;
                float lie = z + (0.08f + space * (0.03f + 0.6f * min(b, 0.3f))) * on;
                float eye = lens.up.w - 0.03f;
                if (z < eye) {
                    lie = min(lie, mix(z, eye, 0.7f));
                }
                m.z = mix(m.z, max(m.z, lie), lift);
                nearer = lift * mix(0.5f * smoothstep(0.9f, 0.5f, d), 1.0f, on) * min(0.3f + 0.02f * l, 0.3f * l);
            }
        }
    }
    float3 moved_var = p + waves[0].xyz * m.x + waves[1].xyz * m.y + up * m.z;
    float4 at = lens.clip * float4(sea_space_place(moved_var * (1.0f - nearer / max(length(moved_var), 0.001f)) / lens.depth.w), 1.0f);
    at.z -= at.w * 8e-7f * smoothstep(800.0f, 3000.0f, l);
    at.z = min(at.z, at.w * 0.9999995f);
    return S4_Corner{at, p, moved_var, beach_var};
}

inline __attribute__((always_inline)) float back_at(texture2d<float> depth, int2 i, int2 last) {
    return 1.0f - depth.read(uint2(clamp(i, int2(0), last))).x;
}

inline __attribute__((always_inline)) float way(float d) {
    return d;
}

inline __attribute__((always_inline)) float far(S2_Lens lens, float back, float along_var) {
    if (back <= 0.0f) {
        return 1e30f;
    }
    return way(lens.depth.x / (back + lens.depth.y) / along_var) * lens.depth.w;
}

inline __attribute__((always_inline)) float along(S2_Lens lens, float3 d) {
    return max(-dot(d, lens.z.xyz), 0.0001f);
}

inline __attribute__((always_inline)) float ground_far(S2_Lens lens, texture2d<float> depth, float2 uv, float3 d) {
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    float2 at = uv * float2(float2(z)) - 0.5f;
    float2 f = floor(at);
    float2 q = at - f;
    int2 i = int2(int2(f));
    float4 h = float4(back_at(depth, i, z - 1), back_at(depth, i + int2(1, 0), z - 1), back_at(depth, i + int2(0, 1), z - 1), back_at(depth, i + int2(1, 1), z - 1));
    float low = min(min(h.x, h.y), min(h.z, h.w));
    float high = max(max(h.x, h.y), max(h.z, h.w));
    float b = mix(mix(h.x, h.y, q.x), mix(h.z, h.w, q.x), q.y);
    if (high > low * 1.15f) {
        b = select(select(h.w, h.z, q.x < 0.5f), select(h.y, h.x, q.x < 0.5f), q.y < 0.5f);
    }
    return far(lens, b, along(lens, d));
}

inline __attribute__((always_inline)) S4_Place under(S2_Lens lens, S4_Corner corner_var, texture2d<float> depth) {
    float3 up = normalize(lens.up.xyz * (lens.up.w + lens.a.w) + corner_var.still);
    float3 eye = -normalize(corner_var.moved);
    float2 uv = corner_var.position.xy / lens.size_.xy;
    float mesh_ = length(corner_var.moved);
    float flat = dot(up, eye);
    float sea = max(lens.up.w - corner_var.beach.y, 0.01f) / max(flat, 0.002f);
    float bank = ground_far(lens, depth, uv, -eye);
    float over = sea - bank;
    float w = clamp(fwidth(over), 0.002f, 1.0f);
    float3 at = corner_var.moved;
    float3 still = corner_var.still;
    float wet = float(1.0f);
    if ((corner_var.beach.x > 0.0f) && (lens.lost.w < 0.5f)) {
        float s = smoothstep(1.0f, 1.9f, corner_var.beach.x);
        float t = min(sea, bank);
        wet = 1.0f - s * smoothstep(-w, w, select(over, 1000.0f, flat < 0.002f));
        if (t > mesh_) {
            at = (-eye) * mix(mesh_, t, s);
            still = mix(corner_var.still, (-eye) * t, s);
        }
    }
    return S4_Place{at, still, eye, up, uv, mesh_, wet, length(at), dot(up, lens.sun.xyz)};
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float3 decode(float3 c) {
    {
        return from_srgb(c);
    }
}

inline __attribute__((always_inline)) float3 sun_light(Air air) {
    return decode(air.sun.xyz) * air.sun.w * 3.14159f;
}

inline __attribute__((always_inline)) float3 sky_light(Air air) {
    float3 c = decode(air.sky.xyz);
    return mix(c, float3(dot(c, float3(0.3f, 0.6f, 0.1f))), 0.45f) * 3.14159f;
}

inline __attribute__((always_inline)) float3 ray(S2_Lens lens, float2 uv) {
    float2 s = (uv * 2.0f - 1.0f - lens.wide.zw) * lens.wide.xy;
    return normalize(lens.x.xyz * s.x + lens.y.xyz * s.y - lens.z.xyz);
}

inline __attribute__((always_inline)) float2 rows(S2_Lens lens, float2 uv) {
    return select(uv, float2(uv.x, 1.0f - uv.y), lens.rows.x > 0.5f);
}

inline __attribute__((always_inline)) float depth_height(S2_Lens lens, texture2d<float> depth, int2 at) {
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    int2 i = clamp(at, int2(0), z - 1);
    float3 d = ray(lens, rows(lens, (float2(float2(i)) + 0.5f) / float2(float2(z))));
    float back = 1.0f - depth.read(uint2(i)).x;
    if (back <= 1e-7f) {
        return 60000.0f;
    }
    float t = far(lens, back, along(lens, d));
    float c = dot(d, lens.up.xyz) * t;
    return lens.up.w + c + (t * t - c * c) / (2.0f * lens.a.w);
}

inline __attribute__((always_inline)) float4 sheet_at(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float2 uv) {
    float4 s = sheet.sample(sheet_sampler, uv, level(0.0f));
    {
        return float4(s.xyz, depth_height(lens, depth, int2(int2(uv * float2(float2(int2(int(depth.get_width()), int(depth.get_height()))))))));
    }
}

inline __attribute__((always_inline)) bool tells(S2_Lens lens, texture2d<float> depth, float2 uv, float h, float3 d, float dist) {
    if (h > 50000.0f) {
        return false;
    }
    if ((h < (-90.0f)) || (dist > 200000.0f)) {
        return true;
    }
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    float steep = max(-dot(d, normalize(lens.up.xyz * (lens.up.w + lens.a.w) + d * dist)), 0.002f);
    float t = far(lens, back_at(depth, int2(int2(uv * float2(float2(z)))), z - 1), along(lens, d));
    if ((h > 0.0f) && (t < dist * select(0.85f, 0.985f, h > 4.0f))) {
        return false;
    }
    return t < dist * 1.05f + max(-h, 0.0f) * 1.3f / steep;
}

inline __attribute__((always_inline)) float4 corners(texture2d<float> depth, texture2d<float> sheet, float2 uv) {
    int2 z = int2(int(sheet.get_width()), int(sheet.get_height()));
    {
        z = int2(int(depth.get_width()), int(depth.get_height()));
    }
    float2 at = uv * float2(float2(z)) - 0.5f;
    return float4(floor(at), at - floor(at));
}

inline __attribute__((always_inline)) float corner_height(S2_Lens lens, texture2d<float> depth, int2 i) {
    {
        return depth_height(lens, depth, i);
    }
}

inline __attribute__((always_inline)) float shore_mix(float4 h, float2 q) {
    float4 w = float4((1.0f - q.x) * (1.0f - q.y), q.x * (1.0f - q.y), (1.0f - q.x) * q.y, q.x * q.y) * (1.0f - step(float4(50000.0f), h));
    float n = w.x + w.y + w.z + w.w;
    if (n < 0.001f) {
        return -61.0f;
    }
    return dot(clamp(h, float4(-60.0f), float4(60.0f)), w) / n;
}

inline __attribute__((always_inline)) float shore_at(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, float2 uv) {
    float4 at = corners(depth, sheet, uv);
    int2 i = int2(int2(at.xy));
    float4 h = float4(corner_height(lens, depth, i), corner_height(lens, depth, i + int2(1, 0)), corner_height(lens, depth, i + int2(0, 1)), corner_height(lens, depth, i + int2(1, 1)));
    return shore_mix(h, at.zw);
}

inline __attribute__((always_inline)) S2_Far sheet_far(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float2 uv, float3 d, float dist) {
    {
        float4 s = sheet_at(lens, depth, sheet, sheet_sampler, uv);
        if (tells(lens, depth, uv, s.w, d, dist)) {
            return S2_Far{s, shore_at(lens, depth, sheet, uv)};
        }
        return S2_Far{float4(0.0f, 0.0f, 0.0f, 60000.0f), -61.0f};
    }
}

inline __attribute__((always_inline)) bool land_before(S2_Lens lens, texture2d<float> depth, float2 uv, float3 d, float dist) {
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    return far(lens, back_at(depth, int2(int2(uv * float2(float2(z)))), z - 1), along(lens, d)) < dist * 0.85f;
}

inline __attribute__((always_inline)) float2 seen_at(S2_Lens lens, float3 p) {
    return (float2(dot(p, lens.x.xyz), dot(p, lens.y.xyz)) / max(-dot(p, lens.z.xyz), 0.001f) / lens.wide.xy + lens.wide.zw) * 0.5f + 0.5f;
}

inline __attribute__((always_inline)) float3 bed_under(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float3 p, float3 up, float height_var, float2 uv) {
    float2 r = uv;
    float inside = float(0.0f);
    float3 b = p;
    float h = select(min(height_var, -0.5f), -60.0f, height_var > 50000.0f);
    for (int pass = 0, pass_end4 = 3; pass < pass_end4; pass++) {
        b = p + up * h;
        float2 u = seen_at(lens, b);
        float2 e = min(u, 1.0f - u);
        inside = smoothstep(0.002f, 0.05f, min(e.x, e.y));
        if (inside <= 0.0f) {
            return float3(uv, 0.0f);
        }
        r = clamp(rows(lens, u), float2(0.002f), float2(0.998f));
        float a = sheet_at(lens, depth, sheet, sheet_sampler, r).w;
        if (a > (-0.02f)) {
            return float3(uv, 0.0f);
        }
        h = max(a, -9000.0f);
    }
    return float3(r, inside * smoothstep(0.35f, 0.15f, abs(ground_far(lens, depth, r, normalize(b)) / length(b) - 1.0f)));
}

inline __attribute__((always_inline)) S4_Shore shore(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, S4_Place place_var) {
    float4 s = float4(0.0f);
    float h = float(-60.0f);
    float3 below = float3(place_var.uv, 0.0f);
    if (lens.more.x > 0.0f) {
        if (place_var.dist > 80.0f) {
            S2_Far far_var = sheet_far(lens, depth, sheet, sheet_sampler, place_var.uv, -place_var.eye, place_var.dist);
            s = far_var.sheet;
            h = far_var.shore;
            float own = shore_at(lens, depth, sheet, place_var.uv);
            if (((own > 0.0f) && (int2(int(depth.get_width()), int(depth.get_height())).x >= int(lens.size_.x * 0.9f))) && land_before(lens, depth, place_var.uv, -place_var.eye, place_var.dist)) {
                s.w = own;
                h = own;
            }
        } else {
            s = sheet_at(lens, depth, sheet, sheet_sampler, place_var.uv);
            h = shore_at(lens, depth, sheet, place_var.uv);
        }
        if (place_var.dist > 200.0f) {
            below = bed_under(lens, depth, sheet, sheet_sampler, place_var.still, place_var.up, s.w, place_var.uv);
            below.z *= smoothstep(200.0f, 500.0f, place_var.dist);
            if (below.z > 0.0f) {
                float4 there = sheet_at(lens, depth, sheet, sheet_sampler, below.xy);
                if (s.w > 50000.0f) {
                    s = there;
                } else {
                    s = mix(s, there, below.z);
                }
            }
        }
    }
    bool none = s.w > 50000.0f;
    if (none) {
        s = float4(0.0f, 0.0f, 0.0f, -4000.0f);
    }
    return S4_Shore{s, h, below, none};
}

inline __attribute__((always_inline)) float shore_far(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float2 uv, float3 d, float dist) {
)"
R"(    float2 z = float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
    float2 at = uv * z - 0.5f;
    float2 f = floor(at);
    float4 h = float4(60000.0f);
    for (int i = 0, i_end5 = 4; i < i_end5; i++) {
        float2 c = (clamp(f + float2(float(i & 1), float(i >> 1)), float2(0.0f), z - 1.0f) + 0.5f) / z;
        float a = sheet_at(lens, depth, sheet, sheet_sampler, c).w;
        if (tells(lens, depth, c, a, d, dist)) {
            h[i] = a;
        }
    }
    return shore_mix(h, at - f);
}

inline __attribute__((always_inline)) float3 daylight(float3 sun, float3 sky, float mu) {
    return sun * max(mu, 0.0f) * 0.95f + sky;
}

inline __attribute__((always_inline)) float3 sun_under(S2_Lens lens, float3 up) {
    float mu = dot(up, lens.sun.xyz);
    float3 s = (lens.sun.xyz - up * mu) * 0.75f;
    return normalize(s + up * sqrt(max(1.0f - dot(s, s), 0.05f)));
}

inline __attribute__((always_inline)) float3 glow(S2_Lens lens, float3 d, float t, float depth, float3 up, float3 day) {
    float3 light = day * exp((-lens.down.xyz) * depth);
    float3 e = max(lens.lost.xyz - lens.down.xyz * dot(d, up), lens.lost.xyz * 0.12f);
    float3 b = lens.lost.xyz * lens.tint.xyz * exp(1.25f * dot(d, up) / (1.0f + max(dot(d, up), 0.0f)));
    float g = float(0.86f);
    float k = 1.0f + g * g - 2.0f * g * dot(d, sun_under(lens, up));
    float beam = 0.78f * exp((-depth) * 0.018f) * smoothstep(0.02f, 0.3f, dot(up, lens.sun.xyz));
    return light * b * (1.0f + beam * (1.0f - g * g) / (k * sqrt(k)) * 0.24f) * (1.0f - exp((-e) * t)) / e * 0.0796f;
}

inline __attribute__((always_inline)) float3 sky_at(S2_Lens lens, texture2d<float> sky, sampler sky_sampler, float3 r, float3 up, float lod) {
    float z = dot(r, up);
    float3 h = r - up * z;
    float3 s = lens.sun.xyz - up * dot(lens.sun.xyz, up);
    float a = acos(clamp(dot(h, s) / max(length(h) * length(s), 1e-6f), -1.0f, 1.0f)) / 3.1415927f;
    return sky.sample(sky_sampler, float2(a, sqrt(asin(clamp(z, 0.0004f, 1.0f)) / 1.5707963f)), level(lod)).xyz;
}

inline __attribute__((always_inline)) float3 from_below(S2_Lens lens, S4_Light light, texture2d<float> sky, sampler sky_sampler, S4_Place place_var, float3 m, float rough) {
    float3 d = -place_var.eye;
    float3 up = place_var.up;
    float3 day = daylight(light.sun, light.sky, place_var.mu);
    float3 back = reflect(d, m);
    back = back - up * max(dot(back, up) + 0.02f, 0.0f);
    float3 deep = glow(lens, normalize(back), 1000.0f, 0.0f, up, day) * 1.15f;
    float3 side = d - up * dot(d, up);
    side = side / max(length(side), 0.0001f);
    float3 sum = float3(0.0f);
    for (int i = 0, i_end6 = 5; i < i_end6; i++) {
        float3 n = normalize(m + side * (float(i) - 2.0f) * rough * 0.8f);
        float3 r = refract(d, -n, 1.333f);
        float3 l = deep;
        if (dot(r, r) > 0.5f) {
            float ci = max(dot(d, n), 0.0f);
            float ct = dot(r, n);
            float a = (1.333f * ci - ct) / (1.333f * ci + ct);
            float b = (1.333f * ct - ci) / (1.333f * ct + ci);
            float cs = max(dot(r, lens.sun.xyz), 0.0f);
            float3 above = sky_at(lens, sky, sky_sampler, r, up, 1.0f) + light.sun * 0.3183f * (powr(cs, 900.0f) * 60.0f + powr(cs, 60.0f) * 2.6f + powr(cs, 8.0f) * 0.3f);
            l = mix(above * 1.07f, deep, clamp(0.5f * (a * a + b * b), 0.0f, 1.0f));
        }
        sum = sum + l * 0.2f;
    }
    return sum * exp((-lens.lost.xyz) * place_var.dist) + glow(lens, d, place_var.dist, lens.down.w, up, day);
}

inline __attribute__((always_inline)) S4_Foam foam_at(texture2d<float> picture, sampler picture_sampler, float2 p, float2 dx, float2 dy, float2 shift, float2 shift_dx, float2 shift_dy) {
    return S4_Foam{picture.sample(picture_sampler, p / 3.0f + shift, gradient2d(dx / 3.0f + shift_dx, dy / 3.0f + shift_dy)).x, picture.sample(picture_sampler, p.yx / 12.0f + 0.3f, gradient2d(dx.yx / 12.0f, dy.yx / 12.0f)).x, picture.sample(picture_sampler, p / 0.75f, gradient2d(dx / 0.75f, dy / 0.75f)).y};
}

inline __attribute__((always_inline)) float2 covered(S4_Foam f, float much, float pixel) {
    float near = smoothstep(0.02f, 0.004f, pixel);
    float w = mix(f.wide * 0.62f + f.middle * 0.38f, f.wide * 0.5f + f.middle * 0.3f + f.fine * 0.28f, near);
    float c = smoothstep(0.95f - much, 1.25f - much * 0.85f, w + 0.1f) * smoothstep(0.0f, 0.12f, much);
    return float2(mix(c, much * much * 0.8f * (0.45f + f.middle), smoothstep(0.6f, 3.0f, pixel)), mix(0.85f, 0.58f + 0.45f * w * w + 0.2f * f.middle * f.fine + 0.12f * f.wide, smoothstep(0.15f, 0.03f, pixel)));
}

inline __attribute__((always_inline)) float3 bed_light(float3 rgb, float3 light, bool toned) {
    {
        return rgb;
    }
}

inline __attribute__((always_inline)) float4 finished(S4_Seen seen, float3 water, float3 beach_var) {
    float4 run = float4(beach_var * seen.beach.w, seen.beach.w) * seen.fade;
    return mix(float4(water * seen.light.w, seen.light.w), run, seen.share);
}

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

inline __attribute__((always_inline)) float3 kept(Air air, float3 light) {
    return encode(tone(light, air.sky.w > 0.5f));
}

inline __attribute__((always_inline)) float3 through(Air air, float3 light, float metres) {
    float k = exp((-metres) * air.fog.w);
    return light * k + decode(air.fog.xyz) * (1.0f - k);
}

inline __attribute__((always_inline)) float reach_buf0_res(constant float4* waves, float slope, float surf_var) {
    return surf_var * waves[2].x * clamp(4.5f * slope, 0.08f, 0.42f) * smoothstep(0.6f, 0.3f, slope);
}

inline __attribute__((always_inline)) float2 place_buf1(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

inline __attribute__((always_inline)) float2 sheet_uv_buf2(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float caustic_buf3(constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float dw, float foot) {
    float bend = 0.25f * min(dw, 40.0f) * waves[2].x;
    float wide = max(foot, dw * 0.03f);
    float2 lod = float2(log2(max(wide * waves[5].z, 1.0f)), log2(max(wide * waves[6].z, 1.0f)));
    float2 c = q;
    for (int pass = 0, pass_end7 = 3; pass < pass_end7; pass++) {
        c = q + bend * (slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, 2), uint(2), level(lod.x)).xy + slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, 3), uint(3), level(lod.y)).xy);
    }
    float2 east = float2(1.0f, 0.0f);
    float2 north = float2(0.0f, 1.0f);
    for (int band = 2, band_end8 = 4; band < band_end8; band++) {
        float l = select(lod.y, lod.x, band == 2);
        float e = select(9.31f, 58.7f, band == 2) / 170.0f * exp2(l);
        float2 at = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, band), uint(band), level(l)).xy;
        float2 b = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c + float2(e, 0.0f), band), uint(band), level(l)).xy;
        float2 d = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c + float2(0.0f, e), band), uint(band), level(l)).xy;
        east = east - (b - at) * (bend / e);
        north = north - (d - at) * (bend / e);
    }
    return 0.42f + 0.62f * min(1.0f / (max(foot * 2.0f, 0.0f) + abs(east.x * north.y - east.y * north.x) + 0.13f), 4.0f);
}

inline __attribute__((always_inline)) float4 beach_buf4(S2_Lens lens, constant float4* waves, S4_Light light, texture2d<float> sky, sampler sky_sampler, S4_Foam bubbles, float2 slope, float4 film, float pixel, float3 eye, float3 up, float mu) {
    float shines = smoothstep(-0.02f, 0.02f, mu);
    float3 n = normalize(up - waves[0].xyz * slope.x - waves[1].xyz * slope.y);
    float3 ambient = light.sky + light.lamp;
    float nv = clamp(dot(n, eye), 0.004f, 1.0f);
    float mirror = (0.02f + 0.98f * powr(1.0f - nv, 5.0f)) * film.w;
    float3 r = reflect(-eye, n);
    r = normalize(r + up * max(0.0f, 0.01f - dot(r, up)) * 1.4f);
    float3 half_ = normalize(eye + lens.sun.xyz);
    float ch = max(dot(n, half_), 0.001f);
    float c2 = ch * ch;
    float a2 = mix(0.03f, 0.006f, film.w);
    float spread = exp((-(1.0f - c2)) / (c2 * a2)) / (3.14159f * a2 * c2 * c2);
    float glint = min(spread * (0.02f + 0.98f * powr(1.0f - max(dot(eye, half_), 0.0f), 5.0f)) / (4.0f * max(nv, 0.1f) * max(mu, 0.1f)) * max(dot(n, lens.sun.xyz), 0.0f), 6.0f);
    float3 shine = sky_at(lens, sky, sky_sampler, r, up, 1.5f) * mirror + light.sun * glint * shines * film.w;
    float much = min(film.y, 1.0f);
    float c = float(0.0f);
    float thick = float(0.8f);
    if (much > 0.004f) {
        float2 foam = covered(bubbles, much, pixel);
        c = foam.x * 0.94f;
        thick = foam.y;
    }
    float3 white = float3(0.62f, 0.64f, 0.65f) * thick * (light.sun * max(mu * 0.72f + 0.28f, 0.0f) * shines + ambient) / 3.14159f;
    float3 silt = float3(0.2f, 0.2f, 0.16f) * (light.sun * max(mu, 0.0f) + ambient) / 3.14159f;
    float mud = 1.0f - exp((-film.x) * 6.0f);
    float dark = 1.0f - 0.42f * film.z;
    float a = 1.0f - dark * (1.0f - mud) * (1.0f - min(mirror, 1.0f)) * (1.0f - c);
    if (a <= 0.002f) {
        return float4(0.0f);
    }
    return float4(((silt * mud * (1.0f - mirror) + shine) * (1.0f - c) + white * c) / a, a);
}

inline __attribute__((always_inline)) float4 level_at_buf5(constant float4* levels, texture2d<float> bed, float2 q, int l) {
    float2 u = q / (2.0f * exp2(float(2 * l))) + levels[l].xy;
    float2 f = floor(u);
    int2 i = int2(int2(f)) + int2(int2(levels[l].zw)) + 128;
    float2 w = u - f;
    float4 near = mix(cell(bed, i.x, i.y, l), cell(bed, i.x + 1, i.y, l), w.x);
    float4 far_var = mix(cell(bed, i.x, i.y + 1, l), cell(bed, i.x + 1, i.y + 1, l), w.x);
    return mix(near, far_var, w.y);
}

inline __attribute__((always_inline)) float4 both_buf6(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    int l = int(floor(level_));
    float t = smoothstep(0.65f, 1.0f, level_ - float(l));
    float4 h = level_at_buf5(levels, bed, q, l);
    if ((t > 0.0f) && (l < 5)) {
        return mix(h, level_at_buf5(levels, bed, q, l + 1), t);
    }
    return h;
}

inline __attribute__((always_inline)) float2 open_buf7(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise) {
    float4 o = both_buf6(levels, bed, q, level_);
    return float2(o.y, smoothstep(0.35f, 0.8f, o.y) * smoothstep(-0.7f, 0.5f, (-dot(rise, o.zw)) / (length(rise) + 0.004f)));
}

inline __attribute__((always_inline)) float2 beach_open_buf8(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise, float h) {
    float b = max(length(rise), 0.03f);
    float far_var = clamp(h, 0.0f, 2.0f) / b + 6.0f;
    float2 a = (-rise) / b;
    float2 s = float2(-a.y, a.x);
    float2 o = float2(0.0f);
    for (int i = 0, i_end9 = 5; i < i_end9; i++) {
        float k = float(i) - 2.0f;
        o = o + open_buf7(levels, bed, q + (a * (1.0f - 0.09f * k * k) + s * k * 0.45f) * far_var * (1.0f + 0.2f * abs(k)), level_, rise);
    }
    return o * 0.2f;
}

inline __attribute__((always_inline)) float sea_waves_noise_buf9(constant float4* waves, float2 q, int which, float2 wide, float t, uint seed) {
    return noise(int3(int2(int2(waves[21 + which].xy)), 0), float3(waves[13 + which].xy + q / wide, t), seed);
}

inline __attribute__((always_inline)) S5_Swash swash_buf10(constant float4* waves, float2 q, float z, float2 rise, float surf_var, float pixel) {
    float b = length(rise);
    float mean = reach_buf0_res(waves, b, surf_var);
    if ((mean < 0.004f) || (z > mean * 2.2f)) {
        return S5_Swash{float4(0.0f), float2(0.0f)};
)"
R"(    }
    float n = sea_waves_noise_buf9(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf9(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = waves[0].w / 8.98246f + n * 0.55f;
    float near = smoothstep(2.0f, 0.5f, pixel);
    float set = clamp(0.85f + 0.55f * sea_waves_noise_buf9(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.3f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.35f, 1.45f);
    if (near > 0.0f) {
        phase += 0.05f * near * sea_waves_noise_buf9(waves, q, 6, float2(12.0f), phase * 0.3f, 415u);
        set *= 1.0f + near * (0.2f * sea_waves_noise_buf9(waves, q, 6, float2(12.0f), phase * 0.4f, 416u) + 0.13f * sea_waves_noise_buf9(waves, q, 7, float2(6.0f), phase * 0.6f, 417u));
    }
    float u = fract(phase);
    float x = powr(min(u / 0.93f, 1.0f), 0.65f);
    float way_var = 4.0f * x * (1.0f - x);
    float up = smoothstep(0.0f, 0.05f, u) * (1.0f - smoothstep(0.22f, 0.42f, u));
    float top = mean * set * (way_var * 1.06f - 0.06f);
    float s = (top - z) / max(b, 0.02f);
    float wall = max(pixel * 0.7f, 0.03f);
    float share = smoothstep(-wall, wall, s);
    float film = max(top - z, 0.0f) * mix(0.22f, 0.5f, up);
    float foam = share * (mix(0.42f, 1.05f, up) * exp((-max(s, 0.0f)) / mix(0.22f, 1.1f, up)) + mix(0.16f, 0.62f, up) * (1.0f - 0.45f * u) * exp((-max(s, 0.0f)) / 7.0f));
    float edge = mean * (1.28f + 0.18f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), 0.5f, 418u));
    float wet = smoothstep(edge * 1.12f, edge * 0.9f, z);
    return S5_Swash{float4(film, foam, max(wet, share), max(share, wet * mix(0.8f, 0.3f, up) * exp((-2.5f) * max(z - max(top, 0.0f), 0.0f) / mean))), rise / max(b, 0.001f) * (mean / max(b, 0.05f) * way_var)};
}

inline __attribute__((always_inline)) float height_buf11_res(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    return both_buf6(levels, bed, q, level_).x;
}

inline __attribute__((always_inline)) float3 soft_buf12_res(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    float e = exp2(2.0f * floor(level_));
    float a = height_buf11_res(levels, bed, q + float2(-e, -e), level_);
    float b = height_buf11_res(levels, bed, q + float2(e, -e), level_);
    float c = height_buf11_res(levels, bed, q + float2(-e, e), level_);
    float d = height_buf11_res(levels, bed, q + float2(e, e), level_);
    return float3((a + b + c + d) * 0.25f, (b + d - a - c) / (4.0f * e), (c + d - a - b) / (4.0f * e));
}

inline __attribute__((always_inline)) float4 front_buf13(constant float4* waves, float2 q, float soft_var, float wide) {
    float share = smoothstep(8.0f, 3.0f, soft_var) * smoothstep(-0.35f, 0.05f, soft_var) * waves[2].x;
    if (share <= 0.0f) {
        return float4(0.0f);
    }
    float n = sea_waves_noise_buf9(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf9(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = (waves[0].w + 2.0f * sqrt(max(soft_var, 0.0f) / waves[1].w) / waves[2].z) / 8.98246f + n * 0.55f;
    float u = fract(phase);
    float low = max(soft_var, 0.0f);
    float set = clamp(0.8f + 1.15f * sea_waves_noise_buf9(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.6f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.06f, 1.4f);
    float high = min(0.42f * low + 0.1f, 0.8f) * set * share;
    float face = smoothstep(1.0f - wide, 1.0f, u);
    float back = exp((-u) * 4.6f);
    float breaks = smoothstep(2.3f, 1.0f, low) * smoothstep(0.2f, 0.6f, set);
    float e = clamp((u - 1.0f + wide) / wide, 0.0f, 1.0f);
    float grow = float(0.0f);
    if (soft_var > 0.02f) {
        grow = high * (6.0f * e * (1.0f - e) / wide - 4.6f * back) / (sqrt(waves[1].w * soft_var) * waves[2].z * 8.98246f);
    }
    float wash = smoothstep(0.55f, 0.12f, soft_var) * (0.3f + 0.62f * exp((-u) * 2.6f));
    return float4(high * (face + back - 0.22f), share * max(breaks * min(set * 1.25f, 1.2f) * (max(face * face, exp((-u) * 6.5f)) + 0.05f), wash * 1.1f), share * max(breaks, wash * 8.0f), grow);
}

inline __attribute__((always_inline)) float4 surf_buf14(constant float4* waves, float2 q, float soft_var) {
    return front_buf13(waves, q, soft_var, 0.12f);
}

inline __attribute__((always_inline)) float shoal_buf15(constant float4* waves, int band, float d, float open_var) {
    return (1.0f - exp((-max(d, 0.0f)) / waves[3 + band].w)) * select(open_var, mix(0.4f, 1.0f, open_var), band > 2);
}

inline __attribute__((always_inline)) float gust_buf16(constant float4* waves, float2 q, float pixel) {
    float a = smoothstep(400.0f, 130.0f, pixel);
    float b = smoothstep(90.0f, 30.0f, pixel);
    float g = float(0.0f);
    if (a > 0.0f) {
        g += 0.3f * a * sea_waves_noise_buf9(waves, q, 0, float2(1900.0f, 900.0f), waves[0].w * 0.004f, 401u);
    }
    if (b > 0.0f) {
        g += 0.35f * b * sea_waves_noise_buf9(waves, q, 1, float2(430.0f, 270.0f), waves[0].w * 0.012f, 402u);
    }
    return clamp(1.0f + g, 0.5f, 1.5f);
}

inline __attribute__((always_inline)) S5_Slope sloped_buf17(constant float4* waves, texture2d_array<float> moves, sampler moves_sampler, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float d, float pixel, float open_var) {
    float2 s = float2(0.0f);
    float2 v = float2(waves[2].y);
    float foam = float(0.0f);
    float g = gust_buf16(waves, q, pixel);
    for (int band = 0, band_end10 = 5; band < band_end10; band++) {
        float a = shoal_buf15(waves, band, d, open_var) * select(1.0f, g, band > 2);
        float2 u = sheet_uv_buf2(waves, q, band);
        float mean = smoothstep(24.0f, 64.0f, pixel * waves[3 + band].z);
        float4 t = mix(slopes.sample(slopes_sampler, u, uint(band)), float4(0.0f, 0.0f, slopes.sample(slopes_sampler, float2(0.5f), uint(band), level(16.0f)).zw), mean);
        s = s + t.xy * a;
        v = v + max(t.zw - t.xy * t.xy, float2(0.0f)) * a * a;
        if (band < 3) {
            foam += mix(moves.sample(moves_sampler, u, uint(band)).w, moves.sample(moves_sampler, float2(0.5f), uint(band), level(16.0f)).w, mean) * a * a * g;
        }
    }
    return S5_Slope{s * waves[2].x, v * waves[2].x + 2e-5f, foam};
}

inline __attribute__((always_inline)) S4_Seen surface_buf18(S2_Lens lens, constant float4* waves, constant float4* levels, texture2d_array<float> moves, sampler moves_sampler, texture2d_array<float> slopes, sampler slopes_sampler, texture2d<float> bed, texture2d<float> sky, sampler sky_sampler, texture2d<float> bubbles, sampler bubbles_sampler, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, texture2d<float> marks, sampler marks_sampler, S4_Corner corner_var, S4_Place place_var, S4_Light light, bool toned) {
    float3 eye = place_var.eye;
    float3 up = place_var.up;
    float2 uv = place_var.uv;
    float dist = place_var.dist;
    float mu = place_var.mu;
    float pixel = dist * lens.b.w;
    float2 q = place_buf1(waves, place_var.still);
    bool below = lens.lost.w > 0.5f;
    bool has_sheet = lens.more.x > 0.0f;
    S4_Shore coast = shore(lens, depth, sheet, sheet_sampler, place_var);
    float4 ground = coast.sheet;
    float nu = max(dot(up, eye), 0.002f);
    float far_var = float(0.0f);
    if (has_sheet) {
        float high = smoothstep(0.12f, 0.35f, dot(up, eye)) * smoothstep(80.0f, 300.0f, dist);
        if (coast.none) {
            high = 0.0f;
        }
        far_var = max(max(smoothstep(4000.0f, 8000.0f, dist), 1.0f - lens.more.z), high);
    }
    if (lens.rows.y > 0.5f) {
        far_var = 1.0f;
    }
    float deep = float(4000.0f);
    float soft_var = float(4000.0f);
    float2 rise = float2(0.0f);
    float2 open_var = float2(1.0f);
    float level_ = level_of(q, pixel);
    float smooth = min(max(level_, 0.5f) + 1.0f, 5.0f);
    if (far_var < 1.0f) {
        deep = -height_buf11_res(levels, bed, q, level_);
        if ((deep < 20.0f) && (dist < 4000.0f)) {
            float3 b = soft_buf12_res(levels, bed, q, smooth);
            soft_var = -b.x;
            rise = b.yz;
        }
    }
    if (((lens.rows.y <= 0.5f) && (lens.more.z > 0.0f)) && (dist < 20000.0f)) {
        float2 way_var = float2(0.0f);
        if (dist < 4000.0f) {
            way_var = soft_buf12_res(levels, bed, q, smooth).yz;
        }
        open_var = mix(open_buf7(levels, bed, q, level_, way_var), float2(1.0f), smoothstep(10000.0f, 20000.0f, dist));
    }
    if (!has_sheet) {
        ground = float4(0.32f, 0.27f, 0.19f, -deep);
    }
    if (far_var > 0.0f) {
        deep = mix(deep, -ground.w, far_var);
        float2 z = 3.5f / float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
        float around = float(0.0f);
        for (int i = 0, i_end11 = 4; i < i_end11; i++) {
            float2 to = float2(select(-1.0f, 1.0f, i < 2), select(-1.0f, 1.0f, (i & 1) == 0));
            around += shore_far(lens, depth, sheet, sheet_sampler, uv + z * to, -eye, dist);
        }
        soft_var = mix(soft_var, (-0.25f) * around, far_var);
    }
    float4 mark = float4(0.0f, 0.0f, 0.0f, 1.0f);
    if (lens.more.y > 0.0f) {
        mark = marks.sample(marks_sampler, uv, level(0.0f));
    }
    float still = 1.0f - smoothstep(0.0f, 0.35f, mark.x);
    S5_Slope slope = sloped_buf17(waves, moves, moves_sampler, slopes, slopes_sampler, q, max(deep, 60.0f * smoothstep(20.0f, 200.0f, pixel) + 0.02f), pixel, open_var.x);
    float4 surf_var = surf_buf14(waves, q, soft_var) * open_var.y;
    float2 lean_in = clamp(rise * surf_var.w, float2(-0.7f), float2(0.7f)) * smoothstep(3.0f, 0.6f, pixel) * (1.0f - far_var);
    float2 bent = (slope.seen - lean_in) * still;
    float2 rough = slope.rough * still;
    float fall = max(fwidth(deep), fwidth(soft_var));
    float calm = still * mix(1.0f, smoothstep(1.2f, 0.5f, fall * nu / pixel), far_var);
    float face = 0.12f * 8.98f * sqrt(waves[1].w * max(soft_var, 0.02f)) * max(nu, 0.05f) / pixel;
    float foam = (slope.foam + mix(0.1f * surf_var.z, surf_var.y, smoothstep(0.5f, 2.0f, face)) * smoothstep(6.0f, 1.5f, pixel)) * calm;
    float3 m = normalize(up - waves[0].xyz * bent.x - waves[1].xyz * bent.y);
    float behind = ground_far(lens, depth, uv, -eye);
    float3 ground_at = (-eye) * behind;
    float3 wall = cross(dfdx(ground_at), dfdy(ground_at));
    float gentle = smoothstep(0.72f, 0.88f, abs(dot(wall, up)) / max(length(wall), 1e-12f));
    float2 sand_at = place_buf1(waves, ground_at);
    float2 sand_dx = dfdx(sand_at);
    float2 sand_dy = dfdy(sand_at);
    float2 q_dx = dfdx(q);
    float2 q_dy = dfdy(q);
    float2 bent_dx = dfdx(bent) * 0.03f;
    float2 bent_dy = dfdy(bent) * 0.03f;
    float shore_width = fwidth(coast.height);
    float gap = behind - dist;
    float gap_width = fwidth(gap);
    float swell = dot(place_var.at - place_var.still, up);
    float d1 = max(deep, 0.0f);
    float3 down = refract(-eye, m, 0.75f);
    float steep = max(-dot(down, up), 0.25f);
    float4 bed_there = ground;
    if (((dist < 2600.0f) && has_sheet) && (!below)) {
        float2 u = seen_at(lens, place_var.at + down * min(max(d1 + swell, 0.0f) / steep, 60.0f));
        float2 e = min(u, 1.0f - u);
        float2 there = mix(uv, clamp(rows(lens, u), float2(0.002f), float2(0.998f)), smoothstep(0.002f, 0.05f, min(e.x, e.y)));
        bed_there = sheet_at(lens, depth, sheet, sheet_sampler, there);
        if (bed_there.w > swell) {
            bed_there = ground;
        }
    }
    float bed_depth = max(swell - bed_there.w, 0.0f);
    float bed_way = bed_depth / steep;
    float2 bed_at = place_buf1(waves, place_var.at + down * bed_way);
    float2 bed_step = fwidth(bed_at);
    if (below) {
        return S4_Seen{float4(from_below(lens, light, sky, sky_sampler, place_var, m, sqrt((rough.x + rough.y) * 0.5f) + 0.01f), 1.0f), float4(0.0f), 0.0f, 0.0f, m, 0.0f, 0.0f};
    }
    float share = float(0.0f);
    float fade = float(0.0f);
    float4 film = float4(0.0f);
    float wet = place_var.wet;
)"
R"(    if ((((has_sheet && (lens.more.z > 0.0f)) && (!coast.none)) && (corner_var.beach.x > 0.0f)) && (coast.height > (-0.17f))) {
        float2 g = sand_at;
        float wide = behind * lens.b.w;
        float l = level_of(g, wide);
        float2 slant = soft_buf12_res(levels, bed, g, min(max(l, 0.5f) + 1.0f, 5.0f)).yz;
        float h = mix(coast.height, height_buf11_res(levels, bed, g, l), 0.8f);
        S5_Swash swash_var = swash_buf10(waves, g, h, slant, beach_open_buf8(levels, bed, g, l, slant, h).y, wide);
        share = smoothstep(-0.17f, 0.03f, coast.height) * smoothstep(0.0f, 0.3f, corner_var.beach.x);
        float edge = max(length(slant) * wide * 2.0f, 0.004f);
        wet *= 1.0f - share * smoothstep(-edge, edge, coast.height - corner_var.beach.y);
        share *= corner_var.beach.z;
        if (share > 0.0f) {
            S4_Foam picture = foam_at(bubbles, bubbles_sampler, g - swash_var.slip + waves[19].xy * 12.0f, sand_dx, sand_dy, float2(0.0f), float2(0.0f), float2(0.0f));
            film = beach_buf4(lens, waves, light, sky, sky_sampler, picture, slant + bent * 0.12f * min(swash_var.film.x * 12.0f, 1.0f), swash_var.film, wide, eye, up, mu);
        }
        fade = smoothstep(8.5f, 5.0f, place_var.mesh_ * place_var.mesh_ * lens.b.w / max(lens.up.w, 0.3f)) * gentle;
    }
    if (share >= 1.0f) {
        return S4_Seen{float4(0.0f), film, 1.0f, fade, m, 0.0f, dist};
    }
    float cover = float(1.0f);
    if (has_sheet) {
        float w = clamp(shore_width * 0.6f, 0.02f, 30.0f);
        float edge = coast.height;
        if (dist > 30000.0f) {
            float2 z = 1.2f / float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
            for (int i = 0, i_end12 = 4; i < i_end12; i++) {
                float e = shore_at(lens, depth, sheet, uv + z * float2(select(-1.0f, 1.0f, i < 2), select(-1.0f, 1.0f, (i & 1) == 0)));
                if (e > (-60.5f)) {
                    edge = min(edge, e);
                }
            }
            w = clamp(w, 0.02f, 8.0f);
        }
        cover = mix(1.0f, smoothstep(w, -w, edge), smoothstep(500.0f, 2600.0f, dist));
        if (((dist < 500.0f) && (!coast.none)) && (int2(int(depth.get_width()), int(depth.get_height())).x >= int(lens.size_.x * 0.9f))) {
            float g = min(gap_width, pixel / max(dot(up, eye), 0.002f));
            cover *= mix(smoothstep(0.0f, max(g, 0.0001f), gap), 1.0f, smoothstep(300.0f, 500.0f, dist));
        }
        cover *= wet;
        if (cover <= 0.0f) {
            return S4_Seen{float4(0.0f), film, share, fade, m, 0.0f, dist};
        }
    }
    float spread = rough.x + rough.y + 1e-5f;
    float sg = sqrt(spread * 0.5f);
    float3 sun = light.sun;
    float3 ambient = light.sky + light.lamp;
    float shines = smoothstep(-0.02f, 0.02f, mu);
    float mv = dot(m, eye);
    float3 level_eye = eye - up * dot(eye, up);
    level_eye = level_eye / max(length(level_eye), 0.0001f);
    float3 w = normalize(m + level_eye * (spread * 0.5f / (max(mv, 0.0f) + sg * 0.8f + 0.0001f) + max(0.01f - mv, 0.0f) * 1.1f));
    float nv = clamp(dot(w, eye), 0.004f, 1.0f);
    float mirror = 0.02f + 0.98f * powr(1.0f - nv, 5.0f * exp((-2.69f) * sg)) / (1.0f + 22.7f * powr(sg, 1.5f));
    float3 r = reflect(-eye, w);
    r = normalize(r + up * max(0.0f, 0.01f - dot(r, up)) * 1.4f);
    float3 mirrored = sky_at(lens, sky, sky_sampler, r, up, clamp(log2(1.0f + sg * 28.0f), 0.0f, 4.0f));
    float a2 = spread + 3e-5f;
    float3 half_ = normalize(eye + lens.sun.xyz);
    float ch = max(dot(m, half_), 0.001f);
    float c2 = ch * ch;
    float lobe = exp((-(1.0f - c2)) / (c2 * a2)) / (3.14159f * a2 * c2 * c2);
    float ns = dot(m, lens.sun.xyz);
    float part = 0.02f + 0.98f * powr(1.0f - max(dot(eye, half_), 0.0f), 5.0f);
    float3 glitter = sun * min(part * lobe * step(0.0f, ns + sg * 2.0f) / (4.0f * max(nu, sg * 0.75f) * max(mu, sg * 0.75f) + 0.004f) * max(max(ns, 0.0f), sg * 0.35f), 24.0f) * shines;
    float3 day = sun * max(mu, 0.0f) * 0.95f + ambient;
    float3 k = float3(0.34f, 0.055f, 0.022f);
    float3 deep_colour = float3(0.0028f, 0.0125f, 0.0245f) * mix(float3(1.0f), float3(1.5f, 1.6f, 0.95f), smoothstep(120.0f, 8.0f, deep));
    float clear = float(1.0f);
    float crest = clamp((swell + 0.25f) * 1.1f, 0.0f, 1.6f) * waves[2].x;
    float3 thin = float3(0.004f, 0.034f, 0.026f) * crest * (powr(max(dot(-eye, normalize(lens.sun.xyz - up * mu + 0.0001f)), 0.0f), 3.0f) * 1.1f + 0.12f) * (1.0f - 0.6f * nv) * clear;
    float3 body = (deep_colour + float3(0.02f, 0.075f, 0.07f) * clamp(foam, 0.0f, 1.0f) * 0.45f) / 3.14159f * day + thin * (sun + ambient) / 3.14159f;
    float3 water = body;
    float skin = float(1.0f);
    if (((((lens.more.y > 0.0f) && (dist < 6000.0f)) && (ground.w > (-3000.0f))) && (ground.w < 4.0f)) && (mark.w < 0.5f)) {
        float3 to = refract(-eye, normalize(mix(m, up, mix(0.6f, 1.0f, smoothstep(20.0f, 400.0f, dist)))), 0.75f);
        float t = float(0.12f);
        float was = float(0.0f);
        float hit = float(-1.0f);
        float edge = float(1.0f);
        float4 s = float4(0.0f);
        int i = 0;
        while (i < 20) {
            float3 b = place_var.at + to * t;
            float2 u1 = seen_at(lens, b);
            if ((((u1.x < 0.0f) || (u1.y < 0.0f)) || (u1.x > 1.0f)) || (u1.y > 1.0f)) {
                break;
            }
            float2 u2 = rows(lens, u1);
            bool within = (marks.sample(marks_sampler, u2, level(0.0f)).w < 0.5f) && (length(b) > ground_far(lens, depth, u2, normalize(b)));
            if (within) {
                s = sheet_at(lens, depth, sheet, sheet_sampler, u2);
                hit = t;
                edge = min(min(u1.x, 1.0f - u1.x), min(u1.y, 1.0f - u1.y));
            }
            if ((i > 13) || (within && (i < 13))) {
                i = max(i, 13);
                if (within) {
                    t = (was + t) * 0.5f;
                } else {
                    was = t;
                    if (hit > 0.0f) {
                        t = (t + hit) * 0.5f;
                    }
                }
                if (hit < 0.0f) {
                    break;
                }
            } else {
                was = t;
                t *= 1.65f;
                if (t > 70.0f) {
                    break;
                }
            }
            i += 1;
        }
        float back = clamp(ground_far(lens, depth, uv, normalize(place_var.at)) - dist, 0.05f, 70.0f);
        float sure = float(0.0f);
        if (hit > 0.0f) {
            sure = smoothstep(0.0f, 0.08f, edge);
        }
        s = mix(ground, s, sure);
        hit = mix(back, hit, sure);
        float dv = max(swell - max(s.w, -80.0f), 0.0f);
        water = bed_light(s.xyz, day, toned) * 0.8f * exp((-(k + float3(0.0f, 0.006f, 0.016f))) * (dv * 1.1f + hit) - 0.02f * hit) * smoothstep(60.0f, 8.0f, hit) + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * max(dv, hit * 0.5f)));
    } else if ((deep < 90.0f) || (ground.w > (-90.0f))) {
        float3 lit = float3(0.32f, 0.27f, 0.19f) / 3.14159f * day;
        if (ground.w >= (-3000.0f)) {
            lit = bed_light(ground.xyz, day, toned);
        }
        water = lit * exp((-k) * 2.1f * d1) + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * d1));
        float near = smoothstep(2600.0f, 1200.0f, dist) * lens.more.x;
        if (near > 0.0f) {
            float dv = bed_depth;
            if (bed_there.w < (-3000.0f)) {
                near = 0.0f;
            }
            float dm = max(d1 + swell, 0.0f);
            near *= smoothstep(3.0f, 1.6f, dv / (dm + 0.4f)) * max(smoothstep(0.02f, 0.2f, dv / (dm + 0.05f)), smoothstep(0.6f, 0.2f, dm));
            float foot = clamp(max(bed_step.x, bed_step.y) * 0.7f, (dist + bed_way) * lens.b.w * 0.5f / max(nu, 0.08f), 1.0f);
            float net = float(1.0f);
            if ((dv > 0.02f) && (foot < 0.35f)) {
                float gathered = caustic_buf3(waves, slopes, slopes_sampler, bed_at + place_buf1(waves, lens.sun.xyz) * dv * 0.75f, dv, foot);
                net = mix(1.0f, gathered, smoothstep(0.35f, 0.06f, foot) * smoothstep(0.0f, 0.25f, dv) * exp((-dv) * 0.06f) * smoothstep(0.02f, 0.2f, mu));
            }
            skin = mix(1.0f, smoothstep(0.0f, 0.03f + pixel * 0.5f, dv), near);
            foam += smoothstep(0.1f, 0.015f, dv) * surf_var.z * 0.55f * near * (1.0f - smoothstep(0.45f, 0.25f, deep) * smoothstep(0.01f, 0.05f, reach_buf0_res(waves, length(rise), open_var.y)));
            float3 bed_seen = bed_light(bed_there.xyz, day, toned) * net * mix(1.0f, 0.62f, smoothstep(0.0f, 0.05f, dv)) * exp((-k) * dv * 1.1f - (k + 0.02f) * bed_way);
            water = mix(water, bed_seen + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * dv)), near);
        }
    }
    float3 l = water * (1.0f - mirror) + (mirrored * mirror + glitter) * mix(0.35f, 1.0f, skin);
    float much = min(max(foam, 0.0f), mix(0.86f, 1.0f, smoothstep(0.01f, 0.2f, pixel)));
    if (much > 0.004f) {
        float2 c = covered(foam_at(bubbles, bubbles_sampler, q + waves[19].xy * 12.0f, q_dx, q_dy, bent * 0.03f, bent_dx, bent_dy), much, pixel);
        float3 n = normalize(mix(up, m, 1.3f));
        l = mix(l, float3(0.62f, 0.64f, 0.65f) * c.y * (sun * max(dot(n, lens.sun.xyz) * 0.72f + 0.28f, 0.0f) * shines + ambient) / 3.14159f, c.x * 0.94f);
    }
    l = mix(l, float3(0.62f, 0.68f, 0.72f) * day / 3.14159f, mark.x * smoothstep(0.5f, 4.0f, pixel));
    float radius = lens.a.w;
    float sag = float(0.0f);
    if (radius < 500000000.0f) {
        sag = (radius - length(lens.up.xyz * (lens.up.w + radius) + place_var.still)) / max(dot(up, eye), 0.12f) * smoothstep(20000.0f, 100000.0f, dist);
    }
    return S4_Seen{float4(l, cover), film, share, fade, m, clamp(1.0f / spread, 12.0f, 400.0f), max(dist - sag, dist * 0.5f)};
}

vertex Corner vs_main(uint i_in [[vertex_id]]) {
    int i = int(i_in);
    float2 uv = float2(float((i << 1) & 2), float(i & 2));
    return Corner{float4(uv * 2.0f - 1.0f, 0.0f, 1.0f), uv};
}

inline __attribute__((always_inline)) float2 place_buf0(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

inline __attribute__((always_inline)) float2 sheet_uv_buf1(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float caustic_buf2(constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float dw, float foot) {
    float bend = 0.25f * min(dw, 40.0f) * waves[2].x;
    float wide = max(foot, dw * 0.03f);
    float2 lod = float2(log2(max(wide * waves[5].z, 1.0f)), log2(max(wide * waves[6].z, 1.0f)));
    float2 c = q;
    for (int pass = 0, pass_end13 = 3; pass < pass_end13; pass++) {
        c = q + bend * (slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, 2), uint(2), level(lod.x)).xy + slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, 3), uint(3), level(lod.y)).xy);
    }
    float2 east = float2(1.0f, 0.0f);
    float2 north = float2(0.0f, 1.0f);
    for (int band = 2, band_end14 = 4; band < band_end14; band++) {
        float l = select(lod.y, lod.x, band == 2);
        float e = select(9.31f, 58.7f, band == 2) / 170.0f * exp2(l);
        float2 at = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, band), uint(band), level(l)).xy;
        float2 b = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c + float2(e, 0.0f), band), uint(band), level(l)).xy;
        float2 d = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c + float2(0.0f, e), band), uint(band), level(l)).xy;
        east = east - (b - at) * (bend / e);
        north = north - (d - at) * (bend / e);
    }
    return 0.42f + 0.62f * min(1.0f / (max(foot * 2.0f, 0.0f) + abs(east.x * north.y - east.y * north.x) + 0.13f), 4.0f);
}

)"
R"(inline __attribute__((always_inline)) float3 left_buf3(S2_Lens lens, constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, texture2d<float> depth, float2 uv) {
    float3 d = ray(lens, uv);
    float t = min(ground_far(lens, depth, rows(lens, uv), d), 10000.0f);
    float3 p = d * t;
    float3 up = lens.up.xyz;
    float z = max(lens.down.w - dot(p, up), 0.0f);
    float foot = t * lens.b.w;
    float3 s = sun_under(lens, up);
    float3 n = cross(dfdx(p), dfdy(p));
    n = n * (select(1.0f, -1.0f, dot(n, d) > 0.0f) / max(length(n), 1e-9f));
    float net = float(1.0f);
    if (((z > 0.05f) && (z < 60.0f)) && (t < 200.0f)) {
        float gathered = caustic_buf2(waves, slopes, slopes_sampler, place_buf0(waves, p + s * (z / max(dot(s, up), 0.35f))), z, foot);
        net = mix(1.0f, gathered, smoothstep(0.0f, 0.4f, z) * exp((-z) * (0.03f + 0.15f * lens.lost.y)) * smoothstep(0.6f, 0.15f, foot) * smoothstep(0.02f, 0.2f, lens.sun.w) * smoothstep(-0.2f, 0.3f, dot(n, up)) * smoothstep(0.0f, 0.25f, dot(n, s)));
    }
    return exp((-lens.lost.xyz) * t - lens.down.xyz * z) * net;
}

fragment float4 fs_main(Corner corner_var [[stage_in]], constant S2_Lens& lens [[buffer(1)]], constant float4* waves [[buffer(2)]], texture2d_array<float> slopes [[texture(1)]], sampler slopes_sampler [[sampler(1)]], texture2d<float> depth [[texture(5)]]) {
    return float4(encode(left_buf3(lens, waves, slopes, slopes_sampler, depth, corner_var.uv)), 1.0f);
}

inline __attribute__((always_inline)) float3 sky_way(float2 uv) {
    float turn = uv.x * 3.1415927f;
    float high = uv.y * uv.y * 1.5707963f;
    return float3(cos(high) * cos(turn), sin(high), cos(high) * sin(turn));
}

inline __attribute__((always_inline)) float3 sky_star(float mu) {
    return float3(sqrt(max(0.0f, 1.0f - mu * mu)), mu, 0.0f);
}
#else
struct S2_Lens {
    float4x4 clip;
    float4 wide;
    float4 x;
    float4 y;
    float4 z;
    float4 depth;
    float4 up;
    float4 a;
    float4 b;
    float4 sun;
    float4 grid;
    float4 size_;
    float4 down;
    float4 lost;
    float4 more;
    float4 rows;
    float4 tint;
};

struct S4_Corner {
    float4 position [[position]];
    float3 still [[user(locn0)]];
    float3 moved [[user(locn1)]];
    float3 beach [[user(locn2)]];
};

struct S4_Place {
    float3 at;
    float3 still;
    float3 eye;
    float3 up;
    float2 uv;
    float mesh_;
    float wet;
    float dist;
    float mu;
};

struct Air {
    float4 sun;
    float4 sky;
    float4 fog;
    float4 zenith;
    float4 glow;
};

struct S2_Far {
    float4 sheet;
    float shore;
};

struct S4_Shore {
    float4 sheet;
    float height;
    float3 under;
    bool none;
};

struct S5_Slope {
    float2 seen;
    float2 rough;
    float foam;
};

struct S4_Light {
    float3 sun;
    float3 sky;
    float3 lamp;
};

struct S5_Swash {
    float4 film;
    float2 slip;
};

struct S4_Foam {
    float wide;
    float middle;
    float fine;
};

struct S4_Seen {
    float4 light;
    float4 beach;
    float share;
    float fade;
    float3 normal;
    float sharp;
    float air;
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

inline __attribute__((always_inline)) float level_of(float2 q, float step_) {
    float d = max(abs(q.x), abs(q.y));
    return clamp(max(log2(max(d, 1.0f) / 104.0f) * 0.5f + 1.0f, log2(max(step_, 2.0f) / 2.0f) * 0.5f), 0.0f, 5.0f);
}

inline __attribute__((always_inline)) float4 cell(texture2d<float> bed, int x, int y, int l) {
    return bed.read(uint2(int2((x & 127) + l * 128, y & 127)));
}

inline __attribute__((always_inline)) float3 three(uint h) {
    return float3(float(h & 1023u), float((h >> 10) & 1023u), float((h >> 20) & 1023u)) / 1023.0f;
}

inline __attribute__((always_inline)) uint hashed(int3 p, uint seed) {
    uint h = seed * uint(2654435761u);
    h = (h ^ uint(p.x)) * uint(2246822519u);
    h = h ^ (h >> 15);
    h = (h ^ uint(p.y)) * uint(3266489917u);
    h = h ^ (h >> 13);
    h = (h ^ uint(p.z)) * uint(668265263);
    h = h ^ (h >> 16);
    return (h * uint(374761393)) ^ (h >> 11);
}

inline __attribute__((always_inline)) float noise(int3 cell_var, float3 f, uint seed) {
    float3 whole = floor(f);
    int3 from = cell_var + int3(int3(whole));
    float3 w = f - whole;
    float3 u = w * w * w * (w * (w * 6.0f - 15.0f) + 10.0f);
    float v = float(0.0f);
    for (int k = 0, k_end1 = 8; k < k_end1; k++) {
        int3 c = int3(k & 1, (k >> 1) & 1, k >> 2);
        float3 at = float3(float3(c));
        float3 m = mix(1.0f - u, u, at);
        v += m.x * m.y * m.z * dot(three(hashed(from + c, seed)) * 2.0f - 1.0f, w - at);
    }
    return v * 1.5f;
}

inline __attribute__((always_inline)) float3 sea_space_place(float3 p) {
    return p;
}

inline __attribute__((always_inline)) float reach_buf0(constant float4* waves, float slope, float surf_var) {
    return surf_var * waves[2].x * clamp(4.5f * slope, 0.08f, 0.42f) * smoothstep(0.6f, 0.3f, slope);
}

inline __attribute__((always_inline)) float sea_waves_noise_buf1(constant float4* waves, float2 q, int which, float2 wide, float t, uint seed) {
    return noise(int3(int2(int2(waves[21 + which].xy)), 0), float3(waves[13 + which].xy + q / wide, t), seed);
}

inline __attribute__((always_inline)) float4 front_buf2(constant float4* waves, float2 q, float soft_var, float wide) {
    float share = smoothstep(8.0f, 3.0f, soft_var) * smoothstep(-0.35f, 0.05f, soft_var) * waves[2].x;
    if (share <= 0.0f) {
        return float4(0.0f);
    }
    float n = sea_waves_noise_buf1(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf1(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = (waves[0].w + 2.0f * sqrt(max(soft_var, 0.0f) / waves[1].w) / waves[2].z) / 8.98246f + n * 0.55f;
    float u = fract(phase);
    float low = max(soft_var, 0.0f);
    float set = clamp(0.8f + 1.15f * sea_waves_noise_buf1(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.6f * sea_waves_noise_buf1(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.06f, 1.4f);
    float high = min(0.42f * low + 0.1f, 0.8f) * set * share;
    float face = smoothstep(1.0f - wide, 1.0f, u);
    float back = exp((-u) * 4.6f);
    float breaks = smoothstep(2.3f, 1.0f, low) * smoothstep(0.2f, 0.6f, set);
    float e = clamp((u - 1.0f + wide) / wide, 0.0f, 1.0f);
    float grow = float(0.0f);
    if (soft_var > 0.02f) {
        grow = high * (6.0f * e * (1.0f - e) / wide - 4.6f * back) / (sqrt(waves[1].w * soft_var) * waves[2].z * 8.98246f);
    }
    float wash = smoothstep(0.55f, 0.12f, soft_var) * (0.3f + 0.62f * exp((-u) * 2.6f));
    return float4(high * (face + back - 0.22f), share * max(breaks * min(set * 1.25f, 1.2f) * (max(face * face, exp((-u) * 6.5f)) + 0.05f), wash * 1.1f), share * max(breaks, wash * 8.0f), grow);
}

inline __attribute__((always_inline)) float shoal_buf3(constant float4* waves, int band, float d, float open_var) {
    return (1.0f - exp((-max(d, 0.0f)) / waves[3 + band].w)) * select(open_var, mix(0.4f, 1.0f, open_var), band > 2);
}

inline __attribute__((always_inline)) float2 sheet_uv_buf4(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float gust_buf5(constant float4* waves, float2 q, float pixel) {
    float a = smoothstep(400.0f, 130.0f, pixel);
    float b = smoothstep(90.0f, 30.0f, pixel);
    float g = float(0.0f);
    if (a > 0.0f) {
        g += 0.3f * a * sea_waves_noise_buf1(waves, q, 0, float2(1900.0f, 900.0f), waves[0].w * 0.004f, 401u);
    }
    if (b > 0.0f) {
        g += 0.35f * b * sea_waves_noise_buf1(waves, q, 1, float2(430.0f, 270.0f), waves[0].w * 0.012f, 402u);
    }
    return clamp(1.0f + g, 0.5f, 1.5f);
}

inline __attribute__((always_inline)) float3 moved_buf6(constant float4* waves, texture2d_array<float> sheet, sampler sheet_sampler, float2 q, float d, float soft_var, float spacing, float2 open_var, float slope) {
    float3 m = float3(0.0f);
    float g = gust_buf5(waves, q, spacing);
    for (int band = 0, band_end2 = 5; band < band_end2; band++) {
        float lod = log2(max(spacing * waves[3 + band].z, 0.001f)) + 1.5f;
        if (lod <= 7.0f) {
            m = m + sheet.sample(sheet_sampler, sheet_uv_buf4(waves, q, band), uint(band), level(max(lod, 0.0f))).xyz * shoal_buf3(waves, band, d, open_var.x) * select(1.0f, g, band > 2);
        }
    }
    m = m * waves[2].x;
    if ((spacing < 8.0f) && (soft_var < 14.0f)) {
        float wide = max(0.12f, 3.0f * spacing * slope / (sqrt(waves[1].w * max(soft_var, 0.05f)) * waves[2].z * 8.98246f));
        m.z += front_buf2(waves, q, soft_var, min(wide, 0.6f)).x * open_var.y * smoothstep(8.0f, 2.5f, spacing) * smoothstep(0.9f, 0.4f, wide);
    }
    m.z = max(m.z, (-0.6f) * max(d, 0.0f));
    return m;
}

inline __attribute__((always_inline)) float4 level_at_buf7(constant float4* levels, texture2d<float> bed, float2 q, int l) {
    float2 u = q / (2.0f * exp2(float(2 * l))) + levels[l].xy;
    float2 f = floor(u);
    int2 i = int2(int2(f)) + int2(int2(levels[l].zw)) + 128;
    float2 w = u - f;
    float4 near = mix(cell(bed, i.x, i.y, l), cell(bed, i.x + 1, i.y, l), w.x);
    float4 far_var = mix(cell(bed, i.x, i.y + 1, l), cell(bed, i.x + 1, i.y + 1, l), w.x);
    return mix(near, far_var, w.y);
}

inline __attribute__((always_inline)) float4 both_buf8(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    int l = int(floor(level_));
    float t = smoothstep(0.65f, 1.0f, level_ - float(l));
    float4 h = level_at_buf7(levels, bed, q, l);
    if ((t > 0.0f) && (l < 5)) {
        return mix(h, level_at_buf7(levels, bed, q, l + 1), t);
    }
    return h;
}

inline __attribute__((always_inline)) float2 open_buf9(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise) {
    float4 o = both_buf8(levels, bed, q, level_);
    return float2(o.y, smoothstep(0.35f, 0.8f, o.y) * smoothstep(-0.7f, 0.5f, (-dot(rise, o.zw)) / (length(rise) + 0.004f)));
}

inline __attribute__((always_inline)) float2 beach_open_buf10(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise, float h) {
    float b = max(length(rise), 0.03f);
    float far_var = clamp(h, 0.0f, 2.0f) / b + 6.0f;
    float2 a = (-rise) / b;
    float2 s = float2(-a.y, a.x);
    float2 o = float2(0.0f);
    for (int i = 0, i_end3 = 5; i < i_end3; i++) {
        float k = float(i) - 2.0f;
        o = o + open_buf9(levels, bed, q + (a * (1.0f - 0.09f * k * k) + s * k * 0.45f) * far_var * (1.0f + 0.2f * abs(k)), level_, rise);
    }
    return o * 0.2f;
}

inline __attribute__((always_inline)) float height_buf11(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    return both_buf8(levels, bed, q, level_).x;
}

inline __attribute__((always_inline)) float3 soft_buf12(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    float e = exp2(2.0f * floor(level_));
    float a = height_buf11(levels, bed, q + float2(-e, -e), level_);
    float b = height_buf11(levels, bed, q + float2(e, -e), level_);
    float c = height_buf11(levels, bed, q + float2(-e, e), level_);
    float d = height_buf11(levels, bed, q + float2(e, e), level_);
    return float3((a + b + c + d) * 0.25f, (b + d - a - c) / (4.0f * e), (c + d - a - b) / (4.0f * e));
}

inline __attribute__((always_inline)) float2 place_buf13(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

inline __attribute__((always_inline)) S4_Corner corner_buf14(S2_Lens lens, constant float4* waves, constant float4* levels, texture2d_array<float> moves, sampler moves_sampler, texture2d<float> bed, int index, int instance) {
    int r = index / 33;
    int s = (index % 33) + (int(lens.grid.w) + instance) * 32;
)"
R"(    float arc = select(min(exp((lens.grid.y + float(r)) * lens.grid.x), lens.grid.z), 0.0f, r == 0);
    float turn = 6.2831855f * float(s) / lens.size_.z;
    float radius = lens.a.w;
    float t = arc / radius;
    float t2 = t * t;
    float along_var = select(radius * sin(t), arc * (1.0f - t2 * (1.0f - t2 * 0.05f) / 6.0f), t < 0.25f);
    float down = select(radius * (1.0f - cos(t)), arc * t * 0.5f * (1.0f - t2 * (1.0f - t2 / 30.0f) / 12.0f), t < 0.25f);
    float3 side = lens.a.xyz * cos(turn) + lens.b.xyz * sin(turn);
    float3 p = side * along_var - lens.up.xyz * (lens.up.w + down);
    float3 up = normalize(lens.up.xyz * (radius - down) + side * along_var);
    float l = length(p);
    float space = max(arc * lens.grid.x, 0.02f);
    float nearer = float(0.0f);
    float3 m = float3(0.0f);
    float3 beach_var = float3(0.0f, 0.0f, 1.0f);
    if ((l < 20000.0f) && (lens.more.z > 0.0f)) {
        float2 q = place_buf13(waves, p);
        float level_ = level_of(q, space);
        float d = -height_buf11(levels, bed, q, level_);
        float soft_var = float(20.0f);
        float2 rise = float2(0.0f);
        if ((d < 20.0f) && (space < 8.0f)) {
            float3 b = soft_buf12(levels, bed, q, min(level_ + 1.0f, 5.0f));
            soft_var = -b.x;
            rise = b.yz;
        }
        float2 open_var = float2(0.0f);
        if (d < 0.3f) {
            open_var = beach_open_buf10(levels, bed, q, level_, rise, -d);
        } else {
            open_var = open_buf9(levels, bed, q, level_, rise);
        }
        m = moved_buf6(waves, moves, moves_sampler, q, d, soft_var, space, open_var, length(rise)) * smoothstep(20000.0f, 8000.0f, l);
        if (((d < 0.9f) && (space < 8.0f)) && (lens.more.x > 0.0f)) {
            float b = length(rise);
            float reach_var = reach_buf0(waves, b, open_var.y);
            float top = (1.0f - lens.rows.z) * 2.6f * reach_var * smoothstep(16.0f, 9.0f, l * l * lens.b.w / max(lens.up.w, 0.3f));
            float z = -d;
            float lift = smoothstep(0.008f, 0.02f, reach_var);
            float share = smoothstep(0.02f, 0.05f, reach_var);
            beach_var = float3(0.0f, m.z * (1.0f - share), share);
            if (((lift > 0.0f) && (top > 0.01f)) && (z < top)) {
                float on = smoothstep(0.4f, 0.1f, d) * lift;
                beach_var.x = smoothstep(0.7f, 0.4f, d) + smoothstep(0.1f, -0.05f, d);
                m.x *= 1.0f - on;
                m.y *= 1.0f - on;
                float lie = z + (0.08f + space * (0.03f + 0.6f * min(b, 0.3f))) * on;
                float eye = lens.up.w - 0.03f;
                if (z < eye) {
                    lie = min(lie, mix(z, eye, 0.7f));
                }
                m.z = mix(m.z, max(m.z, lie), lift);
                nearer = lift * mix(0.5f * smoothstep(0.9f, 0.5f, d), 1.0f, on) * min(0.3f + 0.02f * l, 0.3f * l);
            }
        }
    }
    float3 moved_var = p + waves[0].xyz * m.x + waves[1].xyz * m.y + up * m.z;
    float4 at = lens.clip * float4(sea_space_place(moved_var * (1.0f - nearer / max(length(moved_var), 0.001f)) / lens.depth.w), 1.0f);
    at.z -= at.w * 8e-7f * smoothstep(800.0f, 3000.0f, l);
    at.z = min(at.z, at.w * 0.9999995f);
    return S4_Corner{at, p, moved_var, beach_var};
}

inline __attribute__((always_inline)) float back_at(texture2d<float> depth, int2 i, int2 last) {
    return 1.0f - depth.read(uint2(clamp(i, int2(0), last))).x;
}

inline __attribute__((always_inline)) float way(float d) {
    return d;
}

inline __attribute__((always_inline)) float far(S2_Lens lens, float back, float along_var) {
    if (back <= 0.0f) {
        return 1e30f;
    }
    return way(lens.depth.x / (back + lens.depth.y) / along_var) * lens.depth.w;
}

inline __attribute__((always_inline)) float along(S2_Lens lens, float3 d) {
    return max(-dot(d, lens.z.xyz), 0.0001f);
}

inline __attribute__((always_inline)) float ground_far(S2_Lens lens, texture2d<float> depth, float2 uv, float3 d) {
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    float2 at = uv * float2(float2(z)) - 0.5f;
    float2 f = floor(at);
    float2 q = at - f;
    int2 i = int2(int2(f));
    float4 h = float4(back_at(depth, i, z - 1), back_at(depth, i + int2(1, 0), z - 1), back_at(depth, i + int2(0, 1), z - 1), back_at(depth, i + int2(1, 1), z - 1));
    float low = min(min(h.x, h.y), min(h.z, h.w));
    float high = max(max(h.x, h.y), max(h.z, h.w));
    float b = mix(mix(h.x, h.y, q.x), mix(h.z, h.w, q.x), q.y);
    if (high > low * 1.15f) {
        b = select(select(h.w, h.z, q.x < 0.5f), select(h.y, h.x, q.x < 0.5f), q.y < 0.5f);
    }
    return far(lens, b, along(lens, d));
}

inline __attribute__((always_inline)) S4_Place under(S2_Lens lens, S4_Corner corner_var, texture2d<float> depth) {
    float3 up = normalize(lens.up.xyz * (lens.up.w + lens.a.w) + corner_var.still);
    float3 eye = -normalize(corner_var.moved);
    float2 uv = corner_var.position.xy / lens.size_.xy;
    float mesh_ = length(corner_var.moved);
    float flat = dot(up, eye);
    float sea = max(lens.up.w - corner_var.beach.y, 0.01f) / max(flat, 0.002f);
    float bank = ground_far(lens, depth, uv, -eye);
    float over = sea - bank;
    float w = clamp(fwidth(over), 0.002f, 1.0f);
    float3 at = corner_var.moved;
    float3 still = corner_var.still;
    float wet = float(1.0f);
    if ((corner_var.beach.x > 0.0f) && (lens.lost.w < 0.5f)) {
        float s = smoothstep(1.0f, 1.9f, corner_var.beach.x);
        float t = min(sea, bank);
        wet = 1.0f - s * smoothstep(-w, w, select(over, 1000.0f, flat < 0.002f));
        if (t > mesh_) {
            at = (-eye) * mix(mesh_, t, s);
            still = mix(corner_var.still, (-eye) * t, s);
        }
    }
    return S4_Place{at, still, eye, up, uv, mesh_, wet, length(at), dot(up, lens.sun.xyz)};
}

inline __attribute__((always_inline)) float3 decode(float3 c) {
    return c * c;
}

inline __attribute__((always_inline)) float3 sun_light(Air air) {
    return decode(air.sun.xyz) * air.sun.w * 3.14159f;
}

inline __attribute__((always_inline)) float3 sky_light(Air air) {
    float3 c = decode(air.sky.xyz);
    return mix(c, float3(dot(c, float3(0.3f, 0.6f, 0.1f))), 0.45f) * 3.14159f;
}

inline __attribute__((always_inline)) float3 ray(S2_Lens lens, float2 uv) {
    float2 s = (uv * 2.0f - 1.0f - lens.wide.zw) * lens.wide.xy;
    return normalize(lens.x.xyz * s.x + lens.y.xyz * s.y - lens.z.xyz);
}

inline __attribute__((always_inline)) float2 rows(S2_Lens lens, float2 uv) {
    return select(uv, float2(uv.x, 1.0f - uv.y), lens.rows.x > 0.5f);
}

inline __attribute__((always_inline)) float depth_height(S2_Lens lens, texture2d<float> depth, int2 at) {
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    int2 i = clamp(at, int2(0), z - 1);
    float3 d = ray(lens, rows(lens, (float2(float2(i)) + 0.5f) / float2(float2(z))));
    float back = 1.0f - depth.read(uint2(i)).x;
    if (back <= 1e-7f) {
        return 60000.0f;
    }
    float t = far(lens, back, along(lens, d));
    float c = dot(d, lens.up.xyz) * t;
    return lens.up.w + c + (t * t - c * c) / (2.0f * lens.a.w);
}

inline __attribute__((always_inline)) float4 sheet_at(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float2 uv) {
    float4 s = sheet.sample(sheet_sampler, uv, level(0.0f));
    {
        return float4(s.xyz, depth_height(lens, depth, int2(int2(uv * float2(float2(int2(int(depth.get_width()), int(depth.get_height()))))))));
    }
}

inline __attribute__((always_inline)) bool tells(S2_Lens lens, texture2d<float> depth, float2 uv, float h, float3 d, float dist) {
    if (h > 50000.0f) {
        return false;
    }
    if ((h < (-90.0f)) || (dist > 200000.0f)) {
        return true;
    }
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    float steep = max(-dot(d, normalize(lens.up.xyz * (lens.up.w + lens.a.w) + d * dist)), 0.002f);
    float t = far(lens, back_at(depth, int2(int2(uv * float2(float2(z)))), z - 1), along(lens, d));
    if ((h > 0.0f) && (t < dist * select(0.85f, 0.985f, h > 4.0f))) {
        return false;
    }
    return t < dist * 1.05f + max(-h, 0.0f) * 1.3f / steep;
}

inline __attribute__((always_inline)) float4 corners(texture2d<float> depth, texture2d<float> sheet, float2 uv) {
    int2 z = int2(int(sheet.get_width()), int(sheet.get_height()));
    {
        z = int2(int(depth.get_width()), int(depth.get_height()));
    }
    float2 at = uv * float2(float2(z)) - 0.5f;
    return float4(floor(at), at - floor(at));
}

inline __attribute__((always_inline)) float corner_height(S2_Lens lens, texture2d<float> depth, int2 i) {
    {
        return depth_height(lens, depth, i);
    }
}

inline __attribute__((always_inline)) float shore_mix(float4 h, float2 q) {
    float4 w = float4((1.0f - q.x) * (1.0f - q.y), q.x * (1.0f - q.y), (1.0f - q.x) * q.y, q.x * q.y) * (1.0f - step(float4(50000.0f), h));
    float n = w.x + w.y + w.z + w.w;
    if (n < 0.001f) {
        return -61.0f;
    }
    return dot(clamp(h, float4(-60.0f), float4(60.0f)), w) / n;
}

inline __attribute__((always_inline)) float shore_at(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, float2 uv) {
    float4 at = corners(depth, sheet, uv);
    int2 i = int2(int2(at.xy));
    float4 h = float4(corner_height(lens, depth, i), corner_height(lens, depth, i + int2(1, 0)), corner_height(lens, depth, i + int2(0, 1)), corner_height(lens, depth, i + int2(1, 1)));
    return shore_mix(h, at.zw);
}

inline __attribute__((always_inline)) S2_Far sheet_far(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float2 uv, float3 d, float dist) {
    {
        float4 s = sheet_at(lens, depth, sheet, sheet_sampler, uv);
        if (tells(lens, depth, uv, s.w, d, dist)) {
            return S2_Far{s, shore_at(lens, depth, sheet, uv)};
        }
        return S2_Far{float4(0.0f, 0.0f, 0.0f, 60000.0f), -61.0f};
    }
}

inline __attribute__((always_inline)) bool land_before(S2_Lens lens, texture2d<float> depth, float2 uv, float3 d, float dist) {
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    return far(lens, back_at(depth, int2(int2(uv * float2(float2(z)))), z - 1), along(lens, d)) < dist * 0.85f;
}

inline __attribute__((always_inline)) float2 seen_at(S2_Lens lens, float3 p) {
    return (float2(dot(p, lens.x.xyz), dot(p, lens.y.xyz)) / max(-dot(p, lens.z.xyz), 0.001f) / lens.wide.xy + lens.wide.zw) * 0.5f + 0.5f;
}

inline __attribute__((always_inline)) float3 bed_under(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float3 p, float3 up, float height_var, float2 uv) {
    float2 r = uv;
    float inside = float(0.0f);
    float3 b = p;
    float h = select(min(height_var, -0.5f), -60.0f, height_var > 50000.0f);
    for (int pass = 0, pass_end4 = 3; pass < pass_end4; pass++) {
        b = p + up * h;
        float2 u = seen_at(lens, b);
        float2 e = min(u, 1.0f - u);
        inside = smoothstep(0.002f, 0.05f, min(e.x, e.y));
        if (inside <= 0.0f) {
            return float3(uv, 0.0f);
        }
        r = clamp(rows(lens, u), float2(0.002f), float2(0.998f));
        float a = sheet_at(lens, depth, sheet, sheet_sampler, r).w;
        if (a > (-0.02f)) {
            return float3(uv, 0.0f);
        }
        h = max(a, -9000.0f);
    }
    return float3(r, inside * smoothstep(0.35f, 0.15f, abs(ground_far(lens, depth, r, normalize(b)) / length(b) - 1.0f)));
}

inline __attribute__((always_inline)) S4_Shore shore(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, S4_Place place_var) {
    float4 s = float4(0.0f);
    float h = float(-60.0f);
    float3 below = float3(place_var.uv, 0.0f);
    if (lens.more.x > 0.0f) {
        if (place_var.dist > 80.0f) {
            S2_Far far_var = sheet_far(lens, depth, sheet, sheet_sampler, place_var.uv, -place_var.eye, place_var.dist);
)"
R"(            s = far_var.sheet;
            h = far_var.shore;
            float own = shore_at(lens, depth, sheet, place_var.uv);
            if (((own > 0.0f) && (int2(int(depth.get_width()), int(depth.get_height())).x >= int(lens.size_.x * 0.9f))) && land_before(lens, depth, place_var.uv, -place_var.eye, place_var.dist)) {
                s.w = own;
                h = own;
            }
        } else {
            s = sheet_at(lens, depth, sheet, sheet_sampler, place_var.uv);
            h = shore_at(lens, depth, sheet, place_var.uv);
        }
        if (place_var.dist > 200.0f) {
            below = bed_under(lens, depth, sheet, sheet_sampler, place_var.still, place_var.up, s.w, place_var.uv);
            below.z *= smoothstep(200.0f, 500.0f, place_var.dist);
            if (below.z > 0.0f) {
                float4 there = sheet_at(lens, depth, sheet, sheet_sampler, below.xy);
                if (s.w > 50000.0f) {
                    s = there;
                } else {
                    s = mix(s, there, below.z);
                }
            }
        }
    }
    bool none = s.w > 50000.0f;
    if (none) {
        s = float4(0.0f, 0.0f, 0.0f, -4000.0f);
    }
    return S4_Shore{s, h, below, none};
}

inline __attribute__((always_inline)) float shore_far(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float2 uv, float3 d, float dist) {
    float2 z = float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
    float2 at = uv * z - 0.5f;
    float2 f = floor(at);
    float4 h = float4(60000.0f);
    for (int i = 0, i_end5 = 4; i < i_end5; i++) {
        float2 c = (clamp(f + float2(float(i & 1), float(i >> 1)), float2(0.0f), z - 1.0f) + 0.5f) / z;
        float a = sheet_at(lens, depth, sheet, sheet_sampler, c).w;
        if (tells(lens, depth, c, a, d, dist)) {
            h[i] = a;
        }
    }
    return shore_mix(h, at - f);
}

inline __attribute__((always_inline)) float3 daylight(float3 sun, float3 sky, float mu) {
    return sun * max(mu, 0.0f) * 0.95f + sky;
}

inline __attribute__((always_inline)) float3 sun_under(S2_Lens lens, float3 up) {
    float mu = dot(up, lens.sun.xyz);
    float3 s = (lens.sun.xyz - up * mu) * 0.75f;
    return normalize(s + up * sqrt(max(1.0f - dot(s, s), 0.05f)));
}

inline __attribute__((always_inline)) float3 glow(S2_Lens lens, float3 d, float t, float depth, float3 up, float3 day) {
    float3 light = day * exp((-lens.down.xyz) * depth);
    float3 e = max(lens.lost.xyz - lens.down.xyz * dot(d, up), lens.lost.xyz * 0.12f);
    float3 b = lens.lost.xyz * lens.tint.xyz * exp(1.25f * dot(d, up) / (1.0f + max(dot(d, up), 0.0f)));
    float g = float(0.86f);
    float k = 1.0f + g * g - 2.0f * g * dot(d, sun_under(lens, up));
    float beam = 0.78f * exp((-depth) * 0.018f) * smoothstep(0.02f, 0.3f, dot(up, lens.sun.xyz));
    return light * b * (1.0f + beam * (1.0f - g * g) / (k * sqrt(k)) * 0.24f) * (1.0f - exp((-e) * t)) / e * 0.0796f;
}

inline __attribute__((always_inline)) float3 sky_at(S2_Lens lens, texture2d<float> sky, sampler sky_sampler, float3 r, float3 up, float lod) {
    float z = dot(r, up);
    float3 h = r - up * z;
    float3 s = lens.sun.xyz - up * dot(lens.sun.xyz, up);
    float a = acos(clamp(dot(h, s) / max(length(h) * length(s), 1e-6f), -1.0f, 1.0f)) / 3.1415927f;
    return sky.sample(sky_sampler, float2(a, sqrt(asin(clamp(z, 0.0004f, 1.0f)) / 1.5707963f)), level(lod)).xyz;
}

inline __attribute__((always_inline)) float3 from_below(S2_Lens lens, S4_Light light, texture2d<float> sky, sampler sky_sampler, S4_Place place_var, float3 m, float rough) {
    float3 d = -place_var.eye;
    float3 up = place_var.up;
    float3 day = daylight(light.sun, light.sky, place_var.mu);
    float3 back = reflect(d, m);
    back = back - up * max(dot(back, up) + 0.02f, 0.0f);
    float3 deep = glow(lens, normalize(back), 1000.0f, 0.0f, up, day) * 1.15f;
    float3 side = d - up * dot(d, up);
    side = side / max(length(side), 0.0001f);
    float3 sum = float3(0.0f);
    for (int i = 0, i_end6 = 5; i < i_end6; i++) {
        float3 n = normalize(m + side * (float(i) - 2.0f) * rough * 0.8f);
        float3 r = refract(d, -n, 1.333f);
        float3 l = deep;
        if (dot(r, r) > 0.5f) {
            float ci = max(dot(d, n), 0.0f);
            float ct = dot(r, n);
            float a = (1.333f * ci - ct) / (1.333f * ci + ct);
            float b = (1.333f * ct - ci) / (1.333f * ct + ci);
            float cs = max(dot(r, lens.sun.xyz), 0.0f);
            float3 above = sky_at(lens, sky, sky_sampler, r, up, 1.0f) + light.sun * 0.3183f * (powr(cs, 900.0f) * 60.0f + powr(cs, 60.0f) * 2.6f + powr(cs, 8.0f) * 0.3f);
            l = mix(above * 1.07f, deep, clamp(0.5f * (a * a + b * b), 0.0f, 1.0f));
        }
        sum = sum + l * 0.2f;
    }
    return sum * exp((-lens.lost.xyz) * place_var.dist) + glow(lens, d, place_var.dist, lens.down.w, up, day);
}

inline __attribute__((always_inline)) S4_Foam foam_at(texture2d<float> picture, sampler picture_sampler, float2 p, float2 dx, float2 dy, float2 shift, float2 shift_dx, float2 shift_dy) {
    return S4_Foam{picture.sample(picture_sampler, p / 3.0f + shift, gradient2d(dx / 3.0f + shift_dx, dy / 3.0f + shift_dy)).x, picture.sample(picture_sampler, p.yx / 12.0f + 0.3f, gradient2d(dx.yx / 12.0f, dy.yx / 12.0f)).x, picture.sample(picture_sampler, p / 0.75f, gradient2d(dx / 0.75f, dy / 0.75f)).y};
}

inline __attribute__((always_inline)) float2 covered(S4_Foam f, float much, float pixel) {
    float near = smoothstep(0.02f, 0.004f, pixel);
    float w = mix(f.wide * 0.62f + f.middle * 0.38f, f.wide * 0.5f + f.middle * 0.3f + f.fine * 0.28f, near);
    float c = smoothstep(0.95f - much, 1.25f - much * 0.85f, w + 0.1f) * smoothstep(0.0f, 0.12f, much);
    return float2(mix(c, much * much * 0.8f * (0.45f + f.middle), smoothstep(0.6f, 3.0f, pixel)), mix(0.85f, 0.58f + 0.45f * w * w + 0.2f * f.middle * f.fine + 0.12f * f.wide, smoothstep(0.15f, 0.03f, pixel)));
}

inline __attribute__((always_inline)) float3 bed_light(float3 rgb, float3 light, bool toned) {
    float3 c = rgb * rgb;
    if (!toned) {
        return c;
    }
    float3 y = min(c, float3(0.98f));
    float3 a = 2.51f - 2.43f * y;
    float3 b = 0.03f - 0.59f * y;
    return (sqrt(b * b + 0.56f * y * a) - b) / (2.0f * a);
}

inline __attribute__((always_inline)) float4 finished(S4_Seen seen, float3 water, float3 beach_var) {
    float4 run = float4(beach_var * seen.beach.w, seen.beach.w) * seen.fade;
    return mix(float4(water * seen.light.w, seen.light.w), run, seen.share);
}

inline __attribute__((always_inline)) float3 encode(float3 c) {
    return sqrt(c);
}

inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    if (map) {
        return clamp(c * (2.51f * c + 0.03f) / (c * (2.43f * c + 0.59f) + 0.14f), float3(0.0f), float3(1.0f));
    }
    return clamp(c, float3(0.0f), float3(1.0f));
}

inline __attribute__((always_inline)) float3 kept(Air air, float3 light) {
    return encode(tone(light, air.sky.w > 0.5f));
}

inline __attribute__((always_inline)) float3 through(Air air, float3 light, float metres) {
    float k = exp((-metres) * air.fog.w);
    return light * k + decode(air.fog.xyz) * (1.0f - k);
}

inline __attribute__((always_inline)) float reach_buf0_res(constant float4* waves, float slope, float surf_var) {
    return surf_var * waves[2].x * clamp(4.5f * slope, 0.08f, 0.42f) * smoothstep(0.6f, 0.3f, slope);
}

inline __attribute__((always_inline)) float2 place_buf1(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

inline __attribute__((always_inline)) float2 sheet_uv_buf2(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float caustic_buf3(constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float dw, float foot) {
    float bend = 0.25f * min(dw, 40.0f) * waves[2].x;
    float wide = max(foot, dw * 0.03f);
    float2 lod = float2(log2(max(wide * waves[5].z, 1.0f)), log2(max(wide * waves[6].z, 1.0f)));
    float2 c = q;
    for (int pass = 0, pass_end7 = 3; pass < pass_end7; pass++) {
        c = q + bend * (slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, 2), uint(2), level(lod.x)).xy + slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, 3), uint(3), level(lod.y)).xy);
    }
    float2 east = float2(1.0f, 0.0f);
    float2 north = float2(0.0f, 1.0f);
    for (int band = 2, band_end8 = 4; band < band_end8; band++) {
        float l = select(lod.y, lod.x, band == 2);
        float e = select(9.31f, 58.7f, band == 2) / 170.0f * exp2(l);
        float2 at = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, band), uint(band), level(l)).xy;
        float2 b = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c + float2(e, 0.0f), band), uint(band), level(l)).xy;
        float2 d = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c + float2(0.0f, e), band), uint(band), level(l)).xy;
        east = east - (b - at) * (bend / e);
        north = north - (d - at) * (bend / e);
    }
    return 0.42f + 0.62f * min(1.0f / (max(foot * 2.0f, 0.0f) + abs(east.x * north.y - east.y * north.x) + 0.13f), 4.0f);
}

inline __attribute__((always_inline)) float4 beach_buf4(S2_Lens lens, constant float4* waves, S4_Light light, texture2d<float> sky, sampler sky_sampler, S4_Foam bubbles, float2 slope, float4 film, float pixel, float3 eye, float3 up, float mu) {
    float shines = smoothstep(-0.02f, 0.02f, mu);
    float3 n = normalize(up - waves[0].xyz * slope.x - waves[1].xyz * slope.y);
    float3 ambient = light.sky + light.lamp;
    float nv = clamp(dot(n, eye), 0.004f, 1.0f);
    float mirror = (0.02f + 0.98f * powr(1.0f - nv, 5.0f)) * film.w;
    float3 r = reflect(-eye, n);
    r = normalize(r + up * max(0.0f, 0.01f - dot(r, up)) * 1.4f);
    float3 half_ = normalize(eye + lens.sun.xyz);
    float ch = max(dot(n, half_), 0.001f);
    float c2 = ch * ch;
    float a2 = mix(0.03f, 0.006f, film.w);
    float spread = exp((-(1.0f - c2)) / (c2 * a2)) / (3.14159f * a2 * c2 * c2);
    float glint = min(spread * (0.02f + 0.98f * powr(1.0f - max(dot(eye, half_), 0.0f), 5.0f)) / (4.0f * max(nv, 0.1f) * max(mu, 0.1f)) * max(dot(n, lens.sun.xyz), 0.0f), 6.0f);
    float3 shine = sky_at(lens, sky, sky_sampler, r, up, 1.5f) * mirror + light.sun * glint * shines * film.w;
    float much = min(film.y, 1.0f);
    float c = float(0.0f);
    float thick = float(0.8f);
    if (much > 0.004f) {
        float2 foam = covered(bubbles, much, pixel);
        c = foam.x * 0.94f;
        thick = foam.y;
    }
    float3 white = float3(0.62f, 0.64f, 0.65f) * thick * (light.sun * max(mu * 0.72f + 0.28f, 0.0f) * shines + ambient) / 3.14159f;
    float3 silt = float3(0.2f, 0.2f, 0.16f) * (light.sun * max(mu, 0.0f) + ambient) / 3.14159f;
    float mud = 1.0f - exp((-film.x) * 6.0f);
    float dark = 1.0f - 0.42f * film.z;
    float a = 1.0f - dark * (1.0f - mud) * (1.0f - min(mirror, 1.0f)) * (1.0f - c);
    if (a <= 0.002f) {
        return float4(0.0f);
    }
    return float4(((silt * mud * (1.0f - mirror) + shine) * (1.0f - c) + white * c) / a, a);
}

inline __attribute__((always_inline)) float4 level_at_buf5(constant float4* levels, texture2d<float> bed, float2 q, int l) {
    float2 u = q / (2.0f * exp2(float(2 * l))) + levels[l].xy;
    float2 f = floor(u);
    int2 i = int2(int2(f)) + int2(int2(levels[l].zw)) + 128;
    float2 w = u - f;
    float4 near = mix(cell(bed, i.x, i.y, l), cell(bed, i.x + 1, i.y, l), w.x);
    float4 far_var = mix(cell(bed, i.x, i.y + 1, l), cell(bed, i.x + 1, i.y + 1, l), w.x);
    return mix(near, far_var, w.y);
}

inline __attribute__((always_inline)) float4 both_buf6(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    int l = int(floor(level_));
)"
R"(    float t = smoothstep(0.65f, 1.0f, level_ - float(l));
    float4 h = level_at_buf5(levels, bed, q, l);
    if ((t > 0.0f) && (l < 5)) {
        return mix(h, level_at_buf5(levels, bed, q, l + 1), t);
    }
    return h;
}

inline __attribute__((always_inline)) float2 open_buf7(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise) {
    float4 o = both_buf6(levels, bed, q, level_);
    return float2(o.y, smoothstep(0.35f, 0.8f, o.y) * smoothstep(-0.7f, 0.5f, (-dot(rise, o.zw)) / (length(rise) + 0.004f)));
}

inline __attribute__((always_inline)) float2 beach_open_buf8(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise, float h) {
    float b = max(length(rise), 0.03f);
    float far_var = clamp(h, 0.0f, 2.0f) / b + 6.0f;
    float2 a = (-rise) / b;
    float2 s = float2(-a.y, a.x);
    float2 o = float2(0.0f);
    for (int i = 0, i_end9 = 5; i < i_end9; i++) {
        float k = float(i) - 2.0f;
        o = o + open_buf7(levels, bed, q + (a * (1.0f - 0.09f * k * k) + s * k * 0.45f) * far_var * (1.0f + 0.2f * abs(k)), level_, rise);
    }
    return o * 0.2f;
}

inline __attribute__((always_inline)) float sea_waves_noise_buf9(constant float4* waves, float2 q, int which, float2 wide, float t, uint seed) {
    return noise(int3(int2(int2(waves[21 + which].xy)), 0), float3(waves[13 + which].xy + q / wide, t), seed);
}

inline __attribute__((always_inline)) S5_Swash swash_buf10(constant float4* waves, float2 q, float z, float2 rise, float surf_var, float pixel) {
    float b = length(rise);
    float mean = reach_buf0_res(waves, b, surf_var);
    if ((mean < 0.004f) || (z > mean * 2.2f)) {
        return S5_Swash{float4(0.0f), float2(0.0f)};
    }
    float n = sea_waves_noise_buf9(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf9(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = waves[0].w / 8.98246f + n * 0.55f;
    float near = smoothstep(2.0f, 0.5f, pixel);
    float set = clamp(0.85f + 0.55f * sea_waves_noise_buf9(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.3f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.35f, 1.45f);
    if (near > 0.0f) {
        phase += 0.05f * near * sea_waves_noise_buf9(waves, q, 6, float2(12.0f), phase * 0.3f, 415u);
        set *= 1.0f + near * (0.2f * sea_waves_noise_buf9(waves, q, 6, float2(12.0f), phase * 0.4f, 416u) + 0.13f * sea_waves_noise_buf9(waves, q, 7, float2(6.0f), phase * 0.6f, 417u));
    }
    float u = fract(phase);
    float x = powr(min(u / 0.93f, 1.0f), 0.65f);
    float way_var = 4.0f * x * (1.0f - x);
    float up = smoothstep(0.0f, 0.05f, u) * (1.0f - smoothstep(0.22f, 0.42f, u));
    float top = mean * set * (way_var * 1.06f - 0.06f);
    float s = (top - z) / max(b, 0.02f);
    float wall = max(pixel * 0.7f, 0.03f);
    float share = smoothstep(-wall, wall, s);
    float film = max(top - z, 0.0f) * mix(0.22f, 0.5f, up);
    float foam = share * (mix(0.42f, 1.05f, up) * exp((-max(s, 0.0f)) / mix(0.22f, 1.1f, up)) + mix(0.16f, 0.62f, up) * (1.0f - 0.45f * u) * exp((-max(s, 0.0f)) / 7.0f));
    float edge = mean * (1.28f + 0.18f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), 0.5f, 418u));
    float wet = smoothstep(edge * 1.12f, edge * 0.9f, z);
    return S5_Swash{float4(film, foam, max(wet, share), max(share, wet * mix(0.8f, 0.3f, up) * exp((-2.5f) * max(z - max(top, 0.0f), 0.0f) / mean))), rise / max(b, 0.001f) * (mean / max(b, 0.05f) * way_var)};
}

inline __attribute__((always_inline)) float height_buf11_res(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    return both_buf6(levels, bed, q, level_).x;
}

inline __attribute__((always_inline)) float3 soft_buf12_res(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    float e = exp2(2.0f * floor(level_));
    float a = height_buf11_res(levels, bed, q + float2(-e, -e), level_);
    float b = height_buf11_res(levels, bed, q + float2(e, -e), level_);
    float c = height_buf11_res(levels, bed, q + float2(-e, e), level_);
    float d = height_buf11_res(levels, bed, q + float2(e, e), level_);
    return float3((a + b + c + d) * 0.25f, (b + d - a - c) / (4.0f * e), (c + d - a - b) / (4.0f * e));
}

inline __attribute__((always_inline)) float4 front_buf13(constant float4* waves, float2 q, float soft_var, float wide) {
    float share = smoothstep(8.0f, 3.0f, soft_var) * smoothstep(-0.35f, 0.05f, soft_var) * waves[2].x;
    if (share <= 0.0f) {
        return float4(0.0f);
    }
    float n = sea_waves_noise_buf9(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf9(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = (waves[0].w + 2.0f * sqrt(max(soft_var, 0.0f) / waves[1].w) / waves[2].z) / 8.98246f + n * 0.55f;
    float u = fract(phase);
    float low = max(soft_var, 0.0f);
    float set = clamp(0.8f + 1.15f * sea_waves_noise_buf9(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.6f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.06f, 1.4f);
    float high = min(0.42f * low + 0.1f, 0.8f) * set * share;
    float face = smoothstep(1.0f - wide, 1.0f, u);
    float back = exp((-u) * 4.6f);
    float breaks = smoothstep(2.3f, 1.0f, low) * smoothstep(0.2f, 0.6f, set);
    float e = clamp((u - 1.0f + wide) / wide, 0.0f, 1.0f);
    float grow = float(0.0f);
    if (soft_var > 0.02f) {
        grow = high * (6.0f * e * (1.0f - e) / wide - 4.6f * back) / (sqrt(waves[1].w * soft_var) * waves[2].z * 8.98246f);
    }
    float wash = smoothstep(0.55f, 0.12f, soft_var) * (0.3f + 0.62f * exp((-u) * 2.6f));
    return float4(high * (face + back - 0.22f), share * max(breaks * min(set * 1.25f, 1.2f) * (max(face * face, exp((-u) * 6.5f)) + 0.05f), wash * 1.1f), share * max(breaks, wash * 8.0f), grow);
}

inline __attribute__((always_inline)) float4 surf_buf14(constant float4* waves, float2 q, float soft_var) {
    return front_buf13(waves, q, soft_var, 0.12f);
}

inline __attribute__((always_inline)) float shoal_buf15(constant float4* waves, int band, float d, float open_var) {
    return (1.0f - exp((-max(d, 0.0f)) / waves[3 + band].w)) * select(open_var, mix(0.4f, 1.0f, open_var), band > 2);
}

inline __attribute__((always_inline)) float gust_buf16(constant float4* waves, float2 q, float pixel) {
    float a = smoothstep(400.0f, 130.0f, pixel);
    float b = smoothstep(90.0f, 30.0f, pixel);
    float g = float(0.0f);
    if (a > 0.0f) {
        g += 0.3f * a * sea_waves_noise_buf9(waves, q, 0, float2(1900.0f, 900.0f), waves[0].w * 0.004f, 401u);
    }
    if (b > 0.0f) {
        g += 0.35f * b * sea_waves_noise_buf9(waves, q, 1, float2(430.0f, 270.0f), waves[0].w * 0.012f, 402u);
    }
    return clamp(1.0f + g, 0.5f, 1.5f);
}

inline __attribute__((always_inline)) S5_Slope sloped_buf17(constant float4* waves, texture2d_array<float> moves, sampler moves_sampler, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float d, float pixel, float open_var) {
    float2 s = float2(0.0f);
    float2 v = float2(waves[2].y);
    float foam = float(0.0f);
    float g = gust_buf16(waves, q, pixel);
    for (int band = 0, band_end10 = 5; band < band_end10; band++) {
        float a = shoal_buf15(waves, band, d, open_var) * select(1.0f, g, band > 2);
        float2 u = sheet_uv_buf2(waves, q, band);
        float mean = smoothstep(24.0f, 64.0f, pixel * waves[3 + band].z);
        float4 t = mix(slopes.sample(slopes_sampler, u, uint(band)), float4(0.0f, 0.0f, slopes.sample(slopes_sampler, float2(0.5f), uint(band), level(16.0f)).zw), mean);
        s = s + t.xy * a;
        v = v + max(t.zw - t.xy * t.xy, float2(0.0f)) * a * a;
        if (band < 3) {
            foam += mix(moves.sample(moves_sampler, u, uint(band)).w, moves.sample(moves_sampler, float2(0.5f), uint(band), level(16.0f)).w, mean) * a * a * g;
        }
    }
    return S5_Slope{s * waves[2].x, v * waves[2].x + 2e-5f, foam};
}

inline __attribute__((always_inline)) S4_Seen surface_buf18(S2_Lens lens, constant float4* waves, constant float4* levels, texture2d_array<float> moves, sampler moves_sampler, texture2d_array<float> slopes, sampler slopes_sampler, texture2d<float> bed, texture2d<float> sky, sampler sky_sampler, texture2d<float> bubbles, sampler bubbles_sampler, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, texture2d<float> marks, sampler marks_sampler, S4_Corner corner_var, S4_Place place_var, S4_Light light, bool toned) {
    float3 eye = place_var.eye;
    float3 up = place_var.up;
    float2 uv = place_var.uv;
    float dist = place_var.dist;
    float mu = place_var.mu;
    float pixel = dist * lens.b.w;
    float2 q = place_buf1(waves, place_var.still);
    bool below = lens.lost.w > 0.5f;
    bool has_sheet = lens.more.x > 0.0f;
    S4_Shore coast = shore(lens, depth, sheet, sheet_sampler, place_var);
    float4 ground = coast.sheet;
    float nu = max(dot(up, eye), 0.002f);
    float far_var = float(0.0f);
    if (has_sheet) {
        float high = smoothstep(0.12f, 0.35f, dot(up, eye)) * smoothstep(80.0f, 300.0f, dist);
        if (coast.none) {
            high = 0.0f;
        }
        far_var = max(max(smoothstep(4000.0f, 8000.0f, dist), 1.0f - lens.more.z), high);
    }
    if (lens.rows.y > 0.5f) {
        far_var = 1.0f;
    }
    float deep = float(4000.0f);
    float soft_var = float(4000.0f);
    float2 rise = float2(0.0f);
    float2 open_var = float2(1.0f);
    float level_ = level_of(q, pixel);
    float smooth = min(max(level_, 0.5f) + 1.0f, 5.0f);
    if (far_var < 1.0f) {
        deep = -height_buf11_res(levels, bed, q, level_);
        if ((deep < 20.0f) && (dist < 4000.0f)) {
            float3 b = soft_buf12_res(levels, bed, q, smooth);
            soft_var = -b.x;
            rise = b.yz;
        }
    }
    if (((lens.rows.y <= 0.5f) && (lens.more.z > 0.0f)) && (dist < 20000.0f)) {
        float2 way_var = float2(0.0f);
        if (dist < 4000.0f) {
            way_var = soft_buf12_res(levels, bed, q, smooth).yz;
        }
        open_var = mix(open_buf7(levels, bed, q, level_, way_var), float2(1.0f), smoothstep(10000.0f, 20000.0f, dist));
    }
    if (!has_sheet) {
        ground = float4(0.32f, 0.27f, 0.19f, -deep);
    }
    if (far_var > 0.0f) {
        deep = mix(deep, -ground.w, far_var);
        float2 z = 3.5f / float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
        float around = float(0.0f);
        for (int i = 0, i_end11 = 4; i < i_end11; i++) {
            float2 to = float2(select(-1.0f, 1.0f, i < 2), select(-1.0f, 1.0f, (i & 1) == 0));
            around += shore_far(lens, depth, sheet, sheet_sampler, uv + z * to, -eye, dist);
        }
        soft_var = mix(soft_var, (-0.25f) * around, far_var);
    }
    float4 mark = float4(0.0f, 0.0f, 0.0f, 1.0f);
    if (lens.more.y > 0.0f) {
        mark = marks.sample(marks_sampler, uv, level(0.0f));
    }
    float still = 1.0f - smoothstep(0.0f, 0.35f, mark.x);
    S5_Slope slope = sloped_buf17(waves, moves, moves_sampler, slopes, slopes_sampler, q, max(deep, 60.0f * smoothstep(20.0f, 200.0f, pixel) + 0.02f), pixel, open_var.x);
    float4 surf_var = surf_buf14(waves, q, soft_var) * open_var.y;
    float2 lean_in = clamp(rise * surf_var.w, float2(-0.7f), float2(0.7f)) * smoothstep(3.0f, 0.6f, pixel) * (1.0f - far_var);
    float2 bent = (slope.seen - lean_in) * still;
    float2 rough = slope.rough * still;
    float fall = max(fwidth(deep), fwidth(soft_var));
    float calm = still * mix(1.0f, smoothstep(1.2f, 0.5f, fall * nu / pixel), far_var);
    float face = 0.12f * 8.98f * sqrt(waves[1].w * max(soft_var, 0.02f)) * max(nu, 0.05f) / pixel;
    float foam = (slope.foam + mix(0.1f * surf_var.z, surf_var.y, smoothstep(0.5f, 2.0f, face)) * smoothstep(6.0f, 1.5f, pixel)) * calm;
    float3 m = normalize(up - waves[0].xyz * bent.x - waves[1].xyz * bent.y);
    float behind = ground_far(lens, depth, uv, -eye);
    float3 ground_at = (-eye) * behind;
)"
R"(    float3 wall = cross(dfdx(ground_at), dfdy(ground_at));
    float gentle = smoothstep(0.72f, 0.88f, abs(dot(wall, up)) / max(length(wall), 1e-12f));
    float2 sand_at = place_buf1(waves, ground_at);
    float2 sand_dx = dfdx(sand_at);
    float2 sand_dy = dfdy(sand_at);
    float2 q_dx = dfdx(q);
    float2 q_dy = dfdy(q);
    float2 bent_dx = dfdx(bent) * 0.03f;
    float2 bent_dy = dfdy(bent) * 0.03f;
    float shore_width = fwidth(coast.height);
    float gap = behind - dist;
    float gap_width = fwidth(gap);
    float swell = dot(place_var.at - place_var.still, up);
    float d1 = max(deep, 0.0f);
    float3 down = refract(-eye, m, 0.75f);
    float steep = max(-dot(down, up), 0.25f);
    float4 bed_there = ground;
    if (((dist < 2600.0f) && has_sheet) && (!below)) {
        float2 u = seen_at(lens, place_var.at + down * min(max(d1 + swell, 0.0f) / steep, 60.0f));
        float2 e = min(u, 1.0f - u);
        float2 there = mix(uv, clamp(rows(lens, u), float2(0.002f), float2(0.998f)), smoothstep(0.002f, 0.05f, min(e.x, e.y)));
        bed_there = sheet_at(lens, depth, sheet, sheet_sampler, there);
        if (bed_there.w > swell) {
            bed_there = ground;
        }
    }
    float bed_depth = max(swell - bed_there.w, 0.0f);
    float bed_way = bed_depth / steep;
    float2 bed_at = place_buf1(waves, place_var.at + down * bed_way);
    float2 bed_step = fwidth(bed_at);
    if (below) {
        return S4_Seen{float4(from_below(lens, light, sky, sky_sampler, place_var, m, sqrt((rough.x + rough.y) * 0.5f) + 0.01f), 1.0f), float4(0.0f), 0.0f, 0.0f, m, 0.0f, 0.0f};
    }
    float share = float(0.0f);
    float fade = float(0.0f);
    float4 film = float4(0.0f);
    float wet = place_var.wet;
    if ((((has_sheet && (lens.more.z > 0.0f)) && (!coast.none)) && (corner_var.beach.x > 0.0f)) && (coast.height > (-0.17f))) {
        float2 g = sand_at;
        float wide = behind * lens.b.w;
        float l = level_of(g, wide);
        float2 slant = soft_buf12_res(levels, bed, g, min(max(l, 0.5f) + 1.0f, 5.0f)).yz;
        float h = mix(coast.height, height_buf11_res(levels, bed, g, l), 0.8f);
        S5_Swash swash_var = swash_buf10(waves, g, h, slant, beach_open_buf8(levels, bed, g, l, slant, h).y, wide);
        share = smoothstep(-0.17f, 0.03f, coast.height) * smoothstep(0.0f, 0.3f, corner_var.beach.x);
        float edge = max(length(slant) * wide * 2.0f, 0.004f);
        wet *= 1.0f - share * smoothstep(-edge, edge, coast.height - corner_var.beach.y);
        share *= corner_var.beach.z;
        if (share > 0.0f) {
            S4_Foam picture = foam_at(bubbles, bubbles_sampler, g - swash_var.slip + waves[19].xy * 12.0f, sand_dx, sand_dy, float2(0.0f), float2(0.0f), float2(0.0f));
            film = beach_buf4(lens, waves, light, sky, sky_sampler, picture, slant + bent * 0.12f * min(swash_var.film.x * 12.0f, 1.0f), swash_var.film, wide, eye, up, mu);
        }
        fade = smoothstep(8.5f, 5.0f, place_var.mesh_ * place_var.mesh_ * lens.b.w / max(lens.up.w, 0.3f)) * gentle;
    }
    if (share >= 1.0f) {
        return S4_Seen{float4(0.0f), film, 1.0f, fade, m, 0.0f, dist};
    }
    float cover = float(1.0f);
    if (has_sheet) {
        float w = clamp(shore_width * 0.6f, 0.02f, 30.0f);
        float edge = coast.height;
        if (dist > 30000.0f) {
            float2 z = 1.2f / float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
            for (int i = 0, i_end12 = 4; i < i_end12; i++) {
                float e = shore_at(lens, depth, sheet, uv + z * float2(select(-1.0f, 1.0f, i < 2), select(-1.0f, 1.0f, (i & 1) == 0)));
                if (e > (-60.5f)) {
                    edge = min(edge, e);
                }
            }
            w = clamp(w, 0.02f, 8.0f);
        }
        cover = mix(1.0f, smoothstep(w, -w, edge), smoothstep(500.0f, 2600.0f, dist));
        if (((dist < 500.0f) && (!coast.none)) && (int2(int(depth.get_width()), int(depth.get_height())).x >= int(lens.size_.x * 0.9f))) {
            float g = min(gap_width, pixel / max(dot(up, eye), 0.002f));
            cover *= mix(smoothstep(0.0f, max(g, 0.0001f), gap), 1.0f, smoothstep(300.0f, 500.0f, dist));
        }
        cover *= wet;
        if (cover <= 0.0f) {
            return S4_Seen{float4(0.0f), film, share, fade, m, 0.0f, dist};
        }
    }
    float spread = rough.x + rough.y + 1e-5f;
    float sg = sqrt(spread * 0.5f);
    float3 sun = light.sun;
    float3 ambient = light.sky + light.lamp;
    float shines = smoothstep(-0.02f, 0.02f, mu);
    float mv = dot(m, eye);
    float3 level_eye = eye - up * dot(eye, up);
    level_eye = level_eye / max(length(level_eye), 0.0001f);
    float3 w = normalize(m + level_eye * (spread * 0.5f / (max(mv, 0.0f) + sg * 0.8f + 0.0001f) + max(0.01f - mv, 0.0f) * 1.1f));
    float nv = clamp(dot(w, eye), 0.004f, 1.0f);
    float mirror = 0.02f + 0.98f * powr(1.0f - nv, 5.0f * exp((-2.69f) * sg)) / (1.0f + 22.7f * powr(sg, 1.5f));
    float3 r = reflect(-eye, w);
    r = normalize(r + up * max(0.0f, 0.01f - dot(r, up)) * 1.4f);
    float3 mirrored = sky_at(lens, sky, sky_sampler, r, up, clamp(log2(1.0f + sg * 28.0f), 0.0f, 4.0f));
    float a2 = spread + 3e-5f;
    float3 half_ = normalize(eye + lens.sun.xyz);
    float ch = max(dot(m, half_), 0.001f);
    float c2 = ch * ch;
    float lobe = exp((-(1.0f - c2)) / (c2 * a2)) / (3.14159f * a2 * c2 * c2);
    float ns = dot(m, lens.sun.xyz);
    float part = 0.02f + 0.98f * powr(1.0f - max(dot(eye, half_), 0.0f), 5.0f);
    float3 glitter = sun * min(part * lobe * step(0.0f, ns + sg * 2.0f) / (4.0f * max(nu, sg * 0.75f) * max(mu, sg * 0.75f) + 0.004f) * max(max(ns, 0.0f), sg * 0.35f), 24.0f) * shines;
    float3 day = sun * max(mu, 0.0f) * 0.95f + ambient;
    float3 k = float3(0.34f, 0.055f, 0.022f);
    float3 deep_colour = float3(0.0028f, 0.0125f, 0.0245f) * mix(float3(1.0f), float3(1.5f, 1.6f, 0.95f), smoothstep(120.0f, 8.0f, deep));
    float clear = float(1.0f);
    float crest = clamp((swell + 0.25f) * 1.1f, 0.0f, 1.6f) * waves[2].x;
    float3 thin = float3(0.004f, 0.034f, 0.026f) * crest * (powr(max(dot(-eye, normalize(lens.sun.xyz - up * mu + 0.0001f)), 0.0f), 3.0f) * 1.1f + 0.12f) * (1.0f - 0.6f * nv) * clear;
    float3 body = (deep_colour + float3(0.02f, 0.075f, 0.07f) * clamp(foam, 0.0f, 1.0f) * 0.45f) / 3.14159f * day + thin * (sun + ambient) / 3.14159f;
    float3 water = body;
    float skin = float(1.0f);
    if (((((lens.more.y > 0.0f) && (dist < 6000.0f)) && (ground.w > (-3000.0f))) && (ground.w < 4.0f)) && (mark.w < 0.5f)) {
        float3 to = refract(-eye, normalize(mix(m, up, mix(0.6f, 1.0f, smoothstep(20.0f, 400.0f, dist)))), 0.75f);
        float t = float(0.12f);
        float was = float(0.0f);
        float hit = float(-1.0f);
        float edge = float(1.0f);
        float4 s = float4(0.0f);
        int i = 0;
        while (i < 20) {
            float3 b = place_var.at + to * t;
            float2 u1 = seen_at(lens, b);
            if ((((u1.x < 0.0f) || (u1.y < 0.0f)) || (u1.x > 1.0f)) || (u1.y > 1.0f)) {
                break;
            }
            float2 u2 = rows(lens, u1);
            bool within = (marks.sample(marks_sampler, u2, level(0.0f)).w < 0.5f) && (length(b) > ground_far(lens, depth, u2, normalize(b)));
            if (within) {
                s = sheet_at(lens, depth, sheet, sheet_sampler, u2);
                hit = t;
                edge = min(min(u1.x, 1.0f - u1.x), min(u1.y, 1.0f - u1.y));
            }
            if ((i > 13) || (within && (i < 13))) {
                i = max(i, 13);
                if (within) {
                    t = (was + t) * 0.5f;
                } else {
                    was = t;
                    if (hit > 0.0f) {
                        t = (t + hit) * 0.5f;
                    }
                }
                if (hit < 0.0f) {
                    break;
                }
            } else {
                was = t;
                t *= 1.65f;
                if (t > 70.0f) {
                    break;
                }
            }
            i += 1;
        }
        float back = clamp(ground_far(lens, depth, uv, normalize(place_var.at)) - dist, 0.05f, 70.0f);
        float sure = float(0.0f);
        if (hit > 0.0f) {
            sure = smoothstep(0.0f, 0.08f, edge);
        }
        s = mix(ground, s, sure);
        hit = mix(back, hit, sure);
        float dv = max(swell - max(s.w, -80.0f), 0.0f);
        water = bed_light(s.xyz, day, toned) * 0.8f * exp((-(k + float3(0.0f, 0.006f, 0.016f))) * (dv * 1.1f + hit) - 0.02f * hit) * smoothstep(60.0f, 8.0f, hit) + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * max(dv, hit * 0.5f)));
    } else if ((deep < 90.0f) || (ground.w > (-90.0f))) {
        float3 lit = float3(0.32f, 0.27f, 0.19f) / 3.14159f * day;
        if (ground.w >= (-3000.0f)) {
            lit = bed_light(ground.xyz, day, toned);
        }
        water = lit * exp((-k) * 2.1f * d1) + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * d1));
        float near = smoothstep(2600.0f, 1200.0f, dist) * lens.more.x;
        if (near > 0.0f) {
            float dv = bed_depth;
            if (bed_there.w < (-3000.0f)) {
                near = 0.0f;
            }
            float dm = max(d1 + swell, 0.0f);
            near *= smoothstep(3.0f, 1.6f, dv / (dm + 0.4f)) * max(smoothstep(0.02f, 0.2f, dv / (dm + 0.05f)), smoothstep(0.6f, 0.2f, dm));
            float foot = clamp(max(bed_step.x, bed_step.y) * 0.7f, (dist + bed_way) * lens.b.w * 0.5f / max(nu, 0.08f), 1.0f);
            float net = float(1.0f);
            if ((dv > 0.02f) && (foot < 0.35f)) {
                float gathered = caustic_buf3(waves, slopes, slopes_sampler, bed_at + place_buf1(waves, lens.sun.xyz) * dv * 0.75f, dv, foot);
                net = mix(1.0f, gathered, smoothstep(0.35f, 0.06f, foot) * smoothstep(0.0f, 0.25f, dv) * exp((-dv) * 0.06f) * smoothstep(0.02f, 0.2f, mu));
            }
            skin = mix(1.0f, smoothstep(0.0f, 0.03f + pixel * 0.5f, dv), near);
            foam += smoothstep(0.1f, 0.015f, dv) * surf_var.z * 0.55f * near * (1.0f - smoothstep(0.45f, 0.25f, deep) * smoothstep(0.01f, 0.05f, reach_buf0_res(waves, length(rise), open_var.y)));
            float3 bed_seen = bed_light(bed_there.xyz, day, toned) * net * mix(1.0f, 0.62f, smoothstep(0.0f, 0.05f, dv)) * exp((-k) * dv * 1.1f - (k + 0.02f) * bed_way);
            water = mix(water, bed_seen + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * dv)), near);
        }
    }
    float3 l = water * (1.0f - mirror) + (mirrored * mirror + glitter) * mix(0.35f, 1.0f, skin);
    float much = min(max(foam, 0.0f), mix(0.86f, 1.0f, smoothstep(0.01f, 0.2f, pixel)));
    if (much > 0.004f) {
        float2 c = covered(foam_at(bubbles, bubbles_sampler, q + waves[19].xy * 12.0f, q_dx, q_dy, bent * 0.03f, bent_dx, bent_dy), much, pixel);
        float3 n = normalize(mix(up, m, 1.3f));
        l = mix(l, float3(0.62f, 0.64f, 0.65f) * c.y * (sun * max(dot(n, lens.sun.xyz) * 0.72f + 0.28f, 0.0f) * shines + ambient) / 3.14159f, c.x * 0.94f);
    }
    l = mix(l, float3(0.62f, 0.68f, 0.72f) * day / 3.14159f, mark.x * smoothstep(0.5f, 4.0f, pixel));
    float radius = lens.a.w;
    float sag = float(0.0f);
    if (radius < 500000000.0f) {
        sag = (radius - length(lens.up.xyz * (lens.up.w + radius) + place_var.still)) / max(dot(up, eye), 0.12f) * smoothstep(20000.0f, 100000.0f, dist);
    }
    return S4_Seen{float4(l, cover), film, share, fade, m, clamp(1.0f / spread, 12.0f, 400.0f), max(dist - sag, dist * 0.5f)};
}

vertex Corner vs_main(uint i_in [[vertex_id]]) {
    int i = int(i_in);
    float2 uv = float2(float((i << 1) & 2), float(i & 2));
    return Corner{float4(uv * 2.0f - 1.0f, 0.0f, 1.0f), uv};
}

inline __attribute__((always_inline)) float2 place_buf0(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

)"
R"(inline __attribute__((always_inline)) float2 sheet_uv_buf1(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float caustic_buf2(constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float dw, float foot) {
    float bend = 0.25f * min(dw, 40.0f) * waves[2].x;
    float wide = max(foot, dw * 0.03f);
    float2 lod = float2(log2(max(wide * waves[5].z, 1.0f)), log2(max(wide * waves[6].z, 1.0f)));
    float2 c = q;
    for (int pass = 0, pass_end13 = 3; pass < pass_end13; pass++) {
        c = q + bend * (slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, 2), uint(2), level(lod.x)).xy + slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, 3), uint(3), level(lod.y)).xy);
    }
    float2 east = float2(1.0f, 0.0f);
    float2 north = float2(0.0f, 1.0f);
    for (int band = 2, band_end14 = 4; band < band_end14; band++) {
        float l = select(lod.y, lod.x, band == 2);
        float e = select(9.31f, 58.7f, band == 2) / 170.0f * exp2(l);
        float2 at = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, band), uint(band), level(l)).xy;
        float2 b = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c + float2(e, 0.0f), band), uint(band), level(l)).xy;
        float2 d = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c + float2(0.0f, e), band), uint(band), level(l)).xy;
        east = east - (b - at) * (bend / e);
        north = north - (d - at) * (bend / e);
    }
    return 0.42f + 0.62f * min(1.0f / (max(foot * 2.0f, 0.0f) + abs(east.x * north.y - east.y * north.x) + 0.13f), 4.0f);
}

inline __attribute__((always_inline)) float3 left_buf3(S2_Lens lens, constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, texture2d<float> depth, float2 uv) {
    float3 d = ray(lens, uv);
    float t = min(ground_far(lens, depth, rows(lens, uv), d), 10000.0f);
    float3 p = d * t;
    float3 up = lens.up.xyz;
    float z = max(lens.down.w - dot(p, up), 0.0f);
    float foot = t * lens.b.w;
    float3 s = sun_under(lens, up);
    float3 n = cross(dfdx(p), dfdy(p));
    n = n * (select(1.0f, -1.0f, dot(n, d) > 0.0f) / max(length(n), 1e-9f));
    float net = float(1.0f);
    if (((z > 0.05f) && (z < 60.0f)) && (t < 200.0f)) {
        float gathered = caustic_buf2(waves, slopes, slopes_sampler, place_buf0(waves, p + s * (z / max(dot(s, up), 0.35f))), z, foot);
        net = mix(1.0f, gathered, smoothstep(0.0f, 0.4f, z) * exp((-z) * (0.03f + 0.15f * lens.lost.y)) * smoothstep(0.6f, 0.15f, foot) * smoothstep(0.02f, 0.2f, lens.sun.w) * smoothstep(-0.2f, 0.3f, dot(n, up)) * smoothstep(0.0f, 0.25f, dot(n, s)));
    }
    return exp((-lens.lost.xyz) * t - lens.down.xyz * z) * net;
}

fragment float4 fs_main(Corner corner_var [[stage_in]], constant S2_Lens& lens [[buffer(1)]], constant float4* waves [[buffer(2)]], texture2d_array<float> slopes [[texture(1)]], sampler slopes_sampler [[sampler(1)]], texture2d<float> depth [[texture(5)]]) {
    return float4(encode(left_buf3(lens, waves, slopes, slopes_sampler, depth, corner_var.uv)), 1.0f);
}

inline __attribute__((always_inline)) float3 sky_way(float2 uv) {
    float turn = uv.x * 3.1415927f;
    float high = uv.y * uv.y * 1.5707963f;
    return float3(cos(high) * cos(turn), sin(high), cos(high) * sin(turn));
}

inline __attribute__((always_inline)) float3 sky_star(float mu) {
    return float3(sqrt(max(0.0f, 1.0f - mu * mu)), mu, 0.0f);
}
#endif
)");

} // namespace dim

namespace haze {

inline constexpr const char* kVertex = R"(
struct S2_Lens {
    mat4x4 clip;
    vec4 wide;
    vec4 x;
    vec4 y;
    vec4 z;
    vec4 depth;
    vec4 up;
    vec4 a;
    vec4 b;
    vec4 sun;
    vec4 grid;
    vec4 size;
    vec4 down;
    vec4 lost;
    vec4 more;
    vec4 rows;
    vec4 tint;
};
struct S4_Place {
    vec3 at;
    vec3 still;
    vec3 eye;
    vec3 up;
    vec2 uv;
    float mesh;
    float wet;
    float dist;
    float mu;
};
struct S2_Far {
    vec4 sheet;
    float shore;
};
struct S4_Shore {
    vec4 sheet;
    float height;
    vec3 under;
    bool none;
};
struct Corner {
    vec4 position;
    vec2 uv;
};
smooth out vec2 _vs2fs_location0;

float back_at(highp sampler2D depth, ivec2 i_1, ivec2 last) {
    vec4 _e7 = texelFetch(depth, min(max(i_1, ivec2(0)), last), 0);
    return (1.0 - _e7.x);
}

float far(S2_Lens lens_1, float back, float along_var) {
    if ((back <= 0.0)) {
        return 1e30;
    }
    float d_6_ = ((lens_1.depth.x / (back + lens_1.depth.y)) / along_var);
    return (d_6_ * lens_1.depth.w);
}

float along(S2_Lens lens_2, vec3 d_2) {
    return max(-(dot(d_2, lens_2.z.xyz)), 0.0001);
}

float ground_far(S2_Lens lens_3, highp sampler2D depth_1, vec2 uv, vec3 d_3) {
    float b = 0.0;
    ivec2 z_2 = ivec2(uvec2(textureSize(depth_1, 0).xy));
    vec2 at_4 = ((uv * vec2(vec2(z_2))) - vec2(0.5));
    vec2 f_2 = floor(at_4);
    vec2 q_29 = (at_4 - f_2);
    ivec2 i_9 = ivec2(ivec2(f_2));
    float _e19 = back_at(depth_1, i_9, (z_2 - ivec2(1)));
    float _e27 = back_at(depth_1, (i_9 + ivec2(1, 0)), (z_2 - ivec2(1)));
    float _e35 = back_at(depth_1, (i_9 + ivec2(0, 1)), (z_2 - ivec2(1)));
    float _e43 = back_at(depth_1, (i_9 + ivec2(1, 1)), (z_2 - ivec2(1)));
    vec4 h_8 = vec4(_e19, _e27, _e35, _e43);
    float low = min(min(h_8.x, h_8.y), min(h_8.z, h_8.w));
    float high_1 = max(max(h_8.x, h_8.y), max(h_8.z, h_8.w));
    b = mix(mix(h_8.x, h_8.y, q_29.x), mix(h_8.z, h_8.w, q_29.x), q_29.y);
    if ((high_1 > (low * 1.15))) {
        b = ((q_29.y < 0.5) ? ((q_29.x < 0.5) ? h_8.x : h_8.y) : ((q_29.x < 0.5) ? h_8.z : h_8.w));
    }
    float _e89 = b;
    float _e90 = along(lens_3, d_3);
    float _e91 = far(lens_3, _e89, _e90);
    return _e91;
}

vec3 ray(S2_Lens lens_5, vec2 uv_1) {
    vec2 s_4 = ((((uv_1 * 2.0) - vec2(1.0)) - lens_5.wide.zw) * lens_5.wide.xy);
    return normalize((((lens_5.x.xyz * s_4.x) + (lens_5.y.xyz * s_4.y)) - lens_5.z.xyz));
}

vec2 rows(S2_Lens lens_6, vec2 uv_2) {
    return ((lens_6.rows.x > 0.5) ? vec2(uv_2.x, (1.0 - uv_2.y)) : uv_2);
}

float depth_height(S2_Lens lens_7, highp sampler2D depth_3, ivec2 at_2) {
    ivec2 z_3 = ivec2(uvec2(textureSize(depth_3, 0).xy));
    ivec2 i_10 = min(max(at_2, ivec2(0)), (z_3 - ivec2(1)));
    vec2 _e19 = rows(lens_7, ((vec2(vec2(i_10)) + vec2(0.5)) / vec2(vec2(z_3))));
    vec3 _e20 = ray(lens_7, _e19);
    vec4 _e22 = texelFetch(depth_3, i_10, 0);
    float back_2 = (1.0 - _e22.x);
    if ((back_2 <= 1e-7)) {
        return 60000.0;
    }
    float _e29 = along(lens_7, _e20);
    float _e30 = far(lens_7, back_2, _e29);
    float c_7 = (dot(_e20, lens_7.up.xyz) * _e30);
    return ((lens_7.up.w + c_7) + (((_e30 * _e30) - (c_7 * c_7)) / (2.0 * lens_7.a.w)));
}

vec4 sheet_at(S2_Lens lens_8, highp sampler2D depth_4, highp sampler2D sheet_1, vec2 uv_3) {
    vec4 s_5 = textureLod(sheet_1, vec2(uv_3), 0.0);
    {
        float _e15 = depth_height(lens_8, depth_4, ivec2(ivec2((uv_3 * vec2(vec2(ivec2(uvec2(textureSize(depth_4, 0).xy))))))));
        return vec4(s_5.xyz, _e15);
    }
}

bool tells(S2_Lens lens_9, highp sampler2D depth_5, vec2 uv_4, float h_2, vec3 d_4, float dist) {
    if ((h_2 > 50000.0)) {
        return false;
    }
    if (((h_2 < -90.0) || (dist > 200000.0))) {
        return true;
    }
    ivec2 z_4 = ivec2(uvec2(textureSize(depth_5, 0).xy));
    float steep = max(-(dot(d_4, normalize(((lens_9.up.xyz * (lens_9.up.w + lens_9.a.w)) + (d_4 * dist))))), 0.002);
    float _e40 = back_at(depth_5, ivec2(ivec2((uv_4 * vec2(vec2(z_4))))), (z_4 - ivec2(1)));
    float _e41 = along(lens_9, d_4);
    float _e42 = far(lens_9, _e40, _e41);
    if (((h_2 > 0.0) && (_e42 < (dist * ((h_2 > 4.0) ? 0.985 : 0.85))))) {
        return false;
    }
    return (_e42 < ((dist * 1.05) + ((max(-(h_2), 0.0) * 1.3) / steep)));
}

vec4 corners(highp sampler2D depth_6, highp sampler2D sheet_2, vec2 uv_5) {
    ivec2 z = ivec2(0);
    z = ivec2(uvec2(textureSize(sheet_2, 0).xy));
    {
        z = ivec2(uvec2(textureSize(depth_6, 0).xy));
    }
    ivec2 _e8 = z;
    vec2 at_5 = ((uv_5 * vec2(vec2(_e8))) - vec2(0.5));
    return vec4(floor(at_5), (at_5 - floor(at_5)));
}

float corner_height(S2_Lens lens_10, highp sampler2D depth_7, ivec2 i_2) {
    {
        float _e4 = depth_height(lens_10, depth_7, i_2);
        return _e4;
    }
}

float shore_mix(vec4 h_3, vec2 q_12) {
    vec4 w_3 = (vec4(((1.0 - q_12.x) * (1.0 - q_12.y)), (q_12.x * (1.0 - q_12.y)), ((1.0 - q_12.x) * q_12.y), (q_12.x * q_12.y)) * (vec4(1.0) - step(vec4(50000.0), h_3)));
    float n_1 = (((w_3.x + w_3.y) + w_3.z) + w_3.w);
    if ((n_1 < 0.001)) {
        return -61.0;
    }
    return (dot(clamp(h_3, vec4(-60.0), vec4(60.0)), w_3) / n_1);
}

float shore_at(S2_Lens lens_11, highp sampler2D depth_8, highp sampler2D sheet_4, vec2 uv_6) {
    vec4 _e4 = corners(depth_8, sheet_4, uv_6);
    ivec2 i_11 = ivec2(ivec2(_e4.xy));
    float _e8 = corner_height(lens_11, depth_8, i_11);
    float _e13 = corner_height(lens_11, depth_8, (i_11 + ivec2(1, 0)));
    float _e18 = corner_height(lens_11, depth_8, (i_11 + ivec2(0, 1)));
    float _e23 = corner_height(lens_11, depth_8, (i_11 + ivec2(1, 1)));
    vec4 h_9 = vec4(_e8, _e13, _e18, _e23);
    float _e26 = shore_mix(h_9, _e4.zw);
    return _e26;
}

S2_Far sheet_far(S2_Lens lens_12, highp sampler2D depth_9, highp sampler2D sheet_5, vec2 uv_7, vec3 d_5, float dist_1) {
    vec4 s = vec4(0.0);
    {
        vec4 _e7 = sheet_at(lens_12, depth_9, sheet_5, uv_7);
        s = _e7;
        float _e10 = s.w;
        bool _e11 = tells(lens_12, depth_9, uv_7, _e10, d_5, dist_1);
        if (_e11) {
            vec4 _e12 = s;
            float _e13 = shore_at(lens_12, depth_9, sheet_5, uv_7);
            return S2_Far(_e12, _e13);
        }
        return S2_Far(vec4(0.0, 0.0, 0.0, 60000.0), -61.0);
    }
}

bool land_before(S2_Lens lens_13, highp sampler2D depth_10, vec2 uv_8, vec3 d_6, float dist_2) {
    ivec2 z_5 = ivec2(uvec2(textureSize(depth_10, 0).xy));
    float _e15 = back_at(depth_10, ivec2(ivec2((uv_8 * vec2(vec2(z_5))))), (z_5 - ivec2(1)));
    float _e16 = along(lens_13, d_6);
    float _e17 = far(lens_13, _e15, _e16);
    return (_e17 < (dist_2 * 0.85));
}

vec2 seen_at(S2_Lens lens_14, vec3 p_2) {
    return (((((vec2(dot(p_2, lens_14.x.xyz), dot(p_2, lens_14.y.xyz)) / vec2(max(-(dot(p_2, lens_14.z.xyz)), 0.001))) / lens_14.wide.xy) + lens_14.wide.zw) * 0.5) + vec2(0.5));
}

vec3 bed_under(S2_Lens lens_15, highp sampler2D depth_11, highp sampler2D sheet_6, vec3 p_3, vec3 up, float height_var, vec2 uv_9) {
    vec2 r = vec2(0.0);
    float inside = 0.0;
    vec3 b_1 = vec3(0.0);
    float h_4 = 0.0;
    int pass = 0;
    r = uv_9;
    b_1 = p_3;
    h_4 = ((height_var > 50000.0) ? -60.0 : min(height_var, -0.5));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e60 = pass;
            pass = (_e60 + 1);
        }
        loop_init_1 = false;
        int _e22 = pass;
        if ((_e22 < 3)) {
        } else {
            break;
        }
        {
            float _e24 = h_4;
            b_1 = (p_3 + (up * _e24));
            vec3 _e27 = b_1;
            vec2 _e28 = seen_at(lens_15, _e27);
            vec2 e = min(_e28, (vec2(1.0) - _e28));
            inside = smoothstep(0.002, 0.05, min(e.x, e.y));
            float _e39 = inside;
            if ((_e39 <= 0.0)) {
                return vec3(uv_9, 0.0);
            }
            vec2 _e44 = rows(lens_15, _e28);
            r = clamp(_e44, vec2(0.002), vec2(0.998));
            vec2 _e50 = r;
            vec4 _e51 = sheet_at(lens_15, depth_11, sheet_6, _e50);
            float a = _e51.w;
            if ((a > -0.02)) {
                return vec3(uv_9, 0.0);
            }
            h_4 = max(a, -9000.0);
        }
    }
    vec2 _e62 = r;
    float _e63 = inside;
    vec2 _e64 = r;
    vec3 _e65 = b_1;
    float _e67 = ground_far(lens_15, depth_11, _e64, normalize(_e65));
    vec3 _e68 = b_1;
    return vec3(_e62, (_e63 * smoothstep(0.35, 0.15, abs(((_e67 / length(_e68)) - 1.0)))));
}

S4_Shore shore(S2_Lens lens_16, highp sampler2D depth_12, highp sampler2D sheet_7, S4_Place place_var) {
    vec4 s_1 = vec4(0.0);
    float h_5 = -60.0;
    vec3 below = vec3(0.0);
    bool local = false;
    bool local_1 = false;
    below = vec3(place_var.uv, 0.0);
    if ((lens_16.more.x > 0.0)) {
        if ((place_var.dist > 80.0)) {
            S2_Far _e25 = sheet_far(lens_16, depth_12, sheet_7, place_var.uv, -(place_var.eye), place_var.dist);
            s_1 = _e25.sheet;
            h_5 = _e25.shore;
            float _e29 = shore_at(lens_16, depth_12, sheet_7, place_var.uv);
            if ((_e29 > 0.0)) {
                local = (ivec2(uvec2(textureSize(depth_12, 0).xy)).x >= int((lens_16.size.x * 0.9)));
            } else {
                local = false;
            }
            bool _e44 = local;
            if (_e44) {
                bool _e51 = land_before(lens_16, depth_12, place_var.uv, -(place_var.eye), place_var.dist);
                local_1 = _e51;
            } else {
                local_1 = false;
            }
            bool _e53 = local_1;
            if (_e53) {
                s_1.w = _e29;
                h_5 = _e29;
            }
        } else {
            vec4 _e56 = sheet_at(lens_16, depth_12, sheet_7, place_var.uv);
            s_1 = _e56;
            float _e58 = shore_at(lens_16, depth_12, sheet_7, place_var.uv);
            h_5 = _e58;
        }
        if ((place_var.dist > 200.0)) {
            float _e65 = s_1.w;
            vec3 _e67 = bed_under(lens_16, depth_12, sheet_7, place_var.still, place_var.up, _e65, place_var.uv);
            below = _e67;
            float _e69 = below.z;
            below.z = (_e69 * smoothstep(200.0, 500.0, place_var.dist));
            float _e76 = below.z;
            if ((_e76 > 0.0)) {
                vec3 _e79 = below;
                vec4 _e81 = sheet_at(lens_16, depth_12, sheet_7, _e79.xy);
                float _e83 = s_1.w;
                if ((_e83 > 50000.0)) {
                    s_1 = _e81;
                } else {
                    vec4 _e86 = s_1;
                    float _e88 = below.z;
                    s_1 = mix(_e86, _e81, _e88);
                }
            }
        }
    }
    float _e91 = s_1.w;
    bool none = (_e91 > 50000.0);
    if (none) {
        s_1 = vec4(0.0, 0.0, 0.0, -4000.0);
    }
    vec4 _e99 = s_1;
    float _e100 = h_5;
    vec3 _e101 = below;
    return S4_Shore(_e99, _e100, _e101, none);
}

void main() {
    uint i_in = uint(gl_VertexID);
    int i_12 = int(i_in);
    vec2 uv_12 = vec2(float(((i_12 << 1u) & 2)), float((i_12 & 2)));
    Corner _tmp_return = Corner(vec4(((uv_12 * 2.0) - vec2(1.0)), 0.0, 1.0), uv_12);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    return;
}
)";

inline constexpr const char* kFragment = R"(
#if NEMI_HDR
struct S2_Lens {
    mat4x4 clip;
    vec4 wide;
    vec4 x;
    vec4 y;
    vec4 z;
    vec4 depth;
    vec4 up;
    vec4 a;
    vec4 b;
    vec4 sun;
    vec4 grid;
    vec4 size;
    vec4 down;
    vec4 lost;
    vec4 more;
    vec4 rows;
    vec4 tint;
};
struct S4_Place {
    vec3 at;
    vec3 still;
    vec3 eye;
    vec3 up;
    vec2 uv;
    float mesh;
    float wet;
    float dist;
    float mu;
};
struct Air {
    vec4 sun;
    vec4 sky;
    vec4 fog;
    vec4 zenith;
    vec4 glow;
};
struct S2_Far {
    vec4 sheet;
    float shore;
};
struct S4_Shore {
    vec4 sheet;
    float height;
    vec3 under;
    bool none;
};
struct Corner {
    vec4 position;
    vec2 uv;
};
layout(std140) uniform U0 { S2_Lens u0; };

layout(std140) uniform U2 { Air u2; };

uniform highp sampler2D tex5;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

float back_at(highp sampler2D depth, ivec2 i_1, ivec2 last) {
    vec4 _e7 = texelFetch(depth, min(max(i_1, ivec2(0)), last), 0);
    return (1.0 - _e7.x);
}

float far(S2_Lens lens_1, float back, float along_var) {
    if ((back <= 0.0)) {
        return 1e30;
    }
    float d_6_ = ((lens_1.depth.x / (back + lens_1.depth.y)) / along_var);
    return (d_6_ * lens_1.depth.w);
}

float along(S2_Lens lens_2, vec3 d_2) {
    return max(-(dot(d_2, lens_2.z.xyz)), 0.0001);
}

float ground_far(S2_Lens lens_3, highp sampler2D depth_1, vec2 uv, vec3 d_3) {
    float b = 0.0;
    ivec2 z_2 = ivec2(uvec2(textureSize(depth_1, 0).xy));
    vec2 at_4 = ((uv * vec2(vec2(z_2))) - vec2(0.5));
    vec2 f_2 = floor(at_4);
    vec2 q_29 = (at_4 - f_2);
    ivec2 i_9 = ivec2(ivec2(f_2));
    float _e19 = back_at(depth_1, i_9, (z_2 - ivec2(1)));
    float _e27 = back_at(depth_1, (i_9 + ivec2(1, 0)), (z_2 - ivec2(1)));
    float _e35 = back_at(depth_1, (i_9 + ivec2(0, 1)), (z_2 - ivec2(1)));
    float _e43 = back_at(depth_1, (i_9 + ivec2(1, 1)), (z_2 - ivec2(1)));
    vec4 h_8 = vec4(_e19, _e27, _e35, _e43);
    float low = min(min(h_8.x, h_8.y), min(h_8.z, h_8.w));
    float high_1 = max(max(h_8.x, h_8.y), max(h_8.z, h_8.w));
    b = mix(mix(h_8.x, h_8.y, q_29.x), mix(h_8.z, h_8.w, q_29.x), q_29.y);
    if ((high_1 > (low * 1.15))) {
        b = ((q_29.y < 0.5) ? ((q_29.x < 0.5) ? h_8.x : h_8.y) : ((q_29.x < 0.5) ? h_8.z : h_8.w));
    }
    float _e89 = b;
    float _e90 = along(lens_3, d_3);
    float _e91 = far(lens_3, _e89, _e90);
    return _e91;
}

vec3 decode(vec3 c) {
    {
        vec3 c_8_ = max(c, vec3(0.0));
        vec3 low_9_ = (c_8_ / vec3(12.92));
        vec3 high_10_ = pow(((c_8_ + vec3(0.055)) / vec3(1.055)), vec3(2.4));
        return vec3(((c_8_.x <= 0.04045) ? low_9_.x : high_10_.x), ((c_8_.y <= 0.04045) ? low_9_.y : high_10_.y), ((c_8_.z <= 0.04045) ? low_9_.z : high_10_.z));
    }
}

vec3 sun_light(Air air) {
    vec3 _e3 = decode(air.sun.xyz);
    return ((_e3 * air.sun.w) * 3.14159);
}

vec3 sky_light(Air air_1) {
    vec3 _e3 = decode(air_1.sky.xyz);
    return (mix(_e3, vec3(dot(_e3, vec3(0.3, 0.6, 0.1))), 0.45) * 3.14159);
}

vec3 ray(S2_Lens lens_5, vec2 uv_1) {
    vec2 s_4 = ((((uv_1 * 2.0) - vec2(1.0)) - lens_5.wide.zw) * lens_5.wide.xy);
    return normalize((((lens_5.x.xyz * s_4.x) + (lens_5.y.xyz * s_4.y)) - lens_5.z.xyz));
}

vec2 rows(S2_Lens lens_6, vec2 uv_2) {
    return ((lens_6.rows.x > 0.5) ? vec2(uv_2.x, (1.0 - uv_2.y)) : uv_2);
}

float depth_height(S2_Lens lens_7, highp sampler2D depth_3, ivec2 at_2) {
    ivec2 z_3 = ivec2(uvec2(textureSize(depth_3, 0).xy));
    ivec2 i_10 = min(max(at_2, ivec2(0)), (z_3 - ivec2(1)));
    vec2 _e19 = rows(lens_7, ((vec2(vec2(i_10)) + vec2(0.5)) / vec2(vec2(z_3))));
    vec3 _e20 = ray(lens_7, _e19);
    vec4 _e22 = texelFetch(depth_3, i_10, 0);
    float back_2 = (1.0 - _e22.x);
    if ((back_2 <= 1e-7)) {
        return 60000.0;
    }
    float _e29 = along(lens_7, _e20);
    float _e30 = far(lens_7, back_2, _e29);
    float c_7 = (dot(_e20, lens_7.up.xyz) * _e30);
    return ((lens_7.up.w + c_7) + (((_e30 * _e30) - (c_7 * c_7)) / (2.0 * lens_7.a.w)));
}

vec4 sheet_at(S2_Lens lens_8, highp sampler2D depth_4, highp sampler2D sheet_1, vec2 uv_3) {
    vec4 s_5 = textureLod(sheet_1, vec2(uv_3), 0.0);
    {
        float _e15 = depth_height(lens_8, depth_4, ivec2(ivec2((uv_3 * vec2(vec2(ivec2(uvec2(textureSize(depth_4, 0).xy))))))));
        return vec4(s_5.xyz, _e15);
    }
}

bool tells(S2_Lens lens_9, highp sampler2D depth_5, vec2 uv_4, float h_2, vec3 d_4, float dist) {
    if ((h_2 > 50000.0)) {
        return false;
    }
    if (((h_2 < -90.0) || (dist > 200000.0))) {
        return true;
    }
    ivec2 z_4 = ivec2(uvec2(textureSize(depth_5, 0).xy));
    float steep = max(-(dot(d_4, normalize(((lens_9.up.xyz * (lens_9.up.w + lens_9.a.w)) + (d_4 * dist))))), 0.002);
    float _e40 = back_at(depth_5, ivec2(ivec2((uv_4 * vec2(vec2(z_4))))), (z_4 - ivec2(1)));
    float _e41 = along(lens_9, d_4);
    float _e42 = far(lens_9, _e40, _e41);
    if (((h_2 > 0.0) && (_e42 < (dist * ((h_2 > 4.0) ? 0.985 : 0.85))))) {
        return false;
    }
    return (_e42 < ((dist * 1.05) + ((max(-(h_2), 0.0) * 1.3) / steep)));
}

vec4 corners(highp sampler2D depth_6, highp sampler2D sheet_2, vec2 uv_5) {
    ivec2 z = ivec2(0);
    z = ivec2(uvec2(textureSize(sheet_2, 0).xy));
    {
        z = ivec2(uvec2(textureSize(depth_6, 0).xy));
    }
    ivec2 _e8 = z;
    vec2 at_5 = ((uv_5 * vec2(vec2(_e8))) - vec2(0.5));
    return vec4(floor(at_5), (at_5 - floor(at_5)));
}

float corner_height(S2_Lens lens_10, highp sampler2D depth_7, ivec2 i_2) {
    {
        float _e4 = depth_height(lens_10, depth_7, i_2);
        return _e4;
    }
}

float shore_mix(vec4 h_3, vec2 q_12) {
    vec4 w_3 = (vec4(((1.0 - q_12.x) * (1.0 - q_12.y)), (q_12.x * (1.0 - q_12.y)), ((1.0 - q_12.x) * q_12.y), (q_12.x * q_12.y)) * (vec4(1.0) - step(vec4(50000.0), h_3)));
    float n_1 = (((w_3.x + w_3.y) + w_3.z) + w_3.w);
    if ((n_1 < 0.001)) {
        return -61.0;
    }
    return (dot(clamp(h_3, vec4(-60.0), vec4(60.0)), w_3) / n_1);
}

float shore_at(S2_Lens lens_11, highp sampler2D depth_8, highp sampler2D sheet_4, vec2 uv_6) {
    vec4 _e4 = corners(depth_8, sheet_4, uv_6);
    ivec2 i_11 = ivec2(ivec2(_e4.xy));
    float _e8 = corner_height(lens_11, depth_8, i_11);
    float _e13 = corner_height(lens_11, depth_8, (i_11 + ivec2(1, 0)));
    float _e18 = corner_height(lens_11, depth_8, (i_11 + ivec2(0, 1)));
    float _e23 = corner_height(lens_11, depth_8, (i_11 + ivec2(1, 1)));
    vec4 h_9 = vec4(_e8, _e13, _e18, _e23);
    float _e26 = shore_mix(h_9, _e4.zw);
    return _e26;
}

S2_Far sheet_far(S2_Lens lens_12, highp sampler2D depth_9, highp sampler2D sheet_5, vec2 uv_7, vec3 d_5, float dist_1) {
    vec4 s = vec4(0.0);
    {
        vec4 _e7 = sheet_at(lens_12, depth_9, sheet_5, uv_7);
        s = _e7;
        float _e10 = s.w;
        bool _e11 = tells(lens_12, depth_9, uv_7, _e10, d_5, dist_1);
        if (_e11) {
            vec4 _e12 = s;
            float _e13 = shore_at(lens_12, depth_9, sheet_5, uv_7);
            return S2_Far(_e12, _e13);
        }
        return S2_Far(vec4(0.0, 0.0, 0.0, 60000.0), -61.0);
    }
}

bool land_before(S2_Lens lens_13, highp sampler2D depth_10, vec2 uv_8, vec3 d_6, float dist_2) {
    ivec2 z_5 = ivec2(uvec2(textureSize(depth_10, 0).xy));
    float _e15 = back_at(depth_10, ivec2(ivec2((uv_8 * vec2(vec2(z_5))))), (z_5 - ivec2(1)));
    float _e16 = along(lens_13, d_6);
    float _e17 = far(lens_13, _e15, _e16);
    return (_e17 < (dist_2 * 0.85));
}

vec2 seen_at(S2_Lens lens_14, vec3 p_2) {
    return (((((vec2(dot(p_2, lens_14.x.xyz), dot(p_2, lens_14.y.xyz)) / vec2(max(-(dot(p_2, lens_14.z.xyz)), 0.001))) / lens_14.wide.xy) + lens_14.wide.zw) * 0.5) + vec2(0.5));
}

vec3 bed_under(S2_Lens lens_15, highp sampler2D depth_11, highp sampler2D sheet_6, vec3 p_3, vec3 up, float height_var, vec2 uv_9) {
    vec2 r = vec2(0.0);
    float inside = 0.0;
    vec3 b_1 = vec3(0.0);
    float h_4 = 0.0;
    int pass = 0;
    r = uv_9;
    b_1 = p_3;
    h_4 = ((height_var > 50000.0) ? -60.0 : min(height_var, -0.5));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e60 = pass;
            pass = (_e60 + 1);
        }
        loop_init_1 = false;
        int _e22 = pass;
        if ((_e22 < 3)) {
        } else {
            break;
        }
        {
            float _e24 = h_4;
            b_1 = (p_3 + (up * _e24));
            vec3 _e27 = b_1;
            vec2 _e28 = seen_at(lens_15, _e27);
            vec2 e = min(_e28, (vec2(1.0) - _e28));
            inside = smoothstep(0.002, 0.05, min(e.x, e.y));
            float _e39 = inside;
            if ((_e39 <= 0.0)) {
                return vec3(uv_9, 0.0);
            }
            vec2 _e44 = rows(lens_15, _e28);
            r = clamp(_e44, vec2(0.002), vec2(0.998));
            vec2 _e50 = r;
            vec4 _e51 = sheet_at(lens_15, depth_11, sheet_6, _e50);
            float a = _e51.w;
            if ((a > -0.02)) {
                return vec3(uv_9, 0.0);
            }
            h_4 = max(a, -9000.0);
        }
    }
    vec2 _e62 = r;
    float _e63 = inside;
    vec2 _e64 = r;
    vec3 _e65 = b_1;
    float _e67 = ground_far(lens_15, depth_11, _e64, normalize(_e65));
    vec3 _e68 = b_1;
    return vec3(_e62, (_e63 * smoothstep(0.35, 0.15, abs(((_e67 / length(_e68)) - 1.0)))));
}

S4_Shore shore(S2_Lens lens_16, highp sampler2D depth_12, highp sampler2D sheet_7, S4_Place place_var) {
    vec4 s_1 = vec4(0.0);
    float h_5 = -60.0;
    vec3 below = vec3(0.0);
    bool local = false;
    bool local_1 = false;
    below = vec3(place_var.uv, 0.0);
    if ((lens_16.more.x > 0.0)) {
        if ((place_var.dist > 80.0)) {
            S2_Far _e25 = sheet_far(lens_16, depth_12, sheet_7, place_var.uv, -(place_var.eye), place_var.dist);
            s_1 = _e25.sheet;
            h_5 = _e25.shore;
            float _e29 = shore_at(lens_16, depth_12, sheet_7, place_var.uv);
            if ((_e29 > 0.0)) {
                local = (ivec2(uvec2(textureSize(depth_12, 0).xy)).x >= int((lens_16.size.x * 0.9)));
            } else {
                local = false;
            }
            bool _e44 = local;
            if (_e44) {
                bool _e51 = land_before(lens_16, depth_12, place_var.uv, -(place_var.eye), place_var.dist);
                local_1 = _e51;
            } else {
                local_1 = false;
            }
            bool _e53 = local_1;
            if (_e53) {
                s_1.w = _e29;
                h_5 = _e29;
            }
        } else {
            vec4 _e56 = sheet_at(lens_16, depth_12, sheet_7, place_var.uv);
            s_1 = _e56;
            float _e58 = shore_at(lens_16, depth_12, sheet_7, place_var.uv);
            h_5 = _e58;
        }
        if ((place_var.dist > 200.0)) {
            float _e65 = s_1.w;
            vec3 _e67 = bed_under(lens_16, depth_12, sheet_7, place_var.still, place_var.up, _e65, place_var.uv);
            below = _e67;
            float _e69 = below.z;
            below.z = (_e69 * smoothstep(200.0, 500.0, place_var.dist));
            float _e76 = below.z;
            if ((_e76 > 0.0)) {
                vec3 _e79 = below;
                vec4 _e81 = sheet_at(lens_16, depth_12, sheet_7, _e79.xy);
                float _e83 = s_1.w;
                if ((_e83 > 50000.0)) {
                    s_1 = _e81;
                } else {
                    vec4 _e86 = s_1;
                    float _e88 = below.z;
                    s_1 = mix(_e86, _e81, _e88);
                }
            }
        }
    }
    float _e91 = s_1.w;
    bool none = (_e91 > 50000.0);
    if (none) {
        s_1 = vec4(0.0, 0.0, 0.0, -4000.0);
    }
    vec4 _e99 = s_1;
    float _e100 = h_5;
    vec3 _e101 = below;
    return S4_Shore(_e99, _e100, _e101, none);
}

vec3 daylight(vec3 sun, vec3 sky, float mu) {
    return (((sun * max(mu, 0.0)) * 0.95) + sky);
}

)"
R"(vec3 sun_under(S2_Lens lens_18, vec3 up_1) {
    float mu_2 = dot(up_1, lens_18.sun.xyz);
    vec3 s_6 = ((lens_18.sun.xyz - (up_1 * mu_2)) * 0.75);
    return normalize((s_6 + (up_1 * sqrt(max((1.0 - dot(s_6, s_6)), 0.05)))));
}

vec3 glow(S2_Lens lens_19, vec3 d_8, float t_1, float depth_14, vec3 up_2, vec3 day) {
    vec3 light_6 = (day * exp((-(lens_19.down.xyz) * depth_14)));
    vec3 e_1 = max((lens_19.lost.xyz - (lens_19.down.xyz * dot(d_8, up_2))), (lens_19.lost.xyz * 0.12));
    vec3 b_2 = ((lens_19.lost.xyz * lens_19.tint.xyz) * exp(((1.25 * dot(d_8, up_2)) / (1.0 + max(dot(d_8, up_2), 0.0)))));
    vec3 _e46 = sun_under(lens_19, up_2);
    float k_2 = ((1.0 + (0.86 * 0.86)) - ((2.0 * 0.86) * dot(d_8, _e46)));
    float beam = ((0.78 * exp((-(depth_14) * 0.018))) * smoothstep(0.02, 0.3, dot(up_2, lens_19.sun.xyz)));
    return (((((light_6 * b_2) * (1.0 + (((beam * (1.0 - (0.86 * 0.86))) / (k_2 * sqrt(k_2))) * 0.24))) * (vec3(1.0) - exp((-(e_1) * t_1)))) / e_1) * 0.0796);
}

vec3 encode(vec3 c_1) {
    {
        return max(c_1, vec3(0.0));
    }
}

vec3 tone(vec3 c_2, bool map) {
    {
        return max(c_2, vec3(0.0));
    }
}

vec3 kept(Air air_2, vec3 light_2) {
    vec3 _e6 = tone(light_2, (air_2.sky.w > 0.5));
    vec3 _e7 = encode(_e6);
    return _e7;
}

void main() {
    Corner corner_var_2 = Corner(gl_FragCoord, _vs2fs_location0);
    S2_Lens lens_25 = u0;
    Air air_4 = u2;
    vec3 _e6 = ray(lens_25, corner_var_2.uv);
    vec2 _e9 = rows(lens_25, corner_var_2.uv);
    float _e10 = ground_far(lens_25, tex5, _e9, _e6);
    float t_4 = min(_e10, 10000.0);
    vec3 _e17 = sun_light(air_4);
    vec3 _e18 = sky_light(air_4);
    vec3 _e21 = daylight(_e17, _e18, lens_25.sun.w);
    vec3 _e22 = glow(lens_25, _e6, t_4, lens_25.down.w, lens_25.up.xyz, _e21);
    vec3 _e23 = kept(air_4, _e22);
    _fs2p_location0 = vec4(_e23, 1.0);
    return;
}
#else
struct S2_Lens {
    mat4x4 clip;
    vec4 wide;
    vec4 x;
    vec4 y;
    vec4 z;
    vec4 depth;
    vec4 up;
    vec4 a;
    vec4 b;
    vec4 sun;
    vec4 grid;
    vec4 size;
    vec4 down;
    vec4 lost;
    vec4 more;
    vec4 rows;
    vec4 tint;
};
struct S4_Place {
    vec3 at;
    vec3 still;
    vec3 eye;
    vec3 up;
    vec2 uv;
    float mesh;
    float wet;
    float dist;
    float mu;
};
struct Air {
    vec4 sun;
    vec4 sky;
    vec4 fog;
    vec4 zenith;
    vec4 glow;
};
struct S2_Far {
    vec4 sheet;
    float shore;
};
struct S4_Shore {
    vec4 sheet;
    float height;
    vec3 under;
    bool none;
};
struct Corner {
    vec4 position;
    vec2 uv;
};
layout(std140) uniform U0 { S2_Lens u0; };

layout(std140) uniform U2 { Air u2; };

uniform highp sampler2D tex5;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

float back_at(highp sampler2D depth, ivec2 i_1, ivec2 last) {
    vec4 _e7 = texelFetch(depth, min(max(i_1, ivec2(0)), last), 0);
    return (1.0 - _e7.x);
}

float far(S2_Lens lens_1, float back, float along_var) {
    if ((back <= 0.0)) {
        return 1e30;
    }
    float d_6_ = ((lens_1.depth.x / (back + lens_1.depth.y)) / along_var);
    return (d_6_ * lens_1.depth.w);
}

float along(S2_Lens lens_2, vec3 d_2) {
    return max(-(dot(d_2, lens_2.z.xyz)), 0.0001);
}

float ground_far(S2_Lens lens_3, highp sampler2D depth_1, vec2 uv, vec3 d_3) {
    float b = 0.0;
    ivec2 z_2 = ivec2(uvec2(textureSize(depth_1, 0).xy));
    vec2 at_4 = ((uv * vec2(vec2(z_2))) - vec2(0.5));
    vec2 f_2 = floor(at_4);
    vec2 q_29 = (at_4 - f_2);
    ivec2 i_9 = ivec2(ivec2(f_2));
    float _e19 = back_at(depth_1, i_9, (z_2 - ivec2(1)));
    float _e27 = back_at(depth_1, (i_9 + ivec2(1, 0)), (z_2 - ivec2(1)));
    float _e35 = back_at(depth_1, (i_9 + ivec2(0, 1)), (z_2 - ivec2(1)));
    float _e43 = back_at(depth_1, (i_9 + ivec2(1, 1)), (z_2 - ivec2(1)));
    vec4 h_8 = vec4(_e19, _e27, _e35, _e43);
    float low = min(min(h_8.x, h_8.y), min(h_8.z, h_8.w));
    float high_1 = max(max(h_8.x, h_8.y), max(h_8.z, h_8.w));
    b = mix(mix(h_8.x, h_8.y, q_29.x), mix(h_8.z, h_8.w, q_29.x), q_29.y);
    if ((high_1 > (low * 1.15))) {
        b = ((q_29.y < 0.5) ? ((q_29.x < 0.5) ? h_8.x : h_8.y) : ((q_29.x < 0.5) ? h_8.z : h_8.w));
    }
    float _e89 = b;
    float _e90 = along(lens_3, d_3);
    float _e91 = far(lens_3, _e89, _e90);
    return _e91;
}

vec3 decode(vec3 c) {
    return (c * c);
}

vec3 sun_light(Air air) {
    vec3 _e3 = decode(air.sun.xyz);
    return ((_e3 * air.sun.w) * 3.14159);
}

vec3 sky_light(Air air_1) {
    vec3 _e3 = decode(air_1.sky.xyz);
    return (mix(_e3, vec3(dot(_e3, vec3(0.3, 0.6, 0.1))), 0.45) * 3.14159);
}

vec3 ray(S2_Lens lens_5, vec2 uv_1) {
    vec2 s_4 = ((((uv_1 * 2.0) - vec2(1.0)) - lens_5.wide.zw) * lens_5.wide.xy);
    return normalize((((lens_5.x.xyz * s_4.x) + (lens_5.y.xyz * s_4.y)) - lens_5.z.xyz));
}

vec2 rows(S2_Lens lens_6, vec2 uv_2) {
    return ((lens_6.rows.x > 0.5) ? vec2(uv_2.x, (1.0 - uv_2.y)) : uv_2);
}

float depth_height(S2_Lens lens_7, highp sampler2D depth_3, ivec2 at_2) {
    ivec2 z_3 = ivec2(uvec2(textureSize(depth_3, 0).xy));
    ivec2 i_10 = min(max(at_2, ivec2(0)), (z_3 - ivec2(1)));
    vec2 _e19 = rows(lens_7, ((vec2(vec2(i_10)) + vec2(0.5)) / vec2(vec2(z_3))));
    vec3 _e20 = ray(lens_7, _e19);
    vec4 _e22 = texelFetch(depth_3, i_10, 0);
    float back_2 = (1.0 - _e22.x);
    if ((back_2 <= 1e-7)) {
        return 60000.0;
    }
    float _e29 = along(lens_7, _e20);
    float _e30 = far(lens_7, back_2, _e29);
    float c_7 = (dot(_e20, lens_7.up.xyz) * _e30);
    return ((lens_7.up.w + c_7) + (((_e30 * _e30) - (c_7 * c_7)) / (2.0 * lens_7.a.w)));
}

vec4 sheet_at(S2_Lens lens_8, highp sampler2D depth_4, highp sampler2D sheet_1, vec2 uv_3) {
    vec4 s_5 = textureLod(sheet_1, vec2(uv_3), 0.0);
    {
        float _e15 = depth_height(lens_8, depth_4, ivec2(ivec2((uv_3 * vec2(vec2(ivec2(uvec2(textureSize(depth_4, 0).xy))))))));
        return vec4(s_5.xyz, _e15);
    }
}

bool tells(S2_Lens lens_9, highp sampler2D depth_5, vec2 uv_4, float h_2, vec3 d_4, float dist) {
    if ((h_2 > 50000.0)) {
        return false;
    }
    if (((h_2 < -90.0) || (dist > 200000.0))) {
        return true;
    }
    ivec2 z_4 = ivec2(uvec2(textureSize(depth_5, 0).xy));
    float steep = max(-(dot(d_4, normalize(((lens_9.up.xyz * (lens_9.up.w + lens_9.a.w)) + (d_4 * dist))))), 0.002);
    float _e40 = back_at(depth_5, ivec2(ivec2((uv_4 * vec2(vec2(z_4))))), (z_4 - ivec2(1)));
    float _e41 = along(lens_9, d_4);
    float _e42 = far(lens_9, _e40, _e41);
    if (((h_2 > 0.0) && (_e42 < (dist * ((h_2 > 4.0) ? 0.985 : 0.85))))) {
        return false;
    }
    return (_e42 < ((dist * 1.05) + ((max(-(h_2), 0.0) * 1.3) / steep)));
}

vec4 corners(highp sampler2D depth_6, highp sampler2D sheet_2, vec2 uv_5) {
    ivec2 z = ivec2(0);
    z = ivec2(uvec2(textureSize(sheet_2, 0).xy));
    {
        z = ivec2(uvec2(textureSize(depth_6, 0).xy));
    }
    ivec2 _e8 = z;
    vec2 at_5 = ((uv_5 * vec2(vec2(_e8))) - vec2(0.5));
    return vec4(floor(at_5), (at_5 - floor(at_5)));
}

float corner_height(S2_Lens lens_10, highp sampler2D depth_7, ivec2 i_2) {
    {
        float _e4 = depth_height(lens_10, depth_7, i_2);
        return _e4;
    }
}

float shore_mix(vec4 h_3, vec2 q_12) {
    vec4 w_3 = (vec4(((1.0 - q_12.x) * (1.0 - q_12.y)), (q_12.x * (1.0 - q_12.y)), ((1.0 - q_12.x) * q_12.y), (q_12.x * q_12.y)) * (vec4(1.0) - step(vec4(50000.0), h_3)));
    float n_1 = (((w_3.x + w_3.y) + w_3.z) + w_3.w);
    if ((n_1 < 0.001)) {
        return -61.0;
    }
    return (dot(clamp(h_3, vec4(-60.0), vec4(60.0)), w_3) / n_1);
}

float shore_at(S2_Lens lens_11, highp sampler2D depth_8, highp sampler2D sheet_4, vec2 uv_6) {
    vec4 _e4 = corners(depth_8, sheet_4, uv_6);
    ivec2 i_11 = ivec2(ivec2(_e4.xy));
    float _e8 = corner_height(lens_11, depth_8, i_11);
    float _e13 = corner_height(lens_11, depth_8, (i_11 + ivec2(1, 0)));
    float _e18 = corner_height(lens_11, depth_8, (i_11 + ivec2(0, 1)));
    float _e23 = corner_height(lens_11, depth_8, (i_11 + ivec2(1, 1)));
    vec4 h_9 = vec4(_e8, _e13, _e18, _e23);
    float _e26 = shore_mix(h_9, _e4.zw);
    return _e26;
}

S2_Far sheet_far(S2_Lens lens_12, highp sampler2D depth_9, highp sampler2D sheet_5, vec2 uv_7, vec3 d_5, float dist_1) {
    vec4 s = vec4(0.0);
    {
        vec4 _e7 = sheet_at(lens_12, depth_9, sheet_5, uv_7);
        s = _e7;
        float _e10 = s.w;
        bool _e11 = tells(lens_12, depth_9, uv_7, _e10, d_5, dist_1);
        if (_e11) {
            vec4 _e12 = s;
            float _e13 = shore_at(lens_12, depth_9, sheet_5, uv_7);
            return S2_Far(_e12, _e13);
        }
        return S2_Far(vec4(0.0, 0.0, 0.0, 60000.0), -61.0);
    }
}

bool land_before(S2_Lens lens_13, highp sampler2D depth_10, vec2 uv_8, vec3 d_6, float dist_2) {
    ivec2 z_5 = ivec2(uvec2(textureSize(depth_10, 0).xy));
    float _e15 = back_at(depth_10, ivec2(ivec2((uv_8 * vec2(vec2(z_5))))), (z_5 - ivec2(1)));
    float _e16 = along(lens_13, d_6);
    float _e17 = far(lens_13, _e15, _e16);
    return (_e17 < (dist_2 * 0.85));
}

vec2 seen_at(S2_Lens lens_14, vec3 p_2) {
    return (((((vec2(dot(p_2, lens_14.x.xyz), dot(p_2, lens_14.y.xyz)) / vec2(max(-(dot(p_2, lens_14.z.xyz)), 0.001))) / lens_14.wide.xy) + lens_14.wide.zw) * 0.5) + vec2(0.5));
}

vec3 bed_under(S2_Lens lens_15, highp sampler2D depth_11, highp sampler2D sheet_6, vec3 p_3, vec3 up, float height_var, vec2 uv_9) {
    vec2 r = vec2(0.0);
    float inside = 0.0;
    vec3 b_1 = vec3(0.0);
    float h_4 = 0.0;
    int pass = 0;
    r = uv_9;
    b_1 = p_3;
    h_4 = ((height_var > 50000.0) ? -60.0 : min(height_var, -0.5));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e60 = pass;
            pass = (_e60 + 1);
        }
        loop_init_1 = false;
        int _e22 = pass;
        if ((_e22 < 3)) {
        } else {
            break;
        }
        {
            float _e24 = h_4;
            b_1 = (p_3 + (up * _e24));
            vec3 _e27 = b_1;
            vec2 _e28 = seen_at(lens_15, _e27);
            vec2 e = min(_e28, (vec2(1.0) - _e28));
            inside = smoothstep(0.002, 0.05, min(e.x, e.y));
            float _e39 = inside;
            if ((_e39 <= 0.0)) {
                return vec3(uv_9, 0.0);
            }
            vec2 _e44 = rows(lens_15, _e28);
            r = clamp(_e44, vec2(0.002), vec2(0.998));
            vec2 _e50 = r;
            vec4 _e51 = sheet_at(lens_15, depth_11, sheet_6, _e50);
            float a = _e51.w;
            if ((a > -0.02)) {
                return vec3(uv_9, 0.0);
            }
            h_4 = max(a, -9000.0);
        }
    }
    vec2 _e62 = r;
    float _e63 = inside;
    vec2 _e64 = r;
    vec3 _e65 = b_1;
    float _e67 = ground_far(lens_15, depth_11, _e64, normalize(_e65));
    vec3 _e68 = b_1;
    return vec3(_e62, (_e63 * smoothstep(0.35, 0.15, abs(((_e67 / length(_e68)) - 1.0)))));
}

S4_Shore shore(S2_Lens lens_16, highp sampler2D depth_12, highp sampler2D sheet_7, S4_Place place_var) {
    vec4 s_1 = vec4(0.0);
    float h_5 = -60.0;
    vec3 below = vec3(0.0);
    bool local = false;
    bool local_1 = false;
    below = vec3(place_var.uv, 0.0);
    if ((lens_16.more.x > 0.0)) {
        if ((place_var.dist > 80.0)) {
            S2_Far _e25 = sheet_far(lens_16, depth_12, sheet_7, place_var.uv, -(place_var.eye), place_var.dist);
            s_1 = _e25.sheet;
            h_5 = _e25.shore;
            float _e29 = shore_at(lens_16, depth_12, sheet_7, place_var.uv);
            if ((_e29 > 0.0)) {
                local = (ivec2(uvec2(textureSize(depth_12, 0).xy)).x >= int((lens_16.size.x * 0.9)));
            } else {
                local = false;
            }
            bool _e44 = local;
            if (_e44) {
                bool _e51 = land_before(lens_16, depth_12, place_var.uv, -(place_var.eye), place_var.dist);
                local_1 = _e51;
            } else {
)"
R"(                local_1 = false;
            }
            bool _e53 = local_1;
            if (_e53) {
                s_1.w = _e29;
                h_5 = _e29;
            }
        } else {
            vec4 _e56 = sheet_at(lens_16, depth_12, sheet_7, place_var.uv);
            s_1 = _e56;
            float _e58 = shore_at(lens_16, depth_12, sheet_7, place_var.uv);
            h_5 = _e58;
        }
        if ((place_var.dist > 200.0)) {
            float _e65 = s_1.w;
            vec3 _e67 = bed_under(lens_16, depth_12, sheet_7, place_var.still, place_var.up, _e65, place_var.uv);
            below = _e67;
            float _e69 = below.z;
            below.z = (_e69 * smoothstep(200.0, 500.0, place_var.dist));
            float _e76 = below.z;
            if ((_e76 > 0.0)) {
                vec3 _e79 = below;
                vec4 _e81 = sheet_at(lens_16, depth_12, sheet_7, _e79.xy);
                float _e83 = s_1.w;
                if ((_e83 > 50000.0)) {
                    s_1 = _e81;
                } else {
                    vec4 _e86 = s_1;
                    float _e88 = below.z;
                    s_1 = mix(_e86, _e81, _e88);
                }
            }
        }
    }
    float _e91 = s_1.w;
    bool none = (_e91 > 50000.0);
    if (none) {
        s_1 = vec4(0.0, 0.0, 0.0, -4000.0);
    }
    vec4 _e99 = s_1;
    float _e100 = h_5;
    vec3 _e101 = below;
    return S4_Shore(_e99, _e100, _e101, none);
}

vec3 daylight(vec3 sun, vec3 sky, float mu) {
    return (((sun * max(mu, 0.0)) * 0.95) + sky);
}

vec3 sun_under(S2_Lens lens_18, vec3 up_1) {
    float mu_2 = dot(up_1, lens_18.sun.xyz);
    vec3 s_6 = ((lens_18.sun.xyz - (up_1 * mu_2)) * 0.75);
    return normalize((s_6 + (up_1 * sqrt(max((1.0 - dot(s_6, s_6)), 0.05)))));
}

vec3 glow(S2_Lens lens_19, vec3 d_8, float t_1, float depth_14, vec3 up_2, vec3 day) {
    vec3 light_6 = (day * exp((-(lens_19.down.xyz) * depth_14)));
    vec3 e_1 = max((lens_19.lost.xyz - (lens_19.down.xyz * dot(d_8, up_2))), (lens_19.lost.xyz * 0.12));
    vec3 b_2 = ((lens_19.lost.xyz * lens_19.tint.xyz) * exp(((1.25 * dot(d_8, up_2)) / (1.0 + max(dot(d_8, up_2), 0.0)))));
    vec3 _e46 = sun_under(lens_19, up_2);
    float k_2 = ((1.0 + (0.86 * 0.86)) - ((2.0 * 0.86) * dot(d_8, _e46)));
    float beam = ((0.78 * exp((-(depth_14) * 0.018))) * smoothstep(0.02, 0.3, dot(up_2, lens_19.sun.xyz)));
    return (((((light_6 * b_2) * (1.0 + (((beam * (1.0 - (0.86 * 0.86))) / (k_2 * sqrt(k_2))) * 0.24))) * (vec3(1.0) - exp((-(e_1) * t_1)))) / e_1) * 0.0796);
}

vec3 encode(vec3 c_1) {
    return sqrt(c_1);
}

vec3 tone(vec3 c_2, bool map) {
    if (map) {
        return clamp(((c_2 * ((2.51 * c_2) + vec3(0.03))) / ((c_2 * ((2.43 * c_2) + vec3(0.59))) + vec3(0.14))), vec3(0.0), vec3(1.0));
    }
    return clamp(c_2, vec3(0.0), vec3(1.0));
}

vec3 kept(Air air_2, vec3 light_2) {
    vec3 _e6 = tone(light_2, (air_2.sky.w > 0.5));
    vec3 _e7 = encode(_e6);
    return _e7;
}

void main() {
    Corner corner_var_2 = Corner(gl_FragCoord, _vs2fs_location0);
    S2_Lens lens_25 = u0;
    Air air_4 = u2;
    vec3 _e6 = ray(lens_25, corner_var_2.uv);
    vec2 _e9 = rows(lens_25, corner_var_2.uv);
    float _e10 = ground_far(lens_25, tex5, _e9, _e6);
    float t_4 = min(_e10, 10000.0);
    vec3 _e17 = sun_light(air_4);
    vec3 _e18 = sky_light(air_4);
    vec3 _e21 = daylight(_e17, _e18, lens_25.sun.w);
    vec3 _e22 = glow(lens_25, _e6, t_4, lens_25.down.w, lens_25.up.xyz, _e21);
    vec3 _e23 = kept(air_4, _e22);
    _fs2p_location0 = vec4(_e23, 1.0);
    return;
}
#endif
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if NEMI_HDR
struct S2_Lens {
    float4x4 clip;
    float4 wide;
    float4 x;
    float4 y;
    float4 z;
    float4 depth;
    float4 up;
    float4 a;
    float4 b;
    float4 sun;
    float4 grid;
    float4 size_;
    float4 down;
    float4 lost;
    float4 more;
    float4 rows;
    float4 tint;
};

struct S4_Corner {
    float4 position [[position]];
    float3 still [[user(locn0)]];
    float3 moved [[user(locn1)]];
    float3 beach [[user(locn2)]];
};

struct S4_Place {
    float3 at;
    float3 still;
    float3 eye;
    float3 up;
    float2 uv;
    float mesh_;
    float wet;
    float dist;
    float mu;
};

struct Air {
    float4 sun;
    float4 sky;
    float4 fog;
    float4 zenith;
    float4 glow;
};

struct S2_Far {
    float4 sheet;
    float shore;
};

struct S4_Shore {
    float4 sheet;
    float height;
    float3 under;
    bool none;
};

struct S5_Slope {
    float2 seen;
    float2 rough;
    float foam;
};

struct S4_Light {
    float3 sun;
    float3 sky;
    float3 lamp;
};

struct S5_Swash {
    float4 film;
    float2 slip;
};

struct S4_Foam {
    float wide;
    float middle;
    float fine;
};

struct S4_Seen {
    float4 light;
    float4 beach;
    float share;
    float fade;
    float3 normal;
    float sharp;
    float air;
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

inline __attribute__((always_inline)) float level_of(float2 q, float step_) {
    float d = max(abs(q.x), abs(q.y));
    return clamp(max(log2(max(d, 1.0f) / 104.0f) * 0.5f + 1.0f, log2(max(step_, 2.0f) / 2.0f) * 0.5f), 0.0f, 5.0f);
}

inline __attribute__((always_inline)) float4 cell(texture2d<float> bed, int x, int y, int l) {
    return bed.read(uint2(int2((x & 127) + l * 128, y & 127)));
}

inline __attribute__((always_inline)) float3 three(uint h) {
    return float3(float(h & 1023u), float((h >> 10) & 1023u), float((h >> 20) & 1023u)) / 1023.0f;
}

inline __attribute__((always_inline)) uint hashed(int3 p, uint seed) {
    uint h = seed * uint(2654435761u);
    h = (h ^ uint(p.x)) * uint(2246822519u);
    h = h ^ (h >> 15);
    h = (h ^ uint(p.y)) * uint(3266489917u);
    h = h ^ (h >> 13);
    h = (h ^ uint(p.z)) * uint(668265263);
    h = h ^ (h >> 16);
    return (h * uint(374761393)) ^ (h >> 11);
}

inline __attribute__((always_inline)) float noise(int3 cell_var, float3 f, uint seed) {
    float3 whole = floor(f);
    int3 from = cell_var + int3(int3(whole));
    float3 w = f - whole;
    float3 u = w * w * w * (w * (w * 6.0f - 15.0f) + 10.0f);
    float v = float(0.0f);
    for (int k = 0, k_end1 = 8; k < k_end1; k++) {
        int3 c = int3(k & 1, (k >> 1) & 1, k >> 2);
        float3 at = float3(float3(c));
        float3 m = mix(1.0f - u, u, at);
        v += m.x * m.y * m.z * dot(three(hashed(from + c, seed)) * 2.0f - 1.0f, w - at);
    }
    return v * 1.5f;
}

inline __attribute__((always_inline)) float3 sea_space_place(float3 p) {
    return p;
}

inline __attribute__((always_inline)) float reach_buf0(constant float4* waves, float slope, float surf_var) {
    return surf_var * waves[2].x * clamp(4.5f * slope, 0.08f, 0.42f) * smoothstep(0.6f, 0.3f, slope);
}

inline __attribute__((always_inline)) float sea_waves_noise_buf1(constant float4* waves, float2 q, int which, float2 wide, float t, uint seed) {
    return noise(int3(int2(int2(waves[21 + which].xy)), 0), float3(waves[13 + which].xy + q / wide, t), seed);
}

inline __attribute__((always_inline)) float4 front_buf2(constant float4* waves, float2 q, float soft_var, float wide) {
    float share = smoothstep(8.0f, 3.0f, soft_var) * smoothstep(-0.35f, 0.05f, soft_var) * waves[2].x;
    if (share <= 0.0f) {
        return float4(0.0f);
    }
    float n = sea_waves_noise_buf1(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf1(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = (waves[0].w + 2.0f * sqrt(max(soft_var, 0.0f) / waves[1].w) / waves[2].z) / 8.98246f + n * 0.55f;
    float u = fract(phase);
    float low = max(soft_var, 0.0f);
    float set = clamp(0.8f + 1.15f * sea_waves_noise_buf1(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.6f * sea_waves_noise_buf1(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.06f, 1.4f);
    float high = min(0.42f * low + 0.1f, 0.8f) * set * share;
    float face = smoothstep(1.0f - wide, 1.0f, u);
    float back = exp((-u) * 4.6f);
    float breaks = smoothstep(2.3f, 1.0f, low) * smoothstep(0.2f, 0.6f, set);
    float e = clamp((u - 1.0f + wide) / wide, 0.0f, 1.0f);
    float grow = float(0.0f);
    if (soft_var > 0.02f) {
        grow = high * (6.0f * e * (1.0f - e) / wide - 4.6f * back) / (sqrt(waves[1].w * soft_var) * waves[2].z * 8.98246f);
    }
    float wash = smoothstep(0.55f, 0.12f, soft_var) * (0.3f + 0.62f * exp((-u) * 2.6f));
    return float4(high * (face + back - 0.22f), share * max(breaks * min(set * 1.25f, 1.2f) * (max(face * face, exp((-u) * 6.5f)) + 0.05f), wash * 1.1f), share * max(breaks, wash * 8.0f), grow);
}

inline __attribute__((always_inline)) float shoal_buf3(constant float4* waves, int band, float d, float open_var) {
    return (1.0f - exp((-max(d, 0.0f)) / waves[3 + band].w)) * select(open_var, mix(0.4f, 1.0f, open_var), band > 2);
}

inline __attribute__((always_inline)) float2 sheet_uv_buf4(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float gust_buf5(constant float4* waves, float2 q, float pixel) {
    float a = smoothstep(400.0f, 130.0f, pixel);
    float b = smoothstep(90.0f, 30.0f, pixel);
    float g = float(0.0f);
    if (a > 0.0f) {
        g += 0.3f * a * sea_waves_noise_buf1(waves, q, 0, float2(1900.0f, 900.0f), waves[0].w * 0.004f, 401u);
    }
    if (b > 0.0f) {
        g += 0.35f * b * sea_waves_noise_buf1(waves, q, 1, float2(430.0f, 270.0f), waves[0].w * 0.012f, 402u);
    }
    return clamp(1.0f + g, 0.5f, 1.5f);
}

inline __attribute__((always_inline)) float3 moved_buf6(constant float4* waves, texture2d_array<float> sheet, sampler sheet_sampler, float2 q, float d, float soft_var, float spacing, float2 open_var, float slope) {
    float3 m = float3(0.0f);
    float g = gust_buf5(waves, q, spacing);
    for (int band = 0, band_end2 = 5; band < band_end2; band++) {
        float lod = log2(max(spacing * waves[3 + band].z, 0.001f)) + 1.5f;
        if (lod <= 7.0f) {
            m = m + sheet.sample(sheet_sampler, sheet_uv_buf4(waves, q, band), uint(band), level(max(lod, 0.0f))).xyz * shoal_buf3(waves, band, d, open_var.x) * select(1.0f, g, band > 2);
        }
    }
    m = m * waves[2].x;
    if ((spacing < 8.0f) && (soft_var < 14.0f)) {
        float wide = max(0.12f, 3.0f * spacing * slope / (sqrt(waves[1].w * max(soft_var, 0.05f)) * waves[2].z * 8.98246f));
        m.z += front_buf2(waves, q, soft_var, min(wide, 0.6f)).x * open_var.y * smoothstep(8.0f, 2.5f, spacing) * smoothstep(0.9f, 0.4f, wide);
    }
    m.z = max(m.z, (-0.6f) * max(d, 0.0f));
    return m;
}

inline __attribute__((always_inline)) float4 level_at_buf7(constant float4* levels, texture2d<float> bed, float2 q, int l) {
    float2 u = q / (2.0f * exp2(float(2 * l))) + levels[l].xy;
    float2 f = floor(u);
    int2 i = int2(int2(f)) + int2(int2(levels[l].zw)) + 128;
    float2 w = u - f;
    float4 near = mix(cell(bed, i.x, i.y, l), cell(bed, i.x + 1, i.y, l), w.x);
    float4 far_var = mix(cell(bed, i.x, i.y + 1, l), cell(bed, i.x + 1, i.y + 1, l), w.x);
    return mix(near, far_var, w.y);
}

inline __attribute__((always_inline)) float4 both_buf8(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    int l = int(floor(level_));
    float t = smoothstep(0.65f, 1.0f, level_ - float(l));
    float4 h = level_at_buf7(levels, bed, q, l);
    if ((t > 0.0f) && (l < 5)) {
        return mix(h, level_at_buf7(levels, bed, q, l + 1), t);
    }
    return h;
}

inline __attribute__((always_inline)) float2 open_buf9(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise) {
    float4 o = both_buf8(levels, bed, q, level_);
    return float2(o.y, smoothstep(0.35f, 0.8f, o.y) * smoothstep(-0.7f, 0.5f, (-dot(rise, o.zw)) / (length(rise) + 0.004f)));
}

inline __attribute__((always_inline)) float2 beach_open_buf10(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise, float h) {
    float b = max(length(rise), 0.03f);
    float far_var = clamp(h, 0.0f, 2.0f) / b + 6.0f;
    float2 a = (-rise) / b;
    float2 s = float2(-a.y, a.x);
    float2 o = float2(0.0f);
    for (int i = 0, i_end3 = 5; i < i_end3; i++) {
        float k = float(i) - 2.0f;
        o = o + open_buf9(levels, bed, q + (a * (1.0f - 0.09f * k * k) + s * k * 0.45f) * far_var * (1.0f + 0.2f * abs(k)), level_, rise);
    }
    return o * 0.2f;
}

inline __attribute__((always_inline)) float height_buf11(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    return both_buf8(levels, bed, q, level_).x;
}

inline __attribute__((always_inline)) float3 soft_buf12(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    float e = exp2(2.0f * floor(level_));
    float a = height_buf11(levels, bed, q + float2(-e, -e), level_);
    float b = height_buf11(levels, bed, q + float2(e, -e), level_);
    float c = height_buf11(levels, bed, q + float2(-e, e), level_);
    float d = height_buf11(levels, bed, q + float2(e, e), level_);
    return float3((a + b + c + d) * 0.25f, (b + d - a - c) / (4.0f * e), (c + d - a - b) / (4.0f * e));
}

inline __attribute__((always_inline)) float2 place_buf13(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

inline __attribute__((always_inline)) S4_Corner corner_buf14(S2_Lens lens, constant float4* waves, constant float4* levels, texture2d_array<float> moves, sampler moves_sampler, texture2d<float> bed, int index, int instance) {
    int r = index / 33;
    int s = (index % 33) + (int(lens.grid.w) + instance) * 32;
    float arc = select(min(exp((lens.grid.y + float(r)) * lens.grid.x), lens.grid.z), 0.0f, r == 0);
    float turn = 6.2831855f * float(s) / lens.size_.z;
    float radius = lens.a.w;
    float t = arc / radius;
    float t2 = t * t;
    float along_var = select(radius * sin(t), arc * (1.0f - t2 * (1.0f - t2 * 0.05f) / 6.0f), t < 0.25f);
    float down = select(radius * (1.0f - cos(t)), arc * t * 0.5f * (1.0f - t2 * (1.0f - t2 / 30.0f) / 12.0f), t < 0.25f);
    float3 side = lens.a.xyz * cos(turn) + lens.b.xyz * sin(turn);
    float3 p = side * along_var - lens.up.xyz * (lens.up.w + down);
    float3 up = normalize(lens.up.xyz * (radius - down) + side * along_var);
    float l = length(p);
    float space = max(arc * lens.grid.x, 0.02f);
    float nearer = float(0.0f);
    float3 m = float3(0.0f);
    float3 beach_var = float3(0.0f, 0.0f, 1.0f);
    if ((l < 20000.0f) && (lens.more.z > 0.0f)) {
        float2 q = place_buf13(waves, p);
        float level_ = level_of(q, space);
        float d = -height_buf11(levels, bed, q, level_);
        float soft_var = float(20.0f);
        float2 rise = float2(0.0f);
        if ((d < 20.0f) && (space < 8.0f)) {
            float3 b = soft_buf12(levels, bed, q, min(level_ + 1.0f, 5.0f));
            soft_var = -b.x;
            rise = b.yz;
        }
        float2 open_var = float2(0.0f);
        if (d < 0.3f) {
            open_var = beach_open_buf10(levels, bed, q, level_, rise, -d);
        } else {
            open_var = open_buf9(levels, bed, q, level_, rise);
        }
        m = moved_buf6(waves, moves, moves_sampler, q, d, soft_var, space, open_var, length(rise)) * smoothstep(20000.0f, 8000.0f, l);
        if (((d < 0.9f) && (space < 8.0f)) && (lens.more.x > 0.0f)) {
            float b = length(rise);
            float reach_var = reach_buf0(waves, b, open_var.y);
)"
R"(            float top = (1.0f - lens.rows.z) * 2.6f * reach_var * smoothstep(16.0f, 9.0f, l * l * lens.b.w / max(lens.up.w, 0.3f));
            float z = -d;
            float lift = smoothstep(0.008f, 0.02f, reach_var);
            float share = smoothstep(0.02f, 0.05f, reach_var);
            beach_var = float3(0.0f, m.z * (1.0f - share), share);
            if (((lift > 0.0f) && (top > 0.01f)) && (z < top)) {
                float on = smoothstep(0.4f, 0.1f, d) * lift;
                beach_var.x = smoothstep(0.7f, 0.4f, d) + smoothstep(0.1f, -0.05f, d);
                m.x *= 1.0f - on;
                m.y *= 1.0f - on;
                float lie = z + (0.08f + space * (0.03f + 0.6f * min(b, 0.3f))) * on;
                float eye = lens.up.w - 0.03f;
                if (z < eye) {
                    lie = min(lie, mix(z, eye, 0.7f));
                }
                m.z = mix(m.z, max(m.z, lie), lift);
                nearer = lift * mix(0.5f * smoothstep(0.9f, 0.5f, d), 1.0f, on) * min(0.3f + 0.02f * l, 0.3f * l);
            }
        }
    }
    float3 moved_var = p + waves[0].xyz * m.x + waves[1].xyz * m.y + up * m.z;
    float4 at = lens.clip * float4(sea_space_place(moved_var * (1.0f - nearer / max(length(moved_var), 0.001f)) / lens.depth.w), 1.0f);
    at.z -= at.w * 8e-7f * smoothstep(800.0f, 3000.0f, l);
    at.z = min(at.z, at.w * 0.9999995f);
    return S4_Corner{at, p, moved_var, beach_var};
}

inline __attribute__((always_inline)) float back_at(texture2d<float> depth, int2 i, int2 last) {
    return 1.0f - depth.read(uint2(clamp(i, int2(0), last))).x;
}

inline __attribute__((always_inline)) float way(float d) {
    return d;
}

inline __attribute__((always_inline)) float far(S2_Lens lens, float back, float along_var) {
    if (back <= 0.0f) {
        return 1e30f;
    }
    return way(lens.depth.x / (back + lens.depth.y) / along_var) * lens.depth.w;
}

inline __attribute__((always_inline)) float along(S2_Lens lens, float3 d) {
    return max(-dot(d, lens.z.xyz), 0.0001f);
}

inline __attribute__((always_inline)) float ground_far(S2_Lens lens, texture2d<float> depth, float2 uv, float3 d) {
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    float2 at = uv * float2(float2(z)) - 0.5f;
    float2 f = floor(at);
    float2 q = at - f;
    int2 i = int2(int2(f));
    float4 h = float4(back_at(depth, i, z - 1), back_at(depth, i + int2(1, 0), z - 1), back_at(depth, i + int2(0, 1), z - 1), back_at(depth, i + int2(1, 1), z - 1));
    float low = min(min(h.x, h.y), min(h.z, h.w));
    float high = max(max(h.x, h.y), max(h.z, h.w));
    float b = mix(mix(h.x, h.y, q.x), mix(h.z, h.w, q.x), q.y);
    if (high > low * 1.15f) {
        b = select(select(h.w, h.z, q.x < 0.5f), select(h.y, h.x, q.x < 0.5f), q.y < 0.5f);
    }
    return far(lens, b, along(lens, d));
}

inline __attribute__((always_inline)) S4_Place under(S2_Lens lens, S4_Corner corner_var, texture2d<float> depth) {
    float3 up = normalize(lens.up.xyz * (lens.up.w + lens.a.w) + corner_var.still);
    float3 eye = -normalize(corner_var.moved);
    float2 uv = corner_var.position.xy / lens.size_.xy;
    float mesh_ = length(corner_var.moved);
    float flat = dot(up, eye);
    float sea = max(lens.up.w - corner_var.beach.y, 0.01f) / max(flat, 0.002f);
    float bank = ground_far(lens, depth, uv, -eye);
    float over = sea - bank;
    float w = clamp(fwidth(over), 0.002f, 1.0f);
    float3 at = corner_var.moved;
    float3 still = corner_var.still;
    float wet = float(1.0f);
    if ((corner_var.beach.x > 0.0f) && (lens.lost.w < 0.5f)) {
        float s = smoothstep(1.0f, 1.9f, corner_var.beach.x);
        float t = min(sea, bank);
        wet = 1.0f - s * smoothstep(-w, w, select(over, 1000.0f, flat < 0.002f));
        if (t > mesh_) {
            at = (-eye) * mix(mesh_, t, s);
            still = mix(corner_var.still, (-eye) * t, s);
        }
    }
    return S4_Place{at, still, eye, up, uv, mesh_, wet, length(at), dot(up, lens.sun.xyz)};
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float3 decode(float3 c) {
    {
        return from_srgb(c);
    }
}

inline __attribute__((always_inline)) float3 sun_light(Air air) {
    return decode(air.sun.xyz) * air.sun.w * 3.14159f;
}

inline __attribute__((always_inline)) float3 sky_light(Air air) {
    float3 c = decode(air.sky.xyz);
    return mix(c, float3(dot(c, float3(0.3f, 0.6f, 0.1f))), 0.45f) * 3.14159f;
}

inline __attribute__((always_inline)) float3 ray(S2_Lens lens, float2 uv) {
    float2 s = (uv * 2.0f - 1.0f - lens.wide.zw) * lens.wide.xy;
    return normalize(lens.x.xyz * s.x + lens.y.xyz * s.y - lens.z.xyz);
}

inline __attribute__((always_inline)) float2 rows(S2_Lens lens, float2 uv) {
    return select(uv, float2(uv.x, 1.0f - uv.y), lens.rows.x > 0.5f);
}

inline __attribute__((always_inline)) float depth_height(S2_Lens lens, texture2d<float> depth, int2 at) {
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    int2 i = clamp(at, int2(0), z - 1);
    float3 d = ray(lens, rows(lens, (float2(float2(i)) + 0.5f) / float2(float2(z))));
    float back = 1.0f - depth.read(uint2(i)).x;
    if (back <= 1e-7f) {
        return 60000.0f;
    }
    float t = far(lens, back, along(lens, d));
    float c = dot(d, lens.up.xyz) * t;
    return lens.up.w + c + (t * t - c * c) / (2.0f * lens.a.w);
}

inline __attribute__((always_inline)) float4 sheet_at(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float2 uv) {
    float4 s = sheet.sample(sheet_sampler, uv, level(0.0f));
    {
        return float4(s.xyz, depth_height(lens, depth, int2(int2(uv * float2(float2(int2(int(depth.get_width()), int(depth.get_height()))))))));
    }
}

inline __attribute__((always_inline)) bool tells(S2_Lens lens, texture2d<float> depth, float2 uv, float h, float3 d, float dist) {
    if (h > 50000.0f) {
        return false;
    }
    if ((h < (-90.0f)) || (dist > 200000.0f)) {
        return true;
    }
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    float steep = max(-dot(d, normalize(lens.up.xyz * (lens.up.w + lens.a.w) + d * dist)), 0.002f);
    float t = far(lens, back_at(depth, int2(int2(uv * float2(float2(z)))), z - 1), along(lens, d));
    if ((h > 0.0f) && (t < dist * select(0.85f, 0.985f, h > 4.0f))) {
        return false;
    }
    return t < dist * 1.05f + max(-h, 0.0f) * 1.3f / steep;
}

inline __attribute__((always_inline)) float4 corners(texture2d<float> depth, texture2d<float> sheet, float2 uv) {
    int2 z = int2(int(sheet.get_width()), int(sheet.get_height()));
    {
        z = int2(int(depth.get_width()), int(depth.get_height()));
    }
    float2 at = uv * float2(float2(z)) - 0.5f;
    return float4(floor(at), at - floor(at));
}

inline __attribute__((always_inline)) float corner_height(S2_Lens lens, texture2d<float> depth, int2 i) {
    {
        return depth_height(lens, depth, i);
    }
}

inline __attribute__((always_inline)) float shore_mix(float4 h, float2 q) {
    float4 w = float4((1.0f - q.x) * (1.0f - q.y), q.x * (1.0f - q.y), (1.0f - q.x) * q.y, q.x * q.y) * (1.0f - step(float4(50000.0f), h));
    float n = w.x + w.y + w.z + w.w;
    if (n < 0.001f) {
        return -61.0f;
    }
    return dot(clamp(h, float4(-60.0f), float4(60.0f)), w) / n;
}

inline __attribute__((always_inline)) float shore_at(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, float2 uv) {
    float4 at = corners(depth, sheet, uv);
    int2 i = int2(int2(at.xy));
    float4 h = float4(corner_height(lens, depth, i), corner_height(lens, depth, i + int2(1, 0)), corner_height(lens, depth, i + int2(0, 1)), corner_height(lens, depth, i + int2(1, 1)));
    return shore_mix(h, at.zw);
}

inline __attribute__((always_inline)) S2_Far sheet_far(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float2 uv, float3 d, float dist) {
    {
        float4 s = sheet_at(lens, depth, sheet, sheet_sampler, uv);
        if (tells(lens, depth, uv, s.w, d, dist)) {
            return S2_Far{s, shore_at(lens, depth, sheet, uv)};
        }
        return S2_Far{float4(0.0f, 0.0f, 0.0f, 60000.0f), -61.0f};
    }
}

inline __attribute__((always_inline)) bool land_before(S2_Lens lens, texture2d<float> depth, float2 uv, float3 d, float dist) {
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    return far(lens, back_at(depth, int2(int2(uv * float2(float2(z)))), z - 1), along(lens, d)) < dist * 0.85f;
}

inline __attribute__((always_inline)) float2 seen_at(S2_Lens lens, float3 p) {
    return (float2(dot(p, lens.x.xyz), dot(p, lens.y.xyz)) / max(-dot(p, lens.z.xyz), 0.001f) / lens.wide.xy + lens.wide.zw) * 0.5f + 0.5f;
}

inline __attribute__((always_inline)) float3 bed_under(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float3 p, float3 up, float height_var, float2 uv) {
    float2 r = uv;
    float inside = float(0.0f);
    float3 b = p;
    float h = select(min(height_var, -0.5f), -60.0f, height_var > 50000.0f);
    for (int pass = 0, pass_end4 = 3; pass < pass_end4; pass++) {
        b = p + up * h;
        float2 u = seen_at(lens, b);
        float2 e = min(u, 1.0f - u);
        inside = smoothstep(0.002f, 0.05f, min(e.x, e.y));
        if (inside <= 0.0f) {
            return float3(uv, 0.0f);
        }
        r = clamp(rows(lens, u), float2(0.002f), float2(0.998f));
        float a = sheet_at(lens, depth, sheet, sheet_sampler, r).w;
        if (a > (-0.02f)) {
            return float3(uv, 0.0f);
        }
        h = max(a, -9000.0f);
    }
    return float3(r, inside * smoothstep(0.35f, 0.15f, abs(ground_far(lens, depth, r, normalize(b)) / length(b) - 1.0f)));
}

inline __attribute__((always_inline)) S4_Shore shore(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, S4_Place place_var) {
    float4 s = float4(0.0f);
    float h = float(-60.0f);
    float3 below = float3(place_var.uv, 0.0f);
    if (lens.more.x > 0.0f) {
        if (place_var.dist > 80.0f) {
            S2_Far far_var = sheet_far(lens, depth, sheet, sheet_sampler, place_var.uv, -place_var.eye, place_var.dist);
            s = far_var.sheet;
            h = far_var.shore;
            float own = shore_at(lens, depth, sheet, place_var.uv);
            if (((own > 0.0f) && (int2(int(depth.get_width()), int(depth.get_height())).x >= int(lens.size_.x * 0.9f))) && land_before(lens, depth, place_var.uv, -place_var.eye, place_var.dist)) {
                s.w = own;
                h = own;
            }
        } else {
            s = sheet_at(lens, depth, sheet, sheet_sampler, place_var.uv);
            h = shore_at(lens, depth, sheet, place_var.uv);
        }
        if (place_var.dist > 200.0f) {
            below = bed_under(lens, depth, sheet, sheet_sampler, place_var.still, place_var.up, s.w, place_var.uv);
            below.z *= smoothstep(200.0f, 500.0f, place_var.dist);
            if (below.z > 0.0f) {
                float4 there = sheet_at(lens, depth, sheet, sheet_sampler, below.xy);
                if (s.w > 50000.0f) {
                    s = there;
                } else {
                    s = mix(s, there, below.z);
                }
            }
        }
    }
    bool none = s.w > 50000.0f;
    if (none) {
        s = float4(0.0f, 0.0f, 0.0f, -4000.0f);
    }
    return S4_Shore{s, h, below, none};
}

inline __attribute__((always_inline)) float shore_far(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float2 uv, float3 d, float dist) {
)"
R"(    float2 z = float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
    float2 at = uv * z - 0.5f;
    float2 f = floor(at);
    float4 h = float4(60000.0f);
    for (int i = 0, i_end5 = 4; i < i_end5; i++) {
        float2 c = (clamp(f + float2(float(i & 1), float(i >> 1)), float2(0.0f), z - 1.0f) + 0.5f) / z;
        float a = sheet_at(lens, depth, sheet, sheet_sampler, c).w;
        if (tells(lens, depth, c, a, d, dist)) {
            h[i] = a;
        }
    }
    return shore_mix(h, at - f);
}

inline __attribute__((always_inline)) float3 daylight(float3 sun, float3 sky, float mu) {
    return sun * max(mu, 0.0f) * 0.95f + sky;
}

inline __attribute__((always_inline)) float3 sun_under(S2_Lens lens, float3 up) {
    float mu = dot(up, lens.sun.xyz);
    float3 s = (lens.sun.xyz - up * mu) * 0.75f;
    return normalize(s + up * sqrt(max(1.0f - dot(s, s), 0.05f)));
}

inline __attribute__((always_inline)) float3 glow(S2_Lens lens, float3 d, float t, float depth, float3 up, float3 day) {
    float3 light = day * exp((-lens.down.xyz) * depth);
    float3 e = max(lens.lost.xyz - lens.down.xyz * dot(d, up), lens.lost.xyz * 0.12f);
    float3 b = lens.lost.xyz * lens.tint.xyz * exp(1.25f * dot(d, up) / (1.0f + max(dot(d, up), 0.0f)));
    float g = float(0.86f);
    float k = 1.0f + g * g - 2.0f * g * dot(d, sun_under(lens, up));
    float beam = 0.78f * exp((-depth) * 0.018f) * smoothstep(0.02f, 0.3f, dot(up, lens.sun.xyz));
    return light * b * (1.0f + beam * (1.0f - g * g) / (k * sqrt(k)) * 0.24f) * (1.0f - exp((-e) * t)) / e * 0.0796f;
}

inline __attribute__((always_inline)) float3 sky_at(S2_Lens lens, texture2d<float> sky, sampler sky_sampler, float3 r, float3 up, float lod) {
    float z = dot(r, up);
    float3 h = r - up * z;
    float3 s = lens.sun.xyz - up * dot(lens.sun.xyz, up);
    float a = acos(clamp(dot(h, s) / max(length(h) * length(s), 1e-6f), -1.0f, 1.0f)) / 3.1415927f;
    return sky.sample(sky_sampler, float2(a, sqrt(asin(clamp(z, 0.0004f, 1.0f)) / 1.5707963f)), level(lod)).xyz;
}

inline __attribute__((always_inline)) float3 from_below(S2_Lens lens, S4_Light light, texture2d<float> sky, sampler sky_sampler, S4_Place place_var, float3 m, float rough) {
    float3 d = -place_var.eye;
    float3 up = place_var.up;
    float3 day = daylight(light.sun, light.sky, place_var.mu);
    float3 back = reflect(d, m);
    back = back - up * max(dot(back, up) + 0.02f, 0.0f);
    float3 deep = glow(lens, normalize(back), 1000.0f, 0.0f, up, day) * 1.15f;
    float3 side = d - up * dot(d, up);
    side = side / max(length(side), 0.0001f);
    float3 sum = float3(0.0f);
    for (int i = 0, i_end6 = 5; i < i_end6; i++) {
        float3 n = normalize(m + side * (float(i) - 2.0f) * rough * 0.8f);
        float3 r = refract(d, -n, 1.333f);
        float3 l = deep;
        if (dot(r, r) > 0.5f) {
            float ci = max(dot(d, n), 0.0f);
            float ct = dot(r, n);
            float a = (1.333f * ci - ct) / (1.333f * ci + ct);
            float b = (1.333f * ct - ci) / (1.333f * ct + ci);
            float cs = max(dot(r, lens.sun.xyz), 0.0f);
            float3 above = sky_at(lens, sky, sky_sampler, r, up, 1.0f) + light.sun * 0.3183f * (powr(cs, 900.0f) * 60.0f + powr(cs, 60.0f) * 2.6f + powr(cs, 8.0f) * 0.3f);
            l = mix(above * 1.07f, deep, clamp(0.5f * (a * a + b * b), 0.0f, 1.0f));
        }
        sum = sum + l * 0.2f;
    }
    return sum * exp((-lens.lost.xyz) * place_var.dist) + glow(lens, d, place_var.dist, lens.down.w, up, day);
}

inline __attribute__((always_inline)) S4_Foam foam_at(texture2d<float> picture, sampler picture_sampler, float2 p, float2 dx, float2 dy, float2 shift, float2 shift_dx, float2 shift_dy) {
    return S4_Foam{picture.sample(picture_sampler, p / 3.0f + shift, gradient2d(dx / 3.0f + shift_dx, dy / 3.0f + shift_dy)).x, picture.sample(picture_sampler, p.yx / 12.0f + 0.3f, gradient2d(dx.yx / 12.0f, dy.yx / 12.0f)).x, picture.sample(picture_sampler, p / 0.75f, gradient2d(dx / 0.75f, dy / 0.75f)).y};
}

inline __attribute__((always_inline)) float2 covered(S4_Foam f, float much, float pixel) {
    float near = smoothstep(0.02f, 0.004f, pixel);
    float w = mix(f.wide * 0.62f + f.middle * 0.38f, f.wide * 0.5f + f.middle * 0.3f + f.fine * 0.28f, near);
    float c = smoothstep(0.95f - much, 1.25f - much * 0.85f, w + 0.1f) * smoothstep(0.0f, 0.12f, much);
    return float2(mix(c, much * much * 0.8f * (0.45f + f.middle), smoothstep(0.6f, 3.0f, pixel)), mix(0.85f, 0.58f + 0.45f * w * w + 0.2f * f.middle * f.fine + 0.12f * f.wide, smoothstep(0.15f, 0.03f, pixel)));
}

inline __attribute__((always_inline)) float3 bed_light(float3 rgb, float3 light, bool toned) {
    {
        return rgb;
    }
}

inline __attribute__((always_inline)) float4 finished(S4_Seen seen, float3 water, float3 beach_var) {
    float4 run = float4(beach_var * seen.beach.w, seen.beach.w) * seen.fade;
    return mix(float4(water * seen.light.w, seen.light.w), run, seen.share);
}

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

inline __attribute__((always_inline)) float3 kept(Air air, float3 light) {
    return encode(tone(light, air.sky.w > 0.5f));
}

inline __attribute__((always_inline)) float3 through(Air air, float3 light, float metres) {
    float k = exp((-metres) * air.fog.w);
    return light * k + decode(air.fog.xyz) * (1.0f - k);
}

inline __attribute__((always_inline)) float reach_buf0_res(constant float4* waves, float slope, float surf_var) {
    return surf_var * waves[2].x * clamp(4.5f * slope, 0.08f, 0.42f) * smoothstep(0.6f, 0.3f, slope);
}

inline __attribute__((always_inline)) float2 place_buf1(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

inline __attribute__((always_inline)) float2 sheet_uv_buf2(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float caustic_buf3(constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float dw, float foot) {
    float bend = 0.25f * min(dw, 40.0f) * waves[2].x;
    float wide = max(foot, dw * 0.03f);
    float2 lod = float2(log2(max(wide * waves[5].z, 1.0f)), log2(max(wide * waves[6].z, 1.0f)));
    float2 c = q;
    for (int pass = 0, pass_end7 = 3; pass < pass_end7; pass++) {
        c = q + bend * (slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, 2), uint(2), level(lod.x)).xy + slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, 3), uint(3), level(lod.y)).xy);
    }
    float2 east = float2(1.0f, 0.0f);
    float2 north = float2(0.0f, 1.0f);
    for (int band = 2, band_end8 = 4; band < band_end8; band++) {
        float l = select(lod.y, lod.x, band == 2);
        float e = select(9.31f, 58.7f, band == 2) / 170.0f * exp2(l);
        float2 at = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, band), uint(band), level(l)).xy;
        float2 b = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c + float2(e, 0.0f), band), uint(band), level(l)).xy;
        float2 d = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c + float2(0.0f, e), band), uint(band), level(l)).xy;
        east = east - (b - at) * (bend / e);
        north = north - (d - at) * (bend / e);
    }
    return 0.42f + 0.62f * min(1.0f / (max(foot * 2.0f, 0.0f) + abs(east.x * north.y - east.y * north.x) + 0.13f), 4.0f);
}

inline __attribute__((always_inline)) float4 beach_buf4(S2_Lens lens, constant float4* waves, S4_Light light, texture2d<float> sky, sampler sky_sampler, S4_Foam bubbles, float2 slope, float4 film, float pixel, float3 eye, float3 up, float mu) {
    float shines = smoothstep(-0.02f, 0.02f, mu);
    float3 n = normalize(up - waves[0].xyz * slope.x - waves[1].xyz * slope.y);
    float3 ambient = light.sky + light.lamp;
    float nv = clamp(dot(n, eye), 0.004f, 1.0f);
    float mirror = (0.02f + 0.98f * powr(1.0f - nv, 5.0f)) * film.w;
    float3 r = reflect(-eye, n);
    r = normalize(r + up * max(0.0f, 0.01f - dot(r, up)) * 1.4f);
    float3 half_ = normalize(eye + lens.sun.xyz);
    float ch = max(dot(n, half_), 0.001f);
    float c2 = ch * ch;
    float a2 = mix(0.03f, 0.006f, film.w);
    float spread = exp((-(1.0f - c2)) / (c2 * a2)) / (3.14159f * a2 * c2 * c2);
    float glint = min(spread * (0.02f + 0.98f * powr(1.0f - max(dot(eye, half_), 0.0f), 5.0f)) / (4.0f * max(nv, 0.1f) * max(mu, 0.1f)) * max(dot(n, lens.sun.xyz), 0.0f), 6.0f);
    float3 shine = sky_at(lens, sky, sky_sampler, r, up, 1.5f) * mirror + light.sun * glint * shines * film.w;
    float much = min(film.y, 1.0f);
    float c = float(0.0f);
    float thick = float(0.8f);
    if (much > 0.004f) {
        float2 foam = covered(bubbles, much, pixel);
        c = foam.x * 0.94f;
        thick = foam.y;
    }
    float3 white = float3(0.62f, 0.64f, 0.65f) * thick * (light.sun * max(mu * 0.72f + 0.28f, 0.0f) * shines + ambient) / 3.14159f;
    float3 silt = float3(0.2f, 0.2f, 0.16f) * (light.sun * max(mu, 0.0f) + ambient) / 3.14159f;
    float mud = 1.0f - exp((-film.x) * 6.0f);
    float dark = 1.0f - 0.42f * film.z;
    float a = 1.0f - dark * (1.0f - mud) * (1.0f - min(mirror, 1.0f)) * (1.0f - c);
    if (a <= 0.002f) {
        return float4(0.0f);
    }
    return float4(((silt * mud * (1.0f - mirror) + shine) * (1.0f - c) + white * c) / a, a);
}

inline __attribute__((always_inline)) float4 level_at_buf5(constant float4* levels, texture2d<float> bed, float2 q, int l) {
    float2 u = q / (2.0f * exp2(float(2 * l))) + levels[l].xy;
    float2 f = floor(u);
    int2 i = int2(int2(f)) + int2(int2(levels[l].zw)) + 128;
    float2 w = u - f;
    float4 near = mix(cell(bed, i.x, i.y, l), cell(bed, i.x + 1, i.y, l), w.x);
    float4 far_var = mix(cell(bed, i.x, i.y + 1, l), cell(bed, i.x + 1, i.y + 1, l), w.x);
    return mix(near, far_var, w.y);
}

inline __attribute__((always_inline)) float4 both_buf6(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    int l = int(floor(level_));
    float t = smoothstep(0.65f, 1.0f, level_ - float(l));
    float4 h = level_at_buf5(levels, bed, q, l);
    if ((t > 0.0f) && (l < 5)) {
        return mix(h, level_at_buf5(levels, bed, q, l + 1), t);
    }
    return h;
}

inline __attribute__((always_inline)) float2 open_buf7(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise) {
    float4 o = both_buf6(levels, bed, q, level_);
    return float2(o.y, smoothstep(0.35f, 0.8f, o.y) * smoothstep(-0.7f, 0.5f, (-dot(rise, o.zw)) / (length(rise) + 0.004f)));
}

inline __attribute__((always_inline)) float2 beach_open_buf8(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise, float h) {
    float b = max(length(rise), 0.03f);
    float far_var = clamp(h, 0.0f, 2.0f) / b + 6.0f;
    float2 a = (-rise) / b;
    float2 s = float2(-a.y, a.x);
    float2 o = float2(0.0f);
    for (int i = 0, i_end9 = 5; i < i_end9; i++) {
        float k = float(i) - 2.0f;
        o = o + open_buf7(levels, bed, q + (a * (1.0f - 0.09f * k * k) + s * k * 0.45f) * far_var * (1.0f + 0.2f * abs(k)), level_, rise);
    }
    return o * 0.2f;
}

inline __attribute__((always_inline)) float sea_waves_noise_buf9(constant float4* waves, float2 q, int which, float2 wide, float t, uint seed) {
    return noise(int3(int2(int2(waves[21 + which].xy)), 0), float3(waves[13 + which].xy + q / wide, t), seed);
}

inline __attribute__((always_inline)) S5_Swash swash_buf10(constant float4* waves, float2 q, float z, float2 rise, float surf_var, float pixel) {
    float b = length(rise);
    float mean = reach_buf0_res(waves, b, surf_var);
    if ((mean < 0.004f) || (z > mean * 2.2f)) {
        return S5_Swash{float4(0.0f), float2(0.0f)};
)"
R"(    }
    float n = sea_waves_noise_buf9(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf9(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = waves[0].w / 8.98246f + n * 0.55f;
    float near = smoothstep(2.0f, 0.5f, pixel);
    float set = clamp(0.85f + 0.55f * sea_waves_noise_buf9(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.3f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.35f, 1.45f);
    if (near > 0.0f) {
        phase += 0.05f * near * sea_waves_noise_buf9(waves, q, 6, float2(12.0f), phase * 0.3f, 415u);
        set *= 1.0f + near * (0.2f * sea_waves_noise_buf9(waves, q, 6, float2(12.0f), phase * 0.4f, 416u) + 0.13f * sea_waves_noise_buf9(waves, q, 7, float2(6.0f), phase * 0.6f, 417u));
    }
    float u = fract(phase);
    float x = powr(min(u / 0.93f, 1.0f), 0.65f);
    float way_var = 4.0f * x * (1.0f - x);
    float up = smoothstep(0.0f, 0.05f, u) * (1.0f - smoothstep(0.22f, 0.42f, u));
    float top = mean * set * (way_var * 1.06f - 0.06f);
    float s = (top - z) / max(b, 0.02f);
    float wall = max(pixel * 0.7f, 0.03f);
    float share = smoothstep(-wall, wall, s);
    float film = max(top - z, 0.0f) * mix(0.22f, 0.5f, up);
    float foam = share * (mix(0.42f, 1.05f, up) * exp((-max(s, 0.0f)) / mix(0.22f, 1.1f, up)) + mix(0.16f, 0.62f, up) * (1.0f - 0.45f * u) * exp((-max(s, 0.0f)) / 7.0f));
    float edge = mean * (1.28f + 0.18f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), 0.5f, 418u));
    float wet = smoothstep(edge * 1.12f, edge * 0.9f, z);
    return S5_Swash{float4(film, foam, max(wet, share), max(share, wet * mix(0.8f, 0.3f, up) * exp((-2.5f) * max(z - max(top, 0.0f), 0.0f) / mean))), rise / max(b, 0.001f) * (mean / max(b, 0.05f) * way_var)};
}

inline __attribute__((always_inline)) float height_buf11_res(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    return both_buf6(levels, bed, q, level_).x;
}

inline __attribute__((always_inline)) float3 soft_buf12_res(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    float e = exp2(2.0f * floor(level_));
    float a = height_buf11_res(levels, bed, q + float2(-e, -e), level_);
    float b = height_buf11_res(levels, bed, q + float2(e, -e), level_);
    float c = height_buf11_res(levels, bed, q + float2(-e, e), level_);
    float d = height_buf11_res(levels, bed, q + float2(e, e), level_);
    return float3((a + b + c + d) * 0.25f, (b + d - a - c) / (4.0f * e), (c + d - a - b) / (4.0f * e));
}

inline __attribute__((always_inline)) float4 front_buf13(constant float4* waves, float2 q, float soft_var, float wide) {
    float share = smoothstep(8.0f, 3.0f, soft_var) * smoothstep(-0.35f, 0.05f, soft_var) * waves[2].x;
    if (share <= 0.0f) {
        return float4(0.0f);
    }
    float n = sea_waves_noise_buf9(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf9(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = (waves[0].w + 2.0f * sqrt(max(soft_var, 0.0f) / waves[1].w) / waves[2].z) / 8.98246f + n * 0.55f;
    float u = fract(phase);
    float low = max(soft_var, 0.0f);
    float set = clamp(0.8f + 1.15f * sea_waves_noise_buf9(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.6f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.06f, 1.4f);
    float high = min(0.42f * low + 0.1f, 0.8f) * set * share;
    float face = smoothstep(1.0f - wide, 1.0f, u);
    float back = exp((-u) * 4.6f);
    float breaks = smoothstep(2.3f, 1.0f, low) * smoothstep(0.2f, 0.6f, set);
    float e = clamp((u - 1.0f + wide) / wide, 0.0f, 1.0f);
    float grow = float(0.0f);
    if (soft_var > 0.02f) {
        grow = high * (6.0f * e * (1.0f - e) / wide - 4.6f * back) / (sqrt(waves[1].w * soft_var) * waves[2].z * 8.98246f);
    }
    float wash = smoothstep(0.55f, 0.12f, soft_var) * (0.3f + 0.62f * exp((-u) * 2.6f));
    return float4(high * (face + back - 0.22f), share * max(breaks * min(set * 1.25f, 1.2f) * (max(face * face, exp((-u) * 6.5f)) + 0.05f), wash * 1.1f), share * max(breaks, wash * 8.0f), grow);
}

inline __attribute__((always_inline)) float4 surf_buf14(constant float4* waves, float2 q, float soft_var) {
    return front_buf13(waves, q, soft_var, 0.12f);
}

inline __attribute__((always_inline)) float shoal_buf15(constant float4* waves, int band, float d, float open_var) {
    return (1.0f - exp((-max(d, 0.0f)) / waves[3 + band].w)) * select(open_var, mix(0.4f, 1.0f, open_var), band > 2);
}

inline __attribute__((always_inline)) float gust_buf16(constant float4* waves, float2 q, float pixel) {
    float a = smoothstep(400.0f, 130.0f, pixel);
    float b = smoothstep(90.0f, 30.0f, pixel);
    float g = float(0.0f);
    if (a > 0.0f) {
        g += 0.3f * a * sea_waves_noise_buf9(waves, q, 0, float2(1900.0f, 900.0f), waves[0].w * 0.004f, 401u);
    }
    if (b > 0.0f) {
        g += 0.35f * b * sea_waves_noise_buf9(waves, q, 1, float2(430.0f, 270.0f), waves[0].w * 0.012f, 402u);
    }
    return clamp(1.0f + g, 0.5f, 1.5f);
}

inline __attribute__((always_inline)) S5_Slope sloped_buf17(constant float4* waves, texture2d_array<float> moves, sampler moves_sampler, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float d, float pixel, float open_var) {
    float2 s = float2(0.0f);
    float2 v = float2(waves[2].y);
    float foam = float(0.0f);
    float g = gust_buf16(waves, q, pixel);
    for (int band = 0, band_end10 = 5; band < band_end10; band++) {
        float a = shoal_buf15(waves, band, d, open_var) * select(1.0f, g, band > 2);
        float2 u = sheet_uv_buf2(waves, q, band);
        float mean = smoothstep(24.0f, 64.0f, pixel * waves[3 + band].z);
        float4 t = mix(slopes.sample(slopes_sampler, u, uint(band)), float4(0.0f, 0.0f, slopes.sample(slopes_sampler, float2(0.5f), uint(band), level(16.0f)).zw), mean);
        s = s + t.xy * a;
        v = v + max(t.zw - t.xy * t.xy, float2(0.0f)) * a * a;
        if (band < 3) {
            foam += mix(moves.sample(moves_sampler, u, uint(band)).w, moves.sample(moves_sampler, float2(0.5f), uint(band), level(16.0f)).w, mean) * a * a * g;
        }
    }
    return S5_Slope{s * waves[2].x, v * waves[2].x + 2e-5f, foam};
}

inline __attribute__((always_inline)) S4_Seen surface_buf18(S2_Lens lens, constant float4* waves, constant float4* levels, texture2d_array<float> moves, sampler moves_sampler, texture2d_array<float> slopes, sampler slopes_sampler, texture2d<float> bed, texture2d<float> sky, sampler sky_sampler, texture2d<float> bubbles, sampler bubbles_sampler, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, texture2d<float> marks, sampler marks_sampler, S4_Corner corner_var, S4_Place place_var, S4_Light light, bool toned) {
    float3 eye = place_var.eye;
    float3 up = place_var.up;
    float2 uv = place_var.uv;
    float dist = place_var.dist;
    float mu = place_var.mu;
    float pixel = dist * lens.b.w;
    float2 q = place_buf1(waves, place_var.still);
    bool below = lens.lost.w > 0.5f;
    bool has_sheet = lens.more.x > 0.0f;
    S4_Shore coast = shore(lens, depth, sheet, sheet_sampler, place_var);
    float4 ground = coast.sheet;
    float nu = max(dot(up, eye), 0.002f);
    float far_var = float(0.0f);
    if (has_sheet) {
        float high = smoothstep(0.12f, 0.35f, dot(up, eye)) * smoothstep(80.0f, 300.0f, dist);
        if (coast.none) {
            high = 0.0f;
        }
        far_var = max(max(smoothstep(4000.0f, 8000.0f, dist), 1.0f - lens.more.z), high);
    }
    if (lens.rows.y > 0.5f) {
        far_var = 1.0f;
    }
    float deep = float(4000.0f);
    float soft_var = float(4000.0f);
    float2 rise = float2(0.0f);
    float2 open_var = float2(1.0f);
    float level_ = level_of(q, pixel);
    float smooth = min(max(level_, 0.5f) + 1.0f, 5.0f);
    if (far_var < 1.0f) {
        deep = -height_buf11_res(levels, bed, q, level_);
        if ((deep < 20.0f) && (dist < 4000.0f)) {
            float3 b = soft_buf12_res(levels, bed, q, smooth);
            soft_var = -b.x;
            rise = b.yz;
        }
    }
    if (((lens.rows.y <= 0.5f) && (lens.more.z > 0.0f)) && (dist < 20000.0f)) {
        float2 way_var = float2(0.0f);
        if (dist < 4000.0f) {
            way_var = soft_buf12_res(levels, bed, q, smooth).yz;
        }
        open_var = mix(open_buf7(levels, bed, q, level_, way_var), float2(1.0f), smoothstep(10000.0f, 20000.0f, dist));
    }
    if (!has_sheet) {
        ground = float4(0.32f, 0.27f, 0.19f, -deep);
    }
    if (far_var > 0.0f) {
        deep = mix(deep, -ground.w, far_var);
        float2 z = 3.5f / float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
        float around = float(0.0f);
        for (int i = 0, i_end11 = 4; i < i_end11; i++) {
            float2 to = float2(select(-1.0f, 1.0f, i < 2), select(-1.0f, 1.0f, (i & 1) == 0));
            around += shore_far(lens, depth, sheet, sheet_sampler, uv + z * to, -eye, dist);
        }
        soft_var = mix(soft_var, (-0.25f) * around, far_var);
    }
    float4 mark = float4(0.0f, 0.0f, 0.0f, 1.0f);
    if (lens.more.y > 0.0f) {
        mark = marks.sample(marks_sampler, uv, level(0.0f));
    }
    float still = 1.0f - smoothstep(0.0f, 0.35f, mark.x);
    S5_Slope slope = sloped_buf17(waves, moves, moves_sampler, slopes, slopes_sampler, q, max(deep, 60.0f * smoothstep(20.0f, 200.0f, pixel) + 0.02f), pixel, open_var.x);
    float4 surf_var = surf_buf14(waves, q, soft_var) * open_var.y;
    float2 lean_in = clamp(rise * surf_var.w, float2(-0.7f), float2(0.7f)) * smoothstep(3.0f, 0.6f, pixel) * (1.0f - far_var);
    float2 bent = (slope.seen - lean_in) * still;
    float2 rough = slope.rough * still;
    float fall = max(fwidth(deep), fwidth(soft_var));
    float calm = still * mix(1.0f, smoothstep(1.2f, 0.5f, fall * nu / pixel), far_var);
    float face = 0.12f * 8.98f * sqrt(waves[1].w * max(soft_var, 0.02f)) * max(nu, 0.05f) / pixel;
    float foam = (slope.foam + mix(0.1f * surf_var.z, surf_var.y, smoothstep(0.5f, 2.0f, face)) * smoothstep(6.0f, 1.5f, pixel)) * calm;
    float3 m = normalize(up - waves[0].xyz * bent.x - waves[1].xyz * bent.y);
    float behind = ground_far(lens, depth, uv, -eye);
    float3 ground_at = (-eye) * behind;
    float3 wall = cross(dfdx(ground_at), dfdy(ground_at));
    float gentle = smoothstep(0.72f, 0.88f, abs(dot(wall, up)) / max(length(wall), 1e-12f));
    float2 sand_at = place_buf1(waves, ground_at);
    float2 sand_dx = dfdx(sand_at);
    float2 sand_dy = dfdy(sand_at);
    float2 q_dx = dfdx(q);
    float2 q_dy = dfdy(q);
    float2 bent_dx = dfdx(bent) * 0.03f;
    float2 bent_dy = dfdy(bent) * 0.03f;
    float shore_width = fwidth(coast.height);
    float gap = behind - dist;
    float gap_width = fwidth(gap);
    float swell = dot(place_var.at - place_var.still, up);
    float d1 = max(deep, 0.0f);
    float3 down = refract(-eye, m, 0.75f);
    float steep = max(-dot(down, up), 0.25f);
    float4 bed_there = ground;
    if (((dist < 2600.0f) && has_sheet) && (!below)) {
        float2 u = seen_at(lens, place_var.at + down * min(max(d1 + swell, 0.0f) / steep, 60.0f));
        float2 e = min(u, 1.0f - u);
        float2 there = mix(uv, clamp(rows(lens, u), float2(0.002f), float2(0.998f)), smoothstep(0.002f, 0.05f, min(e.x, e.y)));
        bed_there = sheet_at(lens, depth, sheet, sheet_sampler, there);
        if (bed_there.w > swell) {
            bed_there = ground;
        }
    }
    float bed_depth = max(swell - bed_there.w, 0.0f);
    float bed_way = bed_depth / steep;
    float2 bed_at = place_buf1(waves, place_var.at + down * bed_way);
    float2 bed_step = fwidth(bed_at);
    if (below) {
        return S4_Seen{float4(from_below(lens, light, sky, sky_sampler, place_var, m, sqrt((rough.x + rough.y) * 0.5f) + 0.01f), 1.0f), float4(0.0f), 0.0f, 0.0f, m, 0.0f, 0.0f};
    }
    float share = float(0.0f);
    float fade = float(0.0f);
    float4 film = float4(0.0f);
    float wet = place_var.wet;
)"
R"(    if ((((has_sheet && (lens.more.z > 0.0f)) && (!coast.none)) && (corner_var.beach.x > 0.0f)) && (coast.height > (-0.17f))) {
        float2 g = sand_at;
        float wide = behind * lens.b.w;
        float l = level_of(g, wide);
        float2 slant = soft_buf12_res(levels, bed, g, min(max(l, 0.5f) + 1.0f, 5.0f)).yz;
        float h = mix(coast.height, height_buf11_res(levels, bed, g, l), 0.8f);
        S5_Swash swash_var = swash_buf10(waves, g, h, slant, beach_open_buf8(levels, bed, g, l, slant, h).y, wide);
        share = smoothstep(-0.17f, 0.03f, coast.height) * smoothstep(0.0f, 0.3f, corner_var.beach.x);
        float edge = max(length(slant) * wide * 2.0f, 0.004f);
        wet *= 1.0f - share * smoothstep(-edge, edge, coast.height - corner_var.beach.y);
        share *= corner_var.beach.z;
        if (share > 0.0f) {
            S4_Foam picture = foam_at(bubbles, bubbles_sampler, g - swash_var.slip + waves[19].xy * 12.0f, sand_dx, sand_dy, float2(0.0f), float2(0.0f), float2(0.0f));
            film = beach_buf4(lens, waves, light, sky, sky_sampler, picture, slant + bent * 0.12f * min(swash_var.film.x * 12.0f, 1.0f), swash_var.film, wide, eye, up, mu);
        }
        fade = smoothstep(8.5f, 5.0f, place_var.mesh_ * place_var.mesh_ * lens.b.w / max(lens.up.w, 0.3f)) * gentle;
    }
    if (share >= 1.0f) {
        return S4_Seen{float4(0.0f), film, 1.0f, fade, m, 0.0f, dist};
    }
    float cover = float(1.0f);
    if (has_sheet) {
        float w = clamp(shore_width * 0.6f, 0.02f, 30.0f);
        float edge = coast.height;
        if (dist > 30000.0f) {
            float2 z = 1.2f / float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
            for (int i = 0, i_end12 = 4; i < i_end12; i++) {
                float e = shore_at(lens, depth, sheet, uv + z * float2(select(-1.0f, 1.0f, i < 2), select(-1.0f, 1.0f, (i & 1) == 0)));
                if (e > (-60.5f)) {
                    edge = min(edge, e);
                }
            }
            w = clamp(w, 0.02f, 8.0f);
        }
        cover = mix(1.0f, smoothstep(w, -w, edge), smoothstep(500.0f, 2600.0f, dist));
        if (((dist < 500.0f) && (!coast.none)) && (int2(int(depth.get_width()), int(depth.get_height())).x >= int(lens.size_.x * 0.9f))) {
            float g = min(gap_width, pixel / max(dot(up, eye), 0.002f));
            cover *= mix(smoothstep(0.0f, max(g, 0.0001f), gap), 1.0f, smoothstep(300.0f, 500.0f, dist));
        }
        cover *= wet;
        if (cover <= 0.0f) {
            return S4_Seen{float4(0.0f), film, share, fade, m, 0.0f, dist};
        }
    }
    float spread = rough.x + rough.y + 1e-5f;
    float sg = sqrt(spread * 0.5f);
    float3 sun = light.sun;
    float3 ambient = light.sky + light.lamp;
    float shines = smoothstep(-0.02f, 0.02f, mu);
    float mv = dot(m, eye);
    float3 level_eye = eye - up * dot(eye, up);
    level_eye = level_eye / max(length(level_eye), 0.0001f);
    float3 w = normalize(m + level_eye * (spread * 0.5f / (max(mv, 0.0f) + sg * 0.8f + 0.0001f) + max(0.01f - mv, 0.0f) * 1.1f));
    float nv = clamp(dot(w, eye), 0.004f, 1.0f);
    float mirror = 0.02f + 0.98f * powr(1.0f - nv, 5.0f * exp((-2.69f) * sg)) / (1.0f + 22.7f * powr(sg, 1.5f));
    float3 r = reflect(-eye, w);
    r = normalize(r + up * max(0.0f, 0.01f - dot(r, up)) * 1.4f);
    float3 mirrored = sky_at(lens, sky, sky_sampler, r, up, clamp(log2(1.0f + sg * 28.0f), 0.0f, 4.0f));
    float a2 = spread + 3e-5f;
    float3 half_ = normalize(eye + lens.sun.xyz);
    float ch = max(dot(m, half_), 0.001f);
    float c2 = ch * ch;
    float lobe = exp((-(1.0f - c2)) / (c2 * a2)) / (3.14159f * a2 * c2 * c2);
    float ns = dot(m, lens.sun.xyz);
    float part = 0.02f + 0.98f * powr(1.0f - max(dot(eye, half_), 0.0f), 5.0f);
    float3 glitter = sun * min(part * lobe * step(0.0f, ns + sg * 2.0f) / (4.0f * max(nu, sg * 0.75f) * max(mu, sg * 0.75f) + 0.004f) * max(max(ns, 0.0f), sg * 0.35f), 24.0f) * shines;
    float3 day = sun * max(mu, 0.0f) * 0.95f + ambient;
    float3 k = float3(0.34f, 0.055f, 0.022f);
    float3 deep_colour = float3(0.0028f, 0.0125f, 0.0245f) * mix(float3(1.0f), float3(1.5f, 1.6f, 0.95f), smoothstep(120.0f, 8.0f, deep));
    float clear = float(1.0f);
    float crest = clamp((swell + 0.25f) * 1.1f, 0.0f, 1.6f) * waves[2].x;
    float3 thin = float3(0.004f, 0.034f, 0.026f) * crest * (powr(max(dot(-eye, normalize(lens.sun.xyz - up * mu + 0.0001f)), 0.0f), 3.0f) * 1.1f + 0.12f) * (1.0f - 0.6f * nv) * clear;
    float3 body = (deep_colour + float3(0.02f, 0.075f, 0.07f) * clamp(foam, 0.0f, 1.0f) * 0.45f) / 3.14159f * day + thin * (sun + ambient) / 3.14159f;
    float3 water = body;
    float skin = float(1.0f);
    if (((((lens.more.y > 0.0f) && (dist < 6000.0f)) && (ground.w > (-3000.0f))) && (ground.w < 4.0f)) && (mark.w < 0.5f)) {
        float3 to = refract(-eye, normalize(mix(m, up, mix(0.6f, 1.0f, smoothstep(20.0f, 400.0f, dist)))), 0.75f);
        float t = float(0.12f);
        float was = float(0.0f);
        float hit = float(-1.0f);
        float edge = float(1.0f);
        float4 s = float4(0.0f);
        int i = 0;
        while (i < 20) {
            float3 b = place_var.at + to * t;
            float2 u1 = seen_at(lens, b);
            if ((((u1.x < 0.0f) || (u1.y < 0.0f)) || (u1.x > 1.0f)) || (u1.y > 1.0f)) {
                break;
            }
            float2 u2 = rows(lens, u1);
            bool within = (marks.sample(marks_sampler, u2, level(0.0f)).w < 0.5f) && (length(b) > ground_far(lens, depth, u2, normalize(b)));
            if (within) {
                s = sheet_at(lens, depth, sheet, sheet_sampler, u2);
                hit = t;
                edge = min(min(u1.x, 1.0f - u1.x), min(u1.y, 1.0f - u1.y));
            }
            if ((i > 13) || (within && (i < 13))) {
                i = max(i, 13);
                if (within) {
                    t = (was + t) * 0.5f;
                } else {
                    was = t;
                    if (hit > 0.0f) {
                        t = (t + hit) * 0.5f;
                    }
                }
                if (hit < 0.0f) {
                    break;
                }
            } else {
                was = t;
                t *= 1.65f;
                if (t > 70.0f) {
                    break;
                }
            }
            i += 1;
        }
        float back = clamp(ground_far(lens, depth, uv, normalize(place_var.at)) - dist, 0.05f, 70.0f);
        float sure = float(0.0f);
        if (hit > 0.0f) {
            sure = smoothstep(0.0f, 0.08f, edge);
        }
        s = mix(ground, s, sure);
        hit = mix(back, hit, sure);
        float dv = max(swell - max(s.w, -80.0f), 0.0f);
        water = bed_light(s.xyz, day, toned) * 0.8f * exp((-(k + float3(0.0f, 0.006f, 0.016f))) * (dv * 1.1f + hit) - 0.02f * hit) * smoothstep(60.0f, 8.0f, hit) + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * max(dv, hit * 0.5f)));
    } else if ((deep < 90.0f) || (ground.w > (-90.0f))) {
        float3 lit = float3(0.32f, 0.27f, 0.19f) / 3.14159f * day;
        if (ground.w >= (-3000.0f)) {
            lit = bed_light(ground.xyz, day, toned);
        }
        water = lit * exp((-k) * 2.1f * d1) + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * d1));
        float near = smoothstep(2600.0f, 1200.0f, dist) * lens.more.x;
        if (near > 0.0f) {
            float dv = bed_depth;
            if (bed_there.w < (-3000.0f)) {
                near = 0.0f;
            }
            float dm = max(d1 + swell, 0.0f);
            near *= smoothstep(3.0f, 1.6f, dv / (dm + 0.4f)) * max(smoothstep(0.02f, 0.2f, dv / (dm + 0.05f)), smoothstep(0.6f, 0.2f, dm));
            float foot = clamp(max(bed_step.x, bed_step.y) * 0.7f, (dist + bed_way) * lens.b.w * 0.5f / max(nu, 0.08f), 1.0f);
            float net = float(1.0f);
            if ((dv > 0.02f) && (foot < 0.35f)) {
                float gathered = caustic_buf3(waves, slopes, slopes_sampler, bed_at + place_buf1(waves, lens.sun.xyz) * dv * 0.75f, dv, foot);
                net = mix(1.0f, gathered, smoothstep(0.35f, 0.06f, foot) * smoothstep(0.0f, 0.25f, dv) * exp((-dv) * 0.06f) * smoothstep(0.02f, 0.2f, mu));
            }
            skin = mix(1.0f, smoothstep(0.0f, 0.03f + pixel * 0.5f, dv), near);
            foam += smoothstep(0.1f, 0.015f, dv) * surf_var.z * 0.55f * near * (1.0f - smoothstep(0.45f, 0.25f, deep) * smoothstep(0.01f, 0.05f, reach_buf0_res(waves, length(rise), open_var.y)));
            float3 bed_seen = bed_light(bed_there.xyz, day, toned) * net * mix(1.0f, 0.62f, smoothstep(0.0f, 0.05f, dv)) * exp((-k) * dv * 1.1f - (k + 0.02f) * bed_way);
            water = mix(water, bed_seen + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * dv)), near);
        }
    }
    float3 l = water * (1.0f - mirror) + (mirrored * mirror + glitter) * mix(0.35f, 1.0f, skin);
    float much = min(max(foam, 0.0f), mix(0.86f, 1.0f, smoothstep(0.01f, 0.2f, pixel)));
    if (much > 0.004f) {
        float2 c = covered(foam_at(bubbles, bubbles_sampler, q + waves[19].xy * 12.0f, q_dx, q_dy, bent * 0.03f, bent_dx, bent_dy), much, pixel);
        float3 n = normalize(mix(up, m, 1.3f));
        l = mix(l, float3(0.62f, 0.64f, 0.65f) * c.y * (sun * max(dot(n, lens.sun.xyz) * 0.72f + 0.28f, 0.0f) * shines + ambient) / 3.14159f, c.x * 0.94f);
    }
    l = mix(l, float3(0.62f, 0.68f, 0.72f) * day / 3.14159f, mark.x * smoothstep(0.5f, 4.0f, pixel));
    float radius = lens.a.w;
    float sag = float(0.0f);
    if (radius < 500000000.0f) {
        sag = (radius - length(lens.up.xyz * (lens.up.w + radius) + place_var.still)) / max(dot(up, eye), 0.12f) * smoothstep(20000.0f, 100000.0f, dist);
    }
    return S4_Seen{float4(l, cover), film, share, fade, m, clamp(1.0f / spread, 12.0f, 400.0f), max(dist - sag, dist * 0.5f)};
}

vertex Corner vs_main(uint i_in [[vertex_id]]) {
    int i = int(i_in);
    float2 uv = float2(float((i << 1) & 2), float(i & 2));
    return Corner{float4(uv * 2.0f - 1.0f, 0.0f, 1.0f), uv};
}

inline __attribute__((always_inline)) float2 place_buf0(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

inline __attribute__((always_inline)) float2 sheet_uv_buf1(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float caustic_buf2(constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float dw, float foot) {
    float bend = 0.25f * min(dw, 40.0f) * waves[2].x;
    float wide = max(foot, dw * 0.03f);
    float2 lod = float2(log2(max(wide * waves[5].z, 1.0f)), log2(max(wide * waves[6].z, 1.0f)));
    float2 c = q;
    for (int pass = 0, pass_end13 = 3; pass < pass_end13; pass++) {
        c = q + bend * (slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, 2), uint(2), level(lod.x)).xy + slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, 3), uint(3), level(lod.y)).xy);
    }
    float2 east = float2(1.0f, 0.0f);
    float2 north = float2(0.0f, 1.0f);
    for (int band = 2, band_end14 = 4; band < band_end14; band++) {
        float l = select(lod.y, lod.x, band == 2);
        float e = select(9.31f, 58.7f, band == 2) / 170.0f * exp2(l);
        float2 at = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, band), uint(band), level(l)).xy;
        float2 b = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c + float2(e, 0.0f), band), uint(band), level(l)).xy;
        float2 d = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c + float2(0.0f, e), band), uint(band), level(l)).xy;
        east = east - (b - at) * (bend / e);
        north = north - (d - at) * (bend / e);
    }
    return 0.42f + 0.62f * min(1.0f / (max(foot * 2.0f, 0.0f) + abs(east.x * north.y - east.y * north.x) + 0.13f), 4.0f);
}

)"
R"(inline __attribute__((always_inline)) float3 left_buf3(S2_Lens lens, constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, texture2d<float> depth, float2 uv) {
    float3 d = ray(lens, uv);
    float t = min(ground_far(lens, depth, rows(lens, uv), d), 10000.0f);
    float3 p = d * t;
    float3 up = lens.up.xyz;
    float z = max(lens.down.w - dot(p, up), 0.0f);
    float foot = t * lens.b.w;
    float3 s = sun_under(lens, up);
    float3 n = cross(dfdx(p), dfdy(p));
    n = n * (select(1.0f, -1.0f, dot(n, d) > 0.0f) / max(length(n), 1e-9f));
    float net = float(1.0f);
    if (((z > 0.05f) && (z < 60.0f)) && (t < 200.0f)) {
        float gathered = caustic_buf2(waves, slopes, slopes_sampler, place_buf0(waves, p + s * (z / max(dot(s, up), 0.35f))), z, foot);
        net = mix(1.0f, gathered, smoothstep(0.0f, 0.4f, z) * exp((-z) * (0.03f + 0.15f * lens.lost.y)) * smoothstep(0.6f, 0.15f, foot) * smoothstep(0.02f, 0.2f, lens.sun.w) * smoothstep(-0.2f, 0.3f, dot(n, up)) * smoothstep(0.0f, 0.25f, dot(n, s)));
    }
    return exp((-lens.lost.xyz) * t - lens.down.xyz * z) * net;
}

fragment float4 fs_main(Corner corner_var [[stage_in]], constant S2_Lens& lens [[buffer(1)]], constant Air& air [[buffer(3)]], texture2d<float> depth [[texture(5)]]) {
    float3 d = ray(lens, corner_var.uv);
    float t = min(ground_far(lens, depth, rows(lens, corner_var.uv), d), 10000.0f);
    return float4(kept(air, glow(lens, d, t, lens.down.w, lens.up.xyz, daylight(sun_light(air), sky_light(air), lens.sun.w))), 1.0f);
}

inline __attribute__((always_inline)) float3 sky_way(float2 uv) {
    float turn = uv.x * 3.1415927f;
    float high = uv.y * uv.y * 1.5707963f;
    return float3(cos(high) * cos(turn), sin(high), cos(high) * sin(turn));
}

inline __attribute__((always_inline)) float3 sky_star(float mu) {
    return float3(sqrt(max(0.0f, 1.0f - mu * mu)), mu, 0.0f);
}
#else
struct S2_Lens {
    float4x4 clip;
    float4 wide;
    float4 x;
    float4 y;
    float4 z;
    float4 depth;
    float4 up;
    float4 a;
    float4 b;
    float4 sun;
    float4 grid;
    float4 size_;
    float4 down;
    float4 lost;
    float4 more;
    float4 rows;
    float4 tint;
};

struct S4_Corner {
    float4 position [[position]];
    float3 still [[user(locn0)]];
    float3 moved [[user(locn1)]];
    float3 beach [[user(locn2)]];
};

struct S4_Place {
    float3 at;
    float3 still;
    float3 eye;
    float3 up;
    float2 uv;
    float mesh_;
    float wet;
    float dist;
    float mu;
};

struct Air {
    float4 sun;
    float4 sky;
    float4 fog;
    float4 zenith;
    float4 glow;
};

struct S2_Far {
    float4 sheet;
    float shore;
};

struct S4_Shore {
    float4 sheet;
    float height;
    float3 under;
    bool none;
};

struct S5_Slope {
    float2 seen;
    float2 rough;
    float foam;
};

struct S4_Light {
    float3 sun;
    float3 sky;
    float3 lamp;
};

struct S5_Swash {
    float4 film;
    float2 slip;
};

struct S4_Foam {
    float wide;
    float middle;
    float fine;
};

struct S4_Seen {
    float4 light;
    float4 beach;
    float share;
    float fade;
    float3 normal;
    float sharp;
    float air;
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

inline __attribute__((always_inline)) float level_of(float2 q, float step_) {
    float d = max(abs(q.x), abs(q.y));
    return clamp(max(log2(max(d, 1.0f) / 104.0f) * 0.5f + 1.0f, log2(max(step_, 2.0f) / 2.0f) * 0.5f), 0.0f, 5.0f);
}

inline __attribute__((always_inline)) float4 cell(texture2d<float> bed, int x, int y, int l) {
    return bed.read(uint2(int2((x & 127) + l * 128, y & 127)));
}

inline __attribute__((always_inline)) float3 three(uint h) {
    return float3(float(h & 1023u), float((h >> 10) & 1023u), float((h >> 20) & 1023u)) / 1023.0f;
}

inline __attribute__((always_inline)) uint hashed(int3 p, uint seed) {
    uint h = seed * uint(2654435761u);
    h = (h ^ uint(p.x)) * uint(2246822519u);
    h = h ^ (h >> 15);
    h = (h ^ uint(p.y)) * uint(3266489917u);
    h = h ^ (h >> 13);
    h = (h ^ uint(p.z)) * uint(668265263);
    h = h ^ (h >> 16);
    return (h * uint(374761393)) ^ (h >> 11);
}

inline __attribute__((always_inline)) float noise(int3 cell_var, float3 f, uint seed) {
    float3 whole = floor(f);
    int3 from = cell_var + int3(int3(whole));
    float3 w = f - whole;
    float3 u = w * w * w * (w * (w * 6.0f - 15.0f) + 10.0f);
    float v = float(0.0f);
    for (int k = 0, k_end1 = 8; k < k_end1; k++) {
        int3 c = int3(k & 1, (k >> 1) & 1, k >> 2);
        float3 at = float3(float3(c));
        float3 m = mix(1.0f - u, u, at);
        v += m.x * m.y * m.z * dot(three(hashed(from + c, seed)) * 2.0f - 1.0f, w - at);
    }
    return v * 1.5f;
}

inline __attribute__((always_inline)) float3 sea_space_place(float3 p) {
    return p;
}

inline __attribute__((always_inline)) float reach_buf0(constant float4* waves, float slope, float surf_var) {
    return surf_var * waves[2].x * clamp(4.5f * slope, 0.08f, 0.42f) * smoothstep(0.6f, 0.3f, slope);
}

inline __attribute__((always_inline)) float sea_waves_noise_buf1(constant float4* waves, float2 q, int which, float2 wide, float t, uint seed) {
    return noise(int3(int2(int2(waves[21 + which].xy)), 0), float3(waves[13 + which].xy + q / wide, t), seed);
}

inline __attribute__((always_inline)) float4 front_buf2(constant float4* waves, float2 q, float soft_var, float wide) {
    float share = smoothstep(8.0f, 3.0f, soft_var) * smoothstep(-0.35f, 0.05f, soft_var) * waves[2].x;
    if (share <= 0.0f) {
        return float4(0.0f);
    }
    float n = sea_waves_noise_buf1(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf1(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = (waves[0].w + 2.0f * sqrt(max(soft_var, 0.0f) / waves[1].w) / waves[2].z) / 8.98246f + n * 0.55f;
    float u = fract(phase);
    float low = max(soft_var, 0.0f);
    float set = clamp(0.8f + 1.15f * sea_waves_noise_buf1(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.6f * sea_waves_noise_buf1(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.06f, 1.4f);
    float high = min(0.42f * low + 0.1f, 0.8f) * set * share;
    float face = smoothstep(1.0f - wide, 1.0f, u);
    float back = exp((-u) * 4.6f);
    float breaks = smoothstep(2.3f, 1.0f, low) * smoothstep(0.2f, 0.6f, set);
    float e = clamp((u - 1.0f + wide) / wide, 0.0f, 1.0f);
    float grow = float(0.0f);
    if (soft_var > 0.02f) {
        grow = high * (6.0f * e * (1.0f - e) / wide - 4.6f * back) / (sqrt(waves[1].w * soft_var) * waves[2].z * 8.98246f);
    }
    float wash = smoothstep(0.55f, 0.12f, soft_var) * (0.3f + 0.62f * exp((-u) * 2.6f));
    return float4(high * (face + back - 0.22f), share * max(breaks * min(set * 1.25f, 1.2f) * (max(face * face, exp((-u) * 6.5f)) + 0.05f), wash * 1.1f), share * max(breaks, wash * 8.0f), grow);
}

inline __attribute__((always_inline)) float shoal_buf3(constant float4* waves, int band, float d, float open_var) {
    return (1.0f - exp((-max(d, 0.0f)) / waves[3 + band].w)) * select(open_var, mix(0.4f, 1.0f, open_var), band > 2);
}

inline __attribute__((always_inline)) float2 sheet_uv_buf4(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float gust_buf5(constant float4* waves, float2 q, float pixel) {
    float a = smoothstep(400.0f, 130.0f, pixel);
    float b = smoothstep(90.0f, 30.0f, pixel);
    float g = float(0.0f);
    if (a > 0.0f) {
        g += 0.3f * a * sea_waves_noise_buf1(waves, q, 0, float2(1900.0f, 900.0f), waves[0].w * 0.004f, 401u);
    }
    if (b > 0.0f) {
        g += 0.35f * b * sea_waves_noise_buf1(waves, q, 1, float2(430.0f, 270.0f), waves[0].w * 0.012f, 402u);
    }
    return clamp(1.0f + g, 0.5f, 1.5f);
}

inline __attribute__((always_inline)) float3 moved_buf6(constant float4* waves, texture2d_array<float> sheet, sampler sheet_sampler, float2 q, float d, float soft_var, float spacing, float2 open_var, float slope) {
    float3 m = float3(0.0f);
    float g = gust_buf5(waves, q, spacing);
    for (int band = 0, band_end2 = 5; band < band_end2; band++) {
        float lod = log2(max(spacing * waves[3 + band].z, 0.001f)) + 1.5f;
        if (lod <= 7.0f) {
            m = m + sheet.sample(sheet_sampler, sheet_uv_buf4(waves, q, band), uint(band), level(max(lod, 0.0f))).xyz * shoal_buf3(waves, band, d, open_var.x) * select(1.0f, g, band > 2);
        }
    }
    m = m * waves[2].x;
    if ((spacing < 8.0f) && (soft_var < 14.0f)) {
        float wide = max(0.12f, 3.0f * spacing * slope / (sqrt(waves[1].w * max(soft_var, 0.05f)) * waves[2].z * 8.98246f));
        m.z += front_buf2(waves, q, soft_var, min(wide, 0.6f)).x * open_var.y * smoothstep(8.0f, 2.5f, spacing) * smoothstep(0.9f, 0.4f, wide);
    }
    m.z = max(m.z, (-0.6f) * max(d, 0.0f));
    return m;
}

inline __attribute__((always_inline)) float4 level_at_buf7(constant float4* levels, texture2d<float> bed, float2 q, int l) {
    float2 u = q / (2.0f * exp2(float(2 * l))) + levels[l].xy;
    float2 f = floor(u);
    int2 i = int2(int2(f)) + int2(int2(levels[l].zw)) + 128;
    float2 w = u - f;
    float4 near = mix(cell(bed, i.x, i.y, l), cell(bed, i.x + 1, i.y, l), w.x);
    float4 far_var = mix(cell(bed, i.x, i.y + 1, l), cell(bed, i.x + 1, i.y + 1, l), w.x);
    return mix(near, far_var, w.y);
}

inline __attribute__((always_inline)) float4 both_buf8(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    int l = int(floor(level_));
    float t = smoothstep(0.65f, 1.0f, level_ - float(l));
    float4 h = level_at_buf7(levels, bed, q, l);
    if ((t > 0.0f) && (l < 5)) {
        return mix(h, level_at_buf7(levels, bed, q, l + 1), t);
    }
    return h;
}

inline __attribute__((always_inline)) float2 open_buf9(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise) {
    float4 o = both_buf8(levels, bed, q, level_);
    return float2(o.y, smoothstep(0.35f, 0.8f, o.y) * smoothstep(-0.7f, 0.5f, (-dot(rise, o.zw)) / (length(rise) + 0.004f)));
}

inline __attribute__((always_inline)) float2 beach_open_buf10(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise, float h) {
    float b = max(length(rise), 0.03f);
    float far_var = clamp(h, 0.0f, 2.0f) / b + 6.0f;
    float2 a = (-rise) / b;
    float2 s = float2(-a.y, a.x);
    float2 o = float2(0.0f);
    for (int i = 0, i_end3 = 5; i < i_end3; i++) {
        float k = float(i) - 2.0f;
        o = o + open_buf9(levels, bed, q + (a * (1.0f - 0.09f * k * k) + s * k * 0.45f) * far_var * (1.0f + 0.2f * abs(k)), level_, rise);
    }
    return o * 0.2f;
}

inline __attribute__((always_inline)) float height_buf11(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    return both_buf8(levels, bed, q, level_).x;
}

inline __attribute__((always_inline)) float3 soft_buf12(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    float e = exp2(2.0f * floor(level_));
    float a = height_buf11(levels, bed, q + float2(-e, -e), level_);
    float b = height_buf11(levels, bed, q + float2(e, -e), level_);
    float c = height_buf11(levels, bed, q + float2(-e, e), level_);
    float d = height_buf11(levels, bed, q + float2(e, e), level_);
    return float3((a + b + c + d) * 0.25f, (b + d - a - c) / (4.0f * e), (c + d - a - b) / (4.0f * e));
}

inline __attribute__((always_inline)) float2 place_buf13(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

inline __attribute__((always_inline)) S4_Corner corner_buf14(S2_Lens lens, constant float4* waves, constant float4* levels, texture2d_array<float> moves, sampler moves_sampler, texture2d<float> bed, int index, int instance) {
    int r = index / 33;
    int s = (index % 33) + (int(lens.grid.w) + instance) * 32;
)"
R"(    float arc = select(min(exp((lens.grid.y + float(r)) * lens.grid.x), lens.grid.z), 0.0f, r == 0);
    float turn = 6.2831855f * float(s) / lens.size_.z;
    float radius = lens.a.w;
    float t = arc / radius;
    float t2 = t * t;
    float along_var = select(radius * sin(t), arc * (1.0f - t2 * (1.0f - t2 * 0.05f) / 6.0f), t < 0.25f);
    float down = select(radius * (1.0f - cos(t)), arc * t * 0.5f * (1.0f - t2 * (1.0f - t2 / 30.0f) / 12.0f), t < 0.25f);
    float3 side = lens.a.xyz * cos(turn) + lens.b.xyz * sin(turn);
    float3 p = side * along_var - lens.up.xyz * (lens.up.w + down);
    float3 up = normalize(lens.up.xyz * (radius - down) + side * along_var);
    float l = length(p);
    float space = max(arc * lens.grid.x, 0.02f);
    float nearer = float(0.0f);
    float3 m = float3(0.0f);
    float3 beach_var = float3(0.0f, 0.0f, 1.0f);
    if ((l < 20000.0f) && (lens.more.z > 0.0f)) {
        float2 q = place_buf13(waves, p);
        float level_ = level_of(q, space);
        float d = -height_buf11(levels, bed, q, level_);
        float soft_var = float(20.0f);
        float2 rise = float2(0.0f);
        if ((d < 20.0f) && (space < 8.0f)) {
            float3 b = soft_buf12(levels, bed, q, min(level_ + 1.0f, 5.0f));
            soft_var = -b.x;
            rise = b.yz;
        }
        float2 open_var = float2(0.0f);
        if (d < 0.3f) {
            open_var = beach_open_buf10(levels, bed, q, level_, rise, -d);
        } else {
            open_var = open_buf9(levels, bed, q, level_, rise);
        }
        m = moved_buf6(waves, moves, moves_sampler, q, d, soft_var, space, open_var, length(rise)) * smoothstep(20000.0f, 8000.0f, l);
        if (((d < 0.9f) && (space < 8.0f)) && (lens.more.x > 0.0f)) {
            float b = length(rise);
            float reach_var = reach_buf0(waves, b, open_var.y);
            float top = (1.0f - lens.rows.z) * 2.6f * reach_var * smoothstep(16.0f, 9.0f, l * l * lens.b.w / max(lens.up.w, 0.3f));
            float z = -d;
            float lift = smoothstep(0.008f, 0.02f, reach_var);
            float share = smoothstep(0.02f, 0.05f, reach_var);
            beach_var = float3(0.0f, m.z * (1.0f - share), share);
            if (((lift > 0.0f) && (top > 0.01f)) && (z < top)) {
                float on = smoothstep(0.4f, 0.1f, d) * lift;
                beach_var.x = smoothstep(0.7f, 0.4f, d) + smoothstep(0.1f, -0.05f, d);
                m.x *= 1.0f - on;
                m.y *= 1.0f - on;
                float lie = z + (0.08f + space * (0.03f + 0.6f * min(b, 0.3f))) * on;
                float eye = lens.up.w - 0.03f;
                if (z < eye) {
                    lie = min(lie, mix(z, eye, 0.7f));
                }
                m.z = mix(m.z, max(m.z, lie), lift);
                nearer = lift * mix(0.5f * smoothstep(0.9f, 0.5f, d), 1.0f, on) * min(0.3f + 0.02f * l, 0.3f * l);
            }
        }
    }
    float3 moved_var = p + waves[0].xyz * m.x + waves[1].xyz * m.y + up * m.z;
    float4 at = lens.clip * float4(sea_space_place(moved_var * (1.0f - nearer / max(length(moved_var), 0.001f)) / lens.depth.w), 1.0f);
    at.z -= at.w * 8e-7f * smoothstep(800.0f, 3000.0f, l);
    at.z = min(at.z, at.w * 0.9999995f);
    return S4_Corner{at, p, moved_var, beach_var};
}

inline __attribute__((always_inline)) float back_at(texture2d<float> depth, int2 i, int2 last) {
    return 1.0f - depth.read(uint2(clamp(i, int2(0), last))).x;
}

inline __attribute__((always_inline)) float way(float d) {
    return d;
}

inline __attribute__((always_inline)) float far(S2_Lens lens, float back, float along_var) {
    if (back <= 0.0f) {
        return 1e30f;
    }
    return way(lens.depth.x / (back + lens.depth.y) / along_var) * lens.depth.w;
}

inline __attribute__((always_inline)) float along(S2_Lens lens, float3 d) {
    return max(-dot(d, lens.z.xyz), 0.0001f);
}

inline __attribute__((always_inline)) float ground_far(S2_Lens lens, texture2d<float> depth, float2 uv, float3 d) {
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    float2 at = uv * float2(float2(z)) - 0.5f;
    float2 f = floor(at);
    float2 q = at - f;
    int2 i = int2(int2(f));
    float4 h = float4(back_at(depth, i, z - 1), back_at(depth, i + int2(1, 0), z - 1), back_at(depth, i + int2(0, 1), z - 1), back_at(depth, i + int2(1, 1), z - 1));
    float low = min(min(h.x, h.y), min(h.z, h.w));
    float high = max(max(h.x, h.y), max(h.z, h.w));
    float b = mix(mix(h.x, h.y, q.x), mix(h.z, h.w, q.x), q.y);
    if (high > low * 1.15f) {
        b = select(select(h.w, h.z, q.x < 0.5f), select(h.y, h.x, q.x < 0.5f), q.y < 0.5f);
    }
    return far(lens, b, along(lens, d));
}

inline __attribute__((always_inline)) S4_Place under(S2_Lens lens, S4_Corner corner_var, texture2d<float> depth) {
    float3 up = normalize(lens.up.xyz * (lens.up.w + lens.a.w) + corner_var.still);
    float3 eye = -normalize(corner_var.moved);
    float2 uv = corner_var.position.xy / lens.size_.xy;
    float mesh_ = length(corner_var.moved);
    float flat = dot(up, eye);
    float sea = max(lens.up.w - corner_var.beach.y, 0.01f) / max(flat, 0.002f);
    float bank = ground_far(lens, depth, uv, -eye);
    float over = sea - bank;
    float w = clamp(fwidth(over), 0.002f, 1.0f);
    float3 at = corner_var.moved;
    float3 still = corner_var.still;
    float wet = float(1.0f);
    if ((corner_var.beach.x > 0.0f) && (lens.lost.w < 0.5f)) {
        float s = smoothstep(1.0f, 1.9f, corner_var.beach.x);
        float t = min(sea, bank);
        wet = 1.0f - s * smoothstep(-w, w, select(over, 1000.0f, flat < 0.002f));
        if (t > mesh_) {
            at = (-eye) * mix(mesh_, t, s);
            still = mix(corner_var.still, (-eye) * t, s);
        }
    }
    return S4_Place{at, still, eye, up, uv, mesh_, wet, length(at), dot(up, lens.sun.xyz)};
}

inline __attribute__((always_inline)) float3 decode(float3 c) {
    return c * c;
}

inline __attribute__((always_inline)) float3 sun_light(Air air) {
    return decode(air.sun.xyz) * air.sun.w * 3.14159f;
}

inline __attribute__((always_inline)) float3 sky_light(Air air) {
    float3 c = decode(air.sky.xyz);
    return mix(c, float3(dot(c, float3(0.3f, 0.6f, 0.1f))), 0.45f) * 3.14159f;
}

inline __attribute__((always_inline)) float3 ray(S2_Lens lens, float2 uv) {
    float2 s = (uv * 2.0f - 1.0f - lens.wide.zw) * lens.wide.xy;
    return normalize(lens.x.xyz * s.x + lens.y.xyz * s.y - lens.z.xyz);
}

inline __attribute__((always_inline)) float2 rows(S2_Lens lens, float2 uv) {
    return select(uv, float2(uv.x, 1.0f - uv.y), lens.rows.x > 0.5f);
}

inline __attribute__((always_inline)) float depth_height(S2_Lens lens, texture2d<float> depth, int2 at) {
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    int2 i = clamp(at, int2(0), z - 1);
    float3 d = ray(lens, rows(lens, (float2(float2(i)) + 0.5f) / float2(float2(z))));
    float back = 1.0f - depth.read(uint2(i)).x;
    if (back <= 1e-7f) {
        return 60000.0f;
    }
    float t = far(lens, back, along(lens, d));
    float c = dot(d, lens.up.xyz) * t;
    return lens.up.w + c + (t * t - c * c) / (2.0f * lens.a.w);
}

inline __attribute__((always_inline)) float4 sheet_at(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float2 uv) {
    float4 s = sheet.sample(sheet_sampler, uv, level(0.0f));
    {
        return float4(s.xyz, depth_height(lens, depth, int2(int2(uv * float2(float2(int2(int(depth.get_width()), int(depth.get_height()))))))));
    }
}

inline __attribute__((always_inline)) bool tells(S2_Lens lens, texture2d<float> depth, float2 uv, float h, float3 d, float dist) {
    if (h > 50000.0f) {
        return false;
    }
    if ((h < (-90.0f)) || (dist > 200000.0f)) {
        return true;
    }
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    float steep = max(-dot(d, normalize(lens.up.xyz * (lens.up.w + lens.a.w) + d * dist)), 0.002f);
    float t = far(lens, back_at(depth, int2(int2(uv * float2(float2(z)))), z - 1), along(lens, d));
    if ((h > 0.0f) && (t < dist * select(0.85f, 0.985f, h > 4.0f))) {
        return false;
    }
    return t < dist * 1.05f + max(-h, 0.0f) * 1.3f / steep;
}

inline __attribute__((always_inline)) float4 corners(texture2d<float> depth, texture2d<float> sheet, float2 uv) {
    int2 z = int2(int(sheet.get_width()), int(sheet.get_height()));
    {
        z = int2(int(depth.get_width()), int(depth.get_height()));
    }
    float2 at = uv * float2(float2(z)) - 0.5f;
    return float4(floor(at), at - floor(at));
}

inline __attribute__((always_inline)) float corner_height(S2_Lens lens, texture2d<float> depth, int2 i) {
    {
        return depth_height(lens, depth, i);
    }
}

inline __attribute__((always_inline)) float shore_mix(float4 h, float2 q) {
    float4 w = float4((1.0f - q.x) * (1.0f - q.y), q.x * (1.0f - q.y), (1.0f - q.x) * q.y, q.x * q.y) * (1.0f - step(float4(50000.0f), h));
    float n = w.x + w.y + w.z + w.w;
    if (n < 0.001f) {
        return -61.0f;
    }
    return dot(clamp(h, float4(-60.0f), float4(60.0f)), w) / n;
}

inline __attribute__((always_inline)) float shore_at(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, float2 uv) {
    float4 at = corners(depth, sheet, uv);
    int2 i = int2(int2(at.xy));
    float4 h = float4(corner_height(lens, depth, i), corner_height(lens, depth, i + int2(1, 0)), corner_height(lens, depth, i + int2(0, 1)), corner_height(lens, depth, i + int2(1, 1)));
    return shore_mix(h, at.zw);
}

inline __attribute__((always_inline)) S2_Far sheet_far(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float2 uv, float3 d, float dist) {
    {
        float4 s = sheet_at(lens, depth, sheet, sheet_sampler, uv);
        if (tells(lens, depth, uv, s.w, d, dist)) {
            return S2_Far{s, shore_at(lens, depth, sheet, uv)};
        }
        return S2_Far{float4(0.0f, 0.0f, 0.0f, 60000.0f), -61.0f};
    }
}

inline __attribute__((always_inline)) bool land_before(S2_Lens lens, texture2d<float> depth, float2 uv, float3 d, float dist) {
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    return far(lens, back_at(depth, int2(int2(uv * float2(float2(z)))), z - 1), along(lens, d)) < dist * 0.85f;
}

inline __attribute__((always_inline)) float2 seen_at(S2_Lens lens, float3 p) {
    return (float2(dot(p, lens.x.xyz), dot(p, lens.y.xyz)) / max(-dot(p, lens.z.xyz), 0.001f) / lens.wide.xy + lens.wide.zw) * 0.5f + 0.5f;
}

inline __attribute__((always_inline)) float3 bed_under(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float3 p, float3 up, float height_var, float2 uv) {
    float2 r = uv;
    float inside = float(0.0f);
    float3 b = p;
    float h = select(min(height_var, -0.5f), -60.0f, height_var > 50000.0f);
    for (int pass = 0, pass_end4 = 3; pass < pass_end4; pass++) {
        b = p + up * h;
        float2 u = seen_at(lens, b);
        float2 e = min(u, 1.0f - u);
        inside = smoothstep(0.002f, 0.05f, min(e.x, e.y));
        if (inside <= 0.0f) {
            return float3(uv, 0.0f);
        }
        r = clamp(rows(lens, u), float2(0.002f), float2(0.998f));
        float a = sheet_at(lens, depth, sheet, sheet_sampler, r).w;
        if (a > (-0.02f)) {
            return float3(uv, 0.0f);
        }
        h = max(a, -9000.0f);
    }
    return float3(r, inside * smoothstep(0.35f, 0.15f, abs(ground_far(lens, depth, r, normalize(b)) / length(b) - 1.0f)));
}

inline __attribute__((always_inline)) S4_Shore shore(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, S4_Place place_var) {
    float4 s = float4(0.0f);
    float h = float(-60.0f);
    float3 below = float3(place_var.uv, 0.0f);
    if (lens.more.x > 0.0f) {
        if (place_var.dist > 80.0f) {
            S2_Far far_var = sheet_far(lens, depth, sheet, sheet_sampler, place_var.uv, -place_var.eye, place_var.dist);
)"
R"(            s = far_var.sheet;
            h = far_var.shore;
            float own = shore_at(lens, depth, sheet, place_var.uv);
            if (((own > 0.0f) && (int2(int(depth.get_width()), int(depth.get_height())).x >= int(lens.size_.x * 0.9f))) && land_before(lens, depth, place_var.uv, -place_var.eye, place_var.dist)) {
                s.w = own;
                h = own;
            }
        } else {
            s = sheet_at(lens, depth, sheet, sheet_sampler, place_var.uv);
            h = shore_at(lens, depth, sheet, place_var.uv);
        }
        if (place_var.dist > 200.0f) {
            below = bed_under(lens, depth, sheet, sheet_sampler, place_var.still, place_var.up, s.w, place_var.uv);
            below.z *= smoothstep(200.0f, 500.0f, place_var.dist);
            if (below.z > 0.0f) {
                float4 there = sheet_at(lens, depth, sheet, sheet_sampler, below.xy);
                if (s.w > 50000.0f) {
                    s = there;
                } else {
                    s = mix(s, there, below.z);
                }
            }
        }
    }
    bool none = s.w > 50000.0f;
    if (none) {
        s = float4(0.0f, 0.0f, 0.0f, -4000.0f);
    }
    return S4_Shore{s, h, below, none};
}

inline __attribute__((always_inline)) float shore_far(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float2 uv, float3 d, float dist) {
    float2 z = float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
    float2 at = uv * z - 0.5f;
    float2 f = floor(at);
    float4 h = float4(60000.0f);
    for (int i = 0, i_end5 = 4; i < i_end5; i++) {
        float2 c = (clamp(f + float2(float(i & 1), float(i >> 1)), float2(0.0f), z - 1.0f) + 0.5f) / z;
        float a = sheet_at(lens, depth, sheet, sheet_sampler, c).w;
        if (tells(lens, depth, c, a, d, dist)) {
            h[i] = a;
        }
    }
    return shore_mix(h, at - f);
}

inline __attribute__((always_inline)) float3 daylight(float3 sun, float3 sky, float mu) {
    return sun * max(mu, 0.0f) * 0.95f + sky;
}

inline __attribute__((always_inline)) float3 sun_under(S2_Lens lens, float3 up) {
    float mu = dot(up, lens.sun.xyz);
    float3 s = (lens.sun.xyz - up * mu) * 0.75f;
    return normalize(s + up * sqrt(max(1.0f - dot(s, s), 0.05f)));
}

inline __attribute__((always_inline)) float3 glow(S2_Lens lens, float3 d, float t, float depth, float3 up, float3 day) {
    float3 light = day * exp((-lens.down.xyz) * depth);
    float3 e = max(lens.lost.xyz - lens.down.xyz * dot(d, up), lens.lost.xyz * 0.12f);
    float3 b = lens.lost.xyz * lens.tint.xyz * exp(1.25f * dot(d, up) / (1.0f + max(dot(d, up), 0.0f)));
    float g = float(0.86f);
    float k = 1.0f + g * g - 2.0f * g * dot(d, sun_under(lens, up));
    float beam = 0.78f * exp((-depth) * 0.018f) * smoothstep(0.02f, 0.3f, dot(up, lens.sun.xyz));
    return light * b * (1.0f + beam * (1.0f - g * g) / (k * sqrt(k)) * 0.24f) * (1.0f - exp((-e) * t)) / e * 0.0796f;
}

inline __attribute__((always_inline)) float3 sky_at(S2_Lens lens, texture2d<float> sky, sampler sky_sampler, float3 r, float3 up, float lod) {
    float z = dot(r, up);
    float3 h = r - up * z;
    float3 s = lens.sun.xyz - up * dot(lens.sun.xyz, up);
    float a = acos(clamp(dot(h, s) / max(length(h) * length(s), 1e-6f), -1.0f, 1.0f)) / 3.1415927f;
    return sky.sample(sky_sampler, float2(a, sqrt(asin(clamp(z, 0.0004f, 1.0f)) / 1.5707963f)), level(lod)).xyz;
}

inline __attribute__((always_inline)) float3 from_below(S2_Lens lens, S4_Light light, texture2d<float> sky, sampler sky_sampler, S4_Place place_var, float3 m, float rough) {
    float3 d = -place_var.eye;
    float3 up = place_var.up;
    float3 day = daylight(light.sun, light.sky, place_var.mu);
    float3 back = reflect(d, m);
    back = back - up * max(dot(back, up) + 0.02f, 0.0f);
    float3 deep = glow(lens, normalize(back), 1000.0f, 0.0f, up, day) * 1.15f;
    float3 side = d - up * dot(d, up);
    side = side / max(length(side), 0.0001f);
    float3 sum = float3(0.0f);
    for (int i = 0, i_end6 = 5; i < i_end6; i++) {
        float3 n = normalize(m + side * (float(i) - 2.0f) * rough * 0.8f);
        float3 r = refract(d, -n, 1.333f);
        float3 l = deep;
        if (dot(r, r) > 0.5f) {
            float ci = max(dot(d, n), 0.0f);
            float ct = dot(r, n);
            float a = (1.333f * ci - ct) / (1.333f * ci + ct);
            float b = (1.333f * ct - ci) / (1.333f * ct + ci);
            float cs = max(dot(r, lens.sun.xyz), 0.0f);
            float3 above = sky_at(lens, sky, sky_sampler, r, up, 1.0f) + light.sun * 0.3183f * (powr(cs, 900.0f) * 60.0f + powr(cs, 60.0f) * 2.6f + powr(cs, 8.0f) * 0.3f);
            l = mix(above * 1.07f, deep, clamp(0.5f * (a * a + b * b), 0.0f, 1.0f));
        }
        sum = sum + l * 0.2f;
    }
    return sum * exp((-lens.lost.xyz) * place_var.dist) + glow(lens, d, place_var.dist, lens.down.w, up, day);
}

inline __attribute__((always_inline)) S4_Foam foam_at(texture2d<float> picture, sampler picture_sampler, float2 p, float2 dx, float2 dy, float2 shift, float2 shift_dx, float2 shift_dy) {
    return S4_Foam{picture.sample(picture_sampler, p / 3.0f + shift, gradient2d(dx / 3.0f + shift_dx, dy / 3.0f + shift_dy)).x, picture.sample(picture_sampler, p.yx / 12.0f + 0.3f, gradient2d(dx.yx / 12.0f, dy.yx / 12.0f)).x, picture.sample(picture_sampler, p / 0.75f, gradient2d(dx / 0.75f, dy / 0.75f)).y};
}

inline __attribute__((always_inline)) float2 covered(S4_Foam f, float much, float pixel) {
    float near = smoothstep(0.02f, 0.004f, pixel);
    float w = mix(f.wide * 0.62f + f.middle * 0.38f, f.wide * 0.5f + f.middle * 0.3f + f.fine * 0.28f, near);
    float c = smoothstep(0.95f - much, 1.25f - much * 0.85f, w + 0.1f) * smoothstep(0.0f, 0.12f, much);
    return float2(mix(c, much * much * 0.8f * (0.45f + f.middle), smoothstep(0.6f, 3.0f, pixel)), mix(0.85f, 0.58f + 0.45f * w * w + 0.2f * f.middle * f.fine + 0.12f * f.wide, smoothstep(0.15f, 0.03f, pixel)));
}

inline __attribute__((always_inline)) float3 bed_light(float3 rgb, float3 light, bool toned) {
    float3 c = rgb * rgb;
    if (!toned) {
        return c;
    }
    float3 y = min(c, float3(0.98f));
    float3 a = 2.51f - 2.43f * y;
    float3 b = 0.03f - 0.59f * y;
    return (sqrt(b * b + 0.56f * y * a) - b) / (2.0f * a);
}

inline __attribute__((always_inline)) float4 finished(S4_Seen seen, float3 water, float3 beach_var) {
    float4 run = float4(beach_var * seen.beach.w, seen.beach.w) * seen.fade;
    return mix(float4(water * seen.light.w, seen.light.w), run, seen.share);
}

inline __attribute__((always_inline)) float3 encode(float3 c) {
    return sqrt(c);
}

inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    if (map) {
        return clamp(c * (2.51f * c + 0.03f) / (c * (2.43f * c + 0.59f) + 0.14f), float3(0.0f), float3(1.0f));
    }
    return clamp(c, float3(0.0f), float3(1.0f));
}

inline __attribute__((always_inline)) float3 kept(Air air, float3 light) {
    return encode(tone(light, air.sky.w > 0.5f));
}

inline __attribute__((always_inline)) float3 through(Air air, float3 light, float metres) {
    float k = exp((-metres) * air.fog.w);
    return light * k + decode(air.fog.xyz) * (1.0f - k);
}

inline __attribute__((always_inline)) float reach_buf0_res(constant float4* waves, float slope, float surf_var) {
    return surf_var * waves[2].x * clamp(4.5f * slope, 0.08f, 0.42f) * smoothstep(0.6f, 0.3f, slope);
}

inline __attribute__((always_inline)) float2 place_buf1(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

inline __attribute__((always_inline)) float2 sheet_uv_buf2(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float caustic_buf3(constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float dw, float foot) {
    float bend = 0.25f * min(dw, 40.0f) * waves[2].x;
    float wide = max(foot, dw * 0.03f);
    float2 lod = float2(log2(max(wide * waves[5].z, 1.0f)), log2(max(wide * waves[6].z, 1.0f)));
    float2 c = q;
    for (int pass = 0, pass_end7 = 3; pass < pass_end7; pass++) {
        c = q + bend * (slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, 2), uint(2), level(lod.x)).xy + slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, 3), uint(3), level(lod.y)).xy);
    }
    float2 east = float2(1.0f, 0.0f);
    float2 north = float2(0.0f, 1.0f);
    for (int band = 2, band_end8 = 4; band < band_end8; band++) {
        float l = select(lod.y, lod.x, band == 2);
        float e = select(9.31f, 58.7f, band == 2) / 170.0f * exp2(l);
        float2 at = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, band), uint(band), level(l)).xy;
        float2 b = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c + float2(e, 0.0f), band), uint(band), level(l)).xy;
        float2 d = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c + float2(0.0f, e), band), uint(band), level(l)).xy;
        east = east - (b - at) * (bend / e);
        north = north - (d - at) * (bend / e);
    }
    return 0.42f + 0.62f * min(1.0f / (max(foot * 2.0f, 0.0f) + abs(east.x * north.y - east.y * north.x) + 0.13f), 4.0f);
}

inline __attribute__((always_inline)) float4 beach_buf4(S2_Lens lens, constant float4* waves, S4_Light light, texture2d<float> sky, sampler sky_sampler, S4_Foam bubbles, float2 slope, float4 film, float pixel, float3 eye, float3 up, float mu) {
    float shines = smoothstep(-0.02f, 0.02f, mu);
    float3 n = normalize(up - waves[0].xyz * slope.x - waves[1].xyz * slope.y);
    float3 ambient = light.sky + light.lamp;
    float nv = clamp(dot(n, eye), 0.004f, 1.0f);
    float mirror = (0.02f + 0.98f * powr(1.0f - nv, 5.0f)) * film.w;
    float3 r = reflect(-eye, n);
    r = normalize(r + up * max(0.0f, 0.01f - dot(r, up)) * 1.4f);
    float3 half_ = normalize(eye + lens.sun.xyz);
    float ch = max(dot(n, half_), 0.001f);
    float c2 = ch * ch;
    float a2 = mix(0.03f, 0.006f, film.w);
    float spread = exp((-(1.0f - c2)) / (c2 * a2)) / (3.14159f * a2 * c2 * c2);
    float glint = min(spread * (0.02f + 0.98f * powr(1.0f - max(dot(eye, half_), 0.0f), 5.0f)) / (4.0f * max(nv, 0.1f) * max(mu, 0.1f)) * max(dot(n, lens.sun.xyz), 0.0f), 6.0f);
    float3 shine = sky_at(lens, sky, sky_sampler, r, up, 1.5f) * mirror + light.sun * glint * shines * film.w;
    float much = min(film.y, 1.0f);
    float c = float(0.0f);
    float thick = float(0.8f);
    if (much > 0.004f) {
        float2 foam = covered(bubbles, much, pixel);
        c = foam.x * 0.94f;
        thick = foam.y;
    }
    float3 white = float3(0.62f, 0.64f, 0.65f) * thick * (light.sun * max(mu * 0.72f + 0.28f, 0.0f) * shines + ambient) / 3.14159f;
    float3 silt = float3(0.2f, 0.2f, 0.16f) * (light.sun * max(mu, 0.0f) + ambient) / 3.14159f;
    float mud = 1.0f - exp((-film.x) * 6.0f);
    float dark = 1.0f - 0.42f * film.z;
    float a = 1.0f - dark * (1.0f - mud) * (1.0f - min(mirror, 1.0f)) * (1.0f - c);
    if (a <= 0.002f) {
        return float4(0.0f);
    }
    return float4(((silt * mud * (1.0f - mirror) + shine) * (1.0f - c) + white * c) / a, a);
}

inline __attribute__((always_inline)) float4 level_at_buf5(constant float4* levels, texture2d<float> bed, float2 q, int l) {
    float2 u = q / (2.0f * exp2(float(2 * l))) + levels[l].xy;
    float2 f = floor(u);
    int2 i = int2(int2(f)) + int2(int2(levels[l].zw)) + 128;
    float2 w = u - f;
    float4 near = mix(cell(bed, i.x, i.y, l), cell(bed, i.x + 1, i.y, l), w.x);
    float4 far_var = mix(cell(bed, i.x, i.y + 1, l), cell(bed, i.x + 1, i.y + 1, l), w.x);
    return mix(near, far_var, w.y);
}

inline __attribute__((always_inline)) float4 both_buf6(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    int l = int(floor(level_));
)"
R"(    float t = smoothstep(0.65f, 1.0f, level_ - float(l));
    float4 h = level_at_buf5(levels, bed, q, l);
    if ((t > 0.0f) && (l < 5)) {
        return mix(h, level_at_buf5(levels, bed, q, l + 1), t);
    }
    return h;
}

inline __attribute__((always_inline)) float2 open_buf7(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise) {
    float4 o = both_buf6(levels, bed, q, level_);
    return float2(o.y, smoothstep(0.35f, 0.8f, o.y) * smoothstep(-0.7f, 0.5f, (-dot(rise, o.zw)) / (length(rise) + 0.004f)));
}

inline __attribute__((always_inline)) float2 beach_open_buf8(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise, float h) {
    float b = max(length(rise), 0.03f);
    float far_var = clamp(h, 0.0f, 2.0f) / b + 6.0f;
    float2 a = (-rise) / b;
    float2 s = float2(-a.y, a.x);
    float2 o = float2(0.0f);
    for (int i = 0, i_end9 = 5; i < i_end9; i++) {
        float k = float(i) - 2.0f;
        o = o + open_buf7(levels, bed, q + (a * (1.0f - 0.09f * k * k) + s * k * 0.45f) * far_var * (1.0f + 0.2f * abs(k)), level_, rise);
    }
    return o * 0.2f;
}

inline __attribute__((always_inline)) float sea_waves_noise_buf9(constant float4* waves, float2 q, int which, float2 wide, float t, uint seed) {
    return noise(int3(int2(int2(waves[21 + which].xy)), 0), float3(waves[13 + which].xy + q / wide, t), seed);
}

inline __attribute__((always_inline)) S5_Swash swash_buf10(constant float4* waves, float2 q, float z, float2 rise, float surf_var, float pixel) {
    float b = length(rise);
    float mean = reach_buf0_res(waves, b, surf_var);
    if ((mean < 0.004f) || (z > mean * 2.2f)) {
        return S5_Swash{float4(0.0f), float2(0.0f)};
    }
    float n = sea_waves_noise_buf9(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf9(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = waves[0].w / 8.98246f + n * 0.55f;
    float near = smoothstep(2.0f, 0.5f, pixel);
    float set = clamp(0.85f + 0.55f * sea_waves_noise_buf9(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.3f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.35f, 1.45f);
    if (near > 0.0f) {
        phase += 0.05f * near * sea_waves_noise_buf9(waves, q, 6, float2(12.0f), phase * 0.3f, 415u);
        set *= 1.0f + near * (0.2f * sea_waves_noise_buf9(waves, q, 6, float2(12.0f), phase * 0.4f, 416u) + 0.13f * sea_waves_noise_buf9(waves, q, 7, float2(6.0f), phase * 0.6f, 417u));
    }
    float u = fract(phase);
    float x = powr(min(u / 0.93f, 1.0f), 0.65f);
    float way_var = 4.0f * x * (1.0f - x);
    float up = smoothstep(0.0f, 0.05f, u) * (1.0f - smoothstep(0.22f, 0.42f, u));
    float top = mean * set * (way_var * 1.06f - 0.06f);
    float s = (top - z) / max(b, 0.02f);
    float wall = max(pixel * 0.7f, 0.03f);
    float share = smoothstep(-wall, wall, s);
    float film = max(top - z, 0.0f) * mix(0.22f, 0.5f, up);
    float foam = share * (mix(0.42f, 1.05f, up) * exp((-max(s, 0.0f)) / mix(0.22f, 1.1f, up)) + mix(0.16f, 0.62f, up) * (1.0f - 0.45f * u) * exp((-max(s, 0.0f)) / 7.0f));
    float edge = mean * (1.28f + 0.18f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), 0.5f, 418u));
    float wet = smoothstep(edge * 1.12f, edge * 0.9f, z);
    return S5_Swash{float4(film, foam, max(wet, share), max(share, wet * mix(0.8f, 0.3f, up) * exp((-2.5f) * max(z - max(top, 0.0f), 0.0f) / mean))), rise / max(b, 0.001f) * (mean / max(b, 0.05f) * way_var)};
}

inline __attribute__((always_inline)) float height_buf11_res(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    return both_buf6(levels, bed, q, level_).x;
}

inline __attribute__((always_inline)) float3 soft_buf12_res(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    float e = exp2(2.0f * floor(level_));
    float a = height_buf11_res(levels, bed, q + float2(-e, -e), level_);
    float b = height_buf11_res(levels, bed, q + float2(e, -e), level_);
    float c = height_buf11_res(levels, bed, q + float2(-e, e), level_);
    float d = height_buf11_res(levels, bed, q + float2(e, e), level_);
    return float3((a + b + c + d) * 0.25f, (b + d - a - c) / (4.0f * e), (c + d - a - b) / (4.0f * e));
}

inline __attribute__((always_inline)) float4 front_buf13(constant float4* waves, float2 q, float soft_var, float wide) {
    float share = smoothstep(8.0f, 3.0f, soft_var) * smoothstep(-0.35f, 0.05f, soft_var) * waves[2].x;
    if (share <= 0.0f) {
        return float4(0.0f);
    }
    float n = sea_waves_noise_buf9(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf9(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = (waves[0].w + 2.0f * sqrt(max(soft_var, 0.0f) / waves[1].w) / waves[2].z) / 8.98246f + n * 0.55f;
    float u = fract(phase);
    float low = max(soft_var, 0.0f);
    float set = clamp(0.8f + 1.15f * sea_waves_noise_buf9(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.6f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.06f, 1.4f);
    float high = min(0.42f * low + 0.1f, 0.8f) * set * share;
    float face = smoothstep(1.0f - wide, 1.0f, u);
    float back = exp((-u) * 4.6f);
    float breaks = smoothstep(2.3f, 1.0f, low) * smoothstep(0.2f, 0.6f, set);
    float e = clamp((u - 1.0f + wide) / wide, 0.0f, 1.0f);
    float grow = float(0.0f);
    if (soft_var > 0.02f) {
        grow = high * (6.0f * e * (1.0f - e) / wide - 4.6f * back) / (sqrt(waves[1].w * soft_var) * waves[2].z * 8.98246f);
    }
    float wash = smoothstep(0.55f, 0.12f, soft_var) * (0.3f + 0.62f * exp((-u) * 2.6f));
    return float4(high * (face + back - 0.22f), share * max(breaks * min(set * 1.25f, 1.2f) * (max(face * face, exp((-u) * 6.5f)) + 0.05f), wash * 1.1f), share * max(breaks, wash * 8.0f), grow);
}

inline __attribute__((always_inline)) float4 surf_buf14(constant float4* waves, float2 q, float soft_var) {
    return front_buf13(waves, q, soft_var, 0.12f);
}

inline __attribute__((always_inline)) float shoal_buf15(constant float4* waves, int band, float d, float open_var) {
    return (1.0f - exp((-max(d, 0.0f)) / waves[3 + band].w)) * select(open_var, mix(0.4f, 1.0f, open_var), band > 2);
}

inline __attribute__((always_inline)) float gust_buf16(constant float4* waves, float2 q, float pixel) {
    float a = smoothstep(400.0f, 130.0f, pixel);
    float b = smoothstep(90.0f, 30.0f, pixel);
    float g = float(0.0f);
    if (a > 0.0f) {
        g += 0.3f * a * sea_waves_noise_buf9(waves, q, 0, float2(1900.0f, 900.0f), waves[0].w * 0.004f, 401u);
    }
    if (b > 0.0f) {
        g += 0.35f * b * sea_waves_noise_buf9(waves, q, 1, float2(430.0f, 270.0f), waves[0].w * 0.012f, 402u);
    }
    return clamp(1.0f + g, 0.5f, 1.5f);
}

inline __attribute__((always_inline)) S5_Slope sloped_buf17(constant float4* waves, texture2d_array<float> moves, sampler moves_sampler, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float d, float pixel, float open_var) {
    float2 s = float2(0.0f);
    float2 v = float2(waves[2].y);
    float foam = float(0.0f);
    float g = gust_buf16(waves, q, pixel);
    for (int band = 0, band_end10 = 5; band < band_end10; band++) {
        float a = shoal_buf15(waves, band, d, open_var) * select(1.0f, g, band > 2);
        float2 u = sheet_uv_buf2(waves, q, band);
        float mean = smoothstep(24.0f, 64.0f, pixel * waves[3 + band].z);
        float4 t = mix(slopes.sample(slopes_sampler, u, uint(band)), float4(0.0f, 0.0f, slopes.sample(slopes_sampler, float2(0.5f), uint(band), level(16.0f)).zw), mean);
        s = s + t.xy * a;
        v = v + max(t.zw - t.xy * t.xy, float2(0.0f)) * a * a;
        if (band < 3) {
            foam += mix(moves.sample(moves_sampler, u, uint(band)).w, moves.sample(moves_sampler, float2(0.5f), uint(band), level(16.0f)).w, mean) * a * a * g;
        }
    }
    return S5_Slope{s * waves[2].x, v * waves[2].x + 2e-5f, foam};
}

inline __attribute__((always_inline)) S4_Seen surface_buf18(S2_Lens lens, constant float4* waves, constant float4* levels, texture2d_array<float> moves, sampler moves_sampler, texture2d_array<float> slopes, sampler slopes_sampler, texture2d<float> bed, texture2d<float> sky, sampler sky_sampler, texture2d<float> bubbles, sampler bubbles_sampler, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, texture2d<float> marks, sampler marks_sampler, S4_Corner corner_var, S4_Place place_var, S4_Light light, bool toned) {
    float3 eye = place_var.eye;
    float3 up = place_var.up;
    float2 uv = place_var.uv;
    float dist = place_var.dist;
    float mu = place_var.mu;
    float pixel = dist * lens.b.w;
    float2 q = place_buf1(waves, place_var.still);
    bool below = lens.lost.w > 0.5f;
    bool has_sheet = lens.more.x > 0.0f;
    S4_Shore coast = shore(lens, depth, sheet, sheet_sampler, place_var);
    float4 ground = coast.sheet;
    float nu = max(dot(up, eye), 0.002f);
    float far_var = float(0.0f);
    if (has_sheet) {
        float high = smoothstep(0.12f, 0.35f, dot(up, eye)) * smoothstep(80.0f, 300.0f, dist);
        if (coast.none) {
            high = 0.0f;
        }
        far_var = max(max(smoothstep(4000.0f, 8000.0f, dist), 1.0f - lens.more.z), high);
    }
    if (lens.rows.y > 0.5f) {
        far_var = 1.0f;
    }
    float deep = float(4000.0f);
    float soft_var = float(4000.0f);
    float2 rise = float2(0.0f);
    float2 open_var = float2(1.0f);
    float level_ = level_of(q, pixel);
    float smooth = min(max(level_, 0.5f) + 1.0f, 5.0f);
    if (far_var < 1.0f) {
        deep = -height_buf11_res(levels, bed, q, level_);
        if ((deep < 20.0f) && (dist < 4000.0f)) {
            float3 b = soft_buf12_res(levels, bed, q, smooth);
            soft_var = -b.x;
            rise = b.yz;
        }
    }
    if (((lens.rows.y <= 0.5f) && (lens.more.z > 0.0f)) && (dist < 20000.0f)) {
        float2 way_var = float2(0.0f);
        if (dist < 4000.0f) {
            way_var = soft_buf12_res(levels, bed, q, smooth).yz;
        }
        open_var = mix(open_buf7(levels, bed, q, level_, way_var), float2(1.0f), smoothstep(10000.0f, 20000.0f, dist));
    }
    if (!has_sheet) {
        ground = float4(0.32f, 0.27f, 0.19f, -deep);
    }
    if (far_var > 0.0f) {
        deep = mix(deep, -ground.w, far_var);
        float2 z = 3.5f / float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
        float around = float(0.0f);
        for (int i = 0, i_end11 = 4; i < i_end11; i++) {
            float2 to = float2(select(-1.0f, 1.0f, i < 2), select(-1.0f, 1.0f, (i & 1) == 0));
            around += shore_far(lens, depth, sheet, sheet_sampler, uv + z * to, -eye, dist);
        }
        soft_var = mix(soft_var, (-0.25f) * around, far_var);
    }
    float4 mark = float4(0.0f, 0.0f, 0.0f, 1.0f);
    if (lens.more.y > 0.0f) {
        mark = marks.sample(marks_sampler, uv, level(0.0f));
    }
    float still = 1.0f - smoothstep(0.0f, 0.35f, mark.x);
    S5_Slope slope = sloped_buf17(waves, moves, moves_sampler, slopes, slopes_sampler, q, max(deep, 60.0f * smoothstep(20.0f, 200.0f, pixel) + 0.02f), pixel, open_var.x);
    float4 surf_var = surf_buf14(waves, q, soft_var) * open_var.y;
    float2 lean_in = clamp(rise * surf_var.w, float2(-0.7f), float2(0.7f)) * smoothstep(3.0f, 0.6f, pixel) * (1.0f - far_var);
    float2 bent = (slope.seen - lean_in) * still;
    float2 rough = slope.rough * still;
    float fall = max(fwidth(deep), fwidth(soft_var));
    float calm = still * mix(1.0f, smoothstep(1.2f, 0.5f, fall * nu / pixel), far_var);
    float face = 0.12f * 8.98f * sqrt(waves[1].w * max(soft_var, 0.02f)) * max(nu, 0.05f) / pixel;
    float foam = (slope.foam + mix(0.1f * surf_var.z, surf_var.y, smoothstep(0.5f, 2.0f, face)) * smoothstep(6.0f, 1.5f, pixel)) * calm;
    float3 m = normalize(up - waves[0].xyz * bent.x - waves[1].xyz * bent.y);
    float behind = ground_far(lens, depth, uv, -eye);
    float3 ground_at = (-eye) * behind;
)"
R"(    float3 wall = cross(dfdx(ground_at), dfdy(ground_at));
    float gentle = smoothstep(0.72f, 0.88f, abs(dot(wall, up)) / max(length(wall), 1e-12f));
    float2 sand_at = place_buf1(waves, ground_at);
    float2 sand_dx = dfdx(sand_at);
    float2 sand_dy = dfdy(sand_at);
    float2 q_dx = dfdx(q);
    float2 q_dy = dfdy(q);
    float2 bent_dx = dfdx(bent) * 0.03f;
    float2 bent_dy = dfdy(bent) * 0.03f;
    float shore_width = fwidth(coast.height);
    float gap = behind - dist;
    float gap_width = fwidth(gap);
    float swell = dot(place_var.at - place_var.still, up);
    float d1 = max(deep, 0.0f);
    float3 down = refract(-eye, m, 0.75f);
    float steep = max(-dot(down, up), 0.25f);
    float4 bed_there = ground;
    if (((dist < 2600.0f) && has_sheet) && (!below)) {
        float2 u = seen_at(lens, place_var.at + down * min(max(d1 + swell, 0.0f) / steep, 60.0f));
        float2 e = min(u, 1.0f - u);
        float2 there = mix(uv, clamp(rows(lens, u), float2(0.002f), float2(0.998f)), smoothstep(0.002f, 0.05f, min(e.x, e.y)));
        bed_there = sheet_at(lens, depth, sheet, sheet_sampler, there);
        if (bed_there.w > swell) {
            bed_there = ground;
        }
    }
    float bed_depth = max(swell - bed_there.w, 0.0f);
    float bed_way = bed_depth / steep;
    float2 bed_at = place_buf1(waves, place_var.at + down * bed_way);
    float2 bed_step = fwidth(bed_at);
    if (below) {
        return S4_Seen{float4(from_below(lens, light, sky, sky_sampler, place_var, m, sqrt((rough.x + rough.y) * 0.5f) + 0.01f), 1.0f), float4(0.0f), 0.0f, 0.0f, m, 0.0f, 0.0f};
    }
    float share = float(0.0f);
    float fade = float(0.0f);
    float4 film = float4(0.0f);
    float wet = place_var.wet;
    if ((((has_sheet && (lens.more.z > 0.0f)) && (!coast.none)) && (corner_var.beach.x > 0.0f)) && (coast.height > (-0.17f))) {
        float2 g = sand_at;
        float wide = behind * lens.b.w;
        float l = level_of(g, wide);
        float2 slant = soft_buf12_res(levels, bed, g, min(max(l, 0.5f) + 1.0f, 5.0f)).yz;
        float h = mix(coast.height, height_buf11_res(levels, bed, g, l), 0.8f);
        S5_Swash swash_var = swash_buf10(waves, g, h, slant, beach_open_buf8(levels, bed, g, l, slant, h).y, wide);
        share = smoothstep(-0.17f, 0.03f, coast.height) * smoothstep(0.0f, 0.3f, corner_var.beach.x);
        float edge = max(length(slant) * wide * 2.0f, 0.004f);
        wet *= 1.0f - share * smoothstep(-edge, edge, coast.height - corner_var.beach.y);
        share *= corner_var.beach.z;
        if (share > 0.0f) {
            S4_Foam picture = foam_at(bubbles, bubbles_sampler, g - swash_var.slip + waves[19].xy * 12.0f, sand_dx, sand_dy, float2(0.0f), float2(0.0f), float2(0.0f));
            film = beach_buf4(lens, waves, light, sky, sky_sampler, picture, slant + bent * 0.12f * min(swash_var.film.x * 12.0f, 1.0f), swash_var.film, wide, eye, up, mu);
        }
        fade = smoothstep(8.5f, 5.0f, place_var.mesh_ * place_var.mesh_ * lens.b.w / max(lens.up.w, 0.3f)) * gentle;
    }
    if (share >= 1.0f) {
        return S4_Seen{float4(0.0f), film, 1.0f, fade, m, 0.0f, dist};
    }
    float cover = float(1.0f);
    if (has_sheet) {
        float w = clamp(shore_width * 0.6f, 0.02f, 30.0f);
        float edge = coast.height;
        if (dist > 30000.0f) {
            float2 z = 1.2f / float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
            for (int i = 0, i_end12 = 4; i < i_end12; i++) {
                float e = shore_at(lens, depth, sheet, uv + z * float2(select(-1.0f, 1.0f, i < 2), select(-1.0f, 1.0f, (i & 1) == 0)));
                if (e > (-60.5f)) {
                    edge = min(edge, e);
                }
            }
            w = clamp(w, 0.02f, 8.0f);
        }
        cover = mix(1.0f, smoothstep(w, -w, edge), smoothstep(500.0f, 2600.0f, dist));
        if (((dist < 500.0f) && (!coast.none)) && (int2(int(depth.get_width()), int(depth.get_height())).x >= int(lens.size_.x * 0.9f))) {
            float g = min(gap_width, pixel / max(dot(up, eye), 0.002f));
            cover *= mix(smoothstep(0.0f, max(g, 0.0001f), gap), 1.0f, smoothstep(300.0f, 500.0f, dist));
        }
        cover *= wet;
        if (cover <= 0.0f) {
            return S4_Seen{float4(0.0f), film, share, fade, m, 0.0f, dist};
        }
    }
    float spread = rough.x + rough.y + 1e-5f;
    float sg = sqrt(spread * 0.5f);
    float3 sun = light.sun;
    float3 ambient = light.sky + light.lamp;
    float shines = smoothstep(-0.02f, 0.02f, mu);
    float mv = dot(m, eye);
    float3 level_eye = eye - up * dot(eye, up);
    level_eye = level_eye / max(length(level_eye), 0.0001f);
    float3 w = normalize(m + level_eye * (spread * 0.5f / (max(mv, 0.0f) + sg * 0.8f + 0.0001f) + max(0.01f - mv, 0.0f) * 1.1f));
    float nv = clamp(dot(w, eye), 0.004f, 1.0f);
    float mirror = 0.02f + 0.98f * powr(1.0f - nv, 5.0f * exp((-2.69f) * sg)) / (1.0f + 22.7f * powr(sg, 1.5f));
    float3 r = reflect(-eye, w);
    r = normalize(r + up * max(0.0f, 0.01f - dot(r, up)) * 1.4f);
    float3 mirrored = sky_at(lens, sky, sky_sampler, r, up, clamp(log2(1.0f + sg * 28.0f), 0.0f, 4.0f));
    float a2 = spread + 3e-5f;
    float3 half_ = normalize(eye + lens.sun.xyz);
    float ch = max(dot(m, half_), 0.001f);
    float c2 = ch * ch;
    float lobe = exp((-(1.0f - c2)) / (c2 * a2)) / (3.14159f * a2 * c2 * c2);
    float ns = dot(m, lens.sun.xyz);
    float part = 0.02f + 0.98f * powr(1.0f - max(dot(eye, half_), 0.0f), 5.0f);
    float3 glitter = sun * min(part * lobe * step(0.0f, ns + sg * 2.0f) / (4.0f * max(nu, sg * 0.75f) * max(mu, sg * 0.75f) + 0.004f) * max(max(ns, 0.0f), sg * 0.35f), 24.0f) * shines;
    float3 day = sun * max(mu, 0.0f) * 0.95f + ambient;
    float3 k = float3(0.34f, 0.055f, 0.022f);
    float3 deep_colour = float3(0.0028f, 0.0125f, 0.0245f) * mix(float3(1.0f), float3(1.5f, 1.6f, 0.95f), smoothstep(120.0f, 8.0f, deep));
    float clear = float(1.0f);
    float crest = clamp((swell + 0.25f) * 1.1f, 0.0f, 1.6f) * waves[2].x;
    float3 thin = float3(0.004f, 0.034f, 0.026f) * crest * (powr(max(dot(-eye, normalize(lens.sun.xyz - up * mu + 0.0001f)), 0.0f), 3.0f) * 1.1f + 0.12f) * (1.0f - 0.6f * nv) * clear;
    float3 body = (deep_colour + float3(0.02f, 0.075f, 0.07f) * clamp(foam, 0.0f, 1.0f) * 0.45f) / 3.14159f * day + thin * (sun + ambient) / 3.14159f;
    float3 water = body;
    float skin = float(1.0f);
    if (((((lens.more.y > 0.0f) && (dist < 6000.0f)) && (ground.w > (-3000.0f))) && (ground.w < 4.0f)) && (mark.w < 0.5f)) {
        float3 to = refract(-eye, normalize(mix(m, up, mix(0.6f, 1.0f, smoothstep(20.0f, 400.0f, dist)))), 0.75f);
        float t = float(0.12f);
        float was = float(0.0f);
        float hit = float(-1.0f);
        float edge = float(1.0f);
        float4 s = float4(0.0f);
        int i = 0;
        while (i < 20) {
            float3 b = place_var.at + to * t;
            float2 u1 = seen_at(lens, b);
            if ((((u1.x < 0.0f) || (u1.y < 0.0f)) || (u1.x > 1.0f)) || (u1.y > 1.0f)) {
                break;
            }
            float2 u2 = rows(lens, u1);
            bool within = (marks.sample(marks_sampler, u2, level(0.0f)).w < 0.5f) && (length(b) > ground_far(lens, depth, u2, normalize(b)));
            if (within) {
                s = sheet_at(lens, depth, sheet, sheet_sampler, u2);
                hit = t;
                edge = min(min(u1.x, 1.0f - u1.x), min(u1.y, 1.0f - u1.y));
            }
            if ((i > 13) || (within && (i < 13))) {
                i = max(i, 13);
                if (within) {
                    t = (was + t) * 0.5f;
                } else {
                    was = t;
                    if (hit > 0.0f) {
                        t = (t + hit) * 0.5f;
                    }
                }
                if (hit < 0.0f) {
                    break;
                }
            } else {
                was = t;
                t *= 1.65f;
                if (t > 70.0f) {
                    break;
                }
            }
            i += 1;
        }
        float back = clamp(ground_far(lens, depth, uv, normalize(place_var.at)) - dist, 0.05f, 70.0f);
        float sure = float(0.0f);
        if (hit > 0.0f) {
            sure = smoothstep(0.0f, 0.08f, edge);
        }
        s = mix(ground, s, sure);
        hit = mix(back, hit, sure);
        float dv = max(swell - max(s.w, -80.0f), 0.0f);
        water = bed_light(s.xyz, day, toned) * 0.8f * exp((-(k + float3(0.0f, 0.006f, 0.016f))) * (dv * 1.1f + hit) - 0.02f * hit) * smoothstep(60.0f, 8.0f, hit) + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * max(dv, hit * 0.5f)));
    } else if ((deep < 90.0f) || (ground.w > (-90.0f))) {
        float3 lit = float3(0.32f, 0.27f, 0.19f) / 3.14159f * day;
        if (ground.w >= (-3000.0f)) {
            lit = bed_light(ground.xyz, day, toned);
        }
        water = lit * exp((-k) * 2.1f * d1) + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * d1));
        float near = smoothstep(2600.0f, 1200.0f, dist) * lens.more.x;
        if (near > 0.0f) {
            float dv = bed_depth;
            if (bed_there.w < (-3000.0f)) {
                near = 0.0f;
            }
            float dm = max(d1 + swell, 0.0f);
            near *= smoothstep(3.0f, 1.6f, dv / (dm + 0.4f)) * max(smoothstep(0.02f, 0.2f, dv / (dm + 0.05f)), smoothstep(0.6f, 0.2f, dm));
            float foot = clamp(max(bed_step.x, bed_step.y) * 0.7f, (dist + bed_way) * lens.b.w * 0.5f / max(nu, 0.08f), 1.0f);
            float net = float(1.0f);
            if ((dv > 0.02f) && (foot < 0.35f)) {
                float gathered = caustic_buf3(waves, slopes, slopes_sampler, bed_at + place_buf1(waves, lens.sun.xyz) * dv * 0.75f, dv, foot);
                net = mix(1.0f, gathered, smoothstep(0.35f, 0.06f, foot) * smoothstep(0.0f, 0.25f, dv) * exp((-dv) * 0.06f) * smoothstep(0.02f, 0.2f, mu));
            }
            skin = mix(1.0f, smoothstep(0.0f, 0.03f + pixel * 0.5f, dv), near);
            foam += smoothstep(0.1f, 0.015f, dv) * surf_var.z * 0.55f * near * (1.0f - smoothstep(0.45f, 0.25f, deep) * smoothstep(0.01f, 0.05f, reach_buf0_res(waves, length(rise), open_var.y)));
            float3 bed_seen = bed_light(bed_there.xyz, day, toned) * net * mix(1.0f, 0.62f, smoothstep(0.0f, 0.05f, dv)) * exp((-k) * dv * 1.1f - (k + 0.02f) * bed_way);
            water = mix(water, bed_seen + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * dv)), near);
        }
    }
    float3 l = water * (1.0f - mirror) + (mirrored * mirror + glitter) * mix(0.35f, 1.0f, skin);
    float much = min(max(foam, 0.0f), mix(0.86f, 1.0f, smoothstep(0.01f, 0.2f, pixel)));
    if (much > 0.004f) {
        float2 c = covered(foam_at(bubbles, bubbles_sampler, q + waves[19].xy * 12.0f, q_dx, q_dy, bent * 0.03f, bent_dx, bent_dy), much, pixel);
        float3 n = normalize(mix(up, m, 1.3f));
        l = mix(l, float3(0.62f, 0.64f, 0.65f) * c.y * (sun * max(dot(n, lens.sun.xyz) * 0.72f + 0.28f, 0.0f) * shines + ambient) / 3.14159f, c.x * 0.94f);
    }
    l = mix(l, float3(0.62f, 0.68f, 0.72f) * day / 3.14159f, mark.x * smoothstep(0.5f, 4.0f, pixel));
    float radius = lens.a.w;
    float sag = float(0.0f);
    if (radius < 500000000.0f) {
        sag = (radius - length(lens.up.xyz * (lens.up.w + radius) + place_var.still)) / max(dot(up, eye), 0.12f) * smoothstep(20000.0f, 100000.0f, dist);
    }
    return S4_Seen{float4(l, cover), film, share, fade, m, clamp(1.0f / spread, 12.0f, 400.0f), max(dist - sag, dist * 0.5f)};
}

vertex Corner vs_main(uint i_in [[vertex_id]]) {
    int i = int(i_in);
    float2 uv = float2(float((i << 1) & 2), float(i & 2));
    return Corner{float4(uv * 2.0f - 1.0f, 0.0f, 1.0f), uv};
}

inline __attribute__((always_inline)) float2 place_buf0(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

)"
R"(inline __attribute__((always_inline)) float2 sheet_uv_buf1(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float caustic_buf2(constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float dw, float foot) {
    float bend = 0.25f * min(dw, 40.0f) * waves[2].x;
    float wide = max(foot, dw * 0.03f);
    float2 lod = float2(log2(max(wide * waves[5].z, 1.0f)), log2(max(wide * waves[6].z, 1.0f)));
    float2 c = q;
    for (int pass = 0, pass_end13 = 3; pass < pass_end13; pass++) {
        c = q + bend * (slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, 2), uint(2), level(lod.x)).xy + slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, 3), uint(3), level(lod.y)).xy);
    }
    float2 east = float2(1.0f, 0.0f);
    float2 north = float2(0.0f, 1.0f);
    for (int band = 2, band_end14 = 4; band < band_end14; band++) {
        float l = select(lod.y, lod.x, band == 2);
        float e = select(9.31f, 58.7f, band == 2) / 170.0f * exp2(l);
        float2 at = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, band), uint(band), level(l)).xy;
        float2 b = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c + float2(e, 0.0f), band), uint(band), level(l)).xy;
        float2 d = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c + float2(0.0f, e), band), uint(band), level(l)).xy;
        east = east - (b - at) * (bend / e);
        north = north - (d - at) * (bend / e);
    }
    return 0.42f + 0.62f * min(1.0f / (max(foot * 2.0f, 0.0f) + abs(east.x * north.y - east.y * north.x) + 0.13f), 4.0f);
}

inline __attribute__((always_inline)) float3 left_buf3(S2_Lens lens, constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, texture2d<float> depth, float2 uv) {
    float3 d = ray(lens, uv);
    float t = min(ground_far(lens, depth, rows(lens, uv), d), 10000.0f);
    float3 p = d * t;
    float3 up = lens.up.xyz;
    float z = max(lens.down.w - dot(p, up), 0.0f);
    float foot = t * lens.b.w;
    float3 s = sun_under(lens, up);
    float3 n = cross(dfdx(p), dfdy(p));
    n = n * (select(1.0f, -1.0f, dot(n, d) > 0.0f) / max(length(n), 1e-9f));
    float net = float(1.0f);
    if (((z > 0.05f) && (z < 60.0f)) && (t < 200.0f)) {
        float gathered = caustic_buf2(waves, slopes, slopes_sampler, place_buf0(waves, p + s * (z / max(dot(s, up), 0.35f))), z, foot);
        net = mix(1.0f, gathered, smoothstep(0.0f, 0.4f, z) * exp((-z) * (0.03f + 0.15f * lens.lost.y)) * smoothstep(0.6f, 0.15f, foot) * smoothstep(0.02f, 0.2f, lens.sun.w) * smoothstep(-0.2f, 0.3f, dot(n, up)) * smoothstep(0.0f, 0.25f, dot(n, s)));
    }
    return exp((-lens.lost.xyz) * t - lens.down.xyz * z) * net;
}

fragment float4 fs_main(Corner corner_var [[stage_in]], constant S2_Lens& lens [[buffer(1)]], constant Air& air [[buffer(3)]], texture2d<float> depth [[texture(5)]]) {
    float3 d = ray(lens, corner_var.uv);
    float t = min(ground_far(lens, depth, rows(lens, corner_var.uv), d), 10000.0f);
    return float4(kept(air, glow(lens, d, t, lens.down.w, lens.up.xyz, daylight(sun_light(air), sky_light(air), lens.sun.w))), 1.0f);
}

inline __attribute__((always_inline)) float3 sky_way(float2 uv) {
    float turn = uv.x * 3.1415927f;
    float high = uv.y * uv.y * 1.5707963f;
    return float3(cos(high) * cos(turn), sin(high), cos(high) * sin(turn));
}

inline __attribute__((always_inline)) float3 sky_star(float mu) {
    return float3(sqrt(max(0.0f, 1.0f - mu * mu)), mu, 0.0f);
}
#endif
)");

} // namespace haze

namespace sky {

inline constexpr const char* kVertex = R"(
struct S2_Lens {
    mat4x4 clip;
    vec4 wide;
    vec4 x;
    vec4 y;
    vec4 z;
    vec4 depth;
    vec4 up;
    vec4 a;
    vec4 b;
    vec4 sun;
    vec4 grid;
    vec4 size;
    vec4 down;
    vec4 lost;
    vec4 more;
    vec4 rows;
    vec4 tint;
};
struct S4_Place {
    vec3 at;
    vec3 still;
    vec3 eye;
    vec3 up;
    vec2 uv;
    float mesh;
    float wet;
    float dist;
    float mu;
};
struct S2_Far {
    vec4 sheet;
    float shore;
};
struct S4_Shore {
    vec4 sheet;
    float height;
    vec3 under;
    bool none;
};
struct Target {
    vec4 position;
};

float back_at(highp sampler2D depth, ivec2 i_1, ivec2 last) {
    vec4 _e7 = texelFetch(depth, min(max(i_1, ivec2(0)), last), 0);
    return (1.0 - _e7.x);
}

float far(S2_Lens lens_1, float back, float along_var) {
    if ((back <= 0.0)) {
        return 1e30;
    }
    float d_6_ = ((lens_1.depth.x / (back + lens_1.depth.y)) / along_var);
    return (d_6_ * lens_1.depth.w);
}

float along(S2_Lens lens_2, vec3 d_2) {
    return max(-(dot(d_2, lens_2.z.xyz)), 0.0001);
}

float ground_far(S2_Lens lens_3, highp sampler2D depth_1, vec2 uv, vec3 d_3) {
    float b = 0.0;
    ivec2 z_2 = ivec2(uvec2(textureSize(depth_1, 0).xy));
    vec2 at_3 = ((uv * vec2(vec2(z_2))) - vec2(0.5));
    vec2 f_2 = floor(at_3);
    vec2 q_29 = (at_3 - f_2);
    ivec2 i_10 = ivec2(ivec2(f_2));
    float _e19 = back_at(depth_1, i_10, (z_2 - ivec2(1)));
    float _e27 = back_at(depth_1, (i_10 + ivec2(1, 0)), (z_2 - ivec2(1)));
    float _e35 = back_at(depth_1, (i_10 + ivec2(0, 1)), (z_2 - ivec2(1)));
    float _e43 = back_at(depth_1, (i_10 + ivec2(1, 1)), (z_2 - ivec2(1)));
    vec4 h_9 = vec4(_e19, _e27, _e35, _e43);
    float low = min(min(h_9.x, h_9.y), min(h_9.z, h_9.w));
    float high_1 = max(max(h_9.x, h_9.y), max(h_9.z, h_9.w));
    b = mix(mix(h_9.x, h_9.y, q_29.x), mix(h_9.z, h_9.w, q_29.x), q_29.y);
    if ((high_1 > (low * 1.15))) {
        b = ((q_29.y < 0.5) ? ((q_29.x < 0.5) ? h_9.x : h_9.y) : ((q_29.x < 0.5) ? h_9.z : h_9.w));
    }
    float _e89 = b;
    float _e90 = along(lens_3, d_3);
    float _e91 = far(lens_3, _e89, _e90);
    return _e91;
}

bool tells(S2_Lens lens_5, highp sampler2D depth_3, vec2 uv_1, float h_2, vec3 d_4, float dist) {
    if ((h_2 > 50000.0)) {
        return false;
    }
    if (((h_2 < -90.0) || (dist > 200000.0))) {
        return true;
    }
    ivec2 z_3 = ivec2(uvec2(textureSize(depth_3, 0).xy));
    float steep = max(-(dot(d_4, normalize(((lens_5.up.xyz * (lens_5.up.w + lens_5.a.w)) + (d_4 * dist))))), 0.002);
    float _e40 = back_at(depth_3, ivec2(ivec2((uv_1 * vec2(vec2(z_3))))), (z_3 - ivec2(1)));
    float _e41 = along(lens_5, d_4);
    float _e42 = far(lens_5, _e40, _e41);
    if (((h_2 > 0.0) && (_e42 < (dist * ((h_2 > 4.0) ? 0.985 : 0.85))))) {
        return false;
    }
    return (_e42 < ((dist * 1.05) + ((max(-(h_2), 0.0) * 1.3) / steep)));
}

float shore_mix(vec4 h_3, vec2 q_12) {
    vec4 w_3 = (vec4(((1.0 - q_12.x) * (1.0 - q_12.y)), (q_12.x * (1.0 - q_12.y)), ((1.0 - q_12.x) * q_12.y), (q_12.x * q_12.y)) * (vec4(1.0) - step(vec4(50000.0), h_3)));
    float n_2 = (((w_3.x + w_3.y) + w_3.z) + w_3.w);
    if ((n_2 < 0.001)) {
        return -61.0;
    }
    return (dot(clamp(h_3, vec4(-60.0), vec4(60.0)), w_3) / n_2);
}

S2_Far sheet_far(S2_Lens lens_6, highp sampler2D depth_4, highp sampler2D sheet_1, vec2 uv_2, vec3 d_5, float dist_1) {
    vec4 s = vec4(0.0);
    vec4 h_4 = vec4(60000.0);
    float n = 0.0;
    int i_2 = 0;
    ivec2 z_4 = ivec2(uvec2(textureSize(sheet_1, 0).xy));
    vec2 at_4 = ((uv_2 * vec2(vec2(z_4))) - vec2(0.5));
    vec2 f_3 = floor(at_4);
    vec2 q_30 = (at_4 - f_3);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e87 = i_2;
            i_2 = (_e87 + 1);
        }
        loop_init_1 = false;
        int _e29 = i_2;
        if ((_e29 < 4)) {
        } else {
            break;
        }
        {
            int _e33 = i_2;
            int _e36 = i_2;
            ivec2 c_7 = min(max((ivec2(ivec2(f_3)) + ivec2((_e33 & 1), (_e36 >> 1u))), ivec2(0)), (z_4 - ivec2(1)));
            vec4 t_4 = texelFetch(sheet_1, c_7, 0);
            bool _e58 = tells(lens_6, depth_4, ((vec2(vec2(c_7)) + vec2(0.5)) / vec2(vec2(z_4))), t_4.w, d_5, dist_1);
            if (_e58) {
                int _e63 = i_2;
                int _e73 = i_2;
                float w_4 = ((((_e63 & 1) == 1) ? q_30.x : (1.0 - q_30.x)) * ((_e73 > 1) ? q_30.y : (1.0 - q_30.y)));
                vec4 _e78 = s;
                s = (_e78 + (t_4 * w_4));
                float _e81 = n;
                n = (_e81 + w_4);
                int _e83 = i_2;
                h_4[_e83] = t_4.w;
            }
        }
    }
    float _e89 = n;
    if ((_e89 < 0.001)) {
        vec4 _e97 = h_4;
        float _e98 = shore_mix(_e97, q_30);
        return S2_Far(vec4(0.0, 0.0, 0.0, 60000.0), _e98);
    }
    vec4 _e100 = s;
    float _e101 = n;
    vec4 _e104 = h_4;
    float _e105 = shore_mix(_e104, q_30);
    return S2_Far((_e100 / vec4(_e101)), _e105);
}

vec4 corners(highp sampler2D sheet_2, vec2 uv_3) {
    ivec2 z = ivec2(0);
    z = ivec2(uvec2(textureSize(sheet_2, 0).xy));
    ivec2 _e7 = z;
    vec2 at_5 = ((uv_3 * vec2(vec2(_e7))) - vec2(0.5));
    return vec4(floor(at_5), (at_5 - floor(at_5)));
}

float corner_height(S2_Lens lens_7, highp sampler2D sheet_3, ivec2 i_3) {
    vec4 _e14 = texelFetch(sheet_3, min(max(i_3, ivec2(0)), (ivec2(uvec2(textureSize(sheet_3, 0).xy)) - ivec2(1))), 0);
    return _e14.w;
}

float shore_at(S2_Lens lens_8, highp sampler2D sheet_4, vec2 uv_4) {
    vec4 _e4 = corners(sheet_4, uv_4);
    ivec2 i_11 = ivec2(ivec2(_e4.xy));
    float _e8 = corner_height(lens_8, sheet_4, i_11);
    float _e13 = corner_height(lens_8, sheet_4, (i_11 + ivec2(1, 0)));
    float _e18 = corner_height(lens_8, sheet_4, (i_11 + ivec2(0, 1)));
    float _e23 = corner_height(lens_8, sheet_4, (i_11 + ivec2(1, 1)));
    vec4 h_10 = vec4(_e8, _e13, _e18, _e23);
    float _e26 = shore_mix(h_10, _e4.zw);
    return _e26;
}

bool land_before(S2_Lens lens_9, highp sampler2D depth_8, vec2 uv_5, vec3 d_6, float dist_2) {
    ivec2 z_5 = ivec2(uvec2(textureSize(depth_8, 0).xy));
    float _e15 = back_at(depth_8, ivec2(ivec2((uv_5 * vec2(vec2(z_5))))), (z_5 - ivec2(1)));
    float _e16 = along(lens_9, d_6);
    float _e17 = far(lens_9, _e15, _e16);
    return (_e17 < (dist_2 * 0.85));
}

vec4 sheet_at(S2_Lens lens_10, highp sampler2D sheet_5, vec2 uv_6) {
    vec4 s_4 = textureLod(sheet_5, vec2(uv_6), 0.0);
    return s_4;
}

vec2 seen_at(S2_Lens lens_11, vec3 p_2) {
    return (((((vec2(dot(p_2, lens_11.x.xyz), dot(p_2, lens_11.y.xyz)) / vec2(max(-(dot(p_2, lens_11.z.xyz)), 0.001))) / lens_11.wide.xy) + lens_11.wide.zw) * 0.5) + vec2(0.5));
}

vec2 rows(S2_Lens lens_12, vec2 uv_7) {
    return ((lens_12.rows.x > 0.5) ? vec2(uv_7.x, (1.0 - uv_7.y)) : uv_7);
}

vec3 bed_under(S2_Lens lens_13, highp sampler2D depth_10, highp sampler2D sheet_6, vec3 p_3, vec3 up, float height_var, vec2 uv_8) {
    vec2 r = vec2(0.0);
    float inside = 0.0;
    vec3 b_1 = vec3(0.0);
    float h_5 = 0.0;
    int pass = 0;
    r = uv_8;
    b_1 = p_3;
    h_5 = ((height_var > 50000.0) ? -60.0 : min(height_var, -0.5));
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e60 = pass;
            pass = (_e60 + 1);
        }
        loop_init_2 = false;
        int _e22 = pass;
        if ((_e22 < 3)) {
        } else {
            break;
        }
        {
            float _e24 = h_5;
            b_1 = (p_3 + (up * _e24));
            vec3 _e27 = b_1;
            vec2 _e28 = seen_at(lens_13, _e27);
            vec2 e = min(_e28, (vec2(1.0) - _e28));
            inside = smoothstep(0.002, 0.05, min(e.x, e.y));
            float _e39 = inside;
            if ((_e39 <= 0.0)) {
                return vec3(uv_8, 0.0);
            }
            vec2 _e44 = rows(lens_13, _e28);
            r = clamp(_e44, vec2(0.002), vec2(0.998));
            vec2 _e50 = r;
            vec4 _e51 = sheet_at(lens_13, sheet_6, _e50);
            float a = _e51.w;
            if ((a > -0.02)) {
                return vec3(uv_8, 0.0);
            }
            h_5 = max(a, -9000.0);
        }
    }
    vec2 _e62 = r;
    float _e63 = inside;
    vec2 _e64 = r;
    vec3 _e65 = b_1;
    float _e67 = ground_far(lens_13, depth_10, _e64, normalize(_e65));
    vec3 _e68 = b_1;
    return vec3(_e62, (_e63 * smoothstep(0.35, 0.15, abs(((_e67 / length(_e68)) - 1.0)))));
}

S4_Shore shore(S2_Lens lens_14, highp sampler2D depth_11, highp sampler2D sheet_7, S4_Place place_var) {
    vec4 s_1 = vec4(0.0);
    float h_6 = -60.0;
    vec3 below = vec3(0.0);
    bool local = false;
    bool local_1 = false;
    below = vec3(place_var.uv, 0.0);
    if ((lens_14.more.x > 0.0)) {
        if ((place_var.dist > 80.0)) {
            S2_Far _e25 = sheet_far(lens_14, depth_11, sheet_7, place_var.uv, -(place_var.eye), place_var.dist);
            s_1 = _e25.sheet;
            h_6 = _e25.shore;
            float _e29 = shore_at(lens_14, sheet_7, place_var.uv);
            if ((_e29 > 0.0)) {
                local = (ivec2(uvec2(textureSize(depth_11, 0).xy)).x >= int((lens_14.size.x * 0.9)));
            } else {
                local = false;
            }
            bool _e44 = local;
            if (_e44) {
                bool _e51 = land_before(lens_14, depth_11, place_var.uv, -(place_var.eye), place_var.dist);
                local_1 = _e51;
            } else {
                local_1 = false;
            }
            bool _e53 = local_1;
            if (_e53) {
                s_1.w = _e29;
                h_6 = _e29;
            }
        } else {
            vec4 _e56 = sheet_at(lens_14, sheet_7, place_var.uv);
            s_1 = _e56;
            float _e58 = shore_at(lens_14, sheet_7, place_var.uv);
            h_6 = _e58;
        }
        if ((place_var.dist > 200.0)) {
            float _e65 = s_1.w;
            vec3 _e67 = bed_under(lens_14, depth_11, sheet_7, place_var.still, place_var.up, _e65, place_var.uv);
            below = _e67;
            float _e69 = below.z;
            below.z = (_e69 * smoothstep(200.0, 500.0, place_var.dist));
            float _e76 = below.z;
            if ((_e76 > 0.0)) {
                vec3 _e79 = below;
                vec4 _e81 = sheet_at(lens_14, sheet_7, _e79.xy);
                float _e83 = s_1.w;
                if ((_e83 > 50000.0)) {
                    s_1 = _e81;
                } else {
                    vec4 _e86 = s_1;
                    float _e88 = below.z;
                    s_1 = mix(_e86, _e81, _e88);
                }
            }
        }
    }
    float _e91 = s_1.w;
    bool none = (_e91 > 50000.0);
    if (none) {
        s_1 = vec4(0.0, 0.0, 0.0, -4000.0);
    }
    vec4 _e99 = s_1;
    float _e100 = h_6;
    vec3 _e101 = below;
    return S4_Shore(_e99, _e100, _e101, none);
}

void main() {
    uint i_in_1 = uint(gl_VertexID);
    int i_12 = int(i_in_1);
    Target _tmp_return = Target(vec4(((float(((i_12 << 1u) & 2)) * 2.0) - 1.0), ((float((i_12 & 2)) * 2.0) - 1.0), 0.0, 1.0));
    gl_Position = _tmp_return.position;
    return;
}
)";

inline constexpr const char* kFragment = R"(
#if NEMI_HDR
struct S2_Lens {
    mat4x4 clip;
    vec4 wide;
    vec4 x;
    vec4 y;
    vec4 z;
    vec4 depth;
    vec4 up;
    vec4 a;
    vec4 b;
    vec4 sun;
    vec4 grid;
    vec4 size;
    vec4 down;
    vec4 lost;
    vec4 more;
    vec4 rows;
    vec4 tint;
};
struct S4_Place {
    vec3 at;
    vec3 still;
    vec3 eye;
    vec3 up;
    vec2 uv;
    float mesh;
    float wet;
    float dist;
    float mu;
};
struct Air {
    vec4 sun;
    vec4 sky;
    vec4 fog;
    vec4 zenith;
    vec4 glow;
};
struct S2_Far {
    vec4 sheet;
    float shore;
};
struct S4_Shore {
    vec4 sheet;
    float height;
    vec3 under;
    bool none;
};
layout(std140) uniform U1 { vec4 u1; };

layout(std140) uniform U2 { Air u2; };

layout(location = 0) out vec4 _fs2p_location0;

float back_at(highp sampler2D depth, ivec2 i_1, ivec2 last) {
    vec4 _e7 = texelFetch(depth, min(max(i_1, ivec2(0)), last), 0);
    return (1.0 - _e7.x);
}

float far(S2_Lens lens_1, float back, float along_var) {
    if ((back <= 0.0)) {
        return 1e30;
    }
    float d_6_ = ((lens_1.depth.x / (back + lens_1.depth.y)) / along_var);
    return (d_6_ * lens_1.depth.w);
}

float along(S2_Lens lens_2, vec3 d_2) {
    return max(-(dot(d_2, lens_2.z.xyz)), 0.0001);
}

float ground_far(S2_Lens lens_3, highp sampler2D depth_1, vec2 uv, vec3 d_3) {
    float b = 0.0;
    ivec2 z_2 = ivec2(uvec2(textureSize(depth_1, 0).xy));
    vec2 at_3 = ((uv * vec2(vec2(z_2))) - vec2(0.5));
    vec2 f_2 = floor(at_3);
    vec2 q_29 = (at_3 - f_2);
    ivec2 i_10 = ivec2(ivec2(f_2));
    float _e19 = back_at(depth_1, i_10, (z_2 - ivec2(1)));
    float _e27 = back_at(depth_1, (i_10 + ivec2(1, 0)), (z_2 - ivec2(1)));
    float _e35 = back_at(depth_1, (i_10 + ivec2(0, 1)), (z_2 - ivec2(1)));
    float _e43 = back_at(depth_1, (i_10 + ivec2(1, 1)), (z_2 - ivec2(1)));
    vec4 h_9 = vec4(_e19, _e27, _e35, _e43);
    float low = min(min(h_9.x, h_9.y), min(h_9.z, h_9.w));
    float high_1 = max(max(h_9.x, h_9.y), max(h_9.z, h_9.w));
    b = mix(mix(h_9.x, h_9.y, q_29.x), mix(h_9.z, h_9.w, q_29.x), q_29.y);
    if ((high_1 > (low * 1.15))) {
        b = ((q_29.y < 0.5) ? ((q_29.x < 0.5) ? h_9.x : h_9.y) : ((q_29.x < 0.5) ? h_9.z : h_9.w));
    }
    float _e89 = b;
    float _e90 = along(lens_3, d_3);
    float _e91 = far(lens_3, _e89, _e90);
    return _e91;
}

vec3 decode(vec3 c) {
    {
        vec3 c_8_ = max(c, vec3(0.0));
        vec3 low_9_ = (c_8_ / vec3(12.92));
        vec3 high_10_ = pow(((c_8_ + vec3(0.055)) / vec3(1.055)), vec3(2.4));
        return vec3(((c_8_.x <= 0.04045) ? low_9_.x : high_10_.x), ((c_8_.y <= 0.04045) ? low_9_.y : high_10_.y), ((c_8_.z <= 0.04045) ? low_9_.z : high_10_.z));
    }
}

bool tells(S2_Lens lens_5, highp sampler2D depth_3, vec2 uv_1, float h_2, vec3 d_4, float dist) {
    if ((h_2 > 50000.0)) {
        return false;
    }
    if (((h_2 < -90.0) || (dist > 200000.0))) {
        return true;
    }
    ivec2 z_3 = ivec2(uvec2(textureSize(depth_3, 0).xy));
    float steep = max(-(dot(d_4, normalize(((lens_5.up.xyz * (lens_5.up.w + lens_5.a.w)) + (d_4 * dist))))), 0.002);
    float _e40 = back_at(depth_3, ivec2(ivec2((uv_1 * vec2(vec2(z_3))))), (z_3 - ivec2(1)));
    float _e41 = along(lens_5, d_4);
    float _e42 = far(lens_5, _e40, _e41);
    if (((h_2 > 0.0) && (_e42 < (dist * ((h_2 > 4.0) ? 0.985 : 0.85))))) {
        return false;
    }
    return (_e42 < ((dist * 1.05) + ((max(-(h_2), 0.0) * 1.3) / steep)));
}

float shore_mix(vec4 h_3, vec2 q_12) {
    vec4 w_3 = (vec4(((1.0 - q_12.x) * (1.0 - q_12.y)), (q_12.x * (1.0 - q_12.y)), ((1.0 - q_12.x) * q_12.y), (q_12.x * q_12.y)) * (vec4(1.0) - step(vec4(50000.0), h_3)));
    float n_2 = (((w_3.x + w_3.y) + w_3.z) + w_3.w);
    if ((n_2 < 0.001)) {
        return -61.0;
    }
    return (dot(clamp(h_3, vec4(-60.0), vec4(60.0)), w_3) / n_2);
}

S2_Far sheet_far(S2_Lens lens_6, highp sampler2D depth_4, highp sampler2D sheet_1, vec2 uv_2, vec3 d_5, float dist_1) {
    vec4 s = vec4(0.0);
    vec4 h_4 = vec4(60000.0);
    float n = 0.0;
    int i_2 = 0;
    ivec2 z_4 = ivec2(uvec2(textureSize(sheet_1, 0).xy));
    vec2 at_4 = ((uv_2 * vec2(vec2(z_4))) - vec2(0.5));
    vec2 f_3 = floor(at_4);
    vec2 q_30 = (at_4 - f_3);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e87 = i_2;
            i_2 = (_e87 + 1);
        }
        loop_init_1 = false;
        int _e29 = i_2;
        if ((_e29 < 4)) {
        } else {
            break;
        }
        {
            int _e33 = i_2;
            int _e36 = i_2;
            ivec2 c_7 = min(max((ivec2(ivec2(f_3)) + ivec2((_e33 & 1), (_e36 >> 1u))), ivec2(0)), (z_4 - ivec2(1)));
            vec4 t_4 = texelFetch(sheet_1, c_7, 0);
            bool _e58 = tells(lens_6, depth_4, ((vec2(vec2(c_7)) + vec2(0.5)) / vec2(vec2(z_4))), t_4.w, d_5, dist_1);
            if (_e58) {
                int _e63 = i_2;
                int _e73 = i_2;
                float w_4 = ((((_e63 & 1) == 1) ? q_30.x : (1.0 - q_30.x)) * ((_e73 > 1) ? q_30.y : (1.0 - q_30.y)));
                vec4 _e78 = s;
                s = (_e78 + (t_4 * w_4));
                float _e81 = n;
                n = (_e81 + w_4);
                int _e83 = i_2;
                h_4[_e83] = t_4.w;
            }
        }
    }
    float _e89 = n;
    if ((_e89 < 0.001)) {
        vec4 _e97 = h_4;
        float _e98 = shore_mix(_e97, q_30);
        return S2_Far(vec4(0.0, 0.0, 0.0, 60000.0), _e98);
    }
    vec4 _e100 = s;
    float _e101 = n;
    vec4 _e104 = h_4;
    float _e105 = shore_mix(_e104, q_30);
    return S2_Far((_e100 / vec4(_e101)), _e105);
}

vec4 corners(highp sampler2D sheet_2, vec2 uv_3) {
    ivec2 z = ivec2(0);
    z = ivec2(uvec2(textureSize(sheet_2, 0).xy));
    ivec2 _e7 = z;
    vec2 at_5 = ((uv_3 * vec2(vec2(_e7))) - vec2(0.5));
    return vec4(floor(at_5), (at_5 - floor(at_5)));
}

float corner_height(S2_Lens lens_7, highp sampler2D sheet_3, ivec2 i_3) {
    vec4 _e14 = texelFetch(sheet_3, min(max(i_3, ivec2(0)), (ivec2(uvec2(textureSize(sheet_3, 0).xy)) - ivec2(1))), 0);
    return _e14.w;
}

float shore_at(S2_Lens lens_8, highp sampler2D sheet_4, vec2 uv_4) {
    vec4 _e4 = corners(sheet_4, uv_4);
    ivec2 i_11 = ivec2(ivec2(_e4.xy));
    float _e8 = corner_height(lens_8, sheet_4, i_11);
    float _e13 = corner_height(lens_8, sheet_4, (i_11 + ivec2(1, 0)));
    float _e18 = corner_height(lens_8, sheet_4, (i_11 + ivec2(0, 1)));
    float _e23 = corner_height(lens_8, sheet_4, (i_11 + ivec2(1, 1)));
    vec4 h_10 = vec4(_e8, _e13, _e18, _e23);
    float _e26 = shore_mix(h_10, _e4.zw);
    return _e26;
}

bool land_before(S2_Lens lens_9, highp sampler2D depth_8, vec2 uv_5, vec3 d_6, float dist_2) {
    ivec2 z_5 = ivec2(uvec2(textureSize(depth_8, 0).xy));
    float _e15 = back_at(depth_8, ivec2(ivec2((uv_5 * vec2(vec2(z_5))))), (z_5 - ivec2(1)));
    float _e16 = along(lens_9, d_6);
    float _e17 = far(lens_9, _e15, _e16);
    return (_e17 < (dist_2 * 0.85));
}

vec4 sheet_at(S2_Lens lens_10, highp sampler2D sheet_5, vec2 uv_6) {
    vec4 s_4 = textureLod(sheet_5, vec2(uv_6), 0.0);
    return s_4;
}

vec2 seen_at(S2_Lens lens_11, vec3 p_2) {
    return (((((vec2(dot(p_2, lens_11.x.xyz), dot(p_2, lens_11.y.xyz)) / vec2(max(-(dot(p_2, lens_11.z.xyz)), 0.001))) / lens_11.wide.xy) + lens_11.wide.zw) * 0.5) + vec2(0.5));
}

vec2 rows(S2_Lens lens_12, vec2 uv_7) {
    return ((lens_12.rows.x > 0.5) ? vec2(uv_7.x, (1.0 - uv_7.y)) : uv_7);
}

vec3 bed_under(S2_Lens lens_13, highp sampler2D depth_10, highp sampler2D sheet_6, vec3 p_3, vec3 up, float height_var, vec2 uv_8) {
    vec2 r = vec2(0.0);
    float inside = 0.0;
    vec3 b_1 = vec3(0.0);
    float h_5 = 0.0;
    int pass = 0;
    r = uv_8;
    b_1 = p_3;
    h_5 = ((height_var > 50000.0) ? -60.0 : min(height_var, -0.5));
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e60 = pass;
            pass = (_e60 + 1);
        }
        loop_init_2 = false;
        int _e22 = pass;
        if ((_e22 < 3)) {
        } else {
            break;
        }
        {
            float _e24 = h_5;
            b_1 = (p_3 + (up * _e24));
            vec3 _e27 = b_1;
            vec2 _e28 = seen_at(lens_13, _e27);
            vec2 e = min(_e28, (vec2(1.0) - _e28));
            inside = smoothstep(0.002, 0.05, min(e.x, e.y));
            float _e39 = inside;
            if ((_e39 <= 0.0)) {
                return vec3(uv_8, 0.0);
            }
            vec2 _e44 = rows(lens_13, _e28);
            r = clamp(_e44, vec2(0.002), vec2(0.998));
            vec2 _e50 = r;
            vec4 _e51 = sheet_at(lens_13, sheet_6, _e50);
            float a = _e51.w;
            if ((a > -0.02)) {
                return vec3(uv_8, 0.0);
            }
            h_5 = max(a, -9000.0);
        }
    }
    vec2 _e62 = r;
    float _e63 = inside;
    vec2 _e64 = r;
    vec3 _e65 = b_1;
    float _e67 = ground_far(lens_13, depth_10, _e64, normalize(_e65));
    vec3 _e68 = b_1;
    return vec3(_e62, (_e63 * smoothstep(0.35, 0.15, abs(((_e67 / length(_e68)) - 1.0)))));
}

S4_Shore shore(S2_Lens lens_14, highp sampler2D depth_11, highp sampler2D sheet_7, S4_Place place_var) {
    vec4 s_1 = vec4(0.0);
    float h_6 = -60.0;
    vec3 below = vec3(0.0);
    bool local = false;
    bool local_1 = false;
    below = vec3(place_var.uv, 0.0);
    if ((lens_14.more.x > 0.0)) {
        if ((place_var.dist > 80.0)) {
            S2_Far _e25 = sheet_far(lens_14, depth_11, sheet_7, place_var.uv, -(place_var.eye), place_var.dist);
            s_1 = _e25.sheet;
            h_6 = _e25.shore;
            float _e29 = shore_at(lens_14, sheet_7, place_var.uv);
            if ((_e29 > 0.0)) {
                local = (ivec2(uvec2(textureSize(depth_11, 0).xy)).x >= int((lens_14.size.x * 0.9)));
            } else {
                local = false;
            }
            bool _e44 = local;
            if (_e44) {
                bool _e51 = land_before(lens_14, depth_11, place_var.uv, -(place_var.eye), place_var.dist);
                local_1 = _e51;
            } else {
                local_1 = false;
            }
            bool _e53 = local_1;
            if (_e53) {
                s_1.w = _e29;
                h_6 = _e29;
            }
        } else {
            vec4 _e56 = sheet_at(lens_14, sheet_7, place_var.uv);
            s_1 = _e56;
            float _e58 = shore_at(lens_14, sheet_7, place_var.uv);
            h_6 = _e58;
        }
        if ((place_var.dist > 200.0)) {
            float _e65 = s_1.w;
            vec3 _e67 = bed_under(lens_14, depth_11, sheet_7, place_var.still, place_var.up, _e65, place_var.uv);
            below = _e67;
            float _e69 = below.z;
            below.z = (_e69 * smoothstep(200.0, 500.0, place_var.dist));
            float _e76 = below.z;
            if ((_e76 > 0.0)) {
                vec3 _e79 = below;
                vec4 _e81 = sheet_at(lens_14, sheet_7, _e79.xy);
                float _e83 = s_1.w;
                if ((_e83 > 50000.0)) {
                    s_1 = _e81;
                } else {
                    vec4 _e86 = s_1;
                    float _e88 = below.z;
                    s_1 = mix(_e86, _e81, _e88);
                }
            }
        }
    }
    float _e91 = s_1.w;
    bool none = (_e91 > 50000.0);
    if (none) {
        s_1 = vec4(0.0, 0.0, 0.0, -4000.0);
    }
    vec4 _e99 = s_1;
    float _e100 = h_6;
    vec3 _e101 = below;
    return S4_Shore(_e99, _e100, _e101, none);
}

vec3 sun_under(S2_Lens lens_16, vec3 up_1) {
    float mu_2 = dot(up_1, lens_16.sun.xyz);
    vec3 s_5 = ((lens_16.sun.xyz - (up_1 * mu_2)) * 0.75);
    return normalize((s_5 + (up_1 * sqrt(max((1.0 - dot(s_5, s_5)), 0.05)))));
}

vec3 glow(S2_Lens lens_17, vec3 d_8, float t_1, float depth_13, vec3 up_2, vec3 day) {
    vec3 light_6 = (day * exp((-(lens_17.down.xyz) * depth_13)));
)"
R"(    vec3 e_1 = max((lens_17.lost.xyz - (lens_17.down.xyz * dot(d_8, up_2))), (lens_17.lost.xyz * 0.12));
    vec3 b_2 = ((lens_17.lost.xyz * lens_17.tint.xyz) * exp(((1.25 * dot(d_8, up_2)) / (1.0 + max(dot(d_8, up_2), 0.0)))));
    vec3 _e46 = sun_under(lens_17, up_2);
    float k_2 = ((1.0 + (0.86 * 0.86)) - ((2.0 * 0.86) * dot(d_8, _e46)));
    float beam = ((0.78 * exp((-(depth_13) * 0.018))) * smoothstep(0.02, 0.3, dot(up_2, lens_17.sun.xyz)));
    return (((((light_6 * b_2) * (1.0 + (((beam * (1.0 - (0.86 * 0.86))) / (k_2 * sqrt(k_2))) * 0.24))) * (vec3(1.0) - exp((-(e_1) * t_1)))) / e_1) * 0.0796);
}

void main() {
    vec4 position = gl_FragCoord;
    Air air_4 = u2;
    vec4 _e5 = u1;
    vec2 uv_27_ = (position.xy / _e5.zw);
    float turn_28_ = (uv_27_.x * 3.1415927);
    float high_29_ = ((uv_27_.y * uv_27_.y) * 1.5707963);
    vec3 way_var_1 = vec3((cos(high_29_) * cos(turn_28_)), sin(high_29_), (cos(high_29_) * sin(turn_28_)));
    float mu_30_ = u1.x;
    float c_10 = max(dot(way_var_1, vec3(sqrt(max(0.0, (1.0 - (mu_30_ * mu_30_)))), mu_30_, 0.0)), 0.0);
    vec3 _e40 = decode(air_4.fog.xyz);
    vec3 _e43 = decode(air_4.zenith.xyz);
    vec3 low_1 = mix(_e40, _e43, smoothstep(0.0, air_4.zenith.w, way_var_1.y));
    vec3 _e52 = decode(air_4.glow.xyz);
    _fs2p_location0 = vec4((low_1 + (_e52 * ((air_4.glow.w * 0.39) * pow(c_10, 52.0)))), 1.0);
    return;
}
#else
struct S2_Lens {
    mat4x4 clip;
    vec4 wide;
    vec4 x;
    vec4 y;
    vec4 z;
    vec4 depth;
    vec4 up;
    vec4 a;
    vec4 b;
    vec4 sun;
    vec4 grid;
    vec4 size;
    vec4 down;
    vec4 lost;
    vec4 more;
    vec4 rows;
    vec4 tint;
};
struct S4_Place {
    vec3 at;
    vec3 still;
    vec3 eye;
    vec3 up;
    vec2 uv;
    float mesh;
    float wet;
    float dist;
    float mu;
};
struct Air {
    vec4 sun;
    vec4 sky;
    vec4 fog;
    vec4 zenith;
    vec4 glow;
};
struct S2_Far {
    vec4 sheet;
    float shore;
};
struct S4_Shore {
    vec4 sheet;
    float height;
    vec3 under;
    bool none;
};
layout(std140) uniform U1 { vec4 u1; };

layout(std140) uniform U2 { Air u2; };

layout(location = 0) out vec4 _fs2p_location0;

float back_at(highp sampler2D depth, ivec2 i_1, ivec2 last) {
    vec4 _e7 = texelFetch(depth, min(max(i_1, ivec2(0)), last), 0);
    return (1.0 - _e7.x);
}

float far(S2_Lens lens_1, float back, float along_var) {
    if ((back <= 0.0)) {
        return 1e30;
    }
    float d_6_ = ((lens_1.depth.x / (back + lens_1.depth.y)) / along_var);
    return (d_6_ * lens_1.depth.w);
}

float along(S2_Lens lens_2, vec3 d_2) {
    return max(-(dot(d_2, lens_2.z.xyz)), 0.0001);
}

float ground_far(S2_Lens lens_3, highp sampler2D depth_1, vec2 uv, vec3 d_3) {
    float b = 0.0;
    ivec2 z_2 = ivec2(uvec2(textureSize(depth_1, 0).xy));
    vec2 at_3 = ((uv * vec2(vec2(z_2))) - vec2(0.5));
    vec2 f_2 = floor(at_3);
    vec2 q_29 = (at_3 - f_2);
    ivec2 i_10 = ivec2(ivec2(f_2));
    float _e19 = back_at(depth_1, i_10, (z_2 - ivec2(1)));
    float _e27 = back_at(depth_1, (i_10 + ivec2(1, 0)), (z_2 - ivec2(1)));
    float _e35 = back_at(depth_1, (i_10 + ivec2(0, 1)), (z_2 - ivec2(1)));
    float _e43 = back_at(depth_1, (i_10 + ivec2(1, 1)), (z_2 - ivec2(1)));
    vec4 h_9 = vec4(_e19, _e27, _e35, _e43);
    float low = min(min(h_9.x, h_9.y), min(h_9.z, h_9.w));
    float high_1 = max(max(h_9.x, h_9.y), max(h_9.z, h_9.w));
    b = mix(mix(h_9.x, h_9.y, q_29.x), mix(h_9.z, h_9.w, q_29.x), q_29.y);
    if ((high_1 > (low * 1.15))) {
        b = ((q_29.y < 0.5) ? ((q_29.x < 0.5) ? h_9.x : h_9.y) : ((q_29.x < 0.5) ? h_9.z : h_9.w));
    }
    float _e89 = b;
    float _e90 = along(lens_3, d_3);
    float _e91 = far(lens_3, _e89, _e90);
    return _e91;
}

vec3 decode(vec3 c) {
    return (c * c);
}

bool tells(S2_Lens lens_5, highp sampler2D depth_3, vec2 uv_1, float h_2, vec3 d_4, float dist) {
    if ((h_2 > 50000.0)) {
        return false;
    }
    if (((h_2 < -90.0) || (dist > 200000.0))) {
        return true;
    }
    ivec2 z_3 = ivec2(uvec2(textureSize(depth_3, 0).xy));
    float steep = max(-(dot(d_4, normalize(((lens_5.up.xyz * (lens_5.up.w + lens_5.a.w)) + (d_4 * dist))))), 0.002);
    float _e40 = back_at(depth_3, ivec2(ivec2((uv_1 * vec2(vec2(z_3))))), (z_3 - ivec2(1)));
    float _e41 = along(lens_5, d_4);
    float _e42 = far(lens_5, _e40, _e41);
    if (((h_2 > 0.0) && (_e42 < (dist * ((h_2 > 4.0) ? 0.985 : 0.85))))) {
        return false;
    }
    return (_e42 < ((dist * 1.05) + ((max(-(h_2), 0.0) * 1.3) / steep)));
}

float shore_mix(vec4 h_3, vec2 q_12) {
    vec4 w_3 = (vec4(((1.0 - q_12.x) * (1.0 - q_12.y)), (q_12.x * (1.0 - q_12.y)), ((1.0 - q_12.x) * q_12.y), (q_12.x * q_12.y)) * (vec4(1.0) - step(vec4(50000.0), h_3)));
    float n_2 = (((w_3.x + w_3.y) + w_3.z) + w_3.w);
    if ((n_2 < 0.001)) {
        return -61.0;
    }
    return (dot(clamp(h_3, vec4(-60.0), vec4(60.0)), w_3) / n_2);
}

S2_Far sheet_far(S2_Lens lens_6, highp sampler2D depth_4, highp sampler2D sheet_1, vec2 uv_2, vec3 d_5, float dist_1) {
    vec4 s = vec4(0.0);
    vec4 h_4 = vec4(60000.0);
    float n = 0.0;
    int i_2 = 0;
    ivec2 z_4 = ivec2(uvec2(textureSize(sheet_1, 0).xy));
    vec2 at_4 = ((uv_2 * vec2(vec2(z_4))) - vec2(0.5));
    vec2 f_3 = floor(at_4);
    vec2 q_30 = (at_4 - f_3);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e87 = i_2;
            i_2 = (_e87 + 1);
        }
        loop_init_1 = false;
        int _e29 = i_2;
        if ((_e29 < 4)) {
        } else {
            break;
        }
        {
            int _e33 = i_2;
            int _e36 = i_2;
            ivec2 c_7 = min(max((ivec2(ivec2(f_3)) + ivec2((_e33 & 1), (_e36 >> 1u))), ivec2(0)), (z_4 - ivec2(1)));
            vec4 t_4 = texelFetch(sheet_1, c_7, 0);
            bool _e58 = tells(lens_6, depth_4, ((vec2(vec2(c_7)) + vec2(0.5)) / vec2(vec2(z_4))), t_4.w, d_5, dist_1);
            if (_e58) {
                int _e63 = i_2;
                int _e73 = i_2;
                float w_4 = ((((_e63 & 1) == 1) ? q_30.x : (1.0 - q_30.x)) * ((_e73 > 1) ? q_30.y : (1.0 - q_30.y)));
                vec4 _e78 = s;
                s = (_e78 + (t_4 * w_4));
                float _e81 = n;
                n = (_e81 + w_4);
                int _e83 = i_2;
                h_4[_e83] = t_4.w;
            }
        }
    }
    float _e89 = n;
    if ((_e89 < 0.001)) {
        vec4 _e97 = h_4;
        float _e98 = shore_mix(_e97, q_30);
        return S2_Far(vec4(0.0, 0.0, 0.0, 60000.0), _e98);
    }
    vec4 _e100 = s;
    float _e101 = n;
    vec4 _e104 = h_4;
    float _e105 = shore_mix(_e104, q_30);
    return S2_Far((_e100 / vec4(_e101)), _e105);
}

vec4 corners(highp sampler2D sheet_2, vec2 uv_3) {
    ivec2 z = ivec2(0);
    z = ivec2(uvec2(textureSize(sheet_2, 0).xy));
    ivec2 _e7 = z;
    vec2 at_5 = ((uv_3 * vec2(vec2(_e7))) - vec2(0.5));
    return vec4(floor(at_5), (at_5 - floor(at_5)));
}

float corner_height(S2_Lens lens_7, highp sampler2D sheet_3, ivec2 i_3) {
    vec4 _e14 = texelFetch(sheet_3, min(max(i_3, ivec2(0)), (ivec2(uvec2(textureSize(sheet_3, 0).xy)) - ivec2(1))), 0);
    return _e14.w;
}

float shore_at(S2_Lens lens_8, highp sampler2D sheet_4, vec2 uv_4) {
    vec4 _e4 = corners(sheet_4, uv_4);
    ivec2 i_11 = ivec2(ivec2(_e4.xy));
    float _e8 = corner_height(lens_8, sheet_4, i_11);
    float _e13 = corner_height(lens_8, sheet_4, (i_11 + ivec2(1, 0)));
    float _e18 = corner_height(lens_8, sheet_4, (i_11 + ivec2(0, 1)));
    float _e23 = corner_height(lens_8, sheet_4, (i_11 + ivec2(1, 1)));
    vec4 h_10 = vec4(_e8, _e13, _e18, _e23);
    float _e26 = shore_mix(h_10, _e4.zw);
    return _e26;
}

bool land_before(S2_Lens lens_9, highp sampler2D depth_8, vec2 uv_5, vec3 d_6, float dist_2) {
    ivec2 z_5 = ivec2(uvec2(textureSize(depth_8, 0).xy));
    float _e15 = back_at(depth_8, ivec2(ivec2((uv_5 * vec2(vec2(z_5))))), (z_5 - ivec2(1)));
    float _e16 = along(lens_9, d_6);
    float _e17 = far(lens_9, _e15, _e16);
    return (_e17 < (dist_2 * 0.85));
}

vec4 sheet_at(S2_Lens lens_10, highp sampler2D sheet_5, vec2 uv_6) {
    vec4 s_4 = textureLod(sheet_5, vec2(uv_6), 0.0);
    return s_4;
}

vec2 seen_at(S2_Lens lens_11, vec3 p_2) {
    return (((((vec2(dot(p_2, lens_11.x.xyz), dot(p_2, lens_11.y.xyz)) / vec2(max(-(dot(p_2, lens_11.z.xyz)), 0.001))) / lens_11.wide.xy) + lens_11.wide.zw) * 0.5) + vec2(0.5));
}

vec2 rows(S2_Lens lens_12, vec2 uv_7) {
    return ((lens_12.rows.x > 0.5) ? vec2(uv_7.x, (1.0 - uv_7.y)) : uv_7);
}

vec3 bed_under(S2_Lens lens_13, highp sampler2D depth_10, highp sampler2D sheet_6, vec3 p_3, vec3 up, float height_var, vec2 uv_8) {
    vec2 r = vec2(0.0);
    float inside = 0.0;
    vec3 b_1 = vec3(0.0);
    float h_5 = 0.0;
    int pass = 0;
    r = uv_8;
    b_1 = p_3;
    h_5 = ((height_var > 50000.0) ? -60.0 : min(height_var, -0.5));
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e60 = pass;
            pass = (_e60 + 1);
        }
        loop_init_2 = false;
        int _e22 = pass;
        if ((_e22 < 3)) {
        } else {
            break;
        }
        {
            float _e24 = h_5;
            b_1 = (p_3 + (up * _e24));
            vec3 _e27 = b_1;
            vec2 _e28 = seen_at(lens_13, _e27);
            vec2 e = min(_e28, (vec2(1.0) - _e28));
            inside = smoothstep(0.002, 0.05, min(e.x, e.y));
            float _e39 = inside;
            if ((_e39 <= 0.0)) {
                return vec3(uv_8, 0.0);
            }
            vec2 _e44 = rows(lens_13, _e28);
            r = clamp(_e44, vec2(0.002), vec2(0.998));
            vec2 _e50 = r;
            vec4 _e51 = sheet_at(lens_13, sheet_6, _e50);
            float a = _e51.w;
            if ((a > -0.02)) {
                return vec3(uv_8, 0.0);
            }
            h_5 = max(a, -9000.0);
        }
    }
    vec2 _e62 = r;
    float _e63 = inside;
    vec2 _e64 = r;
    vec3 _e65 = b_1;
    float _e67 = ground_far(lens_13, depth_10, _e64, normalize(_e65));
    vec3 _e68 = b_1;
    return vec3(_e62, (_e63 * smoothstep(0.35, 0.15, abs(((_e67 / length(_e68)) - 1.0)))));
}

S4_Shore shore(S2_Lens lens_14, highp sampler2D depth_11, highp sampler2D sheet_7, S4_Place place_var) {
    vec4 s_1 = vec4(0.0);
    float h_6 = -60.0;
    vec3 below = vec3(0.0);
    bool local = false;
    bool local_1 = false;
    below = vec3(place_var.uv, 0.0);
    if ((lens_14.more.x > 0.0)) {
        if ((place_var.dist > 80.0)) {
            S2_Far _e25 = sheet_far(lens_14, depth_11, sheet_7, place_var.uv, -(place_var.eye), place_var.dist);
            s_1 = _e25.sheet;
            h_6 = _e25.shore;
            float _e29 = shore_at(lens_14, sheet_7, place_var.uv);
            if ((_e29 > 0.0)) {
                local = (ivec2(uvec2(textureSize(depth_11, 0).xy)).x >= int((lens_14.size.x * 0.9)));
            } else {
                local = false;
            }
            bool _e44 = local;
            if (_e44) {
                bool _e51 = land_before(lens_14, depth_11, place_var.uv, -(place_var.eye), place_var.dist);
                local_1 = _e51;
            } else {
                local_1 = false;
            }
            bool _e53 = local_1;
            if (_e53) {
                s_1.w = _e29;
                h_6 = _e29;
            }
        } else {
            vec4 _e56 = sheet_at(lens_14, sheet_7, place_var.uv);
            s_1 = _e56;
            float _e58 = shore_at(lens_14, sheet_7, place_var.uv);
            h_6 = _e58;
        }
        if ((place_var.dist > 200.0)) {
            float _e65 = s_1.w;
            vec3 _e67 = bed_under(lens_14, depth_11, sheet_7, place_var.still, place_var.up, _e65, place_var.uv);
            below = _e67;
            float _e69 = below.z;
            below.z = (_e69 * smoothstep(200.0, 500.0, place_var.dist));
            float _e76 = below.z;
            if ((_e76 > 0.0)) {
                vec3 _e79 = below;
)"
R"(                vec4 _e81 = sheet_at(lens_14, sheet_7, _e79.xy);
                float _e83 = s_1.w;
                if ((_e83 > 50000.0)) {
                    s_1 = _e81;
                } else {
                    vec4 _e86 = s_1;
                    float _e88 = below.z;
                    s_1 = mix(_e86, _e81, _e88);
                }
            }
        }
    }
    float _e91 = s_1.w;
    bool none = (_e91 > 50000.0);
    if (none) {
        s_1 = vec4(0.0, 0.0, 0.0, -4000.0);
    }
    vec4 _e99 = s_1;
    float _e100 = h_6;
    vec3 _e101 = below;
    return S4_Shore(_e99, _e100, _e101, none);
}

vec3 sun_under(S2_Lens lens_16, vec3 up_1) {
    float mu_2 = dot(up_1, lens_16.sun.xyz);
    vec3 s_5 = ((lens_16.sun.xyz - (up_1 * mu_2)) * 0.75);
    return normalize((s_5 + (up_1 * sqrt(max((1.0 - dot(s_5, s_5)), 0.05)))));
}

vec3 glow(S2_Lens lens_17, vec3 d_8, float t_1, float depth_13, vec3 up_2, vec3 day) {
    vec3 light_6 = (day * exp((-(lens_17.down.xyz) * depth_13)));
    vec3 e_1 = max((lens_17.lost.xyz - (lens_17.down.xyz * dot(d_8, up_2))), (lens_17.lost.xyz * 0.12));
    vec3 b_2 = ((lens_17.lost.xyz * lens_17.tint.xyz) * exp(((1.25 * dot(d_8, up_2)) / (1.0 + max(dot(d_8, up_2), 0.0)))));
    vec3 _e46 = sun_under(lens_17, up_2);
    float k_2 = ((1.0 + (0.86 * 0.86)) - ((2.0 * 0.86) * dot(d_8, _e46)));
    float beam = ((0.78 * exp((-(depth_13) * 0.018))) * smoothstep(0.02, 0.3, dot(up_2, lens_17.sun.xyz)));
    return (((((light_6 * b_2) * (1.0 + (((beam * (1.0 - (0.86 * 0.86))) / (k_2 * sqrt(k_2))) * 0.24))) * (vec3(1.0) - exp((-(e_1) * t_1)))) / e_1) * 0.0796);
}

void main() {
    vec4 position = gl_FragCoord;
    Air air_4 = u2;
    vec4 _e5 = u1;
    vec2 uv_23_ = (position.xy / _e5.zw);
    float turn_24_ = (uv_23_.x * 3.1415927);
    float high_25_ = ((uv_23_.y * uv_23_.y) * 1.5707963);
    vec3 way_var_1 = vec3((cos(high_25_) * cos(turn_24_)), sin(high_25_), (cos(high_25_) * sin(turn_24_)));
    float mu_26_ = u1.x;
    float c_10 = max(dot(way_var_1, vec3(sqrt(max(0.0, (1.0 - (mu_26_ * mu_26_)))), mu_26_, 0.0)), 0.0);
    vec3 _e40 = decode(air_4.fog.xyz);
    vec3 _e43 = decode(air_4.zenith.xyz);
    vec3 low_1 = mix(_e40, _e43, smoothstep(0.0, air_4.zenith.w, way_var_1.y));
    vec3 _e52 = decode(air_4.glow.xyz);
    _fs2p_location0 = vec4((low_1 + (_e52 * ((air_4.glow.w * 0.39) * pow(c_10, 52.0)))), 1.0);
    return;
}
#endif
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if NEMI_HDR
struct S2_Lens {
    float4x4 clip;
    float4 wide;
    float4 x;
    float4 y;
    float4 z;
    float4 depth;
    float4 up;
    float4 a;
    float4 b;
    float4 sun;
    float4 grid;
    float4 size_;
    float4 down;
    float4 lost;
    float4 more;
    float4 rows;
    float4 tint;
};

struct S4_Corner {
    float4 position [[position]];
    float3 still [[user(locn0)]];
    float3 moved [[user(locn1)]];
    float3 beach [[user(locn2)]];
};

struct S4_Place {
    float3 at;
    float3 still;
    float3 eye;
    float3 up;
    float2 uv;
    float mesh_;
    float wet;
    float dist;
    float mu;
};

struct Air {
    float4 sun;
    float4 sky;
    float4 fog;
    float4 zenith;
    float4 glow;
};

struct S2_Far {
    float4 sheet;
    float shore;
};

struct S4_Shore {
    float4 sheet;
    float height;
    float3 under;
    bool none;
};

struct S5_Slope {
    float2 seen;
    float2 rough;
    float foam;
};

struct S4_Light {
    float3 sun;
    float3 sky;
    float3 lamp;
};

struct S5_Swash {
    float4 film;
    float2 slip;
};

struct S4_Foam {
    float wide;
    float middle;
    float fine;
};

struct S4_Seen {
    float4 light;
    float4 beach;
    float share;
    float fade;
    float3 normal;
    float sharp;
    float air;
};

struct Target {
    float4 position [[position]];
};

inline __attribute__((always_inline)) float level_of(float2 q, float step_) {
    float d = max(abs(q.x), abs(q.y));
    return clamp(max(log2(max(d, 1.0f) / 104.0f) * 0.5f + 1.0f, log2(max(step_, 2.0f) / 2.0f) * 0.5f), 0.0f, 5.0f);
}

inline __attribute__((always_inline)) float4 cell(texture2d<float> bed, int x, int y, int l) {
    return bed.read(uint2(int2((x & 127) + l * 128, y & 127)));
}

inline __attribute__((always_inline)) float3 three(uint h) {
    return float3(float(h & 1023u), float((h >> 10) & 1023u), float((h >> 20) & 1023u)) / 1023.0f;
}

inline __attribute__((always_inline)) uint hashed(int3 p, uint seed) {
    uint h = seed * uint(2654435761u);
    h = (h ^ uint(p.x)) * uint(2246822519u);
    h = h ^ (h >> 15);
    h = (h ^ uint(p.y)) * uint(3266489917u);
    h = h ^ (h >> 13);
    h = (h ^ uint(p.z)) * uint(668265263);
    h = h ^ (h >> 16);
    return (h * uint(374761393)) ^ (h >> 11);
}

inline __attribute__((always_inline)) float noise(int3 cell_var, float3 f, uint seed) {
    float3 whole = floor(f);
    int3 from = cell_var + int3(int3(whole));
    float3 w = f - whole;
    float3 u = w * w * w * (w * (w * 6.0f - 15.0f) + 10.0f);
    float v = float(0.0f);
    for (int k = 0, k_end1 = 8; k < k_end1; k++) {
        int3 c = int3(k & 1, (k >> 1) & 1, k >> 2);
        float3 at = float3(float3(c));
        float3 m = mix(1.0f - u, u, at);
        v += m.x * m.y * m.z * dot(three(hashed(from + c, seed)) * 2.0f - 1.0f, w - at);
    }
    return v * 1.5f;
}

inline __attribute__((always_inline)) float3 sea_space_place(float3 p) {
    return p;
}

inline __attribute__((always_inline)) float reach_buf0(constant float4* waves, float slope, float surf_var) {
    return surf_var * waves[2].x * clamp(4.5f * slope, 0.08f, 0.42f) * smoothstep(0.6f, 0.3f, slope);
}

inline __attribute__((always_inline)) float sea_waves_noise_buf1(constant float4* waves, float2 q, int which, float2 wide, float t, uint seed) {
    return noise(int3(int2(int2(waves[21 + which].xy)), 0), float3(waves[13 + which].xy + q / wide, t), seed);
}

inline __attribute__((always_inline)) float4 front_buf2(constant float4* waves, float2 q, float soft_var, float wide) {
    float share = smoothstep(8.0f, 3.0f, soft_var) * smoothstep(-0.35f, 0.05f, soft_var) * waves[2].x;
    if (share <= 0.0f) {
        return float4(0.0f);
    }
    float n = sea_waves_noise_buf1(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf1(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = (waves[0].w + 2.0f * sqrt(max(soft_var, 0.0f) / waves[1].w) / waves[2].z) / 8.98246f + n * 0.55f;
    float u = fract(phase);
    float low = max(soft_var, 0.0f);
    float set = clamp(0.8f + 1.15f * sea_waves_noise_buf1(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.6f * sea_waves_noise_buf1(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.06f, 1.4f);
    float high = min(0.42f * low + 0.1f, 0.8f) * set * share;
    float face = smoothstep(1.0f - wide, 1.0f, u);
    float back = exp((-u) * 4.6f);
    float breaks = smoothstep(2.3f, 1.0f, low) * smoothstep(0.2f, 0.6f, set);
    float e = clamp((u - 1.0f + wide) / wide, 0.0f, 1.0f);
    float grow = float(0.0f);
    if (soft_var > 0.02f) {
        grow = high * (6.0f * e * (1.0f - e) / wide - 4.6f * back) / (sqrt(waves[1].w * soft_var) * waves[2].z * 8.98246f);
    }
    float wash = smoothstep(0.55f, 0.12f, soft_var) * (0.3f + 0.62f * exp((-u) * 2.6f));
    return float4(high * (face + back - 0.22f), share * max(breaks * min(set * 1.25f, 1.2f) * (max(face * face, exp((-u) * 6.5f)) + 0.05f), wash * 1.1f), share * max(breaks, wash * 8.0f), grow);
}

inline __attribute__((always_inline)) float shoal_buf3(constant float4* waves, int band, float d, float open_var) {
    return (1.0f - exp((-max(d, 0.0f)) / waves[3 + band].w)) * select(open_var, mix(0.4f, 1.0f, open_var), band > 2);
}

inline __attribute__((always_inline)) float2 sheet_uv_buf4(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float gust_buf5(constant float4* waves, float2 q, float pixel) {
    float a = smoothstep(400.0f, 130.0f, pixel);
    float b = smoothstep(90.0f, 30.0f, pixel);
    float g = float(0.0f);
    if (a > 0.0f) {
        g += 0.3f * a * sea_waves_noise_buf1(waves, q, 0, float2(1900.0f, 900.0f), waves[0].w * 0.004f, 401u);
    }
    if (b > 0.0f) {
        g += 0.35f * b * sea_waves_noise_buf1(waves, q, 1, float2(430.0f, 270.0f), waves[0].w * 0.012f, 402u);
    }
    return clamp(1.0f + g, 0.5f, 1.5f);
}

inline __attribute__((always_inline)) float3 moved_buf6(constant float4* waves, texture2d_array<float> sheet, sampler sheet_sampler, float2 q, float d, float soft_var, float spacing, float2 open_var, float slope) {
    float3 m = float3(0.0f);
    float g = gust_buf5(waves, q, spacing);
    for (int band = 0, band_end2 = 5; band < band_end2; band++) {
        float lod = log2(max(spacing * waves[3 + band].z, 0.001f)) + 1.5f;
        if (lod <= 7.0f) {
            m = m + sheet.sample(sheet_sampler, sheet_uv_buf4(waves, q, band), uint(band), level(max(lod, 0.0f))).xyz * shoal_buf3(waves, band, d, open_var.x) * select(1.0f, g, band > 2);
        }
    }
    m = m * waves[2].x;
    if ((spacing < 8.0f) && (soft_var < 14.0f)) {
        float wide = max(0.12f, 3.0f * spacing * slope / (sqrt(waves[1].w * max(soft_var, 0.05f)) * waves[2].z * 8.98246f));
        m.z += front_buf2(waves, q, soft_var, min(wide, 0.6f)).x * open_var.y * smoothstep(8.0f, 2.5f, spacing) * smoothstep(0.9f, 0.4f, wide);
    }
    m.z = max(m.z, (-0.6f) * max(d, 0.0f));
    return m;
}

inline __attribute__((always_inline)) float4 level_at_buf7(constant float4* levels, texture2d<float> bed, float2 q, int l) {
    float2 u = q / (2.0f * exp2(float(2 * l))) + levels[l].xy;
    float2 f = floor(u);
    int2 i = int2(int2(f)) + int2(int2(levels[l].zw)) + 128;
    float2 w = u - f;
    float4 near = mix(cell(bed, i.x, i.y, l), cell(bed, i.x + 1, i.y, l), w.x);
    float4 far_var = mix(cell(bed, i.x, i.y + 1, l), cell(bed, i.x + 1, i.y + 1, l), w.x);
    return mix(near, far_var, w.y);
}

inline __attribute__((always_inline)) float4 both_buf8(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    int l = int(floor(level_));
    float t = smoothstep(0.65f, 1.0f, level_ - float(l));
    float4 h = level_at_buf7(levels, bed, q, l);
    if ((t > 0.0f) && (l < 5)) {
        return mix(h, level_at_buf7(levels, bed, q, l + 1), t);
    }
    return h;
}

inline __attribute__((always_inline)) float2 open_buf9(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise) {
    float4 o = both_buf8(levels, bed, q, level_);
    return float2(o.y, smoothstep(0.35f, 0.8f, o.y) * smoothstep(-0.7f, 0.5f, (-dot(rise, o.zw)) / (length(rise) + 0.004f)));
}

inline __attribute__((always_inline)) float2 beach_open_buf10(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise, float h) {
    float b = max(length(rise), 0.03f);
    float far_var = clamp(h, 0.0f, 2.0f) / b + 6.0f;
    float2 a = (-rise) / b;
    float2 s = float2(-a.y, a.x);
    float2 o = float2(0.0f);
    for (int i = 0, i_end3 = 5; i < i_end3; i++) {
        float k = float(i) - 2.0f;
        o = o + open_buf9(levels, bed, q + (a * (1.0f - 0.09f * k * k) + s * k * 0.45f) * far_var * (1.0f + 0.2f * abs(k)), level_, rise);
    }
    return o * 0.2f;
}

inline __attribute__((always_inline)) float height_buf11(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    return both_buf8(levels, bed, q, level_).x;
}

inline __attribute__((always_inline)) float3 soft_buf12(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    float e = exp2(2.0f * floor(level_));
    float a = height_buf11(levels, bed, q + float2(-e, -e), level_);
    float b = height_buf11(levels, bed, q + float2(e, -e), level_);
    float c = height_buf11(levels, bed, q + float2(-e, e), level_);
    float d = height_buf11(levels, bed, q + float2(e, e), level_);
    return float3((a + b + c + d) * 0.25f, (b + d - a - c) / (4.0f * e), (c + d - a - b) / (4.0f * e));
}

inline __attribute__((always_inline)) float2 place_buf13(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

inline __attribute__((always_inline)) S4_Corner corner_buf14(S2_Lens lens, constant float4* waves, constant float4* levels, texture2d_array<float> moves, sampler moves_sampler, texture2d<float> bed, int index, int instance) {
    int r = index / 33;
    int s = (index % 33) + (int(lens.grid.w) + instance) * 32;
    float arc = select(min(exp((lens.grid.y + float(r)) * lens.grid.x), lens.grid.z), 0.0f, r == 0);
    float turn = 6.2831855f * float(s) / lens.size_.z;
    float radius = lens.a.w;
    float t = arc / radius;
    float t2 = t * t;
    float along_var = select(radius * sin(t), arc * (1.0f - t2 * (1.0f - t2 * 0.05f) / 6.0f), t < 0.25f);
    float down = select(radius * (1.0f - cos(t)), arc * t * 0.5f * (1.0f - t2 * (1.0f - t2 / 30.0f) / 12.0f), t < 0.25f);
    float3 side = lens.a.xyz * cos(turn) + lens.b.xyz * sin(turn);
    float3 p = side * along_var - lens.up.xyz * (lens.up.w + down);
    float3 up = normalize(lens.up.xyz * (radius - down) + side * along_var);
    float l = length(p);
    float space = max(arc * lens.grid.x, 0.02f);
    float nearer = float(0.0f);
    float3 m = float3(0.0f);
    float3 beach_var = float3(0.0f, 0.0f, 1.0f);
    if ((l < 20000.0f) && (lens.more.z > 0.0f)) {
        float2 q = place_buf13(waves, p);
        float level_ = level_of(q, space);
        float d = -height_buf11(levels, bed, q, level_);
        float soft_var = float(20.0f);
        float2 rise = float2(0.0f);
        if ((d < 20.0f) && (space < 8.0f)) {
            float3 b = soft_buf12(levels, bed, q, min(level_ + 1.0f, 5.0f));
            soft_var = -b.x;
            rise = b.yz;
        }
        float2 open_var = float2(0.0f);
        if (d < 0.3f) {
            open_var = beach_open_buf10(levels, bed, q, level_, rise, -d);
        } else {
            open_var = open_buf9(levels, bed, q, level_, rise);
        }
        m = moved_buf6(waves, moves, moves_sampler, q, d, soft_var, space, open_var, length(rise)) * smoothstep(20000.0f, 8000.0f, l);
        if (((d < 0.9f) && (space < 8.0f)) && (lens.more.x > 0.0f)) {
            float b = length(rise);
            float reach_var = reach_buf0(waves, b, open_var.y);
)"
R"(            float top = (1.0f - lens.rows.z) * 2.6f * reach_var * smoothstep(16.0f, 9.0f, l * l * lens.b.w / max(lens.up.w, 0.3f));
            float z = -d;
            float lift = smoothstep(0.008f, 0.02f, reach_var);
            float share = smoothstep(0.02f, 0.05f, reach_var);
            beach_var = float3(0.0f, m.z * (1.0f - share), share);
            if (((lift > 0.0f) && (top > 0.01f)) && (z < top)) {
                float on = smoothstep(0.4f, 0.1f, d) * lift;
                beach_var.x = smoothstep(0.7f, 0.4f, d) + smoothstep(0.1f, -0.05f, d);
                m.x *= 1.0f - on;
                m.y *= 1.0f - on;
                float lie = z + (0.08f + space * (0.03f + 0.6f * min(b, 0.3f))) * on;
                float eye = lens.up.w - 0.03f;
                if (z < eye) {
                    lie = min(lie, mix(z, eye, 0.7f));
                }
                m.z = mix(m.z, max(m.z, lie), lift);
                nearer = lift * mix(0.5f * smoothstep(0.9f, 0.5f, d), 1.0f, on) * min(0.3f + 0.02f * l, 0.3f * l);
            }
        }
    }
    float3 moved_var = p + waves[0].xyz * m.x + waves[1].xyz * m.y + up * m.z;
    float4 at = lens.clip * float4(sea_space_place(moved_var * (1.0f - nearer / max(length(moved_var), 0.001f)) / lens.depth.w), 1.0f);
    at.z -= at.w * 8e-7f * smoothstep(800.0f, 3000.0f, l);
    at.z = min(at.z, at.w * 0.9999995f);
    return S4_Corner{at, p, moved_var, beach_var};
}

inline __attribute__((always_inline)) float back_at(texture2d<float> depth, int2 i, int2 last) {
    return 1.0f - depth.read(uint2(clamp(i, int2(0), last))).x;
}

inline __attribute__((always_inline)) float way(float d) {
    return d;
}

inline __attribute__((always_inline)) float far(S2_Lens lens, float back, float along_var) {
    if (back <= 0.0f) {
        return 1e30f;
    }
    return way(lens.depth.x / (back + lens.depth.y) / along_var) * lens.depth.w;
}

inline __attribute__((always_inline)) float along(S2_Lens lens, float3 d) {
    return max(-dot(d, lens.z.xyz), 0.0001f);
}

inline __attribute__((always_inline)) float ground_far(S2_Lens lens, texture2d<float> depth, float2 uv, float3 d) {
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    float2 at = uv * float2(float2(z)) - 0.5f;
    float2 f = floor(at);
    float2 q = at - f;
    int2 i = int2(int2(f));
    float4 h = float4(back_at(depth, i, z - 1), back_at(depth, i + int2(1, 0), z - 1), back_at(depth, i + int2(0, 1), z - 1), back_at(depth, i + int2(1, 1), z - 1));
    float low = min(min(h.x, h.y), min(h.z, h.w));
    float high = max(max(h.x, h.y), max(h.z, h.w));
    float b = mix(mix(h.x, h.y, q.x), mix(h.z, h.w, q.x), q.y);
    if (high > low * 1.15f) {
        b = select(select(h.w, h.z, q.x < 0.5f), select(h.y, h.x, q.x < 0.5f), q.y < 0.5f);
    }
    return far(lens, b, along(lens, d));
}

inline __attribute__((always_inline)) S4_Place under(S2_Lens lens, S4_Corner corner_var, texture2d<float> depth) {
    float3 up = normalize(lens.up.xyz * (lens.up.w + lens.a.w) + corner_var.still);
    float3 eye = -normalize(corner_var.moved);
    float2 uv = corner_var.position.xy / lens.size_.xy;
    float mesh_ = length(corner_var.moved);
    float flat = dot(up, eye);
    float sea = max(lens.up.w - corner_var.beach.y, 0.01f) / max(flat, 0.002f);
    float bank = ground_far(lens, depth, uv, -eye);
    float over = sea - bank;
    float w = clamp(fwidth(over), 0.002f, 1.0f);
    float3 at = corner_var.moved;
    float3 still = corner_var.still;
    float wet = float(1.0f);
    if ((corner_var.beach.x > 0.0f) && (lens.lost.w < 0.5f)) {
        float s = smoothstep(1.0f, 1.9f, corner_var.beach.x);
        float t = min(sea, bank);
        wet = 1.0f - s * smoothstep(-w, w, select(over, 1000.0f, flat < 0.002f));
        if (t > mesh_) {
            at = (-eye) * mix(mesh_, t, s);
            still = mix(corner_var.still, (-eye) * t, s);
        }
    }
    return S4_Place{at, still, eye, up, uv, mesh_, wet, length(at), dot(up, lens.sun.xyz)};
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float3 decode(float3 c) {
    {
        return from_srgb(c);
    }
}

inline __attribute__((always_inline)) float3 sun_light(Air air) {
    return decode(air.sun.xyz) * air.sun.w * 3.14159f;
}

inline __attribute__((always_inline)) float3 sky_light(Air air) {
    float3 c = decode(air.sky.xyz);
    return mix(c, float3(dot(c, float3(0.3f, 0.6f, 0.1f))), 0.45f) * 3.14159f;
}

inline __attribute__((always_inline)) bool tells(S2_Lens lens, texture2d<float> depth, float2 uv, float h, float3 d, float dist) {
    if (h > 50000.0f) {
        return false;
    }
    if ((h < (-90.0f)) || (dist > 200000.0f)) {
        return true;
    }
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    float steep = max(-dot(d, normalize(lens.up.xyz * (lens.up.w + lens.a.w) + d * dist)), 0.002f);
    float t = far(lens, back_at(depth, int2(int2(uv * float2(float2(z)))), z - 1), along(lens, d));
    if ((h > 0.0f) && (t < dist * select(0.85f, 0.985f, h > 4.0f))) {
        return false;
    }
    return t < dist * 1.05f + max(-h, 0.0f) * 1.3f / steep;
}

inline __attribute__((always_inline)) float shore_mix(float4 h, float2 q) {
    float4 w = float4((1.0f - q.x) * (1.0f - q.y), q.x * (1.0f - q.y), (1.0f - q.x) * q.y, q.x * q.y) * (1.0f - step(float4(50000.0f), h));
    float n = w.x + w.y + w.z + w.w;
    if (n < 0.001f) {
        return -61.0f;
    }
    return dot(clamp(h, float4(-60.0f), float4(60.0f)), w) / n;
}

inline __attribute__((always_inline)) S2_Far sheet_far(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, float2 uv, float3 d, float dist) {
    int2 z = int2(int(sheet.get_width()), int(sheet.get_height()));
    float2 at = uv * float2(float2(z)) - 0.5f;
    float2 f = floor(at);
    float2 q = at - f;
    float4 s = float4(0.0f);
    float4 h = float4(60000.0f);
    float n = float(0.0f);
    for (int i = 0, i_end4 = 4; i < i_end4; i++) {
        int2 c = clamp(int2(int2(f)) + int2(i & 1, i >> 1), int2(0), z - 1);
        float4 t = sheet.read(uint2(c));
        if (tells(lens, depth, (float2(float2(c)) + 0.5f) / float2(float2(z)), t.w, d, dist)) {
            float w = select(1.0f - q.x, q.x, (i & 1) == 1) * select(1.0f - q.y, q.y, i > 1);
            s = s + t * w;
            n += w;
            h[i] = t.w;
        }
    }
    if (n < 0.001f) {
        return S2_Far{float4(0.0f, 0.0f, 0.0f, 60000.0f), shore_mix(h, q)};
    }
    return S2_Far{s / n, shore_mix(h, q)};
}

inline __attribute__((always_inline)) float4 corners(texture2d<float> sheet, float2 uv) {
    int2 z = int2(int(sheet.get_width()), int(sheet.get_height()));
    float2 at = uv * float2(float2(z)) - 0.5f;
    return float4(floor(at), at - floor(at));
}

inline __attribute__((always_inline)) float corner_height(S2_Lens lens, texture2d<float> sheet, int2 i) {
    return sheet.read(uint2(clamp(i, int2(0), int2(int(sheet.get_width()), int(sheet.get_height())) - 1))).w;
}

inline __attribute__((always_inline)) float shore_at(S2_Lens lens, texture2d<float> sheet, float2 uv) {
    float4 at = corners(sheet, uv);
    int2 i = int2(int2(at.xy));
    float4 h = float4(corner_height(lens, sheet, i), corner_height(lens, sheet, i + int2(1, 0)), corner_height(lens, sheet, i + int2(0, 1)), corner_height(lens, sheet, i + int2(1, 1)));
    return shore_mix(h, at.zw);
}

inline __attribute__((always_inline)) bool land_before(S2_Lens lens, texture2d<float> depth, float2 uv, float3 d, float dist) {
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    return far(lens, back_at(depth, int2(int2(uv * float2(float2(z)))), z - 1), along(lens, d)) < dist * 0.85f;
}

inline __attribute__((always_inline)) float4 sheet_at(S2_Lens lens, texture2d<float> sheet, sampler sheet_sampler, float2 uv) {
    float4 s = sheet.sample(sheet_sampler, uv, level(0.0f));
    return s;
}

inline __attribute__((always_inline)) float2 seen_at(S2_Lens lens, float3 p) {
    return (float2(dot(p, lens.x.xyz), dot(p, lens.y.xyz)) / max(-dot(p, lens.z.xyz), 0.001f) / lens.wide.xy + lens.wide.zw) * 0.5f + 0.5f;
}

inline __attribute__((always_inline)) float2 rows(S2_Lens lens, float2 uv) {
    return select(uv, float2(uv.x, 1.0f - uv.y), lens.rows.x > 0.5f);
}

inline __attribute__((always_inline)) float3 bed_under(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float3 p, float3 up, float height_var, float2 uv) {
    float2 r = uv;
    float inside = float(0.0f);
    float3 b = p;
    float h = select(min(height_var, -0.5f), -60.0f, height_var > 50000.0f);
    for (int pass = 0, pass_end5 = 3; pass < pass_end5; pass++) {
        b = p + up * h;
        float2 u = seen_at(lens, b);
        float2 e = min(u, 1.0f - u);
        inside = smoothstep(0.002f, 0.05f, min(e.x, e.y));
        if (inside <= 0.0f) {
            return float3(uv, 0.0f);
        }
        r = clamp(rows(lens, u), float2(0.002f), float2(0.998f));
        float a = sheet_at(lens, sheet, sheet_sampler, r).w;
        if (a > (-0.02f)) {
            return float3(uv, 0.0f);
        }
        h = max(a, -9000.0f);
    }
    return float3(r, inside * smoothstep(0.35f, 0.15f, abs(ground_far(lens, depth, r, normalize(b)) / length(b) - 1.0f)));
}

inline __attribute__((always_inline)) S4_Shore shore(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, S4_Place place_var) {
    float4 s = float4(0.0f);
    float h = float(-60.0f);
    float3 below = float3(place_var.uv, 0.0f);
    if (lens.more.x > 0.0f) {
        if (place_var.dist > 80.0f) {
            S2_Far far_var = sheet_far(lens, depth, sheet, place_var.uv, -place_var.eye, place_var.dist);
            s = far_var.sheet;
            h = far_var.shore;
            float own = shore_at(lens, sheet, place_var.uv);
            if (((own > 0.0f) && (int2(int(depth.get_width()), int(depth.get_height())).x >= int(lens.size_.x * 0.9f))) && land_before(lens, depth, place_var.uv, -place_var.eye, place_var.dist)) {
                s.w = own;
                h = own;
            }
        } else {
            s = sheet_at(lens, sheet, sheet_sampler, place_var.uv);
            h = shore_at(lens, sheet, place_var.uv);
        }
        if (place_var.dist > 200.0f) {
            below = bed_under(lens, depth, sheet, sheet_sampler, place_var.still, place_var.up, s.w, place_var.uv);
            below.z *= smoothstep(200.0f, 500.0f, place_var.dist);
            if (below.z > 0.0f) {
                float4 there = sheet_at(lens, sheet, sheet_sampler, below.xy);
                if (s.w > 50000.0f) {
                    s = there;
                } else {
                    s = mix(s, there, below.z);
                }
            }
        }
    }
    bool none = s.w > 50000.0f;
    if (none) {
        s = float4(0.0f, 0.0f, 0.0f, -4000.0f);
    }
    return S4_Shore{s, h, below, none};
}

inline __attribute__((always_inline)) float shore_far(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float2 uv, float3 d, float dist) {
    float2 z = float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
    float2 at = uv * z - 0.5f;
    float2 f = floor(at);
    float4 h = float4(60000.0f);
    for (int i = 0, i_end6 = 4; i < i_end6; i++) {
        float2 c = (clamp(f + float2(float(i & 1), float(i >> 1)), float2(0.0f), z - 1.0f) + 0.5f) / z;
        float a = sheet_at(lens, sheet, sheet_sampler, c).w;
        if (tells(lens, depth, c, a, d, dist)) {
            h[i] = a;
        }
    }
    return shore_mix(h, at - f);
}

)"
R"(inline __attribute__((always_inline)) float3 daylight(float3 sun, float3 sky, float mu) {
    return sun * max(mu, 0.0f) * 0.95f + sky;
}

inline __attribute__((always_inline)) float3 sun_under(S2_Lens lens, float3 up) {
    float mu = dot(up, lens.sun.xyz);
    float3 s = (lens.sun.xyz - up * mu) * 0.75f;
    return normalize(s + up * sqrt(max(1.0f - dot(s, s), 0.05f)));
}

inline __attribute__((always_inline)) float3 glow(S2_Lens lens, float3 d, float t, float depth, float3 up, float3 day) {
    float3 light = day * exp((-lens.down.xyz) * depth);
    float3 e = max(lens.lost.xyz - lens.down.xyz * dot(d, up), lens.lost.xyz * 0.12f);
    float3 b = lens.lost.xyz * lens.tint.xyz * exp(1.25f * dot(d, up) / (1.0f + max(dot(d, up), 0.0f)));
    float g = float(0.86f);
    float k = 1.0f + g * g - 2.0f * g * dot(d, sun_under(lens, up));
    float beam = 0.78f * exp((-depth) * 0.018f) * smoothstep(0.02f, 0.3f, dot(up, lens.sun.xyz));
    return light * b * (1.0f + beam * (1.0f - g * g) / (k * sqrt(k)) * 0.24f) * (1.0f - exp((-e) * t)) / e * 0.0796f;
}

inline __attribute__((always_inline)) float3 sky_at(S2_Lens lens, texture2d<float> sky, sampler sky_sampler, float3 r, float3 up, float lod) {
    float z = dot(r, up);
    float3 h = r - up * z;
    float3 s = lens.sun.xyz - up * dot(lens.sun.xyz, up);
    float a = acos(clamp(dot(h, s) / max(length(h) * length(s), 1e-6f), -1.0f, 1.0f)) / 3.1415927f;
    return sky.sample(sky_sampler, float2(a, sqrt(asin(clamp(z, 0.0004f, 1.0f)) / 1.5707963f)), level(lod)).xyz;
}

inline __attribute__((always_inline)) float3 from_below(S2_Lens lens, S4_Light light, texture2d<float> sky, sampler sky_sampler, S4_Place place_var, float3 m, float rough) {
    float3 d = -place_var.eye;
    float3 up = place_var.up;
    float3 day = daylight(light.sun, light.sky, place_var.mu);
    float3 back = reflect(d, m);
    back = back - up * max(dot(back, up) + 0.02f, 0.0f);
    float3 deep = glow(lens, normalize(back), 1000.0f, 0.0f, up, day) * 1.15f;
    float3 side = d - up * dot(d, up);
    side = side / max(length(side), 0.0001f);
    float3 sum = float3(0.0f);
    for (int i = 0, i_end7 = 5; i < i_end7; i++) {
        float3 n = normalize(m + side * (float(i) - 2.0f) * rough * 0.8f);
        float3 r = refract(d, -n, 1.333f);
        float3 l = deep;
        if (dot(r, r) > 0.5f) {
            float ci = max(dot(d, n), 0.0f);
            float ct = dot(r, n);
            float a = (1.333f * ci - ct) / (1.333f * ci + ct);
            float b = (1.333f * ct - ci) / (1.333f * ct + ci);
            float cs = max(dot(r, lens.sun.xyz), 0.0f);
            float3 above = sky_at(lens, sky, sky_sampler, r, up, 1.0f) + light.sun * 0.3183f * (powr(cs, 900.0f) * 60.0f + powr(cs, 60.0f) * 2.6f + powr(cs, 8.0f) * 0.3f);
            l = mix(above * 1.07f, deep, clamp(0.5f * (a * a + b * b), 0.0f, 1.0f));
        }
        sum = sum + l * 0.2f;
    }
    return sum * exp((-lens.lost.xyz) * place_var.dist) + glow(lens, d, place_var.dist, lens.down.w, up, day);
}

inline __attribute__((always_inline)) S4_Foam foam_at(texture2d<float> picture, sampler picture_sampler, float2 p, float2 dx, float2 dy, float2 shift, float2 shift_dx, float2 shift_dy) {
    return S4_Foam{picture.sample(picture_sampler, p / 3.0f + shift, gradient2d(dx / 3.0f + shift_dx, dy / 3.0f + shift_dy)).x, picture.sample(picture_sampler, p.yx / 12.0f + 0.3f, gradient2d(dx.yx / 12.0f, dy.yx / 12.0f)).x, picture.sample(picture_sampler, p / 0.75f, gradient2d(dx / 0.75f, dy / 0.75f)).y};
}

inline __attribute__((always_inline)) float2 covered(S4_Foam f, float much, float pixel) {
    float near = smoothstep(0.02f, 0.004f, pixel);
    float w = mix(f.wide * 0.62f + f.middle * 0.38f, f.wide * 0.5f + f.middle * 0.3f + f.fine * 0.28f, near);
    float c = smoothstep(0.95f - much, 1.25f - much * 0.85f, w + 0.1f) * smoothstep(0.0f, 0.12f, much);
    return float2(mix(c, much * much * 0.8f * (0.45f + f.middle), smoothstep(0.6f, 3.0f, pixel)), mix(0.85f, 0.58f + 0.45f * w * w + 0.2f * f.middle * f.fine + 0.12f * f.wide, smoothstep(0.15f, 0.03f, pixel)));
}

inline __attribute__((always_inline)) float3 bed_light(float3 rgb, float3 light, bool toned) {
    {
        return rgb / 3.14159f * light;
    }
}

inline __attribute__((always_inline)) float4 finished(S4_Seen seen, float3 water, float3 beach_var) {
    float4 run = float4(beach_var * seen.beach.w, seen.beach.w) * seen.fade;
    return mix(float4(water * seen.light.w, seen.light.w), run, seen.share);
}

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

inline __attribute__((always_inline)) float3 kept(Air air, float3 light) {
    return encode(tone(light, air.sky.w > 0.5f));
}

inline __attribute__((always_inline)) float3 through(Air air, float3 light, float metres) {
    float k = exp((-metres) * air.fog.w);
    return light * k + decode(air.fog.xyz) * (1.0f - k);
}

inline __attribute__((always_inline)) float reach_buf0_res(constant float4* waves, float slope, float surf_var) {
    return surf_var * waves[2].x * clamp(4.5f * slope, 0.08f, 0.42f) * smoothstep(0.6f, 0.3f, slope);
}

inline __attribute__((always_inline)) float2 place_buf1(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

inline __attribute__((always_inline)) float2 sheet_uv_buf2(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float caustic_buf3(constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float dw, float foot) {
    float bend = 0.25f * min(dw, 40.0f) * waves[2].x;
    float wide = max(foot, dw * 0.03f);
    float2 lod = float2(log2(max(wide * waves[5].z, 1.0f)), log2(max(wide * waves[6].z, 1.0f)));
    float2 c = q;
    for (int pass = 0, pass_end8 = 3; pass < pass_end8; pass++) {
        c = q + bend * (slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, 2), uint(2), level(lod.x)).xy + slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, 3), uint(3), level(lod.y)).xy);
    }
    float2 east = float2(1.0f, 0.0f);
    float2 north = float2(0.0f, 1.0f);
    for (int band = 2, band_end9 = 4; band < band_end9; band++) {
        float l = select(lod.y, lod.x, band == 2);
        float e = select(9.31f, 58.7f, band == 2) / 170.0f * exp2(l);
        float2 at = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, band), uint(band), level(l)).xy;
        float2 b = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c + float2(e, 0.0f), band), uint(band), level(l)).xy;
        float2 d = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c + float2(0.0f, e), band), uint(band), level(l)).xy;
        east = east - (b - at) * (bend / e);
        north = north - (d - at) * (bend / e);
    }
    return 0.42f + 0.62f * min(1.0f / (max(foot * 2.0f, 0.0f) + abs(east.x * north.y - east.y * north.x) + 0.13f), 4.0f);
}

inline __attribute__((always_inline)) float4 beach_buf4(S2_Lens lens, constant float4* waves, S4_Light light, texture2d<float> sky, sampler sky_sampler, S4_Foam bubbles, float2 slope, float4 film, float pixel, float3 eye, float3 up, float mu) {
    float shines = smoothstep(-0.02f, 0.02f, mu);
    float3 n = normalize(up - waves[0].xyz * slope.x - waves[1].xyz * slope.y);
    float3 ambient = light.sky + light.lamp;
    float nv = clamp(dot(n, eye), 0.004f, 1.0f);
    float mirror = (0.02f + 0.98f * powr(1.0f - nv, 5.0f)) * film.w;
    float3 r = reflect(-eye, n);
    r = normalize(r + up * max(0.0f, 0.01f - dot(r, up)) * 1.4f);
    float3 half_ = normalize(eye + lens.sun.xyz);
    float ch = max(dot(n, half_), 0.001f);
    float c2 = ch * ch;
    float a2 = mix(0.03f, 0.006f, film.w);
    float spread = exp((-(1.0f - c2)) / (c2 * a2)) / (3.14159f * a2 * c2 * c2);
    float glint = min(spread * (0.02f + 0.98f * powr(1.0f - max(dot(eye, half_), 0.0f), 5.0f)) / (4.0f * max(nv, 0.1f) * max(mu, 0.1f)) * max(dot(n, lens.sun.xyz), 0.0f), 6.0f);
    float3 shine = sky_at(lens, sky, sky_sampler, r, up, 1.5f) * mirror + light.sun * glint * shines * film.w;
    float much = min(film.y, 1.0f);
    float c = float(0.0f);
    float thick = float(0.8f);
    if (much > 0.004f) {
        float2 foam = covered(bubbles, much, pixel);
        c = foam.x * 0.94f;
        thick = foam.y;
    }
    float3 white = float3(0.62f, 0.64f, 0.65f) * thick * (light.sun * max(mu * 0.72f + 0.28f, 0.0f) * shines + ambient) / 3.14159f;
    float3 silt = float3(0.2f, 0.2f, 0.16f) * (light.sun * max(mu, 0.0f) + ambient) / 3.14159f;
    float mud = 1.0f - exp((-film.x) * 6.0f);
    float dark = 1.0f - 0.42f * film.z;
    float a = 1.0f - dark * (1.0f - mud) * (1.0f - min(mirror, 1.0f)) * (1.0f - c);
    if (a <= 0.002f) {
        return float4(0.0f);
    }
    return float4(((silt * mud * (1.0f - mirror) + shine) * (1.0f - c) + white * c) / a, a);
}

inline __attribute__((always_inline)) float4 level_at_buf5(constant float4* levels, texture2d<float> bed, float2 q, int l) {
    float2 u = q / (2.0f * exp2(float(2 * l))) + levels[l].xy;
    float2 f = floor(u);
    int2 i = int2(int2(f)) + int2(int2(levels[l].zw)) + 128;
    float2 w = u - f;
    float4 near = mix(cell(bed, i.x, i.y, l), cell(bed, i.x + 1, i.y, l), w.x);
    float4 far_var = mix(cell(bed, i.x, i.y + 1, l), cell(bed, i.x + 1, i.y + 1, l), w.x);
    return mix(near, far_var, w.y);
}

inline __attribute__((always_inline)) float4 both_buf6(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    int l = int(floor(level_));
    float t = smoothstep(0.65f, 1.0f, level_ - float(l));
    float4 h = level_at_buf5(levels, bed, q, l);
    if ((t > 0.0f) && (l < 5)) {
        return mix(h, level_at_buf5(levels, bed, q, l + 1), t);
    }
    return h;
}

inline __attribute__((always_inline)) float2 open_buf7(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise) {
    float4 o = both_buf6(levels, bed, q, level_);
    return float2(o.y, smoothstep(0.35f, 0.8f, o.y) * smoothstep(-0.7f, 0.5f, (-dot(rise, o.zw)) / (length(rise) + 0.004f)));
}

inline __attribute__((always_inline)) float2 beach_open_buf8(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise, float h) {
    float b = max(length(rise), 0.03f);
    float far_var = clamp(h, 0.0f, 2.0f) / b + 6.0f;
    float2 a = (-rise) / b;
    float2 s = float2(-a.y, a.x);
    float2 o = float2(0.0f);
    for (int i = 0, i_end10 = 5; i < i_end10; i++) {
        float k = float(i) - 2.0f;
        o = o + open_buf7(levels, bed, q + (a * (1.0f - 0.09f * k * k) + s * k * 0.45f) * far_var * (1.0f + 0.2f * abs(k)), level_, rise);
    }
    return o * 0.2f;
}

inline __attribute__((always_inline)) float sea_waves_noise_buf9(constant float4* waves, float2 q, int which, float2 wide, float t, uint seed) {
    return noise(int3(int2(int2(waves[21 + which].xy)), 0), float3(waves[13 + which].xy + q / wide, t), seed);
}

inline __attribute__((always_inline)) S5_Swash swash_buf10(constant float4* waves, float2 q, float z, float2 rise, float surf_var, float pixel) {
    float b = length(rise);
    float mean = reach_buf0_res(waves, b, surf_var);
    if ((mean < 0.004f) || (z > mean * 2.2f)) {
        return S5_Swash{float4(0.0f), float2(0.0f)};
    }
    float n = sea_waves_noise_buf9(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf9(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = waves[0].w / 8.98246f + n * 0.55f;
    float near = smoothstep(2.0f, 0.5f, pixel);
    float set = clamp(0.85f + 0.55f * sea_waves_noise_buf9(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.3f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.35f, 1.45f);
    if (near > 0.0f) {
)"
R"(        phase += 0.05f * near * sea_waves_noise_buf9(waves, q, 6, float2(12.0f), phase * 0.3f, 415u);
        set *= 1.0f + near * (0.2f * sea_waves_noise_buf9(waves, q, 6, float2(12.0f), phase * 0.4f, 416u) + 0.13f * sea_waves_noise_buf9(waves, q, 7, float2(6.0f), phase * 0.6f, 417u));
    }
    float u = fract(phase);
    float x = powr(min(u / 0.93f, 1.0f), 0.65f);
    float way_var = 4.0f * x * (1.0f - x);
    float up = smoothstep(0.0f, 0.05f, u) * (1.0f - smoothstep(0.22f, 0.42f, u));
    float top = mean * set * (way_var * 1.06f - 0.06f);
    float s = (top - z) / max(b, 0.02f);
    float wall = max(pixel * 0.7f, 0.03f);
    float share = smoothstep(-wall, wall, s);
    float film = max(top - z, 0.0f) * mix(0.22f, 0.5f, up);
    float foam = share * (mix(0.42f, 1.05f, up) * exp((-max(s, 0.0f)) / mix(0.22f, 1.1f, up)) + mix(0.16f, 0.62f, up) * (1.0f - 0.45f * u) * exp((-max(s, 0.0f)) / 7.0f));
    float edge = mean * (1.28f + 0.18f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), 0.5f, 418u));
    float wet = smoothstep(edge * 1.12f, edge * 0.9f, z);
    return S5_Swash{float4(film, foam, max(wet, share), max(share, wet * mix(0.8f, 0.3f, up) * exp((-2.5f) * max(z - max(top, 0.0f), 0.0f) / mean))), rise / max(b, 0.001f) * (mean / max(b, 0.05f) * way_var)};
}

inline __attribute__((always_inline)) float height_buf11_res(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    return both_buf6(levels, bed, q, level_).x;
}

inline __attribute__((always_inline)) float3 soft_buf12_res(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    float e = exp2(2.0f * floor(level_));
    float a = height_buf11_res(levels, bed, q + float2(-e, -e), level_);
    float b = height_buf11_res(levels, bed, q + float2(e, -e), level_);
    float c = height_buf11_res(levels, bed, q + float2(-e, e), level_);
    float d = height_buf11_res(levels, bed, q + float2(e, e), level_);
    return float3((a + b + c + d) * 0.25f, (b + d - a - c) / (4.0f * e), (c + d - a - b) / (4.0f * e));
}

inline __attribute__((always_inline)) float4 front_buf13(constant float4* waves, float2 q, float soft_var, float wide) {
    float share = smoothstep(8.0f, 3.0f, soft_var) * smoothstep(-0.35f, 0.05f, soft_var) * waves[2].x;
    if (share <= 0.0f) {
        return float4(0.0f);
    }
    float n = sea_waves_noise_buf9(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf9(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = (waves[0].w + 2.0f * sqrt(max(soft_var, 0.0f) / waves[1].w) / waves[2].z) / 8.98246f + n * 0.55f;
    float u = fract(phase);
    float low = max(soft_var, 0.0f);
    float set = clamp(0.8f + 1.15f * sea_waves_noise_buf9(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.6f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.06f, 1.4f);
    float high = min(0.42f * low + 0.1f, 0.8f) * set * share;
    float face = smoothstep(1.0f - wide, 1.0f, u);
    float back = exp((-u) * 4.6f);
    float breaks = smoothstep(2.3f, 1.0f, low) * smoothstep(0.2f, 0.6f, set);
    float e = clamp((u - 1.0f + wide) / wide, 0.0f, 1.0f);
    float grow = float(0.0f);
    if (soft_var > 0.02f) {
        grow = high * (6.0f * e * (1.0f - e) / wide - 4.6f * back) / (sqrt(waves[1].w * soft_var) * waves[2].z * 8.98246f);
    }
    float wash = smoothstep(0.55f, 0.12f, soft_var) * (0.3f + 0.62f * exp((-u) * 2.6f));
    return float4(high * (face + back - 0.22f), share * max(breaks * min(set * 1.25f, 1.2f) * (max(face * face, exp((-u) * 6.5f)) + 0.05f), wash * 1.1f), share * max(breaks, wash * 8.0f), grow);
}

inline __attribute__((always_inline)) float4 surf_buf14(constant float4* waves, float2 q, float soft_var) {
    return front_buf13(waves, q, soft_var, 0.12f);
}

inline __attribute__((always_inline)) float shoal_buf15(constant float4* waves, int band, float d, float open_var) {
    return (1.0f - exp((-max(d, 0.0f)) / waves[3 + band].w)) * select(open_var, mix(0.4f, 1.0f, open_var), band > 2);
}

inline __attribute__((always_inline)) float gust_buf16(constant float4* waves, float2 q, float pixel) {
    float a = smoothstep(400.0f, 130.0f, pixel);
    float b = smoothstep(90.0f, 30.0f, pixel);
    float g = float(0.0f);
    if (a > 0.0f) {
        g += 0.3f * a * sea_waves_noise_buf9(waves, q, 0, float2(1900.0f, 900.0f), waves[0].w * 0.004f, 401u);
    }
    if (b > 0.0f) {
        g += 0.35f * b * sea_waves_noise_buf9(waves, q, 1, float2(430.0f, 270.0f), waves[0].w * 0.012f, 402u);
    }
    return clamp(1.0f + g, 0.5f, 1.5f);
}

inline __attribute__((always_inline)) S5_Slope sloped_buf17(constant float4* waves, texture2d_array<float> moves, sampler moves_sampler, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float d, float pixel, float open_var) {
    float2 s = float2(0.0f);
    float2 v = float2(waves[2].y);
    float foam = float(0.0f);
    float g = gust_buf16(waves, q, pixel);
    for (int band = 0, band_end11 = 5; band < band_end11; band++) {
        float a = shoal_buf15(waves, band, d, open_var) * select(1.0f, g, band > 2);
        float2 u = sheet_uv_buf2(waves, q, band);
        float mean = smoothstep(24.0f, 64.0f, pixel * waves[3 + band].z);
        float4 t = mix(slopes.sample(slopes_sampler, u, uint(band)), float4(0.0f, 0.0f, slopes.sample(slopes_sampler, float2(0.5f), uint(band), level(16.0f)).zw), mean);
        s = s + t.xy * a;
        v = v + max(t.zw - t.xy * t.xy, float2(0.0f)) * a * a;
        if (band < 3) {
            foam += mix(moves.sample(moves_sampler, u, uint(band)).w, moves.sample(moves_sampler, float2(0.5f), uint(band), level(16.0f)).w, mean) * a * a * g;
        }
    }
    return S5_Slope{s * waves[2].x, v * waves[2].x + 2e-5f, foam};
}

inline __attribute__((always_inline)) S4_Seen surface_buf18(S2_Lens lens, constant float4* waves, constant float4* levels, texture2d_array<float> moves, sampler moves_sampler, texture2d_array<float> slopes, sampler slopes_sampler, texture2d<float> bed, texture2d<float> sky, sampler sky_sampler, texture2d<float> bubbles, sampler bubbles_sampler, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, texture2d<float> marks, sampler marks_sampler, S4_Corner corner_var, S4_Place place_var, S4_Light light, bool toned) {
    float3 eye = place_var.eye;
    float3 up = place_var.up;
    float2 uv = place_var.uv;
    float dist = place_var.dist;
    float mu = place_var.mu;
    float pixel = dist * lens.b.w;
    float2 q = place_buf1(waves, place_var.still);
    bool below = lens.lost.w > 0.5f;
    bool has_sheet = lens.more.x > 0.0f;
    S4_Shore coast = shore(lens, depth, sheet, sheet_sampler, place_var);
    float4 ground = coast.sheet;
    float nu = max(dot(up, eye), 0.002f);
    float far_var = float(0.0f);
    if (has_sheet) {
        float high = smoothstep(0.12f, 0.35f, dot(up, eye)) * smoothstep(80.0f, 300.0f, dist);
        if (coast.none) {
            high = 0.0f;
        }
        far_var = max(max(smoothstep(4000.0f, 8000.0f, dist), 1.0f - lens.more.z), high);
    }
    if (lens.rows.y > 0.5f) {
        far_var = 1.0f;
    }
    float deep = float(4000.0f);
    float soft_var = float(4000.0f);
    float2 rise = float2(0.0f);
    float2 open_var = float2(1.0f);
    float level_ = level_of(q, pixel);
    float smooth = min(max(level_, 0.5f) + 1.0f, 5.0f);
    if (far_var < 1.0f) {
        deep = -height_buf11_res(levels, bed, q, level_);
        if ((deep < 20.0f) && (dist < 4000.0f)) {
            float3 b = soft_buf12_res(levels, bed, q, smooth);
            soft_var = -b.x;
            rise = b.yz;
        }
    }
    if (((lens.rows.y <= 0.5f) && (lens.more.z > 0.0f)) && (dist < 20000.0f)) {
        float2 way_var = float2(0.0f);
        if (dist < 4000.0f) {
            way_var = soft_buf12_res(levels, bed, q, smooth).yz;
        }
        open_var = mix(open_buf7(levels, bed, q, level_, way_var), float2(1.0f), smoothstep(10000.0f, 20000.0f, dist));
    }
    if (!has_sheet) {
        ground = float4(0.32f, 0.27f, 0.19f, -deep);
    }
    if (far_var > 0.0f) {
        deep = mix(deep, -ground.w, far_var);
        float2 z = 3.5f / float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
        float around = float(0.0f);
        for (int i = 0, i_end12 = 4; i < i_end12; i++) {
            float2 to = float2(select(-1.0f, 1.0f, i < 2), select(-1.0f, 1.0f, (i & 1) == 0));
            around += shore_far(lens, depth, sheet, sheet_sampler, uv + z * to, -eye, dist);
        }
        soft_var = mix(soft_var, (-0.25f) * around, far_var);
    }
    float4 mark = float4(0.0f, 0.0f, 0.0f, 1.0f);
    if (lens.more.y > 0.0f) {
        mark = marks.sample(marks_sampler, uv, level(0.0f));
    }
    float still = 1.0f - smoothstep(0.0f, 0.35f, mark.x);
    S5_Slope slope = sloped_buf17(waves, moves, moves_sampler, slopes, slopes_sampler, q, max(deep, 60.0f * smoothstep(20.0f, 200.0f, pixel) + 0.02f), pixel, open_var.x);
    float4 surf_var = surf_buf14(waves, q, soft_var) * open_var.y;
    float2 lean_in = clamp(rise * surf_var.w, float2(-0.7f), float2(0.7f)) * smoothstep(3.0f, 0.6f, pixel) * (1.0f - far_var);
    float2 bent = (slope.seen - lean_in) * still;
    float2 rough = slope.rough * still;
    float fall = max(fwidth(deep), fwidth(soft_var));
    float calm = still * mix(1.0f, smoothstep(1.2f, 0.5f, fall * nu / pixel), far_var);
    float face = 0.12f * 8.98f * sqrt(waves[1].w * max(soft_var, 0.02f)) * max(nu, 0.05f) / pixel;
    float foam = (slope.foam + mix(0.1f * surf_var.z, surf_var.y, smoothstep(0.5f, 2.0f, face)) * smoothstep(6.0f, 1.5f, pixel)) * calm;
    float3 m = normalize(up - waves[0].xyz * bent.x - waves[1].xyz * bent.y);
    float behind = ground_far(lens, depth, uv, -eye);
    float3 ground_at = (-eye) * behind;
    float3 wall = cross(dfdx(ground_at), dfdy(ground_at));
    float gentle = smoothstep(0.72f, 0.88f, abs(dot(wall, up)) / max(length(wall), 1e-12f));
    float2 sand_at = place_buf1(waves, ground_at);
    float2 sand_dx = dfdx(sand_at);
    float2 sand_dy = dfdy(sand_at);
    float2 q_dx = dfdx(q);
    float2 q_dy = dfdy(q);
    float2 bent_dx = dfdx(bent) * 0.03f;
    float2 bent_dy = dfdy(bent) * 0.03f;
    float shore_width = fwidth(coast.height);
    float gap = behind - dist;
    float gap_width = fwidth(gap);
    float swell = dot(place_var.at - place_var.still, up);
    float d1 = max(deep, 0.0f);
    float3 down = refract(-eye, m, 0.75f);
    float steep = max(-dot(down, up), 0.25f);
    float4 bed_there = ground;
    if (((dist < 2600.0f) && has_sheet) && (!below)) {
        float2 u = seen_at(lens, place_var.at + down * min(max(d1 + swell, 0.0f) / steep, 60.0f));
        float2 e = min(u, 1.0f - u);
        float2 there = mix(uv, clamp(rows(lens, u), float2(0.002f), float2(0.998f)), smoothstep(0.002f, 0.05f, min(e.x, e.y)));
        bed_there = sheet_at(lens, sheet, sheet_sampler, there);
        if (bed_there.w > swell) {
            bed_there = ground;
        }
    }
    float bed_depth = max(swell - bed_there.w, 0.0f);
    float bed_way = bed_depth / steep;
    float2 bed_at = place_buf1(waves, place_var.at + down * bed_way);
    float2 bed_step = fwidth(bed_at);
    if (below) {
        return S4_Seen{float4(from_below(lens, light, sky, sky_sampler, place_var, m, sqrt((rough.x + rough.y) * 0.5f) + 0.01f), 1.0f), float4(0.0f), 0.0f, 0.0f, m, 0.0f, 0.0f};
    }
    float share = float(0.0f);
    float fade = float(0.0f);
    float4 film = float4(0.0f);
    float wet = place_var.wet;
    if ((((has_sheet && (lens.more.z > 0.0f)) && (!coast.none)) && (corner_var.beach.x > 0.0f)) && (coast.height > (-0.17f))) {
        float2 g = sand_at;
        float wide = behind * lens.b.w;
        float l = level_of(g, wide);
        float2 slant = soft_buf12_res(levels, bed, g, min(max(l, 0.5f) + 1.0f, 5.0f)).yz;
        float h = mix(coast.height, height_buf11_res(levels, bed, g, l), 0.8f);
)"
R"(        S5_Swash swash_var = swash_buf10(waves, g, h, slant, beach_open_buf8(levels, bed, g, l, slant, h).y, wide);
        share = smoothstep(-0.17f, 0.03f, coast.height) * smoothstep(0.0f, 0.3f, corner_var.beach.x);
        float edge = max(length(slant) * wide * 2.0f, 0.004f);
        wet *= 1.0f - share * smoothstep(-edge, edge, coast.height - corner_var.beach.y);
        share *= corner_var.beach.z;
        if (share > 0.0f) {
            S4_Foam picture = foam_at(bubbles, bubbles_sampler, g - swash_var.slip + waves[19].xy * 12.0f, sand_dx, sand_dy, float2(0.0f), float2(0.0f), float2(0.0f));
            film = beach_buf4(lens, waves, light, sky, sky_sampler, picture, slant + bent * 0.12f * min(swash_var.film.x * 12.0f, 1.0f), swash_var.film, wide, eye, up, mu);
        }
        fade = smoothstep(8.5f, 5.0f, place_var.mesh_ * place_var.mesh_ * lens.b.w / max(lens.up.w, 0.3f)) * gentle;
    }
    if (share >= 1.0f) {
        return S4_Seen{float4(0.0f), film, 1.0f, fade, m, 0.0f, dist};
    }
    float cover = float(1.0f);
    if (has_sheet) {
        float w = clamp(shore_width * 0.6f, 0.02f, 30.0f);
        float edge = coast.height;
        if (dist > 30000.0f) {
            float2 z = 1.2f / float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
            for (int i = 0, i_end13 = 4; i < i_end13; i++) {
                float e = shore_at(lens, sheet, uv + z * float2(select(-1.0f, 1.0f, i < 2), select(-1.0f, 1.0f, (i & 1) == 0)));
                if (e > (-60.5f)) {
                    edge = min(edge, e);
                }
            }
            w = clamp(w, 0.02f, 8.0f);
        }
        cover = mix(1.0f, smoothstep(w, -w, edge), smoothstep(500.0f, 2600.0f, dist));
        if (((dist < 500.0f) && (!coast.none)) && (int2(int(depth.get_width()), int(depth.get_height())).x >= int(lens.size_.x * 0.9f))) {
            float g = min(gap_width, pixel / max(dot(up, eye), 0.002f));
            cover *= mix(smoothstep(0.0f, max(g, 0.0001f), gap), 1.0f, smoothstep(300.0f, 500.0f, dist));
        }
        cover *= wet;
        if (cover <= 0.0f) {
            return S4_Seen{float4(0.0f), film, share, fade, m, 0.0f, dist};
        }
    }
    float spread = rough.x + rough.y + 1e-5f;
    float sg = sqrt(spread * 0.5f);
    float3 sun = light.sun;
    float3 ambient = light.sky + light.lamp;
    float shines = smoothstep(-0.02f, 0.02f, mu);
    float mv = dot(m, eye);
    float3 level_eye = eye - up * dot(eye, up);
    level_eye = level_eye / max(length(level_eye), 0.0001f);
    float3 w = normalize(m + level_eye * (spread * 0.5f / (max(mv, 0.0f) + sg * 0.8f + 0.0001f) + max(0.01f - mv, 0.0f) * 1.1f));
    float nv = clamp(dot(w, eye), 0.004f, 1.0f);
    float mirror = 0.02f + 0.98f * powr(1.0f - nv, 5.0f * exp((-2.69f) * sg)) / (1.0f + 22.7f * powr(sg, 1.5f));
    float3 r = reflect(-eye, w);
    r = normalize(r + up * max(0.0f, 0.01f - dot(r, up)) * 1.4f);
    float3 mirrored = sky_at(lens, sky, sky_sampler, r, up, clamp(log2(1.0f + sg * 28.0f), 0.0f, 4.0f));
    float a2 = spread + 3e-5f;
    float3 half_ = normalize(eye + lens.sun.xyz);
    float ch = max(dot(m, half_), 0.001f);
    float c2 = ch * ch;
    float lobe = exp((-(1.0f - c2)) / (c2 * a2)) / (3.14159f * a2 * c2 * c2);
    float ns = dot(m, lens.sun.xyz);
    float part = 0.02f + 0.98f * powr(1.0f - max(dot(eye, half_), 0.0f), 5.0f);
    float3 glitter = sun * min(part * lobe * step(0.0f, ns + sg * 2.0f) / (4.0f * max(nu, sg * 0.75f) * max(mu, sg * 0.75f) + 0.004f) * max(max(ns, 0.0f), sg * 0.35f), 24.0f) * shines;
    float3 day = sun * max(mu, 0.0f) * 0.95f + ambient;
    float3 k = float3(0.34f, 0.055f, 0.022f);
    float3 deep_colour = float3(0.0028f, 0.0125f, 0.0245f) * mix(float3(1.0f), float3(1.5f, 1.6f, 0.95f), smoothstep(120.0f, 8.0f, deep));
    float clear = float(1.0f);
    float crest = clamp((swell + 0.25f) * 1.1f, 0.0f, 1.6f) * waves[2].x;
    float3 thin = float3(0.004f, 0.034f, 0.026f) * crest * (powr(max(dot(-eye, normalize(lens.sun.xyz - up * mu + 0.0001f)), 0.0f), 3.0f) * 1.1f + 0.12f) * (1.0f - 0.6f * nv) * clear;
    float3 body = (deep_colour + float3(0.02f, 0.075f, 0.07f) * clamp(foam, 0.0f, 1.0f) * 0.45f) / 3.14159f * day + thin * (sun + ambient) / 3.14159f;
    float3 water = body;
    float skin = float(1.0f);
    if (((((lens.more.y > 0.0f) && (dist < 6000.0f)) && (ground.w > (-3000.0f))) && (ground.w < 4.0f)) && (mark.w < 0.5f)) {
        float3 to = refract(-eye, normalize(mix(m, up, mix(0.6f, 1.0f, smoothstep(20.0f, 400.0f, dist)))), 0.75f);
        float t = float(0.12f);
        float was = float(0.0f);
        float hit = float(-1.0f);
        float edge = float(1.0f);
        float4 s = float4(0.0f);
        int i = 0;
        while (i < 20) {
            float3 b = place_var.at + to * t;
            float2 u1 = seen_at(lens, b);
            if ((((u1.x < 0.0f) || (u1.y < 0.0f)) || (u1.x > 1.0f)) || (u1.y > 1.0f)) {
                break;
            }
            float2 u2 = rows(lens, u1);
            bool within = (marks.sample(marks_sampler, u2, level(0.0f)).w < 0.5f) && (length(b) > ground_far(lens, depth, u2, normalize(b)));
            if (within) {
                s = sheet_at(lens, sheet, sheet_sampler, u2);
                hit = t;
                edge = min(min(u1.x, 1.0f - u1.x), min(u1.y, 1.0f - u1.y));
            }
            if ((i > 13) || (within && (i < 13))) {
                i = max(i, 13);
                if (within) {
                    t = (was + t) * 0.5f;
                } else {
                    was = t;
                    if (hit > 0.0f) {
                        t = (t + hit) * 0.5f;
                    }
                }
                if (hit < 0.0f) {
                    break;
                }
            } else {
                was = t;
                t *= 1.65f;
                if (t > 70.0f) {
                    break;
                }
            }
            i += 1;
        }
        float back = clamp(ground_far(lens, depth, uv, normalize(place_var.at)) - dist, 0.05f, 70.0f);
        float sure = float(0.0f);
        if (hit > 0.0f) {
            sure = smoothstep(0.0f, 0.08f, edge);
        }
        s = mix(ground, s, sure);
        hit = mix(back, hit, sure);
        float dv = max(swell - max(s.w, -80.0f), 0.0f);
        water = bed_light(s.xyz, day, toned) * 0.8f * exp((-(k + float3(0.0f, 0.006f, 0.016f))) * (dv * 1.1f + hit) - 0.02f * hit) * smoothstep(60.0f, 8.0f, hit) + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * max(dv, hit * 0.5f)));
    } else if ((deep < 90.0f) || (ground.w > (-90.0f))) {
        float3 lit = float3(0.32f, 0.27f, 0.19f) / 3.14159f * day;
        if (ground.w >= (-3000.0f)) {
            lit = bed_light(ground.xyz, day, toned);
        }
        water = lit * exp((-k) * 2.1f * d1) + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * d1));
        float near = smoothstep(2600.0f, 1200.0f, dist) * lens.more.x;
        if (near > 0.0f) {
            float dv = bed_depth;
            if (bed_there.w < (-3000.0f)) {
                near = 0.0f;
            }
            float dm = max(d1 + swell, 0.0f);
            near *= smoothstep(3.0f, 1.6f, dv / (dm + 0.4f)) * max(smoothstep(0.02f, 0.2f, dv / (dm + 0.05f)), smoothstep(0.6f, 0.2f, dm));
            float foot = clamp(max(bed_step.x, bed_step.y) * 0.7f, (dist + bed_way) * lens.b.w * 0.5f / max(nu, 0.08f), 1.0f);
            float net = float(1.0f);
            if ((dv > 0.02f) && (foot < 0.35f)) {
                float gathered = caustic_buf3(waves, slopes, slopes_sampler, bed_at + place_buf1(waves, lens.sun.xyz) * dv * 0.75f, dv, foot);
                net = mix(1.0f, gathered, smoothstep(0.35f, 0.06f, foot) * smoothstep(0.0f, 0.25f, dv) * exp((-dv) * 0.06f) * smoothstep(0.02f, 0.2f, mu));
            }
            skin = mix(1.0f, smoothstep(0.0f, 0.03f + pixel * 0.5f, dv), near);
            foam += smoothstep(0.1f, 0.015f, dv) * surf_var.z * 0.55f * near * (1.0f - smoothstep(0.45f, 0.25f, deep) * smoothstep(0.01f, 0.05f, reach_buf0_res(waves, length(rise), open_var.y)));
            float3 bed_seen = bed_light(bed_there.xyz, day, toned) * net * mix(1.0f, 0.62f, smoothstep(0.0f, 0.05f, dv)) * exp((-k) * dv * 1.1f - (k + 0.02f) * bed_way);
            water = mix(water, bed_seen + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * dv)), near);
        }
    }
    float3 l = water * (1.0f - mirror) + (mirrored * mirror + glitter) * mix(0.35f, 1.0f, skin);
    float much = min(max(foam, 0.0f), mix(0.86f, 1.0f, smoothstep(0.01f, 0.2f, pixel)));
    if (much > 0.004f) {
        float2 c = covered(foam_at(bubbles, bubbles_sampler, q + waves[19].xy * 12.0f, q_dx, q_dy, bent * 0.03f, bent_dx, bent_dy), much, pixel);
        float3 n = normalize(mix(up, m, 1.3f));
        l = mix(l, float3(0.62f, 0.64f, 0.65f) * c.y * (sun * max(dot(n, lens.sun.xyz) * 0.72f + 0.28f, 0.0f) * shines + ambient) / 3.14159f, c.x * 0.94f);
    }
    l = mix(l, float3(0.62f, 0.68f, 0.72f) * day / 3.14159f, mark.x * smoothstep(0.5f, 4.0f, pixel));
    float radius = lens.a.w;
    float sag = float(0.0f);
    if (radius < 500000000.0f) {
        sag = (radius - length(lens.up.xyz * (lens.up.w + radius) + place_var.still)) / max(dot(up, eye), 0.12f) * smoothstep(20000.0f, 100000.0f, dist);
    }
    return S4_Seen{float4(l, cover), film, share, fade, m, clamp(1.0f / spread, 12.0f, 400.0f), max(dist - sag, dist * 0.5f)};
}

inline __attribute__((always_inline)) float3 ray(S2_Lens lens, float2 uv) {
    float2 s = (uv * 2.0f - 1.0f - lens.wide.zw) * lens.wide.xy;
    return normalize(lens.x.xyz * s.x + lens.y.xyz * s.y - lens.z.xyz);
}

inline __attribute__((always_inline)) float2 place_buf0(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

inline __attribute__((always_inline)) float2 sheet_uv_buf1(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float caustic_buf2(constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float dw, float foot) {
    float bend = 0.25f * min(dw, 40.0f) * waves[2].x;
    float wide = max(foot, dw * 0.03f);
    float2 lod = float2(log2(max(wide * waves[5].z, 1.0f)), log2(max(wide * waves[6].z, 1.0f)));
    float2 c = q;
    for (int pass = 0, pass_end14 = 3; pass < pass_end14; pass++) {
        c = q + bend * (slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, 2), uint(2), level(lod.x)).xy + slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, 3), uint(3), level(lod.y)).xy);
    }
    float2 east = float2(1.0f, 0.0f);
    float2 north = float2(0.0f, 1.0f);
    for (int band = 2, band_end15 = 4; band < band_end15; band++) {
        float l = select(lod.y, lod.x, band == 2);
        float e = select(9.31f, 58.7f, band == 2) / 170.0f * exp2(l);
        float2 at = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, band), uint(band), level(l)).xy;
        float2 b = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c + float2(e, 0.0f), band), uint(band), level(l)).xy;
        float2 d = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c + float2(0.0f, e), band), uint(band), level(l)).xy;
        east = east - (b - at) * (bend / e);
        north = north - (d - at) * (bend / e);
    }
    return 0.42f + 0.62f * min(1.0f / (max(foot * 2.0f, 0.0f) + abs(east.x * north.y - east.y * north.x) + 0.13f), 4.0f);
}

inline __attribute__((always_inline)) float3 left_buf3(S2_Lens lens, constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, texture2d<float> depth, float2 uv) {
    float3 d = ray(lens, uv);
    float t = min(ground_far(lens, depth, rows(lens, uv), d), 10000.0f);
    float3 p = d * t;
    float3 up = lens.up.xyz;
    float z = max(lens.down.w - dot(p, up), 0.0f);
    float foot = t * lens.b.w;
    float3 s = sun_under(lens, up);
    float3 n = cross(dfdx(p), dfdy(p));
)"
R"(    n = n * (select(1.0f, -1.0f, dot(n, d) > 0.0f) / max(length(n), 1e-9f));
    float net = float(1.0f);
    if (((z > 0.05f) && (z < 60.0f)) && (t < 200.0f)) {
        float gathered = caustic_buf2(waves, slopes, slopes_sampler, place_buf0(waves, p + s * (z / max(dot(s, up), 0.35f))), z, foot);
        net = mix(1.0f, gathered, smoothstep(0.0f, 0.4f, z) * exp((-z) * (0.03f + 0.15f * lens.lost.y)) * smoothstep(0.6f, 0.15f, foot) * smoothstep(0.02f, 0.2f, lens.sun.w) * smoothstep(-0.2f, 0.3f, dot(n, up)) * smoothstep(0.0f, 0.25f, dot(n, s)));
    }
    return exp((-lens.lost.xyz) * t - lens.down.xyz * z) * net;
}

vertex Target vs_main(uint i_in [[vertex_id]]) {
    int i = int(i_in);
    return Target{float4(float((i << 1) & 2) * 2.0f - 1.0f, float(i & 2) * 2.0f - 1.0f, 0.0f, 1.0f)};
}

inline __attribute__((always_inline)) float3 sky_way(float2 uv) {
    float turn = uv.x * 3.1415927f;
    float high = uv.y * uv.y * 1.5707963f;
    return float3(cos(high) * cos(turn), sin(high), cos(high) * sin(turn));
}

inline __attribute__((always_inline)) float3 sky_star(float mu) {
    return float3(sqrt(max(0.0f, 1.0f - mu * mu)), mu, 0.0f);
}

fragment float4 fs_main(float4 position [[position]], constant float4& at [[buffer(2)]], constant Air& air [[buffer(3)]]) {
    float3 way_var = sky_way(position.xy / at.zw);
    float c = max(dot(way_var, sky_star(at.x)), 0.0f);
    float3 low = mix(decode(air.fog.xyz), decode(air.zenith.xyz), smoothstep(0.0f, air.zenith.w, way_var.y));
    return float4(low + decode(air.glow.xyz) * (air.glow.w * 0.39f * powr(c, 52.0f)), 1.0f);
}
#else
struct S2_Lens {
    float4x4 clip;
    float4 wide;
    float4 x;
    float4 y;
    float4 z;
    float4 depth;
    float4 up;
    float4 a;
    float4 b;
    float4 sun;
    float4 grid;
    float4 size_;
    float4 down;
    float4 lost;
    float4 more;
    float4 rows;
    float4 tint;
};

struct S4_Corner {
    float4 position [[position]];
    float3 still [[user(locn0)]];
    float3 moved [[user(locn1)]];
    float3 beach [[user(locn2)]];
};

struct S4_Place {
    float3 at;
    float3 still;
    float3 eye;
    float3 up;
    float2 uv;
    float mesh_;
    float wet;
    float dist;
    float mu;
};

struct Air {
    float4 sun;
    float4 sky;
    float4 fog;
    float4 zenith;
    float4 glow;
};

struct S2_Far {
    float4 sheet;
    float shore;
};

struct S4_Shore {
    float4 sheet;
    float height;
    float3 under;
    bool none;
};

struct S5_Slope {
    float2 seen;
    float2 rough;
    float foam;
};

struct S4_Light {
    float3 sun;
    float3 sky;
    float3 lamp;
};

struct S5_Swash {
    float4 film;
    float2 slip;
};

struct S4_Foam {
    float wide;
    float middle;
    float fine;
};

struct S4_Seen {
    float4 light;
    float4 beach;
    float share;
    float fade;
    float3 normal;
    float sharp;
    float air;
};

struct Target {
    float4 position [[position]];
};

inline __attribute__((always_inline)) float level_of(float2 q, float step_) {
    float d = max(abs(q.x), abs(q.y));
    return clamp(max(log2(max(d, 1.0f) / 104.0f) * 0.5f + 1.0f, log2(max(step_, 2.0f) / 2.0f) * 0.5f), 0.0f, 5.0f);
}

inline __attribute__((always_inline)) float4 cell(texture2d<float> bed, int x, int y, int l) {
    return bed.read(uint2(int2((x & 127) + l * 128, y & 127)));
}

inline __attribute__((always_inline)) float3 three(uint h) {
    return float3(float(h & 1023u), float((h >> 10) & 1023u), float((h >> 20) & 1023u)) / 1023.0f;
}

inline __attribute__((always_inline)) uint hashed(int3 p, uint seed) {
    uint h = seed * uint(2654435761u);
    h = (h ^ uint(p.x)) * uint(2246822519u);
    h = h ^ (h >> 15);
    h = (h ^ uint(p.y)) * uint(3266489917u);
    h = h ^ (h >> 13);
    h = (h ^ uint(p.z)) * uint(668265263);
    h = h ^ (h >> 16);
    return (h * uint(374761393)) ^ (h >> 11);
}

inline __attribute__((always_inline)) float noise(int3 cell_var, float3 f, uint seed) {
    float3 whole = floor(f);
    int3 from = cell_var + int3(int3(whole));
    float3 w = f - whole;
    float3 u = w * w * w * (w * (w * 6.0f - 15.0f) + 10.0f);
    float v = float(0.0f);
    for (int k = 0, k_end1 = 8; k < k_end1; k++) {
        int3 c = int3(k & 1, (k >> 1) & 1, k >> 2);
        float3 at = float3(float3(c));
        float3 m = mix(1.0f - u, u, at);
        v += m.x * m.y * m.z * dot(three(hashed(from + c, seed)) * 2.0f - 1.0f, w - at);
    }
    return v * 1.5f;
}

inline __attribute__((always_inline)) float3 sea_space_place(float3 p) {
    return p;
}

inline __attribute__((always_inline)) float reach_buf0(constant float4* waves, float slope, float surf_var) {
    return surf_var * waves[2].x * clamp(4.5f * slope, 0.08f, 0.42f) * smoothstep(0.6f, 0.3f, slope);
}

inline __attribute__((always_inline)) float sea_waves_noise_buf1(constant float4* waves, float2 q, int which, float2 wide, float t, uint seed) {
    return noise(int3(int2(int2(waves[21 + which].xy)), 0), float3(waves[13 + which].xy + q / wide, t), seed);
}

inline __attribute__((always_inline)) float4 front_buf2(constant float4* waves, float2 q, float soft_var, float wide) {
    float share = smoothstep(8.0f, 3.0f, soft_var) * smoothstep(-0.35f, 0.05f, soft_var) * waves[2].x;
    if (share <= 0.0f) {
        return float4(0.0f);
    }
    float n = sea_waves_noise_buf1(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf1(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = (waves[0].w + 2.0f * sqrt(max(soft_var, 0.0f) / waves[1].w) / waves[2].z) / 8.98246f + n * 0.55f;
    float u = fract(phase);
    float low = max(soft_var, 0.0f);
    float set = clamp(0.8f + 1.15f * sea_waves_noise_buf1(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.6f * sea_waves_noise_buf1(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.06f, 1.4f);
    float high = min(0.42f * low + 0.1f, 0.8f) * set * share;
    float face = smoothstep(1.0f - wide, 1.0f, u);
    float back = exp((-u) * 4.6f);
    float breaks = smoothstep(2.3f, 1.0f, low) * smoothstep(0.2f, 0.6f, set);
    float e = clamp((u - 1.0f + wide) / wide, 0.0f, 1.0f);
    float grow = float(0.0f);
    if (soft_var > 0.02f) {
        grow = high * (6.0f * e * (1.0f - e) / wide - 4.6f * back) / (sqrt(waves[1].w * soft_var) * waves[2].z * 8.98246f);
    }
    float wash = smoothstep(0.55f, 0.12f, soft_var) * (0.3f + 0.62f * exp((-u) * 2.6f));
    return float4(high * (face + back - 0.22f), share * max(breaks * min(set * 1.25f, 1.2f) * (max(face * face, exp((-u) * 6.5f)) + 0.05f), wash * 1.1f), share * max(breaks, wash * 8.0f), grow);
}

inline __attribute__((always_inline)) float shoal_buf3(constant float4* waves, int band, float d, float open_var) {
    return (1.0f - exp((-max(d, 0.0f)) / waves[3 + band].w)) * select(open_var, mix(0.4f, 1.0f, open_var), band > 2);
}

inline __attribute__((always_inline)) float2 sheet_uv_buf4(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float gust_buf5(constant float4* waves, float2 q, float pixel) {
    float a = smoothstep(400.0f, 130.0f, pixel);
    float b = smoothstep(90.0f, 30.0f, pixel);
    float g = float(0.0f);
    if (a > 0.0f) {
        g += 0.3f * a * sea_waves_noise_buf1(waves, q, 0, float2(1900.0f, 900.0f), waves[0].w * 0.004f, 401u);
    }
    if (b > 0.0f) {
        g += 0.35f * b * sea_waves_noise_buf1(waves, q, 1, float2(430.0f, 270.0f), waves[0].w * 0.012f, 402u);
    }
    return clamp(1.0f + g, 0.5f, 1.5f);
}

inline __attribute__((always_inline)) float3 moved_buf6(constant float4* waves, texture2d_array<float> sheet, sampler sheet_sampler, float2 q, float d, float soft_var, float spacing, float2 open_var, float slope) {
    float3 m = float3(0.0f);
    float g = gust_buf5(waves, q, spacing);
    for (int band = 0, band_end2 = 5; band < band_end2; band++) {
        float lod = log2(max(spacing * waves[3 + band].z, 0.001f)) + 1.5f;
        if (lod <= 7.0f) {
            m = m + sheet.sample(sheet_sampler, sheet_uv_buf4(waves, q, band), uint(band), level(max(lod, 0.0f))).xyz * shoal_buf3(waves, band, d, open_var.x) * select(1.0f, g, band > 2);
        }
    }
    m = m * waves[2].x;
    if ((spacing < 8.0f) && (soft_var < 14.0f)) {
        float wide = max(0.12f, 3.0f * spacing * slope / (sqrt(waves[1].w * max(soft_var, 0.05f)) * waves[2].z * 8.98246f));
        m.z += front_buf2(waves, q, soft_var, min(wide, 0.6f)).x * open_var.y * smoothstep(8.0f, 2.5f, spacing) * smoothstep(0.9f, 0.4f, wide);
    }
    m.z = max(m.z, (-0.6f) * max(d, 0.0f));
    return m;
}

inline __attribute__((always_inline)) float4 level_at_buf7(constant float4* levels, texture2d<float> bed, float2 q, int l) {
    float2 u = q / (2.0f * exp2(float(2 * l))) + levels[l].xy;
    float2 f = floor(u);
    int2 i = int2(int2(f)) + int2(int2(levels[l].zw)) + 128;
    float2 w = u - f;
    float4 near = mix(cell(bed, i.x, i.y, l), cell(bed, i.x + 1, i.y, l), w.x);
    float4 far_var = mix(cell(bed, i.x, i.y + 1, l), cell(bed, i.x + 1, i.y + 1, l), w.x);
    return mix(near, far_var, w.y);
}

inline __attribute__((always_inline)) float4 both_buf8(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    int l = int(floor(level_));
    float t = smoothstep(0.65f, 1.0f, level_ - float(l));
    float4 h = level_at_buf7(levels, bed, q, l);
    if ((t > 0.0f) && (l < 5)) {
        return mix(h, level_at_buf7(levels, bed, q, l + 1), t);
    }
    return h;
}

inline __attribute__((always_inline)) float2 open_buf9(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise) {
    float4 o = both_buf8(levels, bed, q, level_);
    return float2(o.y, smoothstep(0.35f, 0.8f, o.y) * smoothstep(-0.7f, 0.5f, (-dot(rise, o.zw)) / (length(rise) + 0.004f)));
}

inline __attribute__((always_inline)) float2 beach_open_buf10(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise, float h) {
    float b = max(length(rise), 0.03f);
    float far_var = clamp(h, 0.0f, 2.0f) / b + 6.0f;
    float2 a = (-rise) / b;
    float2 s = float2(-a.y, a.x);
    float2 o = float2(0.0f);
    for (int i = 0, i_end3 = 5; i < i_end3; i++) {
        float k = float(i) - 2.0f;
        o = o + open_buf9(levels, bed, q + (a * (1.0f - 0.09f * k * k) + s * k * 0.45f) * far_var * (1.0f + 0.2f * abs(k)), level_, rise);
    }
    return o * 0.2f;
}

inline __attribute__((always_inline)) float height_buf11(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    return both_buf8(levels, bed, q, level_).x;
}

inline __attribute__((always_inline)) float3 soft_buf12(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    float e = exp2(2.0f * floor(level_));
    float a = height_buf11(levels, bed, q + float2(-e, -e), level_);
    float b = height_buf11(levels, bed, q + float2(e, -e), level_);
    float c = height_buf11(levels, bed, q + float2(-e, e), level_);
    float d = height_buf11(levels, bed, q + float2(e, e), level_);
    return float3((a + b + c + d) * 0.25f, (b + d - a - c) / (4.0f * e), (c + d - a - b) / (4.0f * e));
}

inline __attribute__((always_inline)) float2 place_buf13(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

inline __attribute__((always_inline)) S4_Corner corner_buf14(S2_Lens lens, constant float4* waves, constant float4* levels, texture2d_array<float> moves, sampler moves_sampler, texture2d<float> bed, int index, int instance) {
    int r = index / 33;
    int s = (index % 33) + (int(lens.grid.w) + instance) * 32;
    float arc = select(min(exp((lens.grid.y + float(r)) * lens.grid.x), lens.grid.z), 0.0f, r == 0);
    float turn = 6.2831855f * float(s) / lens.size_.z;
    float radius = lens.a.w;
    float t = arc / radius;
    float t2 = t * t;
    float along_var = select(radius * sin(t), arc * (1.0f - t2 * (1.0f - t2 * 0.05f) / 6.0f), t < 0.25f);
)"
R"(    float down = select(radius * (1.0f - cos(t)), arc * t * 0.5f * (1.0f - t2 * (1.0f - t2 / 30.0f) / 12.0f), t < 0.25f);
    float3 side = lens.a.xyz * cos(turn) + lens.b.xyz * sin(turn);
    float3 p = side * along_var - lens.up.xyz * (lens.up.w + down);
    float3 up = normalize(lens.up.xyz * (radius - down) + side * along_var);
    float l = length(p);
    float space = max(arc * lens.grid.x, 0.02f);
    float nearer = float(0.0f);
    float3 m = float3(0.0f);
    float3 beach_var = float3(0.0f, 0.0f, 1.0f);
    if ((l < 20000.0f) && (lens.more.z > 0.0f)) {
        float2 q = place_buf13(waves, p);
        float level_ = level_of(q, space);
        float d = -height_buf11(levels, bed, q, level_);
        float soft_var = float(20.0f);
        float2 rise = float2(0.0f);
        if ((d < 20.0f) && (space < 8.0f)) {
            float3 b = soft_buf12(levels, bed, q, min(level_ + 1.0f, 5.0f));
            soft_var = -b.x;
            rise = b.yz;
        }
        float2 open_var = float2(0.0f);
        if (d < 0.3f) {
            open_var = beach_open_buf10(levels, bed, q, level_, rise, -d);
        } else {
            open_var = open_buf9(levels, bed, q, level_, rise);
        }
        m = moved_buf6(waves, moves, moves_sampler, q, d, soft_var, space, open_var, length(rise)) * smoothstep(20000.0f, 8000.0f, l);
        if (((d < 0.9f) && (space < 8.0f)) && (lens.more.x > 0.0f)) {
            float b = length(rise);
            float reach_var = reach_buf0(waves, b, open_var.y);
            float top = (1.0f - lens.rows.z) * 2.6f * reach_var * smoothstep(16.0f, 9.0f, l * l * lens.b.w / max(lens.up.w, 0.3f));
            float z = -d;
            float lift = smoothstep(0.008f, 0.02f, reach_var);
            float share = smoothstep(0.02f, 0.05f, reach_var);
            beach_var = float3(0.0f, m.z * (1.0f - share), share);
            if (((lift > 0.0f) && (top > 0.01f)) && (z < top)) {
                float on = smoothstep(0.4f, 0.1f, d) * lift;
                beach_var.x = smoothstep(0.7f, 0.4f, d) + smoothstep(0.1f, -0.05f, d);
                m.x *= 1.0f - on;
                m.y *= 1.0f - on;
                float lie = z + (0.08f + space * (0.03f + 0.6f * min(b, 0.3f))) * on;
                float eye = lens.up.w - 0.03f;
                if (z < eye) {
                    lie = min(lie, mix(z, eye, 0.7f));
                }
                m.z = mix(m.z, max(m.z, lie), lift);
                nearer = lift * mix(0.5f * smoothstep(0.9f, 0.5f, d), 1.0f, on) * min(0.3f + 0.02f * l, 0.3f * l);
            }
        }
    }
    float3 moved_var = p + waves[0].xyz * m.x + waves[1].xyz * m.y + up * m.z;
    float4 at = lens.clip * float4(sea_space_place(moved_var * (1.0f - nearer / max(length(moved_var), 0.001f)) / lens.depth.w), 1.0f);
    at.z -= at.w * 8e-7f * smoothstep(800.0f, 3000.0f, l);
    at.z = min(at.z, at.w * 0.9999995f);
    return S4_Corner{at, p, moved_var, beach_var};
}

inline __attribute__((always_inline)) float back_at(texture2d<float> depth, int2 i, int2 last) {
    return 1.0f - depth.read(uint2(clamp(i, int2(0), last))).x;
}

inline __attribute__((always_inline)) float way(float d) {
    return d;
}

inline __attribute__((always_inline)) float far(S2_Lens lens, float back, float along_var) {
    if (back <= 0.0f) {
        return 1e30f;
    }
    return way(lens.depth.x / (back + lens.depth.y) / along_var) * lens.depth.w;
}

inline __attribute__((always_inline)) float along(S2_Lens lens, float3 d) {
    return max(-dot(d, lens.z.xyz), 0.0001f);
}

inline __attribute__((always_inline)) float ground_far(S2_Lens lens, texture2d<float> depth, float2 uv, float3 d) {
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    float2 at = uv * float2(float2(z)) - 0.5f;
    float2 f = floor(at);
    float2 q = at - f;
    int2 i = int2(int2(f));
    float4 h = float4(back_at(depth, i, z - 1), back_at(depth, i + int2(1, 0), z - 1), back_at(depth, i + int2(0, 1), z - 1), back_at(depth, i + int2(1, 1), z - 1));
    float low = min(min(h.x, h.y), min(h.z, h.w));
    float high = max(max(h.x, h.y), max(h.z, h.w));
    float b = mix(mix(h.x, h.y, q.x), mix(h.z, h.w, q.x), q.y);
    if (high > low * 1.15f) {
        b = select(select(h.w, h.z, q.x < 0.5f), select(h.y, h.x, q.x < 0.5f), q.y < 0.5f);
    }
    return far(lens, b, along(lens, d));
}

inline __attribute__((always_inline)) S4_Place under(S2_Lens lens, S4_Corner corner_var, texture2d<float> depth) {
    float3 up = normalize(lens.up.xyz * (lens.up.w + lens.a.w) + corner_var.still);
    float3 eye = -normalize(corner_var.moved);
    float2 uv = corner_var.position.xy / lens.size_.xy;
    float mesh_ = length(corner_var.moved);
    float flat = dot(up, eye);
    float sea = max(lens.up.w - corner_var.beach.y, 0.01f) / max(flat, 0.002f);
    float bank = ground_far(lens, depth, uv, -eye);
    float over = sea - bank;
    float w = clamp(fwidth(over), 0.002f, 1.0f);
    float3 at = corner_var.moved;
    float3 still = corner_var.still;
    float wet = float(1.0f);
    if ((corner_var.beach.x > 0.0f) && (lens.lost.w < 0.5f)) {
        float s = smoothstep(1.0f, 1.9f, corner_var.beach.x);
        float t = min(sea, bank);
        wet = 1.0f - s * smoothstep(-w, w, select(over, 1000.0f, flat < 0.002f));
        if (t > mesh_) {
            at = (-eye) * mix(mesh_, t, s);
            still = mix(corner_var.still, (-eye) * t, s);
        }
    }
    return S4_Place{at, still, eye, up, uv, mesh_, wet, length(at), dot(up, lens.sun.xyz)};
}

inline __attribute__((always_inline)) float3 decode(float3 c) {
    return c * c;
}

inline __attribute__((always_inline)) float3 sun_light(Air air) {
    return decode(air.sun.xyz) * air.sun.w * 3.14159f;
}

inline __attribute__((always_inline)) float3 sky_light(Air air) {
    float3 c = decode(air.sky.xyz);
    return mix(c, float3(dot(c, float3(0.3f, 0.6f, 0.1f))), 0.45f) * 3.14159f;
}

inline __attribute__((always_inline)) bool tells(S2_Lens lens, texture2d<float> depth, float2 uv, float h, float3 d, float dist) {
    if (h > 50000.0f) {
        return false;
    }
    if ((h < (-90.0f)) || (dist > 200000.0f)) {
        return true;
    }
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    float steep = max(-dot(d, normalize(lens.up.xyz * (lens.up.w + lens.a.w) + d * dist)), 0.002f);
    float t = far(lens, back_at(depth, int2(int2(uv * float2(float2(z)))), z - 1), along(lens, d));
    if ((h > 0.0f) && (t < dist * select(0.85f, 0.985f, h > 4.0f))) {
        return false;
    }
    return t < dist * 1.05f + max(-h, 0.0f) * 1.3f / steep;
}

inline __attribute__((always_inline)) float shore_mix(float4 h, float2 q) {
    float4 w = float4((1.0f - q.x) * (1.0f - q.y), q.x * (1.0f - q.y), (1.0f - q.x) * q.y, q.x * q.y) * (1.0f - step(float4(50000.0f), h));
    float n = w.x + w.y + w.z + w.w;
    if (n < 0.001f) {
        return -61.0f;
    }
    return dot(clamp(h, float4(-60.0f), float4(60.0f)), w) / n;
}

inline __attribute__((always_inline)) S2_Far sheet_far(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, float2 uv, float3 d, float dist) {
    int2 z = int2(int(sheet.get_width()), int(sheet.get_height()));
    float2 at = uv * float2(float2(z)) - 0.5f;
    float2 f = floor(at);
    float2 q = at - f;
    float4 s = float4(0.0f);
    float4 h = float4(60000.0f);
    float n = float(0.0f);
    for (int i = 0, i_end4 = 4; i < i_end4; i++) {
        int2 c = clamp(int2(int2(f)) + int2(i & 1, i >> 1), int2(0), z - 1);
        float4 t = sheet.read(uint2(c));
        if (tells(lens, depth, (float2(float2(c)) + 0.5f) / float2(float2(z)), t.w, d, dist)) {
            float w = select(1.0f - q.x, q.x, (i & 1) == 1) * select(1.0f - q.y, q.y, i > 1);
            s = s + t * w;
            n += w;
            h[i] = t.w;
        }
    }
    if (n < 0.001f) {
        return S2_Far{float4(0.0f, 0.0f, 0.0f, 60000.0f), shore_mix(h, q)};
    }
    return S2_Far{s / n, shore_mix(h, q)};
}

inline __attribute__((always_inline)) float4 corners(texture2d<float> sheet, float2 uv) {
    int2 z = int2(int(sheet.get_width()), int(sheet.get_height()));
    float2 at = uv * float2(float2(z)) - 0.5f;
    return float4(floor(at), at - floor(at));
}

inline __attribute__((always_inline)) float corner_height(S2_Lens lens, texture2d<float> sheet, int2 i) {
    return sheet.read(uint2(clamp(i, int2(0), int2(int(sheet.get_width()), int(sheet.get_height())) - 1))).w;
}

inline __attribute__((always_inline)) float shore_at(S2_Lens lens, texture2d<float> sheet, float2 uv) {
    float4 at = corners(sheet, uv);
    int2 i = int2(int2(at.xy));
    float4 h = float4(corner_height(lens, sheet, i), corner_height(lens, sheet, i + int2(1, 0)), corner_height(lens, sheet, i + int2(0, 1)), corner_height(lens, sheet, i + int2(1, 1)));
    return shore_mix(h, at.zw);
}

inline __attribute__((always_inline)) bool land_before(S2_Lens lens, texture2d<float> depth, float2 uv, float3 d, float dist) {
    int2 z = int2(int(depth.get_width()), int(depth.get_height()));
    return far(lens, back_at(depth, int2(int2(uv * float2(float2(z)))), z - 1), along(lens, d)) < dist * 0.85f;
}

inline __attribute__((always_inline)) float4 sheet_at(S2_Lens lens, texture2d<float> sheet, sampler sheet_sampler, float2 uv) {
    float4 s = sheet.sample(sheet_sampler, uv, level(0.0f));
    return s;
}

inline __attribute__((always_inline)) float2 seen_at(S2_Lens lens, float3 p) {
    return (float2(dot(p, lens.x.xyz), dot(p, lens.y.xyz)) / max(-dot(p, lens.z.xyz), 0.001f) / lens.wide.xy + lens.wide.zw) * 0.5f + 0.5f;
}

inline __attribute__((always_inline)) float2 rows(S2_Lens lens, float2 uv) {
    return select(uv, float2(uv.x, 1.0f - uv.y), lens.rows.x > 0.5f);
}

inline __attribute__((always_inline)) float3 bed_under(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float3 p, float3 up, float height_var, float2 uv) {
    float2 r = uv;
    float inside = float(0.0f);
    float3 b = p;
    float h = select(min(height_var, -0.5f), -60.0f, height_var > 50000.0f);
    for (int pass = 0, pass_end5 = 3; pass < pass_end5; pass++) {
        b = p + up * h;
        float2 u = seen_at(lens, b);
        float2 e = min(u, 1.0f - u);
        inside = smoothstep(0.002f, 0.05f, min(e.x, e.y));
        if (inside <= 0.0f) {
            return float3(uv, 0.0f);
        }
        r = clamp(rows(lens, u), float2(0.002f), float2(0.998f));
        float a = sheet_at(lens, sheet, sheet_sampler, r).w;
        if (a > (-0.02f)) {
            return float3(uv, 0.0f);
        }
        h = max(a, -9000.0f);
    }
    return float3(r, inside * smoothstep(0.35f, 0.15f, abs(ground_far(lens, depth, r, normalize(b)) / length(b) - 1.0f)));
}

inline __attribute__((always_inline)) S4_Shore shore(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, S4_Place place_var) {
    float4 s = float4(0.0f);
    float h = float(-60.0f);
    float3 below = float3(place_var.uv, 0.0f);
    if (lens.more.x > 0.0f) {
        if (place_var.dist > 80.0f) {
            S2_Far far_var = sheet_far(lens, depth, sheet, place_var.uv, -place_var.eye, place_var.dist);
            s = far_var.sheet;
            h = far_var.shore;
            float own = shore_at(lens, sheet, place_var.uv);
            if (((own > 0.0f) && (int2(int(depth.get_width()), int(depth.get_height())).x >= int(lens.size_.x * 0.9f))) && land_before(lens, depth, place_var.uv, -place_var.eye, place_var.dist)) {
                s.w = own;
                h = own;
            }
        } else {
            s = sheet_at(lens, sheet, sheet_sampler, place_var.uv);
            h = shore_at(lens, sheet, place_var.uv);
        }
        if (place_var.dist > 200.0f) {
            below = bed_under(lens, depth, sheet, sheet_sampler, place_var.still, place_var.up, s.w, place_var.uv);
            below.z *= smoothstep(200.0f, 500.0f, place_var.dist);
            if (below.z > 0.0f) {
)"
R"(                float4 there = sheet_at(lens, sheet, sheet_sampler, below.xy);
                if (s.w > 50000.0f) {
                    s = there;
                } else {
                    s = mix(s, there, below.z);
                }
            }
        }
    }
    bool none = s.w > 50000.0f;
    if (none) {
        s = float4(0.0f, 0.0f, 0.0f, -4000.0f);
    }
    return S4_Shore{s, h, below, none};
}

inline __attribute__((always_inline)) float shore_far(S2_Lens lens, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, float2 uv, float3 d, float dist) {
    float2 z = float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
    float2 at = uv * z - 0.5f;
    float2 f = floor(at);
    float4 h = float4(60000.0f);
    for (int i = 0, i_end6 = 4; i < i_end6; i++) {
        float2 c = (clamp(f + float2(float(i & 1), float(i >> 1)), float2(0.0f), z - 1.0f) + 0.5f) / z;
        float a = sheet_at(lens, sheet, sheet_sampler, c).w;
        if (tells(lens, depth, c, a, d, dist)) {
            h[i] = a;
        }
    }
    return shore_mix(h, at - f);
}

inline __attribute__((always_inline)) float3 daylight(float3 sun, float3 sky, float mu) {
    return sun * max(mu, 0.0f) * 0.95f + sky;
}

inline __attribute__((always_inline)) float3 sun_under(S2_Lens lens, float3 up) {
    float mu = dot(up, lens.sun.xyz);
    float3 s = (lens.sun.xyz - up * mu) * 0.75f;
    return normalize(s + up * sqrt(max(1.0f - dot(s, s), 0.05f)));
}

inline __attribute__((always_inline)) float3 glow(S2_Lens lens, float3 d, float t, float depth, float3 up, float3 day) {
    float3 light = day * exp((-lens.down.xyz) * depth);
    float3 e = max(lens.lost.xyz - lens.down.xyz * dot(d, up), lens.lost.xyz * 0.12f);
    float3 b = lens.lost.xyz * lens.tint.xyz * exp(1.25f * dot(d, up) / (1.0f + max(dot(d, up), 0.0f)));
    float g = float(0.86f);
    float k = 1.0f + g * g - 2.0f * g * dot(d, sun_under(lens, up));
    float beam = 0.78f * exp((-depth) * 0.018f) * smoothstep(0.02f, 0.3f, dot(up, lens.sun.xyz));
    return light * b * (1.0f + beam * (1.0f - g * g) / (k * sqrt(k)) * 0.24f) * (1.0f - exp((-e) * t)) / e * 0.0796f;
}

inline __attribute__((always_inline)) float3 sky_at(S2_Lens lens, texture2d<float> sky, sampler sky_sampler, float3 r, float3 up, float lod) {
    float z = dot(r, up);
    float3 h = r - up * z;
    float3 s = lens.sun.xyz - up * dot(lens.sun.xyz, up);
    float a = acos(clamp(dot(h, s) / max(length(h) * length(s), 1e-6f), -1.0f, 1.0f)) / 3.1415927f;
    return sky.sample(sky_sampler, float2(a, sqrt(asin(clamp(z, 0.0004f, 1.0f)) / 1.5707963f)), level(lod)).xyz;
}

inline __attribute__((always_inline)) float3 from_below(S2_Lens lens, S4_Light light, texture2d<float> sky, sampler sky_sampler, S4_Place place_var, float3 m, float rough) {
    float3 d = -place_var.eye;
    float3 up = place_var.up;
    float3 day = daylight(light.sun, light.sky, place_var.mu);
    float3 back = reflect(d, m);
    back = back - up * max(dot(back, up) + 0.02f, 0.0f);
    float3 deep = glow(lens, normalize(back), 1000.0f, 0.0f, up, day) * 1.15f;
    float3 side = d - up * dot(d, up);
    side = side / max(length(side), 0.0001f);
    float3 sum = float3(0.0f);
    for (int i = 0, i_end7 = 5; i < i_end7; i++) {
        float3 n = normalize(m + side * (float(i) - 2.0f) * rough * 0.8f);
        float3 r = refract(d, -n, 1.333f);
        float3 l = deep;
        if (dot(r, r) > 0.5f) {
            float ci = max(dot(d, n), 0.0f);
            float ct = dot(r, n);
            float a = (1.333f * ci - ct) / (1.333f * ci + ct);
            float b = (1.333f * ct - ci) / (1.333f * ct + ci);
            float cs = max(dot(r, lens.sun.xyz), 0.0f);
            float3 above = sky_at(lens, sky, sky_sampler, r, up, 1.0f) + light.sun * 0.3183f * (powr(cs, 900.0f) * 60.0f + powr(cs, 60.0f) * 2.6f + powr(cs, 8.0f) * 0.3f);
            l = mix(above * 1.07f, deep, clamp(0.5f * (a * a + b * b), 0.0f, 1.0f));
        }
        sum = sum + l * 0.2f;
    }
    return sum * exp((-lens.lost.xyz) * place_var.dist) + glow(lens, d, place_var.dist, lens.down.w, up, day);
}

inline __attribute__((always_inline)) S4_Foam foam_at(texture2d<float> picture, sampler picture_sampler, float2 p, float2 dx, float2 dy, float2 shift, float2 shift_dx, float2 shift_dy) {
    return S4_Foam{picture.sample(picture_sampler, p / 3.0f + shift, gradient2d(dx / 3.0f + shift_dx, dy / 3.0f + shift_dy)).x, picture.sample(picture_sampler, p.yx / 12.0f + 0.3f, gradient2d(dx.yx / 12.0f, dy.yx / 12.0f)).x, picture.sample(picture_sampler, p / 0.75f, gradient2d(dx / 0.75f, dy / 0.75f)).y};
}

inline __attribute__((always_inline)) float2 covered(S4_Foam f, float much, float pixel) {
    float near = smoothstep(0.02f, 0.004f, pixel);
    float w = mix(f.wide * 0.62f + f.middle * 0.38f, f.wide * 0.5f + f.middle * 0.3f + f.fine * 0.28f, near);
    float c = smoothstep(0.95f - much, 1.25f - much * 0.85f, w + 0.1f) * smoothstep(0.0f, 0.12f, much);
    return float2(mix(c, much * much * 0.8f * (0.45f + f.middle), smoothstep(0.6f, 3.0f, pixel)), mix(0.85f, 0.58f + 0.45f * w * w + 0.2f * f.middle * f.fine + 0.12f * f.wide, smoothstep(0.15f, 0.03f, pixel)));
}

inline __attribute__((always_inline)) float3 bed_light(float3 rgb, float3 light, bool toned) {
    {
        return rgb / 3.14159f * light;
    }
}

inline __attribute__((always_inline)) float4 finished(S4_Seen seen, float3 water, float3 beach_var) {
    float4 run = float4(beach_var * seen.beach.w, seen.beach.w) * seen.fade;
    return mix(float4(water * seen.light.w, seen.light.w), run, seen.share);
}

inline __attribute__((always_inline)) float3 encode(float3 c) {
    return sqrt(c);
}

inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    if (map) {
        return clamp(c * (2.51f * c + 0.03f) / (c * (2.43f * c + 0.59f) + 0.14f), float3(0.0f), float3(1.0f));
    }
    return clamp(c, float3(0.0f), float3(1.0f));
}

inline __attribute__((always_inline)) float3 kept(Air air, float3 light) {
    return encode(tone(light, air.sky.w > 0.5f));
}

inline __attribute__((always_inline)) float3 through(Air air, float3 light, float metres) {
    float k = exp((-metres) * air.fog.w);
    return light * k + decode(air.fog.xyz) * (1.0f - k);
}

inline __attribute__((always_inline)) float reach_buf0_res(constant float4* waves, float slope, float surf_var) {
    return surf_var * waves[2].x * clamp(4.5f * slope, 0.08f, 0.42f) * smoothstep(0.6f, 0.3f, slope);
}

inline __attribute__((always_inline)) float2 place_buf1(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

inline __attribute__((always_inline)) float2 sheet_uv_buf2(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float caustic_buf3(constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float dw, float foot) {
    float bend = 0.25f * min(dw, 40.0f) * waves[2].x;
    float wide = max(foot, dw * 0.03f);
    float2 lod = float2(log2(max(wide * waves[5].z, 1.0f)), log2(max(wide * waves[6].z, 1.0f)));
    float2 c = q;
    for (int pass = 0, pass_end8 = 3; pass < pass_end8; pass++) {
        c = q + bend * (slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, 2), uint(2), level(lod.x)).xy + slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, 3), uint(3), level(lod.y)).xy);
    }
    float2 east = float2(1.0f, 0.0f);
    float2 north = float2(0.0f, 1.0f);
    for (int band = 2, band_end9 = 4; band < band_end9; band++) {
        float l = select(lod.y, lod.x, band == 2);
        float e = select(9.31f, 58.7f, band == 2) / 170.0f * exp2(l);
        float2 at = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c, band), uint(band), level(l)).xy;
        float2 b = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c + float2(e, 0.0f), band), uint(band), level(l)).xy;
        float2 d = slopes.sample(slopes_sampler, sheet_uv_buf2(waves, c + float2(0.0f, e), band), uint(band), level(l)).xy;
        east = east - (b - at) * (bend / e);
        north = north - (d - at) * (bend / e);
    }
    return 0.42f + 0.62f * min(1.0f / (max(foot * 2.0f, 0.0f) + abs(east.x * north.y - east.y * north.x) + 0.13f), 4.0f);
}

inline __attribute__((always_inline)) float4 beach_buf4(S2_Lens lens, constant float4* waves, S4_Light light, texture2d<float> sky, sampler sky_sampler, S4_Foam bubbles, float2 slope, float4 film, float pixel, float3 eye, float3 up, float mu) {
    float shines = smoothstep(-0.02f, 0.02f, mu);
    float3 n = normalize(up - waves[0].xyz * slope.x - waves[1].xyz * slope.y);
    float3 ambient = light.sky + light.lamp;
    float nv = clamp(dot(n, eye), 0.004f, 1.0f);
    float mirror = (0.02f + 0.98f * powr(1.0f - nv, 5.0f)) * film.w;
    float3 r = reflect(-eye, n);
    r = normalize(r + up * max(0.0f, 0.01f - dot(r, up)) * 1.4f);
    float3 half_ = normalize(eye + lens.sun.xyz);
    float ch = max(dot(n, half_), 0.001f);
    float c2 = ch * ch;
    float a2 = mix(0.03f, 0.006f, film.w);
    float spread = exp((-(1.0f - c2)) / (c2 * a2)) / (3.14159f * a2 * c2 * c2);
    float glint = min(spread * (0.02f + 0.98f * powr(1.0f - max(dot(eye, half_), 0.0f), 5.0f)) / (4.0f * max(nv, 0.1f) * max(mu, 0.1f)) * max(dot(n, lens.sun.xyz), 0.0f), 6.0f);
    float3 shine = sky_at(lens, sky, sky_sampler, r, up, 1.5f) * mirror + light.sun * glint * shines * film.w;
    float much = min(film.y, 1.0f);
    float c = float(0.0f);
    float thick = float(0.8f);
    if (much > 0.004f) {
        float2 foam = covered(bubbles, much, pixel);
        c = foam.x * 0.94f;
        thick = foam.y;
    }
    float3 white = float3(0.62f, 0.64f, 0.65f) * thick * (light.sun * max(mu * 0.72f + 0.28f, 0.0f) * shines + ambient) / 3.14159f;
    float3 silt = float3(0.2f, 0.2f, 0.16f) * (light.sun * max(mu, 0.0f) + ambient) / 3.14159f;
    float mud = 1.0f - exp((-film.x) * 6.0f);
    float dark = 1.0f - 0.42f * film.z;
    float a = 1.0f - dark * (1.0f - mud) * (1.0f - min(mirror, 1.0f)) * (1.0f - c);
    if (a <= 0.002f) {
        return float4(0.0f);
    }
    return float4(((silt * mud * (1.0f - mirror) + shine) * (1.0f - c) + white * c) / a, a);
}

inline __attribute__((always_inline)) float4 level_at_buf5(constant float4* levels, texture2d<float> bed, float2 q, int l) {
    float2 u = q / (2.0f * exp2(float(2 * l))) + levels[l].xy;
    float2 f = floor(u);
    int2 i = int2(int2(f)) + int2(int2(levels[l].zw)) + 128;
    float2 w = u - f;
    float4 near = mix(cell(bed, i.x, i.y, l), cell(bed, i.x + 1, i.y, l), w.x);
    float4 far_var = mix(cell(bed, i.x, i.y + 1, l), cell(bed, i.x + 1, i.y + 1, l), w.x);
    return mix(near, far_var, w.y);
}

inline __attribute__((always_inline)) float4 both_buf6(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    int l = int(floor(level_));
    float t = smoothstep(0.65f, 1.0f, level_ - float(l));
    float4 h = level_at_buf5(levels, bed, q, l);
    if ((t > 0.0f) && (l < 5)) {
        return mix(h, level_at_buf5(levels, bed, q, l + 1), t);
    }
    return h;
}

inline __attribute__((always_inline)) float2 open_buf7(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise) {
    float4 o = both_buf6(levels, bed, q, level_);
    return float2(o.y, smoothstep(0.35f, 0.8f, o.y) * smoothstep(-0.7f, 0.5f, (-dot(rise, o.zw)) / (length(rise) + 0.004f)));
}

inline __attribute__((always_inline)) float2 beach_open_buf8(constant float4* levels, texture2d<float> bed, float2 q, float level_, float2 rise, float h) {
    float b = max(length(rise), 0.03f);
    float far_var = clamp(h, 0.0f, 2.0f) / b + 6.0f;
    float2 a = (-rise) / b;
    float2 s = float2(-a.y, a.x);
    float2 o = float2(0.0f);
    for (int i = 0, i_end10 = 5; i < i_end10; i++) {
        float k = float(i) - 2.0f;
)"
R"(        o = o + open_buf7(levels, bed, q + (a * (1.0f - 0.09f * k * k) + s * k * 0.45f) * far_var * (1.0f + 0.2f * abs(k)), level_, rise);
    }
    return o * 0.2f;
}

inline __attribute__((always_inline)) float sea_waves_noise_buf9(constant float4* waves, float2 q, int which, float2 wide, float t, uint seed) {
    return noise(int3(int2(int2(waves[21 + which].xy)), 0), float3(waves[13 + which].xy + q / wide, t), seed);
}

inline __attribute__((always_inline)) S5_Swash swash_buf10(constant float4* waves, float2 q, float z, float2 rise, float surf_var, float pixel) {
    float b = length(rise);
    float mean = reach_buf0_res(waves, b, surf_var);
    if ((mean < 0.004f) || (z > mean * 2.2f)) {
        return S5_Swash{float4(0.0f), float2(0.0f)};
    }
    float n = sea_waves_noise_buf9(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf9(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = waves[0].w / 8.98246f + n * 0.55f;
    float near = smoothstep(2.0f, 0.5f, pixel);
    float set = clamp(0.85f + 0.55f * sea_waves_noise_buf9(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.3f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.35f, 1.45f);
    if (near > 0.0f) {
        phase += 0.05f * near * sea_waves_noise_buf9(waves, q, 6, float2(12.0f), phase * 0.3f, 415u);
        set *= 1.0f + near * (0.2f * sea_waves_noise_buf9(waves, q, 6, float2(12.0f), phase * 0.4f, 416u) + 0.13f * sea_waves_noise_buf9(waves, q, 7, float2(6.0f), phase * 0.6f, 417u));
    }
    float u = fract(phase);
    float x = powr(min(u / 0.93f, 1.0f), 0.65f);
    float way_var = 4.0f * x * (1.0f - x);
    float up = smoothstep(0.0f, 0.05f, u) * (1.0f - smoothstep(0.22f, 0.42f, u));
    float top = mean * set * (way_var * 1.06f - 0.06f);
    float s = (top - z) / max(b, 0.02f);
    float wall = max(pixel * 0.7f, 0.03f);
    float share = smoothstep(-wall, wall, s);
    float film = max(top - z, 0.0f) * mix(0.22f, 0.5f, up);
    float foam = share * (mix(0.42f, 1.05f, up) * exp((-max(s, 0.0f)) / mix(0.22f, 1.1f, up)) + mix(0.16f, 0.62f, up) * (1.0f - 0.45f * u) * exp((-max(s, 0.0f)) / 7.0f));
    float edge = mean * (1.28f + 0.18f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), 0.5f, 418u));
    float wet = smoothstep(edge * 1.12f, edge * 0.9f, z);
    return S5_Swash{float4(film, foam, max(wet, share), max(share, wet * mix(0.8f, 0.3f, up) * exp((-2.5f) * max(z - max(top, 0.0f), 0.0f) / mean))), rise / max(b, 0.001f) * (mean / max(b, 0.05f) * way_var)};
}

inline __attribute__((always_inline)) float height_buf11_res(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    return both_buf6(levels, bed, q, level_).x;
}

inline __attribute__((always_inline)) float3 soft_buf12_res(constant float4* levels, texture2d<float> bed, float2 q, float level_) {
    float e = exp2(2.0f * floor(level_));
    float a = height_buf11_res(levels, bed, q + float2(-e, -e), level_);
    float b = height_buf11_res(levels, bed, q + float2(e, -e), level_);
    float c = height_buf11_res(levels, bed, q + float2(-e, e), level_);
    float d = height_buf11_res(levels, bed, q + float2(e, e), level_);
    return float3((a + b + c + d) * 0.25f, (b + d - a - c) / (4.0f * e), (c + d - a - b) / (4.0f * e));
}

inline __attribute__((always_inline)) float4 front_buf13(constant float4* waves, float2 q, float soft_var, float wide) {
    float share = smoothstep(8.0f, 3.0f, soft_var) * smoothstep(-0.35f, 0.05f, soft_var) * waves[2].x;
    if (share <= 0.0f) {
        return float4(0.0f);
    }
    float n = sea_waves_noise_buf9(waves, q, 2, float2(137.0f), 0.5f, 411u) + 0.4f * sea_waves_noise_buf9(waves, q, 3, float2(41.0f), 0.5f, 413u);
    float phase = (waves[0].w + 2.0f * sqrt(max(soft_var, 0.0f) / waves[1].w) / waves[2].z) / 8.98246f + n * 0.55f;
    float u = fract(phase);
    float low = max(soft_var, 0.0f);
    float set = clamp(0.8f + 1.15f * sea_waves_noise_buf9(waves, q, 4, float2(71.0f), phase * 0.61f, 412u) + 0.6f * sea_waves_noise_buf9(waves, q, 5, float2(19.0f), phase * 0.83f, 414u), 0.06f, 1.4f);
    float high = min(0.42f * low + 0.1f, 0.8f) * set * share;
    float face = smoothstep(1.0f - wide, 1.0f, u);
    float back = exp((-u) * 4.6f);
    float breaks = smoothstep(2.3f, 1.0f, low) * smoothstep(0.2f, 0.6f, set);
    float e = clamp((u - 1.0f + wide) / wide, 0.0f, 1.0f);
    float grow = float(0.0f);
    if (soft_var > 0.02f) {
        grow = high * (6.0f * e * (1.0f - e) / wide - 4.6f * back) / (sqrt(waves[1].w * soft_var) * waves[2].z * 8.98246f);
    }
    float wash = smoothstep(0.55f, 0.12f, soft_var) * (0.3f + 0.62f * exp((-u) * 2.6f));
    return float4(high * (face + back - 0.22f), share * max(breaks * min(set * 1.25f, 1.2f) * (max(face * face, exp((-u) * 6.5f)) + 0.05f), wash * 1.1f), share * max(breaks, wash * 8.0f), grow);
}

inline __attribute__((always_inline)) float4 surf_buf14(constant float4* waves, float2 q, float soft_var) {
    return front_buf13(waves, q, soft_var, 0.12f);
}

inline __attribute__((always_inline)) float shoal_buf15(constant float4* waves, int band, float d, float open_var) {
    return (1.0f - exp((-max(d, 0.0f)) / waves[3 + band].w)) * select(open_var, mix(0.4f, 1.0f, open_var), band > 2);
}

inline __attribute__((always_inline)) float gust_buf16(constant float4* waves, float2 q, float pixel) {
    float a = smoothstep(400.0f, 130.0f, pixel);
    float b = smoothstep(90.0f, 30.0f, pixel);
    float g = float(0.0f);
    if (a > 0.0f) {
        g += 0.3f * a * sea_waves_noise_buf9(waves, q, 0, float2(1900.0f, 900.0f), waves[0].w * 0.004f, 401u);
    }
    if (b > 0.0f) {
        g += 0.35f * b * sea_waves_noise_buf9(waves, q, 1, float2(430.0f, 270.0f), waves[0].w * 0.012f, 402u);
    }
    return clamp(1.0f + g, 0.5f, 1.5f);
}

inline __attribute__((always_inline)) S5_Slope sloped_buf17(constant float4* waves, texture2d_array<float> moves, sampler moves_sampler, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float d, float pixel, float open_var) {
    float2 s = float2(0.0f);
    float2 v = float2(waves[2].y);
    float foam = float(0.0f);
    float g = gust_buf16(waves, q, pixel);
    for (int band = 0, band_end11 = 5; band < band_end11; band++) {
        float a = shoal_buf15(waves, band, d, open_var) * select(1.0f, g, band > 2);
        float2 u = sheet_uv_buf2(waves, q, band);
        float mean = smoothstep(24.0f, 64.0f, pixel * waves[3 + band].z);
        float4 t = mix(slopes.sample(slopes_sampler, u, uint(band)), float4(0.0f, 0.0f, slopes.sample(slopes_sampler, float2(0.5f), uint(band), level(16.0f)).zw), mean);
        s = s + t.xy * a;
        v = v + max(t.zw - t.xy * t.xy, float2(0.0f)) * a * a;
        if (band < 3) {
            foam += mix(moves.sample(moves_sampler, u, uint(band)).w, moves.sample(moves_sampler, float2(0.5f), uint(band), level(16.0f)).w, mean) * a * a * g;
        }
    }
    return S5_Slope{s * waves[2].x, v * waves[2].x + 2e-5f, foam};
}

inline __attribute__((always_inline)) S4_Seen surface_buf18(S2_Lens lens, constant float4* waves, constant float4* levels, texture2d_array<float> moves, sampler moves_sampler, texture2d_array<float> slopes, sampler slopes_sampler, texture2d<float> bed, texture2d<float> sky, sampler sky_sampler, texture2d<float> bubbles, sampler bubbles_sampler, texture2d<float> depth, texture2d<float> sheet, sampler sheet_sampler, texture2d<float> marks, sampler marks_sampler, S4_Corner corner_var, S4_Place place_var, S4_Light light, bool toned) {
    float3 eye = place_var.eye;
    float3 up = place_var.up;
    float2 uv = place_var.uv;
    float dist = place_var.dist;
    float mu = place_var.mu;
    float pixel = dist * lens.b.w;
    float2 q = place_buf1(waves, place_var.still);
    bool below = lens.lost.w > 0.5f;
    bool has_sheet = lens.more.x > 0.0f;
    S4_Shore coast = shore(lens, depth, sheet, sheet_sampler, place_var);
    float4 ground = coast.sheet;
    float nu = max(dot(up, eye), 0.002f);
    float far_var = float(0.0f);
    if (has_sheet) {
        float high = smoothstep(0.12f, 0.35f, dot(up, eye)) * smoothstep(80.0f, 300.0f, dist);
        if (coast.none) {
            high = 0.0f;
        }
        far_var = max(max(smoothstep(4000.0f, 8000.0f, dist), 1.0f - lens.more.z), high);
    }
    if (lens.rows.y > 0.5f) {
        far_var = 1.0f;
    }
    float deep = float(4000.0f);
    float soft_var = float(4000.0f);
    float2 rise = float2(0.0f);
    float2 open_var = float2(1.0f);
    float level_ = level_of(q, pixel);
    float smooth = min(max(level_, 0.5f) + 1.0f, 5.0f);
    if (far_var < 1.0f) {
        deep = -height_buf11_res(levels, bed, q, level_);
        if ((deep < 20.0f) && (dist < 4000.0f)) {
            float3 b = soft_buf12_res(levels, bed, q, smooth);
            soft_var = -b.x;
            rise = b.yz;
        }
    }
    if (((lens.rows.y <= 0.5f) && (lens.more.z > 0.0f)) && (dist < 20000.0f)) {
        float2 way_var = float2(0.0f);
        if (dist < 4000.0f) {
            way_var = soft_buf12_res(levels, bed, q, smooth).yz;
        }
        open_var = mix(open_buf7(levels, bed, q, level_, way_var), float2(1.0f), smoothstep(10000.0f, 20000.0f, dist));
    }
    if (!has_sheet) {
        ground = float4(0.32f, 0.27f, 0.19f, -deep);
    }
    if (far_var > 0.0f) {
        deep = mix(deep, -ground.w, far_var);
        float2 z = 3.5f / float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
        float around = float(0.0f);
        for (int i = 0, i_end12 = 4; i < i_end12; i++) {
            float2 to = float2(select(-1.0f, 1.0f, i < 2), select(-1.0f, 1.0f, (i & 1) == 0));
            around += shore_far(lens, depth, sheet, sheet_sampler, uv + z * to, -eye, dist);
        }
        soft_var = mix(soft_var, (-0.25f) * around, far_var);
    }
    float4 mark = float4(0.0f, 0.0f, 0.0f, 1.0f);
    if (lens.more.y > 0.0f) {
        mark = marks.sample(marks_sampler, uv, level(0.0f));
    }
    float still = 1.0f - smoothstep(0.0f, 0.35f, mark.x);
    S5_Slope slope = sloped_buf17(waves, moves, moves_sampler, slopes, slopes_sampler, q, max(deep, 60.0f * smoothstep(20.0f, 200.0f, pixel) + 0.02f), pixel, open_var.x);
    float4 surf_var = surf_buf14(waves, q, soft_var) * open_var.y;
    float2 lean_in = clamp(rise * surf_var.w, float2(-0.7f), float2(0.7f)) * smoothstep(3.0f, 0.6f, pixel) * (1.0f - far_var);
    float2 bent = (slope.seen - lean_in) * still;
    float2 rough = slope.rough * still;
    float fall = max(fwidth(deep), fwidth(soft_var));
    float calm = still * mix(1.0f, smoothstep(1.2f, 0.5f, fall * nu / pixel), far_var);
    float face = 0.12f * 8.98f * sqrt(waves[1].w * max(soft_var, 0.02f)) * max(nu, 0.05f) / pixel;
    float foam = (slope.foam + mix(0.1f * surf_var.z, surf_var.y, smoothstep(0.5f, 2.0f, face)) * smoothstep(6.0f, 1.5f, pixel)) * calm;
    float3 m = normalize(up - waves[0].xyz * bent.x - waves[1].xyz * bent.y);
    float behind = ground_far(lens, depth, uv, -eye);
    float3 ground_at = (-eye) * behind;
    float3 wall = cross(dfdx(ground_at), dfdy(ground_at));
    float gentle = smoothstep(0.72f, 0.88f, abs(dot(wall, up)) / max(length(wall), 1e-12f));
    float2 sand_at = place_buf1(waves, ground_at);
    float2 sand_dx = dfdx(sand_at);
    float2 sand_dy = dfdy(sand_at);
    float2 q_dx = dfdx(q);
    float2 q_dy = dfdy(q);
    float2 bent_dx = dfdx(bent) * 0.03f;
    float2 bent_dy = dfdy(bent) * 0.03f;
    float shore_width = fwidth(coast.height);
    float gap = behind - dist;
    float gap_width = fwidth(gap);
    float swell = dot(place_var.at - place_var.still, up);
    float d1 = max(deep, 0.0f);
    float3 down = refract(-eye, m, 0.75f);
    float steep = max(-dot(down, up), 0.25f);
    float4 bed_there = ground;
    if (((dist < 2600.0f) && has_sheet) && (!below)) {
        float2 u = seen_at(lens, place_var.at + down * min(max(d1 + swell, 0.0f) / steep, 60.0f));
        float2 e = min(u, 1.0f - u);
)"
R"(        float2 there = mix(uv, clamp(rows(lens, u), float2(0.002f), float2(0.998f)), smoothstep(0.002f, 0.05f, min(e.x, e.y)));
        bed_there = sheet_at(lens, sheet, sheet_sampler, there);
        if (bed_there.w > swell) {
            bed_there = ground;
        }
    }
    float bed_depth = max(swell - bed_there.w, 0.0f);
    float bed_way = bed_depth / steep;
    float2 bed_at = place_buf1(waves, place_var.at + down * bed_way);
    float2 bed_step = fwidth(bed_at);
    if (below) {
        return S4_Seen{float4(from_below(lens, light, sky, sky_sampler, place_var, m, sqrt((rough.x + rough.y) * 0.5f) + 0.01f), 1.0f), float4(0.0f), 0.0f, 0.0f, m, 0.0f, 0.0f};
    }
    float share = float(0.0f);
    float fade = float(0.0f);
    float4 film = float4(0.0f);
    float wet = place_var.wet;
    if ((((has_sheet && (lens.more.z > 0.0f)) && (!coast.none)) && (corner_var.beach.x > 0.0f)) && (coast.height > (-0.17f))) {
        float2 g = sand_at;
        float wide = behind * lens.b.w;
        float l = level_of(g, wide);
        float2 slant = soft_buf12_res(levels, bed, g, min(max(l, 0.5f) + 1.0f, 5.0f)).yz;
        float h = mix(coast.height, height_buf11_res(levels, bed, g, l), 0.8f);
        S5_Swash swash_var = swash_buf10(waves, g, h, slant, beach_open_buf8(levels, bed, g, l, slant, h).y, wide);
        share = smoothstep(-0.17f, 0.03f, coast.height) * smoothstep(0.0f, 0.3f, corner_var.beach.x);
        float edge = max(length(slant) * wide * 2.0f, 0.004f);
        wet *= 1.0f - share * smoothstep(-edge, edge, coast.height - corner_var.beach.y);
        share *= corner_var.beach.z;
        if (share > 0.0f) {
            S4_Foam picture = foam_at(bubbles, bubbles_sampler, g - swash_var.slip + waves[19].xy * 12.0f, sand_dx, sand_dy, float2(0.0f), float2(0.0f), float2(0.0f));
            film = beach_buf4(lens, waves, light, sky, sky_sampler, picture, slant + bent * 0.12f * min(swash_var.film.x * 12.0f, 1.0f), swash_var.film, wide, eye, up, mu);
        }
        fade = smoothstep(8.5f, 5.0f, place_var.mesh_ * place_var.mesh_ * lens.b.w / max(lens.up.w, 0.3f)) * gentle;
    }
    if (share >= 1.0f) {
        return S4_Seen{float4(0.0f), film, 1.0f, fade, m, 0.0f, dist};
    }
    float cover = float(1.0f);
    if (has_sheet) {
        float w = clamp(shore_width * 0.6f, 0.02f, 30.0f);
        float edge = coast.height;
        if (dist > 30000.0f) {
            float2 z = 1.2f / float2(float2(int2(int(sheet.get_width()), int(sheet.get_height()))));
            for (int i = 0, i_end13 = 4; i < i_end13; i++) {
                float e = shore_at(lens, sheet, uv + z * float2(select(-1.0f, 1.0f, i < 2), select(-1.0f, 1.0f, (i & 1) == 0)));
                if (e > (-60.5f)) {
                    edge = min(edge, e);
                }
            }
            w = clamp(w, 0.02f, 8.0f);
        }
        cover = mix(1.0f, smoothstep(w, -w, edge), smoothstep(500.0f, 2600.0f, dist));
        if (((dist < 500.0f) && (!coast.none)) && (int2(int(depth.get_width()), int(depth.get_height())).x >= int(lens.size_.x * 0.9f))) {
            float g = min(gap_width, pixel / max(dot(up, eye), 0.002f));
            cover *= mix(smoothstep(0.0f, max(g, 0.0001f), gap), 1.0f, smoothstep(300.0f, 500.0f, dist));
        }
        cover *= wet;
        if (cover <= 0.0f) {
            return S4_Seen{float4(0.0f), film, share, fade, m, 0.0f, dist};
        }
    }
    float spread = rough.x + rough.y + 1e-5f;
    float sg = sqrt(spread * 0.5f);
    float3 sun = light.sun;
    float3 ambient = light.sky + light.lamp;
    float shines = smoothstep(-0.02f, 0.02f, mu);
    float mv = dot(m, eye);
    float3 level_eye = eye - up * dot(eye, up);
    level_eye = level_eye / max(length(level_eye), 0.0001f);
    float3 w = normalize(m + level_eye * (spread * 0.5f / (max(mv, 0.0f) + sg * 0.8f + 0.0001f) + max(0.01f - mv, 0.0f) * 1.1f));
    float nv = clamp(dot(w, eye), 0.004f, 1.0f);
    float mirror = 0.02f + 0.98f * powr(1.0f - nv, 5.0f * exp((-2.69f) * sg)) / (1.0f + 22.7f * powr(sg, 1.5f));
    float3 r = reflect(-eye, w);
    r = normalize(r + up * max(0.0f, 0.01f - dot(r, up)) * 1.4f);
    float3 mirrored = sky_at(lens, sky, sky_sampler, r, up, clamp(log2(1.0f + sg * 28.0f), 0.0f, 4.0f));
    float a2 = spread + 3e-5f;
    float3 half_ = normalize(eye + lens.sun.xyz);
    float ch = max(dot(m, half_), 0.001f);
    float c2 = ch * ch;
    float lobe = exp((-(1.0f - c2)) / (c2 * a2)) / (3.14159f * a2 * c2 * c2);
    float ns = dot(m, lens.sun.xyz);
    float part = 0.02f + 0.98f * powr(1.0f - max(dot(eye, half_), 0.0f), 5.0f);
    float3 glitter = sun * min(part * lobe * step(0.0f, ns + sg * 2.0f) / (4.0f * max(nu, sg * 0.75f) * max(mu, sg * 0.75f) + 0.004f) * max(max(ns, 0.0f), sg * 0.35f), 24.0f) * shines;
    float3 day = sun * max(mu, 0.0f) * 0.95f + ambient;
    float3 k = float3(0.34f, 0.055f, 0.022f);
    float3 deep_colour = float3(0.0028f, 0.0125f, 0.0245f) * mix(float3(1.0f), float3(1.5f, 1.6f, 0.95f), smoothstep(120.0f, 8.0f, deep));
    float clear = float(1.0f);
    float crest = clamp((swell + 0.25f) * 1.1f, 0.0f, 1.6f) * waves[2].x;
    float3 thin = float3(0.004f, 0.034f, 0.026f) * crest * (powr(max(dot(-eye, normalize(lens.sun.xyz - up * mu + 0.0001f)), 0.0f), 3.0f) * 1.1f + 0.12f) * (1.0f - 0.6f * nv) * clear;
    float3 body = (deep_colour + float3(0.02f, 0.075f, 0.07f) * clamp(foam, 0.0f, 1.0f) * 0.45f) / 3.14159f * day + thin * (sun + ambient) / 3.14159f;
    float3 water = body;
    float skin = float(1.0f);
    if (((((lens.more.y > 0.0f) && (dist < 6000.0f)) && (ground.w > (-3000.0f))) && (ground.w < 4.0f)) && (mark.w < 0.5f)) {
        float3 to = refract(-eye, normalize(mix(m, up, mix(0.6f, 1.0f, smoothstep(20.0f, 400.0f, dist)))), 0.75f);
        float t = float(0.12f);
        float was = float(0.0f);
        float hit = float(-1.0f);
        float edge = float(1.0f);
        float4 s = float4(0.0f);
        int i = 0;
        while (i < 20) {
            float3 b = place_var.at + to * t;
            float2 u1 = seen_at(lens, b);
            if ((((u1.x < 0.0f) || (u1.y < 0.0f)) || (u1.x > 1.0f)) || (u1.y > 1.0f)) {
                break;
            }
            float2 u2 = rows(lens, u1);
            bool within = (marks.sample(marks_sampler, u2, level(0.0f)).w < 0.5f) && (length(b) > ground_far(lens, depth, u2, normalize(b)));
            if (within) {
                s = sheet_at(lens, sheet, sheet_sampler, u2);
                hit = t;
                edge = min(min(u1.x, 1.0f - u1.x), min(u1.y, 1.0f - u1.y));
            }
            if ((i > 13) || (within && (i < 13))) {
                i = max(i, 13);
                if (within) {
                    t = (was + t) * 0.5f;
                } else {
                    was = t;
                    if (hit > 0.0f) {
                        t = (t + hit) * 0.5f;
                    }
                }
                if (hit < 0.0f) {
                    break;
                }
            } else {
                was = t;
                t *= 1.65f;
                if (t > 70.0f) {
                    break;
                }
            }
            i += 1;
        }
        float back = clamp(ground_far(lens, depth, uv, normalize(place_var.at)) - dist, 0.05f, 70.0f);
        float sure = float(0.0f);
        if (hit > 0.0f) {
            sure = smoothstep(0.0f, 0.08f, edge);
        }
        s = mix(ground, s, sure);
        hit = mix(back, hit, sure);
        float dv = max(swell - max(s.w, -80.0f), 0.0f);
        water = bed_light(s.xyz, day, toned) * 0.8f * exp((-(k + float3(0.0f, 0.006f, 0.016f))) * (dv * 1.1f + hit) - 0.02f * hit) * smoothstep(60.0f, 8.0f, hit) + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * max(dv, hit * 0.5f)));
    } else if ((deep < 90.0f) || (ground.w > (-90.0f))) {
        float3 lit = float3(0.32f, 0.27f, 0.19f) / 3.14159f * day;
        if (ground.w >= (-3000.0f)) {
            lit = bed_light(ground.xyz, day, toned);
        }
        water = lit * exp((-k) * 2.1f * d1) + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * d1));
        float near = smoothstep(2600.0f, 1200.0f, dist) * lens.more.x;
        if (near > 0.0f) {
            float dv = bed_depth;
            if (bed_there.w < (-3000.0f)) {
                near = 0.0f;
            }
            float dm = max(d1 + swell, 0.0f);
            near *= smoothstep(3.0f, 1.6f, dv / (dm + 0.4f)) * max(smoothstep(0.02f, 0.2f, dv / (dm + 0.05f)), smoothstep(0.6f, 0.2f, dm));
            float foot = clamp(max(bed_step.x, bed_step.y) * 0.7f, (dist + bed_way) * lens.b.w * 0.5f / max(nu, 0.08f), 1.0f);
            float net = float(1.0f);
            if ((dv > 0.02f) && (foot < 0.35f)) {
                float gathered = caustic_buf3(waves, slopes, slopes_sampler, bed_at + place_buf1(waves, lens.sun.xyz) * dv * 0.75f, dv, foot);
                net = mix(1.0f, gathered, smoothstep(0.35f, 0.06f, foot) * smoothstep(0.0f, 0.25f, dv) * exp((-dv) * 0.06f) * smoothstep(0.02f, 0.2f, mu));
            }
            skin = mix(1.0f, smoothstep(0.0f, 0.03f + pixel * 0.5f, dv), near);
            foam += smoothstep(0.1f, 0.015f, dv) * surf_var.z * 0.55f * near * (1.0f - smoothstep(0.45f, 0.25f, deep) * smoothstep(0.01f, 0.05f, reach_buf0_res(waves, length(rise), open_var.y)));
            float3 bed_seen = bed_light(bed_there.xyz, day, toned) * net * mix(1.0f, 0.62f, smoothstep(0.0f, 0.05f, dv)) * exp((-k) * dv * 1.1f - (k + 0.02f) * bed_way);
            water = mix(water, bed_seen + body * (1.0f - exp((-(k * 2.0f + 0.03f)) * dv)), near);
        }
    }
    float3 l = water * (1.0f - mirror) + (mirrored * mirror + glitter) * mix(0.35f, 1.0f, skin);
    float much = min(max(foam, 0.0f), mix(0.86f, 1.0f, smoothstep(0.01f, 0.2f, pixel)));
    if (much > 0.004f) {
        float2 c = covered(foam_at(bubbles, bubbles_sampler, q + waves[19].xy * 12.0f, q_dx, q_dy, bent * 0.03f, bent_dx, bent_dy), much, pixel);
        float3 n = normalize(mix(up, m, 1.3f));
        l = mix(l, float3(0.62f, 0.64f, 0.65f) * c.y * (sun * max(dot(n, lens.sun.xyz) * 0.72f + 0.28f, 0.0f) * shines + ambient) / 3.14159f, c.x * 0.94f);
    }
    l = mix(l, float3(0.62f, 0.68f, 0.72f) * day / 3.14159f, mark.x * smoothstep(0.5f, 4.0f, pixel));
    float radius = lens.a.w;
    float sag = float(0.0f);
    if (radius < 500000000.0f) {
        sag = (radius - length(lens.up.xyz * (lens.up.w + radius) + place_var.still)) / max(dot(up, eye), 0.12f) * smoothstep(20000.0f, 100000.0f, dist);
    }
    return S4_Seen{float4(l, cover), film, share, fade, m, clamp(1.0f / spread, 12.0f, 400.0f), max(dist - sag, dist * 0.5f)};
}

inline __attribute__((always_inline)) float3 ray(S2_Lens lens, float2 uv) {
    float2 s = (uv * 2.0f - 1.0f - lens.wide.zw) * lens.wide.xy;
    return normalize(lens.x.xyz * s.x + lens.y.xyz * s.y - lens.z.xyz);
}

inline __attribute__((always_inline)) float2 place_buf0(constant float4* waves, float3 p) {
    return float2(dot(p, waves[0].xyz), dot(p, waves[1].xyz));
}

inline __attribute__((always_inline)) float2 sheet_uv_buf1(constant float4* waves, float2 q, int band) {
    float4 r = waves[3 + band];
    return waves[8 + band].xy + float2(r.x * q.x + r.y * q.y, r.x * q.y - r.y * q.x);
}

inline __attribute__((always_inline)) float caustic_buf2(constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, float2 q, float dw, float foot) {
    float bend = 0.25f * min(dw, 40.0f) * waves[2].x;
    float wide = max(foot, dw * 0.03f);
    float2 lod = float2(log2(max(wide * waves[5].z, 1.0f)), log2(max(wide * waves[6].z, 1.0f)));
    float2 c = q;
    for (int pass = 0, pass_end14 = 3; pass < pass_end14; pass++) {
        c = q + bend * (slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, 2), uint(2), level(lod.x)).xy + slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, 3), uint(3), level(lod.y)).xy);
    }
    float2 east = float2(1.0f, 0.0f);
    float2 north = float2(0.0f, 1.0f);
    for (int band = 2, band_end15 = 4; band < band_end15; band++) {
)"
R"(        float l = select(lod.y, lod.x, band == 2);
        float e = select(9.31f, 58.7f, band == 2) / 170.0f * exp2(l);
        float2 at = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c, band), uint(band), level(l)).xy;
        float2 b = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c + float2(e, 0.0f), band), uint(band), level(l)).xy;
        float2 d = slopes.sample(slopes_sampler, sheet_uv_buf1(waves, c + float2(0.0f, e), band), uint(band), level(l)).xy;
        east = east - (b - at) * (bend / e);
        north = north - (d - at) * (bend / e);
    }
    return 0.42f + 0.62f * min(1.0f / (max(foot * 2.0f, 0.0f) + abs(east.x * north.y - east.y * north.x) + 0.13f), 4.0f);
}

inline __attribute__((always_inline)) float3 left_buf3(S2_Lens lens, constant float4* waves, texture2d_array<float> slopes, sampler slopes_sampler, texture2d<float> depth, float2 uv) {
    float3 d = ray(lens, uv);
    float t = min(ground_far(lens, depth, rows(lens, uv), d), 10000.0f);
    float3 p = d * t;
    float3 up = lens.up.xyz;
    float z = max(lens.down.w - dot(p, up), 0.0f);
    float foot = t * lens.b.w;
    float3 s = sun_under(lens, up);
    float3 n = cross(dfdx(p), dfdy(p));
    n = n * (select(1.0f, -1.0f, dot(n, d) > 0.0f) / max(length(n), 1e-9f));
    float net = float(1.0f);
    if (((z > 0.05f) && (z < 60.0f)) && (t < 200.0f)) {
        float gathered = caustic_buf2(waves, slopes, slopes_sampler, place_buf0(waves, p + s * (z / max(dot(s, up), 0.35f))), z, foot);
        net = mix(1.0f, gathered, smoothstep(0.0f, 0.4f, z) * exp((-z) * (0.03f + 0.15f * lens.lost.y)) * smoothstep(0.6f, 0.15f, foot) * smoothstep(0.02f, 0.2f, lens.sun.w) * smoothstep(-0.2f, 0.3f, dot(n, up)) * smoothstep(0.0f, 0.25f, dot(n, s)));
    }
    return exp((-lens.lost.xyz) * t - lens.down.xyz * z) * net;
}

vertex Target vs_main(uint i_in [[vertex_id]]) {
    int i = int(i_in);
    return Target{float4(float((i << 1) & 2) * 2.0f - 1.0f, float(i & 2) * 2.0f - 1.0f, 0.0f, 1.0f)};
}

inline __attribute__((always_inline)) float3 sky_way(float2 uv) {
    float turn = uv.x * 3.1415927f;
    float high = uv.y * uv.y * 1.5707963f;
    return float3(cos(high) * cos(turn), sin(high), cos(high) * sin(turn));
}

inline __attribute__((always_inline)) float3 sky_star(float mu) {
    return float3(sqrt(max(0.0f, 1.0f - mu * mu)), mu, 0.0f);
}

fragment float4 fs_main(float4 position [[position]], constant float4& at [[buffer(2)]], constant Air& air [[buffer(3)]]) {
    float3 way_var = sky_way(position.xy / at.zw);
    float c = max(dot(way_var, sky_star(at.x)), 0.0f);
    float3 low = mix(decode(air.fog.xyz), decode(air.zenith.xyz), smoothstep(0.0f, air.zenith.w, way_var.y));
    return float4(low + decode(air.glow.xyz) * (air.glow.w * 0.39f * powr(c, 52.0f)), 1.0f);
}
#endif
)");

} // namespace sky

} // namespace nemi::render::sea_scene
