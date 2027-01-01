// Made by tools/fledge/shaders.py from physical_sky.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::physical_sky {

inline constexpr const char* kVertex = R"(
struct Sky {
    mat4x4 from_clip;
    mat4x4 sun_projection;
    vec4 screen;
    vec4 world;
    vec4 sun;
    vec4 sun_colour;
    vec4 kind;
    vec4 layer;
    vec4 weather;
    vec4 steps;
    vec4 options;
    vec4 x_axis;
    vec4 y_axis;
    vec4 z_axis;
    vec4 moon;
    vec4 moon_light;
    vec4 stars;
    vec4 glow;
    vec4 shaft_map;
    vec4 globe;
    vec4 dust;
    vec4 ground;
};
struct S1_Air {
    vec4 kind;
    vec4 globe;
    vec4 dust;
    vec4 ground;
};
struct S2_Night {
    vec4 x_axis;
    vec4 y_axis;
    vec4 z_axis;
    vec4 moon;
    vec4 moon_light;
    vec4 stars;
    vec4 glow;
};
struct Corner {
    vec4 position;
    vec2 screen;
    vec3 sunlight;
    vec3 moonlight;
    vec3 around;
};
layout(std140) uniform U0 { Sky u0; };

layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;
smooth out vec3 _vs2fs_location1;
smooth out vec3 _vs2fs_location2;
smooth out vec3 _vs2fs_location3;

S1_Air air_of(Sky sky_var) {
    return S1_Air(sky_var.kind, sky_var.globe, sky_var.dust, sky_var.ground);
}

vec2 ball(vec3 o, vec3 d, float r) {
    float b = dot(o, d);
    float h_1 = ((b * b) - (dot(o, o) - (r * r)));
    if ((h_1 < 0.0)) {
        return vec2(1.0, -1.0);
    }
    return vec2((-(b) - sqrt(h_1)), (-(b) + sqrt(h_1)));
}

vec2 thinner(vec3 p, S1_Air air) {
    return exp((vec2(-(max((length(p) - air.globe.x), 0.0))) / air.globe.zw));
}

vec3 air_loss(S1_Air air_1) {
    return (vec3(5.802e-6, 1.3558e-5, 3.31e-5) * air_1.kind.x);
}

vec3 haze_loss(S1_Air air_2) {
    return (vec3(3.996e-6) * air_2.kind.y);
}

vec3 to_sun(float height, vec3 sun, S1_Air air_3) {
    vec2 all_ = vec2(0.0);
    int j = 0;
    vec3 p_9 = vec3(0.0, (air_3.globe.x + max(height, 1.0)), 0.0);
    vec2 _e13 = ball(p_9, sun, air_3.globe.x);
    if ((_e13.x > 0.0)) {
        return vec3(0.0);
    }
    vec2 _e21 = ball(p_9, sun, air_3.globe.y);
    float step_size = (max(_e21.y, 0.0) / 8.0);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e47 = j;
            j = (_e47 + 1);
        }
        loop_init = false;
        int _e33 = j;
        if ((_e33 < 8)) {
        } else {
            break;
        }
        {
            vec2 _e35 = all_;
            int _e36 = j;
            vec2 _e43 = thinner((p_9 + (sun * ((float(_e36) + 0.5) * step_size))), air_3);
            all_ = (_e35 + (_e43 * step_size));
        }
    }
    vec3 _e49 = air_loss(air_3);
    float _e52 = all_.x;
    vec3 _e54 = haze_loss(air_3);
    float _e58 = all_.y;
    return exp(((-(_e49) * _e52) - ((_e54 * 1.1) * _e58)));
}

vec3 moonlight(S2_Night night, S1_Air a, float height_1) {
    if (((night.moon_light.w < 0.5) || (night.moon_light.z <= 0.0))) {
        return vec3(0.0);
    }
    vec3 _e16 = to_sun(height_1, night.moon.xyz, a);
    vec3 left_1 = (_e16 * night.moon_light.z);
    return ((vec3(0.72, 0.84, 1.0) * left_1) * ((night.moon_light.y * pow(night.moon_light.x, 1.5)) * 0.25));
}

S2_Night night_of(Sky sky_var_1) {
    return S2_Night(sky_var_1.x_axis, sky_var_1.y_axis, sky_var_1.z_axis, sky_var_1.moon, sky_var_1.moon_light, sky_var_1.stars, sky_var_1.glow);
}

float phase(float along, float g) {
    return ((1.0 - (g * g)) / (12.566371 * pow(max(((1.0 + (g * g)) - ((2.0 * g) * along)), 0.001), 1.5)));
}

vec3 sky(vec3 eye, vec3 way, vec3 sun_1, S1_Air air_4, float steps) {
    vec2 all_1 = vec2(0.0);
    vec3 from_air = vec3(0.0);
    vec3 from_haze = vec3(0.0);
    int i_2 = 0;
    vec2 there_1 = vec2(0.0);
    int j_1 = 0;
    vec3 c_1 = vec3(0.0);
    vec3 o_2 = vec3(0.0, (air_4.globe.x + max(eye.y, 1.0)), 0.0);
    vec2 _e16 = ball(o_2, way, air_4.globe.y);
    if ((_e16.y <= 0.0)) {
        return vec3(0.0);
    }
    vec2 _e24 = ball(o_2, way, air_4.globe.x);
    float step_size_1 = (((_e24.x > 0.0) ? min(_e16.y, _e24.x) : _e16.y) / steps);
    vec3 _e34 = air_loss(air_4);
    vec3 _e35 = haze_loss(air_4);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e135 = i_2;
            i_2 = (_e135 + 1);
        }
        loop_init_1 = false;
        int _e48 = i_2;
        if ((_e48 < 20)) {
        } else {
            break;
        }
        {
            int _e50 = i_2;
            if ((float(_e50) >= steps)) {
                break;
            }
            int _e53 = i_2;
            vec3 p_10 = (o_2 + (way * ((float(_e53) + 0.5) * step_size_1)));
            vec2 _e60 = thinner(p_10, air_4);
            vec2 _e61 = all_1;
            all_1 = (_e61 + ((_e60 * step_size_1) * 0.5));
            vec2 _e68 = ball(p_10, sun_1, air_4.globe.x);
            if ((_e68.x <= 0.0)) {
                vec2 _e74 = ball(p_10, sun_1, air_4.globe.y);
                float far = (max(_e74.y, 0.0) / 4.0);
                there_1 = vec2(0.0);
                j_1 = 0;
                bool loop_init_2 = true;
                while(true) {
                    if (!loop_init_2) {
                        int _e100 = j_1;
                        j_1 = (_e100 + 1);
                    }
                    loop_init_2 = false;
                    int _e86 = j_1;
                    if ((_e86 < 4)) {
                    } else {
                        break;
                    }
                    {
                        vec2 _e88 = there_1;
                        int _e89 = j_1;
                        vec2 _e96 = thinner((p_10 + (sun_1 * ((float(_e89) + 0.5) * far))), air_4);
                        there_1 = (_e88 + (_e96 * far));
                    }
                }
                float _e104 = all_1.x;
                float _e106 = there_1.x;
                float _e112 = all_1.y;
                float _e114 = there_1.y;
                vec3 left_2 = exp(((-(_e34) * (_e104 + _e106)) - ((_e35 * 1.1) * (_e112 + _e114))));
                vec3 _e119 = from_air;
                from_air = (_e119 + (left_2 * (_e60.x * step_size_1)));
                vec3 _e124 = from_haze;
                from_haze = (_e124 + (left_2 * (_e60.y * step_size_1)));
            }
            vec2 _e129 = all_1;
            all_1 = (_e129 + ((_e60 * step_size_1) * 0.5));
        }
    }
    float along_1 = dot(way, sun_1);
    vec3 _e140 = from_air;
    vec3 _e148 = from_haze;
    float _e154 = phase(along_1, 0.76);
    c_1 = (air_4.kind.z * (((_e140 * _e34) * (0.0596831 * (1.0 + (along_1 * along_1)))) + ((_e148 * (_e35 * air_4.dust.xyz)) * _e154)));
    float _e161 = all_1.x;
    float _e166 = all_1.y;
    vec3 left_3 = exp(((-(_e34) * _e161) - ((_e35 * 1.1) * _e166)));
    if ((_e24.x <= 0.0)) {
        vec3 _e173 = c_1;
        c_1 = (_e173 + ((air_4.kind.z * smoothstep(0.999988, 0.99999034, along_1)) * left_3));
    } else {
        if ((dot(air_4.ground.xyz, air_4.ground.xyz) > 0.0)) {
            float lit_1 = max(dot(normalize((o_2 + (way * _e24.x))), sun_1), 0.0);
            if ((lit_1 > 0.0)) {
                vec3 _e198 = c_1;
                vec3 _e208 = to_sun(0.0, sun_1, air_4);
                c_1 = (_e198 + ((((air_4.kind.z * air_4.ground.xyz) * (0.3183099 * lit_1)) * _e208) * left_3));
            }
        }
    }
    vec3 _e212 = c_1;
    return _e212;
}

vec3 from_clip(Sky sky_var_4, vec2 p_6, float z) {
    vec4 at_2 = (sky_var_4.from_clip * vec4(((p_6 * 2.0) - vec2(1.0)), (((z * sky_var_4.screen.w) + 1.0) - sky_var_4.screen.w), 1.0));
    return (at_2.xyz / vec3(at_2.w));
}

