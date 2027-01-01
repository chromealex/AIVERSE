// Made by tools/fledge/shaders.py from portals.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::portals {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Eye {
    float4 eye;
    uint4 info;
    float4 planes[6];
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    float4 tolerance;
};

)"),
NEMI_MSL_SOURCE(R"(struct Frame {
    uint room;
    uint link;
    uint first;
    uint planes;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint bit(uint room) {
    return uint(1) << (room & 31u);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Eye* eyes [[buffer(0)]], const device uint2* ranges [[buffer(1)]], const device uint4* links [[buffer(2)]], const device float4* corners [[buffer(3)]], device uint* rows [[buffer(4)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint row = i * params.info.w;
    for (int w = 0, w_end1 = int(params.info.w); w < w_end1; w++) {
        rows[row + uint(w)] = uint(0);
    }
    float tolerance = params.tolerance.x;
    float3 eye = eyes[i].eye.xyz;
    uint4 start = eyes[i].info;
    if ((start.y > 6u) || (start.x >= params.info.y)) {
        rows[row] = uint(1);
        return;
    }
    float4 planes[160];
    for (int i_2 = 0; i_2 < 160; i_2++) { planes[i_2] = float4(0.0f); }
    for (int k = 0, k_end3 = int(start.y); k < k_end3; k++) {
        planes[k] = eyes[i].planes[k];
    }
    uint used = start.y;
    uint on_way[32];
    for (int i_4 = 0; i_4 < 32; i_4++) { on_way[i_4] = uint(0); }
    on_way[start.x >> 5] = bit(start.x);
    rows[(row + 1u) + (start.x >> 5)] = bit(start.x);
    Frame stack[17];
    for (int i_5 = 0; i_5 < 17; i_5++) { stack[i_5] = Frame{uint(0), uint(0), uint(0), uint(0)}; }
    stack[0] = Frame{start.x, ranges[start.x].x, uint(0), start.y};
    int top = 1;
    uint visits = uint(1);
    bool full = false;
    float3 shape[24];
    for (int i_6 = 0; i_6 < 24; i_6++) { shape[i_6] = float3(0.0f); }
    float3 cut[24];
    for (int i_7 = 0; i_7 < 24; i_7++) { cut[i_7] = float3(0.0f); }
    while ((top > 0) && (!full)) {
        Frame f = stack[top - 1];
        if (f.link >= ranges[f.room].y) {
            on_way[f.room >> 5] = on_way[f.room >> 5] & (~bit(f.room));
            used = f.first;
            top -= 1;
            continue;
        }
        stack[top - 1] = Frame{f.room, f.link + 1u, f.first, f.planes};
        uint4 link = links[f.link];
        uint next = link.y;
        if ((on_way[next >> 5] & bit(next)) != 0u) {
            continue;
        }
        int n = int(link.w);
        for (int k = 0, k_end8 = n; k < k_end8; k++) {
            shape[k] = corners[link.z + uint(k)].xyz;
        }
        for (int p = 0, p_end9 = int(f.planes); p < p_end9; p++) {
            if (n < 3) {
                break;
            }
            float4 plane = planes[f.first + uint(p)];
            int m = 0;
            for (int k = 0, k_end10 = n; k < k_end10; k++) {
                if (m >= 22) {
                    break;
                }
                float3 a = shape[k];
                float3 b = shape[(k + 1) % n];
                float da = dot(plane.xyz, a) + plane.w + tolerance;
                float db = dot(plane.xyz, b) + plane.w + tolerance;
                if (da >= 0.0f) {
                    cut[m] = a;
                    m += 1;
                }
                if ((da >= 0.0f) != (db >= 0.0f)) {
                    cut[m] = a + (b - a) * (da / (da - db));
                    m += 1;
                }
            }
            if (m >= 22) {
                full = true;
                break;
            }
            n = m;
            for (int k = 0, k_end11 = n; k < k_end11; k++) {
                shape[k] = cut[k];
            }
        }
        if (full) {
            break;
        }
        if (n < 3) {
            continue;
        }
        visits = visits + 1u;
        if (((visits > params.info.z) || (top >= 16)) || (int(used) + n + 1 > 160)) {
            full = true;
            break;
        }
        rows[(row + 1u) + (next >> 5)] = rows[(row + 1u) + (next >> 5)] | bit(next);
        float3 middle = float3(0.0f);
        float size_ = 1.0f;
        for (int k = 0, k_end12 = n; k < k_end12; k++) {
            middle = middle + shape[k] / float(n);
            size_ = max(size_, max(abs(shape[k].x), max(abs(shape[k].y), abs(shape[k].z))));
        }
        float3 normal = cross(shape[1] - shape[0], shape[2] - shape[0]);
        float l = length(normal);
        float away = 0.0f;
        if (l > 0.0f) {
            away = abs(dot(normal, eye - shape[0])) / l;
        }
        uint first = used;
        uint count = f.planes;
        if ((l <= 1e-6f * size_ * size_) || (away <= 0.0001f * size_)) {
            for (int k = 0, k_end13 = int(f.planes); k < k_end13; k++) {
                planes[first + uint(k)] = planes[f.first + uint(k)];
            }
        } else {
            for (int k = 0, k_end14 = n; k < k_end14; k++) {
                float3 side = cross(shape[k] - eye, shape[(k + 1) % n] - eye);
                float d = -dot(side, eye);
                if (dot(side, middle) + d < 0.0f) {
                    side = -side;
                    d = -d;
                }
                planes[first + uint(k)] = float4(side, d + tolerance * length(side));
            }
            float3 back = normal;
            float d = -dot(normal, shape[0]);
            if (dot(back, eye) + d > 0.0f) {
                back = -back;
                d = -d;
            }
            planes[first + uint(n)] = float4(back, d + tolerance * l);
            count = uint(n) + 1u;
        }
        used = first + count;
        on_way[next >> 5] = on_way[next >> 5] | bit(next);
        stack[top] = Frame{next, ranges[next].x, first, count};
        top += 1;
    }
    if (full) {
        rows[row] = uint(1);
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Eye {
    vec4 eye;
    uvec4 info;
    vec4 planes[6];
};
struct Params {
    uvec4 info;
    vec4 tolerance;
};
struct Frame {
    uint room;
    uint link;
    uint first;
    uint planes;
};
layout(std430, binding = 0) readonly buffer Block0 { Eye b_eyes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec2 b_ranges[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uvec4 b_links[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { vec4 b_corners[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { uint b_rows[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uint bit(uint room) {
    return (1u << uint((room & 31u)));
}

)"),
NEMI_COMPUTE_GLSL((R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    int w = 0;
    vec4 planes[160] = vec4[160](vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
    int i_2_ = 0;
    int k = 0;
    uint used = 0u;
    uint on_way[32] = uint[32](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    Frame stack[17] = Frame[17](Frame(0u, 0u, 0u, 0u), Frame(0u, 0u, 0u, 0u), Frame(0u, 0u, 0u, 0u), Frame(0u, 0u, 0u, 0u), Frame(0u, 0u, 0u, 0u), Frame(0u, 0u, 0u, 0u), Frame(0u, 0u, 0u, 0u), Frame(0u, 0u, 0u, 0u), Frame(0u, 0u, 0u, 0u), Frame(0u, 0u, 0u, 0u), Frame(0u, 0u, 0u, 0u), Frame(0u, 0u, 0u, 0u), Frame(0u, 0u, 0u, 0u), Frame(0u, 0u, 0u, 0u), Frame(0u, 0u, 0u, 0u), Frame(0u, 0u, 0u, 0u), Frame(0u, 0u, 0u, 0u));
    int top = 1;
    uint visits = 1u;
    bool full = false;
    vec3 shape[24] = vec3[24](vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0));
    vec3 cut[24] = vec3[24](vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0));
    int n = 0;
    int k_1 = 0;
    int p = 0;
    int m = 0;
    int k_2 = 0;
    int k_3 = 0;
    vec3 middle = vec3(0.0);
    float size = 0.0;
    int k_4 = 0;
    float away = 0.0;
    uint count = 0u;
    int k_5 = 0;
    int k_6 = 0;
    vec3 side = vec3(0.0);
    float d = 0.0;
    vec3 back = vec3(0.0);
    float d_1 = 0.0;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.x)) {
        return;
    }
    uint row = (i * params.info.w);
    int w_end1_ = int(params.info.w);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e24 = w;
            w = (_e24 + 1);
        }
        loop_init = false;
        int _e15 = w;
        if ((_e15 < w_end1_)) {
        } else {
            break;
        }
        {
            int _e18 = w;
            b_rows[(row + uint(_e18))] = 0u;
        }
    }
    float tolerance = params.tolerance.x;
    vec4 _e31 = b_eyes[i].eye;
    vec3 eye = _e31.xyz;
    uvec4 start = b_eyes[i].info;
    if (((start.y > 6u) || (start.x >= params.info.y))) {
        b_rows[row] = 1u;
        return;
    }
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e59 = i_2_;
            i_2_ = (_e59 + 1);
        }
        loop_init_1 = false;
        int _e51 = i_2_;
        if ((_e51 < 160)) {
        } else {
            break;
        }
        {
            int _e54 = i_2_;
            planes[_e54] = vec4(0.0);
        }
    }
    int k_end3_ = int(start.y);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e76 = k;
            k = (_e76 + 1);
        }
        loop_init_2 = false;
        int _e65 = k;
        if ((_e65 < k_end3_)) {
        } else {
            break;
        }
        {
            int _e67 = k;
            int _e72 = k;
            vec4 _e74 = b_eyes[i].planes[_e72];
            planes[_e67] = _e74;
        }
    }
    used = start.y;
    uint _e119 = bit(start.x);
    on_way[(start.x >> 5u)] = _e119;
    uint _e129 = bit(start.x);
    b_rows[((row + 1u) + (start.x >> 5u))] = _e129;
    uint _e223 = b_ranges[start.x].x;
    stack[0] = Frame(start.x, _e223, 0u, start.y);
    while(true) {
        int _e333 = top;
        bool _e336 = full;
        if (((_e333 > 0) && !(_e336))) {
        } else {
            break;
        }
        {
            int _e339 = top;
            Frame f = stack[(_e339 - 1)];
            uint _e349 = b_ranges[f.room].y;
            if ((f.link >= _e349)) {
                uint _e359 = on_way[(f.room >> 5u)];
                uint _e361 = bit(f.room);
                on_way[(f.room >> 5u)] = (_e359 & ~(_e361));
                used = f.first;
                int _e365 = top;
                top = (_e365 - 1);
                continue;
            }
            int _e368 = top;
            stack[(_e368 - 1)] = Frame(f.room, (f.link + 1u), f.first, f.planes);
            uvec4 link = b_links[f.link];
            uint next = link.y;
            uint _e387 = on_way[(next >> 5u)];
            uint _e388 = bit(next);
            if (((_e387 & _e388) != 0u)) {
                continue;
            }
            n = int(link.w);
            int k_end8_ = n;
            k_1 = 0;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e411 = k_1;
                    k_1 = (_e411 + 1);
                }
                loop_init_3 = false;
                int _e398 = k_1;
                if ((_e398 < k_end8_)) {
                } else {
                    break;
                }
                {
                    int _e400 = k_1;
                    int _e404 = k_1;
                    vec4 _e408 = b_corners[(link.z + uint(_e404))];
                    shape[_e400] = _e408.xyz;
                }
            }
            int p_end9_ = int(f.planes);
            p = 0;
            bool loop_init_4 = true;
            while(true) {
                if (!loop_init_4) {
                    int _e502 = p;
                    p = (_e502 + 1);
                }
                loop_init_4 = false;
                int _e417 = p;
                if ((_e417 < p_end9_)) {
                } else {
                    break;
                }
                {
                    int _e419 = n;
                    if ((_e419 < 3)) {
                        break;
                    }
                    int _e423 = p;
                    vec4 plane = planes[(f.first + uint(_e423))];
                    m = 0;
                    int k_end10_ = n;
                    k_2 = 0;
                    bool loop_init_5 = true;
                    while(true) {
                        if (!loop_init_5) {
                            int _e481 = k_2;
                            k_2 = (_e481 + 1);
                        }
                        loop_init_5 = false;
                        int _e433 = k_2;
                        if ((_e433 < k_end10_)) {
                        } else {
                            break;
                        }
                        {
                            int _e435 = m;
                            if ((_e435 >= 22)) {
                                break;
                            }
                            int _e438 = k_2;
                            vec3 a = shape[_e438];
                            int _e441 = k_2;
                            int _e443 = (_e441 + 1);
                            int _e444 = n;
                            vec3 b = shape[(_e443 - _e444 * (_e443 / _e444))];
                            float da = ((dot(plane.xyz, a) + plane.w) + tolerance);
                            float db = ((dot(plane.xyz, b) + plane.w) + tolerance);
                            if ((da >= 0.0)) {
                                int _e460 = m;
                                cut[_e460] = a;
                                int _e462 = m;
                                m = (_e462 + 1);
                            }
                            if (((da >= 0.0) != (db >= 0.0))) {
                                int _e470 = m;
                                cut[_e470] = (a + ((b - a) * (da / (da - db))));
                                int _e477 = m;
                                m = (_e477 + 1);
                            }
                        }
                    }
                    int _e483 = m;
                    if ((_e483 >= 22)) {
                        full = true;
                        break;
                    }
                    int _e487 = m;
                    n = _e487;
                    int k_end11_ = n;
                    k_3 = 0;
                    bool loop_init_6 = true;
                    while(true) {
                        if (!loop_init_6) {
                            int _e499 = k_3;
                            k_3 = (_e499 + 1);
                        }
                        loop_init_6 = false;
                        int _e491 = k_3;
                        if ((_e491 < k_end11_)) {
                        } else {
                            break;
                        }
                        {
                            int _e493 = k_3;
                            int _e495 = k_3;
                            vec3 _e497 = cut[_e495];
                            shape[_e493] = _e497;
                        }
                    }
                }
            }
            bool _e504 = full;
            if (_e504) {
                break;
            }
            int _e505 = n;
            if ((_e505 < 3)) {
                continue;
            }
            uint _e508 = visits;
            visits = (_e508 + 1u);
            uint _e511 = visits;
            int _e515 = top;
            uint _e519 = used;
            int _e521 = n;
            if ((((_e511 > params.info.z) || (_e515 >= 16)) || (((int(_e519) + _e521) + 1) > 160))) {
                full = true;
                break;
            }
            uint _e543 = b_rows[((row + 1u) + (next >> 5u))];
            uint _e544 = bit(next);
            b_rows[((row + 1u) + (next >> 5u))] = (_e543 | _e544);
            middle = vec3(0.0);
            size = 1.0;
            int k_end12_ = n;
            k_4 = 0;
            bool loop_init_7 = true;
            while(true) {
                if (!loop_init_7) {
                    int _e585 = k_4;
                    k_4 = (_e585 + 1);
                }
                loop_init_7 = false;
                int _e554 = k_4;
                if ((_e554 < k_end12_)) {
                } else {
                    break;
                }
                {
                    vec3 _e556 = middle;
                    int _e557 = k_4;
                    vec3 _e559 = shape[_e557];
                    int _e560 = n;
)"
R"(                    middle = (_e556 + (_e559 / vec3(float(_e560))));
                    float _e565 = size;
                    int _e566 = k_4;
                    float _e569 = shape[_e566].x;
                    int _e571 = k_4;
                    float _e574 = shape[_e571].y;
                    int _e576 = k_4;
                    float _e579 = shape[_e576].z;
                    size = max(_e565, max(abs(_e569), max(abs(_e574), abs(_e579))));
                }
            }
            vec3 _e588 = shape[1];
            vec3 _e590 = shape[0];
            vec3 _e593 = shape[2];
            vec3 _e595 = shape[0];
            vec3 normal = cross((_e588 - _e590), (_e593 - _e595));
            float l = length(normal);
            away = 0.0;
            if ((l > 0.0)) {
                vec3 _e604 = shape[0];
                away = (abs(dot(normal, (eye - _e604))) / l);
            }
            uint first = used;
            count = f.planes;
            float _e612 = size;
            float _e615 = size;
            float _e618 = away;
            float _e619 = size;
            if (((l <= ((1e-6 * _e612) * _e615)) || (_e618 <= (0.0001 * _e619)))) {
                int k_end13_ = int(f.planes);
                k_5 = 0;
                bool loop_init_8 = true;
                while(true) {
                    if (!loop_init_8) {
                        int _e641 = k_5;
                        k_5 = (_e641 + 1);
                    }
                    loop_init_8 = false;
                    int _e628 = k_5;
                    if ((_e628 < k_end13_)) {
                    } else {
                        break;
                    }
                    {
                        int _e630 = k_5;
                        int _e635 = k_5;
                        vec4 _e639 = planes[(f.first + uint(_e635))];
                        planes[(first + uint(_e630))] = _e639;
                    }
                }
            } else {
                int k_end14_ = n;
                k_6 = 0;
                bool loop_init_9 = true;
                while(true) {
                    if (!loop_init_9) {
                        int _e689 = k_6;
                        k_6 = (_e689 + 1);
                    }
                    loop_init_9 = false;
                    int _e646 = k_6;
                    if ((_e646 < k_end14_)) {
                    } else {
                        break;
                    }
                    {
                        int _e648 = k_6;
                        vec3 _e650 = shape[_e648];
                        int _e652 = k_6;
                        int _e654 = (_e652 + 1);
                        int _e655 = n;
                        vec3 _e658 = shape[(_e654 - _e655 * (_e654 / _e655))];
                        side = cross((_e650 - eye), (_e658 - eye));
                        vec3 _e662 = side;
                        d = -(dot(_e662, eye));
                        vec3 _e666 = side;
                        vec3 _e667 = middle;
                        float _e669 = d;
                        if (((dot(_e666, _e667) + _e669) < 0.0)) {
                            vec3 _e673 = side;
                            side = -(_e673);
                            float _e675 = d;
                            d = -(_e675);
                        }
                        int _e677 = k_6;
                        vec3 _e681 = side;
                        float _e682 = d;
                        vec3 _e683 = side;
                        planes[(first + uint(_e677))] = vec4(_e681, (_e682 + (tolerance * length(_e683))));
                    }
                }
                back = normal;
                vec3 _e693 = shape[0];
                d_1 = -(dot(normal, _e693));
                vec3 _e697 = back;
                float _e699 = d_1;
                if (((dot(_e697, eye) + _e699) > 0.0)) {
                    vec3 _e703 = back;
                    back = -(_e703);
                    float _e705 = d_1;
                    d_1 = -(_e705);
                }
                int _e707 = n;
                vec3 _e711 = back;
                float _e712 = d_1;
                planes[(first + uint(_e707))] = vec4(_e711, (_e712 + (tolerance * l)));
                int _e716 = n;
                count = (uint(_e716) + 1u);
            }
            uint _e720 = count;
            used = (first + _e720);
            uint _e728 = on_way[(next >> 5u)];
            uint _e729 = bit(next);
            on_way[(next >> 5u)] = (_e728 | _e729);
            int _e731 = top;
            uint _e736 = b_ranges[next].x;
            uint _e737 = count;
            stack[_e731] = Frame(next, _e736, first, _e737);
            int _e739 = top;
            top = (_e739 + 1);
        }
    }
    bool _e742 = full;
    if (_e742) {
        b_rows[row] = 1u;
        return;
    } else {
        return;
    }
}

)"))};

inline Kernel seen() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8}), 5};
}

} // namespace nemi::compute::portals
