// Made by tools/fledge/shaders.py from volume_paths.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::volume_paths {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 size_;
    uint4 info;
    uint4 extra;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint none() {
    return uint(4294967295u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint sum(uint a, uint b) {
    return select(a + b, none(), (a + b) < a);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint volume_steps_distance_(int3 a, int3 b) {
    int3 d = abs(a - b);
    int most = max(d.x, max(d.y, d.z));
    int least = min(d.x, min(d.y, d.z));
    int middle = d.x + d.y + d.z - most - least;
    return uint(17 * least + 14 * (middle - least) + 10 * (most - middle));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 place(uint4 size_, uint cell) {
    return int3(int(cell / (size_.z * size_.y)), int((cell / size_.z) % size_.y), int(cell % size_.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint distance_(uint4 size_, uint a, uint b) {
    return volume_steps_distance_(place(size_, a), place(size_, b));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool before(uint4 a, uint4 b) {
    if (a.x != b.x) {
        return a.x < b.x;
    }
    if (a.y != b.y) {
        return a.y < b.y;
    }
    if (a.z != b.z) {
        return a.z < b.z;
    }
    return a.w < b.w;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 way(int k) {
    int m = select(k + 1, k, k < 13);
    return int3((m % 3) - 1, ((m / 3) % 3) - 1, m / 9 - 1);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint number_of(uint4 size_, int3 at) {
    return uint(at.z) + (size_.z * (uint(at.y) + (size_.y * uint(at.x))));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint flag() {
    return uint(2147483648u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void push_buf0(device uint4* heap, uint base, uint n, uint4 item) {
    uint k = n;
    while (k > 0u) {
        uint above = (k - 1u) / 2u;
        uint4 other = heap[base + above];
        if (!before(item, other)) {
            break;
        }
        heap[base + k] = other;
        k = above;
    }
    heap[base + k] = item;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint offer_buf1(device uint4* heap, uint base, uint room, uint n, uint4 item) {
    if (n >= room) {
        return n;
    }
    push_buf0(heap, base, n, item);
    return n + 1u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 load_buf2(const device uint* words, uint k) {
    return uint4(words[k], words[k + 1u], words[k + 2u], words[k + 3u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 row_buf3(const device uint* words, uint table, uint list, uint j) {
    return load_buf2(words, (table + 1u) + (4u * ((list * words[table]) + j)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint guess_buf4(const device uint* cells, device uint* scratch, uint4 size_, uint count, uint at, uint goal, uint cell) {
    uint best = distance_(size_, cell, goal);
    for (int e = 0, e_end1 = int(count); e < e_end1; e++) {
        uint start = row_buf3(cells, size_.w, uint(2), uint(e)).x;
        best = min(best, sum(distance_(size_, cell, start), scratch[at + uint(e)]));
    }
    return best;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint first_buf5(const device uint* words, uint table, uint list, uint key) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool solid_buf6(const device uint* cells, uint4 size_, int3 at) {
    if ((((((at.x < 0) || (at.y < 0)) || (at.z < 0)) || (at.x >= int(size_.x))) || (at.y >= int(size_.y))) || (at.z >= int(size_.z))) {
        return true;
    }
    return cells[number_of(size_, at)] != 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool across_buf7(const device uint* cells, uint4 size_, int3 at, int3 d) {
    if (axes(d) == 1) {
        return true;
    }
    if (d.x != 0) {
        if (solid_buf6(cells, size_, at + int3(d.x, 0, 0))) {
            return false;
        }
    }
    if (d.y != 0) {
        if (solid_buf6(cells, size_, at + int3(0, d.y, 0))) {
            return false;
        }
    }
    if (d.z != 0) {
        if (solid_buf6(cells, size_, at + int3(0, 0, d.z))) {
            return false;
        }
    }
    return true;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 pop_buf8(device uint4* heap, uint base, uint n) {
    uint4 top = heap[base];
    uint left = n - 1u;
    uint4 last = heap[base + left];
    uint k = uint(0);
    while (true) {
        uint c = (2u * k) + 1u;
        if (c >= left) {
            break;
        }
        uint4 child = heap[base + c];
        if ((c + 1u) < left) {
            uint4 right = heap[(base + c) + 1u];
            if (before(right, child)) {
                child = right;
                c = c + 1u;
            }
        }
        if (!before(child, last)) {
            break;
        }
        heap[base + k] = child;
        k = c;
    }
    if (left > 0u) {
        heap[base + k] = last;
    }
    return top;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void weigh_buf9(const device uint* cells, device uint* scratch, uint4 size_, uint count, uint at, uint goal) {
    for (int e = 0, e_end2 = int(count); e < e_end2; e++) {
        uint4 link = row_buf3(cells, size_.w, uint(2), uint(e));
        scratch[at + uint(e)] = sum(link.z, distance_(size_, link.y, goal));
        scratch[(at + count) + uint(e)] = uint(0);
    }
    for (int turn = 0, turn_end3 = int(count); turn < turn_end3; turn++) {
        uint best = count;
        uint least = none();
        for (int e = 0, e_end4 = int(count); e < e_end4; e++) {
            if ((scratch[(at + count) + uint(e)] != 0u) || (scratch[at + uint(e)] >= least)) {
                continue;
            }
            least = scratch[at + uint(e)];
            best = uint(e);
        }
        if (best == count) {
            break;
        }
        scratch[(at + count) + best] = uint(1);
        uint done = row_buf3(cells, size_.w, uint(2), best).x;
        for (int f = 0, f_end5 = int(count); f < f_end5; f++) {
            if (scratch[(at + count) + uint(f)] != 0u) {
                continue;
            }
            uint4 link = row_buf3(cells, size_.w, uint(2), uint(f));
            uint sum_var = sum(sum(link.z, distance_(size_, link.y, done)), least);
            if (sum_var < scratch[at + uint(f)]) {
                scratch[at + uint(f)] = sum_var;
            }
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* cells [[buffer(0)]], const device uint4* queries [[buffer(1)]], device uint* scratch [[buffer(2)]], device uint4* items [[buffer(3)]], device uint4* results [[buffer(4)]], device uint* path [[buffer(5)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint4 size_ = params.size_;
    uint count = (size_.x * size_.y) * size_.z;
    uint4 query = queries[i];
    uint start = query.x;
    uint goal = query.y;
    uint costs = i * params.info.z;
    uint before_var = costs + count;
    uint weights = before_var + count;
    uint base = i * params.info.w;
    uint room = params.info.w;
    uint edges = uint(0);
    if (params.info.y != 0u) {
        edges = cells[size_.w];
    }
    for (int c = 0, c_end6 = int(count); c < c_end6; c++) {
        scratch[costs + uint(c)] = none();
        scratch[before_var + uint(c)] = none();
    }
    weigh_buf9(cells, scratch, size_, edges, weights, goal);
    scratch[costs + start] = uint(0);
    uint least = guess_buf4(cells, scratch, size_, edges, weights, goal, start);
    uint nearest = start;
    uint n = offer_buf1(items, base, room, uint(0), uint4(least, 0u, start, 0u));
    uint state = uint(0);
    uint settled = uint(0);
    bool found = false;
    while (n > 0u) {
        uint4 top = pop_buf8(items, base, n);
        n = n - 1u;
        uint u = top.z;
        uint here = scratch[costs + u];
        if (top.y != here) {
            continue;
        }
        if (u == goal) {
            found = true;
            break;
        }
        settled = settled + 1u;
        if (settled > query.z) {
            break;
        }
        uint left = guess_buf4(cells, scratch, size_, edges, weights, goal, u);
        if ((left < least) || ((left == least) && (u < nearest))) {
            nearest = u;
            least = left;
        }
        int3 at = place(size_, u);
        for (int k = 0, k_end7 = 26; k < k_end7; k++) {
            int3 d = way(k);
            if (solid_buf6(cells, size_, at + d)) {
                continue;
            }
            if (!across_buf7(cells, size_, at, d)) {
                continue;
            }
            uint next = here + length_(d);
            uint v = number_of(size_, at + d);
            if (next >= scratch[costs + v]) {
                continue;
            }
            scratch[costs + v] = next;
            scratch[before_var + v] = u;
            uint h = guess_buf4(cells, scratch, size_, edges, weights, goal, v);
            uint m = offer_buf1(items, base, room, n, uint4(next + h, next, v, 0u));
            if (m == n) {
                state = state | 2u;
            }
            n = m;
        }
        if (edges == 0u) {
            continue;
        }
        for (int j = int(first_buf5(cells, size_.w, uint(0), u)), j_end8 = int(edges); j < j_end8; j++) {
            uint4 link = row_buf3(cells, size_.w, uint(0), uint(j));
            if (link.x != u) {
                break;
            }
            if (((link.w & flag()) != 0u) || (link.y >= count)) {
                continue;
            }
            if (cells[link.y] != 0u) {
                continue;
            }
            uint next = here + link.z;
            if (next >= scratch[costs + link.y]) {
                continue;
            }
            scratch[costs + link.y] = next;
            scratch[before_var + link.y] = u | flag();
            uint h = guess_buf4(cells, scratch, size_, edges, weights, goal, link.y);
            uint m = offer_buf1(items, base, room, n, uint4(next + h, next, link.y, 0u));
            if (m == n) {
                state = state | 2u;
            }
            n = m;
        }
    }
    uint end = select(nearest, goal, found);
    uint length__var = uint(1);
    uint c = end;
    while (c != start) {
        length__var = length__var + 1u;
        c = scratch[before_var + c] & 2147483647u;
    }
    if (length__var > params.extra.x) {
        state = state | 4u;
    } else {
        uint k = (i * params.extra.x) + length__var;
        c = end;
        while (c != start) {
            uint p = scratch[before_var + c];
            k = k - 1u;
            path[k] = c | (p & flag());
            c = p & 2147483647u;
        }
        path[k - 1u] = start;
    }
    results[i] = uint4(select(uint(0), uint(1), found), settled, length__var, state);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 size;
    uvec4 info;
    uvec4 extra;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_cells[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec4 b_queries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_scratch[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uvec4 b_items[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { uvec4 b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) buffer Block5 { uint b_path[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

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
NEMI_COMPUTE_GLSL(R"(ivec3 place(uvec4 size, uint cell) {
    uint _e8 = (cell / size.z);
    uint _e9 = size.y;
    uint _e12 = size.z;
    return ivec3(int((cell / (size.z * size.y))), int((_e8 - _e9 * (_e8 / _e9))), int((cell - _e12 * (cell / _e12))));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint distance_(uvec4 size_1, uint a_1, uint b_1) {
    ivec3 _e3 = place(size_1, a_1);
    ivec3 _e4 = place(size_1, b_1);
    ivec3 d_3_ = abs((_e3 - _e4));
    int most_4_ = max(d_3_.x, max(d_3_.y, d_3_.z));
    int least_5_ = min(d_3_.x, min(d_3_.y, d_3_.z));
    int middle_6_ = ((((d_3_.x + d_3_.y) + d_3_.z) - most_4_) - least_5_);
    return uint((((17 * least_5_) + (14 * (middle_6_ - least_5_))) + (10 * (most_4_ - middle_6_))));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool before(uvec4 a_2, uvec4 b_2) {
    if ((a_2.x != b_2.x)) {
        return (a_2.x < b_2.x);
    }
    if ((a_2.y != b_2.y)) {
        return (a_2.y < b_2.y);
    }
    if ((a_2.z != b_2.z)) {
        return (a_2.z < b_2.z);
    }
    return (a_2.w < b_2.w);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint number_of(uvec4 size_2, ivec3 at) {
    return (uint(at.z) + (size_2.z * (uint(at.y) + (size_2.y * uint(at.x)))));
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
NEMI_COMPUTE_GLSL(R"(uint flag() {
    return 2147483648u;
}

)"),
NEMI_COMPUTE_GLSL(R"(void push_buf0_(uint base, uint n_1, uvec4 item) {
    uint k_2 = 0u;
    k_2 = n_1;
    while(true) {
        uint _e4 = k_2;
        if ((_e4 > 0u)) {
        } else {
            break;
        }
        {
            uint _e7 = k_2;
            uint above = ((_e7 - 1u) / 2u);
            uvec4 other = b_items[(base + above)];
            bool _e16 = before(item, other);
            if (!(_e16)) {
                break;
            }
            uint _e19 = k_2;
            b_items[(base + _e19)] = other;
            k_2 = above;
        }
    }
    uint _e23 = k_2;
    b_items[(base + _e23)] = item;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint offer_buf1_(uint base_1, uint room, uint n_2, uvec4 item_1) {
    if ((n_2 >= room)) {
        return n_2;
    }
    push_buf0_(base_1, n_2, item_1);
    return (n_2 + 1u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 load_buf2_(uint k_3) {
    uint _e3 = b_cells[k_3];
    uint _e8 = b_cells[(k_3 + 1u)];
    uint _e13 = b_cells[(k_3 + 2u)];
    uint _e18 = b_cells[(k_3 + 3u)];
    return uvec4(_e3, _e8, _e13, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 row_buf3_(uint table, uint list, uint j_1) {
    uint _e8 = b_cells[table];
    uvec4 _e13 = load_buf2_(((table + 1u) + (4u * ((list * _e8) + j_1))));
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint guess_buf4_(uvec4 size_3, uint count, uint at_1, uint goal, uint cell_1) {
    uint best = 0u;
    int e = 0;
    uint _e5 = distance_(size_3, cell_1, goal);
    best = _e5;
    int e_end7_ = int(count);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e29 = e;
            e = (_e29 + 1);
        }
        loop_init = false;
        int _e10 = e;
        if ((_e10 < e_end7_)) {
        } else {
            break;
        }
        {
            int _e14 = e;
            uvec4 _e16 = row_buf3_(size_3.w, 2u, uint(_e14));
            uint start = _e16.x;
            uint _e18 = best;
            uint _e19 = distance_(size_3, cell_1, start);
            int _e21 = e;
            uint _e25 = b_scratch[(at_1 + uint(_e21))];
            uint _e26 = sum(_e19, _e25);
            best = min(_e18, _e26);
        }
    }
    uint _e31 = best;
    return _e31;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint first_buf5_(uint table_1, uint list_1, uint key) {
    uint low = 0u;
    uint high = 0u;
    uint count_2 = b_cells[table_1];
    high = count_2;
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
            uint _e26 = b_cells[((table_1 + 1u) + (4u * ((list_1 * count_2) + m)))];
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
NEMI_COMPUTE_GLSL(R"(bool solid_buf6_(uvec4 size_4, ivec3 at_2) {
    if (((((((at_2.x < 0) || (at_2.y < 0)) || (at_2.z < 0)) || (at_2.x >= int(size_4.x))) || (at_2.y >= int(size_4.y))) || (at_2.z >= int(size_4.z)))) {
        return true;
    }
    uint _e30 = number_of(size_4, at_2);
    uint _e32 = b_cells[_e30];
    return (_e32 != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool across_buf7_(uvec4 size_5, ivec3 at_3, ivec3 d_2) {
    int _e3 = axes(d_2);
    if ((_e3 == 1)) {
        return true;
    }
    if ((d_2.x != 0)) {
        bool _e15 = solid_buf6_(size_5, (at_3 + ivec3(d_2.x, 0, 0)));
        if (_e15) {
            return false;
        }
    }
    if ((d_2.y != 0)) {
        bool _e25 = solid_buf6_(size_5, (at_3 + ivec3(0, d_2.y, 0)));
        if (_e25) {
            return false;
        }
    }
    if ((d_2.z != 0)) {
        bool _e35 = solid_buf6_(size_5, (at_3 + ivec3(0, 0, d_2.z)));
        if (_e35) {
            return false;
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 pop_buf8_(uint base_2, uint n_3) {
    uint k_4 = 0u;
    uint c_2 = 0u;
    uvec4 child = uvec4(0u);
    uvec4 top = b_items[base_2];
    uint left = (n_3 - 1u);
    uvec4 last = b_items[(base_2 + left)];
    while(true) {
        if (true) {
        } else {
            break;
        }
        {
            uint _e15 = k_4;
            c_2 = ((2u * _e15) + 1u);
            uint _e20 = c_2;
            if ((_e20 >= left)) {
                break;
            }
            uint _e23 = c_2;
            uvec4 _e26 = b_items[(base_2 + _e23)];
            child = _e26;
            uint _e28 = c_2;
            if (((_e28 + 1u) < left)) {
                uint _e33 = c_2;
                uvec4 right = b_items[((base_2 + _e33) + 1u)];
                uvec4 _e39 = child;
                bool _e40 = before(right, _e39);
                if (_e40) {
                    child = right;
                    uint _e41 = c_2;
                    c_2 = (_e41 + 1u);
                }
            }
            uvec4 _e44 = child;
            bool _e45 = before(_e44, last);
            if (!(_e45)) {
                break;
            }
            uint _e48 = k_4;
            uvec4 _e51 = child;
            b_items[(base_2 + _e48)] = _e51;
            uint _e52 = c_2;
            k_4 = _e52;
        }
    }
    if ((left > 0u)) {
        uint _e56 = k_4;
        b_items[(base_2 + _e56)] = last;
    }
    return top;
}

)"),
NEMI_COMPUTE_GLSL(R"(void weigh_buf9_(uvec4 size_6, uint count_1, uint at_4, uint goal_1) {
    int e_1 = 0;
    int turn = 0;
    uint best_1 = 0u;
    uint least_1 = 0u;
    int e_2 = 0;
    bool local = false;
    int f = 0;
    int e_end8_ = int(count_1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e31 = e_1;
            e_1 = (_e31 + 1);
        }
        loop_init_1 = false;
        int _e7 = e_1;
        if ((_e7 < e_end8_)) {
        } else {
            break;
        }
        {
            int _e11 = e_1;
            uvec4 _e13 = row_buf3_(size_6.w, 2u, uint(_e11));
            int _e15 = e_1;
            uint _e21 = distance_(size_6, _e13.y, goal_1);
            uint _e22 = sum(_e13.z, _e21);
            b_scratch[(at_4 + uint(_e15))] = _e22;
            int _e25 = e_1;
            b_scratch[((at_4 + count_1) + uint(_e25))] = 0u;
        }
    }
    int turn_end9_ = int(count_1);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e133 = turn;
            turn = (_e133 + 1);
        }
        loop_init_2 = false;
        int _e36 = turn;
        if ((_e36 < turn_end9_)) {
        } else {
            break;
        }
        {
            best_1 = count_1;
            uint _e39 = none();
            least_1 = _e39;
            int e_end10_ = int(count_1);
            e_2 = 0;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e77 = e_2;
                    e_2 = (_e77 + 1);
                }
                loop_init_3 = false;
                int _e44 = e_2;
                if ((_e44 < e_end10_)) {
                } else {
                    break;
                }
                {
                    int _e48 = e_2;
                    uint _e52 = b_scratch[((at_4 + count_1) + uint(_e48))];
                    if (!((_e52 != 0u))) {
                        int _e59 = e_2;
                        uint _e63 = b_scratch[(at_4 + uint(_e59))];
                        uint _e64 = least_1;
                        local = (_e63 >= _e64);
                    } else {
                        local = true;
                    }
                    bool _e67 = local;
                    if (_e67) {
                        continue;
                    }
                    int _e69 = e_2;
                    uint _e73 = b_scratch[(at_4 + uint(_e69))];
                    least_1 = _e73;
                    int _e74 = e_2;
                    best_1 = uint(_e74);
                }
            }
            uint _e79 = best_1;
            if ((_e79 == count_1)) {
                break;
            }
            uint _e83 = best_1;
            b_scratch[((at_4 + count_1) + _e83)] = 1u;
            uint _e89 = best_1;
            uvec4 _e90 = row_buf3_(size_6.w, 2u, _e89);
            uint done = _e90.x;
            int f_end11_ = int(count_1);
            f = 0;
            bool loop_init_4 = true;
            while(true) {
                if (!loop_init_4) {
                    int _e130 = f;
                    f = (_e130 + 1);
                }
                loop_init_4 = false;
                int _e95 = f;
                if ((_e95 < f_end11_)) {
                } else {
                    break;
                }
                {
                    int _e99 = f;
                    uint _e103 = b_scratch[((at_4 + count_1) + uint(_e99))];
                    if ((_e103 != 0u)) {
                        continue;
                    }
                    int _e108 = f;
                    uvec4 _e110 = row_buf3_(size_6.w, 2u, uint(_e108));
                    uint _e113 = distance_(size_6, _e110.y, done);
                    uint _e114 = sum(_e110.z, _e113);
                    uint _e115 = least_1;
                    uint _e116 = sum(_e114, _e115);
                    int _e118 = f;
                    uint _e122 = b_scratch[(at_4 + uint(_e118))];
                    if ((_e116 < _e122)) {
                        int _e125 = f;
                        b_scratch[(at_4 + uint(_e125))] = _e116;
                    }
                }
            }
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint edges = 0u;
    int c = 0;
    uint least = 0u;
    uint nearest = 0u;
    uint n = 0u;
    uint state = 0u;
    uint settled = 0u;
    bool found = false;
    int k = 0;
    int j = 0;
    uint length_var = 1u;
    uint c_1 = 0u;
    uint k_1 = 0u;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.x)) {
        return;
    }
    uvec4 size_7 = params.size;
    uint count_3 = ((size_7.x * size_7.y) * size_7.z);
    uvec4 query = b_queries[i];
    uint start_1 = query.x;
    uint goal_2 = query.y;
    uint costs = (i * params.info.z);
    uint before_var = (costs + count_3);
    uint weights = (before_var + count_3);
    uint base_3 = (i * params.info.w);
    uint room_1 = params.info.w;
    if ((params.info.y != 0u)) {
        uint _e37 = b_cells[size_7.w];
        edges = _e37;
    }
    int c_end12_ = int(count_3);
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e56 = c;
            c = (_e56 + 1);
        }
        loop_init_5 = false;
        int _e41 = c;
        if ((_e41 < c_end12_)) {
        } else {
            break;
        }
        {
            int _e44 = c;
            uint _e48 = none();
            b_scratch[(costs + uint(_e44))] = _e48;
            int _e50 = c;
            uint _e54 = none();
            b_scratch[(before_var + uint(_e50))] = _e54;
        }
    }
    uint _e58 = edges;
    weigh_buf9_(size_7, _e58, weights, goal_2);
    b_scratch[(costs + start_1)] = 0u;
    uint _e63 = edges;
    uint _e64 = guess_buf4_(size_7, _e63, weights, goal_2, start_1);
    least = _e64;
    nearest = start_1;
    uint _e68 = least;
    uint _e72 = offer_buf1_(base_3, room_1, 0u, uvec4(_e68, 0u, start_1, 0u));
    n = _e72;
    while(true) {
        uint _e80 = n;
        if ((_e80 > 0u)) {
        } else {
            break;
        }
        {
            uint _e83 = n;
            uvec4 _e84 = pop_buf8_(base_3, _e83);
            uint _e85 = n;
            n = (_e85 - 1u);
            uint u = _e84.z;
            uint here = b_scratch[(costs + u)];
            if ((_e84.y != here)) {
                continue;
            }
            if ((u == goal_2)) {
                found = true;
                break;
            }
            uint _e97 = settled;
            settled = (_e97 + 1u);
            uint _e100 = settled;
            if ((_e100 > query.z)) {
                break;
            }
            uint _e103 = edges;
            uint _e104 = guess_buf4_(size_7, _e103, weights, goal_2, u);
            uint _e105 = least;
            uint _e107 = least;
            uint _e109 = nearest;
            if (((_e104 < _e105) || ((_e104 == _e107) && (u < _e109)))) {
                nearest = u;
                least = _e104;
            }
            ivec3 _e113 = place(size_7, u);
            k = 0;
            bool loop_init_6 = true;
            while(true) {
                if (!loop_init_6) {
                    int _e172 = k;
                    k = (_e172 + 1);
                }
                loop_init_6 = false;
                int _e117 = k;
                if ((_e117 < 26)) {
                } else {
                    break;
                }
                {
                    int k_14_ = k;
                    int m_15_ = ((k_14_ < 13) ? k_14_ : (k_14_ + 1));
                    int _e130 = (m_15_ / 3);
                    ivec3 d_3 = ivec3(((m_15_ - 3 * (m_15_ / 3)) - 1), ((_e130 - 3 * (_e130 / 3)) - 1), ((m_15_ / 9) - 1));
                    bool _e141 = solid_buf6_(size_7, (_e113 + d_3));
                    if (_e141) {
                        continue;
                    }
                    bool _e142 = across_buf7_(size_7, _e113, d_3);
                    if (!(_e142)) {
                        continue;
                    }
                    uint _e144 = length_(d_3);
                    uint next = (here + _e144);
                    uint _e147 = number_of(size_7, (_e113 + d_3));
                    uint _e151 = b_scratch[(costs + _e147)];
                    if ((next >= _e151)) {
                        continue;
                    }
                    b_scratch[(costs + _e147)] = next;
                    b_scratch[(before_var + _e147)] = u;
                    uint _e159 = edges;
                    uint _e160 = guess_buf4_(size_7, _e159, weights, goal_2, _e147);
                    uint _e161 = n;
                    uint _e165 = offer_buf1_(base_3, room_1, _e161, uvec4((next + _e160), next, _e147, 0u));
                    uint _e166 = n;
                    if ((_e165 == _e166)) {
                        uint _e168 = state;
                        state = (_e168 | 2u);
                    }
                    n = _e165;
                }
            }
            uint _e174 = edges;
            if ((_e174 == 0u)) {
                continue;
            }
            uint _e177 = edges;
            int j_end16_ = int(_e177);
            uint _e181 = first_buf5_(size_7.w, 0u, u);
            j = int(_e181);
            bool loop_init_7 = true;
            while(true) {
                if (!loop_init_7) {
                    int _e240 = j;
                    j = (_e240 + 1);
                }
                loop_init_7 = false;
                int _e184 = j;
                if ((_e184 < j_end16_)) {
                } else {
                    break;
                }
                {
                    int _e188 = j;
                    uvec4 _e190 = row_buf3_(size_7.w, 0u, uint(_e188));
                    if ((_e190.x != u)) {
                        break;
                    }
                    uint _e194 = flag();
                    if ((((_e190.w & _e194) != 0u) || (_e190.y >= count_3))) {
                        continue;
                    }
                    uint _e204 = b_cells[_e190.y];
                    if ((_e204 != 0u)) {
                        continue;
                    }
                    uint next_1 = (here + _e190.z);
                    uint _e213 = b_scratch[(costs + _e190.y)];
                    if ((next_1 >= _e213)) {
                        continue;
                    }
                    b_scratch[(costs + _e190.y)] = next_1;
                    uint _e223 = flag();
                    b_scratch[(before_var + _e190.y)] = (u | _e223);
                    uint _e225 = edges;
                    uint _e227 = guess_buf4_(size_7, _e225, weights, goal_2, _e190.y);
                    uint _e228 = n;
                    uint _e233 = offer_buf1_(base_3, room_1, _e228, uvec4((next_1 + _e227), next_1, _e190.y, 0u));
                    uint _e234 = n;
                    if ((_e233 == _e234)) {
                        uint _e236 = state;
                        state = (_e236 | 2u);
                    }
                    n = _e233;
                }
            }
        }
    }
    uint _e242 = nearest;
    bool _e243 = found;
    uint end = (_e243 ? goal_2 : _e242);
    c_1 = end;
    while(true) {
        uint _e248 = c_1;
        if ((_e248 != start_1)) {
        } else {
            break;
        }
        {
            uint _e250 = length_var;
            length_var = (_e250 + 1u);
            uint _e254 = c_1;
            uint _e257 = b_scratch[(before_var + _e254)];
            c_1 = (_e257 & 2147483647u);
        }
    }
    uint _e260 = length_var;
    if ((_e260 > params.extra.x)) {
        uint _e264 = state;
        state = (_e264 | 4u);
    } else {
        uint _e270 = length_var;
        k_1 = ((i * params.extra.x) + _e270);
        c_1 = end;
        while(true) {
            uint _e273 = c_1;
            if ((_e273 != start_1)) {
            } else {
                break;
            }
            {
                uint _e276 = c_1;
                uint p = b_scratch[(before_var + _e276)];
                uint _e280 = k_1;
                k_1 = (_e280 - 1u);
                uint _e284 = k_1;
                uint _e286 = c_1;
                uint _e287 = flag();
                b_path[_e284] = (_e286 | (p & _e287));
                c_1 = (p & 2147483647u);
            }
        }
        uint _e293 = k_1;
        b_path[(_e293 - 1u)] = start_1;
    }
    bool _e301 = found;
    uint _e303 = settled;
    uint _e304 = length_var;
    uint _e305 = state;
    b_results[i] = uvec4((_e301 ? 1u : 0u), _e303, _e304, _e305);
    return;
}

)")};

inline Kernel search() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27}), 6};
}

} // namespace nemi::compute::volume_paths
