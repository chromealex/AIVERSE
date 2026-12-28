// Made by tools/fledge/shaders.py from particle_crystals.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::particle_crystals {

inline constexpr const char* kVertex = R"(
struct View {
    mat4x4 projection;
    mat4x4 back;
    vec4 colour;
    vec4 info;
    vec4 x;
    vec4 y;
    vec4 z;
    vec4 change;
};
struct Axes {
    vec4 x;
    vec4 y;
    vec4 z;
};
struct Corner {
    vec4 position;
    vec2 ndc;
    vec2 uv;
    uvec4 particle;
    uvec4 x;
    uvec4 y;
    uvec4 z;
    uint depth;
};
layout(std140) uniform U0 { View u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;
smooth out vec2 _vs2fs_location1;
flat out uvec4 _vs2fs_location2;
flat out uvec4 _vs2fs_location3;
flat out uvec4 _vs2fs_location4;
flat out uvec4 _vs2fs_location5;
flat out uint _vs2fs_location6;

uint mixed(uint a) {
    uint x = 0u;
    x = a;
    uint _e2 = x;
    uint _e3 = x;
    x = ((_e2 ^ (_e3 >> 16u)) * 2146121005u);
    uint _e9 = x;
    uint _e10 = x;
    x = ((_e9 ^ (_e10 >> 15u)) * 2221713035u);
    uint _e16 = x;
    uint _e17 = x;
    return (_e16 ^ (_e17 >> 16u));
}

float chance(uint id, uint seed, uint channel) {
    uint _e3 = mixed(seed);
    uint _e5 = mixed(channel);
    uint _e7 = mixed(((id ^ _e3) ^ _e5));
    return (float((_e7 >> 8u)) * 5.960465e-8);
}

vec3 turned(vec3 v, vec3 axis, float angle) {
    float c = cos(angle);
    return (((v * c) + (cross(axis, v) * sin(angle))) + (axis * (dot(axis, v) * (1.0 - c))));
}

uvec4 bits(vec4 v_1) {
    return uvec4(floatBitsToUint(v_1.x), floatBitsToUint(v_1.y), floatBitsToUint(v_1.z), floatBitsToUint(v_1.w));
}

bool finite(float v_2) {
    return ((floatBitsToUint(v_2) & 2147483647u) <= 2139095039u);
}

bool finite3_(vec3 v_3) {
    bool local_1 = false;
    bool local_2 = false;
    bool _e2 = finite(v_3.x);
    if (_e2) {
        bool _e6 = finite(v_3.y);
        local_1 = _e6;
    } else {
        local_1 = false;
    }
    bool _e8 = local_1;
    if (_e8) {
        bool _e12 = finite(v_3.z);
        local_2 = _e12;
    } else {
        local_2 = false;
    }
    bool _e14 = local_2;
    return _e14;
}

bool finite4_(vec4 v_4) {
    bool local_3 = false;
    bool _e2 = finite3_(v_4.xyz);
    if (_e2) {
        bool _e6 = finite(v_4.w);
        local_3 = _e6;
    } else {
        local_3 = false;
    }
    bool _e8 = local_3;
    return _e8;
}

void main() {
    vec2 corner = _p2vs_location0;
    uint n_in = uint(gl_InstanceID);
    int slot = 0;
    vec4 p = vec4(0.0);
    Axes axes = Axes(vec4(0.0), vec4(0.0), vec4(0.0));
    Corner out_ = Corner(vec4(0.0), vec2(0.0), vec2(0.0), uvec4(0u), uvec4(0u), uvec4(0u), uvec4(0u), 0u);
    bool local = false;
    vec2 low = vec2(1e20);
    vec2 high = vec2(-1e20);
    int i = 0;
    int n = int(n_in);
    View view_3_ = u0;
    int row = int(view_3_.info.x);
    slot = n;
    if ((view_3_.info.y > 0.5)) {
        vec4 _e18 = texelFetch(tex1, ivec2((n - row * (n / row)), (n / row)), 0);
        slot = int((_e18.x + 0.5));
    }
    int _e23 = slot;
    int _e25 = slot;
    ivec2 at = ivec2((_e23 - row * (_e23 / row)), (_e25 / row));
    vec4 _e30 = texelFetch(tex0, at, 0);
    p = _e30;
    axes = Axes(view_3_.x, view_3_.y, view_3_.z);
    float _e47 = p.w;
    if ((((view_3_.change.x > 0.0) || (view_3_.change.y > 0.0)) && (_e47 > 0.0))) {
        vec4 _e53 = texelFetch(tex2, at, 0);
        uvec4 b_1 = uvec4(uvec4(floor(((_e53 * 255.0) + vec4(0.5)))));
        uint id_1_ = (((b_1.x | (b_1.y << 8u)) | (b_1.z << 16u)) | (b_1.w << 24u));
        if ((id_1_ == 0u)) {
            p.w = 0.0;
        } else {
            float left_2_ = p.w;
            uint seed_4_ = uint(view_3_.change.w);
            float vary_5_ = view_3_.change.x;
            float _e88 = chance(id_1_, seed_4_, 2u);
            float high_7_ = ((2.0 * _e88) - 1.0);
            float round_8_ = sqrt(max(0.0, (1.0 - (high_7_ * high_7_))));
            float _e100 = chance(id_1_, seed_4_, 3u);
            float around_9_ = (6.2831855 * _e100);
            vec3 axis_10_ = normalize((((view_3_.x.xyz * (round_8_ * cos(around_9_))) + (view_3_.y.xyz * (round_8_ * sin(around_9_)))) + (view_3_.z.xyz * high_7_)));
            float _e120 = chance(id_1_, seed_4_, 4u);
            float yaw_11_ = ((vary_5_ * 6.2831855) * _e120);
            float over_12_ = clamp((1.0 - left_2_), 0.0, 1.0);
            float _e132 = chance(id_1_, seed_4_, 6u);
            float _e138 = chance(id_1_, seed_4_, 7u);
            float turns_13_ = ((((6.2831855 * view_3_.change.y) * over_12_) * mix(0.65, 1.35, _e132)) * ((_e138 < 0.5) ? -1.0 : 1.0));
            float _e148 = chance(id_1_, seed_4_, 5u);
            float angle_14_ = (((vary_5_ * 1.3) * (_e148 - 0.5)) + turns_13_);
            vec3 _e157 = turned(view_3_.x.xyz, view_3_.z.xyz, yaw_11_);
            vec3 _e158 = turned(_e157, axis_10_, angle_14_);
            float _e162 = chance(id_1_, seed_4_, 0u);
            vec3 _e173 = turned(view_3_.y.xyz, view_3_.z.xyz, yaw_11_);
            vec3 _e174 = turned(_e173, axis_10_, angle_14_);
            float _e178 = chance(id_1_, seed_4_, 1u);
            vec3 _e187 = turned(view_3_.z.xyz, axis_10_, angle_14_);
            axes = Axes(vec4(_e158, mix(view_3_.x.w, (0.82 + (0.1 * _e162)), vary_5_)), vec4(_e174, mix(view_3_.y.w, (0.24 + (0.12 * _e178)), vary_5_)), vec4(_e187, view_3_.z.w));
        }
    }
    vec4 _e201 = p;
    uvec4 _e202 = bits(_e201);
    vec4 _e204 = axes.x;
    uvec4 _e205 = bits(_e204);
    vec4 _e207 = axes.y;
    uvec4 _e208 = bits(_e207);
    vec4 _e210 = axes.z;
    uvec4 _e211 = bits(_e210);
    out_ = Corner(vec4(2.0, 2.0, 0.5, 1.0), vec2(0.0), vec2(0.0), _e202, _e205, _e208, _e211, floatBitsToUint(-1.0));
    float _e217 = p.w;
    if (!(!((_e217 > 0.0)))) {
        vec4 _e224 = p;
        bool _e225 = finite4_(_e224);
        local = !(_e225);
    } else {
        local = true;
    }
    bool _e228 = local;
    if (_e228) {
        Corner _e229 = out_;
        gl_Position = _e229.position;
        _vs2fs_location0 = _e229.ndc;
        _vs2fs_location1 = _e229.uv;
        _vs2fs_location2 = _e229.particle;
        _vs2fs_location3 = _e229.x;
        _vs2fs_location4 = _e229.y;
        _vs2fs_location5 = _e229.z;
        _vs2fs_location6 = _e229.depth;
        return;
    }
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e320 = i;
            i = (_e320 + 1);
        }
        loop_init_2 = false;
        int _e239 = i;
        if ((_e239 < 8)) {
        } else {
            break;
        }
        {
            int _e241 = i;
            int _e249 = i;
            int _e257 = i;
            vec3 s = vec3((((_e241 & 1) != 0) ? 1.0 : -1.0), (((_e249 & 2) != 0) ? 1.0 : -1.0), (((_e257 & 4) != 0) ? 1.0 : -1.0));
            vec4 _e267 = p;
            vec4 _e270 = axes.x;
            vec4 _e275 = axes.y;
            vec4 _e281 = axes.z;
            float _e286 = axes.z.w;
            vec4 c_2 = (view_3_.projection * vec4((_e267.xyz + ((((_e270.xyz * s.x) + (_e275.xyz * s.y)) + (_e281.xyz * ((s.z * _e286) * 0.5))) * view_3_.colour.w)), 1.0));
            bool _e299 = finite4_(c_2);
            if ((!(_e299) || !((c_2.w > 1e-6)))) {
                Corner _e306 = out_;
                gl_Position = _e306.position;
                _vs2fs_location0 = _e306.ndc;
                _vs2fs_location1 = _e306.uv;
                _vs2fs_location2 = _e306.particle;
                _vs2fs_location3 = _e306.x;
                _vs2fs_location4 = _e306.y;
                _vs2fs_location5 = _e306.z;
                _vs2fs_location6 = _e306.depth;
                return;
            }
            vec2 _e307 = low;
            low = min(_e307, (c_2.xy / vec2(c_2.w)));
            vec2 _e313 = high;
            high = max(_e313, (c_2.xy / vec2(c_2.w)));
        }
    }
    vec2 _e322 = high;
    vec2 _e323 = low;
    vec2 half_ = ((_e322 - _e323) * 0.5);
    if (!(((half_.x > 1e-8) && (half_.y > 1e-8)))) {
        Corner _e335 = out_;
        gl_Position = _e335.position;
        _vs2fs_location0 = _e335.ndc;
        _vs2fs_location1 = _e335.uv;
        _vs2fs_location2 = _e335.particle;
        _vs2fs_location3 = _e335.x;
        _vs2fs_location4 = _e335.y;
        _vs2fs_location5 = _e335.z;
        _vs2fs_location6 = _e335.depth;
        return;
    }
    vec2 _e336 = low;
    vec2 a_2 = max(_e336, vec2(-1.0));
    vec2 _e340 = high;
    vec2 b_2 = min(_e340, vec2(1.0));
    if (!(((a_2.x < b_2.x) && (a_2.y < b_2.y)))) {
        Corner _e352 = out_;
        gl_Position = _e352.position;
        _vs2fs_location0 = _e352.ndc;
        _vs2fs_location1 = _e352.uv;
        _vs2fs_location2 = _e352.particle;
        _vs2fs_location3 = _e352.x;
        _vs2fs_location4 = _e352.y;
        _vs2fs_location5 = _e352.z;
        _vs2fs_location6 = _e352.depth;
        return;
    }
    vec4 _e354 = p;
    vec4 center = (view_3_.projection * vec4(_e354.xyz, 1.0));
    bool _e359 = finite4_(center);
    if ((!(_e359) || !((center.w > 1e-6)))) {
        Corner _e366 = out_;
        gl_Position = _e366.position;
        _vs2fs_location0 = _e366.ndc;
        _vs2fs_location1 = _e366.uv;
        _vs2fs_location2 = _e366.particle;
        _vs2fs_location3 = _e366.x;
        _vs2fs_location4 = _e366.y;
        _vs2fs_location5 = _e366.z;
        _vs2fs_location6 = _e366.depth;
        return;
    }
    float depth_2 = (center.z / center.w);
    out_.depth = floatBitsToUint(((view_3_.info.w > 0.5) ? depth_2 : ((depth_2 * 0.5) + 0.5)));
    out_.ndc = mix(a_2, b_2, ((corner * 0.5) + vec2(0.5)));
    vec2 _e390 = out_.ndc;
    vec2 _e391 = high;
    vec2 _e392 = low;
    out_.uv = ((_e390 - ((_e391 + _e392) * 0.5)) / half_);
    vec2 _e400 = out_.ndc;
    out_.position = vec4(_e400, 0.5, 1.0);
    Corner _e404 = out_;
    gl_Position = _e404.position;
    _vs2fs_location0 = _e404.ndc;
    _vs2fs_location1 = _e404.uv;
    _vs2fs_location2 = _e404.particle;
    _vs2fs_location3 = _e404.x;
    _vs2fs_location4 = _e404.y;
    _vs2fs_location5 = _e404.z;
    _vs2fs_location6 = _e404.depth;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct View {
    mat4x4 projection;
    mat4x4 back;
    vec4 colour;
    vec4 info;
    vec4 x;
    vec4 y;
    vec4 z;
    vec4 change;
};
struct Corner {
    vec4 position;
    vec2 ndc;
    vec2 uv;
    uvec4 particle;
    uvec4 x;
    uvec4 y;
    uvec4 z;
    uint depth;
};
struct S1_Span {
    float low;
    float high;
    vec3 normal;
    bool hit;
};
struct Pixel {
    vec4 colour;
    float depth;
};
layout(std140) uniform U0 { View u0; };

