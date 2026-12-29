// Made by tools/fledge/shaders.py from macro_trace_check.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::macro_trace_check {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Hit {
    float4 hit;
    float4 normal;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 count;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 relief_limits(int rl_limits_of) {
    /*relief_limits*/
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 relief_size(int rl_size_of) {
    /*relief_size*/
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool finite(float x) {
    return abs(x) <= 3.4028235e38f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool finite2(float2 v) {
    return finite(v.x) && finite(v.y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Hit missed(float status, int steps) {
    return S1_Hit{float4(0.0f, status, float(steps), 0.0f), float4(0.0f, 0.0f, 1.0f, 0.0f)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float morph_fract(float x) {
    return x - floor(x);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float footprint_of(float4 q, float4 d, float far, int graph) {
    float4 size_ = relief_size(graph);
    return max(q.z, max(abs(q.x) * size_.x + abs(d.x) * far, abs(q.y) * size_.y + abs(d.y) * far) * 2.3841858e-7f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint morph_mixed(uint a) {
    uint x = a;
    x = (x ^ (x >> 16)) * 2146121005u;
    x = (x ^ (x >> 15)) * 2221713035u;
    return x ^ (x >> 16);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int morph_wrapped(int x, int n) {
    return ((x % n) + n) % n;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float morph_random(int x, int y, int period_u, int period_v, uint seed, uint channel) {
    uint h = morph_mixed(((seed ^ morph_mixed(uint(morph_wrapped(x, period_u)))) ^ morph_mixed(uint(morph_wrapped(y, period_v)) ^ 2839729435u)) ^ morph_mixed(channel));
    return float(h >> 8) * (1.0f / 16777215.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float morph_field(float2 uv, int kind, int period_u, int period_v, float width, float jitter, float density, uint seed, bool along_u, float fade) {
    float x = morph_fract(uv.x) * float(period_u);
    float y = morph_fract(uv.y) * float(period_v);
    if (fade <= 0.0f) {
        return 0.0f;
    }
    int ix = int(floor(x));
    int iy = int(floor(y));
    float fx = x - float(ix);
    float fy = y - float(iy);
    float mask = 0.0f;
    if (((kind == 1) || (kind == 3)) || (kind == 7)) {
        float along = select(y, x, along_u);
        float across = select(x, y, along_u);
        int row = int(floor(across));
        for (int k = (-1), k_end1 = 2; k < k_end1; k++) {
            int r = row + k;
            int a = select(r, 0, along_u);
            int b = select(0, r, along_u);
            if ((density < 1.0f) && (morph_random(a, b, period_u, period_v, seed, 0u) >= density)) {
                continue;
            }
            float center = float(r) + 0.5f + (morph_random(a, b, period_u, period_v, seed, 1u) - 0.5f) * jitter * 0.5f;
            float wave = abs(morph_fract(along) - 0.5f) * 2.0f;
            float shift = 0.0f;
            if (kind == 3) {
                shift = 0.35f * wave;
            }
            if (kind == 1) {
                shift = 0.12f * jitter * wave;
            }
            float ridge = 1.0f - smoothstep(0.0f, width, abs(across - center - shift));
            if (kind == 3) {
                ridge = max(ridge, (1.0f - smoothstep(0.0f, width * 0.65f, abs(across - center + shift))) * 0.75f);
            }
            if (kind == 7) {
                int part = int(floor(along));
                float long_ = 0.24f + 0.24f * morph_random(select(r, part, along_u), select(part, r, along_u), period_u, period_v, seed, 2u);
                ridge *= 1.0f - smoothstep(long_ * 0.65f, long_, abs(morph_fract(along) - 0.5f));
            }
            mask = max(mask, ridge);
        }
    } else {
        float first = 10.0f;
        float second = 10.0f;
        int reach = select(1, 0, ((kind != 2) && (kind != 4)) && (width + jitter * 0.25f < 0.5f));
        for (int dy = (-reach), dy_end2 = (reach + 1); dy < dy_end2; dy++) {
            for (int dx = (-reach), dx_end3 = (reach + 1); dx < dx_end3; dx++) {
                int a = ix + dx;
                int b = iy + dy;
                float cx = float(dx) + 0.5f + (morph_random(a, b, period_u, period_v, seed, 1u) - 0.5f) * jitter * 0.5f - fx;
                float cy = float(dy) + 0.5f + (morph_random(a, b, period_u, period_v, seed, 2u) - 0.5f) * jitter * 0.5f - fy;
                float d = sqrt(cx * cx + cy * cy);
                if (d < first) {
                    second = first;
                    first = d;
                } else {
                    second = min(second, d);
                }
                if ((kind == 2) || (kind == 4)) {
                    continue;
                }
                if ((density < 1.0f) && (morph_random(a, b, period_u, period_v, seed, 0u) >= density)) {
                    continue;
                }
                float radius = width * (0.6f + 0.4f * morph_random(a, b, period_u, period_v, seed, 3u));
                float q = d / radius;
                float shape = sqrt(max(0.0f, 1.0f - q * q));
                if (kind == 6) {
                    shape = max(0.0f, 1.0f - (abs(cx) + abs(cy)) / radius);
                }
                if (kind == 5) {
                    shape = max(0.0f, 1.0f - q * q);
                }
                mask = max(mask, shape * (0.55f + 0.45f * morph_random(a, b, period_u, period_v, seed, 4u)));
            }
        }
        if ((kind == 2) || (kind == 4)) {
            float inside = smoothstep(0.0f, width, max(0.0f, second - first));
            mask = select(1.0f - inside, inside, kind == 2) * density;
        }
    }
    return clamp(mask * fade, 0.0f, 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 relief_morph(float2 uv, float2 radius, float footprint, int kind, int period_u, int period_v, float width, float jitter, float density, uint seed, bool along_u, float feature) {
    float fade = 1.0f;
    if (footprint > 0.0f) {
        fade = smoothstep(1.0f, 3.0f, feature / footprint);
    }
    float v = morph_field(uv, kind, period_u, period_v, width, jitter, density, seed, along_u, fade);
    float dx = abs(radius.x) * float(period_u);
    float dy = abs(radius.y) * float(period_v);
    float d = sqrt(dx * dx + dy * dy);
    float r = 0.6f * width;
    float e = 5.0f * d / width + 20.0f * d;
    if (kind == 0) {
        float squared = min(1.0f, 2.0f * d / r);
        e = sqrt(squared);
        if (v > 0.0f) {
            e = min(e, squared * fade / v);
        }
    } else if (kind == 5) {
        e = 2.0f * d / r;
    } else if (kind == 6) {
        e = 1.414214f * d / r;
    } else if ((kind == 2) || (kind == 4)) {
        e = 3.0f * d / width;
    }
    return float2(v, min(1.0f, e) * fade);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 relief(float2 rl_uv, float2 rl_radius, float rl_footprint, int rl_graph) {
    /*relief*/ // relief_morph
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float height(float2 uv, float fp, int graph) {
    return (2.0f * relief(uv, float2(0.0f), fp, graph).x - 1.0f) * relief_limits(graph).x;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float above(float2 base, float2 velocity, float t, float z, float fp, int graph) {
    return height(base + velocity * t, fp, graph) - t * z;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool finite3(float3 v) {
    return (finite(v.x) && finite(v.y)) && finite(v.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Hit contact(float2 base, float2 velocity, float z, float fp, float max_ray, float t, float status, int steps, float span, int graph) {
    if (!((t > 0.0f) && (t < max_ray))) {
        return missed(3.0f, steps);
    }
    float finest = relief_limits(graph).y;
    float2 uv = base + velocity * t;
    float step_ = max(finest * 0.01f, min(fp * 0.25f, finest * 0.25f));
    float2 d = float2(step_) / relief_size(graph).xy;
    float hx = (height(uv + float2(d.x, 0.0f), fp, graph) - height(uv - float2(d.x, 0.0f), fp, graph)) / (2.0f * step_);
    float hy = (height(uv + float2(0.0f, d.y), fp, graph) - height(uv - float2(0.0f, d.y), fp, graph)) / (2.0f * step_);
    float3 n = normalize(float3(-hx, -hy, 1.0f));
    if (!finite3(n)) {
        return missed(3.0f, steps);
    }
    return S1_Hit{float4(t, status, float(steps), abs(above(base, velocity, t, z, fp, graph))), float4(n, span)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Hit trace(float4 q, float4 d, int graph) {
    float4 limits = relief_limits(graph);
    float4 size_ = relief_size(graph);
    float norm = dot(d.xyz, d.xyz);
    if (((((((!finite2(q.xy)) || (!finite2(q.zw))) || (q.z < 0.0f)) || (q.w <= 0.0f)) || (!finite(norm))) || (abs(norm - 1.0f) > 0.001f)) || (d.w != 0.0f)) {
        return missed(0.0f, 0);
    }
    if ((abs(q.x) * size_.z >= 65536.0f) || (abs(q.y) * size_.w >= 65536.0f)) {
        return missed(0.0f, 0);
    }
    if (d.z < 0.6f) {
        return missed(1.0f, 0);
    }
    float bound = limits.x;
    float near = max(1e-12f, bound * 0.0005f);
    float far = min(bound / d.z, q.w);
    if (!(far > near)) {
        return missed(1.0f, 0);
    }
    float2 velocity = d.xy / size_.xy;
    if ((abs(velocity.x) * far * size_.z >= 4096.0f) || (abs(velocity.y) * far * size_.w >= 4096.0f)) {
        return missed(3.0f, 0);
    }
    float2 base = float2(morph_fract(q.x), morph_fract(q.y));
    float fp = footprint_of(q, d, far, graph);
    float2 stack[24];
    for (int i_4 = 0; i_4 < 24; i_4++) { stack[i_4] = float2(0.0f); }
    stack[0] = float2(near, far);
    int top = 1;
    int steps = 0;
    while ((top != 0) && (steps < 128)) {
        top -= 1;
        steps += 1;
        float2 part = stack[top];
        float span = part.y - part.x;
        float mid = part.x + 0.5f * span;
        float2 f = relief(base + velocity * mid, abs(velocity) * span * 0.5f, fp, graph);
        float upper = (2.0f * min(1.0f, f.x + f.y) - 1.0f) * bound;
        float lower = (2.0f * max(0.0f, f.x - f.y) - 1.0f) * bound;
        float rounding = bound * 1e-5f;
        if ((upper + rounding < part.x * d.z) || (lower - rounding > part.y * d.z)) {
            continue;
        }
        if (span <= near) {
            float a = above(base, velocity, part.x, d.z, fp, graph);
            float b = above(base, velocity, part.y, d.z, fp, graph);
            if (((a >= 0.0f) && (b <= 0.0f)) || ((a <= 0.0f) && (b >= 0.0f))) {
                float t = part.y;
                if (a != b) {
                    t = part.x + span * clamp(a / (a - b), 0.0f, 1.0f);
                }
                return contact(base, velocity, d.z, fp, q.w, t, 2.0f, steps, span, graph);
            }
            float m = above(base, velocity, mid, d.z, fp, graph);
            float best = part.y;
            float e = abs(b);
            if (abs(m) < e) {
                best = mid;
                e = abs(m);
            }
            if (abs(a) < e) {
                best = part.x;
                e = abs(a);
            }
            if (e <= near * d.z) {
                return contact(base, velocity, d.z, fp, q.w, best, 4.0f, steps, span, graph);
            }
            return missed(3.0f, steps);
        }
        if (((top + 2 > 24) || (mid == part.x)) || (mid == part.y)) {
            return missed(3.0f, steps);
        }
        stack[top] = float2(part.x, mid);
        stack[top + 1] = float2(mid, part.y);
        top += 2;
    }
    return missed(select(1.0f, 3.0f, top != 0), steps);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device float4* results [[buffer(0)]], const device float4* rays [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.count.x) {
        return;
    }
    S1_Hit r = trace(rays[i * 2u], rays[(i * 2u) + 1u], 0);
    results[i * 2u] = r.hit;
    results[(i * 2u) + 1u] = r.normal;
}

)"),
NEMI_MSL_SOURCE(R"(struct S1_Pair {
    S1_Hit now;
    S1_Hit before;
    float4 same;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool good_ray(float4 q, float4 d, int graph) {
    float4 size_ = relief_size(graph);
    float norm = dot(d.xyz, d.xyz);
    return (((((((finite2(q.xy) && finite2(q.zw)) && (q.z >= 0.0f)) && (q.w > 0.0f)) && finite(norm)) && (abs(norm - 1.0f) <= 0.001f)) && (d.w == 0.0f)) && (abs(q.x) * size_.z < 65536.0f)) && (abs(q.y) * size_.w < 65536.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float shows(float fp, float cosine, int graph) {
    if (!((fp >= 0.0f) && (fp <= 3.4028235e38f))) {
        return 0.0f;
    }
    float4 limits = relief_limits(graph);
    float part = 1.0f;
    if (limits.w < 0.5f) {
        if (limits.z <= 0.0f) {
            return 0.0f;
        }
        if (fp > 0.0f) {
            part = smoothstep(1.0f, 3.0f, limits.z / fp);
        }
    }
    return smoothstep(0.6f, 0.8f, cosine) * part;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool fine_enough(float4 q, float4 d, int graph) {
    if (d.z < 0.8f) {
        return false;
    }
    float4 limits = relief_limits(graph);
    float fp = footprint_of(q, d, min(limits.x / d.z, q.w), graph);
    return ((finite(fp) && (limits.y > 0.0f)) && (fp <= limits.y)) && (shows(fp, d.z, graph) == 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool sure(S1_Hit r, int graph) {
    float bound = relief_limits(graph).x;
    return (((((((((r.hit.y == 2.0f) && finite(r.hit.x)) && (r.hit.x > 0.0f)) && (r.hit.z >= 1.0f)) && (r.hit.z <= 128.0f)) && (r.hit.w >= 0.0f)) && (r.hit.w <= bound * 0.001f)) && (r.normal.w > 0.0f)) && (r.normal.w <= max(1e-12f, bound * 0.0005f))) && finite3(r.normal.xyz);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Pair trace_both(float4 a, float4 da, float4 b, float4 db, int graph) {
    S1_Pair r = S1_Pair{missed(0.0f, 0), missed(0.0f, 0), float4(0.0f)};
    if ((!good_ray(a, da, graph)) || (!good_ray(b, db, graph))) {
        return r;
    }
    r.same = float4(1.0f, 0.0f, 0.0f, 0.0f);
    if ((!fine_enough(a, da, graph)) || (!fine_enough(b, db, graph))) {
        return r;
    }
    r.now = trace(a, da, graph);
    r.same = float4(2.0f, 0.0f, 0.0f, 0.0f);
    if (!sure(r.now, graph)) {
        return r;
    }
    r.before = trace(b, db, graph);
    r.same = float4(3.0f, 0.0f, 0.0f, 0.0f);
    if (!sure(r.before, graph)) {
        return r;
    }
    float ta = r.now.hit.x;
    float tb = r.before.hit.x;
    float2 m = relief_size(graph).xy;
    float3 delta = float3((b.x - a.x) * m.x + db.x * tb - da.x * ta, (b.y - a.y) * m.y + db.y * tb - da.y * ta, db.z * tb - da.z * ta);
    float largest = max((abs(a.x) + abs(b.x)) * m.x, (abs(a.y) + abs(b.y)) * m.y);
    float reserve = r.now.normal.w + r.before.normal.w + 2e-6f * (largest + ta + tb);
    float apart = length(delta);
    float limit = min(5e-5f, relief_limits(graph).y / 64.0f);
    bool agree = (((finite(apart) && finite(reserve)) && (limit > 0.0f)) && (apart + reserve <= limit)) && (dot(r.now.normal.xyz, r.before.normal.xyz) >= 0.99f);
    r.same = float4(select(4.0f, 5.0f, agree), apart, reserve, limit);
    return r;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device float4* results [[buffer(0)]], const device float4* rays [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.count.x) {
        return;
    }
    uint from = i * 4u;
    S1_Pair r = trace_both(rays[from], rays[from + 1u], rays[from + 2u], rays[from + 3u], 0);
    uint to = i * 5u;
    results[to] = r.now.hit;
    results[to + 1u] = r.now.normal;
    results[to + 2u] = r.before.hit;
    results[to + 3u] = r.before.normal;
    results[to + 4u] = r.same;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Hit {
    vec4 hit;
    vec4 normal;
};
struct Params {
    uvec4 count;
};
layout(std430, binding = 0) buffer Block0 { vec4 b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { vec4 b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(vec4 relief_limits(int rl_limits_of) {
    /*relief_limits*/
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 relief_size(int rl_size_of) {
    /*relief_size*/
}

)"),
NEMI_COMPUTE_GLSL(R"(bool finite(float x) {
    return (abs(x) <= 3.4028235e38);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool finite2_(vec2 v) {
    bool local = false;
    bool _e2 = finite(v.x);
    if (_e2) {
        bool _e6 = finite(v.y);
        local = _e6;
    } else {
        local = false;
    }
    bool _e8 = local;
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Hit missed(float status, int steps) {
    return S1_Hit(vec4(0.0, status, float(steps), 0.0), vec4(0.0, 0.0, 1.0, 0.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(float morph_fract(float x_1) {
    return (x_1 - floor(x_1));
}

)"),
NEMI_COMPUTE_GLSL(R"(float footprint_of(vec4 q, vec4 d, float far, int graph) {
    vec4 _e4 = relief_size(graph);
    return max(q.z, (max(((abs(q.x) * _e4.x) + (abs(d.x) * far)), ((abs(q.y) * _e4.y) + (abs(d.y) * far))) * 2.3841858e-7));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint morph_mixed(uint a) {
    uint x_2 = 0u;
    x_2 = a;
    uint _e2 = x_2;
    uint _e3 = x_2;
    x_2 = ((_e2 ^ (_e3 >> 16u)) * 2146121005u);
    uint _e9 = x_2;
    uint _e10 = x_2;
    x_2 = ((_e9 ^ (_e10 >> 15u)) * 2221713035u);
    uint _e16 = x_2;
    uint _e17 = x_2;
    return (_e16 ^ (_e17 >> 16u));
}

)"),
NEMI_COMPUTE_GLSL(R"(int morph_wrapped(int x_3, int n) {
    int _e3 = ((x_3 - n * (x_3 / n)) + n);
    return (_e3 - n * (_e3 / n));
}

)"),
NEMI_COMPUTE_GLSL(R"(float morph_random(int x_4, int y, int period_u, int period_v, uint seed, uint channel) {
    int _e6 = morph_wrapped(x_4, period_u);
    uint _e8 = morph_mixed(uint(_e6));
    int _e10 = morph_wrapped(y, period_v);
    uint _e14 = morph_mixed((uint(_e10) ^ 2839729435u));
    uint _e16 = morph_mixed(channel);
    uint _e18 = morph_mixed((((seed ^ _e8) ^ _e14) ^ _e16));
    return (float((_e18 >> 8u)) * 5.960465e-8);
}

)"),
NEMI_COMPUTE_GLSL(R"(float morph_field(vec2 uv, int kind, int period_u_1, int period_v_1, float width, float jitter, float density, uint seed_1, bool along_u, float fade) {
    float mask = 0.0;
    int k = -1;
    bool local_1 = false;
    float shift = 0.0;
    float ridge = 0.0;
    float first = 10.0;
    float second = 10.0;
    int dy = 0;
    int dx = 0;
    bool local_2 = false;
    float shape = 0.0;
    float _e11 = morph_fract(uv.x);
    float x_5 = (_e11 * float(period_u_1));
    float _e15 = morph_fract(uv.y);
    float y_1 = (_e15 * float(period_v_1));
    if ((fade <= 0.0)) {
        return 0.0;
    }
    int ix = int(floor(x_5));
    int iy = int(floor(y_1));
    float fx = (x_5 - float(ix));
    float fy = (y_1 - float(iy));
    if ((((kind == 1) || (kind == 3)) || (kind == 7))) {
        float along = (along_u ? x_5 : y_1);
        float across = (along_u ? y_1 : x_5);
        int row = int(floor(across));
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e143 = k;
                k = (_e143 + 1);
            }
            loop_init = false;
            int _e46 = k;
            if ((_e46 < 2)) {
            } else {
                break;
            }
            {
                int _e48 = k;
                int r_2 = (row + _e48);
                int a_2 = (along_u ? 0 : r_2);
                int b_1 = (along_u ? r_2 : 0);
                if ((density < 1.0)) {
                    float _e59 = morph_random(a_2, b_1, period_u_1, period_v_1, seed_1, 0u);
                    local_1 = (_e59 >= density);
                } else {
                    local_1 = false;
                }
                bool _e62 = local_1;
                if (_e62) {
                    continue;
                }
                float _e67 = morph_random(a_2, b_1, period_u_1, period_v_1, seed_1, 1u);
                float center = ((float(r_2) + 0.5) + (((_e67 - 0.5) * jitter) * 0.5));
                float _e74 = morph_fract(along);
                float wave = (abs((_e74 - 0.5)) * 2.0);
                shift = 0.0;
                if ((kind == 3)) {
                    shift = (0.35 * wave);
                }
                if ((kind == 1)) {
                    shift = ((0.12 * jitter) * wave);
                }
                float _e92 = shift;
                ridge = (1.0 - smoothstep(0.0, width, abs(((across - center) - _e92))));
                if ((kind == 3)) {
                    float _e102 = ridge;
                    float _e106 = shift;
                    ridge = max(_e102, ((1.0 - smoothstep(0.0, (width * 0.65), abs(((across - center) + _e106)))) * 0.75));
                }
                if ((kind == 7)) {
                    int part_1 = int(floor(along));
                    float _e123 = morph_random((along_u ? part_1 : r_2), (along_u ? r_2 : part_1), period_u_1, period_v_1, seed_1, 2u);
                    float long_ = (0.24 + (0.24 * _e123));
                    float _e128 = ridge;
                    float _e131 = morph_fract(along);
                    ridge = (_e128 * (1.0 - smoothstep((long_ * 0.65), long_, abs((_e131 - 0.5)))));
                }
                float _e139 = mask;
                float _e140 = ridge;
                mask = max(_e139, _e140);
            }
        }
    } else {
        int reach = ((((kind != 2) && (kind != 4)) && ((width + (jitter * 0.25)) < 0.5)) ? 0 : 1);
        int dy_end2_ = (reach + 1);
        dy = -(reach);
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e274 = dy;
                dy = (_e274 + 1);
            }
            loop_init_1 = false;
            int _e167 = dy;
            if ((_e167 < dy_end2_)) {
            } else {
                break;
            }
            {
                int dx_end3_ = (reach + 1);
                dx = -(reach);
                bool loop_init_2 = true;
                while(true) {
                    if (!loop_init_2) {
                        int _e271 = dx;
                        dx = (_e271 + 1);
                    }
                    loop_init_2 = false;
                    int _e173 = dx;
                    if ((_e173 < dx_end3_)) {
                    } else {
                        break;
                    }
                    {
                        int _e175 = dx;
                        int a_3 = (ix + _e175);
                        int _e177 = dy;
                        int b_2 = (iy + _e177);
                        int _e179 = dx;
                        float _e184 = morph_random(a_3, b_2, period_u_1, period_v_1, seed_1, 1u);
                        float cx = (((float(_e179) + 0.5) + (((_e184 - 0.5) * jitter) * 0.5)) - fx);
                        int _e192 = dy;
                        float _e197 = morph_random(a_3, b_2, period_u_1, period_v_1, seed_1, 2u);
                        float cy = (((float(_e192) + 0.5) + (((_e197 - 0.5) * jitter) * 0.5)) - fy);
                        float d_4 = sqrt(((cx * cx) + (cy * cy)));
                        float _e209 = first;
                        if ((d_4 < _e209)) {
                            float _e211 = first;
                            second = _e211;
                            first = d_4;
                        } else {
                            float _e212 = second;
                            second = min(_e212, d_4);
                        }
                        if (((kind == 2) || (kind == 4))) {
                            continue;
                        }
                        if ((density < 1.0)) {
                            float _e224 = morph_random(a_3, b_2, period_u_1, period_v_1, seed_1, 0u);
                            local_2 = (_e224 >= density);
                        } else {
                            local_2 = false;
                        }
                        bool _e227 = local_2;
                        if (_e227) {
                            continue;
                        }
                        float _e229 = morph_random(a_3, b_2, period_u_1, period_v_1, seed_1, 3u);
                        float radius_1 = (width * (0.6 + (0.4 * _e229)));
                        float q_4 = (d_4 / radius_1);
                        shape = sqrt(max(0.0, (1.0 - (q_4 * q_4))));
                        if ((kind == 6)) {
                            shape = max(0.0, (1.0 - ((abs(cx) + abs(cy)) / radius_1)));
                        }
                        if ((kind == 5)) {
                            shape = max(0.0, (1.0 - (q_4 * q_4)));
                        }
                        float _e260 = mask;
                        float _e261 = shape;
                        float _e263 = morph_random(a_3, b_2, period_u_1, period_v_1, seed_1, 4u);
                        mask = max(_e260, (_e261 * (0.55 + (0.45 * _e263))));
                    }
                }
            }
        }
        if (((kind == 2) || (kind == 4))) {
            float _e281 = second;
            float _e282 = first;
            float inside = smoothstep(0.0, width, max(0.0, (_e281 - _e282)));
            mask = (((kind == 2) ? inside : (1.0 - inside)) * density);
        }
    }
    float _e294 = mask;
    return clamp((_e294 * fade), 0.0, 1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 relief_morph(vec2 uv_1, vec2 radius, float footprint, int kind_1, int period_u_2, int period_v_2, float width_1, float jitter_1, float density_1, uint seed_2, bool along_u_1, float feature) {
    float fade_1 = 1.0;
    float e = 0.0;
    if ((footprint > 0.0)) {
        fade_1 = smoothstep(1.0, 3.0, (feature / footprint));
    }
    float _e20 = fade_1;
    float _e21 = morph_field(uv_1, kind_1, period_u_2, period_v_2, width_1, jitter_1, density_1, seed_2, along_u_1, _e20);
    float dx_1 = (abs(radius.x) * float(period_u_2));
    float dy_1 = (abs(radius.y) * float(period_v_2));
    float d_5 = sqrt(((dx_1 * dx_1) + (dy_1 * dy_1)));
    float r_3 = (0.6 * width_1);
    e = (((5.0 * d_5) / width_1) + (20.0 * d_5));
    if ((kind_1 == 0)) {
        float squared = min(1.0, ((2.0 * d_5) / r_3));
        e = sqrt(squared);
        if ((_e21 > 0.0)) {
            float _e53 = e;
            float _e54 = fade_1;
            e = min(_e53, ((squared * _e54) / _e21));
        }
    } else {
        if ((kind_1 == 5)) {
            e = ((2.0 * d_5) / r_3);
        } else {
            if ((kind_1 == 6)) {
                e = ((1.414214 * d_5) / r_3);
            } else {
                if (((kind_1 == 2) || (kind_1 == 4))) {
                    e = ((3.0 * d_5) / width_1);
                }
            }
        }
    }
    float _e76 = e;
    float _e79 = fade_1;
    return vec2(_e21, (min(1.0, _e76) * _e79));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 relief(vec2 rl_uv, vec2 rl_radius, float rl_footprint, int rl_graph) {
    /*relief*/ // relief_morph
}

)"),
NEMI_COMPUTE_GLSL(R"(float height(vec2 uv_2, float fp, int graph_1) {
    vec2 _e5 = relief(uv_2, vec2(0.0), fp, graph_1);
    vec4 _e11 = relief_limits(graph_1);
    return (((2.0 * _e5.x) - 1.0) * _e11.x);
}

)"),
NEMI_COMPUTE_GLSL(R"(float above(vec2 base, vec2 velocity, float t, float z, float fp_1, int graph_2) {
    float _e8 = height((base + (velocity * t)), fp_1, graph_2);
    return (_e8 - (t * z));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool finite3_(vec3 v_1) {
    bool local_3 = false;
    bool local_4 = false;
    bool _e2 = finite(v_1.x);
    if (_e2) {
        bool _e6 = finite(v_1.y);
        local_3 = _e6;
    } else {
        local_3 = false;
    }
    bool _e8 = local_3;
    if (_e8) {
        bool _e12 = finite(v_1.z);
        local_4 = _e12;
    } else {
        local_4 = false;
    }
    bool _e14 = local_4;
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Hit contact(vec2 base_1, vec2 velocity_1, float z_1, float fp_2, float max_ray, float t_1, float status_1, int steps_1, float span, int graph_3) {
    if (!(((t_1 > 0.0) && (t_1 < max_ray)))) {
        S1_Hit _e16 = missed(3.0, steps_1);
        return _e16;
    }
    vec4 _e17 = relief_limits(graph_3);
    float finest = _e17.y;
    vec2 uv_3 = (base_1 + (velocity_1 * t_1));
    float step_ = max((finest * 0.01), min((fp_2 * 0.25), (finest * 0.25)));
    vec4 _e30 = relief_size(graph_3);
    vec2 d_6 = (vec2(step_) / _e30.xy);
    float _e37 = height((uv_3 + vec2(d_6.x, 0.0)), fp_2, graph_3);
    float _e42 = height((uv_3 - vec2(d_6.x, 0.0)), fp_2, graph_3);
    float hx = ((_e37 - _e42) / (2.0 * step_));
    float _e51 = height((uv_3 + vec2(0.0, d_6.y)), fp_2, graph_3);
    float _e56 = height((uv_3 - vec2(0.0, d_6.y)), fp_2, graph_3);
    float hy = ((_e51 - _e56) / (2.0 * step_));
    vec3 n_1 = normalize(vec3(-(hx), -(hy), 1.0));
    bool _e66 = finite3_(n_1);
    if (!(_e66)) {
        S1_Hit _e69 = missed(3.0, steps_1);
        return _e69;
    }
    float _e71 = above(base_1, velocity_1, t_1, z_1, fp_2, graph_3);
    return S1_Hit(vec4(t_1, status_1, float(steps_1), abs(_e71)), vec4(n_1, span));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Hit trace(vec4 q_1, vec4 d_1, int graph_4) {
    bool local_5 = false;
    bool local_6 = false;
    vec2 stack[24] = vec2[24](vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0), vec2(0.0));
    int top = 1;
    int steps_2 = 0;
    float t_2 = 0.0;
    float best = 0.0;
    float e_1 = 0.0;
    vec4 _e3 = relief_limits(graph_4);
    vec4 _e4 = relief_size(graph_4);
    float norm = dot(d_1.xyz, d_1.xyz);
    bool _e9 = finite2_(q_1.xy);
    if (!(!(_e9))) {
        bool _e15 = finite2_(q_1.zw);
        local_5 = !(_e15);
    } else {
        local_5 = true;
    }
    bool _e18 = local_5;
    if (!(((_e18 || (q_1.z < 0.0)) || (q_1.w <= 0.0)))) {
        bool _e30 = finite(norm);
        local_6 = !(_e30);
    } else {
        local_6 = true;
    }
    bool _e33 = local_6;
    if (((_e33 || (abs((norm - 1.0)) > 0.001)) || (d_1.w != 0.0))) {
        S1_Hit _e46 = missed(0.0, 0);
        return _e46;
    }
    if ((((abs(q_1.x) * _e4.z) >= 65536.0) || ((abs(q_1.y) * _e4.w) >= 65536.0))) {
        S1_Hit _e62 = missed(0.0, 0);
        return _e62;
    }
    if ((d_1.z < 0.6)) {
        S1_Hit _e68 = missed(1.0, 0);
        return _e68;
    }
    float bound = _e3.x;
    float near = max(1e-12, (bound * 0.0005));
    float far_1 = min((bound / d_1.z), q_1.w);
    if (!((far_1 > near))) {
        S1_Hit _e82 = missed(1.0, 0);
        return _e82;
    }
    vec2 velocity_2 = (d_1.xy / _e4.xy);
    if (((((abs(velocity_2.x) * far_1) * _e4.z) >= 4096.0) || (((abs(velocity_2.y) * far_1) * _e4.w) >= 4096.0))) {
        S1_Hit _e103 = missed(3.0, 0);
        return _e103;
    }
    float _e105 = morph_fract(q_1.x);
    float _e107 = morph_fract(q_1.y);
    vec2 base_2 = vec2(_e105, _e107);
    float _e109 = footprint_of(q_1, d_1, far_1, graph_4);
    stack[0] = vec2(near, far_1);
    while(true) {
        int _e166 = top;
        int _e169 = steps_2;
        if (((_e166 != 0) && (_e169 < 128))) {
        } else {
            break;
        }
        {
            int _e173 = top;
            top = (_e173 - 1);
            int _e176 = steps_2;
            steps_2 = (_e176 + 1);
            int _e179 = top;
            vec2 part_2 = stack[_e179];
            float span_1 = (part_2.y - part_2.x);
            float mid = (part_2.x + (0.5 * span_1));
            vec2 _e195 = relief((base_2 + (velocity_2 * mid)), ((abs(velocity_2) * span_1) * 0.5), _e109, graph_4);
            float upper = (((2.0 * min(1.0, (_e195.x + _e195.y))) - 1.0) * bound);
            float lower = (((2.0 * max(0.0, (_e195.x - _e195.y))) - 1.0) * bound);
            float rounding = (bound * 1e-5);
            if ((((upper + rounding) < (part_2.x * d_1.z)) || ((lower - rounding) > (part_2.y * d_1.z)))) {
                continue;
            }
            if ((span_1 <= near)) {
                float _e232 = above(base_2, velocity_2, part_2.x, d_1.z, _e109, graph_4);
                float _e235 = above(base_2, velocity_2, part_2.y, d_1.z, _e109, graph_4);
                if ((((_e232 >= 0.0) && (_e235 <= 0.0)) || ((_e232 <= 0.0) && (_e235 >= 0.0)))) {
                    t_2 = part_2.y;
                    if ((_e232 != _e235)) {
                        t_2 = (part_2.x + (span_1 * clamp((_e232 / (_e232 - _e235)), 0.0, 1.0)));
                    }
                    float _e260 = t_2;
                    int _e262 = steps_2;
                    S1_Hit _e263 = contact(base_2, velocity_2, d_1.z, _e109, q_1.w, _e260, 2.0, _e262, span_1, graph_4);
                    return _e263;
                }
                float _e265 = above(base_2, velocity_2, mid, d_1.z, _e109, graph_4);
                best = part_2.y;
                e_1 = abs(_e235);
                float _e271 = e_1;
                if ((abs(_e265) < _e271)) {
                    best = mid;
                    e_1 = abs(_e265);
                }
                float _e275 = e_1;
                if ((abs(_e232) < _e275)) {
                    best = part_2.x;
                    e_1 = abs(_e232);
                }
                float _e279 = e_1;
                if ((_e279 <= (near * d_1.z))) {
                    float _e285 = best;
                    int _e287 = steps_2;
                    S1_Hit _e288 = contact(base_2, velocity_2, d_1.z, _e109, q_1.w, _e285, 4.0, _e287, span_1, graph_4);
                    return _e288;
                }
                int _e290 = steps_2;
                S1_Hit _e291 = missed(3.0, _e290);
                return _e291;
            }
            int _e292 = top;
            if (((((_e292 + 2) > 24) || (mid == part_2.x)) || (mid == part_2.y))) {
                int _e304 = steps_2;
                S1_Hit _e305 = missed(3.0, _e304);
                return _e305;
            }
            int _e306 = top;
            stack[_e306] = vec2(part_2.x, mid);
            int _e310 = top;
            stack[(_e310 + 1)] = vec2(mid, part_2.y);
            int _e316 = top;
            top = (_e316 + 2);
        }
    }
    int _e319 = top;
    int _e325 = steps_2;
    S1_Hit _e326 = missed(((_e319 != 0) ? 3.0 : 1.0), _e325);
    return _e326;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint i = id.x;
    uint _e5 = b_params.count.x;
    if ((i >= _e5)) {
        return;
    }
    vec4 _e11 = b_rays[(i * 2u)];
    vec4 _e18 = b_rays[((i * 2u) + 1u)];
    S1_Hit _e20 = trace(_e11, _e18, 0);
    b_results[(i * 2u)] = _e20.hit;
    b_results[((i * 2u) + 1u)] = _e20.normal;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Hit {
    vec4 hit;
    vec4 normal;
};
struct Params {
    uvec4 count;
};
struct S1_Pair {
    S1_Hit now;
    S1_Hit before;
    vec4 same;
};
layout(std430, binding = 0) buffer Block0 { vec4 b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(bool good_ray(vec4 q_2, vec4 d_2, int graph_5) {
    bool local_7 = false;
    bool local_8 = false;
    vec4 _e3 = relief_size(graph_5);
    float norm_1 = dot(d_2.xyz, d_2.xyz);
    bool _e8 = finite2_(q_2.xy);
    if (_e8) {
        bool _e12 = finite2_(q_2.zw);
        local_7 = _e12;
    } else {
        local_7 = false;
    }
    bool _e14 = local_7;
    if (((_e14 && (q_2.z >= 0.0)) && (q_2.w > 0.0))) {
        bool _e25 = finite(norm_1);
        local_8 = _e25;
    } else {
        local_8 = false;
    }
    bool _e27 = local_8;
    return ((((_e27 && (abs((norm_1 - 1.0)) <= 0.001)) && (d_2.w == 0.0)) && ((abs(q_2.x) * _e3.z) < 65536.0)) && ((abs(q_2.y) * _e3.w) < 65536.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(float shows(float fp_3, float cosine, int graph_6) {
    float part = 1.0;
    if (!(((fp_3 >= 0.0) && (fp_3 <= 3.4028235e38)))) {
        return 0.0;
    }
    vec4 _e10 = relief_limits(graph_6);
    if ((_e10.w < 0.5)) {
        if ((_e10.z <= 0.0)) {
            return 0.0;
        }
        if ((fp_3 > 0.0)) {
            part = smoothstep(1.0, 3.0, (_e10.z / fp_3));
        }
    }
    float _e30 = part;
    return (smoothstep(0.6, 0.8, cosine) * _e30);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool fine_enough(vec4 q_3, vec4 d_3, int graph_7) {
    bool local_9 = false;
    if ((d_3.z < 0.8)) {
        return false;
    }
    vec4 _e7 = relief_limits(graph_7);
    float _e13 = footprint_of(q_3, d_3, min((_e7.x / d_3.z), q_3.w), graph_7);
    bool _e14 = finite(_e13);
    if (((_e14 && (_e7.y > 0.0)) && (_e13 <= _e7.y))) {
        float _e25 = shows(_e13, d_3.z, graph_7);
        local_9 = (_e25 == 1.0);
    } else {
        local_9 = false;
    }
    bool _e29 = local_9;
    return _e29;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool sure(S1_Hit r, int graph_8) {
    bool local_10 = false;
    bool local_11 = false;
    vec4 _e2 = relief_limits(graph_8);
    float bound_1 = _e2.x;
    if ((r.hit.y == 2.0)) {
        bool _e12 = finite(r.hit.x);
        local_10 = _e12;
    } else {
        local_10 = false;
    }
    bool _e14 = local_10;
    if ((((((((_e14 && (r.hit.x > 0.0)) && (r.hit.z >= 1.0)) && (r.hit.z <= 128.0)) && (r.hit.w >= 0.0)) && (r.hit.w <= (bound_1 * 0.001))) && (r.normal.w > 0.0)) && (r.normal.w <= max(1e-12, (bound_1 * 0.0005))))) {
        bool _e58 = finite3_(r.normal.xyz);
        local_11 = _e58;
    } else {
        local_11 = false;
    }
    bool _e60 = local_11;
    return _e60;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Pair trace_both(vec4 a_1, vec4 da, vec4 b, vec4 db, int graph_9) {
    S1_Pair r_1 = S1_Pair(S1_Hit(vec4(0.0), vec4(0.0)), S1_Hit(vec4(0.0), vec4(0.0)), vec4(0.0));
    bool local_12 = false;
    bool local_13 = false;
    bool local_14 = false;
    S1_Hit _e7 = missed(0.0, 0);
    S1_Hit _e10 = missed(0.0, 0);
    r_1 = S1_Pair(_e7, _e10, vec4(0.0));
    bool _e15 = good_ray(a_1, da, graph_9);
    if (!(!(_e15))) {
        bool _e20 = good_ray(b, db, graph_9);
        local_12 = !(_e20);
    } else {
        local_12 = true;
    }
    bool _e23 = local_12;
    if (_e23) {
        S1_Pair _e24 = r_1;
        return _e24;
    }
    r_1.same = vec4(1.0, 0.0, 0.0, 0.0);
    bool _e31 = fine_enough(a_1, da, graph_9);
    if (!(!(_e31))) {
        bool _e36 = fine_enough(b, db, graph_9);
        local_13 = !(_e36);
    } else {
        local_13 = true;
    }
    bool _e39 = local_13;
    if (_e39) {
        S1_Pair _e40 = r_1;
        return _e40;
    }
    S1_Hit _e42 = trace(a_1, da, graph_9);
    r_1.now = _e42;
    r_1.same = vec4(2.0, 0.0, 0.0, 0.0);
    S1_Hit _e50 = r_1.now;
    bool _e51 = sure(_e50, graph_9);
    if (!(_e51)) {
        S1_Pair _e53 = r_1;
        return _e53;
    }
    S1_Hit _e55 = trace(b, db, graph_9);
    r_1.before = _e55;
    r_1.same = vec4(3.0, 0.0, 0.0, 0.0);
    S1_Hit _e63 = r_1.before;
    bool _e64 = sure(_e63, graph_9);
    if (!(_e64)) {
        S1_Pair _e66 = r_1;
        return _e66;
    }
    float ta = r_1.now.hit.x;
    float tb = r_1.before.hit.x;
    vec4 _e75 = relief_size(graph_9);
    vec2 m = _e75.xy;
    vec3 delta = vec3(((((b.x - a_1.x) * m.x) + (db.x * tb)) - (da.x * ta)), ((((b.y - a_1.y) * m.y) + (db.y * tb)) - (da.y * ta)), ((db.z * tb) - (da.z * ta)));
    float largest = max(((abs(a_1.x) + abs(b.x)) * m.x), ((abs(a_1.y) + abs(b.y)) * m.y));
    float _e123 = r_1.now.normal.w;
    float _e127 = r_1.before.normal.w;
    float reserve = ((_e123 + _e127) + (2e-6 * ((largest + ta) + tb)));
    float apart = length(delta);
    vec4 _e135 = relief_limits(graph_9);
    float limit = min(5e-5, (_e135.y / 64.0));
    bool _e141 = finite(apart);
    if (_e141) {
        bool _e144 = finite(reserve);
        local_14 = _e144;
    } else {
        local_14 = false;
    }
    bool _e146 = local_14;
    vec4 _e155 = r_1.now.normal;
    vec4 _e159 = r_1.before.normal;
    bool agree = (((_e146 && (limit > 0.0)) && ((apart + reserve) <= limit)) && (dot(_e155.xyz, _e159.xyz) >= 0.99));
    r_1.same = vec4((agree ? 5.0 : 4.0), apart, reserve, limit);
    S1_Pair _e170 = r_1;
    return _e170;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint i = id_1.x;
    uint _e5 = b_params.count.x;
    if ((i >= _e5)) {
        return;
    }
    uint from = (i * 4u);
    vec4 _e11 = b_rays[from];
    vec4 _e16 = b_rays[(from + 1u)];
    vec4 _e21 = b_rays[(from + 2u)];
    vec4 _e26 = b_rays[(from + 3u)];
    S1_Pair _e28 = trace_both(_e11, _e16, _e21, _e26, 0);
    uint to = (i * 5u);
    b_results[to] = _e28.now.hit;
    b_results[(to + 1u)] = _e28.now.normal;
    b_results[(to + 2u)] = _e28.before.hit;
    b_results[(to + 3u)] = _e28.before.normal;
    b_results[(to + 4u)] = _e28.same;
    return;
}

)")};

inline Kernel one() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22}), 2};
}

inline Kernel both() {
    return {joined(kMetal, {0, 1, 22, 2, 7, 4, 5, 6, 23, 3, 9, 24, 25, 8, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 26, 27, 28}),
            joined(kGlsl, {0, 23, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 24, 25, 26, 27, 28, 29}), 2};
}

} // namespace nemi::compute::macro_trace_check