void main() {
    vec2 at = _p2vs_location0;
    Sky sky_var_6 = u0;
    float foot = sky_var_6.layer.x;
    S1_Air _e5 = air_of(sky_var_6);
    S1_Air without_land = S1_Air(sky_var_6.kind, sky_var_6.globe, sky_var_6.dust, vec4(0.0));
    vec3 _e24 = to_sun(foot, sky_var_6.sun.xyz, _e5);
    S2_Night _e26 = night_of(sky_var_6);
    vec3 _e27 = moonlight(_e26, _e5, foot);
    vec3 _e39 = sky(vec3(0.0, foot, 0.0), vec3(0.0, 1.0, 0.0), sky_var_6.sun.xyz, without_land, sky_var_6.steps.x);
    Corner _tmp_return = Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)), (sky_var_6.sun_colour.xyz * _e24), _e27, ((_e39 * sky_var_6.sun_colour.xyz) * 0.65));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.screen;
    _vs2fs_location1 = _tmp_return.sunlight;
    _vs2fs_location2 = _tmp_return.moonlight;
    _vs2fs_location3 = _tmp_return.around;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Sky {
    mat4x4 from_clip;
    mat4x4 sun_projection;
    vec4 screen;
    vec4 world;
    vec4 sun;
    vec4 sun_colour;
    vec4 kind;
    vec4 layer;
    vec4 weather;
    vec4 steps;
    vec4 options;
    vec4 x_axis;
    vec4 y_axis;
    vec4 z_axis;
    vec4 moon;
    vec4 moon_light;
    vec4 stars;
    vec4 glow;
    vec4 shaft_map;
    vec4 globe;
    vec4 dust;
    vec4 ground;
};
struct S1_Air {
    vec4 kind;
    vec4 globe;
    vec4 dust;
    vec4 ground;
};
struct S2_Night {
    vec4 x_axis;
    vec4 y_axis;
    vec4 z_axis;
    vec4 moon;
    vec4 moon_light;
    vec4 stars;
    vec4 glow;
};
struct Corner {
    vec4 position;
    vec2 screen;
    vec3 sunlight;
    vec3 moonlight;
    vec3 around;
};
layout(std140) uniform U0 { Sky u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

uniform highp sampler2D tex3;

uniform highp sampler2D tex4;

smooth in vec2 _vs2fs_location0;
smooth in vec3 _vs2fs_location1;
smooth in vec3 _vs2fs_location2;
smooth in vec3 _vs2fs_location3;
layout(location = 0) out vec4 _fs2p_location0;

S1_Air air_of(Sky sky_var) {
    return S1_Air(sky_var.kind, sky_var.globe, sky_var.dust, sky_var.ground);
}

vec2 ball(vec3 o, vec3 d, float r) {
    float b = dot(o, d);
    float h_1 = ((b * b) - (dot(o, o) - (r * r)));
    if ((h_1 < 0.0)) {
        return vec2(1.0, -1.0);
    }
    return vec2((-(b) - sqrt(h_1)), (-(b) + sqrt(h_1)));
}

vec2 thinner(vec3 p, S1_Air air) {
    return exp((vec2(-(max((length(p) - air.globe.x), 0.0))) / air.globe.zw));
}

vec3 air_loss(S1_Air air_1) {
    return (vec3(5.802e-6, 1.3558e-5, 3.31e-5) * air_1.kind.x);
}

vec3 haze_loss(S1_Air air_2) {
    return (vec3(3.996e-6) * air_2.kind.y);
}

vec3 to_sun(float height, vec3 sun, S1_Air air_3) {
    vec2 all_ = vec2(0.0);
    int j = 0;
    vec3 p_9 = vec3(0.0, (air_3.globe.x + max(height, 1.0)), 0.0);
    vec2 _e13 = ball(p_9, sun, air_3.globe.x);
    if ((_e13.x > 0.0)) {
        return vec3(0.0);
    }
    vec2 _e21 = ball(p_9, sun, air_3.globe.y);
    float step_size = (max(_e21.y, 0.0) / 8.0);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e47 = j;
            j = (_e47 + 1);
        }
        loop_init = false;
        int _e33 = j;
        if ((_e33 < 8)) {
        } else {
            break;
        }
        {
            vec2 _e35 = all_;
            int _e36 = j;
            vec2 _e43 = thinner((p_9 + (sun * ((float(_e36) + 0.5) * step_size))), air_3);
            all_ = (_e35 + (_e43 * step_size));
        }
    }
    vec3 _e49 = air_loss(air_3);
    float _e52 = all_.x;
    vec3 _e54 = haze_loss(air_3);
    float _e58 = all_.y;
    return exp(((-(_e49) * _e52) - ((_e54 * 1.1) * _e58)));
}

vec3 moonlight(S2_Night night, S1_Air a, float height_1) {
    if (((night.moon_light.w < 0.5) || (night.moon_light.z <= 0.0))) {
        return vec3(0.0);
    }
    vec3 _e16 = to_sun(height_1, night.moon.xyz, a);
    vec3 left_1 = (_e16 * night.moon_light.z);
    return ((vec3(0.72, 0.84, 1.0) * left_1) * ((night.moon_light.y * pow(night.moon_light.x, 1.5)) * 0.25));
}

S2_Night night_of(Sky sky_var_1) {
    return S2_Night(sky_var_1.x_axis, sky_var_1.y_axis, sky_var_1.z_axis, sky_var_1.moon, sky_var_1.moon_light, sky_var_1.stars, sky_var_1.glow);
}

float phase(float along, float g) {
    return ((1.0 - (g * g)) / (12.566371 * pow(max(((1.0 + (g * g)) - ((2.0 * g) * along)), 0.001), 1.5)));
}

vec3 sky(vec3 eye, vec3 way, vec3 sun_1, S1_Air air_4, float steps) {
    vec2 all_1 = vec2(0.0);
    vec3 from_air = vec3(0.0);
    vec3 from_haze = vec3(0.0);
    int i_2 = 0;
    vec2 there_1 = vec2(0.0);
    int j_1 = 0;
    vec3 c_1 = vec3(0.0);
    vec3 o_2 = vec3(0.0, (air_4.globe.x + max(eye.y, 1.0)), 0.0);
    vec2 _e16 = ball(o_2, way, air_4.globe.y);
    if ((_e16.y <= 0.0)) {
        return vec3(0.0);
    }
    vec2 _e24 = ball(o_2, way, air_4.globe.x);
    float step_size_1 = (((_e24.x > 0.0) ? min(_e16.y, _e24.x) : _e16.y) / steps);
    vec3 _e34 = air_loss(air_4);
    vec3 _e35 = haze_loss(air_4);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e135 = i_2;
            i_2 = (_e135 + 1);
        }
        loop_init_1 = false;
        int _e48 = i_2;
        if ((_e48 < 20)) {
        } else {
            break;
        }
        {
            int _e50 = i_2;
            if ((float(_e50) >= steps)) {
                break;
            }
            int _e53 = i_2;
            vec3 p_10 = (o_2 + (way * ((float(_e53) + 0.5) * step_size_1)));
            vec2 _e60 = thinner(p_10, air_4);
            vec2 _e61 = all_1;
            all_1 = (_e61 + ((_e60 * step_size_1) * 0.5));
            vec2 _e68 = ball(p_10, sun_1, air_4.globe.x);
            if ((_e68.x <= 0.0)) {
                vec2 _e74 = ball(p_10, sun_1, air_4.globe.y);
                float far = (max(_e74.y, 0.0) / 4.0);
                there_1 = vec2(0.0);
                j_1 = 0;
                bool loop_init_2 = true;
                while(true) {
                    if (!loop_init_2) {
                        int _e100 = j_1;
                        j_1 = (_e100 + 1);
                    }
                    loop_init_2 = false;
                    int _e86 = j_1;
                    if ((_e86 < 4)) {
                    } else {
                        break;
                    }
                    {
                        vec2 _e88 = there_1;
                        int _e89 = j_1;
                        vec2 _e96 = thinner((p_10 + (sun_1 * ((float(_e89) + 0.5) * far))), air_4);
                        there_1 = (_e88 + (_e96 * far));
                    }
                }
                float _e104 = all_1.x;
                float _e106 = there_1.x;
                float _e112 = all_1.y;
                float _e114 = there_1.y;
                vec3 left_2 = exp(((-(_e34) * (_e104 + _e106)) - ((_e35 * 1.1) * (_e112 + _e114))));
                vec3 _e119 = from_air;
                from_air = (_e119 + (left_2 * (_e60.x * step_size_1)));
                vec3 _e124 = from_haze;
                from_haze = (_e124 + (left_2 * (_e60.y * step_size_1)));
            }
            vec2 _e129 = all_1;
            all_1 = (_e129 + ((_e60 * step_size_1) * 0.5));
        }
    }
    float along_1 = dot(way, sun_1);
    vec3 _e140 = from_air;
    vec3 _e148 = from_haze;
    float _e154 = phase(along_1, 0.76);
    c_1 = (air_4.kind.z * (((_e140 * _e34) * (0.0596831 * (1.0 + (along_1 * along_1)))) + ((_e148 * (_e35 * air_4.dust.xyz)) * _e154)));
    float _e161 = all_1.x;
    float _e166 = all_1.y;
    vec3 left_3 = exp(((-(_e34) * _e161) - ((_e35 * 1.1) * _e166)));
    if ((_e24.x <= 0.0)) {
        vec3 _e173 = c_1;
        c_1 = (_e173 + ((air_4.kind.z * smoothstep(0.999988, 0.99999034, along_1)) * left_3));
    } else {
        if ((dot(air_4.ground.xyz, air_4.ground.xyz) > 0.0)) {
            float lit_1 = max(dot(normalize((o_2 + (way * _e24.x))), sun_1), 0.0);
            if ((lit_1 > 0.0)) {
                vec3 _e198 = c_1;
                vec3 _e208 = to_sun(0.0, sun_1, air_4);
                c_1 = (_e198 + ((((air_4.kind.z * air_4.ground.xyz) * (0.3183099 * lit_1)) * _e208) * left_3));
            }
        }
    }
    vec3 _e212 = c_1;
    return _e212;
}

vec2 in_layer(vec3 o_1, vec3 way_1, vec4 layer, float reach) {
    if ((abs(way_1.y) < 1e-5)) {
        return (((o_1.y >= layer.x) && (o_1.y <= (layer.x + layer.y))) ? vec2(0.0, reach) : vec2(1.0, -1.0));
    }
    float a_2 = ((layer.x - o_1.y) / way_1.y);
    float b_1 = (((layer.x + layer.y) - o_1.y) / way_1.y);
    return vec2(max(0.0, min(a_2, b_1)), min(reach, max(a_2, b_1)));
}

