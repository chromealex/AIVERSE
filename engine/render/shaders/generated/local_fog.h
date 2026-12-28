// Made by tools/fledge/shaders.py from local_fog.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::local_fog {

inline constexpr const char* kVertex = R"(
struct Corner {
    vec4 position;
    vec2 screen;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    Corner _tmp_return = Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.screen;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    vec2 screen;
};
layout(std140) uniform U0 { vec4 u0[147]; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

uniform highp sampler2D tex3;

uniform highp sampler2D tex4;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

float random(vec3 cell) {
    uint h = 0u;
    uint x = (uint(int(cell.x)) & 255u);
    uint y = (uint(int(cell.y)) & 255u);
    uint z = (uint(int(cell.z)) & 255u);
    h = (((x * 1597334677u) + (y * 3812015801u)) + (z * 2798796415u));
    uint _e25 = h;
    uint _e26 = h;
    h = ((_e25 ^ (_e26 >> 16u)) * 2246822519u);
    uint _e32 = h;
    uint _e33 = h;
    h = (_e32 ^ (_e33 >> 13u));
    uint _e37 = h;
    return (float((_e37 & 65535u)) / 65535.0);
}

vec2 slab(float o, float d, float half_, vec2 hit) {
    if ((abs(d) < 1e-6)) {
        return ((abs(o) > half_) ? vec2(1.0, -1.0) : hit);
    }
    float a = ((-(half_) - o) / d);
    float b = ((half_ - o) / d);
    return vec2(max(hit.x, min(a, b)), min(hit.y, max(a, b)));
}

float noise(vec3 p) {
    vec3 i_10 = floor(p);
    vec3 d_1 = (p - i_10);
    vec3 f = ((d_1 * d_1) * (vec3(3.0) - (2.0 * d_1)));
    float _e10 = random(i_10);
    float _e16 = random((i_10 + vec3(1.0, 0.0, 0.0)));
    float _e24 = random((i_10 + vec3(0.0, 1.0, 0.0)));
    float _e30 = random((i_10 + vec3(1.0, 1.0, 0.0)));
    float low_1 = mix(mix(_e10, _e16, f.x), mix(_e24, _e30, f.x), f.y);
    float _e40 = random((i_10 + vec3(0.0, 0.0, 1.0)));
    float _e46 = random((i_10 + vec3(1.0, 0.0, 1.0)));
    float _e54 = random((i_10 + vec3(0.0, 1.0, 1.0)));
    float _e58 = random((i_10 + vec3(1.0)));
    float high = mix(mix(_e40, _e46, f.x), mix(_e54, _e58, f.x), f.y);
    return mix(low_1, high, f.z);
}

float sun_depth(highp sampler2D sun_map, vec2 uv) {
    ivec2 all_1 = ivec2(uvec2(textureSize(sun_map, 0).xy));
    vec4 _e18 = texelFetch(sun_map, min(max(ivec2(ivec2(floor((uv * vec2(vec2(all_1)))))), ivec2(0)), (all_1 - ivec2(1))), 0);
    return _e18.x;
}

float compared(highp sampler2D sun_map_1, vec2 uv_1, float depth) {
    vec2 all_2 = vec2(vec2(ivec2(uvec2(textureSize(sun_map_1, 0).xy))));
    vec2 p_7 = ((uv_1 * all_2) - vec2(0.5));
    vec2 f_1 = fract(p_7);
    vec2 base = ((floor(p_7) + vec2(0.5)) / all_2);
    vec2 t = (vec2(1.0) / all_2);
    float _e20 = sun_depth(sun_map_1, base);
    float _e26 = sun_depth(sun_map_1, (base + vec2(t.x, 0.0)));
    float _e34 = sun_depth(sun_map_1, (base + vec2(0.0, t.y)));
    float _e37 = sun_depth(sun_map_1, (base + t));
    return mix(mix(step(depth, _e20), step(depth, _e26), f_1.x), mix(step(depth, _e34), step(depth, _e37), f_1.x), f_1.y);
}

vec2 picture_uv_buf0_(vec2 p_1) {
    float _e9 = u0[8].z;
    return vec2(p_1.x, ((_e9 > 0.5) ? (1.0 - p_1.y) : p_1.y));
}

mat4x4 matrix_buf1_(int from) {
    vec4 _e3 = u0[from];
    vec4 _e8 = u0[(from + 1)];
    vec4 _e13 = u0[(from + 2)];
    vec4 _e18 = u0[(from + 3)];
    return mat4x4(_e3, _e8, _e13, _e18);
}

vec3 half_size_buf2_(int i_3) {
    float _e6 = u0[(28 + i_3)].w;
    float _e12 = u0[(44 + i_3)].w;
    float _e18 = u0[(60 + i_3)].w;
    return vec3(_e6, _e12, _e18);
}

vec3 in_axes_buf3_(int i_4, vec3 v) {
    vec4 _e6 = u0[(28 + i_4)];
    vec4 _e13 = u0[(44 + i_4)];
    vec4 _e20 = u0[(60 + i_4)];
    return vec3(dot(v, _e6.xyz), dot(v, _e13.xyz), dot(v, _e20.xyz));
}

float inside_of_buf4_(int i_5, vec3 p_2) {
    float out_ = 0.0;
    vec4 _e6 = u0[(12 + i_5)];
    vec3 _e9 = in_axes_buf3_(i_5, (p_2 - _e6.xyz));
    float _e16 = u0[(28 + i_5)].w;
    out_ = (length(_e9) - _e16);
    float _e24 = u0[(12 + i_5)].w;
    if ((_e24 > 0.5)) {
        vec3 _e28 = half_size_buf2_(i_5);
        vec3 d_2 = (abs(_e9) - _e28);
        out_ = (length(max(d_2, vec3(0.0))) + min(max(d_2.x, max(d_2.y, d_2.z)), 0.0));
    }
    float soft = u0[(92 + i_5)].x;
    if ((soft > 0.0)) {
        float _e51 = out_;
        return (1.0 - smoothstep(-(soft), 0.0, _e51));
    }
    float _e56 = out_;
    return ((_e56 <= 0.0) ? 1.0 : 0.0);
}

float freed_buf5_(vec3 p_3) {
    float free = 0.0;
    int i_6 = 8;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e30 = i_6;
            i_6 = (_e30 + 1);
        }
        loop_init = false;
        int _e6 = i_6;
        if ((_e6 < 16)) {
        } else {
            break;
        }
        {
            int _e9 = i_6;
            float _e14 = u0[(76 + _e9)].w;
            if ((_e14 > 0.0)) {
                float _e17 = free;
                int _e19 = i_6;
                float _e24 = u0[(76 + _e19)].w;
                int _e25 = i_6;
                float _e26 = inside_of_buf4_(_e25, p_3);
                free = max(_e17, (_e24 * _e26));
            }
        }
    }
    float _e32 = free;
    return _e32;
}

