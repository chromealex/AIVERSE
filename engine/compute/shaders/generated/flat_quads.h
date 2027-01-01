// Made by tools/fledge/shaders.py from flat_quads.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::flat_quads {

namespace splash {

inline constexpr const char* kVertex = R"(
struct Corner {
    vec4 position;
    vec2 uv;
    vec4 tint;
};
layout(std140) uniform U0 { vec4 u0; };

layout(location = 0) in vec2 _p2vs_location0;
layout(location = 1) in vec2 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
smooth out vec2 _vs2fs_location0;
smooth out vec4 _vs2fs_location1;

void main() {
    vec2 at = _p2vs_location0;
    vec2 uv = _p2vs_location1;
    vec4 tint = _p2vs_location2;
    float _e6 = u0.x;
    float _e15 = u0.y;
    Corner _tmp_return = Corner(vec4((((at.x / _e6) * 2.0) - 1.0), (1.0 - ((at.y / _e15) * 2.0)), 0.0, 1.0), uv, tint);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.tint;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    vec2 uv;
    vec4 tint;
};
uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    vec4 _e4 = texture(tex0, vec2(corner.uv));
    _fs2p_location0 = (_e4 * corner.tint);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float4 tint [[user(locn1)]];
};

struct splash_vertex_in {
    float2 at [[attribute(0)]];
    float2 uv [[attribute(1)]];
    float4 tint [[attribute(2)]];
};

vertex Corner vs_main(splash_vertex_in in_ [[stage_in]], constant float4& target_size [[buffer(1)]]) {
    float2 at = in_.at;
    float2 uv = in_.uv;
    float4 tint = in_.tint;
    return Corner{float4(at.x / target_size.x * 2.0f - 1.0f, 1.0f - at.y / target_size.y * 2.0f, 0.0f, 1.0f), uv, tint};
}

fragment float4 fs_main(Corner corner [[stage_in]], texture2d<float> picture [[texture(0)]], sampler pixels [[sampler(0)]]) {
    return picture.sample(pixels, corner.uv) * corner.tint;
}

)");

} // namespace splash

namespace spine {

inline constexpr const char* kVertex = R"(
struct Corner {
    vec4 position;
    vec2 uv;
    vec4 tint;
};
struct Figure {
    mat4x4 place;
    vec4 options;
    vec4 tint;
};
layout(std140) uniform U0 { Figure u0; };

layout(location = 0) in vec2 _p2vs_location0;
layout(location = 1) in vec2 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
smooth out vec2 _vs2fs_location0;
smooth out vec4 _vs2fs_location1;

void main() {
    vec2 at_1 = _p2vs_location0;
    vec2 uv_1 = _p2vs_location1;
    vec4 tint_1 = _p2vs_location2;
    Figure figure = u0;
    Corner _tmp_return = Corner((figure.place * vec4(at_1, 0.0, 1.0)), uv_1, (tint_1 * figure.tint));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.tint;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    vec2 uv;
    vec4 tint;
};
struct Figure {
    mat4x4 place;
    vec4 options;
    vec4 tint;
};
layout(std140) uniform U0 { Figure u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    vec4 t = vec4(0.0);
    vec4 c = vec4(0.0);
    Figure figure = u0;
    vec4 _e6 = texture(tex0, vec2(corner_1.uv));
    t = _e6;
    if ((figure.options.x < 0.5)) {
        vec4 _e12 = t;
        float _e15 = t.w;
        float _e18 = t.w;
        t = vec4((_e12.xyz * _e15), _e18);
    }
    vec4 _e20 = t;
    c = (_e20 * vec4((corner_1.tint.xyz * corner_1.tint.w), corner_1.tint.w));
    if ((figure.options.y > 0.5)) {
        vec4 _e35 = c;
        c = vec4(_e35.xyz, 0.0);
    }
    if ((figure.options.z > 0.5)) {
        vec4 _e43 = c;
        float _e46 = c.w;
        float _e52 = c.w;
        c = vec4((_e43.xyz + vec3((1.0 - _e46))), _e52);
    }
    vec4 _e54 = c;
    _fs2p_location0 = _e54;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float4 tint [[user(locn1)]];
};

struct Figure {
    float4x4 place;
    float4 options;
    float4 tint;
};

struct spine_vertex_in {
    float2 at [[attribute(0)]];
    float2 uv [[attribute(1)]];
    float4 tint [[attribute(2)]];
};

vertex Corner vs_main(spine_vertex_in in_ [[stage_in]], constant Figure& figure [[buffer(1)]]) {
    float2 at = in_.at;
    float2 uv = in_.uv;
    float4 tint = in_.tint;
    return Corner{figure.place * float4(at, 0.0f, 1.0f), uv, tint * figure.tint};
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Figure& figure [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler pixels [[sampler(0)]]) {
    float4 t = picture.sample(pixels, corner.uv);
    if (figure.options.x < 0.5f) {
        t = float4(t.xyz * t.w, t.w);
    }
    float4 c = t * float4(corner.tint.xyz * corner.tint.w, corner.tint.w);
    if (figure.options.y > 0.5f) {
        c = float4(c.xyz, 0.0f);
    }
    if (figure.options.z > 0.5f) {
        c = float4(c.xyz + (1.0f - c.w), c.w);
    }
    return c;
}
)");

} // namespace spine

} // namespace nemi::render::flat_quads
