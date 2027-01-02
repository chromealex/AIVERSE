// Made by tools/fledge/shaders.py from lit.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::lit {

namespace whole {

inline constexpr const char* kVertex = R"(
struct Thing {
    mat4x4 model;
    vec4 colour;
    vec4 look;
#if defined(NEMI_NEREID_RIPPLE_ATLAS)
    vec4 ring_rows;
#endif
#if !defined(NEMI_NEREID_RIPPLE_ATLAS)
    vec4 rings[16];
#endif
#if !defined(NEMI_NEREID_RIPPLE_ATLAS)
    vec4 ring_shapes[16];
#endif
    vec4 wind;
    vec4 flow;
    vec4 foam;
    vec4 flow_field;
};

struct S7_Frame {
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

struct S9_Pages {
    vec4 right;
    vec4 up;
    vec4 sun;
    vec4 range;
    vec4 source;
    vec4 u_layout;
    mat4x4 near_levels;
    mat4x4 far_levels;
};

struct View {
    S7_Frame frame;
#if defined(NEMI_SUN_PAGES)
    mat4x4 probes_a;
#endif
#if defined(NEMI_SUN_PAGES)
    mat4x4 probes_b;
#endif
#if defined(NEMI_SUN_PAGES)
    mat4x4 probes_c;
#endif
#if defined(NEMI_SUN_PAGES)
    mat4x4 probes_d;
#endif
#if defined(NEMI_SUN_PAGES)
    mat4x4 probes_e;
#endif
#if defined(NEMI_SUN_PAGES)
    mat4x4 probes_f;
#endif
#if defined(NEMI_SUN_PAGES)
    vec4 probes_g;
#endif
#if defined(NEMI_SUN_PAGES)
    S9_Pages pages;
#endif
};

struct Tile {
    vec4 crop;
    vec4 screen;
    vec4 owner;
};

struct Corner {
    vec4 position;
    vec3 n;
    vec3 place;
    vec4 paint;
};

layout(std140) uniform U0 { Thing u0; };

layout(std140) uniform U1 { View u1; };

#if defined(NEMI_TILE)
layout(std140) uniform U7 { Tile u7; };
#endif

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec3 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
smooth out vec3 _vs2fs_location0;
smooth out vec3 _vs2fs_location1;
smooth out vec4 _vs2fs_location2;

vec2 on_coarser_rim(vec2 p_1, float part_1) {
    if ((dot(p_1, p_1) == 0.0)) {
        return p_1;
    }
    float number_var_1 = floor((atan(p_1.y, p_1.x) / 0.09817477));
    float odd_1 = (number_var_1 - (2.0 * floor((number_var_1 * 0.5))));
    float e_1 = ((number_var_1 + odd_1) * 0.09817477);
    float o_1 = (((number_var_1 + 1.0) - odd_1) * 0.09817477);
    float off_1 = (abs(((cos(e_1) * p_1.y) - (sin(e_1) * p_1.x))) / sin(0.09817477));
    return (p_1 - (((vec2(cos(o_1), sin(o_1)) * off_1) * (1.0 - cos(0.09817477))) * part_1));
}

void main() {
    vec3 at_1 = _p2vs_location0;
    vec3 n_1 = _p2vs_location1;
    vec4 paint_1 = _p2vs_location2;
    vec3 own_1 = vec3(0.0);
    vec4 position_1 = vec4(0.0);
    own_1 = at_1;
    float _e9 = u0.look.z;
    float _e15 = u0.look.z;
    if (((_e9 >= 2.0) && (_e15 <= 3.0))) {
        vec3 _e19 = own_1;
        float _e24 = u0.look.z;
        vec2 _e27 = on_coarser_rim(_e19.xz, (_e24 - 2.0));
        float _e30 = own_1.y;
        own_1 = vec3(_e27.x, _e30, _e27.y);
    }
    mat4x4 _e35 = u0.model;
    vec3 _e36 = own_1;
    vec4 place_1 = (_e35 * vec4(_e36, 1.0));
    mat4x4 _e43 = u1.frame.view_projection;
    position_1 = (_e43 * place_1);
#if defined(NEMI_TILE)
    {
        vec4 _e47 = position_1;
        float _e53 = position_1.w;
        vec4 _e58 = position_1;
        position_1 = vec4(((_e47.xy * u7.crop.xy) + (_e53 * u7.crop.zw)), _e58.zw);
    }
#endif
    vec4 _e61 = position_1;
    mat4x4 _e64 = u0.model;
    Corner _tmp_return = Corner(_e61, (_e64 * vec4(n_1, 0.0)).xyz, place_1.xyz, paint_1);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.n;
    _vs2fs_location1 = _tmp_return.place;
    _vs2fs_location2 = _tmp_return.paint;
    return;
}

)";

inline constexpr const char* kFragment = R"(
struct Thing {
    mat4x4 model;
    vec4 colour;
    vec4 look;
#if defined(NEMI_NEREID_RIPPLE_ATLAS)
    vec4 ring_rows;
#endif
#if !defined(NEMI_NEREID_RIPPLE_ATLAS)
    vec4 rings[16];
#endif
#if !defined(NEMI_NEREID_RIPPLE_ATLAS)
    vec4 ring_shapes[16];
#endif
    vec4 wind;
    vec4 flow;
    vec4 foam;
    vec4 flow_field;
};

struct S7_Frame {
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

struct S9_Pages {
    vec4 right;
    vec4 up;
    vec4 sun;
    vec4 range;
    vec4 source;
    vec4 u_layout;
    mat4x4 near_levels;
    mat4x4 far_levels;
};

struct View {
    S7_Frame frame;
#if defined(NEMI_SUN_PAGES)
    mat4x4 probes_a;
#endif
#if defined(NEMI_SUN_PAGES)
    mat4x4 probes_b;
#endif
#if defined(NEMI_SUN_PAGES)
    mat4x4 probes_c;
#endif
#if defined(NEMI_SUN_PAGES)
    mat4x4 probes_d;
#endif
#if defined(NEMI_SUN_PAGES)
    mat4x4 probes_e;
#endif
#if defined(NEMI_SUN_PAGES)
    mat4x4 probes_f;
#endif
#if defined(NEMI_SUN_PAGES)
    vec4 probes_g;
#endif
#if defined(NEMI_SUN_PAGES)
    S9_Pages pages;
#endif
};

struct Tile {
    vec4 crop;
    vec4 screen;
    vec4 owner;
};

struct Corner {
    vec4 position;
    vec3 n;
    vec3 place;
    vec4 paint;
};

struct Drawn {
    vec4 colour;
    vec4 tile;
};

struct S10_SunPlace {
    vec2 uv;
    float depth;
    bool outside;
    vec2 slope;
    float footprint;
};

struct S12_Seen {
    vec2 uv;
    float depth;
};

struct S6_Lamp {
    vec3 way;
    vec3 light;
    float facing;
};

#if !defined(NEMI_NO_LIGHT_GRID)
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

struct S3_GridLamp {
    vec3 light;
    vec3 way;
    float facing;
    float shines;
};

#endif
struct S3_Lit {
    vec3 diffuse;
    vec3 shine;
    float open;
};

struct S3_Near {
    vec3 way;
    float fade;
    float distance_;
};

struct S8_Place {
    vec3 at;
    bool sky;
};

struct S8_Hit {
    vec3 colour;
    float sure;
};

layout(std140) uniform U0 { Thing u0; };

layout(std140) uniform U1 { View u1; };

layout(std140) uniform U2 { vec4 u2[83]; };

#if defined(NEMI_PAGE_LAMPS)
layout(std140) uniform U3 { vec4 u3[246]; };
#endif

#if defined(NEMI_TILE)
layout(std140) uniform U7 { Tile u7; };
#endif

#if defined(NEMI_HW_SHADOW)
uniform highp sampler2DShadow tex0;

#endif
#if !defined(NEMI_HW_SHADOW)
uniform highp sampler2D tex0;

#endif
#if !(defined(NEMI_PAGE_LAMPS))
uniform highp sampler2D tex1;
#endif

uniform highp sampler2D tex2;

#if !(defined(NEMI_MOBILE_SINGLE_COMPARE))
uniform highp sampler2D tex3;
#endif

uniform highp sampler2D tex4;

uniform highp sampler2D tex5;

#if !(defined(NEMI_NEREID_MOBILE_LITE))
uniform highp sampler2D tex6;
#endif

uniform highp sampler2D tex7;

#if (defined(NEMI_NEREID_RIPPLE_ATLAS) && defined(NEMI_NEREID_RIPPLE_GPU_CULL)) || ((defined(NEMI_NEREID_RIPPLE_ATLAS)) && (defined(NEMI_NEREID_RIPPLE_ATLAS) && defined(NEMI_NEREID_RIPPLE_GPU_SELECTION)))
uniform highp sampler2D tex8;
#endif

#if (defined(NEMI_NEREID_RIPPLE_ATLAS)) && (defined(NEMI_NEREID_RIPPLE_ATLAS) && defined(NEMI_NEREID_RIPPLE_GPU_SELECTION))
uniform highp sampler2D tex9;
#endif

#if defined(NEMI_VULKAN) || defined(__METAL_VERSION__)
uniform highp sampler2D tex24;
#endif

#if defined(NEMI_SUN_PAGES)
uniform highp sampler2D tex25;
#endif

#if defined(NEMI_SUN_PAGES)
uniform highp sampler2DArray tex26;
#endif

#if (defined(NEMI_SUN_PAGES)) && (defined(NEMI_SUN_PAGES) && defined(NEMI_SUN_PAGES_SPLIT))
uniform highp sampler2D tex27;
#endif

#if (defined(NEMI_SUN_PAGES)) && (defined(NEMI_SUN_PAGES) && defined(NEMI_SUN_PAGES_SPLIT))
uniform highp sampler2DArray tex28;
#endif

#if defined(NEMI_PAGE_LAMPS)
#if !defined(NEMI_SUN_PAGES)
uniform highp sampler2D tex25;
#define tex29 tex25
#else
uniform highp sampler2D tex29;
#endif
#endif

#if defined(NEMI_PAGE_LAMPS)
#if !defined(NEMI_SUN_PAGES)
uniform highp sampler2DArray tex26;
#define tex30 tex26
#else
uniform highp sampler2DArray tex30;
#endif
#endif

#if defined(NEMI_HW_SHADOW)
#if (!defined(NEMI_HW_SHADOW)) || (defined(NEMI_PAGE_LAMPS))
#if !defined(NEMI_SUN_PAGES)
uniform highp sampler2DShadow tex27;
#define tex31 tex27
#else
uniform highp sampler2DShadow tex31;
#endif
#endif

#endif
#if !defined(NEMI_HW_SHADOW)
#if defined(NEMI_PAGE_LAMPS)
#if !defined(NEMI_SUN_PAGES)
uniform highp sampler2D tex27;
#define tex31 tex27
#else
uniform highp sampler2D tex31;
#endif
#endif

#endif
smooth in vec3 _vs2fs_location0;
smooth in vec3 _vs2fs_location1;
smooth in vec4 _vs2fs_location2;
layout(location = 0) out vec4 _fs2p_location0;
#if defined(NEMI_TILE)
layout(location = 1) out vec4 _fs2p_location1;
#endif

#if (defined(NEMI_MOBILE_SINGLE_COMPARE) && (defined(NEMI_NEREID_WAVE_LOD) || defined(NEMI_NEREID_OPTICS_LOD))) || (defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && !defined(NEMI_NEREID_FOAM_LOD_DISABLED))
bool is_number(float x_1) {
    return (abs(x_1) <= 3.4e38);
}
#endif

#if defined(NEMI_MOBILE_SINGLE_COMPARE) && (defined(NEMI_NEREID_WAVE_LOD) || defined(NEMI_NEREID_OPTICS_LOD))
float footprint_of(vec2 place_1, float distance_1) {
    bool local_1 = false;
    vec2 _e2 = dFdx(place_1);
    vec2 _e4 = dFdy(place_1);
    float pixel_1 = max(length(_e2), length(_e4));
    bool _e7 = is_number(pixel_1);
    if (!(!(_e7))) {
        bool _e12 = is_number(distance_1);
        local_1 = !(_e12);
    } else {
        local_1 = true;
    }
    bool _e15 = local_1;
    if (_e15) {
        return 0.0;
    }
    return (pixel_1 * smoothstep(24.0, 64.0, distance_1));
}
#endif

Drawn finished(vec4 c_1, vec4 owner_1) {
    Drawn drawn_1 = Drawn(vec4(0.0), vec4(0.0));
    drawn_1 = Drawn(c_1, vec4(0.0));
#if defined(NEMI_TILE)
    {
        drawn_1.tile = owner_1;
    }
#endif
#if defined(NEMI_TILE) && defined(NEMI_TILE_NATIVE)
    {
        vec4 _e11 = drawn_1.tile;
        drawn_1.colour = _e11;
    }
#endif
    Drawn _e12 = drawn_1;
    return _e12;
}

#if NEMI_HDR
vec3 encode(vec3 c_1) {
    {
        return max(c_1, vec3(0.0));
    }
}

#endif
#if !NEMI_HDR
vec3 encode(vec3 c_1) {
    return sqrt(c_1);
}

#endif
#if NEMI_HDR
vec3 decode(vec3 c_1) {
    {
        vec3 c_2 = max(c_1, vec3(0.0));
        vec3 low_1 = (c_2 / vec3(12.92));
        vec3 high_1 = pow(((c_2 + vec3(0.055)) / vec3(1.055)), vec3(2.4));
        return vec3(((c_2.x <= 0.04045) ? low_1.x : high_1.x), ((c_2.y <= 0.04045) ? low_1.y : high_1.y), ((c_2.z <= 0.04045) ? low_1.z : high_1.z));
    }
}

#endif
#if !NEMI_HDR
vec3 decode(vec3 c_1) {
    return (c_1 * c_1);
}

#endif
float bend(vec2 p_1) {
    return ((0.65 * sin(((p_1.x * 0.37) + sin((p_1.y * 0.29))))) + (0.4 * sin(((p_1.y * 0.53) - (p_1.x * 0.19)))));
}

vec2 wave(vec2 p_1, float seconds_1, float bend_var_1, vec2 way_1, float often_1, float high_1) {
    return (way_1 * ((often_1 * high_1) * cos((((dot(p_1, way_1) * often_1) + ((seconds_1 * sqrt(often_1)) * 1.3)) + bend_var_1))));
}

float random_slope(vec2 p_1) {
    return fract((sin(dot(p_1, vec2(127.1, 311.7))) * 43758.5));
}

vec2 noise_slope(vec2 p_1, float seconds_1, bool bent_1) {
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

vec2 slope(vec2 p_1, float seconds_1, bool bent_1) {
    vec2 sum_1 = vec2(0.0);
    float _e3 = bend(p_1);
    float by_1 = (bent_1 ? _e3 : 0.0);
    vec2 _e11 = wave(p_1, seconds_1, by_1, vec2(0.951, 0.309), 0.61, 0.06);
    sum_1 = _e11;
    vec2 _e13 = sum_1;
    vec2 _e19 = wave(p_1, seconds_1, by_1, vec2(-0.454, 0.891), 0.97, 0.045);
    sum_1 = (_e13 + _e19);
    vec2 _e21 = sum_1;
    vec2 _e27 = wave(p_1, seconds_1, by_1, vec2(0.588, -0.809), 1.63, 0.036);
    sum_1 = (_e21 + _e27);
    vec2 _e29 = sum_1;
    vec2 _e35 = wave(p_1, seconds_1, by_1, vec2(-0.978, -0.208), 2.71, 0.026);
    sum_1 = (_e29 + _e35);
    vec2 _e37 = sum_1;
    vec2 _e43 = wave(p_1, seconds_1, by_1, vec2(0.139, 0.99), 4.37, 0.018);
    sum_1 = (_e37 + _e43);
    vec2 _e45 = sum_1;
    vec2 _e51 = wave(p_1, seconds_1, by_1, vec2(0.743, 0.669), 6.91, 0.012);
    sum_1 = (_e45 + _e51);
    vec2 _e53 = sum_1;
    vec2 _e54 = noise_slope(p_1, seconds_1, bent_1);
    return (_e53 + (_e54 * 0.09));
}

#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_WAVE_LOD)
vec2 seen_wave(vec2 p_1, float seconds_1, float by_1, vec2 way_1, float often_1, float high_1, float footprint_1) {
    float weight_1 = (1.0 - smoothstep(0.7, 2.4, (often_1 * footprint_1)));
    if ((weight_1 <= 0.0)) {
        return vec2(0.0);
    }
    vec2 _e17 = wave(p_1, seconds_1, by_1, way_1, often_1, high_1);
    return (_e17 * weight_1);
}
#endif

#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_WAVE_LOD)
vec2 seen_slope(vec2 p_1, float seconds_1, bool bent_1, float footprint_1) {
    vec2 sum_1 = vec2(0.0);
    if ((footprint_1 <= 0.1)) {
        vec2 _e6 = slope(p_1, seconds_1, bent_1);
        return _e6;
    }
    if ((footprint_1 < 4.0)) {
        float _e12 = bend(p_1);
        float by_1 = (bent_1 ? _e12 : 0.0);
        vec2 _e15 = sum_1;
        vec2 _e21 = seen_wave(p_1, seconds_1, by_1, vec2(0.951, 0.309), 0.61, 0.06, footprint_1);
        sum_1 = (_e15 + _e21);
        vec2 _e23 = sum_1;
        vec2 _e29 = seen_wave(p_1, seconds_1, by_1, vec2(-0.454, 0.891), 0.97, 0.045, footprint_1);
        sum_1 = (_e23 + _e29);
        vec2 _e31 = sum_1;
        vec2 _e37 = seen_wave(p_1, seconds_1, by_1, vec2(0.588, -0.809), 1.63, 0.036, footprint_1);
        sum_1 = (_e31 + _e37);
        vec2 _e39 = sum_1;
        vec2 _e45 = seen_wave(p_1, seconds_1, by_1, vec2(-0.978, -0.208), 2.71, 0.026, footprint_1);
        sum_1 = (_e39 + _e45);
        vec2 _e47 = sum_1;
        vec2 _e53 = seen_wave(p_1, seconds_1, by_1, vec2(0.139, 0.99), 4.37, 0.018, footprint_1);
        sum_1 = (_e47 + _e53);
        vec2 _e55 = sum_1;
        vec2 _e61 = seen_wave(p_1, seconds_1, by_1, vec2(0.743, 0.669), 6.91, 0.012, footprint_1);
        sum_1 = (_e55 + _e61);
    }
    float weight_1 = (1.0 - smoothstep(0.35, 1.1, footprint_1));
    if ((weight_1 > 0.0)) {
        vec2 _e70 = sum_1;
        vec2 _e71 = noise_slope(p_1, seconds_1, bent_1);
        sum_1 = (_e70 + (_e71 * (0.09 * weight_1)));
    }
    vec2 _e76 = sum_1;
    return _e76;
}
#endif

float patches(vec2 p_1, float seconds_1) {
    vec2 m_1 = ((p_1 * 0.021) + vec2((seconds_1 * 0.004), 0.0));
    return (0.5 + ((0.5 * sin(((m_1.x * 2.3) + (sin((m_1.y * 1.7)) * 2.1)))) * sin(((m_1.y * 1.9) + (sin((m_1.x * 1.3)) * 1.7)))));
}

#if (!(defined(NEMI_NEREID_MOBILE_LITE))) && (defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && !defined(NEMI_NEREID_FOAM_LOD_DISABLED))
float foam_weight(float cells_1) {
    return (1.0 - smoothstep(0.35, 1.1, cells_1));
}
#endif

#if !(defined(NEMI_NEREID_MOBILE_LITE))
float random(vec2 p_1) {
    return fract((sin(dot(p_1, vec2(127.1, 311.7))) * 43758.547));
}
#endif

#if !(defined(NEMI_NEREID_MOBILE_LITE))
float noise(vec2 p_1) {
    vec2 i_1 = floor(p_1);
    vec2 f_1 = fract(p_1);
)"
R"(    vec2 s_1 = ((f_1 * f_1) * (vec2(3.0) - (2.0 * f_1)));
    float _e10 = random(i_1);
    float _e15 = random((i_1 + vec2(1.0, 0.0)));
    float _e22 = random((i_1 + vec2(0.0, 1.0)));
    float _e27 = random((i_1 + vec2(1.0, 1.0)));
    return mix(mix(_e10, _e15, s_1.x), mix(_e22, _e27, s_1.x), s_1.y);
}
#endif

#if !(defined(NEMI_NEREID_MOBILE_LITE))
float seen_noise(vec2 p_1, float weight_1) {
    if ((weight_1 <= 0.0)) {
        return 0.5;
    }
    float _e5 = noise(p_1);
    if ((weight_1 < 1.0)) {
        return mix(0.5, _e5, weight_1);
    }
    return _e5;
}
#endif

#if !(defined(NEMI_NEREID_MOBILE_LITE))
float seen_foam(vec2 moved_1, vec2 flow_1, float scale_1, float detail_1, vec4 weights_1) {
    vec2 q_1 = vec2(0.0);
    float foam_1 = 0.0;
    if ((weights_1.y <= 0.0)) {
        return 0.5;
    }
    vec2 way_1 = (flow_1 / vec2(max(length(flow_1), 0.001)));
    q_1 = ((moved_1 * scale_1) * 1.3);
    vec2 _e18 = q_1;
    float _e26 = seen_noise(((_e18 * 0.23) + vec2(13.7, -5.1)), weights_1.x);
    vec2 _e27 = q_1;
    q_1 = (_e27 + vec2((_e26 * 1.8), (_e26 * 0.7)));
    vec2 _e34 = q_1;
    float _e38 = noise((_e34 - (way_1 * 1.2)));
    vec2 _e39 = q_1;
    float _e43 = noise((_e39 + (way_1 * 1.2)));
    foam_1 = (0.5 * (_e38 + _e43));
    if ((weights_1.y < 1.0)) {
        float _e51 = foam_1;
        foam_1 = mix(0.5, _e51, weights_1.y);
    }
    if ((detail_1 > 0.5)) {
        float _e57 = foam_1;
        float _e61 = q_1.x;
        float _e65 = q_1.y;
        float _e70 = q_1.x;
        float _e74 = q_1.y;
        float _e83 = seen_noise((vec2(((_e61 * 1.73) - (_e65 * 0.67)), ((_e70 * 0.67) + (_e74 * 1.73))) + vec2(17.3)), weights_1.z);
        foam_1 = ((_e57 * 0.65) + (0.35 * _e83));
    }
    if ((detail_1 > 1.5)) {
        float _e89 = foam_1;
        float _e93 = q_1.x;
        float _e97 = q_1.y;
        float _e102 = q_1.x;
        float _e107 = q_1.y;
        float _e116 = seen_noise((vec2(((_e93 * 3.11) + (_e97 * 1.27)), ((-(_e102) * 1.27) + (_e107 * 3.11))) - vec2(9.2)), weights_1.w);
        foam_1 = ((_e89 * 0.8) + (0.2 * _e116));
    }
    float _e120 = foam_1;
    return _e120;
}
#endif

#if (!(defined(NEMI_NEREID_MOBILE_LITE))) && (defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && !defined(NEMI_NEREID_FOAM_LOD_DISABLED))
float foam_mean(float detail_1) {
    if ((detail_1 > 1.5)) {
        return 0.16;
    }
    if ((detail_1 > 0.5)) {
        return 0.18;
    }
    return 0.22;
}
#endif

#if !(defined(NEMI_NEREID_MOBILE_LITE))
float foam_field(vec2 moved_1, vec2 flow_1, float scale_1, float detail_1) {
    float _e6 = seen_foam(moved_1, flow_1, scale_1, detail_1, vec4(1.0));
    return _e6;
}
#endif

#if defined(NEMI_NEREID_RIPPLE_ATLAS)
ivec2 cell(int i_1) {
    return ivec2((i_1 - 256 * (i_1 / 256)), (i_1 / 256));
}
#endif

vec3 map_place(mat4x4 projection_1, vec4 shadow_1, vec3 place_1) {
    vec4 clip_1 = (projection_1 * vec4(place_1, 1.0));
    vec3 p_1 = (clip_1.xyz / vec3(clip_1.w));
    vec2 uv_1 = ((p_1.xy * 0.5) + vec2(0.5));
    return vec3(uv_1.x, ((shadow_1.x > 0.5) ? (1.0 - uv_1.y) : uv_1.y), ((p_1.z * shadow_1.y) + shadow_1.z));
}

bool is_outside(vec3 p_1) {
    return (((((p_1.x <= 0.0) || (p_1.x >= 1.0)) || (p_1.y <= 0.0)) || (p_1.y >= 1.0)) || (p_1.z >= 1.0));
}

vec3 first_row(mat4x4 m_1) {
    return vec3(m_1[0].x, m_1[1].x, m_1[2].x);
}

vec3 third_row(mat4x4 m_1) {
    return vec3(m_1[0].z, m_1[1].z, m_1[2].z);
}

vec2 plane_slope(S7_Frame frame_1, vec3 n_1) {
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

float depth_in_metre(S7_Frame frame_1) {
    vec3 _e2 = third_row(frame_1.sun_projection);
    return (length(_e2) * frame_1.shadow.y);
}

float uv_in_metre(S7_Frame frame_1) {
    vec3 _e2 = first_row(frame_1.sun_projection);
    return (0.5 * length(_e2));
}

S10_SunPlace sun_place(S7_Frame frame_1, vec3 place_1, vec3 n_1, bool flat_1) {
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
    float _e37 = off_1;
    vec3 _e43 = map_place(frame_1.sun_projection, frame_1.shadow, (place_1 + ((n_1 * _e37) * (0.35 + back_1))));
    bool _e44 = is_outside(_e43);
    S10_SunPlace simple_1 = S10_SunPlace(_e43.xy, _e43.z, _e44, vec2(0.0), 1.0);
#if defined(NEMI_MOBILE_SINGLE_COMPARE)
    {
        return simple_1;
    }
#endif
    if (((frame_1.quality.x < 2.0) || (frame_1.quality.y < 0.5))) {
        return simple_1;
    }
    vec2 dx_1 = dFdx(_e43.xy);
    vec2 dy_1 = dFdy(_e43.xy);
    float zx_1 = dFdx(_e43.z);
    float zy_1 = dFdy(_e43.z);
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
        vec2 _e103 = plane_slope(frame_1, n_1);
        slope_var_1 = _e103;
    }
    float _e104 = depth_in_metre(frame_1);
    float _e107 = uv_in_metre(frame_1);
    float steepest_1 = ((2.0 * _e104) / max(_e107, 1e-6));
    vec2 _e111 = slope_var_1;
    float steep_1 = length(_e111);
    if ((steep_1 > steepest_1)) {
        vec2 _e114 = slope_var_1;
        slope_var_1 = (_e114 * (steepest_1 / steep_1));
    }
    vec2 _e119 = slope_var_1;
    return S10_SunPlace(_e43.xy, _e43.z, _e44, _e119, max(length(dx_1), length(dy_1)));
}

#if defined(NEMI_HW_SHADOW)
float sun_depth(highp sampler2DShadow sun_map_1, vec2 uv_1) {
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
vec2 before_surface(highp sampler2DShadow sun_map_1, vec2 uv_1, float depth_1, vec2 slope_var_1) {
    {
        return vec2(0.0);
    }
}

float plane_compare(highp sampler2DShadow sun_map_1, vec2 uv_1, float depth_1, vec2 slope_var_1) {
    {
        float _e5 = sun_compare(sun_map_1, uv_1, depth_1);
        return _e5;
    }
}

float sun_light(S7_Frame frame_1, highp sampler2DShadow sun_map_1, S10_SunPlace at_1, vec2 pixel_1, float soft_1, bool flat_1) {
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
)"
R"(                    if (flat_1) {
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

#endif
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

float plane_compare(highp sampler2D sun_map_1, vec2 uv_1, float depth_1, vec2 slope_var_1) {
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

float sun_light(S7_Frame frame_1, highp sampler2D sun_map_1, S10_SunPlace at_1, vec2 pixel_1, float soft_1, bool flat_1) {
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
)"
R"(    float part_1 = fract(frame_1.quality.x);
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

#endif
#if defined(NEMI_VULKAN) || defined(__METAL_VERSION__)
float far_depth(highp sampler2D far_sun_map_1, ivec2 all_1, vec2 uv_1) {
    vec4 _e16 = texelFetch(far_sun_map_1, min(max(ivec2(ivec2(floor((uv_1 * vec2(vec2(all_1)))))), ivec2(0)), (all_1 - ivec2(1))), 0);
    return _e16.x;
}
#endif

#if defined(NEMI_VULKAN) || defined(__METAL_VERSION__)
float far_compare(highp sampler2D far_sun_map_1, ivec2 all_1, vec2 uv_1, float depth_1) {
    vec2 p_1 = ((uv_1 * vec2(vec2(all_1))) - vec2(0.5));
    vec2 f_1 = fract(p_1);
    vec2 base_1 = ((floor(p_1) + vec2(0.5)) / vec2(vec2(all_1)));
    vec2 t_1 = (vec2(1.0) / vec2(vec2(all_1)));
    float _e23 = far_depth(far_sun_map_1, all_1, base_1);
    float _e29 = far_depth(far_sun_map_1, all_1, (base_1 + vec2(t_1.x, 0.0)));
    float _e37 = far_depth(far_sun_map_1, all_1, (base_1 + vec2(0.0, t_1.y)));
    float _e40 = far_depth(far_sun_map_1, all_1, (base_1 + t_1));
    return mix(mix(step(depth_1, _e23), step(depth_1, _e29), f_1.x), mix(step(depth_1, _e37), step(depth_1, _e40), f_1.x), f_1.y);
}
#endif

#if defined(NEMI_VULKAN) || defined(__METAL_VERSION__)
float from_middle(vec2 uv_1) {
    return (max(abs((uv_1.x - 0.5)), abs((uv_1.y - 0.5))) * 2.0);
}
#endif

#if defined(NEMI_VULKAN) || defined(__METAL_VERSION__)
float far_sun_light(S7_Frame frame_1, highp sampler2D far_sun_map_1, vec3 place_1, vec3 n_1) {
    float lit_1 = 0.0;
    int i_1 = 0;
    if ((frame_1.far_sun.x < 0.5)) {
        return 1.0;
    }
    float back_1 = (1.0 - clamp(dot(n_1, normalize(frame_1.sun.xyz)), 0.0, 1.0));
    vec3 _e27 = map_place(frame_1.far_sun_projection, frame_1.shadow, (place_1 + ((n_1 * frame_1.far_sun.w) * (0.35 + back_1))));
    float depth_1 = (_e27.z - frame_1.far_sun.y);
    bool _e34 = is_outside(vec3(_e27.xy, depth_1));
    if (_e34) {
        return 1.0;
    }
    ivec2 all_1 = ivec2(uvec2(textureSize(far_sun_map_1, 0).xy));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e56 = i_1;
            i_1 = (_e56 + 1);
        }
        loop_init_1 = false;
        int _e43 = i_1;
        if ((_e43 < 8)) {
        } else {
            break;
        }
        {
            float _e45 = lit_1;
            int _e47 = i_1;
            vec2 _e48 = disk(_e47);
            float _e53 = far_compare(far_sun_map_1, all_1, (_e27.xy + (_e48 * frame_1.far_sun.z)), depth_1);
            lit_1 = (_e45 + _e53);
        }
    }
    float _e58 = lit_1;
    float _e62 = from_middle(_e27.xy);
    return mix((_e58 * 0.125), 1.0, smoothstep(0.85, 1.0, _e62));
}
#endif

#if defined(NEMI_HW_SHADOW)
#if defined(NEMI_VULKAN) || defined(__METAL_VERSION__)
float whole_sun_light(S7_Frame frame_1, highp sampler2DShadow sun_map_1, highp sampler2D far_sun_map_1, S10_SunPlace at_1, vec3 place_1, vec3 n_1, vec2 pixel_1, float soft_1, bool flat_1) {
    float _e10 = sun_light(frame_1, sun_map_1, at_1, pixel_1, soft_1, flat_1);
    if ((frame_1.far_sun.x < 0.5)) {
        return _e10;
    }
    if (((frame_1.quality.y >= 0.5) && at_1.outside)) {
        float _e21 = far_sun_light(frame_1, far_sun_map_1, place_1, n_1);
        return _e21;
    }
    if ((frame_1.quality.y < 0.5)) {
        return _e10;
    }
    float _e27 = from_middle(at_1.uv);
    float w_1 = smoothstep(0.9, 1.0, _e27);
    if ((w_1 > 0.0)) {
        float _e33 = far_sun_light(frame_1, far_sun_map_1, place_1, n_1);
        return mix(_e10, _e33, w_1);
    }
    return _e10;
}
#endif

#endif
#if !defined(NEMI_HW_SHADOW)
#if defined(NEMI_VULKAN) || defined(__METAL_VERSION__)
float whole_sun_light(S7_Frame frame_1, highp sampler2D sun_map_1, highp sampler2D far_sun_map_1, S10_SunPlace at_1, vec3 place_1, vec3 n_1, vec2 pixel_1, float soft_1, bool flat_1) {
    float _e10 = sun_light(frame_1, sun_map_1, at_1, pixel_1, soft_1, flat_1);
    if ((frame_1.far_sun.x < 0.5)) {
        return _e10;
    }
    if (((frame_1.quality.y >= 0.5) && at_1.outside)) {
        float _e21 = far_sun_light(frame_1, far_sun_map_1, place_1, n_1);
        return _e21;
    }
    if ((frame_1.quality.y < 0.5)) {
        return _e10;
    }
    float _e27 = from_middle(at_1.uv);
    float w_1 = smoothstep(0.9, 1.0, _e27);
    if ((w_1 > 0.0)) {
        float _e33 = far_sun_light(frame_1, far_sun_map_1, place_1, n_1);
        return mix(_e10, _e33, w_1);
    }
    return _e10;
}
#endif

#endif
#if defined(NEMI_SUN_PAGES)
bool is_finite(float x_1) {
    return (abs(x_1) <= 3.4e38);
}
#endif

#if defined(NEMI_SUN_PAGES)
bool are_finite(vec4 v_1) {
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
#endif

#if defined(NEMI_SUN_PAGES)
vec3 as_light(S9_Pages pages_1, vec3 place_1) {
    return vec3(dot(pages_1.right.xyz, place_1), dot(pages_1.up.xyz, place_1), dot(pages_1.sun.xyz, place_1));
}
#endif

#if defined(NEMI_SUN_PAGES)
float largest_texel(float distance_1) {
    if ((distance_1 <= 50.0)) {
        return 0.02;
    }
    if ((distance_1 <= 400.0)) {
        return (0.02 + ((distance_1 - 50.0) * 0.000114285715));
    }
    return (0.06 * (distance_1 / 400.0));
}
#endif

#if defined(NEMI_SUN_PAGES)
vec4 level_of(S9_Pages pages_1, int i_1) {
    if ((i_1 < 4)) {
        return pages_1.near_levels[i_1];
    }
    return pages_1.far_levels[(i_1 - 4)];
}
#endif

#if defined(NEMI_SUN_PAGES)
bool is_inside(vec2 p_1, float edge_1) {
    return ((((p_1.x >= edge_1) && (p_1.y >= edge_1)) && (p_1.x < (128.0 - edge_1))) && (p_1.y < (128.0 - edge_1)));
}
#endif

#if defined(NEMI_SUN_PAGES)
int choose_level(S9_Pages pages_1, vec2 q_1, float distance_1, float footprint_1) {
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
#endif

#if defined(NEMI_SUN_PAGES)
vec2 surface_slope(S9_Pages pages_1, vec3 n_1) {
    float range_1 = (pages_1.range.y - pages_1.range.x);
    float facing_1 = dot(n_1, pages_1.sun.xyz);
    if (((abs(facing_1) < 1e-7) || (range_1 <= 0.0))) {
        return vec2(0.0);
    }
    vec2 slope_var_1 = ((vec2(dot(n_1, pages_1.right.xyz), dot(n_1, pages_1.up.xyz)) / vec2(facing_1)) / vec2(range_1));
    float steep_1 = length(slope_var_1);
    bool _e30 = is_finite(steep_1);
    if (!(_e30)) {
        return vec2(0.0);
    }
    return (slope_var_1 * min(1.0, ((2.0 / range_1) / max(steep_1, 1e-12))));
}
#endif

#if defined(NEMI_SUN_PAGES)
int page_place(S9_Pages pages_1, ivec2 page_1, int level_1, highp sampler2DArray table_1) {
    vec4 _e4 = level_of(pages_1, level_1);
    bool _e10 = is_inside((vec2(vec2(page_1)) - _e4.xy), 0.0);
    if (!(_e10)) {
        return -1;
    }
    vec4 _e25 = texelFetch(table_1, ivec3(ivec2((page_1.x & 127), (page_1.y & 127)), (level_1 + int(pages_1.sun.w))), 0);
    ivec4 entry_1 = ivec4(ivec4(floor(((_e25 * 255.0) + vec4(0.5)))));
    int place_1 = (entry_1.x + (256 * entry_1.y));
    if ((((entry_1.w < 128) || (entry_1.z != 0)) || (place_1 >= int(pages_1.u_layout.z)))) {
        return -1;
    }
    return place_1;
}
#endif

#if defined(NEMI_SUN_PAGES)
float stored(S9_Pages pages_1, ivec2 texel_1, int place_1, highp sampler2D picture_1) {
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
#endif

#if defined(NEMI_SUN_PAGES)
)"
R"(float filtered(S9_Pages pages_1, vec2 q_1, float depth_1, vec2 slope_var_1, int level_1, highp sampler2D picture_1, highp sampler2DArray table_1, bool split_1, highp sampler2D moving_1, highp sampler2DArray moving_table_1) {
    int places_1[4] = int[4](-2, -2, -2, -2);
    int moving_places_1[4] = int[4](-2, -2, -2, -2);
    float sum_1 = 0.0;
    float all_1 = 0.0;
    int i_1 = 0;
    float z_1 = 0.0;
    if ((((pages_1.source.w == 1.0) != (split_1)) || (pages_1.source.w != floor(pages_1.source.w)))) {
        return -1.0;
    }
    vec4 _e25 = level_of(pages_1, level_1);
    bool _e33 = is_inside((floor((q_1 / vec2(_e25.z))) - _e25.xy), 1.0);
    if ((!(_e33) || !(((depth_1 >= 0.0) && (depth_1 <= 1.0))))) {
        return -1.0;
    }
    vec2 middle_1 = ((q_1 / vec2(_e25.w)) - vec2(0.5));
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
            int _e193 = i_1;
            i_1 = (_e193 + 1);
        }
        loop_init_1 = false;
        int _e96 = i_1;
        if ((_e96 < 16)) {
        } else {
            break;
        }
        {
            int _e98 = i_1;
            int _e101 = i_1;
            ivec2 by_1 = ivec2((_e98 - 4 * (_e98 / 4)), (_e101 / 4));
            vec2 off_1 = (vec2(vec2(((base_1 + by_1) - ivec2(1)))) - middle_1);
            vec2 w_1 = max(vec2(0.0), (vec2(2.0) - abs(off_1)));
            float a_1 = (w_1.x * w_1.y);
            if ((a_1 <= 0.0001)) {
                continue;
            }
            ivec2 at_1 = (start_1 + by_1);
            ivec2 next_1 = (at_1 / ivec2(128));
            int key_1 = (next_1.x + (2 * next_1.y));
            int _e134 = places_1[key_1];
            if ((_e134 == -2)) {
                int _e139 = page_place(pages_1, (page_1 + next_1), level_1, table_1);
                places_1[key_1] = _e139;
                int _e141 = places_1[key_1];
                if ((_e141 < 0)) {
                    return -1.0;
                }
            }
            int _e149 = places_1[key_1];
            float _e150 = stored(pages_1, (at_1 - (next_1 * 128)), _e149, picture_1);
            z_1 = _e150;
            float _e152 = z_1;
            if ((_e152 < 0.0)) {
                return -1.0;
            }
            if ((split_1)) {
                int _e159 = moving_places_1[key_1];
                if ((_e159 == -2)) {
                    int _e164 = page_place(pages_1, (page_1 + next_1), level_1, moving_table_1);
                    moving_places_1[key_1] = _e164;
                    int _e166 = moving_places_1[key_1];
                    if ((_e166 < 0)) {
                        return -1.0;
                    }
                }
                int _e174 = moving_places_1[key_1];
                float _e175 = stored(pages_1, (at_1 - (next_1 * 128)), _e174, moving_1);
                if ((_e175 < 0.0)) {
                    return -1.0;
                }
                float _e179 = z_1;
                z_1 = min(_e179, _e175);
            }
            float _e181 = sum_1;
            float _e186 = z_1;
            sum_1 = (_e181 + (step((depth_1 + dot(slope_var_1, (off_1 * _e25.w))), _e186) * a_1));
            float _e190 = all_1;
            all_1 = (_e190 + a_1);
        }
    }
    float _e195 = sum_1;
    float _e196 = all_1;
    float _e200 = all_1;
    return ((_e200 > 0.0) ? (_e195 / max(_e196, 0.0001)) : -1.0);
}
#endif

#if defined(NEMI_SUN_PAGES)
float visible(S9_Pages pages_1, vec3 place_1, vec3 n_1, float distance_1, float footprint_1, int tries_1, highp sampler2D picture_1, highp sampler2DArray table_1, bool split_1, highp sampler2D moving_1, highp sampler2DArray moving_table_1) {
    bool local_1 = false;
    bool local_2 = false;
    int i_1 = 0;
    float long_1 = length(n_1);
    float range_1 = (pages_1.range.y - pages_1.range.x);
    if (!((pages_1.range.w < 0.5))) {
        bool _e25 = are_finite(vec4(place_1, footprint_1));
        local_1 = !(_e25);
    } else {
        local_1 = true;
    }
    bool _e28 = local_1;
    if (!(_e28)) {
        bool _e32 = is_finite(long_1);
        local_2 = !(_e32);
    } else {
        local_2 = true;
    }
    bool _e35 = local_2;
    if ((_e35 || !(((long_1 > 1e-7) && (range_1 > 0.0))))) {
        return -1.0;
    }
    vec3 normal_1 = (n_1 / vec3(long_1));
    vec3 _e46 = as_light(pages_1, place_1);
    if (((_e46.z < pages_1.range.x) || (_e46.z > pages_1.range.y))) {
        return -1.0;
    }
    int _e58 = choose_level(pages_1, _e46.xy, distance_1, footprint_1);
    if ((_e58 < 0)) {
        return -1.0;
    }
    vec2 _e62 = surface_slope(pages_1, normal_1);
    float back_1 = (1.0 - clamp(dot(normal_1, pages_1.sun.xyz), 0.0, 1.0));
    int i_end_1 = min((_e58 + tries_1), 8);
    i_1 = _e58;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e104 = i_1;
            i_1 = (_e104 + 1);
        }
        loop_init_1 = false;
        int _e75 = i_1;
        if ((_e75 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e77 = i_1;
            vec4 _e78 = level_of(pages_1, _e77);
            float texel_1 = _e78.w;
            vec3 _e88 = as_light(pages_1, (place_1 + (normal_1 * ((texel_1 * pages_1.range.z) * (0.35 + back_1)))));
            int _e99 = i_1;
            float _e100 = filtered(pages_1, _e88.xy, (((pages_1.range.y - _e88.z) / range_1) - ((0.25 * texel_1) / range_1)), _e62, _e99, picture_1, table_1, split_1, moving_1, moving_table_1);
            if ((_e100 >= 0.0)) {
                return _e100;
            }
        }
    }
    return -1.0;
}
#endif

