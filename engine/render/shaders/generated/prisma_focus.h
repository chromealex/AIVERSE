// Made by tools/fledge/shaders.py from prisma_focus.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::prisma_focus {

namespace depth_of_field {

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
struct Field {
    vec4 px;
    vec4 p0_;
    vec4 depth_info;
    vec4 focus_info;
};
layout(std140) uniform U0 { Field u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

float view_depth(float d, vec4 info) {
    if ((info.z > 0.5)) {
        return mix(info.x, info.y, d);
    }
    float denominator = max((info.y - (d * (info.y - info.x))), 0.0001);
    return ((info.x * info.y) / denominator);
}

float circle(float dist, vec4 focus, float intensity) {
    float range = max(focus.y, 0.01);
    return (clamp(((abs((dist - focus.x)) - (range * 0.5)) / range), 0.0, 1.0) * intensity);
}

float reach(float coc_px, float offset_px) {
    return clamp(((coc_px - offset_px) + 1.0), 0.0, 1.0);
}

void main() {
    S1_Corner corner_var = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec3 sum = vec3(0.0);
    vec3 sum_1 = vec3(0.0);
    float weight = 1.0;
    int i = 0;
    Field u = u0;
    vec2 s = corner_var.at;
    vec2 _e6 = turned(s, u.px.z);
    if ((u.focus_info.w < 0.5)) {
        vec4 _e14 = textureLod(tex0, vec2(_e6), 0.0);
        vec3 original = _e14.xyz;
        vec4 _e19 = textureLod(tex1, vec2(_e6), 0.0);
        float depth_of_field_depth_1 = _e19.x;
        float coc = (clamp(((abs((depth_of_field_depth_1 - u.p0_.x)) - (u.p0_.y * 0.5)) / max(u.p0_.y, 0.0001)), 0.0, 1.0) * u.p0_.w);
        vec2 radius = ((u.px.xy * u.p0_.z) * coc);
        sum = (original * 2.0);
        vec3 _e50 = sum;
        vec4 _e58 = textureLod(tex0, vec2((_e6 + vec2(radius.x, 0.0))), 0.0);
        sum = (_e50 + _e58.xyz);
        vec3 _e61 = sum;
        vec4 _e70 = textureLod(tex0, vec2((_e6 + vec2(-(radius.x), 0.0))), 0.0);
        sum = (_e61 + _e70.xyz);
        vec3 _e73 = sum;
        vec4 _e81 = textureLod(tex0, vec2((_e6 + vec2(0.0, radius.y))), 0.0);
        sum = (_e73 + _e81.xyz);
        vec3 _e84 = sum;
        vec4 _e93 = textureLod(tex0, vec2((_e6 + vec2(0.0, -(radius.y)))), 0.0);
        sum = (_e84 + _e93.xyz);
        vec3 _e96 = sum;
        vec4 _e105 = textureLod(tex0, vec2((_e6 + (radius * vec2(0.7071, 0.7071)))), 0.0);
        sum = (_e96 + _e105.xyz);
        vec3 _e108 = sum;
        vec4 _e117 = textureLod(tex0, vec2((_e6 + (radius * vec2(-0.7071, 0.7071)))), 0.0);
        sum = (_e108 + _e117.xyz);
        vec3 _e120 = sum;
        vec4 _e129 = textureLod(tex0, vec2((_e6 + (radius * vec2(0.7071, -0.7071)))), 0.0);
        sum = (_e120 + _e129.xyz);
        vec3 _e132 = sum;
        vec4 _e141 = textureLod(tex0, vec2((_e6 + (radius * vec2(-0.7071, -0.7071)))), 0.0);
        sum = (_e132 + _e141.xyz);
        vec3 _e144 = sum;
        _fs2p_location0 = vec4((_e144 * 0.1), 1.0);
        return;
    }
    vec4 center = textureLod(tex0, vec2(_e6), 0.0);
    float max_px = (u.p0_.z * u.p0_.w);
    if ((max_px <= 1e-5)) {
        _fs2p_location0 = center;
        return;
    }
    vec4 _e163 = textureLod(tex1, vec2(_e6), 0.0);
    float raw_depth = _e163.x;
    float _e166 = view_depth(raw_depth, u.depth_info);
    float center_distance = ((raw_depth >= 0.99999) ? u.depth_info.y : _e166);
    float _e175 = circle(center_distance, u.focus_info, u.p0_.w);
    float center_px = (_e175 * u.p0_.z);
    float tolerance = max(u.focus_info.z, 0.001);
    float near_field = step(center_distance, (u.focus_info.x - (max(u.focus_info.y, 0.01) * 0.5)));
    sum_1 = center.xyz;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e282 = i;
            i = (_e282 + 1);
        }
        loop_init = false;
        int _e200 = i;
        if ((_e200 < 24)) {
        } else {
            break;
        }
        {
            int _e202 = i;
            float ring = (float((_e202 / 8)) + 1.0);
            int _e208 = i;
            int _e209 = i;
            float angle = ((float((_e208 - ((_e209 / 8) * 8))) * 0.785398) + (ring * 0.261799));
            float offset_px_1 = ((max_px * ring) / 3.0);
            vec2 _e239 = turned(clamp((s + ((u.px.xy * offset_px_1) * vec2(cos(angle), sin(angle)))), vec2(0.0), vec2(1.0)), u.px.z);
            vec4 _e243 = textureLod(tex1, vec2(_e239), 0.0);
            float tap_depth = _e243.x;
            float _e246 = view_depth(tap_depth, u.depth_info);
            float tap_distance = ((tap_depth >= 0.99999) ? u.depth_info.y : _e246);
            float _e255 = circle(tap_distance, u.focus_info, u.p0_.w);
            float tap_px = (_e255 * u.p0_.z);
            float nearer = (1.0 - smoothstep(0.0, tolerance, (center_distance - tap_distance)));
            float _e264 = reach(tap_px, offset_px_1);
            float _e267 = reach(mix(min(tap_px, center_px), center_px, near_field), offset_px_1);
            float w = mix(_e264, _e267, nearer);
            if ((w <= 1e-5)) {
                continue;
            }
            vec3 _e271 = sum_1;
            vec4 _e275 = textureLod(tex0, vec2(_e239), 0.0);
            sum_1 = (_e271 + (_e275.xyz * w));
            float _e279 = weight;
            weight = (_e279 + w);
        }
    }
    vec3 _e284 = sum_1;
    float _e285 = weight;
    _fs2p_location0 = vec4((_e284 / vec3(max(_e285, 0.0001))), center.w);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct Field {
    float4 px;
    float4 p0;
    float4 depth_info;
    float4 focus_info;
};

inline __attribute__((always_inline)) S1_Corner corner(float2 at) {
    return S1_Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

struct screen_vertex_in {
    float2 at [[attribute(0)]];
};

vertex S1_Corner vs_main(screen_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return corner(at);
}

inline __attribute__((always_inline)) float2 turned(float2 at, float flip) {
    return float2(at.x, select(at.y, 1.0f - at.y, flip > 0.5f));
}

inline __attribute__((always_inline)) float view_depth(float d, float4 info) {
    if (info.z > 0.5f) {
        return mix(info.x, info.y, d);
    }
    float denominator = max(info.y - d * (info.y - info.x), 0.0001f);
    return info.x * info.y / denominator;
}

inline __attribute__((always_inline)) float circle(float dist, float4 focus, float intensity) {
    float range = max(focus.y, 0.01f);
    return clamp((abs(dist - focus.x) - range * 0.5f) / range, 0.0f, 1.0f) * intensity;
}

inline __attribute__((always_inline)) float reach(float coc_px, float offset_px) {
    return clamp(coc_px - offset_px + 1.0f, 0.0f, 1.0f);
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant Field& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> depth [[texture(1)]], sampler depth_sampler [[sampler(1)]]) {
    float2 s = corner_var.at;
    float2 uv = turned(s, u.px.z);
    if (u.focus_info.w < 0.5f) {
        float3 original = picture.sample(picture_sampler, uv, level(0.0f)).xyz;
        float depth = depth.sample(depth_sampler, uv, level(0.0f)).x;
        float coc = clamp((abs(depth - u.p0.x) - u.p0.y * 0.5f) / max(u.p0.y, 0.0001f), 0.0f, 1.0f) * u.p0.w;
        float2 radius = u.px.xy * u.p0.z * coc;
        float3 sum = original * 2.0f;
        sum = sum + picture.sample(picture_sampler, uv + float2(radius.x, 0.0f), level(0.0f)).xyz;
        sum = sum + picture.sample(picture_sampler, uv + float2(-radius.x, 0.0f), level(0.0f)).xyz;
        sum = sum + picture.sample(picture_sampler, uv + float2(0.0f, radius.y), level(0.0f)).xyz;
        sum = sum + picture.sample(picture_sampler, uv + float2(0.0f, -radius.y), level(0.0f)).xyz;
        sum = sum + picture.sample(picture_sampler, uv + radius * float2(0.7071f, 0.7071f), level(0.0f)).xyz;
        sum = sum + picture.sample(picture_sampler, uv + radius * float2(-0.7071f, 0.7071f), level(0.0f)).xyz;
        sum = sum + picture.sample(picture_sampler, uv + radius * float2(0.7071f, -0.7071f), level(0.0f)).xyz;
        sum = sum + picture.sample(picture_sampler, uv + radius * float2(-0.7071f, -0.7071f), level(0.0f)).xyz;
        return float4(sum * 0.1f, 1.0f);
    }
    float4 center = picture.sample(picture_sampler, uv, level(0.0f));
    float max_px = u.p0.z * u.p0.w;
    if (max_px <= 1e-5f) {
        return center;
    }
    float raw_depth = depth.sample(depth_sampler, uv, level(0.0f)).x;
    float center_distance = select(view_depth(raw_depth, u.depth_info), u.depth_info.y, raw_depth >= 0.99999f);
    float center_px = circle(center_distance, u.focus_info, u.p0.w) * u.p0.z;
    float tolerance = max(u.focus_info.z, 0.001f);
    float near_field = step(center_distance, u.focus_info.x - max(u.focus_info.y, 0.01f) * 0.5f);
    float3 sum = center.xyz;
    float weight = float(1.0f);
    for (int i = 0, i_end1 = 24; i < i_end1; i++) {
        float ring = float(i / 8) + 1.0f;
        float angle = float(i - i / 8 * 8) * 0.785398f + ring * 0.261799f;
        float offset_px = max_px * ring / 3.0f;
        float2 sample_uv = turned(clamp(s + u.px.xy * offset_px * float2(cos(angle), sin(angle)), float2(0.0f), float2(1.0f)), u.px.z);
        float tap_depth = depth.sample(depth_sampler, sample_uv, level(0.0f)).x;
        float tap_distance = select(view_depth(tap_depth, u.depth_info), u.depth_info.y, tap_depth >= 0.99999f);
        float tap_px = circle(tap_distance, u.focus_info, u.p0.w) * u.p0.z;
        float nearer = 1.0f - smoothstep(0.0f, tolerance, center_distance - tap_distance);
        float w = mix(reach(tap_px, offset_px), reach(mix(min(tap_px, center_px), center_px, near_field), offset_px), nearer);
        if (w <= 1e-5f) {
            continue;
        }
        sum = sum + picture.sample(picture_sampler, sample_uv, level(0.0f)).xyz * w;
        weight += w;
    }
    return float4(sum / max(weight, 0.0001f), center.w);
}

inline __attribute__((always_inline)) float close_depth(float d, float4 depth_info) {
    if (depth_info.z > 0.5f) {
        return mix(depth_info.x, depth_info.y, d);
    }
    float den = 1.0f - d + d * (depth_info.x / depth_info.y);
    return min(depth_info.y, depth_info.x / max(den, 1e-12f));
}

inline __attribute__((always_inline)) float2 way(float2 d, float flip) {
    return float2(d.x, select(d.y, -d.y, flip > 0.5f));
}

inline __attribute__((always_inline)) float far_circle(float distance_, float focus_distance, float sharp_range, float gradual_range) {
    float gap = max(0.0f, distance_ - focus_distance - 0.5f * sharp_range);
    float t = select(clamp(gap / sharp_range, 0.0f, 1.0f), gap / (gap + gradual_range), gradual_range > 0.0f);
    return t * t * (3.0f - 2.0f * t);
}

inline __attribute__((always_inline)) float2 disk(int i) {
    int part = i / 8;
    float4x4 pairs = float4x4(float4(0.14433756f, 0.0f, -0.18434222f, 0.16887258f), float4(0.028216532f, -0.32151282f, 0.23235142f, 0.3030613f), float4(-0.42639345f, -0.075422995f, 0.4039171f, -0.256939f), float4(-0.13510236f, 0.5025741f, -0.25765485f, -0.49609876f));
    if (part == 1) {
        pairs = float4x4(float4(0.559008f, 0.20414881f, -0.58155465f, 0.2400573f), float4(0.28034776f, -0.5990869f, 0.20716988f, 0.6604902f), float4(-0.6244124f, -0.36185977f, 0.7325068f, -0.16103958f), float4(-0.44703752f, 0.63586485f, -0.103276014f, -0.7969739f));
    }
    if (part == 2) {
        pairs = float4x4(float4(0.6340135f, 0.53434724f, -0.8531834f, 0.035281807f), float4(0.6223318f, -0.6193032f, -0.04163641f, 0.9004257f), float4(-0.5921507f, -0.7095944f, 0.93803203f, 0.1262109f), float4(-0.79479265f, 0.55299604f, 0.21718308f, -0.9654005f));
    }
    if (part == 3) {
        pairs = float4x4(float4(0.05230431f, 0.1345273f, -0.2241957f, -0.11061774f), float4(0.30988532f, -0.090209454f, -0.19826463f, 0.32638088f), float4(-0.0842176f, -0.42474392f, 0.3858449f, 0.2833556f), float4(-0.517373f, 0.056200434f, 0.36901248f, -0.41991642f));
    }
    if (part == 4) {
        pairs = float4x4(float4(0.012297137f, 0.594992f, -0.434482f, -0.45503706f), float4(0.65995944f, 0.044199165f, -0.54052514f, 0.4324341f), float4(0.110993646f, -0.7131015f, 0.4155362f, 0.6243634f), float4(-0.75464183f, -0.186232f, 0.70538086f, -0.38505992f));
    }
    if (part == 5) {
        pairs = float4x4(float4(-0.26827836f, 0.7845551f, -0.342056f, -0.7824093f), float4(0.8027281f, 0.35561344f, -0.8543139f, 0.28748518f), float4(0.44678447f, -0.8090428f, 0.22228663f, 0.92001194f), float4(-0.80342317f, -0.54038066f, 0.9784863f, -0.14741524f));
    }
    float4 pair = pairs[(i % 8) / 2];
    return select(pair.zw, pair.xy, (i % 2) == 0);
}
)");

} // namespace depth_of_field

