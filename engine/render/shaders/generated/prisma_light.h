// Made by tools/fledge/shaders.py from prisma_light.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::prisma_light {

namespace bounce {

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
struct View {
    mat4x4 from_clip;
    mat4x4 previous;
    vec4 eye;
    vec4 prev_eye;
    vec4 px;
    vec4 params;
    vec4 jitter;
    mat4x4 light;
    vec4 sun;
    vec4 sun_color;
    vec4 volume;
    vec4 ambient;
};
layout(std140) uniform U0 { View u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec4 seen(highp sampler2D picture, vec2 at_1, float flip) {
    vec4 _e14 = textureLod(picture, vec2(vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y))), 0.0);
    return _e14;
}

vec4 place(vec2 at_2, float d, View u) {
    return (u.from_clip * vec4(((at_2 * 2.0) - vec2(1.0)), ((d * u.px.w) + (1.0 - u.px.w)), 1.0));
}

void main() {
    S1_Corner corner_var = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec3 n = vec3(0.0);
    vec3 indirect = vec3(0.0);
    int i = 0;
    vec3 qn = vec3(0.0);
    View u_1 = u0;
    vec2 s = corner_var.at;
    vec4 _e8 = seen(tex0, s, u_1.px.z);
    vec4 _e13 = seen(tex1, s, u_1.px.z);
    float deep = _e13.x;
    if ((deep >= 0.99999)) {
        _fs2p_location0 = _e8;
        return;
    }
    vec4 _e17 = place(s, deep, u_1);
    vec3 p_1 = (_e17.xyz / vec3(_e17.w));
    vec2 dx = vec2(u_1.px.x, 0.0);
    vec2 dy = vec2(0.0, u_1.px.y);
    vec4 _e36 = seen(tex1, (s + dx), u_1.px.z);
    vec4 _e38 = place((s + dx), _e36.x, u_1);
    vec4 _e45 = seen(tex1, (s + dy), u_1.px.z);
    vec4 _e47 = place((s + dy), _e45.x, u_1);
    n = cross(((_e38.xyz / vec3(_e38.w)) - p_1), ((_e47.xyz / vec3(_e47.w)) - p_1));
    vec3 _e60 = n;
    vec3 _e61 = n;
    vec3 _e62 = n;
    n = (_e60 * (1.0 / sqrt(max(dot(_e61, _e62), 1e-12))));
    vec3 _e70 = n;
    if ((dot(_e70, (u_1.eye.xyz - p_1)) < 0.0)) {
        vec3 _e77 = n;
        n = -(_e77);
    }
    float footprint = min(96.0, (500.0 / max(length((p_1 - u_1.eye.xyz)), 1.0)));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e246 = i;
            i = (_e246 + 1);
        }
        loop_init = false;
        int _e95 = i;
        if ((_e95 < 16)) {
        } else {
            break;
        }
        {
            int _e97 = i;
            float angle = (float(_e97) * 2.3999631);
            int _e101 = i;
            float radius = (sqrt(((float(_e101) + 0.5) / 16.0)) * footprint);
            vec2 q = (s + (vec2((cos(angle) * u_1.px.x), (sin(angle) * u_1.px.y)) * radius));
            if (((min(q.x, q.y) < 0.0) || (max(q.x, q.y) > 1.0))) {
                continue;
            }
            vec4 _e135 = seen(tex1, q, u_1.px.z);
            float zd = _e135.x;
            if ((zd >= 0.99999)) {
                continue;
            }
            vec4 _e139 = place(q, zd, u_1);
            vec3 delta = ((_e139.xyz / vec3(_e139.w)) - p_1);
            float r2_ = dot(delta, delta);
            if (((r2_ < 0.0025) || (r2_ > 9.0))) {
                continue;
            }
            vec4 _e157 = seen(tex1, (q + dx), u_1.px.z);
            vec4 _e159 = place((q + dx), _e157.x, u_1);
            vec4 _e166 = seen(tex1, (q + dy), u_1.px.z);
            vec4 _e168 = place((q + dy), _e166.x, u_1);
            qn = cross(((_e159.xyz / vec3(_e159.w)) - (_e139.xyz / vec3(_e139.w))), ((_e168.xyz / vec3(_e168.w)) - (_e139.xyz / vec3(_e139.w))));
            vec3 _e189 = qn;
            vec3 _e190 = qn;
            vec3 _e191 = qn;
            qn = (_e189 * (1.0 / sqrt(max(dot(_e190, _e191), 1e-12))));
            vec3 _e199 = qn;
            if ((dot(_e199, (u_1.eye.xyz - (_e139.xyz / vec3(_e139.w)))) < 0.0)) {
                vec3 _e210 = qn;
                qn = -(_e210);
            }
            vec3 direction = (delta / vec3(sqrt(r2_)));
            vec3 _e215 = n;
            vec3 _e219 = qn;
            float weight_1 = (((max(dot(_e215, direction), 0.0) * max(dot(_e219, -(direction)), 0.0)) * (1.0 - (r2_ / 9.0))) / (1.0 + r2_));
            vec3 _e233 = indirect;
            vec4 _e238 = seen(tex0, q, u_1.px.z);
            indirect = (_e233 + (min(_e238.xyz, vec3(8.0)) * weight_1));
        }
    }
    vec3 tint = clamp(_e8.xyz, vec3(0.05), vec3(0.8));
    vec3 _e255 = indirect;
    _fs2p_location0 = vec4((_e8.xyz + ((_e255 * tint) * 0.125)), _e8.w);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct View {
    float4x4 from_clip;
    float4x4 previous;
    float4 eye;
    float4 prev_eye;
    float4 px;
    float4 params;
    float4 jitter;
    float4x4 light;
    float4 sun;
    float4 sun_color;
    float4 volume;
    float4 ambient;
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

inline __attribute__((always_inline)) float4 seen(texture2d<float> picture, sampler picture_sampler, float2 at, float flip) {
    return picture.sample(picture_sampler, turned(at, flip), level(0.0f));
}

inline __attribute__((always_inline)) float4 place(float2 at, float d, View u) {
    return u.from_clip * float4(at * 2.0f - 1.0f, d * u.px.w + (1.0f - u.px.w), 1.0f);
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant View& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> depth [[texture(1)]], sampler depth_sampler [[sampler(1)]]) {
    float2 s = corner_var.at;
    float4 center = seen(picture, picture_sampler, s, u.px.z);
    float deep = seen(depth, depth_sampler, s, u.px.z).x;
    if (deep >= 0.99999f) {
        return center;
    }
    float4 hp = place(s, deep, u);
    float3 p = hp.xyz / hp.w;
    float2 dx = float2(u.px.x, 0.0f);
    float2 dy = float2(0.0f, u.px.y);
    float4 hx = place(s + dx, seen(depth, depth_sampler, s + dx, u.px.z).x, u);
    float4 hy = place(s + dy, seen(depth, depth_sampler, s + dy, u.px.z).x, u);
    float3 n = cross(hx.xyz / hx.w - p, hy.xyz / hy.w - p);
    n = n * (1.0f / sqrt(max(dot(n, n), 1e-12f)));
    if (dot(n, u.eye.xyz - p) < 0.0f) {
        n = -n;
    }
    float3 indirect = float3(0.0f);
    float footprint = min(96.0f, 500.0f / max(length(p - u.eye.xyz), 1.0f));
    for (int i = 0, i_end1 = 16; i < i_end1; i++) {
        float angle = float(i) * 2.3999631f;
        float radius = sqrt((float(i) + 0.5f) / 16.0f) * footprint;
        float2 q = s + float2(cos(angle) * u.px.x, sin(angle) * u.px.y) * radius;
        if ((min(q.x, q.y) < 0.0f) || (max(q.x, q.y) > 1.0f)) {
            continue;
        }
        float zd = seen(depth, depth_sampler, q, u.px.z).x;
        if (zd >= 0.99999f) {
            continue;
        }
        float4 hq = place(q, zd, u);
        float3 delta = hq.xyz / hq.w - p;
        float r2 = dot(delta, delta);
        if ((r2 < 0.0025f) || (r2 > 9.0f)) {
            continue;
        }
        float4 hqx = place(q + dx, seen(depth, depth_sampler, q + dx, u.px.z).x, u);
        float4 hqy = place(q + dy, seen(depth, depth_sampler, q + dy, u.px.z).x, u);
        float3 qn = cross(hqx.xyz / hqx.w - hq.xyz / hq.w, hqy.xyz / hqy.w - hq.xyz / hq.w);
        qn = qn * (1.0f / sqrt(max(dot(qn, qn), 1e-12f)));
        if (dot(qn, u.eye.xyz - hq.xyz / hq.w) < 0.0f) {
            qn = -qn;
        }
        float3 direction = delta / sqrt(r2);
        float weight = max(dot(n, direction), 0.0f) * max(dot(qn, -direction), 0.0f) * (1.0f - r2 / 9.0f) / (1.0f + r2);
        indirect = indirect + min(seen(picture, picture_sampler, q, u.px.z).xyz, float3(8.0f)) * weight;
    }
    float3 tint = clamp(center.xyz, float3(0.05f), float3(0.8f));
    return float4(center.xyz + indirect * tint * (2.0f / 16.0f), center.w);
}

inline __attribute__((always_inline)) float luma(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
}

inline __attribute__((always_inline)) float3 compressed(float3 light) {
    float3 c = max(light, float3(0.0f));
    return c / (1.0f + luma(c));
}

inline __attribute__((always_inline)) float kernel_(float way) {
    float x = abs(way);
    return select((((-0.5f) * x + 2.5f) * x - 4.0f) * x + 2.0f, (1.5f * x - 2.5f) * x * x + 1.0f, x < 1.0f);
}

inline __attribute__((always_inline)) float3 expanded(float3 c) {
    return c / max(1.0f - luma(c), 0.0001f);
}

inline __attribute__((always_inline)) float sun_depth(texture2d<float> sun_map, float2 uv) {
    int2 all_ = int2(int(sun_map.get_width()), int(sun_map.get_height()));
    return sun_map.read(uint2(clamp(int2(int2(floor(uv * float2(float2(all_))))), int2(0), all_ - 1))).x;
}

inline __attribute__((always_inline)) float compared(texture2d<float> sun_map, float2 uv, float depth) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float2 base = (floor(p) + 0.5f) / all_;
    float2 t = 1.0f / all_;
    return mix(mix(step(depth, sun_depth(sun_map, base)), step(depth, sun_depth(sun_map, base + float2(t.x, 0.0f))), f.x), mix(step(depth, sun_depth(sun_map, base + float2(0.0f, t.y))), step(depth, sun_depth(sun_map, base + t)), f.x), f.y);
}

