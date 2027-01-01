// Made by tools/fledge/shaders.py from macro_history.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::macro_history {

namespace store {

inline constexpr const char* kVertex = R"(
struct S2_Corner {
    vec4 position;
    vec2 at;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    S2_Corner _tmp_return = S2_Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.at;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct S2_Corner {
    vec4 position;
    vec2 at;
};
struct Now {
    vec4 owner;
    vec2 at;
    vec2 pixel;
    float depth;
    bool direct;
};
struct Rows {
    vec4 at[NEMI_MACRO_ROWS];
};
layout(std140) uniform U0 { Rows u0; };

uniform highp sampler2D tex3;

uniform highp sampler2D tex5;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

bool sound(float depth) {
    return ((depth >= 0.0) && (depth < 1.0));
}

bool whole(float x_1) {
    return (floor(x_1) == x_1);
}

uint depth_bits(float d) {
    return floatBitsToUint(((d == 0.0) ? 0.0 : d));
}

vec4 packed_(vec4 r) {
    bool local_20 = false;
    bool local_21 = false;
    bool local_22 = false;
    float tag = 0.0;
    bool _e2 = sound(r.x);
    if (!(!(_e2))) {
        if ((((r.y >= 1.0) && (r.y <= 32.0)) && (r.z == 0.0))) {
            bool _e21 = whole(r.y);
            local_21 = _e21;
        } else {
            local_21 = false;
        }
        bool _e23 = local_21;
        if (_e23) {
            local_22 = ((((r.w == 1.0) || (r.w == 2.0)) || (r.w == 3.0)) || (r.w == 4.0));
        } else {
            local_22 = false;
        }
        bool _e42 = local_22;
        local_20 = !(_e42);
    } else {
        local_20 = true;
    }
    bool _e45 = local_20;
    if (_e45) {
        return vec4(0.0);
    }
    uint _e49 = depth_bits(r.x);
    tag = (((r.y * 2.0) + r.w) - 1.0);
    if ((r.w == 4.0)) {
        tag = (192.0 + r.y);
    } else {
        if ((r.w == 3.0)) {
            tag = (128.0 + r.y);
        }
    }
    float _e81 = tag;
    return vec4(float((_e49 & 2047u)), float(((_e49 >> 11u) & 2047u)), float((_e49 >> 22u)), _e81);
}

vec2 turned(vec2 at_2, float flip) {
    return vec2(at_2.x, ((flip > 0.5) ? (1.0 - at_2.y) : at_2.y));
}

bool small_jitter(vec2 phase, vec2 texel) {
    return ((((abs(phase.x) + abs(phase.y)) > 0.0) && (abs(phase.x) < (0.499 * texel.x))) && (abs(phase.y) < (0.499 * texel.y)));
}

ivec2 stored_at(vec2 pixel, vec2 texel_1, float flip_1) {
    return ivec2(int(pixel.x), int(((flip_1 > 0.5) ? ((floor(((1.0 / texel_1.y) + 0.5)) - 1.0) - pixel.y) : pixel.y)));
}

bool same_depth(float a, float b) {
    bool local_23 = false;
    bool _e2 = sound(a);
    if (!(!(_e2))) {
        bool _e7 = sound(b);
        local_23 = !(_e7);
    } else {
        local_23 = true;
    }
    bool _e10 = local_23;
    if (_e10) {
        return false;
    }
    uint _e12 = depth_bits(a);
    uint _e13 = depth_bits(b);
    return ((max(_e12, _e13) - min(_e12, _e13)) <= 2u);
}

bool has_owner(vec4 r_1, float depth_1) {
    bool local_24 = false;
    bool local_25 = false;
    bool local_26 = false;
    bool _e3 = same_depth(r_1.x, depth_1);
    if (_e3) {
        local_24 = ((((r_1.w == 1.0) || (r_1.w == 2.0)) || (r_1.w == 3.0)) || (r_1.w == 4.0));
    } else {
        local_24 = false;
    }
    bool _e22 = local_24;
    if (((((_e22 && (r_1.y >= 0.0)) && (r_1.y <= 65535.0)) && (r_1.z >= 0.0)) && (r_1.z <= 65535.0))) {
        bool _e42 = whole(r_1.y);
        local_25 = _e42;
    } else {
        local_25 = false;
    }
    bool _e44 = local_25;
    if (_e44) {
        bool _e48 = whole(r_1.z);
        local_26 = _e48;
    } else {
        local_26 = false;
    }
    bool _e50 = local_26;
    return (_e50 && ((r_1.y + r_1.z) > 0.0));
}

vec4 no_owner() {
    return vec4(1.0, 0.0, 0.0, 0.0);
}

vec4 unpacked(vec4 p) {
    bool local_27 = false;
    bool local_28 = false;
    bool local_29 = false;
    bool local_30 = false;
    bool local_31 = false;
    if (((((((((p.x >= 0.0) && (p.x <= 2047.0)) && (p.y >= 0.0)) && (p.y <= 2047.0)) && (p.z >= 0.0)) && (p.z <= 1023.0)) && (p.w >= 2.0)) && (p.w <= 224.0))) {
        local_27 = (((p.w <= 65.0) || ((p.w >= 129.0) && (p.w <= 160.0))) || (p.w >= 193.0));
    } else {
        local_27 = false;
    }
    bool known = local_27;
    if (!(!(known))) {
        bool _e56 = whole(p.x);
        local_28 = !(_e56);
    } else {
        local_28 = true;
    }
    bool _e59 = local_28;
    if (!(_e59)) {
        bool _e64 = whole(p.y);
        local_29 = !(_e64);
    } else {
        local_29 = true;
    }
    bool _e67 = local_29;
    if (!(_e67)) {
        bool _e72 = whole(p.z);
        local_30 = !(_e72);
    } else {
        local_30 = true;
    }
    bool _e75 = local_30;
    if (!(_e75)) {
        bool _e80 = whole(p.w);
        local_31 = !(_e80);
    } else {
        local_31 = true;
    }
    bool _e83 = local_31;
    if (_e83) {
        vec4 _e84 = no_owner();
        return _e84;
    }
    float d_7 = uintBitsToFloat(((uint(p.x) | (uint(p.y) << 11u)) | (uint(p.z) << 22u)));
    uint tag_1 = uint(p.w);
    bool _e100 = sound(d_7);
    if (!(_e100)) {
        vec4 _e102 = no_owner();
        return _e102;
    }
    if ((tag_1 >= 193u)) {
        return vec4(d_7, float((tag_1 - 192u)), 0.0, 4.0);
    }
    if ((tag_1 >= 129u)) {
        return vec4(d_7, float((tag_1 - 128u)), 0.0, 3.0);
    }
    return vec4(d_7, float((tag_1 >> 1u)), 0.0, float((1u + (tag_1 & 1u))));
}

Now now_of(vec2 s, vec4 px, vec4 input_px, vec4 jitter, highp sampler2D depths, highp sampler2D owners) {
    vec2 at_3 = vec2(0.0);
    float depth_2 = 0.0;
    bool direct = false;
    vec4 owner = vec4(0.0);
    bool local_32 = false;
    bool local_33 = false;
    bool good = false;
    int i_3 = 0;
    vec4 other = vec4(0.0);
    bool local_34 = false;
    at_3 = clamp((s + jitter.xy), (px.xy * 0.5), (vec2(1.0) - (px.xy * 0.5)));
    vec2 _e21 = at_3;
    vec2 _e23 = turned(_e21, px.z);
    vec4 _e25 = textureLod(depths, vec2(_e23), 0.0);
    depth_2 = _e25.x;
    vec2 _e28 = at_3;
    vec2 pixel_4 = floor((_e28 / input_px.xy));
    vec2 steady = floor((s / px.xy));
    if (((((((px.w > 0.5) && (input_px.w < 0.5)) && (px.x == input_px.x)) && (px.y == input_px.y)) && (pixel_4.x == steady.x)) && (pixel_4.y == steady.y))) {
        bool _e67 = small_jitter(jitter.xy, input_px.xy);
        local_32 = _e67;
    } else {
        local_32 = false;
    }
    bool _e69 = local_32;
    if (_e69) {
        vec2 centre_1 = ((pixel_4 + vec2(0.5)) * input_px.xy);
        ivec2 _e77 = stored_at(pixel_4, input_px.xy, px.z);
        vec4 there_1 = texelFetch(owners, _e77, 0);
        vec2 _e81 = turned(centre_1, px.z);
        vec4 _e83 = textureLod(depths, vec2(_e81), 0.0);
        float depth_there = _e83.x;
        if ((there_1.w == 4.0)) {
            bool _e90 = has_owner(there_1, depth_there);
            local_33 = _e90;
        } else {
            local_33 = false;
        }
        bool _e92 = local_33;
        if (_e92) {
            direct = true;
            at_3 = centre_1;
            depth_2 = depth_there;
            owner = there_1;
        }
    }
    bool _e94 = direct;
    if (!(_e94)) {
        vec2 _e96 = at_3;
        vec2 _e98 = turned(_e96, px.z);
        vec4 _e100 = textureLod(owners, vec2(_e98), 0.0);
        owner = _e100;
        if ((input_px.w > 0.5)) {
            vec4 _e104 = owner;
            vec4 _e105 = unpacked(_e104);
            owner = _e105;
        }
    }
    vec4 _e106 = owner;
    float _e107 = depth_2;
    bool _e108 = has_owner(_e106, _e107);
    float _e110 = owner.w;
    bool _e113 = direct;
    good = (_e108 && ((_e110 != 4.0) || _e113));
    bool _e117 = good;
    bool _e118 = direct;
    if ((_e117 && !(_e118))) {
        vec2 _e121 = at_3;
        vec2 place = ((_e121 / input_px.xy) - vec2(0.5));
        vec2 base_2 = floor(place);
        vec2 part_1 = fract(place);
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e205 = i_3;
                i_3 = (_e205 + 1);
            }
            loop_init = false;
            int _e132 = i_3;
            if ((_e132 < 4)) {
            } else {
                break;
            }
            {
                int _e134 = i_3;
                int _e138 = i_3;
                vec2 corner_var_2 = vec2(float((_e134 - 2 * (_e134 / 2))), float((_e138 / 2)));
                vec2 weight_1 = mix((vec2(1.0) - part_1), part_1, corner_var_2);
                if (((weight_1.x * weight_1.y) <= 1e-5)) {
                    continue;
                }
                vec2 _e169 = turned(clamp((((base_2 + corner_var_2) + vec2(0.5)) * input_px.xy), (input_px.xy * 0.5), (vec2(1.0) - (input_px.xy * 0.5))), px.z);
                vec4 _e171 = textureLod(owners, vec2(_e169), 0.0);
                other = _e171;
                if ((input_px.w > 0.5)) {
                    vec4 _e176 = other;
                    vec4 _e177 = unpacked(_e176);
                    other = _e177;
                }
                vec4 a_3_ = other;
                vec4 b_4_ = owner;
                vec4 _e180 = other;
                vec4 _e182 = textureLod(depths, vec2(_e169), 0.0);
                bool _e184 = has_owner(_e180, _e182.x);
                if (!(!(_e184))) {
                    local_34 = !((((a_3_.y == b_4_.y) && (a_3_.z == b_4_.z)) && (a_3_.w == b_4_.w)));
                } else {
                    local_34 = true;
                }
                bool _e202 = local_34;
                if (_e202) {
                    good = false;
                }
            }
        }
    }
    bool _e207 = good;
    if (_e207) {
        float _e209 = depth_2;
        owner.x = _e209;
    } else {
        vec4 _e210 = no_owner();
        owner = _e210;
    }
    vec4 _e211 = owner;
    vec2 _e212 = at_3;
    float _e213 = depth_2;
    bool _e214 = direct;
    return Now(_e211, _e212, pixel_4, _e213, _e214);
}

void main() {
    S2_Corner corner_var = S2_Corner(gl_FragCoord, _vs2fs_location0);
    vec4 _e5 = u0.at[0];
    vec4 _e9 = u0.at[12];
    vec4 _e13 = u0.at[11];
    Now _e18 = now_of(corner_var.at, _e5, _e9, _e13, tex3, tex5);
    vec4 _e20 = packed_(_e18.owner);
    _fs2p_location0 = _e20;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#pragma clang fp reassociate(off) contract(off)
#define sqrt(x) metal::precise::sqrt(x)

struct S2_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct Now {
    float4 owner;
    float2 at;
    float2 pixel;
    float depth;
    bool direct;
};

struct Rows {
    float4 at[NEMI_MACRO_ROWS];
};

struct Face {
    float4 origin;
    float4 u;
    float4 v;
    float4 n;
    float2 metric;
    float2 a;
    float2 b;
    float2 c;
    float3 n0;
    float3 n1;
    float3 n2;
};

struct Question {
    float4 chart;
    float4 toward;
    float3 base;
    float3 world_toward;
    float reserve;
    bool good;
};

struct Place {
    float3 position;
    float2 uv;
    float cosine;
    float reserve;
    float far;
    int face;
};

struct Inverse {
    float4 a;
    float4 b;
    float4 c;
    float4 d;
};

struct View {
    float4 p0;
    float4 p1;
    float4 p2;
    float4 p3;
    Inverse back;
    float4 ray;
};

struct Ray {
    float4 middle;
    float3 toward;
    bool good;
};

struct S1_Hit {
    float4 hit;
    float4 normal;
};

inline __attribute__((always_inline)) S2_Corner corner(float2 at) {
    return S2_Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

struct screen_vertex_in {
    float2 at [[attribute(0)]];
};

vertex S2_Corner vs_main(screen_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return corner(at);
}

inline __attribute__((always_inline)) bool sound(float depth) {
    return (depth >= 0.0f) && (depth < 1.0f);
}

inline __attribute__((always_inline)) bool whole(float x) {
    return floor(x) == x;
}

inline __attribute__((always_inline)) uint depth_bits(float d) {
    return as_type<uint>(select(d, 0.0f, d == 0.0f));
}

inline __attribute__((always_inline)) float4 packed(float4 r) {
    if ((!sound(r.x)) || (!(((((r.y >= 1.0f) && (r.y <= 32.0f)) && (r.z == 0.0f)) && whole(r.y)) && ((((r.w == 1.0f) || (r.w == 2.0f)) || (r.w == 3.0f)) || (r.w == 4.0f))))) {
        return float4(0.0f);
    }
    uint bits = depth_bits(r.x);
    float tag = r.y * 2.0f + r.w - 1.0f;
    if (r.w == 4.0f) {
        tag = 192.0f + r.y;
    } else if (r.w == 3.0f) {
        tag = 128.0f + r.y;
    }
    return float4(float(bits & 2047u), float((bits >> 11) & 2047u), float(bits >> 22), tag);
}

inline __attribute__((always_inline)) float2 turned(float2 at, float flip) {
    return float2(at.x, select(at.y, 1.0f - at.y, flip > 0.5f));
}

inline __attribute__((always_inline)) bool small_jitter(float2 phase, float2 texel) {
    return ((abs(phase.x) + abs(phase.y) > 0.0f) && (abs(phase.x) < 0.499f * texel.x)) && (abs(phase.y) < 0.499f * texel.y);
}

inline __attribute__((always_inline)) int2 stored_at(float2 pixel, float2 texel, float flip) {
    return int2(int(pixel.x), int(select(pixel.y, floor(1.0f / texel.y + 0.5f) - 1.0f - pixel.y, flip > 0.5f)));
}

inline __attribute__((always_inline)) bool same_depth(float a, float b) {
    if ((!sound(a)) || (!sound(b))) {
        return false;
    }
    uint x = depth_bits(a);
    uint y = depth_bits(b);
    return (max(x, y) - min(x, y)) <= 2u;
}

inline __attribute__((always_inline)) bool has_owner(float4 r, float depth) {
    return (((((((same_depth(r.x, depth) && ((((r.w == 1.0f) || (r.w == 2.0f)) || (r.w == 3.0f)) || (r.w == 4.0f))) && (r.y >= 0.0f)) && (r.y <= 65535.0f)) && (r.z >= 0.0f)) && (r.z <= 65535.0f)) && whole(r.y)) && whole(r.z)) && (r.y + r.z > 0.0f);
}

inline __attribute__((always_inline)) float4 no_owner() {
    return float4(1.0f, 0.0f, 0.0f, 0.0f);
}

inline __attribute__((always_inline)) float4 unpacked(float4 p) {
    bool known = ((((((((p.x >= 0.0f) && (p.x <= 2047.0f)) && (p.y >= 0.0f)) && (p.y <= 2047.0f)) && (p.z >= 0.0f)) && (p.z <= 1023.0f)) && (p.w >= 2.0f)) && (p.w <= 224.0f)) && (((p.w <= 65.0f) || ((p.w >= 129.0f) && (p.w <= 160.0f))) || (p.w >= 193.0f));
    if (((((!known) || (!whole(p.x))) || (!whole(p.y))) || (!whole(p.z))) || (!whole(p.w))) {
        return no_owner();
    }
    float d = as_type<float>((uint(p.x) | (uint(p.y) << 11)) | (uint(p.z) << 22));
    uint tag = uint(p.w);
    if (!sound(d)) {
        return no_owner();
    }
    if (tag >= 193u) {
        return float4(d, float(tag - 192u), 0.0f, 4.0f);
    }
    if (tag >= 129u) {
        return float4(d, float(tag - 128u), 0.0f, 3.0f);
    }
    return float4(d, float(tag >> 1), 0.0f, float(1u + (tag & 1u)));
}

inline __attribute__((always_inline)) bool same_owner(float4 a, float4 b) {
    return ((a.y == b.y) && (a.z == b.z)) && (a.w == b.w);
}

inline __attribute__((always_inline)) Now now_of(float2 s, float4 px, float4 input_px, float4 jitter, texture2d<float> depths, sampler depths_sampler, texture2d<float> owners, sampler owners_sampler) {
    float2 at = clamp(s + jitter.xy, px.xy * 0.5f, float2(1.0f) - px.xy * 0.5f);
    float depth = depths.sample(depths_sampler, turned(at, px.z), level(0.0f)).x;
    float2 pixel = floor(at / input_px.xy);
    float2 steady = floor(s / px.xy);
    bool direct = false;
    float4 owner = float4(0.0f);
    if (((((((px.w > 0.5f) && (input_px.w < 0.5f)) && (px.x == input_px.x)) && (px.y == input_px.y)) && (pixel.x == steady.x)) && (pixel.y == steady.y)) && small_jitter(jitter.xy, input_px.xy)) {
        float2 centre = (pixel + float2(0.5f)) * input_px.xy;
        float4 there = owners.read(uint2(stored_at(pixel, input_px.xy, px.z)));
        float depth_there = depths.sample(depths_sampler, turned(centre, px.z), level(0.0f)).x;
        if ((there.w == 4.0f) && has_owner(there, depth_there)) {
            direct = true;
            at = centre;
            depth = depth_there;
            owner = there;
        }
    }
    if (!direct) {
        owner = owners.sample(owners_sampler, turned(at, px.z), level(0.0f));
        if (input_px.w > 0.5f) {
            owner = unpacked(owner);
        }
    }
    bool good = has_owner(owner, depth) && ((owner.w != 4.0f) || direct);
    if (good && (!direct)) {
        float2 place = at / input_px.xy - float2(0.5f);
        float2 base = floor(place);
        float2 part = fract(place);
        for (int i = 0, i_end1 = 4; i < i_end1; i++) {
            float2 corner_var = float2(float(i % 2), float(i / 2));
            float2 weight = mix(float2(1.0f) - part, part, corner_var);
            if (weight.x * weight.y <= 1e-5f) {
                continue;
            }
            float2 tap = turned(clamp((base + corner_var + float2(0.5f)) * input_px.xy, input_px.xy * 0.5f, float2(1.0f) - input_px.xy * 0.5f), px.z);
            float4 other = owners.sample(owners_sampler, tap, level(0.0f));
            if (input_px.w > 0.5f) {
                other = unpacked(other);
            }
            if ((!has_owner(other, depths.sample(depths_sampler, tap, level(0.0f)).x)) || (!same_owner(other, owner))) {
                good = false;
            }
        }
    }
    if (good) {
        owner.x = depth;
    } else {
        owner = no_owner();
    }
    return Now{owner, at, pixel, depth, direct};
}

fragment float4 fs_main(S2_Corner corner_var [[stage_in]], constant Rows& u [[buffer(1)]], texture2d<float> depths [[texture(3)]], sampler depths_sampler [[sampler(3)]], texture2d<float> owners [[texture(5)]], sampler owners_sampler [[sampler(5)]]) {
    return packed(now_of(corner_var.at, u.at[0], u.at[12], u.at[11], depths, depths_sampler, owners, owners_sampler).owner);
}

inline __attribute__((always_inline)) bool finite(float x) {
    return abs(x) <= 3.4028235e38f;
}

inline __attribute__((always_inline)) Question no_question() {
    return Question{float4(0.0f), float4(0.0f), float3(0.0f), float3(0.0f), 0.0f, false};
}

inline __attribute__((always_inline)) bool has_neighbours(float2 pixel, float2 texel) {
    float2 size_ = floor(float2(1.0f) / texel + 0.5f);
    return (((pixel.x >= 1.0f) && (pixel.y >= 1.0f)) && (pixel.x + 1.0f < size_.x)) && (pixel.y + 1.0f < size_.y);
}

inline __attribute__((always_inline)) Place no_place(int face) {
    return Place{float3(0.0f), float2(0.0f), 0.0f, 0.0f, 0.0f, face};
}

inline __attribute__((always_inline)) bool finite3(float3 v) {
    return (finite(v.x) && finite(v.y)) && finite(v.z);
}

inline __attribute__((always_inline)) float3 ratio3(float3 a, float b) {
    return metal::precise::divide(a, float3(b));
}

inline __attribute__((always_inline)) float largest(float3 v) {
    return max(abs(v.x), max(abs(v.y), abs(v.z)));
}

inline __attribute__((always_inline)) float4 world_at(float2 uv, float depth, float zero_to_one, Inverse m) {
    float4 none = float4(0.0f, 0.0f, 0.0f, -1.0f);
    float3 clip = float3(uv * 2.0f - float2(1.0f), select(depth * 2.0f - 1.0f, depth, zero_to_one > 0.5f));
    float4 q = m.a * clip.x + m.b * clip.y + m.c * clip.z + m.d;
    if (!(((q.w > 1e-6f) && finite(q.w)) && finite3(q.xyz))) {
        return none;
    }
    float3 position = ratio3(q.xyz, q.w);
    float4 terms = abs(m.a * clip.x) + abs(m.b * clip.y) + abs(m.c * clip.z) + abs(m.d);
    float den = q.w - 1e-6f * terms.w;
    if (!(den > 1e-6f)) {
        return none;
    }
    float reserve = 2e-6f * (max(terms.x, max(terms.y, terms.z)) + largest(position) * terms.w) / den;
    if (!((reserve >= 0.0f) && finite(reserve))) {
        return none;
    }
    return float4(position, reserve);
}

inline __attribute__((always_inline)) float ratio(float a, float b) {
    return metal::precise::divide(a, float(b));
}

inline __attribute__((always_inline)) Ray ray_through(View v, float2 uv, float zero_to_one) {
    float4 middle = world_at(uv, 0.5f, zero_to_one, v.back);
    if (!(middle.w >= 0.0f)) {
        return Ray{middle, float3(0.0f), false};
    }
    if (v.ray.w >= 0.5f) {
        return Ray{middle, v.ray.xyz, true};
    }
    float3 d = v.ray.xyz - middle.xyz;
    float far = length(d);
    if (!((far > 1e-6f) && finite(far))) {
        return Ray{middle, float3(0.0f), false};
    }
    return Ray{middle, d * ratio(1.0f, far), true};
}

inline __attribute__((always_inline)) float eye_length(View v) {
    return select(length(v.ray.xyz), 0.0f, v.ray.w > 0.5f);
}

static __attribute__((noinline)) float near_plane(float4 header, float4 cone, View v, Ray ray) {
    float len = length(ray.toward);
    float steep = dot(ray.toward, cone.xyz) - len * cone.w - 1e-5f;
    float m = length(ray.middle.xyz);
    float eye = eye_length(v);
    float o = header.z;
    if (!((((((((((len >= 0.999f) && (len <= 1.001f)) && (steep >= 0.5f)) && (m <= 1.0f)) && (eye <= 1.0f)) && (o >= 0.0f)) && (o <= 1.001f)) && (header.w >= 0.0f)) && finite(header.w)) && (cone.w >= 0.0f))) {
        return -1.0f;
    }
    float far = m + 2.01f * (m + o) + 1e-6f;
    float reserve = (4.0f * ray.middle.w + 2e-6f * (m + far + o + eye)) / steep;
    float slack = 1.6e-5f * (0.001f + m + far + o + eye + header.w);
    if (!(((reserve >= 0.0f) && (slack >= 0.0f)) && (reserve + slack + 1e-7f < 5e-5f))) {
        return -1.0f;
    }
    return slack;
}

inline __attribute__((always_inline)) Place on_plane(View v, Ray ray, Face f, float cosine) {
    float3 position = ray.middle.xyz - ray.toward * (dot(ray.middle.xyz - f.origin.xyz, f.n.xyz) / cosine);
    float3 offset = position - f.origin.xyz;
    return Place{position, float2(f.u.w, f.v.w) + float2(dot(offset, f.u.xyz), dot(offset, f.v.xyz)) / f.metric, cosine, 4.0f * ray.middle.w + 2e-6f * (length(ray.middle.xyz) + length(position) + length(f.origin.xyz) + eye_length(v)), select(length(v.ray.xyz - position), 1000000.0f, v.ray.w > 0.5f), -1};
}

inline __attribute__((always_inline)) bool finite2(float2 v) {
    return finite(v.x) && finite(v.y);
}

inline __attribute__((always_inline)) float side(float2 a, float2 b, float2 p) {
    float2 d = b - a;
    float2 q = p - a;
    return d.x * q.y - d.y * q.x;
}

inline __attribute__((always_inline)) bool inside(Face f, float2 a, float2 b, float2 c, float2 uv, float margin) {
    float2 o = float2(f.u.w, f.v.w);
    float2 ma = (a - o) * f.metric;
    float2 mb = (b - o) * f.metric;
    float2 mc = (c - o) * f.metric;
)"
R"(    float2 p = (uv - o) * f.metric;
    float area = side(ma, mb, mc);
    if (!(finite(area) && (area != 0.0f))) {
        return false;
    }
    float turn = select(-1.0f, 1.0f, area > 0.0f);
    float la = length(mb - ma);
    float lb = length(mc - mb);
    float lc = length(ma - mc);
    return (((((la > 0.0f) && (lb > 0.0f)) && (lc > 0.0f)) && (turn * side(ma, mb, p) > margin * la)) && (turn * side(mb, mc, p) > margin * lb)) && (turn * side(mc, ma, p) > margin * lc);
}

inline __attribute__((always_inline)) bool is_flat(Face f, float2 uv) {
    float area = side(f.a, f.b, f.c);
    if (!(finite(area) && (abs(area) > 1e-8f))) {
        return false;
    }
    float wa = side(f.b, f.c, uv) / area;
    float wb = side(f.c, f.a, uv) / area;
    float wc = 1.0f - wa - wb;
    if (!((((((wa >= 0.0f) && (wb >= 0.0f)) && (wc >= 0.0f)) && (wa <= 1.0f)) && (wb <= 1.0f)) && (wc <= 1.0f))) {
        return false;
    }
    float3 n = f.n0 * wa + f.n1 * wb + f.n2 * wc;
    float len = length(n);
    return ((len > 1e-6f) && finite(len)) && (dot(f.n.xyz, n / len) >= 0.995f);
}

inline __attribute__((always_inline)) bool seen_at(float4 there, float2 uv, float2 texel) {
    float2 error = abs(there.xy - uv) / texel;
    return ((there.w == 1.0f) && (error.x <= 0.002f)) && (error.y <= 0.002f);
}

inline __attribute__((always_inline)) float4 projected(View v, float3 p, float zero_to_one) {
    float4 none = float4(0.0f, 0.0f, 1.0f, 0.0f);
    float4 clip = v.p0 * p.x + v.p1 * p.y + v.p2 * p.z + v.p3;
    if (!(((clip.w > 1e-6f) && finite(clip.w)) && finite3(clip.xyz))) {
        return none;
    }
    float2 uv = clip.xy / clip.w * 0.5f + 0.5f;
    float z = ratio(clip.z, clip.w);
    float depth = select(z * 0.5f + 0.5f, z, zero_to_one > 0.5f);
    if (!(finite2(uv) && sound(depth))) {
        return none;
    }
    return float4(uv, depth, 1.0f);
}

static __attribute__((noinline)) Place meet(View v, Ray ray, Face f, int number, Place found, float2 uv, float2 texel, float zero_to_one, float limit, float slack) {
    float cosine = dot(ray.toward, f.n.xyz);
    if (!(abs(cosine) > 1e-5f)) {
        return no_place(-2);
    }
    Place p = on_plane(v, ray, f, cosine);
    float reserve = p.reserve / min(1.0f, abs(cosine));
    if ((((!finite3(p.position)) || (!finite2(p.uv))) || (!finite(reserve))) || (!(reserve >= 0.0f))) {
        return no_place(-2);
    }
#if defined(NEMI_MACRO_PAGED)
    {
        if (!(reserve + slack + 1e-7f < 5e-5f)) {
            return no_place(-2);
        }
    }
#endif
    float margin = reserve + 1e-7f;
    if (!inside(f, f.a, f.b, f.c, p.uv, -margin)) {
        return found;
    }
    if ((((found.face >= 0) || (!((reserve < limit * 0.25f) && (cosine >= 0.8f)))) || (!inside(f, f.a, f.b, f.c, p.uv, margin))) || (!is_flat(f, p.uv))) {
        return no_place(-2);
    }
    if ((!seen_at(projected(v, p.position, zero_to_one), uv, texel)) || (!((p.far > 0.0f) && finite(p.far)))) {
        return no_place(-2);
    }
    p.face = number;
    return p;
}

inline __attribute__((always_inline)) float4 relief_size(int rl_size_of) {
    /*relief_size*/
}

inline __attribute__((always_inline)) bool good_ray(float4 q, float4 d, int graph) {
    float4 size_ = relief_size(graph);
    float norm = dot(d.xyz, d.xyz);
    return (((((((finite2(q.xy) && finite2(q.zw)) && (q.z >= 0.0f)) && (q.w > 0.0f)) && finite(norm)) && (abs(norm - 1.0f) <= 0.001f)) && (d.w == 0.0f)) && (abs(q.x) * size_.z < 65536.0f)) && (abs(q.y) * size_.w < 65536.0f);
}

inline __attribute__((always_inline)) float4 relief_limits(int rl_limits_of) {
    /*relief_limits*/
}

inline __attribute__((always_inline)) float footprint_of(float4 q, float4 d, float far, int graph) {
    float4 size_ = relief_size(graph);
    return max(q.z, max(abs(q.x) * size_.x + abs(d.x) * far, abs(q.y) * size_.y + abs(d.y) * far) * 2.3841858e-7f);
}

inline __attribute__((always_inline)) float shows(float fp, float cosine, int graph) {
    if (!((fp >= 0.0f) && (fp <= 3.4028235e38f))) {
        return 0.0f;
    }
    float4 limits = relief_limits(graph);
    float part = 1.0f;
    if (limits.w < 0.5f) {
        if (limits.z <= 0.0f) {
            return 0.0f;
        }
        if (fp > 0.0f) {
            part = smoothstep(1.0f, 3.0f, limits.z / fp);
        }
    }
    return smoothstep(0.6f, 0.8f, cosine) * part;
}

inline __attribute__((always_inline)) bool fine_enough(float4 q, float4 d, int graph) {
    if (d.z < 0.8f) {
        return false;
    }
    float4 limits = relief_limits(graph);
    float fp = footprint_of(q, d, min(limits.x / d.z, q.w), graph);
    return ((finite(fp) && (limits.y > 0.0f)) && (fp <= limits.y)) && (shows(fp, d.z, graph) == 1.0f);
}

inline __attribute__((always_inline)) Question asked(Face f, Place p, float3 toward, float wide, float reserve, float extra, int graph) {
    float4 chart = float4(p.uv, wide, p.far);
    float4 way = float4(dot(toward, f.u.xyz), dot(toward, f.v.xyz), dot(toward, f.n.xyz), 0.0f);
    bool good = good_ray(chart, way, graph) && fine_enough(chart, way, graph);
#if defined(NEMI_MACRO_FACES)
    {
        chart = float4(p.uv, wide + 2.0f * extra, p.far);
        good = (good && good_ray(chart, way, graph)) && fine_enough(chart, way, graph);
    }
#endif
    return Question{chart, way, p.position, toward, reserve, good};
}

static __attribute__((noinline)) Question chart_question(View v, Face f, float2 second_a, float2 second_b, float2 second_c, float2 pixel, float2 texel, float zero_to_one, float limit, int graph) {
    if (!has_neighbours(pixel, texel)) {
        return no_question();
    }
    float4 taps[9];
    for (int i_3 = 0; i_3 < 9; i_3++) { taps[i_3] = float4(0.0f); }
    Place centre = no_place(-2);
    float3 toward = float3(0.0f);
    bool in_first = f.origin.w >= 1.0f;
    bool in_second = f.origin.w == 2.0f;
    for (int i = 0, i_end4 = 9; i < i_end4; i++) {
        float2 uv = (pixel + float2(float(i % 3) - 0.5f, float(i / 3) - 0.5f)) * texel;
        Ray ray = ray_through(v, uv, zero_to_one);
        if (!ray.good) {
            return no_question();
        }
        float cosine = dot(ray.toward, f.n.xyz);
        if (!(cosine >= 0.8f)) {
            return no_question();
        }
        Place p = on_plane(v, ray, f, cosine);
        if (((!finite3(p.position)) || (!finite2(p.uv))) || (!((((p.far > 0.0f) && finite(p.far)) && (p.reserve >= 0.0f)) && (p.reserve < limit * 0.25f)))) {
            return no_question();
        }
        if (!seen_at(projected(v, p.position, zero_to_one), uv, texel)) {
            return no_question();
        }
        taps[i] = float4(p.position, p.reserve);
        if (i == 4) {
            centre = p;
            toward = ray.toward;
        }
        if (in_first) {
            in_first = inside(f, f.a, f.b, f.c, p.uv, p.reserve + 1e-7f);
        }
        if (in_second) {
            in_second = inside(f, second_a, second_b, second_c, p.uv, p.reserve + 1e-7f);
        }
    }
    if ((!in_first) && (!in_second)) {
        return no_question();
    }
    float wide = 0.0f;
    for (int i = 0, i_end5 = 9; i < i_end5; i++) {
        if ((i % 3) < 2) {
            wide = max(wide, length(taps[i].xyz - taps[i + 1].xyz) + taps[i].w + taps[i + 1].w);
        }
        if (i < 6) {
            wide = max(wide, length(taps[i].xyz - taps[i + 3].xyz) + taps[i].w + taps[i + 3].w);
        }
    }
    return asked(f, centre, toward, wide, centre.reserve, 0.0f, graph);
}

inline __attribute__((always_inline)) S1_Hit missed(float status, int steps) {
    return S1_Hit{float4(0.0f, status, float(steps), 0.0f), float4(0.0f, 0.0f, 1.0f, 0.0f)};
}

inline __attribute__((always_inline)) float morph_fract(float x) {
    return x - floor(x);
}

inline __attribute__((always_inline)) uint morph_mixed(uint a) {
    uint x = a;
    x = (x ^ (x >> 16)) * 2146121005u;
    x = (x ^ (x >> 15)) * 2221713035u;
    return x ^ (x >> 16);
}

inline __attribute__((always_inline)) int morph_wrapped(int x, int n) {
    return ((x % n) + n) % n;
}

inline __attribute__((always_inline)) float morph_random(int x, int y, int period_u, int period_v, uint seed, uint channel) {
    uint h = morph_mixed(((seed ^ morph_mixed(uint(morph_wrapped(x, period_u)))) ^ morph_mixed(uint(morph_wrapped(y, period_v)) ^ 2839729435u)) ^ morph_mixed(channel));
    return float(h >> 8) * (1.0f / 16777215.0f);
}

inline __attribute__((always_inline)) float morph_field(float2 uv, int kind, int period_u, int period_v, float width, float jitter, float density, uint seed, bool along_u, float fade) {
    float x = morph_fract(uv.x) * float(period_u);
    float y = morph_fract(uv.y) * float(period_v);
    if (fade <= 0.0f) {
        return 0.0f;
    }
    int ix = int(floor(x));
    int iy = int(floor(y));
    float fx = x - float(ix);
    float fy = y - float(iy);
    float mask = 0.0f;
    if (((kind == 1) || (kind == 3)) || (kind == 7)) {
        float along = select(y, x, along_u);
        float across = select(x, y, along_u);
        int row = int(floor(across));
        for (int k = (-1), k_end6 = 2; k < k_end6; k++) {
            int r = row + k;
            int a = select(r, 0, along_u);
            int b = select(0, r, along_u);
            if ((density < 1.0f) && (morph_random(a, b, period_u, period_v, seed, 0u) >= density)) {
                continue;
            }
            float center = float(r) + 0.5f + (morph_random(a, b, period_u, period_v, seed, 1u) - 0.5f) * jitter * 0.5f;
            float wave = abs(morph_fract(along) - 0.5f) * 2.0f;
            float shift = 0.0f;
            if (kind == 3) {
                shift = 0.35f * wave;
            }
            if (kind == 1) {
                shift = 0.12f * jitter * wave;
            }
            float ridge = 1.0f - smoothstep(0.0f, width, abs(across - center - shift));
            if (kind == 3) {
                ridge = max(ridge, (1.0f - smoothstep(0.0f, width * 0.65f, abs(across - center + shift))) * 0.75f);
            }
            if (kind == 7) {
                int part = int(floor(along));
                float long_ = 0.24f + 0.24f * morph_random(select(r, part, along_u), select(part, r, along_u), period_u, period_v, seed, 2u);
                ridge *= 1.0f - smoothstep(long_ * 0.65f, long_, abs(morph_fract(along) - 0.5f));
            }
            mask = max(mask, ridge);
        }
    } else {
        float first = 10.0f;
        float second = 10.0f;
        int reach = select(1, 0, ((kind != 2) && (kind != 4)) && (width + jitter * 0.25f < 0.5f));
        for (int dy = (-reach), dy_end7 = (reach + 1); dy < dy_end7; dy++) {
            for (int dx = (-reach), dx_end8 = (reach + 1); dx < dx_end8; dx++) {
                int a = ix + dx;
                int b = iy + dy;
                float cx = float(dx) + 0.5f + (morph_random(a, b, period_u, period_v, seed, 1u) - 0.5f) * jitter * 0.5f - fx;
                float cy = float(dy) + 0.5f + (morph_random(a, b, period_u, period_v, seed, 2u) - 0.5f) * jitter * 0.5f - fy;
                float d = sqrt(cx * cx + cy * cy);
                if (d < first) {
                    second = first;
                    first = d;
                } else {
                    second = min(second, d);
                }
                if ((kind == 2) || (kind == 4)) {
                    continue;
                }
                if ((density < 1.0f) && (morph_random(a, b, period_u, period_v, seed, 0u) >= density)) {
                    continue;
                }
                float radius = width * (0.6f + 0.4f * morph_random(a, b, period_u, period_v, seed, 3u));
                float q = d / radius;
                float shape = sqrt(max(0.0f, 1.0f - q * q));
                if (kind == 6) {
                    shape = max(0.0f, 1.0f - (abs(cx) + abs(cy)) / radius);
                }
                if (kind == 5) {
                    shape = max(0.0f, 1.0f - q * q);
                }
)"
R"(                mask = max(mask, shape * (0.55f + 0.45f * morph_random(a, b, period_u, period_v, seed, 4u)));
            }
        }
        if ((kind == 2) || (kind == 4)) {
            float inside_var = smoothstep(0.0f, width, max(0.0f, second - first));
            mask = select(1.0f - inside_var, inside_var, kind == 2) * density;
        }
    }
    return clamp(mask * fade, 0.0f, 1.0f);
}

