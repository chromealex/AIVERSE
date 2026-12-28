// Made by tools/fledge/shaders.py from scene_flat.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::scene_flat {

namespace shade {

inline constexpr const char* kVertex = R"(
struct S2_Frame {
    mat4x4 view_projection;
    mat4x4 sun_projection;
    mat4x4 from_clip;
    vec4 sun;
    vec4 sun_colour;
    vec4 sky;
    vec4 ground;
    vec4 fog;
    vec4 eye;
    vec4 shadow;
    vec4 quality;
    vec4 field;
    vec4 field_height;
    vec4 view;
    vec4 screen_rays;
    mat4x4 far_sun_projection;
    vec4 far_sun;
};
struct Place {
    vec4 position;
};
layout(std140) uniform U0 { mat4x4 u0; };

layout(std140) uniform U1 { S2_Frame u1; };

layout(location = 0) in vec3 _p2vs_location0;

void main() {
    vec3 at = _p2vs_location0;
    mat4x4 _e3 = u1.sun_projection;
    mat4x4 _e5 = u0;
    Place _tmp_return = Place((_e3 * (_e5 * vec4(at, 1.0))));
    gl_Position = _tmp_return.position;
    return;
}
)";

inline constexpr const char* kFragment = R"(
void main() {
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if NEMI_HDR
struct S2_Frame {
    float4x4 view_projection;
    float4x4 sun_projection;
    float4x4 from_clip;
    float4 sun;
    float4 sun_colour;
    float4 sky;
    float4 ground;
    float4 fog;
    float4 eye;
    float4 shadow;
    float4 quality;
    float4 field;
    float4 field_height;
    float4 view;
    float4 screen_rays;
    float4x4 far_sun_projection;
    float4 far_sun;
};

struct Place {
    float4 position [[position]];
};

struct shade_vertex_in {
    float3 at [[attribute(0)]];
};

vertex Place vs_main(shade_vertex_in in_ [[stage_in]], constant float4x4& model [[buffer(1)]], constant S2_Frame& frame [[buffer(2)]]) {
    float3 at = in_.at;
    return Place{frame.sun_projection * (model * float4(at, 1.0f))};
}

fragment void fs_main() {
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float4 shown(float4 c) {
    {
        return float4(from_srgb(c.xyz), c.w);
    }
}
#else
struct S2_Frame {
    float4x4 view_projection;
    float4x4 sun_projection;
    float4x4 from_clip;
    float4 sun;
    float4 sun_colour;
    float4 sky;
    float4 ground;
    float4 fog;
    float4 eye;
    float4 shadow;
    float4 quality;
    float4 field;
    float4 field_height;
    float4 view;
    float4 screen_rays;
    float4x4 far_sun_projection;
    float4 far_sun;
};

struct Place {
    float4 position [[position]];
};

struct shade_vertex_in {
    float3 at [[attribute(0)]];
};

vertex Place vs_main(shade_vertex_in in_ [[stage_in]], constant float4x4& model [[buffer(1)]], constant S2_Frame& frame [[buffer(2)]]) {
    float3 at = in_.at;
    return Place{frame.sun_projection * (model * float4(at, 1.0f))};
}

fragment void fs_main() {
}

#endif
)");

} // namespace shade

namespace lines {

inline constexpr const char* kVertex = R"(
struct S2_Frame {
    mat4x4 view_projection;
    mat4x4 sun_projection;
    mat4x4 from_clip;
    vec4 sun;
    vec4 sun_colour;
    vec4 sky;
    vec4 ground;
    vec4 fog;
    vec4 eye;
    vec4 shadow;
    vec4 quality;
    vec4 field;
    vec4 field_height;
    vec4 view;
    vec4 screen_rays;
    mat4x4 far_sun_projection;
    vec4 far_sun;
};
struct Corner {
    vec4 position;
    vec4 tint;
};
layout(std140) uniform U1 { S2_Frame u1; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec4 _p2vs_location1;
smooth out vec4 _vs2fs_location0;

void main() {
    vec3 at_1 = _p2vs_location0;
    vec4 tint = _p2vs_location1;
    mat4x4 _e4 = u1.view_projection;
    Corner _tmp_return = Corner((_e4 * vec4(at_1, 1.0)), tint);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.tint;
    return;
}
)";

inline constexpr const char* kFragment = R"(
#if NEMI_HDR
struct Corner {
    vec4 position;
    vec4 tint;
};
smooth in vec4 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec4 shown(vec4 c) {
    {
        vec3 display_1_ = c.xyz;
        vec3 c_2_ = max(display_1_, vec3(0.0));
        vec3 low_3_ = (c_2_ / vec3(12.92));
        vec3 high_4_ = pow(((c_2_ + vec3(0.055)) / vec3(1.055)), vec3(2.4));
        return vec4(vec3(((c_2_.x <= 0.04045) ? low_3_.x : high_4_.x), ((c_2_.y <= 0.04045) ? low_3_.y : high_4_.y), ((c_2_.z <= 0.04045) ? low_3_.z : high_4_.z)), c.w);
    }
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    vec4 _e2 = shown(corner.tint);
    _fs2p_location0 = _e2;
    return;
}
#else
struct Corner {
    vec4 position;
    vec4 tint;
};
smooth in vec4 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec4 shown(vec4 c) {
    return c;
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    vec4 _e2 = shown(corner.tint);
    _fs2p_location0 = _e2;
    return;
}
#endif
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if NEMI_HDR
struct S2_Frame {
    float4x4 view_projection;
    float4x4 sun_projection;
    float4x4 from_clip;
    float4 sun;
    float4 sun_colour;
    float4 sky;
    float4 ground;
    float4 fog;
    float4 eye;
    float4 shadow;
    float4 quality;
    float4 field;
    float4 field_height;
    float4 view;
    float4 screen_rays;
    float4x4 far_sun_projection;
    float4 far_sun;
};

struct Corner {
    float4 position [[position]];
    float4 tint [[user(locn0)]];
};

struct line_vertex_in {
    float3 at [[attribute(0)]];
    float4 tint [[attribute(1)]];
};

vertex Corner vs_main(line_vertex_in in_ [[stage_in]], constant S2_Frame& frame [[buffer(2)]]) {
    float3 at = in_.at;
    float4 tint = in_.tint;
    return Corner{frame.view_projection * float4(at, 1.0f), tint};
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float4 shown(float4 c) {
    {
        return float4(from_srgb(c.xyz), c.w);
    }
}

fragment float4 fs_main(Corner corner [[stage_in]]) {
    return shown(corner.tint);
}
#else
struct S2_Frame {
    float4x4 view_projection;
    float4x4 sun_projection;
    float4x4 from_clip;
    float4 sun;
    float4 sun_colour;
    float4 sky;
    float4 ground;
    float4 fog;
    float4 eye;
    float4 shadow;
    float4 quality;
    float4 field;
    float4 field_height;
    float4 view;
    float4 screen_rays;
    float4x4 far_sun_projection;
    float4 far_sun;
};

struct Corner {
    float4 position [[position]];
    float4 tint [[user(locn0)]];
};

struct line_vertex_in {
    float3 at [[attribute(0)]];
    float4 tint [[attribute(1)]];
};

vertex Corner vs_main(line_vertex_in in_ [[stage_in]], constant S2_Frame& frame [[buffer(2)]]) {
    float3 at = in_.at;
    float4 tint = in_.tint;
    return Corner{frame.view_projection * float4(at, 1.0f), tint};
}

fragment float4 fs_main(Corner corner [[stage_in]]) {
    return shown(corner.tint);
}
#endif
)");

} // namespace lines

} // namespace nemi::render::scene_flat