#if defined(NEMI_SUN_PAGES)
vec4 from_screen(S9_Pages pages_1, mat4x4 from_clip_1, vec2 uv_1, float depth_1) {
    return (from_clip_1 * vec4(((uv_1 * 2.0) - vec2(1.0)), ((pages_1.source.z > 0.5) ? depth_1 : ((2.0 * depth_1) - 1.0)), 1.0));
}
#endif

#if defined(NEMI_SUN_PAGES)
float pixel_size(S9_Pages pages_1, S7_Frame frame_1, vec3 place_1) {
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
#endif

#if defined(NEMI_SUN_PAGES)
float page_light(S9_Pages pages_1, S7_Frame frame_1, vec3 place_1, vec3 n_1, float other_1, highp sampler2D picture_1, highp sampler2DArray table_1, bool split_1, highp sampler2D moving_1, highp sampler2DArray moving_table_1) {
    if (((frame_1.quality.y < 0.5) || (pages_1.range.w < 0.5))) {
        return other_1;
    }
    float _e23 = pixel_size(pages_1, frame_1, place_1);
    float _e25 = visible(pages_1, place_1, n_1, length((place_1 - frame_1.eye.xyz)), _e23, 3, picture_1, table_1, split_1, moving_1, moving_table_1);
    return ((_e25 >= 0.0) ? _e25 : other_1);
}
#endif

#if !(defined(NEMI_MOBILE_SINGLE_COMPARE))
float height(S7_Frame frame_1, highp sampler2D heights_1, vec2 place_1) {
    vec2 uv_1 = ((place_1 - frame_1.field.xy) * frame_1.field.zw);
    if (((((uv_1.x < 0.0) || (uv_1.y < 0.0)) || (uv_1.x > 1.0)) || (uv_1.y > 1.0))) {
        return (frame_1.field_height.x - 10000.0);
    }
    vec4 t_1 = textureLod(heights_1, vec2(uv_1), 0.0);
    return (frame_1.field_height.x + ((frame_1.field_height.y * ((t_1.x * 65280.0) + (t_1.y * 255.0))) / 65535.0));
}
#endif

#if !(defined(NEMI_MOBILE_SINGLE_COMPARE))
float hill_shadow(S7_Frame frame_1, highp sampler2D heights_1, vec3 place_1) {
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
#endif

#if defined(NEMI_PAGE_LAMPS)
bool local_pages_is_finite(vec3 v_1) {
    return (max(max(abs(v_1.x), abs(v_1.y)), abs(v_1.z)) <= 3.4e38);
}
#endif

#if defined(NEMI_PAGE_LAMPS)
int side_of(vec3 d_1) {
    vec3 a_1 = abs(d_1);
    bool _e2 = local_pages_is_finite(d_1);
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
#endif

#if defined(NEMI_PAGE_LAMPS)
float local_pages_stored(vec4 u_layout_1, int layer_1, ivec2 texel_1, highp sampler2D atlas_1, highp sampler2DArray table_1) {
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
)"
R"(    if (((((((columns_1 < 1) || (all_1 < 1)) || (entry_1.w < 128)) || (entry_1.z != 0)) || (place_1 >= int(u_layout_1.z))) || (place_1 >= (columns_1 * all_1)))) {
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
#endif

#if defined(NEMI_PAGE_LAMPS)
float shine_of(vec3 n_1, vec3 way_1, vec3 eye_1, float power_1) {
    vec3 h_1 = (way_1 + eye_1);
    float square_1 = dot(h_1, h_1);
    if ((square_1 <= 1e-8)) {
        return 0.0;
    }
    return pow(max(dot(n_1, (h_1 / vec3(sqrt(square_1)))), 0.0), power_1);
}
#endif

#if !defined(NEMI_NO_LIGHT_GRID)
#if (!(defined(NEMI_PAGE_LAMPS))) && (!defined(NEMI_NO_LIGHT_GRID))
vec4 number(highp sampler2D light_map_1, int width_1, int i_1) {
    vec4 _e7 = texelFetch(light_map_1, ivec2((i_1 - width_1 * (i_1 / width_1)), (i_1 / width_1)), 0);
    return _e7;
}
#endif

#if (!(defined(NEMI_PAGE_LAMPS))) && (!defined(NEMI_NO_LIGHT_GRID))
vec3 axis(int i_1) {
    return vec3(((i_1 == 0) ? 1.0 : 0.0), ((i_1 == 1) ? 1.0 : 0.0), ((i_1 == 2) ? 1.0 : 0.0));
}
#endif

#if (!(defined(NEMI_PAGE_LAMPS))) && (!defined(NEMI_NO_LIGHT_GRID))
bool inside_grid(vec3 cell_var_1, vec3 cells_1) {
    return ((((((cell_var_1.x >= 0.0) && (cell_var_1.y >= 0.0)) && (cell_var_1.z >= 0.0)) && (cell_var_1.x < cells_1.x)) && (cell_var_1.y < cells_1.y)) && (cell_var_1.z < cells_1.z));
}
#endif

#if (!(defined(NEMI_PAGE_LAMPS))) && (!defined(NEMI_NO_LIGHT_GRID))
int cell_number(vec3 cell_var_1, vec3 cells_1) {
    return int((cell_var_1.x + (cells_1.x * (cell_var_1.y + (cells_1.y * cell_var_1.z)))));
}
#endif

#if (!(defined(NEMI_PAGE_LAMPS))) && (!defined(NEMI_NO_LIGHT_GRID))
bool flag(float flags_1, int bit_1) {
    int _e3 = (int(flags_1) / bit_1);
    return ((_e3 - 2 * (_e3 / 2)) == 1);
}
#endif

#if (!(defined(NEMI_PAGE_LAMPS))) && (!defined(NEMI_NO_LIGHT_GRID))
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

#if (!(defined(NEMI_PAGE_LAMPS))) && (!defined(NEMI_NO_LIGHT_GRID))
float probe_sees(vec4 plane_1, vec3 q_1, float distance_1) {
    float square_1 = dot(plane_1.yzw, plane_1.yzw);
    float ratio_1 = dot(plane_1.yzw, q_1);
    if (((ratio_1 > 0.0) && ((ratio_1 * ratio_1) > (((0.0001 * square_1) * distance_1) * distance_1)))) {
        return ((ratio_1 <= (1.0 + (0.03 * sqrt(square_1)))) ? 1.0 : 0.0);
    }
    return (((distance_1 - 0.03) <= plane_1.x) ? 1.0 : 0.0);
}
#endif

#if (!(defined(NEMI_PAGE_LAMPS))) && (!defined(NEMI_NO_LIGHT_GRID))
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

#if (!(defined(NEMI_PAGE_LAMPS))) && (!defined(NEMI_NO_LIGHT_GRID))
vec3 three_dots(highp sampler2D light_map_1, int width_1, int i_1, vec4 n_1) {
    vec4 _e4 = number(light_map_1, width_1, i_1);
    vec4 _e8 = number(light_map_1, width_1, (i_1 + 1));
    vec4 _e12 = number(light_map_1, width_1, (i_1 + 2));
    return vec3(dot(_e4, n_1), dot(_e8, n_1), dot(_e12, n_1));
}
#endif

#if (!(defined(NEMI_PAGE_LAMPS))) && (!defined(NEMI_NO_LIGHT_GRID))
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

#if (!(defined(NEMI_PAGE_LAMPS))) && (!defined(NEMI_NO_LIGHT_GRID))
ivec3 cube_texel(int resolution_1, int side_1, ivec2 texel_1) {
    if (((((texel_1.x >= 0) && (texel_1.y >= 0)) && (texel_1.x < resolution_1)) && (texel_1.y < resolution_1))) {
        return ivec3(side_1, texel_1);
    }
    vec3 _e30 = cube_way(side_1, ((((vec2(vec2(texel_1)) + vec2(0.5)) * 2.0) / vec2(float(resolution_1))) - vec2(1.0)));
    vec3 _e31 = cube_side(_e30);
    return ivec3(int(_e31.x), min(max(ivec2(ivec2(floor((((_e31.yz * 0.5) + vec2(0.5)) * float(resolution_1))))), ivec2(0)), ivec2((resolution_1 - 1))));
}
#endif

#if (!(defined(NEMI_PAGE_LAMPS))) && (!defined(NEMI_NO_LIGHT_GRID))
int cube_place(S3_Shadow s_1, ivec3 at_1) {
    return ((((s_1.offset + 1) + ((at_1.x * s_1.resolution) * s_1.resolution)) + (at_1.z * s_1.resolution)) + at_1.y);
}
#endif

#if (!(defined(NEMI_PAGE_LAMPS))) && (!defined(NEMI_NO_LIGHT_GRID))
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

#if (!(defined(NEMI_PAGE_LAMPS))) && (!defined(NEMI_NO_LIGHT_GRID))
float cube_smooth(highp sampler2D light_map_1, int width_1, S3_Shadow s_1, ivec2 by_1, vec2 f_1) {
    float _e5 = cube_lit(light_map_1, width_1, s_1, by_1);
    float _e10 = cube_lit(light_map_1, width_1, s_1, (by_1 + ivec2(1, 0)));
    float _e17 = cube_lit(light_map_1, width_1, s_1, (by_1 + ivec2(0, 1)));
    float _e22 = cube_lit(light_map_1, width_1, s_1, (by_1 + ivec2(1, 1)));
    return mix(mix(_e5, _e10, f_1.x), mix(_e17, _e22, f_1.x), f_1.y);
}
#endif

#if (!(defined(NEMI_PAGE_LAMPS))) && (!defined(NEMI_NO_LIGHT_GRID))
float spline(float x_1) {
    float a_1 = abs(x_1);
    if ((a_1 < 1.0)) {
        return ((0.6666667 - (a_1 * a_1)) + (((0.5 * a_1) * a_1) * a_1));
    }
    return ((a_1 < 2.0) ? ((((2.0 - a_1) * (2.0 - a_1)) * (2.0 - a_1)) / 6.0) : 0.0);
}
#endif

#if (!(defined(NEMI_PAGE_LAMPS))) && (!defined(NEMI_NO_LIGHT_GRID))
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
)"
R"(                break;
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

#endif
#if NEMI_HDR
vec3 tone(vec3 c_1, bool map_1) {
    {
        return max(c_1, vec3(0.0));
    }
}

#endif
#if !NEMI_HDR
vec3 tone(vec3 c_1, bool map_1) {
    if (map_1) {
        return clamp(((c_1 * ((2.51 * c_1) + vec3(0.03))) / ((c_1 * ((2.43 * c_1) + vec3(0.59))) + vec3(0.14))), vec3(0.0), vec3(1.0));
    }
    return clamp(c_1, vec3(0.0), vec3(1.0));
}

#endif
#if !(defined(NEMI_MOBILE_SINGLE_COMPARE))
float along(float long_1, float t_1, float k_1, float k_2) {
    return (((long_1 * t_1) * k_2) / max(mix(k_1, k_2, t_1), 1e-8));
}
#endif

vec2 picture_uv(S7_Frame frame_1, vec2 uv_1) {
    return vec2(uv_1.x, ((frame_1.shadow.x > 0.5) ? (1.0 - uv_1.y) : uv_1.y));
}

vec3 place_at(S7_Frame frame_1, vec2 uv_1, float depth_1) {
    vec4 w_1 = (frame_1.from_clip * vec4(((uv_1 * 2.0) - vec2(1.0)), ((depth_1 - frame_1.shadow.z) / frame_1.shadow.y), 1.0));
    return (w_1.xyz / vec3(w_1.w));
}

#if !(defined(NEMI_MOBILE_SINGLE_COMPARE))
S8_Place place_seen(S7_Frame frame_1, highp sampler2D depths_1, vec2 uv_1) {
    vec2 _e4 = picture_uv(frame_1, uv_1);
    vec4 _e6 = textureLod(depths_1, vec2(_e4), 0.0);
    float depth_1 = _e6.x;
    vec3 _e8 = place_at(frame_1, uv_1, depth_1);
    return S8_Place(_e8, (depth_1 >= 0.9999));
}
#endif

#if !(defined(NEMI_MOBILE_SINGLE_COMPARE))
float brightness(vec3 c_1) {
    return dot(c_1, vec3(0.2126, 0.7152, 0.0722));
}
#endif

#if !(defined(NEMI_MOBILE_SINGLE_COMPARE))
vec3 limited(vec3 c_1, float most_1) {
    float _e2 = brightness(c_1);
    if ((_e2 > most_1)) {
        return (c_1 * (most_1 / _e2));
    }
    return c_1;
}
#endif

#if !(defined(NEMI_MOBILE_SINGLE_COMPARE))
vec3 colour_seen(S7_Frame frame_1, highp sampler2D colours_1, vec2 uv_1) {
    vec2 _e9 = picture_uv(frame_1, clamp(uv_1, vec2(0.0), vec2(1.0)));
    vec4 _e11 = textureLod(colours_1, vec2(_e9), 0.0);
    vec3 _e17 = limited(max(_e11.xyz, vec3(0.0)), 32.0);
    return _e17;
}
#endif

#if !(defined(NEMI_MOBILE_SINGLE_COMPARE))
vec3 soft_colour(S7_Frame frame_1, highp sampler2D colours_1, vec2 uv_1, vec2 pixel_1) {
    vec3 _e6 = colour_seen(frame_1, colours_1, (uv_1 + pixel_1));
    vec3 _e8 = colour_seen(frame_1, colours_1, (uv_1 - pixel_1));
    vec3 _e15 = colour_seen(frame_1, colours_1, (uv_1 + vec2(pixel_1.x, -(pixel_1.y))));
    vec3 _e22 = colour_seen(frame_1, colours_1, (uv_1 + vec2(-(pixel_1.x), pixel_1.y)));
    return (0.25 * (((_e6 + _e8) + _e15) + _e22));
}
#endif

#if !(defined(NEMI_MOBILE_SINGLE_COMPARE))
S8_Hit reflected(S7_Frame frame_1, highp sampler2D colours_1, highp sampler2D depths_1, vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, bool water_1) {
    float long_1 = 0.0;
    float end_1 = 1.0;
    float last_t_1 = 0.0;
    float last_z_1 = 0.0;
    bool front_1 = true;
    int i_1 = 0;
    float low_1 = 0.0;
    float high_1 = 0.0;
    int k_1 = 0;
    float sure_1 = 0.0;
    vec3 c_1 = vec3(0.0);
    vec3 sum_1 = vec3(0.0);
    int k_2 = 0;
    S8_Hit none_1 = S8_Hit(vec3(0.0), 0.0);
    if ((frame_1.view.w < 0.5)) {
        return none_1;
    }
    vec3 ray_1 = reflect(-(eye_1), n_1);
    if ((water_1 && (ray_1.y <= 0.01))) {
        return none_1;
    }
    vec3 ahead_1 = frame_1.view.xyz;
    long_1 = frame_1.screen_rays.x;
    float rise_1 = dot(ray_1, ahead_1);
    float z_1 = dot((place_1 - frame_1.eye.xyz), ahead_1);
    if ((rise_1 < -0.0001)) {
        float _e36 = long_1;
        long_1 = min(_e36, ((max((z_1 - 0.05), 0.0) / -(rise_1)) * 0.98));
    }
    float _e46 = long_1;
    if ((_e46 < 0.001)) {
        return none_1;
    }
    vec4 c_2 = (frame_1.view_projection * vec4(place_1, 1.0));
    float _e54 = long_1;
    vec4 c_3 = (frame_1.view_projection * vec4((place_1 + (ray_1 * _e54)), 1.0));
    if (((c_2.w <= 1e-6) || (c_3.w <= 1e-6))) {
        return none_1;
    }
    float k_3 = (1.0 / c_2.w);
    float k_4 = (1.0 / c_3.w);
    vec2 s_1 = (((c_2.xy * k_3) * 0.5) + vec2(0.5));
    vec2 way_1 = ((((c_3.xy * k_4) * 0.5) + vec2(0.5)) - s_1);
    if ((way_1.x > 1e-6)) {
        float _e93 = end_1;
        end_1 = min(_e93, ((1.0 - s_1.x) / way_1.x));
    } else {
        if ((way_1.x < -1e-6)) {
            float _e103 = end_1;
            end_1 = min(_e103, (-(s_1.x) / way_1.x));
        }
    }
    if ((way_1.y > 1e-6)) {
        float _e112 = end_1;
        end_1 = min(_e112, ((1.0 - s_1.y) / way_1.y));
    } else {
        if ((way_1.y < -1e-6)) {
            float _e122 = end_1;
            end_1 = min(_e122, (-(s_1.y) / way_1.y));
        }
    }
    vec2 all_1 = vec2(vec2(ivec2(uvec2(textureSize(depths_1, 0).xy))));
    float _e134 = end_1;
    float pixels_1 = (length((way_1 * all_1)) * max(_e134, 0.0));
    if ((pixels_1 < 2.0)) {
        return none_1;
    }
    float steps_1 = clamp(ceil((pixels_1 * 0.5)), 4.0, clamp(floor(frame_1.screen_rays.z), 4.0, 64.0));
    float _e151 = end_1;
    float step_long_1 = (_e151 / steps_1);
    float turn_1 = (fract(frame_1.screen_rays.z) * 64.0);
    float offset_1 = fract((52.982918 * fract(dot((floor((s_1 * all_1)) + vec2((turn_1 * 5.588238))), vec2(0.06711056, 0.00583715)))));
    last_z_1 = z_1;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e432 = i_1;
            i_1 = (_e432 + 1);
        }
        loop_init_1 = false;
        int _e180 = i_1;
        if ((_e180 < 64)) {
        } else {
            break;
        }
        {
            int _e182 = i_1;
            if ((float(_e182) >= steps_1)) {
                break;
            }
            int _e185 = i_1;
            float t_1 = (((float(_e185) + 1.0) - offset_1) * step_long_1);
            float _e191 = long_1;
            float _e192 = along(_e191, t_1, k_3, k_4);
            float z_2 = dot(((place_1 + (ray_1 * _e192)) - frame_1.eye.xyz), ahead_1);
            S8_Place _e201 = place_seen(frame_1, depths_1, (s_1 + (way_1 * t_1)));
            float behind_1 = (z_2 - dot((_e201.at - frame_1.eye.xyz), ahead_1));
            if (((_e201.sky || (water_1 && (_e201.at.y <= (place_1.y + 0.02)))) || (behind_1 <= 0.0))) {
                front_1 = true;
                last_t_1 = t_1;
                last_z_1 = z_2;
                continue;
            }
            bool _e221 = front_1;
            if (_e221) {
                float _e222 = last_t_1;
                low_1 = _e222;
                high_1 = t_1;
                k_1 = 0;
                bool loop_init_2 = true;
                while(true) {
                    if (!loop_init_2) {
                        int _e251 = k_1;
                        k_1 = (_e251 + 1);
                    }
                    loop_init_2 = false;
                    int _e228 = k_1;
                    if ((_e228 < 6)) {
                    } else {
                        break;
                    }
                    {
                        float _e230 = low_1;
                        float _e231 = high_1;
                        float middle_1 = (0.5 * (_e230 + _e231));
                        float _e235 = long_1;
                        float _e236 = along(_e235, middle_1, k_3, k_4);
                        vec3 q_1 = (place_1 + (ray_1 * _e236));
                        S8_Place _e241 = place_seen(frame_1, depths_1, (s_1 + (way_1 * middle_1)));
                        if ((!(_e241.sky) && (dot((q_1 - _e241.at), ahead_1) > 0.0))) {
                            high_1 = middle_1;
                        } else {
                            low_1 = middle_1;
                        }
                    }
                }
                float _e253 = long_1;
                float _e254 = high_1;
                float _e255 = along(_e253, _e254, k_3, k_4);
                vec3 hit_1 = (place_1 + (ray_1 * _e255));
                float _e258 = high_1;
)"
R"(                vec2 uv_1 = (s_1 + (way_1 * _e258));
                S8_Place _e261 = place_seen(frame_1, depths_1, uv_1);
                float gap_1 = dot((hit_1 - _e261.at), ahead_1);
                float _e267 = last_z_1;
                float thick_1 = (frame_1.screen_rays.y + (abs((z_2 - _e267)) * 0.03125));
                float over_1 = dot((_e261.at - place_1), n_1);
                float least_1 = (0.002 + (0.001 * z_1));
                if (((!(_e261.sky) && (gap_1 < thick_1)) && (over_1 > least_1))) {
                    vec2 e_1 = min(uv_1, (vec2(1.0) - uv_1));
                    sure_1 = (smoothstep(0.0, 0.08, min(e_1.x, e_1.y)) * (1.0 - smoothstep(0.7, 1.0, (_e255 / frame_1.screen_rays.x))));
                    float _e306 = sure_1;
                    sure_1 = (_e306 * ((1.0 - smoothstep((thick_1 - (0.85 * frame_1.screen_rays.y)), thick_1, gap_1)) * smoothstep(least_1, ((4.0 * least_1) + 0.03), over_1)));
                    vec3 _e325 = soft_colour(frame_1, colours_1, uv_1, (vec2(0.75) / all_1));
                    c_1 = _e325;
                    float cone_1 = (((rough_1 * rough_1) * _e255) * 0.5);
                    if ((cone_1 > 0.001)) {
                        vec3 side_1 = normalize(cross(ahead_1, ((abs(ahead_1.y) < 0.99) ? vec3(0.0, 1.0, 0.0) : vec3(1.0, 0.0, 0.0))));
                        vec4 cs_1 = (frame_1.view_projection * vec4((hit_1 + (side_1 * cone_1)), 1.0));
                        float whole_1 = length(((((cs_1.xy / vec2(max(cs_1.w, 1e-6))) * 0.5) + vec2(0.5)) - uv_1));
                        float radius_1 = min(whole_1, 0.03);
                        if ((whole_1 > 0.03)) {
                            float _e371 = sure_1;
                            sure_1 = (_e371 * ((0.03 / whole_1) * (0.03 / whole_1)));
                        }
                        if ((radius_1 > (1.5 / all_1.x))) {
                            vec3 _e382 = c_1;
                            float _e383 = brightness(_e382);
                            float most_1 = max((2.0 * _e383), 0.3);
                            float begin_1 = (offset_1 * 6.2831855);
                            vec3 _e390 = c_1;
                            sum_1 = (_e390 * 2.0);
                            k_2 = 0;
                            bool loop_init_3 = true;
                            while(true) {
                                if (!loop_init_3) {
                                    int _e422 = k_2;
                                    k_2 = (_e422 + 1);
                                }
                                loop_init_3 = false;
                                int _e397 = k_2;
                                if ((_e397 < 8)) {
                                } else {
                                    break;
                                }
                                {
                                    int _e399 = k_2;
                                    float angle_1 = (begin_1 + (float(_e399) * 2.3999631));
                                    int _e404 = k_2;
                                    float r_1 = (radius_1 * sqrt(((float(_e404) + 0.5) / 8.0)));
                                    vec3 _e412 = sum_1;
                                    vec3 _e418 = colour_seen(frame_1, colours_1, (uv_1 + (vec2(cos(angle_1), sin(angle_1)) * r_1)));
                                    vec3 _e419 = limited(_e418, most_1);
                                    sum_1 = (_e412 + _e419);
                                }
                            }
                            vec3 _e424 = sum_1;
                            c_1 = (_e424 * 0.1);
                        }
                    }
                    vec3 _e427 = c_1;
                    float _e428 = sure_1;
                    return S8_Hit(_e427, _e428);
                }
            }
            front_1 = false;
            last_t_1 = t_1;
            last_z_1 = z_2;
        }
    }
    return none_1;
}
#endif

