// Made by tools/fledge/shaders.py from brick_paths.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::brick_paths {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 parts;
    uint4 bricks;
    uint4 caps;
};

)"),
NEMI_MSL_SOURCE(R"(struct Parts {
    uint count;
    uint keys;
    uint first;
    uint kinds;
    uint costs;
    uint nodes;
    uint overs;
    uint ways;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Parts parts(Params params) {
    uint count = params.bricks.x;
    uint keys = params.parts.x + 3u;
    uint first = keys + (3u * count);
    uint kinds = (first + count) + 1u;
    uint nodes = kinds + (2u * count);
    uint overs = nodes + params.bricks.y;
    return Parts{count, keys, first, kinds, kinds + count, nodes, overs, (overs + params.bricks.y) + 1u};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint none() {
    return uint(4294967295u);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 cell_of(int3 brick_var, uint place_var) {
    return int3(brick_var.x * 8 + int(place_var & 7u), brick_var.y * 8 + int((place_var >> 3) & 7u), brick_var.z * 8 + int(place_var >> 6));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 way(int k) {
    int m = select(k + 1, k, k < 13);
    return int3((m % 3) - 1, ((m / 3) % 3) - 1, m / 9 - 1);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool same(int3 a, int3 b) {
    return ((a.x == b.x) && (a.y == b.y)) && (a.z == b.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 brick(int3 cell) {
    return int3(cell.x >> 3, cell.y >> 3, cell.z >> 3);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool brick_volume_before(int3 a, int3 b) {
    if (a.x != b.x) {
        return a.x < b.x;
    }
    if (a.y != b.y) {
        return a.y < b.y;
    }
    return a.z < b.z;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint place(int3 cell) {
    return uint(cell.x & 7) + (8u * (uint(cell.y & 7) + (8u * uint(cell.z & 7))));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint distance_(int3 a, int3 b) {
    int3 d = abs(a - b);
    int most = max(d.x, max(d.y, d.z));
    int least = min(d.x, min(d.y, d.z));
    int middle = d.x + d.y + d.z - most - least;
    return uint(17 * least + 14 * (middle - least) + 10 * (most - middle));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 corner_buf2(const device uint* words, uint at) {
    return int3(int(words[at]), int(words[at + 1u]), int(words[at + 2u]));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int find_buf3(const device uint* words, uint base, uint count, int3 key) {
    uint low = uint(0);
    uint high = count;
    while (low < high) {
        uint m = (low + high) / 2u;
        if (brick_volume_before(corner_buf2(words, base + (3u * m)), key)) {
            low = m + 1u;
        } else {
            high = m;
        }
    }
    if (low < count) {
        if (same(corner_buf2(words, base + (3u * low)), key)) {
            return int(low);
        }
    }
    return -1;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool inside_buf4(const device uint* words, int3 cell) {
    int3 low = corner_buf2(words, uint(0));
    int3 high = corner_buf2(words, uint(3));
    return (((((cell.x >= low.x) && (cell.y >= low.y)) && (cell.z >= low.z)) && (cell.x < high.x)) && (cell.y < high.y)) && (cell.z < high.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool solid_buf5(const device uint* words, int3 cell) {
    if (!inside_buf4(words, cell)) {
        return true;
    }
    uint count = words[7];
    int b = find_buf3(words, uint(8), count, brick(cell));
    if (b < 0) {
        return words[6] != 0u;
    }
    uint word = words[(8u + (3u * count)) + uint(b)];
    if ((word & 3u) != 2u) {
        return (word & 3u) == 1u;
    }
    uint k = place(cell);
    return ((words[((8u + (4u * count)) + (word >> 2)) + (k >> 5)] >> (k & 31u)) & 1u) != 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool may_step_buf6(const device uint* words, int3 cell, int3 d) {
    if (solid_buf5(words, cell + d)) {
        return false;
    }
    if (axes(d) == 1) {
        return true;
    }
    if (d.x != 0) {
        if (solid_buf5(words, cell + int3(d.x, 0, 0))) {
            return false;
        }
    }
    if (d.y != 0) {
        if (solid_buf5(words, cell + int3(0, d.y, 0))) {
            return false;
        }
    }
    if (d.z != 0) {
        if (solid_buf5(words, cell + int3(0, 0, d.z))) {
            return false;
        }
    }
    return true;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 pop_buf7(device uint4* heap, uint base, uint n) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint spread_buf8(const device uint* volume, device uint* scratch, device uint4* items, int3 brick_var, uint start, bool back, uint at, uint base, uint room, bool on) {
    uint n = uint(0);
    uint state = uint(0);
    for (int c = 0, c_end1 = select(0, 512, on); c < c_end1; c++) {
        scratch[at + uint(c)] = none();
    }
    if (on) {
        scratch[at + start] = uint(0);
        n = offer_buf1(items, base, room, n, uint4(0u, start, 0u, 0u));
    }
    while (n > 0u) {
        uint4 top = pop_buf7(items, base, n);
        n = n - 1u;
        if (top.x != scratch[at + top.y]) {
            continue;
        }
        int3 cell = cell_of(brick_var, top.y);
        for (int k = 0, k_end2 = 26; k < k_end2; k++) {
            int3 d = way(k);
            int3 next = cell + select(d, -d, back);
            if (!same(brick(next), brick_var)) {
                continue;
            }
            int3 from = select(cell, next, back);
            if (solid_buf5(volume, from)) {
                continue;
            }
            if (!may_step_buf6(volume, from, d)) {
                continue;
            }
            uint place_var = place(next);
            uint cost = top.x + length_(d);
            if (cost >= scratch[at + place_var]) {
                continue;
            }
            scratch[at + place_var] = cost;
            uint m = offer_buf1(items, base, room, n, uint4(cost, place_var, 0u, 0u));
            if (m == n) {
                state = uint(2);
            }
            n = m;
        }
    }
    return state;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* volume [[buffer(0)]], device uint* costs [[buffer(1)]], device uint* scratch [[buffer(2)]], device uint4* items [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint share = max(params.caps.z, 1u);
    if (i / share >= params.info.x) {
        return;
    }
    uint number = i / share + params.info.w;
    Parts p = parts(params);
    if (number >= p.count) {
        return;
    }
    int3 brick_var = corner_buf2(volume, p.keys + (3u * number));
    uint first = volume[p.first + number];
    uint count = volume[(p.first + number) + 1u] - first;
    bool walls = volume[p.kinds + number] == 2u;
    uint at = i * params.info.y;
    uint base = i * params.info.z;
    scratch[at] = volume[0];
    items[base] = uint4(0u, 0u, 0u, 0u);
    uint a = i % share;
    while (a < count) {
        uint start = volume[(p.nodes + first) + a] & 511u;
        spread_buf8(volume, scratch, items, brick_var, start, false, at, base, params.info.z, walls);
        int3 cell = cell_of(brick_var, start);
        for (int b = 0, b_end3 = int(count); b < b_end3; b++) {
            uint place_var = volume[(p.nodes + first) + uint(b)] & 511u;
            uint cost = distance_(cell, cell_of(brick_var, place_var));
            if (walls) {
                cost = scratch[at + place_var];
            }
            costs[(volume[p.costs + number] + (a * count)) + uint(b)] = cost;
        }
        a = a + share;
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct Query {
    uint cells;
    uint room;
    uint table;
    uint places;
    uint items;
    uint items_room;
    uint links;
    uint ends;
    uint edges;
    uint weights;
    int3 goal;
    uint hurry;
};

)"),
NEMI_MSL_SOURCE(R"(struct Seen {
    uint cells;
    uint items;
    uint state;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Parts parts(Params params) {
    uint count = params.bricks.x;
    uint keys = params.parts.x + 3u;
    uint first_var = keys + (3u * count);
    uint kinds = (first_var + count) + 1u;
    uint nodes = kinds + (2u * count);
    uint overs = nodes + params.bricks.y;
    return Parts{count, keys, first_var, kinds, kinds + count, nodes, overs, (overs + params.bricks.y) + 1u};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool before(int3 a, int3 b) {
    if (a.x != b.x) {
        return a.x < b.x;
    }
    if (a.y != b.y) {
        return a.y < b.y;
    }
    return a.z < b.z;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 words(int3 cell, uint last) {
    return uint4(uint(cell.x), uint(cell.y), uint(cell.z), last);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool overlap(int low, int high, int key) {
    return max(low, key * 8) < min(high, key * 8 + 8);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int entrance(int low, int high, int key, int way_var) {
    if (way_var > 0) {
        return key * 8 + 7;
    }
    if (way_var < 0) {
        return key * 8;
    }
    return (max(low, key * 8) + min(high, key * 8 + 8) - 1) >> 1;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool heap_before(uint4 a, uint4 b) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint links_none() {
    return uint(4294967295u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint sum(uint a, uint b) {
    return select(a + b, links_none(), (a + b) < a);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint hash(int3 cell, uint places) {
    return (((uint(cell.x) * 73856093u) ^ (uint(cell.y) * 19349663u)) ^ (uint(cell.z) * 83492791u)) % places;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint rank(Query q, uint cost, uint h) {
    if (q.hurry == 0u) {
        return cost + h;
    }
    return (cost + h) + (h >> q.hurry);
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
        if (!heap_before(item, other)) {
            break;
        }
        heap[base + k] = other;
        k = above;
    }
    heap[base + k] = item;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 corner_buf2(const device uint* words_var, uint at) {
    return int3(int(words_var[at]), int(words_var[at + 1u]), int(words_var[at + 2u]));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int find_buf3(const device uint* words_var, uint base, uint count, int3 key) {
    uint low = uint(0);
    uint high = count;
    while (low < high) {
        uint m = (low + high) / 2u;
        if (before(corner_buf2(words_var, base + (3u * m)), key)) {
            low = m + 1u;
        } else {
            high = m;
        }
    }
    if (low < count) {
        if (same(corner_buf2(words_var, base + (3u * low)), key)) {
            return int(low);
        }
    }
    return -1;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool inside_buf4(const device uint* words_var, int3 cell) {
    int3 low = corner_buf2(words_var, uint(0));
    int3 high = corner_buf2(words_var, uint(3));
    return (((((cell.x >= low.x) && (cell.y >= low.y)) && (cell.z >= low.z)) && (cell.x < high.x)) && (cell.y < high.y)) && (cell.z < high.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool solid_buf5(const device uint* words_var, int3 cell) {
    if (!inside_buf4(words_var, cell)) {
        return true;
    }
    uint count = words_var[7];
    int b = find_buf3(words_var, uint(8), count, brick(cell));
    if (b < 0) {
        return words_var[6] != 0u;
    }
    uint word = words_var[(8u + (3u * count)) + uint(b)];
    if ((word & 3u) != 2u) {
        return (word & 3u) == 1u;
    }
    uint k = place(cell);
    return ((words_var[((8u + (4u * count)) + (word >> 2)) + (k >> 5)] >> (k & 31u)) & 1u) != 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool may_step_buf6(const device uint* words_var, int3 cell, int3 d) {
    if (solid_buf5(words_var, cell + d)) {
        return false;
    }
    if (axes(d) == 1) {
        return true;
    }
    if (d.x != 0) {
        if (solid_buf5(words_var, cell + int3(d.x, 0, 0))) {
            return false;
        }
    }
    if (d.y != 0) {
        if (solid_buf5(words_var, cell + int3(0, d.y, 0))) {
            return false;
        }
    }
    if (d.z != 0) {
        if (solid_buf5(words_var, cell + int3(0, 0, d.z))) {
            return false;
        }
    }
    return true;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 pop_buf7(device uint4* heap, uint base, uint n) {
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
            if (heap_before(right, child)) {
                child = right;
                c = c + 1u;
            }
        }
        if (!heap_before(child, last)) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint walk_buf8(const device uint* volume, device uint* scratch, device uint4* items, int3 brick_var, int3 a, int3 b, uint at, uint before_var, uint base, uint room) {
    for (int c = 0, c_end1 = 512; c < c_end1; c++) {
        scratch[at + uint(c)] = none();
        scratch[before_var + uint(c)] = none();
    }
    uint state = uint(0);
    uint start = place(a);
    uint goal = place(b);
    uint first_var = distance_(a, b);
    scratch[at + start] = uint(0);
    uint n = offer_buf1(items, base, room, uint(0), uint4(first_var, first_var, start, 0u));
    while (n > 0u) {
        uint4 top = pop_buf7(items, base, n);
        n = n - 1u;
        uint u = top.z;
        uint here = scratch[at + u];
        if (top.x != (here + top.y)) {
            continue;
        }
        if (u == goal) {
            break;
        }
        int3 cell = cell_of(brick_var, u);
        if (solid_buf5(volume, cell)) {
            continue;
        }
        for (int k = 0, k_end2 = 26; k < k_end2; k++) {
            int3 d = way(k);
            int3 next = cell + d;
            if (!same(brick(next), brick_var)) {
                continue;
            }
            if (!may_step_buf6(volume, cell, d)) {
                continue;
            }
            uint place_var = place(next);
            uint cost = here + length_(d);
            if (cost >= scratch[at + place_var]) {
                continue;
            }
            scratch[at + place_var] = cost;
            scratch[before_var + place_var] = u;
            uint h = distance_(next, b);
            uint m = offer_buf1(items, base, room, n, uint4(cost + h, h, place_var, 0u));
            if (m == n) {
                state = uint(2);
            }
            n = m;
        }
    }
    return state;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 corner_buf9(device uint* words_var, uint at) {
    return int3(int(words_var[at]), int(words_var[at + 1u]), int(words_var[at + 2u]));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 cell_at_buf10(device uint* scratch, Query q, uint number) {
    return corner_buf9(scratch, q.cells + (7u * number));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 load_buf11(const device uint* words_var, uint k) {
    return uint4(words_var[k], words_var[k + 1u], words_var[k + 2u], words_var[k + 3u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 row_buf12(const device uint* words_var, uint table, uint list, uint j) {
    return load_buf11(words_var, (table + 1u) + (4u * ((list * words_var[table]) + j)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint guess_buf13(const device uint* volume, device uint* scratch, Query q, int3 cell) {
    uint best = distance_(cell, q.goal);
    for (int e = 0, e_end3 = int(q.edges); e < e_end3; e++) {
        int3 start = corner_buf2(volume, q.ends + (3u * row_buf12(volume, q.links, uint(2), uint(e)).x));
        best = min(best, sum(distance_(cell, start), scratch[q.weights + uint(e)]));
    }
    return best;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Seen go_buf14(const device uint* volume, device uint* scratch, device uint4* items, Query q, Seen seen, uint from, uint cost, int3 to, uint more, uint link) {
    uint next = sum(cost, more);
    if (next == none()) {
        return seen;
    }
    uint place_var = hash(to, q.places);
    uint number = none();
    for (int turn = 0, turn_end4 = int(q.places); turn < turn_end4; turn++) {
        uint there = scratch[q.table + place_var];
        if (there == 0u) {
            break;
        }
        if (same(cell_at_buf10(scratch, q, there - 1u), to)) {
            number = there - 1u;
            break;
        }
        place_var = place_var + 1u;
        if (place_var == q.places) {
            place_var = uint(0);
        }
    }
    uint cells = seen.cells;
    if (number == none()) {
        if ((cells >= q.room) || (scratch[q.table + place_var] != 0u)) {
            return Seen{cells, seen.items, seen.state | 16u};
        }
        number = cells;
        cells = cells + 1u;
        scratch[q.table + place_var] = cells;
        uint at = q.cells + (7u * number);
        scratch[at] = uint(to.x);
        scratch[at + 1u] = uint(to.y);
        scratch[at + 2u] = uint(to.z);
        scratch[at + 3u] = none();
        scratch[at + 6u] = guess_buf13(volume, scratch, q, to);
    }
    uint at = q.cells + (7u * number);
    if (next >= scratch[at + 3u]) {
        return Seen{cells, seen.items, seen.state};
    }
    scratch[at + 3u] = next;
    scratch[at + 4u] = from;
    scratch[at + 5u] = link;
    uint h = scratch[at + 6u];
    uint n = offer_buf1(items, q.items, q.items_room, seen.items, uint4(rank(q, next, h), h, number, 0u));
    return Seen{cells, n, seen.state | select(uint(0), uint(2), n == seen.items)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint first_buf15(const device uint* words_var, uint table, uint list, uint key) {
    uint count = words_var[table];
    uint low = uint(0);
    uint high = count;
    while (low < high) {
        uint m = (low + high) / 2u;
        if (words_var[(table + 1u) + (4u * ((list * count) + m))] < key) {
            low = m + 1u;
        } else {
            high = m;
        }
    }
    return low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint crossing_buf16(const device uint* volume, device uint* scratch, Parts p, int number, uint list, uint place_var) {
    if (number >= 0) {
        uint first_var = volume[p.first + uint(number)];
        uint count = volume[(p.first + uint(number)) + 1u] - first_var;
        uint low = uint(0);
        uint high = count;
        while (low < high) {
            uint m = (low + high) / 2u;
            if ((volume[(p.nodes + first_var) + m] & 511u) < place_var) {
                low = m + 1u;
            } else {
                high = m;
            }
        }
        if (low < count) {
            if ((volume[(p.nodes + first_var) + low] & 511u) == place_var) {
                return low;
            }
        }
        return none();
    }
    uint last = none();
    uint n = uint(0);
    for (int t = 0, t_end5 = int(scratch[list]); t < t_end5; t++) {
        uint other = scratch[(list + 1u) + (2u * uint(t))];
        if (other == last) {
            continue;
        }
        if (other == place_var) {
            return n;
        }
        last = other;
        n = n + 1u;
    }
    return none();
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_free_buf17(const device uint* volume, int3 key) {
    if (volume[6] != 0u) {
        return false;
    }
    int3 low = corner_buf2(volume, uint(0));
    int3 high = corner_buf2(volume, uint(3));
    return (overlap(low.x, high.x, key.x) && overlap(low.y, high.y, key.y)) && overlap(low.z, high.z, key.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void list_crossings_buf18(const device uint* volume, device uint* scratch, int3 brick_var, uint at) {
    int3 low = corner_buf2(volume, uint(0));
    int3 high = corner_buf2(volume, uint(3));
    uint n = uint(0);
    for (int k = 0, k_end6 = 26; k < k_end6; k++) {
        int3 d = way(k);
        bool open = true;
        for (int z = min(0, d.z), z_end7 = (max(0, d.z) + 1); z < z_end7; z++) {
            for (int y = min(0, d.y), y_end8 = (max(0, d.y) + 1); y < y_end8; y++) {
                for (int x = min(0, d.x), x_end9 = (max(0, d.x) + 1); x < x_end9; x++) {
                    if (!is_free_buf17(volume, brick_var + int3(x, y, z))) {
                        open = false;
                    }
                }
            }
        }
        if (!open) {
            continue;
        }
        int3 cell = int3(entrance(low.x, high.x, brick_var.x, d.x), entrance(low.y, high.y, brick_var.y, d.y), entrance(low.z, high.z, brick_var.z, d.z));
        uint place_var = place(cell);
        uint to = (at + 1u) + (2u * n);
        while (to > (at + 1u)) {
            uint other = scratch[to - 2u];
            if ((place_var > other) || ((place_var == other) && (!before(d, way(int(scratch[to - 1u])))))) {
                break;
            }
            scratch[to] = other;
            scratch[to + 1u] = scratch[to - 1u];
            to = to - 2u;
        }
        scratch[to] = place_var;
        scratch[to + 1u] = uint(k);
        n = n + 1u;
    }
    scratch[at] = n;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void weigh_buf19(const device uint* volume, device uint* scratch, Query q) {
    for (int e = 0, e_end10 = int(q.edges); e < e_end10; e++) {
        uint4 link = row_buf12(volume, q.links, uint(2), uint(e));
        scratch[q.weights + uint(e)] = sum(link.z, distance_(corner_buf2(volume, q.ends + (3u * link.y)), q.goal));
        scratch[(q.weights + q.edges) + uint(e)] = uint(0);
    }
    for (int turn = 0, turn_end11 = int(q.edges); turn < turn_end11; turn++) {
        uint best = q.edges;
        uint least = none();
        for (int e = 0, e_end12 = int(q.edges); e < e_end12; e++) {
            if ((scratch[(q.weights + q.edges) + uint(e)] != 0u) || (scratch[q.weights + uint(e)] >= least)) {
                continue;
            }
            least = scratch[q.weights + uint(e)];
            best = uint(e);
        }
        if (best == q.edges) {
            break;
        }
        scratch[(q.weights + q.edges) + best] = uint(1);
        int3 start = corner_buf2(volume, q.ends + (3u * row_buf12(volume, q.links, uint(2), best).x));
        for (int f = 0, f_end13 = int(q.edges); f < f_end13; f++) {
            if (scratch[(q.weights + q.edges) + uint(f)] != 0u) {
                continue;
            }
            uint4 link = row_buf12(volume, q.links, uint(2), uint(f));
            uint between = distance_(corner_buf2(volume, q.ends + (3u * link.y)), start);
            uint sum_var = sum(sum(link.z, between), least);
            if (sum_var < scratch[q.weights + uint(f)]) {
                scratch[q.weights + uint(f)] = sum_var;
            }
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint spread_buf20(const device uint* volume, device uint* scratch, device uint4* items, int3 brick_var, uint start, bool back, uint at, uint base, uint room, bool on) {
    uint n = uint(0);
    uint state = uint(0);
    for (int c = 0, c_end14 = select(0, 512, on); c < c_end14; c++) {
        scratch[at + uint(c)] = none();
    }
    if (on) {
        scratch[at + start] = uint(0);
        n = offer_buf1(items, base, room, n, uint4(0u, start, 0u, 0u));
    }
    while (n > 0u) {
        uint4 top = pop_buf7(items, base, n);
        n = n - 1u;
        if (top.x != scratch[at + top.y]) {
            continue;
        }
        int3 cell = cell_of(brick_var, top.y);
        for (int k = 0, k_end15 = 26; k < k_end15; k++) {
            int3 d = way(k);
            int3 next = cell + select(d, -d, back);
            if (!same(brick(next), brick_var)) {
                continue;
            }
            int3 from = select(cell, next, back);
            if (solid_buf5(volume, from)) {
                continue;
            }
            if (!may_step_buf6(volume, from, d)) {
                continue;
            }
            uint place_var = place(next);
            uint cost = top.x + length_(d);
            if (cost >= scratch[at + place_var]) {
                continue;
            }
            scratch[at + place_var] = cost;
            uint m = offer_buf1(items, base, room, n, uint4(cost, place_var, 0u, 0u));
            if (m == n) {
                state = uint(2);
            }
            n = m;
        }
    }
    return state;
}

)"),
NEMI_MSL_SOURCE((R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* volume [[buffer(0)]], const device uint* costs [[buffer(1)]], const device uint4* queries [[buffer(2)]], device uint* scratch [[buffer(3)]], device uint4* items [[buffer(4)]], device uint4* results [[buffer(5)]], device uint4* path [[buffer(6)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    Parts p = parts(params);
    uint own = i * params.info.y;
    uint table = own + (7u * params.caps.x);
    uint from_start = table + params.caps.y;
    uint to_goal = (from_start + params.caps.z) + 1u;
    uint within = to_goal + params.caps.z;
    uint before_var = within + 512u;
    uint lists = before_var + 512u;
    uint weights = lists + 192u;
    uint base = i * params.info.z;
    uint items_room = params.info.z;
    uint at = i * params.info.w;
    uint room = params.info.w;
    uint4 first_var = queries[2u * i];
    uint4 second = queries[(2u * i) + 1u];
    scratch[own] = (volume[0] ^ costs[0]) ^ first_var.x;
    items[base] = second;
    results[2u * i] = uint4(0u, 0u, 0u, 0u);
    path[at] = first_var;
    uint edges = uint(0);
    if (params.parts.w != 0u) {
        edges = volume[params.parts.z];
    }
    uint chain = weights + (2u * edges);
    int3 start = int3(int(first_var.x), int(first_var.y), int(first_var.z));
    int3 goal = int3(int(second.x), int(second.y), int(second.z));
    if (solid_buf5(volume, start) || solid_buf5(volume, goal)) {
        results[2u * i] = uint4(0u, 0u, 0u, 8u);
        results[(2u * i) + 1u] = uint4(0u, 0u, 0u, 0u);
        return;
    }
    if (same(start, goal)) {
        path[at] = words(start, uint(0));
        results[2u * i] = uint4(1u, 0u, 1u, 0u);
        results[(2u * i) + 1u] = uint4(0u, 1u, 0u, 0u);
        return;
    }
    Query q = Query{own, params.caps.x, table, params.caps.y, base, items_room, params.parts.z, params.parts.y, edges, weights, goal, second.w};
    for (int c = 0, c_end16 = int(q.places); c < c_end16; c++) {
        scratch[table + uint(c)] = uint(0);
    }
    int3 start_brick = brick(start);
    int3 goal_brick = brick(goal);
    int start_number = find_buf3(volume, p.keys, p.count, start_brick);
    int goal_number = find_buf3(volume, p.keys, p.count, goal_brick);
    bool start_walls = false;
    bool goal_walls = false;
    if (start_number < 0) {
        list_crossings_buf18(volume, scratch, start_brick, lists);
    } else {
        start_walls = volume[p.kinds + uint(start_number)] == 2u;
    }
    if (goal_number < 0) {
        list_crossings_buf18(volume, scratch, goal_brick, lists + 64u);
    } else {
        goal_walls = volume[p.kinds + uint(goal_number)] == 2u;
    }
    bool goal_crosses = crossing_buf16(volume, scratch, p, goal_number, lists + 64u, place(goal)) != none();
    uint state = uint(0);
    if (start_walls) {
        state = state | spread_buf20(volume, scratch, items, start_brick, place(start), false, within, base, items_room, true);
        uint node = volume[p.first + uint(start_number)];
        uint count = volume[(p.first + uint(start_number)) + 1u] - node;
        if (count > params.caps.z) {
            state = state | 32u;
        } else {
            for (int j = 0, j_end17 = int(count); j < j_end17; j++) {
                scratch[from_start + uint(j)] = scratch[within + (volume[(p.nodes + node) + uint(j)] & 511u)];
            }
        }
        scratch[from_start + params.caps.z] = none();
        if (same(start_brick, goal_brick)) {
            scratch[from_start + params.caps.z] = scratch[within + place(goal)];
        }
    }
    if (goal_walls) {
        state = state | spread_buf20(volume, scratch, items, goal_brick, place(goal), true, within, base, items_room, true);
        uint node = volume[p.first + uint(goal_number)];
        uint count = volume[(p.first + uint(goal_number)) + 1u] - node;
        if (count > params.caps.z) {
            state = state | 32u;
        } else {
            for (int j = 0, j_end18 = int(count); j < j_end18; j++) {
                scratch[to_goal + uint(j)] = scratch[within + (volume[(p.nodes + node) + uint(j)] & 511u)];
            }
        }
    }
    weigh_buf19(volume, scratch, q);
    Seen seen = Seen{uint(0), uint(0), state};
    if (state == 0u) {
        uint h = guess_buf13(volume, scratch, q, start);
        scratch[table + hash(start, q.places)] = uint(1);
        scratch[own] = first_var.x;
        scratch[own + 1u] = first_var.y;
        scratch[own + 2u] = first_var.z;
        scratch[own + 3u] = uint(0);
        scratch[own + 4u] = none();
        scratch[own + 5u] = uint(0);
        scratch[own + 6u] = h;
        seen = Seen{uint(1), offer_buf1(items, base, items_room, uint(0), uint4(rank(q, uint(0), h), h, 0u, 0u)), uint(0)};
    }
    uint settled = uint(0);
    uint end = none();
    while (seen.items > 0u) {
        uint4 top = pop_buf7(items, base, seen.items);
        seen = Seen{seen.cells, seen.items - 1u, seen.state};
        uint u = top.z;
        uint here = scratch[(own + (7u * u)) + 3u];
        if (top.x != rank(q, here, top.y)) {
            continue;
        }
        int3 cell = cell_at_buf10(scratch, q, u);
        if (same(cell, goal)) {
            end = u;
            break;
        }
        settled = settled + 1u;
        if (settled > first_var.w) {
            break;
        }
        int3 brick_var = brick(cell);
        int number = find_buf3(volume, p.keys, p.count, brick_var);
        uint list = lists + 128u;
        if (number < 0) {
            if (same(brick_var, start_brick)) {
                list = lists;
            } else if (same(brick_var, goal_brick)) {
                list = lists + 64u;
            } else {
                list_crossings_buf18(volume, scratch, brick_var, list);
            }
        }
        uint place_var = place(cell);
        uint own_crossing = crossing_buf16(volume, scratch, p, number, list, place_var);
        if ((u != 0u) && (own_crossing == none())) {
            continue;
        }
        if (number >= 0) {
            uint node = volume[p.first + uint(number)];
            uint count = volume[(p.first + uint(number)) + 1u] - node;
            for (int j = 0, j_end19 = int(count); j < j_end19; j++) {
                if (uint(j) == own_crossing) {
                    continue;
                }
                int3 to = cell_of(brick_var, volume[(p.nodes + node) + uint(j)] & 511u);
                uint cost = uint(0);
                if (u != 0u) {
                    cost = costs[(volume[p.costs + uint(number)] + (own_crossing * count)) + uint(j)];
                } else if (start_walls) {
                    cost = scratch[from_start + uint(j)];
                } else {
                    cost = distance_(start, to);
                }
                seen = go_buf14(volume, scratch, items, q, seen, u, here, to, cost, uint(0));
            }
        } else {
            uint last = none();
            uint n = uint(0);
            for (int t = 0, t_end20 = int(scratch[list]); t < t_end20; t++) {
                uint other = scratch[(list + 1u) + (2u * uint(t))];
                if (other == last) {
                    continue;
                }
                last = other;
                if (n != own_crossing) {
                    int3 to = cell_of(brick_var, other);
                    seen = go_buf14(volume, scratch, items, q, seen, u, here, to, distance_(cell, to), uint(0));
                }
                n = n + 1u;
            }
        }
        if ((!goal_crosses) && same(brick_var, goal_brick)) {
            uint cost = distance_(cell, goal);
            if (u == 0u) {
                if (start_walls) {
                    cost = scratch[from_start + params.caps.z];
                }
            } else if (goal_walls) {
                cost = scratch[to_goal + own_crossing];
            }
            seen = go_buf14(volume, scratch, items, q, seen, u, here, goal, cost, uint(0));
        }
        if (own_crossing == none()) {
            continue;
        }
        if (number >= 0) {
            uint node = volume[p.first + uint(number)] + own_crossing;
            for (int w = int(volume[p.overs + node]), w_end21 = int(volume[(p.overs + node) + 1u]); w < w_end21; w++) {
                uint way_var = p.ways + (4u * uint(w));
                seen = go_buf14(volume, scratch, items, q, seen, u, here, corner_buf2(volume, way_var), volume[way_var + 3u], uint(0));
            }
            uint ends = volume[p.nodes + node] >> 9;
            if ((edges != 0u) && (ends != 0u)) {
                for (int j = int(first_buf15(volume, q.links, uint(0), ends - 1u)), j_end22 = int(edges); j < j_end22; j++) {
                    uint4 link = row_buf12(volume, q.links, uint(0), uint(j));
                    if (link.x != (ends - 1u)) {
                        break;
                    }
                    if ((link.w & flag()) != 0u) {
                        continue;
                    }
                    int3 to = corner_buf2(volume, q.ends + (3u * link.y));
                    if (solid_buf5(volume, to)) {
                        continue;
                    }
                    uint which = row_buf12(volume, q.links, uint(2), link.w & 2147483647u).w;
                    seen = go_buf14(volume, scratch, items, q, seen, u, here, to, link.z, which + 1u);
                }
            }
        } else {
            for (int t = 0, t_end23 = int(scratch[list]); t < t_end23; t++) {
                if (scratch[(list + 1u) + (2u * uint(t))] != place_var) {
                    continue;
                }
                int3 d = way(int(scratch[(list + 2u) + (2u * uint(t))]));
                seen = go_buf14(volume, scratch, items, q, seen, u, here, cell + d, length_(d), uint(0));
            }
        }
    }
    state = seen.state;
    if (end == none()) {
        results[2u * i] = uint4(0u, settled, 0u, state);
        results[(2u * i) + 1u] = uint4(0u, 0u, seen.cells, 0u);
        return;
    }
    uint crossings = uint(0);
    uint c = end;
    while (c != none()) {
        scratch[chain + crossings] = c;
        crossings = crossings + 1u;
        c = scratch[(own + (7u * c)) + 4u];
    }
    path[at] = words(start, uint(0));
    uint length__var = uint(1);
    uint t = crossings - 1u;
    while (t > 0u) {
        int3 cell = cell_at_buf10(scratch, q, scratch[chain + t]);
        uint next = scratch[(chain + t) - 1u];
        int3 to = cell_at_buf10(scratch, q, next);
        uint link = scratch[(own + (7u * next)) + 5u];
        t = t - 1u;
        int3 brick_var = brick(cell);
        if ((link != 0u) || (!same(brick(to), brick_var))) {
            if (length__var < room) {
                path[at + length__var] = words(to, link);
            }
            length__var = length__var + 1u;
            continue;
        }
        int number = find_buf3(volume, p.keys, p.count, brick_var);
        bool walls = false;
        if (number >= 0) {
            walls = volume[p.kinds + uint(number)] != 1u;
        }
        if (!walls) {
            while (!same(cell, to)) {
                cell = cell + clamp(to - cell, int3(-1), int3(1));
                if (length__var < room) {
                    path[at + length__var] = words(cell, uint(0));
                }
                length__var = length__var + 1u;
            }
            continue;
        }
        state = state | walk_buf8(volume, scratch, items, brick_var, cell, to, within, before_var, base, items_room);
        uint first_place = place(cell);
        uint last_place = place(to);
        uint count = uint(0);
        uint w = last_place;
        while ((w != first_place) && (w != none())) {
            count = count + 1u;
            w = scratch[before_var + w];
        }
        length__var = length__var + count;
        uint k = length__var;
        w = last_place;
)"
R"(        while ((w != first_place) && (w != none())) {
            k = k - 1u;
            if (k < room) {
                path[at + k] = words(cell_of(brick_var, w), uint(0));
            }
            w = scratch[before_var + w];
        }
    }
    if (length__var > room) {
        state = state | 4u;
    }
    results[2u * i] = uint4(1u, settled, length__var, state);
    results[(2u * i) + 1u] = uint4(scratch[(own + (7u * end)) + 3u], crossings, seen.cells, 0u);
}

)"))};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    uvec4 parts;
    uvec4 bricks;
    uvec4 caps;
};
struct Parts {
    uint count;
    uint keys;
    uint first;
    uint kinds;
    uint costs;
    uint nodes;
    uint overs;
    uint ways;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_volume[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_costs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_scratch[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uvec4 b_items[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(Parts parts(Params params) {
    uint count_6 = params.bricks.x;
    uint keys = (params.parts.x + 3u);
    uint first_var = (keys + (3u * count_6));
    uint kinds = ((first_var + count_6) + 1u);
    uint nodes = (kinds + (2u * count_6));
    uint overs = (nodes + params.bricks.y);
    return Parts(count_6, keys, first_var, kinds, (kinds + count_6), nodes, overs, ((overs + params.bricks.y) + 1u));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint none() {
    return 4294967295u;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool before(uvec4 a_1, uvec4 b_1) {
    if ((a_1.x != b_1.x)) {
        return (a_1.x < b_1.x);
    }
    if ((a_1.y != b_1.y)) {
        return (a_1.y < b_1.y);
    }
    if ((a_1.z != b_1.z)) {
        return (a_1.z < b_1.z);
    }
    return (a_1.w < b_1.w);
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 cell_of(ivec3 brick_var, uint place_var) {
    return ivec3(((brick_var.x * 8) + int((place_var & 7u))), ((brick_var.y * 8) + int(((place_var >> 3u) & 7u))), ((brick_var.z * 8) + int((place_var >> 6u))));
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 way(int k_1) {
    int m = ((k_1 < 13) ? k_1 : (k_1 + 1));
    int _e11 = (m / 3);
    return ivec3(((m - 3 * (m / 3)) - 1), ((_e11 - 3 * (_e11 / 3)) - 1), ((m / 9) - 1));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool same(ivec3 a_2, ivec3 b_2) {
    return (((a_2.x == b_2.x) && (a_2.y == b_2.y)) && (a_2.z == b_2.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 brick(ivec3 cell_2) {
    return ivec3((cell_2.x >> 3u), (cell_2.y >> 3u), (cell_2.z >> 3u));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool brick_volume_before(ivec3 a_3, ivec3 b_3) {
    if ((a_3.x != b_3.x)) {
        return (a_3.x < b_3.x);
    }
    if ((a_3.y != b_3.y)) {
        return (a_3.y < b_3.y);
    }
    return (a_3.z < b_3.z);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint place(ivec3 cell_3) {
    return (uint((cell_3.x & 7)) + (8u * (uint((cell_3.y & 7)) + (8u * uint((cell_3.z & 7))))));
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
NEMI_COMPUTE_GLSL(R"(uint distance_(ivec3 a_4, ivec3 b_4) {
    ivec3 d_4 = abs((a_4 - b_4));
    int most = max(d_4.x, max(d_4.y, d_4.z));
    int least_1 = min(d_4.x, min(d_4.y, d_4.z));
    int middle = ((((d_4.x + d_4.y) + d_4.z) - most) - least_1);
    return uint((((17 * least_1) + (14 * (middle - least_1))) + (10 * (most - middle))));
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
NEMI_COMPUTE_GLSL(R"(ivec3 corner_buf2_(uint at) {
    uint _e3 = b_volume[at];
    uint _e9 = b_volume[(at + 1u)];
    uint _e15 = b_volume[(at + 2u)];
    return ivec3(int(_e3), int(_e9), int(_e15));
}

)"),
NEMI_COMPUTE_GLSL(R"(int find_buf3_(uint base_2, uint count_4, ivec3 key) {
    uint low = 0u;
    uint high = 0u;
    high = count_4;
    while(true) {
        uint _e6 = low;
        uint _e7 = high;
        if ((_e6 < _e7)) {
        } else {
            break;
        }
        {
            uint _e9 = low;
            uint _e10 = high;
            uint m_1 = ((_e9 + _e10) / 2u);
            ivec3 _e17 = corner_buf2_((base_2 + (3u * m_1)));
            bool _e18 = brick_volume_before(_e17, key);
            if (_e18) {
                low = (m_1 + 1u);
            } else {
                high = m_1;
            }
        }
    }
    uint _e21 = low;
    if ((_e21 < count_4)) {
        uint _e24 = low;
        ivec3 _e27 = corner_buf2_((base_2 + (3u * _e24)));
        bool _e28 = same(_e27, key);
        if (_e28) {
            uint _e29 = low;
            return int(_e29);
        }
    }
    return -1;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool inside_buf4_(ivec3 cell_4) {
    ivec3 _e2 = corner_buf2_(0u);
    ivec3 _e4 = corner_buf2_(3u);
    return ((((((cell_4.x >= _e2.x) && (cell_4.y >= _e2.y)) && (cell_4.z >= _e2.z)) && (cell_4.x < _e4.x)) && (cell_4.y < _e4.y)) && (cell_4.z < _e4.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool solid_buf5_(ivec3 cell_5) {
    bool _e1 = inside_buf4_(cell_5);
    if (!(_e1)) {
        return true;
    }
    uint count_7 = b_volume[7];
    ivec3 _e8 = brick(cell_5);
    int _e9 = find_buf3_(8u, count_7, _e8);
    if ((_e9 < 0)) {
        uint _e14 = b_volume[6];
        return (_e14 != 0u);
    }
    uint word = b_volume[((8u + (3u * count_7)) + uint(_e9))];
    if (((word & 3u) != 2u)) {
        return ((word & 3u) == 1u);
    }
    uint _e34 = place(cell_5);
    uint _e47 = b_volume[(((8u + (4u * count_7)) + (word >> 2u)) + (_e34 >> 5u))];
    return (((_e47 >> uint((_e34 & 31u))) & 1u) != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool may_step_buf6_(ivec3 cell_6, ivec3 d_2) {
    bool _e3 = solid_buf5_((cell_6 + d_2));
    if (_e3) {
        return false;
    }
    int _e5 = axes(d_2);
    if ((_e5 == 1)) {
        return true;
    }
    if ((d_2.x != 0)) {
        bool _e17 = solid_buf5_((cell_6 + ivec3(d_2.x, 0, 0)));
        if (_e17) {
            return false;
        }
    }
    if ((d_2.y != 0)) {
        bool _e27 = solid_buf5_((cell_6 + ivec3(0, d_2.y, 0)));
        if (_e27) {
            return false;
        }
    }
    if ((d_2.z != 0)) {
        bool _e37 = solid_buf5_((cell_6 + ivec3(0, 0, d_2.z)));
        if (_e37) {
            return false;
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 pop_buf7_(uint base_3, uint n_3) {
    uint k_3 = 0u;
    uint c_2 = 0u;
    uvec4 child = uvec4(0u);
    uvec4 top = b_items[base_3];
    uint left = (n_3 - 1u);
    uvec4 last_3 = b_items[(base_3 + left)];
    while(true) {
        if (true) {
        } else {
            break;
        }
        {
            uint _e15 = k_3;
            c_2 = ((2u * _e15) + 1u);
            uint _e20 = c_2;
            if ((_e20 >= left)) {
                break;
            }
            uint _e23 = c_2;
            uvec4 _e26 = b_items[(base_3 + _e23)];
            child = _e26;
            uint _e28 = c_2;
            if (((_e28 + 1u) < left)) {
                uint _e33 = c_2;
                uvec4 right = b_items[((base_3 + _e33) + 1u)];
                uvec4 _e39 = child;
                bool _e40 = before(right, _e39);
                if (_e40) {
                    child = right;
                    uint _e41 = c_2;
                    c_2 = (_e41 + 1u);
                }
            }
            uvec4 _e44 = child;
            bool _e45 = before(_e44, last_3);
            if (!(_e45)) {
                break;
            }
            uint _e48 = k_3;
            uvec4 _e51 = child;
            b_items[(base_3 + _e48)] = _e51;
            uint _e52 = c_2;
            k_3 = _e52;
        }
    }
    if ((left > 0u)) {
        uint _e56 = k_3;
        b_items[(base_3 + _e56)] = last_3;
    }
    return top;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint spread_buf8_(ivec3 brick_var_1, uint start, bool back, uint at_1, uint base_4, uint room_1, bool on) {
    uint n_4 = 0u;
    uint state_1 = 0u;
    int c_3 = 0;
    int k_4 = 0;
    int c_end1_ = (on ? 512 : 0);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e25 = c_3;
            c_3 = (_e25 + 1);
        }
        loop_init = false;
        int _e16 = c_3;
        if ((_e16 < c_end1_)) {
        } else {
            break;
        }
        {
            int _e19 = c_3;
            uint _e23 = none();
            b_scratch[(at_1 + uint(_e19))] = _e23;
        }
    }
    if (on) {
        b_scratch[(at_1 + start)] = 0u;
        uint _e31 = n_4;
        uint _e36 = offer_buf1_(base_4, room_1, _e31, uvec4(0u, start, 0u, 0u));
        n_4 = _e36;
    }
    while(true) {
        uint _e37 = n_4;
        if ((_e37 > 0u)) {
        } else {
            break;
        }
        {
            uint _e40 = n_4;
            uvec4 _e41 = pop_buf7_(base_4, _e40);
            uint _e42 = n_4;
            n_4 = (_e42 - 1u);
            uint _e50 = b_scratch[(at_1 + _e41.y)];
            if ((_e41.x != _e50)) {
                continue;
            }
            ivec3 _e53 = cell_of(brick_var_1, _e41.y);
            k_4 = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e92 = k_4;
                    k_4 = (_e92 + 1);
                }
                loop_init_1 = false;
                int _e57 = k_4;
                if ((_e57 < 26)) {
                } else {
                    break;
                }
                {
                    int _e59 = k_4;
                    ivec3 _e60 = way(_e59);
                    ivec3 next = (_e53 + (back ? -(_e60) : _e60));
                    ivec3 _e64 = brick(next);
                    bool _e65 = same(_e64, brick_var_1);
                    if (!(_e65)) {
                        continue;
                    }
                    ivec3 from_1 = (back ? next : _e53);
                    bool _e68 = solid_buf5_(from_1);
                    if (_e68) {
                        continue;
                    }
                    bool _e69 = may_step_buf6_(from_1, _e60);
                    if (!(_e69)) {
                        continue;
                    }
                    uint _e71 = place(next);
                    uint _e73 = length_(_e60);
                    uint cost_5 = (_e41.x + _e73);
                    uint _e78 = b_scratch[(at_1 + _e71)];
                    if ((cost_5 >= _e78)) {
                        continue;
                    }
                    b_scratch[(at_1 + _e71)] = cost_5;
                    uint _e83 = n_4;
                    uint _e87 = offer_buf1_(base_4, room_1, _e83, uvec4(cost_5, _e71, 0u, 0u));
                    uint _e88 = n_4;
                    if ((_e87 == _e88)) {
                        state_1 = 2u;
                    }
                    n_4 = _e87;
                }
            }
        }
    }
    uint _e94 = state_1;
    return _e94;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint a = 0u;
    int b = 0;
    uint cost = 0u;
    Params params_1 = b_params;
    uint i = id.x;
    uint share = max(params_1.caps.z, 1u);
    if (((i / share) >= params_1.info.x)) {
        return;
    }
    uint number_3 = ((i / share) + params_1.info.w);
    Parts _e16 = parts(params_1);
    if ((number_3 >= _e16.count)) {
        return;
    }
    ivec3 _e23 = corner_buf2_((_e16.keys + (3u * number_3)));
    uint first_var_1 = b_volume[(_e16.first + number_3)];
    uint _e35 = b_volume[((_e16.first + number_3) + 1u)];
    uint count_8 = (_e35 - first_var_1);
    uint _e41 = b_volume[(_e16.kinds + number_3)];
    bool walls_1 = (_e41 == 2u);
    uint at_7 = (i * params_1.info.y);
    uint base_11 = (i * params_1.info.z);
    uint _e54 = b_volume[0];
    b_scratch[at_7] = _e54;
    b_items[base_11] = uvec4(0u, 0u, 0u, 0u);
    a = (i - share * (i / share));
    while(true) {
        uint _e64 = a;
        if ((_e64 < count_8)) {
        } else {
            break;
        }
        {
            uint _e69 = a;
            uint _e72 = b_volume[((_e16.nodes + first_var_1) + _e69)];
            uint start_2 = (_e72 & 511u);
            uint _e78 = spread_buf8_(_e23, start_2, false, at_7, base_11, params_1.info.z, walls_1);
            ivec3 _e79 = cell_of(_e23, start_2);
            int b_end3_ = int(count_8);
            b = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e117 = b;
                    b = (_e117 + 1);
                }
                loop_init_2 = false;
                int _e83 = b;
                if ((_e83 < b_end3_)) {
                } else {
                    break;
                }
                {
                    int _e88 = b;
                    uint _e92 = b_volume[((_e16.nodes + first_var_1) + uint(_e88))];
                    uint place_var_3 = (_e92 & 511u);
                    ivec3 _e95 = cell_of(_e23, place_var_3);
                    uint _e96 = distance_(_e79, _e95);
                    cost = _e96;
                    if (walls_1) {
                        uint _e101 = b_scratch[(at_7 + place_var_3)];
                        cost = _e101;
                    }
                    uint _e107 = b_volume[(_e16.costs + number_3)];
                    uint _e108 = a;
                    int _e111 = b;
                    uint _e115 = cost;
                    b_costs[((_e107 + (_e108 * count_8)) + uint(_e111))] = _e115;
                }
            }
            uint _e119 = a;
            a = (_e119 + share);
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    uvec4 parts;
    uvec4 bricks;
    uvec4 caps;
};
struct Parts {
    uint count;
    uint keys;
    uint first;
    uint kinds;
    uint costs;
    uint nodes;
    uint overs;
    uint ways;
};
struct Query {
    uint cells;
    uint room;
    uint table;
    uint places;
    uint items;
    uint items_room;
    uint links;
    uint ends;
    uint edges;
    uint weights;
    ivec3 goal;
    uint hurry;
};
struct Seen {
    uint cells;
    uint items;
    uint state;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_volume[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_costs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uvec4 b_queries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_scratch[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { uvec4 b_items[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) buffer Block5 { uvec4 b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 6) buffer Block6 { uvec4 b_path[]; };

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 words(ivec3 cell_7, uint last_1) {
    return uvec4(uint(cell_7.x), uint(cell_7.y), uint(cell_7.z), last_1);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool overlap(int low_1, int high_1, int key_1) {
    return (max(low_1, (key_1 * 8)) < min(high_1, ((key_1 * 8) + 8)));
}

)"),
NEMI_COMPUTE_GLSL(R"(int entrance(int low_2, int high_2, int key_2, int way_var) {
    if ((way_var > 0)) {
        return ((key_2 * 8) + 7);
    }
    if ((way_var < 0)) {
        return (key_2 * 8);
    }
    return (((max(low_2, (key_2 * 8)) + min(high_2, ((key_2 * 8) + 8))) - 1) >> 1u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint sum(uint a_5, uint b_5) {
    return (((a_5 + b_5) < a_5) ? 4294967295u : (a_5 + b_5));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint hash(ivec3 cell_8, uint places) {
    uint _e15 = (((uint(cell_8.x) * 73856093u) ^ (uint(cell_8.y) * 19349663u)) ^ (uint(cell_8.z) * 83492791u));
    return (_e15 - places * (_e15 / places));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint rank(Query q, uint cost_3, uint h) {
    if ((q.hurry == 0u)) {
        return (cost_3 + h);
    }
    return ((cost_3 + h) + (h >> uint(q.hurry)));
}

)"),
NEMI_COMPUTE_GLSL(R"(void push_buf0_res(uint base_5, uint n_5, uvec4 item_2) {
    uint k_5 = 0u;
    k_5 = n_5;
    while(true) {
        uint _e4 = k_5;
        if ((_e4 > 0u)) {
        } else {
            break;
        }
        {
            uint _e7 = k_5;
            uint above = ((_e7 - 1u) / 2u);
            uvec4 other = b_items[(base_5 + above)];
            bool _e16 = before(item_2, other);
            if (!(_e16)) {
                break;
            }
            uint _e19 = k_5;
            b_items[(base_5 + _e19)] = other;
            k_5 = above;
        }
    }
    uint _e23 = k_5;
    b_items[(base_5 + _e23)] = item_2;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint offer_buf1_res(uint base_6, uint room_2, uint n_6, uvec4 item_3) {
    if ((n_6 >= room_2)) {
        return n_6;
    }
    push_buf0_res(base_6, n_6, item_3);
    return (n_6 + 1u);
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 corner_buf2_res(uint at_2) {
    uint _e3 = b_volume[at_2];
    uint _e9 = b_volume[(at_2 + 1u)];
    uint _e15 = b_volume[(at_2 + 2u)];
    return ivec3(int(_e3), int(_e9), int(_e15));
}

)"),
NEMI_COMPUTE_GLSL(R"(int find_buf3_res(uint base_7, uint count_5, ivec3 key_3) {
    uint low_3 = 0u;
    uint high_3 = 0u;
    high_3 = count_5;
    while(true) {
        uint _e6 = low_3;
        uint _e7 = high_3;
        if ((_e6 < _e7)) {
        } else {
            break;
        }
        {
            uint _e9 = low_3;
            uint _e10 = high_3;
            uint m_1 = ((_e9 + _e10) / 2u);
            ivec3 _e17 = corner_buf2_res((base_7 + (3u * m_1)));
            bool _e18 = brick_volume_before(_e17, key_3);
            if (_e18) {
                low_3 = (m_1 + 1u);
            } else {
                high_3 = m_1;
            }
        }
    }
    uint _e21 = low_3;
    if ((_e21 < count_5)) {
        uint _e24 = low_3;
        ivec3 _e27 = corner_buf2_res((base_7 + (3u * _e24)));
        bool _e28 = same(_e27, key_3);
        if (_e28) {
            uint _e29 = low_3;
            return int(_e29);
        }
    }
    return -1;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool inside_buf4_res(ivec3 cell_9) {
    ivec3 _e2 = corner_buf2_res(0u);
    ivec3 _e4 = corner_buf2_res(3u);
    return ((((((cell_9.x >= _e2.x) && (cell_9.y >= _e2.y)) && (cell_9.z >= _e2.z)) && (cell_9.x < _e4.x)) && (cell_9.y < _e4.y)) && (cell_9.z < _e4.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool solid_buf5_res(ivec3 cell_10) {
    bool _e1 = inside_buf4_res(cell_10);
    if (!(_e1)) {
        return true;
    }
    uint count_7 = b_volume[7];
    ivec3 _e8 = brick(cell_10);
    int _e9 = find_buf3_res(8u, count_7, _e8);
    if ((_e9 < 0)) {
        uint _e14 = b_volume[6];
        return (_e14 != 0u);
    }
    uint word = b_volume[((8u + (3u * count_7)) + uint(_e9))];
    if (((word & 3u) != 2u)) {
        return ((word & 3u) == 1u);
    }
    uint _e34 = place(cell_10);
    uint _e47 = b_volume[(((8u + (4u * count_7)) + (word >> 2u)) + (_e34 >> 5u))];
    return (((_e47 >> uint((_e34 & 31u))) & 1u) != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool may_step_buf6_res(ivec3 cell_11, ivec3 d_3) {
    bool _e3 = solid_buf5_res((cell_11 + d_3));
    if (_e3) {
        return false;
    }
    int _e5 = axes(d_3);
    if ((_e5 == 1)) {
        return true;
    }
    if ((d_3.x != 0)) {
        bool _e17 = solid_buf5_res((cell_11 + ivec3(d_3.x, 0, 0)));
        if (_e17) {
            return false;
        }
    }
    if ((d_3.y != 0)) {
        bool _e27 = solid_buf5_res((cell_11 + ivec3(0, d_3.y, 0)));
        if (_e27) {
            return false;
        }
    }
    if ((d_3.z != 0)) {
        bool _e37 = solid_buf5_res((cell_11 + ivec3(0, 0, d_3.z)));
        if (_e37) {
            return false;
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 pop_buf7_res(uint base_8, uint n_7) {
    uint k_6 = 0u;
    uint c_4 = 0u;
    uvec4 child_1 = uvec4(0u);
    uvec4 top = b_items[base_8];
    uint left = (n_7 - 1u);
    uvec4 last_3 = b_items[(base_8 + left)];
    while(true) {
        if (true) {
        } else {
            break;
        }
        {
            uint _e15 = k_6;
            c_4 = ((2u * _e15) + 1u);
            uint _e20 = c_4;
            if ((_e20 >= left)) {
                break;
            }
            uint _e23 = c_4;
            uvec4 _e26 = b_items[(base_8 + _e23)];
            child_1 = _e26;
            uint _e28 = c_4;
            if (((_e28 + 1u) < left)) {
                uint _e33 = c_4;
                uvec4 right = b_items[((base_8 + _e33) + 1u)];
                uvec4 _e39 = child_1;
                bool _e40 = before(right, _e39);
                if (_e40) {
                    child_1 = right;
                    uint _e41 = c_4;
                    c_4 = (_e41 + 1u);
                }
            }
            uvec4 _e44 = child_1;
            bool _e45 = before(_e44, last_3);
            if (!(_e45)) {
                break;
            }
            uint _e48 = k_6;
            uvec4 _e51 = child_1;
            b_items[(base_8 + _e48)] = _e51;
            uint _e52 = c_4;
            k_6 = _e52;
        }
    }
    if ((left > 0u)) {
        uint _e56 = k_6;
        b_items[(base_8 + _e56)] = last_3;
    }
    return top;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint walk_buf8_(ivec3 brick_var_2, ivec3 a_6, ivec3 b_6, uint at_3, uint before_var, uint base_9, uint room_3) {
    int c_5 = 0;
    uint state_2 = 0u;
    uint n_8 = 0u;
    int k_7 = 0;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e25 = c_5;
            c_5 = (_e25 + 1);
        }
        loop_init = false;
        int _e10 = c_5;
        if ((_e10 < 512)) {
        } else {
            break;
        }
        {
            int _e13 = c_5;
            uint _e17 = none();
            b_scratch[(at_3 + uint(_e13))] = _e17;
            int _e19 = c_5;
            uint _e23 = none();
            b_scratch[(before_var + uint(_e19))] = _e23;
        }
    }
    uint _e29 = place(a_6);
    uint _e30 = place(b_6);
    uint _e31 = distance_(a_6, b_6);
    b_scratch[(at_3 + _e29)] = 0u;
    uint _e39 = offer_buf1_res(base_9, room_3, 0u, uvec4(_e31, _e31, _e29, 0u));
    n_8 = _e39;
    while(true) {
        uint _e41 = n_8;
        if ((_e41 > 0u)) {
        } else {
            break;
        }
        {
            uint _e44 = n_8;
            uvec4 _e45 = pop_buf7_res(base_9, _e44);
            uint _e46 = n_8;
            n_8 = (_e46 - 1u);
            uint u = _e45.z;
            uint here = b_scratch[(at_3 + u)];
            if ((_e45.x != (here + _e45.y))) {
                continue;
            }
            if ((u == _e30)) {
                break;
            }
            ivec3 _e59 = cell_of(brick_var_2, u);
            bool _e60 = solid_buf5_res(_e59);
            if (_e60) {
                continue;
            }
            k_7 = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e98 = k_7;
                    k_7 = (_e98 + 1);
                }
                loop_init_1 = false;
                int _e64 = k_7;
                if ((_e64 < 26)) {
                } else {
                    break;
                }
                {
                    int _e66 = k_7;
                    ivec3 _e67 = way(_e66);
                    ivec3 next = (_e59 + _e67);
                    ivec3 _e69 = brick(next);
                    bool _e70 = same(_e69, brick_var_2);
                    if (!(_e70)) {
                        continue;
                    }
                    bool _e72 = may_step_buf6_res(_e59, _e67);
                    if (!(_e72)) {
                        continue;
                    }
                    uint _e74 = place(next);
                    uint _e75 = length_(_e67);
                    uint cost_5 = (here + _e75);
                    uint _e80 = b_scratch[(at_3 + _e74)];
                    if ((cost_5 >= _e80)) {
                        continue;
                    }
                    b_scratch[(at_3 + _e74)] = cost_5;
                    b_scratch[(before_var + _e74)] = u;
                    uint _e88 = distance_(next, b_6);
                    uint _e89 = n_8;
                    uint _e93 = offer_buf1_res(base_9, room_3, _e89, uvec4((cost_5 + _e88), _e88, _e74, 0u));
                    uint _e94 = n_8;
                    if ((_e93 == _e94)) {
                        state_2 = 2u;
                    }
                    n_8 = _e93;
                }
            }
        }
    }
    uint _e100 = state_2;
    return _e100;
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 corner_buf9_(uint at_4) {
    uint _e3 = b_scratch[at_4];
    uint _e9 = b_scratch[(at_4 + 1u)];
    uint _e15 = b_scratch[(at_4 + 2u)];
    return ivec3(int(_e3), int(_e9), int(_e15));
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 cell_at_buf10_(Query q_1, uint number) {
    ivec3 _e6 = corner_buf9_((q_1.cells + (7u * number)));
    return _e6;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 load_buf11_(uint k_8) {
    uint _e3 = b_volume[k_8];
    uint _e8 = b_volume[(k_8 + 1u)];
    uint _e13 = b_volume[(k_8 + 2u)];
    uint _e18 = b_volume[(k_8 + 3u)];
    return uvec4(_e3, _e8, _e13, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 row_buf12_(uint table, uint list_1, uint j_4) {
    uint _e8 = b_volume[table];
    uvec4 _e13 = load_buf11_(((table + 1u) + (4u * ((list_1 * _e8) + j_4))));
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint guess_buf13_(Query q_2, ivec3 cell_12) {
    uint best = 0u;
    int e = 0;
    uint _e3 = distance_(cell_12, q_2.goal);
    best = _e3;
    int e_end6_ = int(q_2.edges);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e34 = e;
            e = (_e34 + 1);
        }
        loop_init_2 = false;
        int _e9 = e;
        if ((_e9 < e_end6_)) {
        } else {
            break;
        }
        {
            int _e15 = e;
            uvec4 _e17 = row_buf12_(q_2.links, 2u, uint(_e15));
            ivec3 _e21 = corner_buf2_res((q_2.ends + (3u * _e17.x)));
            uint _e22 = best;
            uint _e23 = distance_(cell_12, _e21);
            int _e26 = e;
            uint _e30 = b_scratch[(q_2.weights + uint(_e26))];
            uint _e31 = sum(_e23, _e30);
            best = min(_e22, _e31);
        }
    }
    uint _e36 = best;
    return _e36;
}

)"),
NEMI_COMPUTE_GLSL(R"(Seen go_buf14_(Query q_3, Seen seen_1, uint from, uint cost_4, ivec3 to, uint more, uint link) {
    uint place_var_1 = 0u;
    uint number_1 = 0u;
    int turn = 0;
    uint cells = 0u;
    bool local_6 = false;
    uint _e7 = sum(cost_4, more);
    uint _e8 = none();
    if ((_e7 == _e8)) {
        return seen_1;
    }
    uint _e11 = hash(to, q_3.places);
    place_var_1 = _e11;
    uint _e13 = none();
    number_1 = _e13;
    int turn_end7_ = int(q_3.places);
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e43 = turn;
            turn = (_e43 + 1);
        }
        loop_init_3 = false;
        int _e19 = turn;
        if ((_e19 < turn_end7_)) {
        } else {
            break;
        }
        {
            uint _e23 = place_var_1;
            uint there = b_scratch[(q_3.table + _e23)];
            if ((there == 0u)) {
                break;
            }
            ivec3 _e31 = cell_at_buf10_(q_3, (there - 1u));
            bool _e32 = same(_e31, to);
            if (_e32) {
                number_1 = (there - 1u);
                break;
            }
            uint _e35 = place_var_1;
            place_var_1 = (_e35 + 1u);
            uint _e38 = place_var_1;
            if ((_e38 == q_3.places)) {
                place_var_1 = 0u;
            }
        }
    }
    cells = seen_1.cells;
    uint _e47 = number_1;
    uint _e48 = none();
    if ((_e47 == _e48)) {
        uint _e50 = cells;
        if (!((_e50 >= q_3.room))) {
            uint _e58 = place_var_1;
            uint _e61 = b_scratch[(q_3.table + _e58)];
            local_6 = (_e61 != 0u);
        } else {
            local_6 = true;
        }
        bool _e65 = local_6;
        if (_e65) {
            uint _e66 = cells;
            return Seen(_e66, seen_1.items, (seen_1.state | 16u));
        }
        uint _e72 = cells;
        number_1 = _e72;
        uint _e73 = cells;
        cells = (_e73 + 1u);
        uint _e78 = place_var_1;
        uint _e81 = cells;
        b_scratch[(q_3.table + _e78)] = _e81;
        uint _e84 = number_1;
        uint at_7 = (q_3.cells + (7u * _e84));
        b_scratch[at_7] = uint(to.x);
        b_scratch[(at_7 + 1u)] = uint(to.y);
        b_scratch[(at_7 + 2u)] = uint(to.z);
        uint _e107 = none();
        b_scratch[(at_7 + 3u)] = _e107;
        uint _e112 = guess_buf13_(q_3, to);
        b_scratch[(at_7 + 6u)] = _e112;
    }
    uint _e115 = number_1;
    uint at_8 = (q_3.cells + (7u * _e115));
    uint _e122 = b_scratch[(at_8 + 3u)];
    if ((_e7 >= _e122)) {
        uint _e124 = cells;
        return Seen(_e124, seen_1.items, seen_1.state);
    }
    b_scratch[(at_8 + 3u)] = _e7;
    b_scratch[(at_8 + 4u)] = from;
    b_scratch[(at_8 + 5u)] = link;
    uint h_1 = b_scratch[(at_8 + 6u)];
    uint _e148 = rank(q_3, _e7, h_1);
    uint _e149 = number_1;
    uint _e152 = offer_buf1_res(q_3.items, q_3.items_room, seen_1.items, uvec4(_e148, h_1, _e149, 0u));
    uint _e153 = cells;
    return Seen(_e153, _e152, (seen_1.state | ((_e152 == seen_1.items) ? 2u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint first_buf15_(uint table_1, uint list_2, uint key_4) {
    uint low_4 = 0u;
    uint high_4 = 0u;
    uint count_8 = b_volume[table_1];
    high_4 = count_8;
    while(true) {
        uint _e9 = low_4;
        uint _e10 = high_4;
        if ((_e9 < _e10)) {
        } else {
            break;
        }
        {
            uint _e12 = low_4;
            uint _e13 = high_4;
            uint m_2 = ((_e12 + _e13) / 2u);
            uint _e26 = b_volume[((table_1 + 1u) + (4u * ((list_2 * count_8) + m_2)))];
            if ((_e26 < key_4)) {
                low_4 = (m_2 + 1u);
            } else {
                high_4 = m_2;
            }
        }
    }
    uint _e30 = low_4;
    return _e30;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint crossing_buf16_(Parts p, int number_2, uint list_3, uint place_var_2) {
    uint low_5 = 0u;
    uint high_5 = 0u;
    uint last_2 = 0u;
    uint n_9 = 0u;
    int t_3 = 0;
    if ((number_2 >= 0)) {
        uint first_var_1 = b_volume[(p.first + uint(number_2))];
        uint _e19 = b_volume[((p.first + uint(number_2)) + 1u)];
        uint count_9 = (_e19 - first_var_1);
        high_5 = count_9;
        while(true) {
            uint _e24 = low_5;
            uint _e25 = high_5;
            if ((_e24 < _e25)) {
            } else {
                break;
            }
            {
                uint _e27 = low_5;
                uint _e28 = high_5;
                uint m_3 = ((_e27 + _e28) / 2u);
                uint _e37 = b_volume[((p.nodes + first_var_1) + m_3)];
                if (((_e37 & 511u) < place_var_2)) {
                    low_5 = (m_3 + 1u);
                } else {
                    high_5 = m_3;
                }
            }
        }
        uint _e43 = low_5;
        if ((_e43 < count_9)) {
            uint _e48 = low_5;
            uint _e51 = b_volume[((p.nodes + first_var_1) + _e48)];
            if (((_e51 & 511u) == place_var_2)) {
                uint _e55 = low_5;
                return _e55;
            }
        }
        uint _e56 = none();
        return _e56;
    }
    uint _e57 = none();
    last_2 = _e57;
    uint _e63 = b_scratch[list_3];
    int t_end8_ = int(_e63);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e87 = t_3;
            t_3 = (_e87 + 1);
        }
        loop_init_4 = false;
        int _e67 = t_3;
        if ((_e67 < t_end8_)) {
        } else {
            break;
        }
        {
            int _e73 = t_3;
            uint other_1 = b_scratch[((list_3 + 1u) + (2u * uint(_e73)))];
            uint _e79 = last_2;
            if ((other_1 == _e79)) {
                continue;
            }
            if ((other_1 == place_var_2)) {
                uint _e82 = n_9;
                return _e82;
            }
            last_2 = other_1;
            uint _e83 = n_9;
            n_9 = (_e83 + 1u);
        }
    }
    uint _e89 = none();
    return _e89;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_free_buf17_(ivec3 key_5) {
    bool local_7 = false;
    bool local_8 = false;
    uint _e3 = b_volume[6];
    if ((_e3 != 0u)) {
        return false;
    }
    ivec3 _e8 = corner_buf2_res(0u);
    ivec3 _e10 = corner_buf2_res(3u);
    bool _e14 = overlap(_e8.x, _e10.x, key_5.x);
    if (_e14) {
        bool _e20 = overlap(_e8.y, _e10.y, key_5.y);
        local_7 = _e20;
    } else {
        local_7 = false;
    }
    bool _e22 = local_7;
    if (_e22) {
        bool _e28 = overlap(_e8.z, _e10.z, key_5.z);
        local_8 = _e28;
    } else {
        local_8 = false;
    }
    bool _e30 = local_8;
    return _e30;
}

)"),
NEMI_COMPUTE_GLSL(R"(void list_crossings_buf18_(ivec3 brick_var_3, uint at_5) {
    uint n_10 = 0u;
    int k_9 = 0;
    bool open = false;
    int z = 0;
    int y = 0;
    int x = 0;
    uint to_1 = 0u;
    bool local_9 = false;
    bool local_10 = false;
    ivec3 _e3 = corner_buf2_res(0u);
    ivec3 _e5 = corner_buf2_res(3u);
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e155 = k_9;
            k_9 = (_e155 + 1);
        }
        loop_init_5 = false;
        int _e11 = k_9;
        if ((_e11 < 26)) {
        } else {
            break;
        }
        {
            int _e13 = k_9;
            ivec3 _e14 = way(_e13);
            open = true;
            int z_end10_ = (max(0, _e14.z) + 1);
            z = min(0, _e14.z);
            bool loop_init_6 = true;
            while(true) {
                if (!loop_init_6) {
                    int _e65 = z;
                    z = (_e65 + 1);
                }
                loop_init_6 = false;
                int _e26 = z;
                if ((_e26 < z_end10_)) {
                } else {
                    break;
                }
                {
                    int y_end11_ = (max(0, _e14.y) + 1);
                    y = min(0, _e14.y);
                    bool loop_init_7 = true;
                    while(true) {
                        if (!loop_init_7) {
                            int _e62 = y;
                            y = (_e62 + 1);
                        }
                        loop_init_7 = false;
                        int _e37 = y;
                        if ((_e37 < y_end11_)) {
                        } else {
                            break;
                        }
                        {
                            int x_end12_ = (max(0, _e14.x) + 1);
                            x = min(0, _e14.x);
                            bool loop_init_8 = true;
                            while(true) {
                                if (!loop_init_8) {
                                    int _e59 = x;
                                    x = (_e59 + 1);
                                }
                                loop_init_8 = false;
                                int _e48 = x;
                                if ((_e48 < x_end12_)) {
                                } else {
                                    break;
                                }
                                {
                                    int _e50 = x;
                                    int _e51 = y;
                                    int _e52 = z;
                                    bool _e55 = is_free_buf17_((brick_var_3 + ivec3(_e50, _e51, _e52)));
                                    if (!(_e55)) {
                                        open = false;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            bool _e67 = open;
            if (!(_e67)) {
                continue;
            }
            int _e73 = entrance(_e3.x, _e5.x, brick_var_3.x, _e14.x);
            int _e78 = entrance(_e3.y, _e5.y, brick_var_3.y, _e14.y);
            int _e83 = entrance(_e3.z, _e5.z, brick_var_3.z, _e14.z);
            ivec3 cell_13 = ivec3(_e73, _e78, _e83);
            uint _e85 = place(cell_13);
            uint _e89 = n_10;
            to_1 = ((at_5 + 1u) + (2u * _e89));
            while(true) {
                uint _e93 = to_1;
                if ((_e93 > (at_5 + 1u))) {
                } else {
                    break;
                }
                {
                    uint _e98 = to_1;
                    uint other_2 = b_scratch[(_e98 - 2u)];
                    if (!((_e85 > other_2))) {
                        if ((_e85 == other_2)) {
                            uint _e111 = to_1;
                            uint _e115 = b_scratch[(_e111 - 1u)];
                            ivec3 _e117 = way(int(_e115));
                            bool _e118 = brick_volume_before(_e14, _e117);
                            local_10 = !(_e118);
                        } else {
                            local_10 = false;
                        }
                        bool _e121 = local_10;
                        local_9 = _e121;
                    } else {
                        local_9 = true;
                    }
                    bool _e123 = local_9;
                    if (_e123) {
                        break;
                    }
                    uint _e125 = to_1;
                    b_scratch[_e125] = other_2;
                    uint _e128 = to_1;
                    uint _e133 = to_1;
                    uint _e137 = b_scratch[(_e133 - 1u)];
                    b_scratch[(_e128 + 1u)] = _e137;
                    uint _e138 = to_1;
                    to_1 = (_e138 - 2u);
                }
            }
            uint _e142 = to_1;
            b_scratch[_e142] = _e85;
            uint _e145 = to_1;
            int _e149 = k_9;
            b_scratch[(_e145 + 1u)] = uint(_e149);
            uint _e151 = n_10;
            n_10 = (_e151 + 1u);
        }
    }
    uint _e159 = n_10;
    b_scratch[at_5] = _e159;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void weigh_buf19_(Query q_4) {
    int e_1 = 0;
    int turn_1 = 0;
    uint best_1 = 0u;
    uint least = 0u;
    int e_2 = 0;
    bool local_11 = false;
    int f = 0;
    int e_end13_ = int(q_4.edges);
    bool loop_init_9 = true;
    while(true) {
        if (!loop_init_9) {
            int _e38 = e_1;
            e_1 = (_e38 + 1);
        }
        loop_init_9 = false;
        int _e5 = e_1;
        if ((_e5 < e_end13_)) {
        } else {
            break;
        }
        {
            int _e9 = e_1;
            uvec4 _e11 = row_buf12_(q_4.links, 2u, uint(_e9));
            int _e14 = e_1;
            ivec3 _e24 = corner_buf2_res((q_4.ends + (3u * _e11.y)));
            uint _e26 = distance_(_e24, q_4.goal);
            uint _e27 = sum(_e11.z, _e26);
            b_scratch[(q_4.weights + uint(_e14))] = _e27;
            int _e32 = e_1;
            b_scratch[((q_4.weights + q_4.edges) + uint(_e32))] = 0u;
        }
    }
    int turn_end14_ = int(q_4.edges);
    bool loop_init_10 = true;
    while(true) {
        if (!loop_init_10) {
            int _e165 = turn_1;
            turn_1 = (_e165 + 1);
        }
        loop_init_10 = false;
        int _e44 = turn_1;
        if ((_e44 < turn_end14_)) {
        } else {
            break;
        }
        {
            best_1 = q_4.edges;
            uint _e48 = none();
            least = _e48;
            int e_end15_ = int(q_4.edges);
            e_2 = 0;
            bool loop_init_11 = true;
            while(true) {
                if (!loop_init_11) {
                    int _e91 = e_2;
                    e_2 = (_e91 + 1);
                }
                loop_init_11 = false;
                int _e54 = e_2;
                if ((_e54 < e_end15_)) {
                } else {
                    break;
                }
                {
                    int _e60 = e_2;
                    uint _e64 = b_scratch[((q_4.weights + q_4.edges) + uint(_e60))];
                    if (!((_e64 != 0u))) {
                        int _e72 = e_2;
                        uint _e76 = b_scratch[(q_4.weights + uint(_e72))];
                        uint _e77 = least;
                        local_11 = (_e76 >= _e77);
                    } else {
                        local_11 = true;
                    }
                    bool _e80 = local_11;
                    if (_e80) {
                        continue;
                    }
                    int _e83 = e_2;
                    uint _e87 = b_scratch[(q_4.weights + uint(_e83))];
                    least = _e87;
                    int _e88 = e_2;
                    best_1 = uint(_e88);
                }
            }
            uint _e93 = best_1;
            if ((_e93 == q_4.edges)) {
                break;
            }
            uint _e100 = best_1;
            b_scratch[((q_4.weights + q_4.edges) + _e100)] = 1u;
            uint _e108 = best_1;
            uvec4 _e109 = row_buf12_(q_4.links, 2u, _e108);
            ivec3 _e113 = corner_buf2_res((q_4.ends + (3u * _e109.x)));
            int f_end16_ = int(q_4.edges);
            f = 0;
            bool loop_init_12 = true;
            while(true) {
                if (!loop_init_12) {
                    int _e162 = f;
                    f = (_e162 + 1);
                }
                loop_init_12 = false;
                int _e118 = f;
                if ((_e118 < f_end16_)) {
                } else {
                    break;
                }
                {
                    int _e124 = f;
                    uint _e128 = b_scratch[((q_4.weights + q_4.edges) + uint(_e124))];
                    if ((_e128 != 0u)) {
                        continue;
                    }
                    int _e133 = f;
                    uvec4 _e135 = row_buf12_(q_4.links, 2u, uint(_e133));
                    ivec3 _e141 = corner_buf2_res((q_4.ends + (3u * _e135.y)));
                    uint _e142 = distance_(_e141, _e113);
                    uint _e144 = sum(_e135.z, _e142);
                    uint _e145 = least;
                    uint _e146 = sum(_e144, _e145);
                    int _e149 = f;
                    uint _e153 = b_scratch[(q_4.weights + uint(_e149))];
                    if ((_e146 < _e153)) {
                        int _e157 = f;
                        b_scratch[(q_4.weights + uint(_e157))] = _e146;
                    }
                }
            }
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint spread_buf20_(ivec3 brick_var_4, uint start_1, bool back_1, uint at_6, uint base_10, uint room_4, bool on_1) {
    uint n_11 = 0u;
    uint state_3 = 0u;
    int c_6 = 0;
    int k_10 = 0;
    int c_end17_ = (on_1 ? 512 : 0);
    bool loop_init_13 = true;
    while(true) {
        if (!loop_init_13) {
            int _e25 = c_6;
            c_6 = (_e25 + 1);
        }
        loop_init_13 = false;
        int _e16 = c_6;
        if ((_e16 < c_end17_)) {
        } else {
            break;
        }
        {
            int _e19 = c_6;
            uint _e23 = none();
            b_scratch[(at_6 + uint(_e19))] = _e23;
        }
    }
    if (on_1) {
        b_scratch[(at_6 + start_1)] = 0u;
        uint _e31 = n_11;
        uint _e36 = offer_buf1_res(base_10, room_4, _e31, uvec4(0u, start_1, 0u, 0u));
        n_11 = _e36;
    }
    while(true) {
        uint _e37 = n_11;
        if ((_e37 > 0u)) {
        } else {
            break;
        }
        {
            uint _e40 = n_11;
            uvec4 _e41 = pop_buf7_res(base_10, _e40);
            uint _e42 = n_11;
            n_11 = (_e42 - 1u);
            uint _e50 = b_scratch[(at_6 + _e41.y)];
            if ((_e41.x != _e50)) {
                continue;
            }
            ivec3 _e53 = cell_of(brick_var_4, _e41.y);
            k_10 = 0;
            bool loop_init_14 = true;
            while(true) {
                if (!loop_init_14) {
                    int _e92 = k_10;
                    k_10 = (_e92 + 1);
                }
                loop_init_14 = false;
                int _e57 = k_10;
                if ((_e57 < 26)) {
                } else {
                    break;
                }
                {
                    int _e59 = k_10;
                    ivec3 _e60 = way(_e59);
                    ivec3 next_1 = (_e53 + (back_1 ? -(_e60) : _e60));
                    ivec3 _e64 = brick(next_1);
                    bool _e65 = same(_e64, brick_var_4);
                    if (!(_e65)) {
                        continue;
                    }
                    ivec3 from_1 = (back_1 ? next_1 : _e53);
                    bool _e68 = solid_buf5_res(from_1);
                    if (_e68) {
                        continue;
                    }
                    bool _e69 = may_step_buf6_res(from_1, _e60);
                    if (!(_e69)) {
                        continue;
                    }
                    uint _e71 = place(next_1);
                    uint _e73 = length_(_e60);
                    uint cost_6 = (_e41.x + _e73);
                    uint _e78 = b_scratch[(at_6 + _e71)];
                    if ((cost_6 >= _e78)) {
                        continue;
                    }
                    b_scratch[(at_6 + _e71)] = cost_6;
                    uint _e83 = n_11;
                    uint _e87 = offer_buf1_res(base_10, room_4, _e83, uvec4(cost_6, _e71, 0u, 0u));
                    uint _e88 = n_11;
                    if ((_e87 == _e88)) {
                        state_3 = 2u;
                    }
                    n_11 = _e87;
                }
            }
        }
    }
    uint _e94 = state_3;
    return _e94;
}

)"),
NEMI_COMPUTE_GLSL((R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint edges = 0u;
    bool local = false;
    int c = 0;
    bool start_walls = false;
    bool goal_walls = false;
    uint state = 0u;
    uint count = 0u;
    int j = 0;
    uint count_1 = 0u;
    int j_1 = 0;
    Seen seen = Seen(0u, 0u, 0u);
    uint settled = 0u;
    uint end = 0u;
    ivec3 cell = ivec3(0);
    uint list = 0u;
    bool local_1 = false;
    uint count_2 = 0u;
    int j_2 = 0;
    uint cost_1 = 0u;
    uint last = 0u;
    uint n = 0u;
    int t = 0;
    bool local_2 = false;
    uint cost_2 = 0u;
    int w = 0;
    int j_3 = 0;
    int t_1 = 0;
    uint crossings = 0u;
    uint c_1 = 0u;
    uint length_var = 1u;
    uint t_2 = 0u;
    ivec3 cell_1 = ivec3(0);
    bool local_3 = false;
    bool walls = false;
    uint count_3 = 0u;
    uint w_1 = 0u;
    bool local_4 = false;
    uint k = 0u;
    bool local_5 = false;
    Params params_1 = b_params;
    uint i = id_1.x;
    if ((i >= params_1.info.x)) {
        return;
    }
    Parts _e7 = parts(params_1);
    uint own = (i * params_1.info.y);
    uint table_2 = (own + (7u * params_1.caps.x));
    uint from_start = (table_2 + params_1.caps.y);
    uint to_goal = ((from_start + params_1.caps.z) + 1u);
    uint within = (to_goal + params_1.caps.z);
    uint before_var_1 = (within + 512u);
    uint lists = (before_var_1 + 512u);
    uint weights = (lists + 192u);
    uint base_11 = (i * params_1.info.z);
    uint items_room = params_1.info.z;
    uint at_9 = (i * params_1.info.w);
    uint room_5 = params_1.info.w;
    uvec4 first_var_2 = b_queries[(2u * i)];
    uvec4 second = b_queries[((2u * i) + 1u)];
    uint _e59 = b_volume[0];
    uint _e62 = b_costs[0];
    b_scratch[own] = ((_e59 ^ _e62) ^ first_var_2.x);
    b_items[base_11] = second;
    b_results[(2u * i)] = uvec4(0u, 0u, 0u, 0u);
    b_path[at_9] = first_var_2;
    if ((params_1.parts.w != 0u)) {
        uint _e89 = b_volume[params_1.parts.z];
        edges = _e89;
    }
    uint _e91 = edges;
    uint chain = (weights + (2u * _e91));
    ivec3 start_2 = ivec3(int(first_var_2.x), int(first_var_2.y), int(first_var_2.z));
    ivec3 goal = ivec3(int(second.x), int(second.y), int(second.z));
    bool _e108 = solid_buf5_res(start_2);
    if (!(_e108)) {
        bool _e112 = solid_buf5_res(goal);
        local = _e112;
    } else {
        local = true;
    }
    bool _e114 = local;
    if (_e114) {
        b_results[(2u * i)] = uvec4(0u, 0u, 0u, 8u);
        b_results[((2u * i) + 1u)] = uvec4(0u, 0u, 0u, 0u);
        return;
    }
    bool _e135 = same(start_2, goal);
    if (_e135) {
        uvec4 _e139 = words(start_2, 0u);
        b_path[at_9] = _e139;
        b_results[(2u * i)] = uvec4(1u, 0u, 1u, 0u);
        b_results[((2u * i) + 1u)] = uvec4(0u, 1u, 0u, 0u);
        return;
    }
    uint _e168 = edges;
    Query q_5 = Query(own, params_1.caps.x, table_2, params_1.caps.y, base_11, items_room, params_1.parts.z, params_1.parts.y, _e168, weights, goal, second.w);
    int c_end19_ = int(q_5.places);
    bool loop_init_15 = true;
    while(true) {
        if (!loop_init_15) {
            int _e184 = c;
            c = (_e184 + 1);
        }
        loop_init_15 = false;
        int _e175 = c;
        if ((_e175 < c_end19_)) {
        } else {
            break;
        }
        {
            int _e178 = c;
            b_scratch[(table_2 + uint(_e178))] = 0u;
        }
    }
    ivec3 _e186 = brick(start_2);
    ivec3 _e187 = brick(goal);
    int _e190 = find_buf3_res(_e7.keys, _e7.count, _e186);
    int _e193 = find_buf3_res(_e7.keys, _e7.count, _e187);
    if ((_e190 < 0)) {
        list_crossings_buf18_(_e186, lists);
    } else {
        uint _e205 = b_volume[(_e7.kinds + uint(_e190))];
        start_walls = (_e205 == 2u);
    }
    if ((_e193 < 0)) {
        list_crossings_buf18_(_e187, (lists + 64u));
    } else {
        uint _e217 = b_volume[(_e7.kinds + uint(_e193))];
        goal_walls = (_e217 == 2u);
    }
    uint _e222 = place(goal);
    uint _e223 = crossing_buf16_(_e7, _e193, (lists + 64u), _e222);
    uint _e224 = none();
    bool goal_crosses = (_e223 != _e224);
    bool _e228 = start_walls;
    if (_e228) {
        uint _e229 = state;
        uint _e230 = place(start_2);
        uint _e233 = spread_buf20_(_e186, _e230, false, within, base_11, items_room, true);
        state = (_e229 | _e233);
        uint node = b_volume[(_e7.first + uint(_e190))];
        uint _e248 = b_volume[((_e7.first + uint(_e190)) + 1u)];
        count = (_e248 - node);
        uint _e251 = count;
        if ((_e251 > params_1.caps.z)) {
            uint _e255 = state;
            state = (_e255 | 32u);
        } else {
            uint _e258 = count;
            int j_end20_ = int(_e258);
            bool loop_init_16 = true;
            while(true) {
                if (!loop_init_16) {
                    int _e284 = j;
                    j = (_e284 + 1);
                }
                loop_init_16 = false;
                int _e262 = j;
                if ((_e262 < j_end20_)) {
                } else {
                    break;
                }
                {
                    int _e265 = j;
                    int _e273 = j;
                    uint _e277 = b_volume[((_e7.nodes + node) + uint(_e273))];
                    uint _e282 = b_scratch[(within + (_e277 & 511u))];
                    b_scratch[(from_start + uint(_e265))] = _e282;
                }
            }
        }
        uint _e291 = none();
        b_scratch[(from_start + params_1.caps.z)] = _e291;
        bool _e292 = same(_e186, _e187);
        if (_e292) {
            uint _e299 = place(goal);
            uint _e302 = b_scratch[(within + _e299)];
            b_scratch[(from_start + params_1.caps.z)] = _e302;
        }
    }
    bool _e303 = goal_walls;
    if (_e303) {
        uint _e304 = state;
        uint _e305 = place(goal);
        uint _e308 = spread_buf20_(_e187, _e305, true, within, base_11, items_room, true);
        state = (_e304 | _e308);
        uint node_1 = b_volume[(_e7.first + uint(_e193))];
        uint _e323 = b_volume[((_e7.first + uint(_e193)) + 1u)];
        count_1 = (_e323 - node_1);
        uint _e326 = count_1;
        if ((_e326 > params_1.caps.z)) {
            uint _e330 = state;
            state = (_e330 | 32u);
        } else {
            uint _e333 = count_1;
            int j_end21_ = int(_e333);
            bool loop_init_17 = true;
            while(true) {
                if (!loop_init_17) {
                    int _e359 = j_1;
                    j_1 = (_e359 + 1);
                }
                loop_init_17 = false;
                int _e337 = j_1;
                if ((_e337 < j_end21_)) {
                } else {
                    break;
                }
                {
                    int _e340 = j_1;
                    int _e348 = j_1;
                    uint _e352 = b_volume[((_e7.nodes + node_1) + uint(_e348))];
                    uint _e357 = b_scratch[(within + (_e352 & 511u))];
                    b_scratch[(to_goal + uint(_e340))] = _e357;
                }
            }
        }
    }
    weigh_buf19_(q_5);
    uint _e363 = state;
    seen = Seen(0u, 0u, _e363);
    uint _e366 = state;
    if ((_e366 == 0u)) {
        uint _e369 = guess_buf13_(q_5, start_2);
        uint _e372 = hash(start_2, q_5.places);
        b_scratch[(table_2 + _e372)] = 1u;
        b_scratch[own] = first_var_2.x;
        b_scratch[(own + 1u)] = first_var_2.y;
        b_scratch[(own + 2u)] = first_var_2.z;
        b_scratch[(own + 3u)] = 0u;
        uint _e398 = none();
        b_scratch[(own + 4u)] = _e398;
        b_scratch[(own + 5u)] = 0u;
        b_scratch[(own + 6u)] = _e369;
        uint _e411 = rank(q_5, 0u, _e369);
        uint _e415 = offer_buf1_res(base_11, items_room, 0u, uvec4(_e411, _e369, 0u, 0u));
        seen = Seen(1u, _e415, 0u);
    }
    uint _e420 = none();
    end = _e420;
    while(true) {
        uint _e423 = seen.items;
        if ((_e423 > 0u)) {
        } else {
            break;
        }
        {
            uint _e427 = seen.items;
            uvec4 _e428 = pop_buf7_res(base_11, _e427);
            uint _e430 = seen.cells;
            uint _e432 = seen.items;
            uint _e436 = seen.state;
            seen = Seen(_e430, (_e432 - 1u), _e436);
            uint u_1 = _e428.z;
            uint here_1 = b_scratch[((own + (7u * u_1)) + 3u)];
            uint _e449 = rank(q_5, here_1, _e428.y);
            if ((_e428.x != _e449)) {
                continue;
            }
            ivec3 _e451 = cell_at_buf10_(q_5, u_1);
            cell = _e451;
            ivec3 _e453 = cell;
            bool _e454 = same(_e453, goal);
            if (_e454) {
                end = u_1;
                break;
            }
            uint _e455 = settled;
            settled = (_e455 + 1u);
            uint _e458 = settled;
            if ((_e458 > first_var_2.w)) {
                break;
            }
            ivec3 _e461 = cell;
            ivec3 _e462 = brick(_e461);
            int _e465 = find_buf3_res(_e7.keys, _e7.count, _e462);
            list = (lists + 128u);
            if ((_e465 < 0)) {
                bool _e471 = same(_e462, _e186);
                if (_e471) {
                    list = lists;
                } else {
                    bool _e472 = same(_e462, _e187);
                    if (_e472) {
                        list = (lists + 64u);
                    } else {
                        uint _e475 = list;
                        list_crossings_buf18_(_e462, _e475);
                    }
                }
            }
            ivec3 _e476 = cell;
            uint _e477 = place(_e476);
            uint _e478 = list;
            uint _e479 = crossing_buf16_(_e7, _e465, _e478, _e477);
            if ((u_1 != 0u)) {
                uint _e484 = none();
                local_1 = (_e479 == _e484);
            } else {
                local_1 = false;
            }
            bool _e487 = local_1;
            if (_e487) {
                continue;
            }
            if ((_e465 >= 0)) {
                uint node_2 = b_volume[(_e7.first + uint(_e465))];
                uint _e503 = b_volume[((_e7.first + uint(_e465)) + 1u)];
                count_2 = (_e503 - node_2);
                uint _e506 = count_2;
                int j_end22_ = int(_e506);
                j_2 = 0;
                bool loop_init_18 = true;
                while(true) {
                    if (!loop_init_18) {
                        int _e558 = j_2;
                        j_2 = (_e558 + 1);
                    }
                    loop_init_18 = false;
                    int _e510 = j_2;
                    if ((_e510 < j_end22_)) {
                    } else {
                        break;
                    }
                    {
                        int _e512 = j_2;
                        if ((uint(_e512) == _e479)) {
                            continue;
                        }
                        int _e518 = j_2;
                        uint _e522 = b_volume[((_e7.nodes + node_2) + uint(_e518))];
                        ivec3 _e525 = cell_of(_e462, (_e522 & 511u));
                        cost_1 = 0u;
                        if ((u_1 != 0u)) {
                            uint _e536 = b_volume[(_e7.costs + uint(_e465))];
                            uint _e537 = count_2;
                            int _e540 = j_2;
                            uint _e544 = b_costs[((_e536 + (_e479 * _e537)) + uint(_e540))];
                            cost_1 = _e544;
                        } else {
                            bool _e545 = start_walls;
                            if (_e545) {
                                int _e547 = j_2;
                                uint _e551 = b_scratch[(from_start + uint(_e547))];
                                cost_1 = _e551;
                            } else {
)"
R"(                                uint _e552 = distance_(start_2, _e525);
                                cost_1 = _e552;
                            }
                        }
                        Seen _e553 = seen;
                        uint _e554 = cost_1;
                        Seen _e556 = go_buf14_(q_5, _e553, u_1, here_1, _e525, _e554, 0u);
                        seen = _e556;
                    }
                }
            } else {
                uint _e560 = none();
                last = _e560;
                n = 0u;
                uint _e565 = list;
                uint _e567 = b_scratch[_e565];
                int t_end23_ = int(_e567);
                t = 0;
                bool loop_init_19 = true;
                while(true) {
                    if (!loop_init_19) {
                        int _e598 = t;
                        t = (_e598 + 1);
                    }
                    loop_init_19 = false;
                    int _e571 = t;
                    if ((_e571 < t_end23_)) {
                    } else {
                        break;
                    }
                    {
                        uint _e574 = list;
                        int _e578 = t;
                        uint other_3 = b_scratch[((_e574 + 1u) + (2u * uint(_e578)))];
                        uint _e584 = last;
                        if ((other_3 == _e584)) {
                            continue;
                        }
                        last = other_3;
                        uint _e586 = n;
                        if ((_e586 != _e479)) {
                            ivec3 _e588 = cell_of(_e462, other_3);
                            Seen _e589 = seen;
                            ivec3 _e590 = cell;
                            uint _e591 = distance_(_e590, _e588);
                            Seen _e593 = go_buf14_(q_5, _e589, u_1, here_1, _e588, _e591, 0u);
                            seen = _e593;
                        }
                        uint _e594 = n;
                        n = (_e594 + 1u);
                    }
                }
            }
            if (!(goal_crosses)) {
                bool _e603 = same(_e462, _e187);
                local_2 = _e603;
            } else {
                local_2 = false;
            }
            bool _e605 = local_2;
            if (_e605) {
                ivec3 _e606 = cell;
                uint _e607 = distance_(_e606, goal);
                cost_2 = _e607;
                if ((u_1 == 0u)) {
                    bool _e611 = start_walls;
                    if (_e611) {
                        uint _e617 = b_scratch[(from_start + params_1.caps.z)];
                        cost_2 = _e617;
                    }
                } else {
                    bool _e618 = goal_walls;
                    if (_e618) {
                        uint _e622 = b_scratch[(to_goal + _e479)];
                        cost_2 = _e622;
                    }
                }
                Seen _e623 = seen;
                uint _e624 = cost_2;
                Seen _e626 = go_buf14_(q_5, _e623, u_1, here_1, goal, _e624, 0u);
                seen = _e626;
            }
            uint _e627 = none();
            if ((_e479 == _e627)) {
                continue;
            }
            if ((_e465 >= 0)) {
                uint _e636 = b_volume[(_e7.first + uint(_e465))];
                uint node_3 = (_e636 + _e479);
                uint _e644 = b_volume[((_e7.overs + node_3) + 1u)];
                int w_end24_ = int(_e644);
                uint _e650 = b_volume[(_e7.overs + node_3)];
                w = int(_e650);
                bool loop_init_20 = true;
                while(true) {
                    if (!loop_init_20) {
                        int _e671 = w;
                        w = (_e671 + 1);
                    }
                    loop_init_20 = false;
                    int _e653 = w;
                    if ((_e653 < w_end24_)) {
                    } else {
                        break;
                    }
                    {
                        int _e657 = w;
                        uint way_var_1 = (_e7.ways + (4u * uint(_e657)));
                        Seen _e661 = seen;
                        ivec3 _e662 = corner_buf2_res(way_var_1);
                        uint _e667 = b_volume[(way_var_1 + 3u)];
                        Seen _e669 = go_buf14_(q_5, _e661, u_1, here_1, _e662, _e667, 0u);
                        seen = _e669;
                    }
                }
                uint _e677 = b_volume[(_e7.nodes + node_3)];
                uint ends = (_e677 >> 9u);
                uint _e680 = edges;
                if (((_e680 != 0u) && (ends != 0u))) {
                    uint _e686 = edges;
                    int j_end25_ = int(_e686);
                    uint _e692 = first_buf15_(q_5.links, 0u, (ends - 1u));
                    j_3 = int(_e692);
                    bool loop_init_21 = true;
                    while(true) {
                        if (!loop_init_21) {
                            int _e731 = j_3;
                            j_3 = (_e731 + 1);
                        }
                        loop_init_21 = false;
                        int _e695 = j_3;
                        if ((_e695 < j_end25_)) {
                        } else {
                            break;
                        }
                        {
                            int _e699 = j_3;
                            uvec4 _e701 = row_buf12_(q_5.links, 0u, uint(_e699));
                            if ((_e701.x != (ends - 1u))) {
                                break;
                            }
                            if (((_e701.w & 2147483648u) != 0u)) {
                                continue;
                            }
                            ivec3 _e716 = corner_buf2_res((q_5.ends + (3u * _e701.y)));
                            bool _e717 = solid_buf5_res(_e716);
                            if (_e717) {
                                continue;
                            }
                            uvec4 _e723 = row_buf12_(q_5.links, 2u, (_e701.w & 2147483647u));
                            uint which = _e723.w;
                            Seen _e725 = seen;
                            Seen _e729 = go_buf14_(q_5, _e725, u_1, here_1, _e716, _e701.z, (which + 1u));
                            seen = _e729;
                        }
                    }
                }
            } else {
                uint _e734 = list;
                uint _e736 = b_scratch[_e734];
                int t_end26_ = int(_e736);
                t_1 = 0;
                bool loop_init_22 = true;
                while(true) {
                    if (!loop_init_22) {
                        int _e774 = t_1;
                        t_1 = (_e774 + 1);
                    }
                    loop_init_22 = false;
                    int _e740 = t_1;
                    if ((_e740 < t_end26_)) {
                    } else {
                        break;
                    }
                    {
                        uint _e743 = list;
                        int _e747 = t_1;
                        uint _e752 = b_scratch[((_e743 + 1u) + (2u * uint(_e747)))];
                        if ((_e752 != _e477)) {
                            continue;
                        }
                        uint _e755 = list;
                        int _e759 = t_1;
                        uint _e764 = b_scratch[((_e755 + 2u) + (2u * uint(_e759)))];
                        ivec3 _e766 = way(int(_e764));
                        Seen _e767 = seen;
                        ivec3 _e768 = cell;
                        uint _e770 = length_(_e766);
                        Seen _e772 = go_buf14_(q_5, _e767, u_1, here_1, (_e768 + _e766), _e770, 0u);
                        seen = _e772;
                    }
                }
            }
        }
    }
    uint _e777 = seen.state;
    state = _e777;
    uint _e778 = end;
    uint _e779 = none();
    if ((_e778 == _e779)) {
        uint _e786 = settled;
        uint _e788 = state;
        b_results[(2u * i)] = uvec4(0u, _e786, 0u, _e788);
        uint _e799 = seen.cells;
        b_results[((2u * i) + 1u)] = uvec4(0u, 0u, _e799, 0u);
        return;
    }
    uint _e804 = end;
    c_1 = _e804;
    while(true) {
        uint _e806 = c_1;
        uint _e807 = none();
        if ((_e806 != _e807)) {
        } else {
            break;
        }
        {
            uint _e810 = crossings;
            uint _e813 = c_1;
            b_scratch[(chain + _e810)] = _e813;
            uint _e814 = crossings;
            crossings = (_e814 + 1u);
            uint _e819 = c_1;
            uint _e825 = b_scratch[((own + (7u * _e819)) + 4u)];
            c_1 = _e825;
        }
    }
    uvec4 _e829 = words(start_2, 0u);
    b_path[at_9] = _e829;
    uint _e832 = crossings;
    t_2 = (_e832 - 1u);
    while(true) {
        uint _e836 = t_2;
        if ((_e836 > 0u)) {
        } else {
            break;
        }
        {
            uint _e840 = t_2;
            uint _e843 = b_scratch[(chain + _e840)];
            ivec3 _e844 = cell_at_buf10_(q_5, _e843);
            cell_1 = _e844;
            uint _e847 = t_2;
            uint next_2 = b_scratch[((chain + _e847) - 1u)];
            ivec3 _e853 = cell_at_buf10_(q_5, next_2);
            uint link_1 = b_scratch[((own + (7u * next_2)) + 5u)];
            uint _e862 = t_2;
            t_2 = (_e862 - 1u);
            ivec3 _e865 = cell_1;
            ivec3 _e866 = brick(_e865);
            if (!((link_1 != 0u))) {
                ivec3 _e872 = brick(_e853);
                bool _e873 = same(_e872, _e866);
                local_3 = !(_e873);
            } else {
                local_3 = true;
            }
            bool _e876 = local_3;
            if (_e876) {
                uint _e877 = length_var;
                if ((_e877 < room_5)) {
                    uint _e880 = length_var;
                    uvec4 _e883 = words(_e853, link_1);
                    b_path[(at_9 + _e880)] = _e883;
                }
                uint _e884 = length_var;
                length_var = (_e884 + 1u);
                continue;
            }
            int _e889 = find_buf3_res(_e7.keys, _e7.count, _e866);
            walls = false;
            if ((_e889 >= 0)) {
                uint _e899 = b_volume[(_e7.kinds + uint(_e889))];
                walls = (_e899 != 1u);
            }
            bool _e902 = walls;
            if (!(_e902)) {
                while(true) {
                    ivec3 _e904 = cell_1;
                    bool _e905 = same(_e904, _e853);
                    if (!(_e905)) {
                    } else {
                        break;
                    }
                    {
                        ivec3 _e907 = cell_1;
                        ivec3 _e908 = cell_1;
                        cell_1 = (_e907 + min(max((_e853 - _e908), ivec3(-1)), ivec3(1)));
                        uint _e916 = length_var;
                        if ((_e916 < room_5)) {
                            uint _e919 = length_var;
                            ivec3 _e922 = cell_1;
                            uvec4 _e924 = words(_e922, 0u);
                            b_path[(at_9 + _e919)] = _e924;
                        }
                        uint _e925 = length_var;
                        length_var = (_e925 + 1u);
                    }
                }
                continue;
            }
            uint _e928 = state;
            ivec3 _e929 = cell_1;
            uint _e930 = walk_buf8_(_e866, _e929, _e853, within, before_var_1, base_11, items_room);
            state = (_e928 | _e930);
            ivec3 _e932 = cell_1;
            uint _e933 = place(_e932);
            uint _e934 = place(_e853);
            count_3 = 0u;
            w_1 = _e934;
            while(true) {
                uint _e938 = w_1;
)"
R"(                if ((_e938 != _e933)) {
                    uint _e942 = w_1;
                    uint _e943 = none();
                    local_4 = (_e942 != _e943);
                } else {
                    local_4 = false;
                }
                bool _e946 = local_4;
                if (_e946) {
                } else {
                    break;
                }
                {
                    uint _e947 = count_3;
                    count_3 = (_e947 + 1u);
                    uint _e951 = w_1;
                    uint _e954 = b_scratch[(before_var_1 + _e951)];
                    w_1 = _e954;
                }
            }
            uint _e955 = length_var;
            uint _e956 = count_3;
            length_var = (_e955 + _e956);
            uint _e958 = length_var;
            k = _e958;
            w_1 = _e934;
            while(true) {
                uint _e960 = w_1;
                if ((_e960 != _e933)) {
                    uint _e964 = w_1;
                    uint _e965 = none();
                    local_5 = (_e964 != _e965);
                } else {
                    local_5 = false;
                }
                bool _e968 = local_5;
                if (_e968) {
                } else {
                    break;
                }
                {
                    uint _e969 = k;
                    k = (_e969 - 1u);
                    uint _e972 = k;
                    if ((_e972 < room_5)) {
                        uint _e975 = k;
                        uint _e978 = w_1;
                        ivec3 _e979 = cell_of(_e866, _e978);
                        uvec4 _e981 = words(_e979, 0u);
                        b_path[(at_9 + _e975)] = _e981;
                    }
                    uint _e983 = w_1;
                    uint _e986 = b_scratch[(before_var_1 + _e983)];
                    w_1 = _e986;
                }
            }
        }
    }
    uint _e987 = length_var;
    if ((_e987 > room_5)) {
        uint _e989 = state;
        state = (_e989 | 4u);
    }
    uint _e997 = settled;
    uint _e998 = length_var;
    uint _e999 = state;
    b_results[(2u * i)] = uvec4(1u, _e997, _e998, _e999);
    uint _e1009 = end;
    uint _e1015 = b_scratch[((own + (7u * _e1009)) + 3u)];
    uint _e1016 = crossings;
    uint _e1018 = seen.cells;
    b_results[((2u * i) + 1u)] = uvec4(_e1015, _e1016, _e1018, 0u);
    return;
}

)"))};

inline Kernel costsWithin() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27}), 4};
}

inline Kernel search() {
    return {joined(kMetal, {0, 1, 2, 25, 26, 27, 28, 8, 9, 11, 29, 7, 30, 31, 4, 32, 6, 12, 13, 33, 34, 14, 35, 36, 37, 38, 16, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58}),
            joined(kGlsl, {0, 28, 29, 30, 31, 32, 33, 34, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62}), 7};
}

} // namespace nemi::compute::brick_paths