inline __attribute__((always_inline)) float2 relief_morph(float2 uv, float2 radius, float footprint, int kind, int period_u, int period_v, float width, float jitter, float density, uint seed, bool along_u, float feature) {
    float fade = 1.0f;
    if (footprint > 0.0f) {
        fade = smoothstep(1.0f, 3.0f, feature / footprint);
    }
    float v = morph_field(uv, kind, period_u, period_v, width, jitter, density, seed, along_u, fade);
    float dx = abs(radius.x) * float(period_u);
    float dy = abs(radius.y) * float(period_v);
    float d = sqrt(dx * dx + dy * dy);
    float r = 0.6f * width;
    float e = 5.0f * d / width + 20.0f * d;
    if (kind == 0) {
        float squared = min(1.0f, 2.0f * d / r);
        e = sqrt(squared);
        if (v > 0.0f) {
            e = min(e, squared * fade / v);
        }
    } else {
        if (kind == 5) {
            e = 2.0f * d / r;
        } else if (kind == 6) {
            e = 1.414214f * d / r;
        } else if ((kind == 2) || (kind == 4)) {
            e = 3.0f * d / width;
        }
    }
    return float2(v, min(1.0f, e) * fade);
}

inline __attribute__((always_inline)) float2 relief(float2 rl_uv, float2 rl_radius, float rl_footprint, int rl_graph) {
    /*relief*/ // relief_morph
}

inline __attribute__((always_inline)) float height(float2 uv, float fp, int graph) {
    return (2.0f * relief(uv, float2(0.0f), fp, graph).x - 1.0f) * relief_limits(graph).x;
}

inline __attribute__((always_inline)) float above(float2 base, float2 velocity, float t, float z, float fp, int graph) {
    return height(base + velocity * t, fp, graph) - t * z;
}

inline __attribute__((always_inline)) S1_Hit contact(float2 base, float2 velocity, float z, float fp, float max_ray, float t, float status, int steps, float span, int graph) {
    if (!((t > 0.0f) && (t < max_ray))) {
        return missed(3.0f, steps);
    }
    float finest = relief_limits(graph).y;
    float2 uv = base + velocity * t;
    float step_ = max(finest * 0.01f, min(fp * 0.25f, finest * 0.25f));
    float2 d = float2(step_) / relief_size(graph).xy;
    float hx = (height(uv + float2(d.x, 0.0f), fp, graph) - height(uv - float2(d.x, 0.0f), fp, graph)) / (2.0f * step_);
    float hy = (height(uv + float2(0.0f, d.y), fp, graph) - height(uv - float2(0.0f, d.y), fp, graph)) / (2.0f * step_);
    float3 n = normalize(float3(-hx, -hy, 1.0f));
    if (!finite3(n)) {
        return missed(3.0f, steps);
    }
    return S1_Hit{float4(t, status, float(steps), abs(above(base, velocity, t, z, fp, graph))), float4(n, span)};
}

static __attribute__((noinline)) S1_Hit trace(float4 q, float4 d, int graph) {
    float4 limits = relief_limits(graph);
    float4 size_ = relief_size(graph);
    float norm = dot(d.xyz, d.xyz);
    if (((((((!finite2(q.xy)) || (!finite2(q.zw))) || (q.z < 0.0f)) || (q.w <= 0.0f)) || (!finite(norm))) || (abs(norm - 1.0f) > 0.001f)) || (d.w != 0.0f)) {
        return missed(0.0f, 0);
    }
    if ((abs(q.x) * size_.z >= 65536.0f) || (abs(q.y) * size_.w >= 65536.0f)) {
        return missed(0.0f, 0);
    }
    if (d.z < 0.6f) {
        return missed(1.0f, 0);
    }
    float bound = limits.x;
    float near = max(1e-12f, bound * 0.0005f);
    float far = min(bound / d.z, q.w);
    if (!(far > near)) {
        return missed(1.0f, 0);
    }
    float2 velocity = d.xy / size_.xy;
    if ((abs(velocity.x) * far * size_.z >= 4096.0f) || (abs(velocity.y) * far * size_.w >= 4096.0f)) {
        return missed(3.0f, 0);
    }
    float2 base = float2(morph_fract(q.x), morph_fract(q.y));
    float fp = footprint_of(q, d, far, graph);
    float2 stack[24];
    for (int i_9 = 0; i_9 < 24; i_9++) { stack[i_9] = float2(0.0f); }
    stack[0] = float2(near, far);
    int top = 1;
    int steps = 0;
    while ((top != 0) && (steps < 128)) {
        top -= 1;
        steps += 1;
        float2 part = stack[top];
        float span = part.y - part.x;
        float mid = part.x + 0.5f * span;
        float2 f = relief(base + velocity * mid, abs(velocity) * span * 0.5f, fp, graph);
        float upper = (2.0f * min(1.0f, f.x + f.y) - 1.0f) * bound;
        float lower = (2.0f * max(0.0f, f.x - f.y) - 1.0f) * bound;
        float rounding = bound * 1e-5f;
        if ((upper + rounding < part.x * d.z) || (lower - rounding > part.y * d.z)) {
            continue;
        }
        if (span <= near) {
            float a = above(base, velocity, part.x, d.z, fp, graph);
            float b = above(base, velocity, part.y, d.z, fp, graph);
            if (((a >= 0.0f) && (b <= 0.0f)) || ((a <= 0.0f) && (b >= 0.0f))) {
                float t = part.y;
                if (a != b) {
                    t = part.x + span * clamp(a / (a - b), 0.0f, 1.0f);
                }
                return contact(base, velocity, d.z, fp, q.w, t, 2.0f, steps, span, graph);
            }
            float m = above(base, velocity, mid, d.z, fp, graph);
            float best = part.y;
            float e = abs(b);
            if (abs(m) < e) {
                best = mid;
                e = abs(m);
            }
            if (abs(a) < e) {
                best = part.x;
                e = abs(a);
            }
            if (e <= near * d.z) {
                return contact(base, velocity, d.z, fp, q.w, best, 4.0f, steps, span, graph);
            }
            return missed(3.0f, steps);
        }
        if (((top + 2 > 24) || (mid == part.x)) || (mid == part.y)) {
            return missed(3.0f, steps);
        }
        stack[top] = float2(part.x, mid);
        stack[top + 1] = float2(mid, part.y);
        top += 2;
    }
    return missed(select(1.0f, 3.0f, top != 0), steps);
}

)");

} // namespace store

namespace resolve {

inline constexpr const char* kVertex = R"(
struct S2_Corner {
    vec4 position;
    vec2 at;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    S2_Corner _tmp_return = S2_Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.at;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct S2_Corner {
    vec4 position;
    vec2 at;
};
struct Now {
    vec4 owner;
    vec2 at;
    vec2 pixel;
    float depth;
    bool direct;
};
struct Rows {
    vec4 at[NEMI_MACRO_ROWS];
};
struct Face {
    vec4 origin;
    vec4 u;
    vec4 v;
    vec4 n;
    vec2 metric;
    vec2 a;
    vec2 b;
    vec2 c;
    vec3 n0_;
    vec3 n1_;
    vec3 n2_;
};
struct Question {
    vec4 chart;
    vec4 toward;
    vec3 base;
    vec3 world_toward;
    float reserve;
    bool good;
};
struct Place {
    vec3 position;
    vec2 uv;
    float cosine;
    float reserve;
    float far;
    int face;
};
struct Inverse {
    vec4 a;
    vec4 b;
    vec4 c;
    vec4 d;
};
struct View {
    vec4 p0_;
    vec4 p1_;
    vec4 p2_;
    vec4 p3_;
    Inverse back;
    vec4 ray;
};
struct Ray {
    vec4 middle;
    vec3 toward;
    bool good;
};
struct S1_Hit {
    vec4 hit;
    vec4 normal;
};
struct S1_Pair {
    S1_Hit now;
    S1_Hit before;
    vec4 same;
};
layout(std140) uniform U0 { Rows u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex3;

uniform highp sampler2D tex4;

uniform highp sampler2D tex5;

uniform highp sampler2D tex6;

#if (defined(NEMI_MACRO_FACES)) && (defined(NEMI_MACRO_PAGED)) && (defined(NEMI_MACRO_PAIR))
uniform highp sampler2D tex7;
#endif

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

bool sound(float depth) {
    return ((depth >= 0.0) && (depth < 1.0));
}

bool whole(float x_1) {
    return (floor(x_1) == x_1);
}

uint depth_bits(float d) {
    return floatBitsToUint(((d == 0.0) ? 0.0 : d));
}

vec2 turned(vec2 at_2, float flip) {
    return vec2(at_2.x, ((flip > 0.5) ? (1.0 - at_2.y) : at_2.y));
}

bool small_jitter(vec2 phase, vec2 texel) {
    return ((((abs(phase.x) + abs(phase.y)) > 0.0) && (abs(phase.x) < (0.499 * texel.x))) && (abs(phase.y) < (0.499 * texel.y)));
}

ivec2 stored_at(vec2 pixel, vec2 texel_1, float flip_1) {
    return ivec2(int(pixel.x), int(((flip_1 > 0.5) ? ((floor(((1.0 / texel_1.y) + 0.5)) - 1.0) - pixel.y) : pixel.y)));
}

bool same_depth(float a, float b) {
    bool local_23 = false;
    bool _e2 = sound(a);
    if (!(!(_e2))) {
        bool _e7 = sound(b);
        local_23 = !(_e7);
    } else {
        local_23 = true;
    }
    bool _e10 = local_23;
    if (_e10) {
        return false;
    }
    uint _e12 = depth_bits(a);
    uint _e13 = depth_bits(b);
    return ((max(_e12, _e13) - min(_e12, _e13)) <= 2u);
}

bool has_owner(vec4 r_1, float depth_1) {
    bool local_24 = false;
    bool local_25 = false;
    bool local_26 = false;
    bool _e3 = same_depth(r_1.x, depth_1);
    if (_e3) {
        local_24 = ((((r_1.w == 1.0) || (r_1.w == 2.0)) || (r_1.w == 3.0)) || (r_1.w == 4.0));
    } else {
        local_24 = false;
    }
    bool _e22 = local_24;
    if (((((_e22 && (r_1.y >= 0.0)) && (r_1.y <= 65535.0)) && (r_1.z >= 0.0)) && (r_1.z <= 65535.0))) {
        bool _e42 = whole(r_1.y);
        local_25 = _e42;
    } else {
        local_25 = false;
    }
    bool _e44 = local_25;
    if (_e44) {
        bool _e48 = whole(r_1.z);
        local_26 = _e48;
    } else {
        local_26 = false;
    }
    bool _e50 = local_26;
    return (_e50 && ((r_1.y + r_1.z) > 0.0));
}

vec4 no_owner() {
    return vec4(1.0, 0.0, 0.0, 0.0);
}

vec4 unpacked(vec4 p) {
    bool local_27 = false;
    bool local_28 = false;
    bool local_29 = false;
    bool local_30 = false;
    bool local_31 = false;
    if (((((((((p.x >= 0.0) && (p.x <= 2047.0)) && (p.y >= 0.0)) && (p.y <= 2047.0)) && (p.z >= 0.0)) && (p.z <= 1023.0)) && (p.w >= 2.0)) && (p.w <= 224.0))) {
        local_27 = (((p.w <= 65.0) || ((p.w >= 129.0) && (p.w <= 160.0))) || (p.w >= 193.0));
    } else {
        local_27 = false;
    }
    bool known = local_27;
    if (!(!(known))) {
        bool _e56 = whole(p.x);
        local_28 = !(_e56);
    } else {
        local_28 = true;
    }
    bool _e59 = local_28;
    if (!(_e59)) {
        bool _e64 = whole(p.y);
        local_29 = !(_e64);
    } else {
        local_29 = true;
    }
    bool _e67 = local_29;
    if (!(_e67)) {
        bool _e72 = whole(p.z);
        local_30 = !(_e72);
    } else {
        local_30 = true;
    }
    bool _e75 = local_30;
    if (!(_e75)) {
        bool _e80 = whole(p.w);
        local_31 = !(_e80);
    } else {
        local_31 = true;
    }
    bool _e83 = local_31;
    if (_e83) {
        vec4 _e84 = no_owner();
        return _e84;
    }
    float d_7 = uintBitsToFloat(((uint(p.x) | (uint(p.y) << 11u)) | (uint(p.z) << 22u)));
    uint tag_1 = uint(p.w);
    bool _e100 = sound(d_7);
    if (!(_e100)) {
        vec4 _e102 = no_owner();
        return _e102;
    }
    if ((tag_1 >= 193u)) {
        return vec4(d_7, float((tag_1 - 192u)), 0.0, 4.0);
    }
    if ((tag_1 >= 129u)) {
        return vec4(d_7, float((tag_1 - 128u)), 0.0, 3.0);
    }
    return vec4(d_7, float((tag_1 >> 1u)), 0.0, float((1u + (tag_1 & 1u))));
}

Now now_of(vec2 s, vec4 px, vec4 input_px, vec4 jitter, highp sampler2D depths, highp sampler2D owners) {
    vec2 at_3 = vec2(0.0);
    float depth_2 = 0.0;
    bool direct = false;
    vec4 owner = vec4(0.0);
    bool local_32 = false;
    bool local_33 = false;
    bool good = false;
    int i_3 = 0;
    vec4 other = vec4(0.0);
    bool local_34 = false;
    at_3 = clamp((s + jitter.xy), (px.xy * 0.5), (vec2(1.0) - (px.xy * 0.5)));
    vec2 _e21 = at_3;
    vec2 _e23 = turned(_e21, px.z);
    vec4 _e25 = textureLod(depths, vec2(_e23), 0.0);
    depth_2 = _e25.x;
    vec2 _e28 = at_3;
    vec2 pixel_4 = floor((_e28 / input_px.xy));
    vec2 steady = floor((s / px.xy));
    if (((((((px.w > 0.5) && (input_px.w < 0.5)) && (px.x == input_px.x)) && (px.y == input_px.y)) && (pixel_4.x == steady.x)) && (pixel_4.y == steady.y))) {
        bool _e67 = small_jitter(jitter.xy, input_px.xy);
        local_32 = _e67;
    } else {
        local_32 = false;
    }
    bool _e69 = local_32;
    if (_e69) {
        vec2 centre_1 = ((pixel_4 + vec2(0.5)) * input_px.xy);
        ivec2 _e77 = stored_at(pixel_4, input_px.xy, px.z);
        vec4 there_1 = texelFetch(owners, _e77, 0);
        vec2 _e81 = turned(centre_1, px.z);
        vec4 _e83 = textureLod(depths, vec2(_e81), 0.0);
        float depth_there = _e83.x;
        if ((there_1.w == 4.0)) {
            bool _e90 = has_owner(there_1, depth_there);
            local_33 = _e90;
        } else {
            local_33 = false;
        }
        bool _e92 = local_33;
        if (_e92) {
            direct = true;
            at_3 = centre_1;
            depth_2 = depth_there;
            owner = there_1;
        }
    }
    bool _e94 = direct;
    if (!(_e94)) {
        vec2 _e96 = at_3;
        vec2 _e98 = turned(_e96, px.z);
        vec4 _e100 = textureLod(owners, vec2(_e98), 0.0);
        owner = _e100;
        if ((input_px.w > 0.5)) {
            vec4 _e104 = owner;
            vec4 _e105 = unpacked(_e104);
            owner = _e105;
        }
    }
    vec4 _e106 = owner;
    float _e107 = depth_2;
    bool _e108 = has_owner(_e106, _e107);
    float _e110 = owner.w;
    bool _e113 = direct;
    good = (_e108 && ((_e110 != 4.0) || _e113));
    bool _e117 = good;
    bool _e118 = direct;
    if ((_e117 && !(_e118))) {
        vec2 _e121 = at_3;
        vec2 place = ((_e121 / input_px.xy) - vec2(0.5));
        vec2 base_2 = floor(place);
        vec2 part_1 = fract(place);
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e205 = i_3;
                i_3 = (_e205 + 1);
            }
            loop_init = false;
            int _e132 = i_3;
            if ((_e132 < 4)) {
            } else {
                break;
            }
            {
                int _e134 = i_3;
                int _e138 = i_3;
                vec2 corner_var_2 = vec2(float((_e134 - 2 * (_e134 / 2))), float((_e138 / 2)));
                vec2 weight_1 = mix((vec2(1.0) - part_1), part_1, corner_var_2);
                if (((weight_1.x * weight_1.y) <= 1e-5)) {
                    continue;
                }
                vec2 _e169 = turned(clamp((((base_2 + corner_var_2) + vec2(0.5)) * input_px.xy), (input_px.xy * 0.5), (vec2(1.0) - (input_px.xy * 0.5))), px.z);
                vec4 _e171 = textureLod(owners, vec2(_e169), 0.0);
                other = _e171;
                if ((input_px.w > 0.5)) {
                    vec4 _e176 = other;
                    vec4 _e177 = unpacked(_e176);
                    other = _e177;
                }
                vec4 a_3_ = other;
                vec4 b_4_ = owner;
                vec4 _e180 = other;
                vec4 _e182 = textureLod(depths, vec2(_e169), 0.0);
                bool _e184 = has_owner(_e180, _e182.x);
                if (!(!(_e184))) {
                    local_34 = !((((a_3_.y == b_4_.y) && (a_3_.z == b_4_.z)) && (a_3_.w == b_4_.w)));
                } else {
                    local_34 = true;
                }
                bool _e202 = local_34;
                if (_e202) {
                    good = false;
                }
            }
        }
    }
    bool _e207 = good;
    if (_e207) {
        float _e209 = depth_2;
        owner.x = _e209;
    } else {
        vec4 _e210 = no_owner();
        owner = _e210;
    }
    vec4 _e211 = owner;
    vec2 _e212 = at_3;
    float _e213 = depth_2;
    bool _e214 = direct;
    return Now(_e211, _e212, pixel_4, _e213, _e214);
}

float luma(vec3 c) {
    return dot(c, vec3(0.2126, 0.7152, 0.0722));
}

vec3 compressed(vec3 light) {
    vec3 c_3 = max(light, vec3(0.0));
    float _e4 = luma(c_3);
    return (c_3 / vec3((1.0 + _e4)));
}

vec3 expanded(vec3 c_1) {
    float _e1 = luma(c_1);
    return (c_1 / vec3(max((1.0 - _e1), 0.0001)));
}

bool finite(float x_2) {
    return (abs(x_2) <= 3.4028235e38);
}

#if defined(NEMI_MACRO_PAIR)
Face face_of(vec4 origin, vec4 u, vec4 v, vec4 n, vec4 metric, vec4 c0_, vec4 c1_, vec3 n0_, vec3 n1_, vec3 n2_) {
    return Face(origin, u, v, n, metric.xy, c0_.xy, c0_.zw, c1_.xy, n0_, n1_, n2_);
}
#endif

#if defined(NEMI_MACRO_PAIR)
Question no_question() {
    return Question(vec4(0.0), vec4(0.0), vec3(0.0), vec3(0.0), 0.0, false);
}
#endif

#if (defined(NEMI_MACRO_FACES)) && (defined(NEMI_MACRO_PAGED)) && (defined(NEMI_MACRO_PAIR))
vec4 from_page(highp sampler2D page, int i_4) {
    vec4 _e8 = texelFetch(page, ivec2((i_4 - 64 * (i_4 / 64)), (i_4 / 64)), 0);
    return _e8;
}
#endif

#if defined(NEMI_MACRO_PAIR)
bool has_neighbours(vec2 pixel_1, vec2 texel_2) {
    vec2 size = floor(((vec2(1.0) / texel_2) + vec2(0.5)));
    return ((((pixel_1.x >= 1.0) && (pixel_1.y >= 1.0)) && ((pixel_1.x + 1.0) < size.x)) && ((pixel_1.y + 1.0) < size.y));
}
#endif

#if defined(NEMI_MACRO_PAIR)
Place no_place(int face_1) {
    return Place(vec3(0.0), vec2(0.0), 0.0, 0.0, 0.0, face_1);
}
#endif

bool finite3_(vec3 v_1) {
    bool local_35 = false;
    bool local_36 = false;
    bool _e2 = finite(v_1.x);
    if (_e2) {
        bool _e6 = finite(v_1.y);
        local_35 = _e6;
    } else {
        local_35 = false;
    }
    bool _e8 = local_35;
    if (_e8) {
        bool _e12 = finite(v_1.z);
        local_36 = _e12;
    } else {
        local_36 = false;
    }
    bool _e14 = local_36;
    return _e14;
}

float largest(vec3 v_2) {
    return max(abs(v_2.x), max(abs(v_2.y), abs(v_2.z)));
}

vec4 world_at(vec2 uv, float depth_3, float zero_to_one, Inverse m) {
    bool local_37 = false;
    bool local_38 = false;
    bool local_39 = false;
    vec4 none = vec4(0.0, 0.0, 0.0, -1.0);
    vec3 clip = vec3(((uv * 2.0) - vec2(1.0)), ((zero_to_one > 0.5) ? depth_3 : ((depth_3 * 2.0) - 1.0)));
    vec4 q_5 = ((((m.a * clip.x) + (m.b * clip.y)) + (m.c * clip.z)) + m.d);
    if ((q_5.w > 1e-6)) {
        bool _e41 = finite(q_5.w);
        local_37 = _e41;
    } else {
        local_37 = false;
    }
    bool _e43 = local_37;
    if (_e43) {
        bool _e47 = finite3_(q_5.xyz);
        local_38 = _e47;
)"
R"(    } else {
        local_38 = false;
    }
    bool _e49 = local_38;
    if (!(_e49)) {
        return none;
    }
    vec3 a_5_ = q_5.xyz;
    float b_6_ = q_5.w;
    vec3 position = (a_5_ / vec3(b_6_));
    vec4 terms = (((abs((m.a * clip.x)) + abs((m.b * clip.y))) + abs((m.c * clip.z))) + abs(m.d));
    float den = (q_5.w - (1e-6 * terms.w));
    if (!((den > 1e-6))) {
        return none;
    }
    float _e85 = largest(position);
    float reserve_2 = ((2e-6 * (max(terms.x, max(terms.y, terms.z)) + (_e85 * terms.w))) / den);
    if ((reserve_2 >= 0.0)) {
        bool _e96 = finite(reserve_2);
        local_39 = _e96;
    } else {
        local_39 = false;
    }
    bool _e98 = local_39;
    if (!(_e98)) {
        return none;
    }
    return vec4(position, reserve_2);
}

