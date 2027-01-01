// Made by tools/fledge/shaders.py from sculpt_id.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::sculpt_id {

inline constexpr const char* kVertex = R"(
struct View {
    mat4x4 projection;
};
struct Corner {
    vec4 position;
    uvec4 number;
};
layout(std140) uniform U0 { View u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec4 _p2vs_location1;
flat out uvec4 _vs2fs_location0;

void main() {
    vec3 world = _p2vs_location0;
    vec4 number = _p2vs_location1;
    mat4x4 _e4 = u0.projection;
    Corner _tmp_return = Corner((_e4 * vec4(world, 1.0)), uvec4(uvec4(((number * 255.0) + vec4(0.5)))));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.number;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    uvec4 number;
};
flat in uvec4 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    _fs2p_location0 = (vec4(vec4(corner.number)) / vec4(255.0));
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct View {
    float4x4 projection;
};

struct Corner {
    float4 position [[position]];
    uint4 number [[user(locn0)]] [[flat]];
};

struct vs_main_in {
    float3 world [[attribute(0)]];
    float4 number [[attribute(1)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]], constant View& view [[buffer(1)]]) {
    float3 world = in_.world;
    float4 number = in_.number;
    return Corner{view.projection * float4(world, 1.0f), uint4(uint4(number * 255.0f + 0.5f))};
}

fragment float4 fs_main(Corner corner [[stage_in]]) {
    return float4(float4(corner.number)) / 255.0f;
}
)");

} // namespace nemi::render::sculpt_id
