// Made by tools/fledge/shaders.py from fog_sheet.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::fog_sheet {

inline constexpr const char* kVertex = R"(
struct S2_Look {
    vec4 cover;
    vec4 explored;
    vec4 edge;
    vec4 pattern;
    vec4 grade;
    vec4 tint;
    vec4 second;
};
struct Sheet {
    mat4x4 view_projection;
    vec4 colour;
    vec4 map;
    vec4 grid;
    vec4 mode;
    S2_Look look;
    vec4 ground;
};
struct Corner {
    vec4 position;
    vec3 place;
};
layout(std140) uniform U0 { Sheet u0; };

layout(location = 0) in vec3 _p2vs_location0;
smooth out vec3 _vs2fs_location0;

void main() {
    vec3 at = _p2vs_location0;
    mat4x4 _e3 = u0.view_projection;
    Corner _tmp_return = Corner((_e3 * vec4(at, 1.0)), at);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.place;
    return;
}
)";

inline constexpr const char* kFragment = R"(
#if NEMI_HDR
struct S2_Look {
    vec4 cover;
    vec4 explored;
    vec4 edge;
    vec4 pattern;
    vec4 grade;
    vec4 tint;
    vec4 second;
};
struct Sheet {
    mat4x4 view_projection;
    vec4 colour;
    vec4 map;
    vec4 grid;
    vec4 mode;
    S2_Look look;
    vec4 ground;
};
struct Corner {
    vec4 position;
    vec3 place;
};
layout(std140) uniform U0 { Sheet u0; };

uniform highp sampler2D tex0;

smooth in vec3 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

float field(highp sampler2D seen, vec2 uv) {
    vec2 all_1 = vec2(vec2(ivec2(uvec2(textureSize(seen, 0).xy))));
    vec2 at_1 = ((uv * all_1) - vec2(0.5));
    vec2 i = floor(at_1);
    vec2 f = (at_1 - i);
    vec2 f2_ = (f * f);
    vec2 f3_ = (f2_ * f);
    vec2 w1_ = (((vec2(4.0) - (6.0 * f2_)) + (3.0 * f3_)) / vec2(6.0));
    vec2 w3_ = (f3_ / vec2(6.0));
    vec2 a_1 = (((((vec2(1.0) - (3.0 * f)) + (3.0 * f2_)) - f3_) / vec2(6.0)) + w1_);
    vec2 c0_ = (((i - vec2(0.5)) + (w1_ / a_1)) / all_1);
    vec2 c1_ = (((i + vec2(1.5)) + (w3_ / (((((vec2(1.0) + (3.0 * f)) + (3.0 * f2_)) - (3.0 * f3_)) / vec2(6.0)) + w3_))) / all_1);
    vec4 _e72 = textureLod(seen, vec2(c0_), 0.0);
    vec4 _e82 = textureLod(seen, vec2(vec2(c1_.x, c0_.y)), 0.0);
    vec4 _e95 = textureLod(seen, vec2(vec2(c0_.x, c1_.y)), 0.0);
    vec4 _e102 = textureLod(seen, vec2(c1_), 0.0);
    return ((a_1.y * ((a_1.x * _e72.x) + ((1.0 - a_1.x) * _e82.x))) + ((1.0 - a_1.y) * ((a_1.x * _e95.x) + ((1.0 - a_1.x) * _e102.x))));
}

float past(vec2 p, vec2 all_) {
    vec2 d = max(-(p), (p - all_));
    return max(d.x, d.y);
}

float random(vec2 p_1) {
    return fract((sin(dot(p_1, vec2(127.1, 311.7))) * 43758.547));
}

float noise(vec2 p_2) {
    vec2 i_1 = floor(p_2);
    vec2 f_1 = fract(p_2);
    vec2 u = ((f_1 * f_1) * (vec2(3.0) - (2.0 * f_1)));
    float _e10 = random(i_1);
    float _e15 = random((i_1 + vec2(1.0, 0.0)));
    float _e22 = random((i_1 + vec2(0.0, 1.0)));
    float _e27 = random((i_1 + vec2(1.0, 1.0)));
    return mix(mix(_e10, _e15, u.x), mix(_e22, _e27, u.x), u.y);
}

float clouds(vec2 p_3) {
    float _e1 = noise(p_3);
    float _e9 = noise(((p_3 * 2.03) + vec2(7.1)));
    float _e18 = noise(((p_3 * 4.11) - vec2(3.7)));
    float _e27 = noise(((p_3 * 8.3) + vec2(1.3)));
    return ((((_e1 * 0.5) + (_e9 * 0.27)) + (_e18 * 0.15)) + (_e27 * 0.08));
}

float through(float v_1, float unknown, float known) {
    return ((v_1 < 0.5) ? mix(unknown, known, (v_1 * 2.0)) : mix(known, 0.0, ((v_1 - 0.5) * 2.0)));
}

