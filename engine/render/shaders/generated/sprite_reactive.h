// Made by tools/fledge/shaders.py from sprite_reactive.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::sprite_reactive {

inline constexpr const char* kVertex = R"(
struct View {
    mat4x4 projection;
    vec4 size;
};
struct Corner {
    vec4 position;
    vec2 uv;
    float alpha;
};
layout(std140) uniform U0 { View u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec2 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
smooth out vec2 _vs2fs_location0;
smooth out float _vs2fs_location1;

void main() {
    vec3 at = _p2vs_location0;
    vec2 uv = _p2vs_location1;
    vec4 colour = _p2vs_location2;
    mat4x4 _e5 = u0.projection;
    Corner _tmp_return = Corner((_e5 * vec4(at, 1.0)), uv, colour.w);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.alpha;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct View {
    mat4x4 projection;
    vec4 size;
};
struct Corner {
    vec4 position;
    vec2 uv;
    float alpha;
};
layout(std140) uniform U0 { View u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

smooth in vec2 _vs2fs_location0;
smooth in float _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    vec4 _e4 = texture(tex0, vec2(corner.uv));
    float alpha = clamp((_e4.w * corner.alpha), 0.0, 1.0);
    vec4 _e17 = u0.size;
    vec4 _e21 = textureLod(tex1, vec2((corner.position.xy / _e17.xy)), 0.0);
    float scene = _e21.x;
    if (((corner.position.z > (scene + 0.0015)) || (alpha < 0.002))) {
        if (true) {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    _fs2p_location0 = vec4(alpha, 0.0, 0.0, 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct View {
    float4x4 projection;
    float4 size_;
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float alpha [[user(locn1)]];
};

struct vs_main_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(1)]];
    float4 colour [[attribute(2)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]], constant View& view [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    float4 colour = in_.colour;
    return Corner{view.projection * float4(at, 1.0f), uv, colour.w};
}

fragment float4 fs_main(Corner corner [[stage_in]], constant View& view [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> depth [[texture(1)]], sampler depth_sampler [[sampler(1)]]) {
    float alpha = clamp(picture.sample(picture_sampler, corner.uv).w * corner.alpha, 0.0f, 1.0f);
    float scene = depth.sample(depth_sampler, corner.position.xy / view.size_.xy, level(0.0f)).x;
    if ((corner.position.z > scene + 0.0015f) || (alpha < 0.002f)) {
        if (true) {
            discard_fragment();
            return float4(0.0f);
        }
    }
    return float4(alpha, 0.0f, 0.0f, 1.0f);
}
)");

} // namespace nemi::render::sprite_reactive