smooth in vec2 _vs2fs_location0;
smooth in vec2 _vs2fs_location1;
flat in uvec4 _vs2fs_location2;
flat in uvec4 _vs2fs_location3;
flat in uvec4 _vs2fs_location4;
flat in uvec4 _vs2fs_location5;
flat in uint _vs2fs_location6;
layout(location = 0) out vec4 _fs2p_location0;

bool finite(float v_2) {
    return ((floatBitsToUint(v_2) & 2147483647u) <= 2139095039u);
}

bool finite3_(vec3 v_3) {
    bool local_1 = false;
    bool local_2 = false;
    bool _e2 = finite(v_3.x);
    if (_e2) {
        bool _e6 = finite(v_3.y);
        local_1 = _e6;
    } else {
        local_1 = false;
    }
    bool _e8 = local_1;
    if (_e8) {
        bool _e12 = finite(v_3.z);
        local_2 = _e12;
    } else {
        local_2 = false;
    }
    bool _e14 = local_2;
    return _e14;
}

bool finite4_(vec4 v_4) {
    bool local_3 = false;
    bool _e2 = finite3_(v_4.xyz);
    if (_e2) {
        bool _e6 = finite(v_4.w);
        local_3 = _e6;
    } else {
        local_3 = false;
    }
    bool _e8 = local_3;
    return _e8;
}