float structure_buf6_(int i_7, vec3 p_4, float inside) {
    vec3 q = vec3(0.0);
    float crest = 0.0;
    vec4 scale = u0[(108 + i_7)];
    vec4 shape = u0[(116 + i_7)];
    vec4 detail = u0[(132 + i_7)];
    vec4 _e24 = u0[(124 + i_7)];
    q = ((p_4 / scale.xyz) + _e24.xyz);
    if ((detail.x > 0.0)) {
        float _e35 = q.x;
        float _e37 = q.z;
        float _e40 = noise(vec3(_e35, 19.0, _e37));
        crest = (detail.x * ((2.0 * _e40) - 1.0));
    }
    float _e49 = crest;
    float weight_1 = exp((-(max(((p_4.y - shape.z) - _e49), 0.0)) * shape.w));
    if ((scale.w <= 0.0)) {
        return weight_1;
    }
    if ((detail.y > 0.0)) {
        vec3 _e63 = q;
        float _e69 = noise((_e63 + vec3(5.0, 19.0, 37.0)));
        vec3 _e70 = q;
        float _e76 = noise((_e70 + vec3(31.0, 7.0, 13.0)));
        vec3 _e77 = q;
        float _e83 = noise((_e77 + vec3(17.0, 43.0, 3.0)));
        vec3 warp = vec3(_e69, _e76, _e83);
        vec3 _e85 = q;
        q = (_e85 + (detail.y * (warp - vec3(0.5))));
    }
    vec3 _e92 = q;
    float _e93 = noise(_e92);
    vec3 _e96 = q;
    float _e104 = noise(((_e96 * 2.0) + vec3(17.0, 31.0, 7.0)));
    vec3 _e108 = q;
    float _e116 = noise(((_e108 * 4.0) + vec3(43.0, 11.0, 29.0)));
    float n_1 = (((0.57 * _e93) + (0.28 * _e104)) + (0.15 * _e116));
    float least = ((1.0 - shape.x) + ((1.0 - inside) * detail.z));
    return (weight_1 * mix(1.0, smoothstep(least, (least + shape.y), n_1), scale.w));
}

vec2 over_field_buf7_(highp sampler2D field, highp sampler2D ground, vec3 p_5) {
    float low = 0.0;
    vec4 _e8 = u0[141];
    vec4 _e13 = u0[141];
    vec2 at_3 = ((p_5.xz - _e8.xy) * _e13.zw);
    vec4 _e26 = u0[141];
    vec2 past = (max(max(-(at_3), (at_3 - vec2(1.0))), vec2(0.0)) / _e26.zw);
    vec4 _e35 = textureLod(field, vec2(clamp(at_3, vec2(0.0), vec2(1.0))), 0.0);
    float v_1 = (_e35.x * (1.0 - smoothstep(0.0, 1.5, max(past.x, past.y))));
    vec4 weights = u0[142];
    float m = ((v_1 < 0.5) ? mix(weights.x, weights.y, (v_1 * 2.0)) : mix(weights.y, weights.z, ((v_1 - 0.5) * 2.0)));
    vec4 shape_1 = u0[143];
    if ((shape_1.y <= 0.0)) {
        return vec2(m, 1.0);
    }
    low = shape_1.x;
    float _e77 = u0[146].z;
    if ((_e77 > 0.5)) {
        vec4 _e83 = u0[145];
        vec4 _e88 = u0[145];
        vec2 place = clamp(((p_5.xz - _e83.xy) * _e88.zw), vec2(0.0), vec2(1.0));
        float _e99 = u0[146].x;
        vec4 _e101 = textureLod(ground, vec2(place), 0.0);
        float _e106 = u0[146].y;
        low = (_e99 + (_e101.x * _e106));
    }
    vec4 rim = u0[144];
    if ((rim.x > 0.5)) {
        float _e116 = low;
        float h_1 = max((p_5.y - _e116), 0.0);
        float d_3 = ((v_1 - 0.75) / rim.z);
        return vec2(((m * (1.0 - smoothstep(0.0, shape_1.y, h_1))) + ((rim.y * exp((-(d_3) * d_3))) * (1.0 - smoothstep(0.0, (shape_1.y * 1.8), h_1)))), 1.0);
    }
    if ((m <= 0.0)) {
        return vec2(0.0, 1.0);
    }
    vec2 q_1 = (p_5.xz / vec2(weights.w));
    float _e159 = noise(vec3(q_1.x, 11.0, q_1.y));
    float _e170 = noise(vec3((q_1.x * 2.3), 23.0, (q_1.y * 2.3)));
    float n_2 = ((_e159 * 0.65) + (_e170 * 0.35));
    float _e174 = low;
    float top = (_e174 + ((shape_1.y * m) * (1.0 + (shape_1.w * (n_2 - 0.5)))));
    float soft_1 = max(((shape_1.y * shape_1.z) * max(m, 0.2)), 0.05);
    float _e204 = low;
    return vec2(((1.0 - smoothstep((top - soft_1), top, p_5.y)) * min(1.0, (m * 3.0))), mix(0.22, 1.0, clamp(((p_5.y - _e204) / max((shape_1.y * m), 0.1)), 0.0, 1.0)));
}

