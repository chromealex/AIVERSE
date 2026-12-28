// Made by tools/fledge/shaders.py from prisma_exposure.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::prisma_exposure {

namespace light {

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
struct Meter {
    vec4 px;
    vec4 p0_;
    vec4 sun;
    vec4 region;
    vec4 region_box;
};
layout(std140) uniform U0 { Meter u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

void main() {
    S1_Corner corner_var = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec4 weights = vec4(0.0);
    vec4 inside = vec4(0.0);
    Meter u = u0;
    vec2 s = corner_var.at;
    vec2 _e6 = turned(s, u.px.z);
    vec2 t = (u.px.xy * 0.5);
    vec2 q0_ = clamp((_e6 + vec2(-(t.x), -(t.y))), vec2(0.0), vec2(1.0));
    vec2 q1_ = clamp((_e6 + vec2(t.x, -(t.y))), vec2(0.0), vec2(1.0));
    vec2 q2_ = clamp((_e6 + vec2(-(t.x), t.y)), vec2(0.0), vec2(1.0));
    vec2 q3_ = clamp((_e6 + vec2(t.x, t.y)), vec2(0.0), vec2(1.0));
    vec4 _e54 = textureLod(tex0, vec2(q0_), 0.0);
    vec3 a = max(_e54.xyz, vec3(0.0));
    vec4 _e62 = textureLod(tex0, vec2(q1_), 0.0);
    vec3 b_2 = max(_e62.xyz, vec3(0.0));
    vec4 _e70 = textureLod(tex0, vec2(q2_), 0.0);
    vec3 c = max(_e70.xyz, vec3(0.0));
    vec4 _e78 = textureLod(tex0, vec2(q3_), 0.0);
    vec3 d = max(_e78.xyz, vec3(0.0));
    vec4 luminance = vec4(dot(a, vec3(0.2126, 0.7152, 0.0722)), dot(b_2, vec3(0.2126, 0.7152, 0.0722)), dot(c, vec3(0.2126, 0.7152, 0.0722)), dot(d, vec3(0.2126, 0.7152, 0.0722)));
    vec4 log_l = clamp(log2(max(luminance, vec4(0.0001))), vec4(u.sun.x), vec4(max(u.sun.x, u.sun.y)));
    float radius = max(u.p0_.y, 0.05);
    vec2 center = vec2(0.5, 0.5);
    vec2 d0_ = ((q0_ - center) / vec2(radius));
    vec2 d1_ = ((q1_ - center) / vec2(radius));
    vec2 d2_ = ((q2_ - center) / vec2(radius));
    vec2 d3_ = ((q3_ - center) / vec2(radius));
    weights = mix(vec4(1.0), vec4(exp((-2.0 * dot(d0_, d0_))), exp((-2.0 * dot(d1_, d1_))), exp((-2.0 * dot(d2_, d2_))), exp((-2.0 * dot(d3_, d3_)))), clamp(u.p0_.x, 0.0, 1.0));
    float reject = clamp(u.p0_.z, 0.0, 0.95);
    if ((reject > 0.0)) {
        vec4 t_1 = smoothstep(vec4(u.sun.z), vec4((u.sun.z + max(u.sun.w, 0.1))), log_l);
        vec4 _e182 = weights;
        weights = (_e182 * (vec4(1.0) - (t_1 * reject)));
    }
    if ((u.region.z > 0.0)) {
        float aspect = (u.px.y / max(u.px.x, 1e-6));
        vec2 ar = vec2(aspect, 1.0);
        vec2 rc = u.region.xy;
        if ((u.region_box.z > 0.5)) {
            vec2 half_size = max(u.region_box.xy, vec2(0.01));
            vec2 _e217 = turned(q0_, u.px.z);
            vec2 b0_ = (abs((_e217 - rc)) - half_size);
            vec2 _e223 = turned(q1_, u.px.z);
            vec2 b1_ = (abs((_e223 - rc)) - half_size);
            vec2 _e229 = turned(q2_, u.px.z);
            vec2 b2_ = (abs((_e229 - rc)) - half_size);
            vec2 _e235 = turned(q3_, u.px.z);
            vec2 b3_ = (abs((_e235 - rc)) - half_size);
            vec4 signed_distance = vec4(max((b0_.x * aspect), b0_.y), max((b1_.x * aspect), b1_.y), max((b2_.x * aspect), b2_.y), max((b3_.x * aspect), b3_.y));
            inside = (vec4(1.0) - smoothstep(vec4(0.0), vec4(max(u.region.w, 0.001)), signed_distance));
        } else {
            vec2 _e269 = turned(q0_, u.px.z);
            vec2 _e275 = turned(q1_, u.px.z);
            vec2 _e281 = turned(q2_, u.px.z);
            vec2 _e287 = turned(q3_, u.px.z);
            vec4 distance_ = vec4(length(((_e269 - rc) * ar)), length(((_e275 - rc) * ar)), length(((_e281 - rc) * ar)), length(((_e287 - rc) * ar)));
            inside = (vec4(1.0) - smoothstep(vec4(u.region.z), vec4((u.region.z + max(u.region.w, 0.001))), distance_));
        }
        vec4 _e307 = weights;
        vec4 _e316 = inside;
        weights = (_e307 * mix(vec4(clamp(u.p0_.w, 0.02, 1.0)), vec4(1.0), _e316));
    }
    vec4 _e319 = weights;
    float _e324 = weights.x;
    float _e326 = weights.y;
    float _e329 = weights.z;
    float _e332 = weights.w;
    _fs2p_location0 = vec4((dot(log_l, _e319) * 0.25), ((((_e324 + _e326) + _e329) + _e332) * 0.25), 0.0, 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct Meter {
    float4 px;
    float4 p0;
    float4 sun;
    float4 region;
    float4 region_box;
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

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant Meter& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    float2 s = corner_var.at;
    float2 uv = turned(s, u.px.z);
    float2 t = u.px.xy * 0.5f;
    float2 q0 = clamp(uv + float2(-t.x, -t.y), float2(0.0f), float2(1.0f));
    float2 q1 = clamp(uv + float2(t.x, -t.y), float2(0.0f), float2(1.0f));
    float2 q2 = clamp(uv + float2(-t.x, t.y), float2(0.0f), float2(1.0f));
    float2 q3 = clamp(uv + float2(t.x, t.y), float2(0.0f), float2(1.0f));
    float3 a = max(picture.sample(picture_sampler, q0, level(0.0f)).xyz, float3(0.0f));
    float3 b = max(picture.sample(picture_sampler, q1, level(0.0f)).xyz, float3(0.0f));
    float3 c = max(picture.sample(picture_sampler, q2, level(0.0f)).xyz, float3(0.0f));
    float3 d = max(picture.sample(picture_sampler, q3, level(0.0f)).xyz, float3(0.0f));
    float4 luminance = float4(dot(a, float3(0.2126f, 0.7152f, 0.0722f)), dot(b, float3(0.2126f, 0.7152f, 0.0722f)), dot(c, float3(0.2126f, 0.7152f, 0.0722f)), dot(d, float3(0.2126f, 0.7152f, 0.0722f)));
    float4 log_l = clamp(log2(max(luminance, float4(0.0001f))), float4(u.sun.x), float4(max(u.sun.x, u.sun.y)));
    float radius = max(u.p0.y, 0.05f);
    float2 center = float2(0.5f, 0.5f);
    float2 d0 = (q0 - center) / radius;
    float2 d1 = (q1 - center) / radius;
    float2 d2 = (q2 - center) / radius;
    float2 d3 = (q3 - center) / radius;
    float4 weights = mix(float4(1.0f), float4(exp((-2.0f) * dot(d0, d0)), exp((-2.0f) * dot(d1, d1)), exp((-2.0f) * dot(d2, d2)), exp((-2.0f) * dot(d3, d3))), clamp(u.p0.x, 0.0f, 1.0f));
    float reject = clamp(u.p0.z, 0.0f, 0.95f);
    if (reject > 0.0f) {
        float4 t = smoothstep(float4(u.sun.z), float4(u.sun.z + max(u.sun.w, 0.1f)), log_l);
        weights = weights * (float4(1.0f) - t * reject);
    }
    if (u.region.z > 0.0f) {
        float aspect = u.px.y / max(u.px.x, 1e-6f);
        float2 ar = float2(aspect, 1.0f);
        float2 rc = u.region.xy;
        float4 inside = float4(0.0f);
        if (u.region_box.z > 0.5f) {
            float2 half_size = max(u.region_box.xy, float2(0.01f));
            float2 b0 = abs(turned(q0, u.px.z) - rc) - half_size;
            float2 b1 = abs(turned(q1, u.px.z) - rc) - half_size;
            float2 b2 = abs(turned(q2, u.px.z) - rc) - half_size;
            float2 b3 = abs(turned(q3, u.px.z) - rc) - half_size;
            float4 signed_distance = float4(max(b0.x * aspect, b0.y), max(b1.x * aspect, b1.y), max(b2.x * aspect, b2.y), max(b3.x * aspect, b3.y));
            inside = float4(1.0f) - smoothstep(float4(0.0f), float4(max(u.region.w, 0.001f)), signed_distance);
        } else {
            float4 distance_ = float4(length((turned(q0, u.px.z) - rc) * ar), length((turned(q1, u.px.z) - rc) * ar), length((turned(q2, u.px.z) - rc) * ar), length((turned(q3, u.px.z) - rc) * ar));
            inside = float4(1.0f) - smoothstep(float4(u.region.z), float4(u.region.z + max(u.region.w, 0.001f)), distance_);
        }
        weights = weights * mix(float4(clamp(u.p0.w, 0.02f, 1.0f)), float4(1.0f), inside);
    }
    return float4(dot(log_l, weights) * 0.25f, (weights.x + weights.y + weights.z + weights.w) * 0.25f, 0.0f, 1.0f);
}
)");

} // namespace light

namespace reduce {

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
    vec2 t = (u.px.xy * 0.5);
    vec4 _e25 = textureLod(tex0, vec2(clamp((_e6 + vec2(-(t.x), -(t.y))), vec2(0.0), vec2(1.0))), 0.0);
    vec2 a = _e25.xy;
    vec4 _e40 = textureLod(tex0, vec2(clamp((_e6 + vec2(t.x, -(t.y))), vec2(0.0), vec2(1.0))), 0.0);
    vec2 b_2 = _e40.xy;
    vec4 _e55 = textureLod(tex0, vec2(clamp((_e6 + vec2(-(t.x), t.y)), vec2(0.0), vec2(1.0))), 0.0);
    vec2 c = _e55.xy;
    vec4 _e69 = textureLod(tex0, vec2(clamp((_e6 + vec2(t.x, t.y)), vec2(0.0), vec2(1.0))), 0.0);
    vec2 d = _e69.xy;
    vec2 mean = ((((a + b_2) + c) + d) * 0.25);
    _fs2p_location0 = vec4(mean.x, mean.y, 0.0, 1.0);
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
    float2 t = u.px.xy * 0.5f;
    float2 a = picture.sample(picture_sampler, clamp(uv + float2(-t.x, -t.y), float2(0.0f), float2(1.0f)), level(0.0f)).xy;
    float2 b = picture.sample(picture_sampler, clamp(uv + float2(t.x, -t.y), float2(0.0f), float2(1.0f)), level(0.0f)).xy;
    float2 c = picture.sample(picture_sampler, clamp(uv + float2(-t.x, t.y), float2(0.0f), float2(1.0f)), level(0.0f)).xy;
    float2 d = picture.sample(picture_sampler, clamp(uv + float2(t.x, t.y), float2(0.0f), float2(1.0f)), level(0.0f)).xy;
    float2 mean = (a + b + c + d) * 0.25f;
    return float4(mean.x, mean.y, 0.0f, 1.0f);
}
)");

} // namespace reduce

