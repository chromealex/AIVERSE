// Made by tools/fledge/shaders.py from particle_quads.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::particle_quads {

inline constexpr const char* kVertex = R"(
struct S1_Corner {
    vec4 position;
    vec2 uv;
    vec4 colour;
};
struct S1_View {
    mat4x4 projection;
    vec4 fog;
    vec4 camera;
    vec4 look;
};
layout(std140) uniform U0 { S1_View u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec2 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
smooth out vec2 _vs2fs_location0;
smooth out vec4 _vs2fs_location1;

void main() {
    vec3 at = _p2vs_location0;
    vec2 uv = _p2vs_location1;
    vec4 tint = _p2vs_location2;
    S1_View view = u0;
    mat4x4 projection_4_ = view.projection;
    vec4 fog_10_ = view.fog;
    vec4 camera_11_ = view.camera;
    vec4 look_12_ = view.look;
    float f_13_ = (1.0 - exp((-(length((at - camera_11_.xyz))) * fog_10_.w)));
    vec3 into_14_ = mix((fog_10_.xyz * mix(1.0, tint.w, look_12_.y)), vec3(1.0), look_12_.z);
    S1_Corner _tmp_return = S1_Corner((projection_4_ * vec4(at, 1.0)), uv, vec4(mix(tint.xyz, into_14_, (f_13_ * (1.0 - look_12_.x))), (tint.w * (1.0 - (f_13_ * look_12_.x)))));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.colour;
    return;
}
)";

inline constexpr const char* kFragment = R"(
#if NEMI_HDR
precision mediump float;

struct S1_Corner {
    vec4 position;
    vec2 uv;
    vec4 colour;
};
struct S1_View {
    highp mat4x4 projection;
    highp vec4 fog;
    highp vec4 camera;
    highp vec4 look;
};
layout(std140) uniform U0 { S1_View u0; };

uniform mediump sampler2D tex0;

smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

vec3 from_srgb(vec3 display) {
    vec3 c_1 = max(display, vec3(0.0));
    vec3 low = (c_1 / vec3(12.92));
    vec3 high = pow(((c_1 + vec3(0.055)) / vec3(1.055)), vec3(2.4));
    return vec3(((c_1.x <= 0.04045) ? low.x : high.x), ((c_1.y <= 0.04045) ? low.y : high.y), ((c_1.z <= 0.04045) ? low.z : high.z));
}

vec4 shown(vec4 c, vec4 look) {
    if ((look.y > 0.5)) {
        vec3 _e12 = from_srgb((c.xyz / vec3(max(c.w, 0.0001))));
        return vec4((_e12 * c.w), c.w);
    }
    vec3 _e18 = from_srgb(c.xyz);
    return vec4(_e18, c.w);
}

void main() {
    S1_Corner corner_var = S1_Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    vec4 _e4 = texture(tex0, vec2(corner_var.uv));
    vec4 _e9 = u0.look;
    vec4 _e10 = shown((_e4 * corner_var.colour), _e9);
    _fs2p_location0 = _e10;
    return;
}
#else
precision mediump float;

struct S1_Corner {
    vec4 position;
    vec2 uv;
    vec4 colour;
};
struct S1_View {
    highp mat4x4 projection;
    highp vec4 fog;
    highp vec4 camera;
    highp vec4 look;
};
layout(std140) uniform U0 { S1_View u0; };

uniform mediump sampler2D tex0;

smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

vec4 shown(vec4 c, vec4 look) {
    {
        return c;
    }
}

void main() {
    S1_Corner corner_var = S1_Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    vec4 _e4 = texture(tex0, vec2(corner_var.uv));
    vec4 _e9 = u0.look;
    vec4 _e10 = shown((_e4 * corner_var.colour), _e9);
    _fs2p_location0 = _e10;
    return;
}
#endif
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if NEMI_HDR
struct S1_Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float4 colour [[user(locn1)]];
};

struct S1_View {
    float4x4 projection;
    float4 fog;
    float4 camera;
    float4 look;
};

inline __attribute__((always_inline)) float4 fogged(float4 c, float3 at, float4 fog, float4 camera, float4 look) {
    float f = 1.0f - exp((-length(at - camera.xyz)) * fog.w);
    float3 into = mix(fog.xyz * mix(1.0f, c.w, look.y), float3(1.0f), look.z);
    return float4(mix(c.xyz, into, f * (1.0f - look.x)), c.w * (1.0f - f * look.x));
}

inline __attribute__((always_inline)) S1_Corner corner(float3 at, float2 uv, float4 c, float4x4 projection, float4 fog, float4 camera, float4 look) {
    return S1_Corner{projection * float4(at, 1.0f), uv, fogged(c, at, fog, camera, look)};
}

struct vs_main_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(1)]];
    float4 tint [[attribute(2)]];
};

vertex S1_Corner vs_main(vs_main_in in_ [[stage_in]], constant S1_View& view [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    float4 tint = in_.tint;
    return corner(at, uv, tint, view.projection, view.fog, view.camera, view.look);
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float4 shown(float4 c, float4 look) {
    if (look.y > 0.5f) {
        return float4(from_srgb(c.xyz / max(c.w, 0.0001f)) * c.w, c.w);
    }
    return float4(from_srgb(c.xyz), c.w);
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant S1_View& view [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    return shown(picture.sample(picture_sampler, corner_var.uv) * corner_var.colour, view.look);
}
#else
struct S1_Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float4 colour [[user(locn1)]];
};

struct S1_View {
    float4x4 projection;
    float4 fog;
    float4 camera;
    float4 look;
};

inline __attribute__((always_inline)) float4 fogged(float4 c, float3 at, float4 fog, float4 camera, float4 look) {
    float f = 1.0f - exp((-length(at - camera.xyz)) * fog.w);
    float3 into = mix(fog.xyz * mix(1.0f, c.w, look.y), float3(1.0f), look.z);
    return float4(mix(c.xyz, into, f * (1.0f - look.x)), c.w * (1.0f - f * look.x));
}

inline __attribute__((always_inline)) S1_Corner corner(float3 at, float2 uv, float4 c, float4x4 projection, float4 fog, float4 camera, float4 look) {
    return S1_Corner{projection * float4(at, 1.0f), uv, fogged(c, at, fog, camera, look)};
}

struct vs_main_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(1)]];
    float4 tint [[attribute(2)]];
};

vertex S1_Corner vs_main(vs_main_in in_ [[stage_in]], constant S1_View& view [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    float4 tint = in_.tint;
    return corner(at, uv, tint, view.projection, view.fog, view.camera, view.look);
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float4 shown(float4 c, float4 look) {
    {
        return c;
    }
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant S1_View& view [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    return shown(picture.sample(picture_sampler, corner_var.uv) * corner_var.colour, view.look);
}
#endif
)");

} // namespace nemi::render::particle_quads
