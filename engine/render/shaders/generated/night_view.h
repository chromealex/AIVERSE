// Made by tools/fledge/shaders.py from night_view.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::night_view {

inline constexpr const char* kVertex = R"(
struct Corner {
    vec4 position;
    vec2 at;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    Corner _tmp_return = Corner(vec4(at, 0.0, 1.0), at);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.at;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    vec2 at;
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
struct View {
    vec4 right;
    vec4 up;
    vec4 middle;
    vec4 sun;
    S2_Night night;
    S1_Air air;
};
layout(std140) uniform U0 { View u0; };

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 ball(vec3 o, vec3 d, float r) {
    float b = dot(o, d);
    float h_1 = ((b * b) - (dot(o, o) - (r * r)));
    if ((h_1 < 0.0)) {
        return vec2(1.0, -1.0);
    }
    return vec2((-(b) - sqrt(h_1)), (-(b) + sqrt(h_1)));
}

vec3 to_sun(float height, vec3 sun, S1_Air air) {
    vec2 all_ = vec2(0.0);
    int j = 0;
    vec3 p_3 = vec3(0.0, (air.globe.x + max(height, 1.0)), 0.0);
    vec2 _e13 = ball(p_3, sun, air.globe.x);
    if ((_e13.x > 0.0)) {
        return vec3(0.0);
    }
    vec2 _e21 = ball(p_3, sun, air.globe.y);
    float step_size = (max(_e21.y, 0.0) / 8.0);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e58 = j;
            j = (_e58 + 1);
        }
        loop_init = false;
        int _e33 = j;
        if ((_e33 < 8)) {
        } else {
            break;
        }
        {
            int _e35 = j;
            vec3 p_2_ = (p_3 + (sun * ((float(_e35) + 0.5) * step_size)));
            vec2 _e42 = all_;
            all_ = (_e42 + (exp((vec2(-(max((length(p_2_) - air.globe.x), 0.0))) / air.globe.zw)) * step_size));
        }
    }
    float _e69 = all_.x;
    float _e79 = all_.y;
    return exp(((-((vec3(5.802e-6, 1.3558e-5, 3.31e-5) * air.kind.x)) * _e69) - (((vec3(3.996e-6) * air.kind.y) * 1.1) * _e79)));
}

vec3 moonlight(S2_Night night, S1_Air a, float height_1) {
    if (((night.moon_light.w < 0.5) || (night.moon_light.z <= 0.0))) {
        return vec3(0.0);
    }
    vec3 _e16 = to_sun(height_1, night.moon.xyz, a);
    vec3 left = (_e16 * night.moon_light.z);
    return ((vec3(0.72, 0.84, 1.0) * left) * ((night.moon_light.y * pow(night.moon_light.x, 1.5)) * 0.25));
}

float brightness(vec3 c) {
    return dot(c, vec3(0.2126, 0.7152, 0.0722));
}

float random(vec3 at_1) {
    vec3 p = vec3(0.0);
    p = fract((at_1 * 0.1031));
    vec3 _e5 = p;
    vec3 _e6 = p;
    vec3 _e7 = p;
    p = (_e5 + vec3(dot(_e6, (_e7.yzx + vec3(33.33)))));
    float _e16 = p.x;
    float _e18 = p.y;
    float _e21 = p.z;
    return fract(((_e16 + _e18) * _e21));
}

float noise(vec3 p_1) {
    vec3 i_1 = floor(p_1);
    vec3 d_1 = (p_1 - i_1);
    vec3 f = ((d_1 * d_1) * (vec3(3.0) - (2.0 * d_1)));
    float _e10 = random(i_1);
    float _e16 = random((i_1 + vec3(1.0, 0.0, 0.0)));
    float _e24 = random((i_1 + vec3(0.0, 1.0, 0.0)));
    float _e30 = random((i_1 + vec3(1.0, 1.0, 0.0)));
    float low = mix(mix(_e10, _e16, f.x), mix(_e24, _e30, f.x), f.y);
    float _e40 = random((i_1 + vec3(0.0, 0.0, 1.0)));
    float _e46 = random((i_1 + vec3(1.0, 0.0, 1.0)));
    float _e54 = random((i_1 + vec3(0.0, 1.0, 1.0)));
    float _e58 = random((i_1 + vec3(1.0)));
    float high = mix(mix(_e40, _e46, f.x), mix(_e54, _e58, f.x), f.y);
    return mix(low, high, f.z);
}

