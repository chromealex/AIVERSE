// Made by tools/fledge/shaders.py from sea_foam.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::sea_foam {

inline constexpr const char* kVertex = R"(
struct Corner {
    vec4 position;
};

void main() {
    uint i_in = uint(gl_VertexID);
    int i_1 = int(i_in);
    Corner _tmp_return = Corner(vec4(((float(((i_1 << 1u) & 2)) * 2.0) - 1.0), ((float((i_1 & 2)) * 2.0) - 1.0), 0.0, 1.0));
    gl_Position = _tmp_return.position;
    return;
}
)";

inline constexpr const char* kFragment = R"(
layout(std140) uniform U0 { vec4 u0; };

layout(location = 0) out vec4 _fs2p_location0;

uint hashed(ivec3 p, uint seed) {
    uint h = 0u;
    h = (seed * 2654435761u);
    uint _e5 = h;
    h = ((_e5 ^ uint(p.x)) * 2246822519u);
    uint _e11 = h;
    uint _e12 = h;
    h = (_e11 ^ (_e12 >> 15u));
    uint _e16 = h;
    h = ((_e16 ^ uint(p.y)) * 3266489917u);
    uint _e22 = h;
    uint _e23 = h;
    h = (_e22 ^ (_e23 >> 13u));
    uint _e27 = h;
    h = ((_e27 ^ uint(p.z)) * 668265263u);
    uint _e33 = h;
    uint _e34 = h;
    h = (_e33 ^ (_e34 >> 16u));
    uint _e38 = h;
    uint _e41 = h;
    return ((_e38 * 374761393u) ^ (_e41 >> 11u));
}

vec2 cells(vec2 u, int many, uint seed_1) {
    float a = 9.0;
    float b = 9.0;
    int y = -1;
    int x = 0;
    vec2 at_1 = (u * float(many));
    vec2 c = floor(at_1);
    vec2 f = (at_1 - c);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e72 = y;
            y = (_e72 + 1);
        }
        loop_init = false;
        int _e14 = y;
        if ((_e14 < 2)) {
        } else {
            break;
        }
        {
            x = -1;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e69 = x;
                    x = (_e69 + 1);
                }
                loop_init_1 = false;
                int _e19 = x;
                if ((_e19 < 2)) {
                } else {
                    break;
                }
                {
                    int _e23 = x;
                    int _e24 = y;
                    ivec2 p_3_ = (ivec2(ivec2(c)) + ivec2(_e23, _e24));
                    int _e27 = p_3_.x;
                    int _e29 = ((_e27 - many * (_e27 / many)) + many);
                    int _e31 = p_3_.y;
                    int _e33 = ((_e31 - many * (_e31 / many)) + many);
                    uint _e36 = hashed(ivec3((_e29 - many * (_e29 / many)), (_e33 - many * (_e33 / many)), many), seed_1);
                    vec3 r = (vec3(float((_e36 & 1023u)), float(((_e36 >> 10u) & 1023u)), float(((_e36 >> 20u) & 1023u))) / vec3(1023.0));
                    int _e54 = x;
                    int _e56 = y;
                    float d = length(((vec2(float(_e54), float(_e56)) + r.xy) - f));
                    float _e63 = a;
                    if ((d < _e63)) {
                        float _e65 = a;
                        b = _e65;
                        a = d;
                    } else {
                        float _e66 = b;
                        if ((d < _e66)) {
                            b = d;
                        }
                    }
                }
            }
        }
    }
    float _e74 = a;
    float _e75 = b;
    float _e76 = a;
    return vec2(_e74, (_e75 - _e76));
}

