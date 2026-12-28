// Made by tools/fledge/shaders.py from sky_dome.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::sky_dome {

inline constexpr const char* kVertex = R"(
struct Corner {
    vec4 position;
    vec2 at;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    Corner _tmp_return = Corner(vec4(at, 0.0, 1.0), at);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.at;
    return;
}
)";

inline constexpr const char* kFragment = R"(
#if NEMI_HDR
struct Corner {
    vec4 position;
    vec2 at;
};
struct Sky {
    mat4x4 inverse_;
    vec4 eye;
    vec4 sun;
    vec4 horizon;
    vec4 zenith;
    vec4 glow;
};
layout(std140) uniform U0 { Sky _group_0_binding_0_fs; };

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec3 decode(vec3 c_1) {
    {
        vec3 c_2_ = max(c_1, vec3(0.0));
        vec3 low_3_ = (c_2_ / vec3(12.92));
        vec3 high_4_ = pow(((c_2_ + vec3(0.055)) / vec3(1.055)), vec3(2.4));
        return vec3(((c_2_.x <= 0.04045) ? low_3_.x : high_4_.x), ((c_2_.y <= 0.04045) ? low_3_.y : high_4_.y), ((c_2_.z <= 0.04045) ? low_3_.z : high_4_.z));
    }
}

vec3 encode(vec3 c_2) {
    {
        return max(c_2, vec3(0.0));
    }
}

vec3 tone(vec3 c_3, bool map) {
    {
        return max(c_3, vec3(0.0));
    }
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    vec3 c = vec3(0.0);
    Sky sky = _group_0_binding_0_fs;
    vec4 far = (sky.inverse_ * vec4(corner.at, sky.eye.w, 1.0));
    vec3 way = normalize(((far.xyz / vec3(far.w)) - sky.eye.xyz));
    float near = max(dot(way, sky.sun.xyz), 0.0);
    vec3 _e25 = decode(sky.horizon.xyz);
    vec3 _e28 = decode(sky.zenith.xyz);
    c = mix(_e25, _e28, smoothstep(0.0, sky.horizon.w, way.y));
    vec3 _e36 = c;
    vec3 _e39 = decode(sky.glow.xyz);
    c = (_e36 + (_e39 * (sky.glow.w * ((0.39 * pow(near, 52.0)) + (0.69 * pow(near, 1200.0))))));
    if ((sky.zenith.w > 0.5)) {
        vec3 _e58 = c;
        vec3 _e63 = decode(vec3(1.0, 0.998, 0.908));
        c = mix(_e58, _e63, (smoothstep(0.999847, 0.999896, near) * min(sky.glow.w, 1.0)));
    }
    vec3 _e73 = c;
    vec3 _e78 = tone(_e73, (sky.sun.w > 0.5));
    vec3 _e79 = encode(_e78);
    _fs2p_location0 = vec4(_e79, 1.0);
    return;
}
#else
struct Corner {
    vec4 position;
    vec2 at;
};
struct Sky {
    mat4x4 inverse_;
    vec4 eye;
    vec4 sun;
    vec4 horizon;
    vec4 zenith;
    vec4 glow;
};
layout(std140) uniform U0 { Sky _group_0_binding_0_fs; };

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec3 decode(vec3 c_1) {
    return (c_1 * c_1);
}

vec3 encode(vec3 c_2) {
    return sqrt(c_2);
}

