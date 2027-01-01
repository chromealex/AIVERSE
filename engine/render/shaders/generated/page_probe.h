// Made by tools/fledge/shaders.py from page_probe.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::page_probe {

namespace sun {

inline constexpr const char* kVertex = R"(
struct Screen {
    vec4 position;
    vec2 screen;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    Screen _tmp_return = Screen(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.screen;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Screen {
    vec4 position;
    vec2 screen;
};
struct S4_Pages {
    vec4 right;
    vec4 up;
    vec4 sun;
    vec4 range;
    vec4 source;
    vec4 u_layout;
    mat4x4 near_levels;
    mat4x4 far_levels;
};
layout(std140) uniform U0 { S4_Pages u0; };

uniform highp sampler2D tex0;

uniform highp sampler2DArray tex1;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec4 grey(float lit) {
    return vec4(vec3(((lit >= 0.0) ? lit : 0.125)), 1.0);
}

bool is_finite(float x_1) {
    return (abs(x_1) <= 3.4e38);
}

bool are_finite(vec4 v) {
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool _e2 = is_finite(v.x);
    if (_e2) {
        bool _e6 = is_finite(v.y);
        local = _e6;
    } else {
        local = false;
    }
    bool _e8 = local;
    if (_e8) {
        bool _e12 = is_finite(v.z);
        local_1 = _e12;
    } else {
        local_1 = false;
    }
    bool _e14 = local_1;
    if (_e14) {
        bool _e18 = is_finite(v.w);
        local_2 = _e18;
    } else {
        local_2 = false;
    }
    bool _e20 = local_2;
    return _e20;
}

vec3 as_light(S4_Pages pages, vec3 place_1) {
    return vec3(dot(pages.right.xyz, place_1), dot(pages.up.xyz, place_1), dot(pages.sun.xyz, place_1));
}

float largest_texel(float distance_) {
    if ((distance_ <= 50.0)) {
        return 0.02;
    }
    if ((distance_ <= 400.0)) {
        return (0.02 + ((distance_ - 50.0) * 0.000114285715));
    }
    return (0.06 * (distance_ / 400.0));
}

vec4 level_of(S4_Pages pages_1, int i) {
    if ((i < 4)) {
        return pages_1.near_levels[i];
    }
    return pages_1.far_levels[(i - 4)];
}

bool is_inside(vec2 p, float edge) {
    return ((((p.x >= edge) && (p.y >= edge)) && (p.x < (128.0 - edge))) && (p.y < (128.0 - edge)));
}

int choose_level(S4_Pages pages_2, vec2 q_1, float distance_1, float footprint) {
    int first = -1;
    int best = -1;
    int i_1 = 0;
    bool _e5 = are_finite(vec4(q_1, distance_1, footprint));
    if (((!(_e5) || (distance_1 < 0.0)) || (footprint < 0.0))) {
        return -1;
    }
    float _e14 = largest_texel(distance_1);
    float wanted_var = min(footprint, _e14);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e43 = i_1;
            i_1 = (_e43 + 1);
        }
        loop_init = false;
        int _e23 = i_1;
        if ((_e23 < 8)) {
        } else {
            break;
        }
        {
            int _e25 = i_1;
            vec4 _e26 = level_of(pages_2, _e25);
            bool _e34 = is_inside((floor((q_1 / vec2(_e26.z))) - _e26.xy), 1.0);
            if (_e34) {
                int _e35 = first;
                if ((_e35 < 0)) {
                    int _e38 = i_1;
                    first = _e38;
                }
                if ((_e26.w <= wanted_var)) {
                    int _e41 = i_1;
                    best = _e41;
                }
            }
        }
    }
    int _e45 = best;
    int _e46 = first;
    int _e47 = best;
    return ((_e47 < 0) ? _e46 : _e45);
}

vec2 surface_slope(S4_Pages pages_3, vec3 n_1) {
    float range = (pages_3.range.y - pages_3.range.x);
    float facing = dot(n_1, pages_3.sun.xyz);
    if (((abs(facing) < 1e-7) || (range <= 0.0))) {
        return vec2(0.0);
    }
    vec2 slope_1 = ((vec2(dot(n_1, pages_3.right.xyz), dot(n_1, pages_3.up.xyz)) / vec2(facing)) / vec2(range));
    float steep = length(slope_1);
    bool _e30 = is_finite(steep);
    if (!(_e30)) {
        return vec2(0.0);
    }
    return (slope_1 * min(1.0, ((2.0 / range) / max(steep, 1e-12))));
}

int page_place(S4_Pages pages_4, ivec2 page_var, int level, highp sampler2DArray table) {
    vec4 _e4 = level_of(pages_4, level);
    bool _e10 = is_inside((vec2(vec2(page_var)) - _e4.xy), 0.0);
    if (!(_e10)) {
        return -1;
    }
    vec4 _e25 = texelFetch(table, ivec3(ivec2((page_var.x & 127), (page_var.y & 127)), (level + int(pages_4.sun.w))), 0);
    ivec4 entry = ivec4(ivec4(floor(((_e25 * 255.0) + vec4(0.5)))));
    int place_6 = (entry.x + (256 * entry.y));
    if ((((entry.w < 128) || (entry.z != 0)) || (place_6 >= int(pages_4.u_layout.z)))) {
        return -1;
    }
    return place_6;
}

float stored(S4_Pages pages_5, ivec2 texel, int place_2, highp sampler2D picture) {
    int columns = int(pages_5.u_layout.x);
    int rows = int(pages_5.u_layout.y);
    if (((columns < 1) || (rows < 1))) {
        return -1.0;
    }
    int row = (place_2 / columns);
    int y_2 = ((pages_5.u_layout.w > 0.5) ? (((row * 128) + 127) - texel.y) : ((((rows - 1) - row) * 128) + texel.y));
    vec4 _e42 = texelFetch(picture, ivec2((((place_2 - columns * (place_2 / columns)) * 128) + texel.x), y_2), 0);
    float z_1 = _e42.x;
    return (((z_1 >= 0.0) && (z_1 <= 1.0)) ? z_1 : -1.0);
}

float filtered(S4_Pages pages_6, vec2 q_2, float depth, vec2 slope, int level_1, highp sampler2D picture_1, highp sampler2DArray table_1, bool split) {
    int places[4] = int[4](-2, -2, -2, -2);
    int moving_places[4] = int[4](-2, -2, -2, -2);
    float sum = 0.0;
    float all_1 = 0.0;
    int i_2 = 0;
    float z = 0.0;
    if ((((pages_6.source.w == 1.0) != (false)) || (pages_6.source.w != floor(pages_6.source.w)))) {
        return -1.0;
    }
    vec4 _e25 = level_of(pages_6, level_1);
    bool _e33 = is_inside((floor((q_2 / vec2(_e25.z))) - _e25.xy), 1.0);
    if ((!(_e33) || !(((depth >= 0.0) && (depth <= 1.0))))) {
        return -1.0;
    }
    vec2 middle = ((q_2 / vec2(_e25.w)) - vec2(0.5));
    if (!(((abs(middle.x) <= 4194300.0) && (abs(middle.y) <= 4194300.0)))) {
        return -1.0;
    }
    ivec2 base = ivec2(ivec2(floor(middle)));
    ivec2 first_2 = (base - ivec2(1));
    ivec2 page_var_2 = ivec2(ivec2(floor((vec2(vec2(first_2)) / vec2(128.0)))));
    ivec2 start = (first_2 - (page_var_2 * 128));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e193 = i_2;
            i_2 = (_e193 + 1);
        }
        loop_init_1 = false;
        int _e96 = i_2;
        if ((_e96 < 16)) {
        } else {
            break;
        }
        {
            int _e98 = i_2;
            int _e101 = i_2;
            ivec2 by = ivec2((_e98 - 4 * (_e98 / 4)), (_e101 / 4));
            vec2 off = (vec2(vec2(((base + by) - ivec2(1)))) - middle);
            vec2 w = max(vec2(0.0), (vec2(2.0) - abs(off)));
            float a = (w.x * w.y);
            if ((a <= 0.0001)) {
                continue;
            }
            ivec2 at_4 = (start + by);
            ivec2 next = (at_4 / ivec2(128));
            int key = (next.x + (2 * next.y));
            int _e134 = places[key];
            if ((_e134 == -2)) {
                int _e139 = page_place(pages_6, (page_var_2 + next), level_1, table_1);
                places[key] = _e139;
                int _e141 = places[key];
                if ((_e141 < 0)) {
                    return -1.0;
                }
            }
            int _e149 = places[key];
            float _e150 = stored(pages_6, (at_4 - (next * 128)), _e149, picture_1);
            z = _e150;
            float _e152 = z;
            if ((_e152 < 0.0)) {
                return -1.0;
            }
            float _e181 = sum;
            float _e186 = z;
            sum = (_e181 + (step((depth + dot(slope, (off * _e25.w))), _e186) * a));
            float _e190 = all_1;
            all_1 = (_e190 + a);
        }
    }
    float _e195 = sum;
    float _e196 = all_1;
    float _e200 = all_1;
    return ((_e200 > 0.0) ? (_e195 / max(_e196, 0.0001)) : -1.0);
}

float visible(S4_Pages pages_7, vec3 place_3, vec3 n_2, float distance_2, float footprint_1, int tries, highp sampler2D picture_2, highp sampler2DArray table_2, bool split_1) {
    bool local_3 = false;
    bool local_4 = false;
    int i_3 = 0;
    float long_ = length(n_2);
    float range_1 = (pages_7.range.y - pages_7.range.x);
    if (!((pages_7.range.w < 0.5))) {
        bool _e25 = are_finite(vec4(place_3, footprint_1));
        local_3 = !(_e25);
    } else {
        local_3 = true;
    }
    bool _e28 = local_3;
    if (!(_e28)) {
        bool _e32 = is_finite(long_);
        local_4 = !(_e32);
    } else {
        local_4 = true;
    }
    bool _e35 = local_4;
    if ((_e35 || !(((long_ > 1e-7) && (range_1 > 0.0))))) {
        return -1.0;
    }
    vec3 normal = (n_2 / vec3(long_));
    vec3 _e46 = as_light(pages_7, place_3);
    if (((_e46.z < pages_7.range.x) || (_e46.z > pages_7.range.y))) {
        return -1.0;
    }
    int _e58 = choose_level(pages_7, _e46.xy, distance_2, footprint_1);
    if ((_e58 < 0)) {
        return -1.0;
    }
    vec2 _e62 = surface_slope(pages_7, normal);
    float back = (1.0 - clamp(dot(normal, pages_7.sun.xyz), 0.0, 1.0));
    int i_end5_ = min((_e58 + tries), 8);
    i_3 = _e58;
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e104 = i_3;
            i_3 = (_e104 + 1);
        }
        loop_init_2 = false;
        int _e75 = i_3;
        if ((_e75 < i_end5_)) {
        } else {
            break;
        }
        {
            int _e77 = i_3;
            vec4 _e78 = level_of(pages_7, _e77);
            float texel_2 = _e78.w;
            vec3 _e88 = as_light(pages_7, (place_3 + (normal * ((texel_2 * pages_7.range.z) * (0.35 + back)))));
            int _e99 = i_3;
            float _e100 = filtered(pages_7, _e88.xy, (((pages_7.range.y - _e88.z) / range_1) - ((0.25 * texel_2) / range_1)), _e62, _e99, picture_2, table_2, split_1);
            if ((_e100 >= 0.0)) {
                return _e100;
            }
        }
    }
    return -1.0;
}

