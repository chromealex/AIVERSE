// Made by tools/fledge/shaders.py from orca.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::orca {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Number {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct S2_Two {
    S1_Number x;
    S1_Number y;
};

)"),
NEMI_MSL_SOURCE(R"(struct S3_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1__Parts {
    S1_Number q;
    S1_Number r;
};

)"),
NEMI_MSL_SOURCE(R"(struct Agent {
    S2_Two at;
    S2_Two v;
    S1_Number radius;
};

)"),
NEMI_MSL_SOURCE(R"(struct Line {
    S2_Two point;
    S2_Two way;
};

)"),
NEMI_MSL_SOURCE(R"(struct Answer {
    bool found;
    S2_Two v;
};

)"),
NEMI_MSL_SOURCE(R"(struct Program {
    uint failed;
    S2_Two v;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 horizon;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two two(S1_Number x, S1_Number y) {
    return S2_Two{x, y};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number of(uint low, uint high) {
    return S1_Number{low, high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two from(uint4 w) {
    return two(of(w.x, w.y), of(w.z, w.w));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number half_() {
    return of(uint(32768), uint(0));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_sub(S1_Number a, S1_Number b) {
    return _number(a.low - b.low, (a.high - b.high) - select(uint(0), uint(1), a.low < b.low));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two plane_op_sub(S2_Two a, S2_Two b) {
    return two(op_sub(a.x, b.x), op_sub(a.y, b.y));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_add(S1_Number a, S1_Number b) {
    uint low = a.low + b.low;
    return _number(low, (a.high + b.high) + select(uint(0), uint(1), low < a.low));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool _negative(S1_Number a) {
    return int(a.high) < 0;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_neg(S1_Number a) {
    return op_sub(_number(uint(0), uint(0)), a);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number _size(S1_Number a) {
    if (_negative(a)) {
        return op_neg(a);
    }
    return a;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint _carry(uint sum, uint part) {
    return select(uint(0), uint(1), sum < part);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool _zero(S1_Number a) {
    return (a.low | a.high) == 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool _below(S1_Number a, S1_Number b) {
    if (a.high != b.high) {
        return a.high < b.high;
    }
    return a.low < b.low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_mul(S1_Number a, S1_Number b) {
    S1_Number x = _size(a);
    S1_Number y = _size(b);
    S3_Wide p00 = product_u32(x.low, y.low);
    S3_Wide p01 = product_u32(x.low, y.high);
    S3_Wide p10 = product_u32(x.high, y.low);
    S3_Wide p11 = product_u32(x.high, y.high);
    uint s1 = p00.high + p01.low;
    uint r1 = s1 + p10.low;
    uint c2 = _carry(s1, p01.low) + _carry(r1, p10.low);
    uint r2 = ((p01.high + p10.high) + p11.low) + c2;
    S1_Number out = _number(p00.low, r1);
    uint top = r2;
    if (_negative(a) != _negative(b)) {
        out = op_neg(out);
        top = (~top) + select(uint(0), uint(1), _zero(out));
    }
    S1_Number half__var = op_add(out, _number(uint(32768), uint(0)));
    top = top + select(uint(0), uint(1), _below(half__var, out));
    return _number((half__var.low >> 16) | (half__var.high << 16), (half__var.high >> 16) | (top << 16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number dot2(S2_Two a, S2_Two b) {
    return op_add(op_mul(a.x, b.x), op_mul(a.y, b.y));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool op_less(S1_Number a, S1_Number b) {
    if (a.high != b.high) {
        return int(a.high) < int(b.high);
    }
    return a.low < b.low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two plane_op_mul(S2_Two a, S1_Number n) {
    return two(op_mul(a.x, n), op_mul(a.y, n));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number _half(S1_Number a) {
    return _number((a.low >> 1) | (a.high << 31), a.high >> 1);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number _square_root(S1_Number n) {
    S1_Number left = n;
    S1_Number r = _number(uint(0), uint(0));
    S1_Number bit = _number(uint(0), uint(1073741824));
    for (int i = 0, i_end1 = 32; i < i_end1; i++) {
        S1_Number next = op_add(r, bit);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number _up16(S1_Number a) {
    return _number(a.low << 16, (a.high << 16) | (a.low >> 16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number root(S1_Number a) {
    if (_negative(a) || _zero(a)) {
        return _number(uint(0), uint(0));
    }
    if (a.high < 32768u) {
        return _square_root(_up16(a));
    }
    S1_Number r = _square_root(a);
    return _number(r.low << 8, (r.high << 8) | (r.low >> 24));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_div(S1_Number a, S1_Number b) {
    if (_zero(b)) {
        if (_negative(a)) {
            return _number(uint(0), uint(2147483648u));
        }
        return _number(uint(4294967295u), uint(2147483647));
    }
    S1__Parts first = _divide_signed(a, b);
    S1__Parts part = _divide_signed(_up16(first.r), b);
    return op_add(_up16(first.q), part.q);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two plane_op_div(S2_Two a, S1_Number n) {
    return two(op_div(a.x, n), op_div(a.y, n));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two unit_or_x(S2_Two a, S1_Number l) {
    if (op_less(whole(0), l)) {
        return plane_op_div(a, l);
    }
    return two(whole(1), whole(0));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number cross_(S2_Two a, S2_Two b) {
    return op_sub(op_mul(a.x, b.y), op_mul(a.y, b.x));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number length2(S2_Two a) {
    return root(dot2(a, a));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two plane_op_add(S2_Two a, S2_Two b) {
    return two(op_add(a.x, b.x), op_add(a.y, b.y));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Line between(Agent a, Agent b, S1_Number horizon, S1_Number step_, S1_Number share) {
    S2_Two apart = plane_op_sub(b.at, a.at);
    S2_Two v = plane_op_sub(a.v, b.v);
    S1_Number far2 = dot2(apart, apart);
    S1_Number r = op_add(a.radius, b.radius);
    S1_Number r2 = op_mul(r, r);
    S2_Two way = apart;
    S2_Two change = apart;
    if (op_less(r2, far2)) {
        S2_Two w = plane_op_sub(v, plane_op_mul(apart, horizon));
        S1_Number w2 = dot2(w, w);
        S1_Number d = dot2(w, apart);
        if (op_less(d, whole(0)) && op_less(op_mul(r2, w2), op_mul(d, d))) {
            S1_Number l = root(w2);
            S2_Two n = unit_or_x(w, l);
            way = two(n.y, op_neg(n.x));
            change = plane_op_mul(n, op_sub(op_mul(r, horizon), l));
        } else {
            S1_Number leg = root(op_sub(far2, r2));
            S1_Number x = apart.x;
            S1_Number y = apart.y;
            if (op_less(whole(0), cross_(apart, w))) {
                way = plane_op_div(two(op_sub(op_mul(x, leg), op_mul(y, r)), op_add(op_mul(x, r), op_mul(y, leg))), far2);
            } else {
                way = plane_op_div(two(op_neg(op_add(op_mul(x, leg), op_mul(y, r))), op_neg(op_add(op_mul(op_neg(x), r), op_mul(y, leg)))), far2);
            }
            change = plane_op_sub(plane_op_mul(way, dot2(v, way)), v);
        }
    } else {
        S2_Two w = plane_op_sub(v, plane_op_mul(apart, step_));
        S1_Number l = length2(w);
        S2_Two n = unit_or_x(w, l);
        way = two(n.y, op_neg(n.x));
        change = plane_op_mul(n, op_sub(op_mul(r, step_), l));
    }
    return Line{plane_op_add(a.v, plane_op_mul(change, share)), way};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 _words(S2_Two a) {
    return uint4(a.x.low, a.x.high, a.y.low, a.y.high);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two unit(S2_Two a) {
    S1_Number l = length2(a);
    if (op_less(whole(0), l)) {
        return plane_op_div(a, l);
    }
    return two(whole(0), whole(0));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number small() {
    return of(uint(16), uint(0));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number size(S1_Number a) {
    if (op_less(a, whole(0))) {
        return op_neg(a);
    }
    return a;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Line line_buf0(device uint4* lines, uint k) {
    return Line{from(lines[k * 2u]), from(lines[(k * 2u) + 1u])};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Answer on_line_buf1(device uint4* lines, uint base, uint i, S1_Number radius, S2_Two wanted, bool by_way) {
    S1_Number zero = whole(0);
    Line l = line_buf0(lines, base + i);
    Answer none = Answer{false, wanted};
    S1_Number along = dot2(l.point, l.way);
    S1_Number left = op_sub(op_add(op_mul(along, along), op_mul(radius, radius)), dot2(l.point, l.point));
    if (op_less(left, zero)) {
        return none;
    }
    S1_Number root_var = root(left);
    S1_Number low = op_sub(op_neg(along), root_var);
    S1_Number high = op_add(op_neg(along), root_var);
    for (int k = 0, k_end3 = int(i); k < k_end3; k++) {
        Line other = line_buf0(lines, base + uint(k));
        S1_Number den = cross_(l.way, other.way);
        S1_Number num = cross_(other.way, plane_op_sub(l.point, other.point));
        if (!op_less(small(), size(den))) {
            if (op_less(num, zero)) {
                return none;
            }
            continue;
        }
        S1_Number t = op_div(num, den);
        if (op_less(den, zero)) {
            if (op_less(low, t)) {
                low = t;
            }
        } else if (op_less(t, high)) {
            high = t;
        }
        if (op_less(high, low)) {
            return none;
        }
    }
    S1_Number t = low;
    if (by_way) {
        if (op_less(zero, dot2(wanted, l.way))) {
            t = high;
        }
    } else {
        t = dot2(l.way, plane_op_sub(wanted, l.point));
        if (!op_less(low, t)) {
            t = low;
        }
        if (!op_less(t, high)) {
            t = high;
        }
    }
    return Answer{true, plane_op_add(l.point, plane_op_mul(l.way, t))};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Program solve_buf2(device uint4* lines, uint base, uint count, S1_Number radius, S2_Two wanted, bool by_way) {
    S2_Two v = wanted;
    if (by_way) {
        v = plane_op_mul(wanted, radius);
    } else if (op_less(op_mul(radius, radius), dot2(wanted, wanted))) {
        v = plane_op_mul(unit(wanted), radius);
    }
    for (int k = 0, k_end4 = int(count); k < k_end4; k++) {
        Line l = line_buf0(lines, base + uint(k));
        if (op_less(whole(0), cross_(l.way, plane_op_sub(l.point, v)))) {
            Answer a = on_line_buf1(lines, base, uint(k), radius, wanted, by_way);
            if (!a.found) {
                return Program{uint(k), v};
            }
            v = a.v;
        }
    }
    return Program{count, v};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two least_bad_buf3(device uint4* lines, uint base, uint count, uint begin, S1_Number radius, S2_Two start, uint room) {
    S2_Two v = start;
    S1_Number distance_ = whole(0);
    for (int k = int(begin), k_end5 = int(count); k < k_end5; k++) {
        Line l = line_buf0(lines, base + uint(k));
        if (!op_less(distance_, cross_(l.way, plane_op_sub(l.point, v)))) {
            continue;
        }
        uint made = uint(0);
        for (int j = 0, j_end6 = k; j < j_end6; j++) {
            Line other = line_buf0(lines, base + uint(j));
            S1_Number d = cross_(l.way, other.way);
            S2_Two point = plane_op_mul(plane_op_add(l.point, other.point), half_());
            if (op_less(small(), size(d))) {
                point = plane_op_add(l.point, plane_op_mul(l.way, op_div(cross_(other.way, plane_op_sub(l.point, other.point)), d)));
            } else if (op_less(whole(0), dot2(l.way, other.way))) {
                continue;
            }
            lines[(room + made) * 2u] = _words(point);
            lines[((room + made) * 2u) + 1u] = _words(unit(plane_op_sub(other.way, l.way)));
            made = made + 1u;
        }
        Program p = solve_buf2(lines, room, made, radius, two(op_neg(l.way.y), l.way.x), true);
        if (p.failed >= made) {
            v = p.v;
        }
        distance_ = cross_(l.way, plane_op_sub(l.point, v));
    }
    return v;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* agents [[buffer(0)]], const device uint* neighbours [[buffer(1)]], device uint4* lines [[buffer(2)]], device uint4* out [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint most = params.info.y;
    uint base = (i * 2u) * most;
    uint4 sizes = agents[(4u * i) + 2u];
    Agent own = Agent{from(agents[4u * i]), from(agents[(4u * i) + 1u]), of(sizes.x, sizes.y)};
    S1_Number speed = of(sizes.z, sizes.w);
    S1_Number horizon = of(params.horizon.x, params.horizon.y);
    S1_Number step_ = of(params.horizon.z, params.horizon.w);
    uint count = min(neighbours[i * (most + 1u)], most);
    for (int j = 0, j_end7 = int(count); j < j_end7; j++) {
        uint which = neighbours[((i * (most + 1u)) + 1u) + uint(j)];
        uint b = which & 2147483647u;
        Agent other = Agent{from(agents[4u * b]), from(agents[(4u * b) + 1u]), of(agents[(4u * b) + 2u].x, agents[(4u * b) + 2u].y)};
        S1_Number share = whole(1);
        if (which != b) {
            share = half_();
        }
        Line l = between(own, other, horizon, step_, share);
        lines[(base + uint(j)) * 2u] = _words(l.point);
        lines[((base + uint(j)) * 2u) + 1u] = _words(l.way);
    }
    Program p = solve_buf2(lines, base, count, speed, from(agents[(4u * i) + 3u]), false);
    S2_Two v = p.v;
    if (p.failed < count) {
        v = least_bad_buf3(lines, base, count, p.failed, speed, v, base + most);
    }
    out[2u * i] = _words(v);
    out[(2u * i) + 1u] = uint4(p.failed, count, uint(0), uint(0));
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Number {
    uint low;
    uint high;
};
struct S2_Two {
    S1_Number x;
    S1_Number y;
};
struct S3_Wide {
    uint low;
    uint high;
};
struct S1_Parts {
    S1_Number q;
    S1_Number r;
};
struct Agent {
    S2_Two at;
    S2_Two v;
    S1_Number radius;
};
struct Line {
    S2_Two point;
    S2_Two way;
};
struct Answer {
    bool found;
    S2_Two v;
};
struct Program {
    uint failed;
    S2_Two v;
};
struct Params {
    uvec4 info;
    uvec4 horizon;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec4 b_agents[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_neighbours[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uvec4 b_lines[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uvec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two two(S1_Number x, S1_Number y) {
    return S2_Two(x, y);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number of(uint low, uint high) {
    return S1_Number(low, high);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two from(uvec4 w) {
    S1_Number _e3 = of(w.x, w.y);
    S1_Number _e6 = of(w.z, w.w);
    S2_Two _e7 = two(_e3, _e6);
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _number(uint low_1, uint high_1) {
    return S1_Number(low_1, high_1);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number whole(int n) {
    S1_Number _e7 = _number((uint(n) << 16u), uint((n >> 16u)));
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number half_() {
    S1_Number _e2 = of(32768u, 0u);
    return _e2;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_sub(S1_Number a, S1_Number b) {
    S1_Number _e15 = _number((a.low - b.low), ((a.high - b.high) - ((a.low < b.low) ? 1u : 0u)));
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two plane_op_sub(S2_Two a_1, S2_Two b_1) {
    S1_Number _e4 = op_sub(a_1.x, b_1.x);
    S1_Number _e7 = op_sub(a_1.y, b_1.y);
    S2_Two _e8 = two(_e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_add(S1_Number a_2, S1_Number b_2) {
    uint low_3 = (a_2.low + b_2.low);
    S1_Number _e14 = _number(low_3, ((a_2.high + b_2.high) + ((low_3 < a_2.low) ? 1u : 0u)));
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _negative(S1_Number a_3) {
    return (int(a_3.high) < 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_neg(S1_Number a_4) {
    S1_Number _e3 = _number(0u, 0u);
    S1_Number _e4 = op_sub(_e3, a_4);
    return _e4;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _size(S1_Number a_5) {
    bool _e1 = _negative(a_5);
    if (_e1) {
        S1_Number _e2 = op_neg(a_5);
        return _e2;
    }
    return a_5;
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide product_u32_(uint a_6, uint b_3) {
    uint a0_ = (a_6 & 65535u);
    uint a1_ = (a_6 >> 16u);
    uint b0_ = (b_3 & 65535u);
    uint b1_ = (b_3 >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S3_Wide(((p00_ & 65535u) | (middle << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint _carry(uint sum, uint part) {
    return ((sum < part) ? 1u : 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _zero(S1_Number a_7) {
    return ((a_7.low | a_7.high) == 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _below(S1_Number a_8, S1_Number b_4) {
    if ((a_8.high != b_4.high)) {
        return (a_8.high < b_4.high);
    }
    return (a_8.low < b_4.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_mul(S1_Number a_9, S1_Number b_5) {
    uint r1_ = 0u;
    S1_Number out_ = S1_Number(0u, 0u);
    uint top = 0u;
    S1_Number _e2 = _size(a_9);
    S1_Number _e3 = _size(b_5);
    S3_Wide _e6 = product_u32_(_e2.low, _e3.low);
    S3_Wide _e9 = product_u32_(_e2.low, _e3.high);
    S3_Wide _e12 = product_u32_(_e2.high, _e3.low);
    S3_Wide _e15 = product_u32_(_e2.high, _e3.high);
    uint s1_ = (_e6.high + _e9.low);
    r1_ = (s1_ + _e12.low);
    uint _e23 = _carry(s1_, _e9.low);
    uint _e24 = r1_;
    uint _e26 = _carry(_e24, _e12.low);
    uint c2_ = (_e23 + _e26);
    uint r2_ = (((_e9.high + _e12.high) + _e15.low) + c2_);
    uint _e35 = r1_;
    S1_Number _e36 = _number(_e6.low, _e35);
    out_ = _e36;
    top = r2_;
    bool _e39 = _negative(a_9);
    bool _e40 = _negative(b_5);
    if ((_e39 != _e40)) {
        S1_Number _e42 = out_;
        S1_Number _e43 = op_neg(_e42);
        out_ = _e43;
        uint _e44 = top;
        S1_Number _e48 = out_;
        bool _e49 = _zero(_e48);
        top = (~(_e44) + (_e49 ? 1u : 0u));
    }
    S1_Number _e52 = out_;
    S1_Number _e55 = _number(32768u, 0u);
    S1_Number _e56 = op_add(_e52, _e55);
    uint _e57 = top;
    S1_Number _e60 = out_;
    bool _e61 = _below(_e56, _e60);
    top = (_e57 + (_e61 ? 1u : 0u));
    uint _e74 = top;
    S1_Number _e78 = _number(((_e56.low >> 16u) | (_e56.high << 16u)), ((_e56.high >> 16u) | (_e74 << 16u)));
    return _e78;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number dot2_(S2_Two a_10, S2_Two b_6) {
    S1_Number _e4 = op_mul(a_10.x, b_6.x);
    S1_Number _e7 = op_mul(a_10.y, b_6.y);
    S1_Number _e8 = op_add(_e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Number a_11, S1_Number b_7) {
    if ((a_11.high != b_7.high)) {
        return (int(a_11.high) < int(b_7.high));
    }
    return (a_11.low < b_7.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two plane_op_mul(S2_Two a_12, S1_Number n_1) {
    S1_Number _e3 = op_mul(a_12.x, n_1);
    S1_Number _e5 = op_mul(a_12.y, n_1);
    S2_Two _e6 = two(_e3, _e5);
    return _e6;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _half(S1_Number a_13) {
    S1_Number _e11 = _number(((a_13.low >> 1u) | (a_13.high << 31u)), (a_13.high >> 1u));
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _square_root(S1_Number n_2) {
    S1_Number left = S1_Number(0u, 0u);
    S1_Number r = S1_Number(0u, 0u);
    S1_Number bit = S1_Number(0u, 0u);
    int i = 0;
    left = n_2;
    S1_Number _e4 = _number(0u, 0u);
    r = _e4;
    S1_Number _e8 = _number(0u, 1073741824u);
    bit = _e8;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e32 = i;
            i = (_e32 + 1);
        }
        loop_init = false;
        int _e13 = i;
        if ((_e13 < 32)) {
        } else {
            break;
        }
        {
            S1_Number _e15 = r;
            S1_Number _e16 = bit;
            S1_Number _e17 = op_add(_e15, _e16);
            S1_Number _e18 = r;
            S1_Number _e19 = _half(_e18);
            r = _e19;
            S1_Number _e20 = left;
            bool _e21 = _below(_e20, _e17);
            if (!(_e21)) {
                S1_Number _e23 = left;
                S1_Number _e24 = op_sub(_e23, _e17);
                left = _e24;
                S1_Number _e25 = r;
                S1_Number _e26 = bit;
                S1_Number _e27 = op_add(_e25, _e26);
                r = _e27;
            }
            S1_Number _e28 = bit;
            S1_Number _e29 = _half(_e28);
            S1_Number _e30 = _half(_e29);
            bit = _e30;
        }
    }
    S1_Number _e34 = r;
    return _e34;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _up16_(S1_Number a_14) {
    S1_Number _e11 = _number((a_14.low << 16u), ((a_14.high << 16u) | (a_14.low >> 16u)));
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number root(S1_Number a_15) {
    bool local = false;
    bool _e1 = _negative(a_15);
    if (!(_e1)) {
        bool _e5 = _zero(a_15);
        local = _e5;
    } else {
        local = true;
    }
    bool _e7 = local;
    if (_e7) {
        S1_Number _e10 = _number(0u, 0u);
        return _e10;
    }
    if ((a_15.high < 32768u)) {
        S1_Number _e14 = _up16_(a_15);
        S1_Number _e15 = _square_root(_e14);
        return _e15;
    }
    S1_Number _e16 = _square_root(a_15);
    S1_Number _e27 = _number((_e16.low << 8u), ((_e16.high << 8u) | (_e16.low >> 24u)));
    return _e27;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Parts _divide(S1_Number n_3, S1_Number d) {
    S1_Number q = S1_Number(0u, 0u);
    S1_Number r_1 = S1_Number(0u, 0u);
    int i_1 = 0;
    uint bit_1 = 0u;
    S1_Number _e4 = _number(0u, 0u);
    q = _e4;
    S1_Number _e8 = _number(0u, 0u);
    r_1 = _e8;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e82 = i_1;
            i_1 = (_e82 + 1);
        }
        loop_init_1 = false;
        int _e13 = i_1;
        if ((_e13 < 64)) {
        } else {
            break;
        }
        {
            int _e15 = i_1;
            int b_13 = (63 - _e15);
            bit_1 = 0u;
            if ((b_13 >= 32)) {
                bit_1 = ((n_3.high >> uint(uint((b_13 - 32)))) & 1u);
            } else {
                bit_1 = ((n_3.low >> uint(uint(b_13))) & 1u);
            }
            uint _e37 = r_1.low;
            uint _e40 = bit_1;
            uint _e43 = r_1.high;
            uint _e47 = r_1.low;
            S1_Number _e51 = _number(((_e37 << 1u) | _e40), ((_e43 << 1u) | (_e47 >> 31u)));
            r_1 = _e51;
            S1_Number _e52 = r_1;
            bool _e53 = _below(_e52, d);
            if (!(_e53)) {
                S1_Number _e55 = r_1;
                S1_Number _e56 = op_sub(_e55, d);
                r_1 = _e56;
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
    S1_Number _e85 = r_1;
    return S1_Parts(_e84, _e85);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Parts _divide_signed(S1_Number a_16, S1_Number b_8) {
    S1_Number q_1 = S1_Number(0u, 0u);
    S1_Number r_2 = S1_Number(0u, 0u);
    S1_Number _e2 = _size(a_16);
    S1_Number _e3 = _size(b_8);
    S1_Parts _e4 = _divide(_e2, _e3);
    q_1 = _e4.q;
    r_2 = _e4.r;
    bool _e9 = _negative(a_16);
    bool _e10 = _negative(b_8);
    if ((_e9 != _e10)) {
        S1_Number _e12 = q_1;
        S1_Number _e13 = op_neg(_e12);
        q_1 = _e13;
    }
    bool _e14 = _negative(a_16);
    if (_e14) {
        S1_Number _e15 = r_2;
        S1_Number _e16 = op_neg(_e15);
        r_2 = _e16;
    }
    S1_Number _e17 = q_1;
    S1_Number _e18 = r_2;
    return S1_Parts(_e17, _e18);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_div(S1_Number a_17, S1_Number b_9) {
    bool _e2 = _zero(b_9);
    if (_e2) {
        bool _e3 = _negative(a_17);
        if (_e3) {
            S1_Number _e6 = _number(0u, 2147483648u);
            return _e6;
        }
        S1_Number _e9 = _number(4294967295u, 2147483647u);
        return _e9;
    }
    S1_Parts _e10 = _divide_signed(a_17, b_9);
    S1_Number _e12 = _up16_(_e10.r);
    S1_Parts _e13 = _divide_signed(_e12, b_9);
    S1_Number _e15 = _up16_(_e10.q);
    S1_Number _e17 = op_add(_e15, _e13.q);
    return _e17;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two plane_op_div(S2_Two a_18, S1_Number n_4) {
    S1_Number _e3 = op_div(a_18.x, n_4);
    S1_Number _e5 = op_div(a_18.y, n_4);
    S2_Two _e6 = two(_e3, _e5);
    return _e6;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two unit_or_x(S2_Two a_19, S1_Number l) {
    S1_Number _e3 = whole(0);
    bool _e4 = op_less(_e3, l);
    if (_e4) {
        S2_Two _e5 = plane_op_div(a_19, l);
        return _e5;
    }
    S1_Number _e7 = whole(1);
    S1_Number _e9 = whole(0);
    S2_Two _e10 = two(_e7, _e9);
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number cross_(S2_Two a_20, S2_Two b_10) {
    S1_Number _e4 = op_mul(a_20.x, b_10.y);
    S1_Number _e7 = op_mul(a_20.y, b_10.x);
    S1_Number _e8 = op_sub(_e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number length2_(S2_Two a_21) {
    S1_Number _e1 = dot2_(a_21, a_21);
    S1_Number _e2 = root(_e1);
    return _e2;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two plane_op_add(S2_Two a_22, S2_Two b_11) {
    S1_Number _e4 = op_add(a_22.x, b_11.x);
    S1_Number _e7 = op_add(a_22.y, b_11.y);
    S2_Two _e8 = two(_e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(Line between(Agent a_23, Agent b_12, S1_Number horizon, S1_Number step_, S1_Number share_1) {
    S2_Two way = S2_Two(S1_Number(0u, 0u), S1_Number(0u, 0u));
    S2_Two change = S2_Two(S1_Number(0u, 0u), S1_Number(0u, 0u));
    bool local_1 = false;
    S2_Two _e7 = plane_op_sub(b_12.at, a_23.at);
    S2_Two _e10 = plane_op_sub(a_23.v, b_12.v);
    S1_Number _e11 = dot2_(_e7, _e7);
    S1_Number _e14 = op_add(a_23.radius, b_12.radius);
    S1_Number _e15 = op_mul(_e14, _e14);
    way = _e7;
    change = _e7;
    bool _e18 = op_less(_e15, _e11);
    if (_e18) {
        S2_Two _e19 = plane_op_mul(_e7, horizon);
        S2_Two _e20 = plane_op_sub(_e10, _e19);
        S1_Number _e21 = dot2_(_e20, _e20);
        S1_Number _e22 = dot2_(_e20, _e7);
        S1_Number _e24 = whole(0);
        bool _e25 = op_less(_e22, _e24);
        if (_e25) {
            S1_Number _e28 = op_mul(_e15, _e21);
            S1_Number _e29 = op_mul(_e22, _e22);
            bool _e30 = op_less(_e28, _e29);
            local_1 = _e30;
        } else {
            local_1 = false;
        }
        bool _e32 = local_1;
        if (_e32) {
            S1_Number _e33 = root(_e21);
            S2_Two _e34 = unit_or_x(_e20, _e33);
            S1_Number _e37 = op_neg(_e34.x);
            S2_Two _e38 = two(_e34.y, _e37);
            way = _e38;
            S1_Number _e39 = op_mul(_e14, horizon);
            S1_Number _e40 = op_sub(_e39, _e33);
            S2_Two _e41 = plane_op_mul(_e34, _e40);
            change = _e41;
        } else {
            S1_Number _e42 = op_sub(_e11, _e15);
            S1_Number _e43 = root(_e42);
            S1_Number x_1 = _e7.x;
            S1_Number y_1 = _e7.y;
            S1_Number _e47 = whole(0);
            S1_Number _e48 = cross_(_e7, _e20);
            bool _e49 = op_less(_e47, _e48);
            if (_e49) {
                S1_Number _e50 = op_mul(x_1, _e43);
                S1_Number _e51 = op_mul(y_1, _e14);
                S1_Number _e52 = op_sub(_e50, _e51);
                S1_Number _e53 = op_mul(x_1, _e14);
                S1_Number _e54 = op_mul(y_1, _e43);
                S1_Number _e55 = op_add(_e53, _e54);
                S2_Two _e56 = two(_e52, _e55);
                S2_Two _e57 = plane_op_div(_e56, _e11);
                way = _e57;
            } else {
                S1_Number _e58 = op_mul(x_1, _e43);
                S1_Number _e59 = op_mul(y_1, _e14);
                S1_Number _e60 = op_add(_e58, _e59);
                S1_Number _e61 = op_neg(_e60);
                S1_Number _e62 = op_neg(x_1);
                S1_Number _e63 = op_mul(_e62, _e14);
                S1_Number _e64 = op_mul(y_1, _e43);
                S1_Number _e65 = op_add(_e63, _e64);
                S1_Number _e66 = op_neg(_e65);
                S2_Two _e67 = two(_e61, _e66);
                S2_Two _e68 = plane_op_div(_e67, _e11);
                way = _e68;
            }
            S2_Two _e69 = way;
            S2_Two _e70 = way;
            S1_Number _e71 = dot2_(_e10, _e70);
            S2_Two _e72 = plane_op_mul(_e69, _e71);
            S2_Two _e73 = plane_op_sub(_e72, _e10);
            change = _e73;
        }
    } else {
        S2_Two _e74 = plane_op_mul(_e7, step_);
        S2_Two _e75 = plane_op_sub(_e10, _e74);
        S1_Number _e76 = length2_(_e75);
        S2_Two _e77 = unit_or_x(_e75, _e76);
        S1_Number _e80 = op_neg(_e77.x);
        S2_Two _e81 = two(_e77.y, _e80);
        way = _e81;
        S1_Number _e82 = op_mul(_e14, step_);
        S1_Number _e83 = op_sub(_e82, _e76);
        S2_Two _e84 = plane_op_mul(_e77, _e83);
        change = _e84;
    }
    S2_Two _e86 = change;
    S2_Two _e87 = plane_op_mul(_e86, share_1);
    S2_Two _e88 = plane_op_add(a_23.v, _e87);
    S2_Two _e89 = way;
    return Line(_e88, _e89);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 _words(S2_Two a_24) {
    return uvec4(a_24.x.low, a_24.x.high, a_24.y.low, a_24.y.high);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two unit(S2_Two a_25) {
    S1_Number _e1 = length2_(a_25);
    S1_Number _e3 = whole(0);
    bool _e4 = op_less(_e3, _e1);
    if (_e4) {
        S2_Two _e5 = plane_op_div(a_25, _e1);
        return _e5;
    }
    S1_Number _e7 = whole(0);
    S1_Number _e9 = whole(0);
    S2_Two _e10 = two(_e7, _e9);
    return _e10;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number small() {
    S1_Number _e2 = of(16u, 0u);
    return _e2;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number size(S1_Number a_26) {
    S1_Number _e2 = whole(0);
    bool _e3 = op_less(a_26, _e2);
    if (_e3) {
        S1_Number _e4 = op_neg(a_26);
        return _e4;
    }
    return a_26;
}

)"),
NEMI_COMPUTE_GLSL(R"(Line line_buf0_(uint k) {
    uvec4 _e5 = b_lines[(k * 2u)];
    S2_Two _e6 = from(_e5);
    uvec4 _e13 = b_lines[((k * 2u) + 1u)];
    S2_Two _e14 = from(_e13);
    return Line(_e6, _e14);
}

)"),
NEMI_COMPUTE_GLSL(R"(Answer on_line_buf1_(uint base, uint i_2, S1_Number radius, S2_Two wanted, bool by_way) {
    S1_Number low_2 = S1_Number(0u, 0u);
    S1_Number high_2 = S1_Number(0u, 0u);
    int k_1 = 0;
    S1_Number t = S1_Number(0u, 0u);
    S1_Number t_1 = S1_Number(0u, 0u);
    S1_Number _e6 = whole(0);
    Line _e8 = line_buf0_((base + i_2));
    Answer none = Answer(false, wanted);
    S1_Number _e13 = dot2_(_e8.point, _e8.way);
    S1_Number _e14 = op_mul(_e13, _e13);
    S1_Number _e15 = op_mul(radius, radius);
    S1_Number _e16 = op_add(_e14, _e15);
    S1_Number _e19 = dot2_(_e8.point, _e8.point);
    S1_Number _e20 = op_sub(_e16, _e19);
    bool _e21 = op_less(_e20, _e6);
    if (_e21) {
        return none;
    }
    S1_Number _e22 = root(_e20);
    S1_Number _e23 = op_neg(_e13);
    S1_Number _e24 = op_sub(_e23, _e22);
    low_2 = _e24;
    S1_Number _e26 = op_neg(_e13);
    S1_Number _e27 = op_add(_e26, _e22);
    high_2 = _e27;
    int k_end3_ = int(i_2);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e66 = k_1;
            k_1 = (_e66 + 1);
        }
        loop_init_2 = false;
        int _e32 = k_1;
        if ((_e32 < k_end3_)) {
        } else {
            break;
        }
        {
            int _e34 = k_1;
            Line _e37 = line_buf0_((base + uint(_e34)));
            S1_Number _e40 = cross_(_e8.way, _e37.way);
            S2_Two _e44 = plane_op_sub(_e8.point, _e37.point);
            S1_Number _e45 = cross_(_e37.way, _e44);
            S1_Number _e46 = small();
            S1_Number _e47 = size(_e40);
            bool _e48 = op_less(_e46, _e47);
            if (!(_e48)) {
                bool _e50 = op_less(_e45, _e6);
                if (_e50) {
                    return none;
                }
                continue;
            }
            S1_Number _e51 = op_div(_e45, _e40);
            t = _e51;
            bool _e53 = op_less(_e40, _e6);
            if (_e53) {
                S1_Number _e54 = low_2;
                S1_Number _e55 = t;
                bool _e56 = op_less(_e54, _e55);
                if (_e56) {
                    S1_Number _e57 = t;
                    low_2 = _e57;
                }
            } else {
                S1_Number _e58 = t;
                S1_Number _e59 = high_2;
                bool _e60 = op_less(_e58, _e59);
                if (_e60) {
                    S1_Number _e61 = t;
                    high_2 = _e61;
                }
            }
            S1_Number _e62 = high_2;
            S1_Number _e63 = low_2;
            bool _e64 = op_less(_e62, _e63);
            if (_e64) {
                return none;
            }
        }
    }
    S1_Number _e68 = low_2;
    t_1 = _e68;
    if (by_way) {
        S1_Number _e71 = dot2_(wanted, _e8.way);
        bool _e72 = op_less(_e6, _e71);
        if (_e72) {
            S1_Number _e73 = high_2;
            t_1 = _e73;
        }
    } else {
        S2_Two _e76 = plane_op_sub(wanted, _e8.point);
        S1_Number _e77 = dot2_(_e8.way, _e76);
        t_1 = _e77;
        S1_Number _e78 = low_2;
        S1_Number _e79 = t_1;
        bool _e80 = op_less(_e78, _e79);
        if (!(_e80)) {
            S1_Number _e82 = low_2;
            t_1 = _e82;
        }
        S1_Number _e83 = t_1;
        S1_Number _e84 = high_2;
        bool _e85 = op_less(_e83, _e84);
        if (!(_e85)) {
            S1_Number _e87 = high_2;
            t_1 = _e87;
        }
    }
    S1_Number _e91 = t_1;
    S2_Two _e92 = plane_op_mul(_e8.way, _e91);
    S2_Two _e93 = plane_op_add(_e8.point, _e92);
    return Answer(true, _e93);
}

)"),
NEMI_COMPUTE_GLSL(R"(Program solve_buf2_(uint base_1, uint count, S1_Number radius_1, S2_Two wanted_1, bool by_way_1) {
    S2_Two v_1 = S2_Two(S1_Number(0u, 0u), S1_Number(0u, 0u));
    int k_2 = 0;
    v_1 = wanted_1;
    if (by_way_1) {
        S2_Two _e6 = plane_op_mul(wanted_1, radius_1);
        v_1 = _e6;
    } else {
        S1_Number _e7 = op_mul(radius_1, radius_1);
        S1_Number _e8 = dot2_(wanted_1, wanted_1);
        bool _e9 = op_less(_e7, _e8);
        if (_e9) {
            S2_Two _e10 = unit(wanted_1);
            S2_Two _e11 = plane_op_mul(_e10, radius_1);
            v_1 = _e11;
        }
    }
    int k_end4_ = int(count);
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e40 = k_2;
            k_2 = (_e40 + 1);
        }
        loop_init_3 = false;
        int _e15 = k_2;
        if ((_e15 < k_end4_)) {
        } else {
            break;
        }
        {
            int _e17 = k_2;
            Line _e20 = line_buf0_((base_1 + uint(_e17)));
            S1_Number _e22 = whole(0);
            S2_Two _e25 = v_1;
            S2_Two _e26 = plane_op_sub(_e20.point, _e25);
            S1_Number _e27 = cross_(_e20.way, _e26);
            bool _e28 = op_less(_e22, _e27);
            if (_e28) {
                int _e29 = k_2;
                Answer _e31 = on_line_buf1_(base_1, uint(_e29), radius_1, wanted_1, by_way_1);
                if (!(_e31.found)) {
                    int _e34 = k_2;
                    S2_Two _e36 = v_1;
                    return Program(uint(_e34), _e36);
                }
                v_1 = _e31.v;
            }
        }
    }
    S2_Two _e42 = v_1;
    return Program(count, _e42);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two least_bad_buf3_(uint base_2, uint count_1, uint begin, S1_Number radius_2, S2_Two start, uint room) {
    S2_Two v_2 = S2_Two(S1_Number(0u, 0u), S1_Number(0u, 0u));
    S1_Number distance_ = S1_Number(0u, 0u);
    int k_3 = 0;
    uint made = 0u;
    int j_1 = 0;
    S2_Two point = S2_Two(S1_Number(0u, 0u), S1_Number(0u, 0u));
    v_2 = start;
    S1_Number _e8 = whole(0);
    distance_ = _e8;
    int k_end5_ = int(count_1);
    k_3 = int(begin);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e112 = k_3;
            k_3 = (_e112 + 1);
        }
        loop_init_4 = false;
        int _e13 = k_3;
        if ((_e13 < k_end5_)) {
        } else {
            break;
        }
        {
            int _e15 = k_3;
            Line _e18 = line_buf0_((base_2 + uint(_e15)));
            S1_Number _e19 = distance_;
            S2_Two _e22 = v_2;
            S2_Two _e23 = plane_op_sub(_e18.point, _e22);
            S1_Number _e24 = cross_(_e18.way, _e23);
            bool _e25 = op_less(_e19, _e24);
            if (!(_e25)) {
                continue;
            }
            made = 0u;
            int j_end6_ = k_3;
            j_1 = 0;
            bool loop_init_5 = true;
            while(true) {
                if (!loop_init_5) {
                    int _e91 = j_1;
                    j_1 = (_e91 + 1);
                }
                loop_init_5 = false;
                int _e32 = j_1;
                if ((_e32 < j_end6_)) {
                } else {
                    break;
                }
                {
                    int _e34 = j_1;
                    Line _e37 = line_buf0_((base_2 + uint(_e34)));
                    S1_Number _e40 = cross_(_e18.way, _e37.way);
                    S2_Two _e43 = plane_op_add(_e18.point, _e37.point);
                    S1_Number _e44 = half_();
                    S2_Two _e45 = plane_op_mul(_e43, _e44);
                    point = _e45;
                    S1_Number _e47 = small();
                    S1_Number _e48 = size(_e40);
                    bool _e49 = op_less(_e47, _e48);
                    if (_e49) {
                        S2_Two _e55 = plane_op_sub(_e18.point, _e37.point);
                        S1_Number _e56 = cross_(_e37.way, _e55);
                        S1_Number _e57 = op_div(_e56, _e40);
                        S2_Two _e58 = plane_op_mul(_e18.way, _e57);
                        S2_Two _e59 = plane_op_add(_e18.point, _e58);
                        point = _e59;
                    } else {
                        S1_Number _e61 = whole(0);
                        S1_Number _e64 = dot2_(_e18.way, _e37.way);
                        bool _e65 = op_less(_e61, _e64);
                        if (_e65) {
                            continue;
                        }
                    }
                    uint _e67 = made;
                    S2_Two _e72 = point;
                    uvec4 _e73 = _words(_e72);
                    b_lines[((room + _e67) * 2u)] = _e73;
                    uint _e75 = made;
                    S2_Two _e84 = plane_op_sub(_e37.way, _e18.way);
                    S2_Two _e85 = unit(_e84);
                    uvec4 _e86 = _words(_e85);
                    b_lines[(((room + _e75) * 2u) + 1u)] = _e86;
                    uint _e87 = made;
                    made = (_e87 + 1u);
                }
            }
            uint _e93 = made;
            S1_Number _e96 = op_neg(_e18.way.y);
            S2_Two _e99 = two(_e96, _e18.way.x);
            Program _e101 = solve_buf2_(room, _e93, radius_2, _e99, true);
            uint _e103 = made;
            if ((_e101.failed >= _e103)) {
                v_2 = _e101.v;
            }
            S2_Two _e108 = v_2;
            S2_Two _e109 = plane_op_sub(_e18.point, _e108);
            S1_Number _e110 = cross_(_e18.way, _e109);
            distance_ = _e110;
        }
    }
    S2_Two _e114 = v_2;
    return _e114;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    int j = 0;
    S1_Number share = S1_Number(0u, 0u);
    S2_Two v = S2_Two(S1_Number(0u, 0u), S1_Number(0u, 0u));
    Params params = b_params;
    uint i_3 = id.x;
    if ((i_3 >= params.info.x)) {
        return;
    }
    uint most = params.info.y;
    uint base_3 = ((i_3 * 2u) * most);
    uvec4 sizes = b_agents[((4u * i_3) + 2u)];
    uvec4 _e23 = b_agents[(4u * i_3)];
    S2_Two _e24 = from(_e23);
    uvec4 _e31 = b_agents[((4u * i_3) + 1u)];
    S2_Two _e32 = from(_e31);
    S1_Number _e35 = of(sizes.x, sizes.y);
    Agent own = Agent(_e24, _e32, _e35);
    S1_Number _e39 = of(sizes.z, sizes.w);
    S1_Number _e44 = of(params.horizon.x, params.horizon.y);
    S1_Number _e49 = of(params.horizon.z, params.horizon.w);
    uint _e55 = b_neighbours[(i_3 * (most + 1u))];
    uint count_2 = min(_e55, most);
    int j_end7_ = int(count_2);
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            int _e135 = j;
            j = (_e135 + 1);
        }
        loop_init_6 = false;
        int _e60 = j;
        if ((_e60 < j_end7_)) {
        } else {
            break;
        }
        {
            int _e68 = j;
            uint which = b_neighbours[(((i_3 * (most + 1u)) + 1u) + uint(_e68))];
            uint b_14 = (which & 2147483647u);
            uvec4 _e79 = b_agents[(4u * b_14)];
            S2_Two _e80 = from(_e79);
            uvec4 _e87 = b_agents[((4u * b_14) + 1u)];
            S2_Two _e88 = from(_e87);
            uint _e96 = b_agents[((4u * b_14) + 2u)].x;
            uint _e104 = b_agents[((4u * b_14) + 2u)].y;
            S1_Number _e105 = of(_e96, _e104);
            Agent other = Agent(_e80, _e88, _e105);
            S1_Number _e108 = whole(1);
            share = _e108;
            if ((which != b_14)) {
                S1_Number _e111 = half_();
                share = _e111;
            }
            S1_Number _e112 = share;
            Line _e113 = between(own, other, _e44, _e49, _e112);
            int _e115 = j;
            uvec4 _e122 = _words(_e113.point);
            b_lines[((base_3 + uint(_e115)) * 2u)] = _e122;
            int _e124 = j;
            uvec4 _e133 = _words(_e113.way);
            b_lines[(((base_3 + uint(_e124)) * 2u) + 1u)] = _e133;
        }
    }
    uvec4 _e143 = b_agents[((4u * i_3) + 3u)];
    S2_Two _e144 = from(_e143);
    Program _e146 = solve_buf2_(base_3, count_2, _e39, _e144, false);
    v = _e146.v;
    if ((_e146.failed < count_2)) {
        S2_Two _e152 = v;
        S2_Two _e154 = least_bad_buf3_(base_3, count_2, _e146.failed, _e39, _e152, (base_3 + most));
        v = _e154;
    }
    S2_Two _e159 = v;
    uvec4 _e160 = _words(_e159);
    b_out[(2u * i_3)] = _e160;
    b_out[((2u * i_3) + 1u)] = uvec4(_e146.failed, count_2, 0u, 0u);
    return;
}

)")};

inline Kernel velocities() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47}), 4};
}

} // namespace nemi::compute::orca
