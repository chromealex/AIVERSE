// Made by tools/fledge/shaders.py from flat_vision.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::flat_vision {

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
    int4 settings;
};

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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide op_add(S1_Wide a, S1_Wide b) {
    uint low = a.low + b.low;
    return S1_Wide{low, (a.high + b.high) + select(uint(0), uint(1), low < a.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int over(int a, int b) {
    int q = abs(a) / b;
    return select(q, -q, a < 0);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Wide op_mul(S1_Wide a, S1_Wide b) {
    S1_Wide p = product_u32(a.low, b.low);
    return S1_Wide{p.low, (p.high + product_u32(a.low, b.high).low) + product_u32(a.high, b.low).low};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* cells [[buffer(0)]], const device int* viewers [[buffer(1)]], device uint* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    int low = 0;
    int high = int(params.info.y) - 1;
    while (low < high) {
        int m = (low + high + 1) / 2;
        if (uint(viewers[m * 8 + 3]) <= i) {
            low = m;
        } else {
            high = m - 1;
        }
    }
    int v = low * 8;
    int radius = viewers[v + 2];
    int local = int(i) - viewers[v + 3];
    S1_Wide eye = S1_Wide{uint(viewers[v + 4]), uint(viewers[v + 5])};
    int side = 2 * radius + 1;
    int dx = (local % side) - radius;
    int dy = local / side - radius;
    int2 from = int2(viewers[v], viewers[v + 1]);
    int2 to = from + int2(dx, dy);
    int width = int(params.info.z);
    uint seen = uint(0);
    if (((((to.x >= 0) && (to.y >= 0)) && (to.x < width)) && (to.y < int(params.info.w))) && (dx * dx + dy * dy * params.settings.x <= radius * radius)) {
        int cell = (to.y * width + to.x) * 5;
        if (viewers[v + 6] == 1) {
            seen = select(uint(1), uint(0), op_less(eye, wide(int(cells[cell + 4]))));
        } else {
            S1_Wide target = op_add(S1_Wide{cells[cell + 2], cells[cell + 3]}, S1_Wide{uint(params.settings.y), uint(params.settings.z)});
            int steps = max(abs(dx), abs(dy));
            seen = uint(1);
            for (int step_ = 1, step__end1 = steps; step_ < step__end1; step_++) {
                int x = from.x + over(dx * step_ * 2 + select(-steps, steps, dx >= 0), 2 * steps);
                int y = from.y + over(dy * step_ * 2 + select(-steps, steps, dy >= 0), 2 * steps);
                int between = (y * width + x) * 5;
                S1_Wide ground = op_mul(S1_Wide{cells[between], cells[between + 1]}, wide(steps));
                if (op_less(op_add(op_mul(eye, wide(steps - step_)), op_mul(target, wide(step_))), ground)) {
                    seen = uint(0);
                    break;
                }
            }
        }
    }
    out[i] = seen;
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
    ivec4 settings;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_cells[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { int b_viewers[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool op_less(S1_Wide a, S1_Wide b) {
    if ((a.high != b.high)) {
        return (int(a.high) < int(b.high));
    }
    return (a.low < b.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide wide(int a_1) {
    return S1_Wide(uint(a_1), uint((a_1 >> 31u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide op_add(S1_Wide a_2, S1_Wide b_1) {
    uint low_1 = (a_2.low + b_1.low);
    return S1_Wide(low_1, ((a_2.high + b_1.high) + ((low_1 < a_2.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(int over(int a_3, int b_2) {
    int q = (abs(a_3) / b_2);
    return ((a_3 < 0) ? -(q) : q);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide product_u32_(uint a_4, uint b_3) {
    uint a0_ = (a_4 & 65535u);
    uint a1_ = (a_4 >> 16u);
    uint b0_ = (b_3 & 65535u);
    uint b1_ = (b_3 >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S1_Wide(((p00_ & 65535u) | (middle << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide op_mul(S1_Wide a_5, S1_Wide b_4) {
    S1_Wide _e4 = product_u32_(a_5.low, b_4.low);
    S1_Wide _e9 = product_u32_(a_5.low, b_4.high);
    S1_Wide _e14 = product_u32_(a_5.high, b_4.low);
    return S1_Wide(_e4.low, ((_e4.high + _e9.low) + _e14.low));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    int low = 0;
    int high = 0;
    uint seen = 0u;
    bool local = false;
    int step_ = 1;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.x)) {
        return;
    }
    high = (int(params.info.y) - 1);
    while(true) {
        int _e15 = low;
        int _e16 = high;
        if ((_e15 < _e16)) {
        } else {
            break;
        }
        {
            int _e18 = low;
            int _e19 = high;
            int m = (((_e18 + _e19) + 1) / 2);
            int _e31 = b_viewers[((m * 8) + 3)];
            if ((uint(_e31) <= i)) {
                low = m;
            } else {
                high = (m - 1);
            }
        }
    }
    int _e36 = low;
    int v = (_e36 * 8);
    int radius = b_viewers[(v + 2)];
    int _e49 = b_viewers[(v + 3)];
    int local_1 = (int(i) - _e49);
    int _e55 = b_viewers[(v + 4)];
    int _e61 = b_viewers[(v + 5)];
    S1_Wide eye = S1_Wide(uint(_e55), uint(_e61));
    int side = ((2 * radius) + 1);
    int dx = ((local_1 - side * (local_1 / side)) - radius);
    int dy = ((local_1 / side) - radius);
    int _e74 = b_viewers[v];
    int _e79 = b_viewers[(v + 1)];
    ivec2 from = ivec2(_e74, _e79);
    ivec2 to = (from + ivec2(dx, dy));
    int width = int(params.info.z);
    if (((((to.x >= 0) && (to.y >= 0)) && (to.x < width)) && (to.y < int(params.info.w)))) {
        local = (((dx * dx) + ((dy * dy) * params.settings.x)) <= (radius * radius));
    } else {
        local = false;
    }
    bool _e115 = local;
    if (_e115) {
        int cell = (((to.y * width) + to.x) * 5);
        int _e126 = b_viewers[(v + 6)];
        if ((_e126 == 1)) {
            uint _e135 = b_cells[(cell + 4)];
            S1_Wide _e137 = wide(int(_e135));
            bool _e138 = op_less(eye, _e137);
            seen = (_e138 ? 0u : 1u);
        } else {
            uint _e144 = b_cells[(cell + 2)];
            uint _e149 = b_cells[(cell + 3)];
            S1_Wide _e158 = op_add(S1_Wide(_e144, _e149), S1_Wide(uint(params.settings.y), uint(params.settings.z)));
            int step_end1_ = max(abs(dx), abs(dy));
            seen = 1u;
            bool loop_init = true;
            while(true) {
                if (!loop_init) {
                    int _e221 = step_;
                    step_ = (_e221 + 1);
                }
                loop_init = false;
                int _e165 = step_;
                if ((_e165 < step_end1_)) {
                } else {
                    break;
                }
                {
                    int _e168 = step_;
                    int _e179 = over((((dx * _e168) * 2) + ((dx >= 0) ? step_end1_ : -(step_end1_))), (2 * step_end1_));
                    int x = (from.x + _e179);
                    int _e182 = step_;
                    int _e193 = over((((dy * _e182) * 2) + ((dy >= 0) ? step_end1_ : -(step_end1_))), (2 * step_end1_));
                    int y = (from.y + _e193);
                    int between = (((y * width) + x) * 5);
                    uint _e201 = b_cells[between];
                    uint _e206 = b_cells[(between + 1)];
                    S1_Wide _e208 = wide(step_end1_);
                    S1_Wide _e209 = op_mul(S1_Wide(_e201, _e206), _e208);
                    int _e210 = step_;
                    S1_Wide _e212 = wide((step_end1_ - _e210));
                    S1_Wide _e213 = op_mul(eye, _e212);
                    int _e214 = step_;
                    S1_Wide _e215 = wide(_e214);
                    S1_Wide _e216 = op_mul(_e158, _e215);
                    S1_Wide _e217 = op_add(_e213, _e216);
                    bool _e218 = op_less(_e217, _e209);
                    if (_e218) {
                        seen = 0u;
                        break;
                    }
                }
            }
        }
    }
    uint _e225 = seen;
    b_out[i] = _e225;
    return;
}

)")};

inline Kernel see() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}), 3};
}

} // namespace nemi::compute::flat_vision
