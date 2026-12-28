// Made by tools/fledge/shaders.py from scene_occlusion.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::scene_occlusion {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Cover {
    uint2 from;
    uint2 to;
    uint level_;
    float nearest;
    bool good;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Steps {
    uint first;
    uint next;
    uint fine;
    uint most;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    float4x4 view_projection;
    uint4 count;
    uint4 depth;
    S1_Steps steps;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool number(float x) {
    return (as_type<uint>(x) & 2147483647u) <= 2139095039u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Cover nowhere() {
    return S1_Cover{uint2(0u, 0u), uint2(0u, 0u), uint(0), 0.0f, false};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Cover cover(float4x4 clip, float3 low, float3 high, uint2 size_, uint levels, S1_Steps steps, bool from_zero) {
    for (int k = 0, k_end1 = 3; k < k_end1; k++) {
        if (((!number(low[k])) || (!number(high[k]))) || (!(low[k] <= high[k]))) {
            return nowhere();
        }
    }
    float2 from = float2(1.0f);
    float2 to = float2(0.0f);
    float nearest = 1.0f;
    for (int k = 0, k_end2 = 8; k < k_end2; k++) {
        float4 q = clip * float4(select(low.x, high.x, (k % 2) != 0), select(low.y, high.y, ((k / 2) % 2) != 0), select(low.z, high.z, (k / 4) != 0), 1.0f);
        if (((((!number(q.x)) || (!number(q.y))) || (!number(q.z))) || (!number(q.w))) || (q.w <= 1e-5f)) {
            return nowhere();
        }
        float3 p = float3(0.0f);
        if (from_zero) {
            if ((((q.z <= 0.0f) || (q.z >= q.w)) || (abs(q.x) > q.w)) || (abs(q.y) > q.w)) {
                return nowhere();
            }
            p = float3(q.xy / q.w * float2(0.5f, -0.5f) + float2(0.5f), q.z / q.w);
        } else {
            if (((abs(q.x) >= q.w) || (abs(q.y) >= q.w)) || (abs(q.z) >= q.w)) {
                return nowhere();
            }
            p = q.xyz / q.w * 0.5f + float3(0.5f);
        }
        from = min(from, p.xy);
        to = max(to, p.xy);
        nearest = min(nearest, p.z);
    }
    float2 pixels = float2(float(size_.x), float(size_.y));
    float2 down = floor(from * pixels);
    float2 up = ceil(to * pixels);
    uint x0 = uint(max(int(down.x) - 1, 0)) >> steps.first;
    uint y0 = uint(max(int(down.y) - 1, 0)) >> steps.first;
    uint x1 = uint(min(int(up.x) + 1, int(size_.x) - 1)) >> steps.first;
    uint y1 = uint(min(int(up.y) + 1, int(size_.y) - 1)) >> steps.first;
    uint l = uint(0);
    while (((l + 1u) < levels) && (((x1 - x0) > steps.fine) || ((y1 - y0) > steps.fine))) {
        x0 = x0 >> steps.next;
        y0 = y0 >> steps.next;
        x1 = x1 >> steps.next;
        y1 = y1 >> steps.next;
        l = l + 1u;
    }
    return S1_Cover{uint2(x0, y0), uint2(x1, y1), l, nearest, ((x1 - x0) <= steps.most) && ((y1 - y0) <= steps.most)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float far(uint i, int2 p, texture2d<float> a, texture2d<float> b, texture2d<float> c, texture2d<float> d, texture2d<float> e, texture2d<float> f, texture2d<float> g, texture2d<float> h) {
    if (i == 0u) {
        return a.read(uint2(p)).x;
    }
    if (i == 1u) {
        return b.read(uint2(p)).x;
    }
    if (i == 2u) {
        return c.read(uint2(p)).x;
    }
    if (i == 3u) {
        return d.read(uint2(p)).x;
    }
    if (i == 4u) {
        return e.read(uint2(p)).x;
    }
    if (i == 5u) {
        return f.read(uint2(p)).x;
    }
    if (i == 6u) {
        return g.read(uint2(p)).x;
    }
    return h.read(uint2(p)).x;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool hidden_buf0(const device float4* records, Params params, uint r, texture2d<float> a, texture2d<float> b, texture2d<float> c, texture2d<float> d, texture2d<float> e, texture2d<float> f, texture2d<float> g, texture2d<float> h) {
    float4x4 world = float4x4(records[r], records[r + 1u], records[r + 2u], records[r + 3u]);
    S1_Cover at = cover(params.view_projection * world, records[r + 4u].xyz, records[r + 5u].xyz, params.depth.xy, params.count.y, params.steps, params.depth.w != 0u);
    if (!at.good) {
        return false;
    }
    for (int y = int(at.from.y), y_end3 = (int(at.to.y) + 1); y < y_end3; y++) {
        for (int x = int(at.from.x), x_end4 = (int(at.to.x) + 1); x < x_end4; x++) {
            if (!(at.nearest > far(at.level_, int2(x, y), a, b, c, d, e, f, g, h) + 0.0001f)) {
                return false;
            }
        }
    }
    return true;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint2 split_one_buf1(const device float4* records, const device uint* original, device uint* early, device uint* late, Params params, uint i, texture2d<float> a, texture2d<float> b, texture2d<float> c, texture2d<float> d, texture2d<float> e, texture2d<float> f, texture2d<float> g, texture2d<float> h) {
    bool second = params.count.w != 0u;
    if (second && (late[(i * 5u) + 1u] == 0u)) {
        return uint2(0u, 0u);
    }
    uint instances = original[(i * 5u) + 1u];
    bool away = (instances != 0u) && hidden_buf0(records, params, i * params.count.z, a, b, c, d, e, f, g, h);
    if (second) {
        if (away) {
            late[(i * 5u) + 1u] = 0u;
        }
        return uint2(0u, uint((instances != 0u) && (!away)));
    }
    for (int k = 0, k_end5 = 5; k < k_end5; k++) {
        early[(i * 5u) + uint(k)] = original[(i * 5u) + uint(k)];
        late[(i * 5u) + uint(k)] = original[(i * 5u) + uint(k)];
    }
    if (away) {
        early[(i * 5u) + 1u] = 0u;
    } else {
        late[(i * 5u) + 1u] = 0u;
    }
    return uint2(uint((instances != 0u) && (!away)), uint(away));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* records [[buffer(0)]], const device uint* original [[buffer(1)]], device uint* early [[buffer(2)]], device uint* late [[buffer(3)]], constant Params& params [[buffer(8)]], texture2d<float> a [[texture(0)]], texture2d<float> b [[texture(1)]], texture2d<float> c [[texture(2)]], texture2d<float> d [[texture(3)]], texture2d<float> e [[texture(4)]], texture2d<float> f [[texture(5)]], texture2d<float> g [[texture(6)]], texture2d<float> h [[texture(7)]]) {
    if (id.x >= params.count.x) {
        return;
    }
    uint2 done = split_one_buf1(records, original, early, late, params, id.x, a, b, c, d, e, f, g, h);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void command_buf0(device uint* to, uint at, const device uint* original, uint i, uint instances) {
    to[at] = original[i * 5u];
    to[at + 1u] = instances;
    to[at + 2u] = original[(i * 5u) + 2u];
    to[at + 3u] = original[(i * 5u) + 3u];
    to[at + 4u] = 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void command_buf1(device uint* to, uint at, const device uint* original, uint i, uint instances) {
    to[at] = original[i * 5u];
    to[at + 1u] = instances;
    to[at + 2u] = original[(i * 5u) + 2u];
    to[at + 3u] = original[(i * 5u) + 3u];
    to[at + 4u] = 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool hidden_buf2(const device float4* records, Params params, uint r, texture2d<float> a, texture2d<float> b, texture2d<float> c, texture2d<float> d, texture2d<float> e, texture2d<float> f, texture2d<float> g, texture2d<float> h) {
    float4x4 world = float4x4(records[r], records[r + 1u], records[r + 2u], records[r + 3u]);
    S1_Cover at = cover(params.view_projection * world, records[r + 4u].xyz, records[r + 5u].xyz, params.depth.xy, params.count.y, params.steps, params.depth.w != 0u);
    if (!at.good) {
        return false;
    }
    for (int y = int(at.from.y), y_end3 = (int(at.to.y) + 1); y < y_end3; y++) {
        for (int x = int(at.from.x), x_end4 = (int(at.to.x) + 1); x < x_end4; x++) {
            if (!(at.nearest > far(at.level_, int2(x, y), a, b, c, d, e, f, g, h) + 0.0001f)) {
                return false;
            }
        }
    }
    return true;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint2 split_one_buf3(const device float4* records, const device uint* original, device uint* early, device uint* late, Params params, uint i, texture2d<float> a, texture2d<float> b, texture2d<float> c, texture2d<float> d, texture2d<float> e, texture2d<float> f, texture2d<float> g, texture2d<float> h) {
    bool second = params.count.w != 0u;
    if (second && (late[(i * 5u) + 1u] == 0u)) {
        return uint2(0u, 0u);
    }
    uint instances = original[(i * 5u) + 1u];
    bool away = (instances != 0u) && hidden_buf2(records, params, i * params.count.z, a, b, c, d, e, f, g, h);
    if (second) {
        if (away) {
            late[(i * 5u) + 1u] = 0u;
        }
        return uint2(0u, uint((instances != 0u) && (!away)));
    }
    for (int k = 0, k_end5 = 5; k < k_end5; k++) {
        early[(i * 5u) + uint(k)] = original[(i * 5u) + uint(k)];
        late[(i * 5u) + uint(k)] = original[(i * 5u) + uint(k)];
    }
    if (away) {
        early[(i * 5u) + 1u] = 0u;
    } else {
        late[(i * 5u) + 1u] = 0u;
    }
    return uint2(uint((instances != 0u) && (!away)), uint(away));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], uint3 local [[thread_position_in_threadgroup]], const device float4* records [[buffer(0)]], const device uint* original [[buffer(1)]], device uint* early [[buffer(2)]], device uint* late [[buffer(3)]], constant Params& params [[buffer(8)]], texture2d<float> a [[texture(0)]], texture2d<float> b [[texture(1)]], texture2d<float> c [[texture(2)]], texture2d<float> d [[texture(3)]], texture2d<float> e [[texture(4)]], texture2d<float> f [[texture(5)]], texture2d<float> g [[texture(6)]], texture2d<float> h [[texture(7)]]) {
    threadgroup uint seen[64];
    uint i = id.x;
    uint2 where = uint2(0u, 0u);
    if (i < params.count.x) {
        where = split_one_buf3(records, original, early, late, params, i, a, b, c, d, e, f, g, h);
    }
    seen[local.x] = where.x + (where.y << 16);
    threadgroup_barrier(mem_flags::mem_threadgroup);
    uint packed = params.depth.z;
    if (i >= packed) {
        return;
    }
    uint place = i % 32u;
    uint before = uint(0);
    for (int k = int(local.x - place), k_end6 = int(local.x); k < k_end6; k++) {
        before = before + seen[uint(k)];
    }
    uint block = ((((params.count.x * 20u) + 15u) / 16u * 16u) + (i / 32u * (32u + 32u * 144u))) / 4u;
    if (place == 31u) {
        uint all_ = before + seen[local.x];
        if (params.count.w == 0u) {
            command_buf1(early, block, original, i, all_ & 65535u);
        }
        command_buf0(late, block, original, i, all_ >> 16);
    }
    uint from = uint(65536 * 5) - ((packed - i) * 36u);
    if (where.x != 0u) {
        for (int k = 0, k_end7 = 36; k < k_end7; k++) {
            early[((block + 8u) + ((before & 65535u) * 36u)) + uint(k)] = early[from + uint(k)];
        }
    }
    if (where.y != 0u) {
        for (int k = 0, k_end8 = 36; k < k_end8; k++) {
            late[((block + 8u) + ((before >> 16) * 36u)) + uint(k)] = early[from + uint(k)];
        }
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Cover {
    uvec2 from;
    uvec2 to;
    uint level;
    float nearest;
    bool good;
};
struct S1_Steps {
    uint first;
    uint next;
    uint fine;
    uint most;
};
struct Params {
    mat4x4 view_projection;
    uvec4 count;
    uvec4 depth;
    S1_Steps steps;
};
layout(std430, binding = 12) readonly buffer Block0 { vec4 b_records[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) readonly buffer Block1 { uint b_original[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 14) buffer Block2 { uint b_early[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 15) buffer Block3 { uint b_late[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_a;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 5) uniform highp sampler2D t_b;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 6) uniform highp sampler2D t_c;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 7) uniform highp sampler2D t_d;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 8) uniform highp sampler2D t_e;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 9) uniform highp sampler2D t_f;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 10) uniform highp sampler2D t_g;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 11) uniform highp sampler2D t_h;

)"),
NEMI_COMPUTE_GLSL(R"(bool number(float x) {
    return ((floatBitsToUint(x) & 2147483647u) <= 2139095039u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Cover nowhere() {
    return S1_Cover(uvec2(0u, 0u), uvec2(0u, 0u), 0u, 0.0, false);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Cover cover(mat4x4 clip, vec3 low, vec3 high, uvec2 size, uint levels, S1_Steps steps, bool from_zero) {
    int k_3 = 0;
    bool local_1 = false;
    bool local_2 = false;
    vec2 from = vec2(1.0);
    vec2 to = vec2(0.0);
    float nearest = 1.0;
    int k_4 = 0;
    bool local_3 = false;
    bool local_4 = false;
    bool local_5 = false;
    vec3 p = vec3(0.0);
    uint x0_ = 0u;
    uint y0_ = 0u;
    uint x1_ = 0u;
    uint y1_ = 0u;
    uint l = 0u;
    bool local_6 = false;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e38 = k_3;
            k_3 = (_e38 + 1);
        }
        loop_init = false;
        int _e10 = k_3;
        if ((_e10 < 3)) {
        } else {
            break;
        }
        {
            int _e12 = k_3;
            bool _e14 = number(low[_e12]);
            if (!(!(_e14))) {
                int _e19 = k_3;
                bool _e21 = number(high[_e19]);
                local_1 = !(_e21);
            } else {
                local_1 = true;
            }
            bool _e24 = local_1;
            if (!(_e24)) {
                int _e28 = k_3;
                int _e30 = k_3;
                local_2 = !((low[_e28] <= high[_e30]));
            } else {
                local_2 = true;
            }
            bool _e35 = local_2;
            if (_e35) {
                S1_Cover _e36 = nowhere();
                return _e36;
            }
        }
    }
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e187 = k_4;
            k_4 = (_e187 + 1);
        }
        loop_init_1 = false;
        int _e51 = k_4;
        if ((_e51 < 8)) {
        } else {
            break;
        }
        {
            int _e55 = k_4;
            int _e63 = k_4;
            int _e65 = (_e63 / 2);
            int _e73 = k_4;
            vec4 q = (clip * vec4((((_e55 - 2 * (_e55 / 2)) != 0) ? high.x : low.x), (((_e65 - 2 * (_e65 / 2)) != 0) ? high.y : low.y), (((_e73 / 4) != 0) ? high.z : low.z), 1.0));
            bool _e83 = number(q.x);
            if (!(!(_e83))) {
                bool _e89 = number(q.y);
                local_3 = !(_e89);
            } else {
                local_3 = true;
            }
            bool _e92 = local_3;
            if (!(_e92)) {
                bool _e97 = number(q.z);
                local_4 = !(_e97);
            } else {
                local_4 = true;
            }
            bool _e100 = local_4;
            if (!(_e100)) {
                bool _e105 = number(q.w);
                local_5 = !(_e105);
            } else {
                local_5 = true;
            }
            bool _e108 = local_5;
            if ((_e108 || (q.w <= 1e-5))) {
                S1_Cover _e113 = nowhere();
                return _e113;
            }
            p = vec3(0.0);
            if (from_zero) {
                if (((((q.z <= 0.0) || (q.z >= q.w)) || (abs(q.x) > q.w)) || (abs(q.y) > q.w))) {
                    S1_Cover _e134 = nowhere();
                    return _e134;
                }
                p = vec3((((q.xy / vec2(q.w)) * vec2(0.5, -0.5)) + vec2(0.5)), (q.z / q.w));
            } else {
                if ((((abs(q.x) >= q.w) || (abs(q.y) >= q.w)) || (abs(q.z) >= q.w))) {
                    S1_Cover _e164 = nowhere();
                    return _e164;
                }
                p = (((q.xyz / vec3(q.w)) * 0.5) + vec3(0.5));
            }
            vec2 _e174 = from;
            vec3 _e175 = p;
            from = min(_e174, _e175.xy);
            vec2 _e178 = to;
            vec3 _e179 = p;
            to = max(_e178, _e179.xy);
            float _e182 = nearest;
            float _e184 = p.z;
            nearest = min(_e182, _e184);
        }
    }
    vec2 pixels = vec2(float(size.x), float(size.y));
    vec2 _e194 = from;
    vec2 down = floor((_e194 * pixels));
    vec2 _e197 = to;
    vec2 up = ceil((_e197 * pixels));
    x0_ = (uint(max((int(down.x) - 1), 0)) >> uint(steps.first));
    y0_ = (uint(max((int(down.y) - 1), 0)) >> uint(steps.first));
    x1_ = (uint(min((int(up.x) + 1), (int(size.x) - 1))) >> uint(steps.first));
    y1_ = (uint(min((int(up.y) + 1), (int(size.y) - 1))) >> uint(steps.first));
    while(true) {
        uint _e252 = l;
        if (((_e252 + 1u) < levels)) {
            uint _e258 = x1_;
            uint _e259 = x0_;
            uint _e263 = y1_;
            uint _e264 = y0_;
            local_6 = (((_e258 - _e259) > steps.fine) || ((_e263 - _e264) > steps.fine));
        } else {
            local_6 = false;
        }
        bool _e270 = local_6;
        if (_e270) {
        } else {
            break;
        }
        {
            uint _e271 = x0_;
            x0_ = (_e271 >> uint(steps.next));
            uint _e275 = y0_;
            y0_ = (_e275 >> uint(steps.next));
            uint _e279 = x1_;
            x1_ = (_e279 >> uint(steps.next));
            uint _e283 = y1_;
            y1_ = (_e283 >> uint(steps.next));
            uint _e287 = l;
            l = (_e287 + 1u);
        }
    }
    uint _e290 = x0_;
    uint _e291 = y0_;
    uint _e293 = x1_;
    uint _e294 = y1_;
    uint _e296 = l;
    float _e297 = nearest;
    uint _e298 = x1_;
    uint _e299 = x0_;
    uint _e303 = y1_;
    uint _e304 = y0_;
    return S1_Cover(uvec2(_e290, _e291), uvec2(_e293, _e294), _e296, _e297, (((_e298 - _e299) <= steps.most) && ((_e303 - _e304) <= steps.most)));
}

)"),
NEMI_COMPUTE_GLSL(R"(float far(uint i, ivec2 p_1, highp sampler2D a, highp sampler2D b, highp sampler2D c, highp sampler2D d, highp sampler2D e, highp sampler2D f, highp sampler2D g, highp sampler2D h) {
    if ((i == 0u)) {
        vec4 _e13 = texelFetch(a, p_1, 0);
        return _e13.x;
    }
    if ((i == 1u)) {
        vec4 _e18 = texelFetch(b, p_1, 0);
        return _e18.x;
    }
    if ((i == 2u)) {
        vec4 _e23 = texelFetch(c, p_1, 0);
        return _e23.x;
    }
    if ((i == 3u)) {
        vec4 _e28 = texelFetch(d, p_1, 0);
        return _e28.x;
    }
    if ((i == 4u)) {
        vec4 _e33 = texelFetch(e, p_1, 0);
        return _e33.x;
    }
    if ((i == 5u)) {
        vec4 _e38 = texelFetch(f, p_1, 0);
        return _e38.x;
    }
    if ((i == 6u)) {
        vec4 _e43 = texelFetch(g, p_1, 0);
        return _e43.x;
    }
    vec4 _e46 = texelFetch(h, p_1, 0);
    return _e46.x;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool hidden_buf0_(Params params, uint r, highp sampler2D a_1, highp sampler2D b_1, highp sampler2D c_1, highp sampler2D d_1, highp sampler2D e_1, highp sampler2D f_1, highp sampler2D g_1, highp sampler2D h_1) {
    int y = 0;
    int x_1 = 0;
    vec4 _e12 = b_records[r];
    vec4 _e17 = b_records[(r + 1u)];
    vec4 _e22 = b_records[(r + 2u)];
    vec4 _e27 = b_records[(r + 3u)];
    mat4x4 world = mat4x4(_e12, _e17, _e22, _e27);
    vec4 _e35 = b_records[(r + 4u)];
    vec4 _e41 = b_records[(r + 5u)];
    S1_Cover _e52 = cover((params.view_projection * world), _e35.xyz, _e41.xyz, params.depth.xy, params.count.y, params.steps, (params.depth.w != 0u));
    if (!(_e52.good)) {
        return false;
    }
    int y_end3_ = (int(_e52.to.y) + 1);
    y = int(_e52.from.y);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e93 = y;
            y = (_e93 + 1);
        }
        loop_init_2 = false;
        int _e65 = y;
        if ((_e65 < y_end3_)) {
        } else {
            break;
        }
        {
            int x_end4_ = (int(_e52.to.x) + 1);
            x_1 = int(_e52.from.x);
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e90 = x_1;
                    x_1 = (_e90 + 1);
                }
                loop_init_3 = false;
                int _e76 = x_1;
                if ((_e76 < x_end4_)) {
                } else {
                    break;
                }
                {
                    int _e80 = x_1;
                    int _e81 = y;
                    float _e83 = far(_e52.level, ivec2(_e80, _e81), a_1, b_1, c_1, d_1, e_1, f_1, g_1, h_1);
                    if (!((_e52.nearest > (_e83 + 0.0001)))) {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 split_one_buf1_(Params params_1, uint i_1, highp sampler2D a_2, highp sampler2D b_2, highp sampler2D c_2, highp sampler2D d_2, highp sampler2D e_2, highp sampler2D f_2, highp sampler2D g_2, highp sampler2D h_2) {
    bool local_7 = false;
    bool local_8 = false;
    int k_5 = 0;
    bool second = (params_1.count.w != 0u);
    if (second) {
        uint _e22 = b_late[((i_1 * 5u) + 1u)];
        local_7 = (_e22 == 0u);
    } else {
        local_7 = false;
    }
    bool _e26 = local_7;
    if (_e26) {
        return uvec2(0u, 0u);
    }
    uint instances_2 = b_original[((i_1 * 5u) + 1u)];
    if ((instances_2 != 0u)) {
        bool _e44 = hidden_buf0_(params_1, (i_1 * params_1.count.z), a_2, b_2, c_2, d_2, e_2, f_2, g_2, h_2);
        local_8 = _e44;
    } else {
        local_8 = false;
    }
    bool away = local_8;
    if (second) {
        if (away) {
            b_late[((i_1 * 5u) + 1u)] = 0u;
        }
        return uvec2(0u, uint(((instances_2 != 0u) && !(away))));
    }
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e97 = k_5;
            k_5 = (_e97 + 1);
        }
        loop_init_4 = false;
        int _e64 = k_5;
        if ((_e64 < 5)) {
        } else {
            break;
        }
        {
            int _e69 = k_5;
            int _e76 = k_5;
            uint _e80 = b_original[((i_1 * 5u) + uint(_e76))];
            b_early[((i_1 * 5u) + uint(_e69))] = _e80;
            int _e84 = k_5;
            int _e91 = k_5;
            uint _e95 = b_original[((i_1 * 5u) + uint(_e91))];
            b_late[((i_1 * 5u) + uint(_e84))] = _e95;
        }
    }
    if (away) {
        b_early[((i_1 * 5u) + 1u)] = 0u;
    } else {
        b_late[((i_1 * 5u) + 1u)] = 0u;
    }
    return uvec2(uint(((instances_2 != 0u) && !(away))), uint(away));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    Params params_4 = b_params;
    if ((id.x >= params_4.count.x)) {
        return;
    }
    uvec2 _e16 = split_one_buf1_(params_4, id.x, t_a, t_b, t_c, t_d, t_e, t_f, t_g, t_h);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Cover {
    uvec2 from;
    uvec2 to;
    uint level;
    float nearest;
    bool good;
};
struct S1_Steps {
    uint first;
    uint next;
    uint fine;
    uint most;
};
struct Params {
    mat4x4 view_projection;
    uvec4 count;
    uvec4 depth;
    S1_Steps steps;
};
shared uint split_packed_seen[64];

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) readonly buffer Block0 { vec4 b_records[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void command_buf0_(uint at, uint i_2, uint instances) {
    uint _e9 = b_original[(i_2 * 5u)];
    b_late[at] = _e9;
    b_late[(at + 1u)] = instances;
    uint _e24 = b_original[((i_2 * 5u) + 2u)];
    b_late[(at + 2u)] = _e24;
    uint _e35 = b_original[((i_2 * 5u) + 3u)];
    b_late[(at + 3u)] = _e35;
    b_late[(at + 4u)] = 0u;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void command_buf1_(uint at_1, uint i_3, uint instances_1) {
    uint _e9 = b_original[(i_3 * 5u)];
    b_early[at_1] = _e9;
    b_early[(at_1 + 1u)] = instances_1;
    uint _e24 = b_original[((i_3 * 5u) + 2u)];
    b_early[(at_1 + 2u)] = _e24;
    uint _e35 = b_original[((i_3 * 5u) + 3u)];
    b_early[(at_1 + 3u)] = _e35;
    b_early[(at_1 + 4u)] = 0u;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool hidden_buf2_(Params params_2, uint r_1, highp sampler2D a_3, highp sampler2D b_3, highp sampler2D c_3, highp sampler2D d_3, highp sampler2D e_3, highp sampler2D f_3, highp sampler2D g_3, highp sampler2D h_3) {
    int y_1 = 0;
    int x_2 = 0;
    vec4 _e12 = b_records[r_1];
    vec4 _e17 = b_records[(r_1 + 1u)];
    vec4 _e22 = b_records[(r_1 + 2u)];
    vec4 _e27 = b_records[(r_1 + 3u)];
    mat4x4 world = mat4x4(_e12, _e17, _e22, _e27);
    vec4 _e35 = b_records[(r_1 + 4u)];
    vec4 _e41 = b_records[(r_1 + 5u)];
    S1_Cover _e52 = cover((params_2.view_projection * world), _e35.xyz, _e41.xyz, params_2.depth.xy, params_2.count.y, params_2.steps, (params_2.depth.w != 0u));
    if (!(_e52.good)) {
        return false;
    }
    int y_end6_ = (int(_e52.to.y) + 1);
    y_1 = int(_e52.from.y);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e93 = y_1;
            y_1 = (_e93 + 1);
        }
        loop_init_2 = false;
        int _e65 = y_1;
        if ((_e65 < y_end6_)) {
        } else {
            break;
        }
        {
            int x_end7_ = (int(_e52.to.x) + 1);
            x_2 = int(_e52.from.x);
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e90 = x_2;
                    x_2 = (_e90 + 1);
                }
                loop_init_3 = false;
                int _e76 = x_2;
                if ((_e76 < x_end7_)) {
                } else {
                    break;
                }
                {
                    int _e80 = x_2;
                    int _e81 = y_1;
                    float _e83 = far(_e52.level, ivec2(_e80, _e81), a_3, b_3, c_3, d_3, e_3, f_3, g_3, h_3);
                    if (!((_e52.nearest > (_e83 + 0.0001)))) {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 split_one_buf3_(Params params_3, uint i_4, highp sampler2D a_4, highp sampler2D b_4, highp sampler2D c_4, highp sampler2D d_4, highp sampler2D e_4, highp sampler2D f_4, highp sampler2D g_4, highp sampler2D h_4) {
    bool local_9 = false;
    bool local_10 = false;
    int k_6 = 0;
    bool second = (params_3.count.w != 0u);
    if (second) {
        uint _e22 = b_late[((i_4 * 5u) + 1u)];
        local_9 = (_e22 == 0u);
    } else {
        local_9 = false;
    }
    bool _e26 = local_9;
    if (_e26) {
        return uvec2(0u, 0u);
    }
    uint instances_2 = b_original[((i_4 * 5u) + 1u)];
    if ((instances_2 != 0u)) {
        bool _e44 = hidden_buf2_(params_3, (i_4 * params_3.count.z), a_4, b_4, c_4, d_4, e_4, f_4, g_4, h_4);
        local_10 = _e44;
    } else {
        local_10 = false;
    }
    bool away = local_10;
    if (second) {
        if (away) {
            b_late[((i_4 * 5u) + 1u)] = 0u;
        }
        return uvec2(0u, uint(((instances_2 != 0u) && !(away))));
    }
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e97 = k_6;
            k_6 = (_e97 + 1);
        }
        loop_init_4 = false;
        int _e64 = k_6;
        if ((_e64 < 5)) {
        } else {
            break;
        }
        {
            int _e69 = k_6;
            int _e76 = k_6;
            uint _e80 = b_original[((i_4 * 5u) + uint(_e76))];
            b_early[((i_4 * 5u) + uint(_e69))] = _e80;
            int _e84 = k_6;
            int _e91 = k_6;
            uint _e95 = b_original[((i_4 * 5u) + uint(_e91))];
            b_late[((i_4 * 5u) + uint(_e84))] = _e95;
        }
    }
    if (away) {
        b_early[((i_4 * 5u) + 1u)] = 0u;
    } else {
        b_late[((i_4 * 5u) + 1u)] = 0u;
    }
    return uvec2(uint(((instances_2 != 0u) && !(away))), uint(away));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uvec3 local = gl_LocalInvocationID;
    uvec2 where = uvec2(0u, 0u);
    uint before = 0u;
    int k = 0;
    int k_1 = 0;
    int k_2 = 0;
    Params params_4 = b_params;
    uint i_5 = id_1.x;
    if ((i_5 < params_4.count.x)) {
        uvec2 _e20 = split_one_buf3_(params_4, i_5, t_a, t_b, t_c, t_d, t_e, t_f, t_g, t_h);
        where = _e20;
    }
    uint _e25 = where.x;
    uint _e27 = where.y;
    split_packed_seen[local.x] = (_e25 + (_e27 << 16u));
    memoryBarrierShared();
    barrier();
    uint packed_ = params_4.depth.z;
    if ((i_5 >= packed_)) {
        return;
    }
    uint place = (i_5 - 32u * (i_5 / 32u));
    int k_end9_ = int(local.x);
    k = int((local.x - place));
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e54 = k;
            k = (_e54 + 1);
        }
        loop_init_5 = false;
        int _e44 = k;
        if ((_e44 < k_end9_)) {
        } else {
            break;
        }
        {
            uint _e46 = before;
            int _e48 = k;
            uint _e51 = split_packed_seen[uint(_e48)];
            before = (_e46 + _e51);
        }
    }
    uint block = ((((((params_4.count.x * 20u) + 15u) / 16u) * 16u) + ((i_5 / 32u) * 4640u)) / 4u);
    if ((place == 31u)) {
        uint _e75 = before;
        uint _e79 = split_packed_seen[local.x];
        uint all_ = (_e75 + _e79);
        if ((params_4.count.w == 0u)) {
            command_buf1_(block, i_5, (all_ & 65535u));
        }
        command_buf0_(block, i_5, (all_ >> 16u));
    }
    uint from_1 = (327680u - ((packed_ - i_5) * 36u));
    uint _e95 = where.x;
    if ((_e95 != 0u)) {
        bool loop_init_6 = true;
        while(true) {
            if (!loop_init_6) {
                int _e123 = k_1;
                k_1 = (_e123 + 1);
            }
            loop_init_6 = false;
            int _e101 = k_1;
            if ((_e101 < 36)) {
            } else {
                break;
            }
            {
                uint _e106 = before;
                int _e112 = k_1;
                int _e117 = k_1;
                uint _e121 = b_early[(from_1 + uint(_e117))];
                b_early[(((block + 8u) + ((_e106 & 65535u) * 36u)) + uint(_e112))] = _e121;
            }
        }
    }
    uint _e126 = where.y;
    if ((_e126 != 0u)) {
        bool loop_init_7 = true;
        while(true) {
            if (!loop_init_7) {
                int _e154 = k_2;
                k_2 = (_e154 + 1);
            }
            loop_init_7 = false;
            int _e132 = k_2;
            if ((_e132 < 36)) {
            } else {
                break;
            }
            {
                uint _e137 = before;
                int _e143 = k_2;
                int _e148 = k_2;
                uint _e152 = b_early[(from_1 + uint(_e148))];
                b_late[(((block + 8u) + ((_e137 >> 16u) * 36u)) + uint(_e143))] = _e152;
            }
        }
        return;
    } else {
        return;
    }
}

)")};

inline Kernel split() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20}), 4, 64, 1, 0, 8};
}

inline Kernel splitPacked() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 11, 12, 13, 14, 15}),
            joined(kGlsl, {0, 21, 22, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 23, 24, 25, 26, 27}), 4, 64, 1, 0, 8};
}

} // namespace nemi::compute::scene_occlusion
