// Made by tools/fledge/shaders.py from sea_transform.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::sea_transform {

namespace moment {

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
struct Moment {
    vec4 bands[5];
    vec4 more[5];
    vec4 at;
};
struct Two {
    vec4 a;
    vec4 b;
};
layout(std140) uniform U0 { Moment u0; };

uniform highp sampler2D tex0;

layout(location = 0) out vec4 _fs2p_location0;
layout(location = 1) out vec4 _fs2p_location1;

vec2 times_i(vec2 v) {
    return vec2(-(v.y), v.x);
}

void main() {
    vec4 at = gl_FragCoord;
    ivec2 p_1 = ivec2(ivec2(at.xy));
    int side_1 = ivec2(uvec2(textureSize(tex0, 0).xy)).y;
    int i_1 = (p_1.x / side_1);
    int _e10 = p_1.x;
    ivec2 c = ivec2((_e10 - side_1 * (_e10 / side_1)), p_1.y);
    vec4 g = u0.bands[i_1];
    vec2 n = ((vec2(float(((c.x < (side_1 / 2)) ? c.x : (c.x - side_1))), float(((c.y < (side_1 / 2)) ? c.y : (c.y - side_1)))) * 6.2831855) / vec2(g.x));
    vec2 k = vec2(((g.y * n.x) - (g.z * n.y)), ((g.z * n.x) + (g.y * n.y)));
    float l = length(k);
    if ((l <= 0.0)) {
        Two _tmp_return = Two(vec4(0.0), vec4(0.0));
        _fs2p_location0 = _tmp_return.a;
        _fs2p_location1 = _tmp_return.b;
        return;
    }
    vec4 h = texelFetch(tex0, p_1, 0);
    float _e71 = u0.at.y;
    float _e77 = u0.at.z;
    float _e81 = u0.at.z;
    float pace = floor(((sqrt(((_e71 * l) * (1.0 + ((l * l) / (_e77 * _e81))))) / 0.0061359233) + 0.5));
    float _e96 = u0.at.x;
    float w_1 = (6.2831855 * fract((pace * (_e96 / 1024.0))));
    float cs = cos(w_1);
    float sn = sin(w_1);
    float f = u0.more[i_1].x;
    vec2 z_1 = (vec2(((h.x * cs) + (h.y * sn)), ((h.y * cs) - (h.x * sn))) + vec2(((h.z * cs) - (h.w * sn)), ((h.w * cs) + (h.z * sn))));
    vec2 _e133 = times_i(z_1);
    vec2 _e138 = times_i(((_e133 * k.x) / vec2(l)));
    vec2 _e147 = times_i(((_e133 * k.x) * f));
    vec2 _e159 = times_i((((-(z_1) * k.x) * k.x) / vec2(l)));
    vec2 _e175 = times_i((((-(z_1) * k.x) * k.y) / vec2(l)));
    Two _tmp_return = Two(vec4((z_1 + _e138), (((_e133 * k.y) / vec2(l)) + _e147)), (vec4(((_e133 * k.y) + _e159), ((((-(z_1) * k.y) * k.y) / vec2(l)) + _e175)) * f));
    _fs2p_location0 = _tmp_return.a;
    _fs2p_location1 = _tmp_return.b;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
};

struct Moment {
    float4 bands[5];
    float4 more[5];
    float4 at;
};

struct Two {
    float4 a [[color(0)]];
    float4 b [[color(1)]];
};

vertex Corner vs_main(uint i_in [[vertex_id]]) {
    int i = int(i_in);
    return Corner{float4(float((i << 1) & 2) * 2.0f - 1.0f, float(i & 2) * 2.0f - 1.0f, 0.0f, 1.0f)};
}

inline __attribute__((always_inline)) float2 times_i(float2 v) {
    return float2(-v.y, v.x);
}

fragment Two fs_main(float4 at [[position]], constant Moment& m [[buffer(1)]], texture2d<float> spectrum [[texture(0)]]) {
    int2 p = int2(int2(at.xy));
    int side = int2(int(spectrum.get_width()), int(spectrum.get_height())).y;
    int i = p.x / side;
    int2 c = int2(p.x % side, p.y);
    float4 g = m.bands[i];
    float2 n = float2(float(select(c.x - side, c.x, c.x < side / 2)), float(select(c.y - side, c.y, c.y < side / 2))) * 6.2831855f / g.x;
    float2 k = float2(g.y * n.x - g.z * n.y, g.z * n.x + g.y * n.y);
    float l = length(k);
    if (l <= 0.0f) {
        return Two{float4(0.0f), float4(0.0f)};
    }
    float4 h = spectrum.read(uint2(p));
    float pace = floor(sqrt(m.at.y * l * (1.0f + l * l / (m.at.z * m.at.z))) / 0.0061359233f + 0.5f);
    float w = 6.2831855f * fract(pace * (m.at.x / 1024.0f));
    float cs = cos(w);
    float sn = sin(w);
    float f = m.more[i].x;
    float2 z = float2(h.x * cs + h.y * sn, h.y * cs - h.x * sn) + float2(h.z * cs - h.w * sn, h.w * cs + h.z * sn);
    float2 iz = times_i(z);
    return Two{float4(z + times_i(iz * k.x / l), iz * k.y / l + times_i(iz * k.x * f)), float4(iz * k.y + times_i((-z) * k.x * k.x / l), (-z) * k.y * k.y / l + times_i((-z) * k.x * k.y / l)) * f};
}

inline __attribute__((always_inline)) float4 turned(float4 v, float2 w) {
    return float4(v.x * w.x - v.y * w.y, v.x * w.y + v.y * w.x, v.z * w.x - v.w * w.y, v.z * w.y + v.w * w.x);
}

inline __attribute__((always_inline)) Two mean(int band, int4 which, int2 p, texture2d<float> first, texture2d<float> second, sampler smooth_first, sampler smooth_second) {
    int side = int2(int(first.get_width()), int(first.get_height())).y;
    int2 from = int2(band * side, 0);
    if (which.z == 0) {
        return Two{first.read(uint2(p + from)), second.read(uint2(p + from))};
    }
    int k = (1 << which.z) >> 1;
    float2 z = 1.0f / float2(float(side) * 5.0f, float(side));
    int2 corner = p * (1 << which.z) + from;
    float4 a = float4(0.0f);
    float4 b = float4(0.0f);
    for (int j = 0, j_end2 = k; j < j_end2; j++) {
        for (int i = 0, i_end3 = k; i < i_end3; i++) {
            float2 u = (float2(float2(corner + int2(i, j) * 2)) + 1.0f) * z;
            a = a + first.sample(smooth_first, u, level(0.0f));
            b = b + second.sample(smooth_second, u, level(0.0f));
        }
    }
    return Two{a / float(k * k), b / float(k * k)};
}
)");

} // namespace moment