#if defined(NEMI_MACRO_PAIR)
float ratio(float a_1, float b_1) {
    return (a_1 / b_1);
}
#endif

#if defined(NEMI_MACRO_PAIR)
Ray ray_through(View v_3, vec2 uv_1, float zero_to_one_1) {
    bool local_40 = false;
    vec4 _e5 = world_at(uv_1, 0.5, zero_to_one_1, v_3.back);
    if (!((_e5.w >= 0.0))) {
        return Ray(_e5, vec3(0.0), false);
    }
    if ((v_3.ray.w >= 0.5)) {
        return Ray(_e5, v_3.ray.xyz, true);
    }
    vec3 d_8 = (v_3.ray.xyz - _e5.xyz);
    float far_1 = length(d_8);
    if ((far_1 > 1e-6)) {
        bool _e31 = finite(far_1);
        local_40 = _e31;
    } else {
        local_40 = false;
    }
    bool _e33 = local_40;
    if (!(_e33)) {
        return Ray(_e5, vec3(0.0), false);
    }
    float _e40 = ratio(1.0, far_1);
    return Ray(_e5, (d_8 * _e40), true);
}
#endif

#if defined(NEMI_MACRO_PAIR)
float eye_length(View v_4) {
    return ((v_4.ray.w > 0.5) ? 0.0 : length(v_4.ray.xyz));
}
#endif

#if (defined(NEMI_MACRO_FACES)) && (defined(NEMI_MACRO_PAGED)) && (defined(NEMI_MACRO_PAIR))
float near_plane(vec4 header_1, vec4 cone_1, View v_5, Ray ray) {
    bool local_41 = false;
    float len = length(ray.toward);
    float steep = ((dot(ray.toward, cone_1.xyz) - (len * cone_1.w)) - 1e-5);
    float m_2 = length(ray.middle.xyz);
    float _e17 = eye_length(v_5);
    float o = header_1.z;
    if (((((((((len >= 0.999) && (len <= 1.001)) && (steep >= 0.5)) && (m_2 <= 1.0)) && (_e17 <= 1.0)) && (o >= 0.0)) && (o <= 1.001)) && (header_1.w >= 0.0))) {
        bool _e46 = finite(header_1.w);
        local_41 = _e46;
    } else {
        local_41 = false;
    }
    bool _e48 = local_41;
    if (!((_e48 && (cone_1.w >= 0.0)))) {
        return -1.0;
    }
    float far_2 = ((m_2 + (2.01 * (m_2 + o))) + 1e-6);
    float reserve_3 = (((4.0 * ray.middle.w) + (2e-6 * (((m_2 + far_2) + o) + _e17))) / steep);
    float slack_1 = (1.6e-5 * (((((0.001 + m_2) + far_2) + o) + _e17) + header_1.w));
    if (!((((reserve_3 >= 0.0) && (slack_1 >= 0.0)) && (((reserve_3 + slack_1) + 1e-7) < 5e-5)))) {
        return -1.0;
    }
    return slack_1;
}
#endif

#if defined(NEMI_MACRO_PAIR)
Place on_plane(View v_6, Ray ray_1, Face f, float cosine) {
    vec3 position_1 = (ray_1.middle.xyz - (ray_1.toward * (dot((ray_1.middle.xyz - f.origin.xyz), f.n.xyz) / cosine)));
    vec3 offset = (position_1 - f.origin.xyz);
    float _e49 = eye_length(v_6);
    return Place(position_1, (vec2(f.u.w, f.v.w) + (vec2(dot(offset, f.u.xyz), dot(offset, f.v.xyz)) / f.metric)), cosine, ((4.0 * ray_1.middle.w) + (2e-6 * (((length(ray_1.middle.xyz) + length(position_1)) + length(f.origin.xyz)) + _e49))), ((v_6.ray.w > 0.5) ? 1000000.0 : length((v_6.ray.xyz - position_1))), -1);
}
#endif

#if defined(NEMI_MACRO_PAIR)
bool finite2_(vec2 v_7) {
    bool local_42 = false;
    bool _e2 = finite(v_7.x);
    if (_e2) {
        bool _e6 = finite(v_7.y);
        local_42 = _e6;
    } else {
        local_42 = false;
    }
    bool _e8 = local_42;
    return _e8;
}
#endif

#if defined(NEMI_MACRO_PAIR)
float side(vec2 a_2, vec2 b_2, vec2 p_1) {
    vec2 d_9 = (b_2 - a_2);
    vec2 q_6 = (p_1 - a_2);
    return ((d_9.x * q_6.y) - (d_9.y * q_6.x));
}
#endif

#if defined(NEMI_MACRO_PAIR)
bool inside(Face f_1, vec2 a_3, vec2 b_3, vec2 c_2, vec2 uv_2, float margin) {
    bool local_43 = false;
    bool local_44 = false;
    bool local_45 = false;
    vec2 o_1 = vec2(f_1.u.w, f_1.v.w);
    vec2 ma = ((a_3 - o_1) * f_1.metric);
    vec2 mb = ((b_3 - o_1) * f_1.metric);
    vec2 mc = ((c_2 - o_1) * f_1.metric);
    vec2 p_5 = ((uv_2 - o_1) * f_1.metric);
    float _e23 = side(ma, mb, mc);
    bool _e24 = finite(_e23);
    if (!((_e24 && (_e23 != 0.0)))) {
        return false;
    }
    float turn = ((_e23 > 0.0) ? 1.0 : -1.0);
    float la = length((mb - ma));
    float lb = length((mc - mb));
    float lc = length((ma - mc));
    if ((((la > 0.0) && (lb > 0.0)) && (lc > 0.0))) {
        float _e51 = side(ma, mb, p_5);
        local_43 = ((turn * _e51) > (margin * la));
    } else {
        local_43 = false;
    }
    bool _e56 = local_43;
    if (_e56) {
        float _e59 = side(mb, mc, p_5);
        local_44 = ((turn * _e59) > (margin * lb));
    } else {
        local_44 = false;
    }
    bool _e64 = local_44;
    if (_e64) {
        float _e67 = side(mc, ma, p_5);
        local_45 = ((turn * _e67) > (margin * lc));
    } else {
        local_45 = false;
    }
    bool _e72 = local_45;
    return _e72;
}
#endif

#if (defined(NEMI_MACRO_FACES)) && (defined(NEMI_MACRO_PAIR))
bool is_flat(Face f_2, vec2 uv_3) {
    bool local_46 = false;
    float _e5 = side(f_2.a, f_2.b, f_2.c);
    bool _e6 = finite(_e5);
    if (!((_e6 && (abs(_e5) > 1e-8)))) {
        return false;
    }
    float _e15 = side(f_2.b, f_2.c, uv_3);
    float wa = (_e15 / _e5);
    float _e19 = side(f_2.c, f_2.a, uv_3);
    float wb = (_e19 / _e5);
    float wc = ((1.0 - wa) - wb);
    if (!(((((((wa >= 0.0) && (wb >= 0.0)) && (wc >= 0.0)) && (wa <= 1.0)) && (wb <= 1.0)) && (wc <= 1.0)))) {
        return false;
    }
    vec3 n_2 = (((f_2.n0_ * wa) + (f_2.n1_ * wb)) + (f_2.n2_ * wc));
    float len_1 = length(n_2);
    if ((len_1 > 1e-6)) {
        bool _e56 = finite(len_1);
        local_46 = _e56;
    } else {
        local_46 = false;
    }
    bool _e58 = local_46;
    return (_e58 && (dot(f_2.n.xyz, (n_2 / vec3(len_1))) >= 0.995));
}
#endif

#if defined(NEMI_MACRO_PAIR)
bool seen_at(vec4 there, vec2 uv_4, vec2 texel_3) {
    vec2 error = (abs((there.xy - uv_4)) / texel_3);
    return (((there.w == 1.0) && (error.x <= 0.002)) && (error.y <= 0.002));
}
#endif

#if defined(NEMI_MACRO_PAIR)
vec4 projected(View v_8, vec3 p_2, float zero_to_one_2) {
    bool local_47 = false;
    bool local_48 = false;
    bool local_49 = false;
    vec4 none_1 = vec4(0.0, 0.0, 1.0, 0.0);
    vec4 clip_1 = ((((v_8.p0_ * p_2.x) + (v_8.p1_ * p_2.y)) + (v_8.p2_ * p_2.z)) + v_8.p3_);
    if ((clip_1.w > 1e-6)) {
        bool _e27 = finite(clip_1.w);
        local_47 = _e27;
    } else {
        local_47 = false;
    }
    bool _e29 = local_47;
    if (_e29) {
        bool _e33 = finite3_(clip_1.xyz);
        local_48 = _e33;
    } else {
        local_48 = false;
    }
    bool _e35 = local_48;
    if (!(_e35)) {
        return none_1;
    }
    vec2 uv_11 = (((clip_1.xy / vec2(clip_1.w)) * 0.5) + vec2(0.5));
    float _e48 = ratio(clip_1.z, clip_1.w);
    float depth_5 = ((zero_to_one_2 > 0.5) ? _e48 : ((_e48 * 0.5) + 0.5));
    bool _e56 = finite2_(uv_11);
    if (_e56) {
        bool _e59 = sound(depth_5);
        local_49 = _e59;
    } else {
        local_49 = false;
    }
    bool _e61 = local_49;
    if (!(_e61)) {
        return none_1;
    }
    return vec4(uv_11, depth_5, 1.0);
}
#endif

#if (defined(NEMI_MACRO_FACES)) && (defined(NEMI_MACRO_PAIR))
Place meet(View v_9, Ray ray_2, Face f_3, int number_1, Place found_1, vec2 uv_5, vec2 texel_4, float zero_to_one_3, float limit_1, float slack) {
    Place p_3 = Place(vec3(0.0), vec2(0.0), 0.0, 0.0, 0.0, 0);
    bool local_50 = false;
    bool local_51 = false;
    bool local_52 = false;
    bool local_53 = false;
    bool local_54 = false;
    bool local_55 = false;
    float cosine_2 = dot(ray_2.toward, f_3.n.xyz);
    if (!((abs(cosine_2) > 1e-5))) {
        Place _e19 = no_place(-2);
        return _e19;
    }
    Place _e20 = on_plane(v_9, ray_2, f_3, cosine_2);
    p_3 = _e20;
    float _e23 = p_3.reserve;
    float reserve_4 = (_e23 / min(1.0, abs(cosine_2)));
    vec3 _e29 = p_3.position;
    bool _e30 = finite3_(_e29);
    if (!(!(_e30))) {
        vec2 _e36 = p_3.uv;
        bool _e37 = finite2_(_e36);
        local_50 = !(_e37);
    } else {
        local_50 = true;
    }
    bool _e40 = local_50;
    if (!(_e40)) {
        bool _e44 = finite(reserve_4);
        local_51 = !(_e44);
    } else {
        local_51 = true;
    }
    bool _e47 = local_51;
    if ((_e47 || !((reserve_4 >= 0.0)))) {
        Place _e53 = no_place(-2);
        return _e53;
    }
#if defined(NEMI_MACRO_PAGED)
    {
        if (!((((reserve_4 + slack) + 1e-7) < 5e-5))) {
            Place _e62 = no_place(-2);
            return _e62;
        }
    }
#endif
    float margin_1 = (reserve_4 + 1e-7);
    vec2 _e69 = p_3.uv;
    bool _e71 = inside(f_3, f_3.a, f_3.b, f_3.c, _e69, -(margin_1));
    if (!(_e71)) {
        return found_1;
    }
    if (!(((found_1.face >= 0) || !(((reserve_4 < (limit_1 * 0.25)) && (cosine_2 >= 0.8)))))) {
        vec2 _e91 = p_3.uv;
        bool _e92 = inside(f_3, f_3.a, f_3.b, f_3.c, _e91, margin_1);
        local_52 = !(_e92);
    } else {
        local_52 = true;
    }
    bool _e95 = local_52;
    if (!(_e95)) {
        vec2 _e100 = p_3.uv;
        bool _e101 = is_flat(f_3, _e100);
        local_53 = !(_e101);
    } else {
        local_53 = true;
    }
    bool _e104 = local_53;
    if (_e104) {
        Place _e106 = no_place(-2);
        return _e106;
    }
    vec3 _e108 = p_3.position;
    vec4 _e109 = projected(v_9, _e108, zero_to_one_3);
    bool _e110 = seen_at(_e109, uv_5, texel_4);
    if (!(!(_e110))) {
        float _e116 = p_3.far;
        if ((_e116 > 0.0)) {
            float _e122 = p_3.far;
            bool _e123 = finite(_e122);
            local_55 = _e123;
        } else {
            local_55 = false;
        }
        bool _e125 = local_55;
        local_54 = !(_e125);
    } else {
        local_54 = true;
    }
    bool _e128 = local_54;
    if (_e128) {
        Place _e130 = no_place(-2);
        return _e130;
    }
    p_3.face = number_1;
    Place _e132 = p_3;
    return _e132;
}
#endif

#if (defined(NEMI_MACRO_FACES)) && (defined(NEMI_MACRO_PAGED)) && (defined(NEMI_MACRO_PAIR))
Face face_in_page(highp sampler2D page_1, int number_2) {
    int i_7 = (2 + (number_2 * 10));
    vec4 _e6 = from_page(page_1, i_7);
    vec4 _e9 = from_page(page_1, (i_7 + 1));
    vec4 _e12 = from_page(page_1, (i_7 + 2));
    vec4 _e15 = from_page(page_1, (i_7 + 3));
    vec4 _e18 = from_page(page_1, (i_7 + 4));
    vec4 _e21 = from_page(page_1, (i_7 + 5));
    vec4 _e24 = from_page(page_1, (i_7 + 6));
    vec4 _e27 = from_page(page_1, (i_7 + 7));
    vec4 _e31 = from_page(page_1, (i_7 + 8));
    vec4 _e35 = from_page(page_1, (i_7 + 9));
    Face _e37 = face_of(_e6, _e9, _e12, _e15, _e18, _e21, _e24, _e27.xyz, _e31.xyz, _e35.xyz);
    return _e37;
}
#endif

#if (defined(NEMI_MACRO_FACES)) && (defined(NEMI_MACRO_PAGED)) && (defined(NEMI_MACRO_PAIR))
Place meet_page(View v_10, Ray ray_3, highp sampler2D page_2, vec4 header_2, vec4 cone_2, vec2 uv_6, vec2 texel_5, float zero_to_one_4, float limit_2) {
    Place found_2 = Place(vec3(0.0), vec2(0.0), 0.0, 0.0, 0.0, 0);
    int node = 0;
    int leaves = 0;
    int visit = 0;
    bool local_56 = false;
    bool local_57 = false;
    bool local_58 = false;
    float _e9 = near_plane(header_2, cone_2, v_10, ray_3);
    if (!((_e9 >= 0.0))) {
        Place _e14 = no_place(-2);
        return _e14;
    }
    int faces = int(header_2.x);
    int nodes = int(header_2.y);
    Place _e20 = no_place(-1);
    found_2 = _e20;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e199 = visit;
            visit = (_e199 + 1);
        }
)"
R"(        loop_init_1 = false;
        int _e29 = visit;
        if ((_e29 < 64)) {
        } else {
            break;
        }
        {
            int _e31 = node;
            if ((_e31 == nodes)) {
                break;
            }
            int _e37 = node;
            vec4 _e41 = from_page(page_2, ((2 + (10 * faces)) + (2 * _e37)));
            int _e46 = node;
            vec4 _e50 = from_page(page_2, ((3 + (10 * faces)) + (2 * _e46)));
            int _e52 = node;
            if (((_e41.w > float(_e52)) && (_e41.w <= float(nodes)))) {
                bool _e62 = whole(_e41.w);
                local_56 = _e62;
            } else {
                local_56 = false;
            }
            bool _e64 = local_56;
            if (((_e64 && (_e50.w >= 0.0)) && (_e50.w <= float(faces)))) {
                bool _e76 = whole(_e50.w);
                local_57 = _e76;
            } else {
                local_57 = false;
            }
            bool _e78 = local_57;
            if (!((((_e78 && (_e41.x <= _e50.x)) && (_e41.y <= _e50.y)) && (_e41.z <= _e50.z)))) {
                Place _e93 = no_place(-2);
                return _e93;
            }
            bool _e95 = finite3_(_e41.xyz);
            if (!(!(_e95))) {
                bool _e101 = finite3_(_e50.xyz);
                local_58 = !(_e101);
            } else {
                local_58 = true;
            }
            bool _e104 = local_58;
            if (_e104) {
                Place _e106 = no_place(-2);
                return _e106;
            }
            int skip = int(_e41.w);
            vec3 low_8_ = _e41.xyz;
            vec3 high_9_ = _e50.xyz;
            vec3 half_size_12_ = ((high_9_ - low_8_) * 0.5);
            vec3 d_13_ = abs(ray_3.toward);
            vec3 s_14_ = abs(cross((((low_8_ + high_9_) * 0.5) - ray_3.middle.xyz), ray_3.toward));
            vec3 r_15_ = vec3(((half_size_12_.y * d_13_.z) + (half_size_12_.z * d_13_.y)), ((half_size_12_.z * d_13_.x) + (half_size_12_.x * d_13_.z)), ((half_size_12_.x * d_13_.y) + (half_size_12_.y * d_13_.x)));
            if ((((s_14_.x > (r_15_.x + _e9)) || (s_14_.y > (r_15_.y + _e9))) || (s_14_.z > (r_15_.z + _e9)))) {
                node = skip;
                continue;
            }
            if ((_e50.w == 0.0)) {
                int _e164 = node;
                if ((skip <= (_e164 + 2))) {
                    Place _e169 = no_place(-2);
                    return _e169;
                }
                int _e170 = node;
                node = (_e170 + 1);
                continue;
            }
            int _e173 = leaves;
            leaves = (_e173 + 1);
            int _e176 = node;
            int _e180 = leaves;
            if (((skip != (_e176 + 1)) || (_e180 > 16))) {
                Place _e185 = no_place(-2);
                return _e185;
            }
            int number_3 = (int(_e50.w) - 1);
            node = skip;
            Face _e190 = face_in_page(page_2, number_3);
            Place _e191 = found_2;
            Place _e192 = meet(v_10, ray_3, _e190, number_3, _e191, uv_6, texel_5, zero_to_one_4, limit_2, _e9);
            found_2 = _e192;
            int _e194 = found_2.face;
            if ((_e194 == -2)) {
                Place _e197 = found_2;
                return _e197;
            }
        }
    }
    int _e201 = node;
    if ((_e201 != nodes)) {
        Place _e204 = no_place(-2);
        return _e204;
    }
    Place _e205 = found_2;
    return _e205;
}
#endif

#if defined(NEMI_MACRO_PAIR)
vec4 relief_size(int rl_size_of) {
    /*relief_size*/
}
#endif

#if defined(NEMI_MACRO_PAIR)
bool good_ray(vec4 q, vec4 d_1, int graph_1) {
    bool local_59 = false;
    bool local_60 = false;
    vec4 _e3 = relief_size(graph_1);
    float norm = dot(d_1.xyz, d_1.xyz);
    bool _e8 = finite2_(q.xy);
    if (_e8) {
        bool _e12 = finite2_(q.zw);
        local_59 = _e12;
    } else {
        local_59 = false;
    }
    bool _e14 = local_59;
    if (((_e14 && (q.z >= 0.0)) && (q.w > 0.0))) {
        bool _e25 = finite(norm);
        local_60 = _e25;
    } else {
        local_60 = false;
    }
    bool _e27 = local_60;
    return ((((_e27 && (abs((norm - 1.0)) <= 0.001)) && (d_1.w == 0.0)) && ((abs(q.x) * _e3.z) < 65536.0)) && ((abs(q.y) * _e3.w) < 65536.0));
}
#endif

#if defined(NEMI_MACRO_PAIR)
vec4 relief_limits(int rl_limits_of) {
    /*relief_limits*/
}
#endif

#if defined(NEMI_MACRO_PAIR)
float footprint_of(vec4 q_1, vec4 d_2, float far, int graph_2) {
    vec4 _e4 = relief_size(graph_2);
    return max(q_1.z, (max(((abs(q_1.x) * _e4.x) + (abs(d_2.x) * far)), ((abs(q_1.y) * _e4.y) + (abs(d_2.y) * far))) * 2.3841858e-7));
}
#endif

#if defined(NEMI_MACRO_PAIR)
float shows(float fp, float cosine_1, int graph_3) {
    float part = 1.0;
    if (!(((fp >= 0.0) && (fp <= 3.4028235e38)))) {
        return 0.0;
    }
    vec4 _e10 = relief_limits(graph_3);
    if ((_e10.w < 0.5)) {
        if ((_e10.z <= 0.0)) {
            return 0.0;
        }
        if ((fp > 0.0)) {
            part = smoothstep(1.0, 3.0, (_e10.z / fp));
        }
    }
    float _e30 = part;
    return (smoothstep(0.6, 0.8, cosine_1) * _e30);
}
#endif

#if defined(NEMI_MACRO_PAIR)
bool fine_enough(vec4 q_2, vec4 d_3, int graph_4) {
    bool local_61 = false;
    if ((d_3.z < 0.8)) {
        return false;
    }
    vec4 _e7 = relief_limits(graph_4);
    float _e13 = footprint_of(q_2, d_3, min((_e7.x / d_3.z), q_2.w), graph_4);
    bool _e14 = finite(_e13);
    if (((_e14 && (_e7.y > 0.0)) && (_e13 <= _e7.y))) {
        float _e25 = shows(_e13, d_3.z, graph_4);
        local_61 = (_e25 == 1.0);
    } else {
        local_61 = false;
    }
    bool _e29 = local_61;
    return _e29;
}
#endif

