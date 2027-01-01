// Made by tools/fledge/shaders.py from rt_deform.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::rt_deform {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 range;
    uint4 mode;
    uint4 targets;
    float4 clip;
    uint4 more;
};

)"),
NEMI_MSL_SOURCE(R"(struct Bones {
    float4 x;
    float4 y;
    float4 z;
};

)"),
NEMI_MSL_SOURCE(R"(struct Vertex {
    float3 place;
    float3 normal;
    float3 tangent;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float part(float4 v, uint i) {
    if (i == 0u) {
        return v.x;
    }
    if (i == 1u) {
        return v.y;
    }
    if (i == 2u) {
        return v.z;
    }
    return v.w;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int2 cell(int index, int wide) {
    return int2(index % wide, index / wide);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 weights_of(uint word) {
    return float4(float(word & 255u), float((word >> 8) & 255u), float((word >> 16) & 255u), float(word >> 24)) / 255.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint joint(uint word, uint i) {
    return (word >> (i * 8u)) & 255u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 clip_row(texture2d<float> clips, int column, float4 when) {
    return mix(clips.read(uint2(int2(column, int(when.x + 0.5f)))), clips.read(uint2(int2(column, int(when.y + 0.5f)))), when.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 unit(float3 v) {
    if (dot(v, v) > 1e-20f) {
        return normalize(v);
    }
    return v;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void put_buf0(device uint* out, uint at, float3 v) {
    out[at] = as_type<uint>(v.x);
    out[at + 1u] = as_type<uint>(v.y);
    out[at + 2u] = as_type<uint>(v.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void put_vertex_buf1(device uint* out, uint to, Vertex v, const device uint* source, uint from) {
    put_buf0(out, to, v.place);
    put_buf0(out, to + 3u, v.normal);
    put_buf0(out, to + 8u, v.tangent);
    out[to + 6u] = source[from + 6u];
    out[to + 7u] = source[from + 7u];
    for (uint i = uint(11), i_end1 = uint(15); i < i_end1; i++) {
        out[to + i] = source[from + i];
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 three_buf2(const device uint* words, uint at) {
    return float3(as_type<float>(words[at]), as_type<float>(words[at + 1u]), as_type<float>(words[at + 2u]));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Vertex vertex_at_buf3(const device uint* words, uint at) {
    return Vertex{three_buf2(words, at), three_buf2(words, at + 3u), three_buf2(words, at + 8u)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Bones bones_of_buf4(uint joints, uint weights, const device float4* rows, texture2d<float> clips, Params u) {
    Bones b = Bones{float4(0.0f), float4(0.0f), float4(0.0f)};
    float4 all_ = weights_of(weights);
    float4 share = all_ / max(dot(all_, float4(1.0f)), 1e-5f);
    for (uint q = uint(0), q_end2 = uint(4); q < q_end2; q++) {
        float w = part(share, q);
        if (w <= 0.0f) {
            continue;
        }
        uint slot = joint(joints, q);
        if ((u.mode.x & 1u) != 0u) {
            uint at = u.mode.y + (slot * 3u);
            b.x = b.x + rows[at] * w;
            b.y = b.y + rows[at + 1u] * w;
            b.z = b.z + rows[at + 2u] * w;
        } else {
            int at = int(part(rows[u.mode.y + slot / 4u], slot % 4u) + 0.5f) * 3;
            b.x = b.x + clip_row(clips, at, u.clip) * w;
            b.y = b.y + clip_row(clips, at + 1, u.clip) * w;
            b.z = b.z + clip_row(clips, at + 2, u.clip) * w;
        }
    }
    return b;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Vertex bent_buf5(uint vertex_, Vertex source, uint joints, uint weights, const device float4* rows, texture2d<float> clips, texture2d<float> targets, Params u) {
    Vertex v = source;
    if ((u.mode.x & 4u) != 0u) {
        int own = int(vertex_) - int(u.targets.x);
        int wide = max(int(u.targets.w), 1);
        for (uint j = uint(0), j_end3 = min(u.mode.z, uint(64)); j < j_end3; j++) {
            float weight = part(rows[u.more.x + j / 4u], j % 4u);
            int target = int(part(rows[(u.more.x + 16u) + j / 4u], j % 4u) + 0.5f);
            if (((target < 0) || (target >= int(u.targets.z))) || (weight == 0.0f)) {
                continue;
            }
            int at = int(u.mode.w) + (target * int(u.targets.y) + own) * 2;
            v.place = v.place + targets.read(uint2(cell(at, wide))).xyz * weight;
            v.normal = v.normal + targets.read(uint2(cell(at + 1, wide))).xyz * weight;
        }
    }
    if ((u.mode.x & 3u) != 0u) {
        Bones b = bones_of_buf4(joints, weights, rows, clips, u);
        float4 p = float4(v.place, 1.0f);
        v.place = float3(dot(b.x, p), dot(b.y, p), dot(b.z, p));
        v.normal = float3(dot(b.x.xyz, v.normal), dot(b.y.xyz, v.normal), dot(b.z.xyz, v.normal));
        v.tangent = float3(dot(b.x.xyz, v.tangent), dot(b.y.xyz, v.tangent), dot(b.z.xyz, v.tangent));
    }
    v.normal = unit(v.normal);
    v.tangent = unit(v.tangent);
    return v;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* out [[buffer(0)]], const device float4* rows [[buffer(1)]], const device uint* source [[buffer(2)]], texture2d<float> clips [[texture(0)]], texture2d<float> targets [[texture(1)]], constant Params& u [[buffer(8)]]) {
    if (id.x >= u.range.w) {
        return;
    }
    uint vertex_ = u.range.z + id.x;
    uint from = u.range.x + (vertex_ * 15u);
    Vertex v = bent_buf5(vertex_, vertex_at_buf3(source, from), source[from + 13u], source[from + 14u], rows, clips, targets, u);
    put_vertex_buf1(out, vertex_ * 15u, v, source, from);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool fits(float x) {
    return (as_type<uint>(x) & 2147483647u) <= 1279179808u;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* out [[buffer(0)]], const device float4* rows [[buffer(1)]], const device uint* source [[buffer(2)]], device atomic_uint* status [[buffer(3)]], texture2d<float> clips [[texture(0)]], texture2d<float> targets [[texture(1)]], constant Params& u [[buffer(8)]]) {
    if (id.x >= u.range.w) {
        return;
    }
    uint vertex_ = u.range.z + id.x;
    uint from = u.range.x + (vertex_ * 15u);
    uint to = vertex_ * 15u;
    uint joints = source[from + 13u];
    uint weights = source[from + 14u];
    bool right = true;
    if ((u.mode.x & 3u) != 0u) {
        for (uint q = uint(0), q_end4 = uint(4); q < q_end4; q++) {
            if ((joint(weights, q) != 0u) && (joint(joints, q) >= u.more.y)) {
                right = false;
            }
        }
    }
    if (right) {
        Vertex v = bent_buf5(vertex_, vertex_at_buf3(source, from), joints, weights, rows, clips, targets, u);
        if ((fits(v.place.x) && fits(v.place.y)) && fits(v.place.z)) {
            put_vertex_buf1(out, to, v, source, from);
            return;
        }
    }
    atomic_fetch_or_explicit(&status[0], uint(1), memory_order_relaxed);
    for (uint i = uint(0), i_end5 = uint(15); i < i_end5; i++) {
        out[to + i] = 0u;
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 range;
    uvec4 mode;
    uvec4 targets;
    vec4 clip;
    uvec4 more;
};
struct Bones {
    vec4 x;
    vec4 y;
    vec4 z;
};
struct Vertex {
    vec3 place;
    vec3 normal;
    vec3 tangent;
};
layout(std430, binding = 12) buffer Block0 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) readonly buffer Block1 { vec4 b_rows[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 14) readonly buffer Block2 { uint b_source[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_clips;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 5) uniform highp sampler2D t_targets;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Params b_u; };

)"),
NEMI_COMPUTE_GLSL(R"(float part(vec4 v, uint i_1) {
    if ((i_1 == 0u)) {
        return v.x;
    }
    if ((i_1 == 1u)) {
        return v.y;
    }
    if ((i_1 == 2u)) {
        return v.z;
    }
    return v.w;
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec2 cell(int index, int wide) {
    return ivec2((index - wide * (index / wide)), (index / wide));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint joint(uint word, uint i_2) {
    return ((word >> uint((i_2 * 8u))) & 255u);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 clip_row(highp sampler2D clips, int column, vec4 when) {
    vec4 _e9 = texelFetch(clips, ivec2(column, int((when.x + 0.5))), 0);
    vec4 _e16 = texelFetch(clips, ivec2(column, int((when.y + 0.5))), 0);
    return mix(_e9, _e16, when.z);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 unit(vec3 v_1) {
    if ((dot(v_1, v_1) > 1e-20)) {
        return normalize(v_1);
    }
    return v_1;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put_buf0_(uint at, vec3 v_2) {
    b_out[at] = floatBitsToUint(v_2.x);
    b_out[(at + 1u)] = floatBitsToUint(v_2.y);
    b_out[(at + 2u)] = floatBitsToUint(v_2.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put_vertex_buf1_(uint to, Vertex v_3, uint from) {
    uint i_3 = 11u;
    put_buf0_(to, v_3.place);
    put_buf0_((to + 3u), v_3.normal);
    put_buf0_((to + 8u), v_3.tangent);
    uint _e18 = b_source[(from + 6u)];
    b_out[(to + 6u)] = _e18;
    uint _e27 = b_source[(from + 7u)];
    b_out[(to + 7u)] = _e27;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e43 = i_3;
            i_3 = (_e43 + 1u);
        }
        loop_init = false;
        uint _e31 = i_3;
        if ((_e31 < 15u)) {
        } else {
            break;
        }
        {
            uint _e34 = i_3;
            uint _e38 = i_3;
            uint _e41 = b_source[(from + _e38)];
            b_out[(to + _e34)] = _e41;
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 three_buf2_(uint at_1) {
    uint _e3 = b_source[at_1];
    uint _e9 = b_source[(at_1 + 1u)];
    uint _e15 = b_source[(at_1 + 2u)];
    return vec3(uintBitsToFloat(_e3), uintBitsToFloat(_e9), uintBitsToFloat(_e15));
}

)"),
NEMI_COMPUTE_GLSL(R"(Vertex vertex_at_buf3_(uint at_2) {
    vec3 _e1 = three_buf2_(at_2);
    vec3 _e4 = three_buf2_((at_2 + 3u));
    vec3 _e7 = three_buf2_((at_2 + 8u));
    return Vertex(_e1, _e4, _e7);
}

)"),
NEMI_COMPUTE_GLSL(R"(Bones bones_of_buf4_(uint joints, uint weights, highp sampler2D clips_1, Params u) {
    Bones b = Bones(vec4(0.0), vec4(0.0), vec4(0.0));
    uint q_1 = 0u;
    vec4 all_ = (vec4(float((weights & 255u)), float(((weights >> 8u) & 255u)), float(((weights >> 16u) & 255u)), float((weights >> 24u))) / vec4(255.0));
    vec4 share = (all_ / vec4(max(dot(all_, vec4(1.0)), 1e-5)));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            uint _e131 = q_1;
            q_1 = (_e131 + 1u);
        }
        loop_init_1 = false;
        uint _e42 = q_1;
        if ((_e42 < 4u)) {
        } else {
            break;
        }
        {
            uint _e44 = q_1;
            float _e45 = part(share, _e44);
            if ((_e45 <= 0.0)) {
                continue;
            }
            uint _e48 = q_1;
            uint _e49 = joint(joints, _e48);
            if (((u.mode.x & 1u) != 0u)) {
                uint at_6 = (u.mode.y + (_e49 * 3u));
                vec4 _e63 = b.x;
                vec4 _e66 = b_rows[at_6];
                b.x = (_e63 + (_e66 * _e45));
                vec4 _e71 = b.y;
                vec4 _e76 = b_rows[(at_6 + 1u)];
                b.y = (_e71 + (_e76 * _e45));
                vec4 _e81 = b.z;
                vec4 _e86 = b_rows[(at_6 + 2u)];
                b.z = (_e81 + (_e86 * _e45));
            } else {
                vec4 _e96 = b_rows[(u.mode.y + (_e49 / 4u))];
                float _e99 = part(_e96, (_e49 - 4u * (_e49 / 4u)));
                int at_7 = (int((_e99 + 0.5)) * 3);
                vec4 _e107 = b.x;
                vec4 _e109 = clip_row(clips_1, at_7, u.clip);
                b.x = (_e107 + (_e109 * _e45));
                vec4 _e114 = b.y;
                vec4 _e118 = clip_row(clips_1, (at_7 + 1), u.clip);
                b.y = (_e114 + (_e118 * _e45));
                vec4 _e123 = b.z;
                vec4 _e127 = clip_row(clips_1, (at_7 + 2), u.clip);
                b.z = (_e123 + (_e127 * _e45));
            }
        }
    }
    Bones _e133 = b;
    return _e133;
}

)"),
NEMI_COMPUTE_GLSL(R"(Vertex bent_buf5_(uint vertex, Vertex source, uint joints_1, uint weights_1, highp sampler2D clips_2, highp sampler2D targets, Params u_1) {
    Vertex v_4 = Vertex(vec3(0.0), vec3(0.0), vec3(0.0));
    uint j = 0u;
    v_4 = source;
    if (((u_1.mode.x & 4u) != 0u)) {
        int own = (int(vertex) - int(u_1.targets.x));
        int wide_1 = max(int(u_1.targets.w), 1);
        uint j_end4_ = min(u_1.mode.z, 64u);
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                uint _e105 = j;
                j = (_e105 + 1u);
            }
            loop_init_2 = false;
            uint _e30 = j;
            if ((_e30 < j_end4_)) {
            } else {
                break;
            }
            {
                uint _e35 = j;
                vec4 _e40 = b_rows[(u_1.more.x + (_e35 / 4u))];
                uint _e41 = j;
                float _e44 = part(_e40, (_e41 - 4u * (_e41 / 4u)));
                uint _e50 = j;
                vec4 _e55 = b_rows[((u_1.more.x + 16u) + (_e50 / 4u))];
                uint _e56 = j;
                float _e59 = part(_e55, (_e56 - 4u * (_e56 / 4u)));
                int target = int((_e59 + 0.5));
                if ((((target < 0) || (target >= int(u_1.targets.z))) || (_e44 == 0.0))) {
                    continue;
                }
                int at_8 = (int(u_1.mode.w) + (((target * int(u_1.targets.y)) + own) * 2));
                vec3 _e86 = v_4.place;
                ivec2 _e87 = cell(at_8, wide_1);
                vec4 _e89 = texelFetch(targets, _e87, 0);
                v_4.place = (_e86 + (_e89.xyz * _e44));
                vec3 _e95 = v_4.normal;
                ivec2 _e98 = cell((at_8 + 1), wide_1);
                vec4 _e100 = texelFetch(targets, _e98, 0);
                v_4.normal = (_e95 + (_e100.xyz * _e44));
            }
        }
    }
    if (((u_1.mode.x & 3u) != 0u)) {
        Bones _e113 = bones_of_buf4_(joints_1, weights_1, clips_2, u_1);
        vec3 _e115 = v_4.place;
        vec4 p = vec4(_e115, 1.0);
        v_4.place = vec3(dot(_e113.x, p), dot(_e113.y, p), dot(_e113.z, p));
        vec3 _e130 = v_4.normal;
        vec3 _e135 = v_4.normal;
        vec3 _e140 = v_4.normal;
        v_4.normal = vec3(dot(_e113.x.xyz, _e130), dot(_e113.y.xyz, _e135), dot(_e113.z.xyz, _e140));
        vec3 _e147 = v_4.tangent;
        vec3 _e152 = v_4.tangent;
        vec3 _e157 = v_4.tangent;
        v_4.tangent = vec3(dot(_e113.x.xyz, _e147), dot(_e113.y.xyz, _e152), dot(_e113.z.xyz, _e157));
    }
    vec3 _e162 = v_4.normal;
    vec3 _e163 = unit(_e162);
    v_4.normal = _e163;
    vec3 _e166 = v_4.tangent;
    vec3 _e167 = unit(_e166);
    v_4.tangent = _e167;
    Vertex _e168 = v_4;
    return _e168;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    Params u_4 = b_u;
    if ((id.x >= u_4.range.w)) {
        return;
    }
    uint vertex_2 = (u_4.range.z + id.x);
    uint from_2 = (u_4.range.x + (vertex_2 * 15u));
    Vertex _e16 = vertex_at_buf3_(from_2);
    uint _e21 = b_source[(from_2 + 13u)];
    uint _e26 = b_source[(from_2 + 14u)];
    Vertex _e29 = bent_buf5_(vertex_2, _e16, _e21, _e26, t_clips, t_targets, u_4);
    put_vertex_buf1_((vertex_2 * 15u), _e29, from_2);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 15) buffer Block3 { uint b_status[]; };

)"),
NEMI_COMPUTE_GLSL(R"(bool fits(float x) {
    return ((floatBitsToUint(x) & 2147483647u) <= 1279179808u);
}

)"),
NEMI_COMPUTE_GLSL(R"(void put_buf0_res(uint at_3, vec3 v_5) {
    b_out[at_3] = floatBitsToUint(v_5.x);
    b_out[(at_3 + 1u)] = floatBitsToUint(v_5.y);
    b_out[(at_3 + 2u)] = floatBitsToUint(v_5.z);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put_vertex_buf1_res(uint to_1, Vertex v_6, uint from_1) {
    uint i_4 = 11u;
    put_buf0_res(to_1, v_6.place);
    put_buf0_res((to_1 + 3u), v_6.normal);
    put_buf0_res((to_1 + 8u), v_6.tangent);
    uint _e18 = b_source[(from_1 + 6u)];
    b_out[(to_1 + 6u)] = _e18;
    uint _e27 = b_source[(from_1 + 7u)];
    b_out[(to_1 + 7u)] = _e27;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e43 = i_4;
            i_4 = (_e43 + 1u);
        }
        loop_init = false;
        uint _e31 = i_4;
        if ((_e31 < 15u)) {
        } else {
            break;
        }
        {
            uint _e34 = i_4;
            uint _e38 = i_4;
            uint _e41 = b_source[(from_1 + _e38)];
            b_out[(to_1 + _e34)] = _e41;
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 three_buf2_res(uint at_4) {
    uint _e3 = b_source[at_4];
    uint _e9 = b_source[(at_4 + 1u)];
    uint _e15 = b_source[(at_4 + 2u)];
    return vec3(uintBitsToFloat(_e3), uintBitsToFloat(_e9), uintBitsToFloat(_e15));
}

)"),
NEMI_COMPUTE_GLSL(R"(Vertex vertex_at_buf3_res(uint at_5) {
    vec3 _e1 = three_buf2_res(at_5);
    vec3 _e4 = three_buf2_res((at_5 + 3u));
    vec3 _e7 = three_buf2_res((at_5 + 8u));
    return Vertex(_e1, _e4, _e7);
}

)"),
NEMI_COMPUTE_GLSL(R"(Bones bones_of_buf4_res(uint joints_2, uint weights_2, highp sampler2D clips_3, Params u_2) {
    Bones b_1 = Bones(vec4(0.0), vec4(0.0), vec4(0.0));
    uint q_2 = 0u;
    vec4 all_ = (vec4(float((weights_2 & 255u)), float(((weights_2 >> 8u) & 255u)), float(((weights_2 >> 16u) & 255u)), float((weights_2 >> 24u))) / vec4(255.0));
    vec4 share = (all_ / vec4(max(dot(all_, vec4(1.0)), 1e-5)));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            uint _e131 = q_2;
            q_2 = (_e131 + 1u);
        }
        loop_init_1 = false;
        uint _e42 = q_2;
        if ((_e42 < 4u)) {
        } else {
            break;
        }
        {
            uint _e44 = q_2;
            float _e45 = part(share, _e44);
            if ((_e45 <= 0.0)) {
                continue;
            }
            uint _e48 = q_2;
            uint _e49 = joint(joints_2, _e48);
            if (((u_2.mode.x & 1u) != 0u)) {
                uint at_6 = (u_2.mode.y + (_e49 * 3u));
                vec4 _e63 = b_1.x;
                vec4 _e66 = b_rows[at_6];
                b_1.x = (_e63 + (_e66 * _e45));
                vec4 _e71 = b_1.y;
                vec4 _e76 = b_rows[(at_6 + 1u)];
                b_1.y = (_e71 + (_e76 * _e45));
                vec4 _e81 = b_1.z;
                vec4 _e86 = b_rows[(at_6 + 2u)];
                b_1.z = (_e81 + (_e86 * _e45));
            } else {
                vec4 _e96 = b_rows[(u_2.mode.y + (_e49 / 4u))];
                float _e99 = part(_e96, (_e49 - 4u * (_e49 / 4u)));
                int at_7 = (int((_e99 + 0.5)) * 3);
                vec4 _e107 = b_1.x;
                vec4 _e109 = clip_row(clips_3, at_7, u_2.clip);
                b_1.x = (_e107 + (_e109 * _e45));
                vec4 _e114 = b_1.y;
                vec4 _e118 = clip_row(clips_3, (at_7 + 1), u_2.clip);
                b_1.y = (_e114 + (_e118 * _e45));
                vec4 _e123 = b_1.z;
                vec4 _e127 = clip_row(clips_3, (at_7 + 2), u_2.clip);
                b_1.z = (_e123 + (_e127 * _e45));
            }
        }
    }
    Bones _e133 = b_1;
    return _e133;
}

)"),
NEMI_COMPUTE_GLSL(R"(Vertex bent_buf5_res(uint vertex_1, Vertex source_1, uint joints_3, uint weights_3, highp sampler2D clips_4, highp sampler2D targets_1, Params u_3) {
    Vertex v_7 = Vertex(vec3(0.0), vec3(0.0), vec3(0.0));
    uint j_1 = 0u;
    v_7 = source_1;
    if (((u_3.mode.x & 4u) != 0u)) {
        int own = (int(vertex_1) - int(u_3.targets.x));
        int wide_1 = max(int(u_3.targets.w), 1);
        uint j_end8_ = min(u_3.mode.z, 64u);
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                uint _e105 = j_1;
                j_1 = (_e105 + 1u);
            }
            loop_init_2 = false;
            uint _e30 = j_1;
            if ((_e30 < j_end8_)) {
            } else {
                break;
            }
            {
                uint _e35 = j_1;
                vec4 _e40 = b_rows[(u_3.more.x + (_e35 / 4u))];
                uint _e41 = j_1;
                float _e44 = part(_e40, (_e41 - 4u * (_e41 / 4u)));
                uint _e50 = j_1;
                vec4 _e55 = b_rows[((u_3.more.x + 16u) + (_e50 / 4u))];
                uint _e56 = j_1;
                float _e59 = part(_e55, (_e56 - 4u * (_e56 / 4u)));
                int target = int((_e59 + 0.5));
                if ((((target < 0) || (target >= int(u_3.targets.z))) || (_e44 == 0.0))) {
                    continue;
                }
                int at_8 = (int(u_3.mode.w) + (((target * int(u_3.targets.y)) + own) * 2));
                vec3 _e86 = v_7.place;
                ivec2 _e87 = cell(at_8, wide_1);
                vec4 _e89 = texelFetch(targets_1, _e87, 0);
                v_7.place = (_e86 + (_e89.xyz * _e44));
                vec3 _e95 = v_7.normal;
                ivec2 _e98 = cell((at_8 + 1), wide_1);
                vec4 _e100 = texelFetch(targets_1, _e98, 0);
                v_7.normal = (_e95 + (_e100.xyz * _e44));
            }
        }
    }
    if (((u_3.mode.x & 3u) != 0u)) {
        Bones _e113 = bones_of_buf4_res(joints_3, weights_3, clips_4, u_3);
        vec3 _e115 = v_7.place;
        vec4 p = vec4(_e115, 1.0);
        v_7.place = vec3(dot(_e113.x, p), dot(_e113.y, p), dot(_e113.z, p));
        vec3 _e130 = v_7.normal;
        vec3 _e135 = v_7.normal;
        vec3 _e140 = v_7.normal;
        v_7.normal = vec3(dot(_e113.x.xyz, _e130), dot(_e113.y.xyz, _e135), dot(_e113.z.xyz, _e140));
        vec3 _e147 = v_7.tangent;
        vec3 _e152 = v_7.tangent;
        vec3 _e157 = v_7.tangent;
        v_7.tangent = vec3(dot(_e113.x.xyz, _e147), dot(_e113.y.xyz, _e152), dot(_e113.z.xyz, _e157));
    }
    vec3 _e162 = v_7.normal;
    vec3 _e163 = unit(_e162);
    v_7.normal = _e163;
    vec3 _e166 = v_7.tangent;
    vec3 _e167 = unit(_e166);
    v_7.tangent = _e167;
    Vertex _e168 = v_7;
    return _e168;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    bool right = true;
    uint q = 0u;
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    uint i = 0u;
    Params u_4 = b_u;
    if ((id_1.x >= u_4.range.w)) {
        return;
    }
    uint vertex_2 = (u_4.range.z + id_1.x);
    uint from_2 = (u_4.range.x + (vertex_2 * 15u));
    uint to_2 = (vertex_2 * 15u);
    uint joints_4 = b_source[(from_2 + 13u)];
    uint weights_4 = b_source[(from_2 + 14u)];
    if (((u_4.mode.x & 3u) != 0u)) {
        bool loop_init_3 = true;
        while(true) {
            if (!loop_init_3) {
                uint _e56 = q;
                q = (_e56 + 1u);
            }
            loop_init_3 = false;
            uint _e39 = q;
            if ((_e39 < 4u)) {
            } else {
                break;
            }
            {
                uint _e41 = q;
                uint _e42 = joint(weights_4, _e41);
                if ((_e42 != 0u)) {
                    uint _e47 = q;
                    uint _e48 = joint(joints_4, _e47);
                    local = (_e48 >= u_4.more.y);
                } else {
                    local = false;
                }
                bool _e53 = local;
                if (_e53) {
                    right = false;
                }
            }
        }
    }
    bool _e58 = right;
    if (_e58) {
        Vertex _e59 = vertex_at_buf3_res(from_2);
        Vertex _e62 = bent_buf5_res(vertex_2, _e59, joints_4, weights_4, t_clips, t_targets, u_4);
        bool _e65 = fits(_e62.place.x);
        if (_e65) {
            bool _e70 = fits(_e62.place.y);
            local_1 = _e70;
        } else {
            local_1 = false;
        }
        bool _e72 = local_1;
        if (_e72) {
            bool _e77 = fits(_e62.place.z);
            local_2 = _e77;
        } else {
            local_2 = false;
        }
        bool _e79 = local_2;
        if (_e79) {
            put_vertex_buf1_res(to_2, _e62, from_2);
            return;
        }
    }
    uint _e83 = atomicOr(b_status[0], 1u);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            uint _e95 = i;
            i = (_e95 + 1u);
        }
        loop_init_4 = false;
        uint _e87 = i;
        if ((_e87 < 15u)) {
        } else {
            break;
        }
        {
            uint _e90 = i;
            b_out[(to_2 + _e90)] = 0u;
        }
    }
    return;
}

)")};

inline Kernel bend() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18}), 3, 64, 1, 0, 2};
}

inline Kernel bendChecked() {
    return {joined(kMetal, {0, 1, 2, 3, 7, 4, 5, 6, 8, 9, 17, 10, 11, 12, 13, 14, 15, 18}),
            joined(kGlsl, {0, 1, 2, 3, 19, 4, 5, 6, 7, 8, 9, 10, 11, 20, 21, 22, 23, 24, 25, 26, 27}), 4, 64, 1, 0, 2};
}

} // namespace nemi::compute::rt_deform
