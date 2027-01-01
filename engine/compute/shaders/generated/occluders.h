// Made by tools/fledge/shaders.py from occluders.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::occluders {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Occluder {
    float4 c0;
    float4 c1;
    float4 c2;
    float4 c3;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 extra;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* points [[buffer(0)]], const device uint4* triangles [[buffer(1)]], const device Occluder* occluders [[buffer(2)]], device float4* projected [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.w) {
        return;
    }
    projected[(3u * i) + 1u] = float4(0.0f);
    uint4 t = triangles[i];
    if ((t.w >= params.info.z) || (max(t.x, max(t.y, t.z)) >= params.extra.x)) {
        return;
    }
    float3 x = float3(0.0f);
    float3 y = float3(0.0f);
    float far = 0.0f;
    for (int k = 0, k_end1 = 3; k < k_end1; k++) {
        float4 q = points[t[k]];
        float4 c = occluders[t.w].c0 * q.x + occluders[t.w].c1 * q.y + occluders[t.w].c2 * q.z + occluders[t.w].c3;
        if ((!(c.w > 1e-5f)) || (c.z <= (-c.w))) {
            return;
        }
        x[k] = (c.x / c.w * 0.5f + 0.5f) * float(params.info.x);
        y[k] = (c.y / c.w * 0.5f + 0.5f) * float(params.info.y);
        far = max(far, c.z / c.w * 0.5f + 0.5f);
    }
    float area = (x.y - x.x) * (y.z - y.x) - (x.z - x.x) * (y.y - y.x);
    if ((far >= 1.0f) || (!(abs(area) > 1e-12f))) {
        return;
    }
    projected[3u * i] = float4(x, min(1.0f, far * 1.000002f + 2e-6f));
    projected[(3u * i) + 1u] = float4(y, select(-1.0f, 1.0f, area > 0.0f));
    projected[(3u * i) + 2u] = float4(floor(min(x.x, min(x.y, x.z))) - 1.0f, floor(min(y.x, min(y.y, y.z))) - 1.0f, ceil(max(x.x, max(x.y, x.z))) + 1.0f, ceil(max(y.x, max(y.y, y.z))) + 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* projected [[buffer(0)]], const device Occluder* occluders [[buffer(1)]], device float* depths [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint width = params.info.x + 1u;
    uint all_ = width * (params.info.y + 1u);
    if (i >= (all_ * params.info.z)) {
        return;
    }
    uint corner = i % all_;
    float x = float(corner % width);
    float y = float(corner / width);
    uint4 list = occluders[i / all_].info;
    float best = -1.0f;
    for (int t = int(list.x), t_end1 = int(min(list.x + list.y, params.info.w)); t < t_end1; t++) {
        float4 ys = projected[3 * t + 1];
        if (ys.w == 0.0f) {
            continue;
        }
        float4 box = projected[3 * t + 2];
        if ((((x < box.x) || (x > box.z)) || (y < box.y)) || (y > box.w)) {
            continue;
        }
        float4 xs = projected[3 * t];
        bool inside = true;
        for (int a = 0, a_end2 = 3; a < a_end2; a++) {
            int b = (a + 1) % 3;
            float ex = xs[b] - xs[a];
            float ey = ys[b] - ys[a];
            if (ys.w * (ex * (y - ys[a]) - ey * (x - xs[a])) < 0.001f * sqrt(ex * ex + ey * ey)) {
                inside = false;
                break;
            }
        }
        if (inside) {
            best = max(best, xs.w);
        }
    }
    depths[i] = best;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* depths [[buffer(0)]], device float* pixels [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint width = params.info.x;
    if (i >= (width * params.info.y)) {
        return;
    }
    uint row = width + 1u;
    uint corner = (i / width * row) + (i % width);
    float d = 1.0f;
    for (int o = 0, o_end1 = int(params.info.z); o < o_end1; o++) {
        uint at = ((uint(o) * row) * (params.info.y + 1u)) + corner;
        float a = depths[at];
        float b = depths[at + 1u];
        float c = depths[at + row];
        float e = depths[(at + row) + 1u];
        if (min(min(a, b), min(c, e)) < 0.0f) {
            continue;
        }
        d = min(d, max(max(a, b), max(c, e)));
    }
    pixels[i] = d;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Occluder {
    vec4 c0_;
    vec4 c1_;
    vec4 c2_;
    vec4 c3_;
    uvec4 info;
};
struct Params {
    uvec4 info;
    uvec4 extra;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec4 b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { Occluder b_occluders[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { vec4 b_projected[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec3 x = vec3(0.0);
    vec3 y = vec3(0.0);
    float far = 0.0;
    int k = 0;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.w)) {
        return;
    }
    b_projected[((3u * i) + 1u)] = vec4(0.0);
    uvec4 t_1 = b_triangles[i];
    if (((t_1.w >= params.info.z) || (max(t_1.x, max(t_1.y, t_1.z)) >= params.extra.x))) {
        return;
    }
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e123 = k;
            k = (_e123 + 1);
        }
        loop_init = false;
        int _e42 = k;
        if ((_e42 < 3)) {
        } else {
            break;
        }
        {
            int _e45 = k;
            vec4 q = b_points[t_1[_e45]];
            vec4 _e53 = b_occluders[t_1.w].c0_;
            vec4 _e60 = b_occluders[t_1.w].c1_;
            vec4 _e68 = b_occluders[t_1.w].c2_;
            vec4 _e76 = b_occluders[t_1.w].c3_;
            vec4 c = ((((_e53 * q.x) + (_e60 * q.y)) + (_e68 * q.z)) + _e76);
            if ((!((c.w > 1e-5)) || (c.z <= -(c.w)))) {
                return;
            }
            int _e87 = k;
            x[_e87] = ((((c.x / c.w) * 0.5) + 0.5) * float(params.info.x));
            int _e100 = k;
            y[_e100] = ((((c.y / c.w) * 0.5) + 0.5) * float(params.info.y));
            float _e113 = far;
            far = max(_e113, (((c.z / c.w) * 0.5) + 0.5));
        }
    }
    float _e126 = x.y;
    float _e128 = x.x;
    float _e131 = y.z;
    float _e133 = y.x;
    float _e137 = x.z;
    float _e139 = x.x;
    float _e142 = y.y;
    float _e144 = y.x;
    float area = (((_e126 - _e128) * (_e131 - _e133)) - ((_e137 - _e139) * (_e142 - _e144)));
    float _e148 = far;
    if (((_e148 >= 1.0) || !((abs(area) > 1e-12)))) {
        return;
    }
    vec3 _e160 = x;
    float _e161 = far;
    b_projected[(3u * i)] = vec4(_e160, min(1.0, ((_e161 * 1.000002) + 2e-6)));
    vec3 _e175 = y;
    b_projected[((3u * i) + 1u)] = vec4(_e175, ((area > 0.0) ? 1.0 : -1.0));
    float _e189 = x.x;
    float _e191 = x.y;
    float _e193 = x.z;
    float _e200 = y.x;
    float _e202 = y.y;
    float _e204 = y.z;
    float _e211 = x.x;
    float _e213 = x.y;
    float _e215 = x.z;
    float _e222 = y.x;
    float _e224 = y.y;
    float _e226 = y.z;
    b_projected[((3u * i) + 2u)] = vec4((floor(min(_e189, min(_e191, _e193))) - 1.0), (floor(min(_e200, min(_e202, _e204))) - 1.0), (ceil(max(_e211, max(_e213, _e215))) + 1.0), (ceil(max(_e222, max(_e224, _e226))) + 1.0));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Occluder {
    vec4 c0_;
    vec4 c1_;
    vec4 c2_;
    vec4 c3_;
    uvec4 info;
};
struct Params {
    uvec4 info;
    uvec4 extra;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_projected[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Occluder b_occluders[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { float b_depths[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    float best = -1.0;
    int t = 0;
    bool inside = false;
    int a = 0;
    Params params = b_params;
    uint i = id_1.x;
    uint width = (params.info.x + 1u);
    uint all_ = (width * (params.info.y + 1u));
    if ((i >= (all_ * params.info.z))) {
        return;
    }
    uint corner = (i - all_ * (i / all_));
    float x_1 = float((corner - width * (corner / width)));
    float y_1 = float((corner / width));
    uvec4 list = b_occluders[(i / all_)].info;
    int t_end2_ = int(min((list.x + list.y), params.info.w));
    t = int(list.x);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e124 = t;
            t = (_e124 + 1);
        }
        loop_init = false;
        int _e39 = t;
        if ((_e39 < t_end2_)) {
        } else {
            break;
        }
        {
            int _e42 = t;
            vec4 ys = b_projected[((3 * _e42) + 1)];
            if ((ys.w == 0.0)) {
                continue;
            }
            int _e53 = t;
            vec4 box = b_projected[((3 * _e53) + 2)];
            if (((((x_1 < box.x) || (x_1 > box.z)) || (y_1 < box.y)) || (y_1 > box.w))) {
                continue;
            }
            int _e72 = t;
            vec4 xs = b_projected[(3 * _e72)];
            inside = true;
            a = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e117 = a;
                    a = (_e117 + 1);
                }
                loop_init_1 = false;
                int _e82 = a;
                if ((_e82 < 3)) {
                } else {
                    break;
                }
                {
                    int _e84 = a;
                    int _e86 = (_e84 + 1);
                    int b = (_e86 - 3 * (_e86 / 3));
                    int _e90 = a;
                    float ex = (xs[b] - xs[_e90]);
                    int _e94 = a;
                    float ey = (ys[b] - ys[_e94]);
                    int _e98 = a;
                    int _e102 = a;
                    if (((ys.w * ((ex * (y_1 - ys[_e98])) - (ey * (x_1 - xs[_e102])))) < (0.001 * sqrt(((ex * ex) + (ey * ey)))))) {
                        inside = false;
                        break;
                    }
                }
            }
            bool _e119 = inside;
            if (_e119) {
                float _e120 = best;
                best = max(_e120, xs.w);
            }
        }
    }
    float _e128 = best;
    b_depths[i] = _e128;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    uvec4 extra;
};
layout(std430, binding = 0) readonly buffer Block0 { float b_depths[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { float b_pixels[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    float d = 1.0;
    int o = 0;
    Params params = b_params;
    uint i = id_2.x;
    uint width = params.info.x;
    if ((i >= (width * params.info.y))) {
        return;
    }
    uint row = (width + 1u);
    uint corner = (((i / width) * row) + (i - width * (i / width)));
    int o_end4_ = int(params.info.z);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e63 = o;
            o = (_e63 + 1);
        }
        loop_init = false;
        int _e23 = o;
        if ((_e23 < o_end4_)) {
        } else {
            break;
        }
        {
            int _e25 = o;
            uint at = (((uint(_e25) * row) * (params.info.y + 1u)) + corner);
            float a_1 = b_depths[at];
            float b = b_depths[(at + 1u)];
            float c = b_depths[(at + row)];
            float e = b_depths[((at + row) + 1u)];
            if ((min(min(a_1, b), min(c, e)) < 0.0)) {
                continue;
            }
            float _e57 = d;
            d = min(_e57, max(max(a_1, b), max(c, e)));
        }
    }
    float _e67 = d;
    b_pixels[i] = _e67;
    return;
}

)")};

inline Kernel project() {
    return {joined(kMetal, {0, 1, 2, 3}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6}), 4};
}

inline Kernel corners() {
    return {joined(kMetal, {0, 1, 2, 4}),
            joined(kGlsl, {0, 7, 8, 9, 5, 10}), 3};
}

inline Kernel resolve() {
    return {joined(kMetal, {0, 2, 5}),
            joined(kGlsl, {0, 11, 12, 5, 13}), 2};
}

} // namespace nemi::compute::occluders
