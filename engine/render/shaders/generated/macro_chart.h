// Made by tools/fledge/shaders.py from macro_chart.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::macro_chart {

inline constexpr const char* kVertex = R"(
struct Corner {
    vec4 position;
    vec2 at;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    Corner _tmp_return = Corner(vec4(at, 0.0, 1.0), at);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.at;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    vec2 at;
};
struct S1_Way {
    bool hit;
    float ray;
    vec3 gradient;
    float chord;
};
struct S1_Solid {
    bool hit;
    float lo;
    float hi;
    bool inner;
};
struct S4_Span {
    float low;
    float high;
    vec3 normal;
    bool hit;
};
struct S2_Hit {
    vec3 position;
    vec3 normal;
    vec3 support_tangent;
    vec2 uv;
    float depth;
    bool hit;
    bool grain_hit;
    bool trace_complete;
    float ray_metres;
    ivec2 grain_cell;
    vec2 local_metric;
    float local_footprint;
    float visibility;
    float sun_visibility;
    bool by_graph;
    float graph_weight;
};
struct S3_Origins {
    uvec4 pocket;
    uvec4 even;
    uvec4 odd;
    uvec4 fine;
};
struct Chart {
    vec4 metric;
    vec4 detail;
    uvec4 keys;
    vec4 grain;
    vec4 shape;
    vec4 view;
    vec4 pigment;
    vec4 picture;
    vec4 base;
};
struct Pixel {
    vec4 colour;
    float depth;
};
layout(std140) uniform U0 { Chart u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

uint part(uint word, uint bit) {
    return ((word >> uint(bit)) & 255u);
}

bool finite(float v) {
    return ((floatBitsToUint(v) & 2147483647u) <= 2139095039u);
}

bool finite3_(vec3 v_1) {
    bool local = false;
    bool local_1 = false;
    bool _e2 = finite(v_1.x);
    if (_e2) {
        bool _e6 = finite(v_1.y);
        local = _e6;
    } else {
        local = false;
    }
    bool _e8 = local;
    if (_e8) {
        bool _e12 = finite(v_1.z);
        local_1 = _e12;
    } else {
        local_1 = false;
    }
    bool _e14 = local_1;
    return _e14;
}

bool macro_look_finite3_(vec3 v_2) {
    bool _e1 = finite3_(v_2);
    return _e1;
}

bool finite2_(vec2 v_3) {
    bool local_2 = false;
    bool _e2 = finite(v_3.x);
    if (_e2) {
        bool _e6 = finite(v_3.y);
        local_2 = _e6;
    } else {
        local_2 = false;
    }
    bool _e8 = local_2;
    return _e8;
}

float view_angle_fade(float cosine) {
    return smoothstep(0.2, 0.6, cosine);
}

float grain_visibility(float minor_radius, float footprint, float view_cosine, uint grain_layout, bool authored_substrate) {
    float pixels = ((2.0 * minor_radius) / max(footprint, 1e-8));
    if ((grain_layout == 10u)) {
        return (smoothstep(0.45, 3.0, pixels) * smoothstep(0.015, 0.12, view_cosine));
    }
    if ((authored_substrate && (grain_layout == 2u))) {
        return (smoothstep(0.45, 3.0, pixels) * smoothstep(0.2, 0.28, view_cosine));
    }
    float _e32 = view_angle_fade(view_cosine);
    return (smoothstep(2.0, 8.0, pixels) * _e32);
}

float bounded_height_fade(float footprint_fade, vec3 dir, float bound, vec2 pitch_inv, float grain_cell, bool dense_authored) {
    float scale = 0.0;
    if (!((dir.z > (dense_authored ? 0.015 : 0.2)))) {
        return 0.0;
    }
    float _e14 = view_angle_fade(dir.z);
    float fade = (footprint_fade * (dense_authored ? smoothstep(0.015, 0.12, dir.z) : _e14));
    if (!((fade > 0.0))) {
        return 0.0;
    }
    vec2 travel = (abs(dir.xy) * ((bound * fade) / dir.z));
    scale = (60.0 / max(60.0, dot(travel, pitch_inv)));
    if ((grain_cell > 0.0)) {
        float limit_1 = (8.0 * grain_cell);
        float _e41 = scale;
        scale = min(_e41, (limit_1 / max(limit_1, (travel.x + travel.y))));
    }
    float _e48 = scale;
    return (fade * _e48);
}

float dense_height_scale(uint grain_layout_1, vec3 dir_1, float height_cells, float substrate_cells) {
    if (((grain_layout_1 != 10u) || (height_cells <= 0.0))) {
        return 1.0;
    }
    float cap = ((((substrate_cells > 0.0) ? 9.0 : 8.0) * dir_1.z) / max((abs(dir_1.x) + abs(dir_1.y)), 1e-8));
    return clamp(((cap - substrate_cells) / height_cells), 0.0, 1.0);
}

uint mix32_(uint x_in) {
    uint x = 0u;
    x = x_in;
    uint _e2 = x;
    uint _e3 = x;
    x = (_e2 ^ (_e3 >> 16u));
    uint _e7 = x;
    x = (_e7 * 2146121005u);
    uint _e10 = x;
    uint _e11 = x;
    x = (_e10 ^ (_e11 >> 15u));
    uint _e15 = x;
    x = (_e15 * 2221713035u);
    uint _e18 = x;
    uint _e19 = x;
    x = (_e18 ^ (_e19 >> 16u));
    uint _e23 = x;
    return _e23;
}

float random(uint seed, ivec2 cell, uint channel) {
    uint _e5 = mix32_(uint(cell.x));
    uint _e11 = mix32_((uint(cell.y) ^ 2839729435u));
    uint _e13 = mix32_(channel);
    uint _e15 = mix32_((((seed ^ _e5) ^ _e11) ^ _e13));
    return (float((_e15 >> 8u)) * 5.960465e-8);
}

vec2 grain_radii(uint seed_1, ivec2 cell_1, uint grain_layout_2, vec4 grain, vec4 shape) {
    float t = 0.0;
    float _e6 = random(seed_1, cell_1, 3u);
    t = _e6;
    if ((grain_layout_2 >= 4u)) {
        float _e10 = t;
        float _e11 = t;
        t = (_e10 * (2.0 - _e11));
    }
    float _e17 = t;
    float ru = ((0.5 * mix(grain.y, grain.z, _e17)) / grain.x);
    float aspect_upper = (((grain_layout_2 == 5u) || (grain_layout_2 == 6u)) ? min(0.25, (2.0 * shape.x)) : 1.0);
    float _e37 = random(seed_1, cell_1, 4u);
    return vec2(ru, (ru * mix(shape.x, aspect_upper, _e37)));
}

vec2 packed_jitter(uint seed_2, ivec2 cell_2, vec2 radii, vec2 axis) {
    vec2 major = (radii.x * axis);
    vec2 minor = (radii.y * vec2(-(axis.y), axis.x));
    vec2 extent = min(vec2(0.5), sqrt(((major * major) + (minor * minor))));
    float _e25 = random(seed_2, cell_2, 1u);
    float _e27 = random(seed_2, cell_2, 2u);
    return (extent + ((vec2(1.0) - (2.0 * extent)) * vec2(_e25, _e27)));
}

bool macro_look_finite(float v_4) {
    bool _e1 = finite(v_4);
    return _e1;
}

float height_texel(highp sampler2D height_tex, ivec2 cell_3, ivec2 wide, float bound_1, float encoding) {
    ivec2 _e7 = (cell_3 + (wide * 64));
    ivec2 p_2 = (_e7 - wide * (_e7 / wide));
    vec4 _e10 = texelFetch(height_tex, p_2, 0);
    vec2 sample_rg = _e10.xy;
    if ((encoding < 0.5)) {
        return (((sample_rg.x * 2.0) - 1.0) * bound_1);
    }
    vec2 bytes = floor(((sample_rg * 255.0) + vec2(0.5)));
    float code = (((bytes.x * 256.0) + bytes.y) - 32768.0);
    return (clamp(code, -32767.0, 32767.0) * (bound_1 / 32767.0));
}

float anchor_height(highp sampler2D height_tex_1, vec2 uv_1, ivec2 wide_1, float bound_in) {
    float bound_2 = 0.0;
    bound_2 = bound_in;
    float _e6 = bound_2;
    float encoding_1 = ((_e6 < 0.0) ? 0.0 : 1.0);
    float _e12 = bound_2;
    bound_2 = abs(_e12);
    vec2 lattice_1 = (uv_1 * vec2(vec2(wide_1)));
    bool _e17 = finite2_(lattice_1);
    if ((!(_e17) || (max(abs(lattice_1.x), abs(lattice_1.y)) >= 1048576.0))) {
        return -1000000.0;
    }
    if ((encoding_1 < 0.5)) {
        vec4 _e32 = textureLod(height_tex_1, vec2(fract(uv_1)), 0.0);
        float _e38 = bound_2;
        float height = (((_e32.x * 2.0) - 1.0) * _e38);
        bool _e40 = macro_look_finite(height);
        return (_e40 ? height : -1000000.0);
    }
    vec2 p_3 = ((fract(uv_1) * vec2(vec2(wide_1))) - vec2(0.5));
    vec2 base_1 = floor(p_3);
    vec2 f_3 = (p_3 - base_1);
    ivec2 cell_11 = ivec2(ivec2(base_1));
    float _e54 = bound_2;
    float _e55 = height_texel(height_tex_1, cell_11, wide_1, _e54, encoding_1);
    float _e60 = bound_2;
    float _e61 = height_texel(height_tex_1, (cell_11 + ivec2(1, 0)), wide_1, _e60, encoding_1);
    float _e66 = bound_2;
    float _e67 = height_texel(height_tex_1, (cell_11 + ivec2(0, 1)), wide_1, _e66, encoding_1);
    float _e72 = bound_2;
    float _e73 = height_texel(height_tex_1, (cell_11 + ivec2(1, 1)), wide_1, _e72, encoding_1);
    float _e80 = bound_2;
    float _e82 = bound_2;
    float height_1 = clamp(mix(mix(_e55, _e61, f_3.x), mix(_e67, _e73, f_3.x), f_3.y), -(_e80), _e82);
    bool _e84 = macro_look_finite(height_1);
    return (_e84 ? height_1 : -1000000.0);
}

vec3 site_normal(highp sampler2D support_tex, vec2 normal_options, vec2 uv_2, float h) {
    vec3 n_1 = vec3(0.0);
    vec4 _e6 = textureLod(support_tex, vec2(uv_2), 0.0);
    n_1 = ((_e6.xyz * 2.0) - vec3(1.0));
    if ((normal_options.y > 0.5)) {
        vec3 _e18 = n_1;
        vec3 _e20 = n_1;
        n_1.z = sqrt(max(0.0, (1.0 - dot(_e18.xy, _e20.xy))));
    }
    vec3 _e28 = n_1;
    float _e33 = n_1.z;
    n_1 = vec3((_e28.xy * normal_options.x), _e33);
    vec3 _e35 = n_1;
    vec3 _e37 = n_1;
    float _e43 = n_1.z;
    if (((dot(_e35.xy, _e37.xy) < 3.2e-5) || (_e43 <= 0.0))) {
        return vec3(0.0, 0.0, 1.0);
    }
    vec3 _e51 = n_1;
    n_1 = normalize(_e51);
    vec3 _e53 = n_1;
    float sine = min(length(_e53.xy), min(0.8, (0.2 / max(h, 1e-6))));
    vec3 _e63 = n_1;
    return vec3((normalize(_e63.xy) * sine), sqrt(max(0.0, (1.0 - (sine * sine)))));
}

vec2 site_scale(vec3 axis_1, float radius, float h_1, uint layout_id) {
    float sine_1 = length(axis_1.xy);
    vec2 ellipse = vec2(max(radius, length(vec2((radius * axis_1.z), (h_1 * sine_1)))), length(vec2((radius * sine_1), (h_1 * axis_1.z))));
    vec2 prism_var = vec2((radius + (h_1 * sine_1)), ((radius * sine_1) + (h_1 * axis_1.z)));
    return min(vec2(1.0), (vec2(radius, h_1) / max((((layout_id == 8u) || (layout_id == 9u)) ? prism_var : ellipse), vec2(1e-8))));
}

vec3 site_rotate(vec3 p, vec3 axis_2, float sign_) {
    vec3 k = (vec3(-(axis_2.y), axis_2.x, 0.0) * sign_);
    return ((p + cross(k, p)) + (cross(k, cross(k, p)) / vec3((1.0 + axis_2.z))));
}

S1_Way past() {
    return S1_Way(false, 0.0, vec3(0.0), 0.0);
}

vec3 facet_normal(uint plane) {
    if ((plane == 0u)) {
        return vec3(0.8, 0.0, 0.6);
    }
    if ((plane == 1u)) {
        return vec3(-0.8, 0.0, 0.6);
    }
    if ((plane == 2u)) {
        return vec3(0.0, 0.8, 0.6);
    }
    if ((plane == 3u)) {
        return vec3(0.0, -0.8, 0.6);
    }
    return vec3(0.0, 0.0, 1.0);
}

S1_Way faceted_exit(vec3 q, vec3 d, uint seed_3, ivec2 cell_4) {
    bool local_3 = false;
    bool local_4 = false;
    float lo = 0.0;
    float hi = 0.0;
    bool local_5 = false;
    bool facet = false;
    vec3 g = vec3(0.0);
    int plane_1 = 0;
    bool local_6 = false;
    float a = dot(d, d);
    float b = dot(q, d);
    float c = (dot(q, q) - 1.0);
    float disc = ((b * b) - (a * c));
    bool _e12 = macro_look_finite(a);
    if (!(!(_e12))) {
        bool _e17 = macro_look_finite(b);
        local_3 = !(_e17);
    } else {
        local_3 = true;
    }
    bool _e20 = local_3;
    if (!(_e20)) {
        bool _e24 = macro_look_finite(disc);
        local_4 = !(_e24);
    } else {
        local_4 = true;
    }
    bool _e27 = local_4;
    if (((_e27 || (a <= 0.0)) || (disc < 0.0))) {
        S1_Way _e34 = past();
        return _e34;
    }
    float root = sqrt(disc);
    lo = ((-(b) - root) / a);
    hi = ((-(b) + root) / a);
    float _e44 = lo;
    bool _e45 = macro_look_finite(_e44);
    if (!(!(_e45))) {
        float _e50 = hi;
        bool _e51 = macro_look_finite(_e50);
        local_5 = !(_e51);
    } else {
        local_5 = true;
    }
    bool _e54 = local_5;
    if (_e54) {
        S1_Way _e55 = past();
        return _e55;
    }
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e126 = plane_1;
            plane_1 = (_e126 + 1);
        }
        loop_init = false;
        int _e64 = plane_1;
        if ((_e64 < 5)) {
        } else {
            break;
        }
        {
            int _e66 = plane_1;
            vec3 _e68 = facet_normal(uint(_e66));
            int _e70 = plane_1;
            float _e73 = random(seed_3, cell_4, (7u + uint(_e70)));
            float _e79 = random(seed_3, cell_4, 11u);
            int _e84 = plane_1;
            float offset_1 = ((_e84 == 4) ? (0.72 + (0.24 * _e79)) : (0.68 + (0.24 * _e73)));
            float distance_ = (offset_1 - dot(_e68, q));
            float speed = dot(_e68, d);
            bool _e91 = macro_look_finite(distance_);
            if (!(!(_e91))) {
                bool _e96 = macro_look_finite(speed);
                local_6 = !(_e96);
            } else {
                local_6 = true;
            }
)"
R"(            bool _e99 = local_6;
            if (_e99) {
                S1_Way _e100 = past();
                return _e100;
            }
            if ((abs(speed) <= 1e-8)) {
                if ((distance_ < 0.0)) {
                    S1_Way _e106 = past();
                    return _e106;
                }
            } else {
                float t_3 = (distance_ / speed);
                bool _e108 = macro_look_finite(t_3);
                if (!(_e108)) {
                    S1_Way _e110 = past();
                    return _e110;
                }
                float _e113 = hi;
                if (((speed > 0.0) && (t_3 < _e113))) {
                    hi = t_3;
                    g = _e68;
                    facet = true;
                } else {
                    if ((speed < 0.0)) {
                        float _e119 = lo;
                        lo = max(_e119, t_3);
                    }
                }
            }
            float _e121 = lo;
            float _e122 = hi;
            if ((_e121 > _e122)) {
                S1_Way _e124 = past();
                return _e124;
            }
        }
    }
    float _e128 = hi;
    vec3 l = (q + (d * _e128));
    bool _e131 = macro_look_finite3_(l);
    float _e137 = hi;
    if (((!(_e131) || (l.z < 0.0)) || (_e137 < 0.0))) {
        S1_Way _e141 = past();
        return _e141;
    }
    float _e142 = lo;
    float _e143 = lo;
    float upper_lo = ((d.z > 0.0) ? max(_e143, (-(q.z) / d.z)) : _e142);
    float _e154 = hi;
    vec3 _e155 = g;
    bool _e156 = facet;
    float _e158 = hi;
    return S1_Way(true, _e154, (_e156 ? _e155 : l), (max(0.0, (_e158 - upper_lo)) * sqrt(a)));
}