bool within(vec2 p_1, float low_1, float high_1) {
    return ((((p_1.x > low_1) && (p_1.y > low_1)) && (p_1.x < high_1)) && (p_1.y < high_1));
}

#if (!(defined(NEMI_NEREID_MOBILE_LITE))) && (defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && !defined(NEMI_NEREID_WAKE_BUDGET_DISABLED))
vec2 fewer_places(float footprint_1, int count_1) {
    vec2 few_1 = vec2(0.0);
    if ((count_1 > 4)) {
        few_1.x = smoothstep(0.4, 0.8, footprint_1);
    }
    if ((count_1 == 16)) {
        few_1.y = smoothstep(0.8, 1.2, footprint_1);
    }
    vec2 _e17 = few_1;
    return _e17;
}
#endif

#if (!(defined(NEMI_NEREID_MOBILE_LITE))) && (defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && !defined(NEMI_NEREID_WAKE_BUDGET_DISABLED))
float place_weight(int i_1, int count_1, vec2 few_1) {
    float weight_1 = 0.0;
    if (((count_1 <= 4) || (few_1.x <= 0.0))) {
        return 1.0;
    }
    bool last_1 = (i_1 == (count_1 - 1));
    weight_1 = mix(1.0, ((last_1 || (((i_1 - 2 * (i_1 / 2)) == 0) && (i_1 != (count_1 - 2)))) ? 2.0 : 0.0), few_1.x);
    if (((count_1 == 16) && (few_1.y > 0.0))) {
        float _e35 = weight_1;
        weight_1 = mix(_e35, ((last_1 || (((i_1 - 4 * (i_1 / 4)) == 0) && (i_1 != (count_1 - 4)))) ? 4.0 : 0.0), few_1.y);
    }
    float _e50 = weight_1;
    return _e50;
}
#endif

#if !(defined(NEMI_NEREID_MOBILE_LITE))
float tail_foam(S7_Frame frame_1, highp sampler2D depths_1, vec3 place_1, vec3 n_1, vec2 flow_1, float detail_1, float footprint_1) {
    int count_1 = 4;
    vec2 few_1 = vec2(0.0);
    float foam_1 = 0.0;
    int i_1 = 0;
    float weight_1 = 0.0;
    vec3 from_1 = vec3(0.0);
    float speed_1 = length(flow_1);
    if ((speed_1 <= 0.01)) {
        return 0.0;
    }
    vec2 way_1 = (flow_1 / vec2(max(speed_1, 0.001)));
    if ((detail_1 > 0.5)) {
        count_1 = 8;
    }
    if ((detail_1 > 1.5)) {
        count_1 = 16;
    }
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && !defined(NEMI_NEREID_WAKE_BUDGET_DISABLED)
    {
        int _e28 = count_1;
        vec2 _e29 = fewer_places(footprint_1, _e28);
        few_1 = _e29;
    }
#endif
    int i_end_1 = count_1;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e170 = i_1;
            i_1 = (_e170 + 1);
        }
        loop_init_1 = false;
        int _e35 = i_1;
        if ((_e35 < i_end_1)) {
        } else {
            break;
        }
        {
            weight_1 = 1.0;
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && !defined(NEMI_NEREID_WAKE_BUDGET_DISABLED)
            {
                int _e40 = i_1;
                int _e41 = count_1;
                vec2 _e42 = few_1;
                float _e43 = place_weight(_e40, _e41, _e42);
                weight_1 = _e43;
            }
#endif
            float _e44 = weight_1;
            if ((_e44 <= 0.0)) {
                continue;
            }
            int _e47 = i_1;
            int _e49 = count_1;
            float far_1 = (float(_e47) / float((_e49 - 1)));
            float reach_1 = (0.2 + (1.4 * far_1));
            from_1 = (place_1 - (vec3(way_1.x, 0.0, way_1.y) * reach_1));
            float _e66 = from_1.y;
            from_1.y = (_e66 + ((dot(n_1.xz, way_1) / max(abs(n_1.y), 0.1)) * reach_1));
            vec3 _e77 = from_1;
            vec4 clip_1 = (frame_1.view_projection * vec4(_e77, 1.0));
            if ((clip_1.w <= 0.0)) {
                continue;
            }
            vec2 uv_1 = (((clip_1.xy / vec2(clip_1.w)) * 0.5) + vec2(0.5));
            if (((((uv_1.x < 0.001) || (uv_1.y < 0.001)) || (uv_1.x > 0.999)) || (uv_1.y > 0.999))) {
                continue;
            }
            vec2 _e108 = picture_uv(frame_1, uv_1);
            vec4 _e110 = textureLod(depths_1, vec2(_e108), 0.0);
            float depth_1 = _e110.x;
            if ((depth_1 >= 0.9999)) {
                continue;
            }
            vec3 _e114 = place_at(frame_1, uv_1, depth_1);
            float _e117 = from_1.y;
            float height_var_1 = (_e114.y - _e117);
            vec3 _e120 = from_1;
            float near_1 = (1.0 - smoothstep(0.35, 0.8, length((_e114.xz - _e120.xz))));
            float rock_1 = ((smoothstep(0.01, 0.1, height_var_1) * (1.0 - smoothstep(2.0, 3.0, height_var_1))) * near_1);
            float across_1 = abs(dot((_e114.xz - place_1.xz), vec2(-(way_1.y), way_1.x)));
            float wide_1 = (0.55 * (1.0 - (reach_1 * 0.4)));
            float _e154 = foam_1;
            float _e166 = weight_1;
            foam_1 = (_e154 + (((rock_1 * (1.0 - smoothstep((wide_1 * 0.3), wide_1, across_1))) * (0.7 - (0.5 * far_1))) * _e166));
        }
    }
    float _e172 = foam_1;
    int _e175 = count_1;
    return clamp(((_e172 * 1.2) / float(_e175)), 0.0, 0.6);
}
#endif

float broken(vec2 p_1) {
    return (0.65 + (0.35 * sin((dot(p_1, vec2(2.7, 4.1)) + sin(dot(p_1, vec2(-3.3, 1.9)))))));
}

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

vec3 sea_mirrored_buf1_(highp sampler2D reflection_1, highp sampler2D second_1, vec2 pixel_1, vec3 c_1, vec3 n_1, vec3 eye_1) {
    vec3 r_1 = vec3(0.0);
    vec4 sky_1 = u2[3];
    if ((sky_1.y <= 0.0)) {
        return c_1;
    }
    vec4 more_1 = u2[34];
    vec2 uv_1 = (vec2((1.0 - (pixel_1.x * sky_1.z)), (pixel_1.y * sky_1.w)) + (n_1.xz * 0.012));
    vec4 _e31 = textureLod(reflection_1, vec2(uv_1), 0.0);
    r_1 = _e31.xyz;
#if defined(NEMI_NEREID_DUAL_REFLECTION)
    {
        if ((more_1.z > 0.0)) {
            vec3 _e38 = r_1;
            vec4 _e40 = textureLod(second_1, vec2(uv_1), 0.0);
            r_1 = mix(_e38, _e40.xyz, clamp(more_1.z, 0.0, 1.0));
        }
    }
#endif
    float share_1 = (0.02 + (0.98 * pow((1.0 - max(dot(n_1, eye_1), 0.0)), 5.0)));
    vec3 _e58 = r_1;
    return mix(c_1, _e58, ((share_1 * sky_1.y) * (1.0 - clamp(more_1.y, 0.0, 1.0))));
}

float night_glow_buf2_() {
    float _e3 = u2[1].w;
    return _e3;
}

#if ((!(defined(NEMI_PAGE_LAMPS))) && (!defined(NEMI_NEREID_MOBILE_LITE))) || (defined(NEMI_PAGE_LAMPS))
float room_distance_buf3_(int row_1, vec3 place_1) {
    vec4 turn_1 = u2[(row_1 + 3)];
    vec4 _e9 = u2[row_1];
    vec3 q_1 = (place_1 - _e9.xyz);
    vec4 _e33 = u2[(row_1 + 1)];
    return length(max((abs(vec3(((q_1.x * turn_1.x) + (q_1.z * turn_1.y)), q_1.y, ((q_1.z * turn_1.x) - (q_1.x * turn_1.y)))) - _e33.xyz), vec3(0.0)));
}
#endif

#if (!(defined(NEMI_PAGE_LAMPS))) && (!defined(NEMI_NEREID_MOBILE_LITE))
float room_least_buf4_(vec3 place_1) {
    float least_1 = 0.0;
    int i_1 = 0;
    float _e6 = u2[34].x;
    int i_end_1 = min(int(_e6), 12);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e44 = i_1;
            i_1 = (_e44 + 1);
        }
        loop_init_1 = false;
        int _e12 = i_1;
        if ((_e12 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e14 = i_1;
            int row_1 = (35 + (_e14 * 4));
            float much_1 = u2[(row_1 + 3)].z;
            if ((much_1 > 0.0)) {
                float _e27 = least_1;
                float _e33 = u2[(row_1 + 1)].w;
                float _e36 = room_distance_buf3_(row_1, place_1);
                least_1 = max(_e27, (much_1 * (1.0 - smoothstep(0.0, max(_e33, 0.001), _e36))));
            }
        }
    }
)"
R"(    float _e46 = least_1;
    return _e46;
}
#endif

#if !(defined(NEMI_PAGE_LAMPS))
S3_Near near_lamp_buf5_(int i_1, vec3 place_1) {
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
#endif

#if !(defined(NEMI_PAGE_LAMPS))
vec2 map_uv_buf6_(vec2 place_1) {
    vec4 _e3 = u2[0];
    float _e9 = u2[0].z;
    vec2 uv_1 = ((place_1 - _e3.xy) * _e9);
    float _e19 = u2[1].z;
    return vec2(uv_1.x, ((_e19 > 0.5) ? (1.0 - uv_1.y) : uv_1.y));
}
#endif

#if defined(NEMI_NO_LIGHT_GRID)
#if !(defined(NEMI_PAGE_LAMPS))
S3_Lit grid_light_buf9_(vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    {
        return S3_Lit(vec3(0.0), vec3(0.0), 1.0);
    }
}
#endif

#if !(defined(NEMI_PAGE_LAMPS))
bool has_grid_buf10_() {
    {
        return false;
    }
}
#endif

#if !(defined(NEMI_PAGE_LAMPS))
vec3 lamp_light_simple_light_buf11_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float shine_1) {
    vec3 c_1 = vec3(0.0);
    int i_1 = 0;
    bool _e6 = has_grid_buf10_();
    if (_e6) {
        S3_Lit _e9 = grid_light_buf9_(place_1, n_1, eye_1, 0.5, 1.0);
        return (_e9.diffuse + (_e9.shine * shine_1));
    }
    float _e20 = u2[0].w;
    if ((_e20 > 0.5)) {
        vec2 _e24 = map_uv_buf6_(place_1.xz);
        vec2 edge_1 = min(_e24, (vec2(1.0) - _e24));
        vec4 _e30 = textureLod(light_map_1, vec2(_e24), 0.0);
        float _e35 = u2[1].y;
        vec3 m_1 = (_e30.xyz * (_e35 * clamp((min(edge_1.x, edge_1.y) * 7.0), 0.0, 1.0)));
        c_1 = (m_1 * (0.4 + (0.3 * max(n_1.y, 0.0))));
        if ((shine_1 > 0.6)) {
            vec4 clouds_1 = u2[2];
            float wave_var_1 = ((sin(((place_1.x * 3.1) + (clouds_1.x * 9.0))) * sin(((place_1.z * 2.7) - (clouds_1.y * 7.0)))) + (0.6 * sin((((place_1.x + place_1.z) * 4.7) - (clouds_1.x * 13.0)))));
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
            S3_Near _e110 = near_lamp_buf5_(_e109, place_1);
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
#endif

#endif
#if !defined(NEMI_NO_LIGHT_GRID)
#if !(defined(NEMI_PAGE_LAMPS))
S3_GridLamp grid_lamp_buf7_(highp sampler2D light_map_1, int width_1, int at_1, vec3 place_1, vec3 n_1, bool inside_1, int taps_1) {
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
#endif

#if !(defined(NEMI_PAGE_LAMPS))
vec4 bounced_buf8_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1) {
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
            vec3 cell_var_1 = (floor(at_1) + _e184);
            vec3 _e189 = corner_1;
            vec3 w_1 = mix((vec3(1.0) - f_1), f_1, _e189);
            space_1 = ((w_1.x * w_1.y) * w_1.z);
            if (!(phone_1)) {
                float _e198 = space_1;
                weight_1 = _e198;
            }
            bool _e199 = inside_grid(cell_var_1, cells_1);
            float _e201 = weight_1;
            float _e202 = space_1;
            if ((!(_e199) || (max(_e201, _e202) <= 1e-6))) {
                continue;
            }
            int _e207 = cell_number(cell_var_1, cells_1);
            vec4 _e208 = number(light_map_1, width_1, _e207);
            int offset_1 = int(_e208.z);
            if ((offset_1 <= 0)) {
                continue;
            }
            vec3 delta_1 = (place_1 - (grid_1.xyz + ((cell_var_1 + vec3(0.5)) / vec3(grid_1.w))));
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
)"
R"(                local_2 = (dot(_e306.xyz, _e310.xyz) > 0.0);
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
#endif

#if !(defined(NEMI_PAGE_LAMPS))
S3_Lit grid_light_buf9_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    S3_Lit lit_1 = S3_Lit(vec3(0.0), vec3(0.0), 0.0);
    int i_1 = 0;
    vec4 _e7 = bounced_buf8_(light_map_1, place_1, n_1);
    lit_1 = S3_Lit((_e7.xyz * bounce_1), vec3(0.0), _e7.w);
    vec4 _e17 = u2[21];
    float _e23 = u2[21].w;
    vec3 cell_var_1 = floor(((place_1 - _e17.xyz) * _e23));
    vec4 _e28 = u2[22];
    bool _e30 = inside_grid(cell_var_1, _e28.xyz);
    if (!(_e30)) {
        S3_Lit _e32 = lit_1;
        return _e32;
    }
    float _e36 = u2[22].w;
    int width_1 = int(_e36);
    vec4 _e40 = u2[22];
    int _e42 = cell_number(cell_var_1, _e40.xyz);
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
            S3_GridLamp _e66 = grid_lamp_buf7_(light_map_1, width_1, (int(_e43.x) + (_e60 * 2)), place_1, n_1, false, 6);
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
#endif

#if !(defined(NEMI_PAGE_LAMPS))
bool has_grid_buf10_() {
#if defined(NEMI_MOBILE_SINGLE_COMPARE)
    {
        return false;
    }
#endif
    float _e6 = u2[22].x;
    return (_e6 > 0.0);
}
#endif

#if !(defined(NEMI_PAGE_LAMPS))
vec3 lamp_light_simple_light_buf11_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float shine_1) {
    vec3 c_1 = vec3(0.0);
    int i_1 = 0;
    bool _e6 = has_grid_buf10_();
    if (_e6) {
        S3_Lit _e9 = grid_light_buf9_(light_map_1, place_1, n_1, eye_1, 0.5, 1.0);
        return (_e9.diffuse + (_e9.shine * shine_1));
    }
    float _e20 = u2[0].w;
    if ((_e20 > 0.5)) {
        vec2 _e24 = map_uv_buf6_(place_1.xz);
        vec2 edge_1 = min(_e24, (vec2(1.0) - _e24));
        vec4 _e30 = textureLod(light_map_1, vec2(_e24), 0.0);
        float _e35 = u2[1].y;
        vec3 m_1 = (_e30.xyz * (_e35 * clamp((min(edge_1.x, edge_1.y) * 7.0), 0.0, 1.0)));
        c_1 = (m_1 * (0.4 + (0.3 * max(n_1.y, 0.0))));
        if ((shine_1 > 0.6)) {
            vec4 clouds_1 = u2[2];
            float wave_var_1 = ((sin(((place_1.x * 3.1) + (clouds_1.x * 9.0))) * sin(((place_1.z * 2.7) - (clouds_1.y * 7.0)))) + (0.6 * sin((((place_1.x + place_1.z) * 4.7) - (clouds_1.x * 13.0)))));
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
            S3_Near _e110 = near_lamp_buf5_(_e109, place_1);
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
#endif

#endif
#if ((!(defined(NEMI_PAGE_LAMPS))) && (!defined(NEMI_NEREID_MOBILE_LITE))) || (defined(NEMI_PAGE_LAMPS))
float room_open_buf12_(vec3 place_1, vec3 n_1) {
    float open_1 = 1.0;
    int i_1 = 0;
    float inside_1 = 0.0;
    float _e7 = u2[34].x;
    int i_end_1 = min(int(_e7), 12);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e82 = i_1;
            i_1 = (_e82 + 1);
        }
        loop_init_1 = false;
        int _e13 = i_1;
        if ((_e13 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e15 = i_1;
            int row_1 = (35 + (_e15 * 4));
            float _e25 = u2[(row_1 + 1)].w;
            float _e28 = room_distance_buf3_(row_1, place_1);
            float w_1 = (1.0 - smoothstep(0.0, max(_e25, 0.001), _e28));
            if ((w_1 <= 0.0)) {
                continue;
            }
            float _e38 = u2[row_1].w;
            inside_1 = _e38;
            vec4 door_1 = u2[(row_1 + 2)];
            if ((door_1.w > 0.0)) {
                vec3 way_1 = (door_1.xyz - place_1);
                float r_1 = length(way_1);
                float near_1 = (1.0 - smoothstep(0.0, door_1.w, r_1));
                float facing_1 = (0.5 + (0.5 * ((r_1 > 0.0001) ? (dot(n_1, way_1) / max(r_1, 0.0001)) : 1.0)));
                float _e68 = inside_1;
                float _e69 = inside_1;
                inside_1 = (_e68 + ((((1.0 - _e69) * near_1) * near_1) * facing_1));
            }
            float _e76 = open_1;
            float _e77 = inside_1;
            open_1 = min(_e76, mix(1.0, _e77, w_1));
        }
    }
    float _e84 = open_1;
    return _e84;
}
#endif

#if defined(NEMI_NO_LIGHT_GRID)
#if (!(defined(NEMI_PAGE_LAMPS))) && (!defined(NEMI_NEREID_MOBILE_LITE))
vec4 simple_light_and_sky_buf13_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float shine_1) {
    float _e6 = room_open_buf12_(place_1, n_1);
    bool _e7 = has_grid_buf10_();
    if (_e7) {
        S3_Lit _e10 = grid_light_buf9_(place_1, n_1, eye_1, 0.5, 1.0);
        float _e17 = room_least_buf4_(place_1);
        return vec4((_e10.diffuse + (_e10.shine * shine_1)), max((_e6 * _e10.open), _e17));
    }
    vec3 _e20 = lamp_light_simple_light_buf11_(light_map_1, place_1, n_1, eye_1, shine_1);
    float _e21 = room_least_buf4_(place_1);
    return vec4(_e20, max(_e6, _e21));
}
#endif

#endif
#if !defined(NEMI_NO_LIGHT_GRID)
#if (!(defined(NEMI_PAGE_LAMPS))) && (!defined(NEMI_NEREID_MOBILE_LITE))
vec4 simple_light_and_sky_buf13_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float shine_1) {
    float _e6 = room_open_buf12_(place_1, n_1);
    bool _e7 = has_grid_buf10_();
    if (_e7) {
        S3_Lit _e10 = grid_light_buf9_(light_map_1, place_1, n_1, eye_1, 0.5, 1.0);
        float _e17 = room_least_buf4_(place_1);
        return vec4((_e10.diffuse + (_e10.shine * shine_1)), max((_e6 * _e10.open), _e17));
    }
    vec3 _e20 = lamp_light_simple_light_buf11_(light_map_1, place_1, n_1, eye_1, shine_1);
    float _e21 = room_least_buf4_(place_1);
    return vec4(_e20, max(_e6, _e21));
}
#endif

#endif
#if defined(NEMI_HW_SHADOW)
#if defined(NEMI_PAGE_LAMPS)
float spot_light_buf14_(vec3 place_1, highp sampler2DShadow sun_map_spot_1) {
    vec4 _e5 = u3[0];
    vec4 _e10 = u3[1];
    vec4 _e16 = u3[2];
    vec4 _e22 = u3[3];
    vec4 h_1 = ((((_e5 * place_1.x) + (_e10 * place_1.y)) + (_e16 * place_1.z)) + _e22);
    if (!((h_1.w > 0.0))) {
        return 1.0;
    }
    vec3 q_1 = (h_1.xyz / vec3(h_1.w));
    vec4 how_1 = u3[4];
    vec2 at_1 = ((q_1.xy * 0.5) + vec2(0.5));
    vec2 uv_1 = vec2(at_1.x, ((how_1.z > 0.5) ? (1.0 - at_1.y) : at_1.y));
    float d_1 = (((q_1.z * how_1.x) + how_1.y) - 0.0015);
    if ((((((uv_1.x < 0.0) || (uv_1.y < 0.0)) || (uv_1.x > 1.0)) || (uv_1.y > 1.0)) || !(((d_1 >= 0.0) && (d_1 <= 1.0))))) {
        return 1.0;
    }
    float t_1 = (how_1.w * 1.5);
    float _e89 = sun_compare(sun_map_spot_1, (uv_1 + vec2(-(t_1), -(t_1))), d_1);
    float _e93 = sun_compare(sun_map_spot_1, (uv_1 + vec2(t_1, -(t_1))), d_1);
    float _e98 = sun_compare(sun_map_spot_1, (uv_1 + vec2(-(t_1), t_1)), d_1);
    float _e102 = sun_compare(sun_map_spot_1, (uv_1 + vec2(t_1, t_1)), d_1);
    return (0.25 * (((_e89 + _e93) + _e98) + _e102));
}
#endif

#endif
#if !defined(NEMI_HW_SHADOW)
#if defined(NEMI_PAGE_LAMPS)
float spot_light_buf14_(vec3 place_1, highp sampler2D sun_map_spot_1) {
    vec4 _e5 = u3[0];
    vec4 _e10 = u3[1];
    vec4 _e16 = u3[2];
    vec4 _e22 = u3[3];
    vec4 h_1 = ((((_e5 * place_1.x) + (_e10 * place_1.y)) + (_e16 * place_1.z)) + _e22);
    if (!((h_1.w > 0.0))) {
        return 1.0;
    }
    vec3 q_1 = (h_1.xyz / vec3(h_1.w));
    vec4 how_1 = u3[4];
    vec2 at_1 = ((q_1.xy * 0.5) + vec2(0.5));
    vec2 uv_1 = vec2(at_1.x, ((how_1.z > 0.5) ? (1.0 - at_1.y) : at_1.y));
    float d_1 = (((q_1.z * how_1.x) + how_1.y) - 0.0015);
)"
R"(    if ((((((uv_1.x < 0.0) || (uv_1.y < 0.0)) || (uv_1.x > 1.0)) || (uv_1.y > 1.0)) || !(((d_1 >= 0.0) && (d_1 <= 1.0))))) {
        return 1.0;
    }
    float t_1 = (how_1.w * 1.5);
    float _e89 = sun_compare(sun_map_spot_1, (uv_1 + vec2(-(t_1), -(t_1))), d_1);
    float _e93 = sun_compare(sun_map_spot_1, (uv_1 + vec2(t_1, -(t_1))), d_1);
    float _e98 = sun_compare(sun_map_spot_1, (uv_1 + vec2(-(t_1), t_1)), d_1);
    float _e102 = sun_compare(sun_map_spot_1, (uv_1 + vec2(t_1, t_1)), d_1);
    return (0.25 * (((_e89 + _e93) + _e98) + _e102));
}
#endif