float towards_sun_buf8_(highp sampler2D field_1, highp sampler2D ground_1, vec3 p_6) {
    float all_ = 0.0;
    int j_1 = 0;
    float dense_1 = 0.0;
    int i_8 = 0;
    float weight = 0.0;
    bool local_3 = false;
    vec4 lighting = u0[140];
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e117 = j_1;
            j_1 = (_e117 + 1);
        }
        loop_init_1 = false;
        int _e13 = j_1;
        if ((_e13 < 6)) {
        } else {
            break;
        }
        {
            int _e15 = j_1;
            if ((float(_e15) >= lighting.z)) {
                break;
            }
            int _e19 = j_1;
            float a_1 = (float(_e19) / lighting.z);
            int _e23 = j_1;
            float b_1 = (float((_e23 + 1)) / lighting.z);
            float from_1 = ((lighting.y * a_1) * a_1);
            float to = ((lighting.y * b_1) * b_1);
            vec4 _e37 = u0[9];
            vec3 q_2 = (p_6 + (_e37.xyz * ((from_1 + to) * 0.5)));
            dense_1 = 0.0;
            i_8 = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e102 = i_8;
                    i_8 = (_e102 + 1);
                }
                loop_init_2 = false;
                int _e49 = i_8;
                if ((_e49 < 8)) {
                } else {
                    break;
                }
                {
                    int _e52 = i_8;
                    float _e57 = u0[(76 + _e52)].w;
                    if ((_e57 > 0.0)) {
                        int _e60 = i_8;
                        float _e61 = inside_of_buf4_(_e60, q_2);
                        weight = _e61;
                        float _e63 = weight;
                        if ((_e63 > 0.0)) {
                            int _e69 = i_8;
                            float _e74 = u0[(132 + _e69)].w;
                            local_3 = (_e74 > 0.5);
                        } else {
                            local_3 = false;
                        }
                        bool _e78 = local_3;
                        if (_e78) {
                            float _e79 = weight;
                            vec2 _e80 = over_field_buf7_(field_1, ground_1, q_2);
                            weight = (_e79 * _e80.x);
                        }
                        float _e83 = weight;
                        if ((_e83 > 0.0)) {
                            float _e86 = dense_1;
                            int _e88 = i_8;
                            float _e93 = u0[(76 + _e88)].w;
                            float _e94 = weight;
                            int _e96 = i_8;
                            float _e97 = weight;
                            float _e98 = structure_buf6_(_e96, q_2, _e97);
                            dense_1 = (_e86 + ((_e93 * _e94) * _e98));
                        }
                    }
                }
            }
            float _e104 = dense_1;
            if ((_e104 > 0.0)) {
                float _e107 = all_;
                float _e108 = dense_1;
                float _e109 = freed_buf5_(q_2);
                all_ = (_e107 + ((_e108 * (1.0 - _e109)) * (to - from_1)));
            }
        }
    }
    float _e119 = all_;
    return _e119;
}