float random(vec3 at_1) {
    vec3 p_1 = vec3(0.0);
    p_1 = fract((at_1 * 0.1031));
    vec3 _e5 = p_1;
    vec3 _e6 = p_1;
    vec3 _e7 = p_1;
    p_1 = (_e5 + vec3(dot(_e6, (_e7.yzx + vec3(33.33)))));
    float _e16 = p_1.x;
    float _e18 = p_1.y;
    float _e21 = p_1.z;
    return fract(((_e16 + _e18) * _e21));
}

float noise(vec3 p_2) {
    vec3 i_4 = floor(p_2);
    vec3 d_1 = (p_2 - i_4);
    vec3 f = ((d_1 * d_1) * (vec3(3.0) - (2.0 * d_1)));
    float _e10 = random(i_4);
    float _e16 = random((i_4 + vec3(1.0, 0.0, 0.0)));
    float _e24 = random((i_4 + vec3(0.0, 1.0, 0.0)));
    float _e30 = random((i_4 + vec3(1.0, 1.0, 0.0)));
    float low = mix(mix(_e10, _e16, f.x), mix(_e24, _e30, f.x), f.y);
    float _e40 = random((i_4 + vec3(0.0, 0.0, 1.0)));
    float _e46 = random((i_4 + vec3(1.0, 0.0, 1.0)));
    float _e54 = random((i_4 + vec3(0.0, 1.0, 1.0)));
    float _e58 = random((i_4 + vec3(1.0)));
    float high = mix(mix(_e40, _e46, f.x), mix(_e54, _e58, f.x), f.y);
    return mix(low, high, f.z);
}

float cloud(vec3 p_3, vec4 layer_1, vec2 wind) {
    float n = 0.0;
    float h_2 = ((p_3.y - layer_1.x) / layer_1.y);
    if ((((h_2 <= 0.0) || (h_2 >= 1.0)) || (layer_1.w <= 0.0))) {
        return 0.0;
    }
    vec3 q = (((p_3 + vec3(wind.x, 0.0, wind.y)) / vec3(layer_1.z)) * vec3(1.0, 2.0, 1.0));
    float least = (1.0 - layer_1.w);
    float _e34 = noise(q);
    n = (0.57 * _e34);
    float _e38 = n;
    if (((_e38 + 0.430001) < least)) {
        return 0.0;
    }
    float _e43 = n;
    float _e46 = noise((q * 2.03));
    n = (_e43 + (0.28 * _e46));
    float _e50 = n;
    if (((_e50 + 0.150001) < least)) {
        return 0.0;
    }
    float _e55 = n;
    float _e58 = noise((q * 4.11));
    n = (_e55 + (0.15 * _e58));
    float _e62 = n;
    if ((_e62 < least)) {
        return 0.0;
    }
    float _e65 = n;
    float _e69 = noise((q * 9.3));
    return ((clamp((((_e65 - least) - (0.12 * _e69)) / 0.2), 0.0, 1.0) * smoothstep(0.0, 0.18, h_2)) * (1.0 - smoothstep(0.65, 1.0, h_2)));
}

float through_clouds(vec3 p_4, vec3 to_light, Sky sky_var_2, vec2 wind_1) {
    float all_2 = 0.0;
    int j_2 = 0;
    if ((to_light.y <= 0.0)) {
        return 0.0;
    }
    vec2 _e10 = in_layer(p_4, to_light, sky_var_2.layer, 50000.0);
    if ((_e10.y <= _e10.x)) {
        return 1.0;
    }
    float step_size_2 = ((_e10.y - _e10.x) / sky_var_2.steps.z);
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e51 = j_2;
            j_2 = (_e51 + 1);
        }
        loop_init_3 = false;
        int _e26 = j_2;
        if ((_e26 < 6)) {
        } else {
            break;
        }
        {
            int _e28 = j_2;
            if ((float(_e28) >= sky_var_2.steps.z)) {
                break;
            }
            float _e33 = all_2;
            int _e35 = j_2;
            float _e44 = cloud((p_4 + (to_light * (_e10.x + ((float(_e35) + 0.5) * step_size_2)))), sky_var_2.layer, wind_1);
            all_2 = (_e33 + ((_e44 * step_size_2) * sky_var_2.weather.z));
        }
    }
    float _e53 = all_2;
    return exp(-(_e53));
}

vec2 picture_uv(Sky sky_var_3, vec2 p_5) {
    return vec2(p_5.x, ((sky_var_3.screen.z > 0.5) ? (1.0 - p_5.y) : p_5.y));
}

vec3 from_clip(Sky sky_var_4, vec2 p_6, float z) {
    vec4 at_2 = (sky_var_4.from_clip * vec4(((p_6 * 2.0) - vec2(1.0)), (((z * sky_var_4.screen.w) + 1.0) - sky_var_4.screen.w), 1.0));
    return (at_2.xyz / vec3(at_2.w));
}

vec3 in_scene(Sky sky_var_5, vec3 p_7) {
    return ((p_7 + vec3(0.0, sky_var_5.world.y, 0.0)) / vec3(sky_var_5.world.x));
}

float brightness(vec3 c_2) {
    return dot(c_2, vec3(0.2126, 0.7152, 0.0722));
}

float rough(vec3 p_8) {
    float _e1 = noise(p_8);
    float _e6 = noise((p_8 * 2.07));
    float _e12 = noise((p_8 * 4.13));
    float _e18 = noise((p_8 * 8.21));
    return ((((0.5 * _e1) + (0.25 * _e6)) + (0.125 * _e12)) + (0.0625 * _e18));
}

vec4 milky_way(vec3 c_3) {
    float glow = 0.0;
    float to_middle = dot(c_3, vec3(-0.055, -0.8734, -0.4839));
    float middle = max(to_middle, 0.0);
    float b_2 = dot(c_3, vec3(-0.8677, -0.198, 0.456));
    float width = (0.1 + ((0.14 * middle) * middle));
    float band = exp(((-(b_2) * b_2) / (width * width)));
)"
R"(    float bulge = exp((-((1.0 - to_middle)) * 35.0));
    float _e31 = rough((c_3 * 5.0));
    float _e51 = rough(((c_3 * 19.0) + vec3(3.1)));
    glow = ((((band * (0.2 + ((1.2 * _e31) * _e31))) * (0.7 + (0.6 * middle))) + (bulge * 1.2)) * (0.5 + (0.7 * _e51)));
    float _e70 = rough(((c_3 * 8.0) + vec3(7.3)));
    float lane = ((exp(((-(b_2) * b_2) / ((width * width) * 0.1))) * smoothstep(0.38, 0.7, _e70)) * (0.3 + (0.7 * middle)));
    float _e80 = glow;
    glow = (_e80 * (1.0 - (0.9 * lane)));
    float _e101 = glow;
    return vec4((mix(vec3(0.62, 0.7, 1.0), vec3(1.0, 0.86, 0.7), clamp((((middle * middle) * middle) + bulge), 0.0, 1.0)) * _e101), (band + bulge));
}

vec3 star_colour(float h) {
    vec3 c_4 = vec3(0.0);
    c_4 = mix(vec3(0.6, 0.7, 1.0), vec3(1.0, 0.97, 0.92), smoothstep(0.0, 0.45, h));
    vec3 _e14 = c_4;
    c_4 = mix(_e14, vec3(1.0, 0.84, 0.64), smoothstep(0.74, 0.9, h));
    vec3 _e23 = c_4;
    return mix(_e23, vec3(1.0, 0.64, 0.46), smoothstep(0.95, 1.0, h));
}

vec3 star_layer(vec3 c_5, float scale, float dense, float size, float strength, float seed, float time, float twinkle) {
    vec3 all_3 = vec3(0.0);
    int i_3 = 0;
    vec3 q_1 = (c_5 * scale);
    vec3 corner_1 = floor((q_1 - vec3(0.5)));
    float wide = min((size * scale), 0.16);
    float square = (wide * wide);
    float most = min((9.0 * square), 0.16);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e150 = i_3;
            i_3 = (_e150 + 1);
        }
        loop_init_4 = false;
        int _e27 = i_3;
        if ((_e27 < 8)) {
        } else {
            break;
        }
        {
            int _e29 = i_3;
            int _e33 = i_3;
            int _e35 = (_e33 / 2);
            int _e39 = i_3;
            vec3 cell = (corner_1 + vec3(float((_e29 - 2 * (_e29 / 2))), float((_e35 - 2 * (_e35 / 2))), float((_e39 / 4))));
            float _e47 = random((cell + vec3(seed)));
            if ((_e47 > dense)) {
                continue;
            }
            float _e54 = random(((cell + vec3(seed)) + vec3(17.1)));
            float _e60 = random(((cell + vec3(seed)) + vec3(31.7)));
            float _e66 = random(((cell + vec3(seed)) + vec3(47.3)));
            vec3 j_3 = vec3(_e54, _e60, _e66);
            vec3 star = ((cell + vec3(0.2)) + (0.6 * j_3));
            float r_1 = length(star);
            if ((abs((r_1 - scale)) > 0.5)) {
                continue;
            }
            vec3 far_1 = (q_1 - (star * (scale / r_1)));
            if ((dot(far_1, far_1) > most)) {
                continue;
            }
            float _e89 = random(((cell + vec3(seed)) + vec3(5.9)));
            float bright = (strength * ((0.012 + (((0.1 * _e89) * _e89) * _e89)) + (3.0 * pow(_e89, 16.0))));
            float now = (1.0 + (twinkle * ((0.55 * sin(((time * (9.0 + (7.0 * j_3.x))) + (_e89 * 40.0)))) + (0.45 * sin(((time * (15.0 + (9.0 * j_3.y))) + (_e47 * 90.0)))))));
            vec3 _e130 = all_3;
            float _e136 = random(((cell + vec3(seed)) + vec3(71.3)));
            vec3 _e137 = star_colour(_e136);
            all_3 = (_e130 + (_e137 * ((bright * max(now, 0.0)) * exp(((-0.5 * dot(far_1, far_1)) / square)))));
        }
    }
    vec3 _e152 = all_3;
    return _e152;
}