vec4 covered(float field_var, vec2 p_4, vec2 pixel, bool can_grade, S2_Look look) {
    float v_2 = 0.0;
    float over = 0.0;
    float old = 0.0;
    vec3 wash = vec3(0.0);
    vec3 cover = vec3(0.0);
    float a = 0.0;
    vec3 c = vec3(0.0);
    int kind = int((look.pattern.x + 0.5));
    float scale = max(look.pattern.y, 0.05);
    float t = look.pattern.w;
    v_2 = field_var;
    float _e21 = v_2;
    float _e25 = v_2;
    if ((((look.pattern.z > 0.0) && (_e21 > 0.01)) && (_e25 < 0.99))) {
        float _e29 = v_2;
        float _e40 = clouds((((p_4 * 0.35) / vec2(scale)) + vec2((t * 0.05), (t * 0.03))));
        v_2 = clamp((_e29 + (((_e40 - 0.5) * look.pattern.z) * 0.7)), 0.0, 1.0);
    }
    float _e52 = v_2;
    float _e56 = through(_e52, look.cover.w, 0.0);
    over = _e56;
    float _e58 = v_2;
    float _e62 = through(_e58, 0.0, look.explored.w);
    old = _e62;
    wash = look.explored.xyz;
    if ((!(can_grade) && (look.grade.x > 0.0))) {
        float v_1_ = v_2;
        float _e74 = old;
        old = max(_e74, ((clamp((1.0 - (abs((v_1_ - 0.5)) * 2.0)), 0.0, 1.0) * look.grade.x) * 0.45));
        vec3 _e91 = wash;
        wash = mix(_e91, (look.tint.xyz * 0.42), look.grade.x);
    }
    cover = look.cover.xyz;
    if ((kind == 1)) {
        vec2 q = ((p_4 / vec2((6.0 * scale))) + vec2((t * 0.012), (t * 0.007)));
        float _e114 = clouds(q);
        float _e119 = clouds((q + vec2(0.06, 0.08)));
        float shade = clamp((0.75 + ((_e114 - _e119) * 4.0)), 0.45, 1.15);
        cover = (mix(look.second.xyz, look.cover.xyz, smoothstep(0.25, 0.75, _e114)) * shade);
        vec3 _e137 = wash;
        vec3 _e138 = wash;
        float _e147 = clouds(((p_4 / vec2((3.0 * scale))) - vec2((t * 0.01))));
        wash = mix(_e137, (_e138 * (0.8 + (0.4 * _e147))), look.second.w);
    } else {
        if ((kind == 2)) {
            float _e164 = clouds((p_4 / vec2((4.0 * scale))));
            cover = (look.cover.xyz * (0.9 + (0.2 * _e164)));
            vec3 _e170 = cover;
            cover = mix(_e170, look.second.xyz, (((1.0 - smoothstep(0.0, 0.12, fract(((p_4.x + p_4.y) / (0.9 * scale))))) * 0.35) * look.second.w));
        } else {
            if ((kind == 3)) {
                vec2 f_2 = fract((p_4 / vec2(scale)));
                float d_1 = min(min(f_2.x, (1.0 - f_2.x)), min(f_2.y, (1.0 - f_2.y)));
                cover = mix(look.cover.xyz, look.second.xyz, ((1.0 - smoothstep(0.0, 0.04, d_1)) * look.second.w));
            } else {
                if ((kind == 4)) {
                    int _e223 = int(pixel.x);
                    int _e227 = int(pixel.y);
                    ivec2 q_1 = ivec2((_e223 - 4 * (_e223 / 4)), (_e227 - 4 * (_e227 / 4)));
                    int _e231 = q_1.x;
                    int _e236 = q_1.y;
                    int order = (((((_e231 - 2 * (_e231 / 2)) * 8) + ((_e236 - 2 * (_e236 / 2)) * 4)) + ((q_1.x / 2) * 2)) + (q_1.y / 2));
                    float least = ((float(order) + 0.5) / 16.0);
                    float _e259 = over;
                    over = (((_e259 / max(look.cover.w, 0.001)) > least) ? look.cover.w : 0.0);
                    float _e270 = old;
                    old = (((_e270 / max(look.explored.w, 0.001)) > least) ? look.explored.w : 0.0);
                }
            }
        }
    }
    float _e283 = old;
    int _e288 = int(pixel.y);
    if ((((look.grade.z > 0.0) && (_e283 > 0.0)) && ((_e288 - 3 * (_e288 / 3)) == 0))) {
        float _e294 = old;
        old = max(_e294, look.grade.z);
        vec3 _e298 = wash;
        wash = (_e298 * 0.5);
    }
    float _e301 = over;
    float _e302 = old;
    float _e303 = over;
    a = (_e301 + (_e302 * (1.0 - _e303)));
    vec3 _e309 = cover;
    float _e310 = over;
    vec3 _e312 = wash;
    float _e313 = old;
    float _e315 = over;
    float _e320 = a;
    c = (((_e309 * _e310) + ((_e312 * _e313) * (1.0 - _e315))) / vec3(max(_e320, 0.0001)));
    if ((look.edge.w > 0.0)) {
        float w = max(look.tint.w, 0.02);
        float _e334 = v_2;
        float d1_ = ((_e334 - 0.75) / w);
        float _e338 = v_2;
        float d2_ = ((_e338 - 0.25) / w);
        float _e345 = v_2;
        float line_var = (max((exp((-(d1_) * d1_)) * step(0.55, _e345)), (exp((-(d2_) * d2_)) * 0.8)) * look.edge.w);
        vec3 _e358 = c;
        float _e361 = a;
        c = mix(_e358, look.edge.xyz, (line_var / max((_e361 + line_var), 0.0001)));
        float _e367 = a;
        a = max(_e367, line_var);
    }
    vec3 _e369 = c;
    float _e370 = a;
    return vec4(_e369, _e370);
}

float line(vec2 p_5) {
    vec2 f_3 = fract(p_5);
    return (1.0 - smoothstep(0.015, 0.05, min(min(f_3.x, (1.0 - f_3.x)), min(f_3.y, (1.0 - f_3.y)))));
}