S1_Solid without_pore(vec3 q_1, vec3 d_1, float from, float to, bool last) {
    bool local_7 = false;
    bool local_8 = false;
    bool local_9 = false;
    bool local_10 = false;
    S1_Solid whole = S1_Solid(true, from, to, false);
    S1_Solid none = S1_Solid(false, from, to, false);
    bool _e11 = macro_look_finite(from);
    if (!(!(_e11))) {
        bool _e16 = macro_look_finite(to);
        local_7 = !(_e16);
    } else {
        local_7 = true;
    }
    bool _e19 = local_7;
    if ((_e19 || !((to > from)))) {
        return none;
    }
    float a_1 = dot(d_1.xy, d_1.xy);
    float b_1 = dot(q_1.xy, d_1.xy);
    float c_1 = (dot(q_1.xy, q_1.xy) - 0.2025);
    bool _e34 = macro_look_finite(a_1);
    if (!(!(_e34))) {
        bool _e39 = macro_look_finite(b_1);
        local_8 = !(_e39);
    } else {
        local_8 = true;
    }
    bool _e42 = local_8;
    if (!(_e42)) {
        bool _e46 = macro_look_finite(c_1);
        local_9 = !(_e46);
    } else {
        local_9 = true;
    }
    bool _e49 = local_9;
    if (_e49) {
        return none;
    }
    if ((a_1 == 0.0)) {
        return S1_Solid((c_1 >= 0.0), from, to, false);
    }
    float disc_1 = ((b_1 * b_1) - (a_1 * c_1));
    bool _e59 = macro_look_finite(disc_1);
    if (!(_e59)) {
        return none;
    }
    if ((disc_1 <= 0.0)) {
        return whole;
    }
    float root_1 = sqrt(disc_1);
    float qr = (-(b_1) - ((b_1 < 0.0) ? -(root_1) : root_1));
    float h0_ = (qr / a_1);
    float h1_ = ((qr == 0.0) ? ((-(b_1) + root_1) / a_1) : (c_1 / qr));
    bool _e78 = macro_look_finite(h0_);
    if (!(!(_e78))) {
        bool _e83 = macro_look_finite(h1_);
        local_10 = !(_e83);
    } else {
        local_10 = true;
    }
    bool _e86 = local_10;
    if (_e86) {
        return none;
    }
    float hole_lo = min(h0_, h1_);
    float hole_hi = max(h0_, h1_);
    if (((hole_hi <= from) || (hole_lo >= to))) {
        return whole;
    }
    bool left = (hole_lo > from);
    bool right = (hole_hi < to);
    if ((last && right)) {
        return S1_Solid(true, hole_hi, to, false);
    }
    if (left) {
        return S1_Solid(true, from, hole_lo, true);
    }
    if (right) {
        return S1_Solid(true, hole_hi, to, false);
    }
    return none;
}

S1_Way pore_exit(vec3 q_2, vec3 d_2) {
    bool local_11 = false;
    bool local_12 = false;
    float lo_1 = 0.0;
    float hi_1 = 0.0;
    float a_2 = dot(d_2, d_2);
    float b_2 = dot(q_2, d_2);
    float c_2 = (dot(q_2, q_2) - 1.0);
    float disc_2 = ((b_2 * b_2) - (a_2 * c_2));
    bool _e10 = macro_look_finite(a_2);
    if (!(!(_e10))) {
        bool _e15 = macro_look_finite(b_2);
        local_11 = !(_e15);
    } else {
        local_11 = true;
    }
    bool _e18 = local_11;
    if (!(_e18)) {
        bool _e22 = macro_look_finite(disc_2);
        local_12 = !(_e22);
    } else {
        local_12 = true;
    }
    bool _e25 = local_12;
    if (((_e25 || (a_2 <= 0.0)) || (disc_2 <= 0.0))) {
        S1_Way _e32 = past();
        return _e32;
    }
    float root_2 = sqrt(disc_2);
    lo_1 = max(0.0, ((-(b_2) - root_2) / a_2));
    hi_1 = ((-(b_2) + root_2) / a_2);
    if ((d_2.z > 1e-8)) {
        float _e47 = lo_1;
        lo_1 = max(_e47, (-(q_2.z) / d_2.z));
    } else {
        if ((d_2.z < -1e-8)) {
            float _e56 = hi_1;
            hi_1 = min(_e56, (-(q_2.z) / d_2.z));
        } else {
            if ((q_2.z <= 0.0)) {
                S1_Way _e65 = past();
                return _e65;
            }
        }
    }
    float _e66 = lo_1;
    float _e67 = hi_1;
    S1_Solid _e69 = without_pore(q_2, d_2, _e66, _e67, true);
    if (!(_e69.hit)) {
        S1_Way _e72 = past();
        return _e72;
    }
    vec3 l_1 = (q_2 + (d_2 * _e69.hi));
    bool _e76 = macro_look_finite3_(l_1);
    if ((!(_e76) || (l_1.z < 0.0))) {
        S1_Way _e82 = past();
        return _e82;
    }
    return S1_Way(true, _e69.hi, (_e69.inner ? vec3(-(l_1.xy), 0.0) : l_1), ((_e69.hi - _e69.lo) * sqrt(a_2)));
}

S4_Span cut(vec3 q_3, vec3 d_3, vec3 normal, float offset, S4_Span span) {
    S4_Span next = S4_Span(0.0, 0.0, vec3(0.0), false);
    bool local_13 = false;
    bool local_14 = false;
    next = span;
    next.hit = false;
    float speed_1 = dot(normal, d_3);
    float distance_1 = (offset - dot(normal, q_3));
    if (!(!(span.hit))) {
        bool _e16 = finite(speed_1);
        local_13 = !(_e16);
    } else {
        local_13 = true;
    }
    bool _e19 = local_13;
    if (!(_e19)) {
        bool _e23 = finite(distance_1);
        local_14 = !(_e23);
    } else {
        local_14 = true;
    }
    bool _e26 = local_14;
    if (_e26) {
        S4_Span _e27 = next;
        return _e27;
    }
    if ((speed_1 == 0.0)) {
        next.hit = (distance_1 >= 0.0);
        S4_Span _e33 = next;
        return _e33;
    }
    float t_4 = (distance_1 / speed_1);
    bool _e35 = finite(t_4);
    if (!(_e35)) {
        S4_Span _e37 = next;
        return _e37;
    }
    if ((speed_1 > 0.0)) {
        float _e41 = next.high;
        if ((t_4 < _e41)) {
            next.high = t_4;
            next.normal = normal;
        }
    } else {
        float _e47 = next.low;
        next.low = max(_e47, t_4);
    }
    float _e51 = next.high;
    float _e53 = next.low;
    next.hit = (_e51 > _e53);
    S4_Span _e55 = next;
    return _e55;
}

vec2 arm(int i) {
    int k_1 = (i - 6 * (i / 6));
    if ((k_1 == 0)) {
        return vec2(1.0, 0.0);
    }
    if ((k_1 == 1)) {
        return vec2(0.5, 0.8660254);
    }
    if ((k_1 == 2)) {
        return vec2(-0.5, 0.8660254);
    }
    if ((k_1 == 3)) {
        return vec2(-1.0, 0.0);
    }
    if ((k_1 == 4)) {
        return vec2(-0.5, -(0.8660254));
    }
    return vec2(0.5, -(0.8660254));
}

S4_Span chosen(S4_Span best, S4_Span next_1, bool last_1) {
    bool local_15 = false;
    if (next_1.hit) {
        local_15 = (!(best.hit) || (last_1 ? (next_1.high > best.high) : (next_1.low < best.low)));
    } else {
        local_15 = false;
    }
    bool _e17 = local_15;
    if (_e17) {
        return next_1;
    }
    return best;
}

S4_Span prism(vec3 q_4, vec3 d_4, vec2 origin, vec2 axis_3, float start, float end, float width, S4_Span span_1) {
    vec3 a_3 = vec3(axis_3, 0.0);
    vec3 b_3 = vec3(-(axis_3.y), axis_3.x, 0.0);
    vec3 p_4 = (q_4 - vec3(origin, 0.0));
    S4_Span _e21 = cut(p_4, d_4, a_3, end, span_1);
    S4_Span _e22 = cut(p_4, d_4, -(a_3), -(start), _e21);
    S4_Span _e23 = cut(p_4, d_4, b_3, width, _e22);
    S4_Span _e24 = cut(p_4, d_4, -(b_3), width, _e23);
    return _e24;
}

S4_Span crystal_hit(int kind, vec3 q_5, vec3 d_5, float from_1, float to_1, float arm_length, float branch_length, bool last_2) {
    S4_Span slab = S4_Span(0.0, 0.0, vec3(0.0), false);
    bool local_16 = false;
    bool local_17 = false;
    bool local_18 = false;
    bool local_19 = false;
    S4_Span best_1 = S4_Span(0.0, 0.0, vec3(0.0), false);
    S4_Span middle = S4_Span(0.0, 0.0, vec3(0.0), false);
    int i_1 = 0;
    int i_2 = 0;
    S4_Span next_2 = S4_Span(0.0, 0.0, vec3(0.0), false);
    slab = S4_Span(from_1, to_1, vec3(0.0), false);
    if (!(((kind != 8) && (kind != 9)))) {
        bool _e21 = finite3_(q_5);
        local_16 = !(_e21);
    } else {
        local_16 = true;
    }
    bool _e24 = local_16;
    if (!(_e24)) {
        bool _e28 = finite3_(d_5);
        local_17 = !(_e28);
    } else {
        local_17 = true;
    }
    bool _e31 = local_17;
    if (!((_e31 || !((dot(d_5, d_5) > 0.0))))) {
        bool _e40 = finite(from_1);
        local_18 = !(_e40);
    } else {
        local_18 = true;
    }
    bool _e43 = local_18;
    if (!(_e43)) {
        bool _e47 = finite(to_1);
        local_19 = !(_e47);
    } else {
        local_19 = true;
    }
    bool _e50 = local_19;
    if ((_e50 || !((to_1 > from_1)))) {
        S4_Span _e54 = slab;
        return _e54;
    }
    slab.hit = true;
    S4_Span _e62 = slab;
    S4_Span _e63 = cut(q_5, d_5, vec3(0.0, 0.0, 1.0), 1.0, _e62);
    slab = _e63;
    S4_Span _e69 = slab;
    S4_Span _e70 = cut(q_5, d_5, vec3(0.0, 0.0, -1.0), 0.0, _e69);
    slab = _e70;
    S4_Span _e76 = slab;
    S4_Span _e77 = cut(q_5, d_5, vec3(1.0, 0.0, 0.0), 1.0, _e76);
    slab = _e77;
    S4_Span _e83 = slab;
    S4_Span _e84 = cut(q_5, d_5, vec3(-1.0, 0.0, 0.0), 1.0, _e83);
    slab = _e84;
    S4_Span _e90 = slab;
    S4_Span _e91 = cut(q_5, d_5, vec3(0.0, 1.0, 0.0), 1.0, _e90);
    slab = _e91;
    S4_Span _e97 = slab;
    S4_Span _e98 = cut(q_5, d_5, vec3(0.0, -1.0, 0.0), 1.0, _e97);
    slab = _e98;
    bool _e100 = slab.hit;
    if (!(_e100)) {
        S4_Span _e102 = slab;
        return _e102;
    }
    S4_Span _e103 = slab;
    best_1 = _e103;
    best_1.hit = false;
    S4_Span _e107 = slab;
    middle = _e107;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e126 = i_1;
            i_1 = (_e126 + 1);
        }
        loop_init_1 = false;
        int _e112 = i_1;
        if ((_e112 < 6)) {
        } else {
            break;
        }
        {
            int _e114 = i_1;
            vec2 _e115 = arm(_e114);
            S4_Span _e123 = middle;
            S4_Span _e124 = cut(q_5, d_5, vec3(_e115, 0.0), ((kind == 8) ? 0.8 : 0.2), _e123);
            middle = _e124;
        }
    }
    S4_Span _e128 = best_1;
    S4_Span _e129 = middle;
    S4_Span _e130 = chosen(_e128, _e129, last_2);
    best_1 = _e130;
    if ((kind == 9)) {
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e178 = i_2;
                i_2 = (_e178 + 1);
            }
            loop_init_2 = false;
            int _e136 = i_2;
            if ((_e136 < 18)) {
            } else {
                break;
            }
            {
                int _e138 = i_2;
                vec2 _e141 = arm((_e138 / 3));
                S4_Span _e142 = slab;
                next_2 = _e142;
                int _e144 = i_2;
                if (((_e144 - 3 * (_e144 / 3)) == 0)) {
                    S4_Span _e153 = slab;
                    S4_Span _e154 = prism(q_5, d_5, vec2(0.0), _e141, 0.1, arm_length, 0.1, _e153);
                    next_2 = _e154;
                } else {
                    int _e157 = i_2;
                    int _e160 = i_2;
)"
R"(                    vec2 _e169 = arm(((_e157 / 3) + (((_e160 - 3 * (_e160 / 3)) == 1) ? 1 : 5)));
                    S4_Span _e172 = slab;
                    S4_Span _e173 = prism(q_5, d_5, (_e141 * 0.4), _e169, 0.0, branch_length, 0.075, _e172);
                    next_2 = _e173;
                }
                S4_Span _e174 = best_1;
                S4_Span _e175 = next_2;
                S4_Span _e176 = chosen(_e174, _e175, last_2);
                best_1 = _e176;
            }
        }
    }
    S4_Span _e180 = best_1;
    return _e180;
}

S4_Span snow_hit(uint grain_layout_3, vec3 q_6, vec3 d_6, float from_2, float to_2, uint seed_4, ivec2 cell_5, bool last_3) {
    float _e10 = random(seed_4, cell_5, 12u);
    float _e16 = random(seed_4, cell_5, 13u);
    S4_Span _e21 = crystal_hit(int(grain_layout_3), q_6, d_6, from_2, to_2, (0.82 + (0.1 * _e10)), (0.24 + (0.12 * _e16)), last_3);
    return _e21;
}

float grain_edge_weight(float chord, float minor_radius_1, float footprint_1) {
    float width_1 = sqrt(min(1.0, ((2.0 * max(footprint_1, 1e-8)) / max(minor_radius_1, 1e-8))));
    return smoothstep(0.0, width_1, chord);
}

S1_Way micro_shadow_entry(vec3 q_7, vec3 d_7, float limit, uint seed_5, ivec2 cell_6, uint grain_layout_4) {
    bool local_20 = false;
    bool local_21 = false;
    bool local_22 = false;
    float lo_2 = 0.0;
    float hi_2 = 0.0;
    bool local_23 = false;
    int plane_2 = 0;
    bool local_24 = false;
    bool _e6 = macro_look_finite(limit);
    if (!((!(_e6) || (limit <= 0.002)))) {
        bool _e15 = macro_look_finite(d_7.z);
        local_20 = !(_e15);
    } else {
        local_20 = true;
    }
    bool _e18 = local_20;
    if (_e18) {
        S1_Way _e19 = past();
        return _e19;
    }
    if (((grain_layout_4 == 8u) || (grain_layout_4 == 9u))) {
        S4_Span _e27 = snow_hit(grain_layout_4, q_7, d_7, 0.002, limit, seed_5, cell_6, false);
        if (!(_e27.hit)) {
            S1_Way _e30 = past();
            return _e30;
        }
        return S1_Way(true, _e27.low, vec3(0.0), ((_e27.high - _e27.low) * length(d_7)));
    }
    float a_4 = dot(d_7, d_7);
    float b_4 = dot(q_7, d_7);
    float c_3 = (dot(q_7, q_7) - 1.0);
    float disc_3 = ((b_4 * b_4) - (a_4 * c_3));
    bool _e49 = macro_look_finite(a_4);
    if (!(!(_e49))) {
        bool _e54 = macro_look_finite(b_4);
        local_21 = !(_e54);
    } else {
        local_21 = true;
    }
    bool _e57 = local_21;
    if (!(_e57)) {
        bool _e61 = macro_look_finite(disc_3);
        local_22 = !(_e61);
    } else {
        local_22 = true;
    }
    bool _e64 = local_22;
    if (((_e64 || (a_4 <= 0.0)) || (disc_3 <= 0.0))) {
        S1_Way _e71 = past();
        return _e71;
    }
    float root_3 = sqrt(disc_3);
    lo_2 = max(0.002, ((-(b_4) - root_3) / a_4));
    hi_2 = min(limit, ((-(b_4) + root_3) / a_4));
    if ((d_7.z > 1e-8)) {
        float _e87 = lo_2;
        lo_2 = max(_e87, (-(q_7.z) / d_7.z));
    } else {
        if ((d_7.z < -1e-8)) {
            float _e96 = hi_2;
            hi_2 = min(_e96, (-(q_7.z) / d_7.z));
        } else {
            if ((q_7.z <= 0.0)) {
                S1_Way _e105 = past();
                return _e105;
            }
        }
    }
    float _e106 = lo_2;
    bool _e107 = macro_look_finite(_e106);
    if (!(!(_e107))) {
        float _e112 = hi_2;
        bool _e113 = macro_look_finite(_e112);
        local_23 = !(_e113);
    } else {
        local_23 = true;
    }
    bool _e116 = local_23;
    float _e117 = lo_2;
    float _e118 = hi_2;
    if ((_e116 || (_e117 >= _e118))) {
        S1_Way _e121 = past();
        return _e121;
    }
    if ((((grain_layout_4 == 3u) || (grain_layout_4 == 4u)) || (grain_layout_4 == 10u))) {
        bool loop_init_3 = true;
        while(true) {
            if (!loop_init_3) {
                int _e191 = plane_2;
                plane_2 = (_e191 + 1);
            }
            loop_init_3 = false;
            int _e133 = plane_2;
            if ((_e133 < 5)) {
            } else {
                break;
            }
            {
                int _e135 = plane_2;
                vec3 _e137 = facet_normal(uint(_e135));
                int _e139 = plane_2;
                float _e142 = random(seed_5, cell_6, (7u + uint(_e139)));
                float _e148 = random(seed_5, cell_6, 11u);
                int _e153 = plane_2;
                float offset_2 = ((_e153 == 4) ? (0.72 + (0.24 * _e148)) : (0.68 + (0.24 * _e142)));
                float distance_2 = (offset_2 - dot(_e137, q_7));
                float speed_2 = dot(_e137, d_7);
                bool _e160 = macro_look_finite(distance_2);
                if (!(!(_e160))) {
                    bool _e165 = macro_look_finite(speed_2);
                    local_24 = !(_e165);
                } else {
                    local_24 = true;
                }
                bool _e168 = local_24;
                if (_e168) {
                    S1_Way _e169 = past();
                    return _e169;
                }
                if ((abs(speed_2) <= 1e-8)) {
                    if ((distance_2 < 0.0)) {
                        S1_Way _e175 = past();
                        return _e175;
                    }
                } else {
                    float t_5 = (distance_2 / speed_2);
                    bool _e177 = macro_look_finite(t_5);
                    if (!(_e177)) {
                        S1_Way _e179 = past();
                        return _e179;
                    }
                    if ((speed_2 > 0.0)) {
                        float _e182 = hi_2;
                        hi_2 = min(_e182, t_5);
                    } else {
                        float _e184 = lo_2;
                        lo_2 = max(_e184, t_5);
                    }
                }
                float _e186 = lo_2;
                float _e187 = hi_2;
                if ((_e186 >= _e187)) {
                    S1_Way _e189 = past();
                    return _e189;
                }
            }
        }
    }
    if ((grain_layout_4 == 7u)) {
        float _e195 = lo_2;
        float _e196 = hi_2;
        S1_Solid _e198 = without_pore(q_7, d_7, _e195, _e196, false);
        if (!(_e198.hit)) {
            S1_Way _e201 = past();
            return _e201;
        }
        lo_2 = _e198.lo;
        hi_2 = _e198.hi;
    }
    float _e205 = lo_2;
    float _e208 = hi_2;
    float _e209 = lo_2;
    return S1_Way(true, _e205, vec3(0.0), ((_e208 - _e209) * sqrt(a_4)));
}

