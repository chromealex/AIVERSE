// Made by tools/fledge/shaders.py from luma_compose.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::luma_compose {

inline constexpr const char* kVertex = R"(
struct Corner {
    vec4 position;
    vec2 uv;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    Corner _tmp_return = Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    vec2 uv;
};
struct View {
    vec4 options;
};
layout(std140) uniform U0 { View u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

uniform highp sampler2D tex3;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec4 texel_at(highp sampler2D t, vec2 uv) {
    ivec2 all_ = ivec2(uvec2(textureSize(t, 0).xy));
    vec4 _e24 = texelFetch(t, min(max(ivec2(int(floor((uv.x * float(all_.x)))), int(floor((uv.y * float(all_.y))))), ivec2(0)), (all_ - ivec2(1))), 0);
    return _e24;
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    vec3 sum = vec3(0.0);
    float weight = 0.0;
    int i = 0;
    View view = u0;
    vec2 uv_1 = vec2(corner.uv.x, ((view.options.x > 0.5) ? (1.0 - corner.uv.y) : corner.uv.y));
    vec4 _e18 = texel_at(tex2, uv_1);
    float d = _e18.x;
    vec4 _e21 = texel_at(tex3, uv_1);
    float own = _e21.x;
    vec4 _e24 = texel_at(tex1, uv_1);
    vec4 nothing = vec4(0.0);
    if ((((d >= 0.99999) || (own >= 0.99999)) || (abs((own - d)) > max(view.options.y, 1e-5)))) {
        _fs2p_location0 = nothing;
        return;
    }
    bool done = (view.options.w > 0.5);
    vec3 diffuse = (clamp(_e24.xyz, vec3(0.0), vec3(1.0)) * (1.0 - clamp(_e24.w, 0.0, 1.0)));
    if ((((!(done) && (diffuse.x <= 0.0)) && (diffuse.y <= 0.0)) && (diffuse.z <= 0.0))) {
        _fs2p_location0 = nothing;
        return;
    }
    ivec2 size = ivec2(uvec2(textureSize(tex0, 0).xy));
    vec2 place = ((corner.uv * vec2(float(size.x), float(size.y))) - vec2(0.5));
    vec2 low = floor(place);
    vec2 f = (place - low);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e168 = i;
            i = (_e168 + 1);
        }
        loop_init = false;
        int _e93 = i;
        if ((_e93 < 4)) {
        } else {
            break;
        }
        {
            int _e95 = i;
            int x = (_e95 - 2 * (_e95 / 2));
            int _e98 = i;
            int y = (_e98 / 2);
            vec4 there = texelFetch(tex0, ivec2(min(max((int(low.x) + x), 0), (size.x - 1)), min(max((int(low.y) + y), 0), (size.y - 1))), 0);
            float apart = abs((d - there.w));
            if ((((there.w <= 0.0) || (there.w >= 0.99999)) || (apart > view.options.y))) {
                continue;
            }
            float w = ((((x == 0) ? (1.0 - f.x) : f.x) * ((y == 0) ? (1.0 - f.y) : f.y)) * (1.0 - (apart / max(view.options.y, 1e-6))));
            vec3 _e158 = sum;
            sum = (_e158 + (max(there.xyz, vec3(0.0)) * w));
            float _e165 = weight;
            weight = (_e165 + w);
        }
    }
    float _e170 = weight;
    if ((_e170 <= 0.0)) {
        _fs2p_location0 = nothing;
        return;
    }
    vec3 _e173 = sum;
    float _e174 = weight;
    vec3 mean = ((_e173 / vec3(_e174)) * max(view.options.z, 0.0));
    _fs2p_location0 = vec4(max((done ? mean : ((mean * diffuse) * 0.31830987)), vec3(0.0)), 0.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

struct View {
    float4 options;
};

struct vs_main_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Corner{float4(at, 0.0f, 1.0f), at * 0.5f + float2(0.5f)};
}

inline __attribute__((always_inline)) float4 texel_at(texture2d<float> t, float2 uv) {
    int2 all_ = int2(int(t.get_width()), int(t.get_height()));
    return t.read(uint2(clamp(int2(int(floor(uv.x * float(all_.x))), int(floor(uv.y * float(all_.y)))), int2(0), all_ - int2(1))));
}

fragment float4 fs_main(Corner corner [[stage_in]], constant View& view [[buffer(1)]], texture2d<float> light [[texture(0)]], texture2d<float> colours [[texture(1)]], texture2d<float> depth [[texture(2)]], texture2d<float> own_depth [[texture(3)]]) {
    float2 uv = float2(corner.uv.x, select(corner.uv.y, 1.0f - corner.uv.y, view.options.x > 0.5f));
    float d = texel_at(depth, uv).x;
    float own = texel_at(own_depth, uv).x;
    float4 colour = texel_at(colours, uv);
    float4 nothing = float4(0.0f);
    if (((d >= 0.99999f) || (own >= 0.99999f)) || (abs(own - d) > max(view.options.y, 1e-5f))) {
        return nothing;
    }
    bool done = view.options.w > 0.5f;
    float3 diffuse = clamp(colour.xyz, float3(0.0f), float3(1.0f)) * (1.0f - clamp(colour.w, 0.0f, 1.0f));
    if ((((!done) && (diffuse.x <= 0.0f)) && (diffuse.y <= 0.0f)) && (diffuse.z <= 0.0f)) {
        return nothing;
    }
    int2 size_ = int2(int(light.get_width()), int(light.get_height()));
    float2 place = corner.uv * float2(float(size_.x), float(size_.y)) - float2(0.5f);
    float2 low = floor(place);
    float2 f = place - low;
    float3 sum = float3(0.0f);
    float weight = 0.0f;
    for (int i = 0, i_end1 = 4; i < i_end1; i++) {
        int x = i % 2;
        int y = i / 2;
        float4 there = light.read(uint2(int2(clamp(int(low.x) + x, 0, size_.x - 1), clamp(int(low.y) + y, 0, size_.y - 1))));
        float apart = abs(d - there.w);
        if (((there.w <= 0.0f) || (there.w >= 0.99999f)) || (apart > view.options.y)) {
            continue;
        }
        float w = select(f.x, 1.0f - f.x, x == 0) * select(f.y, 1.0f - f.y, y == 0) * (1.0f - apart / max(view.options.y, 1e-6f));
        sum = sum + max(there.xyz, float3(0.0f)) * w;
        weight += w;
    }
    if (weight <= 0.0f) {
        return nothing;
    }
    float3 mean = sum / weight * max(view.options.z, 0.0f);
    return float4(max(select(mean * diffuse * (1.0f / 3.1415927f), mean, done), float3(0.0f)), 0.0f);
}
)");

} // namespace nemi::render::luma_compose