float rough(vec3 p_2) {
    float _e1 = noise(p_2);
    float _e6 = noise((p_2 * 2.07));
    float _e12 = noise((p_2 * 4.13));
    float _e18 = noise((p_2 * 8.21));
    return ((((0.5 * _e1) + (0.25 * _e6)) + (0.125 * _e12)) + (0.0625 * _e18));
}

vec4 milky_way(vec3 c_1) {
    float glow = 0.0;
    float to_middle = dot(c_1, vec3(-0.055, -0.8734, -0.4839));
    float middle = max(to_middle, 0.0);
    float b_1 = dot(c_1, vec3(-0.8677, -0.198, 0.456));
    float width = (0.1 + ((0.14 * middle) * middle));
    float band = exp(((-(b_1) * b_1) / (width * width)));
    float bulge = exp((-((1.0 - to_middle)) * 35.0));
    float _e31 = rough((c_1 * 5.0));
    float _e51 = rough(((c_1 * 19.0) + vec3(3.1)));
    glow = ((((band * (0.2 + ((1.2 * _e31) * _e31))) * (0.7 + (0.6 * middle))) + (bulge * 1.2)) * (0.5 + (0.7 * _e51)));
    float _e70 = rough(((c_1 * 8.0) + vec3(7.3)));
    float lane = ((exp(((-(b_1) * b_1) / ((width * width) * 0.1))) * smoothstep(0.38, 0.7, _e70)) * (0.3 + (0.7 * middle)));
    float _e80 = glow;
    glow = (_e80 * (1.0 - (0.9 * lane)));
    float _e101 = glow;
    return vec4((mix(vec3(0.62, 0.7, 1.0), vec3(1.0, 0.86, 0.7), clamp((((middle * middle) * middle) + bulge), 0.0, 1.0)) * _e101), (band + bulge));
}

vec3 star_colour(float h) {
    vec3 c_2 = vec3(0.0);
    c_2 = mix(vec3(0.6, 0.7, 1.0), vec3(1.0, 0.97, 0.92), smoothstep(0.0, 0.45, h));
    vec3 _e14 = c_2;
    c_2 = mix(_e14, vec3(1.0, 0.84, 0.64), smoothstep(0.74, 0.9, h));
    vec3 _e23 = c_2;
    return mix(_e23, vec3(1.0, 0.64, 0.46), smoothstep(0.95, 1.0, h));
}

vec3 star_layer(vec3 c_3, float scale, float dense, float size, float strength, float seed, float time, float twinkle) {
    vec3 all_1 = vec3(0.0);
    int i = 0;
    vec3 q = (c_3 * scale);
    vec3 corner_1 = floor((q - vec3(0.5)));
    float wide = min((size * scale), 0.16);
    float square = (wide * wide);
    float most = min((9.0 * square), 0.16);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e150 = i;
            i = (_e150 + 1);
        }
        loop_init_1 = false;
        int _e27 = i;
        if ((_e27 < 8)) {
        } else {
            break;
        }
        {
            int _e29 = i;
            int _e33 = i;
            int _e35 = (_e33 / 2);
            int _e39 = i;
            vec3 cell = (corner_1 + vec3(float((_e29 - 2 * (_e29 / 2))), float((_e35 - 2 * (_e35 / 2))), float((_e39 / 4))));
            float _e47 = random((cell + vec3(seed)));
            if ((_e47 > dense)) {
                continue;
            }
            float _e54 = random(((cell + vec3(seed)) + vec3(17.1)));
            float _e60 = random(((cell + vec3(seed)) + vec3(31.7)));
            float _e66 = random(((cell + vec3(seed)) + vec3(47.3)));
            vec3 j_1 = vec3(_e54, _e60, _e66);
            vec3 star = ((cell + vec3(0.2)) + (0.6 * j_1));
            float r_1 = length(star);
            if ((abs((r_1 - scale)) > 0.5)) {
                continue;
            }
            vec3 far = (q - (star * (scale / r_1)));
            if ((dot(far, far) > most)) {
                continue;
            }
            float _e89 = random(((cell + vec3(seed)) + vec3(5.9)));
            float bright = (strength * ((0.012 + (((0.1 * _e89) * _e89) * _e89)) + (3.0 * pow(_e89, 16.0))));
            float now = (1.0 + (twinkle * ((0.55 * sin(((time * (9.0 + (7.0 * j_1.x))) + (_e89 * 40.0)))) + (0.45 * sin(((time * (15.0 + (9.0 * j_1.y))) + (_e47 * 90.0)))))));
            vec3 _e130 = all_1;
            float _e136 = random(((cell + vec3(seed)) + vec3(71.3)));
            vec3 _e137 = star_colour(_e136);
            all_1 = (_e130 + (_e137 * ((bright * max(now, 0.0)) * exp(((-0.5 * dot(far, far)) / square)))));
        }
    }
    vec3 _e152 = all_1;
    return _e152;
}

