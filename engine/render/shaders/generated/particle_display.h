// Made by tools/fledge/shaders.py from particle_display.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::particle_display {

inline constexpr const char* kVertex = R"(
struct View {
    mat4x4 projection;
    vec4 camera;
    vec4 size;
};
struct S1_Corner {
    vec4 position;
    vec2 uv;
    vec4 colour;
};
layout(std140) uniform U0 { View u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec2 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
smooth out vec2 _vs2fs_location0;
smooth out vec4 _vs2fs_location1;

void main() {
    vec3 at = _p2vs_location0;
    vec2 uv = _p2vs_location1;
    vec4 tint = _p2vs_location2;
    View view = u0;
    float clear = exp((-(length((at - view.camera.xyz))) * view.camera.w));
    S1_Corner _tmp_return = S1_Corner((view.projection * vec4(at, 1.0)), uv, vec4(tint.xyz, (tint.w * clear)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.colour;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct View {
    mat4x4 projection;
    vec4 camera;
    vec4 size;
};
struct S1_Corner {
    vec4 position;
    vec2 uv;
    vec4 colour;
};
layout(std140) uniform U0 { View u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    S1_Corner corner = S1_Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    vec4 _e4 = texture(tex0, vec2(corner.uv));
    vec4 c = (_e4 * corner.colour);
    vec4 _e15 = u0.size;
    vec4 _e19 = textureLod(tex1, vec2((corner.position.xy / _e15.xy)), 0.0);
    if ((corner.position.z > (_e19.x + 1e-6))) {
        if (true) {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    _fs2p_location0 = c;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct View {
    float4x4 projection;
    float4 camera;
    float4 size_;
};

struct S1_Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float4 colour [[user(locn1)]];
};

struct vs_main_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(1)]];
    float4 tint [[attribute(2)]];
};

vertex S1_Corner vs_main(vs_main_in in_ [[stage_in]], constant View& view [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    float4 tint = in_.tint;
    float clear = exp((-length(at - view.camera.xyz)) * view.camera.w);
    return S1_Corner{view.projection * float4(at, 1.0f), uv, float4(tint.xyz, tint.w * clear)};
}

fragment float4 fs_main(S1_Corner corner [[stage_in]], constant View& view [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> depth [[texture(1)]], sampler depth_sampler [[sampler(1)]]) {
    float4 c = picture.sample(picture_sampler, corner.uv) * corner.colour;
    if (corner.position.z > depth.sample(depth_sampler, corner.position.xy / view.size_.xy, level(0.0f)).x + 1e-6f) {
        if (true) {
            discard_fragment();
            return float4(0.0f);
        }
    }
    return c;
}
)");

} // namespace nemi::render::particle_display