vec2 hit_of_buf9_(int i_9, vec3 origin, vec3 way, float reach) {
    vec2 hit_1 = vec2(0.0);
    vec4 _e8 = u0[(12 + i_9)];
    vec3 _e11 = in_axes_buf3_(i_9, (origin - _e8.xyz));
    vec3 _e12 = in_axes_buf3_(i_9, way);
    float _e18 = u0[(12 + i_9)].w;
    if ((_e18 < 0.5)) {
        float b_2 = dot(_e11, _e12);
)"
R"(        float _e30 = u0[(28 + i_9)].w;
        float _e36 = u0[(28 + i_9)].w;
        float h_2 = (((b_2 * b_2) - dot(_e11, _e11)) + (_e30 * _e36));
        if ((h_2 < 0.0)) {
            return vec2(1.0, -1.0);
        }
        return vec2(max(0.0, (-(b_2) - sqrt(h_2))), min(reach, (-(b_2) + sqrt(h_2))));
    }
    vec3 _e54 = half_size_buf2_(i_9);
    vec2 _e60 = slab(_e11.x, _e12.x, _e54.x, vec2(0.0, reach));
    hit_1 = _e60;
    float _e63 = hit_1.y;
    float _e65 = hit_1.x;
    if ((_e63 >= _e65)) {
        vec2 _e70 = hit_1;
        vec2 _e71 = slab(_e11.y, _e12.y, _e54.y, _e70);
        hit_1 = _e71;
    }
    float _e73 = hit_1.y;
    float _e75 = hit_1.x;
    if ((_e73 >= _e75)) {
        vec2 _e80 = hit_1;
        vec2 _e81 = slab(_e11.z, _e12.z, _e54.z, _e80);
        hit_1 = _e81;
    }
    vec2 _e82 = hit_1;
    return _e82;
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    vec2 hits[8] = vec2[8](vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0));
    int count = 0;
    float offset = 0.5;
    int i = 0;
    bool local = false;
    int at_1 = 0;
    int j = 0;
    int back = 0;
    vec2 parts[8] = vec2[8](vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0));
    int number = 0;
    int i_1 = 0;
    bool local_1 = false;
    float through = 1.0;
    vec3 fog = vec3(0.0);
    int part = 0;
    int n = 0;
    float dense = 0.0;
    float open = 0.0;
    vec3 tint = vec3(0.0);
    int i_2 = 0;
    float own = 0.0;
    bool local_2 = false;
    float sunny = 0.0;
    vec2 at_2 = vec2(0.0);
    vec2 s = corner.screen;
    vec2 _e2 = picture_uv_buf0_(s);
    vec4 behind = textureLod(tex0, vec2(_e2), 0.0);
    vec4 _e10 = textureLod(tex1, vec2(_e2), 0.0);
    float depth_1 = _e10.x;
    vec4 options = u0[11];
    float range = u0[8].w;
    mat4x4 _e20 = matrix_buf1_(0);
    vec4 near = (_e20 * vec4(((s * 2.0) - vec2(1.0)), (1.0 - range), 1.0));
    vec4 far = (_e20 * vec4(((s * 2.0) - vec2(1.0)), (((min(depth_1, 0.99999) * range) + 1.0) - range), 1.0));
    vec3 origin_1 = (near.xyz / vec3(near.w));
    vec3 whole = ((far.xyz / vec3(far.w)) - origin_1);
    vec3 way_1 = normalize(whole);
    float reach_1 = ((depth_1 < 0.99999) ? min(length(whole), options.x) : options.x);
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e186 = i;
            i = (_e186 + 1);
        }
        loop_init_3 = false;
        int _e87 = i;
        if ((_e87 < 8)) {
        } else {
            break;
        }
        {
            int _e90 = i;
            float _e95 = u0[(76 + _e90)].w;
            if ((_e95 <= 0.0)) {
                continue;
            }
            int _e99 = i;
            float _e104 = u0[(108 + _e99)].w;
            if (!((_e104 > 0.0))) {
                int _e111 = i;
                float _e116 = u0[(116 + _e111)].w;
                local = (_e116 > 0.0);
            } else {
                local = true;
            }
            bool _e120 = local;
            if (_e120) {
                vec4 _e123 = u0[8];
                float _e129 = random(vec3(floor((s / _e123.xy)), 0.0));
                offset = (0.2 + (0.6 * _e129));
            }
            int _e134 = i;
            vec2 _e135 = hit_of_buf9_(_e134, origin_1, way_1, reach_1);
            if ((_e135.y <= _e135.x)) {
                continue;
            }
            int _e139 = count;
            at_1 = _e139;
            j = 0;
            bool loop_init_4 = true;
            while(true) {
                if (!loop_init_4) {
                    int _e157 = j;
                    j = (_e157 + 1);
                }
                loop_init_4 = false;
                int _e144 = j;
                if ((_e144 < 8)) {
                } else {
                    break;
                }
                {
                    int _e146 = j;
                    int _e147 = count;
                    if ((_e146 >= _e147)) {
                        break;
                    }
                    int _e150 = j;
                    float _e153 = hits[_e150].x;
                    if ((_e135.x < _e153)) {
                        int _e155 = j;
                        at_1 = _e155;
                        break;
                    }
                }
            }
            back = 0;
            bool loop_init_5 = true;
            while(true) {
                if (!loop_init_5) {
                    int _e178 = back;
                    back = (_e178 + 1);
                }
                loop_init_5 = false;
                int _e162 = back;
                if ((_e162 < 7)) {
                } else {
                    break;
                }
                {
                    int _e164 = back;
                    int j_2 = (7 - _e164);
                    int _e167 = at_1;
                    int _e169 = count;
                    if (((j_2 > _e167) && (j_2 <= _e169))) {
                        vec2 _e176 = hits[(j_2 - 1)];
                        hits[j_2] = _e176;
                    }
                }
            }
            int _e180 = at_1;
            hits[_e180] = _e135;
            int _e182 = count;
            count = (_e182 + 1);
        }
    }
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            int _e261 = i_1;
            i_1 = (_e261 + 1);
        }
        loop_init_6 = false;
        int _e211 = i_1;
        if ((_e211 < 8)) {
        } else {
            break;
        }
        {
            int _e213 = i_1;
            int _e214 = count;
            if ((_e213 >= _e214)) {
                break;
            }
            int _e216 = number;
            if ((_e216 > 0)) {
                int _e221 = i_1;
                float _e224 = hits[_e221].x;
                int _e225 = number;
                float _e232 = parts[max((_e225 - 1), 0)].y;
                local_1 = (_e224 <= _e232);
            } else {
                local_1 = false;
            }
            bool _e235 = local_1;
            if (_e235) {
                int _e236 = number;
                int _e241 = number;
                float _e246 = parts[(_e241 - 1)].y;
                int _e247 = i_1;
                float _e250 = hits[_e247].y;
                parts[(_e236 - 1)].y = max(_e246, _e250);
            } else {
                int _e252 = number;
                int _e254 = i_1;
                vec2 _e256 = hits[_e254];
                parts[_e252] = _e256;
                int _e257 = number;
                number = (_e257 + 1);
            }
        }
    }
    vec4 sun = u0[9];
    vec4 lighting_1 = u0[140];
    float forward = ((1.0 - (sun.w * sun.w)) / pow(max(((1.0 + (sun.w * sun.w)) - ((2.0 * sun.w) * dot(way_1, sun.xyz))), 0.001), 1.5));
    bool loop_init_7 = true;
    while(true) {
        if (!loop_init_7) {
            int _e544 = part;
            part = (_e544 + 1);
        }
        loop_init_7 = false;
        int _e299 = part;
        if ((_e299 < 8)) {
        } else {
            break;
        }
        {
            int _e301 = part;
            int _e302 = number;
            float _e304 = through;
            if (((_e301 >= _e302) || (_e304 < 0.001))) {
                break;
            }
            int _e308 = part;
            float _e311 = parts[_e308].y;
            int _e312 = part;
            float _e315 = parts[_e312].x;
            float step_size = ((_e311 - _e315) / options.w);
            n = 0;
            bool loop_init_8 = true;
            while(true) {
                if (!loop_init_8) {
                    int _e541 = n;
                    n = (_e541 + 1);
                }
                loop_init_8 = false;
                int _e322 = n;
                if ((_e322 < 96)) {
                } else {
                    break;
                }
                {
                    int _e324 = n;
                    float _e328 = through;
                    if (((float(_e324) >= options.w) || (_e328 < 0.001))) {
                        break;
                    }
                    int _e332 = part;
                    float _e335 = parts[_e332].x;
                    int _e336 = n;
                    float _e338 = offset;
                    vec3 p_8 = (origin_1 + (way_1 * (_e335 + ((float(_e336) + _e338) * step_size))));
                    dense = 0.0;
                    open = 1.0;
                    tint = vec3(0.0);
                    i_2 = 0;
                    bool loop_init_9 = true;
                    while(true) {
                        if (!loop_init_9) {
                            int _e425 = i_2;
                            i_2 = (_e425 + 1);
                        }
                        loop_init_9 = false;
                        int _e354 = i_2;
                        if ((_e354 < 8)) {
                        } else {
                            break;
                        }
                        {
                            int _e357 = i_2;
                            float _e362 = u0[(76 + _e357)].w;
                            if ((_e362 > 0.0)) {
                                int _e365 = i_2;
                                float _e366 = inside_of_buf4_(_e365, p_8);
                                int _e368 = i_2;
                                float _e373 = u0[(76 + _e368)].w;
                                own = (_e373 * _e366);
                                float _e376 = own;
                                if ((_e376 > 0.0)) {
                                    int _e382 = i_2;
                                    float _e387 = u0[(132 + _e382)].w;
                                    local_2 = (_e387 > 0.5);
                                } else {
                                    local_2 = false;
                                }
                                bool _e391 = local_2;
                                if (_e391) {
                                    vec2 _e396 = over_field_buf7_(tex3, tex4, p_8);
                                    float _e397 = own;
                                    own = (_e397 * _e396.x);
                                    float _e400 = open;
                                    open = min(_e400, _e396.y);
                                }
                                float _e403 = own;
                                if ((_e403 > 0.0)) {
                                    float _e406 = own;
                                    int _e407 = i_2;
                                    float _e408 = structure_buf6_(_e407, p_8, _e366);
                                    own = (_e406 * _e408);
                                }
                                float _e410 = dense;
                                float _e411 = own;
                                dense = (_e410 + _e411);
                                vec3 _e413 = tint;
                                int _e415 = i_2;
                                vec4 _e419 = u0[(76 + _e415)];
                                float _e421 = own;
                                tint = (_e413 + (_e419.xyz * _e421));
                            }
                        }
                    }
                    float _e427 = dense;
                    if ((_e427 <= 0.0)) {
                        continue;
                    }
                    vec3 _e430 = tint;
                    float _e431 = dense;
                    tint = (_e430 / vec3(_e431));
                    float _e434 = dense;
                    float _e435 = freed_buf5_(p_8);
                    dense = (_e434 * (1.0 - _e435));
                    float _e439 = dense;
                    if ((_e439 <= 0.0)) {
                        continue;
                    }
                    sunny = 1.0;
                    if ((lighting_1.x > 0.0)) {
                        float _e451 = towards_sun_buf8_(tex3, tex4, p_8);
)"
R"(                        sunny = exp((-(_e451) * lighting_1.x));
                    }
                    if ((options.z > 0.5)) {
                        mat4x4 _e460 = matrix_buf1_(4);
                        vec4 place_1 = (_e460 * vec4(p_8, 1.0));
                        vec3 q_3 = (place_1.xyz / vec3(place_1.w));
                        vec2 _e474 = picture_uv_buf0_(((q_3.xy * 0.5) + vec2(0.5)));
                        at_2 = _e474;
                        float z_1 = ((q_3.z / range) + ((range - 1.0) / range));
                        float _e483 = at_2.x;
                        float _e485 = at_2.y;
                        float _e490 = at_2.x;
                        float _e492 = at_2.y;
                        if (((((min(_e483, _e485) > 0.0) && (max(_e490, _e492) < 1.0)) && (z_1 > 0.0)) && (z_1 < 1.0))) {
                            float _e503 = sunny;
                            vec2 _e505 = at_2;
                            float _e506 = compared(tex2, _e505, z_1);
                            sunny = (_e503 * _e506);
                        }
                    }
                    float _e508 = dense;
                    float kept = exp((-(_e508) * step_size));
                    vec3 _e512 = fog;
                    float _e513 = through;
                    vec3 _e517 = tint;
                    float _e520 = open;
                    vec4 _e525 = u0[10];
                    float _e527 = sunny;
                    float _e529 = open;
                    fog = (_e512 + (((_e513 * (1.0 - kept)) * _e517) * (vec3((options.y * _e520)) + (_e525.xyz * ((forward * _e527) * mix(0.5, 1.0, _e529))))));
                    float _e538 = through;
                    through = (_e538 * kept);
                }
            }
        }
    }
    float _e547 = through;
    vec3 _e549 = fog;
    _fs2p_location0 = vec4(((behind.xyz * _e547) + _e549), behind.w);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
    float2 screen [[user(locn0)]];
};

