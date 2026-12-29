// Made by tools/fledge/shaders.py from load_paths.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::load_paths {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint outside(int a, int low, int high) {
    if (a < low) {
        return uint(low - a);
    }
    if (a > high) {
        return uint(a - high);
    }
    return uint(0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint bits_above_16(uint a) {
    uint k = uint(0);
    while ((a >> k) >= 65536u) {
        k = k + 1u;
    }
    return k;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint none() {
    return uint(4294967295u);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device int4* chunks [[buffer(0)]], const device int4* requests [[buffer(1)]], device uint* hits [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    int4 low = chunks[i * 2u];
    int4 high = chunks[(i * 2u) + 1u];
    uint total = uint(0);
    for (int r = 0, r_end1 = int(params.info.y); r < r_end1; r++) {
        if (high.w != 1) {
            break;
        }
        int4 at = requests[r * 2];
        uint amount = uint(requests[r * 2 + 1].x);
        uint radius = uint(at.w);
        uint3 d = uint3(outside(at.x, low.x, high.x), outside(at.y, low.y, high.y), outside(at.z, low.z, high.z));
        if (((d.x >= radius) || (d.y >= radius)) || (d.z >= radius)) {
            continue;
        }
        uint r2 = radius * radius;
        uint d2 = ((d.x * d.x) + (d.y * d.y)) + (d.z * d.z);
        if (d2 >= r2) {
            continue;
        }
        uint k = bits_above_16(r2);
        uint part = min(uint(65535), (((r2 - d2) >> k) * 65535u) / (r2 >> k));
        uint raw = ((amount >> 16) * part) + (((amount & 65535u) * part) >> 16);
        uint hit = raw - min(raw, uint(low.w));
        total = total + min(hit, none() - total);
    }
    hits[i] = total;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* mass [[buffer(0)]], device uint* layer [[buffer(1)]], device uint* below [[buffer(2)]], device uint* load_ [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    layer[i] = select(none(), uint(0), (mass[i] >> 31) != 0u);
    below[i] = none();
    load_[i] = mass[i] & 2147483647u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint heights_at_buf0(const device uint* graph, Params params) {
    return params.info.w + graph[params.info.x];
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* graph [[buffer(0)]], device uint* layer [[buffer(1)]], device uint* below [[buffer(2)]], device atomic_uint* counter [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint now = params.info.z;
    uint own = layer[i];
    bool by_height = params.info.y != 0u;
    if (by_height) {
        if ((own == 0u) || ((own != none()) && (own > now))) {
            return;
        }
    } else if (own != none()) {
        return;
    }
    uint heights = heights_at_buf0(graph, params);
    for (int k = int(graph[i]), k_end1 = int(graph[i + 1u]); k < k_end1; k++) {
        uint j = graph[params.info.w + uint(k)];
        if (by_height) {
            if (((graph[heights + j] >= graph[heights + i]) || (layer[j] == none())) || (layer[j] < now)) {
                continue;
            }
        } else {
            if (layer[j] != now) {
                continue;
            }
            below[i] = j;
        }
        layer[i] = now + 1u;
        if (own == none()) {
            atomic_fetch_add_explicit(&counter[0], 1u, memory_order_relaxed);
        }
        return;
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool stands_on_buf0(const device uint* graph, const device uint* layer, uint heights, uint i, uint j) {
    return (graph[heights + j] < graph[heights + i]) && (layer[j] != none());
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint heights_at_buf1(const device uint* graph, Params params) {
    return params.info.w + graph[params.info.x];
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* graph [[buffer(0)]], const device uint* layer [[buffer(1)]], device uint* below [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    if ((layer[i] == 0u) || (layer[i] == none())) {
        return;
    }
    uint heights = heights_at_buf1(graph, params);
    for (int k = int(graph[i]), k_end1 = int(graph[i + 1u]); k < k_end1; k++) {
        uint j = graph[params.info.w + uint(k)];
        if (stands_on_buf0(graph, layer, heights, i, j)) {
            below[i] = j;
            return;
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* layer [[buffer(0)]], const device uint* below [[buffer(1)]], device atomic_uint* load_ [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    if (layer[i] != params.info.z) {
        return;
    }
    atomic_fetch_add_explicit(&load_[int(below[i])], atomic_load_explicit(&load_[int(i)], memory_order_relaxed), memory_order_relaxed);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool carries_buf1(const device uint* graph, const device uint* layer, Params params, uint heights, uint i, uint j) {
    if (params.info.y != 0u) {
        return stands_on_buf0(graph, layer, heights, i, j);
    }
    return (layer[j] + 1u) == params.info.z;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint heights_at_buf2(const device uint* graph, Params params) {
    return params.info.w + graph[params.info.x];
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* graph [[buffer(0)]], const device uint* layer [[buffer(1)]], device atomic_uint* load_ [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    if (layer[i] != params.info.z) {
        return;
    }
    uint heights = heights_at_buf2(graph, params);
    int first = int(graph[i]);
    int end = int(graph[i + 1u]);
    uint count = uint(0);
    for (int k = first, k_end1 = end; k < k_end1; k++) {
        if (carries_buf1(graph, layer, params, heights, i, graph[params.info.w + uint(k)])) {
            count = count + 1u;
        }
    }
    uint own = atomic_load_explicit(&load_[int(i)], memory_order_relaxed);
    uint part = own / count;
    uint rest = own % count;
    for (int k = first, k_end2 = end; k < k_end2; k++) {
        uint j = graph[params.info.w + uint(k)];
        if (carries_buf1(graph, layer, params, heights, i, j)) {
            atomic_fetch_add_explicit(&load_[int(j)], part + rest, memory_order_relaxed);
            rest = 0u;
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct S1_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide whole(uint low) {
    return S1_Wide{low, uint(0)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int cosine(int k) {
    int from_top = min(k & 15, 16 - (k & 15));
    int q = min(from_top, 8 - from_top);
    int c = 4096;
    if (q == 1) {
        c = 3784;
    } else if (q == 2) {
        c = 2896;
    } else if (q == 3) {
        c = 1567;
    } else if (q == 4) {
        c = 0;
    }
    return select(c, -c, from_top > 4);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide op_add(S1_Wide a, S1_Wide b) {
    uint low = a.low + b.low;
    return S1_Wide{low, (a.high + b.high) + select(uint(0), uint(1), low < a.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide product_u32(uint a, uint b) {
    uint a0 = a & 65535u;
    uint a1 = a >> 16;
    uint b0 = b & 65535u;
    uint b1 = b >> 16;
    uint p00 = a0 * b0;
    uint p01 = a0 * b1;
    uint p10 = a1 * b0;
    uint middle = ((p00 >> 16) + (p01 & 65535u)) + (p10 & 65535u);
    return S1_Wide{(p00 & 65535u) | (middle << 16), (((a1 * b1) + (p01 >> 16)) + (p10 >> 16)) + (middle >> 16)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide product(int a, int b) {
    S1_Wide p = product_u32(uint(a), uint(b));
    return S1_Wide{p.low, (p.high - select(uint(0), uint(b), a < 0)) - select(uint(0), uint(a), b < 0)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide ratio(S1_Wide a, uint b) {
    if (a.high == 0u) {
        return S1_Wide{a.low / b, uint(0)};
    }
    uint high = a.high / b;
    uint r = a.high % b;
    uint low = uint(0);
    for (int i = 0, i_end1 = 32; i < i_end1; i++) {
        uint k = uint(31 - i);
        uint carry = r >> 31;
        r = (r << 1) | ((a.low >> k) & 1u);
        if ((carry != 0u) || (r >= b)) {
            r = r - b;
            low = low | (uint(1) << k);
        }
    }
    return S1_Wide{low, high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_negative(S1_Wide a) {
    return int(a.high) < 0;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide op_sub(S1_Wide a, S1_Wide b) {
    return S1_Wide{a.low - b.low, (a.high - b.high) - select(uint(0), uint(1), a.low < b.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide op_neg(S1_Wide a) {
    return op_sub(whole(uint(0)), a);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide size(S1_Wide a) {
    if (is_negative(a)) {
        return op_neg(a);
    }
    return a;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide quotient(S1_Wide a, uint b) {
    S1_Wide q = ratio(size(a), b);
    if (is_negative(a)) {
        return op_neg(q);
    }
    return q;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* graph [[buffer(0)]], const device uint* layer [[buffer(1)]], const device uint* load_ [[buffer(2)]], device uint* bend [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint count = params.info.x;
    if (i >= count) {
        return;
    }
    uint base = params.info.w;
    uint heights = heights_at_buf1(graph, params);
    uint boxes = heights + count;
    uint own = load_[i];
    bend[i] = 0u;
    if (((layer[i] == 0u) || (layer[i] == none())) || (own == 0u)) {
        return;
    }
    int2 low = int2(int(graph[boxes + (i * 6u)]), int(graph[(boxes + (i * 6u)) + 2u]));
    int2 high = int2(int(graph[(boxes + (i * 6u)) + 3u]), int(graph[(boxes + (i * 6u)) + 5u]));
    int reach[16];
    for (int i_2 = 0; i_2 < 16; i_2++) { reach[i_2] = -2147483647; }
    S1_Wide sum_x = whole(uint(0));
    S1_Wide sum_z = whole(uint(0));
    uint supports = uint(0);
    for (int e = int(graph[i]), e_end3 = int(graph[i + 1u]); e < e_end3; e++) {
        uint j = graph[base + uint(e)];
        bool is_below = stands_on_buf0(graph, layer, heights, i, j);
        bool is_above = ((graph[heights + i] < graph[heights + j]) && (layer[j] != none())) && (layer[j] != 0u);
        if ((!is_below) && (!is_above)) {
            continue;
        }
        int2 other_low = int2(int(graph[boxes + (j * 6u)]), int(graph[(boxes + (j * 6u)) + 2u]));
        int2 other_high = int2(int(graph[(boxes + (j * 6u)) + 3u]), int(graph[(boxes + (j * 6u)) + 5u]));
        int2 a = clamp(max(low, other_low), low, high);
        int2 b = clamp(min(high, other_high), low, high);
        int2 from = min(a, b) * 2 - low - high;
        int2 to = max(a, b) * 2 - low - high;
        if (is_below) {
            supports = supports + 1u;
            for (int u = 0, u_end4 = 16; u < u_end4; u++) {
                int x = cosine(u);
                int z = cosine(u - 4);
                reach[u] = max(reach[u], max(from.x * x, to.x * x) + max(from.y * z, to.y * z));
            }
            continue;
        }
        uint parts = uint(0);
        uint first = none();
        for (int f = int(graph[j]), f_end5 = int(graph[j + 1u]); f < f_end5; f++) {
            uint m = graph[base + uint(f)];
            if (stands_on_buf0(graph, layer, heights, j, m)) {
                if (parts == 0u) {
                    first = m;
                }
                parts = parts + 1u;
            }
        }
        uint part = load_[j] / parts;
        if (i == first) {
            part = part + (load_[j] % parts);
        }
        sum_x = op_add(sum_x, product((from.x + to.x) >> 1, int(part)));
        sum_z = op_add(sum_z, product((from.y + to.y) >> 1, int(part)));
    }
    if (supports == 0u) {
        return;
    }
    int x = int(quotient(sum_x, own).low);
    int z = int(quotient(sum_z, own).low);
    int far = 0;
    for (int u = 0, u_end6 = 16; u < u_end6; u++) {
        far = max(far, x * cosine(u) + z * cosine(u - 4) - reach[u]);
    }
    if (far == 0) {
        return;
    }
    int thick = 2 * max(1, int(graph[(boxes + (i * 6u)) + 4u]) - int(graph[(boxes + (i * 6u)) + 1u]));
    S1_Wide q = ratio(product_u32(own, uint(far / 4096)), supports * uint(thick));
    bend[i] = min(q.low, uint(2147483647));
    if (q.high != 0u) {
        bend[i] = 2147483647u;
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { ivec4 b_chunks[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { ivec4 b_requests[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_hits[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uint outside(int a, int low, int high) {
    if ((a < low)) {
        return uint((low - a));
    }
    if ((a > high)) {
        return uint((a - high));
    }
    return 0u;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint bits_above_16_(uint a_1) {
    uint k_4 = 0u;
    while(true) {
        uint _e3 = k_4;
        if (((a_1 >> uint(_e3)) >= 65536u)) {
        } else {
            break;
        }
        {
            uint _e8 = k_4;
            k_4 = (_e8 + 1u);
        }
    }
    uint _e11 = k_4;
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint none() {
    return 4294967295u;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint total = 0u;
    int r = 0;
    Params params_5 = b_params;
    uint i_5 = id.x;
    if ((i_5 >= params_5.info.x)) {
        return;
    }
    ivec4 low_4 = b_chunks[(i_5 * 2u)];
    ivec4 high_2 = b_chunks[((i_5 * 2u) + 1u)];
    int r_end1_ = int(params_5.info.y);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e114 = r;
            r = (_e114 + 1);
        }
        loop_init_1 = false;
        int _e26 = r;
        if ((_e26 < r_end1_)) {
        } else {
            break;
        }
        {
            if ((high_2.w != 1)) {
                break;
            }
            int _e32 = r;
            ivec4 at = b_requests[(_e32 * 2)];
            int _e38 = r;
            int _e45 = b_requests[((_e38 * 2) + 1)].x;
            uint amount = uint(_e45);
            uint radius = uint(at.w);
            uint _e52 = outside(at.x, low_4.x, high_2.x);
            uint _e56 = outside(at.y, low_4.y, high_2.y);
            uint _e60 = outside(at.z, low_4.z, high_2.z);
            uvec3 d = uvec3(_e52, _e56, _e60);
            if ((((d.x >= radius) || (d.y >= radius)) || (d.z >= radius))) {
                continue;
            }
            uint r2_ = (radius * radius);
            uint d2_ = (((d.x * d.x) + (d.y * d.y)) + (d.z * d.z));
            if ((d2_ >= r2_)) {
                continue;
            }
            uint _e83 = bits_above_16_(r2_);
            uint part_1 = min(65535u, ((((r2_ - d2_) >> uint(_e83)) * 65535u) / (r2_ >> uint(_e83))));
            uint raw = (((amount >> 16u) * part_1) + (((amount & 65535u) * part_1) >> 16u));
            uint hit = (raw - min(raw, uint(low_4.w)));
            uint _e107 = total;
            uint _e108 = none();
            uint _e109 = total;
            total = (_e107 + min(hit, (_e108 - _e109)));
        }
    }
    uint _e118 = total;
    b_hits[i_5] = _e118;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_mass[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_layer[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_below[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_load[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint i_5 = id_1.x;
    uint _e5 = b_params.info.x;
    if ((i_5 >= _e5)) {
        return;
    }
    uint _e9 = none();
    uint _e13 = b_mass[i_5];
    b_layer[i_5] = (((_e13 >> 31u) != 0u) ? 0u : _e9);
    uint _e21 = none();
    b_below[i_5] = _e21;
    uint _e26 = b_mass[i_5];
    b_load[i_5] = (_e26 & 2147483647u);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_graph[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_counter[]; };

)"),
NEMI_COMPUTE_GLSL(R"(uint heights_at_buf0_(Params params) {
    uint _e7 = b_graph[params.info.x];
    return (params.info.w + _e7);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    bool local = false;
    int k = 0;
    bool local_1 = false;
    bool local_2 = false;
    Params params_5 = b_params;
    uint i_5 = id_2.x;
    if ((i_5 >= params_5.info.x)) {
        return;
    }
    uint now = params_5.info.z;
    uint own = b_layer[i_5];
    bool by_height = (params_5.info.y != 0u);
    if (by_height) {
        if (!((own == 0u))) {
            uint _e21 = none();
            local = ((own != _e21) && (own > now));
        } else {
            local = true;
        }
        bool _e26 = local;
        if (_e26) {
            return;
        }
    } else {
        uint _e27 = none();
        if ((own != _e27)) {
            return;
        }
    }
    uint _e29 = heights_at_buf0_(params_5);
    uint _e34 = b_graph[(i_5 + 1u)];
    int k_end2_ = int(_e34);
    uint _e38 = b_graph[i_5];
    k = int(_e38);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e96 = k;
            k = (_e96 + 1);
        }
        loop_init_1 = false;
        int _e41 = k;
        if ((_e41 < k_end2_)) {
        } else {
            break;
        }
        {
            int _e46 = k;
            uint j_4 = b_graph[(params_5.info.w + uint(_e46))];
            if (by_height) {
                uint _e54 = b_graph[(_e29 + j_4)];
                uint _e58 = b_graph[(_e29 + i_5)];
                if (!((_e54 >= _e58))) {
                    uint _e65 = b_layer[j_4];
                    uint _e66 = none();
                    local_1 = (_e65 == _e66);
                } else {
                    local_1 = true;
                }
                bool _e69 = local_1;
                if (!(_e69)) {
                    uint _e75 = b_layer[j_4];
                    local_2 = (_e75 < now);
                } else {
                    local_2 = true;
                }
                bool _e78 = local_2;
                if (_e78) {
                    continue;
                }
            } else {
                uint _e81 = b_layer[j_4];
                if ((_e81 != now)) {
                    continue;
                }
                b_below[i_5] = j_4;
            }
            b_layer[i_5] = (now + 1u);
            uint _e89 = none();
            if ((own == _e89)) {
                uint _e94 = atomicAdd(b_counter[0], 1u);
            }
            return;
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_layer[]; };

)"),
NEMI_COMPUTE_GLSL(R"(bool stands_on_buf0_(uint heights, uint i, uint j) {
    bool local_7 = false;
    uint _e6 = b_graph[(heights + j)];
    uint _e10 = b_graph[(heights + i)];
    if ((_e6 < _e10)) {
        uint _e16 = b_layer[j];
        uint _e17 = none();
        local_7 = (_e16 != _e17);
    } else {
        local_7 = false;
    }
    bool _e20 = local_7;
    return _e20;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint heights_at_buf1_(Params params_1) {
    uint _e7 = b_graph[params_1.info.x];
    return (params_1.info.w + _e7);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    bool local_3 = false;
    int k_1 = 0;
    Params params_5 = b_params;
    uint i_5 = id_3.x;
    if ((i_5 >= params_5.info.x)) {
        return;
    }
    uint _e9 = b_layer[i_5];
    if (!((_e9 == 0u))) {
        uint _e17 = b_layer[i_5];
        uint _e18 = none();
        local_3 = (_e17 == _e18);
    } else {
        local_3 = true;
    }
    bool _e21 = local_3;
    if (_e21) {
        return;
    }
    uint _e22 = heights_at_buf1_(params_5);
    uint _e27 = b_graph[(i_5 + 1u)];
    int k_end3_ = int(_e27);
    uint _e31 = b_graph[i_5];
    k_1 = int(_e31);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e48 = k_1;
            k_1 = (_e48 + 1);
        }
        loop_init_1 = false;
        int _e34 = k_1;
        if ((_e34 < k_end3_)) {
        } else {
            break;
        }
        {
            int _e39 = k_1;
            uint j_4 = b_graph[(params_5.info.w + uint(_e39))];
            bool _e44 = stands_on_buf0_(_e22, i_5, j_4);
            if (_e44) {
                b_below[i_5] = j_4;
                return;
            }
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_layer[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_below[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_load[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    Params params_5 = b_params;
    uint i_5 = id_4.x;
    if ((i_5 >= params_5.info.x)) {
        return;
    }
    uint _e9 = b_layer[i_5];
    if ((_e9 != params_5.info.z)) {
        return;
    }
    uint _e16 = b_below[i_5];
    uint _e22 = b_load[int(i_5)];
    uint _e23 = atomicAdd(b_load[int(_e16)], _e22);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool stands_on_buf0_res(uint heights_1, uint i_1, uint j_1) {
    bool local_8 = false;
    uint _e6 = b_graph[(heights_1 + j_1)];
    uint _e10 = b_graph[(heights_1 + i_1)];
    if ((_e6 < _e10)) {
        uint _e16 = b_layer[j_1];
        uint _e17 = none();
        local_8 = (_e16 != _e17);
    } else {
        local_8 = false;
    }
    bool _e20 = local_8;
    return _e20;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool carries_buf1_(Params params_2, uint heights_2, uint i_2, uint j_2) {
    if ((params_2.info.y != 0u)) {
        bool _e8 = stands_on_buf0_res(heights_2, i_2, j_2);
        return _e8;
    }
    uint _e11 = b_layer[j_2];
    return ((_e11 + 1u) == params_2.info.z);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint heights_at_buf2_(Params params_3) {
    uint _e7 = b_graph[params_3.info.x];
    return (params_3.info.w + _e7);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_5 = gl_GlobalInvocationID;
    uint count = 0u;
    int k_2 = 0;
    uint rest = 0u;
    int k_3 = 0;
    Params params_5 = b_params;
    uint i_5 = id_5.x;
    if ((i_5 >= params_5.info.x)) {
        return;
    }
    uint _e9 = b_layer[i_5];
    if ((_e9 != params_5.info.z)) {
        return;
    }
    uint _e13 = heights_at_buf2_(params_5);
    uint _e16 = b_graph[i_5];
    int first_1 = int(_e16);
    uint _e22 = b_graph[(i_5 + 1u)];
    int k_end5_ = int(_e22);
    k_2 = first_1;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e42 = k_2;
            k_2 = (_e42 + 1);
        }
        loop_init_1 = false;
        int _e27 = k_2;
        if ((_e27 < k_end5_)) {
        } else {
            break;
        }
        {
            int _e32 = k_2;
            uint _e36 = b_graph[(params_5.info.w + uint(_e32))];
            bool _e37 = carries_buf1_(params_5, _e13, i_5, _e36);
            if (_e37) {
                uint _e38 = count;
                count = (_e38 + 1u);
            }
        }
    }
    uint own = b_load[int(i_5)];
    uint _e48 = count;
    uint part_1 = (own / _e48);
    uint _e50 = count;
    rest = (own - _e50 * (own / _e50));
    k_3 = first_1;
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e73 = k_3;
            k_3 = (_e73 + 1);
        }
        loop_init_2 = false;
        int _e54 = k_3;
        if ((_e54 < k_end5_)) {
        } else {
            break;
        }
        {
            int _e59 = k_3;
            uint j_4 = b_graph[(params_5.info.w + uint(_e59))];
            bool _e64 = carries_buf1_(params_5, _e13, i_5, j_4);
            if (_e64) {
                uint _e68 = rest;
                uint _e70 = atomicAdd(b_load[int(j_4)], (part_1 + _e68));
                rest = 0u;
            }
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
};
struct S1_Wide {
    uint low;
    uint high;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_graph[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_load[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_bend[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide whole(uint low_1) {
    return S1_Wide(low_1, 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(int cosine(int k_5) {
    int c = 4096;
    int from_top = min((k_5 & 15), (16 - (k_5 & 15)));
    int q = min(from_top, (8 - from_top));
    if ((q == 1)) {
        c = 3784;
    } else {
        if ((q == 2)) {
            c = 2896;
        } else {
            if ((q == 3)) {
                c = 1567;
            } else {
                if ((q == 4)) {
                    c = 0;
                }
            }
        }
    }
    int _e25 = c;
    int _e26 = c;
    return ((from_top > 4) ? -(_e26) : _e25);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide op_add(S1_Wide a_2, S1_Wide b) {
    uint low_3 = (a_2.low + b.low);
    return S1_Wide(low_3, ((a_2.high + b.high) + ((low_3 < a_2.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide product_u32_(uint a_3, uint b_1) {
    uint a0_ = (a_3 & 65535u);
    uint a1_ = (a_3 >> 16u);
    uint b0_ = (b_1 & 65535u);
    uint b1_ = (b_1 >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S1_Wide(((p00_ & 65535u) | (middle << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide product(int a_4, int b_2) {
    S1_Wide _e4 = product_u32_(uint(a_4), uint(b_2));
    return S1_Wide(_e4.low, ((_e4.high - ((a_4 < 0) ? uint(b_2) : 0u)) - ((b_2 < 0) ? uint(a_4) : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide ratio(S1_Wide a_5, uint b_3) {
    uint r_1 = 0u;
    uint low_2 = 0u;
    int i_3 = 0;
    if ((a_5.high == 0u)) {
        return S1_Wide((a_5.low / b_3), 0u);
    }
    uint high_1 = (a_5.high / b_3);
    uint _e11 = a_5.high;
    r_1 = (_e11 - b_3 * (_e11 / b_3));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e50 = i_3;
            i_3 = (_e50 + 1);
        }
        loop_init = false;
        int _e19 = i_3;
        if ((_e19 < 32)) {
        } else {
            break;
        }
        {
            int _e21 = i_3;
            uint k_6 = uint((31 - _e21));
            uint _e25 = r_1;
            uint carry = (_e25 >> 31u);
            uint _e28 = r_1;
            r_1 = ((_e28 << 1u) | ((a_5.low >> uint(k_6)) & 1u));
            uint _e39 = r_1;
            if (((carry != 0u) || (_e39 >= b_3))) {
                uint _e42 = r_1;
                r_1 = (_e42 - b_3);
                uint _e44 = low_2;
                low_2 = (_e44 | (1u << uint(k_6)));
            }
        }
    }
    uint _e52 = low_2;
    return S1_Wide(_e52, high_1);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_negative(S1_Wide a_6) {
    return (int(a_6.high) < 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide op_neg(S1_Wide a_7) {
    S1_Wide _e2 = whole(0u);
    return S1_Wide((_e2.low - a_7.low), ((_e2.high - a_7.high) - ((_e2.low < a_7.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide size(S1_Wide a_8) {
    bool _e1 = is_negative(a_8);
    if (_e1) {
        S1_Wide _e2 = op_neg(a_8);
        return _e2;
    }
    return a_8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide quotient(S1_Wide a_9, uint b_4) {
    S1_Wide _e2 = size(a_9);
    S1_Wide _e3 = ratio(_e2, b_4);
    bool _e4 = is_negative(a_9);
    if (_e4) {
        S1_Wide _e5 = op_neg(_e3);
        return _e5;
    }
    return _e3;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool stands_on_buf0_res_res(uint heights_3, uint i_4, uint j_3) {
    bool local_9 = false;
    uint _e6 = b_graph[(heights_3 + j_3)];
    uint _e10 = b_graph[(heights_3 + i_4)];
    if ((_e6 < _e10)) {
        uint _e16 = b_layer[j_3];
        uint _e17 = none();
        local_9 = (_e16 != _e17);
    } else {
        local_9 = false;
    }
    bool _e20 = local_9;
    return _e20;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint heights_at_buf1_res(Params params_4) {
    uint _e7 = b_graph[params_4.info.x];
    return (params_4.info.w + _e7);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_6 = gl_GlobalInvocationID;
    bool local_4 = false;
    int reach[16] = int[16](-2147483647, -2147483647, -2147483647, -2147483647, -2147483647, -2147483647, -2147483647, -2147483647, -2147483647, -2147483647, -2147483647, -2147483647, -2147483647, -2147483647, -2147483647, -2147483647);
    S1_Wide sum_x = S1_Wide(0u, 0u);
    S1_Wide sum_z = S1_Wide(0u, 0u);
    uint supports = 0u;
    int e = 0;
    bool local_5 = false;
    bool local_6 = false;
    int u = 0;
    uint parts = 0u;
    uint first = 0u;
    int f = 0;
    uint part = 0u;
    int far = 0;
    int u_1 = 0;
    Params params_5 = b_params;
    uint i_5 = id_6.x;
    uint count_1 = params_5.info.x;
    if ((i_5 >= count_1)) {
        return;
    }
    uint base = params_5.info.w;
    uint _e9 = heights_at_buf1_res(params_5);
    uint boxes = (_e9 + count_1);
    uint own = b_load[i_5];
    b_bend[i_5] = 0u;
    uint _e19 = b_layer[i_5];
    if (!((_e19 == 0u))) {
        uint _e27 = b_layer[i_5];
        uint _e28 = none();
        local_4 = (_e27 == _e28);
    } else {
        local_4 = true;
    }
    bool _e31 = local_4;
    if ((_e31 || (own == 0u))) {
        return;
    }
    uint _e40 = b_graph[(boxes + (i_5 * 6u))];
    uint _e49 = b_graph[((boxes + (i_5 * 6u)) + 2u)];
    ivec2 low_4 = ivec2(int(_e40), int(_e49));
    uint _e59 = b_graph[((boxes + (i_5 * 6u)) + 3u)];
    uint _e68 = b_graph[((boxes + (i_5 * 6u)) + 5u)];
    ivec2 high_2 = ivec2(int(_e59), int(_e68));
    S1_Wide _e90 = whole(0u);
    sum_x = _e90;
    S1_Wide _e93 = whole(0u);
    sum_z = _e93;
    uint _e101 = b_graph[(i_5 + 1u)];
    int e_end10_ = int(_e101);
    uint _e105 = b_graph[i_5];
    e = int(_e105);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e300 = e;
            e = (_e300 + 1);
        }
        loop_init_1 = false;
        int _e108 = e;
        if ((_e108 < e_end10_)) {
        } else {
            break;
        }
        {
            int _e111 = e;
            uint j_4 = b_graph[(base + uint(_e111))];
            bool _e116 = stands_on_buf0_res_res(_e9, i_5, j_4);
            uint _e120 = b_graph[(_e9 + i_5)];
            uint _e124 = b_graph[(_e9 + j_4)];
            if ((_e120 < _e124)) {
                uint _e130 = b_layer[j_4];
                uint _e131 = none();
                local_5 = (_e130 != _e131);
            } else {
                local_5 = false;
            }
            bool _e134 = local_5;
            if (_e134) {
                uint _e139 = b_layer[j_4];
                local_6 = (_e139 != 0u);
            } else {
                local_6 = false;
            }
            bool is_above = local_6;
            if ((!(_e116) && !(is_above))) {
                continue;
            }
            uint _e152 = b_graph[(boxes + (j_4 * 6u))];
            uint _e161 = b_graph[((boxes + (j_4 * 6u)) + 2u)];
            ivec2 other_low = ivec2(int(_e152), int(_e161));
            uint _e171 = b_graph[((boxes + (j_4 * 6u)) + 3u)];
            uint _e180 = b_graph[((boxes + (j_4 * 6u)) + 5u)];
            ivec2 other_high = ivec2(int(_e171), int(_e180));
            ivec2 a_10 = min(max(max(low_4, other_low), low_4), high_2);
            ivec2 b_5 = min(max(min(high_2, other_high), low_4), high_2);
            ivec2 from = (((min(a_10, b_5) * 2) - low_4) - high_2);
            ivec2 to = (((max(a_10, b_5) * 2) - low_4) - high_2);
            if (_e116) {
                uint _e197 = supports;
                supports = (_e197 + 1u);
                u = 0;
                bool loop_init_2 = true;
                while(true) {
                    if (!loop_init_2) {
                        int _e229 = u;
                        u = (_e229 + 1);
                    }
                    loop_init_2 = false;
                    int _e203 = u;
                    if ((_e203 < 16)) {
                    } else {
                        break;
                    }
                    {
                        int _e205 = u;
                        int _e206 = cosine(_e205);
                        int _e207 = u;
                        int _e210 = cosine((_e207 - 4));
                        int _e211 = u;
                        int _e213 = u;
                        int _e215 = reach[_e213];
                        reach[_e211] = max(_e215, (max((from.x * _e206), (to.x * _e206)) + max((from.y * _e210), (to.y * _e210))));
                    }
                }
                continue;
            }
            parts = 0u;
            uint _e233 = none();
            first = _e233;
            uint _e239 = b_graph[(j_4 + 1u)];
            int f_end12_ = int(_e239);
            uint _e243 = b_graph[j_4];
            f = int(_e243);
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e262 = f;
                    f = (_e262 + 1);
                }
                loop_init_3 = false;
                int _e246 = f;
                if ((_e246 < f_end12_)) {
                } else {
                    break;
                }
                {
                    int _e249 = f;
                    uint m = b_graph[(base + uint(_e249))];
                    bool _e254 = stands_on_buf0_res_res(_e9, j_4, m);
                    if (_e254) {
                        uint _e255 = parts;
                        if ((_e255 == 0u)) {
                            first = m;
                        }
                        uint _e258 = parts;
                        parts = (_e258 + 1u);
                    }
                }
            }
            uint _e266 = b_load[j_4];
            uint _e267 = parts;
            part = (_e266 / _e267);
            uint _e270 = first;
            if ((i_5 == _e270)) {
                uint _e272 = part;
                uint _e275 = b_load[j_4];
                uint _e276 = parts;
                part = (_e272 + (_e275 - _e276 * (_e275 / _e276)));
            }
            S1_Wide _e279 = sum_x;
            uint _e285 = part;
            S1_Wide _e287 = product(((from.x + to.x) >> 1u), int(_e285));
            S1_Wide _e288 = op_add(_e279, _e287);
            sum_x = _e288;
            S1_Wide _e289 = sum_z;
            uint _e295 = part;
            S1_Wide _e297 = product(((from.y + to.y) >> 1u), int(_e295));
            S1_Wide _e298 = op_add(_e289, _e297);
            sum_z = _e298;
        }
    }
    uint _e302 = supports;
    if ((_e302 == 0u)) {
        return;
    }
    S1_Wide _e305 = sum_x;
    S1_Wide _e306 = quotient(_e305, own);
    int x = int(_e306.low);
    S1_Wide _e309 = sum_z;
    S1_Wide _e310 = quotient(_e309, own);
    int z = int(_e310.low);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e336 = u_1;
            u_1 = (_e336 + 1);
        }
        loop_init_4 = false;
        int _e318 = u_1;
        if ((_e318 < 16)) {
        } else {
            break;
        }
        {
            int _e320 = far;
            int _e321 = u_1;
            int _e322 = cosine(_e321);
            int _e324 = u_1;
            int _e327 = cosine((_e324 - 4));
            int _e330 = u_1;
            int _e332 = reach[_e330];
            far = max(_e320, (((x * _e322) + (z * _e327)) - _e332));
        }
    }
    int _e338 = far;
    if ((_e338 == 0)) {
        return;
    }
    uint _e348 = b_graph[((boxes + (i_5 * 6u)) + 4u)];
    uint _e357 = b_graph[((boxes + (i_5 * 6u)) + 1u)];
    int thick = (2 * max(1, (int(_e348) - int(_e357))));
    int _e364 = far;
    S1_Wide _e368 = product_u32_(own, uint((_e364 / 4096)));
    uint _e369 = supports;
    S1_Wide _e372 = ratio(_e368, (_e369 * uint(thick)));
    b_bend[i_5] = min(_e372.low, 2147483647u);
    if ((_e372.high != 0u)) {
        b_bend[i_5] = 2147483647u;
        return;
    } else {
        return;
    }
}

)")};

inline Kernel damage() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8}), 3};
}

inline Kernel begin() {
    return {joined(kMetal, {0, 1, 4, 6}),
            joined(kGlsl, {0, 9, 10, 11, 12, 4, 7, 13}), 4};
}

inline Kernel nextLayer() {
    return {joined(kMetal, {0, 1, 4, 7, 8}),
            joined(kGlsl, {0, 14, 10, 11, 15, 4, 7, 16, 17}), 4};
}

inline Kernel findBelow() {
    return {joined(kMetal, {0, 1, 4, 9, 10, 11}),
            joined(kGlsl, {0, 14, 18, 11, 4, 7, 19, 20, 21}), 3};
}

inline Kernel passDown() {
    return {joined(kMetal, {0, 1, 12}),
            joined(kGlsl, {0, 22, 23, 24, 4, 25}), 3};
}

inline Kernel shareDown() {
    return {joined(kMetal, {0, 1, 4, 9, 13, 14, 15}),
            joined(kGlsl, {0, 14, 18, 24, 4, 7, 26, 27, 28, 29}), 3};
}

inline Kernel bending() {
    return {joined(kMetal, {0, 1, 16, 4, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 9, 10, 28}),
            joined(kGlsl, {0, 30, 18, 31, 32, 4, 7, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45}), 4};
}

} // namespace nemi::compute::load_paths
