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
NEMI_MSL_SOURCE(R"(struct S1_Bounds {
    float4 low;
    float4 high;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool number(float x) {
    return (as_type<uint>(x) & 2147483647u) <= 2139095039u;
}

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
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Bounds* boxes [[buffer(0)]], const device float* pyramid [[buffer(1)]], device uint* hidden [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    hidden[i] = uint(0);
    float3 low = boxes[i].low.xyz;
    float3 high = boxes[i].high.xyz;
    for (int k = 0, k_end1 = 3; k < k_end1; k++) {
        if (((!number(low[k])) || (!number(high[k]))) || (!(low[k] <= high[k]))) {
            return;
        }
    }
    float2 from = float2(1.0f);
    float2 to = float2(0.0f);
    float nearest = 1.0f;
    for (int k = 0, k_end2 = 8; k < k_end2; k++) {
        float4 q = params.view_projection * float4(select(low.x, high.x, (k % 2) != 0), select(low.y, high.y, ((k / 2) % 2) != 0), select(low.z, high.z, (k / 4) != 0), 1.0f);
        if (((((!number(q.x)) || (!number(q.y))) || (!number(q.z))) || (!number(q.w))) || (q.w <= 1e-5f)) {
            return;
        }
        float3 p = float3(0.0f);
        if (params.spans.z != 0u) {
            if ((((q.z <= 0.0f) || (q.z >= q.w)) || (abs(q.x) > q.w)) || (abs(q.y) > q.w)) {
                return;
            }
            p = float3(q.xy / q.w * float2(0.5f, -0.5f) + float2(0.5f), q.z / q.w);
        } else {
            if (((abs(q.x) >= q.w) || (abs(q.y) >= q.w)) || (abs(q.z) >= q.w)) {
                return;
            }
            p = q.xyz / q.w * 0.5f + float3(0.5f);
        }
        from = min(from, p.xy);
        to = max(to, p.xy);
        nearest = min(nearest, p.z);
    }
    float2 size_ = float2(float(params.info.z), float(params.info.w));
    float2 down = floor(from * size_);
    float2 up = ceil(to * size_);
    uint x0 = uint(max(int(down.x) - 1, 0)) >> params.level_.y;
    uint y0 = uint(max(int(down.y) - 1, 0)) >> params.level_.y;
    uint x1 = uint(min(int(up.x) + 1, int(params.info.z) - 1)) >> params.level_.y;
    uint y1 = uint(min(int(up.y) + 1, int(params.info.w) - 1)) >> params.level_.y;
    uint l = uint(0);
    while (((l + 1u) < params.info.y) && (((x1 - x0) > params.spans.x) || ((y1 - y0) > params.spans.x))) {
        x0 = x0 >> params.level_.z;
        y0 = y0 >> params.level_.z;
        x1 = x1 >> params.level_.z;
        y1 = y1 >> params.level_.z;
        l = l + 1u;
    }
    if (((x1 - x0) > params.spans.y) || ((y1 - y0) > params.spans.y)) {
        return;
    }
    uint first = lane(params.first[l / 4u], l % 4u);
    uint width = lane(params.width[l / 4u], l % 4u);
    for (int y = int(y0), y_end3 = (int(y1) + 1); y < y_end3; y++) {
        for (int x = int(x0), x_end4 = (int(x1) + 1); x < x_end4; x++) {
            if (!(nearest > pyramid[(first + (uint(y) * width)) + uint(x)] + 0.0001f)) {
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
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e157 = j;
            j = (_e157 + 1);
        }
        loop_init = false;
        int _e96 = j;
        if ((_e96 < j_end1_)) {
        } else {
            break;
        }
        {
            uint _e98 = block;
            int k_end2_ = int(_e98);
            k = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e154 = k;
                    k = (_e154 + 1);
                }
                loop_init_1 = false;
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
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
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
    int y = 0;
    int x = 0;
    uint i_1 = id_1.x;
    uint _e5 = b_params.info.x;
    if ((i_1 >= _e5)) {
        return;
    }
    b_hidden[i_1] = 0u;
    vec4 _e13 = b_boxes[i_1].low;
    vec3 low = _e13.xyz;
    vec4 _e18 = b_boxes[i_1].high;
    vec3 high = _e18.xyz;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e50 = k_1;
            k_1 = (_e50 + 1);
        }
        loop_init = false;
        int _e23 = k_1;
        if ((_e23 < 3)) {
        } else {
            break;
        }
        {
            int _e25 = k_1;
            bool _e27 = number(low[_e25]);
            if (!(!(_e27))) {
                int _e32 = k_1;
                bool _e34 = number(high[_e32]);
                local_1 = !(_e34);
            } else {
                local_1 = true;
            }
            bool _e37 = local_1;
            if (!(_e37)) {
                int _e41 = k_1;
                int _e43 = k_1;
                local_2 = !((low[_e41] <= high[_e43]));
            } else {
                local_2 = true;
            }
            bool _e48 = local_2;
            if (_e48) {
                return;
            }
        }
    }
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e205 = k_2;
            k_2 = (_e205 + 1);
        }
        loop_init_1 = false;
        int _e63 = k_2;
        if ((_e63 < 8)) {
        } else {
            break;
        }
        {
            mat4x4 _e67 = b_params.view_projection;
            int _e70 = k_2;
            int _e78 = k_2;
            int _e80 = (_e78 / 2);
            int _e88 = k_2;
            vec4 q = (_e67 * vec4((((_e70 - 2 * (_e70 / 2)) != 0) ? high.x : low.x), (((_e80 - 2 * (_e80 / 2)) != 0) ? high.y : low.y), (((_e88 / 4) != 0) ? high.z : low.z), 1.0));
            bool _e98 = number(q.x);
            if (!(!(_e98))) {
                bool _e104 = number(q.y);
                local_3 = !(_e104);
            } else {
                local_3 = true;
            }
            bool _e107 = local_3;
            if (!(_e107)) {
                bool _e112 = number(q.z);
                local_4 = !(_e112);
            } else {
                local_4 = true;
            }
            bool _e115 = local_4;
            if (!(_e115)) {
                bool _e120 = number(q.w);
                local_5 = !(_e120);
            } else {
                local_5 = true;
            }
            bool _e123 = local_5;
            if ((_e123 || (q.w <= 1e-5))) {
                return;
            }
            p = vec3(0.0);
            uint _e134 = b_params.spans.z;
            if ((_e134 != 0u)) {
                if (((((q.z <= 0.0) || (q.z >= q.w)) || (abs(q.x) > q.w)) || (abs(q.y) > q.w))) {
                    return;
                }
                p = vec3((((q.xy / vec2(q.w)) * vec2(0.5, -0.5)) + vec2(0.5)), (q.z / q.w));
            } else {
                if ((((abs(q.x) >= q.w) || (abs(q.y) >= q.w)) || (abs(q.z) >= q.w))) {
                    return;
                }
                p = (((q.xyz / vec3(q.w)) * 0.5) + vec3(0.5));
            }
            vec2 _e192 = from_1;
            vec3 _e193 = p;
            from_1 = min(_e192, _e193.xy);
            vec2 _e196 = to;
            vec3 _e197 = p;
            to = max(_e196, _e197.xy);
            float _e200 = nearest;
            float _e202 = p.z;
            nearest = min(_e200, _e202);
        }
    }
    uint _e210 = b_params.info.z;
    uint _e215 = b_params.info.w;
    vec2 size = vec2(float(_e210), float(_e215));
    vec2 _e218 = from_1;
    vec2 down = floor((_e218 * size));
    vec2 _e221 = to;
    vec2 up = ceil((_e221 * size));
    uint _e234 = b_params.level.y;
    x0_ = (uint(max((int(down.x) - 1), 0)) >> uint(_e234));
    uint _e248 = b_params.level.y;
    y0_ = (uint(max((int(down.y) - 1), 0)) >> uint(_e248));
    uint _e259 = b_params.info.z;
    uint _e268 = b_params.level.y;
    x1_ = (uint(min((int(up.x) + 1), (int(_e259) - 1))) >> uint(_e268));
    uint _e279 = b_params.info.w;
    uint _e288 = b_params.level.y;
    y1_ = (uint(min((int(up.y) + 1), (int(_e279) - 1))) >> uint(_e288));
    while(true) {
        uint _e294 = l;
        uint _e300 = b_params.info.y;
        if (((_e294 + 1u) < _e300)) {
            uint _e304 = x1_;
            uint _e305 = x0_;
            uint _e310 = b_params.spans.x;
            uint _e312 = y1_;
            uint _e313 = y0_;
            uint _e318 = b_params.spans.x;
            local_6 = (((_e304 - _e305) > _e310) || ((_e312 - _e313) > _e318));
        } else {
            local_6 = false;
        }
        bool _e322 = local_6;
        if (_e322) {
        } else {
            break;
        }
        {
            uint _e323 = x0_;
            uint _e327 = b_params.level.z;
            x0_ = (_e323 >> uint(_e327));
            uint _e330 = y0_;
            uint _e334 = b_params.level.z;
            y0_ = (_e330 >> uint(_e334));
            uint _e337 = x1_;
            uint _e341 = b_params.level.z;
            x1_ = (_e337 >> uint(_e341));
            uint _e344 = y1_;
            uint _e348 = b_params.level.z;
            y1_ = (_e344 >> uint(_e348));
            uint _e351 = l;
            l = (_e351 + 1u);
        }
    }
    uint _e354 = x1_;
    uint _e355 = x0_;
    uint _e360 = b_params.spans.y;
    uint _e362 = y1_;
    uint _e363 = y0_;
    uint _e368 = b_params.spans.y;
    if ((((_e354 - _e355) > _e360) || ((_e362 - _e363) > _e368))) {
        return;
    }
    uint _e373 = l;
    uvec4 _e377 = b_params.first[(_e373 / 4u)];
    uint _e378 = l;
    uint _e381 = lane(_e377, (_e378 - 4u * (_e378 / 4u)));
    uint _e384 = l;
    uvec4 _e388 = b_params.width[(_e384 / 4u)];
    uint _e389 = l;
    uint _e392 = lane(_e388, (_e389 - 4u * (_e389 / 4u)));
    uint _e393 = y1_;
    int y_end5_ = (int(_e393) + 1);
    uint _e397 = y0_;
    y = int(_e397);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e430 = y;
            y = (_e430 + 1);
        }
        loop_init_2 = false;
        int _e400 = y;
        if ((_e400 < y_end5_)) {
        } else {
            break;
        }
        {
            uint _e402 = x1_;
            int x_end6_ = (int(_e402) + 1);
            uint _e406 = x0_;
            x = int(_e406);
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e427 = x;
                    x = (_e427 + 1);
                }
                loop_init_3 = false;
                int _e409 = x;
                if ((_e409 < x_end6_)) {
                } else {
                    break;
                }
                {
                    float _e411 = nearest;
                    int _e413 = y;
                    int _e417 = x;
                    float _e421 = b_pyramid[((_e381 + (uint(_e413) * _e392)) + uint(_e417))];
                    if (!((_e411 > (_e421 + 0.0001)))) {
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
    return {joined(kMetal, {0, 1, 2}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5}), 2};
}

inline Kernel query() {
    return {joined(kMetal, {0, 3, 1, 4, 5, 6}),
            joined(kGlsl, {0, 6, 7, 8, 3, 4, 9, 10}), 3};
}

} // namespace nemi::compute::depth_pyramid
