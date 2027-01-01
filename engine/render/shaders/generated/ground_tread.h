// Made by tools/fledge/shaders.py from ground_tread.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::ground_tread {

inline constexpr const char* kGlsl = R"(
float tread_number(vec4 texel) {
    vec4 b = floor(((texel * 255.0) + vec4(0.5)));
    return ((b.x + (b.y * 256.0)) + (b.z * 65536.0));
}

vec4 tread_offset(highp sampler2D map, int side, float flat_, float tall, vec3 place, vec2 uv, vec3 c0_, vec3 c1_, vec3 c2_, vec4 how) {
    vec4 _e13 = texelFetch(map, ivec2(0, side), 0);
    float _e14 = tread_number(_e13);
    vec4 _e18 = texelFetch(map, ivec2(1, side), 0);
    float _e19 = tread_number(_e18);
    vec2 low = (vec2(_e14, _e19) - vec2(8388608.0));
    vec4 _e27 = texelFetch(map, ivec2(2, side), 0);
    float _e28 = tread_number(_e27);
    float cell = max((_e28 / 65536.0), 0.001);
    vec2 way = (((fract((uv * 8192.0)) * 2.0) - vec2(1.0)) * how.z);
    vec3 a = ((how.w < 0.5) ? c1_ : c0_);
    vec3 b_1 = ((how.w > 1.5) ? c1_ : c2_);
    vec2 at = (((((place.xz + (a.xz * way.x)) + (b_1.xz * way.y)) / vec2(cell)) - vec2(0.5)) - low);
    float last = (float(side) - 1.0);
    if (!(((((at.x >= 0.0) && (at.y >= 0.0)) && (at.x < last)) && (at.y < last)))) {
        return vec4(0.0);
    }
    int x = int(at.x);
    int y = int(at.y);
    vec2 f = (at - vec2(float(x), float(y)));
    vec4 _e95 = texelFetch(map, ivec2(x, y), 0);
    vec4 _e100 = texelFetch(map, ivec2((x + 1), y), 0);
    vec4 _e107 = texelFetch(map, ivec2(x, (y + 1)), 0);
    vec4 _e114 = texelFetch(map, ivec2((x + 1), (y + 1)), 0);
    vec4 s = mix(mix(_e95, _e100, f.x), mix(_e107, _e114, f.x), f.y);
    vec2 lean = (((s.xy * 255.0) - vec2(128.0)) / vec2(127.0));
    float n = length(lean);
    if (!((n > 0.002))) {
        return vec4(0.0);
    }
    float turn = ((min(n, 1.0) * flat_) * how.y);
    float h = min(max((place.y - how.x), 0.0), (s.z * tall));
    vec3 move = vec3((((lean.x / n) * sin(turn)) * h), ((cos(turn) - 1.0) * h), (((lean.y / n) * sin(turn)) * h));
    return vec4((dot(move, c0_) / max(dot(c0_, c0_), 1e-12)), (dot(move, c1_) / max(dot(c1_, c1_), 1e-12)), (dot(move, c2_) / max(dot(c2_, c2_), 1e-12)), 0.0);
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
float tread_number(float4 texel) {
    float4 b = floor(texel * 255.0f + 0.5f);
    return b.x + b.y * 256.0f + b.z * 65536.0f;
}

float4 tread_offset(texture2d<float> map, int side, float flat, float tall, float3 place, float2 uv, float3 c0, float3 c1, float3 c2, float4 how) {
    float2 low = float2(tread_number(map.read(uint2(int2(0, side)))), tread_number(map.read(uint2(int2(1, side))))) - 8388608.0f;
    float cell = max(tread_number(map.read(uint2(int2(2, side)))) / 65536.0f, 0.001f);
    float2 way = (fract(uv * 8192.0f) * 2.0f - 1.0f) * how.z;
    float3 a = select(c0, c1, how.w < 0.5f);
    float3 b = select(c2, c1, how.w > 1.5f);
    float2 at = (place.xz + a.xz * way.x + b.xz * way.y) / cell - 0.5f - low;
    float last = float(side) - 1.0f;
    if (!((((at.x >= 0.0f) && (at.y >= 0.0f)) && (at.x < last)) && (at.y < last))) {
        return float4(0.0f);
    }
    int x = int(at.x);
    int y = int(at.y);
    float2 f = at - float2(float(x), float(y));
    float4 s = mix(mix(map.read(uint2(int2(x, y))), map.read(uint2(int2(x + 1, y))), f.x), mix(map.read(uint2(int2(x, y + 1))), map.read(uint2(int2(x + 1, y + 1))), f.x), f.y);
    float2 lean = (s.xy * 255.0f - 128.0f) / 127.0f;
    float n = length(lean);
    if (!(n > 0.002f)) {
        return float4(0.0f);
    }
    float turn = min(n, 1.0f) * flat * how.y;
    float h = min(max(place.y - how.x, 0.0f), s.z * tall);
    float3 move_ = float3(lean.x / n * sin(turn) * h, (cos(turn) - 1.0f) * h, lean.y / n * sin(turn) * h);
    float least = 1e-12f;
    return float4(dot(move_, c0) / max(dot(c0, c0), least), dot(move_, c1) / max(dot(c1, c1), least), dot(move_, c2) / max(dot(c2, c2), least), 0.0f);
}
)");

} // namespace nemi::render::ground_tread
