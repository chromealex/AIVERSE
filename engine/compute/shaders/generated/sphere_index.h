// Made by tools/fledge/shaders.py from sphere_index.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::sphere_index {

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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide square(uint a) {
    return product_u32(a, a);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool below(S1_Wide a, S1_Wide b) {
    return (a.high < b.high) || ((a.high == b.high) && (a.low < b.low));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide op_add(S1_Wide a, S1_Wide b) {
    uint low = a.low + b.low;
    return S1_Wide{low, (a.high + b.high) + select(uint(0), uint(1), low < a.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide square_between(int a, int b) {
    if (a >= b) {
        return square(uint(a - b));
    }
    return square(uint(b - a));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide chord2(int4 a, int4 b) {
    return op_add(op_add(square_between(a.x, b.x), square_between(a.y, b.y)), square_between(a.z, b.z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint keep_buf0(device uint* rows, uint row, uint most, uint count, uint id) {
    uint kept = min(count, most);
    uint at = row + min(kept + 1u, most);
    if ((kept == most) && (rows[at] <= id)) {
        return count + 1u;
    }
    uint below_var = rows[at - 1u];
    while ((at > (row + 1u)) && (below_var > id)) {
        rows[at] = below_var;
        at = at - 1u;
        below_var = rows[at - 1u];
    }
    rows[at] = id;
    return count + 1u;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device int4* cells [[buffer(0)]], const device uint* first [[buffer(1)]], const device int4* points [[buffer(2)]], const device int4* queries [[buffer(3)]], device uint* results [[buffer(4)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    int4 q = queries[i];
    uint chord = uint(q.w);
    S1_Wide near = square(chord);
    uint most = params.info.y;
    uint row = i * (most + 1u);
    uint count = uint(0);
    if (((q.x != 0) || (q.y != 0)) || (q.z != 0)) {
        for (int n = 0, n_end1 = int(params.info.z); n < n_end1; n++) {
            uint c = uint(n);
            int4 cell = cells[c];
            if (below(square(uint(cell.w) + chord), chord2(cell, q))) {
                continue;
            }
            for (int j = int(first[c]), j_end2 = int(first[c + 1u]); j < j_end2; j++) {
                int4 p = points[j];
                if (below(near, chord2(p, q))) {
                    continue;
                }
                count = keep_buf0(results, row, most, count, uint(p.w));
            }
        }
    }
    results[row] = count;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool before(S1_Wide d, uint point, uint4 other) {
    S1_Wide o = S1_Wide{other.y, other.z};
    return below(d, o) || (((d.low == o.low) && (d.high == o.high)) && (point < other.x));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device int4* cells [[buffer(0)]], const device uint* first [[buffer(1)]], const device int4* points [[buffer(2)]], const device int4* queries [[buffer(3)]], device uint4* results [[buffer(4)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    int4 q = queries[i];
    uint most = params.info.y;
    uint row = i * most;
    uint count = uint(0);
    for (int s = 0, s_end1 = int(most); s < s_end1; s++) {
        results[row + uint(s)] = uint4(uint(4294967295u), uint(0), uint(0), uint(0));
    }
    if (((q.x == 0) && (q.y == 0)) && (q.z == 0)) {
        return;
    }
    for (int n = 0, n_end2 = int(params.info.z); n < n_end2; n++) {
        uint c = uint(n);
        if (count == most) {
            uint4 last = results[(row + most) - 1u];
            uint far = uint(sqrt(float(last.z) * 4294967300.0f + float(last.y))) + 2u;
            int4 cell = cells[c];
            if (below(square(uint(cell.w) + far), chord2(cell, q))) {
                continue;
            }
        }
        for (int j = int(first[c]), j_end3 = int(first[c + 1u]); j < j_end3; j++) {
            int4 p = points[j];
            S1_Wide d = chord2(p, q);
            uint point = uint(p.w);
            uint at = most - 1u;
            if (count == most) {
                if (!before(d, point, results[row + at])) {
                    continue;
                }
            } else {
                at = count;
                count = count + 1u;
            }
            for (int t = 0, t_end4 = int(most); t < t_end4; t++) {
                if (at == 0u) {
                    break;
                }
                uint4 other = results[(row + at) - 1u];
                if (!before(d, point, other)) {
                    break;
                }
                results[row + at] = other;
                at = at - 1u;
            }
            results[row + at] = uint4(point, d.low, d.high, uint(0));
        }
    }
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
layout(std430, binding = 0) readonly buffer Block0 { ivec4 b_cells[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_first[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { ivec4 b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { ivec4 b_queries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { uint b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide square(uint a) {
    uint a0_3_ = (a & 65535u);
    uint a1_4_ = (a >> 16u);
    uint b0_5_ = (a & 65535u);
    uint b1_6_ = (a >> 16u);
    uint p00_7_ = (a0_3_ * b0_5_);
    uint p01_8_ = (a0_3_ * b1_6_);
    uint p10_9_ = (a1_4_ * b0_5_);
    uint middle_10_ = (((p00_7_ >> 16u) + (p01_8_ & 65535u)) + (p10_9_ & 65535u));
    return S1_Wide(((p00_7_ & 65535u) | (middle_10_ << 16u)), ((((a1_4_ * b1_6_) + (p01_8_ >> 16u)) + (p10_9_ >> 16u)) + (middle_10_ >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool below(S1_Wide a_1, S1_Wide b) {
    return ((a_1.high < b.high) || ((a_1.high == b.high) && (a_1.low < b.low)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide op_add(S1_Wide a_2, S1_Wide b_1) {
    uint low = (a_2.low + b_1.low);
    return S1_Wide(low, ((a_2.high + b_1.high) + ((low < a_2.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide square_between(int a_3, int b_2) {
    if ((a_3 >= b_2)) {
        S1_Wide _e5 = square(uint((a_3 - b_2)));
        return _e5;
    }
    S1_Wide _e8 = square(uint((b_2 - a_3)));
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide chord2_(ivec4 a_4, ivec4 b_3) {
    S1_Wide _e4 = square_between(a_4.x, b_3.x);
    S1_Wide _e7 = square_between(a_4.y, b_3.y);
    S1_Wide _e8 = op_add(_e4, _e7);
    S1_Wide _e11 = square_between(a_4.z, b_3.z);
    S1_Wide _e12 = op_add(_e8, _e11);
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint keep_buf0_(uint row, uint most, uint count_2, uint id_2) {
    uint at_1 = 0u;
    bool local = false;
    uint below_var = 0u;
    uint kept = min(count_2, most);
    at_1 = (row + min((kept + 1u), most));
    if ((kept == most)) {
        uint _e14 = at_1;
        uint _e16 = b_results[_e14];
        local = (_e16 <= id_2);
    } else {
        local = false;
    }
    bool _e19 = local;
    if (_e19) {
        return (count_2 + 1u);
    }
    uint _e23 = at_1;
    uint _e27 = b_results[(_e23 - 1u)];
    below_var = _e27;
    while(true) {
        uint _e29 = at_1;
        uint _e33 = below_var;
        if (((_e29 > (row + 1u)) && (_e33 > id_2))) {
        } else {
            break;
        }
        {
            uint _e37 = at_1;
            uint _e39 = below_var;
            b_results[_e37] = _e39;
            uint _e40 = at_1;
            at_1 = (_e40 - 1u);
            uint _e44 = at_1;
            uint _e48 = b_results[(_e44 - 1u)];
            below_var = _e48;
        }
    }
    uint _e50 = at_1;
    b_results[_e50] = id_2;
    return (count_2 + 1u);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint count = 0u;
    int n = 0;
    int j = 0;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.x)) {
        return;
    }
    ivec4 q = b_queries[i];
    uint chord = uint(q.w);
    S1_Wide _e12 = square(chord);
    uint most_1 = params.info.y;
    uint row_1 = (i * (most_1 + 1u));
    if ((((q.x != 0) || (q.y != 0)) || (q.z != 0))) {
        int n_end11_ = int(params.info.z);
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e76 = n;
                n = (_e76 + 1);
            }
            loop_init = false;
            int _e36 = n;
            if ((_e36 < n_end11_)) {
            } else {
                break;
            }
            {
                int _e38 = n;
                uint c = uint(_e38);
                ivec4 cell = b_cells[c];
                S1_Wide _e46 = square((uint(cell.w) + chord));
                S1_Wide _e47 = chord2_(cell, q);
                bool _e48 = below(_e46, _e47);
                if (_e48) {
                    continue;
                }
                uint _e53 = b_first[(c + 1u)];
                int j_end12_ = int(_e53);
                uint _e57 = b_first[c];
                j = int(_e57);
                bool loop_init_1 = true;
                while(true) {
                    if (!loop_init_1) {
                        int _e73 = j;
                        j = (_e73 + 1);
                    }
                    loop_init_1 = false;
                    int _e60 = j;
                    if ((_e60 < j_end12_)) {
                    } else {
                        break;
                    }
                    {
                        int _e63 = j;
                        ivec4 p = b_points[_e63];
                        S1_Wide _e66 = chord2_(p, q);
                        bool _e67 = below(_e12, _e66);
                        if (_e67) {
                            continue;
                        }
                        uint _e68 = count;
                        uint _e71 = keep_buf0_(row_1, most_1, _e68, uint(p.w));
                        count = _e71;
                    }
                }
            }
        }
    }
    uint _e80 = count;
    b_results[row_1] = _e80;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { uvec4 b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(bool before(S1_Wide d, uint point, uvec4 other) {
    bool local_1 = false;
    S1_Wide o = S1_Wide(other.y, other.z);
    bool _e6 = below(d, o);
    if (!(_e6)) {
        local_1 = (((d.low == o.low) && (d.high == o.high)) && (point < other.x));
    } else {
        local_1 = true;
    }
    bool _e21 = local_1;
    return _e21;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint count_1 = 0u;
    int s = 0;
    int n_1 = 0;
    int j_1 = 0;
    uint at = 0u;
    int t = 0;
    Params params = b_params;
    uint i = id_1.x;
    if ((i >= params.info.x)) {
        return;
    }
    ivec4 q = b_queries[i];
    uint most_1 = params.info.y;
    uint row_1 = (i * most_1);
    int s_end13_ = int(most_1);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e31 = s;
            s = (_e31 + 1);
        }
        loop_init = false;
        int _e18 = s;
        if ((_e18 < s_end13_)) {
        } else {
            break;
        }
        {
            int _e21 = s;
            b_results[(row_1 + uint(_e21))] = uvec4(4294967295u, 0u, 0u, 0u);
        }
    }
    if ((((q.x == 0) && (q.y == 0)) && (q.z == 0))) {
        return;
    }
    int n_end14_ = int(params.info.z);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e156 = n_1;
            n_1 = (_e156 + 1);
        }
        loop_init_1 = false;
        int _e49 = n_1;
        if ((_e49 < n_end14_)) {
        } else {
            break;
        }
        {
            int _e51 = n_1;
            uint c = uint(_e51);
            uint _e53 = count_1;
            if ((_e53 == most_1)) {
                uvec4 last = b_results[((row_1 + most_1) - 1u)];
                uint far = (uint(sqrt(((float(last.z) * 4294967300.0) + float(last.y)))) + 2u);
                ivec4 cell = b_cells[c];
                S1_Wide _e78 = square((uint(cell.w) + far));
                S1_Wide _e79 = chord2_(cell, q);
                bool _e80 = below(_e78, _e79);
                if (_e80) {
                    continue;
                }
            }
            uint _e85 = b_first[(c + 1u)];
            int j_end15_ = int(_e85);
            uint _e89 = b_first[c];
            j_1 = int(_e89);
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e153 = j_1;
                    j_1 = (_e153 + 1);
                }
                loop_init_2 = false;
                int _e92 = j_1;
                if ((_e92 < j_end15_)) {
                } else {
                    break;
                }
                {
                    int _e95 = j_1;
                    ivec4 p = b_points[_e95];
                    S1_Wide _e98 = chord2_(p, q);
                    uint point_1 = uint(p.w);
                    at = (most_1 - 1u);
                    uint _e104 = count_1;
                    if ((_e104 == most_1)) {
                        uint _e107 = at;
                        uvec4 _e110 = b_results[(row_1 + _e107)];
                        bool _e111 = before(_e98, point_1, _e110);
                        if (!(_e111)) {
                            continue;
                        }
                    } else {
                        uint _e113 = count_1;
                        at = _e113;
                        uint _e114 = count_1;
                        count_1 = (_e114 + 1u);
                    }
                    int t_end16_ = int(most_1);
                    t = 0;
                    bool loop_init_3 = true;
                    while(true) {
                        if (!loop_init_3) {
                            int _e142 = t;
                            t = (_e142 + 1);
                        }
                        loop_init_3 = false;
                        int _e120 = t;
                        if ((_e120 < t_end16_)) {
                        } else {
                            break;
                        }
                        {
                            uint _e122 = at;
                            if ((_e122 == 0u)) {
                                break;
                            }
                            uint _e126 = at;
                            uvec4 other_1 = b_results[((row_1 + _e126) - 1u)];
                            bool _e132 = before(_e98, point_1, other_1);
                            if (!(_e132)) {
                                break;
                            }
                            uint _e135 = at;
                            b_results[(row_1 + _e135)] = other_1;
                            uint _e138 = at;
                            at = (_e138 - 1u);
                        }
                    }
                    uint _e145 = at;
                    b_results[(row_1 + _e145)] = uvec4(point_1, _e98.low, _e98.high, 0u);
                }
            }
        }
    }
    return;
}

)")};

inline Kernel within() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13}), 5};
}

inline Kernel nearest() {
    return {joined(kMetal, {0, 1, 2, 5, 3, 4, 6, 7, 8, 11, 12}),
            joined(kGlsl, {0, 1, 2, 3, 4, 14, 6, 7, 8, 9, 10, 11, 15, 16}), 5};
}

} // namespace nemi::compute::sphere_index
