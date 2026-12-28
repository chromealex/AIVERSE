// Made by tools/fledge/shaders.py from prisma_rays.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::prisma_rays {

namespace ambient_occlusion {

inline constexpr const char* kVertex = R"(
struct S1_Corner {
    vec4 position;
    vec2 at;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    S1_Corner _tmp_return = S1_Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.at;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct S1_Corner {
    vec4 position;
    vec2 at;
};
struct S1_Space {
    vec4 px;
    vec4 p0_;
    vec4 p1_;
    vec4 p2_;
    vec4 p3_;
    vec4 vp0_;
    vec4 vp1_;
    vec4 vp2_;
    vec4 vp3_;
    vec4 ivp0_;
    vec4 ivp1_;
    vec4 ivp2_;
    vec4 ivp3_;
    vec4 cam;
};
layout(std140) uniform U0 { S1_Space u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

vec3 world(vec2 sp, float d, S1_Space u) {
    float z = ((u.cam.w > 0.5) ? d : ((d * 2.0) - 1.0));
    vec4 h = ((((u.ivp0_ * ((sp.x * 2.0) - 1.0)) + (u.ivp1_ * ((sp.y * 2.0) - 1.0))) + (u.ivp2_ * z)) + u.ivp3_);
    return (h.xyz / vec3(((abs(h.w) > 1e-7) ? h.w : 1e-7)));
}

vec3 projected(vec3 p, S1_Space u_1) {
    vec4 c_1 = ((((u_1.vp0_ * p.x) + (u_1.vp1_ * p.y)) + (u_1.vp2_ * p.z)) + u_1.vp3_);
    vec3 n_1 = (c_1.xyz / vec3(((c_1.w > 1e-7) ? c_1.w : 1e-7)));
    return vec3(((n_1.xy * 0.5) + vec2(0.5)), ((u_1.cam.w > 0.5) ? n_1.z : ((n_1.z * 0.5) + 0.5)));
}

void main() {
    S1_Corner corner_var = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec3 P = vec3(0.0);
    vec3 N = vec3(0.0);
    float occlusion = 0.0;
    float samples = 0.0;
    int i = 0;
    vec2 dir = vec2(0.0);
    int j = 0;
    vec2 q = vec2(0.0);
    float ao = 0.0;
    S1_Space u_2 = u0;
    vec2 s = corner_var.at;
    vec2 center = ((floor(((s / u_2.p2_.xy) + vec2(0.001))) + vec2(0.5)) * u_2.p2_.xy);
    vec2 _e19 = turned(center, u_2.px.z);
    vec4 _e23 = textureLod(tex0, vec2(_e19), 0.0);
    float d_2 = _e23.x;
    if ((d_2 >= 0.99999)) {
        _fs2p_location0 = vec4(1.0, 1.0, 0.0, 1.0);
        return;
    }
    vec3 _e32 = world(center, d_2, u_2);
    P = _e32;
    vec2 e = (u_2.p2_.xy * 3.0);
    vec2 _e46 = turned((center + vec2(e.x, 0.0)), u_2.px.z);
    vec4 _e48 = textureLod(tex0, vec2(_e46), 0.0);
    float d_r = _e48.x;
    vec2 _e58 = turned((center - vec2(e.x, 0.0)), u_2.px.z);
    vec4 _e60 = textureLod(tex0, vec2(_e58), 0.0);
    float d_l = _e60.x;
    vec2 _e70 = turned((center + vec2(0.0, e.y)), u_2.px.z);
    vec4 _e72 = textureLod(tex0, vec2(_e70), 0.0);
    float d_u = _e72.x;
    vec2 _e82 = turned((center - vec2(0.0, e.y)), u_2.px.z);
    vec4 _e84 = textureLod(tex0, vec2(_e82), 0.0);
    float d_d = _e84.x;
    vec3 _e90 = world((center + vec2(e.x, 0.0)), d_r, u_2);
    vec3 _e95 = world((center - vec2(e.x, 0.0)), d_l, u_2);
    vec3 _e100 = world((center + vec2(0.0, e.y)), d_u, u_2);
    vec3 _e105 = world((center - vec2(0.0, e.y)), d_d, u_2);
    vec3 _e106 = P;
    vec3 _e108 = P;
    vec3 ddx = ((abs((d_r - d_2)) < abs((d_2 - d_l))) ? (_e90 - _e108) : (_e106 - _e95));
    vec3 _e116 = P;
    vec3 _e118 = P;
    vec3 ddy = ((abs((d_u - d_2)) < abs((d_2 - d_d))) ? (_e100 - _e118) : (_e116 - _e105));
    vec3 normal = cross(ddx, ddy);
    float normal_length = length(normal);
    if ((normal_length < 1e-12)) {
        _fs2p_location0 = vec4(1.0, 0.0, 0.0, 1.0);
        return;
    }
    N = (normal / vec3(normal_length));
    vec3 _e140 = P;
    vec3 to_cam = (u_2.cam.xyz - _e140);
    float view_dist = length(to_cam);
    vec3 V = (to_cam / vec3(max(view_dist, 0.0001)));
    vec3 _e147 = N;
    if ((dot(_e147, V) < 0.0)) {
        vec3 _e151 = N;
        N = -(_e151);
    }
    vec3 T = normalize(cross(V, ((abs(V.y) < 0.95) ? vec3(0.0, 1.0, 0.0) : vec3(1.0, 0.0, 0.0))));
    vec3 _e168 = P;
    vec3 _e173 = projected((_e168 + (T * u_2.p0_.x)), u_2);
    vec2 rs = (_e173.xy - center);
    float radius_px = min(length((rs / u_2.p2_.xy)), u_2.p1_.w);
    if ((radius_px < 1.0)) {
        _fs2p_location0 = vec4(1.0, 0.0, 0.0, 1.0);
        return;
    }
    vec3 _e190 = P;
    vec3 _e191 = N;
    P = (_e190 + (_e191 * ((view_dist * 0.01) + (u_2.p0_.x * 0.02))));
    vec2 ao_texel = floor((s / u_2.px.xy));
    float noise = fract((52.982918 * fract(dot(ao_texel, vec2(0.06711056, 0.00583715)))));
    float noise2_ = fract((52.982918 * fract(dot((ao_texel + vec2(5.0, 3.0)), vec2(0.00583715, 0.06711056)))));
    float r2_ = (u_2.p0_.x * u_2.p0_.x);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e379 = i;
            i = (_e379 + 1);
        }
        loop_init = false;
        int _e237 = i;
        if ((_e237 < 8)) {
        } else {
            break;
        }
        {
            int _e239 = i;
            if ((float(_e239) >= u_2.p1_.x)) {
                break;
            }
            int _e244 = i;
            float angle = (((float(_e244) + noise) * 6.2831855) / u_2.p1_.x);
            dir = vec2(cos(angle), sin(angle));
            j = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e376 = j;
                    j = (_e376 + 1);
                }
                loop_init_1 = false;
                int _e259 = j;
                if ((_e259 < 8)) {
                } else {
                    break;
                }
                {
                    int _e261 = j;
                    if ((float(_e261) >= u_2.p1_.y)) {
                        break;
                    }
                    int _e266 = j;
                    float t_1 = (((float(_e266) + 0.5) + (noise2_ * 0.5)) / u_2.p1_.y);
                    vec2 _e276 = dir;
                    q = (center + ((_e276 * u_2.p2_.xy) * (radius_px * t_1)));
                    float _e285 = dir.x;
                    float _e289 = dir.y;
                    float _e294 = dir.x;
                    float _e298 = dir.y;
                    dir = vec2(((-0.7373689 * _e285) - (0.6754903 * _e289)), ((0.6754903 * _e294) - (0.7373689 * _e298)));
                    float _e304 = q.x;
                    float _e308 = q.y;
                    float _e313 = q.x;
                    float _e318 = q.y;
                    if (((((_e304 < 0.0) || (_e308 < 0.0)) || (_e313 > 1.0)) || (_e318 > 1.0))) {
                        continue;
                    }
                    vec2 _e322 = q;
                    q = ((floor((_e322 / u_2.p2_.xy)) + vec2(0.5)) * u_2.p2_.xy);
                    vec2 _e335 = q;
                    vec2 _e338 = turned(_e335, u_2.px.z);
                    vec4 _e340 = textureLod(tex0, vec2(_e338), 0.0);
                    float ds = _e340.x;
                    if ((ds >= 0.99999)) {
                        float _e344 = samples;
                        samples = (_e344 + 1.0);
                        continue;
                    }
                    vec2 _e347 = q;
                    vec3 _e348 = world(_e347, ds, u_2);
                    vec3 _e349 = P;
                    vec3 v = (_e348 - _e349);
                    float dist2_ = dot(v, v);
                    vec3 _e352 = N;
                    float cosine = (dot(_e352, v) / sqrt((dist2_ + 1e-6)));
                    float falloff = clamp((1.0 - (dist2_ / r2_)), 0.0, 1.0);
                    float _e364 = occlusion;
                    occlusion = (_e364 + (max((cosine - u_2.p0_.z), 0.0) * falloff));
                    float _e372 = samples;
                    samples = (_e372 + 1.0);
                }
            }
        }
    }
    float _e381 = occlusion;
    float _e382 = samples;
    ao = (1.0 - (((_e381 / max(_e382, 1.0)) * 2.0) * u_2.p0_.y));
    float _e394 = ao;
    ao = pow(clamp(_e394, 0.0, 1.0), u_2.p0_.w);
    float _e401 = ao;
    ao = mix(_e401, 1.0, smoothstep((u_2.p1_.z * 0.7), u_2.p1_.z, view_dist));
    float _e411 = ao;
    _fs2p_location0 = vec4(_e411, 0.0, 0.0, 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct S1_Space {
    float4 px;
    float4 p0;
    float4 p1;
    float4 p2;
    float4 p3;
    float4 vp0;
    float4 vp1;
    float4 vp2;
    float4 vp3;
    float4 ivp0;
    float4 ivp1;
    float4 ivp2;
    float4 ivp3;
    float4 cam;
};

inline __attribute__((always_inline)) S1_Corner corner(float2 at) {
    return S1_Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

struct screen_vertex_in {
    float2 at [[attribute(0)]];
};

vertex S1_Corner vs_main(screen_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return corner(at);
}

inline __attribute__((always_inline)) float2 turned(float2 at, float flip) {
    return float2(at.x, select(at.y, 1.0f - at.y, flip > 0.5f));
}

inline __attribute__((always_inline)) float3 world(float2 sp, float d, S1_Space u) {
    float z = select(d * 2.0f - 1.0f, d, u.cam.w > 0.5f);
    float4 h = u.ivp0 * (sp.x * 2.0f - 1.0f) + u.ivp1 * (sp.y * 2.0f - 1.0f) + u.ivp2 * z + u.ivp3;
    return h.xyz / select(1e-7f, h.w, abs(h.w) > 1e-7f);
}

inline __attribute__((always_inline)) float3 projected(float3 p, S1_Space u) {
    float4 c = u.vp0 * p.x + u.vp1 * p.y + u.vp2 * p.z + u.vp3;
    float3 n = c.xyz / select(1e-7f, c.w, c.w > 1e-7f);
    return float3(n.xy * 0.5f + 0.5f, select(n.z * 0.5f + 0.5f, n.z, u.cam.w > 0.5f));
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant S1_Space& u [[buffer(1)]], texture2d<float> depth [[texture(0)]], sampler depth_sampler [[sampler(0)]]) {
    float2 s = corner_var.at;
    float2 center = (floor(s / u.p2.xy + 0.001f) + 0.5f) * u.p2.xy;
    float2 uv = turned(center, u.px.z);
    float d = depth.sample(depth_sampler, uv, level(0.0f)).x;
    if (d >= 0.99999f) {
        return float4(1.0f, 1.0f, 0.0f, 1.0f);
    }
    float3 P = world(center, d, u);
    float2 e = u.p2.xy * 3.0f;
    float d_r = depth.sample(depth_sampler, turned(center + float2(e.x, 0.0f), u.px.z), level(0.0f)).x;
    float d_l = depth.sample(depth_sampler, turned(center - float2(e.x, 0.0f), u.px.z), level(0.0f)).x;
    float d_u = depth.sample(depth_sampler, turned(center + float2(0.0f, e.y), u.px.z), level(0.0f)).x;
    float d_d = depth.sample(depth_sampler, turned(center - float2(0.0f, e.y), u.px.z), level(0.0f)).x;
    float3 p_r = world(center + float2(e.x, 0.0f), d_r, u);
    float3 p_l = world(center - float2(e.x, 0.0f), d_l, u);
    float3 p_u = world(center + float2(0.0f, e.y), d_u, u);
    float3 p_d = world(center - float2(0.0f, e.y), d_d, u);
    float3 ddx = select(P - p_l, p_r - P, abs(d_r - d) < abs(d - d_l));
    float3 ddy = select(P - p_d, p_u - P, abs(d_u - d) < abs(d - d_d));
    float3 normal = cross(ddx, ddy);
    float normal_length = length(normal);
    if (normal_length < 1e-12f) {
        return float4(1.0f, 0.0f, 0.0f, 1.0f);
    }
    float3 N = normal / normal_length;
    float3 to_cam = u.cam.xyz - P;
    float view_dist = length(to_cam);
    float3 V = to_cam / max(view_dist, 0.0001f);
    if (dot(N, V) < 0.0f) {
        N = -N;
    }
    float3 T = normalize(cross(V, select(float3(1.0f, 0.0f, 0.0f), float3(0.0f, 1.0f, 0.0f), abs(V.y) < 0.95f)));
    float2 rs = projected(P + T * u.p0.x, u).xy - center;
    float radius_px = min(length(rs / u.p2.xy), u.p1.w);
    if (radius_px < 1.0f) {
        return float4(1.0f, 0.0f, 0.0f, 1.0f);
    }
    P = P + N * (view_dist * 0.01f + u.p0.x * 0.02f);
    float2 ao_texel = floor(s / u.px.xy);
    float noise = fract(52.982918f * fract(dot(ao_texel, float2(0.06711056f, 0.00583715f))));
    float noise2 = fract(52.982918f * fract(dot(ao_texel + float2(5.0f, 3.0f), float2(0.00583715f, 0.06711056f))));
    float occlusion = float(0.0f);
    float samples = float(0.0f);
    float r2 = u.p0.x * u.p0.x;
    for (int i = 0, i_end1 = 8; i < i_end1; i++) {
        if (float(i) >= u.p1.x) {
            break;
        }
        float angle = (float(i) + noise) * 6.2831855f / u.p1.x;
        float2 dir = float2(cos(angle), sin(angle));
        for (int j = 0, j_end2 = 8; j < j_end2; j++) {
            if (float(j) >= u.p1.y) {
                break;
            }
            float t = (float(j) + 0.5f + noise2 * 0.5f) / u.p1.y;
            float2 q = center + dir * u.p2.xy * (radius_px * t);
            dir = float2((-0.7373689f) * dir.x - 0.6754903f * dir.y, 0.6754903f * dir.x - 0.7373689f * dir.y);
            if ((((q.x < 0.0f) || (q.y < 0.0f)) || (q.x > 1.0f)) || (q.y > 1.0f)) {
                continue;
            }
            q = (floor(q / u.p2.xy) + 0.5f) * u.p2.xy;
            float ds = depth.sample(depth_sampler, turned(q, u.px.z), level(0.0f)).x;
            if (ds >= 0.99999f) {
                samples += 1.0f;
                continue;
            }
            float3 v = world(q, ds, u) - P;
            float dist2 = dot(v, v);
            float cosine = dot(N, v) / sqrt(dist2 + 1e-6f);
            float falloff = clamp(1.0f - dist2 / r2, 0.0f, 1.0f);
            occlusion += max(cosine - u.p0.z, 0.0f) * falloff;
            samples += 1.0f;
        }
    }
    float ao = 1.0f - occlusion / max(samples, 1.0f) * 2.0f * u.p0.y;
    ao = powr(clamp(ao, 0.0f, 1.0f), u.p0.w);
    ao = mix(ao, 1.0f, smoothstep(u.p1.z * 0.7f, u.p1.z, view_dist));
    return float4(ao, 0.0f, 0.0f, 1.0f);
}

inline __attribute__((always_inline)) float linear_depth(float d, float n, float f, float ortho) {
    if (ortho > 0.5f) {
        return mix(n, f, d);
    }
    return n * f / max(f - d * (f - n), 0.0001f);
}

inline __attribute__((always_inline)) float4 none(float4 color) {
    return color;
}

inline __attribute__((always_inline)) float ray_length(float len, float t, float k0, float k1) {
    return len * t * k1 / max(mix(k0, k1, t), 1e-8f);
}

inline __attribute__((always_inline)) float luma(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
}

inline __attribute__((always_inline)) float3 bounded(float3 light) {
    float3 c = max(light, float3(0.0f));
    float l = luma(c);
    return select(c, c * (32.0f / l), l > 32.0f);
}

inline __attribute__((always_inline)) float3 limited(float3 c, float lim) {
    float l = luma(c);
    return select(c, c * (lim / l), l > lim);
}
)");

} // namespace ambient_occlusion

