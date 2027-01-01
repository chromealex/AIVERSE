// Made by tools/fledge/shaders.py from sculpt_mask.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::sculpt_mask {

inline constexpr const char* kVertex = R"(
struct View {
    mat4x4 projection;
};
struct Mask {
    vec4 alpha;
    vec4 place;
    vec4 turn;
};
struct Corner {
    vec4 position;
    uvec4 number;
    vec2 uv;
    float alpha;
};
layout(std140) uniform U0 { View u0; };

layout(std140) uniform U1 { Mask u1; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec4 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
flat out uvec4 _vs2fs_location0;
smooth out vec2 _vs2fs_location1;
smooth out float _vs2fs_location2;

void main() {
    vec3 world = _p2vs_location0;
    vec4 number = _p2vs_location1;
    vec4 uv_alpha = _p2vs_location2;
    Mask mask = u1;
    vec2 uv = (uv_alpha.xy * mask.place.zw);
    float c = cos(mask.turn.x);
    float s = sin(mask.turn.x);
    mat4x4 _e17 = u0.projection;
    Corner _tmp_return = Corner((_e17 * vec4(world, 1.0)), uvec4(uvec4(((number * 255.0) + vec4(0.5)))), (vec2(((c * uv.x) + (s * uv.y)), ((c * uv.y) - (s * uv.x))) + mask.place.xy), uv_alpha.z);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.number;
    _vs2fs_location1 = _tmp_return.uv;
    _vs2fs_location2 = _tmp_return.alpha;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Mask {
    vec4 alpha;
    vec4 place;
    vec4 turn;
};
struct Corner {
    vec4 position;
    uvec4 number;
    vec2 uv;
    float alpha;
};
layout(std140) uniform U1 { Mask u1; };

uniform highp sampler2D tex0;

flat in uvec4 _vs2fs_location0;
smooth in vec2 _vs2fs_location1;
smooth in float _vs2fs_location2;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2);
    Mask mask = u1;
    vec4 _e6 = texture(tex0, vec2(corner.uv));
    float alpha = ((_e6.w * mask.alpha.x) * corner.alpha);
    if ((alpha < mask.alpha.y)) {
        if (true) {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    _fs2p_location0 = (vec4(vec4(corner.number)) / vec4(255.0));
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct View {
    float4x4 projection;
};

struct Mask {
    float4 alpha;
    float4 place;
    float4 turn;
};

struct Corner {
    float4 position [[position]];
    uint4 number [[user(locn0)]] [[flat]];
    float2 uv [[user(locn1)]];
    float alpha [[user(locn2)]];
};

struct vs_main_in {
    float3 world [[attribute(0)]];
    float4 number [[attribute(1)]];
    float4 uv_alpha [[attribute(2)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]], constant View& view [[buffer(1)]], constant Mask& mask [[buffer(2)]]) {
    float3 world = in_.world;
    float4 number = in_.number;
    float4 uv_alpha = in_.uv_alpha;
    float2 uv = uv_alpha.xy * mask.place.zw;
    float c = cos(mask.turn.x);
    float s = sin(mask.turn.x);
    return Corner{view.projection * float4(world, 1.0f), uint4(uint4(number * 255.0f + 0.5f)), float2(c * uv.x + s * uv.y, c * uv.y - s * uv.x) + mask.place.xy, uv_alpha.z};
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Mask& mask [[buffer(2)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    float alpha = picture.sample(picture_sampler, corner.uv).w * mask.alpha.x * corner.alpha;
    if (alpha < mask.alpha.y) {
        if (true) {
            discard_fragment();
            return float4(0.0f);
        }
    }
    return float4(float4(corner.number)) / 255.0f;
}
)");

} // namespace nemi::render::sculpt_mask