#if defined(NEMI_MACRO_PAIR)
Question asked(Face f_4, Place p_4, vec3 toward_1, float wide_1, float reserve_1, float extra, int graph_5) {
    vec4 chart = vec4(0.0);
    bool local_62 = false;
    bool good_1 = false;
    bool local_63 = false;
    bool local_64 = false;
    chart = vec4(p_4.uv, wide_1, p_4.far);
    vec4 way = vec4(dot(toward_1, f_4.u.xyz), dot(toward_1, f_4.v.xyz), dot(toward_1, f_4.n.xyz), 0.0);
    vec4 _e22 = chart;
    bool _e23 = good_ray(_e22, way, graph_5);
    if (_e23) {
        vec4 _e26 = chart;
        bool _e27 = fine_enough(_e26, way, graph_5);
        local_62 = _e27;
    } else {
        local_62 = false;
    }
    bool _e29 = local_62;
    good_1 = _e29;
#if defined(NEMI_MACRO_FACES)
    {
        chart = vec4(p_4.uv, (wide_1 + (2.0 * extra)), p_4.far);
        bool _e38 = good_1;
        if (_e38) {
            vec4 _e41 = chart;
            bool _e42 = good_ray(_e41, way, graph_5);
            local_63 = _e42;
        } else {
            local_63 = false;
        }
        bool _e44 = local_63;
        if (_e44) {
            vec4 _e47 = chart;
            bool _e48 = fine_enough(_e47, way, graph_5);
            local_64 = _e48;
        } else {
            local_64 = false;
        }
        bool _e50 = local_64;
        good_1 = _e50;
    }
#endif
    vec4 _e51 = chart;
    bool _e53 = good_1;
    return Question(_e51, way, p_4.position, toward_1, reserve_1, _e53);
}
#endif

#if (!defined(NEMI_MACRO_FACES)) && (defined(NEMI_MACRO_PAIR))
Question chart_question(View v_11, Face f_5, vec2 second_a, vec2 second_b, vec2 second_c, vec2 pixel_2, vec2 texel_6, float zero_to_one_5, float limit_3, int graph_6) {
    vec4 taps_1[9] = vec4[9](vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
    Place centre = Place(vec3(0.0), vec2(0.0), 0.0, 0.0, 0.0, 0);
    vec3 toward_2 = vec3(0.0);
    bool in_first = false;
    bool in_second = false;
    int i_5 = 0;
    bool local_65 = false;
    bool local_66 = false;
    bool local_67 = false;
    float wide_2 = 0.0;
    int i_6 = 0;
    bool _e10 = has_neighbours(pixel_2, texel_6);
    if (!(_e10)) {
        Question _e12 = no_question();
        return _e12;
    }
    Place _e34 = no_place(-2);
    centre = _e34;
    in_first = (f_5.origin.w >= 1.0);
    in_second = (f_5.origin.w == 2.0);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e148 = i_5;
            i_5 = (_e148 + 1);
        }
        loop_init_2 = false;
        int _e52 = i_5;
        if ((_e52 < 9)) {
        } else {
            break;
        }
        {
            int _e54 = i_5;
            int _e60 = i_5;
            vec2 uv_12 = ((pixel_2 + vec2((float((_e54 - 3 * (_e54 / 3))) - 0.5), (float((_e60 / 3)) - 0.5))) * texel_6);
            Ray _e69 = ray_through(v_11, uv_12, zero_to_one_5);
            if (!(_e69.good)) {
                Question _e72 = no_question();
                return _e72;
            }
            float cosine_3 = dot(_e69.toward, f_5.n.xyz);
            if (!((cosine_3 >= 0.8))) {
                Question _e80 = no_question();
                return _e80;
            }
            Place _e81 = on_plane(v_11, _e69, f_5, cosine_3);
            bool _e83 = finite3_(_e81.position);
            if (!(!(_e83))) {
                bool _e89 = finite2_(_e81.uv);
                local_65 = !(_e89);
            } else {
                local_65 = true;
            }
            bool _e92 = local_65;
            if (!(_e92)) {
                if ((_e81.far > 0.0)) {
                    bool _e102 = finite(_e81.far);
                    local_67 = _e102;
                } else {
                    local_67 = false;
                }
                bool _e104 = local_67;
                local_66 = !(((_e104 && (_e81.reserve >= 0.0)) && (_e81.reserve < (limit_3 * 0.25))));
            } else {
                local_66 = true;
            }
            bool _e116 = local_66;
            if (_e116) {
                Question _e117 = no_question();
                return _e117;
            }
            vec4 _e119 = projected(v_11, _e81.position, zero_to_one_5);
            bool _e120 = seen_at(_e119, uv_12, texel_6);
            if (!(_e120)) {
                Question _e122 = no_question();
                return _e122;
            }
            int _e123 = i_5;
            taps_1[_e123] = vec4(_e81.position, _e81.reserve);
            int _e128 = i_5;
            if ((_e128 == 4)) {
                centre = _e81;
                toward_2 = _e69.toward;
            }
            bool _e132 = in_first;
            if (_e132) {
                bool _e140 = inside(f_5, f_5.a, f_5.b, f_5.c, _e81.uv, (_e81.reserve + 1e-7));
                in_first = _e140;
            }
            bool _e141 = in_second;
            if (_e141) {
                bool _e146 = inside(f_5, second_a, second_b, second_c, _e81.uv, (_e81.reserve + 1e-7));
                in_second = _e146;
            }
        }
    }
    bool _e150 = in_first;
    bool _e152 = in_second;
    if ((!(_e150) && !(_e152))) {
        Question _e155 = no_question();
        return _e155;
    }
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e224 = i_6;
            i_6 = (_e224 + 1);
        }
        loop_init_3 = false;
        int _e161 = i_6;
        if ((_e161 < 9)) {
        } else {
            break;
        }
        {
            int _e163 = i_6;
            if (((_e163 - 3 * (_e163 / 3)) < 2)) {
                float _e168 = wide_2;
                int _e169 = i_6;
                vec4 _e171 = taps_1[_e169];
                int _e173 = i_6;
                vec4 _e177 = taps_1[(_e173 + 1)];
                int _e181 = i_6;
                float _e184 = taps_1[_e181].w;
                int _e186 = i_6;
                float _e191 = taps_1[(_e186 + 1)].w;
                wide_2 = max(_e168, ((length((_e171.xyz - _e177.xyz)) + _e184) + _e191));
            }
            int _e194 = i_6;
            if ((_e194 < 6)) {
                float _e197 = wide_2;
                int _e198 = i_6;
                vec4 _e200 = taps_1[_e198];
                int _e202 = i_6;
)"
R"(                vec4 _e206 = taps_1[(_e202 + 3)];
                int _e210 = i_6;
                float _e213 = taps_1[_e210].w;
                int _e215 = i_6;
                float _e220 = taps_1[(_e215 + 3)].w;
                wide_2 = max(_e197, ((length((_e200.xyz - _e206.xyz)) + _e213) + _e220));
            }
        }
    }
    Place _e226 = centre;
    vec3 _e227 = toward_2;
    float _e228 = wide_2;
    float _e230 = centre.reserve;
    Question _e232 = asked(f_5, _e226, _e227, _e228, _e230, 0.0, graph_6);
    return _e232;
}
#endif

#if defined(NEMI_MACRO_PAIR)
S1_Hit missed(float status, int steps) {
    return S1_Hit(vec4(0.0, status, float(steps), 0.0), vec4(0.0, 0.0, 1.0, 0.0));
}
#endif

#if defined(NEMI_MACRO_PAIR)
float morph_fract(float x_3) {
    return (x_3 - floor(x_3));
}
#endif

#if defined(NEMI_MACRO_PAIR)
uint morph_mixed(uint a_4) {
    uint x_4 = 0u;
    x_4 = a_4;
    uint _e2 = x_4;
    uint _e3 = x_4;
    x_4 = ((_e2 ^ (_e3 >> 16u)) * 2146121005u);
    uint _e9 = x_4;
    uint _e10 = x_4;
    x_4 = ((_e9 ^ (_e10 >> 15u)) * 2221713035u);
    uint _e16 = x_4;
    uint _e17 = x_4;
    return (_e16 ^ (_e17 >> 16u));
}
#endif

#if defined(NEMI_MACRO_PAIR)
int morph_wrapped(int x_5, int n_1) {
    int _e3 = ((x_5 - n_1 * (x_5 / n_1)) + n_1);
    return (_e3 - n_1 * (_e3 / n_1));
}
#endif

#if defined(NEMI_MACRO_PAIR)
float morph_random(int x_6, int y_1, int period_u, int period_v, uint seed, uint channel) {
    int _e6 = morph_wrapped(x_6, period_u);
    uint _e8 = morph_mixed(uint(_e6));
    int _e10 = morph_wrapped(y_1, period_v);
    uint _e14 = morph_mixed((uint(_e10) ^ 2839729435u));
    uint _e16 = morph_mixed(channel);
    uint _e18 = morph_mixed((((seed ^ _e8) ^ _e14) ^ _e16));
    return (float((_e18 >> 8u)) * 5.960465e-8);
}
#endif

#if defined(NEMI_MACRO_PAIR)
float morph_field(vec2 uv_7, int kind, int period_u_1, int period_v_1, float width, float jitter_1, float density, uint seed_1, bool along_u, float fade) {
    float mask = 0.0;
    int k_1 = -1;
    bool local_68 = false;
    float shift = 0.0;
    float ridge = 0.0;
    float first = 10.0;
    float second = 10.0;
    int dy = 0;
    int dx = 0;
    bool local_69 = false;
    float shape = 0.0;
    float _e11 = morph_fract(uv_7.x);
    float x_7 = (_e11 * float(period_u_1));
    float _e15 = morph_fract(uv_7.y);
    float y_2 = (_e15 * float(period_v_1));
    if ((fade <= 0.0)) {
        return 0.0;
    }
    int ix = int(floor(x_7));
    int iy = int(floor(y_2));
    float fx = (x_7 - float(ix));
    float fy = (y_2 - float(iy));
    if ((((kind == 1) || (kind == 3)) || (kind == 7))) {
        float along = (along_u ? x_7 : y_2);
        float across = (along_u ? y_2 : x_7);
        int row_1 = int(floor(across));
        bool loop_init_4 = true;
        while(true) {
            if (!loop_init_4) {
                int _e143 = k_1;
                k_1 = (_e143 + 1);
            }
            loop_init_4 = false;
            int _e46 = k_1;
            if ((_e46 < 2)) {
            } else {
                break;
            }
            {
                int _e48 = k_1;
                int r_4 = (row_1 + _e48);
                int a_6 = (along_u ? 0 : r_4);
                int b_5 = (along_u ? r_4 : 0);
                if ((density < 1.0)) {
                    float _e59 = morph_random(a_6, b_5, period_u_1, period_v_1, seed_1, 0u);
                    local_68 = (_e59 >= density);
                } else {
                    local_68 = false;
                }
                bool _e62 = local_68;
                if (_e62) {
                    continue;
                }
                float _e67 = morph_random(a_6, b_5, period_u_1, period_v_1, seed_1, 1u);
                float center = ((float(r_4) + 0.5) + (((_e67 - 0.5) * jitter_1) * 0.5));
                float _e74 = morph_fract(along);
                float wave = (abs((_e74 - 0.5)) * 2.0);
                shift = 0.0;
                if ((kind == 3)) {
                    shift = (0.35 * wave);
                }
                if ((kind == 1)) {
                    shift = ((0.12 * jitter_1) * wave);
                }
                float _e92 = shift;
                ridge = (1.0 - smoothstep(0.0, width, abs(((across - center) - _e92))));
                if ((kind == 3)) {
                    float _e102 = ridge;
                    float _e106 = shift;
                    ridge = max(_e102, ((1.0 - smoothstep(0.0, (width * 0.65), abs(((across - center) + _e106)))) * 0.75));
                }
                if ((kind == 7)) {
                    int part_2 = int(floor(along));
                    float _e123 = morph_random((along_u ? part_2 : r_4), (along_u ? r_4 : part_2), period_u_1, period_v_1, seed_1, 2u);
                    float long_ = (0.24 + (0.24 * _e123));
                    float _e128 = ridge;
                    float _e131 = morph_fract(along);
                    ridge = (_e128 * (1.0 - smoothstep((long_ * 0.65), long_, abs((_e131 - 0.5)))));
                }
                float _e139 = mask;
                float _e140 = ridge;
                mask = max(_e139, _e140);
            }
        }
    } else {
        int reach = ((((kind != 2) && (kind != 4)) && ((width + (jitter_1 * 0.25)) < 0.5)) ? 0 : 1);
        int dy_end20_ = (reach + 1);
        dy = -(reach);
        bool loop_init_5 = true;
        while(true) {
            if (!loop_init_5) {
                int _e274 = dy;
                dy = (_e274 + 1);
            }
            loop_init_5 = false;
            int _e167 = dy;
            if ((_e167 < dy_end20_)) {
            } else {
                break;
            }
            {
                int dx_end21_ = (reach + 1);
                dx = -(reach);
                bool loop_init_6 = true;
                while(true) {
                    if (!loop_init_6) {
                        int _e271 = dx;
                        dx = (_e271 + 1);
                    }
                    loop_init_6 = false;
                    int _e173 = dx;
                    if ((_e173 < dx_end21_)) {
                    } else {
                        break;
                    }
                    {
                        int _e175 = dx;
                        int a_7 = (ix + _e175);
                        int _e177 = dy;
                        int b_6 = (iy + _e177);
                        int _e179 = dx;
                        float _e184 = morph_random(a_7, b_6, period_u_1, period_v_1, seed_1, 1u);
                        float cx = (((float(_e179) + 0.5) + (((_e184 - 0.5) * jitter_1) * 0.5)) - fx);
                        int _e192 = dy;
                        float _e197 = morph_random(a_7, b_6, period_u_1, period_v_1, seed_1, 2u);
                        float cy = (((float(_e192) + 0.5) + (((_e197 - 0.5) * jitter_1) * 0.5)) - fy);
                        float d_10 = sqrt(((cx * cx) + (cy * cy)));
                        float _e209 = first;
                        if ((d_10 < _e209)) {
                            float _e211 = first;
                            second = _e211;
                            first = d_10;
                        } else {
                            float _e212 = second;
                            second = min(_e212, d_10);
                        }
                        if (((kind == 2) || (kind == 4))) {
                            continue;
                        }
                        if ((density < 1.0)) {
                            float _e224 = morph_random(a_7, b_6, period_u_1, period_v_1, seed_1, 0u);
                            local_69 = (_e224 >= density);
                        } else {
                            local_69 = false;
                        }
                        bool _e227 = local_69;
                        if (_e227) {
                            continue;
                        }
                        float _e229 = morph_random(a_7, b_6, period_u_1, period_v_1, seed_1, 3u);
                        float radius_1 = (width * (0.6 + (0.4 * _e229)));
                        float q_7 = (d_10 / radius_1);
                        shape = sqrt(max(0.0, (1.0 - (q_7 * q_7))));
                        if ((kind == 6)) {
                            shape = max(0.0, (1.0 - ((abs(cx) + abs(cy)) / radius_1)));
                        }
                        if ((kind == 5)) {
                            shape = max(0.0, (1.0 - (q_7 * q_7)));
                        }
                        float _e260 = mask;
                        float _e261 = shape;
                        float _e263 = morph_random(a_7, b_6, period_u_1, period_v_1, seed_1, 4u);
                        mask = max(_e260, (_e261 * (0.55 + (0.45 * _e263))));
                    }
                }
            }
        }
        if (((kind == 2) || (kind == 4))) {
            float _e281 = second;
            float _e282 = first;
            float inside_var = smoothstep(0.0, width, max(0.0, (_e281 - _e282)));
            mask = (((kind == 2) ? inside_var : (1.0 - inside_var)) * density);
        }
    }
    float _e294 = mask;
    return clamp((_e294 * fade), 0.0, 1.0);
}
#endif

#if defined(NEMI_MACRO_PAIR)
vec2 relief_morph(vec2 uv_8, vec2 radius, float footprint, int kind_1, int period_u_2, int period_v_2, float width_1, float jitter_2, float density_1, uint seed_2, bool along_u_1, float feature) {
    float fade_1 = 1.0;
    float e = 0.0;
    if ((footprint > 0.0)) {
        fade_1 = smoothstep(1.0, 3.0, (feature / footprint));
    }
    float _e20 = fade_1;
    float _e21 = morph_field(uv_8, kind_1, period_u_2, period_v_2, width_1, jitter_2, density_1, seed_2, along_u_1, _e20);
    float dx_1 = (abs(radius.x) * float(period_u_2));
    float dy_1 = (abs(radius.y) * float(period_v_2));
    float d_11 = sqrt(((dx_1 * dx_1) + (dy_1 * dy_1)));
    float r_5 = (0.6 * width_1);
    e = (((5.0 * d_11) / width_1) + (20.0 * d_11));
    if ((kind_1 == 0)) {
        float squared = min(1.0, ((2.0 * d_11) / r_5));
        e = sqrt(squared);
        if ((_e21 > 0.0)) {
            float _e53 = e;
            float _e54 = fade_1;
            e = min(_e53, ((squared * _e54) / _e21));
        }
    } else {
        if ((kind_1 == 5)) {
            e = ((2.0 * d_11) / r_5);
        } else {
            if ((kind_1 == 6)) {
                e = ((1.414214 * d_11) / r_5);
            } else {
                if (((kind_1 == 2) || (kind_1 == 4))) {
                    e = ((3.0 * d_11) / width_1);
                }
            }
        }
    }
    float _e76 = e;
    float _e79 = fade_1;
    return vec2(_e21, (min(1.0, _e76) * _e79));
}
#endif

#if defined(NEMI_MACRO_PAIR)
vec2 relief(vec2 rl_uv, vec2 rl_radius, float rl_footprint, int rl_graph) {
    /*relief*/ // relief_morph
}
#endif

#if defined(NEMI_MACRO_PAIR)
float height(vec2 uv_9, float fp_1, int graph_7) {
    vec2 _e5 = relief(uv_9, vec2(0.0), fp_1, graph_7);
    vec4 _e11 = relief_limits(graph_7);
    return (((2.0 * _e5.x) - 1.0) * _e11.x);
}
#endif

#if defined(NEMI_MACRO_PAIR)
float above(vec2 base, vec2 velocity, float t, float z, float fp_2, int graph_8) {
    float _e8 = height((base + (velocity * t)), fp_2, graph_8);
    return (_e8 - (t * z));
}
#endif

#if defined(NEMI_MACRO_PAIR)
S1_Hit contact(vec2 base_1, vec2 velocity_1, float z_1, float fp_3, float max_ray, float t_1, float status_1, int steps_1, float span, int graph_9) {
    if (!(((t_1 > 0.0) && (t_1 < max_ray)))) {
        S1_Hit _e16 = missed(3.0, steps_1);
        return _e16;
    }
    vec4 _e17 = relief_limits(graph_9);
    float finest = _e17.y;
    vec2 uv_13 = (base_1 + (velocity_1 * t_1));
    float step_ = max((finest * 0.01), min((fp_3 * 0.25), (finest * 0.25)));
    vec4 _e30 = relief_size(graph_9);
    vec2 d_12 = (vec2(step_) / _e30.xy);
    float _e37 = height((uv_13 + vec2(d_12.x, 0.0)), fp_3, graph_9);
    float _e42 = height((uv_13 - vec2(d_12.x, 0.0)), fp_3, graph_9);
)"
R"(    float hx = ((_e37 - _e42) / (2.0 * step_));
    float _e51 = height((uv_13 + vec2(0.0, d_12.y)), fp_3, graph_9);
    float _e56 = height((uv_13 - vec2(0.0, d_12.y)), fp_3, graph_9);
    float hy = ((_e51 - _e56) / (2.0 * step_));
    vec3 n_3 = normalize(vec3(-(hx), -(hy), 1.0));
    bool _e66 = finite3_(n_3);
    if (!(_e66)) {
        S1_Hit _e69 = missed(3.0, steps_1);
        return _e69;
    }
    float _e71 = above(base_1, velocity_1, t_1, z_1, fp_3, graph_9);
    return S1_Hit(vec4(t_1, status_1, float(steps_1), abs(_e71)), vec4(n_3, span));
}
#endif

#if defined(NEMI_MACRO_PAIR)
S1_Hit trace(vec4 q_3, vec4 d_4, int graph_10) {
    bool local_70 = false;
    bool local_71 = false;
    vec2 stack[24] = vec2[24](vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0));
    int top = 1;
    int steps_2 = 0;
    float t_2 = 0.0;
    float best = 0.0;
    float e_1 = 0.0;
    vec4 _e3 = relief_limits(graph_10);
    vec4 _e4 = relief_size(graph_10);
    float norm_1 = dot(d_4.xyz, d_4.xyz);
    bool _e9 = finite2_(q_3.xy);
    if (!(!(_e9))) {
        bool _e15 = finite2_(q_3.zw);
        local_70 = !(_e15);
    } else {
        local_70 = true;
    }
    bool _e18 = local_70;
    if (!(((_e18 || (q_3.z < 0.0)) || (q_3.w <= 0.0)))) {
        bool _e30 = finite(norm_1);
        local_71 = !(_e30);
    } else {
        local_71 = true;
    }
    bool _e33 = local_71;
    if (((_e33 || (abs((norm_1 - 1.0)) > 0.001)) || (d_4.w != 0.0))) {
        S1_Hit _e46 = missed(0.0, 0);
        return _e46;
    }
    if ((((abs(q_3.x) * _e4.z) >= 65536.0) || ((abs(q_3.y) * _e4.w) >= 65536.0))) {
        S1_Hit _e62 = missed(0.0, 0);
        return _e62;
    }
    if ((d_4.z < 0.6)) {
        S1_Hit _e68 = missed(1.0, 0);
        return _e68;
    }
    float bound = _e3.x;
    float near = max(1e-12, (bound * 0.0005));
    float far_3 = min((bound / d_4.z), q_3.w);
    if (!((far_3 > near))) {
        S1_Hit _e82 = missed(1.0, 0);
        return _e82;
    }
    vec2 velocity_2 = (d_4.xy / _e4.xy);
    if (((((abs(velocity_2.x) * far_3) * _e4.z) >= 4096.0) || (((abs(velocity_2.y) * far_3) * _e4.w) >= 4096.0))) {
        S1_Hit _e103 = missed(3.0, 0);
        return _e103;
    }
    float _e105 = morph_fract(q_3.x);
    float _e107 = morph_fract(q_3.y);
    vec2 base_3 = vec2(_e105, _e107);
    float _e109 = footprint_of(q_3, d_4, far_3, graph_10);
    stack[0] = vec2(near, far_3);
    while(true) {
        int _e166 = top;
        int _e169 = steps_2;
        if (((_e166 != 0) && (_e169 < 128))) {
        } else {
            break;
        }
        {
            int _e173 = top;
            top = (_e173 - 1);
            int _e176 = steps_2;
            steps_2 = (_e176 + 1);
            int _e179 = top;
            vec2 part_3 = stack[_e179];
            float span_1 = (part_3.y - part_3.x);
            float mid = (part_3.x + (0.5 * span_1));
            vec2 _e195 = relief((base_3 + (velocity_2 * mid)), ((abs(velocity_2) * span_1) * 0.5), _e109, graph_10);
            float upper = (((2.0 * min(1.0, (_e195.x + _e195.y))) - 1.0) * bound);
            float lower = (((2.0 * max(0.0, (_e195.x - _e195.y))) - 1.0) * bound);
            float rounding = (bound * 1e-5);
            if ((((upper + rounding) < (part_3.x * d_4.z)) || ((lower - rounding) > (part_3.y * d_4.z)))) {
                continue;
            }
            if ((span_1 <= near)) {
                float _e232 = above(base_3, velocity_2, part_3.x, d_4.z, _e109, graph_10);
                float _e235 = above(base_3, velocity_2, part_3.y, d_4.z, _e109, graph_10);
                if ((((_e232 >= 0.0) && (_e235 <= 0.0)) || ((_e232 <= 0.0) && (_e235 >= 0.0)))) {
                    t_2 = part_3.y;
                    if ((_e232 != _e235)) {
                        t_2 = (part_3.x + (span_1 * clamp((_e232 / (_e232 - _e235)), 0.0, 1.0)));
                    }
                    float _e260 = t_2;
                    int _e262 = steps_2;
                    S1_Hit _e263 = contact(base_3, velocity_2, d_4.z, _e109, q_3.w, _e260, 2.0, _e262, span_1, graph_10);
                    return _e263;
                }
                float _e265 = above(base_3, velocity_2, mid, d_4.z, _e109, graph_10);
                best = part_3.y;
                e_1 = abs(_e235);
                float _e271 = e_1;
                if ((abs(_e265) < _e271)) {
                    best = mid;
                    e_1 = abs(_e265);
                }
                float _e275 = e_1;
                if ((abs(_e232) < _e275)) {
                    best = part_3.x;
                    e_1 = abs(_e232);
                }
                float _e279 = e_1;
                if ((_e279 <= (near * d_4.z))) {
                    float _e285 = best;
                    int _e287 = steps_2;
                    S1_Hit _e288 = contact(base_3, velocity_2, d_4.z, _e109, q_3.w, _e285, 4.0, _e287, span_1, graph_10);
                    return _e288;
                }
                int _e290 = steps_2;
                S1_Hit _e291 = missed(3.0, _e290);
                return _e291;
            }
            int _e292 = top;
            if (((((_e292 + 2) > 24) || (mid == part_3.x)) || (mid == part_3.y))) {
                int _e304 = steps_2;
                S1_Hit _e305 = missed(3.0, _e304);
                return _e305;
            }
            int _e306 = top;
            stack[_e306] = vec2(part_3.x, mid);
            int _e310 = top;
            stack[(_e310 + 1)] = vec2(mid, part_3.y);
            int _e316 = top;
            top = (_e316 + 2);
        }
    }
    int _e319 = top;
    int _e325 = steps_2;
    S1_Hit _e326 = missed(((_e319 != 0) ? 3.0 : 1.0), _e325);
    return _e326;
}
#endif

#if defined(NEMI_MACRO_PAIR)
bool sure(S1_Hit r_2, int graph_11) {
    bool local_72 = false;
    bool local_73 = false;
    vec4 _e2 = relief_limits(graph_11);
    float bound_1 = _e2.x;
    if ((r_2.hit.y == 2.0)) {
        bool _e12 = finite(r_2.hit.x);
        local_72 = _e12;
    } else {
        local_72 = false;
    }
    bool _e14 = local_72;
    if ((((((((_e14 && (r_2.hit.x > 0.0)) && (r_2.hit.z >= 1.0)) && (r_2.hit.z <= 128.0)) && (r_2.hit.w >= 0.0)) && (r_2.hit.w <= (bound_1 * 0.001))) && (r_2.normal.w > 0.0)) && (r_2.normal.w <= max(1e-12, (bound_1 * 0.0005))))) {
        bool _e58 = finite3_(r_2.normal.xyz);
        local_73 = _e58;
    } else {
        local_73 = false;
    }
    bool _e60 = local_73;
    return _e60;
}
#endif