void main() {
    Screen corner = Screen(gl_FragCoord, _vs2fs_location0);
    float x = 2.5;
    vec2 q = vec2(-0.2, 0.3);
    S4_Pages pages_8 = u0;
    int i_6 = int(floor((corner.screen.x * 8.0)));
    if ((i_6 < 4)) {
        if ((i_6 == 0)) {
            x = 0.2;
        }
        if ((i_6 == 1)) {
            x = 1.2;
        }
        if ((i_6 == 2)) {
            x = 0.9375;
        }
        float _e22 = x;
        float _e38 = visible(pages_8, vec3(_e22, 0.3, 0.6), vec3(0.0, 0.0, 1.0), 10.0, 0.001, 3, tex0, tex1, false);
        vec4 _e39 = grey(_e38);
        _fs2p_location0 = _e39;
        return;
    }
    float t = pages_8.near_levels[0].w;
    if ((i_6 == 4)) {
        q = vec2(1.2, (126.5 * t));
    }
    if ((i_6 == 5)) {
        q = vec2(1.2, (127.0 * t));
    }
    if ((i_6 == 6)) {
        q = vec2((128.0 * t), (127.0 * t));
    }
    vec2 _e66 = q;
    float _e76 = filtered(pages_8, _e66, 0.4, vec2(0.0), 0, tex0, tex1, false);
    vec4 _e77 = grey(_e76);
    _fs2p_location0 = _e77;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Screen {
    float4 position [[position]];
    float2 screen [[user(locn0)]];
};

struct S4_Pages {
    float4 right;
    float4 up;
    float4 sun;
    float4 range;
    float4 source;
    float4 layout;
    float4x4 near_levels;
    float4x4 far_levels;
};

struct probe_vertex_in {
    float2 at [[attribute(0)]];
};

vertex Screen vs_main(probe_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Screen{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

inline __attribute__((always_inline)) float4 grey(float lit) {
    return float4(float3(select(0.125f, lit, lit >= 0.0f)), 1.0f);
}

inline __attribute__((always_inline)) bool is_finite(float x) {
    return abs(x) <= 3.4e38f;
}

inline __attribute__((always_inline)) bool are_finite(float4 v) {
    return ((is_finite(v.x) && is_finite(v.y)) && is_finite(v.z)) && is_finite(v.w);
}

inline __attribute__((always_inline)) float3 as_light(S4_Pages pages, float3 place) {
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

inline __attribute__((always_inline)) float4 level_of(S4_Pages pages, int i) {
    if (i < 4) {
        return pages.near_levels[i];
    }
    return pages.far_levels[i - 4];
}

inline __attribute__((always_inline)) bool is_inside(float2 p, float edge) {
    return (((p.x >= edge) && (p.y >= edge)) && (p.x < 128.0f - edge)) && (p.y < 128.0f - edge);
}

inline __attribute__((always_inline)) int choose_level(S4_Pages pages, float2 q, float distance_, float footprint) {
    if (((!are_finite(float4(q, distance_, footprint))) || (distance_ < 0.0f)) || (footprint < 0.0f)) {
        return -1;
    }
    float wanted_var = min(footprint, largest_texel(distance_));
    int first = -1;
    int best = -1;
    for (int i = 0, i_end1 = 8; i < i_end1; i++) {
        float4 l = level_of(pages, i);
        if (is_inside(floor(q / l.z) - l.xy, 1.0f)) {
            if (first < 0) {
                first = i;
            }
            if (l.w <= wanted_var) {
                best = i;
            }
        }
    }
    return select(best, first, best < 0);
}

inline __attribute__((always_inline)) float2 surface_slope(S4_Pages pages, float3 n) {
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

inline __attribute__((always_inline)) int page_place(S4_Pages pages, int2 page_var, int level_, texture2d_array<float> table) {
    float4 l = level_of(pages, level_);
    if (!is_inside(float2(float2(page_var)) - l.xy, 0.0f)) {
        return -1;
    }
    int4 entry = int4(int4(floor(table.read(uint2(int2(page_var.x & 127, page_var.y & 127)), uint(level_ + int(pages.sun.w))) * 255.0f + 0.5f)));
    int place = entry.x + 256 * entry.y;
    if (((entry.w < 128) || (entry.z != 0)) || (place >= int(pages.layout.z))) {
        return -1;
    }
    return place;
}

inline __attribute__((always_inline)) float stored(S4_Pages pages, int2 texel, int place, texture2d<float> picture) {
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

inline __attribute__((always_inline)) float filtered(S4_Pages pages, float2 q, float depth, float2 slope, int level_, texture2d<float> picture, texture2d_array<float> table, bool split) {
    if (((pages.source.w == 1.0f) != (false)) || (pages.source.w != floor(pages.source.w))) {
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
    int2 page_var = int2(int2(floor(float2(float2(first)) / 128.0f)));
    int2 start = first - page_var * 128;
    int places[4];
    for (int i_2 = 0; i_2 < 4; i_2++) { places[i_2] = -2; }
    int moving_places[4];
    for (int i_3 = 0; i_3 < 4; i_3++) { moving_places[i_3] = -2; }
    float sum = float(0.0f);
    float all_ = float(0.0f);
    for (int i = 0, i_end4 = 16; i < i_end4; i++) {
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
            places[key] = page_place(pages, page_var + next, level_, table);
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

inline __attribute__((always_inline)) float visible(S4_Pages pages, float3 place, float3 n, float distance_, float footprint, int tries, texture2d<float> picture, texture2d_array<float> table, bool split) {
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
    for (int i = level_, i_end5 = min(level_ + tries, 8); i < i_end5; i++) {
        float texel = level_of(pages, i).w;
        float3 p = as_light(pages, place + normal * (texel * pages.range.z * (0.35f + back)));
        float lit = filtered(pages, p.xy, (pages.range.y - p.z) / range - 0.25f * texel / range, slope, i, picture, table, split);
        if (lit >= 0.0f) {
            return lit;
        }
    }
    return -1.0f;
}

fragment float4 fs_main(Screen corner [[stage_in]], constant S4_Pages& pages [[buffer(1)]], texture2d<float> picture [[texture(0)]], texture2d_array<float> table [[texture(1)]]) {
    int i = int(floor(corner.screen.x * 8.0f));
    if (i < 4) {
        float x = float(2.5f);
        if (i == 0) {
            x = 0.2f;
        }
        if (i == 1) {
            x = 1.2f;
        }
        if (i == 2) {
            x = 0.9375f;
        }
        return grey(visible(pages, float3(x, 0.3f, 0.6f), float3(0.0f, 0.0f, 1.0f), 10.0f, 0.001f, 3, picture, table, false));
    }
    float t = pages.near_levels[0].w;
    float2 q = float2(-0.2f, 0.3f);
    if (i == 4) {
        q = float2(1.2f, 126.5f * t);
    }
    if (i == 5) {
        q = float2(1.2f, 127.0f * t);
    }
    if (i == 6) {
        q = float2(128.0f * t, 127.0f * t);
    }
    return grey(filtered(pages, q, 0.4f, float2(0.0f), 0, picture, table, false));
}

)");

} // namespace sun

namespace lamps {

inline constexpr const char* kVertex = R"(
struct Screen {
    vec4 position;
    vec2 screen;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    Screen _tmp_return = Screen(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.screen;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Screen {
    vec4 position;
    vec2 screen;
};
struct S1_Seen {
    vec2 uv;
    float depth;
};
layout(std140) uniform U0 { vec4 u0[26]; };

uniform highp sampler2D tex0;

uniform highp sampler2DArray tex1;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec4 grey(float lit) {
    return vec4(vec3(((lit >= 0.0) ? lit : 0.125)), 1.0);
}

bool local_pages_is_finite(vec3 v_1) {
    return (max(max(abs(v_1.x), abs(v_1.y)), abs(v_1.z)) <= 3.4e38);
}

int side_of(vec3 d) {
    vec3 a_1 = abs(d);
    bool _e2 = local_pages_is_finite(d);
    if ((!(_e2) || (max(max(a_1.x, a_1.y), a_1.z) <= 0.0))) {
        return -1;
    }
    if (((a_1.x >= a_1.y) && (a_1.x >= a_1.z))) {
        return ((d.x >= 0.0) ? 0 : 1);
    }
    if ((a_1.y >= a_1.z)) {
        return ((d.y >= 0.0) ? 2 : 3);
    }
    return ((d.z >= 0.0) ? 4 : 5);
}

float local_pages_stored(vec4 u_layout, int layer, ivec2 texel_1, highp sampler2D atlas, highp sampler2DArray table_3) {
    if (((((((layer < 0) || (layer >= 16)) || (texel_1.x < 0)) || (texel_1.y < 0)) || (texel_1.x >= 16384)) || (texel_1.y >= 16384))) {
        return -1.0;
    }
    ivec2 page_var_3 = (texel_1 / ivec2(128));
    ivec2 inside = (texel_1 - (page_var_3 * 128));
    vec4 _e34 = texelFetch(table_3, ivec3(page_var_3, layer), 0);
    ivec4 entry_1 = ivec4(ivec4(floor(((_e34 * 255.0) + vec4(0.5)))));
    int place_7 = (entry_1.x + (entry_1.y * 256));
    int columns_1 = int(u_layout.x);
    int all_2 = int(u_layout.y);
    if (((((((columns_1 < 1) || (all_2 < 1)) || (entry_1.w < 128)) || (entry_1.z != 0)) || (place_7 >= int(u_layout.z))) || (place_7 >= (columns_1 * all_2)))) {
        return -1.0;
    }
    int top = (place_7 / columns_1);
    vec4 _e98 = texelFetch(atlas, ivec2((((place_7 - columns_1 * (place_7 / columns_1)) * 128) + inside.x), ((u_layout.w > 0.5) ? (((top * 128) + 127) - inside.y) : ((((all_2 - 1) - top) * 128) + inside.y))), 0);
    float z_2 = _e98.x;
    if (((z_2 >= 0.0) && (z_2 <= 1.0))) {
        return z_2;
    }
    return -1.0;
}

S1_Seen seen_from_buf0_(int side, vec3 d_1) {
    bool local_5 = false;
    vec4 lens = u0[(side + 3)];
    vec4 _e11 = u0[(side + 2)];
    float z_3 = dot(_e11.xyz, d_1);
    S1_Seen none = S1_Seen(vec2(0.0), -1.0);
    if (!((lens.w < 0.0))) {
        local_5 = !((((((z_3 >= lens.x) && (z_3 <= lens.y)) && (lens.x > 0.0)) && (lens.y > lens.x)) && (lens.z > 0.0)));
    } else {
        local_5 = true;
    }
    bool _e43 = local_5;
    if (_e43) {
        return none;
    }
    vec4 _e46 = u0[side];
    vec4 _e53 = u0[(side + 1)];
    vec2 uv_5 = (((vec2(dot(_e46.xyz, d_1), dot(_e53.xyz, d_1)) / vec2((z_3 * lens.z))) * 0.5) + vec2(0.5));
    float depth_1 = ((lens.y / (lens.y - lens.x)) * (1.0 - (lens.x / z_3)));
    bool _e77 = local_pages_is_finite(vec3(uv_5, depth_1));
    if (!(_e77)) {
        return none;
    }
    return S1_Seen(uv_5, max(depth_1, 0.0));
}

float local_pages_visible_buf1_(int first_1, vec3 place_4, float bias, highp sampler2D atlas_1, highp sampler2DArray table_4) {
    bool local_6 = false;
    int side_1 = 0;
    float result = 0.0;
    float weight = 0.0;
    int y = -1;
    int x_2 = 0;
    ivec2 tap = ivec2(0);
    int target = 0;
    float compare = 0.0;
    vec4 lamp = u0[first_1];
    vec4 u_layout_1 = u0[(first_1 + 1)];
    if (!(((lamp.w != 1.0) && (lamp.w != 2.0)))) {
        bool _e23 = local_pages_is_finite(place_4);
        local_6 = !(_e23);
    } else {
        local_6 = true;
    }
    bool _e26 = local_6;
    if ((_e26 || !(((bias >= 0.0) && (bias <= 0.05))))) {
        return -1.0;
    }
    vec3 delta = (place_4 - lamp.xyz);
    bool everywhere = (lamp.w == 2.0);
    if (everywhere) {
        int _e42 = side_of(delta);
        side_1 = _e42;
    }
    int _e43 = side_1;
    if ((_e43 < 0)) {
        return -1.0;
    }
    int _e49 = side_1;
    int from = ((first_1 + 2) + (_e49 * 4));
    S1_Seen _e53 = seen_from_buf0_(from, delta);
    if ((((((_e53.depth < 0.0) || (_e53.uv.x < 0.0)) || (_e53.uv.y < 0.0)) || (_e53.uv.x > 1.0)) || (_e53.uv.y > 1.0))) {
        return -1.0;
    }
    float radius = length(delta);
    vec2 middle_1 = ((_e53.uv * 16384.0) - vec2(0.5));
    ivec2 base_1 = ivec2(ivec2(floor(middle_1)));
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e226 = y;
            y = (_e226 + 1);
        }
        loop_init_3 = false;
        int _e95 = y;
        if ((_e95 < 3)) {
        } else {
            break;
        }
        {
            x_2 = -1;
            bool loop_init_4 = true;
            while(true) {
                if (!loop_init_4) {
                    int _e223 = x_2;
                    x_2 = (_e223 + 1);
                }
                loop_init_4 = false;
                int _e100 = x_2;
                if ((_e100 < 3)) {
                } else {
                    break;
                }
                {
                    int _e102 = x_2;
                    int _e103 = y;
                    tap = (base_1 + ivec2(_e102, _e103));
                    ivec2 _e109 = tap;
                    vec2 w_1 = max(vec2(0.0), (vec2(2.0) - abs((vec2(vec2(_e109)) - middle_1))));
                    float a_2 = (w_1.x * w_1.y);
                    if ((a_2 <= 0.0)) {
                        continue;
                    }
                    target = from;
                    compare = _e53.depth;
                    if (everywhere) {
                        ivec2 _e126 = tap;
                        vec2 q_4 = (((2.0 * (vec2(vec2(_e126)) + vec2(0.5))) / vec2(16384.0)) - vec2(1.0));
                        vec4 _e144 = u0[(from + 2)];
                        vec4 _e148 = u0[from];
                        vec4 _e157 = u0[(from + 1)];
                        vec3 ray = ((_e144.xyz + (_e148.xyz * q_4.x)) + (_e157.xyz * q_4.y));
                        int _e162 = side_of(ray);
                        if ((_e162 < 0)) {
                            return -1.0;
                        }
                        target = ((first_1 + 2) + (_e162 * 4));
                        int _e171 = target;
                        S1_Seen _e174 = seen_from_buf0_(_e171, (normalize(ray) * radius));
                        if ((_e174.depth < 0.0)) {
                            return -1.0;
                        }
                        compare = _e174.depth;
                        int _e180 = target;
                        if ((_e180 != from)) {
                            tap = ivec2(ivec2(clamp((_e174.uv * 16384.0), vec2(0.0), vec2(16383.0))));
                        }
                    }
                    int _e193 = target;
                    float _e198 = u0[(_e193 + 3)].w;
                    ivec2 _e200 = tap;
                    float _e201 = local_pages_stored(u_layout_1, int(_e198), _e200, atlas_1, table_4);
                    float _e204 = compare;
                    float _e207 = compare;
                    if (((_e201 < 0.0) || !(((_e204 >= 0.0) && (_e207 <= 1.0))))) {
                        return -1.0;
                    }
                    float _e214 = result;
                    float _e215 = compare;
                    result = (_e214 + (step((_e215 - bias), _e201) * a_2));
                    float _e220 = weight;
                    weight = (_e220 + a_2);
                }
            }
        }
    }
    float _e228 = weight;
    if ((_e228 > 0.0)) {
        float _e231 = result;
        float _e232 = weight;
        return (_e231 / _e232);
    }
    return -1.0;
}

void main() {
    Screen corner_1 = Screen(gl_FragCoord, _vs2fs_location0);
    vec3 place = vec3(0.0, 0.0, 1.0);
    int _e6 = int(floor((corner_1.screen.x * 8.0)));
    int i_6 = (_e6 - 4 * (_e6 / 4));
    if ((i_6 == 0)) {
        place = vec3(0.0078125, 0.0078125, -1.0);
    }
    if ((i_6 == 1)) {
        place = vec3(0.0234375, 0.0234375, -3.0);
    }
    if ((i_6 == 2)) {
        place = vec3(0.6, 0.6, -3.0);
    }
    vec3 _e33 = place;
    float _e37 = local_pages_visible_buf1_(0, _e33, 0.0, tex0, tex1);
    vec4 _e38 = grey(_e37);
    _fs2p_location0 = _e38;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Screen {
    float4 position [[position]];
    float2 screen [[user(locn0)]];
};

struct S1_Seen {
    float2 uv;
    float depth;
};

struct probe_vertex_in {
    float2 at [[attribute(0)]];
};

vertex Screen vs_main(probe_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Screen{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

inline __attribute__((always_inline)) float4 grey(float lit) {
    return float4(float3(select(0.125f, lit, lit >= 0.0f)), 1.0f);
}

inline __attribute__((always_inline)) bool local_pages_is_finite(float3 v) {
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
    int2 page_var = texel / 128;
    int2 inside = texel - page_var * 128;
    int4 entry = int4(int4(floor(table.read(uint2(page_var), uint(layer)) * 255.0f + 0.5f)));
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

inline __attribute__((always_inline)) S1_Seen seen_from_buf0(constant float4* rows, int side, float3 d) {
    float4 lens = rows[side + 3];
    float z = dot(rows[side + 2].xyz, d);
    S1_Seen none = S1_Seen{float2(0.0f), -1.0f};
    if ((lens.w < 0.0f) || (!(((((z >= lens.x) && (z <= lens.y)) && (lens.x > 0.0f)) && (lens.y > lens.x)) && (lens.z > 0.0f)))) {
        return none;
    }
    float2 uv = float2(dot(rows[side].xyz, d), dot(rows[side + 1].xyz, d)) / (z * lens.z) * 0.5f + 0.5f;
    float depth = lens.y / (lens.y - lens.x) * (1.0f - lens.x / z);
    if (!local_pages_is_finite(float3(uv, depth))) {
        return none;
    }
    return S1_Seen{uv, max(depth, 0.0f)};
}

inline __attribute__((always_inline)) float local_pages_visible_buf1(constant float4* rows, int first, float3 place, float bias_, texture2d<float> atlas, texture2d_array<float> table) {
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
    S1_Seen seen = seen_from_buf0(rows, from, delta);
    if (((((seen.depth < 0.0f) || (seen.uv.x < 0.0f)) || (seen.uv.y < 0.0f)) || (seen.uv.x > 1.0f)) || (seen.uv.y > 1.0f)) {
        return -1.0f;
    }
    float radius = length(delta);
    float2 middle = seen.uv * 16384.0f - 0.5f;
    int2 base = int2(int2(floor(middle)));
    float result = float(0.0f);
    float weight = float(0.0f);
    for (int y = (-1), y_end6 = 3; y < y_end6; y++) {
        for (int x = (-1), x_end7 = 3; x < x_end7; x++) {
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
                S1_Seen there = seen_from_buf0(rows, target, normalize(ray) * radius);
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

fragment float4 fs_main(Screen corner [[stage_in]], constant float4* rows [[buffer(1)]], texture2d<float> picture [[texture(0)]], texture2d_array<float> table [[texture(1)]]) {
    int i = int(floor(corner.screen.x * 8.0f)) % 4;
    float3 place = float3(0.0f, 0.0f, 1.0f);
    if (i == 0) {
        place = float3(0.0078125f, 0.0078125f, -1.0f);
    }
    if (i == 1) {
        place = float3(0.0234375f, 0.0234375f, -3.0f);
    }
    if (i == 2) {
        place = float3(0.6f, 0.6f, -3.0f);
    }
    return grey(local_pages_visible_buf1(rows, 0, place, 0.0f, picture, table));
}

)");

} // namespace lamps

namespace scene {

inline constexpr const char* kVertex = R"(
struct Box {
    mat4x4 to_clip;
    vec4 middle;
    vec4 x;
    vec4 y;
    vec4 z;
};
struct Corner {
    vec4 position;
    vec3 place;
    vec3 n;
};
layout(std140) uniform U0 { Box u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec3 _p2vs_location1;
smooth out vec3 _vs2fs_location0;
smooth out vec3 _vs2fs_location1;

void main() {
    vec3 at_2 = _p2vs_location0;
    vec3 n = _p2vs_location1;
    Box box = u0;
    vec3 place_9 = (((box.middle.xyz + (box.x.xyz * at_2.x)) + (box.y.xyz * at_2.y)) + (box.z.xyz * at_2.z));
    Corner _tmp_return = Corner((box.to_clip * vec4(place_9, 1.0)), place_9, (((normalize(box.x.xyz) * n.x) + (normalize(box.y.xyz) * n.y)) + (normalize(box.z.xyz) * n.z)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.place;
    _vs2fs_location1 = _tmp_return.n;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct S4_Pages {
    vec4 right;
    vec4 up;
    vec4 sun;
    vec4 range;
    vec4 source;
    vec4 u_layout;
    mat4x4 near_levels;
    mat4x4 far_levels;
};
struct Corner {
    vec4 position;
    vec3 place;
    vec3 n;
};
struct S3_Own {
    S4_Pages pages;
    vec4 eye;
};
layout(std140) uniform U1 { S3_Own u1; };

uniform highp sampler2D tex3;

uniform highp sampler2DArray tex5;

smooth in vec3 _vs2fs_location0;
smooth in vec3 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

bool is_finite(float x_1) {
    return (abs(x_1) <= 3.4e38);
}

bool are_finite(vec4 v) {
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool _e2 = is_finite(v.x);
    if (_e2) {
        bool _e6 = is_finite(v.y);
        local = _e6;
    } else {
        local = false;
    }
    bool _e8 = local;
    if (_e8) {
        bool _e12 = is_finite(v.z);
        local_1 = _e12;
    } else {
        local_1 = false;
    }
    bool _e14 = local_1;
    if (_e14) {
        bool _e18 = is_finite(v.w);
        local_2 = _e18;
    } else {
        local_2 = false;
    }
    bool _e20 = local_2;
    return _e20;
}

vec3 as_light(S4_Pages pages, vec3 place_1) {
    return vec3(dot(pages.right.xyz, place_1), dot(pages.up.xyz, place_1), dot(pages.sun.xyz, place_1));
}

float largest_texel(float distance_) {
    if ((distance_ <= 50.0)) {
        return 0.02;
    }
    if ((distance_ <= 400.0)) {
        return (0.02 + ((distance_ - 50.0) * 0.000114285715));
    }
    return (0.06 * (distance_ / 400.0));
}

vec4 level_of(S4_Pages pages_1, int i) {
    if ((i < 4)) {
        return pages_1.near_levels[i];
    }
    return pages_1.far_levels[(i - 4)];
}

bool is_inside(vec2 p, float edge) {
    return ((((p.x >= edge) && (p.y >= edge)) && (p.x < (128.0 - edge))) && (p.y < (128.0 - edge)));
}

int choose_level(S4_Pages pages_2, vec2 q_1, float distance_1, float footprint) {
    int first = -1;
    int best = -1;
    int i_1 = 0;
    bool _e5 = are_finite(vec4(q_1, distance_1, footprint));
    if (((!(_e5) || (distance_1 < 0.0)) || (footprint < 0.0))) {
        return -1;
    }
    float _e14 = largest_texel(distance_1);
    float wanted_var = min(footprint, _e14);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e43 = i_1;
            i_1 = (_e43 + 1);
        }
        loop_init = false;
        int _e23 = i_1;
        if ((_e23 < 8)) {
        } else {
            break;
        }
        {
            int _e25 = i_1;
            vec4 _e26 = level_of(pages_2, _e25);
            bool _e34 = is_inside((floor((q_1 / vec2(_e26.z))) - _e26.xy), 1.0);
            if (_e34) {
                int _e35 = first;
                if ((_e35 < 0)) {
                    int _e38 = i_1;
                    first = _e38;
                }
                if ((_e26.w <= wanted_var)) {
                    int _e41 = i_1;
                    best = _e41;
                }
            }
        }
    }
    int _e45 = best;
    int _e46 = first;
    int _e47 = best;
    return ((_e47 < 0) ? _e46 : _e45);
}

vec2 surface_slope(S4_Pages pages_3, vec3 n_1) {
    float range = (pages_3.range.y - pages_3.range.x);
    float facing = dot(n_1, pages_3.sun.xyz);
    if (((abs(facing) < 1e-7) || (range <= 0.0))) {
        return vec2(0.0);
    }
    vec2 slope_1 = ((vec2(dot(n_1, pages_3.right.xyz), dot(n_1, pages_3.up.xyz)) / vec2(facing)) / vec2(range));
    float steep = length(slope_1);
    bool _e30 = is_finite(steep);
    if (!(_e30)) {
        return vec2(0.0);
    }
    return (slope_1 * min(1.0, ((2.0 / range) / max(steep, 1e-12))));
}

int page_place(S4_Pages pages_4, ivec2 page_var, int level, highp sampler2DArray table) {
    vec4 _e4 = level_of(pages_4, level);
    bool _e10 = is_inside((vec2(vec2(page_var)) - _e4.xy), 0.0);
    if (!(_e10)) {
        return -1;
    }
    vec4 _e25 = texelFetch(table, ivec3(ivec2((page_var.x & 127), (page_var.y & 127)), (level + int(pages_4.sun.w))), 0);
    ivec4 entry = ivec4(ivec4(floor(((_e25 * 255.0) + vec4(0.5)))));
    int place_6 = (entry.x + (256 * entry.y));
    if ((((entry.w < 128) || (entry.z != 0)) || (place_6 >= int(pages_4.u_layout.z)))) {
        return -1;
    }
    return place_6;
}

float stored(S4_Pages pages_5, ivec2 texel, int place_2, highp sampler2D picture) {
    int columns = int(pages_5.u_layout.x);
    int rows = int(pages_5.u_layout.y);
    if (((columns < 1) || (rows < 1))) {
        return -1.0;
    }
    int row = (place_2 / columns);
    int y_2 = ((pages_5.u_layout.w > 0.5) ? (((row * 128) + 127) - texel.y) : ((((rows - 1) - row) * 128) + texel.y));
    vec4 _e42 = texelFetch(picture, ivec2((((place_2 - columns * (place_2 / columns)) * 128) + texel.x), y_2), 0);
    float z_1 = _e42.x;
    return (((z_1 >= 0.0) && (z_1 <= 1.0)) ? z_1 : -1.0);
}

float filtered(S4_Pages pages_6, vec2 q_2, float depth, vec2 slope, int level_1, highp sampler2D picture_1, highp sampler2DArray table_1, bool split) {
    int places[4] = int[4](-2, -2, -2, -2);
    int moving_places[4] = int[4](-2, -2, -2, -2);
    float sum = 0.0;
    float all_1 = 0.0;
    int i_2 = 0;
    float z = 0.0;
    if ((((pages_6.source.w == 1.0) != (false)) || (pages_6.source.w != floor(pages_6.source.w)))) {
        return -1.0;
    }
    vec4 _e25 = level_of(pages_6, level_1);
    bool _e33 = is_inside((floor((q_2 / vec2(_e25.z))) - _e25.xy), 1.0);
    if ((!(_e33) || !(((depth >= 0.0) && (depth <= 1.0))))) {
        return -1.0;
    }
    vec2 middle = ((q_2 / vec2(_e25.w)) - vec2(0.5));
    if (!(((abs(middle.x) <= 4194300.0) && (abs(middle.y) <= 4194300.0)))) {
        return -1.0;
    }
    ivec2 base = ivec2(ivec2(floor(middle)));
    ivec2 first_2 = (base - ivec2(1));
    ivec2 page_var_2 = ivec2(ivec2(floor((vec2(vec2(first_2)) / vec2(128.0)))));
    ivec2 start = (first_2 - (page_var_2 * 128));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e193 = i_2;
            i_2 = (_e193 + 1);
        }
        loop_init_1 = false;
        int _e96 = i_2;
        if ((_e96 < 16)) {
        } else {
            break;
        }
        {
            int _e98 = i_2;
            int _e101 = i_2;
            ivec2 by = ivec2((_e98 - 4 * (_e98 / 4)), (_e101 / 4));
            vec2 off = (vec2(vec2(((base + by) - ivec2(1)))) - middle);
            vec2 w = max(vec2(0.0), (vec2(2.0) - abs(off)));
            float a = (w.x * w.y);
            if ((a <= 0.0001)) {
                continue;
            }
            ivec2 at_4 = (start + by);
            ivec2 next = (at_4 / ivec2(128));
            int key = (next.x + (2 * next.y));
            int _e134 = places[key];
            if ((_e134 == -2)) {
                int _e139 = page_place(pages_6, (page_var_2 + next), level_1, table_1);
                places[key] = _e139;
                int _e141 = places[key];
                if ((_e141 < 0)) {
                    return -1.0;
                }
            }
            int _e149 = places[key];
            float _e150 = stored(pages_6, (at_4 - (next * 128)), _e149, picture_1);
            z = _e150;
            float _e152 = z;
            if ((_e152 < 0.0)) {
                return -1.0;
            }
            float _e181 = sum;
            float _e186 = z;
            sum = (_e181 + (step((depth + dot(slope, (off * _e25.w))), _e186) * a));
            float _e190 = all_1;
            all_1 = (_e190 + a);
        }
    }
    float _e195 = sum;
    float _e196 = all_1;
    float _e200 = all_1;
    return ((_e200 > 0.0) ? (_e195 / max(_e196, 0.0001)) : -1.0);
}

float visible(S4_Pages pages_7, vec3 place_3, vec3 n_2, float distance_2, float footprint_1, int tries, highp sampler2D picture_2, highp sampler2DArray table_2, bool split_1) {
    bool local_3 = false;
    bool local_4 = false;
    int i_3 = 0;
    float long_ = length(n_2);
    float range_1 = (pages_7.range.y - pages_7.range.x);
    if (!((pages_7.range.w < 0.5))) {
        bool _e25 = are_finite(vec4(place_3, footprint_1));
        local_3 = !(_e25);
    } else {
        local_3 = true;
    }
    bool _e28 = local_3;
    if (!(_e28)) {
        bool _e32 = is_finite(long_);
        local_4 = !(_e32);
    } else {
        local_4 = true;
    }
    bool _e35 = local_4;
    if ((_e35 || !(((long_ > 1e-7) && (range_1 > 0.0))))) {
        return -1.0;
    }
    vec3 normal = (n_2 / vec3(long_));
    vec3 _e46 = as_light(pages_7, place_3);
    if (((_e46.z < pages_7.range.x) || (_e46.z > pages_7.range.y))) {
        return -1.0;
    }
    int _e58 = choose_level(pages_7, _e46.xy, distance_2, footprint_1);
    if ((_e58 < 0)) {
        return -1.0;
    }
    vec2 _e62 = surface_slope(pages_7, normal);
    float back = (1.0 - clamp(dot(normal, pages_7.sun.xyz), 0.0, 1.0));
    int i_end5_ = min((_e58 + tries), 8);
    i_3 = _e58;
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e104 = i_3;
            i_3 = (_e104 + 1);
        }
        loop_init_2 = false;
        int _e75 = i_3;
        if ((_e75 < i_end5_)) {
        } else {
            break;
        }
        {
            int _e77 = i_3;
            vec4 _e78 = level_of(pages_7, _e77);
            float texel_2 = _e78.w;
            vec3 _e88 = as_light(pages_7, (place_3 + (normal * ((texel_2 * pages_7.range.z) * (0.35 + back)))));
            int _e99 = i_3;
            float _e100 = filtered(pages_7, _e88.xy, (((pages_7.range.y - _e88.z) / range_1) - ((0.25 * texel_2) / range_1)), _e62, _e99, picture_2, table_2, split_1);
            if ((_e100 >= 0.0)) {
                return _e100;
            }
        }
    }
    return -1.0;
}

float light(S3_Own own, vec3 place_5, vec3 n_3, float fallback, highp sampler2D picture_3, highp sampler2DArray table_5) {
    if ((own.pages.range.w < 0.5)) {
        return fallback;
    }
    vec3 p_1 = (place_5 * own.pages.right.w);
    float _e26 = visible(own.pages, (p_1 + own.eye.xyz), n_3, 1000000000.0, (length(p_1) * own.eye.w), 8, picture_3, table_5, false);
    return ((_e26 >= 0.0) ? _e26 : fallback);
}

void main() {
    Corner corner_2 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    S3_Own _e2 = u1;
    float _e9 = light(_e2, corner_2.place, normalize(corner_2.n), -1.0, tex3, tex5);
    _fs2p_location0 = vec4(max(_e9, 0.0), step(0.0, _e9), 0.5, 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S4_Pages {
    float4 right;
    float4 up;
    float4 sun;
    float4 range;
    float4 source;
    float4 layout;
    float4x4 near_levels;
    float4x4 far_levels;
};

struct Box {
    float4x4 to_clip;
    float4 middle;
    float4 x;
    float4 y;
    float4 z;
};

struct Corner {
    float4 position [[position]];
    float3 place [[user(locn0)]];
    float3 n [[user(locn1)]];
};

struct S3_Own {
    S4_Pages pages;
    float4 eye;
};

inline __attribute__((always_inline)) bool is_finite(float x) {
    return abs(x) <= 3.4e38f;
}

inline __attribute__((always_inline)) bool are_finite(float4 v) {
    return ((is_finite(v.x) && is_finite(v.y)) && is_finite(v.z)) && is_finite(v.w);
}

inline __attribute__((always_inline)) float3 as_light(S4_Pages pages, float3 place) {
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

inline __attribute__((always_inline)) float4 level_of(S4_Pages pages, int i) {
    if (i < 4) {
        return pages.near_levels[i];
    }
    return pages.far_levels[i - 4];
}

inline __attribute__((always_inline)) bool is_inside(float2 p, float edge) {
    return (((p.x >= edge) && (p.y >= edge)) && (p.x < 128.0f - edge)) && (p.y < 128.0f - edge);
}

inline __attribute__((always_inline)) int choose_level(S4_Pages pages, float2 q, float distance_, float footprint) {
    if (((!are_finite(float4(q, distance_, footprint))) || (distance_ < 0.0f)) || (footprint < 0.0f)) {
        return -1;
    }
    float wanted_var = min(footprint, largest_texel(distance_));
    int first = -1;
    int best = -1;
    for (int i = 0, i_end1 = 8; i < i_end1; i++) {
        float4 l = level_of(pages, i);
        if (is_inside(floor(q / l.z) - l.xy, 1.0f)) {
            if (first < 0) {
                first = i;
            }
            if (l.w <= wanted_var) {
                best = i;
            }
        }
    }
    return select(best, first, best < 0);
}

inline __attribute__((always_inline)) float2 surface_slope(S4_Pages pages, float3 n) {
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

inline __attribute__((always_inline)) int page_place(S4_Pages pages, int2 page_var, int level_, texture2d_array<float> table) {
    float4 l = level_of(pages, level_);
    if (!is_inside(float2(float2(page_var)) - l.xy, 0.0f)) {
        return -1;
    }
    int4 entry = int4(int4(floor(table.read(uint2(int2(page_var.x & 127, page_var.y & 127)), uint(level_ + int(pages.sun.w))) * 255.0f + 0.5f)));
    int place = entry.x + 256 * entry.y;
    if (((entry.w < 128) || (entry.z != 0)) || (place >= int(pages.layout.z))) {
        return -1;
    }
    return place;
}

inline __attribute__((always_inline)) float stored(S4_Pages pages, int2 texel, int place, texture2d<float> picture) {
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

inline __attribute__((always_inline)) float filtered(S4_Pages pages, float2 q, float depth, float2 slope, int level_, texture2d<float> picture, texture2d_array<float> table, bool split) {
    if (((pages.source.w == 1.0f) != (false)) || (pages.source.w != floor(pages.source.w))) {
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
    int2 page_var = int2(int2(floor(float2(float2(first)) / 128.0f)));
    int2 start = first - page_var * 128;
    int places[4];
    for (int i_2 = 0; i_2 < 4; i_2++) { places[i_2] = -2; }
    int moving_places[4];
    for (int i_3 = 0; i_3 < 4; i_3++) { moving_places[i_3] = -2; }
    float sum = float(0.0f);
    float all_ = float(0.0f);
    for (int i = 0, i_end4 = 16; i < i_end4; i++) {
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
            places[key] = page_place(pages, page_var + next, level_, table);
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

inline __attribute__((always_inline)) float visible(S4_Pages pages, float3 place, float3 n, float distance_, float footprint, int tries, texture2d<float> picture, texture2d_array<float> table, bool split) {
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
    for (int i = level_, i_end5 = min(level_ + tries, 8); i < i_end5; i++) {
        float texel = level_of(pages, i).w;
        float3 p = as_light(pages, place + normal * (texel * pages.range.z * (0.35f + back)));
        float lit = filtered(pages, p.xy, (pages.range.y - p.z) / range - 0.25f * texel / range, slope, i, picture, table, split);
        if (lit >= 0.0f) {
            return lit;
        }
    }
    return -1.0f;
}

struct box_vertex_in {
    float3 at [[attribute(0)]];
    float3 n [[attribute(1)]];
};

vertex Corner vs_main(box_vertex_in in_ [[stage_in]], constant Box& box [[buffer(1)]]) {
    float3 at = in_.at;
    float3 n = in_.n;
    float3 place = box.middle.xyz + box.x.xyz * at.x + box.y.xyz * at.y + box.z.xyz * at.z;
    return Corner{box.to_clip * float4(place, 1.0f), place, normalize(box.x.xyz) * n.x + normalize(box.y.xyz) * n.y + normalize(box.z.xyz) * n.z};
}

inline __attribute__((always_inline)) float light(S3_Own own, float3 place, float3 n, float fallback, texture2d<float> picture, texture2d_array<float> table) {
    if (own.pages.range.w < 0.5f) {
        return fallback;
    }
    float3 p = place * own.pages.right.w;
    float lit = visible(own.pages, p + own.eye.xyz, n, 1000000000.0f, length(p) * own.eye.w, 8, picture, table, false);
    return select(fallback, lit, lit >= 0.0f);
}

fragment float4 fs_main(Corner corner [[stage_in]], constant S3_Own& own [[buffer(2)]], texture2d<float> picture [[texture(3)]], texture2d_array<float> table [[texture(5)]]) {
    float lit = light(own, corner.place, normalize(corner.n), -1.0f, picture, table);
    return float4(max(lit, 0.0f), step(0.0f, lit), 0.5f, 1.0f);
}

)");

} // namespace scene

namespace shade {

inline constexpr const char* kVertex = R"(
struct Box {
    mat4x4 to_clip;
    vec4 middle;
    vec4 x;
    vec4 y;
    vec4 z;
};
struct Corner {
    vec4 position;
    vec3 place;
    vec3 n;
};
layout(std140) uniform U0 { Box u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec3 _p2vs_location1;
smooth out vec3 _vs2fs_location0;
smooth out vec3 _vs2fs_location1;

void main() {
    vec3 at_2 = _p2vs_location0;
    vec3 n = _p2vs_location1;
    Box box = u0;
    vec3 place_9 = (((box.middle.xyz + (box.x.xyz * at_2.x)) + (box.y.xyz * at_2.y)) + (box.z.xyz * at_2.z));
    Corner _tmp_return = Corner((box.to_clip * vec4(place_9, 1.0)), place_9, (((normalize(box.x.xyz) * n.x) + (normalize(box.y.xyz) * n.y)) + (normalize(box.z.xyz) * n.z)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.place;
    _vs2fs_location1 = _tmp_return.n;
    return;
}
)";

inline constexpr const char* kFragment = R"(
void main() {
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Box {
    float4x4 to_clip;
    float4 middle;
    float4 x;
    float4 y;
    float4 z;
};

struct Corner {
    float4 position [[position]];
    float3 place [[user(locn0)]];
    float3 n [[user(locn1)]];
};

struct box_vertex_in {
    float3 at [[attribute(0)]];
    float3 n [[attribute(1)]];
};

vertex Corner vs_main(box_vertex_in in_ [[stage_in]], constant Box& box [[buffer(1)]]) {
    float3 at = in_.at;
    float3 n = in_.n;
    float3 place = box.middle.xyz + box.x.xyz * at.x + box.y.xyz * at.y + box.z.xyz * at.z;
    return Corner{box.to_clip * float4(place, 1.0f), place, normalize(box.x.xyz) * n.x + normalize(box.y.xyz) * n.y + normalize(box.z.xyz) * n.z};
}

fragment void fs_main() {
}

)");

} // namespace shade

namespace squeezed {

inline constexpr const char* kVertex = R"(
struct Screen {
    vec4 position;
    vec2 screen;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at_1 = _p2vs_location0;
    Screen _tmp_return = Screen(vec4(at_1, 0.0, 1.0), ((at_1 * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.screen;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Screen {
    vec4 position;
    vec2 screen;
};
struct S4_Pages {
    vec4 right;
    vec4 up;
    vec4 sun;
    vec4 range;
    vec4 source;
    vec4 u_layout;
    mat4x4 near_levels;
    mat4x4 far_levels;
};
struct S3_View {
    mat4x4 from_clip;
    vec4 eye;
    vec4 right;
    vec4 up;
    vec4 sun;
    vec4 range;
    vec4 source;
    mat4x4 near_levels;
    mat4x4 far_levels;
    vec4 grid;
};
struct S3_Shown {
    vec4 place;
    vec2 uv;
    float depth;
};
layout(std140) uniform U0 { S3_View u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

bool is_finite(float x_1) {
    return (abs(x_1) <= 3.4e38);
}

bool are_finite(vec4 v) {
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool _e2 = is_finite(v.x);
    if (_e2) {
        bool _e6 = is_finite(v.y);
        local = _e6;
    } else {
        local = false;
    }
    bool _e8 = local;
    if (_e8) {
        bool _e12 = is_finite(v.z);
        local_1 = _e12;
    } else {
        local_1 = false;
    }
    bool _e14 = local_1;
    if (_e14) {
        bool _e18 = is_finite(v.w);
        local_2 = _e18;
    } else {
        local_2 = false;
    }
    bool _e20 = local_2;
    return _e20;
}

vec3 as_light(S4_Pages pages, vec3 place_1) {
    return vec3(dot(pages.right.xyz, place_1), dot(pages.up.xyz, place_1), dot(pages.sun.xyz, place_1));
}

float largest_texel(float distance_) {
    if ((distance_ <= 50.0)) {
        return 0.02;
    }
    if ((distance_ <= 400.0)) {
        return (0.02 + ((distance_ - 50.0) * 0.000114285715));
    }
    return (0.06 * (distance_ / 400.0));
}

vec4 level_of(S4_Pages pages_1, int i) {
    if ((i < 4)) {
        return pages_1.near_levels[i];
    }
    return pages_1.far_levels[(i - 4)];
}

bool is_inside(vec2 p, float edge) {
    return ((((p.x >= edge) && (p.y >= edge)) && (p.x < (128.0 - edge))) && (p.y < (128.0 - edge)));
}

int choose_level(S4_Pages pages_2, vec2 q_1, float distance_1, float footprint) {
    int first = -1;
    int best = -1;
    int i_1 = 0;
    bool _e5 = are_finite(vec4(q_1, distance_1, footprint));
    if (((!(_e5) || (distance_1 < 0.0)) || (footprint < 0.0))) {
        return -1;
    }
    float _e14 = largest_texel(distance_1);
    float wanted_var = min(footprint, _e14);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e43 = i_1;
            i_1 = (_e43 + 1);
        }
        loop_init = false;
        int _e23 = i_1;
        if ((_e23 < 8)) {
        } else {
            break;
        }
        {
            int _e25 = i_1;
            vec4 _e26 = level_of(pages_2, _e25);
            bool _e34 = is_inside((floor((q_1 / vec2(_e26.z))) - _e26.xy), 1.0);
            if (_e34) {
                int _e35 = first;
                if ((_e35 < 0)) {
                    int _e38 = i_1;
                    first = _e38;
                }
                if ((_e26.w <= wanted_var)) {
                    int _e41 = i_1;
                    best = _e41;
                }
            }
        }
    }
    int _e45 = best;
    int _e46 = first;
    int _e47 = best;
    return ((_e47 < 0) ? _e46 : _e45);
}

S4_Pages pages_of(S3_View view) {
    return S4_Pages(view.right, view.up, view.sun, view.range, view.source, vec4(0.0), view.near_levels, view.far_levels);
}

S3_Shown shown(S3_View view_1, vec2 screen, highp sampler2D depths) {
    vec2 size = view_1.source.xy;
    vec2 pixel = clamp(floor(((screen + (view_1.grid.zw / view_1.grid.xy)) * size)), vec2(0.0), (size - vec2(1.0)));
    vec2 uv_10_ = ((pixel + vec2(0.5)) / size);
    vec4 _e39 = texelFetch(depths, ivec2(ivec2(vec2(pixel.x, ((view_1.source.w > 0.5) ? ((size.y - 1.0) - pixel.y) : pixel.y)))), 0);
    float depth_11_ = _e39.x;
    S3_Shown nothing = S3_Shown(vec4(0.0), uv_10_, depth_11_);
    if (!(((depth_11_ >= 0.0) && (depth_11_ < 1.0)))) {
        return nothing;
    }
    S4_Pages _e50 = pages_of(view_1);
    mat4x4 from_clip_9_ = view_1.from_clip;
    vec4 h = (from_clip_9_ * vec4(((uv_10_ * 2.0) - vec2(1.0)), ((_e50.source.z > 0.5) ? depth_11_ : ((2.0 * depth_11_) - 1.0)), 1.0));
    bool _e69 = are_finite(h);
    if ((!(_e69) || (h.w <= 1e-8))) {
        return nothing;
    }
    return S3_Shown(vec4((h.xyz / vec3(h.w)), 1.0), uv_10_, depth_11_);
}

float byte(uint bits, uint i_4) {
    return (float(int(((bits >> uint((i_4 * 8u))) & 255u))) / 255.0);
}

vec4 encoded(int x_3, int y_1, int level_2, int layer_1) {
    uint bits_1 = ((((2147483648u | uint(x_3)) | (uint(y_1) << 11u)) | (uint(level_2) << 22u)) | (uint(layer_1) << 27u));
    float _e20 = byte(bits_1, 0u);
    float _e22 = byte(bits_1, 1u);
    float _e24 = byte(bits_1, 2u);
    float _e26 = byte(bits_1, 3u);
    return vec4(_e20, _e22, _e24, _e26);
}

vec4 page_for(S3_View view_2, vec3 q_3, float distance_3, float footprint_2) {
    bool _e5 = are_finite(vec4(q_3, footprint_2));
    if (((!(_e5) || (q_3.z < view_2.range.x)) || (q_3.z > view_2.range.y))) {
        return vec4(0.0);
    }
    S4_Pages _e19 = pages_of(view_2);
    int _e21 = choose_level(_e19, q_3.xy, distance_3, footprint_2);
    if ((_e21 < 0)) {
        return vec4(0.0);
    }
    vec4 _e27 = level_of(_e19, _e21);
    ivec2 page_var_4 = ivec2(ivec2(floor((q_3.xy / vec2(_e27.z)))));
    vec4 _e41 = encoded((page_var_4.x & 127), (page_var_4.y & 127), 0, _e21);
    return _e41;
}

void main() {
    Screen corner_3 = Screen(gl_FragCoord, _vs2fs_location0);
    S3_View view_12_ = u0;
    S3_Shown _e5 = shown(view_12_, corner_3.screen, tex0);
    if ((_e5.place.w < 0.5)) {
        _fs2p_location0 = vec4(0.0);
        return;
    }
    vec3 place_13_ = (_e5.place.xyz * 4.0);
    vec3 p_14_ = (place_13_ * view_12_.eye.x);
    S4_Pages _e19 = pages_of(view_12_);
    vec3 _e20 = as_light(_e19, p_14_);
    vec3 q_15_ = (_e20 + vec3(view_12_.right.w, view_12_.up.w, view_12_.sun.w));
    vec4 _e34 = page_for(view_12_, q_15_, 1000000000.0, (length(p_14_) * view_12_.eye.y));
    _fs2p_location0 = _e34;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Screen {
    float4 position [[position]];
    float2 screen [[user(locn0)]];
};

struct S4_Pages {
    float4 right;
    float4 up;
    float4 sun;
    float4 range;
    float4 source;
    float4 layout;
    float4x4 near_levels;
    float4x4 far_levels;
};

struct S3_View {
    float4x4 from_clip;
    float4 eye;
    float4 right;
    float4 up;
    float4 sun;
    float4 range;
    float4 source;
    float4x4 near_levels;
    float4x4 far_levels;
    float4 grid;
};

struct S3_Shown {
    float4 place;
    float2 uv;
    float depth;
};

struct view_vertex_in {
    float2 at [[attribute(0)]];
};

vertex Screen vs_main(view_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Screen{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

inline __attribute__((always_inline)) bool is_finite(float x) {
    return abs(x) <= 3.4e38f;
}

inline __attribute__((always_inline)) bool are_finite(float4 v) {
    return ((is_finite(v.x) && is_finite(v.y)) && is_finite(v.z)) && is_finite(v.w);
}

inline __attribute__((always_inline)) float3 as_light(S4_Pages pages, float3 place) {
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

inline __attribute__((always_inline)) float4 level_of(S4_Pages pages, int i) {
    if (i < 4) {
        return pages.near_levels[i];
    }
    return pages.far_levels[i - 4];
}

inline __attribute__((always_inline)) bool is_inside(float2 p, float edge) {
    return (((p.x >= edge) && (p.y >= edge)) && (p.x < 128.0f - edge)) && (p.y < 128.0f - edge);
}

inline __attribute__((always_inline)) int choose_level(S4_Pages pages, float2 q, float distance_, float footprint) {
    if (((!are_finite(float4(q, distance_, footprint))) || (distance_ < 0.0f)) || (footprint < 0.0f)) {
        return -1;
    }
    float wanted_var = min(footprint, largest_texel(distance_));
    int first = -1;
    int best = -1;
    for (int i = 0, i_end1 = 8; i < i_end1; i++) {
        float4 l = level_of(pages, i);
        if (is_inside(floor(q / l.z) - l.xy, 1.0f)) {
            if (first < 0) {
                first = i;
            }
            if (l.w <= wanted_var) {
                best = i;
            }
        }
    }
    return select(best, first, best < 0);
}

inline __attribute__((always_inline)) float4 from_screen(S4_Pages pages, float4x4 from_clip, float2 uv, float depth) {
    return from_clip * float4(uv * 2.0f - 1.0f, select(2.0f * depth - 1.0f, depth, pages.source.z > 0.5f), 1.0f);
}

inline __attribute__((always_inline)) S4_Pages pages_of(S3_View view) {
    return S4_Pages{view.right, view.up, view.sun, view.range, view.source, float4(0.0f), view.near_levels, view.far_levels};
}

inline __attribute__((always_inline)) S3_Shown shown(S3_View view, float2 screen, texture2d<float> depths) {
    float2 size_ = view.source.xy;
    float2 pixel = clamp(floor((screen + view.grid.zw / view.grid.xy) * size_), float2(0.0f), size_ - 1.0f);
    float2 uv = (pixel + 0.5f) / size_;
    float depth = depths.read(uint2(int2(int2(float2(pixel.x, select(pixel.y, size_.y - 1.0f - pixel.y, view.source.w > 0.5f)))))).x;
    S3_Shown nothing = S3_Shown{float4(0.0f), uv, depth};
    if (!((depth >= 0.0f) && (depth < 1.0f))) {
        return nothing;
    }
    float4 h = from_screen(pages_of(view), view.from_clip, uv, depth);
    if ((!are_finite(h)) || (h.w <= 1e-8f)) {
        return nothing;
    }
    return S3_Shown{float4(h.xyz / h.w, 1.0f), uv, depth};
}

inline __attribute__((always_inline)) float byte(uint bits, uint i) {
    return float(int((bits >> (i * uint(8))) & uint(255))) / 255.0f;
}

inline __attribute__((always_inline)) float4 encoded(int x, int y, int level_, int layer) {
    uint bits = (((uint(2147483648u) | uint(x)) | (uint(y) << uint(11))) | (uint(level_) << uint(22))) | (uint(layer) << uint(27));
    return float4(byte(bits, uint(0)), byte(bits, uint(1)), byte(bits, uint(2)), byte(bits, uint(3)));
}

inline __attribute__((always_inline)) float4 page_for(S3_View view, float3 q, float distance_, float footprint) {
    if (((!are_finite(float4(q, footprint))) || (q.z < view.range.x)) || (q.z > view.range.y)) {
        return float4(0.0f);
    }
    S4_Pages pages = pages_of(view);
    int level_ = choose_level(pages, q.xy, distance_, footprint);
    if (level_ < 0) {
        return float4(0.0f);
    }
    int2 page_var = int2(int2(floor(q.xy / level_of(pages, level_).z)));
    return encoded(page_var.x & 127, page_var.y & 127, 0, level_);
}

inline __attribute__((always_inline)) float4 wanted(S3_View view, float3 place) {
    float3 p = place * view.eye.x;
    float3 q = as_light(pages_of(view), p) + float3(view.right.w, view.up.w, view.sun.w);
    return page_for(view, q, 1000000000.0f, length(p) * view.eye.y);
}

fragment float4 fs_main(Screen corner [[stage_in]], constant S3_View& view [[buffer(1)]], texture2d<float> depths [[texture(0)]]) {
    S3_Shown shown_var = shown(view, corner.screen, depths);
    if (shown_var.place.w < 0.5f) {
        return float4(0.0f);
    }
    return wanted(view, shown_var.place.xyz * 4.0f);
}

)");

} // namespace squeezed

namespace texture_page {

inline constexpr const char* kVertex = R"(
struct All {
    vec4 position;
};
void main() {
    uint i_in = uint(gl_VertexID);
    int i_6 = int(i_in);
    All _tmp_return = All(vec4(((float(((i_6 << 1u) & 2)) * 2.0) - 1.0), ((float((i_6 & 2)) * 2.0) - 1.0), 0.0, 1.0));
    gl_Position = _tmp_return.position;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Asked {
    vec4 at;
};
layout(std140) uniform U0 { Asked u0; };

layout(location = 0) out vec4 _fs2p_location0;

float byte(uint bits, uint i_4) {
    return (float(int(((bits >> uint((i_4 * 8u))) & 255u))) / 255.0);
}

vec4 encoded(int x_3, int y_1, int level_2, int layer_1) {
    uint bits_1 = ((((2147483648u | uint(x_3)) | (uint(y_1) << 11u)) | (uint(level_2) << 22u)) | (uint(layer_1) << 27u));
    float _e20 = byte(bits_1, 0u);
    float _e22 = byte(bits_1, 1u);
    float _e24 = byte(bits_1, 2u);
    float _e26 = byte(bits_1, 3u);
    return vec4(_e20, _e22, _e24, _e26);
}

bool is_number(float x_4) {
    return (abs(x_4) <= 3.4e38);
}

float wrapped(float x_5, int mode) {
    if ((mode == 1)) {
        return fract(x_5);
    }
    if ((mode == 2)) {
        return (1.0 - abs(((fract((x_5 * 0.5)) * 2.0) - 1.0)));
    }
    return x_5;
}

vec4 page(vec2 uv, int level_3, int layer_2, ivec2 tiles, ivec2 modes) {
    bool local_7 = false;
    vec4 none = vec4(0.0);
    bool _e8 = is_number(uv.x);
    if (!(!(_e8))) {
        bool _e14 = is_number(uv.y);
        local_7 = !(_e14);
    } else {
        local_7 = true;
    }
    bool _e17 = local_7;
    if (_e17) {
        return none;
    }
    if (((((modes.x < 0) || (modes.x > 2)) || (modes.y < 0)) || (modes.y > 2))) {
        return none;
    }
    if (((((tiles.x <= 0) || (tiles.y <= 0)) || (tiles.x > 2048)) || (tiles.y > 2048))) {
        return none;
    }
    if (((((level_3 < 0) || (level_3 >= 31)) || (layer_2 < 0)) || (layer_2 >= 16))) {
        return none;
    }
    float _e61 = wrapped(uv.x, modes.x);
    float _e64 = wrapped(uv.y, modes.y);
    vec2 at_5 = clamp(vec2(_e61, _e64), vec2(0.0), vec2(1.0));
    int size_1 = (1 << uint(level_3));
    int across = (((tiles.x + size_1) - 1) / size_1);
    int down = (((tiles.y + size_1) - 1) / size_1);
    vec4 _e100 = encoded(min(int(floor((at_5.x * float(across)))), (across - 1)), min(int(floor((at_5.y * float(down)))), (down - 1)), level_3, layer_2);
    return _e100;
}

void main() {
    Asked asked = u0;
    vec2 uv_5 = asked.at.xy;
    if (((((uv_5.x < 0.0) || (uv_5.y < 0.0)) || (uv_5.x > 1.0)) || (uv_5.y > 1.0))) {
        _fs2p_location0 = vec4(0.0);
        return;
    }
    vec4 _e31 = page(uv_5, int(asked.at.z), int(asked.at.w), ivec2(8), ivec2(0));
    _fs2p_location0 = _e31;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct All {
    float4 position [[position]];
};

struct Asked {
    float4 at;
};

inline __attribute__((always_inline)) float byte(uint bits, uint i) {
    return float(int((bits >> (i * uint(8))) & uint(255))) / 255.0f;
}

inline __attribute__((always_inline)) float4 encoded(int x, int y, int level_, int layer) {
    uint bits = (((uint(2147483648u) | uint(x)) | (uint(y) << uint(11))) | (uint(level_) << uint(22))) | (uint(layer) << uint(27));
    return float4(byte(bits, uint(0)), byte(bits, uint(1)), byte(bits, uint(2)), byte(bits, uint(3)));
}

vertex All vs_main(uint i_in [[vertex_id]]) {
    int i = int(i_in);
    return All{float4(float((i << 1) & 2) * 2.0f - 1.0f, float(i & 2) * 2.0f - 1.0f, 0.0f, 1.0f)};
}

inline __attribute__((always_inline)) bool is_number(float x) {
    return abs(x) <= 3.4e38f;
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

inline __attribute__((always_inline)) float4 page(float2 uv, int level_, int layer, int2 tiles, int2 modes) {
    float4 none = float4(0.0f);
    if ((!is_number(uv.x)) || (!is_number(uv.y))) {
        return none;
    }
    if ((((modes.x < 0) || (modes.x > 2)) || (modes.y < 0)) || (modes.y > 2)) {
        return none;
    }
    if ((((tiles.x <= 0) || (tiles.y <= 0)) || (tiles.x > 2048)) || (tiles.y > 2048)) {
        return none;
    }
    if ((((level_ < 0) || (level_ >= 31)) || (layer < 0)) || (layer >= 16)) {
        return none;
    }
    float2 at = clamp(float2(wrapped(uv.x, modes.x), wrapped(uv.y, modes.y)), float2(0.0f), float2(1.0f));
    int size_ = 1 << level_;
    int across = (tiles.x + size_ - 1) / size_;
    int down = (tiles.y + size_ - 1) / size_;
    return encoded(min(int(floor(at.x * float(across))), across - 1), min(int(floor(at.y * float(down))), down - 1), level_, layer);
}

fragment float4 fs_main(constant Asked& asked [[buffer(1)]]) {
    float2 uv = asked.at.xy;
    if ((((uv.x < 0.0f) || (uv.y < 0.0f)) || (uv.x > 1.0f)) || (uv.y > 1.0f)) {
        return float4(0.0f);
    }
    return page(uv, int(asked.at.z), int(asked.at.w), int2(8), int2(0));
}

)");

} // namespace texture_page

namespace colours {

inline constexpr const char* kVertex = R"(
struct All {
    vec4 position;
};
void main() {
    uint i_in = uint(gl_VertexID);
    int i_6 = int(i_in);
    All _tmp_return = All(vec4(((float(((i_6 << 1u) & 2)) * 2.0) - 1.0), ((float((i_6 & 2)) * 2.0) - 1.0), 0.0, 1.0));
    gl_Position = _tmp_return.position;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct All {
    vec4 position;
};
struct S5_Page {
    vec2 uv;
    vec2 scale;
    int layer;
    int level;
};
struct Colours {
    vec4 first;
    vec4 second;
    vec4 third;
    vec4 fourth;
    vec4 how;
    vec4 modes;
    vec4 steps;
    vec4 other;
    vec4 texels;
};
layout(std140) uniform U0 { Colours u0; };

uniform highp sampler2DArray tex0;

uniform highp sampler2DArray tex1;

layout(location = 0) out vec4 _fs2p_location0;

bool is_small(float x_6) {
    return (abs(x_6) <= 100000000.0);
}

bool are_small(vec2 v_2) {
    bool local_8 = false;
    bool _e2 = is_small(v_2.x);
    if (_e2) {
        bool _e6 = is_small(v_2.y);
        local_8 = _e6;
    } else {
        local_8 = false;
    }
    bool _e8 = local_8;
    return _e8;
}

float way_of(float x_7, int mode_1) {
    if ((mode_1 == 0)) {
        return (((x_7 > 0.0) && (x_7 < 1.0)) ? 1.0 : 0.0);
    }
    return (((mode_1 == 2) && (fract((x_7 * 0.5)) >= 0.5)) ? -1.0 : 1.0);
}

vec4 colour_of(highp sampler2DArray atlas_2, S5_Page page_var_1, vec2 x_step, vec2 y_step, vec4 other) {
    if ((page_var_1.layer < 0)) {
        return other;
    }
    vec4 _e15 = textureGrad(atlas_2, vec3(page_var_1.uv, page_var_1.layer), (x_step * page_var_1.scale), (y_step * page_var_1.scale));
    return _e15;
}

float virtual_pages_wrapped(float x_8, int mode_2) {
    if ((mode_2 == 1)) {
        return fract(x_8);
    }
    if ((mode_2 == 2)) {
        return (1.0 - abs(((fract((x_8 * 0.5)) * 2.0) - 1.0)));
    }
    return x_8;
}

S5_Page page_of(highp sampler2DArray atlas_3, highp sampler2DArray table_6, vec2 uv_1, int layer_3, float rim, ivec2 modes_1) {
    bool local_9 = false;
    S5_Page none_1 = S5_Page(vec2(0.5), vec2(0.0), -1, -1);
    ivec2 tiles_1 = ivec2(uvec2(textureSize(table_6, 0).xy));
    if (!((layer_3 < 0))) {
        local_9 = (layer_3 >= int(uint(textureSize(table_6, 0).z)));
    } else {
        local_9 = true;
    }
    bool _e24 = local_9;
    if (((_e24 || (tiles_1.x <= 0)) || (tiles_1.y <= 0))) {
        return none_1;
    }
    float _e35 = virtual_pages_wrapped(uv_1.x, modes_1.x);
    float _e38 = virtual_pages_wrapped(uv_1.y, modes_1.y);
    vec2 at_6 = clamp(vec2(_e35, _e38), vec2(0.0), vec2(0.99999994));
    vec4 found = texelFetch(table_6, ivec3(min(max(ivec2(ivec2((at_6 * vec2(vec2(tiles_1))))), ivec2(0)), (tiles_1 - ivec2(1))), layer_3), 0);
    ivec4 number = ivec4(ivec4(floor(((found * 255.0) + vec4(0.5)))));
    if ((number.w < 128)) {
        return none_1;
    }
    int place_8 = (number.x + (256 * number.y));
    ivec2 texels_1 = ivec2(uvec2(textureSize(atlas_3, 0).xy));
    if ((((place_8 >= int(uint(textureSize(atlas_3, 0).z))) || (texels_1.x <= 0)) || (texels_1.y <= 0))) {
        return none_1;
    }
    vec2 across_1 = (vec2(vec2(tiles_1)) / vec2(exp2(float(number.z))));
    vec2 edge_1 = (vec2(((rim > 0.0) ? rim : 0.5)) / vec2(vec2(texels_1)));
    if (((edge_1.x >= 0.5) || (edge_1.y >= 0.5))) {
        return none_1;
    }
    return S5_Page(mix(edge_1, (vec2(1.0) - edge_1), fract((at_6 * across_1))), ((vec2(1.0) - (2.0 * edge_1)) * across_1), place_8, number.z);
}

vec4 between_levels(highp sampler2DArray atlas_4, highp sampler2DArray table_7, vec2 uv_2, int layer_4, float rim_1, vec4 other_1, vec2 x_step_1, vec2 y_step_1, float level_4, int levels, ivec2 modes_2) {
    bool local_10 = false;
    bool local_11 = false;
    bool local_12 = false;
    bool local_13 = false;
    bool _e12 = are_small(uv_2);
    if (!(!(_e12))) {
        bool _e17 = are_small(x_step_1);
        local_10 = !(_e17);
    } else {
        local_10 = true;
    }
    bool _e20 = local_10;
    if (!(_e20)) {
        bool _e24 = are_small(y_step_1);
        local_11 = !(_e24);
    } else {
        local_11 = true;
    }
    bool _e27 = local_11;
    if (!(_e27)) {
        bool _e31 = is_small(rim_1);
        local_12 = !(_e31);
    } else {
        local_12 = true;
    }
    bool _e34 = local_12;
    if (!(_e34)) {
        bool _e38 = is_small(level_4);
        local_13 = !(_e38);
    } else {
        local_13 = true;
    }
    bool _e41 = local_13;
    if (_e41) {
        return other_1;
    }
    int all_3 = int(uint(textureSize(table_7, 0).z));
    if (((((levels < 1) || (levels > 30)) || (layer_4 < 0)) || (all_3 < levels))) {
        return other_1;
    }
    if (((layer_4 >= (all_3 / levels)) || ((all_3 - levels * (all_3 / levels)) != 0))) {
        return other_1;
    }
    float l = clamp(level_4, 0.0, float((levels - 1)));
    int fine = int(floor(l));
    int coarse = min((fine + 1), (levels - 1));
    float _e74 = way_of(uv_2.x, modes_2.x);
    float _e77 = way_of(uv_2.y, modes_2.y);
    vec2 way = vec2(_e74, _e77);
    S5_Page _e81 = page_of(atlas_4, table_7, uv_2, ((layer_4 * levels) + fine), rim_1, modes_2);
    vec4 _e84 = colour_of(atlas_4, _e81, (x_step_1 * way), (y_step_1 * way), other_1);
    if ((coarse == fine)) {
        return _e84;
    }
    S5_Page _e88 = page_of(atlas_4, table_7, uv_2, ((layer_4 * levels) + coarse), rim_1, modes_2);
    vec4 _e91 = colour_of(atlas_4, _e88, (x_step_1 * way), (y_step_1 * way), other_1);
    return mix(_e84, _e91, (l - float(fine)));
}

vec4 along_pixel(highp sampler2DArray atlas_5, highp sampler2DArray table_8, vec2 uv_3, int layer_5, float rim_2, vec4 other_2, vec2 x_step_2, vec2 y_step_2, vec2 texels, float bias_1, int levels_1, int most, ivec2 modes_3) {
    bool local_14 = false;
    bool local_15 = false;
    bool local_16 = false;
    bool local_17 = false;
    bool local_18 = false;
    vec4 sum_1 = vec4(0.0);
    int i_5 = 0;
    bool _e14 = are_small(uv_3);
    if (!(!(_e14))) {
        bool _e19 = are_small(x_step_2);
        local_14 = !(_e19);
    } else {
        local_14 = true;
    }
    bool _e22 = local_14;
    if (!(_e22)) {
        bool _e26 = are_small(y_step_2);
        local_15 = !(_e26);
    } else {
        local_15 = true;
    }
    bool _e29 = local_15;
    if (!(_e29)) {
        bool _e33 = are_small(texels);
        local_16 = !(_e33);
    } else {
        local_16 = true;
    }
    bool _e36 = local_16;
    if (!(_e36)) {
        bool _e40 = is_small(bias_1);
        local_17 = !(_e40);
    } else {
        local_17 = true;
    }
    bool _e43 = local_17;
    if (!(_e43)) {
        bool _e47 = is_small(rim_2);
        local_18 = !(_e47);
    } else {
        local_18 = true;
    }
    bool _e50 = local_18;
    if (_e50) {
        return other_2;
    }
    vec2 all_4 = max(texels, vec2(1.0));
    float x_9 = length((x_step_2 * all_4));
    float y_3 = length((y_step_2 * all_4));
    float long_1 = max(x_9, y_3);
    float short_ = max(1.0, min(x_9, y_3));
    int count = int(min(float(min(max(most, 1), 8)), max(1.0, ceil((long_1 / short_)))));
    float part = float(count);
    vec2 steps = ((x_9 >= y_3) ? x_step_2 : y_step_2);
    float level_5 = max(0.0, (log2(max(max(short_, (long_1 / part)), 1.0)) + bias_1));
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e114 = i_5;
            i_5 = (_e114 + 1);
        }
        loop_init_3 = false;
        int _e89 = i_5;
        if ((_e89 < 8)) {
        } else {
            break;
        }
        {
            int _e91 = i_5;
            if ((_e91 >= count)) {
                break;
            }
            int _e93 = i_5;
            vec2 at_7 = (uv_3 + ((((float(_e93) + 0.5) / part) - 0.5) * steps));
            vec4 _e102 = sum_1;
            vec4 _e111 = between_levels(atlas_5, table_8, at_7, layer_5, rim_2, other_2, ((x_9 >= y_3) ? (x_step_2 / vec2(part)) : x_step_2), ((x_9 >= y_3) ? y_step_2 : (y_step_2 / vec2(part))), level_5, levels_1, modes_3);
            sum_1 = (_e102 + _e111);
        }
    }
    vec4 _e116 = sum_1;
    return (_e116 / vec4(part));
}

vec4 colour_at(highp sampler2DArray atlas_6, highp sampler2DArray table_9, vec2 uv_4, int layer_6, float rim_3, vec4 other_3, ivec2 modes_4) {
    S5_Page _e8 = page_of(atlas_6, table_9, uv_4, layer_6, rim_3, modes_4);
    vec4 found_1 = texture(atlas_6, vec3(_e8.uv, max(_e8.layer, 0)));
    return ((_e8.layer >= 0) ? found_1 : other_3);
}

void main() {
    All all_ = All(gl_FragCoord);
    vec4 at_3 = vec4(0.0);
    Colours c = u0;
    int _e5 = int(all_.position.x);
    int column = (_e5 - 4 * (_e5 / 4));
    at_3 = c.first;
    if ((column == 1)) {
        at_3 = c.second;
    }
    if ((column == 2)) {
        at_3 = c.third;
    }
    if ((column == 3)) {
        at_3 = c.fourth;
    }
    float _e20 = at_3.z;
    int layer_7 = int(_e20);
    int kind = int(c.how.y);
    int levels_2 = int(c.how.z);
    ivec2 modes_5 = ivec2(ivec2(c.modes.xy));
    if ((kind == 1)) {
        vec4 _e37 = at_3;
        float _e47 = at_3.w;
        vec4 _e48 = between_levels(tex0, tex1, _e37.xy, layer_7, c.how.x, c.other, c.steps.xy, c.steps.zw, _e47, levels_2, modes_5);
        _fs2p_location0 = _e48;
        return;
    }
    if ((kind == 2)) {
        vec4 _e54 = at_3;
        vec4 _e70 = along_pixel(tex0, tex1, _e54.xy, layer_7, c.how.x, c.other, c.steps.xy, c.steps.zw, c.texels.xy, c.modes.z, levels_2, int(c.how.w), modes_5);
        _fs2p_location0 = _e70;
        return;
    }
    vec4 _e74 = at_3;
    vec4 _e79 = colour_at(tex0, tex1, _e74.xy, layer_7, c.how.x, c.other, modes_5);
    _fs2p_location0 = _e79;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct All {
    float4 position [[position]];
};

struct S5_Page {
    float2 uv;
    float2 scale;
    int layer;
    int level_;
};

struct Colours {
    float4 first;
    float4 second;
    float4 third;
    float4 fourth;
    float4 how;
    float4 modes;
    float4 steps;
    float4 other;
    float4 texels;
};

vertex All vs_main(uint i_in [[vertex_id]]) {
    int i = int(i_in);
    return All{float4(float((i << 1) & 2) * 2.0f - 1.0f, float(i & 2) * 2.0f - 1.0f, 0.0f, 1.0f)};
}

inline __attribute__((always_inline)) bool is_small(float x) {
    return abs(x) <= 100000000.0f;
}

inline __attribute__((always_inline)) bool are_small(float2 v) {
    return is_small(v.x) && is_small(v.y);
}

inline __attribute__((always_inline)) float way_of(float x, int mode) {
    if (mode == 0) {
        return select(0.0f, 1.0f, (x > 0.0f) && (x < 1.0f));
    }
    return select(1.0f, -1.0f, (mode == 2) && (fract(x * 0.5f) >= 0.5f));
}

inline __attribute__((always_inline)) float4 colour_of(texture2d_array<float> atlas, sampler smooth_sampler, S5_Page page_var, float2 x_step, float2 y_step, float4 other) {
    if (page_var.layer < 0) {
        return other;
    }
    return atlas.sample(smooth_sampler, page_var.uv, uint(page_var.layer), gradient2d(x_step * page_var.scale, y_step * page_var.scale));
}

inline __attribute__((always_inline)) float virtual_pages_wrapped(float x, int mode) {
    if (mode == 1) {
        return fract(x);
    }
    if (mode == 2) {
        return 1.0f - abs(fract(x * 0.5f) * 2.0f - 1.0f);
    }
    return x;
}

inline __attribute__((always_inline)) S5_Page page_of(texture2d_array<float> atlas, texture2d_array<float> table, float2 uv, int layer, float rim, int2 modes) {
    S5_Page none = S5_Page{float2(0.5f), float2(0.0f), -1, -1};
    int2 tiles = int2(int(table.get_width()), int(table.get_height()));
    if ((((layer < 0) || (layer >= int(table.get_array_size()))) || (tiles.x <= 0)) || (tiles.y <= 0)) {
        return none;
    }
    float2 at = clamp(float2(virtual_pages_wrapped(uv.x, modes.x), virtual_pages_wrapped(uv.y, modes.y)), float2(0.0f), float2(0.99999994f));
    float4 found = table.read(uint2(clamp(int2(int2(at * float2(float2(tiles)))), int2(0), tiles - 1)), uint(layer));
    int4 number = int4(int4(floor(found * 255.0f + 0.5f)));
    if (number.w < 128) {
        return none;
    }
    int place = number.x + 256 * number.y;
    int2 texels = int2(int(atlas.get_width()), int(atlas.get_height()));
    if (((place >= int(atlas.get_array_size())) || (texels.x <= 0)) || (texels.y <= 0)) {
        return none;
    }
    float2 across = float2(float2(tiles)) / exp2(float(number.z));
    float2 edge = select(0.5f, rim, rim > 0.0f) / float2(float2(texels));
    if ((edge.x >= 0.5f) || (edge.y >= 0.5f)) {
        return none;
    }
    return S5_Page{mix(edge, 1.0f - edge, fract(at * across)), (1.0f - 2.0f * edge) * across, place, number.z};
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

inline __attribute__((always_inline)) float4 along_pixel(texture2d_array<float> atlas, sampler smooth_sampler, texture2d_array<float> table, float2 uv, int layer, float rim, float4 other, float2 x_step, float2 y_step, float2 texels, float bias_, int levels, int most, int2 modes) {
    if ((((((!are_small(uv)) || (!are_small(x_step))) || (!are_small(y_step))) || (!are_small(texels))) || (!is_small(bias_))) || (!is_small(rim))) {
        return other;
    }
    float2 all_ = max(texels, float2(1.0f));
    float x = length(x_step * all_);
    float y = length(y_step * all_);
    float long_ = max(x, y);
    float short_ = max(1.0f, min(x, y));
    int count = int(min(float(clamp(most, 1, 8)), max(1.0f, ceil(long_ / short_))));
    float part = float(count);
    float2 steps = select(y_step, x_step, x >= y);
    float level_ = max(0.0f, log2(max(max(short_, long_ / part), 1.0f)) + bias_);
    float4 sum = float4(0.0f);
    for (int i = 0, i_end8 = 8; i < i_end8; i++) {
        if (i >= count) {
            break;
        }
        float2 at = uv + ((float(i) + 0.5f) / part - 0.5f) * steps;
        sum = sum + between_levels(atlas, smooth_sampler, table, at, layer, rim, other, select(x_step, x_step / part, x >= y), select(y_step / part, y_step, x >= y), level_, levels, modes);
    }
    return sum / part;
}

inline __attribute__((always_inline)) float4 colour_at(texture2d_array<float> atlas, sampler smooth_sampler, texture2d_array<float> table, float2 uv, int layer, float rim, float4 other, int2 modes) {
    S5_Page page_var = page_of(atlas, table, uv, layer, rim, modes);
    float4 found = atlas.sample(smooth_sampler, page_var.uv, uint(max(page_var.layer, 0)));
    return select(other, found, page_var.layer >= 0);
}

fragment float4 fs_main(All all_ [[stage_in]], constant Colours& c [[buffer(1)]], texture2d_array<float> atlas [[texture(0)]], sampler atlas_sampler [[sampler(0)]], texture2d_array<float> table [[texture(1)]]) {
    int column = int(all_.position.x) % 4;
    float4 at = c.first;
    if (column == 1) {
        at = c.second;
    }
    if (column == 2) {
        at = c.third;
    }
    if (column == 3) {
        at = c.fourth;
    }
    int layer = int(at.z);
    int kind = int(c.how.y);
    int levels = int(c.how.z);
    int2 modes = int2(int2(c.modes.xy));
    if (kind == 1) {
        return between_levels(atlas, atlas_sampler, table, at.xy, layer, c.how.x, c.other, c.steps.xy, c.steps.zw, at.w, levels, modes);
    }
    if (kind == 2) {
        return along_pixel(atlas, atlas_sampler, table, at.xy, layer, c.how.x, c.other, c.steps.xy, c.steps.zw, c.texels.xy, c.modes.z, levels, int(c.how.w), modes);
    }
    return colour_at(atlas, atlas_sampler, table, at.xy, layer, c.how.x, c.other, modes);
}
)");

} // namespace colours

} // namespace nemi::render::page_probe
