// Made by tools/fledge/shaders.py from wind_rig.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::wind_rig {

inline constexpr const char* kGlsl = R"(
struct WindPart {
    vec3 pivot;
    vec3 axis;
    float length_;
    float parent;
    float weight;
    float stiff;
    float phase;
    float flex;
};

float wind_byte(float v) {
    return floor(((v * 255.0) + 0.5));
}

float wind_word(float low, float high) {
    float _e2 = wind_byte(low);
    float _e3 = wind_byte(high);
    return (_e2 + (_e3 * 256.0));
}

float wind_signed(float low_1, float high_1) {
    float _e2 = wind_word(low_1, high_1);
    return (_e2 - ((_e2 >= 32768.0) ? 65536.0 : 0.0));
}

WindPart wind_part(highp sampler2D parts, highp sampler2D masks, float node, float unit, vec3 q) {
    vec3 axis = vec3(0.0);
    int b = (1 + (int(node) * 4));
    vec4 n0_ = texelFetch(parts, ivec2((b - 64 * (b / 64)), (b / 64)), 0);
    int _e18 = (b + 1);
    vec4 n1_ = texelFetch(parts, ivec2((_e18 - 64 * (_e18 / 64)), ((b + 1) / 64)), 0);
    int _e29 = (b + 2);
    vec4 n2_ = texelFetch(parts, ivec2((_e29 - 64 * (_e29 / 64)), ((b + 2) / 64)), 0);
    int _e40 = (b + 3);
    vec4 n3_ = texelFetch(parts, ivec2((_e40 - 64 * (_e40 / 64)), ((b + 3) / 64)), 0);
    float _e52 = wind_signed(n0_.x, n0_.y);
    float _e55 = wind_signed(n0_.z, n0_.w);
    float _e58 = wind_signed(n1_.x, n1_.y);
    vec3 pivot = (vec3(_e52, _e55, _e58) * unit);
    float _e63 = wind_word(n1_.z, n1_.w);
    float long_ = max((_e63 * unit), 0.01);
    vec2 o = ((n2_.xy * 2.0) - vec2(1.0));
    axis = vec3(o.x, ((1.0 - abs(o.x)) - abs(o.y)), o.y);
    float _e85 = axis.y;
    if ((_e85 < 0.0)) {
        float _e100 = axis.y;
        axis = vec3(((1.0 - abs(o.y)) * ((o.x >= 0.0) ? 1.0 : -1.0)), _e100, ((1.0 - abs(o.x)) * ((o.y >= 0.0) ? 1.0 : -1.0)));
    }
    vec3 _e113 = axis;
    axis = normalize(_e113);
    vec3 _e116 = axis;
    float f = (clamp((dot((q - pivot), _e116) / long_), 0.0, 1.0) * 31.0);
    int first_1 = int(floor(f));
    int second_1 = min((first_1 + 1), 31);
    float _e131 = wind_byte(n3_.x);
    int row = (int(_e131) * 8);
    int at_2 = (row + (first_1 / 4));
    int next = (row + (second_1 / 4));
    vec4 m0_ = texelFetch(masks, ivec2((at_2 - 64 * (at_2 / 64)), (at_2 / 64)), 0);
    vec4 m1_ = texelFetch(masks, ivec2((next - 64 * (next / 64)), (next / 64)), 0);
    float weight_1 = mix(m0_[(first_1 - 4 * (first_1 / 4))], m1_[(second_1 - 4 * (second_1 / 4))], (f - float(first_1)));
    vec3 _e164 = axis;
    float _e167 = wind_word(n2_.z, n2_.w);
    return WindPart(pivot, _e164, long_, _e167, weight_1, n3_.y, n3_.z, n3_.w);
}

float wind_unit(vec4 head) {
    float _e2 = wind_byte(head.z);
    return exp2((_e2 - 20.0));
}