inline __attribute__((always_inline)) float sun_compare(texture2d<float> sun_map, float2 uv, float depth) {
    return compared(sun_map, uv, depth);
}
)");

} // namespace bounce

namespace temporal {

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
struct View {
    mat4x4 from_clip;
    mat4x4 previous;
    vec4 eye;
    vec4 prev_eye;
    vec4 px;
    vec4 params;
    vec4 jitter;
    mat4x4 light;
    vec4 sun;
    vec4 sun_color;
    vec4 volume;
    vec4 ambient;
};
layout(std140) uniform U0 { View u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec4 seen(highp sampler2D picture, vec2 at_1, float flip) {
    vec4 _e14 = textureLod(picture, vec2(vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y))), 0.0);
    return _e14;
}

vec4 place(vec2 at_2, float d, View u) {
    return (u.from_clip * vec4(((at_2 * 2.0) - vec2(1.0)), ((d * u.px.w) + (1.0 - u.px.w)), 1.0));
}

float luma(vec3 c) {
    return dot(c, vec3(0.2126, 0.7152, 0.0722));
}

vec3 compressed(vec3 light) {
    vec3 c_1 = max(light, vec3(0.0));
    float _e4 = luma(c_1);
    return (c_1 / vec3((1.0 + _e4)));
}