namespace turn {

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
struct Two {
    vec4 a;
    vec4 b;
};
layout(std140) uniform U0 { ivec4 u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

layout(location = 0) out vec4 _fs2p_location0;
layout(location = 1) out vec4 _fs2p_location1;

vec4 turned(vec4 v_1, vec2 w) {
    return vec4(((v_1.x * w.x) - (v_1.y * w.y)), ((v_1.x * w.y) + (v_1.y * w.x)), ((v_1.z * w.x) - (v_1.w * w.y)), ((v_1.z * w.y) + (v_1.w * w.x)));
}

void main() {
    vec4 at_1 = gl_FragCoord;
    vec4 a = vec4(0.0);
    vec4 b = vec4(0.0);
    int r = 0;
    ivec2 p_1 = ivec2(ivec2(at_1.xy));
    int side_1 = ivec2(uvec2(textureSize(tex0, 0).xy)).y;
    int h = u0.x;
    int _e13 = u0.z;
    int n = (_e13 * h);
    int _e17 = u0.y;
    bool down = (_e17 > 0);
    int _e20 = p_1.x;
    int x = (down ? p_1.y : (_e20 - side_1 * (_e20 / side_1)));
    int _e25 = p_1.x;
    int base = (p_1.x - (_e25 - side_1 * (_e25 / side_1)));
    int j_1 = (((x / n) * h) + (x - h * (x / h)));
    float g = ((6.2831855 * float((x - n * (x / n)))) / float(n));
    int r_end1_ = u0.z;
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e86 = r;
            r = (_e86 + 1);
        }
        loop_init_2 = false;
        int _e49 = r;
        if ((_e49 < r_end1_)) {
        } else {
            break;
        }
        {
            int _e51 = r;
            int _e54 = u0.z;
            int i_1 = (j_1 + (_e51 * (side_1 / _e54)));
            ivec2 s = (down ? ivec2(p_1.x, i_1) : ivec2((base + i_1), p_1.y));
            int _e64 = r;
            int _e68 = r;
            vec2 w_1 = vec2(cos((g * float(_e64))), sin((g * float(_e68))));
            vec4 _e73 = a;
            vec4 _e76 = texelFetch(tex0, s, 0);
            vec4 _e77 = turned(_e76, w_1);
            a = (_e73 + _e77);
            vec4 _e79 = b;
            vec4 _e82 = texelFetch(tex1, s, 0);
            vec4 _e83 = turned(_e82, w_1);
            b = (_e79 + _e83);
        }
    }
    vec4 _e88 = a;
    vec4 _e89 = b;
    Two _tmp_return = Two(_e88, _e89);
    _fs2p_location0 = _tmp_return.a;
    _fs2p_location1 = _tmp_return.b;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
};