vec4 moon_disc(vec3 way_2, vec4 moon, vec3 sun_2, float pixel) {
    vec3 across = normalize(cross(moon.xyz, ((abs(moon.y) < 0.99) ? vec3(0.0, 1.0, 0.0) : vec3(1.0, 0.0, 0.0))));
    vec3 up = cross(moon.xyz, across);
    vec2 uv_2 = (vec2(dot(way_2, across), dot(way_2, up)) / vec2(moon.w));
    float r_2 = length(uv_2);
    float soft = max((pixel / moon.w), 0.002);
    if (((dot(way_2, moon.xyz) < 0.0) || (r_2 > (1.0 + soft)))) {
        return vec4(0.0);
    }
    float edge = (1.0 - smoothstep((1.0 - soft), (1.0 + soft), r_2));
    vec3 n_1 = (((across * uv_2.x) + (up * uv_2.y)) - (moon.xyz * sqrt(max((1.0 - (r_2 * r_2)), 0.0))));
    float facing = dot(n_1, sun_2);
    float lit_2 = (smoothstep(-0.03, 0.12, facing) * (0.35 + (0.65 * max(facing, 0.0))));
    float _e80 = rough(((n_1 * 2.2) + vec3(11.0)));
    float seas = smoothstep(0.43, 0.58, _e80);
    float _e89 = noise((n_1 * 21.0));
    float _e97 = noise((n_1 * 55.0));
    float paint = ((mix(0.5, 1.0, seas) * (0.82 + (0.18 * _e89))) * (0.8 + (0.2 * _e97)));
    return vec4(((((vec3(1.0, 0.97, 0.92) * paint) * lit_2) + ((vec3(0.55, 0.65, 0.85) * paint) * 0.012)) * edge), edge);
}

vec3 night_sky_sky(vec3 way_3, float height_2, vec3 day, S1_Air a_1, vec3 sun_3, vec3 sunlight_1, S2_Night night_1, float pixel_1, vec3 lunar_1) {
    vec3 c_6 = vec3(0.0);
    vec3 stars = vec3(0.0);
    vec4 disc = vec4(0.0);
    if ((((night_1.glow.x <= 0.0) && (night_1.glow.z < 0.5)) && (night_1.moon_light.w < 0.5))) {
        return vec3(0.0);
    }
    float low_1 = (1.0 - max(way_3.y, 0.0));
    float horizon = pow(low_1, 4.0);
    c_6 = ((night_1.glow.x * night_1.glow.w) * (vec3(0.0012, 0.0018, 0.0034) + (vec3(0.0022, 0.0036, 0.0034) * horizon)));
    float _e49 = brightness(sunlight_1);
    float dusk = ((clamp(_e49, 0.0, 4.0) * smoothstep(-0.21, 0.0, sun_3.y)) * (1.0 - smoothstep(0.0, 0.08, sun_3.y)));
    if ((dusk > 0.0)) {
        float towards = max(dot((way_3.xz / vec2(max(length(way_3.xz), 0.0001))), (sun_3.xz / vec2(max(length(sun_3.xz), 0.0001)))), 0.0);
        float belt = (pow(low_1, 6.0) * (0.25 + ((0.75 * towards) * towards)));
        vec3 _e92 = c_6;
        c_6 = (_e92 + (((dusk * dusk) * a_1.kind.z) * ((vec3(0.0016, 0.0032, 0.0075) * (0.5 + (0.5 * pow(low_1, 2.0)))) + (vec3(0.012, 0.0055, 0.0022) * belt))));
    }
    float near = max(dot(way_3, night_1.moon.xyz), 0.0);
    vec3 _e121 = c_6;
    c_6 = (_e121 + (lunar_1 * ((vec3(0.022, 0.034, 0.06) * (0.25 + (0.75 * horizon))) + ((vec3(0.7, 0.74, 0.8) * a_1.kind.y) * ((0.06 * pow(near, 24.0)) + (0.5 * pow(near, 600.0)))))));
    vec3 _e151 = c_6;
    c_6 = (_e151 * smoothstep(-0.04, 0.01, way_3.y));
    if ((pixel_1 <= 0.0)) {
        vec3 _e159 = c_6;
        return _e159;
    }
    vec3 _e160 = c_6;
    float _e162 = brightness((day + _e160));
    float visible = ((1.0 / (1.0 + (_e162 * 500.0))) * (1.0 - (0.97 * min((dusk * 1.4), 1.0))));
    if ((night_1.glow.z > 0.5)) {
        vec3 at_3 = vec3(dot(way_3, night_1.x_axis.xyz), dot(way_3, night_1.y_axis.xyz), dot(way_3, night_1.z_axis.xyz));
        vec4 _e195 = milky_way(at_3);
        float size_1 = max((pixel_1 * 0.75), 0.00035);
        float twinkle_1 = (night_1.stars.w * (0.12 + (0.6 * horizon)));
        vec3 _e216 = star_layer(at_3, 40.0, (0.14 * night_1.stars.y), size_1, 6.0, 0.0, night_1.glow.y, twinkle_1);
        stars = _e216;
        vec3 _e217 = stars;
        vec3 _e227 = star_layer(at_3, 95.0, (0.22 * night_1.stars.y), size_1, 1.8, 101.0, night_1.glow.y, twinkle_1);
        stars = (_e217 + _e227);
        vec3 _e229 = stars;
        vec3 _e250 = star_layer(at_3, 210.0, clamp(((0.12 * night_1.stars.y) * (1.0 + (2.5 * _e195.w))), 0.0, 0.95), size_1, 0.7, 211.0, night_1.glow.y, (twinkle_1 * 0.6));
        stars = (_e229 + _e250);
        vec3 _e252 = stars;
        stars = ((_e252 * ((night_1.stars.x * 7.225e-7) / (size_1 * size_1))) + (_e195.xyz * (night_1.stars.z * 0.32)));
    }
    if ((night_1.moon_light.w > 0.5)) {
        vec4 _e275 = moon_disc(way_3, night_1.moon, sun_3, pixel_1);
        disc = _e275;
    }
    vec3 _e276 = c_6;
    vec3 _e277 = to_sun(height_2, way_3, a_1);
    vec3 _e278 = stars;
    float _e281 = disc.w;
    vec4 _e285 = disc;
    return (_e276 + (_e277 * (((_e278 * visible) * (1.0 - _e281)) + ((_e285.xyz * (night_1.moon_light.y * 2.0)) * mix(0.35, 1.0, visible)))));
}

float sun_depth(highp sampler2D sun_map, vec2 uv) {
    ivec2 all_4 = ivec2(uvec2(textureSize(sun_map, 0).xy));
    vec4 _e18 = texelFetch(sun_map, min(max(ivec2(ivec2(floor((uv * vec2(vec2(all_4)))))), ivec2(0)), (all_4 - ivec2(1))), 0);
    return _e18.x;
}