vec4 moon_disc(vec3 way, vec4 moon, vec3 sun_1, float pixel) {
    vec3 across = normalize(cross(moon.xyz, ((abs(moon.y) < 0.99) ? vec3(0.0, 1.0, 0.0) : vec3(1.0, 0.0, 0.0))));
    vec3 up = cross(moon.xyz, across);
    vec2 uv = (vec2(dot(way, across), dot(way, up)) / vec2(moon.w));
    float r_2 = length(uv);
    float soft = max((pixel / moon.w), 0.002);
    if (((dot(way, moon.xyz) < 0.0) || (r_2 > (1.0 + soft)))) {
        return vec4(0.0);
    }
    float edge = (1.0 - smoothstep((1.0 - soft), (1.0 + soft), r_2));
    vec3 n = (((across * uv.x) + (up * uv.y)) - (moon.xyz * sqrt(max((1.0 - (r_2 * r_2)), 0.0))));
    float facing = dot(n, sun_1);
    float lit = (smoothstep(-0.03, 0.12, facing) * (0.35 + (0.65 * max(facing, 0.0))));
    float _e80 = rough(((n * 2.2) + vec3(11.0)));
    float seas = smoothstep(0.43, 0.58, _e80);
    float _e89 = noise((n * 21.0));
    float _e97 = noise((n * 55.0));
    float paint = ((mix(0.5, 1.0, seas) * (0.82 + (0.18 * _e89))) * (0.8 + (0.2 * _e97)));
    return vec4(((((vec3(1.0, 0.97, 0.92) * paint) * lit) + ((vec3(0.55, 0.65, 0.85) * paint) * 0.012)) * edge), edge);
}