vec4 shown(vec4 c_1) {
    {
        vec3 display_2_ = c_1.xyz;
        vec3 c_3_ = max(display_2_, vec3(0.0));
        vec3 low_4_ = (c_3_ / vec3(12.92));
        vec3 high_5_ = pow(((c_3_ + vec3(0.055)) / vec3(1.055)), vec3(2.4));
        return vec4(vec3(((c_3_.x <= 0.04045) ? low_4_.x : high_5_.x), ((c_3_.y <= 0.04045) ? low_4_.y : high_5_.y), ((c_3_.z <= 0.04045) ? low_4_.z : high_5_.z)), c_1.w);
    }
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    float v = 0.0;
    bool local = false;
    float grid = 0.0;
    Sheet sheet = u0;
    vec2 all_2 = sheet.map.yz;
    vec2 p_6 = corner.place.xz;
    int style = int((sheet.map.w + 0.5));
    bool hard = (((style == 1) || (style == 2)) || (sheet.look.grade.w > 0.5));
    vec2 at_2 = (hard ? (floor(p_6) + vec2(0.5)) : p_6);
    if ((hard || (sheet.mode.w <= 0.5))) {
        vec4 _e39 = textureLod(tex0, vec2((at_2 / all_2)), 0.0);
        v = _e39.x;
    } else {
        float _e44 = field(tex0, (at_2 / all_2));
        v = _e44;
    }
    float _e45 = past(at_2, all_2);
    float outside = max(_e45, 0.0);
    if ((sheet.ground.x > 0.5)) {
        float _e54 = past(p_6, all_2);
        local = (_e54 <= -1.0);
    } else {
        local = false;
    }
    bool _e58 = local;
    if (_e58) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    float _e62 = v;
    v = (_e62 * (hard ? step(outside, 0.0) : (1.0 - smoothstep(0.0, 1.5, outside))));
    if ((style == 0)) {
        float _e74 = v;
        v = smoothstep(0.0, 1.0, _e74);
    }
    float _e78 = v;
    vec4 _e83 = covered(_e78, p_6, corner.position.xy, false, sheet.look);
    if (((sheet.grid.w > 0.0) && ((sheet.mode.z > 0.5) || (_e83.w > 0.01)))) {
        float _e101 = line(p_6);
        grid = (sheet.grid.w * _e101);
    }
    if (((style == 2) && (_e83.w > 0.01))) {
        float _e109 = grid;
        float _e110 = line(p_6);
        grid = max(_e109, (0.18 * _e110));
    }
    float _e114 = grid;
    grid = (_e114 * step(outside, 0.0));
    float _e119 = grid;
    float a_2 = max(_e83.w, _e119);
    if ((a_2 < 0.003)) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    float _e129 = grid;
    float _e131 = grid;
    vec4 _e138 = shown(vec4(mix(_e83.xyz, sheet.grid.xyz, (_e129 / max((_e83.w + _e131), 0.001))), a_2));
    _fs2p_location0 = _e138;
    return;
}
#else
struct S2_Look {
    vec4 cover;
    vec4 explored;
    vec4 edge;
    vec4 pattern;
    vec4 grade;
    vec4 tint;
    vec4 second;
};
struct Sheet {
    mat4x4 view_projection;
    vec4 colour;
    vec4 map;
    vec4 grid;
    vec4 mode;
    S2_Look look;
    vec4 ground;
};
struct Corner {
    vec4 position;
    vec3 place;
};
layout(std140) uniform U0 { Sheet u0; };

uniform highp sampler2D tex0;

smooth in vec3 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

float field(highp sampler2D seen, vec2 uv) {
    vec2 all_1 = vec2(vec2(ivec2(uvec2(textureSize(seen, 0).xy))));
    vec2 at_1 = ((uv * all_1) - vec2(0.5));
    vec2 i = floor(at_1);
    vec2 f = (at_1 - i);
    vec2 f2_ = (f * f);
    vec2 f3_ = (f2_ * f);
    vec2 w1_ = (((vec2(4.0) - (6.0 * f2_)) + (3.0 * f3_)) / vec2(6.0));
    vec2 w3_ = (f3_ / vec2(6.0));
    vec2 a_1 = (((((vec2(1.0) - (3.0 * f)) + (3.0 * f2_)) - f3_) / vec2(6.0)) + w1_);
    vec2 c0_ = (((i - vec2(0.5)) + (w1_ / a_1)) / all_1);
    vec2 c1_ = (((i + vec2(1.5)) + (w3_ / (((((vec2(1.0) + (3.0 * f)) + (3.0 * f2_)) - (3.0 * f3_)) / vec2(6.0)) + w3_))) / all_1);
    vec4 _e72 = textureLod(seen, vec2(c0_), 0.0);
    vec4 _e82 = textureLod(seen, vec2(vec2(c1_.x, c0_.y)), 0.0);
    vec4 _e95 = textureLod(seen, vec2(vec2(c0_.x, c1_.y)), 0.0);
    vec4 _e102 = textureLod(seen, vec2(c1_), 0.0);
    return ((a_1.y * ((a_1.x * _e72.x) + ((1.0 - a_1.x) * _e82.x))) + ((1.0 - a_1.y) * ((a_1.x * _e95.x) + ((1.0 - a_1.x) * _e102.x))));
}

float past(vec2 p, vec2 all_) {
    vec2 d = max(-(p), (p - all_));
    return max(d.x, d.y);
}

float random(vec2 p_1) {
    return fract((sin(dot(p_1, vec2(127.1, 311.7))) * 43758.547));
}

