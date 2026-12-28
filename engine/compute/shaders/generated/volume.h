// Made by tools/fledge/shaders.py from volume.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::volume {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Point {
    float x;
    float y;
    float z;
    float weight;
    float from_x;
    float from_y;
    float from_z;
    float calm;
    float rest_x;
    float rest_y;
    float rest_z;
    float back;
    float speed_x;
    float speed_y;
    float speed_z;
    float force;
    float shift_x;
    float shift_y;
    float shift_z;
    uint hits;
    uint pairs;
};

)"),
NEMI_MSL_SOURCE(R"(struct Rule {
    uint a;
    uint b;
    uint c;
    uint d;
    float rest;
    float soft;
    float pull;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint points;
    uint rules;
    uint groups;
    uint frame;
    float step_;
    float scale;
    float apart;
    float near;
    float4 sphere;
};

)"),
NEMI_MSL_SOURCE(R"(struct Sample {
    float x;
    float y;
    float z;
    float speed;
    float force;
    uint hits;
    uint pairs;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float more(float error, float soft, float weight, float pull) {
    return ((-error) - soft * pull) / (weight + soft);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 place_buf0(device Point* points, uint i) {
    return float3(points[i].x, points[i].y, points[i].z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void finish_buf1(device Point* points, device Sample* samples, Params params, uint i) {
    float3 p = place_buf0(points, i);
    float3 v = (p - float3(points[i].from_x, points[i].from_y, points[i].from_z)) * (1.0f / params.step_);
    points[i].speed_x = v.x;
    points[i].speed_y = v.y;
    points[i].speed_z = v.z;
    uint at = (params.frame * params.points) + i;
    samples[at].x = p.x;
    samples[at].y = p.y;
    samples[at].z = p.z;
    samples[at].speed = length(v);
    samples[at].force = points[i].force;
    samples[at].hits = points[i].hits;
    samples[at].pairs = points[i].pairs;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void put_buf2(device Point* points, uint i, float3 v) {
    points[i].x = v.x;
    points[i].y = v.y;
    points[i].z = v.z;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void leave_buf3(device Point* points, Params params, uint i) {
    float weight = points[i].weight;
    if ((weight == 0.0f) || (params.sphere.w <= 0.0f)) {
        return;
    }
    float3 p = place_buf0(points, i);
    float3 away = p - params.sphere.xyz;
    float far = length(away);
    float3 way = float3(0.0f, 1.0f, 0.0f);
    if (far > 1e-12f) {
        way = away / far;
    }
    float3 shift = way * max(0.0f, params.sphere.w - far);
    if (dot(shift, shift) > 0.0f) {
        put_buf2(points, i, p + shift);
        points[i].hits = uint(1);
        points[i].force = points[i].force + length(shift) / (weight * params.step_ * params.step_);
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 rest_buf4(device Point* points, uint i) {
    return float3(points[i].rest_x, points[i].rest_y, points[i].rest_z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void keep_apart_buf5(device Point* points, Params params, uint i) {
    float3 p = place_buf0(points, i);
    float3 shift = float3(0.0f);
    if (points[i].weight > 0.0f) {
        for (int n = 0, n_end1 = int(params.points); n < n_end1; n++) {
            uint j = uint(n);
            float3 away = p - place_buf0(points, j);
            float square = dot(away, away);
            if ((i == j) || (square >= params.apart * params.apart)) {
                continue;
            }
            float3 at_rest = rest_buf4(points, i) - rest_buf4(points, j);
            if (dot(at_rest, at_rest) < params.near) {
                continue;
            }
            float far = length(away);
            float3 axis = float3(0.0f, 1.0f, 0.0f);
            if (far > 1e-8f) {
                axis = away * (1.0f / far);
            } else if (dot(at_rest, at_rest) > 0.0f) {
                axis = normalize(at_rest);
            }
            shift = shift + axis * ((params.apart - far) * points[i].weight / (points[i].weight + points[j].weight));
            points[i].pairs = uint(1);
        }
    }
    points[i].shift_x = shift.x;
    points[i].shift_y = shift.y;
    points[i].shift_z = shift.z;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void solve_buf6(device Point* points, device Rule* rules, float scale, uint k) {
    Rule r = rules[k];
    float3 a = place_buf0(points, r.a);
    float3 b = place_buf0(points, r.b);
    float wa = points[r.a].weight;
    float wb = points[r.b].weight;
    if (r.c == r.d) {
        float3 way = a - b;
        float long_ = length(way);
        if (((wa + wb) == 0.0f) || (long_ < 1e-8f)) {
            return;
        }
        float pull = more(long_ - r.rest, r.soft, wa + wb, r.pull);
        rules[k].pull = r.pull + pull;
        float3 q = way * (pull / long_);
        put_buf2(points, r.a, a + q * wa);
        put_buf2(points, r.b, b - q * wb);
        return;
    }
    float3 c = place_buf0(points, r.c);
    float3 d = place_buf0(points, r.d);
    float wc = points[r.c].weight;
    float wd = points[r.d].weight;
    float3 gb = cross(c - a, d - a) * scale;
    float3 gc = cross(d - a, b - a) * scale;
    float3 gd = cross(b - a, c - a) * scale;
    float3 ga = -(gb + gc + gd);
    float weight = wa * dot(ga, ga) + wb * dot(gb, gb) + wc * dot(gc, gc) + wd * dot(gd, gd);
    if (weight <= 1e-12f) {
        return;
    }
    float pull = more(dot(b - a, gb) - r.rest, r.soft, weight, r.pull);
    rules[k].pull = r.pull + pull;
    put_buf2(points, r.a, a + ga * (pull * wa));
    put_buf2(points, r.b, b + gb * (pull * wb));
    put_buf2(points, r.c, c + gc * (pull * wc));
    put_buf2(points, r.d, d + gd * (pull * wd));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void begin_buf7(device Point* points, float step_, uint i) {
    float3 p = place_buf0(points, i);
    points[i].from_x = p.x;
    points[i].from_y = p.y;
    points[i].from_z = p.z;
    points[i].force = 0.0f;
    points[i].hits = uint(0);
    points[i].pairs = uint(0);
    if (points[i].weight > 0.0f) {
        float3 v = float3(points[i].speed_x, points[i].speed_y, points[i].speed_z) * points[i].calm + (rest_buf4(points, i) - p) * (points[i].back * step_);
        put_buf2(points, i, p + v * step_);
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 local [[thread_position_in_threadgroup]], device Point* points [[buffer(0)]], device Rule* rules [[buffer(1)]], const device uint* groups [[buffer(2)]], device Sample* samples [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint lane = local.x;
    uint i = lane;
    while (i < params.points) {
        begin_buf7(points, params.step_, i);
        i = i + 64u;
    }
    i = lane;
    while (i < params.rules) {
        rules[i].pull = 0.0f;
        i = i + 64u;
    }
    threadgroup_barrier(mem_flags::mem_device);
    for (int round_ = 0, round__end2 = 4; round_ < round__end2; round_++) {
        for (int group = 0, group_end3 = int(params.groups); group < group_end3; group++) {
            i = groups[group] + lane;
            while (i < groups[group + 1]) {
                solve_buf6(points, rules, params.scale, i);
                i = i + 64u;
            }
            threadgroup_barrier(mem_flags::mem_device);
        }
        if (params.apart > 0.0f) {
            i = lane;
            while (i < params.points) {
                keep_apart_buf5(points, params, i);
                i = i + 64u;
            }
            threadgroup_barrier(mem_flags::mem_device);
            i = lane;
            while (i < params.points) {
                put_buf2(points, i, place_buf0(points, i) + float3(points[i].shift_x, points[i].shift_y, points[i].shift_z));
                i = i + 64u;
            }
            threadgroup_barrier(mem_flags::mem_device);
        }
        i = lane;
        while (i < params.points) {
            leave_buf3(points, params, i);
            i = i + 64u;
        }
        threadgroup_barrier(mem_flags::mem_device);
    }
    i = lane;
    while (i < params.points) {
        finish_buf1(points, samples, params, i);
        i = i + 64u;
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Point {
    float x;
    float y;
    float z;
    float weight;
    float from_x;
    float from_y;
    float from_z;
    float calm;
    float rest_x;
    float rest_y;
    float rest_z;
    float back;
    float speed_x;
    float speed_y;
    float speed_z;
    float force;
    float shift_x;
    float shift_y;
    float shift_z;
    uint hits;
    uint pairs;
};
struct Rule {
    uint a;
    uint b;
    uint c;
    uint d;
    float rest;
    float soft;
    float pull;
};
struct Params {
    uint points;
    uint rules;
    uint groups;
    uint frame;
    float step_;
    float scale;
    float apart;
    float near;
    vec4 sphere;
};
struct Sample {
    float x;
    float y;
    float z;
    float speed;
    float force;
    uint hits;
    uint pairs;
};
layout(std430, binding = 0) buffer Block0 { Point b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { Rule b_rules[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_groups[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { Sample b_samples[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(float more(float error, float soft, float weight, float pull) {
    return ((-(error) - (soft * pull)) / (weight + soft));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 place_buf0_(uint i_1) {
    float _e4 = b_points[i_1].x;
    float _e8 = b_points[i_1].y;
    float _e12 = b_points[i_1].z;
    return vec3(_e4, _e8, _e12);
}

)"),
NEMI_COMPUTE_GLSL(R"(void finish_buf1_(Params params, uint i_2) {
    vec3 _e2 = place_buf0_(i_2);
    float _e6 = b_points[i_2].from_x;
    float _e10 = b_points[i_2].from_y;
    float _e14 = b_points[i_2].from_z;
    vec3 v_1 = ((_e2 - vec3(_e6, _e10, _e14)) * (1.0 / params.step_));
    b_points[i_2].speed_x = v_1.x;
    b_points[i_2].speed_y = v_1.y;
    b_points[i_2].speed_z = v_1.z;
    uint at = ((params.frame * params.points) + i_2);
    b_samples[at].x = _e2.x;
    b_samples[at].y = _e2.y;
    b_samples[at].z = _e2.z;
    b_samples[at].speed = length(v_1);
    float _e59 = b_points[i_2].force;
    b_samples[at].force = _e59;
    uint _e66 = b_points[i_2].hits;
    b_samples[at].hits = _e66;
    uint _e73 = b_points[i_2].pairs;
    b_samples[at].pairs = _e73;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put_buf2_(uint i_3, vec3 v) {
    b_points[i_3].x = v.x;
    b_points[i_3].y = v.y;
    b_points[i_3].z = v.z;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void leave_buf3_(Params params_1, uint i_4) {
    vec3 way = vec3(0.0, 1.0, 0.0);
    float weight_1 = b_points[i_4].weight;
    if (((weight_1 == 0.0) || (params_1.sphere.w <= 0.0))) {
        return;
    }
    vec3 _e13 = place_buf0_(i_4);
    vec3 away = (_e13 - params_1.sphere.xyz);
    float far = length(away);
    if ((far > 1e-12)) {
        way = (away / vec3(far));
    }
    vec3 _e27 = way;
    vec3 shift_1 = (_e27 * max(0.0, (params_1.sphere.w - far)));
    if ((dot(shift_1, shift_1) > 0.0)) {
        put_buf2_(i_4, (_e13 + shift_1));
        b_points[i_4].hits = 1u;
        float _e48 = b_points[i_4].force;
        b_points[i_4].force = (_e48 + (length(shift_1) / ((weight_1 * params_1.step_) * params_1.step_)));
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 rest_buf4_(uint i_5) {
    float _e4 = b_points[i_5].rest_x;
    float _e8 = b_points[i_5].rest_y;
    float _e12 = b_points[i_5].rest_z;
    return vec3(_e4, _e8, _e12);
}

)"),
NEMI_COMPUTE_GLSL(R"(void keep_apart_buf5_(Params params_2, uint i_6) {
    vec3 shift = vec3(0.0);
    int n = 0;
    vec3 axis = vec3(0.0);
    vec3 _e2 = place_buf0_(i_6);
    float _e9 = b_points[i_6].weight;
    if ((_e9 > 0.0)) {
        int n_end1_ = int(params_2.points);
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e76 = n;
                n = (_e76 + 1);
            }
            loop_init = false;
            int _e16 = n;
            if ((_e16 < n_end1_)) {
            } else {
                break;
            }
            {
                int _e18 = n;
                uint j = uint(_e18);
                vec3 _e20 = place_buf0_(j);
                vec3 away_1 = (_e2 - _e20);
                float square = dot(away_1, away_1);
                if (((i_6 == j) || (square >= (params_2.apart * params_2.apart)))) {
                    continue;
                }
                vec3 _e29 = rest_buf4_(i_6);
                vec3 _e30 = rest_buf4_(j);
                vec3 at_rest = (_e29 - _e30);
                if ((dot(at_rest, at_rest) < params_2.near)) {
                    continue;
                }
                float far_1 = length(away_1);
                axis = vec3(0.0, 1.0, 0.0);
                if ((far_1 > 1e-8)) {
                    axis = (away_1 * (1.0 / far_1));
                } else {
                    if ((dot(at_rest, at_rest) > 0.0)) {
                        axis = normalize(at_rest);
                    }
                }
                vec3 _e50 = shift;
                vec3 _e51 = axis;
                float _e57 = b_points[i_6].weight;
                float _e62 = b_points[i_6].weight;
                float _e66 = b_points[j].weight;
                shift = (_e50 + (_e51 * (((params_2.apart - far_1) * _e57) / (_e62 + _e66))));
                b_points[i_6].pairs = 1u;
            }
        }
    }
    float _e82 = shift.x;
    b_points[i_6].shift_x = _e82;
    float _e87 = shift.y;
    b_points[i_6].shift_y = _e87;
    float _e92 = shift.z;
    b_points[i_6].shift_z = _e92;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void solve_buf6_(float scale, uint k) {
    Rule r = b_rules[k];
    vec3 _e6 = place_buf0_(r.a);
    vec3 _e8 = place_buf0_(r.b);
    float wa = b_points[r.a].weight;
    float wb = b_points[r.b].weight;
    if ((r.c == r.d)) {
        vec3 way_1 = (_e6 - _e8);
        float long_ = length(way_1);
        if ((((wa + wb) == 0.0) || (long_ < 1e-8))) {
            return;
        }
        float _e35 = more((long_ - r.rest), r.soft, (wa + wb), r.pull);
        b_rules[k].pull = (r.pull + _e35);
        vec3 q = (way_1 * (_e35 / long_));
        put_buf2_(r.a, (_e6 + (q * wa)));
        put_buf2_(r.b, (_e8 - (q * wb)));
        return;
    }
    vec3 _e50 = place_buf0_(r.c);
    vec3 _e52 = place_buf0_(r.d);
    float wc = b_points[r.c].weight;
    float wd = b_points[r.d].weight;
    vec3 gb = (cross((_e50 - _e6), (_e52 - _e6)) * scale);
    vec3 gc = (cross((_e52 - _e6), (_e8 - _e6)) * scale);
    vec3 gd = (cross((_e8 - _e6), (_e50 - _e6)) * scale);
    vec3 ga = -(((gb + gc) + gd));
    float weight_2 = ((((wa * dot(ga, ga)) + (wb * dot(gb, gb))) + (wc * dot(gc, gc))) + (wd * dot(gd, gd)));
    if ((weight_2 <= 1e-12)) {
        return;
    }
    float _e97 = more((dot((_e8 - _e6), gb) - r.rest), r.soft, weight_2, r.pull);
    b_rules[k].pull = (r.pull + _e97);
    put_buf2_(r.a, (_e6 + (ga * (_e97 * wa))));
    put_buf2_(r.b, (_e8 + (gb * (_e97 * wb))));
    put_buf2_(r.c, (_e50 + (gc * (_e97 * wc))));
    put_buf2_(r.d, (_e52 + (gd * (_e97 * wd))));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void begin_buf7_(float step_, uint i_7) {
    vec3 _e2 = place_buf0_(i_7);
    b_points[i_7].from_x = _e2.x;
    b_points[i_7].from_y = _e2.y;
    b_points[i_7].from_z = _e2.z;
    b_points[i_7].force = 0.0;
    b_points[i_7].hits = 0u;
    b_points[i_7].pairs = 0u;
    float _e30 = b_points[i_7].weight;
    if ((_e30 > 0.0)) {
        float _e36 = b_points[i_7].speed_x;
        float _e40 = b_points[i_7].speed_y;
        float _e44 = b_points[i_7].speed_z;
        float _e49 = b_points[i_7].calm;
        vec3 _e51 = rest_buf4_(i_7);
        float _e56 = b_points[i_7].back;
        vec3 v_2 = ((vec3(_e36, _e40, _e44) * _e49) + ((_e51 - _e2) * (_e56 * step_)));
        put_buf2_(i_7, (_e2 + (v_2 * step_)));
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 local = gl_LocalInvocationID;
    uint i = 0u;
    int round_ = 0;
    int group = 0;
    Params params_3 = b_params;
    uint lane = local.x;
    i = lane;
    while(true) {
        uint _e5 = i;
        if ((_e5 < params_3.points)) {
        } else {
            break;
        }
        {
            uint _e9 = i;
            begin_buf7_(params_3.step_, _e9);
            uint _e10 = i;
            i = (_e10 + 64u);
        }
    }
    i = lane;
    while(true) {
        uint _e13 = i;
        if ((_e13 < params_3.rules)) {
        } else {
            break;
        }
        {
            uint _e17 = i;
            b_rules[_e17].pull = 0.0;
            uint _e21 = i;
            i = (_e21 + 64u);
        }
    }
    memoryBarrierBuffer();
    barrier();
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e100 = round_;
            round_ = (_e100 + 1);
        }
        loop_init_1 = false;
        int _e27 = round_;
        if ((_e27 < 4)) {
        } else {
            break;
        }
        {
            int group_end3_ = int(params_3.groups);
            group = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e54 = group;
                    group = (_e54 + 1);
                }
                loop_init_2 = false;
                int _e33 = group;
                if ((_e33 < group_end3_)) {
                } else {
                    break;
                }
                {
                    int _e36 = group;
                    uint _e38 = b_groups[_e36];
                    i = (_e38 + lane);
                    while(true) {
                        uint _e40 = i;
                        int _e42 = group;
                        uint _e46 = b_groups[(_e42 + 1)];
                        if ((_e40 < _e46)) {
                        } else {
                            break;
                        }
                        {
                            uint _e49 = i;
                            solve_buf6_(params_3.scale, _e49);
                            uint _e50 = i;
                            i = (_e50 + 64u);
                        }
                    }
                    memoryBarrierBuffer();
                    barrier();
                }
            }
            if ((params_3.apart > 0.0)) {
                i = lane;
                while(true) {
                    uint _e59 = i;
                    if ((_e59 < params_3.points)) {
                    } else {
                        break;
                    }
                    {
                        uint _e62 = i;
                        keep_apart_buf5_(params_3, _e62);
                        uint _e63 = i;
                        i = (_e63 + 64u);
                    }
                }
                memoryBarrierBuffer();
                barrier();
                i = lane;
                while(true) {
                    uint _e66 = i;
                    if ((_e66 < params_3.points)) {
                    } else {
                        break;
                    }
                    {
                        uint _e69 = i;
                        uint _e70 = i;
                        vec3 _e71 = place_buf0_(_e70);
                        uint _e73 = i;
                        float _e76 = b_points[_e73].shift_x;
                        uint _e78 = i;
                        float _e81 = b_points[_e78].shift_y;
                        uint _e83 = i;
                        float _e86 = b_points[_e83].shift_z;
                        put_buf2_(_e69, (_e71 + vec3(_e76, _e81, _e86)));
                        uint _e89 = i;
                        i = (_e89 + 64u);
                    }
                }
                memoryBarrierBuffer();
                barrier();
            }
            i = lane;
            while(true) {
                uint _e92 = i;
                if ((_e92 < params_3.points)) {
                } else {
                    break;
                }
                {
                    uint _e95 = i;
                    leave_buf3_(params_3, _e95);
                    uint _e96 = i;
                    i = (_e96 + 64u);
                }
            }
            memoryBarrierBuffer();
            barrier();
        }
    }
    i = lane;
    while(true) {
        uint _e102 = i;
        if ((_e102 < params_3.points)) {
        } else {
            break;
        }
        {
            uint _e105 = i;
            finish_buf1_(params_3, _e105);
            uint _e106 = i;
            i = (_e106 + 64u);
        }
    }
    return;
}

)")};

inline Kernel press() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}), 4};
}

} // namespace nemi::compute::volume
