// Made by tools/fledge/shaders.py from level_grid.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::level_grid {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Level {
    int4 low;
    int4 high;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(struct Cell {
    int4 key;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int cell_at(int v, int size_) {
    return select((v + 1) / size_ - 1, v / size_, v >= 0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int4 cells_at(int4 v, int size_) {
    return int4(cell_at(v.x, size_), cell_at(v.y, size_), cell_at(v.z, size_), 0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool before(int4 a, int4 b) {
    if (a.z != b.z) {
        return a.z < b.z;
    }
    if (a.y != b.y) {
        return a.y < b.y;
    }
    return a.x < b.x;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool same(int4 a, int4 b) {
    return ((a.x == b.x) && (a.y == b.y)) && (a.z == b.z);
}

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
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Level* levels [[buffer(0)]], const device Cell* cells [[buffer(1)]], const device uint* in_cells [[buffer(2)]], const device Thing* things [[buffer(3)]], const device uint* others [[buffer(4)]], const device Box* queries [[buffer(5)]], device uint* results [[buffer(6)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    int4 q_low = queries[i].low;
    int4 q_high = queries[i].high;
    uint most = params.info.y;
    uint row = i * (most + 1u);
    uint count = uint(0);
    for (int l = 0, l_end1 = int(params.info.z); l < l_end1; l++) {
        uint4 level_ = levels[l].info;
        int size_ = int(level_.x);
        int4 low = max(cells_at(q_low, size_), levels[l].low);
        int4 high = min(cells_at(q_high, size_), levels[l].high);
        if (((low.x > high.x) || (low.y > high.y)) || (low.z > high.z)) {
            continue;
        }
        uint nx = uint(high.x - low.x) + 1u;
        uint ny = uint(high.y - low.y) + 1u;
        uint nz = uint(high.z - low.z) + 1u;
        bool all_ = (((nx > 256u) || (ny > 256u)) || (nz > 256u)) || (((nx * ny) * nz) > 256u);
        for (int n = 0, n_end2 = int(select((nx * ny) * nz, level_.z, all_)); n < n_end2; n++) {
            uint t = uint(n);
            uint cell = level_.y + t;
            if (all_) {
                int4 k = cells[cell].key;
                if ((((((k.x < low.x) || (k.x > high.x)) || (k.y < low.y)) || (k.y > high.y)) || (k.z < low.z)) || (k.z > high.z)) {
                    continue;
                }
            } else {
                int4 key = int4(low.x + int(t % nx), low.y + int((t / nx) % ny), low.z + int(t / (nx * ny)), 0);
                uint end = level_.y + level_.z;
                cell = level_.y;
                while (cell < end) {
                    uint middle = (cell + end) / 2u;
                    if (before(cells[middle].key, key)) {
                        cell = middle + 1u;
                    } else {
                        end = middle;
                    }
                }
                if (cell >= (level_.y + level_.z)) {
                    continue;
                }
                if (!same(cells[cell].key, key)) {
                    continue;
                }
            }
            int4 key = cells[cell].key;
            uint4 list = cells[cell].info;
            for (int j = int(list.x), j_end3 = int(list.x + list.y); j < j_end3; j++) {
                uint thing = in_cells[j];
                if (!meet(things[thing].low, things[thing].high, q_low, q_high)) {
                    continue;
                }
                if (!same(cells_at(max(q_low, things[thing].low), size_), key)) {
                    continue;
                }
                count = keep_buf0(results, row, most, count, things[thing].info.x);
            }
        }
    }
    for (int j = 0, j_end4 = int(params.info.w); j < j_end4; j++) {
        uint thing = others[j];
        if (meet(things[thing].low, things[thing].high, q_low, q_high)) {
            count = keep_buf0(results, row, most, count, things[thing].info.x);
        }
    }
    results[row] = count;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Level {
    ivec4 low;
    ivec4 high;
    uvec4 info;
};
struct Cell {
    ivec4 key;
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
layout(std430, binding = 0) readonly buffer Block0 { Level b_levels[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Cell b_cells[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_in_cells[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { Thing b_things[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) readonly buffer Block4 { uint b_others[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) readonly buffer Block5 { Box b_queries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 6) buffer Block6 { uint b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(int cell_at(int v, int size) {
    return ((v >= 0) ? (v / size) : (((v + 1) / size) - 1));
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec4 cells_at(ivec4 v_1, int size_1) {
    int _e3 = cell_at(v_1.x, size_1);
    int _e5 = cell_at(v_1.y, size_1);
    int _e7 = cell_at(v_1.z, size_1);
    return ivec4(_e3, _e5, _e7, 0);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool before(ivec4 a, ivec4 b) {
    if ((a.z != b.z)) {
        return (a.z < b.z);
    }
    if ((a.y != b.y)) {
        return (a.y < b.y);
    }
    return (a.x < b.x);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool same(ivec4 a_1, ivec4 b_1) {
    return (((a_1.x == b_1.x) && (a_1.y == b_1.y)) && (a_1.z == b_1.z));
}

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
    int l = 0;
    int n = 0;
    uint cell = 0u;
    uint end = 0u;
    int j = 0;
    int j_1 = 0;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.x)) {
        return;
    }
    ivec4 q_low = b_queries[i].low;
    ivec4 q_high = b_queries[i].high;
    uint most_1 = params.info.y;
    uint row_1 = (i * (most_1 + 1u));
    int l_end1_ = int(params.info.z);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e237 = l;
            l = (_e237 + 1);
        }
        loop_init = false;
        int _e27 = l;
        if ((_e27 < l_end1_)) {
        } else {
            break;
        }
        {
            int _e30 = l;
            uvec4 level = b_levels[_e30].info;
            int size_2 = int(level.x);
            ivec4 _e36 = cells_at(q_low, size_2);
            int _e38 = l;
            ivec4 _e41 = b_levels[_e38].low;
            ivec4 low = max(_e36, _e41);
            ivec4 _e43 = cells_at(q_high, size_2);
            int _e45 = l;
            ivec4 _e48 = b_levels[_e45].high;
            ivec4 high = min(_e43, _e48);
            if ((((low.x > high.x) || (low.y > high.y)) || (low.z > high.z))) {
                continue;
            }
            uint nx = (uint((high.x - low.x)) + 1u);
            uint ny = (uint((high.y - low.y)) + 1u);
            uint nz = (uint((high.z - low.z)) + 1u);
            bool all_ = ((((nx > 256u) || (ny > 256u)) || (nz > 256u)) || (((nx * ny) * nz) > 256u));
            int n_end2_ = int((all_ ? level.z : ((nx * ny) * nz)));
            n = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e234 = n;
                    n = (_e234 + 1);
                }
                loop_init_1 = false;
                int _e99 = n;
                if ((_e99 < n_end2_)) {
                } else {
                    break;
                }
                {
                    int _e101 = n;
                    uint t = uint(_e101);
                    cell = (level.y + t);
                    if (all_) {
                        uint _e107 = cell;
                        ivec4 k = b_cells[_e107].key;
                        if (((((((k.x < low.x) || (k.x > high.x)) || (k.y < low.y)) || (k.y > high.y)) || (k.z < low.z)) || (k.z > high.z))) {
                            continue;
                        }
                    } else {
                        uint _e139 = (t / nx);
                        ivec4 key = ivec4((low.x + int((t - nx * (t / nx)))), (low.y + int((_e139 - ny * (_e139 / ny)))), (low.z + int((t / (nx * ny)))), 0);
                        end = (level.y + level.z);
                        cell = level.y;
                        while(true) {
                            uint _e155 = cell;
                            uint _e156 = end;
                            if ((_e155 < _e156)) {
                            } else {
                                break;
                            }
                            {
                                uint _e158 = cell;
                                uint _e159 = end;
                                uint middle = ((_e158 + _e159) / 2u);
                                ivec4 _e166 = b_cells[middle].key;
                                bool _e167 = before(_e166, key);
                                if (_e167) {
                                    cell = (middle + 1u);
                                } else {
                                    end = middle;
                                }
                            }
                        }
                        uint _e170 = cell;
                        if ((_e170 >= (level.y + level.z))) {
                            continue;
                        }
                        uint _e176 = cell;
                        ivec4 _e179 = b_cells[_e176].key;
                        bool _e180 = same(_e179, key);
                        if (!(_e180)) {
                            continue;
                        }
                    }
                    uint _e183 = cell;
                    ivec4 key_1 = b_cells[_e183].key;
                    uint _e188 = cell;
                    uvec4 list = b_cells[_e188].info;
                    int j_end3_ = int((list.x + list.y));
                    j = int(list.x);
                    bool loop_init_2 = true;
                    while(true) {
                        if (!loop_init_2) {
                            int _e231 = j;
                            j = (_e231 + 1);
                        }
                        loop_init_2 = false;
                        int _e199 = j;
                        if ((_e199 < j_end3_)) {
                        } else {
                            break;
                        }
                        {
                            int _e202 = j;
                            uint thing = b_in_cells[_e202];
                            ivec4 _e208 = b_things[thing].low;
                            ivec4 _e212 = b_things[thing].high;
                            bool _e213 = meet(_e208, _e212, q_low, q_high);
                            if (!(_e213)) {
                                continue;
                            }
                            ivec4 _e218 = b_things[thing].low;
                            ivec4 _e220 = cells_at(max(q_low, _e218), size_2);
                            bool _e221 = same(_e220, key_1);
                            if (!(_e221)) {
                                continue;
                            }
                            uint _e223 = count;
                            uint _e228 = b_things[thing].info.x;
                            uint _e229 = keep_buf0_(row_1, most_1, _e223, _e228);
                            count = _e229;
                        }
                    }
                }
            }
        }
    }
    int j_end4_ = int(params.info.w);
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e267 = j_1;
            j_1 = (_e267 + 1);
        }
        loop_init_3 = false;
        int _e244 = j_1;
        if ((_e244 < j_end4_)) {
        } else {
            break;
        }
        {
            int _e247 = j_1;
            uint thing_1 = b_others[_e247];
            ivec4 _e253 = b_things[thing_1].low;
            ivec4 _e257 = b_things[thing_1].high;
            bool _e258 = meet(_e253, _e257, q_low, q_high);
            if (_e258) {
                uint _e259 = count;
                uint _e264 = b_things[thing_1].info.x;
                uint _e265 = keep_buf0_(row_1, most_1, _e259, _e264);
                count = _e265;
            }
        }
    }
    uint _e271 = count;
    b_results[row_1] = _e271;
    return;
}

)")};

inline Kernel query() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}), 7};
}

} // namespace nemi::compute::level_grid
