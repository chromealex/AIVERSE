// Made by tools/fledge/shaders.py from luma_light.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::luma_light {

inline constexpr const char* kGlsl = R"(
vec3 luma_point(vec4 place, vec4 way, uint kind, vec3 from) {
    if ((kind != 3u)) {
        return place.xyz;
    }
    return (place.xyz + (way.xyz * clamp(dot((from - place.xyz), way.xyz), -(way.w), way.w)));
}

float luma_size(vec4 settings, uint kind_1) {
    return ((kind_1 >= 2u) ? settings.w : 0.0);
}

vec3 luma_arriving(vec4 place_1, vec4 colour, vec4 way_1, vec4 settings_1, uint kind_2, vec3 at, vec3 normal) {
    float angular = 1.0;
    vec3 _e7 = luma_point(place_1, way_1, kind_2, at);
    vec3 to = (_e7 - at);
    float square = dot(to, to);
    float reach = place_1.w;
    if ((((square <= 0.0001) || (square >= (reach * reach))) || (colour.w <= 0.0))) {
        return vec3(0.0);
    }
    vec3 l = (to / vec3(sqrt(square)));
    float _e25 = luma_size(settings_1, kind_2);
    float d2_ = max(square, (_e25 * _e25));
    float facing = max(0.0, dot(normal, l));
    if ((facing == 0.0)) {
        return vec3(0.0);
    }
    if ((kind_2 == 1u)) {
        float cone = dot(way_1.xyz, -(l));
        if ((cone <= way_1.w)) {
            return vec3(0.0);
        }
        if ((settings_1.x > way_1.w)) {
            angular = clamp(((cone - way_1.w) / (settings_1.x - way_1.w)), 0.0, 1.0);
        }
    }
    float left = (1.0 - (d2_ / (reach * reach)));
    float _e65 = angular;
    return (colour.xyz * (((colour.w * facing) * _e65) * ((left * left) / (1.0 + d2_))));
}