float micro_sun_visibility(vec2 frac, ivec2 origin_in, vec3 dir_2, float ray_cells, bool grain_hit, ivec2 own_cell, vec3 light_in, float strength, float fp, float ceiling, float h_scale, highp sampler2D support_tex_1, vec2 normal_options_1, uvec4 keys_in, vec4 grain_1, vec4 shape_1, vec4 metric, bool on_height, highp sampler2D height_tex_2, ivec2 height_size, float height_fade, float total) {
    ivec2 origin_1 = ivec2(0);
    vec3 light = vec3(0.0);
    uvec4 keys = uvec4(0u);
    bool local_25 = false;
    vec3 start_1 = vec3(0.0);
    float occlusion = 0.0;
    int y = 0;
    int x_1 = 0;
    bool local_26 = false;
    vec2 jitter = vec2(0.0);
    float height_scale = 0.0;
    vec2 axis_4 = vec2(0.0);
    float z = 0.0;
    float h_2 = 0.0;
    origin_1 = origin_in;
    light = light_in;
    keys = keys_in;
    uint _e29 = keys.w;
    uint _e31 = part(_e29, 0u);
    keys.w = _e31;
    if (!((strength <= 0.0))) {
        vec3 _e37 = light;
        bool _e38 = macro_look_finite3_(_e37);
        local_25 = !(_e38);
    } else {
        local_25 = true;
    }
    bool _e41 = local_25;
    if (_e41) {
        return 1.0;
    }
    vec3 _e43 = light;
    float light_len = length(_e43);
    bool _e45 = macro_look_finite(light_len);
    if ((!(_e45) || (light_len <= 1e-6))) {
        return 1.0;
    }
    vec3 _e51 = light;
    light = (_e51 / vec3(light_len));
    float _e55 = light.z;
    float angle = smoothstep(0.12, 0.25, _e55);
    if ((angle <= 0.0)) {
        return 1.0;
    }
    start_1 = (vec3(frac, 0.0) + (dir_2 * ray_cells));
    vec3 _e67 = start_1;
    bool _e68 = macro_look_finite3_(_e67);
    float _e71 = start_1.x;
    float _e74 = start_1.y;
    if ((!(_e68) || (max(abs(_e71), abs(_e74)) > 64.0))) {
        return 1.0;
    }
    float _e82 = start_1.z;
    float _e85 = light.z;
    float limit_2 = min(3.0, ((ceiling - _e82) / _e85));
    bool _e89 = macro_look_finite(limit_2);
    if ((!(_e89) || (limit_2 <= 0.002))) {
        return 1.0;
    }
    vec3 _e95 = start_1;
    vec2 shift = floor(_e95.xy);
    ivec2 _e98 = origin_1;
    origin_1 = (_e98 + ivec2(ivec2(shift)));
    vec3 _e102 = start_1;
    float _e106 = start_1.z;
    start_1 = vec3((_e102.xy - shift), _e106);
    vec3 _e108 = light;
    vec2 travel_1 = (_e108.xy * limit_2);
    float inverse_travel = (1.0 / max(dot(travel_1, travel_1), 1e-20));
    uint _e117 = keys.w;
    float radius_1 = ((_e117 == 10u) ? 1.0 : 0.5);
    vec3 _e123 = start_1;
    vec3 _e125 = start_1;
    ivec2 lo_4 = ivec2(ivec2(floor((min(_e123.xy, (_e125.xy + travel_1)) - vec2(radius_1)))));
    vec3 _e134 = start_1;
    vec3 _e136 = start_1;
    ivec2 hi_4 = ivec2(ivec2(floor((max(_e134.xy, (_e136.xy + travel_1)) + vec2(radius_1)))));
    ivec2 span_2 = ((hi_4 - lo_4) + ivec2(1));
    uint _e153 = keys.w;
    if (((span_2.x * span_2.y) > ((_e153 == 10u) ? 64 : 32))) {
        return 1.0;
    }
    int y_end5_ = (hi_4.y + 1);
    y = lo_4.y;
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e484 = y;
            y = (_e484 + 1);
        }
        loop_init_4 = false;
        int _e168 = y;
        if ((_e168 < y_end5_)) {
        } else {
            break;
        }
        {
            int x_end6_ = (hi_4.x + 1);
            x_1 = lo_4.x;
            bool loop_init_5 = true;
            while(true) {
                if (!loop_init_5) {
                    int _e481 = x_1;
                    x_1 = (_e481 + 1);
                }
                loop_init_5 = false;
                int _e175 = x_1;
                if ((_e175 < x_end6_)) {
                } else {
                    break;
                }
                {
                    ivec2 _e177 = origin_1;
                    int _e178 = x_1;
                    int _e179 = y;
                    ivec2 c_4 = (_e177 + ivec2(_e178, _e179));
                    if (((grain_hit && (c_4.x == own_cell.x)) && (c_4.y == own_cell.y))) {
                        continue;
                    }
                    if ((shape_1.y < 1.0)) {
                        uint _e196 = keys.x;
                        float _e198 = random(_e196, c_4, 0u);
                        local_26 = (_e198 >= shape_1.y);
                    } else {
                        local_26 = false;
                    }
                    bool _e202 = local_26;
                    if (_e202) {
                        continue;
                    }
                    uint _e206 = keys.x;
                    float _e208 = random(_e206, c_4, 1u);
                    uint _e210 = keys.x;
                    float _e212 = random(_e210, c_4, 2u);
                    jitter = (vec2(0.35) + (0.3 * vec2(_e208, _e212)));
                    height_scale = 1.0;
                    axis_4 = vec2(1.0, 0.0);
                    uint _e225 = keys.w;
                    if ((_e225 >= 2u)) {
                        uint _e231 = keys.x;
                        float _e233 = random(_e231, c_4, 1u);
                        uint _e235 = keys.x;
                        float _e237 = random(_e235, c_4, 2u);
                        jitter = (vec2(0.08) + (0.84 * vec2(_e233, _e237)));
                        uint _e243 = keys.x;
                        float _e245 = random(_e243, c_4, 5u);
                        height_scale = (0.55 + (0.45 * _e245));
                        uint _e251 = keys.w;
                        if ((_e251 == 5u)) {
)"
R"(                            axis_4 = vec2(1.0, 0.0);
                        } else {
                            uint _e258 = keys.w;
                            if ((_e258 == 6u)) {
                                axis_4 = vec2(0.0, 1.0);
                            } else {
                                uint _e265 = keys.x;
                                float _e267 = random(_e265, c_4, 6u);
                                float rotation = (6.2831855 * _e267);
                                axis_4 = vec2(cos(rotation), sin(rotation));
                            }
                        }
                    }
                    uint _e274 = keys.x;
                    uint _e276 = keys.w;
                    vec2 _e277 = grain_radii(_e274, c_4, _e276, grain_1, shape_1);
                    float ru_1 = _e277.x;
                    float rv = _e277.y;
                    if (((ru_1 <= 1e-6) || (rv <= 1e-6))) {
                        continue;
                    }
                    uint _e286 = keys.w;
                    uint _e293 = keys.w;
                    float visible_radius = (rv * ((_e293 == 7u) ? 0.275 : ((_e286 == 9u) ? 0.075 : 1.0)));
                    uint _e301 = keys.w;
                    float _e305 = grain_visibility(visible_radius, fp, dir_2.z, _e301, (shape_1.w < 0.0));
                    if ((_e305 <= 0.0)) {
                        continue;
                    }
                    uint _e309 = keys.w;
                    uint _e313 = keys.w;
                    if (((_e309 >= 4u) && (_e313 < 10u))) {
                        uint _e318 = keys.x;
                        vec2 _e319 = axis_4;
                        vec2 _e320 = packed_jitter(_e318, c_4, _e277, _e319);
                        jitter = _e320;
                    }
                    int _e321 = x_1;
                    int _e323 = y;
                    vec2 _e326 = jitter;
                    vec3 _e328 = start_1;
                    vec2 light_centre = ((vec2(float(_e321), float(_e323)) + _e326) - _e328.xy);
                    vec2 light_separation = (light_centre - (travel_1 * clamp((dot(light_centre, travel_1) * inverse_travel), 0.0, 1.0)));
                    if ((on_height && (dot(light_separation, light_separation) > ((ru_1 * ru_1) * 1.00001)))) {
                        continue;
                    }
                    z = 0.0;
                    float _e350 = height_scale;
                    h_2 = ((((grain_1.w / grain_1.x) * _e305) * _e350) * h_scale);
                    if ((on_height && (height_fade > 0.0))) {
                        vec2 _e359 = jitter;
                        vec2 centre_uv = (((vec2(vec2(c_4)) + _e359) * grain_1.x) / metric.xy);
                        float _e366 = anchor_height(height_tex_2, centre_uv, height_size, shape_1.w);
                        if ((_e366 == -1000000.0)) {
                            return 1.0;
                        }
                        z = clamp(((_e366 * height_fade) / grain_1.x), -(total), total);
                    }
                    if (on_height) {
                        float _e375 = h_2;
                        float _e376 = z;
                        h_2 = min(_e375, (total - _e376));
                    }
                    float _e379 = h_2;
                    float _e382 = z;
                    float _e383 = h_2;
                    float _e386 = start_1.z;
                    if (((_e379 <= 1e-6) || ((_e382 + _e383) <= _e386))) {
                        continue;
                    }
                    vec3 _e389 = start_1;
                    int _e391 = x_1;
                    int _e393 = y;
                    vec2 _e397 = jitter;
                    vec2 offset_3 = ((_e389.xy - vec2(float(_e391), float(_e393))) - _e397);
                    float _e400 = axis_4.y;
                    float _e403 = axis_4.x;
                    vec2 perp = vec2(-(_e400), _e403);
                    vec2 _e407 = jitter;
                    float _e413 = h_2;
                    vec3 _e414 = site_normal(support_tex_1, normal_options_1, (((vec2(vec2(c_4)) + _e407) * grain_1.x) / metric.xy), _e413);
                    float _e416 = h_2;
                    uint _e418 = keys.w;
                    vec2 _e419 = site_scale(_e414, max(ru_1, rv), _e416, _e418);
                    float _e420 = h_2;
                    vec3 radii_1 = vec3(ru_1, rv, _e420);
                    float _e426 = start_1.z;
                    float _e427 = z;
                    vec3 _e433 = site_rotate(vec3((offset_3 / vec2(_e419.x)), ((_e426 - _e427) / _e419.y)), _e414, -1.0);
                    vec3 _e434 = light;
                    float _e440 = light.z;
                    vec3 _e445 = site_rotate(vec3((_e434.xy / vec2(_e419.x)), (_e440 / _e419.y)), _e414, -1.0);
                    vec2 _e447 = axis_4;
                    vec3 q_8 = (vec3(dot(_e433.xy, _e447), dot(_e433.xy, perp), _e433.z) / radii_1);
                    vec2 _e455 = axis_4;
                    vec3 d_8 = (vec3(dot(_e445.xy, _e455), dot(_e445.xy, perp), _e445.z) / radii_1);
                    uint _e463 = keys.x;
                    uint _e465 = keys.w;
                    S1_Way _e466 = micro_shadow_entry(q_8, d_8, limit_2, _e463, c_4, _e465);
                    if (_e466.hit) {
                        float _e469 = grain_edge_weight(_e466.chord, visible_radius, fp);
                        float weight = ((_e305 * _e469) * (1.0 - smoothstep(2.5, 3.0, _e466.ray)));
                        float _e478 = occlusion;
                        occlusion = max(_e478, weight);
                    }
                }
            }
        }
    }
    float _e487 = occlusion;
    return (1.0 - ((strength * angle) * _e487));
}