namespace occlusion_apply {

inline constexpr const char* kVertex = R"(
struct S1_Corner {
    vec4 position;
    vec2 at;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    S1_Corner _tmp_return = S1_Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.at;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct S1_Corner {
    vec4 position;
    vec2 at;
};
struct S1_Space {
    vec4 px;
    vec4 p0_;
    vec4 p1_;
    vec4 p2_;
    vec4 p3_;
    vec4 vp0_;
    vec4 vp1_;
    vec4 vp2_;
    vec4 vp3_;
    vec4 ivp0_;
    vec4 ivp1_;
    vec4 ivp2_;
    vec4 ivp3_;
    vec4 cam;
};
layout(std140) uniform U0 { S1_Space u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

float linear_depth(float d_1, float n, float f, float ortho) {
    if ((ortho > 0.5)) {
        return mix(n, f, d_1);
    }
    return ((n * f) / max((f - (d_1 * (f - n))), 0.0001));
}

void main() {
    S1_Corner corner_var_1 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    float sum = 0.0;
    float weight = 0.0;
    int y = -1;
    int x = 0;
    S1_Space u_2 = u0;
    vec2 s = corner_var_1.at;
    vec2 _e6 = turned(s, u_2.px.z);
    vec4 color_1 = textureLod(tex0, vec2(_e6), 0.0);
    vec4 _e14 = textureLod(tex2, vec2(_e6), 0.0);
    float d_2 = _e14.x;
    if ((d_2 >= 0.99999)) {
        _fs2p_location0 = color_1;
        return;
    }
    float _e24 = linear_depth(d_2, u_2.p0_.z, u_2.p0_.w, u_2.p1_.x);
    vec2 grid = ((s / u_2.p0_.xy) - vec2(0.5));
    vec2 base = floor(grid);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e144 = y;
            y = (_e144 + 1);
        }
        loop_init = false;
        int _e39 = y;
        if ((_e39 < 3)) {
        } else {
            break;
        }
        {
            x = -1;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e141 = x;
                    x = (_e141 + 1);
                }
                loop_init_1 = false;
                int _e44 = x;
                if ((_e44 < 3)) {
                } else {
                    break;
                }
                {
                    int _e46 = x;
                    int _e48 = y;
                    vec2 tap = (base + vec2(float(_e46), float(_e48)));
                    vec2 q_1 = ((tap + vec2(0.5)) * u_2.p0_.xy);
                    if (((((q_1.x < 0.0) || (q_1.y < 0.0)) || (q_1.x >= 1.0)) || (q_1.y >= 1.0))) {
                        continue;
                    }
                    vec2 receiver = ((floor(((q_1 / u_2.px.xy) + vec2(0.001))) + vec2(0.5)) * u_2.px.xy);
                    vec2 _e90 = turned(q_1, u_2.px.z);
                    vec4 _e92 = textureLod(tex1, vec2(_e90), 0.0);
                    float a = _e92.x;
                    vec2 _e98 = turned(receiver, u_2.px.z);
                    vec4 _e100 = textureLod(tex2, vec2(_e98), 0.0);
                    float _e108 = linear_depth(_e100.x, u_2.p0_.z, u_2.p0_.w, u_2.p1_.x);
                    vec2 delta = ((receiver - s) / u_2.p0_.xy);
                    vec2 spatial = max(vec2(0.0), (vec2(1.0) - ((0.25 * delta) * delta)));
                    float w = ((spatial.x * spatial.y) * exp((-(abs((_e108 - _e24))) / max((_e24 * 0.03), 0.001))));
                    float _e135 = sum;
                    sum = (_e135 + (a * w));
                    float _e138 = weight;
                    weight = (_e138 + w);
                }
            }
        }
    }
    float _e146 = sum;
    float _e147 = weight;
    float _e151 = weight;
    float ao_1 = mix(1.0, (_e146 / max(_e147, 0.0001)), smoothstep(0.001, 0.05, _e151));
    _fs2p_location0 = vec4(mix((u_2.p2_.xyz * color_1.xyz), color_1.xyz, ao_1), color_1.w);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct S1_Space {
    float4 px;
    float4 p0;
    float4 p1;
    float4 p2;
    float4 p3;
    float4 vp0;
    float4 vp1;
    float4 vp2;
    float4 vp3;
    float4 ivp0;
    float4 ivp1;
    float4 ivp2;
    float4 ivp3;
    float4 cam;
};

inline __attribute__((always_inline)) S1_Corner corner(float2 at) {
    return S1_Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

struct screen_vertex_in {
    float2 at [[attribute(0)]];
};

vertex S1_Corner vs_main(screen_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return corner(at);
}

inline __attribute__((always_inline)) float2 turned(float2 at, float flip) {
    return float2(at.x, select(at.y, 1.0f - at.y, flip > 0.5f));
}

inline __attribute__((always_inline)) float3 world(float2 sp, float d, S1_Space u) {
    float z = select(d * 2.0f - 1.0f, d, u.cam.w > 0.5f);
    float4 h = u.ivp0 * (sp.x * 2.0f - 1.0f) + u.ivp1 * (sp.y * 2.0f - 1.0f) + u.ivp2 * z + u.ivp3;
    return h.xyz / select(1e-7f, h.w, abs(h.w) > 1e-7f);
}

inline __attribute__((always_inline)) float3 projected(float3 p, S1_Space u) {
    float4 c = u.vp0 * p.x + u.vp1 * p.y + u.vp2 * p.z + u.vp3;
    float3 n = c.xyz / select(1e-7f, c.w, c.w > 1e-7f);
    return float3(n.xy * 0.5f + 0.5f, select(n.z * 0.5f + 0.5f, n.z, u.cam.w > 0.5f));
}

inline __attribute__((always_inline)) float linear_depth(float d, float n, float f, float ortho) {
    if (ortho > 0.5f) {
        return mix(n, f, d);
    }
    return n * f / max(f - d * (f - n), 0.0001f);
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant S1_Space& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> occlusion [[texture(1)]], sampler occlusion_sampler [[sampler(1)]], texture2d<float> depth [[texture(2)]], sampler depth_sampler [[sampler(2)]]) {
    float2 s = corner_var.at;
    float2 uv = turned(s, u.px.z);
    float4 color = picture.sample(picture_sampler, uv, level(0.0f));
    float d = depth.sample(depth_sampler, uv, level(0.0f)).x;
    if (d >= 0.99999f) {
        return color;
    }
    float z = linear_depth(d, u.p0.z, u.p0.w, u.p1.x);
    float sum = float(0.0f);
    float weight = float(0.0f);
    float2 grid = s / u.p0.xy - 0.5f;
    float2 base = floor(grid);
    for (int y = (-1), y_end3 = 3; y < y_end3; y++) {
        for (int x = (-1), x_end4 = 3; x < x_end4; x++) {
            float2 tap = base + float2(float(x), float(y));
            float2 q = (tap + 0.5f) * u.p0.xy;
            if ((((q.x < 0.0f) || (q.y < 0.0f)) || (q.x >= 1.0f)) || (q.y >= 1.0f)) {
                continue;
            }
            float2 receiver = (floor(q / u.px.xy + 0.001f) + 0.5f) * u.px.xy;
            float a = occlusion.sample(occlusion_sampler, turned(q, u.px.z), level(0.0f)).x;
            float zq = linear_depth(depth.sample(depth_sampler, turned(receiver, u.px.z), level(0.0f)).x, u.p0.z, u.p0.w, u.p1.x);
            float2 delta = (receiver - s) / u.p0.xy;
            float2 spatial = max(float2(0.0f), float2(1.0f) - 0.25f * delta * delta);
            float w = spatial.x * spatial.y * exp((-abs(zq - z)) / max(z * 0.03f, 0.001f));
            sum += a * w;
            weight += w;
        }
    }
    float ao = mix(1.0f, sum / max(weight, 0.0001f), smoothstep(0.001f, 0.05f, weight));
    return float4(mix(u.p2.xyz * color.xyz, color.xyz, ao), color.w);
}

inline __attribute__((always_inline)) float4 none(float4 color) {
    return color;
}

inline __attribute__((always_inline)) float ray_length(float len, float t, float k0, float k1) {
    return len * t * k1 / max(mix(k0, k1, t), 1e-8f);
}

inline __attribute__((always_inline)) float luma(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
}

inline __attribute__((always_inline)) float3 bounded(float3 light) {
    float3 c = max(light, float3(0.0f));
    float l = luma(c);
    return select(c, c * (32.0f / l), l > 32.0f);
}

inline __attribute__((always_inline)) float3 limited(float3 c, float lim) {
    float l = luma(c);
    return select(c, c * (lim / l), l > lim);
}
)");

} // namespace occlusion_apply

namespace reflections {

inline constexpr const char* kVertex = R"(
struct S1_Corner {
    vec4 position;
    vec2 at;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    S1_Corner _tmp_return = S1_Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.at;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct S1_Corner {
    vec4 position;
    vec2 at;
};
struct S1_Space {
    vec4 px;
    vec4 p0_;
    vec4 p1_;
    vec4 p2_;
    vec4 p3_;
    vec4 vp0_;
    vec4 vp1_;
    vec4 vp2_;
    vec4 vp3_;
    vec4 ivp0_;
    vec4 ivp1_;
    vec4 ivp2_;
    vec4 ivp3_;
    vec4 cam;
};
layout(std140) uniform U0 { S1_Space u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

vec3 world(vec2 sp, float d, S1_Space u) {
    float z = ((u.cam.w > 0.5) ? d : ((d * 2.0) - 1.0));
    vec4 h = ((((u.ivp0_ * ((sp.x * 2.0) - 1.0)) + (u.ivp1_ * ((sp.y * 2.0) - 1.0))) + (u.ivp2_ * z)) + u.ivp3_);
    return (h.xyz / vec3(((abs(h.w) > 1e-7) ? h.w : 1e-7)));
}

vec3 projected(vec3 p, S1_Space u_1) {
    vec4 c_1 = ((((u_1.vp0_ * p.x) + (u_1.vp1_ * p.y)) + (u_1.vp2_ * p.z)) + u_1.vp3_);
    vec3 n_1 = (c_1.xyz / vec3(((c_1.w > 1e-7) ? c_1.w : 1e-7)));
    return vec3(((n_1.xy * 0.5) + vec2(0.5)), ((u_1.cam.w > 0.5) ? n_1.z : ((n_1.z * 0.5) + 0.5)));
}

vec4 none(vec4 color) {
    return color;
}

float ray_length(float len_1, float t, float k0_, float k1_) {
    return (((len_1 * t) * k1_) / max(mix(k0_, k1_, t), 1e-8));
}

float luma(vec3 c) {
    return dot(c, vec3(0.2126, 0.7152, 0.0722));
}

vec3 bounded(vec3 light) {
    vec3 c_2 = max(light, vec3(0.0));
    float _e4 = luma(c_2);
    return ((_e4 > 32.0) ? (c_2 * (32.0 / _e4)) : c_2);
}

void main() {
    S1_Corner corner_var_2 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec3 P_1 = vec3(0.0);
    vec3 N_1 = vec3(0.0);
    float rough = 0.0;
    float metal = 0.0;
    float fades = 1.0;
    float len = 0.0;
    float t_end = 1.0;
    float prev_t = 0.0;
    float prev_z = 0.0;
    bool front = true;
    vec2 hit_uv = vec2(-1.0);
    float hit_d = 0.0;
    float hit_conf = 0.0;
    int i_1 = 0;
    float lo = 0.0;
    float hi = 0.0;
    int k = 0;
    bool local = false;
    float fade = 0.0;
    vec3 reflected = vec3(0.0);
    vec3 acc = vec3(0.0);
    int k_1 = 0;
    S1_Space u_2 = u0;
    vec2 s = corner_var_2.at;
    vec2 _e6 = turned(s, u_2.px.z);
    vec4 color_1 = textureLod(tex0, vec2(_e6), 0.0);
    vec4 _e14 = textureLod(tex1, vec2(_e6), 0.0);
    float d_2 = _e14.x;
    if (((d_2 >= 0.99999) || (u_2.p0_.x <= 0.0))) {
        vec4 _e23 = none(color_1);
        _fs2p_location0 = _e23;
        return;
    }
    vec3 _e24 = world(s, d_2, u_2);
    P_1 = _e24;
    vec2 e = u_2.p2_.xy;
    vec2 _e36 = turned((s + vec2(e.x, 0.0)), u_2.px.z);
    vec4 _e38 = textureLod(tex1, vec2(_e36), 0.0);
    float d_r = _e38.x;
    vec2 _e48 = turned((s - vec2(e.x, 0.0)), u_2.px.z);
    vec4 _e50 = textureLod(tex1, vec2(_e48), 0.0);
    float d_l = _e50.x;
    vec2 _e60 = turned((s + vec2(0.0, e.y)), u_2.px.z);
    vec4 _e62 = textureLod(tex1, vec2(_e60), 0.0);
    float d_u = _e62.x;
    vec2 _e72 = turned((s - vec2(0.0, e.y)), u_2.px.z);
    vec4 _e74 = textureLod(tex1, vec2(_e72), 0.0);
    float d_d = _e74.x;
    vec3 _e80 = world((s + vec2(e.x, 0.0)), d_r, u_2);
    vec3 _e85 = world((s - vec2(e.x, 0.0)), d_l, u_2);
    vec3 _e90 = world((s + vec2(0.0, e.y)), d_u, u_2);
    vec3 _e95 = world((s - vec2(0.0, e.y)), d_d, u_2);
    vec3 _e96 = P_1;
    vec3 _e98 = P_1;
    vec3 ddx = ((abs((d_r - d_2)) < abs((d_2 - d_l))) ? (_e80 - _e98) : (_e96 - _e85));
    vec3 _e106 = P_1;
    vec3 _e108 = P_1;
    vec3 ddy = ((abs((d_u - d_2)) < abs((d_2 - d_d))) ? (_e90 - _e108) : (_e106 - _e95));
    N_1 = normalize(cross(ddx, ddy));
    rough = u_2.p2_.z;
    vec3 _e129 = P_1;
    vec3 to_cam = (u_2.cam.xyz - _e129);
    float view_dist = length(to_cam);
    vec3 V = (to_cam / vec3(max(view_dist, 0.0001)));
    vec3 _e136 = N_1;
    if ((dot(_e136, V) < 0.0)) {
        vec3 _e140 = N_1;
        N_1 = -(_e140);
    }
    float _e143 = N_1.y;
    if ((_e143 < u_2.p1_.x)) {
        vec4 _e147 = none(color_1);
        _fs2p_location0 = _e147;
        return;
    }
    vec3 _e149 = N_1;
    vec3 R = reflect(-(V), _e149);
    vec3 _e151 = N_1;
    float cos_theta = clamp(dot(_e151, V), 0.0, 1.0);
    float schlick = (0.04 + (0.96 * pow((1.0 - cos_theta), 5.0)));
    float _e173 = metal;
    float _e175 = fades;
    float reflectance = (mix((u_2.p0_.x * mix(1.0, schlick, u_2.p1_.y)), u_2.p0_.x, _e173) * _e175);
    vec2 jp = (floor((s / e)) + vec2((u_2.p2_.w * 5.588238), (u_2.p2_.w * 5.588238)));
    float jitter = fract((52.982918 * fract(dot(jp, vec2(0.06711056, 0.00583715)))));
    vec3 _e197 = P_1;
    vec3 _e198 = N_1;
    P_1 = (_e197 + (_e198 * (view_dist * 0.002)));
    len = u_2.p0_.y;
    float _e209 = P_1.x;
    float _e214 = P_1.y;
    float _e220 = P_1.z;
    float w0_ = ((((u_2.vp0_.w * _e209) + (u_2.vp1_.w * _e214)) + (u_2.vp2_.w * _e220)) + u_2.vp3_.w);
    float wr = (((u_2.vp0_.w * R.x) + (u_2.vp1_.w * R.y)) + (u_2.vp2_.w * R.z));
    if ((wr < -1e-6)) {
        float _e242 = len;
        len = min(_e242, ((max((w0_ - 0.05), 0.0) / -(wr)) * 0.98));
    }
    vec3 _e252 = P_1;
    float _e253 = len;
    vec3 E = (_e252 + (R * _e253));
    float _e258 = P_1.x;
    float _e262 = P_1.y;
    float _e267 = P_1.z;
    vec4 c0_ = ((((u_2.vp0_ * _e258) + (u_2.vp1_ * _e262)) + (u_2.vp2_ * _e267)) + u_2.vp3_);
    vec4 c1_ = ((((u_2.vp0_ * E.x) + (u_2.vp1_ * E.y)) + (u_2.vp2_ * E.z)) + u_2.vp3_);
    float _e285 = len;
    if ((((_e285 < 0.001) || (c0_.w <= 1e-6)) || (c1_.w <= 1e-6))) {
        vec4 _e296 = none(color_1);
        _fs2p_location0 = _e296;
        return;
    }
    float k0_1 = (1.0 / c0_.w);
    float k1_1 = (1.0 / c1_.w);
    vec2 s0_ = (((c0_.xy * k0_1) * 0.5) + vec2(0.5));
    vec2 dir_1 = ((((c1_.xy * k1_1) * 0.5) + vec2(0.5)) - s0_);
    if ((dir_1.x > 1e-6)) {
        float _e323 = t_end;
        t_end = min(_e323, ((1.0 - s0_.x) / dir_1.x));
    } else {
        if ((dir_1.x < -1e-6)) {
            float _e333 = t_end;
            t_end = min(_e333, (-(s0_.x) / dir_1.x));
        }
    }
    if ((dir_1.y > 1e-6)) {
        float _e342 = t_end;
        t_end = min(_e342, ((1.0 - s0_.y) / dir_1.y));
    } else {
        if ((dir_1.y < -1e-6)) {
            float _e352 = t_end;
            t_end = min(_e352, (-(s0_.y) / dir_1.y));
        }
    }
    float _e360 = t_end;
    float span_px = (length((dir_1 / e)) * max(_e360, 0.0));
    if ((span_px < 2.0)) {
        vec4 _e366 = none(color_1);
        _fs2p_location0 = _e366;
        return;
    }
    float steps = clamp(ceil((span_px * 0.5)), 4.0, max(u_2.p0_.w, 4.0));
    float _e376 = t_end;
    float dt = (_e376 / steps);
    prev_z = view_dist;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e560 = i_1;
            i_1 = (_e560 + 1);
        }
        loop_init = false;
        int _e393 = i_1;
        if ((_e393 < 96)) {
        } else {
            break;
        }
        {
            int _e395 = i_1;
            if ((float(_e395) >= steps)) {
                break;
            }
            int _e398 = i_1;
            float t_1 = (((float(_e398) + 1.0) - jitter) * dt);
            vec2 q_1 = (s0_ + (dir_1 * t_1));
            vec3 _e406 = P_1;
            float _e407 = len;
            float _e408 = ray_length(_e407, t_1, k0_1, k1_1);
            vec3 Q = (_e406 + (R * _e408));
            float qz = length((Q - u_2.cam.xyz));
            vec2 _e419 = turned(q_1, u_2.px.z);
            vec4 _e421 = textureLod(tex1, vec2(_e419), 0.0);
            float sd = _e421.x;
            vec3 _e423 = world(q_1, sd, u_2);
            float behind = ((sd >= 0.99999) ? -1.0 : (qz - length((_e423 - u_2.cam.xyz))));
            if ((behind <= 0.0)) {
                front = true;
                prev_t = t_1;
                prev_z = qz;
                continue;
            }
            bool _e436 = front;
            if (_e436) {
                float _e437 = prev_t;
                lo = _e437;
                hi = t_1;
                k = 0;
                bool loop_init_1 = true;
                while(true) {
                    if (!loop_init_1) {
                        int _e487 = k;
                        k = (_e487 + 1);
                    }
                    loop_init_1 = false;
                    int _e443 = k;
                    if ((_e443 < 8)) {
                    } else {
                        break;
                    }
                    {
                        int _e445 = k;
                        if ((float(_e445) >= u_2.p1_.w)) {
                            break;
                        }
                        float _e450 = lo;
                        float _e451 = hi;
                        float m = (0.5 * (_e450 + _e451));
                        vec2 mq = (s0_ + (dir_1 * m));
                        vec3 _e457 = P_1;
                        float _e458 = len;
                        float _e459 = ray_length(_e458, m, k0_1, k1_1);
                        vec3 M = (_e457 + (R * _e459));
                        vec2 _e466 = turned(mq, u_2.px.z);
                        vec4 _e468 = textureLod(tex1, vec2(_e466), 0.0);
                        float md = _e468.x;
                        if ((md < 0.99999)) {
                            vec3 _e478 = world(mq, md, u_2);
                            local = (length((M - u_2.cam.xyz)) > length((_e478 - u_2.cam.xyz)));
                        } else {
                            local = false;
                        }
                        bool _e485 = local;
                        if (_e485) {
                            hi = m;
                        } else {
                            lo = m;
                        }
                    }
                }
                float _e489 = hi;
                vec2 hq = (s0_ + (dir_1 * _e489));
                vec3 _e492 = P_1;
                float _e493 = len;
                float _e494 = hi;
                float _e495 = ray_length(_e493, _e494, k0_1, k1_1);
                vec3 H = (_e492 + (R * _e495));
                vec2 _e502 = turned(hq, u_2.px.z);
                vec4 _e504 = textureLod(tex1, vec2(_e502), 0.0);
                float hd = _e504.x;
                vec3 _e506 = world(hq, hd, u_2);
                float gap = (length((H - u_2.cam.xyz)) - length((_e506 - u_2.cam.xyz)));
                float _e518 = prev_z;
                float thick = (u_2.p0_.z + (abs((qz - _e518)) * exp2(-(u_2.p1_.w))));
                vec3 _e527 = P_1;
                vec3 _e529 = N_1;
                float plane = dot((_e506 - _e527), _e529);
                float tol = (0.002 + (0.001 * view_dist));
                if ((((hd < 0.99999) && (gap < thick)) && (plane > tol))) {
                    hit_uv = hq;
                    vec3 _e541 = P_1;
                    hit_d = length((H - _e541));
                    hit_conf = ((1.0 - smoothstep((thick - (0.85 * u_2.p0_.z)), thick, gap)) * smoothstep(tol, ((4.0 * tol) + 0.03), plane));
                    break;
                }
            }
            front = false;
            prev_t = t_1;
            prev_z = qz;
        }
    }
    float _e563 = hit_uv.x;
    if ((_e563 < 0.0)) {
        vec4 _e566 = none(color_1);
        _fs2p_location0 = _e566;
        return;
    }
    vec2 _e567 = hit_uv;
    vec2 _e570 = hit_uv;
    vec2 edge = min(_e567, (vec2(1.0) - _e570));
    float _e580 = hit_d;
    float _e590 = hit_conf;
    fade = ((smoothstep(0.0, u_2.p1_.z, min(edge.x, edge.y)) * (1.0 - smoothstep(0.7, 1.0, (_e580 / u_2.p0_.y)))) * _e590);
    vec2 hp = (e * 0.75);
    vec2 _e597 = hit_uv;
    vec2 _e606 = turned(clamp((_e597 + hp), vec2(0.0), vec2(1.0)), u_2.px.z);
    vec4 _e608 = textureLod(tex0, vec2(_e606), 0.0);
    vec3 _e610 = bounded(_e608.xyz);
    vec2 _e613 = hit_uv;
    vec2 _e622 = turned(clamp((_e613 - hp), vec2(0.0), vec2(1.0)), u_2.px.z);
    vec4 _e624 = textureLod(tex0, vec2(_e622), 0.0);
    vec3 _e626 = bounded(_e624.xyz);
)"
R"(    vec2 _e630 = hit_uv;
    vec2 _e643 = turned(clamp((_e630 + vec2(hp.x, -(hp.y))), vec2(0.0), vec2(1.0)), u_2.px.z);
    vec4 _e645 = textureLod(tex0, vec2(_e643), 0.0);
    vec3 _e647 = bounded(_e645.xyz);
    vec2 _e651 = hit_uv;
    vec2 _e664 = turned(clamp((_e651 + vec2(-(hp.x), hp.y)), vec2(0.0), vec2(1.0)), u_2.px.z);
    vec4 _e666 = textureLod(tex0, vec2(_e664), 0.0);
    vec3 _e668 = bounded(_e666.xyz);
    reflected = (0.25 * (((_e610 + _e626) + _e647) + _e668));
    float _e673 = rough;
    float _e674 = rough;
    float _e676 = hit_d;
    float cone = (((_e673 * _e674) * _e676) * 0.5);
    if ((cone > 0.001)) {
        vec3 side = normalize(cross(V, ((abs(V.y) < 0.95) ? vec3(0.0, 1.0, 0.0) : vec3(1.0, 0.0, 0.0))));
        vec3 _e697 = P_1;
        float _e698 = hit_d;
        vec3 HC = (_e697 + (R * _e698));
        vec3 _e703 = projected((HC + (side * cone)), u_2);
        vec3 _e705 = projected(HC, u_2);
        vec2 rs = (_e703.xy - _e705.xy);
        float rad_full = length(rs);
        float rad = min(rad_full, 0.03);
        if ((rad_full > 0.03)) {
            float _e713 = fade;
            fade = (_e713 * ((0.03 / rad_full) * (0.03 / rad_full)));
        }
        if ((rad > (1.5 * e.x))) {
            vec3 _e724 = reflected;
            float _e725 = luma(_e724);
            float lim_10_ = max((2.0 * _e725), 0.3);
            vec3 _e730 = reflected;
            acc = (_e730 * 2.0);
            float a = (jitter * 6.2831855);
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e782 = k_1;
                    k_1 = (_e782 + 1);
                }
                loop_init_2 = false;
                int _e739 = k_1;
                if ((_e739 < 8)) {
                } else {
                    break;
                }
                {
                    int _e741 = k_1;
                    float ang = (a + (float(_e741) * 2.3999631));
                    int _e746 = k_1;
                    float rr = (rad * sqrt(((float(_e746) + 0.5) / 8.0)));
                    vec2 _e756 = hit_uv;
                    vec2 _e769 = turned(clamp((_e756 + (vec2(cos(ang), sin(ang)) * rr)), vec2(0.0), vec2(1.0)), u_2.px.z);
                    vec4 _e771 = textureLod(tex0, vec2(_e769), 0.0);
                    vec3 _e773 = bounded(_e771.xyz);
                    float _e774 = luma(_e773);
                    vec3 _e775 = acc;
                    acc = (_e775 + ((_e774 > lim_10_) ? (_e773 * (lim_10_ / _e774)) : _e773));
                }
            }
            vec3 _e784 = acc;
            reflected = (_e784 * 0.1);
        }
        float _e787 = fade;
        float _e788 = rough;
        fade = (_e787 * (1.0 - (0.5 * _e788)));
    }
    vec3 _e796 = reflected;
    float _e797 = fade;
    _fs2p_location0 = vec4(mix(color_1.xyz, _e796, clamp((reflectance * _e797), 0.0, 1.0)), color_1.w);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct S1_Space {
    float4 px;
    float4 p0;
    float4 p1;
    float4 p2;
    float4 p3;
    float4 vp0;
    float4 vp1;
    float4 vp2;
    float4 vp3;
    float4 ivp0;
    float4 ivp1;
    float4 ivp2;
    float4 ivp3;
    float4 cam;
};

