// Made by tools/fledge/shaders.py from land.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::land {

namespace whole {

inline constexpr const char* kVertex = R"(
struct Grid {
    mat4x4 view_projection;
    ivec4 level;
    vec4 atlas;
    vec4 parent;
    vec4 options;
    ivec4 mask;
};

struct Tile {
    vec4 crop;
    vec4 screen;
    vec4 owner;
};

struct Corner {
    vec4 position;
    vec3 place;
    vec3 old;
};

layout(std140) uniform U0 { Grid u0; };

#if defined(NEMI_LAND_TILE)
layout(std140) uniform U7 { Tile u7; };
#endif

#if !defined(NEMI_LAND_SEAM)
uniform highp sampler2DArray tex41;
#endif

layout(location = 0) in vec4 _p2vs_location0;
#if defined(NEMI_LAND_SEAM)
layout(location = 1) in vec2 _p2vs_location1;
#else
#define _p2vs_location1 vec2(0.0)
#endif
smooth out vec3 _vs2fs_location0;
#if NEMI_LAND_GRAINS == 3
smooth out vec3 _vs2fs_location1;
#else
vec3 _vs2fs_location1;
#endif

#if !defined(NEMI_LAND_SEAM)
float height_at(highp sampler2DArray heights_1, ivec2 p_1, ivec2 base_1, int layer_1, int side_1) {
    ivec2 _e5 = (p_1 + base_1);
    ivec2 _e6 = ivec2(side_1);
    vec4 _e9 = texelFetch(heights_1, ivec3((_e5 - _e6 * (_e5 / _e6)), layer_1), 0);
    return _e9.x;
}
#endif

void main() {
    vec4 at_1 = _p2vs_location0;
    vec2 height_1 = _p2vs_location1;
    vec3 place_1 = vec3(0.0);
    vec3 old_1 = vec3(0.0);
    float h_1 = 0.0;
    float part_var_1 = 0.0;
    vec4 position_1 = vec4(0.0);
    Grid grid_1 = u0;
#if defined(NEMI_LAND_SEAM)
    {
        vec2 xz_1 = (vec2(vec2((((ivec2(ivec2(at_1.xy)) * 65536) + ivec2(ivec2(at_1.zw))) - grid_1.level.xy))) * 0.01);
        place_1 = vec3(xz_1.x, (height_1.x - grid_1.options.x), xz_1.y);
    }
#else
    {
        ivec2 p_1 = ivec2(ivec2(at_1.xy));
        int side_1 = int(grid_1.atlas.z);
        int layer_1 = grid_1.level.w;
        float _e49 = height_at(tex41, p_1, ivec2(ivec2(grid_1.atlas.xy)), layer_1, side_1);
        h_1 = _e49;
        float edge_1 = float(min(min(p_1.x, p_1.y), min(((side_1 - 1) - p_1.x), ((side_1 - 1) - p_1.y))));
        if (((grid_1.atlas.w > 0.0) && (edge_1 < grid_1.atlas.w))) {
            part_var_1 = (1.0 - smoothstep(0.0, grid_1.atlas.w, edge_1));
            if ((grid_1.mask.x > 0)) {
                ivec2 _e89 = (grid_1.mask.yz + (p_1 * grid_1.level.z));
                ivec2 _e92 = ivec2(grid_1.mask.x);
                ivec2 phase_1 = (_e89 - _e92 * (_e89 / _e92));
                int distance_1 = min(min(phase_1.x, phase_1.y), min((grid_1.mask.x - phase_1.x), (grid_1.mask.x - phase_1.y)));
                float _e107 = part_var_1;
                part_var_1 = (_e107 * smoothstep(0.0, (float(grid_1.level.z) * grid_1.atlas.w), float(distance_1)));
            }
            ivec2 q_1 = (p_1 + ivec2(ivec2(grid_1.parent.xy)));
            ivec2 _e124 = ivec2(2);
            ivec2 odd_1 = (q_1 - _e124 * (q_1 / _e124));
            ivec2 base_1 = ivec2(ivec2(grid_1.parent.zw));
            vec2 f_1 = (vec2(vec2(odd_1)) * 0.5);
            float _e140 = height_at(tex41, (q_1 / ivec2(2)), base_1, (layer_1 + 1), side_1);
            float _e151 = height_at(tex41, ((q_1 / ivec2(2)) + ivec2(1, 0)), base_1, (layer_1 + 1), side_1);
            float _e162 = height_at(tex41, ((q_1 / ivec2(2)) + ivec2(1, 1)), base_1, (layer_1 + 1), side_1);
            float _e173 = height_at(tex41, ((q_1 / ivec2(2)) + ivec2(0, 1)), base_1, (layer_1 + 1), side_1);
            float coarse_1 = ((f_1.x >= f_1.y) ? ((_e140 + ((_e151 - _e140) * f_1.x)) + ((_e162 - _e151) * f_1.y)) : ((_e140 + ((_e173 - _e140) * f_1.y)) + ((_e162 - _e173) * f_1.x)));
            float _e194 = part_var_1;
            if (((_e194 > 0.0) && ((odd_1.x != 0) || (odd_1.y != 0)))) {
                float _e205 = h_1;
                float _e206 = h_1;
                float _e208 = part_var_1;
                float _e211 = h_1;
                float _e213 = h_1;
                h_1 = clamp((_e205 + ((coarse_1 - _e206) * _e208)), min(_e211, coarse_1), max(_e213, coarse_1));
            }
        }
        vec2 xz_2 = (vec2(vec2((grid_1.level.xy + (p_1 * grid_1.level.z)))) * 0.01);
        float _e227 = h_1;
        place_1 = vec3(xz_2.x, (_e227 - grid_1.options.x), xz_2.y);
#if NEMI_LAND_GRAINS == 3
        {
            float _e237 = place_1.y;
            old_1 = vec3(vec2(vec2(p_1)), _e237);
            if ((((grid_1.level.w == 0) && (grid_1.mask.w > 0)) && (grid_1.atlas.w == 0.0))) {
                float _e261 = height_at(tex41, p_1, ivec2(ivec2(grid_1.atlas.xy)), grid_1.mask.w, side_1);
                old_1.z = (_e261 - grid_1.options.x);
            }
        }
#endif
    }
#endif
    vec3 _e266 = place_1;
    position_1 = (grid_1.view_projection * vec4(_e266, 1.0));
#if defined(NEMI_LAND_TILE)
    {
        vec4 _e272 = position_1;
        float _e278 = position_1.w;
        vec4 _e283 = position_1;
        position_1 = vec4(((_e272.xy * u7.crop.xy) + (_e278 * u7.crop.zw)), _e283.zw);
    }
#endif
    vec4 _e286 = position_1;
    vec3 _e287 = place_1;
    vec3 _e288 = old_1;
    Corner _tmp_return = Corner(_e286, _e287, _e288);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.place;
    _vs2fs_location1 = _tmp_return.old;
    return;
}

)";

inline constexpr const char* kFragment = R"(
struct Grid {
    mat4x4 view_projection;
    ivec4 level;
    vec4 atlas;
    vec4 parent;
    vec4 options;
    ivec4 mask;
};

struct Tile {
    vec4 crop;
    vec4 screen;
    vec4 owner;
};

struct Corner {
    vec4 position;
    vec3 place;
    vec3 old;
};

struct S4_Cell {
    uint base;
    uint top;
    float share;
    uint turn;
    uint scale;
    bool plain;
};

struct S9_Hit {
    vec3 position;
    vec3 normal;
    vec3 support_tangent;
    vec2 uv;
    float depth;
    bool hit;
    bool grain_hit;
    bool trace_complete;
    float ray_metres;
    ivec2 grain_cell;
    vec2 local_metric;
    float local_footprint;
    float visibility;
    float sun_visibility;
    bool by_graph;
    float graph_weight;
};

struct S6_Layer {
    bool good;
    vec4 rows;
    vec2 phase;
    vec2 gx;
    vec2 gy;
    ivec2 anchor;
    ivec2 wide;
    int layer;
    int picture;
    uint number;
    float raw_bound;
    float amplitude;
    float bound;
    float slope;
    float mix_slope;
    float often;
};

struct S6_Ray {
    bool good;
    S6_Layer a;
    S6_Layer b;
    vec3 toward;
    vec3 normal;
    vec4 search;
    float rise;
    float limit;
    float bound;
    float share;
    float strength;
    bool is_mixed;
    bool plain;
    bool steady;
    float scale;
    float applied;
};

struct S6_Grain {
    vec4 metric;
    vec4 detail;
    uvec4 keys;
    vec4 grain;
    vec4 shape;
    vec4 view;
    vec4 pigment;
};

struct S6_Toward {
    vec3 way;
    float far;
};

struct S5_Tap {
    vec2 uv;
    vec2 dx;
    vec2 dy;
    float weight;
    int turn;
};

struct Chart {
    vec2 uv;
    vec2 dx;
    vec2 dy;
    ivec2 anchor;
    vec2 along;
};

struct S15_Chart {
    bool good;
    vec3 u;
    vec3 v;
    vec3 up;
    vec3 dual_u;
    vec3 dual_v;
    vec3 toward;
    vec3 dir;
    float max_ray;
    vec2 mx;
    vec2 my;
    bool fine;
};

struct S6_Lattice {
    uvec2 cell;
    vec2 phase;
};

struct S6_Below {
    int layer;
    ivec2 wide;
    vec2 uv;
    vec2 ux;
    vec2 uy;
    vec2 metric;
    vec4 rows;
};

struct S5_Surface {
    vec3 base;
    vec3 n;
    float open;
    float rough;
    float height;
};

struct S14_Page {
    vec2 uv;
    vec2 scale;
    int layer;
    int level;
};

struct S5_Paged {
    ivec4 layers;
    vec4 colour;
    vec4 relief;
    vec4 height;
    ivec3 levels;
    float last_level;
};

struct S7_Site {
    vec2 uv;
    int turn;
};

struct S7_Tiles {
    vec2 uv0_;
    vec2 uv1_;
    vec2 uv2_;
    ivec3 turn;
    vec3 weight;
    float gain;
};

struct S10_Origins {
    uvec4 pocket;
    uvec4 even;
    uvec4 odd;
    uvec4 fine;
};

struct S12_Frame {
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

struct S13_SunPlace {
    vec2 uv;
    float depth;
    bool outside;
    vec2 slope;
    float footprint;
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

struct Materials {
    vec4 palette[32];
    ivec4 control;
    ivec4 origin;
    uvec4 flags;
    vec4 params;
};

struct Pages {
    ivec4 layers[32];
    vec4 how[3];
    ivec4 plan[3];
    ivec4 wanted;
    vec4 scale;
};

struct FarMaps {
    ivec4 maps[24];
    ivec4 range;
};

struct Look {
    vec4 metric;
    vec4 detail;
    uvec4 keys;
};

struct Looks {
    Look all_[32];
    vec4 chart;
    uvec4 origins[128];
};

struct Grains {
    S6_Grain all_[32];
    S6_Lattice lattices[32];
};

struct Drawn {
    vec4 shown;
    vec4 about;
    float depth;
};

#if (NEMI_LAND_GRAINS == 3) && (NEMI_LAND_GRAINS >= 1)
layout(std140) uniform U0 { Grid u0; };
#endif

#if ((NEMI_LAND_GRAINS == 3) && (NEMI_LAND_GRAINS >= 1)) || ((!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1)) || ((!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))) || ((!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)))
layout(std140) uniform U1 { S12_Frame u1; };
#endif

layout(std140) uniform U2 { Materials u2; };

#if defined(NEMI_LAND_PAGES)
layout(std140) uniform U3 { Pages u3; };
#endif

#if defined(NEMI_LAND_FAR)
layout(std140) uniform U4 { FarMaps u4; };
#endif

#if (defined(NEMI_LAND_LOOK)) || (NEMI_LAND_GRAINS >= 1)
layout(std140) uniform U5 { Looks u5; };
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (defined(NEMI_LAND_LAMPS))
layout(std140) uniform U6 { vec4 u6[83]; };
#endif

#if defined(NEMI_LAND_TILE)
layout(std140) uniform U7 { Tile u7; };
#endif

#if NEMI_LAND_GRAINS >= 1
layout(std140) uniform U8 { Grains u8; };
#endif

#if defined(NEMI_HW_SHADOW)
#if (!defined(NEMI_HW_SHADOW)) || ((!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)))
uniform highp sampler2DShadow tex0;
#endif

#endif
#if !defined(NEMI_HW_SHADOW)
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
uniform highp sampler2D tex0;
#endif

#endif
uniform highp sampler2D tex2;

uniform highp sampler2DArray tex3;

uniform highp sampler2DArray tex4;

uniform highp sampler2DArray tex5;

uniform highp sampler2D tex6;

#if defined(NEMI_LAND_PAGES)
uniform highp sampler2DArray tex7;
#endif

#if defined(NEMI_LAND_PAGES)
uniform highp sampler2DArray tex8;
#endif

#if defined(NEMI_LAND_PAGES)
uniform highp sampler2DArray tex9;
#endif

#if defined(NEMI_LAND_PAGES)
uniform highp sampler2DArray tex10;
#endif

#if defined(NEMI_LAND_PAGES)
uniform highp sampler2DArray tex11;
#endif

#if defined(NEMI_LAND_PAGES)
uniform highp sampler2DArray tex12;
#endif

#if defined(NEMI_LAND_FAR)
uniform highp sampler2D tex43;
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (defined(NEMI_LAND_LAMPS))
uniform highp sampler2D tex44;
#endif

#if ((NEMI_LAND_GRAINS == 3) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))) || ((!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE)))
uniform highp sampler2DArray tex45;
#endif

smooth in vec3 _vs2fs_location0;
#if NEMI_LAND_GRAINS == 3
smooth in vec3 _vs2fs_location1;
#else
#define _vs2fs_location1 vec3(0.0)
#endif
#if !defined(NEMI_LAND_CENTRE)
layout(location = 0) out vec4 _fs2p_location0;
#endif
#if defined(NEMI_LAND_TILE)
layout(location = 1) out vec4 _fs2p_location1;
#endif

ivec2 cell_at(ivec4 control_1, ivec4 origin_1, vec2 p_1) {
    return (origin_1.xy + ivec2(ivec2(floor((((p_1 * 100.0) + vec2(vec2(origin_1.zw))) / vec2(float(control_1.w)))))));
}

bool is_near(ivec2 cell_1, ivec2 origin_1, int side_1) {
    ivec2 at_1 = (cell_1 - origin_1);
    return ((((at_1.x >= 0) && (at_1.y >= 0)) && (at_1.x < side_1)) && (at_1.y < side_1));
}

uint word_of(vec4 bytes_1) {
    ivec4 b_1 = ivec4(ivec4(floor(((clamp(bytes_1, vec4(0.0), vec4(1.0)) * 255.0) + vec4(0.5)))));
    return (((uint(b_1.x) | (uint(b_1.y) << 8u)) | (uint(b_1.z) << 16u)) | (uint(b_1.w) << 24u));
}

int divided(int a_1, int b_1) {
    if ((a_1 >= 0)) {
        return (a_1 / b_1);
    }
    return (-1 - ((-1 - a_1) / b_1));
}

ivec2 part_of(ivec2 a_1, int b_1) {
    int _e3 = divided(a_1.x, b_1);
    int _e5 = divided(a_1.y, b_1);
    return ivec2(_e3, _e5);
}

ivec2 rest_of(ivec2 a_1, int b_1) {
    ivec2 _e2 = part_of(a_1, b_1);
    return (a_1 - (_e2 * b_1));
}

uint near_word(highp sampler2D near_map_1, ivec2 cell_1, int side_1) {
    ivec2 _e3 = rest_of(cell_1, side_1);
    vec4 _e5 = texelFetch(near_map_1, _e3, 0);
    uint _e6 = word_of(_e5);
    return _e6;
}

#if defined(NEMI_LAND_FAR)
bool is_far(ivec4 map_1, ivec2 cell_1) {
    ivec2 _e3 = part_of(cell_1, map_1.z);
    ivec2 _e5 = part_of(_e3, 32);
    ivec2 page_var_1 = (_e5 - map_1.xy);
    return ((((page_var_1.x >= 0) && (page_var_1.y >= 0)) && (page_var_1.x < 4)) && (page_var_1.y < 4));
}
#endif

#if defined(NEMI_LAND_FAR)
uint far_word(highp sampler2D far_map_1, ivec4 map_1, ivec2 cell_1) {
    ivec2 _e4 = part_of(cell_1, map_1.z);
    ivec2 _e6 = part_of(_e4, 32);
    ivec2 _e8 = rest_of(_e6, 4);
    ivec2 _e12 = rest_of(_e4, 32);
    vec4 _e19 = texelFetch(far_map_1, (((_e8 * 32) + _e12) + ivec2(0, map_1.w)), 0);
    uint _e20 = word_of(_e19);
    return _e20;
}
#endif

S4_Cell cell_of(uint word_1) {
    return S4_Cell((word_1 & 31u), ((word_1 >> 5u) & 31u), (float(((word_1 >> 10u) & 255u)) / 255.0), ((word_1 >> 18u) & 15u), ((word_1 >> 22u) & 7u), (((word_1 >> 25u) & 1u) != 0u));
}

bool there_is(uint materials_1, uint slot_1) {
    return (((materials_1 >> uint(slot_1)) & 1u) != 0u);
}

vec3 up_from_ground(vec3 px_1, vec3 py_1) {
    vec3 n_1 = cross((px_1 / vec3(max(length(px_1), 1e-20))), (py_1 / vec3(max(length(py_1), 1e-20))));
    if (!((dot(n_1, n_1) > 1e-10))) {
        return vec3(0.0, 1.0, 0.0);
    }
    return (normalize(n_1) * ((n_1.y < 0.0) ? -1.0 : 1.0));
}

S9_Hit missed(vec3 position_1, vec3 normal_1, vec2 uv_1, float depth_1) {
    return S9_Hit(position_1, normal_1, vec3(0.0), uv_1, depth_1, false, false, true, 0.0, ivec2(0), vec2(0.0), 0.0, 0.0, 1.0, false, 0.0);
}

#if ((NEMI_LAND_GRAINS == 3) && (NEMI_LAND_GRAINS >= 1)) || ((!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1))
S6_Layer no_layer() {
    return S6_Layer(false, vec4(0.0), vec2(0.0), vec2(0.0), vec2(0.0), ivec2(0), ivec2(0), 0, 0, 0u, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
}
#endif

#if ((NEMI_LAND_GRAINS == 3) && (NEMI_LAND_GRAINS >= 1)) || ((!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1))
S6_Ray no_ray() {
    S6_Layer _e1 = no_layer();
    S6_Layer _e2 = no_layer();
    return S6_Ray(false, _e1, _e2, vec3(0.0), vec3(0.0), vec4(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, false, false, false, 0.0, 0.0);
}
#endif

#if NEMI_LAND_GRAINS >= 1
bool on_near_map(ivec4 control_1, ivec2 at_1) {
    bool local_1 = false;
    if ((control_1.w > 0)) {
        bool _e9 = is_near(at_1, control_1.xy, control_1.z);
        local_1 = _e9;
    } else {
        local_1 = false;
    }
    bool _e11 = local_1;
    return _e11;
}
#endif

#if (NEMI_LAND_GRAINS >= 1) || (defined(NEMI_LAND_LOOK))
bool finite(float v_1) {
    return ((floatBitsToUint(v_1) & 2147483647u) <= 2139095039u);
}
#endif

#if (NEMI_LAND_GRAINS >= 1) || (defined(NEMI_LAND_LOOK))
bool macro_look_finite3_(vec3 v_1) {
    bool local_1 = false;
    bool local_2 = false;
    bool _e2 = finite(v_1.x);
    if (_e2) {
        bool _e6 = finite(v_1.y);
        local_1 = _e6;
    } else {
        local_1 = false;
    }
    bool _e8 = local_1;
    if (_e8) {
        bool _e12 = finite(v_1.z);
        local_2 = _e12;
    } else {
        local_2 = false;
    }
    bool _e14 = local_2;
    return _e14;
}
#endif

#if ((NEMI_LAND_GRAINS == 3) && (NEMI_LAND_GRAINS >= 1)) || ((!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1)) || ((NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE)))
bool macro_look_finite(float v_1) {
    bool _e1 = finite(v_1);
    return _e1;
}
#endif

#if NEMI_LAND_GRAINS >= 1
bool is_mixed(S4_Cell c_1) {
    return (((c_1.share > 0.0) && (c_1.share < 1.0)) && (c_1.base != c_1.top));
}
#endif

#if (NEMI_LAND_GRAINS >= 1) || (defined(NEMI_LAND_LOOK))
bool finite2_(vec2 v_1) {
    bool local_1 = false;
    bool _e2 = finite(v_1.x);
    if (_e2) {
        bool _e6 = finite(v_1.y);
        local_1 = _e6;
    } else {
        local_1 = false;
    }
)"
R"(    bool _e8 = local_1;
    return _e8;
}
#endif

#if ((NEMI_LAND_GRAINS == 3) && (NEMI_LAND_GRAINS >= 1)) || ((!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1))
vec2 layer_uv(S6_Layer l_1, vec2 p_1) {
    return (l_1.phase + vec2(dot(l_1.rows.xy, p_1), dot(l_1.rows.zw, p_1)));
}
#endif

#if NEMI_LAND_GRAINS >= 1
float largest(vec2 v_1) {
    return max(abs(v_1.x), abs(v_1.y));
}
#endif

#if ((NEMI_LAND_GRAINS == 3) && (NEMI_LAND_GRAINS >= 1)) || ((!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1))
S6_Layer placed(highp sampler2D charts_1, uint number_var_1, S4_Cell c_1, vec2 p_1, vec2 dx_1, vec2 dy_1, S6_Grain g_1) {
    S6_Layer l_1 = S6_Layer(false, vec4(0.0), vec2(0.0), vec2(0.0), vec2(0.0), ivec2(0), ivec2(0), 0, 0, 0u, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool local_4 = false;
    bool local_5 = false;
    bool local_6 = false;
    S6_Layer _e7 = no_layer();
    l_1 = _e7;
    if (((((g_1.keys.w == 0u) || (g_1.keys.z < 2u)) || !((g_1.grain.w > 0.0))) || !(((g_1.grain.y > 0.0) && (g_1.grain.z > 0.0))))) {
        S6_Layer _e35 = l_1;
        return _e35;
    }
    l_1.number = number_var_1;
    l_1.wide = ivec2(ivec2(g_1.shape.xy));
    l_1.layer = (int(g_1.keys.w) - 1);
    l_1.raw_bound = g_1.grain.w;
    int _e53 = l_1.wide.x;
    int _e56 = l_1.wide.y;
    int _e62 = l_1.wide.x;
    int _e65 = l_1.wide.y;
    if (((min(_e53, _e56) < 2) || (max(_e62, _e65) >= 513))) {
        S6_Layer _e70 = l_1;
        return _e70;
    }
    int x_1 = (int(((c_1.turn * 8u) + c_1.scale)) * 3);
    vec4 _e83 = texelFetch(charts_1, ivec2(x_1, int(number_var_1)), 0);
    l_1.rows = _e83;
    vec4 _e90 = texelFetch(charts_1, ivec2((x_1 + 1), int(number_var_1)), 0);
    l_1.phase = _e90.xy;
    vec4 tiles_var_1 = texelFetch(charts_1, ivec2((x_1 + 2), int(number_var_1)), 0);
    l_1.anchor = ((ivec2(ivec2(tiles_var_1.xy)) * 65536) + ivec2(ivec2(tiles_var_1.zw)));
    vec4 _e109 = l_1.rows;
    bool _e111 = finite2_(_e109.xy);
    if (!(!(_e111))) {
        vec4 _e117 = l_1.rows;
        bool _e119 = finite2_(_e117.zw);
        local_1 = !(_e119);
    } else {
        local_1 = true;
    }
    bool _e122 = local_1;
    if (!(_e122)) {
        vec2 _e127 = l_1.phase;
        bool _e128 = finite2_(_e127);
        local_2 = !(_e128);
    } else {
        local_2 = true;
    }
    bool _e131 = local_2;
    if (_e131) {
        S6_Layer _e132 = l_1;
        return _e132;
    }
    vec4 _e135 = l_1.rows;
    vec4 _e139 = l_1.rows;
    l_1.often = max(length(_e135.xy), length(_e139.zw));
    float _e144 = l_1.often;
    if (!(!((_e144 > 0.0)))) {
        float _e152 = l_1.often;
        bool _e153 = macro_look_finite(_e152);
        local_3 = !(_e153);
    } else {
        local_3 = true;
    }
    bool _e156 = local_3;
    if (_e156) {
        S6_Layer _e157 = l_1;
        return _e157;
    }
    vec4 _e160 = l_1.rows;
    vec4 _e164 = l_1.rows;
    l_1.gx = vec2(dot(_e160.xy, dx_1), dot(_e164.zw, dx_1));
    vec4 _e170 = l_1.rows;
    vec4 _e174 = l_1.rows;
    l_1.gy = vec2(dot(_e170.xy, dy_1), dot(_e174.zw, dy_1));
    S6_Layer _e178 = l_1;
    vec2 _e179 = layer_uv(_e178, p_1);
    bool _e180 = finite2_(_e179);
    if (!(!(_e180))) {
        vec2 _e186 = l_1.gx;
        bool _e187 = finite2_(_e186);
        local_4 = !(_e187);
    } else {
        local_4 = true;
    }
    bool _e190 = local_4;
    if (!(_e190)) {
        vec2 _e195 = l_1.gy;
        bool _e196 = finite2_(_e195);
        local_5 = !(_e196);
    } else {
        local_5 = true;
    }
    bool _e199 = local_5;
    if (!(_e199)) {
        float _e203 = largest(_e179);
        local_6 = (_e203 >= 1024.0);
    } else {
        local_6 = true;
    }
    bool _e207 = local_6;
    vec2 _e209 = l_1.gx;
    vec2 _e212 = l_1.gy;
    if ((_e207 || (max(length(_e209), length(_e212)) > 1.0))) {
        S6_Layer _e218 = l_1;
        return _e218;
    }
    float _e220 = largest(_e179);
    int _e225 = l_1.wide.x;
    int _e228 = l_1.wide.y;
    l_1.good = (((_e220 * 2.3841858e-7) * float(max(_e225, _e228))) < 0.125);
    S6_Layer _e234 = l_1;
    return _e234;
}
#endif

#if ((NEMI_LAND_GRAINS == 3) && (NEMI_LAND_GRAINS >= 1)) || ((!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1))
S6_Toward toward_eye(vec3 place_1, vec3 eye_1, vec4 view_1) {
    if ((view_1.w > 0.5)) {
        bool _e8 = macro_look_finite3_(view_1.xyz);
        return S6_Toward(view_1.xyz, ((_e8 && (abs((dot(view_1.xyz, view_1.xyz) - 1.0)) <= 0.001)) ? 1000000.0 : -1.0));
    }
    vec3 to_1 = (eye_1 - place_1);
    float far_1 = length(to_1);
    if (!(((far_1 > 0.0) && (far_1 < 1e20)))) {
        return S6_Toward(vec3(0.0), -1.0);
    }
    vec3 way_1 = (to_1 / vec3(far_1));
    bool _e36 = macro_look_finite3_(way_1);
    return S6_Toward(way_1, ((_e36 && (abs((dot(way_1, way_1) - 1.0)) <= 0.001)) ? far_1 : -1.0));
}
#endif

#if ((NEMI_LAND_GRAINS == 3) && (NEMI_LAND_GRAINS >= 1)) || ((!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1))
vec4 search_plan(float bound_1, float slope_1, float rise_1, float speed_1, float max_ray_1, float error_1) {
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool local_4 = false;
    bool local_5 = false;
    bool local_6 = false;
    bool local_7 = false;
    bool local_8 = false;
    vec4 none_1 = vec4(-1.0, 0.0, 0.0, 0.0);
    bool _e11 = macro_look_finite(bound_1);
    if (!(!(_e11))) {
        bool _e16 = macro_look_finite(slope_1);
        local_1 = !(_e16);
    } else {
        local_1 = true;
    }
    bool _e19 = local_1;
    if (!(_e19)) {
        bool _e23 = macro_look_finite(rise_1);
        local_2 = !(_e23);
    } else {
        local_2 = true;
    }
    bool _e26 = local_2;
    if (!(_e26)) {
        bool _e30 = macro_look_finite(speed_1);
        local_3 = !(_e30);
    } else {
        local_3 = true;
    }
    bool _e33 = local_3;
    if (!(_e33)) {
        bool _e37 = macro_look_finite(max_ray_1);
        local_4 = !(_e37);
    } else {
        local_4 = true;
    }
    bool _e40 = local_4;
    if (!(_e40)) {
        bool _e44 = macro_look_finite(error_1);
        local_5 = !(_e44);
    } else {
        local_5 = true;
    }
    bool _e47 = local_5;
    if (_e47) {
        return none_1;
    }
    if ((((!((((bound_1 > 0.0) && (rise_1 > 0.0)) && (max_ray_1 > 0.0))) || (slope_1 < 0.0)) || (speed_1 < 0.0)) || (error_1 < 0.0))) {
        return none_1;
    }
    float limit_1 = (((bound_1 + (4.0 * error_1)) * 1.0001) / rise_1);
    float fast_1 = (((slope_1 * speed_1) + rise_1) * 1.0001);
    float exact_1 = max((limit_1 * 0.0001), ((8.0 * error_1) / rise_1));
    if (!(!((((((limit_1 > 0.0) && (limit_1 < (max_ray_1 * 0.99999))) && (fast_1 > 0.0)) && (exact_1 > 0.0)) && (exact_1 <= (limit_1 * 0.01)))))) {
        bool _e102 = macro_look_finite(limit_1);
        local_6 = !(_e102);
    } else {
        local_6 = true;
    }
    bool _e105 = local_6;
    if (!(_e105)) {
        bool _e109 = macro_look_finite(fast_1);
        local_7 = !(_e109);
    } else {
        local_7 = true;
    }
    bool _e112 = local_7;
    if (!(_e112)) {
        bool _e116 = macro_look_finite(exact_1);
        local_8 = !(_e116);
    } else {
        local_8 = true;
    }
    bool _e119 = local_8;
    if (_e119) {
        return none_1;
    }
    return vec4(limit_1, fast_1, error_1, exact_1);
}
#endif

#if (NEMI_LAND_GRAINS == 3) && (NEMI_LAND_GRAINS >= 1)
S6_Ray prepared_rest(highp sampler2D charts_1, highp sampler2D near_map_1, uint outside_1, S4_Cell c_1, ivec2 at_1, ivec4 control_1, ivec4 origin_1, float strength_1, ivec4 level_1, vec4 atlas_1, ivec4 mask_1, float eye_height_1, vec3 place_1, vec3 n_1, vec3 px_1, vec3 py_1, vec3 old_1, float old_x_1, float old_y_1, vec3 eye_1, S6_Grain ga_1, S6_Grain gb_1) {
    S6_Ray r_1 = S6_Ray(false, S6_Layer(false, vec4(0.0), vec2(0.0), vec2(0.0), vec2(0.0), ivec2(0), ivec2(0), 0, 0, 0u, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0), S6_Layer(false, vec4(0.0), vec2(0.0), vec2(0.0), vec2(0.0), ivec2(0), ivec2(0), 0, 0, 0u, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0), vec3(0.0), vec3(0.0), vec4(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, false, false, false, 0.0, 0.0);
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool local_4 = false;
    bool local_5 = false;
    bool local_6 = false;
    bool local_7 = false;
    bool local_8 = false;
    bool local_9 = false;
    int k_1 = 0;
    float own_slope_1 = 0.0;
    bool local_10 = false;
    float far_1 = 0.0;
    bool local_11 = false;
    bool local_12 = false;
    vec3 old_n_1 = vec3(0.0);
    S6_Ray _e22 = no_ray();
    r_1 = _e22;
    if (!(((((((((level_1.w != 0) || (mask_1.w <= 0)) || (atlas_1.w != 0.0)) || (mask_1.x <= 0)) || (level_1.z <= 0)) || (ga_1.pigment.z != 2.0)) || !(((ga_1.pigment.w > 0.0) && (ga_1.pigment.w <= 1.0)))) || (n_1.y <= 0.6)))) {
        bool _e66 = on_near_map(control_1, at_1);
        local_1 = !(_e66);
    } else {
        local_1 = true;
    }
    bool _e69 = local_1;
    if (_e69) {
        S6_Ray _e70 = r_1;
        return _e70;
    }
    bool _e71 = macro_look_finite3_(place_1);
    if (!(!(_e71))) {
        bool _e76 = macro_look_finite3_(old_1);
        local_2 = !(_e76);
    } else {
        local_2 = true;
    }
    bool _e79 = local_2;
    if (!(_e79)) {
        bool _e83 = macro_look_finite3_(n_1);
        local_3 = !(_e83);
    } else {
        local_3 = true;
    }
    bool _e86 = local_3;
    if (!(_e86)) {
        bool _e90 = macro_look_finite3_(px_1);
        local_4 = !(_e90);
    } else {
        local_4 = true;
    }
    bool _e93 = local_4;
    if (!(_e93)) {
        bool _e97 = macro_look_finite3_(py_1);
        local_5 = !(_e97);
    } else {
        local_5 = true;
    }
    bool _e100 = local_5;
    if (!(_e100)) {
        bool _e104 = macro_look_finite(old_x_1);
        local_6 = !(_e104);
    } else {
        local_6 = true;
    }
    bool _e107 = local_6;
    if (!(_e107)) {
        bool _e111 = macro_look_finite(old_y_1);
        local_7 = !(_e111);
    } else {
        local_7 = true;
    }
    bool _e114 = local_7;
    if (_e114) {
        S6_Ray _e115 = r_1;
        return _e115;
    }
    vec2 p_1 = place_1.xz;
    bool _e118 = is_mixed(c_1);
    r_1.is_mixed = _e118;
    r_1.plain = c_1.plain;
    bool _e124 = r_1.is_mixed;
    r_1.share = (_e124 ? c_1.share : 0.0);
    bool _e129 = r_1.is_mixed;
    r_1.strength = (_e129 ? strength_1 : 0.0);
    float _e133 = r_1.strength;
    float _e137 = r_1.strength;
    if (!(((_e133 >= 0.0) && (_e137 <= 8.0)))) {
        S6_Ray _e142 = r_1;
        return _e142;
    }
    S6_Layer _e152 = placed(charts_1, ((c_1.share >= 1.0) ? c_1.top : c_1.base), c_1, p_1, px_1.xz, py_1.xz, ga_1);
    r_1.a = _e152;
    S6_Layer _e155 = r_1.a;
    r_1.b = _e155;
    bool _e157 = r_1.is_mixed;
    if (_e157) {
        if ((((gb_1.pigment.z != 2.0) || (gb_1.pigment.w != ga_1.pigment.w)) || (gb_1.shape.w != ga_1.shape.w))) {
            S6_Ray _e174 = r_1;
            return _e174;
        }
        S6_Layer _e179 = placed(charts_1, c_1.top, c_1, p_1, px_1.xz, py_1.xz, gb_1);
        r_1.b = _e179;
    }
    bool _e182 = r_1.a.good;
    bool _e186 = r_1.b.good;
    if ((!(_e182) || !(_e186))) {
        S6_Ray _e189 = r_1;
        return _e189;
    }
    float _e199 = r_1.a.raw_bound;
    float _e208 = r_1.a.often;
    r_1.a.slope = ((((ga_1.grain.y + ga_1.grain.z) + (c_1.plain ? 0.0 : (1.5 * _e199))) * _e208) * 1.0001);
    float _e216 = r_1.a.slope;
    r_1.b.slope = _e216;
    bool _e218 = r_1.is_mixed;
    if (_e218) {
        float _e228 = r_1.b.raw_bound;
        float _e237 = r_1.b.often;
        r_1.b.slope = ((((gb_1.grain.y + gb_1.grain.z) + (c_1.plain ? 0.0 : (1.5 * _e228))) * _e237) * 1.0001);
    }
    float _e243 = r_1.a.slope;
    bool _e244 = macro_look_finite(_e243);
    if (!(!(_e244))) {
        float _e251 = r_1.b.slope;
)"
R"(        bool _e252 = macro_look_finite(_e251);
        local_8 = !(_e252);
    } else {
        local_8 = true;
    }
    bool _e255 = local_8;
    if (_e255) {
        S6_Ray _e256 = r_1;
        return _e256;
    }
    int rim_1 = int(ga_1.shape.w);
    int side_1 = int(atlas_1.z);
    if ((((rim_1 < 1) || (rim_1 > 8)) || (side_1 < 17))) {
        S6_Ray _e270 = r_1;
        return _e270;
    }
    ivec2 point_1 = ivec2(ivec2(floor(old_1.xy)));
    if (((min(point_1.x, point_1.y) < rim_1) || (max(point_1.x, point_1.y) >= ((side_1 - 1) - rim_1)))) {
        S6_Ray _e287 = r_1;
        return _e287;
    }
    int kept_1 = (rim_1 * level_1.z);
    ivec2 _e293 = (mask_1.yz + (point_1 * level_1.z));
    ivec2 _e295 = ivec2(mask_1.x);
    ivec2 phase_1 = (_e293 - _e295 * (_e293 / _e295));
    if (!((min(phase_1.x, phase_1.y) < kept_1))) {
        local_9 = ((max(phase_1.x, phase_1.y) + level_1.z) >= ((mask_1.x - kept_1) + 1));
    } else {
        local_9 = true;
    }
    bool _e315 = local_9;
    if (_e315) {
        S6_Ray _e316 = r_1;
        return _e316;
    }
    uint _e318 = near_word(near_map_1, at_1, control_1.z);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e378 = k_1;
            k_1 = (_e378 + 1);
        }
        loop_init_1 = false;
        int _e322 = k_1;
        if ((_e322 < 4)) {
        } else {
            break;
        }
        {
            int _e325 = k_1;
            int _e328 = k_1;
            ivec2 cm_1 = ((level_1.xy + ((point_1 + ivec2((_e325 & 1), (_e328 >> 1u))) * level_1.z)) + origin_1.zw);
            ivec2 _e340 = part_of(cm_1, control_1.w);
            ivec2 there_1 = (origin_1.xy + _e340);
            bool _e344 = is_near(there_1, control_1.xy, control_1.z);
            if (!(_e344)) {
                S6_Ray _e346 = r_1;
                return _e346;
            }
            uint _e348 = near_word(near_map_1, there_1, control_1.z);
            if ((_e348 != _e318)) {
                S6_Ray _e350 = r_1;
                return _e350;
            }
            ivec2 _e359 = rest_of(cm_1, control_1.w);
            vec2 from_1 = ((vec2(vec2((there_1 - control_1.xy))) * float(control_1.w)) + vec2(vec2(_e359)));
            vec2 rest_1 = min(from_1, (vec2((float(control_1.z) * float(control_1.w))) - from_1));
            if ((min(rest_1.x, rest_1.y) < float(kept_1))) {
                S6_Ray _e376 = r_1;
                return _e376;
            }
        }
    }
    float _e382 = r_1.a.often;
    int _e386 = r_1.a.wide.x;
    int _e390 = r_1.a.wide.y;
    float _e398 = r_1.b.often;
    int _e402 = r_1.b.wide.x;
    int _e406 = r_1.b.wide.y;
    float step_1 = min((1.0 / (_e382 * float(max(_e386, _e390)))), (1.0 / (_e398 * float(max(_e402, _e406)))));
    float _e413 = largest(p_1);
    float error_1 = (max(_e413, max(max(abs(place_1.y), abs(old_1.z)), abs(eye_height_1))) * 2.3841858e-7);
    float _e426 = r_1.a.raw_bound;
    float _e429 = r_1.b.raw_bound;
    float high_1 = (max(_e426, _e429) * ga_1.pigment.w);
    if ((!(((step_1 > 0.0) && (high_1 > 0.0))) || (error_1 >= (min(step_1, high_1) * 0.0625)))) {
        S6_Ray _e445 = r_1;
        return _e445;
    }
    float pixel_1 = max(length(px_1), length(py_1));
    vec2 on_grid_1 = fract(old_1.xy);
    float to_edge_1 = min(min(min(on_grid_1.x, on_grid_1.y), min((1.0 - on_grid_1.x), (1.0 - on_grid_1.y))), (abs((on_grid_1.x - on_grid_1.y)) * 0.70710677));
    vec2 on_cell_1 = fract((((p_1 * 100.0) + vec2(vec2(origin_1.zw))) / vec2(float(control_1.w))));
    float to_other_1 = ((min(min(on_cell_1.x, on_cell_1.y), min((1.0 - on_cell_1.x), (1.0 - on_cell_1.y))) * float(control_1.w)) * 0.01);
    float clear_1 = ((min(((to_edge_1 * float(level_1.z)) * 0.01), to_other_1) - pixel_1) - error_1);
    if (!((clear_1 > 0.0))) {
        S6_Ray _e507 = r_1;
        return _e507;
    }
    float seen_1 = ((1.0 - smoothstep(0.25, 1.0, (max(pixel_1, error_1) / step_1))) * smoothstep(0.0, max((2.0 * step_1), (pixel_1 + error_1)), clear_1));
    if (!((seen_1 > 0.0))) {
        S6_Ray _e525 = r_1;
        return _e525;
    }
    float area_1 = ((px_1.x * py_1.z) - (px_1.z * py_1.x));
    if ((abs(area_1) < (max((length(px_1.xz) * length(py_1.xz)), 1e-30) * 0.0001))) {
        S6_Ray _e544 = r_1;
        return _e544;
    }
    float more_x_1 = (px_1.y - old_x_1);
    float more_y_1 = (py_1.y - old_y_1);
    vec2 flat_slope_1 = (vec2(((more_x_1 * py_1.z) - (more_y_1 * px_1.z)), ((px_1.x * more_y_1) - (py_1.x * more_x_1))) / vec2(area_1));
    bool _e562 = finite2_(flat_slope_1);
    if (!(_e562)) {
        S6_Ray _e564 = r_1;
        return _e564;
    }
    float has_1 = (place_1.y - old_1.z);
    if ((abs(has_1) > (high_1 + (4.0 * error_1)))) {
        S6_Ray _e573 = r_1;
        return _e573;
    }
    r_1.applied = (seen_1 * has_1);
    r_1.scale = (seen_1 * ga_1.pigment.w);
    S6_Toward _e581 = toward_eye(place_1, eye_1, ga_1.view);
    if ((_e581.far < 0.0)) {
        S6_Ray _e585 = r_1;
        return _e585;
    }
    r_1.toward = _e581.way;
    vec3 _e589 = r_1.toward;
    float front_1 = dot(_e589, n_1);
    if ((front_1 < 0.6)) {
        S6_Ray _e593 = r_1;
        return _e593;
    }
    vec3 _e595 = r_1.toward;
    float speed_1 = length(_e595.xz);
    vec3 _e602 = r_1.toward;
    r_1.rise = ((front_1 / n_1.y) + (seen_1 * dot(flat_slope_1, _e602.xz)));
    float _e609 = r_1.a.slope;
    float _e612 = r_1.b.slope;
    own_slope_1 = max(_e609, _e612);
    float _e616 = r_1.strength;
    if ((_e616 > 0.0)) {
        float _e619 = own_slope_1;
        float _e622 = r_1.a.raw_bound;
        float _e625 = r_1.b.raw_bound;
        float _e630 = r_1.strength;
        float _e634 = r_1.a.slope;
        float _e637 = r_1.a.raw_bound;
        float _e643 = r_1.b.slope;
        float _e646 = r_1.b.raw_bound;
        own_slope_1 = (_e619 + ((((_e622 + _e625) * 0.174) * _e630) * ((_e634 / (2.0 * _e637)) + (_e643 / (2.0 * _e646)))));
    }
    float _e653 = own_slope_1;
    float _e655 = r_1.scale;
    float slope_1 = ((_e653 * _e655) * 1.0001);
    float _e660 = r_1.rise;
    if (!(!((_e660 > 0.0)))) {
        bool _e667 = macro_look_finite(slope_1);
        local_10 = !(_e667);
    } else {
        local_10 = true;
    }
    bool _e670 = local_10;
    if (_e670) {
        S6_Ray _e671 = r_1;
        return _e671;
    }
    r_1.bound = (((high_1 + abs(has_1)) + (4.0 * error_1)) * seen_1);
    float _e681 = r_1.rise;
    r_1.steady = (_e681 > ((1.1 * slope_1) * speed_1));
    bool _e687 = r_1.steady;
    if (_e687) {
        float _e690 = r_1.bound;
        float _e694 = r_1.rise;
        r_1.limit = min(((_e690 * 1.0001) / _e694), (_e581.far * 0.99999));
        if ((speed_1 > 0.0)) {
            float _e704 = r_1.limit;
            r_1.limit = min(_e704, ((clear_1 * 0.999) / speed_1));
        }
    } else {
        far_1 = _e581.far;
        if ((speed_1 > 0.0)) {
            float _e713 = far_1;
            far_1 = min(_e713, ((clear_1 * 0.999) / speed_1));
        }
        float _e722 = r_1.a.often;
        float _e725 = r_1.b.often;
        float place_error_1 = ((4.0 * error_1) + (2e-6 / min(_e722, _e725)));
        float _e732 = r_1.bound;
        float _e734 = r_1.rise;
        float _e735 = far_1;
        float _e737 = r_1.bound;
        float _e745 = r_1.rise;
        vec4 _e749 = search_plan(_e732, slope_1, _e734, speed_1, _e735, (((_e737 * 2e-6) + (place_error_1 * slope_1)) + ((4.0 * error_1) * (_e745 + seen_1))));
        r_1.search = _e749;
        float _e753 = r_1.search.x;
        r_1.limit = _e753;
    }
    float _e755 = r_1.limit;
    if (!(!((_e755 > 0.0)))) {
        float _e763 = r_1.limit;
        bool _e764 = macro_look_finite(_e763);
        local_11 = !(_e764);
    } else {
        local_11 = true;
    }
    bool _e767 = local_11;
    if (_e767) {
        S6_Ray _e768 = r_1;
        return _e768;
    }
    S6_Layer _e770 = r_1.a;
    vec2 _e771 = layer_uv(_e770, p_1);
    float _e772 = largest(_e771);
    float _e775 = r_1.a.often;
    float _e778 = r_1.limit;
    if (!(((_e772 + ((_e775 * speed_1) * _e778)) >= 1024.0))) {
        S6_Layer _e787 = r_1.b;
        vec2 _e788 = layer_uv(_e787, p_1);
        float _e789 = largest(_e788);
        float _e792 = r_1.b.often;
        float _e795 = r_1.limit;
        local_12 = ((_e789 + ((_e792 * speed_1) * _e795)) >= 1024.0);
    } else {
        local_12 = true;
    }
    bool _e801 = local_12;
    if (_e801) {
        S6_Ray _e802 = r_1;
        return _e802;
    }
    old_n_1 = normalize(cross(vec3(px_1.x, old_x_1, px_1.z), vec3(py_1.x, old_y_1, py_1.z)));
    float _e813 = old_n_1.y;
    if ((_e813 < 0.0)) {
        vec3 _e816 = old_n_1;
        old_n_1 = -(_e816);
    }
    vec3 _e818 = old_n_1;
    bool _e819 = macro_look_finite3_(_e818);
    float _e822 = old_n_1.y;
    if ((!(_e819) || (_e822 <= 0.6))) {
        S6_Ray _e826 = r_1;
        return _e826;
    }
    vec3 _e828 = old_n_1;
    r_1.normal = normalize(mix(n_1, _e828, seen_1));
    vec3 _e833 = r_1.normal;
    bool _e834 = macro_look_finite3_(_e833);
    r_1.good = _e834;
    S6_Ray _e835 = r_1;
    return _e835;
}
#endif

uint hash(ivec2 site_1, uint seed_1) {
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

vec2 turned(vec2 p_1, int turn_1) {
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

S5_Tap tap(ivec2 anchor_1, vec2 uv_1, vec2 dx_1, vec2 dy_1, uint slot_1, bool plain_1, int i_1) {
    ivec2 ahead_1 = ivec2(ivec2(floor((uv_1 / vec2(4.0)))));
    vec2 at_1 = (uv_1 - (vec2(vec2(ahead_1)) * 4.0));
    if (plain_1) {
        return S5_Tap(at_1, dx_1, dy_1, ((i_1 == 0) ? 1.0 : 0.0), 0);
    }
    ivec2 corner_1 = ivec2((i_1 & 1), (i_1 >> 1u));
    vec2 f_1 = smoothstep(vec2(0.0), vec2(4.0), at_1);
    uint _e37 = hash(((anchor_1 + ahead_1) + corner_1), slot_1);
    int turn_1 = int((_e37 & 3u));
    vec2 off_1 = (vec2(float(((_e37 >> 8u) & 255u)), float(((_e37 >> 16u) & 255u))) / vec2(256.0));
    vec2 _e60 = turned((at_1 - (vec2(vec2(corner_1)) * 4.0)), turn_1);
    vec2 _e62 = turned(dx_1, turn_1);
    vec2 _e63 = turned(dy_1, turn_1);
    return S5_Tap((_e60 + off_1), _e62, _e63, (((corner_1.x == 0) ? (1.0 - f_1.x) : f_1.x) * ((corner_1.y == 0) ? (1.0 - f_1.y) : f_1.y)), turn_1);
}

#if ((NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))) || ((!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (!defined(NEMI_NO_LIGHT_GRID)) && (defined(NEMI_LAND_LAMPS)))
float texel(highp sampler2DArray atlas_1, int layer_1, ivec2 cell_1, ivec2 wide_1, float bound_1) {
    ivec2 _e7 = (cell_1 + (wide_1 * 64));
    vec4 _e10 = texelFetch(atlas_1, ivec3((_e7 - wide_1 * (_e7 / wide_1)), layer_1), 0);
    vec2 bytes_1 = floor(((_e10.xy * 255.0) + vec2(0.5)));
    return (clamp((((bytes_1.x * 256.0) + bytes_1.y) - 32768.0), -32767.0, 32767.0) * (bound_1 / 32767.0));
}
#endif

#if ((NEMI_LAND_GRAINS == 3) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))) || ((!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE)))
float old_byte(highp sampler2DArray atlas_1, int layer_1, ivec2 cell_1, ivec2 wide_1) {
    float _e5 = texel(atlas_1, layer_1, cell_1, wide_1, 1.0);
    return (floor(((clamp(((_e5 * 0.5) + 0.5), 0.0, 1.0) * 255.0) + 0.5)) / 255.0);
}
#endif

)"
R"(#if ((NEMI_LAND_GRAINS == 3) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))) || ((!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE)))
float layer_bytes(highp sampler2DArray atlas_1, S6_Layer l_1, bool plain_1, vec2 p_1) {
    float h_1 = 0.0;
    int i_1 = 0;
    vec2 _e4 = layer_uv(l_1, p_1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e71 = i_1;
            i_1 = (_e71 + 1);
        }
        loop_init_1 = false;
        int _e10 = i_1;
        if ((_e10 < 4)) {
        } else {
            break;
        }
        {
            int _e18 = i_1;
            S5_Tap _e19 = tap(l_1.anchor, _e4, vec2(0.0), vec2(0.0), l_1.number, plain_1, _e18);
            if ((_e19.weight <= 0.0)) {
                continue;
            }
            vec2 at_1 = ((fract(_e19.uv) * vec2(vec2(l_1.wide))) - vec2(0.5));
            ivec2 cell_1 = ivec2(ivec2(floor(at_1)));
            vec2 f_1 = fract(at_1);
            float _e36 = h_1;
            float _e40 = old_byte(atlas_1, l_1.layer, cell_1, l_1.wide);
            float _e47 = old_byte(atlas_1, l_1.layer, (cell_1 + ivec2(1, 0)), l_1.wide);
            float _e56 = old_byte(atlas_1, l_1.layer, (cell_1 + ivec2(0, 1)), l_1.wide);
            float _e63 = old_byte(atlas_1, l_1.layer, (cell_1 + ivec2(1, 1)), l_1.wide);
            h_1 = (_e36 + (_e19.weight * mix(mix(_e40, _e47, f_1.x), mix(_e56, _e63, f_1.x), f_1.y)));
        }
    }
    float _e73 = h_1;
    return clamp(_e73, 0.0, 1.0);
}
#endif

float share_by_height(float share_in_1, float a_1, float b_1, float strength_1) {
    float share_1 = clamp(share_in_1, 0.0, 1.0);
    if ((((share_1 == 0.0) || (share_1 == 1.0)) || (strength_1 == 0.0))) {
        return share_1;
    }
    float one_1 = ((1.0 - share_1) * exp2((strength_1 * clamp(a_1, 0.0, 1.0))));
    float two_1 = (share_1 * exp2((strength_1 * clamp(b_1, 0.0, 1.0))));
    return (two_1 / (one_1 + two_1));
}

#if (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))
float between(highp sampler2DArray atlas_1, int layer_1, vec2 uv_1, ivec2 wide_1, float bound_1) {
    vec2 at_1 = ((fract(uv_1) * vec2(vec2(wide_1))) - vec2(0.5));
    ivec2 cell_1 = ivec2(ivec2(floor(at_1)));
    vec2 f_1 = fract(at_1);
    float _e16 = texel(atlas_1, layer_1, cell_1, wide_1, bound_1);
    float _e21 = texel(atlas_1, layer_1, (cell_1 + ivec2(1, 0)), wide_1, bound_1);
    float _e28 = texel(atlas_1, layer_1, (cell_1 + ivec2(0, 1)), wide_1, bound_1);
    float _e33 = texel(atlas_1, layer_1, (cell_1 + ivec2(1, 1)), wide_1, bound_1);
    return mix(mix(_e16, _e21, f_1.x), mix(_e28, _e33, f_1.x), f_1.y);
}
#endif

#if ((NEMI_LAND_GRAINS == 3) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))) || ((!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE)))
vec2 layer_height(highp sampler2DArray atlas_1, highp sampler2DArray heights_1, S6_Layer l_1, bool plain_1, bool mixes_1, vec2 p_1) {
    float h_1 = 0.0;
    float other_1 = 0.0;
    int i_1 = 0;
    vec2 _e7 = layer_uv(l_1, p_1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e52 = i_1;
            i_1 = (_e52 + 1);
        }
        loop_init_1 = false;
        int _e15 = i_1;
        if ((_e15 < 4)) {
        } else {
            break;
        }
        {
            int _e21 = i_1;
            S5_Tap _e22 = tap(l_1.anchor, _e7, l_1.gx, l_1.gy, l_1.number, plain_1, _e21);
            if ((_e22.weight <= 0.0)) {
                continue;
            }
            float _e26 = h_1;
            float _e32 = between(atlas_1, l_1.layer, _e22.uv, l_1.wide, l_1.raw_bound);
            h_1 = (_e26 + (_e22.weight * clamp((_e32 * l_1.amplitude), -(l_1.bound), l_1.bound)));
            if (mixes_1) {
                float _e41 = other_1;
                vec4 _e47 = textureGrad(heights_1, vec3(_e22.uv, l_1.picture), _e22.dx, _e22.dy);
                other_1 = (_e41 + (_e22.weight * _e47.x));
            }
        }
    }
    float _e54 = h_1;
    float _e59 = other_1;
    return vec2(clamp(_e54, -(l_1.bound), l_1.bound), clamp(_e59, 0.0, 1.0));
}
#endif

#if ((NEMI_LAND_GRAINS == 3) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))) || ((!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE)))
float above(highp sampler2DArray atlas_1, highp sampler2DArray heights_1, S6_Ray r_1, vec3 place_1, float t_1, bool rest_1) {
    float h_1 = 0.0;
    float h_2 = 0.0;
    vec2 p_1 = (place_1 + (r_1.toward * t_1)).xz;
    if (rest_1) {
        float _e13 = layer_bytes(atlas_1, r_1.a, r_1.plain, p_1);
        h_1 = (((2.0 * _e13) - 1.0) * r_1.a.raw_bound);
        if (r_1.is_mixed) {
            float _e25 = layer_bytes(atlas_1, r_1.b, r_1.plain, p_1);
            float _e26 = h_1;
            float _e36 = share_by_height(r_1.share, _e13, _e25, r_1.strength);
            h_1 = mix(_e26, (((2.0 * _e25) - 1.0) * r_1.b.raw_bound), _e36);
        }
        float _e39 = h_1;
        return (((r_1.scale * _e39) - r_1.applied) - (r_1.rise * t_1));
    }
    vec2 _e51 = layer_height(atlas_1, heights_1, r_1.a, r_1.plain, (r_1.strength > 0.0), p_1);
    h_2 = _e51.x;
    if (r_1.is_mixed) {
        vec2 _e60 = layer_height(atlas_1, heights_1, r_1.b, r_1.plain, (r_1.strength > 0.0), p_1);
        float _e67 = share_by_height(r_1.share, _e51.y, _e60.y, r_1.strength);
        h_2 = clamp(mix(_e51.x, _e60.x, _e67), -(r_1.bound), r_1.bound);
    }
    float _e73 = h_2;
    return (_e73 - (r_1.rise * t_1));
}
#endif

#if (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))
float depth_at(mat4x4 view_projection_1, vec3 place_1, vec3 from_1, float mesh_depth_1, float from_zero_1) {
    bool local_1 = false;
    float depth_1 = 0.0;
    bool _e5 = macro_look_finite3_(place_1);
    if ((!(_e5) || (dot((place_1 - from_1), (place_1 - from_1)) <= 0.0))) {
        return -1000000.0;
    }
    vec4 clip_1 = (view_projection_1 * vec4(place_1, 1.0));
    bool _e18 = macro_look_finite3_(clip_1.xyz);
    if (!(!(_e18))) {
        bool _e24 = macro_look_finite(clip_1.w);
        local_1 = !(_e24);
    } else {
        local_1 = true;
    }
    bool _e27 = local_1;
    if ((_e27 || !((clip_1.w > 0.0)))) {
        return -1000000.0;
    }
    depth_1 = (clip_1.z / clip_1.w);
    if ((from_zero_1 < 0.5)) {
        float _e40 = depth_1;
        depth_1 = ((_e40 * 0.5) + 0.5);
    }
    float _e45 = depth_1;
    float _e48 = depth_1;
    if (!(((_e45 >= 0.0) && (_e48 <= mesh_depth_1)))) {
        return -1000000.0;
    }
    float _e53 = depth_1;
    return _e53;
}
#endif

#if ((NEMI_LAND_GRAINS == 3) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))) || ((!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE)))
S9_Hit trace_layers(highp sampler2DArray atlas_1, highp sampler2DArray heights_1, S6_Ray r_1, vec3 place_1, vec3 n_1, float mesh_depth_1, mat4x4 view_projection_1, float from_zero_1, bool rest_1) {
    S9_Hit hit_1 = S9_Hit(vec3(0.0), vec3(0.0), vec3(0.0), vec2(0.0), 0.0, false, false, false, 0.0, ivec2(0), vec2(0.0), 0.0, 0.0, 0.0, false, 0.0);
    float lo_1 = 0.0;
    float hi_1 = 0.0;
    int i_1 = 0;
    vec4 waiting_1[24] = vec4[24](vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
    int count_1 = 0;
    vec4 span_1 = vec4(0.0);
    float farthest_1 = -1.0;
    bool complete_1 = false;
    int i_2 = 0;
    S9_Hit _e11 = missed(place_1, n_1, place_1.xz, mesh_depth_1);
    hit_1 = _e11;
    hit_1.trace_complete = false;
    float _e16 = above(atlas_1, heights_1, r_1, place_1, 0.0, rest_1);
    bool _e17 = macro_look_finite(_e16);
    if (!(_e17)) {
        S9_Hit _e19 = hit_1;
        return _e19;
    }
    if ((r_1.steady && (_e16 <= 0.0))) {
        hit_1.trace_complete = true;
        S9_Hit _e26 = hit_1;
        return _e26;
    }
    float _e28 = above(atlas_1, heights_1, r_1, place_1, r_1.limit, rest_1);
    bool _e29 = macro_look_finite(_e28);
    if ((!(_e29) || (_e28 > 0.0))) {
        S9_Hit _e34 = hit_1;
        return _e34;
    }
    if (r_1.steady) {
        hi_1 = r_1.limit;
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e62 = i_1;
                i_1 = (_e62 + 1);
            }
            loop_init_1 = false;
            int _e43 = i_1;
            if ((_e43 < 18)) {
            } else {
                break;
            }
            {
                float _e45 = lo_1;
                float _e46 = hi_1;
                float mid_1 = ((_e45 + _e46) * 0.5);
                float _e50 = lo_1;
                float _e52 = hi_1;
                if (((mid_1 <= _e50) || (mid_1 >= _e52))) {
                    break;
                }
                float _e55 = above(atlas_1, heights_1, r_1, place_1, mid_1, rest_1);
                bool _e56 = macro_look_finite(_e55);
                if (!(_e56)) {
                    S9_Hit _e58 = hit_1;
                    return _e58;
                }
                if ((_e55 > 0.0)) {
                    lo_1 = mid_1;
                } else {
                    hi_1 = mid_1;
                }
            }
        }
        float _e64 = hi_1;
        float _e65 = lo_1;
        if (((_e64 - _e65) > (r_1.limit * 1e-5))) {
            S9_Hit _e71 = hit_1;
            return _e71;
        }
    } else {
        float fast_1 = r_1.search.y;
        float error_1 = r_1.search.z;
        float exact_1 = r_1.search.w;
        if ((_e28 >= -(error_1))) {
            S9_Hit _e80 = hit_1;
            return _e80;
        }
        span_1 = vec4(0.0, r_1.search.x, _e16, _e28);
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e271 = i_2;
                i_2 = (_e271 + 1);
            }
            loop_init_2 = false;
            int _e145 = i_2;
            if ((_e145 < 128)) {
            } else {
                break;
            }
            {
                float _e147 = farthest_1;
                float _e150 = farthest_1;
                float _e152 = span_1.y;
                if (((_e147 >= 0.0) && ((_e150 - _e152) > exact_1))) {
                    break;
                }
                float _e157 = span_1.z;
                float _e159 = span_1.w;
                float _e162 = span_1.z;
                float _e164 = span_1.w;
                float _e167 = span_1.y;
                float _e169 = span_1.x;
                float most_1 = (max(max(_e157, _e159), (0.5 * ((_e162 + _e164) + (fast_1 * (_e167 - _e169))))) + error_1);
                bool _e177 = macro_look_finite(most_1);
                if (!(_e177)) {
                    break;
                }
                if ((most_1 >= 0.0)) {
                    float _e182 = span_1.x;
                    float _e184 = span_1.y;
                    float _e186 = span_1.x;
                    float mid_2 = (_e182 + ((_e184 - _e186) * 0.5));
                    float _e192 = span_1.y;
                    float _e194 = span_1.x;
                    float _e200 = span_1.x;
                    float _e204 = span_1.y;
                    if (((((_e192 - _e194) <= (exact_1 * 0.25)) || (mid_2 <= _e200)) || (mid_2 >= _e204))) {
                        float _e207 = farthest_1;
                        if ((_e207 < 0.0)) {
                            float _e211 = span_1.y;
                            farthest_1 = _e211;
                        }
                        float _e213 = span_1.x;
                        float _e215 = span_1.z;
                        float _e220 = span_1.y;
                        float _e222 = span_1.w;
)"
R"(                        float sure_1 = ((_e222 > error_1) ? _e220 : ((_e215 > error_1) ? _e213 : -1.0));
                        float _e227 = farthest_1;
                        float _e230 = farthest_1;
                        if ((((sure_1 > 0.0) && (_e227 > sure_1)) && ((_e230 - sure_1) <= exact_1))) {
                            lo_1 = sure_1;
                            complete_1 = true;
                            break;
                        }
                    } else {
                        int _e235 = count_1;
                        if ((_e235 >= 24)) {
                            break;
                        }
                        float _e238 = above(atlas_1, heights_1, r_1, place_1, mid_2, rest_1);
                        bool _e239 = macro_look_finite(_e238);
                        if (!(_e239)) {
                            break;
                        }
                        int _e241 = count_1;
                        float _e244 = span_1.x;
                        float _e246 = span_1.z;
                        waiting_1[_e241] = vec4(_e244, mid_2, _e246, _e238);
                        int _e248 = count_1;
                        count_1 = (_e248 + 1);
                        float _e252 = span_1.y;
                        float _e254 = span_1.w;
                        span_1 = vec4(mid_2, _e252, _e238, _e254);
                        continue;
                    }
                }
                int _e256 = count_1;
                if ((_e256 == 0)) {
                    float _e260 = farthest_1;
                    hit_1.trace_complete = (_e260 < 0.0);
                    S9_Hit _e263 = hit_1;
                    return _e263;
                }
                int _e264 = count_1;
                count_1 = (_e264 - 1);
                int _e267 = count_1;
                vec4 _e269 = waiting_1[_e267];
                span_1 = _e269;
            }
        }
        bool _e273 = complete_1;
        if (!(_e273)) {
            S9_Hit _e275 = hit_1;
            return _e275;
        }
    }
    hit_1.trace_complete = true;
    float _e278 = lo_1;
    if (!((_e278 > 0.0))) {
        S9_Hit _e282 = hit_1;
        return _e282;
    }
    float _e284 = lo_1;
    vec3 there_1 = (place_1 + (r_1.toward * _e284));
    float _e287 = depth_at(view_projection_1, there_1, place_1, mesh_depth_1, from_zero_1);
    if ((_e287 == -1000000.0)) {
        S9_Hit _e290 = hit_1;
        return _e290;
    }
    hit_1.position = there_1;
    hit_1.normal = r_1.normal;
    hit_1.uv = there_1.xz;
    hit_1.depth = _e287;
    hit_1.hit = true;
    float _e300 = lo_1;
    hit_1.ray_metres = _e300;
    hit_1.visibility = 1.0;
    S9_Hit _e303 = hit_1;
    return _e303;
}
#endif

#if NEMI_LAND_GRAINS >= 1
bool is_simple(S4_Cell c_1) {
    bool local_1 = false;
    if ((c_1.plain && (c_1.scale == 3u))) {
        bool _e8 = is_mixed(c_1);
        local_1 = !(_e8);
    } else {
        local_1 = false;
    }
    bool _e11 = local_1;
    return _e11;
}
#endif

#if (!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1)
S6_Layer mixed_layer(highp sampler2D charts_1, int picture_1, uint number_var_1, S4_Cell c_1, vec2 p_1, vec2 dx_1, vec2 dy_1, float pixel_1, float error_1, S6_Grain g_1) {
    S6_Layer l_1 = S6_Layer(false, vec4(0.0), vec2(0.0), vec2(0.0), vec2(0.0), ivec2(0), ivec2(0), 0, 0, 0u, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    bool local_1 = false;
    bool local_2 = false;
    S6_Layer _e10 = placed(charts_1, number_var_1, c_1, p_1, dx_1, dy_1, g_1);
    l_1 = _e10;
    bool _e13 = l_1.good;
    if (!(_e13)) {
        S6_Layer _e15 = l_1;
        return _e15;
    }
    l_1.good = false;
    l_1.picture = picture_1;
    float scale_1 = exp2(((3.0 - float(c_1.scale)) * 0.5));
    int _e30 = l_1.wide.x;
    int _e37 = l_1.wide.y;
    float step_1 = (min((g_1.metric.x / float(_e30)), (g_1.metric.y / float(_e37))) * scale_1);
    if ((!((step_1 > 0.0)) || (error_1 >= (step_1 * 0.125)))) {
        S6_Layer _e49 = l_1;
        return _e49;
    }
    l_1.amplitude = (scale_1 * (1.0 - smoothstep(0.25, 1.0, (max(pixel_1, error_1) / step_1))));
    float _e61 = l_1.raw_bound;
    float _e63 = l_1.amplitude;
    l_1.bound = (_e61 * min(1.0, _e63));
    float _e74 = l_1.amplitude;
    float _e77 = l_1.bound;
    float _e85 = l_1.often;
    l_1.slope = (((((g_1.grain.y + g_1.grain.z) * _e74) + (c_1.plain ? 0.0 : (1.5 * _e77))) * _e85) * 1.0001);
    float _e100 = l_1.often;
    l_1.mix_slope = ((g_1.shape.w > 0.0) ? ((((2.0 * g_1.shape.w) + (c_1.plain ? 0.0 : 0.75)) * _e100) * 1.0001) : -1.0);
    float _e112 = l_1.bound;
    bool _e113 = macro_look_finite(_e112);
    if (_e113) {
        float _e117 = l_1.slope;
        bool _e118 = macro_look_finite(_e117);
        local_1 = _e118;
    } else {
        local_1 = false;
    }
    bool _e120 = local_1;
    if (_e120) {
        float _e124 = l_1.mix_slope;
        bool _e125 = macro_look_finite(_e124);
        local_2 = _e125;
    } else {
        local_2 = false;
    }
    bool _e127 = local_2;
    l_1.good = _e127;
    S6_Layer _e128 = l_1;
    return _e128;
}
#endif

#if (!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS >= 1)
bool inside_cell(ivec4 control_1, ivec4 origin_1, vec2 p_1, float metres_1) {
    vec2 at_1 = (((p_1 * 100.0) + vec2(vec2(origin_1.zw))) / vec2(float(control_1.w)));
    float rim_1 = (metres_1 / (float(control_1.w) * 0.01));
    bool _e19 = finite2_(at_1);
    if ((!(_e19) || !((rim_1 < 0.5)))) {
        return false;
    }
    vec2 f_1 = fract(at_1);
    return ((((f_1.x > rim_1) && (f_1.y > rim_1)) && (f_1.x < (1.0 - rim_1))) && (f_1.y < (1.0 - rim_1)));
}
#endif

#if (!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1)
S6_Ray prepared(highp sampler2D charts_1, ivec2 pictures_1, S4_Cell c_1, ivec2 at_1, ivec4 control_1, ivec4 origin_1, float strength_1, vec3 place_1, vec3 n_1, vec3 px_1, vec3 py_1, vec3 eye_1, bool sure_1, S6_Grain ga_1, S6_Grain gb_1) {
    S6_Ray r_1 = S6_Ray(false, S6_Layer(false, vec4(0.0), vec2(0.0), vec2(0.0), vec2(0.0), ivec2(0), ivec2(0), 0, 0, 0u, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0), S6_Layer(false, vec4(0.0), vec2(0.0), vec2(0.0), vec2(0.0), ivec2(0), ivec2(0), 0, 0, 0u, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0), vec3(0.0), vec3(0.0), vec4(0.0), 0.0, 0.0, 0.0, 0.0, 0.0, false, false, false, 0.0, 0.0);
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool local_4 = false;
    bool local_5 = false;
    bool local_6 = false;
    float slope_1 = 0.0;
    bool local_7 = false;
    bool local_8 = false;
    bool local_9 = false;
    bool local_10 = false;
    S6_Ray _e15 = no_ray();
    r_1 = _e15;
    if (!((n_1.y <= 0.99))) {
        bool _e23 = on_near_map(control_1, at_1);
        local_1 = !(_e23);
    } else {
        local_1 = true;
    }
    bool _e26 = local_1;
    if (!(_e26)) {
        bool _e30 = macro_look_finite3_(place_1);
        local_2 = !(_e30);
    } else {
        local_2 = true;
    }
    bool _e33 = local_2;
    if (!(_e33)) {
        bool _e37 = macro_look_finite3_(n_1);
        local_3 = !(_e37);
    } else {
        local_3 = true;
    }
    bool _e40 = local_3;
    if (!(_e40)) {
        bool _e44 = macro_look_finite3_(px_1);
        local_4 = !(_e44);
    } else {
        local_4 = true;
    }
    bool _e47 = local_4;
    if (!(_e47)) {
        bool _e51 = macro_look_finite3_(py_1);
        local_5 = !(_e51);
    } else {
        local_5 = true;
    }
    bool _e54 = local_5;
    if (_e54) {
        S6_Ray _e55 = r_1;
        return _e55;
    }
    vec2 p_1 = place_1.xz;
    float pixel_1 = max(length(px_1), length(py_1));
    float _e60 = largest(p_1);
    float error_1 = (_e60 * 2.3841858e-7);
    bool _e64 = is_mixed(c_1);
    r_1.is_mixed = _e64;
    r_1.plain = c_1.plain;
    bool _e70 = r_1.is_mixed;
    r_1.share = (_e70 ? c_1.share : 0.0);
    bool _e75 = r_1.is_mixed;
    r_1.strength = (_e75 ? strength_1 : 0.0);
    r_1.scale = 1.0;
    float _e81 = r_1.strength;
    float _e85 = r_1.strength;
    if (!(((_e81 >= 0.0) && (_e85 <= 8.0)))) {
        S6_Ray _e90 = r_1;
        return _e90;
    }
    S6_Layer _e101 = mixed_layer(charts_1, pictures_1.x, ((c_1.share >= 1.0) ? c_1.top : c_1.base), c_1, p_1, px_1.xz, py_1.xz, pixel_1, error_1, ga_1);
    r_1.a = _e101;
    S6_Layer _e104 = r_1.a;
    r_1.b = _e104;
    bool _e106 = r_1.is_mixed;
    if (_e106) {
        S6_Layer _e112 = mixed_layer(charts_1, pictures_1.y, c_1.top, c_1, p_1, px_1.xz, py_1.xz, pixel_1, error_1, gb_1);
        r_1.b = _e112;
    }
    bool _e115 = r_1.a.good;
    bool _e119 = r_1.b.good;
    if ((!(_e115) || !(_e119))) {
        S6_Ray _e122 = r_1;
        return _e122;
    }
    float _e124 = r_1.strength;
    if ((_e124 > 0.0)) {
        float _e132 = r_1.a.mix_slope;
        float _e138 = r_1.b.mix_slope;
        local_6 = ((!(sure_1) || (_e132 < 0.0)) || (_e138 < 0.0));
    } else {
        local_6 = false;
    }
    bool _e143 = local_6;
    if (_e143) {
        S6_Ray _e144 = r_1;
        return _e144;
    }
    float _e147 = r_1.a.slope;
    float _e150 = r_1.b.slope;
    slope_1 = max(_e147, _e150);
    float _e154 = r_1.strength;
    if ((_e154 > 0.0)) {
        float _e157 = slope_1;
        float _e160 = r_1.a.bound;
        float _e163 = r_1.b.bound;
        float _e168 = r_1.strength;
        float _e172 = r_1.a.mix_slope;
        float _e175 = r_1.b.mix_slope;
        slope_1 = (_e157 + ((((_e160 + _e163) * 0.174) * _e168) * (_e172 + _e175)));
    }
    float _e182 = r_1.a.bound;
    float _e185 = r_1.b.bound;
    r_1.bound = max(_e182, _e185);
    float _e188 = r_1.bound;
    if (!(!((_e188 > 0.0)))) {
        float _e195 = slope_1;
        bool _e196 = macro_look_finite(_e195);
        local_7 = !(_e196);
    } else {
        local_7 = true;
    }
    bool _e199 = local_7;
    if (_e199) {
        S6_Ray _e200 = r_1;
        return _e200;
    }
    S6_Toward _e202 = toward_eye(place_1, eye_1, ga_1.view);
    if ((_e202.far < 0.0)) {
        S6_Ray _e206 = r_1;
        return _e206;
    }
    r_1.toward = _e202.way;
    vec3 _e210 = r_1.toward;
    float front_1 = dot(_e210, n_1);
    if (!((front_1 >= 0.6))) {
        S6_Ray _e215 = r_1;
        return _e215;
    }
    r_1.normal = n_1;
    r_1.rise = (front_1 / n_1.y);
    vec3 _e221 = r_1.toward;
    float speed_1 = length(_e221.xz);
    float _e226 = r_1.rise;
    float _e227 = slope_1;
    r_1.steady = (_e226 > ((1.1 * _e227) * speed_1));
    bool _e233 = r_1.steady;
    if (_e233) {
        float _e236 = r_1.bound;
        float _e240 = r_1.rise;
        r_1.limit = min(((_e236 * 1.0001) / _e240), (_e202.far * 0.99999));
    } else {
        float _e250 = r_1.a.often;
        float _e253 = r_1.b.often;
        float place_error_1 = ((4.0 * error_1) + (2e-6 / min(_e250, _e253)));
        float _e260 = r_1.bound;
        float _e261 = slope_1;
        float _e263 = r_1.rise;
        float _e266 = r_1.bound;
        float _e269 = slope_1;
        float _e275 = r_1.rise;
        vec4 _e278 = search_plan(_e260, _e261, _e263, speed_1, _e202.far, (((_e266 * 2e-6) + (place_error_1 * _e269)) + ((4.0 * error_1) * _e275)));
        r_1.search = _e278;
        float _e282 = r_1.search.x;
        r_1.limit = _e282;
    }
    float _e284 = r_1.limit;
    if (!(!((_e284 > 0.0)))) {
        float _e292 = r_1.limit;
        bool _e293 = macro_look_finite(_e292);
        local_8 = !(_e293);
    } else {
        local_8 = true;
    }
    bool _e296 = local_8;
    if (_e296) {
        S6_Ray _e297 = r_1;
        return _e297;
    }
    float _e299 = r_1.limit;
    float way_1 = (speed_1 * _e299);
    bool _e304 = inside_cell(control_1, origin_1, p_1, ((way_1 + pixel_1) + error_1));
    if (_e304) {
        S6_Layer _e308 = r_1.a;
        vec2 _e309 = layer_uv(_e308, p_1);
        float _e310 = largest(_e309);
        float _e313 = r_1.a.often;
        local_9 = ((_e310 + (way_1 * _e313)) < 1024.0);
    } else {
        local_9 = false;
    }
)"
R"(    bool _e319 = local_9;
    if (_e319) {
        S6_Layer _e323 = r_1.b;
        vec2 _e324 = layer_uv(_e323, p_1);
        float _e325 = largest(_e324);
        float _e328 = r_1.b.often;
        local_10 = ((_e325 + (way_1 * _e328)) < 1024.0);
    } else {
        local_10 = false;
    }
    bool _e334 = local_10;
    r_1.good = _e334;
    S6_Ray _e335 = r_1;
    return _e335;
}
#endif

#if (!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1)
bool has_both(S6_Grain g_1) {
    return ((g_1.keys.w != 0u) && (g_1.pigment.z == 1.0));
}
#endif

#if (!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1)
S6_Grain below_grains(S6_Grain g_1) {
    S6_Grain h_1 = S6_Grain(vec4(0.0), vec4(0.0), uvec4(0u), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
    bool _e1 = has_both(g_1);
    if (!(_e1)) {
        return g_1;
    }
    h_1 = g_1;
    h_1.grain = vec4(1.0, g_1.detail.zw, g_1.shape.w);
    h_1.shape = vec4(g_1.detail.xy, g_1.shape.z, g_1.pigment.w);
    h_1.pigment.z = 0.0;
    S6_Grain _e22 = h_1;
    return _e22;
}
#endif

Chart chart_of(highp sampler2D charts_1, int slot_1, S4_Cell cell_1, vec2 p_1, vec2 dx_1, vec2 dy_1) {
    int x_1 = (int(((cell_1.turn * 8u) + cell_1.scale)) * 3);
    vec4 rows_1 = texelFetch(charts_1, ivec2(x_1, slot_1), 0);
    vec4 _e21 = texelFetch(charts_1, ivec2((x_1 + 1), slot_1), 0);
    vec2 phase_1 = _e21.xy;
    vec4 tiles_var_1 = texelFetch(charts_1, ivec2((x_1 + 2), slot_1), 0);
    return Chart((phase_1 + vec2(dot(rows_1.xy, p_1), dot(rows_1.zw, p_1))), vec2(dot(rows_1.xy, dx_1), dot(rows_1.zw, dx_1)), vec2(dot(rows_1.xy, dy_1), dot(rows_1.zw, dy_1)), ((ivec2(ivec2(tiles_var_1.xy)) * 65536) + ivec2(ivec2(tiles_var_1.zw))), normalize(rows_1.xy));
}

#if (!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1)
bool heights_fit(S4_Cell c_1, ivec2 at_1, ivec4 control_1, ivec4 origin_1, vec2 p_1, vec2 dx_1, vec2 dy_1, vec3 n_1, S6_Grain h_1, vec2 uv_1, vec2 ux_1, vec2 uy_1) {
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool local_4 = false;
    bool local_5 = false;
    bool local_6 = false;
    bool local_7 = false;
    bool _e12 = is_simple(c_1);
    if (!(((((!(_e12) || (n_1.y <= 0.99)) || (h_1.keys.w == 0u)) || (h_1.keys.z < 2u)) || (h_1.grain.w <= 0.0)))) {
        bool _e36 = on_near_map(control_1, at_1);
        local_1 = !(_e36);
    } else {
        local_1 = true;
    }
    bool _e39 = local_1;
    if (_e39) {
        return false;
    }
    bool _e41 = finite2_(uv_1);
    if (!(!(_e41))) {
        bool _e46 = finite2_(ux_1);
        local_2 = !(_e46);
    } else {
        local_2 = true;
    }
    bool _e49 = local_2;
    if (!(_e49)) {
        bool _e53 = finite2_(uy_1);
        local_3 = !(_e53);
    } else {
        local_3 = true;
    }
    bool _e56 = local_3;
    if (!(_e56)) {
        bool _e60 = finite2_(dx_1);
        local_4 = !(_e60);
    } else {
        local_4 = true;
    }
    bool _e63 = local_4;
    if (!(_e63)) {
        bool _e67 = finite2_(dy_1);
        local_5 = !(_e67);
    } else {
        local_5 = true;
    }
    bool _e70 = local_5;
    if (_e70) {
        return false;
    }
    float _e72 = largest(p_1);
    float error_1 = (_e72 * 2.3841858e-7);
    float texel_var_1 = min((h_1.metric.x / h_1.shape.x), (h_1.metric.y / h_1.shape.y));
    float way_1 = (h_1.grain.w / (0.6 * min(h_1.metric.x, h_1.metric.y)));
    if (((texel_var_1 > 0.0) && (error_1 < (texel_var_1 * 0.125)))) {
        float _e104 = largest(uv_1);
        local_6 = ((_e104 + way_1) < 1024.0);
    } else {
        local_6 = false;
    }
    bool _e109 = local_6;
    if ((_e109 && (max(length(ux_1), length(uy_1)) <= 1.0))) {
        bool _e127 = inside_cell(control_1, origin_1, p_1, (((h_1.grain.w / 0.6) + max(length(dx_1), length(dy_1))) + error_1));
        local_7 = _e127;
    } else {
        local_7 = false;
    }
    bool _e129 = local_7;
    return _e129;
}
#endif

#if (!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))
S15_Chart chart(vec3 position_1, vec3 normal_in_1, vec2 uv_1, vec3 dx_1, vec3 dy_1, vec2 ux_1, vec2 uy_1, vec3 eye_1, bool front_1, vec4 metric_1, vec4 relief_1, vec4 shape_1, vec4 view_1, bool dense_authored_1) {
    vec3 normal_1 = vec3(0.0);
    S15_Chart on_1 = S15_Chart(false, vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), 0.0, vec2(0.0), vec2(0.0), false);
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool local_4 = false;
    bool local_5 = false;
    bool local_6 = false;
    bool local_7 = false;
    vec3 U_1 = vec3(0.0);
    vec3 V_1 = vec3(0.0);
    bool local_8 = false;
    vec3 N_1 = vec3(0.0);
    vec3 toward_1 = vec3(0.0);
    float max_ray_1 = 1000000.0;
    normal_1 = normal_in_1;
    on_1 = S15_Chart(false, vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), 0.0, (ux_1 * metric_1.xy), (uy_1 * metric_1.xy), ((relief_1.x < 0.5) && (relief_1.y >= 1.0)));
    bool fine_chart_1 = on_1.fine;
    bool two_sided_1 = (fine_chart_1 && (shape_1.y > 0.5));
    if (!((!(front_1) && !(two_sided_1)))) {
        bool _e56 = macro_look_finite3_(position_1);
        local_1 = !(_e56);
    } else {
        local_1 = true;
    }
    bool _e59 = local_1;
    if (!(_e59)) {
        vec3 _e63 = normal_1;
        bool _e64 = macro_look_finite3_(_e63);
        local_2 = !(_e64);
    } else {
        local_2 = true;
    }
    bool _e67 = local_2;
    if (!(_e67)) {
        bool _e71 = macro_look_finite3_(dx_1);
        local_3 = !(_e71);
    } else {
        local_3 = true;
    }
    bool _e74 = local_3;
    if (!(_e74)) {
        bool _e78 = macro_look_finite3_(dy_1);
        local_4 = !(_e78);
    } else {
        local_4 = true;
    }
    bool _e81 = local_4;
    if (!(_e81)) {
        bool _e85 = finite2_(uv_1);
        local_5 = !(_e85);
    } else {
        local_5 = true;
    }
    bool _e88 = local_5;
    if (!(_e88)) {
        bool _e92 = finite2_(ux_1);
        local_6 = !(_e92);
    } else {
        local_6 = true;
    }
    bool _e95 = local_6;
    if (!(_e95)) {
        bool _e99 = finite2_(uy_1);
        local_7 = !(_e99);
    } else {
        local_7 = true;
    }
    bool _e102 = local_7;
    if (_e102) {
        S15_Chart _e103 = on_1;
        return _e103;
    }
    vec2 mx_1 = on_1.mx;
    vec2 my_1 = on_1.my;
    float jac_1 = ((mx_1.x * my_1.y) - (mx_1.y * my_1.x));
    float denom_1 = max((length(mx_1) * length(my_1)), 1e-30);
    if ((abs(jac_1) < (denom_1 * 0.0001))) {
        S15_Chart _e124 = on_1;
        return _e124;
    }
    U_1 = (((dx_1 * my_1.y) - (dy_1 * mx_1.y)) / vec3(jac_1));
    V_1 = (((dy_1 * mx_1.x) - (dx_1 * my_1.x)) / vec3(jac_1));
    vec3 _e141 = U_1;
    bool _e142 = macro_look_finite3_(_e141);
    if (!(!(_e142))) {
        vec3 _e147 = V_1;
        bool _e148 = macro_look_finite3_(_e147);
        local_8 = !(_e148);
    } else {
        local_8 = true;
    }
    bool _e151 = local_8;
    if (_e151) {
        S15_Chart _e152 = on_1;
        return _e152;
    }
    vec2 chart_1 = (uv_1 * metric_1.xy);
    float magnitude_1 = max(max(abs(chart_1.x), abs(chart_1.y)), max(max(abs(position_1.x), abs(position_1.y)), abs(position_1.z)));
    float uncertainty_1 = (((4.7683716e-7 * magnitude_1) * (length(mx_1) + length(my_1))) / max(abs(jac_1), 1e-30));
    float tolerance_1 = (fine_chart_1 ? 0.25 : clamp((0.02 + uncertainty_1), 0.02, 0.25));
    vec3 _e186 = U_1;
    vec3 _e187 = U_1;
    vec3 _e193 = V_1;
    vec3 _e194 = V_1;
    vec3 _e201 = U_1;
    vec3 _e202 = V_1;
    if ((((abs((dot(_e186, _e187) - 1.0)) > tolerance_1) || (abs((dot(_e193, _e194) - 1.0)) > tolerance_1)) || (abs(dot(_e201, _e202)) > tolerance_1))) {
        S15_Chart _e207 = on_1;
        return _e207;
    }
    if (!(fine_chart_1)) {
        vec3 _e209 = U_1;
        U_1 = normalize(_e209);
        vec3 _e211 = V_1;
        vec3 _e212 = U_1;
        vec3 _e213 = U_1;
        vec3 _e214 = V_1;
        V_1 = normalize((_e211 - (_e212 * dot(_e213, _e214))));
    }
    vec3 _e219 = U_1;
    vec3 _e220 = U_1;
    float uu_1 = dot(_e219, _e220);
    vec3 _e222 = V_1;
    vec3 _e223 = V_1;
    float vv_1 = dot(_e222, _e223);
    vec3 _e225 = U_1;
    vec3 _e226 = V_1;
    float uv_dot_1 = dot(_e225, _e226);
    float gram_1 = ((uu_1 * vv_1) - (uv_dot_1 * uv_dot_1));
    if (!((gram_1 > 0.4))) {
        S15_Chart _e234 = on_1;
        return _e234;
    }
    vec3 _e235 = U_1;
    vec3 _e236 = U_1;
    vec3 _e238 = V_1;
    vec3 dual_u_1 = (fine_chart_1 ? (((vv_1 * _e236) - (uv_dot_1 * _e238)) / vec3(gram_1)) : _e235);
    vec3 _e244 = V_1;
    vec3 _e245 = V_1;
    vec3 _e247 = U_1;
    vec3 dual_v_1 = (fine_chart_1 ? (((uu_1 * _e245) - (uv_dot_1 * _e247)) / vec3(gram_1)) : _e244);
    vec3 _e253 = U_1;
    vec3 _e254 = V_1;
    N_1 = normalize(cross(_e253, _e254));
    if (!(front_1)) {
        vec3 _e259 = normal_1;
        normal_1 = -(_e259);
    }
    vec3 _e261 = N_1;
    vec3 _e262 = normal_1;
    if ((dot(_e261, _e262) < 0.0)) {
        vec3 _e266 = N_1;
        N_1 = -(_e266);
    }
    vec3 _e268 = N_1;
    vec3 _e269 = normal_1;
    if ((dot(_e268, _e269) < (fine_chart_1 ? 0.8 : 0.995))) {
        S15_Chart _e275 = on_1;
        return _e275;
    }
    toward_1 = (eye_1 - position_1);
    if ((view_1.w > 0.5)) {
        toward_1 = view_1.xyz;
    } else {
        vec3 _e284 = toward_1;
        float distance_1 = length(_e284);
        if (((distance_1 <= 0.0) || (distance_1 > 1e20))) {
            S15_Chart _e291 = on_1;
            return _e291;
        }
        vec3 _e292 = toward_1;
        toward_1 = (_e292 / vec3(distance_1));
        max_ray_1 = distance_1;
    }
    vec3 _e295 = toward_1;
    vec3 _e297 = toward_1;
    vec3 _e299 = toward_1;
    vec3 _e300 = N_1;
    vec3 dir_1 = vec3(dot(_e295, dual_u_1), dot(_e297, dual_v_1), dot(_e299, _e300));
    bool _e303 = macro_look_finite3_(dir_1);
    if ((!(_e303) || (dir_1.z <= (dense_authored_1 ? 0.015 : 0.2)))) {
        S15_Chart _e311 = on_1;
        return _e311;
    }
    on_1.good = true;
    vec3 _e315 = U_1;
    on_1.u = _e315;
    vec3 _e317 = V_1;
    on_1.v = _e317;
    vec3 _e319 = N_1;
    on_1.up = _e319;
    on_1.dual_u = dual_u_1;
    on_1.dual_v = dual_v_1;
    vec3 _e323 = toward_1;
    on_1.toward = _e323;
    on_1.dir = dir_1;
    float _e326 = max_ray_1;
    on_1.max_ray = _e326;
    S15_Chart _e327 = on_1;
    return _e327;
}
#endif

#if (!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))
bool has_layer(highp sampler2DArray atlas_1, int layer_1, ivec2 wide_1) {
    bool local_1 = false;
    ivec2 all_1 = ivec2(uvec2(textureSize(atlas_1, 0).xy));
    if ((layer_1 >= 0)) {
        local_1 = (layer_1 < int(uint(textureSize(atlas_1, 0).z)));
    } else {
        local_1 = false;
    }
    bool _e13 = local_1;
    return ((((_e13 && (wide_1.x <= all_1.x)) && (wide_1.y <= all_1.y)) && (min(wide_1.x, wide_1.y) >= 2)) && (max(wide_1.x, wide_1.y) <= 512));
}
#endif

#if (!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))
float view_angle_fade(float cosine_1) {
    return smoothstep(0.2, 0.6, cosine_1);
}
#endif

#if (!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))
float bounded_height_fade(float footprint_fade_1, vec3 dir_1, float bound_1, vec2 pitch_inv_1, float grain_cell_1, bool dense_authored_1) {
    float scale_1 = 0.0;
    if (!((dir_1.z > (dense_authored_1 ? 0.015 : 0.2)))) {
        return 0.0;
    }
    float _e14 = view_angle_fade(dir_1.z);
    float fade_1 = (footprint_fade_1 * (dense_authored_1 ? smoothstep(0.015, 0.12, dir_1.z) : _e14));
    if (!((fade_1 > 0.0))) {
        return 0.0;
    }
    vec2 travel_1 = (abs(dir_1.xy) * ((bound_1 * fade_1) / dir_1.z));
    scale_1 = (60.0 / max(60.0, dot(travel_1, pitch_inv_1)));
    if ((grain_cell_1 > 0.0)) {
)"
R"(        float limit_1 = (8.0 * grain_cell_1);
        float _e41 = scale_1;
        scale_1 = min(_e41, (limit_1 / max(limit_1, (travel_1.x + travel_1.y))));
    }
    float _e48 = scale_1;
    return (fade_1 * _e48);
}
#endif

#if (!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))
bool height_accept_root(float r_1, float start_1, float dt_1, float max_ray_1) {
    if (!(((r_1 >= -1e-5) && (r_1 <= 1.00001)))) {
        return false;
    }
    float t_1 = (start_1 + (clamp(r_1, 0.0, 1.0) * dt_1));
    return ((t_1 > 0.0) && (t_1 < max_ray_1));
}
#endif

#if (!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))
float height_last_root(float a_in_1, float b_in_1, float c_in_1, float start_1, float dt_1, float max_ray_1) {
    float a_1 = 0.0;
    float b_1 = 0.0;
    float c_1 = 0.0;
    float best_1 = -1.0;
    a_1 = a_in_1;
    b_1 = b_in_1;
    c_1 = c_in_1;
    float _e9 = a_1;
    float _e11 = b_1;
    float _e13 = c_1;
    float scale_1 = max(abs(_e9), max(abs(_e11), abs(_e13)));
    if (!((scale_1 > 0.0))) {
        return -1.0;
    }
    float _e21 = a_1;
    a_1 = (_e21 / scale_1);
    float _e23 = b_1;
    b_1 = (_e23 / scale_1);
    float _e25 = c_1;
    c_1 = (_e25 / scale_1);
    float _e27 = a_1;
    if ((abs(_e27) <= 1e-7)) {
        float _e31 = b_1;
        if ((abs(_e31) <= 1e-7)) {
            return -1.0;
        }
        float _e36 = c_1;
        float _e38 = b_1;
        float r_1 = (-(_e36) / _e38);
        bool _e43 = height_accept_root(r_1, start_1, dt_1, max_ray_1);
        return (_e43 ? clamp(r_1, 0.0, 1.0) : -1.0);
    }
    float _e46 = b_1;
    float _e47 = b_1;
    float _e49 = a_1;
    float _e52 = c_1;
    float disc_1 = ((_e46 * _e47) - ((4.0 * _e49) * _e52));
    if ((disc_1 < 0.0)) {
        return -1.0;
    }
    float s_1 = sqrt(disc_1);
    float _e59 = b_1;
    float _e61 = b_1;
    float q_1 = (-0.5 * (_e59 + ((_e61 < 0.0) ? -(s_1) : s_1)));
    float _e68 = a_1;
    float _e70 = b_1;
    float _e72 = a_1;
    float r_2 = ((q_1 == 0.0) ? (-(_e70) / (2.0 * _e72)) : (q_1 / _e68));
    float _e79 = c_1;
    float r_3 = ((q_1 == 0.0) ? r_2 : (_e79 / q_1));
    bool _e86 = height_accept_root(r_2, start_1, dt_1, max_ray_1);
    if (_e86) {
        best_1 = clamp(r_2, 0.0, 1.0);
    }
    bool _e90 = height_accept_root(r_3, start_1, dt_1, max_ray_1);
    if (_e90) {
        float _e91 = best_1;
        best_1 = max(_e91, clamp(r_3, 0.0, 1.0));
    }
    float _e96 = best_1;
    return _e96;
}
#endif

#if (!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))
S9_Hit trace_heights(vec3 place_1, vec3 n_1, vec3 px_1, vec3 py_1, vec2 uv_1, vec2 ux_1, vec2 uy_1, vec3 eye_1, float mesh_depth_1, mat4x4 view_projection_1, S6_Grain h_1, highp sampler2DArray atlas_1) {
    S9_Hit hit_1 = S9_Hit(vec3(0.0), vec3(0.0), vec3(0.0), vec2(0.0), 0.0, false, false, false, 0.0, ivec2(0), vec2(0.0), 0.0, 0.0, 0.0, false, 0.0);
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    ivec2 cell_1 = ivec2(0);
    float start_1 = 0.0;
    float best_1 = 0.0;
    vec3 best_n_1 = vec3(0.0, 0.0, 1.0);
    bool complete_1 = false;
    int i_1 = 0;
    bool local_4 = false;
    S9_Hit _e12 = missed(place_1, n_1, uv_1, mesh_depth_1);
    hit_1 = _e12;
    S15_Chart _e21 = chart(place_1, n_1, uv_1, px_1, py_1, ux_1, uy_1, eye_1, true, h_1.metric, vec4(1.0), h_1.shape, h_1.view, false);
    int layer_1 = (int(h_1.keys.w) - 1);
    ivec2 wide_1 = ivec2(ivec2(h_1.shape.xy));
    vec2 texels_1 = vec2(vec2(wide_1));
    if (!(!(_e21.good))) {
        bool _e38 = has_layer(atlas_1, layer_1, wide_1);
        local_1 = !(_e38);
    } else {
        local_1 = true;
    }
    bool _e41 = local_1;
    if (!(_e41)) {
        bool _e46 = finite2_((uv_1 * texels_1));
        local_2 = !(_e46);
    } else {
        local_2 = true;
    }
    bool _e49 = local_2;
    if (!(_e49)) {
        float _e54 = largest((uv_1 * texels_1));
        local_3 = (_e54 >= 1048576.0);
    } else {
        local_3 = true;
    }
    bool _e58 = local_3;
    if (_e58) {
        S9_Hit _e59 = hit_1;
        return _e59;
    }
    vec3 dir_1 = _e21.dir;
    float bound_1 = h_1.grain.w;
    vec2 per_metre_1 = (texels_1 / h_1.metric.xy);
    float _e74 = largest((uv_1 * h_1.metric.xy));
    float pixel_1 = max(max(length(_e21.mx), length(_e21.my)), (_e74 * 2.3841858e-7));
    float _e89 = bounded_height_fade((1.0 - smoothstep(0.25, 1.0, (pixel_1 * max(per_metre_1.x, per_metre_1.y)))), dir_1, bound_1, per_metre_1, 0.0, false);
    if (!(((_e89 > 0.0) && (bound_1 > 0.0)))) {
        S9_Hit _e96 = hit_1;
        return _e96;
    }
    vec2 from_1 = ((fract(uv_1) * texels_1) - vec2(0.5));
    vec2 step_1 = (per_metre_1 * dir_1.xy);
    float limit_1 = min(((bound_1 * _e89) / dir_1.z), _e21.max_ray);
    if (!((limit_1 > 0.0))) {
        S9_Hit _e112 = hit_1;
        return _e112;
    }
    cell_1 = ivec2(ivec2(floor(from_1)));
    int _e122 = cell_1.x;
    if (((step_1.x < 0.0) && (from_1.x == float(_e122)))) {
        int _e127 = cell_1.x;
        cell_1.x = (_e127 - 1);
    }
    int _e135 = cell_1.y;
    if (((step_1.y < 0.0) && (from_1.y == float(_e135)))) {
        int _e140 = cell_1.y;
        cell_1.y = (_e140 - 1);
    }
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e336 = i_1;
            i_1 = (_e336 + 1);
        }
        loop_init_1 = false;
        int _e157 = i_1;
        if ((_e157 < 64)) {
        } else {
            break;
        }
        {
            int _e160 = cell_1.x;
            float tx_1 = ((step_1.x == 0.0) ? limit_1 : ((float((_e160 + ((step_1.x > 0.0) ? 1 : 0))) - from_1.x) / step_1.x));
            int _e178 = cell_1.y;
            float ty_1 = ((step_1.y == 0.0) ? limit_1 : ((float((_e178 + ((step_1.y > 0.0) ? 1 : 0))) - from_1.y) / step_1.y));
            float end_1 = min(limit_1, min(tx_1, ty_1));
            float _e197 = start_1;
            if ((end_1 < _e197)) {
                break;
            }
            ivec2 _e199 = cell_1;
            float _e200 = texel(atlas_1, layer_1, _e199, wide_1, bound_1);
            ivec2 _e201 = cell_1;
            float _e206 = texel(atlas_1, layer_1, (_e201 + ivec2(1, 0)), wide_1, bound_1);
            ivec2 _e207 = cell_1;
            float _e212 = texel(atlas_1, layer_1, (_e207 + ivec2(0, 1)), wide_1, bound_1);
            float a_1 = (_e206 - _e200);
            float b_1 = (_e212 - _e200);
            ivec2 _e215 = cell_1;
            float _e220 = texel(atlas_1, layer_1, (_e215 + ivec2(1, 1)), wide_1, bound_1);
            float c_1 = (((_e220 - _e206) - _e212) + _e200);
            float _e224 = start_1;
            float dt_1 = (end_1 - _e224);
            float _e226 = start_1;
            ivec2 _e229 = cell_1;
            vec2 f_1 = ((from_1 + (step_1 * _e226)) - vec2(vec2(_e229)));
            vec2 e_1 = (step_1 * dt_1);
            if ((dt_1 > 0.0)) {
                float _e272 = start_1;
                float _e275 = start_1;
                float _e277 = height_last_root((((_e89 * c_1) * e_1.x) * e_1.y), ((_e89 * (((a_1 * e_1.x) + (b_1 * e_1.y)) + (c_1 * ((f_1.x * e_1.y) + (f_1.y * e_1.x))))) - (dir_1.z * dt_1)), ((_e89 * (((_e200 + (a_1 * f_1.x)) + (b_1 * f_1.y)) + ((c_1 * f_1.x) * f_1.y))) - (dir_1.z * _e272)), _e275, dt_1, _e21.max_ray);
                float _e278 = start_1;
                float t_1 = (_e278 + (_e277 * dt_1));
                float _e283 = best_1;
                if ((((_e277 >= 0.0) && (t_1 > _e283)) && (t_1 < _e21.max_ray))) {
                    vec2 at_1 = clamp((f_1 + (e_1 * _e277)), vec2(0.0), vec2(1.0));
                    best_1 = t_1;
                    best_n_1 = normalize(vec3(((-(_e89) * (a_1 + (c_1 * at_1.y))) * per_metre_1.x), ((-(_e89) * (b_1 + (c_1 * at_1.x))) * per_metre_1.y), 1.0));
                }
            }
            if ((end_1 >= limit_1)) {
                complete_1 = true;
                break;
            }
            if ((tx_1 <= end_1)) {
                int _e317 = cell_1.x;
                cell_1.x = (_e317 + ((step_1.x > 0.0) ? 1 : -1));
            }
            if ((ty_1 <= end_1)) {
                int _e327 = cell_1.y;
                cell_1.y = (_e327 + ((step_1.y > 0.0) ? 1 : -1));
            }
            start_1 = end_1;
        }
    }
    bool _e338 = complete_1;
    if (!(_e338)) {
        hit_1.trace_complete = false;
        S9_Hit _e342 = hit_1;
        return _e342;
    }
    float _e343 = best_1;
    if (!(!((_e343 > 0.0)))) {
        vec3 _e350 = best_n_1;
        bool _e351 = macro_look_finite3_(_e350);
        local_4 = !(_e351);
    } else {
        local_4 = true;
    }
    bool _e354 = local_4;
    if (_e354) {
        S9_Hit _e355 = hit_1;
        return _e355;
    }
    float _e357 = best_1;
    vec3 there_1 = (place_1 + (_e21.toward * _e357));
    float _e362 = depth_at(view_projection_1, there_1, place_1, mesh_depth_1, h_1.shape.z);
    if ((_e362 == -1000000.0)) {
        S9_Hit _e365 = hit_1;
        return _e365;
    }
    hit_1.position = there_1;
    float _e370 = best_n_1.x;
    float _e374 = best_n_1.y;
    float _e379 = best_n_1.z;
    hit_1.normal = normalize((((_e21.u * _e370) + (_e21.v * _e374)) + (_e21.up * _e379)));
    hit_1.depth = _e362;
    hit_1.hit = true;
    float _e387 = best_1;
    hit_1.ray_metres = _e387;
    vec3 _e389 = best_n_1;
    hit_1.local_footprint = (pixel_1 / max(0.05, dot(_e389, dir_1)));
    hit_1.visibility = _e89;
    S9_Hit _e395 = hit_1;
    return _e395;
}
#endif

#if (!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS >= 1)
bool grains_fit(S4_Cell c_1, ivec2 at_1, ivec4 control_1, ivec4 origin_1, vec2 p_1, vec2 dx_1, vec2 dy_1, vec3 n_1, S6_Grain g_1) {
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool local_4 = false;
    bool _e9 = is_simple(c_1);
    if (!(((((!(_e9) || (c_1.turn != 0u)) || (n_1.y <= 0.99999)) || (g_1.grain.x <= 0.0)) || (g_1.keys.z != 3u)))) {
        bool _e32 = on_near_map(control_1, at_1);
        local_1 = !(_e32);
    } else {
        local_1 = true;
    }
    bool _e35 = local_1;
    if (_e35) {
        return false;
    }
    bool _e37 = finite2_(p_1);
    if (!(!(_e37))) {
        bool _e42 = finite2_(dx_1);
        local_2 = !(_e42);
    } else {
        local_2 = true;
    }
    bool _e45 = local_2;
    if (!(_e45)) {
        bool _e49 = finite2_(dy_1);
        local_3 = !(_e49);
    } else {
        local_3 = true;
    }
    bool _e52 = local_3;
    if (_e52) {
        return false;
    }
    float _e54 = largest(p_1);
    float error_1 = (_e54 * 2.3841858e-7);
    if ((error_1 < (g_1.grain.x * 0.125))) {
        bool _e73 = inside_cell(control_1, origin_1, p_1, (((2.0 * g_1.grain.x) + max(length(dx_1), length(dy_1))) + error_1));
        local_4 = _e73;
    } else {
        local_4 = false;
    }
    bool _e75 = local_4;
    return _e75;
}
#endif

#if (!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))
float grain_visibility(float minor_radius_1, float footprint_1, float view_cosine_1, uint grain_layout_1, bool authored_substrate_1) {
    float pixels_1 = ((2.0 * minor_radius_1) / max(footprint_1, 1e-8));
    if ((grain_layout_1 == 10u)) {
        return (smoothstep(0.45, 3.0, pixels_1) * smoothstep(0.015, 0.12, view_cosine_1));
    }
    if ((authored_substrate_1 && (grain_layout_1 == 2u))) {
        return (smoothstep(0.45, 3.0, pixels_1) * smoothstep(0.2, 0.28, view_cosine_1));
    }
    float _e32 = view_angle_fade(view_cosine_1);
    return (smoothstep(2.0, 8.0, pixels_1) * _e32);
}
#endif

#if (NEMI_LAND_GRAINS >= 1) || (defined(NEMI_LAND_LOOK))
ivec2 shifted(uvec4 origin_1, ivec2 cell_1) {
    return ivec2(int((origin_1.x + uint(cell_1.x))), int((origin_1.y + uint(cell_1.y))));
}
#endif

#if (NEMI_LAND_GRAINS >= 1) || (defined(NEMI_LAND_LOOK))
)"
R"(uint mix32_(uint x_in_1) {
    uint x_1 = 0u;
    x_1 = x_in_1;
    uint _e2 = x_1;
    uint _e3 = x_1;
    x_1 = (_e2 ^ (_e3 >> 16u));
    uint _e7 = x_1;
    x_1 = (_e7 * 2146121005u);
    uint _e10 = x_1;
    uint _e11 = x_1;
    x_1 = (_e10 ^ (_e11 >> 15u));
    uint _e15 = x_1;
    x_1 = (_e15 * 2221713035u);
    uint _e18 = x_1;
    uint _e19 = x_1;
    x_1 = (_e18 ^ (_e19 >> 16u));
    uint _e23 = x_1;
    return _e23;
}
#endif

#if (!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))
float random(uint seed_1, ivec2 cell_1, uint channel_1) {
    uint _e5 = mix32_(uint(cell_1.x));
    uint _e11 = mix32_((uint(cell_1.y) ^ 2839729435u));
    uint _e13 = mix32_(channel_1);
    uint _e15 = mix32_((((seed_1 ^ _e5) ^ _e11) ^ _e13));
    return (float((_e15 >> 8u)) * 5.960465e-8);
}
#endif

#if (!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))
vec2 grain_radii(uint seed_1, ivec2 cell_1, uint grain_layout_1, vec4 grain_1, vec4 shape_1) {
    float t_1 = 0.0;
    float _e6 = random(seed_1, cell_1, 3u);
    t_1 = _e6;
    if ((grain_layout_1 >= 4u)) {
        float _e10 = t_1;
        float _e11 = t_1;
        t_1 = (_e10 * (2.0 - _e11));
    }
    float _e17 = t_1;
    float ru_1 = ((0.5 * mix(grain_1.y, grain_1.z, _e17)) / grain_1.x);
    float aspect_upper_1 = (((grain_layout_1 == 5u) || (grain_layout_1 == 6u)) ? min(0.25, (2.0 * shape_1.x)) : 1.0);
    float _e37 = random(seed_1, cell_1, 4u);
    return vec2(ru_1, (ru_1 * mix(shape_1.x, aspect_upper_1, _e37)));
}
#endif

#if (!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))
S9_Hit trace_grains(S9_Hit met_1, vec3 place_1, vec3 n_1, vec3 px_1, vec3 py_1, vec2 uv_1, vec2 ux_1, vec2 uy_1, vec3 eye_1, float mesh_depth_1, mat4x4 view_projection_1, vec2 metric_1, S6_Grain g_1, S6_Lattice lattice_1, highp sampler2DArray atlas_1, S6_Below below_1, bool on_heights_1) {
    bool local_1 = false;
    float top_1 = 0.0;
    float highest_1 = 0.0;
    float seen_1 = 0.0;
    bool local_2 = false;
    ivec2 lo_1 = ivec2(-1);
    ivec2 hi_1 = ivec2(1);
    bool local_3 = false;
    float best_1 = 0.0;
    bool found_1 = false;
    vec3 best_n_1 = vec3(0.0, 0.0, 1.0);
    S9_Hit hit_1 = S9_Hit(vec3(0.0), vec3(0.0), vec3(0.0), vec2(0.0), 0.0, false, false, false, 0.0, ivec2(0), vec2(0.0), 0.0, 0.0, 0.0, false, 0.0);
    int y_1 = 0;
    int x_1 = 0;
    bool local_4 = false;
    float foot_1 = 0.0;
    float h_1 = 0.0;
    bool local_5 = false;
    if (!(met_1.trace_complete)) {
        return met_1;
    }
    vec4 grain_1 = g_1.grain;
    S15_Chart _e29 = chart(place_1, n_1, uv_1, px_1, py_1, ux_1, uy_1, eye_1, true, vec4(metric_1, 0.0, 0.0), vec4(1.0), g_1.shape, g_1.view, false);
    if (!(_e29.good)) {
        return met_1;
    }
    vec3 dir_1 = _e29.dir;
    float max_ray_1 = (_e29.max_ray / grain_1.x);
    vec2 at_1 = (((uv_1 * metric_1) / vec2(grain_1.x)) + lattice_1.phase);
    bool _e42 = finite2_(at_1);
    if (!(!(_e42))) {
        float _e47 = largest(at_1);
        local_1 = (_e47 >= 1048576.0);
    } else {
        local_1 = true;
    }
    bool _e51 = local_1;
    if (_e51) {
        return met_1;
    }
    float _e59 = largest(at_1);
    float footprint_1 = max(max((max(length(_e29.mx), length(_e29.my)) / grain_1.x), (_e59 * 2.3841858e-7)), 1e-8);
    float _e76 = grain_visibility(((0.5 * grain_1.z) / grain_1.x), footprint_1, dir_1.z, 0u, false);
    float high_1 = ((grain_1.w / grain_1.x) * _e76);
    if ((high_1 <= 1e-6)) {
        return met_1;
    }
    ivec2 first_1 = ivec2(ivec2(floor(at_1)));
    vec2 f_1 = fract(at_1);
    top_1 = high_1;
    if (on_heights_1) {
        highest_1 = (abs(g_1.shape.w) / grain_1.x);
        bool _e96 = has_layer(atlas_1, below_1.layer, below_1.wide);
        if (!(_e96)) {
            return met_1;
        }
        bool _e99 = finite2_(below_1.uv);
        if (!(!(_e99))) {
            float _e109 = largest((below_1.uv * vec2(vec2(below_1.wide))));
            local_2 = (_e109 >= 1048576.0);
        } else {
            local_2 = true;
        }
        bool _e113 = local_2;
        if (_e113) {
            return met_1;
        }
        vec2 texels_1 = (vec2(vec2(below_1.wide)) / below_1.metric);
        float _e131 = largest((below_1.uv * below_1.metric));
        float wide_pixel_1 = max(max(length((below_1.ux * below_1.metric)), length((below_1.uy * below_1.metric))), (_e131 * 2.3841858e-7));
        float _e149 = bounded_height_fade((1.0 - smoothstep(0.25, 1.0, (wide_pixel_1 * max(texels_1.x, texels_1.y)))), dir_1, abs(g_1.shape.w), texels_1, grain_1.x, false);
        seen_1 = _e149;
        float _e150 = highest_1;
        float _e151 = highest_1;
        float _e152 = seen_1;
        top_1 = min(_e150, ((_e151 * _e152) + high_1));
    }
    float _e157 = top_1;
    vec2 way_1 = (dir_1.xy * min(max_ray_1, (_e157 / dir_1.z)));
    if ((on_heights_1 || (dir_1.z < 0.6))) {
        bool _e172 = finite2_(way_1);
        if (!(!(_e172))) {
            float _e177 = largest(way_1);
            local_3 = (_e177 > 64.0);
        } else {
            local_3 = true;
        }
        bool _e181 = local_3;
        if (_e181) {
            return met_1;
        }
        lo_1 = ivec2(ivec2(floor((min(f_1, (f_1 + way_1)) - vec2(0.5)))));
        hi_1 = ivec2(ivec2(floor((max(f_1, (f_1 + way_1)) + vec2(0.5)))));
        ivec2 _e198 = hi_1;
        ivec2 _e199 = lo_1;
        ivec2 span_1 = ((_e198 - _e199) + ivec2(1));
        if (((span_1.x * span_1.y) > 64)) {
            return met_1;
        }
    }
    float per_way_1 = (1.0 / max(dot(way_1, way_1), 1e-20));
    best_1 = (met_1.ray_metres / grain_1.x);
    hit_1 = met_1;
    int _e227 = hi_1.y;
    int y_end_1 = (_e227 + 1);
    int _e231 = lo_1.y;
    y_1 = _e231;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e502 = y_1;
            y_1 = (_e502 + 1);
        }
        loop_init_1 = false;
        int _e233 = y_1;
        if ((_e233 < y_end_1)) {
        } else {
            break;
        }
        {
            int _e236 = hi_1.x;
            int x_end_1 = (_e236 + 1);
            int _e240 = lo_1.x;
            x_1 = _e240;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e499 = x_1;
                    x_1 = (_e499 + 1);
                }
                loop_init_2 = false;
                int _e242 = x_1;
                if ((_e242 < x_end_1)) {
                } else {
                    break;
                }
                {
                    int _e248 = x_1;
                    int _e249 = y_1;
                    ivec2 _e252 = shifted(uvec4(lattice_1.cell, uvec2(0u)), (first_1 + ivec2(_e248, _e249)));
                    if ((g_1.shape.y < 1.0)) {
                        float _e262 = random(g_1.keys.x, _e252, 0u);
                        local_4 = (_e262 >= g_1.shape.y);
                    } else {
                        local_4 = false;
                    }
                    bool _e267 = local_4;
                    if (_e267) {
                        continue;
                    }
                    vec2 _e272 = grain_radii(g_1.keys.x, _e252, 0u, grain_1, g_1.shape);
                    if (((_e272.x <= 1e-6) || (_e272.y <= 1e-6))) {
                        continue;
                    }
                    float _e284 = grain_visibility(_e272.y, footprint_1, dir_1.z, 0u, false);
                    if ((_e284 <= 0.0)) {
                        continue;
                    }
                    int _e287 = x_1;
                    int _e289 = y_1;
                    float _e298 = random(g_1.keys.x, _e252, 1u);
                    float _e302 = random(g_1.keys.x, _e252, 2u);
                    vec2 centre_1 = (((vec2(float(_e287), float(_e289)) + vec2(0.35)) + (0.3 * vec2(_e298, _e302))) - f_1);
                    foot_1 = 0.0;
                    h_1 = ((grain_1.w / grain_1.x) * _e284);
                    if (on_heights_1) {
                        vec2 aside_1 = (centre_1 - (way_1 * clamp((dot(centre_1, way_1) * per_way_1), 0.0, 1.0)));
                        if ((dot(aside_1, aside_1) > ((_e272.x * _e272.x) * 1.00001))) {
                            continue;
                        }
                        float _e329 = seen_1;
                        if ((_e329 > 0.0)) {
                            vec2 metres_1 = (((_e29.u * centre_1.x) + (_e29.v * centre_1.y)).xz * grain_1.x);
                            vec2 there_1 = (below_1.uv + vec2(dot(below_1.rows.xy, metres_1), dot(below_1.rows.zw, metres_1)));
                            bool _e351 = finite2_(there_1);
                            if (!(!(_e351))) {
                                float _e360 = largest((there_1 * vec2(vec2(below_1.wide))));
                                local_5 = (_e360 >= 1048576.0);
                            } else {
                                local_5 = true;
                            }
                            bool _e364 = local_5;
                            if (_e364) {
                                return met_1;
                            }
                            float bound_1 = abs(g_1.shape.w);
                            float _e370 = between(atlas_1, below_1.layer, there_1, below_1.wide, bound_1);
                            float _e373 = seen_1;
                            float _e377 = highest_1;
                            float _e379 = highest_1;
                            foot_1 = clamp(((clamp(_e370, -(bound_1), bound_1) * _e373) / grain_1.x), -(_e377), _e379);
                        }
                        float _e381 = h_1;
                        float _e382 = highest_1;
                        float _e383 = foot_1;
                        h_1 = min(_e381, (_e382 - _e383));
                    }
                    float _e386 = h_1;
                    float _e389 = foot_1;
                    float _e390 = h_1;
                    if (((_e386 <= 1e-6) || ((_e389 + _e390) <= 0.0))) {
                        continue;
                    }
                    float _e395 = foot_1;
                    float start_1 = (_e395 / dir_1.z);
                    if ((start_1 >= max_ray_1)) {
                        continue;
                    }
                    float _e399 = h_1;
                    vec3 size_1 = vec3(_e272, _e399);
                    vec3 q_1 = (vec3(((dir_1.xy * start_1) - centre_1), 0.0) / size_1);
                    vec3 d_1 = (dir_1 / size_1);
                    float a_1 = dot(d_1, d_1);
                    float b_1 = dot(q_1, d_1);
                    float inside_1 = ((b_1 * b_1) - (a_1 * (dot(q_1, q_1) - 1.0)));
                    if (((inside_1 < 0.0) || (a_1 <= 0.0))) {
                        continue;
                    }
                    float root_1 = sqrt(inside_1);
                    float out_1 = ((-(b_1) + root_1) / a_1);
                    float chord_1 = (max(0.0, (out_1 - max(0.0, ((-(b_1) - root_1) / a_1)))) * sqrt(a_1));
                    float t_1 = (start_1 + out_1);
                    float _e436 = best_1;
                    if (!(((t_1 > _e436) && (t_1 < max_ray_1)))) {
                        continue;
                    }
                    float _e443 = highest_1;
                    if ((on_heights_1 && ((t_1 * dir_1.z) > (_e443 * 1.000001)))) {
                        continue;
                    }
                    vec3 l_1 = (q_1 + (d_1 * out_1));
                    if ((l_1.z < 0.0)) {
                        continue;
                    }
                    vec3 up_1 = normalize((l_1 / size_1));
                    bool _e455 = macro_look_finite3_(up_1);
                    if ((!(_e455) || (up_1.z < 0.0))) {
                        continue;
                    }
                    float minor_radius_1 = _e272.y;
)"
R"(                    float width_1 = sqrt(min(1.0, ((2.0 * max(footprint_1, 1e-8)) / max(minor_radius_1, 1e-8))));
                    float part_var_1 = (_e284 * smoothstep(0.0, width_1, chord_1));
                    if ((part_var_1 <= 0.0)) {
                        continue;
                    }
                    found_1 = true;
                    best_1 = t_1;
                    best_n_1 = normalize(mix(vec3(0.0, 0.0, 1.0), up_1, part_var_1));
                    hit_1.visibility = part_var_1;
                    hit_1.grain_cell = _e252;
                    hit_1.local_metric = ((l_1.xy * _e272) * grain_1.x);
                    hit_1.local_footprint = ((footprint_1 * grain_1.x) / max(0.05, dot(up_1, dir_1)));
                }
            }
        }
    }
    bool _e504 = found_1;
    if (!(_e504)) {
        return met_1;
    }
    float _e507 = best_1;
    vec3 there_2 = (place_1 + (_e29.toward * (_e507 * grain_1.x)));
    float _e514 = depth_at(view_projection_1, there_2, place_1, mesh_depth_1, g_1.shape.z);
    if ((_e514 == -1000000.0)) {
        return met_1;
    }
    hit_1.position = there_2;
    float _e521 = best_n_1.x;
    float _e525 = best_n_1.y;
    float _e530 = best_n_1.z;
    hit_1.normal = normalize((((_e29.u * _e521) + (_e29.v * _e525)) + (_e29.up * _e530)));
    hit_1.depth = _e514;
    hit_1.hit = true;
    hit_1.grain_hit = true;
    float _e540 = best_1;
    hit_1.ray_metres = (_e540 * grain_1.x);
    S9_Hit _e543 = hit_1;
    return _e543;
}
#endif

S5_Surface nothing() {
    return S5_Surface(vec3(0.0), vec3(0.0), 0.0, 0.0, 0.0);
}

#if defined(NEMI_LAND_PAGES)
bool is_small(float x_1) {
    return (abs(x_1) <= 100000000.0);
}
#endif

#if defined(NEMI_LAND_PAGES)
bool are_small(vec2 v_1) {
    bool local_1 = false;
    bool _e2 = is_small(v_1.x);
    if (_e2) {
        bool _e6 = is_small(v_1.y);
        local_1 = _e6;
    } else {
        local_1 = false;
    }
    bool _e8 = local_1;
    return _e8;
}
#endif

#if defined(NEMI_LAND_PAGES)
float level_of(S5_Tap t_1, vec2 texels_1, float bias_1) {
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool _e4 = are_small(t_1.dx);
    if (!(!(_e4))) {
        bool _e10 = are_small(t_1.dy);
        local_1 = !(_e10);
    } else {
        local_1 = true;
    }
    bool _e13 = local_1;
    if (!(_e13)) {
        bool _e17 = are_small(texels_1);
        local_2 = !(_e17);
    } else {
        local_2 = true;
    }
    bool _e20 = local_2;
    if (!(_e20)) {
        bool _e24 = is_small(bias_1);
        local_3 = !(_e24);
    } else {
        local_3 = true;
    }
    bool _e27 = local_3;
    if (_e27) {
        return 0.0;
    }
    vec2 all_1 = max(texels_1, vec2(1.0));
    return max(0.0, (log2(max(max(length((t_1.dx * all_1)), length((t_1.dy * all_1))), 1.0)) + bias_1));
}
#endif

#if defined(NEMI_LAND_PAGES)
float wrapped(float x_1, int mode_1) {
    if ((mode_1 == 1)) {
        return fract(x_1);
    }
    if ((mode_1 == 2)) {
        return (1.0 - abs(((fract((x_1 * 0.5)) * 2.0) - 1.0)));
    }
    return x_1;
}
#endif

#if defined(NEMI_LAND_PAGES)
S14_Page page_of(highp sampler2DArray atlas_1, highp sampler2DArray table_1, vec2 uv_1, int layer_1, float rim_1, ivec2 modes_1) {
    bool local_1 = false;
    S14_Page none_1 = S14_Page(vec2(0.5), vec2(0.0), -1, -1);
    ivec2 tiles_var_1 = ivec2(uvec2(textureSize(table_1, 0).xy));
    if (!((layer_1 < 0))) {
        local_1 = (layer_1 >= int(uint(textureSize(table_1, 0).z)));
    } else {
        local_1 = true;
    }
    bool _e24 = local_1;
    if (((_e24 || (tiles_var_1.x <= 0)) || (tiles_var_1.y <= 0))) {
        return none_1;
    }
    float _e35 = wrapped(uv_1.x, modes_1.x);
    float _e38 = wrapped(uv_1.y, modes_1.y);
    vec2 at_1 = clamp(vec2(_e35, _e38), vec2(0.0), vec2(0.99999994));
    vec4 found_1 = texelFetch(table_1, ivec3(min(max(ivec2(ivec2((at_1 * vec2(vec2(tiles_var_1))))), ivec2(0)), (tiles_var_1 - ivec2(1))), layer_1), 0);
    ivec4 number_var_1 = ivec4(ivec4(floor(((found_1 * 255.0) + vec4(0.5)))));
    if ((number_var_1.w < 128)) {
        return none_1;
    }
    int place_1 = (number_var_1.x + (256 * number_var_1.y));
    ivec2 texels_1 = ivec2(uvec2(textureSize(atlas_1, 0).xy));
    if ((((place_1 >= int(uint(textureSize(atlas_1, 0).z))) || (texels_1.x <= 0)) || (texels_1.y <= 0))) {
        return none_1;
    }
    vec2 across_1 = (vec2(vec2(tiles_var_1)) / vec2(exp2(float(number_var_1.z))));
    vec2 edge_1 = (vec2(((rim_1 > 0.0) ? rim_1 : 0.5)) / vec2(vec2(texels_1)));
    if (((edge_1.x >= 0.5) || (edge_1.y >= 0.5))) {
        return none_1;
    }
    return S14_Page(mix(edge_1, (vec2(1.0) - edge_1), fract((at_1 * across_1))), ((vec2(1.0) - (2.0 * edge_1)) * across_1), place_1, number_var_1.z);
}
#endif

#if defined(NEMI_LAND_PAGES)
float sure_level(highp sampler2DArray atlas_1, highp sampler2DArray table_1, highp sampler2DArray heights_1, S5_Tap t_1, S5_Paged how_1, int level_1, int layer_1) {
    if ((level_1 < how_1.levels.z)) {
        S14_Page _e23 = page_of(atlas_1, table_1, t_1.uv, ((how_1.layers.z * how_1.levels.z) + level_1), how_1.height.z, ivec2(1));
        if (((_e23.layer >= 0) && (_e23.level == level_1))) {
            vec4 _e33 = textureLod(atlas_1, vec3(_e23.uv, _e23.layer), 0.0);
            return _e33.x;
        }
    }
    vec4 _e37 = textureLod(heights_1, vec3(t_1.uv, layer_1), float(level_1));
    return _e37.x;
}
#endif

#if defined(NEMI_LAND_PAGES)
float sure_height(highp sampler2DArray atlas_1, highp sampler2DArray table_1, highp sampler2DArray heights_1, S5_Tap t_1, S5_Paged how_1, int layer_1) {
    float _e11 = level_of(t_1, how_1.height.xy, 0.0);
    float level_1 = clamp(_e11, 0.0, how_1.last_level);
    int fine_1 = int(floor(level_1));
    float part_var_1 = fract(level_1);
    float _e18 = sure_level(atlas_1, table_1, heights_1, t_1, how_1, fine_1, layer_1);
    if ((part_var_1 == 0.0)) {
        return _e18;
    }
    float _e23 = sure_level(atlas_1, table_1, heights_1, t_1, how_1, (fine_1 + 1), layer_1);
    return mix(_e18, _e23, part_var_1);
}
#endif

#if defined(NEMI_LAND_PAGES)
float way_of(float x_1, int mode_1) {
    if ((mode_1 == 0)) {
        return (((x_1 > 0.0) && (x_1 < 1.0)) ? 1.0 : 0.0);
    }
    return (((mode_1 == 2) && (fract((x_1 * 0.5)) >= 0.5)) ? -1.0 : 1.0);
}
#endif

#if defined(NEMI_LAND_PAGES)
vec4 colour_of(highp sampler2DArray atlas_1, S14_Page page_var_1, vec2 x_step_1, vec2 y_step_1, vec4 other_1) {
    if ((page_var_1.layer < 0)) {
        return other_1;
    }
    vec4 _e15 = textureGrad(atlas_1, vec3(page_var_1.uv, page_var_1.layer), (x_step_1 * page_var_1.scale), (y_step_1 * page_var_1.scale));
    return _e15;
}
#endif

#if defined(NEMI_LAND_PAGES)
vec4 between_levels(highp sampler2DArray atlas_1, highp sampler2DArray table_1, vec2 uv_1, int layer_1, float rim_1, vec4 other_1, vec2 x_step_1, vec2 y_step_1, float level_1, int levels_1, ivec2 modes_1) {
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool local_4 = false;
    bool _e12 = are_small(uv_1);
    if (!(!(_e12))) {
        bool _e17 = are_small(x_step_1);
        local_1 = !(_e17);
    } else {
        local_1 = true;
    }
    bool _e20 = local_1;
    if (!(_e20)) {
        bool _e24 = are_small(y_step_1);
        local_2 = !(_e24);
    } else {
        local_2 = true;
    }
    bool _e27 = local_2;
    if (!(_e27)) {
        bool _e31 = is_small(rim_1);
        local_3 = !(_e31);
    } else {
        local_3 = true;
    }
    bool _e34 = local_3;
    if (!(_e34)) {
        bool _e38 = is_small(level_1);
        local_4 = !(_e38);
    } else {
        local_4 = true;
    }
    bool _e41 = local_4;
    if (_e41) {
        return other_1;
    }
    int all_1 = int(uint(textureSize(table_1, 0).z));
    if (((((levels_1 < 1) || (levels_1 > 30)) || (layer_1 < 0)) || (all_1 < levels_1))) {
        return other_1;
    }
    if (((layer_1 >= (all_1 / levels_1)) || ((all_1 - levels_1 * (all_1 / levels_1)) != 0))) {
        return other_1;
    }
    float l_1 = clamp(level_1, 0.0, float((levels_1 - 1)));
    int fine_1 = int(floor(l_1));
    int coarse_1 = min((fine_1 + 1), (levels_1 - 1));
    float _e74 = way_of(uv_1.x, modes_1.x);
    float _e77 = way_of(uv_1.y, modes_1.y);
    vec2 way_1 = vec2(_e74, _e77);
    S14_Page _e81 = page_of(atlas_1, table_1, uv_1, ((layer_1 * levels_1) + fine_1), rim_1, modes_1);
    vec4 _e84 = colour_of(atlas_1, _e81, (x_step_1 * way_1), (y_step_1 * way_1), other_1);
    if ((coarse_1 == fine_1)) {
        return _e84;
    }
    S14_Page _e88 = page_of(atlas_1, table_1, uv_1, ((layer_1 * levels_1) + coarse_1), rim_1, modes_1);
    vec4 _e91 = colour_of(atlas_1, _e88, (x_step_1 * way_1), (y_step_1 * way_1), other_1);
    return mix(_e84, _e91, (l_1 - float(fine_1)));
}
#endif

#if defined(NEMI_LAND_PAGES)
vec4 from_pages(highp sampler2DArray atlas_1, highp sampler2DArray table_1, S5_Tap t_1, int layer_1, vec4 how_1, int levels_1, vec4 other_1) {
    if ((layer_1 < 0)) {
        return other_1;
    }
    float _e16 = level_of(t_1, how_1.xy, how_1.w);
    vec4 _e19 = between_levels(atlas_1, table_1, t_1.uv, layer_1, how_1.z, other_1, t_1.dx, t_1.dy, _e16, levels_1, ivec2(1));
    return _e19;
}
#endif

S5_Surface added(S5_Surface s_1, vec4 colour_1, vec4 relief_1, float height_1, float weight_1) {
    return S5_Surface((s_1.base + (colour_1.xyz * weight_1)), (s_1.n + (relief_1.xyz * weight_1)), (s_1.open + (colour_1.w * weight_1)), (s_1.rough + (relief_1.w * weight_1)), (s_1.height + (height_1 * weight_1)));
}

vec4 turned_back(vec4 relief_1, int turn_1) {
    vec3 way_1 = ((relief_1.xyz * 2.0) - vec3(1.0));
    vec2 _e13 = turned(way_1.xy, ((4 - turn_1) & 3));
    return vec4(_e13, way_1.z, relief_1.w);
}

S7_Site site_uv(ivec2 origin_1, ivec2 site_1, vec2 uv_1, uint seed_1) {
    uint _e5 = hash((origin_1 + site_1), seed_1);
    int turn_1 = int((_e5 >> 30u));
    vec2 middle_1 = vec2(((float(site_1.x) + (0.5 * float(site_1.y))) / 1.75), (0.5 * float(site_1.y)));
    vec2 _e24 = turned((uv_1 - middle_1), turn_1);
    return S7_Site((_e24 + (vec2(float((_e5 & 32767u)), float(((_e5 >> 15u) & 32767u))) / vec2(32768.0))), turn_1);
}

S7_Tiles loose(ivec2 anchor_1, vec2 uv_1, vec2 dx_1, vec2 dy_1, uint slot_1) {
    ivec2 origin_1 = ivec2(((7 * anchor_1.x) - (4 * anchor_1.y)), (8 * anchor_1.y));
    float footprint_1 = max(length(dx_1), length(dy_1));
    uint seed_1 = (slot_1 ^ 1540483477u);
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
    S7_Site _e78 = site_uv(origin_1, corner_1, uv_1, seed_1);
    S7_Site _e82 = site_uv(origin_1, (corner_1 + ivec2(one_1, 0)), uv_1, seed_1);
    S7_Site _e86 = site_uv(origin_1, (corner_1 + ivec2(0, one_1)), uv_1, seed_1);
    return S7_Tiles(_e78.uv, _e82.uv, _e86.uv, ivec3(_e78.turn, _e82.turn, _e86.turn), weight_1, mix(gain_1, 1.0, smoothstep(0.03125, 0.125, footprint_1)));
}

S5_Tap loose_tap(S7_Tiles t_1, vec2 dx_1, vec2 dy_1, int i_1) {
    int turn_1 = ((i_1 == 0) ? t_1.turn.x : ((i_1 == 1) ? t_1.turn.y : t_1.turn.z));
    vec2 _e25 = turned(dx_1, turn_1);
    vec2 _e26 = turned(dy_1, turn_1);
    return S5_Tap(((i_1 == 0) ? t_1.uv0_ : ((i_1 == 1) ? t_1.uv1_ : t_1.uv2_)), _e25, _e26, ((i_1 == 0) ? t_1.weight.x : ((i_1 == 1) ? t_1.weight.y : t_1.weight.z)), turn_1);
}

)"
R"(S5_Surface land_layers_spread(S7_Tiles t_1, vec4 colour_1, vec4 relief_1, vec4 mean_colour_1, vec4 mean_relief_1, float height_1) {
    vec4 c_1 = clamp((mean_colour_1 + ((colour_1 - mean_colour_1) * t_1.gain)), vec4(0.0), vec4(1.0));
    return S5_Surface(c_1.xyz, vec3((relief_1.xy * t_1.gain), relief_1.z), c_1.w, clamp((mean_relief_1.w + ((relief_1.w - mean_relief_1.w) * t_1.gain)), 0.0, 1.0), height_1);
}

vec3 way_or_up(vec3 v_1) {
    if ((dot(v_1, v_1) > 1e-10)) {
        return normalize(v_1);
    }
    return vec3(0.0, 0.0, 1.0);
}

S5_Surface finished(S5_Surface s_1) {
    vec3 _e3 = way_or_up(s_1.n);
    return S5_Surface(s_1.base, _e3, s_1.open, s_1.rough, s_1.height);
}

#if defined(NEMI_LAND_PAGES)
S5_Surface paged(highp sampler2DArray colours_1, highp sampler2DArray reliefs_1, highp sampler2DArray heights_1, highp sampler2DArray colour_pages_1, highp sampler2DArray colour_table_1, highp sampler2DArray relief_pages_1, highp sampler2DArray relief_table_1, highp sampler2DArray height_pages_1, highp sampler2DArray height_table_1, S5_Paged how_1, ivec3 layers_1, ivec2 anchor_1, vec2 uv_1, vec2 dx_1, vec2 dy_1, uint slot_1, bool plain_1, bool is_loose_1) {
    S5_Surface s_1 = S5_Surface(vec3(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    int i_1 = 0;
    float height_1 = 0.0;
    vec4 colour_1 = vec4(0.0);
    vec4 relief_1 = vec4(0.0);
    vec4 colour_2 = vec4(0.0);
    vec4 relief_2 = vec4(0.0);
    int i_2 = 0;
    S5_Surface _e20 = nothing();
    s_1 = _e20;
    bool fine_1 = (is_loose_1 && !(plain_1));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e94 = i_1;
            i_1 = (_e94 + 1);
        }
        loop_init_1 = false;
        int _e27 = i_1;
        if ((_e27 < 4)) {
        } else {
            break;
        }
        {
            int _e29 = i_1;
            S5_Tap _e30 = tap(anchor_1, uv_1, dx_1, dy_1, slot_1, plain_1, _e29);
            if ((_e30.weight <= 0.0)) {
                continue;
            }
            height_1 = 0.0;
            if ((how_1.layers.w == 1)) {
                float _e41 = sure_height(height_pages_1, height_table_1, heights_1, _e30, how_1, layers_1.z);
                height_1 = _e41;
            } else {
                vec4 _e51 = textureGrad(heights_1, vec3(_e30.uv, layers_1.z), _e30.dx, _e30.dy);
                vec4 _e52 = from_pages(height_pages_1, height_table_1, _e30, how_1.layers.z, how_1.height, how_1.levels.z, _e51);
                height_1 = _e52.x;
            }
            if (fine_1) {
                float _e56 = s_1.height;
                float _e57 = height_1;
                s_1.height = (_e56 + (_e57 * _e30.weight));
                continue;
            }
            vec4 _e70 = textureGrad(colours_1, vec3(_e30.uv, layers_1.x), _e30.dx, _e30.dy);
            vec4 _e71 = from_pages(colour_pages_1, colour_table_1, _e30, how_1.layers.x, how_1.colour, how_1.levels.x, _e70);
            colour_1 = _e71;
            vec4 _e82 = textureGrad(reliefs_1, vec3(_e30.uv, layers_1.y), _e30.dx, _e30.dy);
            vec4 _e83 = from_pages(relief_pages_1, relief_table_1, _e30, how_1.layers.y, how_1.relief, how_1.levels.y, _e82);
            relief_1 = _e83;
            S5_Surface _e85 = s_1;
            vec4 _e86 = colour_1;
            vec4 _e87 = relief_1;
            vec4 _e89 = turned_back(_e87, _e30.turn);
            float _e90 = height_1;
            S5_Surface _e92 = added(_e85, _e86, _e89, _e90, _e30.weight);
            s_1 = _e92;
        }
    }
    if (fine_1) {
        S7_Tiles _e96 = loose(anchor_1, uv_1, dx_1, dy_1, slot_1);
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e143 = i_2;
                i_2 = (_e143 + 1);
            }
            loop_init_2 = false;
            int _e106 = i_2;
            if ((_e106 < 3)) {
            } else {
                break;
            }
            {
                int _e108 = i_2;
                S5_Tap _e109 = loose_tap(_e96, dx_1, dy_1, _e108);
                vec4 _e110 = colour_2;
                vec4 _e120 = textureGrad(colours_1, vec3(_e109.uv, layers_1.x), _e109.dx, _e109.dy);
                vec4 _e121 = from_pages(colour_pages_1, colour_table_1, _e109, how_1.layers.x, how_1.colour, how_1.levels.x, _e120);
                colour_2 = (_e110 + (_e121 * _e109.weight));
                vec4 _e125 = relief_2;
                vec4 _e135 = textureGrad(reliefs_1, vec3(_e109.uv, layers_1.y), _e109.dx, _e109.dy);
                vec4 _e136 = from_pages(relief_pages_1, relief_table_1, _e109, how_1.layers.y, how_1.relief, how_1.levels.y, _e135);
                vec4 _e138 = turned_back(_e136, _e109.turn);
                relief_2 = (_e125 + (_e138 * _e109.weight));
            }
        }
        vec4 _e145 = colour_2;
        vec4 _e146 = relief_2;
        vec4 _e151 = textureLod(colours_1, vec3(vec2(0.5), layers_1.x), 32.0);
        vec4 _e156 = textureLod(reliefs_1, vec3(vec2(0.5), layers_1.y), 32.0);
        float _e158 = s_1.height;
        S5_Surface _e159 = land_layers_spread(_e96, _e145, _e146, _e151, _e156, _e158);
        s_1 = _e159;
    }
    S5_Surface _e160 = s_1;
    S5_Surface _e161 = finished(_e160);
    return _e161;
}
#endif

#if !defined(NEMI_LAND_PAGES)
S5_Surface direct(highp sampler2DArray colours_1, highp sampler2DArray reliefs_1, highp sampler2DArray heights_1, ivec3 layers_1, ivec2 anchor_1, vec2 uv_1, vec2 dx_1, vec2 dy_1, uint slot_1, bool plain_1, bool is_loose_1) {
    S5_Surface s_1 = S5_Surface(vec3(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    int i_1 = 0;
    vec4 colour_1 = vec4(0.0);
    vec4 relief_1 = vec4(0.0);
    int i_2 = 0;
    S5_Surface _e12 = nothing();
    s_1 = _e12;
    bool fine_1 = (is_loose_1 && !(plain_1));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e51 = i_1;
            i_1 = (_e51 + 1);
        }
        loop_init_1 = false;
        int _e19 = i_1;
        if ((_e19 < 4)) {
        } else {
            break;
        }
        {
            int _e21 = i_1;
            S5_Tap _e22 = tap(anchor_1, uv_1, dx_1, dy_1, slot_1, plain_1, _e21);
            vec4 _e27 = textureGrad(heights_1, vec3(_e22.uv, layers_1.z), _e22.dx, _e22.dy);
            float height_1 = _e27.x;
            if (fine_1) {
                float _e31 = s_1.height;
                s_1.height = (_e31 + (height_1 * _e22.weight));
            } else {
                S5_Surface _e35 = s_1;
                vec4 _e40 = textureGrad(colours_1, vec3(_e22.uv, layers_1.x), _e22.dx, _e22.dy);
                vec4 _e45 = textureGrad(reliefs_1, vec3(_e22.uv, layers_1.y), _e22.dx, _e22.dy);
                vec4 _e47 = turned_back(_e45, _e22.turn);
                S5_Surface _e49 = added(_e35, _e40, _e47, height_1, _e22.weight);
                s_1 = _e49;
            }
            if (plain_1) {
                break;
            }
        }
    }
    if (fine_1) {
        S7_Tiles _e53 = loose(anchor_1, uv_1, dx_1, dy_1, slot_1);
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e88 = i_2;
                i_2 = (_e88 + 1);
            }
            loop_init_2 = false;
            int _e63 = i_2;
            if ((_e63 < 3)) {
            } else {
                break;
            }
            {
                int _e65 = i_2;
                S5_Tap _e66 = loose_tap(_e53, dx_1, dy_1, _e65);
                vec4 _e67 = colour_1;
                vec4 _e72 = textureGrad(colours_1, vec3(_e66.uv, layers_1.x), _e66.dx, _e66.dy);
                colour_1 = (_e67 + (_e72 * _e66.weight));
                vec4 _e76 = relief_1;
                vec4 _e81 = textureGrad(reliefs_1, vec3(_e66.uv, layers_1.y), _e66.dx, _e66.dy);
                vec4 _e83 = turned_back(_e81, _e66.turn);
                relief_1 = (_e76 + (_e83 * _e66.weight));
            }
        }
        vec4 _e90 = colour_1;
        vec4 _e91 = relief_1;
        vec4 _e96 = textureLod(colours_1, vec3(vec2(0.5), layers_1.x), 32.0);
        vec4 _e101 = textureLod(reliefs_1, vec3(vec2(0.5), layers_1.y), 32.0);
        float _e103 = s_1.height;
        S5_Surface _e104 = land_layers_spread(_e53, _e90, _e91, _e96, _e101, _e103);
        s_1 = _e104;
    }
    S5_Surface _e105 = s_1;
    S5_Surface _e106 = finished(_e105);
    return _e106;
}
#endif

#if (NEMI_LAND_GRAINS >= 1) || (defined(NEMI_LAND_LOOK))
uint part(uint word_1, uint bit_1) {
    return ((word_1 >> uint(bit_1)) & 255u);
}
#endif

#if (NEMI_LAND_GRAINS >= 1) || (defined(NEMI_LAND_LOOK))
vec2 fraction(uvec4 origin_1) {
    return (vec2(float(origin_1.z), float(origin_1.w)) * 2.3283064e-10);
}
#endif

#if (NEMI_LAND_GRAINS >= 1) || (defined(NEMI_LAND_LOOK))
float macro_look_hash(uint seed_1, ivec2 cell_1, uint channel_1) {
    uint _e5 = mix32_(uint(cell_1.x));
    uint _e11 = mix32_((uint(cell_1.y) ^ 2839729435u));
    uint _e13 = mix32_(channel_1);
    uint _e15 = mix32_((((seed_1 ^ _e5) ^ _e11) ^ _e13));
    return ((float((_e15 >> 8u)) * 1.192093e-7) - 1.0);
}
#endif

#if (NEMI_LAND_GRAINS >= 1) || (defined(NEMI_LAND_LOOK))
float noise(uint seed_1, ivec2 cell_1, vec2 f_1, uint ch_1) {
    float _e4 = macro_look_hash(seed_1, cell_1, ch_1);
    float _e9 = macro_look_hash(seed_1, (cell_1 + ivec2(1, 0)), ch_1);
    float _e16 = macro_look_hash(seed_1, (cell_1 + ivec2(0, 1)), ch_1);
    float _e21 = macro_look_hash(seed_1, (cell_1 + ivec2(1, 1)), ch_1);
    return mix(mix(_e4, _e9, f_1.x), mix(_e16, _e21, f_1.x), f_1.y);
}
#endif

#if (NEMI_LAND_GRAINS >= 1) || (defined(NEMI_LAND_LOOK))
uvec4 finer(uvec4 origin_1, uint i_1) {
    if ((i_1 == 0u)) {
        return origin_1;
    }
    return uvec4(((origin_1.x << uint(i_1)) + (origin_1.z >> uint((32u - i_1)))), ((origin_1.y << uint(i_1)) + (origin_1.w >> uint((32u - i_1)))), (origin_1.z << uint(i_1)), (origin_1.w << uint(i_1)));
}
#endif

#if (NEMI_LAND_GRAINS >= 1) || (defined(NEMI_LAND_LOOK))
float sediment_band(ivec2 cell_1, vec2 f_1, uint seed_1, uint band_1, float ratio_1, float field_1, float pocket_1, bool dark_1) {
    if ((band_1 < 2u)) {
        return (0.18 * field_1);
    }
    float _e16 = macro_look_hash(seed_1, cell_1, 6u);
    float _e18 = macro_look_hash(seed_1, cell_1, 7u);
    vec2 d_1 = ((f_1 - vec2(0.5)) - (0.29 * vec2(_e16, _e18)));
    float _e24 = macro_look_hash(seed_1, cell_1, 8u);
    float radius_1 = (0.035 + (0.076 * (1.0 + _e24)));
    float _e32 = macro_look_hash(seed_1, cell_1, 9u);
    float slope_1 = (0.55 * _e32);
    vec2 axis_var_1 = abs(vec2((d_1.x + (slope_1 * d_1.y)), ((d_1.y - ((0.38 * slope_1) * d_1.x)) * 1.45)));
    float distance_1 = (max(axis_var_1.x, axis_var_1.y) + (0.28 * min(axis_var_1.x, axis_var_1.y)));
    float edge_1 = max(0.022, (ratio_1 * 0.75));
    float fleck_1 = (1.0 - smoothstep((radius_1 - edge_1), (radius_1 + edge_1), distance_1));
    float filtered_1 = (1.0 - smoothstep(0.08, 0.33, ratio_1));
    float _e73 = macro_look_hash(seed_1, cell_1, 10u);
    float occupied_1 = ((_e73 < pocket_1) ? 1.0 : 0.0);
    float pigment_1 = (((((dark_1 ? -0.9 : 0.33) * (fleck_1 - 0.045)) * occupied_1) * filtered_1) * (1.3 + (0.7 * field_1)));
    return ((0.23 * field_1) + (pigment_1 * 2.8));
}
#endif

#if (NEMI_LAND_GRAINS >= 1) || (defined(NEMI_LAND_LOOK))
vec3 refine_albedo_from(S10_Origins from_1, vec3 base_1, vec2 uv_1, vec2 du_1, vec2 dv_1, vec4 metric_1, vec4 detail_1, uvec4 keys_1) {
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool local_4 = false;
    vec2 p_1 = vec2(0.0);
    float footprint_1 = 0.0;
    float fine_1 = 0.0;
    vec2 t_1 = vec2(0.0);
    float pocket_1 = 0.0;
    vec2 f_1 = vec2(0.0);
    float scale_1 = 0.0;
    float amplitude_1 = 1.0;
    vec3 sum_1 = vec3(0.0);
    uint i_1 = 0u;
    vec2 lattice_1 = vec2(0.0);
    vec2 t_2 = vec2(0.0);
    float mono_1 = 0.0;
    vec3 n_1 = vec3(0.0);
    vec3 delta_1 = vec3(0.0);
    bool _e8 = macro_look_finite3_(base_1);
    if (!(!(_e8))) {
)"
R"(        bool _e13 = finite2_(uv_1);
        local_1 = !(_e13);
    } else {
        local_1 = true;
    }
    bool _e16 = local_1;
    if (!(_e16)) {
        bool _e20 = finite2_(du_1);
        local_2 = !(_e20);
    } else {
        local_2 = true;
    }
    bool _e23 = local_2;
    if (!(_e23)) {
        bool _e27 = finite2_(dv_1);
        local_3 = !(_e27);
    } else {
        local_3 = true;
    }
    bool _e30 = local_3;
    if (!((((((_e30 || (min(base_1.x, min(base_1.y, base_1.z)) < 0.0)) || (max(base_1.x, max(base_1.y, base_1.z)) > 1.0)) || (detail_1.x <= 0.0)) || (detail_1.w <= 0.0)) || (keys_1.y == 0u)))) {
        uint _e64 = part(keys_1.z, 0u);
        local_4 = (_e64 == 0u);
    } else {
        local_4 = true;
    }
    bool _e68 = local_4;
    if (_e68) {
        return base_1;
    }
    p_1 = (uv_1 * metric_1.xy);
    footprint_1 = max(length((du_1 * metric_1.xy)), length((dv_1 * metric_1.xy)));
    float _e80 = footprint_1;
    float _e82 = p_1.x;
    float _e85 = p_1.y;
    footprint_1 = max(_e80, (max(abs(_e82), abs(_e85)) * 2.3841858e-7));
    uint _e93 = part(keys_1.y, 0u);
    uint _e96 = part(keys_1.y, 8u);
    if ((_e96 == 1u)) {
        float _e100 = p_1.x;
        p_1.x = (_e100 * 0.125);
    } else {
        if ((_e96 == 2u)) {
            float _e106 = p_1.y;
            p_1.y = (_e106 * 0.125);
        } else {
            if ((_e96 == 3u)) {
                float _e112 = p_1.x;
                p_1.x = (_e112 * 0.03125);
            } else {
                if ((_e96 == 4u)) {
                    float _e118 = p_1.y;
                    p_1.y = (_e118 * 0.03125);
                }
            }
        }
    }
    bool sediment_1 = ((_e96 == 5u) || (_e96 == 6u));
    float _e126 = footprint_1;
    float meso_1 = (sediment_1 ? smoothstep(0.00055, 0.0025, (_e126 / metric_1.z)) : 1.0);
    if ((meso_1 < 1.0)) {
        float last_band_1 = (metric_1.z * exp2((1.0 - float(_e93))));
        float fine_scale_1 = min(metric_1.z, max(last_band_1, (metric_1.w * 32.0)));
        vec2 _e150 = p_1;
        vec2 _e154 = fraction(from_1.fine);
        vec2 q_1 = ((_e150 / vec2(fine_scale_1)) + _e154);
        float _e160 = footprint_1;
        if ((((fine_scale_1 < (metric_1.z * 0.125)) && (_e160 < (0.5 * fine_scale_1))) && (max(abs(q_1.x), abs(q_1.y)) < 1048576.0))) {
            t_1 = (q_1 - floor(q_1));
            vec2 _e176 = t_1;
            vec2 _e177 = t_1;
            vec2 _e179 = t_1;
            t_1 = ((_e176 * _e177) * (vec2(3.0) - (2.0 * _e179)));
            float _e189 = footprint_1;
            ivec2 _e204 = shifted(from_1.fine, ivec2(ivec2(floor(q_1))));
            vec2 _e205 = t_1;
            float _e207 = noise((keys_1.x ^ 600618129u), _e204, _e205, 0u);
            fine_1 = (((0.16 * detail_1.x) * (1.0 - smoothstep(0.125, 0.5, (_e189 / fine_scale_1)))) * _e207);
        }
        if ((meso_1 == 0.0)) {
            float _e215 = fine_1;
            return (base_1 + (min(base_1, (vec3(1.0) - base_1)) * _e215));
        }
    }
    if (sediment_1) {
        vec2 _e220 = p_1;
        vec2 _e225 = fraction(from_1.pocket);
        vec2 q_2 = ((_e220 / vec2(metric_1.z)) + _e225);
        if ((max(abs(q_2.x), abs(q_2.y)) < 1048576.0)) {
            f_1 = (q_2 - floor(q_2));
            vec2 _e237 = f_1;
            vec2 _e238 = f_1;
            vec2 _e240 = f_1;
            f_1 = ((_e237 * _e238) * (vec2(3.0) - (2.0 * _e240)));
            ivec2 _e254 = shifted(from_1.pocket, ivec2(ivec2(floor(q_2))));
            vec2 _e255 = f_1;
            float _e257 = noise((keys_1.x ^ 3894978971u), _e254, _e255, 0u);
            pocket_1 = clamp((0.05 + (1.5 * _e257)), -0.9, 0.95);
        }
    }
    scale_1 = metric_1.z;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            uint _e421 = i_1;
            i_1 = (_e421 + 1u);
        }
        loop_init_1 = false;
        uint _e275 = i_1;
        if ((_e275 < 24u)) {
        } else {
            break;
        }
        {
            uint _e277 = i_1;
            float _e279 = scale_1;
            float _e283 = amplitude_1;
            if ((((_e277 >= _e93) || (_e279 < metric_1.w)) || (_e283 <= 0.0))) {
                break;
            }
            float _e287 = footprint_1;
            float _e288 = scale_1;
            float ratio_1 = (_e287 / _e288);
            if ((ratio_1 >= 0.5)) {
                break;
            }
            vec2 _e292 = p_1;
            float _e293 = scale_1;
            lattice_1 = (_e292 / vec2(_e293));
            if (sediment_1) {
                uint _e303 = i_1;
                vec2 axis_var_1 = (((_e303 & 1u) != 0u) ? vec2(0.28, -0.96) : vec2(0.8, 0.6));
                vec2 _e309 = lattice_1;
                vec2 _e315 = lattice_1;
                lattice_1 = vec2(dot(axis_var_1, _e309), dot(vec2(-(axis_var_1.y), axis_var_1.x), _e315));
            }
            uint _e320 = i_1;
            uint _e326 = i_1;
            uvec4 _e327 = finer((((_e320 & 1u) != 0u) ? from_1.odd : from_1.even), _e326);
            vec2 _e328 = lattice_1;
            vec2 _e329 = fraction(_e327);
            lattice_1 = (_e328 + _e329);
            vec2 _e331 = lattice_1;
            bool _e332 = finite2_(_e331);
            float _e335 = lattice_1.x;
            float _e338 = lattice_1.y;
            if ((!(_e332) || (max(abs(_e335), abs(_e338)) >= 1048576.0))) {
                break;
            }
            vec2 _e344 = lattice_1;
            vec2 floor_cell_1 = floor(_e344);
            ivec2 _e348 = shifted(_e327, ivec2(ivec2(floor_cell_1)));
            vec2 _e349 = lattice_1;
            t_2 = (_e349 - floor_cell_1);
            vec2 _e352 = t_2;
            vec2 _e353 = t_2;
            vec2 _e355 = t_2;
            t_2 = ((_e352 * _e353) * (vec2(3.0) - (2.0 * _e355)));
            float _e362 = amplitude_1;
            float weight_1 = (_e362 * (1.0 - smoothstep(0.125, 0.5, ratio_1)));
            uint _e370 = i_1;
            uint _e371 = mix32_(_e370);
            uint _e373 = mix32_((keys_1.x ^ _e371));
            vec2 _e374 = t_2;
            float _e376 = noise(_e373, _e348, _e374, 0u);
            mono_1 = _e376;
            if (((_e96 == 5u) || (_e96 == 6u))) {
                vec2 _e383 = lattice_1;
                uint _e385 = i_1;
                float _e386 = mono_1;
                float _e387 = pocket_1;
                float _e390 = sediment_band(_e348, (_e383 - floor_cell_1), _e373, _e385, ratio_1, _e386, _e387, (_e96 == 6u));
                mono_1 = _e390;
            }
            float _e391 = mono_1;
            n_1 = vec3(_e391);
            if ((detail_1.y > 0.0)) {
                vec3 _e397 = n_1;
                vec2 _e398 = t_2;
                float _e400 = noise(_e373, _e348, _e398, 1u);
                vec2 _e401 = t_2;
                float _e403 = noise(_e373, _e348, _e401, 2u);
                vec2 _e404 = t_2;
                float _e406 = noise(_e373, _e348, _e404, 3u);
                n_1 = mix(_e397, vec3(_e400, _e403, _e406), detail_1.y);
            }
            vec3 _e410 = sum_1;
            vec3 _e411 = n_1;
            sum_1 = (_e410 + (weight_1 * _e411));
            float _e414 = amplitude_1;
            amplitude_1 = (_e414 * detail_1.z);
            float _e417 = scale_1;
            scale_1 = (_e417 * 0.5);
        }
    }
    vec3 _e423 = sum_1;
    delta_1 = clamp((_e423 * (detail_1.x / detail_1.w)), vec3(-1.0), vec3(1.0));
    if ((meso_1 < 1.0)) {
        float _e436 = fine_1;
        vec3 _e438 = delta_1;
        delta_1 = mix(vec3(_e436), _e438, meso_1);
    }
    vec3 _e444 = delta_1;
    return (base_1 + (min(base_1, (vec3(1.0) - base_1)) * _e444));
}
#endif

S5_Surface mixed(S5_Surface a_1, S5_Surface b_1, float share_1) {
    vec3 _e9 = way_or_up(mix(a_1.n, b_1.n, share_1));
    return S5_Surface(mix(a_1.base, b_1.base, share_1), _e9, mix(a_1.open, b_1.open, share_1), mix(a_1.rough, b_1.rough, share_1), mix(a_1.height, b_1.height, share_1));
}

#if NEMI_LAND_GRAINS >= 1
vec3 coloured(vec3 chart_var_1, vec3 base_1, S9_Hit hit_1, vec4 metric_1, vec4 detail_1, uvec4 keys_1, vec4 pigment_1) {
    bool local_1 = false;
    bool local_2 = false;
    uvec4 local_keys_1 = uvec4(0u);
    vec3 grain_field_1 = vec3(0.0);
    if (!(((!(hit_1.grain_hit) || (detail_1.x <= 0.0)) || (pigment_1.x <= 0.0)))) {
        bool _e20 = macro_look_finite3_(base_1);
        local_1 = !(_e20);
    } else {
        local_1 = true;
    }
    bool _e23 = local_1;
    if (!(((_e23 || (min(base_1.x, min(base_1.y, base_1.z)) < 0.0)) || (max(base_1.x, max(base_1.y, base_1.z)) > 1.0)))) {
        bool _e44 = finite2_(hit_1.local_metric);
        local_2 = !(_e44);
    } else {
        local_2 = true;
    }
    bool _e47 = local_2;
    if (_e47) {
        return chart_var_1;
    }
    uint _e52 = mix32_(uint(hit_1.grain_cell.x));
    uint _e59 = mix32_((uint(hit_1.grain_cell.y) ^ 2839729435u));
    uint _e62 = mix32_(1835623282u);
    uint _e64 = mix32_((((keys_1.x ^ _e52) ^ _e59) ^ _e62));
    local_keys_1 = keys_1;
    local_keys_1.x = _e64;
    grain_field_1 = base_1;
    float footprint_1 = hit_1.local_footprint;
    if ((pigment_1.y < 1.0)) {
        vec2 uv_1 = hit_1.local_metric;
        vec2 du_1 = vec2(footprint_1, 0.0);
        vec2 dv_1 = vec2(0.0, footprint_1);
        vec4 metric_2 = vec4(1.0, 1.0, metric_1.z, metric_1.w);
        uvec4 keys_2 = local_keys_1;
        uvec4 none_1 = uvec4(0u);
        vec3 _e86 = refine_albedo_from(S10_Origins(none_1, none_1, none_1, none_1), base_1, uv_1, du_1, dv_1, metric_2, detail_1, keys_2);
        grain_field_1 = _e86;
    }
    float _e90 = macro_look_hash(_e64, ivec2(0), 0u);
    float _e95 = macro_look_hash(_e64, ivec2(0), 1u);
    float _e99 = macro_look_hash(_e64, ivec2(0), 2u);
    float _e103 = macro_look_hash(_e64, ivec2(0), 3u);
    vec3 tint_1 = mix(vec3(_e90), vec3(_e95, _e99, _e103), detail_1.y);
    vec3 grain_tint_1 = (base_1 + ((min(base_1, (vec3(1.0) - base_1)) * tint_1) * detail_1.x));
    vec3 _e115 = grain_field_1;
    return mix(chart_var_1, mix(_e115, grain_tint_1, pigment_1.y), (pigment_1.x * hit_1.visibility));
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
vec3 first_row(mat4x4 m_1) {
    return vec3(m_1[0].x, m_1[1].x, m_1[2].x);
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
vec3 third_row(mat4x4 m_1) {
    return vec3(m_1[0].z, m_1[1].z, m_1[2].z);
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
vec2 plane_slope(S12_Frame frame_1, vec3 n_1) {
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
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
float depth_in_metre(S12_Frame frame_1) {
    vec3 _e2 = third_row(frame_1.sun_projection);
    return (length(_e2) * frame_1.shadow.y);
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
float uv_in_metre(S12_Frame frame_1) {
    vec3 _e2 = first_row(frame_1.sun_projection);
    return (0.5 * length(_e2));
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
S13_SunPlace sun_place(S12_Frame frame_1, vec3 place_1, vec3 n_1, bool flat_1) {
    float off_1 = 0.0;
    vec2 slope_1 = vec2(0.0);
)"
R"(    float back_1 = (1.0 - clamp(dot(n_1, normalize(frame_1.sun.xyz)), 0.0, 1.0));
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
    S13_SunPlace simple_1 = S13_SunPlace(p_2.xy, p_2.z, outside_1, vec2(0.0), 1.0);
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
    slope_1 = ((abs(det_1) > 1e-10) ? (vec2(((dy_1.y * zx_1) - (dx_1.y * zy_1)), ((dx_1.x * zy_1) - (dy_1.x * zx_1))) / vec2(det_1)) : vec2(0.0));
#if defined(SKINNED) || defined(BAKED)
    {
        if ((frame_1.quality.y < 1.5)) {
            slope_1 = vec2(0.0);
        }
    }
#endif
    if (flat_1) {
        vec2 _e148 = plane_slope(frame_1, n_1);
        slope_1 = _e148;
    }
    float _e149 = depth_in_metre(frame_1);
    float _e152 = uv_in_metre(frame_1);
    float steepest_1 = ((2.0 * _e149) / max(_e152, 1e-6));
    vec2 _e156 = slope_1;
    float steep_1 = length(_e156);
    if ((steep_1 > steepest_1)) {
        vec2 _e159 = slope_1;
        slope_1 = (_e159 * (steepest_1 / steep_1));
    }
    vec2 _e164 = slope_1;
    return S13_SunPlace(p_2.xy, p_2.z, outside_1, _e164, max(length(dx_1), length(dy_1)));
}
#endif

#if defined(NEMI_HW_SHADOW)
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
float sun_depth(highp sampler2DShadow sun_map_1, vec2 uv_1) {
    {
        return 1.0;
    }
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
float sun_compare(highp sampler2DShadow sun_map_1, vec2 uv_1, float depth_1) {
    {
        vec4 _e4 = vec4(texture(sun_map_1, vec3(uv_1, depth_1)));
        return _e4.x;
    }
}
#endif

#endif
#if !defined(NEMI_HW_SHADOW)
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
float sun_depth(highp sampler2D sun_map_1, vec2 uv_1) {
    ivec2 all_1 = ivec2(uvec2(textureSize(sun_map_1, 0).xy));
    vec4 _e18 = texelFetch(sun_map_1, min(max(ivec2(ivec2(floor((uv_1 * vec2(vec2(all_1)))))), ivec2(0)), (all_1 - ivec2(1))), 0);
    return _e18.x;
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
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
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
float sun_compare(highp sampler2D sun_map_1, vec2 uv_1, float depth_1) {
    float _e5 = compared(sun_map_1, uv_1, depth_1);
    return _e5;
}
#endif

#endif
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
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
#endif

#if defined(NEMI_HW_SHADOW)
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
vec2 before_surface(highp sampler2DShadow sun_map_1, vec2 uv_1, float depth_1, vec2 slope_1) {
    {
        return vec2(0.0);
    }
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
float plane_compare(highp sampler2DShadow sun_map_1, vec2 uv_1, float depth_1, vec2 slope_1) {
    {
        float _e5 = sun_compare(sun_map_1, uv_1, depth_1);
        return _e5;
    }
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
float sun_light(S12_Frame frame_1, highp sampler2DShadow sun_map_1, S13_SunPlace at_1, vec2 pixel_1, float soft_1, bool flat_1) {
    float r_1 = 0.0;
    float few_1 = 0.0;
    int i_1 = 0;
    vec2 found_1 = vec2(0.0);
    int i_2 = -1;
    vec2 o_1 = vec2(0.0);
    vec2 tap_var_1 = vec2(0.0);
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
    float texel_var_1 = frame_1.shadow.w;
    if ((frame_1.quality.y > 1.5)) {
        bool large_1 = (flat_1 && (at_1.footprint < texel_var_1));
        float _e85 = r_1;
        float search_1 = min(_e85, (texel_var_1 * 6.0));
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
                    tap_var_1 = (at_1.uv + _e119);
                    if (flat_1) {
                        vec2 _e122 = tap_var_1;
                        tap_var_1 = clamp(((floor((_e122 / vec2(texel_var_1))) + vec2(0.5)) * texel_var_1), vec2((0.5 * texel_var_1)), vec2((1.0 - (0.5 * texel_var_1))));
                    }
                    vec2 _e141 = tap_var_1;
                    vec2 _e146 = tap_var_1;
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
        r_1 = min(clamp(half_shade_1, min(_e185, (texel_var_1 * (large_1 ? 1.5 : 0.5))), _e191), search_1);
        float _e199 = r_1;
        if ((((flat_1 && !(large_1)) && (soft_1 <= 0.0)) && (_e199 <= texel_var_1))) {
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
    float part_var_1 = fract(frame_1.quality.x);
    if ((part_var_1 <= 0.25)) {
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
)"
R"(                way_1 = vec2(((_e279 * turn_2.x) - (_e283 * turn_2.y)), ((_e288 * turn_2.y) + (_e292 * turn_2.x)));
            }
        }
        float _e300 = total_1;
        return (_e300 / float(i_end_1));
    }
    float _e309 = r_1;
    if (((part_var_1 <= 0.6) && (_e309 >= (texel_var_1 * 3.2)))) {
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

#endif
#if !defined(NEMI_HW_SHADOW)
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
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
            vec2 tap_var_1 = ((clamp((floor(p_1) + corner_1), vec2(0.0), (all_1 - vec2(1.0))) + vec2(0.5)) / all_1);
            float _e50 = sun_depth(sun_map_1, tap_var_1);
            float gap_1 = ((depth_1 + dot(slope_1, (tap_var_1 - uv_1))) - _e50);
            float hidden_1 = smoothstep(0.0, max(2e-6, (0.25 * dot(abs(slope_1), (vec2(1.0) / all_1)))), gap_1);
            vec2 _e63 = sums_1;
            sums_1 = (_e63 + (((weight_1.x * weight_1.y) * hidden_1) * vec2(max(gap_1, 0.0), 1.0)));
        }
    }
    vec2 _e77 = sums_1;
    return _e77;
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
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
            vec2 tap_var_1 = ((clamp((floor(p_1) + corner_1), vec2(0.0), (all_1 - vec2(1.0))) + vec2(0.5)) / all_1);
            vec2 weight_1 = mix((vec2(1.0) - f_1), f_1, corner_1);
            float _e47 = lit_1;
            float _e54 = sun_depth(sun_map_1, tap_var_1);
            lit_1 = (_e47 + ((weight_1.x * weight_1.y) * step((depth_1 + dot(slope_1, (tap_var_1 - uv_1))), _e54)));
        }
    }
    float _e61 = lit_1;
    return _e61;
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
float sun_light(S12_Frame frame_1, highp sampler2D sun_map_1, S13_SunPlace at_1, vec2 pixel_1, float soft_1, bool flat_1) {
    float r_1 = 0.0;
    float few_1 = 0.0;
    int i_1 = 0;
    vec2 found_1 = vec2(0.0);
    int i_2 = -1;
    vec2 o_1 = vec2(0.0);
    vec2 tap_var_1 = vec2(0.0);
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
    float texel_var_1 = frame_1.shadow.w;
    if ((frame_1.quality.y > 1.5)) {
        bool large_1 = (flat_1 && (at_1.footprint < texel_var_1));
        float _e85 = r_1;
        float search_1 = min(_e85, (texel_var_1 * 6.0));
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
                    tap_var_1 = (at_1.uv + _e119);
                    if (flat_1) {
                        vec2 _e122 = tap_var_1;
                        tap_var_1 = clamp(((floor((_e122 / vec2(texel_var_1))) + vec2(0.5)) * texel_var_1), vec2((0.5 * texel_var_1)), vec2((1.0 - (0.5 * texel_var_1))));
                    }
                    vec2 _e141 = tap_var_1;
                    vec2 _e146 = tap_var_1;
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
        r_1 = min(clamp(half_shade_1, min(_e185, (texel_var_1 * (large_1 ? 1.5 : 0.5))), _e191), search_1);
        float _e199 = r_1;
        if ((((flat_1 && !(large_1)) && (soft_1 <= 0.0)) && (_e199 <= texel_var_1))) {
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
    float part_var_1 = fract(frame_1.quality.x);
    if ((part_var_1 <= 0.25)) {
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
    if (((part_var_1 <= 0.6) && (_e309 >= (texel_var_1 * 3.2)))) {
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
)"
R"(    return (_e381 / float(count_1));
}
#endif

#endif
#if NEMI_HDR
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
vec3 decode(vec3 c_1) {
    {
        vec3 c_2 = max(c_1, vec3(0.0));
        vec3 low_1 = (c_2 / vec3(12.92));
        vec3 high_1 = pow(((c_2 + vec3(0.055)) / vec3(1.055)), vec3(2.4));
        return vec3(((c_2.x <= 0.04045) ? low_1.x : high_1.x), ((c_2.y <= 0.04045) ? low_1.y : high_1.y), ((c_2.z <= 0.04045) ? low_1.z : high_1.z));
    }
}
#endif

#endif
#if !NEMI_HDR
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
vec3 decode(vec3 c_1) {
    return (c_1 * c_1);
}
#endif

#endif
#if !defined(NEMI_NO_LIGHT_GRID)
#endif
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (!defined(NEMI_NO_LIGHT_GRID)) && (defined(NEMI_LAND_LAMPS))
vec4 number(highp sampler2D light_map_1, int width_1, int i_1) {
    vec4 _e7 = texelFetch(light_map_1, ivec2((i_1 - width_1 * (i_1 / width_1)), (i_1 / width_1)), 0);
    return _e7;
}
#endif

#if !defined(NEMI_NO_LIGHT_GRID)
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (!defined(NEMI_NO_LIGHT_GRID)) && (defined(NEMI_LAND_LAMPS))
vec3 axis(int i_1) {
    return vec3(((i_1 == 0) ? 1.0 : 0.0), ((i_1 == 1) ? 1.0 : 0.0), ((i_1 == 2) ? 1.0 : 0.0));
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (!defined(NEMI_NO_LIGHT_GRID)) && (defined(NEMI_LAND_LAMPS))
bool inside_grid(vec3 cell_1, vec3 cells_1) {
    return ((((((cell_1.x >= 0.0) && (cell_1.y >= 0.0)) && (cell_1.z >= 0.0)) && (cell_1.x < cells_1.x)) && (cell_1.y < cells_1.y)) && (cell_1.z < cells_1.z));
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (!defined(NEMI_NO_LIGHT_GRID)) && (defined(NEMI_LAND_LAMPS))
int cell_number(vec3 cell_1, vec3 cells_1) {
    return int((cell_1.x + (cells_1.x * (cell_1.y + (cells_1.y * cell_1.z)))));
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (!defined(NEMI_NO_LIGHT_GRID)) && (defined(NEMI_LAND_LAMPS))
bool flag(float flags_1, int bit_1) {
    int _e3 = (int(flags_1) / bit_1);
    return ((_e3 - 2 * (_e3 / 2)) == 1);
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (!defined(NEMI_NO_LIGHT_GRID)) && (defined(NEMI_LAND_LAMPS))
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

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (!defined(NEMI_NO_LIGHT_GRID)) && (defined(NEMI_LAND_LAMPS))
float probe_sees(vec4 plane_1, vec3 q_1, float distance_1) {
    float square_1 = dot(plane_1.yzw, plane_1.yzw);
    float ratio_1 = dot(plane_1.yzw, q_1);
    if (((ratio_1 > 0.0) && ((ratio_1 * ratio_1) > (((0.0001 * square_1) * distance_1) * distance_1)))) {
        return ((ratio_1 <= (1.0 + (0.03 * sqrt(square_1)))) ? 1.0 : 0.0);
    }
    return (((distance_1 - 0.03) <= plane_1.x) ? 1.0 : 0.0);
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (!defined(NEMI_NO_LIGHT_GRID)) && (defined(NEMI_LAND_LAMPS))
float probe_shadow(highp sampler2D light_map_1, int width_1, int offset_1, vec3 q_1, float distance_1, bool moments_1) {
    float plain_1 = 0.0;
    vec2 both_1 = vec2(0.0);
    int i_1 = 0;
    vec3 _e6 = cube_side(q_1);
    vec2 texel_var_1 = ((((_e6.yz * 0.5) + vec2(0.5)) * 4.0) - vec2(0.5));
    vec2 f_1 = fract(texel_var_1);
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
            ivec2 p_1 = ivec2(ivec2(clamp((floor(texel_var_1) + corner_1), vec2(0.0), vec2(3.0))));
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
    float part_var_1 = (spread_var_1 / (spread_var_1 + (more_1 * more_1)));
    return ((part_var_1 * part_var_1) * part_var_1);
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (!defined(NEMI_NO_LIGHT_GRID)) && (defined(NEMI_LAND_LAMPS))
vec3 three_dots(highp sampler2D light_map_1, int width_1, int i_1, vec4 n_1) {
    vec4 _e4 = number(light_map_1, width_1, i_1);
    vec4 _e8 = number(light_map_1, width_1, (i_1 + 1));
    vec4 _e12 = number(light_map_1, width_1, (i_1 + 2));
    return vec3(dot(_e4, n_1), dot(_e8, n_1), dot(_e12, n_1));
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (!defined(NEMI_NO_LIGHT_GRID)) && (defined(NEMI_LAND_LAMPS))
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

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (!defined(NEMI_NO_LIGHT_GRID)) && (defined(NEMI_LAND_LAMPS))
ivec3 cube_texel(int resolution_1, int side_1, ivec2 texel_var_1) {
    if (((((texel_var_1.x >= 0) && (texel_var_1.y >= 0)) && (texel_var_1.x < resolution_1)) && (texel_var_1.y < resolution_1))) {
        return ivec3(side_1, texel_var_1);
    }
    vec3 _e30 = cube_way(side_1, ((((vec2(vec2(texel_var_1)) + vec2(0.5)) * 2.0) / vec2(float(resolution_1))) - vec2(1.0)));
    vec3 _e31 = cube_side(_e30);
    return ivec3(int(_e31.x), min(max(ivec2(ivec2(floor((((_e31.yz * 0.5) + vec2(0.5)) * float(resolution_1))))), ivec2(0)), ivec2((resolution_1 - 1))));
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (!defined(NEMI_NO_LIGHT_GRID)) && (defined(NEMI_LAND_LAMPS))
int cube_place(S3_Shadow s_1, ivec3 at_1) {
    return ((((s_1.offset + 1) + ((at_1.x * s_1.resolution) * s_1.resolution)) + (at_1.z * s_1.resolution)) + at_1.y);
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (!defined(NEMI_NO_LIGHT_GRID)) && (defined(NEMI_LAND_LAMPS))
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

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (!defined(NEMI_NO_LIGHT_GRID)) && (defined(NEMI_LAND_LAMPS))
float cube_smooth(highp sampler2D light_map_1, int width_1, S3_Shadow s_1, ivec2 by_1, vec2 f_1) {
    float _e5 = cube_lit(light_map_1, width_1, s_1, by_1);
    float _e10 = cube_lit(light_map_1, width_1, s_1, (by_1 + ivec2(1, 0)));
    float _e17 = cube_lit(light_map_1, width_1, s_1, (by_1 + ivec2(0, 1)));
    float _e22 = cube_lit(light_map_1, width_1, s_1, (by_1 + ivec2(1, 1)));
    return mix(mix(_e5, _e10, f_1.x), mix(_e17, _e22, f_1.x), f_1.y);
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (!defined(NEMI_NO_LIGHT_GRID)) && (defined(NEMI_LAND_LAMPS))
float spline(float x_1) {
    float a_1 = abs(x_1);
    if ((a_1 < 1.0)) {
        return ((0.6666667 - (a_1 * a_1)) + (((0.5 * a_1) * a_1) * a_1));
    }
    return ((a_1 < 2.0) ? ((((2.0 - a_1) * (2.0 - a_1)) * (2.0 - a_1)) / 6.0) : 0.0);
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (!defined(NEMI_NO_LIGHT_GRID)) && (defined(NEMI_LAND_LAMPS))
float cube_shadow(highp sampler2D light_map_1, int width_1, int offset_1, vec3 from_1, vec3 n_1, float facing_1, int most_1) {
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
    float texel_var_1 = ((2.0 * length(from_1)) / float(resolution_1));
    vec3 p_1 = (from_1 + (n_1 * (texel_var_1 * (0.5 + (1.5 * sqrt(max((1.0 - (facing_1 * facing_1)), 0.0)))))));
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
    S3_Shadow s_1 = S3_Shadow(offset_1, int(_e43.x), base_1, resolution_1, way_1, n_1, distance_1, (abs(_e10.y) + ((texel_var_1 * 0.5) * (1.0 - facing_1))));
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
)"
R"(                while(true) {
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
            spread_var_1 = clamp((((source_1 * (distance_1 - caster_1)) / max(caster_1, 0.001)) / max((texel_var_1 * 1.5), 1e-6)), 1.0, 2.0);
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
#endif

#endif
#if NEMI_HDR
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
vec3 encode(vec3 c_1) {
    {
        return max(c_1, vec3(0.0));
    }
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
vec3 tone(vec3 c_1, bool map_1) {
    {
        return max(c_1, vec3(0.0));
    }
}
#endif

#endif
#if !NEMI_HDR
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
vec3 encode(vec3 c_1) {
    return sqrt(c_1);
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
vec3 tone(vec3 c_1, bool map_1) {
    if (map_1) {
        return clamp(((c_1 * ((2.51 * c_1) + vec3(0.03))) / ((c_1 * ((2.43 * c_1) + vec3(0.59))) + vec3(0.14))), vec3(0.0), vec3(1.0));
    }
    return clamp(c_1, vec3(0.0), vec3(1.0));
}
#endif

#endif
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (defined(NEMI_LAND_LAMPS))
float cloud_shade_buf0_(vec3 place_1) {
    float much_1 = u6[3].x;
    if ((much_1 <= 0.0)) {
        return 1.0;
    }
    vec4 clouds_1 = u6[2];
    vec2 q_1 = ((place_1.xz * clouds_1.z) + clouds_1.xy);
    float v_1 = ((((sin(q_1.x) * sin((q_1.y * 1.31))) + ((0.6 * sin((((q_1.x * 2.13) + (q_1.y * 1.71)) + 1.7))) * sin(((q_1.y * 2.37) - (q_1.x * 0.93))))) * 0.4) + 0.5);
    return (1.0 - (smoothstep((1.0 - clouds_1.w), (1.25 - clouds_1.w), v_1) * much_1));
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (defined(NEMI_LAND_LAMPS))
S3_Near near_lamp_buf1_(int i_1, vec3 place_1) {
    float fade_1 = 0.0;
    vec4 _e6 = u6[(5 + i_1)];
    vec3 to_1 = (_e6.xyz - place_1);
    float square_1 = dot(to_1, to_1);
    float radius_1 = u6[(5 + i_1)].w;
    float left_1 = clamp((1.0 - (square_1 / (radius_1 * radius_1))), 0.0, 1.0);
    fade_1 = (left_1 * left_1);
    vec3 way_1 = (to_1 * (1.0 / sqrt(max(square_1, 1e-6))));
    vec4 spot_1 = u6[(26 + i_1)];
    if ((spot_1.w > -1.5)) {
        float _e45 = u6[(13 + i_1)].w;
        float cone_1 = smoothstep(spot_1.w, _e45, dot(-(way_1), spot_1.xyz));
        float _e50 = fade_1;
        fade_1 = ((_e50 * cone_1) * cone_1);
    }
    float _e53 = fade_1;
    return S3_Near(way_1, _e53, sqrt(square_1));
}
#endif

#if defined(NEMI_NO_LIGHT_GRID)
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (defined(NEMI_LAND_LAMPS))
bool has_grid_buf2_() {
    {
        return false;
    }
}
#endif

#endif
#if !defined(NEMI_NO_LIGHT_GRID)
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (defined(NEMI_LAND_LAMPS))
bool has_grid_buf2_() {
#if defined(NEMI_MOBILE_SINGLE_COMPARE)
    {
        return false;
    }
#endif
    float _e6 = u6[22].x;
    return (_e6 > 0.0);
}
#endif

#endif
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (defined(NEMI_LAND_LAMPS))
vec2 map_uv_buf3_(vec2 place_1) {
    vec4 _e3 = u6[0];
    float _e9 = u6[0].z;
    vec2 uv_1 = ((place_1 - _e3.xy) * _e9);
    float _e19 = u6[1].z;
    return vec2(uv_1.x, ((_e19 > 0.5) ? (1.0 - uv_1.y) : uv_1.y));
}
#endif

#if defined(NEMI_NO_LIGHT_GRID)
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (defined(NEMI_LAND_LAMPS))
S3_Lit grid_light_buf6_(vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    {
        return S3_Lit(vec3(0.0), vec3(0.0), 1.0);
    }
}
#endif

#endif
#if !defined(NEMI_NO_LIGHT_GRID)
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (defined(NEMI_LAND_LAMPS))
S3_GridLamp grid_lamp_buf4_(highp sampler2D light_map_1, int width_1, int at_1, vec3 place_1, vec3 n_1, bool inside_1, int taps_1) {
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
    vec4 _e84 = u6[23];
    float _e93 = emits_1;
    lamp_1.light = ((((_e42.xyz * _e84.xyz) * ((fade_1 * fade_1) / (1.0 + square_1))) * _e79) * _e93);
    lamp_1.way = way_1;
    lamp_1.facing = facing_1;
    S3_GridLamp _e97 = lamp_1;
    return _e97;
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (defined(NEMI_LAND_LAMPS))
vec4 bounced_buf5_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1) {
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
    float _e6 = u6[22].w;
    int width_1 = int(_e6);
    float _e11 = u6[23].w;
    if (!((_e11 < 0.5))) {
        vec4 _e18 = number(light_map_1, width_1, 0);
        local_1 = (_e18.z <= 0.0);
    } else {
        local_1 = true;
    }
)"
R"(    bool _e23 = local_1;
    if (_e23) {
        return vec4(0.0, 0.0, 0.0, 1.0);
    }
    vec4 grid_1 = u6[21];
    vec4 _e34 = u6[22];
    vec3 cells_1 = _e34.xyz;
    vec3 at_1 = (((place_1 - grid_1.xyz) * grid_1.w) - vec3(0.5));
    vec3 f_1 = fract(at_1);
    float _e47 = u6[23].w;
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
                vec4 _e296 = u6[23];
                value_1 = (_e293 * _e296.xyz);
            }
            bool _e301 = flag(_e208.w, 2);
            if (_e301) {
                vec4 _e306 = u6[24];
                vec4 _e310 = u6[24];
                local_2 = (dot(_e306.xyz, _e310.xyz) > 0.0);
            } else {
                local_2 = false;
            }
            bool _e316 = local_2;
            if (_e316) {
                vec3 _e317 = value_1;
                vec3 _e320 = three_dots(light_map_1, width_1, (offset_1 + 100), side_1);
                vec4 _e323 = u6[24];
                value_1 = (_e317 + (_e320 * _e323.xyz));
            }
            bool _e329 = flag(_e208.w, 4);
            if (_e329) {
                vec4 _e334 = u6[25];
                vec4 _e338 = u6[25];
                local_3 = (dot(_e334.xyz, _e338.xyz) > 0.0);
            } else {
                local_3 = false;
            }
            bool _e344 = local_3;
            if (_e344) {
                vec3 _e345 = value_1;
                vec3 _e348 = three_dots(light_map_1, width_1, (offset_1 + 103), side_1);
                vec4 _e351 = u6[25];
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

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (defined(NEMI_LAND_LAMPS))
S3_Lit grid_light_buf6_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    S3_Lit lit_1 = S3_Lit(vec3(0.0), vec3(0.0), 0.0);
    int i_1 = 0;
    vec4 _e7 = bounced_buf5_(light_map_1, place_1, n_1);
    lit_1 = S3_Lit((_e7.xyz * bounce_1), vec3(0.0), _e7.w);
    vec4 _e17 = u6[21];
    float _e23 = u6[21].w;
    vec3 cell_1 = floor(((place_1 - _e17.xyz) * _e23));
    vec4 _e28 = u6[22];
    bool _e30 = inside_grid(cell_1, _e28.xyz);
    if (!(_e30)) {
        S3_Lit _e32 = lit_1;
        return _e32;
    }
    float _e36 = u6[22].w;
    int width_1 = int(_e36);
    vec4 _e40 = u6[22];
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
            S3_GridLamp _e66 = grid_lamp_buf4_(light_map_1, width_1, (int(_e43.x) + (_e60 * 2)), place_1, n_1, false, 6);
            if ((_e66.facing <= 0.0)) {
                continue;
            }
            vec3 between_var_1 = (_e66.way + eye_1);
            vec3 half_1 = (between_var_1 * (1.0 / sqrt(max(dot(between_var_1, between_var_1), 1e-6))));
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

#endif
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (defined(NEMI_LAND_LAMPS))
float room_distance_buf7_(int row_1, vec3 place_1) {
    vec4 turn_1 = u6[(row_1 + 3)];
    vec4 _e9 = u6[row_1];
    vec3 q_1 = (place_1 - _e9.xyz);
    vec4 _e33 = u6[(row_1 + 1)];
    return length(max((abs(vec3(((q_1.x * turn_1.x) + (q_1.z * turn_1.y)), q_1.y, ((q_1.z * turn_1.x) - (q_1.x * turn_1.y)))) - _e33.xyz), vec3(0.0)));
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (defined(NEMI_LAND_LAMPS))
float room_least_buf8_(vec3 place_1) {
    float least_1 = 0.0;
    int i_1 = 0;
    float _e6 = u6[34].x;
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
            float much_1 = u6[(row_1 + 3)].z;
)"
R"(            if ((much_1 > 0.0)) {
                float _e27 = least_1;
                float _e33 = u6[(row_1 + 1)].w;
                float _e36 = room_distance_buf7_(row_1, place_1);
                least_1 = max(_e27, (much_1 * (1.0 - smoothstep(0.0, max(_e33, 0.001), _e36))));
            }
        }
    }
    float _e46 = least_1;
    return _e46;
}
#endif

#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (defined(NEMI_LAND_LAMPS))
float room_open_buf9_(vec3 place_1, vec3 n_1) {
    float open_1 = 1.0;
    int i_1 = 0;
    float inside_1 = 0.0;
    float _e7 = u6[34].x;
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
            float _e25 = u6[(row_1 + 1)].w;
            float _e28 = room_distance_buf7_(row_1, place_1);
            float w_1 = (1.0 - smoothstep(0.0, max(_e25, 0.001), _e28));
            if ((w_1 <= 0.0)) {
                continue;
            }
            float _e38 = u6[row_1].w;
            inside_1 = _e38;
            vec4 door_1 = u6[(row_1 + 2)];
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
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (defined(NEMI_LAND_LAMPS))
S3_Lit light_without_lamps_buf10_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    S3_Lit from_grid_1 = S3_Lit(vec3(0.0), vec3(0.0), 0.0);
    S3_Lit lit_1 = S3_Lit(vec3(0.0), vec3(0.0), 0.0);
    float _e7 = room_open_buf9_(place_1, n_1);
    float _e8 = room_least_buf8_(place_1);
    bool _e9 = has_grid_buf2_();
    if (_e9) {
        S3_Lit _e10 = grid_light_buf6_(place_1, n_1, eye_1, rough_1, bounce_1);
        from_grid_1 = _e10;
        float _e14 = from_grid_1.open;
        from_grid_1.open = max((_e14 * _e7), _e8);
        S3_Lit _e17 = from_grid_1;
        return _e17;
    }
    lit_1 = S3_Lit(vec3(0.0), vec3(0.0), max(_e7, _e8));
    float gloss_1 = (1.0 - rough_1);
    float _e30 = u6[0].w;
    if ((_e30 > 0.5)) {
        vec2 _e34 = map_uv_buf3_(place_1.xz);
        vec2 edge_1 = min(_e34, (vec2(1.0) - _e34));
        float _e42 = u6[1].y;
        float fade_1 = (_e42 * clamp((min(edge_1.x, edge_1.y) * 7.0), 0.0, 1.0));
        vec4 _e54 = textureLod(light_map_1, vec2(_e34), 0.0);
        lit_1.diffuse = ((_e54.xyz * fade_1) * (0.4 + (0.3 * max(n_1.y, 0.0))));
        float _e68 = u6[4].x;
        if (((_e68 > 0.5) && (gloss_1 > 0.35))) {
            vec3 r_1 = reflect(-(eye_1), n_1);
            vec2 _e88 = map_uv_buf3_((place_1.xz + (r_1.xz * (1.0 + (2.0 * max(r_1.y, 0.0))))));
            vec4 _e90 = textureLod(light_map_1, vec2(_e88), 0.0);
            lit_1.shine = (_e90.xyz * ((fade_1 * (gloss_1 - 0.35)) * 1.6));
        }
    }
    S3_Lit _e98 = lit_1;
    return _e98;
}
#endif

#endif
#if !defined(NEMI_NO_LIGHT_GRID)
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (defined(NEMI_LAND_LAMPS))
S3_Lit light_without_lamps_buf10_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    S3_Lit from_grid_1 = S3_Lit(vec3(0.0), vec3(0.0), 0.0);
    S3_Lit lit_1 = S3_Lit(vec3(0.0), vec3(0.0), 0.0);
    float _e7 = room_open_buf9_(place_1, n_1);
    float _e8 = room_least_buf8_(place_1);
    bool _e9 = has_grid_buf2_();
    if (_e9) {
        S3_Lit _e10 = grid_light_buf6_(light_map_1, place_1, n_1, eye_1, rough_1, bounce_1);
        from_grid_1 = _e10;
        float _e14 = from_grid_1.open;
        from_grid_1.open = max((_e14 * _e7), _e8);
        S3_Lit _e17 = from_grid_1;
        return _e17;
    }
    lit_1 = S3_Lit(vec3(0.0), vec3(0.0), max(_e7, _e8));
    float gloss_1 = (1.0 - rough_1);
    float _e30 = u6[0].w;
    if ((_e30 > 0.5)) {
        vec2 _e34 = map_uv_buf3_(place_1.xz);
        vec2 edge_1 = min(_e34, (vec2(1.0) - _e34));
        float _e42 = u6[1].y;
        float fade_1 = (_e42 * clamp((min(edge_1.x, edge_1.y) * 7.0), 0.0, 1.0));
        vec4 _e54 = textureLod(light_map_1, vec2(_e34), 0.0);
        lit_1.diffuse = ((_e54.xyz * fade_1) * (0.4 + (0.3 * max(n_1.y, 0.0))));
        float _e68 = u6[4].x;
        if (((_e68 > 0.5) && (gloss_1 > 0.35))) {
            vec3 r_1 = reflect(-(eye_1), n_1);
            vec2 _e88 = map_uv_buf3_((place_1.xz + (r_1.xz * (1.0 + (2.0 * max(r_1.y, 0.0))))));
            vec4 _e90 = textureLod(light_map_1, vec2(_e88), 0.0);
            lit_1.shine = (_e90.xyz * ((fade_1 * (gloss_1 - 0.35)) * 1.6));
        }
    }
    S3_Lit _e98 = lit_1;
    return _e98;
}
#endif

#endif
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (defined(NEMI_LAND_LAMPS))
S3_Lit material_light_buf11_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    S3_Lit lit_1 = S3_Lit(vec3(0.0), vec3(0.0), 0.0);
    int i_1 = 0;
    S3_Lit _e7 = light_without_lamps_buf10_(light_map_1, place_1, n_1, eye_1, rough_1, bounce_1);
    lit_1 = _e7;
    bool _e9 = has_grid_buf2_();
    if (_e9) {
        S3_Lit _e10 = lit_1;
        return _e10;
    }
    float _e14 = u6[1].x;
    int i_end_1 = min(int(_e14), 8);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e72 = i_1;
            i_1 = (_e72 + 1);
        }
        loop_init_1 = false;
        int _e20 = i_1;
        if ((_e20 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e22 = i_1;
            S3_Near _e23 = near_lamp_buf1_(_e22, place_1);
            S3_Lit before_1 = lit_1;
            int _e26 = i_1;
            vec4 _e30 = u6[(13 + _e26)];
            vec3 light_1 = _e30.xyz;
            vec3 way_1 = _e23.way;
            float fade_1 = _e23.fade;
            float power_1 = mix(8.0, 256.0, ((1.0 - rough_1) * (1.0 - rough_1)));
            float facing_1 = max(dot(n_1, way_1), 0.0);
            lit_1 = S3_Lit((before_1.diffuse + (light_1 * ((fade_1 * (facing_1 - 0.5)) * 0.6))), (before_1.shine + (light_1 * (fade_1 * (((facing_1 * pow(max(dot(n_1, normalize((way_1 + eye_1))), 0.0), power_1)) * (power_1 + 8.0)) * 0.04)))), before_1.open);
        }
    }
    vec3 _e76 = lit_1.diffuse;
    lit_1.diffuse = max(_e76, vec3(0.0));
    S3_Lit _e80 = lit_1;
    return _e80;
}
#endif

void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    uint word_1 = 0u;
    int i_1 = 0;
    S4_Cell cell_1 = S4_Cell(0u, 0u, 0.0, 0u, 0u, false);
    bool local_1 = false;
    vec2 p_1 = vec2(0.0);
    vec2 dx_1 = vec2(0.0);
    vec2 dy_1 = vec2(0.0);
    S9_Hit hit_1 = S9_Hit(vec3(0.0), vec3(0.0), vec3(0.0), vec2(0.0), 0.0, false, false, false, 0.0, ivec2(0), vec2(0.0), 0.0, 0.0, 0.0, false, 0.0);
    bool may_be_1 = false;
    bool is_plain_1 = true;
    bool sure_1 = true;
    bool local_2 = false;
    bool local_3 = false;
    bool local_4 = false;
    vec3 raw_1 = vec3(0.0);
    S5_Surface s_1 = S5_Surface(vec3(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    int i_2 = 0;
    bool local_5 = false;
    S5_Surface one_1 = S5_Surface(vec3(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    vec3 flat_1 = vec3(0.0);
    vec3 along_1 = vec3(0.0);
    vec3 n_1 = vec3(0.0);
    Drawn drawn_1 = Drawn(vec4(0.0), vec4(0.0), 0.0);
    vec2 pixel_1 = vec2(0.0);
    float lit_1 = 1.0;
    vec3 around_1 = vec3(0.0);
    vec3 more_1 = vec3(0.0);
    vec3 place_1 = corner_1.place;
    vec3 px_1 = dFdx(place_1);
    vec3 py_1 = dFdy(place_1);
    ivec4 _e12 = u2.control;
    ivec4 _e15 = u2.origin;
    ivec2 _e17 = cell_at(_e12, _e15, place_1.xz);
    uint _e21 = u2.flags.x;
    word_1 = _e21;
    ivec4 _e25 = u2.control;
    int _e30 = u2.control.z;
    bool _e31 = is_near(_e17, _e25.xy, _e30);
    if (_e31) {
        int _e36 = u2.control.z;
        uint _e37 = near_word(tex2, _e17, _e36);
        word_1 = _e37;
    }
#if defined(NEMI_LAND_FAR)
    {
        ivec4 _e41 = u2.control;
        int _e46 = u2.control.z;
        bool _e47 = is_near(_e17, _e41.xy, _e46);
        int _e55 = u4.range.y;
        int _e64 = u4.range.z;
        if (((!(_e47) && (min(_e17.x, _e17.y) >= _e55)) && (max(_e17.x, _e17.y) <= _e64))) {
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e92 = i_1;
                    i_1 = (_e92 + 1);
                }
                loop_init_1 = false;
                int _e70 = i_1;
                if ((_e70 < 24)) {
                } else {
                    break;
                }
                {
                    int _e72 = i_1;
                    int _e76 = u4.range.x;
                    if ((_e72 >= _e76)) {
                        break;
                    }
                    int _e80 = i_1;
                    ivec4 _e82 = u4.maps[_e80];
                    bool _e83 = is_far(_e82, _e17);
                    if (_e83) {
                        int _e87 = i_1;
                        ivec4 _e89 = u4.maps[_e87];
                        uint _e90 = far_word(tex43, _e89, _e17);
                        word_1 = _e90;
                        break;
                    }
                }
            }
        }
    }
#endif
    uint _e94 = word_1;
    S4_Cell _e95 = cell_of(_e94);
    cell_1 = _e95;
    uint _e100 = u2.flags.y;
    uint _e102 = cell_1.base;
    bool _e103 = there_is(_e100, _e102);
    if (_e103) {
        uint _e109 = u2.flags.y;
        uint _e111 = cell_1.top;
        bool _e112 = there_is(_e109, _e111);
        local_1 = _e112;
    } else {
        local_1 = false;
    }
    bool is_known_1 = local_1;
    if (!(is_known_1)) {
        uint _e119 = u2.flags.x;
        S4_Cell _e120 = cell_of(_e119);
        cell_1 = _e120;
    }
    vec3 _e121 = up_from_ground(px_1, py_1);
    p_1 = place_1.xz;
    dx_1 = px_1.xz;
    dy_1 = py_1.xz;
    vec2 _e128 = p_1;
    S9_Hit _e131 = missed(place_1, _e121, _e128, corner_1.position.z);
    hit_1 = _e131;
#if NEMI_LAND_GRAINS >= 1
    {
        uint _e137 = cell_1.base;
        uint _e139 = cell_1.top;
        float _e141 = cell_1.share;
        uint number_var_1 = ((_e141 >= 1.0) ? _e139 : _e137);
        S6_Grain g_1 = u8.all_[int(number_var_1)];
        S6_Lattice lattice_1 = u8.lattices[int(number_var_1)];
        uint _e158 = cell_1.top;
        S6_Grain second_1 = u8.all_[int(_e158)];
        float from_zero_1 = g_1.shape.z;
#if NEMI_LAND_GRAINS == 3
        {
            float old_x_1 = dFdx(corner_1.old.z);
            float old_y_1 = dFdy(corner_1.old.z);
            if (is_known_1) {
                uint _e176 = u2.flags.x;
                S4_Cell _e177 = cell_1;
                ivec4 _e180 = u2.control;
                ivec4 _e183 = u2.origin;
                float _e187 = u2.params.x;
                S6_Ray _e196 = prepared_rest(tex6, tex2, _e176, _e177, _e17, _e180, _e183, _e187, u0.level, u0.atlas, u0.mask, u0.options.x, place_1, _e121, px_1, py_1, corner_1.old, old_x_1, old_y_1, u1.eye.xyz, g_1, second_1);
)"
R"(                may_be_1 = _e196.good;
#if defined(NEMI_LAND_TRACE)
                {
                    if (_e196.good) {
                        S9_Hit _e207 = trace_layers(tex45, tex5, _e196, place_1, _e121, corner_1.position.z, u1.view_projection, from_zero_1, true);
                        hit_1 = _e207;
                    }
                }
#endif
            }
        }
#else
        {
#if NEMI_LAND_GRAINS == 2
            {
                S4_Cell _e211 = cell_1;
                bool _e212 = is_simple(_e211);
                is_plain_1 = _e212;
                bool _e213 = is_plain_1;
                if ((is_known_1 && !(_e213))) {
#if defined(NEMI_LAND_PAGES)
                    {
                        ivec4 a_1 = u3.layers[int(number_var_1)];
                        uint _e227 = cell_1.top;
                        ivec4 b_1 = u3.layers[int(_e227)];
                        sure_1 = (((a_1.z == -1) || (a_1.w == 1)) && ((b_1.z == -1) || (b_1.w == 1)));
                    }
#endif
                    float _e252 = u2.palette[int(number_var_1)].z;
                    uint _e257 = cell_1.top;
                    float _e261 = u2.palette[int(_e257)].z;
                    S4_Cell _e264 = cell_1;
                    ivec4 _e267 = u2.control;
                    ivec4 _e270 = u2.origin;
                    float _e274 = u2.params.x;
                    bool _e277 = sure_1;
                    S6_Grain _e278 = below_grains(g_1);
                    S6_Grain _e279 = below_grains(second_1);
                    S6_Ray _e280 = prepared(tex6, ivec2(int(_e252), int(_e261)), _e264, _e17, _e267, _e270, _e274, place_1, _e121, px_1, py_1, u1.eye.xyz, _e277, _e278, _e279);
                    may_be_1 = _e280.good;
#if defined(NEMI_LAND_TRACE)
                    {
                        if (_e280.good) {
                            S9_Hit _e291 = trace_layers(tex45, tex5, _e280, place_1, _e121, corner_1.position.z, u1.view_projection, from_zero_1, false);
                            hit_1 = _e291;
                        }
                    }
#endif
                }
                bool _e292 = is_plain_1;
                if (((is_known_1 && _e292) && (g_1.keys.w != 0u))) {
                    is_plain_1 = false;
                    S6_Grain _e300 = below_grains(g_1);
                    S4_Cell _e303 = cell_1;
                    vec2 _e304 = p_1;
                    vec2 _e305 = dx_1;
                    vec2 _e306 = dy_1;
                    Chart _e307 = chart_of(tex6, int(number_var_1), _e303, _e304, _e305, _e306);
                    S4_Cell _e308 = cell_1;
                    ivec4 _e311 = u2.control;
                    ivec4 _e314 = u2.origin;
                    vec2 _e315 = p_1;
                    vec2 _e316 = dx_1;
                    vec2 _e317 = dy_1;
                    bool _e321 = heights_fit(_e308, _e17, _e311, _e314, _e315, _e316, _e317, _e121, _e300, _e307.uv, _e307.dx, _e307.dy);
                    may_be_1 = _e321;
#if defined(NEMI_LAND_TRACE)
                    {
                        bool _e323 = may_be_1;
                        if (_e323) {
                            S9_Hit _e333 = trace_heights(place_1, _e121, px_1, py_1, _e307.uv, _e307.dx, _e307.dy, u1.eye.xyz, corner_1.position.z, u1.view_projection, _e300, tex45);
                            hit_1 = _e333;
                            S4_Cell c_1 = cell_1;
                            ivec4 control_1 = u2.control;
                            ivec4 origin_1 = u2.origin;
                            vec2 p_2 = p_1;
                            vec2 dx_2 = dx_1;
                            vec2 dy_2 = dy_1;
                            bool _e345 = hit_1.trace_complete;
                            if (_e345) {
                                bool _e348 = has_both(g_1);
                                if (_e348) {
                                    bool _e351 = grains_fit(c_1, _e17, control_1, origin_1, p_2, dx_2, dy_2, _e121, g_1);
                                    local_3 = _e351;
                                } else {
                                    local_3 = false;
                                }
                                bool _e353 = local_3;
                                if (_e353) {
                                    float _e369 = largest(p_2);
                                    bool _e373 = inside_cell(control_1, origin_1, p_2, ((((g_1.shape.w / 0.6) + (2.0 * g_1.grain.x)) + max(length(dx_2), length(dy_2))) + (_e369 * 2.3841858e-7)));
                                    local_4 = _e373;
                                } else {
                                    local_4 = false;
                                }
                                bool _e375 = local_4;
                                local_2 = _e375;
                            } else {
                                local_2 = false;
                            }
                            bool _e377 = local_2;
                            if (_e377) {
                                uint _e394 = cell_1.turn;
                                uint _e398 = cell_1.scale;
                                vec4 _e406 = texelFetch(tex6, ivec2((int(((_e394 * 8u) + _e398)) * 3), int(number_var_1)), 0);
                                S6_Below on_1 = S6_Below((int(g_1.keys.w) - 1), ivec2(ivec2(_e300.shape.xy)), _e307.uv, _e307.dx, _e307.dy, _e300.metric.xy, _e406);
                                S9_Hit _e408 = hit_1;
                                vec2 _e409 = p_1;
                                vec2 _e410 = dx_1;
                                vec2 _e411 = dy_1;
                                S9_Hit _e421 = trace_grains(_e408, place_1, _e121, px_1, py_1, _e409, _e410, _e411, u1.eye.xyz, corner_1.position.z, u1.view_projection, vec2(1.0), g_1, lattice_1, tex45, on_1, true);
                                hit_1 = _e421;
                            }
                        }
                    }
#endif
                }
            }
#endif
            bool _e422 = is_plain_1;
            if ((is_known_1 && _e422)) {
                S4_Cell _e424 = cell_1;
                ivec4 _e427 = u2.control;
                ivec4 _e430 = u2.origin;
                vec2 _e431 = p_1;
                vec2 _e432 = dx_1;
                vec2 _e433 = dy_1;
                bool _e434 = grains_fit(_e424, _e17, _e427, _e430, _e431, _e432, _e433, _e121, g_1);
                may_be_1 = _e434;
#if defined(NEMI_LAND_TRACE)
                {
                    bool _e436 = may_be_1;
                    if (_e436) {
                        S6_Below on_2 = S6_Below(0, ivec2(0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec4(0.0));
                        S9_Hit _e451 = hit_1;
                        vec2 _e452 = p_1;
                        vec2 _e453 = dx_1;
                        vec2 _e454 = dy_1;
                        S9_Hit _e464 = trace_grains(_e451, place_1, _e121, px_1, py_1, _e452, _e453, _e454, u1.eye.xyz, corner_1.position.z, u1.view_projection, g_1.metric.xy, g_1, lattice_1, tex5, on_2, false);
                        hit_1 = _e464;
                    }
                }
#endif
            }
        }
#endif
        bool _e467 = hit_1.hit;
        bool _e469 = hit_1.trace_complete;
        hit_1.hit = (_e467 && _e469);
        bool _e472 = hit_1.hit;
        if (_e472) {
            vec3 _e474 = hit_1.position;
            p_1 = _e474.xz;
            S4_Cell _e476 = cell_1;
            bool _e477 = is_simple(_e476);
            if (_e477) {
                float _e479 = hit_1.local_footprint;
                vec2 _e480 = dx_1;
                vec2 _e482 = dy_1;
                float more_2 = max(1.0, (_e479 / max(max(length(_e480), length(_e482)), 1e-20)));
                vec2 _e490 = dx_1;
                dx_1 = (_e490 * more_2);
                vec2 _e492 = dy_1;
                dy_1 = (_e492 * more_2);
            }
        }
    }
#endif
    S5_Surface _e497 = nothing();
    s_1 = _e497;
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e792 = i_2;
            i_2 = (_e792 + 1);
        }
        loop_init_2 = false;
        int _e502 = i_2;
        if ((_e502 < 2)) {
        } else {
            break;
        }
        {
            int _e504 = i_2;
            if ((_e504 == 1)) {
                float _e510 = cell_1.share;
                float _e514 = cell_1.share;
                uint _e519 = cell_1.base;
                uint _e521 = cell_1.top;
                local_5 = (((_e510 <= 0.0) || (_e514 >= 1.0)) || (_e519 == _e521));
            } else {
                local_5 = false;
            }
            bool _e525 = local_5;
            if (_e525) {
                break;
            }
            uint _e527 = cell_1.base;
            uint _e529 = cell_1.top;
            int _e530 = i_2;
            float _e534 = cell_1.share;
            uint number_var_2 = (((_e530 == 1) || (_e534 >= 1.0)) ? _e529 : _e527);
            int slot_1 = int(number_var_2);
            vec4 _e543 = u2.palette[slot_1];
            ivec3 layers_1 = ivec3(ivec3(_e543.xyz));
            S4_Cell _e548 = cell_1;
            vec2 _e549 = p_1;
            vec2 _e550 = dx_1;
            vec2 _e551 = dy_1;
            Chart _e552 = chart_of(tex6, slot_1, _e548, _e549, _e550, _e551);
            float far_1 = max(smoothstep(1024.0, 2048.0, max(abs(_e552.uv.x), abs(_e552.uv.y))), smoothstep(1.0, 4.0, max(length(_e552.dx), length(_e552.dy))));
            S5_Surface _e572 = nothing();
            one_1 = _e572;
            if ((far_1 < 1.0)) {
                uint _e579 = u2.flags.z;
                bool _e580 = there_is(_e579, number_var_2);
#if defined(NEMI_LAND_PAGES)
                {
                    ivec4 _e585 = u3.layers[slot_1];
                    vec4 _e589 = u3.how[0];
                    vec4 _e593 = u3.how[1];
                    vec4 _e597 = u3.how[2];
                    int _e602 = u3.plan[0].z;
                    int _e607 = u3.plan[1].z;
                    int _e612 = u3.plan[2].z;
                    float _e617 = u2.params.w;
                    S5_Paged how_1 = S5_Paged(_e585, _e589, _e593, _e597, ivec3(_e602, _e607, _e612), _e617);
                    bool _e635 = cell_1.plain;
                    S5_Surface _e636 = paged(tex3, tex4, tex5, tex7, tex8, tex9, tex10, tex11, tex12, how_1, layers_1, _e552.anchor, _e552.uv, _e552.dx, _e552.dy, number_var_2, _e635, _e580);
                    one_1 = _e636;
                }
#else
                {
                    bool _e646 = cell_1.plain;
                    S5_Surface _e647 = direct(tex3, tex4, tex5, layers_1, _e552.anchor, _e552.uv, _e552.dx, _e552.dy, number_var_2, _e646, _e580);
                    one_1 = _e647;
                }
#endif
                float _e653 = one_1.n.x;
                float _e659 = one_1.n.y;
                float _e666 = one_1.n.x;
                float _e672 = one_1.n.y;
                float _e677 = one_1.n.z;
                one_1.n = vec3(((_e552.along.x * _e653) - (_e552.along.y * _e659)), ((_e552.along.y * _e666) + (_e552.along.x * _e672)), _e677);
                vec3 _e680 = one_1.base;
                raw_1 = _e680;
#if defined(NEMI_LAND_LOOK)
                {
                    Look look_1 = u5.all_[slot_1];
                    uvec4 _e691 = u5.origins[(4 * slot_1)];
                    uvec4 _e699 = u5.origins[((4 * slot_1) + 1)];
                    uvec4 _e707 = u5.origins[((4 * slot_1) + 2)];
                    uvec4 _e715 = u5.origins[((4 * slot_1) + 3)];
                    S10_Origins from_1 = S10_Origins(_e691, _e699, _e707, _e715);
                    vec3 _e719 = one_1.base;
                    vec2 _e720 = p_1;
                    vec2 _e721 = dx_1;
                    vec2 _e722 = dy_1;
                    vec3 _e726 = refine_albedo_from(from_1, _e719, _e720, _e721, _e722, look_1.metric, look_1.detail, look_1.keys);
                    one_1.base = _e726;
)"
R"(                }
#endif
            }
            if ((far_1 > 0.0)) {
                float _e737 = u2.params.y;
                vec4 paint_1 = textureLod(tex3, vec3(vec2(0.5), layers_1.x), _e737);
                float _e747 = u2.params.z;
                vec4 relief_1 = textureLod(tex4, vec3(vec2(0.5), layers_1.y), _e747);
                float _e757 = u2.params.w;
                vec4 _e758 = textureLod(tex5, vec3(vec2(0.5), layers_1.z), _e757);
                float height_1 = _e758.x;
                vec3 _e760 = raw_1;
                raw_1 = mix(_e760, paint_1.xyz, far_1);
                S5_Surface _e763 = one_1;
                S5_Surface _e772 = mixed(_e763, S5_Surface(paint_1.xyz, vec3(0.0, 0.0, 1.0), paint_1.w, relief_1.w, height_1), far_1);
                one_1 = _e772;
            }
            int _e773 = i_2;
            if ((_e773 == 0)) {
                S5_Surface _e776 = one_1;
                s_1 = _e776;
            } else {
                S5_Surface _e777 = s_1;
                S5_Surface _e778 = one_1;
                float _e780 = cell_1.share;
                float _e782 = s_1.height;
                float _e784 = one_1.height;
                float _e788 = u2.params.x;
                float _e789 = share_by_height(_e780, _e782, _e784, _e788);
                S5_Surface _e790 = mixed(_e777, _e778, _e789);
                s_1 = _e790;
            }
        }
    }
#if NEMI_LAND_GRAINS >= 1
    {
        bool _e796 = hit_1.hit;
        bool _e798 = hit_1.grain_hit;
        if ((_e796 && _e798)) {
            uint _e801 = cell_1.base;
            uint _e803 = cell_1.top;
            float _e805 = cell_1.share;
            int number_var_3 = int(((_e805 >= 1.0) ? _e803 : _e801));
            Look look_2 = u5.all_[number_var_3];
            S6_Grain grain_1 = u8.all_[number_var_3];
            vec3 _e820 = s_1.base;
            vec3 _e821 = raw_1;
            S9_Hit _e822 = hit_1;
            vec3 _e831 = coloured(_e820, _e821, _e822, look_2.metric, look_2.detail, uvec4(grain_1.keys.x, look_2.keys.yzw), grain_1.pigment);
            s_1.base = _e831;
        }
    }
#endif
    flat_1 = _e121;
#if NEMI_LAND_GRAINS == 3
    {
        bool _e835 = hit_1.hit;
        if (_e835) {
            vec3 _e837 = hit_1.normal;
            flat_1 = _e837;
        }
    }
#endif
    vec3 _e842 = flat_1;
    float _e844 = flat_1.x;
    along_1 = (vec3(1.0, 0.0, 0.0) - (_e842 * _e844));
    vec3 _e848 = along_1;
    vec3 _e849 = along_1;
    if ((dot(_e848, _e849) < 1e-8)) {
        vec3 _e857 = flat_1;
        float _e859 = flat_1.z;
        along_1 = (vec3(0.0, 0.0, 1.0) - (_e857 * _e859));
    }
    vec3 _e862 = along_1;
    along_1 = normalize(_e862);
    vec3 _e864 = along_1;
    vec3 _e865 = flat_1;
    vec3 across_1 = normalize(cross(_e864, _e865));
    vec3 _e868 = along_1;
    float _e871 = s_1.n.x;
    float _e875 = s_1.n.y;
    vec3 _e878 = flat_1;
    float _e881 = s_1.n.z;
    vec3 _e886 = way_or_up((((_e868 * _e871) + (across_1 * _e875)) + (_e878 * max(_e881, 0.001))));
    n_1 = _e886;
#if NEMI_LAND_GRAINS >= 1
    {
        bool _e890 = hit_1.hit;
        bool _e892 = hit_1.grain_hit;
        if ((_e890 && _e892)) {
            vec3 mapped_1 = n_1;
            vec3 source_1 = flat_1;
            vec3 grain_normal_1 = hit_1.normal;
            vec3 k_1 = cross(source_1, grain_normal_1);
            n_1 = normalize(((mapped_1 + cross(k_1, mapped_1)) + (cross(k_1, cross(k_1, mapped_1)) / vec3(max((1.0 + dot(source_1, grain_normal_1)), 0.01)))));
        }
    }
#endif
    float _e913 = s_1.rough;
    float rough_1 = clamp(_e913, 0.045, 1.0);
    vec3 _e918 = s_1.base;
    vec3 base_1 = max(_e918, vec3(0.0));
    float _e927 = hit_1.depth;
    drawn_1 = Drawn(vec4(0.0), vec4(0.0), _e927);
#if !defined(NEMI_LAND_CENTRE)
    {
#if NEMI_LAND_CAPTURE == 1
        {
            drawn_1.shown = vec4(base_1, 0.0);
        }
#else
        {
#if NEMI_LAND_CAPTURE == 2
            {
                vec3 _e937 = n_1;
                drawn_1.shown = vec4(_e937, rough_1);
            }
#else
            {
                pixel_1 = corner_1.position.xy;
#if defined(NEMI_LAND_TILE)
                {
                    vec2 _e945 = pixel_1;
                    pixel_1 = (u7.screen.xy + (_e945 * u7.screen.z));
                }
#endif
                vec3 _e952 = way_or_up(u1.sun.xyz);
                vec3 _e956 = hit_1.position;
                vec3 to_eye_1 = (u1.eye.xyz - _e956);
                vec3 _e958 = way_or_up(to_eye_1);
                float _e960 = s_1.open;
                float open_1 = clamp(_e960, 0.0, 1.0);
                vec3 _e967 = hit_1.position;
                vec3 _e968 = flat_1;
                S13_SunPlace _e970 = sun_place(u1, _e967, _e968, false);
                vec3 _e971 = flat_1;
                if ((dot(_e971, _e952) > 0.0)) {
                    vec2 _e977 = pixel_1;
                    float _e980 = sun_light(u1, tex0, _e970, _e977, 0.0, false);
                    lit_1 = _e980;
                }
                vec3 _e983 = decode(u1.sun_colour.xyz);
                vec3 sun_1 = (_e983 * u1.sun.w);
                vec3 _e989 = decode(u1.ground.xyz);
                vec3 _e992 = decode(u1.sky.xyz);
                float _e994 = n_1.y;
                around_1 = mix(_e989, _e992, ((_e994 * 0.5) + 0.5));
#if defined(NEMI_LAND_LAMPS)
                {
                    vec3 _e1007 = n_1;
                    S3_Lit _e1008 = material_light_buf11_(tex44, place_1, _e1007, _e958, rough_1, open_1);
                    vec3 _e1009 = around_1;
                    around_1 = (_e1009 * _e1008.open);
                    float _e1012 = lit_1;
                    float _e1013 = cloud_shade_buf0_(place_1);
                    lit_1 = (_e1012 * _e1013);
                    more_1 = ((base_1 * _e1008.diffuse) + ((0.04 + (0.15 * (1.0 - rough_1))) * _e1008.shine));
                }
#endif
                vec3 n_2 = n_1;
                vec3 around_2 = around_1;
                float lit_2 = lit_1;
                float r_1 = clamp(rough_1, 0.045, 1.0);
                float nl_1 = max(dot(n_2, _e952), 0.0);
                float nv_1 = max(dot(n_2, _e958), 0.0001);
                vec3 h_1 = normalize((_e952 + _e958));
                float nh_1 = max(dot(n_2, h_1), 0.0);
                float a_2 = (((r_1 * r_1) * r_1) * r_1);
                float d_1 = (((nh_1 * nh_1) * (a_2 - 1.0)) + 1.0);
                float k_2 = (((r_1 + 1.0) * (r_1 + 1.0)) * 0.125);
                float seen_1 = (0.25 / (((nl_1 * (1.0 - k_2)) + k_2) * ((nv_1 * (1.0 - k_2)) + k_2)));
                vec3 f_1 = (vec3(0.04) + (vec3(0.96) * pow((1.0 - max(dot(_e952, h_1), 0.0)), 5.0)));
                vec3 _e1101 = more_1;
                vec3 colour_1 = (((((base_1 * around_2) * open_1) * 0.96) + ((sun_1 * lit_2) * ((((vec3(1.0) - f_1) * base_1) * nl_1) + ((((a_2 / (d_1 * d_1)) * seen_1) * f_1) * nl_1)))) + _e1101);
                vec3 _e1105 = decode(u1.fog.xyz);
                float density_1 = u1.fog.w;
                float distance_1 = length(to_eye_1);
                vec3 _e1120 = tone(mix(colour_1, _e1105, (1.0 - exp((-(distance_1) * density_1)))), (u1.sky.w > 0.5));
                vec3 _e1121 = encode(_e1120);
                drawn_1.shown = vec4(_e1121, 1.0);
            }
#endif
        }
#endif
    }
#endif
#if defined(NEMI_LAND_TILE)
    {
        float _e1127 = hit_1.depth;
        drawn_1.about = vec4(_e1127, u7.owner.xyw);
#if NEMI_LAND_GRAINS >= 1
        {
            bool _e1134 = may_be_1;
            drawn_1.about.w = (_e1134 ? 2.0 : 1.0);
#if defined(NEMI_LAND_CANDIDATE)
            {
                bool _e1142 = hit_1.hit;
                drawn_1.about.w = (_e1142 ? 1.0 : 0.0);
            }
#endif
        }
#endif
    }
#endif
    Drawn _e1146 = drawn_1;
#if !defined(NEMI_LAND_CENTRE)
    _fs2p_location0 = _e1146.shown;
#endif
#if defined(NEMI_LAND_TILE)
    _fs2p_location1 = _e1146.about;
#endif
#if defined(NEMI_LAND_TRACE)
    gl_FragDepth = _e1146.depth;
#endif
    return;
}

)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Grid {
    float4x4 view_projection;
    int4 level_;
    float4 atlas;
    float4 parent;
    float4 options;
    int4 mask;
};

struct Tile {
    float4 crop;
    float4 screen;
    float4 owner;
};

struct Corner {
    float4 position [[position]];
    float3 place [[user(locn0)]];
#if NEMI_LAND_GRAINS == 3
    float3 old [[user(locn1)]];
#endif
};

struct S4_Cell {
    uint base;
    uint top;
    float share;
    uint turn;
    uint scale;
    bool plain;
};

struct S9_Hit {
    float3 position;
    float3 normal;
    float3 support_tangent;
    float2 uv;
    float depth;
    bool hit;
    bool grain_hit;
    bool trace_complete;
    float ray_metres;
    int2 grain_cell;
    float2 local_metric;
    float local_footprint;
    float visibility;
    float sun_visibility;
    bool by_graph;
    float graph_weight;
};

struct S6_Layer {
    bool good;
    float4 rows;
    float2 phase;
    float2 gx;
    float2 gy;
    int2 anchor;
    int2 wide;
    int layer;
    int picture;
    uint number;
    float raw_bound;
    float amplitude;
    float bound;
    float slope;
    float mix_slope;
    float often;
};

struct S6_Ray {
    bool good;
    S6_Layer a;
    S6_Layer b;
    float3 toward;
    float3 normal;
    float4 search;
    float rise;
    float limit;
    float bound;
    float share;
    float strength;
    bool is_mixed;
    bool plain;
    bool steady;
    float scale;
    float applied;
};

struct S6_Grain {
    float4 metric;
    float4 detail;
    uint4 keys;
    float4 grain;
    float4 shape;
    float4 view;
    float4 pigment;
};

struct S6_Toward {
    float3 way;
    float far;
};

struct S5_Tap {
    float2 uv;
    float2 dx;
    float2 dy;
    float weight;
    int turn;
};

struct Chart {
    float2 uv;
    float2 dx;
    float2 dy;
    int2 anchor;
    float2 along;
};

struct S15_Chart {
    bool good;
    float3 u;
    float3 v;
    float3 up;
    float3 dual_u;
    float3 dual_v;
    float3 toward;
    float3 dir;
    float max_ray;
    float2 mx;
    float2 my;
    bool fine;
};

struct S6_Lattice {
    uint2 cell;
    float2 phase;
};

struct S6_Below {
    int layer;
    int2 wide;
    float2 uv;
    float2 ux;
    float2 uy;
    float2 metric;
    float4 rows;
};

struct S5_Surface {
    float3 base;
    float3 n;
    float open;
    float rough;
    float height;
};

struct S14_Page {
    float2 uv;
    float2 scale;
    int layer;
    int level_;
};

struct S5_Paged {
    int4 layers_;
    float4 colour;
    float4 relief;
    float4 height;
    int3 levels;
    float last_level;
};

struct S7_Site {
    float2 uv;
    int turn;
};

struct S7_Tiles {
    float2 uv0;
    float2 uv1;
    float2 uv2;
    int3 turn;
    float3 weight;
    float gain;
};

struct S10_Origins {
    uint4 pocket;
    uint4 even;
    uint4 odd;
    uint4 fine;
};

struct S12_Frame {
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

struct S13_SunPlace {
    float2 uv;
    float depth;
    bool outside;
    float2 slope;
    float footprint;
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

struct Materials {
    float4 palette[32];
    int4 control;
    int4 origin;
    uint4 flags;
    float4 params;
};

struct Pages {
    int4 layers_[32];
    float4 how[3];
    int4 plan[3];
    int4 wanted;
    float4 scale;
};

struct FarMaps {
    int4 maps[24];
    int4 range;
};

struct Look {
    float4 metric;
    float4 detail;
    uint4 keys;
};

struct Looks {
    Look all_[32];
    float4 chart;
    uint4 origins[128];
};

struct Grains {
    S6_Grain all_[32];
    S6_Lattice lattices[32];
};

struct Drawn {
#if !defined(NEMI_LAND_CENTRE)
    float4 shown [[color(0)]];
#endif
#if defined(NEMI_LAND_TILE)
    float4 about [[color(1)]];
#endif
#if defined(NEMI_LAND_TRACE)
    float depth [[depth(any)]];
#endif
};

inline __attribute__((always_inline)) float height_at(texture2d_array<float> heights, int2 p, int2 base, int layer, int side) {
    return heights.read(uint2((p + base) % side), uint(layer)).x;
}

struct land_vertex_in {
    float4 at [[attribute(0)]];
#if defined(NEMI_LAND_SEAM)
    float2 height [[attribute(1)]];
#endif
};

vertex Corner vs_main(land_vertex_in in_ [[stage_in]], constant Grid& grid [[buffer(1)]]
#if defined(NEMI_LAND_TILE)
    , constant Tile& tile [[buffer(8)]]
#endif
#if !defined(NEMI_LAND_SEAM)
    , texture2d_array<float> grid_heights [[texture(41)]]
#endif
    ) {
    float4 at = in_.at;
#if defined(NEMI_LAND_SEAM)
    float2 height = in_.height;
#else
    float2 height = float2(0.0);
#endif
    float3 place = float3(0.0f);
    float3 old = float3(0.0f);
#if defined(NEMI_LAND_SEAM)
    {
        float2 xz = float2(float2(int2(int2(at.xy)) * 65536 + int2(int2(at.zw)) - grid.level_.xy)) * 0.01f;
        place = float3(xz.x, height.x - grid.options.x, xz.y);
    }
#else
    {
        int2 p = int2(int2(at.xy));
        int side = int(grid.atlas.z);
        int layer = grid.level_.w;
        float h = height_at(grid_heights, p, int2(int2(grid.atlas.xy)), layer, side);
        float edge = float(min(min(p.x, p.y), min(side - 1 - p.x, side - 1 - p.y)));
        if ((grid.atlas.w > 0.0f) && (edge < grid.atlas.w)) {
            float part_var = 1.0f - smoothstep(0.0f, grid.atlas.w, edge);
            if (grid.mask.x > 0) {
                int2 phase = (grid.mask.yz + p * grid.level_.z) % grid.mask.x;
                int distance_ = min(min(phase.x, phase.y), min(grid.mask.x - phase.x, grid.mask.x - phase.y));
                part_var = part_var * smoothstep(0.0f, float(grid.level_.z) * grid.atlas.w, float(distance_));
            }
            int2 q = p + int2(int2(grid.parent.xy));
            int2 odd = q % 2;
            int2 base = int2(int2(grid.parent.zw));
            float2 f = float2(float2(odd)) * 0.5f;
            float a = height_at(grid_heights, q / 2, base, layer + 1, side);
            float b = height_at(grid_heights, q / 2 + int2(1, 0), base, layer + 1, side);
            float c = height_at(grid_heights, q / 2 + int2(1, 1), base, layer + 1, side);
            float d = height_at(grid_heights, q / 2 + int2(0, 1), base, layer + 1, side);
            float coarse = select(a + (d - a) * f.y + (c - d) * f.x, a + (b - a) * f.x + (c - b) * f.y, f.x >= f.y);
            if ((part_var > 0.0f) && ((odd.x != 0) || (odd.y != 0))) {
                h = clamp(h + (coarse - h) * part_var, min(h, coarse), max(h, coarse));
            }
        }
        float2 xz = float2(float2(grid.level_.xy + p * grid.level_.z)) * 0.01f;
        place = float3(xz.x, h - grid.options.x, xz.y);
#if NEMI_LAND_GRAINS == 3
        {
            old = float3(float2(float2(p)), place.y);
            if (((grid.level_.w == 0) && (grid.mask.w > 0)) && (grid.atlas.w == 0.0f)) {
                old.z = height_at(grid_heights, p, int2(int2(grid.atlas.xy)), grid.mask.w, side) - grid.options.x;
            }
        }
#endif
    }
#endif
    float4 position = grid.view_projection * float4(place, 1.0f);
#if defined(NEMI_LAND_TILE)
    {
        position = float4(position.xy * tile.crop.xy + position.w * tile.crop.zw, position.zw);
    }
#endif
    return Corner{position, place,
#if NEMI_LAND_GRAINS == 3
old,
#endif
};
}

inline __attribute__((always_inline)) int2 cell_at(int4 control, int4 origin, float2 p) {
    return origin.xy + int2(int2(floor((p * 100.0f + float2(float2(origin.zw))) / float(control.w))));
}

inline __attribute__((always_inline)) bool is_near(int2 cell, int2 origin, int side) {
    int2 at = cell - origin;
    return (((at.x >= 0) && (at.y >= 0)) && (at.x < side)) && (at.y < side);
}

inline __attribute__((always_inline)) uint word_of(float4 bytes) {
    int4 b = int4(int4(floor(clamp(bytes, float4(0.0f), float4(1.0f)) * 255.0f + 0.5f)));
    return ((uint(b.x) | (uint(b.y) << 8)) | (uint(b.z) << 16)) | (uint(b.w) << 24);
}

inline __attribute__((always_inline)) int divided(int a, int b) {
    if (a >= 0) {
        return a / b;
    }
    return (-1) - ((-1) - a) / b;
}

inline __attribute__((always_inline)) int2 part_of(int2 a, int b) {
    return int2(divided(a.x, b), divided(a.y, b));
}

inline __attribute__((always_inline)) int2 rest_of(int2 a, int b) {
    return a - part_of(a, b) * b;
}

inline __attribute__((always_inline)) uint near_word(texture2d<float> near_map, int2 cell, int side) {
    return word_of(near_map.read(uint2(rest_of(cell, side))));
}

inline __attribute__((always_inline)) bool is_far(int4 map, int2 cell) {
    int2 page_var = part_of(part_of(cell, map.z), 32) - map.xy;
    return (((page_var.x >= 0) && (page_var.y >= 0)) && (page_var.x < 4)) && (page_var.y < 4);
}

inline __attribute__((always_inline)) uint far_word(texture2d<float> far_map, int4 map, int2 cell) {
    int2 coarse = part_of(cell, map.z);
    return word_of(far_map.read(uint2(rest_of(part_of(coarse, 32), 4) * 32 + rest_of(coarse, 32) + int2(0, map.w))));
}

inline __attribute__((always_inline)) S4_Cell cell_of(uint word) {
    return S4_Cell{word & 31u, (word >> 5) & 31u, float((word >> 10) & 255u) / 255.0f, (word >> 18) & 15u, (word >> 22) & 7u, ((word >> 25) & 1u) != 0u};
}

inline __attribute__((always_inline)) bool there_is(uint materials, uint slot) {
    return ((materials >> slot) & 1u) != 0u;
}

inline __attribute__((always_inline)) float3 up_from_ground(float3 px, float3 py) {
    float3 n = cross(px / max(length(px), 1e-20f), py / max(length(py), 1e-20f));
    if (!(dot(n, n) > 1e-10f)) {
        return float3(0.0f, 1.0f, 0.0f);
    }
    return normalize(n) * select(1.0f, -1.0f, n.y < 0.0f);
}

inline __attribute__((always_inline)) S9_Hit missed(float3 position, float3 normal, float2 uv, float depth) {
    return S9_Hit{position, normal, float3(0.0f), uv, depth, false, false, true, 0.0f, int2(0), float2(0.0f), 0.0f, 0.0f, 1.0f, false, 0.0f};
}

inline __attribute__((always_inline)) S6_Layer no_layer() {
    return S6_Layer{false, float4(0.0f), float2(0.0f), float2(0.0f), float2(0.0f), int2(0), int2(0), 0, 0, 0u, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
}

inline __attribute__((always_inline)) S6_Ray no_ray() {
    return S6_Ray{false, no_layer(), no_layer(), float3(0.0f), float3(0.0f), float4(0.0f), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, false, false, false, 0.0f, 0.0f};
}

inline __attribute__((always_inline)) bool on_near_map(int4 control, int2 at) {
    return (control.w > 0) && is_near(at, control.xy, control.z);
}

inline __attribute__((always_inline)) bool finite(float v) {
    return (as_type<uint>(v) & 2147483647u) <= 2139095039u;
}

inline __attribute__((always_inline)) bool finite3(float3 v) {
    return (finite(v.x) && finite(v.y)) && finite(v.z);
}

inline __attribute__((always_inline)) bool macro_look_finite3(float3 v) {
    return finite3(v);
}

inline __attribute__((always_inline)) bool macro_look_finite(float v) {
    return finite(v);
}

inline __attribute__((always_inline)) bool is_mixed(S4_Cell c) {
    return ((c.share > 0.0f) && (c.share < 1.0f)) && (c.base != c.top);
}

inline __attribute__((always_inline)) bool finite2(float2 v) {
    return finite(v.x) && finite(v.y);
}

inline __attribute__((always_inline)) float2 layer_uv(S6_Layer l, float2 p) {
    return l.phase + float2(dot(l.rows.xy, p), dot(l.rows.zw, p));
}

inline __attribute__((always_inline)) float largest(float2 v) {
    return max(abs(v.x), abs(v.y));
}

)"
R"(inline __attribute__((always_inline)) S6_Layer placed(texture2d<float> charts, uint number_var, S4_Cell c, float2 p, float2 dx, float2 dy, S6_Grain g) {
    S6_Layer l = no_layer();
    if ((((g.keys.w == 0u) || (g.keys.z < 2u)) || (!(g.grain.w > 0.0f))) || (!((g.grain.y > 0.0f) && (g.grain.z > 0.0f)))) {
        return l;
    }
    l.number = number_var;
    l.wide = int2(int2(g.shape.xy));
    l.layer = int(g.keys.w) - 1;
    l.raw_bound = g.grain.w;
    if ((min(l.wide.x, l.wide.y) < 2) || (max(l.wide.x, l.wide.y) >= 513)) {
        return l;
    }
    int x = int((c.turn * 8u) + c.scale) * 3;
    l.rows = charts.read(uint2(int2(x, int(number_var))));
    l.phase = charts.read(uint2(int2(x + 1, int(number_var)))).xy;
    float4 tiles_var = charts.read(uint2(int2(x + 2, int(number_var))));
    l.anchor = int2(int2(tiles_var.xy)) * 65536 + int2(int2(tiles_var.zw));
    if (((!finite2(l.rows.xy)) || (!finite2(l.rows.zw))) || (!finite2(l.phase))) {
        return l;
    }
    l.often = max(length(l.rows.xy), length(l.rows.zw));
    if ((!(l.often > 0.0f)) || (!macro_look_finite(l.often))) {
        return l;
    }
    l.gx = float2(dot(l.rows.xy, dx), dot(l.rows.zw, dx));
    l.gy = float2(dot(l.rows.xy, dy), dot(l.rows.zw, dy));
    float2 uv = layer_uv(l, p);
    if (((((!finite2(uv)) || (!finite2(l.gx))) || (!finite2(l.gy))) || (largest(uv) >= 1024.0f)) || (max(length(l.gx), length(l.gy)) > 1.0f)) {
        return l;
    }
    l.good = largest(uv) * 2.3841858e-7f * float(max(l.wide.x, l.wide.y)) < 0.125f;
    return l;
}

inline __attribute__((always_inline)) S6_Toward toward_eye(float3 place, float3 eye, float4 view) {
    if (view.w > 0.5f) {
        return S6_Toward{view.xyz, select(-1.0f, 1000000.0f, macro_look_finite3(view.xyz) && (abs(dot(view.xyz, view.xyz) - 1.0f) <= 0.001f))};
    }
    float3 to = eye - place;
    float far = length(to);
    if (!((far > 0.0f) && (far < 1e20f))) {
        return S6_Toward{float3(0.0f), -1.0f};
    }
    float3 way = to / far;
    return S6_Toward{way, select(-1.0f, far, macro_look_finite3(way) && (abs(dot(way, way) - 1.0f) <= 0.001f))};
}

inline __attribute__((always_inline)) float4 search_plan(float bound, float slope, float rise, float speed, float max_ray, float error) {
    float4 none = float4(-1.0f, 0.0f, 0.0f, 0.0f);
    if ((((((!macro_look_finite(bound)) || (!macro_look_finite(slope))) || (!macro_look_finite(rise))) || (!macro_look_finite(speed))) || (!macro_look_finite(max_ray))) || (!macro_look_finite(error))) {
        return none;
    }
    if ((((!(((bound > 0.0f) && (rise > 0.0f)) && (max_ray > 0.0f))) || (slope < 0.0f)) || (speed < 0.0f)) || (error < 0.0f)) {
        return none;
    }
    float limit = (bound + 4.0f * error) * 1.0001f / rise;
    float fast_ = (slope * speed + rise) * 1.0001f;
    float exact = max(limit * 0.0001f, 8.0f * error / rise);
    if ((((!(((((limit > 0.0f) && (limit < max_ray * 0.99999f)) && (fast_ > 0.0f)) && (exact > 0.0f)) && (exact <= limit * 0.01f))) || (!macro_look_finite(limit))) || (!macro_look_finite(fast_))) || (!macro_look_finite(exact))) {
        return none;
    }
    return float4(limit, fast_, error, exact);
}

inline __attribute__((always_inline)) S6_Ray prepared_rest(texture2d<float> charts, texture2d<float> near_map, uint outside, S4_Cell c, int2 at, int4 control, int4 origin, float strength, int4 level_, float4 atlas, int4 mask, float eye_height, float3 place, float3 n, float3 px, float3 py, float3 old, float old_x, float old_y, float3 eye, S6_Grain ga, S6_Grain gb) {
    S6_Ray r = no_ray();
    if (((((((((level_.w != 0) || (mask.w <= 0)) || (atlas.w != 0.0f)) || (mask.x <= 0)) || (level_.z <= 0)) || (ga.pigment.z != 2.0f)) || (!((ga.pigment.w > 0.0f) && (ga.pigment.w <= 1.0f)))) || (n.y <= 0.6f)) || (!on_near_map(control, at))) {
        return r;
    }
    if (((((((!macro_look_finite3(place)) || (!macro_look_finite3(old))) || (!macro_look_finite3(n))) || (!macro_look_finite3(px))) || (!macro_look_finite3(py))) || (!macro_look_finite(old_x))) || (!macro_look_finite(old_y))) {
        return r;
    }
    float2 p = place.xz;
    r.is_mixed = is_mixed(c);
    r.plain = c.plain;
    r.share = select(0.0f, c.share, r.is_mixed);
    r.strength = select(0.0f, strength, r.is_mixed);
    if (!((r.strength >= 0.0f) && (r.strength <= 8.0f))) {
        return r;
    }
    r.a = placed(charts, select(c.base, c.top, c.share >= 1.0f), c, p, px.xz, py.xz, ga);
    r.b = r.a;
    if (r.is_mixed) {
        if (((gb.pigment.z != 2.0f) || (gb.pigment.w != ga.pigment.w)) || (gb.shape.w != ga.shape.w)) {
            return r;
        }
        r.b = placed(charts, c.top, c, p, px.xz, py.xz, gb);
    }
    if ((!r.a.good) || (!r.b.good)) {
        return r;
    }
    r.a.slope = (ga.grain.y + ga.grain.z + select(1.5f * r.a.raw_bound, 0.0f, c.plain)) * r.a.often * 1.0001f;
    r.b.slope = r.a.slope;
    if (r.is_mixed) {
        r.b.slope = (gb.grain.y + gb.grain.z + select(1.5f * r.b.raw_bound, 0.0f, c.plain)) * r.b.often * 1.0001f;
    }
    if ((!macro_look_finite(r.a.slope)) || (!macro_look_finite(r.b.slope))) {
        return r;
    }
    int rim = int(ga.shape.w);
    int side = int(atlas.z);
    if (((rim < 1) || (rim > 8)) || (side < 17)) {
        return r;
    }
    int2 point = int2(int2(floor(old.xy)));
    if ((min(point.x, point.y) < rim) || (max(point.x, point.y) >= side - 1 - rim)) {
        return r;
    }
    int kept = rim * level_.z;
    int2 phase = (mask.yz + point * level_.z) % mask.x;
    if ((min(phase.x, phase.y) < kept) || (max(phase.x, phase.y) + level_.z >= mask.x - kept + 1)) {
        return r;
    }
    uint word = near_word(near_map, at, control.z);
    for (int k = 0, k_end1 = 4; k < k_end1; k++) {
        int2 cm = level_.xy + (point + int2(k & 1, k >> 1)) * level_.z + origin.zw;
        int2 there = origin.xy + part_of(cm, control.w);
        if (!is_near(there, control.xy, control.z)) {
            return r;
        }
        if (near_word(near_map, there, control.z) != word) {
            return r;
        }
        float2 from = float2(float2(there - control.xy)) * float(control.w) + float2(float2(rest_of(cm, control.w)));
        float2 rest = min(from, float2(float(control.z) * float(control.w)) - from);
        if (min(rest.x, rest.y) < float(kept)) {
            return r;
        }
    }
    float step_ = min(1.0f / (r.a.often * float(max(r.a.wide.x, r.a.wide.y))), 1.0f / (r.b.often * float(max(r.b.wide.x, r.b.wide.y))));
    float error = max(largest(p), max(max(abs(place.y), abs(old.z)), abs(eye_height))) * 2.3841858e-7f;
    float high = max(r.a.raw_bound, r.b.raw_bound) * ga.pigment.w;
    if ((!((step_ > 0.0f) && (high > 0.0f))) || (error >= min(step_, high) * 0.0625f)) {
        return r;
    }
    float pixel = max(length(px), length(py));
    float2 on_grid = fract(old.xy);
    float to_edge = min(min(min(on_grid.x, on_grid.y), min(1.0f - on_grid.x, 1.0f - on_grid.y)), abs(on_grid.x - on_grid.y) * 0.70710677f);
    float2 on_cell = fract((p * 100.0f + float2(float2(origin.zw))) / float(control.w));
    float to_other = min(min(on_cell.x, on_cell.y), min(1.0f - on_cell.x, 1.0f - on_cell.y)) * float(control.w) * 0.01f;
    float clear = min(to_edge * float(level_.z) * 0.01f, to_other) - pixel - error;
    if (!(clear > 0.0f)) {
        return r;
    }
    float seen = (1.0f - smoothstep(0.25f, 1.0f, max(pixel, error) / step_)) * smoothstep(0.0f, max(2.0f * step_, pixel + error), clear);
    if (!(seen > 0.0f)) {
        return r;
    }
    float area = px.x * py.z - px.z * py.x;
    if (abs(area) < max(length(px.xz) * length(py.xz), 1e-30f) * 0.0001f) {
        return r;
    }
    float more_x = px.y - old_x;
    float more_y = py.y - old_y;
    float2 flat_slope = float2(more_x * py.z - more_y * px.z, px.x * more_y - py.x * more_x) / area;
    if (!finite2(flat_slope)) {
        return r;
    }
    float has = place.y - old.z;
    if (abs(has) > high + 4.0f * error) {
        return r;
    }
    r.applied = seen * has;
    r.scale = seen * ga.pigment.w;
    S6_Toward toward = toward_eye(place, eye, ga.view);
    if (toward.far < 0.0f) {
        return r;
    }
    r.toward = toward.way;
    float front = dot(r.toward, n);
    if (front < 0.6f) {
        return r;
    }
    float speed = length(r.toward.xz);
    r.rise = front / n.y + seen * dot(flat_slope, r.toward.xz);
    float own_slope = max(r.a.slope, r.b.slope);
    if (r.strength > 0.0f) {
        own_slope += (r.a.raw_bound + r.b.raw_bound) * 0.174f * r.strength * (r.a.slope / (2.0f * r.a.raw_bound) + r.b.slope / (2.0f * r.b.raw_bound));
    }
    float slope = own_slope * r.scale * 1.0001f;
    if ((!(r.rise > 0.0f)) || (!macro_look_finite(slope))) {
        return r;
    }
    r.bound = (high + abs(has) + 4.0f * error) * seen;
    r.steady = r.rise > 1.1f * slope * speed;
    if (r.steady) {
        r.limit = min(r.bound * 1.0001f / r.rise, toward.far * 0.99999f);
        if (speed > 0.0f) {
            r.limit = min(r.limit, clear * 0.999f / speed);
        }
    } else {
        float far = toward.far;
        if (speed > 0.0f) {
            far = min(far, clear * 0.999f / speed);
        }
        float place_error = 4.0f * error + 2e-6f / min(r.a.often, r.b.often);
        r.search = search_plan(r.bound, slope, r.rise, speed, far, r.bound * 2e-6f + place_error * slope + 4.0f * error * (r.rise + seen));
        r.limit = r.search.x;
    }
    if ((!(r.limit > 0.0f)) || (!macro_look_finite(r.limit))) {
        return r;
    }
    if ((largest(layer_uv(r.a, p)) + r.a.often * speed * r.limit >= 1024.0f) || (largest(layer_uv(r.b, p)) + r.b.often * speed * r.limit >= 1024.0f)) {
        return r;
    }
    float3 old_n = normalize(cross(float3(px.x, old_x, px.z), float3(py.x, old_y, py.z)));
    if (old_n.y < 0.0f) {
        old_n = -old_n;
    }
    if ((!macro_look_finite3(old_n)) || (old_n.y <= 0.6f)) {
        return r;
    }
    r.normal = normalize(mix(n, old_n, seen));
    r.good = macro_look_finite3(r.normal);
    return r;
}

inline __attribute__((always_inline)) uint hash(int2 site, uint seed) {
    uint v = ((uint(site.x) * 2654435769u) ^ (uint(site.y) * 2246822507u)) ^ (seed * 3266489909u);
    v = v ^ (v >> 16);
    v = v * 2146121005u;
    v = v ^ (v >> 15);
    v = v * 2221713035u;
    return v ^ (v >> 16);
}

inline __attribute__((always_inline)) float2 turned(float2 p, int turn) {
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

inline __attribute__((always_inline)) S5_Tap tap(int2 anchor, float2 uv, float2 dx, float2 dy, uint slot, bool plain, int i) {
    int2 ahead = int2(int2(floor(uv / 4.0f)));
    float2 at = uv - float2(float2(ahead)) * 4.0f;
    if (plain) {
        return S5_Tap{at, dx, dy, select(0.0f, 1.0f, i == 0), 0};
    }
    int2 corner = int2(i & 1, i >> 1);
    float2 f = smoothstep(float2(0.0f), float2(4.0f), at);
    uint h = hash(anchor + ahead + corner, slot);
    int turn = int(h & 3u);
    float2 off = float2(float((h >> 8) & 255u), float((h >> 16) & 255u)) / 256.0f;
    return S5_Tap{turned(at - float2(float2(corner)) * 4.0f, turn) + off, turned(dx, turn), turned(dy, turn), select(f.x, 1.0f - f.x, corner.x == 0) * select(f.y, 1.0f - f.y, corner.y == 0), turn};
}

inline __attribute__((always_inline)) float texel(texture2d_array<float> atlas, int layer, int2 cell, int2 wide, float bound) {
    float2 bytes = floor(atlas.read(uint2((cell + wide * 64) % wide), uint(layer)).xy * 255.0f + 0.5f);
    return clamp(bytes.x * 256.0f + bytes.y - 32768.0f, -32767.0f, 32767.0f) * (bound / 32767.0f);
}

inline __attribute__((always_inline)) float old_byte(texture2d_array<float> atlas, int layer, int2 cell, int2 wide) {
    return floor(clamp(texel(atlas, layer, cell, wide, 1.0f) * 0.5f + 0.5f, 0.0f, 1.0f) * 255.0f + 0.5f) / 255.0f;
}

)"
R"(inline __attribute__((always_inline)) float layer_bytes(texture2d_array<float> atlas, S6_Layer l, bool plain, float2 p) {
    float2 uv = layer_uv(l, p);
    float h = float(0.0f);
    for (int i = 0, i_end2 = 4; i < i_end2; i++) {
        S5_Tap t = tap(l.anchor, uv, float2(0.0f), float2(0.0f), l.number, plain, i);
        if (t.weight <= 0.0f) {
            continue;
        }
        float2 at = fract(t.uv) * float2(float2(l.wide)) - 0.5f;
        int2 cell = int2(int2(floor(at)));
        float2 f = fract(at);
        h += t.weight * mix(mix(old_byte(atlas, l.layer, cell, l.wide), old_byte(atlas, l.layer, cell + int2(1, 0), l.wide), f.x), mix(old_byte(atlas, l.layer, cell + int2(0, 1), l.wide), old_byte(atlas, l.layer, cell + int2(1, 1), l.wide), f.x), f.y);
    }
    return clamp(h, 0.0f, 1.0f);
}

inline __attribute__((always_inline)) float share_by_height(float share_in, float a, float b, float strength) {
    float share = clamp(share_in, 0.0f, 1.0f);
    if (((share == 0.0f) || (share == 1.0f)) || (strength == 0.0f)) {
        return share;
    }
    float one = (1.0f - share) * exp2(strength * clamp(a, 0.0f, 1.0f));
    float two = share * exp2(strength * clamp(b, 0.0f, 1.0f));
    return two / (one + two);
}

inline __attribute__((always_inline)) float between(texture2d_array<float> atlas, int layer, float2 uv, int2 wide, float bound) {
    float2 at = fract(uv) * float2(float2(wide)) - 0.5f;
    int2 cell = int2(int2(floor(at)));
    float2 f = fract(at);
    return mix(mix(texel(atlas, layer, cell, wide, bound), texel(atlas, layer, cell + int2(1, 0), wide, bound), f.x), mix(texel(atlas, layer, cell + int2(0, 1), wide, bound), texel(atlas, layer, cell + int2(1, 1), wide, bound), f.x), f.y);
}

inline __attribute__((always_inline)) float2 layer_height(texture2d_array<float> atlas, texture2d_array<float> heights, sampler linear_repeat, S6_Layer l, bool plain, bool mixes, float2 p) {
    float2 uv = layer_uv(l, p);
    float h = float(0.0f);
    float other = float(0.0f);
    for (int i = 0, i_end3 = 4; i < i_end3; i++) {
        S5_Tap t = tap(l.anchor, uv, l.gx, l.gy, l.number, plain, i);
        if (t.weight <= 0.0f) {
            continue;
        }
        h += t.weight * clamp(between(atlas, l.layer, t.uv, l.wide, l.raw_bound) * l.amplitude, -l.bound, l.bound);
        if (mixes) {
            other += t.weight * heights.sample(linear_repeat, t.uv, uint(l.picture), gradient2d(t.dx, t.dy)).x;
        }
    }
    return float2(clamp(h, -l.bound, l.bound), clamp(other, 0.0f, 1.0f));
}

inline __attribute__((always_inline)) float above(texture2d_array<float> atlas, texture2d_array<float> heights, sampler linear_repeat, S6_Ray r, float3 place, float t, bool rest) {
    float2 p = (place + r.toward * t).xz;
    if (rest) {
        float a = layer_bytes(atlas, r.a, r.plain, p);
        float h = (2.0f * a - 1.0f) * r.a.raw_bound;
        if (r.is_mixed) {
            float b = layer_bytes(atlas, r.b, r.plain, p);
            h = mix(h, (2.0f * b - 1.0f) * r.b.raw_bound, share_by_height(r.share, a, b, r.strength));
        }
        return r.scale * h - r.applied - r.rise * t;
    }
    float2 a = layer_height(atlas, heights, linear_repeat, r.a, r.plain, r.strength > 0.0f, p);
    float h = a.x;
    if (r.is_mixed) {
        float2 b = layer_height(atlas, heights, linear_repeat, r.b, r.plain, r.strength > 0.0f, p);
        h = clamp(mix(a.x, b.x, share_by_height(r.share, a.y, b.y, r.strength)), -r.bound, r.bound);
    }
    return h - r.rise * t;
}

inline __attribute__((always_inline)) float depth_at(float4x4 view_projection, float3 place, float3 from, float mesh_depth, float from_zero) {
    if ((!macro_look_finite3(place)) || (dot(place - from, place - from) <= 0.0f)) {
        return -1000000.0f;
    }
    float4 clip = view_projection * float4(place, 1.0f);
    if (((!macro_look_finite3(clip.xyz)) || (!macro_look_finite(clip.w))) || (!(clip.w > 0.0f))) {
        return -1000000.0f;
    }
    float depth = clip.z / clip.w;
    if (from_zero < 0.5f) {
        depth = depth * 0.5f + 0.5f;
    }
    if (!((depth >= 0.0f) && (depth <= mesh_depth))) {
        return -1000000.0f;
    }
    return depth;
}

inline __attribute__((always_inline)) S9_Hit trace_layers(texture2d_array<float> atlas, texture2d_array<float> heights, sampler linear_repeat, S6_Ray r, float3 place, float3 n, float mesh_depth, float4x4 view_projection, float from_zero, bool rest) {
    S9_Hit hit = missed(place, n, place.xz, mesh_depth);
    hit.trace_complete = false;
    float first = above(atlas, heights, linear_repeat, r, place, 0.0f, rest);
    if (!macro_look_finite(first)) {
        return hit;
    }
    if (r.steady && (first <= 0.0f)) {
        hit.trace_complete = true;
        return hit;
    }
    float last = above(atlas, heights, linear_repeat, r, place, r.limit, rest);
    if ((!macro_look_finite(last)) || (last > 0.0f)) {
        return hit;
    }
    float lo = float(0.0f);
    if (r.steady) {
        float hi = r.limit;
        for (int i = 0, i_end4 = 18; i < i_end4; i++) {
            float mid = (lo + hi) * 0.5f;
            if ((mid <= lo) || (mid >= hi)) {
                break;
            }
            float v = above(atlas, heights, linear_repeat, r, place, mid, rest);
            if (!macro_look_finite(v)) {
                return hit;
            }
            if (v > 0.0f) {
                lo = mid;
            } else {
                hi = mid;
            }
        }
        if (hi - lo > r.limit * 1e-5f) {
            return hit;
        }
    } else {
        float fast_ = r.search.y;
        float error = r.search.z;
        float exact = r.search.w;
        if (last >= (-error)) {
            return hit;
        }
        float4 waiting[24];
        for (int i_5 = 0; i_5 < 24; i_5++) { waiting[i_5] = float4(0.0f); }
        int count = 0;
        float4 span = float4(0.0f, r.search.x, first, last);
        float farthest = float(-1.0f);
        bool complete = false;
        for (int i = 0, i_end6 = 128; i < i_end6; i++) {
            if ((farthest >= 0.0f) && (farthest - span.y > exact)) {
                break;
            }
            float most = max(max(span.z, span.w), 0.5f * (span.z + span.w + fast_ * (span.y - span.x))) + error;
            if (!macro_look_finite(most)) {
                break;
            }
            if (most >= 0.0f) {
                float mid = span.x + (span.y - span.x) * 0.5f;
                if (((span.y - span.x <= exact * 0.25f) || (mid <= span.x)) || (mid >= span.y)) {
                    if (farthest < 0.0f) {
                        farthest = span.y;
                    }
                    float sure = select(select(-1.0f, span.x, span.z > error), span.y, span.w > error);
                    if (((sure > 0.0f) && (farthest > sure)) && (farthest - sure <= exact)) {
                        lo = sure;
                        complete = true;
                        break;
                    }
                } else {
                    if (count >= 24) {
                        break;
                    }
                    float v = above(atlas, heights, linear_repeat, r, place, mid, rest);
                    if (!macro_look_finite(v)) {
                        break;
                    }
                    waiting[count] = float4(span.x, mid, span.z, v);
                    count += 1;
                    span = float4(mid, span.y, v, span.w);
                    continue;
                }
            }
            if (count == 0) {
                hit.trace_complete = farthest < 0.0f;
                return hit;
            }
            count -= 1;
            span = waiting[count];
        }
        if (!complete) {
            return hit;
        }
    }
    hit.trace_complete = true;
    if (!(lo > 0.0f)) {
        return hit;
    }
    float3 there = place + r.toward * lo;
    float depth = depth_at(view_projection, there, place, mesh_depth, from_zero);
    if (depth == (-1000000.0f)) {
        return hit;
    }
    hit.position = there;
    hit.normal = r.normal;
    hit.uv = there.xz;
    hit.depth = depth;
    hit.hit = true;
    hit.ray_metres = lo;
    hit.visibility = 1.0f;
    return hit;
}

inline __attribute__((always_inline)) bool is_simple(S4_Cell c) {
    return (c.plain && (c.scale == 3u)) && (!is_mixed(c));
}

inline __attribute__((always_inline)) S6_Layer mixed_layer(texture2d<float> charts, int picture, uint number_var, S4_Cell c, float2 p, float2 dx, float2 dy, float pixel, float error, S6_Grain g) {
    S6_Layer l = placed(charts, number_var, c, p, dx, dy, g);
    if (!l.good) {
        return l;
    }
    l.good = false;
    l.picture = picture;
    float scale = exp2((3.0f - float(c.scale)) * 0.5f);
    float step_ = min(g.metric.x / float(l.wide.x), g.metric.y / float(l.wide.y)) * scale;
    if ((!(step_ > 0.0f)) || (error >= step_ * 0.125f)) {
        return l;
    }
    l.amplitude = scale * (1.0f - smoothstep(0.25f, 1.0f, max(pixel, error) / step_));
    l.bound = l.raw_bound * min(1.0f, l.amplitude);
    l.slope = ((g.grain.y + g.grain.z) * l.amplitude + select(1.5f * l.bound, 0.0f, c.plain)) * l.often * 1.0001f;
    l.mix_slope = select(-1.0f, (2.0f * g.shape.w + select(0.75f, 0.0f, c.plain)) * l.often * 1.0001f, g.shape.w > 0.0f);
    l.good = (macro_look_finite(l.bound) && macro_look_finite(l.slope)) && macro_look_finite(l.mix_slope);
    return l;
}

inline __attribute__((always_inline)) bool inside_cell(int4 control, int4 origin, float2 p, float metres) {
    float2 at = (p * 100.0f + float2(float2(origin.zw))) / float(control.w);
    float rim = metres / (float(control.w) * 0.01f);
    if ((!finite2(at)) || (!(rim < 0.5f))) {
        return false;
    }
    float2 f = fract(at);
    return (((f.x > rim) && (f.y > rim)) && (f.x < 1.0f - rim)) && (f.y < 1.0f - rim);
}

inline __attribute__((always_inline)) S6_Ray prepared(texture2d<float> charts, int2 pictures, S4_Cell c, int2 at, int4 control, int4 origin, float strength, float3 place, float3 n, float3 px, float3 py, float3 eye, bool sure, S6_Grain ga, S6_Grain gb) {
    S6_Ray r = no_ray();
    if ((((((n.y <= 0.99f) || (!on_near_map(control, at))) || (!macro_look_finite3(place))) || (!macro_look_finite3(n))) || (!macro_look_finite3(px))) || (!macro_look_finite3(py))) {
        return r;
    }
    float2 p = place.xz;
    float pixel = max(length(px), length(py));
    float error = largest(p) * 2.3841858e-7f;
    r.is_mixed = is_mixed(c);
    r.plain = c.plain;
    r.share = select(0.0f, c.share, r.is_mixed);
    r.strength = select(0.0f, strength, r.is_mixed);
    r.scale = 1.0f;
    if (!((r.strength >= 0.0f) && (r.strength <= 8.0f))) {
        return r;
    }
    r.a = mixed_layer(charts, pictures.x, select(c.base, c.top, c.share >= 1.0f), c, p, px.xz, py.xz, pixel, error, ga);
    r.b = r.a;
    if (r.is_mixed) {
        r.b = mixed_layer(charts, pictures.y, c.top, c, p, px.xz, py.xz, pixel, error, gb);
    }
    if ((!r.a.good) || (!r.b.good)) {
        return r;
    }
    if ((r.strength > 0.0f) && (((!sure) || (r.a.mix_slope < 0.0f)) || (r.b.mix_slope < 0.0f))) {
        return r;
    }
    float slope = max(r.a.slope, r.b.slope);
    if (r.strength > 0.0f) {
        slope += (r.a.bound + r.b.bound) * 0.174f * r.strength * (r.a.mix_slope + r.b.mix_slope);
    }
    r.bound = max(r.a.bound, r.b.bound);
    if ((!(r.bound > 0.0f)) || (!macro_look_finite(slope))) {
        return r;
    }
    S6_Toward toward = toward_eye(place, eye, ga.view);
    if (toward.far < 0.0f) {
        return r;
    }
    r.toward = toward.way;
    float front = dot(r.toward, n);
    if (!(front >= 0.6f)) {
        return r;
    }
    r.normal = n;
    r.rise = front / n.y;
    float speed = length(r.toward.xz);
    r.steady = r.rise > 1.1f * slope * speed;
    if (r.steady) {
        r.limit = min(r.bound * 1.0001f / r.rise, toward.far * 0.99999f);
    } else {
        float place_error = 4.0f * error + 2e-6f / min(r.a.often, r.b.often);
)"
R"(        r.search = search_plan(r.bound, slope, r.rise, speed, toward.far, r.bound * 2e-6f + place_error * slope + 4.0f * error * r.rise);
        r.limit = r.search.x;
    }
    if ((!(r.limit > 0.0f)) || (!macro_look_finite(r.limit))) {
        return r;
    }
    float way = speed * r.limit;
    r.good = (inside_cell(control, origin, p, way + pixel + error) && (largest(layer_uv(r.a, p)) + way * r.a.often < 1024.0f)) && (largest(layer_uv(r.b, p)) + way * r.b.often < 1024.0f);
    return r;
}

inline __attribute__((always_inline)) bool has_both(S6_Grain g) {
    return (g.keys.w != 0u) && (g.pigment.z == 1.0f);
}

inline __attribute__((always_inline)) S6_Grain below_grains(S6_Grain g) {
    if (!has_both(g)) {
        return g;
    }
    S6_Grain h = g;
    h.grain = float4(1.0f, g.detail.zw, g.shape.w);
    h.shape = float4(g.detail.xy, g.shape.z, g.pigment.w);
    h.pigment.z = 0.0f;
    return h;
}

inline __attribute__((always_inline)) Chart chart_of(texture2d<float> charts, int slot, S4_Cell cell, float2 p, float2 dx, float2 dy) {
    int x = int((cell.turn * 8u) + cell.scale) * 3;
    float4 rows = charts.read(uint2(int2(x, slot)));
    float2 phase = charts.read(uint2(int2(x + 1, slot))).xy;
    float4 tiles_var = charts.read(uint2(int2(x + 2, slot)));
    return Chart{phase + float2(dot(rows.xy, p), dot(rows.zw, p)), float2(dot(rows.xy, dx), dot(rows.zw, dx)), float2(dot(rows.xy, dy), dot(rows.zw, dy)), int2(int2(tiles_var.xy)) * 65536 + int2(int2(tiles_var.zw)), normalize(rows.xy)};
}

inline __attribute__((always_inline)) bool heights_fit(S4_Cell c, int2 at, int4 control, int4 origin, float2 p, float2 dx, float2 dy, float3 n, S6_Grain h, float2 uv, float2 ux, float2 uy) {
    if ((((((!is_simple(c)) || (n.y <= 0.99f)) || (h.keys.w == 0u)) || (h.keys.z < 2u)) || (h.grain.w <= 0.0f)) || (!on_near_map(control, at))) {
        return false;
    }
    if (((((!finite2(uv)) || (!finite2(ux))) || (!finite2(uy))) || (!finite2(dx))) || (!finite2(dy))) {
        return false;
    }
    float error = largest(p) * 2.3841858e-7f;
    float texel_var = min(h.metric.x / h.shape.x, h.metric.y / h.shape.y);
    float way = h.grain.w / (0.6f * min(h.metric.x, h.metric.y));
    return ((((texel_var > 0.0f) && (error < texel_var * 0.125f)) && (largest(uv) + way < 1024.0f)) && (max(length(ux), length(uy)) <= 1.0f)) && inside_cell(control, origin, p, h.grain.w / 0.6f + max(length(dx), length(dy)) + error);
}

inline __attribute__((always_inline)) float chart_tolerance(float3 position, float2 chart_var, float2 mx, float2 my, float jac) {
    float magnitude = max(max(abs(chart_var.x), abs(chart_var.y)), max(max(abs(position.x), abs(position.y)), abs(position.z)));
    float uncertainty = 4.0f * 1.1920929e-7f * magnitude * (length(mx) + length(my)) / max(abs(jac), 1e-30f);
    return clamp(0.02f + uncertainty, 0.02f, 0.25f);
}

inline __attribute__((always_inline)) S15_Chart chart(float3 position, float3 normal_in, float2 uv, float3 dx, float3 dy, float2 ux, float2 uy, float3 eye, bool front, float4 metric, float4 relief, float4 shape, float4 view, bool dense_authored) {
    float3 normal = normal_in;
    S15_Chart on = S15_Chart{false, float3(0.0f), float3(0.0f), float3(0.0f), float3(0.0f), float3(0.0f), float3(0.0f), float3(0.0f), 0.0f, ux * metric.xy, uy * metric.xy, (relief.x < 0.5f) && (relief.y >= 1.0f)};
    bool fine_chart = on.fine;
    bool two_sided = fine_chart && (shape.y > 0.5f);
    if (((((((((!front) && (!two_sided)) || (!macro_look_finite3(position))) || (!macro_look_finite3(normal))) || (!macro_look_finite3(dx))) || (!macro_look_finite3(dy))) || (!finite2(uv))) || (!finite2(ux))) || (!finite2(uy))) {
        return on;
    }
    float2 mx = on.mx;
    float2 my = on.my;
    float jac = mx.x * my.y - mx.y * my.x;
    float denom = max(length(mx) * length(my), 1e-30f);
    if (abs(jac) < denom * 0.0001f) {
        return on;
    }
    float3 U = (dx * my.y - dy * mx.y) / jac;
    float3 V = (dy * mx.x - dx * my.x) / jac;
    if ((!macro_look_finite3(U)) || (!macro_look_finite3(V))) {
        return on;
    }
    float tolerance = select(chart_tolerance(position, uv * metric.xy, mx, my, jac), 0.25f, fine_chart);
    if (((abs(dot(U, U) - 1.0f) > tolerance) || (abs(dot(V, V) - 1.0f) > tolerance)) || (abs(dot(U, V)) > tolerance)) {
        return on;
    }
    if (!fine_chart) {
        U = normalize(U);
        V = normalize(V - U * dot(U, V));
    }
    float uu = dot(U, U);
    float vv = dot(V, V);
    float uv_dot = dot(U, V);
    float gram = uu * vv - uv_dot * uv_dot;
    if (!(gram > 0.4f)) {
        return on;
    }
    float3 dual_u = select(U, (vv * U - uv_dot * V) / gram, fine_chart);
    float3 dual_v = select(V, (uu * V - uv_dot * U) / gram, fine_chart);
    float3 N = normalize(cross(U, V));
    if (!front) {
        normal = -normal;
    }
    if (dot(N, normal) < 0.0f) {
        N = -N;
    }
    if (dot(N, normal) < select(0.995f, 0.8f, fine_chart)) {
        return on;
    }
    float3 toward = eye - position;
    float max_ray = float(1000000.0f);
    if (view.w > 0.5f) {
        toward = view.xyz;
    } else {
        float distance_ = length(toward);
        if ((distance_ <= 0.0f) || (distance_ > 1e20f)) {
            return on;
        }
        toward = toward / distance_;
        max_ray = distance_;
    }
    float3 dir = float3(dot(toward, dual_u), dot(toward, dual_v), dot(toward, N));
    if ((!macro_look_finite3(dir)) || (dir.z <= select(0.2f, 0.015f, dense_authored))) {
        return on;
    }
    on.good = true;
    on.u = U;
    on.v = V;
    on.up = N;
    on.dual_u = dual_u;
    on.dual_v = dual_v;
    on.toward = toward;
    on.dir = dir;
    on.max_ray = max_ray;
    return on;
}

inline __attribute__((always_inline)) bool has_layer(texture2d_array<float> atlas, int layer, int2 wide) {
    int2 all_ = int2(int(atlas.get_width()), int(atlas.get_height()));
    return (((((layer >= 0) && (layer < int(atlas.get_array_size()))) && (wide.x <= all_.x)) && (wide.y <= all_.y)) && (min(wide.x, wide.y) >= 2)) && (max(wide.x, wide.y) <= 512);
}

inline __attribute__((always_inline)) float view_angle_fade(float cosine) {
    return smoothstep(0.2f, 0.6f, cosine);
}

inline __attribute__((always_inline)) float bounded_height_fade(float footprint_fade, float3 dir, float bound, float2 pitch_inv, float grain_cell, bool dense_authored) {
    if (!(dir.z > select(0.2f, 0.015f, dense_authored))) {
        return 0.0f;
    }
    float fade = footprint_fade * select(view_angle_fade(dir.z), smoothstep(0.015f, 0.12f, dir.z), dense_authored);
    if (!(fade > 0.0f)) {
        return 0.0f;
    }
    float2 travel = abs(dir.xy) * (bound * fade / dir.z);
    float scale = 60.0f / max(60.0f, dot(travel, pitch_inv));
    if (grain_cell > 0.0f) {
        float limit = 8.0f * grain_cell;
        scale = min(scale, limit / max(limit, travel.x + travel.y));
    }
    return fade * scale;
}

inline __attribute__((always_inline)) bool height_accept_root(float r, float start, float dt, float max_ray) {
    if (!((r >= (-1e-5f)) && (r <= 1.00001f))) {
        return false;
    }
    float t = start + clamp(r, 0.0f, 1.0f) * dt;
    return (t > 0.0f) && (t < max_ray);
}

inline __attribute__((always_inline)) float height_last_root(float a_in, float b_in, float c_in, float start, float dt, float max_ray) {
    float a = a_in;
    float b = b_in;
    float c = c_in;
    float scale = max(abs(a), max(abs(b), abs(c)));
    if (!(scale > 0.0f)) {
        return -1.0f;
    }
    a /= scale;
    b /= scale;
    c /= scale;
    if (abs(a) <= 1e-7f) {
        if (abs(b) <= 1e-7f) {
            return -1.0f;
        }
        float r = (-c) / b;
        return select(-1.0f, clamp(r, 0.0f, 1.0f), height_accept_root(r, start, dt, max_ray));
    }
    float disc = b * b - 4.0f * a * c;
    if (disc < 0.0f) {
        return -1.0f;
    }
    float s = sqrt(disc);
    float q = (-0.5f) * (b + select(s, -s, b < 0.0f));
    float r0 = select(q / a, (-b) / (2.0f * a), q == 0.0f);
    float r1 = select(c / q, r0, q == 0.0f);
    float best = float(-1.0f);
    if (height_accept_root(r0, start, dt, max_ray)) {
        best = clamp(r0, 0.0f, 1.0f);
    }
    if (height_accept_root(r1, start, dt, max_ray)) {
        best = max(best, clamp(r1, 0.0f, 1.0f));
    }
    return best;
}

inline __attribute__((always_inline)) S9_Hit trace_heights(float3 place, float3 n, float3 px, float3 py, float2 uv, float2 ux, float2 uy, float3 eye, float mesh_depth, float4x4 view_projection, S6_Grain h, texture2d_array<float> atlas) {
    S9_Hit hit = missed(place, n, uv, mesh_depth);
    S15_Chart chart_var = chart(place, n, uv, px, py, ux, uy, eye, true, h.metric, float4(1.0f), h.shape, h.view, false);
    int layer = int(h.keys.w) - 1;
    int2 wide = int2(int2(h.shape.xy));
    float2 texels = float2(float2(wide));
    if ((((!chart_var.good) || (!has_layer(atlas, layer, wide))) || (!finite2(uv * texels))) || (largest(uv * texels) >= 1048576.0f)) {
        return hit;
    }
    float3 dir = chart_var.dir;
    float bound = h.grain.w;
    float2 per_metre = texels / h.metric.xy;
    float pixel = max(max(length(chart_var.mx), length(chart_var.my)), largest(uv * h.metric.xy) * 2.3841858e-7f);
    float seen = bounded_height_fade(1.0f - smoothstep(0.25f, 1.0f, pixel * max(per_metre.x, per_metre.y)), dir, bound, per_metre, 0.0f, false);
    if (!((seen > 0.0f) && (bound > 0.0f))) {
        return hit;
    }
    float2 from = fract(uv) * texels - 0.5f;
    float2 step_ = per_metre * dir.xy;
    float limit = min(bound * seen / dir.z, chart_var.max_ray);
    if (!(limit > 0.0f)) {
        return hit;
    }
    int2 cell = int2(int2(floor(from)));
    if ((step_.x < 0.0f) && (from.x == float(cell.x))) {
        cell.x -= 1;
    }
    if ((step_.y < 0.0f) && (from.y == float(cell.y))) {
        cell.y -= 1;
    }
    float start = float(0.0f);
    float best = float(0.0f);
    float3 best_n = float3(0.0f, 0.0f, 1.0f);
    bool complete = false;
    for (int i = 0, i_end7 = 64; i < i_end7; i++) {
        float tx = select((float(cell.x + select(0, 1, step_.x > 0.0f)) - from.x) / step_.x, limit, step_.x == 0.0f);
        float ty = select((float(cell.y + select(0, 1, step_.y > 0.0f)) - from.y) / step_.y, limit, step_.y == 0.0f);
        float end = min(limit, min(tx, ty));
        if (end < start) {
            break;
        }
        float corner = texel(atlas, layer, cell, wide, bound);
        float right = texel(atlas, layer, cell + int2(1, 0), wide, bound);
        float down = texel(atlas, layer, cell + int2(0, 1), wide, bound);
        float a = right - corner;
        float b = down - corner;
        float c = texel(atlas, layer, cell + int2(1, 1), wide, bound) - right - down + corner;
        float dt = end - start;
        float2 f = from + step_ * start - float2(float2(cell));
        float2 e = step_ * dt;
        if (dt > 0.0f) {
            float r = height_last_root(seen * c * e.x * e.y, seen * (a * e.x + b * e.y + c * (f.x * e.y + f.y * e.x)) - dir.z * dt, seen * (corner + a * f.x + b * f.y + c * f.x * f.y) - dir.z * start, start, dt, chart_var.max_ray);
            float t = start + r * dt;
            if (((r >= 0.0f) && (t > best)) && (t < chart_var.max_ray)) {
                float2 at = clamp(f + e * r, float2(0.0f), float2(1.0f));
                best = t;
                best_n = normalize(float3((-seen) * (a + c * at.y) * per_metre.x, (-seen) * (b + c * at.x) * per_metre.y, 1.0f));
            }
        }
        if (end >= limit) {
            complete = true;
            break;
        }
        if (tx <= end) {
            cell.x += select(-1, 1, step_.x > 0.0f);
        }
        if (ty <= end) {
            cell.y += select(-1, 1, step_.y > 0.0f);
        }
        start = end;
    }
    if (!complete) {
        hit.trace_complete = false;
        return hit;
    }
    if ((!(best > 0.0f)) || (!macro_look_finite3(best_n))) {
        return hit;
    }
)"
R"(    float3 there = place + chart_var.toward * best;
    float depth = depth_at(view_projection, there, place, mesh_depth, h.shape.z);
    if (depth == (-1000000.0f)) {
        return hit;
    }
    hit.position = there;
    hit.normal = normalize(chart_var.u * best_n.x + chart_var.v * best_n.y + chart_var.up * best_n.z);
    hit.depth = depth;
    hit.hit = true;
    hit.ray_metres = best;
    hit.local_footprint = pixel / max(0.05f, dot(best_n, dir));
    hit.visibility = seen;
    return hit;
}

inline __attribute__((always_inline)) bool grains_fit(S4_Cell c, int2 at, int4 control, int4 origin, float2 p, float2 dx, float2 dy, float3 n, S6_Grain g) {
    if ((((((!is_simple(c)) || (c.turn != 0u)) || (n.y <= 0.99999f)) || (g.grain.x <= 0.0f)) || (g.keys.z != 3u)) || (!on_near_map(control, at))) {
        return false;
    }
    if (((!finite2(p)) || (!finite2(dx))) || (!finite2(dy))) {
        return false;
    }
    float error = largest(p) * 2.3841858e-7f;
    return (error < g.grain.x * 0.125f) && inside_cell(control, origin, p, 2.0f * g.grain.x + max(length(dx), length(dy)) + error);
}

inline __attribute__((always_inline)) bool both_fit(S4_Cell c, int2 at, int4 control, int4 origin, float2 p, float2 dx, float2 dy, float3 n, S6_Grain g) {
    return (has_both(g) && grains_fit(c, at, control, origin, p, dx, dy, n, g)) && inside_cell(control, origin, p, g.shape.w / 0.6f + 2.0f * g.grain.x + max(length(dx), length(dy)) + largest(p) * 2.3841858e-7f);
}

inline __attribute__((always_inline)) float grain_visibility(float minor_radius, float footprint, float view_cosine, uint grain_layout, bool authored_substrate) {
    float pixels = 2.0f * minor_radius / max(footprint, 1e-8f);
    if (grain_layout == 10u) {
        return smoothstep(0.45f, 3.0f, pixels) * smoothstep(0.015f, 0.12f, view_cosine);
    }
    if (authored_substrate && (grain_layout == 2u)) {
        return smoothstep(0.45f, 3.0f, pixels) * smoothstep(0.2f, 0.28f, view_cosine);
    }
    return smoothstep(2.0f, 8.0f, pixels) * view_angle_fade(view_cosine);
}

inline __attribute__((always_inline)) int2 shifted(uint4 origin, int2 cell) {
    return int2(int(origin.x + uint(cell.x)), int(origin.y + uint(cell.y)));
}

inline __attribute__((always_inline)) uint mix32(uint x_in) {
    uint x = x_in;
    x = x ^ (x >> 16);
    x = x * 2146121005u;
    x = x ^ (x >> 15);
    x = x * 2221713035u;
    x = x ^ (x >> 16);
    return x;
}

inline __attribute__((always_inline)) float random(uint seed, int2 cell, uint channel) {
    uint h = mix32(((seed ^ mix32(uint(cell.x))) ^ mix32(uint(cell.y) ^ 2839729435u)) ^ mix32(channel));
    return float(h >> 8) * (1.0f / 16777215.0f);
}

inline __attribute__((always_inline)) float2 grain_radii(uint seed, int2 cell, uint grain_layout, float4 grain, float4 shape) {
    float t = random(seed, cell, 3u);
    if (grain_layout >= 4u) {
        t = t * (2.0f - t);
    }
    float ru = 0.5f * mix(grain.y, grain.z, t) / grain.x;
    float aspect_upper = select(1.0f, min(0.25f, 2.0f * shape.x), (grain_layout == 5u) || (grain_layout == 6u));
    return float2(ru, ru * mix(shape.x, aspect_upper, random(seed, cell, 4u)));
}

inline __attribute__((always_inline)) float grain_edge_weight(float chord, float minor_radius, float footprint) {
    float width = sqrt(min(1.0f, 2.0f * max(footprint, 1e-8f) / max(minor_radius, 1e-8f)));
    return smoothstep(0.0f, width, chord);
}

inline __attribute__((always_inline)) S9_Hit trace_grains(S9_Hit met, float3 place, float3 n, float3 px, float3 py, float2 uv, float2 ux, float2 uy, float3 eye, float mesh_depth, float4x4 view_projection, float2 metric, S6_Grain g, S6_Lattice lattice, texture2d_array<float> atlas, S6_Below below, bool on_heights) {
    if (!met.trace_complete) {
        return met;
    }
    float4 grain = g.grain;
    S15_Chart chart_var = chart(place, n, uv, px, py, ux, uy, eye, true, float4(metric, 0.0f, 0.0f), float4(1.0f), g.shape, g.view, false);
    if (!chart_var.good) {
        return met;
    }
    float3 dir = chart_var.dir;
    float max_ray = chart_var.max_ray / grain.x;
    float2 at = uv * metric / grain.x + lattice.phase;
    if ((!finite2(at)) || (largest(at) >= 1048576.0f)) {
        return met;
    }
    float pixel = max(max(max(length(chart_var.mx), length(chart_var.my)) / grain.x, largest(at) * 2.3841858e-7f), 1e-8f);
    float high = grain.w / grain.x * grain_visibility(0.5f * grain.z / grain.x, pixel, dir.z, 0u, false);
    if (high <= 1e-6f) {
        return met;
    }
    int2 first = int2(int2(floor(at)));
    float2 f = fract(at);
    float top = high;
    float highest = float(0.0f);
    float seen = float(0.0f);
    if (on_heights) {
        highest = abs(g.shape.w) / grain.x;
        if (!has_layer(atlas, below.layer, below.wide)) {
            return met;
        }
        if ((!finite2(below.uv)) || (largest(below.uv * float2(float2(below.wide))) >= 1048576.0f)) {
            return met;
        }
        float2 texels = float2(float2(below.wide)) / below.metric;
        float wide_pixel = max(max(length(below.ux * below.metric), length(below.uy * below.metric)), largest(below.uv * below.metric) * 2.3841858e-7f);
        seen = bounded_height_fade(1.0f - smoothstep(0.25f, 1.0f, wide_pixel * max(texels.x, texels.y)), dir, abs(g.shape.w), texels, grain.x, false);
        top = min(highest, highest * seen + high);
    }
    float2 way = dir.xy * min(max_ray, top / dir.z);
    int2 lo = int2(-1);
    int2 hi = int2(1);
    if (on_heights || (dir.z < 0.6f)) {
        if ((!finite2(way)) || (largest(way) > 64.0f)) {
            return met;
        }
        lo = int2(int2(floor(min(f, f + way) - 0.5f)));
        hi = int2(int2(floor(max(f, f + way) + 0.5f)));
        int2 span = hi - lo + int2(1);
        if (span.x * span.y > 64) {
            return met;
        }
    }
    float per_way = 1.0f / max(dot(way, way), 1e-20f);
    float best = met.ray_metres / grain.x;
    bool found = false;
    float3 best_n = float3(0.0f, 0.0f, 1.0f);
    S9_Hit hit = met;
    for (int y = lo.y, y_end8 = (hi.y + 1); y < y_end8; y++) {
        for (int x = lo.x, x_end9 = (hi.x + 1); x < x_end9; x++) {
            int2 c = shifted(uint4(lattice.cell, uint2(0u)), first + int2(x, y));
            if ((g.shape.y < 1.0f) && (random(g.keys.x, c, 0u) >= g.shape.y)) {
                continue;
            }
            float2 radii = grain_radii(g.keys.x, c, 0u, grain, g.shape);
            if ((radii.x <= 1e-6f) || (radii.y <= 1e-6f)) {
                continue;
            }
            float visible = grain_visibility(radii.y, pixel, dir.z, 0u, false);
            if (visible <= 0.0f) {
                continue;
            }
            float2 centre = float2(float(x), float(y)) + float2(0.35f) + 0.3f * float2(random(g.keys.x, c, 1u), random(g.keys.x, c, 2u)) - f;
            float foot = float(0.0f);
            float h = grain.w / grain.x * visible;
            if (on_heights) {
                float2 aside = centre - way * clamp(dot(centre, way) * per_way, 0.0f, 1.0f);
                if (dot(aside, aside) > radii.x * radii.x * 1.00001f) {
                    continue;
                }
                if (seen > 0.0f) {
                    float2 metres = (chart_var.u * centre.x + chart_var.v * centre.y).xz * grain.x;
                    float2 there = below.uv + float2(dot(below.rows.xy, metres), dot(below.rows.zw, metres));
                    if ((!finite2(there)) || (largest(there * float2(float2(below.wide))) >= 1048576.0f)) {
                        return met;
                    }
                    float bound = abs(g.shape.w);
                    foot = clamp(clamp(between(atlas, below.layer, there, below.wide, bound), -bound, bound) * seen / grain.x, -highest, highest);
                }
                h = min(h, highest - foot);
            }
            if ((h <= 1e-6f) || (foot + h <= 0.0f)) {
                continue;
            }
            float start = foot / dir.z;
            if (start >= max_ray) {
                continue;
            }
            float3 size_ = float3(radii, h);
            float3 q = float3(dir.xy * start - centre, 0.0f) / size_;
            float3 d = dir / size_;
            float a = dot(d, d);
            float b = dot(q, d);
            float inside = b * b - a * (dot(q, q) - 1.0f);
            if ((inside < 0.0f) || (a <= 0.0f)) {
                continue;
            }
            float root = sqrt(inside);
            float out = ((-b) + root) / a;
            float chord = max(0.0f, out - max(0.0f, ((-b) - root) / a)) * sqrt(a);
            float t = start + out;
            if (!((t > best) && (t < max_ray))) {
                continue;
            }
            if (on_heights && (t * dir.z > highest * 1.000001f)) {
                continue;
            }
            float3 l = q + d * out;
            if (l.z < 0.0f) {
                continue;
            }
            float3 up = normalize(l / size_);
            if ((!macro_look_finite3(up)) || (up.z < 0.0f)) {
                continue;
            }
            float part_var = visible * grain_edge_weight(chord, radii.y, pixel);
            if (part_var <= 0.0f) {
                continue;
            }
            found = true;
            best = t;
            best_n = normalize(mix(float3(0.0f, 0.0f, 1.0f), up, part_var));
            hit.visibility = part_var;
            hit.grain_cell = c;
            hit.local_metric = l.xy * radii * grain.x;
            hit.local_footprint = pixel * grain.x / max(0.05f, dot(up, dir));
        }
    }
    if (!found) {
        return met;
    }
    float3 there = place + chart_var.toward * (best * grain.x);
    float depth = depth_at(view_projection, there, place, mesh_depth, g.shape.z);
    if (depth == (-1000000.0f)) {
        return met;
    }
    hit.position = there;
    hit.normal = normalize(chart_var.u * best_n.x + chart_var.v * best_n.y + chart_var.up * best_n.z);
    hit.depth = depth;
    hit.hit = true;
    hit.grain_hit = true;
    hit.ray_metres = best * grain.x;
    return hit;
}

inline __attribute__((always_inline)) S5_Surface nothing() {
    return S5_Surface{float3(0.0f), float3(0.0f), 0.0f, 0.0f, 0.0f};
}

inline __attribute__((always_inline)) bool is_small(float x) {
    return abs(x) <= 100000000.0f;
}

inline __attribute__((always_inline)) bool are_small(float2 v) {
    return is_small(v.x) && is_small(v.y);
}

inline __attribute__((always_inline)) float level_of(S5_Tap t, float2 texels, float bias_) {
    if ((((!are_small(t.dx)) || (!are_small(t.dy))) || (!are_small(texels))) || (!is_small(bias_))) {
        return 0.0f;
    }
    float2 all_ = max(texels, float2(1.0f));
    return max(0.0f, log2(max(max(length(t.dx * all_), length(t.dy * all_)), 1.0f)) + bias_);
}

inline __attribute__((always_inline)) float wrapped(float x, int mode) {
    if (mode == 1) {
        return fract(x);
    }
    if (mode == 2) {
        return 1.0f - abs(fract(x * 0.5f) * 2.0f - 1.0f);
    }
    return x;
}

inline __attribute__((always_inline)) S14_Page page_of(texture2d_array<float> atlas, texture2d_array<float> table, float2 uv, int layer, float rim, int2 modes) {
    S14_Page none = S14_Page{float2(0.5f), float2(0.0f), -1, -1};
    int2 tiles_var = int2(int(table.get_width()), int(table.get_height()));
    if ((((layer < 0) || (layer >= int(table.get_array_size()))) || (tiles_var.x <= 0)) || (tiles_var.y <= 0)) {
        return none;
    }
    float2 at = clamp(float2(wrapped(uv.x, modes.x), wrapped(uv.y, modes.y)), float2(0.0f), float2(0.99999994f));
    float4 found = table.read(uint2(clamp(int2(int2(at * float2(float2(tiles_var)))), int2(0), tiles_var - 1)), uint(layer));
    int4 number_var = int4(int4(floor(found * 255.0f + 0.5f)));
    if (number_var.w < 128) {
        return none;
    }
    int place = number_var.x + 256 * number_var.y;
    int2 texels = int2(int(atlas.get_width()), int(atlas.get_height()));
)"
R"(    if (((place >= int(atlas.get_array_size())) || (texels.x <= 0)) || (texels.y <= 0)) {
        return none;
    }
    float2 across = float2(float2(tiles_var)) / exp2(float(number_var.z));
    float2 edge = select(0.5f, rim, rim > 0.0f) / float2(float2(texels));
    if ((edge.x >= 0.5f) || (edge.y >= 0.5f)) {
        return none;
    }
    return S14_Page{mix(edge, 1.0f - edge, fract(at * across)), (1.0f - 2.0f * edge) * across, place, number_var.z};
}

inline __attribute__((always_inline)) float sure_level(texture2d_array<float> atlas, texture2d_array<float> table, texture2d_array<float> heights, sampler linear_clamp, sampler linear_repeat, S5_Tap t, S5_Paged how, int level_, int layer) {
    if (level_ < how.levels.z) {
        S14_Page page_var = page_of(atlas, table, t.uv, how.layers_.z * how.levels.z + level_, how.height.z, int2(1));
        if ((page_var.layer >= 0) && (page_var.level_ == level_)) {
            return atlas.sample(linear_clamp, page_var.uv, uint(page_var.layer), level(0.0f)).x;
        }
    }
    return heights.sample(linear_repeat, t.uv, uint(layer), level(float(level_))).x;
}

inline __attribute__((always_inline)) float sure_height(texture2d_array<float> atlas, texture2d_array<float> table, texture2d_array<float> heights, sampler linear_clamp, sampler linear_repeat, S5_Tap t, S5_Paged how, int layer) {
    float level_ = clamp(level_of(t, how.height.xy, 0.0f), 0.0f, how.last_level);
    int fine = int(floor(level_));
    float part_var = fract(level_);
    float a = sure_level(atlas, table, heights, linear_clamp, linear_repeat, t, how, fine, layer);
    if (part_var == 0.0f) {
        return a;
    }
    return mix(a, sure_level(atlas, table, heights, linear_clamp, linear_repeat, t, how, fine + 1, layer), part_var);
}

inline __attribute__((always_inline)) float way_of(float x, int mode) {
    if (mode == 0) {
        return select(0.0f, 1.0f, (x > 0.0f) && (x < 1.0f));
    }
    return select(1.0f, -1.0f, (mode == 2) && (fract(x * 0.5f) >= 0.5f));
}

inline __attribute__((always_inline)) float4 colour_of(texture2d_array<float> atlas, sampler smooth_sampler, S14_Page page_var, float2 x_step, float2 y_step, float4 other) {
    if (page_var.layer < 0) {
        return other;
    }
    return atlas.sample(smooth_sampler, page_var.uv, uint(page_var.layer), gradient2d(x_step * page_var.scale, y_step * page_var.scale));
}

inline __attribute__((always_inline)) float4 between_levels(texture2d_array<float> atlas, sampler smooth_sampler, texture2d_array<float> table, float2 uv, int layer, float rim, float4 other, float2 x_step, float2 y_step, float level_, int levels, int2 modes) {
    if (((((!are_small(uv)) || (!are_small(x_step))) || (!are_small(y_step))) || (!is_small(rim))) || (!is_small(level_))) {
        return other;
    }
    int all_ = int(table.get_array_size());
    if ((((levels < 1) || (levels > 30)) || (layer < 0)) || (all_ < levels)) {
        return other;
    }
    if ((layer >= all_ / levels) || ((all_ % levels) != 0)) {
        return other;
    }
    float l = clamp(level_, 0.0f, float(levels - 1));
    int fine = int(floor(l));
    int coarse = min(fine + 1, levels - 1);
    float2 way = float2(way_of(uv.x, modes.x), way_of(uv.y, modes.y));
    float4 a = colour_of(atlas, smooth_sampler, page_of(atlas, table, uv, layer * levels + fine, rim, modes), x_step * way, y_step * way, other);
    if (coarse == fine) {
        return a;
    }
    float4 b = colour_of(atlas, smooth_sampler, page_of(atlas, table, uv, layer * levels + coarse, rim, modes), x_step * way, y_step * way, other);
    return mix(a, b, l - float(fine));
}

inline __attribute__((always_inline)) float4 from_pages(texture2d_array<float> atlas, texture2d_array<float> table, sampler linear_clamp, S5_Tap t, int layer, float4 how, int levels, float4 other) {
    if (layer < 0) {
        return other;
    }
    return between_levels(atlas, linear_clamp, table, t.uv, layer, how.z, other, t.dx, t.dy, level_of(t, how.xy, how.w), levels, int2(1));
}

inline __attribute__((always_inline)) S5_Surface added(S5_Surface s, float4 colour, float4 relief, float height, float weight) {
    return S5_Surface{s.base + colour.xyz * weight, s.n + relief.xyz * weight, s.open + colour.w * weight, s.rough + relief.w * weight, s.height + height * weight};
}

inline __attribute__((always_inline)) float4 turned_back(float4 relief, int turn) {
    float3 way = relief.xyz * 2.0f - 1.0f;
    return float4(turned(way.xy, (4 - turn) & 3), way.z, relief.w);
}

inline __attribute__((always_inline)) S7_Site site_uv(int2 origin, int2 site, float2 uv, uint seed) {
    uint h = hash(origin + site, seed);
    int turn = int(h >> 30);
    float2 middle = float2((float(site.x) + 0.5f * float(site.y)) / 1.75f, 0.5f * float(site.y));
    return S7_Site{turned(uv - middle, turn) + float2(float(h & 32767u), float((h >> 15) & 32767u)) / 32768.0f, turn};
}

inline __attribute__((always_inline)) S7_Tiles tiles(int2 origin, float2 uv, float footprint, uint seed) {
    float2 grid = float2(1.75f * uv.x - uv.y, 2.0f * uv.y);
    float2 cell = floor(grid);
    float2 part_var = grid - cell;
    bool upper = part_var.x + part_var.y > 1.0f;
    int2 corner = int2(int2(cell)) + select(0, 1, upper);
    int one = select(1, -1, upper);
    float2 f = select(part_var, 1.0f - part_var, upper);
    float3 near = max(float3(1.0f - f.x - f.y, f.x, f.y), float3(0.0f));
    float3 square = near * near;
    float3 weight = square / max(square.x + square.y + square.z, 1e-6f);
    float gain = 1.0f / sqrt(max(dot(weight, weight), 1.0f / 3.0f));
    S7_Site a = site_uv(origin, corner, uv, seed);
    S7_Site b = site_uv(origin, corner + int2(one, 0), uv, seed);
    S7_Site c = site_uv(origin, corner + int2(0, one), uv, seed);
    return S7_Tiles{a.uv, b.uv, c.uv, int3(a.turn, b.turn, c.turn), weight, mix(gain, 1.0f, smoothstep(0.03125f, 0.125f, footprint))};
}

inline __attribute__((always_inline)) S7_Tiles loose(int2 anchor, float2 uv, float2 dx, float2 dy, uint slot) {
    return tiles(int2(7 * anchor.x - 4 * anchor.y, 8 * anchor.y), uv, max(length(dx), length(dy)), slot ^ 1540483477u);
}

inline __attribute__((always_inline)) S5_Tap loose_tap(S7_Tiles t, float2 dx, float2 dy, int i) {
    int turn = select(select(t.turn.z, t.turn.y, i == 1), t.turn.x, i == 0);
    return S5_Tap{select(select(t.uv2, t.uv1, i == 1), t.uv0, i == 0), turned(dx, turn), turned(dy, turn), select(select(t.weight.z, t.weight.y, i == 1), t.weight.x, i == 0), turn};
}

inline __attribute__((always_inline)) float4 spread(S7_Tiles t, float4 mixed_var, float4 mean) {
    return mean + (mixed_var - mean) * t.gain;
}

inline __attribute__((always_inline)) S5_Surface land_layers_spread(S7_Tiles t, float4 colour, float4 relief, float4 mean_colour, float4 mean_relief, float height) {
    float4 c = clamp(spread(t, colour, mean_colour), float4(0.0f), float4(1.0f));
    return S5_Surface{c.xyz, float3(relief.xy * t.gain, relief.z), c.w, clamp(mean_relief.w + (relief.w - mean_relief.w) * t.gain, 0.0f, 1.0f), height};
}

inline __attribute__((always_inline)) float3 way_or_up(float3 v) {
    if (dot(v, v) > 1e-10f) {
        return normalize(v);
    }
    return float3(0.0f, 0.0f, 1.0f);
}

inline __attribute__((always_inline)) S5_Surface finished(S5_Surface s) {
    return S5_Surface{s.base, way_or_up(s.n), s.open, s.rough, s.height};
}

inline __attribute__((always_inline)) S5_Surface paged(texture2d_array<float> colours, texture2d_array<float> reliefs, texture2d_array<float> heights, sampler linear_repeat, texture2d_array<float> colour_pages, texture2d_array<float> colour_table, texture2d_array<float> relief_pages, texture2d_array<float> relief_table, texture2d_array<float> height_pages, texture2d_array<float> height_table, sampler linear_clamp, S5_Paged how, int3 layers_, int2 anchor, float2 uv, float2 dx, float2 dy, uint slot, bool plain, bool is_loose) {
    S5_Surface s = nothing();
    bool fine = is_loose && (!plain);
    for (int i = 0, i_end10 = 4; i < i_end10; i++) {
        S5_Tap t = tap(anchor, uv, dx, dy, slot, plain, i);
        if (t.weight <= 0.0f) {
            continue;
        }
        float height = float(0.0f);
        if (how.layers_.w == 1) {
            height = sure_height(height_pages, height_table, heights, linear_clamp, linear_repeat, t, how, layers_.z);
        } else {
            height = from_pages(height_pages, height_table, linear_clamp, t, how.layers_.z, how.height, how.levels.z, heights.sample(linear_repeat, t.uv, uint(layers_.z), gradient2d(t.dx, t.dy))).x;
        }
        if (fine) {
            s.height = s.height + height * t.weight;
            continue;
        }
        float4 colour = from_pages(colour_pages, colour_table, linear_clamp, t, how.layers_.x, how.colour, how.levels.x, colours.sample(linear_repeat, t.uv, uint(layers_.x), gradient2d(t.dx, t.dy)));
        float4 relief = from_pages(relief_pages, relief_table, linear_clamp, t, how.layers_.y, how.relief, how.levels.y, reliefs.sample(linear_repeat, t.uv, uint(layers_.y), gradient2d(t.dx, t.dy)));
        s = added(s, colour, turned_back(relief, t.turn), height, t.weight);
    }
    if (fine) {
        S7_Tiles grid = loose(anchor, uv, dx, dy, slot);
        float4 colour = float4(0.0f);
        float4 relief = float4(0.0f);
        for (int i = 0, i_end11 = 3; i < i_end11; i++) {
            S5_Tap t = loose_tap(grid, dx, dy, i);
            colour = colour + from_pages(colour_pages, colour_table, linear_clamp, t, how.layers_.x, how.colour, how.levels.x, colours.sample(linear_repeat, t.uv, uint(layers_.x), gradient2d(t.dx, t.dy))) * t.weight;
            relief = relief + turned_back(from_pages(relief_pages, relief_table, linear_clamp, t, how.layers_.y, how.relief, how.levels.y, reliefs.sample(linear_repeat, t.uv, uint(layers_.y), gradient2d(t.dx, t.dy))), t.turn) * t.weight;
        }
        s = land_layers_spread(grid, colour, relief, colours.sample(linear_repeat, float2(0.5f), uint(layers_.x), level(32.0f)), reliefs.sample(linear_repeat, float2(0.5f), uint(layers_.y), level(32.0f)), s.height);
    }
    return finished(s);
}

inline __attribute__((always_inline)) S5_Surface direct(texture2d_array<float> colours, texture2d_array<float> reliefs, texture2d_array<float> heights, sampler linear_repeat, int3 layers_, int2 anchor, float2 uv, float2 dx, float2 dy, uint slot, bool plain, bool is_loose) {
    S5_Surface s = nothing();
    bool fine = is_loose && (!plain);
    for (int i = 0, i_end12 = 4; i < i_end12; i++) {
        S5_Tap t = tap(anchor, uv, dx, dy, slot, plain, i);
        float height = heights.sample(linear_repeat, t.uv, uint(layers_.z), gradient2d(t.dx, t.dy)).x;
        if (fine) {
            s.height = s.height + height * t.weight;
        } else {
            s = added(s, colours.sample(linear_repeat, t.uv, uint(layers_.x), gradient2d(t.dx, t.dy)), turned_back(reliefs.sample(linear_repeat, t.uv, uint(layers_.y), gradient2d(t.dx, t.dy)), t.turn), height, t.weight);
        }
        if (plain) {
            break;
        }
    }
    if (fine) {
        S7_Tiles grid = loose(anchor, uv, dx, dy, slot);
        float4 colour = float4(0.0f);
        float4 relief = float4(0.0f);
        for (int i = 0, i_end13 = 3; i < i_end13; i++) {
            S5_Tap t = loose_tap(grid, dx, dy, i);
            colour = colour + colours.sample(linear_repeat, t.uv, uint(layers_.x), gradient2d(t.dx, t.dy)) * t.weight;
            relief = relief + turned_back(reliefs.sample(linear_repeat, t.uv, uint(layers_.y), gradient2d(t.dx, t.dy)), t.turn) * t.weight;
        }
        s = land_layers_spread(grid, colour, relief, colours.sample(linear_repeat, float2(0.5f), uint(layers_.x), level(32.0f)), reliefs.sample(linear_repeat, float2(0.5f), uint(layers_.y), level(32.0f)), s.height);
    }
    return finished(s);
}

inline __attribute__((always_inline)) uint part(uint word, uint bit) {
    return (word >> bit) & 255u;
}

)"
R"(inline __attribute__((always_inline)) float2 fraction(uint4 origin) {
    return float2(float(origin.z), float(origin.w)) * 2.3283064e-10f;
}

inline __attribute__((always_inline)) float macro_look_hash(uint seed, int2 cell, uint channel) {
    uint h = mix32(((seed ^ mix32(uint(cell.x))) ^ mix32(uint(cell.y) ^ 2839729435u)) ^ mix32(channel));
    return float(h >> 8) * (2.0f / 16777215.0f) - 1.0f;
}

inline __attribute__((always_inline)) float noise(uint seed, int2 cell, float2 f, uint ch) {
    return mix(mix(macro_look_hash(seed, cell, ch), macro_look_hash(seed, cell + int2(1, 0), ch), f.x), mix(macro_look_hash(seed, cell + int2(0, 1), ch), macro_look_hash(seed, cell + int2(1, 1), ch), f.x), f.y);
}

inline __attribute__((always_inline)) uint4 finer(uint4 origin, uint i) {
    if (i == 0u) {
        return origin;
    }
    return uint4((origin.x << i) + (origin.z >> (32u - i)), (origin.y << i) + (origin.w >> (32u - i)), origin.z << i, origin.w << i);
}

inline __attribute__((always_inline)) float sediment_band(int2 cell, float2 f, uint seed, uint band, float ratio, float field, float pocket, bool dark) {
    if (band < 2u) {
        return 0.18f * field;
    }
    float2 d = f - 0.5f - 0.29f * float2(macro_look_hash(seed, cell, 6u), macro_look_hash(seed, cell, 7u));
    float radius = 0.035f + 0.076f * (1.0f + macro_look_hash(seed, cell, 8u));
    float slope = 0.55f * macro_look_hash(seed, cell, 9u);
    float2 axis_var = abs(float2(d.x + slope * d.y, (d.y - 0.38f * slope * d.x) * 1.45f));
    float distance_ = max(axis_var.x, axis_var.y) + 0.28f * min(axis_var.x, axis_var.y);
    float edge = max(0.022f, ratio * 0.75f);
    float fleck = 1.0f - smoothstep(radius - edge, radius + edge, distance_);
    float filtered = 1.0f - smoothstep(0.08f, 0.33f, ratio);
    float occupied = select(0.0f, 1.0f, macro_look_hash(seed, cell, 10u) < pocket);
    float pigment = select(0.33f, -0.9f, dark) * (fleck - 0.045f) * occupied * filtered * (1.3f + 0.7f * field);
    return 0.23f * field + pigment * 2.8f;
}

inline __attribute__((always_inline)) float3 refine_albedo_from(S10_Origins from, float3 base, float2 uv, float2 du, float2 dv, float4 metric, float4 detail, uint4 keys) {
    if ((((((((((!macro_look_finite3(base)) || (!finite2(uv))) || (!finite2(du))) || (!finite2(dv))) || (min(base.x, min(base.y, base.z)) < 0.0f)) || (max(base.x, max(base.y, base.z)) > 1.0f)) || (detail.x <= 0.0f)) || (detail.w <= 0.0f)) || (keys.y == 0u)) || (part(keys.z, 0u) == 0u)) {
        return base;
    }
    float2 p = uv * metric.xy;
    float footprint = max(length(du * metric.xy), length(dv * metric.xy));
    footprint = max(footprint, max(abs(p.x), abs(p.y)) * 2.3841858e-7f);
    uint bands = part(keys.y, 0u);
    uint pattern = part(keys.y, 8u);
    if (pattern == 1u) {
        p.x *= 0.125f;
    } else {
        if (pattern == 2u) {
            p.y *= 0.125f;
        } else {
            if (pattern == 3u) {
                p.x *= 0.03125f;
            } else if (pattern == 4u) {
                p.y *= 0.03125f;
            }
        }
    }
    bool sediment = (pattern == 5u) || (pattern == 6u);
    float meso = select(1.0f, smoothstep(0.00055f, 0.0025f, footprint / metric.z), sediment);
    float fine = float(0.0f);
    if (meso < 1.0f) {
        float last_band = metric.z * exp2(1.0f - float(bands));
        float fine_scale = min(metric.z, max(last_band, metric.w * 32.0f));
        float2 q = p / fine_scale + fraction(from.fine);
        if (((fine_scale < metric.z * 0.125f) && (footprint < 0.5f * fine_scale)) && (max(abs(q.x), abs(q.y)) < 1048576.0f)) {
            float2 t = q - floor(q);
            t = t * t * (3.0f - 2.0f * t);
            fine = 0.16f * detail.x * (1.0f - smoothstep(0.125f, 0.5f, footprint / fine_scale)) * noise(keys.x ^ 600618129u, shifted(from.fine, int2(int2(floor(q)))), t, 0u);
        }
        if (meso == 0.0f) {
            return base + min(base, float3(1.0f) - base) * fine;
        }
    }
    float pocket = float(0.0f);
    if (sediment) {
        float2 q = p / metric.z + fraction(from.pocket);
        if (max(abs(q.x), abs(q.y)) < 1048576.0f) {
            float2 f = q - floor(q);
            f = f * f * (3.0f - 2.0f * f);
            pocket = clamp(0.05f + 1.5f * noise(keys.x ^ 3894978971u, shifted(from.pocket, int2(int2(floor(q)))), f, 0u), -0.9f, 0.95f);
        }
    }
    float scale = metric.z;
    float amplitude = float(1.0f);
    float3 sum = float3(0.0f);
    for (uint i = uint(0), i_end14 = uint(24); i < i_end14; i++) {
        if (((i >= bands) || (scale < metric.w)) || (amplitude <= 0.0f)) {
            break;
        }
        float ratio = footprint / scale;
        if (ratio >= 0.5f) {
            break;
        }
        float2 lattice = p / scale;
        if (sediment) {
            float2 axis_var = select(float2(0.8f, 0.6f), float2(0.28f, -0.96f), (i & 1u) != 0u);
            lattice = float2(dot(axis_var, lattice), dot(float2(-axis_var.y, axis_var.x), lattice));
        }
        uint4 origin = finer(select(from.even, from.odd, (i & 1u) != 0u), i);
        lattice = lattice + fraction(origin);
        if ((!finite2(lattice)) || (max(abs(lattice.x), abs(lattice.y)) >= 1048576.0f)) {
            break;
        }
        float2 floor_cell = floor(lattice);
        int2 cell = shifted(origin, int2(int2(floor_cell)));
        float2 t = lattice - floor_cell;
        t = t * t * (3.0f - 2.0f * t);
        float weight = amplitude * (1.0f - smoothstep(0.125f, 0.5f, ratio));
        uint band_seed = mix32(keys.x ^ mix32(i));
        float mono = noise(band_seed, cell, t, 0u);
        if ((pattern == 5u) || (pattern == 6u)) {
            mono = sediment_band(cell, lattice - floor_cell, band_seed, i, ratio, mono, pocket, pattern == 6u);
        }
        float3 n = float3(mono);
        if (detail.y > 0.0f) {
            n = mix(n, float3(noise(band_seed, cell, t, 1u), noise(band_seed, cell, t, 2u), noise(band_seed, cell, t, 3u)), detail.y);
        }
        sum = sum + weight * n;
        amplitude *= detail.z;
        scale *= 0.5f;
    }
    float3 delta = clamp(sum * (detail.x / detail.w), float3(-1.0f), float3(1.0f));
    if (meso < 1.0f) {
        delta = mix(float3(fine), delta, meso);
    }
    return base + min(base, float3(1.0f) - base) * delta;
}

inline __attribute__((always_inline)) S5_Surface mixed(S5_Surface a, S5_Surface b, float share) {
    return S5_Surface{mix(a.base, b.base, share), way_or_up(mix(a.n, b.n, share)), mix(a.open, b.open, share), mix(a.rough, b.rough, share), mix(a.height, b.height, share)};
}

inline __attribute__((always_inline)) float3 refine_albedo(float3 base, float2 uv, float2 du, float2 dv, float4 metric, float4 detail, uint4 keys) {
    uint4 none = uint4(0u);
    return refine_albedo_from(S10_Origins{none, none, none, none}, base, uv, du, dv, metric, detail, keys);
}

inline __attribute__((always_inline)) float3 coloured(float3 chart_var, float3 base, S9_Hit hit, float4 metric, float4 detail, uint4 keys, float4 pigment) {
    if (((((((!hit.grain_hit) || (detail.x <= 0.0f)) || (pigment.x <= 0.0f)) || (!macro_look_finite3(base))) || (min(base.x, min(base.y, base.z)) < 0.0f)) || (max(base.x, max(base.y, base.z)) > 1.0f)) || (!finite2(hit.local_metric))) {
        return chart_var;
    }
    uint seed = mix32(((keys.x ^ mix32(uint(hit.grain_cell.x))) ^ mix32(uint(hit.grain_cell.y) ^ 2839729435u)) ^ mix32(1835623282u));
    uint4 local_keys = keys;
    local_keys.x = seed;
    float3 grain_field = base;
    float footprint = hit.local_footprint;
    if (pigment.y < 1.0f) {
        grain_field = refine_albedo(base, hit.local_metric, float2(footprint, 0.0f), float2(0.0f, footprint), float4(1.0f, 1.0f, metric.z, metric.w), detail, local_keys);
    }
    float mono = macro_look_hash(seed, int2(0), 0u);
    float3 tint = mix(float3(mono), float3(macro_look_hash(seed, int2(0), 1u), macro_look_hash(seed, int2(0), 2u), macro_look_hash(seed, int2(0), 3u)), detail.y);
    float3 grain_tint = base + min(base, float3(1.0f) - base) * tint * detail.x;
    return mix(chart_var, mix(grain_field, grain_tint, pigment.y), pigment.x * hit.visibility);
}

inline __attribute__((always_inline)) float3 rotate_normal(float3 mapped, float3 source, float3 grain_normal) {
    float3 k = cross(source, grain_normal);
    return normalize(mapped + cross(k, mapped) + cross(k, cross(k, mapped)) / max(1.0f + dot(source, grain_normal), 0.01f));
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

inline __attribute__((always_inline)) float2 plane_slope(S12_Frame frame, float3 n) {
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

inline __attribute__((always_inline)) float depth_in_metre(S12_Frame frame) {
    return length(third_row(frame.sun_projection)) * frame.shadow.y;
}

inline __attribute__((always_inline)) float uv_in_metre(S12_Frame frame) {
    return 0.5f * length(first_row(frame.sun_projection));
}

inline __attribute__((always_inline)) S13_SunPlace sun_place(S12_Frame frame, float3 place, float3 n, bool flat) {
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
    S13_SunPlace simple = S13_SunPlace{p.xy, p.z, outside, float2(0.0f), 1.0f};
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
    float2 slope = select(float2(0.0f), float2(dy.y * zx - dx.y * zy, dx.x * zy - dy.x * zx) / det, abs(det) > 1e-10f);
#if defined(SKINNED) || defined(BAKED)
    {
        if (frame.quality.y < 1.5f) {
            slope = float2(0.0f);
        }
    }
#endif
    if (flat) {
        slope = plane_slope(frame, n);
    }
    float steepest = 2.0f * depth_in_metre(frame) / max(uv_in_metre(frame), 1e-6f);
    float steep = length(slope);
    if (steep > steepest) {
        slope = slope * (steepest / steep);
    }
    return S13_SunPlace{p.xy, p.z, outside, slope, max(length(dx), length(dy))};
}

inline __attribute__((always_inline)) float sun_depth(texture2d<float> sun_map, float2 uv) {
    int2 all_ = int2(int(sun_map.get_width()), int(sun_map.get_height()));
    return sun_map.read(uint2(clamp(int2(int2(floor(uv * float2(float2(all_))))), int2(0), all_ - 1))).x;
}

)"
R"(inline __attribute__((always_inline)) float compared(texture2d<float> sun_map, float2 uv, float depth) {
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

inline __attribute__((always_inline)) float2 before_surface(texture2d<float> sun_map, float2 uv, float depth, float2 slope) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float2 sums = float2(0.0f);
    for (int i = 0, i_end15 = 4; i < i_end15; i++) {
        float2 corner = float2(float(i % 2), float(i / 2));
        float2 weight = mix(1.0f - f, f, corner);
        float2 tap_var = (clamp(floor(p) + corner, float2(0.0f), all_ - 1.0f) + 0.5f) / all_;
        float gap = depth + dot(slope, tap_var - uv) - sun_depth(sun_map, tap_var);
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
    for (int i = 0, i_end16 = 4; i < i_end16; i++) {
        float2 corner = float2(float(i % 2), float(i / 2));
        float2 tap_var = (clamp(floor(p) + corner, float2(0.0f), all_ - 1.0f) + 0.5f) / all_;
        float2 weight = mix(1.0f - f, f, corner);
        lit += weight.x * weight.y * step(depth + dot(slope, tap_var - uv), sun_depth(sun_map, tap_var));
    }
    return lit;
}

inline __attribute__((always_inline)) float sun_light(S12_Frame frame, texture2d<float> sun_map, S13_SunPlace at, float2 pixel, float soft, bool flat) {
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
        for (int i = 0, i_end17 = 4; i < i_end17; i++) {
            float2 o = (float2(float(i % 2), float(i / 2)) - 0.5f) * r;
            few += sun_compare(sun_map, at.uv + o, at.depth + dot(at.slope, o));
        }
        return few * 0.25f;
    }
    float texel_var = frame.shadow.w;
    if (frame.quality.y > 1.5f) {
        bool large = flat && (at.footprint < texel_var);
        float search = min(r, texel_var * 6.0f);
        float2 found = float2(0.0f);
        for (int i = (-1), i_end18 = 16; i < i_end18; i++) {
            float2 o = float2(0.0f);
            if (i >= 0) {
                o = disk(i) * search;
            }
            if (large) {
                found = found + before_surface(sun_map, at.uv + o, at.depth + dot(at.slope, o), at.slope);
            } else {
                float2 tap_var = at.uv + o;
                if (flat) {
                    tap_var = clamp((floor(tap_var / texel_var) + 0.5f) * texel_var, float2(0.5f * texel_var), float2(1.0f - 0.5f * texel_var));
                }
                float gap = at.depth + dot(at.slope, tap_var - at.uv) - sun_depth(sun_map, tap_var);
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
        r = min(clamp(half_shade, min(r, texel_var * select(0.5f, 1.5f, large)), r), search);
        if (((flat && (!large)) && (soft <= 0.0f)) && (r <= texel_var)) {
            return plane_compare(sun_map, at.uv, at.depth, at.slope);
        }
    }
    if (soft > 0.0f) {
        float inside = clamp(soft, 0.0f, 1.0f) * uv_in_metre(frame);
        r = sqrt(r * r + inside * inside);
    }
    float part_var = fract(frame.quality.x);
    if (part_var <= 0.25f) {
        int count = select(64, 128, frame.quality.x > 16.0f);
        float2 way = float2(1.0f, 0.0f);
        float2 turn = select(float2(0.0874257f, -0.996171f), float2(-0.7373689f, 0.6754903f), count == 128);
        float total = float(0.0f);
        for (int i = 0, i_end19 = count; i < i_end19; i++) {
            float square = 1.0f - sqrt(1.0f - (float(i * (128 / count)) + 0.5f) / 128.0f);
            float2 o = way * sqrt(square) * r;
            total += sun_compare(sun_map, at.uv + o, at.depth + dot(at.slope, o));
            way = float2(way.x * turn.x - way.y * turn.y, way.x * turn.y + way.y * turn.x);
        }
        return total / float(count);
    }
    float2 turn = float2(1.0f, 0.0f);
    if ((part_var <= 0.6f) && (r >= texel_var * 3.2f)) {
        float angle = 6.2831855f * fract(52.982918f * fract(dot(pixel, float2(0.06711056f, 0.00583715f))) + floor(frame.eye.w * 60.0f) * 0.618034f);
        turn = float2(cos(angle), sin(angle));
    }
    int count = int(frame.quality.x);
    float lit = float(0.0f);
    for (int i = 0, i_end20 = min(count, 24); i < i_end20; i++) {
        float2 p = disk(i);
        float2 o = float2(p.x * turn.x - p.y * turn.y, p.x * turn.y + p.y * turn.x) * r;
        lit += sun_compare(sun_map, at.uv + o, at.depth + dot(at.slope, o));
    }
    return lit / float(count);
}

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
    float2 texel_var = (at.yz * 0.5f + 0.5f) * 4.0f - 0.5f;
    float2 f = fract(texel_var);
    float plain = float(0.0f);
    float2 both = float2(0.0f);
    for (int i = 0, i_end21 = 4; i < i_end21; i++) {
        float2 corner = float2(float(i % 2), float(i / 2));
        int2 p = int2(int2(clamp(floor(texel_var) + corner, float2(0.0f), float2(3.0f))));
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
    float part_var = spread_var / (spread_var + more * more);
    return part_var * part_var * part_var;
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

inline __attribute__((always_inline)) int3 cube_texel(int resolution, int side, int2 texel_var) {
    if ((((texel_var.x >= 0) && (texel_var.y >= 0)) && (texel_var.x < resolution)) && (texel_var.y < resolution)) {
        return int3(side, texel_var);
    }
    float3 at = cube_side(cube_way(side, (float2(float2(texel_var)) + 0.5f) * 2.0f / float(resolution) - 1.0f));
    return int3(int(at.x), clamp(int2(int2(floor((at.yz * 0.5f + 0.5f) * float(resolution)))), int2(0), int2(resolution - 1)));
}

inline __attribute__((always_inline)) int cube_place(S3_Shadow s, int3 at) {
    return s.offset + 1 + at.x * s.resolution * s.resolution + at.z * s.resolution + at.y;
}

)"
R"(inline __attribute__((always_inline)) float cube_lit(texture2d<float> light_map, int width, S3_Shadow s, int2 by) {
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
    float texel_var = 2.0f * length(from) / float(resolution);
    float3 p = from + n * (texel_var * (0.5f + 1.5f * sqrt(max(1.0f - facing * facing, 0.0f))));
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
    S3_Shadow s = S3_Shadow{offset, int(at.x), base, resolution, way, n, distance_, abs(head.y) + texel_var * 0.5f * (1.0f - facing)};
    if (taps <= 1) {
        return cube_smooth(light_map, width, s, int2(0), f);
    }
    float lit = float(0.0f);
    if (taps < 6) {
        for (int j = 0, j_end22 = 4; j < j_end22; j++) {
            float y = select(select(1.0f, f.y, j == 3), 1.0f - f.y, j == 0);
            for (int i = 0, i_end23 = 4; i < i_end23; i++) {
                float x = select(select(1.0f, f.x, i == 3), 1.0f - f.x, i == 0);
                lit += x * y * cube_lit(light_map, width, s, int2(i - 1, j - 1));
            }
        }
        return lit / 9.0f;
    }
    float spread_var = float(1.0f);
    float source = fract(head.x);
    if (source > 0.0f) {
        float2 before = float2(0.0f);
        for (int j = (-1), j_end24 = 3; j < j_end24; j++) {
            for (int i = (-1), i_end25 = 3; i < i_end25; i++) {
                float d = number(light_map, width, cube_place(s, cube_texel(resolution, s.side, base + int2(i, j)))).x;
                if (d < distance_ - s.bias_) {
                    before = before + float2(d, 1.0f);
                }
            }
        }
        if (before.y > 0.0f) {
            float caster = before.x / before.y;
            spread_var = clamp(source * (distance_ - caster) / max(caster, 0.001f) / max(texel_var * 1.5f, 1e-6f), 1.0f, 2.0f);
        }
    }
    float2 sum = float2(0.0f);
    for (int k = 0, k_end26 = 6; k < k_end26; k++) {
        sum = sum + float2(spline((float(k - 2) - f.x) / 1.5f), spline((float(k - 2) - f.y) / 1.5f));
    }
    for (int j = 0, j_end27 = 6; j < j_end27; j++) {
        float y = spline((float(j - 2) - f.y) / 1.5f);
        for (int i = 0, i_end28 = 6; i < i_end28; i++) {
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

inline __attribute__((always_inline)) float map_fade(float2 uv) {
    float2 edge = min(uv, 1.0f - uv);
    return clamp(min(edge.x, edge.y) * 7.0f, 0.0f, 1.0f);
}

inline __attribute__((always_inline)) S3_Lit with_lamp(S3_Lit before, float3 light, float3 way, float fade, float3 n, float3 eye, float rough) {
    float power = mix(8.0f, 256.0f, (1.0f - rough) * (1.0f - rough));
    float facing = max(dot(n, way), 0.0f);
    return S3_Lit{before.diffuse + light * (fade * (facing - 0.5f) * 0.6f), before.shine + light * (fade * (facing * powr(max(dot(n, normalize(way + eye)), 0.0f), power) * (power + 8.0f) * 0.04f)), before.open};
}

inline __attribute__((always_inline)) float3 ground_light_material_light(float3 base, float3 n, float3 way, float3 eye, float3 sun, float3 around, float lit, float rough, float open) {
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
inline __attribute__((always_inline)) float3 fogged(float3 colour, float3 fog, float density, float distance_) {
    return mix(colour, fog, 1.0f - exp((-distance_) * density));
}

inline __attribute__((always_inline)) float cloud_shade_buf0(constant float4* lamps, float3 place) {
    float much = lamps[3].x;
    if (much <= 0.0f) {
        return 1.0f;
    }
    float4 clouds = lamps[2];
    float2 q = place.xz * clouds.z + clouds.xy;
    float v = (sin(q.x) * sin(q.y * 1.31f) + 0.6f * sin(q.x * 2.13f + q.y * 1.71f + 1.7f) * sin(q.y * 2.37f - q.x * 0.93f)) * 0.4f + 0.5f;
    return 1.0f - smoothstep(1.0f - clouds.w, 1.25f - clouds.w, v) * much;
}

inline __attribute__((always_inline)) S3_Near near_lamp_buf1(constant float4* lamps, int i, float3 place) {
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

inline __attribute__((always_inline)) bool has_grid_buf2(constant float4* lamps) {
#if defined(NEMI_MOBILE_SINGLE_COMPARE)
    {
        return false;
    }
#endif
    return lamps[22].x > 0.0f;
}

inline __attribute__((always_inline)) float2 map_uv_buf3(constant float4* lamps, float2 place) {
    float2 uv = (place - lamps[0].xy) * lamps[0].z;
    return float2(uv.x, select(uv.y, 1.0f - uv.y, lamps[1].z > 0.5f));
}

inline __attribute__((always_inline)) S3_GridLamp grid_lamp_buf4(constant float4* lamps, texture2d<float> light_map, int width, int at, float3 place, float3 n, bool inside, int taps) {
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

inline __attribute__((always_inline)) float4 bounced_buf5(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n) {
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
    for (int i = 0, i_end29 = 8; i < i_end29; i++) {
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
)"
R"(        if (offset <= 0) {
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

inline __attribute__((always_inline)) S3_Lit grid_light_buf6(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float4 from_probes = bounced_buf5(lamps, light_map, place, n);
    S3_Lit lit = S3_Lit{from_probes.xyz * bounce, float3(0.0f), from_probes.w};
    float3 cell = floor((place - lamps[21].xyz) * lamps[21].w);
    if (!inside_grid(cell, lamps[22].xyz)) {
        return lit;
    }
    int width = int(lamps[22].w);
    float4 head = number(light_map, width, cell_number(cell, lamps[22].xyz));
    float power = mix(8.0f, 256.0f, (1.0f - rough) * (1.0f - rough));
    for (int i = 0, i_end30 = int(head.y); i < i_end30; i++) {
        S3_GridLamp lamp = grid_lamp_buf4(lamps, light_map, width, int(head.x) + i * 2, place, n, false, 6);
        if (lamp.facing <= 0.0f) {
            continue;
        }
        float3 between_var = lamp.way + eye;
        float3 half_ = between_var * (1.0f / sqrt(max(dot(between_var, between_var), 1e-6f)));
        lit.diffuse = lit.diffuse + lamp.light * lamp.facing;
        lit.shine = lit.shine + lamp.light * (lamp.facing * powr(max(dot(n, half_), 0.0f), power) * (power + 8.0f) * 0.04f) * lamp.shines;
    }
    return lit;
}

inline __attribute__((always_inline)) float room_distance_buf7(constant float4* lamps, int row, float3 place) {
    float4 turn = lamps[row + 3];
    float3 q = place - lamps[row].xyz;
    return length(max(abs(float3(q.x * turn.x + q.z * turn.y, q.y, q.z * turn.x - q.x * turn.y)) - lamps[row + 1].xyz, float3(0.0f)));
}

inline __attribute__((always_inline)) float room_least_buf8(constant float4* lamps, float3 place) {
    float least = float(0.0f);
    for (int i = 0, i_end31 = min(int(lamps[34].x), 12); i < i_end31; i++) {
        int row = 34 + 1 + i * 4;
        float much = lamps[row + 3].z;
        if (much > 0.0f) {
            least = max(least, much * (1.0f - smoothstep(0.0f, max(lamps[row + 1].w, 0.001f), room_distance_buf7(lamps, row, place))));
        }
    }
    return least;
}

inline __attribute__((always_inline)) float room_open_buf9(constant float4* lamps, float3 place, float3 n) {
    float open = float(1.0f);
    for (int i = 0, i_end32 = min(int(lamps[34].x), 12); i < i_end32; i++) {
        int row = 34 + 1 + i * 4;
        float w = 1.0f - smoothstep(0.0f, max(lamps[row + 1].w, 0.001f), room_distance_buf7(lamps, row, place));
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

inline __attribute__((always_inline)) S3_Lit light_without_lamps_buf10(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float open = room_open_buf9(lamps, place, n);
    float least = room_least_buf8(lamps, place);
    if (has_grid_buf2(lamps)) {
        S3_Lit from_grid = grid_light_buf6(lamps, light_map, place, n, eye, rough, bounce);
        from_grid.open = max(from_grid.open * open, least);
        return from_grid;
    }
    S3_Lit lit = S3_Lit{float3(0.0f), float3(0.0f), max(open, least)};
    float gloss = 1.0f - rough;
    if (lamps[0].w > 0.5f) {
        float2 uv = map_uv_buf3(lamps, place.xz);
        float fade = lamps[1].y * map_fade(uv);
        lit.diffuse = light_map.sample(light_sampler, uv, level(0.0f)).xyz * fade * (0.4f + 0.3f * max(n.y, 0.0f));
        if ((lamps[4].x > 0.5f) && (gloss > 0.35f)) {
            float3 r = reflect(-eye, n);
            lit.shine = light_map.sample(light_sampler, map_uv_buf3(lamps, place.xz + r.xz * (1.0f + 2.0f * max(r.y, 0.0f))), level(0.0f)).xyz * (fade * (gloss - 0.35f) * 1.6f);
        }
    }
    return lit;
}

inline __attribute__((always_inline)) S3_Lit material_light_buf11(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place, float3 n, float3 eye, float rough, float bounce) {
    S3_Lit lit = light_without_lamps_buf10(lamps, light_map, light_sampler, place, n, eye, rough, bounce);
    if (has_grid_buf2(lamps)) {
        return lit;
    }
    for (int i = 0, i_end33 = min(int(lamps[1].x), 8); i < i_end33; i++) {
        S3_Near lamp = near_lamp_buf1(lamps, i, place);
        lit = with_lamp(lit, lamps[13 + i].xyz, lamp.way, lamp.fade, n, eye, rough);
    }
    lit.diffuse = max(lit.diffuse, float3(0.0f));
    return lit;
}

fragment Drawn fs_main(Corner corner [[stage_in]]
#if (NEMI_LAND_GRAINS == 3) && (NEMI_LAND_GRAINS >= 1)
    , constant Grid& grid [[buffer(1)]]
#endif
#if ((NEMI_LAND_GRAINS == 3) && (NEMI_LAND_GRAINS >= 1)) || ((!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1)) || ((!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))) || ((!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)))
    , constant S12_Frame& frame [[buffer(2)]]
#endif
    , constant Materials& materials [[buffer(3)]]
#if defined(NEMI_LAND_PAGES)
    , constant Pages& pages [[buffer(4)]]
#endif
#if defined(NEMI_LAND_FAR)
    , constant FarMaps& far_maps [[buffer(5)]]
#endif
#if (defined(NEMI_LAND_LOOK)) || (NEMI_LAND_GRAINS >= 1)
    , constant Looks& looks [[buffer(6)]]
#endif
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (defined(NEMI_LAND_LAMPS))
    , constant float4* lamps [[buffer(7)]]
#endif
#if defined(NEMI_LAND_TILE)
    , constant Tile& tile [[buffer(8)]]
#endif
#if NEMI_LAND_GRAINS >= 1
    , constant Grains& grains [[buffer(9)]]
#endif
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE))
    , texture2d<float> sun_map [[texture(0)]]
#endif
    , texture2d<float> near_map [[texture(2)]], texture2d_array<float> colours [[texture(3)]], texture2d_array<float> reliefs [[texture(4)]], texture2d_array<float> heights [[texture(5)]], texture2d<float> charts [[texture(6)]]
#if defined(NEMI_LAND_PAGES)
    , texture2d_array<float> colour_pages [[texture(7)]]
#endif
#if defined(NEMI_LAND_PAGES)
    , texture2d_array<float> colour_table [[texture(8)]]
#endif
#if defined(NEMI_LAND_PAGES)
    , texture2d_array<float> relief_pages [[texture(9)]]
#endif
#if defined(NEMI_LAND_PAGES)
    , texture2d_array<float> relief_table [[texture(10)]]
#endif
#if defined(NEMI_LAND_PAGES)
    , texture2d_array<float> height_pages [[texture(11)]]
#endif
#if defined(NEMI_LAND_PAGES)
    , texture2d_array<float> height_table [[texture(12)]]
#endif
#if defined(NEMI_LAND_FAR)
    , texture2d<float> far_map [[texture(43)]]
#endif
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (defined(NEMI_LAND_LAMPS))
    , texture2d<float> light_map [[texture(44)]]
#endif
#if (!(NEMI_LAND_CAPTURE == 1)) && (!(NEMI_LAND_CAPTURE == 2)) && (!defined(NEMI_LAND_CENTRE)) && (defined(NEMI_LAND_LAMPS))
    , sampler light_sampler [[sampler(44)]]
#endif
#if ((NEMI_LAND_GRAINS == 3) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE))) || ((!(NEMI_LAND_GRAINS == 3)) && (NEMI_LAND_GRAINS == 2) && (NEMI_LAND_GRAINS >= 1) && (defined(NEMI_LAND_TRACE)))
    , texture2d_array<float> relief_atlas [[texture(45)]]
#endif
    ) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    constexpr sampler linear_repeat(filter::linear, mip_filter::linear, address::repeat);
    float3 place = corner.place;
    float3 px = dfdx(place);
    float3 py = dfdy(place);
    int2 at = cell_at(materials.control, materials.origin, place.xz);
    uint word = materials.flags.x;
    if (is_near(at, materials.control.xy, materials.control.z)) {
        word = near_word(near_map, at, materials.control.z);
    }
#if defined(NEMI_LAND_FAR)
    {
        if (((!is_near(at, materials.control.xy, materials.control.z)) && (min(at.x, at.y) >= far_maps.range.y)) && (max(at.x, at.y) <= far_maps.range.z)) {
            for (int i = 0, i_end34 = 24; i < i_end34; i++) {
                if (i >= far_maps.range.x) {
                    break;
                }
                if (is_far(far_maps.maps[i], at)) {
                    word = far_word(far_map, far_maps.maps[i], at);
                    break;
                }
            }
        }
    }
#endif
    S4_Cell cell = cell_of(word);
    bool is_known = there_is(materials.flags.y, cell.base) && there_is(materials.flags.y, cell.top);
    if (!is_known) {
        cell = cell_of(materials.flags.x);
    }
    float3 g = up_from_ground(px, py);
    float2 p = place.xz;
    float2 dx = px.xz;
    float2 dy = py.xz;
    S9_Hit hit = missed(place, g, p, corner.position.z);
    bool may_be = false;
#if NEMI_LAND_GRAINS >= 1
    {
        uint number_var = select(cell.base, cell.top, cell.share >= 1.0f);
        S6_Grain grain = grains.all_[int(number_var)];
        S6_Lattice lattice = grains.lattices[int(number_var)];
        S6_Grain second = grains.all_[int(cell.top)];
        float from_zero = grain.shape.z;
#if NEMI_LAND_GRAINS == 3
)"
R"(        {
            float old_x = dfdx(corner.old.z);
            float old_y = dfdy(corner.old.z);
            if (is_known) {
                S6_Ray ray = prepared_rest(charts, near_map, materials.flags.x, cell, at, materials.control, materials.origin, materials.params.x, grid.level_, grid.atlas, grid.mask, grid.options.x, place, g, px, py, corner.old, old_x, old_y, frame.eye.xyz, grain, second);
                may_be = ray.good;
#if defined(NEMI_LAND_TRACE)
                {
                    if (ray.good) {
                        hit = trace_layers(relief_atlas, heights, linear_repeat, ray, place, g, corner.position.z, frame.view_projection, from_zero, true);
                    }
                }
#endif
            }
        }
#else
        {
            bool is_plain = true;
#if NEMI_LAND_GRAINS == 2
            {
                is_plain = is_simple(cell);
                if (is_known && (!is_plain)) {
                    bool sure = true;
#if defined(NEMI_LAND_PAGES)
                    {
                        int4 a = pages.layers_[int(number_var)];
                        int4 b = pages.layers_[int(cell.top)];
                        sure = ((a.z == (-1)) || (a.w == 1)) && ((b.z == (-1)) || (b.w == 1));
                    }
#endif
                    S6_Ray ray = prepared(charts, int2(int(materials.palette[int(number_var)].z), int(materials.palette[int(cell.top)].z)), cell, at, materials.control, materials.origin, materials.params.x, place, g, px, py, frame.eye.xyz, sure, below_grains(grain), below_grains(second));
                    may_be = ray.good;
#if defined(NEMI_LAND_TRACE)
                    {
                        if (ray.good) {
                            hit = trace_layers(relief_atlas, heights, linear_repeat, ray, place, g, corner.position.z, frame.view_projection, from_zero, false);
                        }
                    }
#endif
                }
                if ((is_known && is_plain) && (grain.keys.w != 0u)) {
                    is_plain = false;
                    S6_Grain below = below_grains(grain);
                    Chart chart_var = chart_of(charts, int(number_var), cell, p, dx, dy);
                    may_be = heights_fit(cell, at, materials.control, materials.origin, p, dx, dy, g, below, chart_var.uv, chart_var.dx, chart_var.dy);
#if defined(NEMI_LAND_TRACE)
                    {
                        if (may_be) {
                            hit = trace_heights(place, g, px, py, chart_var.uv, chart_var.dx, chart_var.dy, frame.eye.xyz, corner.position.z, frame.view_projection, below, relief_atlas);
                            if (hit.trace_complete && both_fit(cell, at, materials.control, materials.origin, p, dx, dy, g, grain)) {
                                S6_Below on = S6_Below{int(grain.keys.w) - 1, int2(int2(below.shape.xy)), chart_var.uv, chart_var.dx, chart_var.dy, below.metric.xy, charts.read(uint2(int2(int((cell.turn * 8u) + cell.scale) * 3, int(number_var))))};
                                hit = trace_grains(hit, place, g, px, py, p, dx, dy, frame.eye.xyz, corner.position.z, frame.view_projection, float2(1.0f), grain, lattice, relief_atlas, on, true);
                            }
                        }
                    }
#endif
                }
            }
#endif
            if (is_known && is_plain) {
                may_be = grains_fit(cell, at, materials.control, materials.origin, p, dx, dy, g, grain);
#if defined(NEMI_LAND_TRACE)
                {
                    if (may_be) {
                        S6_Below on = S6_Below{0, int2(0), float2(0.0f), float2(0.0f), float2(0.0f), float2(0.0f), float4(0.0f)};
                        hit = trace_grains(hit, place, g, px, py, p, dx, dy, frame.eye.xyz, corner.position.z, frame.view_projection, grain.metric.xy, grain, lattice, heights, on, false);
                    }
                }
#endif
            }
        }
#endif
        hit.hit = hit.hit && hit.trace_complete;
        if (hit.hit) {
            p = hit.position.xz;
            if (is_simple(cell)) {
                float more = max(1.0f, hit.local_footprint / max(max(length(dx), length(dy)), 1e-20f));
                dx = dx * more;
                dy = dy * more;
            }
        }
    }
#endif
    float3 raw = float3(0.0f);
    S5_Surface s = nothing();
    for (int i = 0, i_end35 = 2; i < i_end35; i++) {
        if ((i == 1) && (((cell.share <= 0.0f) || (cell.share >= 1.0f)) || (cell.base == cell.top))) {
            break;
        }
        uint number_var = select(cell.base, cell.top, (i == 1) || (cell.share >= 1.0f));
        int slot = int(number_var);
        int3 layers_ = int3(int3(materials.palette[slot].xyz));
        Chart chart_var = chart_of(charts, slot, cell, p, dx, dy);
        float far = max(smoothstep(1024.0f, 2048.0f, max(abs(chart_var.uv.x), abs(chart_var.uv.y))), smoothstep(1.0f, 4.0f, max(length(chart_var.dx), length(chart_var.dy))));
        S5_Surface one = nothing();
        if (far < 1.0f) {
            bool is_loose = there_is(materials.flags.z, number_var);
#if defined(NEMI_LAND_PAGES)
            {
                S5_Paged how = S5_Paged{pages.layers_[slot], pages.how[0], pages.how[1], pages.how[2], int3(pages.plan[0].z, pages.plan[1].z, pages.plan[2].z), materials.params.w};
                one = paged(colours, reliefs, heights, linear_repeat, colour_pages, colour_table, relief_pages, relief_table, height_pages, height_table, linear_clamp, how, layers_, chart_var.anchor, chart_var.uv, chart_var.dx, chart_var.dy, number_var, cell.plain, is_loose);
            }
#else
            {
                one = direct(colours, reliefs, heights, linear_repeat, layers_, chart_var.anchor, chart_var.uv, chart_var.dx, chart_var.dy, number_var, cell.plain, is_loose);
            }
#endif
            one.n = float3(chart_var.along.x * one.n.x - chart_var.along.y * one.n.y, chart_var.along.y * one.n.x + chart_var.along.x * one.n.y, one.n.z);
            raw = one.base;
#if defined(NEMI_LAND_LOOK)
            {
                Look look = looks.all_[slot];
                S10_Origins from = S10_Origins{looks.origins[4 * slot], looks.origins[4 * slot + 1], looks.origins[4 * slot + 2], looks.origins[4 * slot + 3]};
                one.base = refine_albedo_from(from, one.base, p, dx, dy, look.metric, look.detail, look.keys);
            }
#endif
        }
        if (far > 0.0f) {
            float4 paint = colours.sample(linear_repeat, float2(0.5f), uint(layers_.x), level(materials.params.y));
            float4 relief = reliefs.sample(linear_repeat, float2(0.5f), uint(layers_.y), level(materials.params.z));
            float height = heights.sample(linear_repeat, float2(0.5f), uint(layers_.z), level(materials.params.w)).x;
            raw = mix(raw, paint.xyz, far);
            one = mixed(one, S5_Surface{paint.xyz, float3(0.0f, 0.0f, 1.0f), paint.w, relief.w, height}, far);
        }
        if (i == 0) {
            s = one;
        } else {
            s = mixed(s, one, share_by_height(cell.share, s.height, one.height, materials.params.x));
        }
    }
#if NEMI_LAND_GRAINS >= 1
    {
        if (hit.hit && hit.grain_hit) {
            int number_var = int(select(cell.base, cell.top, cell.share >= 1.0f));
            Look look = looks.all_[number_var];
            S6_Grain grain = grains.all_[number_var];
            s.base = coloured(s.base, raw, hit, look.metric, look.detail, uint4(grain.keys.x, look.keys.yzw), grain.pigment);
        }
    }
#endif
    float3 flat = g;
#if NEMI_LAND_GRAINS == 3
    {
        if (hit.hit) {
            flat = hit.normal;
        }
    }
#endif
    float3 along = float3(1.0f, 0.0f, 0.0f) - flat * flat.x;
    if (dot(along, along) < 1e-8f) {
        along = float3(0.0f, 0.0f, 1.0f) - flat * flat.z;
    }
    along = normalize(along);
    float3 across = normalize(cross(along, flat));
    float3 n = way_or_up(along * s.n.x + across * s.n.y + flat * max(s.n.z, 0.001f));
#if NEMI_LAND_GRAINS >= 1
    {
        if (hit.hit && hit.grain_hit) {
            n = rotate_normal(n, flat, hit.normal);
        }
    }
#endif
    float rough = clamp(s.rough, 0.045f, 1.0f);
    float3 base = max(s.base, float3(0.0f));
    Drawn drawn = Drawn{
#if !defined(NEMI_LAND_CENTRE)
float4(0.0f),
#endif

#if defined(NEMI_LAND_TILE)
float4(0.0f),
#endif

#if defined(NEMI_LAND_TRACE)
hit.depth,
#endif
};
#if !defined(NEMI_LAND_CENTRE)
    {
#if NEMI_LAND_CAPTURE == 1
        {
            drawn.shown = float4(base, 0.0f);
        }
#else
        {
#if NEMI_LAND_CAPTURE == 2
            {
                drawn.shown = float4(n, rough);
            }
#else
            {
                float2 pixel = corner.position.xy;
#if defined(NEMI_LAND_TILE)
                {
                    pixel = tile.screen.xy + pixel * tile.screen.z;
                }
#endif
                float3 way = way_or_up(frame.sun.xyz);
                float3 to_eye = frame.eye.xyz - hit.position;
                float3 eye = way_or_up(to_eye);
                float open = clamp(s.open, 0.0f, 1.0f);
                float lit = float(1.0f);
                S13_SunPlace in_sun = sun_place(frame, hit.position, flat, false);
                if (dot(flat, way) > 0.0f) {
                    lit = sun_light(frame, sun_map, in_sun, pixel, 0.0f, false);
                }
                float3 sun = decode(frame.sun_colour.xyz) * frame.sun.w;
                float3 around = mix(decode(frame.ground.xyz), decode(frame.sky.xyz), n.y * 0.5f + 0.5f);
                float3 more = float3(0.0f);
#if defined(NEMI_LAND_LAMPS)
                {
                    S3_Lit near = material_light_buf11(lamps, light_map, light_sampler, place, n, eye, rough, open);
                    around = around * near.open;
                    lit = lit * cloud_shade_buf0(lamps, place);
                    more = base * near.diffuse + (0.04f + 0.15f * (1.0f - rough)) * near.shine;
                }
#endif
                float3 c = ground_light_material_light(base, n, way, eye, sun, around, lit, rough, open) + more;
                drawn.shown = float4(encode(tone(fogged(c, decode(frame.fog.xyz), frame.fog.w, length(to_eye)), frame.sky.w > 0.5f)), 1.0f);
            }
#endif
        }
#endif
    }
#endif
#if defined(NEMI_LAND_TILE)
    {
        drawn.about = float4(hit.depth, tile.owner.xyw);
#if NEMI_LAND_GRAINS >= 1
        {
            drawn.about.w = select(1.0f, 2.0f, may_be);
#if defined(NEMI_LAND_CANDIDATE)
            {
                drawn.about.w = select(0.0f, 1.0f, hit.hit);
            }
#endif
        }
#endif
    }
#endif
    return drawn;
}

)");

} // namespace whole

namespace plain {

inline constexpr const char* kVertex = R"(
struct Grid {
    mat4x4 view_projection;
    ivec4 level;
    vec4 atlas;
    vec4 parent;
    vec4 options;
    ivec4 mask;
};

struct Tile {
    vec4 crop;
    vec4 screen;
    vec4 owner;
};

struct Corner {
    vec4 position;
    vec3 place;
    vec3 old;
};

layout(std140) uniform U0 { Grid u0; };

#if defined(NEMI_LAND_TILE)
layout(std140) uniform U7 { Tile u7; };
#endif

#if !defined(NEMI_LAND_SEAM)
uniform highp sampler2DArray tex41;
#endif

layout(location = 0) in vec4 _p2vs_location0;
#if defined(NEMI_LAND_SEAM)
layout(location = 1) in vec2 _p2vs_location1;
#else
#define _p2vs_location1 vec2(0.0)
#endif
smooth out vec3 _vs2fs_location0;
#if NEMI_LAND_GRAINS == 3
smooth out vec3 _vs2fs_location1;
#else
vec3 _vs2fs_location1;
#endif

#if !defined(NEMI_LAND_SEAM)
float height_at(highp sampler2DArray heights_1, ivec2 p_1, ivec2 base_1, int layer_1, int side_1) {
    ivec2 _e5 = (p_1 + base_1);
    ivec2 _e6 = ivec2(side_1);
    vec4 _e9 = texelFetch(heights_1, ivec3((_e5 - _e6 * (_e5 / _e6)), layer_1), 0);
    return _e9.x;
}
#endif

void main() {
    vec4 at_1 = _p2vs_location0;
    vec2 height_1 = _p2vs_location1;
    vec3 place_1 = vec3(0.0);
    vec3 old_1 = vec3(0.0);
    float h_1 = 0.0;
    float part_var_1 = 0.0;
    vec4 position_1 = vec4(0.0);
    Grid grid_1 = u0;
#if defined(NEMI_LAND_SEAM)
    {
        vec2 xz_1 = (vec2(vec2((((ivec2(ivec2(at_1.xy)) * 65536) + ivec2(ivec2(at_1.zw))) - grid_1.level.xy))) * 0.01);
        place_1 = vec3(xz_1.x, (height_1.x - grid_1.options.x), xz_1.y);
    }
#else
    {
        ivec2 p_1 = ivec2(ivec2(at_1.xy));
        int side_1 = int(grid_1.atlas.z);
        int layer_1 = grid_1.level.w;
        float _e49 = height_at(tex41, p_1, ivec2(ivec2(grid_1.atlas.xy)), layer_1, side_1);
        h_1 = _e49;
        float edge_1 = float(min(min(p_1.x, p_1.y), min(((side_1 - 1) - p_1.x), ((side_1 - 1) - p_1.y))));
        if (((grid_1.atlas.w > 0.0) && (edge_1 < grid_1.atlas.w))) {
            part_var_1 = (1.0 - smoothstep(0.0, grid_1.atlas.w, edge_1));
            if ((grid_1.mask.x > 0)) {
                ivec2 _e89 = (grid_1.mask.yz + (p_1 * grid_1.level.z));
                ivec2 _e92 = ivec2(grid_1.mask.x);
                ivec2 phase_1 = (_e89 - _e92 * (_e89 / _e92));
                int distance_1 = min(min(phase_1.x, phase_1.y), min((grid_1.mask.x - phase_1.x), (grid_1.mask.x - phase_1.y)));
                float _e107 = part_var_1;
                part_var_1 = (_e107 * smoothstep(0.0, (float(grid_1.level.z) * grid_1.atlas.w), float(distance_1)));
            }
            ivec2 q_1 = (p_1 + ivec2(ivec2(grid_1.parent.xy)));
            ivec2 _e124 = ivec2(2);
            ivec2 odd_1 = (q_1 - _e124 * (q_1 / _e124));
            ivec2 base_1 = ivec2(ivec2(grid_1.parent.zw));
            vec2 f_1 = (vec2(vec2(odd_1)) * 0.5);
            float _e140 = height_at(tex41, (q_1 / ivec2(2)), base_1, (layer_1 + 1), side_1);
            float _e151 = height_at(tex41, ((q_1 / ivec2(2)) + ivec2(1, 0)), base_1, (layer_1 + 1), side_1);
            float _e162 = height_at(tex41, ((q_1 / ivec2(2)) + ivec2(1, 1)), base_1, (layer_1 + 1), side_1);
            float _e173 = height_at(tex41, ((q_1 / ivec2(2)) + ivec2(0, 1)), base_1, (layer_1 + 1), side_1);
            float coarse_1 = ((f_1.x >= f_1.y) ? ((_e140 + ((_e151 - _e140) * f_1.x)) + ((_e162 - _e151) * f_1.y)) : ((_e140 + ((_e173 - _e140) * f_1.y)) + ((_e162 - _e173) * f_1.x)));
            float _e194 = part_var_1;
            if (((_e194 > 0.0) && ((odd_1.x != 0) || (odd_1.y != 0)))) {
                float _e205 = h_1;
                float _e206 = h_1;
                float _e208 = part_var_1;
                float _e211 = h_1;
                float _e213 = h_1;
                h_1 = clamp((_e205 + ((coarse_1 - _e206) * _e208)), min(_e211, coarse_1), max(_e213, coarse_1));
            }
        }
        vec2 xz_2 = (vec2(vec2((grid_1.level.xy + (p_1 * grid_1.level.z)))) * 0.01);
        float _e227 = h_1;
        place_1 = vec3(xz_2.x, (_e227 - grid_1.options.x), xz_2.y);
#if NEMI_LAND_GRAINS == 3
        {
            float _e237 = place_1.y;
            old_1 = vec3(vec2(vec2(p_1)), _e237);
            if ((((grid_1.level.w == 0) && (grid_1.mask.w > 0)) && (grid_1.atlas.w == 0.0))) {
                float _e261 = height_at(tex41, p_1, ivec2(ivec2(grid_1.atlas.xy)), grid_1.mask.w, side_1);
                old_1.z = (_e261 - grid_1.options.x);
            }
        }
#endif
    }
#endif
    vec3 _e266 = place_1;
    position_1 = (grid_1.view_projection * vec4(_e266, 1.0));
#if defined(NEMI_LAND_TILE)
    {
        vec4 _e272 = position_1;
        float _e278 = position_1.w;
        vec4 _e283 = position_1;
        position_1 = vec4(((_e272.xy * u7.crop.xy) + (_e278 * u7.crop.zw)), _e283.zw);
    }
#endif
    vec4 _e286 = position_1;
    vec3 _e287 = place_1;
    vec3 _e288 = old_1;
    Corner _tmp_return = Corner(_e286, _e287, _e288);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.place;
    _vs2fs_location1 = _tmp_return.old;
    return;
}

)";

inline constexpr const char* kFragment = R"(
struct Grid {
    mat4x4 view_projection;
    ivec4 level;
    vec4 atlas;
    vec4 parent;
    vec4 options;
    ivec4 mask;
};

struct Corner {
    vec4 position;
    vec3 place;
    vec3 old;
};

layout(std140) uniform U0 { Grid u0; };

smooth in vec3 _vs2fs_location0;
#if NEMI_LAND_GRAINS == 3
smooth in vec3 _vs2fs_location1;
#else
#define _vs2fs_location1 vec3(0.0)
#endif
#if !defined(NEMI_LAND_CENTRE)
layout(location = 0) out vec4 _fs2p_location0;
#endif

void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    vec3 n_1 = vec3(0.0);
    vec3 _e2 = dFdx(corner_1.place);
    vec3 _e4 = dFdy(corner_1.place);
    n_1 = normalize(cross(_e2, _e4));
    float _e9 = n_1.y;
    if ((_e9 < 0.0)) {
        vec3 _e12 = n_1;
        n_1 = -(_e12);
    }
    vec4 _e16 = u0.options;
    vec3 _e18 = n_1;
#if !defined(NEMI_LAND_CENTRE)
    _fs2p_location0 = vec4((_e16.yzw * (0.28 + (0.72 * max(0.0, dot(_e18, vec3(0.44666252, 0.8436959, 0.29777503)))))), 1.0);
#endif
    return;
}

)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Grid {
    float4x4 view_projection;
    int4 level_;
    float4 atlas;
    float4 parent;
    float4 options;
    int4 mask;
};

struct Tile {
    float4 crop;
    float4 screen;
    float4 owner;
};

struct Corner {
    float4 position [[position]];
    float3 place [[user(locn0)]];
#if NEMI_LAND_GRAINS == 3
    float3 old [[user(locn1)]];
#endif
};

inline __attribute__((always_inline)) float height_at(texture2d_array<float> heights, int2 p, int2 base, int layer, int side) {
    return heights.read(uint2((p + base) % side), uint(layer)).x;
}

struct land_vertex_in {
    float4 at [[attribute(0)]];
#if defined(NEMI_LAND_SEAM)
    float2 height [[attribute(1)]];
#endif
};

vertex Corner vs_main(land_vertex_in in_ [[stage_in]], constant Grid& grid [[buffer(1)]]
#if defined(NEMI_LAND_TILE)
    , constant Tile& tile [[buffer(8)]]
#endif
#if !defined(NEMI_LAND_SEAM)
    , texture2d_array<float> grid_heights [[texture(41)]]
#endif
    ) {
    float4 at = in_.at;
#if defined(NEMI_LAND_SEAM)
    float2 height = in_.height;
#else
    float2 height = float2(0.0);
#endif
    float3 place = float3(0.0f);
    float3 old = float3(0.0f);
#if defined(NEMI_LAND_SEAM)
    {
        float2 xz = float2(float2(int2(int2(at.xy)) * 65536 + int2(int2(at.zw)) - grid.level_.xy)) * 0.01f;
        place = float3(xz.x, height.x - grid.options.x, xz.y);
    }
#else
    {
        int2 p = int2(int2(at.xy));
        int side = int(grid.atlas.z);
        int layer = grid.level_.w;
        float h = height_at(grid_heights, p, int2(int2(grid.atlas.xy)), layer, side);
        float edge = float(min(min(p.x, p.y), min(side - 1 - p.x, side - 1 - p.y)));
        if ((grid.atlas.w > 0.0f) && (edge < grid.atlas.w)) {
            float part_var = 1.0f - smoothstep(0.0f, grid.atlas.w, edge);
            if (grid.mask.x > 0) {
                int2 phase = (grid.mask.yz + p * grid.level_.z) % grid.mask.x;
                int distance_ = min(min(phase.x, phase.y), min(grid.mask.x - phase.x, grid.mask.x - phase.y));
                part_var = part_var * smoothstep(0.0f, float(grid.level_.z) * grid.atlas.w, float(distance_));
            }
            int2 q = p + int2(int2(grid.parent.xy));
            int2 odd = q % 2;
            int2 base = int2(int2(grid.parent.zw));
            float2 f = float2(float2(odd)) * 0.5f;
            float a = height_at(grid_heights, q / 2, base, layer + 1, side);
            float b = height_at(grid_heights, q / 2 + int2(1, 0), base, layer + 1, side);
            float c = height_at(grid_heights, q / 2 + int2(1, 1), base, layer + 1, side);
            float d = height_at(grid_heights, q / 2 + int2(0, 1), base, layer + 1, side);
            float coarse = select(a + (d - a) * f.y + (c - d) * f.x, a + (b - a) * f.x + (c - b) * f.y, f.x >= f.y);
            if ((part_var > 0.0f) && ((odd.x != 0) || (odd.y != 0))) {
                h = clamp(h + (coarse - h) * part_var, min(h, coarse), max(h, coarse));
            }
        }
        float2 xz = float2(float2(grid.level_.xy + p * grid.level_.z)) * 0.01f;
        place = float3(xz.x, h - grid.options.x, xz.y);
#if NEMI_LAND_GRAINS == 3
        {
            old = float3(float2(float2(p)), place.y);
            if (((grid.level_.w == 0) && (grid.mask.w > 0)) && (grid.atlas.w == 0.0f)) {
                old.z = height_at(grid_heights, p, int2(int2(grid.atlas.xy)), grid.mask.w, side) - grid.options.x;
            }
        }
#endif
    }
#endif
    float4 position = grid.view_projection * float4(place, 1.0f);
#if defined(NEMI_LAND_TILE)
    {
        position = float4(position.xy * tile.crop.xy + position.w * tile.crop.zw, position.zw);
    }
#endif
    return Corner{position, place,
#if NEMI_LAND_GRAINS == 3
old,
#endif
};
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Grid& grid [[buffer(1)]]) {
    float3 n = normalize(cross(dfdx(corner.place), dfdy(corner.place)));
    if (n.y < 0.0f) {
        n = -n;
    }
    return float4(grid.options.yzw * (0.28f + 0.72f * max(0.0f, dot(n, normalize(float3(0.45f, 0.85f, 0.3f))))), 1.0f);
}

)");

} // namespace plain

namespace depth {

inline constexpr const char* kVertex = R"(
struct Grid {
    mat4x4 view_projection;
    ivec4 level;
    vec4 atlas;
    vec4 parent;
    vec4 options;
    ivec4 mask;
};

struct Tile {
    vec4 crop;
    vec4 screen;
    vec4 owner;
};

struct Corner {
    vec4 position;
    vec3 place;
    vec3 old;
};

layout(std140) uniform U0 { Grid u0; };

#if defined(NEMI_LAND_TILE)
layout(std140) uniform U7 { Tile u7; };
#endif

#if !defined(NEMI_LAND_SEAM)
uniform highp sampler2DArray tex41;
#endif

layout(location = 0) in vec4 _p2vs_location0;
#if defined(NEMI_LAND_SEAM)
layout(location = 1) in vec2 _p2vs_location1;
#else
#define _p2vs_location1 vec2(0.0)
#endif
smooth out vec3 _vs2fs_location0;
#if NEMI_LAND_GRAINS == 3
smooth out vec3 _vs2fs_location1;
#else
vec3 _vs2fs_location1;
#endif

#if !defined(NEMI_LAND_SEAM)
float height_at(highp sampler2DArray heights_1, ivec2 p_1, ivec2 base_1, int layer_1, int side_1) {
    ivec2 _e5 = (p_1 + base_1);
    ivec2 _e6 = ivec2(side_1);
    vec4 _e9 = texelFetch(heights_1, ivec3((_e5 - _e6 * (_e5 / _e6)), layer_1), 0);
    return _e9.x;
}
#endif

void main() {
    vec4 at_1 = _p2vs_location0;
    vec2 height_1 = _p2vs_location1;
    vec3 place_1 = vec3(0.0);
    vec3 old_1 = vec3(0.0);
    float h_1 = 0.0;
    float part_var_1 = 0.0;
    vec4 position_1 = vec4(0.0);
    Grid grid_1 = u0;
#if defined(NEMI_LAND_SEAM)
    {
        vec2 xz_1 = (vec2(vec2((((ivec2(ivec2(at_1.xy)) * 65536) + ivec2(ivec2(at_1.zw))) - grid_1.level.xy))) * 0.01);
        place_1 = vec3(xz_1.x, (height_1.x - grid_1.options.x), xz_1.y);
    }
#else
    {
        ivec2 p_1 = ivec2(ivec2(at_1.xy));
        int side_1 = int(grid_1.atlas.z);
        int layer_1 = grid_1.level.w;
        float _e49 = height_at(tex41, p_1, ivec2(ivec2(grid_1.atlas.xy)), layer_1, side_1);
        h_1 = _e49;
        float edge_1 = float(min(min(p_1.x, p_1.y), min(((side_1 - 1) - p_1.x), ((side_1 - 1) - p_1.y))));
        if (((grid_1.atlas.w > 0.0) && (edge_1 < grid_1.atlas.w))) {
            part_var_1 = (1.0 - smoothstep(0.0, grid_1.atlas.w, edge_1));
            if ((grid_1.mask.x > 0)) {
                ivec2 _e89 = (grid_1.mask.yz + (p_1 * grid_1.level.z));
                ivec2 _e92 = ivec2(grid_1.mask.x);
                ivec2 phase_1 = (_e89 - _e92 * (_e89 / _e92));
                int distance_1 = min(min(phase_1.x, phase_1.y), min((grid_1.mask.x - phase_1.x), (grid_1.mask.x - phase_1.y)));
                float _e107 = part_var_1;
                part_var_1 = (_e107 * smoothstep(0.0, (float(grid_1.level.z) * grid_1.atlas.w), float(distance_1)));
            }
            ivec2 q_1 = (p_1 + ivec2(ivec2(grid_1.parent.xy)));
            ivec2 _e124 = ivec2(2);
            ivec2 odd_1 = (q_1 - _e124 * (q_1 / _e124));
            ivec2 base_1 = ivec2(ivec2(grid_1.parent.zw));
            vec2 f_1 = (vec2(vec2(odd_1)) * 0.5);
            float _e140 = height_at(tex41, (q_1 / ivec2(2)), base_1, (layer_1 + 1), side_1);
            float _e151 = height_at(tex41, ((q_1 / ivec2(2)) + ivec2(1, 0)), base_1, (layer_1 + 1), side_1);
            float _e162 = height_at(tex41, ((q_1 / ivec2(2)) + ivec2(1, 1)), base_1, (layer_1 + 1), side_1);
            float _e173 = height_at(tex41, ((q_1 / ivec2(2)) + ivec2(0, 1)), base_1, (layer_1 + 1), side_1);
            float coarse_1 = ((f_1.x >= f_1.y) ? ((_e140 + ((_e151 - _e140) * f_1.x)) + ((_e162 - _e151) * f_1.y)) : ((_e140 + ((_e173 - _e140) * f_1.y)) + ((_e162 - _e173) * f_1.x)));
            float _e194 = part_var_1;
            if (((_e194 > 0.0) && ((odd_1.x != 0) || (odd_1.y != 0)))) {
                float _e205 = h_1;
                float _e206 = h_1;
                float _e208 = part_var_1;
                float _e211 = h_1;
                float _e213 = h_1;
                h_1 = clamp((_e205 + ((coarse_1 - _e206) * _e208)), min(_e211, coarse_1), max(_e213, coarse_1));
            }
        }
        vec2 xz_2 = (vec2(vec2((grid_1.level.xy + (p_1 * grid_1.level.z)))) * 0.01);
        float _e227 = h_1;
        place_1 = vec3(xz_2.x, (_e227 - grid_1.options.x), xz_2.y);
#if NEMI_LAND_GRAINS == 3
        {
            float _e237 = place_1.y;
            old_1 = vec3(vec2(vec2(p_1)), _e237);
            if ((((grid_1.level.w == 0) && (grid_1.mask.w > 0)) && (grid_1.atlas.w == 0.0))) {
                float _e261 = height_at(tex41, p_1, ivec2(ivec2(grid_1.atlas.xy)), grid_1.mask.w, side_1);
                old_1.z = (_e261 - grid_1.options.x);
            }
        }
#endif
    }
#endif
    vec3 _e266 = place_1;
    position_1 = (grid_1.view_projection * vec4(_e266, 1.0));
#if defined(NEMI_LAND_TILE)
    {
        vec4 _e272 = position_1;
        float _e278 = position_1.w;
        vec4 _e283 = position_1;
        position_1 = vec4(((_e272.xy * u7.crop.xy) + (_e278 * u7.crop.zw)), _e283.zw);
    }
#endif
    vec4 _e286 = position_1;
    vec3 _e287 = place_1;
    vec3 _e288 = old_1;
    Corner _tmp_return = Corner(_e286, _e287, _e288);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.place;
    _vs2fs_location1 = _tmp_return.old;
    return;
}

)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    vec3 place;
    vec3 old;
};

smooth in vec3 _vs2fs_location0;
#if NEMI_LAND_GRAINS == 3
smooth in vec3 _vs2fs_location1;
#else
#define _vs2fs_location1 vec3(0.0)
#endif

void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    return;
}

)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Grid {
    float4x4 view_projection;
    int4 level_;
    float4 atlas;
    float4 parent;
    float4 options;
    int4 mask;
};

struct Tile {
    float4 crop;
    float4 screen;
    float4 owner;
};

struct Corner {
    float4 position [[position]];
    float3 place [[user(locn0)]];
#if NEMI_LAND_GRAINS == 3
    float3 old [[user(locn1)]];
#endif
};

inline __attribute__((always_inline)) float height_at(texture2d_array<float> heights, int2 p, int2 base, int layer, int side) {
    return heights.read(uint2((p + base) % side), uint(layer)).x;
}

struct land_vertex_in {
    float4 at [[attribute(0)]];
#if defined(NEMI_LAND_SEAM)
    float2 height [[attribute(1)]];
#endif
};

vertex Corner vs_main(land_vertex_in in_ [[stage_in]], constant Grid& grid [[buffer(1)]]
#if defined(NEMI_LAND_TILE)
    , constant Tile& tile [[buffer(8)]]
#endif
#if !defined(NEMI_LAND_SEAM)
    , texture2d_array<float> grid_heights [[texture(41)]]
#endif
    ) {
    float4 at = in_.at;
#if defined(NEMI_LAND_SEAM)
    float2 height = in_.height;
#else
    float2 height = float2(0.0);
#endif
    float3 place = float3(0.0f);
    float3 old = float3(0.0f);
#if defined(NEMI_LAND_SEAM)
    {
        float2 xz = float2(float2(int2(int2(at.xy)) * 65536 + int2(int2(at.zw)) - grid.level_.xy)) * 0.01f;
        place = float3(xz.x, height.x - grid.options.x, xz.y);
    }
#else
    {
        int2 p = int2(int2(at.xy));
        int side = int(grid.atlas.z);
        int layer = grid.level_.w;
        float h = height_at(grid_heights, p, int2(int2(grid.atlas.xy)), layer, side);
        float edge = float(min(min(p.x, p.y), min(side - 1 - p.x, side - 1 - p.y)));
        if ((grid.atlas.w > 0.0f) && (edge < grid.atlas.w)) {
            float part_var = 1.0f - smoothstep(0.0f, grid.atlas.w, edge);
            if (grid.mask.x > 0) {
                int2 phase = (grid.mask.yz + p * grid.level_.z) % grid.mask.x;
                int distance_ = min(min(phase.x, phase.y), min(grid.mask.x - phase.x, grid.mask.x - phase.y));
                part_var = part_var * smoothstep(0.0f, float(grid.level_.z) * grid.atlas.w, float(distance_));
            }
            int2 q = p + int2(int2(grid.parent.xy));
            int2 odd = q % 2;
            int2 base = int2(int2(grid.parent.zw));
            float2 f = float2(float2(odd)) * 0.5f;
            float a = height_at(grid_heights, q / 2, base, layer + 1, side);
            float b = height_at(grid_heights, q / 2 + int2(1, 0), base, layer + 1, side);
            float c = height_at(grid_heights, q / 2 + int2(1, 1), base, layer + 1, side);
            float d = height_at(grid_heights, q / 2 + int2(0, 1), base, layer + 1, side);
            float coarse = select(a + (d - a) * f.y + (c - d) * f.x, a + (b - a) * f.x + (c - b) * f.y, f.x >= f.y);
            if ((part_var > 0.0f) && ((odd.x != 0) || (odd.y != 0))) {
                h = clamp(h + (coarse - h) * part_var, min(h, coarse), max(h, coarse));
            }
        }
        float2 xz = float2(float2(grid.level_.xy + p * grid.level_.z)) * 0.01f;
        place = float3(xz.x, h - grid.options.x, xz.y);
#if NEMI_LAND_GRAINS == 3
        {
            old = float3(float2(float2(p)), place.y);
            if (((grid.level_.w == 0) && (grid.mask.w > 0)) && (grid.atlas.w == 0.0f)) {
                old.z = height_at(grid_heights, p, int2(int2(grid.atlas.xy)), grid.mask.w, side) - grid.options.x;
            }
        }
#endif
    }
#endif
    float4 position = grid.view_projection * float4(place, 1.0f);
#if defined(NEMI_LAND_TILE)
    {
        position = float4(position.xy * tile.crop.xy + position.w * tile.crop.zw, position.zw);
    }
#endif
    return Corner{position, place,
#if NEMI_LAND_GRAINS == 3
old,
#endif
};
}

fragment void fs_main(Corner corner [[stage_in]]) {
}

)");

} // namespace depth

namespace pages {

inline constexpr const char* kVertex = R"(
struct Grid {
    mat4x4 view_projection;
    ivec4 level;
    vec4 atlas;
    vec4 parent;
    vec4 options;
    ivec4 mask;
};

struct Tile {
    vec4 crop;
    vec4 screen;
    vec4 owner;
};

struct Corner {
    vec4 position;
    vec3 place;
    vec3 old;
};

layout(std140) uniform U0 { Grid u0; };

#if defined(NEMI_LAND_TILE)
layout(std140) uniform U7 { Tile u7; };
#endif

#if !defined(NEMI_LAND_SEAM)
uniform highp sampler2DArray tex41;
#endif

layout(location = 0) in vec4 _p2vs_location0;
#if defined(NEMI_LAND_SEAM)
layout(location = 1) in vec2 _p2vs_location1;
#else
#define _p2vs_location1 vec2(0.0)
#endif
smooth out vec3 _vs2fs_location0;
#if NEMI_LAND_GRAINS == 3
smooth out vec3 _vs2fs_location1;
#else
vec3 _vs2fs_location1;
#endif

#if !defined(NEMI_LAND_SEAM)
float height_at(highp sampler2DArray heights_1, ivec2 p_1, ivec2 base_1, int layer_1, int side_1) {
    ivec2 _e5 = (p_1 + base_1);
    ivec2 _e6 = ivec2(side_1);
    vec4 _e9 = texelFetch(heights_1, ivec3((_e5 - _e6 * (_e5 / _e6)), layer_1), 0);
    return _e9.x;
}
#endif

void main() {
    vec4 at_1 = _p2vs_location0;
    vec2 height_1 = _p2vs_location1;
    vec3 place_1 = vec3(0.0);
    vec3 old_1 = vec3(0.0);
    float h_1 = 0.0;
    float part_var_1 = 0.0;
    vec4 position_1 = vec4(0.0);
    Grid grid_1 = u0;
#if defined(NEMI_LAND_SEAM)
    {
        vec2 xz_1 = (vec2(vec2((((ivec2(ivec2(at_1.xy)) * 65536) + ivec2(ivec2(at_1.zw))) - grid_1.level.xy))) * 0.01);
        place_1 = vec3(xz_1.x, (height_1.x - grid_1.options.x), xz_1.y);
    }
#else
    {
        ivec2 p_1 = ivec2(ivec2(at_1.xy));
        int side_1 = int(grid_1.atlas.z);
        int layer_1 = grid_1.level.w;
        float _e49 = height_at(tex41, p_1, ivec2(ivec2(grid_1.atlas.xy)), layer_1, side_1);
        h_1 = _e49;
        float edge_1 = float(min(min(p_1.x, p_1.y), min(((side_1 - 1) - p_1.x), ((side_1 - 1) - p_1.y))));
        if (((grid_1.atlas.w > 0.0) && (edge_1 < grid_1.atlas.w))) {
            part_var_1 = (1.0 - smoothstep(0.0, grid_1.atlas.w, edge_1));
            if ((grid_1.mask.x > 0)) {
                ivec2 _e89 = (grid_1.mask.yz + (p_1 * grid_1.level.z));
                ivec2 _e92 = ivec2(grid_1.mask.x);
                ivec2 phase_1 = (_e89 - _e92 * (_e89 / _e92));
                int distance_1 = min(min(phase_1.x, phase_1.y), min((grid_1.mask.x - phase_1.x), (grid_1.mask.x - phase_1.y)));
                float _e107 = part_var_1;
                part_var_1 = (_e107 * smoothstep(0.0, (float(grid_1.level.z) * grid_1.atlas.w), float(distance_1)));
            }
            ivec2 q_1 = (p_1 + ivec2(ivec2(grid_1.parent.xy)));
            ivec2 _e124 = ivec2(2);
            ivec2 odd_1 = (q_1 - _e124 * (q_1 / _e124));
            ivec2 base_1 = ivec2(ivec2(grid_1.parent.zw));
            vec2 f_1 = (vec2(vec2(odd_1)) * 0.5);
            float _e140 = height_at(tex41, (q_1 / ivec2(2)), base_1, (layer_1 + 1), side_1);
            float _e151 = height_at(tex41, ((q_1 / ivec2(2)) + ivec2(1, 0)), base_1, (layer_1 + 1), side_1);
            float _e162 = height_at(tex41, ((q_1 / ivec2(2)) + ivec2(1, 1)), base_1, (layer_1 + 1), side_1);
            float _e173 = height_at(tex41, ((q_1 / ivec2(2)) + ivec2(0, 1)), base_1, (layer_1 + 1), side_1);
            float coarse_1 = ((f_1.x >= f_1.y) ? ((_e140 + ((_e151 - _e140) * f_1.x)) + ((_e162 - _e151) * f_1.y)) : ((_e140 + ((_e173 - _e140) * f_1.y)) + ((_e162 - _e173) * f_1.x)));
            float _e194 = part_var_1;
            if (((_e194 > 0.0) && ((odd_1.x != 0) || (odd_1.y != 0)))) {
                float _e205 = h_1;
                float _e206 = h_1;
                float _e208 = part_var_1;
                float _e211 = h_1;
                float _e213 = h_1;
                h_1 = clamp((_e205 + ((coarse_1 - _e206) * _e208)), min(_e211, coarse_1), max(_e213, coarse_1));
            }
        }
        vec2 xz_2 = (vec2(vec2((grid_1.level.xy + (p_1 * grid_1.level.z)))) * 0.01);
        float _e227 = h_1;
        place_1 = vec3(xz_2.x, (_e227 - grid_1.options.x), xz_2.y);
#if NEMI_LAND_GRAINS == 3
        {
            float _e237 = place_1.y;
            old_1 = vec3(vec2(vec2(p_1)), _e237);
            if ((((grid_1.level.w == 0) && (grid_1.mask.w > 0)) && (grid_1.atlas.w == 0.0))) {
                float _e261 = height_at(tex41, p_1, ivec2(ivec2(grid_1.atlas.xy)), grid_1.mask.w, side_1);
                old_1.z = (_e261 - grid_1.options.x);
            }
        }
#endif
    }
#endif
    vec3 _e266 = place_1;
    position_1 = (grid_1.view_projection * vec4(_e266, 1.0));
#if defined(NEMI_LAND_TILE)
    {
        vec4 _e272 = position_1;
        float _e278 = position_1.w;
        vec4 _e283 = position_1;
        position_1 = vec4(((_e272.xy * u7.crop.xy) + (_e278 * u7.crop.zw)), _e283.zw);
    }
#endif
    vec4 _e286 = position_1;
    vec3 _e287 = place_1;
    vec3 _e288 = old_1;
    Corner _tmp_return = Corner(_e286, _e287, _e288);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.place;
    _vs2fs_location1 = _tmp_return.old;
    return;
}

)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    vec3 place;
    vec3 old;
};

struct S4_Cell {
    uint base;
    uint top;
    float share;
    uint turn;
    uint scale;
    bool plain;
};

struct S5_Tap {
    vec2 uv;
    vec2 dx;
    vec2 dy;
    float weight;
    int turn;
};

struct Chart {
    vec2 uv;
    vec2 dx;
    vec2 dy;
    ivec2 anchor;
    vec2 along;
};

struct S7_Site {
    vec2 uv;
    int turn;
};

struct S7_Tiles {
    vec2 uv0_;
    vec2 uv1_;
    vec2 uv2_;
    ivec3 turn;
    vec3 weight;
    float gain;
};

struct Materials {
    vec4 palette[32];
    ivec4 control;
    ivec4 origin;
    uvec4 flags;
    vec4 params;
};

struct Pages {
    ivec4 layers[32];
    vec4 how[3];
    ivec4 plan[3];
    ivec4 wanted;
    vec4 scale;
};

struct FarMaps {
    ivec4 maps[24];
    ivec4 range;
};

layout(std140) uniform U2 { Materials u2; };

layout(std140) uniform U3 { Pages u3; };

#if defined(NEMI_LAND_FAR)
layout(std140) uniform U4 { FarMaps u4; };
#endif

uniform highp sampler2D tex2;

uniform highp sampler2D tex6;

#if defined(NEMI_LAND_FAR)
uniform highp sampler2D tex43;
#endif

smooth in vec3 _vs2fs_location0;
#if NEMI_LAND_GRAINS == 3
smooth in vec3 _vs2fs_location1;
#else
#define _vs2fs_location1 vec3(0.0)
#endif
#if !defined(NEMI_LAND_CENTRE)
layout(location = 0) out vec4 _fs2p_location0;
#endif

ivec2 cell_at(ivec4 control_1, ivec4 origin_1, vec2 p_1) {
    return (origin_1.xy + ivec2(ivec2(floor((((p_1 * 100.0) + vec2(vec2(origin_1.zw))) / vec2(float(control_1.w)))))));
}

bool is_near(ivec2 cell_1, ivec2 origin_1, int side_1) {
    ivec2 at_1 = (cell_1 - origin_1);
    return ((((at_1.x >= 0) && (at_1.y >= 0)) && (at_1.x < side_1)) && (at_1.y < side_1));
}

uint word_of(vec4 bytes_1) {
    ivec4 b_1 = ivec4(ivec4(floor(((clamp(bytes_1, vec4(0.0), vec4(1.0)) * 255.0) + vec4(0.5)))));
    return (((uint(b_1.x) | (uint(b_1.y) << 8u)) | (uint(b_1.z) << 16u)) | (uint(b_1.w) << 24u));
}

int divided(int a_1, int b_1) {
    if ((a_1 >= 0)) {
        return (a_1 / b_1);
    }
    return (-1 - ((-1 - a_1) / b_1));
}

ivec2 part_of(ivec2 a_1, int b_1) {
    int _e3 = divided(a_1.x, b_1);
    int _e5 = divided(a_1.y, b_1);
    return ivec2(_e3, _e5);
}

ivec2 rest_of(ivec2 a_1, int b_1) {
    ivec2 _e2 = part_of(a_1, b_1);
    return (a_1 - (_e2 * b_1));
}

uint near_word(highp sampler2D near_map_1, ivec2 cell_1, int side_1) {
    ivec2 _e3 = rest_of(cell_1, side_1);
    vec4 _e5 = texelFetch(near_map_1, _e3, 0);
    uint _e6 = word_of(_e5);
    return _e6;
}

#if defined(NEMI_LAND_FAR)
bool is_far(ivec4 map_1, ivec2 cell_1) {
    ivec2 _e3 = part_of(cell_1, map_1.z);
    ivec2 _e5 = part_of(_e3, 32);
    ivec2 page_var_1 = (_e5 - map_1.xy);
    return ((((page_var_1.x >= 0) && (page_var_1.y >= 0)) && (page_var_1.x < 4)) && (page_var_1.y < 4));
}
#endif

#if defined(NEMI_LAND_FAR)
uint far_word(highp sampler2D far_map_1, ivec4 map_1, ivec2 cell_1) {
    ivec2 _e4 = part_of(cell_1, map_1.z);
    ivec2 _e6 = part_of(_e4, 32);
    ivec2 _e8 = rest_of(_e6, 4);
    ivec2 _e12 = rest_of(_e4, 32);
    vec4 _e19 = texelFetch(far_map_1, (((_e8 * 32) + _e12) + ivec2(0, map_1.w)), 0);
    uint _e20 = word_of(_e19);
    return _e20;
}
#endif

S4_Cell cell_of(uint word_1) {
    return S4_Cell((word_1 & 31u), ((word_1 >> 5u) & 31u), (float(((word_1 >> 10u) & 255u)) / 255.0), ((word_1 >> 18u) & 15u), ((word_1 >> 22u) & 7u), (((word_1 >> 25u) & 1u) != 0u));
}

bool there_is(uint materials_1, uint slot_1) {
    return (((materials_1 >> uint(slot_1)) & 1u) != 0u);
}

uint hash(ivec2 site_1, uint seed_1) {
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

vec2 turned(vec2 p_1, int turn_1) {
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

S5_Tap tap(ivec2 anchor_1, vec2 uv_1, vec2 dx_1, vec2 dy_1, uint slot_1, bool plain_1, int i_1) {
    ivec2 ahead_1 = ivec2(ivec2(floor((uv_1 / vec2(4.0)))));
    vec2 at_1 = (uv_1 - (vec2(vec2(ahead_1)) * 4.0));
    if (plain_1) {
        return S5_Tap(at_1, dx_1, dy_1, ((i_1 == 0) ? 1.0 : 0.0), 0);
    }
    ivec2 corner_1 = ivec2((i_1 & 1), (i_1 >> 1u));
    vec2 f_1 = smoothstep(vec2(0.0), vec2(4.0), at_1);
    uint _e37 = hash(((anchor_1 + ahead_1) + corner_1), slot_1);
    int turn_1 = int((_e37 & 3u));
    vec2 off_1 = (vec2(float(((_e37 >> 8u) & 255u)), float(((_e37 >> 16u) & 255u))) / vec2(256.0));
    vec2 _e60 = turned((at_1 - (vec2(vec2(corner_1)) * 4.0)), turn_1);
    vec2 _e62 = turned(dx_1, turn_1);
    vec2 _e63 = turned(dy_1, turn_1);
    return S5_Tap((_e60 + off_1), _e62, _e63, (((corner_1.x == 0) ? (1.0 - f_1.x) : f_1.x) * ((corner_1.y == 0) ? (1.0 - f_1.y) : f_1.y)), turn_1);
}

Chart chart_of(highp sampler2D charts_1, int slot_1, S4_Cell cell_1, vec2 p_1, vec2 dx_1, vec2 dy_1) {
    int x_1 = (int(((cell_1.turn * 8u) + cell_1.scale)) * 3);
    vec4 rows_1 = texelFetch(charts_1, ivec2(x_1, slot_1), 0);
    vec4 _e21 = texelFetch(charts_1, ivec2((x_1 + 1), slot_1), 0);
    vec2 phase_1 = _e21.xy;
    vec4 tiles_var_1 = texelFetch(charts_1, ivec2((x_1 + 2), slot_1), 0);
    return Chart((phase_1 + vec2(dot(rows_1.xy, p_1), dot(rows_1.zw, p_1))), vec2(dot(rows_1.xy, dx_1), dot(rows_1.zw, dx_1)), vec2(dot(rows_1.xy, dy_1), dot(rows_1.zw, dy_1)), ((ivec2(ivec2(tiles_var_1.xy)) * 65536) + ivec2(ivec2(tiles_var_1.zw))), normalize(rows_1.xy));
}

bool is_small(float x_1) {
    return (abs(x_1) <= 100000000.0);
}

bool are_small(vec2 v_1) {
    bool local_1 = false;
    bool _e2 = is_small(v_1.x);
    if (_e2) {
        bool _e6 = is_small(v_1.y);
        local_1 = _e6;
    } else {
        local_1 = false;
    }
    bool _e8 = local_1;
    return _e8;
}

float level_of(S5_Tap t_1, vec2 texels_1, float bias_1) {
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool _e4 = are_small(t_1.dx);
    if (!(!(_e4))) {
        bool _e10 = are_small(t_1.dy);
        local_1 = !(_e10);
    } else {
        local_1 = true;
    }
    bool _e13 = local_1;
    if (!(_e13)) {
        bool _e17 = are_small(texels_1);
        local_2 = !(_e17);
    } else {
        local_2 = true;
    }
    bool _e20 = local_2;
    if (!(_e20)) {
        bool _e24 = is_small(bias_1);
        local_3 = !(_e24);
    } else {
        local_3 = true;
    }
    bool _e27 = local_3;
    if (_e27) {
        return 0.0;
    }
    vec2 all_1 = max(texels_1, vec2(1.0));
    return max(0.0, (log2(max(max(length((t_1.dx * all_1)), length((t_1.dy * all_1))), 1.0)) + bias_1));
}

S7_Site site_uv(ivec2 origin_1, ivec2 site_1, vec2 uv_1, uint seed_1) {
    uint _e5 = hash((origin_1 + site_1), seed_1);
    int turn_1 = int((_e5 >> 30u));
    vec2 middle_1 = vec2(((float(site_1.x) + (0.5 * float(site_1.y))) / 1.75), (0.5 * float(site_1.y)));
    vec2 _e24 = turned((uv_1 - middle_1), turn_1);
    return S7_Site((_e24 + (vec2(float((_e5 & 32767u)), float(((_e5 >> 15u) & 32767u))) / vec2(32768.0))), turn_1);
}

S7_Tiles loose(ivec2 anchor_1, vec2 uv_1, vec2 dx_1, vec2 dy_1, uint slot_1) {
    ivec2 origin_1 = ivec2(((7 * anchor_1.x) - (4 * anchor_1.y)), (8 * anchor_1.y));
    float footprint_1 = max(length(dx_1), length(dy_1));
    uint seed_1 = (slot_1 ^ 1540483477u);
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
    S7_Site _e78 = site_uv(origin_1, corner_1, uv_1, seed_1);
    S7_Site _e82 = site_uv(origin_1, (corner_1 + ivec2(one_1, 0)), uv_1, seed_1);
    S7_Site _e86 = site_uv(origin_1, (corner_1 + ivec2(0, one_1)), uv_1, seed_1);
    return S7_Tiles(_e78.uv, _e82.uv, _e86.uv, ivec3(_e78.turn, _e82.turn, _e86.turn), weight_1, mix(gain_1, 1.0, smoothstep(0.03125, 0.125, footprint_1)));
}

S5_Tap loose_tap(S7_Tiles t_1, vec2 dx_1, vec2 dy_1, int i_1) {
    int turn_1 = ((i_1 == 0) ? t_1.turn.x : ((i_1 == 1) ? t_1.turn.y : t_1.turn.z));
    vec2 _e25 = turned(dx_1, turn_1);
    vec2 _e26 = turned(dy_1, turn_1);
    return S5_Tap(((i_1 == 0) ? t_1.uv0_ : ((i_1 == 1) ? t_1.uv1_ : t_1.uv2_)), _e25, _e26, ((i_1 == 0) ? t_1.weight.x : ((i_1 == 1) ? t_1.weight.y : t_1.weight.z)), turn_1);
}

bool is_number(float x_1) {
    return (abs(x_1) <= 3.4e38);
}

float page_feedback_wrapped(float x_1, int mode_1) {
    if ((mode_1 == 1)) {
        return fract(x_1);
    }
    if ((mode_1 == 2)) {
        return (1.0 - abs(((fract((x_1 * 0.5)) * 2.0) - 1.0)));
    }
    return x_1;
}

float byte(uint bits_1, uint i_1) {
    return (float(int(((bits_1 >> uint((i_1 * 8u))) & 255u))) / 255.0);
}

vec4 page(vec2 uv_1, int level_1, int layer_1, ivec2 tiles_var_1, ivec2 modes_1) {
    bool local_1 = false;
    vec4 none_1 = vec4(0.0);
    bool _e8 = is_number(uv_1.x);
    if (!(!(_e8))) {
        bool _e14 = is_number(uv_1.y);
        local_1 = !(_e14);
    } else {
        local_1 = true;
    }
    bool _e17 = local_1;
    if (_e17) {
        return none_1;
    }
    if (((((modes_1.x < 0) || (modes_1.x > 2)) || (modes_1.y < 0)) || (modes_1.y > 2))) {
        return none_1;
    }
    if (((((tiles_var_1.x <= 0) || (tiles_var_1.y <= 0)) || (tiles_var_1.x > 2048)) || (tiles_var_1.y > 2048))) {
        return none_1;
    }
    if (((((level_1 < 0) || (level_1 >= 31)) || (layer_1 < 0)) || (layer_1 >= 16))) {
        return none_1;
    }
    float _e61 = page_feedback_wrapped(uv_1.x, modes_1.x);
    float _e64 = page_feedback_wrapped(uv_1.y, modes_1.y);
    vec2 at_1 = clamp(vec2(_e61, _e64), vec2(0.0), vec2(1.0));
    int size_1 = (1 << uint(level_1));
    int across_1 = (((tiles_var_1.x + size_1) - 1) / size_1);
    int down_1 = (((tiles_var_1.y + size_1) - 1) / size_1);
    int x_1 = min(int(floor((at_1.x * float(across_1)))), (across_1 - 1));
    int y_1 = min(int(floor((at_1.y * float(down_1)))), (down_1 - 1));
    uint bits_1 = ((((2147483648u | uint(x_1)) | (uint(y_1) << 11u)) | (uint(level_1) << 22u)) | (uint(layer_1) << 27u));
    float _e116 = byte(bits_1, 0u);
    float _e118 = byte(bits_1, 1u);
    float _e120 = byte(bits_1, 2u);
    float _e122 = byte(bits_1, 3u);
    return vec4(_e116, _e118, _e120, _e122);
}

void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    uint word_1 = 0u;
    int i_1 = 0;
    S4_Cell cell_1 = S4_Cell(0u, 0u, 0.0, 0u, 0u, false);
    bool local_1 = false;
    S5_Tap t_1 = S5_Tap(vec2(0.0), vec2(0.0), vec2(0.0), 0.0, 0);
    bool local_2 = false;
    vec2 p_1 = corner_1.place.xz;
    vec2 _e3 = dFdx(p_1);
    float _e7 = u3.scale.x;
    vec2 dx_1 = (_e3 * _e7);
    vec2 _e9 = dFdy(p_1);
    float _e13 = u3.scale.y;
    vec2 dy_1 = (_e9 * _e13);
    ivec4 _e17 = u2.control;
    ivec4 _e20 = u2.origin;
    ivec2 _e21 = cell_at(_e17, _e20, p_1);
    uint _e25 = u2.flags.x;
    word_1 = _e25;
    ivec4 _e29 = u2.control;
    int _e34 = u2.control.z;
    bool _e35 = is_near(_e21, _e29.xy, _e34);
    if (_e35) {
        int _e40 = u2.control.z;
        uint _e41 = near_word(tex2, _e21, _e40);
        word_1 = _e41;
    }
#if defined(NEMI_LAND_FAR)
    {
)"
R"(        ivec4 _e45 = u2.control;
        int _e50 = u2.control.z;
        bool _e51 = is_near(_e21, _e45.xy, _e50);
        int _e59 = u4.range.y;
        int _e68 = u4.range.z;
        if (((!(_e51) && (min(_e21.x, _e21.y) >= _e59)) && (max(_e21.x, _e21.y) <= _e68))) {
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e96 = i_1;
                    i_1 = (_e96 + 1);
                }
                loop_init_1 = false;
                int _e74 = i_1;
                if ((_e74 < 24)) {
                } else {
                    break;
                }
                {
                    int _e76 = i_1;
                    int _e80 = u4.range.x;
                    if ((_e76 >= _e80)) {
                        break;
                    }
                    int _e84 = i_1;
                    ivec4 _e86 = u4.maps[_e84];
                    bool _e87 = is_far(_e86, _e21);
                    if (_e87) {
                        int _e91 = i_1;
                        ivec4 _e93 = u4.maps[_e91];
                        uint _e94 = far_word(tex43, _e93, _e21);
                        word_1 = _e94;
                        break;
                    }
                }
            }
        }
    }
#endif
    uint _e98 = word_1;
    S4_Cell _e99 = cell_of(_e98);
    cell_1 = _e99;
    uint _e104 = u2.flags.y;
    uint _e106 = cell_1.base;
    bool _e107 = there_is(_e104, _e106);
    if (!(!(_e107))) {
        uint _e115 = u2.flags.y;
        uint _e117 = cell_1.top;
        bool _e118 = there_is(_e115, _e117);
        local_1 = !(_e118);
    } else {
        local_1 = true;
    }
    bool _e121 = local_1;
    if (_e121) {
        uint _e125 = u2.flags.x;
        S4_Cell _e126 = cell_of(_e125);
        cell_1 = _e126;
    }
    uint _e128 = cell_1.base;
    uint _e130 = cell_1.top;
    float _e132 = cell_1.share;
    int _e138 = u3.wanted.y;
    float _e142 = cell_1.share;
    uint number_var_1 = (((_e132 >= 1.0) || ((_e138 != 0) && (_e142 > 0.0))) ? _e130 : _e128);
    int _e151 = u3.wanted.x;
    int kind_1 = min(max(_e151, 0), 2);
    ivec4 ids_1 = u3.layers[int(number_var_1)];
    int layer_1 = ((kind_1 == 0) ? ids_1.x : ((kind_1 == 1) ? ids_1.y : ids_1.z));
    if ((layer_1 < 0)) {
#if !defined(NEMI_LAND_CENTRE)
        _fs2p_location0 = vec4(0.0);
#endif
        return;
    }
    S4_Cell _e175 = cell_1;
    Chart _e176 = chart_of(tex6, int(number_var_1), _e175, p_1, dx_1, dy_1);
    if (((max(abs(_e176.uv.x), abs(_e176.uv.y)) >= 2048.0) || (max(length(_e176.dx), length(_e176.dy)) >= 4.0))) {
#if !defined(NEMI_LAND_CENTRE)
        _fs2p_location0 = vec4(0.0);
#endif
        return;
    }
    bool _e201 = cell_1.plain;
    int _e205 = u3.wanted.z;
    bool _e207 = cell_1.plain;
    S5_Tap _e210 = tap(_e176.anchor, _e176.uv, _e176.dx, _e176.dy, number_var_1, _e201, (_e207 ? 0 : _e205));
    t_1 = _e210;
    bool _e215 = cell_1.plain;
    if (((kind_1 < 2) && !(_e215))) {
        uint _e223 = u2.flags.z;
        bool _e224 = there_is(_e223, number_var_1);
        local_2 = _e224;
    } else {
        local_2 = false;
    }
    bool _e226 = local_2;
    if (_e226) {
        S7_Tiles _e231 = loose(_e176.anchor, _e176.uv, _e176.dx, _e176.dy, number_var_1);
        int _e237 = u3.wanted.z;
        S5_Tap _e240 = loose_tap(_e231, _e176.dx, _e176.dy, min(_e237, 2));
        t_1 = _e240;
    }
    float _e242 = t_1.weight;
    if ((_e242 <= 0.0)) {
#if !defined(NEMI_LAND_CENTRE)
        _fs2p_location0 = vec4(0.0);
#endif
        return;
    }
    vec4 how_1 = u3.how[kind_1];
    ivec4 plan_1 = u3.plan[kind_1];
    S5_Tap _e255 = t_1;
    float _e258 = level_of(_e255, how_1.xy, how_1.w);
    float level_1 = clamp(_e258, 0.0, float((plan_1.z - 1)));
    vec2 _e266 = t_1.uv;
    int _e272 = u3.wanted.w;
    vec4 _e281 = page(_e266, min((int(floor(level_1)) + _e272), (plan_1.z - 1)), layer_1, plan_1.xy, ivec2(1));
#if !defined(NEMI_LAND_CENTRE)
    _fs2p_location0 = _e281;
#endif
    return;
}

)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Grid {
    float4x4 view_projection;
    int4 level_;
    float4 atlas;
    float4 parent;
    float4 options;
    int4 mask;
};

struct Tile {
    float4 crop;
    float4 screen;
    float4 owner;
};

struct Corner {
    float4 position [[position]];
    float3 place [[user(locn0)]];
#if NEMI_LAND_GRAINS == 3
    float3 old [[user(locn1)]];
#endif
};

struct S4_Cell {
    uint base;
    uint top;
    float share;
    uint turn;
    uint scale;
    bool plain;
};

struct S5_Tap {
    float2 uv;
    float2 dx;
    float2 dy;
    float weight;
    int turn;
};

struct Chart {
    float2 uv;
    float2 dx;
    float2 dy;
    int2 anchor;
    float2 along;
};

struct S7_Site {
    float2 uv;
    int turn;
};

struct S7_Tiles {
    float2 uv0;
    float2 uv1;
    float2 uv2;
    int3 turn;
    float3 weight;
    float gain;
};

struct Materials {
    float4 palette[32];
    int4 control;
    int4 origin;
    uint4 flags;
    float4 params;
};

struct Pages {
    int4 layers_[32];
    float4 how[3];
    int4 plan[3];
    int4 wanted;
    float4 scale;
};

struct FarMaps {
    int4 maps[24];
    int4 range;
};

inline __attribute__((always_inline)) float height_at(texture2d_array<float> heights, int2 p, int2 base, int layer, int side) {
    return heights.read(uint2((p + base) % side), uint(layer)).x;
}

struct land_vertex_in {
    float4 at [[attribute(0)]];
#if defined(NEMI_LAND_SEAM)
    float2 height [[attribute(1)]];
#endif
};

vertex Corner vs_main(land_vertex_in in_ [[stage_in]], constant Grid& grid [[buffer(1)]]
#if defined(NEMI_LAND_TILE)
    , constant Tile& tile [[buffer(8)]]
#endif
#if !defined(NEMI_LAND_SEAM)
    , texture2d_array<float> grid_heights [[texture(41)]]
#endif
    ) {
    float4 at = in_.at;
#if defined(NEMI_LAND_SEAM)
    float2 height = in_.height;
#else
    float2 height = float2(0.0);
#endif
    float3 place = float3(0.0f);
    float3 old = float3(0.0f);
#if defined(NEMI_LAND_SEAM)
    {
        float2 xz = float2(float2(int2(int2(at.xy)) * 65536 + int2(int2(at.zw)) - grid.level_.xy)) * 0.01f;
        place = float3(xz.x, height.x - grid.options.x, xz.y);
    }
#else
    {
        int2 p = int2(int2(at.xy));
        int side = int(grid.atlas.z);
        int layer = grid.level_.w;
        float h = height_at(grid_heights, p, int2(int2(grid.atlas.xy)), layer, side);
        float edge = float(min(min(p.x, p.y), min(side - 1 - p.x, side - 1 - p.y)));
        if ((grid.atlas.w > 0.0f) && (edge < grid.atlas.w)) {
            float part_var = 1.0f - smoothstep(0.0f, grid.atlas.w, edge);
            if (grid.mask.x > 0) {
                int2 phase = (grid.mask.yz + p * grid.level_.z) % grid.mask.x;
                int distance_ = min(min(phase.x, phase.y), min(grid.mask.x - phase.x, grid.mask.x - phase.y));
                part_var = part_var * smoothstep(0.0f, float(grid.level_.z) * grid.atlas.w, float(distance_));
            }
            int2 q = p + int2(int2(grid.parent.xy));
            int2 odd = q % 2;
            int2 base = int2(int2(grid.parent.zw));
            float2 f = float2(float2(odd)) * 0.5f;
            float a = height_at(grid_heights, q / 2, base, layer + 1, side);
            float b = height_at(grid_heights, q / 2 + int2(1, 0), base, layer + 1, side);
            float c = height_at(grid_heights, q / 2 + int2(1, 1), base, layer + 1, side);
            float d = height_at(grid_heights, q / 2 + int2(0, 1), base, layer + 1, side);
            float coarse = select(a + (d - a) * f.y + (c - d) * f.x, a + (b - a) * f.x + (c - b) * f.y, f.x >= f.y);
            if ((part_var > 0.0f) && ((odd.x != 0) || (odd.y != 0))) {
                h = clamp(h + (coarse - h) * part_var, min(h, coarse), max(h, coarse));
            }
        }
        float2 xz = float2(float2(grid.level_.xy + p * grid.level_.z)) * 0.01f;
        place = float3(xz.x, h - grid.options.x, xz.y);
#if NEMI_LAND_GRAINS == 3
        {
            old = float3(float2(float2(p)), place.y);
            if (((grid.level_.w == 0) && (grid.mask.w > 0)) && (grid.atlas.w == 0.0f)) {
                old.z = height_at(grid_heights, p, int2(int2(grid.atlas.xy)), grid.mask.w, side) - grid.options.x;
            }
        }
#endif
    }
#endif
    float4 position = grid.view_projection * float4(place, 1.0f);
#if defined(NEMI_LAND_TILE)
    {
        position = float4(position.xy * tile.crop.xy + position.w * tile.crop.zw, position.zw);
    }
#endif
    return Corner{position, place,
#if NEMI_LAND_GRAINS == 3
old,
#endif
};
}

inline __attribute__((always_inline)) int2 cell_at(int4 control, int4 origin, float2 p) {
    return origin.xy + int2(int2(floor((p * 100.0f + float2(float2(origin.zw))) / float(control.w))));
}

inline __attribute__((always_inline)) bool is_near(int2 cell, int2 origin, int side) {
    int2 at = cell - origin;
    return (((at.x >= 0) && (at.y >= 0)) && (at.x < side)) && (at.y < side);
}

inline __attribute__((always_inline)) uint word_of(float4 bytes) {
    int4 b = int4(int4(floor(clamp(bytes, float4(0.0f), float4(1.0f)) * 255.0f + 0.5f)));
    return ((uint(b.x) | (uint(b.y) << 8)) | (uint(b.z) << 16)) | (uint(b.w) << 24);
}

inline __attribute__((always_inline)) int divided(int a, int b) {
    if (a >= 0) {
        return a / b;
    }
    return (-1) - ((-1) - a) / b;
}

inline __attribute__((always_inline)) int2 part_of(int2 a, int b) {
    return int2(divided(a.x, b), divided(a.y, b));
}

inline __attribute__((always_inline)) int2 rest_of(int2 a, int b) {
    return a - part_of(a, b) * b;
}

inline __attribute__((always_inline)) uint near_word(texture2d<float> near_map, int2 cell, int side) {
    return word_of(near_map.read(uint2(rest_of(cell, side))));
}

inline __attribute__((always_inline)) bool is_far(int4 map, int2 cell) {
    int2 page_var = part_of(part_of(cell, map.z), 32) - map.xy;
    return (((page_var.x >= 0) && (page_var.y >= 0)) && (page_var.x < 4)) && (page_var.y < 4);
}

inline __attribute__((always_inline)) uint far_word(texture2d<float> far_map, int4 map, int2 cell) {
    int2 coarse = part_of(cell, map.z);
    return word_of(far_map.read(uint2(rest_of(part_of(coarse, 32), 4) * 32 + rest_of(coarse, 32) + int2(0, map.w))));
}

inline __attribute__((always_inline)) S4_Cell cell_of(uint word) {
    return S4_Cell{word & 31u, (word >> 5) & 31u, float((word >> 10) & 255u) / 255.0f, (word >> 18) & 15u, (word >> 22) & 7u, ((word >> 25) & 1u) != 0u};
}

inline __attribute__((always_inline)) bool there_is(uint materials, uint slot) {
    return ((materials >> slot) & 1u) != 0u;
}

inline __attribute__((always_inline)) uint hash(int2 site, uint seed) {
    uint v = ((uint(site.x) * 2654435769u) ^ (uint(site.y) * 2246822507u)) ^ (seed * 3266489909u);
    v = v ^ (v >> 16);
    v = v * 2146121005u;
    v = v ^ (v >> 15);
    v = v * 2221713035u;
    return v ^ (v >> 16);
}

inline __attribute__((always_inline)) float2 turned(float2 p, int turn) {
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

inline __attribute__((always_inline)) S5_Tap tap(int2 anchor, float2 uv, float2 dx, float2 dy, uint slot, bool plain, int i) {
    int2 ahead = int2(int2(floor(uv / 4.0f)));
    float2 at = uv - float2(float2(ahead)) * 4.0f;
    if (plain) {
        return S5_Tap{at, dx, dy, select(0.0f, 1.0f, i == 0), 0};
    }
    int2 corner = int2(i & 1, i >> 1);
    float2 f = smoothstep(float2(0.0f), float2(4.0f), at);
    uint h = hash(anchor + ahead + corner, slot);
    int turn = int(h & 3u);
    float2 off = float2(float((h >> 8) & 255u), float((h >> 16) & 255u)) / 256.0f;
    return S5_Tap{turned(at - float2(float2(corner)) * 4.0f, turn) + off, turned(dx, turn), turned(dy, turn), select(f.x, 1.0f - f.x, corner.x == 0) * select(f.y, 1.0f - f.y, corner.y == 0), turn};
}

inline __attribute__((always_inline)) Chart chart_of(texture2d<float> charts, int slot, S4_Cell cell, float2 p, float2 dx, float2 dy) {
    int x = int((cell.turn * 8u) + cell.scale) * 3;
    float4 rows = charts.read(uint2(int2(x, slot)));
    float2 phase = charts.read(uint2(int2(x + 1, slot))).xy;
    float4 tiles_var = charts.read(uint2(int2(x + 2, slot)));
    return Chart{phase + float2(dot(rows.xy, p), dot(rows.zw, p)), float2(dot(rows.xy, dx), dot(rows.zw, dx)), float2(dot(rows.xy, dy), dot(rows.zw, dy)), int2(int2(tiles_var.xy)) * 65536 + int2(int2(tiles_var.zw)), normalize(rows.xy)};
}

inline __attribute__((always_inline)) bool is_small(float x) {
    return abs(x) <= 100000000.0f;
}

inline __attribute__((always_inline)) bool are_small(float2 v) {
    return is_small(v.x) && is_small(v.y);
}

inline __attribute__((always_inline)) float level_of(S5_Tap t, float2 texels, float bias_) {
    if ((((!are_small(t.dx)) || (!are_small(t.dy))) || (!are_small(texels))) || (!is_small(bias_))) {
        return 0.0f;
    }
    float2 all_ = max(texels, float2(1.0f));
    return max(0.0f, log2(max(max(length(t.dx * all_), length(t.dy * all_)), 1.0f)) + bias_);
}

inline __attribute__((always_inline)) S7_Site site_uv(int2 origin, int2 site, float2 uv, uint seed) {
    uint h = hash(origin + site, seed);
    int turn = int(h >> 30);
    float2 middle = float2((float(site.x) + 0.5f * float(site.y)) / 1.75f, 0.5f * float(site.y));
    return S7_Site{turned(uv - middle, turn) + float2(float(h & 32767u), float((h >> 15) & 32767u)) / 32768.0f, turn};
}

inline __attribute__((always_inline)) S7_Tiles tiles(int2 origin, float2 uv, float footprint, uint seed) {
    float2 grid = float2(1.75f * uv.x - uv.y, 2.0f * uv.y);
    float2 cell = floor(grid);
    float2 part_var = grid - cell;
    bool upper = part_var.x + part_var.y > 1.0f;
    int2 corner = int2(int2(cell)) + select(0, 1, upper);
    int one = select(1, -1, upper);
    float2 f = select(part_var, 1.0f - part_var, upper);
    float3 near = max(float3(1.0f - f.x - f.y, f.x, f.y), float3(0.0f));
    float3 square = near * near;
    float3 weight = square / max(square.x + square.y + square.z, 1e-6f);
    float gain = 1.0f / sqrt(max(dot(weight, weight), 1.0f / 3.0f));
    S7_Site a = site_uv(origin, corner, uv, seed);
    S7_Site b = site_uv(origin, corner + int2(one, 0), uv, seed);
    S7_Site c = site_uv(origin, corner + int2(0, one), uv, seed);
    return S7_Tiles{a.uv, b.uv, c.uv, int3(a.turn, b.turn, c.turn), weight, mix(gain, 1.0f, smoothstep(0.03125f, 0.125f, footprint))};
}

inline __attribute__((always_inline)) S7_Tiles loose(int2 anchor, float2 uv, float2 dx, float2 dy, uint slot) {
    return tiles(int2(7 * anchor.x - 4 * anchor.y, 8 * anchor.y), uv, max(length(dx), length(dy)), slot ^ 1540483477u);
}

inline __attribute__((always_inline)) S5_Tap loose_tap(S7_Tiles t, float2 dx, float2 dy, int i) {
    int turn = select(select(t.turn.z, t.turn.y, i == 1), t.turn.x, i == 0);
    return S5_Tap{select(select(t.uv2, t.uv1, i == 1), t.uv0, i == 0), turned(dx, turn), turned(dy, turn), select(select(t.weight.z, t.weight.y, i == 1), t.weight.x, i == 0), turn};
}

inline __attribute__((always_inline)) bool is_number(float x) {
    return abs(x) <= 3.4e38f;
}

inline __attribute__((always_inline)) float page_feedback_wrapped(float x, int mode) {
    if (mode == 1) {
        return fract(x);
    }
    if (mode == 2) {
        return 1.0f - abs(fract(x * 0.5f) * 2.0f - 1.0f);
    }
    return x;
}

inline __attribute__((always_inline)) float byte(uint bits, uint i) {
    return float(int((bits >> (i * uint(8))) & uint(255))) / 255.0f;
}

inline __attribute__((always_inline)) float4 encoded(int x, int y, int level_, int layer) {
    uint bits = (((uint(2147483648u) | uint(x)) | (uint(y) << uint(11))) | (uint(level_) << uint(22))) | (uint(layer) << uint(27));
    return float4(byte(bits, uint(0)), byte(bits, uint(1)), byte(bits, uint(2)), byte(bits, uint(3)));
}

inline __attribute__((always_inline)) float4 page(float2 uv, int level_, int layer, int2 tiles_var, int2 modes) {
    float4 none = float4(0.0f);
)"
R"(    if ((!is_number(uv.x)) || (!is_number(uv.y))) {
        return none;
    }
    if ((((modes.x < 0) || (modes.x > 2)) || (modes.y < 0)) || (modes.y > 2)) {
        return none;
    }
    if ((((tiles_var.x <= 0) || (tiles_var.y <= 0)) || (tiles_var.x > 2048)) || (tiles_var.y > 2048)) {
        return none;
    }
    if ((((level_ < 0) || (level_ >= 31)) || (layer < 0)) || (layer >= 16)) {
        return none;
    }
    float2 at = clamp(float2(page_feedback_wrapped(uv.x, modes.x), page_feedback_wrapped(uv.y, modes.y)), float2(0.0f), float2(1.0f));
    int size_ = 1 << level_;
    int across = (tiles_var.x + size_ - 1) / size_;
    int down = (tiles_var.y + size_ - 1) / size_;
    return encoded(min(int(floor(at.x * float(across))), across - 1), min(int(floor(at.y * float(down))), down - 1), level_, layer);
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Materials& materials [[buffer(3)]], constant Pages& pages [[buffer(4)]]
#if defined(NEMI_LAND_FAR)
    , constant FarMaps& far_maps [[buffer(5)]]
#endif
    , texture2d<float> near_map [[texture(2)]], texture2d<float> charts [[texture(6)]]
#if defined(NEMI_LAND_FAR)
    , texture2d<float> far_map [[texture(43)]]
#endif
    ) {
    float2 p = corner.place.xz;
    float2 dx = dfdx(p) * pages.scale.x;
    float2 dy = dfdy(p) * pages.scale.y;
    int2 at = cell_at(materials.control, materials.origin, p);
    uint word = materials.flags.x;
    if (is_near(at, materials.control.xy, materials.control.z)) {
        word = near_word(near_map, at, materials.control.z);
    }
#if defined(NEMI_LAND_FAR)
    {
        if (((!is_near(at, materials.control.xy, materials.control.z)) && (min(at.x, at.y) >= far_maps.range.y)) && (max(at.x, at.y) <= far_maps.range.z)) {
            for (int i = 0, i_end36 = 24; i < i_end36; i++) {
                if (i >= far_maps.range.x) {
                    break;
                }
                if (is_far(far_maps.maps[i], at)) {
                    word = far_word(far_map, far_maps.maps[i], at);
                    break;
                }
            }
        }
    }
#endif
    S4_Cell cell = cell_of(word);
    if ((!there_is(materials.flags.y, cell.base)) || (!there_is(materials.flags.y, cell.top))) {
        cell = cell_of(materials.flags.x);
    }
    uint number_var = select(cell.base, cell.top, (cell.share >= 1.0f) || ((pages.wanted.y != 0) && (cell.share > 0.0f)));
    int kind = clamp(pages.wanted.x, 0, 2);
    int4 ids = pages.layers_[int(number_var)];
    int layer = select(select(ids.z, ids.y, kind == 1), ids.x, kind == 0);
    if (layer < 0) {
        return float4(0.0f);
    }
    Chart chart_var = chart_of(charts, int(number_var), cell, p, dx, dy);
    if ((max(abs(chart_var.uv.x), abs(chart_var.uv.y)) >= 2048.0f) || (max(length(chart_var.dx), length(chart_var.dy)) >= 4.0f)) {
        return float4(0.0f);
    }
    S5_Tap t = tap(chart_var.anchor, chart_var.uv, chart_var.dx, chart_var.dy, number_var, cell.plain, select(pages.wanted.z, 0, cell.plain));
    if (((kind < 2) && (!cell.plain)) && there_is(materials.flags.z, number_var)) {
        t = loose_tap(loose(chart_var.anchor, chart_var.uv, chart_var.dx, chart_var.dy, number_var), chart_var.dx, chart_var.dy, min(pages.wanted.z, 2));
    }
    if (t.weight <= 0.0f) {
        return float4(0.0f);
    }
    float4 how = pages.how[kind];
    int4 plan = pages.plan[kind];
    float level_ = clamp(level_of(t, how.xy, how.w), 0.0f, float(plan.z - 1));
    return page(t.uv, min(int(floor(level_)) + pages.wanted.w, plan.z - 1), layer, plan.xy, int2(1));
}

)");

} // namespace pages

} // namespace nemi::render::land
