// Made by tools/fledge/shaders.py from particle_graph_display.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::particle_graph_display {

inline constexpr const char* kVertex = R"(
struct View {
    mat4x4 projection;
    vec4 camera;
    vec4 size;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec4 colour;
    vec4 particle;
    vec3 world;
    vec4 clip;
};
layout(std140) uniform U0 { View u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec2 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
layout(location = 3) in vec4 _p2vs_location3;
smooth out vec2 _vs2fs_location0;
smooth out vec4 _vs2fs_location1;
smooth out vec4 _vs2fs_location2;
smooth out vec3 _vs2fs_location3;
smooth out vec4 _vs2fs_location4;

void main() {
    vec3 at = _p2vs_location0;
    vec2 uv = _p2vs_location1;
    vec4 tint = _p2vs_location2;
    vec4 particle = _p2vs_location3;
    View view = u0;
    vec4 clip_1 = (view.projection * vec4(at, 1.0));
    Corner _tmp_return = Corner(clip_1, uv, vec4(tint.xyz, (tint.w * exp((-(length((at - view.camera.xyz))) * view.camera.w)))), particle, at, clip_1);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.colour;
    _vs2fs_location2 = _tmp_return.particle;
    _vs2fs_location3 = _tmp_return.world;
    _vs2fs_location4 = _tmp_return.clip;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct View {
    mat4x4 projection;
    vec4 camera;
    vec4 size;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec4 colour;
    vec4 particle;
    vec3 world;
    vec4 clip;
};
layout(std140) uniform U0 { View u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

uniform highp sampler2D tex3;

uniform highp sampler2D tex4;

uniform highp sampler2D tex5;

smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
smooth in vec4 _vs2fs_location2;
smooth in vec3 _vs2fs_location3;
smooth in vec4 _vs2fs_location4;
layout(location = 0) out vec4 _fs2p_location0;

vec4 graph(vec2 sg_uv, vec2 sg_screen, vec3 sg_world, vec3 sg_view, vec4 sg_color, vec4 sg_particle, float sg_time, vec4 sg_input, highp sampler2D sg_picture, highp sampler2D sg_first, highp sampler2D sg_second, highp sampler2D sg_third, highp sampler2D sg_fourth) {
    /*graph*/
}

vec2 screen(vec4 clip) {
    return (((clip.xy / vec2(max(abs(clip.w), 1e-5))) * 0.5) + vec2(0.5));
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4);
    View view = u0;
    vec2 _e5 = screen(corner.clip);
    vec4 _e18 = texture(tex0, vec2(corner.uv));
    vec4 _e31 = graph(corner.uv, _e5, corner.world, (view.camera.xyz - corner.world), corner.colour, corner.particle, view.size.z, (_e18 * corner.colour), tex0, tex1, tex2, tex3, tex4);
    vec4 _e42 = textureLod(tex5, vec2((corner.position.xy / view.size.xy)), 0.0);
    if ((corner.position.z > (_e42.x + 1e-6))) {
        if (true) {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    _fs2p_location0 = _e31;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct View {
    float4x4 projection;
    float4 camera;
    float4 size_;
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float4 colour [[user(locn1)]];
    float4 particle [[user(locn2)]];
    float3 world [[user(locn3)]];
    float4 clip [[user(locn4)]];
};

struct vs_main_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(1)]];
    float4 tint [[attribute(2)]];
    float4 particle [[attribute(3)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]], constant View& view [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    float4 tint = in_.tint;
    float4 particle = in_.particle;
    float4 clip = view.projection * float4(at, 1.0f);
    return Corner{clip, uv, float4(tint.xyz, tint.w * exp((-length(at - view.camera.xyz)) * view.camera.w)), particle, at, clip};
}

inline __attribute__((always_inline)) float4 graph(float2 sg_uv, float2 sg_screen, float3 sg_world, float3 sg_view, float4 sg_color, float4 sg_particle, float sg_time, float4 sg_input, texture2d<float> sg_picture, sampler sg_picture_sampler, texture2d<float> sg_first, sampler sg_first_sampler, texture2d<float> sg_second, sampler sg_second_sampler, texture2d<float> sg_third, sampler sg_third_sampler, texture2d<float> sg_fourth, sampler sg_fourth_sampler) {
    /*graph*/
}

inline __attribute__((always_inline)) float2 screen(float4 clip) {
    return clip.xy / max(abs(clip.w), 1e-5f) * 0.5f + 0.5f;
}

fragment float4 fs_main(Corner corner [[stage_in]], constant View& view [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> first [[texture(1)]], sampler first_sampler [[sampler(1)]], texture2d<float> second [[texture(2)]], sampler second_sampler [[sampler(2)]], texture2d<float> third [[texture(3)]], sampler third_sampler [[sampler(3)]], texture2d<float> fourth [[texture(4)]], sampler fourth_sampler [[sampler(4)]], texture2d<float> depth [[texture(5)]], sampler depth_sampler [[sampler(5)]]) {
    float4 c = graph(corner.uv, screen(corner.clip), corner.world, view.camera.xyz - corner.world, corner.colour, corner.particle, view.size_.z, picture.sample(picture_sampler, corner.uv) * corner.colour, picture, picture_sampler, first, first_sampler, second, second_sampler, third, third_sampler, fourth, fourth_sampler);
    if (corner.position.z > depth.sample(depth_sampler, corner.position.xy / view.size_.xy, level(0.0f)).x + 1e-6f) {
        if (true) {
            discard_fragment();
            return float4(0.0f);
        }
    }
    return c;
}
)");

} // namespace nemi::render::particle_graph_display