float compared(highp sampler2D sun_map_1, vec2 uv_1, float depth) {
    vec2 all_5 = vec2(vec2(ivec2(uvec2(textureSize(sun_map_1, 0).xy))));
    vec2 p_11 = ((uv_1 * all_5) - vec2(0.5));
    vec2 f_1 = fract(p_11);
    vec2 base = ((floor(p_11) + vec2(0.5)) / all_5);
    vec2 t = (vec2(1.0) / all_5);
    float _e20 = sun_depth(sun_map_1, base);
    float _e26 = sun_depth(sun_map_1, (base + vec2(t.x, 0.0)));
    float _e34 = sun_depth(sun_map_1, (base + vec2(0.0, t.y)));
    float _e37 = sun_depth(sun_map_1, (base + t));
    return mix(mix(step(depth, _e20), step(depth, _e26), f_1.x), mix(step(depth, _e34), step(depth, _e37), f_1.x), f_1.y);
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3);
    bool from_day = false;
    bool local = false;
    vec3 sunlight = vec3(0.0);
    vec3 lunar = vec3(0.0);
    vec3 c = vec3(0.0);
    vec3 over = vec3(0.0);
    vec3 shaft = vec3(0.0);
    float haze = 1.0;
    float before = 1.0;
    int i = 0;
    float lit = 0.0;
    bool known = false;
    bool local_1 = false;
    vec3 light = vec3(0.0);
    float left = 1.0;
    int i_1 = 0;
    vec3 there = vec3(0.0);
    Sky sky_6_ = u0;
    vec2 s = corner.screen;
    vec3 sun_4 = sky_6_.sun.xyz;
    vec4 layer_2 = sky_6_.layer;
    vec2 wind_2 = sky_6_.weather.xy;
    if ((sky_6_.shaft_map.w < 0.0)) {
        vec2 at_4 = (sky_6_.shaft_map.xy + ((s - vec2(0.5)) * sky_6_.shaft_map.z));
        float _e28 = through_clouds(vec3(at_4.x, layer_2.x, at_4.y), sun_4, sky_6_, vec2(0.0));
        _fs2p_location0 = vec4(vec3(_e28), 1.0);
        return;
    }
    vec2 _e32 = picture_uv(sky_6_, s);
    vec4 behind = textureLod(tex0, vec2(_e32), 0.0);
    vec2 _e42 = picture_uv(sky_6_, (s + sky_6_.world.zw));
    vec4 _e44 = textureLod(tex1, vec2(_e42), 0.0);
    float depth_1 = _e44.x;
    vec4 options = sky_6_.options;
    bool only_far = (options.w < 0.0);
    bool with_day = (abs(options.w) > 1.5);
    bool is_sky = (only_far || (depth_1 >= 1.0));
    vec3 _e58 = from_clip(sky_6_, s, 0.0);
    vec3 _e61 = from_clip(sky_6_, s, (is_sky ? 0.99999 : depth_1));
    vec3 whole = (_e61 - _e58);
    vec3 way_4 = normalize(whole);
    float reach_1 = (is_sky ? 50000.0 : (length(whole) * sky_6_.world.x));
    vec3 o_3 = (((_e58 + vec3(sky_6_.x_axis.w, sky_6_.y_axis.w, sky_6_.z_axis.w)) * sky_6_.world.x) - vec3(0.0, sky_6_.world.y, 0.0));
    vec2 _e87 = in_layer(o_3, way_4, layer_2, reach_1);
    bool has_cloud = ((_e87.y > _e87.x) && (layer_2.w > 0.0));
    float along_2 = dot(way_4, sun_4);
    bool has_shafts = ((options.x > 0.5) && (sky_6_.weather.w > 0.0));
    float shaft_reach = min(reach_1, options.y);
    float shaft_step = (shaft_reach / sky_6_.steps.w);
    if (((((options.w > 1.5) && is_sky) && (along_2 < 0.99985)) && (abs(way_4.y) > 0.012))) {
        from_day = true;
        if ((has_shafts && (options.z > 0.5))) {
            vec3 from_7_ = (o_3 + (way_4 * (0.5 * shaft_step)));
            vec3 to_8_ = (o_3 + (way_4 * (shaft_reach - (0.5 * shaft_step))));
            vec3 _e138 = in_scene(sky_6_, from_7_);
            vec4 a_9_ = (sky_6_.sun_projection * vec4(_e138, 1.0));
            vec3 _e143 = in_scene(sky_6_, to_8_);
            vec4 b_10_ = (sky_6_.sun_projection * vec4(_e143, 1.0));
            vec3 low_11_ = min((a_9_.xyz / vec3(a_9_.w)), (b_10_.xyz / vec3(b_10_.w)));
            vec3 high_12_ = max((a_9_.xyz / vec3(a_9_.w)), (b_10_.xyz / vec3(b_10_.w)));
            if (!(((a_9_.w * b_10_.w) <= 0.0))) {
                local = !(((((((high_12_.x < -1.0) || (high_12_.y < -1.0)) || (high_12_.z < (1.0 - sky_6_.screen.w))) || (low_11_.x > 1.0)) || (low_11_.y > 1.0)) || (low_11_.z > 1.0)));
            } else {
                local = true;
            }
            bool _e201 = local;
            from_day = !(_e201);
        }
    }
    if ((!(is_sky) && !(has_cloud))) {
        float all_6 = ((options.x > 0.5) ? (shaft_reach * sky_6_.weather.w) : 0.0);
        vec3 surface = max(behind.xyz, vec3(0.0));
        float _e219 = phase(along_2, 0.65);
)"
R"(        vec3 most_1 = (((all_6 * _e219) * sky_6_.kind.z) * abs((sky_6_.sun_colour.xyz * sky_6_.dust.xyz)));
        vec3 least_1 = (surface * 6.1035156e-5);
        if ((((most_1.x <= least_1.x) && (most_1.y <= least_1.y)) && (most_1.z <= least_1.z))) {
            _fs2p_location0 = vec4((surface * exp(-(all_6))), behind.w);
            return;
        }
    }
    S1_Air _e249 = air_of(sky_6_);
    S2_Night _e250 = night_of(sky_6_);
    sunlight = corner.sunlight;
    lunar = corner.moonlight;
    if ((o_3.y > layer_2.x)) {
        vec3 _e261 = to_sun(o_3.y, sun_4, _e249);
        sunlight = (sky_6_.sun_colour.xyz * _e261);
        vec3 _e264 = moonlight(_e250, _e249, o_3.y);
        lunar = _e264;
    }
    c = behind.xyz;
    if ((is_sky && (!(only_far) || with_day))) {
        vec2 beside = (s + vec2(sky_6_.screen.x, 0.0));
        vec3 _e276 = from_clip(sky_6_, beside, 0.99999);
        vec3 _e278 = from_clip(sky_6_, beside, 0.0);
        vec3 next = normalize((_e276 - _e278));
        vec3 _e283 = sky(o_3, way_4, sun_4, _e249, sky_6_.steps.x);
        vec3 day_1 = (_e283 * sky_6_.sun_colour.xyz);
        if (!(only_far)) {
            vec3 _e298 = lunar;
            vec3 _e299 = night_sky_sky(way_4, max(o_3.y, 1.0), day_1, _e249, sun_4, sky_6_.sun_colour.xyz, _e250, length(cross(way_4, next)), _e298);
            over = _e299;
        }
        bool _e300 = from_day;
        if (_e300) {
            vec4 ready = textureLod(tex4, vec2(_e32), 0.0);
            vec3 _e307 = over;
            _fs2p_location0 = vec4((ready.xyz + (ready.w * _e307)), behind.w);
            return;
        }
        vec3 _e312 = over;
        c = (day_1 + _e312);
    }
    if (((!(only_far) || with_day) && has_shafts)) {
        float kept = exp((-(sky_6_.weather.w) * shaft_step));
        float _e330 = phase(along_2, 0.65);
        float strength_1 = (((1.0 - kept) * _e330) * sky_6_.kind.z);
        bool loop_init_5 = true;
        while(true) {
            if (!loop_init_5) {
                int _e506 = i;
                i = (_e506 + 1);
            }
            loop_init_5 = false;
            int _e340 = i;
            if ((_e340 < 32)) {
            } else {
                break;
            }
            {
                int _e342 = i;
                if ((float(_e342) >= sky_6_.steps.w)) {
                    break;
                }
                int _e347 = i;
                vec3 p_12 = (o_3 + (way_4 * ((float(_e347) + 0.5) * shaft_step)));
                lit = 1.0;
                if ((options.z > 0.5)) {
                    vec3 _e360 = in_scene(sky_6_, p_12);
                    vec4 place = (sky_6_.sun_projection * vec4(_e360, 1.0));
                    vec3 q_2 = (place.xyz / vec3(place.w));
                    vec2 _e374 = picture_uv(sky_6_, ((q_2.xy * 0.5) + vec2(0.5)));
                    float z_1 = ((q_2.z / sky_6_.screen.w) + ((sky_6_.screen.w - 1.0) / sky_6_.screen.w));
                    if (((((min(_e374.x, _e374.y) > 0.0) && (max(_e374.x, _e374.y) < 1.0)) && (z_1 > 0.0)) && (z_1 < 1.0))) {
                        float _e405 = compared(tex2, _e374, z_1);
                        lit = _e405;
                    }
                }
                float _e406 = lit;
                if ((_e406 > 0.0)) {
                    known = false;
                    if (((sky_6_.shaft_map.w > 0.0) && (p_12.y <= layer_2.x))) {
                        local_1 = (((layer_2.x + layer_2.y) - p_12.y) < (50000.0 * sun_4.y));
                    } else {
                        local_1 = false;
                    }
                    bool _e431 = local_1;
                    if (_e431) {
                        vec2 entry = ((p_12.xz + (sun_4.xz * ((layer_2.x - p_12.y) / sun_4.y))) + wind_2);
                        vec2 at_5 = (vec2(0.5) + ((entry - sky_6_.shaft_map.xy) / vec2(sky_6_.shaft_map.z)));
                        if (((min(at_5.x, at_5.y) >= 0.0009765625) && (max(at_5.x, at_5.y) <= (1.0 - 0.0009765625)))) {
                            float _e464 = lit;
                            vec2 _e467 = picture_uv(sky_6_, at_5);
                            vec4 _e469 = textureLod(tex3, vec2(_e467), 0.0);
                            lit = (_e464 * _e469.x);
                            known = true;
                        }
                    }
                    bool _e473 = known;
                    if (!(_e473)) {
                        float _e475 = lit;
                        float _e476 = through_clouds(p_12, sun_4, sky_6_, wind_2);
                        lit = (_e475 * _e476);
                    }
                }
                float _e478 = cloud(p_12, layer_2, wind_2);
                float cloud_left = sqrt(exp(((-(_e478) * sky_6_.weather.z) * shaft_step)));
                float _e486 = before;
                before = (_e486 * cloud_left);
                vec3 _e488 = shaft;
                float _e489 = before;
                float _e490 = haze;
                float _e493 = lit;
                vec3 _e495 = sunlight;
                shaft = (_e488 + (((((_e489 * _e490) * strength_1) * _e493) * _e495) * sky_6_.dust.xyz));
                float _e501 = before;
                before = (_e501 * cloud_left);
                float _e503 = haze;
                haze = (_e503 * kept);
            }
        }
    }
    if (((((options.w == 1.0) && is_sky) && has_cloud) && (along_2 < 0.99985))) {
        vec4 ready_1 = textureLod(tex4, vec2(_e32), 0.0);
        light = ready_1.xyz;
        left = ready_1.w;
    } else {
        if (has_cloud) {
            vec3 _e539 = lunar;
            vec3 around = ((corner.around + ((sky_6_.glow.x * sky_6_.glow.w) * vec3(0.0012, 0.0018, 0.003))) + (_e539 * vec3(0.012, 0.016, 0.024)));
            vec3 to_moon = sky_6_.moon.xyz;
            vec3 _e548 = lunar;
            vec3 _e549 = lunar;
            bool by_moon = ((dot(_e548, _e549) > 1e-8) && (to_moon.y > 0.0));
            float _e560 = phase(dot(way_4, to_moon), sky_6_.sun.w);
            float _e565 = phase(dot(way_4, to_moon), -0.2);
            float moon_phase = ((0.85 * _e560) + (0.15 * _e565));
            float _e571 = phase(along_2, sky_6_.sun.w);
            float _e575 = phase(along_2, -0.2);
            float sun_phase = ((0.85 * _e571) + (0.15 * _e575));
            float _e585 = random(vec3(floor((s / sky_6_.screen.xy)), 0.0));
            float offset = (0.2 + (0.6 * _e585));
            float step_size_3 = ((_e87.y - _e87.x) / sky_6_.steps.y);
            bool loop_init_6 = true;
            while(true) {
                if (!loop_init_6) {
                    int _e653 = i_1;
                    i_1 = (_e653 + 1);
                }
                loop_init_6 = false;
                int _e599 = i_1;
                if ((_e599 < 96)) {
                } else {
                    break;
                }
                {
                    int _e601 = i_1;
                    float _e606 = left;
                    if (((float(_e601) >= sky_6_.steps.y) || (_e606 < 0.005))) {
                        break;
                    }
                    int _e611 = i_1;
                    vec3 p_13 = (o_3 + (way_4 * (_e87.x + ((float(_e611) + offset) * step_size_3))));
                    float _e618 = cloud(p_13, layer_2, wind_2);
                    if ((_e618 <= 0.001)) {
                        continue;
                    }
                    vec3 _e621 = sunlight;
                    float _e624 = through_clouds(p_13, sun_4, sky_6_, wind_2);
                    there = ((_e621 * ((sky_6_.kind.z * _e624) * sun_phase)) + around);
                    if (by_moon) {
                        vec3 _e630 = there;
                        vec3 _e631 = lunar;
                        float _e632 = through_clouds(p_13, to_moon, sky_6_, wind_2);
                        there = (_e630 + (_e631 * (moon_phase * _e632)));
                    }
                    float kept_1 = exp(((-(_e618) * sky_6_.weather.z) * step_size_3));
                    vec3 _e642 = light;
                    float _e643 = left;
                    vec3 _e647 = there;
                    light = (_e642 + ((_e643 * (1.0 - kept_1)) * _e647));
                    float _e650 = left;
                    left = (_e650 * kept_1);
                }
            }
        }
    }
    if ((only_far && !(with_day))) {
        vec3 _e657 = light;
        float _e658 = left;
        _fs2p_location0 = vec4(_e657, _e658);
        return;
    }
    vec3 _e660 = c;
    float _e661 = left;
    vec3 _e663 = light;
    float _e665 = haze;
    vec3 _e667 = shaft;
    float _e673 = left;
    float _e674 = haze;
    _fs2p_location0 = vec4(max(((((_e660 * _e661) + _e663) * _e665) + _e667), vec3(0.0)), (only_far ? (_e673 * _e674) : behind.w));
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Sky {
    float4x4 from_clip;
    float4x4 sun_projection;
    float4 screen;
    float4 world;
    float4 sun;
    float4 sun_colour;
    float4 kind;
    float4 layer;
    float4 weather;
    float4 steps;
    float4 options;
    float4 x_axis;
    float4 y_axis;
    float4 z_axis;
    float4 moon;
    float4 moon_light;
    float4 stars;
    float4 glow;
    float4 shaft_map;
    float4 globe;
    float4 dust;
    float4 ground;
};

