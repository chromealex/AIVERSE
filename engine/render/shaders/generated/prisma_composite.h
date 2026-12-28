// Made by tools/fledge/shaders.py from prisma_composite.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::prisma_composite {

inline constexpr const char* kVertex = R"(
struct S1_Corner {
    vec4 position;
    vec2 at;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    S1_Corner _tmp_return = S1_Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.at;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct S1_Corner {
    vec4 position;
    vec2 at;
};
struct Look {
    vec4 px;
    vec4 grade0_;
    vec4 grade1_;
    vec4 lift;
    vec4 gamma;
    vec4 gain;
    vec4 filt;
    vec4 vig;
    vec4 bloom;
    vec4 shafts;
    vec4 tilt;
    vec4 fade;
    vec4 lut;
    vec4 lbox;
    vec4 graph_frame;
    vec4 underwater0_;
    vec4 underwater1_;
    vec4 underwater2_;
    vec4 inverse_view_proj0_;
    vec4 inverse_view_proj1_;
    vec4 inverse_view_proj2_;
    vec4 inverse_view_proj3_;
    vec4 underwater_camera;
    vec4 lens_water0_;
    vec4 lens_water1_;
    vec4 lens_water2_;
    vec4 waterline0_;
    vec4 waterline1_;
    vec4 distort0_;
    vec4 distort1_;
    vec4 haze;
    vec4 shock0_;
    vec4 shock1_;
    vec4 shock2_;
    vec4 shock3_;
    vec4 shock_s;
    vec4 flare;
    vec4 streaks;
    vec4 halation;
};
layout(std140) uniform U0 { Look u0; };

#if (defined(PF_CA) || defined(PF_DISTORT)) || (!(defined(PF_CA) || defined(PF_DISTORT))) || (defined(PF_SHARPEN)) || (defined(PF_UNDERWATER)) || (defined(PF_WATERLINE)) || (defined(PF_LENS_WATER)) || (defined(PF_GRAPH))
uniform highp sampler2D tex0;
#endif

#if (defined(PF_BLOOM)) || ((defined(PF_FLARE)) && (defined(PF_BLOOM)))
uniform highp sampler2D tex1;
#endif

#if defined(PF_TILT)
uniform highp sampler2D tex2;
#endif

#if defined(PF_SHAFTS)
uniform highp sampler2D tex3;
#endif

#if defined(PF_LUT)
uniform highp sampler2D tex4;
#endif

#if defined(PF_GRAPH)
uniform highp sampler2D tex5;
#endif

#if defined(PF_GRAPH)
uniform highp sampler2D tex6;
#endif

#if defined(PF_GRAPH)
uniform highp sampler2D tex7;
#endif

#if defined(PF_GRAPH)
uniform highp sampler2D tex8;
#endif

#if defined(PF_AUTO_EXPOSURE)
uniform highp sampler2D tex9;
#endif

#if defined(PF_FLARE)
uniform highp sampler2D tex10;
#endif

#if (defined(PF_FLARE)) && (defined(PF_DIRT_TEX))
uniform highp sampler2D tex11;
#endif

#if defined(PF_STREAKS)
uniform highp sampler2D tex12;
#endif

#if defined(PF_HALATION)
uniform highp sampler2D tex13;
#endif

#if (defined(PF_UNDERWATER)) && (defined(PF_UNDERWATER_DEPTH))
uniform highp sampler2D tex14;
#endif

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 distorted(vec2 sp_1, vec4 d0_, vec4 d1_) {
    vec2 c = vec2(0.0);
    vec2 v = vec2(0.0);
    c = (((sp_1 - vec2(0.5)) * 2.0) / vec2(max(d0_.z, 0.0001)));
    if ((d0_.y > 0.0001)) {
        vec2 _e17 = c;
        v = (_e17 * d1_.xy);
        float dd = d0_.y;
        float view_dist = (1.0 + dd);
        float _e25 = v.x;
        float _e27 = v.x;
        float hyp = ((_e25 * _e27) + (view_dist * view_dist));
        float _e32 = v.x;
        float isect_d = (_e32 * dd);
        float discrim = max((hyp - (isect_d * isect_d)), 0.0);
        float _e40 = v.x;
        float cyl_minus_d = (((-(isect_d) * _e40) + (view_dist * sqrt(discrim))) / hyp);
        float cyl = (cyl_minus_d + dd);
        vec2 _e47 = v;
        v = ((_e47 * (cyl / view_dist)) / vec2(max((cyl - dd), 0.0001)));
        vec2 _e55 = v;
        c = (_e55 / max(d1_.xy, vec2(0.0001)));
    }
    vec2 _e61 = c;
    vec2 a = (_e61 * vec2(d0_.w, 1.0));
    float r2_ = (dot(a, a) / ((d0_.w * d0_.w) + 1.0));
    vec2 _e73 = c;
    c = (_e73 * (1.0 + (d0_.x * r2_)));
    vec2 _e79 = c;
    return ((_e79 * 0.5) + vec2(0.5));
}

vec2 shock_offset(vec2 sp_2, vec4 w, float strength, float aspect) {
    if (((w.z <= 0.0) || (strength == 0.0))) {
        return vec2(0.0);
    }
    vec2 d_1 = ((sp_2 - w.xy) * vec2(aspect, 1.0));
    float r = length(d_1);
    float x_1 = ((r - w.z) / max(w.w, 0.0001));
    float ring = (exp(((-(x_1) * x_1) * 3.0)) * x_1);
    return ((((d_1 / vec2(max(r, 0.0001))) * vec2((1.0 / max(aspect, 0.0001)), 1.0)) * ring) * strength);
}

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

vec2 way(vec2 d, float flip_1) {
    return vec2(d.x, ((flip_1 > 0.5) ? -(d.y) : d.y));
}

float lens_hash(vec2 p) {
    vec3 q_1 = vec3(0.0);
    q_1 = fract((vec3(p.x, p.y, p.x) * 0.1031));
    vec3 _e9 = q_1;
    vec3 _e10 = q_1;
    vec3 _e11 = q_1;
    q_1 = (_e9 + vec3(dot(_e10, (_e11.yzx + vec3(33.33)))));
    float _e20 = q_1.x;
    float _e22 = q_1.y;
    float _e25 = q_1.z;
    return fract(((_e20 + _e22) * _e25));
}

float dirt_layer(vec2 p_1, float scale, float seed) {
    float v_1 = 0.0;
    int y_1 = -1;
    int x = 0;
    vec2 g = (p_1 * scale);
    vec2 c_3 = floor(g);
    vec2 f = fract(g);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e69 = y_1;
            y_1 = (_e69 + 1);
        }
        loop_init = false;
        int _e11 = y_1;
        if ((_e11 < 2)) {
        } else {
            break;
        }
        {
            x = -1;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e66 = x;
                    x = (_e66 + 1);
                }
                loop_init_1 = false;
                int _e16 = x;
                if ((_e16 < 2)) {
                } else {
                    break;
                }
                {
                    int _e18 = x;
                    int _e20 = y_1;
                    vec2 cell = vec2(float(_e18), float(_e20));
                    vec2 id = ((c_3 + cell) + vec2(seed));
                    float _e26 = lens_hash(id);
                    float _e31 = lens_hash((id + vec2(7.1, 2.3)));
                    float _e36 = lens_hash((id + vec2(3.7, 9.1)));
                    vec2 o = vec2(_e31, _e36);
                    float _e42 = lens_hash((id + vec2(11.3, 5.9)));
                    float r_1 = (0.25 + (0.55 * _e42));
                    float dd_1 = length(((cell + o) - f));
                    float _e50 = v_1;
                    v_1 = max(_e50, (((1.0 - smoothstep((r_1 * 0.3), r_1, dd_1)) * step(0.5, _e26)) * (0.35 + (0.65 * _e26))));
                }
            }
        }
    }
    float _e71 = v_1;
    return _e71;
}

vec3 display(vec3 c_1, vec4 filt) {
    vec3 light = vec3(0.0);
    if ((filt.x <= 0.5)) {
        return c_1;
    }
    light = max((c_1 * filt.z), vec3(0.0));
    if ((filt.y > 0.5)) {
        vec3 _e14 = light;
        vec3 _e15 = light;
        vec3 _e22 = light;
        vec3 _e23 = light;
        light = ((_e14 * ((2.51 * _e15) + vec3(0.03))) / ((_e22 * ((2.43 * _e23) + vec3(0.59))) + vec3(0.14)));
    }
    vec3 _e34 = light;
    vec3 light_4_ = clamp(_e34, vec3(0.0), vec3(1.0));
    vec3 low_5_ = (light_4_ * 12.92);
    vec3 high_6_ = ((1.055 * pow(light_4_, vec3(0.41666666))) - vec3(0.055));
    return vec3(((light_4_.x <= 0.0031308) ? low_5_.x : high_6_.x), ((light_4_.y <= 0.0031308) ? low_5_.y : high_6_.y), ((light_4_.z <= 0.0031308) ? low_5_.z : high_6_.z));
}

float noise(vec2 p_2) {
    return fract((sin(dot(p_2, vec2(12.9898, 78.233))) * 43758.547));
}

vec3 unprojected(Look u, vec2 sp_3, float z) {
    vec4 h = ((((u.inverse_view_proj0_ * ((sp_3.x * 2.0) - 1.0)) + (u.inverse_view_proj1_ * ((sp_3.y * 2.0) - 1.0))) + (u.inverse_view_proj2_ * z)) + u.inverse_view_proj3_);
    return ((h.xyz / vec3(max(abs(h.w), 1e-6))) * ((h.w >= 0.0) ? 1.0 : -1.0));
}

