// Made by tools/fledge/shaders.py from nav_funnel.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::nav_funnel {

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
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number _number(uint low, uint high) {
    return S1_Number{low, high};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number whole(int n) {
    return _number(uint(n) << 16, uint(n >> 16));
}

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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_sub(S1_Number a, S1_Number b) {
    return _number(a.low - b.low, (a.high - b.high) - select(uint(0), uint(1), a.low < b.low));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number op_add(S1_Number a, S1_Number b) {
    uint low = a.low + b.low;
    return _number(low, (a.high + b.high) + select(uint(0), uint(1), low < a.low));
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
    S1_Number half_ = op_add(out, _number(uint(32768), uint(0)));
    top = top + select(uint(0), uint(1), _below(half_, out));
    return _number((half_.low >> 16) | (half_.high << 16), (half_.high >> 16) | (top << 16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Number cross_(S2_Two a, S2_Two b) {
    return op_sub(op_mul(a.x, b.y), op_mul(a.y, b.x));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Two plane_op_sub(S2_Two a, S2_Two b) {
    return two(op_sub(a.x, b.x), op_sub(a.y, b.y));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool same(S1_Number a, S1_Number b) {
    return (a.low == b.low) && (a.high == b.high);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* gates [[buffer(0)]], const device uint4* paths [[buffer(1)]], device uint* out [[buffer(2)]], device uint4* results [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint4 path = paths[i];
    if (path.y == 0u) {
        results[i] = uint4(0u);
        return;
    }
    S1_Number zero = whole(0);
    S2_Two apex = from(gates[2u * path.x]);
    S2_Two left = apex;
    S2_Two right = apex;
    uint left_gate = uint(0);
    uint right_gate = uint(0);
    uint count = uint(0);
    uint over = uint(0);
    uint k = uint(1);
    while (k < path.y) {
        S2_Two l = from(gates[2u * (path.x + k)]);
        S2_Two r = from(gates[(2u * (path.x + k)) + 1u]);
        bool corner = false;
        uint side = uint(0);
        uint gate = left_gate;
        if (!op_less(cross_(plane_op_sub(right, apex), plane_op_sub(r, apex)), zero)) {
            if ((same(apex.x, right.x) && same(apex.y, right.y)) || (!op_less(zero, cross_(plane_op_sub(left, apex), plane_op_sub(r, apex))))) {
                right = r;
                right_gate = k;
            } else {
                corner = true;
            }
        }
        if ((!corner) && (!op_less(zero, cross_(plane_op_sub(left, apex), plane_op_sub(l, apex))))) {
            if ((same(apex.x, left.x) && same(apex.y, left.y)) || (!op_less(cross_(plane_op_sub(right, apex), plane_op_sub(l, apex)), zero))) {
                left = l;
                left_gate = k;
            } else {
                corner = true;
                side = uint(2147483648u);
                gate = right_gate;
            }
        }
        if (corner) {
            if (count < path.w) {
                out[path.z + count] = gate | side;
            } else {
                over = 1u;
            }
            count = count + 1u;
            if (side == 0u) {
                apex = left;
            } else {
                apex = right;
            }
            left = apex;
            right = apex;
            left_gate = gate;
            right_gate = gate;
            k = gate;
        }
        k = k + 1u;
    }
    results[i] = uint4(count, over, uint(0), uint(0));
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
struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec4 b_gates[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec4 b_paths[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uvec4 b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _number(uint low, uint high) {
    return S1_Number(low, high);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two two(S1_Number x, S1_Number y) {
    return S2_Two(x, y);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number of(uint low_1, uint high_1) {
    return S1_Number(low_1, high_1);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two from(uvec4 w) {
    S1_Number _e3 = of(w.x, w.y);
    S1_Number _e6 = of(w.z, w.w);
    S2_Two _e7 = two(_e3, _e6);
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Number a, S1_Number b) {
    if ((a.high != b.high)) {
        return (int(a.high) < int(b.high));
    }
    return (a.low < b.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_sub(S1_Number a_1, S1_Number b_1) {
    S1_Number _e15 = _number((a_1.low - b_1.low), ((a_1.high - b_1.high) - ((a_1.low < b_1.low) ? 1u : 0u)));
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool _negative(S1_Number a_2) {
    return (int(a_2.high) < 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_neg(S1_Number a_3) {
    S1_Number _e3 = _number(0u, 0u);
    S1_Number _e4 = op_sub(_e3, a_3);
    return _e4;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number _size(S1_Number a_4) {
    bool _e1 = _negative(a_4);
    if (_e1) {
        S1_Number _e2 = op_neg(a_4);
        return _e2;
    }
    return a_4;
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Wide product_u32_(uint a_5, uint b_2) {
    uint a0_ = (a_5 & 65535u);
    uint a1_ = (a_5 >> 16u);
    uint b0_ = (b_2 & 65535u);
    uint b1_ = (b_2 >> 16u);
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
NEMI_COMPUTE_GLSL(R"(bool _below(S1_Number a_6, S1_Number b_3) {
    if ((a_6.high != b_3.high)) {
        return (a_6.high < b_3.high);
    }
    return (a_6.low < b_3.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number op_mul(S1_Number a_7, S1_Number b_4) {
    uint r1_ = 0u;
    S1_Number out_ = S1_Number(0u, 0u);
    uint top = 0u;
    S1_Number _e2 = _size(a_7);
    S1_Number _e3 = _size(b_4);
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
    bool _e39 = _negative(a_7);
    bool _e40 = _negative(b_4);
    if ((_e39 != _e40)) {
        S1_Number _e42 = out_;
        S1_Number _e43 = op_neg(_e42);
        out_ = _e43;
        S1_Number a_1_ = out_;
        uint _e45 = top;
        top = (~(_e45) + (((a_1_.low | a_1_.high) == 0u) ? 1u : 0u));
    }
    S1_Number a_2_ = out_;
    S1_Number _e59 = _number(32768u, 0u);
    uint low_4_ = (a_2_.low + _e59.low);
    S1_Number _e72 = _number(low_4_, ((a_2_.high + _e59.high) + ((low_4_ < a_2_.low) ? 1u : 0u)));
    uint _e73 = top;
    S1_Number _e76 = out_;
    bool _e77 = _below(_e72, _e76);
    top = (_e73 + (_e77 ? 1u : 0u));
    uint _e90 = top;
    S1_Number _e94 = _number(((_e72.low >> 16u) | (_e72.high << 16u)), ((_e72.high >> 16u) | (_e90 << 16u)));
    return _e94;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Number cross_(S2_Two a_8, S2_Two b_5) {
    S1_Number _e4 = op_mul(a_8.x, b_5.y);
    S1_Number _e7 = op_mul(a_8.y, b_5.x);
    S1_Number _e8 = op_sub(_e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Two plane_op_sub(S2_Two a_9, S2_Two b_6) {
    S1_Number _e4 = op_sub(a_9.x, b_6.x);
    S1_Number _e7 = op_sub(a_9.y, b_6.y);
    S2_Two _e8 = two(_e4, _e7);
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool same(S1_Number a_10, S1_Number b_7) {
    return ((a_10.low == b_7.low) && (a_10.high == b_7.high));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    S2_Two apex = S2_Two(S1_Number(0u, 0u), S1_Number(0u, 0u));
    S2_Two left = S2_Two(S1_Number(0u, 0u), S1_Number(0u, 0u));
    S2_Two right = S2_Two(S1_Number(0u, 0u), S1_Number(0u, 0u));
    uint left_gate = 0u;
    uint right_gate = 0u;
    uint count = 0u;
    uint over = 0u;
    uint k = 1u;
    bool corner = false;
    uint side = 0u;
    uint gate = 0u;
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool local_4 = false;
    uint i = id.x;
    uint _e5 = b_params.info.x;
    if ((i >= _e5)) {
        return;
    }
    uvec4 path = b_paths[i];
    if ((path.y == 0u)) {
        b_results[i] = uvec4(0u);
        return;
    }
    S1_Number _e24 = _number((uint(0) << 16u), uint((0 >> 16u)));
    uvec4 _e30 = b_gates[(2u * path.x)];
    S2_Two _e31 = from(_e30);
    apex = _e31;
    S2_Two _e33 = apex;
    left = _e33;
    S2_Two _e35 = apex;
    right = _e35;
    while(true) {
        uint _e47 = k;
        if ((_e47 < path.y)) {
        } else {
            break;
        }
        {
            uint _e53 = k;
            uvec4 _e57 = b_gates[(2u * (path.x + _e53))];
            S2_Two _e58 = from(_e57);
            uint _e62 = k;
            uvec4 _e68 = b_gates[((2u * (path.x + _e62)) + 1u)];
            S2_Two _e69 = from(_e68);
            corner = false;
            side = 0u;
            uint _e74 = left_gate;
            gate = _e74;
            S2_Two _e76 = right;
            S2_Two _e77 = apex;
            S2_Two _e78 = plane_op_sub(_e76, _e77);
            S2_Two _e79 = apex;
            S2_Two _e80 = plane_op_sub(_e69, _e79);
            S1_Number _e81 = cross_(_e78, _e80);
            bool _e82 = op_less(_e81, _e24);
            if (!(_e82)) {
                S1_Number _e85 = apex.x;
                S1_Number _e87 = right.x;
                bool _e88 = same(_e85, _e87);
                if (_e88) {
                    S1_Number _e92 = apex.y;
                    S1_Number _e94 = right.y;
                    bool _e95 = same(_e92, _e94);
                    local = _e95;
                } else {
                    local = false;
                }
                bool _e97 = local;
                if (!(_e97)) {
                    S2_Two _e101 = left;
                    S2_Two _e102 = apex;
                    S2_Two _e103 = plane_op_sub(_e101, _e102);
                    S2_Two _e104 = apex;
                    S2_Two _e105 = plane_op_sub(_e69, _e104);
                    S1_Number _e106 = cross_(_e103, _e105);
                    bool _e107 = op_less(_e24, _e106);
                    local_1 = !(_e107);
                } else {
                    local_1 = true;
                }
                bool _e110 = local_1;
                if (_e110) {
                    right = _e69;
                    uint _e111 = k;
                    right_gate = _e111;
                } else {
                    corner = true;
                }
            }
            bool _e113 = corner;
            if (!(_e113)) {
                S2_Two _e117 = left;
                S2_Two _e118 = apex;
                S2_Two _e119 = plane_op_sub(_e117, _e118);
                S2_Two _e120 = apex;
                S2_Two _e121 = plane_op_sub(_e58, _e120);
                S1_Number _e122 = cross_(_e119, _e121);
                bool _e123 = op_less(_e24, _e122);
                local_2 = !(_e123);
            } else {
                local_2 = false;
            }
            bool _e126 = local_2;
            if (_e126) {
                S1_Number _e128 = apex.x;
                S1_Number _e130 = left.x;
                bool _e131 = same(_e128, _e130);
                if (_e131) {
                    S1_Number _e135 = apex.y;
                    S1_Number _e137 = left.y;
                    bool _e138 = same(_e135, _e137);
                    local_3 = _e138;
                } else {
                    local_3 = false;
                }
                bool _e140 = local_3;
                if (!(_e140)) {
                    S2_Two _e144 = right;
                    S2_Two _e145 = apex;
                    S2_Two _e146 = plane_op_sub(_e144, _e145);
                    S2_Two _e147 = apex;
                    S2_Two _e148 = plane_op_sub(_e58, _e147);
                    S1_Number _e149 = cross_(_e146, _e148);
                    bool _e150 = op_less(_e149, _e24);
                    local_4 = !(_e150);
                } else {
                    local_4 = true;
                }
                bool _e153 = local_4;
                if (_e153) {
                    left = _e58;
                    uint _e154 = k;
                    left_gate = _e154;
                } else {
                    corner = true;
                    side = 2147483648u;
                    uint _e157 = right_gate;
                    gate = _e157;
                }
            }
            bool _e158 = corner;
            if (_e158) {
                uint _e159 = count;
                if ((_e159 < path.w)) {
                    uint _e164 = count;
                    uint _e167 = gate;
                    uint _e168 = side;
                    b_out[(path.z + _e164)] = (_e167 | _e168);
                } else {
                    over = 1u;
                }
                uint _e171 = count;
                count = (_e171 + 1u);
                uint _e174 = side;
                if ((_e174 == 0u)) {
                    S2_Two _e177 = left;
                    apex = _e177;
                } else {
                    S2_Two _e178 = right;
                    apex = _e178;
                }
                S2_Two _e179 = apex;
                left = _e179;
                S2_Two _e180 = apex;
                right = _e180;
                uint _e181 = gate;
                left_gate = _e181;
                uint _e182 = gate;
                right_gate = _e182;
                uint _e183 = gate;
                k = _e183;
            }
            uint _e184 = k;
            k = (_e184 + 1u);
        }
    }
    uint _e189 = count;
    uint _e190 = over;
    b_results[i] = uvec4(_e189, _e190, 0u, 0u);
    return;
}

)")};

inline Kernel corners() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22}), 4};
}

} // namespace nemi::compute::nav_funnel
