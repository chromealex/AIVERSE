// Made by tools/fledge/shaders.py from cloth.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::cloth {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Cloth {
    float4 force;
    float4 pin;
    float4 solver;
    float4 counts;
    float4 sleep;
    float4 epoch;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint mode;
    uint side;
    uint edges;
    uint jobs;
    uint first_edge;
    uint color_edges;
    uint substep;
    uint round_;
    uint cloths;
    uint columns;
    uint total;
    uint pitch;
    float4 size_;
};

)"),
NEMI_MSL_SOURCE(R"(struct Edge {
    uint a;
    uint b;
    float rest;
    float compliance;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 bits(float4 v) {
    return uint4(as_type<uint>(v.x), as_type<uint>(v.y), as_type<uint>(v.z), as_type<uint>(v.w));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 outside_buf0(const device float4* inputs, Params params, Cloth cloth_var, float3 from) {
    float3 p = from;
    p.y = max(p.y, cloth_var.pin.w + cloth_var.solver.w);
    uint4 counts = bits(cloth_var.counts);
    uint first = (6u * params.cloths) + (2u * counts.z);
    for (int n = 0, n_end1 = int(counts.w); n < n_end1; n++) {
        uint at = first + (2u * uint(n));
        float4 a = inputs[at];
        float3 b = inputs[at + 1u].xyz;
        float radius = a.w + cloth_var.solver.w;
        float3 low = min(a.xyz, b) - float3(radius);
        float3 high = max(a.xyz, b) + float3(radius);
        if ((((((p.x < low.x) || (p.y < low.y)) || (p.z < low.z)) || (p.x > high.x)) || (p.y > high.y)) || (p.z > high.z)) {
            continue;
        }
        float3 along = b - a.xyz;
        float length2 = dot(along, along);
        float part = 0.0f;
        if (length2 > 1e-12f) {
            part = 1.0f / length2;
        }
        float3 center = a.xyz + along * clamp(dot(p - a.xyz, along) * part, 0.0f, 1.0f);
        float3 away = p - center;
        float distance2 = dot(away, away);
        if (distance2 < radius * radius) {
            if (distance2 > 1e-16f) {
                p = center + away * (radius / sqrt(distance2));
            } else {
                p = center + float3(0.0f, 0.0f, radius);
            }
        }
    }
    return p;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Cloth cloth_at_buf1(const device float4* inputs, uint k) {
    uint i = 6u * k;
    return Cloth{inputs[i], inputs[i + 1u], inputs[i + 2u], inputs[i + 3u], inputs[i + 4u], inputs[i + 5u]};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void fall_asleep_buf2(const device float4* inputs, device atomic_uint* state, Params params, uint k, uint source) {
    if (cloth_at_buf1(inputs, k).sleep.w <= 0.0f) {
        return;
    }
    uint sleeps = uint(0);
    if (atomic_load_explicit(&state[int((9u * params.cloths) + source)], memory_order_relaxed) == 0u) {
        sleeps = 1u;
    }
    atomic_store_explicit(&state[int((8u * k) + 2u)], sleeps, memory_order_relaxed);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void rest_buf3(const device float4* inputs, device atomic_uint* state, Params params, uint k, uint source) {
    float4 sleep = cloth_at_buf1(inputs, k).sleep;
    uint at = 8u * k;
    if ((sleep.w <= 0.0f) || (atomic_load_explicit(&state[int(at + 2u)], memory_order_relaxed) != 0u)) {
        return;
    }
    bool quiet = (sleep.x >= 0.0f) && (atomic_load_explicit(&state[int((8u * params.cloths) + source)], memory_order_relaxed) == 0u);
    float time = 0.0f;
    if (quiet) {
        time = as_type<float>(atomic_load_explicit(&state[int(at + 0u)], memory_order_relaxed)) + sleep.w;
    }
    atomic_store_explicit(&state[int(at + 0u)], as_type<uint>(time), memory_order_relaxed);
    if (quiet && (time >= sleep.z)) {
        atomic_store_explicit(&state[int(at + 1u)], 1u, memory_order_relaxed);
    } else {
        atomic_store_explicit(&state[int(at + 1u)], 0u, memory_order_relaxed);
        atomic_fetch_or_explicit(&state[int((9u * params.cloths) + source)], 1u, memory_order_relaxed);
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void begin_buf4(const device float4* inputs, device atomic_uint* state, Params params, uint k) {
    uint4 epoch = bits(cloth_at_buf1(inputs, k).epoch);
    uint at = 8u * k;
    if ((atomic_load_explicit(&state[int(at + 3u)], memory_order_relaxed) != epoch.x) || (atomic_load_explicit(&state[int((at + 3u) + 1u)], memory_order_relaxed) != epoch.y)) {
        atomic_store_explicit(&state[int(at + 0u)], 0u, memory_order_relaxed);
        atomic_store_explicit(&state[int(at + 1u)], 0u, memory_order_relaxed);
        atomic_store_explicit(&state[int(at + 2u)], 0u, memory_order_relaxed);
        atomic_store_explicit(&state[int(at + 3u)], epoch.x, memory_order_relaxed);
        atomic_store_explicit(&state[int((at + 3u) + 1u)], epoch.y, memory_order_relaxed);
    }
    uint moves = (8u * params.cloths) + k;
    atomic_store_explicit(&state[int(moves)], 0u, memory_order_relaxed);
    atomic_store_explicit(&state[int(moves + params.cloths)], 0u, memory_order_relaxed);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device float4* points [[buffer(0)]], const device Edge* edges [[buffer(1)]], device float* pulls [[buffer(2)]], const device uint* indices [[buffer(3)]], const device float4* inputs [[buffer(4)]], device atomic_uint* state [[buffer(5)]], device float4* picture [[buffer(6)]], constant Params& params [[buffer(8)]]) {
    uint mode = params.mode;
    uint count = params.side * params.side;
    if (mode >= 4u) {
        uint k = id.y;
        if (k >= params.cloths) {
            return;
        }
        uint source = indices[params.cloths + k];
        if (mode == 4u) {
            if (id.x >= count) {
                return;
            }
            uint to = (k * count) + id.x;
            uint from = (source * count) + id.x;
            if (source != k) {
                if ((inputs[6u * source].w > 0.0f) && (atomic_load_explicit(&state[int((8u * source) + 2u)], memory_order_relaxed) == 0u)) {
                    points[to] = points[from];
                    points[(2u * params.total) + to] = points[(2u * params.total) + from];
                }
                return;
            }
            uint x = ((k % params.columns) * params.side) + (id.x % params.side);
            uint y = (k / params.columns * params.side) + id.x / params.side;
            picture[(y * params.pitch) + x] = points[from];
            return;
        }
        if (id.x != 0u) {
            return;
        }
        if (mode == 5u) {
            begin_buf4(inputs, state, params, k);
        }
        if (mode == 6u) {
            rest_buf3(inputs, state, params, k, source);
        }
        if (mode == 7u) {
            fall_asleep_buf2(inputs, state, params, k, source);
        }
        return;
    }
    if (id.y >= params.jobs) {
        return;
    }
    uint k = indices[id.y];
    if (atomic_load_explicit(&state[int((8u * k) + 2u)], memory_order_relaxed) != 0u) {
        return;
    }
    Cloth cloth_var = cloth_at_buf1(inputs, k);
    uint4 counts = bits(cloth_var.counts);
    if (params.substep >= counts.x) {
        return;
    }
    if (mode == 1u) {
        if ((id.x >= params.color_edges) || (params.round_ >= counts.y)) {
            return;
        }
        uint n = params.first_edge + id.x;
        Edge edge = edges[n];
        float4 a = points[(k * count) + edge.a];
        float4 b = points[(k * count) + edge.b];
        if ((a.w + b.w) == 0.0f) {
            return;
        }
        uint at = (k * params.edges) + n;
        float pull = 0.0f;
        if (params.round_ != 0u) {
            pull = pulls[at];
        }
        float3 d = a.xyz - b.xyz;
        float length2 = dot(d, d);
        if (length2 < 1e-16f) {
            pulls[at] = pull;
            return;
        }
        float long_ = sqrt(length2);
        float soft = edge.compliance * cloth_var.solver.x;
        float more = ((-(long_ - edge.rest)) - soft * pull) / (a.w + b.w + soft);
        pulls[at] = pull + more;
        float3 step_ = d * (more / long_);
        points[(k * count) + edge.a] = float4(a.xyz + step_ * a.w, a.w);
        points[(k * count) + edge.b] = float4(b.xyz - step_ * b.w, b.w);
        return;
    }
    if (id.x >= count) {
        return;
    }
    uint at = (k * count) + id.x;
    float4 p = points[at];
    if (mode == 3u) {
        float3 v = float3(0.0f);
        if (p.w > 0.0f) {
            v = (p.xyz - points[params.total + at].xyz) * cloth_var.solver.z;
        }
        points[(2u * params.total) + at] = float4(v, 0.0f);
        float speed2 = dot(v, v);
        bool moves = ((!(speed2 <= 3.4028235e38f)) || (speed2 > cloth_var.sleep.x)) || (speed2 * cloth_var.sleep.w * cloth_var.sleep.w > cloth_var.sleep.y);
        uint flag = (8u * params.cloths) + k;
        if ((cloth_var.sleep.x >= 0.0f) && moves) {
            if (atomic_load_explicit(&state[int(flag)], memory_order_relaxed) == 0u) {
                atomic_fetch_or_explicit(&state[int(flag)], 1u, memory_order_relaxed);
            }
        }
    } else if (mode == 0u) {
        points[params.total + at] = p;
        if (p.w == 0.0f) {
            float last = float(params.side - 1u);
            float3 place = float3(params.size_.x * float(id.x % params.side) / last, (-params.size_.y) * float(id.x / params.side) / last, 0.0f) + cloth_var.pin.xyz;
            points[at] = float4(place, p.w);
        } else {
            float3 v = points[(2u * params.total) + at].xyz * cloth_var.solver.y + cloth_var.force.xyz * cloth_var.force.w;
            points[(2u * params.total) + at] = float4(v, 0.0f);
            points[at] = float4(p.xyz + v * cloth_var.force.w, p.w);
        }
    } else if (mode == 2u) {
        if ((p.w != 0.0f) && (params.round_ < counts.y)) {
            points[at] = float4(outside_buf0(inputs, params, cloth_var, p.xyz), p.w);
        }
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Cloth {
    vec4 force;
    vec4 pin;
    vec4 solver;
    vec4 counts;
    vec4 sleep;
    vec4 epoch;
};
struct Params {
    uint mode;
    uint side;
    uint edges;
    uint jobs;
    uint first_edge;
    uint color_edges;
    uint substep;
    uint round_;
    uint cloths;
    uint columns;
    uint total;
    uint pitch;
    vec4 size;
};
struct Edge {
    uint a;
    uint b;
    float rest;
    float compliance;
};
layout(std430, binding = 0) buffer Block0 { vec4 b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Edge b_edges[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { float b_pulls[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { uint b_indices[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) readonly buffer Block4 { vec4 b_inputs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) buffer Block5 { uint b_state[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 6) buffer Block6 { vec4 b_picture[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 bits(vec4 v_1) {
    return uvec4(floatBitsToUint(v_1.x), floatBitsToUint(v_1.y), floatBitsToUint(v_1.z), floatBitsToUint(v_1.w));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 outside_buf0_(Params params, Cloth cloth_var, vec3 from) {
    vec3 p = vec3(0.0);
    int n = 0;
    float part = 0.0;
    p = from;
    float _e6 = p.y;
    p.y = max(_e6, (cloth_var.pin.w + cloth_var.solver.w));
    uvec4 _e14 = bits(cloth_var.counts);
    uint first = ((6u * params.cloths) + (2u * _e14.z));
    int n_end1_ = int(_e14.w);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e120 = n;
            n = (_e120 + 1);
        }
        loop_init = false;
        int _e26 = n;
        if ((_e26 < n_end1_)) {
        } else {
            break;
        }
        {
            int _e29 = n;
            uint at = (first + (2u * uint(_e29)));
            vec4 a = b_inputs[at];
            vec4 _e40 = b_inputs[(at + 1u)];
            vec3 b = _e40.xyz;
            float radius = (a.w + cloth_var.solver.w);
            vec3 low = (min(a.xyz, b) - vec3(radius));
            vec3 high = (max(a.xyz, b) + vec3(radius));
            float _e55 = p.x;
            float _e59 = p.y;
            float _e64 = p.z;
            float _e69 = p.x;
            float _e74 = p.y;
            float _e79 = p.z;
            if (((((((_e55 < low.x) || (_e59 < low.y)) || (_e64 < low.z)) || (_e69 > high.x)) || (_e74 > high.y)) || (_e79 > high.z))) {
                continue;
            }
            vec3 along = (b - a.xyz);
            float length2_ = dot(along, along);
            part = 0.0;
            if ((length2_ > 1e-12)) {
                part = (1.0 / length2_);
            }
            vec3 _e93 = p;
            float _e97 = part;
            vec3 center = (a.xyz + (along * clamp((dot((_e93 - a.xyz), along) * _e97), 0.0, 1.0)));
            vec3 _e104 = p;
            vec3 away = (_e104 - center);
            float distance2_ = dot(away, away);
            if ((distance2_ < (radius * radius))) {
                if ((distance2_ > 1e-16)) {
                    p = (center + (away * (radius / sqrt(distance2_))));
                } else {
                    p = (center + vec3(0.0, 0.0, radius));
                }
            }
        }
    }
    vec3 _e122 = p;
    return _e122;
}

)"),
NEMI_COMPUTE_GLSL(R"(Cloth cloth_at_buf1_(uint k) {
    uint i = (6u * k);
    vec4 _e5 = b_inputs[i];
    vec4 _e10 = b_inputs[(i + 1u)];
    vec4 _e15 = b_inputs[(i + 2u)];
    vec4 _e20 = b_inputs[(i + 3u)];
    vec4 _e25 = b_inputs[(i + 4u)];
    vec4 _e30 = b_inputs[(i + 5u)];
    return Cloth(_e5, _e10, _e15, _e20, _e25, _e30);
}

)"),
NEMI_COMPUTE_GLSL(R"(void fall_asleep_buf2_(Params params_1, uint k_1, uint source) {
    uint sleeps = 0u;
    Cloth _e3 = cloth_at_buf1_(k_1);
    if ((_e3.sleep.w <= 0.0)) {
        return;
    }
    uint _e17 = b_state[int(((9u * params_1.cloths) + source))];
    if ((_e17 == 0u)) {
        sleeps = 1u;
    }
    uint _e28 = sleeps;
    atomicExchange(b_state[int(((8u * k_1) + 2u))], _e28);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void rest_buf3_(Params params_2, uint k_2, uint source_1) {
    bool local_2 = false;
    bool local_3 = false;
    float time = 0.0;
    Cloth _e3 = cloth_at_buf1_(k_2);
    vec4 sleep = _e3.sleep;
    uint at_1 = (8u * k_2);
    if (!((sleep.w <= 0.0))) {
        uint _e18 = b_state[int((at_1 + 2u))];
        local_2 = (_e18 != 0u);
    } else {
        local_2 = true;
    }
    bool _e22 = local_2;
    if (_e22) {
        return;
    }
    if ((sleep.x >= 0.0)) {
        uint _e35 = b_state[int(((8u * params_2.cloths) + source_1))];
        local_3 = (_e35 == 0u);
    } else {
        local_3 = false;
    }
    bool quiet = local_3;
    if (quiet) {
        uint _e47 = b_state[int((at_1 + 0u))];
        time = (uintBitsToFloat(_e47) + sleep.w);
    }
    float _e56 = time;
    atomicExchange(b_state[int((at_1 + 0u))], floatBitsToUint(_e56));
    float _e58 = time;
    if ((quiet && (_e58 >= sleep.z))) {
        atomicExchange(b_state[int((at_1 + 1u))], 1u);
        return;
    } else {
        atomicExchange(b_state[int((at_1 + 1u))], 0u);
        uint _e82 = atomicOr(b_state[int(((9u * params_2.cloths) + source_1))], 1u);
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(void begin_buf4_(Params params_3, uint k_3) {
    bool local_4 = false;
    Cloth _e2 = cloth_at_buf1_(k_3);
    uvec4 _e4 = bits(_e2.epoch);
    uint at_2 = (8u * k_3);
    uint _e12 = b_state[int((at_2 + 3u))];
    if (!((_e12 != _e4.x))) {
        uint _e25 = b_state[int(((at_2 + 3u) + 1u))];
        local_4 = (_e25 != _e4.y);
    } else {
        local_4 = true;
    }
    bool _e29 = local_4;
    if (_e29) {
        atomicExchange(b_state[int((at_2 + 0u))], 0u);
        atomicExchange(b_state[int((at_2 + 1u))], 0u);
        atomicExchange(b_state[int((at_2 + 2u))], 0u);
        atomicExchange(b_state[int((at_2 + 3u))], _e4.x);
        atomicExchange(b_state[int(((at_2 + 3u) + 1u))], _e4.y);
    }
    uint moves = ((8u * params_3.cloths) + k_3);
    atomicExchange(b_state[int(moves)], 0u);
    atomicExchange(b_state[int((moves + params_3.cloths))], 0u);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    bool local = false;
    float pull = 0.0;
    vec3 v = vec3(0.0);
    bool local_1 = false;
    Params params_4 = b_params;
    uint mode = params_4.mode;
    uint count = (params_4.side * params_4.side);
    if ((mode >= 4u)) {
        uint k_4 = id.y;
        if ((k_4 >= params_4.cloths)) {
            return;
        }
        uint source_2 = b_indices[(params_4.cloths + k_4)];
        if ((mode == 4u)) {
            if ((id.x >= count)) {
                return;
            }
            uint to = ((k_4 * count) + id.x);
            uint from_1 = ((source_2 * count) + id.x);
            if ((source_2 != k_4)) {
                float _e33 = b_inputs[(6u * source_2)].w;
                if ((_e33 > 0.0)) {
                    uint _e45 = b_state[int(((8u * source_2) + 2u))];
                    local = (_e45 == 0u);
                } else {
                    local = false;
                }
                bool _e49 = local;
                if (_e49) {
                    vec4 _e54 = b_points[from_1];
                    b_points[to] = _e54;
                    vec4 _e67 = b_points[((2u * params_4.total) + from_1)];
                    b_points[((2u * params_4.total) + to)] = _e67;
                }
                return;
            }
            uint _e68 = params_4.columns;
            uint _e72 = id.x;
            uint _e73 = params_4.side;
            uint x = (((k_4 - _e68 * (k_4 / _e68)) * params_4.side) + (_e72 - _e73 * (_e72 / _e73)));
            uint y = (((k_4 / params_4.columns) * params_4.side) + (id.x / params_4.side));
            vec4 _e91 = b_points[from_1];
            b_picture[((y * params_4.pitch) + x)] = _e91;
            return;
        }
        if ((id.x != 0u)) {
            return;
        }
        if ((mode == 5u)) {
            begin_buf4_(params_4, k_4);
        }
        if ((mode == 6u)) {
            rest_buf3_(params_4, k_4, source_2);
        }
        if ((mode == 7u)) {
            fall_asleep_buf2_(params_4, k_4, source_2);
        }
        return;
    }
    if ((id.y >= params_4.jobs)) {
        return;
    }
    uint k_5 = b_indices[id.y];
    uint _e115 = b_state[int(((8u * k_5) + 2u))];
    if ((_e115 != 0u)) {
        return;
    }
    Cloth _e118 = cloth_at_buf1_(k_5);
    uvec4 _e120 = bits(_e118.counts);
    if ((params_4.substep >= _e120.x)) {
        return;
    }
    if ((mode == 1u)) {
        if (((id.x >= params_4.color_edges) || (params_4.round_ >= _e120.y))) {
            return;
        }
        uint n_1 = (params_4.first_edge + id.x);
        Edge edge = b_edges[n_1];
        vec4 a_1 = b_points[((k_5 * count) + edge.a)];
        vec4 b_1 = b_points[((k_5 * count) + edge.b)];
        if (((a_1.w + b_1.w) == 0.0)) {
            return;
        }
        uint at_3 = ((k_5 * params_4.edges) + n_1);
        if ((params_4.round_ != 0u)) {
            float _e166 = b_pulls[at_3];
            pull = _e166;
        }
        vec3 d = (a_1.xyz - b_1.xyz);
        float length2_1 = dot(d, d);
        if ((length2_1 < 1e-16)) {
            float _e175 = pull;
            b_pulls[at_3] = _e175;
            return;
        }
        float long_ = sqrt(length2_1);
        float soft = (edge.compliance * _e118.solver.x);
        float _e184 = pull;
        float more = ((-((long_ - edge.rest)) - (soft * _e184)) / ((a_1.w + b_1.w) + soft));
        float _e194 = pull;
        b_pulls[at_3] = (_e194 + more);
        vec3 step_ = (d * (more / long_));
        b_points[((k_5 * count) + edge.a)] = vec4((a_1.xyz + (step_ * a_1.w)), a_1.w);
        b_points[((k_5 * count) + edge.b)] = vec4((b_1.xyz - (step_ * b_1.w)), b_1.w);
        return;
    }
    if ((id.x >= count)) {
        return;
    }
    uint at_4 = ((k_5 * count) + id.x);
    vec4 p_1 = b_points[at_4];
    if ((mode == 3u)) {
        if ((p_1.w > 0.0)) {
            vec4 _e241 = b_points[(params_4.total + at_4)];
            v = ((p_1.xyz - _e241.xyz) * _e118.solver.z);
        }
        vec3 _e253 = v;
        b_points[((2u * params_4.total) + at_4)] = vec4(_e253, 0.0);
        vec3 _e256 = v;
        vec3 _e257 = v;
        float speed2_ = dot(_e256, _e257);
        if (!((!((speed2_ <= 3.4028235e38)) || (speed2_ > _e118.sleep.x)))) {
            local_1 = (((speed2_ * _e118.sleep.w) * _e118.sleep.w) > _e118.sleep.y);
        } else {
            local_1 = true;
        }
        bool moves_1 = local_1;
        uint flag = ((8u * params_4.cloths) + k_5);
        if (((_e118.sleep.x >= 0.0) && moves_1)) {
            uint _e292 = b_state[int(flag)];
            if ((_e292 == 0u)) {
                uint _e299 = atomicOr(b_state[int(flag)], 1u);
                return;
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        if ((mode == 0u)) {
            b_points[(params_4.total + at_4)] = p_1;
            if ((p_1.w == 0.0)) {
                float last = float((params_4.side - 1u));
                uint _e315 = id.x;
                uint _e316 = params_4.side;
                vec3 place = (vec3(((params_4.size.x * float((_e315 - _e316 * (_e315 / _e316)))) / last), ((-(params_4.size.y) * float((id.x / params_4.side))) / last), 0.0) + _e118.pin.xyz);
                b_points[at_4] = vec4(place, p_1.w);
                return;
            } else {
                vec4 _e345 = b_points[((2u * params_4.total) + at_4)];
                vec3 v_2 = ((_e345.xyz * _e118.solver.y) + (_e118.force.xyz * _e118.force.w));
                b_points[((2u * params_4.total) + at_4)] = vec4(v_2, 0.0);
                b_points[at_4] = vec4((p_1.xyz + (v_2 * _e118.force.w)), p_1.w);
                return;
            }
        } else {
            if ((mode == 2u)) {
                if (((p_1.w != 0.0) && (params_4.round_ < _e120.y))) {
                    vec3 _e385 = outside_buf0_(params_4, _e118, p_1.xyz);
                    b_points[at_4] = vec4(_e385, p_1.w);
                    return;
                } else {
                    return;
                }
            } else {
                return;
            }
        }
    }
}

)")};

inline Kernel cloth() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}), 7};
}

} // namespace nemi::compute::cloth