float water_wave(vec2 p_3, float t, vec4 w_1) {
    float k = (6.2831855 / max(w_1.z, 0.05));
    float c_4 = ((t * w_1.w) * k);
    return (w_1.y * (((0.6 * sin(((p_3.x * k) + c_4))) + (0.4 * sin((((p_3.y * k) * 0.71) - (c_4 * 1.3))))) + (0.25 * sin(((((p_3.x + p_3.y) * k) * 1.9) + (c_4 * 0.7))))));
}

vec4 graph_over(vec2 sg_uv, vec2 sg_screen, vec4 sg_input, float sg_time, vec4 sg_filt, float sg_flip, highp sampler2D sg_picture, highp sampler2D sg_first, highp sampler2D sg_second, highp sampler2D sg_third, highp sampler2D sg_fourth) {
    /*graph_over*/
}

void main() {
    S1_Corner corner_var = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec2 sp = vec2(0.0);
    float inside_picture = 1.0;
    vec3 col = vec3(0.0);
    vec2 cd = vec2(0.0);
    float dirt_mask = 0.0;
    float y = 0.0;
    float lens_dry = 1.0;
    vec2 wave = vec2(0.0);
    float optical_distance = 0.0;
    float immersed_fraction = 0.0;
    float coverage = 0.0;
    float rim = 0.0;
    float glint = 0.0;
    vec2 refract_offset = vec2(0.0);
    int iy = -1;
    int ix = 0;
    vec2 q = vec2(0.0);
    vec3 sheet_col = vec3(0.0);
    Look u_1 = u0;
    vec2 s = corner_var.at;
    sp = clamp((s + u_1.graph_frame.zw), vec2(0.0), vec2(1.0));
#if defined(PF_DISTORT)
    {
        vec2 _e16 = sp;
        vec2 _e19 = distorted(_e16, u_1.distort0_, u_1.distort1_);
        sp = _e19;
        float _e21 = sp.x;
        float _e25 = sp.x;
        float _e30 = sp.y;
        float _e35 = sp.y;
        inside_picture = (((step(0.0, _e21) * step(_e25, 1.0)) * step(0.0, _e30)) * step(_e35, 1.0));
    }
#endif
#if defined(PF_HAZE)
    {
        float t_1 = (u_1.graph_frame.x * u_1.haze.z);
        float _e52 = sp.y;
        float m = ((u_1.haze.w >= 0.999) ? 1.0 : (1.0 - smoothstep((u_1.haze.w - 0.12), u_1.haze.w, _e52)));
        float _e63 = sp.y;
        float _e73 = sp.x;
        float _e84 = sp.x;
        float _e94 = sp.y;
        vec2 nn = vec2(sin(((((_e63 * u_1.haze.y) * 6.2831855) + (t_1 * 3.1)) + sin((((_e73 * u_1.haze.y) * 2.3) + t_1)))), cos(((((_e84 * u_1.haze.y) * 4.7) - (t_1 * 2.3)) + sin((((_e94 * u_1.haze.y) * 3.1) - (t_1 * 0.7))))));
        vec2 _e107 = sp;
        sp = (_e107 + (((nn * u_1.haze.x) * u_1.px.xy) * m));
    }
#endif
#if defined(PF_SHOCK)
    {
        float aspect_1 = (u_1.px.y / u_1.px.x);
        vec2 _e122 = sp;
        vec2 _e123 = sp;
        vec2 _e127 = shock_offset(_e123, u_1.shock0_, u_1.shock_s.x, aspect_1);
        vec2 _e128 = sp;
        vec2 _e132 = shock_offset(_e128, u_1.shock1_, u_1.shock_s.y, aspect_1);
        vec2 _e134 = sp;
        vec2 _e138 = shock_offset(_e134, u_1.shock2_, u_1.shock_s.z, aspect_1);
        vec2 _e140 = sp;
        vec2 _e144 = shock_offset(_e140, u_1.shock3_, u_1.shock_s.w, aspect_1);
        sp = (_e122 + (((_e127 + _e132) + _e138) + _e144));
    }
#endif
#if defined(PF_DISTORT) || defined(PF_HAZE) || defined(PF_SHOCK)
    {
        vec2 _e148 = sp;
        sp = clamp(_e148, vec2(0.0), vec2(1.0));
    }
#endif
#if defined(PF_PIXELATE)
    {
        vec2 cell_1 = (u_1.px.xy * u_1.grade1_.w);
        vec2 _e160 = sp;
        sp = ((floor((_e160 / cell_1)) + vec2(0.5)) * cell_1);
    }
#endif
    vec2 _e167 = sp;
    vec2 _e170 = turned(_e167, u_1.px.z);
#if defined(PF_CA) || defined(PF_DISTORT)
    {
#if defined(PF_CA)
        {
            vec2 _e179 = cd;
            vec2 _e180 = sp;
            cd = (_e179 + ((_e180 - vec2(0.5)) * (u_1.vig.w * 0.012)));
        }
#endif
#if defined(PF_DISTORT)
        {
            vec2 _e191 = cd;
            vec2 _e192 = sp;
            cd = (_e191 + ((_e192 - vec2(0.5)) * (u_1.distort1_.z * 0.02)));
        }
#endif
        vec2 _e202 = cd;
        vec2 _e205 = way(_e202, u_1.px.z);
        cd = _e205;
        vec2 _e208 = cd;
        vec4 _e211 = textureLod(tex0, vec2((_e170 + _e208)), 0.0);
        vec4 _e216 = textureLod(tex0, vec2(_e170), 0.0);
        vec2 _e220 = cd;
        vec4 _e223 = textureLod(tex0, vec2((_e170 - _e220)), 0.0);
        col = vec3(_e211.x, _e216.y, _e223.z);
    }
#else
    {
        vec4 _e229 = textureLod(tex0, vec2(_e170), 0.0);
        col = _e229.xyz;
    }
#endif
#if defined(PF_SHARPEN)
    {
        vec2 o_1 = (u_1.px.xy * 0.66);
        vec4 _e240 = textureLod(tex0, vec2((_e170 + o_1)), 0.0);
        vec4 _e246 = textureLod(tex0, vec2((_e170 - o_1)), 0.0);
        vec3 n = ((_e240.xyz + _e246.xyz) * 0.5);
        vec3 _e251 = col;
        vec3 _e252 = col;
        col = max((_e251 + ((_e252 - n) * (u_1.bloom.w * 1.5))), vec3(0.0));
    }
#endif
#if defined(PF_TILT)
    {
        float _e265 = sp.y;
        float dy = abs((_e265 - u_1.tilt.x));
        float m_1 = smoothstep((u_1.tilt.y * 0.5), (((u_1.tilt.y * 0.5) + u_1.tilt.z) + 0.0001), dy);
        vec3 _e284 = col;
        vec4 _e288 = textureLod(tex2, vec2(_e170), 0.0);
)"
R"(        col = mix(_e284, _e288.xyz, m_1);
    }
#endif
#if defined(PF_BLOOM)
    {
        vec3 _e292 = col;
        vec4 _e296 = textureLod(tex1, vec2(_e170), 0.0);
        col = (_e292 + (_e296.xyz * u_1.bloom.xyz));
    }
#endif
#if defined(PF_SHAFTS)
    {
        vec3 _e303 = col;
        vec4 _e307 = textureLod(tex3, vec2(_e170), 0.0);
        col = (_e303 + (_e307.xyz * u_1.shafts.xyz));
    }
#endif
#if defined(PF_FLARE)
    {
#if defined(PF_DIRT_TEX)
        {
            vec4 _e325 = textureLod(tex11, vec2(vec2(s.x, (1.0 - s.y))), 0.0);
            dirt_mask = _e325.x;
        }
#else
        {
            vec2 p_7_ = (s * vec2((u_1.px.y / u_1.px.x), 1.0));
            float _e337 = dirt_layer(p_7_, 2.5, 1.0);
            float _e342 = dirt_layer(p_7_, 6.0, 13.0);
            float _e348 = dirt_layer(p_7_, 15.0, 29.0);
            dirt_mask = clamp((((_e337 * 0.6) + (_e342 * 0.45)) + (_e348 * 0.3)), 0.0, 1.0);
        }
#endif
        vec3 _e355 = col;
        vec4 _e359 = textureLod(tex10, vec2(_e170), 0.0);
        float _e366 = dirt_mask;
        col = (_e355 + ((_e359.xyz * u_1.flare.xyz) * (1.0 + (u_1.flare.w * _e366))));
#if defined(PF_BLOOM)
        {
            vec3 _e373 = col;
            vec4 _e377 = textureLod(tex1, vec2(_e170), 0.0);
            float _e384 = dirt_mask;
            col = (_e373 + ((_e377.xyz * u_1.bloom.xyz) * (u_1.flare.w * _e384)));
        }
#endif
    }
#endif
#if defined(PF_STREAKS)
    {
        vec3 _e389 = col;
        vec4 _e393 = textureLod(tex12, vec2(_e170), 0.0);
        col = (_e389 + (_e393.xyz * u_1.streaks.xyz));
    }
#endif
#if defined(PF_HALATION)
    {
        vec3 _e400 = col;
        vec4 _e404 = textureLod(tex13, vec2(_e170), 0.0);
        col = (_e400 + (_e404.xyz * u_1.halation.xyz));
    }