vec4 of_bits(uvec4 v_5) {
    return vec4(uintBitsToFloat(v_5.x), uintBitsToFloat(v_5.y), uintBitsToFloat(v_5.z), uintBitsToFloat(v_5.w));
}

S1_Span cut(vec3 q, vec3 d, vec3 normal, float offset, S1_Span span) {
    S1_Span next = S1_Span(0.0, 0.0, vec3(0.0), false);
    bool local_4 = false;
    bool local_5 = false;
    next = span;
    next.hit = false;
    float speed = dot(normal, d);
    float distance_ = (offset - dot(normal, q));
    if (!(!(span.hit))) {
        bool _e16 = finite(speed);
        local_4 = !(_e16);
    } else {
        local_4 = true;
    }
    bool _e19 = local_4;
    if (!(_e19)) {
        bool _e23 = finite(distance_);
        local_5 = !(_e23);
    } else {
        local_5 = true;
    }
    bool _e26 = local_5;
    if (_e26) {
        S1_Span _e27 = next;
        return _e27;
    }
    if ((speed == 0.0)) {
        next.hit = (distance_ >= 0.0);
        S1_Span _e33 = next;
        return _e33;
    }
    float t = (distance_ / speed);
    bool _e35 = finite(t);
    if (!(_e35)) {
        S1_Span _e37 = next;
        return _e37;
    }
    if ((speed > 0.0)) {
        float _e41 = next.high;
        if ((t < _e41)) {
            next.high = t;
            next.normal = normal;
        }
    } else {
        float _e47 = next.low;
        next.low = max(_e47, t);
    }
    float _e51 = next.high;
    float _e53 = next.low;
    next.hit = (_e51 > _e53);
    S1_Span _e55 = next;
    return _e55;
}

