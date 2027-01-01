// Made by tools/fledge/shaders.py from sparse_paths.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::sparse_paths {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S5_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 extra;
    uint4 pace;
};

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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool same(int3 a, int3 b) {
    return ((a.x == b.x) && (a.y == b.y)) && (a.z == b.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 brick(int3 cell) {
    return int3(cell.x >> 3, cell.y >> 3, cell.z >> 3);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint place(int3 cell) {
    return uint(cell.x & 7) + (8u * (uint(cell.y & 7) + (8u * uint(cell.z & 7))));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide op_add(S5_Wide a, S5_Wide b) {
    uint low = a.low + b.low;
    return S5_Wide{low, (a.high + b.high) + select(uint(0), uint(1), low < a.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide product_u32(uint a, uint b) {
    uint a0 = a & 65535u;
    uint a1 = a >> 16;
    uint b0 = b & 65535u;
    uint b1 = b >> 16;
    uint p00 = a0 * b0;
    uint p01 = a0 * b1;
    uint p10 = a1 * b0;
    uint middle = ((p00 >> 16) + (p01 & 65535u)) + (p10 & 65535u);
    return S5_Wide{(p00 & 65535u) | (middle << 16), (((a1 * b1) + (p01 >> 16)) + (p10 >> 16)) + (middle >> 16)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide product(int a, int b) {
    S5_Wide p = product_u32(uint(a), uint(b));
    return S5_Wide{p.low, (p.high - select(uint(0), uint(b), a < 0)) - select(uint(0), uint(a), b < 0)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool below(S5_Wide a, S5_Wide b) {
    return (a.high < b.high) || ((a.high == b.high) && (a.low < b.low));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide _half(S5_Wide a) {
    return S5_Wide{(a.low >> 1) | (a.high << 31), a.high >> 1};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide op_sub(S5_Wide a, S5_Wide b) {
    return S5_Wide{a.low - b.low, (a.high - b.high) - select(uint(0), uint(1), a.low < b.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint root(S5_Wide a) {
    S5_Wide left = a;
    S5_Wide r = S5_Wide{uint(0), uint(0)};
    S5_Wide bit = S5_Wide{uint(0), uint(1073741824)};
    if (a.high == 0u) {
        bit = S5_Wide{uint(1073741824), uint(0)};
    }
    while (below(left, bit) && ((bit.low | bit.high) != 0u)) {
        bit = _half(_half(bit));
    }
    while ((bit.low | bit.high) != 0u) {
        S5_Wide next = op_add(r, bit);
        r = _half(r);
        if (!below(left, next)) {
            left = op_sub(left, next);
            r = op_add(r, bit);
        }
        bit = _half(_half(bit));
    }
    return r.low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint span(int3 d) {
    int3 a = abs(d);
    S5_Wide squares = op_add(op_add(product(a.x, a.x), product(a.y, a.y)), product(a.z, a.z));
    S5_Wide hundred = product_u32(squares.low, uint(100));
    return root(S5_Wide{hundred.low, hundred.high + (squares.high * 100u)});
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint settled() {
    return uint(1073741824);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint flag() {
    return uint(2147483648u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint place_of(uint word) {
    return word & 1073741823u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int lane(int3 v, int k) {
    if (k == 0) {
        return v.x;
    }
    if (k == 1) {
        return v.y;
    }
    return v.z;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool sooner(int n, int size_, int other_n, int other_size) {
    return below(product(2 * n + 1, other_size), product(2 * other_n + 1, size_));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide ratio(S5_Wide a, uint b) {
    if (a.high == 0u) {
        return S5_Wide{a.low / b, uint(0)};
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
    return S5_Wide{low, high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int done(int n, int best_size, int size_) {
    if (size_ == 0) {
        return 0;
    }
    S5_Wide p = product(2 * n + 1, size_);
    uint low = p.low + uint(best_size - 1);
    S5_Wide q = ratio(S5_Wide{low, p.high + select(uint(0), uint(1), low < p.low)}, uint(2 * best_size));
    if ((q.high != 0u) || (q.low > uint(size_))) {
        return size_;
    }
    return int(q.low);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int is_axis(int k, int axis) {
    return select(0, 1, k == axis);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int axes(int3 d) {
    return abs(d.x) + abs(d.y) + abs(d.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 way(int k) {
    int m = select(k + 1, k, k < 13);
    return int3((m % 3) - 1, ((m / 3) % 3) - 1, m / 9 - 1);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool key_before(uint2 a, uint2 b) {
    if (a.y != b.y) {
        return a.y < b.y;
    }
    return a.x < b.x;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 corner_buf4(const device uint* words, uint at) {
    return int3(int(words[at]), int(words[at + 1u]), int(words[at + 2u]));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 cell_of_buf5(const device uint* volume, uint2 k) {
    return corner_buf4(volume, uint(0)) + int3(int(k.y >> 8), int(((k.y & 255u) << 12) | (k.x >> 20)), int(k.x & 1048575u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 end_cell_buf6(const device uint* volume, uint ends, uint number) {
    uint at = ((ends + 1u) + (3u * volume[ends])) + (2u * number);
    return cell_of_buf5(volume, uint2(volume[at], volume[at + 1u]));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint table_of_buf7(const device uint* volume, uint ends) {
    return (ends + 1u) + (5u * volume[ends]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint guess_buf8(const device uint* volume, device uint* scratch, uint ends, uint count, uint at, int3 goal, int3 cell) {
    uint best = span(cell - goal);
    if (count == 0u) {
        return best;
    }
    uint table = table_of_buf7(volume, ends);
    for (int e = 0, e_end2 = int(count); e < e_end2; e++) {
        int3 start = end_cell_buf6(volume, ends, row_buf3(volume, table, uint(2), uint(e)).x);
        best = min(best, sum(span(cell - start), scratch[at + uint(e)]));
    }
    return best;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint look_buf9(device uint* scratch, uint table, uint room, uint2 k, bool add) {
    uint h = (k.x * 2654435761u) ^ (k.y * 2246822519u);
    h = h ^ (h >> 15);
    uint place_var = h % room;
    for (int turn = 0, turn_end3 = int(room); turn < turn_end3; turn++) {
        uint at = table + (4u * place_var);
        uint high = scratch[at + 1u];
        if (high == none()) {
            if (!add) {
                return high;
            }
            scratch[at] = k.x;
            scratch[at + 1u] = k.y;
            scratch[at + 2u] = none();
            scratch[at + 3u] = uint(1073741823);
            return place_var;
        }
        if ((high == k.y) && (scratch[at] == k.x)) {
            return place_var;
        }
        place_var = place_var + 1u;
        if (place_var == room) {
            place_var = uint(0);
        }
    }
    return none();
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint2 key_buf10(const device uint* volume, int3 cell) {
    int3 d = cell - corner_buf4(volume, uint(0));
    return uint2((uint(d.y & 4095) << 20) | uint(d.z), (uint(d.x) << 8) | (uint(d.y) >> 12));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int find_buf11(const device uint* words, uint base, uint count, int3 key_var) {
    uint low = uint(0);
    uint high = count;
    while (low < high) {
        uint m = (low + high) / 2u;
        if (before(corner_buf4(words, base + (3u * m)), key_var)) {
            low = m + 1u;
        } else {
            high = m;
        }
    }
    if (low < count) {
        if (same(corner_buf4(words, base + (3u * low)), key_var)) {
            return int(low);
        }
    }
    return -1;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool inside_buf12(const device uint* words, int3 cell) {
    int3 low = corner_buf4(words, uint(0));
    int3 high = corner_buf4(words, uint(3));
    return (((((cell.x >= low.x) && (cell.y >= low.y)) && (cell.z >= low.z)) && (cell.x < high.x)) && (cell.y < high.y)) && (cell.z < high.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool solid_buf13(const device uint* words, int3 cell) {
    if (!inside_buf12(words, cell)) {
        return true;
    }
    uint count = words[7];
    int b = find_buf11(words, uint(8), count, brick(cell));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint first_buf14(const device uint* words, uint table, uint list, uint key_var) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint end_number_buf15(const device uint* volume, uint ends, uint2 k) {
    uint count = volume[ends];
    uint low = uint(0);
    uint high = count;
    while (low < high) {
        uint m = (low + high) / 2u;
        uint at = (ends + 1u) + (3u * m);
        if (key_before(uint2(volume[at], volume[at + 1u]), k)) {
            low = m + 1u;
        } else {
            high = m;
        }
    }
    if (low < count) {
        uint at = (ends + 1u) + (3u * low);
        if ((volume[at] == k.x) && (volume[at + 1u] == k.y)) {
            return volume[at + 2u];
        }
    }
    return none();
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool may_step_buf16(const device uint* words, int3 cell, int3 d) {
    if (solid_buf13(words, cell + d)) {
        return false;
    }
    if (axes(d) == 1) {
        return true;
    }
    if (d.x != 0) {
        if (solid_buf13(words, cell + int3(d.x, 0, 0))) {
            return false;
        }
    }
    if (d.y != 0) {
        if (solid_buf13(words, cell + int3(0, d.y, 0))) {
            return false;
        }
    }
    if (d.z != 0) {
        if (solid_buf13(words, cell + int3(0, 0, d.z))) {
            return false;
        }
    }
    return true;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint kind_buf17(const device uint* words, int3 key_var) {
    int b = find_buf11(words, uint(8), words[7], key_var);
    if (b < 0) {
        return select(uint(0), uint(1), words[6] != 0u);
    }
    return words[(8u + (3u * words[7])) + uint(b)] & 3u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 sight_buf18(const device uint* volume, int3 a, int3 b, bool leap) {
    if (solid_buf13(volume, a)) {
        return uint4(0u, 0u, 0u, 0u);
    }
    int3 size_ = abs(b - a);
    int3 way_var = int3(select(1, -1, b.x < a.x), select(1, -1, b.y < a.y), select(1, -1, b.z < a.z));
    int3 low = corner_buf4(volume, uint(0));
    int3 high = corner_buf4(volume, uint(3));
    int3 n = int3(0, 0, 0);
    int3 cell = a;
    uint crossed = uint(0);
    uint steps = uint(0);
    uint leaps = uint(0);
    int3 brick_var = int3(0, 0, 0);
    uint kind_var = uint(3);
    for (int turn = 0, turn_end4 = (size_.x + size_.y + size_.z + 2); turn < turn_end4; turn++) {
        if (same(n, size_)) {
            return uint4(1u, crossed, steps, leaps);
        }
        if (leap) {
            int3 now = brick(cell);
            if ((kind_var == 3u) || (!same(now, brick_var))) {
                brick_var = now;
                kind_var = kind_buf17(volume, now);
            }
            if (kind_var == 0u) {
                int best = -1;
                int best_n = 0;
                int best_size = 0;
                for (int k = 0, k_end5 = 3; k < k_end5; k++) {
                    int whole = lane(size_, k);
                    if (whole == 0) {
                        continue;
                    }
                    int start = max(lane(brick_var, k) * 8, lane(low, k));
                    int end = min(lane(brick_var, k) * 8 + 8, lane(high, k));
                    int left = select(lane(cell, k) - start, end - 1 - lane(cell, k), lane(way_var, k) > 0);
                    int last = lane(n, k) + left;
                    if (last >= whole) {
                        continue;
                    }
                    if (best >= 0) {
                        if (!sooner(last, whole, best_n, best_size)) {
                            continue;
                        }
                    }
                    best = k;
                    best_n = last;
                    best_size = whole;
                }
                int3 next = size_;
                if (best >= 0) {
                    next = int3(done(best_n, best_size, size_.x), done(best_n, best_size, size_.y), done(best_n, best_size, size_.z));
                    if (best == 0) {
                        next.x = best_n;
                    }
                    if (best == 1) {
                        next.y = best_n;
                    }
                    if (best == 2) {
                        next.z = best_n;
                    }
                }
                uint more = uint(next.x - n.x + next.y - n.y + next.z - n.z);
                if (more != 0u) {
                    crossed = crossed + more;
                    n = next;
                    cell = a + way_var * n;
                    leaps = leaps + 1u;
                }
                if (best < 0) {
                    return uint4(1u, crossed, steps, leaps);
                }
            }
        }
        int first_var = -1;
        int first_n = 0;
        int first_size = 0;
        for (int k = 0, k_end6 = 3; k < k_end6; k++) {
            int at = lane(n, k);
            int whole = lane(size_, k);
            if (at >= whole) {
                continue;
            }
            if (first_var >= 0) {
                if (!sooner(at, whole, first_n, first_size)) {
                    continue;
                }
            }
            first_var = k;
            first_n = at;
            first_size = whole;
        }
        int3 on = int3(0, 0, 0);
        for (int k = 0, k_end7 = 3; k < k_end7; k++) {
            int at = lane(n, k);
            int whole = lane(size_, k);
            if (at >= whole) {
                continue;
            }
            if (sooner(first_n, first_size, at, whole)) {
                continue;
            }
            on = on + int3(is_axis(k, 0), is_axis(k, 1), is_axis(k, 2));
        }
        if (!may_step_buf16(volume, cell, way_var * on)) {
            return uint4(0u, crossed, steps, leaps);
        }
        cell = cell + way_var * on;
        n = n + on;
        crossed = crossed + uint(on.x + on.y + on.z);
        steps = steps + 1u;
    }
    return uint4(0u, crossed, steps, leaps);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 pop_buf19(device uint4* heap, uint base, uint n) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void weigh_buf20(const device uint* volume, device uint* scratch, uint ends, uint count, uint at, int3 goal) {
    uint table = table_of_buf7(volume, ends);
    for (int e = 0, e_end8 = int(count); e < e_end8; e++) {
        uint4 link = row_buf3(volume, table, uint(2), uint(e));
        scratch[at + uint(e)] = sum(link.z, span(end_cell_buf6(volume, ends, link.y) - goal));
        scratch[(at + count) + uint(e)] = uint(0);
    }
    for (int turn = 0, turn_end9 = int(count); turn < turn_end9; turn++) {
        uint best = count;
        uint least = none();
        for (int e = 0, e_end10 = int(count); e < e_end10; e++) {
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
        int3 start = end_cell_buf6(volume, ends, row_buf3(volume, table, uint(2), best).x);
        for (int f = 0, f_end11 = int(count); f < f_end11; f++) {
            if (scratch[(at + count) + uint(f)] != 0u) {
                continue;
            }
            uint4 link = row_buf3(volume, table, uint(2), uint(f));
            uint sum_var = sum(sum(link.z, span(end_cell_buf6(volume, ends, link.y) - start)), least);
            if (sum_var < scratch[at + uint(f)]) {
                scratch[at + uint(f)] = sum_var;
            }
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* volume [[buffer(0)]], const device uint4* queries [[buffer(1)]], device uint* scratch [[buffer(2)]], device uint4* items [[buffer(3)]], device uint4* results [[buffer(4)]], device uint* path [[buffer(5)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    bool late = params.info.y == 1u;
    uint places = params.info.z;
    uint room = params.info.w;
    uint ends = params.extra.y;
    uint table = i * params.extra.w;
    uint weights = table + (4u * places);
    uint base = i * room;
    uint kept = (table + params.extra.w) - 16u;
    uint4 first_var = queries[2u * i];
    uint4 second = queries[(2u * i) + 1u];
    int3 from = int3(int(first_var.x), int(first_var.y), int(first_var.z));
    int3 goal = int3(int(second.x), int(second.y), int(second.z));
    uint links_table = uint(0);
    uint edges = uint(0);
    if (params.extra.z != 0u) {
        links_table = table_of_buf7(volume, ends);
        edges = volume[links_table];
    }
    uint n = uint(0);
    uint state = uint(0);
    uint count = uint(0);
    uint start = uint(0);
    uint nearest = uint(0);
    uint least = uint(0);
    uint2 nearest_key = uint2(0u, 0u);
    if (params.pace.y != 0u) {
        scratch[kept + 8u] = uint(1);
        if (solid_buf13(volume, from) || solid_buf13(volume, goal)) {
            results[i] = uint4(32u, 0u, 0u, none());
            return;
        }
        for (int c = 0, c_end12 = int(places); c < c_end12; c++) {
            scratch[(table + (4u * uint(c))) + 1u] = none();
        }
        if (edges != 0u) {
            weigh_buf20(volume, scratch, ends, edges, weights, goal);
        }
        nearest_key = key_buf10(volume, from);
        start = look_buf9(scratch, table, places, nearest_key, true);
        scratch[(table + (4u * start)) + 2u] = uint(0);
        scratch[(table + (4u * start)) + 3u] = start;
        nearest = start;
        least = guess_buf8(volume, scratch, ends, edges, weights, goal, from);
        n = offer_buf1(items, base, room, n, uint4(least, least, nearest_key.y, nearest_key.x));
        scratch[kept + 8u] = uint(0);
    } else {
        if (scratch[kept + 8u] != 0u) {
            return;
        }
        n = scratch[kept];
        state = scratch[kept + 1u];
        count = scratch[kept + 2u];
        nearest = scratch[kept + 3u];
        least = scratch[kept + 4u];
        nearest_key = uint2(scratch[kept + 5u], scratch[kept + 6u]);
        start = scratch[kept + 7u];
    }
    uint end = start;
    uint turns = uint(0);
    bool found = false;
    bool full = false;
    while ((n > 0u) && (!full)) {
        if ((params.pace.x != 0u) && (turns >= params.pace.x)) {
            scratch[kept] = n;
            scratch[kept + 1u] = state;
            scratch[kept + 2u] = count;
            scratch[kept + 3u] = nearest;
            scratch[kept + 4u] = least;
            scratch[kept + 5u] = nearest_key.x;
            scratch[kept + 6u] = nearest_key.y;
            scratch[kept + 7u] = start;
            results[i] = uint4(64u, count, 0u, none());
            return;
        }
        turns = turns + 1u;
        uint4 top = pop_buf19(items, base, n);
        n = n - 1u;
        uint2 k = uint2(top.w, top.z);
        uint u = look_buf9(scratch, table, places, k, false);
        uint at = table + (4u * u);
        uint before_var = scratch[at + 3u];
        if (((before_var & settled()) != 0u) || (top.x != sum(scratch[at + 2u], top.y))) {
            continue;
        }
        int3 cell = cell_of_buf5(volume, k);
        if ((late && (u != start)) && ((before_var & flag()) == 0u)) {
            uint last = table + (4u * place_of(before_var));
            int3 last_cell = cell_of_buf5(volume, uint2(scratch[last], scratch[last + 1u]));
            if (sight_buf18(volume, last_cell, cell, true).x == 0u) {
                uint best = none();
                uint best_place = place_of(before_var);
                uint by_link = uint(0);
                for (int s = 0, s_end13 = 26; s < s_end13; s++) {
                    int3 d = way(s);
                    if (!inside_buf12(volume, cell + d)) {
                        continue;
                    }
                    uint there = look_buf9(scratch, table, places, key_buf10(volume, cell + d), false);
                    if (there == none()) {
                        continue;
                    }
                    if ((scratch[(table + (4u * there)) + 3u] & settled()) == 0u) {
                        continue;
                    }
                    if (!may_step_buf16(volume, cell + d, -d)) {
                        continue;
                    }
                    uint sum_var = sum(scratch[(table + (4u * there)) + 2u], span(d));
                    if (sum_var < best) {
                        best = sum_var;
                        best_place = there;
                        by_link = uint(0);
                    }
                }
                if (edges != 0u) {
                    uint number = end_number_buf15(volume, ends, k);
                    if (number != none()) {
                        for (int j = int(first_buf14(volume, links_table, uint(1), number)), j_end14 = int(edges); j < j_end14; j++) {
                            uint4 link = row_buf3(volume, links_table, uint(1), uint(j));
                            if (link.x != number) {
                                break;
                            }
                            if ((link.w & flag()) != 0u) {
                                continue;
                            }
                            uint there = look_buf9(scratch, table, places, key_buf10(volume, end_cell_buf6(volume, ends, link.y)), false);
                            if (there == none()) {
                                continue;
                            }
                            if ((scratch[(table + (4u * there)) + 3u] & settled()) == 0u) {
                                continue;
                            }
                            uint sum_var = sum(scratch[(table + (4u * there)) + 2u], link.z);
                            if (sum_var < best) {
                                best = sum_var;
                                best_place = there;
                                by_link = flag();
                            }
                        }
                    }
                }
                scratch[at + 2u] = best;
                before_var = best_place | by_link;
            }
        }
        scratch[at + 3u] = before_var | settled();
        if (same(cell, goal)) {
            found = true;
            end = u;
            break;
        }
        if (count >= first_var.w) {
            break;
        }
        count = count + 1u;
        if ((top.y < least) || ((top.y == least) && key_before(k, nearest_key))) {
            nearest = u;
            least = top.y;
            nearest_key = k;
        }
        uint here = scratch[at + 2u];
        uint last = place_of(before_var);
        int3 last_cell = cell_of_buf5(volume, uint2(scratch[table + (4u * last)], scratch[(table + (4u * last)) + 1u]));
        uint last_cost = scratch[(table + (4u * last)) + 2u];
        for (int s = 0, s_end15 = 26; s < s_end15; s++) {
            int3 d = way(s);
            if (!may_step_buf16(volume, cell, d)) {
                continue;
            }
            int3 next = cell + d;
            uint2 next_key = key_buf10(volume, next);
            uint there = look_buf9(scratch, table, places, next_key, false);
            if (there != none()) {
                if ((scratch[(table + (4u * there)) + 3u] & settled()) != 0u) {
                    continue;
                }
            }
            bool straight = false;
            if ((before_var & flag()) == 0u) {
                straight = late;
                if (!late) {
                    straight = sight_buf18(volume, last_cell, next, true).x != 0u;
                }
            }
            uint cost = uint(0);
            if (straight) {
                cost = sum(last_cost, span(last_cell - next));
            } else {
                cost = sum(here, span(d));
            }
            if (there == none()) {
                there = look_buf9(scratch, table, places, next_key, true);
                if (there == none()) {
                    state = state | 8u;
                    full = true;
                    break;
                }
            }
            if (cost >= scratch[(table + (4u * there)) + 2u]) {
                continue;
            }
            scratch[(table + (4u * there)) + 2u] = cost;
            scratch[(table + (4u * there)) + 3u] = select(u, last, straight);
            uint h = guess_buf8(volume, scratch, ends, edges, weights, goal, next);
            uint m = offer_buf1(items, base, room, n, uint4(sum(cost, h), h, next_key.y, next_key.x));
            if (m == n) {
                state = state | 2u;
            }
            n = m;
        }
        if ((edges == 0u) || full) {
            continue;
        }
        uint number = end_number_buf15(volume, ends, k);
        if (number == none()) {
            continue;
        }
        for (int j = int(first_buf14(volume, links_table, uint(0), number)), j_end16 = int(edges); j < j_end16; j++) {
            uint4 link = row_buf3(volume, links_table, uint(0), uint(j));
            if (link.x != number) {
                break;
            }
            if ((link.w & flag()) != 0u) {
                continue;
            }
            int3 next = end_cell_buf6(volume, ends, link.y);
            if (solid_buf13(volume, next)) {
                continue;
            }
            uint2 next_key = key_buf10(volume, next);
            uint there = look_buf9(scratch, table, places, next_key, true);
            if (there == none()) {
                state = state | 8u;
                full = true;
                break;
            }
            if ((scratch[(table + (4u * there)) + 3u] & settled()) != 0u) {
                continue;
            }
            uint cost = sum(here, link.z);
            if (cost >= scratch[(table + (4u * there)) + 2u]) {
                continue;
            }
            scratch[(table + (4u * there)) + 2u] = cost;
            scratch[(table + (4u * there)) + 3u] = u | flag();
            uint h = guess_buf8(volume, scratch, ends, edges, weights, goal, next);
            uint m = offer_buf1(items, base, room, n, uint4(sum(cost, h), h, next_key.y, next_key.x));
            if (m == n) {
                state = state | 2u;
            }
            n = m;
        }
    }
    scratch[kept + 8u] = uint(1);
    if (full) {
        results[i] = uint4(state, count, 0u, none());
        return;
    }
    if (!found) {
        end = nearest;
    }
    uint length_ = uint(1);
    uint c = end;
    while (c != start) {
        length_ = length_ + 1u;
        c = place_of(scratch[(table + (4u * c)) + 3u]);
    }
    if (length_ > params.extra.x) {
        state = state | 4u;
    } else {
        uint k = (i * params.extra.x) + length_;
        c = end;
        while (true) {
            uint at = table + (4u * c);
            uint before_var = scratch[at + 3u];
            k = k - 1u;
            path[2u * k] = scratch[at];
            path[(2u * k) + 1u] = scratch[at + 1u] | select(before_var & flag(), uint(0), c == start);
            if (c == start) {
                break;
            }
            c = place_of(before_var);
        }
    }
    results[i] = uint4(state | select(uint(16), uint(1), found), count, length_, scratch[(table + (4u * end)) + 2u]);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 corner_buf0(const device uint* words, uint at) {
    return int3(int(words[at]), int(words[at + 1u]), int(words[at + 2u]));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int find_buf1(const device uint* words, uint base, uint count, int3 key) {
    uint low = uint(0);
    uint high = count;
    while (low < high) {
        uint m = (low + high) / 2u;
        if (before(corner_buf0(words, base + (3u * m)), key)) {
            low = m + 1u;
        } else {
            high = m;
        }
    }
    if (low < count) {
        if (same(corner_buf0(words, base + (3u * low)), key)) {
            return int(low);
        }
    }
    return -1;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool inside_buf2(const device uint* words, int3 cell) {
    int3 low = corner_buf0(words, uint(0));
    int3 high = corner_buf0(words, uint(3));
    return (((((cell.x >= low.x) && (cell.y >= low.y)) && (cell.z >= low.z)) && (cell.x < high.x)) && (cell.y < high.y)) && (cell.z < high.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool solid_buf3(const device uint* words, int3 cell) {
    if (!inside_buf2(words, cell)) {
        return true;
    }
    uint count = words[7];
    int b = find_buf1(words, uint(8), count, brick(cell));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool may_step_buf4(const device uint* words, int3 cell, int3 d) {
    if (solid_buf3(words, cell + d)) {
        return false;
    }
    if (axes(d) == 1) {
        return true;
    }
    if (d.x != 0) {
        if (solid_buf3(words, cell + int3(d.x, 0, 0))) {
            return false;
        }
    }
    if (d.y != 0) {
        if (solid_buf3(words, cell + int3(0, d.y, 0))) {
            return false;
        }
    }
    if (d.z != 0) {
        if (solid_buf3(words, cell + int3(0, 0, d.z))) {
            return false;
        }
    }
    return true;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint kind_buf5(const device uint* words, int3 key) {
    int b = find_buf1(words, uint(8), words[7], key);
    if (b < 0) {
        return select(uint(0), uint(1), words[6] != 0u);
    }
    return words[(8u + (3u * words[7])) + uint(b)] & 3u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 sight_buf6(const device uint* volume, int3 a, int3 b, bool leap) {
    if (solid_buf3(volume, a)) {
        return uint4(0u, 0u, 0u, 0u);
    }
    int3 size_ = abs(b - a);
    int3 way = int3(select(1, -1, b.x < a.x), select(1, -1, b.y < a.y), select(1, -1, b.z < a.z));
    int3 low = corner_buf0(volume, uint(0));
    int3 high = corner_buf0(volume, uint(3));
    int3 n = int3(0, 0, 0);
    int3 cell = a;
    uint crossed = uint(0);
    uint steps = uint(0);
    uint leaps = uint(0);
    int3 brick_var = int3(0, 0, 0);
    uint kind_var = uint(3);
    for (int turn = 0, turn_end2 = (size_.x + size_.y + size_.z + 2); turn < turn_end2; turn++) {
        if (same(n, size_)) {
            return uint4(1u, crossed, steps, leaps);
        }
        if (leap) {
            int3 now = brick(cell);
            if ((kind_var == 3u) || (!same(now, brick_var))) {
                brick_var = now;
                kind_var = kind_buf5(volume, now);
            }
            if (kind_var == 0u) {
                int best = -1;
                int best_n = 0;
                int best_size = 0;
                for (int k = 0, k_end3 = 3; k < k_end3; k++) {
                    int whole = lane(size_, k);
                    if (whole == 0) {
                        continue;
                    }
                    int start = max(lane(brick_var, k) * 8, lane(low, k));
                    int end = min(lane(brick_var, k) * 8 + 8, lane(high, k));
                    int left = select(lane(cell, k) - start, end - 1 - lane(cell, k), lane(way, k) > 0);
                    int last = lane(n, k) + left;
                    if (last >= whole) {
                        continue;
                    }
                    if (best >= 0) {
                        if (!sooner(last, whole, best_n, best_size)) {
                            continue;
                        }
                    }
                    best = k;
                    best_n = last;
                    best_size = whole;
                }
                int3 next = size_;
                if (best >= 0) {
                    next = int3(done(best_n, best_size, size_.x), done(best_n, best_size, size_.y), done(best_n, best_size, size_.z));
                    if (best == 0) {
                        next.x = best_n;
                    }
                    if (best == 1) {
                        next.y = best_n;
                    }
                    if (best == 2) {
                        next.z = best_n;
                    }
                }
                uint more = uint(next.x - n.x + next.y - n.y + next.z - n.z);
                if (more != 0u) {
                    crossed = crossed + more;
                    n = next;
                    cell = a + way * n;
                    leaps = leaps + 1u;
                }
                if (best < 0) {
                    return uint4(1u, crossed, steps, leaps);
                }
            }
        }
        int first = -1;
        int first_n = 0;
        int first_size = 0;
        for (int k = 0, k_end4 = 3; k < k_end4; k++) {
            int at = lane(n, k);
            int whole = lane(size_, k);
            if (at >= whole) {
                continue;
            }
            if (first >= 0) {
                if (!sooner(at, whole, first_n, first_size)) {
                    continue;
                }
            }
            first = k;
            first_n = at;
            first_size = whole;
        }
        int3 on = int3(0, 0, 0);
        for (int k = 0, k_end5 = 3; k < k_end5; k++) {
            int at = lane(n, k);
            int whole = lane(size_, k);
            if (at >= whole) {
                continue;
            }
            if (sooner(first_n, first_size, at, whole)) {
                continue;
            }
            on = on + int3(is_axis(k, 0), is_axis(k, 1), is_axis(k, 2));
        }
        if (!may_step_buf4(volume, cell, way * on)) {
            return uint4(0u, crossed, steps, leaps);
        }
        cell = cell + way * on;
        n = n + on;
        crossed = crossed + uint(on.x + on.y + on.z);
        steps = steps + 1u;
    }
    return uint4(0u, crossed, steps, leaps);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* volume [[buffer(0)]], const device uint4* ends [[buffer(1)]], device uint4* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint4 a = ends[2u * i];
    uint4 b = ends[(2u * i) + 1u];
    out[i] = sight_buf6(volume, int3(int(a.x), int(a.y), int(a.z)), int3(int(b.x), int(b.y), int(b.z)), a.w != 0u);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S5_Wide {
    uint low;
    uint high;
};
struct Params {
    uvec4 info;
    uvec4 extra;
    uvec4 pace;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_volume[]; };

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
NEMI_COMPUTE_GLSL(R"(bool before(ivec3 a, ivec3 b) {
    if ((a.x != b.x)) {
        return (a.x < b.x);
    }
    if ((a.y != b.y)) {
        return (a.y < b.y);
    }
    return (a.z < b.z);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool same(ivec3 a_1, ivec3 b_1) {
    return (((a_1.x == b_1.x) && (a_1.y == b_1.y)) && (a_1.z == b_1.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 brick(ivec3 cell) {
    return ivec3((cell.x >> 3u), (cell.y >> 3u), (cell.z >> 3u));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint none() {
    return 4294967295u;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint sum(uint a_2, uint b_2) {
    uint _e3 = none();
    return (((a_2 + b_2) < a_2) ? _e3 : (a_2 + b_2));
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide op_add(S5_Wide a_3, S5_Wide b_3) {
    uint low_5 = (a_3.low + b_3.low);
    return S5_Wide(low_5, ((a_3.high + b_3.high) + ((low_5 < a_3.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide product_u32_(uint a_4, uint b_4) {
    uint a0_ = (a_4 & 65535u);
    uint a1_ = (a_4 >> 16u);
    uint b0_ = (b_4 & 65535u);
    uint b1_ = (b_4 >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S5_Wide(((p00_ & 65535u) | (middle << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide product(int a_5, int b_5) {
    S5_Wide _e4 = product_u32_(uint(a_5), uint(b_5));
    return S5_Wide(_e4.low, ((_e4.high - ((a_5 < 0) ? uint(b_5) : 0u)) - ((b_5 < 0) ? uint(a_5) : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool below(S5_Wide a_6, S5_Wide b_6) {
    return ((a_6.high < b_6.high) || ((a_6.high == b_6.high) && (a_6.low < b_6.low)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide _half(S5_Wide a_7) {
    return S5_Wide(((a_7.low >> 1u) | (a_7.high << 31u)), (a_7.high >> 1u));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint root(S5_Wide a_8) {
    S5_Wide left = S5_Wide(0u, 0u);
    S5_Wide r = S5_Wide(0u, 0u);
    S5_Wide bit = S5_Wide(0u, 1073741824u);
    left = a_8;
    if ((a_8.high == 0u)) {
        bit = S5_Wide(1073741824u, 0u);
    }
    while(true) {
        S5_Wide _e16 = left;
        S5_Wide _e17 = bit;
        bool _e18 = below(_e16, _e17);
        uint _e20 = bit.low;
        uint _e22 = bit.high;
        if ((_e18 && ((_e20 | _e22) != 0u))) {
        } else {
            break;
        }
        {
            S5_Wide _e27 = bit;
            S5_Wide _e28 = _half(_e27);
            S5_Wide _e29 = _half(_e28);
            bit = _e29;
        }
    }
    while(true) {
        uint _e31 = bit.low;
        uint _e33 = bit.high;
        if (((_e31 | _e33) != 0u)) {
        } else {
            break;
        }
        {
            S5_Wide _e37 = r;
            S5_Wide _e38 = bit;
            S5_Wide _e39 = op_add(_e37, _e38);
            S5_Wide _e40 = r;
            S5_Wide _e41 = _half(_e40);
            r = _e41;
            S5_Wide _e42 = left;
            bool _e43 = below(_e42, _e39);
            if (!(_e43)) {
                S5_Wide a_1_ = left;
                left = S5_Wide((a_1_.low - _e39.low), ((a_1_.high - _e39.high) - ((a_1_.low < _e39.low) ? 1u : 0u)));
                S5_Wide _e60 = r;
                S5_Wide _e61 = bit;
                S5_Wide _e62 = op_add(_e60, _e61);
                r = _e62;
            }
            S5_Wide _e63 = bit;
            S5_Wide _e64 = _half(_e63);
            S5_Wide _e65 = _half(_e64);
            bit = _e65;
        }
    }
    uint _e67 = r.low;
    return _e67;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint span(ivec3 d) {
    ivec3 a_14 = abs(d);
    S5_Wide _e4 = product(a_14.x, a_14.x);
    S5_Wide _e7 = product(a_14.y, a_14.y);
    S5_Wide _e8 = op_add(_e4, _e7);
    S5_Wide _e11 = product(a_14.z, a_14.z);
    S5_Wide _e12 = op_add(_e8, _e11);
    S5_Wide _e15 = product_u32_(_e12.low, 100u);
    uint _e23 = root(S5_Wide(_e15.low, (_e15.high + (_e12.high * 100u))));
    return _e23;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool heap_before(uvec4 a_9, uvec4 b_7) {
    if ((a_9.x != b_7.x)) {
        return (a_9.x < b_7.x);
    }
    if ((a_9.y != b_7.y)) {
        return (a_9.y < b_7.y);
    }
    if ((a_9.z != b_7.z)) {
        return (a_9.z < b_7.z);
    }
    return (a_9.w < b_7.w);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint settled() {
    return 1073741824u;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint flag() {
    return 2147483648u;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint place_of(uint word) {
    return (word & 1073741823u);
}

)"),
NEMI_COMPUTE_GLSL(R"(int lane(ivec3 v, int k_2) {
    if ((k_2 == 0)) {
        return v.x;
    }
    if ((k_2 == 1)) {
        return v.y;
    }
    return v.z;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool sooner(int n_1, int size, int other_n, int other_size) {
    S5_Wide _e8 = product(((2 * n_1) + 1), other_size);
    S5_Wide _e13 = product(((2 * other_n) + 1), size);
    bool _e14 = below(_e8, _e13);
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide ratio(S5_Wide a_10, uint b_8) {
    uint r_1 = 0u;
    uint low = 0u;
    int i = 0;
    if ((a_10.high == 0u)) {
        return S5_Wide((a_10.low / b_8), 0u);
    }
    uint high_4 = (a_10.high / b_8);
    uint _e11 = a_10.high;
    r_1 = (_e11 - b_8 * (_e11 / b_8));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e50 = i;
            i = (_e50 + 1);
        }
        loop_init = false;
        int _e19 = i;
        if ((_e19 < 32)) {
        } else {
            break;
        }
        {
            int _e21 = i;
            uint k_17 = uint((31 - _e21));
            uint _e25 = r_1;
            uint carry = (_e25 >> 31u);
            uint _e28 = r_1;
            r_1 = ((_e28 << 1u) | ((a_10.low >> uint(k_17)) & 1u));
            uint _e39 = r_1;
            if (((carry != 0u) || (_e39 >= b_8))) {
                uint _e42 = r_1;
                r_1 = (_e42 - b_8);
                uint _e44 = low;
                low = (_e44 | (1u << uint(k_17)));
            }
        }
    }
    uint _e52 = low;
    return S5_Wide(_e52, high_4);
}

)"),
NEMI_COMPUTE_GLSL(R"(int done(int n_2, int best_size, int size_1) {
    if ((size_1 == 0)) {
        return 0;
    }
    S5_Wide _e10 = product(((2 * n_2) + 1), size_1);
    uint low_6 = (_e10.low + uint((best_size - 1)));
    S5_Wide _e27 = ratio(S5_Wide(low_6, (_e10.high + ((low_6 < _e10.low) ? 1u : 0u))), uint((2 * best_size)));
    if (((_e27.high != 0u) || (_e27.low > uint(size_1)))) {
        return size_1;
    }
    return int(_e27.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(int is_axis(int k_3, int axis) {
    return ((k_3 == axis) ? 1 : 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 way(int k_4) {
    int m = ((k_4 < 13) ? k_4 : (k_4 + 1));
    int _e11 = (m / 3);
    return ivec3(((m - 3 * (m / 3)) - 1), ((_e11 - 3 * (_e11 / 3)) - 1), ((m / 9) - 1));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool key_before(uvec2 a_11, uvec2 b_9) {
    if ((a_11.y != b_9.y)) {
        return (a_11.y < b_9.y);
    }
    return (a_11.x < b_9.x);
}

)"),
NEMI_COMPUTE_GLSL(R"(void push_buf0_(uint base, uint n_3, uvec4 item) {
    uint k_5 = 0u;
    k_5 = n_3;
    while(true) {
        uint _e4 = k_5;
        if ((_e4 > 0u)) {
        } else {
            break;
        }
        {
            uint _e7 = k_5;
            uint above = ((_e7 - 1u) / 2u);
            uvec4 other = b_items[(base + above)];
            bool _e16 = heap_before(item, other);
            if (!(_e16)) {
                break;
            }
            uint _e19 = k_5;
            b_items[(base + _e19)] = other;
            k_5 = above;
        }
    }
    uint _e23 = k_5;
    b_items[(base + _e23)] = item;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint offer_buf1_(uint base_1, uint room, uint n_4, uvec4 item_1) {
    if ((n_4 >= room)) {
        return n_4;
    }
    push_buf0_(base_1, n_4, item_1);
    return (n_4 + 1u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 load_buf2_(uint k_6) {
    uint _e3 = b_volume[k_6];
    uint _e8 = b_volume[(k_6 + 1u)];
    uint _e13 = b_volume[(k_6 + 2u)];
    uint _e18 = b_volume[(k_6 + 3u)];
    return uvec4(_e3, _e8, _e13, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 row_buf3_(uint table, uint list, uint j_2) {
    uint _e8 = b_volume[table];
    uvec4 _e13 = load_buf2_(((table + 1u) + (4u * ((list * _e8) + j_2))));
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 corner_buf4_(uint at) {
    uint _e3 = b_volume[at];
    uint _e9 = b_volume[(at + 1u)];
    uint _e15 = b_volume[(at + 2u)];
    return ivec3(int(_e3), int(_e9), int(_e15));
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 cell_of_buf5_(uvec2 k_7) {
    ivec3 _e2 = corner_buf4_(0u);
    return (_e2 + ivec3(int((k_7.y >> 8u)), int((((k_7.y & 255u) << 12u) | (k_7.x >> 20u))), int((k_7.x & 1048575u))));
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 end_cell_buf6_(uint ends, uint number) {
    uint _e7 = b_volume[ends];
    uint at_4 = (((ends + 1u) + (3u * _e7)) + (2u * number));
    uint _e15 = b_volume[at_4];
    uint _e20 = b_volume[(at_4 + 1u)];
    ivec3 _e22 = cell_of_buf5_(uvec2(_e15, _e20));
    return _e22;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint table_of_buf7_(uint ends_1) {
    uint _e6 = b_volume[ends_1];
    return ((ends_1 + 1u) + (5u * _e6));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint guess_buf8_(uint ends_2, uint count_1, uint at_1, ivec3 goal, ivec3 cell_1) {
    uint best_1 = 0u;
    int e = 0;
    uint _e6 = span((cell_1 - goal));
    best_1 = _e6;
    if ((count_1 == 0u)) {
        uint _e10 = best_1;
        return _e10;
    }
    uint _e11 = table_of_buf7_(ends_2);
    int e_end4_ = int(count_1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e35 = e;
            e = (_e35 + 1);
        }
        loop_init_1 = false;
        int _e15 = e;
        if ((_e15 < e_end4_)) {
        } else {
            break;
        }
        {
            int _e18 = e;
            uvec4 _e20 = row_buf3_(_e11, 2u, uint(_e18));
            ivec3 _e22 = end_cell_buf6_(ends_2, _e20.x);
            uint _e23 = best_1;
            uint _e25 = span((cell_1 - _e22));
            int _e27 = e;
            uint _e31 = b_scratch[(at_1 + uint(_e27))];
            uint _e32 = sum(_e25, _e31);
            best_1 = min(_e23, _e32);
        }
    }
    uint _e37 = best_1;
    return _e37;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint look_buf9_(uint table_1, uint room_1, uvec2 k_8, bool add) {
    uint h = 0u;
    uint place_var = 0u;
    int turn = 0;
    bool local_5 = false;
    h = ((k_8.x * 2654435761u) ^ (k_8.y * 2246822519u));
    uint _e12 = h;
    uint _e13 = h;
    h = (_e12 ^ (_e13 >> 15u));
    uint _e17 = h;
    place_var = (_e17 - room_1 * (_e17 / room_1));
    int turn_end5_ = int(room_1);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e75 = turn;
            turn = (_e75 + 1);
        }
        loop_init_2 = false;
        int _e23 = turn;
        if ((_e23 < turn_end5_)) {
        } else {
            break;
        }
        {
            uint _e26 = place_var;
            uint at_5 = (table_1 + (4u * _e26));
            uint high_5 = b_scratch[(at_5 + 1u)];
            uint _e34 = none();
            if ((high_5 == _e34)) {
                if (!(add)) {
                    return high_5;
                }
                b_scratch[at_5] = k_8.x;
                b_scratch[(at_5 + 1u)] = k_8.y;
                uint _e49 = none();
                b_scratch[(at_5 + 2u)] = _e49;
                b_scratch[(at_5 + 3u)] = 1073741823u;
                uint _e55 = place_var;
                return _e55;
            }
            if ((high_5 == k_8.y)) {
                uint _e62 = b_scratch[at_5];
                local_5 = (_e62 == k_8.x);
            } else {
                local_5 = false;
            }
            bool _e66 = local_5;
            if (_e66) {
                uint _e67 = place_var;
                return _e67;
            }
            uint _e68 = place_var;
            place_var = (_e68 + 1u);
            uint _e71 = place_var;
            if ((_e71 == room_1)) {
                place_var = 0u;
            }
        }
    }
    uint _e77 = none();
    return _e77;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 key_buf10_(ivec3 cell_2) {
    ivec3 _e2 = corner_buf4_(0u);
    ivec3 d_3 = (cell_2 - _e2);
    return uvec2(((uint((d_3.y & 4095)) << 20u) | uint(d_3.z)), ((uint(d_3.x) << 8u) | (uint(d_3.y) >> 12u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(int find_buf11_(uint base_2, uint count_2, ivec3 key_var) {
    uint low_1 = 0u;
    uint high = 0u;
    high = count_2;
    while(true) {
        uint _e6 = low_1;
        uint _e7 = high;
        if ((_e6 < _e7)) {
        } else {
            break;
        }
        {
            uint _e9 = low_1;
            uint _e10 = high;
            uint m_1 = ((_e9 + _e10) / 2u);
            ivec3 _e17 = corner_buf4_((base_2 + (3u * m_1)));
            bool _e18 = before(_e17, key_var);
            if (_e18) {
                low_1 = (m_1 + 1u);
            } else {
                high = m_1;
            }
        }
    }
    uint _e21 = low_1;
    if ((_e21 < count_2)) {
        uint _e24 = low_1;
        ivec3 _e27 = corner_buf4_((base_2 + (3u * _e24)));
        bool _e28 = same(_e27, key_var);
        if (_e28) {
            uint _e29 = low_1;
            return int(_e29);
        }
    }
    return -1;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool inside_buf12_(ivec3 cell_3) {
    ivec3 _e2 = corner_buf4_(0u);
    ivec3 _e4 = corner_buf4_(3u);
    return ((((((cell_3.x >= _e2.x) && (cell_3.y >= _e2.y)) && (cell_3.z >= _e2.z)) && (cell_3.x < _e4.x)) && (cell_3.y < _e4.y)) && (cell_3.z < _e4.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool solid_buf13_(ivec3 cell_4) {
    bool _e1 = inside_buf12_(cell_4);
    if (!(_e1)) {
        return true;
    }
    uint count_5 = b_volume[7];
    ivec3 _e8 = brick(cell_4);
    int _e9 = find_buf11_(8u, count_5, _e8);
    if ((_e9 < 0)) {
        uint _e14 = b_volume[6];
        return (_e14 != 0u);
    }
    uint word_1 = b_volume[((8u + (3u * count_5)) + uint(_e9))];
    if (((word_1 & 3u) != 2u)) {
        return ((word_1 & 3u) == 1u);
    }
    uint k_18 = (uint((cell_4.x & 7)) + (8u * (uint((cell_4.y & 7)) + (8u * uint((cell_4.z & 7))))));
    uint _e64 = b_volume[(((8u + (4u * count_5)) + (word_1 >> 2u)) + (k_18 >> 5u))];
    return (((_e64 >> uint((k_18 & 31u))) & 1u) != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint first_buf14_(uint table_2, uint list_1, uint key_var_1) {
    uint low_2 = 0u;
    uint high_1 = 0u;
    uint count_6 = b_volume[table_2];
    high_1 = count_6;
    while(true) {
        uint _e9 = low_2;
        uint _e10 = high_1;
        if ((_e9 < _e10)) {
        } else {
            break;
        }
        {
            uint _e12 = low_2;
            uint _e13 = high_1;
            uint m_2 = ((_e12 + _e13) / 2u);
            uint _e26 = b_volume[((table_2 + 1u) + (4u * ((list_1 * count_6) + m_2)))];
            if ((_e26 < key_var_1)) {
                low_2 = (m_2 + 1u);
            } else {
                high_1 = m_2;
            }
        }
    }
    uint _e30 = low_2;
    return _e30;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint end_number_buf15_(uint ends_3, uvec2 k_9) {
    uint low_3 = 0u;
    uint high_2 = 0u;
    bool local_6 = false;
    uint count_7 = b_volume[ends_3];
    high_2 = count_7;
    while(true) {
        uint _e8 = low_3;
        uint _e9 = high_2;
        if ((_e8 < _e9)) {
        } else {
            break;
        }
        {
            uint _e11 = low_3;
            uint _e12 = high_2;
            uint m_3 = ((_e11 + _e12) / 2u);
            uint at_6 = ((ends_3 + 1u) + (3u * m_3));
            uint _e23 = b_volume[at_6];
            uint _e28 = b_volume[(at_6 + 1u)];
            bool _e30 = key_before(uvec2(_e23, _e28), k_9);
            if (_e30) {
                low_3 = (m_3 + 1u);
            } else {
                high_2 = m_3;
            }
        }
    }
    uint _e33 = low_3;
    if ((_e33 < count_7)) {
        uint _e38 = low_3;
        uint at_7 = ((ends_3 + 1u) + (3u * _e38));
        uint _e43 = b_volume[at_7];
        if ((_e43 == k_9.x)) {
            uint _e52 = b_volume[(at_7 + 1u)];
            local_6 = (_e52 == k_9.y);
        } else {
            local_6 = false;
        }
        bool _e56 = local_6;
        if (_e56) {
            uint _e61 = b_volume[(at_7 + 2u)];
            return _e61;
        }
    }
    uint _e62 = none();
    return _e62;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool may_step_buf16_(ivec3 cell_5, ivec3 d_1) {
    bool _e3 = solid_buf13_((cell_5 + d_1));
    if (_e3) {
        return false;
    }
    if ((((abs(d_1.x) + abs(d_1.y)) + abs(d_1.z)) == 1)) {
        return true;
    }
    if ((d_1.x != 0)) {
        bool _e24 = solid_buf13_((cell_5 + ivec3(d_1.x, 0, 0)));
        if (_e24) {
            return false;
        }
    }
    if ((d_1.y != 0)) {
        bool _e34 = solid_buf13_((cell_5 + ivec3(0, d_1.y, 0)));
        if (_e34) {
            return false;
        }
    }
    if ((d_1.z != 0)) {
        bool _e44 = solid_buf13_((cell_5 + ivec3(0, 0, d_1.z)));
        if (_e44) {
            return false;
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint kind_buf17_(ivec3 key_var_2) {
    uint _e4 = b_volume[7];
    int _e5 = find_buf11_(8u, _e4, key_var_2);
    if ((_e5 < 0)) {
        uint _e12 = b_volume[6];
        return ((_e12 != 0u) ? 1u : 0u);
    }
    uint _e21 = b_volume[7];
    uint _e27 = b_volume[((8u + (3u * _e21)) + uint(_e5))];
    return (_e27 & 3u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 sight_buf18_(ivec3 a_12, ivec3 b_10, bool leap) {
    ivec3 n_5 = ivec3(0, 0, 0);
    ivec3 cell_6 = ivec3(0);
    uint crossed = 0u;
    uint steps = 0u;
    uint leaps = 0u;
    ivec3 brick_var = ivec3(0, 0, 0);
    uint kind_var = 3u;
    int turn_1 = 0;
    bool local_7 = false;
    int best_2 = 0;
    int best_n = 0;
    int best_size_1 = 0;
    int k_10 = 0;
    ivec3 next = ivec3(0);
    int first_var = 0;
    int first_n = 0;
    int first_size = 0;
    int k_11 = 0;
    ivec3 on = ivec3(0);
    int k_12 = 0;
    bool _e3 = solid_buf13_(a_12);
    if (_e3) {
        return uvec4(0u, 0u, 0u, 0u);
    }
    ivec3 size_2 = abs((b_10 - a_12));
    ivec3 way_var = ivec3(((b_10.x < a_12.x) ? -1 : 1), ((b_10.y < a_12.y) ? -1 : 1), ((b_10.z < a_12.z) ? -1 : 1));
    ivec3 _e31 = corner_buf4_(0u);
    ivec3 _e33 = corner_buf4_(3u);
    cell_6 = a_12;
    int turn_end8_ = (((size_2.x + size_2.y) + size_2.z) + 2);
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e315 = turn_1;
            turn_1 = (_e315 + 1);
        }
        loop_init_3 = false;
        int _e62 = turn_1;
        if ((_e62 < turn_end8_)) {
        } else {
            break;
        }
        {
            ivec3 _e64 = n_5;
            bool _e65 = same(_e64, size_2);
            if (_e65) {
                uint _e67 = crossed;
                uint _e68 = steps;
                uint _e69 = leaps;
                return uvec4(1u, _e67, _e68, _e69);
            }
            if (leap) {
                ivec3 _e71 = cell_6;
                ivec3 _e72 = brick(_e71);
                uint _e73 = kind_var;
                if (!((_e73 == 3u))) {
                    ivec3 _e79 = brick_var;
                    bool _e80 = same(_e72, _e79);
                    local_7 = !(_e80);
                } else {
                    local_7 = true;
                }
                bool _e83 = local_7;
                if (_e83) {
                    brick_var = _e72;
                    uint _e84 = kind_buf17_(_e72);
                    kind_var = _e84;
                }
                uint _e85 = kind_var;
                if ((_e85 == 0u)) {
                    best_2 = -1;
                    best_n = 0;
                    best_size_1 = 0;
                    k_10 = 0;
                    bool loop_init_4 = true;
                    while(true) {
                        if (!loop_init_4) {
                            int _e150 = k_10;
                            k_10 = (_e150 + 1);
                        }
                        loop_init_4 = false;
                        int _e97 = k_10;
                        if ((_e97 < 3)) {
                        } else {
                            break;
                        }
                        {
                            int _e99 = k_10;
                            int _e100 = lane(size_2, _e99);
                            if ((_e100 == 0)) {
                                continue;
                            }
                            ivec3 _e103 = brick_var;
                            int _e104 = k_10;
                            int _e105 = lane(_e103, _e104);
                            int _e108 = k_10;
                            int _e109 = lane(_e31, _e108);
                            int start_1 = max((_e105 * 8), _e109);
                            ivec3 _e111 = brick_var;
                            int _e112 = k_10;
                            int _e113 = lane(_e111, _e112);
                            int _e118 = k_10;
                            int _e119 = lane(_e33, _e118);
                            int end_1 = min(((_e113 * 8) + 8), _e119);
                            ivec3 _e121 = cell_6;
                            int _e122 = k_10;
                            int _e123 = lane(_e121, _e122);
                            ivec3 _e127 = cell_6;
                            int _e128 = k_10;
                            int _e129 = lane(_e127, _e128);
                            int _e131 = k_10;
                            int _e132 = lane(way_var, _e131);
                            int left_1 = ((_e132 > 0) ? ((end_1 - 1) - _e129) : (_e123 - start_1));
                            ivec3 _e136 = n_5;
                            int _e137 = k_10;
                            int _e138 = lane(_e136, _e137);
                            int last = (_e138 + left_1);
                            if ((last >= _e100)) {
                                continue;
                            }
                            int _e141 = best_2;
                            if ((_e141 >= 0)) {
                                int _e144 = best_n;
                                int _e145 = best_size_1;
                                bool _e146 = sooner(last, _e100, _e144, _e145);
                                if (!(_e146)) {
                                    continue;
                                }
                            }
                            int _e148 = k_10;
                            best_2 = _e148;
                            best_n = last;
                            best_size_1 = _e100;
                        }
                    }
                    next = size_2;
                    int _e153 = best_2;
                    if ((_e153 >= 0)) {
                        int _e156 = best_n;
                        int _e157 = best_size_1;
                        int _e159 = done(_e156, _e157, size_2.x);
                        int _e160 = best_n;
                        int _e161 = best_size_1;
                        int _e163 = done(_e160, _e161, size_2.y);
                        int _e164 = best_n;
                        int _e165 = best_size_1;
                        int _e167 = done(_e164, _e165, size_2.z);
                        next = ivec3(_e159, _e163, _e167);
                        int _e169 = best_2;
                        if ((_e169 == 0)) {
                            int _e173 = best_n;
                            next.x = _e173;
                        }
                        int _e174 = best_2;
                        if ((_e174 == 1)) {
                            int _e178 = best_n;
                            next.y = _e178;
                        }
                        int _e179 = best_2;
                        if ((_e179 == 2)) {
                            int _e183 = best_n;
                            next.z = _e183;
                        }
                    }
                    int _e185 = next.x;
                    int _e187 = n_5.x;
                    int _e190 = next.y;
                    int _e193 = n_5.y;
                    int _e196 = next.z;
                    int _e199 = n_5.z;
                    uint more = uint((((((_e185 - _e187) + _e190) - _e193) + _e196) - _e199));
                    if ((more != 0u)) {
                        uint _e204 = crossed;
                        crossed = (_e204 + more);
                        ivec3 _e206 = next;
                        n_5 = _e206;
                        ivec3 _e207 = n_5;
                        cell_6 = (a_12 + (way_var * _e207));
                        uint _e210 = leaps;
                        leaps = (_e210 + 1u);
                    }
                    int _e213 = best_2;
                    if ((_e213 < 0)) {
                        uint _e217 = crossed;
                        uint _e218 = steps;
                        uint _e219 = leaps;
                        return uvec4(1u, _e217, _e218, _e219);
                    }
                }
            }
            first_var = -1;
            first_n = 0;
            first_size = 0;
            k_11 = 0;
            bool loop_init_5 = true;
            while(true) {
                if (!loop_init_5) {
                    int _e247 = k_11;
                    k_11 = (_e247 + 1);
                }
                loop_init_5 = false;
                int _e230 = k_11;
                if ((_e230 < 3)) {
                } else {
                    break;
                }
                {
                    ivec3 _e232 = n_5;
                    int _e233 = k_11;
                    int _e234 = lane(_e232, _e233);
                    int _e235 = k_11;
                    int _e236 = lane(size_2, _e235);
                    if ((_e234 >= _e236)) {
                        continue;
                    }
                    int _e238 = first_var;
                    if ((_e238 >= 0)) {
                        int _e241 = first_n;
                        int _e242 = first_size;
                        bool _e243 = sooner(_e234, _e236, _e241, _e242);
                        if (!(_e243)) {
                            continue;
                        }
                    }
                    int _e245 = k_11;
                    first_var = _e245;
                    first_n = _e234;
                    first_size = _e236;
                }
            }
            on = ivec3(0, 0, 0);
            k_12 = 0;
            bool loop_init_6 = true;
            while(true) {
                if (!loop_init_6) {
                    int _e281 = k_12;
                    k_12 = (_e281 + 1);
                }
                loop_init_6 = false;
                int _e257 = k_12;
                if ((_e257 < 3)) {
                } else {
                    break;
                }
                {
                    ivec3 _e259 = n_5;
                    int _e260 = k_12;
                    int _e261 = lane(_e259, _e260);
                    int _e262 = k_12;
                    int _e263 = lane(size_2, _e262);
                    if ((_e261 >= _e263)) {
                        continue;
                    }
                    int _e265 = first_n;
                    int _e266 = first_size;
                    bool _e267 = sooner(_e265, _e266, _e261, _e263);
                    if (_e267) {
                        continue;
                    }
                    ivec3 _e268 = on;
                    int _e269 = k_12;
                    int _e271 = is_axis(_e269, 0);
                    int _e272 = k_12;
                    int _e274 = is_axis(_e272, 1);
                    int _e275 = k_12;
                    int _e277 = is_axis(_e275, 2);
                    on = (_e268 + ivec3(_e271, _e274, _e277));
                }
            }
            ivec3 _e283 = cell_6;
            ivec3 _e284 = on;
            bool _e286 = may_step_buf16_(_e283, (way_var * _e284));
            if (!(_e286)) {
                uint _e289 = crossed;
                uint _e290 = steps;
                uint _e291 = leaps;
                return uvec4(0u, _e289, _e290, _e291);
            }
            ivec3 _e293 = cell_6;
            ivec3 _e294 = on;
            cell_6 = (_e293 + (way_var * _e294));
            ivec3 _e297 = n_5;
            ivec3 _e298 = on;
            n_5 = (_e297 + _e298);
            uint _e300 = crossed;
            int _e302 = on.x;
            int _e304 = on.y;
            int _e307 = on.z;
            crossed = (_e300 + uint(((_e302 + _e304) + _e307)));
            uint _e311 = steps;
            steps = (_e311 + 1u);
        }
    }
    uint _e318 = crossed;
    uint _e319 = steps;
    uint _e320 = leaps;
    return uvec4(0u, _e318, _e319, _e320);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 pop_buf19_(uint base_3, uint n_6) {
    uint k_13 = 0u;
    uint c_2 = 0u;
    uvec4 child = uvec4(0u);
    uvec4 top = b_items[base_3];
    uint left_2 = (n_6 - 1u);
    uvec4 last_1 = b_items[(base_3 + left_2)];
    while(true) {
        if (true) {
        } else {
            break;
        }
        {
            uint _e15 = k_13;
            c_2 = ((2u * _e15) + 1u);
            uint _e20 = c_2;
            if ((_e20 >= left_2)) {
                break;
            }
            uint _e23 = c_2;
            uvec4 _e26 = b_items[(base_3 + _e23)];
            child = _e26;
            uint _e28 = c_2;
            if (((_e28 + 1u) < left_2)) {
                uint _e33 = c_2;
                uvec4 right = b_items[((base_3 + _e33) + 1u)];
                uvec4 _e39 = child;
                bool _e40 = heap_before(right, _e39);
                if (_e40) {
                    child = right;
                    uint _e41 = c_2;
                    c_2 = (_e41 + 1u);
                }
            }
            uvec4 _e44 = child;
            bool _e45 = heap_before(_e44, last_1);
            if (!(_e45)) {
                break;
            }
            uint _e48 = k_13;
            uvec4 _e51 = child;
            b_items[(base_3 + _e48)] = _e51;
            uint _e52 = c_2;
            k_13 = _e52;
        }
    }
    if ((left_2 > 0u)) {
        uint _e56 = k_13;
        b_items[(base_3 + _e56)] = last_1;
    }
    return top;
}

)"),
NEMI_COMPUTE_GLSL(R"(void weigh_buf20_(uint ends_4, uint count_3, uint at_2, ivec3 goal_1) {
    int e_1 = 0;
    int turn_2 = 0;
    uint best_3 = 0u;
    uint least_1 = 0u;
    int e_2 = 0;
    bool local_8 = false;
    int f = 0;
    uint _e4 = table_of_buf7_(ends_4);
    int e_end12_ = int(count_3);
    bool loop_init_7 = true;
    while(true) {
        if (!loop_init_7) {
            int _e33 = e_1;
            e_1 = (_e33 + 1);
        }
        loop_init_7 = false;
        int _e8 = e_1;
        if ((_e8 < e_end12_)) {
        } else {
            break;
        }
        {
            int _e11 = e_1;
            uvec4 _e13 = row_buf3_(_e4, 2u, uint(_e11));
            int _e15 = e_1;
            ivec3 _e21 = end_cell_buf6_(ends_4, _e13.y);
            uint _e23 = span((_e21 - goal_1));
            uint _e24 = sum(_e13.z, _e23);
            b_scratch[(at_2 + uint(_e15))] = _e24;
            int _e27 = e_1;
            b_scratch[((at_2 + count_3) + uint(_e27))] = 0u;
        }
    }
    int turn_end13_ = int(count_3);
    bool loop_init_8 = true;
    while(true) {
        if (!loop_init_8) {
            int _e136 = turn_2;
            turn_2 = (_e136 + 1);
        }
        loop_init_8 = false;
        int _e38 = turn_2;
        if ((_e38 < turn_end13_)) {
        } else {
            break;
        }
        {
            best_3 = count_3;
            uint _e41 = none();
            least_1 = _e41;
            int e_end14_ = int(count_3);
            e_2 = 0;
            bool loop_init_9 = true;
            while(true) {
                if (!loop_init_9) {
                    int _e79 = e_2;
                    e_2 = (_e79 + 1);
                }
                loop_init_9 = false;
                int _e46 = e_2;
                if ((_e46 < e_end14_)) {
                } else {
                    break;
                }
                {
                    int _e50 = e_2;
                    uint _e54 = b_scratch[((at_2 + count_3) + uint(_e50))];
                    if (!((_e54 != 0u))) {
                        int _e61 = e_2;
                        uint _e65 = b_scratch[(at_2 + uint(_e61))];
                        uint _e66 = least_1;
                        local_8 = (_e65 >= _e66);
                    } else {
                        local_8 = true;
                    }
                    bool _e69 = local_8;
                    if (_e69) {
                        continue;
                    }
                    int _e71 = e_2;
                    uint _e75 = b_scratch[(at_2 + uint(_e71))];
                    least_1 = _e75;
                    int _e76 = e_2;
                    best_3 = uint(_e76);
                }
            }
            uint _e81 = best_3;
            if ((_e81 == count_3)) {
                break;
            }
            uint _e85 = best_3;
            b_scratch[((at_2 + count_3) + _e85)] = 1u;
            uint _e90 = best_3;
            uvec4 _e91 = row_buf3_(_e4, 2u, _e90);
            ivec3 _e93 = end_cell_buf6_(ends_4, _e91.x);
            int f_end15_ = int(count_3);
            f = 0;
            bool loop_init_10 = true;
            while(true) {
                if (!loop_init_10) {
                    int _e133 = f;
                    f = (_e133 + 1);
                }
                loop_init_10 = false;
                int _e97 = f;
                if ((_e97 < f_end15_)) {
                } else {
                    break;
                }
                {
                    int _e101 = f;
                    uint _e105 = b_scratch[((at_2 + count_3) + uint(_e101))];
                    if ((_e105 != 0u)) {
                        continue;
                    }
                    int _e109 = f;
                    uvec4 _e111 = row_buf3_(_e4, 2u, uint(_e109));
                    ivec3 _e114 = end_cell_buf6_(ends_4, _e111.y);
                    uint _e116 = span((_e114 - _e93));
                    uint _e117 = sum(_e111.z, _e116);
                    uint _e118 = least_1;
                    uint _e119 = sum(_e117, _e118);
                    int _e121 = f;
                    uint _e125 = b_scratch[(at_2 + uint(_e121))];
                    if ((_e119 < _e125)) {
                        int _e128 = f;
                        b_scratch[(at_2 + uint(_e128))] = _e119;
                    }
                }
            }
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL((R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint links_table = 0u;
    uint edges = 0u;
    uint n = 0u;
    uint state = 0u;
    uint count = 0u;
    uint start = 0u;
    uint nearest = 0u;
    uint least = 0u;
    uvec2 nearest_key = uvec2(0u, 0u);
    bool local = false;
    int c = 0;
    uint end = 0u;
    uint turns = 0u;
    bool found = false;
    bool full = false;
    uvec2 k = uvec2(0u);
    uint before_var = 0u;
    bool local_1 = false;
    bool local_2 = false;
    uint best = 0u;
    uint best_place = 0u;
    uint by_link = 0u;
    int s = 0;
    uint there = 0u;
    int j = 0;
    uint there_1 = 0u;
    bool local_3 = false;
    bool local_4 = false;
    int s_1 = 0;
    uint there_2 = 0u;
    bool straight = false;
    uint cost = 0u;
    int j_1 = 0;
    uint there_3 = 0u;
    uint cost_1 = 0u;
    uint length_ = 1u;
    uint c_1 = 0u;
    uint k_1 = 0u;
    uint before_var_1 = 0u;
    Params params = b_params;
    uint i_1 = id.x;
    if ((i_1 >= params.info.x)) {
        return;
    }
    bool late = (params.info.y == 1u);
    uint places = params.info.z;
    uint room_2 = params.info.w;
    uint ends_5 = params.extra.y;
    uint table_3 = (i_1 * params.extra.w);
    uint weights = (table_3 + (4u * places));
    uint base_5 = (i_1 * room_2);
    uint kept = ((table_3 + params.extra.w) - 16u);
    uvec4 first_var_2 = b_queries[(2u * i_1)];
    uvec4 second = b_queries[((2u * i_1) + 1u)];
    ivec3 from = ivec3(int(first_var_2.x), int(first_var_2.y), int(first_var_2.z));
    ivec3 goal_2 = ivec3(int(second.x), int(second.y), int(second.z));
    if ((params.extra.z != 0u)) {
        uint _e63 = table_of_buf7_(ends_5);
        links_table = _e63;
        uint _e65 = links_table;
        uint _e67 = b_volume[_e65];
        edges = _e67;
    }
    if ((params.pace.y != 0u)) {
        b_scratch[(kept + 8u)] = 1u;
        bool _e93 = solid_buf13_(from);
        if (!(_e93)) {
            bool _e97 = solid_buf13_(goal_2);
            local = _e97;
        } else {
            local = true;
        }
        bool _e99 = local;
        if (_e99) {
            uint _e105 = none();
            b_results[i_1] = uvec4(32u, 0u, 0u, _e105);
            return;
        }
        int c_end16_ = int(places);
        bool loop_init_11 = true;
        while(true) {
            if (!loop_init_11) {
                int _e123 = c;
                c = (_e123 + 1);
            }
            loop_init_11 = false;
            int _e110 = c;
            if ((_e110 < c_end16_)) {
            } else {
                break;
            }
            {
                int _e114 = c;
                uint _e121 = none();
                b_scratch[((table_3 + (4u * uint(_e114))) + 1u)] = _e121;
            }
        }
        uint _e125 = edges;
        if ((_e125 != 0u)) {
            uint _e128 = edges;
            weigh_buf20_(ends_5, _e128, weights, goal_2);
        }
        uvec2 _e129 = key_buf10_(from);
        nearest_key = _e129;
        uvec2 _e130 = nearest_key;
        uint _e132 = look_buf9_(table_3, places, _e130, true);
        start = _e132;
        uint _e135 = start;
        b_scratch[((table_3 + (4u * _e135)) + 2u)] = 0u;
        uint _e144 = start;
        uint _e150 = start;
        b_scratch[((table_3 + (4u * _e144)) + 3u)] = _e150;
        uint _e151 = start;
        nearest = _e151;
        uint _e152 = edges;
        uint _e153 = guess_buf8_(ends_5, _e152, weights, goal_2, from);
        least = _e153;
        uint _e154 = n;
        uint _e155 = least;
        uint _e156 = least;
        uint _e158 = nearest_key.y;
        uint _e160 = nearest_key.x;
        uint _e162 = offer_buf1_(base_5, room_2, _e154, uvec4(_e155, _e156, _e158, _e160));
        n = _e162;
        b_scratch[(kept + 8u)] = 0u;
    } else {
        uint _e172 = b_scratch[(kept + 8u)];
        if ((_e172 != 0u)) {
            return;
        }
        uint _e177 = b_scratch[kept];
        n = _e177;
        uint _e182 = b_scratch[(kept + 1u)];
        state = _e182;
        uint _e187 = b_scratch[(kept + 2u)];
        count = _e187;
        uint _e192 = b_scratch[(kept + 3u)];
        nearest = _e192;
        uint _e197 = b_scratch[(kept + 4u)];
        least = _e197;
        uint _e202 = b_scratch[(kept + 5u)];
        uint _e207 = b_scratch[(kept + 6u)];
        nearest_key = uvec2(_e202, _e207);
        uint _e213 = b_scratch[(kept + 7u)];
        start = _e213;
    }
    uint _e214 = start;
    end = _e214;
    while(true) {
        uint _e222 = n;
        bool _e225 = full;
        if (((_e222 > 0u) && !(_e225))) {
        } else {
            break;
        }
        {
            uint _e232 = turns;
            if (((params.pace.x != 0u) && (_e232 >= params.pace.x))) {
                uint _e239 = n;
                b_scratch[kept] = _e239;
                uint _e244 = state;
                b_scratch[(kept + 1u)] = _e244;
                uint _e249 = count;
                b_scratch[(kept + 2u)] = _e249;
                uint _e254 = nearest;
                b_scratch[(kept + 3u)] = _e254;
                uint _e259 = least;
                b_scratch[(kept + 4u)] = _e259;
                uint _e265 = nearest_key.x;
                b_scratch[(kept + 5u)] = _e265;
                uint _e271 = nearest_key.y;
                b_scratch[(kept + 6u)] = _e271;
                uint _e276 = start;
                b_scratch[(kept + 7u)] = _e276;
                uint _e280 = count;
                uint _e282 = none();
                b_results[i_1] = uvec4(64u, _e280, 0u, _e282);
                return;
            }
            uint _e284 = turns;
            turns = (_e284 + 1u);
            uint _e287 = n;
            uvec4 _e288 = pop_buf19_(base_5, _e287);
            uint _e289 = n;
            n = (_e289 - 1u);
            k = uvec2(_e288.w, _e288.z);
            uvec2 _e296 = k;
            uint _e298 = look_buf9_(table_3, places, _e296, false);
            uint at_8 = (table_3 + (4u * _e298));
            uint _e306 = b_scratch[(at_8 + 3u)];
            before_var = _e306;
            uint _e308 = before_var;
            uint _e309 = settled();
            if (!(((_e308 & _e309) != 0u))) {
                uint _e321 = b_scratch[(at_8 + 2u)];
                uint _e323 = sum(_e321, _e288.y);
                local_1 = (_e288.x != _e323);
            } else {
                local_1 = true;
            }
            bool _e326 = local_1;
            if (_e326) {
                continue;
            }
            uvec2 _e327 = k;
            ivec3 _e328 = cell_of_buf5_(_e327);
            uint _e329 = start;
            if ((late && (_e298 != _e329))) {
                uint _e334 = before_var;
                uint _e335 = flag();
                local_2 = ((_e334 & _e335) == 0u);
            } else {
                local_2 = false;
            }
            bool _e340 = local_2;
            if (_e340) {
                uint _e342 = before_var;
                uint _e343 = place_of(_e342);
                uint last_2 = (table_3 + (4u * _e343));
                uint _e348 = b_scratch[last_2];
                uint _e353 = b_scratch[(last_2 + 1u)];
                ivec3 _e355 = cell_of_buf5_(uvec2(_e348, _e353));
                uvec4 _e357 = sight_buf18_(_e355, _e328, true);
                if ((_e357.x == 0u)) {
                    uint _e361 = none();
                    best = _e361;
                    uint _e363 = before_var;
                    uint _e364 = place_of(_e363);
                    best_place = _e364;
                    by_link = 0u;
                    s = 0;
                    bool loop_init_12 = true;
                    while(true) {
                        if (!loop_init_12) {
                            int _e419 = s;
                            s = (_e419 + 1);
                        }
                        loop_init_12 = false;
                        int _e371 = s;
                        if ((_e371 < 26)) {
                        } else {
                            break;
                        }
                        {
                            int _e373 = s;
                            ivec3 _e374 = way(_e373);
                            bool _e376 = inside_buf12_((_e328 + _e374));
                            if (!(_e376)) {
                                continue;
                            }
                            uvec2 _e379 = key_buf10_((_e328 + _e374));
                            uint _e381 = look_buf9_(table_3, places, _e379, false);
                            there = _e381;
                            uint _e383 = there;
                            uint _e384 = none();
                            if ((_e383 == _e384)) {
                                continue;
                            }
                            uint _e388 = there;
                            uint _e394 = b_scratch[((table_3 + (4u * _e388)) + 3u)];
                            uint _e395 = settled();
                            if (((_e394 & _e395) == 0u)) {
                                continue;
                            }
                            bool _e401 = may_step_buf16_((_e328 + _e374), -(_e374));
                            if (!(_e401)) {
                                continue;
                            }
                            uint _e405 = there;
                            uint _e411 = b_scratch[((table_3 + (4u * _e405)) + 2u)];
                            uint _e412 = span(_e374);
                            uint _e413 = sum(_e411, _e412);
                            uint _e414 = best;
                            if ((_e413 < _e414)) {
                                best = _e413;
                                uint _e416 = there;
                                best_place = _e416;
                                by_link = 0u;
                            }
                        }
                    }
                    uint _e421 = edges;
                    if ((_e421 != 0u)) {
                        uvec2 _e424 = k;
                        uint _e425 = end_number_buf15_(ends_5, _e424);
                        uint _e426 = none();
                        if ((_e425 != _e426)) {
                            uint _e428 = edges;
                            int j_end18_ = int(_e428);
                            uint _e430 = links_table;
                            uint _e432 = first_buf14_(_e430, 1u, _e425);
                            j = int(_e432);
                            bool loop_init_13 = true;
                            while(true) {
                                if (!loop_init_13) {
                                    int _e487 = j;
                                    j = (_e487 + 1);
                                }
                                loop_init_13 = false;
                                int _e435 = j;
                                if ((_e435 < j_end18_)) {
                                } else {
                                    break;
                                }
                                {
                                    uint _e437 = links_table;
                                    int _e439 = j;
                                    uvec4 _e441 = row_buf3_(_e437, 1u, uint(_e439));
                                    if ((_e441.x != _e425)) {
                                        break;
                                    }
                                    uint _e445 = flag();
                                    if (((_e441.w & _e445) != 0u)) {
                                        continue;
                                    }
                                    ivec3 _e450 = end_cell_buf6_(ends_5, _e441.y);
                                    uvec2 _e451 = key_buf10_(_e450);
                                    uint _e453 = look_buf9_(table_3, places, _e451, false);
                                    there_1 = _e453;
)"
R"(                                    uint _e455 = there_1;
                                    uint _e456 = none();
                                    if ((_e455 == _e456)) {
                                        continue;
                                    }
                                    uint _e460 = there_1;
                                    uint _e466 = b_scratch[((table_3 + (4u * _e460)) + 3u)];
                                    uint _e467 = settled();
                                    if (((_e466 & _e467) == 0u)) {
                                        continue;
                                    }
                                    uint _e473 = there_1;
                                    uint _e479 = b_scratch[((table_3 + (4u * _e473)) + 2u)];
                                    uint _e481 = sum(_e479, _e441.z);
                                    uint _e482 = best;
                                    if ((_e481 < _e482)) {
                                        best = _e481;
                                        uint _e484 = there_1;
                                        best_place = _e484;
                                        uint _e485 = flag();
                                        by_link = _e485;
                                    }
                                }
                            }
                        }
                    }
                    uint _e493 = best;
                    b_scratch[(at_8 + 2u)] = _e493;
                    uint _e494 = best_place;
                    uint _e495 = by_link;
                    before_var = (_e494 | _e495);
                }
            }
            uint _e501 = before_var;
            uint _e502 = settled();
            b_scratch[(at_8 + 3u)] = (_e501 | _e502);
            bool _e504 = same(_e328, goal_2);
            if (_e504) {
                found = true;
                end = _e298;
                break;
            }
            uint _e506 = count;
            if ((_e506 >= first_var_2.w)) {
                break;
            }
            uint _e509 = count;
            count = (_e509 + 1u);
            uint _e513 = least;
            if (!((_e288.y < _e513))) {
                uint _e519 = least;
                if ((_e288.y == _e519)) {
                    uvec2 _e523 = k;
                    uvec2 _e524 = nearest_key;
                    bool _e525 = key_before(_e523, _e524);
                    local_4 = _e525;
                } else {
                    local_4 = false;
                }
                bool _e527 = local_4;
                local_3 = _e527;
            } else {
                local_3 = true;
            }
            bool _e529 = local_3;
            if (_e529) {
                nearest = _e298;
                least = _e288.y;
                uvec2 _e531 = k;
                nearest_key = _e531;
            }
            uint here = b_scratch[(at_8 + 2u)];
            uint _e537 = before_var;
            uint _e538 = place_of(_e537);
            uint _e544 = b_scratch[(table_3 + (4u * _e538))];
            uint _e552 = b_scratch[((table_3 + (4u * _e538)) + 1u)];
            ivec3 _e554 = cell_of_buf5_(uvec2(_e544, _e552));
            uint last_cost = b_scratch[((table_3 + (4u * _e538)) + 2u)];
            s_1 = 0;
            bool loop_init_14 = true;
            while(true) {
                if (!loop_init_14) {
                    int _e671 = s_1;
                    s_1 = (_e671 + 1);
                }
                loop_init_14 = false;
                int _e566 = s_1;
                if ((_e566 < 26)) {
                } else {
                    break;
                }
                {
                    int _e568 = s_1;
                    ivec3 _e569 = way(_e568);
                    bool _e570 = may_step_buf16_(_e328, _e569);
                    if (!(_e570)) {
                        continue;
                    }
                    ivec3 next_2 = (_e328 + _e569);
                    uvec2 _e573 = key_buf10_(next_2);
                    uint _e575 = look_buf9_(table_3, places, _e573, false);
                    there_2 = _e575;
                    uint _e577 = there_2;
                    uint _e578 = none();
                    if ((_e577 != _e578)) {
                        uint _e582 = there_2;
                        uint _e588 = b_scratch[((table_3 + (4u * _e582)) + 3u)];
                        uint _e589 = settled();
                        if (((_e588 & _e589) != 0u)) {
                            continue;
                        }
                    }
                    straight = false;
                    uint _e595 = before_var;
                    uint _e596 = flag();
                    if (((_e595 & _e596) == 0u)) {
                        straight = late;
                        if (!(late)) {
                            uvec4 _e602 = sight_buf18_(_e554, next_2, true);
                            straight = (_e602.x != 0u);
                        }
                    }
                    cost = 0u;
                    bool _e608 = straight;
                    if (_e608) {
                        uint _e610 = span((_e554 - next_2));
                        uint _e611 = sum(last_cost, _e610);
                        cost = _e611;
                    } else {
                        uint _e612 = span(_e569);
                        uint _e613 = sum(here, _e612);
                        cost = _e613;
                    }
                    uint _e614 = there_2;
                    uint _e615 = none();
                    if ((_e614 == _e615)) {
                        uint _e618 = look_buf9_(table_3, places, _e573, true);
                        there_2 = _e618;
                        uint _e619 = there_2;
                        uint _e620 = none();
                        if ((_e619 == _e620)) {
                            uint _e622 = state;
                            state = (_e622 | 8u);
                            full = true;
                            break;
                        }
                    }
                    uint _e626 = cost;
                    uint _e629 = there_2;
                    uint _e635 = b_scratch[((table_3 + (4u * _e629)) + 2u)];
                    if ((_e626 >= _e635)) {
                        continue;
                    }
                    uint _e639 = there_2;
                    uint _e645 = cost;
                    b_scratch[((table_3 + (4u * _e639)) + 2u)] = _e645;
                    uint _e648 = there_2;
                    bool _e654 = straight;
                    b_scratch[((table_3 + (4u * _e648)) + 3u)] = (_e654 ? _e538 : _e298);
                    uint _e656 = edges;
                    uint _e657 = guess_buf8_(ends_5, _e656, weights, goal_2, next_2);
                    uint _e658 = n;
                    uint _e659 = cost;
                    uint _e660 = sum(_e659, _e657);
                    uint _e664 = offer_buf1_(base_5, room_2, _e658, uvec4(_e660, _e657, _e573.y, _e573.x));
                    uint _e665 = n;
                    if ((_e664 == _e665)) {
                        uint _e667 = state;
                        state = (_e667 | 2u);
                    }
                    n = _e664;
                }
            }
            uint _e673 = edges;
            bool _e676 = full;
            if (((_e673 == 0u) || _e676)) {
                continue;
            }
            uvec2 _e678 = k;
            uint _e679 = end_number_buf15_(ends_5, _e678);
            uint _e680 = none();
            if ((_e679 == _e680)) {
                continue;
            }
            uint _e682 = edges;
            int j_end20_ = int(_e682);
            uint _e684 = links_table;
            uint _e686 = first_buf14_(_e684, 0u, _e679);
            j_1 = int(_e686);
            bool loop_init_15 = true;
            while(true) {
                if (!loop_init_15) {
                    int _e778 = j_1;
                    j_1 = (_e778 + 1);
                }
                loop_init_15 = false;
                int _e689 = j_1;
                if ((_e689 < j_end20_)) {
                } else {
                    break;
                }
                {
                    uint _e691 = links_table;
                    int _e693 = j_1;
                    uvec4 _e695 = row_buf3_(_e691, 0u, uint(_e693));
                    if ((_e695.x != _e679)) {
                        break;
                    }
                    uint _e699 = flag();
                    if (((_e695.w & _e699) != 0u)) {
                        continue;
                    }
                    ivec3 _e704 = end_cell_buf6_(ends_5, _e695.y);
                    bool _e705 = solid_buf13_(_e704);
                    if (_e705) {
                        continue;
                    }
                    uvec2 _e706 = key_buf10_(_e704);
                    uint _e708 = look_buf9_(table_3, places, _e706, true);
                    there_3 = _e708;
                    uint _e710 = there_3;
                    uint _e711 = none();
                    if ((_e710 == _e711)) {
                        uint _e713 = state;
                        state = (_e713 | 8u);
                        full = true;
                        break;
                    }
                    uint _e719 = there_3;
                    uint _e725 = b_scratch[((table_3 + (4u * _e719)) + 3u)];
                    uint _e726 = settled();
                    if (((_e725 & _e726) != 0u)) {
                        continue;
                    }
                    uint _e731 = sum(here, _e695.z);
                    cost_1 = _e731;
                    uint _e733 = cost_1;
                    uint _e736 = there_3;
                    uint _e742 = b_scratch[((table_3 + (4u * _e736)) + 2u)];
                    if ((_e733 >= _e742)) {
                        continue;
                    }
                    uint _e746 = there_3;
                    uint _e752 = cost_1;
                    b_scratch[((table_3 + (4u * _e746)) + 2u)] = _e752;
                    uint _e755 = there_3;
                    uint _e761 = flag();
                    b_scratch[((table_3 + (4u * _e755)) + 3u)] = (_e298 | _e761);
                    uint _e763 = edges;
                    uint _e764 = guess_buf8_(ends_5, _e763, weights, goal_2, _e704);
                    uint _e765 = n;
                    uint _e766 = cost_1;
                    uint _e767 = sum(_e766, _e764);
                    uint _e771 = offer_buf1_(base_5, room_2, _e765, uvec4(_e767, _e764, _e706.y, _e706.x));
                    uint _e772 = n;
                    if ((_e771 == _e772)) {
                        uint _e774 = state;
                        state = (_e774 | 2u);
                    }
                    n = _e771;
                }
            }
        }
    }
    b_scratch[(kept + 8u)] = 1u;
    bool _e785 = full;
    if (_e785) {
        uint _e788 = state;
        uint _e789 = count;
        uint _e791 = none();
        b_results[i_1] = uvec4(_e788, _e789, 0u, _e791);
        return;
    }
    bool _e793 = found;
    if (!(_e793)) {
        uint _e795 = nearest;
        end = _e795;
    }
    uint _e798 = end;
    c_1 = _e798;
    while(true) {
        uint _e800 = c_1;
        uint _e801 = start;
        if ((_e800 != _e801)) {
        } else {
            break;
        }
        {
            uint _e803 = length_;
            length_ = (_e803 + 1u);
            uint _e808 = c_1;
            uint _e814 = b_scratch[((table_3 + (4u * _e808)) + 3u)];
            uint _e815 = place_of(_e814);
            c_1 = _e815;
        }
    }
    uint _e816 = length_;
    if ((_e816 > params.extra.x)) {
        uint _e820 = state;
        state = (_e820 | 4u);
    } else {
        uint _e826 = length_;
        k_1 = ((i_1 * params.extra.x) + _e826);
        uint _e829 = end;
        c_1 = _e829;
        while(true) {
            if (true) {
)"
R"(            } else {
                break;
            }
            {
                uint _e832 = c_1;
                uint at_9 = (table_3 + (4u * _e832));
                uint _e839 = b_scratch[(at_9 + 3u)];
                before_var_1 = _e839;
                uint _e841 = k_1;
                k_1 = (_e841 - 1u);
                uint _e846 = k_1;
                uint _e851 = b_scratch[at_9];
                b_path[(2u * _e846)] = _e851;
                uint _e854 = k_1;
                uint _e863 = b_scratch[(at_9 + 1u)];
                uint _e864 = before_var_1;
                uint _e865 = flag();
                uint _e868 = c_1;
                uint _e869 = start;
                b_path[((2u * _e854) + 1u)] = (_e863 | ((_e868 == _e869) ? 0u : (_e864 & _e865)));
                uint _e873 = c_1;
                uint _e874 = start;
                if ((_e873 == _e874)) {
                    break;
                }
                uint _e876 = before_var_1;
                uint _e877 = place_of(_e876);
                c_1 = _e877;
            }
        }
    }
    uint _e880 = state;
    bool _e883 = found;
    uint _e886 = count;
    uint _e887 = length_;
    uint _e890 = end;
    uint _e896 = b_scratch[((table_3 + (4u * _e890)) + 2u)];
    b_results[i_1] = uvec4((_e880 | (_e883 ? 1u : 16u)), _e886, _e887, _e896);
    return;
}

)")),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec4 b_ends[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uvec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 corner_buf0_(uint at_3) {
    uint _e3 = b_volume[at_3];
    uint _e9 = b_volume[(at_3 + 1u)];
    uint _e15 = b_volume[(at_3 + 2u)];
    return ivec3(int(_e3), int(_e9), int(_e15));
}

)"),
NEMI_COMPUTE_GLSL(R"(int find_buf1_(uint base_4, uint count_4, ivec3 key_var_3) {
    uint low_4 = 0u;
    uint high_3 = 0u;
    high_3 = count_4;
    while(true) {
        uint _e6 = low_4;
        uint _e7 = high_3;
        if ((_e6 < _e7)) {
        } else {
            break;
        }
        {
            uint _e9 = low_4;
            uint _e10 = high_3;
            uint m_1 = ((_e9 + _e10) / 2u);
            ivec3 _e17 = corner_buf0_((base_4 + (3u * m_1)));
            bool _e18 = before(_e17, key_var_3);
            if (_e18) {
                low_4 = (m_1 + 1u);
            } else {
                high_3 = m_1;
            }
        }
    }
    uint _e21 = low_4;
    if ((_e21 < count_4)) {
        uint _e24 = low_4;
        ivec3 _e27 = corner_buf0_((base_4 + (3u * _e24)));
        bool _e28 = same(_e27, key_var_3);
        if (_e28) {
            uint _e29 = low_4;
            return int(_e29);
        }
    }
    return -1;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool inside_buf2_(ivec3 cell_7) {
    ivec3 _e2 = corner_buf0_(0u);
    ivec3 _e4 = corner_buf0_(3u);
    return ((((((cell_7.x >= _e2.x) && (cell_7.y >= _e2.y)) && (cell_7.z >= _e2.z)) && (cell_7.x < _e4.x)) && (cell_7.y < _e4.y)) && (cell_7.z < _e4.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool solid_buf3_(ivec3 cell_8) {
    bool _e1 = inside_buf2_(cell_8);
    if (!(_e1)) {
        return true;
    }
    uint count_5 = b_volume[7];
    ivec3 _e8 = brick(cell_8);
    int _e9 = find_buf1_(8u, count_5, _e8);
    if ((_e9 < 0)) {
        uint _e14 = b_volume[6];
        return (_e14 != 0u);
    }
    uint word_1 = b_volume[((8u + (3u * count_5)) + uint(_e9))];
    if (((word_1 & 3u) != 2u)) {
        return ((word_1 & 3u) == 1u);
    }
    uint k_18 = (uint((cell_8.x & 7)) + (8u * (uint((cell_8.y & 7)) + (8u * uint((cell_8.z & 7))))));
    uint _e64 = b_volume[(((8u + (4u * count_5)) + (word_1 >> 2u)) + (k_18 >> 5u))];
    return (((_e64 >> uint((k_18 & 31u))) & 1u) != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool may_step_buf4_(ivec3 cell_9, ivec3 d_2) {
    bool _e3 = solid_buf3_((cell_9 + d_2));
    if (_e3) {
        return false;
    }
    if ((((abs(d_2.x) + abs(d_2.y)) + abs(d_2.z)) == 1)) {
        return true;
    }
    if ((d_2.x != 0)) {
        bool _e24 = solid_buf3_((cell_9 + ivec3(d_2.x, 0, 0)));
        if (_e24) {
            return false;
        }
    }
    if ((d_2.y != 0)) {
        bool _e34 = solid_buf3_((cell_9 + ivec3(0, d_2.y, 0)));
        if (_e34) {
            return false;
        }
    }
    if ((d_2.z != 0)) {
        bool _e44 = solid_buf3_((cell_9 + ivec3(0, 0, d_2.z)));
        if (_e44) {
            return false;
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint kind_buf5_(ivec3 key_var_4) {
    uint _e4 = b_volume[7];
    int _e5 = find_buf1_(8u, _e4, key_var_4);
    if ((_e5 < 0)) {
        uint _e12 = b_volume[6];
        return ((_e12 != 0u) ? 1u : 0u);
    }
    uint _e21 = b_volume[7];
    uint _e27 = b_volume[((8u + (3u * _e21)) + uint(_e5))];
    return (_e27 & 3u);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 sight_buf6_(ivec3 a_13, ivec3 b_11, bool leap_1) {
    ivec3 n_7 = ivec3(0, 0, 0);
    ivec3 cell_10 = ivec3(0);
    uint crossed_1 = 0u;
    uint steps_1 = 0u;
    uint leaps_1 = 0u;
    ivec3 brick_var_1 = ivec3(0, 0, 0);
    uint kind_var_1 = 3u;
    int turn_3 = 0;
    bool local_9 = false;
    int best_4 = 0;
    int best_n_1 = 0;
    int best_size_2 = 0;
    int k_14 = 0;
    ivec3 next_1 = ivec3(0);
    int first_var_1 = 0;
    int first_n_1 = 0;
    int first_size_1 = 0;
    int k_15 = 0;
    ivec3 on_1 = ivec3(0);
    int k_16 = 0;
    bool _e3 = solid_buf3_(a_13);
    if (_e3) {
        return uvec4(0u, 0u, 0u, 0u);
    }
    ivec3 size_2 = abs((b_11 - a_13));
    ivec3 way_var = ivec3(((b_11.x < a_13.x) ? -1 : 1), ((b_11.y < a_13.y) ? -1 : 1), ((b_11.z < a_13.z) ? -1 : 1));
    ivec3 _e31 = corner_buf0_(0u);
    ivec3 _e33 = corner_buf0_(3u);
    cell_10 = a_13;
    int turn_end23_ = (((size_2.x + size_2.y) + size_2.z) + 2);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e315 = turn_3;
            turn_3 = (_e315 + 1);
        }
        loop_init_1 = false;
        int _e62 = turn_3;
        if ((_e62 < turn_end23_)) {
        } else {
            break;
        }
        {
            ivec3 _e64 = n_7;
            bool _e65 = same(_e64, size_2);
            if (_e65) {
                uint _e67 = crossed_1;
                uint _e68 = steps_1;
                uint _e69 = leaps_1;
                return uvec4(1u, _e67, _e68, _e69);
            }
            if (leap_1) {
                ivec3 _e71 = cell_10;
                ivec3 _e72 = brick(_e71);
                uint _e73 = kind_var_1;
                if (!((_e73 == 3u))) {
                    ivec3 _e79 = brick_var_1;
                    bool _e80 = same(_e72, _e79);
                    local_9 = !(_e80);
                } else {
                    local_9 = true;
                }
                bool _e83 = local_9;
                if (_e83) {
                    brick_var_1 = _e72;
                    uint _e84 = kind_buf5_(_e72);
                    kind_var_1 = _e84;
                }
                uint _e85 = kind_var_1;
                if ((_e85 == 0u)) {
                    best_4 = -1;
                    best_n_1 = 0;
                    best_size_2 = 0;
                    k_14 = 0;
                    bool loop_init_2 = true;
                    while(true) {
                        if (!loop_init_2) {
                            int _e150 = k_14;
                            k_14 = (_e150 + 1);
                        }
                        loop_init_2 = false;
                        int _e97 = k_14;
                        if ((_e97 < 3)) {
                        } else {
                            break;
                        }
                        {
                            int _e99 = k_14;
                            int _e100 = lane(size_2, _e99);
                            if ((_e100 == 0)) {
                                continue;
                            }
                            ivec3 _e103 = brick_var_1;
                            int _e104 = k_14;
                            int _e105 = lane(_e103, _e104);
                            int _e108 = k_14;
                            int _e109 = lane(_e31, _e108);
                            int start_1 = max((_e105 * 8), _e109);
                            ivec3 _e111 = brick_var_1;
                            int _e112 = k_14;
                            int _e113 = lane(_e111, _e112);
                            int _e118 = k_14;
                            int _e119 = lane(_e33, _e118);
                            int end_1 = min(((_e113 * 8) + 8), _e119);
                            ivec3 _e121 = cell_10;
                            int _e122 = k_14;
                            int _e123 = lane(_e121, _e122);
                            ivec3 _e127 = cell_10;
                            int _e128 = k_14;
                            int _e129 = lane(_e127, _e128);
                            int _e131 = k_14;
                            int _e132 = lane(way_var, _e131);
                            int left_1 = ((_e132 > 0) ? ((end_1 - 1) - _e129) : (_e123 - start_1));
                            ivec3 _e136 = n_7;
                            int _e137 = k_14;
                            int _e138 = lane(_e136, _e137);
                            int last = (_e138 + left_1);
                            if ((last >= _e100)) {
                                continue;
                            }
                            int _e141 = best_4;
                            if ((_e141 >= 0)) {
                                int _e144 = best_n_1;
                                int _e145 = best_size_2;
                                bool _e146 = sooner(last, _e100, _e144, _e145);
                                if (!(_e146)) {
                                    continue;
                                }
                            }
                            int _e148 = k_14;
                            best_4 = _e148;
                            best_n_1 = last;
                            best_size_2 = _e100;
                        }
                    }
                    next_1 = size_2;
                    int _e153 = best_4;
                    if ((_e153 >= 0)) {
                        int _e156 = best_n_1;
                        int _e157 = best_size_2;
                        int _e159 = done(_e156, _e157, size_2.x);
                        int _e160 = best_n_1;
                        int _e161 = best_size_2;
                        int _e163 = done(_e160, _e161, size_2.y);
                        int _e164 = best_n_1;
                        int _e165 = best_size_2;
                        int _e167 = done(_e164, _e165, size_2.z);
                        next_1 = ivec3(_e159, _e163, _e167);
                        int _e169 = best_4;
                        if ((_e169 == 0)) {
                            int _e173 = best_n_1;
                            next_1.x = _e173;
                        }
                        int _e174 = best_4;
                        if ((_e174 == 1)) {
                            int _e178 = best_n_1;
                            next_1.y = _e178;
                        }
                        int _e179 = best_4;
                        if ((_e179 == 2)) {
                            int _e183 = best_n_1;
                            next_1.z = _e183;
                        }
                    }
                    int _e185 = next_1.x;
                    int _e187 = n_7.x;
                    int _e190 = next_1.y;
                    int _e193 = n_7.y;
                    int _e196 = next_1.z;
                    int _e199 = n_7.z;
                    uint more = uint((((((_e185 - _e187) + _e190) - _e193) + _e196) - _e199));
                    if ((more != 0u)) {
                        uint _e204 = crossed_1;
                        crossed_1 = (_e204 + more);
                        ivec3 _e206 = next_1;
                        n_7 = _e206;
                        ivec3 _e207 = n_7;
                        cell_10 = (a_13 + (way_var * _e207));
                        uint _e210 = leaps_1;
                        leaps_1 = (_e210 + 1u);
                    }
                    int _e213 = best_4;
                    if ((_e213 < 0)) {
                        uint _e217 = crossed_1;
                        uint _e218 = steps_1;
                        uint _e219 = leaps_1;
                        return uvec4(1u, _e217, _e218, _e219);
                    }
                }
            }
            first_var_1 = -1;
            first_n_1 = 0;
            first_size_1 = 0;
            k_15 = 0;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e247 = k_15;
                    k_15 = (_e247 + 1);
                }
                loop_init_3 = false;
                int _e230 = k_15;
                if ((_e230 < 3)) {
                } else {
                    break;
                }
                {
                    ivec3 _e232 = n_7;
                    int _e233 = k_15;
                    int _e234 = lane(_e232, _e233);
                    int _e235 = k_15;
                    int _e236 = lane(size_2, _e235);
                    if ((_e234 >= _e236)) {
                        continue;
                    }
                    int _e238 = first_var_1;
                    if ((_e238 >= 0)) {
                        int _e241 = first_n_1;
                        int _e242 = first_size_1;
                        bool _e243 = sooner(_e234, _e236, _e241, _e242);
                        if (!(_e243)) {
                            continue;
                        }
                    }
                    int _e245 = k_15;
                    first_var_1 = _e245;
                    first_n_1 = _e234;
                    first_size_1 = _e236;
                }
            }
            on_1 = ivec3(0, 0, 0);
            k_16 = 0;
            bool loop_init_4 = true;
            while(true) {
                if (!loop_init_4) {
                    int _e281 = k_16;
                    k_16 = (_e281 + 1);
                }
                loop_init_4 = false;
                int _e257 = k_16;
                if ((_e257 < 3)) {
                } else {
                    break;
                }
                {
                    ivec3 _e259 = n_7;
                    int _e260 = k_16;
                    int _e261 = lane(_e259, _e260);
                    int _e262 = k_16;
                    int _e263 = lane(size_2, _e262);
                    if ((_e261 >= _e263)) {
                        continue;
                    }
                    int _e265 = first_n_1;
                    int _e266 = first_size_1;
                    bool _e267 = sooner(_e265, _e266, _e261, _e263);
                    if (_e267) {
                        continue;
                    }
                    ivec3 _e268 = on_1;
                    int _e269 = k_16;
                    int _e271 = is_axis(_e269, 0);
                    int _e272 = k_16;
                    int _e274 = is_axis(_e272, 1);
                    int _e275 = k_16;
                    int _e277 = is_axis(_e275, 2);
                    on_1 = (_e268 + ivec3(_e271, _e274, _e277));
                }
            }
            ivec3 _e283 = cell_10;
            ivec3 _e284 = on_1;
            bool _e286 = may_step_buf4_(_e283, (way_var * _e284));
            if (!(_e286)) {
                uint _e289 = crossed_1;
                uint _e290 = steps_1;
                uint _e291 = leaps_1;
                return uvec4(0u, _e289, _e290, _e291);
            }
            ivec3 _e293 = cell_10;
            ivec3 _e294 = on_1;
            cell_10 = (_e293 + (way_var * _e294));
            ivec3 _e297 = n_7;
            ivec3 _e298 = on_1;
            n_7 = (_e297 + _e298);
            uint _e300 = crossed_1;
            int _e302 = on_1.x;
            int _e304 = on_1.y;
            int _e307 = on_1.z;
            crossed_1 = (_e300 + uint(((_e302 + _e304) + _e307)));
            uint _e311 = steps_1;
            steps_1 = (_e311 + 1u);
        }
    }
    uint _e318 = crossed_1;
    uint _e319 = steps_1;
    uint _e320 = leaps_1;
    return uvec4(0u, _e318, _e319, _e320);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint i_1 = id_1.x;
    uint _e5 = b_params.info.x;
    if ((i_1 >= _e5)) {
        return;
    }
    uvec4 a_15 = b_ends[(2u * i_1)];
    uvec4 b_12 = b_ends[((2u * i_1) + 1u)];
    uvec4 _e38 = sight_buf6_(ivec3(int(a_15.x), int(a_15.y), int(a_15.z)), ivec3(int(b_12.x), int(b_12.y), int(b_12.z)), (a_15.w != 0u));
    b_out[i_1] = _e38;
    return;
}

)")};

inline Kernel search() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52}), 6};
}

inline Kernel line() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 21, 12, 10, 11, 22, 23, 24, 25, 26, 51, 52, 53, 54, 55, 56, 57, 58}),
            joined(kGlsl, {0, 1, 53, 54, 7, 8, 9, 10, 14, 15, 16, 24, 25, 26, 27, 28, 55, 56, 57, 58, 59, 60, 61, 62}), 3};
}

} // namespace nemi::compute::sparse_paths
