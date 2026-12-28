// Made by tools/fledge/shaders.py from camera_draw.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::camera_draw {

namespace panorama {

inline constexpr const char* kVertex = R"(
struct Corner {
    vec4 position;
    vec2 uv;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    Corner _tmp_return = Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    vec2 uv;
};
uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

uniform highp sampler2D tex3;

uniform highp sampler2D tex4;

uniform highp sampler2D tex5;

layout(std140) uniform U0 { vec4 u0; };

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 uv, float down) {
    return vec2(uv.x, ((down > 0.5) ? (1.0 - uv.y) : uv.y));
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    vec2 t = vec2(0.0);
    float around = ((corner.uv.x - 0.5) * 6.2831855);
    float high = ((corner.uv.y - 0.5) * 3.1415927);
    vec3 way = vec3((sin(around) * cos(high)), sin(high), (-(cos(around)) * cos(high)));
    vec3 a = abs(way);
    bool by_x = ((a.x >= a.y) && (a.x >= a.z));
    bool by_y = (!(by_x) && (a.y >= a.z));
    if (by_x) {
        t = (vec2(((way.x >= 0.0) ? way.z : -(way.z)), way.y) / vec2(a.x));
    } else {
        if (by_y) {
            t = (vec2(way.x, ((way.y >= 0.0) ? way.z : -(way.z))) / vec2(a.y));
        } else {
            t = (vec2(((way.z >= 0.0) ? -(way.x) : way.x), way.y) / vec2(a.z));
        }
    }
    vec2 _e74 = t;
    float _e82 = u0.x;
    vec2 _e83 = turned(((_e74 * 0.5) + vec2(0.5)), _e82);
    t = _e83;
    if ((by_x && (way.x >= 0.0))) {
        vec2 _e90 = t;
        vec4 _e92 = textureLod(tex0, vec2(_e90), 0.0);
        _fs2p_location0 = _e92;
        return;
    }
    if (by_x) {
        vec2 _e95 = t;
        vec4 _e97 = textureLod(tex1, vec2(_e95), 0.0);
        _fs2p_location0 = _e97;
        return;
    }
    if ((by_y && (way.y >= 0.0))) {
        vec2 _e104 = t;
        vec4 _e106 = textureLod(tex2, vec2(_e104), 0.0);
        _fs2p_location0 = _e106;
        return;
    }
    if (by_y) {
        vec2 _e109 = t;
        vec4 _e111 = textureLod(tex3, vec2(_e109), 0.0);
        _fs2p_location0 = _e111;
        return;
    }
    if ((way.z >= 0.0)) {
        vec2 _e117 = t;
        vec4 _e119 = textureLod(tex4, vec2(_e117), 0.0);
        _fs2p_location0 = _e119;
        return;
    }
    vec2 _e122 = t;
    vec4 _e124 = textureLod(tex5, vec2(_e122), 0.0);
    _fs2p_location0 = _e124;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if NEMI_HDR
struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

struct screen_vertex_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(screen_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

inline __attribute__((always_inline)) float2 turned(float2 uv, float down) {
    return float2(uv.x, select(uv.y, 1.0f - uv.y, down > 0.5f));
}

fragment float4 fs_main(Corner corner [[stage_in]], texture2d<float> right [[texture(0)]], texture2d<float> left [[texture(1)]], texture2d<float> up [[texture(2)]], texture2d<float> down [[texture(3)]], texture2d<float> back [[texture(4)]], texture2d<float> front [[texture(5)]], sampler pixels [[sampler(0)]], constant float4& options [[buffer(1)]]) {
    float around = (corner.uv.x - 0.5f) * 6.2831855f;
    float high = (corner.uv.y - 0.5f) * 3.1415927f;
    float3 way = float3(sin(around) * cos(high), sin(high), (-cos(around)) * cos(high));
    float3 a = abs(way);
    bool by_x = (a.x >= a.y) && (a.x >= a.z);
    bool by_y = (!by_x) && (a.y >= a.z);
    float2 t = float2(0.0f);
    if (by_x) {
        t = float2(select(-way.z, way.z, way.x >= 0.0f), way.y) / a.x;
    } else if (by_y) {
        t = float2(way.x, select(-way.z, way.z, way.y >= 0.0f)) / a.y;
    } else {
        t = float2(select(way.x, -way.x, way.z >= 0.0f), way.y) / a.z;
    }
    t = turned(t * 0.5f + 0.5f, options.x);
    if (by_x && (way.x >= 0.0f)) {
        return right.sample(pixels, t, level(0.0f));
    }
    if (by_x) {
        return left.sample(pixels, t, level(0.0f));
    }
    if (by_y && (way.y >= 0.0f)) {
        return up.sample(pixels, t, level(0.0f));
    }
    if (by_y) {
        return down.sample(pixels, t, level(0.0f));
    }
    if (way.z >= 0.0f) {
        return back.sample(pixels, t, level(0.0f));
    }
    return front.sample(pixels, t, level(0.0f));
}

inline __attribute__((always_inline)) float2 mapped(float4 map, float2 move_, float2 at) {
    return map.xy * at.x + map.zw * at.y + move_;
}

inline __attribute__((always_inline)) bool inside(float2 uv) {
    return (((uv.x >= 0.0f) && (uv.x <= 1.0f)) && (uv.y >= 0.0f)) && (uv.y <= 1.0f);
}

inline __attribute__((always_inline)) float3 encode(float3 c) {
    {
        return max(c, float3(0.0f));
    }
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float3 decode(float3 c) {
    {
        return from_srgb(c);
    }
}
#else
struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

struct screen_vertex_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(screen_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

inline __attribute__((always_inline)) float2 turned(float2 uv, float down) {
    return float2(uv.x, select(uv.y, 1.0f - uv.y, down > 0.5f));
}

fragment float4 fs_main(Corner corner [[stage_in]], texture2d<float> right [[texture(0)]], texture2d<float> left [[texture(1)]], texture2d<float> up [[texture(2)]], texture2d<float> down [[texture(3)]], texture2d<float> back [[texture(4)]], texture2d<float> front [[texture(5)]], sampler pixels [[sampler(0)]], constant float4& options [[buffer(1)]]) {
    float around = (corner.uv.x - 0.5f) * 6.2831855f;
    float high = (corner.uv.y - 0.5f) * 3.1415927f;
    float3 way = float3(sin(around) * cos(high), sin(high), (-cos(around)) * cos(high));
    float3 a = abs(way);
    bool by_x = (a.x >= a.y) && (a.x >= a.z);
    bool by_y = (!by_x) && (a.y >= a.z);
    float2 t = float2(0.0f);
    if (by_x) {
        t = float2(select(-way.z, way.z, way.x >= 0.0f), way.y) / a.x;
    } else if (by_y) {
        t = float2(way.x, select(-way.z, way.z, way.y >= 0.0f)) / a.y;
    } else {
        t = float2(select(way.x, -way.x, way.z >= 0.0f), way.y) / a.z;
    }
    t = turned(t * 0.5f + 0.5f, options.x);
    if (by_x && (way.x >= 0.0f)) {
        return right.sample(pixels, t, level(0.0f));
    }
    if (by_x) {
        return left.sample(pixels, t, level(0.0f));
    }
    if (by_y && (way.y >= 0.0f)) {
        return up.sample(pixels, t, level(0.0f));
    }
    if (by_y) {
        return down.sample(pixels, t, level(0.0f));
    }
    if (way.z >= 0.0f) {
        return back.sample(pixels, t, level(0.0f));
    }
    return front.sample(pixels, t, level(0.0f));
}

inline __attribute__((always_inline)) float2 mapped(float4 map, float2 move_, float2 at) {
    return map.xy * at.x + map.zw * at.y + move_;
}

inline __attribute__((always_inline)) bool inside(float2 uv) {
    return (((uv.x >= 0.0f) && (uv.x <= 1.0f)) && (uv.y >= 0.0f)) && (uv.y <= 1.0f);
}

inline __attribute__((always_inline)) float3 encode(float3 c) {
    return sqrt(c);
}

inline __attribute__((always_inline)) float3 decode(float3 c) {
    return c * c;
}
#endif
)");

} // namespace panorama

namespace photo {

inline constexpr const char* kVertex = R"(
struct Corner {
    vec4 position;
    vec2 uv;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    Corner _tmp_return = Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    vec2 uv;
};
uniform highp sampler2D tex0;

layout(std140) uniform U0 { vec4 u0; };

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 uv, float down) {
    return vec2(uv.x, ((down > 0.5) ? (1.0 - uv.y) : uv.y));
}

void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0);
    float _e6 = u0.y;
    vec2 _e7 = turned(corner_1.uv, _e6);
    vec4 hdr = texture(tex0, vec2(_e7));
    float _e12 = u0.x;
    vec3 bright = max((hdr.xyz * _e12), vec3(0.0));
    vec3 mapped_var = (bright / (vec3(1.0) + bright));
    vec3 srgb = mix((12.92 * mapped_var), ((1.055 * pow(mapped_var, vec3(0.41666666))) - vec3(0.055)), step(vec3(0.0031308), mapped_var));
    _fs2p_location0 = vec4(clamp(srgb, vec3(0.0), vec3(1.0)), clamp(hdr.w, 0.0, 1.0));
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if NEMI_HDR
struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

struct screen_vertex_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(screen_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

inline __attribute__((always_inline)) float2 turned(float2 uv, float down) {
    return float2(uv.x, select(uv.y, 1.0f - uv.y, down > 0.5f));
}

fragment float4 fs_main(Corner corner [[stage_in]], texture2d<float> light [[texture(0)]], sampler pixels [[sampler(0)]], constant float4& options [[buffer(1)]]) {
    float4 hdr = light.sample(pixels, turned(corner.uv, options.y));
    float3 bright = max(hdr.xyz * options.x, float3(0.0f));
    float3 mapped_var = bright / (1.0f + bright);
    float3 srgb = mix(12.92f * mapped_var, 1.055f * powr(mapped_var, float3(1.0f / 2.4f)) - 0.055f, step(float3(0.0031308f), mapped_var));
    return float4(clamp(srgb, float3(0.0f), float3(1.0f)), clamp(hdr.w, 0.0f, 1.0f));
}

inline __attribute__((always_inline)) float2 mapped(float4 map, float2 move_, float2 at) {
    return map.xy * at.x + map.zw * at.y + move_;
}

inline __attribute__((always_inline)) bool inside(float2 uv) {
    return (((uv.x >= 0.0f) && (uv.x <= 1.0f)) && (uv.y >= 0.0f)) && (uv.y <= 1.0f);
}

inline __attribute__((always_inline)) float3 encode(float3 c) {
    {
        return max(c, float3(0.0f));
    }
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float3 decode(float3 c) {
    {
        return from_srgb(c);
    }
}
#else
struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

struct screen_vertex_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(screen_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

inline __attribute__((always_inline)) float2 turned(float2 uv, float down) {
    return float2(uv.x, select(uv.y, 1.0f - uv.y, down > 0.5f));
}

fragment float4 fs_main(Corner corner [[stage_in]], texture2d<float> light [[texture(0)]], sampler pixels [[sampler(0)]], constant float4& options [[buffer(1)]]) {
    float4 hdr = light.sample(pixels, turned(corner.uv, options.y));
    float3 bright = max(hdr.xyz * options.x, float3(0.0f));
    float3 mapped_var = bright / (1.0f + bright);
    float3 srgb = mix(12.92f * mapped_var, 1.055f * powr(mapped_var, float3(1.0f / 2.4f)) - 0.055f, step(float3(0.0031308f), mapped_var));
    return float4(clamp(srgb, float3(0.0f), float3(1.0f)), clamp(hdr.w, 0.0f, 1.0f));
}

inline __attribute__((always_inline)) float2 mapped(float4 map, float2 move_, float2 at) {
    return map.xy * at.x + map.zw * at.y + move_;
}

inline __attribute__((always_inline)) bool inside(float2 uv) {
    return (((uv.x >= 0.0f) && (uv.x <= 1.0f)) && (uv.y >= 0.0f)) && (uv.y <= 1.0f);
}

inline __attribute__((always_inline)) float3 encode(float3 c) {
    return sqrt(c);
}

inline __attribute__((always_inline)) float3 decode(float3 c) {
    return c * c;
}
#endif
)");

} // namespace photo

namespace layer {

inline constexpr const char* kVertex = R"(
struct Corner {
    vec4 position;
    vec2 uv;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    Corner _tmp_return = Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    vec2 uv;
};
uniform highp sampler2D tex0;

layout(std140) uniform U0 { vec4 u0; };

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 uv, float down) {
    return vec2(uv.x, ((down > 0.5) ? (1.0 - uv.y) : uv.y));
}

void main() {
    Corner corner_2 = Corner(gl_FragCoord, _vs2fs_location0);
    float _e6 = u0.x;
    vec2 _e7 = turned(corner_2.uv, _e6);
    vec4 c_2 = texture(tex0, vec2(_e7));
    float _e13 = u0.y;
    _fs2p_location0 = vec4(c_2.xyz, (c_2.w * _e13));
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if NEMI_HDR
struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

struct screen_vertex_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(screen_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

inline __attribute__((always_inline)) float2 turned(float2 uv, float down) {
    return float2(uv.x, select(uv.y, 1.0f - uv.y, down > 0.5f));
}

fragment float4 fs_main(Corner corner [[stage_in]], texture2d<float> picture [[texture(0)]], sampler pixels [[sampler(0)]], constant float4& options [[buffer(1)]]) {
    float4 c = picture.sample(pixels, turned(corner.uv, options.x));
    return float4(c.xyz, c.w * options.y);
}

inline __attribute__((always_inline)) float2 mapped(float4 map, float2 move_, float2 at) {
    return map.xy * at.x + map.zw * at.y + move_;
}

inline __attribute__((always_inline)) bool inside(float2 uv) {
    return (((uv.x >= 0.0f) && (uv.x <= 1.0f)) && (uv.y >= 0.0f)) && (uv.y <= 1.0f);
}

inline __attribute__((always_inline)) float3 encode(float3 c) {
    {
        return max(c, float3(0.0f));
    }
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float3 decode(float3 c) {
    {
        return from_srgb(c);
    }
}
#else
struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

struct screen_vertex_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(screen_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

inline __attribute__((always_inline)) float2 turned(float2 uv, float down) {
    return float2(uv.x, select(uv.y, 1.0f - uv.y, down > 0.5f));
}

fragment float4 fs_main(Corner corner [[stage_in]], texture2d<float> picture [[texture(0)]], sampler pixels [[sampler(0)]], constant float4& options [[buffer(1)]]) {
    float4 c = picture.sample(pixels, turned(corner.uv, options.x));
    return float4(c.xyz, c.w * options.y);
}

inline __attribute__((always_inline)) float2 mapped(float4 map, float2 move_, float2 at) {
    return map.xy * at.x + map.zw * at.y + move_;
}

inline __attribute__((always_inline)) bool inside(float2 uv) {
    return (((uv.x >= 0.0f) && (uv.x <= 1.0f)) && (uv.y >= 0.0f)) && (uv.y <= 1.0f);
}

inline __attribute__((always_inline)) float3 encode(float3 c) {
    return sqrt(c);
}

inline __attribute__((always_inline)) float3 decode(float3 c) {
    return c * c;
}
#endif
)");

} // namespace layer

namespace phone {

inline constexpr const char* kVertex = R"(
struct Corner {
    vec4 position;
    vec2 uv;
};
smooth out vec2 _vs2fs_location0;

void main() {
    uint i_in = uint(gl_VertexID);
    int i = int(i_in);
    vec2 p = ((vec2(float(((i << 1u) & 2)), float((i & 2))) * 2.0) - vec2(1.0));
    Corner _tmp_return = Corner(vec4(p, 0.9999, 1.0), vec2(((p.x * 0.5) + 0.5), (0.5 - (p.y * 0.5))));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    return;
}
)";

inline constexpr const char* kFragment = R"(
#if NEMI_HDR
struct Corner {
    vec4 position;
    vec2 uv;
};
struct Phone {
    vec4 picture;
    vec4 picture_move;
    vec4 depth;
    vec4 depth_move;
    vec4 clip;
};
struct Pixel {
    vec4 colour;
    float depth;
};
layout(std140) uniform U0 { Phone u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 mapped(vec4 map, vec2 move, vec2 at_1) {
    return (((map.xy * at_1.x) + (map.zw * at_1.y)) + move);
}

bool inside(vec2 uv_1) {
    return ((((uv_1.x >= 0.0) && (uv_1.x <= 1.0)) && (uv_1.y >= 0.0)) && (uv_1.y <= 1.0));
}

vec3 encode(vec3 c) {
    {
        return max(c, vec3(0.0));
    }
}

vec3 decode(vec3 c_1) {
    {
        vec3 c_2_ = max(c_1, vec3(0.0));
        vec3 low_3_ = (c_2_ / vec3(12.92));
        vec3 high_4_ = pow(((c_2_ + vec3(0.055)) / vec3(1.055)), vec3(2.4));
        return vec3(((c_2_.x <= 0.04045) ? low_3_.x : high_4_.x), ((c_2_.y <= 0.04045) ? low_3_.y : high_4_.y), ((c_2_.z <= 0.04045) ? low_3_.z : high_4_.z));
    }
}

void main() {
    Corner corner_3 = Corner(gl_FragCoord, _vs2fs_location0);
    vec3 rgb = vec3(0.0);
    bool local = false;
    float depth = 0.9999;
    Phone phone = u0;
    vec2 _e7 = mapped(phone.picture, phone.picture_move.xy, corner_3.uv);
    vec4 _e10 = texture(tex0, vec2(_e7));
    float y = _e10.x;
    vec4 _e14 = texture(tex1, vec2(_e7));
    vec2 c_2 = (_e14.xy - vec2(0.5));
    if ((phone.picture_move.z > 0.5)) {
        bool _e28 = inside(_e7);
        local = _e28;
    } else {
        local = false;
    }
    bool _e30 = local;
    if (_e30) {
        rgb = clamp(vec3((y + (1.402 * c_2.y)), ((y - (0.344136 * c_2.x)) - (0.714136 * c_2.y)), (y + (1.772 * c_2.x))), vec3(0.0), vec3(1.0));
    }
    if ((phone.depth_move.z > 0.5)) {
        vec2 _e63 = mapped(phone.depth, phone.depth_move.xy, corner_3.uv);
        vec4 _e67 = textureLod(tex2, vec2(_e63), 0.0);
        bool _e69 = inside(_e63);
        float far = (_e69 ? _e67.x : 0.0);
        depth = 1.0;
        if ((far > 0.0)) {
            float ndc = ((phone.clip.y / far) - phone.clip.x);
            depth = clamp(((phone.clip.z > 0.5) ? ndc : ((ndc * 0.5) + 0.5)), 0.0, 1.0);
        }
    }
    vec3 _e93 = rgb;
    vec3 _e94 = decode(_e93);
    vec3 _e95 = encode(_e94);
    float _e98 = depth;
    Pixel _tmp_return = Pixel(vec4(_e95, 1.0), _e98);
    _fs2p_location0 = _tmp_return.colour;
    gl_FragDepth = _tmp_return.depth;
    return;
}
#else
struct Corner {
    vec4 position;
    vec2 uv;
};
struct Phone {
    vec4 picture;
    vec4 picture_move;
    vec4 depth;
    vec4 depth_move;
    vec4 clip;
};
struct Pixel {
    vec4 colour;
    float depth;
};
layout(std140) uniform U0 { Phone u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 mapped(vec4 map, vec2 move, vec2 at_1) {
    return (((map.xy * at_1.x) + (map.zw * at_1.y)) + move);
}

bool inside(vec2 uv_1) {
    return ((((uv_1.x >= 0.0) && (uv_1.x <= 1.0)) && (uv_1.y >= 0.0)) && (uv_1.y <= 1.0));
}

vec3 encode(vec3 c) {
    return sqrt(c);
}

vec3 decode(vec3 c_1) {
    return (c_1 * c_1);
}

void main() {
    Corner corner_3 = Corner(gl_FragCoord, _vs2fs_location0);
    vec3 rgb = vec3(0.0);
    bool local = false;
    float depth = 0.9999;
    Phone phone = u0;
    vec2 _e7 = mapped(phone.picture, phone.picture_move.xy, corner_3.uv);
    vec4 _e10 = texture(tex0, vec2(_e7));
    float y = _e10.x;
    vec4 _e14 = texture(tex1, vec2(_e7));
    vec2 c_2 = (_e14.xy - vec2(0.5));
    if ((phone.picture_move.z > 0.5)) {
        bool _e28 = inside(_e7);
        local = _e28;
    } else {
        local = false;
    }
    bool _e30 = local;
    if (_e30) {
        rgb = clamp(vec3((y + (1.402 * c_2.y)), ((y - (0.344136 * c_2.x)) - (0.714136 * c_2.y)), (y + (1.772 * c_2.x))), vec3(0.0), vec3(1.0));
    }
    if ((phone.depth_move.z > 0.5)) {
        vec2 _e63 = mapped(phone.depth, phone.depth_move.xy, corner_3.uv);
        vec4 _e67 = textureLod(tex2, vec2(_e63), 0.0);
        bool _e69 = inside(_e63);
        float far = (_e69 ? _e67.x : 0.0);
        depth = 1.0;
        if ((far > 0.0)) {
            float ndc = ((phone.clip.y / far) - phone.clip.x);
            depth = clamp(((phone.clip.z > 0.5) ? ndc : ((ndc * 0.5) + 0.5)), 0.0, 1.0);
        }
    }
    vec3 _e93 = rgb;
    vec3 _e94 = decode(_e93);
    vec3 _e95 = encode(_e94);
    float _e98 = depth;
    Pixel _tmp_return = Pixel(vec4(_e95, 1.0), _e98);
    _fs2p_location0 = _tmp_return.colour;
    gl_FragDepth = _tmp_return.depth;
    return;
}
#endif
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if NEMI_HDR
struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

struct Phone {
    float4 picture;
    float4 picture_move;
    float4 depth;
    float4 depth_move;
    float4 clip;
};

struct Pixel {
    float4 colour [[color(0)]];
    float depth [[depth(any)]];
};

inline __attribute__((always_inline)) float2 turned(float2 uv, float down) {
    return float2(uv.x, select(uv.y, 1.0f - uv.y, down > 0.5f));
}

vertex Corner vs_main(uint i_in [[vertex_id]]) {
    int i = int(i_in);
    float2 p = float2(float((i << 1) & 2), float(i & 2)) * 2.0f - 1.0f;
    return Corner{float4(p, 0.9999f, 1.0f), float2(p.x * 0.5f + 0.5f, 0.5f - p.y * 0.5f)};
}

inline __attribute__((always_inline)) float2 mapped(float4 map, float2 move_, float2 at) {
    return map.xy * at.x + map.zw * at.y + move_;
}

inline __attribute__((always_inline)) bool inside(float2 uv) {
    return (((uv.x >= 0.0f) && (uv.x <= 1.0f)) && (uv.y >= 0.0f)) && (uv.y <= 1.0f);
}

inline __attribute__((always_inline)) float3 encode(float3 c) {
    {
        return max(c, float3(0.0f));
    }
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float3 decode(float3 c) {
    {
        return from_srgb(c);
    }
}

fragment Pixel fs_main(Corner corner [[stage_in]], constant Phone& phone [[buffer(1)]], texture2d<float> brightness [[texture(0)]], texture2d<float> tints [[texture(1)]], texture2d<float> metres [[texture(2)]], sampler brightness_pixels [[sampler(0)]], sampler tints_pixels [[sampler(1)]], sampler metres_pixels [[sampler(2)]]) {
    float2 uv = mapped(phone.picture, phone.picture_move.xy, corner.uv);
    float y = brightness.sample(brightness_pixels, uv).x;
    float2 c = tints.sample(tints_pixels, uv).xy - 0.5f;
    float3 rgb = float3(0.0f);
    if ((phone.picture_move.z > 0.5f) && inside(uv)) {
        rgb = clamp(float3(y + 1.402f * c.y, y - 0.344136f * c.x - 0.714136f * c.y, y + 1.772f * c.x), float3(0.0f), float3(1.0f));
    }
    float depth = float(0.9999f);
    if (phone.depth_move.z > 0.5f) {
        float2 at = mapped(phone.depth, phone.depth_move.xy, corner.uv);
        float far = select(0.0f, metres.sample(metres_pixels, at, level(0.0f)).x, inside(at));
        depth = 1.0f;
        if (far > 0.0f) {
            float ndc = phone.clip.y / far - phone.clip.x;
            depth = clamp(select(ndc * 0.5f + 0.5f, ndc, phone.clip.z > 0.5f), 0.0f, 1.0f);
        }
    }
    return Pixel{float4(encode(decode(rgb)), 1.0f), depth};
}
#else
struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

struct Phone {
    float4 picture;
    float4 picture_move;
    float4 depth;
    float4 depth_move;
    float4 clip;
};

struct Pixel {
    float4 colour [[color(0)]];
    float depth [[depth(any)]];
};

inline __attribute__((always_inline)) float2 turned(float2 uv, float down) {
    return float2(uv.x, select(uv.y, 1.0f - uv.y, down > 0.5f));
}

vertex Corner vs_main(uint i_in [[vertex_id]]) {
    int i = int(i_in);
    float2 p = float2(float((i << 1) & 2), float(i & 2)) * 2.0f - 1.0f;
    return Corner{float4(p, 0.9999f, 1.0f), float2(p.x * 0.5f + 0.5f, 0.5f - p.y * 0.5f)};
}

inline __attribute__((always_inline)) float2 mapped(float4 map, float2 move_, float2 at) {
    return map.xy * at.x + map.zw * at.y + move_;
}

inline __attribute__((always_inline)) bool inside(float2 uv) {
    return (((uv.x >= 0.0f) && (uv.x <= 1.0f)) && (uv.y >= 0.0f)) && (uv.y <= 1.0f);
}

inline __attribute__((always_inline)) float3 encode(float3 c) {
    return sqrt(c);
}

inline __attribute__((always_inline)) float3 decode(float3 c) {
    return c * c;
}

fragment Pixel fs_main(Corner corner [[stage_in]], constant Phone& phone [[buffer(1)]], texture2d<float> brightness [[texture(0)]], texture2d<float> tints [[texture(1)]], texture2d<float> metres [[texture(2)]], sampler brightness_pixels [[sampler(0)]], sampler tints_pixels [[sampler(1)]], sampler metres_pixels [[sampler(2)]]) {
    float2 uv = mapped(phone.picture, phone.picture_move.xy, corner.uv);
    float y = brightness.sample(brightness_pixels, uv).x;
    float2 c = tints.sample(tints_pixels, uv).xy - 0.5f;
    float3 rgb = float3(0.0f);
    if ((phone.picture_move.z > 0.5f) && inside(uv)) {
        rgb = clamp(float3(y + 1.402f * c.y, y - 0.344136f * c.x - 0.714136f * c.y, y + 1.772f * c.x), float3(0.0f), float3(1.0f));
    }
    float depth = float(0.9999f);
    if (phone.depth_move.z > 0.5f) {
        float2 at = mapped(phone.depth, phone.depth_move.xy, corner.uv);
        float far = select(0.0f, metres.sample(metres_pixels, at, level(0.0f)).x, inside(at));
        depth = 1.0f;
        if (far > 0.0f) {
            float ndc = phone.clip.y / far - phone.clip.x;
            depth = clamp(select(ndc * 0.5f + 0.5f, ndc, phone.clip.z > 0.5f), 0.0f, 1.0f);
        }
    }
    return Pixel{float4(encode(decode(rgb)), 1.0f), depth};
}
#endif
)");

} // namespace phone

} // namespace nemi::render::camera_draw