S2_Hit trace_grains(vec3 position, vec3 normal_1, vec2 uv_3, vec3 dx, vec3 dy, vec2 ux, vec2 uy, vec3 eye, bool front, float base_depth, mat4x4 view_proj, vec4 metric_1, uvec4 keys_in_1, vec4 grain_2, vec4 shape_2, vec4 view, vec3 sun_direction, float shadow_strength, highp sampler2D support_tex_2, vec2 normal_options_2, bool on_height_1, highp sampler2D height_tex_3, S2_Hit substrate, float height_range) {
    uvec4 keys_1 = uvec4(0u);
    S2_Hit result = S2_Hit(vec3(0.0), vec3(0.0), vec3(0.0), vec2(0.0), 0.0, false, false, false, 0.0, ivec2(0), vec2(0.0), 0.0, 0.0, 0.0, false, 0.0);
    bool local_27 = false;
    bool local_28 = false;
    bool local_29 = false;
    bool local_30 = false;
    bool local_31 = false;
    bool local_32 = false;
    bool local_33 = false;
    vec3 U = vec3(0.0);
    vec3 V = vec3(0.0);
    bool local_34 = false;
    vec3 N = vec3(0.0);
    vec3 toward = vec3(0.0);
    float max_ray = 1000000.0;
    float fp_1 = 0.0;
    float base_h = 0.0;
    float best_2 = 0.0;
    bool found = false;
    ivec2 lo_3 = ivec2(-1);
    ivec2 hi_3 = ivec2(1);
    bool swept = false;
    float substrate_envelope = 0.0;
    float total_1 = 0.0;
    ivec2 height_size_1 = ivec2(0);
    float height_fade_1 = 0.0;
    float reachable = 0.0;
    vec3 best_n = vec3(0.0, 0.0, 1.0);
    ivec2 best_cell = ivec2(0);
    vec2 best_local = vec2(0.0);
    float best_footprint = 0.0;
    float best_visibility = 0.0;
    int y_1 = 0;
    int x_2 = 0;
    bool local_35 = false;
    vec2 jitter_1 = vec2(0.0);
    float height_scale_1 = 0.0;
    vec2 axis_5 = vec2(0.0);
    float z_1 = 0.0;
    float h_3 = 0.0;
    float local_t = 0.0;
    float chord_1 = 0.0;
    vec3 gradient = vec3(0.0);
    vec3 n_2 = vec3(0.0);
    bool local_36 = false;
    float depth_1 = 0.0;
    keys_1 = keys_in_1;
    uint _e29 = keys_1.w;
    uint _e31 = part(_e29, 0u);
    keys_1.w = _e31;
    if ((on_height_1 && !(substrate.trace_complete))) {
        return substrate;
    }
    result = substrate;
    result = substrate;
    if (!(!(front))) {
        bool _e40 = macro_look_finite3_(position);
        local_27 = !(_e40);
    } else {
        local_27 = true;
    }
    bool _e43 = local_27;
    if (!(_e43)) {
        bool _e47 = macro_look_finite3_(normal_1);
        local_28 = !(_e47);
    } else {
        local_28 = true;
    }
    bool _e50 = local_28;
    if (!(_e50)) {
        bool _e54 = macro_look_finite3_(dx);
        local_29 = !(_e54);
    } else {
        local_29 = true;
    }
    bool _e57 = local_29;
    if (!(_e57)) {
        bool _e61 = macro_look_finite3_(dy);
        local_30 = !(_e61);
    } else {
        local_30 = true;
    }
    bool _e64 = local_30;
    if (!(_e64)) {
        bool _e68 = finite2_(uv_3);
        local_31 = !(_e68);
    } else {
        local_31 = true;
    }
    bool _e71 = local_31;
    if (!(_e71)) {
        bool _e75 = finite2_(ux);
        local_32 = !(_e75);
    } else {
        local_32 = true;
    }
    bool _e78 = local_32;
    if (!(_e78)) {
        bool _e82 = finite2_(uy);
        local_33 = !(_e82);
    } else {
        local_33 = true;
    }
    bool _e85 = local_33;
    if (_e85) {
        S2_Hit _e86 = result;
        return _e86;
    }
    vec2 mx_9_ = (ux * metric_1.xy);
    vec2 my_10_ = (uy * metric_1.xy);
    float jac_11_ = ((mx_9_.x * my_10_.y) - (mx_9_.y * my_10_.x));
    float denom = max((length(mx_9_) * length(my_10_)), 1e-30);
    if ((abs(jac_11_) < (denom * 0.0001))) {
        S2_Hit _e107 = result;
        return _e107;
    }
    U = (((dx * my_10_.y) - (dy * mx_9_.y)) / vec3(jac_11_));
    V = (((dy * mx_9_.x) - (dx * my_10_.x)) / vec3(jac_11_));
    vec2 chart_8_ = (uv_3 * metric_1.xy);
    float magnitude_12_ = max(max(abs(chart_8_.x), abs(chart_8_.y)), max(max(abs(position.x), abs(position.y)), abs(position.z)));
    float uncertainty_13_ = (((4.7683716e-7 * magnitude_12_) * (length(mx_9_) + length(my_10_))) / max(abs(jac_11_), 1e-30));
    float tolerance = clamp((0.02 + uncertainty_13_), 0.02, 0.25);
    vec3 _e155 = U;
    bool _e156 = macro_look_finite3_(_e155);
    if (!(!(_e156))) {
        vec3 _e161 = V;
        bool _e162 = macro_look_finite3_(_e161);
        local_34 = !(_e162);
    } else {
        local_34 = true;
    }
    bool _e165 = local_34;
    vec3 _e166 = U;
    vec3 _e167 = U;
    vec3 _e174 = V;
    vec3 _e175 = V;
    vec3 _e182 = U;
    vec3 _e183 = V;
    if ((((_e165 || (abs((dot(_e166, _e167) - 1.0)) > tolerance)) || (abs((dot(_e174, _e175) - 1.0)) > tolerance)) || (abs(dot(_e182, _e183)) > tolerance))) {
        S2_Hit _e188 = result;
        return _e188;
    }
    vec3 _e189 = U;
    U = normalize(_e189);
    vec3 _e191 = V;
    vec3 _e192 = U;
    vec3 _e193 = U;
    vec3 _e194 = V;
    V = normalize((_e191 - (_e192 * dot(_e193, _e194))));
    vec3 _e199 = U;
    vec3 _e200 = V;
    N = normalize(cross(_e199, _e200));
    vec3 _e204 = N;
    if ((dot(_e204, normal_1) < 0.0)) {
        vec3 _e208 = N;
        N = -(_e208);
    }
    vec3 _e210 = N;
    if ((dot(_e210, normal_1) < 0.995)) {
        S2_Hit _e214 = result;
        return _e214;
    }
    toward = (eye - position);
    if (on_height_1) {
        max_ray = (1000000.0 / grain_2.x);
    }
    if ((view.w > 0.5)) {
        toward = view.xyz;
    } else {
        vec3 _e226 = toward;
        float distance_3 = length(_e226);
        if (((distance_3 <= 0.0) || (distance_3 > 1e20))) {
            S2_Hit _e233 = result;
            return _e233;
        }
        vec3 _e234 = toward;
        toward = (_e234 / vec3(distance_3));
        max_ray = (distance_3 / grain_2.x);
    }
    vec3 _e239 = toward;
    vec3 _e240 = U;
    vec3 _e242 = toward;
    vec3 _e243 = V;
    vec3 _e245 = toward;
    vec3 _e246 = N;
    vec3 dir_3 = vec3(dot(_e239, _e240), dot(_e242, _e243), dot(_e245, _e246));
    bool _e249 = macro_look_finite3_(dir_3);
    uint _e253 = keys_1.w;
    if ((!(_e249) || (dir_3.z <= ((_e253 == 10u) ? 0.015 : 0.2)))) {
        S2_Hit _e261 = result;
        return _e261;
    }
    vec2 lattice_2 = ((uv_3 * metric_1.xy) / vec2(grain_2.x));
    bool _e267 = finite2_(lattice_2);
    if ((!(_e267) || (max(abs(lattice_2.x), abs(lattice_2.y)) >= 1048576.0))) {
        S2_Hit _e277 = result;
)"
R"(        return _e277;
    }
    fp_1 = max((max(length(mx_9_), length(my_10_)) / grain_2.x), (max(abs(lattice_2.x), abs(lattice_2.y)) * 2.3841858e-7));
    float _e292 = fp_1;
    fp_1 = max(_e292, 1e-8);
    uint _e297 = keys_1.w;
    uint _e304 = keys_1.w;
    uint _e315 = keys_1.w;
    uint _e319 = keys_1.w;
    float transverse = (grain_2.z * (((_e315 == 5u) || (_e319 == 6u)) ? min(0.25, (2.0 * shape_2.x)) : ((_e304 == 7u) ? 0.275 : ((_e297 == 9u) ? 0.075 : 1.0))));
    float _e329 = fp_1;
    uint _e332 = keys_1.w;
    float _e336 = grain_visibility(((0.5 * transverse) / grain_2.x), _e329, dir_3.z, _e332, (shape_2.w < 0.0));
    base_h = ((grain_2.w / grain_2.x) * _e336);
    float _e342 = base_h;
    if ((_e342 <= 1e-6)) {
        S2_Hit _e345 = result;
        return _e345;
    }
    vec2 floored = floor(lattice_2);
    vec2 frac_1 = (lattice_2 - floored);
    ivec2 origin_5 = ivec2(ivec2(floored));
    float _e351 = result.ray_metres;
    best_2 = (_e351 / grain_2.x);
    uint _e364 = keys_1.w;
    bool varied = (_e364 >= 2u);
    swept = (varied || (dir_3.z < 0.6));
    if (on_height_1) {
        total_1 = (abs(shape_2.w) / grain_2.x);
        height_size_1 = ivec2(uvec2(textureSize(height_tex_3, 0).xy));
        int _e388 = height_size_1.x;
        int _e392 = height_size_1.y;
        int _e397 = height_size_1.x;
        int _e402 = height_size_1.y;
        if (((((_e388 < 2) || (_e392 < 2)) || (_e397 > 512)) || (_e402 > 512))) {
            S2_Hit _e406 = result;
            return _e406;
        }
        ivec2 _e407 = height_size_1;
        vec2 height_lattice = (uv_3 * vec2(vec2(_e407)));
        bool _e411 = finite2_(height_lattice);
        if ((!(_e411) || (max(abs(height_lattice.x), abs(height_lattice.y)) >= 1048576.0))) {
            S2_Hit _e421 = result;
            return _e421;
        }
        ivec2 _e422 = height_size_1;
        vec2 pitch_inv_1 = (vec2(vec2(_e422)) / metric_1.xy);
        float chart_fp = max(max(length(mx_9_), length(my_10_)), (max(abs((uv_3.x * metric_1.x)), abs((uv_3.y * metric_1.y))) * 2.3841858e-7));
        uint _e455 = keys_1.w;
        float _e462 = bounded_height_fade((1.0 - smoothstep(0.25, 1.0, (chart_fp * max(pitch_inv_1.x, pitch_inv_1.y)))), dir_3, abs(shape_2.w), pitch_inv_1, grain_2.x, ((_e455 == 10u) && (shape_2.w < 0.0)));
        height_fade_1 = _e462;
        float _e463 = total_1;
        float _e464 = height_fade_1;
        substrate_envelope = (_e463 * _e464);
        swept = true;
    }
    uint _e468 = keys_1.w;
    float _e469 = base_h;
    float _e470 = substrate_envelope;
    float _e471 = dense_height_scale(_e468, dir_3, _e469, _e470);
    float _e472 = base_h;
    base_h = (_e472 * _e471);
    float _e474 = base_h;
    if ((_e474 <= 1e-6)) {
        S2_Hit _e477 = result;
        return _e477;
    }
    float _e478 = base_h;
    reachable = _e478;
    if (on_height_1) {
        float _e480 = total_1;
        float _e481 = substrate_envelope;
        float _e489 = base_h;
        reachable = min(_e480, ((_e481 * ((height_range < 0.0) ? (-1.0 - height_range) : 1.0)) + _e489));
    }
    bool _e492 = swept;
    if (_e492) {
        float _e493 = max_ray;
        float _e494 = reachable;
        float limit_3 = min(_e493, (_e494 / dir_3.z));
        vec2 travel_2 = (dir_3.xy * limit_3);
        bool _e500 = finite2_(travel_2);
        if ((!(_e500) || (max(abs(travel_2.x), abs(travel_2.y)) > 64.0))) {
            S2_Hit _e510 = result;
            return _e510;
        }
        uint _e512 = keys_1.w;
        float radius_2 = ((_e512 == 10u) ? 1.0 : 0.5);
        lo_3 = ivec2(ivec2(floor((min(frac_1, (frac_1 + travel_2)) - vec2(radius_2)))));
        hi_3 = ivec2(ivec2(floor((max(frac_1, (frac_1 + travel_2)) + vec2(radius_2)))));
        ivec2 _e532 = hi_3;
        ivec2 _e533 = lo_3;
        ivec2 span_3 = ((_e532 - _e533) + ivec2(1));
        if (((span_3.x * span_3.y) > 64)) {
            S2_Hit _e543 = result;
            return _e543;
        }
    }
    float _e545 = max_ray;
    float _e546 = reachable;
    vec2 projected_ray = (dir_3.xy * min(_e545, (_e546 / dir_3.z)));
    float inverse_length = (1.0 / max(dot(projected_ray, projected_ray), 1e-20));
    int _e572 = hi_3.y;
    int y_end14_ = (_e572 + 1);
    int _e576 = lo_3.y;
    y_1 = _e576;
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            int _e1094 = y_1;
            y_1 = (_e1094 + 1);
        }
        loop_init_6 = false;
        int _e578 = y_1;
        if ((_e578 < y_end14_)) {
        } else {
            break;
        }
        {
            int _e581 = hi_3.x;
            int x_end15_ = (_e581 + 1);
            int _e585 = lo_3.x;
            x_2 = _e585;
            bool loop_init_7 = true;
            while(true) {
                if (!loop_init_7) {
                    int _e1091 = x_2;
                    x_2 = (_e1091 + 1);
                }
                loop_init_7 = false;
                int _e587 = x_2;
                if ((_e587 < x_end15_)) {
                } else {
                    break;
                }
                {
                    int _e589 = x_2;
                    int _e590 = y_1;
                    ivec2 c_5 = (origin_5 + ivec2(_e589, _e590));
                    if ((shape_2.y < 1.0)) {
                        uint _e599 = keys_1.x;
                        float _e601 = random(_e599, c_5, 0u);
                        local_35 = (_e601 >= shape_2.y);
                    } else {
                        local_35 = false;
                    }
                    bool _e605 = local_35;
                    if (_e605) {
                        continue;
                    }
                    uint _e609 = keys_1.x;
                    float _e611 = random(_e609, c_5, 1u);
                    uint _e613 = keys_1.x;
                    float _e615 = random(_e613, c_5, 2u);
                    jitter_1 = (vec2(0.35) + (0.3 * vec2(_e611, _e615)));
                    height_scale_1 = 1.0;
                    axis_5 = vec2(1.0, 0.0);
                    if (varied) {
                        uint _e630 = keys_1.x;
                        float _e632 = random(_e630, c_5, 1u);
                        uint _e634 = keys_1.x;
                        float _e636 = random(_e634, c_5, 2u);
                        jitter_1 = (vec2(0.08) + (0.84 * vec2(_e632, _e636)));
                        uint _e642 = keys_1.x;
                        float _e644 = random(_e642, c_5, 5u);
                        height_scale_1 = (0.55 + (0.45 * _e644));
                        uint _e650 = keys_1.w;
                        if ((_e650 == 5u)) {
                            axis_5 = vec2(1.0, 0.0);
                        } else {
                            uint _e657 = keys_1.w;
                            if ((_e657 == 6u)) {
                                axis_5 = vec2(0.0, 1.0);
                            } else {
                                uint _e664 = keys_1.x;
                                float _e666 = random(_e664, c_5, 6u);
                                float angle_1 = (6.2831855 * _e666);
                                axis_5 = vec2(cos(angle_1), sin(angle_1));
                            }
                        }
                    }
                    uint _e673 = keys_1.x;
                    uint _e675 = keys_1.w;
                    vec2 _e676 = grain_radii(_e673, c_5, _e675, grain_2, shape_2);
                    float ru_2 = _e676.x;
                    float rv_1 = _e676.y;
                    if (((ru_2 <= 1e-6) || (rv_1 <= 1e-6))) {
                        continue;
                    }
                    uint _e685 = keys_1.w;
                    uint _e692 = keys_1.w;
                    float visible_radius_1 = (rv_1 * ((_e692 == 7u) ? 0.275 : ((_e685 == 9u) ? 0.075 : 1.0)));
                    float _e698 = fp_1;
                    uint _e701 = keys_1.w;
                    float _e705 = grain_visibility(visible_radius_1, _e698, dir_3.z, _e701, (shape_2.w < 0.0));
                    if ((_e705 <= 0.0)) {
                        continue;
                    }
                    uint _e709 = keys_1.w;
                    uint _e713 = keys_1.w;
                    if (((_e709 >= 4u) && (_e713 < 10u))) {
                        uint _e718 = keys_1.x;
                        vec2 _e719 = axis_5;
                        vec2 _e720 = packed_jitter(_e718, c_5, _e676, _e719);
                        jitter_1 = _e720;
                    }
                    int _e721 = x_2;
                    int _e723 = y_1;
                    vec2 _e726 = jitter_1;
                    vec2 centre = ((vec2(float(_e721), float(_e723)) + _e726) - frac_1);
                    vec2 nearest = (projected_ray * clamp((dot(centre, projected_ray) * inverse_length), 0.0, 1.0));
                    vec2 separation = (centre - nearest);
                    if ((on_height_1 && (dot(separation, separation) > ((ru_2 * ru_2) * 1.00001)))) {
                        continue;
                    }
                    z_1 = 0.0;
                    float _e748 = height_scale_1;
                    h_3 = ((((grain_2.w / grain_2.x) * _e705) * _e748) * _e471);
                    float _e752 = height_fade_1;
                    if ((on_height_1 && (_e752 > 0.0))) {
                        vec2 _e758 = jitter_1;
                        vec2 centre_uv_1 = (((vec2(vec2(c_5)) + _e758) * grain_2.x) / metric_1.xy);
                        ivec2 _e764 = height_size_1;
                        float _e766 = anchor_height(height_tex_3, centre_uv_1, _e764, shape_2.w);
                        if ((_e766 == -1000000.0)) {
                            S2_Hit _e769 = result;
                            return _e769;
                        }
                        float _e770 = height_fade_1;
                        float _e774 = total_1;
                        float _e776 = total_1;
                        z_1 = clamp(((_e766 * _e770) / grain_2.x), -(_e774), _e776);
                    }
                    if (on_height_1) {
                        float _e778 = h_3;
                        float _e779 = total_1;
                        float _e780 = z_1;
                        h_3 = min(_e778, (_e779 - _e780));
                    }
                    float _e783 = h_3;
                    float _e786 = z_1;
                    float _e787 = h_3;
                    if (((_e783 <= 1e-6) || ((_e786 + _e787) <= 0.0))) {
                        continue;
                    }
                    vec2 _e794 = jitter_1;
                    float _e800 = h_3;
                    vec3 _e801 = site_normal(support_tex_2, normal_options_2, (((vec2(vec2(c_5)) + _e794) * grain_2.x) / metric_1.xy), _e800);
                    float _e803 = h_3;
                    uint _e805 = keys_1.w;
                    vec2 _e806 = site_scale(_e801, max(ru_2, rv_1), _e803, _e805);
                    float _e807 = h_3;
                    vec3 radii_2 = vec3(ru_2, rv_1, _e807);
                    float below = ((max(ru_2, rv_1) * length(_e801.xy)) * _e806.y);
                    float _e815 = z_1;
                    float origin_ray = ((_e815 - below) / dir_3.z);
                    float _e819 = max_ray;
                    if ((origin_ray >= _e819)) {
                        continue;
                    }
                    vec3 _e832 = site_rotate(vec3((((dir_3.xy * origin_ray) - centre) / vec2(_e806.x)), (-(below) / _e806.y)), _e801, -1.0);
                    vec3 _e842 = site_rotate(vec3((dir_3.xy / vec2(_e806.x)), (dir_3.z / _e806.y)), _e801, -1.0);
                    float _e844 = axis_5.y;
                    float _e847 = axis_5.x;
                    vec2 perp_1 = vec2(-(_e844), _e847);
                    vec2 _e850 = axis_5;
                    vec3 q_9 = (vec3(dot(_e832.xy, _e850), dot(_e832.xy, perp_1), _e832.z) / radii_2);
                    vec2 _e858 = axis_5;
)"
R"(                    vec3 d_9 = (vec3(dot(_e842.xy, _e858), dot(_e842.xy, perp_1), _e842.z) / radii_2);
                    local_t = 0.0;
                    chord_1 = 0.0;
                    gradient = vec3(0.0);
                    uint _e873 = keys_1.w;
                    uint _e877 = keys_1.w;
                    uint _e882 = keys_1.w;
                    if ((((_e873 == 3u) || (_e877 == 4u)) || (_e882 == 10u))) {
                        uint _e887 = keys_1.x;
                        S1_Way _e888 = faceted_exit(q_9, d_9, _e887, c_5);
                        if (!(_e888.hit)) {
                            continue;
                        }
                        local_t = _e888.ray;
                        gradient = _e888.gradient;
                        chord_1 = _e888.chord;
                    } else {
                        uint _e895 = keys_1.w;
                        if ((_e895 == 7u)) {
                            S1_Way _e898 = pore_exit(q_9, d_9);
                            if (!(_e898.hit)) {
                                continue;
                            }
                            local_t = _e898.ray;
                            gradient = _e898.gradient;
                            chord_1 = _e898.chord;
                        } else {
                            uint _e905 = keys_1.w;
                            uint _e909 = keys_1.w;
                            if (((_e905 == 8u) || (_e909 == 9u))) {
                                uint _e914 = keys_1.w;
                                uint _e918 = keys_1.x;
                                S4_Span _e920 = snow_hit(_e914, q_9, d_9, 0.0, 1e20, _e918, c_5, true);
                                if (!(_e920.hit)) {
                                    continue;
                                }
                                local_t = _e920.high;
                                gradient = _e920.normal;
                                chord_1 = ((_e920.high - _e920.low) * length(d_9));
                            } else {
                                float a_5 = dot(d_9, d_9);
                                float b_5 = dot(q_9, d_9);
                                float c0_ = (dot(q_9, q_9) - 1.0);
                                float disc_4 = ((b_5 * b_5) - (a_5 * c0_));
                                if (((disc_4 < 0.0) || (a_5 <= 0.0))) {
                                    continue;
                                }
                                float root_4 = sqrt(disc_4);
                                local_t = ((-(b_5) + root_4) / a_5);
                                float _e947 = local_t;
                                chord_1 = (max(0.0, (_e947 - max(0.0, ((-(b_5) - root_4) / a_5)))) * sqrt(a_5));
                            }
                        }
                    }
                    float _e958 = local_t;
                    float t_6 = (origin_ray + _e958);
                    float _e960 = best_2;
                    float _e962 = max_ray;
                    if (!(((t_6 > _e960) && (t_6 < _e962)))) {
                        continue;
                    }
                    float _e968 = total_1;
                    if ((on_height_1 && ((t_6 * dir_3.z) > (_e968 * 1.000001)))) {
                        continue;
                    }
                    float _e973 = local_t;
                    vec3 l_2 = (q_9 + (d_9 * _e973));
                    vec3 _e976 = gradient;
                    uint _e978 = keys_1.w;
                    uint _e982 = keys_1.w;
                    uint _e987 = keys_1.w;
                    uint _e992 = keys_1.w;
                    uint _e997 = keys_1.w;
                    uint _e1002 = keys_1.w;
                    n_2 = normalize(((((((((_e978 == 3u) || (_e982 == 4u)) || (_e987 == 10u)) || (_e992 == 7u)) || (_e997 == 8u)) || (_e1002 == 9u)) ? _e976 : l_2) / radii_2));
                    if (varied) {
                        float _e1011 = axis_5.x;
                        float _e1013 = n_2.x;
                        float _e1016 = axis_5.y;
                        float _e1018 = n_2.y;
                        float _e1022 = axis_5.y;
                        float _e1024 = n_2.x;
                        float _e1027 = axis_5.x;
                        float _e1029 = n_2.y;
                        float _e1033 = n_2.z;
                        n_2 = normalize(vec3(((_e1011 * _e1013) - (_e1016 * _e1018)), ((_e1022 * _e1024) + (_e1027 * _e1029)), _e1033));
                    }
                    if ((l_2.z < 0.0)) {
                        continue;
                    }
                    vec3 _e1039 = n_2;
                    vec3 _e1041 = site_rotate(_e1039, _e801, 1.0);
                    n_2 = _e1041;
                    vec3 _e1042 = n_2;
                    float _e1048 = n_2.z;
                    n_2 = vec3((_e1042.xy / vec2(_e806.x)), (_e1048 / _e806.y));
                    vec3 _e1052 = n_2;
                    n_2 = normalize(_e1052);
                    vec3 _e1054 = n_2;
                    bool _e1055 = macro_look_finite3_(_e1054);
                    float _e1058 = n_2.z;
                    if ((!(_e1055) || (_e1058 < 0.0))) {
                        continue;
                    }
                    float _e1062 = chord_1;
                    float _e1063 = fp_1;
                    float _e1064 = grain_edge_weight(_e1062, visible_radius_1, _e1063);
                    float visibility = (_e705 * _e1064);
                    if ((visibility <= 0.0)) {
                        continue;
                    }
                    found = true;
                    best_2 = t_6;
                    best_visibility = visibility;
                    vec3 _e1073 = n_2;
                    best_n = normalize(mix(vec3(0.0, 0.0, 1.0), _e1073, visibility));
                    result.support_tangent = _e801;
                    best_cell = c_5;
                    best_local = ((l_2.xy * radii_2.xy) * grain_2.x);
                    float _e1082 = fp_1;
                    vec3 _e1085 = n_2;
                    best_footprint = ((_e1082 * grain_2.x) / max(0.05, dot(_e1085, dir_3)));
                }
            }
        }
    }
    bool _e1096 = found;
    if (_e1096) {
        vec3 _e1097 = toward;
        float _e1098 = best_2;
        vec3 offset_4 = (_e1097 * (_e1098 * grain_2.x));
        vec3 hit_position = (position + offset_4);
        vec4 clip = (view_proj * vec4(hit_position, 1.0));
        bool _e1107 = macro_look_finite3_(clip.xyz);
        if (!(!(_e1107))) {
            bool _e1113 = macro_look_finite(clip.w);
            local_36 = !(_e1113);
        } else {
            local_36 = true;
        }
        bool _e1116 = local_36;
        if ((_e1116 || !((clip.w > 0.0)))) {
            S2_Hit _e1122 = result;
            return _e1122;
        }
        depth_1 = (clip.z / clip.w);
        if ((shape_2.z < 0.5)) {
            float _e1130 = depth_1;
            depth_1 = ((_e1130 * 0.5) + 0.5);
        }
        float _e1135 = depth_1;
        float _e1138 = depth_1;
        if (!(((_e1135 >= 0.0) && (_e1138 <= base_depth)))) {
            S2_Hit _e1142 = result;
            return _e1142;
        }
        result.position = hit_position;
        vec3 _e1145 = U;
        float _e1147 = best_n.x;
        vec3 _e1149 = V;
        float _e1151 = best_n.y;
        vec3 _e1154 = N;
        float _e1156 = best_n.z;
        result.normal = normalize((((_e1145 * _e1147) + (_e1149 * _e1151)) + (_e1154 * _e1156)));
        vec3 _e1161 = U;
        vec3 _e1163 = V;
        result.uv = (uv_3 + (vec2(dot(offset_4, _e1161), dot(offset_4, _e1163)) / metric_1.xy));
        float _e1170 = depth_1;
        result.depth = _e1170;
        result.hit = true;
        result.grain_hit = true;
        float _e1176 = best_2;
        result.ray_metres = (_e1176 * grain_2.x);
        ivec2 _e1180 = best_cell;
        result.grain_cell = _e1180;
        vec2 _e1182 = best_local;
        result.local_metric = _e1182;
        float _e1184 = best_footprint;
        result.local_footprint = _e1184;
        float _e1186 = best_visibility;
        result.visibility = _e1186;
    }
    if ((shadow_strength > 0.0)) {
        vec3 _e1189 = U;
        vec3 _e1191 = V;
        vec3 _e1193 = N;
        vec3 light_1 = vec3(dot(sun_direction, _e1189), dot(sun_direction, _e1191), dot(sun_direction, _e1193));
        float _e1198 = result.ray_metres;
        bool _e1202 = result.grain_hit;
        ivec2 _e1204 = result.grain_cell;
        float _e1205 = fp_1;
        float _e1206 = reachable;
        uvec4 _e1207 = keys_1;
        ivec2 _e1208 = height_size_1;
        float _e1209 = height_fade_1;
        float _e1210 = total_1;
        float _e1211 = micro_sun_visibility(frac_1, origin_5, dir_3, (_e1198 / grain_2.x), _e1202, _e1204, light_1, shadow_strength, _e1205, _e1206, _e471, support_tex_2, normal_options_2, _e1207, grain_2, shape_2, metric_1, on_height_1, height_tex_3, _e1208, _e1209, _e1210);
        result.sun_visibility = _e1211;
    }
    S2_Hit _e1212 = result;
    return _e1212;
}

