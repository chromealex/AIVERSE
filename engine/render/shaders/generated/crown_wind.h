// Made by tools/fledge/shaders.py from crown_wind.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::crown_wind {

inline constexpr const char* kGlsl = R"(
float crown_wave(float phase, float gust, float other) {
    return ((0.62 + (0.38 * sin(phase))) + ((gust * 0.25) * sin(((phase * 2.13) + other))));
}

float crown_weight(vec4 paint) {
    float w = clamp(paint.w, 0.0, 1.0);
    return (w * w);
}

vec4 crown_near(vec3 place, vec3 at, vec4 paint_1, vec4 wind) {
    float _e21 = crown_wave((((wind.z + (place.x * 0.073)) + (place.z * 0.051)) + (at.y * 0.27)), wind.w, (at.x * 0.43));
    float _e22 = crown_weight(paint_1);
    float w_1 = (_e22 * _e21);
    return vec4((wind.x * w_1), 0.0, (wind.y * w_1), 0.0);
}

vec4 crown_far(vec3 at_1, vec4 paint_2, vec4 wind_1) {
    float angle = (((paint_2.x * 2.0) - 1.0) * 0.5235988);
    float c = cos(angle);
    float s = sin(angle);
    float _e23 = crown_wave(((wind_1.z + (paint_2.z * 6.2831855)) + (at_1.y * 0.27)), wind_1.w, 0.0);
    float _e24 = crown_weight(paint_2);
    float w_2 = ((_e24 * (0.75 + (paint_2.y * 0.5))) * _e23);
    return vec4((((wind_1.x * c) - (wind_1.y * s)) * w_2), 0.0, (((wind_1.x * s) + (wind_1.y * c)) * w_2), 0.0);
}

vec4 crown_field(vec3 place_1, vec3 at_2, vec4 paint_3, vec4 wind_2) {
    vec2 blow = clamp((((paint_3.xy * 255.0) - vec2(128.0)) / vec2(127.0)), vec2(-1.0), vec2(1.0));
    float _e33 = crown_wave((((wind_2.z + (place_1.x * 0.007)) + (place_1.z * 0.011)) + (at_2.y * 0.27)), paint_3.z, 0.0);
    float _e35 = crown_weight(paint_3);
    float w_3 = ((wind_2.x * _e35) * _e33);
    return vec4((blow.x * w_3), 0.0, (blow.y * w_3), 0.0);
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
float crown_wave(float phase, float gust, float other) {
    return 0.62f + 0.38f * sin(phase) + gust * 0.25f * sin(phase * 2.13f + other);
}

float crown_weight(float4 paint) {
    float w = clamp(paint.w, 0.0f, 1.0f);
    return w * w;
}

float4 crown_near(float3 place, float3 at, float4 paint, float4 wind) {
    float wave = crown_wave(wind.z + place.x * 0.073f + place.z * 0.051f + at.y * 0.27f, wind.w, at.x * 0.43f);
    float w = crown_weight(paint) * wave;
    return float4(wind.x * w, 0.0f, wind.y * w, 0.0f);
}

float4 crown_far(float3 at, float4 paint, float4 wind) {
    float angle = (paint.x * 2.0f - 1.0f) * 0.5235988f;
    float c = cos(angle);
    float s = sin(angle);
    float wave = crown_wave(wind.z + paint.z * 6.2831855f + at.y * 0.27f, wind.w, 0.0f);
    float w = crown_weight(paint) * (0.75f + paint.y * 0.5f) * wave;
    return float4((wind.x * c - wind.y * s) * w, 0.0f, (wind.x * s + wind.y * c) * w, 0.0f);
}

float4 crown_field(float3 place, float3 at, float4 paint, float4 wind) {
    float2 blow = clamp((paint.xy * 255.0f - float2(128.0f)) / 127.0f, float2(-1.0f), float2(1.0f));
    float wave = crown_wave(wind.z + place.x * 0.007f + place.z * 0.011f + at.y * 0.27f, paint.z, 0.0f);
    float w = wind.x * crown_weight(paint) * wave;
    return float4(blow.x * w, 0.0f, blow.y * w, 0.0f);
}
)");

} // namespace nemi::render::crown_wind