vec2 arm(int i_2) {
    int k = (i_2 - 6 * (i_2 / 6));
    if ((k == 0)) {
        return vec2(1.0, 0.0);
    }
    if ((k == 1)) {
        return vec2(0.5, 0.8660254);
    }
    if ((k == 2)) {
        return vec2(-0.5, 0.8660254);
    }
    if ((k == 3)) {
        return vec2(-1.0, 0.0);
    }
    if ((k == 4)) {
        return vec2(-0.5, -(0.8660254));
    }
    return vec2(0.5, -(0.8660254));
}

S1_Span chosen(S1_Span best, S1_Span next_1, bool last) {
    bool local_6 = false;
    if (next_1.hit) {
        local_6 = (!(best.hit) || (last ? (next_1.high > best.high) : (next_1.low < best.low)));
    } else {
        local_6 = false;
    }
    bool _e17 = local_6;
    if (_e17) {
        return next_1;
    }
    return best;
}

S1_Span prism(vec3 q_1, vec3 d_1, vec2 origin, vec2 axis_1, float start, float end, float width, S1_Span span_1) {
    vec3 a_1 = vec3(axis_1, 0.0);
    vec3 b = vec3(-(axis_1.y), axis_1.x, 0.0);
    vec3 p_1 = (q_1 - vec3(origin, 0.0));
    S1_Span _e21 = cut(p_1, d_1, a_1, end, span_1);
    S1_Span _e22 = cut(p_1, d_1, -(a_1), -(start), _e21);
    S1_Span _e23 = cut(p_1, d_1, b, width, _e22);
    S1_Span _e24 = cut(p_1, d_1, -(b), width, _e23);
    return _e24;
}

S1_Span crystal_hit(int kind, vec3 q_2, vec3 d_2, float from, float to, float arm_length, float branch_length, bool last_1) {
    S1_Span slab = S1_Span(0.0, 0.0, vec3(0.0), false);
    bool local_7 = false;
    bool local_8 = false;
    bool local_9 = false;
    bool local_10 = false;
    S1_Span best_1 = S1_Span(0.0, 0.0, vec3(0.0), false);
    S1_Span middle = S1_Span(0.0, 0.0, vec3(0.0), false);
    int i_3 = 0;
    int i_4 = 0;
    S1_Span next_2 = S1_Span(0.0, 0.0, vec3(0.0), false);
    slab = S1_Span(from, to, vec3(0.0), false);
    if (!(((kind != 8) && (kind != 9)))) {
        bool _e21 = finite3_(q_2);
        local_7 = !(_e21);
    } else {
        local_7 = true;
    }
    bool _e24 = local_7;
    if (!(_e24)) {
        bool _e28 = finite3_(d_2);
        local_8 = !(_e28);
    } else {
        local_8 = true;
    }
    bool _e31 = local_8;
    if (!((_e31 || !((dot(d_2, d_2) > 0.0))))) {
        bool _e40 = finite(from);
        local_9 = !(_e40);
    } else {
        local_9 = true;
    }
    bool _e43 = local_9;
    if (!(_e43)) {
        bool _e47 = finite(to);
        local_10 = !(_e47);
    } else {
        local_10 = true;
    }
    bool _e50 = local_10;
    if ((_e50 || !((to > from)))) {
        S1_Span _e54 = slab;
        return _e54;
    }
    slab.hit = true;
    S1_Span _e62 = slab;
    S1_Span _e63 = cut(q_2, d_2, vec3(0.0, 0.0, 1.0), 1.0, _e62);
    slab = _e63;
    S1_Span _e69 = slab;
    S1_Span _e70 = cut(q_2, d_2, vec3(0.0, 0.0, -1.0), 0.0, _e69);
    slab = _e70;
    S1_Span _e76 = slab;
    S1_Span _e77 = cut(q_2, d_2, vec3(1.0, 0.0, 0.0), 1.0, _e76);
    slab = _e77;
    S1_Span _e83 = slab;
    S1_Span _e84 = cut(q_2, d_2, vec3(-1.0, 0.0, 0.0), 1.0, _e83);
    slab = _e84;
    S1_Span _e90 = slab;
    S1_Span _e91 = cut(q_2, d_2, vec3(0.0, 1.0, 0.0), 1.0, _e90);
    slab = _e91;
    S1_Span _e97 = slab;
    S1_Span _e98 = cut(q_2, d_2, vec3(0.0, -1.0, 0.0), 1.0, _e97);
    slab = _e98;
    bool _e100 = slab.hit;
    if (!(_e100)) {
        S1_Span _e102 = slab;
        return _e102;
    }
    S1_Span _e103 = slab;
    best_1 = _e103;
    best_1.hit = false;
    S1_Span _e107 = slab;
    middle = _e107;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e126 = i_3;
            i_3 = (_e126 + 1);
        }
        loop_init = false;
        int _e112 = i_3;
        if ((_e112 < 6)) {
        } else {
            break;
        }
        {
            int _e114 = i_3;
            vec2 _e115 = arm(_e114);
            S1_Span _e123 = middle;
            S1_Span _e124 = cut(q_2, d_2, vec3(_e115, 0.0), ((kind == 8) ? 0.8 : 0.2), _e123);
            middle = _e124;
        }
    }
    S1_Span _e128 = best_1;
    S1_Span _e129 = middle;
    S1_Span _e130 = chosen(_e128, _e129, last_1);
    best_1 = _e130;
    if ((kind == 9)) {
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e178 = i_4;
                i_4 = (_e178 + 1);
            }
            loop_init_1 = false;
            int _e136 = i_4;
            if ((_e136 < 18)) {
            } else {
                break;
            }
            {
                int _e138 = i_4;
                vec2 _e141 = arm((_e138 / 3));
                S1_Span _e142 = slab;
                next_2 = _e142;
                int _e144 = i_4;
                if (((_e144 - 3 * (_e144 / 3)) == 0)) {
                    S1_Span _e153 = slab;
                    S1_Span _e154 = prism(q_2, d_2, vec2(0.0), _e141, 0.1, arm_length, 0.1, _e153);
                    next_2 = _e154;
                } else {
                    int _e157 = i_4;
                    int _e160 = i_4;
                    vec2 _e169 = arm(((_e157 / 3) + (((_e160 - 3 * (_e160 / 3)) == 1) ? 1 : 5)));
                    S1_Span _e172 = slab;
                    S1_Span _e173 = prism(q_2, d_2, (_e141 * 0.4), _e169, 0.0, branch_length, 0.075, _e172);
                    next_2 = _e173;
                }
                S1_Span _e174 = best_1;
                S1_Span _e175 = next_2;
                S1_Span _e176 = chosen(_e174, _e175, last_1);
                best_1 = _e176;
            }
        }
    }
    S1_Span _e180 = best_1;
    return _e180;
}