vec3 luma_reflected(vec4 place_2, vec4 colour_1, vec4 way_2, vec4 settings_2, uint kind_3, vec3 at_1, vec3 normal_1, vec3 eye, vec3 base, float metallic, float rough) {
    vec3 _e11 = luma_arriving(place_2, colour_1, way_2, settings_2, kind_3, at_1, normal_1);
    if ((((_e11.x <= 0.0) && (_e11.y <= 0.0)) && (_e11.z <= 0.0))) {
        return vec3(0.0);
    }
    vec3 _e25 = luma_point(place_2, way_2, kind_3, at_1);
    vec3 to_1 = (_e25 - at_1);
    float square_1 = dot(to_1, to_1);
    if ((square_1 <= 0.0001)) {
        return vec3(0.0);
    }
    vec3 l_1 = (to_1 / vec3(sqrt(square_1)));
    float ndl = max(dot(normal_1, l_1), 0.0);
    float ndv = max(dot(normal_1, eye), 0.0);
    if (((ndl <= 1e-5) || (ndv <= 1e-5))) {
        return vec3(0.0);
    }
    vec3 middle = (eye + l_1);
    float middle_square = dot(middle, middle);
    if ((middle_square <= 1e-8)) {
        return vec3(0.0);
    }
    vec3 h = (middle / vec3(sqrt(middle_square)));
    float ndh = max(dot(normal_1, h), 0.0);
    float vdh = max(dot(eye, h), 0.0);
    float narrow = max(0.045, rough);
    float _e65 = luma_size(settings_2, kind_3);
    float alpha = clamp((narrow + ((_e65 / sqrt(square_1)) * 0.5)), 0.045, 1.0);
    float energy = ((narrow * narrow) / (alpha * alpha));
    float a2_ = (((alpha * alpha) * alpha) * alpha);
    float d = (((ndh * ndh) * (a2_ - 1.0)) + 1.0);
    float k = (((alpha + 1.0) * (alpha + 1.0)) * 0.125);
    float shadowing = ((ndl / ((ndl * (1.0 - k)) + k)) * (ndv / ((ndv * (1.0 - k)) + k)));
    vec3 f0_ = mix(vec3(0.04), base, metallic);
    vec3 f = (f0_ + ((vec3(1.0) - f0_) * pow(max((1.0 - vdh), 0.0), 5.0)));
    vec3 diffuse = (((base * (1.0 - metallic)) * (vec3(1.0) - f)) * 0.31830987);
    return (_e11 * (diffuse + (f * ((((energy * a2_) / ((3.1415927 * d) * d)) * shadowing) / max(((4.0 * ndl) * ndv), 1e-5)))));
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
float3 luma_point(float4 place, float4 way, uint kind, float3 from) {
    if (kind != 3u) {
        return place.xyz;
    }
    return place.xyz + way.xyz * clamp(dot(from - place.xyz, way.xyz), -way.w, way.w);
}

float luma_size(float4 settings, uint kind) {
    return select(0.0f, settings.w, kind >= 2u);
}

float3 luma_arriving(float4 place, float4 colour, float4 way, float4 settings, uint kind, float3 at, float3 normal) {
    float3 to = luma_point(place, way, kind, at) - at;
    float square = dot(to, to);
    float reach = place.w;
    if (((square <= 0.0001f) || (square >= reach * reach)) || (colour.w <= 0.0f)) {
        return float3(0.0f);
    }
    float3 l = to / sqrt(square);
    float size_ = luma_size(settings, kind);
    float d2 = max(square, size_ * size_);
    float facing = max(0.0f, dot(normal, l));
    if (facing == 0.0f) {
        return float3(0.0f);
    }
    float angular = float(1.0f);
    if (kind == 1u) {
        float cone = dot(way.xyz, -l);
        if (cone <= way.w) {
            return float3(0.0f);
        }
        if (settings.x > way.w) {
            angular = clamp((cone - way.w) / (settings.x - way.w), 0.0f, 1.0f);
        }
    }
    float left = 1.0f - d2 / (reach * reach);
    return colour.xyz * (colour.w * facing * angular * (left * left / (1.0f + d2)));
}

float3 luma_reflected(float4 place, float4 colour, float4 way, float4 settings, uint kind, float3 at, float3 normal, float3 eye, float3 base, float metallic, float rough) {
    float3 arriving = luma_arriving(place, colour, way, settings, kind, at, normal);
    if (((arriving.x <= 0.0f) && (arriving.y <= 0.0f)) && (arriving.z <= 0.0f)) {
        return float3(0.0f);
    }
    float3 to = luma_point(place, way, kind, at) - at;
    float square = dot(to, to);
    if (square <= 0.0001f) {
        return float3(0.0f);
    }
    float3 l = to / sqrt(square);
    float ndl = max(dot(normal, l), 0.0f);
    float ndv = max(dot(normal, eye), 0.0f);
    if ((ndl <= 1e-5f) || (ndv <= 1e-5f)) {
        return float3(0.0f);
    }
    float3 middle = eye + l;
    float middle_square = dot(middle, middle);
    if (middle_square <= 1e-8f) {
        return float3(0.0f);
    }
    float3 h = middle / sqrt(middle_square);
    float ndh = max(dot(normal, h), 0.0f);
    float vdh = max(dot(eye, h), 0.0f);
    float narrow = max(0.045f, rough);
    float alpha = clamp(narrow + luma_size(settings, kind) / sqrt(square) * 0.5f, 0.045f, 1.0f);
    float energy = narrow * narrow / (alpha * alpha);
    float a2 = alpha * alpha * alpha * alpha;
    float d = ndh * ndh * (a2 - 1.0f) + 1.0f;
    float k = (alpha + 1.0f) * (alpha + 1.0f) * 0.125f;
    float shadowing = ndl / (ndl * (1.0f - k) + k) * (ndv / (ndv * (1.0f - k) + k));
    float3 f0 = mix(float3(0.04f), base, metallic);
    float3 f = f0 + (float3(1.0f) - f0) * powr(max(1.0f - vdh, 0.0f), 5.0f);
    float3 diffuse = base * (1.0f - metallic) * (float3(1.0f) - f) * (1.0f / 3.1415927f);
    return arriving * (diffuse + f * (energy * a2 / (3.1415927f * d * d) * shadowing / max(4.0f * ndl * ndv, 1e-5f)));
}
)");

} // namespace nemi::render::luma_light