inline __attribute__((always_inline)) S1_Corner corner(float2 at) {
    return S1_Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

struct screen_vertex_in {
    float2 at [[attribute(0)]];
};

vertex S1_Corner vs_main(screen_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return corner(at);
}

inline __attribute__((always_inline)) float2 turned(float2 at, float flip) {
    return float2(at.x, select(at.y, 1.0f - at.y, flip > 0.5f));
}

inline __attribute__((always_inline)) float3 world(float2 sp, float d, S1_Space u) {
    float z = select(d * 2.0f - 1.0f, d, u.cam.w > 0.5f);
    float4 h = u.ivp0 * (sp.x * 2.0f - 1.0f) + u.ivp1 * (sp.y * 2.0f - 1.0f) + u.ivp2 * z + u.ivp3;
    return h.xyz / select(1e-7f, h.w, abs(h.w) > 1e-7f);
}

inline __attribute__((always_inline)) float3 projected(float3 p, S1_Space u) {
    float4 c = u.vp0 * p.x + u.vp1 * p.y + u.vp2 * p.z + u.vp3;
    float3 n = c.xyz / select(1e-7f, c.w, c.w > 1e-7f);
    return float3(n.xy * 0.5f + 0.5f, select(n.z * 0.5f + 0.5f, n.z, u.cam.w > 0.5f));
}

inline __attribute__((always_inline)) float linear_depth(float d, float n, float f, float ortho) {
    if (ortho > 0.5f) {
        return mix(n, f, d);
    }
    return n * f / max(f - d * (f - n), 0.0001f);
}

inline __attribute__((always_inline)) float4 none(float4 color) {
    return color;
}

inline __attribute__((always_inline)) float ray_length(float len, float t, float k0, float k1) {
    return len * t * k1 / max(mix(k0, k1, t), 1e-8f);
}

inline __attribute__((always_inline)) float luma(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
}

inline __attribute__((always_inline)) float3 bounded(float3 light) {
    float3 c = max(light, float3(0.0f));
    float l = luma(c);
    return select(c, c * (32.0f / l), l > 32.0f);
}

inline __attribute__((always_inline)) float3 limited(float3 c, float lim) {
    float l = luma(c);
    return select(c, c * (lim / l), l > lim);
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant S1_Space& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> depth [[texture(1)]], sampler depth_sampler [[sampler(1)]]) {
    float2 s = corner_var.at;
    float2 uv = turned(s, u.px.z);
    float4 color = picture.sample(picture_sampler, uv, level(0.0f));
    float d = depth.sample(depth_sampler, uv, level(0.0f)).x;
    if ((d >= 0.99999f) || (u.p0.x <= 0.0f)) {
        return none(color);
    }
    float3 P = world(s, d, u);
    float2 e = u.p2.xy;
    float d_r = depth.sample(depth_sampler, turned(s + float2(e.x, 0.0f), u.px.z), level(0.0f)).x;
    float d_l = depth.sample(depth_sampler, turned(s - float2(e.x, 0.0f), u.px.z), level(0.0f)).x;
    float d_u = depth.sample(depth_sampler, turned(s + float2(0.0f, e.y), u.px.z), level(0.0f)).x;
    float d_d = depth.sample(depth_sampler, turned(s - float2(0.0f, e.y), u.px.z), level(0.0f)).x;
    float3 p_r = world(s + float2(e.x, 0.0f), d_r, u);
    float3 p_l = world(s - float2(e.x, 0.0f), d_l, u);
    float3 p_u = world(s + float2(0.0f, e.y), d_u, u);
    float3 p_d = world(s - float2(0.0f, e.y), d_d, u);
    float3 ddx = select(P - p_l, p_r - P, abs(d_r - d) < abs(d - d_l));
    float3 ddy = select(P - p_d, p_u - P, abs(d_u - d) < abs(d - d_d));
    float3 N = normalize(cross(ddx, ddy));
    float rough = u.p2.z;
    float metal_ = float(0.0f);
    float fades = float(1.0f);
    float3 to_cam = u.cam.xyz - P;
    float view_dist = length(to_cam);
    float3 V = to_cam / max(view_dist, 0.0001f);
    if (dot(N, V) < 0.0f) {
        N = -N;
    }
    if (N.y < u.p1.x) {
        return none(color);
    }
    float3 R = reflect(-V, N);
    float cos_theta = clamp(dot(N, V), 0.0f, 1.0f);
    float schlick = 0.04f + 0.96f * powr(1.0f - cos_theta, 5.0f);
    float reflectance = mix(u.p0.x * mix(1.0f, schlick, u.p1.y), u.p0.x, metal_) * fades;
    float2 jp = floor(s / e) + float2(u.p2.w * 5.588238f, u.p2.w * 5.588238f);
    float jitter = fract(52.982918f * fract(dot(jp, float2(0.06711056f, 0.00583715f))));
    P = P + N * (view_dist * 0.002f);
    float len = u.p0.y;
    float w0 = u.vp0.w * P.x + u.vp1.w * P.y + u.vp2.w * P.z + u.vp3.w;
    float wr = u.vp0.w * R.x + u.vp1.w * R.y + u.vp2.w * R.z;
    if (wr < (-1e-6f)) {
        len = min(len, max(w0 - 0.05f, 0.0f) / (-wr) * 0.98f);
    }
    float3 E = P + R * len;
    float4 c0 = u.vp0 * P.x + u.vp1 * P.y + u.vp2 * P.z + u.vp3;
    float4 c1 = u.vp0 * E.x + u.vp1 * E.y + u.vp2 * E.z + u.vp3;
    if (((len < 0.001f) || (c0.w <= 1e-6f)) || (c1.w <= 1e-6f)) {
        return none(color);
    }
    float k0 = 1.0f / c0.w;
    float k1 = 1.0f / c1.w;
    float2 s0 = c0.xy * k0 * 0.5f + 0.5f;
    float2 dir = c1.xy * k1 * 0.5f + 0.5f - s0;
    float t_end = float(1.0f);
    if (dir.x > 1e-6f) {
        t_end = min(t_end, (1.0f - s0.x) / dir.x);
    } else if (dir.x < (-1e-6f)) {
        t_end = min(t_end, (-s0.x) / dir.x);
    }
    if (dir.y > 1e-6f) {
        t_end = min(t_end, (1.0f - s0.y) / dir.y);
    } else if (dir.y < (-1e-6f)) {
        t_end = min(t_end, (-s0.y) / dir.y);
    }
    float span_px = length(dir / e) * max(t_end, 0.0f);
    if (span_px < 2.0f) {
        return none(color);
    }
    float steps = clamp(ceil(span_px * 0.5f), 4.0f, max(u.p0.w, 4.0f));
    float dt = t_end / steps;
    float prev_t = float(0.0f);
    float prev_z = view_dist;
    bool front = true;
    float2 hit_uv = float2(-1.0f);
    float hit_d = float(0.0f);
    float hit_conf = float(0.0f);
    for (int i = 0, i_end5 = 96; i < i_end5; i++) {
        if (float(i) >= steps) {
            break;
        }
        float t = (float(i) + 1.0f - jitter) * dt;
        float2 q = s0 + dir * t;
        float3 Q = P + R * ray_length(len, t, k0, k1);
        float qz = length(Q - u.cam.xyz);
        float sd = depth.sample(depth_sampler, turned(q, u.px.z), level(0.0f)).x;
        float behind = select(qz - length(world(q, sd, u) - u.cam.xyz), -1.0f, sd >= 0.99999f);
        if (behind <= 0.0f) {
            front = true;
            prev_t = t;
            prev_z = qz;
            continue;
        }
        if (front) {
            float lo = prev_t;
            float hi = t;
            for (int k = 0, k_end6 = 8; k < k_end6; k++) {
                if (float(k) >= u.p1.w) {
                    break;
                }
                float m = 0.5f * (lo + hi);
                float2 mq = s0 + dir * m;
                float3 M = P + R * ray_length(len, m, k0, k1);
                float md = depth.sample(depth_sampler, turned(mq, u.px.z), level(0.0f)).x;
                if ((md < 0.99999f) && (length(M - u.cam.xyz) > length(world(mq, md, u) - u.cam.xyz))) {
                    hi = m;
                } else {
                    lo = m;
                }
            }
            float2 hq = s0 + dir * hi;
            float3 H = P + R * ray_length(len, hi, k0, k1);
            float hd = depth.sample(depth_sampler, turned(hq, u.px.z), level(0.0f)).x;
            float3 S = world(hq, hd, u);
            float gap = length(H - u.cam.xyz) - length(S - u.cam.xyz);
            float thick = u.p0.z + abs(qz - prev_z) * exp2(-u.p1.w);
            float plane = dot(S - P, N);
            float tol = 0.002f + 0.001f * view_dist;
            if (((hd < 0.99999f) && (gap < thick)) && (plane > tol)) {
                hit_uv = hq;
                hit_d = length(H - P);
                hit_conf = (1.0f - smoothstep(thick - 0.85f * u.p0.z, thick, gap)) * smoothstep(tol, 4.0f * tol + 0.03f, plane);
                break;
            }
        }
        front = false;
        prev_t = t;
        prev_z = qz;
    }
    if (hit_uv.x < 0.0f) {
        return none(color);
    }
    float2 edge = min(hit_uv, float2(1.0f) - hit_uv);
    float fade = smoothstep(0.0f, u.p1.z, min(edge.x, edge.y)) * (1.0f - smoothstep(0.7f, 1.0f, hit_d / u.p0.y)) * hit_conf;
    float2 hp = e * 0.75f;
    float3 reflected = 0.25f * (bounded(picture.sample(picture_sampler, turned(clamp(hit_uv + hp, float2(0.0f), float2(1.0f)), u.px.z), level(0.0f)).xyz) + bounded(picture.sample(picture_sampler, turned(clamp(hit_uv - hp, float2(0.0f), float2(1.0f)), u.px.z), level(0.0f)).xyz) + bounded(picture.sample(picture_sampler, turned(clamp(hit_uv + float2(hp.x, -hp.y), float2(0.0f), float2(1.0f)), u.px.z), level(0.0f)).xyz) + bounded(picture.sample(picture_sampler, turned(clamp(hit_uv + float2(-hp.x, hp.y), float2(0.0f), float2(1.0f)), u.px.z), level(0.0f)).xyz));
    float cone = rough * rough * hit_d * 0.5f;
    if (cone > 0.001f) {
        float3 side = normalize(cross(V, select(float3(1.0f, 0.0f, 0.0f), float3(0.0f, 1.0f, 0.0f), abs(V.y) < 0.95f)));
        float3 HC = P + R * hit_d;
        float2 rs = projected(HC + side * cone, u).xy - projected(HC, u).xy;
        float rad_full = length(rs);
        float rad = min(rad_full, 0.03f);
        if (rad_full > 0.03f) {
            fade *= 0.03f / rad_full * (0.03f / rad_full);
        }
        if (rad > 1.5f * e.x) {
            float lim = max(2.0f * luma(reflected), 0.3f);
            float3 acc = reflected * 2.0f;
            float a = jitter * 6.2831855f;
            for (int k = 0, k_end7 = 8; k < k_end7; k++) {
                float ang = a + float(k) * 2.3999631f;
                float rr = rad * sqrt((float(k) + 0.5f) / 8.0f);
                acc = acc + limited(bounded(picture.sample(picture_sampler, turned(clamp(hit_uv + float2(cos(ang), sin(ang)) * rr, float2(0.0f), float2(1.0f)), u.px.z), level(0.0f)).xyz), lim);
            }
            reflected = acc * 0.1f;
        }
        fade *= 1.0f - 0.5f * rough;
    }
    return float4(mix(color.xyz, reflected, clamp(reflectance * fade, 0.0f, 1.0f)), color.w);
}
)");

} // namespace reflections

