// Made by tools/fledge/shaders.py from splat_view.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::splat_view {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    float4 right;
    float4 up;
    float4 back;
    float4 origin;
    float4 eye;
    float4 focal;
    float4 depth;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(struct Splat {
    float4 place;
    float4 scale;
    float4 rotation;
    float4 color;
};

)"),
NEMI_MSL_SOURCE(R"(struct Seen {
    float4 a;
    float4 b;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 in_view(Params params, float3 p) {
    return params.right.xyz * p.x + params.up.xyz * p.y + params.back.xyz * p.z + params.origin.xyz;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool chunk_shows(Splat chunk, Params params, uint i) {
    float count = chunk.scale.x;
    float3 c = in_view(params, chunk.rotation.xyz);
    float d = -c.z;
    float r = chunk.rotation.w * max(length(params.right.xyz), max(length(params.up.xyz), length(params.back.xyz)));
    if (d + r <= params.depth.x) {
        return false;
    }
    float2 t = float2(0.5f * params.focal.z / params.focal.x, 0.5f * params.focal.w / params.focal.y);
    if ((abs(c.x) - t.x * d > r * sqrt(1.0f + t.x * t.x)) || (abs(c.y) - t.y * d > r * sqrt(1.0f + t.y * t.y))) {
        return false;
    }
    float wanted = count;
    if (params.depth.w > 0.0f) {
        float pixels = r * params.focal.y / max(d - r, params.depth.x);
        wanted = min(max(ceil(params.depth.w * pixels * pixels), 16.0f), count);
    }
    return float(i & 255u) < wanted;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint to_byte(float v) {
    return uint(floor(clamp(v, 0.0f, 1.0f) * 255.0f + 0.5f));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Splat* splats [[buffer(0)]], const device float* light [[buffer(1)]], device Seen* seen [[buffer(2)]], device uint2* keys [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    keys[i] = uint2(65535u, i);
    seen[i] = Seen{float4(0.0f), float4(0.0f)};
    if ((params.info.w & 2u) != 0u) {
        if (!chunk_shows(splats[params.info.x + (i >> 8)], params, i)) {
            return;
        }
    }
    Splat splat = splats[i];
    float3 at = in_view(params, splat.place.xyz);
    float d = -at.z;
    if (!(d > params.depth.x)) {
        return;
    }
    float4 q = splat.rotation;
    float4 s = splat.scale;
    float3 m0 = float3(1.0f - 2.0f * (q.y * q.y + q.z * q.z), 2.0f * (q.x * q.y - q.w * q.z), 2.0f * (q.x * q.z + q.w * q.y)) * s.xyz;
    float3 m1 = float3(2.0f * (q.x * q.y + q.w * q.z), 1.0f - 2.0f * (q.x * q.x + q.z * q.z), 2.0f * (q.y * q.z - q.w * q.x)) * s.xyz;
    float3 m2 = float3(2.0f * (q.x * q.z - q.w * q.y), 2.0f * (q.y * q.z + q.w * q.x), 1.0f - 2.0f * (q.x * q.x + q.y * q.y)) * s.xyz;
    float3 s0 = float3(dot(m0, m0), dot(m0, m1), dot(m0, m2));
    float3 s1 = float3(s0.y, dot(m1, m1), dot(m1, m2));
    float3 s2 = float3(s0.z, s1.z, dot(m2, m2));
    float2 focal = params.focal.xy;
    float2 size_ = params.focal.zw;
    float2 limit = size_ * (1.3f * 0.5f) / focal;
    float2 c = clamp(at.xy / d, -limit, limit) * d;
    float2 j = focal / d;
    float2 k = focal * c / (d * d);
    float3 t0 = float3(params.right.x, params.up.x, params.back.x) * j.x + float3(params.right.z, params.up.z, params.back.z) * k.x;
    float3 t1 = float3(params.right.y, params.up.y, params.back.y) * j.y + float3(params.right.z, params.up.z, params.back.z) * k.y;
    float3 u0 = float3(dot(t0, s0), dot(t0, s1), dot(t0, s2));
    float3 u1 = float3(dot(t1, s0), dot(t1, s1), dot(t1, s2));
    float ca = dot(u0, t0);
    float cb = dot(u0, t1);
    float cc = dot(u1, t1);
    float own = ca * cc - cb * cb;
    ca += 0.3f;
    cc += 0.3f;
    float det = ca * cc - cb * cb;
    if (!(det > 0.0f)) {
        return;
    }
    float inverse = 1.0f / det;
    float middle = 0.5f * (ca + cc);
    float radius = ceil(3.0f * sqrt(middle + sqrt(max(0.1f, middle * middle - det))));
    float2 center = focal * at.xy / d + size_ * 0.5f;
    if ((((center.x + radius < 0.0f) || (center.x - radius > size_.x)) || (center.y + radius < 0.0f)) || (center.y - radius > size_.y)) {
        return;
    }
    float alpha = splat.place.w;
    if ((params.info.w & 1u) != 0u) {
        alpha *= sqrt(max(own * inverse, 0.0f));
    }
    if (alpha < 1.0f / 255.0f) {
        return;
    }
    float3 v = splat.place.xyz - params.eye.xyz;
    float far = length(v);
    float scale = 0.0f;
    if (far > 0.0f) {
        scale = 1.0f / far;
    }
    v = v * scale;
    float parts[15];
    for (int i_1 = 0; i_1 < 15; i_1++) { parts[i_1] = float(0.0f); }
    uint degree = params.info.y;
    if (degree >= 1u) {
        parts[0] = (-0.48860252f) * v.y;
        parts[1] = 0.48860252f * v.z;
        parts[2] = (-0.48860252f) * v.x;
    }
    float xx = v.x * v.x;
    float yy = v.y * v.y;
    float zz = v.z * v.z;
    if (degree >= 2u) {
        parts[3] = 1.0925485f * v.x * v.y;
        parts[4] = (-1.0925485f) * v.y * v.z;
        parts[5] = 0.31539157f * (2.0f * zz - xx - yy);
        parts[6] = (-1.0925485f) * v.x * v.z;
        parts[7] = 0.54627424f * (xx - yy);
    }
    if (degree >= 3u) {
        parts[8] = (-0.5900436f) * v.y * (3.0f * xx - yy);
        parts[9] = 2.8906114f * v.x * v.y * v.z;
        parts[10] = (-0.4570458f) * v.y * (4.0f * zz - xx - yy);
        parts[11] = 0.37317634f * v.z * (2.0f * zz - 3.0f * xx - 3.0f * yy);
        parts[12] = (-0.4570458f) * v.x * (4.0f * zz - xx - yy);
        parts[13] = 1.4453057f * v.z * (xx - yy);
        parts[14] = (-0.5900436f) * v.x * (xx - 3.0f * yy);
    }
    float3 rgb = splat.color.xyz * 0.2820948f;
    uint first = i * params.info.z;
    for (int n = 0, n_end2 = (int((degree + 1u) * (degree + 1u)) - 1); n < n_end2; n++) {
        uint at_n = first + (uint(n) * 3u);
        rgb = rgb + float3(light[at_n], light[at_n + 1u], light[at_n + 2u]) * parts[n];
    }
    rgb = max(rgb + float3(0.5f), float3(0.0f));
    uint near = 65534u - uint(floor(clamp((d - params.depth.y) * params.depth.z, 0.0f, 1.0f) * 65534.0f + 0.5f));
    uint bytes = ((to_byte(rgb.x) | (to_byte(rgb.y) << 8)) | (to_byte(rgb.z) << 16)) | (to_byte(alpha) << 24);
    keys[i] = uint2(near, i);
    seen[i] = Seen{float4(center, cc * inverse, (-cb) * inverse), float4(ca * inverse, d, radius, as_type<float>(bytes))};
}

)"),
NEMI_MSL_SOURCE(R"(struct Order {
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Seen* seen [[buffer(0)]], const device uint2* keys [[buffer(1)]], device Seen* ordered [[buffer(2)]], constant Order& params [[buffer(8)]]) {
    if (id.x < params.info.x) {
        ordered[id.x] = seen[keys[id.x].y];
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    vec4 right;
    vec4 up;
    vec4 back;
    vec4 origin;
    vec4 eye;
    vec4 focal;
    vec4 depth;
    uvec4 info;
};
struct Splat {
    vec4 place;
    vec4 scale;
    vec4 rotation;
    vec4 color;
};
struct Seen {
    vec4 a;
    vec4 b;
};
layout(std430, binding = 0) readonly buffer Block0 { Splat b_splats[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { float b_light[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { Seen b_seen[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uvec2 b_keys[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(vec3 in_view(Params params, vec3 p) {
    return ((((params.right.xyz * p.x) + (params.up.xyz * p.y)) + (params.back.xyz * p.z)) + params.origin.xyz);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool chunk_shows(Splat chunk, Params params_1, uint i) {
    bool local = false;
    float wanted = 0.0;
    float count = chunk.scale.x;
    vec3 _e7 = in_view(params_1, chunk.rotation.xyz);
    float d = -(_e7.z);
    float r = (chunk.rotation.w * max(length(params_1.right.xyz), max(length(params_1.up.xyz), length(params_1.back.xyz))));
    if (((d + r) <= params_1.depth.x)) {
        return false;
    }
    vec2 t = vec2(((0.5 * params_1.focal.z) / params_1.focal.x), ((0.5 * params_1.focal.w) / params_1.focal.y));
    if (!(((abs(_e7.x) - (t.x * d)) > (r * sqrt((1.0 + (t.x * t.x))))))) {
        local = ((abs(_e7.y) - (t.y * d)) > (r * sqrt((1.0 + (t.y * t.y)))));
    } else {
        local = true;
    }
    bool _e74 = local;
    if (_e74) {
        return false;
    }
    wanted = count;
    if ((params_1.depth.w > 0.0)) {
        float pixels = ((r * params_1.focal.y) / max((d - r), params_1.depth.x));
        wanted = min(max(ceil(((params_1.depth.w * pixels) * pixels)), 16.0), count);
    }
    float _e100 = wanted;
    return (float((i & 255u)) < _e100);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint to_byte(float v_1) {
    return uint(floor(((clamp(v_1, 0.0, 1.0) * 255.0) + 0.5)));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    float ca = 0.0;
    float cc = 0.0;
    float alpha = 0.0;
    vec3 v = vec3(0.0);
    float scale = 0.0;
    float parts[15] = float[15](0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    vec3 rgb = vec3(0.0);
    int n = 0;
    Params params_2 = b_params;
    uint i_1 = id.x;
    if ((i_1 >= params_2.info.x)) {
        return;
    }
    b_keys[i_1] = uvec2(65535u, i_1);
    b_seen[i_1] = Seen(vec4(0.0), vec4(0.0));
    if (((params_2.info.w & 2u) != 0u)) {
        Splat _e31 = b_splats[(params_2.info.x + (i_1 >> 8u))];
        bool _e32 = chunk_shows(_e31, params_2, i_1);
        if (!(_e32)) {
            return;
        }
    }
    Splat splat = b_splats[i_1];
    vec3 _e39 = in_view(params_2, splat.place.xyz);
    float d_1 = -(_e39.z);
    if (!((d_1 > params_2.depth.x))) {
        return;
    }
    vec4 q = splat.rotation;
    vec4 s = splat.scale;
    vec3 m0_ = (vec3((1.0 - (2.0 * ((q.y * q.y) + (q.z * q.z)))), (2.0 * ((q.x * q.y) - (q.w * q.z))), (2.0 * ((q.x * q.z) + (q.w * q.y)))) * s.xyz);
    vec3 m1_ = (vec3((2.0 * ((q.x * q.y) + (q.w * q.z))), (1.0 - (2.0 * ((q.x * q.x) + (q.z * q.z)))), (2.0 * ((q.y * q.z) - (q.w * q.x)))) * s.xyz);
    vec3 m2_ = (vec3((2.0 * ((q.x * q.z) - (q.w * q.y))), (2.0 * ((q.y * q.z) + (q.w * q.x))), (1.0 - (2.0 * ((q.x * q.x) + (q.y * q.y))))) * s.xyz);
    vec3 s0_ = vec3(dot(m0_, m0_), dot(m0_, m1_), dot(m0_, m2_));
    vec3 s1_ = vec3(s0_.y, dot(m1_, m1_), dot(m1_, m2_));
    vec3 s2_ = vec3(s0_.z, s1_.z, dot(m2_, m2_));
    vec2 focal = params_2.focal.xy;
    vec2 size = params_2.focal.zw;
    vec2 limit = ((size * 0.65) / focal);
    vec2 c = (clamp((_e39.xy / vec2(d_1)), -(limit), limit) * d_1);
    vec2 j = (focal / vec2(d_1));
    vec2 k = ((focal * c) / vec2((d_1 * d_1)));
    vec3 t0_ = ((vec3(params_2.right.x, params_2.up.x, params_2.back.x) * j.x) + (vec3(params_2.right.z, params_2.up.z, params_2.back.z) * k.x));
    vec3 t1_ = ((vec3(params_2.right.y, params_2.up.y, params_2.back.y) * j.y) + (vec3(params_2.right.z, params_2.up.z, params_2.back.z) * k.y));
    vec3 u0_ = vec3(dot(t0_, s0_), dot(t0_, s1_), dot(t0_, s2_));
    vec3 u1_ = vec3(dot(t1_, s0_), dot(t1_, s1_), dot(t1_, s2_));
    ca = dot(u0_, t0_);
    float cb = dot(u0_, t1_);
    cc = dot(u1_, t1_);
    float _e226 = ca;
    float _e227 = cc;
    float own = ((_e226 * _e227) - (cb * cb));
    float _e231 = ca;
    ca = (_e231 + 0.3);
    float _e234 = cc;
    cc = (_e234 + 0.3);
    float _e237 = ca;
    float _e238 = cc;
    float det = ((_e237 * _e238) - (cb * cb));
    if (!((det > 0.0))) {
        return;
    }
    float inverse_ = (1.0 / det);
    float _e247 = ca;
    float _e248 = cc;
    float middle = (0.5 * (_e247 + _e248));
    float radius = ceil((3.0 * sqrt((middle + sqrt(max(0.1, ((middle * middle) - det)))))));
    vec2 center = (((focal * _e39.xy) / vec2(d_1)) + (size * 0.5));
    if ((((((center.x + radius) < 0.0) || ((center.x - radius) > size.x)) || ((center.y + radius) < 0.0)) || ((center.y - radius) > size.y))) {
        return;
    }
    alpha = splat.place.w;
    if (((params_2.info.w & 1u) != 0u)) {
        float _e297 = alpha;
        alpha = (_e297 * sqrt(max((own * inverse_), 0.0)));
    }
    float _e303 = alpha;
    if ((_e303 < 0.003921569)) {
        return;
    }
    v = (splat.place.xyz - params_2.eye.xyz);
    vec3 _e312 = v;
    float far = length(_e312);
    if ((far > 0.0)) {
        scale = (1.0 / far);
    }
    vec3 _e320 = v;
    float _e321 = scale;
    v = (_e320 * _e321);
    uint degree = params_2.info.y;
    if ((degree >= 1u)) {
        float _e346 = v.y;
        parts[0] = (-0.48860252 * _e346);
        float _e351 = v.z;
        parts[1] = (0.48860252 * _e351);
        float _e356 = v.x;
        parts[2] = (-0.48860252 * _e356);
    }
    float _e360 = v.x;
    float _e362 = v.x;
    float xx = (_e360 * _e362);
    float _e365 = v.y;
    float _e367 = v.y;
    float yy = (_e365 * _e367);
    float _e370 = v.z;
    float _e372 = v.z;
    float zz = (_e370 * _e372);
    if ((degree >= 2u)) {
        float _e378 = v.x;
        float _e382 = v.y;
        parts[3] = ((1.0925485 * _e378) * _e382);
        float _e386 = v.y;
        float _e390 = v.z;
        parts[4] = ((-1.0925485 * _e386) * _e390);
        parts[5] = (0.31539157 * (((2.0 * zz) - xx) - yy));
        float _e401 = v.x;
        float _e405 = v.z;
        parts[6] = ((-1.0925485 * _e401) * _e405);
        parts[7] = (0.54627424 * (xx - yy));
    }
    if ((degree >= 3u)) {
        float _e415 = v.y;
        parts[8] = ((-0.5900436 * _e415) * ((3.0 * xx) - yy));
        float _e424 = v.x;
        float _e428 = v.y;
        float _e431 = v.z;
        parts[9] = (((2.8906114 * _e424) * _e428) * _e431);
        float _e435 = v.y;
        parts[10] = ((-0.4570458 * _e435) * (((4.0 * zz) - xx) - yy));
        float _e445 = v.z;
        parts[11] = ((0.37317634 * _e445) * (((2.0 * zz) - (3.0 * xx)) - (3.0 * yy)));
        float _e459 = v.x;
        parts[12] = ((-0.4570458 * _e459) * (((4.0 * zz) - xx) - yy));
        float _e469 = v.z;
        parts[13] = ((1.4453057 * _e469) * (xx - yy));
        float _e476 = v.x;
        parts[14] = ((-0.5900436 * _e476) * (xx - (3.0 * yy)));
    }
    rgb = (splat.color.xyz * 0.2820948);
    uint first = (i_1 * params_2.info.z);
    int n_end2_ = (int(((degree + 1u) * (degree + 1u))) - 1);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e529 = n;
            n = (_e529 + 1);
        }
        loop_init = false;
        int _e501 = n;
        if ((_e501 < n_end2_)) {
        } else {
            break;
        }
        {
            int _e503 = n;
            uint at_n = (first + (uint(_e503) * 3u));
            vec3 _e508 = rgb;
            float _e511 = b_light[at_n];
            float _e516 = b_light[(at_n + 1u)];
            float _e521 = b_light[(at_n + 2u)];
            int _e523 = n;
            float _e525 = parts[_e523];
            rgb = (_e508 + (vec3(_e511, _e516, _e521) * _e525));
        }
    }
    vec3 _e531 = rgb;
    rgb = max((_e531 + vec3(0.5)), vec3(0.0));
    uint near = (65534u - uint(floor(((clamp(((d_1 - params_2.depth.y) * params_2.depth.z), 0.0, 1.0) * 65534.0) + 0.5))));
    float _e556 = rgb.x;
    uint _e557 = to_byte(_e556);
    float _e559 = rgb.y;
    uint _e560 = to_byte(_e559);
    float _e565 = rgb.z;
    uint _e566 = to_byte(_e565);
    float _e570 = alpha;
    uint _e571 = to_byte(_e570);
    uint bytes = (((_e557 | (_e560 << 8u)) | (_e566 << 16u)) | (_e571 << 24u));
    b_keys[i_1] = uvec2(near, i_1);
    float _e580 = cc;
    float _e585 = ca;
    b_seen[i_1] = Seen(vec4(center, (_e580 * inverse_), (-(cb) * inverse_)), vec4((_e585 * inverse_), d_1, radius, uintBitsToFloat(bytes)));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Seen {
    vec4 a;
    vec4 b;
};
struct Order {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { Seen b_seen[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec2 b_keys[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { Seen b_ordered[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Order b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint _e5 = b_params.info.x;
    if ((id_1.x < _e5)) {
        uint _e15 = b_keys[id_1.x].y;
        Seen _e17 = b_seen[_e15];
        b_ordered[id_1.x] = _e17;
        return;
    } else {
        return;
    }
}

)")};

inline Kernel projectSplats() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}), 4};
}

inline Kernel putInOrder() {
    return {joined(kMetal, {0, 3, 8, 9}),
            joined(kGlsl, {0, 10, 11, 12, 13, 14}), 3};
}

} // namespace nemi::compute::splat_view
