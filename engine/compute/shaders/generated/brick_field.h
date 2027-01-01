// Made by tools/fledge/shaders.py from brick_field.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::brick_field {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint flag() {
    return uint(2147483648u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint none() {
    return uint(4294967295u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint sum(uint a, uint b) {
    return select(a + b, none(), (a + b) < a);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 cell_of(uint k) {
    return int3(int(k & 7u), int((k >> 3) & 7u), int(k >> 6));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 way(int k) {
    int m = select(k + 1, k, k < 13);
    return int3((m % 3) - 1, ((m / 3) % 3) - 1, m / 9 - 1);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int axes(int3 d) {
    return abs(d.x) + abs(d.y) + abs(d.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint length_(int3 d) {
    int n = axes(d);
    if (n == 1) {
        return uint(10);
    }
    if (n == 2) {
        return uint(14);
    }
    return uint(17);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_solid_buf0(const device uint* words, uint b, uint k) {
    return ((words[(8u + (16u * b)) + (k >> 5)] >> (k & 31u)) & 1u) != 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint neighbour_buf1(const device uint* words, uint b, int3 cell) {
    int3 at = int3(cell.x >> 3, cell.y >> 3, cell.z >> 3);
    uint there = words[(words[2] + (27u * b)) + uint(at.x + 1 + 3 * (at.y + 1 + 3 * (at.z + 1)))];
    if (there == none()) {
        return there;
    }
    uint k = uint(cell.x & 7) + (8u * (uint(cell.y & 7) + (8u * uint(cell.z & 7))));
    if (is_solid_buf0(words, there, k)) {
        return none();
    }
    return (there * 512u) + k;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint after_buf2(const device uint* words, uint b, int3 cell, int3 d) {
    uint there = neighbour_buf1(words, b, cell + d);
    if ((there == none()) || (axes(d) == 1)) {
        return there;
    }
    if (d.x != 0) {
        if (neighbour_buf1(words, b, cell + int3(d.x, 0, 0)) == none()) {
            return none();
        }
    }
    if (d.y != 0) {
        if (neighbour_buf1(words, b, cell + int3(0, d.y, 0)) == none()) {
            return none();
        }
    }
    if (d.z != 0) {
        if (neighbour_buf1(words, b, cell + int3(0, 0, d.z)) == none()) {
            return none();
        }
    }
    return there;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 load_buf3(const device uint* words, uint k) {
    return uint4(words[k], words[k + 1u], words[k + 2u], words[k + 3u]);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* words [[buffer(0)]], device atomic_uint* values [[buffer(1)]], device atomic_uint* counter [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint cells = params.info.x;
    if (i >= (cells + params.info.y)) {
        return;
    }
    if (i >= cells) {
        uint4 link = load_buf3(words, words[3] + (4u * (i - cells)));
        if ((((link.w & flag()) != 0u) || (link.x == none())) || (link.y == none())) {
            return;
        }
        uint sum_var = sum(atomic_load_explicit(&values[int(link.y)], memory_order_relaxed), link.z);
        if (sum_var < atomic_load_explicit(&values[int(link.x)], memory_order_relaxed)) {
            atomic_fetch_min_explicit(&values[int(link.x)], sum_var, memory_order_relaxed);
            atomic_fetch_add_explicit(&counter[0], uint(1), memory_order_relaxed);
        }
        return;
    }
    uint b = i >> 9;
    if (is_solid_buf0(words, b, i & 511u)) {
        return;
    }
    int3 cell = cell_of(i & 511u);
    uint old = atomic_load_explicit(&values[int(i)], memory_order_relaxed);
    uint best = old;
    for (int k = 0, k_end1 = 26; k < k_end1; k++) {
        int3 d = way(k);
        uint there = after_buf2(words, b, cell, d);
        if (there == none()) {
            continue;
        }
        uint value = atomic_load_explicit(&values[int(there)], memory_order_relaxed);
        if (value != none()) {
            best = min(best, value + length_(d));
        }
    }
    if (best < old) {
        atomic_fetch_min_explicit(&values[int(i)], best, memory_order_relaxed);
        atomic_fetch_add_explicit(&counter[0], uint(1), memory_order_relaxed);
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 load_buf0(const device uint* words, uint k) {
    return uint4(words[k], words[k + 1u], words[k + 2u], words[k + 3u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_solid_buf1(const device uint* words, uint b, uint k) {
    return ((words[(8u + (16u * b)) + (k >> 5)] >> (k & 31u)) & 1u) != 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint neighbour_buf2(const device uint* words, uint b, int3 cell) {
    int3 at = int3(cell.x >> 3, cell.y >> 3, cell.z >> 3);
    uint there = words[(words[2] + (27u * b)) + uint(at.x + 1 + 3 * (at.y + 1 + 3 * (at.z + 1)))];
    if (there == none()) {
        return there;
    }
    uint k = uint(cell.x & 7) + (8u * (uint(cell.y & 7) + (8u * uint(cell.z & 7))));
    if (is_solid_buf1(words, there, k)) {
        return none();
    }
    return (there * 512u) + k;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint after_buf3(const device uint* words, uint b, int3 cell, int3 d) {
    uint there = neighbour_buf2(words, b, cell + d);
    if ((there == none()) || (axes(d) == 1)) {
        return there;
    }
    if (d.x != 0) {
        if (neighbour_buf2(words, b, cell + int3(d.x, 0, 0)) == none()) {
            return none();
        }
    }
    if (d.y != 0) {
        if (neighbour_buf2(words, b, cell + int3(0, d.y, 0)) == none()) {
            return none();
        }
    }
    if (d.z != 0) {
        if (neighbour_buf2(words, b, cell + int3(0, 0, d.z)) == none()) {
            return none();
        }
    }
    return there;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* words [[buffer(0)]], const device uint* values [[buffer(1)]], device uint* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint b = i >> 9;
    uint here = values[i];
    uint way_var = none();
    if (((!is_solid_buf1(words, b, i & 511u)) && (here != 0u)) && (here != none())) {
        int3 cell = cell_of(i & 511u);
        uint best = none();
        for (int k = 0, k_end1 = 26; k < k_end1; k++) {
            int3 d = way(k);
            uint there = after_buf3(words, b, cell, d);
            if (there == none()) {
                continue;
            }
            uint sum_var = sum(values[there], length_(d));
            if (sum_var < best) {
                best = sum_var;
                way_var = uint(k);
            }
        }
        uint base = words[4];
        uint low = uint(0);
        uint high = words[5];
        while (low < high) {
            uint m = (low + high) / 2u;
            if (words[base + (4u * m)] < i) {
                low = m + 1u;
            } else {
                high = m;
            }
        }
        for (int j = int(low), j_end2 = int(words[5]); j < j_end2; j++) {
            uint4 link = load_buf0(words, base + (4u * uint(j)));
            if (link.x != i) {
                break;
            }
            if ((link.w & flag()) != 0u) {
                continue;
            }
            uint sum_var = sum(values[link.y], link.z);
            if (sum_var < best) {
                best = sum_var;
                way_var = 26u + (link.w & 2147483647u);
            }
        }
    }
    out[i] = way_var;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_words[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_values[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_counter[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uint flag() {
    return 2147483648u;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint none() {
    return 4294967295u;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint sum(uint a, uint b) {
    uint _e3 = none();
    return (((a + b) < a) ? _e3 : (a + b));
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 cell_of(uint k_2) {
    return ivec3(int((k_2 & 7u)), int(((k_2 >> 3u) & 7u)), int((k_2 >> 6u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 way(int k_3) {
    int m = ((k_3 < 13) ? k_3 : (k_3 + 1));
    int _e11 = (m / 3);
    return ivec3(((m - 3 * (m / 3)) - 1), ((_e11 - 3 * (_e11 / 3)) - 1), ((m / 9) - 1));
}

)"),
NEMI_COMPUTE_GLSL(R"(int axes(ivec3 d) {
    return ((abs(d.x) + abs(d.y)) + abs(d.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint length_(ivec3 d_1) {
    int _e1 = axes(d_1);
    if ((_e1 == 1)) {
        return 10u;
    }
    if ((_e1 == 2)) {
        return 14u;
    }
    return 17u;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_solid_buf0_(uint b_1, uint k_4) {
    uint _e11 = b_words[((8u + (16u * b_1)) + (k_4 >> 5u))];
    return (((_e11 >> uint((k_4 & 31u))) & 1u) != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint neighbour_buf1_(uint b_2, ivec3 cell) {
    ivec3 at = ivec3((cell.x >> 3u), (cell.y >> 3u), (cell.z >> 3u));
    uint _e15 = b_words[2];
    uint there = b_words[((_e15 + (27u * b_2)) + uint(((at.x + 1) + (3 * ((at.y + 1) + (3 * (at.z + 1)))))))];
    uint _e38 = none();
    if ((there == _e38)) {
        return there;
    }
    uint k_8 = (uint((cell.x & 7)) + (8u * (uint((cell.y & 7)) + (8u * uint((cell.z & 7))))));
    bool _e58 = is_solid_buf0_(there, k_8);
    if (_e58) {
        uint _e59 = none();
        return _e59;
    }
    return ((there * 512u) + k_8);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint after_buf2_(uint b_3, ivec3 cell_1, ivec3 d_2) {
    bool local_3 = false;
    uint _e4 = neighbour_buf1_(b_3, (cell_1 + d_2));
    uint _e5 = none();
    if (!((_e4 == _e5))) {
        int _e10 = axes(d_2);
        local_3 = (_e10 == 1);
    } else {
        local_3 = true;
    }
    bool _e14 = local_3;
    if (_e14) {
        return _e4;
    }
    if ((d_2.x != 0)) {
        uint _e23 = neighbour_buf1_(b_3, (cell_1 + ivec3(d_2.x, 0, 0)));
        uint _e24 = none();
        if ((_e23 == _e24)) {
            uint _e26 = none();
            return _e26;
        }
    }
    if ((d_2.y != 0)) {
        uint _e35 = neighbour_buf1_(b_3, (cell_1 + ivec3(0, d_2.y, 0)));
        uint _e36 = none();
        if ((_e35 == _e36)) {
            uint _e38 = none();
            return _e38;
        }
    }
    if ((d_2.z != 0)) {
        uint _e47 = neighbour_buf1_(b_3, (cell_1 + ivec3(0, 0, d_2.z)));
        uint _e48 = none();
        if ((_e47 == _e48)) {
            uint _e50 = none();
            return _e50;
        }
    }
    return _e4;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 load_buf3_(uint k_5) {
    uint _e3 = b_words[k_5];
    uint _e8 = b_words[(k_5 + 1u)];
    uint _e13 = b_words[(k_5 + 2u)];
    uint _e18 = b_words[(k_5 + 3u)];
    return uvec4(_e3, _e8, _e13, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    bool local = false;
    bool local_1 = false;
    uint best = 0u;
    int k = 0;
    Params params = b_params;
    uint i = id.x;
    uint cells = params.info.x;
    if ((i >= (cells + params.info.y))) {
        return;
    }
    if ((i >= cells)) {
        uint _e13 = b_words[3];
        uvec4 _e18 = load_buf3_((_e13 + (4u * (i - cells))));
        uint _e20 = flag();
        if (!(((_e18.w & _e20) != 0u))) {
            uint _e28 = none();
            local = (_e18.x == _e28);
        } else {
            local = true;
        }
        bool _e31 = local;
        if (!(_e31)) {
            uint _e36 = none();
            local_1 = (_e18.y == _e36);
        } else {
            local_1 = true;
        }
        bool _e39 = local_1;
        if (_e39) {
            return;
        }
        uint _e44 = b_values[int(_e18.y)];
        uint _e46 = sum(_e44, _e18.z);
        uint _e51 = b_values[int(_e18.x)];
        if ((_e46 < _e51)) {
            uint _e57 = atomicMin(b_values[int(_e18.x)], _e46);
            uint _e61 = atomicAdd(b_counter[0], 1u);
        }
        return;
    }
    uint b_7 = (i >> 9u);
    bool _e66 = is_solid_buf0_(b_7, (i & 511u));
    if (_e66) {
        return;
    }
    ivec3 _e69 = cell_of((i & 511u));
    uint old = b_values[int(i)];
    best = old;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e96 = k;
            k = (_e96 + 1);
        }
        loop_init = false;
        int _e78 = k;
        if ((_e78 < 26)) {
        } else {
            break;
        }
        {
            int _e80 = k;
            ivec3 _e81 = way(_e80);
            uint _e82 = after_buf2_(b_7, _e69, _e81);
            uint _e83 = none();
            if ((_e82 == _e83)) {
                continue;
            }
            uint value = b_values[int(_e82)];
            uint _e89 = none();
            if ((value != _e89)) {
                uint _e91 = best;
                uint _e92 = length_(_e81);
                best = min(_e91, (value + _e92));
            }
        }
    }
    uint _e98 = best;
    if ((_e98 < old)) {
        uint _e103 = best;
        uint _e104 = atomicMin(b_values[int(i)], _e103);
        uint _e108 = atomicAdd(b_counter[0], 1u);
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_values[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 load_buf0_(uint k_6) {
    uint _e3 = b_words[k_6];
    uint _e8 = b_words[(k_6 + 1u)];
    uint _e13 = b_words[(k_6 + 2u)];
    uint _e18 = b_words[(k_6 + 3u)];
    return uvec4(_e3, _e8, _e13, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_solid_buf1_(uint b_4, uint k_7) {
    uint _e11 = b_words[((8u + (16u * b_4)) + (k_7 >> 5u))];
    return (((_e11 >> uint((k_7 & 31u))) & 1u) != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint neighbour_buf2_(uint b_5, ivec3 cell_2) {
    ivec3 at = ivec3((cell_2.x >> 3u), (cell_2.y >> 3u), (cell_2.z >> 3u));
    uint _e15 = b_words[2];
    uint there = b_words[((_e15 + (27u * b_5)) + uint(((at.x + 1) + (3 * ((at.y + 1) + (3 * (at.z + 1)))))))];
    uint _e38 = none();
    if ((there == _e38)) {
        return there;
    }
    uint k_8 = (uint((cell_2.x & 7)) + (8u * (uint((cell_2.y & 7)) + (8u * uint((cell_2.z & 7))))));
    bool _e58 = is_solid_buf1_(there, k_8);
    if (_e58) {
        uint _e59 = none();
        return _e59;
    }
    return ((there * 512u) + k_8);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint after_buf3_(uint b_6, ivec3 cell_3, ivec3 d_3) {
    bool local_4 = false;
    uint _e4 = neighbour_buf2_(b_6, (cell_3 + d_3));
    uint _e5 = none();
    if (!((_e4 == _e5))) {
        int _e10 = axes(d_3);
        local_4 = (_e10 == 1);
    } else {
        local_4 = true;
    }
    bool _e14 = local_4;
    if (_e14) {
        return _e4;
    }
    if ((d_3.x != 0)) {
        uint _e23 = neighbour_buf2_(b_6, (cell_3 + ivec3(d_3.x, 0, 0)));
        uint _e24 = none();
        if ((_e23 == _e24)) {
            uint _e26 = none();
            return _e26;
        }
    }
    if ((d_3.y != 0)) {
        uint _e35 = neighbour_buf2_(b_6, (cell_3 + ivec3(0, d_3.y, 0)));
        uint _e36 = none();
        if ((_e35 == _e36)) {
            uint _e38 = none();
            return _e38;
        }
    }
    if ((d_3.z != 0)) {
        uint _e47 = neighbour_buf2_(b_6, (cell_3 + ivec3(0, 0, d_3.z)));
        uint _e48 = none();
        if ((_e47 == _e48)) {
            uint _e50 = none();
            return _e50;
        }
    }
    return _e4;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint way_var = 0u;
    bool local_2 = false;
    uint best_1 = 0u;
    int k_1 = 0;
    uint low = 0u;
    uint high = 0u;
    int j = 0;
    uint i = id_1.x;
    uint _e5 = b_params.info.x;
    if ((i >= _e5)) {
        return;
    }
    uint b_7 = (i >> 9u);
    uint here = b_values[i];
    uint _e12 = none();
    way_var = _e12;
    bool _e16 = is_solid_buf1_(b_7, (i & 511u));
    if ((!(_e16) && (here != 0u))) {
        uint _e23 = none();
        local_2 = (here != _e23);
    } else {
        local_2 = false;
    }
    bool _e26 = local_2;
    if (_e26) {
        ivec3 _e29 = cell_of((i & 511u));
        uint _e30 = none();
        best_1 = _e30;
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e52 = k_1;
                k_1 = (_e52 + 1);
            }
            loop_init = false;
            int _e35 = k_1;
            if ((_e35 < 26)) {
            } else {
                break;
            }
            {
                int _e37 = k_1;
                ivec3 _e38 = way(_e37);
                uint _e39 = after_buf3_(b_7, _e29, _e38);
                uint _e40 = none();
                if ((_e39 == _e40)) {
                    continue;
                }
                uint _e44 = b_values[_e39];
                uint _e45 = length_(_e38);
                uint _e46 = sum(_e44, _e45);
                uint _e47 = best_1;
                if ((_e46 < _e47)) {
                    best_1 = _e46;
                    int _e49 = k_1;
                    way_var = uint(_e49);
                }
            }
        }
        uint base = b_words[4];
        uint _e61 = b_words[5];
        high = _e61;
        while(true) {
            uint _e63 = low;
            uint _e64 = high;
            if ((_e63 < _e64)) {
            } else {
                break;
            }
            {
                uint _e66 = low;
                uint _e67 = high;
                uint m_1 = ((_e66 + _e67) / 2u);
                uint _e76 = b_words[(base + (4u * m_1))];
                if ((_e76 < i)) {
                    low = (m_1 + 1u);
                } else {
                    high = m_1;
                }
            }
        }
        uint _e82 = b_words[5];
        int j_end3_ = int(_e82);
        uint _e84 = low;
        j = int(_e84);
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e116 = j;
                j = (_e116 + 1);
            }
            loop_init_1 = false;
            int _e87 = j;
            if ((_e87 < j_end3_)) {
            } else {
                break;
            }
            {
                int _e90 = j;
                uvec4 _e94 = load_buf0_((base + (4u * uint(_e90))));
                if ((_e94.x != i)) {
                    break;
                }
                uint _e98 = flag();
                if (((_e94.w & _e98) != 0u)) {
                    continue;
                }
                uint _e105 = b_values[_e94.y];
                uint _e107 = sum(_e105, _e94.z);
                uint _e108 = best_1;
                if ((_e107 < _e108)) {
                    best_1 = _e107;
                    way_var = (26u + (_e94.w & 2147483647u));
                }
            }
        }
    }
    uint _e120 = way_var;
    b_out[i] = _e120;
    return;
}

)")};

inline Kernel sweep() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}), 3};
}

inline Kernel directions() {
    return {joined(kMetal, {0, 1, 3, 5, 6, 7, 4, 8, 2, 14, 15, 16, 17, 18}),
            joined(kGlsl, {0, 1, 17, 18, 4, 5, 6, 7, 8, 9, 10, 11, 19, 20, 21, 22, 23}), 3};
}

} // namespace nemi::compute::brick_field