#if defined(NEMI_MACRO_PAIR)
S1_Pair trace_both(vec4 a_5, vec4 da, vec4 b_4, vec4 db, int graph_12) {
    S1_Pair r_3 = S1_Pair(S1_Hit(vec4(0.0), vec4(0.0)), S1_Hit(vec4(0.0), vec4(0.0)), vec4(0.0));
    bool local_74 = false;
    bool local_75 = false;
    bool local_76 = false;
    S1_Hit _e7 = missed(0.0, 0);
    S1_Hit _e10 = missed(0.0, 0);
    r_3 = S1_Pair(_e7, _e10, vec4(0.0));
    bool _e15 = good_ray(a_5, da, graph_12);
    if (!(!(_e15))) {
        bool _e20 = good_ray(b_4, db, graph_12);
        local_74 = !(_e20);
    } else {
        local_74 = true;
    }
    bool _e23 = local_74;
    if (_e23) {
        S1_Pair _e24 = r_3;
        return _e24;
    }
    r_3.same = vec4(1.0, 0.0, 0.0, 0.0);
    bool _e31 = fine_enough(a_5, da, graph_12);
    if (!(!(_e31))) {
        bool _e36 = fine_enough(b_4, db, graph_12);
        local_75 = !(_e36);
    } else {
        local_75 = true;
    }
    bool _e39 = local_75;
    if (_e39) {
        S1_Pair _e40 = r_3;
        return _e40;
    }
    S1_Hit _e42 = trace(a_5, da, graph_12);
    r_3.now = _e42;
    r_3.same = vec4(2.0, 0.0, 0.0, 0.0);
    S1_Hit _e50 = r_3.now;
    bool _e51 = sure(_e50, graph_12);
    if (!(_e51)) {
        S1_Pair _e53 = r_3;
        return _e53;
    }
    S1_Hit _e55 = trace(b_4, db, graph_12);
    r_3.before = _e55;
    r_3.same = vec4(3.0, 0.0, 0.0, 0.0);
    S1_Hit _e63 = r_3.before;
    bool _e64 = sure(_e63, graph_12);
    if (!(_e64)) {
        S1_Pair _e66 = r_3;
        return _e66;
    }
    float ta = r_3.now.hit.x;
    float tb = r_3.before.hit.x;
    vec4 _e75 = relief_size(graph_12);
    vec2 m_3 = _e75.xy;
    vec3 delta = vec3(((((b_4.x - a_5.x) * m_3.x) + (db.x * tb)) - (da.x * ta)), ((((b_4.y - a_5.y) * m_3.y) + (db.y * tb)) - (da.y * ta)), ((db.z * tb) - (da.z * ta)));
    float largest_var = max(((abs(a_5.x) + abs(b_4.x)) * m_3.x), ((abs(a_5.y) + abs(b_4.y)) * m_3.y));
    float _e123 = r_3.now.normal.w;
    float _e127 = r_3.before.normal.w;
    float reserve_5 = ((_e123 + _e127) + (2e-6 * ((largest_var + ta) + tb)));
    float apart = length(delta);
    vec4 _e135 = relief_limits(graph_12);
    float limit_5 = min(5e-5, (_e135.y / 64.0));
    bool _e141 = finite(apart);
    if (_e141) {
        bool _e144 = finite(reserve_5);
        local_76 = _e144;
    } else {
        local_76 = false;
    }
    bool _e146 = local_76;
    vec4 _e155 = r_3.now.normal;
    vec4 _e159 = r_3.before.normal;
    bool agree = (((_e146 && (limit_5 > 0.0)) && ((apart + reserve_5) <= limit_5)) && (dot(_e155.xyz, _e159.xyz) >= 0.99));
    r_3.same = vec4((agree ? 5.0 : 4.0), apart, reserve_5, limit_5);
    S1_Pair _e170 = r_3;
    return _e170;
}
#endif

#if defined(NEMI_MACRO_PAIR)
bool gives_depth(View v_12, Question q_4, S1_Hit hit, Face f_6, float actual, vec2 pixel_3, vec2 texel_7, float zero_to_one_6, int graph_13) {
    bool local_77 = false;
    bool _e9 = sure(hit, graph_13);
    if (!(_e9)) {
        return false;
    }
#if defined(NEMI_MACRO_FACES)
    {
        vec4 _e20 = relief_size(graph_13);
        vec2 uv_14 = (q_4.chart.xy + ((q_4.toward.xy * hit.hit.x) / _e20.xy));
        bool _e24 = finite2_(uv_14);
        if (!(!(_e24))) {
            bool _e38 = inside(f_6, f_6.a, f_6.b, f_6.c, uv_14, ((q_4.reserve + hit.normal.w) + 1e-7));
            local_77 = !(_e38);
        } else {
            local_77 = true;
        }
        bool _e41 = local_77;
        if (_e41) {
            return false;
        }
    }
#endif
    vec4 _e49 = projected(v_12, (q_4.base + (q_4.world_toward * hit.hit.x)), zero_to_one_6);
    bool _e54 = seen_at(_e49, ((pixel_3 + vec2(0.5)) * texel_7), texel_7);
    return (_e54 && (_e49.z == actual));
}
#endif

float depth_far(float d_5) {
    uint _e1 = depth_bits(d_5);
    return uintBitsToFloat(min((_e1 + 2u), 1065353216u));
}

float depth_near(float d_6) {
    uint _e1 = depth_bits(d_6);
    if ((_e1 > 2u)) {
        return uintBitsToFloat((_e1 - 2u));
    }
    return 0.0;
}

bool same_place(vec2 uv_10, vec2 uv_before, float depth_4, float depth_before, float zero_to_one_7, float limit_4, Inverse m_1, Inverse m_before) {
    bool local_78 = false;
    bool local_79 = false;
    if (!(!((limit_4 > 0.0)))) {
        bool _e14 = sound(depth_4);
        local_78 = !(_e14);
    } else {
        local_78 = true;
    }
    bool _e17 = local_78;
    if (!(_e17)) {
        bool _e21 = sound(depth_before);
        local_79 = !(_e21);
    } else {
        local_79 = true;
    }
    bool _e24 = local_79;
    if (_e24) {
        return false;
    }
    float _e26 = depth_far(depth_4);
    float _e27 = depth_far(depth_before);
    if (!(((_e26 < 1.0) && (_e27 < 1.0)))) {
        return false;
    }
    vec4 _e35 = world_at(uv_10, depth_4, zero_to_one_7, m_1);
    vec4 _e36 = world_at(uv_before, depth_before, zero_to_one_7, m_before);
    float _e37 = depth_near(depth_4);
    vec4 _e38 = world_at(uv_10, _e37, zero_to_one_7, m_1);
    vec4 _e39 = world_at(uv_10, _e26, zero_to_one_7, m_1);
    float _e40 = depth_near(depth_before);
    vec4 _e41 = world_at(uv_before, _e40, zero_to_one_7, m_before);
    vec4 _e42 = world_at(uv_before, _e27, zero_to_one_7, m_before);
    if (((((((_e35.w < 0.0) || (_e36.w < 0.0)) || (_e38.w < 0.0)) || (_e39.w < 0.0)) || (_e41.w < 0.0)) || (_e42.w < 0.0))) {
        return false;
    }
)"
R"(    float unsure = (max(length((_e38.xyz - _e35.xyz)), length((_e39.xyz - _e35.xyz))) + max(length((_e41.xyz - _e36.xyz)), length((_e42.xyz - _e36.xyz))));
    float _e87 = largest(_e35.xyz);
    float _e89 = largest(_e36.xyz);
    float rounding_1 = ((((max(_e87, _e89) * 1e-6) + (2.0 * (_e35.w + _e36.w))) + max(_e38.w, _e39.w)) + max(_e41.w, _e42.w));
    return (((length((_e35.xyz - _e36.xyz)) + unsure) + rounding_1) <= limit_4);
}

void main() {
    S2_Corner corner_var_1 = S2_Corner(gl_FragCoord, _vs2fs_location0);
    vec3 current = vec3(0.0);
    vec3 lo = vec3(0.0);
    vec3 hi = vec3(0.0);
    vec3 sum = vec3(0.0);
    float mean = 0.0;
    float mean_sq = 0.0;
    float near_depth = 0.0;
    float far_depth = 0.0;
    int y = -1;
    int x = 0;
    vec4 world = vec4(0.0);
    int rows = 32;
    vec4 prev = vec4(0.0);
    vec2 owner_before = vec2(0.0);
    bool is_graph = false;
    bool is_point = false;
    float limit = 0.0;
    Inverse inverse_before = Inverse(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
    int i = 0;
    bool local = false;
    vec2 previous_uv = vec2(0.0);
    bool local_1 = false;
    float by_rays = -1.0;
    int row = 0;
    int graph = 0;
    bool mine = false;
    bool local_2 = false;
    bool local_3 = false;
    bool ask = false;
    bool local_4 = false;
    bool local_5 = false;
    bool local_6 = false;
    Face face = Face(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), vec3(0.0), vec3(0.0));
    Question asks = Question(vec4(0.0), vec4(0.0), vec3(0.0), vec3(0.0), 0.0, false);
    Question asks_before = Question(vec4(0.0), vec4(0.0), vec3(0.0), vec3(0.0), 0.0, false);
    int count = 0;
    vec4 header = vec4(0.0);
    vec4 cone = vec4(0.0);
    bool local_7 = false;
    bool local_8 = false;
    bool local_9 = false;
    bool local_10 = false;
    bool local_11 = false;
    bool local_12 = false;
    bool local_13 = false;
    bool local_14 = false;
    int number = -1;
    int which = 0;
    View eye = View(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), Inverse(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0)), vec4(0.0));
    vec2 at_1 = vec2(0.0);
    vec4 taps[9] = vec4[9](vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
    Place middle = Place(vec3(0.0), vec2(0.0), 0.0, 0.0, 0.0, 0);
    vec3 toward = vec3(0.0);
    float reserve = 0.0;
    int tap = 0;
    Place found = Place(vec3(0.0), vec2(0.0), 0.0, 0.0, 0.0, 0);
    int k = 0;
    Face one = Face(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec3(0.0), vec3(0.0), vec3(0.0));
    float wide = 0.0;
    int i_1 = 0;
    bool local_15 = false;
    bool local_16 = false;
    bool local_17 = false;
    vec3 old_sum = vec3(0.0);
    float weight_sum = 0.0;
    int i_2 = 0;
    vec4 previous = vec4(0.0);
    vec4 old = vec4(0.0);
    bool local_18 = false;
    float keep = 0.0;
    bool local_19 = false;
    float weight = 0.0;
    vec4 px_1 = u0.at[0];
    vec4 p0_ = u0.at[1];
    vec4 sun = u0.at[2];
    vec4 _e16 = u0.at[3];
    vec4 _e20 = u0.at[4];
    vec4 _e24 = u0.at[5];
    vec4 _e28 = u0.at[6];
    Inverse inverse_ = Inverse(_e16, _e20, _e24, _e28);
    vec4 jitter_3 = u0.at[11];
    vec4 input_px_1 = u0.at[12];
    bool jittered = ((((abs(jitter_3.x) + abs(jitter_3.y)) + abs(jitter_3.z)) + abs(jitter_3.w)) > 0.0);
    Now _e56 = now_of(corner_var_1.at, px_1, input_px_1, jitter_3, tex3, tex5);
    vec4 owner_1 = _e56.owner;
    float depth_6 = _e56.depth;
    vec2 _e61 = turned(_e56.at, px_1.z);
    vec4 _e65 = textureLod(tex0, vec2(_e61), 0.0);
    vec3 _e67 = compressed(_e65.xyz);
    current = _e67;
    if ((_e56.direct && (owner_1.w > 0.0))) {
        ivec2 _e78 = stored_at(_e56.pixel, input_px_1.xy, px_1.z);
        vec4 _e80 = texelFetch(tex0, _e78, 0);
        vec3 _e82 = compressed(_e80.xyz);
        current = _e82;
    }
    vec3 _e83 = current;
    lo = _e83;
    vec3 _e85 = current;
    hi = _e85;
    near_depth = depth_6;
    far_depth = depth_6;
    bool loop_init_7 = true;
    while(true) {
        if (!loop_init_7) {
            int _e158 = y;
            y = (_e158 + 1);
        }
        loop_init_7 = false;
        int _e99 = y;
        if ((_e99 < 2)) {
        } else {
            break;
        }
        {
            x = -1;
            bool loop_init_8 = true;
            while(true) {
                if (!loop_init_8) {
                    int _e155 = x;
                    x = (_e155 + 1);
                }
                loop_init_8 = false;
                int _e104 = x;
                if ((_e104 < 2)) {
                } else {
                    break;
                }
                {
                    int _e107 = x;
                    int _e109 = y;
                    vec2 _e126 = turned(clamp((_e56.at + (vec2(float(_e107), float(_e109)) * input_px_1.xy)), (input_px_1.xy * 0.5), (vec2(1.0) - (input_px_1.xy * 0.5))), px_1.z);
                    vec4 _e130 = textureLod(tex0, vec2(_e126), 0.0);
                    vec3 _e132 = compressed(_e130.xyz);
                    vec3 _e133 = lo;
                    lo = min(_e133, _e132);
                    vec3 _e135 = hi;
                    hi = max(_e135, _e132);
                    vec3 _e137 = sum;
                    sum = (_e137 + _e132);
                    float _e139 = luma(_e132);
                    float _e140 = mean;
                    mean = (_e140 + _e139);
                    float _e142 = mean_sq;
                    mean_sq = (_e142 + (_e139 * _e139));
                    vec4 _e148 = textureLod(tex3, vec2(_e126), 0.0);
                    float d_13 = _e148.x;
                    float _e150 = near_depth;
                    near_depth = min(_e150, d_13);
                    float _e152 = far_depth;
                    far_depth = max(_e152, d_13);
                }
            }
        }
    }
    float _e160 = mean;
    mean = (_e160 * 0.11111111);
    float _e163 = mean_sq;
    mean_sq = (_e163 * 0.11111111);
    float _e166 = mean_sq;
    float _e167 = mean;
    float _e168 = mean;
    float sigma = sqrt(max((_e166 - (_e167 * _e168)), 0.0));
    vec3 _e174 = current;
    vec3 _e175 = current;
    vec3 _e176 = sum;
    vec3 _e183 = lo;
    vec3 _e184 = hi;
    current = clamp((_e174 + ((_e175 - (_e176 * 0.11111111)) * input_px_1.z)), _e183, _e184);
    vec3 _e186 = current;
    vec3 _e187 = expanded(_e186);
    vec4 without = vec4(_e187, depth_6);
    if (!(((p0_.y > 0.5) && (owner_1.w > 0.0)))) {
        _fs2p_location0 = without;
        return;
    }
    vec2 pixel_5 = floor((_e56.at / input_px_1.xy));
    vec2 centre_2 = ((pixel_5 + vec2(0.5)) * input_px_1.xy);
    vec4 clip_2 = vec4(((centre_2 * 2.0) - vec2(1.0)), ((p0_.x > 0.5) ? depth_6 : ((depth_6 * 2.0) - 1.0)), 1.0);
    world = ((((inverse_.a * clip_2.x) + (inverse_.b * clip_2.y)) + (inverse_.c * clip_2.z)) + inverse_.d);
    vec4 _e235 = world;
    float _e237 = world.w;
    float _e244 = world.w;
    world = ((_e235 / vec4(max(abs(_e237), 1e-6))) * ((_e244 < 0.0) ? -1.0 : 1.0));
#if defined(NEMI_MACRO_LARGE)
    {
        rows = 8;
    }
#endif
    int i_end25_ = rows;
    bool loop_init_9 = true;
    while(true) {
        if (!loop_init_9) {
            int _e404 = i;
            i = (_e404 + 1);
        }
        loop_init_9 = false;
        int _e280 = i;
        if ((_e280 < i_end25_)) {
        } else {
            break;
        }
        {
            int _e282 = i;
            int at_4 = (13 + (_e282 * 5));
            vec4 key = u0.at[at_4];
            if ((((key.x != owner_1.y) || (key.y != owner_1.z)) || !(((abs(key.z) + abs(key.w)) > 0.0)))) {
                continue;
            }
            is_graph = (key.z < 0.0);
            bool _e310 = is_graph;
            is_point = (_e310 && (key.w < 0.0));
            owner_before = vec2(abs(key.z), max(key.w, 0.0));
            vec4 _e326 = u0.at[(at_4 + 1)];
            prev = _e326;
            bool _e327 = is_graph;
            bool _e329 = is_point;
            if ((!(_e327) || _e329)) {
                vec4 _e331 = world;
                bool _e332 = is_point;
                vec4 from = (_e332 ? clip_2 : _e331);
                vec4 _e339 = u0.at[(at_4 + 1)];
                vec4 _e347 = u0.at[(at_4 + 2)];
                vec4 _e356 = u0.at[(at_4 + 3)];
                vec4 _e365 = u0.at[(at_4 + 4)];
                prev = ((((_e339 * from.x) + (_e347 * from.y)) + (_e356 * from.z)) + (_e365 * from.w));
            }
            bool _e369 = is_point;
            int _e370 = i;
            int _e373 = rows;
            if ((_e369 && ((_e370 + 1) < _e373))) {
                limit = -(key.w);
                vec4 _e383 = u0.at[(at_4 + 6)];
                vec4 _e389 = u0.at[(at_4 + 7)];
                vec4 _e395 = u0.at[(at_4 + 8)];
                vec4 _e401 = u0.at[(at_4 + 9)];
                inverse_before = Inverse(_e383, _e389, _e395, _e401);
            }
            break;
        }
    }
    bool _e406 = is_graph;
    bool _e407 = is_point;
    bool is_grid = (_e406 && !(_e407));
    vec4 _e410 = prev;
    vec2 change = _e410.zw;
    bool _e412 = is_point;
    if (_e412) {
        vec4 _e413 = prev;
        prev = (_e413 + clip_2);
    }
    float _e416 = owner_before.x;
    float _e418 = owner_before.y;
    float _e423 = prev.w;
    if (!((((_e416 + _e418) > 0.0) && (_e423 > 1e-5)))) {
        _fs2p_location0 = without;
        return;
    }
    bool _e428 = is_graph;
    if (_e428) {
        if (jittered) {
            bool _e429 = is_point;
            if (((_e429 && _e56.direct) && (owner_1.w == 4.0))) {
                bool _e440 = small_jitter(jitter_3.zw, px_1.xy);
                local = _e440;
            } else {
                local = false;
            }
            bool _e442 = local;
            if (!(_e442)) {
                _fs2p_location0 = without;
                return;
            }
        } else {
            if ((owner_1.w != 3.0)) {
                _fs2p_location0 = without;
                return;
            }
        }
    } else {
        if (((owner_1.w != 1.0) && (owner_1.w != 2.0))) {
            _fs2p_location0 = without;
            return;
        }
    }
    float _e455 = prev.z;
    float _e457 = prev.w;
    float _e466 = prev.w;
    bool _e469 = is_point;
    float z_before = (_e469 ? (clip_2.z + ((change.x - (clip_2.z * change.y)) / _e466)) : (_e455 / _e457));
    float expected = (is_grid ? depth_6 : ((p0_.x > 0.5) ? z_before : ((z_before * 0.5) + 0.5)));
    vec4 _e480 = prev;
    float _e483 = prev.w;
    vec2 uv_before_1 = (((_e480.xy / vec2(_e483)) * 0.5) + vec2(0.5));
    vec4 _e492 = prev;
    vec2 velocity_3 = (is_grid ? (-(_e492.xy) * input_px_1.xy) : (centre_2 - uv_before_1));
    previous_uv = ((_e56.at - velocity_3) - jitter_3.zw);
    if (is_grid) {
        vec4 _e503 = prev;
        previous_uv = (centre_2 + (_e503.xy * input_px_1.xy));
    } else {
        bool _e508 = is_point;
        if (_e508) {
            previous_uv = uv_before_1;
        }
    }
    float _e515 = previous_uv.x;
    float _e522 = previous_uv.y;
    float _e529 = previous_uv.x;
    float _e538 = previous_uv.y;
    if (!(((((((expected >= 0.0) && (expected < 1.0)) && (_e515 > (px_1.x * 0.5))) && (_e522 > (px_1.y * 0.5))) && (_e529 < (1.0 - (px_1.x * 0.5)))) && (_e538 < (1.0 - (px_1.y * 0.5)))))) {
        _fs2p_location0 = without;
        return;
    }
    vec2 _e547 = previous_uv;
    vec4 _e553 = prev;
    vec2 place_1 = (is_grid ? (pixel_5 + _e553.xy) : ((_e547 / px_1.xy) - vec2(0.5)));
    bool _e562 = is_point;
    vec2 base_4 = (_e562 ? floor((place_1 + vec2(0.5))) : floor(place_1));
    bool _e567 = is_graph;
    vec2 fraction = (_e567 ? vec2(0.0) : fract(place_1));
    vec2 size_1 = floor(((vec2(1.0) / px_1.xy) + vec2(0.5)));
    bool _e577 = is_graph;
    if (_e577) {
)"
R"(        local_1 = !(((((base_4.x >= 0.0) && (base_4.y >= 0.0)) && (base_4.x < size_1.x)) && (base_4.y < size_1.y)));
    } else {
        local_1 = false;
    }
    bool _e597 = local_1;
    if (_e597) {
        _fs2p_location0 = without;
        return;
    }