void main() {
    vec4 at = gl_FragCoord;
    vec2 s = vec2(0.0);
    int j = 0;
    int i = 0;
    float _e6 = u0.y;
    int i_end8_ = int(_e6);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e130 = j;
            j = (_e130 + 1);
        }
        loop_init_2 = false;
        int _e10 = j;
        if ((_e10 < i_end8_)) {
        } else {
            break;
        }
        {
            i = 0;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e127 = i;
                    i = (_e127 + 1);
                }
                loop_init_3 = false;
                int _e14 = i;
                if ((_e14 < i_end8_)) {
                } else {
                    break;
                }
                {
                    int _e18 = i;
                    int _e20 = j;
                    float _e32 = u0.x;
                    vec2 v_9_ = ((floor(at.xy) + ((vec2(float(_e18), float(_e20)) + vec2(0.5)) / vec2(float(i_end8_)))) / vec2(_e32));
                    vec2 _e37 = cells(v_9_, 5, 1u);
                    vec2 _e44 = cells((v_9_ + vec2(0.37)), 5, 2u);
                    vec2 w_10_ = (vec2(_e37.x, _e44.x) - vec2(0.4));
                    vec2 u_11_ = (v_9_ + (w_10_ * 0.035));
                    vec2 _e55 = cells(u_11_, 9, 3u);
                    float l_12_ = (1.0 - smoothstep(0.0, 0.3, _e55.y));
                    vec2 _e67 = cells((u_11_ + (w_10_ * 0.02)), 23, 4u);
                    float m_13_ = (1.0 - smoothstep(0.0, 0.34, _e67.y));
                    vec2 _e76 = cells(u_11_, 61, 5u);
                    float n_14_ = (1.0 - smoothstep(0.0, 0.45, _e76.y));
                    vec2 _e85 = cells(u_11_, 130, 6u);
                    float e_15_ = (1.0 - smoothstep(0.0, 0.5, _e85.y));
                    vec2 _e94 = cells(v_9_, 4, 7u);
                    float big_16_ = (1.0 - smoothstep(0.1, 0.8, _e94.x));
                    vec2 _e101 = s;
                    s = (_e101 + vec2(clamp((((((l_12_ * 0.34) + (m_13_ * 0.27)) + (n_14_ * 0.2)) + (e_15_ * 0.1)) + (big_16_ * 0.22)), 0.0, 1.0), ((n_14_ * 0.6) + (e_15_ * 0.4))));
                }
            }
        }
    }
    vec2 _e132 = s;
    _fs2p_location0 = vec4((_e132 / vec2(float((i_end8_ * i_end8_)))), 0.0, 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
};

vertex Corner vs_main(uint i_in [[vertex_id]]) {
    int i = int(i_in);
    return Corner{float4(float((i << 1) & 2) * 2.0f - 1.0f, float(i & 2) * 2.0f - 1.0f, 0.0f, 1.0f)};
}

inline __attribute__((always_inline)) float3 three(uint h) {
    return float3(float(h & 1023u), float((h >> 10) & 1023u), float((h >> 20) & 1023u)) / 1023.0f;
}

inline __attribute__((always_inline)) uint hashed(int3 p, uint seed) {
    uint h = seed * uint(2654435761u);
    h = (h ^ uint(p.x)) * uint(2246822519u);
    h = h ^ (h >> 15);
    h = (h ^ uint(p.y)) * uint(3266489917u);
    h = h ^ (h >> 13);
    h = (h ^ uint(p.z)) * uint(668265263);
    h = h ^ (h >> 16);
    return (h * uint(374761393)) ^ (h >> 11);
}

inline __attribute__((always_inline)) uint wrapped(int2 p, int many, uint seed) {
    return hashed(int3(((p.x % many) + many) % many, ((p.y % many) + many) % many, many), seed);
}

inline __attribute__((always_inline)) float2 cells(float2 u, int many, uint seed) {
    float2 at = u * float(many);
    float2 c = floor(at);
    float2 f = at - c;
    float a = 9.0f;
    float b = 9.0f;
    for (int y = (-1), y_end1 = 2; y < y_end1; y++) {
        for (int x = (-1), x_end2 = 2; x < x_end2; x++) {
            float3 r = three(wrapped(int2(int2(c)) + int2(x, y), many, seed));
            float d = length(float2(float(x), float(y)) + r.xy - f);
            if (d < a) {
                b = a;
                a = d;
            } else if (d < b) {
                b = d;
            }
        }
    }
    return float2(a, b - a);
}

inline __attribute__((always_inline)) float2 foam(float2 v) {
    float2 w = float2(cells(v, 5, 1u).x, cells(v + 0.37f, 5, 2u).x) - 0.4f;
    float2 u = v + w * 0.035f;
    float l = 1.0f - smoothstep(0.0f, 0.3f, cells(u, 9, 3u).y);
    float m = 1.0f - smoothstep(0.0f, 0.34f, cells(u + w * 0.02f, 23, 4u).y);
    float n = 1.0f - smoothstep(0.0f, 0.45f, cells(u, 61, 5u).y);
    float e = 1.0f - smoothstep(0.0f, 0.5f, cells(u, 130, 6u).y);
    float big = 1.0f - smoothstep(0.1f, 0.8f, cells(v, 4, 7u).x);
    return float2(clamp(l * 0.34f + m * 0.27f + n * 0.2f + e * 0.1f + big * 0.22f, 0.0f, 1.0f), n * 0.6f + e * 0.4f);
}

fragment float4 fs_main(float4 at [[position]], constant float4& level_ [[buffer(1)]]) {
    float2 s = float2(0.0f);
    int k = int(level_.y);
    for (int j = 0, j_end3 = k; j < j_end3; j++) {
        for (int i = 0, i_end4 = k; i < i_end4; i++) {
            s = s + foam((floor(at.xy) + (float2(float(i), float(j)) + 0.5f) / float(k)) / level_.x);
        }
    }
    return float4(s / float(k * k), 0.0f, 1.0f);
}
)");

} // namespace nemi::render::sea_foam