struct vs_main_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

inline __attribute__((always_inline)) float random(float3 cell) {
    uint x = uint(int(cell.x)) & 255u;
    uint y = uint(int(cell.y)) & 255u;
    uint z = uint(int(cell.z)) & 255u;
    uint h = ((x * 1597334677u) + (y * 3812015801u)) + (z * 2798796415u);
    h = (h ^ (h >> 16)) * 2246822519u;
    h = h ^ (h >> 13);
    return float(h & 65535u) / 65535.0f;
}

inline __attribute__((always_inline)) float2 slab(float o, float d, float half_, float2 hit) {
    if (abs(d) < 1e-6f) {
        return select(hit, float2(1.0f, -1.0f), abs(o) > half_);
    }
    float a = ((-half_) - o) / d;
    float b = (half_ - o) / d;
    return float2(max(hit.x, min(a, b)), min(hit.y, max(a, b)));
}

inline __attribute__((always_inline)) float noise(float3 p) {
    float3 i = floor(p);
    float3 d = p - i;
    float3 f = d * d * (3.0f - 2.0f * d);
    float low = mix(mix(random(i), random(i + float3(1.0f, 0.0f, 0.0f)), f.x), mix(random(i + float3(0.0f, 1.0f, 0.0f)), random(i + float3(1.0f, 1.0f, 0.0f)), f.x), f.y);
    float high = mix(mix(random(i + float3(0.0f, 0.0f, 1.0f)), random(i + float3(1.0f, 0.0f, 1.0f)), f.x), mix(random(i + float3(0.0f, 1.0f, 1.0f)), random(i + float3(1.0f)), f.x), f.y);
    return mix(low, high, f.z);
}