#endif
#if defined(PF_AUTO_EXPOSURE)
    {
        vec3 _e411 = col;
        vec4 _e417 = textureLod(tex9, vec2(vec2(0.5)), 0.0);
        col = (_e411 * clamp(_e417.x, 0.00024414, 4096.0));
    }
#endif
    vec3 _e423 = col;
    vec3 _e425 = display(_e423, u_1.filt);
    col = _e425;
#if defined(PF_GRADE)
    {
        vec3 _e427 = col;
        col = (_e427 * u_1.grade1_.xyz);
        vec3 _e433 = col;
        vec3 _e438 = col;
        col = (u_1.gain.xyz * (_e433 + (u_1.lift.xyz * (vec3(1.0) - _e438))));
        vec3 _e443 = col;
        col = pow(max(_e443, vec3(0.0)), u_1.gamma.xyz);
        vec3 _e450 = col;
        col = (((_e450 - vec3(0.5)) * u_1.grade0_.y) + vec3(0.5));
        vec3 _e460 = col;
        vec3 _e467 = col;
        col = mix(vec3(dot(_e460, vec3(0.2126, 0.7152, 0.0722))), _e467, u_1.grade0_.z);
        vec3 _e471 = col;
        col = clamp(_e471, vec3(0.0), vec3(1.0));
    }
#endif
#if defined(PF_LUT)
    {
        vec3 _e478 = col;
        vec3 c_5 = clamp(_e478, vec3(0.0), vec3(1.0));
        float n_1 = u_1.lut.x;
        float bz = (c_5.z * (n_1 - 1.0));
        float s0_ = floor(bz);
        float s1_ = min((s0_ + 1.0), (n_1 - 1.0));
        float x_2 = (((c_5.x * (n_1 - 1.0)) + 0.5) / (n_1 * n_1));
        y = (((c_5.y * (n_1 - 1.0)) + 0.5) / n_1);
        if ((u_1.lut.y > 0.5)) {
            float _e516 = y;
            y = (1.0 - _e516);
        }
        float _e523 = y;
        vec4 _e526 = textureLod(tex4, vec2(vec2((x_2 + (s0_ / n_1)), _e523)), 0.0);
        vec3 la = _e526.xyz;
        float _e532 = y;
        vec4 _e535 = textureLod(tex4, vec2(vec2((x_2 + (s1_ / n_1)), _e532)), 0.0);
        vec3 lb = _e535.xyz;
        vec3 _e537 = col;
        col = mix(_e537, mix(la, lb, (bz - s0_)), u_1.shafts.w);
    }
#endif
#if defined(PF_POSTERIZE)
    {
        vec3 _e544 = col;
        col = (floor(((_e544 * u_1.grade0_.w) + vec3(0.5))) / vec3(u_1.grade0_.w));
    }
#endif
#if defined(PF_VIGNETTE)
    {
        float aspect_2 = (u_1.px.y / u_1.px.x);
        vec2 d_2 = ((s - vec2(0.5)) * vec2(aspect_2, 1.0));
        float r_2 = (length(d_2) / length((vec2(aspect_2, 1.0) * 0.5)));
        float m_2 = smoothstep(mix(0.85, 0.0, u_1.gamma.w), 1.0, r_2);
        vec3 _e582 = col;
        col = mix(_e582, u_1.vig.xyz, (m_2 * u_1.lift.w));
    }
#endif
#if defined(PF_GRAIN)
    {
        vec2 g_1 = floor((s / (u_1.px.xy * u_1.filt.w)));
        vec3 _e597 = col;
        float _e605 = noise((g_1 + (u_1.px.w * vec2(17.0, 31.0))));
        col = (_e597 + vec3(((_e605 - 0.5) * u_1.gain.w)));
    }
#endif
    vec3 above_water = col;
#if defined(PF_UNDERWATER)
    {
        float phase = u_1.graph_frame.x;
        float pulse = u_1.graph_frame.y;
        float strength_1 = clamp(((u_1.underwater0_.w * u_1.underwater1_.z) + (pulse * 0.004)), 0.0, 0.02);
        wave = vec2(sin(((s.y * 31.0) + (phase * 2.7))), 0.0);
        if ((u_1.underwater2_.z > 1.5)) {
            vec2 _e646 = wave;
            wave = (_e646 + vec2((0.35 * sin(((s.x * 43.0) - (phase * 1.8)))), cos(((s.x * 27.0) + (phase * 2.1)))));
        }
        if ((u_1.underwater2_.z > 2.5)) {
            vec2 _e669 = wave;
            wave = (_e669 + vec2((0.16 * sin((((s.x + s.y) * 67.0) + (phase * 1.1)))), (0.12 * cos((((s.x - s.y) * 59.0) - phase)))));
        }
        vec2 _e692 = wave;
        vec2 _e696 = way((_e692 * strength_1), u_1.px.z);
        vec2 warped = clamp((_e170 + _e696), vec2(0.002), vec2(0.998));
        if ((strength_1 > 1e-5)) {
            vec4 _e708 = textureLod(tex0, vec2(warped), 0.0);
            vec3 warped_color = _e708.xyz;
            vec3 _e710 = col;
            vec4 _e714 = textureLod(tex0, vec2(_e170), 0.0);
            col = (_e710 + ((warped_color - _e714.xyz) * clamp((u_1.underwater0_.w + (pulse * 0.35)), 0.0, 1.0)));
        }
        optical_distance = min((u_1.underwater1_.y + 5.0), 120.0);
#if defined(PF_UNDERWATER_DEPTH)
        {
            vec2 _e739 = turned(s, u_1.px.z);
            vec4 _e741 = textureLod(tex14, vec2(_e739), 0.0);
            float raw_depth = _e741.x;
            if (((raw_depth < 0.9999) && (raw_depth >= 0.0))) {
                float ndc_z = ((u_1.underwater_camera.w > 0.5) ? raw_depth : ((raw_depth * 2.0) - 1.0));
                vec4 clip = vec4(((s * 2.0) - vec2(1.0)), ndc_z, 1.0);
                vec4 world_position = ((((u_1.inverse_view_proj0_ * clip.x) + (u_1.inverse_view_proj1_ * clip.y)) + (u_1.inverse_view_proj2_ * clip.z)) + (u_1.inverse_view_proj3_ * clip.w));
                if ((abs(world_position.w) > 1e-5)) {
                    vec3 hit_position = (world_position.xyz / vec3(world_position.w));
                    float start_depth = u_1.underwater2_.w;
                    float end_depth = (start_depth + (u_1.underwater_camera.y - hit_position.y));
                    if (((start_depth >= 0.0) && (end_depth >= 0.0))) {
                        immersed_fraction = 1.0;
                    } else {
                        if (((start_depth > 0.0) || (end_depth > 0.0))) {
                            immersed_fraction = (max(start_depth, end_depth) / max((abs(start_depth) + abs(end_depth)), 1e-5));
                        }
                    }
                    float _e818 = immersed_fraction;
                    optical_distance = clamp((length((hit_position - u_1.underwater_camera.xyz)) * _e818), 0.0, 120.0);
                }
            }
        }
#endif
        float _e826 = optical_distance;
        float extinction = (1.0 - exp((-(u_1.underwater1_.x) * _e826)));
        float scatter_weight = clamp(((u_1.underwater1_.w * u_1.underwater2_.y) * (0.2 + (0.8 * extinction))), 0.0, 1.0);
        float weight = clamp((u_1.underwater0_.w * max(0.12, (extinction + (scatter_weight * 0.25)))), 0.0, 1.0);
        vec3 _e855 = col;
        col = mix(_e855, u_1.underwater0_.xyz, weight);
        vec3 _e859 = col;
        col = (_e859 + (((u_1.underwater0_.xyz * scatter_weight) * u_1.underwater0_.w) * 0.06));
        vec3 _e869 = col;
        col = (_e869 * (1.0 - (u_1.underwater0_.w * clamp((u_1.underwater1_.y * 0.012), 0.0, 0.35))));
    }
#endif
#if defined(PF_WATERLINE)
    {
        float z_near = ((u_1.waterline1_.w > 0.5) ? 0.0 : -1.0);
        vec2 s1_1 = (s + vec2(0.0, u_1.px.y));
        vec3 _e896 = unprojected(u_1, s, z_near);
        vec3 _e898 = unprojected(u_1, s, 1.0);
        vec3 _e899 = unprojected(u_1, s1_1, z_near);
        vec3 _e901 = unprojected(u_1, s1_1, 1.0);
        vec3 d0_1 = normalize((_e898 - _e896));
        vec3 d1_1 = normalize((_e901 - _e899));
        float lens = u_1.waterline1_.y;
        float t_2 = u_1.graph_frame.x;
        vec3 l0_ = (u_1.underwater_camera.xyz + (d0_1 * lens));
        vec3 l1_ = (u_1.underwater_camera.xyz + (d1_1 * lens));
        float _e922 = water_wave(l0_.xz, t_2, u_1.waterline0_);
        float h0_ = ((u_1.waterline0_.x + _e922) - (d0_1.y * lens));
        float _e931 = water_wave(l1_.xz, t_2, u_1.waterline0_);
        float h1_ = ((u_1.waterline0_.x + _e931) - (d1_1.y * lens));
        float signed_px = (h0_ / max(abs((h1_ - h0_)), 1e-6));
        float wet = clamp(((signed_px * 0.5) + 0.5), 0.0, 1.0);
        vec3 _e948 = col;
        col = mix(above_water, _e948, wet);
        lens_dry = (1.0 - wet);
        float meniscus = u_1.waterline1_.x;
        if ((meniscus > 0.01)) {
            float band = (1.0 - smoothstep(0.0, meniscus, abs(signed_px)));
            float side = ((signed_px > 0.0) ? 1.0 : -1.0);
            vec2 _e977 = way(vec2(0.0, ((((side * band) * meniscus) * u_1.px.y) * 0.8)), u_1.px.z);
            vec2 bend_uv = clamp((_e170 + _e977), vec2(0.002), vec2(0.998));
            vec4 _e987 = textureLod(tex0, vec2(bend_uv), 0.0);
            vec3 bent = _e987.xyz;
            vec3 _e989 = col;
            col = mix(_e989, ((bent * 1.08) + vec3(0.05)), (band * 0.7));
            vec3 _e998 = col;
            col = (_e998 + ((vec3(0.22) * pow(band, 6.0)) * (0.4 + (0.6 * u_1.waterline1_.z))));
        }
    }