#endif
#if defined(NEMI_PAGE_LAMPS)
S12_Seen seen_from_buf15_(int side_1, vec3 d_1) {
    bool local_1 = false;
    vec4 lens_1 = u3[(side_1 + 3)];
    vec4 _e11 = u3[(side_1 + 2)];
    float z_1 = dot(_e11.xyz, d_1);
    S12_Seen none_1 = S12_Seen(vec2(0.0), -1.0);
    if (!((lens_1.w < 0.0))) {
        local_1 = !((((((z_1 >= lens_1.x) && (z_1 <= lens_1.y)) && (lens_1.x > 0.0)) && (lens_1.y > lens_1.x)) && (lens_1.z > 0.0)));
    } else {
        local_1 = true;
    }
    bool _e43 = local_1;
    if (_e43) {
        return none_1;
    }
    vec4 _e46 = u3[side_1];
    vec4 _e53 = u3[(side_1 + 1)];
    vec2 uv_1 = (((vec2(dot(_e46.xyz, d_1), dot(_e53.xyz, d_1)) / vec2((z_1 * lens_1.z))) * 0.5) + vec2(0.5));
    float depth_1 = ((lens_1.y / (lens_1.y - lens_1.x)) * (1.0 - (lens_1.x / z_1)));
    bool _e77 = local_pages_is_finite(vec3(uv_1, depth_1));
    if (!(_e77)) {
        return none_1;
    }
    return S12_Seen(uv_1, max(depth_1, 0.0));
}
#endif

#if defined(NEMI_PAGE_LAMPS)
float local_pages_visible_buf16_(int first_1, vec3 place_1, float bias_1, highp sampler2D atlas_1, highp sampler2DArray table_1) {
    bool local_1 = false;
    int side_1 = 0;
    float result_1 = 0.0;
    float weight_1 = 0.0;
    int y_1 = -1;
    int x_1 = 0;
    ivec2 tap_1 = ivec2(0);
    int target_1 = 0;
    float compare_1 = 0.0;
    vec4 lamp_1 = u3[first_1];
    vec4 u_layout_1 = u3[(first_1 + 1)];
    if (!(((lamp_1.w != 1.0) && (lamp_1.w != 2.0)))) {
        bool _e23 = local_pages_is_finite(place_1);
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
    S12_Seen _e53 = seen_from_buf15_(from_1, delta_1);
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
                        vec4 _e144 = u3[(from_1 + 2)];
                        vec4 _e148 = u3[from_1];
                        vec4 _e157 = u3[(from_1 + 1)];
                        vec3 ray_1 = ((_e144.xyz + (_e148.xyz * q_1.x)) + (_e157.xyz * q_1.y));
                        int _e162 = side_of(ray_1);
                        if ((_e162 < 0)) {
                            return -1.0;
                        }
                        target_1 = ((first_1 + 2) + (_e162 * 4));
                        int _e171 = target_1;
                        S12_Seen _e174 = seen_from_buf15_(_e171, (normalize(ray_1) * radius_1));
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
                    float _e198 = u3[(_e193 + 3)].w;
                    ivec2 _e200 = tap_1;
                    float _e201 = local_pages_stored(u_layout_1, int(_e198), _e200, atlas_1, table_1);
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
#endif

#if defined(NEMI_HW_SHADOW)
#if defined(NEMI_PAGE_LAMPS)
float open_way_buf17_(int first_1, vec3 place_1, highp sampler2D atlas_1, highp sampler2DArray table_1, highp sampler2DShadow sun_map_spot_1) {
    float open_1 = -1.0;
    vec4 how_1 = u3[(first_1 + 3)];
    if ((how_1.y >= 0.5)) {
        return 1.0;
    }
    float _e22 = u3[(first_1 + 4)].w;
    if ((_e22 > 0.0)) {
        float _e28 = local_pages_visible_buf16_((first_1 + 4), place_1, 0.0, atlas_1, table_1);
        open_1 = _e28;
    }
    float _e29 = open_1;
    if ((_e29 >= 0.0)) {
        float _e32 = open_1;
        return _e32;
    }
    if ((how_1.x > 0.5)) {
        float _e36 = spot_light_buf14_(place_1, sun_map_spot_1);
        return _e36;
    }
    return 1.0;
}
#endif

#if defined(NEMI_PAGE_LAMPS)
S6_Lamp lamp_at_buf18_(int i_1, vec3 place_1, vec3 n_1, highp sampler2D atlas_1, highp sampler2DArray table_1, highp sampler2DShadow sun_map_spot_1) {
    float fade_1 = 0.0;
    S6_Lamp none_1 = S6_Lamp(vec3(0.0), vec3(0.0), 0.0);
    int first_1 = (6 + (i_1 * 30));
    vec4 from_1 = u3[first_1];
    vec3 delta_1 = (from_1.xyz - place_1);
    float square_1 = dot(delta_1, delta_1);
    if (!(((square_1 > 1e-8) && (square_1 < (from_1.w * from_1.w))))) {
        return none_1;
    }
    vec3 way_1 = (delta_1 / vec3(sqrt(square_1)));
    float facing_1 = max(dot(n_1, way_1), 0.0);
    if ((facing_1 <= 0.0)) {
        return none_1;
    }
    fade_1 = (1.0 - (square_1 / (from_1.w * from_1.w)));
    float _e46 = fade_1;
    float _e47 = fade_1;
    fade_1 = (_e46 * _e47);
    vec4 light_1 = u3[(first_1 + 1)];
    vec4 cone_1 = u3[(first_1 + 2)];
    if ((cone_1.w > -1.5)) {
        float inside_1 = smoothstep(cone_1.w, light_1.w, dot(-(way_1), cone_1.xyz));
        float _e68 = fade_1;
        fade_1 = (_e68 * (inside_1 * inside_1));
    }
    float _e71 = fade_1;
    if ((_e71 <= 0.0)) {
        return none_1;
    }
    float _e75 = fade_1;
    float _e79 = open_way_buf17_(first_1, (place_1 + (n_1 * 0.02)), atlas_1, table_1, sun_map_spot_1);
    return S6_Lamp(way_1, (light_1.xyz * (_e75 * _e79)), facing_1);
}
#endif

#if defined(NEMI_PAGE_LAMPS)
vec3 simple_light_buf19_(vec3 place_1, vec3 n_1, vec3 eye_1, float shine_1, highp sampler2D atlas_1, highp sampler2DArray table_1, highp sampler2DShadow sun_map_spot_1) {
    vec3 sum_1 = vec3(0.0);
    int i_1 = 0;
    float _e14 = u3[5].x;
    int i_end_1 = min(int(_e14), 8);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e40 = i_1;
            i_1 = (_e40 + 1);
        }
        loop_init_1 = false;
        int _e20 = i_1;
        if ((_e20 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e22 = i_1;
            S6_Lamp _e23 = lamp_at_buf18_(_e22, place_1, n_1, atlas_1, table_1, sun_map_spot_1);
            if ((_e23.facing > 0.0)) {
                vec3 _e27 = sum_1;
                float _e32 = shine_of(n_1, _e23.way, eye_1, 40.0);
                sum_1 = (_e27 + (_e23.light * (_e23.facing + (_e32 * max(shine_1, 0.0)))));
            }
        }
    }
    vec3 _e42 = sum_1;
    return max(_e42, vec3(0.0));
}
#endif

#endif
#if !defined(NEMI_HW_SHADOW)
#if defined(NEMI_PAGE_LAMPS)
float open_way_buf17_(int first_1, vec3 place_1, highp sampler2D atlas_1, highp sampler2DArray table_1, highp sampler2D sun_map_spot_1) {
    float open_1 = -1.0;
    vec4 how_1 = u3[(first_1 + 3)];
    if ((how_1.y >= 0.5)) {
        return 1.0;
    }
    float _e22 = u3[(first_1 + 4)].w;
    if ((_e22 > 0.0)) {
        float _e28 = local_pages_visible_buf16_((first_1 + 4), place_1, 0.0, atlas_1, table_1);
        open_1 = _e28;
    }
    float _e29 = open_1;
    if ((_e29 >= 0.0)) {
        float _e32 = open_1;
        return _e32;
    }
    if ((how_1.x > 0.5)) {
        float _e36 = spot_light_buf14_(place_1, sun_map_spot_1);
        return _e36;
    }
    return 1.0;
}
#endif

#if defined(NEMI_PAGE_LAMPS)
S6_Lamp lamp_at_buf18_(int i_1, vec3 place_1, vec3 n_1, highp sampler2D atlas_1, highp sampler2DArray table_1, highp sampler2D sun_map_spot_1) {
    float fade_1 = 0.0;
    S6_Lamp none_1 = S6_Lamp(vec3(0.0), vec3(0.0), 0.0);
    int first_1 = (6 + (i_1 * 30));
    vec4 from_1 = u3[first_1];
    vec3 delta_1 = (from_1.xyz - place_1);
    float square_1 = dot(delta_1, delta_1);
    if (!(((square_1 > 1e-8) && (square_1 < (from_1.w * from_1.w))))) {
        return none_1;
    }
    vec3 way_1 = (delta_1 / vec3(sqrt(square_1)));
    float facing_1 = max(dot(n_1, way_1), 0.0);
    if ((facing_1 <= 0.0)) {
        return none_1;
    }
    fade_1 = (1.0 - (square_1 / (from_1.w * from_1.w)));
    float _e46 = fade_1;
    float _e47 = fade_1;
    fade_1 = (_e46 * _e47);
    vec4 light_1 = u3[(first_1 + 1)];
    vec4 cone_1 = u3[(first_1 + 2)];
    if ((cone_1.w > -1.5)) {
        float inside_1 = smoothstep(cone_1.w, light_1.w, dot(-(way_1), cone_1.xyz));
        float _e68 = fade_1;
        fade_1 = (_e68 * (inside_1 * inside_1));
    }
    float _e71 = fade_1;
    if ((_e71 <= 0.0)) {
        return none_1;
    }
    float _e75 = fade_1;
    float _e79 = open_way_buf17_(first_1, (place_1 + (n_1 * 0.02)), atlas_1, table_1, sun_map_spot_1);
    return S6_Lamp(way_1, (light_1.xyz * (_e75 * _e79)), facing_1);
}
#endif

#if defined(NEMI_PAGE_LAMPS)
vec3 simple_light_buf19_(vec3 place_1, vec3 n_1, vec3 eye_1, float shine_1, highp sampler2D atlas_1, highp sampler2DArray table_1, highp sampler2D sun_map_spot_1) {
    vec3 sum_1 = vec3(0.0);
    int i_1 = 0;
    float _e14 = u3[5].x;
    int i_end_1 = min(int(_e14), 8);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
)"
R"(            int _e40 = i_1;
            i_1 = (_e40 + 1);
        }
        loop_init_1 = false;
        int _e20 = i_1;
        if ((_e20 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e22 = i_1;
            S6_Lamp _e23 = lamp_at_buf18_(_e22, place_1, n_1, atlas_1, table_1, sun_map_spot_1);
            if ((_e23.facing > 0.0)) {
                vec3 _e27 = sum_1;
                float _e32 = shine_of(n_1, _e23.way, eye_1, 40.0);
                sum_1 = (_e27 + (_e23.light * (_e23.facing + (_e32 * max(shine_1, 0.0)))));
            }
        }
    }
    vec3 _e42 = sum_1;
    return max(_e42, vec3(0.0));
}
#endif

#endif
float cloud_shade_buf20_(vec3 place_1) {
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
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2);
    vec2 pixel_1 = vec2(0.0);
    vec4 owner_1 = vec4(0.0);
    float footprint_1 = 0.0;
    float rougher_1 = 1.0;
    bool is_marked_1 = false;
    float bend_weight_1 = 1.0;
    vec3 base_1 = vec3(0.0);
    vec3 n_1 = vec3(0.0);
    vec3 flow_1 = vec3(0.0);
    bool is_local_1 = false;
    float foam_cells_1 = 0.0;
    vec2 p_1 = vec2(0.0);
    vec2 p_2 = vec2(0.0);
    vec2 g_1 = vec2(0.0);
    float patches_var_1 = 0.0;
    float field_1 = 0.0;
    float foam_1 = 0.0;
    vec2 slope_var_1 = vec2(0.0);
    float foam_2 = 0.0;
    uint mask_1 = 65535u;
    bool is_chosen_1 = false;
    int count_1 = 16;
    int i_1 = 0;
    vec4 ring_1 = vec4(0.0);
    vec4 shape_1 = vec4(0.0);
    int event_1 = 0;
    float seen_1 = 0.0;
    float wide_1 = 0.0;
    float far_1 = 0.0;
    vec2 way_1 = vec2(0.0);
    float part_1 = 0.0;
    float lit_1 = 1.0;
    vec4 near_1 = vec4(0.0, 0.0, 0.0, 1.0);
    float shine_1 = 0.0;
    vec3 c_1 = vec3(0.0);
    vec3 shown_1 = vec3(0.0);
    vec3 up_1 = vec3(0.0);
    float shore_1 = 1.0;
    float contact_1 = 0.0;
    float clear_1 = 0.0;
    float shown_clearness_1 = -1.0;
    float shown_depth_1 = -100000.0;
    bool local_1 = false;
    bool has_kept_1 = false;
    float kept_depth_1 = 1.0;
    vec3 kept_place_1 = vec3(0.0);
    bool local_2 = false;
    float depth_1 = 0.0;
    float tail_weight_1 = 1.0;
    vec2 bent_1 = vec2(0.0);
    bool keeps_place_1 = false;
    bool keeps_1 = false;
    bool local_3 = false;
    bool local_4 = false;
    float depth_2 = 0.0;
    vec3 ground_1 = vec3(0.0);
    float weight_1 = 1.0;
    float breaks_1 = 0.65;
    View view_1 = u1;
    S7_Frame frame_1 = view_1.frame;
    vec4 look_1 = u0.look;
    vec3 place_1 = corner_1.place;
    bool is_water_1 = (look_1.x < -0.5);
    float flow_detail_1 = u0.foam.w;
    pixel_1 = corner_1.position.xy;
#if defined(NEMI_TILE)
    {
        vec2 _e26 = pixel_1;
        pixel_1 = (u7.screen.xy + (_e26 * u7.screen.z));
        owner_1 = vec4(corner_1.position.z, u7.owner.xyz);
    }
#endif
    vec3 to_eye_1 = (frame_1.eye.xyz - place_1);
    float distance_1 = length(to_eye_1);
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && (defined(NEMI_NEREID_WAVE_LOD) || defined(NEMI_NEREID_OPTICS_LOD))
    {
        float mark_1 = fract(-(look_1.x));
        float code_1 = (mark_1 * 256.0);
        is_marked_1 = (((((look_1.x > -2.5) && is_water_1) && (code_1 >= 64.0)) && (code_1 <= 112.0)) && (code_1 == floor(code_1)));
        rougher_1 = ((mark_1 <= 0.375) ? (1.0 + ((mark_1 - 0.25) * 4.0)) : (1.5 + ((mark_1 - 0.375) * 8.0)));
        bool _e80 = is_marked_1;
        if (_e80) {
            float _e82 = footprint_of(place_1.xz, distance_1);
            float _e83 = rougher_1;
            footprint_1 = (_e82 * _e83);
        }
    }
#endif
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD)
    {
        float _e88 = footprint_1;
        bend_weight_1 = (1.0 - smoothstep(0.8, 2.0, _e88));
    }
#endif
#if !(defined(NEMI_NEREID_MOBILE_LITE))
    {
        if ((look_1.x > 9.5)) {
            int mode_1 = int(((look_1.x - 10.0) + 0.5));
            if ((mode_1 == 2)) {
                vec4 _e116 = owner_1;
                Drawn _e117 = finished(vec4(((normalize(corner_1.n) * 0.5) + vec3(0.5)), 1.0), _e116);
                _fs2p_location0 = _e117.colour;
#if defined(NEMI_TILE)
                _fs2p_location1 = _e117.tile;
#endif
                return;
            }
            if ((mode_1 == 4)) {
                vec4 _e128 = owner_1;
                Drawn _e129 = finished(vec4(vec3(clamp((distance_1 / 100.0), 0.0, 1.0)), 1.0), _e128);
                _fs2p_location0 = _e129.colour;
#if defined(NEMI_TILE)
                _fs2p_location1 = _e129.tile;
#endif
                return;
            }
            if ((mode_1 == 9)) {
                vec4 _e138 = owner_1;
                Drawn _e139 = finished(vec4(fract((abs(place_1) * 0.05)), 1.0), _e138);
                _fs2p_location0 = _e139.colour;
#if defined(NEMI_TILE)
                _fs2p_location1 = _e139.tile;
#endif
                return;
            }
        }
    }
#endif
    if (((look_1.x > 1.5) && (look_1.x < 9.5))) {
        vec4 _e149 = u0.colour;
        vec3 _e151 = encode(_e149.xyz);
        vec4 _e154 = owner_1;
        Drawn _e155 = finished(vec4(_e151, 1.0), _e154);
        _fs2p_location0 = _e155.colour;
#if defined(NEMI_TILE)
        _fs2p_location1 = _e155.tile;
#endif
        return;
    }
    vec4 _e160 = u0.colour;
    float _e171 = u0.colour.w;
    vec4 paint_1 = vec4((corner_1.paint.xyz * (is_water_1 ? vec3(1.0) : _e160.xyz)), (corner_1.paint.w * _e171));
    float cover_1 = clamp(paint_1.w, 0.0, 1.0);
#if defined(NEMI_NEREID_SHOW_COEFFICIENTS)
    {
        if (is_water_1) {
            float _e182 = u0.colour.x;
            float _e188 = u0.colour.y;
            float _e192 = u0.colour.z;
            vec4 _e195 = owner_1;
            Drawn _e196 = finished(vec4((_e182 * 0.25), _e188, _e192, 1.0), _e195);
            _fs2p_location0 = _e196.colour;
#if defined(NEMI_TILE)
            _fs2p_location1 = _e196.tile;
#endif
            return;
        }
    }
#endif
    vec3 _e198 = decode(paint_1.xyz);
    base_1 = _e198;
#if defined(NEMI_NEREID_SHOW_BASECOLOR)
    {
        if (is_water_1) {
            vec3 _e201 = base_1;
            vec4 _e204 = owner_1;
            Drawn _e205 = finished(vec4(_e201, 1.0), _e204);
            _fs2p_location0 = _e205.colour;
#if defined(NEMI_TILE)
            _fs2p_location1 = _e205.tile;
#endif
            return;
        }
    }
#endif
    n_1 = normalize(corner_1.n);
    vec4 _e211 = u0.flow;
    flow_1 = _e211.xyz;
#if !(defined(NEMI_NEREID_MOBILE_LITE))
    {
        float _e221 = u0.flow_field.z;
        float _e228 = u0.flow_field.w;
        is_local_1 = ((is_water_1 && (_e221 > 0.0)) && (_e228 > 0.0));
        bool _e232 = is_local_1;
        if (_e232) {
            vec4 _e238 = u0.flow_field;
            vec4 _e243 = u0.flow_field;
            vec4 _e246 = texture(tex6, vec2(((place_1.xz - _e238.xy) * _e243.zw)));
            flow_1 = _e246.xyz;
        }
    }
#endif
#if defined(NEMI_NEREID_SHOW_FLOW)
    {
        if (is_water_1) {
            vec3 _e249 = flow_1;
            vec3 _e261 = flow_1;
            vec4 _e271 = owner_1;
            Drawn _e272 = finished(vec4(clamp(((_e249.xy * 0.1) + vec2(0.5)), vec2(0.0), vec2(1.0)), clamp((length(_e261.xy) * 0.2), 0.0, 1.0), 1.0), _e271);
            _fs2p_location0 = _e272.colour;
#if defined(NEMI_TILE)
            _fs2p_location1 = _e272.tile;
#endif
            return;
        }
    }
#endif
    bool _e273 = is_local_1;
    vec3 _e274 = flow_1;
    bool starts_again_1 = (_e273 && (length(_e274.xy) > 0.001));
    float turn_1 = fract((frame_1.eye.w * 0.25));
    float time_1 = (starts_again_1 ? (turn_1 * 4.0) : frame_1.eye.w);
    float time_2 = (starts_again_1 ? (fract((turn_1 + 0.5)) * 4.0) : time_1);
    float blend_1 = (starts_again_1 ? abs(((turn_1 * 2.0) - 1.0)) : 0.0);
    vec3 _e304 = flow_1;
    vec2 moved_1 = (place_1.xz - (_e304.xy * time_1));
    vec3 _e309 = flow_1;
    vec2 moved_2 = (place_1.xz - (_e309.xy * time_2));
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && !defined(NEMI_NEREID_FOAM_LOD_DISABLED)
    {
        bool _e316 = is_marked_1;
        if (_e316) {
            vec2 _e317 = dFdx(moved_1);
            vec2 _e319 = dFdy(moved_1);
            float pixel_2 = max(length(_e317), length(_e319));
            vec2 _e322 = dFdx(moved_2);
            vec2 _e324 = dFdy(moved_2);
            float pixel_3 = max(length(_e322), length(_e324));
            float _e331 = u0.flow.w;
            float _e340 = rougher_1;
            float cells_1 = ((((max(pixel_2, pixel_3) * abs(_e331)) * 1.3) * smoothstep(24.0, 64.0, distance_1)) * _e340);
            bool _e342 = is_number(cells_1);
            if (_e342) {
                foam_cells_1 = cells_1;
            }
        }
    }
#endif
    float _e352 = n_1.y;
    bool is_open_1 = ((is_water_1 || ((look_1.y >= 0.85) && (place_1.y < 0.04))) && (_e352 > 0.9));
    if (is_open_1) {
        vec4 clouds_1 = u2[2];
        float seconds_1 = (is_water_1 ? frame_1.eye.w : ((clouds_1.x + clouds_1.y) * 20.0));
        float _e370 = u0.wind.w;
        float windy_1 = (is_water_1 ? _e370 : 0.0);
        vec4 _e376 = u0.wind;
        p_1 = (place_1.xz - ((_e376.xy * seconds_1) * (0.02 * windy_1)));
        vec2 _e384 = p_1;
        p_2 = _e384;
        if (is_water_1) {
            vec2 _e386 = p_1;
            vec3 _e387 = flow_1;
            p_1 = (_e386 - (_e387.xy * time_1));
            vec2 _e391 = p_2;
            vec3 _e392 = flow_1;
            p_2 = (_e391 - (_e392.xy * time_2));
        }
        vec3 _e396 = flow_1;
        float own_time_1 = ((is_water_1 && (length(_e396.xy) > 0.001)) ? 0.0 : seconds_1);
        float fade_1 = clamp((1.0 - (distance_1 / 160.0)), 0.3, 1.0);
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_WAVE_LOD)
        {
            vec2 _e415 = p_1;
            float _e416 = footprint_1;
            vec2 _e417 = seen_slope(_e415, own_time_1, is_water_1, _e416);
            g_1 = _e417;
            if (starts_again_1) {
                vec2 _e418 = g_1;
                vec2 _e419 = p_2;
                float _e420 = footprint_1;
                vec2 _e421 = seen_slope(_e419, own_time_1, is_water_1, _e420);
                g_1 = mix(_e418, _e421, blend_1);
            }
        }
#else
        {
            vec2 _e423 = p_1;
            vec2 _e424 = slope(_e423, own_time_1, is_water_1);
            g_1 = _e424;
            if (starts_again_1) {
                vec2 _e425 = g_1;
                vec2 _e426 = p_2;
                vec2 _e427 = slope(_e426, own_time_1, is_water_1);
                g_1 = mix(_e425, _e427, blend_1);
            }
        }
#endif
        vec4 _e431 = u0.wind;
        float wind_1 = length(_e431.xy);
        float _e437 = u0.wind.z;
        float gust_1 = ((0.4 + (0.6 * clamp(_e437, 0.0, 1.0))) * windy_1);
        vec2 _e446 = g_1;
        vec4 _e449 = u0.wind;
        g_1 = (_e446 + ((_e449.xy / vec2(max(wind_1, 0.001))) * (clamp((wind_1 * 0.006), 0.0, 0.32) * gust_1)));
        float _e464 = g_1.x;
        float _e468 = g_1.y;
        n_1 = normalize(vec3((-(_e464) * fade_1), 1.0, (-(_e468) * fade_1)));
        vec2 _e474 = p_1;
        float _e475 = patches(_e474, own_time_1);
        patches_var_1 = _e475;
        if (starts_again_1) {
            float _e477 = patches_var_1;
            vec2 _e478 = p_2;
            float _e479 = patches(_e478, own_time_1);
            patches_var_1 = mix(_e477, _e479, blend_1);
        }
        vec3 _e481 = base_1;
        float _e482 = patches_var_1;
)"
R"(        base_1 = (_e481 * (0.84 + (0.22 * _e482)));
    }