inline __attribute__((always_inline)) float sun_depth(texture2d<float> sun_map, float2 uv) {
    int2 all_ = int2(int(sun_map.get_width()), int(sun_map.get_height()));
    return sun_map.read(uint2(clamp(int2(int2(floor(uv * float2(float2(all_))))), int2(0), all_ - 1))).x;
}

inline __attribute__((always_inline)) float compared(texture2d<float> sun_map, float2 uv, float depth) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float2 base = (floor(p) + 0.5f) / all_;
    float2 t = 1.0f / all_;
    return mix(mix(step(depth, sun_depth(sun_map, base)), step(depth, sun_depth(sun_map, base + float2(t.x, 0.0f))), f.x), mix(step(depth, sun_depth(sun_map, base + float2(0.0f, t.y))), step(depth, sun_depth(sun_map, base + t)), f.x), f.y);
}

inline __attribute__((always_inline)) float2 picture_uv_buf0(constant float4* rows, float2 p) {
    return float2(p.x, select(p.y, 1.0f - p.y, rows[8].z > 0.5f));
}

inline __attribute__((always_inline)) float4x4 matrix__buf1(constant float4* rows, int from) {
    return float4x4(rows[from], rows[from + 1], rows[from + 2], rows[from + 3]);
}

inline __attribute__((always_inline)) float3 half_size_buf2(constant float4* rows, int i) {
    return float3(rows[28 + i].w, rows[44 + i].w, rows[60 + i].w);
}

inline __attribute__((always_inline)) float3 in_axes_buf3(constant float4* rows, int i, float3 v) {
    return float3(dot(v, rows[28 + i].xyz), dot(v, rows[44 + i].xyz), dot(v, rows[60 + i].xyz));
}

inline __attribute__((always_inline)) float inside_of_buf4(constant float4* rows, int i, float3 p) {
    float3 q = in_axes_buf3(rows, i, p - rows[12 + i].xyz);
    float out = length(q) - rows[28 + i].w;
    if (rows[12 + i].w > 0.5f) {
        float3 d = abs(q) - half_size_buf2(rows, i);
        out = length(max(d, float3(0.0f))) + min(max(d.x, max(d.y, d.z)), 0.0f);
    }
    float soft = rows[92 + i].x;
    if (soft > 0.0f) {
        return 1.0f - smoothstep(-soft, 0.0f, out);
    }
    return select(0.0f, 1.0f, out <= 0.0f);
}

inline __attribute__((always_inline)) float freed_buf5(constant float4* rows, float3 p) {
    float free = 0.0f;
    for (int i = 8, i_end1 = 16; i < i_end1; i++) {
        if (rows[76 + i].w > 0.0f) {
            free = max(free, rows[76 + i].w * inside_of_buf4(rows, i, p));
        }
    }
    return free;
}

inline __attribute__((always_inline)) float structure_buf6(constant float4* rows, int i, float3 p, float inside) {
    float4 scale = rows[108 + i];
    float4 shape = rows[116 + i];
    float4 detail = rows[132 + i];
    float3 q = p / scale.xyz + rows[124 + i].xyz;
    float crest = 0.0f;
    if (detail.x > 0.0f) {
        crest = detail.x * (2.0f * noise(float3(q.x, 19.0f, q.z)) - 1.0f);
    }
    float weight = exp((-max(p.y - shape.z - crest, 0.0f)) * shape.w);
    if (scale.w <= 0.0f) {
        return weight;
    }
    if (detail.y > 0.0f) {
        float3 warp = float3(noise(q + float3(5.0f, 19.0f, 37.0f)), noise(q + float3(31.0f, 7.0f, 13.0f)), noise(q + float3(17.0f, 43.0f, 3.0f)));
        q = q + detail.y * (warp - 0.5f);
    }
    float n = 0.57f * noise(q) + 0.28f * noise(q * 2.0f + float3(17.0f, 31.0f, 7.0f)) + 0.15f * noise(q * 4.0f + float3(43.0f, 11.0f, 29.0f));
    float least = 1.0f - shape.x + (1.0f - inside) * detail.z;
    return weight * mix(1.0f, smoothstep(least, least + shape.y, n), scale.w);
}

