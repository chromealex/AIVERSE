// Made by tools/fledge/shaders.py from gas.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::gas {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Gas {
    float4 velocity;
    float4 fields;
};

)"),
NEMI_MSL_SOURCE(R"(struct Cell {
    float4 velocity;
    float4 fields;
};

)"),
NEMI_MSL_SOURCE(R"(struct Source {
    float4 place;
    float4 rates;
    float4 push;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    float4 box;
    float4 stays;
    float4 fire;
    float4 lift;
    float4 wind;
    float4 up;
    Source sources[17];
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Gas nothing() {
    return Gas{float4(0.0f), float4(0.0f)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int cell_index(int3 p, int n) {
    return (p.z * n + p.y) * n + p.x;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 slower(float3 v, float most) {
    float speed = length(v);
    if (speed > most) {
        return v * (most / speed);
    }
    return v;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_free_buf0(const device uint* solid, int3 p, int n) {
    if ((((((p.x < 0) || (p.y < 0)) || (p.z < 0)) || (p.x >= n)) || (p.y >= n)) || (p.z >= n)) {
        return false;
    }
    return solid[cell_index(p, n)] == 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 along_walls_buf1(const device uint* solid, float3 from, int3 p, int n) {
    float3 v = from;
    if (v.x != 0.0f) {
        if (!is_free_buf0(solid, p + int3(int(sign(v.x)), 0, 0), n)) {
            v.x = 0.0f;
        }
    }
    if (v.y != 0.0f) {
        if (!is_free_buf0(solid, p + int3(0, int(sign(v.y)), 0), n)) {
            v.y = 0.0f;
        }
    }
    if (v.z != 0.0f) {
        if (!is_free_buf0(solid, p + int3(0, 0, int(sign(v.z))), n)) {
            v.z = 0.0f;
        }
    }
    return v;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float pressure_at_buf2(const device float* pressure, const device uint* solid, int3 p, int n, float middle) {
    if (is_free_buf0(solid, p, n)) {
        return pressure[cell_index(p, n)];
    }
    return middle;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Gas gas_at_buf3(const device Cell* cells, const device uint* solid, int3 p, int n) {
    if (!is_free_buf0(solid, p, n)) {
        return nothing();
    }
    Cell c = cells[cell_index(p, n)];
    return Gas{c.velocity, c.fields};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Gas between_buf4(const device Cell* cells, const device uint* solid, float3 place, int n) {
    float3 q = clamp(place, float3(0.0f), float3(float(n - 1)));
    int3 b = min(int3(int3(q)), int3(n - 2));
    float3 f = q - float3(float3(b));
    Gas gas = nothing();
    for (int k = 0, k_end1 = 2; k < k_end1; k++) {
        Gas a00 = gas_at_buf3(cells, solid, b + int3(0, 0, k), n);
        Gas a10 = gas_at_buf3(cells, solid, b + int3(1, 0, k), n);
        Gas a01 = gas_at_buf3(cells, solid, b + int3(0, 1, k), n);
        Gas a11 = gas_at_buf3(cells, solid, b + int3(1, 1, k), n);
        float4 v = mix(mix(a00.velocity, a10.velocity, f.x), mix(a01.velocity, a11.velocity, f.x), f.y);
        float4 w = mix(mix(a00.fields, a10.fields, f.x), mix(a01.fields, a11.fields, f.x), f.y);
        if (k == 0) {
            gas = Gas{v, w};
        } else {
            gas = Gas{mix(gas.velocity, v, f.z), mix(gas.fields, w, f.z)};
        }
    }
    return gas;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Cell* cells [[buffer(0)]], device Cell* moved [[buffer(1)]], const device uint* solid [[buffer(2)]], const device float* pressure [[buffer(3)]], device float* next_pressure [[buffer(4)]], device float* divergence [[buffer(5)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    int n = int(params.info.y);
    if (i >= uint(n * n * n)) {
        return;
    }
    uint mode = params.info.x;
    int3 p = int3(int(i) % n, (int(i) / n) % n, int(i) / (n * n));
    bool blocked = solid[i] != 0u;
    float size_ = params.box.w;
    if ((mode == 0u) || (blocked && ((mode == 1u) || (mode == 4u)))) {
        moved[i] = Cell{float4(0.0f), float4(0.0f)};
        return;
    }
    if (mode == 1u) {
        float tick = 1.0f / 60.0f;
        Gas old = between_buf4(cells, solid, float3(float3(p)) - cells[i].velocity.xyz * (tick / size_), n);
        float4 f = old.fields;
        float burnt = 0.0f;
        if (f.y >= params.fire.x) {
            burnt = min(f.z, f.z * params.fire.y * tick);
        }
        f.z = clamp((f.z - burnt) * params.stays.w, 0.0f, 16.0f);
        f.y = clamp((f.y + burnt * params.fire.z) * params.stays.z, 0.0f, 16.0f);
        f.x = clamp((f.x + burnt * params.fire.w) * params.stays.y, 0.0f, 16.0f);
        float most = params.lift.z;
        float3 rise = params.up.xyz * (params.lift.x * f.y - params.lift.y * f.x);
        float3 v = slower((old.velocity.xyz + (params.wind.xyz + rise) * tick) * params.stays.x, most);
        float3 place = params.box.xyz + (float3(float3(p)) + float3(0.5f)) * size_;
        for (int k = 0, k_end2 = int(params.info.z); k < k_end2; k++) {
            Source source = params.sources[k];
            float3 d = place - source.place.xyz;
            float q = dot(d, d) / (source.place.w * source.place.w);
            if (q >= 1.0f) {
                continue;
            }
            float weight = (1.0f - q) * source.push.w;
            f = float4(min(float3(16.0f), f.xyz + source.rates.xyz * weight), f.w);
            float far = length(d);
            float3 away = float3(0.0f);
            if (far > 1e-6f) {
                away = d * (source.rates.w / far);
            }
            v = slower(v + (source.push.xyz + away) * weight, most);
        }
        moved[i] = Cell{float4(along_walls_buf1(solid, v, p, n), old.velocity.w), f};
        return;
    }
    if (mode == 2u) {
        next_pressure[i] = 0.0f;
        float sum = 0.0f;
        if (!blocked) {
            sum = (gas_at_buf3(cells, solid, p + int3(1, 0, 0), n).velocity.x - gas_at_buf3(cells, solid, p - int3(1, 0, 0), n).velocity.x + gas_at_buf3(cells, solid, p + int3(0, 1, 0), n).velocity.y - gas_at_buf3(cells, solid, p - int3(0, 1, 0), n).velocity.y + gas_at_buf3(cells, solid, p + int3(0, 0, 1), n).velocity.z - gas_at_buf3(cells, solid, p - int3(0, 0, 1), n).velocity.z) / (2.0f * size_);
        }
        divergence[i] = sum;
        return;
    }
    if (mode == 3u) {
        float sum = 0.0f;
        int count = 0;
        if (!blocked) {
            for (int side = 0, side_end3 = 6; side < side_end3; side++) {
                int3 q = p;
                q[side / 2] = q[side / 2] + (2 * (side % 2) - 1);
                if (is_free_buf0(solid, q, n)) {
                    sum += pressure[cell_index(q, n)];
                    count += 1;
                }
            }
        }
        float next = 0.0f;
        if (count > 0) {
            next = (sum - divergence[i] * size_ * size_) / float(count);
        }
        next_pressure[i] = next;
        return;
    }
    if (mode == 4u) {
        Cell c = cells[i];
        float3 v = c.velocity.xyz;
        if (params.info.w != 0u) {
            float middle = pressure[i];
            float3 slope = float3(pressure_at_buf2(pressure, solid, p + int3(1, 0, 0), n, middle) - pressure_at_buf2(pressure, solid, p - int3(1, 0, 0), n, middle), pressure_at_buf2(pressure, solid, p + int3(0, 1, 0), n, middle) - pressure_at_buf2(pressure, solid, p - int3(0, 1, 0), n, middle), pressure_at_buf2(pressure, solid, p + int3(0, 0, 1), n, middle) - pressure_at_buf2(pressure, solid, p - int3(0, 0, 1), n, middle));
            v = slower(v - slope * (0.5f / size_), params.lift.z);
        }
        moved[i] = Cell{float4(along_walls_buf1(solid, v, p, n), c.velocity.w), c.fields};
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct Particle {
    float4 place;
    float4 velocity;
    float4 tint;
    float4 size_;
};

)"),
NEMI_MSL_SOURCE(R"(struct Couple {
    float4 box;
    float4 amount;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool finite(float3 v) {
    for (int k = 0, k_end1 = 3; k < k_end1; k++) {
        if (((as_type<uint>(v[k]) & 2147483647u) > 2139095039u) || (!(abs(v[k]) <= 1000000000000000.0f))) {
            return false;
        }
    }
    return true;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int cell_of(Particle particle, float4 box, int n) {
    if ((particle.place.w < 0.0f) || (particle.velocity.w <= 0.0f)) {
        return -1;
    }
    float3 q = (particle.place.xyz - box.xyz) / box.w;
    if (((((((!finite(q)) || (q.x < 0.0f)) || (q.y < 0.0f)) || (q.z < 0.0f)) || (q.x >= float(n))) || (q.y >= float(n))) || (q.z >= float(n))) {
        return -1;
    }
    return cell_index(int3(int3(q)), n);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Particle* particles [[buffer(0)]], const device Cell* cells [[buffer(1)]], device Cell* moved [[buffer(2)]], const device uint* solid [[buffer(3)]], device atomic_uint* counts [[buffer(4)]], constant Couple& couple [[buffer(8)]]) {
    uint i = id.x;
    int n = int(couple.info.y);
    if (couple.info.x == 1u) {
        if (i >= couple.info.z) {
            return;
        }
        Particle particle = particles[i];
        if (particle.place.w >= particle.velocity.w) {
            return;
        }
        int at = cell_of(particle, couple.box, n);
        if (at < 0) {
            return;
        }
        if (solid[at] == 0u) {
            atomic_fetch_add_explicit(&counts[at], 1u, memory_order_relaxed);
        }
        return;
    }
    if (i >= uint(n * n * n)) {
        return;
    }
    if (couple.info.x == 0u) {
        atomic_store_explicit(&counts[int(i)], 0u, memory_order_relaxed);
        return;
    }
    Cell c = cells[i];
    float4 f = c.fields;
    if (solid[i] == 0u) {
        f = float4(min(float3(16.0f), f.xyz + couple.amount.xyz * float(atomic_load_explicit(&counts[int(i)], memory_order_relaxed))), f.w);
    }
    moved[i] = Cell{c.velocity, f};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device Particle* particles [[buffer(0)]], const device Cell* cells [[buffer(1)]], const device uint* solid [[buffer(2)]], constant Couple& couple [[buffer(8)]]) {
    uint i = id.x;
    if (i >= couple.info.z) {
        return;
    }
    Particle particle = particles[i];
    int at = cell_of(particle, couple.box, int(couple.info.y));
    if (at < 0) {
        return;
    }
    if (solid[at] != 0u) {
        return;
    }
    float3 v = cells[at].velocity.xyz;
    if (!finite(v)) {
        return;
    }
    particles[i].velocity = float4(mix(particle.velocity.xyz, v, couple.amount.x), particle.velocity.w);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Gas {
    vec4 velocity;
    vec4 fields;
};
struct Cell {
    vec4 velocity;
    vec4 fields;
};
struct Source {
    vec4 place;
    vec4 rates;
    vec4 push;
};
struct Params {
    uvec4 info;
    vec4 box;
    vec4 stays;
    vec4 fire;
    vec4 lift;
    vec4 wind;
    vec4 up;
    Source sources[17];
};
layout(std430, binding = 0) readonly buffer Block0 { Cell b_cells[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { Cell b_moved[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_solid[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { float b_pressure[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { float b_next_pressure[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) buffer Block5 { float b_divergence[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(Gas nothing() {
    return Gas(vec4(0.0), vec4(0.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(int cell_index(ivec3 p, int n) {
    return ((((p.z * n) + p.y) * n) + p.x);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 slower(vec3 v_2, float most) {
    float speed = length(v_2);
    if ((speed > most)) {
        return (v_2 * (most / speed));
    }
    return v_2;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_free_buf0_(ivec3 p_1, int n_1) {
    if (((((((p_1.x < 0) || (p_1.y < 0)) || (p_1.z < 0)) || (p_1.x >= n_1)) || (p_1.y >= n_1)) || (p_1.z >= n_1))) {
        return false;
    }
    int _e24 = cell_index(p_1, n_1);
    uint _e26 = b_solid[_e24];
    return (_e26 == 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 along_walls_buf1_(vec3 from, ivec3 p_2, int n_2) {
    vec3 v_3 = vec3(0.0);
    v_3 = from;
    float _e5 = v_3.x;
    if ((_e5 != 0.0)) {
        float _e9 = v_3.x;
        bool _e16 = is_free_buf0_((p_2 + ivec3(int(sign(_e9)), 0, 0)), n_2);
        if (!(_e16)) {
            v_3.x = 0.0;
        }
    }
    float _e21 = v_3.y;
    if ((_e21 != 0.0)) {
        float _e25 = v_3.y;
        bool _e32 = is_free_buf0_((p_2 + ivec3(0, int(sign(_e25)), 0)), n_2);
        if (!(_e32)) {
            v_3.y = 0.0;
        }
    }
    float _e37 = v_3.z;
    if ((_e37 != 0.0)) {
        float _e41 = v_3.z;
        bool _e48 = is_free_buf0_((p_2 + ivec3(0, 0, int(sign(_e41)))), n_2);
        if (!(_e48)) {
            v_3.z = 0.0;
        }
    }
    vec3 _e52 = v_3;
    return _e52;
}

)"),
NEMI_COMPUTE_GLSL(R"(float pressure_at_buf2_(ivec3 p_3, int n_3, float middle) {
    bool _e3 = is_free_buf0_(p_3, n_3);
    if (_e3) {
        int _e5 = cell_index(p_3, n_3);
        float _e7 = b_pressure[_e5];
        return _e7;
    }
    return middle;
}

)"),
NEMI_COMPUTE_GLSL(R"(Gas gas_at_buf3_(ivec3 p_4, int n_4) {
    bool _e2 = is_free_buf0_(p_4, n_4);
    if (!(_e2)) {
        Gas _e4 = nothing();
        return _e4;
    }
    int _e6 = cell_index(p_4, n_4);
    Cell c = b_cells[_e6];
    return Gas(c.velocity, c.fields);
}

)"),
NEMI_COMPUTE_GLSL(R"(Gas between_buf4_(vec3 place, int n_5) {
    Gas gas = Gas(vec4(0.0), vec4(0.0));
    int k_1 = 0;
    vec3 q_1 = clamp(place, vec3(0.0), vec3(float((n_5 - 1))));
    ivec3 b = min(ivec3(ivec3(q_1)), ivec3((n_5 - 2)));
    vec3 f_2 = (q_1 - vec3(vec3(b)));
    Gas _e18 = nothing();
    gas = _e18;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e83 = k_1;
            k_1 = (_e83 + 1);
        }
        loop_init = false;
        int _e23 = k_1;
        if ((_e23 < 2)) {
        } else {
            break;
        }
        {
            int _e25 = k_1;
            Gas _e30 = gas_at_buf3_((b + ivec3(0, 0, _e25)), n_5);
            int _e31 = k_1;
            Gas _e36 = gas_at_buf3_((b + ivec3(1, 0, _e31)), n_5);
            int _e37 = k_1;
            Gas _e42 = gas_at_buf3_((b + ivec3(0, 1, _e37)), n_5);
            int _e43 = k_1;
            Gas _e48 = gas_at_buf3_((b + ivec3(1, 1, _e43)), n_5);
            vec4 v_5 = mix(mix(_e30.velocity, _e36.velocity, f_2.x), mix(_e42.velocity, _e48.velocity, f_2.x), f_2.y);
            vec4 w = mix(mix(_e30.fields, _e36.fields, f_2.x), mix(_e42.fields, _e48.fields, f_2.x), f_2.y);
            int _e69 = k_1;
            if ((_e69 == 0)) {
                gas = Gas(v_5, w);
            } else {
                vec4 _e74 = gas.velocity;
                vec4 _e78 = gas.fields;
                gas = Gas(mix(_e74, v_5, f_2.z), mix(_e78, w, f_2.z));
            }
        }
    }
    Gas _e85 = gas;
    return _e85;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec4 f = vec4(0.0);
    float burnt = 0.0;
    vec3 v = vec3(0.0);
    int k = 0;
    vec3 away = vec3(0.0);
    float sum = 0.0;
    float sum_1 = 0.0;
    int count = 0;
    int side = 0;
    ivec3 q = ivec3(0);
    float next = 0.0;
    vec3 v_1 = vec3(0.0);
    uint i = id.x;
    uint _e5 = b_params.info.y;
    int n_7 = int(_e5);
    if ((i >= uint(((n_7 * n_7) * n_7)))) {
        return;
    }
    uint mode = b_params.info.x;
    int _e15 = int(i);
    int _e18 = (int(i) / n_7);
    ivec3 p_5 = ivec3((_e15 - n_7 * (_e15 / n_7)), (_e18 - n_7 * (_e18 / n_7)), (int(i) / (n_7 * n_7)));
    uint _e26 = b_solid[i];
    bool blocked = (_e26 != 0u);
    float size = b_params.box.w;
    if (((mode == 0u) || (blocked && ((mode == 1u) || (mode == 4u))))) {
        b_moved[i] = Cell(vec4(0.0), vec4(0.0));
        return;
    }
    if ((mode == 1u)) {
        vec4 _e57 = b_cells[i].velocity;
        Gas _e62 = between_buf4_((vec3(vec3(p_5)) - (_e57.xyz * (0.016666668 / size))), n_7);
        f = _e62.fields;
        float _e68 = f.y;
        float _e72 = b_params.fire.x;
        if ((_e68 >= _e72)) {
            float _e75 = f.z;
            float _e77 = f.z;
            float _e81 = b_params.fire.y;
            burnt = min(_e75, ((_e77 * _e81) * 0.016666668));
        }
        float _e87 = f.z;
        float _e88 = burnt;
        float _e93 = b_params.stays.w;
        f.z = clamp(((_e87 - _e88) * _e93), 0.0, 16.0);
        float _e100 = f.y;
        float _e101 = burnt;
        float _e105 = b_params.fire.z;
        float _e111 = b_params.stays.z;
        f.y = clamp(((_e100 + (_e101 * _e105)) * _e111), 0.0, 16.0);
        float _e118 = f.x;
        float _e119 = burnt;
        float _e123 = b_params.fire.w;
        float _e129 = b_params.stays.y;
        f.x = clamp(((_e118 + (_e119 * _e123)) * _e129), 0.0, 16.0);
        float most_1 = b_params.lift.z;
        vec4 _e140 = b_params.up;
        float _e145 = b_params.lift.x;
        float _e147 = f.y;
        float _e152 = b_params.lift.y;
        float _e154 = f.x;
        vec3 rise = (_e140.xyz * ((_e145 * _e147) - (_e152 * _e154)));
        vec4 _e162 = b_params.wind;
        float _e170 = b_params.stays.x;
        vec3 _e172 = slower(((_e62.velocity.xyz + ((_e162.xyz + rise) * 0.016666668)) * _e170), most_1);
        v = _e172;
        vec4 _e176 = b_params.box;
        vec3 place_1 = (_e176.xyz + ((vec3(vec3(p_5)) + vec3(0.5)) * size));
        uint _e188 = b_params.info.z;
        int k_end2_ = int(_e188);
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e247 = k;
                k = (_e247 + 1);
            }
            loop_init_2 = false;
            int _e192 = k;
            if ((_e192 < k_end2_)) {
            } else {
                break;
            }
            {
                int _e196 = k;
                Source source = b_params.sources[_e196];
                vec3 d = (place_1 - source.place.xyz);
                float q_3 = (dot(d, d) / (source.place.w * source.place.w));
                if ((q_3 >= 1.0)) {
                    continue;
                }
                float weight = ((1.0 - q_3) * source.push.w);
                vec4 _e218 = f;
                float _e226 = f.w;
                f = vec4(min(vec3(16.0), (_e218.xyz + (source.rates.xyz * weight))), _e226);
                float far = length(d);
                away = vec3(0.0);
                if ((far > 1e-6)) {
                    away = (d * (source.rates.w / far));
                }
                vec3 _e238 = v;
                vec3 _e241 = away;
                vec3 _e245 = slower((_e238 + ((source.push.xyz + _e241) * weight)), most_1);
                v = _e245;
            }
        }
        vec3 _e251 = v;
        vec3 _e252 = along_walls_buf1_(_e251, p_5, n_7);
        vec4 _e256 = f;
        b_moved[i] = Cell(vec4(_e252, _e62.velocity.w), _e256);
        return;
    }
    if ((mode == 2u)) {
        b_next_pressure[i] = 0.0;
        if (!(blocked)) {
            Gas _e271 = gas_at_buf3_((p_5 + ivec3(1, 0, 0)), n_7);
            Gas _e279 = gas_at_buf3_((p_5 - ivec3(1, 0, 0)), n_7);
            Gas _e288 = gas_at_buf3_((p_5 + ivec3(0, 1, 0)), n_7);
            Gas _e297 = gas_at_buf3_((p_5 - ivec3(0, 1, 0)), n_7);
            Gas _e306 = gas_at_buf3_((p_5 + ivec3(0, 0, 1)), n_7);
            Gas _e315 = gas_at_buf3_((p_5 - ivec3(0, 0, 1)), n_7);
            sum = ((((((_e271.velocity.x - _e279.velocity.x) + _e288.velocity.y) - _e297.velocity.y) + _e306.velocity.z) - _e315.velocity.z) / (2.0 * size));
        }
        float _e324 = sum;
        b_divergence[i] = _e324;
        return;
    }
    if ((mode == 3u)) {
        if (!(blocked)) {
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e368 = side;
                    side = (_e368 + 1);
                }
                loop_init_3 = false;
                int _e335 = side;
                if ((_e335 < 6)) {
                } else {
                    break;
                }
                {
                    q = p_5;
                    int _e338 = side;
                    int _e342 = side;
                    int _e346 = q[(_e342 / 2)];
                    int _e347 = side;
                    q[(_e338 / 2)] = (_e346 + ((2 * (_e347 - 2 * (_e347 / 2))) - 1));
                    ivec3 _e355 = q;
                    bool _e356 = is_free_buf0_(_e355, n_7);
                    if (_e356) {
                        float _e357 = sum_1;
                        ivec3 _e359 = q;
                        int _e360 = cell_index(_e359, n_7);
                        float _e362 = b_pressure[_e360];
                        sum_1 = (_e357 + _e362);
                        int _e364 = count;
                        count = (_e364 + 1);
                    }
                }
            }
        }
        int _e372 = count;
        if ((_e372 > 0)) {
            float _e375 = sum_1;
            float _e378 = b_divergence[i];
            int _e382 = count;
            next = ((_e375 - ((_e378 * size) * size)) / float(_e382));
        }
        float _e387 = next;
        b_next_pressure[i] = _e387;
        return;
    }
    if ((mode == 4u)) {
        Cell c_1 = b_cells[i];
        v_1 = c_1.velocity.xyz;
        uint _e399 = b_params.info.w;
        if ((_e399 != 0u)) {
            float middle_1 = b_pressure[i];
            float _e410 = pressure_at_buf2_((p_5 + ivec3(1, 0, 0)), n_7, middle_1);
            float _e416 = pressure_at_buf2_((p_5 - ivec3(1, 0, 0)), n_7, middle_1);
            float _e423 = pressure_at_buf2_((p_5 + ivec3(0, 1, 0)), n_7, middle_1);
            float _e429 = pressure_at_buf2_((p_5 - ivec3(0, 1, 0)), n_7, middle_1);
            float _e436 = pressure_at_buf2_((p_5 + ivec3(0, 0, 1)), n_7, middle_1);
            float _e442 = pressure_at_buf2_((p_5 - ivec3(0, 0, 1)), n_7, middle_1);
            vec3 slope = vec3((_e410 - _e416), (_e423 - _e429), (_e436 - _e442));
            vec3 _e445 = v_1;
            float _e453 = b_params.lift.z;
            vec3 _e454 = slower((_e445 - (slope * (0.5 / size))), _e453);
            v_1 = _e454;
        }
        vec3 _e457 = v_1;
        vec3 _e458 = along_walls_buf1_(_e457, p_5, n_7);
        b_moved[i] = Cell(vec4(_e458, c_1.velocity.w), c_1.fields);
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Cell {
    vec4 velocity;
    vec4 fields;
};
struct Particle {
    vec4 place;
    vec4 velocity;
    vec4 tint;
    vec4 size;
};
struct Couple {
    vec4 box;
    vec4 amount;
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { Particle b_particles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Cell b_cells[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { Cell b_moved[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { uint b_solid[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { uint b_counts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Couple b_couple; };

)"),
NEMI_COMPUTE_GLSL(R"(bool finite(vec3 v_4) {
    int k_2 = 0;
    bool local = false;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e26 = k_2;
            k_2 = (_e26 + 1);
        }
        loop_init = false;
        int _e4 = k_2;
        if ((_e4 < 3)) {
        } else {
            break;
        }
        {
            int _e6 = k_2;
            if (!(((floatBitsToUint(v_4[_e6]) & 2147483647u) > 2139095039u))) {
                int _e16 = k_2;
                local = !((abs(v_4[_e16]) <= 1000000000000000.0));
            } else {
                local = true;
            }
            bool _e23 = local;
            if (_e23) {
                return false;
            }
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(int cell_of(Particle particle, vec4 box, int n_6) {
    if (((particle.place.w < 0.0) || (particle.velocity.w <= 0.0))) {
        return -1;
    }
    vec3 q_1 = ((particle.place.xyz - box.xyz) / vec3(box.w));
    bool _e20 = finite(q_1);
    if (((((((!(_e20) || (q_1.x < 0.0)) || (q_1.y < 0.0)) || (q_1.z < 0.0)) || (q_1.x >= float(n_6))) || (q_1.y >= float(n_6))) || (q_1.z >= float(n_6)))) {
        return -1;
    }
    int _e49 = cell_index(ivec3(ivec3(q_1)), n_6);
    return _e49;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    vec4 f_1 = vec4(0.0);
    Couple couple = b_couple;
    uint i = id_1.x;
    int n_7 = int(couple.info.y);
    if ((couple.info.x == 1u)) {
        if ((i >= couple.info.z)) {
            return;
        }
        Particle particle_1 = b_particles[i];
        if ((particle_1.place.w >= particle_1.velocity.w)) {
            return;
        }
        int _e23 = cell_of(particle_1, couple.box, n_7);
        if ((_e23 < 0)) {
            return;
        }
        uint _e28 = b_solid[_e23];
        if ((_e28 == 0u)) {
            uint _e34 = atomicAdd(b_counts[_e23], 1u);
        }
        return;
    }
    if ((i >= uint(((n_7 * n_7) * n_7)))) {
        return;
    }
    if ((couple.info.x == 0u)) {
        atomicExchange(b_counts[int(i)], 0u);
        return;
    }
    Cell c = b_cells[i];
    f_1 = c.fields;
    uint _e54 = b_solid[i];
    if ((_e54 == 0u)) {
        vec4 _e59 = f_1;
        uint _e66 = b_counts[int(i)];
        float _e72 = f_1.w;
        f_1 = vec4(min(vec3(16.0), (_e59.xyz + (couple.amount.xyz * float(_e66)))), _e72);
    }
    vec4 _e77 = f_1;
    b_moved[i] = Cell(c.velocity, _e77);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Cell {
    vec4 velocity;
    vec4 fields;
};
struct Particle {
    vec4 place;
    vec4 velocity;
    vec4 tint;
    vec4 size;
};
struct Couple {
    vec4 box;
    vec4 amount;
    uvec4 info;
};
layout(std430, binding = 0) buffer Block0 { Particle b_particles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    Couple couple = b_couple;
    uint i = id_2.x;
    if ((i >= couple.info.z)) {
        return;
    }
    Particle particle_1 = b_particles[i];
    int _e14 = cell_of(particle_1, couple.box, int(couple.info.y));
    if ((_e14 < 0)) {
        return;
    }
    uint _e19 = b_solid[_e14];
    if ((_e19 != 0u)) {
        return;
    }
    vec4 _e25 = b_cells[_e14].velocity;
    vec3 v_5 = _e25.xyz;
    bool _e27 = finite(v_5);
    if (!(_e27)) {
        return;
    }
    b_particles[i].velocity = vec4(mix(particle_1.velocity.xyz, v_5, couple.amount.x), particle_1.velocity.w);
    return;
}

)")};

inline Kernel flow() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}), 6};
}

inline Kernel fromParticles() {
    return {joined(kMetal, {0, 14, 2, 15, 16, 6, 17, 18}),
            joined(kGlsl, {0, 17, 18, 19, 20, 21, 22, 9, 23, 24, 25}), 5};
}

inline Kernel toParticles() {
    return {joined(kMetal, {0, 14, 2, 15, 16, 6, 17, 19}),
            joined(kGlsl, {0, 26, 18, 3, 22, 9, 23, 24, 27}), 3};
}

} // namespace nemi::compute::gas