float ray_depth(vec2 ndc_1, vec4 particle, vec4 x_1, vec4 y, vec4 z, View view) {
    bool local_11 = false;
    bool local_12 = false;
    bool zero_to_one = (view.info.w > 0.5);
    float near = (zero_to_one ? 0.0 : -1.0);
    vec4 h0_ = (view.back * vec4(ndc_1, near, 1.0));
    vec4 h1_ = (view.back * vec4(ndc_1, ((near + 1.0) * 0.5), 1.0));
    bool _e25 = finite4_(h0_);
    if (!(!(_e25))) {
        bool _e30 = finite4_(h1_);
        local_11 = !(_e30);
    } else {
        local_11 = true;
    }
    bool _e33 = local_11;
    if (((_e33 || (abs(h0_.w) < 1e-10)) || (abs(h1_.w) < 1e-10))) {
        return -1.0;
    }
    vec3 eye = (h0_.xyz / vec3(h0_.w));
    vec3 way = ((h1_.xyz / vec3(h1_.w)) - eye);
    float long_ = length(way);
    if (!(!((long_ > 1e-8)))) {
        bool _e61 = finite(long_);
        local_12 = !(_e61);
    } else {
        local_12 = true;
    }
    bool _e64 = local_12;
    if (_e64) {
        return -1.0;
    }
    vec3 direction = (way / vec3(long_));
    float radius = view.colour.w;
    vec3 from_1 = (eye - particle.xyz);
    float start_1 = max(0.0, (-(dot(from_1, direction)) - (2.0 * radius)));
    vec3 q_3 = ((from_1 + (direction * start_1)) / vec3(radius));
    S1_Span _e111 = crystal_hit(int(view.info.z), vec3(dot(q_3, x_1.xyz), dot(q_3, y.xyz), ((dot(q_3, z.xyz) / z.w) + 0.5)), vec3(dot(direction, x_1.xyz), dot(direction, y.xyz), (dot(direction, z.xyz) / z.w)), 0.0, 4.0, x_1.w, y.w, false);
    if (!(_e111.hit)) {
        return -1.0;
    }
    vec4 c_1 = (view.projection * vec4((eye + (direction * (start_1 + (_e111.low * radius)))), 1.0));
    bool _e124 = finite4_(c_1);
    if ((!(_e124) || !((c_1.w > 1e-6)))) {
        return -1.0;
    }
    float depth_1 = (zero_to_one ? (c_1.z / c_1.w) : (((c_1.z / c_1.w) * 0.5) + 0.5));
    if (!(((depth_1 >= 0.0) && (depth_1 <= 1.0)))) {
        return -1.0;
    }
    return depth_1;
}

