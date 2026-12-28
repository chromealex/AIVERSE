// Made by tools/fledge/shaders.py from ground_probe.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::ground_probe {

namespace tiles {

inline constexpr const char* kVertex = R"(
struct Corner {
    vec4 position;
    vec2 uv;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    Corner _tmp_return = Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    vec2 uv;
};
struct S1_Surface {
    vec3 base;
    vec3 n;
    float open;
    float rough;
    float height;
};
struct S1_Tap {
    vec2 uv;
    vec2 dx;
    vec2 dy;
    float weight;
    int turn;
};
struct S3_Site {
    vec2 uv;
    int turn;
};
struct S3_Tiles {
    vec2 uv0_;
    vec2 uv1_;
    vec2 uv2_;
    ivec3 turn;
    vec3 weight;
    float gain;
};
struct View {
    vec4 params;
    vec4 camera;
};
layout(std140) uniform U0 { View u0; };

uniform highp sampler2DArray tex0;

uniform highp sampler2DArray tex1;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

uint hash(ivec2 site, uint seed) {
    uint v = 0u;
    v = (((uint(site.x) * 2654435769u) ^ (uint(site.y) * 2246822507u)) ^ (seed * 3266489909u));
    uint _e15 = v;
    uint _e16 = v;
    v = (_e15 ^ (_e16 >> 16u));
    uint _e20 = v;
    v = (_e20 * 2146121005u);
    uint _e23 = v;
    uint _e24 = v;
    v = (_e23 ^ (_e24 >> 15u));
    uint _e28 = v;
    v = (_e28 * 2221713035u);
    uint _e31 = v;
    uint _e32 = v;
    return (_e31 ^ (_e32 >> 16u));
}

vec2 turned(vec2 p, int turn) {
    if ((turn == 1)) {
        return vec2(-(p.y), p.x);
    }
    if ((turn == 2)) {
        return -(p);
    }
    if ((turn == 3)) {
        return vec2(p.y, -(p.x));
    }
    return p;
}

S1_Tap tap(ivec2 anchor, vec2 uv, vec2 dx, vec2 dy, uint slot, bool plain, int i) {
    ivec2 ahead = ivec2(ivec2(floor((uv / vec2(4.0)))));
    vec2 at_1 = (uv - (vec2(vec2(ahead)) * 4.0));
    if (plain) {
        return S1_Tap(at_1, dx, dy, ((i == 0) ? 1.0 : 0.0), 0);
    }
    ivec2 corner_2 = ivec2((i & 1), (i >> 1u));
    vec2 f = smoothstep(vec2(0.0), vec2(4.0), at_1);
    uint _e37 = hash(((anchor + ahead) + corner_2), slot);
    int turn_2 = int((_e37 & 3u));
    vec2 off = (vec2(float(((_e37 >> 8u) & 255u)), float(((_e37 >> 16u) & 255u))) / vec2(256.0));
    vec2 _e60 = turned((at_1 - (vec2(vec2(corner_2)) * 4.0)), turn_2);
    vec2 _e62 = turned(dx, turn_2);
    vec2 _e63 = turned(dy, turn_2);
    return S1_Tap((_e60 + off), _e62, _e63, (((corner_2.x == 0) ? (1.0 - f.x) : f.x) * ((corner_2.y == 0) ? (1.0 - f.y) : f.y)), turn_2);
}

vec4 turned_back(vec4 relief, int turn_1) {
    vec3 way = ((relief.xyz * 2.0) - vec3(1.0));
    vec2 _e13 = turned(way.xy, ((4 - turn_1) & 3));
    return vec4(_e13, way.z, relief.w);
}

S3_Site site_uv(ivec2 origin, ivec2 site_1, vec2 uv_1, uint seed_1) {
    uint _e5 = hash((origin + site_1), seed_1);
    int turn_3 = int((_e5 >> 30u));
    vec2 middle = vec2(((float(site_1.x) + (0.5 * float(site_1.y))) / 1.75), (0.5 * float(site_1.y)));
    vec2 _e24 = turned((uv_1 - middle), turn_3);
    return S3_Site((_e24 + (vec2(float((_e5 & 32767u)), float(((_e5 >> 15u) & 32767u))) / vec2(32768.0))), turn_3);
}

vec3 way_or_up(vec3 v_1) {
    if ((dot(v_1, v_1) > 1e-10)) {
        return normalize(v_1);
    }
    return vec3(0.0, 0.0, 1.0);
}

S1_Surface direct(highp sampler2DArray colours, highp sampler2DArray reliefs, highp sampler2DArray heights, ivec3 layers, ivec2 anchor_1, vec2 uv_2, vec2 dx_1, vec2 dy_1, uint slot_1, bool plain_1, bool is_loose) {
    S1_Surface s = S1_Surface(vec3(0.0), vec3(0.0), 0.0, 0.0, 0.0);
    int i_1 = 0;
    vec4 colour = vec4(0.0);
    vec4 relief_1 = vec4(0.0);
    int i_2 = 0;
    bool fine = (is_loose && !(plain_1));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e77 = i_1;
            i_1 = (_e77 + 1);
        }
        loop_init = false;
        int _e26 = i_1;
        if ((_e26 < 4)) {
        } else {
            break;
        }
        {
            int _e28 = i_1;
            S1_Tap _e29 = tap(anchor_1, uv_2, dx_1, dy_1, slot_1, plain_1, _e28);
            vec4 _e34 = textureGrad(heights, vec3(_e29.uv, layers.z), _e29.dx, _e29.dy);
            float height_5_ = _e34.x;
            if (fine) {
                float _e38 = s.height;
                s.height = (_e38 + (height_5_ * _e29.weight));
            } else {
                S1_Surface s_2_ = s;
                vec4 colour_3_ = textureGrad(colours, vec3(_e29.uv, layers.x), _e29.dx, _e29.dy);
                vec4 _e52 = textureGrad(reliefs, vec3(_e29.uv, layers.y), _e29.dx, _e29.dy);
                vec4 _e54 = turned_back(_e52, _e29.turn);
                float weight_6_ = _e29.weight;
                s = S1_Surface((s_2_.base + (colour_3_.xyz * weight_6_)), (s_2_.n + (_e54.xyz * weight_6_)), (s_2_.open + (colour_3_.w * weight_6_)), (s_2_.rough + (_e54.w * weight_6_)), (s_2_.height + (height_5_ * weight_6_)));
            }
            if (plain_1) {
                break;
            }
        }
    }
    if (fine) {
        ivec2 origin_12_ = ivec2(((7 * anchor_1.x) - (4 * anchor_1.y)), (8 * anchor_1.y));
        float footprint_14_ = max(length(dx_1), length(dy_1));
        uint seed_15_ = (slot_1 ^ 1540483477u);
        vec2 grid_16_ = vec2(((1.75 * uv_2.x) - uv_2.y), (2.0 * uv_2.y));
        vec2 cell_17_ = floor(grid_16_);
        vec2 part_18_ = (grid_16_ - cell_17_);
        bool upper_19_ = ((part_18_.x + part_18_.y) > 1.0);
        ivec2 corner_20_ = (ivec2(ivec2(cell_17_)) + ivec2((upper_19_ ? 1 : 0)));
        int one_21_ = (upper_19_ ? -1 : 1);
        vec2 f_22_ = (upper_19_ ? (vec2(1.0) - part_18_) : part_18_);
        vec3 near_23_ = max(vec3(((1.0 - f_22_.x) - f_22_.y), f_22_.x, f_22_.y), vec3(0.0));
        vec3 square_24_ = (near_23_ * near_23_);
        vec3 weight_25_ = (square_24_ / vec3(max(((square_24_.x + square_24_.y) + square_24_.z), 1e-6)));
        float gain_26_ = (1.0 / sqrt(max(dot(weight_25_, weight_25_), 0.33333334)));
        S3_Site _e152 = site_uv(origin_12_, corner_20_, uv_2, seed_15_);
        S3_Site _e156 = site_uv(origin_12_, (corner_20_ + ivec2(one_21_, 0)), uv_2, seed_15_);
        S3_Site _e160 = site_uv(origin_12_, (corner_20_ + ivec2(0, one_21_)), uv_2, seed_15_);
        S3_Tiles t_42_ = S3_Tiles(_e152.uv, _e156.uv, _e160.uv, ivec3(_e152.turn, _e156.turn, _e160.turn), weight_25_, mix(gain_26_, 1.0, smoothstep(0.03125, 0.125, footprint_14_)));
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e243 = i_2;
                i_2 = (_e243 + 1);
            }
            loop_init_1 = false;
            int _e183 = i_2;
            if ((_e183 < 3)) {
            } else {
                break;
            }
            {
                int i_34_ = i_2;
                int turn_35_ = ((i_34_ == 0) ? t_42_.turn.x : ((i_34_ == 1) ? t_42_.turn.y : t_42_.turn.z));
                vec2 _e207 = turned(dx_1, turn_35_);
                vec2 _e208 = turned(dy_1, turn_35_);
                S1_Tap t_1 = S1_Tap(((i_34_ == 0) ? t_42_.uv0_ : ((i_34_ == 1) ? t_42_.uv1_ : t_42_.uv2_)), _e207, _e208, ((i_34_ == 0) ? t_42_.weight.x : ((i_34_ == 1) ? t_42_.weight.y : t_42_.weight.z)), turn_35_);
                vec4 _e222 = colour;
                vec4 _e227 = textureGrad(colours, vec3(t_1.uv, layers.x), t_1.dx, t_1.dy);
                colour = (_e222 + (_e227 * t_1.weight));
                vec4 _e231 = relief_1;
                vec4 _e236 = textureGrad(reliefs, vec3(t_1.uv, layers.y), t_1.dx, t_1.dy);
                vec4 _e238 = turned_back(_e236, t_1.turn);
                relief_1 = (_e231 + (_e238 * t_1.weight));
            }
        }
        vec4 mixed_43_ = colour;
        vec4 relief_38_ = relief_1;
        vec4 mean_44_ = textureLod(colours, vec3(vec2(0.5), layers.x), 32.0);
        vec4 mean_relief_40_ = textureLod(reliefs, vec3(vec2(0.5), layers.y), 32.0);
        float height_41_ = s.height;
        vec4 c_45_ = clamp((mean_44_ + ((mixed_43_ - mean_44_) * t_42_.gain)), vec4(0.0), vec4(1.0));
        s = S1_Surface(c_45_.xyz, vec3((relief_38_.xy * t_42_.gain), relief_38_.z), c_45_.w, clamp((mean_relief_40_.w + ((relief_38_.w - mean_relief_40_.w) * t_42_.gain)), 0.0, 1.0), height_41_);
    }
    S1_Surface s_46_ = s;
    vec3 _e289 = way_or_up(s_46_.n);
    return S1_Surface(s_46_.base, _e289, s_46_.open, s_46_.rough, s_46_.height);
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    View view = u0;
    float x_1 = ((((2.0 * corner.uv.x) - 1.0) * view.params.w) * view.camera.w);
    float y = (((2.0 * corner.uv.y) - 1.0) * view.camera.w);
    vec3 way_1 = vec3(x_1, (view.camera.y + (y * view.camera.z)), (view.camera.z - (y * view.camera.y)));
    float far = ((way_1.y < -0.0001) ? (-(view.camera.x) / way_1.y) : 1000000.0);
    vec2 uv_4 = ((way_1.xz * far) / vec2(view.params.z));
    vec2 dx_2 = dFdx(uv_4);
    vec2 dy_2 = dFdy(uv_4);
    if ((far > 400.0)) {
        _fs2p_location0 = vec4(0.0, 0.0, 1.0, 1.0);
        return;
    }
    int mode_1 = int((view.params.y + 0.5));
    S1_Surface _e80 = direct(tex0, tex1, tex1, ivec3(0), ivec2(0), uv_4, dx_2, dy_2, 0u, (mode_1 == 0), (mode_1 == 2));
    float sun = (0.35 + (0.65 * max(dot(_e80.n, vec3(0.5492864, 0.3495459, 0.75901395)), 0.0)));
    _fs2p_location0 = vec4(clamp((_e80.base * sun), vec3(0.0), vec3(1.0)), 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

struct S1_Surface {
    float3 base;
    float3 n;
    float open;
    float rough;
    float height;
};

struct S1_Tap {
    float2 uv;
    float2 dx;
    float2 dy;
    float weight;
    int turn;
};

struct S3_Site {
    float2 uv;
    int turn;
};

struct S3_Tiles {
    float2 uv0;
    float2 uv1;
    float2 uv2;
    int3 turn;
    float3 weight;
    float gain;
};

struct View {
    float4 params;
    float4 camera;
};

struct screen_vertex_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(screen_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

inline __attribute__((always_inline)) S1_Surface nothing() {
    return S1_Surface{float3(0.0f), float3(0.0f), 0.0f, 0.0f, 0.0f};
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

inline __attribute__((always_inline)) S1_Tap tap(int2 anchor, float2 uv, float2 dx, float2 dy, uint slot, bool plain, int i) {
    int2 ahead = int2(int2(floor(uv / 4.0f)));
    float2 at = uv - float2(float2(ahead)) * 4.0f;
    if (plain) {
        return S1_Tap{at, dx, dy, select(0.0f, 1.0f, i == 0), 0};
    }
    int2 corner = int2(i & 1, i >> 1);
    float2 f = smoothstep(float2(0.0f), float2(4.0f), at);
    uint h = hash(anchor + ahead + corner, slot);
    int turn = int(h & 3u);
    float2 off = float2(float((h >> 8) & 255u), float((h >> 16) & 255u)) / 256.0f;
    return S1_Tap{turned(at - float2(float2(corner)) * 4.0f, turn) + off, turned(dx, turn), turned(dy, turn), select(f.x, 1.0f - f.x, corner.x == 0) * select(f.y, 1.0f - f.y, corner.y == 0), turn};
}

inline __attribute__((always_inline)) S1_Surface added(S1_Surface s, float4 colour, float4 relief, float height, float weight) {
    return S1_Surface{s.base + colour.xyz * weight, s.n + relief.xyz * weight, s.open + colour.w * weight, s.rough + relief.w * weight, s.height + height * weight};
}

inline __attribute__((always_inline)) float4 turned_back(float4 relief, int turn) {
    float3 way = relief.xyz * 2.0f - 1.0f;
    return float4(turned(way.xy, (4 - turn) & 3), way.z, relief.w);
}

inline __attribute__((always_inline)) S3_Site site_uv(int2 origin, int2 site, float2 uv, uint seed) {
    uint h = hash(origin + site, seed);
    int turn = int(h >> 30);
    float2 middle = float2((float(site.x) + 0.5f * float(site.y)) / 1.75f, 0.5f * float(site.y));
    return S3_Site{turned(uv - middle, turn) + float2(float(h & 32767u), float((h >> 15) & 32767u)) / 32768.0f, turn};
}

inline __attribute__((always_inline)) S3_Tiles tiles(int2 origin, float2 uv, float footprint, uint seed) {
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
    S3_Site a = site_uv(origin, corner, uv, seed);
    S3_Site b = site_uv(origin, corner + int2(one, 0), uv, seed);
    S3_Site c = site_uv(origin, corner + int2(0, one), uv, seed);
    return S3_Tiles{a.uv, b.uv, c.uv, int3(a.turn, b.turn, c.turn), weight, mix(gain, 1.0f, smoothstep(0.03125f, 0.125f, footprint))};
}

inline __attribute__((always_inline)) S3_Tiles loose(int2 anchor, float2 uv, float2 dx, float2 dy, uint slot) {
    return tiles(int2(7 * anchor.x - 4 * anchor.y, 8 * anchor.y), uv, max(length(dx), length(dy)), slot ^ 1540483477u);
}

inline __attribute__((always_inline)) S1_Tap loose_tap(S3_Tiles t, float2 dx, float2 dy, int i) {
    int turn = select(select(t.turn.z, t.turn.y, i == 1), t.turn.x, i == 0);
    return S1_Tap{select(select(t.uv2, t.uv1, i == 1), t.uv0, i == 0), turned(dx, turn), turned(dy, turn), select(select(t.weight.z, t.weight.y, i == 1), t.weight.x, i == 0), turn};
}

inline __attribute__((always_inline)) float4 spread(S3_Tiles t, float4 mixed, float4 mean) {
    return mean + (mixed - mean) * t.gain;
}

inline __attribute__((always_inline)) S1_Surface land_layers_spread(S3_Tiles t, float4 colour, float4 relief, float4 mean_colour, float4 mean_relief, float height) {
    float4 c = clamp(spread(t, colour, mean_colour), float4(0.0f), float4(1.0f));
    return S1_Surface{c.xyz, float3(relief.xy * t.gain, relief.z), c.w, clamp(mean_relief.w + (relief.w - mean_relief.w) * t.gain, 0.0f, 1.0f), height};
}

inline __attribute__((always_inline)) float3 way_or_up(float3 v) {
    if (dot(v, v) > 1e-10f) {
        return normalize(v);
    }
    return float3(0.0f, 0.0f, 1.0f);
}

inline __attribute__((always_inline)) S1_Surface finished(S1_Surface s) {
    return S1_Surface{s.base, way_or_up(s.n), s.open, s.rough, s.height};
}

inline __attribute__((always_inline)) S1_Surface direct(texture2d_array<float> colours, texture2d_array<float> reliefs, texture2d_array<float> heights, sampler linear_repeat, int3 layers_, int2 anchor, float2 uv, float2 dx, float2 dy, uint slot, bool plain, bool is_loose) {
    S1_Surface s = nothing();
    bool fine = is_loose && (!plain);
    for (int i = 0, i_end1 = 4; i < i_end1; i++) {
        S1_Tap t = tap(anchor, uv, dx, dy, slot, plain, i);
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
        S3_Tiles grid = loose(anchor, uv, dx, dy, slot);
        float4 colour = float4(0.0f);
        float4 relief = float4(0.0f);
        for (int i = 0, i_end2 = 3; i < i_end2; i++) {
            S1_Tap t = loose_tap(grid, dx, dy, i);
            colour = colour + colours.sample(linear_repeat, t.uv, uint(layers_.x), gradient2d(t.dx, t.dy)) * t.weight;
            relief = relief + turned_back(reliefs.sample(linear_repeat, t.uv, uint(layers_.y), gradient2d(t.dx, t.dy)), t.turn) * t.weight;
        }
        s = land_layers_spread(grid, colour, relief, colours.sample(linear_repeat, float2(0.5f), uint(layers_.x), level(32.0f)), reliefs.sample(linear_repeat, float2(0.5f), uint(layers_.y), level(32.0f)), s.height);
    }
    return finished(s);
}

fragment float4 fs_main(Corner corner [[stage_in]], constant View& view [[buffer(1)]], texture2d_array<float> colours [[texture(0)]], texture2d_array<float> reliefs [[texture(1)]]) {
    constexpr sampler linear_repeat(filter::linear, mip_filter::linear, address::repeat);
    float x = (2.0f * corner.uv.x - 1.0f) * view.params.w * view.camera.w;
    float y = (2.0f * corner.uv.y - 1.0f) * view.camera.w;
    float3 way = float3(x, view.camera.y + y * view.camera.z, view.camera.z - y * view.camera.y);
    float far = select(1000000.0f, (-view.camera.x) / way.y, way.y < (-0.0001f));
    float2 uv = way.xz * far / view.params.z;
    float2 dx = dfdx(uv);
    float2 dy = dfdy(uv);
    if (far > 400.0f) {
        return float4(0.0f, 0.0f, 1.0f, 1.0f);
    }
    int mode = int(view.params.y + 0.5f);
    S1_Surface s = direct(colours, reliefs, reliefs, linear_repeat, int3(0), int2(0), uv, dx, dy, 0u, mode == 0, mode == 2);
    float sun = 0.35f + 0.65f * max(dot(s.n, normalize(float3(0.55f, 0.35f, 0.76f))), 0.0f);
    return float4(clamp(s.base * sun, float3(0.0f), float3(1.0f)), 1.0f);
}

)");

} // namespace tiles

namespace heights {

inline constexpr const char* kVertex = R"(
struct Corner {
    vec4 position;
    vec2 uv;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    Corner _tmp_return = Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    vec2 uv;
};
struct S1_Tap {
    vec2 uv;
    vec2 dx;
    vec2 dy;
    float weight;
    int turn;
};
struct S2_Page {
    vec2 uv;
    vec2 scale;
    int layer;
    int level;
};
struct S1_Paged {
    ivec4 layers;
    vec4 colour;
    vec4 relief;
    vec4 height;
    ivec3 levels;
    float last_level;
};
uniform highp sampler2DArray tex0;

uniform highp sampler2DArray tex1;

uniform highp sampler2DArray tex2;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

float wrapped(float x, int mode) {
    if ((mode == 1)) {
        return fract(x);
    }
    if ((mode == 2)) {
        return (1.0 - abs(((fract((x * 0.5)) * 2.0) - 1.0)));
    }
    return x;
}

S2_Page page_of(highp sampler2DArray atlas, highp sampler2DArray table, vec2 uv_3, int layer, float rim, ivec2 modes) {
    bool local = false;
    S2_Page none = S2_Page(vec2(0.5), vec2(0.0), -1, -1);
    ivec2 tiles_var = ivec2(uvec2(textureSize(table, 0).xy));
    if (!((layer < 0))) {
        local = (layer >= int(uint(textureSize(table, 0).z)));
    } else {
        local = true;
    }
    bool _e24 = local;
    if (((_e24 || (tiles_var.x <= 0)) || (tiles_var.y <= 0))) {
        return none;
    }
    float _e35 = wrapped(uv_3.x, modes.x);
    float _e38 = wrapped(uv_3.y, modes.y);
    vec2 at_2 = clamp(vec2(_e35, _e38), vec2(0.0), vec2(0.99999994));
    vec4 found = texelFetch(table, ivec3(min(max(ivec2(ivec2((at_2 * vec2(vec2(tiles_var))))), ivec2(0)), (tiles_var - ivec2(1))), layer), 0);
    ivec4 number = ivec4(ivec4(floor(((found * 255.0) + vec4(0.5)))));
    if ((number.w < 128)) {
        return none;
    }
    int place = (number.x + (256 * number.y));
    ivec2 texels = ivec2(uvec2(textureSize(atlas, 0).xy));
    if ((((place >= int(uint(textureSize(atlas, 0).z))) || (texels.x <= 0)) || (texels.y <= 0))) {
        return none;
    }
    vec2 across = (vec2(vec2(tiles_var)) / vec2(exp2(float(number.z))));
    vec2 edge = (vec2(((rim > 0.0) ? rim : 0.5)) / vec2(vec2(texels)));
    if (((edge.x >= 0.5) || (edge.y >= 0.5))) {
        return none;
    }
    return S2_Page(mix(edge, (vec2(1.0) - edge), fract((at_2 * across))), ((vec2(1.0) - (2.0 * edge)) * across), place, number.z);
}

float sure_level(highp sampler2DArray atlas_1, highp sampler2DArray table_1, highp sampler2DArray heights_1, S1_Tap t, S1_Paged how, int level, int layer_1) {
    if ((level < how.levels.z)) {
        S2_Page _e23 = page_of(atlas_1, table_1, t.uv, ((how.layers.z * how.levels.z) + level), how.height.z, ivec2(1));
        if (((_e23.layer >= 0) && (_e23.level == level))) {
            vec4 _e33 = textureLod(atlas_1, vec3(_e23.uv, _e23.layer), 0.0);
            return _e33.x;
        }
    }
    vec4 _e37 = textureLod(heights_1, vec3(t.uv, layer_1), float(level));
    return _e37.x;
}

void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0);
    ivec2 at_3 = ivec2(ivec2(corner_1.position.xy));
    vec2 uv_4 = vec2((((float(at_3.x) - 3.5) / 32.0) + 0.5), ((float(at_3.y) - 1.5) / 8.0));
    int _e22 = (at_3.x / 2);
    int level_1 = (_e22 - 2 * (_e22 / 2));
    S1_Tap t_2 = S1_Tap(uv_4, vec2(0.125, 0.0), vec2(0.0, 0.125), 1.0, 0);
    S1_Paged how_1 = S1_Paged(ivec4(-1, -1, 0, 1), vec4(0.0), vec4(0.0), vec4(8.0, 8.0, 1.0, 0.0), ivec3(0, 0, 2), 3.0);
    S2_Page _e59 = page_of(tex0, tex1, uv_4, level_1, 1.0, ivec2(1));
    float _e66 = sure_level(tex0, tex1, tex2, t_2, how_1, level_1, 0);
    float _e75 = sure_level(tex0, tex1, tex2, t_2, how_1, (level_1 + 1), 0);
    vec4 _e82 = textureLod(tex2, vec3(uv_4, 0), (float(level_1) + 0.375));
    float whole = _e82.x;
    _fs2p_location0 = vec4(whole, (100.0 * abs((whole - mix(_e66, _e75, 0.375)))), (((_e59.layer >= 0) && (_e59.level == level_1)) ? 1.0 : 0.0), float(level_1));
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

struct S1_Tap {
    float2 uv;
    float2 dx;
    float2 dy;
    float weight;
    int turn;
};

struct S2_Page {
    float2 uv;
    float2 scale;
    int layer;
    int level_;
};

struct S1_Paged {
    int4 layers_;
    float4 colour;
    float4 relief;
    float4 height;
    int3 levels;
    float last_level;
};

struct screen_vertex_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(screen_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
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

inline __attribute__((always_inline)) S2_Page page_of(texture2d_array<float> atlas, texture2d_array<float> table, float2 uv, int layer, float rim, int2 modes) {
    S2_Page none = S2_Page{float2(0.5f), float2(0.0f), -1, -1};
    int2 tiles_var = int2(int(table.get_width()), int(table.get_height()));
    if ((((layer < 0) || (layer >= int(table.get_array_size()))) || (tiles_var.x <= 0)) || (tiles_var.y <= 0)) {
        return none;
    }
    float2 at = clamp(float2(wrapped(uv.x, modes.x), wrapped(uv.y, modes.y)), float2(0.0f), float2(0.99999994f));
    float4 found = table.read(uint2(clamp(int2(int2(at * float2(float2(tiles_var)))), int2(0), tiles_var - 1)), uint(layer));
    int4 number = int4(int4(floor(found * 255.0f + 0.5f)));
    if (number.w < 128) {
        return none;
    }
    int place = number.x + 256 * number.y;
    int2 texels = int2(int(atlas.get_width()), int(atlas.get_height()));
    if (((place >= int(atlas.get_array_size())) || (texels.x <= 0)) || (texels.y <= 0)) {
        return none;
    }
    float2 across = float2(float2(tiles_var)) / exp2(float(number.z));
    float2 edge = select(0.5f, rim, rim > 0.0f) / float2(float2(texels));
    if ((edge.x >= 0.5f) || (edge.y >= 0.5f)) {
        return none;
    }
    return S2_Page{mix(edge, 1.0f - edge, fract(at * across)), (1.0f - 2.0f * edge) * across, place, number.z};
}

inline __attribute__((always_inline)) float sure_level(texture2d_array<float> atlas, texture2d_array<float> table, texture2d_array<float> heights, sampler linear_clamp, sampler linear_repeat, S1_Tap t, S1_Paged how, int level_, int layer) {
    if (level_ < how.levels.z) {
        S2_Page page = page_of(atlas, table, t.uv, how.layers_.z * how.levels.z + level_, how.height.z, int2(1));
        if ((page.layer >= 0) && (page.level_ == level_)) {
            return atlas.sample(linear_clamp, page.uv, uint(page.layer), level(0.0f)).x;
        }
    }
    return heights.sample(linear_repeat, t.uv, uint(layer), level(float(level_))).x;
}

fragment float4 fs_main(Corner corner [[stage_in]], texture2d_array<float> pages [[texture(0)]], texture2d_array<float> table [[texture(1)]], texture2d_array<float> heights [[texture(2)]]) {
    constexpr sampler linear_repeat(filter::linear, mip_filter::linear, address::repeat);
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    int2 at = int2(int2(corner.position.xy));
    float2 uv = float2((float(at.x) - 3.5f) / 32.0f + 0.5f, (float(at.y) - 1.5f) / 8.0f);
    int level_ = (at.x / 2) % 2;
    S1_Tap t = S1_Tap{uv, float2(0.125f, 0.0f), float2(0.0f, 0.125f), 1.0f, 0};
    S1_Paged how = S1_Paged{int4(-1, -1, 0, 1), float4(0.0f), float4(0.0f), float4(8.0f, 8.0f, 1.0f, 0.0f), int3(0, 0, 2), 3.0f};
    S2_Page page = page_of(pages, table, uv, level_, 1.0f, int2(1));
    float fine = sure_level(pages, table, heights, linear_clamp, linear_repeat, t, how, level_, 0);
    float coarse = sure_level(pages, table, heights, linear_clamp, linear_repeat, t, how, level_ + 1, 0);
    float whole = heights.sample(linear_repeat, uv, uint(0), level(float(level_) + 0.375f)).x;
    return float4(whole, 100.0f * abs(whole - mix(fine, coarse, 0.375f)), select(0.0f, 1.0f, (page.layer >= 0) && (page.level_ == level_)), float(level_));
}
)");

} // namespace heights

} // namespace nemi::render::ground_probe
