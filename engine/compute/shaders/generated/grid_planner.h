// Made by tools/fledge/shaders.py from grid_planner.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::grid_planner {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 caps;
    uint4 extra;
};

)"),
NEMI_MSL_SOURCE(R"(struct Planner {
    uint at;
    uint costs;
    uint news;
    uint first;
    uint second;
    uint waits;
    uint ties;
    uint grid;
    uint items;
    uint room;
    uint width;
    uint height;
    uint count;
};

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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Planner planner(Params params, uint i) {
    uint count = params.info.w;
    uint at = i * params.caps.x;
    return Planner{at, at + 8u, (at + 8u) + count, (at + 8u) + (2u * count), (at + 8u) + (3u * count), (at + 8u) + (4u * count), (at + 8u) + (5u * count), i * count, i * params.caps.y, params.caps.y, params.info.x, params.info.y, count};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint none() {
    return uint(4294967295u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint flag() {
    return uint(2147483648u);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void full_buf0(device uint* scratch, Planner p) {
    scratch[p.at + 7u] = scratch[p.at + 7u] | 2u;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Aim aim_buf3(device uint* cost, device uint* scratch, Planner p) {
    uint table = scratch[p.ties];
    uint count = scratch[p.ties + 1u];
    uint rows = uint(0);
    if (count != 0u) {
        rows = cost[table];
    }
    return S1_Aim{scratch[p.at + 1u], scratch[p.at + 3u] == 0u, p.width, uint(1), table, rows, (p.ties + 2u) + count};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 load_buf4(device uint* words, uint k) {
    return uint4(words[k], words[k + 1u], words[k + 2u], words[k + 3u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 row_buf5(device uint* words, uint table, uint list, uint j) {
    return load_buf4(words, (table + 1u) + (4u * ((list * words[table]) + j)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint guess_buf6(device uint* cost, device uint* weights, S1_Aim aim_var, uint cell) {
    uint best = distance_(aim_var.width, aim_var.unit, cell, aim_var.goal);
    for (int e = 0, e_end1 = int(aim_var.count); e < e_end1; e++) {
        uint4 link = row_buf5(cost, aim_var.table, uint(2), uint(e));
        uint near = distance_(aim_var.width, aim_var.unit, cell, select(link.x, link.y, aim_var.from_goal));
        best = min(best, sum(near, weights[aim_var.at + uint(e)]));
    }
    return best;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint2 key_buf7(device uint* cost, device uint* scratch, Planner p, uint cell) {
    uint least = min(scratch[p.costs + cell], scratch[p.news + cell]);
    if (least == none()) {
        return uint2(none(), none());
    }
    uint h = guess_buf6(cost, scratch, aim_buf3(cost, scratch, p), cell);
    return uint2(sum(sum(least, h), scratch[p.at + 2u]), least);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void wait_buf8(device uint* cost, device uint* scratch, device uint4* items, Planner p, uint cell) {
    uint2 k = key_buf7(cost, scratch, p, cell);
    scratch[p.first + cell] = k.x;
    scratch[p.second + cell] = k.y;
    scratch[p.waits + cell] = uint(1);
    uint n = scratch[p.at + 4u];
    uint m = offer_buf2(items, p.items, p.room, n, uint4(k.x, k.y, cell, 0u));
    scratch[p.at + 4u] = m;
    if (m == n) {
        full_buf0(scratch, p);
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void weigh_buf9(device uint* cost, device uint* weights, S1_Aim aim_var) {
    uint marks = aim_var.at + aim_var.count;
    for (int e = 0, e_end2 = int(aim_var.count); e < e_end2; e++) {
        uint4 link = row_buf5(cost, aim_var.table, uint(2), uint(e));
        weights[aim_var.at + uint(e)] = sum(distance_(aim_var.width, aim_var.unit, select(link.y, link.x, aim_var.from_goal), aim_var.goal), link.z);
        weights[marks + uint(e)] = uint(0);
    }
    for (int turn = 0, turn_end3 = int(aim_var.count); turn < turn_end3; turn++) {
        uint best = aim_var.count;
        uint least = links_none();
        for (int e = 0, e_end4 = int(aim_var.count); e < e_end4; e++) {
            if (weights[marks + uint(e)] != 0u) {
                continue;
            }
            uint weight = weights[aim_var.at + uint(e)];
            if (weight < least) {
                least = weight;
                best = uint(e);
            }
        }
        if (best == aim_var.count) {
            break;
        }
        weights[marks + best] = uint(1);
        uint4 done = row_buf5(cost, aim_var.table, uint(2), best);
        for (int f = 0, f_end5 = int(aim_var.count); f < f_end5; f++) {
            if (weights[marks + uint(f)] != 0u) {
                continue;
            }
            uint4 link = row_buf5(cost, aim_var.table, uint(2), uint(f));
            uint between = distance_(aim_var.width, aim_var.unit, select(link.y, link.x, aim_var.from_goal), select(done.x, done.y, aim_var.from_goal));
            uint sum_var = sum(sum(link.z, between), least);
            if (sum_var < weights[aim_var.at + uint(f)]) {
                weights[aim_var.at + uint(f)] = sum_var;
            }
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* base [[buffer(0)]], const device uint4* planners [[buffer(1)]], device uint* cost [[buffer(2)]], device uint* scratch [[buffer(3)]], device uint4* items [[buffer(4)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.z) {
        return;
    }
    Planner p = planner(params, i);
    uint4 ends = planners[i];
    for (int c = 0, c_end6 = int(p.count); c < c_end6; c++) {
        cost[p.grid + uint(c)] = base[c];
        scratch[p.costs + uint(c)] = none();
        scratch[p.news + uint(c)] = none();
        scratch[p.first + uint(c)] = uint(0);
        scratch[p.second + uint(c)] = uint(0);
        scratch[p.waits + uint(c)] = uint(0);
    }
    bool forward = ends.z != 0u;
    uint root_var = select(ends.y, ends.x, forward);
    scratch[p.at] = root_var;
    scratch[p.at + 1u] = select(ends.x, ends.y, forward);
    scratch[p.at + 2u] = uint(0);
    scratch[p.at + 3u] = select(uint(0), uint(1), forward);
    for (int k = 4, k_end7 = 8; k < k_end7; k++) {
        scratch[p.at + uint(k)] = uint(0);
    }
    uint table = params.extra.z;
    scratch[p.ties] = table;
    scratch[p.ties + 1u] = params.extra.w;
    if (params.extra.w != 0u) {
        for (int j = 0, j_end8 = int(cost[table]); j < j_end8; j++) {
            uint4 link = row_buf5(cost, table, uint(0), uint(j));
            uint number = row_buf5(cost, table, uint(2), link.w & 2147483647u).w;
            scratch[(p.ties + 2u) + number] = select(uint(1), uint(0), (link.w & flag()) != 0u);
        }
        weigh_buf9(cost, scratch, aim_buf3(cost, scratch, p));
    }
    if (cost[p.grid + root_var] != 0u) {
        scratch[p.news + root_var] = uint(0);
        wait_buf8(cost, scratch, items, p, root_var);
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct Best {
    uint cost;
    uint cell;
    uint flag;
};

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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void full_buf0(device atomic_uint* scratch, Planner p) {
    atomic_store_explicit(&scratch[p.at + 7u], atomic_load_explicit(&scratch[p.at + 7u], memory_order_relaxed) | 2u, memory_order_relaxed);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Aim aim_buf3(device uint* cost, device atomic_uint* scratch, Planner p) {
    uint table = atomic_load_explicit(&scratch[p.ties], memory_order_relaxed);
    uint count = atomic_load_explicit(&scratch[p.ties + 1u], memory_order_relaxed);
    uint rows = uint(0);
    if (count != 0u) {
        rows = cost[table];
    }
    return S1_Aim{atomic_load_explicit(&scratch[p.at + 1u], memory_order_relaxed), atomic_load_explicit(&scratch[p.at + 3u], memory_order_relaxed) == 0u, p.width, uint(1), table, rows, (p.ties + 2u) + count};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint guess_buf6(device uint* cost, device atomic_uint* weights, S1_Aim aim_var, uint cell) {
    uint best_var = distance_(aim_var.width, aim_var.unit, cell, aim_var.goal);
    for (int e = 0, e_end1 = int(aim_var.count); e < e_end1; e++) {
        uint4 link = row_buf5(cost, aim_var.table, uint(2), uint(e));
        uint near = distance_(aim_var.width, aim_var.unit, cell, select(link.x, link.y, aim_var.from_goal));
        best_var = min(best_var, sum(near, atomic_load_explicit(&weights[aim_var.at + uint(e)], memory_order_relaxed)));
    }
    return best_var;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint2 key_buf7(device uint* cost, device atomic_uint* scratch, Planner p, uint cell) {
    uint least = min(atomic_load_explicit(&scratch[p.costs + cell], memory_order_relaxed), atomic_load_explicit(&scratch[p.news + cell], memory_order_relaxed));
    if (least == none()) {
        return uint2(none(), none());
    }
    uint h = guess_buf6(cost, scratch, aim_buf3(cost, scratch, p), cell);
    return uint2(sum(sum(least, h), atomic_load_explicit(&scratch[p.at + 2u], memory_order_relaxed)), least);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void wait_buf8(device uint* cost, device atomic_uint* scratch, device uint4* items, Planner p, uint cell) {
    uint2 k = key_buf7(cost, scratch, p, cell);
    atomic_store_explicit(&scratch[p.first + cell], k.x, memory_order_relaxed);
    atomic_store_explicit(&scratch[p.second + cell], k.y, memory_order_relaxed);
    atomic_store_explicit(&scratch[p.waits + cell], uint(1), memory_order_relaxed);
    uint n = atomic_load_explicit(&scratch[p.at + 4u], memory_order_relaxed);
    uint m = offer_buf2(items, p.items, p.room, n, uint4(k.x, k.y, cell, 0u));
    atomic_store_explicit(&scratch[p.at + 4u], m, memory_order_relaxed);
    if (m == n) {
        full_buf0(scratch, p);
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool link_is_on_buf9(device uint* cost, device atomic_uint* scratch, Planner p, uint row_var) {
    return atomic_load_explicit(&scratch[(p.ties + 2u) + row_buf5(cost, atomic_load_explicit(&scratch[p.ties], memory_order_relaxed), uint(2), row_var & 2147483647u).w], memory_order_relaxed) != 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint first_buf10(device uint* words, uint table, uint list, uint key_var) {
    uint count = words[table];
    uint low = uint(0);
    uint high = count;
    while (low < high) {
        uint m = (low + high) / 2u;
        if (words[(table + 1u) + (4u * ((list * count) + m))] < key_var) {
            low = m + 1u;
        } else {
            high = m;
        }
    }
    return low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool free_buf11(device uint* cost, uint base, uint width, uint height, int x, int y) {
    if ((((x < 0) || (y < 0)) || (x >= int(width))) || (y >= int(height))) {
        return false;
    }
    return cost[(base + (uint(y) * width)) + uint(x)] != 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool may_step_buf12(device uint* cost, uint base, uint width, uint height, int x, int y, int nx, int ny) {
    if (!free_buf11(cost, base, width, height, nx, ny)) {
        return false;
    }
    if ((x == nx) || (y == ny)) {
        return true;
    }
    return free_buf11(cost, base, width, height, nx, y) && free_buf11(cost, base, width, height, x, ny);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int after_buf13(device uint* cost, uint base, uint width, uint height, uint u, int k) {
    int2 d = way(k);
    int x = int(u % width);
    int y = int(u / width);
    if (!may_step_buf12(cost, base, width, height, x, y, x + d.x, y + d.y)) {
        return -1;
    }
    return (y + d.y) * int(width) + x + d.x;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Best best_buf14(device uint* cost, device atomic_uint* scratch, Planner p, uint cell) {
    uint least = none();
    uint from = none();
    uint flag_var = uint(0);
    if (cost[p.grid + cell] == 0u) {
        return Best{least, from, flag_var};
    }
    bool forward = atomic_load_explicit(&scratch[p.at + 3u], memory_order_relaxed) != 0u;
    for (int k = 0, k_end2 = 8; k < k_end2; k++) {
        int n = after_buf13(cost, p.grid, p.width, p.height, cell, k);
        if (n < 0) {
            continue;
        }
        uint entered = select(uint(n), cell, forward);
        uint sum_var = sum(atomic_load_explicit(&scratch[p.costs + uint(n)], memory_order_relaxed), length_(k) * cost[p.grid + entered]);
        if (sum_var < least) {
            least = sum_var;
            from = uint(n);
        }
    }
    if (atomic_load_explicit(&scratch[p.ties + 1u], memory_order_relaxed) != 0u) {
        uint table = atomic_load_explicit(&scratch[p.ties], memory_order_relaxed);
        uint list = select(uint(0), uint(1), forward);
        for (int j = int(first_buf10(cost, table, list, cell)), j_end3 = int(cost[table]); j < j_end3; j++) {
            uint4 link = row_buf5(cost, table, list, uint(j));
            if (link.x != cell) {
                break;
            }
            if (cost[p.grid + link.y] == 0u) {
                continue;
            }
            if (!link_is_on_buf9(cost, scratch, p, link.w)) {
                continue;
            }
            uint sum_var = sum(atomic_load_explicit(&scratch[p.costs + link.y], memory_order_relaxed), link.z);
            if (sum_var < least) {
                least = sum_var;
                from = link.y;
                flag_var = flag();
            }
        }
    }
    return Best{least, from, flag_var};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void update_buf15(device uint* cost, device atomic_uint* scratch, device uint4* items, Planner p, uint cell) {
    atomic_store_explicit(&scratch[p.at + 6u], atomic_load_explicit(&scratch[p.at + 6u], memory_order_relaxed) + 1u, memory_order_relaxed);
    if (cell != atomic_load_explicit(&scratch[p.at], memory_order_relaxed)) {
        atomic_store_explicit(&scratch[p.news + cell], best_buf14(cost, scratch, p, cell).cost, memory_order_relaxed);
    }
    if (atomic_load_explicit(&scratch[p.costs + cell], memory_order_relaxed) != atomic_load_explicit(&scratch[p.news + cell], memory_order_relaxed)) {
        wait_buf8(cost, scratch, items, p, cell);
    } else {
        atomic_store_explicit(&scratch[p.waits + cell], uint(0), memory_order_relaxed);
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void update_linked_buf16(device uint* cost, device atomic_uint* scratch, device uint4* items, Planner p, uint cell, uint list) {
    if (atomic_load_explicit(&scratch[p.ties + 1u], memory_order_relaxed) == 0u) {
        return;
    }
    uint table = atomic_load_explicit(&scratch[p.ties], memory_order_relaxed);
    for (int j = int(first_buf10(cost, table, list, cell)), j_end4 = int(cost[table]); j < j_end4; j++) {
        uint4 link = row_buf5(cost, table, list, uint(j));
        if (link.x != cell) {
            break;
        }
        update_buf15(cost, scratch, items, p, link.y);
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void update_around_buf17(device uint* cost, device atomic_uint* scratch, device uint4* items, Planner p, uint cell) {
    int x = int(cell % p.width);
    int y = int(cell / p.width);
    for (int k = 0, k_end5 = 8; k < k_end5; k++) {
        int2 d = way(k);
        if ((((x + d.x < 0) || (y + d.y < 0)) || (x + d.x >= int(p.width))) || (y + d.y >= int(p.height))) {
            continue;
        }
        update_buf15(cost, scratch, items, p, (uint(y + d.y) * p.width) + uint(x + d.x));
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint2* changes [[buffer(0)]], device uint* cost [[buffer(1)]], device atomic_uint* scratch [[buffer(2)]], device uint4* items [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.z) {
        return;
    }
    Planner p = planner(params, i);
    for (int c = 0, c_end6 = int(params.extra.x); c < c_end6; c++) {
        uint2 now = changes[c];
        if ((now.x & flag()) != 0u) {
            uint link = now.x & 2147483647u;
            uint on = select(uint(0), uint(1), now.y != 0u);
            if (link >= atomic_load_explicit(&scratch[p.ties + 1u], memory_order_relaxed)) {
                continue;
            }
            if ((atomic_fetch_add_explicit(&scratch[int((p.ties + 2u) + link)], uint(0), memory_order_relaxed) + uint(0)) == on) {
                continue;
            }
            atomic_store_explicit(&scratch[(p.ties + 2u) + link], on, memory_order_relaxed);
            uint table = atomic_load_explicit(&scratch[p.ties], memory_order_relaxed);
            for (int e = 0, e_end7 = int(cost[table]); e < e_end7; e++) {
                uint4 ends = row_buf5(cost, table, uint(2), uint(e));
                if (ends.w != link) {
                    continue;
                }
                update_buf15(cost, scratch, items, p, ends.x);
                update_buf15(cost, scratch, items, p, ends.y);
            }
            continue;
        }
        if (now.x >= p.count) {
            continue;
        }
        if (cost[p.grid + now.x] == now.y) {
            continue;
        }
        cost[p.grid + now.x] = now.y;
        if (now.x == atomic_load_explicit(&scratch[p.at], memory_order_relaxed)) {
            atomic_store_explicit(&scratch[p.news + now.x], select(none(), uint(0), now.y != 0u), memory_order_relaxed);
        }
        update_buf15(cost, scratch, items, p, now.x);
        update_around_buf17(cost, scratch, items, p, now.x);
        update_linked_buf16(cost, scratch, items, p, now.x, uint(0));
        update_linked_buf16(cost, scratch, items, p, now.x, uint(1));
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool less(uint2 a, uint2 b) {
    if (a.x != b.x) {
        return a.x < b.x;
    }
    return a.y < b.y;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Aim aim_buf3(const device uint* cost, device uint* scratch, Planner p) {
    uint table = scratch[p.ties];
    uint count = scratch[p.ties + 1u];
    uint rows = uint(0);
    if (count != 0u) {
        rows = cost[table];
    }
    return S1_Aim{scratch[p.at + 1u], scratch[p.at + 3u] == 0u, p.width, uint(1), table, rows, (p.ties + 2u) + count};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 load_buf4(const device uint* words, uint k) {
    return uint4(words[k], words[k + 1u], words[k + 2u], words[k + 3u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 row_buf5(const device uint* words, uint table, uint list, uint j) {
    return load_buf4(words, (table + 1u) + (4u * ((list * words[table]) + j)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint guess_buf6(const device uint* cost, device uint* weights, S1_Aim aim_var, uint cell) {
    uint best_var = distance_(aim_var.width, aim_var.unit, cell, aim_var.goal);
    for (int e = 0, e_end1 = int(aim_var.count); e < e_end1; e++) {
        uint4 link = row_buf5(cost, aim_var.table, uint(2), uint(e));
        uint near = distance_(aim_var.width, aim_var.unit, cell, select(link.x, link.y, aim_var.from_goal));
        best_var = min(best_var, sum(near, weights[aim_var.at + uint(e)]));
    }
    return best_var;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint2 key_buf7(const device uint* cost, device uint* scratch, Planner p, uint cell) {
    uint least = min(scratch[p.costs + cell], scratch[p.news + cell]);
    if (least == none()) {
        return uint2(none(), none());
    }
    uint h = guess_buf6(cost, scratch, aim_buf3(cost, scratch, p), cell);
    return uint2(sum(sum(least, h), scratch[p.at + 2u]), least);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void wait_buf8(const device uint* cost, device uint* scratch, device uint4* items, Planner p, uint cell) {
    uint2 k = key_buf7(cost, scratch, p, cell);
    scratch[p.first + cell] = k.x;
    scratch[p.second + cell] = k.y;
    scratch[p.waits + cell] = uint(1);
    uint n = scratch[p.at + 4u];
    uint m = offer_buf2(items, p.items, p.room, n, uint4(k.x, k.y, cell, 0u));
    scratch[p.at + 4u] = m;
    if (m == n) {
        full_buf0(scratch, p);
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool link_is_on_buf9(const device uint* cost, device uint* scratch, Planner p, uint row_var) {
    return scratch[(p.ties + 2u) + row_buf5(cost, scratch[p.ties], uint(2), row_var & 2147483647u).w] != 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint first_buf10(const device uint* words, uint table, uint list, uint key_var) {
    uint count = words[table];
    uint low = uint(0);
    uint high = count;
    while (low < high) {
        uint m = (low + high) / 2u;
        if (words[(table + 1u) + (4u * ((list * count) + m))] < key_var) {
            low = m + 1u;
        } else {
            high = m;
        }
    }
    return low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool free_buf11(const device uint* cost, uint base, uint width, uint height, int x, int y) {
    if ((((x < 0) || (y < 0)) || (x >= int(width))) || (y >= int(height))) {
        return false;
    }
    return cost[(base + (uint(y) * width)) + uint(x)] != 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool may_step_buf12(const device uint* cost, uint base, uint width, uint height, int x, int y, int nx, int ny) {
    if (!free_buf11(cost, base, width, height, nx, ny)) {
        return false;
    }
    if ((x == nx) || (y == ny)) {
        return true;
    }
    return free_buf11(cost, base, width, height, nx, y) && free_buf11(cost, base, width, height, x, ny);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int after_buf13(const device uint* cost, uint base, uint width, uint height, uint u, int k) {
    int2 d = way(k);
    int x = int(u % width);
    int y = int(u / width);
    if (!may_step_buf12(cost, base, width, height, x, y, x + d.x, y + d.y)) {
        return -1;
    }
    return (y + d.y) * int(width) + x + d.x;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Best best_buf14(const device uint* cost, device uint* scratch, Planner p, uint cell) {
    uint least = none();
    uint from = none();
    uint flag_var = uint(0);
    if (cost[p.grid + cell] == 0u) {
        return Best{least, from, flag_var};
    }
    bool forward = scratch[p.at + 3u] != 0u;
    for (int k = 0, k_end2 = 8; k < k_end2; k++) {
        int n = after_buf13(cost, p.grid, p.width, p.height, cell, k);
        if (n < 0) {
            continue;
        }
        uint entered = select(uint(n), cell, forward);
        uint sum_var = sum(scratch[p.costs + uint(n)], length_(k) * cost[p.grid + entered]);
        if (sum_var < least) {
            least = sum_var;
            from = uint(n);
        }
    }
    if (scratch[p.ties + 1u] != 0u) {
        uint table = scratch[p.ties];
        uint list = select(uint(0), uint(1), forward);
        for (int j = int(first_buf10(cost, table, list, cell)), j_end3 = int(cost[table]); j < j_end3; j++) {
            uint4 link = row_buf5(cost, table, list, uint(j));
            if (link.x != cell) {
                break;
            }
            if (cost[p.grid + link.y] == 0u) {
                continue;
            }
            if (!link_is_on_buf9(cost, scratch, p, link.w)) {
                continue;
            }
            uint sum_var = sum(scratch[p.costs + link.y], link.z);
            if (sum_var < least) {
                least = sum_var;
                from = link.y;
                flag_var = flag();
            }
        }
    }
    return Best{least, from, flag_var};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void update_buf15(const device uint* cost, device uint* scratch, device uint4* items, Planner p, uint cell) {
    scratch[p.at + 6u] = scratch[p.at + 6u] + 1u;
    if (cell != scratch[p.at]) {
        scratch[p.news + cell] = best_buf14(cost, scratch, p, cell).cost;
    }
    if (scratch[p.costs + cell] != scratch[p.news + cell]) {
        wait_buf8(cost, scratch, items, p, cell);
    } else {
        scratch[p.waits + cell] = uint(0);
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void update_linked_buf16(const device uint* cost, device uint* scratch, device uint4* items, Planner p, uint cell, uint list) {
    if (scratch[p.ties + 1u] == 0u) {
        return;
    }
    uint table = scratch[p.ties];
    for (int j = int(first_buf10(cost, table, list, cell)), j_end4 = int(cost[table]); j < j_end4; j++) {
        uint4 link = row_buf5(cost, table, list, uint(j));
        if (link.x != cell) {
            break;
        }
        update_buf15(cost, scratch, items, p, link.y);
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void update_around_buf17(const device uint* cost, device uint* scratch, device uint4* items, Planner p, uint cell) {
    int x = int(cell % p.width);
    int y = int(cell / p.width);
    for (int k = 0, k_end5 = 8; k < k_end5; k++) {
        int2 d = way(k);
        if ((((x + d.x < 0) || (y + d.y < 0)) || (x + d.x >= int(p.width))) || (y + d.y >= int(p.height))) {
            continue;
        }
        update_buf15(cost, scratch, items, p, (uint(y + d.y) * p.width) + uint(x + d.x));
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 pop_buf18(device uint4* heap, uint base, uint n) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_old_buf19(device uint* scratch, Planner p, uint4 item) {
    return ((scratch[p.waits + item.z] == 0u) || (scratch[p.first + item.z] != item.x)) || (scratch[p.second + item.z] != item.y);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* cost [[buffer(0)]], device uint* scratch [[buffer(1)]], device uint4* items [[buffer(2)]], device uint4* results [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.z) {
        return;
    }
    Planner p = planner(params, i);
    uint target = scratch[p.at + 1u];
    uint list = select(uint(1), uint(0), scratch[p.at + 3u] != 0u);
    uint settled = uint(0);
    while (true) {
        uint n = scratch[p.at + 4u];
        while (n > 0u) {
            if (!is_old_buf19(scratch, p, items[p.items])) {
                break;
            }
            pop_buf18(items, p.items, n);
            n = n - 1u;
        }
        scratch[p.at + 4u] = n;
        if (n == 0u) {
            break;
        }
        uint4 top = items[p.items];
        if ((!less(top.xy, key_buf7(cost, scratch, p, target))) && (scratch[p.news + target] == scratch[p.costs + target])) {
            break;
        }
        if ((params.caps.w != 0u) && (settled >= params.caps.w)) {
            break;
        }
        settled = settled + 1u;
        scratch[p.at + 5u] = scratch[p.at + 5u] + 1u;
        pop_buf18(items, p.items, n);
        scratch[p.at + 4u] = n - 1u;
        uint u = top.z;
        if (less(top.xy, key_buf7(cost, scratch, p, u))) {
            wait_buf8(cost, scratch, items, p, u);
            continue;
        }
        if (scratch[p.costs + u] > scratch[p.news + u]) {
            scratch[p.costs + u] = scratch[p.news + u];
            scratch[p.waits + u] = uint(0);
        } else {
            scratch[p.costs + u] = none();
            update_buf15(cost, scratch, items, p, u);
        }
        update_around_buf17(cost, scratch, items, p, u);
        update_linked_buf16(cost, scratch, items, p, u, list);
    }
    uint all_ = scratch[p.costs + target];
    results[i] = uint4(select(none(), all_, all_ == scratch[p.news + target]), settled, 0u, scratch[p.at + 7u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Aim aim_buf0(const device uint* cost, device uint* scratch, Planner p) {
    uint table = scratch[p.ties];
    uint count = scratch[p.ties + 1u];
    uint rows = uint(0);
    if (count != 0u) {
        rows = cost[table];
    }
    return S1_Aim{scratch[p.at + 1u], scratch[p.at + 3u] == 0u, p.width, uint(1), table, rows, (p.ties + 2u) + count};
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void weigh_buf3(const device uint* cost, device uint* weights, S1_Aim aim_var) {
    uint marks = aim_var.at + aim_var.count;
    for (int e = 0, e_end1 = int(aim_var.count); e < e_end1; e++) {
        uint4 link = row_buf2(cost, aim_var.table, uint(2), uint(e));
        weights[aim_var.at + uint(e)] = sum(distance_(aim_var.width, aim_var.unit, select(link.y, link.x, aim_var.from_goal), aim_var.goal), link.z);
        weights[marks + uint(e)] = uint(0);
    }
    for (int turn = 0, turn_end2 = int(aim_var.count); turn < turn_end2; turn++) {
        uint best_var = aim_var.count;
        uint least = links_none();
        for (int e = 0, e_end3 = int(aim_var.count); e < e_end3; e++) {
            if (weights[marks + uint(e)] != 0u) {
                continue;
            }
            uint weight = weights[aim_var.at + uint(e)];
            if (weight < least) {
                least = weight;
                best_var = uint(e);
            }
        }
        if (best_var == aim_var.count) {
            break;
        }
        weights[marks + best_var] = uint(1);
        uint4 done = row_buf2(cost, aim_var.table, uint(2), best_var);
        for (int f = 0, f_end4 = int(aim_var.count); f < f_end4; f++) {
            if (weights[marks + uint(f)] != 0u) {
                continue;
            }
            uint4 link = row_buf2(cost, aim_var.table, uint(2), uint(f));
            uint between = distance_(aim_var.width, aim_var.unit, select(link.y, link.x, aim_var.from_goal), select(done.x, done.y, aim_var.from_goal));
            uint sum_var = sum(sum(link.z, between), least);
            if (sum_var < weights[aim_var.at + uint(f)]) {
                weights[aim_var.at + uint(f)] = sum_var;
            }
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint guess_buf4(const device uint* cost, device uint* weights, S1_Aim aim_var, uint cell) {
    uint best_var = distance_(aim_var.width, aim_var.unit, cell, aim_var.goal);
    for (int e = 0, e_end5 = int(aim_var.count); e < e_end5; e++) {
        uint4 link = row_buf2(cost, aim_var.table, uint(2), uint(e));
        uint near = distance_(aim_var.width, aim_var.unit, cell, select(link.x, link.y, aim_var.from_goal));
        best_var = min(best_var, sum(near, weights[aim_var.at + uint(e)]));
    }
    return best_var;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool link_is_on_buf5(const device uint* cost, device uint* scratch, Planner p, uint row_var) {
    return scratch[(p.ties + 2u) + row_buf2(cost, scratch[p.ties], uint(2), row_var & 2147483647u).w] != 0u;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Best best_buf10(const device uint* cost, device uint* scratch, Planner p, uint cell) {
    uint least = none();
    uint from = none();
    uint flag_var = uint(0);
    if (cost[p.grid + cell] == 0u) {
        return Best{least, from, flag_var};
    }
    bool forward = scratch[p.at + 3u] != 0u;
    for (int k = 0, k_end6 = 8; k < k_end6; k++) {
        int n = after_buf9(cost, p.grid, p.width, p.height, cell, k);
        if (n < 0) {
            continue;
        }
        uint entered = select(uint(n), cell, forward);
        uint sum_var = sum(scratch[p.costs + uint(n)], length_(k) * cost[p.grid + entered]);
        if (sum_var < least) {
            least = sum_var;
            from = uint(n);
        }
    }
    if (scratch[p.ties + 1u] != 0u) {
        uint table = scratch[p.ties];
        uint list = select(uint(0), uint(1), forward);
        for (int j = int(first_buf6(cost, table, list, cell)), j_end7 = int(cost[table]); j < j_end7; j++) {
            uint4 link = row_buf2(cost, table, list, uint(j));
            if (link.x != cell) {
                break;
            }
            if (cost[p.grid + link.y] == 0u) {
                continue;
            }
            if (!link_is_on_buf5(cost, scratch, p, link.w)) {
                continue;
            }
            uint sum_var = sum(scratch[p.costs + link.y], link.z);
            if (sum_var < least) {
                least = sum_var;
                from = link.y;
                flag_var = flag();
            }
        }
    }
    return Best{least, from, flag_var};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* cost [[buffer(0)]], device uint* scratch [[buffer(1)]], device uint4* results [[buffer(2)]], device uint* path [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.z) {
        return;
    }
    Planner p = planner(params, i);
    uint at = i * params.caps.z;
    uint room = params.caps.z;
    uint target = scratch[p.at + 1u];
    uint root_var = scratch[p.at];
    bool forward = scratch[p.at + 3u] != 0u;
    uint all_ = scratch[p.costs + target];
    if ((all_ == none()) || (all_ != scratch[p.news + target])) {
        results[i] = uint4(all_, 0u, 0u, 0u);
        return;
    }
    uint n = uint(1);
    uint state = uint(1);
    uint cell = target;
    path[at] = cell;
    while ((cell != root_var) && (n <= p.count)) {
        Best next = best_buf10(cost, scratch, p, cell);
        if (next.cell == none()) {
            n = uint(0);
            state = state & 4u;
            break;
        }
        if (forward && ((n - 1u) < room)) {
            path[(at + n) - 1u] = path[(at + n) - 1u] | next.flag;
        }
        cell = next.cell;
        if (n < room) {
            path[at + n] = cell | select(next.flag, uint(0), forward);
        } else {
            state = state | 4u;
        }
        n = n + 1u;
    }
    if (forward && (n <= room)) {
        for (int a = 0, a_end8 = int(n / 2u); a < a_end8; a++) {
            uint b = ((at + n) - 1u) - uint(a);
            uint swapped = path[at + uint(a)];
            path[at + uint(a)] = path[b];
            path[b] = swapped;
        }
    }
    if ((((!forward) && (params.extra.y != 0u)) && (n > 2u)) && (n <= room)) {
        uint start = path[at + min(n - 1u, 1u + (((params.extra.y - 1u) + i) % 4u))] & 2147483647u;
        scratch[p.at + 2u] = sum(scratch[p.at + 2u], guess_buf4(cost, scratch, aim_buf0(cost, scratch, p), start));
        scratch[p.at + 1u] = start;
        if (scratch[p.ties + 1u] != 0u) {
            weigh_buf3(cost, scratch, aim_buf0(cost, scratch, p));
        }
    }
    results[i] = uint4(all_, 0u, n, state);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    uvec4 caps;
    uvec4 extra;
};
struct Planner {
    uint at;
    uint costs;
    uint news;
    uint first;
    uint second;
    uint waits;
    uint ties;
    uint grid;
    uint items;
    uint room;
    uint width;
    uint height;
    uint count;
};
struct S1_Aim {
    uint goal;
    bool from_goal;
    uint width;
    uint unit;
    uint table;
    uint count;
    uint at;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_base[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec4 b_planners[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_cost[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_scratch[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { uvec4 b_items[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(Planner planner(Params params, uint i) {
    uint count = params.info.w;
    uint at = (i * params.caps.x);
    return Planner(at, (at + 8u), ((at + 8u) + count), ((at + 8u) + (2u * count)), ((at + 8u) + (3u * count)), ((at + 8u) + (4u * count)), ((at + 8u) + (5u * count)), (i * count), (i * params.caps.y), params.caps.y, params.info.x, params.info.y, count);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint none() {
    return 4294967295u;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint flag() {
    return 2147483648u;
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
NEMI_COMPUTE_GLSL(R"(uint root(uint n_2) {
    uint left = 0u;
    uint r = 0u;
    uint bit = 1073741824u;
    left = n_2;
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
    int dx = abs((int((a_2 - width * (a_2 / width))) - int((b_1 - width * (b_1 / width)))));
    int dy = abs((int((a_2 / width)) - int((b_1 / width))));
    if ((unit == 0u)) {
        uint _e24 = root((100u * uint(((dx * dx) + (dy * dy)))));
        return _e24;
    }
    return (((10u * uint(max(dx, dy))) + (4u * uint(min(dx, dy)))) * unit);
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
NEMI_COMPUTE_GLSL(R"(void full_buf0_(Planner p) {
    uint _e11 = b_scratch[(p.at + 7u)];
    b_scratch[(p.at + 7u)] = (_e11 | 2u);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void push_buf1_(uint base, uint n_3, uvec4 item) {
    uint k_1 = 0u;
    k_1 = n_3;
    while(true) {
        uint _e4 = k_1;
        if ((_e4 > 0u)) {
        } else {
            break;
        }
        {
            uint _e7 = k_1;
            uint above = ((_e7 - 1u) / 2u);
            uvec4 other = b_items[(base + above)];
            bool _e16 = before(item, other);
            if (!(_e16)) {
                break;
            }
            uint _e19 = k_1;
            b_items[(base + _e19)] = other;
            k_1 = above;
        }
    }
    uint _e23 = k_1;
    b_items[(base + _e23)] = item;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint offer_buf2_(uint base_1, uint room, uint n_4, uvec4 item_1) {
    if ((n_4 >= room)) {
        return n_4;
    }
    push_buf1_(base_1, n_4, item_1);
    return (n_4 + 1u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Aim aim_buf3_(Planner p_1) {
    uint rows = 0u;
    uint table_7 = b_scratch[p_1.ties];
    uint count_1 = b_scratch[(p_1.ties + 1u)];
    if ((count_1 != 0u)) {
        uint _e17 = b_cost[table_7];
        rows = _e17;
    }
    uint _e23 = b_scratch[(p_1.at + 1u)];
    uint _e29 = b_scratch[(p_1.at + 3u)];
    uint _e34 = rows;
    return S1_Aim(_e23, (_e29 == 0u), p_1.width, 1u, table_7, _e34, ((p_1.ties + 2u) + count_1));
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 load_buf4_(uint k_2) {
    uint _e3 = b_cost[k_2];
    uint _e8 = b_cost[(k_2 + 1u)];
    uint _e13 = b_cost[(k_2 + 2u)];
    uint _e18 = b_cost[(k_2 + 3u)];
    return uvec4(_e3, _e8, _e13, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 row_buf5_(uint table, uint list, uint j_1) {
    uint _e8 = b_cost[table];
    uvec4 _e13 = load_buf4_(((table + 1u) + (4u * ((list * _e8) + j_1))));
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint guess_buf6_(S1_Aim aim_var, uint cell_1) {
    uint best_var = 0u;
    int e_1 = 0;
    uint _e5 = distance_(aim_var.width, aim_var.unit, cell_1, aim_var.goal);
    best_var = _e5;
    int e_end1_ = int(aim_var.count);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e36 = e_1;
            e_1 = (_e36 + 1);
        }
        loop_init = false;
        int _e11 = e_1;
        if ((_e11 < e_end1_)) {
        } else {
            break;
        }
        {
            int _e15 = e_1;
            uvec4 _e17 = row_buf5_(aim_var.table, 2u, uint(_e15));
            uint _e24 = distance_(aim_var.width, aim_var.unit, cell_1, (aim_var.from_goal ? _e17.y : _e17.x));
            uint _e25 = best_var;
            int _e28 = e_1;
            uint _e32 = b_scratch[(aim_var.at + uint(_e28))];
            uint _e33 = sum(_e24, _e32);
            best_var = min(_e25, _e33);
        }
    }
    uint _e38 = best_var;
    return _e38;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 key_buf7_(Planner p_2, uint cell_2) {
    uint _e6 = b_scratch[(p_2.costs + cell_2)];
    uint _e11 = b_scratch[(p_2.news + cell_2)];
    uint least_5 = min(_e6, _e11);
    uint _e13 = none();
    if ((least_5 == _e13)) {
        uint _e15 = none();
        uint _e16 = none();
        return uvec2(_e15, _e16);
    }
    S1_Aim _e18 = aim_buf3_(p_2);
    uint _e19 = guess_buf6_(_e18, cell_2);
    uint _e20 = sum(least_5, _e19);
    uint _e26 = b_scratch[(p_2.at + 2u)];
    uint _e27 = sum(_e20, _e26);
    return uvec2(_e27, least_5);
}

)"),
NEMI_COMPUTE_GLSL(R"(void wait_buf8_(Planner p_3, uint cell_3) {
    uvec2 _e2 = key_buf7_(p_3, cell_3);
    b_scratch[(p_3.first + cell_3)] = _e2.x;
    b_scratch[(p_3.second + cell_3)] = _e2.y;
    b_scratch[(p_3.waits + cell_3)] = 1u;
    uint n_10 = b_scratch[(p_3.at + 4u)];
    uint _e30 = offer_buf2_(p_3.items, p_3.room, n_10, uvec4(_e2.x, _e2.y, cell_3, 0u));
    b_scratch[(p_3.at + 4u)] = _e30;
    if ((_e30 == n_10)) {
        full_buf0_(p_3);
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(void weigh_buf9_(S1_Aim aim_var_1) {
    int e_2 = 0;
    int turn = 0;
    uint best_var_1 = 0u;
    uint least = 0u;
    int e_3 = 0;
    int f = 0;
    uint marks = (aim_var_1.at + aim_var_1.count);
    int e_end2_ = int(aim_var_1.count);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e38 = e_2;
            e_2 = (_e38 + 1);
        }
        loop_init_1 = false;
        int _e8 = e_2;
        if ((_e8 < e_end2_)) {
        } else {
            break;
        }
        {
            int _e12 = e_2;
            uvec4 _e14 = row_buf5_(aim_var_1.table, 2u, uint(_e12));
            int _e17 = e_2;
            uint _e28 = distance_(aim_var_1.width, aim_var_1.unit, (aim_var_1.from_goal ? _e14.x : _e14.y), aim_var_1.goal);
            uint _e30 = sum(_e28, _e14.z);
            b_scratch[(aim_var_1.at + uint(_e17))] = _e30;
            int _e32 = e_2;
            b_scratch[(marks + uint(_e32))] = 0u;
        }
    }
    int turn_end3_ = int(aim_var_1.count);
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
            best_var_1 = aim_var_1.count;
            uint _e48 = links_none();
            least = _e48;
            int e_end4_ = int(aim_var_1.count);
            e_3 = 0;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e76 = e_3;
                    e_3 = (_e76 + 1);
                }
                loop_init_3 = false;
                int _e54 = e_3;
                if ((_e54 < e_end4_)) {
                } else {
                    break;
                }
                {
                    int _e57 = e_3;
                    uint _e61 = b_scratch[(marks + uint(_e57))];
                    if ((_e61 != 0u)) {
                        continue;
                    }
                    int _e66 = e_3;
                    uint weight = b_scratch[(aim_var_1.at + uint(_e66))];
                    uint _e71 = least;
                    if ((weight < _e71)) {
                        least = weight;
                        int _e73 = e_3;
                        best_var_1 = uint(_e73);
                    }
                }
            }
            uint _e78 = best_var_1;
            if ((_e78 == aim_var_1.count)) {
                break;
            }
            uint _e82 = best_var_1;
            b_scratch[(marks + _e82)] = 1u;
            uint _e88 = best_var_1;
            uvec4 _e89 = row_buf5_(aim_var_1.table, 2u, _e88);
            int f_end5_ = int(aim_var_1.count);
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
                    uvec4 _e108 = row_buf5_(aim_var_1.table, 2u, uint(_e106));
                    uint _e119 = distance_(aim_var_1.width, aim_var_1.unit, (aim_var_1.from_goal ? _e108.x : _e108.y), (aim_var_1.from_goal ? _e89.y : _e89.x));
                    uint _e121 = sum(_e108.z, _e119);
                    uint _e122 = least;
                    uint _e123 = sum(_e121, _e122);
                    int _e126 = f;
                    uint _e130 = b_scratch[(aim_var_1.at + uint(_e126))];
                    if ((_e123 < _e130)) {
                        int _e134 = f;
                        b_scratch[(aim_var_1.at + uint(_e134))] = _e123;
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
    int c = 0;
    int k = 4;
    int j = 0;
    Params params_1 = b_params;
    uint i_1 = id.x;
    if ((i_1 >= params_1.info.z)) {
        return;
    }
    Planner _e7 = planner(params_1, i_1);
    uvec4 ends = b_planners[i_1];
    int c_end6_ = int(_e7.count);
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e63 = c;
            c = (_e63 + 1);
        }
        loop_init_5 = false;
        int _e15 = c;
        if ((_e15 < c_end6_)) {
        } else {
            break;
        }
        {
            int _e19 = c;
            int _e24 = c;
            uint _e26 = b_base[_e24];
            b_cost[(_e7.grid + uint(_e19))] = _e26;
            int _e29 = c;
            uint _e33 = none();
            b_scratch[(_e7.costs + uint(_e29))] = _e33;
            int _e36 = c;
            uint _e40 = none();
            b_scratch[(_e7.news + uint(_e36))] = _e40;
            int _e43 = c;
            b_scratch[(_e7.first + uint(_e43))] = 0u;
            int _e50 = c;
            b_scratch[(_e7.second + uint(_e50))] = 0u;
            int _e57 = c;
            b_scratch[(_e7.waits + uint(_e57))] = 0u;
        }
    }
    bool forward = (ends.z != 0u);
    uint root_var = (forward ? ends.x : ends.y);
    b_scratch[_e7.at] = root_var;
    b_scratch[(_e7.at + 1u)] = (forward ? ends.y : ends.x);
    b_scratch[(_e7.at + 2u)] = 0u;
    b_scratch[(_e7.at + 3u)] = (forward ? 1u : 0u);
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            int _e109 = k;
            k = (_e109 + 1);
        }
        loop_init_6 = false;
        int _e99 = k;
        if ((_e99 < 8)) {
        } else {
            break;
        }
        {
            int _e103 = k;
            b_scratch[(_e7.at + uint(_e103))] = 0u;
        }
    }
    uint table_8 = params_1.extra.z;
    b_scratch[_e7.ties] = table_8;
    b_scratch[(_e7.ties + 1u)] = params_1.extra.w;
    if ((params_1.extra.w != 0u)) {
        uint _e129 = b_cost[table_8];
        int j_end8_ = int(_e129);
        bool loop_init_7 = true;
        while(true) {
            if (!loop_init_7) {
                int _e160 = j;
                j = (_e160 + 1);
            }
            loop_init_7 = false;
            int _e133 = j;
            if ((_e133 < j_end8_)) {
            } else {
                break;
            }
            {
                int _e136 = j;
                uvec4 _e138 = row_buf5_(table_8, 0u, uint(_e136));
                uvec4 _e143 = row_buf5_(table_8, 2u, (_e138.w & 2147483647u));
                uint number = _e143.w;
                uint _e154 = flag();
                b_scratch[((_e7.ties + 2u) + number)] = (((_e138.w & _e154) != 0u) ? 0u : 1u);
            }
        }
        S1_Aim _e162 = aim_buf3_(_e7);
        weigh_buf9_(_e162);
    }
    uint _e167 = b_cost[(_e7.grid + root_var)];
    if ((_e167 != 0u)) {
        b_scratch[(_e7.news + root_var)] = 0u;
        wait_buf8_(_e7, root_var);
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    uvec4 caps;
    uvec4 extra;
};
struct Planner {
    uint at;
    uint costs;
    uint news;
    uint first;
    uint second;
    uint waits;
    uint ties;
    uint grid;
    uint items;
    uint room;
    uint width;
    uint height;
    uint count;
};
struct S1_Aim {
    uint goal;
    bool from_goal;
    uint width;
    uint unit;
    uint table;
    uint count;
    uint at;
};
struct Best {
    uint cost;
    uint cell;
    uint flag;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec2 b_changes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_cost[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_scratch[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uvec4 b_items[]; };

)"),
NEMI_COMPUTE_GLSL(R"(ivec2 way(int k_3) {
    if ((k_3 < 4)) {
        return ivec2(((k_3 < 2) ? (1 - (2 * k_3)) : 0), ((k_3 >= 2) ? (5 - (2 * k_3)) : 0));
    }
    return ivec2((((k_3 - 2 * (k_3 / 2)) == 0) ? 1 : -1), ((k_3 < 6) ? 1 : -1));
}

)"),
NEMI_COMPUTE_GLSL(R"(void full_buf0_res(Planner p_4) {
    uint _e11 = b_scratch[(p_4.at + 7u)];
    atomicExchange(b_scratch[(p_4.at + 7u)], (_e11 | 2u));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void push_buf1_res(uint base_2, uint n_5, uvec4 item_2) {
    uint k_4 = 0u;
    k_4 = n_5;
    while(true) {
        uint _e4 = k_4;
        if ((_e4 > 0u)) {
        } else {
            break;
        }
        {
            uint _e7 = k_4;
            uint above = ((_e7 - 1u) / 2u);
            uvec4 other = b_items[(base_2 + above)];
            bool _e16 = before(item_2, other);
            if (!(_e16)) {
                break;
            }
            uint _e19 = k_4;
            b_items[(base_2 + _e19)] = other;
            k_4 = above;
        }
    }
    uint _e23 = k_4;
    b_items[(base_2 + _e23)] = item_2;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint offer_buf2_res(uint base_3, uint room_1, uint n_6, uvec4 item_3) {
    if ((n_6 >= room_1)) {
        return n_6;
    }
    push_buf1_res(base_3, n_6, item_3);
    return (n_6 + 1u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Aim aim_buf3_res(Planner p_5) {
    uint rows_1 = 0u;
    uint table_7 = b_scratch[p_5.ties];
    uint count_1 = b_scratch[(p_5.ties + 1u)];
    if ((count_1 != 0u)) {
        uint _e17 = b_cost[table_7];
        rows_1 = _e17;
    }
    uint _e23 = b_scratch[(p_5.at + 1u)];
    uint _e29 = b_scratch[(p_5.at + 3u)];
    uint _e34 = rows_1;
    return S1_Aim(_e23, (_e29 == 0u), p_5.width, 1u, table_7, _e34, ((p_5.ties + 2u) + count_1));
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 load_buf4_res(uint k_5) {
    uint _e3 = b_cost[k_5];
    uint _e8 = b_cost[(k_5 + 1u)];
    uint _e13 = b_cost[(k_5 + 2u)];
    uint _e18 = b_cost[(k_5 + 3u)];
    return uvec4(_e3, _e8, _e13, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 row_buf5_res(uint table_1, uint list_1, uint j_2) {
    uint _e8 = b_cost[table_1];
    uvec4 _e13 = load_buf4_res(((table_1 + 1u) + (4u * ((list_1 * _e8) + j_2))));
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint guess_buf6_res(S1_Aim aim_var_2, uint cell_4) {
    uint best_var_2 = 0u;
    int e_4 = 0;
    uint _e5 = distance_(aim_var_2.width, aim_var_2.unit, cell_4, aim_var_2.goal);
    best_var_2 = _e5;
    int e_end9_ = int(aim_var_2.count);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e36 = e_4;
            e_4 = (_e36 + 1);
        }
        loop_init = false;
        int _e11 = e_4;
        if ((_e11 < e_end9_)) {
        } else {
            break;
        }
        {
            int _e15 = e_4;
            uvec4 _e17 = row_buf5_res(aim_var_2.table, 2u, uint(_e15));
            uint _e24 = distance_(aim_var_2.width, aim_var_2.unit, cell_4, (aim_var_2.from_goal ? _e17.y : _e17.x));
            uint _e25 = best_var_2;
            int _e28 = e_4;
            uint _e32 = b_scratch[(aim_var_2.at + uint(_e28))];
            uint _e33 = sum(_e24, _e32);
            best_var_2 = min(_e25, _e33);
        }
    }
    uint _e38 = best_var_2;
    return _e38;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 key_buf7_res(Planner p_6, uint cell_5) {
    uint _e6 = b_scratch[(p_6.costs + cell_5)];
    uint _e11 = b_scratch[(p_6.news + cell_5)];
    uint least_5 = min(_e6, _e11);
    uint _e13 = none();
    if ((least_5 == _e13)) {
        uint _e15 = none();
        uint _e16 = none();
        return uvec2(_e15, _e16);
    }
    S1_Aim _e18 = aim_buf3_res(p_6);
    uint _e19 = guess_buf6_res(_e18, cell_5);
    uint _e20 = sum(least_5, _e19);
    uint _e26 = b_scratch[(p_6.at + 2u)];
    uint _e27 = sum(_e20, _e26);
    return uvec2(_e27, least_5);
}

)"),
NEMI_COMPUTE_GLSL(R"(void wait_buf8_res(Planner p_7, uint cell_6) {
    uvec2 _e2 = key_buf7_res(p_7, cell_6);
    atomicExchange(b_scratch[(p_7.first + cell_6)], _e2.x);
    atomicExchange(b_scratch[(p_7.second + cell_6)], _e2.y);
    atomicExchange(b_scratch[(p_7.waits + cell_6)], 1u);
    uint n_10 = b_scratch[(p_7.at + 4u)];
    uint _e30 = offer_buf2_res(p_7.items, p_7.room, n_10, uvec4(_e2.x, _e2.y, cell_6, 0u));
    atomicExchange(b_scratch[(p_7.at + 4u)], _e30);
    if ((_e30 == n_10)) {
        full_buf0_res(p_7);
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(bool link_is_on_buf9_(Planner p_8, uint row_var) {
    uint _e9 = b_scratch[p_8.ties];
    uvec4 _e13 = row_buf5_res(_e9, 2u, (row_var & 2147483647u));
    uint _e17 = b_scratch[((p_8.ties + 2u) + _e13.w)];
    return (_e17 != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint first_buf10_(uint table_2, uint list_2, uint key_var) {
    uint low = 0u;
    uint high = 0u;
    uint count_2 = b_cost[table_2];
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
            uint _e26 = b_cost[((table_2 + 1u) + (4u * ((list_2 * count_2) + m)))];
            if ((_e26 < key_var)) {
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
NEMI_COMPUTE_GLSL(R"(bool free_buf11_(uint base_4, uint width_1, uint height, int x, int y) {
    if (((((x < 0) || (y < 0)) || (x >= int(width_1))) || (y >= int(height)))) {
        return false;
    }
    uint _e24 = b_cost[((base_4 + (uint(y) * width_1)) + uint(x))];
    return (_e24 != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool may_step_buf12_(uint base_5, uint width_2, uint height_1, int x_1, int y_1, int nx, int ny) {
    bool local_2 = false;
    bool _e7 = free_buf11_(base_5, width_2, height_1, nx, ny);
    if (!(_e7)) {
        return false;
    }
    if (((x_1 == nx) || (y_1 == ny))) {
        return true;
    }
    bool _e14 = free_buf11_(base_5, width_2, height_1, nx, y_1);
    if (_e14) {
        bool _e17 = free_buf11_(base_5, width_2, height_1, x_1, ny);
        local_2 = _e17;
    } else {
        local_2 = false;
    }
    bool _e19 = local_2;
    return _e19;
}

)"),
NEMI_COMPUTE_GLSL(R"(int after_buf13_(uint base_6, uint width_3, uint height_2, uint u, int k_6) {
    ivec2 _e5 = way(k_6);
    int x_6 = int((u - width_3 * (u / width_3)));
    int y_6 = int((u / width_3));
    bool _e14 = may_step_buf12_(base_6, width_3, height_2, x_6, y_6, (x_6 + _e5.x), (y_6 + _e5.y));
    if (!(_e14)) {
        return -1;
    }
    return ((((y_6 + _e5.y) * int(width_3)) + x_6) + _e5.x);
}

)"),
NEMI_COMPUTE_GLSL(R"(Best best_buf14_(Planner p_9, uint cell_7) {
    uint least_1 = 0u;
    uint from = 0u;
    uint flag_var = 0u;
    int k_7 = 0;
    int j_3 = 0;
    uint _e2 = none();
    least_1 = _e2;
    uint _e4 = none();
    from = _e4;
    uint _e12 = b_cost[(p_9.grid + cell_7)];
    if ((_e12 == 0u)) {
        uint _e15 = least_1;
        uint _e16 = from;
        uint _e17 = flag_var;
        return Best(_e15, _e16, _e17);
    }
    uint _e24 = b_scratch[(p_9.at + 3u)];
    bool forward = (_e24 != 0u);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e64 = k_7;
            k_7 = (_e64 + 1);
        }
        loop_init_1 = false;
        int _e30 = k_7;
        if ((_e30 < 8)) {
        } else {
            break;
        }
        {
            int _e35 = k_7;
            int _e36 = after_buf13_(p_9.grid, p_9.width, p_9.height, cell_7, _e35);
            if ((_e36 < 0)) {
                continue;
            }
            uint entered = (forward ? cell_7 : uint(_e36));
            int k_11_ = k_7;
            uint _e47 = b_scratch[(p_9.costs + uint(_e36))];
            uint _e57 = b_cost[(p_9.grid + entered)];
            uint _e59 = sum(_e47, (((k_11_ >= 4) ? 14u : 10u) * _e57));
            uint _e60 = least_1;
            if ((_e59 < _e60)) {
                least_1 = _e59;
                from = uint(_e36);
            }
        }
    }
    uint _e71 = b_scratch[(p_9.ties + 1u)];
    if ((_e71 != 0u)) {
        uint table_8 = b_scratch[p_9.ties];
        uint list_9 = (forward ? 1u : 0u);
        uint _e83 = b_cost[table_8];
        int j_end12_ = int(_e83);
        uint _e85 = first_buf10_(table_8, list_9, cell_7);
        j_3 = int(_e85);
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e119 = j_3;
                j_3 = (_e119 + 1);
            }
            loop_init_2 = false;
            int _e88 = j_3;
            if ((_e88 < j_end12_)) {
            } else {
                break;
            }
            {
                int _e90 = j_3;
                uvec4 _e92 = row_buf5_res(table_8, list_9, uint(_e90));
                if ((_e92.x != cell_7)) {
                    break;
                }
                uint _e100 = b_cost[(p_9.grid + _e92.y)];
                if ((_e100 == 0u)) {
                    continue;
                }
                bool _e104 = link_is_on_buf9_(p_9, _e92.w);
                if (!(_e104)) {
                    continue;
                }
                uint _e111 = b_scratch[(p_9.costs + _e92.y)];
                uint _e113 = sum(_e111, _e92.z);
                uint _e114 = least_1;
                if ((_e113 < _e114)) {
                    least_1 = _e113;
                    from = _e92.y;
                    uint _e117 = flag();
                    flag_var = _e117;
                }
            }
        }
    }
    uint _e121 = least_1;
    uint _e122 = from;
    uint _e123 = flag_var;
    return Best(_e121, _e122, _e123);
}

)"),
NEMI_COMPUTE_GLSL(R"(void update_buf15_(Planner p_10, uint cell_8) {
    uint _e12 = b_scratch[(p_10.at + 6u)];
    atomicExchange(b_scratch[(p_10.at + 6u)], (_e12 + 1u));
    uint _e18 = b_scratch[p_10.at];
    if ((cell_8 != _e18)) {
        Best _e24 = best_buf14_(p_10, cell_8);
        atomicExchange(b_scratch[(p_10.news + cell_8)], _e24.cost);
    }
    uint _e30 = b_scratch[(p_10.costs + cell_8)];
    uint _e35 = b_scratch[(p_10.news + cell_8)];
    if ((_e30 != _e35)) {
        wait_buf8_res(p_10, cell_8);
        return;
    } else {
        atomicExchange(b_scratch[(p_10.waits + cell_8)], 0u);
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(void update_linked_buf16_(Planner p_11, uint cell_9, uint list_3) {
    int j_4 = 0;
    uint _e8 = b_scratch[(p_11.ties + 1u)];
    if ((_e8 == 0u)) {
        return;
    }
    uint table_9 = b_scratch[p_11.ties];
    uint _e17 = b_cost[table_9];
    int j_end13_ = int(_e17);
    uint _e19 = first_buf10_(table_9, list_3, cell_9);
    j_4 = int(_e19);
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e31 = j_4;
            j_4 = (_e31 + 1);
        }
        loop_init_3 = false;
        int _e22 = j_4;
        if ((_e22 < j_end13_)) {
        } else {
            break;
        }
        {
            int _e24 = j_4;
            uvec4 _e26 = row_buf5_res(table_9, list_3, uint(_e24));
            if ((_e26.x != cell_9)) {
                break;
            }
            update_buf15_(p_11, _e26.y);
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void update_around_buf17_(Planner p_12, uint cell_10) {
    int k_8 = 0;
    uint _e2 = p_12.width;
    int x_7 = int((cell_10 - _e2 * (cell_10 / _e2)));
    int y_7 = int((cell_10 / p_12.width));
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e46 = k_8;
            k_8 = (_e46 + 1);
        }
        loop_init_4 = false;
        int _e11 = k_8;
        if ((_e11 < 8)) {
        } else {
            break;
        }
        {
            int _e13 = k_8;
            ivec2 _e14 = way(_e13);
            if ((((((x_7 + _e14.x) < 0) || ((y_7 + _e14.y) < 0)) || ((x_7 + _e14.x) >= int(p_12.width))) || ((y_7 + _e14.y) >= int(p_12.height)))) {
                continue;
            }
            update_buf15_(p_12, ((uint((y_7 + _e14.y)) * p_12.width) + uint((x_7 + _e14.x))));
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    int c_1 = 0;
    int e = 0;
    Params params_1 = b_params;
    uint i_1 = id_1.x;
    if ((i_1 >= params_1.info.z)) {
        return;
    }
    Planner _e7 = planner(params_1, i_1);
    int c_end15_ = int(params_1.extra.x);
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e122 = c_1;
            c_1 = (_e122 + 1);
        }
        loop_init_5 = false;
        int _e13 = c_1;
        if ((_e13 < c_end15_)) {
        } else {
            break;
        }
        {
            int _e16 = c_1;
            uvec2 now = b_changes[_e16];
            uint _e20 = flag();
            if (((now.x & _e20) != 0u)) {
                uint link = (now.x & 2147483647u);
                uint on = ((now.y != 0u) ? 1u : 0u);
                uint _e38 = b_scratch[(_e7.ties + 1u)];
                if ((link >= _e38)) {
                    continue;
                }
                uint _e48 = atomicAdd(b_scratch[int(((_e7.ties + 2u) + link))], 0u);
                if (((_e48 + 0u) == on)) {
                    continue;
                }
                atomicExchange(b_scratch[((_e7.ties + 2u) + link)], on);
                uint table_10 = b_scratch[_e7.ties];
                uint _e64 = b_cost[table_10];
                int e_end16_ = int(_e64);
                e = 0;
                bool loop_init_6 = true;
                while(true) {
                    if (!loop_init_6) {
                        int _e79 = e;
                        e = (_e79 + 1);
                    }
                    loop_init_6 = false;
                    int _e68 = e;
                    if ((_e68 < e_end16_)) {
                    } else {
                        break;
                    }
                    {
                        int _e71 = e;
                        uvec4 _e73 = row_buf5_res(table_10, 2u, uint(_e71));
                        if ((_e73.w != link)) {
                            continue;
                        }
                        update_buf15_(_e7, _e73.x);
                        update_buf15_(_e7, _e73.y);
                    }
                }
                continue;
            }
            if ((now.x >= _e7.count)) {
                continue;
            }
            uint _e89 = b_cost[(_e7.grid + now.x)];
            if ((_e89 == now.y)) {
                continue;
            }
            b_cost[(_e7.grid + now.x)] = now.y;
            uint _e102 = b_scratch[_e7.at];
            if ((now.x == _e102)) {
                uint _e109 = none();
                atomicExchange(b_scratch[(_e7.news + now.x)], ((now.y != 0u) ? 0u : _e109));
            }
            update_buf15_(_e7, now.x);
            update_around_buf17_(_e7, now.x);
            update_linked_buf16_(_e7, now.x, 0u);
            update_linked_buf16_(_e7, now.x, 1u);
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    uvec4 caps;
    uvec4 extra;
};
struct Planner {
    uint at;
    uint costs;
    uint news;
    uint first;
    uint second;
    uint waits;
    uint ties;
    uint grid;
    uint items;
    uint room;
    uint width;
    uint height;
    uint count;
};
struct S1_Aim {
    uint goal;
    bool from_goal;
    uint width;
    uint unit;
    uint table;
    uint count;
    uint at;
};
struct Best {
    uint cost;
    uint cell;
    uint flag;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_cost[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_scratch[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uvec4 b_items[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uvec4 b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(bool less(uvec2 a_4, uvec2 b_3) {
    if ((a_4.x != b_3.x)) {
        return (a_4.x < b_3.x);
    }
    return (a_4.y < b_3.y);
}

)"),
NEMI_COMPUTE_GLSL(R"(void full_buf0_res_res(Planner p_13) {
    uint _e11 = b_scratch[(p_13.at + 7u)];
    b_scratch[(p_13.at + 7u)] = (_e11 | 2u);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void push_buf1_res_res(uint base_7, uint n_7, uvec4 item_4) {
    uint k_9 = 0u;
    k_9 = n_7;
    while(true) {
        uint _e4 = k_9;
        if ((_e4 > 0u)) {
        } else {
            break;
        }
        {
            uint _e7 = k_9;
            uint above = ((_e7 - 1u) / 2u);
            uvec4 other = b_items[(base_7 + above)];
            bool _e16 = before(item_4, other);
            if (!(_e16)) {
                break;
            }
            uint _e19 = k_9;
            b_items[(base_7 + _e19)] = other;
            k_9 = above;
        }
    }
    uint _e23 = k_9;
    b_items[(base_7 + _e23)] = item_4;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint offer_buf2_res_res(uint base_8, uint room_2, uint n_8, uvec4 item_5) {
    if ((n_8 >= room_2)) {
        return n_8;
    }
    push_buf1_res_res(base_8, n_8, item_5);
    return (n_8 + 1u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Aim aim_buf3_res_res(Planner p_14) {
    uint rows_2 = 0u;
    uint table_7 = b_scratch[p_14.ties];
    uint count_1 = b_scratch[(p_14.ties + 1u)];
    if ((count_1 != 0u)) {
        uint _e17 = b_cost[table_7];
        rows_2 = _e17;
    }
    uint _e23 = b_scratch[(p_14.at + 1u)];
    uint _e29 = b_scratch[(p_14.at + 3u)];
    uint _e34 = rows_2;
    return S1_Aim(_e23, (_e29 == 0u), p_14.width, 1u, table_7, _e34, ((p_14.ties + 2u) + count_1));
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 load_buf4_res_res(uint k_10) {
    uint _e3 = b_cost[k_10];
    uint _e8 = b_cost[(k_10 + 1u)];
    uint _e13 = b_cost[(k_10 + 2u)];
    uint _e18 = b_cost[(k_10 + 3u)];
    return uvec4(_e3, _e8, _e13, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 row_buf5_res_res(uint table_3, uint list_4, uint j_5) {
    uint _e8 = b_cost[table_3];
    uvec4 _e13 = load_buf4_res_res(((table_3 + 1u) + (4u * ((list_4 * _e8) + j_5))));
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint guess_buf6_res_res(S1_Aim aim_var_3, uint cell_11) {
    uint best_var_3 = 0u;
    int e_5 = 0;
    uint _e5 = distance_(aim_var_3.width, aim_var_3.unit, cell_11, aim_var_3.goal);
    best_var_3 = _e5;
    int e_end17_ = int(aim_var_3.count);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e36 = e_5;
            e_5 = (_e36 + 1);
        }
        loop_init = false;
        int _e11 = e_5;
        if ((_e11 < e_end17_)) {
        } else {
            break;
        }
        {
            int _e15 = e_5;
            uvec4 _e17 = row_buf5_res_res(aim_var_3.table, 2u, uint(_e15));
            uint _e24 = distance_(aim_var_3.width, aim_var_3.unit, cell_11, (aim_var_3.from_goal ? _e17.y : _e17.x));
            uint _e25 = best_var_3;
            int _e28 = e_5;
            uint _e32 = b_scratch[(aim_var_3.at + uint(_e28))];
            uint _e33 = sum(_e24, _e32);
            best_var_3 = min(_e25, _e33);
        }
    }
    uint _e38 = best_var_3;
    return _e38;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 key_buf7_res_res(Planner p_15, uint cell_12) {
    uint _e6 = b_scratch[(p_15.costs + cell_12)];
    uint _e11 = b_scratch[(p_15.news + cell_12)];
    uint least_5 = min(_e6, _e11);
    uint _e13 = none();
    if ((least_5 == _e13)) {
        uint _e15 = none();
        uint _e16 = none();
        return uvec2(_e15, _e16);
    }
    S1_Aim _e18 = aim_buf3_res_res(p_15);
    uint _e19 = guess_buf6_res_res(_e18, cell_12);
    uint _e20 = sum(least_5, _e19);
    uint _e26 = b_scratch[(p_15.at + 2u)];
    uint _e27 = sum(_e20, _e26);
    return uvec2(_e27, least_5);
}

)"),
NEMI_COMPUTE_GLSL(R"(void wait_buf8_res_res(Planner p_16, uint cell_13) {
    uvec2 _e2 = key_buf7_res_res(p_16, cell_13);
    b_scratch[(p_16.first + cell_13)] = _e2.x;
    b_scratch[(p_16.second + cell_13)] = _e2.y;
    b_scratch[(p_16.waits + cell_13)] = 1u;
    uint n_10 = b_scratch[(p_16.at + 4u)];
    uint _e30 = offer_buf2_res_res(p_16.items, p_16.room, n_10, uvec4(_e2.x, _e2.y, cell_13, 0u));
    b_scratch[(p_16.at + 4u)] = _e30;
    if ((_e30 == n_10)) {
        full_buf0_res_res(p_16);
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(bool link_is_on_buf9_res(Planner p_17, uint row_var_1) {
    uint _e9 = b_scratch[p_17.ties];
    uvec4 _e13 = row_buf5_res_res(_e9, 2u, (row_var_1 & 2147483647u));
    uint _e17 = b_scratch[((p_17.ties + 2u) + _e13.w)];
    return (_e17 != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint first_buf10_res(uint table_4, uint list_5, uint key_var_1) {
    uint low_1 = 0u;
    uint high_1 = 0u;
    uint count_2 = b_cost[table_4];
    high_1 = count_2;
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
            uint _e26 = b_cost[((table_4 + 1u) + (4u * ((list_5 * count_2) + m)))];
            if ((_e26 < key_var_1)) {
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
NEMI_COMPUTE_GLSL(R"(bool free_buf11_res(uint base_9, uint width_4, uint height_3, int x_2, int y_2) {
    if (((((x_2 < 0) || (y_2 < 0)) || (x_2 >= int(width_4))) || (y_2 >= int(height_3)))) {
        return false;
    }
    uint _e24 = b_cost[((base_9 + (uint(y_2) * width_4)) + uint(x_2))];
    return (_e24 != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool may_step_buf12_res(uint base_10, uint width_5, uint height_4, int x_3, int y_3, int nx_1, int ny_1) {
    bool local_3 = false;
    bool _e7 = free_buf11_res(base_10, width_5, height_4, nx_1, ny_1);
    if (!(_e7)) {
        return false;
    }
    if (((x_3 == nx_1) || (y_3 == ny_1))) {
        return true;
    }
    bool _e14 = free_buf11_res(base_10, width_5, height_4, nx_1, y_3);
    if (_e14) {
        bool _e17 = free_buf11_res(base_10, width_5, height_4, x_3, ny_1);
        local_3 = _e17;
    } else {
        local_3 = false;
    }
    bool _e19 = local_3;
    return _e19;
}

)"),
NEMI_COMPUTE_GLSL(R"(int after_buf13_res(uint base_11, uint width_6, uint height_5, uint u_1, int k_11) {
    ivec2 _e5 = way(k_11);
    int x_6 = int((u_1 - width_6 * (u_1 / width_6)));
    int y_6 = int((u_1 / width_6));
    bool _e14 = may_step_buf12_res(base_11, width_6, height_5, x_6, y_6, (x_6 + _e5.x), (y_6 + _e5.y));
    if (!(_e14)) {
        return -1;
    }
    return ((((y_6 + _e5.y) * int(width_6)) + x_6) + _e5.x);
}

)"),
NEMI_COMPUTE_GLSL(R"(Best best_buf14_res(Planner p_18, uint cell_14) {
    uint least_2 = 0u;
    uint from_1 = 0u;
    uint flag_var_1 = 0u;
    int k_12 = 0;
    int j_6 = 0;
    uint _e2 = none();
    least_2 = _e2;
    uint _e4 = none();
    from_1 = _e4;
    uint _e12 = b_cost[(p_18.grid + cell_14)];
    if ((_e12 == 0u)) {
        uint _e15 = least_2;
        uint _e16 = from_1;
        uint _e17 = flag_var_1;
        return Best(_e15, _e16, _e17);
    }
    uint _e24 = b_scratch[(p_18.at + 3u)];
    bool forward = (_e24 != 0u);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e64 = k_12;
            k_12 = (_e64 + 1);
        }
        loop_init_1 = false;
        int _e30 = k_12;
        if ((_e30 < 8)) {
        } else {
            break;
        }
        {
            int _e35 = k_12;
            int _e36 = after_buf13_res(p_18.grid, p_18.width, p_18.height, cell_14, _e35);
            if ((_e36 < 0)) {
                continue;
            }
            uint entered = (forward ? cell_14 : uint(_e36));
            int k_19_ = k_12;
            uint _e47 = b_scratch[(p_18.costs + uint(_e36))];
            uint _e57 = b_cost[(p_18.grid + entered)];
            uint _e59 = sum(_e47, (((k_19_ >= 4) ? 14u : 10u) * _e57));
            uint _e60 = least_2;
            if ((_e59 < _e60)) {
                least_2 = _e59;
                from_1 = uint(_e36);
            }
        }
    }
    uint _e71 = b_scratch[(p_18.ties + 1u)];
    if ((_e71 != 0u)) {
        uint table_8 = b_scratch[p_18.ties];
        uint list_9 = (forward ? 1u : 0u);
        uint _e83 = b_cost[table_8];
        int j_end20_ = int(_e83);
        uint _e85 = first_buf10_res(table_8, list_9, cell_14);
        j_6 = int(_e85);
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e119 = j_6;
                j_6 = (_e119 + 1);
            }
            loop_init_2 = false;
            int _e88 = j_6;
            if ((_e88 < j_end20_)) {
            } else {
                break;
            }
            {
                int _e90 = j_6;
                uvec4 _e92 = row_buf5_res_res(table_8, list_9, uint(_e90));
                if ((_e92.x != cell_14)) {
                    break;
                }
                uint _e100 = b_cost[(p_18.grid + _e92.y)];
                if ((_e100 == 0u)) {
                    continue;
                }
                bool _e104 = link_is_on_buf9_res(p_18, _e92.w);
                if (!(_e104)) {
                    continue;
                }
                uint _e111 = b_scratch[(p_18.costs + _e92.y)];
                uint _e113 = sum(_e111, _e92.z);
                uint _e114 = least_2;
                if ((_e113 < _e114)) {
                    least_2 = _e113;
                    from_1 = _e92.y;
                    uint _e117 = flag();
                    flag_var_1 = _e117;
                }
            }
        }
    }
    uint _e121 = least_2;
    uint _e122 = from_1;
    uint _e123 = flag_var_1;
    return Best(_e121, _e122, _e123);
}

)"),
NEMI_COMPUTE_GLSL(R"(void update_buf15_res(Planner p_19, uint cell_15) {
    uint _e12 = b_scratch[(p_19.at + 6u)];
    b_scratch[(p_19.at + 6u)] = (_e12 + 1u);
    uint _e18 = b_scratch[p_19.at];
    if ((cell_15 != _e18)) {
        Best _e24 = best_buf14_res(p_19, cell_15);
        b_scratch[(p_19.news + cell_15)] = _e24.cost;
    }
    uint _e30 = b_scratch[(p_19.costs + cell_15)];
    uint _e35 = b_scratch[(p_19.news + cell_15)];
    if ((_e30 != _e35)) {
        wait_buf8_res_res(p_19, cell_15);
        return;
    } else {
        b_scratch[(p_19.waits + cell_15)] = 0u;
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(void update_linked_buf16_res(Planner p_20, uint cell_16, uint list_6) {
    int j_7 = 0;
    uint _e8 = b_scratch[(p_20.ties + 1u)];
    if ((_e8 == 0u)) {
        return;
    }
    uint table_9 = b_scratch[p_20.ties];
    uint _e17 = b_cost[table_9];
    int j_end21_ = int(_e17);
    uint _e19 = first_buf10_res(table_9, list_6, cell_16);
    j_7 = int(_e19);
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e31 = j_7;
            j_7 = (_e31 + 1);
        }
        loop_init_3 = false;
        int _e22 = j_7;
        if ((_e22 < j_end21_)) {
        } else {
            break;
        }
        {
            int _e24 = j_7;
            uvec4 _e26 = row_buf5_res_res(table_9, list_6, uint(_e24));
            if ((_e26.x != cell_16)) {
                break;
            }
            update_buf15_res(p_20, _e26.y);
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void update_around_buf17_res(Planner p_21, uint cell_17) {
    int k_13 = 0;
    uint _e2 = p_21.width;
    int x_7 = int((cell_17 - _e2 * (cell_17 / _e2)));
    int y_7 = int((cell_17 / p_21.width));
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e46 = k_13;
            k_13 = (_e46 + 1);
        }
        loop_init_4 = false;
        int _e11 = k_13;
        if ((_e11 < 8)) {
        } else {
            break;
        }
        {
            int _e13 = k_13;
            ivec2 _e14 = way(_e13);
            if ((((((x_7 + _e14.x) < 0) || ((y_7 + _e14.y) < 0)) || ((x_7 + _e14.x) >= int(p_21.width))) || ((y_7 + _e14.y) >= int(p_21.height)))) {
                continue;
            }
            update_buf15_res(p_21, ((uint((y_7 + _e14.y)) * p_21.width) + uint((x_7 + _e14.x))));
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 pop_buf18_(uint base_12, uint n_9) {
    uint k_14 = 0u;
    uint c_2 = 0u;
    uvec4 child = uvec4(0u);
    uvec4 top = b_items[base_12];
    uint left_1 = (n_9 - 1u);
    uvec4 last = b_items[(base_12 + left_1)];
    while(true) {
        if (true) {
        } else {
            break;
        }
        {
            uint _e15 = k_14;
            c_2 = ((2u * _e15) + 1u);
            uint _e20 = c_2;
            if ((_e20 >= left_1)) {
                break;
            }
            uint _e23 = c_2;
            uvec4 _e26 = b_items[(base_12 + _e23)];
            child = _e26;
            uint _e28 = c_2;
            if (((_e28 + 1u) < left_1)) {
                uint _e33 = c_2;
                uvec4 right = b_items[((base_12 + _e33) + 1u)];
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
            uint _e48 = k_14;
            uvec4 _e51 = child;
            b_items[(base_12 + _e48)] = _e51;
            uint _e52 = c_2;
            k_14 = _e52;
        }
    }
    if ((left_1 > 0u)) {
        uint _e56 = k_14;
        b_items[(base_12 + _e56)] = last;
    }
    return top;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_old_buf19_(Planner p_22, uvec4 item_6) {
    bool local_4 = false;
    bool local_5 = false;
    uint _e7 = b_scratch[(p_22.waits + item_6.z)];
    if (!((_e7 == 0u))) {
        uint _e18 = b_scratch[(p_22.first + item_6.z)];
        local_4 = (_e18 != item_6.x);
    } else {
        local_4 = true;
    }
    bool _e22 = local_4;
    if (!(_e22)) {
        uint _e31 = b_scratch[(p_22.second + item_6.z)];
        local_5 = (_e31 != item_6.y);
    } else {
        local_5 = true;
    }
    bool _e35 = local_5;
    return _e35;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    uint settled = 0u;
    uint n = 0u;
    bool local = false;
    Params params_1 = b_params;
    uint i_1 = id_2.x;
    if ((i_1 >= params_1.info.z)) {
        return;
    }
    Planner _e7 = planner(params_1, i_1);
    uint target = b_scratch[(_e7.at + 1u)];
    uint _e21 = b_scratch[(_e7.at + 3u)];
    uint list_10 = ((_e21 != 0u) ? 0u : 1u);
    while(true) {
        if (true) {
        } else {
            break;
        }
        {
            uint _e33 = b_scratch[(_e7.at + 4u)];
            n = _e33;
            while(true) {
                uint _e35 = n;
                if ((_e35 > 0u)) {
                } else {
                    break;
                }
                {
                    uvec4 _e41 = b_items[_e7.items];
                    bool _e42 = is_old_buf19_(_e7, _e41);
                    if (!(_e42)) {
                        break;
                    }
                    uint _e45 = n;
                    uvec4 _e46 = pop_buf18_(_e7.items, _e45);
                    uint _e47 = n;
                    n = (_e47 - 1u);
                }
            }
            uint _e55 = n;
            b_scratch[(_e7.at + 4u)] = _e55;
            uint _e56 = n;
            if ((_e56 == 0u)) {
                break;
            }
            uvec4 top_1 = b_items[_e7.items];
            uvec2 _e64 = key_buf7_res_res(_e7, target);
            bool _e65 = less(top_1.xy, _e64);
            if (!(_e65)) {
                uint _e73 = b_scratch[(_e7.news + target)];
                uint _e78 = b_scratch[(_e7.costs + target)];
                local = (_e73 == _e78);
            } else {
                local = false;
            }
            bool _e81 = local;
            if (_e81) {
                break;
            }
            uint _e86 = settled;
            if (((params_1.caps.w != 0u) && (_e86 >= params_1.caps.w))) {
                break;
            }
            uint _e91 = settled;
            settled = (_e91 + 1u);
            uint _e104 = b_scratch[(_e7.at + 5u)];
            b_scratch[(_e7.at + 5u)] = (_e104 + 1u);
            uint _e108 = n;
            uvec4 _e109 = pop_buf18_(_e7.items, _e108);
            uint _e115 = n;
            b_scratch[(_e7.at + 4u)] = (_e115 - 1u);
            uint u_3 = top_1.z;
            uvec2 _e120 = key_buf7_res_res(_e7, u_3);
            bool _e121 = less(top_1.xy, _e120);
            if (_e121) {
                wait_buf8_res_res(_e7, u_3);
                continue;
            }
            uint _e126 = b_scratch[(_e7.costs + u_3)];
            uint _e131 = b_scratch[(_e7.news + u_3)];
            if ((_e126 > _e131)) {
                uint _e141 = b_scratch[(_e7.news + u_3)];
                b_scratch[(_e7.costs + u_3)] = _e141;
                b_scratch[(_e7.waits + u_3)] = 0u;
            } else {
                uint _e151 = none();
                b_scratch[(_e7.costs + u_3)] = _e151;
                update_buf15_res(_e7, u_3);
            }
            update_around_buf17_res(_e7, u_3);
            update_linked_buf16_res(_e7, u_3, list_10);
        }
    }
    uint all_ = b_scratch[(_e7.costs + target)];
    uint _e159 = none();
    uint _e164 = b_scratch[(_e7.news + target)];
    uint _e167 = settled;
    uint _e174 = b_scratch[(_e7.at + 7u)];
    b_results[i_1] = uvec4(((all_ == _e164) ? all_ : _e159), _e167, 0u, _e174);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uvec4 b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_path[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Aim aim_buf0_(Planner p_23) {
    uint rows_3 = 0u;
    uint table_7 = b_scratch[p_23.ties];
    uint count_1 = b_scratch[(p_23.ties + 1u)];
    if ((count_1 != 0u)) {
        uint _e17 = b_cost[table_7];
        rows_3 = _e17;
    }
    uint _e23 = b_scratch[(p_23.at + 1u)];
    uint _e29 = b_scratch[(p_23.at + 3u)];
    uint _e34 = rows_3;
    return S1_Aim(_e23, (_e29 == 0u), p_23.width, 1u, table_7, _e34, ((p_23.ties + 2u) + count_1));
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 load_buf1_(uint k_15) {
    uint _e3 = b_cost[k_15];
    uint _e8 = b_cost[(k_15 + 1u)];
    uint _e13 = b_cost[(k_15 + 2u)];
    uint _e18 = b_cost[(k_15 + 3u)];
    return uvec4(_e3, _e8, _e13, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 row_buf2_(uint table_5, uint list_7, uint j_8) {
    uint _e8 = b_cost[table_5];
    uvec4 _e13 = load_buf1_(((table_5 + 1u) + (4u * ((list_7 * _e8) + j_8))));
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(void weigh_buf3_(S1_Aim aim_var_4) {
    int e_6 = 0;
    int turn_1 = 0;
    uint best_var_4 = 0u;
    uint least_3 = 0u;
    int e_7 = 0;
    int f_1 = 0;
    uint marks = (aim_var_4.at + aim_var_4.count);
    int e_end23_ = int(aim_var_4.count);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e38 = e_6;
            e_6 = (_e38 + 1);
        }
        loop_init = false;
        int _e8 = e_6;
        if ((_e8 < e_end23_)) {
        } else {
            break;
        }
        {
            int _e12 = e_6;
            uvec4 _e14 = row_buf2_(aim_var_4.table, 2u, uint(_e12));
            int _e17 = e_6;
            uint _e28 = distance_(aim_var_4.width, aim_var_4.unit, (aim_var_4.from_goal ? _e14.x : _e14.y), aim_var_4.goal);
            uint _e30 = sum(_e28, _e14.z);
            b_scratch[(aim_var_4.at + uint(_e17))] = _e30;
            int _e32 = e_6;
            b_scratch[(marks + uint(_e32))] = 0u;
        }
    }
    int turn_end24_ = int(aim_var_4.count);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e142 = turn_1;
            turn_1 = (_e142 + 1);
        }
        loop_init_1 = false;
        int _e44 = turn_1;
        if ((_e44 < turn_end24_)) {
        } else {
            break;
        }
        {
            best_var_4 = aim_var_4.count;
            uint _e48 = links_none();
            least_3 = _e48;
            int e_end25_ = int(aim_var_4.count);
            e_7 = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e76 = e_7;
                    e_7 = (_e76 + 1);
                }
                loop_init_2 = false;
                int _e54 = e_7;
                if ((_e54 < e_end25_)) {
                } else {
                    break;
                }
                {
                    int _e57 = e_7;
                    uint _e61 = b_scratch[(marks + uint(_e57))];
                    if ((_e61 != 0u)) {
                        continue;
                    }
                    int _e66 = e_7;
                    uint weight = b_scratch[(aim_var_4.at + uint(_e66))];
                    uint _e71 = least_3;
                    if ((weight < _e71)) {
                        least_3 = weight;
                        int _e73 = e_7;
                        best_var_4 = uint(_e73);
                    }
                }
            }
            uint _e78 = best_var_4;
            if ((_e78 == aim_var_4.count)) {
                break;
            }
            uint _e82 = best_var_4;
            b_scratch[(marks + _e82)] = 1u;
            uint _e88 = best_var_4;
            uvec4 _e89 = row_buf2_(aim_var_4.table, 2u, _e88);
            int f_end26_ = int(aim_var_4.count);
            f_1 = 0;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e139 = f_1;
                    f_1 = (_e139 + 1);
                }
                loop_init_3 = false;
                int _e94 = f_1;
                if ((_e94 < f_end26_)) {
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
                    uvec4 _e108 = row_buf2_(aim_var_4.table, 2u, uint(_e106));
                    uint _e119 = distance_(aim_var_4.width, aim_var_4.unit, (aim_var_4.from_goal ? _e108.x : _e108.y), (aim_var_4.from_goal ? _e89.y : _e89.x));
                    uint _e121 = sum(_e108.z, _e119);
                    uint _e122 = least_3;
                    uint _e123 = sum(_e121, _e122);
                    int _e126 = f_1;
                    uint _e130 = b_scratch[(aim_var_4.at + uint(_e126))];
                    if ((_e123 < _e130)) {
                        int _e134 = f_1;
                        b_scratch[(aim_var_4.at + uint(_e134))] = _e123;
                    }
                }
            }
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint guess_buf4_(S1_Aim aim_var_5, uint cell_18) {
    uint best_var_5 = 0u;
    int e_8 = 0;
    uint _e5 = distance_(aim_var_5.width, aim_var_5.unit, cell_18, aim_var_5.goal);
    best_var_5 = _e5;
    int e_end27_ = int(aim_var_5.count);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e36 = e_8;
            e_8 = (_e36 + 1);
        }
        loop_init_4 = false;
        int _e11 = e_8;
        if ((_e11 < e_end27_)) {
        } else {
            break;
        }
        {
            int _e15 = e_8;
            uvec4 _e17 = row_buf2_(aim_var_5.table, 2u, uint(_e15));
            uint _e24 = distance_(aim_var_5.width, aim_var_5.unit, cell_18, (aim_var_5.from_goal ? _e17.y : _e17.x));
            uint _e25 = best_var_5;
            int _e28 = e_8;
            uint _e32 = b_scratch[(aim_var_5.at + uint(_e28))];
            uint _e33 = sum(_e24, _e32);
            best_var_5 = min(_e25, _e33);
        }
    }
    uint _e38 = best_var_5;
    return _e38;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool link_is_on_buf5_(Planner p_24, uint row_var_2) {
    uint _e9 = b_scratch[p_24.ties];
    uvec4 _e13 = row_buf2_(_e9, 2u, (row_var_2 & 2147483647u));
    uint _e17 = b_scratch[((p_24.ties + 2u) + _e13.w)];
    return (_e17 != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint first_buf6_(uint table_6, uint list_8, uint key_var_2) {
    uint low_2 = 0u;
    uint high_2 = 0u;
    uint count_2 = b_cost[table_6];
    high_2 = count_2;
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
            uint _e26 = b_cost[((table_6 + 1u) + (4u * ((list_8 * count_2) + m)))];
            if ((_e26 < key_var_2)) {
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
NEMI_COMPUTE_GLSL(R"(bool free_buf7_(uint base_13, uint width_7, uint height_6, int x_4, int y_4) {
    if (((((x_4 < 0) || (y_4 < 0)) || (x_4 >= int(width_7))) || (y_4 >= int(height_6)))) {
        return false;
    }
    uint _e24 = b_cost[((base_13 + (uint(y_4) * width_7)) + uint(x_4))];
    return (_e24 != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool may_step_buf8_(uint base_14, uint width_8, uint height_7, int x_5, int y_5, int nx_2, int ny_2) {
    bool local_6 = false;
    bool _e7 = free_buf7_(base_14, width_8, height_7, nx_2, ny_2);
    if (!(_e7)) {
        return false;
    }
    if (((x_5 == nx_2) || (y_5 == ny_2))) {
        return true;
    }
    bool _e14 = free_buf7_(base_14, width_8, height_7, nx_2, y_5);
    if (_e14) {
        bool _e17 = free_buf7_(base_14, width_8, height_7, x_5, ny_2);
        local_6 = _e17;
    } else {
        local_6 = false;
    }
    bool _e19 = local_6;
    return _e19;
}

)"),
NEMI_COMPUTE_GLSL(R"(int after_buf9_(uint base_15, uint width_9, uint height_8, uint u_2, int k_16) {
    ivec2 _e5 = way(k_16);
    int x_6 = int((u_2 - width_9 * (u_2 / width_9)));
    int y_6 = int((u_2 / width_9));
    bool _e14 = may_step_buf8_(base_15, width_9, height_8, x_6, y_6, (x_6 + _e5.x), (y_6 + _e5.y));
    if (!(_e14)) {
        return -1;
    }
    return ((((y_6 + _e5.y) * int(width_9)) + x_6) + _e5.x);
}

)"),
NEMI_COMPUTE_GLSL(R"(Best best_buf10_(Planner p_25, uint cell_19) {
    uint least_4 = 0u;
    uint from_2 = 0u;
    uint flag_var_2 = 0u;
    int k_17 = 0;
    int j_9 = 0;
    uint _e2 = none();
    least_4 = _e2;
    uint _e4 = none();
    from_2 = _e4;
    uint _e12 = b_cost[(p_25.grid + cell_19)];
    if ((_e12 == 0u)) {
        uint _e15 = least_4;
        uint _e16 = from_2;
        uint _e17 = flag_var_2;
        return Best(_e15, _e16, _e17);
    }
    uint _e24 = b_scratch[(p_25.at + 3u)];
    bool forward = (_e24 != 0u);
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e64 = k_17;
            k_17 = (_e64 + 1);
        }
        loop_init_5 = false;
        int _e30 = k_17;
        if ((_e30 < 8)) {
        } else {
            break;
        }
        {
            int _e35 = k_17;
            int _e36 = after_buf9_(p_25.grid, p_25.width, p_25.height, cell_19, _e35);
            if ((_e36 < 0)) {
                continue;
            }
            uint entered = (forward ? cell_19 : uint(_e36));
            int k_29_ = k_17;
            uint _e47 = b_scratch[(p_25.costs + uint(_e36))];
            uint _e57 = b_cost[(p_25.grid + entered)];
            uint _e59 = sum(_e47, (((k_29_ >= 4) ? 14u : 10u) * _e57));
            uint _e60 = least_4;
            if ((_e59 < _e60)) {
                least_4 = _e59;
                from_2 = uint(_e36);
            }
        }
    }
    uint _e71 = b_scratch[(p_25.ties + 1u)];
    if ((_e71 != 0u)) {
        uint table_8 = b_scratch[p_25.ties];
        uint list_9 = (forward ? 1u : 0u);
        uint _e83 = b_cost[table_8];
        int j_end30_ = int(_e83);
        uint _e85 = first_buf6_(table_8, list_9, cell_19);
        j_9 = int(_e85);
        bool loop_init_6 = true;
        while(true) {
            if (!loop_init_6) {
                int _e119 = j_9;
                j_9 = (_e119 + 1);
            }
            loop_init_6 = false;
            int _e88 = j_9;
            if ((_e88 < j_end30_)) {
            } else {
                break;
            }
            {
                int _e90 = j_9;
                uvec4 _e92 = row_buf2_(table_8, list_9, uint(_e90));
                if ((_e92.x != cell_19)) {
                    break;
                }
                uint _e100 = b_cost[(p_25.grid + _e92.y)];
                if ((_e100 == 0u)) {
                    continue;
                }
                bool _e104 = link_is_on_buf5_(p_25, _e92.w);
                if (!(_e104)) {
                    continue;
                }
                uint _e111 = b_scratch[(p_25.costs + _e92.y)];
                uint _e113 = sum(_e111, _e92.z);
                uint _e114 = least_4;
                if ((_e113 < _e114)) {
                    least_4 = _e113;
                    from_2 = _e92.y;
                    uint _e117 = flag();
                    flag_var_2 = _e117;
                }
            }
        }
    }
    uint _e121 = least_4;
    uint _e122 = from_2;
    uint _e123 = flag_var_2;
    return Best(_e121, _e122, _e123);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    bool local_1 = false;
    uint n_1 = 1u;
    uint state = 1u;
    uint cell = 0u;
    int a = 0;
    Params params_1 = b_params;
    uint i_1 = id_3.x;
    if ((i_1 >= params_1.info.z)) {
        return;
    }
    Planner _e7 = planner(params_1, i_1);
    uint at_1 = (i_1 * params_1.caps.z);
    uint room_3 = params_1.caps.z;
    uint target = b_scratch[(_e7.at + 1u)];
    uint root_var = b_scratch[_e7.at];
    uint _e28 = b_scratch[(_e7.at + 3u)];
    bool forward_1 = (_e28 != 0u);
    uint all_ = b_scratch[(_e7.costs + target)];
    uint _e36 = none();
    if (!((all_ == _e36))) {
        uint _e45 = b_scratch[(_e7.news + target)];
        local_1 = (all_ != _e45);
    } else {
        local_1 = true;
    }
    bool _e48 = local_1;
    if (_e48) {
        b_results[i_1] = uvec4(all_, 0u, 0u, 0u);
        return;
    }
    cell = target;
    uint _e62 = cell;
    b_path[at_1] = _e62;
    while(true) {
        uint _e63 = cell;
        uint _e65 = n_1;
        if (((_e63 != root_var) && (_e65 <= _e7.count))) {
        } else {
            break;
        }
        {
            uint _e69 = cell;
            Best _e70 = best_buf10_(_e7, _e69);
            uint _e72 = none();
            if ((_e70.cell == _e72)) {
                n_1 = 0u;
                uint _e75 = state;
                state = (_e75 & 4u);
                break;
            }
            uint _e78 = n_1;
            if ((forward_1 && ((_e78 - 1u) < room_3))) {
                uint _e84 = n_1;
                uint _e90 = n_1;
                uint _e95 = b_path[((at_1 + _e90) - 1u)];
                b_path[((at_1 + _e84) - 1u)] = (_e95 | _e70.flag);
            }
            cell = _e70.cell;
            uint _e99 = n_1;
            if ((_e99 < room_3)) {
                uint _e102 = n_1;
                uint _e105 = cell;
                b_path[(at_1 + _e102)] = (_e105 | (forward_1 ? 0u : _e70.flag));
            } else {
                uint _e110 = state;
                state = (_e110 | 4u);
            }
            uint _e113 = n_1;
            n_1 = (_e113 + 1u);
        }
    }
    uint _e116 = n_1;
    if ((forward_1 && (_e116 <= room_3))) {
        uint _e119 = n_1;
        int a_end31_ = int((_e119 / 2u));
        bool loop_init_7 = true;
        while(true) {
            if (!loop_init_7) {
                int _e151 = a;
                a = (_e151 + 1);
            }
            loop_init_7 = false;
            int _e125 = a;
            if ((_e125 < a_end31_)) {
            } else {
                break;
            }
            {
                uint _e127 = n_1;
                int _e131 = a;
                uint b_4 = (((at_1 + _e127) - 1u) - uint(_e131));
                int _e135 = a;
                uint swapped = b_path[(at_1 + uint(_e135))];
                int _e141 = a;
                uint _e147 = b_path[b_4];
                b_path[(at_1 + uint(_e141))] = _e147;
                b_path[b_4] = swapped;
            }
        }
    }
    uint _e159 = n_1;
    uint _e163 = n_1;
    if ((((!(forward_1) && (params_1.extra.y != 0u)) && (_e159 > 2u)) && (_e163 <= room_3))) {
        uint _e167 = n_1;
        uint _e175 = ((params_1.extra.y - 1u) + i_1);
        uint _e182 = b_path[(at_1 + min((_e167 - 1u), (1u + (_e175 - 4u * (_e175 / 4u)))))];
        uint start = (_e182 & 2147483647u);
        uint _e195 = b_scratch[(_e7.at + 2u)];
        S1_Aim _e196 = aim_buf0_(_e7);
        uint _e197 = guess_buf4_(_e196, start);
        uint _e198 = sum(_e195, _e197);
        b_scratch[(_e7.at + 2u)] = _e198;
        b_scratch[(_e7.at + 1u)] = start;
        uint _e209 = b_scratch[(_e7.ties + 1u)];
        if ((_e209 != 0u)) {
            S1_Aim _e212 = aim_buf0_(_e7);
            weigh_buf3_(_e212);
        }
    }
    uint _e216 = n_1;
    uint _e217 = state;
    b_results[i_1] = uvec4(all_, 0u, _e216, _e217);
    return;
}

)")};

inline Kernel begin() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25}), 5};
}

inline Kernel change() {
    return {joined(kMetal, {0, 1, 2, 23, 3, 4, 6, 5, 24, 7, 8, 25, 9, 10, 11, 26, 13, 14, 27, 16, 17, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40}),
            joined(kGlsl, {0, 26, 27, 28, 29, 6, 7, 8, 9, 10, 11, 12, 13, 14, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49}), 4};
}

inline Kernel search() {
    return {joined(kMetal, {0, 1, 2, 3, 23, 4, 11, 41, 5, 9, 10, 7, 8, 24, 25, 6, 12, 13, 14, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59}),
            joined(kGlsl, {0, 50, 51, 52, 53, 6, 7, 8, 9, 10, 11, 12, 13, 14, 30, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75}), 4};
}

inline Kernel follow() {
    return {joined(kMetal, {0, 1, 2, 23, 3, 4, 5, 24, 7, 8, 25, 6, 9, 10, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71}),
            joined(kGlsl, {0, 50, 51, 76, 77, 6, 7, 8, 9, 10, 11, 12, 13, 30, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89}), 4};
}

} // namespace nemi::compute::grid_planner