float kernel(float way) {
    float x_2 = abs(way);
    return ((x_2 < 1.0) ? (((((1.5 * x_2) - 2.5) * x_2) * x_2) + 1.0) : ((((((-0.5 * x_2) + 2.5) * x_2) - 4.0) * x_2) + 2.0));
}

void main() {
    S1_Corner corner_var_1 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec3 lo = vec3(0.0);
    vec3 hi = vec3(0.0);
    vec3 m1_ = vec3(0.0);
    vec3 m2_ = vec3(0.0);
    float near_history = 65000.0;
    float far_history = 0.0;
    bool sky_neighbor = false;
    int y = -1;
    int x = 0;
    float weight = 0.0;
    vec3 old = vec3(0.0);
    vec3 sum = vec3(0.0);
    float accepted = 0.0;
    int y_1 = -1;
    int x_1 = 0;
    View u_1 = u0;
    vec2 s = (corner_var_1.at + u_1.jitter.xy);
    vec4 _e11 = seen(tex0, s, u_1.px.z);
    vec3 _e13 = compressed(_e11.xyz);
    vec4 _e18 = seen(tex1, s, u_1.px.z);
    float zd = _e18.x;
    vec4 _e20 = place(s, zd, u_1);
    vec3 p_1 = (_e20.xyz / vec3(_e20.w));
    float distance_ = ((zd < 0.99999) ? min(length((p_1 - u_1.eye.xyz)), 65000.0) : 0.0);
    lo = _e13;
    hi = _e13;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e113 = y;
            y = (_e113 + 1);
        }
        loop_init = false;
        int _e52 = y;
        if ((_e52 < 2)) {
        } else {
            break;
        }
        {
            x = -1;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e110 = x;
                    x = (_e110 + 1);
                }
                loop_init_1 = false;
                int _e57 = x;
                if ((_e57 < 2)) {
                } else {
                    break;
                }
                {
                    int _e59 = x;
                    int _e64 = y;
                    vec2 q = (s + vec2((float(_e59) * u_1.px.x), (float(_e64) * u_1.px.y)));
                    vec4 _e75 = seen(tex0, q, u_1.px.z);
                    vec3 _e77 = compressed(_e75.xyz);
                    vec3 _e78 = lo;
                    lo = min(_e78, _e77);
                    vec3 _e80 = hi;
                    hi = max(_e80, _e77);
                    vec3 _e82 = m1_;
                    m1_ = (_e82 + _e77);
                    vec3 _e84 = m2_;
                    m2_ = (_e84 + (_e77 * _e77));
                    vec4 _e91 = seen(tex1, q, u_1.px.z);
                    float z = _e91.x;
                    if ((z >= 0.99999)) {
                        sky_neighbor = true;
                    } else {
                        vec4 _e96 = place(q, z, u_1);
                        float expected = length(((_e96.xyz / vec3(_e96.w)) - u_1.prev_eye.xyz));
                        float _e105 = near_history;
                        near_history = min(_e105, expected);
                        float _e107 = far_history;
                        far_history = max(_e107, expected);
                    }
                }
            }
        }
    }
    vec3 previous_point = ((distance_ > 0.0) ? p_1 : ((p_1 - u_1.eye.xyz) + u_1.prev_eye.xyz));
    vec4 old_clip = (u_1.previous * vec4(previous_point, 1.0));
    vec2 old_uv = ((((old_clip.xy / vec2(max(old_clip.w, 1e-5))) * 0.5) + vec2(0.5)) - u_1.jitter.zw);
    old = _e13;
    if (((((u_1.params.x > 0.5) && (old_clip.w > 0.0)) && (min(old_uv.x, old_uv.y) > 0.0)) && (max(old_uv.x, old_uv.y) < 1.0))) {
        vec2 pixel = ((old_uv / u_1.px.xy) - vec2(0.5));
        vec2 base_1 = floor(pixel);
        vec2 fraction = fract(pixel);
        float expected_center = ((distance_ > 0.0) ? length((p_1 - u_1.prev_eye.xyz)) : 0.0);
        float tolerance = max(0.03, (expected_center * 0.003));
        bool _e190 = sky_neighbor;
        float _e194 = far_history;
        float _e195 = near_history;
        bool depth_edge = ((_e190 != (distance_ == 0.0)) || ((_e194 - _e195) > max(0.06, (distance_ * 0.01))));
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e291 = y_1;
                y_1 = (_e291 + 1);
            }
            loop_init_2 = false;
            int _e206 = y_1;
            if ((_e206 < 3)) {
            } else {
                break;
            }
            {
                x_1 = -1;
                bool loop_init_3 = true;
                while(true) {
                    if (!loop_init_3) {
                        int _e288 = x_1;
                        x_1 = (_e288 + 1);
                    }
                    loop_init_3 = false;
                    int _e211 = x_1;
                    if ((_e211 < 3)) {
                    } else {
                        break;
                    }
                    {
                        int _e213 = x_1;
                        int _e215 = y_1;
                        vec2 q_1 = (((base_1 + vec2(float(_e213), float(_e215))) + vec2(0.5)) * u_1.px.xy);
                        if (((min(q_1.x, q_1.y) <= 0.0) || (max(q_1.x, q_1.y) >= 1.0))) {
                            continue;
                        }
                        vec4 _e240 = seen(tex2, q_1, u_1.px.z);
                        int _e241 = x_1;
                        float _e245 = kernel((float(_e241) - fraction.x));
                        int _e246 = y_1;
                        float _e250 = kernel((float(_e246) - fraction.y));
                        float w = (_e245 * _e250);
                        bool same_receiver = ((distance_ == 0.0) ? (_e240.w == 0.0) : ((_e240.w > 0.0) && (abs((_e240.w - expected_center)) <= tolerance)));
                        float _e270 = near_history;
                        float _e275 = far_history;
                        bool compatible = (((_e240.w > 0.0) && (_e240.w >= (_e270 - tolerance))) && (_e240.w <= (_e275 + tolerance)));
                        if ((same_receiver || compatible)) {
                            vec3 _e280 = sum;
                            vec3 _e282 = compressed(_e240.xyz);
                            sum = (_e280 + (_e282 * w));
                            float _e285 = accepted;
                            accepted = (_e285 + w);
                        }
                    }
                }
            }
        }
        float _e293 = accepted;
        if ((_e293 > 0.05)) {
            vec3 _e296 = m1_;
            vec3 mean = (_e296 / vec3(9.0));
            vec3 _e300 = m2_;
            vec3 sigma = sqrt(max(((_e300 / vec3(9.0)) - (mean * mean)), vec3(0.0)));
            vec3 _e310 = lo;
            vec3 _e311 = lo;
            vec3 clip_lo = (depth_edge ? max(_e311, (mean - (sigma * 1.25))) : _e310);
            vec3 _e317 = hi;
            vec3 _e318 = hi;
            vec3 clip_hi = (depth_edge ? min(_e318, (mean + (sigma * 1.25))) : _e317);
            vec3 _e324 = sum;
            float _e325 = accepted;
            old = clamp((_e324 / vec3(_e325)), clip_lo, clip_hi);
            float motion_pixels = length(((old_uv - s) / u_1.px.xy));
            weight = (depth_edge ? mix(0.82, 0.55, clamp((motion_pixels * 0.25), 0.0, 1.0)) : 0.9);
        }
    }
    vec3 _e344 = old;
    float _e345 = weight;
    vec3 c_9_ = mix(_e13, _e344, _e345);
    float _e347 = luma(c_9_);
    _fs2p_location0 = vec4((c_9_ / vec3(max((1.0 - _e347), 0.0001))), distance_);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct View {
    float4x4 from_clip;
    float4x4 previous;
    float4 eye;
    float4 prev_eye;
    float4 px;
    float4 params;
    float4 jitter;
    float4x4 light;
    float4 sun;
    float4 sun_color;
    float4 volume;
    float4 ambient;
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

inline __attribute__((always_inline)) float4 seen(texture2d<float> picture, sampler picture_sampler, float2 at, float flip) {
    return picture.sample(picture_sampler, turned(at, flip), level(0.0f));
}

inline __attribute__((always_inline)) float4 place(float2 at, float d, View u) {
    return u.from_clip * float4(at * 2.0f - 1.0f, d * u.px.w + (1.0f - u.px.w), 1.0f);
}

inline __attribute__((always_inline)) float luma(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
}

inline __attribute__((always_inline)) float3 compressed(float3 light) {
    float3 c = max(light, float3(0.0f));
    return c / (1.0f + luma(c));
}

inline __attribute__((always_inline)) float kernel_(float way) {
    float x = abs(way);
    return select((((-0.5f) * x + 2.5f) * x - 4.0f) * x + 2.0f, (1.5f * x - 2.5f) * x * x + 1.0f, x < 1.0f);
}

inline __attribute__((always_inline)) float3 expanded(float3 c) {
    return c / max(1.0f - luma(c), 0.0001f);
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant View& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> depth [[texture(1)]], sampler depth_sampler [[sampler(1)]], texture2d<float> history [[texture(2)]], sampler history_sampler [[sampler(2)]]) {
    float2 s = corner_var.at + u.jitter.xy;
    float3 now = compressed(seen(picture, picture_sampler, s, u.px.z).xyz);
    float zd = seen(depth, depth_sampler, s, u.px.z).x;
    float4 hp = place(s, zd, u);
    float3 p = hp.xyz / hp.w;
    float distance_ = select(0.0f, min(length(p - u.eye.xyz), 65000.0f), zd < 0.99999f);
    float3 lo = now;
    float3 hi = now;
    float3 m1 = float3(0.0f);
    float3 m2 = float3(0.0f);
    float near_history = float(65000.0f);
    float far_history = float(0.0f);
    bool sky_neighbor = false;
    for (int y = (-1), y_end2 = 2; y < y_end2; y++) {
        for (int x = (-1), x_end3 = 2; x < x_end3; x++) {
            float2 q = s + float2(float(x) * u.px.x, float(y) * u.px.y);
            float3 v = compressed(seen(picture, picture_sampler, q, u.px.z).xyz);
            lo = min(lo, v);
            hi = max(hi, v);
            m1 = m1 + v;
            m2 = m2 + v * v;
            float z = seen(depth, depth_sampler, q, u.px.z).x;
            if (z >= 0.99999f) {
                sky_neighbor = true;
            } else {
                float4 hq = place(q, z, u);
                float expected = length(hq.xyz / hq.w - u.prev_eye.xyz);
                near_history = min(near_history, expected);
                far_history = max(far_history, expected);
            }
        }
    }
    float3 previous_point = select(p - u.eye.xyz + u.prev_eye.xyz, p, distance_ > 0.0f);
    float4 old_clip = u.previous * float4(previous_point, 1.0f);
    float2 old_uv = old_clip.xy / max(old_clip.w, 1e-5f) * 0.5f + 0.5f - u.jitter.zw;
    float weight = float(0.0f);
    float3 old = now;
    if ((((u.params.x > 0.5f) && (old_clip.w > 0.0f)) && (min(old_uv.x, old_uv.y) > 0.0f)) && (max(old_uv.x, old_uv.y) < 1.0f)) {
        float2 pixel = old_uv / u.px.xy - float2(0.5f);
        float2 base = floor(pixel);
        float2 fraction = fract(pixel);
        float3 sum = float3(0.0f);
        float accepted = float(0.0f);
        float expected_center = select(0.0f, length(p - u.prev_eye.xyz), distance_ > 0.0f);
        float tolerance = max(0.03f, expected_center * 0.003f);
        bool depth_edge = (sky_neighbor != (distance_ == 0.0f)) || (far_history - near_history > max(0.06f, distance_ * 0.01f));
        for (int y = (-1), y_end4 = 3; y < y_end4; y++) {
            for (int x = (-1), x_end5 = 3; x < x_end5; x++) {
                float2 q = (base + float2(float(x), float(y)) + float2(0.5f)) * u.px.xy;
                if ((min(q.x, q.y) <= 0.0f) || (max(q.x, q.y) >= 1.0f)) {
                    continue;
                }
                float4 prior = seen(history, history_sampler, q, u.px.z);
                float w = kernel_(float(x) - fraction.x) * kernel_(float(y) - fraction.y);
                bool same_receiver = select((prior.w > 0.0f) && (abs(prior.w - expected_center) <= tolerance), prior.w == 0.0f, distance_ == 0.0f);
                bool compatible = ((prior.w > 0.0f) && (prior.w >= near_history - tolerance)) && (prior.w <= far_history + tolerance);
                if (same_receiver || compatible) {
                    sum = sum + compressed(prior.xyz) * w;
                    accepted += w;
                }
            }
        }
        if (accepted > 0.05f) {
            float3 mean = m1 / 9.0f;
            float3 sigma = sqrt(max(m2 / 9.0f - mean * mean, float3(0.0f)));
            float3 clip_lo = select(lo, max(lo, mean - sigma * 1.25f), depth_edge);
            float3 clip_hi = select(hi, min(hi, mean + sigma * 1.25f), depth_edge);
            old = clamp(sum / accepted, clip_lo, clip_hi);
            float motion_pixels = length((old_uv - s) / u.px.xy);
            weight = select(0.9f, mix(0.82f, 0.55f, clamp(motion_pixels * 0.25f, 0.0f, 1.0f)), depth_edge);
        }
    }
    return float4(expanded(mix(now, old, weight)), distance_);
}

inline __attribute__((always_inline)) float sun_depth(texture2d<float> sun_map, float2 uv) {
    int2 all_ = int2(int(sun_map.get_width()), int(sun_map.get_height()));
    return sun_map.read(uint2(clamp(int2(int2(floor(uv * float2(float2(all_))))), int2(0), all_ - 1))).x;
}

inline __attribute__((always_inline)) float compared(texture2d<float> sun_map, float2 uv, float depth) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float2 base = (floor(p) + 0.5f) / all_;
    float2 t = 1.0f / all_;
    return mix(mix(step(depth, sun_depth(sun_map, base)), step(depth, sun_depth(sun_map, base + float2(t.x, 0.0f))), f.x), mix(step(depth, sun_depth(sun_map, base + float2(0.0f, t.y))), step(depth, sun_depth(sun_map, base + t)), f.x), f.y);
}

