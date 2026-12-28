// Made by tools/fledge/shaders.py from debris.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::debris {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Axes {
    int3 x;
    int3 y;
    int3 z;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    int4 motion;
    int4 limits;
    int4 shape;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Axes rows(int4 q) {
    int xx = (q.x * q.x) >> 14;
    int yy = (q.y * q.y) >> 14;
    int zz = (q.z * q.z) >> 14;
    int xy = (q.x * q.y) >> 14;
    int xz = (q.x * q.z) >> 14;
    int yz = (q.y * q.z) >> 14;
    int xw = (q.x * q.w) >> 14;
    int yw = (q.y * q.w) >> 14;
    int zw = (q.z * q.w) >> 14;
    return Axes{int3(16384 - 2 * (yy + zz), 2 * (xy - zw), 2 * (xz + yw)), int3(2 * (xy + zw), 16384 - 2 * (xx + zz), 2 * (yz - xw)), int3(2 * (xz - yw), 2 * (yz + xw), 16384 - 2 * (xx + yy))};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int part_of(int a, int h) {
    return abs(a) * (h >> 14) + ((abs(a) * (h & 16383)) >> 14);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int along(int3 row, int3 h) {
    return part_of(row.x, h.x) + part_of(row.y, h.y) + part_of(row.z, h.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int4 extent(int4 q, int4 half_) {
    Axes m = rows(q);
    return int4(along(m.x, half_.xyz), along(m.y, half_.xyz), along(m.z, half_.xyz), 0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint whole_root(uint a) {
    uint n = a;
    uint r = uint(0);
    uint b = uint(1073741824);
    while (b > n) {
        b = b >> 2;
    }
    while (b != 0u) {
        if (n >= (r + b)) {
            n = n - (r + b);
            r = (r >> 1) + b;
        } else {
            r = r >> 1;
        }
        b = b >> 2;
    }
    return r;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int4 turned(int4 q, int4 w) {
    int x = q.x + ((w.x * q.w + w.y * q.z - w.z * q.y) >> 15);
    int y = q.y + (((-w.x) * q.z + w.y * q.w + w.z * q.x) >> 15);
    int z = q.z + ((w.x * q.y - w.y * q.x + w.z * q.w) >> 15);
    int s = q.w + (((-w.x) * q.x - w.y * q.y - w.z * q.z) >> 15);
    int l = int(whole_root(((uint(x * x) + uint(y * y)) + uint(z * z)) + uint(s * s)));
    if (l == 0) {
        return int4(0, 0, 0, 16384);
    }
    return int4(x * 16384 / l, y * 16384 / l, z * 16384 / l, s * 16384 / l);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int4 fall_over(int4 q, int4 half_, int4 spin, int rate) {
    if (rate <= 0) {
        return int4(spin.xyz, 1);
    }
    Axes m = rows(q);
    int3 axis = int3(m.x.x, m.y.x, m.z.x);
    int least = half_.x;
    if (half_.y < least) {
        axis = int3(m.x.y, m.y.y, m.z.y);
        least = half_.y;
    }
    if (half_.z < least) {
        axis = int3(m.x.z, m.y.z, m.z.z);
    }
    if (abs(axis.y) >= 16220) {
        return int4(spin.xyz, 1);
    }
    int way = select(-1, 1, axis.y >= 0);
    return int4((-way) * axis.z * rate / 16384, 0, way * axis.x * rate / 16384, 0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_slow(int4 speed, int limit) {
    return abs(speed.x) + abs(speed.y) + abs(speed.z) < limit;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device int4* bodies [[buffer(0)]], device int4* spins [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= uint(params.limits.z)) {
        return;
    }
    int4 at = bodies[i * 4u];
    int4 rest = bodies[(i * 4u) + 1u];
    int4 speed = bodies[(i * 4u) + 2u];
    int4 half_ = bodies[(i * 4u) + 3u];
    int4 turn = spins[i * 3u];
    int4 spin = spins[(i * 3u) + 1u];
    if ((at.w & 2) != 0) {
        return;
    }
    if (rest.w >= params.limits.y) {
        bodies[i * 4u].w = at.w | 2;
        return;
    }
    rest.w += 1;
    int4 size_ = int4(0, 0, 0, 0);
    if ((at.w & 1) != 0) {
        size_ = extent(turn, half_);
    } else {
        speed.y -= params.motion.x;
        int3 limit = int3(4194304, 4194304, 4194304);
        speed = int4(clamp(speed.xyz, -limit, limit), speed.w);
        int3 sum = rest.xyz + speed.xyz;
        at = int4(at.x + (sum.x >> 8), at.y + (sum.y >> 8), at.z + (sum.z >> 8), at.w);
        rest = int4(sum.x & 255, sum.y & 255, sum.z & 255, rest.w);
        if (((spin.x | spin.y) | spin.z) != 0) {
            turn = turned(turn, spin);
        }
        size_ = extent(turn, half_);
        if (at.y - size_.y < params.motion.y) {
            at.y = params.motion.y + size_.y;
            rest.y = 0;
            speed = int4(speed.x * params.motion.w / 256, (-speed.y) * params.motion.z / 256, speed.z * params.motion.w / 256, speed.w);
            spin = int4(spin.xyz * params.motion.w / 512, spin.w);
            int4 over = fall_over(turn, half_, spin, params.shape.x);
            spin = int4(over.xyz, 0);
            if ((over.w != 0) && is_slow(speed, params.limits.x)) {
                speed = int4(0, 0, 0, speed.w);
                rest = int4(0, 0, 0, rest.w);
                spin = int4(0, 0, 0, spin.w);
                at.w = at.w | 1;
            }
        }
        int edge = 1073741824;
        if (((abs(at.x) > edge - size_.x) || (abs(at.y) > edge - size_.y)) || (abs(at.z) > edge - size_.z)) {
            at.w = at.w | 2;
        }
    }
    bodies[i * 4u] = at;
    bodies[(i * 4u) + 1u] = rest;
    bodies[(i * 4u) + 2u] = speed;
    spins[i * 3u] = turn;
    spins[(i * 3u) + 1u] = spin;
    spins[(i * 3u) + 2u] = size_;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device int4* bodies [[buffer(0)]], const device int4* spins [[buffer(1)]], const device int4* boxes [[buffer(2)]], device int4* contacts [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint count = uint(params.limits.z);
    if (i >= count) {
        return;
    }
    int4 at = bodies[i * 4u];
    int4 size_ = spins[(i * 3u) + 2u];
    int4 speed = bodies[(i * 4u) + 2u];
    int4 spin = spins[(i * 3u) + 1u];
    int3 up = int3(0, 0, 0);
    int3 down = int3(0, 0, 0);
    int flags = 0;
    if ((at.w & 3) == 0) {
        for (int k = 0, k_end1 = (params.limits.z + params.limits.w); k < k_end1; k++) {
            uint j = uint(k);
            if (j == i) {
                continue;
            }
            int4 other = int4(0, 0, 0, 0);
            int4 other_size = other;
            int4 other_speed = other;
            bool moves = false;
            if (j < count) {
                other = bodies[j * 4u];
                if ((other.w & 6) != 0) {
                    continue;
                }
                other_size = spins[(j * 3u) + 2u];
                moves = (other.w & 1) == 0;
                if (moves) {
                    other_speed = bodies[(j * 4u) + 2u];
                }
            } else {
                other = boxes[(j - count) * 2u];
                other_size = boxes[((j - count) * 2u) + 1u];
            }
            int3 d = at.xyz - other.xyz;
            int3 deep = size_.xyz + other_size.xyz - abs(d);
            if (((deep.x < 0) || (deep.y < 0)) || (deep.z < 0)) {
                continue;
            }
            int axis = 0;
            int depth = deep.x;
            if (deep.y < depth) {
                axis = 1;
                depth = deep.y;
            }
            if (deep.z < depth) {
                axis = 2;
                depth = deep.z;
            }
            if ((at.w & 4) != 0) {
                if (depth > 0) {
                    flags = flags | 4;
                }
                continue;
            }
            int way = select(-1, 1, d[axis] > 0);
            if (d[axis] == 0) {
                way = select(1, -1, (j < count) && (i < j));
            }
            int amount = select(depth, (depth + 1) / 2, moves);
            if (way > 0) {
                up[axis] = max(up[axis], amount);
            } else {
                down[axis] = max(down[axis], amount);
            }
            flags = flags | 1;
            bool on_top = ((!moves) && (axis == 1)) && (way > 0);
            bool over_edge = on_top && ((abs(d.x) > other_size.x) || (abs(d.z) > other_size.z));
            if (on_top && (!over_edge)) {
                flags = flags | 2;
            }
            int own = speed[axis];
            if ((own - other_speed[axis]) * way < 0) {
                if (moves) {
                    speed[axis] = (own + other_speed[axis]) / 2;
                } else {
                    speed = int4(speed.xyz * params.motion.w / 256, speed.w);
                    speed[axis] = (-own) * params.motion.z / 256;
                }
            }
            spin = int4(spin.xyz * params.motion.w / 512, spin.w);
            if (over_edge) {
                int slide = params.motion.x * 4;
                if (abs(d.x) > other_size.x) {
                    speed.x = select(min(speed.x, -slide), max(speed.x, slide), d.x > 0);
                    spin.z = select(512, -512, d.x > 0);
                }
                if (abs(d.z) > other_size.z) {
                    speed.z = select(min(speed.z, -slide), max(speed.z, slide), d.z > 0);
                    spin.x = select(-512, 512, d.z > 0);
                }
            }
        }
    }
    contacts[i * 3u] = int4(up - down, flags);
    contacts[(i * 3u) + 1u] = speed;
    contacts[(i * 3u) + 2u] = spin;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device int4* bodies [[buffer(0)]], device int4* spins [[buffer(1)]], const device int4* contacts [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= uint(params.limits.z)) {
        return;
    }
    int4 push = contacts[i * 3u];
    int4 at = bodies[i * 4u];
    if ((at.w & 2) != 0) {
        return;
    }
    if ((at.w & 4) != 0) {
        if (((push.w & 4) == 0) || ((at.w & 1) != 0)) {
            bodies[i * 4u].w = at.w - 4;
        }
        return;
    }
    if (((push.w & 1) == 0) || ((at.w & 1) != 0)) {
        return;
    }
    int4 speed = contacts[(i * 3u) + 1u];
    int4 spin = contacts[(i * 3u) + 2u];
    at = int4(at.xyz + push.xyz, at.w);
    if ((push.w & 2) != 0) {
        int4 over = fall_over(spins[i * 3u], bodies[(i * 4u) + 3u], spin, params.shape.x);
        spin = int4(over.xyz, 0);
        if ((over.w != 0) && is_slow(speed, params.limits.x)) {
            speed = int4(0, 0, 0, 0);
            spin = speed;
            at.w = at.w | 1;
            bodies[(i * 4u) + 1u] = int4(0, 0, 0, bodies[(i * 4u) + 1u].w);
        }
    }
    bodies[i * 4u] = at;
    bodies[(i * 4u) + 2u] = speed;
    spins[(i * 3u) + 1u] = spin;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Axes {
    ivec3 x;
    ivec3 y;
    ivec3 z;
};
struct Params {
    ivec4 motion;
    ivec4 limits;
    ivec4 shape;
};
layout(std430, binding = 0) buffer Block0 { ivec4 b_bodies[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { ivec4 b_spins[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(Axes rows(ivec4 q) {
    int xx = ((q.x * q.x) >> 14u);
    int yy = ((q.y * q.y) >> 14u);
    int zz = ((q.z * q.z) >> 14u);
    int xy = ((q.x * q.y) >> 14u);
    int xz = ((q.x * q.z) >> 14u);
    int yz = ((q.y * q.z) >> 14u);
    int xw = ((q.x * q.w) >> 14u);
    int yw = ((q.y * q.w) >> 14u);
    int zw = ((q.z * q.w) >> 14u);
    return Axes(ivec3((16384 - (2 * (yy + zz))), (2 * (xy - zw)), (2 * (xz + yw))), ivec3((2 * (xy + zw)), (16384 - (2 * (xx + zz))), (2 * (yz - xw))), ivec3((2 * (xz - yw)), (2 * (yz + xw)), (16384 - (2 * (xx + yy)))));
}

)"),
NEMI_COMPUTE_GLSL(R"(int part_of(int a, int h) {
    return ((abs(a) * (h >> 14u)) + ((abs(a) * (h & 16383)) >> 14u));
}

)"),
NEMI_COMPUTE_GLSL(R"(int along(ivec3 row, ivec3 h_1) {
    int _e4 = part_of(row.x, h_1.x);
    int _e7 = part_of(row.y, h_1.y);
    int _e11 = part_of(row.z, h_1.z);
    return ((_e4 + _e7) + _e11);
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec4 extent(ivec4 q_1, ivec4 half_) {
    Axes _e2 = rows(q_1);
    int _e5 = along(_e2.x, half_.xyz);
    int _e8 = along(_e2.y, half_.xyz);
    int _e11 = along(_e2.z, half_.xyz);
    return ivec4(_e5, _e8, _e11, 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint whole_root(uint a_1) {
    uint n = 0u;
    uint r = 0u;
    uint b = 1073741824u;
    n = a_1;
    while(true) {
        uint _e6 = b;
        uint _e7 = n;
        if ((_e6 > _e7)) {
        } else {
            break;
        }
        {
            uint _e9 = b;
            b = (_e9 >> 2u);
        }
    }
    while(true) {
        uint _e12 = b;
        if ((_e12 != 0u)) {
        } else {
            break;
        }
        {
            uint _e15 = n;
            uint _e16 = r;
            uint _e17 = b;
            if ((_e15 >= (_e16 + _e17))) {
                uint _e20 = n;
                uint _e21 = r;
                uint _e22 = b;
                n = (_e20 - (_e21 + _e22));
                uint _e25 = r;
                uint _e28 = b;
                r = ((_e25 >> 1u) + _e28);
            } else {
                uint _e30 = r;
                r = (_e30 >> 1u);
            }
            uint _e33 = b;
            b = (_e33 >> 2u);
        }
    }
    uint _e36 = r;
    return _e36;
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec4 turned(ivec4 q_2, ivec4 w) {
    int x = (q_2.x + ((((w.x * q_2.w) + (w.y * q_2.z)) - (w.z * q_2.y)) >> 15u));
    int y = (q_2.y + ((((-(w.x) * q_2.z) + (w.y * q_2.w)) + (w.z * q_2.x)) >> 15u));
    int z = (q_2.z + ((((w.x * q_2.y) - (w.y * q_2.x)) + (w.z * q_2.w)) >> 15u));
    int s = (q_2.w + ((((-(w.x) * q_2.x) - (w.y * q_2.y)) - (w.z * q_2.z)) >> 15u));
    uint _e75 = whole_root((((uint((x * x)) + uint((y * y))) + uint((z * z))) + uint((s * s))));
    int l = int(_e75);
    if ((l == 0)) {
        return ivec4(0, 0, 0, 16384);
    }
    return ivec4(((x * 16384) / l), ((y * 16384) / l), ((z * 16384) / l), ((s * 16384) / l));
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec4 fall_over(ivec4 q_3, ivec4 half_1, ivec4 spin_3, int rate) {
    ivec3 axis_1 = ivec3(0);
    int least = 0;
    if ((rate <= 0)) {
        return ivec4(spin_3.xyz, 1);
    }
    Axes _e9 = rows(q_3);
    axis_1 = ivec3(_e9.x.x, _e9.y.x, _e9.z.x);
    least = half_1.x;
    int _e21 = least;
    if ((half_1.y < _e21)) {
        axis_1 = ivec3(_e9.x.y, _e9.y.y, _e9.z.y);
        least = half_1.y;
    }
    int _e32 = least;
    if ((half_1.z < _e32)) {
        axis_1 = ivec3(_e9.x.z, _e9.y.z, _e9.z.z);
    }
    int _e42 = axis_1.y;
    if ((abs(_e42) >= 16220)) {
        return ivec4(spin_3.xyz, 1);
    }
    int _e50 = axis_1.y;
    int way_1 = ((_e50 >= 0) ? 1 : -1);
    int _e58 = axis_1.z;
    int _e64 = axis_1.x;
    return ivec4((((-(way_1) * _e58) * rate) / 16384), 0, (((way_1 * _e64) * rate) / 16384), 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_slow(ivec4 speed_3, int limit) {
    return (((abs(speed_3.x) + abs(speed_3.y)) + abs(speed_3.z)) < limit);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    ivec4 at = ivec4(0);
    ivec4 rest = ivec4(0);
    ivec4 speed = ivec4(0);
    ivec4 turn = ivec4(0);
    ivec4 spin = ivec4(0);
    ivec4 size = ivec4(0, 0, 0, 0);
    bool local = false;
    Params params = b_params;
    uint i = id.x;
    if ((i >= uint(params.limits.z))) {
        return;
    }
    ivec4 _e12 = b_bodies[(i * 4u)];
    at = _e12;
    ivec4 _e20 = b_bodies[((i * 4u) + 1u)];
    rest = _e20;
    ivec4 _e28 = b_bodies[((i * 4u) + 2u)];
    speed = _e28;
    ivec4 half_2 = b_bodies[((i * 4u) + 3u)];
    ivec4 _e41 = b_spins[(i * 3u)];
    turn = _e41;
    ivec4 _e49 = b_spins[((i * 3u) + 1u)];
    spin = _e49;
    int _e52 = at.w;
    if (((_e52 & 2) != 0)) {
        return;
    }
    int _e58 = rest.w;
    if ((_e58 >= params.limits.y)) {
        int _e68 = at.w;
        b_bodies[(i * 4u)].w = (_e68 | 2);
        return;
    }
    int _e72 = rest.w;
    rest.w = (_e72 + 1);
    int _e82 = at.w;
    if (((_e82 & 1) != 0)) {
        ivec4 _e87 = turn;
        ivec4 _e88 = extent(_e87, half_2);
        size = _e88;
    } else {
        int _e90 = speed.y;
        speed.y = (_e90 - params.motion.x);
        ivec3 limit_1 = ivec3(4194304, 4194304, 4194304);
        ivec4 _e98 = speed;
        int _e103 = speed.w;
        speed = ivec4(min(max(_e98.xyz, -(limit_1)), limit_1), _e103);
        ivec4 _e105 = rest;
        ivec4 _e107 = speed;
        ivec3 sum = (_e105.xyz + _e107.xyz);
        int _e111 = at.x;
        int _e117 = at.y;
        int _e123 = at.z;
        int _e129 = at.w;
        at = ivec4((_e111 + (sum.x >> 8u)), (_e117 + (sum.y >> 8u)), (_e123 + (sum.z >> 8u)), _e129);
        int _e141 = rest.w;
        rest = ivec4((sum.x & 255), (sum.y & 255), (sum.z & 255), _e141);
        int _e144 = spin.x;
        int _e146 = spin.y;
        int _e149 = spin.z;
        if ((((_e144 | _e146) | _e149) != 0)) {
            ivec4 _e153 = turn;
            ivec4 _e154 = spin;
            ivec4 _e155 = turned(_e153, _e154);
            turn = _e155;
        }
        ivec4 _e156 = turn;
        ivec4 _e157 = extent(_e156, half_2);
        size = _e157;
        int _e159 = at.y;
        int _e161 = size.y;
        if (((_e159 - _e161) < params.motion.y)) {
            int _e170 = size.y;
            at.y = (params.motion.y + _e170);
            rest.y = 0;
            int _e175 = speed.x;
            int _e182 = speed.y;
            int _e190 = speed.z;
            int _e197 = speed.w;
            speed = ivec4(((_e175 * params.motion.w) / 256), ((-(_e182) * params.motion.z) / 256), ((_e190 * params.motion.w) / 256), _e197);
            ivec4 _e199 = spin;
            int _e208 = spin.w;
            spin = ivec4(((_e199.xyz * params.motion.w) / ivec3(512)), _e208);
            ivec4 _e210 = turn;
            ivec4 _e211 = spin;
            ivec4 _e214 = fall_over(_e210, half_2, _e211, params.shape.x);
            spin = ivec4(_e214.xyz, 0);
            if ((_e214.w != 0)) {
                ivec4 _e223 = speed;
                bool _e226 = is_slow(_e223, params.limits.x);
                local = _e226;
            } else {
                local = false;
            }
            bool _e228 = local;
            if (_e228) {
                int _e230 = speed.w;
                speed = ivec4(0, 0, 0, _e230);
                int _e236 = rest.w;
                rest = ivec4(0, 0, 0, _e236);
                int _e242 = spin.w;
                spin = ivec4(0, 0, 0, _e242);
                int _e249 = at.w;
                at.w = (_e249 | 1);
            }
        }
        int _e254 = at.x;
        int _e257 = size.x;
        int _e261 = at.y;
        int _e264 = size.y;
        int _e269 = at.z;
        int _e272 = size.z;
        if ((((abs(_e254) > (1073741824 - _e257)) || (abs(_e261) > (1073741824 - _e264))) || (abs(_e269) > (1073741824 - _e272)))) {
            int _e278 = at.w;
            at.w = (_e278 | 2);
        }
    }
    ivec4 _e285 = at;
    b_bodies[(i * 4u)] = _e285;
    ivec4 _e292 = rest;
    b_bodies[((i * 4u) + 1u)] = _e292;
    ivec4 _e299 = speed;
    b_bodies[((i * 4u) + 2u)] = _e299;
    ivec4 _e304 = turn;
    b_spins[(i * 3u)] = _e304;
    ivec4 _e311 = spin;
    b_spins[((i * 3u) + 1u)] = _e311;
    ivec4 _e318 = size;
    b_spins[((i * 3u) + 2u)] = _e318;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    ivec4 motion;
    ivec4 limits;
    ivec4 shape;
};
layout(std430, binding = 0) readonly buffer Block0 { ivec4 b_bodies[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { ivec4 b_spins[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { ivec4 b_boxes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { ivec4 b_contacts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    ivec4 speed_1 = ivec4(0);
    ivec4 spin_1 = ivec4(0);
    ivec3 up = ivec3(0, 0, 0);
    ivec3 down = ivec3(0, 0, 0);
    int flags = 0;
    int k = 0;
    ivec4 other = ivec4(0);
    ivec4 other_size = ivec4(0);
    ivec4 other_speed = ivec4(0);
    bool moves = false;
    int axis = 0;
    int depth = 0;
    int way = 0;
    bool local_1 = false;
    Params params = b_params;
    uint i = id_1.x;
    uint count = uint(params.limits.z);
    if ((i >= count)) {
        return;
    }
    ivec4 at_2 = b_bodies[(i * 4u)];
    ivec4 size_1 = b_spins[((i * 3u) + 2u)];
    ivec4 _e26 = b_bodies[((i * 4u) + 2u)];
    speed_1 = _e26;
    ivec4 _e34 = b_spins[((i * 3u) + 1u)];
    spin_1 = _e34;
    if (((at_2.w & 3) == 0)) {
        int k_end1_ = (params.limits.z + params.limits.w);
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e347 = k;
                k = (_e347 + 1);
            }
            loop_init = false;
            int _e60 = k;
            if ((_e60 < k_end1_)) {
            } else {
                break;
            }
            {
                int _e62 = k;
                uint j = uint(_e62);
                if ((j == i)) {
                    continue;
                }
                other = ivec4(0, 0, 0, 0);
                ivec4 _e71 = other;
                other_size = _e71;
                ivec4 _e73 = other;
                other_speed = _e73;
                moves = false;
                if ((j < count)) {
                    ivec4 _e82 = b_bodies[(j * 4u)];
                    other = _e82;
                    int _e84 = other.w;
                    if (((_e84 & 6) != 0)) {
                        continue;
                    }
                    ivec4 _e95 = b_spins[((j * 3u) + 2u)];
                    other_size = _e95;
                    int _e97 = other.w;
                    moves = ((_e97 & 1) == 0);
                    bool _e102 = moves;
                    if (_e102) {
                        ivec4 _e109 = b_bodies[((j * 4u) + 2u)];
                        other_speed = _e109;
                    }
                } else {
                    ivec4 _e115 = b_boxes[((j - count) * 2u)];
                    other = _e115;
                    ivec4 _e123 = b_boxes[(((j - count) * 2u) + 1u)];
                    other_size = _e123;
                }
                ivec4 _e125 = other;
                ivec3 d = (at_2.xyz - _e125.xyz);
                ivec4 _e129 = other_size;
                ivec3 deep = ((size_1.xyz + _e129.xyz) - abs(d));
                if ((((deep.x < 0) || (deep.y < 0)) || (deep.z < 0))) {
                    continue;
                }
                axis = 0;
                depth = deep.x;
                int _e150 = depth;
                if ((deep.y < _e150)) {
                    axis = 1;
                    depth = deep.y;
                }
                int _e155 = depth;
                if ((deep.z < _e155)) {
                    axis = 2;
                    depth = deep.z;
                }
                if (((at_2.w & 4) != 0)) {
                    int _e164 = depth;
                    if ((_e164 > 0)) {
                        int _e167 = flags;
                        flags = (_e167 | 4);
                    }
                    continue;
                }
                int _e170 = axis;
                way = ((d[_e170] > 0) ? 1 : -1);
                int _e178 = axis;
                if ((d[_e178] == 0)) {
                    way = (((j < count) && (i < j)) ? -1 : 1);
                }
                int _e188 = depth;
                int _e189 = depth;
                bool _e194 = moves;
                int amount = (_e194 ? ((_e189 + 1) / 2) : _e188);
                int _e196 = way;
                if ((_e196 > 0)) {
                    int _e199 = axis;
                    int _e201 = axis;
                    int _e203 = up[_e201];
                    up[_e199] = max(_e203, amount);
                } else {
                    int _e205 = axis;
                    int _e207 = axis;
                    int _e209 = down[_e207];
                    down[_e205] = max(_e209, amount);
                }
                int _e211 = flags;
                flags = (_e211 | 1);
                bool _e214 = moves;
                int _e216 = axis;
                int _e220 = way;
                bool on_top = ((!(_e214) && (_e216 == 1)) && (_e220 > 0));
                if (on_top) {
                    int _e229 = other_size.x;
                    int _e234 = other_size.z;
                    local_1 = ((abs(d.x) > _e229) || (abs(d.z) > _e234));
                } else {
                    local_1 = false;
                }
                bool over_edge = local_1;
                if ((on_top && !(over_edge))) {
                    int _e241 = flags;
                    flags = (_e241 | 2);
                }
                int _e244 = axis;
                int own = speed_1[_e244];
                int _e247 = axis;
                int _e249 = other_speed[_e247];
                int _e251 = way;
                if ((((own - _e249) * _e251) < 0)) {
                    bool _e255 = moves;
                    if (_e255) {
                        int _e256 = axis;
                        int _e258 = axis;
                        int _e260 = other_speed[_e258];
                        speed_1[_e256] = ((own + _e260) / 2);
                    } else {
                        ivec4 _e264 = speed_1;
                        int _e273 = speed_1.w;
                        speed_1 = ivec4(((_e264.xyz * params.motion.w) / ivec3(256)), _e273);
                        int _e275 = axis;
                        speed_1[_e275] = ((-(own) * params.motion.z) / 256);
                    }
                }
                ivec4 _e283 = spin_1;
                int _e292 = spin_1.w;
                spin_1 = ivec4(((_e283.xyz * params.motion.w) / ivec3(512)), _e292);
                if (over_edge) {
                    int slide = (params.motion.x * 4);
                    int _e301 = other_size.x;
                    if ((abs(d.x) > _e301)) {
                        int _e305 = speed_1.x;
                        int _e309 = speed_1.x;
                        speed_1.x = ((d.x > 0) ? max(_e309, slide) : min(_e305, -(slide)));
                        spin_1.z = ((d.x > 0) ? -512 : 512);
                    }
                    int _e325 = other_size.z;
                    if ((abs(d.z) > _e325)) {
                        int _e329 = speed_1.z;
                        int _e333 = speed_1.z;
                        speed_1.z = ((d.z > 0) ? max(_e333, slide) : min(_e329, -(slide)));
                        spin_1.x = ((d.z > 0) ? 512 : -512);
                    }
                }
            }
        }
    }
    ivec3 _e353 = up;
    ivec3 _e354 = down;
    int _e356 = flags;
    b_contacts[(i * 3u)] = ivec4((_e353 - _e354), _e356);
    ivec4 _e364 = speed_1;
    b_contacts[((i * 3u) + 1u)] = _e364;
    ivec4 _e371 = spin_1;
    b_contacts[((i * 3u) + 2u)] = _e371;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { ivec4 b_contacts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    ivec4 at_1 = ivec4(0);
    ivec4 speed_2 = ivec4(0);
    ivec4 spin_2 = ivec4(0);
    bool local_2 = false;
    Params params = b_params;
    uint i = id_2.x;
    if ((i >= uint(params.limits.z))) {
        return;
    }
    ivec4 push = b_contacts[(i * 3u)];
    ivec4 _e17 = b_bodies[(i * 4u)];
    at_1 = _e17;
    int _e20 = at_1.w;
    if (((_e20 & 2) != 0)) {
        return;
    }
    int _e26 = at_1.w;
    if (((_e26 & 4) != 0)) {
        int _e37 = at_1.w;
        if ((((push.w & 4) == 0) || ((_e37 & 1) != 0))) {
            int _e49 = at_1.w;
            b_bodies[(i * 4u)].w = (_e49 - 4);
        }
        return;
    }
    int _e58 = at_1.w;
    if ((((push.w & 1) == 0) || ((_e58 & 1) != 0))) {
        return;
    }
    ivec4 _e70 = b_contacts[((i * 3u) + 1u)];
    speed_2 = _e70;
    ivec4 _e78 = b_contacts[((i * 3u) + 2u)];
    spin_2 = _e78;
    ivec4 _e80 = at_1;
    int _e85 = at_1.w;
    at_1 = ivec4((_e80.xyz + push.xyz), _e85);
    if (((push.w & 2) != 0)) {
        ivec4 _e96 = b_spins[(i * 3u)];
        ivec4 _e103 = b_bodies[((i * 4u) + 3u)];
        ivec4 _e104 = spin_2;
        ivec4 _e107 = fall_over(_e96, _e103, _e104, params.shape.x);
        spin_2 = ivec4(_e107.xyz, 0);
        if ((_e107.w != 0)) {
            ivec4 _e116 = speed_2;
            bool _e119 = is_slow(_e116, params.limits.x);
            local_2 = _e119;
        } else {
            local_2 = false;
        }
        bool _e121 = local_2;
        if (_e121) {
            speed_2 = ivec4(0, 0, 0, 0);
            ivec4 _e127 = speed_2;
            spin_2 = _e127;
            int _e130 = at_1.w;
            at_1.w = (_e130 | 1);
            int _e146 = b_bodies[((i * 4u) + 1u)].w;
            b_bodies[((i * 4u) + 1u)] = ivec4(0, 0, 0, _e146);
        }
    }
    ivec4 _e155 = at_1;
    b_bodies[(i * 4u)] = _e155;
    ivec4 _e162 = speed_2;
    b_bodies[((i * 4u) + 2u)] = _e162;
    ivec4 _e169 = spin_2;
    b_spins[((i * 3u) + 1u)] = _e169;
    return;
}

)")};

inline Kernel moveBodies() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}), 2};
}

inline Kernel meet() {
    return {joined(kMetal, {0, 2, 12}),
            joined(kGlsl, {0, 13, 14, 15, 16, 3, 17}), 4};
}

inline Kernel settle() {
    return {joined(kMetal, {0, 1, 2, 3, 9, 10, 13}),
            joined(kGlsl, {0, 1, 2, 18, 3, 4, 10, 11, 19}), 3};
}

} // namespace nemi::compute::debris