#endif
#if defined(PF_LENS_WATER)
    {
        vec2 lens_pixel = (u_1.px.xy * vec2(1.0, u_1.lens_water1_.w));
        float lens_age = u_1.lens_water1_.y;
        float sheet_t = ((u_1.lens_water2_.z > 0.001) ? clamp(((lens_age - (0.33 * u_1.lens_water2_.z)) / (0.67 * u_1.lens_water2_.z)), 0.0, 1.0) : 1.0);
        float _e1066 = lens_hash(vec2(floor((s.x * 9.0)), 3.0));
        float sheet_edge = (((0.035 * sin(((s.x * 23.0) + (lens_age * 3.0)))) + (0.02 * sin(((s.x * 57.0) - (lens_age * 5.0))))) + (0.05 * (_e1066 - 0.5)));
        float sheet_top = ((1.08 - (1.25 * pow(sheet_t, 1.6))) + (sheet_edge * (0.4 + sheet_t)));
        float in_sheet = ((smoothstep(0.0, 0.012, (sheet_top - s.y)) * clamp(u_1.lens_water2_.w, 0.0, 1.0)) * step(0.0001, u_1.lens_water2_.w));
        vec2 cell_size = max(((lens_pixel * u_1.lens_water0_.y) * 4.0), vec2(0.0001));
        vec2 moving = ((s / cell_size) + vec2(0.0, ((u_1.lens_water1_.y * u_1.lens_water1_.x) / max((u_1.lens_water0_.y * 4.0), 1.0))));
        vec2 cell_2 = floor(moving);
        vec2 local = fract(moving);
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e1226 = iy;
                iy = (_e1226 + 1);
            }
            loop_init_2 = false;
            int _e1136 = iy;
            if ((_e1136 < 2)) {
            } else {
                break;
            }
            {
                ix = -1;
                bool loop_init_3 = true;
                while(true) {
                    if (!loop_init_3) {
                        int _e1223 = ix;
                        ix = (_e1223 + 1);
                    }
                    loop_init_3 = false;
                    int _e1141 = ix;
                    if ((_e1141 < 2)) {
                    } else {
                        break;
                    }
                    {
                        int _e1143 = ix;
                        int _e1145 = iy;
                        vec2 neighbour = vec2(float(_e1143), float(_e1145));
                        vec2 id_1 = (cell_2 + neighbour);
                        float _e1153 = lens_hash((id_1 + vec2(73.1, 19.7)));
)"
R"(                        if ((_e1153 > u_1.lens_water0_.z)) {
                            continue;
                        }
                        float _e1157 = lens_hash(id_1);
                        float _e1162 = lens_hash((id_1 + vec2(17.0, 29.0)));
                        vec2 centre = vec2(_e1157, _e1162);
                        float _e1168 = lens_hash((id_1 + vec2(39.2, 5.7)));
                        float size = (0.22 + (0.78 * _e1168));
                        q = ((((local - neighbour) - centre) * 4.0) / vec2(size));
                        float _e1181 = q.y;
                        float _e1183 = q.y;
                        q.y = (_e1181 * ((_e1183 > 0.0) ? 0.7 : 1.05));
                        vec2 _e1190 = q;
                        vec2 _e1191 = q;
                        float radius = dot(_e1190, _e1191);
                        float c_6 = (1.0 - smoothstep(0.65, 1.0, radius));
                        float _e1198 = coverage;
                        if ((c_6 > _e1198)) {
                            coverage = c_6;
                            vec2 _e1200 = q;
                            refract_offset = ((_e1200 * (1.0 - clamp(radius, 0.0, 1.0))) * size);
                            rim = (c_6 * smoothstep(0.5, 0.95, radius));
                            float _e1212 = rim;
                            float _e1214 = q.x;
                            float _e1217 = q.y;
                            glint = (_e1212 * max(0.0, (-(_e1214) + _e1217)));
                        }
                    }
                }
            }
        }
        if ((u_1.lens_water2_.x > 0.001)) {
            vec2 big_cell = max(((lens_pixel * u_1.lens_water0_.y) * vec2(10.0, 30.0)), vec2(0.0001));
            vec2 slide = ((s / big_cell) + vec2(0.0, (((lens_age * u_1.lens_water1_.x) * 1.2) / max((u_1.lens_water0_.y * 30.0), 1.0))));
            vec2 bid = floor(slide);
            vec2 bl = fract(slide);
            float _e1264 = lens_hash((bid + vec2(5.3, 91.1)));
            if ((_e1264 < (u_1.lens_water2_.x * 0.55))) {
                float _e1270 = lens_hash(bid);
                float ph = (_e1270 * 6.2831);
                float centre_1 = ((0.5 + (0.26 * sin(((bl.y * 5.0) + ph)))) + (0.09 * sin(((bl.y * 13.0) + (ph * 1.7)))));
                float _e1296 = lens_hash((bid + vec2(2.0, 7.0)));
                float width = (0.05 * (0.6 + (0.8 * _e1296)));
                float along = clamp(((bl.y - 0.12) / 0.8), 0.0, 1.0);
                float w_2 = (width * mix(1.0, 0.45, along));
                float d_3 = (bl.x - centre_1);
                float tube = (((1.0 - smoothstep((w_2 * 0.5), w_2, abs(d_3))) * step(0.12, bl.y)) * (1.0 - smoothstep(0.75, 0.95, bl.y)));
                float hr = (width * 1.8);
                vec2 hq = vec2(((bl.x - ((0.5 + (0.26 * sin(((0.12 * 5.0) + ph)))) + (0.09 * sin(((0.12 * 13.0) + (ph * 1.7)))))) / hr), ((bl.y - 0.12) / ((hr * big_cell.x) / big_cell.y)));
                float hd = dot(hq, hq);
                float head = (1.0 - smoothstep(0.55, 1.0, hd));
                float c2_ = max(tube, head);
                float _e1370 = coverage;
                if ((c2_ > _e1370)) {
                    coverage = c2_;
                    float nx = clamp((d_3 / max(w_2, 0.0001)), -1.0, 1.0);
                    refract_offset = ((tube > head) ? vec2(((nx * 1.3) * (1.0 - ((0.5 * nx) * nx))), 0.0) : (hq * (1.0 - clamp(hd, 0.0, 1.0))));
                    rim = ((tube > head) ? ((tube * smoothstep(0.35, 1.0, abs(nx))) * 0.9) : (head * smoothstep(0.5, 0.95, hd)));
                    float _e1409 = glint;
                    glint = max(_e1409, ((tube > head) ? ((tube * smoothstep(0.1, 0.8, -(nx))) * 0.9) : (head * smoothstep(0.2, 0.8, (max(0.0, (-(hq.x) + hq.y)) * 0.6)))));
                }
            }
        }
        float film = (pow(max(0.0, sin(((s.x * 53.0) + sin(((s.y * 11.0) + ((u_1.lens_water1_.y * u_1.lens_water1_.x) / max(u_1.lens_water0_.y, 1.0))))))), 12.0) * u_1.lens_water1_.z);
        vec2 _e1459 = refract_offset;
        float _e1460 = coverage;
        vec2 offset = ((((_e1459 * _e1460) + vec2((film * 0.25), (film * 0.08))) * u_1.lens_water0_.w) * lens_pixel);
        float _e1474 = lens_dry;
        float lens_amount = ((u_1.lens_water0_.x * _e1474) * (1.0 - in_sheet));
        vec4 _e1482 = textureLod(tex0, vec2(_e170), 0.0);
        vec3 original = _e1482.xyz;
        vec2 _e1488 = way(offset, u_1.px.z);
        vec4 _e1496 = textureLod(tex0, vec2(clamp((_e170 + _e1488), vec2(0.002), vec2(0.998))), 0.0);
        vec3 bent_1 = _e1496.xyz;
        vec3 _e1498 = col;
        col = (_e1498 + ((bent_1 - original) * lens_amount));
        vec3 _e1502 = col;
        float _e1503 = rim;
        col = (_e1502 * (1.0 - ((0.055 * _e1503) * lens_amount)));
        vec3 _e1510 = col;
        float _e1513 = glint;
        col = (_e1510 + ((vec3(0.035) * _e1513) * lens_amount));
        vec3 _e1517 = col;
        float _e1522 = glint;
        col = (_e1517 + ((((vec3(1.0, 0.96, 0.86) * pow(_e1522, 3.0)) * u_1.lens_water2_.y) * 0.8) * lens_amount));
        if ((in_sheet > 0.001)) {
            float fy = (s.y * u_1.lens_water1_.w);
            vec2 flow_n = ((0.6 * vec2(sin((((fy * 90.0) + (lens_age * 16.0)) + (sin((s.x * 41.0)) * 1.5))), cos((((s.x * 83.0) - (fy * 37.0)) + (lens_age * 9.0))))) + (0.4 * vec2(sin((((s.x * 173.0) + (fy * 121.0)) + (lens_age * 21.0))), sin((((fy * 157.0) - (s.x * 61.0)) + (lens_age * 17.0))))));
            float edge_band = (1.0 - smoothstep(0.0, 0.03, abs((sheet_top - s.y))));
            vec2 sheet_offset = ((((flow_n * 1.1) + vec2(0.0, (-2.2 * edge_band))) * lens_pixel) * u_1.lens_water0_.w);
            vec4 _e1611 = textureLod(tex0, vec2(_e170), 0.0);
            vec3 sheet_original = _e1611.xyz;
            vec2 _e1617 = way(sheet_offset, u_1.px.z);
            vec4 _e1625 = textureLod(tex0, vec2(clamp((_e170 + _e1617), vec2(0.002), vec2(0.998))), 0.0);
            vec3 sheet_bent = _e1625.xyz;
            vec3 _e1627 = col;
            sheet_col = (_e1627 + (sheet_bent - sheet_original));
            float streak = (pow(clamp((0.5 + (0.5 * sin((((s.x * 61.0) + (flow_n.x * 2.2)) + (lens_age * 2.0))))), 0.0, 1.0), 24.0) * clamp((0.5 + (0.5 * flow_n.y)), 0.0, 1.0));
            vec3 _e1660 = sheet_col;
            sheet_col = (_e1660 + ((vec3(0.2, 0.21, 0.21) * streak) * (0.4 + (0.6 * u_1.lens_water2_.y))));
            vec3 _e1674 = sheet_col;
            vec3 _e1675 = sheet_col;
            sheet_col = mix(_e1674, ((_e1675 * vec3(0.88, 0.94, 0.97)) + vec3(0.02, 0.03, 0.035)), 0.6);
            vec3 _e1688 = sheet_col;
            sheet_col = (_e1688 + ((vec3(0.3) * pow(edge_band, 3.0)) * (0.5 + (0.5 * u_1.lens_water2_.y))));
            vec3 _e1702 = sheet_col;
            sheet_col = (_e1702 * (1.0 - (0.18 * smoothstep(0.03, 0.0, abs(((sheet_top - 0.04) - s.y))))));
            vec3 _e1716 = col;
            vec3 _e1717 = sheet_col;
            float _e1718 = lens_dry;
            col = mix(_e1716, _e1717, ((in_sheet * _e1718) * clamp((u_1.lens_water0_.x * 1.4), 0.0, 1.0)));
        }
    }