namespace surface_reflections {

inline constexpr const char* kVertex = R"(
struct S1_Corner {
    vec4 position;
    vec2 at;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    S1_Corner _tmp_return = S1_Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.at;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct S1_Corner {
    vec4 position;
    vec2 at;
};
struct S1_Space {
    vec4 px;
    vec4 p0_;
    vec4 p1_;
    vec4 p2_;
    vec4 p3_;
    vec4 vp0_;
    vec4 vp1_;
    vec4 vp2_;
    vec4 vp3_;
    vec4 ivp0_;
    vec4 ivp1_;
    vec4 ivp2_;
    vec4 ivp3_;
    vec4 cam;
};
layout(std140) uniform U0 { S1_Space u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

vec3 world(vec2 sp, float d, S1_Space u) {
    float z = ((u.cam.w > 0.5) ? d : ((d * 2.0) - 1.0));
    vec4 h = ((((u.ivp0_ * ((sp.x * 2.0) - 1.0)) + (u.ivp1_ * ((sp.y * 2.0) - 1.0))) + (u.ivp2_ * z)) + u.ivp3_);
    return (h.xyz / vec3(((abs(h.w) > 1e-7) ? h.w : 1e-7)));
}

vec3 projected(vec3 p, S1_Space u_1) {
    vec4 c_1 = ((((u_1.vp0_ * p.x) + (u_1.vp1_ * p.y)) + (u_1.vp2_ * p.z)) + u_1.vp3_);
    vec3 n_1 = (c_1.xyz / vec3(((c_1.w > 1e-7) ? c_1.w : 1e-7)));
    return vec3(((n_1.xy * 0.5) + vec2(0.5)), ((u_1.cam.w > 0.5) ? n_1.z : ((n_1.z * 0.5) + 0.5)));
}

vec4 none(vec4 color) {
    return color;
}

float ray_length(float len_1, float t, float k0_, float k1_) {
    return (((len_1 * t) * k1_) / max(mix(k0_, k1_, t), 1e-8));
}

float luma(vec3 c) {
    return dot(c, vec3(0.2126, 0.7152, 0.0722));
}

vec3 bounded(vec3 light) {
    vec3 c_2 = max(light, vec3(0.0));
    float _e4 = luma(c_2);
    return ((_e4 > 32.0) ? (c_2 * (32.0 / _e4)) : c_2);
}

void main() {
    S1_Corner corner_var_2 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec3 P_1 = vec3(0.0);
    vec3 N_1 = vec3(0.0);
    float rough = 0.0;
    float metal = 0.0;
    float fades = 1.0;
    float len = 0.0;
    float t_end = 1.0;
    float prev_t = 0.0;
    float prev_z = 0.0;
    bool front = true;
    vec2 hit_uv = vec2(-1.0);
    float hit_d = 0.0;
    float hit_conf = 0.0;
    int i_1 = 0;
    float lo = 0.0;
    float hi = 0.0;
    int k = 0;
    bool local = false;
    float fade = 0.0;
    vec3 reflected = vec3(0.0);
    vec3 acc = vec3(0.0);
    int k_1 = 0;
    S1_Space u_2 = u0;
    vec2 s = corner_var_2.at;
    vec2 _e6 = turned(s, u_2.px.z);
    vec4 color_1 = textureLod(tex0, vec2(_e6), 0.0);
    vec4 _e14 = textureLod(tex1, vec2(_e6), 0.0);
    float d_2 = _e14.x;
    if (((d_2 >= 0.99999) || (u_2.p0_.x <= 0.0))) {
        vec4 _e23 = none(color_1);
        _fs2p_location0 = _e23;
        return;
    }
    vec3 _e24 = world(s, d_2, u_2);
    P_1 = _e24;
    vec2 e = u_2.p2_.xy;
    vec2 _e36 = turned((s + vec2(e.x, 0.0)), u_2.px.z);
    vec4 _e38 = textureLod(tex1, vec2(_e36), 0.0);
    float d_r = _e38.x;
    vec2 _e48 = turned((s - vec2(e.x, 0.0)), u_2.px.z);
    vec4 _e50 = textureLod(tex1, vec2(_e48), 0.0);
    float d_l = _e50.x;
    vec2 _e60 = turned((s + vec2(0.0, e.y)), u_2.px.z);
    vec4 _e62 = textureLod(tex1, vec2(_e60), 0.0);
    float d_u = _e62.x;
    vec2 _e72 = turned((s - vec2(0.0, e.y)), u_2.px.z);
    vec4 _e74 = textureLod(tex1, vec2(_e72), 0.0);
    float d_d = _e74.x;
    vec3 _e80 = world((s + vec2(e.x, 0.0)), d_r, u_2);
    vec3 _e85 = world((s - vec2(e.x, 0.0)), d_l, u_2);
    vec3 _e90 = world((s + vec2(0.0, e.y)), d_u, u_2);
    vec3 _e95 = world((s - vec2(0.0, e.y)), d_d, u_2);
    vec3 _e96 = P_1;
    vec3 _e98 = P_1;
    vec3 ddx = ((abs((d_r - d_2)) < abs((d_2 - d_l))) ? (_e80 - _e98) : (_e96 - _e85));
    vec3 _e106 = P_1;
    vec3 _e108 = P_1;
    vec3 ddy = ((abs((d_u - d_2)) < abs((d_2 - d_d))) ? (_e90 - _e108) : (_e106 - _e95));
    N_1 = normalize(cross(ddx, ddy));
    rough = u_2.p2_.z;
    {
        vec4 g = textureLod(tex2, vec2(_e6), 0.0);
        if ((g.z > 0.02)) {
            vec2 e_6_ = g.xy;
            vec3 n_7_ = vec3(e_6_, ((1.0 - abs(e_6_.x)) - abs(e_6_.y)));
            float t_8_ = max(-(n_7_.z), 0.0);
            N_1 = normalize(vec3((n_7_.x + ((n_7_.x >= 0.0) ? -(t_8_) : t_8_)), (n_7_.y + ((n_7_.y >= 0.0) ? -(t_8_) : t_8_)), n_7_.z));
            if (((g.z >= u_2.p3_.y) || (u_2.p3_.w < 0.5))) {
                vec4 _e172 = none(color_1);
                _fs2p_location0 = _e172;
                return;
            }
            metal = (g.w * u_2.p3_.z);
            fades = (1.0 - smoothstep(u_2.p3_.x, u_2.p3_.y, g.z));
            rough = max(u_2.p2_.z, g.z);
        }
    }
    vec3 _e191 = P_1;
    vec3 to_cam = (u_2.cam.xyz - _e191);
    float view_dist = length(to_cam);
    vec3 V = (to_cam / vec3(max(view_dist, 0.0001)));
    vec3 _e198 = N_1;
    if ((dot(_e198, V) < 0.0)) {
        vec3 _e202 = N_1;
        N_1 = -(_e202);
    }
    float _e205 = N_1.y;
    if ((_e205 < u_2.p1_.x)) {
        vec4 _e209 = none(color_1);
        _fs2p_location0 = _e209;
        return;
    }
    vec3 _e211 = N_1;
    vec3 R = reflect(-(V), _e211);
    vec3 _e213 = N_1;
    float cos_theta = clamp(dot(_e213, V), 0.0, 1.0);
    float schlick = (0.04 + (0.96 * pow((1.0 - cos_theta), 5.0)));
    float _e235 = metal;
    float _e237 = fades;
    float reflectance = (mix((u_2.p0_.x * mix(1.0, schlick, u_2.p1_.y)), u_2.p0_.x, _e235) * _e237);
    vec2 jp = (floor((s / e)) + vec2((u_2.p2_.w * 5.588238), (u_2.p2_.w * 5.588238)));
    float jitter = fract((52.982918 * fract(dot(jp, vec2(0.06711056, 0.00583715)))));
    vec3 _e259 = P_1;
    vec3 _e260 = N_1;
    P_1 = (_e259 + (_e260 * (view_dist * 0.002)));
    len = u_2.p0_.y;
    float _e271 = P_1.x;
    float _e276 = P_1.y;
    float _e282 = P_1.z;
    float w0_ = ((((u_2.vp0_.w * _e271) + (u_2.vp1_.w * _e276)) + (u_2.vp2_.w * _e282)) + u_2.vp3_.w);
    float wr = (((u_2.vp0_.w * R.x) + (u_2.vp1_.w * R.y)) + (u_2.vp2_.w * R.z));
    if ((wr < -1e-6)) {
        float _e304 = len;
        len = min(_e304, ((max((w0_ - 0.05), 0.0) / -(wr)) * 0.98));
    }
    vec3 _e314 = P_1;
    float _e315 = len;
    vec3 E = (_e314 + (R * _e315));
    float _e320 = P_1.x;
    float _e324 = P_1.y;
    float _e329 = P_1.z;
    vec4 c0_ = ((((u_2.vp0_ * _e320) + (u_2.vp1_ * _e324)) + (u_2.vp2_ * _e329)) + u_2.vp3_);
    vec4 c1_ = ((((u_2.vp0_ * E.x) + (u_2.vp1_ * E.y)) + (u_2.vp2_ * E.z)) + u_2.vp3_);
    float _e347 = len;
    if ((((_e347 < 0.001) || (c0_.w <= 1e-6)) || (c1_.w <= 1e-6))) {
        vec4 _e358 = none(color_1);
        _fs2p_location0 = _e358;
        return;
    }
    float k0_1 = (1.0 / c0_.w);
    float k1_1 = (1.0 / c1_.w);
    vec2 s0_ = (((c0_.xy * k0_1) * 0.5) + vec2(0.5));
    vec2 dir_1 = ((((c1_.xy * k1_1) * 0.5) + vec2(0.5)) - s0_);
    if ((dir_1.x > 1e-6)) {
        float _e385 = t_end;
        t_end = min(_e385, ((1.0 - s0_.x) / dir_1.x));
    } else {
        if ((dir_1.x < -1e-6)) {
            float _e395 = t_end;
            t_end = min(_e395, (-(s0_.x) / dir_1.x));
        }
    }
    if ((dir_1.y > 1e-6)) {
        float _e404 = t_end;
        t_end = min(_e404, ((1.0 - s0_.y) / dir_1.y));
    } else {
        if ((dir_1.y < -1e-6)) {
            float _e414 = t_end;
            t_end = min(_e414, (-(s0_.y) / dir_1.y));
        }
    }
    float _e422 = t_end;
    float span_px = (length((dir_1 / e)) * max(_e422, 0.0));
    if ((span_px < 2.0)) {
        vec4 _e428 = none(color_1);
        _fs2p_location0 = _e428;
        return;
    }
    float steps = clamp(ceil((span_px * 0.5)), 4.0, max(u_2.p0_.w, 4.0));
    float _e438 = t_end;
    float dt = (_e438 / steps);
    prev_z = view_dist;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e622 = i_1;
            i_1 = (_e622 + 1);
        }
        loop_init = false;
        int _e455 = i_1;
        if ((_e455 < 96)) {
        } else {
            break;
        }
        {
            int _e457 = i_1;
            if ((float(_e457) >= steps)) {
                break;
            }
            int _e460 = i_1;
            float t_1 = (((float(_e460) + 1.0) - jitter) * dt);
            vec2 q_1 = (s0_ + (dir_1 * t_1));
            vec3 _e468 = P_1;
            float _e469 = len;
            float _e470 = ray_length(_e469, t_1, k0_1, k1_1);
            vec3 Q = (_e468 + (R * _e470));
            float qz = length((Q - u_2.cam.xyz));
            vec2 _e481 = turned(q_1, u_2.px.z);
            vec4 _e483 = textureLod(tex1, vec2(_e481), 0.0);
            float sd = _e483.x;
            vec3 _e485 = world(q_1, sd, u_2);
            float behind = ((sd >= 0.99999) ? -1.0 : (qz - length((_e485 - u_2.cam.xyz))));
            if ((behind <= 0.0)) {
                front = true;
                prev_t = t_1;
                prev_z = qz;
                continue;
            }
            bool _e498 = front;
            if (_e498) {
                float _e499 = prev_t;
                lo = _e499;
                hi = t_1;
                k = 0;
                bool loop_init_1 = true;
                while(true) {
                    if (!loop_init_1) {
                        int _e549 = k;
                        k = (_e549 + 1);
                    }
                    loop_init_1 = false;
                    int _e505 = k;
                    if ((_e505 < 8)) {
                    } else {
                        break;
                    }
                    {
                        int _e507 = k;
                        if ((float(_e507) >= u_2.p1_.w)) {
                            break;
                        }
                        float _e512 = lo;
                        float _e513 = hi;
                        float m = (0.5 * (_e512 + _e513));
                        vec2 mq = (s0_ + (dir_1 * m));
                        vec3 _e519 = P_1;
                        float _e520 = len;
                        float _e521 = ray_length(_e520, m, k0_1, k1_1);
                        vec3 M = (_e519 + (R * _e521));
                        vec2 _e528 = turned(mq, u_2.px.z);
                        vec4 _e530 = textureLod(tex1, vec2(_e528), 0.0);
                        float md = _e530.x;
                        if ((md < 0.99999)) {
                            vec3 _e540 = world(mq, md, u_2);
                            local = (length((M - u_2.cam.xyz)) > length((_e540 - u_2.cam.xyz)));
                        } else {
                            local = false;
                        }
                        bool _e547 = local;
                        if (_e547) {
                            hi = m;
                        } else {
                            lo = m;
                        }
                    }
                }
                float _e551 = hi;
                vec2 hq = (s0_ + (dir_1 * _e551));
                vec3 _e554 = P_1;
                float _e555 = len;
                float _e556 = hi;
                float _e557 = ray_length(_e555, _e556, k0_1, k1_1);
                vec3 H = (_e554 + (R * _e557));
                vec2 _e564 = turned(hq, u_2.px.z);
                vec4 _e566 = textureLod(tex1, vec2(_e564), 0.0);
                float hd = _e566.x;
                vec3 _e568 = world(hq, hd, u_2);
                float gap = (length((H - u_2.cam.xyz)) - length((_e568 - u_2.cam.xyz)));
                float _e580 = prev_z;
                float thick = (u_2.p0_.z + (abs((qz - _e580)) * exp2(-(u_2.p1_.w))));
                vec3 _e589 = P_1;
                vec3 _e591 = N_1;
                float plane = dot((_e568 - _e589), _e591);
                float tol = (0.002 + (0.001 * view_dist));
                if ((((hd < 0.99999) && (gap < thick)) && (plane > tol))) {
                    hit_uv = hq;
                    vec3 _e603 = P_1;
                    hit_d = length((H - _e603));
                    hit_conf = ((1.0 - smoothstep((thick - (0.85 * u_2.p0_.z)), thick, gap)) * smoothstep(tol, ((4.0 * tol) + 0.03), plane));
                    break;
                }
            }
            front = false;
            prev_t = t_1;
            prev_z = qz;
        }
    }
    float _e625 = hit_uv.x;
    if ((_e625 < 0.0)) {
        vec4 _e628 = none(color_1);
)"
R"(        _fs2p_location0 = _e628;
        return;
    }
    vec2 _e629 = hit_uv;
    vec2 _e632 = hit_uv;
    vec2 edge = min(_e629, (vec2(1.0) - _e632));
    float _e642 = hit_d;
    float _e652 = hit_conf;
    fade = ((smoothstep(0.0, u_2.p1_.z, min(edge.x, edge.y)) * (1.0 - smoothstep(0.7, 1.0, (_e642 / u_2.p0_.y)))) * _e652);
    vec2 hp = (e * 0.75);
    vec2 _e659 = hit_uv;
    vec2 _e668 = turned(clamp((_e659 + hp), vec2(0.0), vec2(1.0)), u_2.px.z);
    vec4 _e670 = textureLod(tex0, vec2(_e668), 0.0);
    vec3 _e672 = bounded(_e670.xyz);
    vec2 _e675 = hit_uv;
    vec2 _e684 = turned(clamp((_e675 - hp), vec2(0.0), vec2(1.0)), u_2.px.z);
    vec4 _e686 = textureLod(tex0, vec2(_e684), 0.0);
    vec3 _e688 = bounded(_e686.xyz);
    vec2 _e692 = hit_uv;
    vec2 _e705 = turned(clamp((_e692 + vec2(hp.x, -(hp.y))), vec2(0.0), vec2(1.0)), u_2.px.z);
    vec4 _e707 = textureLod(tex0, vec2(_e705), 0.0);
    vec3 _e709 = bounded(_e707.xyz);
    vec2 _e713 = hit_uv;
    vec2 _e726 = turned(clamp((_e713 + vec2(-(hp.x), hp.y)), vec2(0.0), vec2(1.0)), u_2.px.z);
    vec4 _e728 = textureLod(tex0, vec2(_e726), 0.0);
    vec3 _e730 = bounded(_e728.xyz);
    reflected = (0.25 * (((_e672 + _e688) + _e709) + _e730));
    float _e735 = rough;
    float _e736 = rough;
    float _e738 = hit_d;
    float cone = (((_e735 * _e736) * _e738) * 0.5);
    if ((cone > 0.001)) {
        vec3 side = normalize(cross(V, ((abs(V.y) < 0.95) ? vec3(0.0, 1.0, 0.0) : vec3(1.0, 0.0, 0.0))));
        vec3 _e759 = P_1;
        float _e760 = hit_d;
        vec3 HC = (_e759 + (R * _e760));
        vec3 _e765 = projected((HC + (side * cone)), u_2);
        vec3 _e767 = projected(HC, u_2);
        vec2 rs = (_e765.xy - _e767.xy);
        float rad_full = length(rs);
        float rad = min(rad_full, 0.03);
        if ((rad_full > 0.03)) {
            float _e775 = fade;
            fade = (_e775 * ((0.03 / rad_full) * (0.03 / rad_full)));
        }
        if ((rad > (1.5 * e.x))) {
            vec3 _e786 = reflected;
            float _e787 = luma(_e786);
            float lim_13_ = max((2.0 * _e787), 0.3);
            vec3 _e792 = reflected;
            acc = (_e792 * 2.0);
            float a = (jitter * 6.2831855);
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e844 = k_1;
                    k_1 = (_e844 + 1);
                }
                loop_init_2 = false;
                int _e801 = k_1;
                if ((_e801 < 8)) {
                } else {
                    break;
                }
                {
                    int _e803 = k_1;
                    float ang = (a + (float(_e803) * 2.3999631));
                    int _e808 = k_1;
                    float rr = (rad * sqrt(((float(_e808) + 0.5) / 8.0)));
                    vec2 _e818 = hit_uv;
                    vec2 _e831 = turned(clamp((_e818 + (vec2(cos(ang), sin(ang)) * rr)), vec2(0.0), vec2(1.0)), u_2.px.z);
                    vec4 _e833 = textureLod(tex0, vec2(_e831), 0.0);
                    vec3 _e835 = bounded(_e833.xyz);
                    float _e836 = luma(_e835);
                    vec3 _e837 = acc;
                    acc = (_e837 + ((_e836 > lim_13_) ? (_e835 * (lim_13_ / _e836)) : _e835));
                }
            }
            vec3 _e846 = acc;
            reflected = (_e846 * 0.1);
        }
        float _e849 = fade;
        float _e850 = rough;
        fade = (_e849 * (1.0 - (0.5 * _e850)));
    }
    vec3 _e858 = reflected;
    float _e859 = fade;
    _fs2p_location0 = vec4(mix(color_1.xyz, _e858, clamp((reflectance * _e859), 0.0, 1.0)), color_1.w);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct S1_Space {
    float4 px;
    float4 p0;
    float4 p1;
    float4 p2;
    float4 p3;
    float4 vp0;
    float4 vp1;
    float4 vp2;
    float4 vp3;
    float4 ivp0;
    float4 ivp1;
    float4 ivp2;
    float4 ivp3;
    float4 cam;
};

