// Made by tools/fledge/shaders.py from particle_sources.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::particle_sources {

inline constexpr const char* kVertex = R"(
struct S1_Corner {
    vec4 position;
    vec2 uv;
    vec4 colour;
};
struct View {
    mat4x4 projection;
    vec4 fog;
    vec4 camera;
    vec4 look;
    vec4 right;
    vec4 up;
    vec4 sources[16];
    vec4 tints[16];
};
layout(std140) uniform U0 { View u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec2 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
layout(location = 4) in vec4 _p2vs_location4;
smooth out vec2 _vs2fs_location0;
smooth out vec4 _vs2fs_location1;

void main() {
    vec3 at = _p2vs_location0;
    vec2 uv = _p2vs_location1;
    vec4 tint = _p2vs_location2;
    vec4 source = _p2vs_location4;
    vec4 c = vec4(0.0);
    int k = 0;
    c = tint;
    float _e8 = u0.look.w;
    int k_end1_ = min(int(_e8), 16);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e44 = k;
            k = (_e44 + 1);
        }
        loop_init = false;
        int _e14 = k;
        if ((_e14 < k_end1_)) {
        } else {
            break;
        }
        {
            int _e18 = k;
            vec4 b_3_ = u0.sources[_e18];
            if (((((source.x == b_3_.x) && (source.y == b_3_.y)) && (source.z == b_3_.z)) && (source.w == b_3_.w))) {
                vec4 _e36 = c;
                int _e39 = k;
                vec4 _e41 = u0.tints[_e39];
                c = (_e36 * _e41);
                break;
            }
        }
    }
    vec4 c_11_ = c;
    mat4x4 projection_7_ = u0.projection;
    vec4 fog_13_ = u0.fog;
    vec4 camera_14_ = u0.camera;
    vec4 look_15_ = u0.look;
    float f_16_ = (1.0 - exp((-(length((at - camera_14_.xyz))) * fog_13_.w)));
    vec3 into_17_ = mix((fog_13_.xyz * mix(1.0, c_11_.w, look_15_.y)), vec3(1.0), look_15_.z);
    S1_Corner _tmp_return = S1_Corner((projection_7_ * vec4(at, 1.0)), uv, vec4(mix(c_11_.xyz, into_17_, (f_16_ * (1.0 - look_15_.x))), (c_11_.w * (1.0 - (f_16_ * look_15_.x)))));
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
struct View {
    highp mat4x4 projection;
    highp vec4 fog;
    highp vec4 camera;
    highp vec4 look;
    highp vec4 right;
    highp vec4 up;
    highp vec4 sources[16];
    highp vec4 tints[16];
};
layout(std140) uniform U0 { View u0; };

uniform mediump sampler2D tex0;

smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

vec3 from_srgb(vec3 display) {
    vec3 c_2 = max(display, vec3(0.0));
    vec3 low = (c_2 / vec3(12.92));
    vec3 high = pow(((c_2 + vec3(0.055)) / vec3(1.055)), vec3(2.4));
    return vec3(((c_2.x <= 0.04045) ? low.x : high.x), ((c_2.y <= 0.04045) ? low.y : high.y), ((c_2.z <= 0.04045) ? low.z : high.z));
}

vec4 shown(vec4 c_1, vec4 look) {
    if ((look.y > 0.5)) {
        vec3 _e12 = from_srgb((c_1.xyz / vec3(max(c_1.w, 0.0001))));
        return vec4((_e12 * c_1.w), c_1.w);
    }
    vec3 _e18 = from_srgb(c_1.xyz);
    return vec4(_e18, c_1.w);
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
struct View {
    highp mat4x4 projection;
    highp vec4 fog;
    highp vec4 camera;
    highp vec4 look;
    highp vec4 right;
    highp vec4 up;
    highp vec4 sources[16];
    highp vec4 tints[16];
};
layout(std140) uniform U0 { View u0; };

uniform mediump sampler2D tex0;

smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

vec4 shown(vec4 c_1, vec4 look) {
    {
        return c_1;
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

struct View {
    float4x4 projection;
    float4 fog;
    float4 camera;
    float4 look;
    float4 right;
    float4 up;
    float4 sources[16];
    float4 tints[16];
};

inline __attribute__((always_inline)) bool same(float4 a, float4 b) {
    return (((a.x == b.x) && (a.y == b.y)) && (a.z == b.z)) && (a.w == b.w);
}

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
    float4 source [[attribute(4)]];
};

vertex S1_Corner vs_main(vs_main_in in_ [[stage_in]], constant View& view [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    float4 tint = in_.tint;
    float4 source = in_.source;
    float4 c = tint;
    for (int k = 0, k_end1 = min(int(view.look.w), 16); k < k_end1; k++) {
        if (same(source, view.sources[k])) {
            c = c * view.tints[k];
            break;
        }
    }
    return corner(at, uv, c, view.projection, view.fog, view.camera, view.look);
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

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant View& view [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    return shown(picture.sample(picture_sampler, corner_var.uv) * corner_var.colour, view.look);
}
#else
struct S1_Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float4 colour [[user(locn1)]];
};

struct View {
    float4x4 projection;
    float4 fog;
    float4 camera;
    float4 look;
    float4 right;
    float4 up;
    float4 sources[16];
    float4 tints[16];
};

inline __attribute__((always_inline)) bool same(float4 a, float4 b) {
    return (((a.x == b.x) && (a.y == b.y)) && (a.z == b.z)) && (a.w == b.w);
}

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
    float4 source [[attribute(4)]];
};

vertex S1_Corner vs_main(vs_main_in in_ [[stage_in]], constant View& view [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    float4 tint = in_.tint;
    float4 source = in_.source;
    float4 c = tint;
    for (int k = 0, k_end1 = min(int(view.look.w), 16); k < k_end1; k++) {
        if (same(source, view.sources[k])) {
            c = c * view.tints[k];
            break;
        }
    }
    return corner(at, uv, c, view.projection, view.fog, view.camera, view.look);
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

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant View& view [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    return shown(picture.sample(picture_sampler, corner_var.uv) * corner_var.colour, view.look);
}
#endif
)");

} // namespace nemi::render::particle_sources
