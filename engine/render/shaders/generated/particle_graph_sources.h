// Made by tools/fledge/shaders.py from particle_graph_sources.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::particle_graph_sources {

inline constexpr const char* kVertex = R"(
struct View {
    mat4x4 projection;
    vec4 fog;
    vec4 camera;
    vec4 look;
    vec4 right;
    vec4 up;
    vec4 sources[16];
    vec4 tints[16];
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec4 colour;
    vec4 particle;
    vec3 world;
    vec4 clip;
    vec4 own;
};
layout(std140) uniform U0 { View u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec2 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
layout(location = 3) in vec4 _p2vs_location3;
layout(location = 4) in vec4 _p2vs_location4;
smooth out vec2 _vs2fs_location0;
smooth out vec4 _vs2fs_location1;
smooth out vec4 _vs2fs_location2;
smooth out vec3 _vs2fs_location3;
smooth out vec4 _vs2fs_location4;
smooth out vec4 _vs2fs_location5;

void main() {
    vec3 at = _p2vs_location0;
    vec2 uv = _p2vs_location1;
    vec4 tint = _p2vs_location2;
    vec4 particle = _p2vs_location3;
    vec4 source = _p2vs_location4;
    vec4 own = vec4(1.0);
    int k = 0;
    mat4x4 _e7 = u0.projection;
    vec4 clip_1 = (_e7 * vec4(at, 1.0));
    float _e17 = u0.look.w;
    int k_end1_ = min(int(_e17), 16);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e51 = k;
            k = (_e51 + 1);
        }
        loop_init = false;
        int _e23 = k;
        if ((_e23 < k_end1_)) {
        } else {
            break;
        }
        {
            int _e27 = k;
            vec4 b_3_ = u0.sources[_e27];
            if (((((source.x == b_3_.x) && (source.y == b_3_.y)) && (source.z == b_3_.z)) && (source.w == b_3_.w))) {
                int _e47 = k;
                vec4 _e49 = u0.tints[_e47];
                own = _e49;
                break;
            }
        }
    }
    vec4 fog_6_ = u0.fog;
    vec4 camera_7_ = u0.camera;
    vec4 look_8_ = u0.look;
    float f_9_ = (1.0 - exp((-(length((at - camera_7_.xyz))) * fog_6_.w)));
    vec3 into_10_ = mix((fog_6_.xyz * mix(1.0, tint.w, look_8_.y)), vec3(1.0), look_8_.z);
    vec4 _e94 = own;
    Corner _tmp_return = Corner(clip_1, uv, vec4(mix(tint.xyz, into_10_, (f_9_ * (1.0 - look_8_.x))), (tint.w * (1.0 - (f_9_ * look_8_.x)))), particle, at, clip_1, _e94);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.colour;
    _vs2fs_location2 = _tmp_return.particle;
    _vs2fs_location3 = _tmp_return.world;
    _vs2fs_location4 = _tmp_return.clip;
    _vs2fs_location5 = _tmp_return.own;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct View {
    mat4x4 projection;
    vec4 fog;
    vec4 camera;
    vec4 look;
    vec4 right;
    vec4 up;
    vec4 sources[16];
    vec4 tints[16];
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec4 colour;
    vec4 particle;
    vec3 world;
    vec4 clip;
    vec4 own;
};
layout(std140) uniform U0 { View u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

uniform highp sampler2D tex3;

uniform highp sampler2D tex4;

smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
smooth in vec4 _vs2fs_location2;
smooth in vec3 _vs2fs_location3;
smooth in vec4 _vs2fs_location4;
smooth in vec4 _vs2fs_location5;
layout(location = 0) out vec4 _fs2p_location0;

vec4 graph(vec2 sg_uv, vec2 sg_screen, vec3 sg_world, vec3 sg_view, vec4 sg_color, vec4 sg_particle, float sg_time, vec4 sg_input, highp sampler2D sg_picture, highp sampler2D sg_first, highp sampler2D sg_second, highp sampler2D sg_third, highp sampler2D sg_fourth) {
    /*graph*/
}

vec2 screen(vec4 clip) {
    return (((clip.xy / vec2(max(abs(clip.w), 1e-5))) * 0.5) + vec2(0.5));
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4, _vs2fs_location5);
    vec2 _e3 = screen(corner.clip);
    vec4 _e7 = u0.camera;
    vec4 _e17 = texture(tex0, vec2(corner.uv));
    vec4 _e30 = graph(corner.uv, _e3, corner.world, (_e7.xyz - corner.world), corner.colour, corner.particle, 0.0, (_e17 * corner.colour), tex0, tex1, tex2, tex3, tex4);
    _fs2p_location0 = (_e30 * corner.own);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct View {
    float4x4 projection;
    float4 fog;
    float4 camera;
    float4 look;
    float4 right;
    float4 up;
    float4 sources[16];
    float4 tints[16];
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float4 colour [[user(locn1)]];
    float4 particle [[user(locn2)]];
    float3 world [[user(locn3)]];
    float4 clip [[user(locn4)]];
    float4 own [[user(locn5)]];
};

inline __attribute__((always_inline)) bool same(float4 a, float4 b) {
    return (((a.x == b.x) && (a.y == b.y)) && (a.z == b.z)) && (a.w == b.w);
}

inline __attribute__((always_inline)) float4 fogged(float4 c, float3 at, float4 fog, float4 camera, float4 look) {
    float f = 1.0f - exp((-length(at - camera.xyz)) * fog.w);
    float3 into = mix(fog.xyz * mix(1.0f, c.w, look.y), float3(1.0f), look.z);
    return float4(mix(c.xyz, into, f * (1.0f - look.x)), c.w * (1.0f - f * look.x));
}

struct vs_main_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(1)]];
    float4 tint [[attribute(2)]];
    float4 particle [[attribute(3)]];
    float4 source [[attribute(4)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]], constant View& view [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    float4 tint = in_.tint;
    float4 particle = in_.particle;
    float4 source = in_.source;
    float4 clip = view.projection * float4(at, 1.0f);
    float4 own = float4(1.0f);
    for (int k = 0, k_end1 = min(int(view.look.w), 16); k < k_end1; k++) {
        if (same(source, view.sources[k])) {
            own = view.tints[k];
            break;
        }
    }
    return Corner{clip, uv, fogged(tint, at, view.fog, view.camera, view.look), particle, at, clip, own};
}

