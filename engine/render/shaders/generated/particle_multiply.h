// Made by tools/fledge/shaders.py from particle_multiply.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::particle_multiply {

inline constexpr const char* kVertex = R"(
struct S2_Corner {
    vec4 position;
    vec2 uv;
    vec4 colour;
};
struct S2_View {
    mat4x4 projection;
    vec4 fog;
    vec4 camera;
    vec4 look;
};
layout(std140) uniform U0 { S2_View u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec2 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
smooth out vec2 _vs2fs_location0;
smooth out vec4 _vs2fs_location1;

void main() {
    vec3 at = _p2vs_location0;
    vec2 uv = _p2vs_location1;
    vec4 tint = _p2vs_location2;
    S2_View view = u0;
    mat4x4 projection_4_ = view.projection;
    vec4 fog_10_ = view.fog;
    vec4 camera_11_ = view.camera;
    vec4 look_12_ = view.look;
    float f_13_ = (1.0 - exp((-(length((at - camera_11_.xyz))) * fog_10_.w)));
    vec3 into_14_ = mix((fog_10_.xyz * mix(1.0, tint.w, look_12_.y)), vec3(1.0), look_12_.z);
    S2_Corner _tmp_return = S2_Corner((projection_4_ * vec4(at, 1.0)), uv, vec4(mix(tint.xyz, into_14_, (f_13_ * (1.0 - look_12_.x))), (tint.w * (1.0 - (f_13_ * look_12_.x)))));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.colour;
    return;
}
)";

inline constexpr const char* kFragment = R"(
#if NEMI_HDR
precision mediump float;

struct S2_Corner {
    vec4 position;
    vec2 uv;
    vec4 colour;
};
uniform mediump sampler2D tex0;

smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    S2_Corner corner_var = S2_Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    vec3 rgb = vec3(0.0);
    vec4 _e4 = texture(tex0, vec2(corner_var.uv));
    vec4 c = (_e4 * corner_var.colour);
    rgb = c.xyz;
    {
        vec3 display_15_ = rgb;
        vec3 c_16_ = max(display_15_, vec3(0.0));
        vec3 low_17_ = (c_16_ / vec3(12.92));
        vec3 high_18_ = pow(((c_16_ + vec3(0.055)) / vec3(1.055)), vec3(2.4));
        rgb = vec3(((c_16_.x <= 0.04045) ? low_17_.x : high_18_.x), ((c_16_.y <= 0.04045) ? low_17_.y : high_18_.y), ((c_16_.z <= 0.04045) ? low_17_.z : high_18_.z));
    }
    vec3 _e46 = rgb;
    _fs2p_location0 = vec4(mix(vec3(1.0), _e46, c.w), c.w);
    return;
}
#else
precision mediump float;

struct S2_Corner {
    vec4 position;
    vec2 uv;
    vec4 colour;
};
uniform mediump sampler2D tex0;

smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    S2_Corner corner_var = S2_Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    vec3 rgb = vec3(0.0);
    vec4 _e4 = texture(tex0, vec2(corner_var.uv));
    vec4 c = (_e4 * corner_var.colour);
    rgb = c.xyz;
    vec3 _e12 = rgb;
    _fs2p_location0 = vec4(mix(vec3(1.0), _e12, c.w), c.w);
    return;
}
#endif
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if NEMI_HDR
struct S2_Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float4 colour [[user(locn1)]];
};

struct S2_View {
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

inline __attribute__((always_inline)) S2_Corner corner(float3 at, float2 uv, float4 c, float4x4 projection, float4 fog, float4 camera, float4 look) {
    return S2_Corner{projection * float4(at, 1.0f), uv, fogged(c, at, fog, camera, look)};
}

struct vs_main_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(1)]];
    float4 tint [[attribute(2)]];
};

vertex S2_Corner vs_main(vs_main_in in_ [[stage_in]], constant S2_View& view [[buffer(1)]]) {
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

fragment float4 fs_main(S2_Corner corner_var [[stage_in]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    float4 c = picture.sample(picture_sampler, corner_var.uv) * corner_var.colour;
    float3 rgb = c.xyz;
    {
        rgb = from_srgb(rgb);
    }
    return float4(mix(float3(1.0f), rgb, c.w), c.w);
}
#else
struct S2_Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float4 colour [[user(locn1)]];
};

struct S2_View {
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

inline __attribute__((always_inline)) S2_Corner corner(float3 at, float2 uv, float4 c, float4x4 projection, float4 fog, float4 camera, float4 look) {
    return S2_Corner{projection * float4(at, 1.0f), uv, fogged(c, at, fog, camera, look)};
}

struct vs_main_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(1)]];
    float4 tint [[attribute(2)]];
};

vertex S2_Corner vs_main(vs_main_in in_ [[stage_in]], constant S2_View& view [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    float4 tint = in_.tint;
    return corner(at, uv, tint, view.projection, view.fog, view.camera, view.look);
}

fragment float4 fs_main(S2_Corner corner_var [[stage_in]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    float4 c = picture.sample(picture_sampler, corner_var.uv) * corner_var.colour;
    float3 rgb = c.xyz;
    return float4(mix(float3(1.0f), rgb, c.w), c.w);
}
#endif
)");

} // namespace nemi::render::particle_multiply