struct Two {
    float4 a [[color(0)]];
    float4 b [[color(1)]];
};

vertex Corner vs_main(uint i_in [[vertex_id]]) {
    int i = int(i_in);
    return Corner{float4(float((i << 1) & 2) * 2.0f - 1.0f, float(i & 2) * 2.0f - 1.0f, 0.0f, 1.0f)};
}

inline __attribute__((always_inline)) float2 times_i(float2 v) {
    return float2(-v.y, v.x);
}

inline __attribute__((always_inline)) float4 turned(float4 v, float2 w) {
    return float4(v.x * w.x - v.y * w.y, v.x * w.y + v.y * w.x, v.z * w.x - v.w * w.y, v.z * w.y + v.w * w.x);
}

fragment Two fs_main(float4 at [[position]], constant int4& step_ [[buffer(1)]], texture2d<float> first [[texture(0)]], texture2d<float> second [[texture(1)]]) {
    int2 p = int2(int2(at.xy));
    int side = int2(int(first.get_width()), int(first.get_height())).y;
    int h = step_.x;
    int n = step_.z * h;
    bool down = step_.y > 0;
    int x = select(p.x % side, p.y, down);
    int base = p.x - (p.x % side);
    int j = x / n * h + (x % h);
    float g = 6.2831855f * float(x % n) / float(n);
    float4 a = float4(0.0f);
    float4 b = float4(0.0f);
    for (int r = 0, r_end1 = step_.z; r < r_end1; r++) {
        int i = j + r * (side / step_.z);
        int2 s = select(int2(base + i, p.y), int2(p.x, i), down);
        float2 w = float2(cos(g * float(r)), sin(g * float(r)));
        a = a + turned(first.read(uint2(s)), w);
        b = b + turned(second.read(uint2(s)), w);
    }
    return Two{a, b};
}

inline __attribute__((always_inline)) Two mean(int band, int4 which, int2 p, texture2d<float> first, texture2d<float> second, sampler smooth_first, sampler smooth_second) {
    int side = int2(int(first.get_width()), int(first.get_height())).y;
    int2 from = int2(band * side, 0);
    if (which.z == 0) {
        return Two{first.read(uint2(p + from)), second.read(uint2(p + from))};
    }
    int k = (1 << which.z) >> 1;
    float2 z = 1.0f / float2(float(side) * 5.0f, float(side));
    int2 corner = p * (1 << which.z) + from;
    float4 a = float4(0.0f);
    float4 b = float4(0.0f);
    for (int j = 0, j_end2 = k; j < j_end2; j++) {
        for (int i = 0, i_end3 = k; i < i_end3; i++) {
            float2 u = (float2(float2(corner + int2(i, j) * 2)) + 1.0f) * z;
            a = a + first.sample(smooth_first, u, level(0.0f));
            b = b + second.sample(smooth_second, u, level(0.0f));
        }
    }
    return Two{a / float(k * k), b / float(k * k)};
}
)");

} // namespace turn