void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4, _vs2fs_location5, _vs2fs_location6);
    float dot_alpha = 0.0;
    float alpha = 0.0;
    float depth = 0.0;
    float nearest = 2.0;
    float hits = 0.0;
    int i_1 = 0;
    vec2 ndc = vec2(0.0);
    View view_1 = u0;
    vec2 across = dFdx(corner_1.ndc);
    vec2 along = dFdy(corner_1.ndc);
    vec2 _e8 = dFdx(corner_1.uv);
    vec2 _e11 = dFdy(corner_1.uv);
    float foot = max(length(_e8), length(_e11));
    float detail = smoothstep(5.0, 24.0, (1.0 / max(foot, 1e-8)));
    vec4 _e22 = of_bits(corner_1.particle);
    float middle_1 = uintBitsToFloat(corner_1.depth);
    bool seen = ((middle_1 >= 0.0) && (middle_1 <= 1.0));
    if (seen) {
        dot_alpha = (clamp((1.0 - dot(corner_1.uv, corner_1.uv)), 0.0, 1.0) * ((view_1.info.z < 8.5) ? 0.85 : 0.4));
    }
    float _e48 = dot_alpha;
    alpha = (_e48 * (1.0 - detail));
    depth = clamp(middle_1, 0.0, 1.0);
    if ((detail > 0.0)) {
        int i_end18_ = ((view_1.change.z > 0.5) ? 4 : 1);
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e115 = i_1;
                i_1 = (_e115 + 1);
            }
            loop_init_2 = false;
            int _e72 = i_1;
            if ((_e72 < i_end18_)) {
            } else {
                break;
            }
            {
                ndc = corner_1.ndc;
                if ((i_end18_ > 1)) {
                    vec2 _e78 = ndc;
                    int _e79 = i_1;
                    int _e89 = i_1;
)"
R"(                    ndc = ((_e78 + (across * (((_e79 & 1) != 0) ? 0.25 : -0.25))) + (along * (((_e89 & 2) != 0) ? 0.25 : -0.25)));
                }
                vec2 _e99 = ndc;
                vec4 _e101 = of_bits(corner_1.x);
                vec4 _e103 = of_bits(corner_1.y);
                vec4 _e105 = of_bits(corner_1.z);
                float _e106 = ray_depth(_e99, _e22, _e101, _e103, _e105, view_1);
                if ((_e106 >= 0.0)) {
                    float _e109 = nearest;
                    nearest = min(_e109, _e106);
                    float _e111 = hits;
                    hits = (_e111 + 1.0);
                }
            }
        }
        float _e117 = hits;
        if ((_e117 > 0.0)) {
            float _e120 = dot_alpha;
            float _e121 = hits;
            alpha = mix(_e120, (_e121 / float(i_end18_)), detail);
            float _e125 = nearest;
            float _e126 = nearest;
            depth = (seen ? mix(middle_1, _e126, detail) : _e125);
        }
    }
    float _e133 = alpha;
    if ((!((_e22.w > 0.0)) || !((_e133 > 0.0)))) {
        if (true) {
            discard;
            Pixel _tmp_return = Pixel(vec4(0.0), 0.0);
            _fs2p_location0 = _tmp_return.colour;
            gl_FragDepth = _tmp_return.depth;
            return;
        }
    }
    float _e146 = alpha;
    float _e149 = depth;
    Pixel _tmp_return = Pixel(vec4(view_1.colour.xyz, (_e22.w * _e146)), _e149);
    _fs2p_location0 = _tmp_return.colour;
    gl_FragDepth = _tmp_return.depth;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct View {
    float4x4 projection;
    float4x4 back;
    float4 colour;
    float4 info;
    float4 x;
    float4 y;
    float4 z;
    float4 change;
};

struct Axes {
    float4 x;
    float4 y;
    float4 z;
};

struct Corner {
    float4 position [[position]];
    float2 ndc [[user(locn0)]];
    float2 uv [[user(locn1)]];
    uint4 particle [[user(locn2)]] [[flat]];
    uint4 x [[user(locn3)]] [[flat]];
    uint4 y [[user(locn4)]] [[flat]];
    uint4 z [[user(locn5)]] [[flat]];
    uint depth [[user(locn6)]] [[flat]];
};

struct S1_Span {
    float low;
    float high;
    float3 normal;
    bool hit;
};

struct Pixel {
    float4 colour [[color(0)]];
    float depth [[depth(any)]];
};

inline __attribute__((always_inline)) uint mixed(uint a) {
    uint x = a;
    x = (x ^ (x >> 16)) * 2146121005u;
    x = (x ^ (x >> 15)) * 2221713035u;
    return x ^ (x >> 16);
}

inline __attribute__((always_inline)) float chance(uint id, uint seed, uint channel) {
    return float(mixed((id ^ mixed(seed)) ^ mixed(channel)) >> 8) * (1.0f / 16777215.0f);
}

inline __attribute__((always_inline)) float3 turned(float3 v, float3 axis, float angle) {
    float c = cos(angle);
    return v * c + cross(axis, v) * sin(angle) + axis * (dot(axis, v) * (1.0f - c));
}

inline __attribute__((always_inline)) Axes axes_of(uint id, float left, View view) {
    uint seed = uint(view.change.w);
    float vary = view.change.x;
    float tau = 6.2831855f;
    float high = 2.0f * chance(id, seed, 2u) - 1.0f;
    float round_ = sqrt(max(0.0f, 1.0f - high * high));
    float around = tau * chance(id, seed, 3u);
    float3 axis = normalize(view.x.xyz * (round_ * cos(around)) + view.y.xyz * (round_ * sin(around)) + view.z.xyz * high);
    float yaw = vary * tau * chance(id, seed, 4u);
    float over = clamp(1.0f - left, 0.0f, 1.0f);
    float turns = tau * view.change.y * over * mix(0.65f, 1.35f, chance(id, seed, 6u)) * select(1.0f, -1.0f, chance(id, seed, 7u) < 0.5f);
    float angle = vary * 1.3f * (chance(id, seed, 5u) - 0.5f) + turns;
    return Axes{float4(turned(turned(view.x.xyz, view.z.xyz, yaw), axis, angle), mix(view.x.w, 0.82f + 0.1f * chance(id, seed, 0u), vary)), float4(turned(turned(view.y.xyz, view.z.xyz, yaw), axis, angle), mix(view.y.w, 0.24f + 0.12f * chance(id, seed, 1u), vary)), float4(turned(view.z.xyz, axis, angle), view.z.w)};
}

inline __attribute__((always_inline)) uint4 bits(float4 v) {
    return uint4(as_type<uint>(v.x), as_type<uint>(v.y), as_type<uint>(v.z), as_type<uint>(v.w));
}

inline __attribute__((always_inline)) bool finite(float v) {
    return (as_type<uint>(v) & 2147483647u) <= 2139095039u;
}

inline __attribute__((always_inline)) bool finite3(float3 v) {
    return (finite(v.x) && finite(v.y)) && finite(v.z);
}

inline __attribute__((always_inline)) bool finite4(float4 v) {
    return finite3(v.xyz) && finite(v.w);
}

