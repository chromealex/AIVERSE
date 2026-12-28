// Made by tools/fledge/shaders.py from neighbour_grid.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::neighbour_grid {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    int4 origin;
    uint4 size_;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint key_of(Params p, int3 c) {
    if (p.origin.w != 0) {
        return (((uint(c.x) * 73856093u) ^ (uint(c.y) * 19349663u)) ^ (uint(c.z) * 83492791u)) & (p.size_.x - 1u);
    }
    return uint(c.x) + (p.size_.x * (uint(c.y) + (p.size_.y * uint(c.z))));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int cell_at(int v, uint size_) {
    int s = int(size_);
    return select(-((s - 1 - v) / s), v / s, v >= 0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int cell_in_grid(int v, int from, uint size_, uint count) {
    if (v < from) {
        return 0;
    }
    return int(min(uint(v - from) / size_, count - 1u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int3 cell_of(Params p, int4 v) {
    if (p.origin.w != 0) {
        return int3(cell_at(v.x, p.info.y), cell_at(v.y, p.info.y), cell_at(v.z, p.info.y));
    }
    return int3(cell_in_grid(v.x, p.origin.x, p.info.y, p.size_.x), cell_in_grid(v.y, p.origin.y, p.info.y, p.size_.y), cell_in_grid(v.z, p.origin.z, p.info.y, p.size_.z));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device int4* points [[buffer(0)]], device uint2* pairs [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    pairs[i] = uint2(key_of(params, cell_of(params, points[i])), i);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint2* ranges [[buffer(0)]], constant Params& params [[buffer(8)]]) {
    if (id.x < params.size_.w) {
        ranges[id.x] = uint2(0u);
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint2* pairs [[buffer(0)]], device uint* ranges [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint key = pairs[i].x;
    bool first = i == 0u;
    if (!first) {
        first = pairs[i - 1u].x != key;
    }
    if (first) {
        ranges[key * 2u] = i;
    }
    bool last = (i + 1u) == params.info.x;
    if (!last) {
        last = pairs[i + 1u].x != key;
    }
    if (last) {
        ranges[(key * 2u) + 1u] = i + 1u;
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint none() {
    return uint(4294967295u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint near(Params p, int3 cell, int4 a, int4 b) {
    if (p.origin.w != 0) {
        int3 c = cell_of(p, b);
        if (((c.x != cell.x) || (c.y != cell.y)) || (c.z != cell.z)) {
            return none();
        }
    }
    uint3 d = uint3(uint(abs(a.x - b.x)), uint(abs(a.y - b.y)), uint(abs(a.z - b.z)));
    uint r = p.info.z;
    if (((d.x > r) || (d.y > r)) || (d.z > r)) {
        return none();
    }
    uint far = ((d.x * d.x) + (d.y * d.y)) + (d.z * d.z);
    return select(far, none(), far > (r * r));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint2 range_of_buf0(const device uint2* ranges, Params p, int3 cell) {
    if (p.origin.w == 0) {
        if ((((((cell.x < 0) || (cell.y < 0)) || (cell.z < 0)) || (cell.x >= int(p.size_.x))) || (cell.y >= int(p.size_.y))) || (cell.z >= int(p.size_.z))) {
            return uint2(0u);
        }
    }
    return ranges[key_of(p, cell)];
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device int4* points [[buffer(0)]], const device uint2* pairs [[buffer(1)]], const device uint2* ranges [[buffer(2)]], device uint* rows [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    int4 p = points[i];
    int3 home = cell_of(params, p);
    uint most = params.info.w;
    uint row = i * (most + 1u);
    uint count = uint(0);
    for (int n = 0, n_end1 = 27; n < n_end1; n++) {
        int3 cell = home + int3((n % 3) - 1, ((n / 3) % 3) - 1, n / 9 - 1);
        uint2 range = range_of_buf0(ranges, params, cell);
        for (int s = int(range.x), s_end2 = int(range.y); s < s_end2; s++) {
            uint j = pairs[s].y;
            if (j == i) {
                continue;
            }
            if (near(params, cell, p, points[j]) == none()) {
                continue;
            }
            if (count < most) {
                rows[(row + 1u) + count] = j;
            }
            count = count + 1u;
        }
    }
    for (int k = int(min(count, most)), k_end3 = int(most); k < k_end3; k++) {
        rows[(row + 1u) + uint(k)] = uint(0);
    }
    rows[row] = count;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device int4* points [[buffer(0)]], const device uint2* pairs [[buffer(1)]], const device uint2* ranges [[buffer(2)]], device uint* rows [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    int4 p = points[i];
    int3 home = cell_of(params, p);
    uint most = params.info.w;
    uint row = i * (most + 1u);
    uint2 best[16];
    for (int i_1 = 0; i_1 < 16; i_1++) { best[i_1] = uint2(0u); }
    uint count = uint(0);
    for (int n = 0, n_end2 = 27; n < n_end2; n++) {
        int3 cell = home + int3((n % 3) - 1, ((n / 3) % 3) - 1, n / 9 - 1);
        uint2 range = range_of_buf0(ranges, params, cell);
        for (int s = int(range.x), s_end3 = int(range.y); s < s_end3; s++) {
            uint j = pairs[s].y;
            if (j == i) {
                continue;
            }
            uint far = near(params, cell, p, points[j]);
            if (far == none()) {
                continue;
            }
            uint kept = min(count, most);
            count = count + 1u;
            if (kept == most) {
                uint2 last = best[most - 1u];
                if ((last.x < far) || ((last.x == far) && (last.y <= j))) {
                    continue;
                }
            }
            uint at = min(kept, most - 1u);
            while (at > 0u) {
                uint2 before = best[at - 1u];
                if ((before.x < far) || ((before.x == far) && (before.y <= j))) {
                    break;
                }
                best[at] = before;
                at = at - 1u;
            }
            best[at] = uint2(far, j);
        }
    }
    for (int k = 0, k_end4 = int(most); k < k_end4; k++) {
        uint j = uint(0);
        if (uint(k) < count) {
            j = best[k].y;
        }
        rows[(row + 1u) + uint(k)] = j;
    }
    rows[row] = count;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    ivec4 origin;
    uvec4 size;
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { ivec4 b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uvec2 b_pairs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uint key_of(Params p, ivec3 c) {
    if ((p.origin.w != 0)) {
        return ((((uint(c.x) * 73856093u) ^ (uint(c.y) * 19349663u)) ^ (uint(c.z) * 83492791u)) & (p.size.x - 1u));
    }
    return (uint(c.x) + (p.size.x * (uint(c.y) + (p.size.y * uint(c.z)))));
}

)"),
NEMI_COMPUTE_GLSL(R"(int cell_at(int v, uint size) {
    int s_2 = int(size);
    return ((v >= 0) ? (v / s_2) : -((((s_2 - 1) - v) / s_2)));
}

)"),
NEMI_COMPUTE_GLSL(R"(int cell_in_grid(int v_1, int from, uint size_1, uint count_2) {
    if ((v_1 < from)) {
        return 0;
    }
    return int(min((uint((v_1 - from)) / size_1), (count_2 - 1u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec3 cell_of(Params p_1, ivec4 v_2) {
    if ((p_1.origin.w != 0)) {
        int _e9 = cell_at(v_2.x, p_1.info.y);
        int _e13 = cell_at(v_2.y, p_1.info.y);
        int _e17 = cell_at(v_2.z, p_1.info.y);
        return ivec3(_e9, _e13, _e17);
    }
    int _e26 = cell_in_grid(v_2.x, p_1.origin.x, p_1.info.y, p_1.size.x);
    int _e34 = cell_in_grid(v_2.y, p_1.origin.y, p_1.info.y, p_1.size.y);
    int _e42 = cell_in_grid(v_2.z, p_1.origin.z, p_1.info.y, p_1.size.z);
    return ivec3(_e26, _e34, _e42);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.x)) {
        return;
    }
    ivec4 _e11 = b_points[i];
    ivec3 _e12 = cell_of(params, _e11);
    uint _e13 = key_of(params, _e12);
    b_pairs[i] = uvec2(_e13, i);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    ivec4 origin;
    uvec4 size;
    uvec4 info;
};
layout(std430, binding = 0) buffer Block0 { uvec2 b_ranges[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint _e5 = b_params.size.w;
    if ((id_1.x < _e5)) {
        b_ranges[id_1.x] = uvec2(0u);
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    ivec4 origin;
    uvec4 size;
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec2 b_pairs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_ranges[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    bool first = false;
    bool last = false;
    Params params = b_params;
    uint i = id_2.x;
    if ((i >= params.info.x)) {
        return;
    }
    uint key = b_pairs[i].x;
    first = (i == 0u);
    bool _e14 = first;
    if (!(_e14)) {
        uint _e21 = b_pairs[(i - 1u)].x;
        first = (_e21 != key);
    }
    bool _e23 = first;
    if (_e23) {
        b_ranges[(key * 2u)] = i;
    }
    last = ((i + 1u) == params.info.x);
    bool _e34 = last;
    if (!(_e34)) {
        uint _e41 = b_pairs[(i + 1u)].x;
        last = (_e41 != key);
    }
    bool _e43 = last;
    if (_e43) {
        b_ranges[((key * 2u) + 1u)] = (i + 1u);
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec2 b_pairs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uvec2 b_ranges[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_rows[]; };

)"),
NEMI_COMPUTE_GLSL(R"(uint none() {
    return 4294967295u;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint near(Params p_2, ivec3 cell, ivec4 a, ivec4 b) {
    if ((p_2.origin.w != 0)) {
        ivec3 _e8 = cell_of(p_2, b);
        if ((((_e8.x != cell.x) || (_e8.y != cell.y)) || (_e8.z != cell.z))) {
            uint _e20 = none();
            return _e20;
        }
    }
    uvec3 d = uvec3(uint(abs((a.x - b.x))), uint(abs((a.y - b.y))), uint(abs((a.z - b.z))));
    uint r = p_2.info.z;
    if ((((d.x > r) || (d.y > r)) || (d.z > r))) {
        uint _e47 = none();
        return _e47;
    }
    uint far = (((d.x * d.x) + (d.y * d.y)) + (d.z * d.z));
    uint _e59 = none();
    return ((far > (r * r)) ? _e59 : far);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 range_of_buf0_(Params p_3, ivec3 cell_1) {
    if ((p_3.origin.w == 0)) {
        if (((((((cell_1.x < 0) || (cell_1.y < 0)) || (cell_1.z < 0)) || (cell_1.x >= int(p_3.size.x))) || (cell_1.y >= int(p_3.size.y))) || (cell_1.z >= int(p_3.size.z)))) {
            return uvec2(0u);
        }
    }
    uint _e38 = key_of(p_3, cell_1);
    uvec2 _e40 = b_ranges[_e38];
    return _e40;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    uint count = 0u;
    int n = 0;
    int s = 0;
    int k = 0;
    Params params = b_params;
    uint i = id_3.x;
    if ((i >= params.info.x)) {
        return;
    }
    ivec4 p_5 = b_points[i];
    ivec3 _e10 = cell_of(params, p_5);
    uint most = params.info.w;
    uint row = (i * (most + 1u));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e77 = n;
            n = (_e77 + 1);
        }
        loop_init = false;
        int _e21 = n;
        if ((_e21 < 27)) {
        } else {
            break;
        }
        {
            int _e23 = n;
            int _e28 = n;
            int _e30 = (_e28 / 3);
            int _e35 = n;
            ivec3 cell_3 = (_e10 + ivec3(((_e23 - 3 * (_e23 / 3)) - 1), ((_e30 - 3 * (_e30 / 3)) - 1), ((_e35 / 9) - 1)));
            uvec2 _e42 = range_of_buf0_(params, cell_3);
            int s_end2_ = int(_e42.y);
            s = int(_e42.x);
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e74 = s;
                    s = (_e74 + 1);
                }
                loop_init_1 = false;
                int _e48 = s;
                if ((_e48 < s_end2_)) {
                } else {
                    break;
                }
                {
                    int _e51 = s;
                    uint j_2 = b_pairs[_e51].y;
                    if ((j_2 == i)) {
                        continue;
                    }
                    ivec4 _e58 = b_points[j_2];
                    uint _e59 = near(params, cell_3, p_5, _e58);
                    uint _e60 = none();
                    if ((_e59 == _e60)) {
                        continue;
                    }
                    uint _e62 = count;
                    if ((_e62 < most)) {
                        uint _e67 = count;
                        b_rows[((row + 1u) + _e67)] = j_2;
                    }
                    uint _e70 = count;
                    count = (_e70 + 1u);
                }
            }
        }
    }
    int k_end3_ = int(most);
    uint _e80 = count;
    k = int(min(_e80, most));
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e95 = k;
            k = (_e95 + 1);
        }
        loop_init_2 = false;
        int _e84 = k;
        if ((_e84 < k_end3_)) {
        } else {
            break;
        }
        {
            int _e89 = k;
            b_rows[((row + 1u) + uint(_e89))] = 0u;
        }
    }
    uint _e99 = count;
    b_rows[row] = _e99;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 range_of_buf0_res(Params p_4, ivec3 cell_2) {
    if ((p_4.origin.w == 0)) {
        if (((((((cell_2.x < 0) || (cell_2.y < 0)) || (cell_2.z < 0)) || (cell_2.x >= int(p_4.size.x))) || (cell_2.y >= int(p_4.size.y))) || (cell_2.z >= int(p_4.size.z)))) {
            return uvec2(0u);
        }
    }
    uint _e38 = key_of(p_4, cell_2);
    uvec2 _e40 = b_ranges[_e38];
    return _e40;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    uvec2 best[16] = uvec2[16](uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u), uvec2(0u));
    uint count_1 = 0u;
    int n_1 = 0;
    int s_1 = 0;
    uint j = 0u;
    uint at = 0u;
    int k_1 = 0;
    uint j_1 = 0u;
    Params params = b_params;
    uint i = id_4.x;
    if ((i >= params.info.x)) {
        return;
    }
    ivec4 p_5 = b_points[i];
    ivec3 _e10 = cell_of(params, p_5);
    uint most = params.info.w;
    uint row = (i * (most + 1u));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e152 = n_1;
            n_1 = (_e152 + 1);
        }
        loop_init = false;
        int _e55 = n_1;
        if ((_e55 < 27)) {
        } else {
            break;
        }
        {
            int _e57 = n_1;
            int _e62 = n_1;
            int _e64 = (_e62 / 3);
            int _e69 = n_1;
            ivec3 cell_3 = (_e10 + ivec3(((_e57 - 3 * (_e57 / 3)) - 1), ((_e64 - 3 * (_e64 / 3)) - 1), ((_e69 / 9) - 1)));
            uvec2 _e76 = range_of_buf0_res(params, cell_3);
            int s_end6_ = int(_e76.y);
            s_1 = int(_e76.x);
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e149 = s_1;
                    s_1 = (_e149 + 1);
                }
                loop_init_1 = false;
                int _e82 = s_1;
                if ((_e82 < s_end6_)) {
                } else {
                    break;
                }
                {
                    int _e85 = s_1;
                    uint _e88 = b_pairs[_e85].y;
                    j = _e88;
                    uint _e90 = j;
                    if ((_e90 == i)) {
                        continue;
                    }
                    uint _e93 = j;
                    ivec4 _e95 = b_points[_e93];
                    uint _e96 = near(params, cell_3, p_5, _e95);
                    uint _e97 = none();
                    if ((_e96 == _e97)) {
                        continue;
                    }
                    uint _e99 = count_1;
                    uint kept = min(_e99, most);
                    uint _e101 = count_1;
                    count_1 = (_e101 + 1u);
                    if ((kept == most)) {
                        uvec2 last_1 = best[(most - 1u)];
                        uint _e114 = j;
                        if (((last_1.x < _e96) || ((last_1.x == _e96) && (last_1.y <= _e114)))) {
                            continue;
                        }
                    }
                    at = min(kept, (most - 1u));
                    while(true) {
                        uint _e122 = at;
                        if ((_e122 > 0u)) {
                        } else {
                            break;
                        }
                        {
                            uint _e125 = at;
                            uvec2 before = best[(_e125 - 1u)];
                            uint _e135 = j;
                            if (((before.x < _e96) || ((before.x == _e96) && (before.y <= _e135)))) {
                                break;
                            }
                            uint _e139 = at;
                            best[_e139] = before;
                            uint _e141 = at;
                            at = (_e141 - 1u);
                        }
                    }
                    uint _e144 = at;
                    uint _e146 = j;
                    best[_e144] = uvec2(_e96, _e146);
                }
            }
        }
    }
    int k_end7_ = int(most);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e178 = k_1;
            k_1 = (_e178 + 1);
        }
        loop_init_2 = false;
        int _e157 = k_1;
        if ((_e157 < k_end7_)) {
        } else {
            break;
        }
        {
            j_1 = 0u;
            int _e161 = k_1;
            uint _e163 = count_1;
            if ((uint(_e161) < _e163)) {
                int _e165 = k_1;
                uint _e168 = best[_e165].y;
                j_1 = _e168;
            }
            int _e172 = k_1;
            uint _e176 = j_1;
            b_rows[((row + 1u) + uint(_e172))] = _e176;
        }
    }
    uint _e182 = count_1;
    b_rows[row] = _e182;
    return;
}

)")};

inline Kernel keys() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8}), 2};
}

inline Kernel clear() {
    return {joined(kMetal, {0, 1, 7}),
            joined(kGlsl, {0, 9, 3, 10}), 1};
}

inline Kernel findRanges() {
    return {joined(kMetal, {0, 1, 8}),
            joined(kGlsl, {0, 11, 12, 3, 13}), 2};
}

inline Kernel neighbours() {
    return {joined(kMetal, {0, 1, 3, 4, 5, 2, 9, 10, 11, 12}),
            joined(kGlsl, {0, 1, 14, 15, 16, 3, 4, 5, 6, 7, 17, 18, 19, 20}), 4};
}

inline Kernel nearest() {
    return {joined(kMetal, {0, 1, 3, 4, 5, 2, 9, 10, 11, 13}),
            joined(kGlsl, {0, 1, 14, 15, 16, 3, 4, 5, 6, 7, 17, 18, 21, 22}), 4};
}

} // namespace nemi::compute::neighbour_grid
