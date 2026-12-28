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
    uint4 origin;
    uint4 origin_z;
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
    return int3(int(cell % size_.x), int((cell / size_.x) % size_.y), int(cell / (size_.x * size_.y)));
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
    return cells[uint(at.x) + (size_.x * (uint(at.y) + (size_.y * uint(at.z))))] != 0u;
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
            uint v = uint(at.x + d.x) + (size_.x * (uint(at.y + d.y) + (size_.y * uint(at.z + d.z))));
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

)"),
NEMI_MSL_SOURCE(R"(struct S3_Number {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct S3_Three {
    S3_Number x;
    S3_Number y;
    S3_Number z;
};

)"),
NEMI_MSL_SOURCE(R"(struct S3__Parts {
    S3_Number q;
    S3_Number r;
};

)"),
NEMI_MSL_SOURCE(R"(struct S5_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Three three(S3_Number x, S3_Number y, S3_Number z) {
    return S3_Three{x, y, z};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Number _number(uint low, uint high) {
    return S3_Number{low, high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Number pick(uint4 words, uint k) {
    if ((k % 2u) == 0u) {
        return _number(words.x, words.y);
    }
    return _number(words.z, words.w);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Number op_sub(S3_Number a, S3_Number b) {
    return _number(a.low - b.low, a.high - b.high - select(uint(0), uint(1), a.low < b.low));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Three number_op_sub(S3_Three a, S3_Three b) {
    return three(op_sub(a.x, b.x), op_sub(a.y, b.y), op_sub(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int floor_int(S3_Number a) {
    return int((a.low >> 16) | (a.high << 16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool _zero(S3_Number a) {
    return (a.low | a.high) == 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool _negative(S3_Number a) {
    return int(a.high) < 0;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool _below(S3_Number a, S3_Number b) {
    if (a.high != b.high) {
        return a.high < b.high;
    }
    return a.low < b.low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3__Parts _divide(S3_Number n, S3_Number d) {
    S3_Number q = _number(uint(0), uint(0));
    S3_Number r = _number(uint(0), uint(0));
    for (int i = 0, i_end1 = 64; i < i_end1; i++) {
        int b = 63 - i;
        uint bit = uint(0);
        if (b >= 32) {
            bit = (n.high >> uint(b - 32)) & 1u;
        } else {
            bit = (n.low >> uint(b)) & 1u;
        }
        r = _number((r.low << 1) | bit, (r.high << 1) | (r.low >> 31));
        if (!_below(r, d)) {
            r = op_sub(r, d);
            if (b >= 32) {
                q = _number(q.low, q.high | (uint(1) << uint(b - 32)));
            } else {
                q = _number(q.low | (uint(1) << uint(b)), q.high);
            }
        }
    }
    return S3__Parts{q, r};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Number op_neg(S3_Number a) {
    return op_sub(_number(uint(0), uint(0)), a);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Number _size(S3_Number a) {
    if (_negative(a)) {
        return op_neg(a);
    }
    return a;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3__Parts _divide_signed(S3_Number a, S3_Number b) {
    S3__Parts p = _divide(_size(a), _size(b));
    S3_Number q = p.q;
    S3_Number r = p.r;
    if (_negative(a) != _negative(b)) {
        q = op_neg(q);
    }
    if (_negative(a)) {
        r = op_neg(r);
    }
    return S3__Parts{q, r};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Number _up16(S3_Number a) {
    return _number(a.low << 16, (a.high << 16) | (a.low >> 16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Number op_add(S3_Number a, S3_Number b) {
    uint low = a.low + b.low;
    return _number(low, a.high + b.high + select(uint(0), uint(1), low < a.low));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Number op_div(S3_Number a, S3_Number b) {
    if (_zero(b)) {
        if (_negative(a)) {
            return _number(uint(0), uint(2147483648u));
        }
        return _number(uint(4294967295u), uint(2147483647));
    }
    S3__Parts first = _divide_signed(a, b);
    S3__Parts part_var = _divide_signed(_up16(first.r), b);
    return op_add(_up16(first.q), part_var.q);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Number _half(S3_Number a) {
    return _number((a.low >> 1) | (a.high << 31), a.high >> 1);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Number _square_root(S3_Number n) {
    S3_Number left = n;
    S3_Number r = _number(uint(0), uint(0));
    S3_Number bit = _number(uint(0), uint(1073741824));
    for (int i = 0, i_end2 = 32; i < i_end2; i++) {
        S3_Number next = op_add(r, bit);
        r = _half(r);
        if (!_below(left, next)) {
            left = op_sub(left, next);
            r = op_add(r, bit);
        }
        bit = _half(_half(bit));
    }
    return r;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Number root(S3_Number a) {
    if (_negative(a) || _zero(a)) {
        return _number(uint(0), uint(0));
    }
    if (a.high < 32768u) {
        return _square_root(_up16(a));
    }
    S3_Number r = _square_root(a);
    return _number(r.low << 8, (r.high << 8) | (r.low >> 24));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint _carry(uint sum, uint part_var) {
    return select(uint(0), uint(1), sum < part_var);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Number op_mul(S3_Number a, S3_Number b) {
    S3_Number x = _size(a);
    S3_Number y = _size(b);
    S5_Wide p00 = product_u32(x.low, y.low);
    S5_Wide p01 = product_u32(x.low, y.high);
    S5_Wide p10 = product_u32(x.high, y.low);
    S5_Wide p11 = product_u32(x.high, y.high);
    uint s1 = p00.high + p01.low;
    uint r1 = s1 + p10.low;
    uint c2 = _carry(s1, p01.low) + _carry(r1, p10.low);
    uint r2 = p01.high + p10.high + p11.low + c2;
    S3_Number out = _number(p00.low, r1);
    uint top = r2;
    if (_negative(a) != _negative(b)) {
        out = op_neg(out);
        top = (~top) + select(uint(0), uint(1), _zero(out));
    }
    S3_Number half_ = op_add(out, _number(uint(32768), uint(0)));
    top += select(uint(0), uint(1), _below(half_, out));
    return _number((half_.low >> 16) | (half_.high << 16), (half_.high >> 16) | (top << 16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Number dot3(S3_Three a, S3_Three b) {
    return op_add(op_add(op_mul(a.x, b.x), op_mul(a.y, b.y)), op_mul(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Number whole(int n) {
    return _number(uint(n) << 16, uint(n >> 16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Three number_op_add(S3_Three a, S3_Three b) {
    return three(op_add(a.x, b.x), op_add(a.y, b.y), op_add(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Three number_op_mul(S3_Three a, S3_Number n) {
    return three(op_mul(a.x, n), op_mul(a.y, n), op_mul(a.z, n));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S5_Wide ratio(S5_Wide a, uint b) {
    if (a.high == 0u) {
        return S5_Wide{a.low / b, uint(0)};
    }
    uint high = a.high / b;
    uint r = a.high % b;
    uint low = uint(0);
    for (int i = 0, i_end3 = 32; i < i_end3; i++) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Number part(uint a, uint b) {
    uint up = a << 16;
    uint low = up + b / 2u;
    S5_Wide q = ratio(S5_Wide{low, (a >> 16) + _carry(low, up)}, b);
    return _number(q.low, q.high);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool solid_buf0(const device uint* cells, uint4 size_, int3 at) {
    if ((((((at.x < 0) || (at.y < 0)) || (at.z < 0)) || (at.x >= int(size_.x))) || (at.y >= int(size_.y))) || (at.z >= int(size_.z))) {
        return true;
    }
    return cells[uint(at.x) + (size_.x * (uint(at.y) + (size_.y * uint(at.z))))] != 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Number axis_buf1(const device uint4* ends, uint k, uint lane) {
    return pick(ends[k + lane / 2u], lane);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* cells [[buffer(0)]], const device uint4* ends [[buffer(1)]], device uint* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    S3_Three origin = three(pick(params.origin, uint(0)), pick(params.origin, uint(1)), pick(params.origin_z, uint(0)));
    S3_Number cell = pick(params.origin_z, uint(1));
    S3_Three a = three(axis_buf1(ends, 4u * i, uint(0)), axis_buf1(ends, 4u * i, uint(1)), axis_buf1(ends, 4u * i, uint(2)));
    S3_Three b = three(axis_buf1(ends, (4u * i) + 2u, uint(0)), axis_buf1(ends, (4u * i) + 2u, uint(1)), axis_buf1(ends, (4u * i) + 2u, uint(2)));
    S3_Three d = number_op_sub(b, a);
    uint steps = uint(max(1, floor_int(op_div(root(dot3(d, d)), op_div(cell, whole(4)))) + 1));
    uint free = uint(1);
    for (int k = 0, k_end4 = (int(steps) + 1); k < k_end4; k++) {
        S3_Three at = number_op_sub(number_op_add(a, number_op_mul(d, part(uint(k), steps))), origin);
        int3 place = int3(floor_int(op_div(at.x, cell)), floor_int(op_div(at.y, cell)), floor_int(op_div(at.z, cell)));
        if (solid_buf0(cells, params.size_, place)) {
            free = uint(0);
            break;
        }
    }
    out[i] = free;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 size;
    uvec4 info;
    uvec4 origin;
    uvec4 origin_z;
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
    uint _e2 = size.x;
    uint _e6 = (cell / size.x);
    uint _e7 = size.y;
    return ivec3(int((cell - _e2 * (cell / _e2))), int((_e6 - _e7 * (_e6 / _e7))), int((cell / (size.x * size.y))));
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
    uint k_3 = 0u;
    k_3 = n_1;
    while(true) {
        uint _e4 = k_3;
        if ((_e4 > 0u)) {
        } else {
            break;
        }
        {
            uint _e7 = k_3;
            uint above = ((_e7 - 1u) / 2u);
            uvec4 other = b_items[(base + above)];
            bool _e16 = before(item, other);
            if (!(_e16)) {
                break;
            }
            uint _e19 = k_3;
            b_items[(base + _e19)] = other;
            k_3 = above;
        }
    }
    uint _e23 = k_3;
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
NEMI_COMPUTE_GLSL(R"(uvec4 load_buf2_(uint k_4) {
    uint _e3 = b_cells[k_4];
    uint _e8 = b_cells[(k_4 + 1u)];
    uint _e13 = b_cells[(k_4 + 2u)];
    uint _e18 = b_cells[(k_4 + 3u)];
    return uvec4(_e3, _e8, _e13, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 row_buf3_(uint table, uint list, uint j_1) {
    uint _e8 = b_cells[table];
    uvec4 _e13 = load_buf2_(((table + 1u) + (4u * ((list * _e8) + j_1))));
    return _e13;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint guess_buf4_(uvec4 size_2, uint count, uint at, uint goal, uint cell_1) {
    uint best = 0u;
    int e = 0;
    uint _e5 = distance_(size_2, cell_1, goal);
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
            uvec4 _e16 = row_buf3_(size_2.w, 2u, uint(_e14));
            uint start = _e16.x;
            uint _e18 = best;
            uint _e19 = distance_(size_2, cell_1, start);
            int _e21 = e;
            uint _e25 = b_scratch[(at + uint(_e21))];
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
NEMI_COMPUTE_GLSL(R"(bool solid_buf6_(uvec4 size_3, ivec3 at_1) {
    if (((((((at_1.x < 0) || (at_1.y < 0)) || (at_1.z < 0)) || (at_1.x >= int(size_3.x))) || (at_1.y >= int(size_3.y))) || (at_1.z >= int(size_3.z)))) {
        return true;
    }
    uint _e43 = b_cells[(uint(at_1.x) + (size_3.x * (uint(at_1.y) + (size_3.y * uint(at_1.z)))))];
    return (_e43 != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool across_buf7_(uvec4 size_4, ivec3 at_2, ivec3 d_2) {
    int _e3 = axes(d_2);
    if ((_e3 == 1)) {
        return true;
    }
    if ((d_2.x != 0)) {
        bool _e15 = solid_buf6_(size_4, (at_2 + ivec3(d_2.x, 0, 0)));
        if (_e15) {
            return false;
        }
    }
    if ((d_2.y != 0)) {
        bool _e25 = solid_buf6_(size_4, (at_2 + ivec3(0, d_2.y, 0)));
        if (_e25) {
            return false;
        }
    }
    if ((d_2.z != 0)) {
        bool _e35 = solid_buf6_(size_4, (at_2 + ivec3(0, 0, d_2.z)));
        if (_e35) {
            return false;
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 pop_buf8_(uint base_2, uint n_3) {
    uint k_5 = 0u;
    uint c_2 = 0u;
    uvec4 child = uvec4(0u);
    uvec4 top_1 = b_items[base_2];
    uint left_1 = (n_3 - 1u);
    uvec4 last = b_items[(base_2 + left_1)];
    while(true) {
        if (true) {
        } else {
            break;
        }
        {
            uint _e15 = k_5;
            c_2 = ((2u * _e15) + 1u);
            uint _e20 = c_2;
            if ((_e20 >= left_1)) {
                break;
            }
            uint _e23 = c_2;
            uvec4 _e26 = b_items[(base_2 + _e23)];
            child = _e26;
            uint _e28 = c_2;
            if (((_e28 + 1u) < left_1)) {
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
            uint _e48 = k_5;
            uvec4 _e51 = child;
            b_items[(base_2 + _e48)] = _e51;
            uint _e52 = c_2;
            k_5 = _e52;
        }
    }
    if ((left_1 > 0u)) {
        uint _e56 = k_5;
        b_items[(base_2 + _e56)] = last;
    }
    return top_1;
}

)"),
NEMI_COMPUTE_GLSL(R"(void weigh_buf9_(uvec4 size_5, uint count_1, uint at_3, uint goal_1) {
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
            uvec4 _e13 = row_buf3_(size_5.w, 2u, uint(_e11));
            int _e15 = e_1;
            uint _e21 = distance_(size_5, _e13.y, goal_1);
            uint _e22 = sum(_e13.z, _e21);
            b_scratch[(at_3 + uint(_e15))] = _e22;
            int _e25 = e_1;
            b_scratch[((at_3 + count_1) + uint(_e25))] = 0u;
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
                    uint _e52 = b_scratch[((at_3 + count_1) + uint(_e48))];
                    if (!((_e52 != 0u))) {
                        int _e59 = e_2;
                        uint _e63 = b_scratch[(at_3 + uint(_e59))];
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
                    uint _e73 = b_scratch[(at_3 + uint(_e69))];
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
            b_scratch[((at_3 + count_1) + _e83)] = 1u;
            uint _e89 = best_1;
            uvec4 _e90 = row_buf3_(size_5.w, 2u, _e89);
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
                    uint _e103 = b_scratch[((at_3 + count_1) + uint(_e99))];
                    if ((_e103 != 0u)) {
                        continue;
                    }
                    int _e108 = f;
                    uvec4 _e110 = row_buf3_(size_5.w, 2u, uint(_e108));
                    uint _e113 = distance_(size_5, _e110.y, done);
                    uint _e114 = sum(_e110.z, _e113);
                    uint _e115 = least_1;
                    uint _e116 = sum(_e114, _e115);
                    int _e118 = f;
                    uint _e122 = b_scratch[(at_3 + uint(_e118))];
                    if ((_e116 < _e122)) {
                        int _e125 = f;
                        b_scratch[(at_3 + uint(_e125))] = _e116;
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
    uint i_3 = id.x;
    if ((i_3 >= params.info.x)) {
        return;
    }
    uvec4 size_7 = params.size;
    uint count_3 = ((size_7.x * size_7.y) * size_7.z);
    uvec4 query = b_queries[i_3];
    uint start_1 = query.x;
    uint goal_2 = query.y;
    uint costs = (i_3 * params.info.z);
    uint before_var = (costs + count_3);
    uint weights = (before_var + count_3);
    uint base_3 = (i_3 * params.info.w);
    uint room_1 = params.info.w;
    if ((params.info.y != 0u)) {
        uint _e37 = b_cells[size_7.w];
        edges = _e37;
    }
    int c_end12_ = int(count_3);
    bool loop_init_8 = true;
    while(true) {
        if (!loop_init_8) {
            int _e56 = c;
            c = (_e56 + 1);
        }
        loop_init_8 = false;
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
            bool loop_init_9 = true;
            while(true) {
                if (!loop_init_9) {
                    int _e188 = k;
                    k = (_e188 + 1);
                }
                loop_init_9 = false;
                int _e117 = k;
                if ((_e117 < 26)) {
                } else {
                    break;
                }
                {
                    int k_14_ = k;
                    int m_15_ = ((k_14_ < 13) ? k_14_ : (k_14_ + 1));
                    int _e130 = (m_15_ / 3);
                    ivec3 d_4 = ivec3(((m_15_ - 3 * (m_15_ / 3)) - 1), ((_e130 - 3 * (_e130 / 3)) - 1), ((m_15_ / 9) - 1));
                    bool _e141 = solid_buf6_(size_7, (_e113 + d_4));
                    if (_e141) {
                        continue;
                    }
                    bool _e142 = across_buf7_(size_7, _e113, d_4);
                    if (!(_e142)) {
                        continue;
                    }
                    uint _e144 = length_(d_4);
                    uint next = (here + _e144);
                    uint v = (uint((_e113.x + d_4.x)) + (size_7.x * (uint((_e113.y + d_4.y)) + (size_7.y * uint((_e113.z + d_4.z))))));
                    uint _e167 = b_scratch[(costs + v)];
                    if ((next >= _e167)) {
                        continue;
                    }
                    b_scratch[(costs + v)] = next;
                    b_scratch[(before_var + v)] = u;
                    uint _e175 = edges;
                    uint _e176 = guess_buf4_(size_7, _e175, weights, goal_2, v);
                    uint _e177 = n;
                    uint _e181 = offer_buf1_(base_3, room_1, _e177, uvec4((next + _e176), next, v, 0u));
                    uint _e182 = n;
                    if ((_e181 == _e182)) {
                        uint _e184 = state;
                        state = (_e184 | 2u);
                    }
                    n = _e181;
                }
            }
            uint _e190 = edges;
            if ((_e190 == 0u)) {
                continue;
            }
            uint _e193 = edges;
            int j_end16_ = int(_e193);
            uint _e197 = first_buf5_(size_7.w, 0u, u);
            j = int(_e197);
            bool loop_init_10 = true;
            while(true) {
                if (!loop_init_10) {
                    int _e256 = j;
                    j = (_e256 + 1);
                }
                loop_init_10 = false;
                int _e200 = j;
                if ((_e200 < j_end16_)) {
                } else {
                    break;
                }
                {
                    int _e204 = j;
                    uvec4 _e206 = row_buf3_(size_7.w, 0u, uint(_e204));
                    if ((_e206.x != u)) {
                        break;
                    }
                    uint _e210 = flag();
                    if ((((_e206.w & _e210) != 0u) || (_e206.y >= count_3))) {
                        continue;
                    }
                    uint _e220 = b_cells[_e206.y];
                    if ((_e220 != 0u)) {
                        continue;
                    }
                    uint next_1 = (here + _e206.z);
                    uint _e229 = b_scratch[(costs + _e206.y)];
                    if ((next_1 >= _e229)) {
                        continue;
                    }
                    b_scratch[(costs + _e206.y)] = next_1;
                    uint _e239 = flag();
                    b_scratch[(before_var + _e206.y)] = (u | _e239);
                    uint _e241 = edges;
                    uint _e243 = guess_buf4_(size_7, _e241, weights, goal_2, _e206.y);
                    uint _e244 = n;
                    uint _e249 = offer_buf1_(base_3, room_1, _e244, uvec4((next_1 + _e243), next_1, _e206.y, 0u));
                    uint _e250 = n;
                    if ((_e249 == _e250)) {
                        uint _e252 = state;
                        state = (_e252 | 2u);
                    }
                    n = _e249;
                }
            }
        }
    }
    uint _e258 = nearest;
    bool _e259 = found;
    uint end = (_e259 ? goal_2 : _e258);
    c_1 = end;
    while(true) {
        uint _e264 = c_1;
        if ((_e264 != start_1)) {
        } else {
            break;
        }
        {
            uint _e266 = length_var;
            length_var = (_e266 + 1u);
            uint _e270 = c_1;
            uint _e273 = b_scratch[(before_var + _e270)];
            c_1 = (_e273 & 2147483647u);
        }
    }
    uint _e276 = length_var;
    if ((_e276 > params.extra.x)) {
        uint _e280 = state;
        state = (_e280 | 4u);
    } else {
        uint _e286 = length_var;
        k_1 = ((i_3 * params.extra.x) + _e286);
        c_1 = end;
        while(true) {
            uint _e289 = c_1;
            if ((_e289 != start_1)) {
            } else {
                break;
            }
            {
                uint _e292 = c_1;
                uint p = b_scratch[(before_var + _e292)];
                uint _e296 = k_1;
                k_1 = (_e296 - 1u);
                uint _e300 = k_1;
                uint _e302 = c_1;
                uint _e303 = flag();
                b_path[_e300] = (_e302 | (p & _e303));
                c_1 = (p & 2147483647u);
            }
        }
        uint _e309 = k_1;
        b_path[(_e309 - 1u)] = start_1;
    }
    bool _e317 = found;
    uint _e319 = settled;
    uint _e320 = length_var;
    uint _e321 = state;
    b_results[i_3] = uvec4((_e317 ? 1u : 0u), _e319, _e320, _e321);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 size;
    uvec4 info;
    uvec4 origin;
    uvec4 origin_z;
    uvec4 extra;
};
struct S3_Number {
    uint low;
    uint high;
};
struct S3_Three {
    S3_Number x;
    S3_Number y;
    S3_Number z;
};
struct S3_Parts {
    S3_Number q;
    S3_Number r;
};
struct S5_Wide {
    uint low;
    uint high;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_cells[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec4 b_ends[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S3_Three three(S3_Number x, S3_Number y, S3_Number z) {
    return S3_Three(x, y, z);
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Number _number(uint low_1, uint high_1) {
    return S3_Number(low_1, high_1);
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Number pick(uvec4 words, uint k_6) {
    if (((k_6 - 2u * (k_6 / 2u)) == 0u)) {
        S3_Number _e8 = _number(words.x, words.y);
        return _e8;
    }
    S3_Number _e11 = _number(words.z, words.w);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Number op_sub(S3_Number a_3, S3_Number b_3) {
    S3_Number _e15 = _number((a_3.low - b_3.low), ((a_3.high - b_3.high) - ((a_3.low < b_3.low) ? 1u : 0u)));
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Three number_op_sub(S3_Three a_4, S3_Three b_4) {
    S3_Number _e4 = op_sub(a_4.x, b_4.x);
    S3_Number _e7 = op_sub(a_4.y, b_4.y);
    S3_Number _e10 = op_sub(a_4.z, b_4.z);
    S3_Three _e11 = three(_e4, _e7, _e10);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(int floor_int(S3_Number a_5) {
    return int(((a_5.low >> 16u) | (a_5.high << 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _zero(S3_Number a_6) {
    return ((a_6.low | a_6.high) == 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _negative(S3_Number a_7) {
    return (int(a_7.high) < 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _below(S3_Number a_8, S3_Number b_5) {
    if ((a_8.high != b_5.high)) {
        return (a_8.high < b_5.high);
    }
    return (a_8.low < b_5.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Parts _divide(S3_Number n_4, S3_Number d_3) {
    S3_Number q = S3_Number(0u, 0u);
    S3_Number r = S3_Number(0u, 0u);
    int i = 0;
    uint bit = 0u;
    S3_Number _e4 = _number(0u, 0u);
    q = _e4;
    S3_Number _e8 = _number(0u, 0u);
    r = _e8;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e82 = i;
            i = (_e82 + 1);
        }
        loop_init = false;
        int _e13 = i;
        if ((_e13 < 64)) {
        } else {
            break;
        }
        {
            int _e15 = i;
            int b_12 = (63 - _e15);
            bit = 0u;
            if ((b_12 >= 32)) {
                bit = ((n_4.high >> uint(uint((b_12 - 32)))) & 1u);
            } else {
                bit = ((n_4.low >> uint(uint(b_12))) & 1u);
            }
            uint _e37 = r.low;
            uint _e40 = bit;
            uint _e43 = r.high;
            uint _e47 = r.low;
            S3_Number _e51 = _number(((_e37 << 1u) | _e40), ((_e43 << 1u) | (_e47 >> 31u)));
            r = _e51;
            S3_Number _e52 = r;
            bool _e53 = _below(_e52, d_3);
            if (!(_e53)) {
                S3_Number _e55 = r;
                S3_Number _e56 = op_sub(_e55, d_3);
                r = _e56;
                if ((b_12 >= 32)) {
                    uint _e60 = q.low;
                    uint _e62 = q.high;
                    S3_Number _e70 = _number(_e60, (_e62 | (1u << uint(uint((b_12 - 32))))));
                    q = _e70;
                } else {
                    uint _e72 = q.low;
                    uint _e79 = q.high;
                    S3_Number _e80 = _number((_e72 | (1u << uint(uint(b_12)))), _e79);
                    q = _e80;
                }
            }
        }
    }
    S3_Number _e84 = q;
    S3_Number _e85 = r;
    return S3_Parts(_e84, _e85);
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Number op_neg(S3_Number a_9) {
    S3_Number _e3 = _number(0u, 0u);
    S3_Number _e4 = op_sub(_e3, a_9);
    return _e4;
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Number _size(S3_Number a_10) {
    bool _e1 = _negative(a_10);
    if (_e1) {
        S3_Number _e2 = op_neg(a_10);
        return _e2;
    }
    return a_10;
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Parts _divide_signed(S3_Number a_11, S3_Number b_6) {
    S3_Number q_1 = S3_Number(0u, 0u);
    S3_Number r_1 = S3_Number(0u, 0u);
    S3_Number _e2 = _size(a_11);
    S3_Number _e3 = _size(b_6);
    S3_Parts _e4 = _divide(_e2, _e3);
    q_1 = _e4.q;
    r_1 = _e4.r;
    bool _e9 = _negative(a_11);
    bool _e10 = _negative(b_6);
    if ((_e9 != _e10)) {
        S3_Number _e12 = q_1;
        S3_Number _e13 = op_neg(_e12);
        q_1 = _e13;
    }
    bool _e14 = _negative(a_11);
    if (_e14) {
        S3_Number _e15 = r_1;
        S3_Number _e16 = op_neg(_e15);
        r_1 = _e16;
    }
    S3_Number _e17 = q_1;
    S3_Number _e18 = r_1;
    return S3_Parts(_e17, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Number _up16_(S3_Number a_12) {
    S3_Number _e11 = _number((a_12.low << 16u), ((a_12.high << 16u) | (a_12.low >> 16u)));
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Number op_add(S3_Number a_13, S3_Number b_7) {
    uint low_3 = (a_13.low + b_7.low);
    S3_Number _e14 = _number(low_3, ((a_13.high + b_7.high) + ((low_3 < a_13.low) ? 1u : 0u)));
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Number op_div(S3_Number a_14, S3_Number b_8) {
    bool _e2 = _zero(b_8);
    if (_e2) {
        bool _e3 = _negative(a_14);
        if (_e3) {
            S3_Number _e6 = _number(0u, 2147483648u);
            return _e6;
        }
        S3_Number _e9 = _number(4294967295u, 2147483647u);
        return _e9;
    }
    S3_Parts _e10 = _divide_signed(a_14, b_8);
    S3_Number _e12 = _up16_(_e10.r);
    S3_Parts _e13 = _divide_signed(_e12, b_8);
    S3_Number _e15 = _up16_(_e10.q);
    S3_Number _e17 = op_add(_e15, _e13.q);
    return _e17;
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Number _half(S3_Number a_15) {
    S3_Number _e11 = _number(((a_15.low >> 1u) | (a_15.high << 31u)), (a_15.high >> 1u));
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Number _square_root(S3_Number n_5) {
    S3_Number left = S3_Number(0u, 0u);
    S3_Number r_2 = S3_Number(0u, 0u);
    S3_Number bit_1 = S3_Number(0u, 0u);
    int i_1 = 0;
    left = n_5;
    S3_Number _e4 = _number(0u, 0u);
    r_2 = _e4;
    S3_Number _e8 = _number(0u, 1073741824u);
    bit_1 = _e8;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e32 = i_1;
            i_1 = (_e32 + 1);
        }
        loop_init_1 = false;
        int _e13 = i_1;
        if ((_e13 < 32)) {
        } else {
            break;
        }
        {
            S3_Number _e15 = r_2;
            S3_Number _e16 = bit_1;
            S3_Number _e17 = op_add(_e15, _e16);
            S3_Number _e18 = r_2;
            S3_Number _e19 = _half(_e18);
            r_2 = _e19;
            S3_Number _e20 = left;
            bool _e21 = _below(_e20, _e17);
            if (!(_e21)) {
                S3_Number _e23 = left;
                S3_Number _e24 = op_sub(_e23, _e17);
                left = _e24;
                S3_Number _e25 = r_2;
                S3_Number _e26 = bit_1;
                S3_Number _e27 = op_add(_e25, _e26);
                r_2 = _e27;
            }
            S3_Number _e28 = bit_1;
            S3_Number _e29 = _half(_e28);
            S3_Number _e30 = _half(_e29);
            bit_1 = _e30;
        }
    }
    S3_Number _e34 = r_2;
    return _e34;
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Number root(S3_Number a_16) {
    bool local_1 = false;
    bool _e1 = _negative(a_16);
    if (!(_e1)) {
        bool _e5 = _zero(a_16);
        local_1 = _e5;
    } else {
        local_1 = true;
    }
    bool _e7 = local_1;
    if (_e7) {
        S3_Number _e10 = _number(0u, 0u);
        return _e10;
    }
    if ((a_16.high < 32768u)) {
        S3_Number _e14 = _up16_(a_16);
        S3_Number _e15 = _square_root(_e14);
        return _e15;
    }
    S3_Number _e16 = _square_root(a_16);
    S3_Number _e27 = _number((_e16.low << 8u), ((_e16.high << 8u) | (_e16.low >> 24u)));
    return _e27;
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide product_u32_(uint a_17, uint b_9) {
    uint a0_ = (a_17 & 65535u);
    uint a1_ = (a_17 >> 16u);
    uint b0_ = (b_9 & 65535u);
    uint b1_ = (b_9 >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S5_Wide(((p00_ & 65535u) | (middle << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint _carry(uint sum_var, uint part_var) {
    return ((sum_var < part_var) ? 1u : 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Number op_mul(S3_Number a_18, S3_Number b_10) {
    uint r1_ = 0u;
    S3_Number out_ = S3_Number(0u, 0u);
    uint top = 0u;
    S3_Number _e2 = _size(a_18);
    S3_Number _e3 = _size(b_10);
    S5_Wide _e6 = product_u32_(_e2.low, _e3.low);
    S5_Wide _e9 = product_u32_(_e2.low, _e3.high);
    S5_Wide _e12 = product_u32_(_e2.high, _e3.low);
    S5_Wide _e15 = product_u32_(_e2.high, _e3.high);
    uint s1_ = (_e6.high + _e9.low);
    r1_ = (s1_ + _e12.low);
    uint _e23 = _carry(s1_, _e9.low);
    uint _e24 = r1_;
    uint _e26 = _carry(_e24, _e12.low);
    uint c2_ = (_e23 + _e26);
    uint r2_ = (((_e9.high + _e12.high) + _e15.low) + c2_);
    uint _e35 = r1_;
    S3_Number _e36 = _number(_e6.low, _e35);
    out_ = _e36;
    top = r2_;
    bool _e39 = _negative(a_18);
    bool _e40 = _negative(b_10);
    if ((_e39 != _e40)) {
        S3_Number _e42 = out_;
        S3_Number _e43 = op_neg(_e42);
        out_ = _e43;
        uint _e44 = top;
        S3_Number _e48 = out_;
        bool _e49 = _zero(_e48);
        top = (~(_e44) + (_e49 ? 1u : 0u));
    }
    S3_Number _e52 = out_;
    S3_Number _e55 = _number(32768u, 0u);
    S3_Number _e56 = op_add(_e52, _e55);
    uint _e57 = top;
    S3_Number _e60 = out_;
    bool _e61 = _below(_e56, _e60);
    top = (_e57 + (_e61 ? 1u : 0u));
    uint _e74 = top;
    S3_Number _e78 = _number(((_e56.low >> 16u) | (_e56.high << 16u)), ((_e56.high >> 16u) | (_e74 << 16u)));
    return _e78;
}

)"),
NEMI_COMPUTE_GLSL(R"(S5_Wide ratio(S5_Wide a_19, uint b_11) {
    uint r_3 = 0u;
    uint low_2 = 0u;
    int i_2 = 0;
    if ((a_19.high == 0u)) {
        return S5_Wide((a_19.low / b_11), 0u);
    }
    uint high_2 = (a_19.high / b_11);
    uint _e11 = a_19.high;
    r_3 = (_e11 - b_11 * (_e11 / b_11));
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e50 = i_2;
            i_2 = (_e50 + 1);
        }
        loop_init_2 = false;
        int _e19 = i_2;
        if ((_e19 < 32)) {
        } else {
            break;
        }
        {
            int _e21 = i_2;
            uint k_8 = uint((31 - _e21));
            uint _e25 = r_3;
            uint carry = (_e25 >> 31u);
            uint _e28 = r_3;
            r_3 = ((_e28 << 1u) | ((a_19.low >> uint(k_8)) & 1u));
            uint _e39 = r_3;
            if (((carry != 0u) || (_e39 >= b_11))) {
                uint _e42 = r_3;
                r_3 = (_e42 - b_11);
                uint _e44 = low_2;
                low_2 = (_e44 | (1u << uint(k_8)));
            }
        }
    }
    uint _e52 = low_2;
    return S5_Wide(_e52, high_2);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool solid_buf0_(uvec4 size_6, ivec3 at_4) {
    if (((((((at_4.x < 0) || (at_4.y < 0)) || (at_4.z < 0)) || (at_4.x >= int(size_6.x))) || (at_4.y >= int(size_6.y))) || (at_4.z >= int(size_6.z)))) {
        return true;
    }
    uint _e43 = b_cells[(uint(at_4.x) + (size_6.x * (uint(at_4.y) + (size_6.y * uint(at_4.z)))))];
    return (_e43 != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Number axis_buf1_(uint k_7, uint lane) {
    uvec4 _e7 = b_ends[(k_7 + (lane / 2u))];
    S3_Number _e8 = pick(_e7, lane);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint free = 1u;
    int k_2 = 0;
    Params params = b_params;
    uint i_3 = id_1.x;
    if ((i_3 >= params.info.x)) {
        return;
    }
    S3_Number _e9 = pick(params.origin, 0u);
    S3_Number _e12 = pick(params.origin, 1u);
    S3_Number _e15 = pick(params.origin_z, 0u);
    S3_Three _e16 = three(_e9, _e12, _e15);
    S3_Number _e19 = pick(params.origin_z, 1u);
    S3_Number _e23 = axis_buf1_((4u * i_3), 0u);
    S3_Number _e27 = axis_buf1_((4u * i_3), 1u);
    S3_Number _e31 = axis_buf1_((4u * i_3), 2u);
    S3_Three _e32 = three(_e23, _e27, _e31);
    S3_Number _e38 = axis_buf1_(((4u * i_3) + 2u), 0u);
    S3_Number _e44 = axis_buf1_(((4u * i_3) + 2u), 1u);
    S3_Number _e50 = axis_buf1_(((4u * i_3) + 2u), 2u);
    S3_Three _e51 = three(_e38, _e44, _e50);
    S3_Three _e52 = number_op_sub(_e51, _e32);
    S3_Number _e56 = op_mul(_e52.x, _e52.x);
    S3_Number _e59 = op_mul(_e52.y, _e52.y);
    S3_Number _e60 = op_add(_e56, _e59);
    S3_Number _e63 = op_mul(_e52.z, _e52.z);
    S3_Number _e64 = op_add(_e60, _e63);
    S3_Number _e65 = root(_e64);
    S3_Number _e72 = _number((uint(4) << 16u), uint((4 >> 16u)));
    S3_Number _e73 = op_div(_e19, _e72);
    S3_Number _e74 = op_div(_e65, _e73);
    int _e75 = floor_int(_e74);
    uint b_25_ = uint(max(1, (_e75 + 1)));
    int k_end23_ = (int(b_25_) + 1);
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e138 = k_2;
            k_2 = (_e138 + 1);
        }
        loop_init_3 = false;
        int _e88 = k_2;
        if ((_e88 < k_end23_)) {
        } else {
            break;
        }
        {
            int _e90 = k_2;
            uint a_24_ = uint(_e90);
            uint up_26_ = (a_24_ << 16u);
            uint low_27_ = (up_26_ + (b_25_ / 2u));
            uint _e99 = _carry(low_27_, up_26_);
            S5_Wide _e102 = ratio(S5_Wide(low_27_, ((a_24_ >> 16u) + _e99)), b_25_);
            S3_Number _e105 = _number(_e102.low, _e102.high);
            S3_Number _e107 = op_mul(_e52.x, _e105);
            S3_Number _e109 = op_mul(_e52.y, _e105);
            S3_Number _e111 = op_mul(_e52.z, _e105);
            S3_Three _e112 = three(_e107, _e109, _e111);
            S3_Number _e115 = op_add(_e32.x, _e112.x);
            S3_Number _e118 = op_add(_e32.y, _e112.y);
            S3_Number _e121 = op_add(_e32.z, _e112.z);
            S3_Three _e122 = three(_e115, _e118, _e121);
            S3_Three _e123 = number_op_sub(_e122, _e16);
            S3_Number _e125 = op_div(_e123.x, _e19);
            int _e126 = floor_int(_e125);
            S3_Number _e128 = op_div(_e123.y, _e19);
            int _e129 = floor_int(_e128);
            S3_Number _e131 = op_div(_e123.z, _e19);
            int _e132 = floor_int(_e131);
            ivec3 place_var = ivec3(_e126, _e129, _e132);
            bool _e135 = solid_buf0_(params.size, place_var);
            if (_e135) {
                free = 0u;
                break;
            }
        }
    }
    uint _e142 = free;
    b_out[i_3] = _e142;
    return;
}

)")};

inline Kernel search() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26}), 6};
}

inline Kernel line() {
    return {joined(kMetal, {0, 23, 24, 25, 26, 1, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57}),
            joined(kGlsl, {0, 27, 28, 29, 7, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55}), 3};
}

} // namespace nemi::compute::volume_paths