float noise(vec2 p_2) {
    vec2 i_1 = floor(p_2);
    vec2 f_1 = fract(p_2);
    vec2 u = ((f_1 * f_1) * (vec2(3.0) - (2.0 * f_1)));
    float _e10 = random(i_1);
    float _e15 = random((i_1 + vec2(1.0, 0.0)));
    float _e22 = random((i_1 + vec2(0.0, 1.0)));
    float _e27 = random((i_1 + vec2(1.0, 1.0)));
    return mix(mix(_e10, _e15, u.x), mix(_e22, _e27, u.x), u.y);
}

float clouds(vec2 p_3) {
    float _e1 = noise(p_3);
    float _e9 = noise(((p_3 * 2.03) + vec2(7.1)));
    float _e18 = noise(((p_3 * 4.11) - vec2(3.7)));
    float _e27 = noise(((p_3 * 8.3) + vec2(1.3)));
)"
R"(    return ((((_e1 * 0.5) + (_e9 * 0.27)) + (_e18 * 0.15)) + (_e27 * 0.08));
}

float through(float v_1, float unknown, float known) {
    return ((v_1 < 0.5) ? mix(unknown, known, (v_1 * 2.0)) : mix(known, 0.0, ((v_1 - 0.5) * 2.0)));
}

vec4 covered(float field_var, vec2 p_4, vec2 pixel, bool can_grade, S2_Look look) {
    float v_2 = 0.0;
    float over = 0.0;
    float old = 0.0;
    vec3 wash = vec3(0.0);
    vec3 cover = vec3(0.0);
    float a = 0.0;
    vec3 c = vec3(0.0);
    int kind = int((look.pattern.x + 0.5));
    float scale = max(look.pattern.y, 0.05);
    float t = look.pattern.w;
    v_2 = field_var;
    float _e21 = v_2;
    float _e25 = v_2;
    if ((((look.pattern.z > 0.0) && (_e21 > 0.01)) && (_e25 < 0.99))) {
        float _e29 = v_2;
        float _e40 = clouds((((p_4 * 0.35) / vec2(scale)) + vec2((t * 0.05), (t * 0.03))));
        v_2 = clamp((_e29 + (((_e40 - 0.5) * look.pattern.z) * 0.7)), 0.0, 1.0);
    }
    float _e52 = v_2;
    float _e56 = through(_e52, look.cover.w, 0.0);
    over = _e56;
    float _e58 = v_2;
    float _e62 = through(_e58, 0.0, look.explored.w);
    old = _e62;
    wash = look.explored.xyz;
    if ((!(can_grade) && (look.grade.x > 0.0))) {
        float v_1_ = v_2;
        float _e74 = old;
        old = max(_e74, ((clamp((1.0 - (abs((v_1_ - 0.5)) * 2.0)), 0.0, 1.0) * look.grade.x) * 0.45));
        vec3 _e91 = wash;
        wash = mix(_e91, (look.tint.xyz * 0.42), look.grade.x);
    }
    cover = look.cover.xyz;
    if ((kind == 1)) {
        vec2 q = ((p_4 / vec2((6.0 * scale))) + vec2((t * 0.012), (t * 0.007)));
        float _e114 = clouds(q);
        float _e119 = clouds((q + vec2(0.06, 0.08)));
        float shade = clamp((0.75 + ((_e114 - _e119) * 4.0)), 0.45, 1.15);
        cover = (mix(look.second.xyz, look.cover.xyz, smoothstep(0.25, 0.75, _e114)) * shade);
        vec3 _e137 = wash;
        vec3 _e138 = wash;
        float _e147 = clouds(((p_4 / vec2((3.0 * scale))) - vec2((t * 0.01))));
        wash = mix(_e137, (_e138 * (0.8 + (0.4 * _e147))), look.second.w);
    } else {
        if ((kind == 2)) {
            float _e164 = clouds((p_4 / vec2((4.0 * scale))));
            cover = (look.cover.xyz * (0.9 + (0.2 * _e164)));
            vec3 _e170 = cover;
            cover = mix(_e170, look.second.xyz, (((1.0 - smoothstep(0.0, 0.12, fract(((p_4.x + p_4.y) / (0.9 * scale))))) * 0.35) * look.second.w));
        } else {
            if ((kind == 3)) {
                vec2 f_2 = fract((p_4 / vec2(scale)));
                float d_1 = min(min(f_2.x, (1.0 - f_2.x)), min(f_2.y, (1.0 - f_2.y)));
                cover = mix(look.cover.xyz, look.second.xyz, ((1.0 - smoothstep(0.0, 0.04, d_1)) * look.second.w));
            } else {
                if ((kind == 4)) {
                    int _e223 = int(pixel.x);
                    int _e227 = int(pixel.y);
                    ivec2 q_1 = ivec2((_e223 - 4 * (_e223 / 4)), (_e227 - 4 * (_e227 / 4)));
                    int _e231 = q_1.x;
                    int _e236 = q_1.y;
                    int order = (((((_e231 - 2 * (_e231 / 2)) * 8) + ((_e236 - 2 * (_e236 / 2)) * 4)) + ((q_1.x / 2) * 2)) + (q_1.y / 2));
                    float least = ((float(order) + 0.5) / 16.0);
                    float _e259 = over;
                    over = (((_e259 / max(look.cover.w, 0.001)) > least) ? look.cover.w : 0.0);
                    float _e270 = old;
                    old = (((_e270 / max(look.explored.w, 0.001)) > least) ? look.explored.w : 0.0);
                }
            }
        }
    }
    float _e283 = old;
    int _e288 = int(pixel.y);
    if ((((look.grade.z > 0.0) && (_e283 > 0.0)) && ((_e288 - 3 * (_e288 / 3)) == 0))) {
        float _e294 = old;
        old = max(_e294, look.grade.z);
        vec3 _e298 = wash;
        wash = (_e298 * 0.5);
    }
    float _e301 = over;
    float _e302 = old;
    float _e303 = over;
    a = (_e301 + (_e302 * (1.0 - _e303)));
    vec3 _e309 = cover;
    float _e310 = over;
    vec3 _e312 = wash;
    float _e313 = old;
    float _e315 = over;
    float _e320 = a;
    c = (((_e309 * _e310) + ((_e312 * _e313) * (1.0 - _e315))) / vec3(max(_e320, 0.0001)));
    if ((look.edge.w > 0.0)) {
        float w = max(look.tint.w, 0.02);
        float _e334 = v_2;
        float d1_ = ((_e334 - 0.75) / w);
        float _e338 = v_2;
        float d2_ = ((_e338 - 0.25) / w);
        float _e345 = v_2;
        float line_var = (max((exp((-(d1_) * d1_)) * step(0.55, _e345)), (exp((-(d2_) * d2_)) * 0.8)) * look.edge.w);
        vec3 _e358 = c;
        float _e361 = a;
        c = mix(_e358, look.edge.xyz, (line_var / max((_e361 + line_var), 0.0001)));
        float _e367 = a;
        a = max(_e367, line_var);
    }
    vec3 _e369 = c;
    float _e370 = a;
    return vec4(_e369, _e370);
}

