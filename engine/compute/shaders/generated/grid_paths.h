// Made by tools/fledge/shaders.py from grid_paths.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::grid_paths {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Aim {
    uint goal;
    bool from_goal;
    uint width;
    uint unit;
    uint table;
    uint count;
    uint at;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 caps;
    uint4 extra;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint none() {
    return uint(4294967295u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint links_none() {
    return uint(4294967295u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint sum(uint a, uint b) {
    return select(a + b, links_none(), (a + b) < a);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint root(uint n) {
    uint left = n;
    uint r = uint(0);
    uint bit = uint(1073741824);
    while (bit > left) {
        bit = bit >> 2;
    }
    while (bit != 0u) {
        if (left >= (r + bit)) {
            left = left - (r + bit);
            r = (r >> 1) + bit;
        } else {
            r = r >> 1;
        }
        bit = bit >> 2;
    }
    return r;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint distance_(uint width, uint unit, uint a, uint b) {
    int dx = abs(int(a % width) - int(b % width));
    int dy = abs(int(a / width) - int(b / width));
    if (unit == 0u) {
        return root(100u * uint(dx * dx + dy * dy));
    }
    return ((10u * uint(max(dx, dy))) + (4u * uint(min(dx, dy)))) * unit;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint parent(uint p) {
    return p & 2147483647u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint trace_buf0(device uint* scratch, device uint* path, uint before_var, uint start, uint goal, uint at, uint room) {
    uint count = uint(1);
    uint c = goal;
    while (c != start) {
        count = count + 1u;
        c = parent(scratch[before_var + c]);
    }
    if (count > room) {
        return count;
    }
    uint k = at + count;
    c = goal;
    while (c != start) {
        uint p = scratch[before_var + c];
        k = k - 1u;
        path[k] = c | (p & flag());
        c = parent(p);
    }
    path[k - 1u] = start;
    return count;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 load_buf1(const device uint* words, uint k) {
    return uint4(words[k], words[k + 1u], words[k + 2u], words[k + 3u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 row_buf2(const device uint* words, uint table, uint list, uint j) {
    return load_buf1(words, (table + 1u) + (4u * ((list * words[table]) + j)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint guess_buf3(const device uint* cost, device uint* weights, S1_Aim aim, uint cell) {
    uint best = distance_(aim.width, aim.unit, cell, aim.goal);
    for (int e = 0, e_end1 = int(aim.count); e < e_end1; e++) {
        uint4 link = row_buf2(cost, aim.table, uint(2), uint(e));
        uint near = distance_(aim.width, aim.unit, cell, select(link.x, link.y, aim.from_goal));
        best = min(best, sum(near, weights[aim.at + uint(e)]));
    }
    return best;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void push_buf4(device uint4* heap, uint base, uint n, uint4 item) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint offer_buf5(device uint4* heap, uint base, uint room, uint n, uint4 item) {
    if (n >= room) {
        return n;
    }
    push_buf4(heap, base, n, item);
    return n + 1u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint first_buf6(const device uint* words, uint table, uint list, uint key) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool free_buf7(const device uint* cost, uint base, uint width, uint height, int x, int y) {
    if ((((x < 0) || (y < 0)) || (x >= int(width))) || (y >= int(height))) {
        return false;
    }
    return cost[(base + (uint(y) * width)) + uint(x)] != 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool may_step_buf8(const device uint* cost, uint base, uint width, uint height, int x, int y, int nx, int ny) {
    if (!free_buf7(cost, base, width, height, nx, ny)) {
        return false;
    }
    if ((x == nx) || (y == ny)) {
        return true;
    }
    return free_buf7(cost, base, width, height, nx, y) && free_buf7(cost, base, width, height, x, ny);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int after_buf9(const device uint* cost, uint base, uint width, uint height, uint u, int k) {
    int2 d = way(k);
    int x = int(u % width);
    int y = int(u / width);
    if (!may_step_buf8(cost, base, width, height, x, y, x + d.x, y + d.y)) {
        return -1;
    }
    return (y + d.y) * int(width) + x + d.x;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 pop_buf10(device uint4* heap, uint base, uint n) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void weigh_buf11(const device uint* cost, device uint* weights, S1_Aim aim) {
    uint marks = aim.at + aim.count;
    for (int e = 0, e_end2 = int(aim.count); e < e_end2; e++) {
        uint4 link = row_buf2(cost, aim.table, uint(2), uint(e));
        weights[aim.at + uint(e)] = sum(distance_(aim.width, aim.unit, select(link.y, link.x, aim.from_goal), aim.goal), link.z);
        weights[marks + uint(e)] = uint(0);
    }
    for (int turn = 0, turn_end3 = int(aim.count); turn < turn_end3; turn++) {
        uint best = aim.count;
        uint least = links_none();
        for (int e = 0, e_end4 = int(aim.count); e < e_end4; e++) {
            if (weights[marks + uint(e)] != 0u) {
                continue;
            }
            uint weight = weights[aim.at + uint(e)];
            if (weight < least) {
                least = weight;
                best = uint(e);
            }
        }
        if (best == aim.count) {
            break;
        }
        weights[marks + best] = uint(1);
        uint4 done = row_buf2(cost, aim.table, uint(2), best);
        for (int f = 0, f_end5 = int(aim.count); f < f_end5; f++) {
            if (weights[marks + uint(f)] != 0u) {
                continue;
            }
            uint4 link = row_buf2(cost, aim.table, uint(2), uint(f));
            uint between = distance_(aim.width, aim.unit, select(link.y, link.x, aim.from_goal), select(done.x, done.y, aim.from_goal));
            uint sum_var = sum(sum(link.z, between), least);
            if (sum_var < weights[aim.at + uint(f)]) {
                weights[aim.at + uint(f)] = sum_var;
            }
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool closed_buf12(const device uint* cost, uint count, uint start, uint goal) {
    if ((start >= count) || (goal >= count)) {
        return true;
    }
    return (cost[start] == 0u) || (cost[goal] == 0u);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* cost [[buffer(0)]], const device uint4* queries [[buffer(1)]], device uint* scratch [[buffer(2)]], device uint4* items [[buffer(3)]], device uint4* results [[buffer(4)]], device uint* path [[buffer(5)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.z) {
        return;
    }
    uint width = params.info.x;
    uint count = params.info.w;
    uint4 query = queries[i];
    uint start = query.x;
    uint goal = query.y;
    if (closed_buf12(cost, count, start, goal)) {
        results[i] = uint4(none(), 0u, 0u, 0u);
        return;
    }
    uint costs = i * params.caps.x;
    uint before_var = costs + count;
    uint base = i * params.caps.y;
    uint room = params.caps.y;
    uint table = params.extra.z;
    uint edges = uint(0);
    if (params.extra.w != 0u) {
        edges = cost[table];
    }
    S1_Aim aim = S1_Aim{goal, false, width, uint(1), table, edges, costs + (3u * count)};
    for (int c = 0, c_end6 = int(count); c < c_end6; c++) {
        scratch[costs + uint(c)] = none();
        scratch[before_var + uint(c)] = none();
    }
    weigh_buf11(cost, scratch, aim);
    scratch[costs + start] = uint(0);
    uint n = offer_buf5(items, base, room, uint(0), uint4(guess_buf3(cost, scratch, aim, start), none(), start, 0u));
    uint state = uint(0);
    uint settled = uint(0);
    bool found = false;
    while (n > 0u) {
        if ((query.z != 0u) && (settled >= query.z)) {
            break;
        }
        uint4 top = pop_buf10(items, base, n);
        n = n - 1u;
        uint u = top.z;
        uint here = scratch[costs + u];
        if ((~top.y) != here) {
            continue;
        }
        settled = settled + 1u;
        if (u == goal) {
            found = true;
            break;
        }
        for (int k = 0, k_end7 = 8; k < k_end7; k++) {
            int v = after_buf9(cost, uint(0), width, params.info.y, u, k);
            if (v < 0) {
                continue;
            }
            uint next = here + (length_(k) * cost[v]);
            if (next >= scratch[costs + uint(v)]) {
                continue;
            }
            scratch[costs + uint(v)] = next;
            scratch[before_var + uint(v)] = u;
            uint m = offer_buf5(items, base, room, n, uint4(next + guess_buf3(cost, scratch, aim, uint(v)), ~next, uint(v), 0u));
            if (m == n) {
                state = state | 2u;
            }
            n = m;
        }
        if (edges == 0u) {
            continue;
        }
        for (int j = int(first_buf6(cost, table, uint(0), u)), j_end8 = int(edges); j < j_end8; j++) {
            uint4 link = row_buf2(cost, table, uint(0), uint(j));
            if (link.x != u) {
                break;
            }
            if (((link.w & flag()) != 0u) || (cost[link.y] == 0u)) {
                continue;
            }
            uint next = sum(here, link.z);
            if (next >= scratch[costs + link.y]) {
                continue;
            }
            scratch[costs + link.y] = next;
            scratch[before_var + link.y] = u | flag();
            uint m = offer_buf5(items, base, room, n, uint4(sum(next, guess_buf3(cost, scratch, aim, link.y)), ~next, link.y, 0u));
            if (m == n) {
                state = state | 2u;
            }
            n = m;
        }
    }
    if (!found) {
        results[i] = uint4(none(), settled, 0u, state);
        return;
    }
    uint cells = trace_buf0(scratch, path, before_var, start, goal, i * params.caps.z, params.caps.z);
    results[i] = uint4(scratch[costs + goal], settled, cells, (state | 1u) | select(uint(0), uint(4), cells > params.caps.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void push_buf1(device uint4* heap, uint base, uint n, uint4 item) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint offer_buf2(device uint4* heap, uint base, uint room, uint n, uint4 item) {
    if (n >= room) {
        return n;
    }
    push_buf1(heap, base, n, item);
    return n + 1u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 load_buf3(const device uint* words, uint k) {
    return uint4(words[k], words[k + 1u], words[k + 2u], words[k + 3u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 row_buf4(const device uint* words, uint table, uint list, uint j) {
    return load_buf3(words, (table + 1u) + (4u * ((list * words[table]) + j)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint guess_buf5(const device uint* cost, device uint* weights, S1_Aim aim, uint cell) {
    uint best = distance_(aim.width, aim.unit, cell, aim.goal);
    for (int e = 0, e_end1 = int(aim.count); e < e_end1; e++) {
        uint4 link = row_buf4(cost, aim.table, uint(2), uint(e));
        uint near = distance_(aim.width, aim.unit, cell, select(link.x, link.y, aim.from_goal));
        best = min(best, sum(near, weights[aim.at + uint(e)]));
    }
    return best;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool sees_buf9(const device uint* cost, uint base, uint width, uint height, uint a, uint b) {
    int x = int(a % width);
    int y = int(a / width);
    int tx = int(b % width);
    int ty = int(b / width);
    int dx = abs(tx - x);
    int dy = abs(ty - y);
    int sx = select(-1, 1, x < tx);
    int sy = select(-1, 1, y < ty);
    if (!free_buf7(cost, base, width, height, x, y)) {
        return false;
    }
    int error = dx - dy;
    while ((x != tx) || (y != ty)) {
        int twice = 2 * error;
        int nx = x;
        int ny = y;
        if (twice > (-dy)) {
            error -= dy;
            nx += sx;
        }
        if (twice < dx) {
            error += dx;
            ny += sy;
        }
        if (!may_step_buf8(cost, base, width, height, x, y, nx, ny)) {
            return false;
        }
        x = nx;
        y = ny;
    }
    return true;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int after_buf10(const device uint* cost, uint base, uint width, uint height, uint u, int k) {
    int2 d = way(k);
    int x = int(u % width);
    int y = int(u / width);
    if (!may_step_buf8(cost, base, width, height, x, y, x + d.x, y + d.y)) {
        return -1;
    }
    return (y + d.y) * int(width) + x + d.x;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 pop_buf11(device uint4* heap, uint base, uint n) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void weigh_buf12(const device uint* cost, device uint* weights, S1_Aim aim) {
    uint marks = aim.at + aim.count;
    for (int e = 0, e_end2 = int(aim.count); e < e_end2; e++) {
        uint4 link = row_buf4(cost, aim.table, uint(2), uint(e));
        weights[aim.at + uint(e)] = sum(distance_(aim.width, aim.unit, select(link.y, link.x, aim.from_goal), aim.goal), link.z);
        weights[marks + uint(e)] = uint(0);
    }
    for (int turn = 0, turn_end3 = int(aim.count); turn < turn_end3; turn++) {
        uint best = aim.count;
        uint least = links_none();
        for (int e = 0, e_end4 = int(aim.count); e < e_end4; e++) {
            if (weights[marks + uint(e)] != 0u) {
                continue;
            }
            uint weight = weights[aim.at + uint(e)];
            if (weight < least) {
                least = weight;
                best = uint(e);
            }
        }
        if (best == aim.count) {
            break;
        }
        weights[marks + best] = uint(1);
        uint4 done = row_buf4(cost, aim.table, uint(2), best);
        for (int f = 0, f_end5 = int(aim.count); f < f_end5; f++) {
            if (weights[marks + uint(f)] != 0u) {
                continue;
            }
            uint4 link = row_buf4(cost, aim.table, uint(2), uint(f));
            uint between = distance_(aim.width, aim.unit, select(link.y, link.x, aim.from_goal), select(done.x, done.y, aim.from_goal));
            uint sum_var = sum(sum(link.z, between), least);
            if (sum_var < weights[aim.at + uint(f)]) {
                weights[aim.at + uint(f)] = sum_var;
            }
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool closed_buf13(const device uint* cost, uint count, uint start, uint goal) {
    if ((start >= count) || (goal >= count)) {
        return true;
    }
    return (cost[start] == 0u) || (cost[goal] == 0u);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* cost [[buffer(0)]], const device uint4* queries [[buffer(1)]], device uint* scratch [[buffer(2)]], device uint4* items [[buffer(3)]], device uint4* results [[buffer(4)]], device uint* path [[buffer(5)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.z) {
        return;
    }
    uint width = params.info.x;
    uint height = params.info.y;
    uint count = params.info.w;
    uint4 query = queries[i];
    uint start = query.x;
    uint goal = query.y;
    if (closed_buf13(cost, count, start, goal)) {
        results[i] = uint4(none(), 0u, 0u, 0u);
        return;
    }
    uint costs = i * params.caps.x;
    uint before_var = costs + count;
    uint marks = before_var + count;
    uint base = i * params.caps.y;
    uint room = params.caps.y;
    uint table = params.extra.z;
    uint edges = uint(0);
    if (params.extra.w != 0u) {
        edges = cost[table];
    }
    S1_Aim aim = S1_Aim{goal, false, width, uint(0), table, edges, costs + (3u * count)};
    for (int c = 0, c_end6 = int(count); c < c_end6; c++) {
        scratch[costs + uint(c)] = none();
        scratch[before_var + uint(c)] = none();
        scratch[marks + uint(c)] = uint(0);
    }
    weigh_buf12(cost, scratch, aim);
    scratch[costs + start] = uint(0);
    scratch[before_var + start] = start;
    uint first_var = guess_buf5(cost, scratch, aim, start);
    uint n = offer_buf2(items, base, room, uint(0), uint4(first_var, first_var, start, 0u));
    uint state = uint(0);
    uint settled = uint(0);
    bool found = false;
    while (n > 0u) {
        if ((query.z != 0u) && (settled >= query.z)) {
            break;
        }
        uint4 top = pop_buf11(items, base, n);
        n = n - 1u;
        uint u = top.z;
        uint here = scratch[costs + u];
        if ((scratch[marks + u] != 0u) || (top.x != (here + top.y))) {
            continue;
        }
        scratch[marks + u] = uint(1);
        settled = settled + 1u;
        if (u == goal) {
            found = true;
            break;
        }
        bool by_link = (scratch[before_var + u] & flag()) != 0u;
        uint from = parent(scratch[before_var + u]);
        for (int k = 0, k_end7 = 8; k < k_end7; k++) {
            int to = after_buf10(cost, uint(0), width, height, u, k);
            if (to < 0) {
                continue;
            }
            uint v = uint(to);
            if (scratch[marks + v] != 0u) {
                continue;
            }
            uint last = u;
            if (!by_link) {
                if (sees_buf9(cost, uint(0), width, height, from, v)) {
                    last = from;
                }
            }
            uint next = scratch[costs + last] + distance_(width, uint(0), last, v);
            if (next >= scratch[costs + v]) {
                continue;
            }
            scratch[costs + v] = next;
            scratch[before_var + v] = last;
            uint h = guess_buf5(cost, scratch, aim, v);
            uint m = offer_buf2(items, base, room, n, uint4(next + h, h, v, 0u));
            if (m == n) {
                state = state | 2u;
            }
            n = m;
        }
        if (edges == 0u) {
            continue;
        }
        for (int j = int(first_buf6(cost, table, uint(0), u)), j_end8 = int(edges); j < j_end8; j++) {
            uint4 link = row_buf4(cost, table, uint(0), uint(j));
            if (link.x != u) {
                break;
            }
            if ((((link.w & flag()) != 0u) || (cost[link.y] == 0u)) || (scratch[marks + link.y] != 0u)) {
                continue;
            }
            uint next = sum(here, link.z);
            if (next >= scratch[costs + link.y]) {
                continue;
            }
            scratch[costs + link.y] = next;
            scratch[before_var + link.y] = u | flag();
            uint h = guess_buf5(cost, scratch, aim, link.y);
            uint m = offer_buf2(items, base, room, n, uint4(sum(next, h), h, link.y, 0u));
            if (m == n) {
                state = state | 2u;
            }
            n = m;
        }
    }
    if (!found) {
        results[i] = uint4(none(), settled, 0u, state);
        return;
    }
    uint cells = trace_buf0(scratch, path, before_var, start, goal, i * params.caps.z, params.caps.z);
    results[i] = uint4(scratch[costs + goal], settled, cells, (state | 1u) | select(uint(0), uint(4), cells > params.caps.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint also(uint list, int dx, int dy) {
    int k = 0;
    if (dy == 0) {
        k = select(1, 0, dx > 0);
    } else if (dx == 0) {
        k = select(3, 2, dy > 0);
    } else {
        k = 4 + select(1, 0, dx > 0) + select(2, 0, dy > 0);
    }
    return (list << 4) | uint(k + 1);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool grid_steps_free_buf7(const device uint* cost, uint base, uint width, uint height, int x, int y) {
    if ((((x < 0) || (y < 0)) || (x >= int(width))) || (y >= int(height))) {
        return false;
    }
    return cost[(base + (uint(y) * width)) + uint(x)] != 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool free_buf8(const device uint* cost, Params params, int x, int y) {
    return grid_steps_free_buf7(cost, uint(0), params.info.x, params.info.y, x, y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool starts_link_buf9(const device uint* cost, Params params, uint cell) {
    if (params.extra.w == 0u) {
        return false;
    }
    uint table = params.extra.z;
    uint j = first_buf6(cost, table, uint(0), cell);
    if (j >= cost[table]) {
        return false;
    }
    return row_buf4(cost, table, uint(0), j).x == cell;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool may_step_buf10(const device uint* cost, uint base, uint width, uint height, int x, int y, int nx, int ny) {
    if (!grid_steps_free_buf7(cost, base, width, height, nx, ny)) {
        return false;
    }
    if ((x == nx) || (y == ny)) {
        return true;
    }
    return grid_steps_free_buf7(cost, base, width, height, nx, y) && grid_steps_free_buf7(cost, base, width, height, x, ny);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool steps_buf11(const device uint* cost, Params params, int x, int y, int dx, int dy) {
    return may_step_buf10(cost, uint(0), params.info.x, params.info.y, x, y, x + dx, y + dy);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int leap_straight_buf12(const device uint* cost, Params params, int from_x, int from_y, int dx, int dy, uint goal) {
    int x = from_x;
    int y = from_y;
    while (true) {
        if (!steps_buf11(cost, params, x, y, dx, dy)) {
            return -1;
        }
        x += dx;
        y += dy;
        uint cell = (uint(y) * params.info.x) + uint(x);
        if (cell == goal) {
            return int(cell);
        }
        if (starts_link_buf9(cost, params, cell)) {
            return int(cell);
        }
        int sx = abs(dy);
        int sy = abs(dx);
        if (free_buf8(cost, params, x - sx, y - sy) && (!free_buf8(cost, params, x - sx - dx, y - sy - dy))) {
            return int(cell);
        }
        if (free_buf8(cost, params, x + sx, y + sy) && (!free_buf8(cost, params, x + sx - dx, y + sy - dy))) {
            return int(cell);
        }
    }
    return -1;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int leap_from_buf13(const device uint* cost, Params params, int from_x, int from_y, int dx, int dy, uint goal) {
    if ((dx == 0) || (dy == 0)) {
        return leap_straight_buf12(cost, params, from_x, from_y, dx, dy, goal);
    }
    int x = from_x;
    int y = from_y;
    while (true) {
        if (!steps_buf11(cost, params, x, y, dx, dy)) {
            return -1;
        }
        x += dx;
        y += dy;
        uint cell = (uint(y) * params.info.x) + uint(x);
        if (cell == goal) {
            return int(cell);
        }
        if (starts_link_buf9(cost, params, cell)) {
            return int(cell);
        }
        if (leap_straight_buf12(cost, params, x, y, dx, 0, goal) >= 0) {
            return int(cell);
        }
        if (leap_straight_buf12(cost, params, x, y, 0, dy, goal) >= 0) {
            return int(cell);
        }
    }
    return -1;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint headings_buf14(const device uint* cost, Params params, int x, int y, int dx, int dy) {
    uint list = uint(0);
    if ((dx == 0) && (dy == 0)) {
        for (int j = 0, j_end2 = 8; j < j_end2; j++) {
            int2 d = way(7 - j);
            if (steps_buf11(cost, params, x, y, d.x, d.y)) {
                list = (list << 4) | uint(8 - j);
            }
        }
        return list;
    }
    if ((dx != 0) && (dy != 0)) {
        bool up = free_buf8(cost, params, x, y + dy);
        bool along = free_buf8(cost, params, x + dx, y);
        if (up && along) {
            if (free_buf8(cost, params, x + dx, y + dy)) {
                list = also(list, dx, dy);
            }
        }
        if (along) {
            list = also(list, dx, 0);
        }
        if (up) {
            list = also(list, 0, dy);
        }
        return list;
    }
    int sx = abs(dy);
    int sy = abs(dx);
    bool ahead = free_buf8(cost, params, x + dx, y + dy);
    bool left = free_buf8(cost, params, x + sx, y + sy);
    bool right = free_buf8(cost, params, x - sx, y - sy);
    if (right) {
        list = also(list, -sx, -sy);
    }
    if (left) {
        list = also(list, sx, sy);
    }
    if (ahead) {
        if (right) {
            if (free_buf8(cost, params, x + dx - sx, y + dy - sy)) {
                list = also(list, dx - sx, dy - sy);
            }
        }
        if (left) {
            if (free_buf8(cost, params, x + dx + sx, y + dy + sy)) {
                list = also(list, dx + sx, dy + sy);
            }
        }
        list = also(list, dx, dy);
    }
    return list;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 pop_buf15(device uint4* heap, uint base, uint n) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void weigh_buf16(const device uint* cost, device uint* weights, S1_Aim aim) {
    uint marks = aim.at + aim.count;
    for (int e = 0, e_end3 = int(aim.count); e < e_end3; e++) {
        uint4 link = row_buf4(cost, aim.table, uint(2), uint(e));
        weights[aim.at + uint(e)] = sum(distance_(aim.width, aim.unit, select(link.y, link.x, aim.from_goal), aim.goal), link.z);
        weights[marks + uint(e)] = uint(0);
    }
    for (int turn = 0, turn_end4 = int(aim.count); turn < turn_end4; turn++) {
        uint best = aim.count;
        uint least = links_none();
        for (int e = 0, e_end5 = int(aim.count); e < e_end5; e++) {
            if (weights[marks + uint(e)] != 0u) {
                continue;
            }
            uint weight = weights[aim.at + uint(e)];
            if (weight < least) {
                least = weight;
                best = uint(e);
            }
        }
        if (best == aim.count) {
            break;
        }
        weights[marks + best] = uint(1);
        uint4 done = row_buf4(cost, aim.table, uint(2), best);
        for (int f = 0, f_end6 = int(aim.count); f < f_end6; f++) {
            if (weights[marks + uint(f)] != 0u) {
                continue;
            }
            uint4 link = row_buf4(cost, aim.table, uint(2), uint(f));
            uint between = distance_(aim.width, aim.unit, select(link.y, link.x, aim.from_goal), select(done.x, done.y, aim.from_goal));
            uint sum_var = sum(sum(link.z, between), least);
            if (sum_var < weights[aim.at + uint(f)]) {
                weights[aim.at + uint(f)] = sum_var;
            }
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool closed_buf17(const device uint* cost, uint count, uint start, uint goal) {
    if ((start >= count) || (goal >= count)) {
        return true;
    }
    return (cost[start] == 0u) || (cost[goal] == 0u);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* cost [[buffer(0)]], const device uint4* queries [[buffer(1)]], device uint* scratch [[buffer(2)]], device uint4* items [[buffer(3)]], device uint4* results [[buffer(4)]], device uint* path [[buffer(5)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.z) {
        return;
    }
    uint width = params.info.x;
    uint count = params.info.w;
    uint unit = params.caps.w;
    uint4 query = queries[i];
    uint start = query.x;
    uint goal = query.y;
    if (unit == 0u) {
        results[i] = uint4(none(), 0u, 0u, 8u);
        return;
    }
    if (closed_buf17(cost, count, start, goal)) {
        results[i] = uint4(none(), 0u, 0u, 0u);
        return;
    }
    uint costs = i * params.caps.x;
    uint before_var = costs + count;
    uint marks = before_var + count;
    uint base = i * params.caps.y;
    uint room = params.caps.y;
    uint table = params.extra.z;
    uint edges = uint(0);
    if (params.extra.w != 0u) {
        edges = cost[table];
    }
    S1_Aim aim = S1_Aim{goal, false, width, unit, table, edges, costs + (3u * count)};
    for (int c = 0, c_end7 = int(count); c < c_end7; c++) {
        scratch[costs + uint(c)] = none();
        scratch[before_var + uint(c)] = none();
        scratch[marks + uint(c)] = uint(0);
    }
    weigh_buf16(cost, scratch, aim);
    scratch[costs + start] = uint(0);
    scratch[before_var + start] = start;
    uint first_var = guess_buf5(cost, scratch, aim, start);
    uint n = offer_buf2(items, base, room, uint(0), uint4(first_var, first_var, start, 0u));
    uint state = uint(0);
    uint settled = uint(0);
    bool found = false;
    while (n > 0u) {
        if ((query.z != 0u) && (settled >= query.z)) {
            break;
        }
        uint4 top = pop_buf15(items, base, n);
        n = n - 1u;
        uint u = top.z;
        uint here = scratch[costs + u];
        if ((scratch[marks + u] != 0u) || (top.x != (here + top.y))) {
            continue;
        }
        scratch[marks + u] = uint(1);
        settled = settled + 1u;
        if (u == goal) {
            found = true;
            break;
        }
        int x = int(u % width);
        int y = int(u / width);
        int dx = 0;
        int dy = 0;
        if ((scratch[before_var + u] & flag()) == 0u) {
            uint from = parent(scratch[before_var + u]);
            dx = clamp(x - int(from % width), -1, 1);
            dy = clamp(y - int(from / width), -1, 1);
        }
        uint list = headings_buf14(cost, params, x, y, dx, dy);
        while (list != 0u) {
            int2 d = way(int(list & 15u) - 1);
            list = list >> 4;
            int to = leap_from_buf13(cost, params, x, y, d.x, d.y, goal);
            if (to < 0) {
                continue;
            }
            uint v = uint(to);
            if (scratch[marks + v] != 0u) {
                continue;
            }
            uint next = here + distance_(width, unit, u, v);
            if (next >= scratch[costs + v]) {
                continue;
            }
            scratch[costs + v] = next;
            scratch[before_var + v] = u;
            uint h = guess_buf5(cost, scratch, aim, v);
            uint m = offer_buf2(items, base, room, n, uint4(next + h, h, v, 0u));
            if (m == n) {
                state = state | 2u;
            }
            n = m;
        }
        if (edges == 0u) {
            continue;
        }
        for (int j = int(first_buf6(cost, table, uint(0), u)), j_end8 = int(edges); j < j_end8; j++) {
            uint4 link = row_buf4(cost, table, uint(0), uint(j));
            if (link.x != u) {
                break;
            }
            if ((((link.w & flag()) != 0u) || (cost[link.y] == 0u)) || (scratch[marks + link.y] != 0u)) {
                continue;
            }
            uint next = sum(here, link.z);
            if (next >= scratch[costs + link.y]) {
                continue;
            }
            scratch[costs + link.y] = next;
            scratch[before_var + link.y] = u | flag();
            uint h = guess_buf5(cost, scratch, aim, link.y);
            uint m = offer_buf2(items, base, room, n, uint4(sum(next, h), h, link.y, 0u));
            if (m == n) {
                state = state | 2u;
            }
            n = m;
        }
    }
    if (!found) {
        results[i] = uint4(none(), settled, 0u, state);
        return;
    }
    uint cells = trace_buf0(scratch, path, before_var, start, goal, i * params.caps.z, params.caps.z);
    results[i] = uint4(scratch[costs + goal], settled, cells, (state | 1u) | select(uint(0), uint(4), cells > params.caps.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void weigh_buf11(const device uint* cost, device uint* weights, S1_Aim aim) {
    uint marks = aim.at + aim.count;
    for (int e = 0, e_end2 = int(aim.count); e < e_end2; e++) {
        uint4 link = row_buf4(cost, aim.table, uint(2), uint(e));
        weights[aim.at + uint(e)] = sum(distance_(aim.width, aim.unit, select(link.y, link.x, aim.from_goal), aim.goal), link.z);
        weights[marks + uint(e)] = uint(0);
    }
    for (int turn = 0, turn_end3 = int(aim.count); turn < turn_end3; turn++) {
        uint best = aim.count;
        uint least = links_none();
        for (int e = 0, e_end4 = int(aim.count); e < e_end4; e++) {
            if (weights[marks + uint(e)] != 0u) {
                continue;
            }
            uint weight = weights[aim.at + uint(e)];
            if (weight < least) {
                least = weight;
                best = uint(e);
            }
        }
        if (best == aim.count) {
            break;
        }
        weights[marks + best] = uint(1);
        uint4 done = row_buf4(cost, aim.table, uint(2), best);
        for (int f = 0, f_end5 = int(aim.count); f < f_end5; f++) {
            if (weights[marks + uint(f)] != 0u) {
                continue;
            }
            uint4 link = row_buf4(cost, aim.table, uint(2), uint(f));
            uint between = distance_(aim.width, aim.unit, select(link.y, link.x, aim.from_goal), select(done.x, done.y, aim.from_goal));
            uint sum_var = sum(sum(link.z, between), least);
            if (sum_var < weights[aim.at + uint(f)]) {
                weights[aim.at + uint(f)] = sum_var;
            }
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* cost [[buffer(0)]], const device uint4* queries [[buffer(1)]], device uint* scratch [[buffer(2)]], device uint4* items [[buffer(3)]], device uint4* results [[buffer(4)]], device uint* path [[buffer(5)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.z) {
        return;
    }
    uint width = params.info.x;
    uint count = params.info.w;
    uint4 query = queries[i];
    uint start = query.x;
    uint goal = query.y;
    uint at = i * params.caps.z;
    if (closed_buf12(cost, count, start, goal)) {
        results[i] = uint4(none(), 0u, 0u, 0u);
        return;
    }
    if (start == goal) {
        path[at] = start;
        results[i] = uint4(0u, 0u, 1u, 1u);
        return;
    }
    uint all_ = i * params.caps.x;
    uint room = params.caps.y;
    uint base = (2u * i) * room;
    uint table = params.extra.z;
    uint edges = uint(0);
    if (params.extra.w != 0u) {
        edges = cost[table];
    }
    for (int c = 0, c_end6 = int(3u * count); c < c_end6; c++) {
        uint fill = select(none(), uint(0), uint(c) >= (2u * count));
        scratch[all_ + uint(c)] = fill;
        scratch[(all_ + (3u * count)) + uint(c)] = fill;
    }
    scratch[all_ + start] = uint(0);
    scratch[(all_ + (3u * count)) + goal] = uint(0);
    uint weights = all_ + (6u * count);
    S1_Aim there = S1_Aim{goal, false, width, uint(1), table, edges, weights};
    S1_Aim back = S1_Aim{start, true, width, uint(1), table, edges, weights + (2u * edges)};
    weigh_buf11(cost, scratch, there);
    weigh_buf11(cost, scratch, back);
    uint h0 = guess_buf5(cost, scratch, there, start);
    uint h1 = guess_buf5(cost, scratch, back, goal);
    uint n0 = offer_buf2(items, base, room, uint(0), uint4(h0, h0, start, 0u));
    uint n1 = offer_buf2(items, base + room, room, uint(0), uint4(h1, h1, goal, 0u));
    uint state = uint(0);
    uint settled = uint(0);
    uint best = none();
    uint meet = none();
    bool stopped = false;
    while (true) {
        for (int side = 0, side_end7 = 2; side < side_end7; side++) {
            uint costs = all_ + ((uint(side) * 3u) * count);
            uint first_var = base + (uint(side) * room);
            uint n = select(n0, n1, side == 1);
            while (n > 0u) {
                uint4 top = items[first_var];
                if ((scratch[(costs + (2u * count)) + top.z] == 0u) && (top.x == (scratch[costs + top.z] + top.y))) {
                    break;
                }
                pop_buf10(items, first_var, n);
                n = n - 1u;
            }
            if (side == 0) {
                n0 = n;
            } else {
                n1 = n;
            }
        }
        if ((n0 == 0u) || (n1 == 0u)) {
            break;
        }
        if ((items[base].x >= best) || (items[base + room].x >= best)) {
            break;
        }
        if ((query.z != 0u) && (settled >= query.z)) {
            stopped = true;
            break;
        }
        uint side = select(uint(1), uint(0), n0 <= n1);
        uint costs = all_ + ((side * 3u) * count);
        uint before_var = costs + count;
        uint marks = before_var + count;
        uint other = all_ + (((1u - side) * 3u) * count);
        uint first_var = base + (side * room);
        S1_Aim aim = S1_Aim{select(goal, start, side == 1u), side == 1u, width, uint(1), table, edges, weights + ((side * 2u) * edges)};
        uint n = select(n0, n1, side == 1u);
        uint u = pop_buf10(items, first_var, n).z;
        n = n - 1u;
        scratch[marks + u] = uint(1);
        settled = settled + 1u;
        uint here = scratch[costs + u];
        for (int k = 0, k_end8 = 8; k < k_end8; k++) {
            int to = after_buf9(cost, uint(0), width, params.info.y, u, k);
            if (to < 0) {
                continue;
            }
            uint v = uint(to);
            if (scratch[marks + v] != 0u) {
                continue;
            }
            uint next = sum(here, length_(k) * cost[select(v, u, side == 1u)]);
            if (next >= scratch[costs + v]) {
                continue;
            }
            scratch[costs + v] = next;
            scratch[before_var + v] = u;
            uint h = guess_buf5(cost, scratch, aim, v);
            uint m = offer_buf2(items, first_var, room, n, uint4(next + h, h, v, 0u));
            if (m == n) {
                state = state | 2u;
            }
            n = m;
            uint sum_var = sum(next, scratch[other + v]);
            if (sum_var < best) {
                best = sum_var;
                meet = v;
            }
        }
        if (edges != 0u) {
            for (int j = int(first_buf6(cost, table, side, u)), j_end9 = int(edges); j < j_end9; j++) {
                uint4 link = row_buf4(cost, table, side, uint(j));
                if (link.x != u) {
                    break;
                }
                uint v = link.y;
                if ((((link.w & flag()) != 0u) || (cost[v] == 0u)) || (scratch[marks + v] != 0u)) {
                    continue;
                }
                uint next = sum(here, link.z);
                if (next >= scratch[costs + v]) {
                    continue;
                }
                scratch[costs + v] = next;
                scratch[before_var + v] = u | flag();
                uint h = guess_buf5(cost, scratch, aim, v);
                uint m = offer_buf2(items, first_var, room, n, uint4(next + h, h, v, 0u));
                if (m == n) {
                    state = state | 2u;
                }
                n = m;
                uint sum_var = sum(next, scratch[other + v]);
                if (sum_var < best) {
                    best = sum_var;
                    meet = v;
                }
            }
        }
        if (side == 0u) {
            n0 = n;
        } else {
            n1 = n;
        }
    }
    if (stopped || (best == none())) {
        results[i] = uint4(none(), select(settled, uint(0), stopped), 0u, state);
        return;
    }
    uint after_var = all_ + (4u * count);
    uint tail = uint(0);
    uint c = meet;
    while (c != goal) {
        tail = tail + 1u;
        c = parent(scratch[after_var + c]);
    }
    uint cells = trace_buf0(scratch, path, all_ + count, start, meet, at, params.caps.z - min(tail, params.caps.z)) + tail;
    if (cells <= params.caps.z) {
        uint k = (at + cells) - tail;
        c = meet;
        while (c != goal) {
            uint p = scratch[after_var + c];
            c = parent(p);
            path[k] = c | (p & flag());
            k = k + 1u;
        }
    }
    results[i] = uint4(best, settled, cells, (state | 1u) | select(uint(0), uint(4), cells > params.caps.z));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool sees_buf2(const device uint* cost, uint base, uint width, uint height, uint a, uint b) {
    int x = int(a % width);
    int y = int(a / width);
    int tx = int(b % width);
    int ty = int(b / width);
    int dx = abs(tx - x);
    int dy = abs(ty - y);
    int sx = select(-1, 1, x < tx);
    int sy = select(-1, 1, y < ty);
    if (!free_buf0(cost, base, width, height, x, y)) {
        return false;
    }
    int error = dx - dy;
    while ((x != tx) || (y != ty)) {
        int twice = 2 * error;
        int nx = x;
        int ny = y;
        if (twice > (-dy)) {
            error -= dy;
            nx += sx;
        }
        if (twice < dx) {
            error += dx;
            ny += sy;
        }
        if (!may_step_buf1(cost, base, width, height, x, y, nx, ny)) {
            return false;
        }
        x = nx;
        y = ny;
    }
    return true;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* cost [[buffer(0)]], const device uint4* queries [[buffer(1)]], const device uint* cells [[buffer(2)]], device uint4* results [[buffer(3)]], device uint* path [[buffer(4)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.z) {
        return;
    }
    uint4 query = queries[i];
    uint base = query.x;
    uint count = query.y;
    uint at = i * params.caps.z;
    if (count == 0u) {
        results[i] = uint4(0u, 0u, 0u, 0u);
        return;
    }
    path[at] = cells[base];
    uint n = uint(1);
    uint state = uint(1);
    uint a = uint(0);
    while ((a + 1u) < count) {
        uint j = select(a + query.z, count - 1u, query.z >= ((count - 1u) - a));
        while (j > (a + 1u)) {
            if (sees_buf2(cost, uint(0), params.info.x, params.info.y, cells[base + a], cells[base + j])) {
                break;
            }
            j = j - 1u;
        }
        if (n < params.caps.z) {
            path[at + n] = cells[base + j];
        } else {
            state = state | 4u;
        }
        n = n + 1u;
        a = j;
    }
    results[i] = uint4(0u, 0u, n, state);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Aim {
    uint goal;
    bool from_goal;
    uint width;
    uint unit;
    uint table;
    uint count;
    uint at;
};
struct Params {
    uvec4 info;
    uvec4 caps;
    uvec4 extra;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_cost[]; };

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
NEMI_COMPUTE_GLSL(R"(uint links_none() {
    return 4294967295u;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint sum(uint a_1, uint b) {
    uint _e3 = links_none();
    return (((a_1 + b) < a_1) ? _e3 : (a_1 + b));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint root(uint n_6) {
    uint left = 0u;
    uint r = 0u;
    uint bit = 1073741824u;
    left = n_6;
    while(true) {
        uint _e6 = bit;
        uint _e7 = left;
        if ((_e6 > _e7)) {
        } else {
            break;
        }
        {
            uint _e9 = bit;
            bit = (_e9 >> 2u);
        }
    }
    while(true) {
        uint _e12 = bit;
        if ((_e12 != 0u)) {
        } else {
            break;
        }
        {
            uint _e15 = left;
            uint _e16 = r;
            uint _e17 = bit;
            if ((_e15 >= (_e16 + _e17))) {
                uint _e20 = left;
                uint _e21 = r;
                uint _e22 = bit;
                left = (_e20 - (_e21 + _e22));
                uint _e25 = r;
                uint _e28 = bit;
                r = ((_e25 >> 1u) + _e28);
            } else {
                uint _e30 = r;
                r = (_e30 >> 1u);
            }
            uint _e33 = bit;
            bit = (_e33 >> 2u);
        }
    }
    uint _e36 = r;
    return _e36;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint distance_(uint width, uint unit, uint a_2, uint b_1) {
    int dx_6 = abs((int((a_2 - width * (a_2 / width))) - int((b_1 - width * (b_1 / width)))));
    int dy_6 = abs((int((a_2 / width)) - int((b_1 / width))));
    if ((unit == 0u)) {
        uint _e24 = root((100u * uint(((dx_6 * dx_6) + (dy_6 * dy_6)))));
        return _e24;
    }
    return (((10u * uint(max(dx_6, dy_6))) + (4u * uint(min(dx_6, dy_6)))) * unit);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool before(uvec4 a_3, uvec4 b_2) {
    if ((a_3.x != b_2.x)) {
        return (a_3.x < b_2.x);
    }
    if ((a_3.y != b_2.y)) {
        return (a_3.y < b_2.y);
    }
    if ((a_3.z != b_2.z)) {
        return (a_3.z < b_2.z);
    }
    return (a_3.w < b_2.w);
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec2 way(int k_4) {
    if ((k_4 < 4)) {
        return ivec2(((k_4 < 2) ? (1 - (2 * k_4)) : 0), ((k_4 >= 2) ? (5 - (2 * k_4)) : 0));
    }
    return ivec2((((k_4 - 2 * (k_4 / 2)) == 0) ? 1 : -1), ((k_4 < 6) ? 1 : -1));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint length_(int k_5) {
    return ((k_5 >= 4) ? 14u : 10u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint flag() {
    return 2147483648u;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint parent(uint p) {
    return (p & 2147483647u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint trace_buf0_(uint before_var, uint start, uint goal, uint at, uint room) {
    uint count = 1u;
    uint c_5 = 0u;
    uint k_6 = 0u;
    c_5 = goal;
    while(true) {
        uint _e8 = c_5;
        if ((_e8 != start)) {
        } else {
            break;
        }
        {
            uint _e10 = count;
            count = (_e10 + 1u);
            uint _e14 = c_5;
            uint _e17 = b_scratch[(before_var + _e14)];
            uint _e18 = parent(_e17);
            c_5 = _e18;
        }
    }
    uint _e19 = count;
    if ((_e19 > room)) {
        uint _e21 = count;
        return _e21;
    }
    uint _e22 = count;
    k_6 = (at + _e22);
    c_5 = goal;
    while(true) {
        uint _e25 = c_5;
        if ((_e25 != start)) {
        } else {
            break;
        }
        {
            uint _e28 = c_5;
            uint p_1 = b_scratch[(before_var + _e28)];
            uint _e32 = k_6;
            k_6 = (_e32 - 1u);
            uint _e36 = k_6;
            uint _e38 = c_5;
            uint _e39 = flag();
            b_path[_e36] = (_e38 | (p_1 & _e39));
            uint _e42 = parent(p_1);
            c_5 = _e42;
        }
    }
    uint _e44 = k_6;
    b_path[(_e44 - 1u)] = start;
    uint _e48 = count;
    return _e48;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 load_buf1_(uint k_7) {
    uint _e3 = b_cost[k_7];
    uint _e8 = b_cost[(k_7 + 1u)];
    uint _e13 = b_cost[(k_7 + 2u)];
    uint _e18 = b_cost[(k_7 + 3u)];
    return uvec4(_e3, _e8, _e13, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 row_buf2_(uint table, uint list_1, uint j_5) {
    uint _e8 = b_cost[table];
    uvec4 _e13 = load_buf1_(((table + 1u) + (4u * ((list_1 * _e8) + j_5))));
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint guess_buf3_(S1_Aim aim, uint cell) {
    uint best_1 = 0u;
    int e = 0;
    uint _e5 = distance_(aim.width, aim.unit, cell, aim.goal);
    best_1 = _e5;
    int e_end1_ = int(aim.count);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e36 = e;
            e = (_e36 + 1);
        }
        loop_init = false;
        int _e11 = e;
        if ((_e11 < e_end1_)) {
        } else {
            break;
        }
        {
            int _e15 = e;
            uvec4 _e17 = row_buf2_(aim.table, 2u, uint(_e15));
            uint _e24 = distance_(aim.width, aim.unit, cell, (aim.from_goal ? _e17.y : _e17.x));
            uint _e25 = best_1;
            int _e28 = e;
            uint _e32 = b_scratch[(aim.at + uint(_e28))];
            uint _e33 = sum(_e24, _e32);
            best_1 = min(_e25, _e33);
        }
    }
    uint _e38 = best_1;
    return _e38;
}

)"),
NEMI_COMPUTE_GLSL(R"(void push_buf4_(uint base, uint n_7, uvec4 item) {
    uint k_8 = 0u;
    k_8 = n_7;
    while(true) {
        uint _e4 = k_8;
        if ((_e4 > 0u)) {
        } else {
            break;
        }
        {
            uint _e7 = k_8;
            uint above = ((_e7 - 1u) / 2u);
            uvec4 other = b_items[(base + above)];
            bool _e16 = before(item, other);
            if (!(_e16)) {
                break;
            }
            uint _e19 = k_8;
            b_items[(base + _e19)] = other;
            k_8 = above;
        }
    }
    uint _e23 = k_8;
    b_items[(base + _e23)] = item;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint offer_buf5_(uint base_1, uint room_1, uint n_8, uvec4 item_1) {
    if ((n_8 >= room_1)) {
        return n_8;
    }
    push_buf4_(base_1, n_8, item_1);
    return (n_8 + 1u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint first_buf6_(uint table_1, uint list_2, uint key) {
    uint low = 0u;
    uint high = 0u;
    uint count_8 = b_cost[table_1];
    high = count_8;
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
            uint _e26 = b_cost[((table_1 + 1u) + (4u * ((list_2 * count_8) + m)))];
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
NEMI_COMPUTE_GLSL(R"(bool grid_steps_free_buf7_(uint base_2, uint width_1, uint height, int x, int y) {
    if (((((x < 0) || (y < 0)) || (x >= int(width_1))) || (y >= int(height)))) {
        return false;
    }
    uint _e24 = b_cost[((base_2 + (uint(y) * width_1)) + uint(x))];
    return (_e24 != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool may_step_buf8_(uint base_3, uint width_2, uint height_1, int x_1, int y_1, int nx, int ny) {
    bool local_10 = false;
    bool _e7 = grid_steps_free_buf7_(base_3, width_2, height_1, nx, ny);
    if (!(_e7)) {
        return false;
    }
    if (((x_1 == nx) || (y_1 == ny))) {
        return true;
    }
    bool _e14 = grid_steps_free_buf7_(base_3, width_2, height_1, nx, y_1);
    if (_e14) {
        bool _e17 = grid_steps_free_buf7_(base_3, width_2, height_1, x_1, ny);
        local_10 = _e17;
    } else {
        local_10 = false;
    }
    bool _e19 = local_10;
    return _e19;
}

)"),
NEMI_COMPUTE_GLSL(R"(int after_buf9_(uint base_4, uint width_3, uint height_2, uint u, int k_9) {
    ivec2 _e5 = way(k_9);
    int x_17 = int((u - width_3 * (u / width_3)));
    int y_17 = int((u / width_3));
    bool _e14 = may_step_buf8_(base_4, width_3, height_2, x_17, y_17, (x_17 + _e5.x), (y_17 + _e5.y));
    if (!(_e14)) {
        return -1;
    }
    return ((((y_17 + _e5.y) * int(width_3)) + x_17) + _e5.x);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 pop_buf10_(uint base_5, uint n_9) {
    uint k_10 = 0u;
    uint c_6 = 0u;
    uvec4 child = uvec4(0u);
    uvec4 top = b_items[base_5];
    uint left_1 = (n_9 - 1u);
    uvec4 last_1 = b_items[(base_5 + left_1)];
    while(true) {
        if (true) {
        } else {
            break;
        }
        {
            uint _e15 = k_10;
            c_6 = ((2u * _e15) + 1u);
            uint _e20 = c_6;
            if ((_e20 >= left_1)) {
                break;
            }
            uint _e23 = c_6;
            uvec4 _e26 = b_items[(base_5 + _e23)];
            child = _e26;
            uint _e28 = c_6;
            if (((_e28 + 1u) < left_1)) {
                uint _e33 = c_6;
                uvec4 right = b_items[((base_5 + _e33) + 1u)];
                uvec4 _e39 = child;
                bool _e40 = before(right, _e39);
                if (_e40) {
                    child = right;
                    uint _e41 = c_6;
                    c_6 = (_e41 + 1u);
                }
            }
            uvec4 _e44 = child;
            bool _e45 = before(_e44, last_1);
            if (!(_e45)) {
                break;
            }
            uint _e48 = k_10;
            uvec4 _e51 = child;
            b_items[(base_5 + _e48)] = _e51;
            uint _e52 = c_6;
            k_10 = _e52;
        }
    }
    if ((left_1 > 0u)) {
        uint _e56 = k_10;
        b_items[(base_5 + _e56)] = last_1;
    }
    return top;
}

)"),
NEMI_COMPUTE_GLSL(R"(void weigh_buf11_(S1_Aim aim_1) {
    int e_1 = 0;
    int turn = 0;
    uint best_2 = 0u;
    uint least = 0u;
    int e_2 = 0;
    int f = 0;
    uint marks = (aim_1.at + aim_1.count);
    int e_end2_ = int(aim_1.count);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e38 = e_1;
            e_1 = (_e38 + 1);
        }
        loop_init_1 = false;
        int _e8 = e_1;
        if ((_e8 < e_end2_)) {
        } else {
            break;
        }
        {
            int _e12 = e_1;
            uvec4 _e14 = row_buf2_(aim_1.table, 2u, uint(_e12));
            int _e17 = e_1;
            uint _e28 = distance_(aim_1.width, aim_1.unit, (aim_1.from_goal ? _e14.x : _e14.y), aim_1.goal);
            uint _e30 = sum(_e28, _e14.z);
            b_scratch[(aim_1.at + uint(_e17))] = _e30;
            int _e32 = e_1;
            b_scratch[(marks + uint(_e32))] = 0u;
        }
    }
    int turn_end3_ = int(aim_1.count);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e142 = turn;
            turn = (_e142 + 1);
        }
        loop_init_2 = false;
        int _e44 = turn;
        if ((_e44 < turn_end3_)) {
        } else {
            break;
        }
        {
            best_2 = aim_1.count;
            uint _e48 = links_none();
            least = _e48;
            int e_end4_ = int(aim_1.count);
            e_2 = 0;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e76 = e_2;
                    e_2 = (_e76 + 1);
                }
                loop_init_3 = false;
                int _e54 = e_2;
                if ((_e54 < e_end4_)) {
                } else {
                    break;
                }
                {
                    int _e57 = e_2;
                    uint _e61 = b_scratch[(marks + uint(_e57))];
                    if ((_e61 != 0u)) {
                        continue;
                    }
                    int _e66 = e_2;
                    uint weight = b_scratch[(aim_1.at + uint(_e66))];
                    uint _e71 = least;
                    if ((weight < _e71)) {
                        least = weight;
                        int _e73 = e_2;
                        best_2 = uint(_e73);
                    }
                }
            }
            uint _e78 = best_2;
            if ((_e78 == aim_1.count)) {
                break;
            }
            uint _e82 = best_2;
            b_scratch[(marks + _e82)] = 1u;
            uint _e88 = best_2;
            uvec4 _e89 = row_buf2_(aim_1.table, 2u, _e88);
            int f_end5_ = int(aim_1.count);
            f = 0;
            bool loop_init_4 = true;
            while(true) {
                if (!loop_init_4) {
                    int _e139 = f;
                    f = (_e139 + 1);
                }
                loop_init_4 = false;
                int _e94 = f;
                if ((_e94 < f_end5_)) {
                } else {
                    break;
                }
                {
                    int _e97 = f;
                    uint _e101 = b_scratch[(marks + uint(_e97))];
                    if ((_e101 != 0u)) {
                        continue;
                    }
                    int _e106 = f;
                    uvec4 _e108 = row_buf2_(aim_1.table, 2u, uint(_e106));
                    uint _e119 = distance_(aim_1.width, aim_1.unit, (aim_1.from_goal ? _e108.x : _e108.y), (aim_1.from_goal ? _e89.y : _e89.x));
                    uint _e121 = sum(_e108.z, _e119);
                    uint _e122 = least;
                    uint _e123 = sum(_e121, _e122);
                    int _e126 = f;
                    uint _e130 = b_scratch[(aim_1.at + uint(_e126))];
                    if ((_e123 < _e130)) {
                        int _e134 = f;
                        b_scratch[(aim_1.at + uint(_e134))] = _e123;
                    }
                }
            }
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool closed_buf12_(uint count_1, uint start_1, uint goal_1) {
    bool local_11 = false;
    if (((start_1 >= count_1) || (goal_1 >= count_1))) {
        return true;
    }
    uint _e9 = b_cost[start_1];
    if (!((_e9 == 0u))) {
        uint _e17 = b_cost[goal_1];
        local_11 = (_e17 == 0u);
    } else {
        local_11 = true;
    }
    bool _e21 = local_11;
    return _e21;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint edges = 0u;
    int c = 0;
    uint n = 0u;
    uint state = 0u;
    uint settled = 0u;
    bool found = false;
    int k = 0;
    int j = 0;
    bool local = false;
    Params params_6 = b_params;
    uint i = id.x;
    if ((i >= params_6.info.z)) {
        return;
    }
    uint width_16 = params_6.info.x;
    uint count_9 = params_6.info.w;
    uvec4 query = b_queries[i];
    uint start_8 = query.x;
    uint goal_10 = query.y;
    bool _e16 = closed_buf12_(count_9, start_8, goal_10);
    if (_e16) {
        uint _e19 = none();
        b_results[i] = uvec4(_e19, 0u, 0u, 0u);
        return;
    }
    uint costs = (i * params_6.caps.x);
    uint before_var_4 = (costs + count_9);
    uint base_27 = (i * params_6.caps.y);
    uint room_8 = params_6.caps.y;
    uint table_8 = params_6.extra.z;
    if ((params_6.extra.w != 0u)) {
        uint _e43 = b_cost[table_8];
        edges = _e43;
    }
    uint _e46 = edges;
    S1_Aim aim_8 = S1_Aim(goal_10, false, width_16, 1u, table_8, _e46, (costs + (3u * count_9)));
    int c_end6_ = int(count_9);
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e69 = c;
            c = (_e69 + 1);
        }
        loop_init_5 = false;
        int _e54 = c;
        if ((_e54 < c_end6_)) {
        } else {
            break;
        }
        {
            int _e57 = c;
            uint _e61 = none();
            b_scratch[(costs + uint(_e57))] = _e61;
            int _e63 = c;
            uint _e67 = none();
            b_scratch[(before_var_4 + uint(_e63))] = _e67;
        }
    }
    weigh_buf11_(aim_8);
    b_scratch[(costs + start_8)] = 0u;
    uint _e76 = guess_buf3_(aim_8, start_8);
    uint _e77 = none();
    uint _e80 = offer_buf5_(base_27, room_8, 0u, uvec4(_e76, _e77, start_8, 0u));
    n = _e80;
    while(true) {
        uint _e88 = n;
        if ((_e88 > 0u)) {
        } else {
            break;
        }
        {
            uint _e94 = settled;
            if (((query.z != 0u) && (_e94 >= query.z))) {
                break;
            }
            uint _e98 = n;
            uvec4 _e99 = pop_buf10_(base_27, _e98);
            uint _e100 = n;
            n = (_e100 - 1u);
            uint u_3 = _e99.z;
            uint here = b_scratch[(costs + u_3)];
            if ((~(_e99.y) != here)) {
                continue;
            }
            uint _e111 = settled;
            settled = (_e111 + 1u);
            if ((u_3 == goal_10)) {
                found = true;
                break;
            }
            k = 0;
            bool loop_init_6 = true;
            while(true) {
                if (!loop_init_6) {
                    int _e164 = k;
                    k = (_e164 + 1);
                }
                loop_init_6 = false;
                int _e119 = k;
                if ((_e119 < 8)) {
                } else {
                    break;
                }
                {
                    int _e124 = k;
                    int _e125 = after_buf9_(0u, width_16, params_6.info.y, u_3, _e124);
                    if ((_e125 < 0)) {
                        continue;
                    }
                    int _e128 = k;
                    uint _e129 = length_(_e128);
                    uint _e132 = b_cost[_e125];
                    uint next = (here + (_e129 * _e132));
                    uint _e139 = b_scratch[(costs + uint(_e125))];
                    if ((next >= _e139)) {
                        continue;
                    }
                    b_scratch[(costs + uint(_e125))] = next;
                    b_scratch[(before_var_4 + uint(_e125))] = u_3;
                    uint _e149 = n;
                    uint _e151 = guess_buf3_(aim_8, uint(_e125));
                    uint _e157 = offer_buf5_(base_27, room_8, _e149, uvec4((next + _e151), ~(next), uint(_e125), 0u));
                    uint _e158 = n;
                    if ((_e157 == _e158)) {
                        uint _e160 = state;
                        state = (_e160 | 2u);
                    }
                    n = _e157;
                }
            }
            uint _e166 = edges;
            if ((_e166 == 0u)) {
                continue;
            }
            uint _e169 = edges;
            int j_end8_ = int(_e169);
            uint _e172 = first_buf6_(table_8, 0u, u_3);
            j = int(_e172);
            bool loop_init_7 = true;
            while(true) {
                if (!loop_init_7) {
                    int _e232 = j;
                    j = (_e232 + 1);
                }
                loop_init_7 = false;
                int _e175 = j;
                if ((_e175 < j_end8_)) {
                } else {
                    break;
                }
                {
                    int _e178 = j;
                    uvec4 _e180 = row_buf2_(table_8, 0u, uint(_e178));
                    if ((_e180.x != u_3)) {
                        break;
                    }
                    uint _e184 = flag();
                    if (!(((_e180.w & _e184) != 0u))) {
                        uint _e194 = b_cost[_e180.y];
                        local = (_e194 == 0u);
                    } else {
                        local = true;
                    }
                    bool _e198 = local;
                    if (_e198) {
                        continue;
                    }
                    uint _e200 = sum(here, _e180.z);
                    uint _e205 = b_scratch[(costs + _e180.y)];
                    if ((_e200 >= _e205)) {
                        continue;
                    }
                    b_scratch[(costs + _e180.y)] = _e200;
                    uint _e215 = flag();
                    b_scratch[(before_var_4 + _e180.y)] = (u_3 | _e215);
                    uint _e217 = n;
                    uint _e219 = guess_buf3_(aim_8, _e180.y);
                    uint _e220 = sum(_e200, _e219);
                    uint _e225 = offer_buf5_(base_27, room_8, _e217, uvec4(_e220, ~(_e200), _e180.y, 0u));
                    uint _e226 = n;
                    if ((_e225 == _e226)) {
                        uint _e228 = state;
                        state = (_e228 | 2u);
                    }
                    n = _e225;
                }
            }
        }
    }
    bool _e234 = found;
    if (!(_e234)) {
        uint _e238 = none();
        uint _e239 = settled;
        uint _e241 = state;
        b_results[i] = uvec4(_e238, _e239, 0u, _e241);
        return;
    }
    uint _e248 = trace_buf0_(before_var_4, start_8, goal_10, (i * params_6.caps.z), params_6.caps.z);
    uint _e254 = b_scratch[(costs + goal_10)];
    uint _e255 = settled;
    uint _e256 = state;
    b_results[i] = uvec4(_e254, _e255, _e248, ((_e256 | 1u) | ((_e248 > params_6.caps.z) ? 4u : 0u)));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint trace_buf0_res(uint before_var_1, uint start_2, uint goal_2, uint at_1, uint room_2) {
    uint count_2 = 1u;
    uint c_7 = 0u;
    uint k_11 = 0u;
    c_7 = goal_2;
    while(true) {
        uint _e8 = c_7;
        if ((_e8 != start_2)) {
        } else {
            break;
        }
        {
            uint _e10 = count_2;
            count_2 = (_e10 + 1u);
            uint _e14 = c_7;
            uint _e17 = b_scratch[(before_var_1 + _e14)];
            uint _e18 = parent(_e17);
            c_7 = _e18;
        }
    }
    uint _e19 = count_2;
    if ((_e19 > room_2)) {
        uint _e21 = count_2;
        return _e21;
    }
    uint _e22 = count_2;
    k_11 = (at_1 + _e22);
    c_7 = goal_2;
    while(true) {
        uint _e25 = c_7;
        if ((_e25 != start_2)) {
        } else {
            break;
        }
        {
            uint _e28 = c_7;
            uint p_1 = b_scratch[(before_var_1 + _e28)];
            uint _e32 = k_11;
            k_11 = (_e32 - 1u);
            uint _e36 = k_11;
            uint _e38 = c_7;
            uint _e39 = flag();
            b_path[_e36] = (_e38 | (p_1 & _e39));
            uint _e42 = parent(p_1);
            c_7 = _e42;
        }
    }
    uint _e44 = k_11;
    b_path[(_e44 - 1u)] = start_2;
    uint _e48 = count_2;
    return _e48;
}

)"),
NEMI_COMPUTE_GLSL(R"(void push_buf1_(uint base_6, uint n_10, uvec4 item_2) {
    uint k_12 = 0u;
    k_12 = n_10;
    while(true) {
        uint _e4 = k_12;
        if ((_e4 > 0u)) {
        } else {
            break;
        }
        {
            uint _e7 = k_12;
            uint above = ((_e7 - 1u) / 2u);
            uvec4 other = b_items[(base_6 + above)];
            bool _e16 = before(item_2, other);
            if (!(_e16)) {
                break;
            }
            uint _e19 = k_12;
            b_items[(base_6 + _e19)] = other;
            k_12 = above;
        }
    }
    uint _e23 = k_12;
    b_items[(base_6 + _e23)] = item_2;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint offer_buf2_(uint base_7, uint room_3, uint n_11, uvec4 item_3) {
    if ((n_11 >= room_3)) {
        return n_11;
    }
    push_buf1_(base_7, n_11, item_3);
    return (n_11 + 1u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 load_buf3_(uint k_13) {
    uint _e3 = b_cost[k_13];
    uint _e8 = b_cost[(k_13 + 1u)];
    uint _e13 = b_cost[(k_13 + 2u)];
    uint _e18 = b_cost[(k_13 + 3u)];
    return uvec4(_e3, _e8, _e13, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 row_buf4_(uint table_2, uint list_3, uint j_6) {
    uint _e8 = b_cost[table_2];
    uvec4 _e13 = load_buf3_(((table_2 + 1u) + (4u * ((list_3 * _e8) + j_6))));
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint guess_buf5_(S1_Aim aim_2, uint cell_1) {
    uint best_3 = 0u;
    int e_3 = 0;
    uint _e5 = distance_(aim_2.width, aim_2.unit, cell_1, aim_2.goal);
    best_3 = _e5;
    int e_end9_ = int(aim_2.count);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e36 = e_3;
            e_3 = (_e36 + 1);
        }
        loop_init = false;
        int _e11 = e_3;
        if ((_e11 < e_end9_)) {
        } else {
            break;
        }
        {
            int _e15 = e_3;
            uvec4 _e17 = row_buf4_(aim_2.table, 2u, uint(_e15));
            uint _e24 = distance_(aim_2.width, aim_2.unit, cell_1, (aim_2.from_goal ? _e17.y : _e17.x));
            uint _e25 = best_3;
            int _e28 = e_3;
            uint _e32 = b_scratch[(aim_2.at + uint(_e28))];
            uint _e33 = sum(_e24, _e32);
            best_3 = min(_e25, _e33);
        }
    }
    uint _e38 = best_3;
    return _e38;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint first_buf6_res(uint table_3, uint list_4, uint key_1) {
    uint low_1 = 0u;
    uint high_1 = 0u;
    uint count_8 = b_cost[table_3];
    high_1 = count_8;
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
            uint _e26 = b_cost[((table_3 + 1u) + (4u * ((list_4 * count_8) + m)))];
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
NEMI_COMPUTE_GLSL(R"(bool grid_steps_free_buf7_res(uint base_8, uint width_4, uint height_3, int x_2, int y_2) {
    if (((((x_2 < 0) || (y_2 < 0)) || (x_2 >= int(width_4))) || (y_2 >= int(height_3)))) {
        return false;
    }
    uint _e24 = b_cost[((base_8 + (uint(y_2) * width_4)) + uint(x_2))];
    return (_e24 != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool may_step_buf8_res(uint base_9, uint width_5, uint height_4, int x_3, int y_3, int nx_1, int ny_1) {
    bool local_12 = false;
    bool _e7 = grid_steps_free_buf7_res(base_9, width_5, height_4, nx_1, ny_1);
    if (!(_e7)) {
        return false;
    }
    if (((x_3 == nx_1) || (y_3 == ny_1))) {
        return true;
    }
    bool _e14 = grid_steps_free_buf7_res(base_9, width_5, height_4, nx_1, y_3);
    if (_e14) {
        bool _e17 = grid_steps_free_buf7_res(base_9, width_5, height_4, x_3, ny_1);
        local_12 = _e17;
    } else {
        local_12 = false;
    }
    bool _e19 = local_12;
    return _e19;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool sees_buf9_(uint base_10, uint width_6, uint height_5, uint a_4, uint b_3) {
    int x_4 = 0;
    int y_4 = 0;
    int error = 0;
    int nx_2 = 0;
    int ny_2 = 0;
    x_4 = int((a_4 - width_6 * (a_4 / width_6)));
    y_4 = int((a_4 / width_6));
    int tx = int((b_3 - width_6 * (b_3 / width_6)));
    int ty = int((b_3 / width_6));
    int _e15 = x_4;
    int dx_7 = abs((tx - _e15));
    int _e18 = y_4;
    int dy_7 = abs((ty - _e18));
    int _e21 = x_4;
    int sx = ((_e21 < tx) ? 1 : -1);
    int _e26 = y_4;
    int sy = ((_e26 < ty) ? 1 : -1);
    int _e31 = x_4;
    int _e32 = y_4;
    bool _e33 = grid_steps_free_buf7_res(base_10, width_6, height_5, _e31, _e32);
    if (!(_e33)) {
        return false;
    }
    error = (dx_7 - dy_7);
    while(true) {
        int _e38 = x_4;
        int _e40 = y_4;
        if (((_e38 != tx) || (_e40 != ty))) {
        } else {
            break;
        }
        {
            int _e43 = error;
            int twice = (2 * _e43);
            int _e46 = x_4;
            nx_2 = _e46;
            int _e48 = y_4;
            ny_2 = _e48;
            if ((twice > -(dy_7))) {
                int _e52 = error;
                error = (_e52 - dy_7);
                int _e54 = nx_2;
                nx_2 = (_e54 + sx);
            }
            if ((twice < dx_7)) {
                int _e57 = error;
                error = (_e57 + dx_7);
                int _e59 = ny_2;
                ny_2 = (_e59 + sy);
            }
            int _e61 = x_4;
            int _e62 = y_4;
            int _e63 = nx_2;
            int _e64 = ny_2;
            bool _e65 = may_step_buf8_res(base_10, width_6, height_5, _e61, _e62, _e63, _e64);
            if (!(_e65)) {
                return false;
            }
            int _e68 = nx_2;
            x_4 = _e68;
            int _e69 = ny_2;
            y_4 = _e69;
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(int after_buf10_(uint base_11, uint width_7, uint height_6, uint u_1, int k_14) {
    ivec2 _e5 = way(k_14);
    int x_17 = int((u_1 - width_7 * (u_1 / width_7)));
    int y_17 = int((u_1 / width_7));
    bool _e14 = may_step_buf8_res(base_11, width_7, height_6, x_17, y_17, (x_17 + _e5.x), (y_17 + _e5.y));
    if (!(_e14)) {
        return -1;
    }
    return ((((y_17 + _e5.y) * int(width_7)) + x_17) + _e5.x);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 pop_buf11_(uint base_12, uint n_12) {
    uint k_15 = 0u;
    uint c_8 = 0u;
    uvec4 child_1 = uvec4(0u);
    uvec4 top = b_items[base_12];
    uint left_1 = (n_12 - 1u);
    uvec4 last_1 = b_items[(base_12 + left_1)];
    while(true) {
        if (true) {
        } else {
            break;
        }
        {
            uint _e15 = k_15;
            c_8 = ((2u * _e15) + 1u);
            uint _e20 = c_8;
            if ((_e20 >= left_1)) {
                break;
            }
            uint _e23 = c_8;
            uvec4 _e26 = b_items[(base_12 + _e23)];
            child_1 = _e26;
            uint _e28 = c_8;
            if (((_e28 + 1u) < left_1)) {
                uint _e33 = c_8;
                uvec4 right = b_items[((base_12 + _e33) + 1u)];
                uvec4 _e39 = child_1;
                bool _e40 = before(right, _e39);
                if (_e40) {
                    child_1 = right;
                    uint _e41 = c_8;
                    c_8 = (_e41 + 1u);
                }
            }
            uvec4 _e44 = child_1;
            bool _e45 = before(_e44, last_1);
            if (!(_e45)) {
                break;
            }
            uint _e48 = k_15;
            uvec4 _e51 = child_1;
            b_items[(base_12 + _e48)] = _e51;
            uint _e52 = c_8;
            k_15 = _e52;
        }
    }
    if ((left_1 > 0u)) {
        uint _e56 = k_15;
        b_items[(base_12 + _e56)] = last_1;
    }
    return top;
}

)"),
NEMI_COMPUTE_GLSL(R"(void weigh_buf12_(S1_Aim aim_3) {
    int e_4 = 0;
    int turn_1 = 0;
    uint best_4 = 0u;
    uint least_1 = 0u;
    int e_5 = 0;
    int f_1 = 0;
    uint marks = (aim_3.at + aim_3.count);
    int e_end10_ = int(aim_3.count);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e38 = e_4;
            e_4 = (_e38 + 1);
        }
        loop_init_1 = false;
        int _e8 = e_4;
        if ((_e8 < e_end10_)) {
        } else {
            break;
        }
        {
            int _e12 = e_4;
            uvec4 _e14 = row_buf4_(aim_3.table, 2u, uint(_e12));
            int _e17 = e_4;
            uint _e28 = distance_(aim_3.width, aim_3.unit, (aim_3.from_goal ? _e14.x : _e14.y), aim_3.goal);
            uint _e30 = sum(_e28, _e14.z);
            b_scratch[(aim_3.at + uint(_e17))] = _e30;
            int _e32 = e_4;
            b_scratch[(marks + uint(_e32))] = 0u;
        }
    }
    int turn_end11_ = int(aim_3.count);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e142 = turn_1;
            turn_1 = (_e142 + 1);
        }
        loop_init_2 = false;
        int _e44 = turn_1;
        if ((_e44 < turn_end11_)) {
        } else {
            break;
        }
        {
            best_4 = aim_3.count;
            uint _e48 = links_none();
            least_1 = _e48;
            int e_end12_ = int(aim_3.count);
            e_5 = 0;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e76 = e_5;
                    e_5 = (_e76 + 1);
                }
                loop_init_3 = false;
                int _e54 = e_5;
                if ((_e54 < e_end12_)) {
                } else {
                    break;
                }
                {
                    int _e57 = e_5;
                    uint _e61 = b_scratch[(marks + uint(_e57))];
                    if ((_e61 != 0u)) {
                        continue;
                    }
                    int _e66 = e_5;
                    uint weight = b_scratch[(aim_3.at + uint(_e66))];
                    uint _e71 = least_1;
                    if ((weight < _e71)) {
                        least_1 = weight;
                        int _e73 = e_5;
                        best_4 = uint(_e73);
                    }
                }
            }
            uint _e78 = best_4;
            if ((_e78 == aim_3.count)) {
                break;
            }
            uint _e82 = best_4;
            b_scratch[(marks + _e82)] = 1u;
            uint _e88 = best_4;
            uvec4 _e89 = row_buf4_(aim_3.table, 2u, _e88);
            int f_end13_ = int(aim_3.count);
            f_1 = 0;
            bool loop_init_4 = true;
            while(true) {
                if (!loop_init_4) {
                    int _e139 = f_1;
                    f_1 = (_e139 + 1);
                }
                loop_init_4 = false;
                int _e94 = f_1;
                if ((_e94 < f_end13_)) {
                } else {
                    break;
                }
                {
                    int _e97 = f_1;
                    uint _e101 = b_scratch[(marks + uint(_e97))];
                    if ((_e101 != 0u)) {
                        continue;
                    }
                    int _e106 = f_1;
                    uvec4 _e108 = row_buf4_(aim_3.table, 2u, uint(_e106));
                    uint _e119 = distance_(aim_3.width, aim_3.unit, (aim_3.from_goal ? _e108.x : _e108.y), (aim_3.from_goal ? _e89.y : _e89.x));
                    uint _e121 = sum(_e108.z, _e119);
                    uint _e122 = least_1;
                    uint _e123 = sum(_e121, _e122);
                    int _e126 = f_1;
                    uint _e130 = b_scratch[(aim_3.at + uint(_e126))];
                    if ((_e123 < _e130)) {
                        int _e134 = f_1;
                        b_scratch[(aim_3.at + uint(_e134))] = _e123;
                    }
                }
            }
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool closed_buf13_(uint count_3, uint start_3, uint goal_3) {
    bool local_13 = false;
    if (((start_3 >= count_3) || (goal_3 >= count_3))) {
        return true;
    }
    uint _e9 = b_cost[start_3];
    if (!((_e9 == 0u))) {
        uint _e17 = b_cost[goal_3];
        local_13 = (_e17 == 0u);
    } else {
        local_13 = true;
    }
    bool _e21 = local_13;
    return _e21;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint edges_1 = 0u;
    int c_1 = 0;
    uint n_1 = 0u;
    uint state_1 = 0u;
    uint settled_1 = 0u;
    bool found_1 = false;
    int k_1 = 0;
    uint last = 0u;
    int j_1 = 0;
    bool local_1 = false;
    bool local_2 = false;
    Params params_6 = b_params;
    uint i = id_1.x;
    if ((i >= params_6.info.z)) {
        return;
    }
    uint width_16 = params_6.info.x;
    uint height_15 = params_6.info.y;
    uint count_9 = params_6.info.w;
    uvec4 query = b_queries[i];
    uint start_8 = query.x;
    uint goal_10 = query.y;
    bool _e18 = closed_buf13_(count_9, start_8, goal_10);
    if (_e18) {
        uint _e21 = none();
        b_results[i] = uvec4(_e21, 0u, 0u, 0u);
        return;
    }
    uint costs = (i * params_6.caps.x);
    uint before_var_4 = (costs + count_9);
    uint marks_1 = (before_var_4 + count_9);
    uint base_27 = (i * params_6.caps.y);
    uint room_8 = params_6.caps.y;
    uint table_8 = params_6.extra.z;
    if ((params_6.extra.w != 0u)) {
        uint _e46 = b_cost[table_8];
        edges_1 = _e46;
    }
    uint _e49 = edges_1;
    S1_Aim aim_8 = S1_Aim(goal_10, false, width_16, 0u, table_8, _e49, (costs + (3u * count_9)));
    int c_end14_ = int(count_9);
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e78 = c_1;
            c_1 = (_e78 + 1);
        }
        loop_init_5 = false;
        int _e57 = c_1;
        if ((_e57 < c_end14_)) {
        } else {
            break;
        }
        {
            int _e60 = c_1;
            uint _e64 = none();
            b_scratch[(costs + uint(_e60))] = _e64;
            int _e66 = c_1;
            uint _e70 = none();
            b_scratch[(before_var_4 + uint(_e66))] = _e70;
            int _e72 = c_1;
            b_scratch[(marks_1 + uint(_e72))] = 0u;
        }
    }
    weigh_buf12_(aim_8);
    b_scratch[(costs + start_8)] = 0u;
    b_scratch[(before_var_4 + start_8)] = start_8;
    uint _e87 = guess_buf5_(aim_8, start_8);
    uint _e91 = offer_buf2_(base_27, room_8, 0u, uvec4(_e87, _e87, start_8, 0u));
    n_1 = _e91;
    while(true) {
        uint _e99 = n_1;
        if ((_e99 > 0u)) {
        } else {
            break;
        }
        {
            uint _e105 = settled_1;
            if (((query.z != 0u) && (_e105 >= query.z))) {
                break;
            }
            uint _e109 = n_1;
            uvec4 _e110 = pop_buf11_(base_27, _e109);
            uint _e111 = n_1;
            n_1 = (_e111 - 1u);
            uint u_3 = _e110.z;
            uint here = b_scratch[(costs + u_3)];
            uint _e122 = b_scratch[(marks_1 + u_3)];
            if (((_e122 != 0u) || (_e110.x != (here + _e110.y)))) {
                continue;
            }
            b_scratch[(marks_1 + u_3)] = 1u;
            uint _e134 = settled_1;
            settled_1 = (_e134 + 1u);
            if ((u_3 == goal_10)) {
                found_1 = true;
                break;
            }
            uint _e142 = b_scratch[(before_var_4 + u_3)];
            uint _e143 = flag();
            bool by_link = ((_e142 & _e143) != 0u);
            uint _e150 = b_scratch[(before_var_4 + u_3)];
            uint _e151 = parent(_e150);
            k_1 = 0;
            bool loop_init_6 = true;
            while(true) {
                if (!loop_init_6) {
                    int _e206 = k_1;
                    k_1 = (_e206 + 1);
                }
                loop_init_6 = false;
                int _e155 = k_1;
                if ((_e155 < 8)) {
                } else {
                    break;
                }
                {
                    int _e158 = k_1;
                    int _e159 = after_buf10_(0u, width_16, height_15, u_3, _e158);
                    if ((_e159 < 0)) {
                        continue;
                    }
                    uint v = uint(_e159);
                    uint _e166 = b_scratch[(marks_1 + v)];
                    if ((_e166 != 0u)) {
                        continue;
                    }
                    last = u_3;
                    if (!(by_link)) {
                        bool _e172 = sees_buf9_(0u, width_16, height_15, _e151, v);
                        if (_e172) {
                            last = _e151;
                        }
                    }
                    uint _e174 = last;
                    uint _e177 = b_scratch[(costs + _e174)];
                    uint _e179 = last;
                    uint _e180 = distance_(width_16, 0u, _e179, v);
                    uint next = (_e177 + _e180);
                    uint _e185 = b_scratch[(costs + v)];
                    if ((next >= _e185)) {
                        continue;
                    }
                    b_scratch[(costs + v)] = next;
                    uint _e193 = last;
                    b_scratch[(before_var_4 + v)] = _e193;
                    uint _e194 = guess_buf5_(aim_8, v);
                    uint _e195 = n_1;
                    uint _e199 = offer_buf2_(base_27, room_8, _e195, uvec4((next + _e194), _e194, v, 0u));
                    uint _e200 = n_1;
                    if ((_e199 == _e200)) {
                        uint _e202 = state_1;
                        state_1 = (_e202 | 2u);
                    }
                    n_1 = _e199;
                }
            }
            uint _e208 = edges_1;
            if ((_e208 == 0u)) {
                continue;
            }
            uint _e211 = edges_1;
            int j_end16_ = int(_e211);
            uint _e214 = first_buf6_res(table_8, 0u, u_3);
            j_1 = int(_e214);
            bool loop_init_7 = true;
            while(true) {
                if (!loop_init_7) {
                    int _e285 = j_1;
                    j_1 = (_e285 + 1);
                }
                loop_init_7 = false;
                int _e217 = j_1;
                if ((_e217 < j_end16_)) {
                } else {
                    break;
                }
                {
                    int _e220 = j_1;
                    uvec4 _e222 = row_buf4_(table_8, 0u, uint(_e220));
                    if ((_e222.x != u_3)) {
                        break;
                    }
                    uint _e226 = flag();
                    if (!(((_e222.w & _e226) != 0u))) {
                        uint _e236 = b_cost[_e222.y];
                        local_1 = (_e236 == 0u);
                    } else {
                        local_1 = true;
                    }
                    bool _e240 = local_1;
                    if (!(_e240)) {
                        uint _e248 = b_scratch[(marks_1 + _e222.y)];
                        local_2 = (_e248 != 0u);
                    } else {
                        local_2 = true;
                    }
                    bool _e252 = local_2;
                    if (_e252) {
                        continue;
                    }
                    uint _e254 = sum(here, _e222.z);
                    uint _e259 = b_scratch[(costs + _e222.y)];
                    if ((_e254 >= _e259)) {
                        continue;
                    }
                    b_scratch[(costs + _e222.y)] = _e254;
                    uint _e269 = flag();
                    b_scratch[(before_var_4 + _e222.y)] = (u_3 | _e269);
                    uint _e272 = guess_buf5_(aim_8, _e222.y);
                    uint _e273 = n_1;
                    uint _e274 = sum(_e254, _e272);
                    uint _e278 = offer_buf2_(base_27, room_8, _e273, uvec4(_e274, _e272, _e222.y, 0u));
                    uint _e279 = n_1;
                    if ((_e278 == _e279)) {
                        uint _e281 = state_1;
                        state_1 = (_e281 | 2u);
                    }
                    n_1 = _e278;
                }
            }
        }
    }
    bool _e287 = found_1;
    if (!(_e287)) {
        uint _e291 = none();
        uint _e292 = settled_1;
        uint _e294 = state_1;
        b_results[i] = uvec4(_e291, _e292, 0u, _e294);
        return;
    }
    uint _e301 = trace_buf0_res(before_var_4, start_8, goal_10, (i * params_6.caps.z), params_6.caps.z);
    uint _e307 = b_scratch[(costs + goal_10)];
    uint _e308 = settled_1;
    uint _e309 = state_1;
    b_results[i] = uvec4(_e307, _e308, _e301, ((_e309 | 1u) | ((_e301 > params_6.caps.z) ? 4u : 0u)));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint also(uint list_5, int dx_1, int dy_1) {
    int k_16 = 0;
    if ((dy_1 == 0)) {
        k_16 = ((dx_1 > 0) ? 0 : 1);
    } else {
        if ((dx_1 == 0)) {
            k_16 = ((dy_1 > 0) ? 2 : 3);
        } else {
            k_16 = ((4 + ((dx_1 > 0) ? 0 : 1)) + ((dy_1 > 0) ? 0 : 2));
        }
    }
    int _e34 = k_16;
    return ((list_5 << 4u) | uint((_e34 + 1)));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint trace_buf0_res_res(uint before_var_2, uint start_4, uint goal_4, uint at_2, uint room_4) {
    uint count_4 = 1u;
    uint c_9 = 0u;
    uint k_17 = 0u;
    c_9 = goal_4;
    while(true) {
        uint _e8 = c_9;
        if ((_e8 != start_4)) {
        } else {
            break;
        }
        {
            uint _e10 = count_4;
            count_4 = (_e10 + 1u);
            uint _e14 = c_9;
            uint _e17 = b_scratch[(before_var_2 + _e14)];
            uint _e18 = parent(_e17);
            c_9 = _e18;
        }
    }
    uint _e19 = count_4;
    if ((_e19 > room_4)) {
        uint _e21 = count_4;
        return _e21;
    }
    uint _e22 = count_4;
    k_17 = (at_2 + _e22);
    c_9 = goal_4;
    while(true) {
        uint _e25 = c_9;
        if ((_e25 != start_4)) {
        } else {
            break;
        }
        {
            uint _e28 = c_9;
            uint p_1 = b_scratch[(before_var_2 + _e28)];
            uint _e32 = k_17;
            k_17 = (_e32 - 1u);
            uint _e36 = k_17;
            uint _e38 = c_9;
            uint _e39 = flag();
            b_path[_e36] = (_e38 | (p_1 & _e39));
            uint _e42 = parent(p_1);
            c_9 = _e42;
        }
    }
    uint _e44 = k_17;
    b_path[(_e44 - 1u)] = start_4;
    uint _e48 = count_4;
    return _e48;
}

)"),
NEMI_COMPUTE_GLSL(R"(void push_buf1_res(uint base_13, uint n_13, uvec4 item_4) {
    uint k_18 = 0u;
    k_18 = n_13;
    while(true) {
        uint _e4 = k_18;
        if ((_e4 > 0u)) {
        } else {
            break;
        }
        {
            uint _e7 = k_18;
            uint above = ((_e7 - 1u) / 2u);
            uvec4 other = b_items[(base_13 + above)];
            bool _e16 = before(item_4, other);
            if (!(_e16)) {
                break;
            }
            uint _e19 = k_18;
            b_items[(base_13 + _e19)] = other;
            k_18 = above;
        }
    }
    uint _e23 = k_18;
    b_items[(base_13 + _e23)] = item_4;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint offer_buf2_res(uint base_14, uint room_5, uint n_14, uvec4 item_5) {
    if ((n_14 >= room_5)) {
        return n_14;
    }
    push_buf1_res(base_14, n_14, item_5);
    return (n_14 + 1u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 load_buf3_res(uint k_19) {
    uint _e3 = b_cost[k_19];
    uint _e8 = b_cost[(k_19 + 1u)];
    uint _e13 = b_cost[(k_19 + 2u)];
    uint _e18 = b_cost[(k_19 + 3u)];
    return uvec4(_e3, _e8, _e13, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 row_buf4_res(uint table_4, uint list_6, uint j_7) {
    uint _e8 = b_cost[table_4];
    uvec4 _e13 = load_buf3_res(((table_4 + 1u) + (4u * ((list_6 * _e8) + j_7))));
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint guess_buf5_res(S1_Aim aim_4, uint cell_2) {
    uint best_5 = 0u;
    int e_6 = 0;
    uint _e5 = distance_(aim_4.width, aim_4.unit, cell_2, aim_4.goal);
    best_5 = _e5;
    int e_end17_ = int(aim_4.count);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e36 = e_6;
            e_6 = (_e36 + 1);
        }
        loop_init = false;
        int _e11 = e_6;
        if ((_e11 < e_end17_)) {
        } else {
            break;
        }
        {
            int _e15 = e_6;
            uvec4 _e17 = row_buf4_res(aim_4.table, 2u, uint(_e15));
            uint _e24 = distance_(aim_4.width, aim_4.unit, cell_2, (aim_4.from_goal ? _e17.y : _e17.x));
            uint _e25 = best_5;
            int _e28 = e_6;
            uint _e32 = b_scratch[(aim_4.at + uint(_e28))];
            uint _e33 = sum(_e24, _e32);
            best_5 = min(_e25, _e33);
        }
    }
    uint _e38 = best_5;
    return _e38;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint first_buf6_res_res(uint table_5, uint list_7, uint key_2) {
    uint low_2 = 0u;
    uint high_2 = 0u;
    uint count_8 = b_cost[table_5];
    high_2 = count_8;
    while(true) {
        uint _e9 = low_2;
        uint _e10 = high_2;
        if ((_e9 < _e10)) {
        } else {
            break;
        }
        {
            uint _e12 = low_2;
            uint _e13 = high_2;
            uint m = ((_e12 + _e13) / 2u);
            uint _e26 = b_cost[((table_5 + 1u) + (4u * ((list_7 * count_8) + m)))];
            if ((_e26 < key_2)) {
                low_2 = (m + 1u);
            } else {
                high_2 = m;
            }
        }
    }
    uint _e30 = low_2;
    return _e30;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool grid_steps_free_buf7_res_res(uint base_15, uint width_8, uint height_7, int x_5, int y_5) {
    if (((((x_5 < 0) || (y_5 < 0)) || (x_5 >= int(width_8))) || (y_5 >= int(height_7)))) {
        return false;
    }
    uint _e24 = b_cost[((base_15 + (uint(y_5) * width_8)) + uint(x_5))];
    return (_e24 != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool free_buf8_(Params params, int x_6, int y_6) {
    bool _e8 = grid_steps_free_buf7_res_res(0u, params.info.x, params.info.y, x_6, y_6);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool starts_link_buf9_(Params params_1, uint cell_3) {
    if ((params_1.extra.w == 0u)) {
        return false;
    }
    uint table_8 = params_1.extra.z;
    uint _e10 = first_buf6_res_res(table_8, 0u, cell_3);
    uint _e13 = b_cost[table_8];
    if ((_e10 >= _e13)) {
        return false;
    }
    uvec4 _e17 = row_buf4_res(table_8, 0u, _e10);
    return (_e17.x == cell_3);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool may_step_buf10_(uint base_16, uint width_9, uint height_8, int x_7, int y_7, int nx_3, int ny_3) {
    bool local_14 = false;
    bool _e7 = grid_steps_free_buf7_res_res(base_16, width_9, height_8, nx_3, ny_3);
    if (!(_e7)) {
        return false;
    }
    if (((x_7 == nx_3) || (y_7 == ny_3))) {
        return true;
    }
    bool _e14 = grid_steps_free_buf7_res_res(base_16, width_9, height_8, nx_3, y_7);
    if (_e14) {
        bool _e17 = grid_steps_free_buf7_res_res(base_16, width_9, height_8, x_7, ny_3);
        local_14 = _e17;
    } else {
        local_14 = false;
    }
    bool _e19 = local_14;
    return _e19;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool steps_buf11_(Params params_2, int x_8, int y_8, int dx_2, int dy_2) {
    bool _e12 = may_step_buf10_(0u, params_2.info.x, params_2.info.y, x_8, y_8, (x_8 + dx_2), (y_8 + dy_2));
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(int leap_straight_buf12_(Params params_3, int from_x, int from_y, int dx_3, int dy_3, uint goal_5) {
    int x_9 = 0;
    int y_9 = 0;
    bool local_15 = false;
    bool local_16 = false;
    x_9 = from_x;
    y_9 = from_y;
    while(true) {
        if (true) {
        } else {
            break;
        }
        {
            int _e9 = x_9;
            int _e10 = y_9;
            bool _e11 = steps_buf11_(params_3, _e9, _e10, dx_3, dy_3);
            if (!(_e11)) {
                return -1;
            }
            int _e14 = x_9;
            x_9 = (_e14 + dx_3);
            int _e16 = y_9;
            y_9 = (_e16 + dy_3);
            int _e18 = y_9;
            int _e23 = x_9;
            uint cell_5 = ((uint(_e18) * params_3.info.x) + uint(_e23));
            if ((cell_5 == goal_5)) {
                return int(cell_5);
            }
            bool _e28 = starts_link_buf9_(params_3, cell_5);
            if (_e28) {
                return int(cell_5);
            }
            int sx = abs(dy_3);
            int sy = abs(dx_3);
            int _e32 = x_9;
            int _e34 = y_9;
            bool _e36 = free_buf8_(params_3, (_e32 - sx), (_e34 - sy));
            if (_e36) {
                int _e39 = x_9;
                int _e42 = y_9;
                bool _e45 = free_buf8_(params_3, ((_e39 - sx) - dx_3), ((_e42 - sy) - dy_3));
                local_15 = !(_e45);
            } else {
                local_15 = false;
            }
            bool _e48 = local_15;
            if (_e48) {
                return int(cell_5);
            }
            int _e50 = x_9;
            int _e52 = y_9;
            bool _e54 = free_buf8_(params_3, (_e50 + sx), (_e52 + sy));
            if (_e54) {
                int _e57 = x_9;
                int _e60 = y_9;
                bool _e63 = free_buf8_(params_3, ((_e57 + sx) - dx_3), ((_e60 + sy) - dy_3));
                local_16 = !(_e63);
            } else {
                local_16 = false;
            }
            bool _e66 = local_16;
            if (_e66) {
                return int(cell_5);
            }
        }
    }
    return -1;
}

)"),
NEMI_COMPUTE_GLSL(R"(int leap_from_buf13_(Params params_4, int from_x_1, int from_y_1, int dx_4, int dy_4, uint goal_6) {
    int x_10 = 0;
    int y_10 = 0;
    if (((dx_4 == 0) || (dy_4 == 0))) {
        int _e11 = leap_straight_buf12_(params_4, from_x_1, from_y_1, dx_4, dy_4, goal_6);
        return _e11;
    }
    x_10 = from_x_1;
    y_10 = from_y_1;
    while(true) {
        if (true) {
        } else {
            break;
        }
        {
            int _e15 = x_10;
            int _e16 = y_10;
            bool _e17 = steps_buf11_(params_4, _e15, _e16, dx_4, dy_4);
            if (!(_e17)) {
                return -1;
            }
            int _e20 = x_10;
            x_10 = (_e20 + dx_4);
            int _e22 = y_10;
            y_10 = (_e22 + dy_4);
            int _e24 = y_10;
            int _e29 = x_10;
            uint cell_6 = ((uint(_e24) * params_4.info.x) + uint(_e29));
            if ((cell_6 == goal_6)) {
                return int(cell_6);
            }
            bool _e34 = starts_link_buf9_(params_4, cell_6);
            if (_e34) {
                return int(cell_6);
            }
            int _e36 = x_10;
            int _e37 = y_10;
            int _e39 = leap_straight_buf12_(params_4, _e36, _e37, dx_4, 0, goal_6);
            if ((_e39 >= 0)) {
                return int(cell_6);
            }
            int _e43 = x_10;
            int _e44 = y_10;
            int _e46 = leap_straight_buf12_(params_4, _e43, _e44, 0, dy_4, goal_6);
            if ((_e46 >= 0)) {
                return int(cell_6);
            }
        }
    }
    return -1;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint headings_buf14_(Params params_5, int x_11, int y_11, int dx_5, int dy_5) {
    uint list_8 = 0u;
    int j_8 = 0;
    if (((dx_5 == 0) && (dy_5 == 0))) {
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e33 = j_8;
                j_8 = (_e33 + 1);
            }
            loop_init_1 = false;
            int _e15 = j_8;
            if ((_e15 < 8)) {
            } else {
                break;
            }
            {
                int _e17 = j_8;
                ivec2 _e20 = way((7 - _e17));
                bool _e23 = steps_buf11_(params_5, x_11, y_11, _e20.x, _e20.y);
                if (_e23) {
                    uint _e24 = list_8;
                    int _e27 = j_8;
                    list_8 = ((_e24 << 4u) | uint((8 - _e27)));
                }
            }
        }
        uint _e35 = list_8;
        return _e35;
    }
    if (((dx_5 != 0) && (dy_5 != 0))) {
        bool _e42 = free_buf8_(params_5, x_11, (y_11 + dy_5));
        bool _e44 = free_buf8_(params_5, (x_11 + dx_5), y_11);
        if ((_e42 && _e44)) {
            bool _e48 = free_buf8_(params_5, (x_11 + dx_5), (y_11 + dy_5));
            if (_e48) {
                uint _e49 = list_8;
                uint _e50 = also(_e49, dx_5, dy_5);
                list_8 = _e50;
            }
        }
        if (_e44) {
            uint _e51 = list_8;
            uint _e53 = also(_e51, dx_5, 0);
            list_8 = _e53;
        }
        if (_e42) {
            uint _e54 = list_8;
            uint _e56 = also(_e54, 0, dy_5);
            list_8 = _e56;
        }
        uint _e57 = list_8;
        return _e57;
    }
    int sx_1 = abs(dy_5);
    int sy_1 = abs(dx_5);
    bool _e62 = free_buf8_(params_5, (x_11 + dx_5), (y_11 + dy_5));
    bool _e65 = free_buf8_(params_5, (x_11 + sx_1), (y_11 + sy_1));
    bool _e68 = free_buf8_(params_5, (x_11 - sx_1), (y_11 - sy_1));
    if (_e68) {
        uint _e69 = list_8;
        uint _e72 = also(_e69, -(sx_1), -(sy_1));
        list_8 = _e72;
    }
    if (_e65) {
        uint _e73 = list_8;
        uint _e74 = also(_e73, sx_1, sy_1);
        list_8 = _e74;
    }
    if (_e62) {
        if (_e68) {
            bool _e79 = free_buf8_(params_5, ((x_11 + dx_5) - sx_1), ((y_11 + dy_5) - sy_1));
            if (_e79) {
                uint _e80 = list_8;
                uint _e83 = also(_e80, (dx_5 - sx_1), (dy_5 - sy_1));
                list_8 = _e83;
            }
        }
        if (_e65) {
            bool _e88 = free_buf8_(params_5, ((x_11 + dx_5) + sx_1), ((y_11 + dy_5) + sy_1));
            if (_e88) {
                uint _e89 = list_8;
                uint _e92 = also(_e89, (dx_5 + sx_1), (dy_5 + sy_1));
                list_8 = _e92;
            }
        }
        uint _e93 = list_8;
        uint _e94 = also(_e93, dx_5, dy_5);
        list_8 = _e94;
    }
    uint _e95 = list_8;
    return _e95;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 pop_buf15_(uint base_17, uint n_15) {
    uint k_20 = 0u;
    uint c_10 = 0u;
    uvec4 child_2 = uvec4(0u);
    uvec4 top = b_items[base_17];
    uint left_1 = (n_15 - 1u);
    uvec4 last_1 = b_items[(base_17 + left_1)];
    while(true) {
        if (true) {
        } else {
            break;
        }
        {
            uint _e15 = k_20;
            c_10 = ((2u * _e15) + 1u);
            uint _e20 = c_10;
            if ((_e20 >= left_1)) {
                break;
            }
            uint _e23 = c_10;
            uvec4 _e26 = b_items[(base_17 + _e23)];
            child_2 = _e26;
            uint _e28 = c_10;
            if (((_e28 + 1u) < left_1)) {
                uint _e33 = c_10;
                uvec4 right = b_items[((base_17 + _e33) + 1u)];
                uvec4 _e39 = child_2;
                bool _e40 = before(right, _e39);
                if (_e40) {
                    child_2 = right;
                    uint _e41 = c_10;
                    c_10 = (_e41 + 1u);
                }
            }
            uvec4 _e44 = child_2;
            bool _e45 = before(_e44, last_1);
            if (!(_e45)) {
                break;
            }
            uint _e48 = k_20;
            uvec4 _e51 = child_2;
            b_items[(base_17 + _e48)] = _e51;
            uint _e52 = c_10;
            k_20 = _e52;
        }
    }
    if ((left_1 > 0u)) {
        uint _e56 = k_20;
        b_items[(base_17 + _e56)] = last_1;
    }
    return top;
}

)"),
NEMI_COMPUTE_GLSL(R"(void weigh_buf16_(S1_Aim aim_5) {
    int e_7 = 0;
    int turn_2 = 0;
    uint best_6 = 0u;
    uint least_2 = 0u;
    int e_8 = 0;
    int f_2 = 0;
    uint marks = (aim_5.at + aim_5.count);
    int e_end19_ = int(aim_5.count);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e38 = e_7;
            e_7 = (_e38 + 1);
        }
        loop_init_2 = false;
        int _e8 = e_7;
        if ((_e8 < e_end19_)) {
        } else {
            break;
        }
        {
            int _e12 = e_7;
            uvec4 _e14 = row_buf4_res(aim_5.table, 2u, uint(_e12));
            int _e17 = e_7;
            uint _e28 = distance_(aim_5.width, aim_5.unit, (aim_5.from_goal ? _e14.x : _e14.y), aim_5.goal);
            uint _e30 = sum(_e28, _e14.z);
            b_scratch[(aim_5.at + uint(_e17))] = _e30;
            int _e32 = e_7;
            b_scratch[(marks + uint(_e32))] = 0u;
        }
    }
    int turn_end20_ = int(aim_5.count);
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e142 = turn_2;
            turn_2 = (_e142 + 1);
        }
        loop_init_3 = false;
        int _e44 = turn_2;
        if ((_e44 < turn_end20_)) {
        } else {
            break;
        }
        {
            best_6 = aim_5.count;
            uint _e48 = links_none();
            least_2 = _e48;
            int e_end21_ = int(aim_5.count);
            e_8 = 0;
            bool loop_init_4 = true;
            while(true) {
                if (!loop_init_4) {
                    int _e76 = e_8;
                    e_8 = (_e76 + 1);
                }
                loop_init_4 = false;
                int _e54 = e_8;
                if ((_e54 < e_end21_)) {
                } else {
                    break;
                }
                {
                    int _e57 = e_8;
                    uint _e61 = b_scratch[(marks + uint(_e57))];
                    if ((_e61 != 0u)) {
                        continue;
                    }
                    int _e66 = e_8;
                    uint weight = b_scratch[(aim_5.at + uint(_e66))];
                    uint _e71 = least_2;
                    if ((weight < _e71)) {
                        least_2 = weight;
                        int _e73 = e_8;
                        best_6 = uint(_e73);
                    }
                }
            }
            uint _e78 = best_6;
            if ((_e78 == aim_5.count)) {
                break;
            }
            uint _e82 = best_6;
            b_scratch[(marks + _e82)] = 1u;
            uint _e88 = best_6;
            uvec4 _e89 = row_buf4_res(aim_5.table, 2u, _e88);
            int f_end22_ = int(aim_5.count);
            f_2 = 0;
            bool loop_init_5 = true;
            while(true) {
                if (!loop_init_5) {
                    int _e139 = f_2;
                    f_2 = (_e139 + 1);
                }
                loop_init_5 = false;
                int _e94 = f_2;
                if ((_e94 < f_end22_)) {
                } else {
                    break;
                }
                {
                    int _e97 = f_2;
                    uint _e101 = b_scratch[(marks + uint(_e97))];
                    if ((_e101 != 0u)) {
                        continue;
                    }
                    int _e106 = f_2;
                    uvec4 _e108 = row_buf4_res(aim_5.table, 2u, uint(_e106));
                    uint _e119 = distance_(aim_5.width, aim_5.unit, (aim_5.from_goal ? _e108.x : _e108.y), (aim_5.from_goal ? _e89.y : _e89.x));
                    uint _e121 = sum(_e108.z, _e119);
                    uint _e122 = least_2;
                    uint _e123 = sum(_e121, _e122);
                    int _e126 = f_2;
                    uint _e130 = b_scratch[(aim_5.at + uint(_e126))];
                    if ((_e123 < _e130)) {
                        int _e134 = f_2;
                        b_scratch[(aim_5.at + uint(_e134))] = _e123;
                    }
                }
            }
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool closed_buf17_(uint count_5, uint start_5, uint goal_7) {
    bool local_17 = false;
    if (((start_5 >= count_5) || (goal_7 >= count_5))) {
        return true;
    }
    uint _e9 = b_cost[start_5];
    if (!((_e9 == 0u))) {
        uint _e17 = b_cost[goal_7];
        local_17 = (_e17 == 0u);
    } else {
        local_17 = true;
    }
    bool _e21 = local_17;
    return _e21;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    uint edges_2 = 0u;
    int c_2 = 0;
    uint n_2 = 0u;
    uint state_2 = 0u;
    uint settled_2 = 0u;
    bool found_2 = false;
    int dx = 0;
    int dy = 0;
    uint list = 0u;
    int j_2 = 0;
    bool local_3 = false;
    bool local_4 = false;
    Params params_6 = b_params;
    uint i = id_2.x;
    if ((i >= params_6.info.z)) {
        return;
    }
    uint width_16 = params_6.info.x;
    uint count_9 = params_6.info.w;
    uint unit_1 = params_6.caps.w;
    uvec4 query = b_queries[i];
    uint start_8 = query.x;
    uint goal_10 = query.y;
    if ((unit_1 == 0u)) {
        uint _e22 = none();
        b_results[i] = uvec4(_e22, 0u, 0u, 8u);
        return;
    }
    bool _e27 = closed_buf17_(count_9, start_8, goal_10);
    if (_e27) {
        uint _e30 = none();
        b_results[i] = uvec4(_e30, 0u, 0u, 0u);
        return;
    }
    uint costs = (i * params_6.caps.x);
    uint before_var_4 = (costs + count_9);
    uint marks_1 = (before_var_4 + count_9);
    uint base_27 = (i * params_6.caps.y);
    uint room_8 = params_6.caps.y;
    uint table_9 = params_6.extra.z;
    if ((params_6.extra.w != 0u)) {
        uint _e55 = b_cost[table_9];
        edges_2 = _e55;
    }
    uint _e57 = edges_2;
    S1_Aim aim_8 = S1_Aim(goal_10, false, width_16, unit_1, table_9, _e57, (costs + (3u * count_9)));
    int c_end23_ = int(count_9);
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            int _e86 = c_2;
            c_2 = (_e86 + 1);
        }
        loop_init_6 = false;
        int _e65 = c_2;
        if ((_e65 < c_end23_)) {
        } else {
            break;
        }
        {
            int _e68 = c_2;
            uint _e72 = none();
            b_scratch[(costs + uint(_e68))] = _e72;
            int _e74 = c_2;
            uint _e78 = none();
            b_scratch[(before_var_4 + uint(_e74))] = _e78;
            int _e80 = c_2;
            b_scratch[(marks_1 + uint(_e80))] = 0u;
        }
    }
    weigh_buf16_(aim_8);
    b_scratch[(costs + start_8)] = 0u;
    b_scratch[(before_var_4 + start_8)] = start_8;
    uint _e95 = guess_buf5_res(aim_8, start_8);
    uint _e99 = offer_buf2_res(base_27, room_8, 0u, uvec4(_e95, _e95, start_8, 0u));
    n_2 = _e99;
    while(true) {
        uint _e107 = n_2;
        if ((_e107 > 0u)) {
        } else {
            break;
        }
        {
            uint _e113 = settled_2;
            if (((query.z != 0u) && (_e113 >= query.z))) {
                break;
            }
            uint _e117 = n_2;
            uvec4 _e118 = pop_buf15_(base_27, _e117);
            uint _e119 = n_2;
            n_2 = (_e119 - 1u);
            uint u_3 = _e118.z;
            uint here = b_scratch[(costs + u_3)];
            uint _e130 = b_scratch[(marks_1 + u_3)];
            if (((_e130 != 0u) || (_e118.x != (here + _e118.y)))) {
                continue;
            }
            b_scratch[(marks_1 + u_3)] = 1u;
            uint _e142 = settled_2;
            settled_2 = (_e142 + 1u);
            if ((u_3 == goal_10)) {
                found_2 = true;
                break;
            }
            int x_17 = int((u_3 - width_16 * (u_3 / width_16)));
            int y_17 = int((u_3 / width_16));
            dx = 0;
            dy = 0;
            uint _e158 = b_scratch[(before_var_4 + u_3)];
            uint _e159 = flag();
            if (((_e158 & _e159) == 0u)) {
                uint _e166 = b_scratch[(before_var_4 + u_3)];
                uint _e167 = parent(_e166);
                dx = min(max((x_17 - int((_e167 - width_16 * (_e167 / width_16)))), -1), 1);
                dy = min(max((y_17 - int((_e167 / width_16))), -1), 1);
            }
            int _e180 = dx;
            int _e181 = dy;
            uint _e182 = headings_buf14_(params_6, x_17, y_17, _e180, _e181);
            list = _e182;
            while(true) {
                uint _e184 = list;
                if ((_e184 != 0u)) {
                } else {
                    break;
                }
                {
                    uint _e187 = list;
                    ivec2 _e193 = way((int((_e187 & 15u)) - 1));
                    uint _e194 = list;
                    list = (_e194 >> 4u);
                    int _e199 = leap_from_buf13_(params_6, x_17, y_17, _e193.x, _e193.y, goal_10);
                    if ((_e199 < 0)) {
                        continue;
                    }
                    uint v = uint(_e199);
                    uint _e206 = b_scratch[(marks_1 + v)];
                    if ((_e206 != 0u)) {
                        continue;
                    }
                    uint _e209 = distance_(width_16, unit_1, u_3, v);
                    uint next = (here + _e209);
                    uint _e214 = b_scratch[(costs + v)];
                    if ((next >= _e214)) {
                        continue;
                    }
                    b_scratch[(costs + v)] = next;
                    b_scratch[(before_var_4 + v)] = u_3;
                    uint _e222 = guess_buf5_res(aim_8, v);
                    uint _e223 = n_2;
                    uint _e227 = offer_buf2_res(base_27, room_8, _e223, uvec4((next + _e222), _e222, v, 0u));
                    uint _e228 = n_2;
                    if ((_e227 == _e228)) {
                        uint _e230 = state_2;
                        state_2 = (_e230 | 2u);
                    }
                    n_2 = _e227;
                }
            }
            uint _e233 = edges_2;
            if ((_e233 == 0u)) {
                continue;
            }
            uint _e236 = edges_2;
            int j_end24_ = int(_e236);
            uint _e239 = first_buf6_res_res(table_9, 0u, u_3);
            j_2 = int(_e239);
            bool loop_init_7 = true;
            while(true) {
                if (!loop_init_7) {
                    int _e310 = j_2;
                    j_2 = (_e310 + 1);
                }
                loop_init_7 = false;
                int _e242 = j_2;
                if ((_e242 < j_end24_)) {
                } else {
                    break;
                }
                {
                    int _e245 = j_2;
                    uvec4 _e247 = row_buf4_res(table_9, 0u, uint(_e245));
                    if ((_e247.x != u_3)) {
                        break;
                    }
                    uint _e251 = flag();
                    if (!(((_e247.w & _e251) != 0u))) {
                        uint _e261 = b_cost[_e247.y];
                        local_3 = (_e261 == 0u);
                    } else {
                        local_3 = true;
                    }
                    bool _e265 = local_3;
                    if (!(_e265)) {
                        uint _e273 = b_scratch[(marks_1 + _e247.y)];
                        local_4 = (_e273 != 0u);
                    } else {
                        local_4 = true;
                    }
                    bool _e277 = local_4;
                    if (_e277) {
                        continue;
                    }
                    uint _e279 = sum(here, _e247.z);
                    uint _e284 = b_scratch[(costs + _e247.y)];
                    if ((_e279 >= _e284)) {
                        continue;
                    }
                    b_scratch[(costs + _e247.y)] = _e279;
                    uint _e294 = flag();
                    b_scratch[(before_var_4 + _e247.y)] = (u_3 | _e294);
                    uint _e297 = guess_buf5_res(aim_8, _e247.y);
                    uint _e298 = n_2;
                    uint _e299 = sum(_e279, _e297);
                    uint _e303 = offer_buf2_res(base_27, room_8, _e298, uvec4(_e299, _e297, _e247.y, 0u));
                    uint _e304 = n_2;
                    if ((_e303 == _e304)) {
                        uint _e306 = state_2;
                        state_2 = (_e306 | 2u);
                    }
                    n_2 = _e303;
                }
            }
        }
    }
    bool _e312 = found_2;
    if (!(_e312)) {
        uint _e316 = none();
        uint _e317 = settled_2;
        uint _e319 = state_2;
        b_results[i] = uvec4(_e316, _e317, 0u, _e319);
        return;
    }
    uint _e326 = trace_buf0_res_res(before_var_4, start_8, goal_10, (i * params_6.caps.z), params_6.caps.z);
    uint _e332 = b_scratch[(costs + goal_10)];
    uint _e333 = settled_2;
    uint _e334 = state_2;
    b_results[i] = uvec4(_e332, _e333, _e326, ((_e334 | 1u) | ((_e326 > params_6.caps.z) ? 4u : 0u)));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint trace_buf0_res_res_res(uint before_var_3, uint start_6, uint goal_8, uint at_3, uint room_6) {
    uint count_6 = 1u;
    uint c_11 = 0u;
    uint k_21 = 0u;
    c_11 = goal_8;
    while(true) {
        uint _e8 = c_11;
        if ((_e8 != start_6)) {
        } else {
            break;
        }
        {
            uint _e10 = count_6;
            count_6 = (_e10 + 1u);
            uint _e14 = c_11;
            uint _e17 = b_scratch[(before_var_3 + _e14)];
            uint _e18 = parent(_e17);
            c_11 = _e18;
        }
    }
    uint _e19 = count_6;
    if ((_e19 > room_6)) {
        uint _e21 = count_6;
        return _e21;
    }
    uint _e22 = count_6;
    k_21 = (at_3 + _e22);
    c_11 = goal_8;
    while(true) {
        uint _e25 = c_11;
        if ((_e25 != start_6)) {
        } else {
            break;
        }
        {
            uint _e28 = c_11;
            uint p_1 = b_scratch[(before_var_3 + _e28)];
            uint _e32 = k_21;
            k_21 = (_e32 - 1u);
            uint _e36 = k_21;
            uint _e38 = c_11;
            uint _e39 = flag();
            b_path[_e36] = (_e38 | (p_1 & _e39));
            uint _e42 = parent(p_1);
            c_11 = _e42;
        }
    }
    uint _e44 = k_21;
    b_path[(_e44 - 1u)] = start_6;
    uint _e48 = count_6;
    return _e48;
}

)"),
NEMI_COMPUTE_GLSL(R"(void push_buf1_res_res(uint base_18, uint n_16, uvec4 item_6) {
    uint k_22 = 0u;
    k_22 = n_16;
    while(true) {
        uint _e4 = k_22;
        if ((_e4 > 0u)) {
        } else {
            break;
        }
        {
            uint _e7 = k_22;
            uint above = ((_e7 - 1u) / 2u);
            uvec4 other = b_items[(base_18 + above)];
            bool _e16 = before(item_6, other);
            if (!(_e16)) {
                break;
            }
            uint _e19 = k_22;
            b_items[(base_18 + _e19)] = other;
            k_22 = above;
        }
    }
    uint _e23 = k_22;
    b_items[(base_18 + _e23)] = item_6;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint offer_buf2_res_res(uint base_19, uint room_7, uint n_17, uvec4 item_7) {
    if ((n_17 >= room_7)) {
        return n_17;
    }
    push_buf1_res_res(base_19, n_17, item_7);
    return (n_17 + 1u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 load_buf3_res_res(uint k_23) {
    uint _e3 = b_cost[k_23];
    uint _e8 = b_cost[(k_23 + 1u)];
    uint _e13 = b_cost[(k_23 + 2u)];
    uint _e18 = b_cost[(k_23 + 3u)];
    return uvec4(_e3, _e8, _e13, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 row_buf4_res_res(uint table_6, uint list_9, uint j_9) {
    uint _e8 = b_cost[table_6];
    uvec4 _e13 = load_buf3_res_res(((table_6 + 1u) + (4u * ((list_9 * _e8) + j_9))));
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint guess_buf5_res_res(S1_Aim aim_6, uint cell_4) {
    uint best_7 = 0u;
    int e_9 = 0;
    uint _e5 = distance_(aim_6.width, aim_6.unit, cell_4, aim_6.goal);
    best_7 = _e5;
    int e_end25_ = int(aim_6.count);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e36 = e_9;
            e_9 = (_e36 + 1);
        }
        loop_init = false;
        int _e11 = e_9;
        if ((_e11 < e_end25_)) {
        } else {
            break;
        }
        {
            int _e15 = e_9;
            uvec4 _e17 = row_buf4_res_res(aim_6.table, 2u, uint(_e15));
            uint _e24 = distance_(aim_6.width, aim_6.unit, cell_4, (aim_6.from_goal ? _e17.y : _e17.x));
            uint _e25 = best_7;
            int _e28 = e_9;
            uint _e32 = b_scratch[(aim_6.at + uint(_e28))];
            uint _e33 = sum(_e24, _e32);
            best_7 = min(_e25, _e33);
        }
    }
    uint _e38 = best_7;
    return _e38;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint first_buf6_res_res_res(uint table_7, uint list_10, uint key_3) {
    uint low_3 = 0u;
    uint high_3 = 0u;
    uint count_8 = b_cost[table_7];
    high_3 = count_8;
    while(true) {
        uint _e9 = low_3;
        uint _e10 = high_3;
        if ((_e9 < _e10)) {
        } else {
            break;
        }
        {
            uint _e12 = low_3;
            uint _e13 = high_3;
            uint m = ((_e12 + _e13) / 2u);
            uint _e26 = b_cost[((table_7 + 1u) + (4u * ((list_10 * count_8) + m)))];
            if ((_e26 < key_3)) {
                low_3 = (m + 1u);
            } else {
                high_3 = m;
            }
        }
    }
    uint _e30 = low_3;
    return _e30;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool grid_steps_free_buf7_res_res_res(uint base_20, uint width_10, uint height_9, int x_12, int y_12) {
    if (((((x_12 < 0) || (y_12 < 0)) || (x_12 >= int(width_10))) || (y_12 >= int(height_9)))) {
        return false;
    }
    uint _e24 = b_cost[((base_20 + (uint(y_12) * width_10)) + uint(x_12))];
    return (_e24 != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool may_step_buf8_res_res(uint base_21, uint width_11, uint height_10, int x_13, int y_13, int nx_4, int ny_4) {
    bool local_18 = false;
    bool _e7 = grid_steps_free_buf7_res_res_res(base_21, width_11, height_10, nx_4, ny_4);
    if (!(_e7)) {
        return false;
    }
    if (((x_13 == nx_4) || (y_13 == ny_4))) {
        return true;
    }
    bool _e14 = grid_steps_free_buf7_res_res_res(base_21, width_11, height_10, nx_4, y_13);
    if (_e14) {
        bool _e17 = grid_steps_free_buf7_res_res_res(base_21, width_11, height_10, x_13, ny_4);
        local_18 = _e17;
    } else {
        local_18 = false;
    }
    bool _e19 = local_18;
    return _e19;
}

)"),
NEMI_COMPUTE_GLSL(R"(int after_buf9_res(uint base_22, uint width_12, uint height_11, uint u_2, int k_24) {
    ivec2 _e5 = way(k_24);
    int x_17 = int((u_2 - width_12 * (u_2 / width_12)));
    int y_17 = int((u_2 / width_12));
    bool _e14 = may_step_buf8_res_res(base_22, width_12, height_11, x_17, y_17, (x_17 + _e5.x), (y_17 + _e5.y));
    if (!(_e14)) {
        return -1;
    }
    return ((((y_17 + _e5.y) * int(width_12)) + x_17) + _e5.x);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 pop_buf10_res(uint base_23, uint n_18) {
    uint k_25 = 0u;
    uint c_12 = 0u;
    uvec4 child_3 = uvec4(0u);
    uvec4 top = b_items[base_23];
    uint left_1 = (n_18 - 1u);
    uvec4 last_1 = b_items[(base_23 + left_1)];
    while(true) {
        if (true) {
        } else {
            break;
        }
        {
            uint _e15 = k_25;
            c_12 = ((2u * _e15) + 1u);
            uint _e20 = c_12;
            if ((_e20 >= left_1)) {
                break;
            }
            uint _e23 = c_12;
            uvec4 _e26 = b_items[(base_23 + _e23)];
            child_3 = _e26;
            uint _e28 = c_12;
            if (((_e28 + 1u) < left_1)) {
                uint _e33 = c_12;
                uvec4 right = b_items[((base_23 + _e33) + 1u)];
                uvec4 _e39 = child_3;
                bool _e40 = before(right, _e39);
                if (_e40) {
                    child_3 = right;
                    uint _e41 = c_12;
                    c_12 = (_e41 + 1u);
                }
            }
            uvec4 _e44 = child_3;
            bool _e45 = before(_e44, last_1);
            if (!(_e45)) {
                break;
            }
            uint _e48 = k_25;
            uvec4 _e51 = child_3;
            b_items[(base_23 + _e48)] = _e51;
            uint _e52 = c_12;
            k_25 = _e52;
        }
    }
    if ((left_1 > 0u)) {
        uint _e56 = k_25;
        b_items[(base_23 + _e56)] = last_1;
    }
    return top;
}

)"),
NEMI_COMPUTE_GLSL(R"(void weigh_buf11_res(S1_Aim aim_7) {
    int e_10 = 0;
    int turn_3 = 0;
    uint best_8 = 0u;
    uint least_3 = 0u;
    int e_11 = 0;
    int f_3 = 0;
    uint marks = (aim_7.at + aim_7.count);
    int e_end26_ = int(aim_7.count);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e38 = e_10;
            e_10 = (_e38 + 1);
        }
        loop_init_1 = false;
        int _e8 = e_10;
        if ((_e8 < e_end26_)) {
        } else {
            break;
        }
        {
            int _e12 = e_10;
            uvec4 _e14 = row_buf4_res_res(aim_7.table, 2u, uint(_e12));
            int _e17 = e_10;
            uint _e28 = distance_(aim_7.width, aim_7.unit, (aim_7.from_goal ? _e14.x : _e14.y), aim_7.goal);
            uint _e30 = sum(_e28, _e14.z);
            b_scratch[(aim_7.at + uint(_e17))] = _e30;
            int _e32 = e_10;
            b_scratch[(marks + uint(_e32))] = 0u;
        }
    }
    int turn_end27_ = int(aim_7.count);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e142 = turn_3;
            turn_3 = (_e142 + 1);
        }
        loop_init_2 = false;
        int _e44 = turn_3;
        if ((_e44 < turn_end27_)) {
        } else {
            break;
        }
        {
            best_8 = aim_7.count;
            uint _e48 = links_none();
            least_3 = _e48;
            int e_end28_ = int(aim_7.count);
            e_11 = 0;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e76 = e_11;
                    e_11 = (_e76 + 1);
                }
                loop_init_3 = false;
                int _e54 = e_11;
                if ((_e54 < e_end28_)) {
                } else {
                    break;
                }
                {
                    int _e57 = e_11;
                    uint _e61 = b_scratch[(marks + uint(_e57))];
                    if ((_e61 != 0u)) {
                        continue;
                    }
                    int _e66 = e_11;
                    uint weight = b_scratch[(aim_7.at + uint(_e66))];
                    uint _e71 = least_3;
                    if ((weight < _e71)) {
                        least_3 = weight;
                        int _e73 = e_11;
                        best_8 = uint(_e73);
                    }
                }
            }
            uint _e78 = best_8;
            if ((_e78 == aim_7.count)) {
                break;
            }
            uint _e82 = best_8;
            b_scratch[(marks + _e82)] = 1u;
            uint _e88 = best_8;
            uvec4 _e89 = row_buf4_res_res(aim_7.table, 2u, _e88);
            int f_end29_ = int(aim_7.count);
            f_3 = 0;
            bool loop_init_4 = true;
            while(true) {
                if (!loop_init_4) {
                    int _e139 = f_3;
                    f_3 = (_e139 + 1);
                }
                loop_init_4 = false;
                int _e94 = f_3;
                if ((_e94 < f_end29_)) {
                } else {
                    break;
                }
                {
                    int _e97 = f_3;
                    uint _e101 = b_scratch[(marks + uint(_e97))];
                    if ((_e101 != 0u)) {
                        continue;
                    }
                    int _e106 = f_3;
                    uvec4 _e108 = row_buf4_res_res(aim_7.table, 2u, uint(_e106));
                    uint _e119 = distance_(aim_7.width, aim_7.unit, (aim_7.from_goal ? _e108.x : _e108.y), (aim_7.from_goal ? _e89.y : _e89.x));
                    uint _e121 = sum(_e108.z, _e119);
                    uint _e122 = least_3;
                    uint _e123 = sum(_e121, _e122);
                    int _e126 = f_3;
                    uint _e130 = b_scratch[(aim_7.at + uint(_e126))];
                    if ((_e123 < _e130)) {
                        int _e134 = f_3;
                        b_scratch[(aim_7.at + uint(_e134))] = _e123;
                    }
                }
            }
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool closed_buf12_res(uint count_7, uint start_7, uint goal_9) {
    bool local_19 = false;
    if (((start_7 >= count_7) || (goal_9 >= count_7))) {
        return true;
    }
    uint _e9 = b_cost[start_7];
    if (!((_e9 == 0u))) {
        uint _e17 = b_cost[goal_9];
        local_19 = (_e17 == 0u);
    } else {
        local_19 = true;
    }
    bool _e21 = local_19;
    return _e21;
}

)"),
NEMI_COMPUTE_GLSL((R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    uint edges_3 = 0u;
    int c_3 = 0;
    uint n0_ = 0u;
    uint n1_ = 0u;
    uint state_3 = 0u;
    uint settled_3 = 0u;
    uint best = 0u;
    uint meet = 0u;
    bool stopped = false;
    int side = 0;
    uint n_3 = 0u;
    bool local_5 = false;
    bool local_6 = false;
    uint n_4 = 0u;
    int k_2 = 0;
    int j_3 = 0;
    bool local_7 = false;
    bool local_8 = false;
    bool local_9 = false;
    uint tail = 0u;
    uint c_4 = 0u;
    uint k_3 = 0u;
    Params params_6 = b_params;
    uint i = id_3.x;
    if ((i >= params_6.info.z)) {
        return;
    }
    uint width_16 = params_6.info.x;
    uint count_9 = params_6.info.w;
    uvec4 query = b_queries[i];
    uint start_8 = query.x;
    uint goal_10 = query.y;
    uint at_4 = (i * params_6.caps.z);
    bool _e19 = closed_buf12_res(count_9, start_8, goal_10);
    if (_e19) {
        uint _e22 = none();
        b_results[i] = uvec4(_e22, 0u, 0u, 0u);
        return;
    }
    if ((start_8 == goal_10)) {
        b_path[at_4] = start_8;
        b_results[i] = uvec4(0u, 0u, 1u, 1u);
        return;
    }
    uint all_ = (i * params_6.caps.x);
    uint room_8 = params_6.caps.y;
    uint base_27 = ((2u * i) * room_8);
    uint table_8 = params_6.extra.z;
    if ((params_6.extra.w != 0u)) {
        uint _e55 = b_cost[table_8];
        edges_3 = _e55;
    }
    int c_end30_ = int((3u * count_9));
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e85 = c_3;
            c_3 = (_e85 + 1);
        }
        loop_init_5 = false;
        int _e61 = c_3;
        if ((_e61 < c_end30_)) {
        } else {
            break;
        }
        {
            uint _e63 = none();
            int _e65 = c_3;
            uint fill = ((uint(_e65) >= (2u * count_9)) ? 0u : _e63);
            int _e72 = c_3;
            b_scratch[(all_ + uint(_e72))] = fill;
            int _e80 = c_3;
            b_scratch[((all_ + (3u * count_9)) + uint(_e80))] = fill;
        }
    }
    b_scratch[(all_ + start_8)] = 0u;
    b_scratch[((all_ + (3u * count_9)) + goal_10)] = 0u;
    uint weights = (all_ + (6u * count_9));
    uint _e103 = edges_3;
    S1_Aim there = S1_Aim(goal_10, false, width_16, 1u, table_8, _e103, weights);
    uint _e107 = edges_3;
    uint _e109 = edges_3;
    S1_Aim back = S1_Aim(start_8, true, width_16, 1u, table_8, _e107, (weights + (2u * _e109)));
    weigh_buf11_res(there);
    weigh_buf11_res(back);
    uint _e113 = guess_buf5_res_res(there, start_8);
    uint _e114 = guess_buf5_res_res(back, goal_10);
    uint _e118 = offer_buf2_res_res(base_27, room_8, 0u, uvec4(_e113, _e113, start_8, 0u));
    n0_ = _e118;
    uint _e124 = offer_buf2_res_res((base_27 + room_8), room_8, 0u, uvec4(_e114, _e114, goal_10, 0u));
    n1_ = _e124;
    uint _e130 = none();
    best = _e130;
    uint _e132 = none();
    meet = _e132;
    while(true) {
        if (true) {
        } else {
            break;
        }
        {
            side = 0;
            bool loop_init_6 = true;
            while(true) {
                if (!loop_init_6) {
                    int _e199 = side;
                    side = (_e199 + 1);
                }
                loop_init_6 = false;
                int _e140 = side;
                if ((_e140 < 2)) {
                } else {
                    break;
                }
                {
                    int _e142 = side;
                    uint costs = (all_ + ((uint(_e142) * 3u) * count_9));
                    int _e148 = side;
                    uint first_var = (base_27 + (uint(_e148) * room_8));
                    uint _e152 = n0_;
                    uint _e153 = n1_;
                    int _e154 = side;
                    n_3 = ((_e154 == 1) ? _e153 : _e152);
                    while(true) {
                        uint _e159 = n_3;
                        if ((_e159 > 0u)) {
                        } else {
                            break;
                        }
                        {
                            uvec4 top_1 = b_items[first_var];
                            uint _e172 = b_scratch[((costs + (2u * count_9)) + top_1.z)];
                            if ((_e172 == 0u)) {
                                uint _e182 = b_scratch[(costs + top_1.z)];
                                local_5 = (top_1.x == (_e182 + top_1.y));
                            } else {
                                local_5 = false;
                            }
                            bool _e187 = local_5;
                            if (_e187) {
                                break;
                            }
                            uint _e188 = n_3;
                            uvec4 _e189 = pop_buf10_res(first_var, _e188);
                            uint _e190 = n_3;
                            n_3 = (_e190 - 1u);
                        }
                    }
                    int _e193 = side;
                    if ((_e193 == 0)) {
                        uint _e196 = n_3;
                        n0_ = _e196;
                    } else {
                        uint _e197 = n_3;
                        n1_ = _e197;
                    }
                }
            }
            uint _e201 = n0_;
            uint _e204 = n1_;
            if (((_e201 == 0u) || (_e204 == 0u))) {
                break;
            }
            uint _e211 = b_items[base_27].x;
            uint _e212 = best;
            if (!((_e211 >= _e212))) {
                uint _e221 = b_items[(base_27 + room_8)].x;
                uint _e222 = best;
                local_6 = (_e221 >= _e222);
            } else {
                local_6 = true;
            }
            bool _e225 = local_6;
            if (_e225) {
                break;
            }
            uint _e229 = settled_3;
            if (((query.z != 0u) && (_e229 >= query.z))) {
                stopped = true;
                break;
            }
            uint _e236 = n0_;
            uint _e237 = n1_;
            uint side_1 = ((_e236 <= _e237) ? 0u : 1u);
            uint costs_1 = (all_ + ((side_1 * 3u) * count_9));
            uint before_var_4 = (costs_1 + count_9);
            uint marks_1 = (before_var_4 + count_9);
            uint other_1 = (all_ + (((1u - side_1) * 3u) * count_9));
            uint first_var_1 = (base_27 + (side_1 * room_8));
            uint _e260 = edges_3;
            uint _e263 = edges_3;
            S1_Aim aim_8 = S1_Aim(((side_1 == 1u) ? start_8 : goal_10), (side_1 == 1u), width_16, 1u, table_8, _e260, (weights + ((side_1 * 2u) * _e263)));
            uint _e267 = n0_;
            uint _e268 = n1_;
            n_4 = ((side_1 == 1u) ? _e268 : _e267);
            uint _e273 = n_4;
            uvec4 _e274 = pop_buf10_res(first_var_1, _e273);
            uint u_3 = _e274.z;
            uint _e276 = n_4;
            n_4 = (_e276 - 1u);
            b_scratch[(marks_1 + u_3)] = 1u;
            uint _e283 = settled_3;
            settled_3 = (_e283 + 1u);
            uint here = b_scratch[(costs_1 + u_3)];
            k_2 = 0;
            bool loop_init_7 = true;
            while(true) {
                if (!loop_init_7) {
                    int _e349 = k_2;
                    k_2 = (_e349 + 1);
                }
                loop_init_7 = false;
                int _e293 = k_2;
                if ((_e293 < 8)) {
                } else {
                    break;
                }
                {
                    int _e298 = k_2;
                    int _e299 = after_buf9_res(0u, width_16, params_6.info.y, u_3, _e298);
                    if ((_e299 < 0)) {
                        continue;
                    }
                    uint v = uint(_e299);
                    uint _e306 = b_scratch[(marks_1 + v)];
                    if ((_e306 != 0u)) {
                        continue;
                    }
                    int _e309 = k_2;
                    uint _e310 = length_(_e309);
                    uint _e316 = b_cost[((side_1 == 1u) ? u_3 : v)];
                    uint _e318 = sum(here, (_e310 * _e316));
                    uint _e322 = b_scratch[(costs_1 + v)];
                    if ((_e318 >= _e322)) {
                        continue;
                    }
                    b_scratch[(costs_1 + v)] = _e318;
                    b_scratch[(before_var_4 + v)] = u_3;
                    uint _e330 = guess_buf5_res_res(aim_8, v);
                    uint _e331 = n_4;
                    uint _e335 = offer_buf2_res_res(first_var_1, room_8, _e331, uvec4((_e318 + _e330), _e330, v, 0u));
                    uint _e336 = n_4;
                    if ((_e335 == _e336)) {
                        uint _e338 = state_3;
                        state_3 = (_e338 | 2u);
                    }
                    n_4 = _e335;
                    uint _e344 = b_scratch[(other_1 + v)];
                    uint _e345 = sum(_e318, _e344);
                    uint _e346 = best;
                    if ((_e345 < _e346)) {
                        best = _e345;
                        meet = v;
                    }
                }
            }
            uint _e351 = edges_3;
            if ((_e351 != 0u)) {
                uint _e354 = edges_3;
                int j_end33_ = int(_e354);
                uint _e356 = first_buf6_res_res_res(table_8, side_1, u_3);
                j_3 = int(_e356);
                bool loop_init_8 = true;
                while(true) {
                    if (!loop_init_8) {
                        int _e427 = j_3;
                        j_3 = (_e427 + 1);
                    }
                    loop_init_8 = false;
                    int _e359 = j_3;
                    if ((_e359 < j_end33_)) {
                    } else {
                        break;
                    }
                    {
                        int _e361 = j_3;
                        uvec4 _e363 = row_buf4_res_res(table_8, side_1, uint(_e361));
                        if ((_e363.x != u_3)) {
                            break;
                        }
                        uint v_1 = _e363.y;
                        uint _e368 = flag();
                        if (!(((_e363.w & _e368) != 0u))) {
                            uint _e377 = b_cost[v_1];
                            local_7 = (_e377 == 0u);
                        } else {
                            local_7 = true;
                        }
                        bool _e381 = local_7;
                        if (!(_e381)) {
                            uint _e388 = b_scratch[(marks_1 + v_1)];
                            local_8 = (_e388 != 0u);
                        } else {
                            local_8 = true;
                        }
                        bool _e392 = local_8;
                        if (_e392) {
                            continue;
                        }
                        uint _e394 = sum(here, _e363.z);
                        uint _e398 = b_scratch[(costs_1 + v_1)];
                        if ((_e394 >= _e398)) {
                            continue;
                        }
                        b_scratch[(costs_1 + v_1)] = _e394;
                        uint _e406 = flag();
                        b_scratch[(before_var_4 + v_1)] = (u_3 | _e406);
                        uint _e408 = guess_buf5_res_res(aim_8, v_1);
                        uint _e409 = n_4;
                        uint _e413 = offer_buf2_res_res(first_var_1, room_8, _e409, uvec4((_e394 + _e408), _e408, v_1, 0u));
                        uint _e414 = n_4;
                        if ((_e413 == _e414)) {
                            uint _e416 = state_3;
                            state_3 = (_e416 | 2u);
                        }
                        n_4 = _e413;
                        uint _e422 = b_scratch[(other_1 + v_1)];
                        uint _e423 = sum(_e394, _e422);
)"
R"(                        uint _e424 = best;
                        if ((_e423 < _e424)) {
                            best = _e423;
                            meet = v_1;
                        }
                    }
                }
            }
            if ((side_1 == 0u)) {
                uint _e431 = n_4;
                n0_ = _e431;
            } else {
                uint _e432 = n_4;
                n1_ = _e432;
            }
        }
    }
    bool _e433 = stopped;
    if (!(_e433)) {
        uint _e437 = best;
        uint _e438 = none();
        local_9 = (_e437 == _e438);
    } else {
        local_9 = true;
    }
    bool _e441 = local_9;
    if (_e441) {
        uint _e444 = none();
        uint _e445 = settled_3;
        bool _e447 = stopped;
        uint _e450 = state_3;
        b_results[i] = uvec4(_e444, (_e447 ? 0u : _e445), 0u, _e450);
        return;
    }
    uint after_var = (all_ + (4u * count_9));
    uint _e457 = meet;
    c_4 = _e457;
    while(true) {
        uint _e459 = c_4;
        if ((_e459 != goal_10)) {
        } else {
            break;
        }
        {
            uint _e461 = tail;
            tail = (_e461 + 1u);
            uint _e465 = c_4;
            uint _e468 = b_scratch[(after_var + _e465)];
            uint _e469 = parent(_e468);
            c_4 = _e469;
        }
    }
    uint _e471 = meet;
    uint _e474 = tail;
    uint _e479 = trace_buf0_res_res_res((all_ + count_9), start_8, _e471, at_4, (params_6.caps.z - min(_e474, params_6.caps.z)));
    uint _e480 = tail;
    uint cells = (_e479 + _e480);
    if ((cells <= params_6.caps.z)) {
        uint _e486 = tail;
        k_3 = ((at_4 + cells) - _e486);
        uint _e489 = meet;
        c_4 = _e489;
        while(true) {
            uint _e490 = c_4;
            if ((_e490 != goal_10)) {
            } else {
                break;
            }
            {
                uint _e493 = c_4;
                uint p_2 = b_scratch[(after_var + _e493)];
                uint _e497 = parent(p_2);
                c_4 = _e497;
                uint _e499 = k_3;
                uint _e501 = c_4;
                uint _e502 = flag();
                b_path[_e499] = (_e501 | (p_2 & _e502));
                uint _e505 = k_3;
                k_3 = (_e505 + 1u);
            }
        }
    }
    uint _e510 = best;
    uint _e511 = settled_3;
    uint _e512 = state_3;
    b_results[i] = uvec4(_e510, _e511, cells, ((_e512 | 1u) | ((cells > params_6.caps.z) ? 4u : 0u)));
    return;
}

)")),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    uvec4 caps;
    uvec4 extra;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_cost[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_cells[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uvec4 b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { uint b_path[]; };

)"),
NEMI_COMPUTE_GLSL(R"(bool grid_steps_free_buf0_(uint base_24, uint width_13, uint height_12, int x_14, int y_14) {
    if (((((x_14 < 0) || (y_14 < 0)) || (x_14 >= int(width_13))) || (y_14 >= int(height_12)))) {
        return false;
    }
    uint _e24 = b_cost[((base_24 + (uint(y_14) * width_13)) + uint(x_14))];
    return (_e24 != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool may_step_buf1_(uint base_25, uint width_14, uint height_13, int x_15, int y_15, int nx_5, int ny_5) {
    bool local_20 = false;
    bool _e7 = grid_steps_free_buf0_(base_25, width_14, height_13, nx_5, ny_5);
    if (!(_e7)) {
        return false;
    }
    if (((x_15 == nx_5) || (y_15 == ny_5))) {
        return true;
    }
    bool _e14 = grid_steps_free_buf0_(base_25, width_14, height_13, nx_5, y_15);
    if (_e14) {
        bool _e17 = grid_steps_free_buf0_(base_25, width_14, height_13, x_15, ny_5);
        local_20 = _e17;
    } else {
        local_20 = false;
    }
    bool _e19 = local_20;
    return _e19;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool sees_buf2_(uint base_26, uint width_15, uint height_14, uint a_5, uint b_4) {
    int x_16 = 0;
    int y_16 = 0;
    int error_1 = 0;
    int nx_6 = 0;
    int ny_6 = 0;
    x_16 = int((a_5 - width_15 * (a_5 / width_15)));
    y_16 = int((a_5 / width_15));
    int tx = int((b_4 - width_15 * (b_4 / width_15)));
    int ty = int((b_4 / width_15));
    int _e15 = x_16;
    int dx_7 = abs((tx - _e15));
    int _e18 = y_16;
    int dy_7 = abs((ty - _e18));
    int _e21 = x_16;
    int sx = ((_e21 < tx) ? 1 : -1);
    int _e26 = y_16;
    int sy = ((_e26 < ty) ? 1 : -1);
    int _e31 = x_16;
    int _e32 = y_16;
    bool _e33 = grid_steps_free_buf0_(base_26, width_15, height_14, _e31, _e32);
    if (!(_e33)) {
        return false;
    }
    error_1 = (dx_7 - dy_7);
    while(true) {
        int _e38 = x_16;
        int _e40 = y_16;
        if (((_e38 != tx) || (_e40 != ty))) {
        } else {
            break;
        }
        {
            int _e43 = error_1;
            int twice = (2 * _e43);
            int _e46 = x_16;
            nx_6 = _e46;
            int _e48 = y_16;
            ny_6 = _e48;
            if ((twice > -(dy_7))) {
                int _e52 = error_1;
                error_1 = (_e52 - dy_7);
                int _e54 = nx_6;
                nx_6 = (_e54 + sx);
            }
            if ((twice < dx_7)) {
                int _e57 = error_1;
                error_1 = (_e57 + dx_7);
                int _e59 = ny_6;
                ny_6 = (_e59 + sy);
            }
            int _e61 = x_16;
            int _e62 = y_16;
            int _e63 = nx_6;
            int _e64 = ny_6;
            bool _e65 = may_step_buf1_(base_26, width_15, height_14, _e61, _e62, _e63, _e64);
            if (!(_e65)) {
                return false;
            }
            int _e68 = nx_6;
            x_16 = _e68;
            int _e69 = ny_6;
            y_16 = _e69;
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    uint n_5 = 1u;
    uint state_4 = 1u;
    uint a = 0u;
    uint j_4 = 0u;
    Params params_6 = b_params;
    uint i = id_4.x;
    if ((i >= params_6.info.z)) {
        return;
    }
    uvec4 query = b_queries[i];
    uint base_27 = query.x;
    uint count_8 = query.y;
    uint at_4 = (i * params_6.caps.z);
    if ((count_8 == 0u)) {
        b_results[i] = uvec4(0u, 0u, 0u, 0u);
        return;
    }
    uint _e28 = b_cells[base_27];
    b_path[at_4] = _e28;
    while(true) {
        uint _e35 = a;
        if (((_e35 + 1u) < count_8)) {
        } else {
            break;
        }
        {
            uint _e39 = a;
            uint _e47 = a;
            j_4 = ((query.z >= ((count_8 - 1u) - _e47)) ? (count_8 - 1u) : (_e39 + query.z));
            while(true) {
                uint _e52 = j_4;
                uint _e53 = a;
                if ((_e52 > (_e53 + 1u))) {
                } else {
                    break;
                }
                {
                    uint _e63 = a;
                    uint _e66 = b_cells[(base_27 + _e63)];
                    uint _e68 = j_4;
                    uint _e71 = b_cells[(base_27 + _e68)];
                    bool _e72 = sees_buf2_(0u, params_6.info.x, params_6.info.y, _e66, _e71);
                    if (_e72) {
                        break;
                    }
                    uint _e73 = j_4;
                    j_4 = (_e73 - 1u);
                }
            }
            uint _e76 = n_5;
            if ((_e76 < params_6.caps.z)) {
                uint _e81 = n_5;
                uint _e85 = j_4;
                uint _e88 = b_cells[(base_27 + _e85)];
                b_path[(at_4 + _e81)] = _e88;
            } else {
                uint _e89 = state_4;
                state_4 = (_e89 | 4u);
            }
            uint _e92 = n_5;
            n_5 = (_e92 + 1u);
            uint _e95 = j_4;
            a = _e95;
        }
    }
    uint _e100 = n_5;
    uint _e101 = state_4;
    b_results[i] = uvec4(0u, 0u, _e100, _e101);
    return;
}

)")};

inline Kernel aStar() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31}), 6};
}

inline Kernel anyAngle() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 11, 12, 9, 13, 27, 28, 29, 30, 31, 19, 20, 21, 32, 33, 34, 35, 36, 37}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46}), 6};
}

inline Kernel leap() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 11, 12, 9, 38, 13, 27, 28, 29, 30, 31, 19, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66}), 6};
}

inline Kernel bothEnds() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 27, 28, 29, 30, 31, 19, 20, 21, 22, 23, 51, 25, 52}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80}), 6};
}

inline Kernel pull() {
    return {joined(kMetal, {0, 2, 53, 54, 55, 56}),
            joined(kGlsl, {0, 81, 2, 82, 83, 84, 7, 85, 86, 87, 88}), 5};
}

} // namespace nemi::compute::grid_paths
