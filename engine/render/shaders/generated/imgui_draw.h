// Made by tools/fledge/shaders.py from imgui_draw.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::imgui_draw {

inline constexpr const char* kVertex = R"(
struct Window {
    mat4x4 projection;
    vec4 params;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec4 tint;
};
layout(std140) uniform U0 { Window u0; };

layout(location = 0) in vec2 _p2vs_location0;
layout(location = 1) in vec2 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
smooth out vec2 _vs2fs_location0;
smooth out vec4 _vs2fs_location1;

void main() {
    vec2 at = _p2vs_location0;
    vec2 uv = _p2vs_location1;
    vec4 tint = _p2vs_location2;
    mat4x4 _e5 = u0.projection;
    Corner _tmp_return = Corner((_e5 * vec4(at, 0.0, 1.0)), uv, tint);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.tint;
    return;
}
)";

inline constexpr const char* kFragment = R"(
#if NEMI_HDR
struct Window {
    mat4x4 projection;
    vec4 params;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec4 tint;
};
layout(std140) uniform U0 { Window u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

vec4 shown(vec4 c) {
    {
        vec3 display_1_ = c.xyz;
        vec3 c_2_ = max(display_1_, vec3(0.0));
        vec3 low_3_ = (c_2_ / vec3(12.92));
        vec3 high_4_ = pow(((c_2_ + vec3(0.055)) / vec3(1.055)), vec3(2.4));
        return vec4(vec3(((c_2_.x <= 0.04045) ? low_3_.x : high_4_.x), ((c_2_.y <= 0.04045) ? low_3_.y : high_4_.y), ((c_2_.z <= 0.04045) ? low_3_.z : high_4_.z)), c.w);
    }
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    vec4 t = texture(tex0, vec2(corner.uv));
    float _e14 = u0.params.x;
    vec4 _e19 = shown((corner.tint * ((_e14 > 0.5) ? vec4(1.0, 1.0, 1.0, t.x) : t)));
    _fs2p_location0 = _e19;
    return;
}
#else
struct Window {
    mat4x4 projection;
    vec4 params;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec4 tint;
};
layout(std140) uniform U0 { Window u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

vec4 shown(vec4 c) {
    return c;
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    vec4 t = texture(tex0, vec2(corner.uv));
    float _e14 = u0.params.x;
    vec4 _e19 = shown((corner.tint * ((_e14 > 0.5) ? vec4(1.0, 1.0, 1.0, t.x) : t)));
    _fs2p_location0 = _e19;
    return;
}
#endif
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if NEMI_HDR
struct Window {
    float4x4 projection;
    float4 params;
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float4 tint [[user(locn1)]];
};

struct vs_main_in {
    float2 at [[attribute(0)]];
    float2 uv [[attribute(1)]];
    float4 tint [[attribute(2)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]], constant Window& window [[buffer(1)]]) {
    float2 at = in_.at;
    float2 uv = in_.uv;
    float4 tint = in_.tint;
    return Corner{window.projection * float4(at, 0.0f, 1.0f), uv, tint};
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float4 shown(float4 c) {
    {
        return float4(from_srgb(c.xyz), c.w);
    }
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Window& window [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    float4 t = picture.sample(picture_sampler, corner.uv);
    return shown(corner.tint * select(t, float4(1.0f, 1.0f, 1.0f, t.x), window.params.x > 0.5f));
}
#else
struct Window {
    float4x4 projection;
    float4 params;
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float4 tint [[user(locn1)]];
};

struct vs_main_in {
    float2 at [[attribute(0)]];
    float2 uv [[attribute(1)]];
    float4 tint [[attribute(2)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]], constant Window& window [[buffer(1)]]) {
    float2 at = in_.at;
    float2 uv = in_.uv;
    float4 tint = in_.tint;
    return Corner{window.projection * float4(at, 0.0f, 1.0f), uv, tint};
}

inline __attribute__((always_inline)) float4 shown(float4 c) {
    return c;
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Window& window [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    float4 t = picture.sample(picture_sampler, corner.uv);
    return shown(corner.tint * select(t, float4(1.0f, 1.0f, 1.0f, t.x), window.params.x > 0.5f));
}
#endif
)");

} // namespace nemi::render::imgui_draw