#if defined(NEMI_MACRO_PAIR)
    {
        int _e601 = rows;
        row = (13 + (_e601 * 5));
        bool _e609 = is_point;
        float _e615 = owner_before.y;
        mine = ((_e609 && (owner_1.z == 0.0)) && (_e615 == 0.0));
#if defined(NEMI_MACRO_DUAL)
        {
            bool _e621 = mine;
            if (_e621) {
                int _e627 = row;
                float _e630 = u0.at[_e627].x;
                if ((owner_1.y == _e630)) {
                    float _e635 = owner_before.x;
                    int _e638 = row;
                    float _e641 = u0.at[_e638].y;
                    local_3 = (_e635 == _e641);
                } else {
                    local_3 = false;
                }
                bool _e644 = local_3;
                local_2 = !(_e644);
            } else {
                local_2 = false;
            }
            bool _e647 = local_2;
            if (_e647) {
                int _e648 = row;
                row = (_e648 + 27);
                graph = 1;
            }
        }
#endif
        int _e654 = row;
        vec4 gate = u0.at[_e654];
        int _e659 = row;
        vec4 metric_1 = u0.at[(_e659 + 5)];
        bool _e664 = mine;
        float _e670 = owner_before.x;
        mine = ((_e664 && (owner_1.y == gate.x)) && (_e670 == gate.y));
        bool _e674 = mine;
        if (_e674) {
            by_rays = 0.0;
            vec2 extent = floor(((vec2(1.0) / input_px_1.xy) + vec2(0.5)));
            ask = (((((((((((owner_1.w == metric_1.z) && (_e56.direct == (metric_1.z == 4.0))) && (extent.x == gate.w)) && (extent.y == metric_1.w)) && (pixel_5.x >= 0.0)) && (pixel_5.y >= 0.0)) && (pixel_5.x < extent.x)) && (pixel_5.y < extent.y)) && (gate.z >= 1.0)) && (px_1.x == input_px_1.x)) && (px_1.y == input_px_1.y));
            bool _e730 = ask;
            if (_e730) {
                uint width_2 = uint(gate.w);
                uint stride = uint(gate.z);
                uint x_8 = uint(pixel_5.x);
                uint y_3 = uint(pixel_5.y);
                int _e741 = row;
                float phase_1 = u0.at[(_e741 + 4)].w;
                if ((phase_1 > 0.0)) {
                    if ((phase_1 <= gate.z)) {
                        uint _e756 = (x_8 + (y_3 * 13u));
                        uint _e758 = ((y_3 * width_2) + (_e756 - width_2 * (_e756 / width_2)));
                        local_4 = ((_e758 - stride * (_e758 / stride)) == (uint(phase_1) - 1u));
                    } else {
                        local_4 = false;
                    }
                    bool _e765 = local_4;
                    ask = _e765;
                } else {
                    uint _e767 = ((y_3 * width_2) + x_8);
                    ask = ((_e767 - stride * (_e767 / stride)) == 0u);
                }
            }
            ivec2 _e774 = stored_at(base_4, px_1.xy, px_1.z);
            vec4 _e776 = texelFetch(tex6, _e774, 0);
            vec4 _e777 = unpacked(_e776);
            bool _e778 = ask;
            float _e781 = owner_before.x;
            float _e786 = owner_before.y;
            if ((((_e778 && (_e777.y == _e781)) && (_e777.z == _e786)) && (_e777.w == owner_1.w))) {
                bool _e796 = sound(_e777.x);
                local_5 = _e796;
            } else {
                local_5 = false;
            }
            bool _e798 = local_5;
            float _e799 = limit;
            if ((_e798 && (_e799 > 0.0))) {
                float _e805 = limit;
                bool _e806 = finite(_e805);
                local_6 = _e806;
            } else {
                local_6 = false;
            }
            bool _e808 = local_6;
            ask = _e808;
            int _e811 = row;
            vec4 _e815 = u0.at[(_e811 + 11)];
            int _e818 = row;
            vec4 _e822 = u0.at[(_e818 + 12)];
            int _e825 = row;
            vec4 _e829 = u0.at[(_e825 + 13)];
            int _e832 = row;
            vec4 _e836 = u0.at[(_e832 + 14)];
            int _e839 = row;
            vec4 _e843 = u0.at[(_e839 + 15)];
            int _e846 = row;
            vec4 _e850 = u0.at[(_e846 + 16)];
            int _e853 = row;
            vec4 _e857 = u0.at[(_e853 + 17)];
            int _e860 = row;
            vec4 _e864 = u0.at[(_e860 + 18)];
            int _e868 = row;
            vec4 _e872 = u0.at[(_e868 + 9)];
            View view = View(_e815, _e822, _e829, _e836, Inverse(_e843, _e850, _e857, _e864), _e872);
            int _e876 = row;
            vec4 _e880 = u0.at[(_e876 + 19)];
            int _e883 = row;
            vec4 _e887 = u0.at[(_e883 + 20)];
            int _e890 = row;
            vec4 _e894 = u0.at[(_e890 + 21)];
            int _e897 = row;
            vec4 _e901 = u0.at[(_e897 + 22)];
            int _e904 = row;
            vec4 _e908 = u0.at[(_e904 + 23)];
            int _e911 = row;
            vec4 _e915 = u0.at[(_e911 + 24)];
            int _e918 = row;
            vec4 _e922 = u0.at[(_e918 + 25)];
            int _e925 = row;
            vec4 _e929 = u0.at[(_e925 + 26)];
            int _e933 = row;
            vec4 _e937 = u0.at[(_e933 + 10)];
            View view_before = View(_e880, _e887, _e894, _e901, Inverse(_e908, _e915, _e922, _e929), _e937);
            int _e939 = row;
            int extra_1 = (_e939 + 27);
            int _e944 = row;
            vec4 _e948 = u0.at[(_e944 + 1)];
            int _e951 = row;
            vec4 _e955 = u0.at[(_e951 + 2)];
            int _e958 = row;
            vec4 _e962 = u0.at[(_e958 + 3)];
            int _e965 = row;
            vec4 _e969 = u0.at[(_e965 + 4)];
            int _e972 = row;
            vec4 _e976 = u0.at[(_e972 + 6)];
            int _e979 = row;
            vec4 _e983 = u0.at[(_e979 + 7)];
            Face _e990 = face_of(_e948, _e955, _e962, _e969, metric_1, _e976, _e983, vec3(0.0), vec3(0.0), vec3(0.0));
            face = _e990;
            Question _e992 = no_question();
            asks = _e992;
            Question _e994 = no_question();
            asks_before = _e994;
#if defined(NEMI_MACRO_FACES)
            {
                float _e1001 = u0.at[extra_1].w;
                count = int(_e1001);
#if defined(NEMI_MACRO_PAGED)
                {
                    vec4 _e1013 = from_page(tex7, 0);
                    header = _e1013;
                    vec4 _e1016 = from_page(tex7, 1);
                    cone = _e1016;
                    vec4 info_26_ = u0.at[extra_1];
                    vec4 header_27_ = header;
                    float limit_28_ = limit;
                    bool _e1023 = ask;
                    if (_e1023) {
                        if (((info_26_.x >= 3.0) && (info_26_.x <= 128.0))) {
                            bool _e1036 = whole(info_26_.x);
                            local_8 = _e1036;
                        } else {
                            local_8 = false;
                        }
                        bool _e1038 = local_8;
                        if (((((_e1038 && (info_26_.y == ((2.0 * info_26_.x) - 1.0))) && (info_26_.z == 64.0)) && (info_26_.w >= 1.0)) && (info_26_.w <= 28.0))) {
                            bool _e1062 = whole(info_26_.w);
                            local_9 = _e1062;
                        } else {
                            local_9 = false;
                        }
                        bool _e1064 = local_9;
                        if (_e1064) {
                            local_10 = (((2.0 + (10.0 * info_26_.x)) + (2.0 * info_26_.y)) <= (info_26_.z * info_26_.w));
                        } else {
                            local_10 = false;
                        }
                        bool _e1081 = local_10;
                        if ((_e1081 && (limit_28_ > 0.0))) {
                            bool _e1087 = finite(limit_28_);
                            local_11 = _e1087;
                        } else {
                            local_11 = false;
                        }
                        bool _e1089 = local_11;
                        local_7 = ((_e1089 && (header_27_.x == info_26_.x)) && (header_27_.y == info_26_.y));
                    } else {
                        local_7 = false;
                    }
                    bool _e1099 = local_7;
                    ask = _e1099;
                }
#else
                {
#if defined(NEMI_MACRO_LARGE)
                    {
                        float _e1105 = u0.at[extra_1].x;
                        count = int(_e1105);
                        bool _e1107 = ask;
                        int _e1108 = count;
                        int _e1112 = count;
                        if (((_e1107 && (_e1108 >= 3)) && (_e1112 <= 16))) {
                            int _e1118 = count;
                            float _e1124 = u0.at[extra_1].x;
                            local_12 = (float(_e1118) == _e1124);
                        } else {
                            local_12 = false;
                        }
                        bool _e1127 = local_12;
                        ask = _e1127;
                    }
#else
                    {
                        bool _e1128 = ask;
                        if (_e1128) {
                            float _e1135 = u0.at[extra_1].w;
                            if (!((_e1135 == 1.0))) {
                                float _e1145 = u0.at[extra_1].w;
                                local_14 = (_e1145 == 2.0);
                            } else {
                                local_14 = true;
                            }
                            bool _e1149 = local_14;
                            local_13 = _e1149;
                        } else {
                            local_13 = false;
                        }
                        bool _e1151 = local_13;
                        ask = _e1151;
                    }
#endif
                }
#endif
                bool loop_init_10 = true;
                while(true) {
                    if (!loop_init_10) {
                        int _e1674 = which;
                        which = (_e1674 + 1);
                    }
                    loop_init_10 = false;
                    int _e1157 = which;
                    if ((_e1157 < 2)) {
                    } else {
                        break;
                    }
                    {
                        bool _e1159 = ask;
                        if (!(_e1159)) {
                            break;
                        }
                        eye = view;
                        at_1 = pixel_5;
                        int _e1163 = which;
                        if ((_e1163 == 1)) {
                            eye = view_before;
                            at_1 = base_4;
                        }
                        vec2 _e1166 = at_1;
                        bool _e1168 = has_neighbours(_e1166, px_1.xy);
                        if (!(_e1168)) {
                            ask = false;
                            break;
                        }
                        taps = vec4[9](vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
                        Place _e1192 = no_place(-2);
                        middle = _e1192;
                        toward = vec3(0.0);
                        reserve = 0.0;
                        tap = 0;
                        bool loop_init_11 = true;
                        while(true) {
                            if (!loop_init_11) {
                                int _e1467 = tap;
                                tap = (_e1467 + 1);
                            }
                            loop_init_11 = false;
                            int _e1202 = tap;
)"
R"(                            if ((_e1202 < 9)) {
                            } else {
                                break;
                            }
                            {
                                int _e1204 = tap;
                                int _e1206 = (_e1204 + 4);
                                int i_8 = (_e1206 - 9 * (_e1206 / 9));
                                vec2 _e1209 = at_1;
                                vec2 there_2 = ((_e1209 + vec2((float((i_8 - 3 * (i_8 / 3))) - 0.5), (float((i_8 / 3)) - 0.5))) * px_1.xy);
                                View _e1224 = eye;
                                Ray _e1226 = ray_through(_e1224, there_2, p0_.x);
                                if (!(_e1226.good)) {
                                    ask = false;
                                    break;
                                }
                                Place _e1231 = no_place(-1);
                                found = _e1231;
#if defined(NEMI_MACRO_PAGED)
                                {
                                    View _e1234 = eye;
                                    vec4 _e1236 = header;
                                    vec4 _e1237 = cone;
                                    float _e1240 = limit;
                                    Place _e1241 = meet_page(_e1234, _e1226, tex7, _e1236, _e1237, there_2, px_1.xy, p0_.x, _e1240);
                                    found = _e1241;
                                }
#else
                                {
                                    int k_end32_ = count;
                                    k = 0;
                                    bool loop_init_12 = true;
                                    while(true) {
                                        if (!loop_init_12) {
                                            int _e1428 = k;
                                            k = (_e1428 + 1);
                                        }
                                        loop_init_12 = false;
                                        int _e1245 = k;
                                        if ((_e1245 < k_end32_)) {
                                        } else {
                                            break;
                                        }
                                        {
#if defined(NEMI_MACRO_LARGE)
                                            {
                                                int _e1250 = k;
                                                int r_6 = ((extra_1 + 1) + (_e1250 * 10));
                                                View _e1254 = eye;
                                                vec4 _e1258 = u0.at[r_6];
                                                vec4 _e1264 = u0.at[(r_6 + 1)];
                                                vec4 _e1270 = u0.at[(r_6 + 2)];
                                                vec4 _e1276 = u0.at[(r_6 + 3)];
                                                vec4 _e1282 = u0.at[(r_6 + 4)];
                                                vec4 _e1288 = u0.at[(r_6 + 5)];
                                                vec4 _e1294 = u0.at[(r_6 + 6)];
                                                vec4 _e1300 = u0.at[(r_6 + 7)];
                                                vec4 _e1307 = u0.at[(r_6 + 8)];
                                                vec4 _e1314 = u0.at[(r_6 + 9)];
                                                Face _e1316 = face_of(_e1258, _e1264, _e1270, _e1276, _e1282, _e1288, _e1294, _e1300.xyz, _e1307.xyz, _e1314.xyz);
                                                int _e1317 = k;
                                                Place _e1318 = found;
                                                float _e1321 = limit;
                                                Place _e1323 = meet(_e1254, _e1226, _e1316, _e1317, _e1318, there_2, px_1.xy, p0_.x, _e1321, 0.0);
                                                found = _e1323;
                                            }
#else
                                            {
                                                one = _e990;
                                                vec4 _e1329 = u0.at[extra_1];
                                                one.n0_ = _e1329.xyz;
                                                vec4 _e1337 = u0.at[(extra_1 + 1)];
                                                one.n1_ = _e1337.xyz;
                                                vec4 _e1345 = u0.at[(extra_1 + 2)];
                                                one.n2_ = _e1345.xyz;
                                                int _e1347 = k;
                                                if ((_e1347 == 1)) {
                                                    vec4 _e1355 = u0.at[(extra_1 + 3)];
                                                    vec4 _e1361 = u0.at[(extra_1 + 4)];
                                                    vec4 _e1367 = u0.at[(extra_1 + 5)];
                                                    vec4 _e1373 = u0.at[(extra_1 + 6)];
                                                    vec4 _e1379 = u0.at[(extra_1 + 7)];
                                                    vec4 _e1385 = u0.at[(extra_1 + 8)];
                                                    vec4 _e1391 = u0.at[(extra_1 + 9)];
                                                    vec4 _e1397 = u0.at[(extra_1 + 10)];
                                                    vec4 _e1404 = u0.at[(extra_1 + 11)];
                                                    vec4 _e1411 = u0.at[(extra_1 + 12)];
                                                    Face _e1413 = face_of(_e1355, _e1361, _e1367, _e1373, _e1379, _e1385, _e1391, _e1397.xyz, _e1404.xyz, _e1411.xyz);
                                                    one = _e1413;
                                                }
                                                View _e1414 = eye;
                                                Face _e1415 = one;
                                                int _e1416 = k;
                                                Place _e1417 = found;
                                                float _e1420 = limit;
                                                Place _e1422 = meet(_e1414, _e1226, _e1415, _e1416, _e1417, there_2, px_1.xy, p0_.x, _e1420, 0.0);
                                                found = _e1422;
                                            }
#endif
                                            int _e1424 = found.face;
                                            if ((_e1424 == -2)) {
                                                break;
                                            }
                                        }
                                    }
                                }
#endif
                                int _e1430 = tap;
                                if ((_e1430 == 0)) {
                                    int _e1433 = which;
                                    if ((_e1433 == 0)) {
                                        int _e1437 = found.face;
                                        number = _e1437;
                                    }
                                    Place _e1438 = found;
                                    middle = _e1438;
                                    toward = _e1226.toward;
                                }
                                int _e1441 = found.face;
                                int _e1445 = found.face;
                                int _e1446 = number;
                                if (((_e1441 < 0) || (_e1445 != _e1446))) {
                                    ask = false;
                                    break;
                                }
                                vec3 _e1452 = found.position;
                                float _e1454 = found.reserve;
                                taps[i_8] = vec4(_e1452, _e1454);
                                float _e1456 = reserve;
                                float _e1458 = found.reserve;
                                float _e1460 = found.cosine;
                                reserve = max(_e1456, (_e1458 / min(1.0, abs(_e1460))));
                            }
                        }
                        bool _e1469 = ask;
                        if (!(_e1469)) {
                            break;
                        }
                        wide = 0.0;
                        i_1 = 0;
                        bool loop_init_13 = true;
                        while(true) {
                            if (!loop_init_13) {
                                int _e1539 = i_1;
                                i_1 = (_e1539 + 1);
                            }
                            loop_init_13 = false;
                            int _e1476 = i_1;
                            if ((_e1476 < 9)) {
                            } else {
                                break;
                            }
                            {
                                int _e1478 = i_1;
                                if (((_e1478 - 3 * (_e1478 / 3)) < 2)) {
                                    float _e1483 = wide;
                                    int _e1484 = i_1;
                                    vec4 _e1486 = taps[_e1484];
                                    int _e1488 = i_1;
                                    vec4 _e1492 = taps[(_e1488 + 1)];
                                    int _e1496 = i_1;
                                    float _e1499 = taps[_e1496].w;
                                    int _e1501 = i_1;
                                    float _e1506 = taps[(_e1501 + 1)].w;
                                    wide = max(_e1483, ((length((_e1486.xyz - _e1492.xyz)) + _e1499) + _e1506));
                                }
                                int _e1509 = i_1;
                                if ((_e1509 < 6)) {
                                    float _e1512 = wide;
                                    int _e1513 = i_1;
                                    vec4 _e1515 = taps[_e1513];
                                    int _e1517 = i_1;
                                    vec4 _e1521 = taps[(_e1517 + 3)];
                                    int _e1525 = i_1;
                                    float _e1528 = taps[_e1525].w;
                                    int _e1530 = i_1;
                                    float _e1535 = taps[(_e1530 + 3)].w;
                                    wide = max(_e1512, ((length((_e1515.xyz - _e1521.xyz)) + _e1528) + _e1535));
                                }
                            }
                        }
                        int _e1541 = which;
                        if ((_e1541 == 0)) {
#if defined(NEMI_MACRO_PAGED)
                            {
                                int _e1546 = number;
                                Face _e1547 = face_in_page(tex7, _e1546);
                                face = _e1547;
                            }
#else
                            {
#if defined(NEMI_MACRO_LARGE)
                                {
                                    int _e1551 = number;
                                    int r_7 = ((extra_1 + 1) + (_e1551 * 10));
                                    vec4 _e1558 = u0.at[r_7];
                                    vec4 _e1564 = u0.at[(r_7 + 1)];
                                    vec4 _e1570 = u0.at[(r_7 + 2)];
                                    vec4 _e1576 = u0.at[(r_7 + 3)];
                                    vec4 _e1582 = u0.at[(r_7 + 4)];
                                    vec4 _e1588 = u0.at[(r_7 + 5)];
                                    vec4 _e1594 = u0.at[(r_7 + 6)];
                                    Face _e1601 = face_of(_e1558, _e1564, _e1570, _e1576, _e1582, _e1588, _e1594, vec3(0.0), vec3(0.0), vec3(0.0));
)"
R"(                                    face = _e1601;
                                }
#else
                                {
                                    int _e1602 = number;
                                    if ((_e1602 == 1)) {
                                        vec4 _e1610 = u0.at[(extra_1 + 3)];
                                        vec4 _e1616 = u0.at[(extra_1 + 4)];
                                        vec4 _e1622 = u0.at[(extra_1 + 5)];
                                        vec4 _e1628 = u0.at[(extra_1 + 6)];
                                        vec4 _e1634 = u0.at[(extra_1 + 7)];
                                        vec4 _e1640 = u0.at[(extra_1 + 8)];
                                        vec4 _e1646 = u0.at[(extra_1 + 9)];
                                        Face _e1653 = face_of(_e1610, _e1616, _e1622, _e1628, _e1634, _e1640, _e1646, vec3(0.0), vec3(0.0), vec3(0.0));
                                        face = _e1653;
                                    }
                                }
#endif
                            }
#endif
                        }
                        Face _e1654 = face;
                        Place _e1655 = middle;
                        vec3 _e1656 = toward;
                        float _e1657 = wide;
                        float _e1659 = middle.reserve;
                        float _e1661 = middle.cosine;
                        float _e1666 = reserve;
                        int _e1667 = graph;
                        Question _e1668 = asked(_e1654, _e1655, _e1656, _e1657, (_e1659 / min(1.0, abs(_e1661))), _e1666, _e1667);
                        ask = _e1668.good;
                        int _e1670 = which;
                        if ((_e1670 == 0)) {
                            asks = _e1668;
                        } else {
                            asks_before = _e1668;
                        }
                    }
                }
            }
#else
            {
                bool _e1676 = ask;
                if (_e1676) {
                    int _e1679 = row;
                    vec4 c1_1 = u0.at[(_e1679 + 7)];
                    int _e1686 = row;
                    vec4 c2_ = u0.at[(_e1686 + 8)];
                    Face _e1691 = face;
                    float _e1697 = limit;
                    int _e1698 = graph;
                    Question _e1699 = chart_question(view, _e1691, c1_1.zw, c2_.xy, c2_.zw, pixel_5, px_1.xy, p0_.x, _e1697, _e1698);
                    asks = _e1699;
                    bool _e1701 = asks.good;
                    ask = _e1701;
                    bool _e1702 = ask;
                    if (_e1702) {
                        Face _e1703 = face;
                        float _e1709 = limit;
                        int _e1710 = graph;
                        Question _e1711 = chart_question(view_before, _e1703, c1_1.zw, c2_.xy, c2_.zw, base_4, px_1.xy, p0_.x, _e1709, _e1710);
                        asks_before = _e1711;
                        bool _e1713 = asks_before.good;
                        ask = _e1713;
                    }
                }
            }
#endif
            bool _e1714 = ask;
            if (_e1714) {
                vec4 _e1716 = asks.chart;
                vec4 _e1718 = asks.toward;
                vec4 _e1720 = asks_before.chart;
                vec4 _e1722 = asks_before.toward;
                int _e1723 = graph;
                S1_Pair _e1724 = trace_both(_e1716, _e1718, _e1720, _e1722, _e1723);
                Question now_34_ = asks;
                Question before_35_ = asks_before;
                float limit_37_ = limit;
                if ((_e1724.same.x == 5.0)) {
                    local_15 = ((((_e1724.same.y + _e1724.same.z) + now_34_.reserve) + before_35_.reserve) <= min(_e1724.same.w, limit_37_));
                } else {
                    local_15 = false;
                }
                bool _e1748 = local_15;
                if (_e1748) {
                    Question _e1751 = asks;
                    Face _e1753 = face;
                    int _e1756 = graph;
                    bool _e1757 = gives_depth(view, _e1751, _e1724.now, _e1753, depth_6, pixel_5, px_1.xy, p0_.x, _e1756);
                    local_16 = _e1757;
                } else {
                    local_16 = false;
                }
                bool _e1759 = local_16;
                if (_e1759) {
                    Question _e1762 = asks_before;
                    Face _e1764 = face;
                    int _e1768 = graph;
                    bool _e1769 = gives_depth(view_before, _e1762, _e1724.before, _e1764, _e777.x, base_4, px_1.xy, p0_.x, _e1768);
                    local_17 = _e1769;
                } else {
                    local_17 = false;
                }
                bool _e1771 = local_17;
                if (_e1771) {
                    by_rays = 1.0;
                }
            }
        }
    }
#endif
    bool loop_init_14 = true;
    while(true) {
        if (!loop_init_14) {
            int _e1927 = i_2;
            i_2 = (_e1927 + 1);
        }
        loop_init_14 = false;
        int _e1781 = i_2;
        if ((_e1781 < 4)) {
        } else {
            break;
        }
        {
            bool _e1783 = is_graph;
            int _e1784 = i_2;
            if ((_e1783 && (_e1784 != 0))) {
                break;
            }
            int _e1788 = i_2;
            int _e1792 = i_2;
            vec2 step_1 = vec2(float((_e1788 - 2 * (_e1788 / 2))), float((_e1792 / 2)));
            vec2 q_8 = (((base_4 + step_1) + vec2(0.5)) * px_1.xy);
            if (((min(q_8.x, q_8.y) < 0.0) || (max(q_8.x, q_8.y) > 1.0))) {
                continue;
            }
            previous = vec4(0.0);
            old = vec4(0.0);
            bool _e1820 = is_graph;
            if (_e1820) {
                ivec2 _e1824 = stored_at(base_4, px_1.xy, px_1.z);
                vec4 _e1826 = texelFetch(tex1, _e1824, 0);
                previous = _e1826;
                ivec2 _e1830 = stored_at(base_4, px_1.xy, px_1.z);
                vec4 _e1832 = texelFetch(tex6, _e1830, 0);
                old = _e1832;
            } else {
                vec2 _e1836 = turned(q_8, px_1.z);
                vec4 _e1838 = textureLod(tex1, vec2(_e1836), 0.0);
                previous = _e1838;
                vec2 _e1842 = turned(q_8, px_1.z);
                vec4 _e1844 = textureLod(tex6, vec2(_e1842), 0.0);
                old = _e1844;
            }
            vec4 _e1845 = old;
            vec4 _e1846 = unpacked(_e1845);
            old = _e1846;
            float _e1848 = old.y;
            float _e1850 = owner_before.x;
            float _e1853 = old.z;
            float _e1855 = owner_before.y;
            float _e1859 = old.w;
            if (!((((_e1848 != _e1850) || (_e1853 != _e1855)) || (_e1859 != owner_1.w)))) {
                float _e1867 = old.x;
                bool _e1868 = sound(_e1867);
                local_18 = !(_e1868);
            } else {
                local_18 = true;
            }
            bool _e1871 = local_18;
            if (_e1871) {
                continue;
            }
            keep = 0.0;
            float _e1874 = by_rays;
            if ((_e1874 >= 0.0)) {
                float _e1877 = by_rays;
                keep = _e1877;
            } else {
                bool _e1878 = is_point;
                if (_e1878) {
                    float _e1880 = old.x;
                    bool _e1881 = same_depth(_e1880, expected);
                    if (_e1881) {
                        float _e1885 = old.x;
                        float _e1887 = limit;
                        Inverse _e1888 = inverse_before;
                        bool _e1889 = same_place(centre_2, q_8, depth_6, _e1885, p0_.x, _e1887, inverse_, _e1888);
                        local_19 = _e1889;
                    } else {
                        local_19 = false;
                    }
                    bool _e1891 = local_19;
                    if (_e1891) {
                        keep = 1.0;
                    }
                } else {
                    if (is_grid) {
                        float _e1894 = old.x;
                        bool _e1895 = same_depth(_e1894, depth_6);
                        if (_e1895) {
                            keep = 1.0;
                        }
                    } else {
                        float threshold = min(sun.x, 0.0001);
                        float _e1903 = old.x;
                        keep = (1.0 - smoothstep((threshold * 0.5), threshold, abs((_e1903 - expected))));
                    }
                }
            }
            vec2 part_4 = mix((vec2(1.0) - fraction), fraction, step_1);
            float _e1913 = keep;
            float w = ((_e1913 * part_4.x) * part_4.y);
            vec3 _e1918 = old_sum;
            vec4 _e1919 = previous;
            vec3 _e1921 = compressed(_e1919.xyz);
            old_sum = (_e1918 + (_e1921 * w));
            float _e1924 = weight_sum;
            weight_sum = (_e1924 + w);
        }
    }
    float _e1929 = weight_sum;
    if (!((_e1929 > 0.01))) {
        _fs2p_location0 = without;
        return;
    }
    vec3 _e1933 = old_sum;
    float _e1934 = weight_sum;
    vec3 _e1937 = lo;
    vec3 _e1938 = hi;
    vec3 old_color = clamp((_e1933 / vec3(_e1934)), _e1937, _e1938);
    float _e1940 = luma(old_color);
    vec3 _e1941 = current;
    float _e1942 = luma(_e1941);
    float off = (abs((_e1940 - _e1942)) / max(sigma, 0.015));
    float color_confidence = (1.0 - (sun.w * (jittered ? smoothstep(2.0, 5.0, off) : smoothstep(0.75, 3.0, off))));
    float moved = length(((velocity_3 - (jitter_3.xy - jitter_3.zw)) / max(px_1.xy, vec2(1e-6))));
    float _e1978 = far_depth;
    float _e1979 = near_depth;
    float edge_confidence = (1.0 - (((sun.w * 0.8) * smoothstep((sun.x * 0.5), (sun.x * 4.0), (_e1978 - _e1979))) * (jittered ? clamp((moved - 0.25), 0.0, 1.0) : 1.0)));
    vec4 _e1996 = textureLod(tex4, vec2(_e61), 0.0);
    float reactive = ((sun.z > 0.5) ? clamp(_e1996.x, 0.0, 1.0) : 0.0);
    weight = (p0_.z / (1.0 + (sun.y * moved)));
    float _e2013 = weight;
    weight = (_e2013 * (1.0 - (reactive * p0_.w)));
    float _e2019 = weight;
    float _e2020 = weight_sum;
    weight = (_e2019 * ((clamp(_e2020, 0.0, 1.0) * color_confidence) * edge_confidence));
    vec3 _e2027 = current;
    float _e2028 = weight;
    bool _e2029 = is_point;
    vec3 _e2036 = expanded(mix(_e2027, old_color, clamp(_e2028, 0.0, (_e2029 ? 0.25 : 0.98))));
    _fs2p_location0 = vec4(_e2036, depth_6);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#pragma clang fp reassociate(off) contract(off)
#define sqrt(x) metal::precise::sqrt(x)

struct S2_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct Now {
    float4 owner;
    float2 at;
    float2 pixel;
    float depth;
    bool direct;
};

struct Rows {
    float4 at[NEMI_MACRO_ROWS];
};

struct Face {
    float4 origin;
    float4 u;
    float4 v;
    float4 n;
    float2 metric;
    float2 a;
    float2 b;
    float2 c;
    float3 n0;
    float3 n1;
    float3 n2;
};

struct Question {
    float4 chart;
    float4 toward;
    float3 base;
    float3 world_toward;
    float reserve;
    bool good;
};

struct Place {
    float3 position;
    float2 uv;
    float cosine;
    float reserve;
    float far;
    int face;
};

struct Inverse {
    float4 a;
    float4 b;
    float4 c;
    float4 d;
};

struct View {
    float4 p0;
    float4 p1;
    float4 p2;
    float4 p3;
    Inverse back;
    float4 ray;
};

struct Ray {
    float4 middle;
    float3 toward;
    bool good;
};

struct S1_Hit {
    float4 hit;
    float4 normal;
};

struct S1_Pair {
    S1_Hit now;
    S1_Hit before;
    float4 same;
};