S2_Hit missed(vec3 position_1, vec3 normal_2, vec2 uv_4, float depth_2) {
    return S2_Hit(position_1, normal_2, vec3(0.0), uv_4, depth_2, false, false, true, 0.0, ivec2(0), vec2(0.0), 0.0, 0.0, 1.0, false, 0.0);
}

vec2 fraction(uvec4 origin_2) {
    return (vec2(float(origin_2.z), float(origin_2.w)) * 2.3283064e-10);
}

float hash(uint seed_6, ivec2 cell_7, uint channel_1) {
    uint _e5 = mix32_(uint(cell_7.x));
    uint _e11 = mix32_((uint(cell_7.y) ^ 2839729435u));
    uint _e13 = mix32_(channel_1);
    uint _e15 = mix32_((((seed_6 ^ _e5) ^ _e11) ^ _e13));
    return ((float((_e15 >> 8u)) * 1.192093e-7) - 1.0);
}

float noise(uint seed_7, ivec2 cell_8, vec2 f, uint ch) {
    float _e4 = hash(seed_7, cell_8, ch);
    float _e9 = hash(seed_7, (cell_8 + ivec2(1, 0)), ch);
    float _e16 = hash(seed_7, (cell_8 + ivec2(0, 1)), ch);
    float _e21 = hash(seed_7, (cell_8 + ivec2(1, 1)), ch);
    return mix(mix(_e4, _e9, f.x), mix(_e16, _e21, f.x), f.y);
}

ivec2 shifted(uvec4 origin_3, ivec2 cell_9) {
    return ivec2(int((origin_3.x + uint(cell_9.x))), int((origin_3.y + uint(cell_9.y))));
}

uvec4 finer(uvec4 origin_4, uint i_3) {
    if ((i_3 == 0u)) {
        return origin_4;
    }
    return uvec4(((origin_4.x << uint(i_3)) + (origin_4.z >> uint((32u - i_3)))), ((origin_4.y << uint(i_3)) + (origin_4.w >> uint((32u - i_3)))), (origin_4.z << uint(i_3)), (origin_4.w << uint(i_3)));
}

float sediment_band(ivec2 cell_10, vec2 f_1, uint seed_8, uint band, float ratio, float field, float pocket, bool dark) {
    if ((band < 2u)) {
        return (0.18 * field);
    }
    float _e16 = hash(seed_8, cell_10, 6u);
    float _e18 = hash(seed_8, cell_10, 7u);
    vec2 d_10 = ((f_1 - vec2(0.5)) - (0.29 * vec2(_e16, _e18)));
    float _e24 = hash(seed_8, cell_10, 8u);
    float radius_3 = (0.035 + (0.076 * (1.0 + _e24)));
    float _e32 = hash(seed_8, cell_10, 9u);
    float slope = (0.55 * _e32);
    vec2 axis_6 = abs(vec2((d_10.x + (slope * d_10.y)), ((d_10.y - ((0.38 * slope) * d_10.x)) * 1.45)));
    float distance_4 = (max(axis_6.x, axis_6.y) + (0.28 * min(axis_6.x, axis_6.y)));
    float edge = max(0.022, (ratio * 0.75));
    float fleck = (1.0 - smoothstep((radius_3 - edge), (radius_3 + edge), distance_4));
    float filtered = (1.0 - smoothstep(0.08, 0.33, ratio));
    float _e73 = hash(seed_8, cell_10, 10u);
    float occupied = ((_e73 < pocket) ? 1.0 : 0.0);
    float pigment = (((((dark ? -0.9 : 0.33) * (fleck - 0.045)) * occupied) * filtered) * (1.3 + (0.7 * field)));
    return ((0.23 * field) + (pigment * 2.8));
}

vec3 refine_albedo_from(S3_Origins from_3, vec3 base, vec2 uv_5, vec2 du, vec2 dv, vec4 metric_2, vec4 detail, uvec4 keys_2) {
    bool local_37 = false;
    bool local_38 = false;
    bool local_39 = false;
    bool local_40 = false;
    vec2 p_1 = vec2(0.0);
    float footprint_2 = 0.0;
    float fine = 0.0;
    vec2 t_1 = vec2(0.0);
)"
R"(    float pocket_1 = 0.0;
    vec2 f_2 = vec2(0.0);
    float scale_1 = 0.0;
    float amplitude = 1.0;
    vec3 sum = vec3(0.0);
    uint i_4 = 0u;
    vec2 lattice = vec2(0.0);
    vec2 t_2 = vec2(0.0);
    float mono = 0.0;
    vec3 n_3 = vec3(0.0);
    vec3 delta = vec3(0.0);
    bool _e8 = macro_look_finite3_(base);
    if (!(!(_e8))) {
        bool _e13 = finite2_(uv_5);
        local_37 = !(_e13);
    } else {
        local_37 = true;
    }
    bool _e16 = local_37;
    if (!(_e16)) {
        bool _e20 = finite2_(du);
        local_38 = !(_e20);
    } else {
        local_38 = true;
    }
    bool _e23 = local_38;
    if (!(_e23)) {
        bool _e27 = finite2_(dv);
        local_39 = !(_e27);
    } else {
        local_39 = true;
    }
    bool _e30 = local_39;
    if (!((((((_e30 || (min(base.x, min(base.y, base.z)) < 0.0)) || (max(base.x, max(base.y, base.z)) > 1.0)) || (detail.x <= 0.0)) || (detail.w <= 0.0)) || (keys_2.y == 0u)))) {
        uint _e64 = part(keys_2.z, 0u);
        local_40 = (_e64 == 0u);
    } else {
        local_40 = true;
    }
    bool _e68 = local_40;
    if (_e68) {
        return base;
    }
    p_1 = (uv_5 * metric_2.xy);
    footprint_2 = max(length((du * metric_2.xy)), length((dv * metric_2.xy)));
    float _e80 = footprint_2;
    float _e82 = p_1.x;
    float _e85 = p_1.y;
    footprint_2 = max(_e80, (max(abs(_e82), abs(_e85)) * 2.3841858e-7));
    uint _e93 = part(keys_2.y, 0u);
    uint _e96 = part(keys_2.y, 8u);
    if ((_e96 == 1u)) {
        float _e100 = p_1.x;
        p_1.x = (_e100 * 0.125);
    } else {
        if ((_e96 == 2u)) {
            float _e106 = p_1.y;
            p_1.y = (_e106 * 0.125);
        } else {
            if ((_e96 == 3u)) {
                float _e112 = p_1.x;
                p_1.x = (_e112 * 0.03125);
            } else {
                if ((_e96 == 4u)) {
                    float _e118 = p_1.y;
                    p_1.y = (_e118 * 0.03125);
                }
            }
        }
    }
    bool sediment = ((_e96 == 5u) || (_e96 == 6u));
    float _e126 = footprint_2;
    float meso = (sediment ? smoothstep(0.00055, 0.0025, (_e126 / metric_2.z)) : 1.0);
    if ((meso < 1.0)) {
        float last_band = (metric_2.z * exp2((1.0 - float(_e93))));
        float fine_scale = min(metric_2.z, max(last_band, (metric_2.w * 32.0)));
        vec2 _e150 = p_1;
        vec2 _e154 = fraction(from_3.fine);
        vec2 q_10 = ((_e150 / vec2(fine_scale)) + _e154);
        float _e160 = footprint_2;
        if ((((fine_scale < (metric_2.z * 0.125)) && (_e160 < (0.5 * fine_scale))) && (max(abs(q_10.x), abs(q_10.y)) < 1048576.0))) {
            t_1 = (q_10 - floor(q_10));
            vec2 _e176 = t_1;
            vec2 _e177 = t_1;
            vec2 _e179 = t_1;
            t_1 = ((_e176 * _e177) * (vec2(3.0) - (2.0 * _e179)));
            float _e189 = footprint_2;
            ivec2 _e204 = shifted(from_3.fine, ivec2(ivec2(floor(q_10))));
            vec2 _e205 = t_1;
            float _e207 = noise((keys_2.x ^ 600618129u), _e204, _e205, 0u);
            fine = (((0.16 * detail.x) * (1.0 - smoothstep(0.125, 0.5, (_e189 / fine_scale)))) * _e207);
        }
        if ((meso == 0.0)) {
            float _e215 = fine;
            return (base + (min(base, (vec3(1.0) - base)) * _e215));
        }
    }
    if (sediment) {
        vec2 _e220 = p_1;
        vec2 _e225 = fraction(from_3.pocket);
        vec2 q_11 = ((_e220 / vec2(metric_2.z)) + _e225);
        if ((max(abs(q_11.x), abs(q_11.y)) < 1048576.0)) {
            f_2 = (q_11 - floor(q_11));
            vec2 _e237 = f_2;
            vec2 _e238 = f_2;
            vec2 _e240 = f_2;
            f_2 = ((_e237 * _e238) * (vec2(3.0) - (2.0 * _e240)));
            ivec2 _e254 = shifted(from_3.pocket, ivec2(ivec2(floor(q_11))));
            vec2 _e255 = f_2;
            float _e257 = noise((keys_2.x ^ 3894978971u), _e254, _e255, 0u);
            pocket_1 = clamp((0.05 + (1.5 * _e257)), -0.9, 0.95);
        }
    }
    scale_1 = metric_2.z;
    bool loop_init_8 = true;
    while(true) {
        if (!loop_init_8) {
            uint _e421 = i_4;
            i_4 = (_e421 + 1u);
        }
        loop_init_8 = false;
        uint _e275 = i_4;
        if ((_e275 < 24u)) {
        } else {
            break;
        }
        {
            uint _e277 = i_4;
            float _e279 = scale_1;
            float _e283 = amplitude;
            if ((((_e277 >= _e93) || (_e279 < metric_2.w)) || (_e283 <= 0.0))) {
                break;
            }
            float _e287 = footprint_2;
            float _e288 = scale_1;
            float ratio_1 = (_e287 / _e288);
            if ((ratio_1 >= 0.5)) {
                break;
            }
            vec2 _e292 = p_1;
            float _e293 = scale_1;
            lattice = (_e292 / vec2(_e293));
            if (sediment) {
                uint _e303 = i_4;
                vec2 axis_7 = (((_e303 & 1u) != 0u) ? vec2(0.28, -0.96) : vec2(0.8, 0.6));
                vec2 _e309 = lattice;
                vec2 _e315 = lattice;
                lattice = vec2(dot(axis_7, _e309), dot(vec2(-(axis_7.y), axis_7.x), _e315));
            }
            uint _e320 = i_4;
            uint _e326 = i_4;
            uvec4 _e327 = finer((((_e320 & 1u) != 0u) ? from_3.odd : from_3.even), _e326);
            vec2 _e328 = lattice;
            vec2 _e329 = fraction(_e327);
            lattice = (_e328 + _e329);
            vec2 _e331 = lattice;
            bool _e332 = finite2_(_e331);
            float _e335 = lattice.x;
            float _e338 = lattice.y;
            if ((!(_e332) || (max(abs(_e335), abs(_e338)) >= 1048576.0))) {
                break;
            }
            vec2 _e344 = lattice;
            vec2 floor_cell = floor(_e344);
            ivec2 _e348 = shifted(_e327, ivec2(ivec2(floor_cell)));
            vec2 _e349 = lattice;
            t_2 = (_e349 - floor_cell);
            vec2 _e352 = t_2;
            vec2 _e353 = t_2;
            vec2 _e355 = t_2;
            t_2 = ((_e352 * _e353) * (vec2(3.0) - (2.0 * _e355)));
            float _e362 = amplitude;
            float weight_1 = (_e362 * (1.0 - smoothstep(0.125, 0.5, ratio_1)));
            uint _e370 = i_4;
            uint _e371 = mix32_(_e370);
            uint _e373 = mix32_((keys_2.x ^ _e371));
            vec2 _e374 = t_2;
            float _e376 = noise(_e373, _e348, _e374, 0u);
            mono = _e376;
            if (((_e96 == 5u) || (_e96 == 6u))) {
                vec2 _e383 = lattice;
                uint _e385 = i_4;
                float _e386 = mono;
                float _e387 = pocket_1;
                float _e390 = sediment_band(_e348, (_e383 - floor_cell), _e373, _e385, ratio_1, _e386, _e387, (_e96 == 6u));
                mono = _e390;
            }
            float _e391 = mono;
            n_3 = vec3(_e391);
            if ((detail.y > 0.0)) {
                vec3 _e397 = n_3;
                vec2 _e398 = t_2;
                float _e400 = noise(_e373, _e348, _e398, 1u);
                vec2 _e401 = t_2;
                float _e403 = noise(_e373, _e348, _e401, 2u);
                vec2 _e404 = t_2;
                float _e406 = noise(_e373, _e348, _e404, 3u);
                n_3 = mix(_e397, vec3(_e400, _e403, _e406), detail.y);
            }
            vec3 _e410 = sum;
            vec3 _e411 = n_3;
            sum = (_e410 + (weight_1 * _e411));
            float _e414 = amplitude;
            amplitude = (_e414 * detail.z);
            float _e417 = scale_1;
            scale_1 = (_e417 * 0.5);
        }
    }
    vec3 _e423 = sum;
    delta = clamp((_e423 * (detail.x / detail.w)), vec3(-1.0), vec3(1.0));
    if ((meso < 1.0)) {
        float _e436 = fine;
        vec3 _e438 = delta;
        delta = mix(vec3(_e436), _e438, meso);
    }
    vec3 _e444 = delta;
    return (base + (min(base, (vec3(1.0) - base)) * _e444));
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    vec3 n = vec3(0.0, 0.0, 1.0);
    vec2 uv = vec2(0.0);
    float in_sun = 1.0;
    float depth = 0.5;
    Chart chart = u0;
    vec3 place = vec3((((corner.at * 0.5) * chart.picture.z) * vec2(1.0, (chart.picture.y / chart.picture.x))), 0.0);
    uv = ((place.xy / chart.metric.xy) + vec2(0.5));
    vec2 _e32 = uv;
    vec2 du_19_ = dFdx(_e32);
    vec2 _e34 = uv;
    vec2 dv_20_ = dFdy(_e34);
    vec3 px = dFdx(place);
    vec3 py = dFdy(place);
    vec3 light_2 = normalize(vec3(cos(chart.picture.w), sin(chart.picture.w), 0.55));
    if ((chart.base.w > 0.5)) {
        mat4x4 clip_1 = mat4x4(vec4(1.0, 0.0, 0.0, 0.0), vec4(0.0, 1.0, 0.0, 0.0), vec4(0.0, 0.0, -100.0, 0.0), vec4(0.0, 0.0, 0.0, 1.0));
        vec3 _e76 = n;
        vec2 _e77 = uv;
        vec3 _e96 = n;
        vec2 _e97 = uv;
        S2_Hit _e99 = missed(place, _e96, _e97, 0.5);
        S2_Hit _e101 = trace_grains(place, _e76, _e77, px, py, du_19_, dv_20_, chart.view.xyz, true, 0.5, clip_1, chart.metric, chart.keys, chart.grain, chart.shape, chart.view, light_2, chart.pigment.z, tex0, vec2(0.0), false, tex0, _e99, 0.0);
        if (_e101.hit) {
            n = _e101.normal;
            uv = _e101.uv;
            depth = _e101.depth;
        }
        in_sun = _e101.sun_visibility;
    }
    vec3 base_17_ = chart.base.xyz;
    vec2 uv_18_ = uv;
    vec4 metric_21_ = chart.metric;
    vec4 detail_22_ = chart.detail;
    uvec4 keys_23_ = chart.keys;
    uvec4 none_24_ = uvec4(0u);
    vec3 _e116 = refine_albedo_from(S3_Origins(none_24_, none_24_, none_24_, none_24_), base_17_, uv_18_, du_19_, dv_20_, metric_21_, detail_22_, keys_23_);
    vec3 _e117 = n;
    float _e123 = in_sun;
    vec3 lit = (_e116 * (0.23 + ((1.35 * max(dot(_e117, light_2), 0.0)) * _e123)));
    float _e137 = depth;
    Pixel _tmp_return = Pixel(vec4(pow((lit / (vec3(1.0) + lit)), vec3(0.45454547)), 1.0), _e137);
    _fs2p_location0 = _tmp_return.colour;
    gl_FragDepth = _tmp_return.depth;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct S1_Way {
    bool hit;
    float ray;
    float3 gradient;
    float chord;
};