inline __attribute__((always_inline)) float sun_compare(texture2d<float> sun_map, float2 uv, float depth) {
    return compared(sun_map, uv, depth);
}
)");

} // namespace temporal

namespace scatter {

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
struct View {
    mat4x4 from_clip;
    mat4x4 previous;
    vec4 eye;
    vec4 prev_eye;
    vec4 px;
    vec4 params;
    vec4 jitter;
    mat4x4 light;
    vec4 sun;
    vec4 sun_color;
    vec4 volume;
    vec4 ambient;
};
layout(std140) uniform U0 { View u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex3;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec4 seen(highp sampler2D picture, vec2 at_1, float flip) {
    vec4 _e14 = textureLod(picture, vec2(vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y))), 0.0);
    return _e14;
}

vec4 place(vec2 at_2, float d, View u) {
    return (u.from_clip * vec4(((at_2 * 2.0) - vec2(1.0)), ((d * u.px.w) + (1.0 - u.px.w)), 1.0));
}

float sun_depth(highp sampler2D sun_map, vec2 uv_1) {
    ivec2 all_ = ivec2(uvec2(textureSize(sun_map, 0).xy));
    vec4 _e18 = texelFetch(sun_map, min(max(ivec2(ivec2(floor((uv_1 * vec2(vec2(all_)))))), ivec2(0)), (all_ - ivec2(1))), 0);
    return _e18.x;
}