inline __attribute__((always_inline)) S1_Corner corner(float2 at) {
    return S1_Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

struct screen_vertex_in {
    float2 at [[attribute(0)]];
};

vertex S1_Corner vs_main(screen_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return corner(at);
}

inline __attribute__((always_inline)) float2 turned(float2 at, float flip) {
    return float2(at.x, select(at.y, 1.0f - at.y, flip > 0.5f));
}

inline __attribute__((always_inline)) float3 world(float2 sp, float d, S1_Space u) {
    float z = select(d * 2.0f - 1.0f, d, u.cam.w > 0.5f);
    float4 h = u.ivp0 * (sp.x * 2.0f - 1.0f) + u.ivp1 * (sp.y * 2.0f - 1.0f) + u.ivp2 * z + u.ivp3;
    return h.xyz / select(1e-7f, h.w, abs(h.w) > 1e-7f);
}

inline __attribute__((always_inline)) float3 projected(float3 p, S1_Space u) {
    float4 c = u.vp0 * p.x + u.vp1 * p.y + u.vp2 * p.z + u.vp3;
    float3 n = c.xyz / select(1e-7f, c.w, c.w > 1e-7f);
    return float3(n.xy * 0.5f + 0.5f, select(n.z * 0.5f + 0.5f, n.z, u.cam.w > 0.5f));
}

inline __attribute__((always_inline)) float linear_depth(float d, float n, float f, float ortho) {
    if (ortho > 0.5f) {
        return mix(n, f, d);
    }
    return n * f / max(f - d * (f - n), 0.0001f);
}

inline __attribute__((always_inline)) float4 none(float4 color) {
    return color;
}

inline __attribute__((always_inline)) float3 facing(float2 e) {
    float3 n = float3(e, 1.0f - abs(e.x) - abs(e.y));
    float t = max(-n.z, 0.0f);
    return normalize(float3(n.x + select(t, -t, n.x >= 0.0f), n.y + select(t, -t, n.y >= 0.0f), n.z));
}

inline __attribute__((always_inline)) float ray_length(float len, float t, float k0, float k1) {
    return len * t * k1 / max(mix(k0, k1, t), 1e-8f);
}

inline __attribute__((always_inline)) float luma(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
}

inline __attribute__((always_inline)) float3 bounded(float3 light) {
    float3 c = max(light, float3(0.0f));
    float l = luma(c);
    return select(c, c * (32.0f / l), l > 32.0f);
}

inline __attribute__((always_inline)) float3 limited(float3 c, float lim) {
    float l = luma(c);
    return select(c, c * (lim / l), l > lim);
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant S1_Space& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> depth [[texture(1)]], sampler depth_sampler [[sampler(1)]], texture2d<float> surface [[texture(2)]], sampler surface_sampler [[sampler(2)]]) {
    float2 s = corner_var.at;
    float2 uv = turned(s, u.px.z);
    float4 color = picture.sample(picture_sampler, uv, level(0.0f));
    float d = depth.sample(depth_sampler, uv, level(0.0f)).x;
    if ((d >= 0.99999f) || (u.p0.x <= 0.0f)) {
        return none(color);
    }
    float3 P = world(s, d, u);
    float2 e = u.p2.xy;
    float d_r = depth.sample(depth_sampler, turned(s + float2(e.x, 0.0f), u.px.z), level(0.0f)).x;
    float d_l = depth.sample(depth_sampler, turned(s - float2(e.x, 0.0f), u.px.z), level(0.0f)).x;
    float d_u = depth.sample(depth_sampler, turned(s + float2(0.0f, e.y), u.px.z), level(0.0f)).x;
    float d_d = depth.sample(depth_sampler, turned(s - float2(0.0f, e.y), u.px.z), level(0.0f)).x;
    float3 p_r = world(s + float2(e.x, 0.0f), d_r, u);
    float3 p_l = world(s - float2(e.x, 0.0f), d_l, u);
    float3 p_u = world(s + float2(0.0f, e.y), d_u, u);
    float3 p_d = world(s - float2(0.0f, e.y), d_d, u);
    float3 ddx = select(P - p_l, p_r - P, abs(d_r - d) < abs(d - d_l));
    float3 ddy = select(P - p_d, p_u - P, abs(d_u - d) < abs(d - d_d));
    float3 N = normalize(cross(ddx, ddy));
    float rough = u.p2.z;
    float metal_ = float(0.0f);
    float fades = float(1.0f);
    {
        float4 g = surface.sample(surface_sampler, uv, level(0.0f));
        if (g.z > 0.02f) {
            N = facing(g.xy);
            if ((g.z >= u.p3.y) || (u.p3.w < 0.5f)) {
                return none(color);
            }
            metal_ = g.w * u.p3.z;
            fades = 1.0f - smoothstep(u.p3.x, u.p3.y, g.z);
            rough = max(u.p2.z, g.z);
        }
    }
    float3 to_cam = u.cam.xyz - P;
    float view_dist = length(to_cam);
    float3 V = to_cam / max(view_dist, 0.0001f);
    if (dot(N, V) < 0.0f) {
        N = -N;
    }
    if (N.y < u.p1.x) {
        return none(color);
    }
    float3 R = reflect(-V, N);
    float cos_theta = clamp(dot(N, V), 0.0f, 1.0f);
    float schlick = 0.04f + 0.96f * powr(1.0f - cos_theta, 5.0f);
    float reflectance = mix(u.p0.x * mix(1.0f, schlick, u.p1.y), u.p0.x, metal_) * fades;
    float2 jp = floor(s / e) + float2(u.p2.w * 5.588238f, u.p2.w * 5.588238f);
    float jitter = fract(52.982918f * fract(dot(jp, float2(0.06711056f, 0.00583715f))));
    P = P + N * (view_dist * 0.002f);
    float len = u.p0.y;
    float w0 = u.vp0.w * P.x + u.vp1.w * P.y + u.vp2.w * P.z + u.vp3.w;
    float wr = u.vp0.w * R.x + u.vp1.w * R.y + u.vp2.w * R.z;
    if (wr < (-1e-6f)) {
        len = min(len, max(w0 - 0.05f, 0.0f) / (-wr) * 0.98f);
    }
    float3 E = P + R * len;
    float4 c0 = u.vp0 * P.x + u.vp1 * P.y + u.vp2 * P.z + u.vp3;
    float4 c1 = u.vp0 * E.x + u.vp1 * E.y + u.vp2 * E.z + u.vp3;
    if (((len < 0.001f) || (c0.w <= 1e-6f)) || (c1.w <= 1e-6f)) {
        return none(color);
    }
    float k0 = 1.0f / c0.w;
    float k1 = 1.0f / c1.w;
    float2 s0 = c0.xy * k0 * 0.5f + 0.5f;
    float2 dir = c1.xy * k1 * 0.5f + 0.5f - s0;
    float t_end = float(1.0f);
    if (dir.x > 1e-6f) {
        t_end = min(t_end, (1.0f - s0.x) / dir.x);
    } else if (dir.x < (-1e-6f)) {
        t_end = min(t_end, (-s0.x) / dir.x);
    }
    if (dir.y > 1e-6f) {
        t_end = min(t_end, (1.0f - s0.y) / dir.y);
    } else if (dir.y < (-1e-6f)) {
        t_end = min(t_end, (-s0.y) / dir.y);
    }
    float span_px = length(dir / e) * max(t_end, 0.0f);
    if (span_px < 2.0f) {
        return none(color);
    }
    float steps = clamp(ceil(span_px * 0.5f), 4.0f, max(u.p0.w, 4.0f));
    float dt = t_end / steps;
    float prev_t = float(0.0f);
    float prev_z = view_dist;
    bool front = true;
    float2 hit_uv = float2(-1.0f);
    float hit_d = float(0.0f);
    float hit_conf = float(0.0f);
    for (int i = 0, i_end5 = 96; i < i_end5; i++) {
        if (float(i) >= steps) {
            break;
        }
        float t = (float(i) + 1.0f - jitter) * dt;
        float2 q = s0 + dir * t;
        float3 Q = P + R * ray_length(len, t, k0, k1);
        float qz = length(Q - u.cam.xyz);
        float sd = depth.sample(depth_sampler, turned(q, u.px.z), level(0.0f)).x;
        float behind = select(qz - length(world(q, sd, u) - u.cam.xyz), -1.0f, sd >= 0.99999f);
        if (behind <= 0.0f) {
            front = true;
            prev_t = t;
            prev_z = qz;
            continue;
        }
        if (front) {
            float lo = prev_t;
            float hi = t;
            for (int k = 0, k_end6 = 8; k < k_end6; k++) {
                if (float(k) >= u.p1.w) {
                    break;
                }
                float m = 0.5f * (lo + hi);
                float2 mq = s0 + dir * m;
                float3 M = P + R * ray_length(len, m, k0, k1);
                float md = depth.sample(depth_sampler, turned(mq, u.px.z), level(0.0f)).x;
                if ((md < 0.99999f) && (length(M - u.cam.xyz) > length(world(mq, md, u) - u.cam.xyz))) {
                    hi = m;
                } else {
                    lo = m;
                }
            }
            float2 hq = s0 + dir * hi;
            float3 H = P + R * ray_length(len, hi, k0, k1);
            float hd = depth.sample(depth_sampler, turned(hq, u.px.z), level(0.0f)).x;
            float3 S = world(hq, hd, u);
            float gap = length(H - u.cam.xyz) - length(S - u.cam.xyz);
            float thick = u.p0.z + abs(qz - prev_z) * exp2(-u.p1.w);
            float plane = dot(S - P, N);
            float tol = 0.002f + 0.001f * view_dist;
            if (((hd < 0.99999f) && (gap < thick)) && (plane > tol)) {
                hit_uv = hq;
                hit_d = length(H - P);
                hit_conf = (1.0f - smoothstep(thick - 0.85f * u.p0.z, thick, gap)) * smoothstep(tol, 4.0f * tol + 0.03f, plane);
                break;
            }
        }
        front = false;
        prev_t = t;
        prev_z = qz;
    }
    if (hit_uv.x < 0.0f) {
        return none(color);
    }
    float2 edge = min(hit_uv, float2(1.0f) - hit_uv);
    float fade = smoothstep(0.0f, u.p1.z, min(edge.x, edge.y)) * (1.0f - smoothstep(0.7f, 1.0f, hit_d / u.p0.y)) * hit_conf;
    float2 hp = e * 0.75f;
    float3 reflected = 0.25f * (bounded(picture.sample(picture_sampler, turned(clamp(hit_uv + hp, float2(0.0f), float2(1.0f)), u.px.z), level(0.0f)).xyz) + bounded(picture.sample(picture_sampler, turned(clamp(hit_uv - hp, float2(0.0f), float2(1.0f)), u.px.z), level(0.0f)).xyz) + bounded(picture.sample(picture_sampler, turned(clamp(hit_uv + float2(hp.x, -hp.y), float2(0.0f), float2(1.0f)), u.px.z), level(0.0f)).xyz) + bounded(picture.sample(picture_sampler, turned(clamp(hit_uv + float2(-hp.x, hp.y), float2(0.0f), float2(1.0f)), u.px.z), level(0.0f)).xyz));
    float cone = rough * rough * hit_d * 0.5f;
    if (cone > 0.001f) {
        float3 side = normalize(cross(V, select(float3(1.0f, 0.0f, 0.0f), float3(0.0f, 1.0f, 0.0f), abs(V.y) < 0.95f)));
        float3 HC = P + R * hit_d;
        float2 rs = projected(HC + side * cone, u).xy - projected(HC, u).xy;
        float rad_full = length(rs);
        float rad = min(rad_full, 0.03f);
        if (rad_full > 0.03f) {
            fade *= 0.03f / rad_full * (0.03f / rad_full);
        }
        if (rad > 1.5f * e.x) {
            float lim = max(2.0f * luma(reflected), 0.3f);
            float3 acc = reflected * 2.0f;
            float a = jitter * 6.2831855f;
            for (int k = 0, k_end7 = 8; k < k_end7; k++) {
                float ang = a + float(k) * 2.3999631f;
                float rr = rad * sqrt((float(k) + 0.5f) / 8.0f);
                acc = acc + limited(bounded(picture.sample(picture_sampler, turned(clamp(hit_uv + float2(cos(ang), sin(ang)) * rr, float2(0.0f), float2(1.0f)), u.px.z), level(0.0f)).xyz), lim);
            }
            reflected = acc * 0.1f;
        }
        fade *= 1.0f - 0.5f * rough;
    }
    return float4(mix(color.xyz, reflected, clamp(reflectance * fade, 0.0f, 1.0f)), color.w);
}
)");

} // namespace surface_reflections