float line(vec2 p_5) {
    vec2 f_3 = fract(p_5);
    return (1.0 - smoothstep(0.015, 0.05, min(min(f_3.x, (1.0 - f_3.x)), min(f_3.y, (1.0 - f_3.y)))));
}

vec4 shown(vec4 c_1) {
    return c_1;
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    float v = 0.0;
    bool local = false;
    float grid = 0.0;
    Sheet sheet = u0;
    vec2 all_2 = sheet.map.yz;
    vec2 p_6 = corner.place.xz;
    int style = int((sheet.map.w + 0.5));
    bool hard = (((style == 1) || (style == 2)) || (sheet.look.grade.w > 0.5));
    vec2 at_2 = (hard ? (floor(p_6) + vec2(0.5)) : p_6);
    if ((hard || (sheet.mode.w <= 0.5))) {
        vec4 _e39 = textureLod(tex0, vec2((at_2 / all_2)), 0.0);
        v = _e39.x;
    } else {
        float _e44 = field(tex0, (at_2 / all_2));
        v = _e44;
    }
    float _e45 = past(at_2, all_2);
    float outside = max(_e45, 0.0);
    if ((sheet.ground.x > 0.5)) {
        float _e54 = past(p_6, all_2);
        local = (_e54 <= -1.0);
    } else {
        local = false;
    }
    bool _e58 = local;
    if (_e58) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    float _e62 = v;
    v = (_e62 * (hard ? step(outside, 0.0) : (1.0 - smoothstep(0.0, 1.5, outside))));
    if ((style == 0)) {
        float _e74 = v;
        v = smoothstep(0.0, 1.0, _e74);
    }
    float _e78 = v;
    vec4 _e83 = covered(_e78, p_6, corner.position.xy, false, sheet.look);
    if (((sheet.grid.w > 0.0) && ((sheet.mode.z > 0.5) || (_e83.w > 0.01)))) {
        float _e101 = line(p_6);
        grid = (sheet.grid.w * _e101);
    }
    if (((style == 2) && (_e83.w > 0.01))) {
        float _e109 = grid;
        float _e110 = line(p_6);
        grid = max(_e109, (0.18 * _e110));
    }
    float _e114 = grid;
    grid = (_e114 * step(outside, 0.0));
    float _e119 = grid;
    float a_2 = max(_e83.w, _e119);
    if ((a_2 < 0.003)) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    float _e129 = grid;
    float _e131 = grid;
    vec4 _e138 = shown(vec4(mix(_e83.xyz, sheet.grid.xyz, (_e129 / max((_e83.w + _e131), 0.001))), a_2));
    _fs2p_location0 = _e138;
    return;
}
#endif
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if NEMI_HDR
struct S2_Look {
    float4 cover;
    float4 explored;
    float4 edge;
    float4 pattern;
    float4 grade;
    float4 tint;
    float4 second;
};

struct Sheet {
    float4x4 view_projection;
    float4 colour;
    float4 map;
    float4 grid;
    float4 mode;
    S2_Look look;
    float4 ground;
};

struct Corner {
    float4 position [[position]];
    float3 place [[user(locn0)]];
};

struct vs_main_in {
    float3 at [[attribute(0)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]], constant Sheet& sheet [[buffer(1)]]) {
    float3 at = in_.at;
    return Corner{sheet.view_projection * float4(at, 1.0f), at};
}

inline __attribute__((always_inline)) float field(texture2d<float> seen, sampler seen_sampler, float2 uv) {
    float2 all_ = float2(float2(int2(int(seen.get_width()), int(seen.get_height()))));
    float2 at = uv * all_ - 0.5f;
    float2 i = floor(at);
    float2 f = at - i;
    float2 f2 = f * f;
    float2 f3 = f2 * f;
    float2 w1 = (4.0f - 6.0f * f2 + 3.0f * f3) / 6.0f;
    float2 w3 = f3 / 6.0f;
    float2 a = (1.0f - 3.0f * f + 3.0f * f2 - f3) / 6.0f + w1;
    float2 c0 = (i - 0.5f + w1 / a) / all_;
    float2 c1 = (i + 1.5f + w3 / ((1.0f + 3.0f * f + 3.0f * f2 - 3.0f * f3) / 6.0f + w3)) / all_;
    return a.y * (a.x * seen.sample(seen_sampler, c0, level(0.0f)).x + (1.0f - a.x) * seen.sample(seen_sampler, float2(c1.x, c0.y), level(0.0f)).x) + (1.0f - a.y) * (a.x * seen.sample(seen_sampler, float2(c0.x, c1.y), level(0.0f)).x + (1.0f - a.x) * seen.sample(seen_sampler, c1, level(0.0f)).x);
}