float compared(highp sampler2D sun_map_1, vec2 uv_2, float depth) {
    vec2 all_1 = vec2(vec2(ivec2(uvec2(textureSize(sun_map_1, 0).xy))));
    vec2 p = ((uv_2 * all_1) - vec2(0.5));
    vec2 f = fract(p);
    vec2 base = ((floor(p) + vec2(0.5)) / all_1);
    vec2 t = (vec2(1.0) / all_1);
    float _e20 = sun_depth(sun_map_1, base);
    float _e26 = sun_depth(sun_map_1, (base + vec2(t.x, 0.0)));
    float _e34 = sun_depth(sun_map_1, (base + vec2(0.0, t.y)));
    float _e37 = sun_depth(sun_map_1, (base + t));
    return mix(mix(step(depth, _e20), step(depth, _e26), f.x), mix(step(depth, _e34), step(depth, _e37), f.x), f.y);
}

float sun_compare(highp sampler2D sun_map_2, vec2 uv_3, float depth_1) {
    float _e5 = compared(sun_map_2, uv_3, depth_1);
    return _e5;
}

void main() {
    S1_Corner corner_var_4 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    float lit = 0.0;
    int i_1 = 0;
    vec2 uv = vec2(0.0);
    View u_1 = u0;
    vec2 s = corner_var_4.at;
    vec4 _e8 = seen(tex0, s, u_1.px.z);
    vec4 _e13 = seen(tex1, s, u_1.px.z);
    float zd = _e13.x;
    vec4 _e17 = place(s, min(zd, 0.9999), u_1);
    vec3 p_1 = (_e17.xyz / vec3(_e17.w));
    vec3 ray = (p_1 - u_1.eye.xyz);
    float len = length(ray);
    vec3 dir = (ray / vec3(max(len, 0.0001)));
    float reach = ((zd < 0.99999) ? min(len, u_1.volume.x) : u_1.volume.x);
    float steps = u_1.volume.y;
    float step_len = (reach / steps);
    vec2 pixel = (s / u_1.px.xy);
    float noise = fract(((52.982918 * fract(dot(pixel, vec2(0.06711056, 0.00583715)))) + u_1.volume.z));
    float g = u_1.sun.w;
    float mu = dot(dir, u_1.sun.xyz);
    float phase = ((1.0 - (g * g)) / (12.566371 * pow(max(((1.0 + (g * g)) - ((2.0 * g) * mu)), 0.0001), 1.5)));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e161 = i_1;
            i_1 = (_e161 + 1);
        }
        loop_init = false;
        int _e82 = i_1;
        if ((_e82 < 32)) {
        } else {
            break;
        }
        {
            int _e84 = i_1;
            if ((float(_e84) >= steps)) {
                break;
            }
            int _e89 = i_1;
            vec3 x_3 = (u_1.eye.xyz + (dir * ((float(_e89) + noise) * step_len)));
            vec4 lp = (u_1.light * vec4(x_3, 1.0));
            vec3 q = (lp.xyz / vec3(lp.w));
            uv = ((q.xy * 0.5) + vec2(0.5));
            if ((u_1.px.z > 0.5)) {
                float _e116 = uv.y;
                uv.y = (1.0 - _e116);
            }
            float d_1 = ((u_1.px.w > 1.5) ? ((q.z * 0.5) + 0.5) : q.z);
            float _e130 = lit;
            vec2 _e133 = uv;
            float _e134 = sun_compare(tex3, _e133, d_1);
            float _e136 = uv.x;
            float _e140 = uv.x;
            float _e145 = uv.y;
            float _e150 = uv.y;
            lit = (_e130 + ((((((_e136 <= 0.0) || (_e140 >= 1.0)) || (_e145 <= 0.0)) || (_e150 >= 1.0)) || (d_1 >= 1.0)) ? 1.0 : _e134));
        }
    }
    float transmit = exp((-(u_1.ambient.w) * max((reach - u_1.volume.w), 0.0)));
    vec3 hazed = ((_e8.xyz * transmit) + (u_1.ambient.xyz * (1.0 - transmit)));
    float _e186 = lit;
    _fs2p_location0 = vec4((hazed + (u_1.sun_color.xyz * (((u_1.sun_color.w * phase) * _e186) * step_len))), _e8.w);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct View {
    float4x4 from_clip;
    float4x4 previous;
    float4 eye;
    float4 prev_eye;
    float4 px;
    float4 params;
    float4 jitter;
    float4x4 light;
    float4 sun;
    float4 sun_color;
    float4 volume;
    float4 ambient;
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

inline __attribute__((always_inline)) float4 seen(texture2d<float> picture, sampler picture_sampler, float2 at, float flip) {
    return picture.sample(picture_sampler, turned(at, flip), level(0.0f));
}

inline __attribute__((always_inline)) float4 place(float2 at, float d, View u) {
    return u.from_clip * float4(at * 2.0f - 1.0f, d * u.px.w + (1.0f - u.px.w), 1.0f);
}

inline __attribute__((always_inline)) float luma(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
}

inline __attribute__((always_inline)) float3 compressed(float3 light) {
    float3 c = max(light, float3(0.0f));
    return c / (1.0f + luma(c));
}

inline __attribute__((always_inline)) float kernel_(float way) {
    float x = abs(way);
    return select((((-0.5f) * x + 2.5f) * x - 4.0f) * x + 2.0f, (1.5f * x - 2.5f) * x * x + 1.0f, x < 1.0f);
}

inline __attribute__((always_inline)) float3 expanded(float3 c) {
    return c / max(1.0f - luma(c), 0.0001f);
}

inline __attribute__((always_inline)) float sun_depth(texture2d<float> sun_map, float2 uv) {
    int2 all_ = int2(int(sun_map.get_width()), int(sun_map.get_height()));
    return sun_map.read(uint2(clamp(int2(int2(floor(uv * float2(float2(all_))))), int2(0), all_ - 1))).x;
}

inline __attribute__((always_inline)) float compared(texture2d<float> sun_map, float2 uv, float depth) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float2 base = (floor(p) + 0.5f) / all_;
    float2 t = 1.0f / all_;
    return mix(mix(step(depth, sun_depth(sun_map, base)), step(depth, sun_depth(sun_map, base + float2(t.x, 0.0f))), f.x), mix(step(depth, sun_depth(sun_map, base + float2(0.0f, t.y))), step(depth, sun_depth(sun_map, base + t)), f.x), f.y);
}