#if !(defined(NEMI_NEREID_MOBILE_LITE))
    {
        if ((look_1.x < -2.5)) {
            float streak_1 = sin((((place_1.y * 8.0) + (place_1.x * 1.8)) - (frame_1.eye.w * 3.6)));
            float over_1 = sin((((place_1.z * 12.0) - (place_1.y * 3.2)) - (frame_1.eye.w * 4.5)));
            vec3 _e519 = n_1;
            n_1 = normalize((_e519 + vec3((streak_1 * 0.12), (0.06 * over_1), (over_1 * 0.12))));
            vec3 _e529 = base_1;
            base_1 = (_e529 * (0.87 + ((0.13 * streak_1) * streak_1)));
        }
        float _e537 = flow_1.z;
        float _e542 = n_1.y;
        if (((is_water_1 && (_e537 > 0.001)) && (_e542 > 0.5))) {
            vec3 _e546 = flow_1;
            vec3 _e548 = flow_1;
            vec2 way_2 = (_e546.xy / vec2(max(length(_e548.xy), 0.001)));
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && !defined(NEMI_NEREID_FOAM_LOD_DISABLED)
            {
                float _e560 = foam_cells_1;
                if ((_e560 > 0.1)) {
                    float cells_2 = foam_cells_1;
                    float _e566 = foam_weight((cells_2 * 0.23));
                    float _e567 = foam_weight(cells_2);
                    float _e570 = foam_weight((cells_2 * 1.855));
                    float _e573 = foam_weight((cells_2 * 3.36));
                    vec4 weights_1 = vec4(_e566, _e567, _e570, _e573);
                    vec3 _e575 = flow_1;
                    float _e580 = u0.flow.w;
                    float _e581 = seen_foam(moved_1, _e575.xy, _e580, flow_detail_1, weights_1);
                    field_1 = _e581;
                    if ((starts_again_1 && (weights_1.y > 0.0))) {
                        float _e586 = field_1;
                        vec3 _e587 = flow_1;
                        float _e592 = u0.flow.w;
                        float _e593 = seen_foam(moved_2, _e587.xy, _e592, flow_detail_1, weights_1);
                        field_1 = mix(_e586, _e593, blend_1);
                    }
                    float _e595 = foam_mean(flow_detail_1);
                    float _e596 = field_1;
                    float _e603 = flow_1.z;
                    foam_1 = (mix(_e595, smoothstep(0.48, 0.78, _e596), weights_1.y) * _e603);
                }
            }
#endif
            float _e605 = foam_cells_1;
            if ((_e605 <= 0.1)) {
                vec3 _e608 = flow_1;
                float _e613 = u0.flow.w;
                float _e614 = foam_field(moved_1, _e608.xy, _e613, flow_detail_1);
                field_1 = _e614;
                if (starts_again_1) {
                    float _e615 = field_1;
                    vec3 _e616 = flow_1;
                    float _e621 = u0.flow.w;
                    float _e622 = foam_field(moved_2, _e616.xy, _e621, flow_detail_1);
                    field_1 = mix(_e615, _e622, blend_1);
                }
                float _e624 = field_1;
                float _e629 = flow_1.z;
                foam_1 = (smoothstep(0.48, 0.78, _e624) * _e629);
            }
            vec3 _e631 = base_1;
            vec4 _e634 = u0.foam;
            float _e636 = foam_1;
            base_1 = mix(_e631, _e634.xyz, clamp((_e636 * 0.78), 0.0, 0.78));
            if ((flow_detail_1 > 0.5)) {
                vec3 _e645 = n_1;
                float _e648 = field_1;
                float _e652 = foam_1;
                float _e657 = field_1;
                float _e661 = foam_1;
                n_1 = normalize((_e645 + vec3((((-(way_2.y) * (_e648 - 0.5)) * _e652) * 0.17), 0.0, (((way_2.x * (_e657 - 0.5)) * _e661) * 0.17))));
            }
        }
    }
#endif
    if (is_water_1) {
#if defined(NEMI_NEREID_RIPPLE_ATLAS)
        {
            float _e684 = u0.ring_rows.y;
            count_1 = min(int(_e684), 16);
        }
#endif
#if defined(NEMI_NEREID_RIPPLE_ATLAS) && defined(NEMI_NEREID_RIPPLE_GPU_CULL)
        {
            float _e692 = u0.ring_rows.z;
            if ((_e692 >= 0.5)) {
                float _e698 = u0.ring_rows.z;
                int row_1 = (int(_e698) - 1);
                vec4 four_1 = texelFetch(tex8, ivec2((row_1 - 64 * (row_1 / 64)), (row_1 / 64)), 0);
                mask_1 = (((uint(four_1.x) | (uint(four_1.y) << 4u)) | (uint(four_1.z) << 8u)) | (uint(four_1.w) << 12u));
            }
        }
#endif
#if defined(NEMI_NEREID_RIPPLE_ATLAS) && defined(NEMI_NEREID_RIPPLE_GPU_SELECTION)
        {
            float _e731 = u0.ring_rows.w;
            is_chosen_1 = (_e731 > 0.5);
            bool _e734 = is_chosen_1;
            if (_e734) {
                count_1 = 16;
            }
        }
#endif
        int i_end_1 = count_1;
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e1011 = i_1;
                i_1 = (_e1011 + 1);
            }
            loop_init_1 = false;
            int _e739 = i_1;
            if ((_e739 < i_end_1)) {
            } else {
                break;
            }
            {
                ring_1 = vec4(0.0);
                shape_1 = vec4(0.0);
#if defined(NEMI_NEREID_RIPPLE_ATLAS)
                {
                    float _e751 = u0.ring_rows.x;
                    int _e753 = i_1;
                    event_1 = (int(_e751) + _e753);
#if defined(NEMI_NEREID_RIPPLE_ATLAS) && defined(NEMI_NEREID_RIPPLE_GPU_SELECTION)
                    {
                        bool _e757 = is_chosen_1;
                        if (_e757) {
                            float _e762 = u0.ring_rows.w;
                            int _e768 = i_1;
                            ivec2 _e772 = cell((((int(_e762) - 1) * 4) + (_e768 / 4)));
                            vec4 _e774 = texelFetch(tex8, _e772, 0);
                            int _e775 = i_1;
                            event_1 = (int(_e774[(_e775 - 4 * (_e775 / 4))]) - 1);
                            int _e782 = event_1;
                            if ((_e782 < 0)) {
                                break;
                            }
                            int _e786 = event_1;
                            ivec2 _e789 = cell((_e786 * 2));
                            vec4 _e791 = texelFetch(tex9, _e789, 0);
                            ring_1 = _e791;
                            int _e793 = event_1;
                            ivec2 _e798 = cell(((_e793 * 2) + 1));
                            vec4 _e800 = texelFetch(tex9, _e798, 0);
                            shape_1 = _e800;
                        }
                    }
#endif
                    bool _e801 = is_chosen_1;
                    if (!(_e801)) {
                        uint _e803 = mask_1;
                        int _e805 = i_1;
                        if (((_e803 & (1u << uint(uint(_e805)))) == 0u)) {
                            continue;
                        }
                        int _e813 = event_1;
                        ivec2 _e816 = cell((_e813 * 2));
                        vec4 _e818 = texelFetch(tex7, _e816, 0);
                        ring_1 = _e818;
                        int _e820 = event_1;
                        ivec2 _e825 = cell(((_e820 * 2) + 1));
                        vec4 _e827 = texelFetch(tex7, _e825, 0);
                        shape_1 = _e827;
                    }
                }
#else
                {
                    int _e830 = i_1;
                    vec4 _e832 = u0.rings[_e830];
                    ring_1 = _e832;
                    int _e835 = i_1;
                    vec4 _e837 = u0.ring_shapes[_e835];
                    shape_1 = _e837;
                }
#endif
#if defined(NEMI_NEREID_MOBILE_LITE)
                {
                    float _e840 = ring_1.w;
                    if ((_e840 <= 0.0)) {
                        break;
                    }
                }
#endif
                float _e844 = ring_1.w;
                if ((_e844 <= 0.0)) {
                    continue;
                }
                seen_1 = 1.0;
                wide_1 = 0.0;
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && !defined(NEMI_NEREID_RIPPLE_LOD_DISABLED)
                {
                    float _e852 = footprint_1;
                    if ((_e852 > 0.1)) {
                        float footprint_2 = footprint_1;
                        float radius_1 = ring_1.z;
                        seen_1 = (1.0 - smoothstep(1.0, 4.0, (footprint_2 / max((radius_1 + 0.5), 0.5))));
                        float _e868 = seen_1;
                        if ((_e868 <= 0.0)) {
                            continue;
                        }
                        float _e871 = footprint_1;
                        float _e872 = footprint_1;
                        wide_1 = (_e871 * smoothstep(0.1, 0.35, _e872));
                    }
                }
#endif
                vec4 _e878 = ring_1;
                vec2 delta_1 = (place_1.xz - _e878.xy);
                far_1 = length(delta_1);
                float _e883 = far_1;
                way_1 = (delta_1 / vec2(max(_e883, 0.001)));
                part_1 = 1.0;
                float _e892 = shape_1.w;
                if ((_e892 > 0.5)) {
                    vec4 _e895 = shape_1;
                    vec2 heading_1 = normalize(_e895.xy);
                    vec2 side_1 = vec2(-(heading_1.y), heading_1.x);
                    float along_var_1 = dot(delta_1, heading_1);
                    float across_1 = dot(delta_1, side_1);
                    float _e905 = shape_1.z;
                    float narrow_1 = max(_e905, 1.0);
                    float _e908 = wide_1;
                    wide_1 = (_e908 * narrow_1);
                    far_1 = length(vec2((along_var_1 * 0.75), (across_1 * narrow_1)));
                    float _e922 = far_1;
                    way_1 = (((heading_1 * (along_var_1 * 0.5625)) + (side_1 * ((across_1 * narrow_1) * narrow_1))) / vec2(max(_e922, 0.001)));
                    float _e929 = ring_1.z;
                    part_1 = smoothstep(-0.1, 0.55, (-(along_var_1) / max(_e929, 0.001)));
                }
                float _e936 = far_1;
                float _e938 = ring_1.z;
                float off_1 = (_e936 - _e938);
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && !defined(NEMI_NEREID_RIPPLE_LOD_DISABLED)
                {
                    float _e941 = wide_1;
                    if ((_e941 > 0.0)) {
                        float _e944 = wide_1;
                        float footprint_3 = min(_e944, 4096.0);
                        float seen_2 = seen_1;
                        float wider_1 = (1.0 + ((footprint_3 * footprint_3) / 3.0));
                        float high_1 = ((seen_2 / sqrt(wider_1)) * exp((((-2.0 * off_1) * off_1) / wider_1)));
                        float _e963 = part_1;
                        vec2 high_2 = (vec2(high_1, (high_1 / wider_1)) * _e963);
                        vec2 _e965 = slope_var_1;
                        vec2 _e966 = way_1;
                        float _e973 = ring_1.w;
                        slope_var_1 = (_e965 + (_e966 * (((-(off_1) * 4.0) * high_2.y) * _e973)));
                        float _e977 = foam_2;
                        float _e980 = ring_1.w;
                        foam_2 = (_e977 + ((high_2.x * _e980) * 0.42));
                        continue;
                    }
                }
#endif
                float _e990 = part_1;
                float high_3 = (exp(((-(off_1) * off_1) * 2.0)) * _e990);
                vec2 _e992 = slope_var_1;
                vec2 _e993 = way_1;
                float _e999 = ring_1.w;
                slope_var_1 = (_e992 + (_e993 * (((-(off_1) * 4.0) * high_3) * _e999)));
                float _e1003 = foam_2;
                float _e1005 = ring_1.w;
                foam_2 = (_e1003 + ((high_3 * _e1005) * 0.42));
            }
        }
        vec3 _e1013 = n_1;
        float _e1015 = slope_var_1.x;
)"
R"(        float _e1018 = slope_var_1.y;
        n_1 = normalize((_e1013 + vec3(-(_e1015), 0.0, -(_e1018))));
        vec3 _e1024 = base_1;
        float _e1029 = foam_2;
        base_1 = mix(_e1024, vec3(0.82, 0.92, 0.94), clamp(_e1029, 0.0, 0.65));
    }
    vec3 sun_way_1 = normalize(frame_1.sun.xyz);
    vec3 eye_1 = normalize(to_eye_1);
    vec3 _e1038 = n_1;
    float facing_1 = max(dot(_e1038, sun_way_1), 0.0);
    vec3 _e1042 = n_1;
    S10_SunPlace _e1044 = sun_place(frame_1, place_1, _e1042, false);
    if (((facing_1 > 0.0) && (look_1.z >= 0.5))) {
#if defined(NEMI_VULKAN) || defined(__METAL_VERSION__)
        {
            vec3 _e1057 = n_1;
            vec2 _e1058 = pixel_1;
            float _e1061 = whole_sun_light(frame_1, tex0, tex24, _e1044, place_1, _e1057, _e1058, 0.0, false);
            lit_1 = _e1061;
        }
#else
        {
            vec2 _e1064 = pixel_1;
            float _e1067 = sun_light(frame_1, tex0, _e1044, _e1064, 0.0, false);
            lit_1 = _e1067;
        }
#endif
#if defined(NEMI_SUN_PAGES)
        {
#if defined(NEMI_SUN_PAGES) && defined(NEMI_SUN_PAGES_SPLIT)
            {
                vec3 _e1071 = n_1;
                float _e1072 = lit_1;
                float _e1078 = page_light(view_1.pages, frame_1, place_1, _e1071, _e1072, tex25, tex26, true, tex27, tex28);
                lit_1 = _e1078;
            }
#else
            {
                vec3 _e1080 = n_1;
                float _e1081 = lit_1;
                float _e1087 = page_light(view_1.pages, frame_1, place_1, _e1080, _e1081, tex25, tex26, false, tex25, tex26);
                lit_1 = _e1087;
            }
#endif
        }
#endif
#if !(defined(NEMI_MOBILE_SINGLE_COMPARE))
        {
            float _e1090 = lit_1;
            float _e1093 = hill_shadow(frame_1, tex3, place_1);
            lit_1 = min(_e1090, _e1093);
        }
#endif
    }
    float _e1095 = lit_1;
    float _e1096 = cloud_shade_buf20_(place_1);
    lit_1 = (_e1095 * _e1096);
    vec3 _e1100 = decode(frame_1.sun_colour.xyz);
    vec3 sun_1 = (_e1100 * frame_1.sun.w);
#if defined(NEMI_PAGE_LAMPS)
    {
        vec3 _e1111 = n_1;
        vec3 _e1117 = simple_light_buf19_(place_1, _e1111, eye_1, look_1.y, tex29, tex30, tex31);
        vec3 _e1118 = n_1;
        float _e1119 = room_open_buf12_(place_1, _e1118);
        near_1 = vec4(_e1117, _e1119);
    }
#endif
#if !(defined(NEMI_PAGE_LAMPS))
    {
#if defined(NEMI_NEREID_MOBILE_LITE)
        {
            vec3 _e1126 = n_1;
            vec3 _e1128 = lamp_light_simple_light_buf11_(tex1, place_1, _e1126, eye_1, look_1.y);
            near_1 = vec4(_e1128, 1.0);
        }
#else
        {
            vec3 _e1133 = n_1;
            vec4 _e1135 = simple_light_and_sky_buf13_(tex1, place_1, _e1133, eye_1, look_1.y);
            near_1 = _e1135;
        }
#endif
    }
#endif
    vec3 _e1138 = decode(frame_1.ground.xyz);
    vec3 _e1141 = decode(frame_1.sky.xyz);
    float _e1143 = n_1.y;
    float _e1150 = near_1.w;
    vec3 around_1 = (mix(_e1138, _e1141, ((_e1143 * 0.5) + 0.5)) * _e1150);
    vec3 _e1152 = n_1;
    float shiny_1 = max(dot(_e1152, normalize((sun_way_1 + eye_1))), 0.0);
    shine_1 = (pow(shiny_1, 40.0) * look_1.y);
    if (((look_1.y >= 0.85) && (place_1.y >= 0.04))) {
        shine_1 = (pow(shiny_1, 180.0) * 0.04);
    }
    if (is_open_1) {
        shine_1 = ((pow(shiny_1, 260.0) * 1.4) + (pow(shiny_1, 30.0) * 0.06));
    }
    vec3 _e1183 = n_1;
    float edge_1 = (1.0 - max(dot(_e1183, eye_1), 0.0));
    float rim_1 = (pow(edge_1, 3.0) * 0.25);
    vec3 _e1193 = base_1;
    float _e1195 = lit_1;
    float _e1199 = shine_1;
    float _e1201 = lit_1;
    vec3 _e1205 = base_1;
    c_1 = (((_e1193 * (around_1 + ((sun_1 * facing_1) * _e1195))) + ((sun_1 * _e1199) * _e1201)) + ((around_1 * rim_1) * _e1205));
    vec3 _e1209 = c_1;
    vec3 _e1210 = base_1;
    vec4 _e1211 = near_1;
    c_1 = (_e1209 + (_e1210 * _e1211.xyz));
    vec3 _e1215 = c_1;
    vec3 _e1216 = base_1;
    vec3 _e1222 = base_1;
    float _e1226 = night_glow_buf2_();
    c_1 = (mix(_e1215, _e1216, clamp(look_1.x, 0.0, 1.0)) + (_e1222 * ((is_water_1 ? 0.0 : look_1.w) * (1.0 + _e1226))));
    vec3 colour_1 = c_1;
    vec3 _e1235 = decode(frame_1.fog.xyz);
    float density_1 = frame_1.fog.w;
    c_1 = mix(colour_1, _e1235, (1.0 - exp((-(distance_1) * density_1))));
    vec3 _e1244 = c_1;
    vec3 _e1249 = tone(_e1244, (frame_1.sky.w > 0.5));
    c_1 = _e1249;
    vec3 _e1250 = c_1;
    vec3 _e1251 = encode(_e1250);
    shown_1 = _e1251;
    if (((look_1.y >= 0.85) && (look_1.x >= -1.5))) {
        if (is_water_1) {
            vec2 _e1264 = pixel_1;
            vec3 _e1265 = shown_1;
            vec3 _e1266 = n_1;
            vec3 _e1267 = sea_mirrored_buf1_(tex2, tex7, _e1264, _e1265, _e1266, eye_1);
            shown_1 = _e1267;
        } else {
            vec2 _e1270 = pixel_1;
            vec3 _e1271 = shown_1;
            vec3 _e1272 = n_1;
            vec3 _e1276 = mirrored_buf0_(tex2, _e1270, _e1271, place_1, _e1272, eye_1, (place_1.y < 0.04));
            shown_1 = _e1276;
        }
    }
#if !(defined(NEMI_MOBILE_SINGLE_COMPARE))
    {
        if ((((look_1.y >= 0.85) && ((place_1.y >= 0.04) || is_water_1)) && (frame_1.view.w > 0.5))) {
            vec4 clouds_2 = u2[2];
            vec3 _e1295 = n_1;
            up_1 = _e1295;
            if (!(is_water_1)) {
                vec3 _e1298 = n_1;
                up_1 = normalize((_e1298 + (vec3(sin(((place_1.z * 3.0) + (clouds_2.x * 11.0))), 0.0, sin(((place_1.x * 2.6) - (clouds_2.y * 9.0)))) * 0.02)));
            }
            vec3 _e1325 = up_1;
            S8_Hit _e1328 = reflected(frame_1, tex4, tex5, place_1, _e1325, eye_1, 0.0, true);
            float share_1 = (((place_1.y < 0.04) ? 0.12 : 0.08) + (0.45 * pow(edge_1, 3.0)));
            vec3 _e1340 = shown_1;
            shown_1 = mix(_e1340, mix(_e1251, _e1328.colour, share_1), _e1328.sure);
        }
    }
#endif
    if ((is_water_1 && (frame_1.view.w > 0.0))) {
        float _e1368 = u0.colour.x;
        float _e1375 = u0.colour.y;
        float _e1382 = u0.colour.z;
        local_1 = ((((look_1.w > 0.001) || (_e1368 > 0.001)) || (_e1375 > 0.001)) || (_e1382 > 0.001));
    } else {
        local_1 = false;
    }
    bool _e1387 = local_1;
    if (_e1387) {
        vec4 clip_1 = (frame_1.view_projection * vec4(place_1, 1.0));
        if ((clip_1.w > 0.0)) {
            vec2 screen_1 = (((clip_1.xy / vec2(clip_1.w)) * 0.5) + vec2(0.5));
            if ((look_1.x > -2.5)) {
                bool _e1418 = within(screen_1, 0.001, 0.999);
                local_2 = _e1418;
            } else {
                local_2 = false;
            }
            bool _e1420 = local_2;
            if (_e1420) {
                vec2 _e1423 = picture_uv(frame_1, screen_1);
                vec4 _e1425 = textureLod(tex5, vec2(_e1423), 0.0);
                kept_depth_1 = _e1425.x;
                has_kept_1 = true;
                float _e1428 = kept_depth_1;
                if ((_e1428 < 0.9999)) {
                    float _e1431 = kept_depth_1;
                    vec3 _e1432 = place_at(frame_1, screen_1, _e1431);
                    kept_place_1 = _e1432;
                    float _e1435 = kept_place_1.y;
                    depth_1 = (place_1.y - _e1435);
                    float _e1438 = depth_1;
                    shown_depth_1 = _e1438;
                    float _e1439 = depth_1;
                    shore_1 = smoothstep(0.0, 0.035, _e1439);
                    float _e1446 = u0.colour.y;
                    float _e1449 = depth_1;
                    float _e1453 = depth_1;
                    if ((((_e1446 > 0.001) && (_e1449 > 0.0)) && (_e1453 < 1000.0))) {
                        float _e1460 = u0.colour.y;
                        float _e1461 = depth_1;
                        contact_1 = (1.0 - smoothstep(0.0, _e1460, _e1461));
#if !(defined(NEMI_NEREID_MOBILE_LITE))
                        {
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD)
                            {
                                float _e1471 = footprint_1;
                                tail_weight_1 = (1.0 - smoothstep(0.4, 1.6, _e1471));
                            }
#endif
                            float _e1477 = tail_weight_1;
                            if ((_e1477 > 0.0)) {
                                float _e1480 = contact_1;
                                vec3 _e1484 = flow_1;
                                float _e1486 = footprint_1;
                                float _e1487 = tail_foam(frame_1, tex5, place_1, corner_1.n, _e1484.xy, flow_detail_1, _e1486);
                                float _e1488 = tail_weight_1;
                                contact_1 = max(_e1480, (_e1487 * _e1488));
                            }
                        }
#endif
                    }
                }
            }
            bent_1 = screen_1;
            float _e1492 = bend_weight_1;
            if ((_e1492 > 0.0)) {
                vec3 _e1495 = n_1;
                float _e1501 = bend_weight_1;
                bent_1 = (screen_1 + (_e1495.xz * (((0.009 * look_1.w) * cover_1) * _e1501)));
            }
            vec2 _e1505 = bent_1;
            bool _e1508 = within(_e1505, 0.005, 0.995);
            if (_e1508) {
                vec2 _e1509 = bent_1;
                vec2 _e1510 = picture_uv(frame_1, _e1509);
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD)
                {
                    float _e1516 = bend_weight_1;
                    bool _e1519 = has_kept_1;
                    keeps_place_1 = ((_e1516 == 0.0) && _e1519);
                    bool _e1521 = keeps_place_1;
                    keeps_1 = _e1521;
                }
#endif
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && !defined(NEMI_NEREID_REFRACTION_REUSE_DISABLED)
                {
                    bool _e1523 = keeps_place_1;
                    bool _e1525 = has_kept_1;
                    float _e1527 = bend_weight_1;
                    float _e1531 = bend_weight_1;
                    if ((((!(_e1523) && _e1525) && (_e1527 > 0.0)) && (_e1531 < 1.0))) {
                        ivec2 all_1 = ivec2(uvec2(textureSize(tex5, 0).xy));
                        if (((((all_1.x > 0) && (all_1.y > 0)) && (all_1.x <= 8192)) && (all_1.y <= 8192))) {
                            vec2 _e1553 = picture_uv(frame_1, screen_1);
                            vec2 a_1 = (_e1553 * vec2(vec2(all_1)));
                            vec2 b_1 = (_e1510 * vec2(vec2(all_1)));
                            vec2 ta_1 = floor(a_1);
                            vec2 tb_1 = floor(b_1);
                            if (((ta_1.x == tb_1.x) && (ta_1.y == tb_1.y))) {
                                bool _e1574 = within(fract(a_1), 0.0625, 0.9375);
                                local_3 = _e1574;
                            } else {
                                local_3 = false;
                            }
                            bool _e1576 = local_3;
                            if (_e1576) {
                                bool _e1582 = within(fract(b_1), 0.0625, 0.9375);
                                local_4 = _e1582;
                            } else {
                                local_4 = false;
                            }
                            bool _e1584 = local_4;
                            keeps_1 = _e1584;
                        }
                    }
                }
#endif
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && defined(NEMI_NEREID_REFRACTION_REUSE_PROBE)
                {
                    bool _e1586 = keeps_place_1;
                    if (_e1586) {
                        vec4 _e1592 = owner_1;
                        Drawn _e1593 = finished(vec4(0.0, 0.0, 1.0, 1.0), _e1592);
                        _fs2p_location0 = _e1593.colour;
#if defined(NEMI_TILE)
)"
R"(                        _fs2p_location1 = _e1593.tile;
#endif
                        return;
                    }
                    bool _e1594 = keeps_1;
                    if (_e1594) {
                        vec4 _e1600 = owner_1;
                        Drawn _e1601 = finished(vec4(0.0, 1.0, 0.0, 1.0), _e1600);
                        _fs2p_location0 = _e1601.colour;
#if defined(NEMI_TILE)
                        _fs2p_location1 = _e1601.tile;
#endif
                        return;
                    }
                    vec4 _e1607 = owner_1;
                    Drawn _e1608 = finished(vec4(1.0, 0.0, 0.0, 1.0), _e1607);
                    _fs2p_location0 = _e1608.colour;
#if defined(NEMI_TILE)
                    _fs2p_location1 = _e1608.tile;
#endif
                    return;
                }
#endif
                float _e1609 = kept_depth_1;
                depth_2 = _e1609;
                bool _e1611 = keeps_1;
                if (!(_e1611)) {
                    vec4 _e1616 = textureLod(tex5, vec2(_e1510), 0.0);
                    depth_2 = _e1616.x;
                }
                float _e1618 = depth_2;
                if ((_e1618 < 0.9999)) {
                    vec3 _e1621 = kept_place_1;
                    ground_1 = _e1621;
                    bool _e1623 = keeps_place_1;
                    if (!(_e1623)) {
                        vec2 _e1625 = bent_1;
                        float _e1626 = depth_2;
                        vec3 _e1627 = place_at(frame_1, _e1625, _e1626);
                        ground_1 = _e1627;
                    }
                    float _e1630 = ground_1.y;
                    float thick_1 = (place_1.y - _e1630);
                    if (((thick_1 > 0.02) && (thick_1 < 1000.0))) {
                        vec3 _e1637 = ground_1;
                        float _e1645 = u0.colour.x;
                        float through_1 = exp(((-((thick_1 + length((place_1 - _e1637)))) * _e1645) * cover_1));
                        shown_clearness_1 = through_1;
                        vec4 _e1652 = textureLod(tex4, vec2(_e1510), 0.0);
                        vec3 _e1655 = base_1;
                        vec3 _e1656 = encode(_e1655);
                        float _e1663 = u0.colour.z;
                        vec3 under_1 = ((_e1652.xyz * through_1) + ((_e1656 * (1.0 - through_1)) * _e1663));
                        float mirror_1 = (((0.02 + (0.98 * pow(edge_1, 5.0))) * clamp(look_1.y, 0.0, 1.0)) * cover_1);
                        float _e1678 = depth_2;
                        clear_1 = (1.0 - smoothstep(0.99965, 0.9999, _e1678));
                        vec3 _e1684 = shown_1;
                        float _e1685 = clear_1;
                        shown_1 = mix(_e1684, under_1, (_e1685 * (1.0 - mirror_1)));
                    }
                }
            }
        }
    }
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && defined(NEMI_NEREID_REFRACTION_REUSE_PROBE)
    {
        vec4 _e1696 = owner_1;
        Drawn _e1697 = finished(vec4(0.0, 0.0, 0.0, 1.0), _e1696);
        _fs2p_location0 = _e1697.colour;
#if defined(NEMI_TILE)
        _fs2p_location1 = _e1697.tile;
#endif
        return;
    }
#endif
    float _e1698 = contact_1;
    if ((_e1698 > 0.0)) {
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD)
        {
            float _e1704 = footprint_1;
            weight_1 = (1.0 - smoothstep(0.35, 1.1, _e1704));
        }
