// Made by tools/fledge/shaders.py from mesh_voxels.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::mesh_voxels {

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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide wide(int a) {
    return S1_Wide{uint(a), uint(a >> 31)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool owned(int w, int4 a, int4 b) {
    int dx = b.x - a.x;
    int dy = b.y - a.y;
    return (w > 0) || ((w == 0) && ((dy > 0) || ((dy == 0) && (dx < 0))));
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
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device int4* corners [[buffer(0)]], const device uint4* triangles [[buffer(1)]], device uint* solid [[buffer(2)]], device uint* flags [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint nx = params.info.x;
    uint ny = params.info.y;
    if (i >= (nx * ny)) {
        return;
    }
    int x = 2 * int(i % nx) + 1;
    int y = 2 * int(i / nx) + 1;
    S1_Wide heights[64];
    for (int i_1 = 0; i_1 < 64; i_1++) { heights[i_1] = wide(0); }
    int areas[64];
    for (int i_2 = 0; i_2 < 64; i_2++) { areas[i_2] = 0; }
    int count = 0;
    for (int t = 0, t_end3 = int(params.info.w); t < t_end3; t++) {
        uint4 triangle = triangles[t];
        int4 a = corners[triangle.x];
        int4 b = corners[triangle.y];
        int4 c = corners[triangle.z];
        int wa = (c.x - b.x) * (y - b.y) - (c.y - b.y) * (x - b.x);
        int wb = (a.x - c.x) * (y - c.y) - (a.y - c.y) * (x - c.x);
        int wc = (b.x - a.x) * (y - a.y) - (b.y - a.y) * (x - a.x);
        int area = wa + wb + wc;
        if (area == 0) {
            continue;
        }
        if (area > 0) {
            if (((!owned(wa, b, c)) || (!owned(wb, c, a))) || (!owned(wc, a, b))) {
                continue;
            }
        } else {
            wa = -wa;
            wb = -wb;
            wc = -wc;
            if (((!owned(wa, c, b)) || (!owned(wb, a, c))) || (!owned(wc, b, a))) {
                continue;
            }
        }
        if (count >= 64) {
            flags[i] = 2u;
            return;
        }
        heights[count] = op_add(op_add(product(wa, a.z), product(wb, b.z)), product(wc, c.z));
        areas[count] = abs(area);
        count += 1;
    }
    flags[i] = 0u;
    for (int z = 0, z_end4 = int(params.info.z); z < z_end4; z++) {
        uint above = uint(0);
        for (int k = 0, k_end5 = count; k < k_end5; k++) {
            if (op_less(product(2 * z + 1, areas[k]), heights[k])) {
                above = above + 1u;
            }
        }
        solid[(((uint(z) * ny) + i / nx) * nx) + (i % nx)] = above & 1u;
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
layout(std430, binding = 0) readonly buffer Block0 { ivec4 b_corners[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec4 b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_solid[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_flags[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide wide(int a) {
    return S1_Wide(uint(a), uint((a >> 31u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool owned(int w, ivec4 a_1, ivec4 b) {
    bool local_4 = false;
    int dx = (b.x - a_1.x);
    int dy = (b.y - a_1.y);
    if (!((w > 0))) {
        local_4 = ((w == 0) && ((dy > 0) || ((dy == 0) && (dx < 0))));
    } else {
        local_4 = true;
    }
    bool _e26 = local_4;
    return _e26;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide op_add(S1_Wide a_2, S1_Wide b_1) {
    uint low = (a_2.low + b_1.low);
    return S1_Wide(low, ((a_2.high + b_1.high) + ((low < a_2.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide product(int a_3, int b_2) {
    uint a_1_ = uint(a_3);
    uint b_2_ = uint(b_2);
    uint a0_3_ = (a_1_ & 65535u);
    uint a1_4_ = (a_1_ >> 16u);
    uint b0_5_ = (b_2_ & 65535u);
    uint b1_6_ = (b_2_ >> 16u);
    uint p00_7_ = (a0_3_ * b0_5_);
    uint p01_8_ = (a0_3_ * b1_6_);
    uint p10_9_ = (a1_4_ * b0_5_);
    uint middle_10_ = (((p00_7_ >> 16u) + (p01_8_ & 65535u)) + (p10_9_ & 65535u));
    S1_Wide p = S1_Wide(((p00_7_ & 65535u) | (middle_10_ << 16u)), ((((a1_4_ * b1_6_) + (p01_8_ >> 16u)) + (p10_9_ >> 16u)) + (middle_10_ >> 16u)));
    return S1_Wide(p.low, ((p.high - ((a_3 < 0) ? uint(b_2) : 0u)) - ((b_2 < 0) ? uint(a_3) : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Wide a_4, S1_Wide b_3) {
    if ((a_4.high != b_3.high)) {
        return (int(a_4.high) < int(b_3.high));
    }
    return (a_4.low < b_3.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    S1_Wide heights[64] = S1_Wide[64](S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u), S1_Wide(0u, 0u));
    int areas[64] = int[64](0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    int count = 0;
    int t = 0;
    int wa = 0;
    int wb = 0;
    int wc = 0;
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    int z = 0;
    uint above = 0u;
    int k = 0;
    Params params = b_params;
    uint i = id.x;
    uint nx = params.info.x;
    uint ny = params.info.y;
    if ((i >= (nx * ny))) {
        return;
    }
    int x = ((2 * int((i - nx * (i / nx)))) + 1);
    int y = ((2 * int((i / nx))) + 1);
    S1_Wide _e23 = wide(0);
    S1_Wide _e25 = wide(0);
    S1_Wide _e27 = wide(0);
    S1_Wide _e29 = wide(0);
    S1_Wide _e31 = wide(0);
    S1_Wide _e33 = wide(0);
    S1_Wide _e35 = wide(0);
    S1_Wide _e37 = wide(0);
    S1_Wide _e39 = wide(0);
    S1_Wide _e41 = wide(0);
    S1_Wide _e43 = wide(0);
    S1_Wide _e45 = wide(0);
    S1_Wide _e47 = wide(0);
    S1_Wide _e49 = wide(0);
    S1_Wide _e51 = wide(0);
    S1_Wide _e53 = wide(0);
    S1_Wide _e55 = wide(0);
    S1_Wide _e57 = wide(0);
    S1_Wide _e59 = wide(0);
    S1_Wide _e61 = wide(0);
    S1_Wide _e63 = wide(0);
    S1_Wide _e65 = wide(0);
    S1_Wide _e67 = wide(0);
    S1_Wide _e69 = wide(0);
    S1_Wide _e71 = wide(0);
    S1_Wide _e73 = wide(0);
    S1_Wide _e75 = wide(0);
    S1_Wide _e77 = wide(0);
    S1_Wide _e79 = wide(0);
    S1_Wide _e81 = wide(0);
    S1_Wide _e83 = wide(0);
    S1_Wide _e85 = wide(0);
    S1_Wide _e87 = wide(0);
    S1_Wide _e89 = wide(0);
    S1_Wide _e91 = wide(0);
    S1_Wide _e93 = wide(0);
    S1_Wide _e95 = wide(0);
    S1_Wide _e97 = wide(0);
    S1_Wide _e99 = wide(0);
    S1_Wide _e101 = wide(0);
    S1_Wide _e103 = wide(0);
    S1_Wide _e105 = wide(0);
    S1_Wide _e107 = wide(0);
    S1_Wide _e109 = wide(0);
    S1_Wide _e111 = wide(0);
    S1_Wide _e113 = wide(0);
    S1_Wide _e115 = wide(0);
    S1_Wide _e117 = wide(0);
    S1_Wide _e119 = wide(0);
    S1_Wide _e121 = wide(0);
    S1_Wide _e123 = wide(0);
    S1_Wide _e125 = wide(0);
    S1_Wide _e127 = wide(0);
    S1_Wide _e129 = wide(0);
    S1_Wide _e131 = wide(0);
    S1_Wide _e133 = wide(0);
    S1_Wide _e135 = wide(0);
    S1_Wide _e137 = wide(0);
    S1_Wide _e139 = wide(0);
    S1_Wide _e141 = wide(0);
    S1_Wide _e143 = wide(0);
    S1_Wide _e145 = wide(0);
    S1_Wide _e147 = wide(0);
    S1_Wide _e149 = wide(0);
    heights = S1_Wide[64](_e23, _e25, _e27, _e29, _e31, _e33, _e35, _e37, _e39, _e41, _e43, _e45, _e47, _e49, _e51, _e53, _e55, _e57, _e59, _e61, _e63, _e65, _e67, _e69, _e71, _e73, _e75, _e77, _e79, _e81, _e83, _e85, _e87, _e89, _e91, _e93, _e95, _e97, _e99, _e101, _e103, _e105, _e107, _e109, _e111, _e113, _e115, _e117, _e119, _e121, _e123, _e125, _e127, _e129, _e131, _e133, _e135, _e137, _e139, _e141, _e143, _e145, _e147, _e149);
    int t_end13_ = int(params.info.w);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e364 = t;
            t = (_e364 + 1);
        }
        loop_init = false;
        int _e225 = t;
        if ((_e225 < t_end13_)) {
        } else {
            break;
        }
        {
            int _e228 = t;
            uvec4 triangle = b_triangles[_e228];
            ivec4 a_5 = b_corners[triangle.x];
            ivec4 b_4 = b_corners[triangle.y];
            ivec4 c = b_corners[triangle.z];
            wa = (((c.x - b_4.x) * (y - b_4.y)) - ((c.y - b_4.y) * (x - b_4.x)));
            wb = (((a_5.x - c.x) * (y - c.y)) - ((a_5.y - c.y) * (x - c.x)));
            wc = (((b_4.x - a_5.x) * (y - a_5.y)) - ((b_4.y - a_5.y) * (x - a_5.x)));
            int _e285 = wa;
            int _e286 = wb;
            int _e288 = wc;
            int area = ((_e285 + _e286) + _e288);
            if ((area == 0)) {
                continue;
            }
            if ((area > 0)) {
                int _e294 = wa;
                bool _e295 = owned(_e294, b_4, c);
                if (!(!(_e295))) {
                    int _e300 = wb;
                    bool _e301 = owned(_e300, c, a_5);
                    local = !(_e301);
                } else {
                    local = true;
                }
                bool _e304 = local;
                if (!(_e304)) {
                    int _e308 = wc;
                    bool _e309 = owned(_e308, a_5, b_4);
                    local_1 = !(_e309);
                } else {
                    local_1 = true;
                }
                bool _e312 = local_1;
                if (_e312) {
                    continue;
                }
            } else {
                int _e313 = wa;
                wa = -(_e313);
                int _e315 = wb;
                wb = -(_e315);
                int _e317 = wc;
                wc = -(_e317);
                int _e319 = wa;
                bool _e320 = owned(_e319, c, b_4);
                if (!(!(_e320))) {
                    int _e325 = wb;
                    bool _e326 = owned(_e325, a_5, c);
                    local_2 = !(_e326);
                } else {
                    local_2 = true;
                }
                bool _e329 = local_2;
                if (!(_e329)) {
                    int _e333 = wc;
                    bool _e334 = owned(_e333, b_4, a_5);
                    local_3 = !(_e334);
                } else {
                    local_3 = true;
                }
                bool _e337 = local_3;
                if (_e337) {
                    continue;
                }
            }
            int _e338 = count;
            if ((_e338 >= 64)) {
                b_flags[i] = 2u;
                return;
            }
            int _e344 = count;
            int _e346 = wa;
            S1_Wide _e348 = product(_e346, a_5.z);
            int _e349 = wb;
            S1_Wide _e351 = product(_e349, b_4.z);
            S1_Wide _e352 = op_add(_e348, _e351);
            int _e353 = wc;
            S1_Wide _e355 = product(_e353, c.z);
            S1_Wide _e356 = op_add(_e352, _e355);
            heights[_e344] = _e356;
            int _e357 = count;
            areas[_e357] = abs(area);
            int _e360 = count;
            count = (_e360 + 1);
        }
    }
    b_flags[i] = 0u;
    int z_end14_ = int(params.info.z);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e416 = z;
            z = (_e416 + 1);
        }
        loop_init_1 = false;
        int _e374 = z;
        if ((_e374 < z_end14_)) {
        } else {
            break;
        }
        {
            above = 0u;
            int k_end15_ = count;
            k = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e400 = k;
                    k = (_e400 + 1);
                }
                loop_init_2 = false;
                int _e381 = k;
                if ((_e381 < k_end15_)) {
                } else {
                    break;
                }
                {
                    int _e383 = z;
                    int _e388 = k;
                    int _e390 = areas[_e388];
                    S1_Wide _e391 = product(((2 * _e383) + 1), _e390);
                    int _e392 = k;
                    S1_Wide _e394 = heights[_e392];
                    bool _e395 = op_less(_e391, _e394);
                    if (_e395) {
                        uint _e396 = above;
                        above = (_e396 + 1u);
                    }
                }
            }
            int _e403 = z;
            uint _e412 = above;
            b_solid[((((uint(_e403) * ny) + (i / nx)) * nx) + (i - nx * (i / nx)))] = (_e412 & 1u);
        }
    }
    return;
}

)")};

inline Kernel voxels() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}), 4};
}

} // namespace nemi::compute::mesh_voxels