inline __attribute__((always_inline)) float4 graph(float2 sg_uv, float2 sg_screen, float3 sg_world, float3 sg_view, float4 sg_color, float4 sg_particle, float sg_time, float4 sg_input, texture2d<float> sg_picture, sampler sg_picture_sampler, texture2d<float> sg_first, sampler sg_first_sampler, texture2d<float> sg_second, sampler sg_second_sampler, texture2d<float> sg_third, sampler sg_third_sampler, texture2d<float> sg_fourth, sampler sg_fourth_sampler) {
    /*graph*/
}

inline __attribute__((always_inline)) float2 screen(float4 clip) {
    return clip.xy / max(abs(clip.w), 1e-5f) * 0.5f + 0.5f;
}

fragment float4 fs_main(Corner corner [[stage_in]], constant View& view [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> first [[texture(1)]], sampler first_sampler [[sampler(1)]], texture2d<float> second [[texture(2)]], sampler second_sampler [[sampler(2)]], texture2d<float> third [[texture(3)]], sampler third_sampler [[sampler(3)]], texture2d<float> fourth [[texture(4)]], sampler fourth_sampler [[sampler(4)]]) {
    float4 c = graph(corner.uv, screen(corner.clip), corner.world, view.camera.xyz - corner.world, corner.colour, corner.particle, 0.0f, picture.sample(picture_sampler, corner.uv) * corner.colour, picture, picture_sampler, first, first_sampler, second, second_sampler, third, third_sampler, fourth, fourth_sampler);
    return c * corner.own;
}
)");

} // namespace nemi::render::particle_graph_sources