namespace adapt {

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

void main() {
    S1_Corner corner_var_2 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    float ev = 0.0;
    Pass u = u0;
    vec2 s = corner_var_2.at;
    vec4 _e9 = textureLod(tex0, vec2(vec2(0.5)), 0.0);
    vec2 weighted = _e9.xy;
    float log_l = (weighted.x / max(weighted.y, 1e-7));
    ev = ((log2(max(u.sun.x, 0.0001)) - log_l) + u.sun.w);
    float _e26 = ev;
    if ((_e26 > u.px.y)) {
        float _e32 = ev;
        ev = (u.px.y + ((_e32 - u.px.y) * (1.0 - clamp(u.px.x, 0.0, 1.0))));
    }
    float _e45 = ev;
    ev = clamp(_e45, u.sun.y, u.sun.z);
    float _e51 = ev;
    float target = exp2(_e51);
    vec4 _e58 = textureLod(tex1, vec2(vec2(0.5)), 0.0);
    float previous = max(_e58.x, 0.0001);
    float rate = ((target > previous) ? u.p0_.y : u.p0_.z);
    float alpha = (1.0 - exp((-(max(u.p0_.x, 0.0)) * max(rate, 0.0))));
    float result = ((u.p0_.w > 0.5) ? mix(previous, target, alpha) : target);
    _fs2p_location0 = vec4(result, 0.0, 0.0, 1.0);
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

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant Pass& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> before [[texture(1)]], sampler before_sampler [[sampler(1)]]) {
    float2 s = corner_var.at;
    float2 weighted = picture.sample(picture_sampler, float2(0.5f), level(0.0f)).xy;
    float log_l = weighted.x / max(weighted.y, 1e-7f);
    float ev = log2(max(u.sun.x, 0.0001f)) - log_l + u.sun.w;
    if (ev > u.px.y) {
        ev = u.px.y + (ev - u.px.y) * (1.0f - clamp(u.px.x, 0.0f, 1.0f));
    }
    ev = clamp(ev, u.sun.y, u.sun.z);
    float target = exp2(ev);
    float previous = max(before.sample(before_sampler, float2(0.5f), level(0.0f)).x, 0.0001f);
    float rate = select(u.p0.z, u.p0.y, target > previous);
    float alpha = 1.0f - exp((-max(u.p0.x, 0.0f)) * max(rate, 0.0f));
    float result = select(target, mix(previous, target, alpha), u.p0.w > 0.5f);
    return float4(result, 0.0f, 0.0f, 1.0f);
}
)");

} // namespace adapt