#endif
#if defined(PF_FADE)
    {
        vec3 _e1730 = col;
        col = mix(_e1730, u_1.fade.xyz, u_1.fade.w);
    }
#endif
#if defined(PF_LETTERBOX)
    {
        if (((s.y < (u_1.lbox.w * 0.5)) || (s.y > (1.0 - (u_1.lbox.w * 0.5))))) {
            col = u_1.lbox.xyz;
        }
    }
#endif
    vec3 _e1754 = col;
    float _e1755 = inside_picture;
    col = (_e1754 * _e1755);
    vec3 _e1757 = col;
    float _e1764 = noise(((s * 1931.0) + vec2(u_1.px.w)));
    col = (_e1757 + vec3(((_e1764 - 0.5) / 255.0)));
#if defined(PF_GRAPH)
    {
        vec3 _e1772 = col;
        vec4 _e1790 = graph_over(s, s, vec4(_e1772, 1.0), u_1.graph_frame.x, u_1.filt, u_1.px.z, tex0, tex5, tex6, tex7, tex8);
        _fs2p_location0 = _e1790;
        return;
    }
#endif
    vec3 _e1791 = col;
    _fs2p_location0 = vec4(clamp(_e1791, vec3(0.0), vec3(1.0)), 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct Look {
    float4 px;
    float4 grade0;
    float4 grade1;
    float4 lift;
    float4 gamma;
    float4 gain;
    float4 filt;
    float4 vig;
    float4 bloom;
    float4 shafts;
    float4 tilt;
    float4 fade;
    float4 lut;
    float4 lbox;
    float4 graph_frame;
    float4 underwater0;
    float4 underwater1;
    float4 underwater2;
    float4 inverse_view_proj0;
    float4 inverse_view_proj1;
    float4 inverse_view_proj2;
    float4 inverse_view_proj3;
    float4 underwater_camera;
    float4 lens_water0;
    float4 lens_water1;
    float4 lens_water2;
    float4 waterline0;
    float4 waterline1;
    float4 distort0;
    float4 distort1;
    float4 haze;
    float4 shock0;
    float4 shock1;
    float4 shock2;
    float4 shock3;
    float4 shock_s;
    float4 flare;
    float4 streaks;
    float4 halation;
};

inline __attribute__((always_inline)) S1_Corner corner(float2 at) {
    return S1_Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

struct screen_vertex_in {
    float2 at [[attribute(0)]];
};

vertex S1_Corner screen_vertex(screen_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return corner(at);
}

inline __attribute__((always_inline)) float2 distorted(float2 sp, float4 d0, float4 d1) {
    float2 c = (sp - float2(0.5f)) * 2.0f / max(d0.z, 0.0001f);
    if (d0.y > 0.0001f) {
        float2 v = c * d1.xy;
        float dd = d0.y;
        float view_dist = 1.0f + dd;
        float hyp = v.x * v.x + view_dist * view_dist;
        float isect_d = v.x * dd;
        float discrim = max(hyp - isect_d * isect_d, 0.0f);
        float cyl_minus_d = ((-isect_d) * v.x + view_dist * sqrt(discrim)) / hyp;
        float cyl = cyl_minus_d + dd;
        v = v * (cyl / view_dist) / max(cyl - dd, 0.0001f);
        c = v / max(d1.xy, float2(0.0001f));
    }
    float2 a = c * float2(d0.w, 1.0f);
    float r2 = dot(a, a) / (d0.w * d0.w + 1.0f);
    c = c * (1.0f + d0.x * r2);
    return c * 0.5f + float2(0.5f);
}

inline __attribute__((always_inline)) float2 shock_offset(float2 sp, float4 w, float strength, float aspect) {
    if ((w.z <= 0.0f) || (strength == 0.0f)) {
        return float2(0.0f);
    }
    float2 d = (sp - w.xy) * float2(aspect, 1.0f);
    float r = length(d);
    float x = (r - w.z) / max(w.w, 0.0001f);
    float ring = exp((-x) * x * 3.0f) * x;
    return d / max(r, 0.0001f) * float2(1.0f / max(aspect, 0.0001f), 1.0f) * ring * strength;
}

inline __attribute__((always_inline)) float2 turned(float2 at, float flip) {
    return float2(at.x, select(at.y, 1.0f - at.y, flip > 0.5f));
}

inline __attribute__((always_inline)) float2 way(float2 d, float flip) {
    return float2(d.x, select(d.y, -d.y, flip > 0.5f));
}

inline __attribute__((always_inline)) float lens_hash(float2 p) {
    float3 q = fract(float3(p.x, p.y, p.x) * 0.1031f);
    q = q + dot(q, q.yzx + 33.33f);
    return fract((q.x + q.y) * q.z);
}

inline __attribute__((always_inline)) float dirt_layer(float2 p, float scale, float seed) {
    float2 g = p * scale;
    float2 c = floor(g);
    float2 f = fract(g);
    float v = float(0.0f);
    for (int y = (-1), y_end1 = 2; y < y_end1; y++) {
        for (int x = (-1), x_end2 = 2; x < x_end2; x++) {
            float2 cell = float2(float(x), float(y));
            float2 id = c + cell + float2(seed);
            float h = lens_hash(id);
            float2 o = float2(lens_hash(id + float2(7.1f, 2.3f)), lens_hash(id + float2(3.7f, 9.1f)));
            float r = 0.25f + 0.55f * lens_hash(id + float2(11.3f, 5.9f));
            float dd = length(cell + o - f);
            v = max(v, (1.0f - smoothstep(r * 0.3f, r, dd)) * step(0.5f, h) * (0.35f + 0.65f * h));
        }
    }
    return v;
}

inline __attribute__((always_inline)) float smudges(float2 p) {
    return clamp(dirt_layer(p, 2.5f, 1.0f) * 0.6f + dirt_layer(p, 6.0f, 13.0f) * 0.45f + dirt_layer(p, 15.0f, 29.0f) * 0.3f, 0.0f, 1.0f);
}

inline __attribute__((always_inline)) float3 to_srgb(float3 light) {
    float3 low = light * 12.92f;
    float3 high = 1.055f * powr(light, float3(1.0f / 2.4f)) - 0.055f;
    return float3(select(high.x, low.x, light.x <= 0.0031308f), select(high.y, low.y, light.y <= 0.0031308f), select(high.z, low.z, light.z <= 0.0031308f));
}

inline __attribute__((always_inline)) float3 display(float3 c, float4 filt) {
    if (filt.x <= 0.5f) {
        return c;
    }
    float3 light = max(c * filt.z, float3(0.0f));
    if (filt.y > 0.5f) {
        light = light * (2.51f * light + 0.03f) / (light * (2.43f * light + 0.59f) + 0.14f);
    }
    return to_srgb(clamp(light, float3(0.0f), float3(1.0f)));
}

inline __attribute__((always_inline)) float noise(float2 p) {
    return fract(sin(dot(p, float2(12.9898f, 78.233f))) * 43758.547f);
}

inline __attribute__((always_inline)) float3 unprojected(Look u, float2 sp, float z) {
    float4 h = u.inverse_view_proj0 * (sp.x * 2.0f - 1.0f) + u.inverse_view_proj1 * (sp.y * 2.0f - 1.0f) + u.inverse_view_proj2 * z + u.inverse_view_proj3;
    return h.xyz / max(abs(h.w), 1e-6f) * select(-1.0f, 1.0f, h.w >= 0.0f);
}

inline __attribute__((always_inline)) float water_wave(float2 p, float t, float4 w) {
    float k = 6.2831855f / max(w.z, 0.05f);
    float c = t * w.w * k;
    return w.y * (0.6f * sin(p.x * k + c) + 0.4f * sin(p.y * k * 0.71f - c * 1.3f) + 0.25f * sin((p.x + p.y) * k * 1.9f + c * 0.7f));
}

inline __attribute__((always_inline)) float4 graph_over(float2 sg_uv, float2 sg_screen, float4 sg_input, float sg_time, float4 sg_filt, float sg_flip, texture2d<float> sg_picture, sampler sg_picture_sampler, texture2d<float> sg_first, sampler sg_first_sampler, texture2d<float> sg_second, sampler sg_second_sampler, texture2d<float> sg_third, sampler sg_third_sampler, texture2d<float> sg_fourth, sampler sg_fourth_sampler) {
    /*graph_over*/
}

fragment float4 composite(S1_Corner corner_var [[stage_in]], constant Look& u [[buffer(1)]]
#if (defined(PF_CA) || defined(PF_DISTORT)) || (!(defined(PF_CA) || defined(PF_DISTORT))) || (defined(PF_SHARPEN)) || (defined(PF_UNDERWATER)) || (defined(PF_WATERLINE)) || (defined(PF_LENS_WATER)) || (defined(PF_GRAPH))
    , texture2d<float> scene [[texture(0)]]
#endif
#if (defined(PF_CA) || defined(PF_DISTORT)) || (!(defined(PF_CA) || defined(PF_DISTORT))) || (defined(PF_SHARPEN)) || (defined(PF_UNDERWATER)) || (defined(PF_WATERLINE)) || (defined(PF_LENS_WATER)) || (defined(PF_GRAPH))
    , sampler scene_sampler [[sampler(0)]]
#endif
#if (defined(PF_BLOOM)) || ((defined(PF_FLARE)) && (defined(PF_BLOOM)))
    , texture2d<float> glow [[texture(1)]]
#endif
#if (defined(PF_BLOOM)) || ((defined(PF_FLARE)) && (defined(PF_BLOOM)))
    , sampler glow_sampler [[sampler(1)]]
#endif
#if defined(PF_TILT)
    , texture2d<float> soft [[texture(2)]]
#endif
#if defined(PF_TILT)
    , sampler soft_sampler [[sampler(2)]]
#endif
#if defined(PF_SHAFTS)
    , texture2d<float> rays [[texture(3)]]
#endif
#if defined(PF_SHAFTS)
    , sampler rays_sampler [[sampler(3)]]
#endif
#if defined(PF_LUT)
    , texture2d<float> table [[texture(4)]]
#endif
#if defined(PF_LUT)
    , sampler table_sampler [[sampler(4)]]
#endif
#if defined(PF_GRAPH)
    , texture2d<float> first [[texture(5)]]
#endif
#if defined(PF_GRAPH)
    , sampler first_sampler [[sampler(5)]]
#endif
#if defined(PF_GRAPH)
    , texture2d<float> second [[texture(6)]]
#endif
#if defined(PF_GRAPH)
    , sampler second_sampler [[sampler(6)]]
#endif
#if defined(PF_GRAPH)
    , texture2d<float> third [[texture(7)]]
#endif
#if defined(PF_GRAPH)
    , sampler third_sampler [[sampler(7)]]
#endif
#if defined(PF_GRAPH)
    , texture2d<float> fourth [[texture(8)]]
#endif
#if defined(PF_GRAPH)
    , sampler fourth_sampler [[sampler(8)]]
#endif
#if defined(PF_AUTO_EXPOSURE)
    , texture2d<float> exposure [[texture(9)]]
#endif
#if defined(PF_AUTO_EXPOSURE)
    , sampler exposure_sampler [[sampler(9)]]
#endif
#if defined(PF_FLARE)
    , texture2d<float> ghosts [[texture(10)]]
#endif
#if defined(PF_FLARE)
    , sampler ghosts_sampler [[sampler(10)]]
#endif
#if (defined(PF_FLARE)) && (defined(PF_DIRT_TEX))
    , texture2d<float> dirt [[texture(11)]]
#endif
#if (defined(PF_FLARE)) && (defined(PF_DIRT_TEX))
    , sampler dirt_sampler [[sampler(11)]]
#endif
#if defined(PF_STREAKS)
    , texture2d<float> lines [[texture(12)]]
#endif
#if defined(PF_STREAKS)
    , sampler lines_sampler [[sampler(12)]]
#endif
#if defined(PF_HALATION)
    , texture2d<float> halo [[texture(13)]]
#endif
#if defined(PF_HALATION)
    , sampler halo_sampler [[sampler(13)]]
#endif
#if (defined(PF_UNDERWATER)) && (defined(PF_UNDERWATER_DEPTH))
    , texture2d<float> depths [[texture(14)]]
#endif
#if (defined(PF_UNDERWATER)) && (defined(PF_UNDERWATER_DEPTH))
    , sampler depths_sampler [[sampler(14)]]
#endif
    ) {
    float2 s = corner_var.at;
    float2 sp = clamp(s + u.graph_frame.zw, float2(0.0f), float2(1.0f));
    float inside_picture = float(1.0f);
#if defined(PF_DISTORT)
    {
        sp = distorted(sp, u.distort0, u.distort1);
        inside_picture = step(0.0f, sp.x) * step(sp.x, 1.0f) * step(0.0f, sp.y) * step(sp.y, 1.0f);
    }
#endif
#if defined(PF_HAZE)
    {
        float t = u.graph_frame.x * u.haze.z;
        float m = select(1.0f - smoothstep(u.haze.w - 0.12f, u.haze.w, sp.y), 1.0f, u.haze.w >= 0.999f);
        float2 nn = float2(sin(sp.y * u.haze.y * 6.2831855f + t * 3.1f + sin(sp.x * u.haze.y * 2.3f + t)), cos(sp.x * u.haze.y * 4.7f - t * 2.3f + sin(sp.y * u.haze.y * 3.1f - t * 0.7f)));
        sp = sp + nn * u.haze.x * u.px.xy * m;
    }
#endif
#if defined(PF_SHOCK)
    {
        float aspect = u.px.y / u.px.x;
        sp = sp + (shock_offset(sp, u.shock0, u.shock_s.x, aspect) + shock_offset(sp, u.shock1, u.shock_s.y, aspect) + shock_offset(sp, u.shock2, u.shock_s.z, aspect) + shock_offset(sp, u.shock3, u.shock_s.w, aspect));
    }
#endif
#if defined(PF_DISTORT) || defined(PF_HAZE) || defined(PF_SHOCK)
    {
        sp = clamp(sp, float2(0.0f), float2(1.0f));
    }
#endif
#if defined(PF_PIXELATE)
    {
        float2 cell = u.px.xy * u.grade1.w;
        sp = (floor(sp / cell) + 0.5f) * cell;
    }
#endif
    float2 uv = turned(sp, u.px.z);
    float3 col = float3(0.0f);
#if defined(PF_CA) || defined(PF_DISTORT)
    {
        float2 cd = float2(0.0f);
#if defined(PF_CA)
        {
            cd = cd + (sp - 0.5f) * (u.vig.w * 0.012f);
        }
#endif
#if defined(PF_DISTORT)
        {
            cd = cd + (sp - 0.5f) * (u.distort1.z * 0.02f);
        }
#endif
        cd = way(cd, u.px.z);
        col = float3(scene.sample(scene_sampler, uv + cd, level(0.0f)).x, scene.sample(scene_sampler, uv, level(0.0f)).y, scene.sample(scene_sampler, uv - cd, level(0.0f)).z);
    }
#else
    {
        col = scene.sample(scene_sampler, uv, level(0.0f)).xyz;
    }
#endif
#if defined(PF_SHARPEN)
    {
        float2 o = u.px.xy * 0.66f;
        float3 n = (scene.sample(scene_sampler, uv + o, level(0.0f)).xyz + scene.sample(scene_sampler, uv - o, level(0.0f)).xyz) * 0.5f;
        col = max(col + (col - n) * (u.bloom.w * 1.5f), float3(0.0f));
    }
#endif
#if defined(PF_TILT)
    {
        float dy = abs(sp.y - u.tilt.x);
        float m = smoothstep(u.tilt.y * 0.5f, u.tilt.y * 0.5f + u.tilt.z + 0.0001f, dy);
        col = mix(col, soft.sample(soft_sampler, uv, level(0.0f)).xyz, m);
    }
#endif
#if defined(PF_BLOOM)
    {
        col = col + glow.sample(glow_sampler, uv, level(0.0f)).xyz * u.bloom.xyz;
    }
#endif
#if defined(PF_SHAFTS)
    {
        col = col + rays.sample(rays_sampler, uv, level(0.0f)).xyz * u.shafts.xyz;
    }
#endif
#if defined(PF_FLARE)
    {
        float dirt_mask = float(0.0f);
#if defined(PF_DIRT_TEX)
        {
            dirt_mask = dirt.sample(dirt_sampler, float2(s.x, 1.0f - s.y), level(0.0f)).x;
        }
#else
        {
            dirt_mask = smudges(s * float2(u.px.y / u.px.x, 1.0f));
        }
#endif
)"
R"(        col = col + ghosts.sample(ghosts_sampler, uv, level(0.0f)).xyz * u.flare.xyz * (1.0f + u.flare.w * dirt_mask);
#if defined(PF_BLOOM)
        {
            col = col + glow.sample(glow_sampler, uv, level(0.0f)).xyz * u.bloom.xyz * (u.flare.w * dirt_mask);
        }
#endif
    }
#endif
#if defined(PF_STREAKS)
    {
        col = col + lines.sample(lines_sampler, uv, level(0.0f)).xyz * u.streaks.xyz;
    }
#endif
#if defined(PF_HALATION)
    {
        col = col + halo.sample(halo_sampler, uv, level(0.0f)).xyz * u.halation.xyz;
    }
#endif
#if defined(PF_AUTO_EXPOSURE)
    {
        col = col * clamp(exposure.sample(exposure_sampler, float2(0.5f), level(0.0f)).x, 0.00024414f, 4096.0f);
    }
#endif
    col = display(col, u.filt);
#if defined(PF_GRADE)
    {
        col = col * u.grade1.xyz;
        col = u.gain.xyz * (col + u.lift.xyz * (float3(1.0f) - col));
        col = powr(max(col, float3(0.0f)), u.gamma.xyz);
        col = (col - float3(0.5f)) * u.grade0.y + float3(0.5f);
        col = mix(float3(dot(col, float3(0.2126f, 0.7152f, 0.0722f))), col, u.grade0.z);
        col = clamp(col, float3(0.0f), float3(1.0f));
    }
#endif
#if defined(PF_LUT)
    {
        float3 c = clamp(col, float3(0.0f), float3(1.0f));
        float n = u.lut.x;
        float bz = c.z * (n - 1.0f);
        float s0 = floor(bz);
        float s1 = min(s0 + 1.0f, n - 1.0f);
        float x = (c.x * (n - 1.0f) + 0.5f) / (n * n);
        float y = (c.y * (n - 1.0f) + 0.5f) / n;
        if (u.lut.y > 0.5f) {
            y = 1.0f - y;
        }
        float3 la = table.sample(table_sampler, float2(x + s0 / n, y), level(0.0f)).xyz;
        float3 lb = table.sample(table_sampler, float2(x + s1 / n, y), level(0.0f)).xyz;
        col = mix(col, mix(la, lb, bz - s0), u.shafts.w);
    }
#endif
#if defined(PF_POSTERIZE)
    {
        col = floor(col * u.grade0.w + float3(0.5f)) / u.grade0.w;
    }
#endif
#if defined(PF_VIGNETTE)
    {
        float aspect = u.px.y / u.px.x;
        float2 d = (s - float2(0.5f)) * float2(aspect, 1.0f);
        float r = length(d) / length(float2(aspect, 1.0f) * 0.5f);
        float m = smoothstep(mix(0.85f, 0.0f, u.gamma.w), 1.0f, r);
        col = mix(col, u.vig.xyz, m * u.lift.w);
    }
#endif
#if defined(PF_GRAIN)
    {
        float2 g = floor(s / (u.px.xy * u.filt.w));
        col = col + float3((noise(g + u.px.w * float2(17.0f, 31.0f)) - 0.5f) * u.gain.w);
    }
#endif
    float lens_dry = float(1.0f);
    float3 above_water = col;
#if defined(PF_UNDERWATER)
    {
        float phase = u.graph_frame.x;
        float pulse = u.graph_frame.y;
        float strength = clamp(u.underwater0.w * u.underwater1.z + pulse * 0.004f, 0.0f, 0.02f);
        float2 wave = float2(sin(s.y * 31.0f + phase * 2.7f), 0.0f);
        if (u.underwater2.z > 1.5f) {
            wave = wave + float2(0.35f * sin(s.x * 43.0f - phase * 1.8f), cos(s.x * 27.0f + phase * 2.1f));
        }
        if (u.underwater2.z > 2.5f) {
            wave = wave + float2(0.16f * sin((s.x + s.y) * 67.0f + phase * 1.1f), 0.12f * cos((s.x - s.y) * 59.0f - phase));
        }
        float2 warped = clamp(uv + way(wave * strength, u.px.z), float2(0.002f), float2(0.998f));
        if (strength > 1e-5f) {
            float3 warped_color = scene.sample(scene_sampler, warped, level(0.0f)).xyz;
            col = col + (warped_color - scene.sample(scene_sampler, uv, level(0.0f)).xyz) * clamp(u.underwater0.w + pulse * 0.35f, 0.0f, 1.0f);
        }
        float optical_distance = min(u.underwater1.y + 5.0f, 120.0f);
#if defined(PF_UNDERWATER_DEPTH)
        {
            float raw_depth = depths.sample(depths_sampler, turned(s, u.px.z), level(0.0f)).x;
            if ((raw_depth < 0.9999f) && (raw_depth >= 0.0f)) {
                float ndc_z = select(raw_depth * 2.0f - 1.0f, raw_depth, u.underwater_camera.w > 0.5f);
                float4 clip = float4(s * 2.0f - 1.0f, ndc_z, 1.0f);
                float4 world_position = u.inverse_view_proj0 * clip.x + u.inverse_view_proj1 * clip.y + u.inverse_view_proj2 * clip.z + u.inverse_view_proj3 * clip.w;
                if (abs(world_position.w) > 1e-5f) {
                    float3 hit_position = world_position.xyz / world_position.w;
                    float start_depth = u.underwater2.w;
                    float end_depth = start_depth + (u.underwater_camera.y - hit_position.y);
                    float immersed_fraction = float(0.0f);
                    if ((start_depth >= 0.0f) && (end_depth >= 0.0f)) {
                        immersed_fraction = 1.0f;
                    } else if ((start_depth > 0.0f) || (end_depth > 0.0f)) {
                        immersed_fraction = max(start_depth, end_depth) / max(abs(start_depth) + abs(end_depth), 1e-5f);
                    }
                    optical_distance = clamp(length(hit_position - u.underwater_camera.xyz) * immersed_fraction, 0.0f, 120.0f);
                }
            }
        }
#endif
        float extinction = 1.0f - exp((-u.underwater1.x) * optical_distance);
        float scatter_weight = clamp(u.underwater1.w * u.underwater2.y * (0.2f + 0.8f * extinction), 0.0f, 1.0f);
        float weight = clamp(u.underwater0.w * max(0.12f, extinction + scatter_weight * 0.25f), 0.0f, 1.0f);
        col = mix(col, u.underwater0.xyz, weight);
        col = col + u.underwater0.xyz * scatter_weight * u.underwater0.w * 0.06f;
        col = col * (1.0f - u.underwater0.w * clamp(u.underwater1.y * 0.012f, 0.0f, 0.35f));
    }
#endif
#if defined(PF_WATERLINE)
    {
        float z_near = select(-1.0f, 0.0f, u.waterline1.w > 0.5f);
        float2 s1 = s + float2(0.0f, u.px.y);
        float3 n0 = unprojected(u, s, z_near);
        float3 f0 = unprojected(u, s, 1.0f);
        float3 n1 = unprojected(u, s1, z_near);
        float3 f1 = unprojected(u, s1, 1.0f);
        float3 d0 = normalize(f0 - n0);
        float3 d1 = normalize(f1 - n1);
        float lens = u.waterline1.y;
        float t = u.graph_frame.x;
        float3 l0 = u.underwater_camera.xyz + d0 * lens;
        float3 l1 = u.underwater_camera.xyz + d1 * lens;
        float h0 = u.waterline0.x + water_wave(l0.xz, t, u.waterline0) - d0.y * lens;
        float h1 = u.waterline0.x + water_wave(l1.xz, t, u.waterline0) - d1.y * lens;
        float signed_px = h0 / max(abs(h1 - h0), 1e-6f);
        float wet = clamp(signed_px * 0.5f + 0.5f, 0.0f, 1.0f);
        col = mix(above_water, col, wet);
        lens_dry = 1.0f - wet;
        float meniscus = u.waterline1.x;
        if (meniscus > 0.01f) {
            float band = 1.0f - smoothstep(0.0f, meniscus, abs(signed_px));
            float side = select(-1.0f, 1.0f, signed_px > 0.0f);
            float2 bend_uv = clamp(uv + way(float2(0.0f, side * band * meniscus * u.px.y * 0.8f), u.px.z), float2(0.002f), float2(0.998f));
            float3 bent = scene.sample(scene_sampler, bend_uv, level(0.0f)).xyz;
            col = mix(col, bent * 1.08f + float3(0.05f), band * 0.7f);
            col = col + float3(0.22f) * powr(band, 6.0f) * (0.4f + 0.6f * u.waterline1.z);
        }
    }
#endif
#if defined(PF_LENS_WATER)
    {
        float2 lens_pixel = u.px.xy * float2(1.0f, u.lens_water1.w);
        float lens_age = u.lens_water1.y;
        float sheet_t = select(1.0f, clamp((lens_age - 0.33f * u.lens_water2.z) / (0.67f * u.lens_water2.z), 0.0f, 1.0f), u.lens_water2.z > 0.001f);
        float sheet_edge = 0.035f * sin(s.x * 23.0f + lens_age * 3.0f) + 0.02f * sin(s.x * 57.0f - lens_age * 5.0f) + 0.05f * (lens_hash(float2(floor(s.x * 9.0f), 3.0f)) - 0.5f);
        float sheet_top = 1.08f - 1.25f * powr(sheet_t, 1.6f) + sheet_edge * (0.4f + sheet_t);
        float in_sheet = smoothstep(0.0f, 0.012f, sheet_top - s.y) * clamp(u.lens_water2.w, 0.0f, 1.0f) * step(0.0001f, u.lens_water2.w);
        float2 cell_size = max(lens_pixel * u.lens_water0.y * 4.0f, float2(0.0001f));
        float2 moving = s / cell_size + float2(0.0f, u.lens_water1.y * u.lens_water1.x / max(u.lens_water0.y * 4.0f, 1.0f));
        float2 cell = floor(moving);
        float2 local = fract(moving);
        float coverage = float(0.0f);
        float rim = float(0.0f);
        float glint = float(0.0f);
        float2 refract_offset = float2(0.0f);
        for (int iy = (-1), iy_end3 = 2; iy < iy_end3; iy++) {
            for (int ix = (-1), ix_end4 = 2; ix < ix_end4; ix++) {
                float2 neighbour = float2(float(ix), float(iy));
                float2 id = cell + neighbour;
                float seed = lens_hash(id + float2(73.1f, 19.7f));
                if (seed > u.lens_water0.z) {
                    continue;
                }
                float2 centre = float2(lens_hash(id), lens_hash(id + float2(17.0f, 29.0f)));
                float size_ = 0.22f + 0.78f * lens_hash(id + float2(39.2f, 5.7f));
                float2 q = (local - neighbour - centre) * 4.0f / size_;
                q.y *= select(1.05f, 0.7f, q.y > 0.0f);
                float radius = dot(q, q);
                float c = 1.0f - smoothstep(0.65f, 1.0f, radius);
                if (c > coverage) {
                    coverage = c;
                    refract_offset = q * (1.0f - clamp(radius, 0.0f, 1.0f)) * size_;
                    rim = c * smoothstep(0.5f, 0.95f, radius);
                    glint = rim * max(0.0f, (-q.x) + q.y);
                }
            }
        }
        if (u.lens_water2.x > 0.001f) {
            float2 big_cell = max(lens_pixel * u.lens_water0.y * float2(10.0f, 30.0f), float2(0.0001f));
            float2 slide = s / big_cell + float2(0.0f, lens_age * u.lens_water1.x * 1.2f / max(u.lens_water0.y * 30.0f, 1.0f));
            float2 bid = floor(slide);
            float2 bl = fract(slide);
            if (lens_hash(bid + float2(5.3f, 91.1f)) < u.lens_water2.x * 0.55f) {
                float ph = lens_hash(bid) * 6.2831f;
                float centre = 0.5f + 0.26f * sin(bl.y * 5.0f + ph) + 0.09f * sin(bl.y * 13.0f + ph * 1.7f);
                float width = 0.05f * (0.6f + 0.8f * lens_hash(bid + float2(2.0f, 7.0f)));
                float head_y = float(0.12f);
                float along = clamp((bl.y - head_y) / 0.8f, 0.0f, 1.0f);
                float w = width * mix(1.0f, 0.45f, along);
                float d = bl.x - centre;
                float tube = (1.0f - smoothstep(w * 0.5f, w, abs(d))) * step(head_y, bl.y) * (1.0f - smoothstep(0.75f, 0.95f, bl.y));
                float hr = width * 1.8f;
                float2 hq = float2((bl.x - (0.5f + 0.26f * sin(head_y * 5.0f + ph) + 0.09f * sin(head_y * 13.0f + ph * 1.7f))) / hr, (bl.y - head_y) / (hr * big_cell.x / big_cell.y));
                float hd = dot(hq, hq);
                float head = 1.0f - smoothstep(0.55f, 1.0f, hd);
                float c2 = max(tube, head);
                if (c2 > coverage) {
                    coverage = c2;
                    float nx = clamp(d / max(w, 0.0001f), -1.0f, 1.0f);
                    refract_offset = select(hq * (1.0f - clamp(hd, 0.0f, 1.0f)), float2(nx * 1.3f * (1.0f - 0.5f * nx * nx), 0.0f), tube > head);
                    rim = select(head * smoothstep(0.5f, 0.95f, hd), tube * smoothstep(0.35f, 1.0f, abs(nx)) * 0.9f, tube > head);
                    glint = max(glint, select(head * smoothstep(0.2f, 0.8f, max(0.0f, (-hq.x) + hq.y) * 0.6f), tube * smoothstep(0.1f, 0.8f, -nx) * 0.9f, tube > head));
                }
            }
        }
        float film = powr(max(0.0f, sin(s.x * 53.0f + sin(s.y * 11.0f + u.lens_water1.y * u.lens_water1.x / max(u.lens_water0.y, 1.0f)))), 12.0f) * u.lens_water1.z;
        float2 offset = (refract_offset * coverage + float2(film * 0.25f, film * 0.08f)) * u.lens_water0.w * lens_pixel;
        float lens_amount = u.lens_water0.x * lens_dry * (1.0f - in_sheet);
        float3 original = scene.sample(scene_sampler, uv, level(0.0f)).xyz;
        float3 bent = scene.sample(scene_sampler, clamp(uv + way(offset, u.px.z), float2(0.002f), float2(0.998f)), level(0.0f)).xyz;
)"
R"(        col = col + (bent - original) * lens_amount;
        col = col * (1.0f - 0.055f * rim * lens_amount);
        col = col + float3(0.035f) * glint * lens_amount;
        col = col + float3(1.0f, 0.96f, 0.86f) * powr(glint, 3.0f) * u.lens_water2.y * 0.8f * lens_amount;
        if (in_sheet > 0.001f) {
            float fy = s.y * u.lens_water1.w;
            float2 flow_n = 0.6f * float2(sin(fy * 90.0f + lens_age * 16.0f + sin(s.x * 41.0f) * 1.5f), cos(s.x * 83.0f - fy * 37.0f + lens_age * 9.0f)) + 0.4f * float2(sin(s.x * 173.0f + fy * 121.0f + lens_age * 21.0f), sin(fy * 157.0f - s.x * 61.0f + lens_age * 17.0f));
            float edge_band = 1.0f - smoothstep(0.0f, 0.03f, abs(sheet_top - s.y));
            float2 sheet_offset = (flow_n * 1.1f + float2(0.0f, (-2.2f) * edge_band)) * lens_pixel * u.lens_water0.w;
            float3 sheet_original = scene.sample(scene_sampler, uv, level(0.0f)).xyz;
            float3 sheet_bent = scene.sample(scene_sampler, clamp(uv + way(sheet_offset, u.px.z), float2(0.002f), float2(0.998f)), level(0.0f)).xyz;
            float3 sheet_col = col + (sheet_bent - sheet_original);
            float streak = powr(clamp(0.5f + 0.5f * sin(s.x * 61.0f + flow_n.x * 2.2f + lens_age * 2.0f), 0.0f, 1.0f), 24.0f) * clamp(0.5f + 0.5f * flow_n.y, 0.0f, 1.0f);
            sheet_col = sheet_col + float3(0.2f, 0.21f, 0.21f) * streak * (0.4f + 0.6f * u.lens_water2.y);
            sheet_col = mix(sheet_col, sheet_col * float3(0.88f, 0.94f, 0.97f) + float3(0.02f, 0.03f, 0.035f), 0.6f);
            sheet_col = sheet_col + float3(0.3f) * powr(edge_band, 3.0f) * (0.5f + 0.5f * u.lens_water2.y);
            sheet_col = sheet_col * (1.0f - 0.18f * smoothstep(0.03f, 0.0f, abs(sheet_top - 0.04f - s.y)));
            col = mix(col, sheet_col, in_sheet * lens_dry * clamp(u.lens_water0.x * 1.4f, 0.0f, 1.0f));
        }
    }
#endif
#if defined(PF_FADE)
    {
        col = mix(col, u.fade.xyz, u.fade.w);
    }
#endif
#if defined(PF_LETTERBOX)
    {
        if ((s.y < u.lbox.w * 0.5f) || (s.y > 1.0f - u.lbox.w * 0.5f)) {
            col = u.lbox.xyz;
        }
    }
#endif
    col = col * inside_picture;
    col = col + float3((noise(s * 1931.0f + u.px.w) - 0.5f) / 255.0f);
#if defined(PF_GRAPH)
    {
        return graph_over(s, s, float4(col, 1.0f), u.graph_frame.x, u.filt, u.px.z, scene, scene_sampler, first, first_sampler, second, second_sampler, third, third_sampler, fourth, fourth_sampler);
    }
#endif
    return float4(clamp(col, float3(0.0f), float3(1.0f)), 1.0f);
}
)");

} // namespace nemi::render::prisma_composite
