// Made by tools/fledge/shaders.py from checker_floor.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::checker_floor {

inline constexpr const char* kVertex = R"(
struct View {
    mat4x4 to_clip;
};
struct Corner {
    vec4 position;
    vec3 world;
};
layout(std140) uniform U0 { View u0; };

layout(location = 0) in vec3 _p2vs_location0;
smooth out vec3 _vs2fs_location0;

void main() {
    vec3 at = _p2vs_location0;
    mat4x4 _e3 = u0.to_clip;
    Corner _tmp_return = Corner((_e3 * vec4(at, 1.0)), at);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.world;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    vec3 world;
};
smooth in vec3 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    bool on_floor = (corner.world.z > 0.001);
    vec2 at_1 = floor(((on_floor ? corner.world.xz : corner.world.xy) * 10.0));
    float half_ = ((at_1.x + at_1.y) * 0.5);
    vec3 colour = (on_floor ? vec3(0.62, 0.6, 0.56) : vec3(0.48, 0.52, 0.58));
    _fs2p_location0 = vec4((colour * ((fract(half_) > 0.25) ? 1.0 : 0.75)), 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct View {
    float4x4 to_clip;
};

struct Corner {
    float4 position [[position]];
    float3 world [[user(locn0)]];
};

struct vs_main_in {
    float3 at [[attribute(0)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]], constant View& view [[buffer(1)]]) {
    float3 at = in_.at;
    return Corner{view.to_clip * float4(at, 1.0f), at};
}

fragment float4 fs_main(Corner corner [[stage_in]]) {
    bool on_floor = corner.world.z > 0.001f;
    float2 at = floor(select(corner.world.xy, corner.world.xz, on_floor) * 10.0f);
    float half_ = (at.x + at.y) * 0.5f;
    float3 colour = select(float3(0.48f, 0.52f, 0.58f), float3(0.62f, 0.6f, 0.56f), on_floor);
    return float4(colour * select(0.75f, 1.0f, fract(half_) > 0.25f), 1.0f);
}
)");

} // namespace nemi::render::checker_floor