namespace histogram {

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

void main() {
    S1_Corner corner_var_3 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    float weight = 0.0;
    float log_sum = 0.0;
    int y = 0;
    int x = 0;
    S1_Space u = u0;
    vec2 s = corner_var_3.at;
    float bin = floor((s.x * 64.0));
    float lo = u.p0_.z;
    float span = max((u.p0_.w - u.p0_.z), 0.001);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e82 = y;
            y = (_e82 + 1);
        }
        loop_init = false;
        int _e24 = y;
        if ((_e24 < 64)) {
        } else {
            break;
        }
        {
            int _e26 = y;
            if ((float(_e26) >= u.p0_.y)) {
                break;
            }
            x = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e79 = x;
                    x = (_e79 + 1);
                }
                loop_init_1 = false;
                int _e34 = x;
                if ((_e34 < 64)) {
                } else {
                    break;
                }
                {
                    int _e36 = x;
                    if ((float(_e36) >= u.p0_.x)) {
                        break;
                    }
                    int _e41 = x;
                    int _e43 = y;
                    vec2 q = ((vec2(float(_e41), float(_e43)) + vec2(0.5)) / u.p0_.xy);
                    vec4 _e55 = textureLod(tex0, vec2(q), 0.0);
                    vec2 v = _e55.xy;
                    if ((v.y <= 1e-7)) {
                        continue;
                    }
                    float log_l = (v.x / v.y);
                    float b_2 = clamp(floor((((log_l - lo) / span) * 64.0)), 0.0, 63.0);
                    if ((b_2 == bin)) {
                        float _e72 = weight;
                        weight = (_e72 + v.y);
                        float _e75 = log_sum;
                        log_sum = (_e75 + v.x);
                    }
                }
            }
        }
    }
    float _e84 = weight;
    float _e85 = log_sum;
    _fs2p_location0 = vec4(_e84, _e85, 0.0, 1.0);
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

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant S1_Space& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    float2 s = corner_var.at;
    float bin = floor(s.x * 64.0f);
    float lo = u.p0.z;
    float span = max(u.p0.w - u.p0.z, 0.001f);
    float weight = float(0.0f);
    float log_sum = float(0.0f);
    for (int y = 0, y_end1 = 64; y < y_end1; y++) {
        if (float(y) >= u.p0.y) {
            break;
        }
        for (int x = 0, x_end2 = 64; x < x_end2; x++) {
            if (float(x) >= u.p0.x) {
                break;
            }
            float2 q = (float2(float(x), float(y)) + float2(0.5f)) / u.p0.xy;
            float2 v = picture.sample(picture_sampler, q, level(0.0f)).xy;
            if (v.y <= 1e-7f) {
                continue;
            }
            float log_l = v.x / v.y;
            float b = clamp(floor((log_l - lo) / span * 64.0f), 0.0f, 63.0f);
            if (b == bin) {
                weight += v.y;
                log_sum += v.x;
            }
        }
    }
    return float4(weight, log_sum, 0.0f, 1.0f);
}
)");

} // namespace histogram

