// Made by tools/fledge/shaders.py from prisma_edges.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::prisma_edges {

namespace fxaa {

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

float fxaa_luma(vec3 c) {
    return dot(c, vec3(0.299, 0.587, 0.114));
}

void main() {
    S1_Corner corner_var = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec2 dir = vec2(0.0);
    Pass u = u0;
    vec2 s = corner_var.at;
    vec2 _e6 = turned(s, u.px.z);
    vec2 o = u.px.xy;
    vec4 _e12 = textureLod(tex0, vec2(_e6), 0.0);
    vec3 c_m = _e12.xyz;
    vec4 _e23 = textureLod(tex0, vec2((_e6 + vec2(-(o.x), -(o.y)))), 0.0);
    float _e25 = fxaa_luma(_e23.xyz);
    vec4 _e34 = textureLod(tex0, vec2((_e6 + vec2(o.x, -(o.y)))), 0.0);
    float _e36 = fxaa_luma(_e34.xyz);
    vec4 _e45 = textureLod(tex0, vec2((_e6 + vec2(-(o.x), o.y))), 0.0);
    float _e47 = fxaa_luma(_e45.xyz);
    vec4 _e55 = textureLod(tex0, vec2((_e6 + vec2(o.x, o.y))), 0.0);
    float _e57 = fxaa_luma(_e55.xyz);
    float _e58 = fxaa_luma(c_m);
    float l_min = min(_e58, min(min(_e25, _e36), min(_e47, _e57)));
    float l_max = max(_e58, max(max(_e25, _e36), max(_e47, _e57)));
    if (((l_max - l_min) < max(0.0312, (l_max * 0.125)))) {
        _fs2p_location0 = vec4(c_m, 1.0);
        return;
    }
    dir = vec2(-(((_e25 + _e36) - (_e47 + _e57))), ((_e25 + _e47) - (_e36 + _e57)));
    float reduce = max(((((_e25 + _e36) + _e47) + _e57) * 0.03125), 0.0078125);
    float _e92 = dir.x;
    float _e95 = dir.y;
    float rcp_min = (1.0 / (min(abs(_e92), abs(_e95)) + reduce));
    vec2 _e101 = dir;
    dir = (clamp((_e101 * rcp_min), vec2(-8.0), vec2(8.0)) * o);
    vec2 _e111 = dir;
    vec4 _e116 = textureLod(tex0, vec2((_e6 + (_e111 * -0.16666667))), 0.0);
    vec2 _e120 = dir;
    vec4 _e125 = textureLod(tex0, vec2((_e6 + (_e120 * 0.16666667))), 0.0);
    vec3 a_1 = (0.5 * (_e116.xyz + _e125.xyz));
    vec2 _e134 = dir;
    vec4 _e139 = textureLod(tex0, vec2((_e6 - (_e134 * 0.5))), 0.0);
    vec2 _e143 = dir;
    vec4 _e148 = textureLod(tex0, vec2((_e6 + (_e143 * 0.5))), 0.0);
    vec3 b = ((a_1 * 0.5) + (0.25 * (_e139.xyz + _e148.xyz)));
    float _e154 = fxaa_luma(b);
    vec3 r = (((_e154 < l_min) || (_e154 > l_max)) ? a_1 : b);
    _fs2p_location0 = vec4(mix(r, c_m, ((1.0 - u.p0_.x) * 0.5)), 1.0);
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

inline __attribute__((always_inline)) float fxaa_luma(float3 c) {
    return dot(c, float3(0.299f, 0.587f, 0.114f));
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant Pass& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    float2 s = corner_var.at;
    float2 uv = turned(s, u.px.z);
    float2 o = u.px.xy;
    float3 c_m = picture.sample(picture_sampler, uv, level(0.0f)).xyz;
    float l_nw = fxaa_luma(picture.sample(picture_sampler, uv + float2(-o.x, -o.y), level(0.0f)).xyz);
    float l_ne = fxaa_luma(picture.sample(picture_sampler, uv + float2(o.x, -o.y), level(0.0f)).xyz);
    float l_sw = fxaa_luma(picture.sample(picture_sampler, uv + float2(-o.x, o.y), level(0.0f)).xyz);
    float l_se = fxaa_luma(picture.sample(picture_sampler, uv + float2(o.x, o.y), level(0.0f)).xyz);
    float l_m = fxaa_luma(c_m);
    float l_min = min(l_m, min(min(l_nw, l_ne), min(l_sw, l_se)));
    float l_max = max(l_m, max(max(l_nw, l_ne), max(l_sw, l_se)));
    if (l_max - l_min < max(0.0312f, l_max * 0.125f)) {
        return float4(c_m, 1.0f);
    }
    float2 dir = float2(-(l_nw + l_ne - (l_sw + l_se)), l_nw + l_sw - (l_ne + l_se));
    float reduce = max((l_nw + l_ne + l_sw + l_se) * 0.03125f, 0.0078125f);
    float rcp_min = 1.0f / (min(abs(dir.x), abs(dir.y)) + reduce);
    dir = clamp(dir * rcp_min, float2(-8.0f), float2(8.0f)) * o;
    float3 a = 0.5f * (picture.sample(picture_sampler, uv + dir * (1.0f / 3.0f - 0.5f), level(0.0f)).xyz + picture.sample(picture_sampler, uv + dir * (2.0f / 3.0f - 0.5f), level(0.0f)).xyz);
    float3 b = a * 0.5f + 0.25f * (picture.sample(picture_sampler, uv - dir * 0.5f, level(0.0f)).xyz + picture.sample(picture_sampler, uv + dir * 0.5f, level(0.0f)).xyz);
    float l_b = fxaa_luma(b);
    float3 r = select(b, a, (l_b < l_min) || (l_b > l_max));
    return float4(mix(r, c_m, (1.0f - u.p0.x) * 0.5f), 1.0f);
}

inline __attribute__((always_inline)) float2 search_uv(float2 e, float offset) {
    float2 scale = float2(66.0f, 33.0f) * float2(0.5f, -1.0f);
    float2 bias_ = float2(66.0f, 33.0f) * float2(offset, 1.0f);
    scale = scale + float2(-1.0f, 1.0f);
    bias_ = bias_ + float2(0.5f, -0.5f);
    scale = scale * (1.0f / float2(64.0f, 16.0f));
    bias_ = bias_ * (1.0f / float2(64.0f, 16.0f));
    return scale * e + bias_;
}

inline __attribute__((always_inline)) float2 area_uv(float2 dist, float e1, float e2) {
    float2 tc = float2(16.0f) * floor(4.0f * float2(e1, e2) + float2(0.5f)) + dist;
    return tc * (1.0f / float2(160.0f, 560.0f)) + 0.5f * (1.0f / float2(160.0f, 560.0f));
}

inline __attribute__((always_inline)) float3 tap(texture2d<float> picture, sampler picture_sampler, float2 at, float2 texel, float flip) {
    return picture.sample(picture_sampler, turned(clamp((at + float2(0.5f)) * texel, float2(0.0f), float2(1.0f)), flip), level(0.0f)).xyz;
}

inline __attribute__((always_inline)) float fsr_luma(float3 c) {
    return c.z * 0.5f + (c.x * 0.5f + c.y);
}

inline __attribute__((always_inline)) float3 quadrant(float w, float l_a, float l_b, float l_c, float l_d, float l_e) {
    float dc = l_d - l_c;
    float cb = l_c - l_b;
    float len_x = max(abs(dc), abs(cb));
    len_x = 1.0f / max(len_x, 1e-6f);
    float dir_x = l_d - l_b;
    len_x = clamp(abs(dir_x) * len_x, 0.0f, 1.0f);
    len_x *= len_x;
    float ec = l_e - l_c;
    float ca = l_c - l_a;
    float len_y = max(abs(ec), abs(ca));
    len_y = 1.0f / max(len_y, 1e-6f);
    float dir_y = l_e - l_a;
    len_y = clamp(abs(dir_y) * len_y, 0.0f, 1.0f);
    len_y *= len_y;
    return float3(dir_x * w, dir_y * w, (len_x + len_y) * w);
}

inline __attribute__((always_inline)) float4 weighed(float2 off, float2 dir, float2 len, float lob, float clp, float3 c) {
    float2 v = float2(off.x * dir.x + off.y * dir.y, off.x * (-dir.y) + off.y * dir.x);
    v = v * len;
    float d2 = min(v.x * v.x + v.y * v.y, clp);
    float w_b = 2.0f / 5.0f * d2 - 1.0f;
    float w_a = lob * d2 - 1.0f;
    w_b *= w_b;
    w_a *= w_a;
    w_b = 25.0f / 16.0f * w_b - (25.0f / 16.0f - 1.0f);
    float w = w_b * w_a;
    return float4(c * w, w);
}
)");

} // namespace fxaa

