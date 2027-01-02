// Made by tools/fledge/shaders.py from ray_view_draw.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::ray_view_draw {

inline constexpr const char* kVertex = R"(
struct Corner {
    vec4 position;
    vec2 uv;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    Corner _tmp_return = Corner(vec4(at, 0.0, 1.0), vec2(((at.x * 0.5) + 0.5), (0.5 - (at.y * 0.5))));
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

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    vec4 _e4 = texture(tex0, vec2(corner.uv));
    _fs2p_location0 = vec4(_e4.xyz, 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

struct vs_main_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Corner{float4(at, 0.0f, 1.0f), float2(at.x * 0.5f + 0.5f, 0.5f - at.y * 0.5f)};
}

fragment float4 fs_main(Corner corner [[stage_in]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    return float4(picture.sample(picture_sampler, corner.uv).xyz, 1.0f);
}
)");

} // namespace nemi::render::ray_view_draw
