// Made by tools/fledge/shaders.py from near_points.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::near_points {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Node {
    float4 low;
    float4 high;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(struct Entry {
    uint point;
    uint far;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint square(int3 d) {
    return (uint(d.x * d.x) + uint(d.y * d.y)) + uint(d.z * d.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint to_node(S1_Node n, int4 q) {
    return square(q.xyz - clamp(q.xyz, int3(int3(n.low.xyz)), int3(int3(n.high.xyz))));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool nearer(Entry a, Entry b) {
    return (a.far < b.far) || ((a.far == b.far) && (a.point < b.point));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Node* nodes [[buffer(0)]], const device uint* order [[buffer(1)]], const device int4* points [[buffer(2)]], const device int4* queries [[buffer(3)]], device uint2* rows [[buffer(4)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    int most = int(params.info.y);
    int4 q = queries[i];
    Entry empty = Entry{none(), none()};
    Entry best[32];
    for (int i_1 = 0; i_1 < 32; i_1++) { best[i_1] = empty; }
    int count = 0;
    Entry stack[64];
    for (int i_2 = 0; i_2 < 64; i_2++) { stack[i_2] = Entry{uint(0), uint(0)}; }
    int top = 0;
    if (params.info.z > 0u) {
        stack[0] = Entry{uint(0), to_node(nodes[0], q)};
        top = 1;
    }
    while (top > 0) {
        top -= 1;
        Entry at = stack[top];
        if ((count == most) && (at.far > best[most - 1].far)) {
            continue;
        }
        uint4 info = nodes[at.point].info;
        if (info.z == none()) {
            for (int j = 0, j_end3 = int(info.y); j < j_end3; j++) {
                uint point = order[info.x + uint(j)];
                Entry e = Entry{point, square(points[point].xyz - q.xyz)};
                int to = count;
                if (count == most) {
                    to = most - 1;
                    if (!nearer(e, best[to])) {
                        continue;
                    }
                } else {
                    count += 1;
                }
                while (to > 0) {
                    if (!nearer(e, best[to - 1])) {
                        break;
                    }
                    best[to] = best[to - 1];
                    to -= 1;
                }
                best[to] = e;
            }
            continue;
        }
        if (top + 2 > 64) {
            break;
        }
        Entry z = Entry{info.z, to_node(nodes[info.z], q)};
        Entry w = Entry{info.w, to_node(nodes[info.w], q)};
        if (z.far <= w.far) {
            stack[top] = w;
            stack[top + 1] = z;
        } else {
            stack[top] = z;
            stack[top + 1] = w;
        }
        top += 2;
    }
    for (int j = 0, j_end4 = most; j < j_end4; j++) {
        Entry e = best[j];
        rows[(i * params.info.y) + uint(j)] = uint2(e.point, e.far);
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Node {
    vec4 low;
    vec4 high;
    uvec4 info;
};
struct Entry {
    uint point;
    uint far;
};
struct Params {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_order[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { ivec4 b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { ivec4 b_queries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { uvec2 b_rows[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uint none() {
    return 4294967295u;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint square(ivec3 d) {
    return ((uint((d.x * d.x)) + uint((d.y * d.y))) + uint((d.z * d.z)));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint to_node(S1_Node n, ivec4 q) {
    uint _e14 = square((q.xyz - min(max(q.xyz, ivec3(ivec3(n.low.xyz))), ivec3(ivec3(n.high.xyz)))));
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool nearer(Entry a, Entry b) {
    return ((a.far < b.far) || ((a.far == b.far) && (a.point < b.point)));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    Entry best[32] = Entry[32](Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u));
    int count = 0;
    Entry stack[64] = Entry[64](Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u), Entry(0u, 0u));
    int top = 0;
    bool local = false;
    int j = 0;
    int to = 0;
    int j_1 = 0;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.x)) {
        return;
    }
    int j_end4_ = int(params.info.y);
    ivec4 q_1 = b_queries[i];
    uint _e13 = none();
    uint _e14 = none();
    Entry empty = Entry(_e13, _e14);
    best = Entry[32](empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty, empty);
    if ((params.info.z > 0u)) {
        S1_Node _e224 = b_nodes[0];
        uint _e225 = to_node(_e224, q_1);
        stack[0] = Entry(0u, _e225);
        top = 1;
    }
    while(true) {
        int _e228 = top;
        if ((_e228 > 0)) {
        } else {
            break;
        }
        {
            int _e231 = top;
            top = (_e231 - 1);
            int _e234 = top;
            Entry at = stack[_e234];
            int _e237 = count;
            if ((_e237 == j_end4_)) {
                uint _e246 = best[(j_end4_ - 1)].far;
                local = (at.far > _e246);
            } else {
                local = false;
            }
            bool _e249 = local;
            if (_e249) {
                continue;
            }
            uvec4 info = b_nodes[at.point].info;
            uint _e256 = none();
            if ((info.z == _e256)) {
                int j_end3_ = int(info.y);
                j = 0;
                bool loop_init = true;
                while(true) {
                    if (!loop_init) {
                        int _e316 = j;
                        j = (_e316 + 1);
                    }
                    loop_init = false;
                    int _e262 = j;
                    if ((_e262 < j_end3_)) {
                    } else {
                        break;
                    }
                    {
                        int _e266 = j;
                        uint point = b_order[(info.x + uint(_e266))];
                        ivec4 _e273 = b_points[point];
                        uint _e277 = square((_e273.xyz - q_1.xyz));
                        Entry e = Entry(point, _e277);
                        int _e279 = count;
                        to = _e279;
                        int _e281 = count;
                        if ((_e281 == j_end4_)) {
                            to = (j_end4_ - 1);
                            int _e285 = to;
                            Entry _e287 = best[_e285];
                            bool _e288 = nearer(e, _e287);
                            if (!(_e288)) {
                                continue;
                            }
                        } else {
                            int _e290 = count;
                            count = (_e290 + 1);
                        }
                        while(true) {
                            int _e293 = to;
                            if ((_e293 > 0)) {
                            } else {
                                break;
                            }
                            {
                                int _e296 = to;
                                Entry _e300 = best[(_e296 - 1)];
                                bool _e301 = nearer(e, _e300);
                                if (!(_e301)) {
                                    break;
                                }
                                int _e303 = to;
                                int _e305 = to;
                                Entry _e309 = best[(_e305 - 1)];
                                best[_e303] = _e309;
                                int _e310 = to;
                                to = (_e310 - 1);
                            }
                        }
                        int _e313 = to;
                        best[_e313] = e;
                    }
                }
                continue;
            }
            int _e318 = top;
            if (((_e318 + 2) > 64)) {
                break;
            }
            S1_Node _e327 = b_nodes[info.z];
            uint _e328 = to_node(_e327, q_1);
            Entry z = Entry(info.z, _e328);
            S1_Node _e334 = b_nodes[info.w];
            uint _e335 = to_node(_e334, q_1);
            Entry w = Entry(info.w, _e335);
            if ((z.far <= w.far)) {
                int _e340 = top;
                stack[_e340] = w;
                int _e342 = top;
                stack[(_e342 + 1)] = z;
            } else {
                int _e346 = top;
                stack[_e346] = z;
                int _e348 = top;
                stack[(_e348 + 1)] = w;
            }
            int _e352 = top;
            top = (_e352 + 2);
        }
    }
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e374 = j_1;
            j_1 = (_e374 + 1);
        }
        loop_init_1 = false;
        int _e357 = j_1;
        if ((_e357 < j_end4_)) {
        } else {
            break;
        }
        {
            int _e359 = j_1;
            Entry e_1 = best[_e359];
            int _e366 = j_1;
            b_rows[((i * params.info.y) + uint(_e366))] = uvec2(e_1.point, e_1.far);
        }
    }
    return;
}

)")};

inline Kernel nearest() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}), 5};
}

} // namespace nemi::compute::near_points
