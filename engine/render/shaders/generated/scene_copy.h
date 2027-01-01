// Made by tools/fledge/shaders.py from scene_copy.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::scene_copy {

inline constexpr const char* kVertex = R"(
struct Corner {
    vec4 position;
    vec2 uv;
};
layout(std140) uniform U0 { vec4 u0; };

layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    vec2 uv = ((at * 0.5) + vec2(0.5));
    float _e16 = u0.x;
    Corner _tmp_return = Corner(vec4(at, 0.0, 1.0), vec2(uv.x, ((_e16 > 0.5) ? (1.0 - uv.y) : uv.y)));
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
struct Pixel {
    vec4 colour;
    float depth;
};
layout(std140) uniform U0 { vec4 u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    float _e3 = u0.y;
    if ((_e3 > 0.5)) {
        ivec2 pixel = ivec2(ivec2(corner.position.xy));
        vec4 _e12 = texelFetch(tex0, pixel, 0);
        vec4 _e15 = texelFetch(tex1, pixel, 0);
        Pixel _tmp_return = Pixel(_e12, _e15.x);
        _fs2p_location0 = _tmp_return.colour;
        gl_FragDepth = _tmp_return.depth;
        return;
    }
    vec4 _e22 = textureLod(tex0, vec2(corner.uv), 0.0);
    vec4 _e27 = textureLod(tex1, vec2(corner.uv), 0.0);
    Pixel _tmp_return = Pixel(_e22, _e27.x);
    _fs2p_location0 = _tmp_return.colour;
    gl_FragDepth = _tmp_return.depth;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

struct Pixel {
    float4 colour [[color(0)]];
    float depth [[depth(any)]];
};

struct vs_main_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]], constant float4& params [[buffer(1)]]) {
    float2 at = in_.at;
    float2 uv = at * 0.5f + 0.5f;
    return Corner{float4(at, 0.0f, 1.0f), float2(uv.x, select(uv.y, 1.0f - uv.y, params.x > 0.5f))};
}

fragment Pixel fs_main(Corner corner [[stage_in]], constant float4& params [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> depths [[texture(1)]], sampler depths_sampler [[sampler(1)]]) {
    if (params.y > 0.5f) {
        int2 pixel = int2(int2(corner.position.xy));
        return Pixel{picture.read(uint2(pixel)), depths.read(uint2(pixel)).x};
    }
    return Pixel{picture.sample(picture_sampler, corner.uv, level(0.0f)), depths.sample(depths_sampler, corner.uv, level(0.0f)).x};
}
)");

} // namespace nemi::render::scene_copy