struct vs_main_in {
    float2 corner [[attribute(0)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]], uint n_in [[instance_id]], constant View& view [[buffer(1)]], texture2d<float> places [[texture(0)]], texture2d<float> order [[texture(1)]], texture2d<float> ids [[texture(2)]]) {
    float2 corner = in_.corner;
    int n = int(n_in);
    int row = int(view.info.x);
    int slot = n;
    if (view.info.y > 0.5f) {
        slot = int(order.read(uint2(int2(n % row, n / row))).x + 0.5f);
    }
    int2 at = int2(slot % row, slot / row);
    float4 p = places.read(uint2(at));
    Axes axes = Axes{view.x, view.y, view.z};
    if (((view.change.x > 0.0f) || (view.change.y > 0.0f)) && (p.w > 0.0f)) {
        uint4 b = uint4(uint4(floor(ids.read(uint2(at)) * 255.0f + 0.5f)));
        uint id = ((b.x | (b.y << 8)) | (b.z << 16)) | (b.w << 24);
        if (id == 0u) {
            p.w = 0.0f;
        } else {
            axes = axes_of(id, p.w, view);
        }
    }
    Corner out = Corner{float4(2.0f, 2.0f, 0.5f, 1.0f), float2(0.0f), float2(0.0f), bits(p), bits(axes.x), bits(axes.y), bits(axes.z), as_type<uint>(-1.0f)};
    if ((!(p.w > 0.0f)) || (!finite4(p))) {
        return out;
    }
    float2 low = float2(1e20f);
    float2 high = float2(-1e20f);
    for (int i = 0, i_end1 = 8; i < i_end1; i++) {
        float3 s = float3(select(-1.0f, 1.0f, (i & 1) != 0), select(-1.0f, 1.0f, (i & 2) != 0), select(-1.0f, 1.0f, (i & 4) != 0));
        float4 c = view.projection * float4(p.xyz + (axes.x.xyz * s.x + axes.y.xyz * s.y + axes.z.xyz * (s.z * axes.z.w * 0.5f)) * view.colour.w, 1.0f);
        if ((!finite4(c)) || (!(c.w > 1e-6f))) {
            return out;
        }
        low = min(low, c.xy / c.w);
        high = max(high, c.xy / c.w);
    }
    float2 half_ = (high - low) * 0.5f;
    if (!((half_.x > 1e-8f) && (half_.y > 1e-8f))) {
        return out;
    }
    float2 a = max(low, float2(-1.0f));
    float2 b = min(high, float2(1.0f));
    if (!((a.x < b.x) && (a.y < b.y))) {
        return out;
    }
    float4 center = view.projection * float4(p.xyz, 1.0f);
    if ((!finite4(center)) || (!(center.w > 1e-6f))) {
        return out;
    }
    float depth = center.z / center.w;
    out.depth = as_type<uint>(select(depth * 0.5f + 0.5f, depth, view.info.w > 0.5f));
    out.ndc = mix(a, b, corner * 0.5f + 0.5f);
    out.uv = (out.ndc - (high + low) * 0.5f) / half_;
    out.position = float4(out.ndc, 0.5f, 1.0f);
    return out;
}

inline __attribute__((always_inline)) float4 of_bits(uint4 v) {
    return float4(as_type<float>(v.x), as_type<float>(v.y), as_type<float>(v.z), as_type<float>(v.w));
}

inline __attribute__((always_inline)) S1_Span cut(float3 q, float3 d, float3 normal, float offset, S1_Span span) {
    S1_Span next = span;
    next.hit = false;
    float speed = dot(normal, d);
    float distance_ = offset - dot(normal, q);
    if (((!span.hit) || (!finite(speed))) || (!finite(distance_))) {
        return next;
    }
    if (speed == 0.0f) {
        next.hit = distance_ >= 0.0f;
        return next;
    }
    float t = distance_ / speed;
    if (!finite(t)) {
        return next;
    }
    if (speed > 0.0f) {
        if (t < next.high) {
            next.high = t;
            next.normal = normal;
        }
    } else {
        next.low = max(next.low, t);
    }
    next.hit = next.high > next.low;
    return next;
}

inline __attribute__((always_inline)) float2 arm(int i) {
    int k = i % 6;
    float high = float(0.8660254f);
    if (k == 0) {
        return float2(1.0f, 0.0f);
    }
    if (k == 1) {
        return float2(0.5f, high);
    }
    if (k == 2) {
        return float2(-0.5f, high);
    }
    if (k == 3) {
        return float2(-1.0f, 0.0f);
    }
    if (k == 4) {
        return float2(-0.5f, -high);
    }
    return float2(0.5f, -high);
}

inline __attribute__((always_inline)) S1_Span chosen(S1_Span best, S1_Span next, bool last) {
    if (next.hit && ((!best.hit) || select(next.low < best.low, next.high > best.high, last))) {
        return next;
    }
    return best;
}

inline __attribute__((always_inline)) S1_Span prism(float3 q, float3 d, float2 origin, float2 axis, float start, float end, float width, S1_Span span) {
    float3 a = float3(axis, 0.0f);
    float3 b = float3(-axis.y, axis.x, 0.0f);
    float3 p = q - float3(origin, 0.0f);
    return cut(p, d, -b, width, cut(p, d, b, width, cut(p, d, -a, -start, cut(p, d, a, end, span))));
}