vec4 wind_offset(highp sampler2D parts_1, highp sampler2D masks_1, vec3 at, vec3 c0_, vec3 c1_, vec3 c2_, vec3 normal, vec4 paint, vec4 wind) {
    float node_1 = 0.0;
    vec3 q_1 = vec3(0.0);
    vec3 moved = vec3(0.0);
    int level = 0;
    vec3 d = vec3(0.0);
    vec4 head_1 = texelFetch(parts_1, ivec2(0, 0), 0);
    float _e16 = wind_word(head_1.x, head_1.y);
    float _e17 = wind_unit(head_1);
    float _e20 = wind_word(paint.x, paint.y);
    node_1 = _e20;
    vec3 blow = vec3(wind.x, 0.0, wind.y);
    float strength = length(blow);
    q_1 = at;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e117 = level;
            level = (_e117 + 1);
        }
        loop_init = false;
        int _e34 = level;
        if ((_e34 < 4)) {
        } else {
            break;
        }
        {
            float _e36 = node_1;
            if ((_e36 >= _e16)) {
                break;
            }
            float _e38 = node_1;
            vec3 _e39 = q_1;
            WindPart _e40 = wind_part(parts_1, masks_1, _e38, _e17, _e39);
            float bend = (_e40.weight * (_e40.flex * 2.0));
            float phase = ((wind.z * (0.6 + (1.4 * _e40.stiff))) + (_e40.phase * 6.2831855));
            float wave = ((0.62 + (0.38 * sin(phase))) + ((wind.w * 0.25) * sin(((phase * 2.13) + 1.7))));
            d = ((blow - (_e40.axis * dot(blow, _e40.axis))) * (bend * wave));
            vec3 _e80 = d;
            d = (_e80 + vec3(0.0, ((((strength * bend) * 0.25) * (1.0 - abs(_e40.axis.y))) * sin(((phase * 1.31) + 0.9))), 0.0));
            vec3 _e100 = d;
            vec3 _e102 = d;
            vec3 _e103 = d;
            d = (_e100 - (_e40.axis * ((dot(_e102, _e103) * 0.5) / _e40.length_)));
            vec3 _e111 = moved;
            vec3 _e112 = d;
            moved = (_e111 + _e112);
            q_1 = _e40.pivot;
            node_1 = _e40.parent;
        }
    }
    vec3 n = normalize((vec3(dot(c0_, normal), dot(c1_, normal), dot(c2_, normal)) + vec3(0.0, 1e-6, 0.0)));
    float flutter = (((paint.z * strength) * 0.08) * sin(((wind.z * 6.7) + dot(at, vec3(3.1, 1.7, 2.3)))));
    vec3 _e144 = moved;
    return vec4((_e144 + (n * flutter)), 0.0);
}

vec4 wind_colour(highp sampler2D parts_2, highp sampler2D masks_2, int mode, vec3 at_1, vec4 paint_1) {
    float node_2 = 0.0;
    float depth = 0.0;
    float weight = 0.0;
    float own = 0.0;
    vec3 q_2 = vec3(0.0);
    int level_1 = 0;
    vec3 c = vec3(0.2, 0.75, 1.0);
    vec4 head_2 = texelFetch(parts_2, ivec2(0, 0), 0);
    float _e12 = wind_word(head_2.x, head_2.y);
    float _e13 = wind_unit(head_2);
    float _e16 = wind_word(paint_1.x, paint_1.y);
    node_2 = _e16;
    q_2 = at_1;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e50 = level_1;
            level_1 = (_e50 + 1);
        }
        loop_init_1 = false;
        int _e28 = level_1;
        if ((_e28 < 4)) {
        } else {
            break;
        }
        {
            float _e30 = node_2;
            if ((_e30 >= _e12)) {
                break;
            }
            float _e32 = node_2;
            vec3 _e33 = q_2;
            WindPart _e34 = wind_part(parts_2, masks_2, _e32, _e13, _e33);
            int _e35 = level_1;
            if ((_e35 == 0)) {
                own = _e34.weight;
            }
            float _e39 = weight;
            weight = (_e39 + (_e34.weight * _e34.flex));
            float _e44 = depth;
            depth = (_e44 + 1.0);
            q_2 = _e34.pivot;
            node_2 = _e34.parent;
        }
    }
    if ((mode == 1)) {
        float _e54 = depth;
        if ((_e54 < 0.5)) {
            return vec4(0.35, 0.35, 0.35, 1.0);
        }
        vec3 hue = (vec3(0.0, 0.33, 0.67) + vec3(fract((_e16 * 0.618034))));
        float _e79 = own;
        return vec4(((vec3(0.5) + (0.5 * cos((6.2831855 * hue)))) * (0.45 + (0.55 * _e79))), 1.0);
    }
    if ((mode == 2)) {
        float _e94 = depth;
        if ((_e94 < 3.5)) {
            c = vec3(0.2, 0.85, 0.35);
        }
        float _e101 = depth;
        if ((_e101 < 2.5)) {
            c = vec3(0.95, 0.78, 0.15);
        }
        float _e108 = depth;
        if ((_e108 < 1.5)) {
            c = vec3(0.62, 0.38, 0.18);
        }
        float _e115 = depth;
        if ((_e115 < 0.5)) {
            c = vec3(0.35, 0.35, 0.35);
        }
        vec3 _e122 = c;
        float _e123 = own;
        return vec4((_e122 * (0.35 + (0.65 * _e123))), 1.0);
    }
    float _e131 = depth;
    if ((_e131 < 0.5)) {
        return vec4(0.3, 0.3, 0.3, 1.0);
    }
    float _e139 = weight;
    float k = clamp(_e139, 0.0, 1.0);
    vec3 low_2 = mix(vec3(0.05, 0.15, 0.6), vec3(0.1, 0.85, 0.3), (k * 2.0));
    vec3 high_2 = mix(vec3(0.1, 0.85, 0.3), vec3(1.0, 0.2, 0.05), ((k * 2.0) - 1.0));
    return vec4(((k < 0.5) ? low_2 : high_2), 1.0);
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct WindPart {
    float3 pivot;
    float3 axis;
    float length_;
    float parent;
    float weight;
    float stiff;
    float phase;
    float flex;
};