struct S1_Solid {
    bool hit;
    float lo;
    float hi;
    bool inner;
};

struct S4_Span {
    float low;
    float high;
    float3 normal;
    bool hit;
};

struct S2_Hit {
    float3 position;
    float3 normal;
    float3 support_tangent;
    float2 uv;
    float depth;
    bool hit;
    bool grain_hit;
    bool trace_complete;
    float ray_metres;
    int2 grain_cell;
    float2 local_metric;
    float local_footprint;
    float visibility;
    float sun_visibility;
    bool by_graph;
    float graph_weight;
};

struct S3_Origins {
    uint4 pocket;
    uint4 even;
    uint4 odd;
    uint4 fine;
};

struct Chart {
    float4 metric;
    float4 detail;
    uint4 keys;
    float4 grain;
    float4 shape;
    float4 view;
    float4 pigment;
    float4 picture;
    float4 base;
};

struct Pixel {
    float4 colour [[color(0)]];
    float depth [[depth(any)]];
};

struct chart_vertex_in {
    float2 at [[attribute(0)]];
};

vertex Corner chart_vertex(chart_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Corner{float4(at, 0.0f, 1.0f), at};
}

inline __attribute__((always_inline)) uint part(uint word, uint bit) {
    return (word >> bit) & 255u;
}

inline __attribute__((always_inline)) bool finite(float v) {
    return (as_type<uint>(v) & 2147483647u) <= 2139095039u;
}

inline __attribute__((always_inline)) bool finite3(float3 v) {
    return (finite(v.x) && finite(v.y)) && finite(v.z);
}

inline __attribute__((always_inline)) bool macro_look_finite3(float3 v) {
    return finite3(v);
}

inline __attribute__((always_inline)) bool finite2(float2 v) {
    return finite(v.x) && finite(v.y);
}

inline __attribute__((always_inline)) float chart_tolerance(float3 position, float2 chart, float2 mx, float2 my, float jac) {
    float magnitude = max(max(abs(chart.x), abs(chart.y)), max(max(abs(position.x), abs(position.y)), abs(position.z)));
    float uncertainty = 4.0f * 1.1920929e-7f * magnitude * (length(mx) + length(my)) / max(abs(jac), 1e-30f);
    return clamp(0.02f + uncertainty, 0.02f, 0.25f);
}

inline __attribute__((always_inline)) float view_angle_fade(float cosine) {
    return smoothstep(0.2f, 0.6f, cosine);
}

inline __attribute__((always_inline)) float grain_visibility(float minor_radius, float footprint, float view_cosine, uint grain_layout, bool authored_substrate) {
    float pixels = 2.0f * minor_radius / max(footprint, 1e-8f);
    if (grain_layout == 10u) {
        return smoothstep(0.45f, 3.0f, pixels) * smoothstep(0.015f, 0.12f, view_cosine);
    }
    if (authored_substrate && (grain_layout == 2u)) {
        return smoothstep(0.45f, 3.0f, pixels) * smoothstep(0.2f, 0.28f, view_cosine);
    }
    return smoothstep(2.0f, 8.0f, pixels) * view_angle_fade(view_cosine);
}

inline __attribute__((always_inline)) float bounded_height_fade(float footprint_fade, float3 dir, float bound, float2 pitch_inv, float grain_cell, bool dense_authored) {
    if (!(dir.z > select(0.2f, 0.015f, dense_authored))) {
        return 0.0f;
    }
    float fade = footprint_fade * select(view_angle_fade(dir.z), smoothstep(0.015f, 0.12f, dir.z), dense_authored);
    if (!(fade > 0.0f)) {
        return 0.0f;
    }
    float2 travel = abs(dir.xy) * (bound * fade / dir.z);
    float scale = 60.0f / max(60.0f, dot(travel, pitch_inv));
    if (grain_cell > 0.0f) {
        float limit = 8.0f * grain_cell;
        scale = min(scale, limit / max(limit, travel.x + travel.y));
    }
    return fade * scale;
}

inline __attribute__((always_inline)) float dense_height_scale(uint grain_layout, float3 dir, float height_cells, float substrate_cells) {
    if ((grain_layout != 10u) || (height_cells <= 0.0f)) {
        return 1.0f;
    }
    float cap = select(8.0f, 9.0f, substrate_cells > 0.0f) * dir.z / max(abs(dir.x) + abs(dir.y), 1e-8f);
    return clamp((cap - substrate_cells) / height_cells, 0.0f, 1.0f);
}

inline __attribute__((always_inline)) uint mix32(uint x_in) {
    uint x = x_in;
    x = x ^ (x >> 16);
    x = x * 2146121005u;
    x = x ^ (x >> 15);
    x = x * 2221713035u;
    x = x ^ (x >> 16);
    return x;
}

inline __attribute__((always_inline)) float random(uint seed, int2 cell, uint channel) {
    uint h = mix32(((seed ^ mix32(uint(cell.x))) ^ mix32(uint(cell.y) ^ 2839729435u)) ^ mix32(channel));
    return float(h >> 8) * (1.0f / 16777215.0f);
}

inline __attribute__((always_inline)) float2 grain_radii(uint seed, int2 cell, uint grain_layout, float4 grain, float4 shape) {
    float t = random(seed, cell, 3u);
    if (grain_layout >= 4u) {
        t = t * (2.0f - t);
    }
    float ru = 0.5f * mix(grain.y, grain.z, t) / grain.x;
    float aspect_upper = select(1.0f, min(0.25f, 2.0f * shape.x), (grain_layout == 5u) || (grain_layout == 6u));
    return float2(ru, ru * mix(shape.x, aspect_upper, random(seed, cell, 4u)));
}

inline __attribute__((always_inline)) float2 packed_jitter(uint seed, int2 cell, float2 radii, float2 axis) {
    float2 major = radii.x * axis;
    float2 minor = radii.y * float2(-axis.y, axis.x);
    float2 extent = min(float2(0.5f), sqrt(major * major + minor * minor));
    return extent + (float2(1.0f) - 2.0f * extent) * float2(random(seed, cell, 1u), random(seed, cell, 2u));
}

inline __attribute__((always_inline)) bool macro_look_finite(float v) {
    return finite(v);
}

inline __attribute__((always_inline)) float height_texel(texture2d<float> height_tex, int2 cell, int2 wide, float bound, float encoding) {
    int2 p = (cell + wide * 64) % wide;
    float2 sample_rg = height_tex.read(uint2(p)).xy;
    if (encoding < 0.5f) {
        return (sample_rg.x * 2.0f - 1.0f) * bound;
    }
    float2 bytes = floor(sample_rg * 255.0f + 0.5f);
    float code = bytes.x * 256.0f + bytes.y - 32768.0f;
    return clamp(code, -32767.0f, 32767.0f) * (bound / 32767.0f);
}

inline __attribute__((always_inline)) float anchor_height(texture2d<float> height_tex, float2 uv, int2 wide, float bound_in, sampler height_sampler) {
    float bound = bound_in;
    float encoding = select(1.0f, 0.0f, bound < 0.0f);
    bound = abs(bound);
    float2 lattice = uv * float2(float2(wide));
    if ((!finite2(lattice)) || (max(abs(lattice.x), abs(lattice.y)) >= 1048576.0f)) {
        return -1000000.0f;
    }
    if (encoding < 0.5f) {
        float height = (height_tex.sample(height_sampler, fract(uv), level(0.0f)).x * 2.0f - 1.0f) * bound;
        return select(-1000000.0f, height, macro_look_finite(height));
    }
    float2 p = fract(uv) * float2(float2(wide)) - 0.5f;
    float2 base = floor(p);
    float2 f = p - base;
    int2 cell = int2(int2(base));
    float h00 = height_texel(height_tex, cell, wide, bound, encoding);
    float h10 = height_texel(height_tex, cell + int2(1, 0), wide, bound, encoding);
    float h01 = height_texel(height_tex, cell + int2(0, 1), wide, bound, encoding);
    float h11 = height_texel(height_tex, cell + int2(1, 1), wide, bound, encoding);
    float height = clamp(mix(mix(h00, h10, f.x), mix(h01, h11, f.x), f.y), -bound, bound);
    return select(-1000000.0f, height, macro_look_finite(height));
}

inline __attribute__((always_inline)) float3 site_normal(texture2d<float> support_tex, sampler support_sampler, float2 normal_options, float2 uv, float h) {
    float3 n = support_tex.sample(support_sampler, uv, level(0.0f)).xyz * 2.0f - 1.0f;
    if (normal_options.y > 0.5f) {
        n.z = sqrt(max(0.0f, 1.0f - dot(n.xy, n.xy)));
    }
    n = float3(n.xy * normal_options.x, n.z);
    if ((dot(n.xy, n.xy) < 3.2e-5f) || (n.z <= 0.0f)) {
        return float3(0.0f, 0.0f, 1.0f);
    }
    n = normalize(n);
    float sine = min(length(n.xy), min(0.8f, 0.2f / max(h, 1e-6f)));
    return float3(normalize(n.xy) * sine, sqrt(max(0.0f, 1.0f - sine * sine)));
}

inline __attribute__((always_inline)) float2 site_scale(float3 axis, float radius, float h, uint layout_id) {
    float sine = length(axis.xy);
    float2 ellipse = float2(max(radius, length(float2(radius * axis.z, h * sine))), length(float2(radius * sine, h * axis.z)));
    float2 prism_var = float2(radius + h * sine, radius * sine + h * axis.z);
    return min(float2(1.0f), float2(radius, h) / max(select(ellipse, prism_var, (layout_id == 8u) || (layout_id == 9u)), float2(1e-8f)));
}

inline __attribute__((always_inline)) float3 site_rotate(float3 p, float3 axis, float sign_) {
    float3 k = float3(-axis.y, axis.x, 0.0f) * sign_;
    return p + cross(k, p) + cross(k, cross(k, p)) / (1.0f + axis.z);
}

inline __attribute__((always_inline)) S1_Way past() {
    return S1_Way{false, 0.0f, float3(0.0f), 0.0f};
}

inline __attribute__((always_inline)) float3 facet_normal(uint plane) {
    if (plane == 0u) {
        return float3(0.8f, 0.0f, 0.6f);
    }
    if (plane == 1u) {
        return float3(-0.8f, 0.0f, 0.6f);
    }
    if (plane == 2u) {
        return float3(0.0f, 0.8f, 0.6f);
    }
    if (plane == 3u) {
        return float3(0.0f, -0.8f, 0.6f);
    }
    return float3(0.0f, 0.0f, 1.0f);
}

inline __attribute__((always_inline)) S1_Way faceted_exit(float3 q, float3 d, uint seed, int2 cell) {
    float a = dot(d, d);
    float b = dot(q, d);
    float c = dot(q, q) - 1.0f;
    float disc = b * b - a * c;
    if (((((!macro_look_finite(a)) || (!macro_look_finite(b))) || (!macro_look_finite(disc))) || (a <= 0.0f)) || (disc < 0.0f)) {
        return past();
    }
    float root = sqrt(disc);
    float lo = ((-b) - root) / a;
    float hi = ((-b) + root) / a;
    if ((!macro_look_finite(lo)) || (!macro_look_finite(hi))) {
        return past();
    }
    bool facet = false;
    float3 g = float3(0.0f);
    for (int plane = 0, plane_end1 = 5; plane < plane_end1; plane++) {
        float3 normal = facet_normal(uint(plane));
        float offset = select(0.68f + 0.24f * random(seed, cell, 7u + uint(plane)), 0.72f + 0.24f * random(seed, cell, 11u), plane == 4);
        float distance_ = offset - dot(normal, q);
        float speed = dot(normal, d);
        if ((!macro_look_finite(distance_)) || (!macro_look_finite(speed))) {
            return past();
        }
        if (abs(speed) <= 1e-8f) {
            if (distance_ < 0.0f) {
                return past();
            }
        } else {
            float t = distance_ / speed;
            if (!macro_look_finite(t)) {
                return past();
            }
            if ((speed > 0.0f) && (t < hi)) {
                hi = t;
                g = normal;
                facet = true;
            } else if (speed < 0.0f) {
                lo = max(lo, t);
            }
        }
        if (lo > hi) {
            return past();
        }
    }
    float3 l = q + d * hi;
    if (((!macro_look_finite3(l)) || (l.z < 0.0f)) || (hi < 0.0f)) {
        return past();
    }
    float upper_lo = select(lo, max(lo, (-q.z) / d.z), d.z > 0.0f);
    return S1_Way{true, hi, select(l, g, facet), max(0.0f, hi - upper_lo) * sqrt(a)};
}

inline __attribute__((always_inline)) S1_Solid without_pore(float3 q, float3 d, float from, float to, bool last) {
    S1_Solid whole = S1_Solid{true, from, to, false};
    S1_Solid none = S1_Solid{false, from, to, false};
    if (((!macro_look_finite(from)) || (!macro_look_finite(to))) || (!(to > from))) {
        return none;
    }
    float a = dot(d.xy, d.xy);
    float b = dot(q.xy, d.xy);
    float c = dot(q.xy, q.xy) - 0.45f * 0.45f;
    if (((!macro_look_finite(a)) || (!macro_look_finite(b))) || (!macro_look_finite(c))) {
        return none;
    }
    if (a == 0.0f) {
        return S1_Solid{c >= 0.0f, from, to, false};
    }
    float disc = b * b - a * c;
    if (!macro_look_finite(disc)) {
        return none;
    }
    if (disc <= 0.0f) {
        return whole;
    }
    float root = sqrt(disc);
    float qr = (-b) - select(root, -root, b < 0.0f);
    float h0 = qr / a;
    float h1 = select(c / qr, ((-b) + root) / a, qr == 0.0f);
)"
R"(    if ((!macro_look_finite(h0)) || (!macro_look_finite(h1))) {
        return none;
    }
    float hole_lo = min(h0, h1);
    float hole_hi = max(h0, h1);
    if ((hole_hi <= from) || (hole_lo >= to)) {
        return whole;
    }
    bool left = hole_lo > from;
    bool right = hole_hi < to;
    if (last && right) {
        return S1_Solid{true, hole_hi, to, false};
    }
    if (left) {
        return S1_Solid{true, from, hole_lo, true};
    }
    if (right) {
        return S1_Solid{true, hole_hi, to, false};
    }
    return none;
}

