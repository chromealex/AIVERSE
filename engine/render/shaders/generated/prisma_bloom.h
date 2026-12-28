// Made by tools/fledge/shaders.py from prisma_bloom.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::prisma_bloom {

namespace prefilter {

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
struct Pass {
    vec4 px;
    vec4 p0_;
    vec4 sun;
};
layout(std140) uniform U0 { Pass u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

void main() {
    S1_Corner corner_var = S1_Corner(gl_FragCoord, _vs2fs_location0);
    float soft = 0.0;
    Pass u = u0;
    vec2 s = corner_var.at;
    vec2 _e6 = turned(s, u.px.z);
    vec2 o = u.px.xy;
    vec4 _e18 = textureLod(tex0, vec2((_e6 + vec2(-(o.x), -(o.y)))), 0.0);
    vec4 _e28 = textureLod(tex0, vec2((_e6 + vec2(o.x, -(o.y)))), 0.0);
    vec4 _e39 = textureLod(tex0, vec2((_e6 + vec2(-(o.x), o.y))), 0.0);
    vec4 _e49 = textureLod(tex0, vec2((_e6 + vec2(o.x, o.y))), 0.0);
    vec3 c = ((((_e18.xyz + _e28.xyz) + _e39.xyz) + _e49.xyz) * 0.25);
    float br = max(c.x, max(c.y, c.z));
    float k = max((u.p0_.x * u.p0_.y), 0.0001);
    soft = clamp(((br - u.p0_.x) + k), 0.0, (2.0 * k));
    float _e75 = soft;
    float _e76 = soft;
    soft = ((_e75 * _e76) / ((4.0 * k) + 0.0001));
    float _e83 = soft;
    float w = (max(_e83, (br - u.p0_.x)) / max(br, 0.0001));
    _fs2p_location0 = vec4((c * w), 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct Pass {
    float4 px;
    float4 p0;
    float4 sun;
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

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant Pass& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    float2 s = corner_var.at;
    float2 uv = turned(s, u.px.z);
    float2 o = u.px.xy;
    float3 c = (picture.sample(picture_sampler, uv + float2(-o.x, -o.y), level(0.0f)).xyz + picture.sample(picture_sampler, uv + float2(o.x, -o.y), level(0.0f)).xyz + picture.sample(picture_sampler, uv + float2(-o.x, o.y), level(0.0f)).xyz + picture.sample(picture_sampler, uv + float2(o.x, o.y), level(0.0f)).xyz) * 0.25f;
    float br = max(c.x, max(c.y, c.z));
    float k = max(u.p0.x * u.p0.y, 0.0001f);
    float soft = clamp(br - u.p0.x + k, 0.0f, 2.0f * k);
    soft = soft * soft / (4.0f * k + 0.0001f);
    float w = max(soft, br - u.p0.x) / max(br, 0.0001f);
    return float4(c * w, 1.0f);
}

inline __attribute__((always_inline)) float3 ghost(texture2d<float> picture, sampler picture_sampler, float2 q, float2 off, float flip) {
    return float3(picture.sample(picture_sampler, turned(clamp(q + off, float2(0.0f), float2(1.0f)), flip), level(0.0f)).x, picture.sample(picture_sampler, turned(clamp(q, float2(0.0f), float2(1.0f)), flip), level(0.0f)).y, picture.sample(picture_sampler, turned(clamp(q - off, float2(0.0f), float2(1.0f)), flip), level(0.0f)).z);
}
)");

} // namespace prefilter

namespace down {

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
struct Pass {
    vec4 px;
    vec4 p0_;
    vec4 sun;
};
layout(std140) uniform U0 { Pass u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

void main() {
    S1_Corner corner_var_1 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    Pass u = u0;
    vec2 s = corner_var_1.at;
    vec2 _e6 = turned(s, u.px.z);
    vec2 o = u.px.xy;
    vec4 _e12 = textureLod(tex0, vec2(_e6), 0.0);
    vec4 _e25 = textureLod(tex0, vec2((_e6 + vec2(-(o.x), -(o.y)))), 0.0);
    vec4 _e36 = textureLod(tex0, vec2((_e6 + vec2(o.x, -(o.y)))), 0.0);
    vec4 _e47 = textureLod(tex0, vec2((_e6 + vec2(-(o.x), o.y))), 0.0);
    vec4 _e57 = textureLod(tex0, vec2((_e6 + vec2(o.x, o.y))), 0.0);
    vec3 c = (((((_e12.xyz * 4.0) + _e25.xyz) + _e36.xyz) + _e47.xyz) + _e57.xyz);
    _fs2p_location0 = vec4((c * 0.125), 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct Pass {
    float4 px;
    float4 p0;
    float4 sun;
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

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant Pass& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    float2 s = corner_var.at;
    float2 uv = turned(s, u.px.z);
    float2 o = u.px.xy;
    float3 c = picture.sample(picture_sampler, uv, level(0.0f)).xyz * 4.0f + picture.sample(picture_sampler, uv + float2(-o.x, -o.y), level(0.0f)).xyz + picture.sample(picture_sampler, uv + float2(o.x, -o.y), level(0.0f)).xyz + picture.sample(picture_sampler, uv + float2(-o.x, o.y), level(0.0f)).xyz + picture.sample(picture_sampler, uv + float2(o.x, o.y), level(0.0f)).xyz;
    return float4(c * 0.125f, 1.0f);
}

inline __attribute__((always_inline)) float3 ghost(texture2d<float> picture, sampler picture_sampler, float2 q, float2 off, float flip) {
    return float3(picture.sample(picture_sampler, turned(clamp(q + off, float2(0.0f), float2(1.0f)), flip), level(0.0f)).x, picture.sample(picture_sampler, turned(clamp(q, float2(0.0f), float2(1.0f)), flip), level(0.0f)).y, picture.sample(picture_sampler, turned(clamp(q - off, float2(0.0f), float2(1.0f)), flip), level(0.0f)).z);
}
)");

} // namespace down

namespace up {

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
struct Pass {
    vec4 px;
    vec4 p0_;
    vec4 sun;
};
layout(std140) uniform U0 { Pass u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

void main() {
    S1_Corner corner_var_2 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    Pass u = u0;
    vec2 s = corner_var_2.at;
    vec2 _e6 = turned(s, u.px.z);
    vec2 o = u.px.xy;
    vec4 _e18 = textureLod(tex0, vec2((_e6 + vec2((-2.0 * o.x), 0.0))), 0.0);
    vec4 _e29 = textureLod(tex0, vec2((_e6 + vec2((2.0 * o.x), 0.0))), 0.0);
    vec4 _e41 = textureLod(tex0, vec2((_e6 + vec2(0.0, (-2.0 * o.y)))), 0.0);
    vec4 _e53 = textureLod(tex0, vec2((_e6 + vec2(0.0, (2.0 * o.y)))), 0.0);
    vec4 _e64 = textureLod(tex0, vec2((_e6 + vec2(-(o.x), o.y))), 0.0);
    vec4 _e73 = textureLod(tex0, vec2((_e6 + vec2(o.x, o.y))), 0.0);
    vec4 _e85 = textureLod(tex0, vec2((_e6 + vec2(-(o.x), -(o.y)))), 0.0);
    vec4 _e96 = textureLod(tex0, vec2((_e6 + vec2(o.x, -(o.y)))), 0.0);
    vec3 c = ((((_e18.xyz + _e29.xyz) + _e41.xyz) + _e53.xyz) + ((((_e64.xyz + _e73.xyz) + _e85.xyz) + _e96.xyz) * 2.0));
    vec4 _e110 = textureLod(tex1, vec2(_e6), 0.0);
    _fs2p_location0 = vec4(((c * (u.p0_.x / 12.0)) + _e110.xyz), 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct Pass {
    float4 px;
    float4 p0;
    float4 sun;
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

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant Pass& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> level_ [[texture(1)]], sampler level_sampler [[sampler(1)]]) {
    float2 s = corner_var.at;
    float2 uv = turned(s, u.px.z);
    float2 o = u.px.xy;
    float3 c = picture.sample(picture_sampler, uv + float2((-2.0f) * o.x, 0.0f), level(0.0f)).xyz + picture.sample(picture_sampler, uv + float2(2.0f * o.x, 0.0f), level(0.0f)).xyz + picture.sample(picture_sampler, uv + float2(0.0f, (-2.0f) * o.y), level(0.0f)).xyz + picture.sample(picture_sampler, uv + float2(0.0f, 2.0f * o.y), level(0.0f)).xyz + (picture.sample(picture_sampler, uv + float2(-o.x, o.y), level(0.0f)).xyz + picture.sample(picture_sampler, uv + float2(o.x, o.y), level(0.0f)).xyz + picture.sample(picture_sampler, uv + float2(-o.x, -o.y), level(0.0f)).xyz + picture.sample(picture_sampler, uv + float2(o.x, -o.y), level(0.0f)).xyz) * 2.0f;
    return float4(c * (u.p0.x / 12.0f) + level_.sample(level_sampler, uv, level(0.0f)).xyz, 1.0f);
}

inline __attribute__((always_inline)) float3 ghost(texture2d<float> picture, sampler picture_sampler, float2 q, float2 off, float flip) {
    return float3(picture.sample(picture_sampler, turned(clamp(q + off, float2(0.0f), float2(1.0f)), flip), level(0.0f)).x, picture.sample(picture_sampler, turned(clamp(q, float2(0.0f), float2(1.0f)), flip), level(0.0f)).y, picture.sample(picture_sampler, turned(clamp(q - off, float2(0.0f), float2(1.0f)), flip), level(0.0f)).z);
}
)");

} // namespace up

namespace blur {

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
struct Pass {
    vec4 px;
    vec4 p0_;
    vec4 sun;
};
layout(std140) uniform U0 { Pass u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

void main() {
    S1_Corner corner_var_3 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec3 sum = vec3(0.0);
    float total = 1.0;
    int i = 1;
    Pass u = u0;
    vec2 s = corner_var_3.at;
    vec2 _e6 = turned(s, u.px.z);
    vec2 d_1 = (u.px.xy * u.p0_.xy);
    if ((u.p0_.z > 0.0)) {
        float scale = (-0.5 / (u.p0_.z * u.p0_.z));
        vec4 _e26 = textureLod(tex0, vec2(_e6), 0.0);
        sum = _e26.xyz;
        while(true) {
            int _e33 = i;
            if ((_e33 <= 25)) {
            } else {
                break;
            }
            {
                int _e36 = i;
                float x_1 = float(_e36);
                if ((x_1 > (3.0 * u.p0_.z))) {
                    break;
                }
                float a = exp(((scale * x_1) * x_1));
                float b = exp(((scale * (x_1 + 1.0)) * (x_1 + 1.0)));
                vec2 delta = (d_1 * (x_1 + (b / (a + b))));
                vec3 _e57 = sum;
                vec4 _e62 = textureLod(tex0, vec2((_e6 + delta)), 0.0);
                vec4 _e68 = textureLod(tex0, vec2((_e6 - delta)), 0.0);
                sum = (_e57 + ((_e62.xyz + _e68.xyz) * (a + b)));
                float _e74 = total;
                total = (_e74 + (2.0 * (a + b)));
                int _e79 = i;
                i = (_e79 + 2);
            }
        }
        vec3 _e82 = sum;
        float _e83 = total;
        _fs2p_location0 = vec4((_e82 / vec3(_e83)), 1.0);
        return;
    }
    vec4 _e91 = textureLod(tex0, vec2(_e6), 0.0);
    vec4 _e101 = textureLod(tex0, vec2((_e6 + (d_1 * 1.3846154))), 0.0);
    vec4 _e109 = textureLod(tex0, vec2((_e6 - (d_1 * 1.3846154))), 0.0);
    vec4 _e121 = textureLod(tex0, vec2((_e6 + (d_1 * 3.2307692))), 0.0);
    vec4 _e129 = textureLod(tex0, vec2((_e6 - (d_1 * 3.2307692))), 0.0);
    vec3 c = (((_e91.xyz * 0.227027) + ((_e101.xyz + _e109.xyz) * 0.3162162)) + ((_e121.xyz + _e129.xyz) * 0.0702703));
    _fs2p_location0 = vec4(c, 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct Pass {
    float4 px;
    float4 p0;
    float4 sun;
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

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant Pass& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    float2 s = corner_var.at;
    float2 uv = turned(s, u.px.z);
    float2 d = u.px.xy * u.p0.xy;
    if (u.p0.z > 0.0f) {
        float scale = (-0.5f) / (u.p0.z * u.p0.z);
        float3 sum = picture.sample(picture_sampler, uv, level(0.0f)).xyz;
        float total = float(1.0f);
        int i = 1;
        while (i <= 25) {
            float x = float(i);
            if (x > 3.0f * u.p0.z) {
                break;
            }
            float a = exp(scale * x * x);
            float b = exp(scale * (x + 1.0f) * (x + 1.0f));
            float2 delta = d * (x + b / (a + b));
            sum = sum + (picture.sample(picture_sampler, uv + delta, level(0.0f)).xyz + picture.sample(picture_sampler, uv - delta, level(0.0f)).xyz) * (a + b);
            total += 2.0f * (a + b);
            i += 2;
        }
        return float4(sum / total, 1.0f);
    }
    float3 c = picture.sample(picture_sampler, uv, level(0.0f)).xyz * 0.227027f + (picture.sample(picture_sampler, uv + d * 1.3846154f, level(0.0f)).xyz + picture.sample(picture_sampler, uv - d * 1.3846154f, level(0.0f)).xyz) * 0.3162162f + (picture.sample(picture_sampler, uv + d * 3.2307692f, level(0.0f)).xyz + picture.sample(picture_sampler, uv - d * 3.2307692f, level(0.0f)).xyz) * 0.0702703f;
    return float4(c, 1.0f);
}

inline __attribute__((always_inline)) float3 ghost(texture2d<float> picture, sampler picture_sampler, float2 q, float2 off, float flip) {
    return float3(picture.sample(picture_sampler, turned(clamp(q + off, float2(0.0f), float2(1.0f)), flip), level(0.0f)).x, picture.sample(picture_sampler, turned(clamp(q, float2(0.0f), float2(1.0f)), flip), level(0.0f)).y, picture.sample(picture_sampler, turned(clamp(q - off, float2(0.0f), float2(1.0f)), flip), level(0.0f)).z);
}
)");

} // namespace blur

namespace shafts_mask {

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
struct Pass {
    vec4 px;
    vec4 p0_;
    vec4 sun;
};
layout(std140) uniform U0 { Pass u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

void main() {
    S1_Corner corner_var_4 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec2 d = vec2(0.0);
    Pass u = u0;
    vec2 s = corner_var_4.at;
    vec2 _e6 = turned(s, u.px.z);
    vec2 o = u.px.xy;
    vec4 _e18 = textureLod(tex0, vec2((_e6 + vec2(-(o.x), -(o.y)))), 0.0);
    vec4 _e28 = textureLod(tex0, vec2((_e6 + vec2(o.x, -(o.y)))), 0.0);
    vec4 _e39 = textureLod(tex0, vec2((_e6 + vec2(-(o.x), o.y))), 0.0);
    vec4 _e49 = textureLod(tex0, vec2((_e6 + vec2(o.x, o.y))), 0.0);
    vec3 c = ((((_e18.xyz + _e28.xyz) + _e39.xyz) + _e49.xyz) * 0.25);
    float l = max(c.x, max(c.y, c.z));
    float m = smoothstep(u.p0_.x, (u.p0_.x + 0.15), l);
    d = (_e6 - u.sun.xy);
    float _e71 = d.x;
    d.x = (_e71 * u.sun.w);
    vec2 _e75 = d;
    float fall = clamp((1.0 - (length(_e75) * 0.45)), 0.0, 1.0);
    _fs2p_location0 = vec4((c * (m * fall)), 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct Pass {
    float4 px;
    float4 p0;
    float4 sun;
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

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant Pass& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    float2 s = corner_var.at;
    float2 uv = turned(s, u.px.z);
    float2 o = u.px.xy;
    float3 c = (picture.sample(picture_sampler, uv + float2(-o.x, -o.y), level(0.0f)).xyz + picture.sample(picture_sampler, uv + float2(o.x, -o.y), level(0.0f)).xyz + picture.sample(picture_sampler, uv + float2(-o.x, o.y), level(0.0f)).xyz + picture.sample(picture_sampler, uv + float2(o.x, o.y), level(0.0f)).xyz) * 0.25f;
    float l = max(c.x, max(c.y, c.z));
    float m = smoothstep(u.p0.x, u.p0.x + 0.15f, l);
    float2 d = uv - u.sun.xy;
    d.x *= u.sun.w;
    float fall = clamp(1.0f - length(d) * 0.45f, 0.0f, 1.0f);
    return float4(c * (m * fall), 1.0f);
}

inline __attribute__((always_inline)) float3 ghost(texture2d<float> picture, sampler picture_sampler, float2 q, float2 off, float flip) {
    return float3(picture.sample(picture_sampler, turned(clamp(q + off, float2(0.0f), float2(1.0f)), flip), level(0.0f)).x, picture.sample(picture_sampler, turned(clamp(q, float2(0.0f), float2(1.0f)), flip), level(0.0f)).y, picture.sample(picture_sampler, turned(clamp(q - off, float2(0.0f), float2(1.0f)), flip), level(0.0f)).z);
}
)");

} // namespace shafts_mask

namespace shafts {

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
struct Pass {
    vec4 px;
    vec4 p0_;
    vec4 sun;
};
layout(std140) uniform U0 { Pass u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

void main() {
    S1_Corner corner_var_5 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec3 acc = vec3(0.0);
    float illum = 1.0;
    vec2 q = vec2(0.0);
    int i_1 = 0;
    Pass u = u0;
    vec2 s = corner_var_5.at;
    vec2 _e6 = turned(s, u.px.z);
    vec2 delta = ((_e6 - u.sun.xy) * (u.p0_.y / u.p0_.x));
    vec2 pix = floor((s / u.px.xy));
    float jitter = fract((52.982918 * fract(dot(pix, vec2(0.06711056, 0.00583715)))));
    q = (_e6 + (delta * jitter));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e63 = i_1;
            i_1 = (_e63 + 1);
        }
        loop_init = false;
        int _e39 = i_1;
        if ((_e39 < 64)) {
        } else {
            break;
        }
        {
            int _e41 = i_1;
            if ((float(_e41) >= u.p0_.x)) {
                break;
            }
            vec2 _e46 = q;
            q = (_e46 - delta);
            vec3 _e48 = acc;
            vec2 _e51 = q;
            vec4 _e53 = textureLod(tex0, vec2(_e51), 0.0);
            float _e55 = illum;
            acc = (_e48 + (_e53.xyz * _e55));
            float _e58 = illum;
            illum = (_e58 * u.p0_.z);
        }
    }
    vec3 _e65 = acc;
    _fs2p_location0 = vec4((_e65 * (u.p0_.w / u.p0_.x)), 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct Pass {
    float4 px;
    float4 p0;
    float4 sun;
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

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant Pass& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    float2 s = corner_var.at;
    float2 uv = turned(s, u.px.z);
    float2 delta = (uv - u.sun.xy) * (u.p0.y / u.p0.x);
    float2 pix = floor(s / u.px.xy);
    float jitter = fract(52.982918f * fract(dot(pix, float2(0.06711056f, 0.00583715f))));
    float3 acc = float3(0.0f);
    float illum = float(1.0f);
    float2 q = uv + delta * jitter;
    for (int i = 0, i_end1 = 64; i < i_end1; i++) {
        if (float(i) >= u.p0.x) {
            break;
        }
        q = q - delta;
        acc = acc + picture.sample(picture_sampler, q, level(0.0f)).xyz * illum;
        illum *= u.p0.z;
    }
    return float4(acc * (u.p0.w / u.p0.x), 1.0f);
}

inline __attribute__((always_inline)) float3 ghost(texture2d<float> picture, sampler picture_sampler, float2 q, float2 off, float flip) {
    return float3(picture.sample(picture_sampler, turned(clamp(q + off, float2(0.0f), float2(1.0f)), flip), level(0.0f)).x, picture.sample(picture_sampler, turned(clamp(q, float2(0.0f), float2(1.0f)), flip), level(0.0f)).y, picture.sample(picture_sampler, turned(clamp(q - off, float2(0.0f), float2(1.0f)), flip), level(0.0f)).z);
}
)");

} // namespace shafts

namespace flare_ghosts {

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
struct S1_Space {
    vec4 px;
    vec4 p0_;
    vec4 p1_;
    vec4 p2_;
    vec4 p3_;
    vec4 vp0_;
    vec4 vp1_;
    vec4 vp2_;
    vec4 vp3_;
    vec4 ivp0_;
    vec4 ivp1_;
    vec4 ivp2_;
    vec4 ivp3_;
    vec4 cam;
};
layout(std140) uniform U0 { S1_Space u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

vec3 ghost(highp sampler2D picture, vec2 q_1, vec2 off, float flip_1) {
    vec2 _e11 = turned(clamp((q_1 + off), vec2(0.0), vec2(1.0)), flip_1);
    vec4 _e13 = textureLod(picture, vec2(_e11), 0.0);
    vec2 _e20 = turned(clamp(q_1, vec2(0.0), vec2(1.0)), flip_1);
    vec4 _e22 = textureLod(picture, vec2(_e20), 0.0);
    vec2 _e30 = turned(clamp((q_1 - off), vec2(0.0), vec2(1.0)), flip_1);
    vec4 _e32 = textureLod(picture, vec2(_e30), 0.0);
    return vec3(_e13.x, _e22.y, _e32.z);
}

void main() {
    S1_Corner corner_var_6 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec3 acc_1 = vec3(0.0);
    int i_2 = 0;
    vec2 hv = vec2(0.0);
    S1_Space u = u0;
    vec2 s = corner_var_6.at;
    vec2 st = (vec2(1.0) - s);
    vec2 ghost_vec = ((vec2(0.5) - st) * u.p0_.y);
    vec2 dir = normalize((ghost_vec + vec2(1e-6)));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e79 = i_2;
            i_2 = (_e79 + 1);
        }
        loop_init = false;
        int _e23 = i_2;
        if ((_e23 < 8)) {
        } else {
            break;
        }
        {
            int _e25 = i_2;
            if ((float(_e25) >= u.p0_.x)) {
                break;
            }
            int _e30 = i_2;
            vec2 q_2 = fract((st + (ghost_vec * float(_e30))));
            float r = (length((vec2(0.5) - q_2)) / 0.70710677);
            float w = pow(max((1.0 - r), 0.0), 8.0);
            vec3 tint = mix(vec3(1.0, 0.85, 0.6), vec3(0.55, 0.7, 1.0), clamp((r * 1.6), 0.0, 1.0));
            vec3 _e61 = acc_1;
            vec3 _e74 = ghost(tex0, q_2, (((dir * u.px.xy) * u.p1_.x) * 6.0), u.px.z);
            acc_1 = (_e61 + ((_e74 * w) * tint));
        }
    }
    hv = (dir * u.p0_.w);
    float _e86 = hv.x;
    hv.x = (_e86 / max(u.p1_.y, 0.0001));
    vec2 _e92 = hv;
    vec2 hq = (st + _e92);
    float hr = (length((vec2(0.5) - fract(hq))) / 0.70710677);
    float hw = (pow(max((1.0 - hr), 0.0), 5.0) * u.p0_.z);
    vec3 _e110 = acc_1;
    vec3 _e123 = ghost(tex0, hq, (((dir * u.px.xy) * u.p1_.x) * 12.0), u.px.z);
    acc_1 = (_e110 + (_e123 * hw));
    vec3 _e126 = acc_1;
    _fs2p_location0 = vec4(_e126, 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct S1_Space {
    float4 px;
    float4 p0;
    float4 p1;
    float4 p2;
    float4 p3;
    float4 vp0;
    float4 vp1;
    float4 vp2;
    float4 vp3;
    float4 ivp0;
    float4 ivp1;
    float4 ivp2;
    float4 ivp3;
    float4 cam;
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

inline __attribute__((always_inline)) float3 ghost(texture2d<float> picture, sampler picture_sampler, float2 q, float2 off, float flip) {
    return float3(picture.sample(picture_sampler, turned(clamp(q + off, float2(0.0f), float2(1.0f)), flip), level(0.0f)).x, picture.sample(picture_sampler, turned(clamp(q, float2(0.0f), float2(1.0f)), flip), level(0.0f)).y, picture.sample(picture_sampler, turned(clamp(q - off, float2(0.0f), float2(1.0f)), flip), level(0.0f)).z);
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant S1_Space& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    float2 s = corner_var.at;
    float2 st = float2(1.0f) - s;
    float2 ghost_vec = (float2(0.5f) - st) * u.p0.y;
    float2 dir = normalize(ghost_vec + float2(1e-6f));
    float3 acc = float3(0.0f);
    for (int i = 0, i_end2 = 8; i < i_end2; i++) {
        if (float(i) >= u.p0.x) {
            break;
        }
        float2 q = fract(st + ghost_vec * float(i));
        float r = length(float2(0.5f) - q) / 0.70710677f;
        float w = powr(max(1.0f - r, 0.0f), 8.0f);
        float3 tint = mix(float3(1.0f, 0.85f, 0.6f), float3(0.55f, 0.7f, 1.0f), clamp(r * 1.6f, 0.0f, 1.0f));
        acc = acc + ghost(picture, picture_sampler, q, dir * u.px.xy * u.p1.x * 6.0f, u.px.z) * w * tint;
    }
    float2 hv = dir * u.p0.w;
    hv.x /= max(u.p1.y, 0.0001f);
    float2 hq = st + hv;
    float hr = length(float2(0.5f) - fract(hq)) / 0.70710677f;
    float hw = powr(max(1.0f - hr, 0.0f), 5.0f) * u.p0.z;
    acc = acc + ghost(picture, picture_sampler, hq, dir * u.px.xy * u.p1.x * 12.0f, u.px.z) * hw;
    return float4(acc, 1.0f);
}
)");

} // namespace flare_ghosts

namespace box_resolve {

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
struct S1_Space {
    vec4 px;
    vec4 p0_;
    vec4 p1_;
    vec4 p2_;
    vec4 p3_;
    vec4 vp0_;
    vec4 vp1_;
    vec4 vp2_;
    vec4 vp3_;
    vec4 ivp0_;
    vec4 ivp1_;
    vec4 ivp2_;
    vec4 ivp3_;
    vec4 cam;
};
layout(std140) uniform U0 { S1_Space u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

void main() {
    S1_Corner corner_var_7 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec4 sum_1 = vec4(0.0);
    int y = 0;
    int x = 0;
    S1_Space u = u0;
    vec2 s = corner_var_7.at;
    vec2 _e6 = turned(s, u.px.z);
    vec2 pixel = clamp(floor((_e6 * u.p0_.xy)), vec2(0.0), (u.p0_.xy - vec2(1.0)));
    vec2 origin = (pixel * u.p0_.z);
    int rate = int(u.p0_.z);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e60 = y;
            y = (_e60 + 1);
        }
        loop_init = false;
        int _e31 = y;
        if ((_e31 < 4)) {
        } else {
            break;
        }
        {
            x = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e57 = x;
                    x = (_e57 + 1);
                }
                loop_init_1 = false;
                int _e36 = x;
                if ((_e36 < 4)) {
                } else {
                    break;
                }
                {
                    int _e38 = x;
                    int _e40 = y;
                    if (((_e38 < rate) && (_e40 < rate))) {
                        vec4 _e43 = sum_1;
                        int _e45 = x;
                        int _e47 = y;
                        vec4 _e54 = texelFetch(tex0, ivec2(ivec2((origin + vec2(float(_e45), float(_e47))))), 0);
                        sum_1 = (_e43 + _e54);
                    }
                }
            }
        }
    }
    vec4 _e62 = sum_1;
    _fs2p_location0 = (_e62 / vec4((u.p0_.z * u.p0_.z)));
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct S1_Space {
    float4 px;
    float4 p0;
    float4 p1;
    float4 p2;
    float4 p3;
    float4 vp0;
    float4 vp1;
    float4 vp2;
    float4 vp3;
    float4 ivp0;
    float4 ivp1;
    float4 ivp2;
    float4 ivp3;
    float4 cam;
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

inline __attribute__((always_inline)) float3 ghost(texture2d<float> picture, sampler picture_sampler, float2 q, float2 off, float flip) {
    return float3(picture.sample(picture_sampler, turned(clamp(q + off, float2(0.0f), float2(1.0f)), flip), level(0.0f)).x, picture.sample(picture_sampler, turned(clamp(q, float2(0.0f), float2(1.0f)), flip), level(0.0f)).y, picture.sample(picture_sampler, turned(clamp(q - off, float2(0.0f), float2(1.0f)), flip), level(0.0f)).z);
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant S1_Space& u [[buffer(1)]], texture2d<float> picture [[texture(0)]]) {
    float2 s = corner_var.at;
    float2 pixel = clamp(floor(turned(s, u.px.z) * u.p0.xy), float2(0.0f), u.p0.xy - float2(1.0f));
    float2 origin = pixel * u.p0.z;
    float4 sum = float4(0.0f);
    int rate = int(u.p0.z);
    for (int y = 0, y_end3 = 4; y < y_end3; y++) {
        for (int x = 0, x_end4 = 4; x < x_end4; x++) {
            if ((x < rate) && (y < rate)) {
                sum = sum + picture.read(uint2(int2(int2(origin + float2(float(x), float(y))))));
            }
        }
    }
    return sum / (u.p0.z * u.p0.z);
}
)");

} // namespace box_resolve

} // namespace nemi::render::prisma_bloom
