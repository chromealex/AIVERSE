// Made by tools/fledge/shaders.py from canvas_draw.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::canvas_draw {

namespace brush {

inline constexpr const char* kVertex = R"(
struct Stroke {
    vec4 ends;
    vec4 tint;
    vec4 options;
};
struct Corner {
    vec4 position;
    vec2 uv;
};
layout(std140) uniform U0 { Stroke u0; };

layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    float _e14 = u0.options.z;
    Corner _tmp_return = Corner(vec4(((at.x * 2.0) - 1.0), (((at.y * 2.0) - 1.0) * _e14), 0.0, 1.0), at);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Stroke {
    vec4 ends;
    vec4 tint;
    vec4 options;
};
struct Corner {
    vec4 position;
    vec2 uv;
};
layout(std140) uniform U0 { Stroke u0; };

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    Stroke stroke = u0;
    vec2 shape = vec2(stroke.options.w, 1.0);
    vec2 a = (stroke.ends.xy * shape);
    vec2 d = ((stroke.ends.zw * shape) - a);
    vec2 p = ((corner.uv * shape) - a);
    float t = clamp((dot(p, d) / max(dot(d, d), 1e-7)), 0.0, 1.0);
    float cover = (1.0 - smoothstep((stroke.options.x - stroke.options.y), stroke.options.x, length((p - (d * t)))));
    _fs2p_location0 = vec4(stroke.tint.xyz, (stroke.tint.w * cover));
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Stroke {
    float4 ends;
    float4 tint;
    float4 options;
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

struct canvas_vertex_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(canvas_vertex_in in_ [[stage_in]], constant Stroke& stroke [[buffer(1)]]) {
    float2 at = in_.at;
    return Corner{float4(at.x * 2.0f - 1.0f, (at.y * 2.0f - 1.0f) * stroke.options.z, 0.0f, 1.0f), at};
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Stroke& stroke [[buffer(1)]]) {
    float2 shape = float2(stroke.options.w, 1.0f);
    float2 a = stroke.ends.xy * shape;
    float2 d = stroke.ends.zw * shape - a;
    float2 p = corner.uv * shape - a;
    float t = clamp(dot(p, d) / max(dot(d, d), 1e-7f), 0.0f, 1.0f);
    float cover = 1.0f - smoothstep(stroke.options.x - stroke.options.y, stroke.options.x, length(p - d * t));
    return float4(stroke.tint.xyz, stroke.tint.w * cover);
}
)");

} // namespace brush

namespace copy {

inline constexpr const char* kVertex = R"(
struct Stroke {
    vec4 ends;
    vec4 tint;
    vec4 options;
};
struct Corner {
    vec4 position;
    vec2 uv;
};
layout(std140) uniform U0 { Stroke u0; };

layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    float _e14 = u0.options.z;
    Corner _tmp_return = Corner(vec4(((at.x * 2.0) - 1.0), (((at.y * 2.0) - 1.0) * _e14), 0.0, 1.0), at);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Stroke {
    vec4 ends;
    vec4 tint;
    vec4 options;
};
struct Corner {
    vec4 position;
    vec2 uv;
};
layout(std140) uniform U0 { Stroke u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0);
    Stroke stroke = u0;
    vec4 _e12 = texture(tex0, vec2(((corner_1.uv - stroke.ends.xy) / stroke.ends.zw)));
    _fs2p_location0 = _e12;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Stroke {
    float4 ends;
    float4 tint;
    float4 options;
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

struct canvas_vertex_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(canvas_vertex_in in_ [[stage_in]], constant Stroke& stroke [[buffer(1)]]) {
    float2 at = in_.at;
    return Corner{float4(at.x * 2.0f - 1.0f, (at.y * 2.0f - 1.0f) * stroke.options.z, 0.0f, 1.0f), at};
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Stroke& stroke [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler pixels [[sampler(0)]]) {
    return picture.sample(pixels, (corner.uv - stroke.ends.xy) / stroke.ends.zw);
}
)");

} // namespace copy

} // namespace nemi::render::canvas_draw