inline __attribute__((always_inline)) S1_Span crystal_hit(int kind, float3 q, float3 d, float from, float to, float arm_length, float branch_length, bool last) {
    S1_Span slab = S1_Span{from, to, float3(0.0f), false};
    if ((((((((kind != 8) && (kind != 9)) || (!finite3(q))) || (!finite3(d))) || (!(dot(d, d) > 0.0f))) || (!finite(from))) || (!finite(to))) || (!(to > from))) {
        return slab;
    }
    slab.hit = true;
    slab = cut(q, d, float3(0.0f, 0.0f, 1.0f), 1.0f, slab);
    slab = cut(q, d, float3(0.0f, 0.0f, -1.0f), 0.0f, slab);
    slab = cut(q, d, float3(1.0f, 0.0f, 0.0f), 1.0f, slab);
    slab = cut(q, d, float3(-1.0f, 0.0f, 0.0f), 1.0f, slab);
    slab = cut(q, d, float3(0.0f, 1.0f, 0.0f), 1.0f, slab);
    slab = cut(q, d, float3(0.0f, -1.0f, 0.0f), 1.0f, slab);
    if (!slab.hit) {
        return slab;
    }
    S1_Span best = slab;
    best.hit = false;
    S1_Span middle = slab;
    for (int i = 0, i_end2 = 6; i < i_end2; i++) {
        middle = cut(q, d, float3(arm(i), 0.0f), select(0.2f, 0.8f, kind == 8), middle);
    }
    best = chosen(best, middle, last);
    if (kind == 9) {
        for (int i = 0, i_end3 = 18; i < i_end3; i++) {
            float2 a = arm(i / 3);
            S1_Span next = slab;
            if ((i % 3) == 0) {
                next = prism(q, d, float2(0.0f), a, 0.1f, arm_length, 0.1f, slab);
            } else {
                next = prism(q, d, a * 0.4f, arm(i / 3 + select(5, 1, (i % 3) == 1)), 0.0f, branch_length, 0.075f, slab);
            }
            best = chosen(best, next, last);
        }
    }
    return best;
}

inline __attribute__((always_inline)) float ray_depth(float2 ndc, float4 particle, float4 x, float4 y, float4 z, View view) {
    bool zero_to_one = view.info.w > 0.5f;
    float near = select(-1.0f, 0.0f, zero_to_one);
    float4 h0 = view.back * float4(ndc, near, 1.0f);
    float4 h1 = view.back * float4(ndc, (near + 1.0f) * 0.5f, 1.0f);
    if ((((!finite4(h0)) || (!finite4(h1))) || (abs(h0.w) < 1e-10f)) || (abs(h1.w) < 1e-10f)) {
        return -1.0f;
    }
    float3 eye = h0.xyz / h0.w;
    float3 way = h1.xyz / h1.w - eye;
    float long_ = length(way);
    if ((!(long_ > 1e-8f)) || (!finite(long_))) {
        return -1.0f;
    }
    float3 direction = way / long_;
    float radius = view.colour.w;
    float3 from = eye - particle.xyz;
    float start = max(0.0f, (-dot(from, direction)) - 2.0f * radius);
    float3 q = (from + direction * start) / radius;
    S1_Span hit = crystal_hit(int(view.info.z), float3(dot(q, x.xyz), dot(q, y.xyz), dot(q, z.xyz) / z.w + 0.5f), float3(dot(direction, x.xyz), dot(direction, y.xyz), dot(direction, z.xyz) / z.w), 0.0f, 4.0f, x.w, y.w, false);
    if (!hit.hit) {
        return -1.0f;
    }
    float4 c = view.projection * float4(eye + direction * (start + hit.low * radius), 1.0f);
    if ((!finite4(c)) || (!(c.w > 1e-6f))) {
        return -1.0f;
    }
    float depth = select(c.z / c.w * 0.5f + 0.5f, c.z / c.w, zero_to_one);
    if (!((depth >= 0.0f) && (depth <= 1.0f))) {
        return -1.0f;
    }
    return depth;
}

fragment Pixel fs_main(Corner corner [[stage_in]], constant View& view [[buffer(1)]]) {
    float2 across = dfdx(corner.ndc);
    float2 along = dfdy(corner.ndc);
    float foot = max(length(dfdx(corner.uv)), length(dfdy(corner.uv)));
    float detail = smoothstep(5.0f, 24.0f, 1.0f / max(foot, 1e-8f));
    float4 particle = of_bits(corner.particle);
    float middle = as_type<float>(corner.depth);
    bool seen = (middle >= 0.0f) && (middle <= 1.0f);
    float dot_alpha = 0.0f;
    if (seen) {
        dot_alpha = clamp(1.0f - dot(corner.uv, corner.uv), 0.0f, 1.0f) * select(0.4f, 0.85f, view.info.z < 8.5f);
    }
    float alpha = dot_alpha * (1.0f - detail);
    float depth = clamp(middle, 0.0f, 1.0f);
    if (detail > 0.0f) {
        float nearest = 2.0f;
        float hits = 0.0f;
        int rays = select(1, 4, view.change.z > 0.5f);
        for (int i = 0, i_end4 = rays; i < i_end4; i++) {
            float2 ndc = corner.ndc;
            if (rays > 1) {
                ndc = ndc + across * select(-0.25f, 0.25f, (i & 1) != 0) + along * select(-0.25f, 0.25f, (i & 2) != 0);
            }
            float d = ray_depth(ndc, particle, of_bits(corner.x), of_bits(corner.y), of_bits(corner.z), view);
            if (d >= 0.0f) {
                nearest = min(nearest, d);
                hits += 1.0f;
            }
        }
        if (hits > 0.0f) {
            alpha = mix(dot_alpha, hits / float(rays), detail);
            depth = select(nearest, mix(middle, nearest, detail), seen);
        }
    }
)"
R"(    if ((!(particle.w > 0.0f)) || (!(alpha > 0.0f))) {
        if (true) {
            discard_fragment();
            return Pixel{float4(0.0f), 0.0f};
        }
    }
    return Pixel{float4(view.colour.xyz, particle.w * alpha), depth};
}
)");

} // namespace nemi::render::particle_crystals
