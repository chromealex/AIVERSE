// Made by tools/fledge/shaders.py from corridor.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::corridor {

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
NEMI_MSL_SOURCE(R"(struct S1__Parts {
    S1_Number q;
    S1_Number r;
};

)"),
NEMI_MSL_SOURCE(R"(struct S3_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct Stop {
    bool reached;
    S1_Number t;
    uint rectangle;
    uint side;
    uint count;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 more;
    uint4 small;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_sub(S1_Number a, S1_Number b) {
    return _number(a.low - b.low, (a.high - b.high) - select(uint(0), uint(1), a.low < b.low));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two plane_op_sub(S2_Two a, S2_Two b) {
    return two(op_sub(a.x, b.x), op_sub(a.y, b.y));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number whole(int n) {
    return _number(uint(n) << 16, uint(n >> 16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number zero() {
    return whole(0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint none() {
    return uint(4294967295u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool op_less(S1_Number a, S1_Number b) {
    if (a.high != b.high) {
        return int(a.high) < int(b.high);
    }
    return a.low < b.low;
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
    return S1__Parts{q, r};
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_add(S1_Number a, S1_Number b) {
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
    return op_add(_up16(first.q), part.q);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two plane_op_add(S2_Two a, S2_Two b) {
    return two(op_add(a.x, b.x), op_add(a.y, b.y));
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
    S1_Number half_ = op_add(out, _number(uint(32768), uint(0)));
    top = top + select(uint(0), uint(1), _below(half_, out));
    return _number((half_.low >> 16) | (half_.high << 16), (half_.high >> 16) | (top << 16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two plane_op_mul(S2_Two a, S1_Number n) {
    return two(op_mul(a.x, n), op_mul(a.y, n));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool same(S1_Number a, S1_Number b) {
    return (a.low == b.low) && (a.high == b.high);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number within(S1_Number v, S1_Number low, S1_Number high) {
    S1_Number out = v;
    if (op_less(out, low)) {
        out = low;
    }
    if (op_less(high, out)) {
        out = high;
    }
    return out;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 _words(S2_Two a) {
    return uint4(a.x.low, a.x.high, a.y.low, a.y.high);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Stop walk_buf0(const device uint4* land, device uint* seen, uint start, S2_Two from_var, S2_Two to, uint portals, uint steps, uint seen_at, uint seen_room) {
    S2_Two d = plane_op_sub(to, from_var);
    S1_Number one = whole(1);
    uint at = start;
    Stop out = Stop{false, zero(), start, 0u, 1u};
    if (seen_room > 0u) {
        seen[seen_at] = start;
        seen[seen_at + 1u] = none();
    }
    for (int step_ = 0, step__end2 = int(steps); step_ < step__end2; step_++) {
        S2_Two low = from(land[3u * at]);
        S2_Two high = from(land[(3u * at) + 1u]);
        uint4 ways = land[(3u * at) + 2u];
        S1_Number tx = whole(2);
        S1_Number ty = whole(2);
        uint side_x = uint(0);
        uint side_y = uint(2);
        if (op_less(zero(), d.x)) {
            tx = op_div(op_sub(high.x, from_var.x), d.x);
            side_x = uint(1);
        } else if (op_less(d.x, zero())) {
            tx = op_div(op_sub(low.x, from_var.x), d.x);
        }
        if (op_less(zero(), d.y)) {
            ty = op_div(op_sub(high.y, from_var.y), d.y);
            side_y = uint(3);
        } else if (op_less(d.y, zero())) {
            ty = op_div(op_sub(low.y, from_var.y), d.y);
        }
        S1_Number t = tx;
        if (op_less(ty, tx)) {
            t = ty;
        }
        if (op_less(t, zero())) {
            t = zero();
        }
        out.rectangle = at;
        if (!op_less(t, one)) {
            out.reached = true;
            out.t = one;
            return out;
        }
        S2_Two p = plane_op_add(from_var, plane_op_mul(d, t));
        uint next = none();
        uint portal = none();
        for (int turn = 0, turn_end3 = 2; turn < turn_end3; turn++) {
            if ((turn == 1) && (!same(tx, ty))) {
                break;
            }
            bool by_x = (!op_less(ty, tx)) == (turn == 0);
            uint side = select(side_y, side_x, by_x);
            S1_Number along = within(p.x, low.x, high.x);
            if (by_x) {
                along = within(p.y, low.y, high.y);
            }
            out.side = side;
            for (int k = 0, k_end4 = int(ways.y); k < k_end4; k++) {
                uint4 way = land[portals + (2u * (ways.x + uint(k)))];
                if (way.x != side) {
                    continue;
                }
                S2_Two gap = from(land[(portals + (2u * (ways.x + uint(k)))) + 1u]);
                if ((!op_less(along, gap.x)) && (!op_less(gap.y, along))) {
                    next = way.y;
                    portal = uint(k);
                    break;
                }
            }
            if (next != none()) {
                break;
            }
        }
        if (next == none()) {
            out.t = t;
            return out;
        }
        at = next;
        if (out.count < seen_room) {
            seen[seen_at + (2u * out.count)] = at;
            seen[(seen_at + (2u * out.count)) + 1u] = portal;
        }
        out.count = out.count + 1u;
    }
    return out;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* land [[buffer(0)]], const device uint4* ways [[buffer(1)]], device uint4* out [[buffer(2)]], device uint* seen [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint4 way = ways[3u * i];
    S2_Two to = from(ways[(3u * i) + 2u]);
    Stop stop = walk_buf0(land, seen, way.x, from(ways[(3u * i) + 1u]), to, params.info.y, params.info.z, way.w, way.z);
    S2_Two end = to;
    if (!stop.reached) {
        S2_Two low = from(land[3u * stop.rectangle]);
        S2_Two high = from(land[(3u * stop.rectangle) + 1u]);
        end = two(within(to.x, low.x, high.x), within(to.y, low.y, high.y));
    }
    uint full = select(uint(0), uint(256), stop.count > way.z);
    out[3u * i] = uint4(select(uint(0), uint(1), stop.reached), stop.rectangle, stop.count, stop.side | full);
    S1_Number t = stop.t;
    out[(3u * i) + 1u] = uint4(t.low, t.high, 0u, 0u);
    out[(3u * i) + 2u] = _words(end);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two plane_op_div(S2_Two a, S1_Number n) {
    return two(op_div(a.x, n), op_div(a.y, n));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* land [[buffer(0)]], const device uint4* paths [[buffer(1)]], device uint4* out [[buffer(2)]], device uint* results [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint4 path = paths[i];
    uint room = params.more.y;
    uint portals = params.info.y;
    uint steps = params.info.z;
    S1_Number four = whole(4);
    uint n = path.z;
    if (n > room) {
        results[4u * i] = uint(0);
        results[(4u * i) + 1u] = uint(0);
        results[(4u * i) + 2u] = uint(0);
        results[(4u * i) + 3u] = uint(1);
        return;
    }
    for (int k = 0, k_end5 = int(n); k < k_end5; k++) {
        out[path.w + uint(k)] = paths[(params.more.x + path.y) + uint(k)];
    }
    uint full = uint(0);
    uint from_var = path.w;
    uint to = path.w + room;
    for (int round_ = 0, round__end6 = int(params.info.w); round_ < round__end6; round_++) {
        if (n <= 2u) {
            break;
        }
        out[to] = out[from_var];
        uint m = uint(1);
        uint rectangle = path.x;
        bool good = true;
        for (int k = 1, k_end7 = (int(n) - 1); k < k_end7; k++) {
            uint at = from_var + uint(k);
            S2_Two point = from(out[at]);
            S2_Two a = plane_op_add(point, plane_op_div(plane_op_sub(from(out[at - 1u]), point), four));
            S2_Two b = plane_op_add(point, plane_op_div(plane_op_sub(from(out[at + 1u]), point), four));
            Stop first = walk_buf0(land, results, rectangle, from(out[(to + m) - 1u]), a, portals, steps, uint(0), uint(0));
            if (first.reached) {
                if ((m + 2u) > room) {
                    full = uint(1);
                    good = false;
                    break;
                }
                out[to + m] = _words(a);
                Stop second = walk_buf0(land, results, first.rectangle, a, b, portals, steps, uint(0), uint(0));
                if (second.reached) {
                    rectangle = second.rectangle;
                    out[(to + m) + 1u] = _words(b);
                    m = m + 2u;
                    continue;
                }
            }
            Stop whole_var = walk_buf0(land, results, rectangle, from(out[(to + m) - 1u]), point, portals, steps, uint(0), uint(0));
            if (whole_var.reached) {
                rectangle = whole_var.rectangle;
            } else {
                good = false;
            }
            if ((m + 1u) > room) {
                full = uint(1);
                good = false;
                break;
            }
            out[to + m] = _words(point);
            m = m + 1u;
            if (!good) {
                break;
            }
        }
        if (!good) {
            break;
        }
        uint4 last = out[(from_var + n) - 1u];
        if (!walk_buf0(land, results, rectangle, from(out[(to + m) - 1u]), from(last), portals, steps, uint(0), uint(0)).reached) {
            break;
        }
        if ((m + 1u) > room) {
            full = uint(1);
            break;
        }
        out[to + m] = last;
        n = m + 1u;
        uint other = from_var;
        from_var = to;
        to = other;
    }
    results[4u * i] = n;
    results[(4u * i) + 1u] = select(uint(1), uint(0), from_var == path.w);
    results[(4u * i) + 2u] = uint(1);
    results[(4u * i) + 3u] = full;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number dot2(S2_Two a, S2_Two b) {
    return op_add(op_mul(a.x, b.x), op_mul(a.y, b.y));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number length2(S2_Two a) {
    return root(dot2(a, a));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two unit(S2_Two a) {
    S1_Number l = length2(a);
    if (op_less(zero(), l)) {
        return plane_op_div(a, l);
    }
    return two(zero(), zero());
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* people [[buffer(0)]], const device uint* near [[buffer(1)]], device uint4* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    S1_Number time = of(params.more.z, params.more.w);
    S2_Two place = from(people[8u * i]);
    S2_Two speed = from(people[(8u * i) + 1u]);
    S2_Two corner = from(people[(8u * i) + 2u]);
    S2_Two after = from(people[(8u * i) + 3u]);
    uint4 state = people[(8u * i) + 4u];
    S2_Two most = from(people[(8u * i) + 5u]);
    S2_Two ranges = from(people[(8u * i) + 6u]);
    S1_Number push = from(people[(8u * i) + 7u]).x;
    S2_Two way = two(zero(), zero());
    if (state.x == 1u) {
        way = unit(plane_op_sub(corner, place));
    } else if (state.x > 1u) {
        S2_Two a = plane_op_sub(corner, place);
        S2_Two b = plane_op_sub(after, place);
        S1_Number l = length2(b);
        if (op_less(of(params.small.x, params.small.y), l)) {
            b = plane_op_div(b, l);
        }
        way = unit(plane_op_sub(a, plane_op_mul(b, op_div(length2(a), whole(2)))));
    }
    S1_Number fast_ = most.x;
    if (((state.x > 0u) && (state.y != 0u)) && op_less(zero(), ranges.x)) {
        S2_Two last = corner;
        if (state.x == 2u) {
            last = after;
        }
        S1_Number left = length2(plane_op_sub(last, place));
        if (op_less(left, ranges.x)) {
            fast_ = op_mul(most.x, op_div(left, ranges.x));
        }
    }
    S2_Two wanted = plane_op_mul(way, fast_);
    if (op_less(zero(), ranges.y) && op_less(zero(), push)) {
        S2_Two away = two(zero(), zero());
        S1_Number count = zero();
        S1_Number reach = op_mul(ranges.y, ranges.y);
        for (int k = int(near[i]), k_end3 = int(near[i + 1u]); k < k_end3; k++) {
            S2_Two v = plane_op_sub(place, from(people[8u * near[params.small.z + uint(k)]]));
            S1_Number dd = dot2(v, v);
            if ((!op_less(zero(), dd)) || op_less(reach, dd)) {
                continue;
            }
            S1_Number d = root(dd);
            S1_Number part = op_div(d, ranges.y);
            S1_Number weight = op_mul(push, op_sub(whole(1), op_mul(part, part)));
            away = plane_op_add(away, plane_op_mul(v, op_div(weight, d)));
            count = op_add(count, whole(1));
        }
        if (op_less(zero(), count)) {
            S2_Two v = plane_op_add(wanted, plane_op_div(away, count));
            S1_Number have = dot2(v, v);
            S1_Number limit = op_mul(most.x, most.x);
            wanted = v;
            if (op_less(limit, have) && op_less(zero(), have)) {
                wanted = plane_op_mul(v, op_div(limit, have));
            }
        }
    }
    S2_Two change = plane_op_sub(wanted, speed);
    S1_Number size_ = length2(change);
    S1_Number pull = op_mul(most.y, time);
    if (op_less(pull, size_) && op_less(zero(), size_)) {
        change = plane_op_mul(change, op_div(pull, size_));
    }
    speed = plane_op_add(speed, change);
    place = plane_op_add(place, plane_op_mul(speed, time));
    out[2u * i] = _words(place);
    out[(2u * i) + 1u] = _words(speed);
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
struct S1_Parts {
    S1_Number q;
    S1_Number r;
};
struct S3_Wide {
    uint low;
    uint high;
};
struct Stop {
    bool reached;
    S1_Number t;
    uint rectangle;
    uint side;
    uint count;
};
struct Params {
    uvec4 info;
    uvec4 more;
    uvec4 small;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec4 b_land[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec4 b_ways[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uvec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_seen[]; };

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
NEMI_COMPUTE_GLSL(R"(S1_Number op_sub(S1_Number a, S1_Number b_1) {
    S1_Number _e15 = _number((a.low - b_1.low), ((a.high - b_1.high) - ((a.low < b_1.low) ? 1u : 0u)));
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two plane_op_sub(S2_Two a_1, S2_Two b_2) {
    S1_Number _e4 = op_sub(a_1.x, b_2.x);
    S1_Number _e7 = op_sub(a_1.y, b_2.y);
    S2_Two _e8 = two(_e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number whole(int n_1) {
    S1_Number _e7 = _number((uint(n_1) << 16u), uint((n_1 >> 16u)));
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number zero() {
    S1_Number _e1 = whole(0);
    return _e1;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint none() {
    return 4294967295u;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Number a_2, S1_Number b_3) {
    if ((a_2.high != b_3.high)) {
        return (int(a_2.high) < int(b_3.high));
    }
    return (a_2.low < b_3.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _zero(S1_Number a_3) {
    return ((a_3.low | a_3.high) == 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _negative(S1_Number a_4) {
    return (int(a_4.high) < 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _below(S1_Number a_5, S1_Number b_4) {
    if ((a_5.high != b_4.high)) {
        return (a_5.high < b_4.high);
    }
    return (a_5.low < b_4.low);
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
                bit = ((n_2.high >> uint(uint((b_12 - 32)))) & 1u);
            } else {
                bit = ((n_2.low >> uint(uint(b_12))) & 1u);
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
                if ((b_12 >= 32)) {
                    uint _e60 = q.low;
                    uint _e62 = q.high;
                    S1_Number _e70 = _number(_e60, (_e62 | (1u << uint(uint((b_12 - 32))))));
                    q = _e70;
                } else {
                    uint _e72 = q.low;
                    uint _e79 = q.high;
                    S1_Number _e80 = _number((_e72 | (1u << uint(uint(b_12)))), _e79);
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
NEMI_COMPUTE_GLSL(R"(S1_Number op_neg(S1_Number a_6) {
    S1_Number _e3 = _number(0u, 0u);
    S1_Number _e4 = op_sub(_e3, a_6);
    return _e4;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _size(S1_Number a_7) {
    bool _e1 = _negative(a_7);
    if (_e1) {
        S1_Number _e2 = op_neg(a_7);
        return _e2;
    }
    return a_7;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Parts _divide_signed(S1_Number a_8, S1_Number b_5) {
    S1_Number q_1 = S1_Number(0u, 0u);
    S1_Number r_1 = S1_Number(0u, 0u);
    S1_Number _e2 = _size(a_8);
    S1_Number _e3 = _size(b_5);
    S1_Parts _e4 = _divide(_e2, _e3);
    q_1 = _e4.q;
    r_1 = _e4.r;
    bool _e9 = _negative(a_8);
    bool _e10 = _negative(b_5);
    if ((_e9 != _e10)) {
        S1_Number _e12 = q_1;
        S1_Number _e13 = op_neg(_e12);
        q_1 = _e13;
    }
    bool _e14 = _negative(a_8);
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
NEMI_COMPUTE_GLSL(R"(S1_Number _up16_(S1_Number a_9) {
    S1_Number _e11 = _number((a_9.low << 16u), ((a_9.high << 16u) | (a_9.low >> 16u)));
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_add(S1_Number a_10, S1_Number b_6) {
    uint low_3 = (a_10.low + b_6.low);
    S1_Number _e14 = _number(low_3, ((a_10.high + b_6.high) + ((low_3 < a_10.low) ? 1u : 0u)));
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_div(S1_Number a_11, S1_Number b_7) {
    bool _e2 = _zero(b_7);
    if (_e2) {
        bool _e3 = _negative(a_11);
        if (_e3) {
            S1_Number _e6 = _number(0u, 2147483648u);
            return _e6;
        }
        S1_Number _e9 = _number(4294967295u, 2147483647u);
        return _e9;
    }
    S1_Parts _e10 = _divide_signed(a_11, b_7);
    S1_Number _e12 = _up16_(_e10.r);
    S1_Parts _e13 = _divide_signed(_e12, b_7);
    S1_Number _e15 = _up16_(_e10.q);
    S1_Number _e17 = op_add(_e15, _e13.q);
    return _e17;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two plane_op_add(S2_Two a_12, S2_Two b_8) {
    S1_Number _e4 = op_add(a_12.x, b_8.x);
    S1_Number _e7 = op_add(a_12.y, b_8.y);
    S2_Two _e8 = two(_e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide product_u32_(uint a_13, uint b_9) {
    uint a0_ = (a_13 & 65535u);
    uint a1_ = (a_13 >> 16u);
    uint b0_ = (b_9 & 65535u);
    uint b1_ = (b_9 >> 16u);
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
NEMI_COMPUTE_GLSL(R"(S1_Number op_mul(S1_Number a_14, S1_Number b_10) {
    uint r1_ = 0u;
    S1_Number out_ = S1_Number(0u, 0u);
    uint top = 0u;
    S1_Number _e2 = _size(a_14);
    S1_Number _e3 = _size(b_10);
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
    bool _e39 = _negative(a_14);
    bool _e40 = _negative(b_10);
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
NEMI_COMPUTE_GLSL(R"(S2_Two plane_op_mul(S2_Two a_15, S1_Number n_3) {
    S1_Number _e3 = op_mul(a_15.x, n_3);
    S1_Number _e5 = op_mul(a_15.y, n_3);
    S2_Two _e6 = two(_e3, _e5);
    return _e6;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number within(S1_Number v, S1_Number low_2, S1_Number high_2) {
    S1_Number out_1 = S1_Number(0u, 0u);
    out_1 = v;
    S1_Number _e4 = out_1;
    bool _e5 = op_less(_e4, low_2);
    if (_e5) {
        out_1 = low_2;
    }
    S1_Number _e6 = out_1;
    bool _e7 = op_less(high_2, _e6);
    if (_e7) {
        out_1 = high_2;
    }
    S1_Number _e8 = out_1;
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 _words(S2_Two a_16) {
    return uvec4(a_16.x.low, a_16.x.high, a_16.y.low, a_16.y.high);
}

)"),
NEMI_COMPUTE_GLSL(R"(Stop walk_buf0_(uint start, S2_Two from_var_1, S2_Two to_1, uint portals, uint steps, uint seen_at, uint seen_room) {
    uint at = 0u;
    Stop out_2 = Stop(false, S1_Number(0u, 0u), 0u, 0u, 0u);
    int step_ = 0;
    S1_Number tx = S1_Number(0u, 0u);
    S1_Number ty = S1_Number(0u, 0u);
    uint side_x = 0u;
    uint side_y = 0u;
    S1_Number t = S1_Number(0u, 0u);
    uint next = 0u;
    uint portal = 0u;
    int turn = 0;
    bool local_5 = false;
    S1_Number along = S1_Number(0u, 0u);
    int k_3 = 0;
    bool local_6 = false;
    S2_Two _e7 = plane_op_sub(to_1, from_var_1);
    S1_Number _e9 = whole(1);
    at = start;
    S1_Number _e12 = zero();
    out_2 = Stop(false, _e12, start, 0u, 1u);
    if ((seen_room > 0u)) {
        b_seen[seen_at] = start;
        uint _e25 = none();
        b_seen[(seen_at + 1u)] = _e25;
    }
    int step_end2_ = int(steps);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e257 = step_;
            step_ = (_e257 + 1);
        }
        loop_init_1 = false;
        int _e29 = step_;
        if ((_e29 < step_end2_)) {
        } else {
            break;
        }
        {
            uint _e33 = at;
            uvec4 _e36 = b_land[(3u * _e33)];
            S2_Two _e37 = from(_e36);
            uint _e40 = at;
            uvec4 _e45 = b_land[((3u * _e40) + 1u)];
            S2_Two _e46 = from(_e45);
            uint _e49 = at;
            uvec4 ways = b_land[((3u * _e49) + 2u)];
            S1_Number _e56 = whole(2);
            tx = _e56;
            S1_Number _e59 = whole(2);
            ty = _e59;
            side_x = 0u;
            side_y = 2u;
            S1_Number _e65 = zero();
            bool _e67 = op_less(_e65, _e7.x);
            if (_e67) {
                S1_Number _e70 = op_sub(_e46.x, from_var_1.x);
                S1_Number _e72 = op_div(_e70, _e7.x);
                tx = _e72;
                side_x = 1u;
            } else {
                S1_Number _e75 = zero();
                bool _e76 = op_less(_e7.x, _e75);
                if (_e76) {
                    S1_Number _e79 = op_sub(_e37.x, from_var_1.x);
                    S1_Number _e81 = op_div(_e79, _e7.x);
                    tx = _e81;
                }
            }
            S1_Number _e82 = zero();
            bool _e84 = op_less(_e82, _e7.y);
            if (_e84) {
                S1_Number _e87 = op_sub(_e46.y, from_var_1.y);
                S1_Number _e89 = op_div(_e87, _e7.y);
                ty = _e89;
                side_y = 3u;
            } else {
                S1_Number _e92 = zero();
                bool _e93 = op_less(_e7.y, _e92);
                if (_e93) {
                    S1_Number _e96 = op_sub(_e37.y, from_var_1.y);
                    S1_Number _e98 = op_div(_e96, _e7.y);
                    ty = _e98;
                }
            }
            S1_Number _e99 = tx;
            t = _e99;
            S1_Number _e101 = ty;
            S1_Number _e102 = tx;
            bool _e103 = op_less(_e101, _e102);
            if (_e103) {
                S1_Number _e104 = ty;
                t = _e104;
            }
            S1_Number _e105 = t;
            S1_Number _e106 = zero();
            bool _e107 = op_less(_e105, _e106);
            if (_e107) {
                S1_Number _e108 = zero();
                t = _e108;
            }
            uint _e110 = at;
            out_2.rectangle = _e110;
            S1_Number _e111 = t;
            bool _e112 = op_less(_e111, _e9);
            if (!(_e112)) {
                out_2.reached = true;
                out_2.t = _e9;
                Stop _e117 = out_2;
                return _e117;
            }
            S1_Number _e118 = t;
            S2_Two _e119 = plane_op_mul(_e7, _e118);
            S2_Two _e120 = plane_op_add(from_var_1, _e119);
            uint _e121 = none();
            next = _e121;
            uint _e123 = none();
            portal = _e123;
            turn = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e221 = turn;
                    turn = (_e221 + 1);
                }
                loop_init_2 = false;
                int _e128 = turn;
                if ((_e128 < 2)) {
                } else {
                    break;
                }
                {
                    S1_Number a_4_ = tx;
                    S1_Number b_5_ = ty;
                    int _e132 = turn;
                    if ((_e132 == 1)) {
                        local_5 = !(((a_4_.low == b_5_.low) && (a_4_.high == b_5_.high)));
                    } else {
                        local_5 = false;
                    }
                    bool _e146 = local_5;
                    if (_e146) {
                        break;
                    }
                    S1_Number _e147 = ty;
                    S1_Number _e148 = tx;
                    bool _e149 = op_less(_e147, _e148);
                    int _e151 = turn;
                    bool by_x = (!(_e149) == (_e151 == 0));
                    uint _e155 = side_y;
                    uint _e156 = side_x;
                    uint side = (by_x ? _e156 : _e155);
                    S1_Number _e161 = within(_e120.x, _e37.x, _e46.x);
                    along = _e161;
                    if (by_x) {
                        S1_Number _e166 = within(_e120.y, _e37.y, _e46.y);
                        along = _e166;
                    }
                    out_2.side = side;
                    int k_end6_ = int(ways.y);
                    k_3 = 0;
                    bool loop_init_3 = true;
                    while(true) {
                        if (!loop_init_3) {
                            int _e215 = k_3;
                            k_3 = (_e215 + 1);
                        }
                        loop_init_3 = false;
                        int _e172 = k_3;
                        if ((_e172 < k_end6_)) {
                        } else {
                            break;
                        }
                        {
                            int _e177 = k_3;
                            uvec4 way_1 = b_land[(portals + (2u * (ways.x + uint(_e177))))];
                            if ((way_1.x != side)) {
                                continue;
                            }
                            int _e189 = k_3;
                            uvec4 _e197 = b_land[((portals + (2u * (ways.x + uint(_e189)))) + 1u)];
                            S2_Two _e198 = from(_e197);
                            S1_Number _e199 = along;
                            bool _e201 = op_less(_e199, _e198.x);
                            if (!(_e201)) {
                                S1_Number _e206 = along;
                                bool _e207 = op_less(_e198.y, _e206);
                                local_6 = !(_e207);
                            } else {
                                local_6 = false;
                            }
                            bool _e210 = local_6;
                            if (_e210) {
                                next = way_1.y;
                                int _e212 = k_3;
                                portal = uint(_e212);
                                break;
                            }
                        }
                    }
                    uint _e217 = next;
                    uint _e218 = none();
                    if ((_e217 != _e218)) {
                        break;
                    }
                }
            }
            uint _e223 = next;
            uint _e224 = none();
            if ((_e223 == _e224)) {
                S1_Number _e227 = t;
                out_2.t = _e227;
                Stop _e228 = out_2;
                return _e228;
            }
            uint _e229 = next;
            at = _e229;
            uint _e231 = out_2.count;
            if ((_e231 < seen_room)) {
                uint _e236 = out_2.count;
                uint _e240 = at;
                b_seen[(seen_at + (2u * _e236))] = _e240;
                uint _e244 = out_2.count;
                uint _e250 = portal;
                b_seen[((seen_at + (2u * _e244)) + 1u)] = _e250;
            }
            uint _e253 = out_2.count;
            out_2.count = (_e253 + 1u);
        }
    }
    Stop _e259 = out_2;
    return _e259;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    S2_Two end = S2_Two(S1_Number(0u, 0u), S1_Number(0u, 0u));
    Params params = b_params;
    uint i_2 = id.x;
    if ((i_2 >= params.info.x)) {
        return;
    }
    uvec4 way_2 = b_ways[(3u * i_2)];
    uvec4 _e18 = b_ways[((3u * i_2) + 2u)];
    S2_Two _e19 = from(_e18);
    uvec4 _e27 = b_ways[((3u * i_2) + 1u)];
    S2_Two _e28 = from(_e27);
    Stop _e35 = walk_buf0_(way_2.x, _e28, _e19, params.info.y, params.info.z, way_2.w, way_2.z);
    end = _e19;
    if (!(_e35.reached)) {
        uvec4 _e44 = b_land[(3u * _e35.rectangle)];
        S2_Two _e45 = from(_e44);
        uvec4 _e53 = b_land[((3u * _e35.rectangle) + 1u)];
        S2_Two _e54 = from(_e53);
        S1_Number _e58 = within(_e19.x, _e45.x, _e54.x);
        S1_Number _e62 = within(_e19.y, _e45.y, _e54.y);
        S2_Two _e63 = two(_e58, _e62);
        end = _e63;
    }
    uint full_1 = ((_e35.count > way_2.z) ? 256u : 0u);
    b_out[(3u * i_2)] = uvec4((_e35.reached ? 1u : 0u), _e35.rectangle, _e35.count, (_e35.side | full_1));
    S1_Number t_2 = _e35.t;
    b_out[((3u * i_2) + 1u)] = uvec4(t_2.low, t_2.high, 0u, 0u);
    S2_Two _e101 = end;
    uvec4 _e102 = _words(_e101);
    b_out[((3u * i_2) + 2u)] = _e102;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec4 b_paths[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two plane_op_div(S2_Two a_17, S1_Number n_4) {
    S1_Number _e3 = op_div(a_17.x, n_4);
    S1_Number _e5 = op_div(a_17.y, n_4);
    S2_Two _e6 = two(_e3, _e5);
    return _e6;
}

)"),
NEMI_COMPUTE_GLSL(R"(Stop walk_buf0_res(uint start_1, S2_Two from_var_2, S2_Two to_2, uint portals_1, uint steps_1, uint seen_at_1, uint seen_room_1) {
    uint at_1 = 0u;
    Stop out_3 = Stop(false, S1_Number(0u, 0u), 0u, 0u, 0u);
    int step_1 = 0;
    S1_Number tx_1 = S1_Number(0u, 0u);
    S1_Number ty_1 = S1_Number(0u, 0u);
    uint side_x_1 = 0u;
    uint side_y_1 = 0u;
    S1_Number t_1 = S1_Number(0u, 0u);
    uint next_1 = 0u;
    uint portal_1 = 0u;
    int turn_1 = 0;
    bool local_7 = false;
    S1_Number along_1 = S1_Number(0u, 0u);
    int k_4 = 0;
    bool local_8 = false;
    S2_Two _e7 = plane_op_sub(to_2, from_var_2);
    S1_Number _e9 = whole(1);
    at_1 = start_1;
    S1_Number _e12 = zero();
    out_3 = Stop(false, _e12, start_1, 0u, 1u);
    if ((seen_room_1 > 0u)) {
        b_results[seen_at_1] = start_1;
        uint _e25 = none();
        b_results[(seen_at_1 + 1u)] = _e25;
    }
    int step_end7_ = int(steps_1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e257 = step_1;
            step_1 = (_e257 + 1);
        }
        loop_init_1 = false;
        int _e29 = step_1;
        if ((_e29 < step_end7_)) {
        } else {
            break;
        }
        {
            uint _e33 = at_1;
            uvec4 _e36 = b_land[(3u * _e33)];
            S2_Two _e37 = from(_e36);
            uint _e40 = at_1;
            uvec4 _e45 = b_land[((3u * _e40) + 1u)];
            S2_Two _e46 = from(_e45);
            uint _e49 = at_1;
            uvec4 ways = b_land[((3u * _e49) + 2u)];
            S1_Number _e56 = whole(2);
            tx_1 = _e56;
            S1_Number _e59 = whole(2);
            ty_1 = _e59;
            side_x_1 = 0u;
            side_y_1 = 2u;
            S1_Number _e65 = zero();
            bool _e67 = op_less(_e65, _e7.x);
            if (_e67) {
                S1_Number _e70 = op_sub(_e46.x, from_var_2.x);
                S1_Number _e72 = op_div(_e70, _e7.x);
                tx_1 = _e72;
                side_x_1 = 1u;
            } else {
                S1_Number _e75 = zero();
                bool _e76 = op_less(_e7.x, _e75);
                if (_e76) {
                    S1_Number _e79 = op_sub(_e37.x, from_var_2.x);
                    S1_Number _e81 = op_div(_e79, _e7.x);
                    tx_1 = _e81;
                }
            }
            S1_Number _e82 = zero();
            bool _e84 = op_less(_e82, _e7.y);
            if (_e84) {
                S1_Number _e87 = op_sub(_e46.y, from_var_2.y);
                S1_Number _e89 = op_div(_e87, _e7.y);
                ty_1 = _e89;
                side_y_1 = 3u;
            } else {
                S1_Number _e92 = zero();
                bool _e93 = op_less(_e7.y, _e92);
                if (_e93) {
                    S1_Number _e96 = op_sub(_e37.y, from_var_2.y);
                    S1_Number _e98 = op_div(_e96, _e7.y);
                    ty_1 = _e98;
                }
            }
            S1_Number _e99 = tx_1;
            t_1 = _e99;
            S1_Number _e101 = ty_1;
            S1_Number _e102 = tx_1;
            bool _e103 = op_less(_e101, _e102);
            if (_e103) {
                S1_Number _e104 = ty_1;
                t_1 = _e104;
            }
            S1_Number _e105 = t_1;
            S1_Number _e106 = zero();
            bool _e107 = op_less(_e105, _e106);
            if (_e107) {
                S1_Number _e108 = zero();
                t_1 = _e108;
            }
            uint _e110 = at_1;
            out_3.rectangle = _e110;
            S1_Number _e111 = t_1;
            bool _e112 = op_less(_e111, _e9);
            if (!(_e112)) {
                out_3.reached = true;
                out_3.t = _e9;
                Stop _e117 = out_3;
                return _e117;
            }
            S1_Number _e118 = t_1;
            S2_Two _e119 = plane_op_mul(_e7, _e118);
            S2_Two _e120 = plane_op_add(from_var_2, _e119);
            uint _e121 = none();
            next_1 = _e121;
            uint _e123 = none();
            portal_1 = _e123;
            turn_1 = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e221 = turn_1;
                    turn_1 = (_e221 + 1);
                }
                loop_init_2 = false;
                int _e128 = turn_1;
                if ((_e128 < 2)) {
                } else {
                    break;
                }
                {
                    S1_Number a_9_ = tx_1;
                    S1_Number b_10_ = ty_1;
                    int _e132 = turn_1;
                    if ((_e132 == 1)) {
                        local_7 = !(((a_9_.low == b_10_.low) && (a_9_.high == b_10_.high)));
                    } else {
                        local_7 = false;
                    }
                    bool _e146 = local_7;
                    if (_e146) {
                        break;
                    }
                    S1_Number _e147 = ty_1;
                    S1_Number _e148 = tx_1;
                    bool _e149 = op_less(_e147, _e148);
                    int _e151 = turn_1;
                    bool by_x = (!(_e149) == (_e151 == 0));
                    uint _e155 = side_y_1;
                    uint _e156 = side_x_1;
                    uint side = (by_x ? _e156 : _e155);
                    S1_Number _e161 = within(_e120.x, _e37.x, _e46.x);
                    along_1 = _e161;
                    if (by_x) {
                        S1_Number _e166 = within(_e120.y, _e37.y, _e46.y);
                        along_1 = _e166;
                    }
                    out_3.side = side;
                    int k_end11_ = int(ways.y);
                    k_4 = 0;
                    bool loop_init_3 = true;
                    while(true) {
                        if (!loop_init_3) {
                            int _e215 = k_4;
                            k_4 = (_e215 + 1);
                        }
                        loop_init_3 = false;
                        int _e172 = k_4;
                        if ((_e172 < k_end11_)) {
                        } else {
                            break;
                        }
                        {
                            int _e177 = k_4;
                            uvec4 way_1 = b_land[(portals_1 + (2u * (ways.x + uint(_e177))))];
                            if ((way_1.x != side)) {
                                continue;
                            }
                            int _e189 = k_4;
                            uvec4 _e197 = b_land[((portals_1 + (2u * (ways.x + uint(_e189)))) + 1u)];
                            S2_Two _e198 = from(_e197);
                            S1_Number _e199 = along_1;
                            bool _e201 = op_less(_e199, _e198.x);
                            if (!(_e201)) {
                                S1_Number _e206 = along_1;
                                bool _e207 = op_less(_e198.y, _e206);
                                local_8 = !(_e207);
                            } else {
                                local_8 = false;
                            }
                            bool _e210 = local_8;
                            if (_e210) {
                                next_1 = way_1.y;
                                int _e212 = k_4;
                                portal_1 = uint(_e212);
                                break;
                            }
                        }
                    }
                    uint _e217 = next_1;
                    uint _e218 = none();
                    if ((_e217 != _e218)) {
                        break;
                    }
                }
            }
            uint _e223 = next_1;
            uint _e224 = none();
            if ((_e223 == _e224)) {
                S1_Number _e227 = t_1;
                out_3.t = _e227;
                Stop _e228 = out_3;
                return _e228;
            }
            uint _e229 = next_1;
            at_1 = _e229;
            uint _e231 = out_3.count;
            if ((_e231 < seen_room_1)) {
                uint _e236 = out_3.count;
                uint _e240 = at_1;
                b_results[(seen_at_1 + (2u * _e236))] = _e240;
                uint _e244 = out_3.count;
                uint _e250 = portal_1;
                b_results[((seen_at_1 + (2u * _e244)) + 1u)] = _e250;
            }
            uint _e253 = out_3.count;
            out_3.count = (_e253 + 1u);
        }
    }
    Stop _e259 = out_3;
    return _e259;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint n = 0u;
    int k = 0;
    uint full = 0u;
    uint from_var = 0u;
    uint to = 0u;
    int round_ = 0;
    uint m = 0u;
    uint rectangle = 0u;
    bool good = false;
    int k_1 = 0;
    Params params = b_params;
    uint i_2 = id_1.x;
    if ((i_2 >= params.info.x)) {
        return;
    }
    uvec4 path = b_paths[i_2];
    uint room = params.more.y;
    uint portals_2 = params.info.y;
    uint steps_2 = params.info.z;
    S1_Number _e17 = whole(4);
    n = path.z;
    uint _e20 = n;
    if ((_e20 > room)) {
        b_results[(4u * i_2)] = 0u;
        b_results[((4u * i_2) + 1u)] = 0u;
        b_results[((4u * i_2) + 2u)] = 0u;
        b_results[((4u * i_2) + 3u)] = 1u;
        return;
    }
    uint _e48 = n;
    int k_end12_ = int(_e48);
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e71 = k;
            k = (_e71 + 1);
        }
        loop_init_5 = false;
        int _e52 = k;
        if ((_e52 < k_end12_)) {
        } else {
            break;
        }
        {
            int _e56 = k;
            int _e65 = k;
            uvec4 _e69 = b_paths[((params.more.x + path.y) + uint(_e65))];
            b_out[(path.w + uint(_e56))] = _e69;
        }
    }
    from_var = path.w;
    to = (path.w + room);
    int round_end13_ = int(params.info.w);
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            int _e258 = round_;
            round_ = (_e258 + 1);
        }
        loop_init_6 = false;
        int _e85 = round_;
        if ((_e85 < round_end13_)) {
        } else {
            break;
        }
        {
            uint _e87 = n;
            if ((_e87 <= 2u)) {
                break;
            }
            uint _e91 = to;
            uint _e94 = from_var;
            uvec4 _e96 = b_out[_e94];
            b_out[_e91] = _e96;
            m = 1u;
            rectangle = path.x;
            good = true;
            uint _e103 = n;
            int k_end14_ = (int(_e103) - 1);
            k_1 = 1;
            bool loop_init_7 = true;
            while(true) {
                if (!loop_init_7) {
                    int _e214 = k_1;
                    k_1 = (_e214 + 1);
                }
                loop_init_7 = false;
                int _e109 = k_1;
                if ((_e109 < k_end14_)) {
                } else {
                    break;
                }
                {
                    uint _e111 = from_var;
                    int _e112 = k_1;
                    uint at_2 = (_e111 + uint(_e112));
                    uvec4 _e117 = b_out[at_2];
                    S2_Two _e118 = from(_e117);
                    uvec4 _e123 = b_out[(at_2 - 1u)];
                    S2_Two _e124 = from(_e123);
                    S2_Two _e125 = plane_op_sub(_e124, _e118);
                    S2_Two _e126 = plane_op_div(_e125, _e17);
                    S2_Two _e127 = plane_op_add(_e118, _e126);
                    uvec4 _e132 = b_out[(at_2 + 1u)];
                    S2_Two _e133 = from(_e132);
                    S2_Two _e134 = plane_op_sub(_e133, _e118);
                    S2_Two _e135 = plane_op_div(_e134, _e17);
                    S2_Two _e136 = plane_op_add(_e118, _e135);
                    uint _e137 = rectangle;
                    uint _e139 = to;
                    uint _e140 = m;
                    uvec4 _e145 = b_out[((_e139 + _e140) - 1u)];
                    S2_Two _e146 = from(_e145);
                    Stop _e149 = walk_buf0_res(_e137, _e146, _e127, portals_2, steps_2, 0u, 0u);
                    if (_e149.reached) {
                        uint _e151 = m;
                        if (((_e151 + 2u) > room)) {
                            full = 1u;
                            good = false;
                            break;
                        }
                        uint _e158 = to;
                        uint _e159 = m;
                        uvec4 _e162 = _words(_e127);
                        b_out[(_e158 + _e159)] = _e162;
                        Stop _e166 = walk_buf0_res(_e149.rectangle, _e127, _e136, portals_2, steps_2, 0u, 0u);
                        if (_e166.reached) {
                            rectangle = _e166.rectangle;
                            uint _e170 = to;
                            uint _e171 = m;
                            uvec4 _e176 = _words(_e136);
                            b_out[((_e170 + _e171) + 1u)] = _e176;
                            uint _e177 = m;
                            m = (_e177 + 2u);
                            continue;
                        }
                    }
                    uint _e180 = rectangle;
                    uint _e182 = to;
                    uint _e183 = m;
                    uvec4 _e188 = b_out[((_e182 + _e183) - 1u)];
                    S2_Two _e189 = from(_e188);
                    Stop _e192 = walk_buf0_res(_e180, _e189, _e118, portals_2, steps_2, 0u, 0u);
                    if (_e192.reached) {
                        rectangle = _e192.rectangle;
                    } else {
                        good = false;
                    }
                    uint _e196 = m;
                    if (((_e196 + 1u) > room)) {
                        full = 1u;
                        good = false;
                        break;
                    }
                    uint _e203 = to;
                    uint _e204 = m;
                    uvec4 _e207 = _words(_e118);
                    b_out[(_e203 + _e204)] = _e207;
                    uint _e208 = m;
                    m = (_e208 + 1u);
                    bool _e211 = good;
                    if (!(_e211)) {
                        break;
                    }
                }
            }
            bool _e216 = good;
            if (!(_e216)) {
                break;
            }
            uint _e219 = from_var;
            uint _e220 = n;
            uvec4 last_1 = b_out[((_e219 + _e220) - 1u)];
            uint _e226 = rectangle;
            uint _e228 = to;
            uint _e229 = m;
            uvec4 _e234 = b_out[((_e228 + _e229) - 1u)];
            S2_Two _e235 = from(_e234);
            S2_Two _e236 = from(last_1);
            Stop _e239 = walk_buf0_res(_e226, _e235, _e236, portals_2, steps_2, 0u, 0u);
            if (!(_e239.reached)) {
                break;
            }
            uint _e242 = m;
            if (((_e242 + 1u) > room)) {
                full = 1u;
                break;
            }
            uint _e248 = to;
            uint _e249 = m;
            b_out[(_e248 + _e249)] = last_1;
            uint _e252 = m;
            n = (_e252 + 1u);
            uint other = from_var;
            uint _e256 = to;
            from_var = _e256;
            to = other;
        }
    }
    uint _e264 = n;
    b_results[(4u * i_2)] = _e264;
    uint _e273 = from_var;
    b_results[((4u * i_2) + 1u)] = ((_e273 == path.w) ? 0u : 1u);
    b_results[((4u * i_2) + 2u)] = 1u;
    uint _e290 = full;
    b_results[((4u * i_2) + 3u)] = _e290;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Number {
    uint low;
    uint high;
};
struct S2_Two {
    S1_Number x;
    S1_Number y;
};
struct S1_Parts {
    S1_Number q;
    S1_Number r;
};
struct S3_Wide {
    uint low;
    uint high;
};
struct Params {
    uvec4 info;
    uvec4 more;
    uvec4 small;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec4 b_people[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_near[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _half(S1_Number a_18) {
    S1_Number _e11 = _number(((a_18.low >> 1u) | (a_18.high << 31u)), (a_18.high >> 1u));
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _square_root(S1_Number n_5) {
    S1_Number left = S1_Number(0u, 0u);
    S1_Number r_2 = S1_Number(0u, 0u);
    S1_Number bit_1 = S1_Number(0u, 0u);
    int i_1 = 0;
    left = n_5;
    S1_Number _e4 = _number(0u, 0u);
    r_2 = _e4;
    S1_Number _e8 = _number(0u, 1073741824u);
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
            S1_Number _e15 = r_2;
            S1_Number _e16 = bit_1;
            S1_Number _e17 = op_add(_e15, _e16);
            S1_Number _e18 = r_2;
            S1_Number _e19 = _half(_e18);
            r_2 = _e19;
            S1_Number _e20 = left;
            bool _e21 = _below(_e20, _e17);
            if (!(_e21)) {
                S1_Number _e23 = left;
                S1_Number _e24 = op_sub(_e23, _e17);
                left = _e24;
                S1_Number _e25 = r_2;
                S1_Number _e26 = bit_1;
                S1_Number _e27 = op_add(_e25, _e26);
                r_2 = _e27;
            }
            S1_Number _e28 = bit_1;
            S1_Number _e29 = _half(_e28);
            S1_Number _e30 = _half(_e29);
            bit_1 = _e30;
        }
    }
    S1_Number _e34 = r_2;
    return _e34;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number root(S1_Number a_19) {
    bool local_9 = false;
    bool _e1 = _negative(a_19);
    if (!(_e1)) {
        bool _e5 = _zero(a_19);
        local_9 = _e5;
    } else {
        local_9 = true;
    }
    bool _e7 = local_9;
    if (_e7) {
        S1_Number _e10 = _number(0u, 0u);
        return _e10;
    }
    if ((a_19.high < 32768u)) {
        S1_Number _e14 = _up16_(a_19);
        S1_Number _e15 = _square_root(_e14);
        return _e15;
    }
    S1_Number _e16 = _square_root(a_19);
    S1_Number _e27 = _number((_e16.low << 8u), ((_e16.high << 8u) | (_e16.low >> 24u)));
    return _e27;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number dot2_(S2_Two a_20, S2_Two b_11) {
    S1_Number _e4 = op_mul(a_20.x, b_11.x);
    S1_Number _e7 = op_mul(a_20.y, b_11.y);
    S1_Number _e8 = op_add(_e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number length2_(S2_Two a_21) {
    S1_Number _e1 = dot2_(a_21, a_21);
    S1_Number _e2 = root(_e1);
    return _e2;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two unit(S2_Two a_22) {
    S1_Number _e1 = length2_(a_22);
    S1_Number _e2 = zero();
    bool _e3 = op_less(_e2, _e1);
    if (_e3) {
        S2_Two _e4 = plane_op_div(a_22, _e1);
        return _e4;
    }
    S1_Number _e5 = zero();
    S1_Number _e6 = zero();
    S2_Two _e7 = two(_e5, _e6);
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    S2_Two place = S2_Two(S1_Number(0u, 0u), S1_Number(0u, 0u));
    S2_Two speed = S2_Two(S1_Number(0u, 0u), S1_Number(0u, 0u));
    S2_Two way = S2_Two(S1_Number(0u, 0u), S1_Number(0u, 0u));
    S2_Two b = S2_Two(S1_Number(0u, 0u), S1_Number(0u, 0u));
    S1_Number fast = S1_Number(0u, 0u);
    bool local = false;
    S2_Two last = S2_Two(S1_Number(0u, 0u), S1_Number(0u, 0u));
    S2_Two wanted = S2_Two(S1_Number(0u, 0u), S1_Number(0u, 0u));
    bool local_1 = false;
    S2_Two away = S2_Two(S1_Number(0u, 0u), S1_Number(0u, 0u));
    S1_Number count = S1_Number(0u, 0u);
    int k_2 = 0;
    bool local_2 = false;
    bool local_3 = false;
    S2_Two change = S2_Two(S1_Number(0u, 0u), S1_Number(0u, 0u));
    bool local_4 = false;
    Params params = b_params;
    uint i_2 = id_2.x;
    if ((i_2 >= params.info.x)) {
        return;
    }
    S1_Number _e11 = of(params.more.z, params.more.w);
    uvec4 _e16 = b_people[(8u * i_2)];
    S2_Two _e17 = from(_e16);
    place = _e17;
    uvec4 _e25 = b_people[((8u * i_2) + 1u)];
    S2_Two _e26 = from(_e25);
    speed = _e26;
    uvec4 _e34 = b_people[((8u * i_2) + 2u)];
    S2_Two _e35 = from(_e34);
    uvec4 _e42 = b_people[((8u * i_2) + 3u)];
    S2_Two _e43 = from(_e42);
    uvec4 state = b_people[((8u * i_2) + 4u)];
    uvec4 _e57 = b_people[((8u * i_2) + 5u)];
    S2_Two _e58 = from(_e57);
    uvec4 _e65 = b_people[((8u * i_2) + 6u)];
    S2_Two _e66 = from(_e65);
    uvec4 _e73 = b_people[((8u * i_2) + 7u)];
    S2_Two _e74 = from(_e73);
    S1_Number push = _e74.x;
    S1_Number _e76 = zero();
    S1_Number _e77 = zero();
    S2_Two _e78 = two(_e76, _e77);
    way = _e78;
    if ((state.x == 1u)) {
        S2_Two _e83 = place;
        S2_Two _e84 = plane_op_sub(_e35, _e83);
        S2_Two _e85 = unit(_e84);
        way = _e85;
    } else {
        if ((state.x > 1u)) {
            S2_Two _e89 = place;
            S2_Two _e90 = plane_op_sub(_e35, _e89);
            S2_Two _e91 = place;
            S2_Two _e92 = plane_op_sub(_e43, _e91);
            b = _e92;
            S2_Two _e94 = b;
            S1_Number _e95 = length2_(_e94);
            S1_Number _e100 = of(params.small.x, params.small.y);
            bool _e101 = op_less(_e100, _e95);
            if (_e101) {
                S2_Two _e102 = b;
                S2_Two _e103 = plane_op_div(_e102, _e95);
                b = _e103;
            }
            S2_Two _e104 = b;
            S1_Number _e105 = length2_(_e90);
            S1_Number _e107 = whole(2);
            S1_Number _e108 = op_div(_e105, _e107);
            S2_Two _e109 = plane_op_mul(_e104, _e108);
            S2_Two _e110 = plane_op_sub(_e90, _e109);
            S2_Two _e111 = unit(_e110);
            way = _e111;
        }
    }
    fast = _e58.x;
    if (((state.x > 0u) && (state.y != 0u))) {
        S1_Number _e123 = zero();
        bool _e125 = op_less(_e123, _e66.x);
        local = _e125;
    } else {
        local = false;
    }
    bool _e127 = local;
    if (_e127) {
        last = _e35;
        if ((state.x == 2u)) {
            last = _e43;
        }
        S2_Two _e132 = last;
        S2_Two _e133 = place;
        S2_Two _e134 = plane_op_sub(_e132, _e133);
        S1_Number _e135 = length2_(_e134);
        bool _e137 = op_less(_e135, _e66.x);
        if (_e137) {
            S1_Number _e140 = op_div(_e135, _e66.x);
            S1_Number _e141 = op_mul(_e58.x, _e140);
            fast = _e141;
        }
    }
    S2_Two _e142 = way;
    S1_Number _e143 = fast;
    S2_Two _e144 = plane_op_mul(_e142, _e143);
    wanted = _e144;
    S1_Number _e146 = zero();
    bool _e148 = op_less(_e146, _e66.y);
    if (_e148) {
        S1_Number _e151 = zero();
        bool _e152 = op_less(_e151, push);
        local_1 = _e152;
    } else {
        local_1 = false;
    }
    bool _e154 = local_1;
    if (_e154) {
        S1_Number _e155 = zero();
        S1_Number _e156 = zero();
        S2_Two _e157 = two(_e155, _e156);
        away = _e157;
        S1_Number _e159 = zero();
        count = _e159;
        S1_Number _e163 = op_mul(_e66.y, _e66.y);
        uint _e168 = b_near[(i_2 + 1u)];
        int k_end16_ = int(_e168);
        uint _e172 = b_near[i_2];
        k_2 = int(_e172);
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e220 = k_2;
                k_2 = (_e220 + 1);
            }
            loop_init_2 = false;
            int _e175 = k_2;
            if ((_e175 < k_end16_)) {
            } else {
                break;
            }
            {
                S2_Two _e177 = place;
                int _e183 = k_2;
                uint _e187 = b_near[(params.small.z + uint(_e183))];
                uvec4 _e190 = b_people[(8u * _e187)];
                S2_Two _e191 = from(_e190);
                S2_Two _e192 = plane_op_sub(_e177, _e191);
                S1_Number _e193 = dot2_(_e192, _e192);
                S1_Number _e194 = zero();
                bool _e195 = op_less(_e194, _e193);
                if (!(!(_e195))) {
                    bool _e200 = op_less(_e163, _e193);
                    local_2 = _e200;
                } else {
                    local_2 = true;
                }
                bool _e202 = local_2;
                if (_e202) {
                    continue;
                }
                S1_Number _e203 = root(_e193);
                S1_Number _e205 = op_div(_e203, _e66.y);
                S1_Number _e207 = whole(1);
                S1_Number _e208 = op_mul(_e205, _e205);
                S1_Number _e209 = op_sub(_e207, _e208);
                S1_Number _e210 = op_mul(push, _e209);
                S2_Two _e211 = away;
                S1_Number _e212 = op_div(_e210, _e203);
                S2_Two _e213 = plane_op_mul(_e192, _e212);
                S2_Two _e214 = plane_op_add(_e211, _e213);
                away = _e214;
                S1_Number _e215 = count;
                S1_Number _e217 = whole(1);
                S1_Number _e218 = op_add(_e215, _e217);
                count = _e218;
            }
        }
        S1_Number _e222 = zero();
        S1_Number _e223 = count;
        bool _e224 = op_less(_e222, _e223);
        if (_e224) {
            S2_Two _e225 = wanted;
            S2_Two _e226 = away;
            S1_Number _e227 = count;
            S2_Two _e228 = plane_op_div(_e226, _e227);
            S2_Two _e229 = plane_op_add(_e225, _e228);
            S1_Number _e230 = dot2_(_e229, _e229);
            S1_Number _e233 = op_mul(_e58.x, _e58.x);
            wanted = _e229;
            bool _e234 = op_less(_e233, _e230);
            if (_e234) {
                S1_Number _e237 = zero();
                bool _e238 = op_less(_e237, _e230);
                local_3 = _e238;
            } else {
                local_3 = false;
            }
            bool _e240 = local_3;
            if (_e240) {
                S1_Number _e241 = op_div(_e233, _e230);
                S2_Two _e242 = plane_op_mul(_e229, _e241);
                wanted = _e242;
            }
        }
    }
    S2_Two _e243 = wanted;
    S2_Two _e244 = speed;
    S2_Two _e245 = plane_op_sub(_e243, _e244);
    change = _e245;
    S2_Two _e247 = change;
    S1_Number _e248 = length2_(_e247);
    S1_Number _e250 = op_mul(_e58.y, _e11);
    bool _e251 = op_less(_e250, _e248);
    if (_e251) {
        S1_Number _e254 = zero();
        bool _e255 = op_less(_e254, _e248);
        local_4 = _e255;
    } else {
        local_4 = false;
    }
    bool _e257 = local_4;
    if (_e257) {
        S2_Two _e258 = change;
        S1_Number _e259 = op_div(_e250, _e248);
        S2_Two _e260 = plane_op_mul(_e258, _e259);
        change = _e260;
    }
    S2_Two _e261 = speed;
    S2_Two _e262 = change;
    S2_Two _e263 = plane_op_add(_e261, _e262);
    speed = _e263;
    S2_Two _e264 = place;
    S2_Two _e265 = speed;
    S2_Two _e266 = plane_op_mul(_e265, _e11);
    S2_Two _e267 = plane_op_add(_e264, _e266);
    place = _e267;
    S2_Two _e272 = place;
    uvec4 _e273 = _words(_e272);
    b_out[(2u * i_2)] = _e273;
    S2_Two _e280 = speed;
    uvec4 _e281 = _words(_e280);
    b_out[((2u * i_2) + 1u)] = _e281;
    return;
}

)")};

inline Kernel rays() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34}), 4};
}

inline Kernel cutCorners() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 10, 13, 7, 8, 9, 25, 27, 17, 18, 19, 11, 20, 21, 22, 23, 24, 26, 37, 12, 14, 15, 16, 28, 29, 30, 31, 32, 33, 34, 35, 38}),
            joined(kGlsl, {0, 1, 35, 3, 36, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 37, 38, 39}), 4};
}

inline Kernel steer() {
    return {joined(kMetal, {0, 1, 2, 4, 3, 6, 8, 7, 9, 10, 13, 14, 18, 17, 25, 39, 19, 11, 40, 24, 41, 21, 22, 28, 29, 30, 42, 43, 16, 44, 23, 26, 37, 45, 12, 31, 27, 34, 46}),
            joined(kGlsl, {0, 40, 41, 3, 5, 6, 7, 8, 9, 10, 11, 12, 13, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 32, 37, 42, 43, 44, 45, 46, 47, 48}), 3};
}

} // namespace nemi::compute::corridor
