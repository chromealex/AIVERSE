// Made by tools/fledge/shaders.py from luma_denoise.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::luma_denoise {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Screen {
    float4x4 inverse;
    float4 eye;
    float4 size_;
    float4 origin;
    float4 cell;
    uint4 dims;
    uint4 limits;
    uint4 control;
    float4x4 before;
    float4 before_eye;
    uint4 sizes;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    S1_Screen now;
    float4x4 before;
    float4 history;
    float4 spatial;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 world_at(float4x4 inverse, float2 uv, float depth, bool from_zero) {
    float4 h = inverse * float4(uv * 2.0f - float2(1.0f), select(depth * 2.0f - 1.0f, depth, from_zero), 1.0f);
    return h.xyz / max(abs(h.w), 1e-8f) * select(1.0f, -1.0f, h.w < 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 texture_uv(float2 uv, bool flipped) {
    return float2(uv.x, select(uv.y, 1.0f - uv.y, flipped));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float depth_at(texture2d<float> depth, sampler nearest_clamp, float2 uv, bool flipped) {
    return depth.sample(nearest_clamp, clamp(texture_uv(uv, flipped), float2(0.0f), float2(1.0f)), level(0.0f)).x;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 facing(float3 n, float3 eye) {
    float square = dot(n, n);
    if (square < 1e-10f) {
        return float3(0.0f, 1.0f, 0.0f);
    }
    float3 unit = n / sqrt(square);
    return select(unit, -unit, dot(unit, eye) < 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool within(float2 uv) {
    return (((uv.x >= 0.0f) && (uv.y >= 0.0f)) && (uv.x < 1.0f)) && (uv.y < 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> result [[texture(0)]], texture2d<float, access::write> result_normal [[texture(1)]], texture2d<float> light [[texture(2)]], texture2d<float> before [[texture(3)]], texture2d<float> before_normal [[texture(4)]], texture2d<float> depth [[texture(5)]], texture2d<float> normals [[texture(6)]], texture2d<float> velocity [[texture(7)]], constant Params& params [[buffer(8)]]) {
    constexpr sampler nearest_clamp(filter::nearest, mip_filter::nearest, address::clamp_to_edge);
    if (id.x >= params.now.limits.z) {
        return;
    }
    int wide = int(params.now.size_.x);
    int high = int(params.now.size_.y);
    int2 at = int2(int(id.x) % wide, int(id.x) / wide);
    float4 own = light.read(uint2(at));
    float d = own.w;
    if ((d >= 0.99999f) || (d <= 0.0f)) {
        result.write(float4(0.0f), uint2(at));
        result_normal.write(float4(0.0f), uint2(at));
        return;
    }
    float2 uv = (float2(float(at.x), float(at.y)) + float2(0.5f)) / params.now.size_.xy;
    bool flipped = params.now.eye.w > 0.5f;
    bool from_zero = params.now.control.w != 0u;
    float3 place = world_at(params.now.inverse, uv, d, from_zero);
    float2 dx = float2(1.0f / max(params.now.size_.z, 1.0f), 0.0f);
    float2 dy = float2(0.0f, 1.0f / max(params.now.size_.w, 1.0f));
    float3 right = world_at(params.now.inverse, clamp(uv + dx, float2(0.0f), float2(1.0f)), depth_at(depth, nearest_clamp, uv + dx, flipped), from_zero) - place;
    float3 up = world_at(params.now.inverse, clamp(uv + dy, float2(0.0f), float2(1.0f)), depth_at(depth, nearest_clamp, uv + dy, flipped), from_zero) - place;
    float3 normal = facing(cross(right, up), params.now.eye.xyz - place);
    float3 colour = max(own.xyz, float3(0.0f));
    if (params.spatial.z >= 0.0f) {
        float sigma = max(params.spatial.x, 1e-6f);
        float sum = 1.0f;
        for (int i = 0, i_end1 = 9; i < i_end1; i++) {
            int x = (i % 3) - 1;
            int y = i / 3 - 1;
            int2 c = int2(at.x + x, at.y + y);
            if (((((i == 4) || (c.x < 0)) || (c.y < 0)) || (c.x >= wide)) || (c.y >= high)) {
                continue;
            }
            float4 tap = light.read(uint2(c));
            if ((tap.w <= 0.0f) || (tap.w >= 0.99999f)) {
                continue;
            }
            float apart = abs(d - tap.w);
            if (apart > sigma * 4.0f) {
                continue;
            }
            float weight = exp((-apart) * apart / (2.0f * sigma * sigma)) * select(0.55f, 0.8f, (x == 0) || (y == 0));
            colour = colour + max(tap.xyz, float3(0.0f)) * weight;
            sum += weight;
        }
        colour = colour / sum;
        if (params.history.x > 0.5f) {
            float4 clip = params.before * float4(place, 1.0f);
            bool moved = false;
            float2 old_uv = float2(0.0f);
            float old_depth = 0.0f;
            if (clip.w > 1e-5f) {
                float3 ndc = clip.xyz / clip.w;
                old_uv = ndc.xy * 0.5f + float2(0.5f);
                old_depth = select(ndc.z * 0.5f + 0.5f, ndc.z, from_zero);
            }
            if (params.spatial.w > 0.5f) {
                float4 v = velocity.sample(nearest_clamp, texture_uv(uv, flipped), level(0.0f));
                if (v.z > 0.5f) {
                    moved = true;
                    old_uv = uv - v.xy;
                }
            }
            float2 there = texture_uv(old_uv, flipped);
            if ((((clip.w > 1e-5f) || moved) && within(there)) && (moved || ((old_depth >= 0.0f) && (old_depth <= 1.0f)))) {
                int2 c = int2(int(there.x * params.now.size_.x), int(there.y * params.now.size_.y));
                float4 old = before.read(uint2(c));
                float4 old_normal = before_normal.read(uint2(c));
                if ((((old.w > 0.0f) && (old.w < 0.99999f)) && (moved || (abs(old_normal.w - old_depth) <= params.history.w))) && (dot(normal, old_normal.xyz) >= params.history.z)) {
                    float3 far = (float3(1.0f) + colour) * params.spatial.y;
                    colour = mix(colour, clamp(old.xyz, max(colour - far, float3(0.0f)), colour + far), clamp(params.history.y, 0.0f, 0.95f));
                }
            }
        }
    }
    result.write(float4(max(colour, float3(0.0f)), d), uint2(at));
    result_normal.write(float4(normal, d), uint2(at));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> result [[texture(0)]], texture2d<float, access::write> result_normal [[texture(1)]], texture2d<float> light [[texture(2)]], texture2d<float> before [[texture(3)]], texture2d<float> before_normal [[texture(4)]], texture2d<float> depth [[texture(5)]], texture2d<float> normals [[texture(6)]], texture2d<float> velocity [[texture(7)]], constant Params& params [[buffer(8)]]) {
    constexpr sampler nearest_clamp(filter::nearest, mip_filter::nearest, address::clamp_to_edge);
    if (id.x >= params.now.limits.z) {
        return;
    }
    int wide = int(params.now.size_.x);
    int high = int(params.now.size_.y);
    int2 at = int2(int(id.x) % wide, int(id.x) / wide);
    float4 own = light.read(uint2(at));
    float d = own.w;
    if ((d >= 0.99999f) || (d <= 0.0f)) {
        result.write(float4(0.0f), uint2(at));
        result_normal.write(float4(0.0f), uint2(at));
        return;
    }
    float2 uv = (float2(float(at.x), float(at.y)) + float2(0.5f)) / params.now.size_.xy;
    bool flipped = params.now.eye.w > 0.5f;
    bool from_zero = params.now.control.w != 0u;
    float3 place = world_at(params.now.inverse, uv, d, from_zero);
    float2 dx = float2(1.0f / max(params.now.size_.z, 1.0f), 0.0f);
    float2 dy = float2(0.0f, 1.0f / max(params.now.size_.w, 1.0f));
    float3 right = world_at(params.now.inverse, clamp(uv + dx, float2(0.0f), float2(1.0f)), depth_at(depth, nearest_clamp, uv + dx, flipped), from_zero) - place;
    float3 up = world_at(params.now.inverse, clamp(uv + dy, float2(0.0f), float2(1.0f)), depth_at(depth, nearest_clamp, uv + dy, flipped), from_zero) - place;
    float3 normal = facing(cross(right, up), params.now.eye.xyz - place);
    {
        int2 size_ = int2(int(normals.get_width()), int(normals.get_height()));
        float2 there = texture_uv(uv, flipped) * float2(float(size_.x), float(size_.y));
        float3 n = normals.read(uint2(int2(int(clamp(there.x, 0.0f, float(size_.x - 1))), int(clamp(there.y, 0.0f, float(size_.y - 1)))))).xyz;
        if (dot(n, n) > 0.25f) {
            normal = normalize(n);
        }
    }
    float3 colour = max(own.xyz, float3(0.0f));
    if (params.spatial.z >= 0.0f) {
        float sigma = max(params.spatial.x, 1e-6f);
        float sum = 1.0f;
        for (int i = 0, i_end1 = 9; i < i_end1; i++) {
            int x = (i % 3) - 1;
            int y = i / 3 - 1;
            int2 c = int2(at.x + x, at.y + y);
            if (((((i == 4) || (c.x < 0)) || (c.y < 0)) || (c.x >= wide)) || (c.y >= high)) {
                continue;
            }
            float4 tap = light.read(uint2(c));
            if ((tap.w <= 0.0f) || (tap.w >= 0.99999f)) {
                continue;
            }
            float apart = abs(d - tap.w);
            if (apart > sigma * 4.0f) {
                continue;
            }
            float weight = exp((-apart) * apart / (2.0f * sigma * sigma)) * select(0.55f, 0.8f, (x == 0) || (y == 0));
            colour = colour + max(tap.xyz, float3(0.0f)) * weight;
            sum += weight;
        }
        colour = colour / sum;
        if (params.history.x > 0.5f) {
            float4 clip = params.before * float4(place, 1.0f);
            bool moved = false;
            float2 old_uv = float2(0.0f);
            float old_depth = 0.0f;
            if (clip.w > 1e-5f) {
                float3 ndc = clip.xyz / clip.w;
                old_uv = ndc.xy * 0.5f + float2(0.5f);
                old_depth = select(ndc.z * 0.5f + 0.5f, ndc.z, from_zero);
            }
            if (params.spatial.w > 0.5f) {
                float4 v = velocity.sample(nearest_clamp, texture_uv(uv, flipped), level(0.0f));
                if (v.z > 0.5f) {
                    moved = true;
                    old_uv = uv - v.xy;
                }
            }
            float2 there = texture_uv(old_uv, flipped);
            if ((((clip.w > 1e-5f) || moved) && within(there)) && (moved || ((old_depth >= 0.0f) && (old_depth <= 1.0f)))) {
                int2 c = int2(int(there.x * params.now.size_.x), int(there.y * params.now.size_.y));
                float4 old = before.read(uint2(c));
                float4 old_normal = before_normal.read(uint2(c));
                if ((((old.w > 0.0f) && (old.w < 0.99999f)) && (moved || (abs(old_normal.w - old_depth) <= params.history.w))) && (dot(normal, old_normal.xyz) >= params.history.z)) {
                    float3 far = (float3(1.0f) + colour) * params.spatial.y;
                    colour = mix(colour, clamp(old.xyz, max(colour - far, float3(0.0f)), colour + far), clamp(params.history.y, 0.0f, 0.95f));
                }
            }
        }
    }
    result.write(float4(max(colour, float3(0.0f)), d), uint2(at));
    result_normal.write(float4(normal, d), uint2(at));
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Screen {
    mat4x4 inverse_;
    vec4 eye;
    vec4 size;
    vec4 origin;
    vec4 cell;
    uvec4 dims;
    uvec4 limits;
    uvec4 control;
    mat4x4 before;
    vec4 before_eye;
    uvec4 sizes;
};
struct Params {
    S1_Screen now;
    mat4x4 before;
    vec4 history;
    vec4 spatial;
};
layout(binding = 0,rgba16f) writeonly uniform highp image2D t_result;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 1,rgba32f) writeonly uniform highp image2D t_result_normal;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_light;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 5) uniform highp sampler2D t_before;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 6) uniform highp sampler2D t_before_normal;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 7) uniform highp sampler2D t_depth;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 9) uniform highp sampler2D t_velocity;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(vec3 world_at(mat4x4 inverse_, vec2 uv, float depth, bool from_zero) {
    vec4 h = (inverse_ * vec4(((uv * 2.0) - vec2(1.0)), (from_zero ? depth : ((depth * 2.0) - 1.0)), 1.0));
    return ((h.xyz / vec3(max(abs(h.w), 1e-8))) * ((h.w < 0.0) ? -1.0 : 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 texture_uv(vec2 uv_1, bool flipped) {
    return vec2(uv_1.x, (flipped ? (1.0 - uv_1.y) : uv_1.y));
}

)"),
NEMI_COMPUTE_GLSL(R"(float depth_at(highp sampler2D depth_1, vec2 uv_2, bool flipped_1) {
    vec2 _e4 = texture_uv(uv_2, flipped_1);
    vec4 _e11 = textureLod(depth_1, vec2(clamp(_e4, vec2(0.0), vec2(1.0))), 0.0);
    return _e11.x;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 facing(vec3 n, vec3 eye) {
    float square = dot(n, n);
    if ((square < 1e-10)) {
        return vec3(0.0, 1.0, 0.0);
    }
    vec3 unit = (n / vec3(sqrt(square)));
    return ((dot(unit, eye) < 0.0) ? -(unit) : unit);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec3 normal = vec3(0.0);
    vec3 colour = vec3(0.0);
    float sum = 1.0;
    int i = 0;
    bool moved = false;
    vec2 old_uv = vec2(0.0);
    float old_depth = 0.0;
    bool local = false;
    Params params = b_params;
    if ((id.x >= params.now.limits.z)) {
        return;
    }
    int wide = int(params.now.size.x);
    int high = int(params.now.size.y);
    int _e17 = int(id.x);
    ivec2 at = ivec2((_e17 - wide * (_e17 / wide)), (int(id.x) / wide));
    vec4 own = texelFetch(t_light, at, 0);
    float d = own.w;
    if (((d >= 0.99999) || (d <= 0.0))) {
        imageStore(t_result, at, vec4(0.0));
        imageStore(t_result_normal, at, vec4(0.0));
        return;
    }
    vec2 uv_3 = ((vec2(float(at.x), float(at.y)) + vec2(0.5)) / params.now.size.xy);
    bool flipped_2 = (params.now.eye.w > 0.5);
    bool from_zero_1 = (params.now.control.w != 0u);
    vec3 _e62 = world_at(params.now.inverse_, uv_3, d, from_zero_1);
    vec2 dx = vec2((1.0 / max(params.now.size.z, 1.0)), 0.0);
    vec2 dy = vec2(0.0, (1.0 / max(params.now.size.w, 1.0)));
    float _e92 = depth_at(t_depth, (uv_3 + dx), flipped_2);
    vec3 _e93 = world_at(params.now.inverse_, clamp((uv_3 + dx), vec2(0.0), vec2(1.0)), _e92, from_zero_1);
    vec3 right = (_e93 - _e62);
    float _e106 = depth_at(t_depth, (uv_3 + dy), flipped_2);
    vec3 _e107 = world_at(params.now.inverse_, clamp((uv_3 + dy), vec2(0.0), vec2(1.0)), _e106, from_zero_1);
    vec3 up = (_e107 - _e62);
    vec3 _e114 = facing(cross(right, up), (params.now.eye.xyz - _e62));
    normal = _e114;
    colour = max(own.xyz, vec3(0.0));
    if ((params.spatial.z >= 0.0)) {
        float sigma = max(params.spatial.x, 1e-6);
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e211 = i;
                i = (_e211 + 1);
            }
            loop_init = false;
            int _e135 = i;
            if ((_e135 < 9)) {
            } else {
                break;
            }
            {
                int _e137 = i;
                int x = ((_e137 - 3 * (_e137 / 3)) - 1);
                int _e142 = i;
                int y = ((_e142 / 3) - 1);
                ivec2 c = ivec2((at.x + x), (at.y + y));
                int _e152 = i;
                if ((((((_e152 == 4) || (c.x < 0)) || (c.y < 0)) || (c.x >= wide)) || (c.y >= high))) {
                    continue;
                }
                vec4 tap = texelFetch(t_light, c, 0);
                if (((tap.w <= 0.0) || (tap.w >= 0.99999))) {
                    continue;
                }
                float apart = abs((d - tap.w));
                if ((apart > (sigma * 4.0))) {
                    continue;
                }
                float weight = (exp(((-(apart) * apart) / ((2.0 * sigma) * sigma))) * (((x == 0) || (y == 0)) ? 0.8 : 0.55));
                vec3 _e201 = colour;
                colour = (_e201 + (max(tap.xyz, vec3(0.0)) * weight));
                float _e208 = sum;
                sum = (_e208 + weight);
            }
        }
        vec3 _e213 = colour;
        float _e214 = sum;
        colour = (_e213 / vec3(_e214));
        if ((params.history.x > 0.5)) {
            vec4 clip = (params.before * vec4(_e62, 1.0));
            if ((clip.w > 1e-5)) {
                vec3 ndc = (clip.xyz / vec3(clip.w));
                old_uv = ((ndc.xy * 0.5) + vec2(0.5));
                old_depth = (from_zero_1 ? ndc.z : ((ndc.z * 0.5) + 0.5));
            }
            if ((params.spatial.w > 0.5)) {
                vec2 _e258 = texture_uv(uv_3, flipped_2);
                vec4 v = textureLod(t_velocity, vec2(_e258), 0.0);
                if ((v.z > 0.5)) {
                    moved = true;
                    old_uv = (uv_3 - v.xy);
                }
            }
            vec2 _e267 = old_uv;
            vec2 _e268 = texture_uv(_e267, flipped_2);
            bool _e272 = moved;
            if (((clip.w > 1e-5) || _e272)) {
                local = ((((_e268.x >= 0.0) && (_e268.y >= 0.0)) && (_e268.x < 1.0)) && (_e268.y < 1.0));
            } else {
                local = false;
            }
            bool _e292 = local;
            bool _e293 = moved;
            float _e294 = old_depth;
            float _e297 = old_depth;
            if ((_e292 && (_e293 || ((_e294 >= 0.0) && (_e297 <= 1.0))))) {
                ivec2 c_1 = ivec2(int((_e268.x * params.now.size.x)), int((_e268.y * params.now.size.y)));
                vec4 old = texelFetch(t_before, c_1, 0);
                vec4 old_normal = texelFetch(t_before_normal, c_1, 0);
                bool _e329 = moved;
                float _e331 = old_depth;
                vec3 _e339 = normal;
                if (((((old.w > 0.0) && (old.w < 0.99999)) && (_e329 || (abs((old_normal.w - _e331)) <= params.history.w))) && (dot(_e339, old_normal.xyz) >= params.history.z))) {
                    vec3 _e348 = colour;
                    vec3 far = ((vec3(1.0) + _e348) * params.spatial.y);
                    vec3 _e353 = colour;
                    vec3 _e355 = colour;
                    vec3 _e360 = colour;
                    colour = mix(_e353, clamp(old.xyz, max((_e355 - far), vec3(0.0)), (_e360 + far)), clamp(params.history.y, 0.0, 0.95));
                }
            }
        }
    }
    vec3 _e370 = colour;
    imageStore(t_result, at, vec4(max(_e370, vec3(0.0)), d));
    vec3 _e376 = normal;
    imageStore(t_result_normal, at, vec4(_e376, d));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 8) uniform highp sampler2D t_normals;

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec3 normal = vec3(0.0);
    vec3 colour = vec3(0.0);
    float sum = 1.0;
    int i = 0;
    bool moved = false;
    vec2 old_uv = vec2(0.0);
    float old_depth = 0.0;
    bool local = false;
    Params params = b_params;
    if ((id.x >= params.now.limits.z)) {
        return;
    }
    int wide = int(params.now.size.x);
    int high = int(params.now.size.y);
    int _e17 = int(id.x);
    ivec2 at = ivec2((_e17 - wide * (_e17 / wide)), (int(id.x) / wide));
    vec4 own = texelFetch(t_light, at, 0);
    float d = own.w;
    if (((d >= 0.99999) || (d <= 0.0))) {
        imageStore(t_result, at, vec4(0.0));
        imageStore(t_result_normal, at, vec4(0.0));
        return;
    }
    vec2 uv_3 = ((vec2(float(at.x), float(at.y)) + vec2(0.5)) / params.now.size.xy);
    bool flipped_2 = (params.now.eye.w > 0.5);
    bool from_zero_1 = (params.now.control.w != 0u);
    vec3 _e62 = world_at(params.now.inverse_, uv_3, d, from_zero_1);
    vec2 dx = vec2((1.0 / max(params.now.size.z, 1.0)), 0.0);
    vec2 dy = vec2(0.0, (1.0 / max(params.now.size.w, 1.0)));
    float _e92 = depth_at(t_depth, (uv_3 + dx), flipped_2);
    vec3 _e93 = world_at(params.now.inverse_, clamp((uv_3 + dx), vec2(0.0), vec2(1.0)), _e92, from_zero_1);
    vec3 right = (_e93 - _e62);
    float _e106 = depth_at(t_depth, (uv_3 + dy), flipped_2);
    vec3 _e107 = world_at(params.now.inverse_, clamp((uv_3 + dy), vec2(0.0), vec2(1.0)), _e106, from_zero_1);
    vec3 up = (_e107 - _e62);
    vec3 _e114 = facing(cross(right, up), (params.now.eye.xyz - _e62));
    normal = _e114;
    {
        ivec2 size = ivec2(uvec2(textureSize(t_normals, 0).xy));
        vec2 _e119 = texture_uv(uv_3, flipped_2);
        vec2 there = (_e119 * vec2(float(size.x), float(size.y)));
        vec4 _e145 = texelFetch(t_normals, ivec2(int(clamp(there.x, 0.0, float((size.x - 1)))), int(clamp(there.y, 0.0, float((size.y - 1))))), 0);
        vec3 n_1 = _e145.xyz;
        if ((dot(n_1, n_1) > 0.25)) {
            normal = normalize(n_1);
        }
    }
    colour = max(own.xyz, vec3(0.0));
    if ((params.spatial.z >= 0.0)) {
        float sigma = max(params.spatial.x, 1e-6);
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e245 = i;
                i = (_e245 + 1);
            }
            loop_init = false;
            int _e169 = i;
            if ((_e169 < 9)) {
            } else {
                break;
            }
            {
                int _e171 = i;
                int x = ((_e171 - 3 * (_e171 / 3)) - 1);
                int _e176 = i;
                int y = ((_e176 / 3) - 1);
                ivec2 c = ivec2((at.x + x), (at.y + y));
                int _e186 = i;
                if ((((((_e186 == 4) || (c.x < 0)) || (c.y < 0)) || (c.x >= wide)) || (c.y >= high))) {
                    continue;
                }
                vec4 tap = texelFetch(t_light, c, 0);
                if (((tap.w <= 0.0) || (tap.w >= 0.99999))) {
                    continue;
                }
                float apart = abs((d - tap.w));
                if ((apart > (sigma * 4.0))) {
                    continue;
                }
                float weight = (exp(((-(apart) * apart) / ((2.0 * sigma) * sigma))) * (((x == 0) || (y == 0)) ? 0.8 : 0.55));
                vec3 _e235 = colour;
                colour = (_e235 + (max(tap.xyz, vec3(0.0)) * weight));
                float _e242 = sum;
                sum = (_e242 + weight);
            }
        }
        vec3 _e247 = colour;
        float _e248 = sum;
        colour = (_e247 / vec3(_e248));
        if ((params.history.x > 0.5)) {
            vec4 clip = (params.before * vec4(_e62, 1.0));
            if ((clip.w > 1e-5)) {
                vec3 ndc = (clip.xyz / vec3(clip.w));
                old_uv = ((ndc.xy * 0.5) + vec2(0.5));
                old_depth = (from_zero_1 ? ndc.z : ((ndc.z * 0.5) + 0.5));
            }
            if ((params.spatial.w > 0.5)) {
                vec2 _e292 = texture_uv(uv_3, flipped_2);
                vec4 v = textureLod(t_velocity, vec2(_e292), 0.0);
                if ((v.z > 0.5)) {
                    moved = true;
                    old_uv = (uv_3 - v.xy);
                }
            }
            vec2 _e301 = old_uv;
            vec2 _e302 = texture_uv(_e301, flipped_2);
            bool _e306 = moved;
            if (((clip.w > 1e-5) || _e306)) {
                local = ((((_e302.x >= 0.0) && (_e302.y >= 0.0)) && (_e302.x < 1.0)) && (_e302.y < 1.0));
            } else {
                local = false;
            }
            bool _e326 = local;
            bool _e327 = moved;
            float _e328 = old_depth;
            float _e331 = old_depth;
            if ((_e326 && (_e327 || ((_e328 >= 0.0) && (_e331 <= 1.0))))) {
                ivec2 c_1 = ivec2(int((_e302.x * params.now.size.x)), int((_e302.y * params.now.size.y)));
                vec4 old = texelFetch(t_before, c_1, 0);
                vec4 old_normal = texelFetch(t_before_normal, c_1, 0);
                bool _e363 = moved;
                float _e365 = old_depth;
                vec3 _e373 = normal;
                if (((((old.w > 0.0) && (old.w < 0.99999)) && (_e363 || (abs((old_normal.w - _e365)) <= params.history.w))) && (dot(_e373, old_normal.xyz) >= params.history.z))) {
                    vec3 _e382 = colour;
                    vec3 far = ((vec3(1.0) + _e382) * params.spatial.y);
                    vec3 _e387 = colour;
                    vec3 _e389 = colour;
                    vec3 _e394 = colour;
                    colour = mix(_e387, clamp(old.xyz, max((_e389 - far), vec3(0.0)), (_e394 + far)), clamp(params.history.y, 0.0, 0.95));
                }
            }
        }
    }
    vec3 _e404 = colour;
    imageStore(t_result, at, vec4(max(_e404, vec3(0.0)), d));
    vec3 _e410 = normal;
    imageStore(t_result_normal, at, vec4(_e410, d));
    return;
}

)")};

inline Kernel denoise() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13}), 0, 64, 1, 2, 6};
}

inline Kernel denoiseShaded() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 9}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 14, 7, 8, 9, 10, 11, 12, 15}), 0, 64, 1, 2, 6};
}

} // namespace nemi::compute::luma_denoise