namespace band {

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
struct Moment {
    vec4 bands[5];
    vec4 more[5];
    vec4 at;
};
struct Two {
    vec4 a;
    vec4 b;
};
layout(std140) uniform U0 { Moment u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

layout(location = 0) out vec4 _fs2p_location0;
layout(location = 1) out vec4 _fs2p_location1;

void main() {
    vec4 at_2 = gl_FragCoord;
    float fold = -9.0;
    float lasts = 1.2;
    ivec2 p_1 = ivec2(ivec2(at_2.xy));
    int i_1 = (p_1.x / ivec2(uvec2(textureSize(tex0, 0).xy)).y);
    float _e14 = u0.bands[i_1].w;
    float k = (1.0 / _e14);
    float _e21 = u0.more[i_1].x;
    float f = (k / _e21);
    vec4 _e25 = texelFetch(tex0, p_1, 0);
    vec4 one = (_e25 * vec4(k, k, k, f));
    vec4 _e30 = texelFetch(tex1, p_1, 0);
    vec4 two = (_e30 * f);
    float xx = (1.0 + two.y);
    float yy = (1.0 + two.z);
    float packed_ = ((xx * yy) - (two.w * two.w));
    if ((i_1 == 0)) {
        fold = 0.62;
        lasts = 5.0;
    } else {
        if ((i_1 == 1)) {
            fold = 0.5;
            lasts = 3.2;
        } else {
            if ((i_1 == 2)) {
                fold = 0.38;
            }
        }
    }
    float _e58 = fold;
    float foam = clamp(((_e58 - packed_) * 2.6), 0.0, 1.0);
    vec4 _e67 = texelFetch(tex2, p_1, 0);
    float old = _e67.w;
    vec2 s = vec2((one.w / max(xx, 0.35)), (two.x / max(yy, 0.35)));
    float _e84 = u0.at.w;
    float _e86 = lasts;
    Two _tmp_return = Two(vec4(one.y, one.z, one.x, max(foam, (old * exp((-(_e84) / _e86))))), vec4(s, (s * s)));
    _fs2p_location0 = _tmp_return.a;
    _fs2p_location1 = _tmp_return.b;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
};

struct Moment {
    float4 bands[5];
    float4 more[5];
    float4 at;
};

struct Two {
    float4 a [[color(0)]];
    float4 b [[color(1)]];
};

vertex Corner vs_main(uint i_in [[vertex_id]]) {
    int i = int(i_in);
    return Corner{float4(float((i << 1) & 2) * 2.0f - 1.0f, float(i & 2) * 2.0f - 1.0f, 0.0f, 1.0f)};
}

inline __attribute__((always_inline)) float2 times_i(float2 v) {
    return float2(-v.y, v.x);
}

inline __attribute__((always_inline)) float4 turned(float4 v, float2 w) {
    return float4(v.x * w.x - v.y * w.y, v.x * w.y + v.y * w.x, v.z * w.x - v.w * w.y, v.z * w.y + v.w * w.x);
}

fragment Two fs_main(float4 at [[position]], constant Moment& m [[buffer(1)]], texture2d<float> first [[texture(0)]], texture2d<float> second [[texture(1)]], texture2d<float> before [[texture(2)]]) {
    int2 p = int2(int2(at.xy));
    int i = p.x / int2(int(first.get_width()), int(first.get_height())).y;
    float k = 1.0f / m.bands[i].w;
    float f = k / m.more[i].x;
    float4 one = first.read(uint2(p)) * float4(k, k, k, f);
    float4 two = second.read(uint2(p)) * f;
    float xx = 1.0f + two.y;
    float yy = 1.0f + two.z;
    float packed = xx * yy - two.w * two.w;
    float fold = -9.0f;
    float lasts = 1.2f;
    if (i == 0) {
        fold = 0.62f;
        lasts = 5.0f;
    } else if (i == 1) {
        fold = 0.5f;
        lasts = 3.2f;
    } else if (i == 2) {
        fold = 0.38f;
    }
    float foam = clamp((fold - packed) * 2.6f, 0.0f, 1.0f);
    float old = before.read(uint2(p)).w;
    float2 s = float2(one.w / max(xx, 0.35f), two.x / max(yy, 0.35f));
    return Two{float4(one.y, one.z, one.x, max(foam, old * exp((-m.at.w) / lasts))), float4(s, s * s)};
}

inline __attribute__((always_inline)) Two mean(int band, int4 which, int2 p, texture2d<float> first, texture2d<float> second, sampler smooth_first, sampler smooth_second) {
    int side = int2(int(first.get_width()), int(first.get_height())).y;
    int2 from = int2(band * side, 0);
    if (which.z == 0) {
        return Two{first.read(uint2(p + from)), second.read(uint2(p + from))};
    }
    int k = (1 << which.z) >> 1;
    float2 z = 1.0f / float2(float(side) * 5.0f, float(side));
    int2 corner = p * (1 << which.z) + from;
    float4 a = float4(0.0f);
    float4 b = float4(0.0f);
    for (int j = 0, j_end2 = k; j < j_end2; j++) {
        for (int i = 0, i_end3 = k; i < i_end3; i++) {
            float2 u = (float2(float2(corner + int2(i, j) * 2)) + 1.0f) * z;
            a = a + first.sample(smooth_first, u, level(0.0f));
            b = b + second.sample(smooth_second, u, level(0.0f));
        }
    }
    return Two{a / float(k * k), b / float(k * k)};
}
)");

} // namespace band