struct S1_Air {
    float4 kind;
    float4 globe;
    float4 dust;
    float4 ground;
};

struct S2_Night {
    float4 x_axis;
    float4 y_axis;
    float4 z_axis;
    float4 moon;
    float4 moon_light;
    float4 stars;
    float4 glow;
};

struct Corner {
    float4 position [[position]];
    float2 screen [[user(locn0)]];
    float3 sunlight [[user(locn1)]];
    float3 moonlight [[user(locn2)]];
    float3 around [[user(locn3)]];
};

inline __attribute__((always_inline)) S1_Air air_of(Sky sky_var) {
    return S1_Air{sky_var.kind, sky_var.globe, sky_var.dust, sky_var.ground};
}

inline __attribute__((always_inline)) float2 ball(float3 o, float3 d, float r) {
    float b = dot(o, d);
    float h = b * b - (dot(o, o) - r * r);
    if (h < 0.0f) {
        return float2(1.0f, -1.0f);
    }
    return float2((-b) - sqrt(h), (-b) + sqrt(h));
}

inline __attribute__((always_inline)) float2 thinner(float3 p, S1_Air air) {
    return exp((-max(length(p) - air.globe.x, 0.0f)) / air.globe.zw);
}

inline __attribute__((always_inline)) float3 air_loss(S1_Air air) {
    return float3(5.802e-6f, 1.3558e-5f, 3.31e-5f) * air.kind.x;
}

inline __attribute__((always_inline)) float3 haze_loss(S1_Air air) {
    return float3(3.996e-6f) * air.kind.y;
}

inline __attribute__((always_inline)) float3 to_sun(float height, float3 sun, S1_Air air) {
    float3 p = float3(0.0f, air.globe.x + max(height, 1.0f), 0.0f);
    if (ball(p, sun, air.globe.x).x > 0.0f) {
        return float3(0.0f);
    }
    float step_size = max(ball(p, sun, air.globe.y).y, 0.0f) / 8.0f;
    float2 all_ = float2(0.0f);
    for (int j = 0, j_end1 = 8; j < j_end1; j++) {
        all_ = all_ + thinner(p + sun * ((float(j) + 0.5f) * step_size), air) * step_size;
    }
    return exp((-air_loss(air)) * all_.x - haze_loss(air) * 1.1f * all_.y);
}

inline __attribute__((always_inline)) float3 moonlight(S2_Night night, S1_Air a, float height) {
    if ((night.moon_light.w < 0.5f) || (night.moon_light.z <= 0.0f)) {
        return float3(0.0f);
    }
    float3 left = to_sun(height, night.moon.xyz, a) * night.moon_light.z;
    return float3(0.72f, 0.84f, 1.0f) * left * (night.moon_light.y * powr(night.moon_light.x, 1.5f) * 0.25f);
}

inline __attribute__((always_inline)) S2_Night night_of(Sky sky_var) {
    return S2_Night{sky_var.x_axis, sky_var.y_axis, sky_var.z_axis, sky_var.moon, sky_var.moon_light, sky_var.stars, sky_var.glow};
}

inline __attribute__((always_inline)) float phase(float along, float g) {
    return (1.0f - g * g) / (12.566371f * powr(max(1.0f + g * g - 2.0f * g * along, 0.001f), 1.5f));
}

inline __attribute__((always_inline)) float3 sky(float3 eye, float3 way, float3 sun, S1_Air air, float steps) {
    float3 o = float3(0.0f, air.globe.x + max(eye.y, 1.0f), 0.0f);
    float2 hit = ball(o, way, air.globe.y);
    if (hit.y <= 0.0f) {
        return float3(0.0f);
    }
    float2 land = ball(o, way, air.globe.x);
    float step_size = select(hit.y, min(hit.y, land.x), land.x > 0.0f) / steps;
    float3 by_air = air_loss(air);
    float3 by_haze = haze_loss(air);
    float2 all_ = float2(0.0f);
    float3 from_air = float3(0.0f);
    float3 from_haze = float3(0.0f);
    for (int i = 0, i_end2 = 20; i < i_end2; i++) {
        if (float(i) >= steps) {
            break;
        }
        float3 p = o + way * ((float(i) + 0.5f) * step_size);
        float2 dense = thinner(p, air);
        all_ = all_ + dense * step_size * 0.5f;
        if (ball(p, sun, air.globe.x).x <= 0.0f) {
            float far = max(ball(p, sun, air.globe.y).y, 0.0f) / 4.0f;
            float2 there = float2(0.0f);
            for (int j = 0, j_end3 = 4; j < j_end3; j++) {
                there = there + thinner(p + sun * ((float(j) + 0.5f) * far), air) * far;
            }
            float3 left = exp((-by_air) * (all_.x + there.x) - by_haze * 1.1f * (all_.y + there.y));
            from_air = from_air + left * (dense.x * step_size);
            from_haze = from_haze + left * (dense.y * step_size);
        }
        all_ = all_ + dense * step_size * 0.5f;
    }
    float along = dot(way, sun);
    float3 c = air.kind.z * (from_air * by_air * (0.0596831f * (1.0f + along * along)) + from_haze * (by_haze * air.dust.xyz) * phase(along, 0.76f));
    float3 left = exp((-by_air) * all_.x - by_haze * 1.1f * all_.y);
    if (land.x <= 0.0f) {
        c = c + air.kind.z * smoothstep(cos(0.0049f), cos(0.0044f), along) * left;
    } else if (dot(air.ground.xyz, air.ground.xyz) > 0.0f) {
        float lit = max(dot(normalize(o + way * land.x), sun), 0.0f);
        if (lit > 0.0f) {
            c = c + air.kind.z * air.ground.xyz * (0.3183099f * lit) * to_sun(0.0f, sun, air) * left;
        }
    }
    return c;
}

struct vs_main_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]], constant Sky& sky_var [[buffer(1)]]) {
    float2 at = in_.at;
    float foot = sky_var.layer.x;
    S1_Air a = air_of(sky_var);
    S1_Air without_land = S1_Air{sky_var.kind, sky_var.globe, sky_var.dust, float4(0.0f)};
    return Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f, sky_var.sun_colour.xyz * to_sun(foot, sky_var.sun.xyz, a), moonlight(night_of(sky_var), a, foot), sky(float3(0.0f, foot, 0.0f), float3(0.0f, 1.0f, 0.0f), sky_var.sun.xyz, without_land, sky_var.steps.x) * sky_var.sun_colour.xyz * 0.65f};
}

inline __attribute__((always_inline)) float2 in_layer(float3 o, float3 way, float4 layer, float reach) {
    if (abs(way.y) < 1e-5f) {
        return select(float2(1.0f, -1.0f), float2(0.0f, reach), (o.y >= layer.x) && (o.y <= layer.x + layer.y));
    }
    float a = (layer.x - o.y) / way.y;
    float b = (layer.x + layer.y - o.y) / way.y;
    return float2(max(0.0f, min(a, b)), min(reach, max(a, b)));
}

inline __attribute__((always_inline)) float random(float3 at) {
    float3 p = fract(at * 0.1031f);
    p = p + dot(p, p.yzx + 33.33f);
    return fract((p.x + p.y) * p.z);
}

inline __attribute__((always_inline)) float noise(float3 p) {
    float3 i = floor(p);
    float3 d = p - i;
    float3 f = d * d * (3.0f - 2.0f * d);
    float low = mix(mix(random(i), random(i + float3(1.0f, 0.0f, 0.0f)), f.x), mix(random(i + float3(0.0f, 1.0f, 0.0f)), random(i + float3(1.0f, 1.0f, 0.0f)), f.x), f.y);
    float high = mix(mix(random(i + float3(0.0f, 0.0f, 1.0f)), random(i + float3(1.0f, 0.0f, 1.0f)), f.x), mix(random(i + float3(0.0f, 1.0f, 1.0f)), random(i + float3(1.0f)), f.x), f.y);
    return mix(low, high, f.z);
}