inline __attribute__((always_inline)) S2_Corner corner(float2 at) {
    return S2_Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

struct screen_vertex_in {
    float2 at [[attribute(0)]];
};

vertex S2_Corner vs_main(screen_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return corner(at);
}

inline __attribute__((always_inline)) bool sound(float depth) {
    return (depth >= 0.0f) && (depth < 1.0f);
}

inline __attribute__((always_inline)) bool whole(float x) {
    return floor(x) == x;
}

inline __attribute__((always_inline)) uint depth_bits(float d) {
    return as_type<uint>(select(d, 0.0f, d == 0.0f));
}

inline __attribute__((always_inline)) float2 turned(float2 at, float flip) {
    return float2(at.x, select(at.y, 1.0f - at.y, flip > 0.5f));
}

inline __attribute__((always_inline)) bool small_jitter(float2 phase, float2 texel) {
    return ((abs(phase.x) + abs(phase.y) > 0.0f) && (abs(phase.x) < 0.499f * texel.x)) && (abs(phase.y) < 0.499f * texel.y);
}

inline __attribute__((always_inline)) int2 stored_at(float2 pixel, float2 texel, float flip) {
    return int2(int(pixel.x), int(select(pixel.y, floor(1.0f / texel.y + 0.5f) - 1.0f - pixel.y, flip > 0.5f)));
}

inline __attribute__((always_inline)) bool same_depth(float a, float b) {
    if ((!sound(a)) || (!sound(b))) {
        return false;
    }
    uint x = depth_bits(a);
    uint y = depth_bits(b);
    return (max(x, y) - min(x, y)) <= 2u;
}

inline __attribute__((always_inline)) bool has_owner(float4 r, float depth) {
    return (((((((same_depth(r.x, depth) && ((((r.w == 1.0f) || (r.w == 2.0f)) || (r.w == 3.0f)) || (r.w == 4.0f))) && (r.y >= 0.0f)) && (r.y <= 65535.0f)) && (r.z >= 0.0f)) && (r.z <= 65535.0f)) && whole(r.y)) && whole(r.z)) && (r.y + r.z > 0.0f);
}

inline __attribute__((always_inline)) float4 no_owner() {
    return float4(1.0f, 0.0f, 0.0f, 0.0f);
}

inline __attribute__((always_inline)) float4 unpacked(float4 p) {
    bool known = ((((((((p.x >= 0.0f) && (p.x <= 2047.0f)) && (p.y >= 0.0f)) && (p.y <= 2047.0f)) && (p.z >= 0.0f)) && (p.z <= 1023.0f)) && (p.w >= 2.0f)) && (p.w <= 224.0f)) && (((p.w <= 65.0f) || ((p.w >= 129.0f) && (p.w <= 160.0f))) || (p.w >= 193.0f));
    if (((((!known) || (!whole(p.x))) || (!whole(p.y))) || (!whole(p.z))) || (!whole(p.w))) {
        return no_owner();
    }
    float d = as_type<float>((uint(p.x) | (uint(p.y) << 11)) | (uint(p.z) << 22));
    uint tag = uint(p.w);
    if (!sound(d)) {
        return no_owner();
    }
    if (tag >= 193u) {
        return float4(d, float(tag - 192u), 0.0f, 4.0f);
    }
    if (tag >= 129u) {
        return float4(d, float(tag - 128u), 0.0f, 3.0f);
    }
    return float4(d, float(tag >> 1), 0.0f, float(1u + (tag & 1u)));
}

inline __attribute__((always_inline)) bool same_owner(float4 a, float4 b) {
    return ((a.y == b.y) && (a.z == b.z)) && (a.w == b.w);
}

inline __attribute__((always_inline)) Now now_of(float2 s, float4 px, float4 input_px, float4 jitter, texture2d<float> depths, sampler depths_sampler, texture2d<float> owners, sampler owners_sampler) {
    float2 at = clamp(s + jitter.xy, px.xy * 0.5f, float2(1.0f) - px.xy * 0.5f);
    float depth = depths.sample(depths_sampler, turned(at, px.z), level(0.0f)).x;
    float2 pixel = floor(at / input_px.xy);
    float2 steady = floor(s / px.xy);
    bool direct = false;
    float4 owner = float4(0.0f);
    if (((((((px.w > 0.5f) && (input_px.w < 0.5f)) && (px.x == input_px.x)) && (px.y == input_px.y)) && (pixel.x == steady.x)) && (pixel.y == steady.y)) && small_jitter(jitter.xy, input_px.xy)) {
        float2 centre = (pixel + float2(0.5f)) * input_px.xy;
        float4 there = owners.read(uint2(stored_at(pixel, input_px.xy, px.z)));
        float depth_there = depths.sample(depths_sampler, turned(centre, px.z), level(0.0f)).x;
        if ((there.w == 4.0f) && has_owner(there, depth_there)) {
            direct = true;
            at = centre;
            depth = depth_there;
            owner = there;
        }
    }
    if (!direct) {
        owner = owners.sample(owners_sampler, turned(at, px.z), level(0.0f));
        if (input_px.w > 0.5f) {
            owner = unpacked(owner);
        }
    }
    bool good = has_owner(owner, depth) && ((owner.w != 4.0f) || direct);
    if (good && (!direct)) {
        float2 place = at / input_px.xy - float2(0.5f);
        float2 base = floor(place);
        float2 part = fract(place);
        for (int i = 0, i_end1 = 4; i < i_end1; i++) {
            float2 corner_var = float2(float(i % 2), float(i / 2));
            float2 weight = mix(float2(1.0f) - part, part, corner_var);
            if (weight.x * weight.y <= 1e-5f) {
                continue;
            }
            float2 tap = turned(clamp((base + corner_var + float2(0.5f)) * input_px.xy, input_px.xy * 0.5f, float2(1.0f) - input_px.xy * 0.5f), px.z);
            float4 other = owners.sample(owners_sampler, tap, level(0.0f));
            if (input_px.w > 0.5f) {
                other = unpacked(other);
            }
            if ((!has_owner(other, depths.sample(depths_sampler, tap, level(0.0f)).x)) || (!same_owner(other, owner))) {
                good = false;
            }
        }
    }
    if (good) {
        owner.x = depth;
    } else {
        owner = no_owner();
    }
    return Now{owner, at, pixel, depth, direct};
}

inline __attribute__((always_inline)) float luma(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
}

inline __attribute__((always_inline)) float3 compressed(float3 light) {
    float3 c = max(light, float3(0.0f));
    return c / (1.0f + luma(c));
}

inline __attribute__((always_inline)) float3 expanded(float3 c) {
    return c / max(1.0f - luma(c), 0.0001f);
}

inline __attribute__((always_inline)) bool finite(float x) {
    return abs(x) <= 3.4028235e38f;
}

inline __attribute__((always_inline)) Face face_of(float4 origin, float4 u, float4 v, float4 n, float4 metric, float4 c0, float4 c1, float3 n0, float3 n1, float3 n2) {
    return Face{origin, u, v, n, metric.xy, c0.xy, c0.zw, c1.xy, n0, n1, n2};
}

inline __attribute__((always_inline)) Question no_question() {
    return Question{float4(0.0f), float4(0.0f), float3(0.0f), float3(0.0f), 0.0f, false};
}

inline __attribute__((always_inline)) float4 from_page(texture2d<float> page, int i) {
    return page.read(uint2(int2(i % 64, i / 64)));
}

inline __attribute__((always_inline)) bool page_is_good(float4 info, float4 header, float limit) {
    return ((((((((((((info.x >= 3.0f) && (info.x <= 128.0f)) && whole(info.x)) && (info.y == (2.0f * info.x - 1.0f))) && (info.z == 64.0f)) && (info.w >= 1.0f)) && (info.w <= 28.0f)) && whole(info.w)) && (2.0f + 10.0f * info.x + 2.0f * info.y <= info.z * info.w)) && (limit > 0.0f)) && finite(limit)) && (header.x == info.x)) && (header.y == info.y);
}

inline __attribute__((always_inline)) bool has_neighbours(float2 pixel, float2 texel) {
    float2 size_ = floor(float2(1.0f) / texel + 0.5f);
    return (((pixel.x >= 1.0f) && (pixel.y >= 1.0f)) && (pixel.x + 1.0f < size_.x)) && (pixel.y + 1.0f < size_.y);
}

inline __attribute__((always_inline)) Place no_place(int face) {
    return Place{float3(0.0f), float2(0.0f), 0.0f, 0.0f, 0.0f, face};
}

inline __attribute__((always_inline)) bool finite3(float3 v) {
    return (finite(v.x) && finite(v.y)) && finite(v.z);
}

inline __attribute__((always_inline)) float3 ratio3(float3 a, float b) {
    return metal::precise::divide(a, float3(b));
}

inline __attribute__((always_inline)) float largest(float3 v) {
    return max(abs(v.x), max(abs(v.y), abs(v.z)));
}

inline __attribute__((always_inline)) float4 world_at(float2 uv, float depth, float zero_to_one, Inverse m) {
    float4 none = float4(0.0f, 0.0f, 0.0f, -1.0f);
    float3 clip = float3(uv * 2.0f - float2(1.0f), select(depth * 2.0f - 1.0f, depth, zero_to_one > 0.5f));
    float4 q = m.a * clip.x + m.b * clip.y + m.c * clip.z + m.d;
    if (!(((q.w > 1e-6f) && finite(q.w)) && finite3(q.xyz))) {
        return none;
    }
    float3 position = ratio3(q.xyz, q.w);
    float4 terms = abs(m.a * clip.x) + abs(m.b * clip.y) + abs(m.c * clip.z) + abs(m.d);
    float den = q.w - 1e-6f * terms.w;
    if (!(den > 1e-6f)) {
        return none;
    }
    float reserve = 2e-6f * (max(terms.x, max(terms.y, terms.z)) + largest(position) * terms.w) / den;
    if (!((reserve >= 0.0f) && finite(reserve))) {
        return none;
    }
    return float4(position, reserve);
}

inline __attribute__((always_inline)) float ratio(float a, float b) {
    return metal::precise::divide(a, float(b));
}

inline __attribute__((always_inline)) Ray ray_through(View v, float2 uv, float zero_to_one) {
    float4 middle = world_at(uv, 0.5f, zero_to_one, v.back);
    if (!(middle.w >= 0.0f)) {
        return Ray{middle, float3(0.0f), false};
    }
    if (v.ray.w >= 0.5f) {
        return Ray{middle, v.ray.xyz, true};
    }
    float3 d = v.ray.xyz - middle.xyz;
    float far = length(d);
    if (!((far > 1e-6f) && finite(far))) {
        return Ray{middle, float3(0.0f), false};
    }
    return Ray{middle, d * ratio(1.0f, far), true};
}

inline __attribute__((always_inline)) float eye_length(View v) {
    return select(length(v.ray.xyz), 0.0f, v.ray.w > 0.5f);
}

static __attribute__((noinline)) float near_plane(float4 header, float4 cone, View v, Ray ray) {
    float len = length(ray.toward);
    float steep = dot(ray.toward, cone.xyz) - len * cone.w - 1e-5f;
    float m = length(ray.middle.xyz);
    float eye = eye_length(v);
    float o = header.z;
    if (!((((((((((len >= 0.999f) && (len <= 1.001f)) && (steep >= 0.5f)) && (m <= 1.0f)) && (eye <= 1.0f)) && (o >= 0.0f)) && (o <= 1.001f)) && (header.w >= 0.0f)) && finite(header.w)) && (cone.w >= 0.0f))) {
        return -1.0f;
    }
    float far = m + 2.01f * (m + o) + 1e-6f;
    float reserve = (4.0f * ray.middle.w + 2e-6f * (m + far + o + eye)) / steep;
    float slack = 1.6e-5f * (0.001f + m + far + o + eye + header.w);
    if (!(((reserve >= 0.0f) && (slack >= 0.0f)) && (reserve + slack + 1e-7f < 5e-5f))) {
        return -1.0f;
    }
    return slack;
}

inline __attribute__((always_inline)) bool passes(float3 low, float3 high, Ray ray, float slack) {
    float3 half_size = (high - low) * 0.5f;
    float3 d = abs(ray.toward);
    float3 s = abs(cross((low + high) * 0.5f - ray.middle.xyz, ray.toward));
    float3 r = float3(half_size.y * d.z + half_size.z * d.y, half_size.z * d.x + half_size.x * d.z, half_size.x * d.y + half_size.y * d.x);
    return ((s.x > r.x + slack) || (s.y > r.y + slack)) || (s.z > r.z + slack);
}

inline __attribute__((always_inline)) Place on_plane(View v, Ray ray, Face f, float cosine) {
    float3 position = ray.middle.xyz - ray.toward * (dot(ray.middle.xyz - f.origin.xyz, f.n.xyz) / cosine);
    float3 offset = position - f.origin.xyz;
)"
R"(    return Place{position, float2(f.u.w, f.v.w) + float2(dot(offset, f.u.xyz), dot(offset, f.v.xyz)) / f.metric, cosine, 4.0f * ray.middle.w + 2e-6f * (length(ray.middle.xyz) + length(position) + length(f.origin.xyz) + eye_length(v)), select(length(v.ray.xyz - position), 1000000.0f, v.ray.w > 0.5f), -1};
}

inline __attribute__((always_inline)) bool finite2(float2 v) {
    return finite(v.x) && finite(v.y);
}

inline __attribute__((always_inline)) float side(float2 a, float2 b, float2 p) {
    float2 d = b - a;
    float2 q = p - a;
    return d.x * q.y - d.y * q.x;
}

inline __attribute__((always_inline)) bool inside(Face f, float2 a, float2 b, float2 c, float2 uv, float margin) {
    float2 o = float2(f.u.w, f.v.w);
    float2 ma = (a - o) * f.metric;
    float2 mb = (b - o) * f.metric;
    float2 mc = (c - o) * f.metric;
    float2 p = (uv - o) * f.metric;
    float area = side(ma, mb, mc);
    if (!(finite(area) && (area != 0.0f))) {
        return false;
    }
    float turn = select(-1.0f, 1.0f, area > 0.0f);
    float la = length(mb - ma);
    float lb = length(mc - mb);
    float lc = length(ma - mc);
    return (((((la > 0.0f) && (lb > 0.0f)) && (lc > 0.0f)) && (turn * side(ma, mb, p) > margin * la)) && (turn * side(mb, mc, p) > margin * lb)) && (turn * side(mc, ma, p) > margin * lc);
}

inline __attribute__((always_inline)) bool is_flat(Face f, float2 uv) {
    float area = side(f.a, f.b, f.c);
    if (!(finite(area) && (abs(area) > 1e-8f))) {
        return false;
    }
    float wa = side(f.b, f.c, uv) / area;
    float wb = side(f.c, f.a, uv) / area;
    float wc = 1.0f - wa - wb;
    if (!((((((wa >= 0.0f) && (wb >= 0.0f)) && (wc >= 0.0f)) && (wa <= 1.0f)) && (wb <= 1.0f)) && (wc <= 1.0f))) {
        return false;
    }
    float3 n = f.n0 * wa + f.n1 * wb + f.n2 * wc;
    float len = length(n);
    return ((len > 1e-6f) && finite(len)) && (dot(f.n.xyz, n / len) >= 0.995f);
}

inline __attribute__((always_inline)) bool seen_at(float4 there, float2 uv, float2 texel) {
    float2 error = abs(there.xy - uv) / texel;
    return ((there.w == 1.0f) && (error.x <= 0.002f)) && (error.y <= 0.002f);
}

inline __attribute__((always_inline)) float4 projected(View v, float3 p, float zero_to_one) {
    float4 none = float4(0.0f, 0.0f, 1.0f, 0.0f);
    float4 clip = v.p0 * p.x + v.p1 * p.y + v.p2 * p.z + v.p3;
    if (!(((clip.w > 1e-6f) && finite(clip.w)) && finite3(clip.xyz))) {
        return none;
    }
    float2 uv = clip.xy / clip.w * 0.5f + 0.5f;
    float z = ratio(clip.z, clip.w);
    float depth = select(z * 0.5f + 0.5f, z, zero_to_one > 0.5f);
    if (!(finite2(uv) && sound(depth))) {
        return none;
    }
    return float4(uv, depth, 1.0f);
}

static __attribute__((noinline)) Place meet(View v, Ray ray, Face f, int number, Place found, float2 uv, float2 texel, float zero_to_one, float limit, float slack) {
    float cosine = dot(ray.toward, f.n.xyz);
    if (!(abs(cosine) > 1e-5f)) {
        return no_place(-2);
    }
    Place p = on_plane(v, ray, f, cosine);
    float reserve = p.reserve / min(1.0f, abs(cosine));
    if ((((!finite3(p.position)) || (!finite2(p.uv))) || (!finite(reserve))) || (!(reserve >= 0.0f))) {
        return no_place(-2);
    }
#if defined(NEMI_MACRO_PAGED)
    {
        if (!(reserve + slack + 1e-7f < 5e-5f)) {
            return no_place(-2);
        }
    }
#endif
    float margin = reserve + 1e-7f;
    if (!inside(f, f.a, f.b, f.c, p.uv, -margin)) {
        return found;
    }
    if ((((found.face >= 0) || (!((reserve < limit * 0.25f) && (cosine >= 0.8f)))) || (!inside(f, f.a, f.b, f.c, p.uv, margin))) || (!is_flat(f, p.uv))) {
        return no_place(-2);
    }
    if ((!seen_at(projected(v, p.position, zero_to_one), uv, texel)) || (!((p.far > 0.0f) && finite(p.far)))) {
        return no_place(-2);
    }
    p.face = number;
    return p;
}

inline __attribute__((always_inline)) Face face_in_page(texture2d<float> page, int number) {
    int i = 2 + number * 10;
    return face_of(from_page(page, i), from_page(page, i + 1), from_page(page, i + 2), from_page(page, i + 3), from_page(page, i + 4), from_page(page, i + 5), from_page(page, i + 6), from_page(page, i + 7).xyz, from_page(page, i + 8).xyz, from_page(page, i + 9).xyz);
}

inline __attribute__((always_inline)) Place meet_page(View v, Ray ray, texture2d<float> page, float4 header, float4 cone, float2 uv, float2 texel, float zero_to_one, float limit) {
    float slack = near_plane(header, cone, v, ray);
    if (!(slack >= 0.0f)) {
        return no_place(-2);
    }
    int faces = int(header.x);
    int nodes = int(header.y);
    Place found = no_place(-1);
    int node = 0;
    int leaves = 0;
    for (int visit = 0, visit_end2 = 64; visit < visit_end2; visit++) {
        if (node == nodes) {
            break;
        }
        float4 a = from_page(page, 2 + 10 * faces + 2 * node);
        float4 b = from_page(page, 3 + 10 * faces + 2 * node);
        if (!(((((((((a.w > float(node)) && (a.w <= float(nodes))) && whole(a.w)) && (b.w >= 0.0f)) && (b.w <= float(faces))) && whole(b.w)) && (a.x <= b.x)) && (a.y <= b.y)) && (a.z <= b.z))) {
            return no_place(-2);
        }
        if ((!finite3(a.xyz)) || (!finite3(b.xyz))) {
            return no_place(-2);
        }
        int skip = int(a.w);
        if (passes(a.xyz, b.xyz, ray, slack)) {
            node = skip;
            continue;
        }
        if (b.w == 0.0f) {
            if (skip <= node + 2) {
                return no_place(-2);
            }
            node += 1;
            continue;
        }
        leaves += 1;
        if ((skip != (node + 1)) || (leaves > 16)) {
            return no_place(-2);
        }
        int number = int(b.w) - 1;
        node = skip;
        found = meet(v, ray, face_in_page(page, number), number, found, uv, texel, zero_to_one, limit, slack);
        if (found.face == (-2)) {
            return found;
        }
    }
    if (node != nodes) {
        return no_place(-2);
    }
    return found;
}

inline __attribute__((always_inline)) float4 relief_size(int rl_size_of) {
    /*relief_size*/
}

inline __attribute__((always_inline)) bool good_ray(float4 q, float4 d, int graph) {
    float4 size_ = relief_size(graph);
    float norm = dot(d.xyz, d.xyz);
    return (((((((finite2(q.xy) && finite2(q.zw)) && (q.z >= 0.0f)) && (q.w > 0.0f)) && finite(norm)) && (abs(norm - 1.0f) <= 0.001f)) && (d.w == 0.0f)) && (abs(q.x) * size_.z < 65536.0f)) && (abs(q.y) * size_.w < 65536.0f);
}

inline __attribute__((always_inline)) float4 relief_limits(int rl_limits_of) {
    /*relief_limits*/
}

inline __attribute__((always_inline)) float footprint_of(float4 q, float4 d, float far, int graph) {
    float4 size_ = relief_size(graph);
    return max(q.z, max(abs(q.x) * size_.x + abs(d.x) * far, abs(q.y) * size_.y + abs(d.y) * far) * 2.3841858e-7f);
}

inline __attribute__((always_inline)) float shows(float fp, float cosine, int graph) {
    if (!((fp >= 0.0f) && (fp <= 3.4028235e38f))) {
        return 0.0f;
    }
    float4 limits = relief_limits(graph);
    float part = 1.0f;
    if (limits.w < 0.5f) {
        if (limits.z <= 0.0f) {
            return 0.0f;
        }
        if (fp > 0.0f) {
            part = smoothstep(1.0f, 3.0f, limits.z / fp);
        }
    }
    return smoothstep(0.6f, 0.8f, cosine) * part;
}

inline __attribute__((always_inline)) bool fine_enough(float4 q, float4 d, int graph) {
    if (d.z < 0.8f) {
        return false;
    }
    float4 limits = relief_limits(graph);
    float fp = footprint_of(q, d, min(limits.x / d.z, q.w), graph);
    return ((finite(fp) && (limits.y > 0.0f)) && (fp <= limits.y)) && (shows(fp, d.z, graph) == 1.0f);
}

inline __attribute__((always_inline)) Question asked(Face f, Place p, float3 toward, float wide, float reserve, float extra, int graph) {
    float4 chart = float4(p.uv, wide, p.far);
    float4 way = float4(dot(toward, f.u.xyz), dot(toward, f.v.xyz), dot(toward, f.n.xyz), 0.0f);
    bool good = good_ray(chart, way, graph) && fine_enough(chart, way, graph);
#if defined(NEMI_MACRO_FACES)
    {
        chart = float4(p.uv, wide + 2.0f * extra, p.far);
        good = (good && good_ray(chart, way, graph)) && fine_enough(chart, way, graph);
    }
#endif
    return Question{chart, way, p.position, toward, reserve, good};
}

static __attribute__((noinline)) Question chart_question(View v, Face f, float2 second_a, float2 second_b, float2 second_c, float2 pixel, float2 texel, float zero_to_one, float limit, int graph) {
    if (!has_neighbours(pixel, texel)) {
        return no_question();
    }
    float4 taps[9];
    for (int i_3 = 0; i_3 < 9; i_3++) { taps[i_3] = float4(0.0f); }
    Place centre = no_place(-2);
    float3 toward = float3(0.0f);
    bool in_first = f.origin.w >= 1.0f;
    bool in_second = f.origin.w == 2.0f;
    for (int i = 0, i_end4 = 9; i < i_end4; i++) {
        float2 uv = (pixel + float2(float(i % 3) - 0.5f, float(i / 3) - 0.5f)) * texel;
        Ray ray = ray_through(v, uv, zero_to_one);
        if (!ray.good) {
            return no_question();
        }
        float cosine = dot(ray.toward, f.n.xyz);
        if (!(cosine >= 0.8f)) {
            return no_question();
        }
        Place p = on_plane(v, ray, f, cosine);
        if (((!finite3(p.position)) || (!finite2(p.uv))) || (!((((p.far > 0.0f) && finite(p.far)) && (p.reserve >= 0.0f)) && (p.reserve < limit * 0.25f)))) {
            return no_question();
        }
        if (!seen_at(projected(v, p.position, zero_to_one), uv, texel)) {
            return no_question();
        }
        taps[i] = float4(p.position, p.reserve);
        if (i == 4) {
            centre = p;
            toward = ray.toward;
        }
        if (in_first) {
            in_first = inside(f, f.a, f.b, f.c, p.uv, p.reserve + 1e-7f);
        }
        if (in_second) {
            in_second = inside(f, second_a, second_b, second_c, p.uv, p.reserve + 1e-7f);
        }
    }
    if ((!in_first) && (!in_second)) {
        return no_question();
    }
    float wide = 0.0f;
    for (int i = 0, i_end5 = 9; i < i_end5; i++) {
        if ((i % 3) < 2) {
            wide = max(wide, length(taps[i].xyz - taps[i + 1].xyz) + taps[i].w + taps[i + 1].w);
        }
        if (i < 6) {
            wide = max(wide, length(taps[i].xyz - taps[i + 3].xyz) + taps[i].w + taps[i + 3].w);
        }
    }
    return asked(f, centre, toward, wide, centre.reserve, 0.0f, graph);
}

inline __attribute__((always_inline)) S1_Hit missed(float status, int steps) {
    return S1_Hit{float4(0.0f, status, float(steps), 0.0f), float4(0.0f, 0.0f, 1.0f, 0.0f)};
}

inline __attribute__((always_inline)) float morph_fract(float x) {
    return x - floor(x);
}

inline __attribute__((always_inline)) uint morph_mixed(uint a) {
    uint x = a;
    x = (x ^ (x >> 16)) * 2146121005u;
    x = (x ^ (x >> 15)) * 2221713035u;
    return x ^ (x >> 16);
}

inline __attribute__((always_inline)) int morph_wrapped(int x, int n) {
    return ((x % n) + n) % n;
}

inline __attribute__((always_inline)) float morph_random(int x, int y, int period_u, int period_v, uint seed, uint channel) {
    uint h = morph_mixed(((seed ^ morph_mixed(uint(morph_wrapped(x, period_u)))) ^ morph_mixed(uint(morph_wrapped(y, period_v)) ^ 2839729435u)) ^ morph_mixed(channel));
    return float(h >> 8) * (1.0f / 16777215.0f);
}

inline __attribute__((always_inline)) float morph_field(float2 uv, int kind, int period_u, int period_v, float width, float jitter, float density, uint seed, bool along_u, float fade) {
    float x = morph_fract(uv.x) * float(period_u);
    float y = morph_fract(uv.y) * float(period_v);
    if (fade <= 0.0f) {
        return 0.0f;
    }
    int ix = int(floor(x));
    int iy = int(floor(y));
    float fx = x - float(ix);
    float fy = y - float(iy);
    float mask = 0.0f;
    if (((kind == 1) || (kind == 3)) || (kind == 7)) {
        float along = select(y, x, along_u);
        float across = select(x, y, along_u);
)"
R"(        int row = int(floor(across));
        for (int k = (-1), k_end6 = 2; k < k_end6; k++) {
            int r = row + k;
            int a = select(r, 0, along_u);
            int b = select(0, r, along_u);
            if ((density < 1.0f) && (morph_random(a, b, period_u, period_v, seed, 0u) >= density)) {
                continue;
            }
            float center = float(r) + 0.5f + (morph_random(a, b, period_u, period_v, seed, 1u) - 0.5f) * jitter * 0.5f;
            float wave = abs(morph_fract(along) - 0.5f) * 2.0f;
            float shift = 0.0f;
            if (kind == 3) {
                shift = 0.35f * wave;
            }
            if (kind == 1) {
                shift = 0.12f * jitter * wave;
            }
            float ridge = 1.0f - smoothstep(0.0f, width, abs(across - center - shift));
            if (kind == 3) {
                ridge = max(ridge, (1.0f - smoothstep(0.0f, width * 0.65f, abs(across - center + shift))) * 0.75f);
            }
            if (kind == 7) {
                int part = int(floor(along));
                float long_ = 0.24f + 0.24f * morph_random(select(r, part, along_u), select(part, r, along_u), period_u, period_v, seed, 2u);
                ridge *= 1.0f - smoothstep(long_ * 0.65f, long_, abs(morph_fract(along) - 0.5f));
            }
            mask = max(mask, ridge);
        }
    } else {
        float first = 10.0f;
        float second = 10.0f;
        int reach = select(1, 0, ((kind != 2) && (kind != 4)) && (width + jitter * 0.25f < 0.5f));
        for (int dy = (-reach), dy_end7 = (reach + 1); dy < dy_end7; dy++) {
            for (int dx = (-reach), dx_end8 = (reach + 1); dx < dx_end8; dx++) {
                int a = ix + dx;
                int b = iy + dy;
                float cx = float(dx) + 0.5f + (morph_random(a, b, period_u, period_v, seed, 1u) - 0.5f) * jitter * 0.5f - fx;
                float cy = float(dy) + 0.5f + (morph_random(a, b, period_u, period_v, seed, 2u) - 0.5f) * jitter * 0.5f - fy;
                float d = sqrt(cx * cx + cy * cy);
                if (d < first) {
                    second = first;
                    first = d;
                } else {
                    second = min(second, d);
                }
                if ((kind == 2) || (kind == 4)) {
                    continue;
                }
                if ((density < 1.0f) && (morph_random(a, b, period_u, period_v, seed, 0u) >= density)) {
                    continue;
                }
                float radius = width * (0.6f + 0.4f * morph_random(a, b, period_u, period_v, seed, 3u));
                float q = d / radius;
                float shape = sqrt(max(0.0f, 1.0f - q * q));
                if (kind == 6) {
                    shape = max(0.0f, 1.0f - (abs(cx) + abs(cy)) / radius);
                }
                if (kind == 5) {
                    shape = max(0.0f, 1.0f - q * q);
                }
                mask = max(mask, shape * (0.55f + 0.45f * morph_random(a, b, period_u, period_v, seed, 4u)));
            }
        }
        if ((kind == 2) || (kind == 4)) {
            float inside_var = smoothstep(0.0f, width, max(0.0f, second - first));
            mask = select(1.0f - inside_var, inside_var, kind == 2) * density;
        }
    }
    return clamp(mask * fade, 0.0f, 1.0f);
}

inline __attribute__((always_inline)) float2 relief_morph(float2 uv, float2 radius, float footprint, int kind, int period_u, int period_v, float width, float jitter, float density, uint seed, bool along_u, float feature) {
    float fade = 1.0f;
    if (footprint > 0.0f) {
        fade = smoothstep(1.0f, 3.0f, feature / footprint);
    }
    float v = morph_field(uv, kind, period_u, period_v, width, jitter, density, seed, along_u, fade);
    float dx = abs(radius.x) * float(period_u);
    float dy = abs(radius.y) * float(period_v);
    float d = sqrt(dx * dx + dy * dy);
    float r = 0.6f * width;
    float e = 5.0f * d / width + 20.0f * d;
    if (kind == 0) {
        float squared = min(1.0f, 2.0f * d / r);
        e = sqrt(squared);
        if (v > 0.0f) {
            e = min(e, squared * fade / v);
        }
    } else {
        if (kind == 5) {
            e = 2.0f * d / r;
        } else if (kind == 6) {
            e = 1.414214f * d / r;
        } else if ((kind == 2) || (kind == 4)) {
            e = 3.0f * d / width;
        }
    }
    return float2(v, min(1.0f, e) * fade);
}

inline __attribute__((always_inline)) float2 relief(float2 rl_uv, float2 rl_radius, float rl_footprint, int rl_graph) {
    /*relief*/ // relief_morph
}

inline __attribute__((always_inline)) float height(float2 uv, float fp, int graph) {
    return (2.0f * relief(uv, float2(0.0f), fp, graph).x - 1.0f) * relief_limits(graph).x;
}

inline __attribute__((always_inline)) float above(float2 base, float2 velocity, float t, float z, float fp, int graph) {
    return height(base + velocity * t, fp, graph) - t * z;
}

inline __attribute__((always_inline)) S1_Hit contact(float2 base, float2 velocity, float z, float fp, float max_ray, float t, float status, int steps, float span, int graph) {
    if (!((t > 0.0f) && (t < max_ray))) {
        return missed(3.0f, steps);
    }
    float finest = relief_limits(graph).y;
    float2 uv = base + velocity * t;
    float step_ = max(finest * 0.01f, min(fp * 0.25f, finest * 0.25f));
    float2 d = float2(step_) / relief_size(graph).xy;
    float hx = (height(uv + float2(d.x, 0.0f), fp, graph) - height(uv - float2(d.x, 0.0f), fp, graph)) / (2.0f * step_);
    float hy = (height(uv + float2(0.0f, d.y), fp, graph) - height(uv - float2(0.0f, d.y), fp, graph)) / (2.0f * step_);
    float3 n = normalize(float3(-hx, -hy, 1.0f));
    if (!finite3(n)) {
        return missed(3.0f, steps);
    }
    return S1_Hit{float4(t, status, float(steps), abs(above(base, velocity, t, z, fp, graph))), float4(n, span)};
}