namespace level_two {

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
struct Two {
    vec4 a;
    vec4 b;
};
struct Four {
    vec4 a;
    vec4 b;
    vec4 c;
    vec4 d;
};
layout(std140) uniform U0 { ivec4 u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

layout(location = 0) out vec4 _fs2p_location0;
layout(location = 1) out vec4 _fs2p_location1;
layout(location = 2) out vec4 _fs2p_location2;
layout(location = 3) out vec4 _fs2p_location3;

Two mean(int band, ivec4 which, ivec2 p, highp sampler2D first, highp sampler2D second) {
    vec4 a_1 = vec4(0.0);
    vec4 b_1 = vec4(0.0);
    int j = 0;
    int i = 0;
    int side = ivec2(uvec2(textureSize(first, 0).xy)).y;
    ivec2 from = ivec2((band * side), 0);
    if ((which.z == 0)) {
        vec4 _e18 = texelFetch(first, (p + from), 0);
        vec4 _e21 = texelFetch(second, (p + from), 0);
        return Two(_e18, _e21);
    }
    int i_end3_ = ((1 << uint(which.z)) >> 1u);
    vec2 z = (vec2(1.0) / vec2((float(side) * 5.0), float(side)));
    ivec2 corner = ((p * (1 << uint(which.z))) + from);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e81 = j;
            j = (_e81 + 1);
        }
        loop_init = false;
        int _e51 = j;
        if ((_e51 < i_end3_)) {
        } else {
            break;
        }
        {
            i = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e78 = i;
                    i = (_e78 + 1);
                }
                loop_init_1 = false;
                int _e55 = i;
                if ((_e55 < i_end3_)) {
                } else {
                    break;
                }
                {
                    int _e57 = i;
                    int _e58 = j;
                    vec2 u = ((vec2(vec2((corner + (ivec2(_e57, _e58) * 2)))) + vec2(1.0)) * z);
                    vec4 _e69 = a_1;
                    vec4 _e71 = textureLod(first, vec2(u), 0.0);
                    a_1 = (_e69 + _e71);
                    vec4 _e73 = b_1;
                    vec4 _e75 = textureLod(second, vec2(u), 0.0);
                    b_1 = (_e73 + _e75);
                }
            }
        }
    }
    vec4 _e83 = a_1;
    vec4 _e88 = b_1;
    return Two((_e83 / vec4(float((i_end3_ * i_end3_)))), (_e88 / vec4(float((i_end3_ * i_end3_)))));
}

void main() {
    vec4 at_3 = gl_FragCoord;
    ivec2 p_1 = ivec2(ivec2(at_3.xy));
    int _e6 = u0.x;
    ivec4 _e8 = u0;
    Two _e13 = mean(_e6, _e8, p_1, tex0, tex1);
    int _e16 = u0.y;
    ivec4 _e18 = u0;
    Two _e23 = mean(_e16, _e18, p_1, tex0, tex1);
    Four _tmp_return = Four(_e13.a, _e13.b, _e23.a, _e23.b);
    _fs2p_location0 = _tmp_return.a;
    _fs2p_location1 = _tmp_return.b;
    _fs2p_location2 = _tmp_return.c;
    _fs2p_location3 = _tmp_return.d;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
};

