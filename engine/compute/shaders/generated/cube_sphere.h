// Made by tools/fledge/shaders.py from cube_sphere.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::cube_sphere {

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
NEMI_MSL_SOURCE(R"(struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Three three(S1_Number x, S1_Number y, S1_Number z) {
    return S1_Three{x, y, z};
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
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* directions [[buffer(0)]], const device uint2* warp [[buffer(1)]], device uint* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    S2_Two a = from(directions[2u * i]);
    S2_Two b = from(directions[(2u * i) + 1u]);
    out[i] = cell_of_buf2(warp, int(params.info.y), three(a.x, a.y, b.x));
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
struct S1_Three {
    S1_Number x;
    S1_Number y;
    S1_Number z;
};
struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec4 b_directions[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec2 b_warp[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number of(uint low, uint high) {
    return S1_Number(low, high);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two from(uvec4 w) {
    S1_Number _e3 = of(w.x, w.y);
    S1_Number _e6 = of(w.z, w.w);
    return S2_Two(_e3, _e6);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Number a, S1_Number b) {
    if ((a.high != b.high)) {
        return (int(a.high) < int(b.high));
    }
    return (a.low < b.low);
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
NEMI_COMPUTE_GLSL(R"(S1_Number op_sub(S1_Number a_1, S1_Number b_1) {
    S1_Number _e15 = _number((a_1.low - b_1.low), ((a_1.high - b_1.high) - ((a_1.low < b_1.low) ? 1u : 0u)));
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_neg(S1_Number a_2) {
    S1_Number _e3 = _number(0u, 0u);
    S1_Number _e4 = op_sub(_e3, a_2);
    return _e4;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number size(S1_Number a_3) {
    S1_Number _e2 = whole(0);
    bool _e3 = op_less(a_3, _e2);
    if (_e3) {
        S1_Number _e4 = op_neg(a_3);
        return _e4;
    }
    return a_3;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool same(S1_Number a_4, S1_Number b_2) {
    return ((a_4.low == b_2.low) && (a_4.high == b_2.high));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _negative(S1_Number a_5) {
    return (int(a_5.high) < 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _below(S1_Number a_6, S1_Number b_3) {
    if ((a_6.high != b_3.high)) {
        return (a_6.high < b_3.high);
    }
    return (a_6.low < b_3.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Parts _divide(S1_Number n_1, S1_Number d) {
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
            int b_6 = (63 - _e15);
            bit = 0u;
            if ((b_6 >= 32)) {
                bit = ((n_1.high >> uint(uint((b_6 - 32)))) & 1u);
            } else {
                bit = ((n_1.low >> uint(uint(b_6))) & 1u);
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
                if ((b_6 >= 32)) {
                    uint _e60 = q.low;
                    uint _e62 = q.high;
                    S1_Number _e70 = _number(_e60, (_e62 | (1u << uint(uint((b_6 - 32))))));
                    q = _e70;
                } else {
                    uint _e72 = q.low;
                    uint _e79 = q.high;
                    S1_Number _e80 = _number((_e72 | (1u << uint(uint(b_6)))), _e79);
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
NEMI_COMPUTE_GLSL(R"(S1_Number _size(S1_Number a_7) {
    bool _e1 = _negative(a_7);
    if (_e1) {
        S1_Number _e2 = op_neg(a_7);
        return _e2;
    }
    return a_7;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Parts _divide_signed(S1_Number a_8, S1_Number b_4) {
    S1_Number q_1 = S1_Number(0u, 0u);
    S1_Number r_1 = S1_Number(0u, 0u);
    S1_Number _e2 = _size(a_8);
    S1_Number _e3 = _size(b_4);
    S1_Parts _e4 = _divide(_e2, _e3);
    q_1 = _e4.q;
    r_1 = _e4.r;
    bool _e9 = _negative(a_8);
    bool _e10 = _negative(b_4);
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
NEMI_COMPUTE_GLSL(R"(S1_Number op_div(S1_Number a_10, S1_Number b_5) {
    if (((b_5.low | b_5.high) == 0u)) {
        bool _e7 = _negative(a_10);
        if (_e7) {
            S1_Number _e10 = _number(0u, 2147483648u);
            return _e10;
        }
        S1_Number _e13 = _number(4294967295u, 2147483647u);
        return _e13;
    }
    S1_Parts _e14 = _divide_signed(a_10, b_5);
    S1_Number _e16 = _up16_(_e14.r);
    S1_Parts _e17 = _divide_signed(_e16, b_5);
    S1_Number _e19 = _up16_(_e14.q);
    S1_Number b_6_ = _e17.q;
    uint low_7_ = (_e19.low + b_6_.low);
    S1_Number _e33 = _number(low_7_, ((_e19.high + b_6_.high) + ((low_7_ < _e19.low) ? 1u : 0u)));
    return _e33;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Three three(S1_Number x, S1_Number y, S1_Number z) {
    return S1_Three(x, y, z);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number edge_buf0_(int k) {
    uint _e4 = b_warp[k].x;
    uint _e8 = b_warp[k].y;
    S1_Number _e9 = of(_e4, _e8);
    return _e9;
}

)"),
NEMI_COMPUTE_GLSL(R"(int place_buf1_(int n_2, S1_Number x_1) {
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
    S1_Number _e10 = edge_buf0_(n_2);
    bool _e11 = op_less(_e9, _e10);
    if (!(_e11)) {
        S1_Number _e13 = edge_buf0_(n_2);
        at = _e13;
    }
    high_2 = n_2;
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
            int middle = ((_e22 + _e23) / 2);
            S1_Number _e27 = at;
            S1_Number _e28 = edge_buf0_(middle);
            bool _e29 = op_less(_e27, _e28);
            if (_e29) {
                high_2 = middle;
            } else {
                low_2 = middle;
            }
        }
    }
    int _e30 = low_2;
    return _e30;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint cell_of_buf2_(int n_3, S1_Three d_1) {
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
        return uint((((n_3 / 2) * n_3) + (n_3 / 2)));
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
    int _e87 = place_buf1_(n_3, _e86);
    S1_Number _e88 = v;
    S1_Number _e89 = depth;
    S1_Number _e90 = op_div(_e88, _e89);
    int _e91 = place_buf1_(n_3, _e90);
    int _e92 = face;
    return uint(((((_e92 * n_3) * n_3) + (_e91 * n_3)) + _e87));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    Params params = b_params;
    uint i_1 = id.x;
    if ((i_1 >= params.info.x)) {
        return;
    }
    uvec4 _e11 = b_directions[(2u * i_1)];
    S2_Two _e12 = from(_e11);
    uvec4 _e19 = b_directions[((2u * i_1) + 1u)];
    S2_Two _e20 = from(_e19);
    S1_Three _e29 = three(_e12.x, _e12.y, _e20.x);
    uint _e30 = cell_of_buf2_(int(params.info.y), _e29);
    b_out[i_1] = _e30;
    return;
}

)")};

inline Kernel cells() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25}), 3};
}

} // namespace nemi::compute::cube_sphere