namespace reflection_hits {

inline constexpr const char* kVertex = R"(
struct S1_Corner {
    vec4 position;
    vec2 at;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    S1_Corner _tmp_return = S1_Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.at;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct S1_Corner {
    vec4 position;
    vec2 at;
};
struct S1_Space {
    vec4 px;
    vec4 p0_;
    vec4 p1_;
    vec4 p2_;
    vec4 p3_;
    vec4 vp0_;
    vec4 vp1_;
    vec4 vp2_;
    vec4 vp3_;
    vec4 ivp0_;
    vec4 ivp1_;
    vec4 ivp2_;
    vec4 ivp3_;
    vec4 cam;
};
layout(std140) uniform U0 { S1_Space u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

vec3 world(vec2 sp, float d, S1_Space u) {
    float z = ((u.cam.w > 0.5) ? d : ((d * 2.0) - 1.0));
    vec4 h = ((((u.ivp0_ * ((sp.x * 2.0) - 1.0)) + (u.ivp1_ * ((sp.y * 2.0) - 1.0))) + (u.ivp2_ * z)) + u.ivp3_);
    return (h.xyz / vec3(((abs(h.w) > 1e-7) ? h.w : 1e-7)));
}

vec3 projected(vec3 p, S1_Space u_1) {
    vec4 c_1 = ((((u_1.vp0_ * p.x) + (u_1.vp1_ * p.y)) + (u_1.vp2_ * p.z)) + u_1.vp3_);
    vec3 n_1 = (c_1.xyz / vec3(((c_1.w > 1e-7) ? c_1.w : 1e-7)));
    return vec3(((n_1.xy * 0.5) + vec2(0.5)), ((u_1.cam.w > 0.5) ? n_1.z : ((n_1.z * 0.5) + 0.5)));
}

vec4 none(vec4 color) {
    {
        return vec4(0.0);
    }
}

float ray_length(float len_1, float t, float k0_, float k1_) {
    return (((len_1 * t) * k1_) / max(mix(k0_, k1_, t), 1e-8));
}

float luma(vec3 c) {
    return dot(c, vec3(0.2126, 0.7152, 0.0722));
}

vec3 bounded(vec3 light) {
    vec3 c_2 = max(light, vec3(0.0));
    float _e4 = luma(c_2);
    return ((_e4 > 32.0) ? (c_2 * (32.0 / _e4)) : c_2);
}

void main() {
    S1_Corner corner_var_2 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec3 P_1 = vec3(0.0);
    vec3 N_1 = vec3(0.0);
    float rough = 0.0;
    float metal = 0.0;
    float fades = 1.0;
    float len = 0.0;
    float t_end = 1.0;
    float prev_t = 0.0;
    float prev_z = 0.0;
    bool front = true;
    vec2 hit_uv = vec2(-1.0);
    float hit_d = 0.0;
    float hit_conf = 0.0;
    int i_1 = 0;
    float lo = 0.0;
    float hi = 0.0;
    int k = 0;
    bool local = false;
    float fade = 0.0;
    vec3 reflected = vec3(0.0);
    vec3 acc = vec3(0.0);
    int k_1 = 0;
    S1_Space u_2 = u0;
    vec2 s = corner_var_2.at;
    vec2 _e6 = turned(s, u_2.px.z);
    vec4 color_1 = textureLod(tex0, vec2(_e6), 0.0);
    vec4 _e14 = textureLod(tex1, vec2(_e6), 0.0);
    float d_2 = _e14.x;
    if (((d_2 >= 0.99999) || (u_2.p0_.x <= 0.0))) {
        vec4 _e23 = none(color_1);
        _fs2p_location0 = _e23;
        return;
    }
    vec3 _e24 = world(s, d_2, u_2);
    P_1 = _e24;
    vec2 e = u_2.p2_.xy;
    vec2 _e36 = turned((s + vec2(e.x, 0.0)), u_2.px.z);
    vec4 _e38 = textureLod(tex1, vec2(_e36), 0.0);
    float d_r = _e38.x;
    vec2 _e48 = turned((s - vec2(e.x, 0.0)), u_2.px.z);
    vec4 _e50 = textureLod(tex1, vec2(_e48), 0.0);
    float d_l = _e50.x;
    vec2 _e60 = turned((s + vec2(0.0, e.y)), u_2.px.z);
    vec4 _e62 = textureLod(tex1, vec2(_e60), 0.0);
    float d_u = _e62.x;
    vec2 _e72 = turned((s - vec2(0.0, e.y)), u_2.px.z);
    vec4 _e74 = textureLod(tex1, vec2(_e72), 0.0);
    float d_d = _e74.x;
    vec3 _e80 = world((s + vec2(e.x, 0.0)), d_r, u_2);
    vec3 _e85 = world((s - vec2(e.x, 0.0)), d_l, u_2);
    vec3 _e90 = world((s + vec2(0.0, e.y)), d_u, u_2);
    vec3 _e95 = world((s - vec2(0.0, e.y)), d_d, u_2);
    vec3 _e96 = P_1;
    vec3 _e98 = P_1;
    vec3 ddx = ((abs((d_r - d_2)) < abs((d_2 - d_l))) ? (_e80 - _e98) : (_e96 - _e85));
    vec3 _e106 = P_1;
    vec3 _e108 = P_1;
    vec3 ddy = ((abs((d_u - d_2)) < abs((d_2 - d_d))) ? (_e90 - _e108) : (_e106 - _e95));
    N_1 = normalize(cross(ddx, ddy));
    rough = u_2.p2_.z;
    {
        vec4 g = textureLod(tex2, vec2(_e6), 0.0);
        if ((g.z > 0.02)) {
            vec2 e_6_ = g.xy;
            vec3 n_7_ = vec3(e_6_, ((1.0 - abs(e_6_.x)) - abs(e_6_.y)));
            float t_8_ = max(-(n_7_.z), 0.0);
            N_1 = normalize(vec3((n_7_.x + ((n_7_.x >= 0.0) ? -(t_8_) : t_8_)), (n_7_.y + ((n_7_.y >= 0.0) ? -(t_8_) : t_8_)), n_7_.z));
            if (((g.z >= u_2.p3_.y) || (u_2.p3_.w < 0.5))) {
                vec4 _e172 = none(color_1);
                _fs2p_location0 = _e172;
                return;
            }
            metal = (g.w * u_2.p3_.z);
            fades = (1.0 - smoothstep(u_2.p3_.x, u_2.p3_.y, g.z));
            rough = max(u_2.p2_.z, g.z);
        }
    }
    vec3 _e191 = P_1;
    vec3 to_cam = (u_2.cam.xyz - _e191);
    float view_dist = length(to_cam);
    vec3 V = (to_cam / vec3(max(view_dist, 0.0001)));
    vec3 _e198 = N_1;
    if ((dot(_e198, V) < 0.0)) {
        vec3 _e202 = N_1;
        N_1 = -(_e202);
    }
    float _e205 = N_1.y;
    if ((_e205 < u_2.p1_.x)) {
        vec4 _e209 = none(color_1);
        _fs2p_location0 = _e209;
        return;
    }
    vec3 _e211 = N_1;
    vec3 R = reflect(-(V), _e211);
    vec3 _e213 = N_1;
    float cos_theta = clamp(dot(_e213, V), 0.0, 1.0);
    float schlick = (0.04 + (0.96 * pow((1.0 - cos_theta), 5.0)));
    float _e235 = metal;
    float _e237 = fades;
    float reflectance = (mix((u_2.p0_.x * mix(1.0, schlick, u_2.p1_.y)), u_2.p0_.x, _e235) * _e237);
    vec2 jp = (floor((s / e)) + vec2((u_2.p2_.w * 5.588238), (u_2.p2_.w * 5.588238)));
    float jitter = fract((52.982918 * fract(dot(jp, vec2(0.06711056, 0.00583715)))));
    vec3 _e259 = P_1;
    vec3 _e260 = N_1;
    P_1 = (_e259 + (_e260 * (view_dist * 0.002)));
    len = u_2.p0_.y;
    float _e271 = P_1.x;
    float _e276 = P_1.y;
    float _e282 = P_1.z;
    float w0_ = ((((u_2.vp0_.w * _e271) + (u_2.vp1_.w * _e276)) + (u_2.vp2_.w * _e282)) + u_2.vp3_.w);
    float wr = (((u_2.vp0_.w * R.x) + (u_2.vp1_.w * R.y)) + (u_2.vp2_.w * R.z));
    if ((wr < -1e-6)) {
        float _e304 = len;
        len = min(_e304, ((max((w0_ - 0.05), 0.0) / -(wr)) * 0.98));
    }
    vec3 _e314 = P_1;
    float _e315 = len;
    vec3 E = (_e314 + (R * _e315));
    float _e320 = P_1.x;
    float _e324 = P_1.y;
    float _e329 = P_1.z;
    vec4 c0_ = ((((u_2.vp0_ * _e320) + (u_2.vp1_ * _e324)) + (u_2.vp2_ * _e329)) + u_2.vp3_);
    vec4 c1_ = ((((u_2.vp0_ * E.x) + (u_2.vp1_ * E.y)) + (u_2.vp2_ * E.z)) + u_2.vp3_);
    float _e347 = len;
    if ((((_e347 < 0.001) || (c0_.w <= 1e-6)) || (c1_.w <= 1e-6))) {
        vec4 _e358 = none(color_1);
        _fs2p_location0 = _e358;
        return;
    }
    float k0_1 = (1.0 / c0_.w);
    float k1_1 = (1.0 / c1_.w);
    vec2 s0_ = (((c0_.xy * k0_1) * 0.5) + vec2(0.5));
    vec2 dir_1 = ((((c1_.xy * k1_1) * 0.5) + vec2(0.5)) - s0_);
    if ((dir_1.x > 1e-6)) {
        float _e385 = t_end;
        t_end = min(_e385, ((1.0 - s0_.x) / dir_1.x));
    } else {
        if ((dir_1.x < -1e-6)) {
            float _e395 = t_end;
            t_end = min(_e395, (-(s0_.x) / dir_1.x));
        }
    }
    if ((dir_1.y > 1e-6)) {
        float _e404 = t_end;
        t_end = min(_e404, ((1.0 - s0_.y) / dir_1.y));
    } else {
        if ((dir_1.y < -1e-6)) {
            float _e414 = t_end;
            t_end = min(_e414, (-(s0_.y) / dir_1.y));
        }
    }
    float _e422 = t_end;
    float span_px = (length((dir_1 / e)) * max(_e422, 0.0));
    if ((span_px < 2.0)) {
        vec4 _e428 = none(color_1);
        _fs2p_location0 = _e428;
        return;
    }
    float steps = clamp(ceil((span_px * 0.5)), 4.0, max(u_2.p0_.w, 4.0));
    float _e438 = t_end;
    float dt = (_e438 / steps);
    prev_z = view_dist;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e622 = i_1;
            i_1 = (_e622 + 1);
        }
        loop_init = false;
        int _e455 = i_1;
        if ((_e455 < 96)) {
        } else {
            break;
        }
        {
            int _e457 = i_1;
            if ((float(_e457) >= steps)) {
                break;
            }
            int _e460 = i_1;
            float t_1 = (((float(_e460) + 1.0) - jitter) * dt);
            vec2 q_1 = (s0_ + (dir_1 * t_1));
            vec3 _e468 = P_1;
            float _e469 = len;
            float _e470 = ray_length(_e469, t_1, k0_1, k1_1);
            vec3 Q = (_e468 + (R * _e470));
            float qz = length((Q - u_2.cam.xyz));
            vec2 _e481 = turned(q_1, u_2.px.z);
            vec4 _e483 = textureLod(tex1, vec2(_e481), 0.0);
            float sd = _e483.x;
            vec3 _e485 = world(q_1, sd, u_2);
            float behind = ((sd >= 0.99999) ? -1.0 : (qz - length((_e485 - u_2.cam.xyz))));
            if ((behind <= 0.0)) {
                front = true;
                prev_t = t_1;
                prev_z = qz;
                continue;
            }
            bool _e498 = front;
            if (_e498) {
                float _e499 = prev_t;
                lo = _e499;
                hi = t_1;
                k = 0;
                bool loop_init_1 = true;
                while(true) {
                    if (!loop_init_1) {
                        int _e549 = k;
                        k = (_e549 + 1);
                    }
                    loop_init_1 = false;
                    int _e505 = k;
                    if ((_e505 < 8)) {
                    } else {
                        break;
                    }
                    {
                        int _e507 = k;
                        if ((float(_e507) >= u_2.p1_.w)) {
                            break;
                        }
                        float _e512 = lo;
                        float _e513 = hi;
                        float m = (0.5 * (_e512 + _e513));
                        vec2 mq = (s0_ + (dir_1 * m));
                        vec3 _e519 = P_1;
                        float _e520 = len;
                        float _e521 = ray_length(_e520, m, k0_1, k1_1);
                        vec3 M = (_e519 + (R * _e521));
                        vec2 _e528 = turned(mq, u_2.px.z);
                        vec4 _e530 = textureLod(tex1, vec2(_e528), 0.0);
                        float md = _e530.x;
                        if ((md < 0.99999)) {
                            vec3 _e540 = world(mq, md, u_2);
                            local = (length((M - u_2.cam.xyz)) > length((_e540 - u_2.cam.xyz)));
                        } else {
                            local = false;
                        }
                        bool _e547 = local;
                        if (_e547) {
                            hi = m;
                        } else {
                            lo = m;
                        }
                    }
                }
                float _e551 = hi;
                vec2 hq = (s0_ + (dir_1 * _e551));
                vec3 _e554 = P_1;
                float _e555 = len;
                float _e556 = hi;
                float _e557 = ray_length(_e555, _e556, k0_1, k1_1);
                vec3 H = (_e554 + (R * _e557));
                vec2 _e564 = turned(hq, u_2.px.z);
                vec4 _e566 = textureLod(tex1, vec2(_e564), 0.0);
                float hd = _e566.x;
                vec3 _e568 = world(hq, hd, u_2);
                float gap = (length((H - u_2.cam.xyz)) - length((_e568 - u_2.cam.xyz)));
                float _e580 = prev_z;
                float thick = (u_2.p0_.z + (abs((qz - _e580)) * exp2(-(u_2.p1_.w))));
                vec3 _e589 = P_1;
                vec3 _e591 = N_1;
                float plane = dot((_e568 - _e589), _e591);
                float tol = (0.002 + (0.001 * view_dist));
                if ((((hd < 0.99999) && (gap < thick)) && (plane > tol))) {
                    hit_uv = hq;
                    vec3 _e603 = P_1;
                    hit_d = length((H - _e603));
                    hit_conf = ((1.0 - smoothstep((thick - (0.85 * u_2.p0_.z)), thick, gap)) * smoothstep(tol, ((4.0 * tol) + 0.03), plane));
                    break;
                }
            }
            front = false;
            prev_t = t_1;
            prev_z = qz;
        }
    }
    float _e625 = hit_uv.x;
    if ((_e625 < 0.0)) {
)"
R"(        vec4 _e628 = none(color_1);
        _fs2p_location0 = _e628;
        return;
    }
    vec2 _e629 = hit_uv;
    vec2 _e632 = hit_uv;
    vec2 edge = min(_e629, (vec2(1.0) - _e632));
    float _e642 = hit_d;
    float _e652 = hit_conf;
    fade = ((smoothstep(0.0, u_2.p1_.z, min(edge.x, edge.y)) * (1.0 - smoothstep(0.7, 1.0, (_e642 / u_2.p0_.y)))) * _e652);
    vec2 hp = (e * 0.75);
    vec2 _e659 = hit_uv;
    vec2 _e668 = turned(clamp((_e659 + hp), vec2(0.0), vec2(1.0)), u_2.px.z);
    vec4 _e670 = textureLod(tex0, vec2(_e668), 0.0);
    vec3 _e672 = bounded(_e670.xyz);
    vec2 _e675 = hit_uv;
    vec2 _e684 = turned(clamp((_e675 - hp), vec2(0.0), vec2(1.0)), u_2.px.z);
    vec4 _e686 = textureLod(tex0, vec2(_e684), 0.0);
    vec3 _e688 = bounded(_e686.xyz);
    vec2 _e692 = hit_uv;
    vec2 _e705 = turned(clamp((_e692 + vec2(hp.x, -(hp.y))), vec2(0.0), vec2(1.0)), u_2.px.z);
    vec4 _e707 = textureLod(tex0, vec2(_e705), 0.0);
    vec3 _e709 = bounded(_e707.xyz);
    vec2 _e713 = hit_uv;
    vec2 _e726 = turned(clamp((_e713 + vec2(-(hp.x), hp.y)), vec2(0.0), vec2(1.0)), u_2.px.z);
    vec4 _e728 = textureLod(tex0, vec2(_e726), 0.0);
    vec3 _e730 = bounded(_e728.xyz);
    reflected = (0.25 * (((_e672 + _e688) + _e709) + _e730));
    float _e735 = rough;
    float _e736 = rough;
    float _e738 = hit_d;
    float cone = (((_e735 * _e736) * _e738) * 0.5);
    if ((cone > 0.001)) {
        vec3 side = normalize(cross(V, ((abs(V.y) < 0.95) ? vec3(0.0, 1.0, 0.0) : vec3(1.0, 0.0, 0.0))));
        vec3 _e759 = P_1;
        float _e760 = hit_d;
        vec3 HC = (_e759 + (R * _e760));
        vec3 _e765 = projected((HC + (side * cone)), u_2);
        vec3 _e767 = projected(HC, u_2);
        vec2 rs = (_e765.xy - _e767.xy);
        float rad_full = length(rs);
        float rad = min(rad_full, 0.03);
        if ((rad_full > 0.03)) {
            float _e775 = fade;
            fade = (_e775 * ((0.03 / rad_full) * (0.03 / rad_full)));
        }
        if ((rad > (1.5 * e.x))) {
            vec3 _e786 = reflected;
            float _e787 = luma(_e786);
            float lim_13_ = max((2.0 * _e787), 0.3);
            vec3 _e792 = reflected;
            acc = (_e792 * 2.0);
            float a = (jitter * 6.2831855);
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e844 = k_1;
                    k_1 = (_e844 + 1);
                }
                loop_init_2 = false;
                int _e801 = k_1;
                if ((_e801 < 8)) {
                } else {
                    break;
                }
                {
                    int _e803 = k_1;
                    float ang = (a + (float(_e803) * 2.3999631));
                    int _e808 = k_1;
                    float rr = (rad * sqrt(((float(_e808) + 0.5) / 8.0)));
                    vec2 _e818 = hit_uv;
                    vec2 _e831 = turned(clamp((_e818 + (vec2(cos(ang), sin(ang)) * rr)), vec2(0.0), vec2(1.0)), u_2.px.z);
                    vec4 _e833 = textureLod(tex0, vec2(_e831), 0.0);
                    vec3 _e835 = bounded(_e833.xyz);
                    float _e836 = luma(_e835);
                    vec3 _e837 = acc;
                    acc = (_e837 + ((_e836 > lim_13_) ? (_e835 * (lim_13_ / _e836)) : _e835));
                }
            }
            vec3 _e846 = acc;
            reflected = (_e846 * 0.1);
        }
        float _e849 = fade;
        float _e850 = rough;
        fade = (_e849 * (1.0 - (0.5 * _e850)));
    }
    {
        vec3 _e856 = reflected;
        float _e857 = fade;
        _fs2p_location0 = vec4(_e856, clamp(_e857, 0.0, 1.0));
        return;
    }
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct S1_Space {
    float4 px;
    float4 p0;
    float4 p1;
    float4 p2;
    float4 p3;
    float4 vp0;
    float4 vp1;
    float4 vp2;
    float4 vp3;
    float4 ivp0;
    float4 ivp1;
    float4 ivp2;
    float4 ivp3;
    float4 cam;
};