inline __attribute__((always_inline)) float2 over_field_buf7(constant float4* rows, texture2d<float> field, sampler field_sampler, texture2d<float> ground, sampler ground_sampler, float3 p) {
    float2 at = (p.xz - rows[141].xy) * rows[141].zw;
    float2 past = max(max(-at, at - 1.0f), float2(0.0f)) / rows[141].zw;
    float v = field.sample(field_sampler, clamp(at, float2(0.0f), float2(1.0f)), level(0.0f)).x * (1.0f - smoothstep(0.0f, 1.5f, max(past.x, past.y)));
    float4 weights = rows[142];
    float m = select(mix(weights.y, weights.z, (v - 0.5f) * 2.0f), mix(weights.x, weights.y, v * 2.0f), v < 0.5f);
    float4 shape = rows[143];
    if (shape.y <= 0.0f) {
        return float2(m, 1.0f);
    }
    float low = shape.x;
    if (rows[146].z > 0.5f) {
        float2 place = clamp((p.xz - rows[145].xy) * rows[145].zw, float2(0.0f), float2(1.0f));
        low = rows[146].x + ground.sample(ground_sampler, place, level(0.0f)).x * rows[146].y;
    }
    float4 rim = rows[144];
    if (rim.x > 0.5f) {
        float h = max(p.y - low, 0.0f);
        float d = (v - 0.75f) / rim.z;
        return float2(m * (1.0f - smoothstep(0.0f, shape.y, h)) + rim.y * exp((-d) * d) * (1.0f - smoothstep(0.0f, shape.y * 1.8f, h)), 1.0f);
    }
    if (m <= 0.0f) {
        return float2(0.0f, 1.0f);
    }
    float2 q = p.xz / weights.w;
    float n = noise(float3(q.x, 11.0f, q.y)) * 0.65f + noise(float3(q.x * 2.3f, 23.0f, q.y * 2.3f)) * 0.35f;
    float top = low + shape.y * m * (1.0f + shape.w * (n - 0.5f));
    float soft = max(shape.y * shape.z * max(m, 0.2f), 0.05f);
    return float2((1.0f - smoothstep(top - soft, top, p.y)) * min(1.0f, m * 3.0f), mix(0.22f, 1.0f, clamp((p.y - low) / max(shape.y * m, 0.1f), 0.0f, 1.0f)));
}

inline __attribute__((always_inline)) float towards_sun_buf8(constant float4* rows, texture2d<float> field, sampler field_sampler, texture2d<float> ground, sampler ground_sampler, float3 p) {
    float4 lighting = rows[140];
    float all_ = 0.0f;
    for (int j = 0, j_end2 = 6; j < j_end2; j++) {
        if (float(j) >= lighting.z) {
            break;
        }
        float a = float(j) / lighting.z;
        float b = float(j + 1) / lighting.z;
        float from = lighting.y * a * a;
        float to = lighting.y * b * b;
        float3 q = p + rows[9].xyz * ((from + to) * 0.5f);
        float dense = 0.0f;
        for (int i = 0, i_end3 = 8; i < i_end3; i++) {
            if (rows[76 + i].w > 0.0f) {
                float weight = inside_of_buf4(rows, i, q);
                if ((weight > 0.0f) && (rows[132 + i].w > 0.5f)) {
                    weight = weight * over_field_buf7(rows, field, field_sampler, ground, ground_sampler, q).x;
                }
                if (weight > 0.0f) {
                    dense += rows[76 + i].w * weight * structure_buf6(rows, i, q, weight);
                }
            }
        }
        if (dense > 0.0f) {
            all_ += dense * (1.0f - freed_buf5(rows, q)) * (to - from);
        }
    }
    return all_;
}

inline __attribute__((always_inline)) float2 hit_of_buf9(constant float4* rows, int i, float3 origin, float3 way, float reach) {
    float3 o = in_axes_buf3(rows, i, origin - rows[12 + i].xyz);
    float3 d = in_axes_buf3(rows, i, way);
    if (rows[12 + i].w < 0.5f) {
        float b = dot(o, d);
        float h = b * b - dot(o, o) + rows[28 + i].w * rows[28 + i].w;
        if (h < 0.0f) {
            return float2(1.0f, -1.0f);
        }
        return float2(max(0.0f, (-b) - sqrt(h)), min(reach, (-b) + sqrt(h)));
    }
    float3 half_ = half_size_buf2(rows, i);
    float2 hit = slab(o.x, d.x, half_.x, float2(0.0f, reach));
    if (hit.y >= hit.x) {
        hit = slab(o.y, d.y, half_.y, hit);
    }
    if (hit.y >= hit.x) {
        hit = slab(o.z, d.z, half_.z, hit);
    }
    return hit;
}