struct Two {
    float4 a [[color(0)]];
    float4 b [[color(1)]];
};

struct Four {
    float4 a [[color(0)]];
    float4 b [[color(1)]];
    float4 c [[color(2)]];
    float4 d [[color(3)]];
};

vertex Corner vs_main(uint i_in [[vertex_id]]) {
    int i = int(i_in);
    return Corner{float4(float((i << 1) & 2) * 2.0f - 1.0f, float(i & 2) * 2.0f - 1.0f, 0.0f, 1.0f)};
}

inline __attribute__((always_inline)) float2 times_i(float2 v) {
    return float2(-v.y, v.x);
}

inline __attribute__((always_inline)) float4 turned(float4 v, float2 w) {
    return float4(v.x * w.x - v.y * w.y, v.x * w.y + v.y * w.x, v.z * w.x - v.w * w.y, v.z * w.y + v.w * w.x);
}

inline __attribute__((always_inline)) Two mean(int band, int4 which, int2 p, texture2d<float> first, texture2d<float> second, sampler smooth_first, sampler smooth_second) {
    int side = int2(int(first.get_width()), int(first.get_height())).y;
    int2 from = int2(band * side, 0);
    if (which.z == 0) {
        return Two{first.read(uint2(p + from)), second.read(uint2(p + from))};
    }
    int k = (1 << which.z) >> 1;
    float2 z = 1.0f / float2(float(side) * 5.0f, float(side));
    int2 corner = p * (1 << which.z) + from;
    float4 a = float4(0.0f);
    float4 b = float4(0.0f);
    for (int j = 0, j_end2 = k; j < j_end2; j++) {
        for (int i = 0, i_end3 = k; i < i_end3; i++) {
            float2 u = (float2(float2(corner + int2(i, j) * 2)) + 1.0f) * z;
            a = a + first.sample(smooth_first, u, level(0.0f));
            b = b + second.sample(smooth_second, u, level(0.0f));
        }
    }
    return Two{a / float(k * k), b / float(k * k)};
}

fragment Four fs_main(float4 at [[position]], constant int4& which [[buffer(1)]], texture2d<float> first [[texture(0)]], texture2d<float> second [[texture(1)]], sampler smooth_first [[sampler(0)]], sampler smooth_second [[sampler(1)]]) {
    int2 p = int2(int2(at.xy));
    Two x = mean(which.x, which, p, first, second, smooth_first, smooth_second);
    Two y = mean(which.y, which, p, first, second, smooth_first, smooth_second);
    return Four{x.a, x.b, y.a, y.b};
}
)");

} // namespace level_two

namespace level_one {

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
struct Two {
    vec4 a;
    vec4 b;
};
layout(std140) uniform U0 { ivec4 u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

layout(location = 0) out vec4 _fs2p_location0;
layout(location = 1) out vec4 _fs2p_location1;

Two mean(int band, ivec4 which, ivec2 p, highp sampler2D first, highp sampler2D second) {
    vec4 a_1 = vec4(0.0);
    vec4 b_1 = vec4(0.0);
    int j = 0;
    int i = 0;
    int side = ivec2(uvec2(textureSize(first, 0).xy)).y;
    ivec2 from = ivec2((band * side), 0);
    if ((which.z == 0)) {
        vec4 _e18 = texelFetch(first, (p + from), 0);
        vec4 _e21 = texelFetch(second, (p + from), 0);
        return Two(_e18, _e21);
    }
    int i_end3_ = ((1 << uint(which.z)) >> 1u);
    vec2 z = (vec2(1.0) / vec2((float(side) * 5.0), float(side)));
    ivec2 corner = ((p * (1 << uint(which.z))) + from);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e81 = j;
            j = (_e81 + 1);
        }
        loop_init = false;
        int _e51 = j;
        if ((_e51 < i_end3_)) {
        } else {
            break;
        }
        {
            i = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e78 = i;
                    i = (_e78 + 1);
                }
                loop_init_1 = false;
                int _e55 = i;
                if ((_e55 < i_end3_)) {
                } else {
                    break;
                }
                {
                    int _e57 = i;
                    int _e58 = j;
                    vec2 u = ((vec2(vec2((corner + (ivec2(_e57, _e58) * 2)))) + vec2(1.0)) * z);
                    vec4 _e69 = a_1;
                    vec4 _e71 = textureLod(first, vec2(u), 0.0);
                    a_1 = (_e69 + _e71);
                    vec4 _e73 = b_1;
                    vec4 _e75 = textureLod(second, vec2(u), 0.0);
                    b_1 = (_e73 + _e75);
                }
            }
        }
    }
    vec4 _e83 = a_1;
    vec4 _e88 = b_1;
    return Two((_e83 / vec4(float((i_end3_ * i_end3_)))), (_e88 / vec4(float((i_end3_ * i_end3_)))));
}