vec3 tone(vec3 c_3, bool map) {
    if (map) {
        return clamp(((c_3 * ((2.51 * c_3) + vec3(0.03))) / ((c_3 * ((2.43 * c_3) + vec3(0.59))) + vec3(0.14))), vec3(0.0), vec3(1.0));
    }
    return clamp(c_3, vec3(0.0), vec3(1.0));
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    vec3 c = vec3(0.0);
    Sky sky = _group_0_binding_0_fs;
    vec4 far = (sky.inverse_ * vec4(corner.at, sky.eye.w, 1.0));
    vec3 way = normalize(((far.xyz / vec3(far.w)) - sky.eye.xyz));
    float near = max(dot(way, sky.sun.xyz), 0.0);
    vec3 _e25 = decode(sky.horizon.xyz);
    vec3 _e28 = decode(sky.zenith.xyz);
    c = mix(_e25, _e28, smoothstep(0.0, sky.horizon.w, way.y));
    vec3 _e36 = c;
    vec3 _e39 = decode(sky.glow.xyz);
    c = (_e36 + (_e39 * (sky.glow.w * ((0.39 * pow(near, 52.0)) + (0.69 * pow(near, 1200.0))))));
    if ((sky.zenith.w > 0.5)) {
        vec3 _e58 = c;
        vec3 _e63 = decode(vec3(1.0, 0.998, 0.908));
        c = mix(_e58, _e63, (smoothstep(0.999847, 0.999896, near) * min(sky.glow.w, 1.0)));
    }
    vec3 _e73 = c;
    vec3 _e78 = tone(_e73, (sky.sun.w > 0.5));
    vec3 _e79 = encode(_e78);
    _fs2p_location0 = vec4(_e79, 1.0);
    return;
}
#endif
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if NEMI_HDR
struct Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct Sky {
    float4x4 inverse;
    float4 eye;
    float4 sun;
    float4 horizon;
    float4 zenith;
    float4 glow;
};

struct vs_main_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Corner{float4(at, 0.0f, 1.0f), at};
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

inline __attribute__((always_inline)) float3 encode(float3 c) {
    {
        return max(c, float3(0.0f));
    }
}

inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    {
        return max(c, float3(0.0f));
    }
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Sky& sky [[buffer(1)]]) {
    float4 far = sky.inverse * float4(corner.at, sky.eye.w, 1.0f);
    float3 way = normalize(far.xyz / far.w - sky.eye.xyz);
    float near = max(dot(way, sky.sun.xyz), 0.0f);
    float3 c = mix(decode(sky.horizon.xyz), decode(sky.zenith.xyz), smoothstep(0.0f, sky.horizon.w, way.y));
    c = c + decode(sky.glow.xyz) * (sky.glow.w * (0.39f * powr(near, 52.0f) + 0.69f * powr(near, 1200.0f)));
    if (sky.zenith.w > 0.5f) {
        c = mix(c, decode(float3(1.0f, 0.998f, 0.908f)), smoothstep(0.999847f, 0.999896f, near) * min(sky.glow.w, 1.0f));
    }
    return float4(encode(tone(c, sky.sun.w > 0.5f)), 1.0f);
}
#else
struct Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct Sky {
    float4x4 inverse;
    float4 eye;
    float4 sun;
    float4 horizon;
    float4 zenith;
    float4 glow;
};

struct vs_main_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Corner{float4(at, 0.0f, 1.0f), at};
}

inline __attribute__((always_inline)) float3 decode(float3 c) {
    return c * c;
}

inline __attribute__((always_inline)) float3 encode(float3 c) {
    return sqrt(c);
}

inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    if (map) {
        return clamp(c * (2.51f * c + 0.03f) / (c * (2.43f * c + 0.59f) + 0.14f), float3(0.0f), float3(1.0f));
    }
    return clamp(c, float3(0.0f), float3(1.0f));
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Sky& sky [[buffer(1)]]) {
    float4 far = sky.inverse * float4(corner.at, sky.eye.w, 1.0f);
    float3 way = normalize(far.xyz / far.w - sky.eye.xyz);
    float near = max(dot(way, sky.sun.xyz), 0.0f);
    float3 c = mix(decode(sky.horizon.xyz), decode(sky.zenith.xyz), smoothstep(0.0f, sky.horizon.w, way.y));
    c = c + decode(sky.glow.xyz) * (sky.glow.w * (0.39f * powr(near, 52.0f) + 0.69f * powr(near, 1200.0f)));
    if (sky.zenith.w > 0.5f) {
        c = mix(c, decode(float3(1.0f, 0.998f, 0.908f)), smoothstep(0.999847f, 0.999896f, near) * min(sky.glow.w, 1.0f));
    }
    return float4(encode(tone(c, sky.sun.w > 0.5f)), 1.0f);
}
#endif
)");

} // namespace nemi::render::sky_dome