namespace smaa_edges {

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
    S1_Corner corner_var_1 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec2 edges = vec2(0.0);
    vec2 max_delta = vec2(0.0);
    S1_Space u = u0;
    vec2 s = corner_var_1.at;
    vec2 _e6 = turned(s, u.px.z);
    vec2 o = u.px.xy;
    vec3 W = vec3(0.2126, 0.7152, 0.0722);
    vec4 _e16 = textureLod(tex0, vec2(_e6), 0.0);
    float L = dot(_e16.xyz, W);
    vec4 _e27 = textureLod(tex0, vec2((_e6 + vec2(-(o.x), 0.0))), 0.0);
    float Lleft = dot(_e27.xyz, W);
    vec4 _e38 = textureLod(tex0, vec2((_e6 + vec2(0.0, -(o.y)))), 0.0);
    float Ltop = dot(_e38.xyz, W);
    vec2 delta = abs(vec2((L - Lleft), (L - Ltop)));
    edges = step(vec2(u.p0_.x), delta);
    float _e51 = edges.x;
    float _e53 = edges.y;
    if (((_e51 + _e53) == 0.0)) {
        _fs2p_location0 = vec4(0.0, 0.0, 0.0, 1.0);
        return;
    }
    vec4 _e69 = textureLod(tex0, vec2((_e6 + vec2(o.x, 0.0))), 0.0);
    float Lright = dot(_e69.xyz, W);
    vec4 _e79 = textureLod(tex0, vec2((_e6 + vec2(0.0, o.y))), 0.0);
    float Lbottom = dot(_e79.xyz, W);
    max_delta = max(delta, abs(vec2((L - Lright), (L - Lbottom))));
    vec4 _e97 = textureLod(tex0, vec2((_e6 + vec2((-2.0 * o.x), 0.0))), 0.0);
    float Lleftleft = dot(_e97.xyz, W);
    vec4 _e109 = textureLod(tex0, vec2((_e6 + vec2(0.0, (-2.0 * o.y)))), 0.0);
    float Ltoptop = dot(_e109.xyz, W);
    vec2 _e112 = max_delta;
    max_delta = max(_e112, abs(vec2((Lleft - Lleftleft), (Ltop - Ltoptop))));
    float _e119 = max_delta.x;
    float _e121 = max_delta.y;
    float final_delta = max(_e119, _e121);
    vec2 _e123 = edges;
    edges = (_e123 * step(vec2(final_delta), (2.0 * delta)));
    vec2 _e129 = edges;
    _fs2p_location0 = vec4(_e129, 0.0, 1.0);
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

inline __attribute__((always_inline)) float fxaa_luma(float3 c) {
    return dot(c, float3(0.299f, 0.587f, 0.114f));
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant S1_Space& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    float2 s = corner_var.at;
    float2 t = turned(s, u.px.z);
    float2 o = u.px.xy;
    float3 W = float3(0.2126f, 0.7152f, 0.0722f);
    float L = dot(picture.sample(picture_sampler, t, level(0.0f)).xyz, W);
    float Lleft = dot(picture.sample(picture_sampler, t + float2(-o.x, 0.0f), level(0.0f)).xyz, W);
    float Ltop = dot(picture.sample(picture_sampler, t + float2(0.0f, -o.y), level(0.0f)).xyz, W);
    float2 delta = abs(float2(L - Lleft, L - Ltop));
    float2 edges = step(float2(u.p0.x), delta);
    if ((edges.x + edges.y) == 0.0f) {
        return float4(0.0f, 0.0f, 0.0f, 1.0f);
    }
    float Lright = dot(picture.sample(picture_sampler, t + float2(o.x, 0.0f), level(0.0f)).xyz, W);
    float Lbottom = dot(picture.sample(picture_sampler, t + float2(0.0f, o.y), level(0.0f)).xyz, W);
    float2 max_delta = max(delta, abs(float2(L - Lright, L - Lbottom)));
    float Lleftleft = dot(picture.sample(picture_sampler, t + float2((-2.0f) * o.x, 0.0f), level(0.0f)).xyz, W);
    float Ltoptop = dot(picture.sample(picture_sampler, t + float2(0.0f, (-2.0f) * o.y), level(0.0f)).xyz, W);
    max_delta = max(max_delta, abs(float2(Lleft - Lleftleft, Ltop - Ltoptop)));
    float final_delta = max(max_delta.x, max_delta.y);
    edges = edges * step(float2(final_delta), 2.0f * delta);
    return float4(edges, 0.0f, 1.0f);
}

inline __attribute__((always_inline)) float2 search_uv(float2 e, float offset) {
    float2 scale = float2(66.0f, 33.0f) * float2(0.5f, -1.0f);
    float2 bias_ = float2(66.0f, 33.0f) * float2(offset, 1.0f);
    scale = scale + float2(-1.0f, 1.0f);
    bias_ = bias_ + float2(0.5f, -0.5f);
    scale = scale * (1.0f / float2(64.0f, 16.0f));
    bias_ = bias_ * (1.0f / float2(64.0f, 16.0f));
    return scale * e + bias_;
}

inline __attribute__((always_inline)) float2 area_uv(float2 dist, float e1, float e2) {
    float2 tc = float2(16.0f) * floor(4.0f * float2(e1, e2) + float2(0.5f)) + dist;
    return tc * (1.0f / float2(160.0f, 560.0f)) + 0.5f * (1.0f / float2(160.0f, 560.0f));
}

inline __attribute__((always_inline)) float3 tap(texture2d<float> picture, sampler picture_sampler, float2 at, float2 texel, float flip) {
    return picture.sample(picture_sampler, turned(clamp((at + float2(0.5f)) * texel, float2(0.0f), float2(1.0f)), flip), level(0.0f)).xyz;
}

inline __attribute__((always_inline)) float fsr_luma(float3 c) {
    return c.z * 0.5f + (c.x * 0.5f + c.y);
}

inline __attribute__((always_inline)) float3 quadrant(float w, float l_a, float l_b, float l_c, float l_d, float l_e) {
    float dc = l_d - l_c;
    float cb = l_c - l_b;
    float len_x = max(abs(dc), abs(cb));
    len_x = 1.0f / max(len_x, 1e-6f);
    float dir_x = l_d - l_b;
    len_x = clamp(abs(dir_x) * len_x, 0.0f, 1.0f);
    len_x *= len_x;
    float ec = l_e - l_c;
    float ca = l_c - l_a;
    float len_y = max(abs(ec), abs(ca));
    len_y = 1.0f / max(len_y, 1e-6f);
    float dir_y = l_e - l_a;
    len_y = clamp(abs(dir_y) * len_y, 0.0f, 1.0f);
    len_y *= len_y;
    return float3(dir_x * w, dir_y * w, (len_x + len_y) * w);
}

inline __attribute__((always_inline)) float4 weighed(float2 off, float2 dir, float2 len, float lob, float clp, float3 c) {
    float2 v = float2(off.x * dir.x + off.y * dir.y, off.x * (-dir.y) + off.y * dir.x);
    v = v * len;
    float d2 = min(v.x * v.x + v.y * v.y, clp);
    float w_b = 2.0f / 5.0f * d2 - 1.0f;
    float w_a = lob * d2 - 1.0f;
    w_b *= w_b;
    w_a *= w_a;
    w_b = 25.0f / 16.0f * w_b - (25.0f / 16.0f - 1.0f);
    float w = w_b * w_a;
    return float4(c * w, w);
}
)");

} // namespace smaa_edges