void main() {
    vec4 at_4 = gl_FragCoord;
    int _e3 = u0.x;
    ivec4 _e5 = u0;
    Two _e13 = mean(_e3, _e5, ivec2(ivec2(at_4.xy)), tex0, tex1);
    _fs2p_location0 = _e13.a;
    _fs2p_location1 = _e13.b;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
};

struct Two {
    float4 a [[color(0)]];
    float4 b [[color(1)]];
};

vertex Corner vs_main(uint i_in [[vertex_id]]) {
    int i = int(i_in);
    return Corner{float4(float((i << 1) & 2) * 2.0f - 1.0f, float(i & 2) * 2.0f - 1.0f, 0.0f, 1.0f)};
}

inline __attribute__((always_inline)) float2 times_i(float2 v) {
    return float2(-v.y, v.x);
}

inline __attribute__((always_inline)) float4 turned(float4 v, float2 w) {
    return float4(v.x * w.x - v.y * w.y, v.x * w.y + v.y * w.x, v.z * w.x - v.w * w.y, v.z * w.y + v.w * w.x);
}

inline __attribute__((always_inline)) Two mean(int band, int4 which, int2 p, texture2d<float> first, texture2d<float> second, sampler smooth_first, sampler smooth_second) {
    int side = int2(int(first.get_width()), int(first.get_height())).y;
    int2 from = int2(band * side, 0);
    if (which.z == 0) {
        return Two{first.read(uint2(p + from)), second.read(uint2(p + from))};
    }
    int k = (1 << which.z) >> 1;
    float2 z = 1.0f / float2(float(side) * 5.0f, float(side));
    int2 corner = p * (1 << which.z) + from;
    float4 a = float4(0.0f);
    float4 b = float4(0.0f);
    for (int j = 0, j_end2 = k; j < j_end2; j++) {
        for (int i = 0, i_end3 = k; i < i_end3; i++) {
            float2 u = (float2(float2(corner + int2(i, j) * 2)) + 1.0f) * z;
            a = a + first.sample(smooth_first, u, level(0.0f));
            b = b + second.sample(smooth_second, u, level(0.0f));
        }
    }
    return Two{a / float(k * k), b / float(k * k)};
}

fragment Two fs_main(float4 at [[position]], constant int4& which [[buffer(1)]], texture2d<float> first [[texture(0)]], texture2d<float> second [[texture(1)]], sampler smooth_first [[sampler(0)]], sampler smooth_second [[sampler(1)]]) {
    return mean(which.x, which, int2(int2(at.xy)), first, second, smooth_first, smooth_second);
}
)");

} // namespace level_one