float wind_byte(float v) {
    return floor(v * 255.0f + 0.5f);
}

float wind_word(float low, float high) {
    return wind_byte(low) + wind_byte(high) * 256.0f;
}

float wind_signed(float low, float high) {
    float v = wind_word(low, high);
    return v - select(0.0f, 65536.0f, v >= 32768.0f);
}

WindPart wind_part(texture2d<float> parts, texture2d<float> masks, float node, float unit, float3 q) {
    int b = 1 + int(node) * 4;
    float4 n0 = parts.read(uint2(int2(b % 64, b / 64)));
    float4 n1 = parts.read(uint2(int2((b + 1) % 64, (b + 1) / 64)));
    float4 n2 = parts.read(uint2(int2((b + 2) % 64, (b + 2) / 64)));
    float4 n3 = parts.read(uint2(int2((b + 3) % 64, (b + 3) / 64)));
    float3 pivot = float3(wind_signed(n0.x, n0.y), wind_signed(n0.z, n0.w), wind_signed(n1.x, n1.y)) * unit;
    float long_ = max(wind_word(n1.z, n1.w) * unit, 0.01f);
    float2 o = n2.xy * 2.0f - 1.0f;
    float3 axis = float3(o.x, 1.0f - abs(o.x) - abs(o.y), o.y);
    if (axis.y < 0.0f) {
        axis = float3((1.0f - abs(o.y)) * select(-1.0f, 1.0f, o.x >= 0.0f), axis.y, (1.0f - abs(o.x)) * select(-1.0f, 1.0f, o.y >= 0.0f));
    }
    axis = normalize(axis);
    float f = clamp(dot(q - pivot, axis) / long_, 0.0f, 1.0f) * 31.0f;
    int first = int(floor(f));
    int second = min(first + 1, 31);
    int row = int(wind_byte(n3.x)) * 8;
    int at = row + first / 4;
    int next = row + second / 4;
    float4 m0 = masks.read(uint2(int2(at % 64, at / 64)));
    float4 m1 = masks.read(uint2(int2(next % 64, next / 64)));
    float weight = mix(m0[first % 4], m1[second % 4], f - float(first));
    return WindPart{pivot, axis, long_, wind_word(n2.z, n2.w), weight, n3.y, n3.z, n3.w};
}

float wind_unit(float4 head) {
    return exp2(wind_byte(head.z) - 20.0f);
}