namespace smaa_weights {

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

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

vec2 search_uv(vec2 e, float offset) {
    vec2 scale = vec2(33.0, -33.0);
    vec2 bias = vec2(0.0);
    bias = (vec2(66.0, 33.0) * vec2(offset, 1.0));
    vec2 _e13 = scale;
    scale = (_e13 + vec2(-1.0, 1.0));
    vec2 _e18 = bias;
    bias = (_e18 + vec2(0.5, -0.5));
    vec2 _e23 = scale;
    scale = (_e23 * vec2(0.015625, 0.0625));
    vec2 _e28 = bias;
    bias = (_e28 * vec2(0.015625, 0.0625));
    vec2 _e33 = scale;
    vec2 _e35 = bias;
    return ((_e33 * e) + _e35);
}

vec2 area_uv(vec2 dist, float e1_, float e2_) {
    vec2 tc = ((vec2(16.0) * floor(((4.0 * vec2(e1_, e2_)) + vec2(0.5)))) + dist);
    return ((tc * vec2(0.00625, 0.0017857143)) + vec2(0.003125, 0.00089285715));
}

void main() {
    S1_Corner corner_var_2 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec4 weights = vec4(0.0);
    vec2 q = vec2(0.0);
    vec2 ee = vec2(0.0, 1.0);
    int i = 0;
    int i_1 = 0;
    vec2 factor = vec2(1.0);
    vec2 q_1 = vec2(0.0);
    vec2 ee_1 = vec2(1.0, 0.0);
    int i_2 = 0;
    int i_3 = 0;
    vec2 factor_1 = vec2(1.0);
    S1_Space u = u0;
    vec2 s = corner_var_2.at;
    vec2 _e6 = turned(s, u.px.z);
    vec2 o = u.px.xy;
    vec2 size = (vec2(1.0) / o);
    vec2 pix = (_e6 * size);
    float steps = u.p0_.x;
    vec4 off0_ = vec4((_e6.x - (0.25 * o.x)), (_e6.y - (0.125 * o.y)), (_e6.x + (1.25 * o.x)), (_e6.y - (0.125 * o.y)));
    vec4 off1_ = vec4((_e6.x - (0.125 * o.x)), (_e6.y - (0.25 * o.y)), (_e6.x - (0.125 * o.x)), (_e6.y + (1.25 * o.y)));
    vec4 off2_ = vec4((off0_.x - ((2.0 * o.x) * steps)), (off0_.z + ((2.0 * o.x) * steps)), (off1_.y - ((2.0 * o.y) * steps)), (off1_.w + ((2.0 * o.y) * steps)));
    vec4 _e88 = textureLod(tex0, vec2(_e6), 0.0);
    vec2 e_1 = _e88.xy;
    float rounding = (1.0 - u.p0_.y);
    if ((e_1.y > 0.0)) {
        q = off0_.xy;
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e136 = i;
                i = (_e136 + 1);
            }
            loop_init = false;
            int _e106 = i;
            if ((_e106 < 64)) {
            } else {
                break;
            }
            {
                float _e109 = q.x;
                float _e113 = ee.y;
                float _e118 = ee.x;
                if (!((((_e109 > off2_.x) && (_e113 > 0.8281)) && (_e118 == 0.0)))) {
                    break;
                }
                vec2 _e125 = q;
                vec4 _e127 = textureLod(tex0, vec2(_e125), 0.0);
                ee = _e127.xy;
                float _e130 = q.x;
                q.x = (_e130 - (2.0 * o.x));
            }
        }
        float _e139 = q.x;
        vec2 _e143 = ee;
        vec2 _e145 = search_uv(_e143, 0.0);
        vec4 _e147 = textureLod(tex2, vec2(_e145), 0.0);
        float left = (_e139 + (o.x * (3.25 - (2.007874 * _e147.x))));
        q = off0_.zw;
        ee = vec2(0.0, 1.0);
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e192 = i_1;
                i_1 = (_e192 + 1);
            }
            loop_init_1 = false;
            int _e162 = i_1;
            if ((_e162 < 64)) {
            } else {
                break;
            }
            {
                float _e165 = q.x;
                float _e169 = ee.y;
                float _e174 = ee.x;
                if (!((((_e165 < off2_.y) && (_e169 > 0.8281)) && (_e174 == 0.0)))) {
                    break;
                }
                vec2 _e181 = q;
                vec4 _e183 = textureLod(tex0, vec2(_e181), 0.0);
                ee = _e183.xy;
                float _e186 = q.x;
                q.x = (_e186 + (2.0 * o.x));
            }
        }
        float _e195 = q.x;
        vec2 _e199 = ee;
        vec2 _e201 = search_uv(_e199, 0.5);
        vec4 _e203 = textureLod(tex2, vec2(_e201), 0.0);
        float right = (_e195 - (o.x * (3.25 - (2.007874 * _e203.x))));
        vec2 d = abs(floor((((size.x * vec2(left, right)) - vec2(pix.x)) + vec2(0.5))));
        vec4 _e227 = textureLod(tex0, vec2(vec2(left, off1_.y)), 0.0);
        float e1_1 = _e227.x;
        vec4 _e236 = textureLod(tex0, vec2(vec2((right + o.x), off1_.y)), 0.0);
        float e2_1 = _e236.x;
        vec2 _e241 = area_uv(sqrt(d), e1_1, e2_1);
        vec4 _e243 = textureLod(tex1, vec2(_e241), 0.0);
        vec4 _e245 = weights;
        weights = vec4(_e243.xy, _e245.zw);
        vec2 lr = step(d.xy, d.yx);
        vec2 r = ((rounding * lr) / vec2(max((lr.x + lr.y), 1.0)));
        float _e263 = factor.x;
        vec4 _e272 = textureLod(tex0, vec2(vec2(left, (_e6.y + o.y))), 0.0);
        factor.x = (_e263 - (r.x * _e272.x));
        float _e277 = factor.x;
        vec4 _e288 = textureLod(tex0, vec2(vec2((right + o.x), (_e6.y + o.y))), 0.0);
        factor.x = (_e277 - (r.y * _e288.x));
        float _e293 = factor.y;
        vec4 _e304 = textureLod(tex0, vec2(vec2(left, (_e6.y - (2.0 * o.y)))), 0.0);
        factor.y = (_e293 - (r.x * _e304.x));
        float _e309 = factor.y;
        vec4 _e322 = textureLod(tex0, vec2(vec2((right + o.x), (_e6.y - (2.0 * o.y)))), 0.0);
        factor.y = (_e309 - (r.y * _e322.x));
        vec4 _e326 = weights;
        vec2 _e327 = factor;
        weights = (_e326 * vec4(clamp(_e327, vec2(0.0), vec2(1.0)), vec2(1.0)));
    }
    if ((e_1.x > 0.0)) {
        q_1 = off1_.xy;
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e379 = i_2;
                i_2 = (_e379 + 1);
            }
            loop_init_2 = false;
            int _e349 = i_2;
            if ((_e349 < 64)) {
            } else {
                break;
            }
            {
                float _e352 = q_1.y;
                float _e356 = ee_1.x;
                float _e361 = ee_1.y;
                if (!((((_e352 > off2_.z) && (_e356 > 0.8281)) && (_e361 == 0.0)))) {
                    break;
                }
                vec2 _e368 = q_1;
                vec4 _e370 = textureLod(tex0, vec2(_e368), 0.0);
                ee_1 = _e370.xy;
                float _e373 = q_1.y;
                q_1.y = (_e373 - (2.0 * o.y));
            }
        }
        float _e382 = q_1.y;
        vec2 _e386 = ee_1;
        vec2 _e389 = search_uv(_e386.yx, 0.0);
        vec4 _e391 = textureLod(tex2, vec2(_e389), 0.0);
        float top = (_e382 + (o.y * (3.25 - (2.007874 * _e391.x))));
        q_1 = off1_.zw;
        ee_1 = vec2(1.0, 0.0);
        bool loop_init_3 = true;
        while(true) {
            if (!loop_init_3) {
                int _e436 = i_3;
                i_3 = (_e436 + 1);
            }
            loop_init_3 = false;
            int _e406 = i_3;
            if ((_e406 < 64)) {
            } else {
                break;
            }
            {
                float _e409 = q_1.y;
                float _e413 = ee_1.x;
                float _e418 = ee_1.y;
                if (!((((_e409 < off2_.w) && (_e413 > 0.8281)) && (_e418 == 0.0)))) {
                    break;
                }
                vec2 _e425 = q_1;
                vec4 _e427 = textureLod(tex0, vec2(_e425), 0.0);
                ee_1 = _e427.xy;
                float _e430 = q_1.y;
                q_1.y = (_e430 + (2.0 * o.y));
            }
        }
        float _e439 = q_1.y;
        vec2 _e443 = ee_1;
        vec2 _e446 = search_uv(_e443.yx, 0.5);
        vec4 _e448 = textureLod(tex2, vec2(_e446), 0.0);
        float bottom = (_e439 - (o.y * (3.25 - (2.007874 * _e448.x))));
        vec2 d_1 = abs(floor((((size.y * vec2(top, bottom)) - vec2(pix.y)) + vec2(0.5))));
        vec4 _e472 = textureLod(tex0, vec2(vec2(off0_.x, top)), 0.0);
        float e1_2 = _e472.y;
        vec4 _e481 = textureLod(tex0, vec2(vec2(off0_.x, (bottom + o.y))), 0.0);
        float e2_2 = _e481.y;
        vec4 _e483 = weights;
        vec2 _e488 = area_uv(sqrt(d_1), e1_2, e2_2);
        vec4 _e490 = textureLod(tex1, vec2(_e488), 0.0);
        weights = vec4(_e483.xy, _e490.xy);
        vec2 lr_1 = step(d_1.xy, d_1.yx);
        vec2 r_1 = ((rounding * lr_1) / vec2(max((lr_1.x + lr_1.y), 1.0)));
        float _e508 = factor_1.x;
        vec4 _e517 = textureLod(tex0, vec2(vec2((_e6.x + o.x), top)), 0.0);
        factor_1.x = (_e508 - (r_1.x * _e517.y));
        float _e522 = factor_1.x;
        vec4 _e533 = textureLod(tex0, vec2(vec2((_e6.x + o.x), (bottom + o.y))), 0.0);
        factor_1.x = (_e522 - (r_1.y * _e533.y));
        float _e538 = factor_1.y;
        vec4 _e549 = textureLod(tex0, vec2(vec2((_e6.x - (2.0 * o.x)), top)), 0.0);
        factor_1.y = (_e538 - (r_1.x * _e549.y));
        float _e554 = factor_1.y;
        vec4 _e567 = textureLod(tex0, vec2(vec2((_e6.x - (2.0 * o.x)), (bottom + o.y))), 0.0);
        factor_1.y = (_e554 - (r_1.y * _e567.y));
        vec4 _e571 = weights;
        vec2 _e574 = factor_1;
        weights = (_e571 * vec4(vec2(1.0), clamp(_e574, vec2(0.0), vec2(1.0))));
    }
    vec4 _e582 = weights;
    _fs2p_location0 = _e582;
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