fragment float4 fs_main(Corner corner [[stage_in]], constant float4* rows [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> depths [[texture(1)]], sampler depths_sampler [[sampler(1)]], texture2d<float> sun_map [[texture(2)]], texture2d<float> field [[texture(3)]], sampler field_sampler [[sampler(3)]], texture2d<float> ground [[texture(4)]], sampler ground_sampler [[sampler(4)]]) {
    float2 s = corner.screen;
    float2 uv = picture_uv_buf0(rows, s);
    float4 behind = picture.sample(picture_sampler, uv, level(0.0f));
    float depth = depths.sample(depths_sampler, uv, level(0.0f)).x;
    float4 options = rows[11];
    float range = rows[8].w;
    float4x4 inverse = matrix__buf1(rows, 0);
    float4 near = inverse * float4(s * 2.0f - 1.0f, 1.0f - range, 1.0f);
    float4 far = inverse * float4(s * 2.0f - 1.0f, min(depth, 0.99999f) * range + 1.0f - range, 1.0f);
    float3 origin = near.xyz / near.w;
    float3 whole = far.xyz / far.w - origin;
    float3 way = normalize(whole);
    float reach = select(options.x, min(length(whole), options.x), depth < 0.99999f);
    float2 hits[8];
    for (int i_4 = 0; i_4 < 8; i_4++) { hits[i_4] = float2(0.0f); }
    int count = 0;
    float offset = 0.5f;
    for (int i = 0, i_end5 = 8; i < i_end5; i++) {
        if (rows[76 + i].w <= 0.0f) {
            continue;
        }
        if ((rows[108 + i].w > 0.0f) || (rows[116 + i].w > 0.0f)) {
            offset = 0.2f + 0.6f * random(float3(floor(s / rows[8].xy), 0.0f));
        }
        float2 hit = hit_of_buf9(rows, i, origin, way, reach);
        if (hit.y <= hit.x) {
            continue;
        }
        int at = count;
        for (int j = 0, j_end6 = 8; j < j_end6; j++) {
            if (j >= count) {
                break;
            }
            if (hit.x < hits[j].x) {
                at = j;
                break;
            }
        }
        for (int back = 0, back_end7 = 7; back < back_end7; back++) {
            int j = 7 - back;
            if ((j > at) && (j <= count)) {
                hits[j] = hits[j - 1];
            }
        }
        hits[at] = hit;
        count += 1;
    }
    float2 parts[8];
    for (int i_8 = 0; i_8 < 8; i_8++) { parts[i_8] = float2(0.0f); }
    int number = 0;
    for (int i = 0, i_end9 = 8; i < i_end9; i++) {
        if (i >= count) {
            break;
        }
        if ((number > 0) && (hits[i].x <= parts[max(number - 1, 0)].y)) {
            parts[number - 1].y = max(parts[number - 1].y, hits[i].y);
        } else {
            parts[number] = hits[i];
            number += 1;
        }
    }
    float4 sun = rows[9];
    float4 lighting = rows[140];
    float forward = (1.0f - sun.w * sun.w) / powr(max(1.0f + sun.w * sun.w - 2.0f * sun.w * dot(way, sun.xyz), 0.001f), 1.5f);
    float through = 1.0f;
    float3 fog = float3(0.0f);
    for (int part = 0, part_end10 = 8; part < part_end10; part++) {
        if ((part >= number) || (through < 0.001f)) {
            break;
        }
        float step_size = (parts[part].y - parts[part].x) / options.w;
        for (int n = 0, n_end11 = 96; n < n_end11; n++) {
)"
R"(            if ((float(n) >= options.w) || (through < 0.001f)) {
                break;
            }
            float3 p = origin + way * (parts[part].x + (float(n) + offset) * step_size);
            float dense = 0.0f;
            float open = 1.0f;
            float3 tint = float3(0.0f);
            for (int i = 0, i_end12 = 8; i < i_end12; i++) {
                if (rows[76 + i].w > 0.0f) {
                    float inside = inside_of_buf4(rows, i, p);
                    float own = rows[76 + i].w * inside;
                    if ((own > 0.0f) && (rows[132 + i].w > 0.5f)) {
                        float2 there = over_field_buf7(rows, field, field_sampler, ground, ground_sampler, p);
                        own = own * there.x;
                        open = min(open, there.y);
                    }
                    if (own > 0.0f) {
                        own = own * structure_buf6(rows, i, p, inside);
                    }
                    dense += own;
                    tint = tint + rows[76 + i].xyz * own;
                }
            }
            if (dense <= 0.0f) {
                continue;
            }
            tint = tint / dense;
            dense = dense * (1.0f - freed_buf5(rows, p));
            if (dense <= 0.0f) {
                continue;
            }
            float sunny = 1.0f;
            if (lighting.x > 0.0f) {
                sunny = exp((-towards_sun_buf8(rows, field, field_sampler, ground, ground_sampler, p)) * lighting.x);
            }
            if (options.z > 0.5f) {
                float4 place = matrix__buf1(rows, 4) * float4(p, 1.0f);
                float3 q = place.xyz / place.w;
                float2 at = picture_uv_buf0(rows, q.xy * 0.5f + 0.5f);
                float z = q.z / range + (range - 1.0f) / range;
                if ((((min(at.x, at.y) > 0.0f) && (max(at.x, at.y) < 1.0f)) && (z > 0.0f)) && (z < 1.0f)) {
                    sunny = sunny * compared(sun_map, at, z);
                }
            }
            float kept = exp((-dense) * step_size);
            fog = fog + through * (1.0f - kept) * tint * (float3(options.y * open) + rows[10].xyz * (forward * sunny * mix(0.5f, 1.0f, open)));
            through = through * kept;
        }
    }
    return float4(behind.xyz * through + fog, behind.w);
}
)");

} // namespace nemi::render::local_fog