float4 wind_offset(texture2d<float> parts, texture2d<float> masks, float3 at, float3 c0, float3 c1, float3 c2, float3 normal, float4 paint, float4 wind) {
    float4 head = parts.read(uint2(int2(0, 0)));
    float count = wind_word(head.x, head.y);
    float unit = wind_unit(head);
    float node = wind_word(paint.x, paint.y);
    float3 blow = float3(wind.x, 0.0f, wind.y);
    float strength = length(blow);
    float3 q = at;
    float3 moved = float3(0.0f);
    for (int level_ = 0, level__end1 = 4; level_ < level__end1; level_++) {
        if (node >= count) {
            break;
        }
        WindPart part = wind_part(parts, masks, node, unit, q);
        float bend = part.weight * (part.flex * 2.0f);
        float phase = wind.z * (0.6f + 1.4f * part.stiff) + part.phase * 6.2831855f;
        float wave = 0.62f + 0.38f * sin(phase) + wind.w * 0.25f * sin(phase * 2.13f + 1.7f);
        float3 d = (blow - part.axis * dot(blow, part.axis)) * (bend * wave);
        d = d + float3(0.0f, strength * bend * 0.25f * (1.0f - abs(part.axis.y)) * sin(phase * 1.31f + 0.9f), 0.0f);
        d = d - part.axis * (dot(d, d) * 0.5f / part.length_);
        moved = moved + d;
        q = part.pivot;
        node = part.parent;
    }
    float3 n = normalize(float3(dot(c0, normal), dot(c1, normal), dot(c2, normal)) + float3(0.0f, 1e-6f, 0.0f));
    float flutter = paint.z * strength * 0.08f * sin(wind.z * 6.7f + dot(at, float3(3.1f, 1.7f, 2.3f)));
    return float4(moved + n * flutter, 0.0f);
}

float4 wind_colour(texture2d<float> parts, texture2d<float> masks, int mode, float3 at, float4 paint) {
    float4 head = parts.read(uint2(int2(0, 0)));
    float count = wind_word(head.x, head.y);
    float unit = wind_unit(head);
    float first = wind_word(paint.x, paint.y);
    float node = first;
    float depth = 0.0f;
    float weight = 0.0f;
    float own = 0.0f;
    float3 q = at;
    for (int level_ = 0, level__end2 = 4; level_ < level__end2; level_++) {
        if (node >= count) {
            break;
        }
        WindPart part = wind_part(parts, masks, node, unit, q);
        if (level_ == 0) {
            own = part.weight;
        }
        weight += part.weight * part.flex;
        depth += 1.0f;
        q = part.pivot;
        node = part.parent;
    }
    if (mode == 1) {
        if (depth < 0.5f) {
            return float4(0.35f, 0.35f, 0.35f, 1.0f);
        }
        float3 hue = float3(0.0f, 0.33f, 0.67f) + fract(first * 0.618034f);
        return float4((0.5f + 0.5f * cos(6.2831855f * hue)) * (0.45f + 0.55f * own), 1.0f);
    }
    if (mode == 2) {
        float3 c = float3(0.2f, 0.75f, 1.0f);
        if (depth < 3.5f) {
            c = float3(0.2f, 0.85f, 0.35f);
        }
        if (depth < 2.5f) {
            c = float3(0.95f, 0.78f, 0.15f);
        }
        if (depth < 1.5f) {
            c = float3(0.62f, 0.38f, 0.18f);
        }
        if (depth < 0.5f) {
            c = float3(0.35f, 0.35f, 0.35f);
        }
        return float4(c * (0.35f + 0.65f * own), 1.0f);
    }
    if (depth < 0.5f) {
        return float4(0.3f, 0.3f, 0.3f, 1.0f);
    }
    float k = clamp(weight, 0.0f, 1.0f);
    float3 low = mix(float3(0.05f, 0.15f, 0.6f), float3(0.1f, 0.85f, 0.3f), k * 2.0f);
    float3 high = mix(float3(0.1f, 0.85f, 0.3f), float3(1.0f, 0.2f, 0.05f), k * 2.0f - 1.0f);
    return float4(select(high, low, k < 0.5f), 1.0f);
}
)");

} // namespace nemi::render::wind_rig