inline __attribute__((always_inline)) float fxaa_luma(float3 c) {
    return dot(c, float3(0.299f, 0.587f, 0.114f));
}

inline __attribute__((always_inline)) float2 search_uv(float2 e, float offset) {
    float2 scale = float2(66.0f, 33.0f) * float2(0.5f, -1.0f);
    float2 bias_ = float2(66.0f, 33.0f) * float2(offset, 1.0f);
    scale = scale + float2(-1.0f, 1.0f);
    bias_ = bias_ + float2(0.5f, -0.5f);
    scale = scale * (1.0f / float2(64.0f, 16.0f));
    bias_ = bias_ * (1.0f / float2(64.0f, 16.0f));
    return scale * e + bias_;
}

inline __attribute__((always_inline)) float2 area_uv(float2 dist, float e1, float e2) {
    float2 tc = float2(16.0f) * floor(4.0f * float2(e1, e2) + float2(0.5f)) + dist;
    return tc * (1.0f / float2(160.0f, 560.0f)) + 0.5f * (1.0f / float2(160.0f, 560.0f));
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant S1_Space& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> area [[texture(1)]], sampler area_sampler [[sampler(1)]], texture2d<float> search [[texture(2)]], sampler search_sampler [[sampler(2)]]) {
    float2 s = corner_var.at;
    float2 t = turned(s, u.px.z);
    float2 o = u.px.xy;
    float2 size_ = float2(1.0f) / o;
    float2 pix = t * size_;
    float steps = u.p0.x;
    float4 off0 = float4(t.x - 0.25f * o.x, t.y - 0.125f * o.y, t.x + 1.25f * o.x, t.y - 0.125f * o.y);
    float4 off1 = float4(t.x - 0.125f * o.x, t.y - 0.25f * o.y, t.x - 0.125f * o.x, t.y + 1.25f * o.y);
    float4 off2 = float4(off0.x - 2.0f * o.x * steps, off0.z + 2.0f * o.x * steps, off1.y - 2.0f * o.y * steps, off1.w + 2.0f * o.y * steps);
    float4 weights = float4(0.0f);
    float2 e = picture.sample(picture_sampler, t, level(0.0f)).xy;
    float rounding = 1.0f - u.p0.y;
    if (e.y > 0.0f) {
        float2 q = off0.xy;
        float2 ee = float2(0.0f, 1.0f);
        for (int i = 0, i_end1 = 64; i < i_end1; i++) {
            if (!(((q.x > off2.x) && (ee.y > 0.8281f)) && (ee.x == 0.0f))) {
                break;
            }
            ee = picture.sample(picture_sampler, q, level(0.0f)).xy;
            q.x -= 2.0f * o.x;
        }
        float left = q.x + o.x * (3.25f - 255.0f / 127.0f * search.sample(search_sampler, search_uv(ee, 0.0f), level(0.0f)).x);
        q = off0.zw;
        ee = float2(0.0f, 1.0f);
        for (int i = 0, i_end2 = 64; i < i_end2; i++) {
            if (!(((q.x < off2.y) && (ee.y > 0.8281f)) && (ee.x == 0.0f))) {
                break;
            }
            ee = picture.sample(picture_sampler, q, level(0.0f)).xy;
            q.x += 2.0f * o.x;
        }
        float right = q.x - o.x * (3.25f - 255.0f / 127.0f * search.sample(search_sampler, search_uv(ee, 0.5f), level(0.0f)).x);
        float2 d = abs(floor(size_.x * float2(left, right) - float2(pix.x) + float2(0.5f)));
        float e1 = picture.sample(picture_sampler, float2(left, off1.y), level(0.0f)).x;
        float e2 = picture.sample(picture_sampler, float2(right + o.x, off1.y), level(0.0f)).x;
        weights = float4(area.sample(area_sampler, area_uv(sqrt(d), e1, e2), level(0.0f)).xy, weights.zw);
        float2 lr = step(d.xy, d.yx);
        float2 r = rounding * lr / max(lr.x + lr.y, 1.0f);
        float2 factor = float2(1.0f);
        factor.x -= r.x * picture.sample(picture_sampler, float2(left, t.y + o.y), level(0.0f)).x;
        factor.x -= r.y * picture.sample(picture_sampler, float2(right + o.x, t.y + o.y), level(0.0f)).x;
        factor.y -= r.x * picture.sample(picture_sampler, float2(left, t.y - 2.0f * o.y), level(0.0f)).x;
        factor.y -= r.y * picture.sample(picture_sampler, float2(right + o.x, t.y - 2.0f * o.y), level(0.0f)).x;
        weights = weights * float4(clamp(factor, float2(0.0f), float2(1.0f)), float2(1.0f));
    }
    if (e.x > 0.0f) {
        float2 q = off1.xy;
        float2 ee = float2(1.0f, 0.0f);
        for (int i = 0, i_end3 = 64; i < i_end3; i++) {
            if (!(((q.y > off2.z) && (ee.x > 0.8281f)) && (ee.y == 0.0f))) {
                break;
            }
            ee = picture.sample(picture_sampler, q, level(0.0f)).xy;
            q.y -= 2.0f * o.y;
        }
        float top = q.y + o.y * (3.25f - 255.0f / 127.0f * search.sample(search_sampler, search_uv(ee.yx, 0.0f), level(0.0f)).x);
        q = off1.zw;
        ee = float2(1.0f, 0.0f);
        for (int i = 0, i_end4 = 64; i < i_end4; i++) {
            if (!(((q.y < off2.w) && (ee.x > 0.8281f)) && (ee.y == 0.0f))) {
                break;
            }
            ee = picture.sample(picture_sampler, q, level(0.0f)).xy;
            q.y += 2.0f * o.y;
        }
        float bottom = q.y - o.y * (3.25f - 255.0f / 127.0f * search.sample(search_sampler, search_uv(ee.yx, 0.5f), level(0.0f)).x);
        float2 d = abs(floor(size_.y * float2(top, bottom) - float2(pix.y) + float2(0.5f)));
        float e1 = picture.sample(picture_sampler, float2(off0.x, top), level(0.0f)).y;
        float e2 = picture.sample(picture_sampler, float2(off0.x, bottom + o.y), level(0.0f)).y;
        weights = float4(weights.xy, area.sample(area_sampler, area_uv(sqrt(d), e1, e2), level(0.0f)).xy);
        float2 lr = step(d.xy, d.yx);
        float2 r = rounding * lr / max(lr.x + lr.y, 1.0f);
        float2 factor = float2(1.0f);
        factor.x -= r.x * picture.sample(picture_sampler, float2(t.x + o.x, top), level(0.0f)).y;
        factor.x -= r.y * picture.sample(picture_sampler, float2(t.x + o.x, bottom + o.y), level(0.0f)).y;
        factor.y -= r.x * picture.sample(picture_sampler, float2(t.x - 2.0f * o.x, top), level(0.0f)).y;
        factor.y -= r.y * picture.sample(picture_sampler, float2(t.x - 2.0f * o.x, bottom + o.y), level(0.0f)).y;
        weights = weights * float4(float2(1.0f), clamp(factor, float2(0.0f), float2(1.0f)));
    }
    return weights;
}

inline __attribute__((always_inline)) float3 tap(texture2d<float> picture, sampler picture_sampler, float2 at, float2 texel, float flip) {
    return picture.sample(picture_sampler, turned(clamp((at + float2(0.5f)) * texel, float2(0.0f), float2(1.0f)), flip), level(0.0f)).xyz;
}

inline __attribute__((always_inline)) float fsr_luma(float3 c) {
    return c.z * 0.5f + (c.x * 0.5f + c.y);
}

inline __attribute__((always_inline)) float3 quadrant(float w, float l_a, float l_b, float l_c, float l_d, float l_e) {
    float dc = l_d - l_c;
    float cb = l_c - l_b;
    float len_x = max(abs(dc), abs(cb));
    len_x = 1.0f / max(len_x, 1e-6f);
    float dir_x = l_d - l_b;
    len_x = clamp(abs(dir_x) * len_x, 0.0f, 1.0f);
    len_x *= len_x;
    float ec = l_e - l_c;
    float ca = l_c - l_a;
    float len_y = max(abs(ec), abs(ca));
    len_y = 1.0f / max(len_y, 1e-6f);
    float dir_y = l_e - l_a;
    len_y = clamp(abs(dir_y) * len_y, 0.0f, 1.0f);
    len_y *= len_y;
    return float3(dir_x * w, dir_y * w, (len_x + len_y) * w);
}

inline __attribute__((always_inline)) float4 weighed(float2 off, float2 dir, float2 len, float lob, float clp, float3 c) {
    float2 v = float2(off.x * dir.x + off.y * dir.y, off.x * (-dir.y) + off.y * dir.x);
    v = v * len;
    float d2 = min(v.x * v.x + v.y * v.y, clp);
    float w_b = 2.0f / 5.0f * d2 - 1.0f;
    float w_a = lob * d2 - 1.0f;
    w_b *= w_b;
    w_a *= w_a;
    w_b = 25.0f / 16.0f * w_b - (25.0f / 16.0f - 1.0f);
    float w = w_b * w_a;
    return float4(c * w, w);
}
)");

} // namespace smaa_weights

