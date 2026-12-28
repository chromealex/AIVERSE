// Made by tools/fledge/shaders.py from grid_field.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::grid_field {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 extra;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint none() {
    return uint(4294967295u);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* values [[buffer(0)]], device uint* counter [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i < 4u) {
        counter[i] = uint(0);
    }
    if (i < params.info.z) {
        values[i] = none();
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* cost [[buffer(0)]], const device uint* goals [[buffer(1)]], device uint* values [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.w) {
        return;
    }
    uint goal = goals[id.x];
    if (goal < params.info.z) {
        if (cost[goal] != 0u) {
            values[goal] = uint(0);
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int2 way(int k) {
    if (k < 4) {
        return int2(select(0, 1 - 2 * k, k < 2), select(0, 5 - 2 * k, k >= 2));
    }
    return int2(select(-1, 1, (k % 2) == 0), select(-1, 1, k < 6));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint length_(int k) {
    return select(uint(10), uint(14), k >= 4);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint flag() {
    return uint(2147483648u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 load_buf0(const device uint* words, uint k) {
    return uint4(words[k], words[k + 1u], words[k + 2u], words[k + 3u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 row_buf1(const device uint* words, uint table, uint list, uint j) {
    return load_buf0(words, (table + 1u) + (4u * ((list * words[table]) + j)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint first_buf2(const device uint* words, uint table, uint list, uint key) {
    uint count = words[table];
    uint low = uint(0);
    uint high = count;
    while (low < high) {
        uint m = (low + high) / 2u;
        if (words[(table + 1u) + (4u * ((list * count) + m))] < key) {
            low = m + 1u;
        } else {
            high = m;
        }
    }
    return low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool free_buf3(const device uint* cost, uint base, uint width, uint height, int x, int y) {
    if ((((x < 0) || (y < 0)) || (x >= int(width))) || (y >= int(height))) {
        return false;
    }
    return cost[(base + (uint(y) * width)) + uint(x)] != 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool may_step_buf4(const device uint* cost, uint base, uint width, uint height, int x, int y, int nx, int ny) {
    if (!free_buf3(cost, base, width, height, nx, ny)) {
        return false;
    }
    if ((x == nx) || (y == ny)) {
        return true;
    }
    return free_buf3(cost, base, width, height, nx, y) && free_buf3(cost, base, width, height, x, ny);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int after_buf5(const device uint* cost, uint base, uint width, uint height, uint u, int k) {
    int2 d = way(k);
    int x = int(u % width);
    int y = int(u / width);
    if (!may_step_buf4(cost, base, width, height, x, y, x + d.x, y + d.y)) {
        return -1;
    }
    return (y + d.y) * int(width) + x + d.x;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* cost [[buffer(0)]], device atomic_uint* values [[buffer(1)]], device atomic_uint* counter [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.z) {
        return;
    }
    if (cost[i] == 0u) {
        return;
    }
    uint old = atomic_load_explicit(&values[int(i)], memory_order_relaxed);
    uint best = old;
    for (int k = 0, k_end1 = 8; k < k_end1; k++) {
        int n = after_buf5(cost, uint(0), params.info.x, params.info.y, i, k);
        if (n < 0) {
            continue;
        }
        uint there = atomic_load_explicit(&values[n], memory_order_relaxed);
        if (there != none()) {
            best = min(best, there + (length_(k) * cost[n]));
        }
    }
    if (params.extra.z != 0u) {
        uint table = params.extra.y;
        for (int j = int(first_buf2(cost, table, uint(0), i)), j_end2 = int(cost[table]); j < j_end2; j++) {
            uint4 link = row_buf1(cost, table, uint(0), uint(j));
            if (link.x != i) {
                break;
            }
            uint to = link.y;
            if (((link.w & flag()) != 0u) || (cost[to] == 0u)) {
                continue;
            }
            uint there = atomic_load_explicit(&values[int(to)], memory_order_relaxed);
            if (there != none()) {
                best = min(best, there + link.z);
            }
        }
    }
    if (best < old) {
        atomic_fetch_min_explicit(&values[int(i)], best, memory_order_relaxed);
        atomic_fetch_add_explicit(&counter[0], uint(1), memory_order_relaxed);
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* cost [[buffer(0)]], const device uint* values [[buffer(1)]], device uint* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.z) {
        return;
    }
    bool linked = params.extra.z != 0u;
    uint way_var = select(uint(255), none(), linked);
    uint here = values[i];
    if (((cost[i] != 0u) && (here != 0u)) && (here != none())) {
        uint best = none();
        for (int k = 0, k_end1 = 8; k < k_end1; k++) {
            int n = after_buf5(cost, uint(0), params.info.x, params.info.y, i, k);
            if (n < 0) {
                continue;
            }
            uint there = values[n];
            if (there == none()) {
                continue;
            }
            uint all_ = there + (length_(k) * cost[n]);
            if (all_ < best) {
                best = all_;
                way_var = uint(k);
            }
        }
        if (linked) {
            uint table = params.extra.y;
            for (int j = int(first_buf2(cost, table, uint(0), i)), j_end2 = int(cost[table]); j < j_end2; j++) {
                uint4 link = row_buf1(cost, table, uint(0), uint(j));
                if (link.x != i) {
                    break;
                }
                uint to = link.y;
                uint edge = link.w;
                if (((edge & flag()) != 0u) || (cost[to] == 0u)) {
                    continue;
                }
                uint there = values[to];
                if (there == none()) {
                    continue;
                }
                uint all_ = there + link.z;
                if (all_ < best) {
                    best = all_;
                    way_var = 8u + (edge & 2147483647u);
                }
            }
        }
    }
    out[i] = way_var;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* sources [[buffer(0)]], device uint* values [[buffer(1)]], device uint* counter [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint side = params.extra.x;
    if (i < 4u) {
        counter[i] = uint(0);
    }
    if (i >= ((params.info.w * side) * side)) {
        return;
    }
    uint4 source = sources[i / (side * side)];
    uint place = i % (side * side);
    uint cell = (((source.z + place / side) * params.info.x) + source.y) + (place % side);
    values[i] = select(none(), uint(0), cell == source.x);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool free_buf0(const device uint* cost, uint base, uint width, uint height, int x, int y) {
    if ((((x < 0) || (y < 0)) || (x >= int(width))) || (y >= int(height))) {
        return false;
    }
    return cost[(base + (uint(y) * width)) + uint(x)] != 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool may_step_buf1(const device uint* cost, uint base, uint width, uint height, int x, int y, int nx, int ny) {
    if (!free_buf0(cost, base, width, height, nx, ny)) {
        return false;
    }
    if ((x == nx) || (y == ny)) {
        return true;
    }
    return free_buf0(cost, base, width, height, nx, y) && free_buf0(cost, base, width, height, x, ny);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int after_buf2(const device uint* cost, uint base, uint width, uint height, uint u, int k) {
    int2 d = way(k);
    int x = int(u % width);
    int y = int(u / width);
    if (!may_step_buf1(cost, base, width, height, x, y, x + d.x, y + d.y)) {
        return -1;
    }
    return (y + d.y) * int(width) + x + d.x;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* cost [[buffer(0)]], const device uint4* sources [[buffer(1)]], device atomic_uint* values [[buffer(2)]], device atomic_uint* counter [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint side = params.extra.x;
    if (i >= ((params.info.w * side) * side)) {
        return;
    }
    uint4 source = sources[i / (side * side)];
    uint width = source.w & 65535u;
    uint height = source.w >> 16;
    uint place = i % (side * side);
    uint x = place % side;
    uint y = place / side;
    if ((x >= width) || (y >= height)) {
        return;
    }
    uint cell = (((source.z + y) * params.info.x) + source.y) + x;
    uint price = cost[cell];
    if (price == 0u) {
        return;
    }
    uint base = i - place;
    uint old = atomic_load_explicit(&values[int(i)], memory_order_relaxed);
    uint best = old;
    for (int k = 0, k_end1 = 8; k < k_end1; k++) {
        int n = after_buf2(cost, uint(0), params.info.x, params.info.y, cell, k);
        if (n < 0) {
            continue;
        }
        uint nx = uint(n) % params.info.x;
        uint ny = uint(n) / params.info.x;
        if ((((nx < source.y) || (ny < source.z)) || (nx >= (source.y + width))) || (ny >= (source.z + height))) {
            continue;
        }
        uint there = atomic_load_explicit(&values[int((base + ((ny - source.z) * side)) + (nx - source.y))], memory_order_relaxed);
        if (there != none()) {
            best = min(best, there + (length_(k) * price));
        }
    }
    if (best < old) {
        atomic_fetch_min_explicit(&values[int(i)], best, memory_order_relaxed);
        atomic_fetch_add_explicit(&counter[0], uint(1), memory_order_relaxed);
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    uvec4 extra;
};
layout(std430, binding = 0) buffer Block0 { uint b_values[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_counter[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uint none() {
    return 4294967295u;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint i = id.x;
    if ((i < 4u)) {
        b_counter[i] = 0u;
    }
    uint _e10 = b_params.info.z;
    if ((i < _e10)) {
        uint _e14 = none();
        b_values[i] = _e14;
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    uvec4 extra;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_cost[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_goals[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_values[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    Params params = b_params;
    if ((id_1.x >= params.info.w)) {
        return;
    }
    uint goal = b_goals[id_1.x];
    if ((goal < params.info.z)) {
        uint _e16 = b_cost[goal];
        if ((_e16 != 0u)) {
            b_values[goal] = 0u;
            return;
        } else {
            return;
        }
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_values[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_counter[]; };

)"),
NEMI_COMPUTE_GLSL(R"(ivec2 way(int k_3) {
    if ((k_3 < 4)) {
        return ivec2(((k_3 < 2) ? (1 - (2 * k_3)) : 0), ((k_3 >= 2) ? (5 - (2 * k_3)) : 0));
    }
    return ivec2((((k_3 - 2 * (k_3 / 2)) == 0) ? 1 : -1), ((k_3 < 6) ? 1 : -1));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint length_(int k_4) {
    return ((k_4 >= 4) ? 14u : 10u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint flag() {
    return 2147483648u;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 load_buf0_(uint k_5) {
    uint _e3 = b_cost[k_5];
    uint _e8 = b_cost[(k_5 + 1u)];
    uint _e13 = b_cost[(k_5 + 2u)];
    uint _e18 = b_cost[(k_5 + 3u)];
    return uvec4(_e3, _e8, _e13, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 row_buf1_(uint table, uint list, uint j_2) {
    uint _e8 = b_cost[table];
    uvec4 _e13 = load_buf0_(((table + 1u) + (4u * ((list * _e8) + j_2))));
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint first_buf2_(uint table_1, uint list_1, uint key) {
    uint low = 0u;
    uint high = 0u;
    uint count = b_cost[table_1];
    high = count;
    while(true) {
        uint _e9 = low;
        uint _e10 = high;
        if ((_e9 < _e10)) {
        } else {
            break;
        }
        {
            uint _e12 = low;
            uint _e13 = high;
            uint m = ((_e12 + _e13) / 2u);
            uint _e26 = b_cost[((table_1 + 1u) + (4u * ((list_1 * count) + m)))];
            if ((_e26 < key)) {
                low = (m + 1u);
            } else {
                high = m;
            }
        }
    }
    uint _e30 = low;
    return _e30;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool free_buf3_(uint base, uint width, uint height, int x, int y) {
    if (((((x < 0) || (y < 0)) || (x >= int(width))) || (y >= int(height)))) {
        return false;
    }
    uint _e24 = b_cost[((base + (uint(y) * width)) + uint(x))];
    return (_e24 != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool may_step_buf4_(uint base_1, uint width_1, uint height_1, int x_1, int y_1, int nx, int ny) {
    bool local_3 = false;
    bool _e7 = free_buf3_(base_1, width_1, height_1, nx, ny);
    if (!(_e7)) {
        return false;
    }
    if (((x_1 == nx) || (y_1 == ny))) {
        return true;
    }
    bool _e14 = free_buf3_(base_1, width_1, height_1, nx, y_1);
    if (_e14) {
        bool _e17 = free_buf3_(base_1, width_1, height_1, x_1, ny);
        local_3 = _e17;
    } else {
        local_3 = false;
    }
    bool _e19 = local_3;
    return _e19;
}

)"),
NEMI_COMPUTE_GLSL(R"(int after_buf5_(uint base_2, uint width_2, uint height_2, uint u, int k_6) {
    ivec2 _e5 = way(k_6);
    int x_6 = int((u - width_2 * (u / width_2)));
    int y_6 = int((u / width_2));
    bool _e14 = may_step_buf4_(base_2, width_2, height_2, x_6, y_6, (x_6 + _e5.x), (y_6 + _e5.y));
    if (!(_e14)) {
        return -1;
    }
    return ((((y_6 + _e5.y) * int(width_2)) + x_6) + _e5.x);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    uint best = 0u;
    int k = 0;
    int j = 0;
    bool local = false;
    Params params = b_params;
    uint i = id_2.x;
    if ((i >= params.info.z)) {
        return;
    }
    uint _e9 = b_cost[i];
    if ((_e9 == 0u)) {
        return;
    }
    uint old = b_values[int(i)];
    best = old;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e46 = k;
            k = (_e46 + 1);
        }
        loop_init = false;
        int _e20 = k;
        if ((_e20 < 8)) {
        } else {
            break;
        }
        {
            int _e27 = k;
            int _e28 = after_buf5_(0u, params.info.x, params.info.y, i, _e27);
            if ((_e28 < 0)) {
                continue;
            }
            uint there = b_values[_e28];
            uint _e34 = none();
            if ((there != _e34)) {
                uint _e36 = best;
                int _e37 = k;
                uint _e38 = length_(_e37);
                uint _e41 = b_cost[_e28];
                best = min(_e36, (there + (_e38 * _e41)));
            }
        }
    }
    if ((params.extra.z != 0u)) {
        uint table_4 = params.extra.y;
        uint _e56 = b_cost[table_4];
        int j_end2_ = int(_e56);
        uint _e59 = first_buf2_(table_4, 0u, i);
        j = int(_e59);
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e97 = j;
                j = (_e97 + 1);
            }
            loop_init_1 = false;
            int _e62 = j;
            if ((_e62 < j_end2_)) {
            } else {
                break;
            }
            {
                int _e65 = j;
                uvec4 _e67 = row_buf1_(table_4, 0u, uint(_e65));
                if ((_e67.x != i)) {
                    break;
                }
                uint to = _e67.y;
                uint _e72 = flag();
                if (!(((_e67.w & _e72) != 0u))) {
                    uint _e81 = b_cost[to];
                    local = (_e81 == 0u);
                } else {
                    local = true;
                }
                bool _e85 = local;
                if (_e85) {
                    continue;
                }
                uint there_1 = b_values[int(to)];
                uint _e90 = none();
                if ((there_1 != _e90)) {
                    uint _e92 = best;
                    best = min(_e92, (there_1 + _e67.z));
                }
            }
        }
    }
    uint _e99 = best;
    if ((_e99 < old)) {
        uint _e104 = best;
        uint _e105 = atomicMin(b_values[int(i)], _e104);
        uint _e109 = atomicAdd(b_counter[0], 1u);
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
NEMI_COMPUTE_GLSL(R"(uvec4 load_buf0_res(uint k_7) {
    uint _e3 = b_cost[k_7];
    uint _e8 = b_cost[(k_7 + 1u)];
    uint _e13 = b_cost[(k_7 + 2u)];
    uint _e18 = b_cost[(k_7 + 3u)];
    return uvec4(_e3, _e8, _e13, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 row_buf1_res(uint table_2, uint list_2, uint j_3) {
    uint _e8 = b_cost[table_2];
    uvec4 _e13 = load_buf0_res(((table_2 + 1u) + (4u * ((list_2 * _e8) + j_3))));
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint first_buf2_res(uint table_3, uint list_3, uint key_1) {
    uint low_1 = 0u;
    uint high_1 = 0u;
    uint count = b_cost[table_3];
    high_1 = count;
    while(true) {
        uint _e9 = low_1;
        uint _e10 = high_1;
        if ((_e9 < _e10)) {
        } else {
            break;
        }
        {
            uint _e12 = low_1;
            uint _e13 = high_1;
            uint m = ((_e12 + _e13) / 2u);
            uint _e26 = b_cost[((table_3 + 1u) + (4u * ((list_3 * count) + m)))];
            if ((_e26 < key_1)) {
                low_1 = (m + 1u);
            } else {
                high_1 = m;
            }
        }
    }
    uint _e30 = low_1;
    return _e30;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool free_buf3_res(uint base_3, uint width_3, uint height_3, int x_2, int y_2) {
    if (((((x_2 < 0) || (y_2 < 0)) || (x_2 >= int(width_3))) || (y_2 >= int(height_3)))) {
        return false;
    }
    uint _e24 = b_cost[((base_3 + (uint(y_2) * width_3)) + uint(x_2))];
    return (_e24 != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool may_step_buf4_res(uint base_4, uint width_4, uint height_4, int x_3, int y_3, int nx_1, int ny_1) {
    bool local_4 = false;
    bool _e7 = free_buf3_res(base_4, width_4, height_4, nx_1, ny_1);
    if (!(_e7)) {
        return false;
    }
    if (((x_3 == nx_1) || (y_3 == ny_1))) {
        return true;
    }
    bool _e14 = free_buf3_res(base_4, width_4, height_4, nx_1, y_3);
    if (_e14) {
        bool _e17 = free_buf3_res(base_4, width_4, height_4, x_3, ny_1);
        local_4 = _e17;
    } else {
        local_4 = false;
    }
    bool _e19 = local_4;
    return _e19;
}

)"),
NEMI_COMPUTE_GLSL(R"(int after_buf5_res(uint base_5, uint width_5, uint height_5, uint u_1, int k_8) {
    ivec2 _e5 = way(k_8);
    int x_6 = int((u_1 - width_5 * (u_1 / width_5)));
    int y_6 = int((u_1 / width_5));
    bool _e14 = may_step_buf4_res(base_5, width_5, height_5, x_6, y_6, (x_6 + _e5.x), (y_6 + _e5.y));
    if (!(_e14)) {
        return -1;
    }
    return ((((y_6 + _e5.y) * int(width_5)) + x_6) + _e5.x);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    uint way_var = 0u;
    bool local_1 = false;
    uint best_1 = 0u;
    int k_1 = 0;
    int j_1 = 0;
    bool local_2 = false;
    Params params = b_params;
    uint i = id_3.x;
    if ((i >= params.info.z)) {
        return;
    }
    bool linked = (params.extra.z != 0u);
    uint _e12 = none();
    way_var = (linked ? _e12 : 255u);
    uint here = b_values[i];
    uint _e20 = b_cost[i];
    if (((_e20 != 0u) && (here != 0u))) {
        uint _e28 = none();
        local_1 = (here != _e28);
    } else {
        local_1 = false;
    }
    bool _e31 = local_1;
    if (_e31) {
        uint _e32 = none();
        best_1 = _e32;
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e65 = k_1;
                k_1 = (_e65 + 1);
            }
            loop_init = false;
            int _e37 = k_1;
            if ((_e37 < 8)) {
            } else {
                break;
            }
            {
                int _e44 = k_1;
                int _e45 = after_buf5_res(0u, params.info.x, params.info.y, i, _e44);
                if ((_e45 < 0)) {
                    continue;
                }
                uint there = b_values[_e45];
                uint _e51 = none();
                if ((there == _e51)) {
                    continue;
                }
                int _e53 = k_1;
                uint _e54 = length_(_e53);
                uint _e57 = b_cost[_e45];
                uint all_ = (there + (_e54 * _e57));
                uint _e60 = best_1;
                if ((all_ < _e60)) {
                    best_1 = all_;
                    int _e62 = k_1;
                    way_var = uint(_e62);
                }
            }
        }
        if (linked) {
            uint table_4 = params.extra.y;
            uint _e71 = b_cost[table_4];
            int j_end4_ = int(_e71);
            uint _e74 = first_buf2_res(table_4, 0u, i);
            j_1 = int(_e74);
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e115 = j_1;
                    j_1 = (_e115 + 1);
                }
                loop_init_1 = false;
                int _e77 = j_1;
                if ((_e77 < j_end4_)) {
                } else {
                    break;
                }
                {
                    int _e80 = j_1;
                    uvec4 _e82 = row_buf1_res(table_4, 0u, uint(_e80));
                    if ((_e82.x != i)) {
                        break;
                    }
                    uint to = _e82.y;
                    uint edge = _e82.w;
                    uint _e87 = flag();
                    if (!(((edge & _e87) != 0u))) {
                        uint _e96 = b_cost[to];
                        local_2 = (_e96 == 0u);
                    } else {
                        local_2 = true;
                    }
                    bool _e100 = local_2;
                    if (_e100) {
                        continue;
                    }
                    uint there_1 = b_values[to];
                    uint _e104 = none();
                    if ((there_1 == _e104)) {
                        continue;
                    }
                    uint all_1 = (there_1 + _e82.z);
                    uint _e108 = best_1;
                    if ((all_1 < _e108)) {
                        best_1 = all_1;
                        way_var = (8u + (edge & 2147483647u));
                    }
                }
            }
        }
    }
    uint _e119 = way_var;
    b_out[i] = _e119;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    uvec4 extra;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec4 b_sources[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    Params params = b_params;
    uint i = id_4.x;
    uint side = params.extra.x;
    if ((i < 4u)) {
        b_counter[i] = 0u;
    }
    if ((i >= ((params.info.w * side) * side))) {
        return;
    }
    uvec4 source = b_sources[(i / (side * side))];
    uint _e21 = (side * side);
    uint place = (i - _e21 * (i / _e21));
    uint cell = ((((source.z + (place / side)) * params.info.x) + source.y) + (place - side * (place / side)));
    uint _e35 = none();
    b_values[i] = ((cell == source.x) ? 0u : _e35);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec4 b_sources[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_counter[]; };

)"),
NEMI_COMPUTE_GLSL(R"(bool free_buf0_(uint base_6, uint width_6, uint height_6, int x_4, int y_4) {
    if (((((x_4 < 0) || (y_4 < 0)) || (x_4 >= int(width_6))) || (y_4 >= int(height_6)))) {
        return false;
    }
    uint _e24 = b_cost[((base_6 + (uint(y_4) * width_6)) + uint(x_4))];
    return (_e24 != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool may_step_buf1_(uint base_7, uint width_7, uint height_7, int x_5, int y_5, int nx_2, int ny_2) {
    bool local_5 = false;
    bool _e7 = free_buf0_(base_7, width_7, height_7, nx_2, ny_2);
    if (!(_e7)) {
        return false;
    }
    if (((x_5 == nx_2) || (y_5 == ny_2))) {
        return true;
    }
    bool _e14 = free_buf0_(base_7, width_7, height_7, nx_2, y_5);
    if (_e14) {
        bool _e17 = free_buf0_(base_7, width_7, height_7, x_5, ny_2);
        local_5 = _e17;
    } else {
        local_5 = false;
    }
    bool _e19 = local_5;
    return _e19;
}

)"),
NEMI_COMPUTE_GLSL(R"(int after_buf2_(uint base_8, uint width_8, uint height_8, uint u_2, int k_9) {
    ivec2 _e5 = way(k_9);
    int x_6 = int((u_2 - width_8 * (u_2 / width_8)));
    int y_6 = int((u_2 / width_8));
    bool _e14 = may_step_buf1_(base_8, width_8, height_8, x_6, y_6, (x_6 + _e5.x), (y_6 + _e5.y));
    if (!(_e14)) {
        return -1;
    }
    return ((((y_6 + _e5.y) * int(width_8)) + x_6) + _e5.x);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_5 = gl_GlobalInvocationID;
    uint best_2 = 0u;
    int k_2 = 0;
    Params params = b_params;
    uint i = id_5.x;
    uint side = params.extra.x;
    if ((i >= ((params.info.w * side) * side))) {
        return;
    }
    uvec4 source = b_sources[(i / (side * side))];
    uint width_9 = (source.w & 65535u);
    uint height_9 = (source.w >> 16u);
    uint _e22 = (side * side);
    uint place = (i - _e22 * (i / _e22));
    uint x_7 = (place - side * (place / side));
    uint y_7 = (place / side);
    if (((x_7 >= width_9) || (y_7 >= height_9))) {
        return;
    }
    uint cell = ((((source.z + y_7) * params.info.x) + source.y) + x_7);
    uint price = b_cost[cell];
    if ((price == 0u)) {
        return;
    }
    uint base_9 = (i - place);
    uint old = b_values[int(i)];
    best_2 = old;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e103 = k_2;
            k_2 = (_e103 + 1);
        }
        loop_init = false;
        int _e51 = k_2;
        if ((_e51 < 8)) {
        } else {
            break;
        }
        {
            int _e58 = k_2;
            int _e59 = after_buf2_(0u, params.info.x, params.info.y, cell, _e58);
            if ((_e59 < 0)) {
                continue;
            }
            uint _e62 = uint(_e59);
            uint _e64 = params.info.x;
            uint nx_3 = (_e62 - _e64 * (_e62 / _e64));
            uint ny_3 = (uint(_e59) / params.info.x);
            if (((((nx_3 < source.y) || (ny_3 < source.z)) || (nx_3 >= (source.y + width_9))) || (ny_3 >= (source.z + height_9)))) {
                continue;
            }
            uint there = b_values[int(((base_9 + ((ny_3 - source.z) * side)) + (nx_3 - source.y)))];
            uint _e94 = none();
            if ((there != _e94)) {
                uint _e96 = best_2;
                int _e97 = k_2;
                uint _e98 = length_(_e97);
                best_2 = min(_e96, (there + (_e98 * price)));
            }
        }
    }
    uint _e105 = best_2;
    if ((_e105 < old)) {
        uint _e110 = best_2;
        uint _e111 = atomicMin(b_values[int(i)], _e110);
        uint _e115 = atomicAdd(b_counter[0], 1u);
        return;
    } else {
        return;
    }
}

)")};

inline Kernel clear() {
    return {joined(kMetal, {0, 1, 2, 3}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5}), 2};
}

inline Kernel plant() {
    return {joined(kMetal, {0, 1, 4}),
            joined(kGlsl, {0, 6, 7, 8, 3, 9}), 3};
}

inline Kernel sweep() {
    return {joined(kMetal, {0, 1, 5, 2, 6, 7, 8, 9, 10, 11, 12, 13, 14}),
            joined(kGlsl, {0, 6, 10, 11, 3, 4, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21}), 3};
}

inline Kernel directions() {
    return {joined(kMetal, {0, 1, 2, 5, 6, 7, 8, 9, 10, 11, 12, 13, 15}),
            joined(kGlsl, {0, 6, 22, 23, 3, 4, 12, 13, 14, 24, 25, 26, 27, 28, 29, 30}), 3};
}

inline Kernel clusterClear() {
    return {joined(kMetal, {0, 1, 2, 16}),
            joined(kGlsl, {0, 31, 10, 11, 3, 4, 32}), 3};
}

inline Kernel clusterSweep() {
    return {joined(kMetal, {0, 1, 5, 2, 6, 17, 18, 19, 20}),
            joined(kGlsl, {0, 6, 33, 8, 34, 3, 4, 12, 13, 35, 36, 37, 38}), 4};
}

} // namespace nemi::compute::grid_field
