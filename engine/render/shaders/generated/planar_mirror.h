// Made by tools/fledge/shaders.py from planar_mirror.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::planar_mirror {

inline constexpr const char* kVertex = R"(
struct Mirror {
    mat4x4 projection;
    vec4 tint;
    vec4 screen;
    vec4 eye;
    vec4 normal;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec3 place;
};
layout(std140) uniform U0 { Mirror u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec2 _p2vs_location1;
smooth out vec2 _vs2fs_location0;
smooth out vec3 _vs2fs_location1;

void main() {
    vec3 at = _p2vs_location0;
    vec2 uv = _p2vs_location1;
    mat4x4 _e4 = u0.projection;
    Corner _tmp_return = Corner((_e4 * vec4(at, 1.0)), uv, at);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.place;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Mirror {
    mat4x4 projection;
    vec4 tint;
    vec4 screen;
    vec4 eye;
    vec4 normal;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec3 place;
};
layout(std140) uniform U0 { Mirror u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

smooth in vec2 _vs2fs_location0;
smooth in vec3 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    float cover = 1.0;
    Mirror mirror = u0;
    vec2 screen = (corner.position.xy * mirror.screen.xy);
    if ((mirror.screen.z > 0.5)) {
        float facing = clamp(dot(normalize((mirror.eye.xyz - corner.place)), mirror.normal.xyz), 0.0, 1.0);
        vec4 _e28 = texture(tex1, vec2(corner.uv));
        cover = (_e28.x * (0.02 + (0.98 * pow((1.0 - facing), 5.0))));
    }
    vec4 _e46 = texture(tex0, vec2(vec2((1.0 - screen.x), screen.y)));
    float _e51 = cover;
    _fs2p_location0 = vec4((_e46.xyz * mirror.tint.xyz), _e51);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Mirror {
    float4x4 projection;
    float4 tint;
    float4 screen;
    float4 eye;
    float4 normal;
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float3 place [[user(locn1)]];
};

struct vs_main_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(1)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]], constant Mirror& mirror [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    return Corner{mirror.projection * float4(at, 1.0f), uv, at};
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Mirror& mirror [[buffer(1)]], texture2d<float> reflection [[texture(0)]], sampler reflection_sampler [[sampler(0)]], texture2d<float> mask [[texture(1)]], sampler mask_sampler [[sampler(1)]]) {
    float2 screen = corner.position.xy * mirror.screen.xy;
    float cover = 1.0f;
    if (mirror.screen.z > 0.5f) {
        float facing = clamp(dot(normalize(mirror.eye.xyz - corner.place), mirror.normal.xyz), 0.0f, 1.0f);
        cover = mask.sample(mask_sampler, corner.uv).x * (0.02f + 0.98f * powr(1.0f - facing, 5.0f));
    }
    return float4(reflection.sample(reflection_sampler, float2(1.0f - screen.x, screen.y)).xyz * mirror.tint.xyz, cover);
}
)");

} // namespace nemi::render::planar_mirror