namespace smaa_blend {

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

uniform highp sampler2D tex1;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

void main() {
    S1_Corner corner_var_3 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec4 a = vec4(0.0);
    vec2 blending_weight = vec2(0.0);
    S1_Space u = u0;
    vec2 s = corner_var_3.at;
    vec2 _e6 = turned(s, u.px.z);
    vec2 o = u.px.xy;
    vec4 _e20 = textureLod(tex1, vec2((_e6 + vec2(o.x, 0.0))), 0.0);
    a.x = _e20.w;
    vec4 _e30 = textureLod(tex1, vec2((_e6 + vec2(0.0, o.y))), 0.0);
    a.y = _e30.y;
    vec4 _e36 = textureLod(tex1, vec2(_e6), 0.0);
    a.w = _e36.x;
    vec4 _e42 = textureLod(tex1, vec2(_e6), 0.0);
    a.z = _e42.z;
    vec4 _e44 = a;
    if ((dot(_e44, vec4(1.0)) < 1e-5)) {
        vec4 _e53 = textureLod(tex0, vec2(_e6), 0.0);
        _fs2p_location0 = _e53;
        return;
    }
    float _e55 = a.x;
    float _e57 = a.z;
    float _e60 = a.y;
    float _e62 = a.w;
    bool h = (max(_e55, _e57) > max(_e60, _e62));
    float _e66 = a.y;
    float _e68 = a.w;
    float _e73 = a.x;
    float _e75 = a.z;
    vec4 blending_offset = (h ? vec4(_e73, 0.0, _e75, 0.0) : vec4(0.0, _e66, 0.0, _e68));
    vec4 _e80 = a;
    vec4 _e82 = a;
    blending_weight = (h ? _e82.xz : _e80.yw);
    vec2 _e86 = blending_weight;
    vec2 _e87 = blending_weight;
    blending_weight = (_e86 / vec2(dot(_e87, vec2(1.0))));
    vec4 bc = ((blending_offset * vec4(o.x, o.y, -(o.x), -(o.y))) + vec4(_e6, _e6));
    float _e104 = blending_weight.x;
    vec4 _e109 = textureLod(tex0, vec2(bc.xy), 0.0);
    float _e112 = blending_weight.y;
    vec4 _e117 = textureLod(tex0, vec2(bc.zw), 0.0);
    vec4 color = ((_e104 * _e109) + (_e112 * _e117));
    _fs2p_location0 = color;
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

inline __attribute__((always_inline)) float fxaa_luma(float3 c) {
    return dot(c, float3(0.299f, 0.587f, 0.114f));
}

inline __attribute__((always_inline)) float2 search_uv(float2 e, float offset) {
    float2 scale = float2(66.0f, 33.0f) * float2(0.5f, -1.0f);
    float2 bias_ = float2(66.0f, 33.0f) * float2(offset, 1.0f);
    scale = scale + float2(-1.0f, 1.0f);
    bias_ = bias_ + float2(0.5f, -0.5f);
    scale = scale * (1.0f / float2(64.0f, 16.0f));
    bias_ = bias_ * (1.0f / float2(64.0f, 16.0f));
    return scale * e + bias_;
}

inline __attribute__((always_inline)) float2 area_uv(float2 dist, float e1, float e2) {
    float2 tc = float2(16.0f) * floor(4.0f * float2(e1, e2) + float2(0.5f)) + dist;
    return tc * (1.0f / float2(160.0f, 560.0f)) + 0.5f * (1.0f / float2(160.0f, 560.0f));
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant S1_Space& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> weights [[texture(1)]], sampler weights_sampler [[sampler(1)]]) {
    float2 s = corner_var.at;
    float2 t = turned(s, u.px.z);
    float2 o = u.px.xy;
    float4 a = float4(0.0f);
    a.x = weights.sample(weights_sampler, t + float2(o.x, 0.0f), level(0.0f)).w;
    a.y = weights.sample(weights_sampler, t + float2(0.0f, o.y), level(0.0f)).y;
    a.w = weights.sample(weights_sampler, t, level(0.0f)).x;
    a.z = weights.sample(weights_sampler, t, level(0.0f)).z;
    if (dot(a, float4(1.0f)) < 1e-5f) {
        return picture.sample(picture_sampler, t, level(0.0f));
    }
    bool h = max(a.x, a.z) > max(a.y, a.w);
    float4 blending_offset = select(float4(0.0f, a.y, 0.0f, a.w), float4(a.x, 0.0f, a.z, 0.0f), h);
    float2 blending_weight = select(a.yw, a.xz, h);
    blending_weight = blending_weight / dot(blending_weight, float2(1.0f));
    float4 bc = blending_offset * float4(o.x, o.y, -o.x, -o.y) + float4(t, t);
    float4 color = blending_weight.x * picture.sample(picture_sampler, bc.xy, level(0.0f)) + blending_weight.y * picture.sample(picture_sampler, bc.zw, level(0.0f));
    return color;
}

inline __attribute__((always_inline)) float3 tap(texture2d<float> picture, sampler picture_sampler, float2 at, float2 texel, float flip) {
    return picture.sample(picture_sampler, turned(clamp((at + float2(0.5f)) * texel, float2(0.0f), float2(1.0f)), flip), level(0.0f)).xyz;
}

inline __attribute__((always_inline)) float fsr_luma(float3 c) {
    return c.z * 0.5f + (c.x * 0.5f + c.y);
}

inline __attribute__((always_inline)) float3 quadrant(float w, float l_a, float l_b, float l_c, float l_d, float l_e) {
    float dc = l_d - l_c;
    float cb = l_c - l_b;
    float len_x = max(abs(dc), abs(cb));
    len_x = 1.0f / max(len_x, 1e-6f);
    float dir_x = l_d - l_b;
    len_x = clamp(abs(dir_x) * len_x, 0.0f, 1.0f);
    len_x *= len_x;
    float ec = l_e - l_c;
    float ca = l_c - l_a;
    float len_y = max(abs(ec), abs(ca));
    len_y = 1.0f / max(len_y, 1e-6f);
    float dir_y = l_e - l_a;
    len_y = clamp(abs(dir_y) * len_y, 0.0f, 1.0f);
    len_y *= len_y;
    return float3(dir_x * w, dir_y * w, (len_x + len_y) * w);
}

inline __attribute__((always_inline)) float4 weighed(float2 off, float2 dir, float2 len, float lob, float clp, float3 c) {
    float2 v = float2(off.x * dir.x + off.y * dir.y, off.x * (-dir.y) + off.y * dir.x);
    v = v * len;
    float d2 = min(v.x * v.x + v.y * v.y, clp);
    float w_b = 2.0f / 5.0f * d2 - 1.0f;
    float w_a = lob * d2 - 1.0f;
    w_b *= w_b;
    w_a *= w_a;
    w_b = 25.0f / 16.0f * w_b - (25.0f / 16.0f - 1.0f);
    float w = w_b * w_a;
    return float4(c * w, w);
}
)");

} // namespace smaa_blend

