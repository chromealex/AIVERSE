// Made by tools/fledge/shaders.py from heat.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::heat {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    int4 size_;
    int4 outside;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint matter_of_buf0(const device uint* matter, uint c) {
    return (matter[c >> 2] >> ((c & 3u) * 8u)) & 255u;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* matter [[buffer(0)]], const device int4* laws [[buffer(1)]], const device int2* air [[buffer(2)]], const device int* energy [[buffer(3)]], device int2* out [[buffer(4)]], constant Params& params [[buffer(8)]]) {
    uint c = id.x + uint(params.size_.w);
    if (c >= uint(params.size_.x * params.size_.y * params.size_.z)) {
        return;
    }
    uint m = matter_of_buf0(matter, c);
    if (m == 0u) {
        out[c] = air[c];
        return;
    }
    int4 a = laws[m * 3u];
    int4 b = laws[(m * 3u) + 1u];
    int h = energy[c];
    int over = max(h - b.x, 0) >> 6;
    int most = select(1048576, b.y - a.z, b.y != 0);
    int temperature = min(((h >> 6) * a.x) >> 11, a.z) + min((over * a.y) >> 11, most);
    out[c] = int2(temperature, select(b.z, b.w, h > a.w + (b.x - a.w) / 2 - 1));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* matter [[buffer(0)]], const device int2* air [[buffer(1)]], const device int2* state [[buffer(2)]], device int* energy [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint c = id.x + uint(params.size_.w);
    int3 n = params.size_.xyz;
    if (c >= uint(n.x * n.y * n.z)) {
        return;
    }
    if (matter_of_buf0(matter, c) == 0u) {
        return;
    }
    int3 at = int3(int(c) % n.x, (int(c) / n.x) % n.y, int(c) / (n.x * n.y));
    int2 own = state[c];
    int sum = 0;
    for (int d = 0, d_end1 = 6; d < d_end1; d++) {
        int3 q = at;
        int step_ = (d & 1) * 2 - 1;
        if (d < 2) {
            q.x += step_;
        } else if (d < 4) {
            q.y += step_;
        } else {
            q.z += step_;
        }
        int2 other = air[c];
        if (q.y < 0) {
            other = params.outside.xy;
        } else if (((((q.x >= 0) && (q.z >= 0)) && (q.x < n.x)) && (q.y < n.y)) && (q.z < n.z)) {
            other = state[q.x + n.x * (q.y + n.y * q.z)];
        }
        int flow = (other.x - own.x) * min(other.y, own.y);
        sum += (flow + ((flow >> 31) & 255)) >> 8;
    }
    energy[c] += sum;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    ivec4 size;
    ivec4 outside;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_matter[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { ivec4 b_laws[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { ivec2 b_air[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { int b_energy[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { ivec2 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uint matter_of_buf0_(uint c) {
    uint _e5 = b_matter[(c >> 2u)];
    return ((_e5 >> uint(((c & 3u) * 8u))) & 255u);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    Params params = b_params;
    uint c_2 = (id.x + uint(params.size.w));
    if ((c_2 >= uint(((params.size.x * params.size.y) * params.size.z)))) {
        return;
    }
    uint _e18 = matter_of_buf0_(c_2);
    if ((_e18 == 0u)) {
        ivec2 _e25 = b_air[c_2];
        b_out[c_2] = _e25;
        return;
    }
    ivec4 a = b_laws[(_e18 * 3u)];
    ivec4 b = b_laws[((_e18 * 3u) + 1u)];
    int h = b_energy[c_2];
    int over = (max((h - b.x), 0) >> 6u);
    int most = ((b.y != 0) ? (b.y - a.z) : 1048576);
    int temperature = (min((((h >> 6u) * a.x) >> 11u), a.z) + min(((over * a.y) >> 11u), most));
    b_out[c_2] = ivec2(temperature, ((h > ((a.w + ((b.x - a.w) / 2)) - 1)) ? b.w : b.z));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { ivec2 b_air[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { ivec2 b_state[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { int b_energy[]; };

)"),
NEMI_COMPUTE_GLSL(R"(uint matter_of_buf0_res(uint c_1) {
    uint _e5 = b_matter[(c_1 >> 2u)];
    return ((_e5 >> uint(((c_1 & 3u) * 8u))) & 255u);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    int sum = 0;
    int d = 0;
    ivec3 q = ivec3(0);
    ivec2 other = ivec2(0);
    Params params = b_params;
    uint c_2 = (id_1.x + uint(params.size.w));
    ivec3 n = params.size.xyz;
    if ((c_2 >= uint(((n.x * n.y) * n.z)))) {
        return;
    }
    uint _e17 = matter_of_buf0_res(c_2);
    if ((_e17 == 0u)) {
        return;
    }
    int _e20 = int(c_2);
    int _e21 = n.x;
    int _e25 = (int(c_2) / n.x);
    int _e26 = n.y;
    ivec3 at = ivec3((_e20 - _e21 * (_e20 / _e21)), (_e25 - _e26 * (_e25 / _e26)), (int(c_2) / (n.x * n.y)));
    ivec2 own = b_state[c_2];
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e135 = d;
            d = (_e135 + 1);
        }
        loop_init = false;
        int _e42 = d;
        if ((_e42 < 6)) {
        } else {
            break;
        }
        {
            q = at;
            int _e45 = d;
            int step_ = (((_e45 & 1) * 2) - 1);
            int _e52 = d;
            if ((_e52 < 2)) {
                int _e56 = q.x;
                q.x = (_e56 + step_);
            } else {
                int _e58 = d;
                if ((_e58 < 4)) {
                    int _e62 = q.y;
                    q.y = (_e62 + step_);
                } else {
                    int _e65 = q.z;
                    q.z = (_e65 + step_);
                }
            }
            ivec2 _e69 = b_air[c_2];
            other = _e69;
            int _e72 = q.y;
            if ((_e72 < 0)) {
                other = params.outside.xy;
            } else {
                int _e78 = q.x;
                int _e82 = q.z;
                int _e87 = q.x;
                int _e92 = q.y;
                int _e97 = q.z;
                if ((((((_e78 >= 0) && (_e82 >= 0)) && (_e87 < n.x)) && (_e92 < n.y)) && (_e97 < n.z))) {
                    int _e103 = q.x;
                    int _e106 = q.y;
                    int _e109 = q.z;
                    ivec2 _e115 = b_state[(_e103 + (n.x * (_e106 + (n.y * _e109))))];
                    other = _e115;
                }
            }
            int _e117 = other.x;
            int _e121 = other.y;
            int flow = ((_e117 - own.x) * min(_e121, own.y));
            int _e125 = sum;
            sum = (_e125 + ((flow + ((flow >> 31u) & 255)) >> 8u));
        }
    }
    int _e139 = b_energy[c_2];
    int _e140 = sum;
    b_energy[c_2] = (_e139 + _e140);
    return;
}

)")};

inline Kernel temperatures() {
    return {joined(kMetal, {0, 1, 2, 3}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8}), 5};
}

inline Kernel exchange() {
    return {joined(kMetal, {0, 1, 2, 4}),
            joined(kGlsl, {0, 1, 9, 10, 11, 6, 12, 13}), 4};
}

} // namespace nemi::compute::heat
