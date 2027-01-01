// Made by tools/fledge/shaders.py from splat_draw.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::splat_draw {

inline constexpr const char* kVertex = R"(
struct View {
    mat4x4 projection;
    vec4 viewport;
    vec4 info;
};
struct Corner {
    vec4 position;
    vec2 offset;
    vec3 ellipse;
    vec4 tint;
};
layout(std140) uniform U0 { View u0; };

uniform highp sampler2D tex0;

layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;
smooth out vec3 _vs2fs_location1;
smooth out vec4 _vs2fs_location2;

void main() {
    vec2 corner = _p2vs_location0;
    uint splat_in = uint(gl_InstanceID);
    int splat = int(splat_in);
    View view = u0;
    int row = int(view.info.x);
    ivec2 at = ivec2((2 * (splat - row * (splat / row))), (splat / row));
    vec4 a = texelFetch(tex0, at, 0);
    vec4 b = texelFetch(tex0, (at + ivec2(1, 0)), 0);
    float radius = b.z;
    if (((splat >= int(view.info.y)) || !((radius > 0.0)))) {
        Corner _tmp_return = Corner(vec4(2.0, 2.0, 2.0, 1.0), vec2(0.0), vec3(0.0), vec4(0.0));
        gl_Position = _tmp_return.position;
        _vs2fs_location0 = _tmp_return.offset;
        _vs2fs_location1 = _tmp_return.ellipse;
        _vs2fs_location2 = _tmp_return.tint;
        return;
    }
    vec3 place = vec3((((a.xy - (view.viewport.xy * 0.5)) * b.y) / view.viewport.zw), -(b.y));
    vec4 clip = (view.projection * vec4(place, 1.0));
    vec2 offset = (corner * radius);
    uint c = floatBitsToUint(b.w);
    vec4 tint = (vec4(float((c & 255u)), float(((c >> 8u) & 255u)), float(((c >> 16u) & 255u)), float((c >> 24u))) / vec4(255.0));
    Corner _tmp_return = Corner(vec4((clip.xy + (((offset * 2.0) / view.viewport.xy) * clip.w)), clip.zw), offset, vec3(a.zw, b.x), tint);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.offset;
    _vs2fs_location1 = _tmp_return.ellipse;
    _vs2fs_location2 = _tmp_return.tint;
    return;
}
)";

inline constexpr const char* kFragment = R"(
#if NEMI_HDR
struct View {
    mat4x4 projection;
    vec4 viewport;
    vec4 info;
};
struct Corner {
    vec4 position;
    vec2 offset;
    vec3 ellipse;
    vec4 tint;
};
layout(std140) uniform U0 { View u0; };