namespace fsr_easu {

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

vec3 tap(highp sampler2D picture, vec2 at_2, vec2 texel, float flip_1) {
    vec2 _e14 = turned(clamp(((at_2 + vec2(0.5)) * texel), vec2(0.0), vec2(1.0)), flip_1);
    vec4 _e16 = textureLod(picture, vec2(_e14), 0.0);
    return _e16.xyz;
}

float fsr_luma(vec3 c_1) {
    return ((c_1.z * 0.5) + ((c_1.x * 0.5) + c_1.y));
}

vec3 quadrant(float w, float l_a, float l_b, float l_c, float l_d, float l_e) {
    float len_x = 0.0;
    float len_y = 0.0;
    float dc = (l_d - l_c);
    float cb = (l_c - l_b);
    len_x = max(abs(dc), abs(cb));
    float _e12 = len_x;
    len_x = (1.0 / max(_e12, 1e-6));
    float dir_x = (l_d - l_b);
    float _e19 = len_x;
    len_x = clamp((abs(dir_x) * _e19), 0.0, 1.0);
    float _e24 = len_x;
    float _e25 = len_x;
    len_x = (_e24 * _e25);
    float ec = (l_e - l_c);
    float ca = (l_c - l_a);
    len_y = max(abs(ec), abs(ca));
    float _e33 = len_y;
    len_y = (1.0 / max(_e33, 1e-6));
    float dir_y = (l_e - l_a);
    float _e40 = len_y;
    len_y = clamp((abs(dir_y) * _e40), 0.0, 1.0);
    float _e45 = len_y;
    float _e46 = len_y;
    len_y = (_e45 * _e46);
    float _e50 = len_x;
    float _e51 = len_y;
    return vec3((dir_x * w), (dir_y * w), ((_e50 + _e51) * w));
}

vec4 weighed(vec2 off, vec2 dir_2, vec2 len_1, float lob, float clp, vec3 c_2) {
    vec2 v = vec2(0.0);
    float w_b = 0.0;
    float w_a = 0.0;
    v = vec2(((off.x * dir_2.x) + (off.y * dir_2.y)), ((off.x * -(dir_2.y)) + (off.y * dir_2.x)));
    vec2 _e23 = v;
    v = (_e23 * len_1);
    float _e26 = v.x;
    float _e28 = v.x;
    float _e31 = v.y;
    float _e33 = v.y;
    float d2_ = min(((_e26 * _e28) + (_e31 * _e33)), clp);
    w_b = ((0.4 * d2_) - 1.0);
    w_a = ((lob * d2_) - 1.0);
    float _e46 = w_b;
    float _e47 = w_b;
    w_b = (_e46 * _e47);
    float _e49 = w_a;
    float _e50 = w_a;
    w_a = (_e49 * _e50);
    float _e52 = w_b;
    w_b = ((1.5625 * _e52) - 0.5625);
    float _e57 = w_b;
    float _e58 = w_a;
    float w_1 = (_e57 * _e58);
    return vec4((c_2 * w_1), w_1);
}

void main() {
    S1_Corner corner_var_4 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec2 pp = vec2(0.0);
    vec3 acc = vec3(0.0);
    vec2 dir_1 = vec2(0.0);
    float len = 0.0;
    float dir_r = 0.0;
    vec4 sum = vec4(0.0);
    S1_Space u = u0;
    vec2 s = corner_var_4.at;
    vec2 rcp_in = (vec2(1.0) / u.p0_.xy);
    vec2 out_pix = floor((s * u.p0_.zw));
    pp = ((out_pix * (u.p0_.xy / u.p0_.zw)) + (((0.5 * u.p0_.xy) / u.p0_.zw) - vec2(0.5)));
    vec2 _e31 = pp;
    vec2 fp = floor(_e31);
    vec2 _e33 = pp;
    pp = (_e33 - fp);
    vec3 _e43 = tap(tex0, (fp + vec2(0.0, -1.0)), rcp_in, u.px.z);
    vec3 _e52 = tap(tex0, (fp + vec2(1.0, -1.0)), rcp_in, u.px.z);
    vec3 _e61 = tap(tex0, (fp + vec2(-1.0, 0.0)), rcp_in, u.px.z);
    vec3 _e70 = tap(tex0, (fp + vec2(0.0, 0.0)), rcp_in, u.px.z);
    vec3 _e79 = tap(tex0, (fp + vec2(1.0, 0.0)), rcp_in, u.px.z);
    vec3 _e88 = tap(tex0, (fp + vec2(2.0, 0.0)), rcp_in, u.px.z);
    vec3 _e97 = tap(tex0, (fp + vec2(-1.0, 1.0)), rcp_in, u.px.z);
    vec3 _e106 = tap(tex0, (fp + vec2(0.0, 1.0)), rcp_in, u.px.z);
    vec3 _e115 = tap(tex0, (fp + vec2(1.0, 1.0)), rcp_in, u.px.z);
    vec3 _e124 = tap(tex0, (fp + vec2(2.0, 1.0)), rcp_in, u.px.z);
    vec3 _e133 = tap(tex0, (fp + vec2(0.0, 2.0)), rcp_in, u.px.z);
    vec3 _e142 = tap(tex0, (fp + vec2(1.0, 2.0)), rcp_in, u.px.z);
    float _e143 = fsr_luma(_e43);
    float _e144 = fsr_luma(_e52);
    float _e145 = fsr_luma(_e61);
    float _e146 = fsr_luma(_e70);
    float _e147 = fsr_luma(_e79);
    float _e148 = fsr_luma(_e88);
    float _e149 = fsr_luma(_e97);
    float _e150 = fsr_luma(_e106);
    float _e151 = fsr_luma(_e115);
    float _e152 = fsr_luma(_e124);
    float _e153 = fsr_luma(_e133);
    float _e154 = fsr_luma(_e142);
    float _e156 = pp.x;
    float _e160 = pp.y;
    vec3 _e164 = quadrant(((1.0 - _e156) * (1.0 - _e160)), _e143, _e145, _e146, _e147, _e150);
    acc = _e164;
    vec3 _e166 = acc;
    float _e168 = pp.x;
    float _e170 = pp.y;
    vec3 _e174 = quadrant((_e168 * (1.0 - _e170)), _e144, _e146, _e147, _e148, _e151);
    acc = (_e166 + _e174);
    vec3 _e176 = acc;
    float _e178 = pp.x;
    float _e182 = pp.y;
    vec3 _e184 = quadrant(((1.0 - _e178) * _e182), _e146, _e149, _e150, _e151, _e153);
    acc = (_e176 + _e184);
    vec3 _e186 = acc;
    float _e188 = pp.x;
    float _e190 = pp.y;
    vec3 _e192 = quadrant((_e188 * _e190), _e147, _e150, _e151, _e152, _e154);
    acc = (_e186 + _e192);
    vec3 _e194 = acc;
    dir_1 = _e194.xy;
    float _e198 = acc.z;
    len = _e198;
    vec2 _e200 = dir_1;
    vec2 _e201 = dir_1;
    vec2 dir2_ = (_e200 * _e201);
    dir_r = (dir2_.x + dir2_.y);
    float _e207 = dir_r;
    bool zro = (_e207 < 3.0517578e-5);
    float _e210 = dir_r;
    dir_r = (zro ? 1.0 : (1.0 / sqrt(_e210)));
    float _e218 = dir_1.x;
    dir_1.x = (zro ? 1.0 : _e218);
    vec2 _e221 = dir_1;
    float _e222 = dir_r;
    dir_1 = (_e221 * _e222);
    float _e224 = len;
    len = (_e224 * 0.5);
    float _e227 = len;
    float _e228 = len;
    len = (_e227 * _e228);
    float _e231 = dir_1.x;
    float _e233 = dir_1.x;
    float _e236 = dir_1.y;
    float _e238 = dir_1.y;
    float _e242 = dir_1.x;
    float _e245 = dir_1.y;
    float stretch = (((_e231 * _e233) + (_e236 * _e238)) / max(max(abs(_e242), abs(_e245)), 1e-6));
    float _e253 = len;
    float _e257 = len;
    vec2 len2_ = vec2((1.0 + ((stretch - 1.0) * _e253)), (1.0 - (0.5 * _e257)));
    float _e263 = len;
    float lob_1 = (0.5 + (-0.29 * _e263));
    float clp_1 = (1.0 / lob_1);
    vec3 min4_ = min(min(_e70, _e79), min(_e106, _e115));
    vec3 max4_ = max(max(_e70, _e79), max(_e106, _e115));
    vec2 _e279 = pp;
    vec2 _e281 = dir_1;
    vec4 _e282 = weighed((vec2(0.0, -1.0) - _e279), _e281, len2_, lob_1, clp_1, _e43);
    sum = _e282;
    vec4 _e284 = sum;
    vec2 _e288 = pp;
    vec2 _e290 = dir_1;
    vec4 _e291 = weighed((vec2(1.0, -1.0) - _e288), _e290, len2_, lob_1, clp_1, _e52);
    sum = (_e284 + _e291);
    vec4 _e293 = sum;
    vec2 _e297 = pp;
    vec2 _e299 = dir_1;
    vec4 _e300 = weighed((vec2(-1.0, 1.0) - _e297), _e299, len2_, lob_1, clp_1, _e97);
    sum = (_e293 + _e300);
    vec4 _e302 = sum;
    vec2 _e306 = pp;
    vec2 _e308 = dir_1;
    vec4 _e309 = weighed((vec2(0.0, 1.0) - _e306), _e308, len2_, lob_1, clp_1, _e106);
    sum = (_e302 + _e309);
    vec4 _e311 = sum;
    vec2 _e315 = pp;
    vec2 _e317 = dir_1;
    vec4 _e318 = weighed((vec2(0.0, 0.0) - _e315), _e317, len2_, lob_1, clp_1, _e70);
    sum = (_e311 + _e318);
    vec4 _e320 = sum;
    vec2 _e324 = pp;
    vec2 _e326 = dir_1;
    vec4 _e327 = weighed((vec2(-1.0, 0.0) - _e324), _e326, len2_, lob_1, clp_1, _e61);
    sum = (_e320 + _e327);
    vec4 _e329 = sum;
    vec2 _e333 = pp;
    vec2 _e335 = dir_1;
    vec4 _e336 = weighed((vec2(1.0, 1.0) - _e333), _e335, len2_, lob_1, clp_1, _e115);
    sum = (_e329 + _e336);
    vec4 _e338 = sum;
    vec2 _e342 = pp;
    vec2 _e344 = dir_1;
    vec4 _e345 = weighed((vec2(2.0, 1.0) - _e342), _e344, len2_, lob_1, clp_1, _e124);
    sum = (_e338 + _e345);
    vec4 _e347 = sum;
    vec2 _e351 = pp;
    vec2 _e353 = dir_1;
    vec4 _e354 = weighed((vec2(2.0, 0.0) - _e351), _e353, len2_, lob_1, clp_1, _e88);
    sum = (_e347 + _e354);
    vec4 _e356 = sum;
    vec2 _e360 = pp;
    vec2 _e362 = dir_1;
    vec4 _e363 = weighed((vec2(1.0, 0.0) - _e360), _e362, len2_, lob_1, clp_1, _e79);
    sum = (_e356 + _e363);
    vec4 _e365 = sum;
    vec2 _e369 = pp;
    vec2 _e371 = dir_1;
    vec4 _e372 = weighed((vec2(1.0, 2.0) - _e369), _e371, len2_, lob_1, clp_1, _e142);
    sum = (_e365 + _e372);
    vec4 _e374 = sum;
    vec2 _e378 = pp;
    vec2 _e380 = dir_1;
    vec4 _e381 = weighed((vec2(0.0, 2.0) - _e378), _e380, len2_, lob_1, clp_1, _e133);
    sum = (_e374 + _e381);
    vec4 _e383 = sum;
    float _e386 = sum.w;
    vec3 pix = min(max4_, max(min4_, (_e383.xyz / vec3(_e386))));
    _fs2p_location0 = vec4(pix, 1.0);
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

inline __attribute__((always_inline)) float fxaa_luma(float3 c) {
    return dot(c, float3(0.299f, 0.587f, 0.114f));
}

inline __attribute__((always_inline)) float2 search_uv(float2 e, float offset) {
    float2 scale = float2(66.0f, 33.0f) * float2(0.5f, -1.0f);
    float2 bias_ = float2(66.0f, 33.0f) * float2(offset, 1.0f);
    scale = scale + float2(-1.0f, 1.0f);
    bias_ = bias_ + float2(0.5f, -0.5f);
    scale = scale * (1.0f / float2(64.0f, 16.0f));
    bias_ = bias_ * (1.0f / float2(64.0f, 16.0f));
    return scale * e + bias_;
}

inline __attribute__((always_inline)) float2 area_uv(float2 dist, float e1, float e2) {
    float2 tc = float2(16.0f) * floor(4.0f * float2(e1, e2) + float2(0.5f)) + dist;
    return tc * (1.0f / float2(160.0f, 560.0f)) + 0.5f * (1.0f / float2(160.0f, 560.0f));
}

inline __attribute__((always_inline)) float3 tap(texture2d<float> picture, sampler picture_sampler, float2 at, float2 texel, float flip) {
    return picture.sample(picture_sampler, turned(clamp((at + float2(0.5f)) * texel, float2(0.0f), float2(1.0f)), flip), level(0.0f)).xyz;
}

inline __attribute__((always_inline)) float fsr_luma(float3 c) {
    return c.z * 0.5f + (c.x * 0.5f + c.y);
}

inline __attribute__((always_inline)) float3 quadrant(float w, float l_a, float l_b, float l_c, float l_d, float l_e) {
    float dc = l_d - l_c;
    float cb = l_c - l_b;
    float len_x = max(abs(dc), abs(cb));
    len_x = 1.0f / max(len_x, 1e-6f);
    float dir_x = l_d - l_b;
    len_x = clamp(abs(dir_x) * len_x, 0.0f, 1.0f);
    len_x *= len_x;
    float ec = l_e - l_c;
    float ca = l_c - l_a;
    float len_y = max(abs(ec), abs(ca));
    len_y = 1.0f / max(len_y, 1e-6f);
    float dir_y = l_e - l_a;
    len_y = clamp(abs(dir_y) * len_y, 0.0f, 1.0f);
    len_y *= len_y;
    return float3(dir_x * w, dir_y * w, (len_x + len_y) * w);
}

inline __attribute__((always_inline)) float4 weighed(float2 off, float2 dir, float2 len, float lob, float clp, float3 c) {
    float2 v = float2(off.x * dir.x + off.y * dir.y, off.x * (-dir.y) + off.y * dir.x);
    v = v * len;
    float d2 = min(v.x * v.x + v.y * v.y, clp);
    float w_b = 2.0f / 5.0f * d2 - 1.0f;
    float w_a = lob * d2 - 1.0f;
    w_b *= w_b;
    w_a *= w_a;
    w_b = 25.0f / 16.0f * w_b - (25.0f / 16.0f - 1.0f);
    float w = w_b * w_a;
    return float4(c * w, w);
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant S1_Space& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    float2 s = corner_var.at;
    float2 rcp_in = float2(1.0f) / u.p0.xy;
    float2 out_pix = floor(s * u.p0.zw);
    float2 pp = out_pix * (u.p0.xy / u.p0.zw) + (0.5f * u.p0.xy / u.p0.zw - float2(0.5f));
    float2 fp = floor(pp);
    pp = pp - fp;
    float3 b = tap(picture, picture_sampler, fp + float2(0.0f, -1.0f), rcp_in, u.px.z);
    float3 c = tap(picture, picture_sampler, fp + float2(1.0f, -1.0f), rcp_in, u.px.z);
    float3 e = tap(picture, picture_sampler, fp + float2(-1.0f, 0.0f), rcp_in, u.px.z);
    float3 f = tap(picture, picture_sampler, fp + float2(0.0f, 0.0f), rcp_in, u.px.z);
    float3 g = tap(picture, picture_sampler, fp + float2(1.0f, 0.0f), rcp_in, u.px.z);
    float3 h = tap(picture, picture_sampler, fp + float2(2.0f, 0.0f), rcp_in, u.px.z);
    float3 i = tap(picture, picture_sampler, fp + float2(-1.0f, 1.0f), rcp_in, u.px.z);
    float3 j = tap(picture, picture_sampler, fp + float2(0.0f, 1.0f), rcp_in, u.px.z);
    float3 k = tap(picture, picture_sampler, fp + float2(1.0f, 1.0f), rcp_in, u.px.z);
    float3 l = tap(picture, picture_sampler, fp + float2(2.0f, 1.0f), rcp_in, u.px.z);
    float3 n = tap(picture, picture_sampler, fp + float2(0.0f, 2.0f), rcp_in, u.px.z);
    float3 o = tap(picture, picture_sampler, fp + float2(1.0f, 2.0f), rcp_in, u.px.z);
    float b_l = fsr_luma(b);
    float c_l = fsr_luma(c);
    float e_l = fsr_luma(e);
    float f_l = fsr_luma(f);
    float g_l = fsr_luma(g);
    float h_l = fsr_luma(h);
    float i_l = fsr_luma(i);
    float j_l = fsr_luma(j);
    float k_l = fsr_luma(k);
    float l_l = fsr_luma(l);
    float n_l = fsr_luma(n);
    float o_l = fsr_luma(o);
    float3 acc = quadrant((1.0f - pp.x) * (1.0f - pp.y), b_l, e_l, f_l, g_l, j_l);
    acc = acc + quadrant(pp.x * (1.0f - pp.y), c_l, f_l, g_l, h_l, k_l);
    acc = acc + quadrant((1.0f - pp.x) * pp.y, f_l, i_l, j_l, k_l, n_l);
    acc = acc + quadrant(pp.x * pp.y, g_l, j_l, k_l, l_l, o_l);
    float2 dir = acc.xy;
    float len = acc.z;
    float2 dir2 = dir * dir;
    float dir_r = dir2.x + dir2.y;
    bool zro = dir_r < 1.0f / 32768.0f;
    dir_r = select(1.0f / sqrt(dir_r), 1.0f, zro);
    dir.x = select(dir.x, 1.0f, zro);
    dir = dir * dir_r;
    len = len * 0.5f;
    len *= len;
    float stretch = (dir.x * dir.x + dir.y * dir.y) / max(max(abs(dir.x), abs(dir.y)), 1e-6f);
    float2 len2 = float2(1.0f + (stretch - 1.0f) * len, 1.0f - 0.5f * len);
    float lob = 0.5f + (1.0f / 4.0f - 0.04f - 0.5f) * len;
    float clp = 1.0f / lob;
    float3 min4 = min(min(f, g), min(j, k));
    float3 max4 = max(max(f, g), max(j, k));
    float4 sum = weighed(float2(0.0f, -1.0f) - pp, dir, len2, lob, clp, b);
    sum = sum + weighed(float2(1.0f, -1.0f) - pp, dir, len2, lob, clp, c);
    sum = sum + weighed(float2(-1.0f, 1.0f) - pp, dir, len2, lob, clp, i);
    sum = sum + weighed(float2(0.0f, 1.0f) - pp, dir, len2, lob, clp, j);
    sum = sum + weighed(float2(0.0f, 0.0f) - pp, dir, len2, lob, clp, f);
    sum = sum + weighed(float2(-1.0f, 0.0f) - pp, dir, len2, lob, clp, e);
    sum = sum + weighed(float2(1.0f, 1.0f) - pp, dir, len2, lob, clp, k);
    sum = sum + weighed(float2(2.0f, 1.0f) - pp, dir, len2, lob, clp, l);
    sum = sum + weighed(float2(2.0f, 0.0f) - pp, dir, len2, lob, clp, h);
    sum = sum + weighed(float2(1.0f, 0.0f) - pp, dir, len2, lob, clp, g);
    sum = sum + weighed(float2(1.0f, 2.0f) - pp, dir, len2, lob, clp, o);
    sum = sum + weighed(float2(0.0f, 2.0f) - pp, dir, len2, lob, clp, n);
    float3 pix = min(max4, max(min4, sum.xyz / sum.w));
    return float4(pix, 1.0f);
}
)");

} // namespace fsr_easu

