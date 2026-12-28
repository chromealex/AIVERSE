// Made by tools/fledge/shaders.py from ui_draw.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::ui_draw {

namespace plain {

inline constexpr const char* kVertex = R"(
struct Layer {
    mat4x4 place;
    vec4 move;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec4 tint;
};
layout(std140) uniform U0 { Layer u0; };

layout(location = 0) in vec2 _p2vs_location0;
layout(location = 1) in vec4 _p2vs_location1;
layout(location = 2) in vec2 _p2vs_location2;
smooth out vec2 _vs2fs_location0;
smooth out vec4 _vs2fs_location1;

vec2 turned(vec2 uv_2, float down) {
    return vec2(uv_2.x, ((down > 0.5) ? (1.0 - uv_2.y) : uv_2.y));
}

void main() {
    vec2 at = _p2vs_location0;
    vec4 tint = _p2vs_location1;
    vec2 uv = _p2vs_location2;
    Layer layer = u0;
    vec2 _e15 = turned(uv, layer.move.w);
    Corner _tmp_return = Corner((layer.place * vec4((at + layer.move.xy), 0.0, 1.0)), _e15, tint);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.tint;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    vec2 uv;
    vec4 tint;
};
uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

vec3 without_alpha(vec4 c) {
    if ((c.w <= 0.0)) {
        return vec3(0.0);
    }
    return (c.xyz / vec3(c.w));
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    vec4 _e5 = texture(tex0, vec2(corner.uv));
    vec4 c_3 = (corner.tint * _e5);
    vec3 _e7 = without_alpha(c_3);
    _fs2p_location0 = vec4(_e7, max(c_3.w, 0.0));
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Layer {
    float4x4 place;
    float4 move_;
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float4 tint [[user(locn1)]];
};

inline __attribute__((always_inline)) float2 turned(float2 uv, float down) {
    return float2(uv.x, select(uv.y, 1.0f - uv.y, down > 0.5f));
}

struct plain_vertex_in {
    float2 at [[attribute(0)]];
    float4 tint [[attribute(1)]];
    float2 uv [[attribute(2)]];
};

vertex Corner vs_main(plain_vertex_in in_ [[stage_in]], constant Layer& layer [[buffer(1)]]) {
    float2 at = in_.at;
    float4 tint = in_.tint;
    float2 uv = in_.uv;
    return Corner{layer.place * float4(at + layer.move_.xy, 0.0f, 1.0f), turned(uv, layer.move_.w), tint};
}

inline __attribute__((always_inline)) float3 without_alpha(float4 c) {
    if (c.w <= 0.0f) {
        return float3(0.0f);
    }
    return c.xyz / c.w;
}

fragment float4 fs_main(Corner corner [[stage_in]], texture2d<float> picture [[texture(0)]], sampler pixels [[sampler(0)]]) {
    float4 c = corner.tint * picture.sample(pixels, corner.uv);
    return float4(without_alpha(c), max(c.w, 0.0f));
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float4 light_of(float4 c) {
    return float4(from_srgb(clamp(without_alpha(c), float3(0.0f), float3(1.0f))) * c.w, c.w);
}

inline __attribute__((always_inline)) float3 to_srgb(float3 light) {
    float3 l = clamp(light, float3(0.0f), float3(1.0f));
    return mix(l * 12.92f, 1.055f * powr(l, float3(1.0f / 2.4f)) - 0.055f, step(float3(0.0031308f), l));
}
)");

} // namespace plain

namespace light {

inline constexpr const char* kVertex = R"(
struct Layer {
    mat4x4 place;
    vec4 move;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec4 tint;
};
layout(std140) uniform U0 { Layer u0; };

layout(location = 0) in vec2 _p2vs_location0;
layout(location = 1) in vec4 _p2vs_location1;
layout(location = 2) in vec2 _p2vs_location2;
smooth out vec2 _vs2fs_location0;
smooth out vec4 _vs2fs_location1;

vec2 turned(vec2 uv_2, float down) {
    return vec2(uv_2.x, ((down > 0.5) ? (1.0 - uv_2.y) : uv_2.y));
}

vec3 without_alpha(vec4 c) {
    if ((c.w <= 0.0)) {
        return vec3(0.0);
    }
    return (c.xyz / vec3(c.w));
}

vec3 from_srgb(vec3 display) {
    vec3 c_2 = max(display, vec3(0.0));
    vec3 low = (c_2 / vec3(12.92));
    vec3 high = pow(((c_2 + vec3(0.055)) / vec3(1.055)), vec3(2.4));
    return vec3(((c_2.x <= 0.04045) ? low.x : high.x), ((c_2.y <= 0.04045) ? low.y : high.y), ((c_2.z <= 0.04045) ? low.z : high.z));
}

vec4 light_of(vec4 c_1) {
    vec3 _e1 = without_alpha(c_1);
    vec3 _e7 = from_srgb(clamp(_e1, vec3(0.0), vec3(1.0)));
    return vec4((_e7 * c_1.w), c_1.w);
}

void main() {
    vec2 at_1 = _p2vs_location0;
    vec4 tint_1 = _p2vs_location1;
    vec2 uv_1 = _p2vs_location2;
    Layer layer = u0;
    vec2 _e15 = turned(uv_1, layer.move.w);
    vec4 _e16 = light_of(tint_1);
    Corner _tmp_return = Corner((layer.place * vec4((at_1 + layer.move.xy), 0.0, 1.0)), _e15, _e16);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.tint;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Layer {
    mat4x4 place;
    vec4 move;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec4 tint;
};
layout(std140) uniform U0 { Layer u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

vec3 without_alpha(vec4 c) {
    if ((c.w <= 0.0)) {
        return vec3(0.0);
    }
    return (c.xyz / vec3(c.w));
}

vec3 from_srgb(vec3 display) {
    vec3 c_2 = max(display, vec3(0.0));
    vec3 low = (c_2 / vec3(12.92));
    vec3 high = pow(((c_2 + vec3(0.055)) / vec3(1.055)), vec3(2.4));
    return vec3(((c_2.x <= 0.04045) ? low.x : high.x), ((c_2.y <= 0.04045) ? low.y : high.y), ((c_2.z <= 0.04045) ? low.z : high.z));
}

vec4 light_of(vec4 c_1) {
    vec3 _e1 = without_alpha(c_1);
    vec3 _e7 = from_srgb(clamp(_e1, vec3(0.0), vec3(1.0)));
    return vec4((_e7 * c_1.w), c_1.w);
}

void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    vec4 t = texture(tex0, vec2(corner_1.uv));
    float _e8 = u0.move.z;
    if ((_e8 > 0.5)) {
        vec4 _e12 = light_of(t);
        _fs2p_location0 = (corner_1.tint * _e12);
        return;
    }
    _fs2p_location0 = (corner_1.tint * t);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Layer {
    float4x4 place;
    float4 move_;
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float4 tint [[user(locn1)]];
};

inline __attribute__((always_inline)) float2 turned(float2 uv, float down) {
    return float2(uv.x, select(uv.y, 1.0f - uv.y, down > 0.5f));
}

inline __attribute__((always_inline)) float3 without_alpha(float4 c) {
    if (c.w <= 0.0f) {
        return float3(0.0f);
    }
    return c.xyz / c.w;
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float4 light_of(float4 c) {
    return float4(from_srgb(clamp(without_alpha(c), float3(0.0f), float3(1.0f))) * c.w, c.w);
}

struct light_vertex_in {
    float2 at [[attribute(0)]];
    float4 tint [[attribute(1)]];
    float2 uv [[attribute(2)]];
};

vertex Corner vs_main(light_vertex_in in_ [[stage_in]], constant Layer& layer [[buffer(1)]]) {
    float2 at = in_.at;
    float4 tint = in_.tint;
    float2 uv = in_.uv;
    return Corner{layer.place * float4(at + layer.move_.xy, 0.0f, 1.0f), turned(uv, layer.move_.w), light_of(tint)};
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Layer& layer [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler pixels [[sampler(0)]]) {
    float4 t = picture.sample(pixels, corner.uv);
    if (layer.move_.z > 0.5f) {
        return corner.tint * light_of(t);
    }
    return corner.tint * t;
}

inline __attribute__((always_inline)) float3 to_srgb(float3 light) {
    float3 l = clamp(light, float3(0.0f), float3(1.0f));
    return mix(l * 12.92f, 1.055f * powr(l, float3(1.0f / 2.4f)) - 0.055f, step(float3(0.0031308f), l));
}
)");

} // namespace light

namespace over_scene {

inline constexpr const char* kVertex = R"(
struct ScreenCorner {
    vec4 position;
    vec2 uv;
};
layout(std140) uniform U0 { vec4 u0; };

layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

vec2 turned(vec2 uv_2, float down) {
    return vec2(uv_2.x, ((down > 0.5) ? (1.0 - uv_2.y) : uv_2.y));
}

void main() {
    vec2 at_2 = _p2vs_location0;
    float _e11 = u0.x;
    vec2 _e12 = turned(((at_2 * 0.5) + vec2(0.5)), _e11);
    ScreenCorner _tmp_return = ScreenCorner(vec4(at_2, 0.0, 1.0), _e12);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct ScreenCorner {
    vec4 position;
    vec2 uv;
};
uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

layout(std140) uniform U0 { vec4 u0; };

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec3 from_srgb(vec3 display) {
    vec3 c_2 = max(display, vec3(0.0));
    vec3 low = (c_2 / vec3(12.92));
    vec3 high = pow(((c_2 + vec3(0.055)) / vec3(1.055)), vec3(2.4));
    return vec3(((c_2.x <= 0.04045) ? low.x : high.x), ((c_2.y <= 0.04045) ? low.y : high.y), ((c_2.z <= 0.04045) ? low.z : high.z));
}

vec3 to_srgb(vec3 light) {
    vec3 l = clamp(light, vec3(0.0), vec3(1.0));
    return mix((l * 12.92), ((1.055 * pow(l, vec3(0.41666666))) - vec3(0.055)), step(vec3(0.0031308), l));
}

void main() {
    ScreenCorner corner_2 = ScreenCorner(gl_FragCoord, _vs2fs_location0);
    vec4 above = texture(tex1, vec2(corner_2.uv));
    vec4 below = texture(tex0, vec2(corner_2.uv));
    float _e11 = u0.y;
    if ((_e11 > 0.5)) {
        vec3 _e15 = from_srgb(below.xyz);
        vec3 _e22 = to_srgb(((_e15 * (1.0 - above.w)) + above.xyz));
        _fs2p_location0 = vec4(_e22, (above.w + (below.w * (1.0 - above.w))));
        return;
    }
    if ((above.w <= 0.0)) {
        _fs2p_location0 = vec4(0.0);
        return;
    }
    vec3 _e40 = to_srgb((above.xyz / vec3(above.w)));
    _fs2p_location0 = vec4((_e40 * above.w), above.w);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct ScreenCorner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

inline __attribute__((always_inline)) float2 turned(float2 uv, float down) {
    return float2(uv.x, select(uv.y, 1.0f - uv.y, down > 0.5f));
}

inline __attribute__((always_inline)) float3 without_alpha(float4 c) {
    if (c.w <= 0.0f) {
        return float3(0.0f);
    }
    return c.xyz / c.w;
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float4 light_of(float4 c) {
    return float4(from_srgb(clamp(without_alpha(c), float3(0.0f), float3(1.0f))) * c.w, c.w);
}

struct screen_vertex_in {
    float2 at [[attribute(0)]];
};

vertex ScreenCorner vs_main(screen_vertex_in in_ [[stage_in]], constant float4& options [[buffer(1)]]) {
    float2 at = in_.at;
    return ScreenCorner{float4(at, 0.0f, 1.0f), turned(at * 0.5f + 0.5f, options.x)};
}

inline __attribute__((always_inline)) float3 to_srgb(float3 light) {
    float3 l = clamp(light, float3(0.0f), float3(1.0f));
    return mix(l * 12.92f, 1.055f * powr(l, float3(1.0f / 2.4f)) - 0.055f, step(float3(0.0031308f), l));
}

fragment float4 fs_main(ScreenCorner corner [[stage_in]], texture2d<float> scene [[texture(0)]], texture2d<float> layers_ [[texture(1)]], sampler scene_pixels [[sampler(0)]], sampler layers_pixels [[sampler(1)]], constant float4& options [[buffer(1)]]) {
    float4 above = layers_.sample(layers_pixels, corner.uv);
    float4 below = scene.sample(scene_pixels, corner.uv);
    if (options.y > 0.5f) {
        return float4(to_srgb(from_srgb(below.xyz) * (1.0f - above.w) + above.xyz), above.w + below.w * (1.0f - above.w));
    }
    if (above.w <= 0.0f) {
        return float4(0.0f);
    }
    return float4(to_srgb(above.xyz / above.w) * above.w, above.w);
}
)");

} // namespace over_scene

} // namespace nemi::render::ui_draw
