// Made by tools/fledge/shaders.py from packed_bvh.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::packed_bvh {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S2_Hit {
    bool hit;
    float t;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Item {
    float4 low;
    float4 high;
    uint4 info;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float step_of(uint exponents, uint axis) {
    return as_type<float>((((exponents >> (8u * axis)) & 255u) - 1u) << 23);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Hit miss() {
    return S2_Hit{false, 0.0f};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Hit at(float t) {
    return S2_Hit{true, t};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Hit slab_enter(float3 o, float3 d, float3 low, float3 high, float from, float to) {
    float near = from;
    float far = to;
    for (int a = 0, a_end1 = 3; a < a_end1; a++) {
        if (!(low[a] <= high[a])) {
            return miss();
        }
        if (d[a] == 0.0f) {
            if ((o[a] < low[a]) || (o[a] > high[a])) {
                return miss();
            }
            continue;
        }
        float t1 = (low[a] - o[a]) / d[a];
        float t2 = (high[a] - o[a]) / d[a];
        near = max(near, min(t1, t2));
        far = min(far, max(t1, t2));
    }
    if (!(near <= far)) {
        return miss();
    }
    return at(near);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float side_buf0(const device uint* nodes, uint at_var, uint slot) {
    return float((nodes[at_var + (slot >> 2)] >> (8u * (slot & 3u))) & 255u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Hit enter_buf1(const device uint* nodes, uint node, uint slot, float4 o, float4 d, float to) {
    float3 origin = float3(as_type<float>(nodes[node]), as_type<float>(nodes[node + 1u]), as_type<float>(nodes[node + 2u]));
    uint e = nodes[node + 3u];
    float3 size_ = float3(step_of(e, uint(0)), step_of(e, uint(1)), step_of(e, uint(2)));
    float3 low = float3(side_buf0(nodes, node + 8u, slot), side_buf0(nodes, node + 10u, slot), side_buf0(nodes, node + 12u, slot));
    float3 high = float3(side_buf0(nodes, node + 14u, slot), side_buf0(nodes, node + 16u, slot), side_buf0(nodes, node + 18u, slot));
    return slab_enter(o.xyz, d.xyz, origin + low * size_, origin + high * size_, o.w, to);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint about_buf2(const device uint* nodes, uint node, uint slot) {
    return (nodes[(node + 6u) + (slot >> 2)] >> (8u * (slot & 3u))) & 255u;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* nodes [[buffer(0)]], const device S1_Item* entries [[buffer(1)]], const device Ray* rays [[buffer(2)]], device uint2* hits [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    float4 o = rays[i].origin;
    float4 d = rays[i].way;
    uint best = uint(4294967295u);
    float best_t = d.w;
    uint2 waiting[32];
    for (int i_2 = 0; i_2 < 32; i_2++) { waiting[i_2] = uint2(0u); }
    uint depth = uint(0);
    uint cur = uint(0);
    bool more = params.info.z > 0u;
    bool wrong = false;
    for (int step_ = 0, step__end3 = (int(params.info.z) + 1); step_ < step__end3; step_++) {
        if (!more) {
            break;
        }
        uint node = cur * 20u;
        uint inner = nodes[node + 3u] >> 24;
        uint into = uint(0);
        for (int k = 0, k_end4 = 8; k < k_end4; k++) {
            uint slot = uint(k);
            uint what = about_buf2(nodes, node, slot);
            uint count = (what >> 5) & 3u;
            bool deeper = ((inner >> slot) & 1u) != 0u;
            if ((!deeper) && (count == 0u)) {
                continue;
            }
            if ((what & 128u) == 0u) {
                if (!enter_buf1(nodes, node, slot, o, d, best_t).hit) {
                    continue;
                }
            }
            if (deeper) {
                into = into | (1u << slot);
                continue;
            }
            for (int n = 0, n_end5 = int(count); n < n_end5; n++) {
                uint e = (nodes[node + 5u] + (what & 31u)) + uint(n);
                if (e >= params.info.y) {
                    wrong = true;
                    break;
                }
                S2_Hit hit = slab_enter(o.xyz, d.xyz, entries[e].low.xyz, entries[e].high.xyz, o.w, best_t);
                uint number = entries[e].info.x;
                if (hit.hit && (((best == 4294967295u) || (hit.t < best_t)) || ((hit.t == best_t) && (number < best)))) {
                    best = number;
                    best_t = hit.t;
                }
            }
        }
        if (into != 0u) {
            if (depth >= 32u) {
                wrong = true;
                break;
            }
            waiting[depth] = uint2(cur, into);
            depth = depth + 1u;
        }
        more = false;
        while ((depth > 0u) && (!more)) {
            uint2 last = waiting[depth - 1u];
            uint parent = last.x * 20u;
            uint mask = last.y;
            uint pick = uint(8);
            float pick_t = 0.0f;
            for (int k = 0, k_end6 = 8; k < k_end6; k++) {
                uint slot = uint(k);
                if (((mask >> slot) & 1u) == 0u) {
                    continue;
                }
                float t = o.w;
                if ((about_buf2(nodes, parent, slot) & 128u) == 0u) {
                    S2_Hit hit = enter_buf1(nodes, parent, slot, o, d, best_t);
                    if (!hit.hit) {
                        mask = mask & (~(1u << slot));
                        continue;
                    }
                    t = hit.t;
                }
                if ((pick == 8u) || (t < pick_t)) {
                    pick = slot;
                    pick_t = t;
                }
            }
            if (pick == 8u) {
                depth = depth - 1u;
                continue;
            }
            mask = mask & (~(1u << pick));
            cur = nodes[parent + 4u] + popcount((nodes[parent + 3u] >> 24) & ((1u << pick) - 1u));
            if (mask != 0u) {
                waiting[depth - 1u] = uint2(last.x, mask);
            } else {
                depth = depth - 1u;
            }
            if (cur >= params.info.z) {
                wrong = true;
                break;
            }
            more = true;
        }
        if (wrong) {
            break;
        }
    }
    if (wrong || more) {
        hits[i] = uint2(4294967294u, 0u);
    } else {
        hits[i] = uint2(best, select(as_type<uint>(best_t), uint(0), best == 4294967295u));
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S2_Hit {
    bool hit;
    float t;
};
struct S1_Item {
    vec4 low;
    vec4 high;
    uvec4 info;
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
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { S1_Item b_entries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { Ray b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uvec2 b_hits[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(float step_of(uint exponents, uint axis) {
    return uintBitsToFloat(((((exponents >> uint((8u * axis))) & 255u) - 1u) << 23u));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Hit miss() {
    return S2_Hit(false, 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Hit slab_enter(vec3 o, vec3 d, vec3 low, vec3 high, float from, float to) {
    float near = 0.0;
    float far = 0.0;
    int a = 0;
    bool local_1 = false;
    near = from;
    far = to;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e63 = a;
            a = (_e63 + 1);
        }
        loop_init = false;
        int _e11 = a;
        if ((_e11 < 3)) {
        } else {
            break;
        }
        {
            int _e13 = a;
            int _e15 = a;
            if (!((low[_e13] <= high[_e15]))) {
                S2_Hit _e19 = miss();
                return _e19;
            }
            int _e20 = a;
            if ((d[_e20] == 0.0)) {
                int _e24 = a;
                int _e26 = a;
                if (!((o[_e24] < low[_e26]))) {
                    int _e32 = a;
                    int _e34 = a;
                    local_1 = (o[_e32] > high[_e34]);
                } else {
                    local_1 = true;
                }
                bool _e38 = local_1;
                if (_e38) {
                    S2_Hit _e39 = miss();
                    return _e39;
                }
                continue;
            }
            int _e40 = a;
            int _e42 = a;
            int _e45 = a;
            float t1_ = ((low[_e40] - o[_e42]) / d[_e45]);
            int _e48 = a;
            int _e50 = a;
            int _e53 = a;
            float t2_ = ((high[_e48] - o[_e50]) / d[_e53]);
            float _e56 = near;
            near = max(_e56, min(t1_, t2_));
            float _e59 = far;
            far = min(_e59, max(t1_, t2_));
        }
    }
    float _e65 = near;
    float _e66 = far;
    if (!((_e65 <= _e66))) {
        S2_Hit _e69 = miss();
        return _e69;
    }
    float t_2_ = near;
    return S2_Hit(true, t_2_);
}

)"),
NEMI_COMPUTE_GLSL(R"(float side_buf0_(uint at_var, uint slot) {
    uint _e7 = b_nodes[(at_var + (slot >> 2u))];
    return float(((_e7 >> uint((8u * (slot & 3u)))) & 255u));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Hit enter_buf1_(uint node, uint slot_1, vec4 o_1, vec4 d_1, float to_1) {
    uint _e7 = b_nodes[node];
    uint _e13 = b_nodes[(node + 1u)];
    uint _e19 = b_nodes[(node + 2u)];
    vec3 origin = vec3(uintBitsToFloat(_e7), uintBitsToFloat(_e13), uintBitsToFloat(_e19));
    uint e = b_nodes[(node + 3u)];
    float _e28 = step_of(e, 0u);
    float _e30 = step_of(e, 1u);
    float _e32 = step_of(e, 2u);
    vec3 size = vec3(_e28, _e30, _e32);
    float _e36 = side_buf0_((node + 8u), slot_1);
    float _e39 = side_buf0_((node + 10u), slot_1);
    float _e42 = side_buf0_((node + 12u), slot_1);
    vec3 low_1 = vec3(_e36, _e39, _e42);
    float _e46 = side_buf0_((node + 14u), slot_1);
    float _e49 = side_buf0_((node + 16u), slot_1);
    float _e52 = side_buf0_((node + 18u), slot_1);
    vec3 high_1 = vec3(_e46, _e49, _e52);
    S2_Hit _e61 = slab_enter(o_1.xyz, d_1.xyz, (origin + (low_1 * size)), (origin + (high_1 * size)), o_1.w, to_1);
    return _e61;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint about_buf2_(uint node_1, uint slot_2) {
    uint _e9 = b_nodes[((node_1 + 6u) + (slot_2 >> 2u))];
    return ((_e9 >> uint((8u * (slot_2 & 3u)))) & 255u);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint best = 4294967295u;
    float best_t = 0.0;
    uvec2 waiting[32] = uvec2[32](uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u));
    uint depth = 0u;
    uint cur = 0u;
    bool more = false;
    bool wrong = false;
    int step_ = 0;
    uint into = 0u;
    int k = 0;
    int n = 0;
    bool local = false;
    uint mask = 0u;
    uint pick = 0u;
    float pick_t = 0.0;
    int k_1 = 0;
    float t = 0.0;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.x)) {
        return;
    }
    vec4 o_2 = b_rays[i].origin;
    vec4 d_2 = b_rays[i].way;
    best_t = d_2.w;
    more = (params.info.z > 0u);
    int step_end4_ = (int(params.info.z) + 1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e354 = step_;
            step_ = (_e354 + 1);
        }
        loop_init_1 = false;
        int _e103 = step_;
        if ((_e103 < step_end4_)) {
        } else {
            break;
        }
        {
            bool _e105 = more;
            if (!(_e105)) {
                break;
            }
            uint _e107 = cur;
            uint node_2 = (_e107 * 20u);
            uint _e114 = b_nodes[(node_2 + 3u)];
            uint inner = (_e114 >> 24u);
            into = 0u;
            k = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e218 = k;
                    k = (_e218 + 1);
                }
                loop_init_2 = false;
                int _e122 = k;
                if ((_e122 < 8)) {
                } else {
                    break;
                }
                {
                    int _e124 = k;
                    uint slot_3 = uint(_e124);
                    uint _e126 = about_buf2_(node_2, slot_3);
                    uint count = ((_e126 >> 5u) & 3u);
                    bool deeper = (((inner >> uint(slot_3)) & 1u) != 0u);
                    if ((!(deeper) && (count == 0u))) {
                        continue;
                    }
                    if (((_e126 & 128u) == 0u)) {
                        float _e145 = best_t;
                        S2_Hit _e146 = enter_buf1_(node_2, slot_3, o_2, d_2, _e145);
                        if (!(_e146.hit)) {
                            continue;
                        }
                    }
                    if (deeper) {
                        uint _e149 = into;
                        into = (_e149 | (1u << uint(slot_3)));
                        continue;
                    }
                    int n_end6_ = int(count);
                    n = 0;
                    bool loop_init_3 = true;
                    while(true) {
                        if (!loop_init_3) {
                            int _e215 = n;
                            n = (_e215 + 1);
                        }
                        loop_init_3 = false;
                        int _e157 = n;
                        if ((_e157 < n_end6_)) {
                        } else {
                            break;
                        }
                        {
                            uint _e163 = b_nodes[(node_2 + 5u)];
                            int _e167 = n;
                            uint e_1 = ((_e163 + (_e126 & 31u)) + uint(_e167));
                            if ((e_1 >= params.info.y)) {
                                wrong = true;
                                break;
                            }
                            vec4 _e179 = b_entries[e_1].low;
                            vec4 _e184 = b_entries[e_1].high;
                            float _e187 = best_t;
                            S2_Hit _e188 = slab_enter(o_2.xyz, d_2.xyz, _e179.xyz, _e184.xyz, o_2.w, _e187);
                            uint number = b_entries[e_1].info.x;
                            if (_e188.hit) {
                                uint _e197 = best;
                                float _e201 = best_t;
                                float _e205 = best_t;
                                uint _e207 = best;
                                local = (((_e197 == 4294967295u) || (_e188.t < _e201)) || ((_e188.t == _e205) && (number < _e207)));
                            } else {
                                local = false;
                            }
                            bool _e212 = local;
                            if (_e212) {
                                best = number;
                                best_t = _e188.t;
                            }
                        }
                    }
                }
            }
            uint _e220 = into;
            if ((_e220 != 0u)) {
                uint _e223 = depth;
                if ((_e223 >= 32u)) {
                    wrong = true;
                    break;
                }
                uint _e227 = depth;
                uint _e229 = cur;
                uint _e230 = into;
                waiting[_e227] = uvec2(_e229, _e230);
                uint _e232 = depth;
                depth = (_e232 + 1u);
            }
            more = false;
            while(true) {
                uint _e236 = depth;
                bool _e239 = more;
                if (((_e236 > 0u) && !(_e239))) {
                } else {
                    break;
                }
                {
                    uint _e242 = depth;
                    uvec2 last = waiting[(_e242 - 1u)];
                    uint parent = (last.x * 20u);
                    mask = last.y;
                    pick = 8u;
                    pick_t = 0.0;
                    k_1 = 0;
                    bool loop_init_4 = true;
                    while(true) {
                        if (!loop_init_4) {
                            int _e297 = k_1;
                            k_1 = (_e297 + 1);
                        }
                        loop_init_4 = false;
                        int _e259 = k_1;
                        if ((_e259 < 8)) {
                        } else {
                            break;
                        }
                        {
                            int _e261 = k_1;
                            uint slot_4 = uint(_e261);
                            uint _e263 = mask;
                            if ((((_e263 >> uint(slot_4)) & 1u) == 0u)) {
                                continue;
                            }
                            t = o_2.w;
                            uint _e272 = about_buf2_(parent, slot_4);
                            if (((_e272 & 128u) == 0u)) {
                                float _e277 = best_t;
                                S2_Hit _e278 = enter_buf1_(parent, slot_4, o_2, d_2, _e277);
                                if (!(_e278.hit)) {
                                    uint _e281 = mask;
                                    mask = (_e281 & ~((1u << uint(slot_4))));
                                    continue;
                                }
                                t = _e278.t;
                            }
                            uint _e288 = pick;
                            float _e291 = t;
                            float _e292 = pick_t;
                            if (((_e288 == 8u) || (_e291 < _e292))) {
                                pick = slot_4;
                                float _e295 = t;
                                pick_t = _e295;
                            }
                        }
                    }
                    uint _e299 = pick;
                    if ((_e299 == 8u)) {
                        uint _e302 = depth;
                        depth = (_e302 - 1u);
                        continue;
                    }
                    uint _e305 = mask;
                    uint _e307 = pick;
                    mask = (_e305 & ~((1u << uint(_e307))));
                    uint _e316 = b_nodes[(parent + 4u)];
                    uint _e321 = b_nodes[(parent + 3u)];
                    uint _e325 = pick;
                    cur = (_e316 + uint(bitCount(((_e321 >> 24u) & ((1u << uint(_e325)) - 1u)))));
                    uint _e333 = mask;
                    if ((_e333 != 0u)) {
                        uint _e336 = depth;
                        uint _e341 = mask;
                        waiting[(_e336 - 1u)] = uvec2(last.x, _e341);
                    } else {
                        uint _e343 = depth;
                        depth = (_e343 - 1u);
                    }
                    uint _e346 = cur;
                    if ((_e346 >= params.info.z)) {
                        wrong = true;
                        break;
                    }
                    more = true;
                }
            }
            bool _e352 = wrong;
            if (_e352) {
                break;
            }
        }
    }
    bool _e356 = wrong;
    bool _e357 = more;
    if ((_e356 || _e357)) {
        b_hits[i] = uvec2(4294967294u, 0u);
        return;
    } else {
        uint _e366 = best;
        float _e367 = best_t;
        uint _e370 = best;
        b_hits[i] = uvec2(_e366, ((_e370 == 4294967295u) ? 0u : floatBitsToUint(_e367)));
        return;
    }
}

)")};

inline Kernel firstHits() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}), 4};
}

} // namespace nemi::compute::packed_bvh