#endif
        float _e1712 = weight_1;
        if ((_e1712 > 0.0)) {
            float _e1715 = broken(moved_1);
            breaks_1 = _e1715;
            if (starts_again_1) {
                float _e1716 = breaks_1;
                float _e1717 = broken(moved_2);
                breaks_1 = mix(_e1716, _e1717, blend_1);
            }
            float _e1719 = weight_1;
            if ((_e1719 < 1.0)) {
                float _e1722 = breaks_1;
                float _e1723 = weight_1;
                breaks_1 = mix(0.65, _e1722, _e1723);
            }
        }
        vec3 _e1726 = shown_1;
        float _e1731 = contact_1;
        float _e1732 = breaks_1;
        shown_1 = mix(_e1726, vec3(0.82, 0.91, 0.92), clamp((((_e1731 * _e1732) * 0.72) * cover_1), 0.0, 0.72));
    }
    float _e1742 = clear_1;
    float _e1745 = shore_1;
    float whole_1 = (mix(paint_1.w, 1.0, _e1742) * _e1745);
#if defined(NEMI_NEREID_SHOW_DEPTH)
    {
        if (is_water_1) {
            float _e1748 = shown_depth_1;
            if ((_e1748 < -99999.0)) {
                vec4 _e1756 = owner_1;
                Drawn _e1757 = finished(vec4(0.0, 0.0, 1.0, 1.0), _e1756);
                _fs2p_location0 = _e1757.colour;
#if defined(NEMI_TILE)
                _fs2p_location1 = _e1757.tile;
#endif
                return;
            }
            float _e1758 = shown_depth_1;
            float _e1764 = shown_depth_1;
            vec4 _e1773 = owner_1;
            Drawn _e1774 = finished(vec4(clamp((_e1758 * 0.25), 0.0, 1.0), ((_e1764 < 0.0) ? 1.0 : 0.0), 0.0, 1.0), _e1773);
            _fs2p_location0 = _e1774.colour;
#if defined(NEMI_TILE)
            _fs2p_location1 = _e1774.tile;
#endif
            return;
        }
    }
#endif
#if defined(NEMI_NEREID_SHOW_TRANSMISSION)
    {
        if (is_water_1) {
            float _e1776 = shown_clearness_1;
            if ((_e1776 < 0.0)) {
                vec4 _e1784 = owner_1;
                Drawn _e1785 = finished(vec4(0.0, 0.0, 1.0, 1.0), _e1784);
                _fs2p_location0 = _e1785.colour;
#if defined(NEMI_TILE)
                _fs2p_location1 = _e1785.tile;
#endif
                return;
            }
            float _e1786 = shown_clearness_1;
            vec4 _e1790 = owner_1;
            Drawn _e1791 = finished(vec4(vec3(_e1786), 1.0), _e1790);
            _fs2p_location0 = _e1791.colour;
#if defined(NEMI_TILE)
            _fs2p_location1 = _e1791.tile;
#endif
            return;
        }
    }
#endif
#if defined(NEMI_NEREID_SHOW_COVERAGE)
    {
        if (is_water_1) {
            vec4 _e1796 = owner_1;
            Drawn _e1797 = finished(vec4(vec3(whole_1), 1.0), _e1796);
            _fs2p_location0 = _e1797.colour;
#if defined(NEMI_TILE)
            _fs2p_location1 = _e1797.tile;
#endif
            return;
        }
    }
#endif
    float _e1798 = clear_1;
    if ((_e1798 > 0.0)) {
        vec3 _e1803 = decode(frame_1.fog.xyz);
        vec3 _e1808 = tone(_e1803, (frame_1.sky.w > 0.5));
        vec3 _e1809 = encode(_e1808);
        vec3 _e1810 = shown_1;
        float _e1818 = clear_1;
        shown_1 = mix(_e1810, _e1809, ((1.0 - exp((-(distance_1) * frame_1.fog.w))) * _e1818));
    }
    vec3 _e1821 = shown_1;
    vec4 _e1823 = owner_1;
    Drawn _e1824 = finished(vec4(_e1821, whole_1), _e1823);
    _fs2p_location0 = _e1824.colour;
#if defined(NEMI_TILE)
    _fs2p_location1 = _e1824.tile;
#endif
    return;
}

)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if !defined(NEMI_SUN_PAGES)
#define PLACE_31 27
#else
#define PLACE_31 31
#endif
#if !defined(NEMI_SUN_PAGES)
#define PLACE_30 26
#else
#define PLACE_30 30
#endif
#if !defined(NEMI_SUN_PAGES)
#define PLACE_29 25
#else
#define PLACE_29 29
#endif
struct Thing {
    float4x4 model;
    float4 colour;
    float4 look;
#if defined(NEMI_NEREID_RIPPLE_ATLAS)
    float4 ring_rows;
#endif
#if !defined(NEMI_NEREID_RIPPLE_ATLAS)
    float4 rings[16];
#endif
#if !defined(NEMI_NEREID_RIPPLE_ATLAS)
    float4 ring_shapes[16];
#endif
    float4 wind;
    float4 flow;
    float4 foam;
    float4 flow_field;
};