inline __attribute__((always_inline)) float sun_compare(texture2d<float> sun_map, float2 uv, float depth) {
    return compared(sun_map, uv, depth);
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant View& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> depth [[texture(1)]], sampler depth_sampler [[sampler(1)]], texture2d<float> sun_map [[texture(3)]]) {
    float2 s = corner_var.at;
    float4 center = seen(picture, picture_sampler, s, u.px.z);
    float zd = seen(depth, depth_sampler, s, u.px.z).x;
    float4 hp = place(s, min(zd, 0.9999f), u);
    float3 p = hp.xyz / hp.w;
    float3 ray = p - u.eye.xyz;
    float len = length(ray);
    float3 dir = ray / max(len, 0.0001f);
    float reach = select(u.volume.x, min(len, u.volume.x), zd < 0.99999f);
    float steps = u.volume.y;
    float step_len = reach / steps;
    float2 pixel = s / u.px.xy;
    float noise = fract(52.982918f * fract(dot(pixel, float2(0.06711056f, 0.00583715f))) + u.volume.z);
    float g = u.sun.w;
    float mu = dot(dir, u.sun.xyz);
    float phase = (1.0f - g * g) / (12.566371f * powr(max(1.0f + g * g - 2.0f * g * mu, 0.0001f), 1.5f));
    float lit = float(0.0f);
    for (int i = 0, i_end6 = 32; i < i_end6; i++) {
        if (float(i) >= steps) {
            break;
        }
        float3 x = u.eye.xyz + dir * ((float(i) + noise) * step_len);
        float4 lp = u.light * float4(x, 1.0f);
        float3 q = lp.xyz / lp.w;
        float2 uv = q.xy * 0.5f + 0.5f;
        if (u.px.z > 0.5f) {
            uv.y = 1.0f - uv.y;
        }
        float d = select(q.z, q.z * 0.5f + 0.5f, u.px.w > 1.5f);
        lit += select(sun_compare(sun_map, uv, d), 1.0f, ((((uv.x <= 0.0f) || (uv.x >= 1.0f)) || (uv.y <= 0.0f)) || (uv.y >= 1.0f)) || (d >= 1.0f));
    }
    float transmit = exp((-u.ambient.w) * max(reach - u.volume.w, 0.0f));
    float3 hazed = center.xyz * transmit + u.ambient.xyz * (1.0f - transmit);
    return float4(hazed + u.sun_color.xyz * (u.sun_color.w * phase * lit * step_len), center.w);
}
)");

} // namespace scatter

