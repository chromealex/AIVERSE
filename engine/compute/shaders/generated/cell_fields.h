// Made by tools/fledge/shaders.py from cell_fields.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::cell_fields {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 extra;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int up(int a, int b) {
    if (a >= 0) {
        return (a + b - 1) / b;
    }
    return -((-a) / b);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* seeds [[buffer(0)]], device int* sites [[buffer(1)]], device int* starts [[buffer(2)]], device int* out [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.y) {
        return;
    }
    int width = int(params.info.x);
    int row = int(id.x) * width;
    int count = 0;
    for (int q = 0, q_end1 = width; q < q_end1; q++) {
        if ((seeds[row + q] != 0u) == (params.info.z != 0u)) {
            continue;
        }
        int start = 0;
        while (count > 0) {
            int p = sites[row + count - 1];
            start = up(q * q - p * p, 2 * (q - p));
            if (start > starts[row + count - 1]) {
                break;
            }
            count -= 1;
        }
        if (count == 0) {
            start = 0;
        }
        if (start >= width) {
            continue;
        }
        sites[row + count] = q;
        starts[row + count] = start;
        count += 1;
    }
    int k = 0;
    for (int x = 0, x_end2 = width; x < x_end2; x++) {
        if (count == 0) {
            out[row + x] = -1;
            continue;
        }
        while (k + 1 < count) {
            if (starts[row + k + 1] > x) {
                break;
            }
            k += 1;
        }
        int d = x - sites[row + k];
        out[row + x] = d * d;
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device int* rows [[buffer(0)]], device int* sites [[buffer(1)]], device int* starts [[buffer(2)]], device uint2* out [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.x) {
        return;
    }
    int width = int(params.info.x);
    int height = int(params.info.y);
    int x = int(id.x);
    int line = x * height;
    int count = 0;
    for (int q = 0, q_end1 = height; q < q_end1; q++) {
        int value = rows[q * width + x];
        if (value < 0) {
            continue;
        }
        int start = 0;
        while (count > 0) {
            int p = sites[line + count - 1];
            start = up(value + q * q - rows[p * width + x] - p * p, 2 * (q - p));
            if (start > starts[line + count - 1]) {
                break;
            }
            count -= 1;
        }
        if (count == 0) {
            start = 0;
        }
        if (start >= height) {
            continue;
        }
        sites[line + count] = q;
        starts[line + count] = start;
        count += 1;
    }
    int k = 0;
    for (int y = 0, y_end2 = height; y < y_end2; y++) {
        if (count == 0) {
            out[y * width + x] = uint2(4294967295u, 2147483647u);
            continue;
        }
        while (k + 1 < count) {
            if (starts[line + k + 1] > y) {
                break;
            }
            k += 1;
        }
        int site = sites[line + k];
        out[y * width + x] = uint2(uint(rows[site * width + x] + (y - site) * (y - site)), 0u);
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* seeds [[buffer(0)]], const device uint2* inside [[buffer(1)]], device uint2* outside [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    if (seeds[i] == 0u) {
        return;
    }
    uint2 d = inside[i];
    outside[i] = uint2(uint(0) - d.x, (uint(0) - d.y) - select(uint(0), uint(1), d.x != 0u));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* passable [[buffer(0)]], const device uint* source [[buffer(1)]], device uint* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= (params.info.x * params.info.y)) {
        return;
    }
    out[i] = select(uint(0), source[i], passable[i] != 0u);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* passable [[buffer(0)]], const device uint* now [[buffer(1)]], device uint* next [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    int width = int(params.info.x);
    int height = int(params.info.y);
    uint loss = params.info.z;
    if (i >= (params.info.x * params.info.y)) {
        return;
    }
    uint best = now[i];
    if (passable[i] != 0u) {
        int x = int(i) % width;
        int y = int(i) / width;
        for (int dy = (-1), dy_end1 = 2; dy < dy_end1; dy++) {
            for (int dx = (-1), dx_end2 = 2; dx < dx_end2; dx++) {
                if (((dx == 0) && (dy == 0)) || (((params.info.w == 0u) && (dx != 0)) && (dy != 0))) {
                    continue;
                }
                if ((((x + dx < 0) || (y + dy < 0)) || (x + dx >= width)) || (y + dy >= height)) {
                    continue;
                }
                uint there = now[(y + dy) * width + x + dx];
                if (there > loss) {
                    best = max(best, there - loss);
                }
            }
        }
    }
    next[i] = best;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* mask [[buffer(0)]], device int* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= ((params.info.x * params.info.y) * params.info.z)) {
        return;
    }
    out[i] = select(-1, int(i), (params.extra.y == 1u) && (mask[i] != 0u));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* mask [[buffer(0)]], const device uint* seeds [[buffer(1)]], device int* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.extra.w) {
        return;
    }
    uint cell = seeds[id.x];
    if (mask[cell] != 0u) {
        out[cell] = 0;
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* mask [[buffer(0)]], const device int* now [[buffer(1)]], device int* next [[buffer(2)]], device atomic_uint* flags [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    int3 size_ = int3(int(params.info.x), int(params.info.y), int(params.info.z));
    if (i >= ((params.info.x * params.info.y) * params.info.z)) {
        return;
    }
    int old = now[i];
    int best = old;
    if (mask[i] != 0u) {
        int3 cell = int3(int(i % params.info.x), int((i / params.info.x) % params.info.y), int(i / (params.info.x * params.info.y)));
        for (int dz = (-1), dz_end1 = 2; dz < dz_end1; dz++) {
            for (int dy = (-1), dy_end2 = 2; dy < dy_end2; dy++) {
                for (int dx = (-1), dx_end3 = 2; dx < dx_end3; dx++) {
                    int axes = abs(dx) + abs(dy) + abs(dz);
                    if (((axes == 0) || ((params.extra.x == 0u) && (axes > 1))) || ((params.extra.x == 1u) && (axes > 2))) {
                        continue;
                    }
                    int3 at = cell + int3(dx, dy, dz);
                    if ((((((at.x < 0) || (at.y < 0)) || (at.z < 0)) || (at.x >= size_.x)) || (at.y >= size_.y)) || (at.z >= size_.z)) {
                        continue;
                    }
                    int there = now[(at.z * size_.y + at.y) * size_.x + at.x];
                    if (there < 0) {
                        continue;
                    }
                    if (params.extra.y == 0u) {
                        there += 1;
                    }
                    if ((best < 0) || (there < best)) {
                        best = there;
                    }
                }
            }
        }
    }
    next[i] = best;
    if (best != old) {
        atomic_fetch_max_explicit(&flags[int(params.extra.z)], uint(1), memory_order_relaxed);
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    uvec4 extra;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_seeds[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { int b_sites[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { int b_starts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { int b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(int up(int a, int b) {
    if ((a >= 0)) {
        return (((a + b) - 1) / b);
    }
    return -((-(a) / b));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    int count = 0;
    int q = 0;
    int start = 0;
    int k = 0;
    int x = 0;
    Params params = b_params;
    if ((id.x >= params.info.y)) {
        return;
    }
    int x_end2_ = int(params.info.x);
    int row = (int(id.x) * x_end2_);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e85 = q;
            q = (_e85 + 1);
        }
        loop_init = false;
        int _e17 = q;
        if ((_e17 < x_end2_)) {
        } else {
            break;
        }
        {
            int _e20 = q;
            uint _e23 = b_seeds[(row + _e20)];
            if (((_e23 != 0u) == (params.info.z != 0u))) {
                continue;
            }
            start = 0;
            while(true) {
                int _e33 = count;
                if ((_e33 > 0)) {
                } else {
                    break;
                }
                {
                    int _e37 = count;
                    int p = b_sites[((row + _e37) - 1)];
                    int _e43 = q;
                    int _e44 = q;
                    int _e48 = q;
                    int _e52 = up(((_e43 * _e44) - (p * p)), (2 * (_e48 - p)));
                    start = _e52;
                    int _e53 = start;
                    int _e55 = count;
                    int _e60 = b_starts[((row + _e55) - 1)];
                    if ((_e53 > _e60)) {
                        break;
                    }
                    int _e62 = count;
                    count = (_e62 - 1);
                }
            }
            int _e65 = count;
            if ((_e65 == 0)) {
                start = 0;
            }
            int _e69 = start;
            if ((_e69 >= x_end2_)) {
                continue;
            }
            int _e72 = count;
            int _e75 = q;
            b_sites[(row + _e72)] = _e75;
            int _e77 = count;
            int _e80 = start;
            b_starts[(row + _e77)] = _e80;
            int _e81 = count;
            count = (_e81 + 1);
        }
    }
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e131 = x;
            x = (_e131 + 1);
        }
        loop_init_1 = false;
        int _e91 = x;
        if ((_e91 < x_end2_)) {
        } else {
            break;
        }
        {
            int _e93 = count;
            if ((_e93 == 0)) {
                int _e97 = x;
                b_out[(row + _e97)] = -1;
                continue;
            }
            while(true) {
                int _e101 = k;
                int _e104 = count;
                if (((_e101 + 1) < _e104)) {
                } else {
                    break;
                }
                {
                    int _e107 = k;
                    int _e112 = b_starts[((row + _e107) + 1)];
                    int _e113 = x;
                    if ((_e112 > _e113)) {
                        break;
                    }
                    int _e115 = k;
                    k = (_e115 + 1);
                }
            }
            int _e118 = x;
            int _e120 = k;
            int _e123 = b_sites[(row + _e120)];
            int d = (_e118 - _e123);
            int _e126 = x;
            b_out[(row + _e126)] = (d * d);
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    uvec4 extra;
};
layout(std430, binding = 0) readonly buffer Block0 { int b_rows[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uvec2 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    int count_1 = 0;
    int q_1 = 0;
    int start_1 = 0;
    int k_1 = 0;
    int y = 0;
    Params params = b_params;
    if ((id_1.x >= params.info.x)) {
        return;
    }
    int width = int(params.info.x);
    int y_end4_ = int(params.info.y);
    int x_1 = int(id_1.x);
    int line = (x_1 * y_end4_);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e91 = q_1;
            q_1 = (_e91 + 1);
        }
        loop_init = false;
        int _e20 = q_1;
        if ((_e20 < y_end4_)) {
        } else {
            break;
        }
        {
            int _e23 = q_1;
            int value = b_rows[((_e23 * width) + x_1)];
            if ((value < 0)) {
                continue;
            }
            start_1 = 0;
            while(true) {
                int _e32 = count_1;
                if ((_e32 > 0)) {
                } else {
                    break;
                }
                {
                    int _e36 = count_1;
                    int p = b_sites[((line + _e36) - 1)];
                    int _e42 = q_1;
                    int _e43 = q_1;
                    int _e50 = b_rows[((p * width) + x_1)];
                    int _e54 = q_1;
                    int _e58 = up((((value + (_e42 * _e43)) - _e50) - (p * p)), (2 * (_e54 - p)));
                    start_1 = _e58;
                    int _e59 = start_1;
                    int _e61 = count_1;
                    int _e66 = b_starts[((line + _e61) - 1)];
                    if ((_e59 > _e66)) {
                        break;
                    }
                    int _e68 = count_1;
                    count_1 = (_e68 - 1);
                }
            }
            int _e71 = count_1;
            if ((_e71 == 0)) {
                start_1 = 0;
            }
            int _e75 = start_1;
            if ((_e75 >= y_end4_)) {
                continue;
            }
            int _e78 = count_1;
            int _e81 = q_1;
            b_sites[(line + _e78)] = _e81;
            int _e83 = count_1;
            int _e86 = start_1;
            b_starts[(line + _e83)] = _e86;
            int _e87 = count_1;
            count_1 = (_e87 + 1);
        }
    }
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e152 = y;
            y = (_e152 + 1);
        }
        loop_init_1 = false;
        int _e97 = y;
        if ((_e97 < y_end4_)) {
        } else {
            break;
        }
        {
            int _e99 = count_1;
            if ((_e99 == 0)) {
                int _e103 = y;
                b_out[((_e103 * width) + x_1)] = uvec2(4294967295u, 2147483647u);
                continue;
            }
            while(true) {
                int _e110 = k_1;
                int _e113 = count_1;
                if (((_e110 + 1) < _e113)) {
                } else {
                    break;
                }
                {
                    int _e116 = k_1;
                    int _e121 = b_starts[((line + _e116) + 1)];
                    int _e122 = y;
                    if ((_e121 > _e122)) {
                        break;
                    }
                    int _e124 = k_1;
                    k_1 = (_e124 + 1);
                }
            }
            int _e128 = k_1;
            int site = b_sites[(line + _e128)];
            int _e133 = y;
            int _e141 = b_rows[((site * width) + x_1)];
            int _e142 = y;
            int _e144 = y;
            b_out[((_e133 * width) + x_1)] = uvec2(uint((_e141 + ((_e142 - site) * (_e144 - site)))), 0u);
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec2 b_inside[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uvec2 b_outside[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    uint i = id_2.x;
    uint _e5 = b_params.info.x;
    if ((i >= _e5)) {
        return;
    }
    uint _e9 = b_seeds[i];
    if ((_e9 == 0u)) {
        return;
    }
    uvec2 d = b_inside[i];
    b_outside[i] = uvec2((0u - d.x), ((0u - d.y) - ((d.x != 0u) ? 1u : 0u)));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    uvec4 extra;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_passable[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_source[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    Params params = b_params;
    uint i = id_3.x;
    if ((i >= (params.info.x * params.info.y))) {
        return;
    }
    uint _e15 = b_source[i];
    uint _e18 = b_passable[i];
    b_out[i] = ((_e18 != 0u) ? _e15 : 0u);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_now[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_next[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    uint best = 0u;
    int dy = -1;
    int dx = 0;
    bool local = false;
    Params params = b_params;
    uint i = id_4.x;
    int width = int(params.info.x);
    int height = int(params.info.y);
    uint loss = params.info.z;
    if ((i >= (params.info.x * params.info.y))) {
        return;
    }
    uint _e20 = b_now[i];
    best = _e20;
    uint _e24 = b_passable[i];
    if ((_e24 != 0u)) {
        int _e27 = int(i);
        int x_1 = (_e27 - width * (_e27 / width));
        int y_1 = (int(i) / width);
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e99 = dy;
                dy = (_e99 + 1);
            }
            loop_init = false;
            int _e34 = dy;
            if ((_e34 < 2)) {
            } else {
                break;
            }
            {
                dx = -1;
                bool loop_init_1 = true;
                while(true) {
                    if (!loop_init_1) {
                        int _e96 = dx;
                        dx = (_e96 + 1);
                    }
                    loop_init_1 = false;
                    int _e39 = dx;
                    if ((_e39 < 2)) {
                    } else {
                        break;
                    }
                    {
                        int _e41 = dx;
                        int _e44 = dy;
                        if (!(((_e41 == 0) && (_e44 == 0)))) {
                            int _e55 = dx;
                            int _e59 = dy;
                            local = (((params.info.w == 0u) && (_e55 != 0)) && (_e59 != 0));
                        } else {
                            local = true;
                        }
                        bool _e64 = local;
                        if (_e64) {
                            continue;
                        }
                        int _e65 = dx;
                        int _e69 = dy;
                        int _e74 = dx;
                        int _e78 = dy;
                        if ((((((x_1 + _e65) < 0) || ((y_1 + _e69) < 0)) || ((x_1 + _e74) >= width)) || ((y_1 + _e78) >= height))) {
                            continue;
                        }
                        int _e83 = dy;
                        int _e87 = dx;
                        uint there_1 = b_now[((((y_1 + _e83) * width) + x_1) + _e87)];
                        if ((there_1 > loss)) {
                            uint _e92 = best;
                            best = max(_e92, (there_1 - loss));
                        }
                    }
                }
            }
        }
    }
    uint _e103 = best;
    b_next[i] = _e103;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    uvec4 extra;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_mask[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { int b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_5 = gl_GlobalInvocationID;
    bool local_1 = false;
    Params params = b_params;
    uint i = id_5.x;
    if ((i >= ((params.info.x * params.info.y) * params.info.z))) {
        return;
    }
    if ((params.extra.y == 1u)) {
        uint _e24 = b_mask[i];
        local_1 = (_e24 != 0u);
    } else {
        local_1 = false;
    }
    bool _e28 = local_1;
    b_out[i] = (_e28 ? int(i) : -1);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_seeds[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { int b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_6 = gl_GlobalInvocationID;
    uint _e5 = b_params.extra.w;
    if ((id_6.x >= _e5)) {
        return;
    }
    uint cell = b_seeds[id_6.x];
    uint _e13 = b_mask[cell];
    if ((_e13 != 0u)) {
        b_out[cell] = 0;
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { int b_now[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { int b_next[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_flags[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_7 = gl_GlobalInvocationID;
    int best_1 = 0;
    int dz = -1;
    int dy_1 = 0;
    int dx_1 = 0;
    int there = 0;
    Params params = b_params;
    uint i = id_7.x;
    ivec3 size = ivec3(int(params.info.x), int(params.info.y), int(params.info.z));
    if ((i >= ((params.info.x * params.info.y) * params.info.z))) {
        return;
    }
    int old = b_now[i];
    best_1 = old;
    uint _e29 = b_mask[i];
    if ((_e29 != 0u)) {
        uint _e33 = params.info.x;
        uint _e38 = (i / params.info.x);
        uint _e40 = params.info.y;
        ivec3 cell = ivec3(int((i - _e33 * (i / _e33))), int((_e38 - _e40 * (_e38 / _e40))), int((i / (params.info.x * params.info.y))));
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e158 = dz;
                dz = (_e158 + 1);
            }
            loop_init = false;
            int _e54 = dz;
            if ((_e54 < 2)) {
            } else {
                break;
            }
            {
                dy_1 = -1;
                bool loop_init_1 = true;
                while(true) {
                    if (!loop_init_1) {
                        int _e155 = dy_1;
                        dy_1 = (_e155 + 1);
                    }
                    loop_init_1 = false;
                    int _e59 = dy_1;
                    if ((_e59 < 2)) {
                    } else {
                        break;
                    }
                    {
                        dx_1 = -1;
                        bool loop_init_2 = true;
                        while(true) {
                            if (!loop_init_2) {
                                int _e152 = dx_1;
                                dx_1 = (_e152 + 1);
                            }
                            loop_init_2 = false;
                            int _e64 = dx_1;
                            if ((_e64 < 2)) {
                            } else {
                                break;
                            }
                            {
                                int _e66 = dx_1;
                                int _e68 = dy_1;
                                int _e71 = dz;
                                int axes = ((abs(_e66) + abs(_e68)) + abs(_e71));
                                if ((((axes == 0) || ((params.extra.x == 0u) && (axes > 1))) || ((params.extra.x == 1u) && (axes > 2)))) {
                                    continue;
                                }
                                int _e92 = dx_1;
                                int _e93 = dy_1;
                                int _e94 = dz;
                                ivec3 at = (cell + ivec3(_e92, _e93, _e94));
                                if (((((((at.x < 0) || (at.y < 0)) || (at.z < 0)) || (at.x >= size.x)) || (at.y >= size.y)) || (at.z >= size.z))) {
                                    continue;
                                }
                                int _e131 = b_now[((((at.z * size.y) + at.y) * size.x) + at.x)];
                                there = _e131;
                                int _e133 = there;
                                if ((_e133 < 0)) {
                                    continue;
                                }
                                if ((params.extra.y == 0u)) {
                                    int _e140 = there;
                                    there = (_e140 + 1);
                                }
                                int _e143 = best_1;
                                int _e146 = there;
                                int _e147 = best_1;
                                if (((_e143 < 0) || (_e146 < _e147))) {
                                    int _e150 = there;
                                    best_1 = _e150;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    int _e162 = best_1;
    b_next[i] = _e162;
    int _e163 = best_1;
    if ((_e163 != old)) {
        uint _e171 = atomicMax(b_flags[int(params.extra.z)], 1u);
        return;
    } else {
        return;
    }
}

)")};

inline Kernel rowDistances() {
    return {joined(kMetal, {0, 1, 2, 3}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7}), 4};
}

inline Kernel columnDistances() {
    return {joined(kMetal, {0, 1, 2, 4}),
            joined(kGlsl, {0, 8, 2, 3, 9, 5, 6, 10}), 4};
}

inline Kernel joinSides() {
    return {joined(kMetal, {0, 1, 5}),
            joined(kGlsl, {0, 1, 11, 12, 5, 13}), 3};
}

inline Kernel spreadBegin() {
    return {joined(kMetal, {0, 1, 6}),
            joined(kGlsl, {0, 14, 15, 16, 5, 17}), 3};
}

inline Kernel spread() {
    return {joined(kMetal, {0, 1, 7}),
            joined(kGlsl, {0, 14, 18, 19, 5, 20}), 3};
}

inline Kernel volumeBegin() {
    return {joined(kMetal, {0, 1, 8}),
            joined(kGlsl, {0, 21, 22, 5, 23}), 2};
}

inline Kernel volumePlant() {
    return {joined(kMetal, {0, 1, 9}),
            joined(kGlsl, {0, 21, 24, 25, 5, 26}), 3};
}

inline Kernel volumeStep() {
    return {joined(kMetal, {0, 1, 10}),
            joined(kGlsl, {0, 21, 27, 28, 29, 5, 30}), 4};
}

} // namespace nemi::compute::cell_fields