inline __attribute__((always_inline)) float past(float2 p, float2 all_) {
    float2 d = max(-p, p - all_);
    return max(d.x, d.y);
}

inline __attribute__((always_inline)) float random(float2 p) {
    return fract(sin(dot(p, float2(127.1f, 311.7f))) * 43758.547f);
}

inline __attribute__((always_inline)) float noise(float2 p) {
    float2 i = floor(p);
    float2 f = fract(p);
    float2 u = f * f * (3.0f - 2.0f * f);
    return mix(mix(random(i), random(i + float2(1.0f, 0.0f)), u.x), mix(random(i + float2(0.0f, 1.0f)), random(i + float2(1.0f, 1.0f)), u.x), u.y);
}

inline __attribute__((always_inline)) float clouds(float2 p) {
    return noise(p) * 0.5f + noise(p * 2.03f + 7.1f) * 0.27f + noise(p * 4.11f - 3.7f) * 0.15f + noise(p * 8.3f + 1.3f) * 0.08f;
}

inline __attribute__((always_inline)) float through(float v, float unknown, float known) {
    return select(mix(known, 0.0f, (v - 0.5f) * 2.0f), mix(unknown, known, v * 2.0f), v < 0.5f);
}

inline __attribute__((always_inline)) float memory(float v) {
    return clamp(1.0f - abs(v - 0.5f) * 2.0f, 0.0f, 1.0f);
}

inline __attribute__((always_inline)) float4 covered(float field_var, float2 p, float2 pixel, bool can_grade, S2_Look look) {
    int kind = int(look.pattern.x + 0.5f);
    float scale = max(look.pattern.y, 0.05f);
    float t = look.pattern.w;
    float v = field_var;
    if (((look.pattern.z > 0.0f) && (v > 0.01f)) && (v < 0.99f)) {
        v = clamp(v + (clouds(p * 0.35f / scale + float2(t * 0.05f, t * 0.03f)) - 0.5f) * look.pattern.z * 0.7f, 0.0f, 1.0f);
    }
    float over = through(v, look.cover.w, 0.0f);
    float old = through(v, 0.0f, look.explored.w);
    float3 wash = look.explored.xyz;
    if ((!can_grade) && (look.grade.x > 0.0f)) {
        old = max(old, memory(v) * look.grade.x * 0.45f);
        wash = mix(wash, look.tint.xyz * 0.42f, look.grade.x);
    }
    float3 cover = look.cover.xyz;
    if (kind == 1) {
        float2 q = p / (6.0f * scale) + float2(t * 0.012f, t * 0.007f);
        float n = clouds(q);
        float shade = clamp(0.75f + (n - clouds(q + float2(0.06f, 0.08f))) * 4.0f, 0.45f, 1.15f);
        cover = mix(look.second.xyz, look.cover.xyz, smoothstep(0.25f, 0.75f, n)) * shade;
        wash = mix(wash, wash * (0.8f + 0.4f * clouds(p / (3.0f * scale) - t * 0.01f)), look.second.w);
    } else if (kind == 2) {
        cover = look.cover.xyz * (0.9f + 0.2f * clouds(p / (4.0f * scale)));
        cover = mix(cover, look.second.xyz, (1.0f - smoothstep(0.0f, 0.12f, fract((p.x + p.y) / (0.9f * scale)))) * 0.35f * look.second.w);
    } else if (kind == 3) {
        float2 f = fract(p / scale);
        float d = min(min(f.x, 1.0f - f.x), min(f.y, 1.0f - f.y));
        cover = mix(look.cover.xyz, look.second.xyz, (1.0f - smoothstep(0.0f, 0.04f, d)) * look.second.w);
    } else if (kind == 4) {
        int2 q = int2(int(pixel.x) % 4, int(pixel.y) % 4);
        int order = (q.x % 2) * 8 + (q.y % 2) * 4 + q.x / 2 * 2 + q.y / 2;
        float least = (float(order) + 0.5f) / 16.0f;
        over = select(0.0f, look.cover.w, over / max(look.cover.w, 0.001f) > least);
        old = select(0.0f, look.explored.w, old / max(look.explored.w, 0.001f) > least);
    }
    if (((look.grade.z > 0.0f) && (old > 0.0f)) && ((int(pixel.y) % 3) == 0)) {
        old = max(old, look.grade.z);
        wash = wash * 0.5f;
    }
    float a = over + old * (1.0f - over);
    float3 c = (cover * over + wash * old * (1.0f - over)) / max(a, 0.0001f);
    if (look.edge.w > 0.0f) {
        float w = max(look.tint.w, 0.02f);
        float d1 = (v - 0.75f) / w;
        float d2 = (v - 0.25f) / w;
        float line_var = max(exp((-d1) * d1) * step(0.55f, v), exp((-d2) * d2) * 0.8f) * look.edge.w;
        c = mix(c, look.edge.xyz, line_var / max(a + line_var, 0.0001f));
        a = max(a, line_var);
    }
    return float4(c, a);
}