vec3 sky(vec3 way_1, float height_2, vec3 day, S1_Air a_1, vec3 sun_2, vec3 sunlight, S2_Night night_1, float pixel_1, vec3 lunar) {
    vec3 c_4 = vec3(0.0);
    vec3 stars = vec3(0.0);
    vec4 disc = vec4(0.0);
    if ((((night_1.glow.x <= 0.0) && (night_1.glow.z < 0.5)) && (night_1.moon_light.w < 0.5))) {
        return vec3(0.0);
    }
    float low_1 = (1.0 - max(way_1.y, 0.0));
    float horizon = pow(low_1, 4.0);
    c_4 = ((night_1.glow.x * night_1.glow.w) * (vec3(0.0012, 0.0018, 0.0034) + (vec3(0.0022, 0.0036, 0.0034) * horizon)));
    float _e49 = brightness(sunlight);
    float dusk = ((clamp(_e49, 0.0, 4.0) * smoothstep(-0.21, 0.0, sun_2.y)) * (1.0 - smoothstep(0.0, 0.08, sun_2.y)));
    if ((dusk > 0.0)) {
        float towards = max(dot((way_1.xz / vec2(max(length(way_1.xz), 0.0001))), (sun_2.xz / vec2(max(length(sun_2.xz), 0.0001)))), 0.0);
        float belt = (pow(low_1, 6.0) * (0.25 + ((0.75 * towards) * towards)));
        vec3 _e92 = c_4;
        c_4 = (_e92 + (((dusk * dusk) * a_1.kind.z) * ((vec3(0.0016, 0.0032, 0.0075) * (0.5 + (0.5 * pow(low_1, 2.0)))) + (vec3(0.012, 0.0055, 0.0022) * belt))));
    }
    float near = max(dot(way_1, night_1.moon.xyz), 0.0);
    vec3 _e121 = c_4;
    c_4 = (_e121 + (lunar * ((vec3(0.022, 0.034, 0.06) * (0.25 + (0.75 * horizon))) + ((vec3(0.7, 0.74, 0.8) * a_1.kind.y) * ((0.06 * pow(near, 24.0)) + (0.5 * pow(near, 600.0)))))));
    vec3 _e151 = c_4;
    c_4 = (_e151 * smoothstep(-0.04, 0.01, way_1.y));
    if ((pixel_1 <= 0.0)) {
        vec3 _e159 = c_4;
        return _e159;
    }
    vec3 _e160 = c_4;
    float _e162 = brightness((day + _e160));
    float visible = ((1.0 / (1.0 + (_e162 * 500.0))) * (1.0 - (0.97 * min((dusk * 1.4), 1.0))));
    if ((night_1.glow.z > 0.5)) {
        vec3 at_2 = vec3(dot(way_1, night_1.x_axis.xyz), dot(way_1, night_1.y_axis.xyz), dot(way_1, night_1.z_axis.xyz));
        vec4 _e195 = milky_way(at_2);
        float size_1 = max((pixel_1 * 0.75), 0.00035);
        float twinkle_1 = (night_1.stars.w * (0.12 + (0.6 * horizon)));
        vec3 _e216 = star_layer(at_2, 40.0, (0.14 * night_1.stars.y), size_1, 6.0, 0.0, night_1.glow.y, twinkle_1);
        stars = _e216;
        vec3 _e217 = stars;
        vec3 _e227 = star_layer(at_2, 95.0, (0.22 * night_1.stars.y), size_1, 1.8, 101.0, night_1.glow.y, twinkle_1);
        stars = (_e217 + _e227);
        vec3 _e229 = stars;
        vec3 _e250 = star_layer(at_2, 210.0, clamp(((0.12 * night_1.stars.y) * (1.0 + (2.5 * _e195.w))), 0.0, 0.95), size_1, 0.7, 211.0, night_1.glow.y, (twinkle_1 * 0.6));
        stars = (_e229 + _e250);
        vec3 _e252 = stars;
        stars = ((_e252 * ((night_1.stars.x * 7.225e-7) / (size_1 * size_1))) + (_e195.xyz * (night_1.stars.z * 0.32)));
    }
    if ((night_1.moon_light.w > 0.5)) {
        vec4 _e275 = moon_disc(way_1, night_1.moon, sun_2, pixel_1);
        disc = _e275;
    }
    vec3 _e276 = c_4;
    vec3 _e277 = to_sun(height_2, way_1, a_1);
    vec3 _e278 = stars;
    float _e281 = disc.w;
    vec4 _e285 = disc;
    return (_e276 + (_e277 * (((_e278 * visible) * (1.0 - _e281)) + ((_e285.xyz * (night_1.moon_light.y * 2.0)) * mix(0.35, 1.0, visible)))));
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    View view = u0;
    vec3 way_2 = normalize(((view.middle.xyz + (corner.at.x * view.right.xyz)) + (corner.at.y * view.up.xyz)));
    vec3 _e21 = moonlight(view.night, view.air, 1.0);
    vec3 _e33 = sky(way_2, 1.0, vec3(0.0), view.air, view.sun.xyz, vec3(1.0), view.night, view.middle.w, _e21);
    _fs2p_location0 = vec4(pow((vec3(1.0) - exp((-(max(_e33, vec3(0.0))) * 3.0))), vec3(0.45454547)), 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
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

struct View {
    float4 right;
    float4 up;
    float4 middle;
    float4 sun;
    S2_Night night;
    S1_Air air;
};

struct vs_main_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Corner{float4(at, 0.0f, 1.0f), at};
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

inline __attribute__((always_inline)) float brightness(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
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
    for (int i = 0, i_end2 = 8; i < i_end2; i++) {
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
        float bright = strength * (0.012f + 0.1f * m * m * m + 3.0f * powr(m, 16.0f));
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

inline __attribute__((always_inline)) float3 sky(float3 way, float height, float3 day, S1_Air a, float3 sun, float3 sunlight, S2_Night night, float pixel, float3 lunar) {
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

fragment float4 fs_main(Corner corner [[stage_in]], constant View& view [[buffer(1)]]) {
    float3 way = normalize(view.middle.xyz + corner.at.x * view.right.xyz + corner.at.y * view.up.xyz);
    float3 lunar = moonlight(view.night, view.air, 1.0f);
    float3 light = sky(way, 1.0f, float3(0.0f), view.air, view.sun.xyz, float3(1.0f), view.night, view.middle.w, lunar);
    return float4(powr(1.0f - exp((-max(light, float3(0.0f))) * 3.0f), float3(1.0f / 2.2f)), 1.0f);
}
)");

} // namespace nemi::render::night_view