namespace history_copy {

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
struct View {
    mat4x4 from_clip;
    mat4x4 previous;
    vec4 eye;
    vec4 prev_eye;
    vec4 px;
    vec4 params;
    vec4 jitter;
    mat4x4 light;
    vec4 sun;
    vec4 sun_color;
    vec4 volume;
    vec4 ambient;
};
layout(std140) uniform U0 { View u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec4 seen(highp sampler2D picture, vec2 at_1, float flip) {
    vec4 _e14 = textureLod(picture, vec2(vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y))), 0.0);
    return _e14;
}

void main() {
    S1_Corner corner_var_2 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    float _e7 = u0.px.z;
    vec4 _e8 = seen(tex0, corner_var_2.at, _e7);
    _fs2p_location0 = vec4(_e8.xyz, 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct View {
    float4x4 from_clip;
    float4x4 previous;
    float4 eye;
    float4 prev_eye;
    float4 px;
    float4 params;
    float4 jitter;
    float4x4 light;
    float4 sun;
    float4 sun_color;
    float4 volume;
    float4 ambient;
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

inline __attribute__((always_inline)) float4 seen(texture2d<float> picture, sampler picture_sampler, float2 at, float flip) {
    return picture.sample(picture_sampler, turned(at, flip), level(0.0f));
}

inline __attribute__((always_inline)) float4 place(float2 at, float d, View u) {
    return u.from_clip * float4(at * 2.0f - 1.0f, d * u.px.w + (1.0f - u.px.w), 1.0f);
}

inline __attribute__((always_inline)) float luma(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
}

inline __attribute__((always_inline)) float3 compressed(float3 light) {
    float3 c = max(light, float3(0.0f));
    return c / (1.0f + luma(c));
}

inline __attribute__((always_inline)) float kernel_(float way) {
    float x = abs(way);
    return select((((-0.5f) * x + 2.5f) * x - 4.0f) * x + 2.0f, (1.5f * x - 2.5f) * x * x + 1.0f, x < 1.0f);
}

inline __attribute__((always_inline)) float3 expanded(float3 c) {
    return c / max(1.0f - luma(c), 0.0001f);
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant View& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    return float4(seen(picture, picture_sampler, corner_var.at, u.px.z).xyz, 1.0f);
}

inline __attribute__((always_inline)) float sun_depth(texture2d<float> sun_map, float2 uv) {
    int2 all_ = int2(int(sun_map.get_width()), int(sun_map.get_height()));
    return sun_map.read(uint2(clamp(int2(int2(floor(uv * float2(float2(all_))))), int2(0), all_ - 1))).x;
}

inline __attribute__((always_inline)) float compared(texture2d<float> sun_map, float2 uv, float depth) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float2 base = (floor(p) + 0.5f) / all_;
    float2 t = 1.0f / all_;
    return mix(mix(step(depth, sun_depth(sun_map, base)), step(depth, sun_depth(sun_map, base + float2(t.x, 0.0f))), f.x), mix(step(depth, sun_depth(sun_map, base + float2(0.0f, t.y))), step(depth, sun_depth(sun_map, base + t)), f.x), f.y);
}

inline __attribute__((always_inline)) float sun_compare(texture2d<float> sun_map, float2 uv, float depth) {
    return compared(sun_map, uv, depth);
}
)");

} // namespace history_copy

