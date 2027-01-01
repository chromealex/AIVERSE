// Made by tools/fledge/shaders.py from rt_denoise.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::rt_denoise {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    float4x4 from_clip;
    float4x4 to_clip_before;
    float4x4 from_clip_before;
    float4 eye;
    float4 eye_before;
    float4 size_;
    float4 sums;
    float4 reach;
    float4 limits;
    float4 box;
};

)"),
NEMI_MSL_SOURCE(R"(struct Past {
    float4 color;
    float4 moments;
    float weight;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_outside(int2 q, int2 size_) {
    return (((q.x < 0) || (q.y < 0)) || (q.x >= size_.x)) || (q.y >= size_.y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int2 in_scene(int2 p, float4 size_) {
    return clamp(int2(int2((float2(float2(p)) + float2(0.5f)) * size_.zw / size_.xy)), int2(0), int2(int2(size_.zw)) - int2(1));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 ray(int2 pixel, float2 size_, float4x4 from_clip, float3 eye, float flip, float zero_to_one) {
    float2 at = (float2(float2(pixel)) + float2(0.5f)) / size_;
    if (flip > 0.5f) {
        at.y = 1.0f - at.y;
    }
    float4 h = from_clip * float4(at * 2.0f - float2(1.0f), select(0.0f, 0.5f, zero_to_one > 0.5f), 1.0f);
    return normalize(h.xyz / h.w - eye);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 ray_now(int2 p, Params u) {
    return ray(p, u.size_.zw, u.from_clip, u.eye.xyz, u.eye.w, u.sums.x);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 normal_of(float2 e) {
    float z = 1.0f - abs(e.x) - abs(e.y);
    float t = max(-z, 0.0f);
    return normalize(float3(e.x + select(t, -t, e.x >= 0.0f), e.y + select(t, -t, e.y >= 0.0f), z));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 split(float3 c) {
    return float3(0.25f * c.x + 0.5f * c.y + 0.25f * c.z, 0.5f * c.x - 0.5f * c.z, (-0.25f) * c.x + 0.5f * c.y - 0.25f * c.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float luma(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 in_reflections(float2 at, float4 size_) {
    float2 r = size_.zw / size_.xy;
    return (at - float2(0.5f) - floor(r * 0.5f)) / r;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float part(int i, int j, float2 at) {
    return select(at.x, 1.0f - at.x, i == 0) * select(at.y, 1.0f - at.y, j == 0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 joined(float3 y) {
    return float3(y.x + y.y - y.z, y.x + y.z, y.x - y.y - y.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 into_box(float3 h, float3 middle, float3 half_size) {
    float3 d = h - middle;
    float3 u = abs(d) / max(half_size, float3(1e-5f));
    float m = max(u.x, max(u.y, u.z));
    if (m > 1.0f) {
        return middle + d / m;
    }
    return h;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 on_octahedron(float3 normal) {
    float3 n = normal / max(abs(normal.x) + abs(normal.y) + abs(normal.z), 1e-6f);
    if (n.z >= 0.0f) {
        return n.xy;
    }
    return float2((1.0f - abs(n.y)) * select(-1.0f, 1.0f, n.x >= 0.0f), (1.0f - abs(n.x)) * select(-1.0f, 1.0f, n.y >= 0.0f));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> colors [[texture(0)]], texture2d<float, access::write> moments [[texture(1)]], texture2d<float, access::write> geometry [[texture(2)]], texture2d<float, access::write> variance [[texture(3)]], texture2d<float> reflection [[texture(4)]], texture2d<float> about [[texture(5)]], texture2d<float> surface [[texture(6)]], texture2d<float> colors_before [[texture(7)]], texture2d<float> moments_before [[texture(8)]], texture2d<float> geometry_before [[texture(9)]], constant Params& u [[buffer(8)]]) {
    int2 p = int2(int2(id.xy));
    int2 low = int2(int2(u.size_.xy));
    if (is_outside(p, low)) {
        return;
    }
    float4 zero = float4(0.0f);
    float4 info = about.read(uint2(p));
    if (info.z <= 0.0f) {
        colors.write(zero, uint2(p));
        moments.write(zero, uint2(p));
        geometry.write(zero, uint2(p));
        variance.write(zero, uint2(p));
        return;
    }
    float rough = info.y;
    float far = info.z;
    int2 source = in_scene(p, u.size_);
    float3 way = ray_now(source, u);
    float3 position = u.eye.xyz + way * far;
    float3 n = normal_of(surface.read(uint2(source)).xy);
    if (dot(n, way) > 0.0f) {
        n = -n;
    }
    float3 sum = float3(0.0f);
    float3 squares = float3(0.0f);
    float least = 1.0f;
    float most = 0.0f;
    float luma_sum = 0.0f;
    float luma_squares = 0.0f;
    float count = 0.0f;
    float hit_sum = 0.0f;
    float hits = 0.0f;
    float brightest = 0.0f;
    float second = 0.0f;
    for (int y = (-1), y_end1 = 2; y < y_end1; y++) {
        for (int x = (-1), x_end2 = 2; x < x_end2; x++) {
            if ((x == 0) && (y == 0)) {
                continue;
            }
            int2 q = clamp(p + int2(x, y), int2(0), low - int2(1));
            float4 its = about.read(uint2(q));
            if (its.z <= 0.0f) {
                continue;
            }
            if (its.x > 0.0f) {
                hit_sum += its.x;
                hits += 1.0f;
            }
            float4 c = reflection.read(uint2(q));
            float3 color = c.xyz * c.w;
            float3 s = split(color);
            sum = sum + s;
            squares = squares + s * s;
            least = min(least, c.w);
            most = max(most, c.w);
            float l = luma(color);
            luma_sum += l;
            luma_squares += l * l;
            count += 1.0f;
            if (l > brightest) {
                second = brightest;
                brightest = l;
            } else if (l > second) {
                second = l;
            }
        }
    }
    float4 sample_ = reflection.read(uint2(p));
    float4 now = float4(sample_.xyz * sample_.w, sample_.w);
    float bright = luma(now.xyz);
    bool is_mirror = rough < u.reach.z;
    if (((u.sums.z > 0.0f) && (count > 0.0f)) && (!is_mirror)) {
        float limit = max(u.sums.z * luma_sum / count, second) + 0.0001f;
        if (bright > limit) {
            now = float4(now.xyz * (limit / bright), now.w);
            bright = limit;
        }
    }
    float3 own = split(now.xyz);
    sum = sum + own;
    squares = squares + own * own;
    least = min(least, now.w);
    most = max(most, now.w);
    count += 1.0f;
    luma_sum += bright;
    luma_squares += bright * bright;
    float3 mean = sum / count;
    float3 deviation = sqrt(max(squares / count - mean * mean, float3(0.0f)));
    float luma_mean = luma_sum / count;
    float around = max(luma_squares / count - luma_mean * luma_mean, 0.0f);
    float pixel_size = length(ray_now(source + int2(1, 0), u) - way) * far * (u.size_.z / u.size_.x);
    float off_plane = 0.01f + 0.01f * far;
    if (info.x > 0.0f) {
        hit_sum += info.x;
        hits += 1.0f;
    }
    float hit = 0.0f;
    if (hits > 0.0f) {
        hit = hit_sum / hits;
    }
    Past on_surface = Past{zero, zero, 0.0f};
    Past behind = on_surface;
    if ((u.eye_before.w > 0.5f) && (u.sums.w > 0.5f)) {
        for (int k = 0, k_end3 = 2; k < k_end3; k++) {
            if ((k == 1) && (!((hit > 0.0f) && (rough < 0.7f)))) {
                break;
            }
            float3 point = position;
            if (k == 1) {
                point = position + way * hit;
            }
            float4 clip = u.to_clip_before * float4(point, 1.0f);
            if (clip.w <= 1e-5f) {
                continue;
            }
            float2 uv = clip.xy / clip.w * 0.5f + float2(0.5f);
            if (u.eye.w > 0.5f) {
                uv.y = 1.0f - uv.y;
            }
            if ((((uv.x < 0.0f) || (uv.y < 0.0f)) || (uv.x > 1.0f)) || (uv.y > 1.0f)) {
                continue;
            }
            float2 at = in_reflections(uv * u.size_.zw, u.size_);
            float2 base = floor(at);
            float2 rest = at - base;
            Past past = Past{zero, zero, 0.0f};
            for (int j = 0, j_end4 = 2; j < j_end4; j++) {
                for (int i = 0, i_end5 = 2; i < i_end5; i++) {
                    int2 t = int2(int2(base)) + int2(i, j);
                    if (is_outside(t, low)) {
                        continue;
                    }
                    float w = part(i, j, rest);
                    if (w <= 0.0001f) {
                        continue;
                    }
                    float4 g = geometry_before.read(uint2(t));
                    if (((g.w <= 0.0f) || (dot(normal_of(g.xy), n) < 0.9f)) || (abs(g.z - rough) > 0.1f)) {
                        continue;
                    }
                    float3 there = u.eye_before.xyz + ray(in_scene(t, u.size_), u.size_.zw, u.from_clip_before, u.eye_before.xyz, u.eye.w, u.sums.x) * g.w;
                    if (abs(dot(there - position, n)) > off_plane) {
                        continue;
                    }
                    if ((k == 0) && (length(there - position) > 3.0f * pixel_size + off_plane)) {
                        continue;
                    }
                    past.color = past.color + colors_before.read(uint2(t)) * w;
                    past.moments = past.moments + moments_before.read(uint2(t)) * w;
                    past.weight += w;
                }
            }
            if (past.weight < 0.05f) {
                continue;
            }
            past.color = past.color / past.weight;
            past.moments = past.moments / past.weight;
            if (k == 0) {
                on_surface = past;
            } else {
                behind = past;
            }
        }
    }
    float4 color = now;
    float4 told = float4(bright, bright * bright, 1.0f, hit);
    if ((on_surface.weight > 0.0f) || (behind.weight > 0.0f)) {
        float by_point = 0.0f;
        if (behind.weight > 0.0f) {
            by_point = 1.0f;
            if (on_surface.weight > 0.0f) {
                by_point = 1.0f - smoothstep(0.5f, 0.7f, rough);
            }
        }
        float4 old = mix(on_surface.color, behind.color, by_point);
        float4 old_told = mix(on_surface.moments, behind.moments, by_point);
        float longest = 1.0f;
        if (!is_mirror) {
            longest = max(1.0f, mix(min(4.0f, u.sums.y), u.sums.y, smoothstep(u.reach.z, 0.2f, rough)));
        }
        float frames = min(old_told.z + 1.0f, longest);
        float4 kept = float4(joined(into_box(split(old.xyz), mean, deviation * u.box.x + float3(0.0001f))), clamp(old.w, least, most));
        float part_now = 1.0f / frames;
        color = mix(kept, now, part_now);
        float part_told = max(part_now, 0.1f);
        float distance_ = old_told.w;
        if (hit > 0.0f) {
            distance_ = hit;
            if (old_told.w > 0.0f) {
                distance_ = mix(old_told.w, hit, part_told);
            }
        }
        told = float4(mix(old_told.xy, float2(bright, bright * bright), part_told), frames, distance_);
    }
    colors.write(max(color, zero), uint2(p));
    moments.write(told, uint2(p));
    geometry.write(float4(on_octahedron(n), rough, far), uint2(p));
    variance.write(float4(select(max(told.y - told.x * told.x, 0.0f), around, told.z < 4.0f), 0.0f, 0.0f, 0.0f), uint2(p));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float share(int i) {
    return select(select(0.0625f, 0.25f, (i == 1) || (i == (-1))), 0.375f, i == 0);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> colors [[texture(0)]], texture2d<float, access::write> variance [[texture(1)]], texture2d<float> colors_in [[texture(2)]], texture2d<float> variance_in [[texture(3)]], texture2d<float> geometry [[texture(4)]], texture2d<float> moments [[texture(5)]], constant Params& u [[buffer(8)]]) {
    int2 p = int2(int2(id.xy));
    int2 low = int2(int2(u.size_.xy));
    if (is_outside(p, low)) {
        return;
    }
    float4 c = colors_in.read(uint2(p));
    float4 v = variance_in.read(uint2(p));
    float4 g = geometry.read(uint2(p));
    float rough = g.z;
    float far = g.w;
    if ((far <= 0.0f) || (rough < u.reach.z)) {
        colors.write(c, uint2(p));
        variance.write(v, uint2(p));
        return;
    }
    float3 n = normal_of(g.xy);
    int2 source = in_scene(p, u.size_);
    float3 way = ray_now(source, u);
    float3 position = u.eye.xyz + way * far;
    float4 told = moments.read(uint2(p));
    float hit = select(0.5f * far, told.w, told.w > 0.0f);
    float angle = length(ray_now(source + int2(1, 0), u) - way) * (u.size_.z / u.size_.x);
    float a = rough * rough;
    float spread = a / sqrt(max(1.0f - a * a, 0.01f));
    float radius = min(max(hit * spread / max(far * angle, 1e-6f), select(1.0f, 3.0f, told.z < 4.0f)), u.reach.w);
    float step_ = u.reach.x;
    if (step_ > radius) {
        colors.write(c, uint2(p));
        variance.write(v, uint2(p));
        return;
    }
    float smooth_variance = 0.0f;
    for (int y = (-1), y_end1 = 2; y < y_end1; y++) {
        for (int x = (-1), x_end2 = 2; x < x_end2; x++) {
            int2 q = clamp(p + int2(x, y), int2(0), low - int2(1));
            smooth_variance += select(0.25f, 0.5f, x == 0) * select(0.25f, 0.5f, y == 0) * variance_in.read(uint2(q)).x;
        }
    }
    float bright = luma(c.xyz);
    float bright_limit = u.limits.x * sqrt(max(smooth_variance, 0.0f)) + 0.0001f;
    float off_plane = u.limits.z * (0.01f + 0.01f * far);
    float falloff = 1.0f / (2.0f * radius * radius);
    int stride = int(step_ + 0.5f);
    float4 sum = float4(0.0f);
    float weights = 0.0f;
    float variances = 0.0f;
    for (int j = (-2), j_end3 = 3; j < j_end3; j++) {
        for (int i = (-2), i_end4 = 3; i < i_end4; i++) {
            int2 q = p + int2(i, j) * stride;
            if (is_outside(q, low)) {
                continue;
            }
            float4 its = geometry.read(uint2(q));
            if (its.w <= 0.0f) {
                continue;
            }
            float4 color = colors_in.read(uint2(q));
            float w = share(i) * share(j);
            if ((i != 0) || (j != 0)) {
                float3 there = u.eye.xyz + ray_now(in_scene(q, u.size_), u) * its.w;
                w *= exp((-float(i * i + j * j)) * step_ * step_ * falloff);
                w *= powr(max(dot(n, normal_of(its.xy)), 0.0f), u.limits.y);
                w *= exp((-abs(dot(there - position, n))) / off_plane);
                w *= exp((-abs(its.z - rough)) / u.limits.w);
                w *= exp((-abs(luma(color.xyz) - bright)) / bright_limit);
            }
            sum = sum + color * w;
            weights += w;
            variances += w * w * variance_in.read(uint2(q)).x;
        }
    }
    colors.write(sum / max(weights, 1e-6f), uint2(p));
    variance.write(float4(variances / max(weights * weights, 1e-12f), 0.0f, 0.0f, 0.0f), uint2(p));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> result [[texture(0)]], texture2d<float> colors [[texture(1)]], texture2d<float> geometry [[texture(2)]], texture2d<float> depths [[texture(3)]], texture2d<float> surface [[texture(4)]], constant Params& u [[buffer(8)]]) {
    int2 p = int2(int2(id.xy));
    if (is_outside(p, int2(int2(u.size_.zw)))) {
        return;
    }
    int2 low = int2(int2(u.size_.xy));
    float depth = depths.read(uint2(p)).x;
    float4 g = surface.read(uint2(p));
    float rough = g.z;
    if (((depth >= 0.99999f) || (rough <= 0.02f)) || (rough > u.reach.y)) {
        result.write(float4(0.0f), uint2(p));
        return;
    }
    float2 screen = (float2(float2(p)) + float2(0.5f)) / u.size_.zw;
    if (u.eye.w > 0.5f) {
        screen.y = 1.0f - screen.y;
    }
    float4 h = u.from_clip * float4(screen * 2.0f - float2(1.0f), select(depth * 2.0f - 1.0f, depth, u.sums.x > 0.5f), 1.0f);
    float3 position = h.xyz / h.w;
    float3 n = normal_of(g.xy);
    if (dot(n, u.eye.xyz - position) < 0.0f) {
        n = -n;
    }
    float off_plane = 0.01f + 0.01f * length(position - u.eye.xyz);
    float2 at = in_reflections(float2(float2(p)) + float2(0.5f), u.size_);
    float2 base = floor(at);
    float2 rest = at - base;
    float4 sum = float4(0.0f);
    float weights = 0.0f;
    float4 best = float4(0.0f);
    float best_weight = 0.0f;
    for (int j = (-1), j_end1 = 3; j < j_end1; j++) {
        for (int i = (-1), i_end2 = 3; i < i_end2; i++) {
            int2 t = clamp(int2(int2(base)) + int2(i, j), int2(0), low - int2(1));
            float4 its = geometry.read(uint2(t));
            if (its.w <= 0.0f) {
                continue;
            }
            float3 there = u.eye.xyz + ray_now(in_scene(t, u.size_), u) * its.w;
            float like = exp((-abs(dot(there - position, n))) / off_plane) * powr(max(dot(n, normal_of(its.xy)), 0.0f), 16.0f) * exp((-abs(its.z - rough)) / 0.1f);
            float4 c = colors.read(uint2(t));
            if ((((i >= 0) && (i <= 1)) && (j >= 0)) && (j <= 1)) {
                float w = part(i, j, rest) * like;
                sum = sum + c * w;
                weights += w;
            }
            if (like > best_weight) {
                best_weight = like;
                best = c;
            }
        }
    }
    float4 color = float4(0.0f);
    if (weights > 0.05f) {
        color = sum / weights;
    } else if (best_weight > 0.05f) {
        color = best;
    }
    result.write(color, uint2(p));
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    mat4x4 from_clip;
    mat4x4 to_clip_before;
    mat4x4 from_clip_before;
    vec4 eye;
    vec4 eye_before;
    vec4 size;
    vec4 sums;
    vec4 reach;
    vec4 limits;
    vec4 box;
};
struct Past {
    vec4 color;
    vec4 moments;
    float weight;
};
layout(binding = 0,rgba16f) writeonly uniform highp image2D t_colors;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 1,rgba32f) writeonly uniform highp image2D t_moments;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 2,rgba32f) writeonly uniform highp image2D t_geometry;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 3,rgba32f) writeonly uniform highp image2D t_variance;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_reflection;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 5) uniform highp sampler2D t_about;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 6) uniform highp sampler2D t_surface;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 7) uniform highp sampler2D t_colors_before;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 8) uniform highp sampler2D t_moments_before;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 9) uniform highp sampler2D t_geometry_before;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Params b_u; };

)"),
NEMI_COMPUTE_GLSL(R"(bool is_outside(ivec2 q, ivec2 size) {
    return ((((q.x < 0) || (q.y < 0)) || (q.x >= size.x)) || (q.y >= size.y));
}

)"),
NEMI_COMPUTE_GLSL(R"(ivec2 in_scene(ivec2 p, vec4 size_1) {
    return min(max(ivec2(ivec2((((vec2(vec2(p)) + vec2(0.5)) * size_1.zw) / size_1.xy))), ivec2(0)), (ivec2(ivec2(size_1.zw)) - ivec2(1)));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 ray(ivec2 pixel, vec2 size_2, mat4x4 from_clip, vec3 eye, float flip, float zero_to_one) {
    vec2 at = vec2(0.0);
    at = ((vec2(vec2(pixel)) + vec2(0.5)) / size_2);
    if ((flip > 0.5)) {
        float _e17 = at.y;
        at.y = (1.0 - _e17);
    }
    vec2 _e20 = at;
    vec4 h_1 = (from_clip * vec4(((_e20 * 2.0) - vec2(1.0)), ((zero_to_one > 0.5) ? 0.5 : 0.0), 1.0));
    return normalize(((h_1.xyz / vec3(h_1.w)) - eye));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 ray_now(ivec2 p_1, Params u) {
    vec3 _e11 = ray(p_1, u.size.zw, u.from_clip, u.eye.xyz, u.eye.w, u.sums.x);
    return _e11;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 normal_of(vec2 e) {
    float z = ((1.0 - abs(e.x)) - abs(e.y));
    float t = max(-(z), 0.0);
    return normalize(vec3((e.x + ((e.x >= 0.0) ? -(t) : t)), (e.y + ((e.y >= 0.0) ? -(t) : t)), z));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 split(vec3 c) {
    return vec3((((0.25 * c.x) + (0.5 * c.y)) + (0.25 * c.z)), ((0.5 * c.x) - (0.5 * c.z)), (((-0.25 * c.x) + (0.5 * c.y)) - (0.25 * c.z)));
}

)"),
NEMI_COMPUTE_GLSL(R"(float luma(vec3 c_1) {
    return dot(c_1, vec3(0.2126, 0.7152, 0.0722));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 in_reflections(vec2 at_1, vec4 size_3) {
    vec2 r = (size_3.zw / size_3.xy);
    return (((at_1 - vec2(0.5)) - floor((r * 0.5))) / r);
}

)"),
NEMI_COMPUTE_GLSL(R"(float part(int i_3, int j_3, vec2 at_2) {
    return (((i_3 == 0) ? (1.0 - at_2.x) : at_2.x) * ((j_3 == 0) ? (1.0 - at_2.y) : at_2.y));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 into_box(vec3 h, vec3 middle, vec3 half_size) {
    vec3 d = (h - middle);
    vec3 u_1 = (abs(d) / max(half_size, vec3(1e-5)));
    float m = max(u_1.x, max(u_1.y, u_1.z));
    if ((m > 1.0)) {
        return (middle + (d / vec3(m)));
    }
    return h;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 on_octahedron(vec3 normal) {
    vec3 n_2 = (normal / vec3(max(((abs(normal.x) + abs(normal.y)) + abs(normal.z)), 1e-6)));
    if ((n_2.z >= 0.0)) {
        return n_2.xy;
    }
    return vec2(((1.0 - abs(n_2.y)) * ((n_2.x >= 0.0) ? 1.0 : -1.0)), ((1.0 - abs(n_2.x)) * ((n_2.y >= 0.0) ? 1.0 : -1.0)));
}

)"),
NEMI_COMPUTE_GLSL((R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec3 n = vec3(0.0);
    vec3 sum = vec3(0.0);
    vec3 squares = vec3(0.0);
    float least = 1.0;
    float most = 0.0;
    float luma_sum = 0.0;
    float luma_squares = 0.0;
    float count = 0.0;
    float hit_sum = 0.0;
    float hits = 0.0;
    float brightest = 0.0;
    float second = 0.0;
    int y = -1;
    int x = 0;
    vec4 now = vec4(0.0);
    float bright = 0.0;
    float hit = 0.0;
    Past on_surface = Past(vec4(0.0), vec4(0.0), 0.0);
    Past behind = Past(vec4(0.0), vec4(0.0), 0.0);
    int k = 0;
    vec3 point = vec3(0.0);
    vec2 uv = vec2(0.0);
    Past past = Past(vec4(0.0), vec4(0.0), 0.0);
    int j = 0;
    int i = 0;
    bool local = false;
    vec4 color = vec4(0.0);
    vec4 told = vec4(0.0);
    float by_point = 0.0;
    float longest = 1.0;
    float distance_ = 0.0;
    Params u_2 = b_u;
    ivec2 p_2 = ivec2(ivec2(id.xy));
    ivec2 low = ivec2(ivec2(u_2.size.xy));
    bool _e10 = is_outside(p_2, low);
    if (_e10) {
        return;
    }
    vec4 zero = vec4(0.0);
    vec4 info = texelFetch(t_about, p_2, 0);
    if ((info.z <= 0.0)) {
        imageStore(t_colors, p_2, zero);
        imageStore(t_moments, p_2, zero);
        imageStore(t_geometry, p_2, zero);
        imageStore(t_variance, p_2, zero);
        return;
    }
    float rough = info.y;
    float far = info.z;
    ivec2 _e26 = in_scene(p_2, u_2.size);
    vec3 _e27 = ray_now(_e26, u_2);
    vec3 position = (u_2.eye.xyz + (_e27 * far));
    vec4 _e34 = texelFetch(t_surface, _e26, 0);
    vec3 _e36 = normal_of(_e34.xy);
    n = _e36;
    vec3 _e38 = n;
    if ((dot(_e38, _e27) > 0.0)) {
        vec3 _e42 = n;
        n = -(_e42);
    }
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e146 = y;
            y = (_e146 + 1);
        }
        loop_init = false;
        int _e71 = y;
        if ((_e71 < 2)) {
        } else {
            break;
        }
        {
            x = -1;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e143 = x;
                    x = (_e143 + 1);
                }
                loop_init_1 = false;
                int _e76 = x;
                if ((_e76 < 2)) {
                } else {
                    break;
                }
                {
                    int _e78 = x;
                    int _e81 = y;
                    if (((_e78 == 0) && (_e81 == 0))) {
                        continue;
                    }
                    int _e85 = x;
                    int _e86 = y;
                    ivec2 q_1 = min(max((p_2 + ivec2(_e85, _e86)), ivec2(0)), (low - ivec2(1)));
                    vec4 its = texelFetch(t_about, q_1, 0);
                    if ((its.z <= 0.0)) {
                        continue;
                    }
                    if ((its.x > 0.0)) {
                        float _e104 = hit_sum;
                        hit_sum = (_e104 + its.x);
                        float _e107 = hits;
                        hits = (_e107 + 1.0);
                    }
                    vec4 c_2 = texelFetch(t_reflection, q_1, 0);
                    vec3 color_2 = (c_2.xyz * c_2.w);
                    vec3 _e116 = split(color_2);
                    vec3 _e117 = sum;
                    sum = (_e117 + _e116);
                    vec3 _e119 = squares;
                    squares = (_e119 + (_e116 * _e116));
                    float _e122 = least;
                    least = min(_e122, c_2.w);
                    float _e125 = most;
                    most = max(_e125, c_2.w);
                    float _e128 = luma(color_2);
                    float _e129 = luma_sum;
                    luma_sum = (_e129 + _e128);
                    float _e131 = luma_squares;
                    luma_squares = (_e131 + (_e128 * _e128));
                    float _e134 = count;
                    count = (_e134 + 1.0);
                    float _e137 = brightest;
                    if ((_e128 > _e137)) {
                        float _e139 = brightest;
                        second = _e139;
                        brightest = _e128;
                    } else {
                        float _e140 = second;
                        if ((_e128 > _e140)) {
                            second = _e128;
                        }
                    }
                }
            }
        }
    }
    vec4 sample_ = texelFetch(t_reflection, p_2, 0);
    now = vec4((sample_.xyz * sample_.w), sample_.w);
    vec4 _e157 = now;
    float _e159 = luma(_e157.xyz);
    bright = _e159;
    bool is_mirror = (rough < u_2.reach.z);
    float _e168 = count;
    if ((((u_2.sums.z > 0.0) && (_e168 > 0.0)) && !(is_mirror))) {
        float _e176 = luma_sum;
        float _e178 = count;
        float _e180 = second;
        float limit = (max(((u_2.sums.z * _e176) / _e178), _e180) + 0.0001);
        float _e184 = bright;
        if ((_e184 > limit)) {
            vec4 _e186 = now;
            float _e188 = bright;
            float _e192 = now.w;
            now = vec4((_e186.xyz * (limit / _e188)), _e192);
            bright = limit;
        }
    }
    vec4 _e194 = now;
    vec3 _e196 = split(_e194.xyz);
    vec3 _e197 = sum;
    sum = (_e197 + _e196);
    vec3 _e199 = squares;
    squares = (_e199 + (_e196 * _e196));
    float _e202 = least;
    float _e204 = now.w;
    least = min(_e202, _e204);
    float _e206 = most;
    float _e208 = now.w;
    most = max(_e206, _e208);
    float _e210 = count;
    count = (_e210 + 1.0);
    float _e213 = luma_sum;
    float _e214 = bright;
    luma_sum = (_e213 + _e214);
    float _e216 = luma_squares;
    float _e217 = bright;
    float _e218 = bright;
    luma_squares = (_e216 + (_e217 * _e218));
    vec3 _e221 = sum;
    float _e222 = count;
    vec3 mean = (_e221 / vec3(_e222));
    vec3 _e225 = squares;
    float _e226 = count;
    vec3 deviation = sqrt(max(((_e225 / vec3(_e226)) - (mean * mean)), vec3(0.0)));
    float _e235 = luma_sum;
    float _e236 = count;
    float luma_mean = (_e235 / _e236);
    float _e238 = luma_squares;
    float _e239 = count;
    float around = max(((_e238 / _e239) - (luma_mean * luma_mean)), 0.0);
    vec3 _e249 = ray_now((_e26 + ivec2(1, 0)), u_2);
    float pixel_size = ((length((_e249 - _e27)) * far) * (u_2.size.z / u_2.size.x));
    float off_plane = (0.01 + (0.01 * far));
    if ((info.x > 0.0)) {
        float _e266 = hit_sum;
        hit_sum = (_e266 + info.x);
        float _e269 = hits;
        hits = (_e269 + 1.0);
    }
    float _e274 = hits;
    if ((_e274 > 0.0)) {
        float _e277 = hit_sum;
        float _e278 = hits;
        hit = (_e277 / _e278);
    }
    on_surface = Past(zero, zero, 0.0);
    Past _e283 = on_surface;
    behind = _e283;
    if (((u_2.eye_before.w > 0.5) && (u_2.sums.w > 0.5))) {
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e500 = k;
                k = (_e500 + 1);
            }
            loop_init_2 = false;
            int _e297 = k;
            if ((_e297 < 2)) {
            } else {
                break;
            }
            {
                int _e299 = k;
                float _e302 = hit;
                if (((_e299 == 1) && !(((_e302 > 0.0) && (rough < 0.7))))) {
                    break;
                }
                point = position;
                int _e311 = k;
                if ((_e311 == 1)) {
                    float _e314 = hit;
                    point = (position + (_e27 * _e314));
                }
                vec3 _e318 = point;
                vec4 clip = (u_2.to_clip_before * vec4(_e318, 1.0));
                if ((clip.w <= 1e-5)) {
                    continue;
                }
                uv = (((clip.xy / vec2(clip.w)) * 0.5) + vec2(0.5));
                if ((u_2.eye.w > 0.5)) {
                    float _e341 = uv.y;
                    uv.y = (1.0 - _e341);
                }
                float _e345 = uv.x;
                float _e349 = uv.y;
                float _e354 = uv.x;
                float _e359 = uv.y;
                if (((((_e345 < 0.0) || (_e349 < 0.0)) || (_e354 > 1.0)) || (_e359 > 1.0))) {
                    continue;
                }
                vec2 _e363 = uv;
                vec2 _e368 = in_reflections((_e363 * u_2.size.zw), u_2.size);
                vec2 base = floor(_e368);
                vec2 rest = (_e368 - base);
                past = Past(zero, zero, 0.0);
                j = 0;
                bool loop_init_3 = true;
                while(true) {
                    if (!loop_init_3) {
                        int _e474 = j;
                        j = (_e474 + 1);
                    }
                    loop_init_3 = false;
                    int _e377 = j;
                    if ((_e377 < 2)) {
                    } else {
                        break;
                    }
                    {
                        i = 0;
                        bool loop_init_4 = true;
                        while(true) {
                            if (!loop_init_4) {
                                int _e471 = i;
                                i = (_e471 + 1);
                            }
                            loop_init_4 = false;
                            int _e382 = i;
                            if ((_e382 < 2)) {
                            } else {
                                break;
                            }
                            {
                                int _e386 = i;
                                int _e387 = j;
                                ivec2 t_1 = (ivec2(ivec2(base)) + ivec2(_e386, _e387));
                                bool _e390 = is_outside(t_1, low);
                                if (_e390) {
                                    continue;
                                }
                                int _e391 = i;
                                int _e392 = j;
                                float _e393 = part(_e391, _e392, rest);
                                if ((_e393 <= 0.0001)) {
                                    continue;
                                }
                                vec4 g = texelFetch(t_geometry_before, t_1, 0);
                                if (!((g.w <= 0.0))) {
                                    vec3 _e406 = normal_of(g.xy);
                                    vec3 _e407 = n;
                                    local = (dot(_e406, _e407) < 0.9);
                                } else {
                                    local = true;
                                }
                                bool _e412 = local;
                                if ((_e412 || (abs((g.z - rough)) > 0.1))) {
                                    continue;
                                }
                                ivec2 _e422 = in_scene(t_1, u_2.size);
                                vec3 _e432 = ray(_e422, u_2.size.zw, u_2.from_clip_before, u_2.eye_before.xyz, u_2.eye.w, u_2.sums.x);
                                vec3 there = (u_2.eye_before.xyz + (_e432 * g.w));
                                vec3 _e437 = n;
                                if ((abs(dot((there - position), _e437)) > off_plane)) {
                                    continue;
                                }
                                int _e441 = k;
                                if (((_e441 == 0) && (length((there - position)) > ((3.0 * pixel_size) + off_plane)))) {
                                    continue;
                                }
                                vec4 _e453 = past.color;
                                vec4 _e456 = texelFetch(t_colors_before, t_1, 0);
                                past.color = (_e453 + (_e456 * _e393));
                                vec4 _e461 = past.moments;
)"
R"(                                vec4 _e464 = texelFetch(t_moments_before, t_1, 0);
                                past.moments = (_e461 + (_e464 * _e393));
                                float _e468 = past.weight;
                                past.weight = (_e468 + _e393);
                            }
                        }
                    }
                }
                float _e477 = past.weight;
                if ((_e477 < 0.05)) {
                    continue;
                }
                vec4 _e482 = past.color;
                float _e484 = past.weight;
                past.color = (_e482 / vec4(_e484));
                vec4 _e489 = past.moments;
                float _e491 = past.weight;
                past.moments = (_e489 / vec4(_e491));
                int _e494 = k;
                if ((_e494 == 0)) {
                    Past _e497 = past;
                    on_surface = _e497;
                } else {
                    Past _e498 = past;
                    behind = _e498;
                }
            }
        }
    }
    vec4 _e502 = now;
    color = _e502;
    float _e504 = bright;
    float _e505 = bright;
    float _e506 = bright;
    float _e508 = hit;
    told = vec4(_e504, (_e505 * _e506), 1.0, _e508);
    float _e513 = on_surface.weight;
    float _e517 = behind.weight;
    if (((_e513 > 0.0) || (_e517 > 0.0))) {
        float _e524 = behind.weight;
        if ((_e524 > 0.0)) {
            by_point = 1.0;
            float _e529 = on_surface.weight;
            if ((_e529 > 0.0)) {
                by_point = (1.0 - smoothstep(0.5, 0.7, rough));
            }
        }
        vec4 _e538 = on_surface.color;
        vec4 _e540 = behind.color;
        float _e541 = by_point;
        vec4 old = mix(_e538, _e540, _e541);
        vec4 _e544 = on_surface.moments;
        vec4 _e546 = behind.moments;
        float _e547 = by_point;
        vec4 old_told = mix(_e544, _e546, _e547);
        if (!(is_mirror)) {
            longest = max(1.0, mix(min(4.0, u_2.sums.y), u_2.sums.y, smoothstep(u_2.reach.z, 0.2, rough)));
        }
        float _e568 = longest;
        float frames = min((old_told.z + 1.0), _e568);
        vec3 _e571 = split(old.xyz);
        vec3 _e578 = into_box(_e571, mean, ((deviation * u_2.box.x) + vec3(0.0001)));
        float _e594 = least;
        float _e595 = most;
        vec4 kept = vec4(vec3(((_e578.x + _e578.y) - _e578.z), (_e578.x + _e578.z), ((_e578.x - _e578.y) - _e578.z)), clamp(old.w, _e594, _e595));
        float part_now = (1.0 / frames);
        vec4 _e600 = now;
        color = mix(kept, _e600, part_now);
        float part_told = max(part_now, 0.1);
        distance_ = old_told.w;
        float _e606 = hit;
        if ((_e606 > 0.0)) {
            float _e609 = hit;
            distance_ = _e609;
            if ((old_told.w > 0.0)) {
                float _e614 = hit;
                distance_ = mix(old_told.w, _e614, part_told);
            }
        }
        float _e617 = bright;
        float _e618 = bright;
        float _e619 = bright;
        float _e623 = distance_;
        told = vec4(mix(old_told.xy, vec2(_e617, (_e618 * _e619)), part_told), frames, _e623);
    }
    vec4 _e626 = color;
    imageStore(t_colors, p_2, max(_e626, zero));
    vec4 _e629 = told;
    imageStore(t_moments, p_2, _e629);
    vec3 _e631 = n;
    vec2 _e632 = on_octahedron(_e631);
    imageStore(t_geometry, p_2, vec4(_e632, rough, far));
    float _e636 = told.y;
    float _e638 = told.x;
    float _e640 = told.x;
    float _e646 = told.z;
    imageStore(t_variance, p_2, vec4(((_e646 < 4.0) ? around : max((_e636 - (_e638 * _e640)), 0.0)), 0.0, 0.0, 0.0));
    return;
}

)")),
NEMI_COMPUTE_GLSL(R"(struct Params {
    mat4x4 from_clip;
    mat4x4 to_clip_before;
    mat4x4 from_clip_before;
    vec4 eye;
    vec4 eye_before;
    vec4 size;
    vec4 sums;
    vec4 reach;
    vec4 limits;
    vec4 box;
};
layout(binding = 0,rgba16f) writeonly uniform highp image2D t_colors;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 1,rgba32f) writeonly uniform highp image2D t_variance;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_colors_in;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 5) uniform highp sampler2D t_variance_in;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 6) uniform highp sampler2D t_geometry;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 7) uniform highp sampler2D t_moments;

)"),
NEMI_COMPUTE_GLSL(R"(float share(int i_4) {
    return ((i_4 == 0) ? 0.375 : (((i_4 == 1) || (i_4 == -1)) ? 0.25 : 0.0625));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    float smooth_variance = 0.0;
    int y_1 = -1;
    int x_1 = 0;
    vec4 sum_1 = vec4(0.0);
    float weights = 0.0;
    float variances = 0.0;
    int j_1 = -2;
    int i_1 = 0;
    float w = 0.0;
    Params u_2 = b_u;
    ivec2 p_2 = ivec2(ivec2(id_1.xy));
    ivec2 low = ivec2(ivec2(u_2.size.xy));
    bool _e10 = is_outside(p_2, low);
    if (_e10) {
        return;
    }
    vec4 c_2 = texelFetch(t_colors_in, p_2, 0);
    vec4 v = texelFetch(t_variance_in, p_2, 0);
    vec4 g = texelFetch(t_geometry, p_2, 0);
    float rough = g.z;
    float far = g.w;
    if (((far <= 0.0) || (rough < u_2.reach.z))) {
        imageStore(t_colors, p_2, c_2);
        imageStore(t_variance, p_2, v);
        return;
    }
    vec3 _e31 = normal_of(g.xy);
    ivec2 _e33 = in_scene(p_2, u_2.size);
    vec3 _e34 = ray_now(_e33, u_2);
    vec3 position = (u_2.eye.xyz + (_e34 * far));
    vec4 told_1 = texelFetch(t_moments, p_2, 0);
    float hit_1 = ((told_1.w > 0.0) ? told_1.w : (0.5 * far));
    vec3 _e53 = ray_now((_e33 + ivec2(1, 0)), u_2);
    float angle = (length((_e53 - _e34)) * (u_2.size.z / u_2.size.x));
    float a = (rough * rough);
    float spread = (a / sqrt(max((1.0 - (a * a)), 0.01)));
    float radius = min(max(((hit_1 * spread) / max((far * angle), 1e-6)), ((told_1.z < 4.0) ? 3.0 : 1.0)), u_2.reach.w);
    float step_ = u_2.reach.x;
    if ((step_ > radius)) {
        imageStore(t_colors, p_2, c_2);
        imageStore(t_variance, p_2, v);
        return;
    }
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e136 = y_1;
            y_1 = (_e136 + 1);
        }
        loop_init = false;
        int _e95 = y_1;
        if ((_e95 < 2)) {
        } else {
            break;
        }
        {
            x_1 = -1;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e133 = x_1;
                    x_1 = (_e133 + 1);
                }
                loop_init_1 = false;
                int _e100 = x_1;
                if ((_e100 < 2)) {
                } else {
                    break;
                }
                {
                    int _e102 = x_1;
                    int _e103 = y_1;
                    ivec2 q_1 = min(max((p_2 + ivec2(_e102, _e103)), ivec2(0)), (low - ivec2(1)));
                    float _e112 = smooth_variance;
                    int _e113 = x_1;
                    int _e119 = y_1;
                    vec4 _e128 = texelFetch(t_variance_in, q_1, 0);
                    smooth_variance = (_e112 + ((((_e113 == 0) ? 0.5 : 0.25) * ((_e119 == 0) ? 0.5 : 0.25)) * _e128.x));
                }
            }
        }
    }
    float _e139 = luma(c_2.xyz);
    float _e142 = smooth_variance;
    float bright_limit = ((u_2.limits.x * sqrt(max(_e142, 0.0))) + 0.0001);
    float off_plane = (u_2.limits.z * (0.01 + (0.01 * far)));
    float falloff = (1.0 / ((2.0 * radius) * radius));
    int stride = int((step_ + 0.5));
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e290 = j_1;
            j_1 = (_e290 + 1);
        }
        loop_init_2 = false;
        int _e174 = j_1;
        if ((_e174 < 3)) {
        } else {
            break;
        }
        {
            i_1 = -2;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e287 = i_1;
                    i_1 = (_e287 + 1);
                }
                loop_init_3 = false;
                int _e179 = i_1;
                if ((_e179 < 3)) {
                } else {
                    break;
                }
                {
                    int _e181 = i_1;
                    int _e182 = j_1;
                    ivec2 q_2 = (p_2 + (ivec2(_e181, _e182) * stride));
                    bool _e186 = is_outside(q_2, low);
                    if (_e186) {
                        continue;
                    }
                    vec4 its = texelFetch(t_geometry, q_2, 0);
                    if ((its.w <= 0.0)) {
                        continue;
                    }
                    vec4 color_2 = texelFetch(t_colors_in, q_2, 0);
                    int _e196 = i_1;
                    float _e197 = share(_e196);
                    int _e198 = j_1;
                    float _e199 = share(_e198);
                    w = (_e197 * _e199);
                    int _e202 = i_1;
                    int _e205 = j_1;
                    if (((_e202 != 0) || (_e205 != 0))) {
                        ivec2 _e212 = in_scene(q_2, u_2.size);
                        vec3 _e213 = ray_now(_e212, u_2);
                        vec3 there = (u_2.eye.xyz + (_e213 * its.w));
                        float _e217 = w;
                        int _e218 = i_1;
                        int _e219 = i_1;
                        int _e221 = j_1;
                        int _e222 = j_1;
                        w = (_e217 * exp((((-(float(((_e218 * _e219) + (_e221 * _e222)))) * step_) * step_) * falloff)));
                        float _e232 = w;
                        vec3 _e234 = normal_of(its.xy);
                        w = (_e232 * pow(max(dot(_e31, _e234), 0.0), u_2.limits.y));
                        float _e242 = w;
                        w = (_e242 * exp((-(abs(dot((there - position), _e31))) / off_plane)));
                        float _e250 = w;
                        w = (_e250 * exp((-(abs((its.z - rough))) / u_2.limits.w)));
                        float _e260 = w;
                        float _e262 = luma(color_2.xyz);
                        w = (_e260 * exp((-(abs((_e262 - _e139))) / bright_limit)));
                    }
                    vec4 _e269 = sum_1;
                    float _e270 = w;
                    sum_1 = (_e269 + (color_2 * _e270));
                    float _e273 = weights;
                    float _e274 = w;
                    weights = (_e273 + _e274);
                    float _e276 = variances;
                    float _e277 = w;
                    float _e278 = w;
                    vec4 _e282 = texelFetch(t_variance_in, q_2, 0);
                    variances = (_e276 + ((_e277 * _e278) * _e282.x));
                }
            }
        }
    }
    vec4 _e293 = sum_1;
    float _e294 = weights;
    imageStore(t_colors, p_2, (_e293 / vec4(max(_e294, 1e-6))));
    float _e300 = variances;
    float _e301 = weights;
    float _e302 = weights;
    imageStore(t_variance, p_2, vec4((_e300 / max((_e301 * _e302), 1e-12)), 0.0, 0.0, 0.0));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    mat4x4 from_clip;
    mat4x4 to_clip_before;
    mat4x4 from_clip_before;
    vec4 eye;
    vec4 eye_before;
    vec4 size;
    vec4 sums;
    vec4 reach;
    vec4 limits;
    vec4 box;
};
layout(binding = 0,rgba16f) writeonly uniform highp image2D t_result;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_colors;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 5) uniform highp sampler2D t_geometry;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 6) uniform highp sampler2D t_depths;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 7) uniform highp sampler2D t_surface;

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    vec2 screen = vec2(0.0);
    vec3 n_1 = vec3(0.0);
    vec4 sum_2 = vec4(0.0);
    float weights_1 = 0.0;
    vec4 best = vec4(0.0);
    float best_weight = 0.0;
    int j_2 = -1;
    int i_2 = 0;
    vec4 color_1 = vec4(0.0);
    Params u_2 = b_u;
    ivec2 p_2 = ivec2(ivec2(id_2.xy));
    bool _e10 = is_outside(p_2, ivec2(ivec2(u_2.size.zw)));
    if (_e10) {
        return;
    }
    ivec2 low = ivec2(ivec2(u_2.size.xy));
    vec4 _e17 = texelFetch(t_depths, p_2, 0);
    float depth = _e17.x;
    vec4 g = texelFetch(t_surface, p_2, 0);
    float rough = g.z;
    if ((((depth >= 0.99999) || (rough <= 0.02)) || (rough > u_2.reach.y))) {
        imageStore(t_result, p_2, vec4(0.0));
        return;
    }
    screen = ((vec2(vec2(p_2)) + vec2(0.5)) / u_2.size.zw);
    if ((u_2.eye.w > 0.5)) {
        float _e50 = screen.y;
        screen.y = (1.0 - _e50);
    }
    vec2 _e54 = screen;
    vec4 h_2 = (u_2.from_clip * vec4(((_e54 * 2.0) - vec2(1.0)), ((u_2.sums.x > 0.5) ? depth : ((depth * 2.0) - 1.0)), 1.0));
    vec3 position = (h_2.xyz / vec3(h_2.w));
    vec3 _e77 = normal_of(g.xy);
    n_1 = _e77;
    vec3 _e79 = n_1;
    if ((dot(_e79, (u_2.eye.xyz - position)) < 0.0)) {
        vec3 _e86 = n_1;
        n_1 = -(_e86);
    }
    float off_plane = (0.01 + (0.01 * length((position - u_2.eye.xyz))));
    vec2 _e102 = in_reflections((vec2(vec2(p_2)) + vec2(0.5)), u_2.size);
    vec2 base = floor(_e102);
    vec2 rest = (_e102 - base);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e208 = j_2;
            j_2 = (_e208 + 1);
        }
        loop_init = false;
        int _e118 = j_2;
        if ((_e118 < 3)) {
        } else {
            break;
        }
        {
            i_2 = -1;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e205 = i_2;
                    i_2 = (_e205 + 1);
                }
                loop_init_1 = false;
                int _e123 = i_2;
                if ((_e123 < 3)) {
                } else {
                    break;
                }
                {
                    int _e127 = i_2;
                    int _e128 = j_2;
                    ivec2 t_1 = min(max((ivec2(ivec2(base)) + ivec2(_e127, _e128)), ivec2(0)), (low - ivec2(1)));
                    vec4 its = texelFetch(t_geometry, t_1, 0);
                    if ((its.w <= 0.0)) {
                        continue;
                    }
                    ivec2 _e146 = in_scene(t_1, u_2.size);
                    vec3 _e147 = ray_now(_e146, u_2);
                    vec3 there = (u_2.eye.xyz + (_e147 * its.w));
                    vec3 _e152 = n_1;
                    vec3 _e158 = n_1;
                    vec3 _e160 = normal_of(its.xy);
                    float like = ((exp((-(abs(dot((there - position), _e152))) / off_plane)) * pow(max(dot(_e158, _e160), 0.0), 16.0)) * exp((-(abs((its.z - rough))) / 0.1)));
                    vec4 c_2 = texelFetch(t_colors, t_1, 0);
                    int _e178 = i_2;
                    int _e181 = i_2;
                    int _e185 = j_2;
                    int _e189 = j_2;
                    if (((((_e178 >= 0) && (_e181 <= 1)) && (_e185 >= 0)) && (_e189 <= 1))) {
                        int _e193 = i_2;
                        int _e194 = j_2;
                        float _e195 = part(_e193, _e194, rest);
                        float w_1 = (_e195 * like);
                        vec4 _e197 = sum_2;
                        sum_2 = (_e197 + (c_2 * w_1));
                        float _e200 = weights_1;
                        weights_1 = (_e200 + w_1);
                    }
                    float _e202 = best_weight;
                    if ((like > _e202)) {
                        best_weight = like;
                        best = c_2;
                    }
                }
            }
        }
    }
    float _e213 = weights_1;
    if ((_e213 > 0.05)) {
        vec4 _e216 = sum_2;
        float _e217 = weights_1;
        color_1 = (_e216 / vec4(_e217));
    } else {
        float _e220 = best_weight;
        if ((_e220 > 0.05)) {
            vec4 _e223 = best;
            color_1 = _e223;
        }
    }
    vec4 _e225 = color_1;
    imageStore(t_result, p_2, _e225);
    return;
}

)")};

inline Kernel overFrames() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23}), 0, 64, 1, 4, 6};
}

inline Kernel overNeighbours() {
    return {joined(kMetal, {0, 1, 3, 7, 4, 5, 6, 9, 16, 17}),
            joined(kGlsl, {0, 24, 25, 26, 27, 28, 29, 11, 12, 13, 14, 15, 16, 18, 30, 31}), 0, 64, 1, 2, 4};
}

inline Kernel enlarge() {
    return {joined(kMetal, {0, 1, 3, 7, 10, 5, 6, 4, 11, 18}),
            joined(kGlsl, {0, 32, 33, 34, 35, 36, 11, 12, 13, 14, 15, 16, 19, 20, 37}), 0, 64, 1, 1, 4};
}

} // namespace nemi::compute::rt_denoise