inline __attribute__((always_inline)) float line(float2 p) {
    float2 f = fract(p);
    return 1.0f - smoothstep(0.015f, 0.05f, min(min(f.x, 1.0f - f.x), min(f.y, 1.0f - f.y)));
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float4 shown(float4 c) {
    {
        return float4(from_srgb(c.xyz), c.w);
    }
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Sheet& sheet [[buffer(1)]], texture2d<float> seen [[texture(0)]], sampler seen_sampler [[sampler(0)]]) {
    float2 all_ = sheet.map.yz;
    float2 p = corner.place.xz;
    int style = int(sheet.map.w + 0.5f);
    bool hard = ((style == 1) || (style == 2)) || (sheet.look.grade.w > 0.5f);
    float2 at = select(p, floor(p) + 0.5f, hard);
    float v = 0.0f;
    if (hard || (sheet.mode.w <= 0.5f)) {
        v = seen.sample(seen_sampler, at / all_, level(0.0f)).x;
    } else {
        v = field(seen, seen_sampler, at / all_);
    }
    float outside = max(past(at, all_), 0.0f);
    if ((sheet.ground.x > 0.5f) && (past(p, all_) <= (-1.0f))) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    v = v * select(1.0f - smoothstep(0.0f, 1.5f, outside), step(outside, 0.0f), hard);
    if (style == 0) {
        v = smoothstep(0.0f, 1.0f, v);
    }
    float4 fog = covered(v, p, corner.position.xy, false, sheet.look);
    float grid = 0.0f;
    if ((sheet.grid.w > 0.0f) && ((sheet.mode.z > 0.5f) || (fog.w > 0.01f))) {
        grid = sheet.grid.w * line(p);
    }
    if ((style == 2) && (fog.w > 0.01f)) {
        grid = max(grid, 0.18f * line(p));
    }
    grid = grid * step(outside, 0.0f);
    float a = max(fog.w, grid);
    if (a < 0.003f) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    return shown(float4(mix(fog.xyz, sheet.grid.xyz, grid / max(fog.w + grid, 0.001f)), a));
}
#else
struct S2_Look {
    float4 cover;
    float4 explored;
    float4 edge;
    float4 pattern;
    float4 grade;
    float4 tint;
    float4 second;
};

struct Sheet {
    float4x4 view_projection;
    float4 colour;
    float4 map;
    float4 grid;
    float4 mode;
    S2_Look look;
    float4 ground;
};

struct Corner {
    float4 position [[position]];
    float3 place [[user(locn0)]];
};

struct vs_main_in {
    float3 at [[attribute(0)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]], constant Sheet& sheet [[buffer(1)]]) {
    float3 at = in_.at;
    return Corner{sheet.view_projection * float4(at, 1.0f), at};
}

inline __attribute__((always_inline)) float field(texture2d<float> seen, sampler seen_sampler, float2 uv) {
    float2 all_ = float2(float2(int2(int(seen.get_width()), int(seen.get_height()))));
    float2 at = uv * all_ - 0.5f;
    float2 i = floor(at);
    float2 f = at - i;
    float2 f2 = f * f;
    float2 f3 = f2 * f;
    float2 w1 = (4.0f - 6.0f * f2 + 3.0f * f3) / 6.0f;
    float2 w3 = f3 / 6.0f;
    float2 a = (1.0f - 3.0f * f + 3.0f * f2 - f3) / 6.0f + w1;
    float2 c0 = (i - 0.5f + w1 / a) / all_;
    float2 c1 = (i + 1.5f + w3 / ((1.0f + 3.0f * f + 3.0f * f2 - 3.0f * f3) / 6.0f + w3)) / all_;
    return a.y * (a.x * seen.sample(seen_sampler, c0, level(0.0f)).x + (1.0f - a.x) * seen.sample(seen_sampler, float2(c1.x, c0.y), level(0.0f)).x) + (1.0f - a.y) * (a.x * seen.sample(seen_sampler, float2(c0.x, c1.y), level(0.0f)).x + (1.0f - a.x) * seen.sample(seen_sampler, c1, level(0.0f)).x);
}

inline __attribute__((always_inline)) float past(float2 p, float2 all_) {
    float2 d = max(-p, p - all_);
    return max(d.x, d.y);
}

inline __attribute__((always_inline)) float random(float2 p) {
    return fract(sin(dot(p, float2(127.1f, 311.7f))) * 43758.547f);
}

inline __attribute__((always_inline)) float noise(float2 p) {
    float2 i = floor(p);
    float2 f = fract(p);
    float2 u = f * f * (3.0f - 2.0f * f);
    return mix(mix(random(i), random(i + float2(1.0f, 0.0f)), u.x), mix(random(i + float2(0.0f, 1.0f)), random(i + float2(1.0f, 1.0f)), u.x), u.y);
}

inline __attribute__((always_inline)) float clouds(float2 p) {
    return noise(p) * 0.5f + noise(p * 2.03f + 7.1f) * 0.27f + noise(p * 4.11f - 3.7f) * 0.15f + noise(p * 8.3f + 1.3f) * 0.08f;
}

inline __attribute__((always_inline)) float through(float v, float unknown, float known) {
    return select(mix(known, 0.0f, (v - 0.5f) * 2.0f), mix(unknown, known, v * 2.0f), v < 0.5f);
}

inline __attribute__((always_inline)) float memory(float v) {
    return clamp(1.0f - abs(v - 0.5f) * 2.0f, 0.0f, 1.0f);
}

inline __attribute__((always_inline)) float4 covered(float field_var, float2 p, float2 pixel, bool can_grade, S2_Look look) {
    int kind = int(look.pattern.x + 0.5f);
    float scale = max(look.pattern.y, 0.05f);
    float t = look.pattern.w;
    float v = field_var;
    if (((look.pattern.z > 0.0f) && (v > 0.01f)) && (v < 0.99f)) {
        v = clamp(v + (clouds(p * 0.35f / scale + float2(t * 0.05f, t * 0.03f)) - 0.5f) * look.pattern.z * 0.7f, 0.0f, 1.0f);
    }
    float over = through(v, look.cover.w, 0.0f);
    float old = through(v, 0.0f, look.explored.w);
    float3 wash = look.explored.xyz;
    if ((!can_grade) && (look.grade.x > 0.0f)) {
        old = max(old, memory(v) * look.grade.x * 0.45f);
        wash = mix(wash, look.tint.xyz * 0.42f, look.grade.x);
    }
    float3 cover = look.cover.xyz;
    if (kind == 1) {
        float2 q = p / (6.0f * scale) + float2(t * 0.012f, t * 0.007f);
        float n = clouds(q);
        float shade = clamp(0.75f + (n - clouds(q + float2(0.06f, 0.08f))) * 4.0f, 0.45f, 1.15f);
        cover = mix(look.second.xyz, look.cover.xyz, smoothstep(0.25f, 0.75f, n)) * shade;
        wash = mix(wash, wash * (0.8f + 0.4f * clouds(p / (3.0f * scale) - t * 0.01f)), look.second.w);
    } else if (kind == 2) {
        cover = look.cover.xyz * (0.9f + 0.2f * clouds(p / (4.0f * scale)));
        cover = mix(cover, look.second.xyz, (1.0f - smoothstep(0.0f, 0.12f, fract((p.x + p.y) / (0.9f * scale)))) * 0.35f * look.second.w);
    } else if (kind == 3) {
        float2 f = fract(p / scale);
        float d = min(min(f.x, 1.0f - f.x), min(f.y, 1.0f - f.y));
        cover = mix(look.cover.xyz, look.second.xyz, (1.0f - smoothstep(0.0f, 0.04f, d)) * look.second.w);
    } else if (kind == 4) {
)"
R"(        int2 q = int2(int(pixel.x) % 4, int(pixel.y) % 4);
        int order = (q.x % 2) * 8 + (q.y % 2) * 4 + q.x / 2 * 2 + q.y / 2;
        float least = (float(order) + 0.5f) / 16.0f;
        over = select(0.0f, look.cover.w, over / max(look.cover.w, 0.001f) > least);
        old = select(0.0f, look.explored.w, old / max(look.explored.w, 0.001f) > least);
    }
    if (((look.grade.z > 0.0f) && (old > 0.0f)) && ((int(pixel.y) % 3) == 0)) {
        old = max(old, look.grade.z);
        wash = wash * 0.5f;
    }
    float a = over + old * (1.0f - over);
    float3 c = (cover * over + wash * old * (1.0f - over)) / max(a, 0.0001f);
    if (look.edge.w > 0.0f) {
        float w = max(look.tint.w, 0.02f);
        float d1 = (v - 0.75f) / w;
        float d2 = (v - 0.25f) / w;
        float line_var = max(exp((-d1) * d1) * step(0.55f, v), exp((-d2) * d2) * 0.8f) * look.edge.w;
        c = mix(c, look.edge.xyz, line_var / max(a + line_var, 0.0001f));
        a = max(a, line_var);
    }
    return float4(c, a);
}

