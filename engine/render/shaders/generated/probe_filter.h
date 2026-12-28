// Made by tools/fledge/shaders.py from probe_filter.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::probe_filter {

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
layout(std140) uniform U0 { vec4 u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

uniform highp sampler2D tex3;

uniform highp sampler2D tex4;

uniform highp sampler2D tex5;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec3 light(vec4 params, highp sampler2D side0_, highp sampler2D side1_, highp sampler2D side2_, highp sampler2D side3_, highp sampler2D side4_, highp sampler2D side5_, vec3 d) {
    int side = 0;
    vec2 t = vec2(0.0);
    vec3 c = vec3(0.0);
    vec3 a = abs(d);
    if (((a.x >= a.y) && (a.x >= a.z))) {
        side = ((d.x >= 0.0) ? 0 : 1);
        t = (vec2(((d.x >= 0.0) ? d.z : -(d.z)), d.y) / vec2(a.x));
    } else {
        if ((a.y >= a.z)) {
            side = ((d.y >= 0.0) ? 2 : 3);
            t = (vec2(d.x, ((d.y >= 0.0) ? d.z : -(d.z))) / vec2(a.y));
        } else {
            side = ((d.z >= 0.0) ? 4 : 5);
            t = (vec2(((d.z >= 0.0) ? -(d.x) : d.x), d.y) / vec2(a.z));
        }
    }
    vec2 _e79 = t;
    t = ((_e79 * 0.5) + vec2(0.5));
    float _e86 = t.x;
    float _e88 = t.y;
    float _e90 = t.y;
    vec2 at_1 = vec2(_e86, ((params.x > 0.5) ? (1.0 - _e90) : _e88));
    int _e101 = side;
    if ((_e101 == 0)) {
        vec4 _e105 = textureLod(side0_, vec2(at_1), 0.0);
        c = _e105.xyz;
    }
    int _e107 = side;
    if ((_e107 == 1)) {
        vec4 _e111 = textureLod(side1_, vec2(at_1), 0.0);
        c = _e111.xyz;
    }
    int _e113 = side;
    if ((_e113 == 2)) {
        vec4 _e117 = textureLod(side2_, vec2(at_1), 0.0);
        c = _e117.xyz;
    }
    int _e119 = side;
    if ((_e119 == 3)) {
        vec4 _e123 = textureLod(side3_, vec2(at_1), 0.0);
        c = _e123.xyz;
    }
    int _e125 = side;
    if ((_e125 == 4)) {
        vec4 _e129 = textureLod(side4_, vec2(at_1), 0.0);
        c = _e129.xyz;
    }
    int _e131 = side;
    if ((_e131 == 5)) {
        vec4 _e135 = textureLod(side5_, vec2(at_1), 0.0);
        c = _e135.xyz;
    }
    vec3 _e137 = c;
    c = max(_e137, vec3(0.0));
    if ((params.y < 0.5)) {
        vec3 display_1_ = c;
        vec3 c_2_ = max(display_1_, vec3(0.0));
        vec3 low_3_ = (c_2_ / vec3(12.92));
        vec3 high_4_ = pow(((c_2_ + vec3(0.055)) / vec3(1.055)), vec3(2.4));
        c = vec3(((c_2_.x <= 0.04045) ? low_3_.x : high_4_.x), ((c_2_.y <= 0.04045) ? low_3_.y : high_4_.y), ((c_2_.z <= 0.04045) ? low_3_.z : high_4_.z));
    }
    vec3 _e179 = c;
    return min(_e179, vec3(65504.0));
}

vec3 way(float u, float v) {
    float phi = ((u - 0.5) * 6.2831855);
    float theta = (v * 3.1415927);
    return vec3((cos(phi) * sin(theta)), cos(theta), (sin(phi) * sin(theta)));
}

float mirrored(int i_2) {
    uint b = 0u;
    b = uint(i_2);
    uint _e3 = b;
    uint _e6 = b;
    b = ((_e3 << 16u) | (_e6 >> 16u));
    uint _e10 = b;
    uint _e15 = b;
    b = (((_e10 & 1431655765u) << 1u) | ((_e15 & 2863311530u) >> 1u));
    uint _e21 = b;
    uint _e26 = b;
    b = (((_e21 & 858993459u) << 2u) | ((_e26 & 3435973836u) >> 2u));
    uint _e32 = b;
    uint _e37 = b;
    b = (((_e32 & 252645135u) << 4u) | ((_e37 & 4042322160u) >> 4u));
    uint _e43 = b;
    uint _e48 = b;
    b = (((_e43 & 16711935u) << 8u) | ((_e48 & 4278255360u) >> 8u));
    uint _e54 = b;
    return (float(_e54) * 2.3283064e-10);
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    vec3 sum = vec3(0.0);
    int j = 0;
    int i = 0;
    float weights = 0.0;
    int i_1 = 0;
    float _e9 = u0.x;
    float down = ((_e9 > 0.5) ? (1.0 - corner.uv.y) : corner.uv.y);
    int row = min(max(int(floor((down * 264.0))), 0), 263);
    int band = (row / 66);
    int _e32 = (min(max(int(floor((corner.uv.x * 130.0))), 0), 129) + 127);
    int x = (_e32 - 128 * (_e32 / 128));
    int y = min(max(((row - (band * 66)) - 1), 0), 63);
    if ((band == 0)) {
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e95 = j;
                j = (_e95 + 1);
            }
            loop_init = false;
            int _e51 = j;
            if ((_e51 < 4)) {
            } else {
                break;
            }
            {
                i = 0;
                bool loop_init_1 = true;
                while(true) {
                    if (!loop_init_1) {
                        int _e92 = i;
                        i = (_e92 + 1);
                    }
                    loop_init_1 = false;
                    int _e56 = i;
                    if ((_e56 < 4)) {
                    } else {
                        break;
                    }
                    {
                        vec3 _e58 = sum;
                        vec4 _e60 = u0;
                        int _e69 = i;
                        int _e79 = j;
                        vec3 _e88 = way(((float(x) + ((float(_e69) + 0.5) * 0.25)) / 128.0), ((float(y) + ((float(_e79) + 0.5) * 0.25)) / 64.0));
                        vec3 _e89 = light(_e60, tex0, tex1, tex2, tex3, tex4, tex5, _e88);
                        sum = (_e58 + _e89);
                    }
                }
            }
        }
        vec3 _e97 = sum;
        _fs2p_location0 = vec4((_e97 * 0.0625), 1.0);
        return;
    }
    vec3 _e112 = way(((float(x) + 0.5) / 128.0), ((float(y) + 0.5) / 64.0));
    vec3 t_1 = normalize(cross(((abs(_e112.y) < 0.99) ? vec3(0.0, 1.0, 0.0) : vec3(1.0, 0.0, 0.0)), _e112));
    vec3 b_1 = cross(_e112, t_1);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e210 = i_1;
            i_1 = (_e210 + 1);
        }
        loop_init_2 = false;
        int _e134 = i_1;
        if ((_e134 < 256)) {
        } else {
            break;
        }
        {
            float rough_8_ = (float(band) / 3.0);
            int _e139 = i_1;
            float u_9_ = ((float(_e139) + 0.5) / 256.0);
            int _e145 = i_1;
            float _e146 = mirrored(_e145);
            float a_11_ = (rough_8_ * rough_8_);
            float z_12_ = sqrt(((1.0 - u_9_) / (1.0 + (((a_11_ * a_11_) - 1.0) * u_9_))));
            float s_13_ = sqrt(max(0.0, (1.0 - (z_12_ * z_12_))));
            float phi_14_ = (6.2831855 * _e146);
            vec3 h = vec3((s_13_ * cos(phi_14_)), (s_13_ * sin(phi_14_)), z_12_);
            vec3 l = (((2.0 * h.z) * h) - vec3(0.0, 0.0, 1.0));
            if ((l.z > 0.0)) {
                vec3 _e183 = sum;
                vec4 _e185 = u0;
                vec3 _e202 = light(_e185, tex0, tex1, tex2, tex3, tex4, tex5, normalize((((t_1 * l.x) + (b_1 * l.y)) + (_e112 * l.z))));
                sum = (_e183 + (_e202 * l.z));
                float _e206 = weights;
                weights = (_e206 + l.z);
            }
        }
    }
    vec3 _e212 = sum;
    float _e213 = weights;
    _fs2p_location0 = vec4(clamp((_e212 / vec3(max(_e213, 1e-6))), vec3(0.0), vec3(65504.0)), 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

struct vs_main_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float3 light(float4 params, texture2d<float> side0, texture2d<float> side1, texture2d<float> side2, texture2d<float> side3, texture2d<float> side4, texture2d<float> side5, sampler smooth_sampler, float3 d) {
    float3 a = abs(d);
    int side = 0;
    float2 t = float2(0.0f);
    if ((a.x >= a.y) && (a.x >= a.z)) {
        side = select(1, 0, d.x >= 0.0f);
        t = float2(select(-d.z, d.z, d.x >= 0.0f), d.y) / a.x;
    } else if (a.y >= a.z) {
        side = select(3, 2, d.y >= 0.0f);
        t = float2(d.x, select(-d.z, d.z, d.y >= 0.0f)) / a.y;
    } else {
        side = select(5, 4, d.z >= 0.0f);
        t = float2(select(d.x, -d.x, d.z >= 0.0f), d.y) / a.z;
    }
    t = t * 0.5f + 0.5f;
    float2 at = float2(t.x, select(t.y, 1.0f - t.y, params.x > 0.5f));
    float3 c = float3(0.0f);
    if (side == 0) {
        c = side0.sample(smooth_sampler, at, level(0.0f)).xyz;
    }
    if (side == 1) {
        c = side1.sample(smooth_sampler, at, level(0.0f)).xyz;
    }
    if (side == 2) {
        c = side2.sample(smooth_sampler, at, level(0.0f)).xyz;
    }
    if (side == 3) {
        c = side3.sample(smooth_sampler, at, level(0.0f)).xyz;
    }
    if (side == 4) {
        c = side4.sample(smooth_sampler, at, level(0.0f)).xyz;
    }
    if (side == 5) {
        c = side5.sample(smooth_sampler, at, level(0.0f)).xyz;
    }
    c = max(c, float3(0.0f));
    if (params.y < 0.5f) {
        c = from_srgb(c);
    }
    return min(c, float3(65504.0f));
}

inline __attribute__((always_inline)) float3 way(float u, float v) {
    float phi = (u - 0.5f) * 6.2831855f;
    float theta = v * 3.1415927f;
    return float3(cos(phi) * sin(theta), cos(theta), sin(phi) * sin(theta));
}

inline __attribute__((always_inline)) float3 half_way(float rough, float u, float v) {
    float a = rough * rough;
    float z = sqrt((1.0f - u) / (1.0f + (a * a - 1.0f) * u));
    float s = sqrt(max(0.0f, 1.0f - z * z));
    float phi = 6.2831855f * v;
    return float3(s * cos(phi), s * sin(phi), z);
}

inline __attribute__((always_inline)) float mirrored(int i) {
    uint b = uint(i);
    b = (b << 16) | (b >> 16);
    b = ((b & uint(1431655765)) << 1) | ((b & uint(2863311530u)) >> 1);
    b = ((b & uint(858993459)) << 2) | ((b & uint(3435973836u)) >> 2);
    b = ((b & uint(252645135)) << 4) | ((b & uint(4042322160u)) >> 4);
    b = ((b & uint(16711935)) << 8) | ((b & uint(4278255360u)) >> 8);
    return float(b) * 2.3283064e-10f;
}

fragment float4 fs_main(Corner corner [[stage_in]], constant float4& params [[buffer(1)]], texture2d<float> side0 [[texture(0)]], texture2d<float> side1 [[texture(1)]], texture2d<float> side2 [[texture(2)]], texture2d<float> side3 [[texture(3)]], texture2d<float> side4 [[texture(4)]], texture2d<float> side5 [[texture(5)]], sampler smooth_sampler [[sampler(0)]]) {
    float down = select(corner.uv.y, 1.0f - corner.uv.y, params.x > 0.5f);
    int row = clamp(int(floor(down * 264.0f)), 0, 263);
    int band = row / 66;
    int x = (clamp(int(floor(corner.uv.x * 130.0f)), 0, 129) + 127) % 128;
    int y = clamp(row - band * 66 - 1, 0, 63);
    float3 sum = float3(0.0f);
    if (band == 0) {
        for (int j = 0, j_end1 = 4; j < j_end1; j++) {
            for (int i = 0, i_end2 = 4; i < i_end2; i++) {
                sum = sum + light(params, side0, side1, side2, side3, side4, side5, smooth_sampler, way((float(x) + (float(i) + 0.5f) * 0.25f) / 128.0f, (float(y) + (float(j) + 0.5f) * 0.25f) / 64.0f));
            }
        }
        return float4(sum * 0.0625f, 1.0f);
    }
    float3 n = way((float(x) + 0.5f) / 128.0f, (float(y) + 0.5f) / 64.0f);
    float3 t = normalize(cross(select(float3(1.0f, 0.0f, 0.0f), float3(0.0f, 1.0f, 0.0f), abs(n.y) < 0.99f), n));
    float3 b = cross(n, t);
    float weights = float(0.0f);
    for (int i = 0, i_end3 = 256; i < i_end3; i++) {
        float3 h = half_way(float(band) / 3.0f, (float(i) + 0.5f) / 256.0f, mirrored(i));
        float3 l = 2.0f * h.z * h - float3(0.0f, 0.0f, 1.0f);
        if (l.z > 0.0f) {
            sum = sum + light(params, side0, side1, side2, side3, side4, side5, smooth_sampler, normalize(t * l.x + b * l.y + n * l.z)) * l.z;
            weights += l.z;
        }
    }
    return float4(clamp(sum / max(weights, 1e-6f), float3(0.0f), float3(65504.0f)), 1.0f);
}
)");

} // namespace nemi::render::probe_filter
