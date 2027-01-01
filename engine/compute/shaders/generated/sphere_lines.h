// Made by tools/fledge/shaders.py from sphere_lines.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::sphere_lines {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S3_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct S6_Walk {
    uint cell;
    uint cost;
    uint entered;
    bool clear;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Number {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1__Parts {
    S1_Number q;
    S1_Number r;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 extra;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Wide op_add(S3_Wide a, S3_Wide b) {
    uint low = a.low + b.low;
    return S3_Wide{low, (a.high + b.high) + select(uint(0), uint(1), low < a.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Wide product_u32(uint a, uint b) {
    uint a0 = a & 65535u;
    uint a1 = a >> 16;
    uint b0 = b & 65535u;
    uint b1 = b >> 16;
    uint p00 = a0 * b0;
    uint p01 = a0 * b1;
    uint p10 = a1 * b0;
    uint middle = ((p00 >> 16) + (p01 & 65535u)) + (p10 & 65535u);
    return S3_Wide{(p00 & 65535u) | (middle << 16), (((a1 * b1) + (p01 >> 16)) + (p10 >> 16)) + (middle >> 16)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Wide square_between(uint a, uint b) {
    uint d = uint(abs(int(a) - int(b)));
    return product_u32(d, d);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool below(S3_Wide a, S3_Wide b) {
    return (a.high < b.high) || ((a.high == b.high) && (a.low < b.low));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint samples(uint4 a, uint4 b, uint4 info) {
    S3_Wide chord2 = op_add(op_add(square_between(a.x, b.x), square_between(a.y, b.y)), square_between(a.z, b.z));
    uint chord = uint(0);
    for (int k = 0, k_end1 = 19; k < k_end1; k++) {
        uint c = chord | (uint(262144) >> uint(k));
        if (!below(chord2, product_u32(c, c))) {
            chord = c;
        }
    }
    return (chord * info.w) / info.z + 1u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S6_Walk walk(uint cell) {
    return S6_Walk{cell, uint(0), uint(0), true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 between(uint4 a, uint4 b, uint k, uint n) {
    return int3(int3(a.xyz)) * int(n - k) + int3(int3(b.xyz)) * int(k);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool op_less(S1_Number a, S1_Number b) {
    if (a.high != b.high) {
        return int(a.high) < int(b.high);
    }
    return a.low < b.low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number _number(uint low, uint high) {
    return S1_Number{low, high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number whole(int n) {
    return _number(uint(n) << 16, uint(n >> 16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_sub(S1_Number a, S1_Number b) {
    return _number(a.low - b.low, (a.high - b.high) - select(uint(0), uint(1), a.low < b.low));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_neg(S1_Number a) {
    return op_sub(_number(uint(0), uint(0)), a);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number size(S1_Number a) {
    if (op_less(a, whole(0))) {
        return op_neg(a);
    }
    return a;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool same(S1_Number a, S1_Number b) {
    return (a.low == b.low) && (a.high == b.high);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number of(uint low, uint high) {
    return S1_Number{low, high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool _zero(S1_Number a) {
    return (a.low | a.high) == 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool _negative(S1_Number a) {
    return int(a.high) < 0;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool _below(S1_Number a, S1_Number b) {
    if (a.high != b.high) {
        return a.high < b.high;
    }
    return a.low < b.low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1__Parts _divide(S1_Number n, S1_Number d) {
    S1_Number q = _number(uint(0), uint(0));
    S1_Number r = _number(uint(0), uint(0));
    for (int i = 0, i_end2 = 64; i < i_end2; i++) {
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
    return S1__Parts{q, r};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number _size(S1_Number a) {
    if (_negative(a)) {
        return op_neg(a);
    }
    return a;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1__Parts _divide_signed(S1_Number a, S1_Number b) {
    S1__Parts p = _divide(_size(a), _size(b));
    S1_Number q = p.q;
    S1_Number r = p.r;
    if (_negative(a) != _negative(b)) {
        q = op_neg(q);
    }
    if (_negative(a)) {
        r = op_neg(r);
    }
    return S1__Parts{q, r};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number _up16(S1_Number a) {
    return _number(a.low << 16, (a.high << 16) | (a.low >> 16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number number_op_add(S1_Number a, S1_Number b) {
    uint low = a.low + b.low;
    return _number(low, (a.high + b.high) + select(uint(0), uint(1), low < a.low));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_div(S1_Number a, S1_Number b) {
    if (_zero(b)) {
        if (_negative(a)) {
            return _number(uint(0), uint(2147483648u));
        }
        return _number(uint(4294967295u), uint(2147483647));
    }
    S1__Parts first = _divide_signed(a, b);
    S1__Parts part = _divide_signed(_up16(first.r), b);
    return number_op_add(_up16(first.q), part.q);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three three(S1_Number x, S1_Number y, S1_Number z) {
    return S1_Three{x, y, z};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint2 signed_(int a) {
    return uint2(uint(a), select(uint(0), uint(4294967295u), a < 0));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number exact(int a) {
    return of(signed_(a).x, signed_(a).y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 result(S6_Walk w, uint goal) {
    return uint4(select(uint(0), uint(1), w.clear && (w.cell == goal)), w.cell, w.cost, w.entered);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number edge_buf0(const device uint2* warp, int k) {
    return of(warp[k].x, warp[k].y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int place_buf1(const device uint2* warp, int n, S1_Number x) {
    S1_Number at = x;
    if (op_less(at, edge_buf0(warp, 0))) {
        at = edge_buf0(warp, 0);
    }
    if (!op_less(at, edge_buf0(warp, n))) {
        at = edge_buf0(warp, n);
    }
    int low = 0;
    int high = n;
    while (high - low > 1) {
        int middle = (low + high) / 2;
        if (op_less(at, edge_buf0(warp, middle))) {
            high = middle;
        } else {
            low = middle;
        }
    }
    return low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint cell_of_buf2(const device uint2* warp, int n, S1_Three d) {
    S1_Number ax = size(d.x);
    S1_Number ay = size(d.y);
    S1_Number az = size(d.z);
    S1_Number zero = whole(0);
    if ((((((!op_less(zero, ax)) && (!op_less(zero, ay))) && (!op_less(zero, az))) && same(ax, zero)) && same(ay, zero)) && same(az, zero)) {
        return uint(n / 2 * n + n / 2);
    }
    int face = 0;
    S1_Number depth = ax;
    S1_Number u = d.z;
    S1_Number v = op_neg(d.y);
    if ((!op_less(ax, ay)) && (!op_less(ax, az))) {
        if (op_less(d.x, zero)) {
            face = 1;
        } else {
            u = op_neg(d.z);
        }
    } else if (!op_less(ay, az)) {
        depth = ay;
        u = d.x;
        v = d.z;
        face = 2;
        if (op_less(d.y, zero)) {
            face = 3;
            v = op_neg(d.z);
        }
    } else {
        depth = az;
        u = d.x;
        face = 4;
        if (op_less(d.z, zero)) {
            face = 5;
            u = op_neg(d.x);
        }
    }
    int x = place_buf1(warp, n, op_div(u, depth));
    int y = place_buf1(warp, n, op_div(v, depth));
    return uint(face * n * n + y * n + x);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S6_Walk enter_buf3(const device uint* steps, S6_Walk w, uint cell) {
    if (cell == w.cell) {
        return w;
    }
    uint k = steps[w.cell];
    while (k < steps[w.cell + 1u]) {
        if (steps[k] == cell) {
            return S6_Walk{cell, w.cost + steps[k + 1u], w.entered + 1u, true};
        }
        k = k + 2u;
    }
    return S6_Walk{w.cell, w.cost, w.entered, false};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* centres [[buffer(0)]], const device uint4* lines [[buffer(1)]], const device uint* steps [[buffer(2)]], const device uint2* warp [[buffer(3)]], device uint4* results [[buffer(4)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint4 line = lines[i];
    uint4 a = centres[line.x];
    uint4 b = centres[line.y];
    uint n = samples(a, b, params.info);
    if (n > params.extra.x) {
        results[i] = uint4(uint(0), line.x, uint(0), uint(0));
        return;
    }
    S6_Walk w = walk(line.x);
    uint k = uint(1);
    while (w.clear && (k <= n)) {
        int3 p = between(a, b, k, n);
        w = enter_buf3(steps, w, cell_of_buf2(warp, int(params.info.y), three(exact(p.x), exact(p.y), exact(p.z))));
        k = k + 1u;
    }
    results[i] = result(w, line.y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool op_less(S3_Wide a, S3_Wide b) {
    if (a.high != b.high) {
        return int(a.high) < int(b.high);
    }
    return a.low < b.low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Wide wide(int a) {
    return S3_Wide{uint(a), uint(a >> 31)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool large(S3_Wide a) {
    S3_Wide most = S3_Wide{uint(16777216), uint(0)};
    return (!op_less(a, most)) || (!op_less(wide(-16777216), a));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Wide halved(S3_Wide a) {
    return S3_Wide{(a.low >> 1) | (a.high << 31), uint(int(a.high) >> 1)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Wide product(int a, int b) {
    S3_Wide p = product_u32(uint(a), uint(b));
    return S3_Wide{p.low, (p.high - select(uint(0), uint(b), a < 0)) - select(uint(0), uint(a), b < 0)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Wide along(uint4 a, int3 d) {
    return op_add(op_add(product(int(a.x), d.x), product(int(a.y), d.y)), product(int(a.z), d.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int most_steps(uint cells_var) {
    uint r = uint(sqrt(float(cells_var)));
    for (int k = 0, k_end2 = 2; k < k_end2; k++) {
        if ((r * r) > cells_var) {
            r = r - 1u;
        }
    }
    for (int k = 0, k_end3 = 2; k < k_end3; k++) {
        if (((r + 1u) * (r + 1u)) <= cells_var) {
            r = r + 1u;
        }
    }
    return int(r / 2u + 16u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint cell_of_buf0(const device uint4* centres, const device uint4* faces, const device uint* first, const device uint* neighbours, uint count, uint4 low, uint4 high) {
    S3_Wide x = S3_Wide{low.x, low.y};
    S3_Wide y = S3_Wide{low.z, low.w};
    S3_Wide z = S3_Wide{high.x, high.y};
    for (int k = 0, k_end4 = 64; k < k_end4; k++) {
        if ((large(x) || large(y)) || large(z)) {
            x = halved(x);
            y = halved(y);
            z = halved(z);
        }
    }
    int3 d = int3(int(x.low), int(y.low), int(z.low));
    int face = 0;
    S3_Wide best = along(faces[0], d);
    for (int f = 1, f_end5 = 20; f < f_end5; f++) {
        S3_Wide s = along(faces[f], d);
        if (op_less(best, s)) {
            best = s;
            face = f;
        }
    }
    uint last = count - 1u;
    uint cell = min(faces[face].w, last);
    S3_Wide near = along(centres[cell], d);
    bool moving = true;
    for (int step_ = 0, step__end6 = most_steps(count); step_ < step__end6; step_++) {
        if (!moving) {
            break;
        }
        uint next = cell;
        S3_Wide nearer = near;
        uint start = first[cell];
        uint end = min(first[cell + 1u], start + 6u);
        for (int t = 0, t_end7 = 6; t < t_end7; t++) {
            uint j = start + uint(t);
            if (j >= end) {
                continue;
            }
            uint other = neighbours[j];
            if (other > last) {
                continue;
            }
            S3_Wide s = along(centres[other], d);
            if (op_less(nearer, s) || ((!op_less(s, nearer)) && (other < next))) {
                next = other;
                nearer = s;
            }
        }
        moving = next != cell;
        cell = next;
        near = nearer;
    }
    return cell;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S6_Walk enter_buf1(const device uint* steps, S6_Walk w, uint cell) {
    if (cell == w.cell) {
        return w;
    }
    uint k = steps[w.cell];
    while (k < steps[w.cell + 1u]) {
        if (steps[k] == cell) {
            return S6_Walk{cell, w.cost + steps[k + 1u], w.entered + 1u, true};
        }
        k = k + 2u;
    }
    return S6_Walk{w.cell, w.cost, w.entered, false};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* centres [[buffer(0)]], const device uint4* lines [[buffer(1)]], const device uint* steps [[buffer(2)]], const device uint4* faces [[buffer(3)]], const device uint* first [[buffer(4)]], const device uint* neighbours [[buffer(5)]], device uint4* results [[buffer(6)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint4 line = lines[i];
    uint4 a = centres[line.x];
    uint4 b = centres[line.y];
    uint n = samples(a, b, params.info);
    if (n > params.extra.x) {
        results[i] = uint4(uint(0), line.x, uint(0), uint(0));
        return;
    }
    S6_Walk w = walk(line.x);
    uint k = uint(1);
    while (w.clear && (k <= n)) {
        int3 p = between(a, b, k, n);
        w = enter_buf1(steps, w, cell_of_buf0(centres, faces, first, neighbours, params.info.y, uint4(signed_(p.x), signed_(p.y)), uint4(signed_(p.z), signed_(p.z))));
        k = k + 1u;
    }
    results[i] = result(w, line.y);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S3_Wide {
    uint low;
    uint high;
};
struct S6_Walk {
    uint cell;
    uint cost;
    uint entered;
    bool clear;
};
struct S1_Number {
    uint low;
    uint high;
};
struct S1_Parts {
    S1_Number q;
    S1_Number r;
};
struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};
struct Params {
    uvec4 info;
    uvec4 extra;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec4 b_centres[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec4 b_lines[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_steps[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { uvec2 b_warp[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { uvec4 b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide op_add(S3_Wide a, S3_Wide b) {
    uint low_6 = (a.low + b.low);
    return S3_Wide(low_6, ((a.high + b.high) + ((low_6 < a.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide product_u32_(uint a_1, uint b_1) {
    uint a0_ = (a_1 & 65535u);
    uint a1_ = (a_1 >> 16u);
    uint b0_ = (b_1 & 65535u);
    uint b1_ = (b_1 >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S3_Wide(((p00_ & 65535u) | (middle << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide square_between(uint a_2, uint b_2) {
    uint d_4 = uint(abs((int(a_2) - int(b_2))));
    S3_Wide _e7 = product_u32_(d_4, d_4);
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint samples(uvec4 a_3, uvec4 b_3, uvec4 info) {
    uint chord = 0u;
    int k_2 = 0;
    S3_Wide _e5 = square_between(a_3.x, b_3.x);
    S3_Wide _e8 = square_between(a_3.y, b_3.y);
    S3_Wide _e9 = op_add(_e5, _e8);
    S3_Wide _e12 = square_between(a_3.z, b_3.z);
    S3_Wide _e13 = op_add(_e9, _e12);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e42 = k_2;
            k_2 = (_e42 + 1);
        }
        loop_init = false;
        int _e19 = k_2;
        if ((_e19 < 19)) {
        } else {
            break;
        }
        {
            uint _e21 = chord;
            int _e23 = k_2;
            uint c = (_e21 | (262144u >> uint(uint(_e23))));
            S3_Wide _e28 = product_u32_(c, c);
            if (!(((_e13.high < _e28.high) || ((_e13.high == _e28.high) && (_e13.low < _e28.low))))) {
                chord = c;
            }
        }
    }
    uint _e44 = chord;
    return (((_e44 * info.w) / info.z) + 1u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S6_Walk walk(uint cell) {
    return S6_Walk(cell, 0u, 0u, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 between(uvec4 a_4, uvec4 b_4, uint k_3, uint n) {
    return ((ivec3(ivec3(a_4.xyz)) * int((n - k_3))) + (ivec3(ivec3(b_4.xyz)) * int(k_3)));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Number a_5, S1_Number b_5) {
    if ((a_5.high != b_5.high)) {
        return (int(a_5.high) < int(b_5.high));
    }
    return (a_5.low < b_5.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _number(uint low, uint high) {
    return S1_Number(low, high);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number whole(int n_1) {
    S1_Number _e7 = _number((uint(n_1) << 16u), uint((n_1 >> 16u)));
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_sub(S1_Number a_6, S1_Number b_6) {
    S1_Number _e15 = _number((a_6.low - b_6.low), ((a_6.high - b_6.high) - ((a_6.low < b_6.low) ? 1u : 0u)));
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_neg(S1_Number a_7) {
    S1_Number _e3 = _number(0u, 0u);
    S1_Number _e4 = op_sub(_e3, a_7);
    return _e4;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number size(S1_Number a_8) {
    S1_Number _e2 = whole(0);
    bool _e3 = op_less(a_8, _e2);
    if (_e3) {
        S1_Number _e4 = op_neg(a_8);
        return _e4;
    }
    return a_8;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool same(S1_Number a_9, S1_Number b_7) {
    return ((a_9.low == b_7.low) && (a_9.high == b_7.high));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number of(uint low_1, uint high_1) {
    return S1_Number(low_1, high_1);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _negative(S1_Number a_10) {
    return (int(a_10.high) < 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _below(S1_Number a_11, S1_Number b_8) {
    if ((a_11.high != b_8.high)) {
        return (a_11.high < b_8.high);
    }
    return (a_11.low < b_8.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Parts _divide(S1_Number n_2, S1_Number d) {
    S1_Number q = S1_Number(0u, 0u);
    S1_Number r = S1_Number(0u, 0u);
    int i = 0;
    uint bit = 0u;
    S1_Number _e4 = _number(0u, 0u);
    q = _e4;
    S1_Number _e8 = _number(0u, 0u);
    r = _e8;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e82 = i;
            i = (_e82 + 1);
        }
        loop_init_1 = false;
        int _e13 = i;
        if ((_e13 < 64)) {
        } else {
            break;
        }
        {
            int _e15 = i;
            int b_13 = (63 - _e15);
            bit = 0u;
            if ((b_13 >= 32)) {
                bit = ((n_2.high >> uint(uint((b_13 - 32)))) & 1u);
            } else {
                bit = ((n_2.low >> uint(uint(b_13))) & 1u);
            }
            uint _e37 = r.low;
            uint _e40 = bit;
            uint _e43 = r.high;
            uint _e47 = r.low;
            S1_Number _e51 = _number(((_e37 << 1u) | _e40), ((_e43 << 1u) | (_e47 >> 31u)));
            r = _e51;
            S1_Number _e52 = r;
            bool _e53 = _below(_e52, d);
            if (!(_e53)) {
                S1_Number _e55 = r;
                S1_Number _e56 = op_sub(_e55, d);
                r = _e56;
                if ((b_13 >= 32)) {
                    uint _e60 = q.low;
                    uint _e62 = q.high;
                    S1_Number _e70 = _number(_e60, (_e62 | (1u << uint(uint((b_13 - 32))))));
                    q = _e70;
                } else {
                    uint _e72 = q.low;
                    uint _e79 = q.high;
                    S1_Number _e80 = _number((_e72 | (1u << uint(uint(b_13)))), _e79);
                    q = _e80;
                }
            }
        }
    }
    S1_Number _e84 = q;
    S1_Number _e85 = r;
    return S1_Parts(_e84, _e85);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _size(S1_Number a_12) {
    bool _e1 = _negative(a_12);
    if (_e1) {
        S1_Number _e2 = op_neg(a_12);
        return _e2;
    }
    return a_12;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Parts _divide_signed(S1_Number a_13, S1_Number b_9) {
    S1_Number q_1 = S1_Number(0u, 0u);
    S1_Number r_1 = S1_Number(0u, 0u);
    S1_Number _e2 = _size(a_13);
    S1_Number _e3 = _size(b_9);
    S1_Parts _e4 = _divide(_e2, _e3);
    q_1 = _e4.q;
    r_1 = _e4.r;
    bool _e9 = _negative(a_13);
    bool _e10 = _negative(b_9);
    if ((_e9 != _e10)) {
        S1_Number _e12 = q_1;
        S1_Number _e13 = op_neg(_e12);
        q_1 = _e13;
    }
    bool _e14 = _negative(a_13);
    if (_e14) {
        S1_Number _e15 = r_1;
        S1_Number _e16 = op_neg(_e15);
        r_1 = _e16;
    }
    S1_Number _e17 = q_1;
    S1_Number _e18 = r_1;
    return S1_Parts(_e17, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _up16_(S1_Number a_14) {
    S1_Number _e11 = _number((a_14.low << 16u), ((a_14.high << 16u) | (a_14.low >> 16u)));
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_div(S1_Number a_15, S1_Number b_10) {
    if (((b_10.low | b_10.high) == 0u)) {
        bool _e7 = _negative(a_15);
        if (_e7) {
            S1_Number _e10 = _number(0u, 2147483648u);
            return _e10;
        }
        S1_Number _e13 = _number(4294967295u, 2147483647u);
        return _e13;
    }
    S1_Parts _e14 = _divide_signed(a_15, b_10);
    S1_Number _e16 = _up16_(_e14.r);
    S1_Parts _e17 = _divide_signed(_e16, b_10);
    S1_Number _e19 = _up16_(_e14.q);
    S1_Number b_7_ = _e17.q;
    uint low_8_ = (_e19.low + b_7_.low);
    S1_Number _e33 = _number(low_8_, ((_e19.high + b_7_.high) + ((low_8_ < _e19.low) ? 1u : 0u)));
    return _e33;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three three(S1_Number x, S1_Number y, S1_Number z) {
    return S1_Three(x, y, z);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 signed(int a_16) {
    return uvec2(uint(a_16), ((a_16 < 0) ? 4294967295u : 0u));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number exact(int a_17) {
    uvec2 _e1 = signed(a_17);
    uvec2 _e3 = signed(a_17);
    S1_Number _e5 = of(_e1.x, _e3.y);
    return _e5;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 result(S6_Walk w_2, uint goal) {
    return uvec4(((w_2.clear && (w_2.cell == goal)) ? 1u : 0u), w_2.cell, w_2.cost, w_2.entered);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number edge_buf0_(int k_4) {
    uint _e4 = b_warp[k_4].x;
    uint _e8 = b_warp[k_4].y;
    S1_Number _e9 = of(_e4, _e8);
    return _e9;
}

)"),
NEMI_COMPUTE_GLSL(R"(int place_buf1_(int n_3, S1_Number x_1) {
    S1_Number at = S1_Number(0u, 0u);
    int low_2 = 0;
    int high_2 = 0;
    at = x_1;
    S1_Number _e3 = at;
    S1_Number _e5 = edge_buf0_(0);
    bool _e6 = op_less(_e3, _e5);
    if (_e6) {
        S1_Number _e8 = edge_buf0_(0);
        at = _e8;
    }
    S1_Number _e9 = at;
    S1_Number _e10 = edge_buf0_(n_3);
    bool _e11 = op_less(_e9, _e10);
    if (!(_e11)) {
        S1_Number _e13 = edge_buf0_(n_3);
        at = _e13;
    }
    high_2 = n_3;
    while(true) {
        int _e17 = high_2;
        int _e18 = low_2;
        if (((_e17 - _e18) > 1)) {
        } else {
            break;
        }
        {
            int _e22 = low_2;
            int _e23 = high_2;
            int middle_1 = ((_e22 + _e23) / 2);
            S1_Number _e27 = at;
            S1_Number _e28 = edge_buf0_(middle_1);
            bool _e29 = op_less(_e27, _e28);
            if (_e29) {
                high_2 = middle_1;
            } else {
                low_2 = middle_1;
            }
        }
    }
    int _e30 = low_2;
    return _e30;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint cell_of_buf2_(int n_4, S1_Three d_1) {
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool local_4 = false;
    int face = 0;
    S1_Number depth = S1_Number(0u, 0u);
    S1_Number u = S1_Number(0u, 0u);
    S1_Number v = S1_Number(0u, 0u);
    bool local_5 = false;
    S1_Number _e3 = size(d_1.x);
    S1_Number _e5 = size(d_1.y);
    S1_Number _e7 = size(d_1.z);
    S1_Number _e9 = whole(0);
    bool _e10 = op_less(_e9, _e3);
    if (!(_e10)) {
        bool _e14 = op_less(_e9, _e5);
        local = !(_e14);
    } else {
        local = false;
    }
    bool _e17 = local;
    if (_e17) {
        bool _e20 = op_less(_e9, _e7);
        local_1 = !(_e20);
    } else {
        local_1 = false;
    }
    bool _e23 = local_1;
    if (_e23) {
        bool _e26 = same(_e3, _e9);
        local_2 = _e26;
    } else {
        local_2 = false;
    }
    bool _e28 = local_2;
    if (_e28) {
        bool _e31 = same(_e5, _e9);
        local_3 = _e31;
    } else {
        local_3 = false;
    }
    bool _e33 = local_3;
    if (_e33) {
        bool _e36 = same(_e7, _e9);
        local_4 = _e36;
    } else {
        local_4 = false;
    }
    bool _e38 = local_4;
    if (_e38) {
        return uint((((n_4 / 2) * n_4) + (n_4 / 2)));
    }
    depth = _e3;
    u = d_1.z;
    S1_Number _e52 = op_neg(d_1.y);
    v = _e52;
    bool _e54 = op_less(_e3, _e5);
    if (!(_e54)) {
        bool _e58 = op_less(_e3, _e7);
        local_5 = !(_e58);
    } else {
        local_5 = false;
    }
    bool _e61 = local_5;
    if (_e61) {
        bool _e63 = op_less(d_1.x, _e9);
        if (_e63) {
            face = 1;
        } else {
            S1_Number _e66 = op_neg(d_1.z);
            u = _e66;
        }
    } else {
        bool _e67 = op_less(_e5, _e7);
        if (!(_e67)) {
            depth = _e5;
            u = d_1.x;
            v = d_1.z;
            face = 2;
            bool _e73 = op_less(d_1.y, _e9);
            if (_e73) {
                face = 3;
                S1_Number _e76 = op_neg(d_1.z);
                v = _e76;
            }
        } else {
            depth = _e7;
            u = d_1.x;
            face = 4;
            bool _e80 = op_less(d_1.z, _e9);
            if (_e80) {
                face = 5;
                S1_Number _e83 = op_neg(d_1.x);
                u = _e83;
            }
        }
    }
    S1_Number _e84 = u;
    S1_Number _e85 = depth;
    S1_Number _e86 = op_div(_e84, _e85);
    int _e87 = place_buf1_(n_4, _e86);
    S1_Number _e88 = v;
    S1_Number _e89 = depth;
    S1_Number _e90 = op_div(_e88, _e89);
    int _e91 = place_buf1_(n_4, _e90);
    int _e92 = face;
    return uint(((((_e92 * n_4) * n_4) + (_e91 * n_4)) + _e87));
}

)"),
NEMI_COMPUTE_GLSL(R"(S6_Walk enter_buf3_(S6_Walk w_3, uint cell_1) {
    uint k_5 = 0u;
    if ((cell_1 == w_3.cell)) {
        return w_3;
    }
    uint _e7 = b_steps[w_3.cell];
    k_5 = _e7;
    while(true) {
        uint _e9 = k_5;
        uint _e15 = b_steps[(w_3.cell + 1u)];
        if ((_e9 < _e15)) {
        } else {
            break;
        }
        {
            uint _e18 = k_5;
            uint _e20 = b_steps[_e18];
            if ((_e20 == cell_1)) {
                uint _e24 = k_5;
                uint _e28 = b_steps[(_e24 + 1u)];
                return S6_Walk(cell_1, (w_3.cost + _e28), (w_3.entered + 1u), true);
            }
            uint _e35 = k_5;
            k_5 = (_e35 + 2u);
        }
    }
    return S6_Walk(w_3.cell, w_3.cost, w_3.entered, false);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    S6_Walk w = S6_Walk(0u, 0u, 0u, false);
    uint k = 1u;
    Params params = b_params;
    uint i_1 = id.x;
    if ((i_1 >= params.info.x)) {
        return;
    }
    uvec4 line = b_lines[i_1];
    uvec4 a_23 = b_centres[line.x];
    uvec4 b_14 = b_centres[line.y];
    uint _e19 = samples(a_23, b_14, params.info);
    if ((_e19 > params.extra.x)) {
        b_results[i_1] = uvec4(0u, line.x, 0u, 0u);
        return;
    }
    S6_Walk _e31 = walk(line.x);
    w = _e31;
    while(true) {
        bool _e36 = w.clear;
        uint _e37 = k;
        if ((_e36 && (_e37 <= _e19))) {
        } else {
            break;
        }
        {
            uint _e40 = k;
            ivec3 _e41 = between(a_23, b_14, _e40, _e19);
            S6_Walk _e42 = w;
            S1_Number _e47 = exact(_e41.x);
            S1_Number _e49 = exact(_e41.y);
            S1_Number _e51 = exact(_e41.z);
            S1_Three _e52 = three(_e47, _e49, _e51);
            uint _e53 = cell_of_buf2_(int(params.info.y), _e52);
            S6_Walk _e54 = enter_buf3_(_e42, _e53);
            w = _e54;
            uint _e55 = k;
            k = (_e55 + 1u);
        }
    }
    S6_Walk _e60 = w;
    uvec4 _e62 = result(_e60, line.y);
    b_results[i_1] = _e62;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S3_Wide {
    uint low;
    uint high;
};
struct S6_Walk {
    uint cell;
    uint cost;
    uint entered;
    bool clear;
};
struct Params {
    uvec4 info;
    uvec4 extra;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec4 b_centres[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { uvec4 b_faces[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) readonly buffer Block4 { uint b_first[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) readonly buffer Block5 { uint b_neighbours[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 6) buffer Block6 { uvec4 b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(bool wide_op_less(S3_Wide a_18, S3_Wide b_11) {
    if ((a_18.high != b_11.high)) {
        return (int(a_18.high) < int(b_11.high));
    }
    return (a_18.low < b_11.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool large(S3_Wide a_19) {
    bool local_6 = false;
    S3_Wide most = S3_Wide(16777216u, 0u);
    bool _e5 = wide_op_less(a_19, most);
    if (!(!(_e5))) {
        bool _e15 = wide_op_less(S3_Wide(uint(-16777216), uint((-16777216 >> 31u))), a_19);
        local_6 = !(_e15);
    } else {
        local_6 = true;
    }
    bool _e18 = local_6;
    return _e18;
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide halved(S3_Wide a_20) {
    return S3_Wide(((a_20.low >> 1u) | (a_20.high << 31u)), uint((int(a_20.high) >> 1u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide product(int a_21, int b_12) {
    S3_Wide _e4 = product_u32_(uint(a_21), uint(b_12));
    return S3_Wide(_e4.low, ((_e4.high - ((a_21 < 0) ? uint(b_12) : 0u)) - ((b_12 < 0) ? uint(a_21) : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide along(uvec4 a_22, ivec3 d_2) {
    S3_Wide _e5 = product(int(a_22.x), d_2.x);
    S3_Wide _e9 = product(int(a_22.y), d_2.y);
    S3_Wide _e10 = op_add(_e5, _e9);
    S3_Wide _e14 = product(int(a_22.z), d_2.z);
    S3_Wide _e15 = op_add(_e10, _e14);
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(int most_steps(uint cells_var) {
    uint r_2 = 0u;
    int k_6 = 0;
    int k_7 = 0;
    r_2 = uint(sqrt(float(cells_var)));
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e18 = k_6;
            k_6 = (_e18 + 1);
        }
        loop_init_2 = false;
        int _e8 = k_6;
        if ((_e8 < 2)) {
        } else {
            break;
        }
        {
            uint _e10 = r_2;
            uint _e11 = r_2;
            if (((_e10 * _e11) > cells_var)) {
                uint _e14 = r_2;
                r_2 = (_e14 - 1u);
            }
        }
    }
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e37 = k_7;
            k_7 = (_e37 + 1);
        }
        loop_init_3 = false;
        int _e23 = k_7;
        if ((_e23 < 2)) {
        } else {
            break;
        }
        {
            uint _e25 = r_2;
            uint _e28 = r_2;
            if ((((_e25 + 1u) * (_e28 + 1u)) <= cells_var)) {
                uint _e33 = r_2;
                r_2 = (_e33 + 1u);
            }
        }
    }
    uint _e39 = r_2;
    return int(((_e39 / 2u) + 16u));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint geodesic_sphere_cell_of_buf0_(uint count, uvec4 low_3, uvec4 high_3) {
    S3_Wide x_2 = S3_Wide(0u, 0u);
    S3_Wide y_1 = S3_Wide(0u, 0u);
    S3_Wide z_1 = S3_Wide(0u, 0u);
    int k_8 = 0;
    bool local_7 = false;
    bool local_8 = false;
    int face_1 = 0;
    S3_Wide best = S3_Wide(0u, 0u);
    int f = 1;
    uint cell_2 = 0u;
    S3_Wide near = S3_Wide(0u, 0u);
    bool moving = true;
    int step_ = 0;
    uint next = 0u;
    S3_Wide nearer = S3_Wide(0u, 0u);
    int t = 0;
    bool local_9 = false;
    x_2 = S3_Wide(low_3.x, low_3.y);
    y_1 = S3_Wide(low_3.z, low_3.w);
    z_1 = S3_Wide(high_3.x, high_3.y);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e43 = k_8;
            k_8 = (_e43 + 1);
        }
        loop_init_4 = false;
        int _e18 = k_8;
        if ((_e18 < 64)) {
        } else {
            break;
        }
        {
            S3_Wide _e20 = x_2;
            bool _e21 = large(_e20);
            if (!(_e21)) {
                S3_Wide _e25 = y_1;
                bool _e26 = large(_e25);
                local_7 = _e26;
            } else {
                local_7 = true;
            }
            bool _e28 = local_7;
            if (!(_e28)) {
                S3_Wide _e32 = z_1;
                bool _e33 = large(_e32);
                local_8 = _e33;
            } else {
                local_8 = true;
            }
            bool _e35 = local_8;
            if (_e35) {
                S3_Wide _e36 = x_2;
                S3_Wide _e37 = halved(_e36);
                x_2 = _e37;
                S3_Wide _e38 = y_1;
                S3_Wide _e39 = halved(_e38);
                y_1 = _e39;
                S3_Wide _e40 = z_1;
                S3_Wide _e41 = halved(_e40);
                z_1 = _e41;
            }
        }
    }
    uint _e46 = x_2.low;
    uint _e49 = y_1.low;
    uint _e52 = z_1.low;
    ivec3 d_5 = ivec3(int(_e46), int(_e49), int(_e52));
    uvec4 _e59 = b_faces[0];
    S3_Wide _e60 = along(_e59, d_5);
    best = _e60;
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e76 = f;
            f = (_e76 + 1);
        }
        loop_init_5 = false;
        int _e65 = f;
        if ((_e65 < 20)) {
        } else {
            break;
        }
        {
            int _e68 = f;
            uvec4 _e70 = b_faces[_e68];
            S3_Wide _e71 = along(_e70, d_5);
            S3_Wide _e72 = best;
            bool _e73 = wide_op_less(_e72, _e71);
            if (_e73) {
                best = _e71;
                int _e74 = f;
                face_1 = _e74;
            }
        }
    }
    uint last = (count - 1u);
    int _e81 = face_1;
    uint _e84 = b_faces[_e81].w;
    cell_2 = min(_e84, last);
    uint _e88 = cell_2;
    uvec4 _e90 = b_centres[_e88];
    S3_Wide _e91 = along(_e90, d_5);
    near = _e91;
    int _e95 = most_steps(count);
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            int _e158 = step_;
            step_ = (_e158 + 1);
        }
        loop_init_6 = false;
        int _e98 = step_;
        if ((_e98 < _e95)) {
        } else {
            break;
        }
        {
            bool _e100 = moving;
            if (!(_e100)) {
                break;
            }
            uint _e102 = cell_2;
            next = _e102;
            S3_Wide _e104 = near;
            nearer = _e104;
            uint _e107 = cell_2;
            uint start = b_first[_e107];
            uint _e111 = cell_2;
            uint _e115 = b_first[(_e111 + 1u)];
            uint end = min(_e115, (start + 6u));
            t = 0;
            bool loop_init_7 = true;
            while(true) {
                if (!loop_init_7) {
                    int _e150 = t;
                    t = (_e150 + 1);
                }
                loop_init_7 = false;
                int _e122 = t;
                if ((_e122 < 6)) {
                } else {
                    break;
                }
                {
                    int _e124 = t;
                    uint j = (start + uint(_e124));
                    if ((j >= end)) {
                        continue;
                    }
                    uint other = b_neighbours[j];
                    if ((other > last)) {
                        continue;
                    }
                    uvec4 _e134 = b_centres[other];
                    S3_Wide _e135 = along(_e134, d_5);
                    S3_Wide _e136 = nearer;
                    bool _e137 = wide_op_less(_e136, _e135);
                    if (!(_e137)) {
                        S3_Wide _e141 = nearer;
                        bool _e142 = wide_op_less(_e135, _e141);
                        uint _e144 = next;
                        local_9 = (!(_e142) && (other < _e144));
                    } else {
                        local_9 = true;
                    }
                    bool _e148 = local_9;
                    if (_e148) {
                        next = other;
                        nearer = _e135;
                    }
                }
            }
            uint _e152 = next;
            uint _e153 = cell_2;
            moving = (_e152 != _e153);
            uint _e155 = next;
            cell_2 = _e155;
            S3_Wide _e156 = nearer;
            near = _e156;
        }
    }
    uint _e160 = cell_2;
    return _e160;
}

)"),
NEMI_COMPUTE_GLSL(R"(S6_Walk enter_buf1_(S6_Walk w_4, uint cell_3) {
    uint k_9 = 0u;
    if ((cell_3 == w_4.cell)) {
        return w_4;
    }
    uint _e7 = b_steps[w_4.cell];
    k_9 = _e7;
    while(true) {
        uint _e9 = k_9;
        uint _e15 = b_steps[(w_4.cell + 1u)];
        if ((_e9 < _e15)) {
        } else {
            break;
        }
        {
            uint _e18 = k_9;
            uint _e20 = b_steps[_e18];
            if ((_e20 == cell_3)) {
                uint _e24 = k_9;
                uint _e28 = b_steps[(_e24 + 1u)];
                return S6_Walk(cell_3, (w_4.cost + _e28), (w_4.entered + 1u), true);
            }
            uint _e35 = k_9;
            k_9 = (_e35 + 2u);
        }
    }
    return S6_Walk(w_4.cell, w_4.cost, w_4.entered, false);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    S6_Walk w_1 = S6_Walk(0u, 0u, 0u, false);
    uint k_1 = 1u;
    Params params = b_params;
    uint i_1 = id_1.x;
    if ((i_1 >= params.info.x)) {
        return;
    }
    uvec4 line = b_lines[i_1];
    uvec4 a_23 = b_centres[line.x];
    uvec4 b_14 = b_centres[line.y];
    uint _e19 = samples(a_23, b_14, params.info);
    if ((_e19 > params.extra.x)) {
        b_results[i_1] = uvec4(0u, line.x, 0u, 0u);
        return;
    }
    S6_Walk _e31 = walk(line.x);
    w_1 = _e31;
    while(true) {
        bool _e36 = w_1.clear;
        uint _e37 = k_1;
        if ((_e36 && (_e37 <= _e19))) {
        } else {
            break;
        }
        {
            uint _e40 = k_1;
            ivec3 _e41 = between(a_23, b_14, _e40, _e19);
            S6_Walk _e42 = w_1;
            uvec2 _e46 = signed(_e41.x);
            uvec2 _e48 = signed(_e41.y);
            uvec2 _e51 = signed(_e41.z);
            uvec2 _e53 = signed(_e41.z);
            uint _e55 = geodesic_sphere_cell_of_buf0_(params.info.y, uvec4(_e46, _e48), uvec4(_e51, _e53));
            S6_Walk _e56 = enter_buf1_(_e42, _e55);
            w_1 = _e56;
            uint _e57 = k_1;
            k_1 = (_e57 + 1u);
        }
    }
    S6_Walk _e62 = w_1;
    uvec4 _e64 = result(_e62, line.y);
    b_results[i_1] = _e64;
    return;
}

)")};

inline Kernel lineCube() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36}), 5};
}

inline Kernel lineGeodesic() {
    return {joined(kMetal, {0, 1, 2, 6, 7, 8, 9, 10, 11, 12, 13, 40, 41, 42, 43, 44, 45, 46, 32, 34, 47, 48, 49}),
            joined(kGlsl, {0, 37, 2, 3, 38, 39, 40, 41, 6, 7, 8, 9, 10, 11, 12, 29, 31, 42, 43, 44, 45, 46, 47, 48, 49, 50}), 7};
}

} // namespace nemi::compute::sphere_lines
