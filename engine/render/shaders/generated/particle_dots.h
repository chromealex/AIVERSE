// Made by tools/fledge/shaders.py from particle_dots.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::particle_dots {

inline constexpr const char* kVertex = R"(
struct View {
    mat4x4 projection;
    vec4 right;
    vec4 up;
    vec4 colour;
    vec4 info;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec4 colour;
};
layout(std140) uniform U0 { View u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;
smooth out vec4 _vs2fs_location1;

void main() {
    vec2 corner = _p2vs_location0;
    uint n_in = uint(gl_InstanceID);
    int slot = 0;
    vec4 tint = vec4(1.0);
    float size = 0.0;
    int n = int(n_in);
    View view = u0;
    int row = int(view.info.x);
    slot = n;
    if ((view.info.y > 0.5)) {
        vec4 _e18 = texelFetch(tex1, ivec2((n - row * (n / row)), (n / row)), 0);
        slot = int((_e18.x + 0.5));
    }
    int _e23 = slot;
    int _e25 = slot;
    ivec2 at = ivec2((_e23 - row * (_e23 / row)), (_e25 / row));
    vec4 p = texelFetch(tex0, at, 0);
    size = view.colour.w;
    if ((view.info.w > 0.5)) {
        vec4 _e48 = texelFetch(tex2, ivec2((2 * at.x), at.y), 0);
        tint = _e48;
        float _e49 = size;
        vec4 _e59 = texelFetch(tex2, ivec2(((2 * at.x) + 1), at.y), 0);
        size = (_e49 * _e59.x);
    }
    float _e72 = size;
    vec3 world = (p.xyz + (((view.right.xyz * corner.x) + (view.up.xyz * corner.y)) * _e72));
    vec4 _e86 = tint;
    float _e94 = tint.w;
    Corner _tmp_return = Corner((view.projection * vec4(world, 1.0)), ((corner * 0.5) + vec2(0.5)), vec4((view.colour.xyz * _e86.xyz), ((p.w * view.info.z) * _e94)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.colour;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    vec2 uv;
    vec4 colour;
};
smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    vec2 uv = ((corner_1.uv * 2.0) - vec2(1.0));
    _fs2p_location0 = vec4(corner_1.colour.xyz, (corner_1.colour.w * clamp((1.0 - dot(uv, uv)), 0.0, 1.0)));
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct View {
    float4x4 projection;
    float4 right;
    float4 up;
    float4 colour;
    float4 info;
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float4 colour [[user(locn1)]];
};

struct vs_main_in {
    float2 corner [[attribute(0)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]], uint n_in [[instance_id]], constant View& view [[buffer(1)]], texture2d<float> places [[texture(0)]], texture2d<float> order [[texture(1)]], texture2d<float> looks [[texture(2)]]) {
    float2 corner = in_.corner;
    int n = int(n_in);
    int row = int(view.info.x);
    int slot = n;
    if (view.info.y > 0.5f) {
        slot = int(order.read(uint2(int2(n % row, n / row))).x + 0.5f);
    }
    int2 at = int2(slot % row, slot / row);
    float4 p = places.read(uint2(at));
    float4 tint = float4(1.0f);
    float size_ = view.colour.w;
    if (view.info.w > 0.5f) {
        tint = looks.read(uint2(int2(2 * at.x, at.y)));
        size_ = size_ * looks.read(uint2(int2(2 * at.x + 1, at.y))).x;
    }
    float3 world = p.xyz + (view.right.xyz * corner.x + view.up.xyz * corner.y) * size_;
    return Corner{view.projection * float4(world, 1.0f), corner * 0.5f + 0.5f, float4(view.colour.xyz * tint.xyz, p.w * view.info.z * tint.w)};
}

fragment float4 fs_main(Corner corner [[stage_in]]) {
    float2 uv = corner.uv * 2.0f - 1.0f;
    return float4(corner.colour.xyz, corner.colour.w * clamp(1.0f - dot(uv, uv), 0.0f, 1.0f));
}
)");

} // namespace nemi::render::particle_dots