inline __attribute__((always_inline)) S1_Corner corner(float2 at) {
    return S1_Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

struct screen_vertex_in {
    float2 at [[attribute(0)]];
};

vertex S1_Corner vs_main(screen_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return corner(at);
}

inline __attribute__((always_inline)) float2 turned(float2 at, float flip) {
    return float2(at.x, select(at.y, 1.0f - at.y, flip > 0.5f));
}

inline __attribute__((always_inline)) float3 world(float2 sp, float d, S1_Space u) {
    float z = select(d * 2.0f - 1.0f, d, u.cam.w > 0.5f);
    float4 h = u.ivp0 * (sp.x * 2.0f - 1.0f) + u.ivp1 * (sp.y * 2.0f - 1.0f) + u.ivp2 * z + u.ivp3;
    return h.xyz / select(1e-7f, h.w, abs(h.w) > 1e-7f);
}

inline __attribute__((always_inline)) float3 projected(float3 p, S1_Space u) {
    float4 c = u.vp0 * p.x + u.vp1 * p.y + u.vp2 * p.z + u.vp3;
    float3 n = c.xyz / select(1e-7f, c.w, c.w > 1e-7f);
    return float3(n.xy * 0.5f + 0.5f, select(n.z * 0.5f + 0.5f, n.z, u.cam.w > 0.5f));
}

inline __attribute__((always_inline)) float linear_depth(float d, float n, float f, float ortho) {
    if (ortho > 0.5f) {
        return mix(n, f, d);
    }
    return n * f / max(f - d * (f - n), 0.0001f);
}

inline __attribute__((always_inline)) float4 none(float4 color) {
    {
        return float4(0.0f);
    }
}

inline __attribute__((always_inline)) float3 facing(float2 e) {
    float3 n = float3(e, 1.0f - abs(e.x) - abs(e.y));
    float t = max(-n.z, 0.0f);
    return normalize(float3(n.x + select(t, -t, n.x >= 0.0f), n.y + select(t, -t, n.y >= 0.0f), n.z));
}

inline __attribute__((always_inline)) float ray_length(float len, float t, float k0, float k1) {
    return len * t * k1 / max(mix(k0, k1, t), 1e-8f);
}

inline __attribute__((always_inline)) float luma(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
}

inline __attribute__((always_inline)) float3 bounded(float3 light) {
    float3 c = max(light, float3(0.0f));
    float l = luma(c);
    return select(c, c * (32.0f / l), l > 32.0f);
}

inline __attribute__((always_inline)) float3 limited(float3 c, float lim) {
    float l = luma(c);
    return select(c, c * (lim / l), l > lim);
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant S1_Space& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> depth [[texture(1)]], sampler depth_sampler [[sampler(1)]], texture2d<float> surface [[texture(2)]], sampler surface_sampler [[sampler(2)]]) {
    float2 s = corner_var.at;
    float2 uv = turned(s, u.px.z);
    float4 color = picture.sample(picture_sampler, uv, level(0.0f));
    float d = depth.sample(depth_sampler, uv, level(0.0f)).x;
    if ((d >= 0.99999f) || (u.p0.x <= 0.0f)) {
        return none(color);
    }
    float3 P = world(s, d, u);
    float2 e = u.p2.xy;
    float d_r = depth.sample(depth_sampler, turned(s + float2(e.x, 0.0f), u.px.z), level(0.0f)).x;
    float d_l = depth.sample(depth_sampler, turned(s - float2(e.x, 0.0f), u.px.z), level(0.0f)).x;
    float d_u = depth.sample(depth_sampler, turned(s + float2(0.0f, e.y), u.px.z), level(0.0f)).x;
    float d_d = depth.sample(depth_sampler, turned(s - float2(0.0f, e.y), u.px.z), level(0.0f)).x;
    float3 p_r = world(s + float2(e.x, 0.0f), d_r, u);
    float3 p_l = world(s - float2(e.x, 0.0f), d_l, u);
    float3 p_u = world(s + float2(0.0f, e.y), d_u, u);
    float3 p_d = world(s - float2(0.0f, e.y), d_d, u);
    float3 ddx = select(P - p_l, p_r - P, abs(d_r - d) < abs(d - d_l));
    float3 ddy = select(P - p_d, p_u - P, abs(d_u - d) < abs(d - d_d));
    float3 N = normalize(cross(ddx, ddy));
    float rough = u.p2.z;
    float metal_ = float(0.0f);
    float fades = float(1.0f);
    {
        float4 g = surface.sample(surface_sampler, uv, level(0.0f));
        if (g.z > 0.02f) {
            N = facing(g.xy);
            if ((g.z >= u.p3.y) || (u.p3.w < 0.5f)) {
                return none(color);
            }
            metal_ = g.w * u.p3.z;
            fades = 1.0f - smoothstep(u.p3.x, u.p3.y, g.z);
            rough = max(u.p2.z, g.z);
        }
    }
    float3 to_cam = u.cam.xyz - P;
    float view_dist = length(to_cam);
    float3 V = to_cam / max(view_dist, 0.0001f);
    if (dot(N, V) < 0.0f) {
        N = -N;
    }
    if (N.y < u.p1.x) {
        return none(color);
    }
    float3 R = reflect(-V, N);
    float cos_theta = clamp(dot(N, V), 0.0f, 1.0f);
    float schlick = 0.04f + 0.96f * powr(1.0f - cos_theta, 5.0f);
    float reflectance = mix(u.p0.x * mix(1.0f, schlick, u.p1.y), u.p0.x, metal_) * fades;
    float2 jp = floor(s / e) + float2(u.p2.w * 5.588238f, u.p2.w * 5.588238f);
    float jitter = fract(52.982918f * fract(dot(jp, float2(0.06711056f, 0.00583715f))));
    P = P + N * (view_dist * 0.002f);
    float len = u.p0.y;
    float w0 = u.vp0.w * P.x + u.vp1.w * P.y + u.vp2.w * P.z + u.vp3.w;
    float wr = u.vp0.w * R.x + u.vp1.w * R.y + u.vp2.w * R.z;
    if (wr < (-1e-6f)) {
        len = min(len, max(w0 - 0.05f, 0.0f) / (-wr) * 0.98f);
    }
    float3 E = P + R * len;
    float4 c0 = u.vp0 * P.x + u.vp1 * P.y + u.vp2 * P.z + u.vp3;
    float4 c1 = u.vp0 * E.x + u.vp1 * E.y + u.vp2 * E.z + u.vp3;
    if (((len < 0.001f) || (c0.w <= 1e-6f)) || (c1.w <= 1e-6f)) {
        return none(color);
    }
    float k0 = 1.0f / c0.w;
    float k1 = 1.0f / c1.w;
    float2 s0 = c0.xy * k0 * 0.5f + 0.5f;
    float2 dir = c1.xy * k1 * 0.5f + 0.5f - s0;
    float t_end = float(1.0f);
    if (dir.x > 1e-6f) {
        t_end = min(t_end, (1.0f - s0.x) / dir.x);
    } else if (dir.x < (-1e-6f)) {
        t_end = min(t_end, (-s0.x) / dir.x);
    }
    if (dir.y > 1e-6f) {
        t_end = min(t_end, (1.0f - s0.y) / dir.y);
    } else if (dir.y < (-1e-6f)) {
        t_end = min(t_end, (-s0.y) / dir.y);
    }
    float span_px = length(dir / e) * max(t_end, 0.0f);
    if (span_px < 2.0f) {
        return none(color);
    }
    float steps = clamp(ceil(span_px * 0.5f), 4.0f, max(u.p0.w, 4.0f));
    float dt = t_end / steps;
    float prev_t = float(0.0f);
    float prev_z = view_dist;
    bool front = true;
    float2 hit_uv = float2(-1.0f);
    float hit_d = float(0.0f);
    float hit_conf = float(0.0f);
    for (int i = 0, i_end5 = 96; i < i_end5; i++) {
        if (float(i) >= steps) {
            break;
        }
        float t = (float(i) + 1.0f - jitter) * dt;
        float2 q = s0 + dir * t;
        float3 Q = P + R * ray_length(len, t, k0, k1);
        float qz = length(Q - u.cam.xyz);
        float sd = depth.sample(depth_sampler, turned(q, u.px.z), level(0.0f)).x;
        float behind = select(qz - length(world(q, sd, u) - u.cam.xyz), -1.0f, sd >= 0.99999f);
        if (behind <= 0.0f) {
            front = true;
            prev_t = t;
            prev_z = qz;
            continue;
        }
        if (front) {
            float lo = prev_t;
            float hi = t;
            for (int k = 0, k_end6 = 8; k < k_end6; k++) {
                if (float(k) >= u.p1.w) {
                    break;
                }
                float m = 0.5f * (lo + hi);
                float2 mq = s0 + dir * m;
                float3 M = P + R * ray_length(len, m, k0, k1);
                float md = depth.sample(depth_sampler, turned(mq, u.px.z), level(0.0f)).x;
                if ((md < 0.99999f) && (length(M - u.cam.xyz) > length(world(mq, md, u) - u.cam.xyz))) {
                    hi = m;
                } else {
                    lo = m;
                }
            }
            float2 hq = s0 + dir * hi;
            float3 H = P + R * ray_length(len, hi, k0, k1);
            float hd = depth.sample(depth_sampler, turned(hq, u.px.z), level(0.0f)).x;
            float3 S = world(hq, hd, u);
            float gap = length(H - u.cam.xyz) - length(S - u.cam.xyz);
            float thick = u.p0.z + abs(qz - prev_z) * exp2(-u.p1.w);
            float plane = dot(S - P, N);
            float tol = 0.002f + 0.001f * view_dist;
            if (((hd < 0.99999f) && (gap < thick)) && (plane > tol)) {
                hit_uv = hq;
                hit_d = length(H - P);
                hit_conf = (1.0f - smoothstep(thick - 0.85f * u.p0.z, thick, gap)) * smoothstep(tol, 4.0f * tol + 0.03f, plane);
                break;
            }
        }
        front = false;
        prev_t = t;
        prev_z = qz;
    }
    if (hit_uv.x < 0.0f) {
        return none(color);
    }
    float2 edge = min(hit_uv, float2(1.0f) - hit_uv);
    float fade = smoothstep(0.0f, u.p1.z, min(edge.x, edge.y)) * (1.0f - smoothstep(0.7f, 1.0f, hit_d / u.p0.y)) * hit_conf;
    float2 hp = e * 0.75f;
    float3 reflected = 0.25f * (bounded(picture.sample(picture_sampler, turned(clamp(hit_uv + hp, float2(0.0f), float2(1.0f)), u.px.z), level(0.0f)).xyz) + bounded(picture.sample(picture_sampler, turned(clamp(hit_uv - hp, float2(0.0f), float2(1.0f)), u.px.z), level(0.0f)).xyz) + bounded(picture.sample(picture_sampler, turned(clamp(hit_uv + float2(hp.x, -hp.y), float2(0.0f), float2(1.0f)), u.px.z), level(0.0f)).xyz) + bounded(picture.sample(picture_sampler, turned(clamp(hit_uv + float2(-hp.x, hp.y), float2(0.0f), float2(1.0f)), u.px.z), level(0.0f)).xyz));
    float cone = rough * rough * hit_d * 0.5f;
    if (cone > 0.001f) {
        float3 side = normalize(cross(V, select(float3(1.0f, 0.0f, 0.0f), float3(0.0f, 1.0f, 0.0f), abs(V.y) < 0.95f)));
        float3 HC = P + R * hit_d;
        float2 rs = projected(HC + side * cone, u).xy - projected(HC, u).xy;
        float rad_full = length(rs);
        float rad = min(rad_full, 0.03f);
        if (rad_full > 0.03f) {
            fade *= 0.03f / rad_full * (0.03f / rad_full);
        }
        if (rad > 1.5f * e.x) {
            float lim = max(2.0f * luma(reflected), 0.3f);
            float3 acc = reflected * 2.0f;
            float a = jitter * 6.2831855f;
            for (int k = 0, k_end7 = 8; k < k_end7; k++) {
                float ang = a + float(k) * 2.3999631f;
                float rr = rad * sqrt((float(k) + 0.5f) / 8.0f);
                acc = acc + limited(bounded(picture.sample(picture_sampler, turned(clamp(hit_uv + float2(cos(ang), sin(ang)) * rr, float2(0.0f), float2(1.0f)), u.px.z), level(0.0f)).xyz), lim);
            }
            reflected = acc * 0.1f;
        }
        fade *= 1.0f - 0.5f * rough;
    }
    {
        return float4(reflected, clamp(fade, 0.0f, 1.0f));
    }
}
)");

} // namespace reflection_hits

namespace traced_history {

inline constexpr const char* kVertex = R"(
struct S1_Corner {
    vec4 position;
    vec2 at;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    S1_Corner _tmp_return = S1_Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.at;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct S1_Corner {
    vec4 position;
    vec2 at;
};
struct S1_Space {
    vec4 px;
    vec4 p0_;
    vec4 p1_;
    vec4 p2_;
    vec4 p3_;
    vec4 vp0_;
    vec4 vp1_;
    vec4 vp2_;
    vec4 vp3_;
    vec4 ivp0_;
    vec4 ivp1_;
    vec4 ivp2_;
    vec4 ivp3_;
    vec4 cam;
};
layout(std140) uniform U0 { S1_Space u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

vec3 world(vec2 sp, float d, S1_Space u) {
    float z = ((u.cam.w > 0.5) ? d : ((d * 2.0) - 1.0));
    vec4 h = ((((u.ivp0_ * ((sp.x * 2.0) - 1.0)) + (u.ivp1_ * ((sp.y * 2.0) - 1.0))) + (u.ivp2_ * z)) + u.ivp3_);
    return (h.xyz / vec3(((abs(h.w) > 1e-7) ? h.w : 1e-7)));
}

vec3 projected(vec3 p, S1_Space u_1) {
    vec4 c_1 = ((((u_1.vp0_ * p.x) + (u_1.vp1_ * p.y)) + (u_1.vp2_ * p.z)) + u_1.vp3_);
    vec3 n_1 = (c_1.xyz / vec3(((c_1.w > 1e-7) ? c_1.w : 1e-7)));
    return vec3(((n_1.xy * 0.5) + vec2(0.5)), ((u_1.cam.w > 0.5) ? n_1.z : ((n_1.z * 0.5) + 0.5)));
}

void main() {
    S1_Corner corner_var_3 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec4 lo_1 = vec4(0.0);
    vec4 hi_1 = vec4(0.0);
    int y_1 = -1;
    int x_1 = 0;
    S1_Space u_2 = u0;
    vec2 s = corner_var_3.at;
    vec2 _e6 = turned(s, u_2.px.z);
    vec4 cur = textureLod(tex0, vec2(_e6), 0.0);
    if ((u_2.p0_.z < 0.5)) {
        _fs2p_location0 = cur;
        return;
    }
    vec4 _e18 = textureLod(tex2, vec2(_e6), 0.0);
    float d_2 = _e18.x;
    if ((d_2 >= 0.99999)) {
        _fs2p_location0 = cur;
        return;
    }
    vec3 _e22 = world(s, d_2, u_2);
    vec3 _e23 = projected(_e22, u_2);
    if (((((_e23.x < 0.0) || (_e23.y < 0.0)) || (_e23.x > 1.0)) || (_e23.y > 1.0))) {
        _fs2p_location0 = cur;
        return;
    }
    lo_1 = cur;
    hi_1 = cur;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e75 = y_1;
            y_1 = (_e75 + 1);
        }
        loop_init = false;
        int _e44 = y_1;
        if ((_e44 < 2)) {
        } else {
            break;
        }
        {
            x_1 = -1;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e72 = x_1;
                    x_1 = (_e72 + 1);
                }
                loop_init_1 = false;
                int _e49 = x_1;
                if ((_e49 < 2)) {
                } else {
                    break;
                }
                {
                    int _e53 = x_1;
                    int _e55 = y_1;
                    vec2 _e64 = turned((s + (vec2(float(_e53), float(_e55)) * u_2.p0_.xy)), u_2.px.z);
                    vec4 c_3 = textureLod(tex0, vec2(_e64), 0.0);
                    vec4 _e67 = lo_1;
                    lo_1 = min(_e67, c_3);
                    vec4 _e69 = hi_1;
                    hi_1 = max(_e69, c_3);
                }
            }
        }
    }
    vec2 _e82 = turned(_e23.xy, u_2.px.z);
    vec4 _e84 = textureLod(tex1, vec2(_e82), 0.0);
    vec4 _e85 = lo_1;
    vec4 _e86 = hi_1;
    vec4 hist = clamp(_e84, _e85, _e86);
    _fs2p_location0 = mix(cur, hist, u_2.p0_.w);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct S1_Space {
    float4 px;
    float4 p0;
    float4 p1;
    float4 p2;
    float4 p3;
    float4 vp0;
    float4 vp1;
    float4 vp2;
    float4 vp3;
    float4 ivp0;
    float4 ivp1;
    float4 ivp2;
    float4 ivp3;
    float4 cam;
};