static __attribute__((noinline)) S1_Hit trace(float4 q, float4 d, int graph) {
    float4 limits = relief_limits(graph);
    float4 size_ = relief_size(graph);
    float norm = dot(d.xyz, d.xyz);
    if (((((((!finite2(q.xy)) || (!finite2(q.zw))) || (q.z < 0.0f)) || (q.w <= 0.0f)) || (!finite(norm))) || (abs(norm - 1.0f) > 0.001f)) || (d.w != 0.0f)) {
        return missed(0.0f, 0);
    }
    if ((abs(q.x) * size_.z >= 65536.0f) || (abs(q.y) * size_.w >= 65536.0f)) {
        return missed(0.0f, 0);
    }
    if (d.z < 0.6f) {
        return missed(1.0f, 0);
    }
    float bound = limits.x;
    float near = max(1e-12f, bound * 0.0005f);
    float far = min(bound / d.z, q.w);
    if (!(far > near)) {
        return missed(1.0f, 0);
    }
    float2 velocity = d.xy / size_.xy;
    if ((abs(velocity.x) * far * size_.z >= 4096.0f) || (abs(velocity.y) * far * size_.w >= 4096.0f)) {
        return missed(3.0f, 0);
    }
    float2 base = float2(morph_fract(q.x), morph_fract(q.y));
    float fp = footprint_of(q, d, far, graph);
    float2 stack[24];
    for (int i_9 = 0; i_9 < 24; i_9++) { stack[i_9] = float2(0.0f); }
    stack[0] = float2(near, far);
    int top = 1;
    int steps = 0;
    while ((top != 0) && (steps < 128)) {
        top -= 1;
        steps += 1;
        float2 part = stack[top];
        float span = part.y - part.x;
        float mid = part.x + 0.5f * span;
        float2 f = relief(base + velocity * mid, abs(velocity) * span * 0.5f, fp, graph);
        float upper = (2.0f * min(1.0f, f.x + f.y) - 1.0f) * bound;
        float lower = (2.0f * max(0.0f, f.x - f.y) - 1.0f) * bound;
        float rounding = bound * 1e-5f;
        if ((upper + rounding < part.x * d.z) || (lower - rounding > part.y * d.z)) {
            continue;
        }
        if (span <= near) {
            float a = above(base, velocity, part.x, d.z, fp, graph);
            float b = above(base, velocity, part.y, d.z, fp, graph);
            if (((a >= 0.0f) && (b <= 0.0f)) || ((a <= 0.0f) && (b >= 0.0f))) {
                float t = part.y;
                if (a != b) {
                    t = part.x + span * clamp(a / (a - b), 0.0f, 1.0f);
                }
                return contact(base, velocity, d.z, fp, q.w, t, 2.0f, steps, span, graph);
            }
            float m = above(base, velocity, mid, d.z, fp, graph);
            float best = part.y;
            float e = abs(b);
            if (abs(m) < e) {
                best = mid;
                e = abs(m);
            }
            if (abs(a) < e) {
                best = part.x;
                e = abs(a);
            }
            if (e <= near * d.z) {
                return contact(base, velocity, d.z, fp, q.w, best, 4.0f, steps, span, graph);
            }
            return missed(3.0f, steps);
        }
        if (((top + 2 > 24) || (mid == part.x)) || (mid == part.y)) {
            return missed(3.0f, steps);
        }
        stack[top] = float2(part.x, mid);
        stack[top + 1] = float2(mid, part.y);
        top += 2;
    }
    return missed(select(1.0f, 3.0f, top != 0), steps);
}

inline __attribute__((always_inline)) bool sure(S1_Hit r, int graph) {
    float bound = relief_limits(graph).x;
    return (((((((((r.hit.y == 2.0f) && finite(r.hit.x)) && (r.hit.x > 0.0f)) && (r.hit.z >= 1.0f)) && (r.hit.z <= 128.0f)) && (r.hit.w >= 0.0f)) && (r.hit.w <= bound * 0.001f)) && (r.normal.w > 0.0f)) && (r.normal.w <= max(1e-12f, bound * 0.0005f))) && finite3(r.normal.xyz);
}

inline __attribute__((always_inline)) S1_Pair trace_both(float4 a, float4 da, float4 b, float4 db, int graph) {
    S1_Pair r = S1_Pair{missed(0.0f, 0), missed(0.0f, 0), float4(0.0f)};
    if ((!good_ray(a, da, graph)) || (!good_ray(b, db, graph))) {
        return r;
    }
    r.same = float4(1.0f, 0.0f, 0.0f, 0.0f);
    if ((!fine_enough(a, da, graph)) || (!fine_enough(b, db, graph))) {
        return r;
    }
    r.now = trace(a, da, graph);
    r.same = float4(2.0f, 0.0f, 0.0f, 0.0f);
    if (!sure(r.now, graph)) {
        return r;
    }
    r.before = trace(b, db, graph);
    r.same = float4(3.0f, 0.0f, 0.0f, 0.0f);
    if (!sure(r.before, graph)) {
        return r;
    }
    float ta = r.now.hit.x;
    float tb = r.before.hit.x;
    float2 m = relief_size(graph).xy;
    float3 delta = float3((b.x - a.x) * m.x + db.x * tb - da.x * ta, (b.y - a.y) * m.y + db.y * tb - da.y * ta, db.z * tb - da.z * ta);
    float largest_var = max((abs(a.x) + abs(b.x)) * m.x, (abs(a.y) + abs(b.y)) * m.y);
    float reserve = r.now.normal.w + r.before.normal.w + 2e-6f * (largest_var + ta + tb);
    float apart = length(delta);
    float limit = min(5e-5f, relief_limits(graph).y / 64.0f);
    bool agree = (((finite(apart) && finite(reserve)) && (limit > 0.0f)) && (apart + reserve <= limit)) && (dot(r.now.normal.xyz, r.before.normal.xyz) >= 0.99f);
    r.same = float4(select(4.0f, 5.0f, agree), apart, reserve, limit);
    return r;
}

inline __attribute__((always_inline)) bool same_relief(Question now, Question before, S1_Pair pair, float limit) {
    return (pair.same.x == 5.0f) && (pair.same.y + pair.same.z + now.reserve + before.reserve <= min(pair.same.w, limit));
}

inline __attribute__((always_inline)) bool gives_depth(View v, Question q, S1_Hit hit, Face f, float actual, float2 pixel, float2 texel, float zero_to_one, int graph) {
    if (!sure(hit, graph)) {
        return false;
    }
#if defined(NEMI_MACRO_FACES)
    {
        float2 uv = q.chart.xy + q.toward.xy * hit.hit.x / relief_size(graph).xy;
        if ((!finite2(uv)) || (!inside(f, f.a, f.b, f.c, uv, q.reserve + hit.normal.w + 1e-7f))) {
            return false;
        }
    }
#endif
    float4 there = projected(v, q.base + q.world_toward * hit.hit.x, zero_to_one);
    return seen_at(there, (pixel + float2(0.5f)) * texel, texel) && (there.z == actual);
}

inline __attribute__((always_inline)) float depth_far(float d) {
    return as_type<float>(min(depth_bits(d) + 2u, uint(1065353216)));
}

inline __attribute__((always_inline)) float depth_near(float d) {
    uint bits = depth_bits(d);
    if (bits > 2u) {
)"
R"(        return as_type<float>(bits - 2u);
    }
    return 0.0f;
}

inline __attribute__((always_inline)) bool same_place(float2 uv, float2 uv_before, float depth, float depth_before, float zero_to_one, float limit, Inverse m, Inverse m_before) {
    if (((!(limit > 0.0f)) || (!sound(depth))) || (!sound(depth_before))) {
        return false;
    }
    float depth_max = depth_far(depth);
    float before_max = depth_far(depth_before);
    if (!((depth_max < 1.0f) && (before_max < 1.0f))) {
        return false;
    }
    float4 now = world_at(uv, depth, zero_to_one, m);
    float4 old = world_at(uv_before, depth_before, zero_to_one, m_before);
    float4 now0 = world_at(uv, depth_near(depth), zero_to_one, m);
    float4 now1 = world_at(uv, depth_max, zero_to_one, m);
    float4 old0 = world_at(uv_before, depth_near(depth_before), zero_to_one, m_before);
    float4 old1 = world_at(uv_before, before_max, zero_to_one, m_before);
    if ((((((now.w < 0.0f) || (old.w < 0.0f)) || (now0.w < 0.0f)) || (now1.w < 0.0f)) || (old0.w < 0.0f)) || (old1.w < 0.0f)) {
        return false;
    }
    float unsure = max(length(now0.xyz - now.xyz), length(now1.xyz - now.xyz)) + max(length(old0.xyz - old.xyz), length(old1.xyz - old.xyz));
    float rounding = max(largest(now.xyz), largest(old.xyz)) * 1e-6f + 2.0f * (now.w + old.w) + max(now0.w, now1.w) + max(old0.w, old1.w);
    return length(now.xyz - old.xyz) + unsure + rounding <= limit;
}

fragment float4 fs_main(S2_Corner corner_var [[stage_in]], constant Rows& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> before [[texture(1)]], sampler before_sampler [[sampler(1)]], texture2d<float> depths [[texture(3)]], sampler depths_sampler [[sampler(3)]], texture2d<float> cover [[texture(4)]], sampler cover_sampler [[sampler(4)]], texture2d<float> owners [[texture(5)]], sampler owners_sampler [[sampler(5)]], texture2d<float> owners_before [[texture(6)]], sampler owners_before_sampler [[sampler(6)]]
#if (defined(NEMI_MACRO_FACES)) && (defined(NEMI_MACRO_PAGED)) && (defined(NEMI_MACRO_PAIR))
    , texture2d<float> page [[texture(7)]]
#endif
    ) {
    float4 px = u.at[0];
    float4 p0 = u.at[1];
    float4 sun = u.at[2];
    Inverse inverse = Inverse{u.at[3], u.at[4], u.at[5], u.at[6]};
    float4 jitter = u.at[11];
    float4 input_px = u.at[12];
    bool jittered = abs(jitter.x) + abs(jitter.y) + abs(jitter.z) + abs(jitter.w) > 0.0f;
    Now now = now_of(corner_var.at, px, input_px, jitter, depths, depths_sampler, owners, owners_sampler);
    float4 owner = now.owner;
    float depth = now.depth;
    float2 uv = turned(now.at, px.z);
    float3 current = compressed(picture.sample(picture_sampler, uv, level(0.0f)).xyz);
    if (now.direct && (owner.w > 0.0f)) {
        current = compressed(picture.read(uint2(stored_at(now.pixel, input_px.xy, px.z))).xyz);
    }
    float3 lo = current;
    float3 hi = current;
    float3 sum = float3(0.0f);
    float mean = 0.0f;
    float mean_sq = 0.0f;
    float near_depth = depth;
    float far_depth = depth;
    for (int y = (-1), y_end10 = 2; y < y_end10; y++) {
        for (int x = (-1), x_end11 = 2; x < x_end11; x++) {
            float2 q = turned(clamp(now.at + float2(float(x), float(y)) * input_px.xy, input_px.xy * 0.5f, float2(1.0f) - input_px.xy * 0.5f), px.z);
            float3 c = compressed(picture.sample(picture_sampler, q, level(0.0f)).xyz);
            lo = min(lo, c);
            hi = max(hi, c);
            sum = sum + c;
            float luma_var = luma(c);
            mean += luma_var;
            mean_sq += luma_var * luma_var;
            float d = depths.sample(depths_sampler, q, level(0.0f)).x;
            near_depth = min(near_depth, d);
            far_depth = max(far_depth, d);
        }
    }
    mean *= 1.0f / 9.0f;
    mean_sq *= 1.0f / 9.0f;
    float sigma = sqrt(max(mean_sq - mean * mean, 0.0f));
    current = clamp(current + (current - sum * (1.0f / 9.0f)) * input_px.z, lo, hi);
    float4 without = float4(expanded(current), depth);
    if (!((p0.y > 0.5f) && (owner.w > 0.0f))) {
        return without;
    }
    float2 pixel = floor(now.at / input_px.xy);
    float2 centre = (pixel + float2(0.5f)) * input_px.xy;
    float4 clip = float4(centre * 2.0f - float2(1.0f), select(depth * 2.0f - 1.0f, depth, p0.x > 0.5f), 1.0f);
    float4 world = inverse.a * clip.x + inverse.b * clip.y + inverse.c * clip.z + inverse.d;
    world = world / max(abs(world.w), 1e-6f) * select(1.0f, -1.0f, world.w < 0.0f);
    int rows = 32;
#if defined(NEMI_MACRO_LARGE)
    {
        rows = 8;
    }
#endif
    float4 prev = float4(0.0f);
    float2 owner_before = float2(0.0f);
    bool is_graph = false;
    bool is_point = false;
    float limit = 0.0f;
    Inverse inverse_before = Inverse{float4(0.0f), float4(0.0f), float4(0.0f), float4(0.0f)};
    for (int i = 0, i_end12 = rows; i < i_end12; i++) {
        int at = 13 + i * 5;
        float4 key = u.at[at];
        if (((key.x != owner.y) || (key.y != owner.z)) || (!(abs(key.z) + abs(key.w) > 0.0f))) {
            continue;
        }
        is_graph = key.z < 0.0f;
        is_point = is_graph && (key.w < 0.0f);
        owner_before = float2(abs(key.z), max(key.w, 0.0f));
        prev = u.at[at + 1];
        if ((!is_graph) || is_point) {
            float4 from = select(world, clip, is_point);
            prev = u.at[at + 1] * from.x + u.at[at + 2] * from.y + u.at[at + 3] * from.z + u.at[at + 4] * from.w;
        }
        if (is_point && (i + 1 < rows)) {
            limit = -key.w;
            inverse_before = Inverse{u.at[at + 6], u.at[at + 7], u.at[at + 8], u.at[at + 9]};
        }
        break;
    }
    bool is_grid = is_graph && (!is_point);
    float2 change = prev.zw;
    if (is_point) {
        prev = prev + clip;
    }
    if (!((owner_before.x + owner_before.y > 0.0f) && (prev.w > 1e-5f))) {
        return without;
    }
    if (is_graph) {
        if (jittered) {
            if (!(((is_point && now.direct) && (owner.w == 4.0f)) && small_jitter(jitter.zw, px.xy))) {
                return without;
            }
        } else if (owner.w != 3.0f) {
            return without;
        }
    } else {
        if ((owner.w != 1.0f) && (owner.w != 2.0f)) {
            return without;
        }
    }
    float z_before = select(prev.z / prev.w, clip.z + (change.x - clip.z * change.y) / prev.w, is_point);
    float expected = select(select(z_before * 0.5f + 0.5f, z_before, p0.x > 0.5f), depth, is_grid);
    float2 uv_before = prev.xy / prev.w * 0.5f + 0.5f;
    float2 velocity = select(centre - uv_before, (-prev.xy) * input_px.xy, is_grid);
    float2 previous_uv = now.at - velocity - jitter.zw;
    if (is_grid) {
        previous_uv = centre + prev.xy * input_px.xy;
    } else {
        if (is_point) {
            previous_uv = uv_before;
        }
    }
    if (!((((((expected >= 0.0f) && (expected < 1.0f)) && (previous_uv.x > px.x * 0.5f)) && (previous_uv.y > px.y * 0.5f)) && (previous_uv.x < 1.0f - px.x * 0.5f)) && (previous_uv.y < 1.0f - px.y * 0.5f))) {
        return without;
    }
    float2 place = select(previous_uv / px.xy - float2(0.5f), pixel + prev.xy, is_grid);
    float2 base = select(floor(place), floor(place + float2(0.5f)), is_point);
    float2 fraction = select(fract(place), float2(0.0f), is_graph);
    float2 size_ = floor(float2(1.0f) / px.xy + 0.5f);
    if (is_graph && (!((((base.x >= 0.0f) && (base.y >= 0.0f)) && (base.x < size_.x)) && (base.y < size_.y)))) {
        return without;
    }
    float by_rays = -1.0f;
#if defined(NEMI_MACRO_PAIR)
    {
        int row = 13 + rows * 5;
        int graph = 0;
        bool mine = (is_point && (owner.z == 0.0f)) && (owner_before.y == 0.0f);
#if defined(NEMI_MACRO_DUAL)
        {
            if (mine && (!((owner.y == u.at[row].x) && (owner_before.x == u.at[row].y)))) {
                row += 27;
                graph = 1;
            }
        }
#endif
        float4 gate = u.at[row];
        float4 metric = u.at[row + 5];
        mine = (mine && (owner.y == gate.x)) && (owner_before.x == gate.y);
        if (mine) {
            by_rays = 0.0f;
            float2 extent = floor(float2(1.0f) / input_px.xy + 0.5f);
            bool ask = ((((((((((owner.w == metric.z) && (now.direct == (metric.z == 4.0f))) && (extent.x == gate.w)) && (extent.y == metric.w)) && (pixel.x >= 0.0f)) && (pixel.y >= 0.0f)) && (pixel.x < extent.x)) && (pixel.y < extent.y)) && (gate.z >= 1.0f)) && (px.x == input_px.x)) && (px.y == input_px.y);
            if (ask) {
                uint width = uint(gate.w);
                uint stride = uint(gate.z);
                uint x = uint(pixel.x);
                uint y = uint(pixel.y);
                float phase = u.at[row + 4].w;
                if (phase > 0.0f) {
                    ask = (phase <= gate.z) && ((((y * width) + ((x + (y * 13u)) % width)) % stride) == (uint(phase) - 1u));
                } else {
                    ask = (((y * width) + x) % stride) == 0u;
                }
            }
            float4 old = unpacked(owners_before.read(uint2(stored_at(base, px.xy, px.z))));
            ask = (((((ask && (old.y == owner_before.x)) && (old.z == owner_before.y)) && (old.w == owner.w)) && sound(old.x)) && (limit > 0.0f)) && finite(limit);
            View view = View{u.at[row + 11], u.at[row + 12], u.at[row + 13], u.at[row + 14], Inverse{u.at[row + 15], u.at[row + 16], u.at[row + 17], u.at[row + 18]}, u.at[row + 9]};
            View view_before = View{u.at[row + 19], u.at[row + 20], u.at[row + 21], u.at[row + 22], Inverse{u.at[row + 23], u.at[row + 24], u.at[row + 25], u.at[row + 26]}, u.at[row + 10]};
            int extra = row + 27;
            Face first = face_of(u.at[row + 1], u.at[row + 2], u.at[row + 3], u.at[row + 4], metric, u.at[row + 6], u.at[row + 7], float3(0.0f), float3(0.0f), float3(0.0f));
            Face face = first;
            Question asks = no_question();
            Question asks_before = no_question();
#if defined(NEMI_MACRO_FACES)
            {
                int count = int(u.at[extra].w);
                float4 header = float4(0.0f);
                float4 cone = float4(0.0f);
#if defined(NEMI_MACRO_PAGED)
                {
                    header = from_page(page, 0);
                    cone = from_page(page, 1);
                    ask = ask && page_is_good(u.at[extra], header, limit);
                }
#else
                {
#if defined(NEMI_MACRO_LARGE)
                    {
                        count = int(u.at[extra].x);
                        ask = ((ask && (count >= 3)) && (count <= 16)) && (float(count) == u.at[extra].x);
                    }
#else
                    {
                        ask = ask && ((u.at[extra].w == 1.0f) || (u.at[extra].w == 2.0f));
                    }
#endif
                }
#endif
                int number = -1;
                for (int which = 0, which_end13 = 2; which < which_end13; which++) {
                    if (!ask) {
                        break;
                    }
                    View eye = view;
                    float2 at = pixel;
                    if (which == 1) {
                        eye = view_before;
                        at = base;
                    }
                    if (!has_neighbours(at, px.xy)) {
                        ask = false;
                        break;
                    }
                    float4 taps[9];
                    for (int i_14 = 0; i_14 < 9; i_14++) { taps[i_14] = float4(0.0f); }
                    Place middle = no_place(-2);
                    float3 toward = float3(0.0f);
                    float reserve = 0.0f;
                    for (int tap = 0, tap_end15 = 9; tap < tap_end15; tap++) {
                        int i = (tap + 4) % 9;
                        float2 there = (at + float2(float(i % 3) - 0.5f, float(i / 3) - 0.5f)) * px.xy;
                        Ray ray = ray_through(eye, there, p0.x);
)"
R"(                        if (!ray.good) {
                            ask = false;
                            break;
                        }
                        Place found = no_place(-1);
#if defined(NEMI_MACRO_PAGED)
                        {
                            found = meet_page(eye, ray, page, header, cone, there, px.xy, p0.x, limit);
                        }
#else
                        {
                            for (int k = 0, k_end16 = count; k < k_end16; k++) {
#if defined(NEMI_MACRO_LARGE)
                                {
                                    int r = extra + 1 + k * 10;
                                    found = meet(eye, ray, face_of(u.at[r], u.at[r + 1], u.at[r + 2], u.at[r + 3], u.at[r + 4], u.at[r + 5], u.at[r + 6], u.at[r + 7].xyz, u.at[r + 8].xyz, u.at[r + 9].xyz), k, found, there, px.xy, p0.x, limit, 0.0f);
                                }
#else
                                {
                                    Face one = first;
                                    one.n0 = u.at[extra].xyz;
                                    one.n1 = u.at[extra + 1].xyz;
                                    one.n2 = u.at[extra + 2].xyz;
                                    if (k == 1) {
                                        one = face_of(u.at[extra + 3], u.at[extra + 4], u.at[extra + 5], u.at[extra + 6], u.at[extra + 7], u.at[extra + 8], u.at[extra + 9], u.at[extra + 10].xyz, u.at[extra + 11].xyz, u.at[extra + 12].xyz);
                                    }
                                    found = meet(eye, ray, one, k, found, there, px.xy, p0.x, limit, 0.0f);
                                }
#endif
                                if (found.face == (-2)) {
                                    break;
                                }
                            }
                        }
#endif
                        if (tap == 0) {
                            if (which == 0) {
                                number = found.face;
                            }
                            middle = found;
                            toward = ray.toward;
                        }
                        if ((found.face < 0) || (found.face != number)) {
                            ask = false;
                            break;
                        }
                        taps[i] = float4(found.position, found.reserve);
                        reserve = max(reserve, found.reserve / min(1.0f, abs(found.cosine)));
                    }
                    if (!ask) {
                        break;
                    }
                    float wide = 0.0f;
                    for (int i = 0, i_end17 = 9; i < i_end17; i++) {
                        if ((i % 3) < 2) {
                            wide = max(wide, length(taps[i].xyz - taps[i + 1].xyz) + taps[i].w + taps[i + 1].w);
                        }
                        if (i < 6) {
                            wide = max(wide, length(taps[i].xyz - taps[i + 3].xyz) + taps[i].w + taps[i + 3].w);
                        }
                    }
                    if (which == 0) {
#if defined(NEMI_MACRO_PAGED)
                        {
                            face = face_in_page(page, number);
                        }
#else
                        {
#if defined(NEMI_MACRO_LARGE)
                            {
                                int r = extra + 1 + number * 10;
                                face = face_of(u.at[r], u.at[r + 1], u.at[r + 2], u.at[r + 3], u.at[r + 4], u.at[r + 5], u.at[r + 6], float3(0.0f), float3(0.0f), float3(0.0f));
                            }
#else
                            {
                                if (number == 1) {
                                    face = face_of(u.at[extra + 3], u.at[extra + 4], u.at[extra + 5], u.at[extra + 6], u.at[extra + 7], u.at[extra + 8], u.at[extra + 9], float3(0.0f), float3(0.0f), float3(0.0f));
                                }
                            }
#endif
                        }
#endif
                    }
                    Question question = asked(face, middle, toward, wide, middle.reserve / min(1.0f, abs(middle.cosine)), reserve, graph);
                    ask = question.good;
                    if (which == 0) {
                        asks = question;
                    } else {
                        asks_before = question;
                    }
                }
            }
#else
            {
                if (ask) {
                    float4 c1 = u.at[row + 7];
                    float4 c2 = u.at[row + 8];
                    asks = chart_question(view, face, c1.zw, c2.xy, c2.zw, pixel, px.xy, p0.x, limit, graph);
                    ask = asks.good;
                    if (ask) {
                        asks_before = chart_question(view_before, face, c1.zw, c2.xy, c2.zw, base, px.xy, p0.x, limit, graph);
                        ask = asks_before.good;
                    }
                }
            }
#endif
            if (ask) {
                S1_Pair pair = trace_both(asks.chart, asks.toward, asks_before.chart, asks_before.toward, graph);
                if ((same_relief(asks, asks_before, pair, limit) && gives_depth(view, asks, pair.now, face, depth, pixel, px.xy, p0.x, graph)) && gives_depth(view_before, asks_before, pair.before, face, old.x, base, px.xy, p0.x, graph)) {
                    by_rays = 1.0f;
                }
            }
        }
    }
#endif
    float3 old_sum = float3(0.0f);
    float weight_sum = 0.0f;
    for (int i = 0, i_end18 = 4; i < i_end18; i++) {
        if (is_graph && (i != 0)) {
            break;
        }
        float2 step_ = float2(float(i % 2), float(i / 2));
        float2 q = (base + step_ + float2(0.5f)) * px.xy;
        if ((min(q.x, q.y) < 0.0f) || (max(q.x, q.y) > 1.0f)) {
            continue;
        }
        float4 previous = float4(0.0f);
        float4 old = float4(0.0f);
        if (is_graph) {
            previous = before.read(uint2(stored_at(base, px.xy, px.z)));
            old = owners_before.read(uint2(stored_at(base, px.xy, px.z)));
        } else {
            previous = before.sample(before_sampler, turned(q, px.z), level(0.0f));
            old = owners_before.sample(owners_before_sampler, turned(q, px.z), level(0.0f));
        }
        old = unpacked(old);
        if ((((old.y != owner_before.x) || (old.z != owner_before.y)) || (old.w != owner.w)) || (!sound(old.x))) {
            continue;
        }
        float keep = 0.0f;
        if (by_rays >= 0.0f) {
            keep = by_rays;
        } else {
            if (is_point) {
                if (same_depth(old.x, expected) && same_place(centre, q, depth, old.x, p0.x, limit, inverse, inverse_before)) {
                    keep = 1.0f;
                }
            } else {
                if (is_grid) {
                    if (same_depth(old.x, depth)) {
                        keep = 1.0f;
                    }
                } else {
                    float threshold = min(sun.x, 0.0001f);
                    keep = 1.0f - smoothstep(threshold * 0.5f, threshold, abs(old.x - expected));
                }
            }
        }
        float2 part = mix(float2(1.0f) - fraction, fraction, step_);
        float w = keep * part.x * part.y;
        old_sum = old_sum + compressed(previous.xyz) * w;
        weight_sum += w;
    }
    if (!(weight_sum > 0.01f)) {
        return without;
    }
    float3 old_color = clamp(old_sum / weight_sum, lo, hi);
    float off = abs(luma(old_color) - luma(current)) / max(sigma, 0.015f);
    float color_confidence = 1.0f - sun.w * select(smoothstep(0.75f, 3.0f, off), smoothstep(2.0f, 5.0f, off), jittered);
    float moved = length((velocity - (jitter.xy - jitter.zw)) / max(px.xy, float2(1e-6f)));
    float edge_confidence = 1.0f - sun.w * 0.8f * smoothstep(sun.x * 0.5f, sun.x * 4.0f, far_depth - near_depth) * select(1.0f, clamp(moved - 0.25f, 0.0f, 1.0f), jittered);
    float reactive = select(0.0f, clamp(cover.sample(cover_sampler, uv, level(0.0f)).x, 0.0f, 1.0f), sun.z > 0.5f);
    float weight = p0.z / (1.0f + sun.y * moved);
    weight *= 1.0f - reactive * p0.w;
    weight *= clamp(weight_sum, 0.0f, 1.0f) * color_confidence * edge_confidence;
    return float4(expanded(mix(current, old_color, clamp(weight, 0.0f, select(0.98f, 0.25f, is_point)))), depth);
}
)");

} // namespace resolve

} // namespace nemi::render::macro_history
