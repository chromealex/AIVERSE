// Made by tools/fledge/shaders.py from depth_pyramid.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::depth_pyramid {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    float4x4 view_projection;
    uint4 info;
    uint4 level_;
    uint4 first[4];
    uint4 width[4];
    uint4 height[4];
    uint4 spans;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint lane(uint4 v, uint i) {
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
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* depth [[buffer(0)]], device float* pyramid [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint l = params.level_.x;
    uint width = lane(params.width[l / 4u], l % 4u);
    if ((id.x >= width) || (id.y >= lane(params.height[l / 4u], l % 4u))) {
        return;
    }
    uint from_width = params.info.z;
    uint from_height = params.info.w;
    uint from = uint(0);
    uint block = 1u << params.level_.y;
    if (l > 0u) {
        uint below = l - 1u;
        from_width = lane(params.width[below / 4u], below % 4u);
        from_height = lane(params.height[below / 4u], below % 4u);
        from = lane(params.first[below / 4u], below % 4u);
        block = 1u << params.level_.z;
    }
    float farthest = 0.0f;
    for (int j = 0, j_end1 = int(block); j < j_end1; j++) {
        for (int k = 0, k_end2 = int(block); k < k_end2; k++) {
            uint x = (id.x * uint(block)) + uint(k);
            uint y = (id.y * uint(block)) + uint(j);
            if ((x >= from_width) || (y >= from_height)) {
                continue;
            }
            float z = 0.0f;
            if (l == 0u) {
                z = depth[(y * from_width) + x];
                if (!((z >= 0.0f) && (z <= 1.0f))) {
                    z = 1.0f;
                }
            } else {
                z = pyramid[(from + (y * from_width)) + x];
            }
            farthest = max(farthest, z);
        }
    }
    pyramid[(lane(params.first[l / 4u], l % 4u) + (id.y * width)) + id.x] = farthest;
}

)"),
NEMI_MSL_SOURCE(R"(struct S2_Cover {
    uint2 from;
    uint2 to;
    uint level_;
    float nearest;
    bool good;
};

)"),
NEMI_MSL_SOURCE(R"(struct S2_Steps {
    uint first;
    uint next;
    uint fine;
    uint most;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Bounds {
    float4 low;
    float4 high;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool number(float x) {
    return (as_type<uint>(x) & 2147483647u) <= 2139095039u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Cover nowhere() {
    return S2_Cover{uint2(0u, 0u), uint2(0u, 0u), uint(0), 0.0f, false};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Cover cover(float4x4 clip, float3 low, float3 high, uint2 size_, uint levels, S2_Steps steps, bool from_zero) {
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
    return S2_Cover{uint2(x0, y0), uint2(x1, y1), l, nearest, ((x1 - x0) <= steps.most) && ((y1 - y0) <= steps.most)};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Bounds* boxes [[buffer(0)]], const device float* pyramid [[buffer(1)]], device uint* hidden [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    hidden[i] = uint(0);
    float3 low = boxes[i].low.xyz;
    float3 high = boxes[i].high.xyz;
    S2_Steps steps = S2_Steps{params.level_.y, params.level_.z, params.spans.x, params.spans.y};
    S2_Cover c = cover(params.view_projection, low, high, params.info.zw, params.info.y, steps, params.spans.z != 0u);
    if (!c.good) {
        return;
    }
    uint first = lane(params.first[c.level_ / 4u], c.level_ % 4u);
    uint width = lane(params.width[c.level_ / 4u], c.level_ % 4u);
    for (int y = int(c.from.y), y_end3 = (int(c.to.y) + 1); y < y_end3; y++) {
        for (int x = int(c.from.x), x_end4 = (int(c.to.x) + 1); x < x_end4; x++) {
            if (!(c.nearest > pyramid[(first + (uint(y) * width)) + uint(x)] + 0.0001f)) {
                return;
            }
        }
    }
    hidden[i] = uint(1);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    mat4x4 view_projection;
    uvec4 info;
    uvec4 level;
    uvec4 first[4];
    uvec4 width[4];
    uvec4 height[4];
    uvec4 spans;
};
layout(std430, binding = 0) readonly buffer Block0 { float b_depth[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { float b_pyramid[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uint lane(uvec4 v, uint i) {
    if ((i == 0u)) {
        return v.x;
    }
    if ((i == 1u)) {
        return v.y;
    }
    if ((i == 2u)) {
        return v.z;
    }
    return v.w;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    bool local = false;
    uint from_width = 0u;
    uint from_height = 0u;
    uint from = 0u;
    uint block = 0u;
    float farthest = 0.0;
    int j = 0;
    int k = 0;
    float z = 0.0;
    uint l_1 = b_params.level.x;
    uvec4 _e10 = b_params.width[(l_1 / 4u)];
    uint _e13 = lane(_e10, (l_1 - 4u * (l_1 / 4u)));
    if (!((id.x >= _e13))) {
        uvec4 _e25 = b_params.height[(l_1 / 4u)];
        uint _e28 = lane(_e25, (l_1 - 4u * (l_1 / 4u)));
        local = (id.y >= _e28);
    } else {
        local = true;
    }
    bool _e31 = local;
    if (_e31) {
        return;
    }
    uint _e35 = b_params.info.z;
    from_width = _e35;
    uint _e40 = b_params.info.w;
    from_height = _e40;
    uint _e48 = b_params.level.y;
    block = (1u << uint(_e48));
    if ((l_1 > 0u)) {
        uint below = (l_1 - 1u);
        uvec4 _e61 = b_params.width[(below / 4u)];
        uint _e64 = lane(_e61, (below - 4u * (below / 4u)));
        from_width = _e64;
        uvec4 _e70 = b_params.height[(below / 4u)];
        uint _e73 = lane(_e70, (below - 4u * (below / 4u)));
        from_height = _e73;
        uvec4 _e79 = b_params.first[(below / 4u)];
        uint _e82 = lane(_e79, (below - 4u * (below / 4u)));
        from = _e82;
        uint _e87 = b_params.level.z;
        block = (1u << uint(_e87));
    }
    uint _e92 = block;
    int j_end1_ = int(_e92);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e157 = j;
            j = (_e157 + 1);
        }
        loop_init_2 = false;
        int _e96 = j;
        if ((_e96 < j_end1_)) {
        } else {
            break;
        }
        {
            uint _e98 = block;
            int k_end2_ = int(_e98);
            k = 0;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e154 = k;
                    k = (_e154 + 1);
                }
                loop_init_3 = false;
                int _e102 = k;
                if ((_e102 < k_end2_)) {
                } else {
                    break;
                }
                {
                    uint _e105 = block;
                    int _e108 = k;
                    uint x_2 = ((id.x * uint(_e105)) + uint(_e108));
                    uint _e112 = block;
                    int _e115 = j;
                    uint y_1 = ((id.y * uint(_e112)) + uint(_e115));
                    uint _e118 = from_width;
                    uint _e120 = from_height;
                    if (((x_2 >= _e118) || (y_1 >= _e120))) {
                        continue;
                    }
                    z = 0.0;
                    if ((l_1 == 0u)) {
                        uint _e128 = from_width;
                        float _e132 = b_depth[((y_1 * _e128) + x_2)];
                        z = _e132;
                        float _e133 = z;
                        float _e136 = z;
                        if (!(((_e133 >= 0.0) && (_e136 <= 1.0)))) {
                            z = 1.0;
                        }
                    } else {
                        uint _e143 = from;
                        uint _e144 = from_width;
                        float _e149 = b_pyramid[((_e143 + (y_1 * _e144)) + x_2)];
                        z = _e149;
                    }
                    float _e150 = farthest;
                    float _e151 = z;
                    farthest = max(_e150, _e151);
                }
            }
        }
    }
    uvec4 _e165 = b_params.first[(l_1 / 4u)];
    uint _e168 = lane(_e165, (l_1 - 4u * (l_1 / 4u)));
    float _e175 = farthest;
    b_pyramid[((_e168 + (id.y * _e13)) + id.x)] = _e175;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    mat4x4 view_projection;
    uvec4 info;
    uvec4 level;
    uvec4 first[4];
    uvec4 width[4];
    uvec4 height[4];
    uvec4 spans;
};
struct S2_Cover {
    uvec2 from;
    uvec2 to;
    uint level;
    float nearest;
    bool good;
};
struct S2_Steps {
    uint first;
    uint next;
    uint fine;
    uint most;
};
struct S1_Bounds {
    vec4 low;
    vec4 high;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Bounds b_boxes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { float b_pyramid[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_hidden[]; };

)"),
NEMI_COMPUTE_GLSL(R"(bool number(float x_1) {
    return ((floatBitsToUint(x_1) & 2147483647u) <= 2139095039u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Cover nowhere() {
    return S2_Cover(uvec2(0u, 0u), uvec2(0u, 0u), 0u, 0.0, false);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Cover cover(mat4x4 clip, vec3 low, vec3 high, uvec2 size, uint levels, S2_Steps steps, bool from_zero) {
    int k_1 = 0;
    bool local_1 = false;
    bool local_2 = false;
    vec2 from_1 = vec2(1.0);
    vec2 to = vec2(0.0);
    float nearest = 1.0;
    int k_2 = 0;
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
            int _e38 = k_1;
            k_1 = (_e38 + 1);
        }
        loop_init = false;
        int _e10 = k_1;
        if ((_e10 < 3)) {
        } else {
            break;
        }
        {
            int _e12 = k_1;
            bool _e14 = number(low[_e12]);
            if (!(!(_e14))) {
                int _e19 = k_1;
                bool _e21 = number(high[_e19]);
                local_1 = !(_e21);
            } else {
                local_1 = true;
            }
            bool _e24 = local_1;
            if (!(_e24)) {
                int _e28 = k_1;
                int _e30 = k_1;
                local_2 = !((low[_e28] <= high[_e30]));
            } else {
                local_2 = true;
            }
            bool _e35 = local_2;
            if (_e35) {
                S2_Cover _e36 = nowhere();
                return _e36;
            }
        }
    }
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e187 = k_2;
            k_2 = (_e187 + 1);
        }
        loop_init_1 = false;
        int _e51 = k_2;
        if ((_e51 < 8)) {
        } else {
            break;
        }
        {
            int _e55 = k_2;
            int _e63 = k_2;
            int _e65 = (_e63 / 2);
            int _e73 = k_2;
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
                S2_Cover _e113 = nowhere();
                return _e113;
            }
            p = vec3(0.0);
            if (from_zero) {
                if (((((q.z <= 0.0) || (q.z >= q.w)) || (abs(q.x) > q.w)) || (abs(q.y) > q.w))) {
                    S2_Cover _e134 = nowhere();
                    return _e134;
                }
                p = vec3((((q.xy / vec2(q.w)) * vec2(0.5, -0.5)) + vec2(0.5)), (q.z / q.w));
            } else {
                if ((((abs(q.x) >= q.w) || (abs(q.y) >= q.w)) || (abs(q.z) >= q.w))) {
                    S2_Cover _e164 = nowhere();
                    return _e164;
                }
                p = (((q.xyz / vec3(q.w)) * 0.5) + vec3(0.5));
            }
            vec2 _e174 = from_1;
            vec3 _e175 = p;
            from_1 = min(_e174, _e175.xy);
            vec2 _e178 = to;
            vec3 _e179 = p;
            to = max(_e178, _e179.xy);
            float _e182 = nearest;
            float _e184 = p.z;
            nearest = min(_e182, _e184);
        }
    }
    vec2 pixels = vec2(float(size.x), float(size.y));
    vec2 _e194 = from_1;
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
    return S2_Cover(uvec2(_e290, _e291), uvec2(_e293, _e294), _e296, _e297, (((_e298 - _e299) <= steps.most) && ((_e303 - _e304) <= steps.most)));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    int y = 0;
    int x = 0;
    uint i_1 = id_1.x;
    uint _e5 = b_params.info.x;
    if ((i_1 >= _e5)) {
        return;
    }
    b_hidden[i_1] = 0u;
    vec4 _e13 = b_boxes[i_1].low;
    vec3 low_1 = _e13.xyz;
    vec4 _e18 = b_boxes[i_1].high;
    vec3 high_1 = _e18.xyz;
    uint _e23 = b_params.level.y;
    uint _e27 = b_params.level.z;
    uint _e31 = b_params.spans.x;
    uint _e35 = b_params.spans.y;
    S2_Steps steps_1 = S2_Steps(_e23, _e27, _e31, _e35);
    mat4x4 _e39 = b_params.view_projection;
    uvec4 _e42 = b_params.info;
    uint _e47 = b_params.info.y;
    uint _e51 = b_params.spans.z;
    S2_Cover _e54 = cover(_e39, low_1, high_1, _e42.zw, _e47, steps_1, (_e51 != 0u));
    if (!(_e54.good)) {
        return;
    }
    uvec4 _e63 = b_params.first[(_e54.level / 4u)];
    uint _e64 = _e54.level;
    uint _e67 = lane(_e63, (_e64 - 4u * (_e64 / 4u)));
    uvec4 _e74 = b_params.width[(_e54.level / 4u)];
    uint _e75 = _e54.level;
    uint _e78 = lane(_e74, (_e75 - 4u * (_e75 / 4u)));
    int y_end5_ = (int(_e54.to.y) + 1);
    y = int(_e54.from.y);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e120 = y;
            y = (_e120 + 1);
        }
        loop_init_2 = false;
        int _e88 = y;
        if ((_e88 < y_end5_)) {
        } else {
            break;
        }
        {
            int x_end6_ = (int(_e54.to.x) + 1);
            x = int(_e54.from.x);
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e117 = x;
                    x = (_e117 + 1);
                }
                loop_init_3 = false;
                int _e99 = x;
                if ((_e99 < x_end6_)) {
                } else {
                    break;
                }
                {
                    int _e103 = y;
                    int _e107 = x;
                    float _e111 = b_pyramid[((_e67 + (uint(_e103) * _e78)) + uint(_e107))];
                    if (!((_e54.nearest > (_e111 + 0.0001)))) {
                        return;
                    }
                }
            }
        }
    }
    b_hidden[i_1] = 1u;
    return;
}

)")};

inline Kernel build() {
    return {joined(kMetal, {0, 1, 2, 3}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5}), 2};
}

inline Kernel query() {
    return {joined(kMetal, {0, 4, 5, 6, 1, 7, 8, 9, 2, 10}),
            joined(kGlsl, {0, 6, 7, 8, 3, 4, 9, 10, 11, 12}), 3};
}

} // namespace nemi::compute::depth_pyramid
