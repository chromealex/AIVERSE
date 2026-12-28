// Made by tools/fledge/shaders.py from loose_tree.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::loose_tree {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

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
NEMI_MSL_SOURCE(R"(struct Box {
    int4 low;
    int4 high;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint keep_buf0(device uint* rows, uint row, uint most, uint count, uint id) {
    uint kept = min(count, most);
    uint at = row + min(kept + 1u, most);
    if ((kept == most) && (rows[at] <= id)) {
        return count + 1u;
    }
    uint below = rows[at - 1u];
    while ((at > (row + 1u)) && (below > id)) {
        rows[at] = below;
        at = at - 1u;
        below = rows[at - 1u];
    }
    rows[at] = id;
    return count + 1u;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Node* nodes [[buffer(0)]], const device uint* children [[buffer(1)]], const device Thing* things [[buffer(2)]], const device Box* queries [[buffer(3)]], device uint* results [[buffer(4)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    int4 low = queries[i].low;
    int4 high = queries[i].high;
    uint most = params.info.y;
    uint row = i * (most + 1u);
    uint count = uint(0);
    uint stack[160];
    for (int i_1 = 0; i_1 < 160; i_1++) { stack[i_1] = uint(0); }
    int top = 0;
    if (params.info.z > 0u) {
        top = 1;
    }
    while (top > 0) {
        top -= 1;
        uint node = stack[top];
        if (!meet(nodes[node].low, nodes[node].high, low, high)) {
            continue;
        }
        uint4 info = nodes[node].info;
        for (int j = int(info.x), j_end2 = int(info.x + info.y); j < j_end2; j++) {
            if (!meet(things[j].low, things[j].high, low, high)) {
                continue;
            }
            count = keep_buf0(results, row, most, count, things[j].info.x);
        }
        for (int c = 0, c_end3 = int(info.w); c < c_end3; c++) {
            if (top < 160) {
                stack[top] = children[((info.z + info.w) - 1u) - uint(c)];
                top += 1;
            }
        }
    }
    results[row] = count;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Node {
    ivec4 low;
    ivec4 high;
    uvec4 info;
};
struct Thing {
    ivec4 low;
    ivec4 high;
    uvec4 info;
};
struct Box {
    ivec4 low;
    ivec4 high;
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
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { Box b_queries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { uint b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool meet(ivec4 a_low, ivec4 a_high, ivec4 b_low, ivec4 b_high) {
    return ((((((a_low.x <= b_high.x) && (b_low.x <= a_high.x)) && (a_low.y <= b_high.y)) && (b_low.y <= a_high.y)) && (a_low.z <= b_high.z)) && (b_low.z <= a_high.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint keep_buf0_(uint row, uint most, uint count_1, uint id_1) {
    uint at = 0u;
    bool local = false;
    uint below = 0u;
    uint kept = min(count_1, most);
    at = (row + min((kept + 1u), most));
    if ((kept == most)) {
        uint _e14 = at;
        uint _e16 = b_results[_e14];
        local = (_e16 <= id_1);
    } else {
        local = false;
    }
    bool _e19 = local;
    if (_e19) {
        return (count_1 + 1u);
    }
    uint _e23 = at;
    uint _e27 = b_results[(_e23 - 1u)];
    below = _e27;
    while(true) {
        uint _e29 = at;
        uint _e33 = below;
        if (((_e29 > (row + 1u)) && (_e33 > id_1))) {
        } else {
            break;
        }
        {
            uint _e37 = at;
            uint _e39 = below;
            b_results[_e37] = _e39;
            uint _e40 = at;
            at = (_e40 - 1u);
            uint _e44 = at;
            uint _e48 = b_results[(_e44 - 1u)];
            below = _e48;
        }
    }
    uint _e50 = at;
    b_results[_e50] = id_1;
    return (count_1 + 1u);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint count = 0u;
    uint stack[160] = uint[160](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    int i_1_ = 0;
    int top = 0;
    int j = 0;
    int c = 0;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.x)) {
        return;
    }
    ivec4 low = b_queries[i].low;
    ivec4 high = b_queries[i].high;
    uint most_1 = params.info.y;
    uint row_1 = (i * (most_1 + 1u));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e32 = i_1_;
            i_1_ = (_e32 + 1);
        }
        loop_init = false;
        int _e25 = i_1_;
        if ((_e25 < 160)) {
        } else {
            break;
        }
        {
            int _e28 = i_1_;
            stack[_e28] = 0u;
        }
    }
    if ((params.info.z > 0u)) {
        top = 1;
    }
    while(true) {
        int _e41 = top;
        if ((_e41 > 0)) {
        } else {
            break;
        }
        {
            int _e44 = top;
            top = (_e44 - 1);
            int _e47 = top;
            uint node = stack[_e47];
            ivec4 _e53 = b_nodes[node].low;
            ivec4 _e57 = b_nodes[node].high;
            bool _e58 = meet(_e53, _e57, low, high);
            if (!(_e58)) {
                continue;
            }
            uvec4 info = b_nodes[node].info;
            int j_end2_ = int((info.x + info.y));
            j = int(info.x);
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e94 = j;
                    j = (_e94 + 1);
                }
                loop_init_1 = false;
                int _e71 = j;
                if ((_e71 < j_end2_)) {
                } else {
                    break;
                }
                {
                    int _e74 = j;
                    ivec4 _e77 = b_things[_e74].low;
                    int _e79 = j;
                    ivec4 _e82 = b_things[_e79].high;
                    bool _e83 = meet(_e77, _e82, low, high);
                    if (!(_e83)) {
                        continue;
                    }
                    uint _e85 = count;
                    int _e87 = j;
                    uint _e91 = b_things[_e87].info.x;
                    uint _e92 = keep_buf0_(row_1, most_1, _e85, _e91);
                    count = _e92;
                }
            }
            int c_end3_ = int(info.w);
            c = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e122 = c;
                    c = (_e122 + 1);
                }
                loop_init_2 = false;
                int _e100 = c;
                if ((_e100 < c_end3_)) {
                } else {
                    break;
                }
                {
                    int _e102 = top;
                    if ((_e102 < 160)) {
                        int _e105 = top;
                        int _e113 = c;
                        uint _e117 = b_children[(((info.z + info.w) - 1u) - uint(_e113))];
                        stack[_e105] = _e117;
                        int _e118 = top;
                        top = (_e118 + 1);
                    }
                }
            }
        }
    }
    uint _e126 = count;
    b_results[row_1] = _e126;
    return;
}

)")};

inline Kernel query() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}), 5};
}

} // namespace nemi::compute::loose_tree
