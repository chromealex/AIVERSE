// Made by tools/fledge/shaders.py from nav_layers.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::nav_layers {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Place {
    bool inside;
    int x;
    int z;
    uint column;
    uint sub;
};

)"),
NEMI_MSL_SOURCE(R"(struct Parts {
    uint solid;
    uint count;
    uint floors;
    uint ground;
    uint beside;
    uint left;
    uint far;
    uint region;
    uint sides;
    uint all_;
};

)"),
NEMI_MSL_SOURCE(R"(struct Span {
    bool found;
    int low;
    int high;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    int4 person;
    uint4 window;
    uint4 misc;
    uint4 more;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Place place(uint4 info, uint4 window, uint i, uint per) {
    uint width = (window.z - window.x) + 1u;
    uint c = i / per;
    uint x = window.x + (c % width);
    uint z = window.y + c / width;
    return Place{i < ((width * ((window.w - window.y) + 1u)) * per), int(x), int(z), (z * info.x) + x, i % per};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Parts parts(uint4 info) {
    uint n = info.x * info.y;
    uint s = n * info.z;
    return Parts{n, n + (2u * s), (2u * n) + (2u * s), (2u * n) + (3u * s), (2u * n) + (4u * s), (2u * n) + (5u * s), (2u * n) + (6u * s), (2u * n) + (8u * s), (2u * n) + (10u * s), s};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool inside(int3 p, int x0, int x1, int z0, int z1) {
    return (((p.x >= x0) && (p.x <= x1)) && (p.z >= z0)) && (p.z <= z1);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Span with(Span s, int low, int high) {
    return Span{true, min(s.low, low), max(s.high, high)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int divide_down(int a, int b) {
    return select(-(((-a) + b - 1) / b), a / b, a >= 0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int divide_up(int a, int b) {
    return -divide_down(-a, b);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Span cross_lines(Span found, int3 a, int3 b, int u0, int u1, int v0, int v1) {
    if (a.x == b.x) {
        return found;
    }
    int3 p = select(b, a, a.x < b.x);
    int3 q = select(a, b, a.x < b.x);
    int size_ = q.x - p.x;
    Span out = found;
    for (int k = 0, k_end1 = 2; k < k_end1; k++) {
        int line = select(u0, u1, k == 1);
        if ((line < p.x) || (line > q.x)) {
            continue;
        }
        int v = p.z * size_ + (q.z - p.z) * (line - p.x);
        if ((v < v0 * size_) || (v > v1 * size_)) {
            continue;
        }
        int y = p.y * size_ + (q.y - p.y) * (line - p.x);
        out = with(out, divide_down(y, size_), divide_up(y, size_));
    }
    return out;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Span edge(Span found, int3 a, int3 b, int x0, int x1, int z0, int z1) {
    return cross_lines(cross_lines(found, a, b, x0, x1, z0, z1), a.zyx, b.zyx, z0, z1, x0, x1);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool op_less(S1_Wide a, S1_Wide b) {
    if (a.high != b.high) {
        return int(a.high) < int(b.high);
    }
    return a.low < b.low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int quotient(S1_Wide n, int area, int from, int to) {
    int low = from;
    int high = to;
    while (low < high) {
        int m = low + (high - low + 1) / 2;
        if (op_less(n, product(m, area))) {
            high = m - 1;
        } else {
            low = m;
        }
    }
    return low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Span heights(int3 a, int3 b, int3 c, int x0, int x1, int z0, int z1) {
    Span out = Span{false, 2147483647, -2147483647};
    int3 low = min(a, min(b, c));
    int3 high = max(a, max(b, c));
    if ((((high.x < x0) || (low.x > x1)) || (high.z < z0)) || (low.z > z1)) {
        return Span{false, 0, 0};
    }
    if (inside(a, x0, x1, z0, z1)) {
        out = with(out, a.y, a.y);
    }
    if (inside(b, x0, x1, z0, z1)) {
        out = with(out, b.y, b.y);
    }
    if (inside(c, x0, x1, z0, z1)) {
        out = with(out, c.y, c.y);
    }
    out = edge(out, a, b, x0, x1, z0, z1);
    out = edge(out, b, c, x0, x1, z0, z1);
    out = edge(out, c, a, x0, x1, z0, z1);
    for (int k = 0, k_end2 = 4; k < k_end2; k++) {
        int x = select(x0, x1, (k % 2) == 1);
        int z = select(z0, z1, k >= 2);
        int wa = (c.x - b.x) * (z - b.z) - (c.z - b.z) * (x - b.x);
        int wb = (a.x - c.x) * (z - c.z) - (a.z - c.z) * (x - c.x);
        int wc = (b.x - a.x) * (z - a.z) - (b.z - a.z) * (x - a.x);
        int area = wa + wb + wc;
        if (area == 0) {
            break;
        }
        if (area < 0) {
            wa = -wa;
            wb = -wb;
            wc = -wc;
            area = -area;
        }
        if (((wa < 0) || (wb < 0)) || (wc < 0)) {
            continue;
        }
        S1_Wide sum = op_add(op_add(product(wa, a.y), product(wb, b.y)), product(wc, c.y));
        int y = quotient(sum, area, low.y, high.y);
        out = with(out, y, select(y, y + 1, op_less(product(y, area), sum)));
    }
    return out;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device int4* shapes [[buffer(0)]], device uint* field [[buffer(1)]], device atomic_uint* counter [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint4 info = params.info;
    Place at = place(info, params.window, id.x, uint(1));
    if (!at.inside) {
        return;
    }
    Parts part = parts(info);
    int size_ = params.person.z;
    int x0 = at.x * size_;
    int z0 = at.z * size_;
    int top = int(params.more.x);
    uint3 spans[33];
    for (int i_3 = 0; i_3 < 33; i_3++) { spans[i_3] = uint3(0u); }
    uint n = uint(0);
    bool over = false;
    for (int t = 0, t_end4 = int(params.misc.x); t < t_end4; t++) {
        int4 corners = shapes[params.more.z + uint(t)];
        Span found = heights(shapes[corners.x].xyz, shapes[corners.y].xyz, shapes[corners.z].xyz, x0, x0 + size_, z0, z0 + size_);
        if (((!found.found) || (found.high < 0)) || (found.low > top)) {
            continue;
        }
        uint3 span = uint3(uint(max(found.low, 0)), uint(min(found.high, top)), uint(corners.w));
        uint first = uint(0);
        while (first < n) {
            if (spans[first].y >= span.x) {
                break;
            }
            first = first + 1u;
        }
        uint end = first;
        while (end < n) {
            uint3 other = spans[end];
            if (other.x > span.y) {
                break;
            }
            span.x = min(span.x, other.x);
            span.y = max(span.y, other.y);
            if (int(span.y) - int(other.y) <= params.person.y) {
                span.z = max(span.z, other.z);
            }
            end = end + 1u;
        }
        if (end == first) {
            uint k = n;
            while (k > first) {
                spans[k] = spans[k - 1u];
                k = k - 1u;
            }
            n = n + 1u;
        } else if (end > (first + 1u)) {
            uint k = end;
            while (k < n) {
                spans[k - ((end - first) - 1u)] = spans[k];
                k = k + 1u;
            }
            n = n - ((end - first) - 1u);
        }
        spans[first] = span;
        if (n > info.z) {
            over = true;
            n = info.z;
        }
    }
    if (over) {
        atomic_fetch_add_explicit(&counter[0], uint(1), memory_order_relaxed);
    }
    field[at.column] = n;
    for (int k = 0, k_end5 = int(info.z); k < k_end5; k++) {
        uint to = part.solid + (2u * ((at.column * info.z) + uint(k)));
        uint3 span = uint3(0u);
        if (uint(k) < n) {
            span = spans[k];
        }
        field[to] = span.x | (span.y << 16);
        field[to + 1u] = span.z | (span.z << 8);
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int side_x(int d) {
    return select(select(0, 1, d == 2), -1, d == 0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int side_z(int d) {
    return select(select(0, 1, d == 1), -1, d == 3);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int roof_of_buf0(device uint* field, uint solid, uint first, uint k, uint n) {
    if (k < n) {
        return int(field[solid + (2u * (first + k))] & 65535u);
    }
    return 65535;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int floor_of_buf1(device uint* field, uint solid, uint first, uint k) {
    return int(field[solid + (2u * (first + k))] >> 16);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* field [[buffer(0)]], constant Params& params [[buffer(8)]]) {
    uint4 info = params.info;
    Place at = place(info, params.window, id.x, uint(1));
    if (!at.inside) {
        return;
    }
    Parts part = parts(info);
    int height = params.person.x;
    int step_ = params.person.y;
    uint column = at.column * info.z;
    uint n = field[at.column];
    uint kinds[32];
    for (int i_1 = 0; i_1 < 32; i_1++) { kinds[i_1] = uint(0); }
    for (int k = 0, k_end2 = int(n); k < k_end2; k++) {
        kinds[k] = field[(part.solid + (2u * (column + uint(k)))) + 1u] & 255u;
    }
    if ((params.misc.w & 1u) != 0u) {
        uint kind = uint(0);
        bool walked = false;
        int below = 0;
        for (int k = 0, k_end3 = int(n); k < k_end3; k++) {
            bool walk = kinds[k] != 0u;
            int y = floor_of_buf1(field, part.solid, column, uint(k));
            if (((!walk) && walked) && (abs(y - below) <= step_)) {
                kinds[k] = kind;
            }
            walked = walk;
            kind = kinds[k];
            below = y;
        }
    }
    for (int k = 0, k_end4 = int(n); k < k_end4; k++) {
        int y = floor_of_buf1(field, part.solid, column, uint(k));
        int roof = roof_of_buf0(field, part.solid, column, uint(k) + 1u, n);
        if (((params.misc.w & 2u) != 0u) && (kinds[k] != 0u)) {
            int deepest = 65535;
            int low = y;
            int high = y;
            for (int d = 0, d_end5 = 4; d < d_end5; d++) {
                int nx = at.x + side_x(d);
                int nz = at.z + side_z(d);
                if ((((nx < 0) || (nz < 0)) || (nx >= int(info.x))) || (nz >= int(info.y))) {
                    deepest = min(deepest, (-step_) - y);
                    continue;
                }
                uint other = (uint(nz) * info.x) + uint(nx);
                uint first = other * info.z;
                uint count = field[other];
                if (min(roof, roof_of_buf0(field, part.solid, first, uint(0), count)) - max(y, -step_) > height) {
                    deepest = min(deepest, (-step_) - y);
                }
                for (int j = 0, j_end6 = int(count); j < j_end6; j++) {
                    int ny = floor_of_buf1(field, part.solid, first, uint(j));
                    if (min(roof, roof_of_buf0(field, part.solid, first, uint(j) + 1u, count)) - max(y, ny) > height) {
                        deepest = min(deepest, ny - y);
                        if (abs(ny - y) <= step_) {
                            low = min(low, ny);
                            high = max(high, ny);
                        }
                    }
                }
            }
            if ((deepest < (-step_)) || (high - low > step_)) {
                kinds[k] = uint(0);
            }
        }
        if (((params.misc.w & 4u) != 0u) && (roof - y < height)) {
            kinds[k] = uint(0);
        }
    }
    for (int k = 0, k_end7 = int(n); k < k_end7; k++) {
        uint to = (part.solid + (2u * (column + uint(k)))) + 1u;
        field[to] = (field[to] & 255u) | (kinds[k] << 8);
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device int4* shapes [[buffer(0)]], device uint* field [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint4 info = params.info;
    Place at = place(info, params.window, id.x, uint(1));
    if (!at.inside) {
        return;
    }
    Parts part = parts(info);
    int size_ = params.person.z;
    uint column = at.column * info.z;
    uint n = field[at.column];
    int x = at.x * size_ + size_ / 2;
    int z = at.z * size_ + size_ / 2;
    uint m = uint(0);
    for (int k = 0, k_end1 = int(n); k < k_end1; k++) {
        uint kind = field[(part.solid + (2u * (column + uint(k)))) + 1u] >> 8;
        if (kind == 0u) {
            continue;
        }
        int y = floor_of_buf1(field, part.solid, column, uint(k));
        int room = roof_of_buf0(field, part.solid, column, uint(k) + 1u, n) - y;
        for (int b = 0, b_end2 = int(params.misc.y); b < b_end2; b++) {
            int4 low = shapes[params.more.w + (2u * uint(b))];
            int4 high = shapes[(params.more.w + (2u * uint(b))) + 1u];
            if ((((((x >= low.x) && (x <= high.x)) && (z >= low.z)) && (z <= high.z)) && (y >= low.y)) && (y <= high.y)) {
                kind = uint(low.w);
            }
        }
        field[(part.floors + column) + m] = uint(y) | (min(uint(room), uint(65535)) << 16);
        field[(part.ground + column) + m] = kind;
        m = m + 1u;
    }
    field[part.count + at.column] = m;
    for (int k = int(m), k_end3 = int(info.z); k < k_end3; k++) {
        field[(part.floors + column) + uint(k)] = uint(0);
        field[(part.ground + column) + uint(k)] = uint(0);
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint none() {
    return uint(4294967295u);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* field [[buffer(0)]], constant Params& params [[buffer(8)]]) {
    uint4 info = params.info;
    Place at = place(info, params.window, id.x, uint(1));
    if (!at.inside) {
        return;
    }
    Parts part = parts(info);
    uint column = at.column * info.z;
    uint n = field[part.count + at.column];
    for (int k = 0, k_end1 = int(info.z); k < k_end1; k++) {
        uint beside = none();
        if (uint(k) < n) {
            uint me = field[(part.floors + column) + uint(k)];
            int y = int(me & 65535u);
            int roof = y + int(me >> 16);
            for (int d = 0, d_end2 = 4; d < d_end2; d++) {
                int nx = at.x + side_x(d);
                int nz = at.z + side_z(d);
                if ((((nx < 0) || (nz < 0)) || (nx >= int(info.x))) || (nz >= int(info.y))) {
                    continue;
                }
                uint other = (uint(nz) * info.x) + uint(nx);
                for (int j = 0, j_end3 = int(field[part.count + other]); j < j_end3; j++) {
                    uint there = field[(part.floors + (other * info.z)) + uint(j)];
                    int ny = int(there & 65535u);
                    if ((min(roof, ny + int(there >> 16)) - max(y, ny) >= params.person.x) && (abs(ny - y) <= params.person.y)) {
                        beside = (beside & (~(255u << (8u * uint(d))))) | (uint(j) << (8u * uint(d)));
                        break;
                    }
                }
            }
        }
        field[(part.beside + column) + uint(k)] = beside;
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint next_floor_buf0(device uint* field, uint4 info, uint beside, uint s, int d) {
    uint k = (field[beside + s] >> (8u * uint(d))) & 255u;
    if (k == 255u) {
        return none();
    }
    uint c = s / info.z;
    int x = int(c % info.x) + side_x(d);
    int z = int(c / info.x) + side_z(d);
    return (((uint(z) * info.x) + uint(x)) * info.z) + k;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* field [[buffer(0)]], constant Params& params [[buffer(8)]]) {
    uint4 info = params.info;
    Place at = place(info, params.window, id.x, info.z);
    if (!at.inside) {
        return;
    }
    Parts part = parts(info);
    uint s = (at.column * info.z) + at.sub;
    uint far = uint(0);
    if (at.sub < field[part.count + at.column]) {
        if (field[part.ground + s] != 0u) {
            int count = 0;
            for (int d = 0, d_end1 = 4; d < d_end1; d++) {
                uint n = next_floor_buf0(field, info, part.beside, s, d);
                if (n != none()) {
                    if (field[part.ground + n] != 0u) {
                        count += 1;
                    }
                }
            }
            if (count == 4) {
                far = info.w;
            }
        }
    }
    field[part.far + s] = far;
    field[(part.far + part.all_) + s] = far;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* field [[buffer(0)]], constant Params& params [[buffer(8)]]) {
    uint4 info = params.info;
    Place at = place(info, params.window, id.x, info.z);
    if (!at.inside) {
        return;
    }
    Parts part = parts(info);
    uint s = (at.column * info.z) + at.sub;
    uint from = part.far + (params.misc.z * part.all_);
    uint to = part.far + ((1u - params.misc.z) * part.all_);
    uint best = field[from + s];
    if (at.sub < field[part.count + at.column]) {
        for (int d = 0, d_end1 = 4; d < d_end1; d++) {
            uint n = next_floor_buf0(field, info, part.beside, s, d);
            if (n == none()) {
                continue;
            }
            best = min(best, min(info.w, field[from + n] + 2u));
            uint across = next_floor_buf0(field, info, part.beside, n, (d + 1) % 4);
            if (across != none()) {
                best = min(best, min(info.w, field[from + across] + 3u));
            }
        }
    }
    field[to + s] = best;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* field [[buffer(0)]], constant Params& params [[buffer(8)]]) {
    uint4 info = params.info;
    Place at = place(info, params.window, id.x, info.z);
    if (!at.inside) {
        return;
    }
    Parts part = parts(info);
    uint s = (at.column * info.z) + at.sub;
    field[part.left + s] = select(field[part.ground + s], uint(0), field[part.far + s] < info.w);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* field [[buffer(0)]], constant Params& params [[buffer(8)]]) {
    uint4 info = params.info;
    Place at = place(info, params.window, id.x, info.z);
    if (!at.inside) {
        return;
    }
    Parts part = parts(info);
    uint s = (at.column * info.z) + at.sub;
    uint region = uint(0);
    if (at.sub < field[part.count + at.column]) {
        if (field[part.left + s] != 0u) {
            region = s + 1u;
        }
    }
    field[part.region + s] = region;
    field[(part.region + part.all_) + s] = region;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool same_tile(uint4 info, uint tile, uint s, uint n) {
    uint a = s / info.z;
    uint b = n / info.z;
    return (((a % info.x) / tile) == ((b % info.x) / tile)) && ((a / info.x / tile) == (b / info.x / tile));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint linked_buf1(device uint* field, uint4 info, uint tile, Parts part, uint s, int d) {
    uint n = next_floor_buf0(field, info, part.beside, s, d);
    if (n == none()) {
        return n;
    }
    uint kind = field[part.left + s];
    if (kind == 0u) {
        return none();
    }
    if ((field[part.left + n] != kind) || (!same_tile(info, tile, s, n))) {
        return none();
    }
    return select(none(), n, next_floor_buf0(field, info, part.beside, n, (d + 2) % 4) == s);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* field [[buffer(0)]], device atomic_uint* counter [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint4 info = params.info;
    Place at = place(info, params.window, id.x, info.z);
    if (!at.inside) {
        return;
    }
    Parts part = parts(info);
    uint s = (at.column * info.z) + at.sub;
    uint from = part.region + (params.misc.z * part.all_);
    uint to = part.region + ((1u - params.misc.z) * part.all_);
    uint old = field[from + s];
    uint region = old;
    if (old != 0u) {
        for (int d = 0, d_end1 = 4; d < d_end1; d++) {
            uint n = linked_buf1(field, info, uint(params.person.w), part, s, d);
            if (n != none()) {
                region = min(region, field[from + n]);
            }
        }
    }
    field[to + s] = region;
    if (region != old) {
        atomic_fetch_add_explicit(&counter[1], uint(1), memory_order_relaxed);
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint highest_buf1(device uint* field, uint4 info, Parts part, uint n, int d, uint height) {
    if (n == none()) {
        return height;
    }
    uint out = max(height, field[part.floors + n] & 65535u);
    uint m = next_floor_buf0(field, info, part.beside, n, d);
    if (m == none()) {
        return out;
    }
    return max(out, field[part.floors + m] & 65535u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint linked_buf2(device uint* field, uint4 info, uint tile, Parts part, uint s, int d) {
    uint n = next_floor_buf0(field, info, part.beside, s, d);
    if (n == none()) {
        return n;
    }
    uint kind = field[part.left + s];
    if (kind == 0u) {
        return none();
    }
    if ((field[part.left + n] != kind) || (!same_tile(info, tile, s, n))) {
        return none();
    }
    return select(none(), n, next_floor_buf0(field, info, part.beside, n, (d + 2) % 4) == s);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool outline_buf3(device uint* field, uint4 info, uint tile, Parts part, uint s, int d) {
    uint n = linked_buf2(field, info, tile, part, s, d);
    if (n == none()) {
        return true;
    }
    return field[part.region + n] != field[part.region + s];
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* field [[buffer(0)]], constant Params& params [[buffer(8)]]) {
    uint4 info = params.info;
    Place at = place(info, params.window, id.x, 4u * info.z);
    if (!at.inside) {
        return;
    }
    Parts part = parts(info);
    uint tile = uint(params.person.w);
    uint k = at.sub / 4u;
    int d = int(at.sub % 4u);
    uint s = (at.column * info.z) + k;
    uint e = (s * 4u) + uint(d);
    uint next = none();
    uint corner = uint(0);
    uint height = uint(0);
    uint behind = uint(0);
    bool is_outline = k < field[part.count + at.column];
    if (is_outline) {
        is_outline = field[part.region + s] != 0u;
    }
    if (is_outline) {
        is_outline = outline_buf3(field, info, tile, part, s, d);
    }
    if (is_outline) {
        int turn = (d + 1) % 4;
        uint cur = s;
        for (int step_ = 0, step__end1 = 8; step_ < step__end1; step_++) {
            if (outline_buf3(field, info, tile, part, cur, turn)) {
                next = (cur * 4u) + uint(turn);
                break;
            }
            cur = next_floor_buf0(field, info, part.beside, cur, turn);
            turn = (turn + 3) % 4;
        }
        uint x = uint(at.x) + select(uint(0), uint(1), (d == 1) || (d == 2));
        uint z = uint(at.z) + select(uint(0), uint(1), (d == 0) || (d == 1));
        corner = x | (z << 16);
        int after = (d + 1) % 4;
        uint n = next_floor_buf0(field, info, part.beside, s, d);
        height = highest_buf1(field, info, part, n, after, field[part.floors + s] & 65535u);
        height = highest_buf1(field, info, part, next_floor_buf0(field, info, part.beside, s, after), d, height);
        if (n != none()) {
            if (same_tile(info, tile, s, n)) {
                behind = field[part.region + n];
            }
        }
    }
    uint all_ = 4u * part.all_;
    uint to = part.sides + e;
    uint jump = select(next, e, next == none());
    uint least = select(e, none(), next == none());
    field[to] = next;
    field[to + all_] = jump;
    field[to + (2u * all_)] = least;
    field[to + (3u * all_)] = jump;
    field[to + (4u * all_)] = least;
    field[to + (5u * all_)] = corner;
    field[to + (6u * all_)] = height;
    field[to + (7u * all_)] = behind;
    field[to + (8u * all_)] = uint(0);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* field [[buffer(0)]], constant Params& params [[buffer(8)]]) {
    uint4 info = params.info;
    Place at = place(info, params.window, id.x, 4u * info.z);
    if (!at.inside) {
        return;
    }
    Parts part = parts(info);
    uint all_ = 4u * part.all_;
    uint e = ((at.column * info.z) * 4u) + at.sub;
    uint from = (part.sides + all_) + ((params.misc.z * 2u) * all_);
    uint to = (part.sides + all_) + (((1u - params.misc.z) * 2u) * all_);
    uint jump = field[from + e];
    if (field[part.sides + e] == none()) {
        field[to + e] = jump;
        field[(to + all_) + e] = field[(from + all_) + e];
        return;
    }
    field[(to + all_) + e] = min(field[(from + all_) + e], field[(from + all_) + jump]);
    field[to + e] = field[from + jump];
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int2 corner_of(uint v) {
    return int2(int(v & 65535u), int(v >> 16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide wide(int a) {
    return S1_Wide{uint(a), uint(a >> 31)};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* field [[buffer(0)]], constant Params& params [[buffer(8)]]) {
    uint4 info = params.info;
    Place at = place(info, params.window, id.x, 4u * info.z);
    if (!at.inside) {
        return;
    }
    Parts part = parts(info);
    uint all_ = 4u * part.all_;
    uint start = ((at.column * info.z) * 4u) + at.sub;
    uint next = part.sides;
    uint corners = next + (5u * all_);
    uint behind = next + (7u * all_);
    uint kept = next + (8u * all_);
    if ((field[next + start] == none()) || (field[(next + (2u * all_)) + start] != start)) {
        return;
    }
    bool any_ = false;
    uint lowest = start;
    uint highest = start;
    uint e = start;
    uint guard = uint(0);
    while ((guard == 0u) || ((e != start) && (guard < all_))) {
        uint n = field[next + e];
        if (field[behind + e] != field[behind + n]) {
            field[kept + e] = uint(1);
            any_ = true;
        }
        int2 c = corner_of(field[corners + e]);
        int2 l = corner_of(field[corners + lowest]);
        int2 h = corner_of(field[corners + highest]);
        if ((c.x < l.x) || ((c.x == l.x) && (c.y < l.y))) {
            lowest = e;
        }
        if ((c.x > h.x) || ((c.x == h.x) && (c.y > h.y))) {
            highest = e;
        }
        e = n;
        guard = guard + 1u;
    }
    if (!any_) {
        field[kept + lowest] = uint(1);
        field[kept + highest] = uint(1);
    }
    uint begin = start;
    while (field[kept + begin] == 0u) {
        begin = field[next + begin];
    }
    int error = int(params.more.y * params.more.y);
    uint a = begin;
    guard = uint(0);
    while (guard < all_) {
        uint first = field[next + a];
        uint b = first;
        while (field[kept + b] == 0u) {
            b = field[next + b];
        }
        bool added = false;
        if ((field[behind + first] == 0u) && (first != b)) {
            int2 ca = corner_of(field[corners + a]);
            int2 line = corner_of(field[corners + b]) - ca;
            int long_ = line.x * line.x + line.y * line.y;
            S1_Wide best = wide(-1);
            uint pick = none();
            uint q = first;
            while (q != b) {
                int2 v = corner_of(field[corners + q]) - ca;
                S1_Wide far = wide(0);
                if (long_ > 0) {
                    int area = 4 * (line.x * v.y - line.y * v.x);
                    far = product(area, area);
                } else {
                    far = op_add(product(4 * v.x, 4 * v.x), product(4 * v.y, 4 * v.y));
                }
                if (op_less(best, far)) {
                    best = far;
                    pick = q;
                }
                q = field[next + q];
            }
            S1_Wide limit = wide(error);
            if (long_ > 0) {
                limit = product(error, long_);
            }
            if ((pick != none()) && op_less(limit, best)) {
                field[kept + pick] = uint(1);
                added = true;
            }
        }
        if (!added) {
            a = b;
            if (a == begin) {
                break;
            }
        }
        guard = guard + 1u;
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Place {
    bool inside;
    int x;
    int z;
    uint column;
    uint sub;
};
struct Parts {
    uint solid;
    uint count;
    uint floors;
    uint ground;
    uint beside;
    uint left;
    uint far;
    uint region;
    uint sides;
    uint all_;
};
struct Span {
    bool found;
    int low;
    int high;
};
struct S1_Wide {
    uint low;
    uint high;
};
struct Params {
    uvec4 info;
    ivec4 person;
    uvec4 window;
    uvec4 misc;
    uvec4 more;
};
layout(std430, binding = 0) readonly buffer Block0 { ivec4 b_shapes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_field[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_counter[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(Place place(uvec4 info, uvec4 window, uint i, uint per) {
    uint width = ((window.z - window.x) + 1u);
    uint c_1 = (i / per);
    uint x = (window.x + (c_1 - width * (c_1 / width)));
    uint z = (window.y + (c_1 / width));
    return Place((i < ((width * ((window.w - window.y) + 1u)) * per)), int(x), int(z), ((z * info.x) + x), (i - per * (i / per)));
}

)"),
NEMI_COMPUTE_GLSL(R"(Parts parts(uvec4 info_1) {
    uint n_6 = (info_1.x * info_1.y);
    uint s_9 = (n_6 * info_1.z);
    return Parts(n_6, (n_6 + (2u * s_9)), ((2u * n_6) + (2u * s_9)), ((2u * n_6) + (3u * s_9)), ((2u * n_6) + (4u * s_9)), ((2u * n_6) + (5u * s_9)), ((2u * n_6) + (6u * s_9)), ((2u * n_6) + (8u * s_9)), ((2u * n_6) + (10u * s_9)), s_9);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool inside(ivec3 p, int x0_, int x1_, int z0_, int z1_) {
    return ((((p.x >= x0_) && (p.x <= x1_)) && (p.z >= z0_)) && (p.z <= z1_));
}

)"),
NEMI_COMPUTE_GLSL(R"(Span with(Span s, int low_1, int high_1) {
    return Span(true, min(s.low, low_1), max(s.high, high_1));
}

)"),
NEMI_COMPUTE_GLSL(R"(int divide_down(int a_1, int b_2) {
    return ((a_1 >= 0) ? (a_1 / b_2) : -((((-(a_1) + b_2) - 1) / b_2)));
}

)"),
NEMI_COMPUTE_GLSL(R"(Span cross_lines(Span found, ivec3 a_2, ivec3 b_3, int u0_, int u1_, int v0_, int v1_) {
    Span out_ = Span(false, 0, 0);
    int k_10 = 0;
    if ((a_2.x == b_3.x)) {
        return found;
    }
    ivec3 p_1 = ((a_2.x < b_3.x) ? a_2 : b_3);
    ivec3 q_1 = ((a_2.x < b_3.x) ? b_3 : a_2);
    int b_3_ = (q_1.x - p_1.x);
    out_ = found;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e66 = k_10;
            k_10 = (_e66 + 1);
        }
        loop_init = false;
        int _e25 = k_10;
        if ((_e25 < 2)) {
        } else {
            break;
        }
        {
            int _e27 = k_10;
            int line = ((_e27 == 1) ? u1_ : u0_);
            if (((line < p_1.x) || (line > q_1.x))) {
                continue;
            }
            int v_1 = ((p_1.z * b_3_) + ((q_1.z - p_1.z) * (line - p_1.x)));
            if (((v_1 < (v0_ * b_3_)) || (v_1 > (v1_ * b_3_)))) {
                continue;
            }
            int a_2_ = ((p_1.y * b_3_) + ((q_1.y - p_1.y) * (line - p_1.x)));
            Span _e59 = out_;
            int _e60 = divide_down(a_2_, b_3_);
            int _e62 = divide_down(-(a_2_), b_3_);
            Span _e64 = with(_e59, _e60, -(_e62));
            out_ = _e64;
        }
    }
    Span _e68 = out_;
    return _e68;
}

)"),
NEMI_COMPUTE_GLSL(R"(Span edge(Span found_1, ivec3 a_3, ivec3 b_4, int x0_1, int x1_1, int z0_1, int z1_1) {
    Span _e7 = cross_lines(found_1, a_3, b_4, x0_1, x1_1, z0_1, z1_1);
    Span _e10 = cross_lines(_e7, a_3.zyx, b_4.zyx, z0_1, z1_1, x0_1, x1_1);
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide op_add(S1_Wide a_4, S1_Wide b_5) {
    uint low_3 = (a_4.low + b_5.low);
    return S1_Wide(low_3, ((a_4.high + b_5.high) + ((low_3 < a_4.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide product(int a_5, int b_6) {
    uint a_4_ = uint(a_5);
    uint b_5_ = uint(b_6);
    uint a0_6_ = (a_4_ & 65535u);
    uint a1_7_ = (a_4_ >> 16u);
    uint b0_8_ = (b_5_ & 65535u);
    uint b1_9_ = (b_5_ >> 16u);
    uint p00_10_ = (a0_6_ * b0_8_);
    uint p01_11_ = (a0_6_ * b1_9_);
    uint p10_12_ = (a1_7_ * b0_8_);
    uint middle_13_ = (((p00_10_ >> 16u) + (p01_11_ & 65535u)) + (p10_12_ & 65535u));
    S1_Wide p_2 = S1_Wide(((p00_10_ & 65535u) | (middle_13_ << 16u)), ((((a1_7_ * b1_9_) + (p01_11_ >> 16u)) + (p10_12_ >> 16u)) + (middle_13_ >> 16u)));
    return S1_Wide(p_2.low, ((p_2.high - ((a_5 < 0) ? uint(b_6) : 0u)) - ((b_6 < 0) ? uint(a_5) : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Wide a_6, S1_Wide b_7) {
    if ((a_6.high != b_7.high)) {
        return (int(a_6.high) < int(b_7.high));
    }
    return (a_6.low < b_7.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(int quotient(S1_Wide n_1, int area, int from, int to) {
    int low_2 = 0;
    int high_2 = 0;
    low_2 = from;
    high_2 = to;
    while(true) {
        int _e6 = low_2;
        int _e7 = high_2;
        if ((_e6 < _e7)) {
        } else {
            break;
        }
        {
            int _e9 = low_2;
            int _e10 = high_2;
            int _e11 = low_2;
            int m_1 = (_e9 + (((_e10 - _e11) + 1) / 2));
            S1_Wide _e18 = product(m_1, area);
            bool _e19 = op_less(n_1, _e18);
            if (_e19) {
                high_2 = (m_1 - 1);
            } else {
                low_2 = m_1;
            }
        }
    }
    int _e22 = low_2;
    return _e22;
}

)"),
NEMI_COMPUTE_GLSL(R"(Span heights(ivec3 a_7, ivec3 b_8, ivec3 c, int x0_2, int x1_2, int z0_2, int z1_2) {
    Span out_1 = Span(false, 2147483647, -2147483647);
    int k_11 = 0;
    int wa = 0;
    int wb = 0;
    int wc = 0;
    int area_1 = 0;
    ivec3 low_4 = min(a_7, min(b_8, c));
    ivec3 high_3 = max(a_7, max(b_8, c));
    if (((((high_3.x < x0_2) || (low_4.x > x1_2)) || (high_3.z < z0_2)) || (low_4.z > z1_2))) {
        return Span(false, 0, 0);
    }
    bool _e31 = inside(a_7, x0_2, x1_2, z0_2, z1_2);
    if (_e31) {
        Span _e32 = out_1;
        Span _e35 = with(_e32, a_7.y, a_7.y);
        out_1 = _e35;
    }
    bool _e36 = inside(b_8, x0_2, x1_2, z0_2, z1_2);
    if (_e36) {
        Span _e37 = out_1;
        Span _e40 = with(_e37, b_8.y, b_8.y);
        out_1 = _e40;
    }
    bool _e41 = inside(c, x0_2, x1_2, z0_2, z1_2);
    if (_e41) {
        Span _e42 = out_1;
        Span _e45 = with(_e42, c.y, c.y);
        out_1 = _e45;
    }
    Span _e46 = out_1;
    Span _e47 = edge(_e46, a_7, b_8, x0_2, x1_2, z0_2, z1_2);
    out_1 = _e47;
    Span _e48 = out_1;
    Span _e49 = edge(_e48, b_8, c, x0_2, x1_2, z0_2, z1_2);
    out_1 = _e49;
    Span _e50 = out_1;
    Span _e51 = edge(_e50, c, a_7, x0_2, x1_2, z0_2, z1_2);
    out_1 = _e51;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e164 = k_11;
            k_11 = (_e164 + 1);
        }
        loop_init_1 = false;
        int _e55 = k_11;
        if ((_e55 < 4)) {
        } else {
            break;
        }
        {
            int _e57 = k_11;
            int x_1 = (((_e57 - 2 * (_e57 / 2)) == 1) ? x1_2 : x0_2);
            int _e63 = k_11;
            int z_1 = ((_e63 >= 2) ? z1_2 : z0_2);
            wa = (((c.x - b_8.x) * (z_1 - b_8.z)) - ((c.z - b_8.z) * (x_1 - b_8.x)));
            wb = (((a_7.x - c.x) * (z_1 - c.z)) - ((a_7.z - c.z) * (x_1 - c.x)));
            wc = (((b_8.x - a_7.x) * (z_1 - a_7.z)) - ((b_8.z - a_7.z) * (x_1 - a_7.x)));
            int _e109 = wa;
            int _e110 = wb;
            int _e112 = wc;
            area_1 = ((_e109 + _e110) + _e112);
            int _e115 = area_1;
            if ((_e115 == 0)) {
                break;
            }
            int _e118 = area_1;
            if ((_e118 < 0)) {
                int _e121 = wa;
                wa = -(_e121);
                int _e123 = wb;
                wb = -(_e123);
                int _e125 = wc;
                wc = -(_e125);
                int _e127 = area_1;
                area_1 = -(_e127);
            }
            int _e129 = wa;
            int _e132 = wb;
            int _e136 = wc;
            if ((((_e129 < 0) || (_e132 < 0)) || (_e136 < 0))) {
                continue;
            }
            int _e140 = wa;
            S1_Wide _e142 = product(_e140, a_7.y);
            int _e143 = wb;
            S1_Wide _e145 = product(_e143, b_8.y);
            S1_Wide _e146 = op_add(_e142, _e145);
            int _e147 = wc;
            S1_Wide _e149 = product(_e147, c.y);
            S1_Wide _e150 = op_add(_e146, _e149);
            int _e151 = area_1;
            int _e154 = quotient(_e150, _e151, low_4.y, high_3.y);
            Span _e155 = out_1;
            int _e158 = area_1;
            S1_Wide _e159 = product(_e154, _e158);
            bool _e160 = op_less(_e159, _e150);
            Span _e162 = with(_e155, _e154, (_e160 ? (_e154 + 1) : _e154));
            out_1 = _e162;
        }
    }
    Span _e166 = out_1;
    return _e166;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uvec3 spans[33] = uvec3[33](uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u), uvec3(0u));
    uint n = 0u;
    bool over = false;
    int t = 0;
    uvec3 span = uvec3(0u);
    uint first = 0u;
    uint end = 0u;
    uint k = 0u;
    uint k_1 = 0u;
    int k_2 = 0;
    uvec3 span_1 = uvec3(0u);
    Params params = b_params;
    uvec4 info_11 = params.info;
    Place _e7 = place(info_11, params.window, id.x, 1u);
    if (!(_e7.inside)) {
        return;
    }
    Parts _e10 = parts(info_11);
    int size = params.person.z;
    int x0_3 = (_e7.x * size);
    int z0_3 = (_e7.z * size);
    int top = int(params.more.x);
    int t_end16_ = int(params.misc.x);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e260 = t;
            t = (_e260 + 1);
        }
        loop_init_2 = false;
        int _e97 = t;
        if ((_e97 < t_end16_)) {
        } else {
            break;
        }
        {
            int _e102 = t;
            ivec4 corners = b_shapes[(params.more.z + uint(_e102))];
            ivec4 _e110 = b_shapes[corners.x];
            ivec4 _e115 = b_shapes[corners.y];
            ivec4 _e120 = b_shapes[corners.z];
            Span _e124 = heights(_e110.xyz, _e115.xyz, _e120.xyz, x0_3, (x0_3 + size), z0_3, (z0_3 + size));
            if (((!(_e124.found) || (_e124.high < 0)) || (_e124.low > top))) {
                continue;
            }
            span = uvec3(uint(max(_e124.low, 0)), uint(min(_e124.high, top)), uint(corners.w));
            first = 0u;
            while(true) {
                uint _e147 = first;
                uint _e148 = n;
                if ((_e147 < _e148)) {
                } else {
                    break;
                }
                {
                    uint _e150 = first;
                    uint _e153 = spans[_e150].y;
                    uint _e155 = span.x;
                    if ((_e153 >= _e155)) {
                        break;
                    }
                    uint _e157 = first;
                    first = (_e157 + 1u);
                }
            }
            uint _e160 = first;
            end = _e160;
            while(true) {
                uint _e162 = end;
                uint _e163 = n;
                if ((_e162 < _e163)) {
                } else {
                    break;
                }
                {
                    uint _e165 = end;
                    uvec3 other = spans[_e165];
                    uint _e170 = span.y;
                    if ((other.x > _e170)) {
                        break;
                    }
                    uint _e174 = span.x;
                    span.x = min(_e174, other.x);
                    uint _e179 = span.y;
                    span.y = max(_e179, other.y);
                    uint _e183 = span.y;
                    if (((int(_e183) - int(other.y)) <= params.person.y)) {
                        uint _e193 = span.z;
                        span.z = max(_e193, other.z);
                    }
                    uint _e196 = end;
                    end = (_e196 + 1u);
                }
            }
            uint _e199 = end;
            uint _e200 = first;
            if ((_e199 == _e200)) {
                uint _e202 = n;
                k = _e202;
                while(true) {
                    uint _e204 = k;
                    uint _e205 = first;
                    if ((_e204 > _e205)) {
                    } else {
                        break;
                    }
                    {
                        uint _e207 = k;
                        uint _e209 = k;
                        uvec3 _e213 = spans[(_e209 - 1u)];
                        spans[_e207] = _e213;
                        uint _e214 = k;
                        k = (_e214 - 1u);
                    }
                }
                uint _e217 = n;
                n = (_e217 + 1u);
            } else {
                uint _e220 = end;
                uint _e221 = first;
                if ((_e220 > (_e221 + 1u))) {
                    uint _e225 = end;
                    k_1 = _e225;
                    while(true) {
                        uint _e227 = k_1;
                        uint _e228 = n;
                        if ((_e227 < _e228)) {
                        } else {
                            break;
                        }
                        {
                            uint _e230 = k_1;
                            uint _e231 = end;
                            uint _e232 = first;
                            uint _e238 = k_1;
                            uvec3 _e240 = spans[_e238];
                            spans[(_e230 - ((_e231 - _e232) - 1u))] = _e240;
                            uint _e241 = k_1;
                            k_1 = (_e241 + 1u);
                        }
                    }
                    uint _e244 = n;
                    uint _e245 = end;
                    uint _e246 = first;
                    n = (_e244 - ((_e245 - _e246) - 1u));
                }
            }
            uint _e251 = first;
            uvec3 _e253 = span;
            spans[_e251] = _e253;
            uint _e254 = n;
            if ((_e254 > info_11.z)) {
                over = true;
                n = info_11.z;
            }
        }
    }
    bool _e262 = over;
    if (_e262) {
        uint _e266 = atomicAdd(b_counter[0], 1u);
    }
    uint _e270 = n;
    b_field[_e7.column] = _e270;
    int k_end17_ = int(info_11.z);
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e318 = k_2;
            k_2 = (_e318 + 1);
        }
        loop_init_3 = false;
        int _e275 = k_2;
        if ((_e275 < k_end17_)) {
        } else {
            break;
        }
        {
            int _e282 = k_2;
            uint to_1 = (_e10.solid + (2u * ((_e7.column * info_11.z) + uint(_e282))));
            span_1 = uvec3(0u);
            int _e290 = k_2;
            uint _e292 = n;
            if ((uint(_e290) < _e292)) {
                int _e294 = k_2;
                uvec3 _e296 = spans[_e294];
                span_1 = _e296;
            }
            uint _e300 = span_1.x;
            uint _e302 = span_1.y;
            b_field[to_1] = (_e300 | (_e302 << 16u));
            uint _e311 = span_1.z;
            uint _e313 = span_1.z;
            b_field[(to_1 + 1u)] = (_e311 | (_e313 << 8u));
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Place {
    bool inside;
    int x;
    int z;
    uint column;
    uint sub;
};
struct Parts {
    uint solid;
    uint count;
    uint floors;
    uint ground;
    uint beside;
    uint left;
    uint far;
    uint region;
    uint sides;
    uint all_;
};
struct Params {
    uvec4 info;
    ivec4 person;
    uvec4 window;
    uvec4 misc;
    uvec4 more;
};
layout(std430, binding = 0) buffer Block0 { uint b_field[]; };

)"),
NEMI_COMPUTE_GLSL(R"(int side_x(int d_5) {
    return ((d_5 == 0) ? -1 : ((d_5 == 2) ? 1 : 0));
}

)"),
NEMI_COMPUTE_GLSL(R"(int side_z(int d_6) {
    return ((d_6 == 3) ? -1 : ((d_6 == 1) ? 1 : 0));
}

)"),
NEMI_COMPUTE_GLSL(R"(int roof_of_buf0_(uint solid, uint first_1, uint k_12, uint n_2) {
    if ((k_12 < n_2)) {
        uint _e11 = b_field[(solid + (2u * (first_1 + k_12)))];
        return int((_e11 & 65535u));
    }
    return 65535;
}

)"),
NEMI_COMPUTE_GLSL(R"(int floor_of_buf1_(uint solid_1, uint first_2, uint k_13) {
    uint _e9 = b_field[(solid_1 + (2u * (first_2 + k_13)))];
    return int((_e9 >> 16u));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint kinds[32] = uint[32](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    int k_3 = 0;
    uint kind = 0u;
    bool walked = false;
    int below = 0;
    int k_4 = 0;
    int k_5 = 0;
    bool local = false;
    int deepest = 0;
    int low = 0;
    int high = 0;
    int d = 0;
    int j = 0;
    int k_6 = 0;
    Params params = b_params;
    uvec4 info_11 = params.info;
    Place _e7 = place(info_11, params.window, id_1.x, 1u);
    if (!(_e7.inside)) {
        return;
    }
    Parts _e10 = parts(info_11);
    int height_2 = params.person.x;
    int step_1 = params.person.y;
    uint column = (_e7.column * info_11.z);
    uint n_7 = b_field[_e7.column];
    int k_end19_ = int(n_7);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e78 = k_3;
            k_3 = (_e78 + 1);
        }
        loop_init_2 = false;
        int _e59 = k_3;
        if ((_e59 < k_end19_)) {
        } else {
            break;
        }
        {
            int _e61 = k_3;
            int _e66 = k_3;
            uint _e74 = b_field[((_e10.solid + (2u * (column + uint(_e66)))) + 1u)];
            kinds[_e61] = (_e74 & 255u);
        }
    }
    if (((params.misc.w & 1u) != 0u)) {
        int k_end20_ = int(n_7);
        bool loop_init_3 = true;
        while(true) {
            if (!loop_init_3) {
                int _e121 = k_4;
                k_4 = (_e121 + 1);
            }
            loop_init_3 = false;
            int _e95 = k_4;
            if ((_e95 < k_end20_)) {
            } else {
                break;
            }
            {
                int _e97 = k_4;
                uint _e99 = kinds[_e97];
                bool walk = (_e99 != 0u);
                int _e103 = k_4;
                int _e105 = floor_of_buf1_(_e10.solid, column, uint(_e103));
                bool _e107 = walked;
                int _e109 = below;
                if (((!(walk) && _e107) && (abs((_e105 - _e109)) <= step_1))) {
                    int _e114 = k_4;
                    uint _e116 = kind;
                    kinds[_e114] = _e116;
                }
                walked = walk;
                int _e117 = k_4;
                uint _e119 = kinds[_e117];
                kind = _e119;
                below = _e105;
            }
        }
    }
    int k_end21_ = int(n_7);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e268 = k_5;
            k_5 = (_e268 + 1);
        }
        loop_init_4 = false;
        int _e126 = k_5;
        if ((_e126 < k_end21_)) {
        } else {
            break;
        }
        {
            int _e129 = k_5;
            int _e131 = floor_of_buf1_(_e10.solid, column, uint(_e129));
            int _e133 = k_5;
            int _e137 = roof_of_buf0_(_e10.solid, column, (uint(_e133) + 1u), n_7);
            if (((params.misc.w & 2u) != 0u)) {
                int _e146 = k_5;
                uint _e148 = kinds[_e146];
                local = (_e148 != 0u);
            } else {
                local = false;
            }
            bool _e152 = local;
            if (_e152) {
                deepest = 65535;
                low = _e131;
                high = _e131;
                d = 0;
                bool loop_init_5 = true;
                while(true) {
                    if (!loop_init_5) {
                        int _e242 = d;
                        d = (_e242 + 1);
                    }
                    loop_init_5 = false;
                    int _e160 = d;
                    if ((_e160 < 4)) {
                    } else {
                        break;
                    }
                    {
                        int _e163 = d;
                        int _e164 = side_x(_e163);
                        int nx = (_e7.x + _e164);
                        int _e167 = d;
                        int _e168 = side_z(_e167);
                        int nz = (_e7.z + _e168);
                        if (((((nx < 0) || (nz < 0)) || (nx >= int(info_11.x))) || (nz >= int(info_11.y)))) {
                            int _e183 = deepest;
                            deepest = min(_e183, (-(step_1) - _e131));
                            continue;
                        }
                        uint other = ((uint(nz) * info_11.x) + uint(nx));
                        uint first_5 = (other * info_11.z);
                        uint count_1 = b_field[other];
                        int _e199 = roof_of_buf0_(_e10.solid, first_5, 0u, count_1);
                        if (((min(_e137, _e199) - max(_e131, -(step_1))) > height_2)) {
                            int _e205 = deepest;
                            deepest = min(_e205, (-(step_1) - _e131));
                        }
                        int j_end23_ = int(count_1);
                        j = 0;
                        bool loop_init_6 = true;
                        while(true) {
                            if (!loop_init_6) {
                                int _e239 = j;
                                j = (_e239 + 1);
                            }
                            loop_init_6 = false;
                            int _e212 = j;
                            if ((_e212 < j_end23_)) {
                            } else {
                                break;
                            }
                            {
                                int _e215 = j;
                                int _e217 = floor_of_buf1_(_e10.solid, first_5, uint(_e215));
                                int _e219 = j;
                                int _e223 = roof_of_buf0_(_e10.solid, first_5, (uint(_e219) + 1u), count_1);
                                if (((min(_e137, _e223) - max(_e131, _e217)) > height_2)) {
                                    int _e228 = deepest;
                                    deepest = min(_e228, (_e217 - _e131));
                                    if ((abs((_e217 - _e131)) <= step_1)) {
                                        int _e234 = low;
                                        low = min(_e234, _e217);
                                        int _e236 = high;
                                        high = max(_e236, _e217);
                                    }
                                }
                            }
                        }
                    }
                }
                int _e244 = deepest;
                int _e247 = high;
                int _e248 = low;
                if (((_e244 < -(step_1)) || ((_e247 - _e248) > step_1))) {
                    int _e252 = k_5;
                    kinds[_e252] = 0u;
                }
            }
            if ((((params.misc.w & 4u) != 0u) && ((_e137 - _e131) < height_2))) {
                int _e264 = k_5;
                kinds[_e264] = 0u;
            }
        }
    }
    int k_end24_ = int(n_7);
    bool loop_init_7 = true;
    while(true) {
        if (!loop_init_7) {
            int _e298 = k_6;
            k_6 = (_e298 + 1);
        }
        loop_init_7 = false;
        int _e273 = k_6;
        if ((_e273 < k_end24_)) {
        } else {
            break;
        }
        {
            int _e277 = k_6;
            uint to_1 = ((_e10.solid + (2u * (column + uint(_e277)))) + 1u);
            uint _e288 = b_field[to_1];
            int _e291 = k_6;
            uint _e293 = kinds[_e291];
            b_field[to_1] = ((_e288 & 255u) | (_e293 << 8u));
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Place {
    bool inside;
    int x;
    int z;
    uint column;
    uint sub;
};
struct Parts {
    uint solid;
    uint count;
    uint floors;
    uint ground;
    uint beside;
    uint left;
    uint far;
    uint region;
    uint sides;
    uint all_;
};
struct Params {
    uvec4 info;
    ivec4 person;
    uvec4 window;
    uvec4 misc;
    uvec4 more;
};
layout(std430, binding = 0) readonly buffer Block0 { ivec4 b_shapes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(int roof_of_buf0_res(uint solid_2, uint first_3, uint k_14, uint n_3) {
    if ((k_14 < n_3)) {
        uint _e11 = b_field[(solid_2 + (2u * (first_3 + k_14)))];
        return int((_e11 & 65535u));
    }
    return 65535;
}

)"),
NEMI_COMPUTE_GLSL(R"(int floor_of_buf1_res(uint solid_3, uint first_4, uint k_15) {
    uint _e9 = b_field[(solid_3 + (2u * (first_4 + k_15)))];
    return int((_e9 >> 16u));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    uint m = 0u;
    int k_7 = 0;
    uint kind_1 = 0u;
    int b = 0;
    int k_8 = 0;
    Params params = b_params;
    uvec4 info_11 = params.info;
    Place _e7 = place(info_11, params.window, id_2.x, 1u);
    if (!(_e7.inside)) {
        return;
    }
    Parts _e10 = parts(info_11);
    int size = params.person.z;
    uint column = (_e7.column * info_11.z);
    uint n_7 = b_field[_e7.column];
    int x_2 = ((_e7.x * size) + (size / 2));
    int z_2 = ((_e7.z * size) + (size / 2));
    int k_end25_ = int(n_7);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e141 = k_7;
            k_7 = (_e141 + 1);
        }
        loop_init_2 = false;
        int _e35 = k_7;
        if ((_e35 < k_end25_)) {
        } else {
            break;
        }
        {
            int _e40 = k_7;
            uint _e48 = b_field[((_e10.solid + (2u * (column + uint(_e40)))) + 1u)];
            kind_1 = (_e48 >> 8u);
            uint _e52 = kind_1;
            if ((_e52 == 0u)) {
                continue;
            }
            int _e56 = k_7;
            int _e58 = floor_of_buf1_res(_e10.solid, column, uint(_e56));
            int _e60 = k_7;
            int _e64 = roof_of_buf0_res(_e10.solid, column, (uint(_e60) + 1u), n_7);
            int room = (_e64 - _e58);
            int b_end26_ = int(params.misc.y);
            b = 0;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e115 = b;
                    b = (_e115 + 1);
                }
                loop_init_3 = false;
                int _e71 = b;
                if ((_e71 < b_end26_)) {
                } else {
                    break;
                }
                {
                    int _e77 = b;
                    ivec4 low_5 = b_shapes[(params.more.w + (2u * uint(_e77)))];
                    int _e87 = b;
                    ivec4 high_4 = b_shapes[((params.more.w + (2u * uint(_e87))) + 1u)];
                    if (((((((x_2 >= low_5.x) && (x_2 <= high_4.x)) && (z_2 >= low_5.z)) && (z_2 <= high_4.z)) && (_e58 >= low_5.y)) && (_e58 <= high_4.y))) {
                        kind_1 = uint(low_5.w);
                    }
                }
            }
            uint _e120 = m;
            b_field[((_e10.floors + column) + _e120)] = (uint(_e58) | (min(uint(room), 65535u) << 16u));
            uint _e133 = m;
            uint _e136 = kind_1;
            b_field[((_e10.ground + column) + _e133)] = _e136;
            uint _e137 = m;
            m = (_e137 + 1u);
        }
    }
    uint _e148 = m;
    b_field[(_e10.count + _e7.column)] = _e148;
    int k_end27_ = int(info_11.z);
    uint _e151 = m;
    k_8 = int(_e151);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e173 = k_8;
            k_8 = (_e173 + 1);
        }
        loop_init_4 = false;
        int _e154 = k_8;
        if ((_e154 < k_end27_)) {
        } else {
            break;
        }
        {
            int _e159 = k_8;
            b_field[((_e10.floors + column) + uint(_e159))] = 0u;
            int _e167 = k_8;
            b_field[((_e10.ground + column) + uint(_e167))] = 0u;
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint none() {
    return 4294967295u;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    int k_9 = 0;
    uint beside = 0u;
    int d_1 = 0;
    int j_1 = 0;
    Params params = b_params;
    uvec4 info_11 = params.info;
    Place _e7 = place(info_11, params.window, id_3.x, 1u);
    if (!(_e7.inside)) {
        return;
    }
    Parts _e10 = parts(info_11);
    uint column = (_e7.column * info_11.z);
    uint n_7 = b_field[(_e10.count + _e7.column)];
    int k_end28_ = int(info_11.z);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e150 = k_9;
            k_9 = (_e150 + 1);
        }
        loop_init_2 = false;
        int _e24 = k_9;
        if ((_e24 < k_end28_)) {
        } else {
            break;
        }
        {
            uint _e26 = none();
            beside = _e26;
            int _e28 = k_9;
            if ((uint(_e28) < n_7)) {
                int _e34 = k_9;
                uint me = b_field[((_e10.floors + column) + uint(_e34))];
                int y = int((me & 65535u));
                int roof = (y + int((me >> 16u)));
                d_1 = 0;
                bool loop_init_3 = true;
                while(true) {
                    if (!loop_init_3) {
                        int _e139 = d_1;
                        d_1 = (_e139 + 1);
                    }
                    loop_init_3 = false;
                    int _e49 = d_1;
                    if ((_e49 < 4)) {
                    } else {
                        break;
                    }
                    {
                        int _e52 = d_1;
                        int _e53 = side_x(_e52);
                        int nx = (_e7.x + _e53);
                        int _e56 = d_1;
                        int _e57 = side_z(_e56);
                        int nz = (_e7.z + _e57);
                        if (((((nx < 0) || (nz < 0)) || (nx >= int(info_11.x))) || (nz >= int(info_11.y)))) {
                            continue;
                        }
                        uint other = ((uint(nz) * info_11.x) + uint(nx));
                        uint _e81 = b_field[(_e10.count + other)];
                        int j_end30_ = int(_e81);
                        j_1 = 0;
                        bool loop_init_4 = true;
                        while(true) {
                            if (!loop_init_4) {
                                int _e136 = j_1;
                                j_1 = (_e136 + 1);
                            }
                            loop_init_4 = false;
                            int _e85 = j_1;
                            if ((_e85 < j_end30_)) {
                            } else {
                                break;
                            }
                            {
                                int _e92 = j_1;
                                uint there = b_field[((_e10.floors + (other * info_11.z)) + uint(_e92))];
                                int ny = int((there & 65535u));
                                if ((((min(roof, (ny + int((there >> 16u)))) - max(y, ny)) >= params.person.x) && (abs((ny - y)) <= params.person.y))) {
                                    uint _e116 = beside;
                                    int _e119 = d_1;
                                    int _e126 = j_1;
                                    int _e129 = d_1;
                                    beside = ((_e116 & ~((255u << uint((8u * uint(_e119)))))) | (uint(_e126) << uint((8u * uint(_e129)))));
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            int _e144 = k_9;
            uint _e148 = beside;
            b_field[((_e10.beside + column) + uint(_e144))] = _e148;
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint next_floor_buf0_(uvec4 info_2, uint beside_1, uint s_1, int d_7) {
    uint _e7 = b_field[(beside_1 + s_1)];
    uint k_16 = ((_e7 >> uint((8u * uint(d_7)))) & 255u);
    if ((k_16 == 255u)) {
        uint _e17 = none();
        return _e17;
    }
    uint c_2 = (s_1 / info_2.z);
    uint _e20 = info_2.x;
    int _e23 = side_x(d_7);
    int x_2 = (int((c_2 - _e20 * (c_2 / _e20))) + _e23);
    int _e28 = side_z(d_7);
    int z_2 = (int((c_2 / info_2.x)) + _e28);
    return ((((uint(z_2) * info_2.x) + uint(x_2)) * info_2.z) + k_16);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    uint far = 0u;
    int count = 0;
    int d_2 = 0;
    Params params = b_params;
    uvec4 info_11 = params.info;
    Place _e7 = place(info_11, params.window, id_4.x, info_11.z);
    if (!(_e7.inside)) {
        return;
    }
    Parts _e10 = parts(info_11);
    uint s_10 = ((_e7.column * info_11.z) + _e7.sub);
    uint _e24 = b_field[(_e10.count + _e7.column)];
    if ((_e7.sub < _e24)) {
        uint _e30 = b_field[(_e10.ground + s_10)];
        if ((_e30 != 0u)) {
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e56 = d_2;
                    d_2 = (_e56 + 1);
                }
                loop_init_2 = false;
                int _e38 = d_2;
                if ((_e38 < 4)) {
                } else {
                    break;
                }
                {
                    int _e41 = d_2;
                    uint _e42 = next_floor_buf0_(info_11, _e10.beside, s_10, _e41);
                    uint _e43 = none();
                    if ((_e42 != _e43)) {
                        uint _e49 = b_field[(_e10.ground + _e42)];
                        if ((_e49 != 0u)) {
                            int _e52 = count;
                            count = (_e52 + 1);
                        }
                    }
                }
            }
            int _e58 = count;
            if ((_e58 == 4)) {
                far = info_11.w;
            }
        }
    }
    uint _e66 = far;
    b_field[(_e10.far + s_10)] = _e66;
    uint _e73 = far;
    b_field[((_e10.far + _e10.all_) + s_10)] = _e73;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint next_floor_buf0_res(uvec4 info_3, uint beside_2, uint s_2, int d_8) {
    uint _e7 = b_field[(beside_2 + s_2)];
    uint k_16 = ((_e7 >> uint((8u * uint(d_8)))) & 255u);
    if ((k_16 == 255u)) {
        uint _e17 = none();
        return _e17;
    }
    uint c_2 = (s_2 / info_3.z);
    uint _e20 = info_3.x;
    int _e23 = side_x(d_8);
    int x_2 = (int((c_2 - _e20 * (c_2 / _e20))) + _e23);
    int _e28 = side_z(d_8);
    int z_2 = (int((c_2 / info_3.x)) + _e28);
    return ((((uint(z_2) * info_3.x) + uint(x_2)) * info_3.z) + k_16);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_5 = gl_GlobalInvocationID;
    uint best = 0u;
    int d_3 = 0;
    Params params = b_params;
    uvec4 info_11 = params.info;
    Place _e7 = place(info_11, params.window, id_5.x, info_11.z);
    if (!(_e7.inside)) {
        return;
    }
    Parts _e10 = parts(info_11);
    uint s_10 = ((_e7.column * info_11.z) + _e7.sub);
    uint from_1 = (_e10.far + (params.misc.z * _e10.all_));
    uint to_1 = (_e10.far + ((1u - params.misc.z) * _e10.all_));
    uint _e33 = b_field[(from_1 + s_10)];
    best = _e33;
    uint _e41 = b_field[(_e10.count + _e7.column)];
    if ((_e7.sub < _e41)) {
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e83 = d_3;
                d_3 = (_e83 + 1);
            }
            loop_init_2 = false;
            int _e46 = d_3;
            if ((_e46 < 4)) {
            } else {
                break;
            }
            {
                int _e49 = d_3;
                uint _e50 = next_floor_buf0_res(info_11, _e10.beside, s_10, _e49);
                uint _e51 = none();
                if ((_e50 == _e51)) {
                    continue;
                }
                uint _e53 = best;
                uint _e58 = b_field[(from_1 + _e50)];
                best = min(_e53, min(info_11.w, (_e58 + 2u)));
                int _e64 = d_3;
                int _e66 = (_e64 + 1);
                uint _e69 = next_floor_buf0_res(info_11, _e10.beside, _e50, (_e66 - 4 * (_e66 / 4)));
                uint _e70 = none();
                if ((_e69 != _e70)) {
                    uint _e72 = best;
                    uint _e77 = b_field[(from_1 + _e69)];
                    best = min(_e72, min(info_11.w, (_e77 + 3u)));
                }
            }
        }
    }
    uint _e88 = best;
    b_field[(to_1 + s_10)] = _e88;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_6 = gl_GlobalInvocationID;
    Params params = b_params;
    uvec4 info_11 = params.info;
    Place _e7 = place(info_11, params.window, id_6.x, info_11.z);
    if (!(_e7.inside)) {
        return;
    }
    Parts _e10 = parts(info_11);
    uint s_10 = ((_e7.column * info_11.z) + _e7.sub);
    uint _e24 = b_field[(_e10.ground + s_10)];
    uint _e30 = b_field[(_e10.far + s_10)];
    b_field[(_e10.left + s_10)] = ((_e30 < info_11.w) ? 0u : _e24);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_7 = gl_GlobalInvocationID;
    uint region = 0u;
    Params params = b_params;
    uvec4 info_11 = params.info;
    Place _e7 = place(info_11, params.window, id_7.x, info_11.z);
    if (!(_e7.inside)) {
        return;
    }
    Parts _e10 = parts(info_11);
    uint s_10 = ((_e7.column * info_11.z) + _e7.sub);
    uint _e24 = b_field[(_e10.count + _e7.column)];
    if ((_e7.sub < _e24)) {
        uint _e30 = b_field[(_e10.left + s_10)];
        if ((_e30 != 0u)) {
            region = (s_10 + 1u);
        }
    }
    uint _e39 = region;
    b_field[(_e10.region + s_10)] = _e39;
    uint _e46 = region;
    b_field[((_e10.region + _e10.all_) + s_10)] = _e46;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_counter[]; };

)"),
NEMI_COMPUTE_GLSL(R"(bool same_tile(uvec4 info_4, uint tile, uint s_3, uint n_4) {
    bool local_3 = false;
    uint a_9 = (s_3 / info_4.z);
    uint b_9 = (n_4 / info_4.z);
    uint _e8 = info_4.x;
    uint _e11 = info_4.x;
    if ((((a_9 - _e8 * (a_9 / _e8)) / tile) == ((b_9 - _e11 * (b_9 / _e11)) / tile))) {
        local_3 = (((a_9 / info_4.x) / tile) == ((b_9 / info_4.x) / tile));
    } else {
        local_3 = false;
    }
    bool _e25 = local_3;
    return _e25;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint next_floor_buf0_res_res(uvec4 info_5, uint beside_3, uint s_4, int d_9) {
    uint _e7 = b_field[(beside_3 + s_4)];
    uint k_16 = ((_e7 >> uint((8u * uint(d_9)))) & 255u);
    if ((k_16 == 255u)) {
        uint _e17 = none();
        return _e17;
    }
    uint c_2 = (s_4 / info_5.z);
    uint _e20 = info_5.x;
    int _e23 = side_x(d_9);
    int x_2 = (int((c_2 - _e20 * (c_2 / _e20))) + _e23);
    int _e28 = side_z(d_9);
    int z_2 = (int((c_2 / info_5.x)) + _e28);
    return ((((uint(z_2) * info_5.x) + uint(x_2)) * info_5.z) + k_16);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint linked_buf1_(uvec4 info_6, uint tile_1, Parts part, uint s_5, int d_10) {
    bool local_4 = false;
    uint _e6 = next_floor_buf0_res_res(info_6, part.beside, s_5, d_10);
    uint _e7 = none();
    if ((_e6 == _e7)) {
        return _e6;
    }
    uint kind_2 = b_field[(part.left + s_5)];
    if ((kind_2 == 0u)) {
        uint _e16 = none();
        return _e16;
    }
    uint _e21 = b_field[(part.left + _e6)];
    if (!((_e21 != kind_2))) {
        bool _e26 = same_tile(info_6, tile_1, s_5, _e6);
        local_4 = !(_e26);
    } else {
        local_4 = true;
    }
    bool _e29 = local_4;
    if (_e29) {
        uint _e30 = none();
        return _e30;
    }
    uint _e31 = none();
    int _e34 = (d_10 + 2);
    uint _e37 = next_floor_buf0_res_res(info_6, part.beside, _e6, (_e34 - 4 * (_e34 / 4)));
    return ((_e37 == s_5) ? _e6 : _e31);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_8 = gl_GlobalInvocationID;
    uint region_1 = 0u;
    int d_4 = 0;
    Params params = b_params;
    uvec4 info_11 = params.info;
    Place _e7 = place(info_11, params.window, id_8.x, info_11.z);
    if (!(_e7.inside)) {
        return;
    }
    Parts _e10 = parts(info_11);
    uint s_10 = ((_e7.column * info_11.z) + _e7.sub);
    uint from_1 = (_e10.region + (params.misc.z * _e10.all_));
    uint to_1 = (_e10.region + ((1u - params.misc.z) * _e10.all_));
    uint old = b_field[(from_1 + s_10)];
    region_1 = old;
    if ((old != 0u)) {
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e56 = d_4;
                d_4 = (_e56 + 1);
            }
            loop_init_2 = false;
            int _e40 = d_4;
            if ((_e40 < 4)) {
            } else {
                break;
            }
            {
                int _e45 = d_4;
                uint _e46 = linked_buf1_(info_11, uint(params.person.w), _e10, s_10, _e45);
                uint _e47 = none();
                if ((_e46 != _e47)) {
                    uint _e49 = region_1;
                    uint _e53 = b_field[(from_1 + _e46)];
                    region_1 = min(_e49, _e53);
                }
            }
        }
    }
    uint _e61 = region_1;
    b_field[(to_1 + s_10)] = _e61;
    uint _e62 = region_1;
    if ((_e62 != old)) {
        uint _e67 = atomicAdd(b_counter[1], 1u);
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(uint next_floor_buf0_res_res_res(uvec4 info_7, uint beside_4, uint s_6, int d_11) {
    uint _e7 = b_field[(beside_4 + s_6)];
    uint k_16 = ((_e7 >> uint((8u * uint(d_11)))) & 255u);
    if ((k_16 == 255u)) {
        uint _e17 = none();
        return _e17;
    }
    uint c_2 = (s_6 / info_7.z);
    uint _e20 = info_7.x;
    int _e23 = side_x(d_11);
    int x_2 = (int((c_2 - _e20 * (c_2 / _e20))) + _e23);
    int _e28 = side_z(d_11);
    int z_2 = (int((c_2 / info_7.x)) + _e28);
    return ((((uint(z_2) * info_7.x) + uint(x_2)) * info_7.z) + k_16);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint highest_buf1_(uvec4 info_8, Parts part_1, uint n_5, int d_12, uint height_1) {
    uint _e5 = none();
    if ((n_5 == _e5)) {
        return height_1;
    }
    uint _e11 = b_field[(part_1.floors + n_5)];
    uint out_2 = max(height_1, (_e11 & 65535u));
    uint _e16 = next_floor_buf0_res_res_res(info_8, part_1.beside, n_5, d_12);
    uint _e17 = none();
    if ((_e16 == _e17)) {
        return out_2;
    }
    uint _e23 = b_field[(part_1.floors + _e16)];
    return max(out_2, (_e23 & 65535u));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint linked_buf2_(uvec4 info_9, uint tile_2, Parts part_2, uint s_7, int d_13) {
    bool local_5 = false;
    uint _e6 = next_floor_buf0_res_res_res(info_9, part_2.beside, s_7, d_13);
    uint _e7 = none();
    if ((_e6 == _e7)) {
        return _e6;
    }
    uint kind_2 = b_field[(part_2.left + s_7)];
    if ((kind_2 == 0u)) {
        uint _e16 = none();
        return _e16;
    }
    uint _e21 = b_field[(part_2.left + _e6)];
    if (!((_e21 != kind_2))) {
        bool _e26 = same_tile(info_9, tile_2, s_7, _e6);
        local_5 = !(_e26);
    } else {
        local_5 = true;
    }
    bool _e29 = local_5;
    if (_e29) {
        uint _e30 = none();
        return _e30;
    }
    uint _e31 = none();
    int _e34 = (d_13 + 2);
    uint _e37 = next_floor_buf0_res_res_res(info_9, part_2.beside, _e6, (_e34 - 4 * (_e34 / 4)));
    return ((_e37 == s_7) ? _e6 : _e31);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool outline_buf3_(uvec4 info_10, uint tile_3, Parts part_3, uint s_8, int d_14) {
    uint _e5 = linked_buf2_(info_10, tile_3, part_3, s_8, d_14);
    uint _e6 = none();
    if ((_e5 == _e6)) {
        return true;
    }
    uint _e13 = b_field[(part_3.region + _e5)];
    uint _e18 = b_field[(part_3.region + s_8)];
    return (_e13 != _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_9 = gl_GlobalInvocationID;
    uint next = 0u;
    uint corner = 0u;
    uint height = 0u;
    uint behind = 0u;
    bool is_outline = false;
    int turn = 0;
    uint cur = 0u;
    int step_ = 0;
    Params params = b_params;
    uvec4 info_11 = params.info;
    Place _e9 = place(info_11, params.window, id_9.x, (4u * info_11.z));
    if (!(_e9.inside)) {
        return;
    }
    Parts _e12 = parts(info_11);
    uint tile_4 = uint(params.person.w);
    uint k_17 = (_e9.sub / 4u);
    uint _e19 = _e9.sub;
    int d_15 = int((_e19 - 4u * (_e19 / 4u)));
    uint s_10 = ((_e9.column * info_11.z) + k_17);
    uint e_1 = ((s_10 * 4u) + uint(d_15));
    uint _e31 = none();
    next = _e31;
    uint _e44 = b_field[(_e12.count + _e9.column)];
    is_outline = (k_17 < _e44);
    bool _e47 = is_outline;
    if (_e47) {
        uint _e52 = b_field[(_e12.region + s_10)];
        is_outline = (_e52 != 0u);
    }
    bool _e55 = is_outline;
    if (_e55) {
        bool _e56 = outline_buf3_(info_11, tile_4, _e12, s_10, d_15);
        is_outline = _e56;
    }
    bool _e57 = is_outline;
    if (_e57) {
        int _e59 = (d_15 + 1);
        turn = (_e59 - 4 * (_e59 / 4));
        cur = s_10;
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e88 = step_;
                step_ = (_e88 + 1);
            }
            loop_init_2 = false;
            int _e67 = step_;
            if ((_e67 < 8)) {
            } else {
                break;
            }
            {
                uint _e69 = cur;
                int _e70 = turn;
                bool _e71 = outline_buf3_(info_11, tile_4, _e12, _e69, _e70);
                if (_e71) {
                    uint _e72 = cur;
                    int _e75 = turn;
                    next = ((_e72 * 4u) + uint(_e75));
                    break;
                }
                uint _e79 = cur;
                int _e80 = turn;
                uint _e81 = next_floor_buf0_res_res_res(info_11, _e12.beside, _e79, _e80);
                cur = _e81;
                int _e82 = turn;
                int _e84 = (_e82 + 3);
                turn = (_e84 - 4 * (_e84 / 4));
            }
        }
        uint x_3 = (uint(_e9.x) + (((d_15 == 1) || (d_15 == 2)) ? 1u : 0u));
        uint z_3 = (uint(_e9.z) + (((d_15 == 0) || (d_15 == 1)) ? 1u : 0u));
        corner = (x_3 | (z_3 << 16u));
        int _e116 = (d_15 + 1);
        int after = (_e116 - 4 * (_e116 / 4));
        uint _e120 = next_floor_buf0_res_res_res(info_11, _e12.beside, s_10, d_15);
        uint _e125 = b_field[(_e12.floors + s_10)];
        uint _e128 = highest_buf1_(info_11, _e12, _e120, after, (_e125 & 65535u));
        height = _e128;
        uint _e130 = next_floor_buf0_res_res_res(info_11, _e12.beside, s_10, after);
        uint _e131 = height;
        uint _e132 = highest_buf1_(info_11, _e12, _e130, d_15, _e131);
        height = _e132;
        uint _e133 = none();
        if ((_e120 != _e133)) {
            bool _e135 = same_tile(info_11, tile_4, s_10, _e120);
            if (_e135) {
                uint _e140 = b_field[(_e12.region + _e120)];
                behind = _e140;
            }
        }
    }
    uint all_ = (4u * _e12.all_);
    uint to_1 = (_e12.sides + e_1);
    uint _e146 = next;
    uint _e147 = next;
    uint _e148 = none();
    uint jump = ((_e147 == _e148) ? e_1 : _e146);
    uint _e151 = none();
    uint _e152 = next;
    uint _e153 = none();
    uint least = ((_e152 == _e153) ? _e151 : e_1);
    uint _e158 = next;
    b_field[to_1] = _e158;
    b_field[(to_1 + all_)] = jump;
    b_field[(to_1 + (2u * all_))] = least;
    b_field[(to_1 + (3u * all_))] = jump;
    b_field[(to_1 + (4u * all_))] = least;
    uint _e182 = corner;
    b_field[(to_1 + (5u * all_))] = _e182;
    uint _e188 = height;
    b_field[(to_1 + (6u * all_))] = _e188;
    uint _e194 = behind;
    b_field[(to_1 + (7u * all_))] = _e194;
    b_field[(to_1 + (8u * all_))] = 0u;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_10 = gl_GlobalInvocationID;
    Params params = b_params;
    uvec4 info_11 = params.info;
    Place _e9 = place(info_11, params.window, id_10.x, (4u * info_11.z));
    if (!(_e9.inside)) {
        return;
    }
    Parts _e12 = parts(info_11);
    uint all_ = (4u * _e12.all_);
    uint e_1 = (((_e9.column * info_11.z) * 4u) + _e9.sub);
    uint from_1 = ((_e12.sides + all_) + ((params.misc.z * 2u) * all_));
    uint to_1 = ((_e12.sides + all_) + (((1u - params.misc.z) * 2u) * all_));
    uint jump = b_field[(from_1 + e_1)];
    uint _e49 = b_field[(_e12.sides + e_1)];
    uint _e50 = none();
    if ((_e49 == _e50)) {
        b_field[(to_1 + e_1)] = jump;
        uint _e63 = b_field[((from_1 + all_) + e_1)];
        b_field[((to_1 + all_) + e_1)] = _e63;
        return;
    }
    uint _e72 = b_field[((from_1 + all_) + e_1)];
    uint _e77 = b_field[((from_1 + all_) + jump)];
    b_field[((to_1 + all_) + e_1)] = min(_e72, _e77);
    uint _e85 = b_field[(from_1 + jump)];
    b_field[(to_1 + e_1)] = _e85;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Place {
    bool inside;
    int x;
    int z;
    uint column;
    uint sub;
};
struct Parts {
    uint solid;
    uint count;
    uint floors;
    uint ground;
    uint beside;
    uint left;
    uint far;
    uint region;
    uint sides;
    uint all_;
};
struct S1_Wide {
    uint low;
    uint high;
};
struct Params {
    uvec4 info;
    ivec4 person;
    uvec4 window;
    uvec4 misc;
    uvec4 more;
};
layout(std430, binding = 0) buffer Block0 { uint b_field[]; };

)"),
NEMI_COMPUTE_GLSL(R"(ivec2 corner_of(uint v) {
    return ivec2(int((v & 65535u)), int((v >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide wide(int a_8) {
    return S1_Wide(uint(a_8), uint((a_8 >> 31u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_11 = gl_GlobalInvocationID;
    bool local_1 = false;
    bool any_ = false;
    uint lowest = 0u;
    uint highest_var = 0u;
    uint e = 0u;
    uint guard = 0u;
    uint begin = 0u;
    uint a = 0u;
    uint b_1 = 0u;
    bool added = false;
    S1_Wide best_1 = S1_Wide(0u, 0u);
    uint pick = 0u;
    uint q = 0u;
    S1_Wide far_1 = S1_Wide(0u, 0u);
    S1_Wide limit = S1_Wide(0u, 0u);
    bool local_2 = false;
    Params params = b_params;
    uvec4 info_11 = params.info;
    Place _e9 = place(info_11, params.window, id_11.x, (4u * info_11.z));
    if (!(_e9.inside)) {
        return;
    }
    Parts _e12 = parts(info_11);
    uint all_ = (4u * _e12.all_);
    uint start = (((_e9.column * info_11.z) * 4u) + _e9.sub);
    uint next_1 = _e12.sides;
    uint corners = (next_1 + (5u * all_));
    uint behind_1 = (next_1 + (7u * all_));
    uint kept = (next_1 + (8u * all_));
    uint _e36 = b_field[(next_1 + start)];
    uint _e37 = none();
    if (!((_e36 == _e37))) {
        uint _e48 = b_field[((next_1 + (2u * all_)) + start)];
        local_1 = (_e48 != start);
    } else {
        local_1 = true;
    }
    bool _e51 = local_1;
    if (_e51) {
        return;
    }
    lowest = start;
    highest_var = start;
    e = start;
    while(true) {
        uint _e59 = guard;
        uint _e62 = e;
        uint _e64 = guard;
        if (((_e59 == 0u) || ((_e62 != start) && (_e64 < all_)))) {
        } else {
            break;
        }
        {
            uint _e69 = e;
            uint n_7 = b_field[(next_1 + _e69)];
            uint _e74 = e;
            uint _e77 = b_field[(behind_1 + _e74)];
            uint _e81 = b_field[(behind_1 + n_7)];
            if ((_e77 != _e81)) {
                uint _e84 = e;
                b_field[(kept + _e84)] = 1u;
                any_ = true;
            }
            uint _e90 = e;
            uint _e93 = b_field[(corners + _e90)];
            ivec2 _e94 = corner_of(_e93);
            uint _e96 = lowest;
            uint _e99 = b_field[(corners + _e96)];
            ivec2 _e100 = corner_of(_e99);
            uint _e102 = highest_var;
            uint _e105 = b_field[(corners + _e102)];
            ivec2 _e106 = corner_of(_e105);
            if (((_e94.x < _e100.x) || ((_e94.x == _e100.x) && (_e94.y < _e100.y)))) {
                uint _e118 = e;
                lowest = _e118;
            }
            if (((_e94.x > _e106.x) || ((_e94.x == _e106.x) && (_e94.y > _e106.y)))) {
                uint _e130 = e;
                highest_var = _e130;
            }
            e = n_7;
            uint _e131 = guard;
            guard = (_e131 + 1u);
        }
    }
    bool _e134 = any_;
    if (!(_e134)) {
        uint _e137 = lowest;
        b_field[(kept + _e137)] = 1u;
        uint _e142 = highest_var;
        b_field[(kept + _e142)] = 1u;
    }
    begin = start;
    while(true) {
        uint _e148 = begin;
        uint _e151 = b_field[(kept + _e148)];
        if ((_e151 == 0u)) {
        } else {
            break;
        }
        {
            uint _e155 = begin;
            uint _e158 = b_field[(next_1 + _e155)];
            begin = _e158;
        }
    }
    int error = int((params.more.y * params.more.y));
    uint _e165 = begin;
    a = _e165;
    guard = 0u;
    while(true) {
        uint _e168 = guard;
        if ((_e168 < all_)) {
        } else {
            break;
        }
        {
            uint _e171 = a;
            uint first_5 = b_field[(next_1 + _e171)];
            b_1 = first_5;
            while(true) {
                uint _e177 = b_1;
                uint _e180 = b_field[(kept + _e177)];
                if ((_e180 == 0u)) {
                } else {
                    break;
                }
                {
                    uint _e184 = b_1;
                    uint _e187 = b_field[(next_1 + _e184)];
                    b_1 = _e187;
                }
            }
            added = false;
            uint _e193 = b_field[(behind_1 + first_5)];
            uint _e196 = b_1;
            if (((_e193 == 0u) && (first_5 != _e196))) {
                uint _e200 = a;
                uint _e203 = b_field[(corners + _e200)];
                ivec2 _e204 = corner_of(_e203);
                uint _e206 = b_1;
                uint _e209 = b_field[(corners + _e206)];
                ivec2 _e210 = corner_of(_e209);
                ivec2 line_1 = (_e210 - _e204);
                int long_ = ((line_1.x * line_1.x) + (line_1.y * line_1.y));
                S1_Wide _e220 = wide(-1);
                best_1 = _e220;
                uint _e222 = none();
                pick = _e222;
                q = first_5;
                while(true) {
                    uint _e225 = q;
                    uint _e226 = b_1;
                    if ((_e225 != _e226)) {
                    } else {
                        break;
                    }
                    {
                        uint _e229 = q;
                        uint _e232 = b_field[(corners + _e229)];
                        ivec2 _e233 = corner_of(_e232);
                        ivec2 v_2 = (_e233 - _e204);
                        S1_Wide _e236 = wide(0);
                        far_1 = _e236;
                        if ((long_ > 0)) {
                            int area_2 = (4 * ((line_1.x * v_2.y) - (line_1.y * v_2.x)));
                            S1_Wide _e249 = product(area_2, area_2);
                            far_1 = _e249;
                        } else {
                            S1_Wide _e256 = product((4 * v_2.x), (4 * v_2.x));
                            S1_Wide _e263 = product((4 * v_2.y), (4 * v_2.y));
                            S1_Wide _e264 = op_add(_e256, _e263);
                            far_1 = _e264;
                        }
                        S1_Wide _e265 = best_1;
                        S1_Wide _e266 = far_1;
                        bool _e267 = op_less(_e265, _e266);
                        if (_e267) {
                            S1_Wide _e268 = far_1;
                            best_1 = _e268;
                            uint _e269 = q;
                            pick = _e269;
                        }
                        uint _e271 = q;
                        uint _e274 = b_field[(next_1 + _e271)];
                        q = _e274;
                    }
                }
                S1_Wide _e275 = wide(error);
                limit = _e275;
                if ((long_ > 0)) {
                    S1_Wide _e279 = product(error, long_);
                    limit = _e279;
                }
                uint _e280 = pick;
                uint _e281 = none();
                if ((_e280 != _e281)) {
                    S1_Wide _e285 = limit;
                    S1_Wide _e286 = best_1;
                    bool _e287 = op_less(_e285, _e286);
                    local_2 = _e287;
                } else {
                    local_2 = false;
                }
                bool _e289 = local_2;
                if (_e289) {
                    uint _e291 = pick;
                    b_field[(kept + _e291)] = 1u;
                    added = true;
                }
            }
            bool _e296 = added;
            if (!(_e296)) {
                uint _e298 = b_1;
                a = _e298;
                uint _e299 = a;
                uint _e300 = begin;
                if ((_e299 == _e300)) {
                    break;
                }
            }
            uint _e302 = guard;
            guard = (_e302 + 1u);
        }
    }
    return;
}

)")};

inline Kernel solids() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17}), 3};
}

inline Kernel filterFloors() {
    return {joined(kMetal, {0, 1, 2, 5, 6, 7, 21, 22, 23, 24, 25}),
            joined(kGlsl, {0, 18, 4, 5, 6, 7, 19, 20, 21, 22, 23}), 1};
}

inline Kernel floors() {
    return {joined(kMetal, {0, 1, 2, 5, 6, 7, 23, 24, 26}),
            joined(kGlsl, {0, 24, 2, 4, 5, 6, 7, 25, 26, 27}), 2};
}

inline Kernel connect() {
    return {joined(kMetal, {0, 1, 2, 5, 6, 7, 27, 21, 22, 28}),
            joined(kGlsl, {0, 18, 4, 5, 6, 7, 19, 20, 28, 29}), 1};
}

inline Kernel erodeBegin() {
    return {joined(kMetal, {0, 1, 2, 5, 6, 7, 27, 21, 22, 29, 30}),
            joined(kGlsl, {0, 18, 4, 5, 6, 7, 19, 20, 28, 30, 31}), 1};
}

inline Kernel erode() {
    return {joined(kMetal, {0, 1, 2, 5, 6, 7, 27, 21, 22, 29, 31}),
            joined(kGlsl, {0, 18, 4, 5, 6, 7, 19, 20, 28, 32, 33}), 1};
}

inline Kernel erodeEnd() {
    return {joined(kMetal, {0, 1, 2, 5, 6, 7, 32}),
            joined(kGlsl, {0, 18, 4, 5, 6, 7, 34}), 1};
}

inline Kernel regionsBegin() {
    return {joined(kMetal, {0, 1, 2, 5, 6, 7, 33}),
            joined(kGlsl, {0, 18, 4, 5, 6, 7, 35}), 1};
}

inline Kernel regions() {
    return {joined(kMetal, {0, 1, 2, 5, 6, 7, 27, 21, 22, 34, 29, 35, 36}),
            joined(kGlsl, {0, 18, 36, 4, 5, 6, 7, 19, 20, 28, 37, 38, 39, 40}), 2};
}

inline Kernel sidesBegin() {
    return {joined(kMetal, {0, 1, 2, 5, 6, 7, 27, 21, 22, 34, 29, 37, 38, 39, 40}),
            joined(kGlsl, {0, 18, 4, 5, 6, 7, 19, 20, 28, 37, 41, 42, 43, 44, 45}), 1};
}

inline Kernel sidesJump() {
    return {joined(kMetal, {0, 1, 2, 5, 6, 7, 27, 41}),
            joined(kGlsl, {0, 18, 4, 5, 6, 7, 28, 46}), 1};
}

inline Kernel simplify() {
    return {joined(kMetal, {0, 1, 2, 4, 5, 6, 7, 27, 42, 43, 15, 16, 14, 17, 44}),
            joined(kGlsl, {0, 47, 4, 5, 6, 7, 12, 13, 14, 28, 48, 49, 50}), 1};
}

} // namespace nemi::compute::nav_layers
