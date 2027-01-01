// Made by tools/fledge/shaders.py from cloth_draw.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::cloth_draw {

inline constexpr const char* kVertex = R"(
struct Cloths {
    mat4x4 view_projection;
    vec4 config;
};
struct Corner {
    vec4 position;
    vec3 world;
    vec3 tint;
    vec2 uv;
};
layout(std140) uniform U0 { Cloths u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

layout(location = 0) in vec2 _p2vs_location0;
smooth out vec3 _vs2fs_location0;
smooth out vec3 _vs2fs_location1;
smooth out vec2 _vs2fs_location2;

void main() {
    vec2 uv = _p2vs_location0;
    uint piece_in = uint(gl_InstanceID);
    int piece = int(piece_in);
    Cloths cloths = u0;
    int n = int(cloths.config.x);
    int row = int(cloths.config.y);
    vec4 one = texelFetch(tex1, ivec2(piece, 0), 0);
    int tile = int(one.w);
    vec2 grid = (uv * float((n - 1)));
    ivec2 cell = min(ivec2(ivec2(grid)), ivec2((n - 2)));
    vec2 f = (grid - vec2(vec2(cell)));
    ivec2 at = ((ivec2((tile - row * (tile / row)), (tile / row)) * n) + cell);
    vec4 _e38 = texelFetch(tex0, at, 0);
    vec3 a = _e38.xyz;
    vec4 _e46 = texelFetch(tex0, (at + ivec2(1, 0)), 0);
    vec3 b = _e46.xyz;
    vec4 _e54 = texelFetch(tex0, (at + ivec2(0, 1)), 0);
    vec3 c = _e54.xyz;
    vec4 _e62 = texelFetch(tex0, (at + ivec2(1, 1)), 0);
    vec3 d = _e62.xyz;
    vec3 world = (mix(mix(a, b, f.x), mix(c, d, f.x), f.y) + one.xyz);
    vec3 tint = (vec3(0.5) + (0.3 * cos((vec3(0.0, 2.0, 4.0) + vec3((float(piece) * 1.7))))));
    Corner _tmp_return = Corner((cloths.view_projection * vec4(world, 1.0)), world, tint, uv);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.world;
    _vs2fs_location1 = _tmp_return.tint;
    _vs2fs_location2 = _tmp_return.uv;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    vec3 world;
    vec3 tint;
    vec2 uv;
};
smooth in vec3 _vs2fs_location0;
smooth in vec3 _vs2fs_location1;
smooth in vec2 _vs2fs_location2;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2);
    vec3 _e2 = dFdx(corner.world);
    vec3 _e4 = dFdy(corner.world);
    vec3 normal = normalize(cross(_e2, _e4));
    float light = (0.3 + (0.7 * abs(dot(normal, vec3(0.37139064, 0.7427813, 0.557086)))));
    float square = (floor((corner.uv.x * 12.0)) + floor((corner.uv.y * 12.0)));
    float check = (square - (2.0 * floor((square * 0.5))));
    _fs2p_location0 = vec4(((corner.tint * light) * mix(0.7, 1.0, check)), 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Cloths {
    float4x4 view_projection;
    float4 config;
};

struct Corner {
    float4 position [[position]];
    float3 world [[user(locn0)]];
    float3 tint [[user(locn1)]];
    float2 uv [[user(locn2)]];
};

struct vs_main_in {
    float2 uv [[attribute(0)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]], uint piece_in [[instance_id]], constant Cloths& cloths [[buffer(1)]], texture2d<float> points [[texture(0)]], texture2d<float> pieces [[texture(1)]]) {
    float2 uv = in_.uv;
    int piece = int(piece_in);
    int n = int(cloths.config.x);
    int row = int(cloths.config.y);
    float4 one = pieces.read(uint2(int2(piece, 0)));
    int tile = int(one.w);
    float2 grid = uv * float(n - 1);
    int2 cell = min(int2(int2(grid)), int2(n - 2));
    float2 f = grid - float2(float2(cell));
    int2 at = int2(tile % row, tile / row) * n + cell;
    float3 a = points.read(uint2(at)).xyz;
    float3 b = points.read(uint2(at + int2(1, 0))).xyz;
    float3 c = points.read(uint2(at + int2(0, 1))).xyz;
    float3 d = points.read(uint2(at + int2(1, 1))).xyz;
    float3 world = mix(mix(a, b, f.x), mix(c, d, f.x), f.y) + one.xyz;
    float3 tint = 0.5f + 0.3f * cos(float3(0.0f, 2.0f, 4.0f) + float(piece) * 1.7f);
    return Corner{cloths.view_projection * float4(world, 1.0f), world, tint, uv};
}

fragment float4 fs_main(Corner corner [[stage_in]]) {
    float3 normal = normalize(cross(dfdx(corner.world), dfdy(corner.world)));
    float light = 0.3f + 0.7f * abs(dot(normal, normalize(float3(0.4f, 0.8f, 0.6f))));
    float square = floor(corner.uv.x * 12.0f) + floor(corner.uv.y * 12.0f);
    float check = square - 2.0f * floor(square * 0.5f);
    return float4(corner.tint * light * mix(0.7f, 1.0f, check), 1.0f);
}
)");

} // namespace nemi::render::cloth_draw
