// Made by tools/fledge/shaders.py from swept_boxes.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::swept_boxes {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Ratio {
    bool negative;
    uint top;
    uint bottom;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(struct Touch {
    bool hit;
    Ratio time;
};

)"),
NEMI_MSL_SOURCE(R"(struct Node {
    int4 low;
    int4 high;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(struct Thing {
    int4 low;
    int4 high;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(struct Mover {
    int4 low;
    int4 high;
    int4 way;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool meet(int4 a_low, int4 a_high, int4 b_low, int4 b_high) {
    return (((((a_low.x <= b_high.x) && (b_low.x <= a_high.x)) && (a_low.y <= b_high.y)) && (b_low.y <= a_high.y)) && (a_low.z <= b_high.z)) && (b_low.z <= a_high.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Ratio ratio(int x, int y, int way) {
    return Ratio{(x != y) && ((x < y) != (way < 0)), uint(abs(x - y)), uint(abs(way))};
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool below(S1_Wide a, S1_Wide b) {
    return (a.high < b.high) || ((a.high == b.high) && (a.low < b.low));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool before(Ratio a, Ratio b) {
    if (a.negative != b.negative) {
        return a.negative;
    }
    S1_Wide l = product_u32(a.top, b.bottom);
    S1_Wide r = product_u32(b.top, a.bottom);
    if (a.negative) {
        return below(r, l);
    }
    return below(l, r);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Touch touch(int4 low, int4 high, int4 way, int4 to_low, int4 to_high) {
    Ratio enter = Ratio{false, uint(0), uint(1)};
    Ratio leave = Ratio{false, uint(1), uint(1)};
    for (int a = 0, a_end1 = 3; a < a_end1; a++) {
        int w = way[a];
        if (w == 0) {
            if ((low[a] > to_high[a]) || (high[a] < to_low[a])) {
                return Touch{false, enter};
            }
            continue;
        }
        Ratio first = ratio(to_low[a], high[a], w);
        Ratio last = ratio(to_high[a], low[a], w);
        if (w < 0) {
            if (before(enter, last)) {
                enter = last;
            }
            if (before(first, leave)) {
                leave = first;
            }
        } else {
            if (before(enter, first)) {
                enter = first;
            }
            if (before(last, leave)) {
                leave = last;
            }
        }
        if (before(leave, enter)) {
            return Touch{false, enter};
        }
    }
    return Touch{true, enter};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Node* nodes [[buffer(0)]], const device uint* children [[buffer(1)]], const device Thing* things [[buffer(2)]], const device Mover* movers [[buffer(3)]], device uint* rows [[buffer(4)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    int4 low = movers[i].low;
    int4 high = movers[i].high;
    int4 way = movers[i].way;
    int4 swept_low = min(low, low + way);
    int4 swept_high = max(high, high + way);
    uint most = params.info.y;
    uint row = i * (1u + (most * 4u));
    uint count = uint(0);
    for (int still = 0, still_end2 = 2; still < still_end2; still++) {
        uint root = select(params.info.z, params.info.w, still == 1);
        if (root == 4294967295u) {
            continue;
        }
        uint stack[160];
        for (int i_3 = 0; i_3 < 160; i_3++) { stack[i_3] = uint(0); }
        stack[0] = root;
        int top = 1;
        while (top > 0) {
            top -= 1;
            uint node = stack[top];
            if (!meet(nodes[node].low, nodes[node].high, swept_low, swept_high)) {
                continue;
            }
            uint4 info = nodes[node].info;
            for (int j = int(info.x), j_end4 = int(info.x + info.y); j < j_end4; j++) {
                if (!meet(things[j].low, things[j].high, swept_low, swept_high)) {
                    continue;
                }
                uint other = things[j].info.x;
                int4 to_low = things[j].low;
                int4 to_high = things[j].high;
                int4 by = way;
                if (still == 0) {
                    if (other <= i) {
                        continue;
                    }
                    to_low = movers[other].low;
                    to_high = movers[other].high;
                    by = way - movers[other].way;
                }
                Touch t = touch(low, high, by, to_low, to_high);
                if (!t.hit) {
                    continue;
                }
                if (count < most) {
                    uint at = (row + 1u) + (count * 4u);
                    rows[at] = other;
                    rows[at + 1u] = uint(still) | select(uint(0), uint(2), t.time.negative);
                    rows[at + 2u] = t.time.top;
                    rows[at + 3u] = t.time.bottom;
                }
                count = count + 1u;
            }
            for (int c = 0, c_end5 = int(info.w); c < c_end5; c++) {
                if (top < 160) {
                    stack[top] = children[((info.z + info.w) - 1u) - uint(c)];
                    top += 1;
                }
            }
        }
    }
    rows[row] = count;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Ratio {
    bool negative;
    uint top;
    uint bottom;
};
struct S1_Wide {
    uint low;
    uint high;
};
struct Touch {
    bool hit;
    Ratio time;
};
struct Node {
    ivec4 low;
    ivec4 high;
    uvec4 info;
};
struct Thing {
    ivec4 low;
    ivec4 high;
    uvec4 info;
};
struct Mover {
    ivec4 low;
    ivec4 high;
    ivec4 way;
};
struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_children[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { Thing b_things[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { Mover b_movers[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { uint b_rows[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool meet(ivec4 a_low, ivec4 a_high, ivec4 b_low, ivec4 b_high) {
    return ((((((a_low.x <= b_high.x) && (b_low.x <= a_high.x)) && (a_low.y <= b_high.y)) && (b_low.y <= a_high.y)) && (a_low.z <= b_high.z)) && (b_low.z <= a_high.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(Ratio ratio(int x, int y, int way) {
    return Ratio(((x != y) && ((x < y) != (way < 0))), uint(abs((x - y))), uint(abs(way)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Wide product_u32_(uint a, uint b) {
    uint a0_ = (a & 65535u);
    uint a1_ = (a >> 16u);
    uint b0_ = (b & 65535u);
    uint b1_ = (b >> 16u);
    uint p00_ = (a0_ * b0_);
    uint p01_ = (a0_ * b1_);
    uint p10_ = (a1_ * b0_);
    uint middle = (((p00_ >> 16u) + (p01_ & 65535u)) + (p10_ & 65535u));
    return S1_Wide(((p00_ & 65535u) | (middle << 16u)), ((((a1_ * b1_) + (p01_ >> 16u)) + (p10_ >> 16u)) + (middle >> 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool below(S1_Wide a_1, S1_Wide b_1) {
    return ((a_1.high < b_1.high) || ((a_1.high == b_1.high) && (a_1.low < b_1.low)));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool before(Ratio a_2, Ratio b_2) {
    if ((a_2.negative != b_2.negative)) {
        return a_2.negative;
    }
    S1_Wide _e8 = product_u32_(a_2.top, b_2.bottom);
    S1_Wide _e11 = product_u32_(b_2.top, a_2.bottom);
    if (a_2.negative) {
        bool _e13 = below(_e11, _e8);
        return _e13;
    }
    bool _e14 = below(_e8, _e11);
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(Touch touch(ivec4 low, ivec4 high, ivec4 way_1, ivec4 to_low_1, ivec4 to_high_1) {
    Ratio enter = Ratio(false, 0u, 1u);
    Ratio leave = Ratio(false, 1u, 1u);
    int a_3 = 0;
    bool local = false;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e69 = a_3;
            a_3 = (_e69 + 1);
        }
        loop_init = false;
        int _e18 = a_3;
        if ((_e18 < 3)) {
        } else {
            break;
        }
        {
            int _e20 = a_3;
            int w = way_1[_e20];
            if ((w == 0)) {
                int _e24 = a_3;
                int _e26 = a_3;
                if (!((low[_e24] > to_high_1[_e26]))) {
                    int _e32 = a_3;
                    int _e34 = a_3;
                    local = (high[_e32] < to_low_1[_e34]);
                } else {
                    local = true;
                }
                bool _e38 = local;
                if (_e38) {
                    Ratio _e40 = enter;
                    return Touch(false, _e40);
                }
                continue;
            }
            int _e42 = a_3;
            int _e44 = a_3;
            Ratio _e46 = ratio(to_low_1[_e42], high[_e44], w);
            int _e47 = a_3;
            int _e49 = a_3;
            Ratio _e51 = ratio(to_high_1[_e47], low[_e49], w);
            if ((w < 0)) {
                Ratio _e54 = enter;
                bool _e55 = before(_e54, _e51);
                if (_e55) {
                    enter = _e51;
                }
                Ratio _e56 = leave;
                bool _e57 = before(_e46, _e56);
                if (_e57) {
                    leave = _e46;
                }
            } else {
                Ratio _e58 = enter;
                bool _e59 = before(_e58, _e46);
                if (_e59) {
                    enter = _e46;
                }
                Ratio _e60 = leave;
                bool _e61 = before(_e51, _e60);
                if (_e61) {
                    leave = _e51;
                }
            }
            Ratio _e62 = leave;
            Ratio _e63 = enter;
            bool _e64 = before(_e62, _e63);
            if (_e64) {
                Ratio _e66 = enter;
                return Touch(false, _e66);
            }
        }
    }
    Ratio _e72 = enter;
    return Touch(true, _e72);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint count = 0u;
    int still = 0;
    uint stack[160] = uint[160](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    int i_3_ = 0;
    int top = 0;
    int j = 0;
    ivec4 to_low = ivec4(0);
    ivec4 to_high = ivec4(0);
    ivec4 by = ivec4(0);
    int c = 0;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.x)) {
        return;
    }
    ivec4 low_1 = b_movers[i].low;
    ivec4 high_1 = b_movers[i].high;
    ivec4 way_2 = b_movers[i].way;
    ivec4 swept_low = min(low_1, (low_1 + way_2));
    ivec4 swept_high = max(high_1, (high_1 + way_2));
    uint most = params.info.y;
    uint row = (i * (1u + (most * 4u)));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e218 = still;
            still = (_e218 + 1);
        }
        loop_init_1 = false;
        int _e35 = still;
        if ((_e35 < 2)) {
        } else {
            break;
        }
        {
            int _e41 = still;
            uint root = ((_e41 == 1) ? params.info.w : params.info.z);
            if ((root == 4294967295u)) {
                continue;
            }
            stack = uint[160](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
            i_3_ = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e58 = i_3_;
                    i_3_ = (_e58 + 1);
                }
                loop_init_2 = false;
                int _e51 = i_3_;
                if ((_e51 < 160)) {
                } else {
                    break;
                }
                {
                    int _e54 = i_3_;
                    stack[_e54] = 0u;
                }
            }
            stack[0] = root;
            top = 1;
            while(true) {
                int _e63 = top;
                if ((_e63 > 0)) {
                } else {
                    break;
                }
                {
                    int _e66 = top;
                    top = (_e66 - 1);
                    int _e69 = top;
                    uint node = stack[_e69];
                    ivec4 _e75 = b_nodes[node].low;
                    ivec4 _e79 = b_nodes[node].high;
                    bool _e80 = meet(_e75, _e79, swept_low, swept_high);
                    if (!(_e80)) {
                        continue;
                    }
                    uvec4 info = b_nodes[node].info;
                    int j_end4_ = int((info.x + info.y));
                    j = int(info.x);
                    bool loop_init_3 = true;
                    while(true) {
                        if (!loop_init_3) {
                            int _e187 = j;
                            j = (_e187 + 1);
                        }
                        loop_init_3 = false;
                        int _e93 = j;
                        if ((_e93 < j_end4_)) {
                        } else {
                            break;
                        }
                        {
                            int _e96 = j;
                            ivec4 _e99 = b_things[_e96].low;
                            int _e101 = j;
                            ivec4 _e104 = b_things[_e101].high;
                            bool _e105 = meet(_e99, _e104, swept_low, swept_high);
                            if (!(_e105)) {
                                continue;
                            }
                            int _e108 = j;
                            uint other = b_things[_e108].info.x;
                            int _e114 = j;
                            ivec4 _e117 = b_things[_e114].low;
                            to_low = _e117;
                            int _e120 = j;
                            ivec4 _e123 = b_things[_e120].high;
                            to_high = _e123;
                            by = way_2;
                            int _e126 = still;
                            if ((_e126 == 0)) {
                                if ((other <= i)) {
                                    continue;
                                }
                                ivec4 _e133 = b_movers[other].low;
                                to_low = _e133;
                                ivec4 _e137 = b_movers[other].high;
                                to_high = _e137;
                                ivec4 _e141 = b_movers[other].way;
                                by = (way_2 - _e141);
                            }
                            ivec4 _e143 = by;
                            ivec4 _e144 = to_low;
                            ivec4 _e145 = to_high;
                            Touch _e146 = touch(low_1, high_1, _e143, _e144, _e145);
                            if (!(_e146.hit)) {
                                continue;
                            }
                            uint _e149 = count;
                            if ((_e149 < most)) {
                                uint _e153 = count;
                                uint at = ((row + 1u) + (_e153 * 4u));
                                b_rows[at] = other;
                                int _e163 = still;
                                b_rows[(at + 1u)] = (uint(_e163) | (_e146.time.negative ? 2u : 0u));
                                b_rows[(at + 2u)] = _e146.time.top;
                                b_rows[(at + 3u)] = _e146.time.bottom;
                            }
                            uint _e183 = count;
                            count = (_e183 + 1u);
                        }
                    }
                    int c_end5_ = int(info.w);
                    c = 0;
                    bool loop_init_4 = true;
                    while(true) {
                        if (!loop_init_4) {
                            int _e215 = c;
                            c = (_e215 + 1);
                        }
                        loop_init_4 = false;
                        int _e193 = c;
                        if ((_e193 < c_end5_)) {
                        } else {
                            break;
                        }
                        {
                            int _e195 = top;
                            if ((_e195 < 160)) {
                                int _e198 = top;
                                int _e206 = c;
                                uint _e210 = b_children[(((info.z + info.w) - 1u) - uint(_e206))];
                                stack[_e198] = _e210;
                                int _e211 = top;
                                top = (_e211 + 1);
                            }
                        }
                    }
                }
            }
        }
    }
    uint _e222 = count;
    b_rows[row] = _e222;
    return;
}

)")};

inline Kernel contacts() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13}), 5};
}

} // namespace nemi::compute::swept_boxes