inline __attribute__((always_inline)) S1_Way pore_exit(float3 q, float3 d) {
    float a = dot(d, d);
    float b = dot(q, d);
    float c = dot(q, q) - 1.0f;
    float disc = b * b - a * c;
    if (((((!macro_look_finite(a)) || (!macro_look_finite(b))) || (!macro_look_finite(disc))) || (a <= 0.0f)) || (disc <= 0.0f)) {
        return past();
    }
    float root = sqrt(disc);
    float lo = max(0.0f, ((-b) - root) / a);
    float hi = ((-b) + root) / a;
    if (d.z > 1e-8f) {
        lo = max(lo, (-q.z) / d.z);
    } else if (d.z < (-1e-8f)) {
        hi = min(hi, (-q.z) / d.z);
    } else if (q.z <= 0.0f) {
        return past();
    }
    S1_Solid left = without_pore(q, d, lo, hi, true);
    if (!left.hit) {
        return past();
    }
    float3 l = q + d * left.hi;
    if ((!macro_look_finite3(l)) || (l.z < 0.0f)) {
        return past();
    }
    return S1_Way{true, left.hi, select(l, float3(-l.xy, 0.0f), left.inner), (left.hi - left.lo) * sqrt(a)};
}

inline __attribute__((always_inline)) S4_Span cut(float3 q, float3 d, float3 normal, float offset, S4_Span span) {
    S4_Span next = span;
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

inline __attribute__((always_inline)) S4_Span chosen(S4_Span best, S4_Span next, bool last) {
    if (next.hit && ((!best.hit) || select(next.low < best.low, next.high > best.high, last))) {
        return next;
    }
    return best;
}

inline __attribute__((always_inline)) S4_Span prism(float3 q, float3 d, float2 origin, float2 axis, float start, float end, float width, S4_Span span) {
    float3 a = float3(axis, 0.0f);
    float3 b = float3(-axis.y, axis.x, 0.0f);
    float3 p = q - float3(origin, 0.0f);
    return cut(p, d, -b, width, cut(p, d, b, width, cut(p, d, -a, -start, cut(p, d, a, end, span))));
}

inline __attribute__((always_inline)) S4_Span crystal_hit(int kind, float3 q, float3 d, float from, float to, float arm_length, float branch_length, bool last) {
    S4_Span slab = S4_Span{from, to, float3(0.0f), false};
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
    S4_Span best = slab;
    best.hit = false;
    S4_Span middle = slab;
    for (int i = 0, i_end2 = 6; i < i_end2; i++) {
        middle = cut(q, d, float3(arm(i), 0.0f), select(0.2f, 0.8f, kind == 8), middle);
    }
    best = chosen(best, middle, last);
    if (kind == 9) {
        for (int i = 0, i_end3 = 18; i < i_end3; i++) {
            float2 a = arm(i / 3);
            S4_Span next = slab;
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

inline __attribute__((always_inline)) S4_Span snow_hit(uint grain_layout, float3 q, float3 d, float from, float to, uint seed, int2 cell, bool last) {
    return crystal_hit(int(grain_layout), q, d, from, to, 0.82f + 0.1f * random(seed, cell, 12u), 0.24f + 0.12f * random(seed, cell, 13u), last);
}

inline __attribute__((always_inline)) float grain_edge_weight(float chord, float minor_radius, float footprint) {
    float width = sqrt(min(1.0f, 2.0f * max(footprint, 1e-8f) / max(minor_radius, 1e-8f)));
    return smoothstep(0.0f, width, chord);
}

inline __attribute__((always_inline)) S1_Way micro_shadow_entry(float3 q, float3 d, float limit, uint seed, int2 cell, uint grain_layout) {
    if (((!macro_look_finite(limit)) || (limit <= 0.002f)) || (!macro_look_finite(d.z))) {
        return past();
    }
    if ((grain_layout == 8u) || (grain_layout == 9u)) {
        S4_Span hit = snow_hit(grain_layout, q, d, 0.002f, limit, seed, cell, false);
        if (!hit.hit) {
            return past();
        }
        return S1_Way{true, hit.low, float3(0.0f), (hit.high - hit.low) * length(d)};
    }
    float a = dot(d, d);
    float b = dot(q, d);
    float c = dot(q, q) - 1.0f;
    float disc = b * b - a * c;
    if (((((!macro_look_finite(a)) || (!macro_look_finite(b))) || (!macro_look_finite(disc))) || (a <= 0.0f)) || (disc <= 0.0f)) {
        return past();
    }
    float root = sqrt(disc);
    float lo = max(0.002f, ((-b) - root) / a);
    float hi = min(limit, ((-b) + root) / a);
    if (d.z > 1e-8f) {
        lo = max(lo, (-q.z) / d.z);
    } else if (d.z < (-1e-8f)) {
        hi = min(hi, (-q.z) / d.z);
    } else if (q.z <= 0.0f) {
        return past();
    }
    if (((!macro_look_finite(lo)) || (!macro_look_finite(hi))) || (lo >= hi)) {
        return past();
    }
    if (((grain_layout == 3u) || (grain_layout == 4u)) || (grain_layout == 10u)) {
        for (int plane = 0, plane_end4 = 5; plane < plane_end4; plane++) {
            float3 normal = facet_normal(uint(plane));
            float offset = select(0.68f + 0.24f * random(seed, cell, 7u + uint(plane)), 0.72f + 0.24f * random(seed, cell, 11u), plane == 4);
            float distance_ = offset - dot(normal, q);
            float speed = dot(normal, d);
            if ((!macro_look_finite(distance_)) || (!macro_look_finite(speed))) {
                return past();
            }
            if (abs(speed) <= 1e-8f) {
                if (distance_ < 0.0f) {
                    return past();
                }
            } else {
                float t = distance_ / speed;
                if (!macro_look_finite(t)) {
                    return past();
                }
                if (speed > 0.0f) {
                    hi = min(hi, t);
                } else {
                    lo = max(lo, t);
                }
            }
            if (lo >= hi) {
                return past();
            }
        }
    }
    if (grain_layout == 7u) {
        S1_Solid left = without_pore(q, d, lo, hi, false);
        if (!left.hit) {
            return past();
        }
        lo = left.lo;
        hi = left.hi;
    }
    return S1_Way{true, lo, float3(0.0f), (hi - lo) * sqrt(a)};
}

inline __attribute__((always_inline)) float micro_sun_visibility(float2 frac, int2 origin_in, float3 dir, float ray_cells, bool grain_hit, int2 own_cell, float3 light_in, float strength, float fp, float ceiling, float h_scale, texture2d<float> support_tex, sampler support_sampler, float2 normal_options, uint4 keys_in, float4 grain, float4 shape, float4 metric, bool on_height, texture2d<float> height_tex, sampler height_sampler, int2 height_size, float height_fade, float total) {
    int2 origin = origin_in;
    float3 light = light_in;
    uint4 keys = keys_in;
    keys.w = part(keys.w, 0u);
    if ((strength <= 0.0f) || (!macro_look_finite3(light))) {
        return 1.0f;
    }
    float light_len = length(light);
    if ((!macro_look_finite(light_len)) || (light_len <= 1e-6f)) {
        return 1.0f;
    }
    light = light / light_len;
    float angle = smoothstep(0.12f, 0.25f, light.z);
    if (angle <= 0.0f) {
        return 1.0f;
    }
    float3 start = float3(frac, 0.0f) + dir * ray_cells;
    if ((!macro_look_finite3(start)) || (max(abs(start.x), abs(start.y)) > 64.0f)) {
        return 1.0f;
    }
    float limit = min(3.0f, (ceiling - start.z) / light.z);
    if ((!macro_look_finite(limit)) || (limit <= 0.002f)) {
        return 1.0f;
    }
    float2 shift = floor(start.xy);
    origin = origin + int2(int2(shift));
    start = float3(start.xy - shift, start.z);
    float2 travel = light.xy * limit;
    float inverse_travel = 1.0f / max(dot(travel, travel), 1e-20f);
    float radius = select(0.5f, 1.0f, keys.w == 10u);
    int2 lo = int2(int2(floor(min(start.xy, start.xy + travel) - radius)));
    int2 hi = int2(int2(floor(max(start.xy, start.xy + travel) + radius)));
    int2 span = hi - lo + int2(1);
    if (span.x * span.y > select(32, 64, keys.w == 10u)) {
        return 1.0f;
    }
    float occlusion = float(0.0f);
    for (int y = lo.y, y_end5 = (hi.y + 1); y < y_end5; y++) {
        for (int x = lo.x, x_end6 = (hi.x + 1); x < x_end6; x++) {
            int2 c = origin + int2(x, y);
            if ((grain_hit && (c.x == own_cell.x)) && (c.y == own_cell.y)) {
                continue;
            }
            if ((shape.y < 1.0f) && (random(keys.x, c, 0u) >= shape.y)) {
                continue;
            }
            float2 jitter = float2(0.35f) + 0.3f * float2(random(keys.x, c, 1u), random(keys.x, c, 2u));
            float height_scale = float(1.0f);
            float2 axis = float2(1.0f, 0.0f);
            if (keys.w >= 2u) {
                jitter = float2(0.08f) + 0.84f * float2(random(keys.x, c, 1u), random(keys.x, c, 2u));
                height_scale = 0.55f + 0.45f * random(keys.x, c, 5u);
                if (keys.w == 5u) {
                    axis = float2(1.0f, 0.0f);
                } else if (keys.w == 6u) {
                    axis = float2(0.0f, 1.0f);
                } else {
                    float rotation = 6.2831855f * random(keys.x, c, 6u);
                    axis = float2(cos(rotation), sin(rotation));
                }
            }
            float2 both = grain_radii(keys.x, c, keys.w, grain, shape);
            float ru = both.x;
            float rv = both.y;
            if ((ru <= 1e-6f) || (rv <= 1e-6f)) {
                continue;
            }
            float visible_radius = rv * select(select(1.0f, 0.075f, keys.w == 9u), 0.275f, keys.w == 7u);
            float grain_fade = grain_visibility(visible_radius, fp, dir.z, keys.w, shape.w < 0.0f);
            if (grain_fade <= 0.0f) {
                continue;
            }
            if ((keys.w >= 4u) && (keys.w < 10u)) {
                jitter = packed_jitter(keys.x, c, both, axis);
            }
            float2 light_centre = float2(float(x), float(y)) + jitter - start.xy;
)"
R"(            float2 light_separation = light_centre - travel * clamp(dot(light_centre, travel) * inverse_travel, 0.0f, 1.0f);
            if (on_height && (dot(light_separation, light_separation) > ru * ru * 1.00001f)) {
                continue;
            }
            float z = float(0.0f);
            float h = grain.w / grain.x * grain_fade * height_scale * h_scale;
            if (on_height && (height_fade > 0.0f)) {
                float2 centre_uv = (float2(float2(c)) + jitter) * grain.x / metric.xy;
                float height = anchor_height(height_tex, centre_uv, height_size, shape.w, height_sampler);
                if (height == (-1000000.0f)) {
                    return 1.0f;
                }
                z = clamp(height * height_fade / grain.x, -total, total);
            }
            if (on_height) {
                h = min(h, total - z);
            }
            if ((h <= 1e-6f) || (z + h <= start.z)) {
                continue;
            }
            float2 offset = start.xy - float2(float(x), float(y)) - jitter;
            float2 perp = float2(-axis.y, axis.x);
            float3 support = site_normal(support_tex, support_sampler, normal_options, (float2(float2(c)) + jitter) * grain.x / metric.xy, h);
            float2 size_scale = site_scale(support, max(ru, rv), h, keys.w);
            float3 radii = float3(ru, rv, h);
            float3 local = site_rotate(float3(offset / size_scale.x, (start.z - z) / size_scale.y), support, -1.0f);
            float3 travel_dir = site_rotate(float3(light.xy / size_scale.x, light.z / size_scale.y), support, -1.0f);
            float3 q = float3(dot(local.xy, axis), dot(local.xy, perp), local.z) / radii;
            float3 d = float3(dot(travel_dir.xy, axis), dot(travel_dir.xy, perp), travel_dir.z) / radii;
            S1_Way way = micro_shadow_entry(q, d, limit, keys.x, c, keys.w);
            if (way.hit) {
                float weight = grain_fade * grain_edge_weight(way.chord, visible_radius, fp) * (1.0f - smoothstep(2.5f, 3.0f, way.ray));
                occlusion = max(occlusion, weight);
            }
        }
    }
    return 1.0f - strength * angle * occlusion;
}

inline __attribute__((always_inline)) S2_Hit trace_grains(float3 position, float3 normal, float2 uv, float3 dx, float3 dy, float2 ux, float2 uy, float3 eye, bool front, float base_depth, float4x4 view_proj, float4 metric, uint4 keys_in, float4 grain, float4 shape, float4 view, float3 sun_direction, float shadow_strength, texture2d<float> support_tex, sampler support_sampler, float2 normal_options, bool on_height, texture2d<float> height_tex, sampler height_sampler, S2_Hit substrate, float height_range) {
    uint4 keys = keys_in;
    keys.w = part(keys.w, 0u);
    if (on_height && (!substrate.trace_complete)) {
        return substrate;
    }
    S2_Hit result = substrate;
    result = substrate;
    if ((((((((!front) || (!macro_look_finite3(position))) || (!macro_look_finite3(normal))) || (!macro_look_finite3(dx))) || (!macro_look_finite3(dy))) || (!finite2(uv))) || (!finite2(ux))) || (!finite2(uy))) {
        return result;
    }
    float2 mx = ux * metric.xy;
    float2 my = uy * metric.xy;
    float jac = mx.x * my.y - mx.y * my.x;
    float denom = max(length(mx) * length(my), 1e-30f);
    if (abs(jac) < denom * 0.0001f) {
        return result;
    }
    float3 U = (dx * my.y - dy * mx.y) / jac;
    float3 V = (dy * mx.x - dx * my.x) / jac;
    float tolerance = chart_tolerance(position, uv * metric.xy, mx, my, jac);
    if (((((!macro_look_finite3(U)) || (!macro_look_finite3(V))) || (abs(dot(U, U) - 1.0f) > tolerance)) || (abs(dot(V, V) - 1.0f) > tolerance)) || (abs(dot(U, V)) > tolerance)) {
        return result;
    }
    U = normalize(U);
    V = normalize(V - U * dot(U, V));
    float3 N = normalize(cross(U, V));
    if (dot(N, normal) < 0.0f) {
        N = -N;
    }
    if (dot(N, normal) < 0.995f) {
        return result;
    }
    float3 toward = eye - position;
    float max_ray = float(1000000.0f);
    if (on_height) {
        max_ray = 1000000.0f / grain.x;
    }
    if (view.w > 0.5f) {
        toward = view.xyz;
    } else {
        float distance_ = length(toward);
        if ((distance_ <= 0.0f) || (distance_ > 1e20f)) {
            return result;
        }
        toward = toward / distance_;
        max_ray = distance_ / grain.x;
    }
    float3 dir = float3(dot(toward, U), dot(toward, V), dot(toward, N));
    if ((!macro_look_finite3(dir)) || (dir.z <= select(0.2f, 0.015f, keys.w == 10u))) {
        return result;
    }
    float2 lattice = uv * metric.xy / grain.x;
    if ((!finite2(lattice)) || (max(abs(lattice.x), abs(lattice.y)) >= 1048576.0f)) {
        return result;
    }
    float fp = max(max(length(mx), length(my)) / grain.x, max(abs(lattice.x), abs(lattice.y)) * 2.3841858e-7f);
    fp = max(fp, 1e-8f);
    float transverse = grain.z * select(select(select(1.0f, 0.075f, keys.w == 9u), 0.275f, keys.w == 7u), min(0.25f, 2.0f * shape.x), (keys.w == 5u) || (keys.w == 6u));
    float fade = grain_visibility(0.5f * transverse / grain.x, fp, dir.z, keys.w, shape.w < 0.0f);
    float base_h = grain.w / grain.x * fade;
    if (base_h <= 1e-6f) {
        return result;
    }
    float2 floored = floor(lattice);
    float2 frac = lattice - floored;
    int2 origin = int2(int2(floored));
    float best = result.ray_metres / grain.x;
    bool found = false;
    int2 lo = int2(-1);
    int2 hi = int2(1);
    bool varied = keys.w >= 2u;
    bool swept = varied || (dir.z < 0.6f);
    float substrate_envelope = float(0.0f);
    float total = float(0.0f);
    int2 height_size = int2(0);
    float height_fade = float(0.0f);
    if (on_height) {
        total = abs(shape.w) / grain.x;
        height_size = int2(int(height_tex.get_width()), int(height_tex.get_height()));
        if ((((height_size.x < 2) || (height_size.y < 2)) || (height_size.x > 512)) || (height_size.y > 512)) {
            return result;
        }
        float2 height_lattice = uv * float2(float2(height_size));
        if ((!finite2(height_lattice)) || (max(abs(height_lattice.x), abs(height_lattice.y)) >= 1048576.0f)) {
            return result;
        }
        float2 pitch_inv = float2(float2(height_size)) / metric.xy;
        float chart_fp = max(max(length(mx), length(my)), max(abs(uv.x * metric.x), abs(uv.y * metric.y)) * 2.3841858e-7f);
        height_fade = bounded_height_fade(1.0f - smoothstep(0.25f, 1.0f, chart_fp * max(pitch_inv.x, pitch_inv.y)), dir, abs(shape.w), pitch_inv, grain.x, (keys.w == 10u) && (shape.w < 0.0f));
        substrate_envelope = total * height_fade;
        swept = true;
    }
    float h_scale = dense_height_scale(keys.w, dir, base_h, substrate_envelope);
    base_h *= h_scale;
    if (base_h <= 1e-6f) {
        return result;
    }
    float reachable = base_h;
    if (on_height) {
        reachable = min(total, substrate_envelope * select(1.0f, (-1.0f) - height_range, height_range < 0.0f) + base_h);
    }
    if (swept) {
        float limit = min(max_ray, reachable / dir.z);
        float2 travel = dir.xy * limit;
        if ((!finite2(travel)) || (max(abs(travel.x), abs(travel.y)) > 64.0f)) {
            return result;
        }
        float radius = select(0.5f, 1.0f, keys.w == 10u);
        lo = int2(int2(floor(min(frac, frac + travel) - radius)));
        hi = int2(int2(floor(max(frac, frac + travel) + radius)));
        int2 span = hi - lo + int2(1);
        if (span.x * span.y > 64) {
            return result;
        }
    }
    float2 projected_ray = dir.xy * min(max_ray, reachable / dir.z);
    float inverse_length = 1.0f / max(dot(projected_ray, projected_ray), 1e-20f);
    float3 best_n = float3(0.0f, 0.0f, 1.0f);
    int2 best_cell = int2(0);
    float2 best_local = float2(0.0f);
    float best_footprint = float(0.0f);
    float best_visibility = float(0.0f);
    for (int y = lo.y, y_end7 = (hi.y + 1); y < y_end7; y++) {
        for (int x = lo.x, x_end8 = (hi.x + 1); x < x_end8; x++) {
            int2 c = origin + int2(x, y);
            if ((shape.y < 1.0f) && (random(keys.x, c, 0u) >= shape.y)) {
                continue;
            }
            float2 jitter = float2(0.35f) + 0.3f * float2(random(keys.x, c, 1u), random(keys.x, c, 2u));
            float height_scale = float(1.0f);
            float2 axis = float2(1.0f, 0.0f);
            if (varied) {
                jitter = float2(0.08f) + 0.84f * float2(random(keys.x, c, 1u), random(keys.x, c, 2u));
                height_scale = 0.55f + 0.45f * random(keys.x, c, 5u);
                if (keys.w == 5u) {
                    axis = float2(1.0f, 0.0f);
                } else if (keys.w == 6u) {
                    axis = float2(0.0f, 1.0f);
                } else {
                    float angle = 6.2831855f * random(keys.x, c, 6u);
                    axis = float2(cos(angle), sin(angle));
                }
            }
            float2 both = grain_radii(keys.x, c, keys.w, grain, shape);
            float ru = both.x;
            float rv = both.y;
            if ((ru <= 1e-6f) || (rv <= 1e-6f)) {
                continue;
            }
            float visible_radius = rv * select(select(1.0f, 0.075f, keys.w == 9u), 0.275f, keys.w == 7u);
            float grain_fade = grain_visibility(visible_radius, fp, dir.z, keys.w, shape.w < 0.0f);
            if (grain_fade <= 0.0f) {
                continue;
            }
            if ((keys.w >= 4u) && (keys.w < 10u)) {
                jitter = packed_jitter(keys.x, c, both, axis);
            }
            float2 centre = float2(float(x), float(y)) + jitter - frac;
            float2 nearest = projected_ray * clamp(dot(centre, projected_ray) * inverse_length, 0.0f, 1.0f);
            float2 separation = centre - nearest;
            if (on_height && (dot(separation, separation) > ru * ru * 1.00001f)) {
                continue;
            }
            float z = float(0.0f);
            float h = grain.w / grain.x * grain_fade * height_scale * h_scale;
            if (on_height && (height_fade > 0.0f)) {
                float2 centre_uv = (float2(float2(c)) + jitter) * grain.x / metric.xy;
                float height = anchor_height(height_tex, centre_uv, height_size, shape.w, height_sampler);
                if (height == (-1000000.0f)) {
                    return result;
                }
                z = clamp(height * height_fade / grain.x, -total, total);
            }
            if (on_height) {
                h = min(h, total - z);
            }
            if ((h <= 1e-6f) || (z + h <= 0.0f)) {
                continue;
            }
            float3 support = site_normal(support_tex, support_sampler, normal_options, (float2(float2(c)) + jitter) * grain.x / metric.xy, h);
            float2 size_scale = site_scale(support, max(ru, rv), h, keys.w);
            float3 radii = float3(ru, rv, h);
            float below = max(ru, rv) * length(support.xy) * size_scale.y;
            float origin_ray = (z - below) / dir.z;
            if (origin_ray >= max_ray) {
                continue;
            }
            float3 local = site_rotate(float3((dir.xy * origin_ray - centre) / size_scale.x, (-below) / size_scale.y), support, -1.0f);
            float3 travel_dir = site_rotate(float3(dir.xy / size_scale.x, dir.z / size_scale.y), support, -1.0f);
            float2 perp = float2(-axis.y, axis.x);
            float3 q = float3(dot(local.xy, axis), dot(local.xy, perp), local.z) / radii;
            float3 d = float3(dot(travel_dir.xy, axis), dot(travel_dir.xy, perp), travel_dir.z) / radii;
            float local_t = float(0.0f);
            float chord = float(0.0f);
            float3 gradient = float3(0.0f);
            if (((keys.w == 3u) || (keys.w == 4u)) || (keys.w == 10u)) {
                S1_Way way = faceted_exit(q, d, keys.x, c);
                if (!way.hit) {
                    continue;
                }
                local_t = way.ray;
)"
R"(                gradient = way.gradient;
                chord = way.chord;
            } else if (keys.w == 7u) {
                S1_Way way = pore_exit(q, d);
                if (!way.hit) {
                    continue;
                }
                local_t = way.ray;
                gradient = way.gradient;
                chord = way.chord;
            } else if ((keys.w == 8u) || (keys.w == 9u)) {
                S4_Span hit = snow_hit(keys.w, q, d, 0.0f, 1e20f, keys.x, c, true);
                if (!hit.hit) {
                    continue;
                }
                local_t = hit.high;
                gradient = hit.normal;
                chord = (hit.high - hit.low) * length(d);
            } else {
                float a = dot(d, d);
                float b = dot(q, d);
                float c0 = dot(q, q) - 1.0f;
                float disc = b * b - a * c0;
                if ((disc < 0.0f) || (a <= 0.0f)) {
                    continue;
                }
                float root = sqrt(disc);
                local_t = ((-b) + root) / a;
                chord = max(0.0f, local_t - max(0.0f, ((-b) - root) / a)) * sqrt(a);
            }
            float t = origin_ray + local_t;
            if (!((t > best) && (t < max_ray))) {
                continue;
            }
            if (on_height && (t * dir.z > total * 1.000001f)) {
                continue;
            }
            float3 l = q + d * local_t;
            float3 n = normalize(select(l, gradient, (((((keys.w == 3u) || (keys.w == 4u)) || (keys.w == 10u)) || (keys.w == 7u)) || (keys.w == 8u)) || (keys.w == 9u)) / radii);
            if (varied) {
                n = normalize(float3(axis.x * n.x - axis.y * n.y, axis.y * n.x + axis.x * n.y, n.z));
            }
            if (l.z < 0.0f) {
                continue;
            }
            n = site_rotate(n, support, 1.0f);
            n = float3(n.xy / size_scale.x, n.z / size_scale.y);
            n = normalize(n);
            if ((!macro_look_finite3(n)) || (n.z < 0.0f)) {
                continue;
            }
            float visibility = grain_fade * grain_edge_weight(chord, visible_radius, fp);
            if (visibility <= 0.0f) {
                continue;
            }
            found = true;
            best = t;
            best_visibility = visibility;
            best_n = normalize(mix(float3(0.0f, 0.0f, 1.0f), n, visibility));
            result.support_tangent = support;
            best_cell = c;
            best_local = l.xy * radii.xy * grain.x;
            best_footprint = fp * grain.x / max(0.05f, dot(n, dir));
        }
    }
    if (found) {
        float3 offset = toward * (best * grain.x);
        float3 hit_position = position + offset;
        float4 clip = view_proj * float4(hit_position, 1.0f);
        if (((!macro_look_finite3(clip.xyz)) || (!macro_look_finite(clip.w))) || (!(clip.w > 0.0f))) {
            return result;
        }
        float depth = clip.z / clip.w;
        if (shape.z < 0.5f) {
            depth = depth * 0.5f + 0.5f;
        }
        if (!((depth >= 0.0f) && (depth <= base_depth))) {
            return result;
        }
        result.position = hit_position;
        result.normal = normalize(U * best_n.x + V * best_n.y + N * best_n.z);
        result.uv = uv + float2(dot(offset, U), dot(offset, V)) / metric.xy;
        result.depth = depth;
        result.hit = true;
        result.grain_hit = true;
        result.ray_metres = best * grain.x;
        result.grain_cell = best_cell;
        result.local_metric = best_local;
        result.local_footprint = best_footprint;
        result.visibility = best_visibility;
    }
    if (shadow_strength > 0.0f) {
        float3 light = float3(dot(sun_direction, U), dot(sun_direction, V), dot(sun_direction, N));
        result.sun_visibility = micro_sun_visibility(frac, origin, dir, result.ray_metres / grain.x, result.grain_hit, result.grain_cell, light, shadow_strength, fp, reachable, h_scale, support_tex, support_sampler, normal_options, keys, grain, shape, metric, on_height, height_tex, height_sampler, height_size, height_fade, total);
    }
    return result;
}

inline __attribute__((always_inline)) S2_Hit missed(float3 position, float3 normal, float2 uv, float depth) {
    return S2_Hit{position, normal, float3(0.0f), uv, depth, false, false, true, 0.0f, int2(0), float2(0.0f), 0.0f, 0.0f, 1.0f, false, 0.0f};
}

inline __attribute__((always_inline)) float2 fraction(uint4 origin) {
    return float2(float(origin.z), float(origin.w)) * 2.3283064e-10f;
}

inline __attribute__((always_inline)) float hash(uint seed, int2 cell, uint channel) {
    uint h = mix32(((seed ^ mix32(uint(cell.x))) ^ mix32(uint(cell.y) ^ 2839729435u)) ^ mix32(channel));
    return float(h >> 8) * (2.0f / 16777215.0f) - 1.0f;
}

inline __attribute__((always_inline)) float noise(uint seed, int2 cell, float2 f, uint ch) {
    return mix(mix(hash(seed, cell, ch), hash(seed, cell + int2(1, 0), ch), f.x), mix(hash(seed, cell + int2(0, 1), ch), hash(seed, cell + int2(1, 1), ch), f.x), f.y);
}

inline __attribute__((always_inline)) int2 shifted(uint4 origin, int2 cell) {
    return int2(int(origin.x + uint(cell.x)), int(origin.y + uint(cell.y)));
}

inline __attribute__((always_inline)) uint4 finer(uint4 origin, uint i) {
    if (i == 0u) {
        return origin;
    }
    return uint4((origin.x << i) + (origin.z >> (32u - i)), (origin.y << i) + (origin.w >> (32u - i)), origin.z << i, origin.w << i);
}

inline __attribute__((always_inline)) float sediment_band(int2 cell, float2 f, uint seed, uint band, float ratio, float field, float pocket, bool dark) {
    if (band < 2u) {
        return 0.18f * field;
    }
    float2 d = f - 0.5f - 0.29f * float2(hash(seed, cell, 6u), hash(seed, cell, 7u));
    float radius = 0.035f + 0.076f * (1.0f + hash(seed, cell, 8u));
    float slope = 0.55f * hash(seed, cell, 9u);
    float2 axis = abs(float2(d.x + slope * d.y, (d.y - 0.38f * slope * d.x) * 1.45f));
    float distance_ = max(axis.x, axis.y) + 0.28f * min(axis.x, axis.y);
    float edge = max(0.022f, ratio * 0.75f);
    float fleck = 1.0f - smoothstep(radius - edge, radius + edge, distance_);
    float filtered = 1.0f - smoothstep(0.08f, 0.33f, ratio);
    float occupied = select(0.0f, 1.0f, hash(seed, cell, 10u) < pocket);
    float pigment = select(0.33f, -0.9f, dark) * (fleck - 0.045f) * occupied * filtered * (1.3f + 0.7f * field);
    return 0.23f * field + pigment * 2.8f;
}

inline __attribute__((always_inline)) float3 refine_albedo_from(S3_Origins from, float3 base, float2 uv, float2 du, float2 dv, float4 metric, float4 detail, uint4 keys) {
    if ((((((((((!macro_look_finite3(base)) || (!finite2(uv))) || (!finite2(du))) || (!finite2(dv))) || (min(base.x, min(base.y, base.z)) < 0.0f)) || (max(base.x, max(base.y, base.z)) > 1.0f)) || (detail.x <= 0.0f)) || (detail.w <= 0.0f)) || (keys.y == 0u)) || (part(keys.z, 0u) == 0u)) {
        return base;
    }
    float2 p = uv * metric.xy;
    float footprint = max(length(du * metric.xy), length(dv * metric.xy));
    footprint = max(footprint, max(abs(p.x), abs(p.y)) * 2.3841858e-7f);
    uint bands = part(keys.y, 0u);
    uint pattern = part(keys.y, 8u);
    if (pattern == 1u) {
        p.x *= 0.125f;
    } else if (pattern == 2u) {
        p.y *= 0.125f;
    } else if (pattern == 3u) {
        p.x *= 0.03125f;
    } else if (pattern == 4u) {
        p.y *= 0.03125f;
    }
    bool sediment = (pattern == 5u) || (pattern == 6u);
    float meso = select(1.0f, smoothstep(0.00055f, 0.0025f, footprint / metric.z), sediment);
    float fine = float(0.0f);
    if (meso < 1.0f) {
        float last_band = metric.z * exp2(1.0f - float(bands));
        float fine_scale = min(metric.z, max(last_band, metric.w * 32.0f));
        float2 q = p / fine_scale + fraction(from.fine);
        if (((fine_scale < metric.z * 0.125f) && (footprint < 0.5f * fine_scale)) && (max(abs(q.x), abs(q.y)) < 1048576.0f)) {
            float2 t = q - floor(q);
            t = t * t * (3.0f - 2.0f * t);
            fine = 0.16f * detail.x * (1.0f - smoothstep(0.125f, 0.5f, footprint / fine_scale)) * noise(keys.x ^ 600618129u, shifted(from.fine, int2(int2(floor(q)))), t, 0u);
        }
        if (meso == 0.0f) {
            return base + min(base, float3(1.0f) - base) * fine;
        }
    }
    float pocket = float(0.0f);
    if (sediment) {
        float2 q = p / metric.z + fraction(from.pocket);
        if (max(abs(q.x), abs(q.y)) < 1048576.0f) {
            float2 f = q - floor(q);
            f = f * f * (3.0f - 2.0f * f);
            pocket = clamp(0.05f + 1.5f * noise(keys.x ^ 3894978971u, shifted(from.pocket, int2(int2(floor(q)))), f, 0u), -0.9f, 0.95f);
        }
    }
    float scale = metric.z;
    float amplitude = float(1.0f);
    float3 sum = float3(0.0f);
    for (uint i = uint(0), i_end9 = uint(24); i < i_end9; i++) {
        if (((i >= bands) || (scale < metric.w)) || (amplitude <= 0.0f)) {
            break;
        }
        float ratio = footprint / scale;
        if (ratio >= 0.5f) {
            break;
        }
        float2 lattice = p / scale;
        if (sediment) {
            float2 axis = select(float2(0.8f, 0.6f), float2(0.28f, -0.96f), (i & 1u) != 0u);
            lattice = float2(dot(axis, lattice), dot(float2(-axis.y, axis.x), lattice));
        }
        uint4 origin = finer(select(from.even, from.odd, (i & 1u) != 0u), i);
        lattice = lattice + fraction(origin);
        if ((!finite2(lattice)) || (max(abs(lattice.x), abs(lattice.y)) >= 1048576.0f)) {
            break;
        }
        float2 floor_cell = floor(lattice);
        int2 cell = shifted(origin, int2(int2(floor_cell)));
        float2 t = lattice - floor_cell;
        t = t * t * (3.0f - 2.0f * t);
        float weight = amplitude * (1.0f - smoothstep(0.125f, 0.5f, ratio));
        uint band_seed = mix32(keys.x ^ mix32(i));
        float mono = noise(band_seed, cell, t, 0u);
        if ((pattern == 5u) || (pattern == 6u)) {
            mono = sediment_band(cell, lattice - floor_cell, band_seed, i, ratio, mono, pocket, pattern == 6u);
        }
        float3 n = float3(mono);
        if (detail.y > 0.0f) {
            n = mix(n, float3(noise(band_seed, cell, t, 1u), noise(band_seed, cell, t, 2u), noise(band_seed, cell, t, 3u)), detail.y);
        }
        sum = sum + weight * n;
        amplitude *= detail.z;
        scale *= 0.5f;
    }
    float3 delta = clamp(sum * (detail.x / detail.w), float3(-1.0f), float3(1.0f));
    if (meso < 1.0f) {
        delta = mix(float3(fine), delta, meso);
    }
    return base + min(base, float3(1.0f) - base) * delta;
}

inline __attribute__((always_inline)) float3 refine_albedo(float3 base, float2 uv, float2 du, float2 dv, float4 metric, float4 detail, uint4 keys) {
    uint4 none = uint4(0u);
    return refine_albedo_from(S3_Origins{none, none, none, none}, base, uv, du, dv, metric, detail, keys);
}

fragment Pixel chart_fragment(Corner corner [[stage_in]], constant Chart& chart [[buffer(1)]], texture2d<float> normals [[texture(0)]], sampler normal_sampler [[sampler(0)]]) {
    float3 place = float3(corner.at * 0.5f * chart.picture.z * float2(1.0f, chart.picture.y / chart.picture.x), 0.0f);
    float3 n = float3(0.0f, 0.0f, 1.0f);
    float2 uv = place.xy / chart.metric.xy + 0.5f;
    float2 ux = dfdx(uv);
    float2 uy = dfdy(uv);
    float3 px = dfdx(place);
    float3 py = dfdy(place);
    float3 light = normalize(float3(cos(chart.picture.w), sin(chart.picture.w), 0.55f));
    float in_sun = float(1.0f);
    float depth = float(0.5f);
    if (chart.base.w > 0.5f) {
        float4x4 clip = float4x4(float4(1.0f, 0.0f, 0.0f, 0.0f), float4(0.0f, 1.0f, 0.0f, 0.0f), float4(0.0f, 0.0f, -100.0f, 0.0f), float4(0.0f, 0.0f, 0.0f, 1.0f));
)"
R"(        S2_Hit hit = trace_grains(place, n, uv, px, py, ux, uy, chart.view.xyz, true, 0.5f, clip, chart.metric, chart.keys, chart.grain, chart.shape, chart.view, light, chart.pigment.z, normals, normal_sampler, float2(0.0f), false, normals, normal_sampler, missed(place, n, uv, 0.5f), 0.0f);
        if (hit.hit) {
            n = hit.normal;
            uv = hit.uv;
            depth = hit.depth;
        }
        in_sun = hit.sun_visibility;
    }
    float3 base = refine_albedo(chart.base.xyz, uv, ux, uy, chart.metric, chart.detail, chart.keys);
    float3 lit = base * (0.23f + 1.35f * max(dot(n, light), 0.0f) * in_sun);
    return Pixel{float4(powr(lit / (1.0f + lit), float3(1.0f / 2.2f)), 1.0f), depth};
}
)");

} // namespace nemi::render::macro_chart
