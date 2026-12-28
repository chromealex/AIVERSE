// Made by tools/fledge/shaders.py from sphere_lines.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::sphere_lines {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct S3_Walk {
    uint cell;
    uint cost;
    uint entered;
    bool clear;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 extra;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide op_add(S1_Wide a, S1_Wide b) {
    uint low = a.low + b.low;
    return S1_Wide{low, a.high + b.high + select(uint(0), uint(1), low < a.low)};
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide square_between(uint a, uint b) {
    uint d = uint(abs(int(a) - int(b)));
    return product_u32(d, d);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool below(S1_Wide a, S1_Wide b) {
    return (a.high < b.high) || ((a.high == b.high) && (a.low < b.low));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint samples(uint4 a, uint4 b, uint4 info) {
    S1_Wide chord2 = op_add(op_add(square_between(a.x, b.x), square_between(a.y, b.y)), square_between(a.z, b.z));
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Walk walk(uint cell) {
    return S3_Walk{cell, uint(0), uint(0), true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 between(uint4 a, uint4 b, uint k, uint n) {
    return int3(int3(a.xyz)) * int(n - k) + int3(int3(b.xyz)) * int(k);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool op_less(S1_Wide a, S1_Wide b) {
    if (a.high != b.high) {
        return int(a.high) < int(b.high);
    }
    return a.low < b.low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide wide(int a) {
    return S1_Wide{uint(a), uint(a >> 31)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool large(S1_Wide a) {
    S1_Wide most = S1_Wide{uint(16777216), uint(0)};
    return (!op_less(a, most)) || (!op_less(wide(-16777216), a));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide halved(S1_Wide a) {
    return S1_Wide{(a.low >> 1) | (a.high << 31), uint(int(a.high) >> 1)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide product(int a, int b) {
    S1_Wide p = product_u32(uint(a), uint(b));
    return S1_Wide{p.low, (p.high - select(uint(0), uint(b), a < 0)) - select(uint(0), uint(a), b < 0)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide along(uint4 a, int3 d) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint2 signed_(int a) {
    return uint2(uint(a), select(uint(0), uint(4294967295u), a < 0));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 result(S3_Walk w, uint goal) {
    return uint4(select(uint(0), uint(1), w.clear && (w.cell == goal)), w.cell, w.cost, w.entered);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint cell_of_buf0(const device uint4* centres, const device uint4* faces, const device uint* first, const device uint* neighbours, uint count, uint4 low, uint4 high) {
    S1_Wide x = S1_Wide{low.x, low.y};
    S1_Wide y = S1_Wide{low.z, low.w};
    S1_Wide z = S1_Wide{high.x, high.y};
    for (int k = 0, k_end4 = 64; k < k_end4; k++) {
        if ((large(x) || large(y)) || large(z)) {
            x = halved(x);
            y = halved(y);
            z = halved(z);
        }
    }
    int3 d = int3(int(x.low), int(y.low), int(z.low));
    int face = 0;
    S1_Wide best = along(faces[0], d);
    for (int f = 1, f_end5 = 20; f < f_end5; f++) {
        S1_Wide s = along(faces[f], d);
        if (op_less(best, s)) {
            best = s;
            face = f;
        }
    }
    uint last = count - 1u;
    uint cell = min(faces[face].w, last);
    S1_Wide near = along(centres[cell], d);
    bool moving = true;
    for (int step_ = 0, step__end6 = most_steps(count); step_ < step__end6; step_++) {
        if (!moving) {
            break;
        }
        uint next = cell;
        S1_Wide nearer = near;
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
            S1_Wide s = along(centres[other], d);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S3_Walk enter_buf1(const device uint* steps, S3_Walk w, uint cell) {
    if (cell == w.cell) {
        return w;
    }
    uint k = steps[w.cell];
    while (k < steps[w.cell + 1u]) {
        if (steps[k] == cell) {
            return S3_Walk{cell, w.cost + steps[k + 1u], w.entered + 1u, true};
        }
        k = k + 2u;
    }
    return S3_Walk{w.cell, w.cost, w.entered, false};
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
    S3_Walk w = walk(line.x);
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
NEMI_COMPUTE_GLSL(R"(struct S1_Wide {
    uint low;
    uint high;
};
struct S3_Walk {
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
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec4 b_lines[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_steps[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { uvec4 b_faces[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) readonly buffer Block4 { uint b_first[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) readonly buffer Block5 { uint b_neighbours[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 6) buffer Block6 { uvec4 b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide op_add(S1_Wide a, S1_Wide b) {
    uint low_2 = (a.low + b.low);
    return S1_Wide(low_2, ((a.high + b.high) + ((low_2 < a.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide product_u32_(uint a_1, uint b_1) {
    uint a0_ = (a_1 & 65535u);
    uint a1_ = (a_1 >> 16u);
    uint b0_ = (b_1 & 65535u);
    uint b1_ = (b_1 >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S1_Wide(((p00_ & 65535u) | (middle << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide square_between(uint a_2, uint b_2) {
    uint d_1 = uint(abs((int(a_2) - int(b_2))));
    S1_Wide _e7 = product_u32_(d_1, d_1);
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint samples(uvec4 a_3, uvec4 b_3, uvec4 info) {
    uint chord = 0u;
    int k_1 = 0;
    S1_Wide _e5 = square_between(a_3.x, b_3.x);
    S1_Wide _e8 = square_between(a_3.y, b_3.y);
    S1_Wide _e9 = op_add(_e5, _e8);
    S1_Wide _e12 = square_between(a_3.z, b_3.z);
    S1_Wide _e13 = op_add(_e9, _e12);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e42 = k_1;
            k_1 = (_e42 + 1);
        }
        loop_init = false;
        int _e19 = k_1;
        if ((_e19 < 19)) {
        } else {
            break;
        }
        {
            uint _e21 = chord;
            int _e23 = k_1;
            uint c = (_e21 | (262144u >> uint(uint(_e23))));
            S1_Wide _e28 = product_u32_(c, c);
            if (!(((_e13.high < _e28.high) || ((_e13.high == _e28.high) && (_e13.low < _e28.low))))) {
                chord = c;
            }
        }
    }
    uint _e44 = chord;
    return (((_e44 * info.w) / info.z) + 1u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Wide a_4, S1_Wide b_4) {
    if ((a_4.high != b_4.high)) {
        return (int(a_4.high) < int(b_4.high));
    }
    return (a_4.low < b_4.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool large(S1_Wide a_5) {
    bool local = false;
    S1_Wide most = S1_Wide(16777216u, 0u);
    bool _e5 = op_less(a_5, most);
    if (!(!(_e5))) {
        bool _e15 = op_less(S1_Wide(uint(-16777216), uint((-16777216 >> 31u))), a_5);
        local = !(_e15);
    } else {
        local = true;
    }
    bool _e18 = local;
    return _e18;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide halved(S1_Wide a_6) {
    return S1_Wide(((a_6.low >> 1u) | (a_6.high << 31u)), uint((int(a_6.high) >> 1u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide product(int a_7, int b_5) {
    S1_Wide _e4 = product_u32_(uint(a_7), uint(b_5));
    return S1_Wide(_e4.low, ((_e4.high - ((a_7 < 0) ? uint(b_5) : 0u)) - ((b_5 < 0) ? uint(a_7) : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide along(uvec4 a_8, ivec3 d) {
    S1_Wide _e5 = product(int(a_8.x), d.x);
    S1_Wide _e9 = product(int(a_8.y), d.y);
    S1_Wide _e10 = op_add(_e5, _e9);
    S1_Wide _e14 = product(int(a_8.z), d.z);
    S1_Wide _e15 = op_add(_e10, _e14);
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(int most_steps(uint cells_var) {
    uint r = 0u;
    int k_2 = 0;
    int k_3 = 0;
    r = uint(sqrt(float(cells_var)));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e18 = k_2;
            k_2 = (_e18 + 1);
        }
        loop_init_1 = false;
        int _e8 = k_2;
        if ((_e8 < 2)) {
        } else {
            break;
        }
        {
            uint _e10 = r;
            uint _e11 = r;
            if (((_e10 * _e11) > cells_var)) {
                uint _e14 = r;
                r = (_e14 - 1u);
            }
        }
    }
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e37 = k_3;
            k_3 = (_e37 + 1);
        }
        loop_init_2 = false;
        int _e23 = k_3;
        if ((_e23 < 2)) {
        } else {
            break;
        }
        {
            uint _e25 = r;
            uint _e28 = r;
            if ((((_e25 + 1u) * (_e28 + 1u)) <= cells_var)) {
                uint _e33 = r;
                r = (_e33 + 1u);
            }
        }
    }
    uint _e39 = r;
    return int(((_e39 / 2u) + 16u));
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 signed(int a_9) {
    return uvec2(uint(a_9), ((a_9 < 0) ? 4294967295u : 0u));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint cell_of_buf0_(uint count, uvec4 low, uvec4 high) {
    S1_Wide x = S1_Wide(0u, 0u);
    S1_Wide y = S1_Wide(0u, 0u);
    S1_Wide z = S1_Wide(0u, 0u);
    int k_4 = 0;
    bool local_1 = false;
    bool local_2 = false;
    int face = 0;
    S1_Wide best = S1_Wide(0u, 0u);
    int f = 1;
    uint cell = 0u;
    S1_Wide near = S1_Wide(0u, 0u);
    bool moving = true;
    int step_ = 0;
    uint next = 0u;
    S1_Wide nearer = S1_Wide(0u, 0u);
    int t = 0;
    bool local_3 = false;
    x = S1_Wide(low.x, low.y);
    y = S1_Wide(low.z, low.w);
    z = S1_Wide(high.x, high.y);
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e43 = k_4;
            k_4 = (_e43 + 1);
        }
        loop_init_3 = false;
        int _e18 = k_4;
        if ((_e18 < 64)) {
        } else {
            break;
        }
        {
            S1_Wide _e20 = x;
            bool _e21 = large(_e20);
            if (!(_e21)) {
                S1_Wide _e25 = y;
                bool _e26 = large(_e25);
                local_1 = _e26;
            } else {
                local_1 = true;
            }
            bool _e28 = local_1;
            if (!(_e28)) {
                S1_Wide _e32 = z;
                bool _e33 = large(_e32);
                local_2 = _e33;
            } else {
                local_2 = true;
            }
            bool _e35 = local_2;
            if (_e35) {
                S1_Wide _e36 = x;
                S1_Wide _e37 = halved(_e36);
                x = _e37;
                S1_Wide _e38 = y;
                S1_Wide _e39 = halved(_e38);
                y = _e39;
                S1_Wide _e40 = z;
                S1_Wide _e41 = halved(_e40);
                z = _e41;
            }
        }
    }
    uint _e46 = x.low;
    uint _e49 = y.low;
    uint _e52 = z.low;
    ivec3 d_2 = ivec3(int(_e46), int(_e49), int(_e52));
    uvec4 _e59 = b_faces[0];
    S1_Wide _e60 = along(_e59, d_2);
    best = _e60;
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e76 = f;
            f = (_e76 + 1);
        }
        loop_init_4 = false;
        int _e65 = f;
        if ((_e65 < 20)) {
        } else {
            break;
        }
        {
            int _e68 = f;
            uvec4 _e70 = b_faces[_e68];
            S1_Wide _e71 = along(_e70, d_2);
            S1_Wide _e72 = best;
            bool _e73 = op_less(_e72, _e71);
            if (_e73) {
                best = _e71;
                int _e74 = f;
                face = _e74;
            }
        }
    }
    uint last = (count - 1u);
    int _e81 = face;
    uint _e84 = b_faces[_e81].w;
    cell = min(_e84, last);
    uint _e88 = cell;
    uvec4 _e90 = b_centres[_e88];
    S1_Wide _e91 = along(_e90, d_2);
    near = _e91;
    int _e95 = most_steps(count);
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e158 = step_;
            step_ = (_e158 + 1);
        }
        loop_init_5 = false;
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
            uint _e102 = cell;
            next = _e102;
            S1_Wide _e104 = near;
            nearer = _e104;
            uint _e107 = cell;
            uint start = b_first[_e107];
            uint _e111 = cell;
            uint _e115 = b_first[(_e111 + 1u)];
            uint end = min(_e115, (start + 6u));
            t = 0;
            bool loop_init_6 = true;
            while(true) {
                if (!loop_init_6) {
                    int _e150 = t;
                    t = (_e150 + 1);
                }
                loop_init_6 = false;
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
                    S1_Wide _e135 = along(_e134, d_2);
                    S1_Wide _e136 = nearer;
                    bool _e137 = op_less(_e136, _e135);
                    if (!(_e137)) {
                        S1_Wide _e141 = nearer;
                        bool _e142 = op_less(_e135, _e141);
                        uint _e144 = next;
                        local_3 = (!(_e142) && (other < _e144));
                    } else {
                        local_3 = true;
                    }
                    bool _e148 = local_3;
                    if (_e148) {
                        next = other;
                        nearer = _e135;
                    }
                }
            }
            uint _e152 = next;
            uint _e153 = cell;
            moving = (_e152 != _e153);
            uint _e155 = next;
            cell = _e155;
            S1_Wide _e156 = nearer;
            near = _e156;
        }
    }
    uint _e160 = cell;
    return _e160;
}

)"),
NEMI_COMPUTE_GLSL(R"(S3_Walk enter_buf1_(S3_Walk w_1, uint cell_1) {
    uint k_5 = 0u;
    if ((cell_1 == w_1.cell)) {
        return w_1;
    }
    uint _e7 = b_steps[w_1.cell];
    k_5 = _e7;
    while(true) {
        uint _e9 = k_5;
        uint _e15 = b_steps[(w_1.cell + 1u)];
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
                return S3_Walk(cell_1, (w_1.cost + _e28), (w_1.entered + 1u), true);
            }
            uint _e35 = k_5;
            k_5 = (_e35 + 2u);
        }
    }
    return S3_Walk(w_1.cell, w_1.cost, w_1.entered, false);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    S3_Walk w = S3_Walk(0u, 0u, 0u, false);
    uint k = 1u;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.x)) {
        return;
    }
    uvec4 line = b_lines[i];
    uvec4 a_12_ = b_centres[line.x];
    uvec4 b_13_ = b_centres[line.y];
    uint _e19 = samples(a_12_, b_13_, params.info);
    if ((_e19 > params.extra.x)) {
        b_results[i] = uvec4(0u, line.x, 0u, 0u);
        return;
    }
    uint cell_11_ = line.x;
    w = S3_Walk(cell_11_, 0u, 0u, true);
    while(true) {
        bool _e39 = w.clear;
        uint _e40 = k;
        if ((_e39 && (_e40 <= _e19))) {
        } else {
            break;
        }
        {
            uint k_14_ = k;
            ivec3 p = ((ivec3(ivec3(a_12_.xyz)) * int((_e19 - k_14_))) + (ivec3(ivec3(b_13_.xyz)) * int(k_14_)));
            S3_Walk _e56 = w;
            uvec2 _e60 = signed(p.x);
            uvec2 _e62 = signed(p.y);
            uvec2 _e65 = signed(p.z);
            uvec2 _e67 = signed(p.z);
            uint _e69 = cell_of_buf0_(params.info.y, uvec4(_e60, _e62), uvec4(_e65, _e67));
            S3_Walk _e70 = enter_buf1_(_e56, _e69);
            w = _e70;
            uint _e71 = k;
            k = (_e71 + 1u);
        }
    }
    S3_Walk w_16_ = w;
    uint goal_17_ = line.y;
    b_results[i] = uvec4(((w_16_.clear && (w_16_.cell == goal_17_)) ? 1u : 0u), w_16_.cell, w_16_.cost, w_16_.entered);
    return;
}

)")};

inline Kernel lineGeodesic() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22}), 7};
}

} // namespace nemi::compute::sphere_lines