struct S7_Frame {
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

struct S9_Pages {
    float4 right;
    float4 up;
    float4 sun;
    float4 range;
    float4 source;
    float4 layout;
    float4x4 near_levels;
    float4x4 far_levels;
};

struct View {
    S7_Frame frame;
#if defined(NEMI_SUN_PAGES)
    float4x4 probes_a;
#endif
#if defined(NEMI_SUN_PAGES)
    float4x4 probes_b;
#endif
#if defined(NEMI_SUN_PAGES)
    float4x4 probes_c;
#endif
#if defined(NEMI_SUN_PAGES)
    float4x4 probes_d;
#endif
#if defined(NEMI_SUN_PAGES)
    float4x4 probes_e;
#endif
#if defined(NEMI_SUN_PAGES)
    float4x4 probes_f;
#endif
#if defined(NEMI_SUN_PAGES)
    float4 probes_g;
#endif
#if defined(NEMI_SUN_PAGES)
    S9_Pages pages;
#endif
};

struct Tile {
    float4 crop;
    float4 screen;
    float4 owner;
};

struct Corner {
    float4 position [[position]];
    float3 n [[user(locn0)]];
    float3 place [[user(locn1)]];
    float4 paint [[user(locn2)]];
};

struct Drawn {
    float4 colour [[color(0)]];
#if defined(NEMI_TILE)
    float4 tile [[color(1)]];
#endif
};

struct S10_SunPlace {
    float2 uv;
    float depth;
    bool outside;
    float2 slope;
    float footprint;
};

struct S12_Seen {
    float2 uv;
    float depth;
};

struct S6_Lamp {
    float3 way;
    float3 light;
    float facing;
};

struct S3_Shadow {
    int offset;
    int side;
    int2 texel;
    int resolution;
    float3 way;
    float3 n;
    float distance_;
    float bias_;
};

struct S3_GridLamp {
    float3 light;
    float3 way;
    float facing;
    float shines;
};

struct S3_Lit {
    float3 diffuse;
    float3 shine;
    float open;
};

struct S3_Near {
    float3 way;
    float fade;
    float distance_;
};

struct S8_Place {
    float3 at;
    bool sky;
};

struct S8_Hit {
    float3 colour;
    float sure;
};

inline __attribute__((always_inline)) float2 on_coarser_rim(float2 p, float part) {
    if (dot(p, p) == 0.0f) {
        return p;
    }
    float turn = 0.09817477f;
    float number_var = floor(atan2(p.y, p.x) / turn);
    float odd = number_var - 2.0f * floor(number_var * 0.5f);
    float e = (number_var + odd) * turn;
    float o = (number_var + 1.0f - odd) * turn;
    float off = abs(cos(e) * p.y - sin(e) * p.x) / sin(turn);
    return p - float2(cos(o), sin(o)) * off * (1.0f - cos(turn)) * part;
}

struct lit_vertex_in {
    float3 at [[attribute(0)]];
    float3 n [[attribute(1)]];
    float4 paint [[attribute(2)]];
};

vertex Corner vs_main(lit_vertex_in in_ [[stage_in]], constant Thing& thing [[buffer(1)]], constant View& view [[buffer(2)]]
#if defined(NEMI_TILE)
    , constant Tile& tile [[buffer(8)]]
#endif
    ) {
    float3 at = in_.at;
    float3 n = in_.n;
    float4 paint = in_.paint;
    float3 own = at;
    if ((thing.look.z >= 2.0f) && (thing.look.z <= 3.0f)) {
        float2 moved = on_coarser_rim(own.xz, thing.look.z - 2.0f);
        own = float3(moved.x, own.y, moved.y);
    }
    float4 place = thing.model * float4(own, 1.0f);
    float4 position = view.frame.view_projection * place;
#if defined(NEMI_TILE)
    {
        position = float4(position.xy * tile.crop.xy + position.w * tile.crop.zw, position.zw);
    }
#endif
    return Corner{position, (thing.model * float4(n, 0.0f)).xyz, place.xyz, paint};
}

inline __attribute__((always_inline)) bool is_number(float x) {
    return abs(x) <= 3.4e38f;
}

inline __attribute__((always_inline)) float footprint_of(float2 place, float distance_) {
    float pixel = max(length(dfdx(place)), length(dfdy(place)));
    if ((!is_number(pixel)) || (!is_number(distance_))) {
        return 0.0f;
    }
    return pixel * smoothstep(24.0f, 64.0f, distance_);
}

inline __attribute__((always_inline)) Drawn finished(float4 c, float4 owner) {
    Drawn drawn = Drawn{c,
#if defined(NEMI_TILE)
float4(0.0f),
#endif
};
#if defined(NEMI_TILE)
    {
        drawn.tile = owner;
    }
#endif
#if defined(NEMI_TILE) && defined(NEMI_TILE_NATIVE)
    {
        drawn.colour = drawn.tile;
    }
#endif
    return drawn;
}

#if NEMI_HDR
inline __attribute__((always_inline)) float3 encode(float3 c) {
    {
        return max(c, float3(0.0f));
    }
}

#endif
#if !NEMI_HDR
inline __attribute__((always_inline)) float3 encode(float3 c) {
    return sqrt(c);
}

#endif
#if NEMI_HDR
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

#endif
#if !NEMI_HDR
inline __attribute__((always_inline)) float3 decode(float3 c) {
    return c * c;
}

#endif
inline __attribute__((always_inline)) float bend(float2 p) {
    return 0.65f * sin(p.x * 0.37f + sin(p.y * 0.29f)) + 0.4f * sin(p.y * 0.53f - p.x * 0.19f);
}

inline __attribute__((always_inline)) float2 wave(float2 p, float seconds, float bend_var, float2 way, float often, float high) {
    return way * (often * high * cos(dot(p, way) * often + seconds * sqrt(often) * 1.3f + bend_var));
}

inline __attribute__((always_inline)) float random_slope(float2 p) {
    return fract(sin(dot(p, float2(127.1f, 311.7f))) * 43758.5f);
}

inline __attribute__((always_inline)) float2 noise_slope(float2 p, float seconds, bool bent) {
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

inline __attribute__((always_inline)) float2 slope(float2 p, float seconds, bool bent) {
    float by = select(0.0f, bend(p), bent);
    float2 sum = wave(p, seconds, by, float2(0.951f, 0.309f), 0.61f, 0.06f);
    sum = sum + wave(p, seconds, by, float2(-0.454f, 0.891f), 0.97f, 0.045f);
    sum = sum + wave(p, seconds, by, float2(0.588f, -0.809f), 1.63f, 0.036f);
    sum = sum + wave(p, seconds, by, float2(-0.978f, -0.208f), 2.71f, 0.026f);
    sum = sum + wave(p, seconds, by, float2(0.139f, 0.99f), 4.37f, 0.018f);
    sum = sum + wave(p, seconds, by, float2(0.743f, 0.669f), 6.91f, 0.012f);
    return sum + noise_slope(p, seconds, bent) * 0.09f;
}

inline __attribute__((always_inline)) float2 seen_wave(float2 p, float seconds, float by, float2 way, float often, float high, float footprint) {
    float weight = 1.0f - smoothstep(0.7f, 2.4f, often * footprint);
    if (weight <= 0.0f) {
        return float2(0.0f);
    }
    return wave(p, seconds, by, way, often, high) * weight;
}

inline __attribute__((always_inline)) float2 seen_slope(float2 p, float seconds, bool bent, float footprint) {
    if (footprint <= 0.1f) {
        return slope(p, seconds, bent);
    }
    float2 sum = float2(0.0f);
    if (footprint < 4.0f) {
        float by = select(0.0f, bend(p), bent);
        sum = sum + seen_wave(p, seconds, by, float2(0.951f, 0.309f), 0.61f, 0.06f, footprint);
        sum = sum + seen_wave(p, seconds, by, float2(-0.454f, 0.891f), 0.97f, 0.045f, footprint);
        sum = sum + seen_wave(p, seconds, by, float2(0.588f, -0.809f), 1.63f, 0.036f, footprint);
        sum = sum + seen_wave(p, seconds, by, float2(-0.978f, -0.208f), 2.71f, 0.026f, footprint);
        sum = sum + seen_wave(p, seconds, by, float2(0.139f, 0.99f), 4.37f, 0.018f, footprint);
        sum = sum + seen_wave(p, seconds, by, float2(0.743f, 0.669f), 6.91f, 0.012f, footprint);
    }
    float weight = 1.0f - smoothstep(0.35f, 1.1f, footprint);
    if (weight > 0.0f) {
        sum = sum + noise_slope(p, seconds, bent) * (0.09f * weight);
    }
    return sum;
}

inline __attribute__((always_inline)) float patches(float2 p, float seconds) {
    float2 m = p * 0.021f + float2(seconds * 0.004f, 0.0f);
    return 0.5f + 0.5f * sin(m.x * 2.3f + sin(m.y * 1.7f) * 2.1f) * sin(m.y * 1.9f + sin(m.x * 1.3f) * 1.7f);
}

inline __attribute__((always_inline)) float foam_weight(float cells) {
    return 1.0f - smoothstep(0.35f, 1.1f, cells);
}

inline __attribute__((always_inline)) float4 foam_weights(float cells) {
    return float4(foam_weight(cells * 0.23f), foam_weight(cells), foam_weight(cells * 1.855f), foam_weight(cells * 3.36f));
}

inline __attribute__((always_inline)) float random(float2 p) {
    return fract(sin(dot(p, float2(127.1f, 311.7f))) * 43758.547f);
}

inline __attribute__((always_inline)) float noise(float2 p) {
    float2 i = floor(p);
    float2 f = fract(p);
    float2 s = f * f * (3.0f - 2.0f * f);
    return mix(mix(random(i), random(i + float2(1.0f, 0.0f)), s.x), mix(random(i + float2(0.0f, 1.0f)), random(i + float2(1.0f, 1.0f)), s.x), s.y);
}

inline __attribute__((always_inline)) float seen_noise(float2 p, float weight) {
    if (weight <= 0.0f) {
        return 0.5f;
    }
    float there = noise(p);
    if (weight < 1.0f) {
        return mix(0.5f, there, weight);
    }
    return there;
}

inline __attribute__((always_inline)) float seen_foam(float2 moved, float2 flow, float scale, float detail, float4 weights) {
    if (weights.y <= 0.0f) {
        return 0.5f;
    }
    float2 way = flow / max(length(flow), 0.001f);
    float2 q = moved * scale * 1.3f;
    float bent = seen_noise(q * 0.23f + float2(13.7f, -5.1f), weights.x);
    q = q + float2(bent * 1.8f, bent * 0.7f);
    float foam = 0.5f * (noise(q - way * 1.2f) + noise(q + way * 1.2f));
    if (weights.y < 1.0f) {
        foam = mix(0.5f, foam, weights.y);
    }
    if (detail > 0.5f) {
        foam = foam * 0.65f + 0.35f * seen_noise(float2(q.x * 1.73f - q.y * 0.67f, q.x * 0.67f + q.y * 1.73f) + 17.3f, weights.z);
    }
    if (detail > 1.5f) {
        foam = foam * 0.8f + 0.2f * seen_noise(float2(q.x * 3.11f + q.y * 1.27f, (-q.x) * 1.27f + q.y * 3.11f) - 9.2f, weights.w);
    }
    return foam;
}

inline __attribute__((always_inline)) float foam_mean(float detail) {
    if (detail > 1.5f) {
        return 0.16f;
    }
    if (detail > 0.5f) {
        return 0.18f;
    }
    return 0.22f;
}

inline __attribute__((always_inline)) float foam_field(float2 moved, float2 flow, float scale, float detail) {
    return seen_foam(moved, flow, scale, detail, float4(1.0f));
}

inline __attribute__((always_inline)) int2 cell(int i) {
    return int2(i % 256, i / 256);
}

inline __attribute__((always_inline)) float ring_seen(float footprint, float radius) {
    return 1.0f - smoothstep(1.0f, 4.0f, footprint / max(radius + 0.5f, 0.5f));
}

inline __attribute__((always_inline)) float2 wide_ring(float off, float footprint, float seen) {
    float wider = 1.0f + footprint * footprint / 3.0f;
)"
R"(    float high = seen / sqrt(wider) * exp((-2.0f) * off * off / wider);
    return float2(high, high / wider);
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

inline __attribute__((always_inline)) float2 plane_slope(S7_Frame frame, float3 n) {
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

inline __attribute__((always_inline)) float depth_in_metre(S7_Frame frame) {
    return length(third_row(frame.sun_projection)) * frame.shadow.y;
}

inline __attribute__((always_inline)) float uv_in_metre(S7_Frame frame) {
    return 0.5f * length(first_row(frame.sun_projection));
}

inline __attribute__((always_inline)) S10_SunPlace sun_place(S7_Frame frame, float3 place, float3 n, bool flat) {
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
    S10_SunPlace simple = S10_SunPlace{p.xy, p.z, outside, float2(0.0f), 1.0f};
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
    return S10_SunPlace{p.xy, p.z, outside, slope_var, max(length(dx), length(dy))};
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
    } else {
        if (two < 8) {
            row = float4x4(float4(0.977f, -0.108f, 0.063f, -0.233f), float4(0.346f, -0.894f, -0.272f, 0.416f), float4(-0.025f, 0.919f, -0.389f, -0.144f), float4(0.733f, -0.627f, 0.282f, 0.512f))[two - 4];
        } else {
            row = float4x4(float4(-0.9f, 0.16f, 0.88f, 0.25f), float4(-0.48f, -0.86f, 0.49f, 0.86f), float4(-0.08f, -0.98f, 0.97f, -0.36f), float4(-0.96f, -0.36f, 0.41f, -0.73f))[two - 8];
        }
    }
    return select(row.xy, row.zw, (i % 2) == 1);
}

inline __attribute__((always_inline)) float2 before_surface(texture2d<float> sun_map, float2 uv, float depth, float2 slope_var) {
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

inline __attribute__((always_inline)) float plane_compare(texture2d<float> sun_map, float2 uv, float depth, float2 slope_var) {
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

inline __attribute__((always_inline)) float sun_light(S7_Frame frame, texture2d<float> sun_map, S10_SunPlace at, float2 pixel, float soft, bool flat) {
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

inline __attribute__((always_inline)) float far_depth(texture2d<float> far_sun_map, int2 all_, float2 uv) {
    return far_sun_map.read(uint2(clamp(int2(int2(floor(uv * float2(float2(all_))))), int2(0), all_ - 1))).x;
}

inline __attribute__((always_inline)) float far_compare(texture2d<float> far_sun_map, int2 all_, float2 uv, float depth) {
    float2 p = uv * float2(float2(all_)) - 0.5f;
    float2 f = fract(p);
    float2 base = (floor(p) + 0.5f) / float2(float2(all_));
    float2 t = 1.0f / float2(float2(all_));
    return mix(mix(step(depth, far_depth(far_sun_map, all_, base)), step(depth, far_depth(far_sun_map, all_, base + float2(t.x, 0.0f))), f.x), mix(step(depth, far_depth(far_sun_map, all_, base + float2(0.0f, t.y))), step(depth, far_depth(far_sun_map, all_, base + t)), f.x), f.y);
}

inline __attribute__((always_inline)) float from_middle(float2 uv) {
    return max(abs(uv.x - 0.5f), abs(uv.y - 0.5f)) * 2.0f;
}

inline __attribute__((always_inline)) float far_sun_light(S7_Frame frame, texture2d<float> far_sun_map, float3 place, float3 n) {
    if (frame.far_sun.x < 0.5f) {
        return 1.0f;
    }
    float back = 1.0f - clamp(dot(n, normalize(frame.sun.xyz)), 0.0f, 1.0f);
)"
R"(    float3 p = map_place(frame.far_sun_projection, frame.shadow, place + n * frame.far_sun.w * (0.35f + back));
    float depth = p.z - frame.far_sun.y;
    if (is_outside(float3(p.xy, depth))) {
        return 1.0f;
    }
    int2 all_ = int2(int(far_sun_map.get_width()), int(far_sun_map.get_height()));
    float lit = float(0.0f);
    for (int i = 0, i_end7 = 8; i < i_end7; i++) {
        lit += far_compare(far_sun_map, all_, p.xy + disk(i) * frame.far_sun.z, depth);
    }
    return mix(lit * 0.125f, 1.0f, smoothstep(0.85f, 1.0f, from_middle(p.xy)));
}

inline __attribute__((always_inline)) float whole_sun_light(S7_Frame frame, texture2d<float> sun_map, texture2d<float> far_sun_map, S10_SunPlace at, float3 place, float3 n, float2 pixel, float soft, bool flat) {
    float near = sun_light(frame, sun_map, at, pixel, soft, flat);
    if (frame.far_sun.x < 0.5f) {
        return near;
    }
    if ((frame.quality.y >= 0.5f) && at.outside) {
        return far_sun_light(frame, far_sun_map, place, n);
    }
    if (frame.quality.y < 0.5f) {
        return near;
    }
    float w = smoothstep(0.9f, 1.0f, from_middle(at.uv));
    if (w > 0.0f) {
        return mix(near, far_sun_light(frame, far_sun_map, place, n), w);
    }
    return near;
}

inline __attribute__((always_inline)) bool is_finite(float x) {
    return abs(x) <= 3.4e38f;
}

inline __attribute__((always_inline)) bool are_finite(float4 v) {
    return ((is_finite(v.x) && is_finite(v.y)) && is_finite(v.z)) && is_finite(v.w);
}

inline __attribute__((always_inline)) float3 as_light(S9_Pages pages, float3 place) {
    return float3(dot(pages.right.xyz, place), dot(pages.up.xyz, place), dot(pages.sun.xyz, place));
}

inline __attribute__((always_inline)) float largest_texel(float distance_) {
    if (distance_ <= 50.0f) {
        return 0.02f;
    }
    if (distance_ <= 400.0f) {
        return 0.02f + (distance_ - 50.0f) * (0.04f / 350.0f);
    }
    return 0.06f * (distance_ / 400.0f);
}

inline __attribute__((always_inline)) float4 level_of(S9_Pages pages, int i) {
    if (i < 4) {
        return pages.near_levels[i];
    }
    return pages.far_levels[i - 4];
}

inline __attribute__((always_inline)) bool is_inside(float2 p, float edge) {
    return (((p.x >= edge) && (p.y >= edge)) && (p.x < 128.0f - edge)) && (p.y < 128.0f - edge);
}

inline __attribute__((always_inline)) int choose_level(S9_Pages pages, float2 q, float distance_, float footprint) {
    if (((!are_finite(float4(q, distance_, footprint))) || (distance_ < 0.0f)) || (footprint < 0.0f)) {
        return -1;
    }
    float wanted = min(footprint, largest_texel(distance_));
    int first = -1;
    int best = -1;
    for (int i = 0, i_end8 = 8; i < i_end8; i++) {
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

inline __attribute__((always_inline)) float2 surface_slope(S9_Pages pages, float3 n) {
    float range = pages.range.y - pages.range.x;
    float facing = dot(n, pages.sun.xyz);
    if ((abs(facing) < 1e-7f) || (range <= 0.0f)) {
        return float2(0.0f);
    }
    float2 slope_var = float2(dot(n, pages.right.xyz), dot(n, pages.up.xyz)) / facing / range;
    float steep = length(slope_var);
    if (!is_finite(steep)) {
        return float2(0.0f);
    }
    return slope_var * min(1.0f, 2.0f / range / max(steep, 1e-12f));
}

inline __attribute__((always_inline)) int page_place(S9_Pages pages, int2 page, int level_, texture2d_array<float> table) {
    float4 l = level_of(pages, level_);
    if (!is_inside(float2(float2(page)) - l.xy, 0.0f)) {
        return -1;
    }
    int4 entry = int4(int4(floor(table.read(uint2(int2(page.x & 127, page.y & 127)), uint(level_ + int(pages.sun.w))) * 255.0f + 0.5f)));
    int place = entry.x + 256 * entry.y;
    if (((entry.w < 128) || (entry.z != 0)) || (place >= int(pages.layout.z))) {
        return -1;
    }
    return place;
}

inline __attribute__((always_inline)) float stored(S9_Pages pages, int2 texel, int place, texture2d<float> picture) {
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

inline __attribute__((always_inline)) float filtered(S9_Pages pages, float2 q, float depth, float2 slope_var, int level_, texture2d<float> picture, texture2d_array<float> table, bool split, texture2d<float> moving, texture2d_array<float> moving_table) {
    if (((pages.source.w == 1.0f) != (split)) || (pages.source.w != floor(pages.source.w))) {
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
    for (int i_9 = 0; i_9 < 4; i_9++) { places[i_9] = -2; }
    int moving_places[4];
    for (int i_10 = 0; i_10 < 4; i_10++) { moving_places[i_10] = -2; }
    float sum = float(0.0f);
    float all_ = float(0.0f);
    for (int i = 0, i_end11 = 16; i < i_end11; i++) {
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
        if (split) {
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
        sum += step(depth + dot(slope_var, off * l.w), z) * a;
        all_ += a;
    }
    return select(-1.0f, sum / max(all_, 0.0001f), all_ > 0.0f);
}

inline __attribute__((always_inline)) float visible(S9_Pages pages, float3 place, float3 n, float distance_, float footprint, int tries, texture2d<float> picture, texture2d_array<float> table, bool split, texture2d<float> moving, texture2d_array<float> moving_table) {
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
    float2 slope_var = surface_slope(pages, normal);
    float back = 1.0f - clamp(dot(normal, pages.sun.xyz), 0.0f, 1.0f);
    for (int i = level_, i_end12 = min(level_ + tries, 8); i < i_end12; i++) {
        float texel = level_of(pages, i).w;
        float3 p = as_light(pages, place + normal * (texel * pages.range.z * (0.35f + back)));
        float lit = filtered(pages, p.xy, (pages.range.y - p.z) / range - 0.25f * texel / range, slope_var, i, picture, table, split, moving, moving_table);
        if (lit >= 0.0f) {
            return lit;
        }
    }
    return -1.0f;
}

inline __attribute__((always_inline)) float4 from_screen(S9_Pages pages, float4x4 from_clip, float2 uv, float depth) {
    return from_clip * float4(uv * 2.0f - 1.0f, select(2.0f * depth - 1.0f, depth, pages.source.z > 0.5f), 1.0f);
}

inline __attribute__((always_inline)) float pixel_size(S9_Pages pages, S7_Frame frame, float3 place) {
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

inline __attribute__((always_inline)) float page_light(S9_Pages pages, S7_Frame frame, float3 place, float3 n, float other, texture2d<float> picture, texture2d_array<float> table, bool split, texture2d<float> moving, texture2d_array<float> moving_table) {
    if ((frame.quality.y < 0.5f) || (pages.range.w < 0.5f)) {
        return other;
    }
    float lit = visible(pages, place, n, length(place - frame.eye.xyz), pixel_size(pages, frame, place), 3, picture, table, split, moving, moving_table);
    return select(other, lit, lit >= 0.0f);
}

inline __attribute__((always_inline)) float height(S7_Frame frame, texture2d<float> heights, sampler height_sampler, float2 place) {
    float2 uv = (place - frame.field.xy) * frame.field.zw;
    if ((((uv.x < 0.0f) || (uv.y < 0.0f)) || (uv.x > 1.0f)) || (uv.y > 1.0f)) {
        return frame.field_height.x - 10000.0f;
    }
    float4 t = heights.sample(height_sampler, uv, level(0.0f));
    return frame.field_height.x + frame.field_height.y * (t.x * 65280.0f + t.y * 255.0f) / 65535.0f;
}

inline __attribute__((always_inline)) float hill_shadow(S7_Frame frame, texture2d<float> heights, sampler height_sampler, float3 place) {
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
    for (int i = 0, i_end13 = 20; i < i_end13; i++) {
        float over = height(frame, heights, height_sampler, place.xz + way * d) - (place.y + frame.screen_rays.w + rise * d);
        dark = max(dark, over / (d * frame.field_height.w));
        if (dark >= 1.0f) {
            break;
        }
        d = d * grow;
    }
    return 1.0f - clamp(dark, 0.0f, 1.0f);
}

)"
R"(inline __attribute__((always_inline)) bool local_pages_is_finite(float3 v) {
    return max(max(abs(v.x), abs(v.y)), abs(v.z)) <= 3.4e38f;
}

inline __attribute__((always_inline)) int side_of(float3 d) {
    float3 a = abs(d);
    if ((!local_pages_is_finite(d)) || (max(max(a.x, a.y), a.z) <= 0.0f)) {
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

inline __attribute__((always_inline)) float local_pages_stored(float4 layout, int layer, int2 texel, texture2d<float> atlas, texture2d_array<float> table) {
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

inline __attribute__((always_inline)) float shine_of(float3 n, float3 way, float3 eye, float power) {
    float3 h = way + eye;
    float square = dot(h, h);
    if (square <= 1e-8f) {
        return 0.0f;
    }
    return powr(max(dot(n, h / sqrt(square)), 0.0f), power);
}

inline __attribute__((always_inline)) float4 number(texture2d<float> light_map, int width, int i) {
    return light_map.read(uint2(int2(i % width, i / width)));
}

inline __attribute__((always_inline)) float3 axis(int i) {
    return float3(select(0.0f, 1.0f, i == 0), select(0.0f, 1.0f, i == 1), select(0.0f, 1.0f, i == 2));
}

inline __attribute__((always_inline)) bool inside_grid(float3 cell_var, float3 cells) {
    return (((((cell_var.x >= 0.0f) && (cell_var.y >= 0.0f)) && (cell_var.z >= 0.0f)) && (cell_var.x < cells.x)) && (cell_var.y < cells.y)) && (cell_var.z < cells.z);
}

inline __attribute__((always_inline)) int cell_number(float3 cell_var, float3 cells) {
    return int(cell_var.x + cells.x * (cell_var.y + cells.y * cell_var.z));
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
    float plain = float(0.0f);
    float2 both = float2(0.0f);
    for (int i = 0, i_end14 = 4; i < i_end14; i++) {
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

inline __attribute__((always_inline)) int cube_place(S3_Shadow s, int3 at) {
    return s.offset + 1 + at.x * s.resolution * s.resolution + at.z * s.resolution + at.y;
}

inline __attribute__((always_inline)) float cube_lit(texture2d<float> light_map, int width, S3_Shadow s, int2 by) {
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

inline __attribute__((always_inline)) float cube_smooth(texture2d<float> light_map, int width, S3_Shadow s, int2 by, float2 f) {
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
    S3_Shadow s = S3_Shadow{offset, int(at.x), base, resolution, way, n, distance_, abs(head.y) + texel * 0.5f * (1.0f - facing)};
    if (taps <= 1) {
        return cube_smooth(light_map, width, s, int2(0), f);
    }
    float lit = float(0.0f);
    if (taps < 6) {
        for (int j = 0, j_end15 = 4; j < j_end15; j++) {
            float y = select(select(1.0f, f.y, j == 3), 1.0f - f.y, j == 0);
            for (int i = 0, i_end16 = 4; i < i_end16; i++) {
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
        for (int j = (-1), j_end17 = 3; j < j_end17; j++) {
            for (int i = (-1), i_end18 = 3; i < i_end18; i++) {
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
    for (int k = 0, k_end19 = 6; k < k_end19; k++) {
        sum = sum + float2(spline((float(k - 2) - f.x) / 1.5f), spline((float(k - 2) - f.y) / 1.5f));
    }
    for (int j = 0, j_end20 = 6; j < j_end20; j++) {
        float y = spline((float(j - 2) - f.y) / 1.5f);
        for (int i = 0, i_end21 = 6; i < i_end21; i++) {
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

inline __attribute__((always_inline)) float map_fade(float2 uv) {
    float2 edge = min(uv, 1.0f - uv);
    return clamp(min(edge.x, edge.y) * 7.0f, 0.0f, 1.0f);
}

inline __attribute__((always_inline)) float3 fogged(float3 colour, float3 fog, float density, float distance_) {
    return mix(colour, fog, 1.0f - exp((-distance_) * density));
}

#if NEMI_HDR
inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    {
        return max(c, float3(0.0f));
    }
}

#endif
#if !NEMI_HDR
inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    if (map) {
        return clamp(c * (2.51f * c + 0.03f) / (c * (2.43f * c + 0.59f) + 0.14f), float3(0.0f), float3(1.0f));
    }
    return clamp(c, float3(0.0f), float3(1.0f));
}

#endif
inline __attribute__((always_inline)) float along(float long_, float t, float k0, float k1) {
    return long_ * t * k1 / max(mix(k0, k1, t), 1e-8f);
}

inline __attribute__((always_inline)) float2 picture_uv(S7_Frame frame, float2 uv) {
    return float2(uv.x, select(uv.y, 1.0f - uv.y, frame.shadow.x > 0.5f));
}

inline __attribute__((always_inline)) float3 place_at(S7_Frame frame, float2 uv, float depth) {
    float4 w = frame.from_clip * float4(uv * 2.0f - 1.0f, (depth - frame.shadow.z) / frame.shadow.y, 1.0f);
    return w.xyz / w.w;
}

inline __attribute__((always_inline)) S8_Place place_seen(S7_Frame frame, texture2d<float> depths, sampler depths_sampler, float2 uv) {
    float depth = depths.sample(depths_sampler, picture_uv(frame, uv), level(0.0f)).x;
)"
R"(    return S8_Place{place_at(frame, uv, depth), depth >= 0.9999f};
}

inline __attribute__((always_inline)) float brightness(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
}

inline __attribute__((always_inline)) float3 limited(float3 c, float most) {
    float l = brightness(c);
    if (l > most) {
        return c * (most / l);
    }
    return c;
}

inline __attribute__((always_inline)) float3 colour_seen(S7_Frame frame, texture2d<float> colours, sampler colours_sampler, float2 uv) {
    return limited(max(colours.sample(colours_sampler, picture_uv(frame, clamp(uv, float2(0.0f), float2(1.0f))), level(0.0f)).xyz, float3(0.0f)), 32.0f);
}

inline __attribute__((always_inline)) float3 soft_colour(S7_Frame frame, texture2d<float> colours, sampler colours_sampler, float2 uv, float2 pixel) {
    return 0.25f * (colour_seen(frame, colours, colours_sampler, uv + pixel) + colour_seen(frame, colours, colours_sampler, uv - pixel) + colour_seen(frame, colours, colours_sampler, uv + float2(pixel.x, -pixel.y)) + colour_seen(frame, colours, colours_sampler, uv + float2(-pixel.x, pixel.y)));
}

inline __attribute__((always_inline)) S8_Hit reflected(S7_Frame frame, texture2d<float> colours, sampler colours_sampler, texture2d<float> depths, sampler depths_sampler, float3 place, float3 n, float3 eye, float rough, bool water) {
    S8_Hit none = S8_Hit{float3(0.0f), 0.0f};
    if (frame.view.w < 0.5f) {
        return none;
    }
    float3 ray = reflect(-eye, n);
    if (water && (ray.y <= 0.01f)) {
        return none;
    }
    float3 ahead = frame.view.xyz;
    float long_ = frame.screen_rays.x;
    float rise = dot(ray, ahead);
    float z0 = dot(place - frame.eye.xyz, ahead);
    if (rise < (-0.0001f)) {
        long_ = min(long_, max(z0 - 0.05f, 0.0f) / (-rise) * 0.98f);
    }
    if (long_ < 0.001f) {
        return none;
    }
    float4 c0 = frame.view_projection * float4(place, 1.0f);
    float4 c1 = frame.view_projection * float4(place + ray * long_, 1.0f);
    if ((c0.w <= 1e-6f) || (c1.w <= 1e-6f)) {
        return none;
    }
    float k0 = 1.0f / c0.w;
    float k1 = 1.0f / c1.w;
    float2 s0 = c0.xy * k0 * 0.5f + 0.5f;
    float2 way = c1.xy * k1 * 0.5f + 0.5f - s0;
    float end = float(1.0f);
    if (way.x > 1e-6f) {
        end = min(end, (1.0f - s0.x) / way.x);
    } else {
        if (way.x < (-1e-6f)) {
            end = min(end, (-s0.x) / way.x);
        }
    }
    if (way.y > 1e-6f) {
        end = min(end, (1.0f - s0.y) / way.y);
    } else {
        if (way.y < (-1e-6f)) {
            end = min(end, (-s0.y) / way.y);
        }
    }
    float2 all_ = float2(float2(int2(int(depths.get_width()), int(depths.get_height()))));
    float pixels = length(way * all_) * max(end, 0.0f);
    if (pixels < 2.0f) {
        return none;
    }
    float steps = clamp(ceil(pixels * 0.5f), 4.0f, clamp(floor(frame.screen_rays.z), 4.0f, 64.0f));
    float step_long = end / steps;
    float turn = fract(frame.screen_rays.z) * 64.0f;
    float offset = fract(52.982918f * fract(dot(floor(s0 * all_) + turn * 5.588238f, float2(0.06711056f, 0.00583715f))));
    float last_t = float(0.0f);
    float last_z = z0;
    bool front = true;
    for (int i = 0, i_end22 = 64; i < i_end22; i++) {
        if (float(i) >= steps) {
            break;
        }
        float t = (float(i) + 1.0f - offset) * step_long;
        float z = dot(place + ray * along(long_, t, k0, k1) - frame.eye.xyz, ahead);
        S8_Place seen = place_seen(frame, depths, depths_sampler, s0 + way * t);
        float behind = z - dot(seen.at - frame.eye.xyz, ahead);
        if ((seen.sky || (water && (seen.at.y <= place.y + 0.02f))) || (behind <= 0.0f)) {
            front = true;
            last_t = t;
            last_z = z;
            continue;
        }
        if (front) {
            float low = last_t;
            float high = t;
            for (int k = 0, k_end23 = 6; k < k_end23; k++) {
                float middle = 0.5f * (low + high);
                float3 q = place + ray * along(long_, middle, k0, k1);
                S8_Place there = place_seen(frame, depths, depths_sampler, s0 + way * middle);
                if ((!there.sky) && (dot(q - there.at, ahead) > 0.0f)) {
                    high = middle;
                } else {
                    low = middle;
                }
            }
            float far = along(long_, high, k0, k1);
            float3 hit = place + ray * far;
            float2 uv = s0 + way * high;
            S8_Place there = place_seen(frame, depths, depths_sampler, uv);
            float gap = dot(hit - there.at, ahead);
            float thick = frame.screen_rays.y + abs(z - last_z) * 0.03125f;
            float over = dot(there.at - place, n);
            float least = 0.002f + 0.001f * z0;
            if (((!there.sky) && (gap < thick)) && (over > least)) {
                float2 e = min(uv, 1.0f - uv);
                float sure = smoothstep(0.0f, 0.08f, min(e.x, e.y)) * (1.0f - smoothstep(0.7f, 1.0f, far / frame.screen_rays.x));
                sure *= (1.0f - smoothstep(thick - 0.85f * frame.screen_rays.y, thick, gap)) * smoothstep(least, 4.0f * least + 0.03f, over);
                float3 c = soft_colour(frame, colours, colours_sampler, uv, 0.75f / all_);
                float cone = rough * rough * far * 0.5f;
                if (cone > 0.001f) {
                    float3 side = normalize(cross(ahead, select(float3(1.0f, 0.0f, 0.0f), float3(0.0f, 1.0f, 0.0f), abs(ahead.y) < 0.99f)));
                    float4 cs = frame.view_projection * float4(hit + side * cone, 1.0f);
                    float whole = length(cs.xy / max(cs.w, 1e-6f) * 0.5f + 0.5f - uv);
                    float radius = min(whole, 0.03f);
                    if (whole > 0.03f) {
                        sure *= 0.03f / whole * (0.03f / whole);
                    }
                    if (radius > 1.5f / all_.x) {
                        float most = max(2.0f * brightness(c), 0.3f);
                        float begin = offset * 6.2831855f;
                        float3 sum = c * 2.0f;
                        for (int k = 0, k_end24 = 8; k < k_end24; k++) {
                            float angle = begin + float(k) * 2.3999631f;
                            float r = radius * sqrt((float(k) + 0.5f) / 8.0f);
                            sum = sum + limited(colour_seen(frame, colours, colours_sampler, uv + float2(cos(angle), sin(angle)) * r), most);
                        }
                        c = sum * 0.1f;
                    }
                }
                return S8_Hit{c, sure};
            }
        }
        front = false;
        last_t = t;
        last_z = z;
    }
    return none;
}

inline __attribute__((always_inline)) bool within(float2 p, float low, float high) {
    return (((p.x > low) && (p.y > low)) && (p.x < high)) && (p.y < high);
}

inline __attribute__((always_inline)) float2 fewer_places(float footprint, int count) {
    float2 few = float2(0.0f);
    if (count > 4) {
        few.x = smoothstep(0.4f, 0.8f, footprint);
    }
    if (count == 16) {
        few.y = smoothstep(0.8f, 1.2f, footprint);
    }
    return few;
}

inline __attribute__((always_inline)) float place_weight(int i, int count, float2 few) {
    if ((count <= 4) || (few.x <= 0.0f)) {
        return 1.0f;
    }
    bool last = i == (count - 1);
    float weight = mix(1.0f, select(0.0f, 2.0f, last || (((i % 2) == 0) && (i != (count - 2)))), few.x);
    if ((count == 16) && (few.y > 0.0f)) {
        weight = mix(weight, select(0.0f, 4.0f, last || (((i % 4) == 0) && (i != (count - 4)))), few.y);
    }
    return weight;
}

inline __attribute__((always_inline)) float tail_foam(S7_Frame frame, texture2d<float> depths, sampler depths_sampler, float3 place, float3 n, float2 flow, float detail, float footprint) {
    float speed = length(flow);
    if (speed <= 0.01f) {
        return 0.0f;
    }
    float2 way = flow / max(speed, 0.001f);
    int count = 4;
    if (detail > 0.5f) {
        count = 8;
    }
    if (detail > 1.5f) {
        count = 16;
    }
    float2 few = float2(0.0f);
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && !defined(NEMI_NEREID_WAKE_BUDGET_DISABLED)
    {
        few = fewer_places(footprint, count);
    }
#endif
    float foam = float(0.0f);
    for (int i = 0, i_end25 = count; i < i_end25; i++) {
        float weight = float(1.0f);
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && !defined(NEMI_NEREID_WAKE_BUDGET_DISABLED)
        {
            weight = place_weight(i, count, few);
        }
#endif
        if (weight <= 0.0f) {
            continue;
        }
        float far = float(i) / float(count - 1);
        float reach = 0.2f + 1.4f * far;
        float3 from = place - float3(way.x, 0.0f, way.y) * reach;
        from.y += dot(n.xz, way) / max(abs(n.y), 0.1f) * reach;
        float4 clip = frame.view_projection * float4(from, 1.0f);
        if (clip.w <= 0.0f) {
            continue;
        }
        float2 uv = clip.xy / clip.w * 0.5f + 0.5f;
        if ((((uv.x < 0.001f) || (uv.y < 0.001f)) || (uv.x > 0.999f)) || (uv.y > 0.999f)) {
            continue;
        }
        float depth = depths.sample(depths_sampler, picture_uv(frame, uv), level(0.0f)).x;
        if (depth >= 0.9999f) {
            continue;
        }
        float3 hit = place_at(frame, uv, depth);
        float height_var = hit.y - from.y;
        float near = 1.0f - smoothstep(0.35f, 0.8f, length(hit.xz - from.xz));
        float rock = smoothstep(0.01f, 0.1f, height_var) * (1.0f - smoothstep(2.0f, 3.0f, height_var)) * near;
        float across = abs(dot(hit.xz - place.xz, float2(-way.y, way.x)));
        float wide = 0.55f * (1.0f - reach * 0.4f);
        foam += rock * (1.0f - smoothstep(wide * 0.3f, wide, across)) * (0.7f - 0.5f * far) * weight;
    }
    return clamp(foam * 1.2f / float(count), 0.0f, 0.6f);
}

inline __attribute__((always_inline)) float broken(float2 p) {
    return 0.65f + 0.35f * sin(dot(p, float2(2.7f, 4.1f)) + sin(dot(p, float2(-3.3f, 1.9f))));
}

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

inline __attribute__((always_inline)) float3 sea_mirrored_buf1(constant float4* lamps, texture2d<float> reflection, sampler reflection_sampler, texture2d<float> second, sampler second_sampler, float2 pixel, float3 c, float3 n, float3 eye) {
    float4 sky = lamps[3];
    if (sky.y <= 0.0f) {
        return c;
    }
    float4 more = lamps[34];
    float2 uv = float2(1.0f - pixel.x * sky.z, pixel.y * sky.w) + n.xz * 0.012f;
    float3 r = reflection.sample(reflection_sampler, uv, level(0.0f)).xyz;
#if defined(NEMI_NEREID_DUAL_REFLECTION)
    {
        if (more.z > 0.0f) {
            r = mix(r, second.sample(second_sampler, uv, level(0.0f)).xyz, clamp(more.z, 0.0f, 1.0f));
        }
    }
#endif
    float share = 0.02f + 0.98f * powr(1.0f - max(dot(n, eye), 0.0f), 5.0f);
    return mix(c, r, share * sky.y * (1.0f - clamp(more.y, 0.0f, 1.0f)));
}

inline __attribute__((always_inline)) float night_glow_buf2(constant float4* lamps) {
    return lamps[1].w;
}

inline __attribute__((always_inline)) float room_distance_buf3(constant float4* lamps, int row, float3 place) {
    float4 turn = lamps[row + 3];
)"
R"(    float3 q = place - lamps[row].xyz;
    return length(max(abs(float3(q.x * turn.x + q.z * turn.y, q.y, q.z * turn.x - q.x * turn.y)) - lamps[row + 1].xyz, float3(0.0f)));
}

inline __attribute__((always_inline)) float room_least_buf4(constant float4* lamps, float3 place) {
    float least = float(0.0f);
    for (int i = 0, i_end26 = min(int(lamps[34].x), 12); i < i_end26; i++) {
        int row = 34 + 1 + i * 4;
        float much = lamps[row + 3].z;
        if (much > 0.0f) {
            least = max(least, much * (1.0f - smoothstep(0.0f, max(lamps[row + 1].w, 0.001f), room_distance_buf3(lamps, row, place))));
        }
    }
    return least;
}

inline __attribute__((always_inline)) S3_Near near_lamp_buf5(constant float4* lamps, int i, float3 place) {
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

inline __attribute__((always_inline)) float2 map_uv_buf6(constant float4* lamps, float2 place) {
    float2 uv = (place - lamps[0].xy) * lamps[0].z;
    return float2(uv.x, select(uv.y, 1.0f - uv.y, lamps[1].z > 0.5f));
}

inline __attribute__((always_inline)) S3_GridLamp grid_lamp_buf7(constant float4* lamps, texture2d<float> light_map, int width, int at, float3 place, float3 n, bool inside, int taps) {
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

inline __attribute__((always_inline)) float4 bounced_buf8(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n) {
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
    for (int i = 0, i_end27 = 8; i < i_end27; i++) {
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
        float3 cell_var = floor(at) + corner;
        float3 w = mix(1.0f - f, f, corner);
        float space = w.x * w.y * w.z;
        if (!phone) {
            weight = space;
        }
        if ((!inside_grid(cell_var, cells)) || (max(weight, space) <= 1e-6f)) {
            continue;
        }
        float4 head = number(light_map, width, cell_number(cell_var, cells));
        int offset = int(head.z);
        if (offset <= 0) {
            continue;
        }
        float3 delta = place - (grid.xyz + (cell_var + 0.5f) / grid.w);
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
        } else {
            if (distance_ > 1e-5f) {
                seen = probe_shadow(light_map, width, offset, delta, distance_, false);
            }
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

inline __attribute__((always_inline)) S3_Lit grid_light_buf9(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float4 from_probes = bounced_buf8(lamps, light_map, place, n);
    S3_Lit lit = S3_Lit{from_probes.xyz * bounce, float3(0.0f), from_probes.w};
    float3 cell_var = floor((place - lamps[21].xyz) * lamps[21].w);
    if (!inside_grid(cell_var, lamps[22].xyz)) {
        return lit;
    }
    int width = int(lamps[22].w);
    float4 head = number(light_map, width, cell_number(cell_var, lamps[22].xyz));
    float power = mix(8.0f, 256.0f, (1.0f - rough) * (1.0f - rough));
    for (int i = 0, i_end28 = int(head.y); i < i_end28; i++) {
        S3_GridLamp lamp = grid_lamp_buf7(lamps, light_map, width, int(head.x) + i * 2, place, n, false, 6);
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

inline __attribute__((always_inline)) bool has_grid_buf10(constant float4* lamps) {
#if defined(NEMI_MOBILE_SINGLE_COMPARE)
    {
        return false;
    }
#endif
    return lamps[22].x > 0.0f;
}

inline __attribute__((always_inline)) float3 lamp_light_simple_light_buf11(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place, float3 n, float3 eye, float shine) {
    if (has_grid_buf10(lamps)) {
        S3_Lit lit = grid_light_buf9(lamps, light_map, place, n, eye, 0.5f, 1.0f);
        return lit.diffuse + lit.shine * shine;
    }
    float3 c = float3(0.0f);
    if (lamps[0].w > 0.5f) {
        float2 uv = map_uv_buf6(lamps, place.xz);
        float3 m = light_map.sample(light_sampler, uv, level(0.0f)).xyz * (lamps[1].y * map_fade(uv));
        c = m * (0.4f + 0.3f * max(n.y, 0.0f));
        if (shine > 0.6f) {
            float4 clouds = lamps[2];
            float wave_var = sin(place.x * 3.1f + clouds.x * 9.0f) * sin(place.z * 2.7f - clouds.y * 7.0f) + 0.6f * sin((place.x + place.z) * 4.7f - clouds.x * 13.0f);
            c = c + m * (shine * (0.25f + 0.35f * wave_var * wave_var));
        }
    }
    for (int i = 0, i_end29 = min(int(lamps[1].x), 8); i < i_end29; i++) {
        S3_Near lamp = near_lamp_buf5(lamps, i, place);
        float part = (max(dot(n, lamp.way), 0.0f) - 0.5f) * 0.6f;
        c = c + lamps[13 + i].xyz * (lamp.fade * (part + powr(max(dot(n, normalize(lamp.way + eye)), 0.0f), 40.0f) * shine));
    }
    return max(c, float3(0.0f));
}

inline __attribute__((always_inline)) float room_open_buf12(constant float4* lamps, float3 place, float3 n) {
    float open = float(1.0f);
    for (int i = 0, i_end30 = min(int(lamps[34].x), 12); i < i_end30; i++) {
        int row = 34 + 1 + i * 4;
        float w = 1.0f - smoothstep(0.0f, max(lamps[row + 1].w, 0.001f), room_distance_buf3(lamps, row, place));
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

inline __attribute__((always_inline)) float4 simple_light_and_sky_buf13(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place, float3 n, float3 eye, float shine) {
    float open = room_open_buf12(lamps, place, n);
    if (has_grid_buf10(lamps)) {
        S3_Lit lit = grid_light_buf9(lamps, light_map, place, n, eye, 0.5f, 1.0f);
)"
R"(        return float4(lit.diffuse + lit.shine * shine, max(open * lit.open, room_least_buf4(lamps, place)));
    }
    return float4(lamp_light_simple_light_buf11(lamps, light_map, light_sampler, place, n, eye, shine), max(open, room_least_buf4(lamps, place)));
}

inline __attribute__((always_inline)) float spot_light_buf14(constant float4* rows, float3 place, texture2d<float> sun_map_spot) {
    float4 h = rows[0] * place.x + rows[1] * place.y + rows[2] * place.z + rows[3];
    if (!(h.w > 0.0f)) {
        return 1.0f;
    }
    float3 q = h.xyz / h.w;
    float4 how = rows[4];
    float2 at = q.xy * 0.5f + 0.5f;
    float2 uv = float2(at.x, select(at.y, 1.0f - at.y, how.z > 0.5f));
    float d = q.z * how.x + how.y - 0.0015f;
    if (((((uv.x < 0.0f) || (uv.y < 0.0f)) || (uv.x > 1.0f)) || (uv.y > 1.0f)) || (!((d >= 0.0f) && (d <= 1.0f)))) {
        return 1.0f;
    }
    float t = how.w * 1.5f;
    return 0.25f * (sun_compare(sun_map_spot, uv + float2(-t, -t), d) + sun_compare(sun_map_spot, uv + float2(t, -t), d) + sun_compare(sun_map_spot, uv + float2(-t, t), d) + sun_compare(sun_map_spot, uv + float2(t, t), d));
}

inline __attribute__((always_inline)) S12_Seen seen_from_buf15(constant float4* rows, int side, float3 d) {
    float4 lens = rows[side + 3];
    float z = dot(rows[side + 2].xyz, d);
    S12_Seen none = S12_Seen{float2(0.0f), -1.0f};
    if ((lens.w < 0.0f) || (!(((((z >= lens.x) && (z <= lens.y)) && (lens.x > 0.0f)) && (lens.y > lens.x)) && (lens.z > 0.0f)))) {
        return none;
    }
    float2 uv = float2(dot(rows[side].xyz, d), dot(rows[side + 1].xyz, d)) / (z * lens.z) * 0.5f + 0.5f;
    float depth = lens.y / (lens.y - lens.x) * (1.0f - lens.x / z);
    if (!local_pages_is_finite(float3(uv, depth))) {
        return none;
    }
    return S12_Seen{uv, max(depth, 0.0f)};
}

inline __attribute__((always_inline)) float local_pages_visible_buf16(constant float4* rows, int first, float3 place, float bias_, texture2d<float> atlas, texture2d_array<float> table) {
    float4 lamp = rows[first];
    float4 layout = rows[first + 1];
    if ((((lamp.w != 1.0f) && (lamp.w != 2.0f)) || (!local_pages_is_finite(place))) || (!((bias_ >= 0.0f) && (bias_ <= 0.05f)))) {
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
    S12_Seen seen = seen_from_buf15(rows, from, delta);
    if (((((seen.depth < 0.0f) || (seen.uv.x < 0.0f)) || (seen.uv.y < 0.0f)) || (seen.uv.x > 1.0f)) || (seen.uv.y > 1.0f)) {
        return -1.0f;
    }
    float radius = length(delta);
    float2 middle = seen.uv * 16384.0f - 0.5f;
    int2 base = int2(int2(floor(middle)));
    float result = float(0.0f);
    float weight = float(0.0f);
    for (int y = (-1), y_end31 = 3; y < y_end31; y++) {
        for (int x = (-1), x_end32 = 3; x < x_end32; x++) {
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
                S12_Seen there = seen_from_buf15(rows, target, normalize(ray) * radius);
                if (there.depth < 0.0f) {
                    return -1.0f;
                }
                compare = there.depth;
                if (target != from) {
                    tap = int2(int2(clamp(there.uv * 16384.0f, float2(0.0f), float2(16383.0f))));
                }
            }
            float depth = local_pages_stored(layout, int(rows[target + 3].w), tap, atlas, table);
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

inline __attribute__((always_inline)) float open_way_buf17(constant float4* rows, int first, float3 place, texture2d<float> atlas, texture2d_array<float> table, texture2d<float> sun_map_spot) {
    float4 how = rows[first + 3];
    if (how.y >= 0.5f) {
        return 1.0f;
    }
    float open = float(-1.0f);
    if (rows[first + 4].w > 0.0f) {
        open = local_pages_visible_buf16(rows, first + 4, place, 0.0f, atlas, table);
    }
    if (open >= 0.0f) {
        return open;
    }
    if (how.x > 0.5f) {
        return spot_light_buf14(rows, place, sun_map_spot);
    }
    return 1.0f;
}

inline __attribute__((always_inline)) S6_Lamp lamp_at_buf18(constant float4* rows, int i, float3 place, float3 n, texture2d<float> atlas, texture2d_array<float> table, texture2d<float> sun_map_spot) {
    S6_Lamp none = S6_Lamp{float3(0.0f), float3(0.0f), 0.0f};
    int first = 6 + i * 30;
    float4 from = rows[first];
    float3 delta = from.xyz - place;
    float square = dot(delta, delta);
    if (!((square > 1e-8f) && (square < from.w * from.w))) {
        return none;
    }
    float3 way = delta / sqrt(square);
    float facing = max(dot(n, way), 0.0f);
    if (facing <= 0.0f) {
        return none;
    }
    float fade = 1.0f - square / (from.w * from.w);
    fade *= fade;
    float4 light = rows[first + 1];
    float4 cone = rows[first + 2];
    if (cone.w > (-1.5f)) {
        float inside = smoothstep(cone.w, light.w, dot(-way, cone.xyz));
        fade *= inside * inside;
    }
    if (fade <= 0.0f) {
        return none;
    }
    return S6_Lamp{way, light.xyz * (fade * open_way_buf17(rows, first, place + n * 0.02f, atlas, table, sun_map_spot)), facing};
}

inline __attribute__((always_inline)) float3 simple_light_buf19(constant float4* rows, float3 place, float3 n, float3 eye, float shine, texture2d<float> atlas, texture2d_array<float> table, texture2d<float> sun_map_spot) {
    float3 sum = float3(0.0f);
    for (int i = 0, i_end33 = min(int(rows[5].x), 8); i < i_end33; i++) {
        S6_Lamp lamp = lamp_at_buf18(rows, i, place, n, atlas, table, sun_map_spot);
        if (lamp.facing > 0.0f) {
            sum = sum + lamp.light * (lamp.facing + shine_of(n, lamp.way, eye, 40.0f) * max(shine, 0.0f));
        }
    }
    return max(sum, float3(0.0f));
}

inline __attribute__((always_inline)) float cloud_shade_buf20(constant float4* lamps, float3 place) {
    float much = lamps[3].x;
    if (much <= 0.0f) {
        return 1.0f;
    }
    float4 clouds = lamps[2];
    float2 q = place.xz * clouds.z + clouds.xy;
    float v = (sin(q.x) * sin(q.y * 1.31f) + 0.6f * sin(q.x * 2.13f + q.y * 1.71f + 1.7f) * sin(q.y * 2.37f - q.x * 0.93f)) * 0.4f + 0.5f;
    return 1.0f - smoothstep(1.0f - clouds.w, 1.25f - clouds.w, v) * much;
}

fragment Drawn fs_main(Corner corner [[stage_in]], constant Thing& thing [[buffer(1)]], constant View& view [[buffer(2)]], constant float4* lamps [[buffer(3)]]
#if defined(NEMI_PAGE_LAMPS)
    , constant float4* near_lamps [[buffer(4)]]
#endif
#if defined(NEMI_TILE)
    , constant Tile& tile [[buffer(8)]]
#endif
    , texture2d<float> sun_map [[texture(0)]]
#if !(defined(NEMI_PAGE_LAMPS))
    , texture2d<float> light_map [[texture(1)]]
#endif
#if !(defined(NEMI_PAGE_LAMPS))
    , sampler light_sampler [[sampler(1)]]
#endif
    , texture2d<float> reflection [[texture(2)]], sampler reflection_sampler [[sampler(2)]]
#if !(defined(NEMI_MOBILE_SINGLE_COMPARE))
    , texture2d<float> heights [[texture(3)]]
#endif
#if !(defined(NEMI_MOBILE_SINGLE_COMPARE))
    , sampler height_sampler [[sampler(3)]]
#endif
    , texture2d<float> colours [[texture(4)]], sampler colours_sampler [[sampler(4)]], texture2d<float> depths [[texture(5)]], sampler depths_sampler [[sampler(5)]]
#if !(defined(NEMI_NEREID_MOBILE_LITE))
    , texture2d<float> flows [[texture(6)]]
#endif
#if !(defined(NEMI_NEREID_MOBILE_LITE))
    , sampler flows_sampler [[sampler(6)]]
#endif
    , texture2d<float> second [[texture(7)]], sampler second_sampler [[sampler(7)]]
#if (defined(NEMI_NEREID_RIPPLE_ATLAS) && defined(NEMI_NEREID_RIPPLE_GPU_CULL)) || ((defined(NEMI_NEREID_RIPPLE_ATLAS)) && (defined(NEMI_NEREID_RIPPLE_ATLAS) && defined(NEMI_NEREID_RIPPLE_GPU_SELECTION)))
    , texture2d<float> ring_choice [[texture(8)]]
#endif
#if (defined(NEMI_NEREID_RIPPLE_ATLAS)) && (defined(NEMI_NEREID_RIPPLE_ATLAS) && defined(NEMI_NEREID_RIPPLE_GPU_SELECTION))
    , texture2d<float> ring_events [[texture(9)]]
#endif
#if defined(NEMI_VULKAN) || defined(__METAL_VERSION__)
    , texture2d<float> far_sun_map [[texture(24)]]
#endif
#if defined(NEMI_SUN_PAGES)
    , texture2d<float> sun_pages_map [[texture(25)]]
#endif
#if defined(NEMI_SUN_PAGES)
    , texture2d_array<float> page_table [[texture(26)]]
#endif
#if (defined(NEMI_SUN_PAGES)) && (defined(NEMI_SUN_PAGES) && defined(NEMI_SUN_PAGES_SPLIT))
    , texture2d<float> moving_map [[texture(27)]]
#endif
#if (defined(NEMI_SUN_PAGES)) && (defined(NEMI_SUN_PAGES) && defined(NEMI_SUN_PAGES_SPLIT))
    , texture2d_array<float> moving_table [[texture(28)]]
#endif
#if defined(NEMI_PAGE_LAMPS)
    , texture2d<float> lamp_atlas [[texture(PLACE_29)]]
#endif
#if defined(NEMI_PAGE_LAMPS)
    , texture2d_array<float> lamp_table [[texture(PLACE_30)]]
#endif
#if defined(NEMI_PAGE_LAMPS)
    , texture2d<float> sun_map_spot [[texture(PLACE_31)]]
#endif
    ) {
    S7_Frame frame = view.frame;
    float4 look = thing.look;
    float3 place = corner.place;
    bool is_water = look.x < (-0.5f);
    float flow_detail = thing.foam.w;
    float2 pixel = corner.position.xy;
    float4 owner = float4(0.0f);
#if defined(NEMI_TILE)
    {
        pixel = tile.screen.xy + pixel * tile.screen.z;
        owner = float4(corner.position.z, tile.owner.xyz);
    }
#endif
    float3 to_eye = frame.eye.xyz - place;
    float distance_ = length(to_eye);
    float footprint = float(0.0f);
    float rougher = float(1.0f);
    bool is_marked = false;
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && (defined(NEMI_NEREID_WAVE_LOD) || defined(NEMI_NEREID_OPTICS_LOD))
    {
        float mark = fract(-look.x);
        float code = mark * 256.0f;
        is_marked = ((((look.x > (-2.5f)) && is_water) && (code >= 64.0f)) && (code <= 112.0f)) && (code == floor(code));
        rougher = select(1.5f + (mark - 0.375f) * 8.0f, 1.0f + (mark - 0.25f) * 4.0f, mark <= 0.375f);
        if (is_marked) {
            footprint = footprint_of(place.xz, distance_) * rougher;
        }
    }
#endif
    float bend_weight = float(1.0f);
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD)
    {
        bend_weight = 1.0f - smoothstep(0.8f, 2.0f, footprint);
    }
#endif
#if !(defined(NEMI_NEREID_MOBILE_LITE))
    {
        if (look.x > 9.5f) {
            int mode = int(look.x - 10.0f + 0.5f);
            if (mode == 2) {
                return finished(float4(normalize(corner.n) * 0.5f + 0.5f, 1.0f), owner);
            }
            if (mode == 4) {
                return finished(float4(float3(clamp(distance_ / 100.0f, 0.0f, 1.0f)), 1.0f), owner);
            }
            if (mode == 9) {
                return finished(float4(fract(abs(place) * 0.05f), 1.0f), owner);
            }
        }
    }
#endif
    if ((look.x > 1.5f) && (look.x < 9.5f)) {
        return finished(float4(encode(thing.colour.xyz), 1.0f), owner);
    }
    float4 paint = float4(corner.paint.xyz * select(thing.colour.xyz, float3(1.0f), is_water), corner.paint.w * thing.colour.w);
    float cover = clamp(paint.w, 0.0f, 1.0f);
)"
R"(#if defined(NEMI_NEREID_SHOW_COEFFICIENTS)
    {
        if (is_water) {
            return finished(float4(thing.colour.x * 0.25f, thing.colour.y, thing.colour.z, 1.0f), owner);
        }
    }
#endif
    float3 base = decode(paint.xyz);
#if defined(NEMI_NEREID_SHOW_BASECOLOR)
    {
        if (is_water) {
            return finished(float4(base, 1.0f), owner);
        }
    }
#endif
    float3 n = normalize(corner.n);
    float3 flow = thing.flow.xyz;
    bool is_local = false;
#if !(defined(NEMI_NEREID_MOBILE_LITE))
    {
        is_local = (is_water && (thing.flow_field.z > 0.0f)) && (thing.flow_field.w > 0.0f);
        if (is_local) {
            flow = flows.sample(flows_sampler, (place.xz - thing.flow_field.xy) * thing.flow_field.zw).xyz;
        }
    }
#endif
#if defined(NEMI_NEREID_SHOW_FLOW)
    {
        if (is_water) {
            return finished(float4(clamp(flow.xy * 0.1f + 0.5f, float2(0.0f), float2(1.0f)), clamp(length(flow.xy) * 0.2f, 0.0f, 1.0f), 1.0f), owner);
        }
    }
#endif
    bool starts_again = is_local && (length(flow.xy) > 0.001f);
    float turn = fract(frame.eye.w * 0.25f);
    float time0 = select(frame.eye.w, turn * 4.0f, starts_again);
    float time1 = select(time0, fract(turn + 0.5f) * 4.0f, starts_again);
    float blend = select(0.0f, abs(turn * 2.0f - 1.0f), starts_again);
    float2 moved0 = place.xz - flow.xy * time0;
    float2 moved1 = place.xz - flow.xy * time1;
    float foam_cells = float(0.0f);
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && !defined(NEMI_NEREID_FOAM_LOD_DISABLED)
    {
        if (is_marked) {
            float pixel0 = max(length(dfdx(moved0)), length(dfdy(moved0)));
            float pixel1 = max(length(dfdx(moved1)), length(dfdy(moved1)));
            float cells = max(pixel0, pixel1) * abs(thing.flow.w) * 1.3f * smoothstep(24.0f, 64.0f, distance_) * rougher;
            if (is_number(cells)) {
                foam_cells = cells;
            }
        }
    }
#endif
    bool is_open = (is_water || ((look.y >= 0.85f) && (place.y < 0.04f))) && (n.y > 0.9f);
    if (is_open) {
        float4 clouds = lamps[2];
        float seconds = select((clouds.x + clouds.y) * 20.0f, frame.eye.w, is_water);
        float windy = select(0.0f, thing.wind.w, is_water);
        float2 p = place.xz - thing.wind.xy * seconds * (0.02f * windy);
        float2 p1 = p;
        if (is_water) {
            p = p - flow.xy * time0;
            p1 = p1 - flow.xy * time1;
        }
        float own_time = select(seconds, 0.0f, is_water && (length(flow.xy) > 0.001f));
        float fade = clamp(1.0f - distance_ / 160.0f, 0.3f, 1.0f);
        float2 g = float2(0.0f);
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_WAVE_LOD)
        {
            g = seen_slope(p, own_time, is_water, footprint);
            if (starts_again) {
                g = mix(g, seen_slope(p1, own_time, is_water, footprint), blend);
            }
        }
#else
        {
            g = slope(p, own_time, is_water);
            if (starts_again) {
                g = mix(g, slope(p1, own_time, is_water), blend);
            }
        }
#endif
        float wind = length(thing.wind.xy);
        float gust = (0.4f + 0.6f * clamp(thing.wind.z, 0.0f, 1.0f)) * windy;
        g = g + thing.wind.xy / max(wind, 0.001f) * (clamp(wind * 0.006f, 0.0f, 0.32f) * gust);
        n = normalize(float3((-g.x) * fade, 1.0f, (-g.y) * fade));
        float patches_var = patches(p, own_time);
        if (starts_again) {
            patches_var = mix(patches_var, patches(p1, own_time), blend);
        }
        base = base * (0.84f + 0.22f * patches_var);
    }
#if !(defined(NEMI_NEREID_MOBILE_LITE))
    {
        if (look.x < (-2.5f)) {
            float streak = sin(place.y * 8.0f + place.x * 1.8f - frame.eye.w * 3.6f);
            float over = sin(place.z * 12.0f - place.y * 3.2f - frame.eye.w * 4.5f);
            n = normalize(n + float3(streak * 0.12f, 0.06f * over, over * 0.12f));
            base = base * (0.87f + 0.13f * streak * streak);
        }
        if ((is_water && (flow.z > 0.001f)) && (n.y > 0.5f)) {
            float2 way = flow.xy / max(length(flow.xy), 0.001f);
            float field = float(0.0f);
            float foam = float(0.0f);
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && !defined(NEMI_NEREID_FOAM_LOD_DISABLED)
            {
                if (foam_cells > 0.1f) {
                    float4 weights = foam_weights(foam_cells);
                    field = seen_foam(moved0, flow.xy, thing.flow.w, flow_detail, weights);
                    if (starts_again && (weights.y > 0.0f)) {
                        field = mix(field, seen_foam(moved1, flow.xy, thing.flow.w, flow_detail, weights), blend);
                    }
                    foam = mix(foam_mean(flow_detail), smoothstep(0.48f, 0.78f, field), weights.y) * flow.z;
                }
            }
#endif
            if (foam_cells <= 0.1f) {
                field = foam_field(moved0, flow.xy, thing.flow.w, flow_detail);
                if (starts_again) {
                    field = mix(field, foam_field(moved1, flow.xy, thing.flow.w, flow_detail), blend);
                }
                foam = smoothstep(0.48f, 0.78f, field) * flow.z;
            }
            base = mix(base, thing.foam.xyz, clamp(foam * 0.78f, 0.0f, 0.78f));
            if (flow_detail > 0.5f) {
                n = normalize(n + float3((-way.y) * (field - 0.5f) * foam * 0.17f, 0.0f, way.x * (field - 0.5f) * foam * 0.17f));
            }
        }
    }
#endif
    if (is_water) {
        float2 slope_var = float2(0.0f);
        float foam = float(0.0f);
        uint mask = uint(65535);
        bool is_chosen = false;
        int count = 16;
#if defined(NEMI_NEREID_RIPPLE_ATLAS)
        {
            count = min(int(thing.ring_rows.y), 16);
        }
#endif
#if defined(NEMI_NEREID_RIPPLE_ATLAS) && defined(NEMI_NEREID_RIPPLE_GPU_CULL)
        {
            if (thing.ring_rows.z >= 0.5f) {
                int row = int(thing.ring_rows.z) - 1;
                float4 four = ring_choice.read(uint2(int2(row % 64, row / 64)));
                mask = ((uint(four.x) | (uint(four.y) << uint(4))) | (uint(four.z) << uint(8))) | (uint(four.w) << uint(12));
            }
        }
#endif
#if defined(NEMI_NEREID_RIPPLE_ATLAS) && defined(NEMI_NEREID_RIPPLE_GPU_SELECTION)
        {
            is_chosen = thing.ring_rows.w > 0.5f;
            if (is_chosen) {
                count = 16;
            }
        }
#endif
        for (int i = 0, i_end34 = count; i < i_end34; i++) {
            float4 ring = float4(0.0f);
            float4 shape = float4(0.0f);
#if defined(NEMI_NEREID_RIPPLE_ATLAS)
            {
                int event = int(thing.ring_rows.x) + i;
#if defined(NEMI_NEREID_RIPPLE_ATLAS) && defined(NEMI_NEREID_RIPPLE_GPU_SELECTION)
                {
                    if (is_chosen) {
                        event = int(ring_choice.read(uint2(cell((int(thing.ring_rows.w) - 1) * 4 + i / 4)))[i % 4]) - 1;
                        if (event < 0) {
                            break;
                        }
                        ring = ring_events.read(uint2(cell(event * 2)));
                        shape = ring_events.read(uint2(cell(event * 2 + 1)));
                    }
                }
#endif
                if (!is_chosen) {
                    if ((mask & (uint(1) << uint(i))) == uint(0)) {
                        continue;
                    }
                    ring = second.read(uint2(cell(event * 2)));
                    shape = second.read(uint2(cell(event * 2 + 1)));
                }
            }
#else
            {
                ring = thing.rings[i];
                shape = thing.ring_shapes[i];
            }
#endif
#if defined(NEMI_NEREID_MOBILE_LITE)
            {
                if (ring.w <= 0.0f) {
                    break;
                }
            }
#endif
            if (ring.w <= 0.0f) {
                continue;
            }
            float seen = float(1.0f);
            float wide = float(0.0f);
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && !defined(NEMI_NEREID_RIPPLE_LOD_DISABLED)
            {
                if (footprint > 0.1f) {
                    seen = ring_seen(footprint, ring.z);
                    if (seen <= 0.0f) {
                        continue;
                    }
                    wide = footprint * smoothstep(0.1f, 0.35f, footprint);
                }
            }
#endif
            float2 delta = place.xz - ring.xy;
            float far = length(delta);
            float2 way = delta / max(far, 0.001f);
            float part = float(1.0f);
            if (shape.w > 0.5f) {
                float2 heading = normalize(shape.xy);
                float2 side = float2(-heading.y, heading.x);
                float along_var = dot(delta, heading);
                float across = dot(delta, side);
                float narrow = max(shape.z, 1.0f);
                wide *= narrow;
                far = length(float2(along_var * 0.75f, across * narrow));
                way = (heading * (along_var * 0.5625f) + side * (across * narrow * narrow)) / max(far, 0.001f);
                part = smoothstep(-0.1f, 0.55f, (-along_var) / max(ring.z, 0.001f));
            }
            float off = far - ring.z;
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && !defined(NEMI_NEREID_RIPPLE_LOD_DISABLED)
            {
                if (wide > 0.0f) {
                    float2 high = wide_ring(off, min(wide, 4096.0f), seen) * part;
                    slope_var = slope_var + way * ((-off) * 4.0f * high.y * ring.w);
                    foam += high.x * ring.w * 0.42f;
                    continue;
                }
            }
#endif
            float high = exp((-off) * off * 2.0f) * part;
            slope_var = slope_var + way * ((-off) * 4.0f * high * ring.w);
            foam += high * ring.w * 0.42f;
        }
        n = normalize(n + float3(-slope_var.x, 0.0f, -slope_var.y));
        base = mix(base, float3(0.82f, 0.92f, 0.94f), clamp(foam, 0.0f, 0.65f));
    }
    float3 sun_way = normalize(frame.sun.xyz);
    float3 eye = normalize(to_eye);
    float facing = max(dot(n, sun_way), 0.0f);
    S10_SunPlace at = sun_place(frame, place, n, false);
    float lit = float(1.0f);
    if ((facing > 0.0f) && (look.z >= 0.5f)) {
#if defined(NEMI_VULKAN) || defined(__METAL_VERSION__)
        {
            lit = whole_sun_light(frame, sun_map, far_sun_map, at, place, n, pixel, 0.0f, false);
        }
#else
        {
            lit = sun_light(frame, sun_map, at, pixel, 0.0f, false);
        }
#endif
#if defined(NEMI_SUN_PAGES)
        {
#if defined(NEMI_SUN_PAGES) && defined(NEMI_SUN_PAGES_SPLIT)
            {
                lit = page_light(view.pages, frame, place, n, lit, sun_pages_map, page_table, true, moving_map, moving_table);
            }
#else
            {
                lit = page_light(view.pages, frame, place, n, lit, sun_pages_map, page_table, false, sun_pages_map, page_table);
            }
#endif
        }
#endif
#if !(defined(NEMI_MOBILE_SINGLE_COMPARE))
        {
            lit = min(lit, hill_shadow(frame, heights, height_sampler, place));
        }
#endif
    }
    lit *= cloud_shade_buf20(lamps, place);
    float3 sun = decode(frame.sun_colour.xyz) * frame.sun.w;
    float4 near = float4(0.0f, 0.0f, 0.0f, 1.0f);
#if defined(NEMI_PAGE_LAMPS)
    {
        near = float4(simple_light_buf19(near_lamps, place, n, eye, look.y, lamp_atlas, lamp_table, sun_map_spot), room_open_buf12(lamps, place, n));
    }
#endif
#if !(defined(NEMI_PAGE_LAMPS))
    {
#if defined(NEMI_NEREID_MOBILE_LITE)
        {
            near = float4(lamp_light_simple_light_buf11(lamps, light_map, light_sampler, place, n, eye, look.y), 1.0f);
        }
#else
        {
)"
R"(            near = simple_light_and_sky_buf13(lamps, light_map, light_sampler, place, n, eye, look.y);
        }
#endif
    }
#endif
    float3 around = mix(decode(frame.ground.xyz), decode(frame.sky.xyz), n.y * 0.5f + 0.5f) * near.w;
    float shiny = max(dot(n, normalize(sun_way + eye)), 0.0f);
    float shine = powr(shiny, 40.0f) * look.y;
    if ((look.y >= 0.85f) && (place.y >= 0.04f)) {
        shine = powr(shiny, 180.0f) * 0.04f;
    }
    if (is_open) {
        shine = powr(shiny, 260.0f) * 1.4f + powr(shiny, 30.0f) * 0.06f;
    }
    float edge = 1.0f - max(dot(n, eye), 0.0f);
    float rim = powr(edge, 3.0f) * 0.25f;
    float3 c = base * (around + sun * facing * lit) + sun * shine * lit + around * rim * base;
    c = c + base * near.xyz;
    c = mix(c, base, clamp(look.x, 0.0f, 1.0f)) + base * (select(look.w, 0.0f, is_water) * (1.0f + night_glow_buf2(lamps)));
    c = fogged(c, decode(frame.fog.xyz), frame.fog.w, distance_);
    c = tone(c, frame.sky.w > 0.5f);
    float3 plain = encode(c);
    float3 shown = plain;
    if ((look.y >= 0.85f) && (look.x >= (-1.5f))) {
        if (is_water) {
            shown = sea_mirrored_buf1(lamps, reflection, reflection_sampler, second, second_sampler, pixel, shown, n, eye);
        } else {
            shown = mirrored_buf0(lamps, reflection, reflection_sampler, pixel, shown, place, n, eye, place.y < 0.04f);
        }
    }
#if !(defined(NEMI_MOBILE_SINGLE_COMPARE))
    {
        if (((look.y >= 0.85f) && ((place.y >= 0.04f) || is_water)) && (frame.view.w > 0.5f)) {
            float4 clouds = lamps[2];
            float3 up = n;
            if (!is_water) {
                up = normalize(n + float3(sin(place.z * 3.0f + clouds.x * 11.0f), 0.0f, sin(place.x * 2.6f - clouds.y * 9.0f)) * 0.02f);
            }
            S8_Hit hit = reflected(frame, colours, colours_sampler, depths, depths_sampler, place, up, eye, 0.0f, true);
            float share = select(0.08f, 0.12f, place.y < 0.04f) + 0.45f * powr(edge, 3.0f);
            shown = mix(shown, mix(plain, hit.colour, share), hit.sure);
        }
    }
#endif
    float shore = float(1.0f);
    float contact = float(0.0f);
    float clear = float(0.0f);
    float shown_clearness = float(-1.0f);
    float shown_depth = float(-100000.0f);
    if ((is_water && (frame.view.w > 0.0f)) && ((((look.w > 0.001f) || (thing.colour.x > 0.001f)) || (thing.colour.y > 0.001f)) || (thing.colour.z > 0.001f))) {
        float4 clip = frame.view_projection * float4(place, 1.0f);
        if (clip.w > 0.0f) {
            float2 screen = clip.xy / clip.w * 0.5f + 0.5f;
            bool has_kept = false;
            float kept_depth = float(1.0f);
            float3 kept_place = float3(0.0f);
            if ((look.x > (-2.5f)) && within(screen, 0.001f, 0.999f)) {
                kept_depth = depths.sample(depths_sampler, picture_uv(frame, screen), level(0.0f)).x;
                has_kept = true;
                if (kept_depth < 0.9999f) {
                    kept_place = place_at(frame, screen, kept_depth);
                    float depth = place.y - kept_place.y;
                    shown_depth = depth;
                    shore = smoothstep(0.0f, 0.035f, depth);
                    if (((thing.colour.y > 0.001f) && (depth > 0.0f)) && (depth < 1000.0f)) {
                        contact = 1.0f - smoothstep(0.0f, thing.colour.y, depth);
#if !(defined(NEMI_NEREID_MOBILE_LITE))
                        {
                            float tail_weight = float(1.0f);
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD)
                            {
                                tail_weight = 1.0f - smoothstep(0.4f, 1.6f, footprint);
                            }
#endif
                            if (tail_weight > 0.0f) {
                                contact = max(contact, tail_foam(frame, depths, depths_sampler, place, corner.n, flow.xy, flow_detail, footprint) * tail_weight);
                            }
                        }
#endif
                    }
                }
            }
            float2 bent = screen;
            if (bend_weight > 0.0f) {
                bent = screen + n.xz * (0.009f * look.w * cover * bend_weight);
            }
            if (within(bent, 0.005f, 0.995f)) {
                float2 uv = picture_uv(frame, bent);
                bool keeps_place = false;
                bool keeps = false;
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD)
                {
                    keeps_place = (bend_weight == 0.0f) && has_kept;
                    keeps = keeps_place;
                }
#endif
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && !defined(NEMI_NEREID_REFRACTION_REUSE_DISABLED)
                {
                    if ((((!keeps_place) && has_kept) && (bend_weight > 0.0f)) && (bend_weight < 1.0f)) {
                        int2 all_ = int2(int(depths.get_width()), int(depths.get_height()));
                        if ((((all_.x > 0) && (all_.y > 0)) && (all_.x <= 8192)) && (all_.y <= 8192)) {
                            float2 a = picture_uv(frame, screen) * float2(float2(all_));
                            float2 b = uv * float2(float2(all_));
                            float2 ta = floor(a);
                            float2 tb = floor(b);
                            keeps = (((ta.x == tb.x) && (ta.y == tb.y)) && within(fract(a), 0.0625f, 0.9375f)) && within(fract(b), 0.0625f, 0.9375f);
                        }
                    }
                }
#endif
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && defined(NEMI_NEREID_REFRACTION_REUSE_PROBE)
                {
                    if (keeps_place) {
                        return finished(float4(0.0f, 0.0f, 1.0f, 1.0f), owner);
                    }
                    if (keeps) {
                        return finished(float4(0.0f, 1.0f, 0.0f, 1.0f), owner);
                    }
                    return finished(float4(1.0f, 0.0f, 0.0f, 1.0f), owner);
                }
#endif
                float depth = kept_depth;
                if (!keeps) {
                    depth = depths.sample(depths_sampler, uv, level(0.0f)).x;
                }
                if (depth < 0.9999f) {
                    float3 ground = kept_place;
                    if (!keeps_place) {
                        ground = place_at(frame, bent, depth);
                    }
                    float thick = place.y - ground.y;
                    if ((thick > 0.02f) && (thick < 1000.0f)) {
                        float through = exp((-(thick + length(place - ground))) * thing.colour.x * cover);
                        shown_clearness = through;
                        float3 under = colours.sample(colours_sampler, uv, level(0.0f)).xyz * through + encode(base) * (1.0f - through) * thing.colour.z;
                        float mirror = (0.02f + 0.98f * powr(edge, 5.0f)) * clamp(look.y, 0.0f, 1.0f) * cover;
                        clear = 1.0f - smoothstep(0.99965f, 0.9999f, depth);
                        shown = mix(shown, under, clear * (1.0f - mirror));
                    }
                }
            }
        }
    }
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD) && defined(NEMI_NEREID_REFRACTION_REUSE_PROBE)
    {
        return finished(float4(0.0f, 0.0f, 0.0f, 1.0f), owner);
    }
#endif
    if (contact > 0.0f) {
        float weight = float(1.0f);
#if defined(NEMI_MOBILE_SINGLE_COMPARE) && defined(NEMI_NEREID_OPTICS_LOD)
        {
            weight = 1.0f - smoothstep(0.35f, 1.1f, footprint);
        }
#endif
        float breaks = float(0.65f);
        if (weight > 0.0f) {
            breaks = broken(moved0);
            if (starts_again) {
                breaks = mix(breaks, broken(moved1), blend);
            }
            if (weight < 1.0f) {
                breaks = mix(0.65f, breaks, weight);
            }
        }
        shown = mix(shown, float3(0.82f, 0.91f, 0.92f), clamp(contact * breaks * 0.72f * cover, 0.0f, 0.72f));
    }
    float whole = mix(paint.w, 1.0f, clear) * shore;
#if defined(NEMI_NEREID_SHOW_DEPTH)
    {
        if (is_water) {
            if (shown_depth < (-99999.0f)) {
                return finished(float4(0.0f, 0.0f, 1.0f, 1.0f), owner);
            }
            return finished(float4(clamp(shown_depth * 0.25f, 0.0f, 1.0f), select(0.0f, 1.0f, shown_depth < 0.0f), 0.0f, 1.0f), owner);
        }
    }
#endif
#if defined(NEMI_NEREID_SHOW_TRANSMISSION)
    {
        if (is_water) {
            if (shown_clearness < 0.0f) {
                return finished(float4(0.0f, 0.0f, 1.0f, 1.0f), owner);
            }
            return finished(float4(float3(shown_clearness), 1.0f), owner);
        }
    }
#endif
#if defined(NEMI_NEREID_SHOW_COVERAGE)
    {
        if (is_water) {
            return finished(float4(float3(whole), 1.0f), owner);
        }
    }
#endif
    if (clear > 0.0f) {
        float3 fog = encode(tone(decode(frame.fog.xyz), frame.sky.w > 0.5f));
        shown = mix(shown, fog, (1.0f - exp((-distance_) * frame.fog.w)) * clear);
    }
    return finished(float4(shown, whole), owner);
}

)");

} // namespace whole

} // namespace nemi::render::lit