namespace shrink {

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
struct Two {
    vec4 a;
    vec4 b;
};
layout(std140) uniform U0 { ivec4 u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

layout(location = 0) out vec4 _fs2p_location0;
layout(location = 1) out vec4 _fs2p_location1;

Two mean(int band, ivec4 which, ivec2 p, highp sampler2D first, highp sampler2D second) {
    vec4 a_1 = vec4(0.0);
    vec4 b_1 = vec4(0.0);
    int j = 0;
    int i = 0;
    int side = ivec2(uvec2(textureSize(first, 0).xy)).y;
    ivec2 from = ivec2((band * side), 0);
    if ((which.z == 0)) {
        vec4 _e18 = texelFetch(first, (p + from), 0);
        vec4 _e21 = texelFetch(second, (p + from), 0);
        return Two(_e18, _e21);
    }
    int i_end3_ = ((1 << uint(which.z)) >> 1u);
    vec2 z = (vec2(1.0) / vec2((float(side) * 5.0), float(side)));
    ivec2 corner = ((p * (1 << uint(which.z))) + from);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e81 = j;
            j = (_e81 + 1);
        }
        loop_init = false;
        int _e51 = j;
        if ((_e51 < i_end3_)) {
        } else {
            break;
        }
        {
            i = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e78 = i;
                    i = (_e78 + 1);
                }
                loop_init_1 = false;
                int _e55 = i;
                if ((_e55 < i_end3_)) {
                } else {
                    break;
                }
                {
                    int _e57 = i;
                    int _e58 = j;
                    vec2 u = ((vec2(vec2((corner + (ivec2(_e57, _e58) * 2)))) + vec2(1.0)) * z);
                    vec4 _e69 = a_1;
                    vec4 _e71 = textureLod(first, vec2(u), 0.0);
                    a_1 = (_e69 + _e71);
                    vec4 _e73 = b_1;
                    vec4 _e75 = textureLod(second, vec2(u), 0.0);
                    b_1 = (_e73 + _e75);
                }
            }
        }
    }
    vec4 _e83 = a_1;
    vec4 _e88 = b_1;
    return Two((_e83 / vec4(float((i_end3_ * i_end3_)))), (_e88 / vec4(float((i_end3_ * i_end3_)))));
}

void main() {
    vec4 at_5 = gl_FragCoord;
    ivec4 _e3 = u0;
    Two _e11 = mean(0, _e3, ivec2(ivec2(at_5.xy)), tex0, tex1);
    _fs2p_location0 = _e11.a;
    _fs2p_location1 = _e11.b;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
};

struct Two {
    float4 a [[color(0)]];
    float4 b [[color(1)]];
};

vertex Corner vs_main(uint i_in [[vertex_id]]) {
    int i = int(i_in);
    return Corner{float4(float((i << 1) & 2) * 2.0f - 1.0f, float(i & 2) * 2.0f - 1.0f, 0.0f, 1.0f)};
}

inline __attribute__((always_inline)) float2 times_i(float2 v) {
    return float2(-v.y, v.x);
}

inline __attribute__((always_inline)) float4 turned(float4 v, float2 w) {
    return float4(v.x * w.x - v.y * w.y, v.x * w.y + v.y * w.x, v.z * w.x - v.w * w.y, v.z * w.y + v.w * w.x);
}

inline __attribute__((always_inline)) Two mean(int band, int4 which, int2 p, texture2d<float> first, texture2d<float> second, sampler smooth_first, sampler smooth_second) {
    int side = int2(int(first.get_width()), int(first.get_height())).y;
    int2 from = int2(band * side, 0);
    if (which.z == 0) {
        return Two{first.read(uint2(p + from)), second.read(uint2(p + from))};
    }
    int k = (1 << which.z) >> 1;
    float2 z = 1.0f / float2(float(side) * 5.0f, float(side));
    int2 corner = p * (1 << which.z) + from;
    float4 a = float4(0.0f);
    float4 b = float4(0.0f);
    for (int j = 0, j_end2 = k; j < j_end2; j++) {
        for (int i = 0, i_end3 = k; i < i_end3; i++) {
            float2 u = (float2(float2(corner + int2(i, j) * 2)) + 1.0f) * z;
            a = a + first.sample(smooth_first, u, level(0.0f));
            b = b + second.sample(smooth_second, u, level(0.0f));
        }
    }
    return Two{a / float(k * k), b / float(k * k)};
}

fragment Two fs_main(float4 at [[position]], constant int4& which [[buffer(1)]], texture2d<float> first [[texture(0)]], texture2d<float> second [[texture(1)]], sampler smooth_first [[sampler(0)]], sampler smooth_second [[sampler(1)]]) {
    return mean(0, which, int2(int2(at.xy)), first, second, smooth_first, smooth_second);
}
)");

} // namespace shrink

} // namespace nemi::render::sea_transform