inline __attribute__((always_inline)) float line(float2 p) {
    float2 f = fract(p);
    return 1.0f - smoothstep(0.015f, 0.05f, min(min(f.x, 1.0f - f.x), min(f.y, 1.0f - f.y)));
}

inline __attribute__((always_inline)) float4 shown(float4 c) {
    return c;
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Sheet& sheet [[buffer(1)]], texture2d<float> seen [[texture(0)]], sampler seen_sampler [[sampler(0)]]) {
    float2 all_ = sheet.map.yz;
    float2 p = corner.place.xz;
    int style = int(sheet.map.w + 0.5f);
    bool hard = ((style == 1) || (style == 2)) || (sheet.look.grade.w > 0.5f);
    float2 at = select(p, floor(p) + 0.5f, hard);
    float v = 0.0f;
    if (hard || (sheet.mode.w <= 0.5f)) {
        v = seen.sample(seen_sampler, at / all_, level(0.0f)).x;
    } else {
        v = field(seen, seen_sampler, at / all_);
    }
    float outside = max(past(at, all_), 0.0f);
    if ((sheet.ground.x > 0.5f) && (past(p, all_) <= (-1.0f))) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    v = v * select(1.0f - smoothstep(0.0f, 1.5f, outside), step(outside, 0.0f), hard);
    if (style == 0) {
        v = smoothstep(0.0f, 1.0f, v);
    }
    float4 fog = covered(v, p, corner.position.xy, false, sheet.look);
    float grid = 0.0f;
    if ((sheet.grid.w > 0.0f) && ((sheet.mode.z > 0.5f) || (fog.w > 0.01f))) {
        grid = sheet.grid.w * line(p);
    }
    if ((style == 2) && (fog.w > 0.01f)) {
        grid = max(grid, 0.18f * line(p));
    }
    grid = grid * step(outside, 0.0f);
    float a = max(fog.w, grid);
    if (a < 0.003f) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    return shown(float4(mix(fog.xyz, sheet.grid.xyz, grid / max(fog.w + grid, 0.001f)), a));
}
#endif
)");

} // namespace nemi::render::fog_sheet
