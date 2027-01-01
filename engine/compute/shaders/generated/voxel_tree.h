// Made by tools/fledge/shaders.py from voxel_tree.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::voxel_tree {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Cell {
    uint level_;
    uint value;
    bool full;
};

)"),
NEMI_MSL_SOURCE(R"(struct Ray {
    float4 origin;
    float4 way;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Cell find_buf0(const device uint* nodes, const device uint* values, uint levels, int3 v) {
    uint node = uint(0);
    for (int l = 0, l_end1 = int(levels); l < l_end1; l++) {
        uint shift = (levels - 1u) - uint(l);
        uint c = (((uint(v.x) >> shift) & 1u) | (((uint(v.y) >> shift) & 1u) << 1)) | (((uint(v.z) >> shift) & 1u) << 2);
        uint bit = uint(1) << c;
        uint word = nodes[node];
        if ((word & bit) == 0u) {
            return Cell{uint(l) + 1u, uint(0), false};
        }
        uint child = (word >> 8) + popcount((word & 255u) & (bit - 1u));
        if ((uint(l) + 1u) == levels) {
            return Cell{levels, values[child], true};
        }
        node = child;
    }
    return Cell{uint(0), uint(0), false};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* nodes [[buffer(0)]], const device uint* values [[buffer(1)]], const device Ray* ways [[buffer(2)]], device uint4* hits [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    float3 o = ways[i].origin.xyz;
    float3 d = ways[i].way.xyz;
    float end = ways[i].way.w;
    int side = 1 << int(params.info.y);
    float near = ways[i].origin.w;
    float far = end;
    int axis = -1;
    bool ok = true;
    for (int a = 0, a_end2 = 3; a < a_end2; a++) {
        if (d[a] == 0.0f) {
            if ((o[a] < 0.0f) || (o[a] >= float(side))) {
                ok = false;
            }
            continue;
        }
        float t1 = (0.0f - o[a]) / d[a];
        float t2 = (float(side) - o[a]) / d[a];
        float enter = min(t1, t2);
        if (enter > near) {
            near = enter;
            axis = a;
        }
        far = min(far, max(t1, t2));
    }
    hits[i] = uint4(uint(4294967295u), uint(0), uint(0), uint(0));
    if (((!ok) || (!(near <= far))) || (near >= end)) {
        return;
    }
    float t = near;
    int3 v = int3(0);
    for (int a = 0, a_end3 = 3; a < a_end3; a++) {
        float x = o[a] + d[a] * t;
        int c = int(floor(x));
        if (a == axis) {
            c = select(side - 1, 0, d[a] > 0.0f);
        } else if ((d[a] < 0.0f) && (x == floor(x))) {
            c -= 1;
        }
        v[a] = clamp(c, 0, side - 1);
    }
    for (int step_ = 0, step__end4 = 4096; step_ < step__end4; step_++) {
        if (((min(v.x, min(v.y, v.z)) < 0) || (max(v.x, max(v.y, v.z)) >= side)) || (t > end)) {
            hits[i] = uint4(uint(4294967295u), uint(0), uint(0), uint(step_));
            return;
        }
        Cell cell = find_buf0(nodes, values, params.info.y, v);
        if (cell.full) {
            hits[i] = uint4((uint(v.x) | (uint(v.y) << 10)) | (uint(v.z) << 20), cell.value, as_type<uint>(t), uint(step_));
            return;
        }
        int size_ = 1 << int(params.info.y - cell.level_);
        int3 low = int3(v.x - (v.x % size_), v.y - (v.y % size_), v.z - (v.z % size_));
        float best = 3.4e38f;
        int out = 0;
        for (int a = 0, a_end5 = 3; a < a_end5; a++) {
            if (d[a] == 0.0f) {
                continue;
            }
            int bound = select(low[a], low[a] + size_, d[a] > 0.0f);
            float ta = (float(bound) - o[a]) / d[a];
            if (ta < best) {
                best = ta;
                out = a;
            }
        }
        t = max(t, best);
        for (int a = 0, a_end6 = 3; a < a_end6; a++) {
            if (a == out) {
                v[a] = select(low[a] - 1, low[a] + size_, d[a] > 0.0f);
            } else {
                v[a] = clamp(int(floor(o[a] + d[a] * t)), low[a], low[a] + size_ - 1);
            }
        }
    }
    hits[i] = uint4(uint(4294967295u), uint(0), uint(0), uint(4096 - 1));
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Cell {
    uint level;
    uint value;
    bool full;
};
struct Ray {
    vec4 origin;
    vec4 way;
};
struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_values[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { Ray b_ways[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uvec4 b_hits[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(Cell find_buf0_(uint levels, ivec3 v_1) {
    uint node = 0u;
    int l = 0;
    int l_end1_ = int(levels);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e75 = l;
            l = (_e75 + 1);
        }
        loop_init = false;
        int _e7 = l;
        if ((_e7 < l_end1_)) {
        } else {
            break;
        }
        {
            int _e11 = l;
            uint shift = ((levels - 1u) - uint(_e11));
            uint c_1 = ((((uint(v_1.x) >> uint(shift)) & 1u) | (((uint(v_1.y) >> uint(shift)) & 1u) << 1u)) | (((uint(v_1.z) >> uint(shift)) & 1u) << 2u));
            uint bit = (1u << uint(c_1));
            uint _e42 = node;
            uint word = b_nodes[_e42];
            if (((word & bit) == 0u)) {
                int _e48 = l;
                return Cell((uint(_e48) + 1u), 0u, false);
            }
            uint child = ((word >> 8u) + uint(bitCount(((word & 255u) & (bit - 1u)))));
            int _e64 = l;
            if (((uint(_e64) + 1u) == levels)) {
                uint _e71 = b_values[child];
                return Cell(levels, _e71, true);
            }
            node = child;
        }
    }
    return Cell(0u, 0u, false);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    float near = 0.0;
    float far = 0.0;
    int axis = -1;
    bool ok = true;
    int a = 0;
    bool local = false;
    float t = 0.0;
    ivec3 v = ivec3(0);
    int a_1 = 0;
    int c = 0;
    int step_ = 0;
    float best = 0.0;
    int out_ = 0;
    int a_2 = 0;
    int a_3 = 0;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.x)) {
        return;
    }
    vec4 _e10 = b_ways[i].origin;
    vec3 o = _e10.xyz;
    vec4 _e15 = b_ways[i].way;
    vec3 d = _e15.xyz;
    float end = b_ways[i].way.w;
    int side = (1 << uint(int(params.info.y)));
    float _e32 = b_ways[i].origin.w;
    near = _e32;
    far = end;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e84 = a;
            a = (_e84 + 1);
        }
        loop_init_1 = false;
        int _e42 = a;
        if ((_e42 < 3)) {
        } else {
            break;
        }
        {
            int _e44 = a;
            if ((d[_e44] == 0.0)) {
                int _e48 = a;
                if (!((o[_e48] < 0.0))) {
                    int _e55 = a;
                    local = (o[_e55] >= float(side));
                } else {
                    local = true;
                }
                bool _e60 = local;
                if (_e60) {
                    ok = false;
                }
                continue;
            }
            int _e62 = a;
            int _e66 = a;
            float t1_ = ((0.0 - o[_e62]) / d[_e66]);
            int _e70 = a;
            int _e73 = a;
            float t2_ = ((float(side) - o[_e70]) / d[_e73]);
            float enter = min(t1_, t2_);
            float _e77 = near;
            if ((enter > _e77)) {
                near = enter;
                int _e79 = a;
                axis = _e79;
            }
            float _e80 = far;
            far = min(_e80, max(t1_, t2_));
        }
    }
    b_hits[i] = uvec4(4294967295u, 0u, 0u, 0u);
    bool _e93 = ok;
    float _e95 = near;
    float _e96 = far;
    float _e100 = near;
    if (((!(_e93) || !((_e95 <= _e96))) || (_e100 >= end))) {
        return;
    }
    float _e103 = near;
    t = _e103;
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e152 = a_1;
            a_1 = (_e152 + 1);
        }
        loop_init_2 = false;
        int _e111 = a_1;
        if ((_e111 < 3)) {
        } else {
            break;
        }
        {
            int _e113 = a_1;
            int _e115 = a_1;
            float _e117 = t;
            float x = (o[_e113] + (d[_e115] * _e117));
            c = int(floor(x));
            int _e123 = a_1;
            int _e124 = axis;
            if ((_e123 == _e124)) {
                int _e128 = a_1;
                c = ((d[_e128] > 0.0) ? 0 : (side - 1));
            } else {
                int _e134 = a_1;
                if (((d[_e134] < 0.0) && (x == floor(x)))) {
                    int _e141 = c;
                    c = (_e141 - 1);
                }
            }
            int _e144 = a_1;
            int _e146 = c;
            v[_e144] = min(max(_e146, 0), (side - 1));
        }
    }
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e329 = step_;
            step_ = (_e329 + 1);
        }
        loop_init_3 = false;
        int _e157 = step_;
        if ((_e157 < 4096)) {
        } else {
            break;
        }
        {
            int _e160 = v.x;
            int _e162 = v.y;
            int _e164 = v.z;
            int _e170 = v.x;
            int _e172 = v.y;
            int _e174 = v.z;
            float _e179 = t;
            if ((((min(_e160, min(_e162, _e164)) < 0) || (max(_e170, max(_e172, _e174)) >= side)) || (_e179 > end))) {
                int _e187 = step_;
                b_hits[i] = uvec4(4294967295u, 0u, 0u, uint(_e187));
                return;
            }
            ivec3 _e192 = v;
            Cell _e193 = find_buf0_(params.info.y, _e192);
            if (_e193.full) {
                int _e198 = v.x;
                int _e201 = v.y;
                int _e207 = v.z;
                float _e213 = t;
                int _e215 = step_;
                b_hits[i] = uvec4(((uint(_e198) | (uint(_e201) << 10u)) | (uint(_e207) << 20u)), _e193.value, floatBitsToUint(_e213), uint(_e215));
                return;
            }
            int size = (1 << uint(int((params.info.y - _e193.level))));
            int _e227 = v.x;
            int _e229 = v.x;
            int _e233 = v.y;
            int _e235 = v.y;
            int _e239 = v.z;
            int _e241 = v.z;
            ivec3 low = ivec3((_e227 - (_e229 - size * (_e229 / size))), (_e233 - (_e235 - size * (_e235 / size))), (_e239 - (_e241 - size * (_e241 / size))));
            best = 3.4e38;
            out_ = 0;
            a_2 = 0;
            bool loop_init_4 = true;
            while(true) {
                if (!loop_init_4) {
                    int _e279 = a_2;
                    a_2 = (_e279 + 1);
                }
                loop_init_4 = false;
                int _e252 = a_2;
                if ((_e252 < 3)) {
                } else {
                    break;
                }
                {
                    int _e254 = a_2;
                    if ((d[_e254] == 0.0)) {
                        continue;
                    }
                    int _e258 = a_2;
                    int _e260 = a_2;
                    int _e263 = a_2;
                    int bound = ((d[_e263] > 0.0) ? (low[_e260] + size) : low[_e258]);
                    int _e269 = a_2;
                    int _e272 = a_2;
                    float ta = ((float(bound) - o[_e269]) / d[_e272]);
                    float _e275 = best;
                    if ((ta < _e275)) {
                        best = ta;
                        int _e277 = a_2;
                        out_ = _e277;
                    }
                }
            }
            float _e281 = t;
            float _e282 = best;
            t = max(_e281, _e282);
            a_3 = 0;
            bool loop_init_5 = true;
            while(true) {
                if (!loop_init_5) {
                    int _e326 = a_3;
                    a_3 = (_e326 + 1);
                }
                loop_init_5 = false;
                int _e287 = a_3;
                if ((_e287 < 3)) {
                } else {
                    break;
                }
                {
                    int _e289 = a_3;
                    int _e290 = out_;
                    if ((_e289 == _e290)) {
                        int _e292 = a_3;
                        int _e294 = a_3;
                        int _e298 = a_3;
                        int _e301 = a_3;
                        v[_e292] = ((d[_e301] > 0.0) ? (low[_e298] + size) : (low[_e294] - 1));
                    } else {
                        int _e306 = a_3;
                        int _e308 = a_3;
                        int _e310 = a_3;
                        float _e312 = t;
                        int _e317 = a_3;
                        int _e319 = a_3;
                        v[_e306] = min(max(int(floor((o[_e308] + (d[_e310] * _e312)))), low[_e317]), ((low[_e319] + size) - 1));
                    }
                }
            }
        }
    }
    b_hits[i] = uvec4(4294967295u, 0u, 0u, 4095u);
    return;
}

)")};

inline Kernel rays() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7}), 4};
}

} // namespace nemi::compute::voxel_tree
