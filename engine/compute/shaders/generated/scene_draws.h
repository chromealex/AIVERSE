// Made by tools/fledge/shaders.py from scene_draws.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::scene_draws {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Args {
    uint indices;
    uint instances;
    uint first_index;
    int base;
    uint first_instance;
};

)"),
NEMI_MSL_SOURCE(R"(struct Record {
    float4x4 world;
    float4 low;
    float4 high;
    uint indices;
    uint instances;
    uint first_index;
    int base;
    uint first_instance;
    uint enabled;
    uint lod_first;
    uint lod_count;
    uint other_indices;
    uint other_instances;
    uint other_first_index;
    int other_base;
    uint other_first_instance;
    float most_pixels;
    float error;
    uint lod;
    float fade;
    uint part;
    float scale;
    float shadow_pixels;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    float4x4 view_projection;
    uint4 count;
    uint4 view;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 corner(float3 low, float3 high, int k) {
    return float4(select(low.x, high.x, (k % 2) != 0), select(low.y, high.y, ((k / 2) % 2) != 0), select(low.z, high.z, (k / 4) != 0), 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool number(float x) {
    return (as_type<uint>(x) & 2147483647u) <= 2139095039u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool numbers(float4 q) {
    return ((number(q.x) && number(q.y)) && number(q.z)) && number(q.w);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool outside(float4x4 clip, float3 low, float3 high, bool from_zero) {
    uint mask = uint(63);
    for (int k = 0, k_end1 = 8; k < k_end1; k++) {
        float4 q = clip * corner(low, high, k);
        if (!numbers(q)) {
            return false;
        }
        uint out = select(uint(0), uint(1), q.x < (-q.w)) | select(uint(0), uint(2), q.x > q.w);
        out = out | (select(uint(0), uint(4), q.y < (-q.w)) | select(uint(0), uint(8), q.y > q.w));
        out = out | (select(uint(0), uint(16), q.z < select(-q.w, 0.0f, from_zero)) | select(uint(0), uint(32), q.z > q.w));
        mask = mask & out;
    }
    return mask != 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float error_pixels(float4x4 clip, float3 low, float3 high, float error, uint2 view, bool from_zero, float unsure) {
    float near = float(1e30f);
    float2 most = float2(0.0f);
    for (int k = 0, k_end2 = 8; k < k_end2; k++) {
        float4 q = clip * corner(low, high, k);
        if (((!numbers(q)) || (q.w <= 0.0f)) || (q.z < select(-q.w, 0.0f, from_zero))) {
            return unsure;
        }
        near = min(near, q.w);
        most = max(most, abs(q.xy));
    }
    float nx = length(float3(clip[0].x, clip[1].x, clip[2].x));
    float ny = length(float3(clip[0].y, clip[1].y, clip[2].y));
    float nw = length(float3(clip[0].w, clip[1].w, clip[2].w));
    float delta = nw * error;
    if (!(near > delta)) {
        return unsure;
    }
    float wide = float(view.x) * error * (nx * near + most.x * nw);
    float tall = float(view.y) * error * (ny * near + most.y * nw);
    float pixels = 0.5f * max(wide, tall) / (near * (near - delta));
    if (!number(pixels)) {
        return unsure;
    }
    return pixels;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_buf0(device uint* to, uint at, Args a) {
    to[at] = a.indices;
    to[at + 1u] = a.instances;
    to[at + 2u] = a.first_index;
    to[at + 3u] = as_type<uint>(a.base);
    to[at + 4u] = a.first_instance;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void store_buf1(device uint* to, uint at, Args a) {
    to[at] = a.indices;
    to[at + 1u] = a.instances;
    to[at + 2u] = a.first_index;
    to[at + 3u] = as_type<uint>(a.base);
    to[at + 4u] = a.first_instance;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float level_pixels_buf2(device atomic_uint* visible, uint i) {
    return as_type<float>(atomic_load_explicit(&visible[int((i * 3u) + 3u)], memory_order_relaxed));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Record* records [[buffer(0)]], device uint* commands [[buffer(1)]], device uint* dense [[buffer(2)]], device atomic_uint* visible [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.count.x) {
        return;
    }
    Record r = records[i];
    Args args = Args{r.indices, r.instances, r.first_index, r.base, r.first_instance};
    if ((r.enabled == 0u) || (args.indices == 0u)) {
        args.instances = 0u;
        store_buf1(commands, i * 5u, args);
        return;
    }
    bool from_zero = params.view.z != 0u;
    float4x4 clip = params.view_projection * r.world;
    bool out = outside(clip, r.low.xyz, r.high.xyz, from_zero);
    if (r.lod != 0u) {
        float pixels = 3e38f;
        if ((((params.view.x != 0u) && (params.view.y != 0u)) && (r.most_pixels > 0.0f)) && (!out)) {
            float error = error_pixels(clip, r.low.xyz, r.high.xyz, r.error, params.view.xy, from_zero, 3e38f);
            if ((((error < 3e38f) && number(r.scale)) && (r.scale > 0.0f)) && number(r.shadow_pixels)) {
                pixels = min(max(error * r.scale, r.shadow_pixels), 3e38f);
            }
        }
        Args other = Args{r.other_indices, r.other_instances, r.other_first_index, r.other_base, r.other_first_instance};
        float most = r.most_pixels;
        float above = 3e38f;
        float below = 0.0f;
        if (r.lod_count != 0u) {
            uint from = uint(0);
            uint to = r.lod_count - 1u;
            while (from < to) {
                uint middle = from + (to - from) / 2u;
                uint at = r.lod_first + middle;
                if (pixels < (level_pixels_buf2(visible, at) + level_pixels_buf2(visible, at + 1u)) * 0.5f) {
                    from = middle + 1u;
                } else {
                    to = middle;
                }
            }
            uint at = r.lod_first + from;
            most = level_pixels_buf2(visible, at);
            other = args;
            other.first_index = atomic_load_explicit(&visible[int((at * 3u) + 1u)], memory_order_relaxed);
            other.indices = atomic_load_explicit(&visible[int((at * 3u) + 2u)], memory_order_relaxed);
            if (from != 0u) {
                args.first_index = atomic_load_explicit(&visible[int((at * 3u) - 2u)], memory_order_relaxed);
                args.indices = atomic_load_explicit(&visible[int((at * 3u) - 1u)], memory_order_relaxed);
                above = (level_pixels_buf2(visible, at - 1u) + most) * 0.5f;
            }
            if ((from + 1u) < r.lod_count) {
                below = (level_pixels_buf2(visible, at + 1u) + most) * 0.5f;
            }
        }
        if (r.part != 0u) {
            float width = clamp(r.fade, 0.0f, 0.49f);
            float upper = min(above, most * (1.0f + width));
            float lower = max(below, most * (1.0f - width));
            float done = select(0.0f, 1.0f, pixels < most);
            if (((pixels < 3e38f) && number(upper)) && (upper > lower)) {
                done = clamp((upper - pixels) / (upper - lower), 0.0f, 1.0f);
            }
            uint places = uint(clamp(ceil(done * 16.0f - 0.5f), 0.0f, 16.0f));
            bool far = r.part == 2u;
            if (far) {
                args = other;
            }
            if ((far && (places == 0u)) || ((!far) && (places == 16u))) {
                args.instances = 0u;
            }
            args.first_instance = (r.first_instance + select(uint(1), uint(18), far)) + places;
        } else if (pixels < most) {
            args = other;
        }
    }
    if (out) {
        args.instances = 0u;
    }
    store_buf1(commands, i * 5u, args);
    if ((params.count.y != 0u) && (args.instances != 0u)) {
        uint at = (atomic_fetch_add_explicit(&visible[0], uint(1), memory_order_relaxed) + uint(1)) - 1u;
        store_buf0(dense, at * 6u, args);
        dense[(at * 6u) + 5u] = i;
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct Kept {
    float4x4 world;
    float4 low;
    float4 high;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Kept* records [[buffer(0)]], device uint* flags [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.count.x) {
        return;
    }
    Kept r = records[id.x];
    flags[id.x] = uint((r.info.x != 0u) && (!outside(params.view_projection * r.world, r.low.xyz, r.high.xyz, params.view.z != 0u)));
}

)"),
NEMI_MSL_SOURCE(R"(struct Runs {
    uint commands;
    uint slots;
    uint first;
    uint rows;
    uint source;
    uint width;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool same(Args a, Args b) {
    return ((a.first_index == b.first_index) && (a.indices == b.indices)) && (a.base == b.base);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Args args_at_buf1(device uint* from, uint i) {
    return Args{from[i * 5u], from[(i * 5u) + 1u], from[(i * 5u) + 2u], as_type<int>(from[(i * 5u) + 3u]), from[(i * 5u) + 4u]};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], uint3 local [[thread_position_in_threadgroup]], device uint* out [[buffer(0)]], const device uint* source [[buffer(1)]], constant Runs& params [[buffer(8)]]) {
    threadgroup Args all_[256];
    threadgroup uint order[257];
    threadgroup uint counts[64];
    uint t = local.x;
    uint lane = t * params.width;
    uint block = (id.x - t) * params.width;
    uint live = uint(0);
    for (uint k = lane, k_end1 = (lane + params.width); k < k_end1; k++) {
        Args a = Args{uint(0), uint(0), uint(0), 0, uint(0)};
        if ((block + k) < params.slots) {
            uint slot = uint(as_type<float>(source[(params.source + ((block + k) * 36u)) + 32u]));
            if (slot < params.commands) {
                a = args_at_buf1(out, slot);
            }
        }
        all_[k] = a;
        live = live + uint(a.instances != 0u);
    }
    counts[t] = live;
    threadgroup_barrier(mem_flags::mem_threadgroup);
    uint place = uint(0);
    for (uint j = uint(0), j_end2 = t; j < j_end2; j++) {
        place = place + counts[j];
    }
    if (t == 63u) {
        order[256] = place + live;
    }
    for (uint k = lane, k_end3 = (lane + params.width); k < k_end3; k++) {
        Args a = all_[k];
        if (a.instances != 0u) {
            order[place] = k;
            uint from = params.source + ((block + k) * 36u);
            uint to = params.rows + ((block + place) * 36u);
            for (uint j = uint(0), j_end4 = uint(32); j < j_end4; j++) {
                out[to + j] = source[from + j];
            }
            uint mask = a.first_instance & 63u;
            bool near = mask < 18u;
            out[to + 32u] = as_type<uint>((float(mask) - select(18.0f, 1.0f, near)) / 16.0f);
            out[to + 33u] = as_type<uint>(select(0.0f, 1.0f, near));
            out[to + 34u] = source[from + 34u];
            out[to + 35u] = source[from + 35u];
            place = place + 1u;
        }
    }
    threadgroup_barrier(mem_flags::mem_threadgroup);
    uint total = order[256];
    for (uint n = lane, n_end5 = (lane + params.width); n < n_end5; n++) {
        if ((block + n) < params.slots) {
            Args run = Args{uint(0), uint(0), uint(0), 0, uint(0)};
            if (n < total) {
                Args a = all_[order[n]];
                if ((n == 0u) || (!same(a, all_[order[max(n, 1u) - 1u]]))) {
                    run = a;
                    run.first_instance = block + n;
                    uint end = n + 1u;
                    while ((end < total) && same(a, all_[order[min(end, 255u)]])) {
                        end = end + 1u;
                    }
                    run.instances = end - n;
                }
            }
            store_buf0(out, ((params.first + block) + n) * 5u, run);
        }
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Args {
    uint indices;
    uint instances;
    uint first_index;
    int base;
    uint first_instance;
};
struct Record {
    mat4x4 world;
    vec4 low;
    vec4 high;
    uint indices;
    uint instances;
    uint first_index;
    int base;
    uint first_instance;
    uint enabled;
    uint lod_first;
    uint lod_count;
    uint other_indices;
    uint other_instances;
    uint other_first_index;
    int other_base;
    uint other_first_instance;
    float most_pixels;
    float error;
    uint lod;
    float fade;
    uint part;
    float scale;
    float shadow_pixels;
};
struct Params {
    mat4x4 view_projection;
    uvec4 count;
    uvec4 view;
};
layout(std430, binding = 0) readonly buffer Block0 { Record b_records[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_commands[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_dense[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_visible[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(vec4 corner(vec3 low, vec3 high, int k_2) {
    int _e13 = (k_2 / 2);
    return vec4((((k_2 - 2 * (k_2 / 2)) != 0) ? high.x : low.x), (((_e13 - 2 * (_e13 / 2)) != 0) ? high.y : low.y), (((k_2 / 4) != 0) ? high.z : low.z), 1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool number(float x) {
    return ((floatBitsToUint(x) & 2147483647u) <= 2139095039u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool numbers(vec4 q) {
    bool local_7 = false;
    bool local_8 = false;
    bool local_9 = false;
    bool _e2 = number(q.x);
    if (_e2) {
        bool _e6 = number(q.y);
        local_7 = _e6;
    } else {
        local_7 = false;
    }
    bool _e8 = local_7;
    if (_e8) {
        bool _e12 = number(q.z);
        local_8 = _e12;
    } else {
        local_8 = false;
    }
    bool _e14 = local_8;
    if (_e14) {
        bool _e18 = number(q.w);
        local_9 = _e18;
    } else {
        local_9 = false;
    }
    bool _e20 = local_9;
    return _e20;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool outside(mat4x4 clip, vec3 low_1, vec3 high_1, bool from_zero) {
    uint mask = 63u;
    int k_3 = 0;
    uint out_ = 0u;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e70 = k_3;
            k_3 = (_e70 + 1);
        }
        loop_init = false;
        int _e9 = k_3;
        if ((_e9 < 8)) {
        } else {
            break;
        }
        {
            int _e11 = k_3;
            vec4 _e12 = corner(low_1, high_1, _e11);
            vec4 q_1 = (clip * _e12);
            bool _e14 = numbers(q_1);
            if (!(_e14)) {
                return false;
            }
            out_ = (((q_1.x < -(q_1.w)) ? 1u : 0u) | ((q_1.x > q_1.w) ? 2u : 0u));
            uint _e32 = out_;
            out_ = (_e32 | (((q_1.y < -(q_1.w)) ? 4u : 0u) | ((q_1.y > q_1.w) ? 8u : 0u)));
            uint _e48 = out_;
            out_ = (_e48 | (((q_1.z < (from_zero ? 0.0 : -(q_1.w))) ? 16u : 0u) | ((q_1.z > q_1.w) ? 32u : 0u)));
            uint _e66 = mask;
            uint _e67 = out_;
            mask = (_e66 & _e67);
        }
    }
    uint _e72 = mask;
    return (_e72 != 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(float error_pixels(mat4x4 clip_1, vec3 low_2, vec3 high_2, float error, uvec2 view, bool from_zero_1, float unsure) {
    float near = 1e30;
    vec2 most_1 = vec2(0.0);
    int k_4 = 0;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e41 = k_4;
            k_4 = (_e41 + 1);
        }
        loop_init_1 = false;
        int _e15 = k_4;
        if ((_e15 < 8)) {
        } else {
            break;
        }
        {
            int _e17 = k_4;
            vec4 _e18 = corner(low_2, high_2, _e17);
            vec4 q_2 = (clip_1 * _e18);
            bool _e20 = numbers(q_2);
            if (((!(_e20) || (q_2.w <= 0.0)) || (q_2.z < (from_zero_1 ? 0.0 : -(q_2.w))))) {
                return unsure;
            }
            float _e33 = near;
            near = min(_e33, q_2.w);
            vec2 _e36 = most_1;
            most_1 = max(_e36, abs(q_2.xy));
        }
    }
    float nx = length(vec3(clip_1[0].x, clip_1[1].x, clip_1[2].x));
    float ny = length(vec3(clip_1[0].y, clip_1[1].y, clip_1[2].y));
    float nw = length(vec3(clip_1[0].w, clip_1[1].w, clip_1[2].w));
    float delta = (nw * error);
    float _e68 = near;
    if (!((_e68 > delta))) {
        return unsure;
    }
    float _e74 = near;
    float _e77 = most_1.x;
    float wide = ((float(view.x) * error) * ((nx * _e74) + (_e77 * nw)));
    float _e84 = near;
    float _e87 = most_1.y;
    float tall = ((float(view.y) * error) * ((ny * _e84) + (_e87 * nw)));
    float _e94 = near;
    float _e95 = near;
    float pixels_1 = ((0.5 * max(wide, tall)) / (_e94 * (_e95 - delta)));
    bool _e99 = number(pixels_1);
    if (!(_e99)) {
        return unsure;
    }
    return pixels_1;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_(uint at, Args a_3) {
    b_dense[at] = a_3.indices;
    b_dense[(at + 1u)] = a_3.instances;
    b_dense[(at + 2u)] = a_3.first_index;
    b_dense[(at + 3u)] = uint(a_3.base);
    b_dense[(at + 4u)] = a_3.first_instance;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf1_(uint at_1, Args a_4) {
    b_commands[at_1] = a_4.indices;
    b_commands[(at_1 + 1u)] = a_4.instances;
    b_commands[(at_1 + 2u)] = a_4.first_index;
    b_commands[(at_1 + 3u)] = uint(a_4.base);
    b_commands[(at_1 + 4u)] = a_4.first_instance;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(float level_pixels_buf2_(uint i) {
    uint _e8 = b_visible[int(((i * 3u) + 3u))];
    return uintBitsToFloat(_e8);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    Args args = Args(0u, 0u, 0u, 0, 0u);
    float pixels = 3e38;
    bool local = false;
    bool local_1 = false;
    Args other = Args(0u, 0u, 0u, 0, 0u);
    float most = 0.0;
    float above = 3e38;
    float below = 0.0;
    uint from = 0u;
    uint to = 0u;
    float done = 0.0;
    bool local_2 = false;
    Params params = b_params;
    uint i_2 = id.x;
    if ((i_2 >= params.count.x)) {
        return;
    }
    Record r = b_records[i_2];
    args = Args(r.indices, r.instances, r.first_index, r.base, r.first_instance);
    uint _e21 = args.indices;
    if (((r.enabled == 0u) || (_e21 == 0u))) {
        args.instances = 0u;
        Args _e29 = args;
        store_buf1_((i_2 * 5u), _e29);
        return;
    }
    bool from_zero_2 = (params.view.z != 0u);
    mat4x4 clip_2 = (params.view_projection * r.world);
    bool _e41 = outside(clip_2, r.low.xyz, r.high.xyz, from_zero_2);
    if ((r.lod != 0u)) {
        if (((((params.view.x != 0u) && (params.view.y != 0u)) && (r.most_pixels > 0.0)) && !(_e41))) {
            float _e70 = error_pixels(clip_2, r.low.xyz, r.high.xyz, r.error, params.view.xy, from_zero_2, 3e38);
            if ((_e70 < 3e38)) {
                bool _e76 = number(r.scale);
                local = _e76;
            } else {
                local = false;
            }
            bool _e78 = local;
            if ((_e78 && (r.scale > 0.0))) {
                bool _e86 = number(r.shadow_pixels);
                local_1 = _e86;
            } else {
                local_1 = false;
            }
            bool _e88 = local_1;
            if (_e88) {
                pixels = min(max((_e70 * r.scale), r.shadow_pixels), 3e38);
            }
        }
        other = Args(r.other_indices, r.other_instances, r.other_first_index, r.other_base, r.other_first_instance);
        most = r.most_pixels;
        if ((r.lod_count != 0u)) {
            to = (r.lod_count - 1u);
            while(true) {
                uint _e117 = from;
                uint _e118 = to;
                if ((_e117 < _e118)) {
                } else {
                    break;
                }
                {
                    uint _e120 = from;
                    uint _e121 = to;
                    uint _e122 = from;
                    uint middle = (_e120 + ((_e121 - _e122) / 2u));
                    uint at_3 = (r.lod_first + middle);
                    float _e129 = pixels;
                    float _e130 = level_pixels_buf2_(at_3);
                    float _e133 = level_pixels_buf2_((at_3 + 1u));
                    if ((_e129 < ((_e130 + _e133) * 0.5))) {
                        from = (middle + 1u);
                    } else {
                        to = middle;
                    }
                }
            }
            uint _e141 = from;
            uint at_4 = (r.lod_first + _e141);
            float _e143 = level_pixels_buf2_(at_4);
            most = _e143;
            Args _e144 = args;
            other = _e144;
            uint _e153 = b_visible[int(((at_4 * 3u) + 1u))];
            other.first_index = _e153;
            uint _e162 = b_visible[int(((at_4 * 3u) + 2u))];
            other.indices = _e162;
            uint _e163 = from;
            if ((_e163 != 0u)) {
                uint _e174 = b_visible[int(((at_4 * 3u) - 2u))];
                args.first_index = _e174;
                uint _e183 = b_visible[int(((at_4 * 3u) - 1u))];
                args.indices = _e183;
                float _e186 = level_pixels_buf2_((at_4 - 1u));
                float _e187 = most;
                above = ((_e186 + _e187) * 0.5);
            }
            uint _e191 = from;
            if (((_e191 + 1u) < r.lod_count)) {
                float _e198 = level_pixels_buf2_((at_4 + 1u));
                float _e199 = most;
                below = ((_e198 + _e199) * 0.5);
            }
        }
        if ((r.part != 0u)) {
            float width = clamp(r.fade, 0.0, 0.49);
            float _e210 = above;
            float _e211 = most;
            float upper = min(_e210, (_e211 * (1.0 + width)));
            float _e216 = below;
            float _e217 = most;
            float lower = max(_e216, (_e217 * (1.0 - width)));
            float _e222 = pixels;
            float _e223 = most;
            done = ((_e222 < _e223) ? 1.0 : 0.0);
            float _e229 = pixels;
            if ((_e229 < 3e38)) {
                bool _e234 = number(upper);
                local_2 = _e234;
            } else {
                local_2 = false;
            }
            bool _e236 = local_2;
            if ((_e236 && (upper > lower))) {
                float _e239 = pixels;
                done = clamp(((upper - _e239) / (upper - lower)), 0.0, 1.0);
            }
            float _e246 = done;
            uint places = uint(clamp(ceil(((_e246 * 16.0) - 0.5)), 0.0, 16.0));
            bool far = (r.part == 2u);
            if (far) {
                Args _e259 = other;
                args = _e259;
            }
            if (((far && (places == 0u)) || (!(far) && (places == 16u)))) {
                args.instances = 0u;
            }
            args.first_instance = ((r.first_instance + (far ? 18u : 1u)) + places);
        } else {
            float _e277 = pixels;
            float _e278 = most;
            if ((_e277 < _e278)) {
                Args _e280 = other;
                args = _e280;
            }
        }
    }
    if (_e41) {
        args.instances = 0u;
    }
    Args _e285 = args;
    store_buf1_((i_2 * 5u), _e285);
    uint _e291 = args.instances;
    if (((params.count.y != 0u) && (_e291 != 0u))) {
        uint _e298 = atomicAdd(b_visible[0], 1u);
        uint at_5 = ((_e298 + 1u) - 1u);
        Args _e305 = args;
        store_buf0_((at_5 * 6u), _e305);
        b_dense[((at_5 * 6u) + 5u)] = i_2;
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    mat4x4 view_projection;
    uvec4 count;
    uvec4 view;
};
struct Kept {
    mat4x4 world;
    vec4 low;
    vec4 high;
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { Kept b_records[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_flags[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    bool local_3 = false;
    Params params = b_params;
    if ((id_1.x >= params.count.x)) {
        return;
    }
    Kept r = b_records[id_1.x];
    if ((r.info.x != 0u)) {
        bool _e31 = outside((params.view_projection * r.world), r.low.xyz, r.high.xyz, (params.view.z != 0u));
        local_3 = !(_e31);
    } else {
        local_3 = false;
    }
    bool _e34 = local_3;
    b_flags[id_1.x] = uint(_e34);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Args {
    uint indices;
    uint instances;
    uint first_index;
    int base;
    uint first_instance;
};
struct Runs {
    uint commands;
    uint slots;
    uint first;
    uint rows;
    uint source;
    uint width;
};
shared Args runs_all[256];

)"),
NEMI_COMPUTE_GLSL(R"(shared uint runs_order[257];

)"),
NEMI_COMPUTE_GLSL(R"(shared uint runs_counts[64];

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 0) buffer Block0 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_source[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Runs b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool same(Args a_5, Args b) {
    return (((a_5.first_index == b.first_index) && (a_5.indices == b.indices)) && (a_5.base == b.base));
}

)"),
NEMI_COMPUTE_GLSL(R"(void store_buf0_res(uint at_2, Args a_6) {
    b_out[at_2] = a_6.indices;
    b_out[(at_2 + 1u)] = a_6.instances;
    b_out[(at_2 + 2u)] = a_6.first_index;
    b_out[(at_2 + 3u)] = uint(a_6.base);
    b_out[(at_2 + 4u)] = a_6.first_instance;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(Args args_at_buf1_(uint i_1) {
    uint _e5 = b_out[(i_1 * 5u)];
    uint _e12 = b_out[((i_1 * 5u) + 1u)];
    uint _e19 = b_out[((i_1 * 5u) + 2u)];
    uint _e26 = b_out[((i_1 * 5u) + 3u)];
    uint _e34 = b_out[((i_1 * 5u) + 4u)];
    return Args(_e5, _e12, _e19, int(_e26), _e34);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    uvec3 local_4 = gl_LocalInvocationID;
    uint live = 0u;
    uint k = 0u;
    Args a = Args(0u, 0u, 0u, 0, 0u);
    uint place = 0u;
    uint j = 0u;
    uint k_1 = 0u;
    Args a_1 = Args(0u, 0u, 0u, 0, 0u);
    uint j_1 = 0u;
    uint n = 0u;
    Args run = Args(0u, 0u, 0u, 0, 0u);
    Args a_2 = Args(0u, 0u, 0u, 0, 0u);
    bool local_5 = false;
    uint end = 0u;
    bool local_6 = false;
    Runs params = b_params;
    uint j_end4_ = local_4.x;
    uint lane = (j_end4_ * params.width);
    uint block = ((id_2.x - j_end4_) * params.width);
    uint k_end3_ = (lane + params.width);
    k = lane;
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            uint _e57 = k;
            k = (_e57 + 1u);
        }
        loop_init_2 = false;
        uint _e16 = k;
        if ((_e16 < k_end3_)) {
        } else {
            break;
        }
        {
            a = Args(0u, 0u, 0u, 0, 0u);
            uint _e25 = k;
            if (((block + _e25) < params.slots)) {
                uint _e31 = k;
                uint _e39 = b_source[((params.source + ((block + _e31) * 36u)) + 32u)];
                uint slot = uint(uintBitsToFloat(_e39));
                if ((slot < params.commands)) {
                    Args _e44 = args_at_buf1_(slot);
                    a = _e44;
                }
            }
            uint _e46 = k;
            Args _e48 = a;
            runs_all[_e46] = _e48;
            uint _e49 = live;
            uint _e51 = a.instances;
            live = (_e49 + uint((_e51 != 0u)));
        }
    }
    uint _e61 = live;
    runs_counts[j_end4_] = _e61;
    memoryBarrierShared();
    barrier();
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            uint _e75 = j;
            j = (_e75 + 1u);
        }
        loop_init_3 = false;
        uint _e66 = j;
        if ((_e66 < j_end4_)) {
        } else {
            break;
        }
        {
            uint _e68 = place;
            uint _e70 = j;
            uint _e72 = runs_counts[_e70];
            place = (_e68 + _e72);
        }
    }
    if ((j_end4_ == 63u)) {
        uint _e81 = place;
        uint _e82 = live;
        runs_order[256] = (_e81 + _e82);
    }
    uint k_end5_ = (lane + params.width);
    k_1 = lane;
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            uint _e179 = k_1;
            k_1 = (_e179 + 1u);
        }
        loop_init_4 = false;
        uint _e87 = k_1;
        if ((_e87 < k_end5_)) {
        } else {
            break;
        }
        {
            uint _e90 = k_1;
            Args _e92 = runs_all[_e90];
            a_1 = _e92;
            uint _e95 = a_1.instances;
            if ((_e95 != 0u)) {
                uint _e99 = place;
                uint _e101 = k_1;
                runs_order[_e99] = _e101;
                uint _e103 = k_1;
                uint from_1 = (params.source + ((block + _e103) * 36u));
                uint _e109 = place;
                uint to_1 = (params.rows + ((block + _e109) * 36u));
                j_1 = 0u;
                bool loop_init_5 = true;
                while(true) {
                    if (!loop_init_5) {
                        uint _e129 = j_1;
                        j_1 = (_e129 + 1u);
                    }
                    loop_init_5 = false;
                    uint _e117 = j_1;
                    if ((_e117 < 32u)) {
                    } else {
                        break;
                    }
                    {
                        uint _e120 = j_1;
                        uint _e124 = j_1;
                        uint _e127 = b_source[(from_1 + _e124)];
                        b_out[(to_1 + _e120)] = _e127;
                    }
                }
                uint _e132 = a_1.first_instance;
                uint mask_1 = (_e132 & 63u);
                bool near_1 = (mask_1 < 18u);
                b_out[(to_1 + 32u)] = floatBitsToUint(((float(mask_1) - (near_1 ? 1.0 : 18.0)) / 16.0));
                b_out[(to_1 + 33u)] = floatBitsToUint((near_1 ? 1.0 : 0.0));
                uint _e165 = b_source[(from_1 + 34u)];
                b_out[(to_1 + 34u)] = _e165;
                uint _e174 = b_source[(from_1 + 35u)];
                b_out[(to_1 + 35u)] = _e174;
                uint _e175 = place;
                place = (_e175 + 1u);
            }
        }
    }
    memoryBarrierShared();
    barrier();
    uint total = runs_order[256];
    uint n_end7_ = (lane + params.width);
    n = lane;
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            uint _e272 = n;
            n = (_e272 + 1u);
        }
        loop_init_6 = false;
        uint _e187 = n;
        if ((_e187 < n_end7_)) {
        } else {
            break;
        }
        {
            uint _e189 = n;
            if (((block + _e189) < params.slots)) {
                run = Args(0u, 0u, 0u, 0, 0u);
                uint _e200 = n;
                if ((_e200 < total)) {
                    uint _e204 = n;
                    uint _e206 = runs_order[_e204];
                    Args _e208 = runs_all[_e206];
                    a_2 = _e208;
                    uint _e210 = n;
                    if (!((_e210 == 0u))) {
                        Args _e216 = a_2;
                        uint _e219 = n;
                        uint _e225 = runs_order[(max(_e219, 1u) - 1u)];
                        Args _e227 = runs_all[_e225];
                        bool _e228 = same(_e216, _e227);
                        local_5 = !(_e228);
                    } else {
                        local_5 = true;
                    }
                    bool _e231 = local_5;
                    if (_e231) {
                        Args _e232 = a_2;
                        run = _e232;
                        uint _e234 = n;
                        run.first_instance = (block + _e234);
                        uint _e236 = n;
                        end = (_e236 + 1u);
                        while(true) {
                            uint _e240 = end;
                            if ((_e240 < total)) {
                                Args _e244 = a_2;
                                uint _e247 = end;
                                uint _e251 = runs_order[min(_e247, 255u)];
                                Args _e253 = runs_all[_e251];
                                bool _e254 = same(_e244, _e253);
                                local_6 = _e254;
                            } else {
                                local_6 = false;
                            }
                            bool _e256 = local_6;
                            if (_e256) {
                            } else {
                                break;
                            }
                            {
                                uint _e257 = end;
                                end = (_e257 + 1u);
                            }
                        }
                        uint _e261 = end;
                        uint _e262 = n;
                        run.instances = (_e261 - _e262);
                    }
                }
                uint _e266 = n;
                Args _e270 = run;
                store_buf0_res((((params.first + block) + _e266) * 5u), _e270);
            }
        }
    }
    return;
}

)")};

inline Kernel choose() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14}), 4};
}

inline Kernel seen() {
    return {joined(kMetal, {0, 13, 3, 4, 5, 6, 7, 14}),
            joined(kGlsl, {0, 15, 16, 5, 6, 7, 8, 9, 17}), 2};
}

inline Kernel runs() {
    return {joined(kMetal, {0, 1, 15, 16, 9, 17, 18}),
            joined(kGlsl, {0, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27}), 2};
}

} // namespace nemi::compute::scene_draws