namespace macro_meter {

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
struct Close {
    vec4 px;
    vec4 depth_info;
    vec4 lens;
    vec4 focus;
    vec4 source;
    vec4 plane;
};
layout(std140) uniform U0 { Close u0; };

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

float close_depth(float d_1, vec4 depth_info) {
    if ((depth_info.z > 0.5)) {
        return mix(depth_info.x, depth_info.y, d_1);
    }
    float den = ((1.0 - d_1) + (d_1 * (depth_info.x / depth_info.y)));
    return min(depth_info.y, (depth_info.x / max(den, 1e-12)));
}

void main() {
    S1_Corner corner_var_1 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    float chosen = 0.0;
    float first = 0.0;
    float second = 1.0;
    int i_1 = 0;
    float raw = 0.0;
    float filtered = 0.0;
    float cap = 0.0;
    Close u = u0;
    vec2 s = corner_var_1.at;
    vec2 lo = (u.px.xy * 0.5);
    vec2 hi = (vec2(1.0) - lo);
    vec2 anchor = (vec2(0.5) + u.source.xy);
    vec2 _e21 = turned(clamp(anchor, lo, hi), u.px.z);
    vec4 _e23 = textureLod(tex1, vec2(_e21), 0.0);
    float d_3 = _e23.x;
    chosen = (((d_3 >= 0.0) && (d_3 < 1.0)) ? d_3 : 1.0);
    if ((u.source.w > 0.0)) {
        float _e37 = chosen;
        first = _e37;
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e89 = i_1;
                i_1 = (_e89 + 1);
            }
            loop_init = false;
            int _e44 = i_1;
            if ((_e44 < 9)) {
            } else {
                break;
            }
            {
                int _e46 = i_1;
                if ((_e46 == 4)) {
                    continue;
                }
                int _e49 = i_1;
                int _e55 = i_1;
                vec2 offset_1 = ((vec2(float(((_e49 - 3 * (_e49 / 3)) - 1)), float(((_e55 / 3) - 1))) * u.px.xy) * u.source.w);
                vec2 _e74 = turned(clamp((anchor + offset_1), lo, hi), u.px.z);
                vec4 _e76 = textureLod(tex1, vec2(_e74), 0.0);
                float tap = _e76.x;
                if (((tap >= 0.0) && (tap < 1.0))) {
                    float _e83 = first;
                    if ((tap < _e83)) {
                        float _e85 = first;
                        second = _e85;
                        first = tap;
                    } else {
                        float _e86 = second;
                        if ((tap < _e86)) {
                            second = tap;
                        }
                    }
                }
            }
        }
        float _e91 = chosen;
        float _e92 = second;
        chosen = min(_e91, _e92);
    }
    raw = u.lens.x;
    float _e97 = chosen;
    if ((_e97 < 1.0)) {
        float _e100 = chosen;
        float _e102 = close_depth(_e100, u.depth_info);
        raw = _e102;
    }
    float _e103 = raw;
    filtered = _e103;
    cap = u.focus.x;
    if ((u.source.z > 0.5)) {
        vec4 old = textureLod(tex2, vec2(vec2(0.5)), 0.0);
        if ((((((old.w > 0.5) && (old.x >= u.depth_info.x)) && (old.x <= u.depth_info.y)) && (old.z >= 0.0)) && (old.z <= 24.0))) {
            float _e140 = raw;
            filtered = mix(old.x, _e140, u.focus.w);
            cap = min(u.focus.x, mix(old.z, u.focus.x, u.focus.w));
        }
    }
    float _e153 = filtered;
    float _e154 = raw;
    float _e155 = cap;
    _fs2p_location0 = vec4(_e153, _e154, _e155, 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct Close {
    float4 px;
    float4 depth_info;
    float4 lens;
    float4 focus;
    float4 source;
    float4 plane;
};

inline __attribute__((always_inline)) S1_Corner corner(float2 at) {
    return S1_Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

struct screen_vertex_in {
    float2 at [[attribute(0)]];
};

vertex S1_Corner vs_main(screen_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return corner(at);
}

inline __attribute__((always_inline)) float2 turned(float2 at, float flip) {
    return float2(at.x, select(at.y, 1.0f - at.y, flip > 0.5f));
}

inline __attribute__((always_inline)) float view_depth(float d, float4 info) {
    if (info.z > 0.5f) {
        return mix(info.x, info.y, d);
    }
    float denominator = max(info.y - d * (info.y - info.x), 0.0001f);
    return info.x * info.y / denominator;
}

inline __attribute__((always_inline)) float circle(float dist, float4 focus, float intensity) {
    float range = max(focus.y, 0.01f);
    return clamp((abs(dist - focus.x) - range * 0.5f) / range, 0.0f, 1.0f) * intensity;
}

inline __attribute__((always_inline)) float reach(float coc_px, float offset_px) {
    return clamp(coc_px - offset_px + 1.0f, 0.0f, 1.0f);
}

inline __attribute__((always_inline)) float close_depth(float d, float4 depth_info) {
    if (depth_info.z > 0.5f) {
        return mix(depth_info.x, depth_info.y, d);
    }
    float den = 1.0f - d + d * (depth_info.x / depth_info.y);
    return min(depth_info.y, depth_info.x / max(den, 1e-12f));
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant Close& u [[buffer(1)]], texture2d<float> depth [[texture(1)]], sampler depth_sampler [[sampler(1)]], texture2d<float> state [[texture(2)]], sampler state_sampler [[sampler(2)]]) {
    float2 s = corner_var.at;
    float2 lo = u.px.xy * 0.5f;
    float2 hi = float2(1.0f) - lo;
    float2 anchor = float2(0.5f) + u.source.xy;
    float d = depth.sample(depth_sampler, turned(clamp(anchor, lo, hi), u.px.z), level(0.0f)).x;
    float chosen = select(1.0f, d, (d >= 0.0f) && (d < 1.0f));
    if (u.source.w > 0.0f) {
        float first = chosen;
        float second = float(1.0f);
        for (int i = 0, i_end2 = 9; i < i_end2; i++) {
            if (i == 4) {
                continue;
            }
            float2 offset = float2(float((i % 3) - 1), float(i / 3 - 1)) * u.px.xy * u.source.w;
            float tap = depth.sample(depth_sampler, turned(clamp(anchor + offset, lo, hi), u.px.z), level(0.0f)).x;
            if ((tap >= 0.0f) && (tap < 1.0f)) {
                if (tap < first) {
                    second = first;
                    first = tap;
                } else if (tap < second) {
                    second = tap;
                }
            }
        }
        chosen = min(chosen, second);
    }
    float raw = u.lens.x;
    if (chosen < 1.0f) {
        raw = close_depth(chosen, u.depth_info);
    }
    float filtered = raw;
    float cap = u.focus.x;
    if (u.source.z > 0.5f) {
        float4 old = state.sample(state_sampler, float2(0.5f), level(0.0f));
        if (((((old.w > 0.5f) && (old.x >= u.depth_info.x)) && (old.x <= u.depth_info.y)) && (old.z >= 0.0f)) && (old.z <= 24.0f)) {
            filtered = mix(old.x, raw, u.focus.w);
            cap = min(u.focus.x, mix(old.z, u.focus.x, u.focus.w));
        }
    }
    return float4(filtered, raw, cap, 1.0f);
}

inline __attribute__((always_inline)) float2 way(float2 d, float flip) {
    return float2(d.x, select(d.y, -d.y, flip > 0.5f));
}

inline __attribute__((always_inline)) float far_circle(float distance_, float focus_distance, float sharp_range, float gradual_range) {
    float gap = max(0.0f, distance_ - focus_distance - 0.5f * sharp_range);
    float t = select(clamp(gap / sharp_range, 0.0f, 1.0f), gap / (gap + gradual_range), gradual_range > 0.0f);
    return t * t * (3.0f - 2.0f * t);
}

inline __attribute__((always_inline)) float2 disk(int i) {
    int part = i / 8;
    float4x4 pairs = float4x4(float4(0.14433756f, 0.0f, -0.18434222f, 0.16887258f), float4(0.028216532f, -0.32151282f, 0.23235142f, 0.3030613f), float4(-0.42639345f, -0.075422995f, 0.4039171f, -0.256939f), float4(-0.13510236f, 0.5025741f, -0.25765485f, -0.49609876f));
    if (part == 1) {
        pairs = float4x4(float4(0.559008f, 0.20414881f, -0.58155465f, 0.2400573f), float4(0.28034776f, -0.5990869f, 0.20716988f, 0.6604902f), float4(-0.6244124f, -0.36185977f, 0.7325068f, -0.16103958f), float4(-0.44703752f, 0.63586485f, -0.103276014f, -0.7969739f));
    }
    if (part == 2) {
        pairs = float4x4(float4(0.6340135f, 0.53434724f, -0.8531834f, 0.035281807f), float4(0.6223318f, -0.6193032f, -0.04163641f, 0.9004257f), float4(-0.5921507f, -0.7095944f, 0.93803203f, 0.1262109f), float4(-0.79479265f, 0.55299604f, 0.21718308f, -0.9654005f));
    }
    if (part == 3) {
        pairs = float4x4(float4(0.05230431f, 0.1345273f, -0.2241957f, -0.11061774f), float4(0.30988532f, -0.090209454f, -0.19826463f, 0.32638088f), float4(-0.0842176f, -0.42474392f, 0.3858449f, 0.2833556f), float4(-0.517373f, 0.056200434f, 0.36901248f, -0.41991642f));
    }
    if (part == 4) {
        pairs = float4x4(float4(0.012297137f, 0.594992f, -0.434482f, -0.45503706f), float4(0.65995944f, 0.044199165f, -0.54052514f, 0.4324341f), float4(0.110993646f, -0.7131015f, 0.4155362f, 0.6243634f), float4(-0.75464183f, -0.186232f, 0.70538086f, -0.38505992f));
    }
    if (part == 5) {
        pairs = float4x4(float4(-0.26827836f, 0.7845551f, -0.342056f, -0.7824093f), float4(0.8027281f, 0.35561344f, -0.8543139f, 0.28748518f), float4(0.44678447f, -0.8090428f, 0.22228663f, 0.92001194f), float4(-0.80342317f, -0.54038066f, 0.9784863f, -0.14741524f));
    }
    float4 pair = pairs[(i % 8) / 2];
    return select(pair.zw, pair.xy, (i % 2) == 0);
}
)");

} // namespace macro_meter

