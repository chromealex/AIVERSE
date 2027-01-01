// Made by tools/fledge/shaders.py from page_views.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::page_views {

namespace sun {

inline constexpr const char* kVertex = R"(
struct Corner {
    vec4 position;
    vec2 screen;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    Corner _tmp_return = Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.screen;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    vec2 screen;
};
struct S3_Pages {
    vec4 right;
    vec4 up;
    vec4 sun;
    vec4 range;
    vec4 source;
    vec4 u_layout;
    mat4x4 near_levels;
    mat4x4 far_levels;
};
struct S2_View {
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
struct S2_Shown {
    vec4 place;
    vec2 uv;
    float depth;
};
layout(std140) uniform U0 { S2_View u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec4 from_screen(S3_Pages pages, mat4x4 from_clip, vec2 uv, float depth) {
    return (from_clip * vec4(((uv * 2.0) - vec2(1.0)), ((pages.source.z > 0.5) ? depth : ((2.0 * depth) - 1.0)), 1.0));
}

S3_Pages pages_of(S2_View view) {
    return S3_Pages(view.right, view.up, view.sun, view.range, view.source, vec4(0.0), view.near_levels, view.far_levels);
}

bool is_finite(float x) {
    return (abs(x) <= 3.4e38);
}

bool are_finite(vec4 v) {
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool _e2 = is_finite(v.x);
    if (_e2) {
        bool _e6 = is_finite(v.y);
        local_1 = _e6;
    } else {
        local_1 = false;
    }
    bool _e8 = local_1;
    if (_e8) {
        bool _e12 = is_finite(v.z);
        local_2 = _e12;
    } else {
        local_2 = false;
    }
    bool _e14 = local_2;
    if (_e14) {
        bool _e18 = is_finite(v.w);
        local_3 = _e18;
    } else {
        local_3 = false;
    }
    bool _e20 = local_3;
    return _e20;
}

S2_Shown shown(S2_View view_1, vec2 screen, highp sampler2D depths) {
    vec2 size = view_1.source.xy;
    vec2 pixel = clamp(floor(((screen + (view_1.grid.zw / view_1.grid.xy)) * size)), vec2(0.0), (size - vec2(1.0)));
    vec2 uv_1 = ((pixel + vec2(0.5)) / size);
    vec4 _e39 = texelFetch(depths, ivec2(ivec2(vec2(pixel.x, ((view_1.source.w > 0.5) ? ((size.y - 1.0) - pixel.y) : pixel.y)))), 0);
    float depth_1 = _e39.x;
    S2_Shown nothing = S2_Shown(vec4(0.0), uv_1, depth_1);
    if (!(((depth_1 >= 0.0) && (depth_1 < 1.0)))) {
        return nothing;
    }
    S3_Pages _e50 = pages_of(view_1);
    vec4 _e52 = from_screen(_e50, view_1.from_clip, uv_1, depth_1);
    bool _e53 = are_finite(_e52);
    if ((!(_e53) || (_e52.w <= 1e-8))) {
        return nothing;
    }
    return S2_Shown(vec4((_e52.xyz / vec3(_e52.w)), 1.0), uv_1, depth_1);
}

vec3 as_light(S3_Pages pages_1, vec3 place_1) {
    return vec3(dot(pages_1.right.xyz, place_1), dot(pages_1.up.xyz, place_1), dot(pages_1.sun.xyz, place_1));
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

vec4 level_of(S3_Pages pages_2, int i) {
    if ((i < 4)) {
        return pages_2.near_levels[i];
    }
    return pages_2.far_levels[(i - 4)];
}

int choose_level(S3_Pages pages_3, vec2 q, float distance_1, float footprint) {
    int first = -1;
    int best = -1;
    int i_1 = 0;
    bool _e5 = are_finite(vec4(q, distance_1, footprint));
    if (((!(_e5) || (distance_1 < 0.0)) || (footprint < 0.0))) {
        return -1;
    }
    float _e14 = largest_texel(distance_1);
    float wanted_var = min(footprint, _e14);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e57 = i_1;
            i_1 = (_e57 + 1);
        }
        loop_init = false;
        int _e23 = i_1;
        if ((_e23 < 8)) {
        } else {
            break;
        }
        {
            int _e25 = i_1;
            vec4 _e26 = level_of(pages_3, _e25);
            vec2 p_2_ = (floor((q / vec2(_e26.z))) - _e26.xy);
            if (((((p_2_.x >= 1.0) && (p_2_.y >= 1.0)) && (p_2_.x < (128.0 - 1.0))) && (p_2_.y < (128.0 - 1.0)))) {
                int _e49 = first;
                if ((_e49 < 0)) {
                    int _e52 = i_1;
                    first = _e52;
                }
                if ((_e26.w <= wanted_var)) {
                    int _e55 = i_1;
                    best = _e55;
                }
            }
        }
    }
    int _e59 = best;
    int _e60 = first;
    int _e61 = best;
    return ((_e61 < 0) ? _e60 : _e59);
}

float byte(uint bits, uint i_2) {
    return (float(int(((bits >> uint((i_2 * 8u))) & 255u))) / 255.0);
}

vec4 encoded(int x_1, int y, int level, int layer) {
    uint bits_1 = ((((2147483648u | uint(x_1)) | (uint(y) << 11u)) | (uint(level) << 22u)) | (uint(layer) << 27u));
    float _e20 = byte(bits_1, 0u);
    float _e22 = byte(bits_1, 1u);
    float _e24 = byte(bits_1, 2u);
    float _e26 = byte(bits_1, 3u);
    return vec4(_e20, _e22, _e24, _e26);
}

vec4 page_for(S2_View view_2, vec3 q_1, float distance_2, float footprint_1) {
    bool _e5 = are_finite(vec4(q_1, footprint_1));
    if (((!(_e5) || (q_1.z < view_2.range.x)) || (q_1.z > view_2.range.y))) {
        return vec4(0.0);
    }
    S3_Pages _e19 = pages_of(view_2);
    int _e21 = choose_level(_e19, q_1.xy, distance_2, footprint_1);
    if ((_e21 < 0)) {
        return vec4(0.0);
    }
    vec4 _e27 = level_of(_e19, _e21);
    ivec2 page = ivec2(ivec2(floor((q_1.xy / vec2(_e27.z)))));
    vec4 _e41 = encoded((page.x & 127), (page.y & 127), 0, _e21);
    return _e41;
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    bool local = false;
    S2_View view_3 = u0;
    S2_Shown _e5 = shown(view_3, corner.screen, tex0);
    if ((_e5.place.w < 0.5)) {
        _fs2p_location0 = vec4(0.0);
        return;
    }
    S3_Pages _e12 = pages_of(view_3);
    vec4 _e23 = from_screen(_e12, view_3.from_clip, (_e5.uv + vec2((1.0 / view_3.source.x), 0.0)), _e5.depth);
    vec4 _e34 = from_screen(_e12, view_3.from_clip, (_e5.uv + vec2(0.0, (1.0 / view_3.source.y))), _e5.depth);
    bool _e35 = are_finite(_e23);
    if (!(!(_e35))) {
        bool _e40 = are_finite(_e34);
        local = !(_e40);
    } else {
        local = true;
    }
    bool _e43 = local;
    if ((_e43 || (min(_e23.w, _e34.w) <= 1e-8))) {
        _fs2p_location0 = vec4(0.0);
        return;
    }
    vec3 _e54 = as_light(_e12, _e5.place.xyz);
    vec3 _e59 = as_light(_e12, (_e23.xyz / vec3(_e23.w)));
    vec3 _e68 = as_light(_e12, (_e34.xyz / vec3(_e34.w)));
    float footprint_2 = max(length((_e59.xy - _e54.xy)), length((_e68.xy - _e54.xy)));
    vec4 _e80 = page_for(view_3, _e54, length((_e5.place.xyz - view_3.eye.xyz)), footprint_2);
    _fs2p_location0 = _e80;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
    float2 screen [[user(locn0)]];
};

struct S3_Pages {
    float4 right;
    float4 up;
    float4 sun;
    float4 range;
    float4 source;
    float4 layout;
    float4x4 near_levels;
    float4x4 far_levels;
};

struct S2_View {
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

struct S2_Shown {
    float4 place;
    float2 uv;
    float depth;
};

struct view_vertex_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(view_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

inline __attribute__((always_inline)) float4 from_screen(S3_Pages pages, float4x4 from_clip, float2 uv, float depth) {
    return from_clip * float4(uv * 2.0f - 1.0f, select(2.0f * depth - 1.0f, depth, pages.source.z > 0.5f), 1.0f);
}

inline __attribute__((always_inline)) S3_Pages pages_of(S2_View view) {
    return S3_Pages{view.right, view.up, view.sun, view.range, view.source, float4(0.0f), view.near_levels, view.far_levels};
}

inline __attribute__((always_inline)) bool is_finite(float x) {
    return abs(x) <= 3.4e38f;
}

inline __attribute__((always_inline)) bool are_finite(float4 v) {
    return ((is_finite(v.x) && is_finite(v.y)) && is_finite(v.z)) && is_finite(v.w);
}

inline __attribute__((always_inline)) S2_Shown shown(S2_View view, float2 screen, texture2d<float> depths) {
    float2 size_ = view.source.xy;
    float2 pixel = clamp(floor((screen + view.grid.zw / view.grid.xy) * size_), float2(0.0f), size_ - 1.0f);
    float2 uv = (pixel + 0.5f) / size_;
    float depth = depths.read(uint2(int2(int2(float2(pixel.x, select(pixel.y, size_.y - 1.0f - pixel.y, view.source.w > 0.5f)))))).x;
    S2_Shown nothing = S2_Shown{float4(0.0f), uv, depth};
    if (!((depth >= 0.0f) && (depth < 1.0f))) {
        return nothing;
    }
    float4 h = from_screen(pages_of(view), view.from_clip, uv, depth);
    if ((!are_finite(h)) || (h.w <= 1e-8f)) {
        return nothing;
    }
    return S2_Shown{float4(h.xyz / h.w, 1.0f), uv, depth};
}

inline __attribute__((always_inline)) float3 as_light(S3_Pages pages, float3 place) {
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

inline __attribute__((always_inline)) float4 level_of(S3_Pages pages, int i) {
    if (i < 4) {
        return pages.near_levels[i];
    }
    return pages.far_levels[i - 4];
}

inline __attribute__((always_inline)) bool is_inside(float2 p, float edge) {
    return (((p.x >= edge) && (p.y >= edge)) && (p.x < 128.0f - edge)) && (p.y < 128.0f - edge);
}

inline __attribute__((always_inline)) int choose_level(S3_Pages pages, float2 q, float distance_, float footprint) {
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

inline __attribute__((always_inline)) float byte(uint bits, uint i) {
    return float(int((bits >> (i * uint(8))) & uint(255))) / 255.0f;
}

inline __attribute__((always_inline)) float4 encoded(int x, int y, int level_, int layer) {
    uint bits = (((uint(2147483648u) | uint(x)) | (uint(y) << uint(11))) | (uint(level_) << uint(22))) | (uint(layer) << uint(27));
    return float4(byte(bits, uint(0)), byte(bits, uint(1)), byte(bits, uint(2)), byte(bits, uint(3)));
}

inline __attribute__((always_inline)) float4 page_for(S2_View view, float3 q, float distance_, float footprint) {
    if (((!are_finite(float4(q, footprint))) || (q.z < view.range.x)) || (q.z > view.range.y)) {
        return float4(0.0f);
    }
    S3_Pages pages = pages_of(view);
    int level_ = choose_level(pages, q.xy, distance_, footprint);
    if (level_ < 0) {
        return float4(0.0f);
    }
    int2 page = int2(int2(floor(q.xy / level_of(pages, level_).z)));
    return encoded(page.x & 127, page.y & 127, 0, level_);
}

fragment float4 fs_main(Corner corner [[stage_in]], constant S2_View& view [[buffer(1)]], texture2d<float> depths [[texture(0)]]) {
    S2_Shown shown_var = shown(view, corner.screen, depths);
    if (shown_var.place.w < 0.5f) {
        return float4(0.0f);
    }
    S3_Pages pages = pages_of(view);
    float4 across = from_screen(pages, view.from_clip, shown_var.uv + float2(1.0f / view.source.x, 0.0f), shown_var.depth);
    float4 down = from_screen(pages, view.from_clip, shown_var.uv + float2(0.0f, 1.0f / view.source.y), shown_var.depth);
    if (((!are_finite(across)) || (!are_finite(down))) || (min(across.w, down.w) <= 1e-8f)) {
        return float4(0.0f);
    }
    float3 q = as_light(pages, shown_var.place.xyz);
    float footprint = max(length(as_light(pages, across.xyz / across.w).xy - q.xy), length(as_light(pages, down.xyz / down.w).xy - q.xy));
    return page_for(view, q, length(shown_var.place.xyz - view.eye.xyz), footprint);
}

)");

} // namespace sun

namespace own {

inline constexpr const char* kVertex = R"(
struct Corner {
    vec4 position;
    vec2 screen;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    Corner _tmp_return = Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.screen;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    vec2 screen;
};
struct S3_Pages {
    vec4 right;
    vec4 up;
    vec4 sun;
    vec4 range;
    vec4 source;
    vec4 u_layout;
    mat4x4 near_levels;
    mat4x4 far_levels;
};
struct S2_View {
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
struct S2_Shown {
    vec4 place;
    vec2 uv;
    float depth;
};
layout(std140) uniform U0 { S2_View u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec4 from_screen(S3_Pages pages, mat4x4 from_clip, vec2 uv, float depth) {
    return (from_clip * vec4(((uv * 2.0) - vec2(1.0)), ((pages.source.z > 0.5) ? depth : ((2.0 * depth) - 1.0)), 1.0));
}

S3_Pages pages_of(S2_View view) {
    return S3_Pages(view.right, view.up, view.sun, view.range, view.source, vec4(0.0), view.near_levels, view.far_levels);
}

bool is_finite(float x) {
    return (abs(x) <= 3.4e38);
}

bool are_finite(vec4 v) {
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool _e2 = is_finite(v.x);
    if (_e2) {
        bool _e6 = is_finite(v.y);
        local_1 = _e6;
    } else {
        local_1 = false;
    }
    bool _e8 = local_1;
    if (_e8) {
        bool _e12 = is_finite(v.z);
        local_2 = _e12;
    } else {
        local_2 = false;
    }
    bool _e14 = local_2;
    if (_e14) {
        bool _e18 = is_finite(v.w);
        local_3 = _e18;
    } else {
        local_3 = false;
    }
    bool _e20 = local_3;
    return _e20;
}

S2_Shown shown(S2_View view_1, vec2 screen, highp sampler2D depths) {
    vec2 size = view_1.source.xy;
    vec2 pixel = clamp(floor(((screen + (view_1.grid.zw / view_1.grid.xy)) * size)), vec2(0.0), (size - vec2(1.0)));
    vec2 uv_1 = ((pixel + vec2(0.5)) / size);
    vec4 _e39 = texelFetch(depths, ivec2(ivec2(vec2(pixel.x, ((view_1.source.w > 0.5) ? ((size.y - 1.0) - pixel.y) : pixel.y)))), 0);
    float depth_1 = _e39.x;
    S2_Shown nothing = S2_Shown(vec4(0.0), uv_1, depth_1);
    if (!(((depth_1 >= 0.0) && (depth_1 < 1.0)))) {
        return nothing;
    }
    S3_Pages _e50 = pages_of(view_1);
    vec4 _e52 = from_screen(_e50, view_1.from_clip, uv_1, depth_1);
    bool _e53 = are_finite(_e52);
    if ((!(_e53) || (_e52.w <= 1e-8))) {
        return nothing;
    }
    return S2_Shown(vec4((_e52.xyz / vec3(_e52.w)), 1.0), uv_1, depth_1);
}

vec3 as_light(S3_Pages pages_1, vec3 place_1) {
    return vec3(dot(pages_1.right.xyz, place_1), dot(pages_1.up.xyz, place_1), dot(pages_1.sun.xyz, place_1));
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

vec4 level_of(S3_Pages pages_2, int i) {
    if ((i < 4)) {
        return pages_2.near_levels[i];
    }
    return pages_2.far_levels[(i - 4)];
}

int choose_level(S3_Pages pages_3, vec2 q, float distance_1, float footprint) {
    int first = -1;
    int best = -1;
    int i_1 = 0;
    bool _e5 = are_finite(vec4(q, distance_1, footprint));
    if (((!(_e5) || (distance_1 < 0.0)) || (footprint < 0.0))) {
        return -1;
    }
    float _e14 = largest_texel(distance_1);
    float wanted_var = min(footprint, _e14);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e57 = i_1;
            i_1 = (_e57 + 1);
        }
        loop_init = false;
        int _e23 = i_1;
        if ((_e23 < 8)) {
        } else {
            break;
        }
        {
            int _e25 = i_1;
            vec4 _e26 = level_of(pages_3, _e25);
            vec2 p_2_ = (floor((q / vec2(_e26.z))) - _e26.xy);
            if (((((p_2_.x >= 1.0) && (p_2_.y >= 1.0)) && (p_2_.x < (128.0 - 1.0))) && (p_2_.y < (128.0 - 1.0)))) {
                int _e49 = first;
                if ((_e49 < 0)) {
                    int _e52 = i_1;
                    first = _e52;
                }
                if ((_e26.w <= wanted_var)) {
                    int _e55 = i_1;
                    best = _e55;
                }
            }
        }
    }
    int _e59 = best;
    int _e60 = first;
    int _e61 = best;
    return ((_e61 < 0) ? _e60 : _e59);
}

float byte(uint bits, uint i_2) {
    return (float(int(((bits >> uint((i_2 * 8u))) & 255u))) / 255.0);
}

vec4 encoded(int x_1, int y, int level, int layer) {
    uint bits_1 = ((((2147483648u | uint(x_1)) | (uint(y) << 11u)) | (uint(level) << 22u)) | (uint(layer) << 27u));
    float _e20 = byte(bits_1, 0u);
    float _e22 = byte(bits_1, 1u);
    float _e24 = byte(bits_1, 2u);
    float _e26 = byte(bits_1, 3u);
    return vec4(_e20, _e22, _e24, _e26);
}

vec4 page_for(S2_View view_2, vec3 q_1, float distance_2, float footprint_1) {
    bool _e5 = are_finite(vec4(q_1, footprint_1));
    if (((!(_e5) || (q_1.z < view_2.range.x)) || (q_1.z > view_2.range.y))) {
        return vec4(0.0);
    }
    S3_Pages _e19 = pages_of(view_2);
    int _e21 = choose_level(_e19, q_1.xy, distance_2, footprint_1);
    if ((_e21 < 0)) {
        return vec4(0.0);
    }
    vec4 _e27 = level_of(_e19, _e21);
    ivec2 page = ivec2(ivec2(floor((q_1.xy / vec2(_e27.z)))));
    vec4 _e41 = encoded((page.x & 127), (page.y & 127), 0, _e21);
    return _e41;
}

void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0);
    S2_View view_4_ = u0;
    S2_Shown _e5 = shown(view_4_, corner_1.screen, tex0);
    if ((_e5.place.w < 0.5)) {
        _fs2p_location0 = vec4(0.0);
        return;
    }
    vec3 place_5_ = _e5.place.xyz;
    vec3 p_6_ = (place_5_ * view_4_.eye.x);
    S3_Pages _e17 = pages_of(view_4_);
    vec3 _e18 = as_light(_e17, p_6_);
    vec3 q_7_ = (_e18 + vec3(view_4_.right.w, view_4_.up.w, view_4_.sun.w));
    vec4 _e32 = page_for(view_4_, q_7_, 1000000000.0, (length(p_6_) * view_4_.eye.y));
    _fs2p_location0 = _e32;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
    float2 screen [[user(locn0)]];
};

struct S3_Pages {
    float4 right;
    float4 up;
    float4 sun;
    float4 range;
    float4 source;
    float4 layout;
    float4x4 near_levels;
    float4x4 far_levels;
};

struct S2_View {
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

struct S2_Shown {
    float4 place;
    float2 uv;
    float depth;
};

struct view_vertex_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(view_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

inline __attribute__((always_inline)) float4 from_screen(S3_Pages pages, float4x4 from_clip, float2 uv, float depth) {
    return from_clip * float4(uv * 2.0f - 1.0f, select(2.0f * depth - 1.0f, depth, pages.source.z > 0.5f), 1.0f);
}

inline __attribute__((always_inline)) S3_Pages pages_of(S2_View view) {
    return S3_Pages{view.right, view.up, view.sun, view.range, view.source, float4(0.0f), view.near_levels, view.far_levels};
}

inline __attribute__((always_inline)) bool is_finite(float x) {
    return abs(x) <= 3.4e38f;
}

inline __attribute__((always_inline)) bool are_finite(float4 v) {
    return ((is_finite(v.x) && is_finite(v.y)) && is_finite(v.z)) && is_finite(v.w);
}

inline __attribute__((always_inline)) S2_Shown shown(S2_View view, float2 screen, texture2d<float> depths) {
    float2 size_ = view.source.xy;
    float2 pixel = clamp(floor((screen + view.grid.zw / view.grid.xy) * size_), float2(0.0f), size_ - 1.0f);
    float2 uv = (pixel + 0.5f) / size_;
    float depth = depths.read(uint2(int2(int2(float2(pixel.x, select(pixel.y, size_.y - 1.0f - pixel.y, view.source.w > 0.5f)))))).x;
    S2_Shown nothing = S2_Shown{float4(0.0f), uv, depth};
    if (!((depth >= 0.0f) && (depth < 1.0f))) {
        return nothing;
    }
    float4 h = from_screen(pages_of(view), view.from_clip, uv, depth);
    if ((!are_finite(h)) || (h.w <= 1e-8f)) {
        return nothing;
    }
    return S2_Shown{float4(h.xyz / h.w, 1.0f), uv, depth};
}

inline __attribute__((always_inline)) float3 as_light(S3_Pages pages, float3 place) {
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

inline __attribute__((always_inline)) float4 level_of(S3_Pages pages, int i) {
    if (i < 4) {
        return pages.near_levels[i];
    }
    return pages.far_levels[i - 4];
}

inline __attribute__((always_inline)) bool is_inside(float2 p, float edge) {
    return (((p.x >= edge) && (p.y >= edge)) && (p.x < 128.0f - edge)) && (p.y < 128.0f - edge);
}

inline __attribute__((always_inline)) int choose_level(S3_Pages pages, float2 q, float distance_, float footprint) {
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

inline __attribute__((always_inline)) float byte(uint bits, uint i) {
    return float(int((bits >> (i * uint(8))) & uint(255))) / 255.0f;
}

inline __attribute__((always_inline)) float4 encoded(int x, int y, int level_, int layer) {
    uint bits = (((uint(2147483648u) | uint(x)) | (uint(y) << uint(11))) | (uint(level_) << uint(22))) | (uint(layer) << uint(27));
    return float4(byte(bits, uint(0)), byte(bits, uint(1)), byte(bits, uint(2)), byte(bits, uint(3)));
}

inline __attribute__((always_inline)) float4 page_for(S2_View view, float3 q, float distance_, float footprint) {
    if (((!are_finite(float4(q, footprint))) || (q.z < view.range.x)) || (q.z > view.range.y)) {
        return float4(0.0f);
    }
    S3_Pages pages = pages_of(view);
    int level_ = choose_level(pages, q.xy, distance_, footprint);
    if (level_ < 0) {
        return float4(0.0f);
    }
    int2 page = int2(int2(floor(q.xy / level_of(pages, level_).z)));
    return encoded(page.x & 127, page.y & 127, 0, level_);
}

inline __attribute__((always_inline)) float4 wanted(S2_View view, float3 place) {
    float3 p = place * view.eye.x;
    float3 q = as_light(pages_of(view), p) + float3(view.right.w, view.up.w, view.sun.w);
    return page_for(view, q, 1000000000.0f, length(p) * view.eye.y);
}

fragment float4 fs_main(Corner corner [[stage_in]], constant S2_View& view [[buffer(1)]], texture2d<float> depths [[texture(0)]]) {
    S2_Shown shown_var = shown(view, corner.screen, depths);
    if (shown_var.place.w < 0.5f) {
        return float4(0.0f);
    }
    return wanted(view, shown_var.place.xyz);
}

)");

} // namespace own

namespace lamps {

inline constexpr const char* kVertex = R"(
struct Corner {
    vec4 position;
    vec2 screen;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    Corner _tmp_return = Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.screen;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    vec2 screen;
};
struct Lamps {
    mat4x4 from_clip;
    vec4 source;
    vec4 grid;
    vec4 control;
    mat4x4 maps[16];
    vec4 layers[16];
};
layout(std140) uniform U0 { Lamps u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

bool is_finite(float x) {
    return (abs(x) <= 3.4e38);
}

bool are_finite(vec4 v) {
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool _e2 = is_finite(v.x);
    if (_e2) {
        bool _e6 = is_finite(v.y);
        local_1 = _e6;
    } else {
        local_1 = false;
    }
    bool _e8 = local_1;
    if (_e8) {
        bool _e12 = is_finite(v.z);
        local_2 = _e12;
    } else {
        local_2 = false;
    }
    bool _e14 = local_2;
    if (_e14) {
        bool _e18 = is_finite(v.w);
        local_3 = _e18;
    } else {
        local_3 = false;
    }
    bool _e20 = local_3;
    return _e20;
}

float byte(uint bits, uint i_2) {
    return (float(int(((bits >> uint((i_2 * 8u))) & 255u))) / 255.0);
}

vec4 encoded(int x_1, int y, int level, int layer) {
    uint bits_1 = ((((2147483648u | uint(x_1)) | (uint(y) << 11u)) | (uint(level) << 22u)) | (uint(layer) << 27u));
    float _e20 = byte(bits_1, 0u);
    float _e22 = byte(bits_1, 1u);
    float _e24 = byte(bits_1, 2u);
    float _e26 = byte(bits_1, 3u);
    return vec4(_e20, _e22, _e24, _e26);
}

void main() {
    Corner corner_2 = Corner(gl_FragCoord, _vs2fs_location0);
    vec4 nothing_1 = vec4(0.0);
    vec4 _e5 = u0.source;
    vec2 size_1 = _e5.xy;
    vec4 _e10 = u0.grid;
    vec4 _e14 = u0.grid;
    vec2 pixel_1 = clamp(floor(((corner_2.screen + (_e10.zw / _e14.xy)) * size_1)), vec2(0.0), (size_1 - vec2(1.0)));
    float _e37 = u0.source.w;
    vec4 _e45 = texelFetch(tex0, ivec2(ivec2(vec2(pixel_1.x, ((_e37 > 0.5) ? ((size_1.y - 1.0) - pixel_1.y) : pixel_1.y)))), 0);
    float depth_2 = _e45.x;
    if (!(((depth_2 >= 0.0) && (depth_2 < 1.0)))) {
        _fs2p_location0 = nothing_1;
        return;
    }
    mat4x4 _e55 = u0.from_clip;
    float _e72 = u0.source.z;
    vec4 h = (_e55 * vec4(((((pixel_1 + vec2(0.5)) / size_1) * 2.0) - vec2(1.0)), ((_e72 > 0.5) ? depth_2 : ((depth_2 * 2.0) - 1.0)), 1.0));
    bool _e79 = are_finite(h);
    if ((!(_e79) || (h.w <= 1e-8))) {
        _fs2p_location0 = nothing_1;
        return;
    }
    float _e88 = u0.control.x;
    int count = int(_e88);
    if (((count < 1) || (count > 16))) {
        _fs2p_location0 = nothing_1;
        return;
    }
    vec4 _e98 = u0.grid;
    vec4 _e106 = u0.grid;
    ivec2 cell = ivec2(ivec2(clamp(floor((corner_2.screen * _e98.xy)), vec2(0.0), (_e106.xy - vec2(1.0)))));
    float _e122 = u0.control.y;
    int _e124 = ((cell.x + (cell.y * 3)) + int(_e122));
    int map = (_e124 - count * (_e124 / count));
    mat4x4 _e129 = u0.maps[map];
    vec4 q_2 = (_e129 * vec4((h.xyz / vec3(h.w)), 1.0));
    bool _e137 = are_finite(q_2);
    if ((!(_e137) || (q_2.w <= 0.0))) {
        _fs2p_location0 = nothing_1;
        return;
    }
    vec3 p = (q_2.xyz / vec3(q_2.w));
    if (!(((((abs(p.x) <= 1.0) && (abs(p.y) <= 1.0)) && (p.z >= 0.0)) && (p.z <= 1.0)))) {
        _fs2p_location0 = nothing_1;
        return;
    }
    ivec2 page_1 = ivec2(ivec2(clamp(floor((((p.xy * 0.5) + vec2(0.5)) * 128.0)), vec2(0.0), vec2(127.0))));
    float _e188 = u0.layers[map].x;
    vec4 _e190 = encoded(page_1.x, page_1.y, 0, int(_e188));
    _fs2p_location0 = _e190;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
    float2 screen [[user(locn0)]];
};

struct Lamps {
    float4x4 from_clip;
    float4 source;
    float4 grid;
    float4 control;
    float4x4 maps[16];
    float4 layers_[16];
};

struct view_vertex_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(view_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

inline __attribute__((always_inline)) bool is_finite(float x) {
    return abs(x) <= 3.4e38f;
}

inline __attribute__((always_inline)) bool are_finite(float4 v) {
    return ((is_finite(v.x) && is_finite(v.y)) && is_finite(v.z)) && is_finite(v.w);
}

inline __attribute__((always_inline)) float byte(uint bits, uint i) {
    return float(int((bits >> (i * uint(8))) & uint(255))) / 255.0f;
}

inline __attribute__((always_inline)) float4 encoded(int x, int y, int level_, int layer) {
    uint bits = (((uint(2147483648u) | uint(x)) | (uint(y) << uint(11))) | (uint(level_) << uint(22))) | (uint(layer) << uint(27));
    return float4(byte(bits, uint(0)), byte(bits, uint(1)), byte(bits, uint(2)), byte(bits, uint(3)));
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Lamps& lamps [[buffer(1)]], texture2d<float> depths [[texture(0)]]) {
    float4 nothing = float4(0.0f);
    float2 size_ = lamps.source.xy;
    float2 pixel = clamp(floor((corner.screen + lamps.grid.zw / lamps.grid.xy) * size_), float2(0.0f), size_ - 1.0f);
    float depth = depths.read(uint2(int2(int2(float2(pixel.x, select(pixel.y, size_.y - 1.0f - pixel.y, lamps.source.w > 0.5f)))))).x;
    if (!((depth >= 0.0f) && (depth < 1.0f))) {
        return nothing;
    }
    float4 h = lamps.from_clip * float4((pixel + 0.5f) / size_ * 2.0f - 1.0f, select(depth * 2.0f - 1.0f, depth, lamps.source.z > 0.5f), 1.0f);
    if ((!are_finite(h)) || (h.w <= 1e-8f)) {
        return nothing;
    }
    int count = int(lamps.control.x);
    if ((count < 1) || (count > 16)) {
        return nothing;
    }
    int2 cell = int2(int2(clamp(floor(corner.screen * lamps.grid.xy), float2(0.0f), lamps.grid.xy - 1.0f)));
    int map = (cell.x + cell.y * 3 + int(lamps.control.y)) % count;
    float4 q = lamps.maps[map] * float4(h.xyz / h.w, 1.0f);
    if ((!are_finite(q)) || (q.w <= 0.0f)) {
        return nothing;
    }
    float3 p = q.xyz / q.w;
    if (!((((abs(p.x) <= 1.0f) && (abs(p.y) <= 1.0f)) && (p.z >= 0.0f)) && (p.z <= 1.0f))) {
        return nothing;
    }
    int2 page = int2(int2(clamp(floor((p.xy * 0.5f + 0.5f) * 128.0f), float2(0.0f), float2(127.0f))));
    return encoded(page.x, page.y, 0, int(lamps.layers_[map].x));
}

)");

} // namespace lamps

namespace ground {

inline constexpr const char* kVertex = R"(
struct Ground {
    mat4x4 to_clip;
    vec4 eye;
    vec4 morph;
};
struct Point {
    vec4 position;
};
layout(std140) uniform U0 { Ground u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec2 _p2vs_location1;

void main() {
    vec3 place = _p2vs_location0;
    vec2 coarse = _p2vs_location1;
    Ground ground = u0;
    float far = clamp(((length((ground.eye.xyz - place)) - ground.morph.x) / max((ground.morph.y - ground.morph.x), 0.001)), 0.0, 1.0);
    Point _tmp_return = Point((ground.to_clip * vec4(place.x, mix(place.y, coarse.x, far), place.z, 1.0)));
    gl_Position = _tmp_return.position;
    return;
}
)";

inline constexpr const char* kFragment = R"(
void main() {
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Ground {
    float4x4 to_clip;
    float4 eye;
    float4 morph;
};

struct Point {
    float4 position [[position]];
};

struct ground_vertex_in {
    float3 place [[attribute(0)]];
    float2 coarse [[attribute(1)]];
};

vertex Point vs_main(ground_vertex_in in_ [[stage_in]], constant Ground& ground [[buffer(1)]]) {
    float3 place = in_.place;
    float2 coarse = in_.coarse;
    float far = clamp((length(ground.eye.xyz - place) - ground.morph.x) / max(ground.morph.y - ground.morph.x, 0.001f), 0.0f, 1.0f);
    return Point{ground.to_clip * float4(place.x, mix(place.y, coarse.x, far), place.z, 1.0f)};
}

fragment void fs_main() {
}

)");

} // namespace ground

namespace clear {

inline constexpr const char* kVertex = R"(
struct Point {
    vec4 position;
};
layout(location = 0) in vec2 _p2vs_location0;

void main() {
    vec2 at_1 = _p2vs_location0;
    Point _tmp_return = Point(vec4(at_1, 1.0, 1.0));
    gl_Position = _tmp_return.position;
    return;
}
)";

inline constexpr const char* kFragment = R"(
void main() {
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Point {
    float4 position [[position]];
};

fragment void fs_main() {
}

struct clear_vertex_in {
    float2 at [[attribute(0)]];
};

vertex Point vs_main(clear_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Point{float4(at, 1.0f, 1.0f)};
}

)");

} // namespace clear

namespace copy {

inline constexpr const char* kVertex = R"(
struct Texels {
    vec4 position;
    vec4 texels;
};
layout(location = 0) in vec2 _p2vs_location0;
layout(location = 1) in vec4 _p2vs_location1;
smooth out vec4 _vs2fs_location0;

void main() {
    vec2 at_2 = _p2vs_location0;
    vec4 texels = _p2vs_location1;
    Texels _tmp_return = Texels(vec4(at_2, 0.0, 1.0), texels);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.texels;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Texels {
    vec4 position;
    vec4 texels;
};
struct Depth {
    float depth;
};
uniform highp sampler2D tex0;

smooth in vec4 _vs2fs_location0;

void main() {
    Texels corner_3 = Texels(gl_FragCoord, _vs2fs_location0);
    vec4 _e7 = texelFetch(tex0, ivec2(ivec2(corner_3.texels.zw)), 0);
    Depth _tmp_return = Depth(_e7.x);
    gl_FragDepth = _tmp_return.depth;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Texels {
    float4 position [[position]];
    float4 texels [[user(locn0)]];
};

struct Depth {
    float depth [[depth(any)]];
};

struct texel_vertex_in {
    float2 at [[attribute(0)]];
    float4 texels [[attribute(1)]];
};

vertex Texels vs_main(texel_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    float4 texels = in_.texels;
    return Texels{float4(at, 0.0f, 1.0f), texels};
}

fragment Depth fs_main(Texels corner [[stage_in]], texture2d<float> drawn [[texture(0)]]) {
    return Depth{drawn.read(uint2(int2(int2(corner.texels.zw)))).x};
}
)");

} // namespace copy

namespace merge {

inline constexpr const char* kVertex = R"(
struct Texels {
    vec4 position;
    vec4 texels;
};
layout(location = 0) in vec2 _p2vs_location0;
layout(location = 1) in vec4 _p2vs_location1;
smooth out vec4 _vs2fs_location0;

void main() {
    vec2 at_2 = _p2vs_location0;
    vec4 texels = _p2vs_location1;
    Texels _tmp_return = Texels(vec4(at_2, 0.0, 1.0), texels);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.texels;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Texels {
    vec4 position;
    vec4 texels;
};
struct Depth {
    float depth;
};
uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

smooth in vec4 _vs2fs_location0;

void main() {
    Texels corner_4 = Texels(gl_FragCoord, _vs2fs_location0);
    vec4 _e10 = texelFetch(tex1, ivec2(ivec2(max(corner_4.texels.zw, vec2(0.0)))), 0);
    float near = _e10.x;
    vec4 _e18 = texelFetch(tex0, ivec2(ivec2(corner_4.texels.xy)), 0);
    Depth _tmp_return = Depth(min(_e18.x, ((corner_4.texels.z < 0.0) ? 1.0 : near)));
    gl_FragDepth = _tmp_return.depth;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Texels {
    float4 position [[position]];
    float4 texels [[user(locn0)]];
};

struct Depth {
    float depth [[depth(any)]];
};

struct texel_vertex_in {
    float2 at [[attribute(0)]];
    float4 texels [[attribute(1)]];
};

vertex Texels vs_main(texel_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    float4 texels = in_.texels;
    return Texels{float4(at, 0.0f, 1.0f), texels};
}

fragment Depth fs_main(Texels corner [[stage_in]], texture2d<float> still [[texture(0)]], texture2d<float> moving [[texture(1)]]) {
    float near = moving.read(uint2(int2(int2(max(corner.texels.zw, float2(0.0f)))))).x;
    return Depth{min(still.read(uint2(int2(int2(corner.texels.xy)))).x, select(near, 1.0f, corner.texels.z < 0.0f))};
}
)");

} // namespace merge

} // namespace nemi::render::page_views