namespace percentiles {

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

void main() {
    S1_Corner corner_var_4 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    float total = 0.0;
    float all_log = 0.0;
    int b = 0;
    float cum = 0.0;
    float sum_log = 0.0;
    float sum_w = 0.0;
    int b_1 = 0;
    S1_Space u = u0;
    vec2 s = corner_var_4.at;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e33 = b;
            b = (_e33 + 1);
        }
        loop_init = false;
        int _e11 = b;
        if ((_e11 < 64)) {
        } else {
            break;
        }
        {
            int _e15 = b;
            vec4 _e24 = textureLod(tex0, vec2(vec2(((float(_e15) + 0.5) / 64.0), 0.5)), 0.0);
            vec2 v = _e24.xy;
            float _e26 = total;
            total = (_e26 + v.x);
            float _e29 = all_log;
            all_log = (_e29 + v.y);
        }
    }
    float _e35 = total;
    if ((_e35 <= 1e-7)) {
        _fs2p_location0 = vec4(0.0, 0.0, 0.0, 1.0);
        return;
    }
    float _e43 = total;
    float lo = (_e43 * clamp(min(u.p0_.x, u.p0_.y), 0.0, 1.0));
    float _e53 = total;
    float hi = (_e53 * clamp(max(u.p0_.x, u.p0_.y), 0.0, 1.0));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e112 = b_1;
            b_1 = (_e112 + 1);
        }
        loop_init_1 = false;
        int _e72 = b_1;
        if ((_e72 < 64)) {
        } else {
            break;
        }
        {
            int _e76 = b_1;
            vec4 _e85 = textureLod(tex0, vec2(vec2(((float(_e76) + 0.5) / 64.0), 0.5)), 0.0);
            vec2 v_1 = _e85.xy;
            if ((v_1.x > 0.0)) {
                float _e90 = cum;
                float _e94 = cum;
                float take = clamp((min((_e90 + v_1.x), hi) - max(_e94, lo)), 0.0, v_1.x);
                float _e100 = sum_log;
                sum_log = (_e100 + (take * (v_1.y / v_1.x)));
                float _e106 = sum_w;
                sum_w = (_e106 + take);
            }
            float _e108 = cum;
            cum = (_e108 + v_1.x);
        }
    }
    float _e114 = sum_w;
    if ((_e114 <= 1e-7)) {
        float _e117 = all_log;
        float _e118 = total;
        _fs2p_location0 = vec4((_e117 / _e118), 1.0, 0.0, 1.0);
        return;
    }
    float _e124 = sum_log;
    float _e125 = sum_w;
    _fs2p_location0 = vec4((_e124 / _e125), 1.0, 0.0, 1.0);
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

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant S1_Space& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    float2 s = corner_var.at;
    float total = float(0.0f);
    float all_log = float(0.0f);
    for (int b = 0, b_end3 = 64; b < b_end3; b++) {
        float2 v = picture.sample(picture_sampler, float2((float(b) + 0.5f) / 64.0f, 0.5f), level(0.0f)).xy;
        total += v.x;
        all_log += v.y;
    }
    if (total <= 1e-7f) {
        return float4(0.0f, 0.0f, 0.0f, 1.0f);
    }
    float lo = total * clamp(min(u.p0.x, u.p0.y), 0.0f, 1.0f);
    float hi = total * clamp(max(u.p0.x, u.p0.y), 0.0f, 1.0f);
    float cum = float(0.0f);
    float sum_log = float(0.0f);
    float sum_w = float(0.0f);
    for (int b = 0, b_end4 = 64; b < b_end4; b++) {
        float2 v = picture.sample(picture_sampler, float2((float(b) + 0.5f) / 64.0f, 0.5f), level(0.0f)).xy;
        if (v.x > 0.0f) {
            float take = clamp(min(cum + v.x, hi) - max(cum, lo), 0.0f, v.x);
            sum_log += take * (v.y / v.x);
            sum_w += take;
        }
        cum += v.x;
    }
    if (sum_w <= 1e-7f) {
        return float4(all_log / total, 1.0f, 0.0f, 1.0f);
    }
    return float4(sum_log / sum_w, 1.0f, 0.0f, 1.0f);
}
)");

} // namespace percentiles

} // namespace nemi::render::prisma_exposure