namespace fsr_rcas {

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
    S1_Corner corner_var_5 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    float nz = 0.0;
    float lobe = 0.0;
    S1_Space u = u0;
    vec2 s = corner_var_5.at;
    vec2 _e6 = turned(s, u.px.z);
    vec2 o = u.px.xy;
    vec4 _e17 = textureLod(tex0, vec2((_e6 + vec2(0.0, -(o.y)))), 0.0);
    vec3 b = _e17.xyz;
    vec4 _e27 = textureLod(tex0, vec2((_e6 + vec2(-(o.x), 0.0))), 0.0);
    vec3 d = _e27.xyz;
    vec4 _e32 = textureLod(tex0, vec2(_e6), 0.0);
    vec3 e_1 = _e32.xyz;
    vec4 _e41 = textureLod(tex0, vec2((_e6 + vec2(o.x, 0.0))), 0.0);
    vec3 f = _e41.xyz;
    vec4 _e50 = textureLod(tex0, vec2((_e6 + vec2(0.0, o.y))), 0.0);
    vec3 h = _e50.xyz;
    float b_l = ((b.z * 0.5) + ((b.x * 0.5) + b.y));
    float d_l = ((d.z * 0.5) + ((d.x * 0.5) + d.y));
    float e_l = ((e_1.z * 0.5) + ((e_1.x * 0.5) + e_1.y));
    float f_l = ((f.z * 0.5) + ((f.x * 0.5) + f.y));
    float h_l = ((h.z * 0.5) + ((h.x * 0.5) + h.y));
    nz = (((((0.25 * b_l) + (0.25 * d_l)) + (0.25 * f_l)) + (0.25 * h_l)) - e_l);
    float range = (max(max(max(b_l, d_l), max(e_l, f_l)), h_l) - min(min(min(b_l, d_l), min(e_l, f_l)), h_l));
    float _e119 = nz;
    nz = clamp((abs(_e119) / max(range, 1e-6)), 0.0, 1.0);
    float _e127 = nz;
    nz = ((-0.5 * _e127) + 1.0);
    vec3 mn4_ = min(min(b, d), min(f, h));
    vec3 mx4_ = max(max(b, d), max(f, h));
    vec3 hit_min = (min(mn4_, e_1) / max((4.0 * mx4_), vec3(1e-6)));
    vec3 hit_max = ((vec3(1.0) - max(mx4_, e_1)) / min(((4.0 * mn4_) - vec3(4.0)), vec3(-1e-6)));
    vec3 lobe_rgb = max(-(hit_min), hit_max);
    lobe = (max(-0.1875, min(max(max(lobe_rgb.x, lobe_rgb.y), lobe_rgb.z), 0.0)) * u.p0_.x);
    float _e173 = lobe;
    float _e174 = nz;
    lobe = (_e173 * _e174);
    float _e176 = lobe;
    float rcp_l = (1.0 / ((4.0 * _e176) + 1.0));
    float _e183 = lobe;
    float _e185 = lobe;
    float _e188 = lobe;
    float _e191 = lobe;
    vec3 c_3 = ((((((_e183 * b) + (_e185 * d)) + (_e188 * h)) + (_e191 * f)) + e_1) * rcp_l);
    _fs2p_location0 = vec4(c_3, 1.0);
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

inline __attribute__((always_inline)) float fxaa_luma(float3 c) {
    return dot(c, float3(0.299f, 0.587f, 0.114f));
}

inline __attribute__((always_inline)) float2 search_uv(float2 e, float offset) {
    float2 scale = float2(66.0f, 33.0f) * float2(0.5f, -1.0f);
    float2 bias_ = float2(66.0f, 33.0f) * float2(offset, 1.0f);
    scale = scale + float2(-1.0f, 1.0f);
    bias_ = bias_ + float2(0.5f, -0.5f);
    scale = scale * (1.0f / float2(64.0f, 16.0f));
    bias_ = bias_ * (1.0f / float2(64.0f, 16.0f));
    return scale * e + bias_;
}

inline __attribute__((always_inline)) float2 area_uv(float2 dist, float e1, float e2) {
    float2 tc = float2(16.0f) * floor(4.0f * float2(e1, e2) + float2(0.5f)) + dist;
    return tc * (1.0f / float2(160.0f, 560.0f)) + 0.5f * (1.0f / float2(160.0f, 560.0f));
}

inline __attribute__((always_inline)) float3 tap(texture2d<float> picture, sampler picture_sampler, float2 at, float2 texel, float flip) {
    return picture.sample(picture_sampler, turned(clamp((at + float2(0.5f)) * texel, float2(0.0f), float2(1.0f)), flip), level(0.0f)).xyz;
}

inline __attribute__((always_inline)) float fsr_luma(float3 c) {
    return c.z * 0.5f + (c.x * 0.5f + c.y);
}

inline __attribute__((always_inline)) float3 quadrant(float w, float l_a, float l_b, float l_c, float l_d, float l_e) {
    float dc = l_d - l_c;
    float cb = l_c - l_b;
    float len_x = max(abs(dc), abs(cb));
    len_x = 1.0f / max(len_x, 1e-6f);
    float dir_x = l_d - l_b;
    len_x = clamp(abs(dir_x) * len_x, 0.0f, 1.0f);
    len_x *= len_x;
    float ec = l_e - l_c;
    float ca = l_c - l_a;
    float len_y = max(abs(ec), abs(ca));
    len_y = 1.0f / max(len_y, 1e-6f);
    float dir_y = l_e - l_a;
    len_y = clamp(abs(dir_y) * len_y, 0.0f, 1.0f);
    len_y *= len_y;
    return float3(dir_x * w, dir_y * w, (len_x + len_y) * w);
}

inline __attribute__((always_inline)) float4 weighed(float2 off, float2 dir, float2 len, float lob, float clp, float3 c) {
    float2 v = float2(off.x * dir.x + off.y * dir.y, off.x * (-dir.y) + off.y * dir.x);
    v = v * len;
    float d2 = min(v.x * v.x + v.y * v.y, clp);
    float w_b = 2.0f / 5.0f * d2 - 1.0f;
    float w_a = lob * d2 - 1.0f;
    w_b *= w_b;
    w_a *= w_a;
    w_b = 25.0f / 16.0f * w_b - (25.0f / 16.0f - 1.0f);
    float w = w_b * w_a;
    return float4(c * w, w);
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant S1_Space& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    float2 s = corner_var.at;
    float2 t = turned(s, u.px.z);
    float2 o = u.px.xy;
    float3 b = picture.sample(picture_sampler, t + float2(0.0f, -o.y), level(0.0f)).xyz;
    float3 d = picture.sample(picture_sampler, t + float2(-o.x, 0.0f), level(0.0f)).xyz;
    float3 e = picture.sample(picture_sampler, t, level(0.0f)).xyz;
    float3 f = picture.sample(picture_sampler, t + float2(o.x, 0.0f), level(0.0f)).xyz;
    float3 h = picture.sample(picture_sampler, t + float2(0.0f, o.y), level(0.0f)).xyz;
    float b_l = b.z * 0.5f + (b.x * 0.5f + b.y);
    float d_l = d.z * 0.5f + (d.x * 0.5f + d.y);
    float e_l = e.z * 0.5f + (e.x * 0.5f + e.y);
    float f_l = f.z * 0.5f + (f.x * 0.5f + f.y);
    float h_l = h.z * 0.5f + (h.x * 0.5f + h.y);
    float nz = 0.25f * b_l + 0.25f * d_l + 0.25f * f_l + 0.25f * h_l - e_l;
    float range = max(max(max(b_l, d_l), max(e_l, f_l)), h_l) - min(min(min(b_l, d_l), min(e_l, f_l)), h_l);
    nz = clamp(abs(nz) / max(range, 1e-6f), 0.0f, 1.0f);
    nz = (-0.5f) * nz + 1.0f;
    float3 mn4 = min(min(b, d), min(f, h));
    float3 mx4 = max(max(b, d), max(f, h));
    float3 hit_min = min(mn4, e) / max(4.0f * mx4, float3(1e-6f));
    float3 hit_max = (float3(1.0f) - max(mx4, e)) / min(4.0f * mn4 - float3(4.0f), float3(-1e-6f));
    float3 lobe_rgb = max(-hit_min, hit_max);
    float lobe = max(-(0.25f - 1.0f / 16.0f), min(max(max(lobe_rgb.x, lobe_rgb.y), lobe_rgb.z), 0.0f)) * u.p0.x;
    lobe *= nz;
    float rcp_l = 1.0f / (4.0f * lobe + 1.0f);
    float3 c = (lobe * b + lobe * d + lobe * h + lobe * f + e) * rcp_l;
    return float4(c, 1.0f);
}
)");

} // namespace fsr_rcas

} // namespace nemi::render::prisma_edges