inline __attribute__((always_inline)) float cloud(float3 p, float4 layer, float2 wind) {
    float h = (p.y - layer.x) / layer.y;
    if (((h <= 0.0f) || (h >= 1.0f)) || (layer.w <= 0.0f)) {
        return 0.0f;
    }
    float3 q = (p + float3(wind.x, 0.0f, wind.y)) / layer.z * float3(1.0f, 2.0f, 1.0f);
    float least = 1.0f - layer.w;
    float n = 0.57f * noise(q);
    if (n + 0.430001f < least) {
        return 0.0f;
    }
    n += 0.28f * noise(q * 2.03f);
    if (n + 0.150001f < least) {
        return 0.0f;
    }
    n += 0.15f * noise(q * 4.11f);
    if (n < least) {
        return 0.0f;
    }
    return clamp((n - least - 0.12f * noise(q * 9.3f)) / 0.2f, 0.0f, 1.0f) * smoothstep(0.0f, 0.18f, h) * (1.0f - smoothstep(0.65f, 1.0f, h));
}

inline __attribute__((always_inline)) float through_clouds(float3 p, float3 to_light, Sky sky_var, float2 wind) {
    if (to_light.y <= 0.0f) {
        return 0.0f;
    }
    float2 hit = in_layer(p, to_light, sky_var.layer, 50000.0f);
    if (hit.y <= hit.x) {
        return 1.0f;
    }
    float step_size = (hit.y - hit.x) / sky_var.steps.z;
    float all_ = 0.0f;
    for (int j = 0, j_end4 = 6; j < j_end4; j++) {
        if (float(j) >= sky_var.steps.z) {
            break;
        }
        all_ += cloud(p + to_light * (hit.x + (float(j) + 0.5f) * step_size), sky_var.layer, wind) * step_size * sky_var.weather.z;
    }
    return exp(-all_);
}

inline __attribute__((always_inline)) float2 picture_uv(Sky sky_var, float2 p) {
    return float2(p.x, select(p.y, 1.0f - p.y, sky_var.screen.z > 0.5f));
}

inline __attribute__((always_inline)) float3 from_clip(Sky sky_var, float2 p, float z) {
    float4 at = sky_var.from_clip * float4(p * 2.0f - 1.0f, z * sky_var.screen.w + 1.0f - sky_var.screen.w, 1.0f);
    return at.xyz / at.w;
}

inline __attribute__((always_inline)) float3 in_scene(Sky sky_var, float3 p) {
    return (p + float3(0.0f, sky_var.world.y, 0.0f)) / sky_var.world.x;
}

inline __attribute__((always_inline)) bool may_be_shaded(Sky sky_var, float3 from, float3 to) {
    float4 a = sky_var.sun_projection * float4(in_scene(sky_var, from), 1.0f);
    float4 b = sky_var.sun_projection * float4(in_scene(sky_var, to), 1.0f);
    float3 low = min(a.xyz / a.w, b.xyz / b.w);
    float3 high = max(a.xyz / a.w, b.xyz / b.w);
    return (a.w * b.w <= 0.0f) || (!((((((high.x < (-1.0f)) || (high.y < (-1.0f))) || (high.z < 1.0f - sky_var.screen.w)) || (low.x > 1.0f)) || (low.y > 1.0f)) || (low.z > 1.0f)));
}

inline __attribute__((always_inline)) float brightness(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
}

inline __attribute__((always_inline)) float rough(float3 p) {
    return 0.5f * noise(p) + 0.25f * noise(p * 2.07f) + 0.125f * noise(p * 4.13f) + 0.0625f * noise(p * 8.21f);
}

inline __attribute__((always_inline)) float4 milky_way(float3 c) {
    float to_middle = dot(c, float3(-0.055f, -0.8734f, -0.4839f));
    float middle = max(to_middle, 0.0f);
    float b = dot(c, float3(-0.8677f, -0.198f, 0.456f));
    float width = 0.1f + 0.14f * middle * middle;
    float band = exp((-b) * b / (width * width));
    float bulge = exp((-(1.0f - to_middle)) * 35.0f);
    float clouds = rough(c * 5.0f);
    float glow = (band * (0.2f + 1.2f * clouds * clouds) * (0.7f + 0.6f * middle) + bulge * 1.2f) * (0.5f + 0.7f * rough(c * 19.0f + 3.1f));
    float lane = exp((-b) * b / (width * width * 0.1f)) * smoothstep(0.38f, 0.7f, rough(c * 8.0f + 7.3f)) * (0.3f + 0.7f * middle);
    glow = glow * (1.0f - 0.9f * lane);
    return float4(mix(float3(0.62f, 0.7f, 1.0f), float3(1.0f, 0.86f, 0.7f), clamp(middle * middle * middle + bulge, 0.0f, 1.0f)) * glow, band + bulge);
}

inline __attribute__((always_inline)) float3 star_colour(float h) {
    float3 c = mix(float3(0.6f, 0.7f, 1.0f), float3(1.0f, 0.97f, 0.92f), smoothstep(0.0f, 0.45f, h));
    c = mix(c, float3(1.0f, 0.84f, 0.64f), smoothstep(0.74f, 0.9f, h));
    return mix(c, float3(1.0f, 0.64f, 0.46f), smoothstep(0.95f, 1.0f, h));
}

inline __attribute__((always_inline)) float3 star_layer(float3 c, float scale, float dense, float size_, float strength, float seed, float time, float twinkle) {
    float3 q = c * scale;
    float3 corner = floor(q - 0.5f);
    float wide = min(size_ * scale, 0.16f);
    float square = wide * wide;
    float most = min(9.0f * square, 0.16f);
    float3 all_ = float3(0.0f);
    for (int i = 0, i_end5 = 8; i < i_end5; i++) {
        float3 cell = corner + float3(float(i % 2), float((i / 2) % 2), float(i / 4));
        float h = random(cell + seed);
        if (h > dense) {
            continue;
        }
        float3 j = float3(random(cell + seed + 17.1f), random(cell + seed + 31.7f), random(cell + seed + 47.3f));
        float3 star = cell + 0.2f + 0.6f * j;
        float r = length(star);
        if (abs(r - scale) > 0.5f) {
            continue;
        }
        float3 far = q - star * (scale / r);
        if (dot(far, far) > most) {
            continue;
        }
        float m = random(cell + seed + 5.9f);
)"
R"(        float bright = strength * (0.012f + 0.1f * m * m * m + 3.0f * powr(m, 16.0f));
        float now = 1.0f + twinkle * (0.55f * sin(time * (9.0f + 7.0f * j.x) + m * 40.0f) + 0.45f * sin(time * (15.0f + 9.0f * j.y) + h * 90.0f));
        all_ = all_ + star_colour(random(cell + seed + 71.3f)) * (bright * max(now, 0.0f) * exp((-0.5f) * dot(far, far) / square));
    }
    return all_;
}

inline __attribute__((always_inline)) float4 moon_disc(float3 way, float4 moon, float3 sun, float pixel) {
    float3 across = normalize(cross(moon.xyz, select(float3(1.0f, 0.0f, 0.0f), float3(0.0f, 1.0f, 0.0f), abs(moon.y) < 0.99f)));
    float3 up = cross(moon.xyz, across);
    float2 uv = float2(dot(way, across), dot(way, up)) / moon.w;
    float r = length(uv);
    float soft = max(pixel / moon.w, 0.002f);
    if ((dot(way, moon.xyz) < 0.0f) || (r > 1.0f + soft)) {
        return float4(0.0f);
    }
    float edge = 1.0f - smoothstep(1.0f - soft, 1.0f + soft, r);
    float3 n = across * uv.x + up * uv.y - moon.xyz * sqrt(max(1.0f - r * r, 0.0f));
    float facing = dot(n, sun);
    float lit = smoothstep(-0.03f, 0.12f, facing) * (0.35f + 0.65f * max(facing, 0.0f));
    float seas = smoothstep(0.43f, 0.58f, rough(n * 2.2f + 11.0f));
    float paint = mix(0.5f, 1.0f, seas) * (0.82f + 0.18f * noise(n * 21.0f)) * (0.8f + 0.2f * noise(n * 55.0f));
    return float4((float3(1.0f, 0.97f, 0.92f) * paint * lit + float3(0.55f, 0.65f, 0.85f) * paint * 0.012f) * edge, edge);
}