inline __attribute__((always_inline)) S1_Corner corner(float2 at) {
    return S1_Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

struct screen_vertex_in {
    float2 at [[attribute(0)]];
};

vertex S1_Corner vs_main(screen_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return corner(at);
}

inline __attribute__((always_inline)) float2 turned(float2 at, float flip) {
    return float2(at.x, select(at.y, 1.0f - at.y, flip > 0.5f));
}

inline __attribute__((always_inline)) float3 world(float2 sp, float d, S1_Space u) {
    float z = select(d * 2.0f - 1.0f, d, u.cam.w > 0.5f);
    float4 h = u.ivp0 * (sp.x * 2.0f - 1.0f) + u.ivp1 * (sp.y * 2.0f - 1.0f) + u.ivp2 * z + u.ivp3;
    return h.xyz / select(1e-7f, h.w, abs(h.w) > 1e-7f);
}

inline __attribute__((always_inline)) float3 projected(float3 p, S1_Space u) {
    float4 c = u.vp0 * p.x + u.vp1 * p.y + u.vp2 * p.z + u.vp3;
    float3 n = c.xyz / select(1e-7f, c.w, c.w > 1e-7f);
    return float3(n.xy * 0.5f + 0.5f, select(n.z * 0.5f + 0.5f, n.z, u.cam.w > 0.5f));
}

inline __attribute__((always_inline)) float linear_depth(float d, float n, float f, float ortho) {
    if (ortho > 0.5f) {
        return mix(n, f, d);
    }
    return n * f / max(f - d * (f - n), 0.0001f);
}

inline __attribute__((always_inline)) float4 none(float4 color) {
    return color;
}

inline __attribute__((always_inline)) float ray_length(float len, float t, float k0, float k1) {
    return len * t * k1 / max(mix(k0, k1, t), 1e-8f);
}

inline __attribute__((always_inline)) float luma(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
}

inline __attribute__((always_inline)) float3 bounded(float3 light) {
    float3 c = max(light, float3(0.0f));
    float l = luma(c);
    return select(c, c * (32.0f / l), l > 32.0f);
}

inline __attribute__((always_inline)) float3 limited(float3 c, float lim) {
    float l = luma(c);
    return select(c, c * (lim / l), l > lim);
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant S1_Space& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> before [[texture(1)]], sampler before_sampler [[sampler(1)]], texture2d<float> depth [[texture(2)]], sampler depth_sampler [[sampler(2)]]) {
    float2 s = corner_var.at;
    float2 uv = turned(s, u.px.z);
    float4 cur = picture.sample(picture_sampler, uv, level(0.0f));
    if (u.p0.z < 0.5f) {
        return cur;
    }
    float d = depth.sample(depth_sampler, uv, level(0.0f)).x;
    if (d >= 0.99999f) {
        return cur;
    }
    float3 P = world(s, d, u);
    float3 q = projected(P, u);
    if ((((q.x < 0.0f) || (q.y < 0.0f)) || (q.x > 1.0f)) || (q.y > 1.0f)) {
        return cur;
    }
    float4 lo = cur;
    float4 hi = cur;
    for (int y = (-1), y_end8 = 2; y < y_end8; y++) {
        for (int x = (-1), x_end9 = 2; x < x_end9; x++) {
            float4 c = picture.sample(picture_sampler, turned(s + float2(float(x), float(y)) * u.p0.xy, u.px.z), level(0.0f));
            lo = min(lo, c);
            hi = max(hi, c);
        }
    }
    float4 hist = clamp(before.sample(before_sampler, turned(q.xy, u.px.z), level(0.0f)), lo, hi);
    return mix(cur, hist, u.p0.w);
}
)");

} // namespace traced_history

namespace traced_apply {

inline constexpr const char* kVertex = R"(
struct S1_Corner {
    vec4 position;
    vec2 at;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    S1_Corner _tmp_return = S1_Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.at;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct S1_Corner {
    vec4 position;
    vec2 at;
};
struct S1_Space {
    vec4 px;
    vec4 p0_;
    vec4 p1_;
    vec4 p2_;
    vec4 p3_;
    vec4 vp0_;
    vec4 vp1_;
    vec4 vp2_;
    vec4 vp3_;
    vec4 ivp0_;
    vec4 ivp1_;
    vec4 ivp2_;
    vec4 ivp3_;
    vec4 cam;
};
layout(std140) uniform U0 { S1_Space u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

uniform highp sampler2D tex3;

uniform highp sampler2D tex4;

uniform highp sampler2D tex5;

uniform highp sampler2D tex6;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

vec3 world(vec2 sp, float d, S1_Space u) {
    float z = ((u.cam.w > 0.5) ? d : ((d * 2.0) - 1.0));
    vec4 h = ((((u.ivp0_ * ((sp.x * 2.0) - 1.0)) + (u.ivp1_ * ((sp.y * 2.0) - 1.0))) + (u.ivp2_ * z)) + u.ivp3_);
    return (h.xyz / vec3(((abs(h.w) > 1e-7) ? h.w : 1e-7)));
}

void main() {
    S1_Corner corner_var_4 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec3 rgb = vec3(0.0);
    float conf = 0.0;
    float wsum = 0.0;
    int j_1 = 0;
    int i_2 = 0;
    S1_Space u_2 = u0;
    vec2 s = corner_var_4.at;
    vec2 _e6 = turned(s, u_2.px.z);
    vec4 color_1 = textureLod(tex0, vec2(_e6), 0.0);
    vec4 W = textureLod(tex3, vec2(_e6), 0.0);
    if (((W.w < 0.5) || (u_2.p0_.x <= 0.0))) {
        _fs2p_location0 = color_1;
        return;
    }
    vec4 _e26 = textureLod(tex2, vec2(_e6), 0.0);
    float rough_1 = _e26.z;
    if (((rough_1 <= 0.02) || (rough_1 > u_2.p0_.y))) {
        _fs2p_location0 = color_1;
        return;
    }
    vec4 _e37 = textureLod(tex5, vec2(_e6), 0.0);
    float d_2 = _e37.x;
    if ((d_2 >= 0.99999)) {
        _fs2p_location0 = color_1;
        return;
    }
    vec3 _e41 = world(s, d_2, u_2);
    float vd = length((_e41 - u_2.cam.xyz));
    if ((u_2.p1_.z > 0.5)) {
        vec4 r = textureLod(tex1, vec2(_e6), 0.0);
        if ((r.w <= 0.0001)) {
            _fs2p_location0 = color_1;
            return;
        }
        rgb = r.xyz;
        conf = r.w;
        wsum = 1.0;
    } else {
        vec2 t_1 = ((s / u_2.p1_.xy) - vec2(0.5));
        vec2 f_1 = fract(t_1);
        vec2 base = ((floor(t_1) + vec2(0.5)) * u_2.p1_.xy);
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e165 = j_1;
                j_1 = (_e165 + 1);
            }
            loop_init = false;
            int _e84 = j_1;
            if ((_e84 < 2)) {
            } else {
                break;
            }
            {
                i_2 = 0;
                bool loop_init_1 = true;
                while(true) {
                    if (!loop_init_1) {
                        int _e162 = i_2;
                        i_2 = (_e162 + 1);
                    }
                    loop_init_1 = false;
                    int _e89 = i_2;
                    if ((_e89 < 2)) {
                    } else {
                        break;
                    }
                    {
                        int _e91 = i_2;
                        int _e93 = j_1;
                        vec2 q_1 = clamp((base + (vec2(float(_e91), float(_e93)) * u_2.p1_.xy)), vec2(0.0), vec2(1.0));
                        vec2 _e109 = turned(q_1, u_2.px.z);
                        vec4 r_1 = textureLod(tex1, vec2(_e109), 0.0);
                        vec2 _e116 = turned(q_1, u_2.px.z);
                        vec4 a = textureLod(tex6, vec2(_e116), 0.0);
                        int _e123 = i_2;
                        int _e131 = j_1;
                        float bil = (((_e123 == 0) ? (1.0 - f_1.x) : f_1.x) * ((_e131 == 0) ? (1.0 - f_1.y) : f_1.y));
                        float w = ((bil * exp((-(abs((a.z - vd))) / max((vd * 0.03), 0.01)))) + 1e-5);
                        vec3 _e149 = rgb;
                        rgb = (_e149 + ((r_1.xyz * r_1.w) * w));
                        float _e155 = conf;
                        conf = (_e155 + (r_1.w * w));
                        float _e159 = wsum;
                        wsum = (_e159 + w);
                    }
                }
            }
        }
    }
    float _e167 = conf;
    if ((_e167 <= 0.0001)) {
        _fs2p_location0 = color_1;
        return;
    }
    vec3 _e170 = rgb;
    float _e171 = conf;
    rgb = (_e170 / vec3(_e171));
    float _e174 = conf;
    float _e175 = wsum;
    conf = (_e174 / _e175);
    if ((u_2.p1_.w > 0.5)) {
        vec3 _e181 = rgb;
        _fs2p_location0 = vec4(_e181, color_1.w);
        return;
    }
    float fade_1 = (1.0 - smoothstep(u_2.p0_.z, u_2.p0_.y, rough_1));
    float _e191 = conf;
    float traced_apply_weight_1 = clamp(((_e191 * fade_1) * u_2.p0_.x), 0.0, 1.0);
    vec4 _e202 = textureLod(tex4, vec2(_e6), 0.0);
    vec3 E = _e202.xyz;
    float transmittance = ((u_2.p0_.w > 0.0) ? exp((-(vd) * u_2.p0_.w)) : 1.0);
    float k_2 = (traced_apply_weight_1 * transmittance);
    vec3 _e221 = rgb;
    _fs2p_location0 = vec4(max(((color_1.xyz - (min(E, color_1.xyz) * k_2)) + ((_e221 * W.xyz) * k_2)), vec3(0.0)), color_1.w);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct S1_Space {
    float4 px;
    float4 p0;
    float4 p1;
    float4 p2;
    float4 p3;
    float4 vp0;
    float4 vp1;
    float4 vp2;
    float4 vp3;
    float4 ivp0;
    float4 ivp1;
    float4 ivp2;
    float4 ivp3;
    float4 cam;
};

inline __attribute__((always_inline)) S1_Corner corner(float2 at) {
    return S1_Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

struct screen_vertex_in {
    float2 at [[attribute(0)]];
};

vertex S1_Corner vs_main(screen_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return corner(at);
}

inline __attribute__((always_inline)) float2 turned(float2 at, float flip) {
    return float2(at.x, select(at.y, 1.0f - at.y, flip > 0.5f));
}

inline __attribute__((always_inline)) float3 world(float2 sp, float d, S1_Space u) {
    float z = select(d * 2.0f - 1.0f, d, u.cam.w > 0.5f);
    float4 h = u.ivp0 * (sp.x * 2.0f - 1.0f) + u.ivp1 * (sp.y * 2.0f - 1.0f) + u.ivp2 * z + u.ivp3;
    return h.xyz / select(1e-7f, h.w, abs(h.w) > 1e-7f);
}

inline __attribute__((always_inline)) float3 projected(float3 p, S1_Space u) {
    float4 c = u.vp0 * p.x + u.vp1 * p.y + u.vp2 * p.z + u.vp3;
    float3 n = c.xyz / select(1e-7f, c.w, c.w > 1e-7f);
    return float3(n.xy * 0.5f + 0.5f, select(n.z * 0.5f + 0.5f, n.z, u.cam.w > 0.5f));
}

inline __attribute__((always_inline)) float linear_depth(float d, float n, float f, float ortho) {
    if (ortho > 0.5f) {
        return mix(n, f, d);
    }
    return n * f / max(f - d * (f - n), 0.0001f);
}

inline __attribute__((always_inline)) float4 none(float4 color) {
    return color;
}

inline __attribute__((always_inline)) float ray_length(float len, float t, float k0, float k1) {
    return len * t * k1 / max(mix(k0, k1, t), 1e-8f);
}

inline __attribute__((always_inline)) float luma(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
}

inline __attribute__((always_inline)) float3 bounded(float3 light) {
    float3 c = max(light, float3(0.0f));
    float l = luma(c);
    return select(c, c * (32.0f / l), l > 32.0f);
}

inline __attribute__((always_inline)) float3 limited(float3 c, float lim) {
    float l = luma(c);
    return select(c, c * (lim / l), l > lim);
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant S1_Space& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> traced [[texture(1)]], sampler traced_sampler [[sampler(1)]], texture2d<float> surface [[texture(2)]], sampler surface_sampler [[sampler(2)]], texture2d<float> weight [[texture(3)]], sampler weight_sampler [[sampler(3)]], texture2d<float> surround [[texture(4)]], sampler surround_sampler [[sampler(4)]], texture2d<float> depth [[texture(5)]], sampler depth_sampler [[sampler(5)]], texture2d<float> aux [[texture(6)]], sampler aux_sampler [[sampler(6)]]) {
    float2 s = corner_var.at;
    float2 uv = turned(s, u.px.z);
    float4 color = picture.sample(picture_sampler, uv, level(0.0f));
    float4 W = weight.sample(weight_sampler, uv, level(0.0f));
    if ((W.w < 0.5f) || (u.p0.x <= 0.0f)) {
        return color;
    }
    float rough = surface.sample(surface_sampler, uv, level(0.0f)).z;
    if ((rough <= 0.02f) || (rough > u.p0.y)) {
        return color;
    }
    float d = depth.sample(depth_sampler, uv, level(0.0f)).x;
    if (d >= 0.99999f) {
        return color;
    }
    float3 P = world(s, d, u);
    float vd = length(P - u.cam.xyz);
    float3 rgb = float3(0.0f);
    float conf = float(0.0f);
    float wsum = float(0.0f);
    if (u.p1.z > 0.5f) {
        float4 r = traced.sample(traced_sampler, uv, level(0.0f));
        if (r.w <= 0.0001f) {
            return color;
        }
        rgb = r.xyz;
        conf = r.w;
        wsum = 1.0f;
    } else {
        float2 t = s / u.p1.xy - float2(0.5f);
        float2 f = fract(t);
        float2 base = (floor(t) + float2(0.5f)) * u.p1.xy;
        for (int j = 0, j_end10 = 2; j < j_end10; j++) {
            for (int i = 0, i_end11 = 2; i < i_end11; i++) {
                float2 q = clamp(base + float2(float(i), float(j)) * u.p1.xy, float2(0.0f), float2(1.0f));
                float4 r = traced.sample(traced_sampler, turned(q, u.px.z), level(0.0f));
                float4 a = aux.sample(aux_sampler, turned(q, u.px.z), level(0.0f));
                float bil = select(f.x, 1.0f - f.x, i == 0) * select(f.y, 1.0f - f.y, j == 0);
                float w = bil * exp((-abs(a.z - vd)) / max(vd * 0.03f, 0.01f)) + 1e-5f;
                rgb = rgb + r.xyz * r.w * w;
                conf += r.w * w;
                wsum += w;
            }
        }
    }
    if (conf <= 0.0001f) {
        return color;
    }
    rgb = rgb / conf;
    conf /= wsum;
    if (u.p1.w > 0.5f) {
        return float4(rgb, color.w);
    }
    float fade = 1.0f - smoothstep(u.p0.z, u.p0.y, rough);
    float weight = clamp(conf * fade * u.p0.x, 0.0f, 1.0f);
    float3 E = surround.sample(surround_sampler, uv, level(0.0f)).xyz;
    float transmittance = select(1.0f, exp((-vd) * u.p0.w), u.p0.w > 0.0f);
    float k = weight * transmittance;
    return float4(max(color.xyz - min(E, color.xyz) * k + rgb * W.xyz * k, float3(0.0f)), color.w);
}
)");

} // namespace traced_apply

} // namespace nemi::render::prisma_rays