namespace macro_far {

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
struct Close {
    vec4 px;
    vec4 depth_info;
    vec4 lens;
    vec4 focus;
    vec4 source;
    vec4 plane;
};
layout(std140) uniform U0 { Close u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

float close_depth(float d_1, vec4 depth_info) {
    if ((depth_info.z > 0.5)) {
        return mix(depth_info.x, depth_info.y, d_1);
    }
    float den = ((1.0 - d_1) + (d_1 * (depth_info.x / depth_info.y)));
    return min(depth_info.y, (depth_info.x / max(den, 1e-12)));
}

vec2 way(vec2 d_2, float flip_1) {
    return vec2(d_2.x, ((flip_1 > 0.5) ? -(d_2.y) : d_2.y));
}

float far_circle(float distance_, float focus_distance_1, float sharp_range, float gradual_range) {
    float gap = max(0.0, ((distance_ - focus_distance_1) - (0.5 * sharp_range)));
    float t = ((gradual_range > 0.0) ? (gap / (gap + gradual_range)) : clamp((gap / sharp_range), 0.0, 1.0));
    return ((t * t) * (3.0 - (2.0 * t)));
}

vec2 disk(int i_3) {
    mat4x4 pairs = mat4x4(vec4(0.14433756, 0.0, -0.18434222, 0.16887258), vec4(0.028216532, -0.32151282, 0.23235142, 0.3030613), vec4(-0.42639345, -0.075422995, 0.4039171, -0.256939), vec4(-0.13510236, 0.5025741, -0.25765485, -0.49609876));
    int part = (i_3 / 8);
    if ((part == 1)) {
        pairs = mat4x4(vec4(0.559008, 0.20414881, -0.58155465, 0.2400573), vec4(0.28034776, -0.5990869, 0.20716988, 0.6604902), vec4(-0.6244124, -0.36185977, 0.7325068, -0.16103958), vec4(-0.44703752, 0.63586485, -0.103276014, -0.7969739));
    }
    if ((part == 2)) {
        pairs = mat4x4(vec4(0.6340135, 0.53434724, -0.8531834, 0.035281807), vec4(0.6223318, -0.6193032, -0.04163641, 0.9004257), vec4(-0.5921507, -0.7095944, 0.93803203, 0.1262109), vec4(-0.79479265, 0.55299604, 0.21718308, -0.9654005));
    }
    if ((part == 3)) {
        pairs = mat4x4(vec4(0.05230431, 0.1345273, -0.2241957, -0.11061774), vec4(0.30988532, -0.090209454, -0.19826463, 0.32638088), vec4(-0.0842176, -0.42474392, 0.3858449, 0.2833556), vec4(-0.517373, 0.056200434, 0.36901248, -0.41991642));
    }
    if ((part == 4)) {
        pairs = mat4x4(vec4(0.012297137, 0.594992, -0.434482, -0.45503706), vec4(0.65995944, 0.044199165, -0.54052514, 0.4324341), vec4(0.110993646, -0.7131015, 0.4155362, 0.6243634), vec4(-0.75464183, -0.186232, 0.70538086, -0.38505992));
    }
    if ((part == 5)) {
        pairs = mat4x4(vec4(-0.26827836, 0.7845551, -0.342056, -0.7824093), vec4(0.8027281, 0.35561344, -0.8543139, 0.28748518), vec4(0.44678447, -0.8090428, 0.22228663, 0.92001194), vec4(-0.80342317, -0.54038066, 0.9784863, -0.14741524));
    }
    vec4 pair = pairs[((i_3 - 8 * (i_3 / 8)) / 2)];
    return (((i_3 - 2 * (i_3 / 2)) == 0) ? pair.xy : pair.zw);
}

void main() {
    S1_Corner corner_var_2 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    float focus_distance = 0.0;
    float raw_distance = 0.0;
    float cap_1 = 0.0;
    float max_radius = 0.0;
    float middle_weight = 0.0;
    vec3 sum_2 = vec3(0.0);
    float weight_1 = 1.0;
    int i_2 = 0;
    float offset = 0.0;
    vec2 displacement = vec2(0.0);
    bool local = false;
    float reach_var = 0.0;
    vec3 blurred = vec3(0.0);
    Close u = u0;
    vec2 s = corner_var_2.at;
    vec2 lo = (u.px.xy * 0.5);
    vec2 hi = (vec2(1.0) - lo);
    vec2 _e13 = turned(s, u.px.z);
    vec2 center_index = floor((clamp(_e13, lo, hi) / u.px.xy));
    vec2 center_uv = ((center_index + vec2(0.5)) * u.px.xy);
    vec4 center = texelFetch(tex0, ivec2(ivec2(center_index)), 0);
    focus_distance = u.lens.x;
    raw_distance = u.lens.x;
    cap_1 = u.focus.x;
    if ((u.source.z > 0.5)) {
        vec4 macro_far_state_1 = textureLod(tex2, vec2(vec2(0.5)), 0.0);
        focus_distance = macro_far_state_1.x;
        raw_distance = macro_far_state_1.y;
        cap_1 = min(u.focus.x, macro_far_state_1.z);
    } else {
        if ((u.focus.z > 0.5)) {
            vec2 _e69 = turned(clamp((vec2(0.5) + u.source.xy), lo, hi), u.px.z);
            vec4 _e71 = textureLod(tex1, vec2(_e69), 0.0);
            float central_depth = _e71.x;
            if (((central_depth >= 0.0) && (central_depth < 1.0))) {
                float _e79 = close_depth(central_depth, u.depth_info);
                focus_distance = _e79;
            }
            float _e80 = focus_distance;
            raw_distance = _e80;
        }
    }
    float _e81 = raw_distance;
    float _e82 = focus_distance;
    float protected_distance = max(_e81, _e82);
    float _e84 = focus_distance;
    float half_height = (((u.depth_info.z > 0.5) ? 1.0 : _e84) / u.lens.y);
    if (!((half_height > 0.0))) {
        _fs2p_location0 = center;
        return;
    }
    float sharp_range_1 = clamp(((2.0 * half_height) * u.lens.w), u.lens.z, 100000000.0);
    float _e108 = focus_distance;
    float gradual_range_1 = ((u.plane.z > 0.5) ? max((2.0 * half_height), ((u.depth_info.z > 0.5) ? 0.0 : _e108)) : 0.0);
    float _e122 = cap_1;
    max_radius = (_e122 * sqrt(clamp((u.focus.y / half_height), 0.0, 1.0)));
    if ((u.plane.y > 0.0)) {
        float _e136 = max_radius;
        max_radius = (_e136 * (1.0 - smoothstep((u.plane.y * 0.5), u.plane.y, half_height)));
    }
    float _e147 = max_radius;
    if (!((_e147 >= 0.25))) {
        _fs2p_location0 = center;
        return;
    }
    vec2 _e157 = way(u.source.xy, u.px.z);
    vec4 _e161 = textureLod(tex1, vec2(clamp((center_uv + _e157), lo, hi)), 0.0);
    float d_3 = _e161.x;
    float _e167 = close_depth(clamp(d_3, 0.0, 1.0), u.depth_info);
    vec2 _e170 = turned(center_uv, u.px.z);
    float center_y = ((((_e170.y * 2.0) - 1.0) * ((u.depth_info.z > 0.5) ? 1.0 : _e167)) / u.lens.y);
    float _e186 = max_radius;
    float _e191 = far_circle(_e167, (protected_distance + (u.plane.x * center_y)), sharp_range_1, gradual_range_1);
    float radius = (_e186 * _e191);
    if (!((radius >= 0.25))) {
        _fs2p_location0 = center;
        return;
    }
    bool disk_var = (u.px.w > 0.5);
    bool adaptive = (u.px.w > 1.5);
    bool compact = (adaptive && (u.focus.w > 0.5));
    middle_weight = (compact ? smoothstep(3.0, 6.0, radius) : 1.0);
    if ((u.depth_info.w < 24.0)) {
        middle_weight = 0.0;
    }
    float extra_weight = ((adaptive && (u.depth_info.w >= 48.0)) ? smoothstep(8.0, 16.0, radius) : 0.0);
    float _e230 = middle_weight;
    int i_end4_ = ((extra_weight > 0.0) ? 48 : ((compact && (_e230 <= 0.0)) ? 12 : 24));
    sum_2 = center.xyz;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e423 = i_2;
            i_2 = (_e423 + 1);
        }
        loop_init = false;
        int _e247 = i_2;
        if ((_e247 < i_end4_)) {
        } else {
            break;
        }
        {
            offset = 0.0;
            displacement = vec2(0.0);
            if (disk_var) {
                int _e254 = i_2;
                int _e255 = i_2;
                int _e260 = i_2;
                int _e264 = i_2;
                int site = ((compact && (_e264 < 24)) ? (((_e255 - 12 * (_e255 / 12)) * 2) + (_e260 / 12)) : _e254);
                vec2 _e269 = disk(site);
                displacement = (radius * _e269);
            } else {
                int _e271 = i_2;
                float ring = (float((_e271 / 8)) + 1.0);
                int _e277 = i_2;
                int _e278 = i_2;
                float angle = ((float((_e277 - ((_e278 / 8) * 8))) * 0.7853982) + (ring * 0.2617994));
                offset = ((radius * ring) / 3.0);
                float _e293 = offset;
                displacement = (_e293 * vec2(cos(angle), sin(angle)));
            }
            vec2 _e300 = displacement;
            vec2 _e304 = way((u.px.xy * _e300), u.px.z);
            vec2 uv = (center_uv + _e304);
            if (disk_var) {
                local = ((((uv.x < lo.x) || (uv.y < lo.y)) || (uv.x > hi.x)) || (uv.y > hi.y));
            } else {
                local = false;
            }
            bool _e324 = local;
            if (_e324) {
                continue;
            }
            vec2 tap_index = floor((clamp(uv, lo, hi) / u.px.xy));
            vec2 tap_uv = ((tap_index + vec2(0.5)) * u.px.xy);
            vec2 _e342 = way(u.source.xy, u.px.z);
            vec4 _e346 = textureLod(tex1, vec2(clamp((tap_uv + _e342), lo, hi)), 0.0);
            float tap_depth = _e346.x;
            float _e352 = close_depth(clamp(tap_depth, 0.0, 1.0), u.depth_info);
            vec2 _e355 = turned(tap_uv, u.px.z);
            float tap_y = ((((_e355.y * 2.0) - 1.0) * ((u.depth_info.z > 0.5) ? 1.0 : _e352)) / u.lens.y);
            float _e375 = far_circle(_e352, (protected_distance + (u.plane.x * tap_y)), sharp_range_1, gradual_range_1);
            if (!((_e375 > 0.0))) {
                continue;
            }
            float _e379 = offset;
            float sample_offset = (disk_var ? length((tap_index - center_index)) : _e379);
            float _e383 = max_radius;
            reach_var = (clamp((((_e383 * _e375) - sample_offset) + 1.0), 0.0, 1.0) * _e375);
            int _e393 = i_2;
            if ((_e393 >= 24)) {
                float _e396 = reach_var;
                reach_var = (_e396 * extra_weight);
            } else {
                int _e398 = i_2;
                if ((compact && (_e398 >= 12))) {
                    float _e402 = reach_var;
                    float _e403 = middle_weight;
                    reach_var = (_e402 * _e403);
                }
            }
            float _e405 = reach_var;
            if (!((_e405 > 0.0))) {
                continue;
            }
            vec3 _e409 = sum_2;
            vec4 _e414 = texelFetch(tex0, ivec2(ivec2(tap_index)), 0);
            float _e416 = reach_var;
            sum_2 = (_e409 + (_e414.xyz * _e416));
            float _e419 = weight_1;
            float _e420 = reach_var;
            weight_1 = (_e419 + _e420);
        }
    }
    vec3 _e425 = sum_2;
    float _e426 = weight_1;
    blurred = (_e425 / vec3(_e426));
    if (disk_var) {
        vec3 _e431 = blurred;
        blurred = mix(center.xyz, _e431, smoothstep(0.25, 1.25, radius));
    }
    vec3 _e436 = blurred;
    _fs2p_location0 = vec4(_e436, center.w);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct Close {
    float4 px;
    float4 depth_info;
    float4 lens;
    float4 focus;
    float4 source;
    float4 plane;
};

inline __attribute__((always_inline)) S1_Corner corner(float2 at) {
    return S1_Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

struct screen_vertex_in {
    float2 at [[attribute(0)]];
};

vertex S1_Corner vs_main(screen_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return corner(at);
}

inline __attribute__((always_inline)) float2 turned(float2 at, float flip) {
    return float2(at.x, select(at.y, 1.0f - at.y, flip > 0.5f));
}

inline __attribute__((always_inline)) float view_depth(float d, float4 info) {
    if (info.z > 0.5f) {
        return mix(info.x, info.y, d);
    }
    float denominator = max(info.y - d * (info.y - info.x), 0.0001f);
    return info.x * info.y / denominator;
}

inline __attribute__((always_inline)) float circle(float dist, float4 focus, float intensity) {
    float range = max(focus.y, 0.01f);
    return clamp((abs(dist - focus.x) - range * 0.5f) / range, 0.0f, 1.0f) * intensity;
}

inline __attribute__((always_inline)) float reach(float coc_px, float offset_px) {
    return clamp(coc_px - offset_px + 1.0f, 0.0f, 1.0f);
}

inline __attribute__((always_inline)) float close_depth(float d, float4 depth_info) {
    if (depth_info.z > 0.5f) {
        return mix(depth_info.x, depth_info.y, d);
    }
    float den = 1.0f - d + d * (depth_info.x / depth_info.y);
    return min(depth_info.y, depth_info.x / max(den, 1e-12f));
}

inline __attribute__((always_inline)) float2 way(float2 d, float flip) {
    return float2(d.x, select(d.y, -d.y, flip > 0.5f));
}

inline __attribute__((always_inline)) float far_circle(float distance_, float focus_distance, float sharp_range, float gradual_range) {
    float gap = max(0.0f, distance_ - focus_distance - 0.5f * sharp_range);
    float t = select(clamp(gap / sharp_range, 0.0f, 1.0f), gap / (gap + gradual_range), gradual_range > 0.0f);
    return t * t * (3.0f - 2.0f * t);
}

inline __attribute__((always_inline)) float2 disk(int i) {
    int part = i / 8;
    float4x4 pairs = float4x4(float4(0.14433756f, 0.0f, -0.18434222f, 0.16887258f), float4(0.028216532f, -0.32151282f, 0.23235142f, 0.3030613f), float4(-0.42639345f, -0.075422995f, 0.4039171f, -0.256939f), float4(-0.13510236f, 0.5025741f, -0.25765485f, -0.49609876f));
    if (part == 1) {
        pairs = float4x4(float4(0.559008f, 0.20414881f, -0.58155465f, 0.2400573f), float4(0.28034776f, -0.5990869f, 0.20716988f, 0.6604902f), float4(-0.6244124f, -0.36185977f, 0.7325068f, -0.16103958f), float4(-0.44703752f, 0.63586485f, -0.103276014f, -0.7969739f));
    }
    if (part == 2) {
        pairs = float4x4(float4(0.6340135f, 0.53434724f, -0.8531834f, 0.035281807f), float4(0.6223318f, -0.6193032f, -0.04163641f, 0.9004257f), float4(-0.5921507f, -0.7095944f, 0.93803203f, 0.1262109f), float4(-0.79479265f, 0.55299604f, 0.21718308f, -0.9654005f));
    }
    if (part == 3) {
        pairs = float4x4(float4(0.05230431f, 0.1345273f, -0.2241957f, -0.11061774f), float4(0.30988532f, -0.090209454f, -0.19826463f, 0.32638088f), float4(-0.0842176f, -0.42474392f, 0.3858449f, 0.2833556f), float4(-0.517373f, 0.056200434f, 0.36901248f, -0.41991642f));
    }
    if (part == 4) {
        pairs = float4x4(float4(0.012297137f, 0.594992f, -0.434482f, -0.45503706f), float4(0.65995944f, 0.044199165f, -0.54052514f, 0.4324341f), float4(0.110993646f, -0.7131015f, 0.4155362f, 0.6243634f), float4(-0.75464183f, -0.186232f, 0.70538086f, -0.38505992f));
    }
    if (part == 5) {
        pairs = float4x4(float4(-0.26827836f, 0.7845551f, -0.342056f, -0.7824093f), float4(0.8027281f, 0.35561344f, -0.8543139f, 0.28748518f), float4(0.44678447f, -0.8090428f, 0.22228663f, 0.92001194f), float4(-0.80342317f, -0.54038066f, 0.9784863f, -0.14741524f));
    }
    float4 pair = pairs[(i % 8) / 2];
    return select(pair.zw, pair.xy, (i % 2) == 0);
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant Close& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], texture2d<float> depth [[texture(1)]], sampler depth_sampler [[sampler(1)]], texture2d<float> state [[texture(2)]], sampler state_sampler [[sampler(2)]]) {
    float2 s = corner_var.at;
    float2 lo = u.px.xy * 0.5f;
    float2 hi = float2(1.0f) - lo;
    float2 center_index = floor(clamp(turned(s, u.px.z), lo, hi) / u.px.xy);
    float2 center_uv = (center_index + float2(0.5f)) * u.px.xy;
    float4 center = picture.read(uint2(int2(int2(center_index))));
    float focus_distance = u.lens.x;
    float raw_distance = u.lens.x;
    float cap = u.focus.x;
    if (u.source.z > 0.5f) {
        float4 state = state.sample(state_sampler, float2(0.5f), level(0.0f));
        focus_distance = state.x;
        raw_distance = state.y;
        cap = min(u.focus.x, state.z);
    } else if (u.focus.z > 0.5f) {
        float central_depth = depth.sample(depth_sampler, turned(clamp(float2(0.5f) + u.source.xy, lo, hi), u.px.z), level(0.0f)).x;
        if ((central_depth >= 0.0f) && (central_depth < 1.0f)) {
            focus_distance = close_depth(central_depth, u.depth_info);
        }
        raw_distance = focus_distance;
    }
    float protected_distance = max(raw_distance, focus_distance);
    float half_height = select(focus_distance, 1.0f, u.depth_info.z > 0.5f) / u.lens.y;
    if (!(half_height > 0.0f)) {
        return center;
    }
    float sharp_range = clamp(2.0f * half_height * u.lens.w, u.lens.z, 100000000.0f);
    float gradual_range = select(0.0f, max(2.0f * half_height, select(focus_distance, 0.0f, u.depth_info.z > 0.5f)), u.plane.z > 0.5f);
    float max_radius = cap * sqrt(clamp(u.focus.y / half_height, 0.0f, 1.0f));
    if (u.plane.y > 0.0f) {
        max_radius *= 1.0f - smoothstep(u.plane.y * 0.5f, u.plane.y, half_height);
    }
    if (!(max_radius >= 0.25f)) {
        return center;
    }
    float d = depth.sample(depth_sampler, clamp(center_uv + way(u.source.xy, u.px.z), lo, hi), level(0.0f)).x;
    float center_distance = close_depth(clamp(d, 0.0f, 1.0f), u.depth_info);
    float center_y = (turned(center_uv, u.px.z).y * 2.0f - 1.0f) * select(center_distance, 1.0f, u.depth_info.z > 0.5f) / u.lens.y;
    float radius = max_radius * far_circle(center_distance, protected_distance + u.plane.x * center_y, sharp_range, gradual_range);
    if (!(radius >= 0.25f)) {
        return center;
    }
    bool disk_var = u.px.w > 0.5f;
    bool adaptive = u.px.w > 1.5f;
    bool compact = adaptive && (u.focus.w > 0.5f);
    float middle_weight = select(1.0f, smoothstep(3.0f, 6.0f, radius), compact);
    if (u.depth_info.w < 24.0f) {
        middle_weight = 0.0f;
    }
    float extra_weight = select(0.0f, smoothstep(8.0f, 16.0f, radius), adaptive && (u.depth_info.w >= 48.0f));
    int tap_count = select(select(24, 12, compact && (middle_weight <= 0.0f)), 48, extra_weight > 0.0f);
    float3 sum = center.xyz;
    float weight = float(1.0f);
    for (int i = 0, i_end3 = tap_count; i < i_end3; i++) {
        float offset = float(0.0f);
        float2 displacement = float2(0.0f);
        if (disk_var) {
            int site = select(i, (i % 12) * 2 + i / 12, compact && (i < 24));
            displacement = radius * disk(site);
        } else {
            float ring = float(i / 8) + 1.0f;
            float angle = float(i - i / 8 * 8) * 0.7853982f + ring * 0.2617994f;
            offset = radius * ring / 3.0f;
            displacement = offset * float2(cos(angle), sin(angle));
        }
        float2 uv = center_uv + way(u.px.xy * displacement, u.px.z);
        if (disk_var && ((((uv.x < lo.x) || (uv.y < lo.y)) || (uv.x > hi.x)) || (uv.y > hi.y))) {
            continue;
        }
        float2 tap_index = floor(clamp(uv, lo, hi) / u.px.xy);
        float2 tap_uv = (tap_index + float2(0.5f)) * u.px.xy;
        float tap_depth = depth.sample(depth_sampler, clamp(tap_uv + way(u.source.xy, u.px.z), lo, hi), level(0.0f)).x;
        float tap_distance = close_depth(clamp(tap_depth, 0.0f, 1.0f), u.depth_info);
        float tap_y = (turned(tap_uv, u.px.z).y * 2.0f - 1.0f) * select(tap_distance, 1.0f, u.depth_info.z > 0.5f) / u.lens.y;
        float coc = far_circle(tap_distance, protected_distance + u.plane.x * tap_y, sharp_range, gradual_range);
        if (!(coc > 0.0f)) {
            continue;
        }
        float sample_offset = select(offset, length(tap_index - center_index), disk_var);
        float reach_var = clamp(max_radius * coc - sample_offset + 1.0f, 0.0f, 1.0f) * coc;
        if (i >= 24) {
            reach_var *= extra_weight;
        } else if (compact && (i >= 12)) {
            reach_var *= middle_weight;
        }
        if (!(reach_var > 0.0f)) {
            continue;
        }
        sum = sum + picture.read(uint2(int2(int2(tap_index)))).xyz * reach_var;
        weight += reach_var;
    }
    float3 blurred = sum / weight;
    if (disk_var) {
        blurred = mix(center.xyz, blurred, smoothstep(0.25f, 1.25f, radius));
    }
    return float4(blurred, center.w);
}
)");

} // namespace macro_far

} // namespace nemi::render::prisma_focus