namespace picture_copy {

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
struct View {
    mat4x4 from_clip;
    mat4x4 previous;
    vec4 eye;
    vec4 prev_eye;
    vec4 px;
    vec4 params;
    vec4 jitter;
    mat4x4 light;
    vec4 sun;
    vec4 sun_color;
    vec4 volume;
    vec4 ambient;
};
layout(std140) uniform U0 { View u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec4 seen(highp sampler2D picture, vec2 at_1, float flip) {
    vec4 _e14 = textureLod(picture, vec2(vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y))), 0.0);
    return _e14;
}

void main() {
    S1_Corner corner_var_3 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    float _e7 = u0.px.z;
    vec4 _e8 = seen(tex0, corner_var_3.at, _e7);
    _fs2p_location0 = _e8;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct View {
    float4x4 from_clip;
    float4x4 previous;
    float4 eye;
    float4 prev_eye;
    float4 px;
    float4 params;
    float4 jitter;
    float4x4 light;
    float4 sun;
    float4 sun_color;
    float4 volume;
    float4 ambient;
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

inline __attribute__((always_inline)) float4 seen(texture2d<float> picture, sampler picture_sampler, float2 at, float flip) {
    return picture.sample(picture_sampler, turned(at, flip), level(0.0f));
}

inline __attribute__((always_inline)) float4 place(float2 at, float d, View u) {
    return u.from_clip * float4(at * 2.0f - 1.0f, d * u.px.w + (1.0f - u.px.w), 1.0f);
}

inline __attribute__((always_inline)) float luma(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
}

inline __attribute__((always_inline)) float3 compressed(float3 light) {
    float3 c = max(light, float3(0.0f));
    return c / (1.0f + luma(c));
}

inline __attribute__((always_inline)) float kernel_(float way) {
    float x = abs(way);
    return select((((-0.5f) * x + 2.5f) * x - 4.0f) * x + 2.0f, (1.5f * x - 2.5f) * x * x + 1.0f, x < 1.0f);
}

inline __attribute__((always_inline)) float3 expanded(float3 c) {
    return c / max(1.0f - luma(c), 0.0001f);
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant View& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    return seen(picture, picture_sampler, corner_var.at, u.px.z);
}

inline __attribute__((always_inline)) float sun_depth(texture2d<float> sun_map, float2 uv) {
    int2 all_ = int2(int(sun_map.get_width()), int(sun_map.get_height()));
    return sun_map.read(uint2(clamp(int2(int2(floor(uv * float2(float2(all_))))), int2(0), all_ - 1))).x;
}

inline __attribute__((always_inline)) float compared(texture2d<float> sun_map, float2 uv, float depth) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float2 base = (floor(p) + 0.5f) / all_;
    float2 t = 1.0f / all_;
    return mix(mix(step(depth, sun_depth(sun_map, base)), step(depth, sun_depth(sun_map, base + float2(t.x, 0.0f))), f.x), mix(step(depth, sun_depth(sun_map, base + float2(0.0f, t.y))), step(depth, sun_depth(sun_map, base + t)), f.x), f.y);
}

inline __attribute__((always_inline)) float sun_compare(texture2d<float> sun_map, float2 uv, float depth) {
    return compared(sun_map, uv, depth);
}
)");

} // namespace picture_copy

} // namespace nemi::render::prisma_light