inline __attribute__((always_inline)) float3 night_sky_sky(float3 way, float height, float3 day, S1_Air a, float3 sun, float3 sunlight, S2_Night night, float pixel, float3 lunar) {
    if (((night.glow.x <= 0.0f) && (night.glow.z < 0.5f)) && (night.moon_light.w < 0.5f)) {
        return float3(0.0f);
    }
    float low = 1.0f - max(way.y, 0.0f);
    float horizon = powr(low, 4.0f);
    float3 c = night.glow.x * night.glow.w * (float3(0.0012f, 0.0018f, 0.0034f) + float3(0.0022f, 0.0036f, 0.0034f) * horizon);
    float dusk = clamp(brightness(sunlight), 0.0f, 4.0f) * smoothstep(-0.21f, 0.0f, sun.y) * (1.0f - smoothstep(0.0f, 0.08f, sun.y));
    if (dusk > 0.0f) {
        float towards = max(dot(way.xz / max(length(way.xz), 0.0001f), sun.xz / max(length(sun.xz), 0.0001f)), 0.0f);
        float belt = powr(low, 6.0f) * (0.25f + 0.75f * towards * towards);
        c = c + dusk * dusk * a.kind.z * (float3(0.0016f, 0.0032f, 0.0075f) * (0.5f + 0.5f * powr(low, 2.0f)) + float3(0.012f, 0.0055f, 0.0022f) * belt);
    }
    float near = max(dot(way, night.moon.xyz), 0.0f);
    c = c + lunar * (float3(0.022f, 0.034f, 0.06f) * (0.25f + 0.75f * horizon) + float3(0.7f, 0.74f, 0.8f) * a.kind.y * (0.06f * powr(near, 24.0f) + 0.5f * powr(near, 600.0f)));
    c = c * smoothstep(-0.04f, 0.01f, way.y);
    if (pixel <= 0.0f) {
        return c;
    }
    float visible = 1.0f / (1.0f + brightness(day + c) * 500.0f) * (1.0f - 0.97f * min(dusk * 1.4f, 1.0f));
    float3 stars = float3(0.0f);
    if (night.glow.z > 0.5f) {
        float3 at = float3(dot(way, night.x_axis.xyz), dot(way, night.y_axis.xyz), dot(way, night.z_axis.xyz));
        float4 galaxy = milky_way(at);
        float size_ = max(pixel * 0.75f, 0.00035f);
        float twinkle = night.stars.w * (0.12f + 0.6f * horizon);
        stars = star_layer(at, 40.0f, 0.14f * night.stars.y, size_, 6.0f, 0.0f, night.glow.y, twinkle);
        stars = stars + star_layer(at, 95.0f, 0.22f * night.stars.y, size_, 1.8f, 101.0f, night.glow.y, twinkle);
        stars = stars + star_layer(at, 210.0f, clamp(0.12f * night.stars.y * (1.0f + 2.5f * galaxy.w), 0.0f, 0.95f), size_, 0.7f, 211.0f, night.glow.y, twinkle * 0.6f);
        stars = stars * (night.stars.x * (0.00085f * 0.00085f) / (size_ * size_)) + galaxy.xyz * (night.stars.z * 0.32f);
    }
    float4 disc = float4(0.0f);
    if (night.moon_light.w > 0.5f) {
        disc = moon_disc(way, night.moon, sun, pixel);
    }
    return c + to_sun(height, way, a) * (stars * visible * (1.0f - disc.w) + disc.xyz * (night.moon_light.y * 2.0f) * mix(0.35f, 1.0f, visible));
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

fragment float4 fs_main(Corner corner [[stage_in]], constant Sky& sky_var [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> depths [[texture(1)]], sampler depths_sampler [[sampler(1)]], texture2d<float> sun_map [[texture(2)]], texture2d<float> shafts [[texture(3)]], sampler shafts_sampler [[sampler(3)]], texture2d<float> far_clouds [[texture(4)]], sampler far_clouds_sampler [[sampler(4)]]) {
    float2 s = corner.screen;
    float3 sun = sky_var.sun.xyz;
    float4 layer = sky_var.layer;
    float2 wind = sky_var.weather.xy;
    if (sky_var.shaft_map.w < 0.0f) {
        float2 at = sky_var.shaft_map.xy + (s - 0.5f) * sky_var.shaft_map.z;
        return float4(float3(through_clouds(float3(at.x, layer.x, at.y), sun, sky_var, float2(0.0f))), 1.0f);
    }
    float2 uv = picture_uv(sky_var, s);
    float4 behind = picture.sample(picture_sampler, uv, level(0.0f));
    float depth = depths.sample(depths_sampler, picture_uv(sky_var, s + sky_var.world.zw), level(0.0f)).x;
    float4 options = sky_var.options;
    bool only_far = options.w < 0.0f;
    bool with_day = abs(options.w) > 1.5f;
    bool is_sky = only_far || (depth >= 1.0f);
    float3 origin = from_clip(sky_var, s, 0.0f);
    float3 whole = from_clip(sky_var, s, select(depth, 0.99999f, is_sky)) - origin;
    float3 way = normalize(whole);
    float reach = select(length(whole) * sky_var.world.x, 50000.0f, is_sky);
    float3 o = (origin + float3(sky_var.x_axis.w, sky_var.y_axis.w, sky_var.z_axis.w)) * sky_var.world.x - float3(0.0f, sky_var.world.y, 0.0f);
    float2 hit = in_layer(o, way, layer, reach);
    bool has_cloud = (hit.y > hit.x) && (layer.w > 0.0f);
    float along = dot(way, sun);
    bool has_shafts = (options.x > 0.5f) && (sky_var.weather.w > 0.0f);
    float shaft_reach = min(reach, options.y);
    float shaft_step = shaft_reach / sky_var.steps.w;
    bool from_day = false;
    if ((((options.w > 1.5f) && is_sky) && (along < 0.99985f)) && (abs(way.y) > 0.012f)) {
        from_day = true;
        if (has_shafts && (options.z > 0.5f)) {
            from_day = !may_be_shaded(sky_var, o + way * (0.5f * shaft_step), o + way * (shaft_reach - 0.5f * shaft_step));
        }
    }
    if ((!is_sky) && (!has_cloud)) {
        float all_ = select(0.0f, shaft_reach * sky_var.weather.w, options.x > 0.5f);
        float3 surface = max(behind.xyz, float3(0.0f));
        float3 most = all_ * phase(along, 0.65f) * sky_var.kind.z * abs(sky_var.sun_colour.xyz * sky_var.dust.xyz);
        float3 least = surface * (1.0f / 16384.0f);
        if (((most.x <= least.x) && (most.y <= least.y)) && (most.z <= least.z)) {
            return float4(surface * exp(-all_), behind.w);
        }
    }
    S1_Air a = air_of(sky_var);
    S2_Night night = night_of(sky_var);
    float3 sunlight = corner.sunlight;
    float3 lunar = corner.moonlight;
    if (o.y > layer.x) {
        sunlight = sky_var.sun_colour.xyz * to_sun(o.y, sun, a);
        lunar = moonlight(night, a, o.y);
    }
    float3 c = behind.xyz;
    if (is_sky && ((!only_far) || with_day)) {
        float2 beside = s + float2(sky_var.screen.x, 0.0f);
        float3 next = normalize(from_clip(sky_var, beside, 0.99999f) - from_clip(sky_var, beside, 0.0f));
        float3 day = sky(o, way, sun, a, sky_var.steps.x) * sky_var.sun_colour.xyz;
        float3 over = float3(0.0f);
        if (!only_far) {
            over = night_sky_sky(way, max(o.y, 1.0f), day, a, sun, sky_var.sun_colour.xyz, night, length(cross(way, next)), lunar);
        }
        if (from_day) {
            float4 ready = far_clouds.sample(far_clouds_sampler, uv, level(0.0f));
            return float4(ready.xyz + ready.w * over, behind.w);
        }
        c = day + over;
    }
    float3 shaft = float3(0.0f);
    float haze = 1.0f;
    if (((!only_far) || with_day) && has_shafts) {
        float kept = exp((-sky_var.weather.w) * shaft_step);
        float strength = (1.0f - kept) * phase(along, 0.65f) * sky_var.kind.z;
        float before = 1.0f;
        for (int i = 0, i_end6 = 32; i < i_end6; i++) {
            if (float(i) >= sky_var.steps.w) {
                break;
            }
            float3 p = o + way * ((float(i) + 0.5f) * shaft_step);
            float lit = 1.0f;
            if (options.z > 0.5f) {
                float4 place = sky_var.sun_projection * float4(in_scene(sky_var, p), 1.0f);
                float3 q = place.xyz / place.w;
                float2 at = picture_uv(sky_var, q.xy * 0.5f + 0.5f);
                float z = q.z / sky_var.screen.w + (sky_var.screen.w - 1.0f) / sky_var.screen.w;
                if ((((min(at.x, at.y) > 0.0f) && (max(at.x, at.y) < 1.0f)) && (z > 0.0f)) && (z < 1.0f)) {
                    lit = compared(sun_map, at, z);
                }
            }
            if (lit > 0.0f) {
                bool known = false;
                if (((sky_var.shaft_map.w > 0.0f) && (p.y <= layer.x)) && (layer.x + layer.y - p.y < 50000.0f * sun.y)) {
                    float2 entry = p.xz + sun.xz * ((layer.x - p.y) / sun.y) + wind;
                    float2 at = 0.5f + (entry - sky_var.shaft_map.xy) / sky_var.shaft_map.z;
                    float edge = 0.5f / 512.0f;
                    if ((min(at.x, at.y) >= edge) && (max(at.x, at.y) <= 1.0f - edge)) {
                        lit = lit * shafts.sample(shafts_sampler, picture_uv(sky_var, at), level(0.0f)).x;
                        known = true;
                    }
                }
                if (!known) {
                    lit = lit * through_clouds(p, sun, sky_var, wind);
                }
            }
            float cloud_left = sqrt(exp((-cloud(p, layer, wind)) * sky_var.weather.z * shaft_step));
            before = before * cloud_left;
            shaft = shaft + before * haze * strength * lit * sunlight * sky_var.dust.xyz;
            before = before * cloud_left;
            haze = haze * kept;
        }
    }
    float3 light = float3(0.0f);
    float left = 1.0f;
    if ((((options.w == 1.0f) && is_sky) && has_cloud) && (along < 0.99985f)) {
        float4 ready = far_clouds.sample(far_clouds_sampler, uv, level(0.0f));
        light = ready.xyz;
        left = ready.w;
    } else if (has_cloud) {
        float3 around = corner.around + sky_var.glow.x * sky_var.glow.w * float3(0.0012f, 0.0018f, 0.003f) + lunar * float3(0.012f, 0.016f, 0.024f);
        float3 to_moon = sky_var.moon.xyz;
        bool by_moon = (dot(lunar, lunar) > 1e-8f) && (to_moon.y > 0.0f);
        float moon_phase = 0.85f * phase(dot(way, to_moon), sky_var.sun.w) + 0.15f * phase(dot(way, to_moon), -0.2f);
        float sun_phase = 0.85f * phase(along, sky_var.sun.w) + 0.15f * phase(along, -0.2f);
        float offset = 0.2f + 0.6f * random(float3(floor(s / sky_var.screen.xy), 0.0f));
        float step_size = (hit.y - hit.x) / sky_var.steps.y;
        for (int i = 0, i_end7 = 96; i < i_end7; i++) {
            if ((float(i) >= sky_var.steps.y) || (left < 0.005f)) {
                break;
            }
)"
R"(            float3 p = o + way * (hit.x + (float(i) + offset) * step_size);
            float dense = cloud(p, layer, wind);
            if (dense <= 0.001f) {
                continue;
            }
            float3 there = sunlight * (sky_var.kind.z * through_clouds(p, sun, sky_var, wind) * sun_phase) + around;
            if (by_moon) {
                there = there + lunar * (moon_phase * through_clouds(p, to_moon, sky_var, wind));
            }
            float kept = exp((-dense) * sky_var.weather.z * step_size);
            light = light + left * (1.0f - kept) * there;
            left = left * kept;
        }
    }
    if (only_far && (!with_day)) {
        return float4(light, left);
    }
    return float4(max((c * left + light) * haze + shaft, float3(0.0f)), select(behind.w, left * haze, only_far));
}
)");

} // namespace nemi::render::physical_sky
