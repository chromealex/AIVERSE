// Made by tools/fledge/shaders.py from delaunay_fan.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::delaunay_fan {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint none() {
    return uint(4294967295u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int sign_of(S1_Wide a) {
    if (int(a.high) < 0) {
        return -1;
    }
    return select(0, 1, (a.low | a.high) != 0u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide op_sub(S1_Wide a, S1_Wide b) {
    return S1_Wide{a.low - b.low, (a.high - b.high) - select(uint(0), uint(1), a.low < b.low)};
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int turn(int2 a, int2 b, int2 c) {
    return sign_of(op_sub(product(b.x - a.x, c.y - a.y), product(b.y - a.y, c.x - a.x)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide op_add(S1_Wide a, S1_Wide b) {
    uint low = a.low + b.low;
    return S1_Wide{low, (a.high + b.high) + select(uint(0), uint(1), low < a.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int in_circle(int2 a, int2 b, int2 c, int2 d) {
    int2 p = a - d;
    int2 q = b - d;
    int2 r = c - d;
    S1_Wide s = op_sub(product(p.x * p.x + p.y * p.y, q.x * r.y - q.y * r.x), product(q.x * q.x + q.y * q.y, p.x * r.y - p.y * r.x));
    return sign_of(op_add(s, product(r.x * r.x + r.y * r.y, p.x * q.y - p.y * q.x)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint next_buf0(const device int2* points, uint count, uint p, uint from, int side) {
    int2 a = points[p];
    int2 b = points[from];
    uint found = none();
    int2 best = b;
    for (int n = 0, n_end1 = int(count); n < n_end1; n++) {
        uint m = uint(n);
        if ((m == p) || (m == from)) {
            continue;
        }
        int2 c = points[m];
        if (turn(a, b, c) * side <= 0) {
            continue;
        }
        if (found != none()) {
            if (side > 0) {
                if (in_circle(a, b, best, c) <= 0) {
                    continue;
                }
            } else if (in_circle(a, best, b, c) <= 0) {
                continue;
            }
        }
        found = m;
        best = c;
    }
    return found;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint nearest_buf1(const device int2* points, uint count, uint p) {
    int2 a = points[p];
    uint found = none();
    int best = 0;
    for (int n = 0, n_end2 = int(count); n < n_end2; n++) {
        uint m = uint(n);
        if (m == p) {
            continue;
        }
        int2 d = points[m] - a;
        if ((d.x == 0) && (d.y == 0)) {
            if (m < p) {
                return none();
            }
            continue;
        }
        int far = d.x * d.x + d.y * d.y;
        if ((found == none()) || (far < best)) {
            best = far;
            found = m;
        }
    }
    return found;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device int2* points [[buffer(0)]], device uint2* triangles [[buffer(1)]], device uint* counts [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint count = params.info.x;
    uint most = params.info.y;
    uint p = id.x + params.info.z;
    if ((id.x >= params.info.w) || (p >= count)) {
        return;
    }
    uint start = nearest_buf1(points, count, p);
    uint made = uint(0);
    bool over = false;
    bool closed = start == none();
    int side = 1;
    while ((side >= (-1)) && (!closed)) {
        uint from = start;
        int steps = 0;
        while (steps < 64) {
            uint to = next_buf0(points, count, p, from, side);
            if (to == none()) {
                break;
            }
            if ((p < from) && (p < to)) {
                if (made < most) {
                    triangles[(p * most) + made] = select(uint2(to, from), uint2(from, to), side > 0);
                } else {
                    over = true;
                }
                made = made + 1u;
            }
            from = to;
            if ((side > 0) && (from == start)) {
                closed = true;
                break;
            }
            steps += 1;
        }
        if (steps == 64) {
            over = true;
        }
        side -= 2;
    }
    counts[p] = min(made, most) | select(uint(0), uint(2147483648u), over);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Wide {
    uint low;
    uint high;
};
struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { ivec2 b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uvec2 b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_counts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uint none() {
    return 4294967295u;
}

)"),
NEMI_COMPUTE_GLSL(R"(int sign_of(S1_Wide a) {
    if ((int(a.high) < 0)) {
        return -1;
    }
    return (((a.low | a.high) != 0u) ? 1 : 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide op_sub(S1_Wide a_1, S1_Wide b) {
    return S1_Wide((a_1.low - b.low), ((a_1.high - b.high) - ((a_1.low < b.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide product(int a_2, int b_1) {
    uint a_1_ = uint(a_2);
    uint b_2_ = uint(b_1);
    uint a0_3_ = (a_1_ & 65535u);
    uint a1_4_ = (a_1_ >> 16u);
    uint b0_5_ = (b_2_ & 65535u);
    uint b1_6_ = (b_2_ >> 16u);
    uint p00_7_ = (a0_3_ * b0_5_);
    uint p01_8_ = (a0_3_ * b1_6_);
    uint p10_9_ = (a1_4_ * b0_5_);
    uint middle_10_ = (((p00_7_ >> 16u) + (p01_8_ & 65535u)) + (p10_9_ & 65535u));
    S1_Wide p_2 = S1_Wide(((p00_7_ & 65535u) | (middle_10_ << 16u)), ((((a1_4_ * b1_6_) + (p01_8_ >> 16u)) + (p10_9_ >> 16u)) + (middle_10_ >> 16u)));
    return S1_Wide(p_2.low, ((p_2.high - ((a_2 < 0) ? uint(b_1) : 0u)) - ((b_1 < 0) ? uint(a_2) : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(int in_circle(ivec2 a_3, ivec2 b_2, ivec2 c, ivec2 d) {
    ivec2 p_3 = (a_3 - d);
    ivec2 q = (b_2 - d);
    ivec2 r = (c - d);
    S1_Wide _e21 = product(((p_3.x * p_3.x) + (p_3.y * p_3.y)), ((q.x * r.y) - (q.y * r.x)));
    S1_Wide _e36 = product(((q.x * q.x) + (q.y * q.y)), ((p_3.x * r.y) - (p_3.y * r.x)));
    S1_Wide _e37 = op_sub(_e21, _e36);
    S1_Wide _e52 = product(((r.x * r.x) + (r.y * r.y)), ((p_3.x * q.y) - (p_3.y * q.x)));
    uint low_13_ = (_e37.low + _e52.low);
    int _e66 = sign_of(S1_Wide(low_13_, ((_e37.high + _e52.high) + ((low_13_ < _e37.low) ? 1u : 0u))));
    return _e66;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint next_buf0_(uint count, uint p, uint from_1, int side_1) {
    uint found = 0u;
    ivec2 best = ivec2(0);
    int n = 0;
    ivec2 a_15_ = b_points[p];
    ivec2 b_16_ = b_points[from_1];
    uint _e10 = none();
    found = _e10;
    best = b_16_;
    int n_end14_ = int(count);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e59 = n;
            n = (_e59 + 1);
        }
        loop_init = false;
        int _e16 = n;
        if ((_e16 < n_end14_)) {
        } else {
            break;
        }
        {
            int _e18 = n;
            uint m = uint(_e18);
            if (((m == p) || (m == from_1))) {
                continue;
            }
            ivec2 c_17_ = b_points[m];
            S1_Wide _e32 = product((b_16_.x - a_15_.x), (c_17_.y - a_15_.y));
            S1_Wide _e39 = product((b_16_.y - a_15_.y), (c_17_.x - a_15_.x));
            S1_Wide _e40 = op_sub(_e32, _e39);
            int _e41 = sign_of(_e40);
            if (((_e41 * side_1) <= 0)) {
                continue;
            }
            uint _e45 = found;
            uint _e46 = none();
            if ((_e45 != _e46)) {
                if ((side_1 > 0)) {
                    ivec2 _e50 = best;
                    int _e51 = in_circle(a_15_, b_16_, _e50, c_17_);
                    if ((_e51 <= 0)) {
                        continue;
                    }
                } else {
                    ivec2 _e54 = best;
                    int _e55 = in_circle(a_15_, _e54, b_16_, c_17_);
                    if ((_e55 <= 0)) {
                        continue;
                    }
                }
            }
            found = m;
            best = c_17_;
        }
    }
    uint _e61 = found;
    return _e61;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint nearest_buf1_(uint count_1, uint p_1) {
    uint found_1 = 0u;
    int best_1 = 0;
    int n_1 = 0;
    ivec2 a_4 = b_points[p_1];
    uint _e5 = none();
    found_1 = _e5;
    int n_end18_ = int(count_1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e44 = n_1;
            n_1 = (_e44 + 1);
        }
        loop_init_1 = false;
        int _e12 = n_1;
        if ((_e12 < n_end18_)) {
        } else {
            break;
        }
        {
            int _e14 = n_1;
            uint m_1 = uint(_e14);
            if ((m_1 == p_1)) {
                continue;
            }
            ivec2 _e19 = b_points[m_1];
            ivec2 d_1 = (_e19 - a_4);
            if (((d_1.x == 0) && (d_1.y == 0))) {
                if ((m_1 < p_1)) {
                    uint _e29 = none();
                    return _e29;
                }
                continue;
            }
            int far = ((d_1.x * d_1.x) + (d_1.y * d_1.y));
            uint _e37 = found_1;
            uint _e38 = none();
            int _e40 = best_1;
            if (((_e37 == _e38) || (far < _e40))) {
                best_1 = far;
                found_1 = m_1;
            }
        }
    }
    uint _e46 = found_1;
    return _e46;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint made = 0u;
    bool over = false;
    bool closed = false;
    int side = 1;
    uint from = 0u;
    int steps = 0;
    Params params = b_params;
    uint count_2 = params.info.x;
    uint most = params.info.y;
    uint p_4 = (id.x + params.info.z);
    if (((id.x >= params.info.w) || (p_4 >= count_2))) {
        return;
    }
    uint _e17 = nearest_buf1_(count_2, p_4);
    uint _e22 = none();
    closed = (_e17 == _e22);
    while(true) {
        int _e27 = side;
        bool _e30 = closed;
        if (((_e27 >= -1) && !(_e30))) {
        } else {
            break;
        }
        {
            from = _e17;
            steps = 0;
            while(true) {
                int _e36 = steps;
                if ((_e36 < 64)) {
                } else {
                    break;
                }
                {
                    uint _e39 = from;
                    int _e40 = side;
                    uint _e41 = next_buf0_(count_2, p_4, _e39, _e40);
                    uint _e42 = none();
                    if ((_e41 == _e42)) {
                        break;
                    }
                    uint _e44 = from;
                    if (((p_4 < _e44) && (p_4 < _e41))) {
                        uint _e48 = made;
                        if ((_e48 < most)) {
                            uint _e52 = made;
                            uint _e55 = from;
                            uint _e57 = from;
                            int _e59 = side;
                            b_triangles[((p_4 * most) + _e52)] = ((_e59 > 0) ? uvec2(_e57, _e41) : uvec2(_e41, _e55));
                        } else {
                            over = true;
                        }
                        uint _e64 = made;
                        made = (_e64 + 1u);
                    }
                    from = _e41;
                    int _e67 = side;
                    uint _e70 = from;
                    if (((_e67 > 0) && (_e70 == _e17))) {
                        closed = true;
                        break;
                    }
                    int _e74 = steps;
                    steps = (_e74 + 1);
                }
            }
            int _e77 = steps;
            if ((_e77 == 64)) {
                over = true;
            }
            int _e81 = side;
            side = (_e81 - 2);
        }
    }
    uint _e86 = made;
    bool _e90 = over;
    b_counts[p_4] = (min(_e86, most) | (_e90 ? 2147483648u : 0u));
    return;
}

)")};

inline Kernel fans() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}), 3};
}

} // namespace nemi::compute::delaunay_fan