smooth in vec2 _vs2fs_location0;
smooth in vec3 _vs2fs_location1;
smooth in vec4 _vs2fs_location2;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2);
    vec3 rgb = vec3(0.0);
    vec2 p = corner_1.offset;
    vec3 e = corner_1.ellipse;
    float power = ((-0.5 * (((e.x * p.x) * p.x) + ((e.z * p.y) * p.y))) - ((e.y * p.x) * p.y));
    float alpha = min(0.99, (corner_1.tint.w * exp(power)));
    float _e33 = u0.info.z;
    if (((power > 0.0) || (alpha < max(0.003921569, _e33)))) {
        if (true) {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    rgb = corner_1.tint.xyz;
    {
        vec3 display_1_ = rgb;
        vec3 c_2_ = max(display_1_, vec3(0.0));
        vec3 low_3_ = (c_2_ / vec3(12.92));
        vec3 high_4_ = pow(((c_2_ + vec3(0.055)) / vec3(1.055)), vec3(2.4));
        rgb = vec3(((c_2_.x <= 0.04045) ? low_3_.x : high_4_.x), ((c_2_.y <= 0.04045) ? low_3_.y : high_4_.y), ((c_2_.z <= 0.04045) ? low_3_.z : high_4_.z));
    }
    vec3 _e79 = rgb;
    _fs2p_location0 = vec4((_e79 * alpha), alpha);
    return;
}
#else
struct View {
    mat4x4 projection;
    vec4 viewport;
    vec4 info;
};
struct Corner {
    vec4 position;
    vec2 offset;
    vec3 ellipse;
    vec4 tint;
};
layout(std140) uniform U0 { View u0; };

smooth in vec2 _vs2fs_location0;
smooth in vec3 _vs2fs_location1;
smooth in vec4 _vs2fs_location2;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2);
    vec3 rgb = vec3(0.0);
    vec2 p = corner_1.offset;
    vec3 e = corner_1.ellipse;
    float power = ((-0.5 * (((e.x * p.x) * p.x) + ((e.z * p.y) * p.y))) - ((e.y * p.x) * p.y));
    float alpha = min(0.99, (corner_1.tint.w * exp(power)));
    float _e33 = u0.info.z;
    if (((power > 0.0) || (alpha < max(0.003921569, _e33)))) {
        if (true) {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    rgb = corner_1.tint.xyz;
    vec3 _e45 = rgb;
    _fs2p_location0 = vec4((_e45 * alpha), alpha);
    return;
}
#endif
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if NEMI_HDR
struct View {
    float4x4 projection;
    float4 viewport;
    float4 info;
};

struct Corner {
    float4 position [[position]];
    float2 offset [[user(locn0)]];
    float3 ellipse [[user(locn1)]];
    float4 tint [[user(locn2)]];
};

struct vs_main_in {
    float2 corner [[attribute(0)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]], uint splat_in [[instance_id]], constant View& view [[buffer(1)]], texture2d<float> splats [[texture(0)]]) {
    float2 corner = in_.corner;
    int splat = int(splat_in);
    int row = int(view.info.x);
    int2 at = int2(2 * (splat % row), splat / row);
    float4 a = splats.read(uint2(at));
    float4 b = splats.read(uint2(at + int2(1, 0)));
    float radius = b.z;
    if ((splat >= int(view.info.y)) || (!(radius > 0.0f))) {
        return Corner{float4(2.0f, 2.0f, 2.0f, 1.0f), float2(0.0f), float3(0.0f), float4(0.0f)};
    }
    float3 place = float3((a.xy - view.viewport.xy * 0.5f) * b.y / view.viewport.zw, -b.y);
    float4 clip = view.projection * float4(place, 1.0f);
    float2 offset = corner * radius;
    uint c = as_type<uint>(b.w);
    float4 tint = float4(float(c & 255u), float((c >> 8) & 255u), float((c >> 16) & 255u), float(c >> 24)) / 255.0f;
    return Corner{float4(clip.xy + offset * 2.0f / view.viewport.xy * clip.w, clip.zw), offset, float3(a.zw, b.x), tint};
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

fragment float4 fs_main(Corner corner [[stage_in]], constant View& view [[buffer(1)]]) {
    float2 p = corner.offset;
    float3 e = corner.ellipse;
    float power = (-0.5f) * (e.x * p.x * p.x + e.z * p.y * p.y) - e.y * p.x * p.y;
    float alpha = min(0.99f, corner.tint.w * exp(power));
    if ((power > 0.0f) || (alpha < max(1.0f / 255.0f, view.info.z))) {
        if (true) {
            discard_fragment();
            return float4(0.0f);
        }
    }
    float3 rgb = corner.tint.xyz;
    {
        rgb = from_srgb(rgb);
    }
    return float4(rgb * alpha, alpha);
}
#else
struct View {
    float4x4 projection;
    float4 viewport;
    float4 info;
};

struct Corner {
    float4 position [[position]];
    float2 offset [[user(locn0)]];
    float3 ellipse [[user(locn1)]];
    float4 tint [[user(locn2)]];
};

struct vs_main_in {
    float2 corner [[attribute(0)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]], uint splat_in [[instance_id]], constant View& view [[buffer(1)]], texture2d<float> splats [[texture(0)]]) {
    float2 corner = in_.corner;
    int splat = int(splat_in);
    int row = int(view.info.x);
    int2 at = int2(2 * (splat % row), splat / row);
    float4 a = splats.read(uint2(at));
    float4 b = splats.read(uint2(at + int2(1, 0)));
    float radius = b.z;
    if ((splat >= int(view.info.y)) || (!(radius > 0.0f))) {
        return Corner{float4(2.0f, 2.0f, 2.0f, 1.0f), float2(0.0f), float3(0.0f), float4(0.0f)};
    }
    float3 place = float3((a.xy - view.viewport.xy * 0.5f) * b.y / view.viewport.zw, -b.y);
    float4 clip = view.projection * float4(place, 1.0f);
    float2 offset = corner * radius;
    uint c = as_type<uint>(b.w);
    float4 tint = float4(float(c & 255u), float((c >> 8) & 255u), float((c >> 16) & 255u), float(c >> 24)) / 255.0f;
    return Corner{float4(clip.xy + offset * 2.0f / view.viewport.xy * clip.w, clip.zw), offset, float3(a.zw, b.x), tint};
}

fragment float4 fs_main(Corner corner [[stage_in]], constant View& view [[buffer(1)]]) {
    float2 p = corner.offset;
    float3 e = corner.ellipse;
    float power = (-0.5f) * (e.x * p.x * p.x + e.z * p.y * p.y) - e.y * p.x * p.y;
    float alpha = min(0.99f, corner.tint.w * exp(power));
    if ((power > 0.0f) || (alpha < max(1.0f / 255.0f, view.info.z))) {
        if (true) {
            discard_fragment();
            return float4(0.0f);
        }
    }
    float3 rgb = corner.tint.xyz;
    return float4(rgb * alpha, alpha);
}
#endif
)");

} // namespace nemi::render::splat_draw
