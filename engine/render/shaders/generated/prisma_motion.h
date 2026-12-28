// Made by tools/fledge/shaders.py from prisma_motion.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::prisma_motion {

namespace motion_vectors {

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
struct Motion {
    vec4 px;
    vec4 p0_;
    vec4 sun;
    vec4 inv0_;
    vec4 inv1_;
    vec4 inv2_;
    vec4 inv3_;
    vec4 prev0_;
    vec4 prev1_;
    vec4 prev2_;
    vec4 prev3_;
};
layout(std140) uniform U0 { Motion u0; };

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

void main() {
    S1_Corner corner_var = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec2 velocity = vec2(0.0);
    vec4 world = vec4(0.0);
    Motion u = u0;
    vec2 s = corner_var.at;
    vec2 _e6 = turned(s, u.px.z);
    vec4 _e10 = textureLod(tex1, vec2(_e6), 0.0);
    float depth = _e10.x;
    if ((depth < 0.999999)) {
        vec4 clip = vec4(((s * 2.0) - vec2(1.0)), ((u.p0_.x > 0.5) ? depth : ((depth * 2.0) - 1.0)), 1.0);
        world = ((((u.inv0_ * clip.x) + (u.inv1_ * clip.y)) + (u.inv2_ * clip.z)) + (u.inv3_ * clip.w));
        vec4 _e49 = world;
        float _e51 = world.w;
        float _e56 = world.w;
        world = (_e49 / vec4((max(abs(_e51), 1e-6) * ((_e56 < 0.0) ? -1.0 : 1.0))));
        float _e67 = world.x;
        float _e71 = world.y;
        float _e76 = world.z;
        float _e81 = world.w;
        vec4 previous = ((((u.prev0_ * _e67) + (u.prev1_ * _e71)) + (u.prev2_ * _e76)) + (u.prev3_ * _e81));
        if ((previous.w > 1e-5)) {
            vec2 prev_uv = (((previous.xy / vec2(previous.w)) * 0.5) + vec2(0.5));
            velocity = clamp((s - prev_uv), vec2(-1.0), vec2(1.0));
        }
    }
    if ((u.p0_.y > 0.5)) {
        vec4 object_motion = textureLod(tex2, vec2(_e6), 0.0);
        if ((object_motion.z > 0.5)) {
            velocity = object_motion.xy;
        }
    }
    vec2 _e114 = velocity;
    _fs2p_location0 = vec4(_e114, 0.0, 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct Motion {
    float4 px;
    float4 p0;
    float4 sun;
    float4 inv0;
    float4 inv1;
    float4 inv2;
    float4 inv3;
    float4 prev0;
    float4 prev1;
    float4 prev2;
    float4 prev3;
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

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant Motion& u [[buffer(1)]], texture2d<float> depths [[texture(1)]], sampler depths_sampler [[sampler(1)]], texture2d<float> objects [[texture(2)]], sampler objects_sampler [[sampler(2)]]) {
    float2 s = corner_var.at;
    float2 uv = turned(s, u.px.z);
    float depth = depths.sample(depths_sampler, uv, level(0.0f)).x;
    float2 velocity = float2(0.0f);
    if (depth < 0.999999f) {
        float4 clip = float4(s * 2.0f - float2(1.0f), select(depth * 2.0f - 1.0f, depth, u.p0.x > 0.5f), 1.0f);
        float4 world = u.inv0 * clip.x + u.inv1 * clip.y + u.inv2 * clip.z + u.inv3 * clip.w;
        world = world / (max(abs(world.w), 1e-6f) * select(1.0f, -1.0f, world.w < 0.0f));
        float4 previous = u.prev0 * world.x + u.prev1 * world.y + u.prev2 * world.z + u.prev3 * world.w;
        if (previous.w > 1e-5f) {
            float2 prev_uv = previous.xy / previous.w * 0.5f + 0.5f;
            velocity = clamp(s - prev_uv, float2(-1.0f), float2(1.0f));
        }
    }
    if (u.p0.y > 0.5f) {
        float4 object_motion = objects.sample(objects_sampler, uv, level(0.0f));
        if (object_motion.z > 0.5f) {
            velocity = object_motion.xy;
        }
    }
    return float4(velocity, 0.0f, 1.0f);
}

inline __attribute__((always_inline)) float metric(float d, float4 info) {
    if (info.w < 0.5f) {
        return d;
    }
    float near_plane = info.x;
    float far_plane = info.y;
    if (info.z > 0.5f) {
        return mix(near_plane, far_plane, d);
    }
    float denominator = max(far_plane - d * (far_plane - near_plane), 0.0001f);
    return near_plane * far_plane / denominator;
}

inline __attribute__((always_inline)) float luma(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
}

inline __attribute__((always_inline)) float3 compressed(float3 light) {
    float3 c = max(light, float3(0.0f));
    return c / (1.0f + luma(c));
}

inline __attribute__((always_inline)) float3 expanded(float3 c) {
    return c / max(1.0f - luma(c), 0.0001f);
}
)");

} // namespace motion_vectors

namespace motion_blur {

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
struct Shutter {
    vec4 px;
    vec4 p0_;
    vec4 sun;
    vec4 depth_info;
    vec4 tap_info;
};
layout(std140) uniform U0 { Shutter u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

uniform highp sampler2D tex3;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

float metric(float d, vec4 info) {
    if ((info.w < 0.5)) {
        return d;
    }
    float near_plane = info.x;
    float far_plane = info.y;
    if ((info.z > 0.5)) {
        return mix(near_plane, far_plane, d);
    }
    float denominator = max((far_plane - (d * (far_plane - near_plane))), 0.0001);
    return ((near_plane * far_plane) / denominator);
}

void main() {
    S1_Corner corner_var_1 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec2 velocity_1 = vec2(0.0);
    int i = 0;
    vec3 accum = vec3(0.0);
    float weight = 0.0;
    int i_1 = 0;
    float keep = 0.0;
    Shutter u = u0;
    vec2 s = corner_var_1.at;
    vec2 _e6 = turned(s, u.px.z);
    vec4 center_color = textureLod(tex0, vec2(_e6), 0.0);
    vec4 _e14 = textureLod(tex2, vec2(_e6), 0.0);
    float _e17 = metric(_e14.x, u.depth_info);
    vec4 _e21 = textureLod(tex3, vec2(_e6), 0.0);
    float center_reactive = ((u.tap_info.x > 0.001) ? clamp(_e21.x, 0.0, 1.0) : 0.0);
    float threshold = ((u.depth_info.w > 0.5) ? max(u.sun.w, 0.01) : max(u.sun.x, 0.0005));
    vec4 _e48 = textureLod(tex1, vec2(_e6), 0.0);
    velocity_1 = _e48.xy;
    if ((u.sun.z > 0.001)) {
        vec2 delta = (u.px.xy * u.sun.z);
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e124 = i;
                i = (_e124 + 1);
            }
            loop_init = false;
            int _e63 = i;
            if ((_e63 < 4)) {
            } else {
                break;
            }
            {
                int _e72 = i;
                int _e80 = i;
                int _e87 = i;
                vec2 axis = ((_e87 == 0) ? vec2(delta.x, 0.0) : ((_e80 == 1) ? vec2(-(delta.x), 0.0) : ((_e72 == 2) ? vec2(0.0, delta.y) : vec2(0.0, -(delta.y)))));
                vec2 _e99 = turned(clamp((s + axis), vec2(0.0), vec2(1.0)), u.px.z);
                vec4 _e103 = textureLod(tex2, vec2(_e99), 0.0);
                float _e106 = metric(_e103.x, u.depth_info);
                float depth_difference = abs((_e106 - _e17));
                vec4 _e112 = textureLod(tex1, vec2(_e99), 0.0);
                vec2 candidate = _e112.xy;
                vec2 _e118 = velocity_1;
                vec2 _e119 = velocity_1;
                if (((depth_difference < (threshold * 0.25)) && (dot(candidate, candidate) > dot(_e118, _e119)))) {
                    velocity_1 = candidate;
                }
            }
        }
    }
    vec2 _e126 = velocity_1;
    velocity_1 = (_e126 * u.p0_.x);
    vec2 _e130 = velocity_1;
    vec2 pixels = (_e130 / max(u.px.xy, vec2(1e-6)));
    float distance_px = length(pixels);
    float scale = min(1.0, (u.p0_.y / max(distance_px, 0.0001)));
    vec2 _e145 = velocity_1;
    velocity_1 = (_e145 * scale);
    int n = int(clamp(floor((u.p0_.z + 0.5)), 2.0, 16.0));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e242 = i_1;
            i_1 = (_e242 + 1);
        }
        loop_init_1 = false;
        int _e164 = i_1;
        if ((_e164 < 16)) {
        } else {
            break;
        }
        {
            int _e166 = i_1;
            if ((_e166 >= n)) {
                break;
            }
            int _e168 = i_1;
            float t = ((float(_e168) / float((n - 1))) - 0.5);
            vec2 _e176 = velocity_1;
            vec2 q = clamp((s + (_e176 * t)), vec2(0.0), vec2(1.0));
            vec2 _e186 = turned(q, u.px.z);
            vec4 _e190 = textureLod(tex2, vec2(_e186), 0.0);
            float sample_depth = _e190.x;
            float _e193 = metric(sample_depth, u.depth_info);
            float depth_delta = abs((_e193 - _e17));
            keep = (1.0 - smoothstep((threshold * 0.125), threshold, depth_delta));
            if ((u.tap_info.x > 0.001)) {
                vec4 _e209 = textureLod(tex3, vec2(_e186), 0.0);
                float tap_reactive = clamp(_e209.x, 0.0, 1.0);
                float mismatch = abs((tap_reactive - center_reactive));
                float _e216 = keep;
                keep = (_e216 * (1.0 - (clamp(u.tap_info.x, 0.0, 1.0) * smoothstep(0.1, 0.8, mismatch))));
            }
            vec3 _e229 = accum;
            vec4 _e233 = textureLod(tex0, vec2(_e186), 0.0);
            float _e235 = keep;
            accum = (_e229 + (_e233.xyz * _e235));
            float _e238 = weight;
            float _e239 = keep;
            weight = (_e238 + _e239);
        }
    }
    vec3 sharp = center_color.xyz;
    vec3 _e245 = accum;
    float _e246 = weight;
    float _e249 = weight;
    vec3 blurred = ((_e249 > 0.0001) ? (_e245 / vec3(_e246)) : sharp);
    vec4 _e256 = textureLod(tex3, vec2(_e6), 0.0);
    float reactive = clamp(_e256.x, 0.0, 1.0);
    float strength = (u.p0_.w * (1.0 - (reactive * clamp(u.sun.y, 0.0, 1.0))));
    _fs2p_location0 = vec4(mix(sharp, blurred, strength), center_color.w);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct Shutter {
    float4 px;
    float4 p0;
    float4 sun;
    float4 depth_info;
    float4 tap_info;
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

inline __attribute__((always_inline)) float metric(float d, float4 info) {
    if (info.w < 0.5f) {
        return d;
    }
    float near_plane = info.x;
    float far_plane = info.y;
    if (info.z > 0.5f) {
        return mix(near_plane, far_plane, d);
    }
    float denominator = max(far_plane - d * (far_plane - near_plane), 0.0001f);
    return near_plane * far_plane / denominator;
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant Shutter& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> motion [[texture(1)]], sampler motion_sampler [[sampler(1)]], texture2d<float> depths [[texture(2)]], sampler depths_sampler [[sampler(2)]], texture2d<float> cover [[texture(3)]], sampler cover_sampler [[sampler(3)]]) {
    float2 s = corner_var.at;
    float2 uv = turned(s, u.px.z);
    float4 center_color = picture.sample(picture_sampler, uv, level(0.0f));
    float center_depth = metric(depths.sample(depths_sampler, uv, level(0.0f)).x, u.depth_info);
    float center_reactive = select(0.0f, clamp(cover.sample(cover_sampler, uv, level(0.0f)).x, 0.0f, 1.0f), u.tap_info.x > 0.001f);
    float depth_limit = select(max(u.sun.x, 0.0005f), max(u.sun.w, 0.01f), u.depth_info.w > 0.5f);
    float2 velocity = motion.sample(motion_sampler, uv, level(0.0f)).xy;
    if (u.sun.z > 0.001f) {
        float2 delta = u.px.xy * u.sun.z;
        for (int i = 0, i_end1 = 4; i < i_end1; i++) {
            float2 axis = select(select(select(float2(0.0f, -delta.y), float2(0.0f, delta.y), i == 2), float2(-delta.x, 0.0f), i == 1), float2(delta.x, 0.0f), i == 0);
            float2 neighbor = turned(clamp(s + axis, float2(0.0f), float2(1.0f)), u.px.z);
            float depth_difference = abs(metric(depths.sample(depths_sampler, neighbor, level(0.0f)).x, u.depth_info) - center_depth);
            float2 candidate = motion.sample(motion_sampler, neighbor, level(0.0f)).xy;
            if ((depth_difference < depth_limit * 0.25f) && (dot(candidate, candidate) > dot(velocity, velocity))) {
                velocity = candidate;
            }
        }
    }
    velocity = velocity * u.p0.x;
    float2 pixels = velocity / max(u.px.xy, float2(1e-6f));
    float distance_px = length(pixels);
    float scale = min(1.0f, u.p0.y / max(distance_px, 0.0001f));
    velocity = velocity * scale;
    int n = int(clamp(floor(u.p0.z + 0.5f), 2.0f, 16.0f));
    float3 accum = float3(0.0f);
    float weight = float(0.0f);
    for (int i = 0, i_end2 = 16; i < i_end2; i++) {
        if (i >= n) {
            break;
        }
        float t = float(i) / float(n - 1) - 0.5f;
        float2 q = clamp(s + velocity * t, float2(0.0f), float2(1.0f));
        float2 sample_uv = turned(q, u.px.z);
        float sample_depth = depths.sample(depths_sampler, sample_uv, level(0.0f)).x;
        float depth_delta = abs(metric(sample_depth, u.depth_info) - center_depth);
        float threshold = depth_limit;
        float keep = 1.0f - smoothstep(threshold * 0.125f, threshold, depth_delta);
        if (u.tap_info.x > 0.001f) {
            float tap_reactive = clamp(cover.sample(cover_sampler, sample_uv, level(0.0f)).x, 0.0f, 1.0f);
            float mismatch = abs(tap_reactive - center_reactive);
            keep *= 1.0f - clamp(u.tap_info.x, 0.0f, 1.0f) * smoothstep(0.1f, 0.8f, mismatch);
        }
        accum = accum + picture.sample(picture_sampler, sample_uv, level(0.0f)).xyz * keep;
        weight += keep;
    }
    float3 sharp = center_color.xyz;
    float3 blurred = select(sharp, accum / weight, weight > 0.0001f);
    float reactive = clamp(cover.sample(cover_sampler, uv, level(0.0f)).x, 0.0f, 1.0f);
    float strength = u.p0.w * (1.0f - reactive * clamp(u.sun.y, 0.0f, 1.0f));
    return float4(mix(sharp, blurred, strength), center_color.w);
}

inline __attribute__((always_inline)) float luma(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
}

inline __attribute__((always_inline)) float3 compressed(float3 light) {
    float3 c = max(light, float3(0.0f));
    return c / (1.0f + luma(c));
}

inline __attribute__((always_inline)) float3 expanded(float3 c) {
    return c / max(1.0f - luma(c), 0.0001f);
}
)");

} // namespace motion_blur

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
struct Temporal {
    vec4 px;
    vec4 p0_;
    vec4 sun;
    vec4 inv0_;
    vec4 inv1_;
    vec4 inv2_;
    vec4 inv3_;
    vec4 prev0_;
    vec4 prev1_;
    vec4 prev2_;
    vec4 prev3_;
    vec4 jitter;
    vec4 input_px;
};
layout(std140) uniform U0 { Temporal u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

uniform highp sampler2D tex3;

uniform highp sampler2D tex4;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 turned(vec2 at_1, float flip) {
    return vec2(at_1.x, ((flip > 0.5) ? (1.0 - at_1.y) : at_1.y));
}

float luma(vec3 c) {
    return dot(c, vec3(0.2126, 0.7152, 0.0722));
}

vec3 compressed(vec3 light) {
    vec3 c_1 = max(light, vec3(0.0));
    float _e4 = luma(c_1);
    return (c_1 / vec3((1.0 + _e4)));
}

void main() {
    S1_Corner corner_var_2 = S1_Corner(gl_FragCoord, _vs2fs_location0);
    vec3 current = vec3(0.0);
    vec3 lo = vec3(0.0);
    vec3 hi = vec3(0.0);
    vec3 neighborhood_sum = vec3(0.0);
    float mean_luma = 0.0;
    float mean_luma_sq = 0.0;
    float near_depth = 0.0;
    float far_depth = 0.0;
    int y = -1;
    int x = 0;
    vec3 resolved = vec3(0.0);
    vec4 world_1 = vec4(0.0);
    vec3 old_sum = vec3(0.0);
    float weight_sum = 0.0;
    int y_1 = 0;
    int x_1 = 0;
    float keep_1 = 0.0;
    float history_weight = 0.0;
    Temporal u = u0;
    vec2 s = corner_var_2.at;
    vec2 sample_s = clamp((s + u.jitter.xy), (u.px.xy * 0.5), (vec2(1.0) - (u.px.xy * 0.5)));
    vec2 _e21 = turned(sample_s, u.px.z);
    bool jittered_frame = ((((abs(u.jitter.x) + abs(u.jitter.y)) + abs(u.jitter.z)) + abs(u.jitter.w)) > 0.0);
    vec4 _e42 = textureLod(tex0, vec2(_e21), 0.0);
    vec3 _e44 = compressed(_e42.xyz);
    current = _e44;
    vec4 _e49 = textureLod(tex3, vec2(_e21), 0.0);
    float depth = _e49.x;
    vec3 _e51 = current;
    lo = _e51;
    vec3 _e53 = current;
    hi = _e53;
    near_depth = depth;
    far_depth = depth;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e136 = y;
            y = (_e136 + 1);
        }
        loop_init = false;
        int _e67 = y;
        if ((_e67 < 2)) {
        } else {
            break;
        }
        {
            x = -1;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e133 = x;
                    x = (_e133 + 1);
                }
                loop_init_1 = false;
                int _e72 = x;
                if ((_e72 < 2)) {
                } else {
                    break;
                }
                {
                    int _e74 = x;
                    int _e79 = y;
                    vec2 _e100 = turned(clamp((sample_s + vec2((float(_e74) * u.input_px.x), (float(_e79) * u.input_px.y))), (u.input_px.xy * 0.5), (vec2(1.0) - (u.input_px.xy * 0.5))), u.px.z);
                    vec4 _e104 = textureLod(tex0, vec2(_e100), 0.0);
                    vec3 _e106 = compressed(_e104.xyz);
                    vec3 _e107 = lo;
                    lo = min(_e107, _e106);
                    vec3 _e109 = hi;
                    hi = max(_e109, _e106);
                    vec3 _e111 = neighborhood_sum;
                    neighborhood_sum = (_e111 + _e106);
                    float luma_var = dot(_e106, vec3(0.2126, 0.7152, 0.0722));
                    float _e118 = mean_luma;
                    mean_luma = (_e118 + luma_var);
                    float _e120 = mean_luma_sq;
                    mean_luma_sq = (_e120 + (luma_var * luma_var));
                    vec4 _e126 = textureLod(tex3, vec2(_e100), 0.0);
                    float d_1 = _e126.x;
                    float _e128 = near_depth;
                    near_depth = min(_e128, d_1);
                    float _e130 = far_depth;
                    far_depth = max(_e130, d_1);
                }
            }
        }
    }
    float _e138 = mean_luma;
    mean_luma = (_e138 * 0.11111111);
    float _e141 = mean_luma_sq;
    mean_luma_sq = (_e141 * 0.11111111);
    float _e144 = mean_luma_sq;
    float _e145 = mean_luma;
    float _e146 = mean_luma;
    float local_sigma = sqrt(max((_e144 - (_e145 * _e146)), 0.0));
    vec3 _e152 = neighborhood_sum;
    vec3 neighborhood_mean = (_e152 * 0.11111111);
    vec3 _e155 = current;
    vec3 _e156 = current;
    vec3 _e162 = lo;
    vec3 _e163 = hi;
    current = clamp((_e155 + ((_e156 - neighborhood_mean) * u.input_px.z)), _e162, _e163);
    vec3 _e165 = current;
    resolved = _e165;
    if (((u.p0_.y > 0.5) && (depth < 0.99999))) {
        vec4 _e177 = textureLod(tex2, vec2(_e21), 0.0);
        vec2 velocity_2 = _e177.xy;
        vec2 previous_uv = ((sample_s - velocity_2) - u.jitter.zw);
        if (((((previous_uv.x > (u.px.x * 0.5)) && (previous_uv.y > (u.px.y * 0.5))) && (previous_uv.x < (1.0 - (u.px.x * 0.5)))) && (previous_uv.y < (1.0 - (u.px.y * 0.5))))) {
            vec4 clip = vec4(((sample_s * 2.0) - vec2(1.0)), ((u.p0_.x > 0.5) ? depth : ((depth * 2.0) - 1.0)), 1.0);
            world_1 = ((((u.inv0_ * clip.x) + (u.inv1_ * clip.y)) + (u.inv2_ * clip.z)) + (u.inv3_ * clip.w));
            vec4 _e246 = world_1;
            float _e248 = world_1.w;
            float _e255 = world_1.w;
            world_1 = ((_e246 / vec4(max(abs(_e248), 1e-6))) * ((_e255 < 0.0) ? -1.0 : 1.0));
            float _e264 = world_1.x;
            float _e268 = world_1.y;
            float _e273 = world_1.z;
            float _e278 = world_1.w;
            vec4 prev = ((((u.prev0_ * _e264) + (u.prev1_ * _e268)) + (u.prev2_ * _e273)) + (u.prev3_ * _e278));
            if ((prev.w > 1e-5)) {
                float expected = ((u.p0_.x > 0.5) ? (prev.z / prev.w) : (((prev.z / prev.w) * 0.5) + 0.5));
                vec2 pixel = ((previous_uv / u.px.xy) - vec2(0.5));
                vec2 base = floor(pixel);
                vec2 fraction = fract(pixel);
                bool loop_init_2 = true;
                while(true) {
                    if (!loop_init_2) {
                        int _e434 = y_1;
                        y_1 = (_e434 + 1);
                    }
                    loop_init_2 = false;
                    int _e315 = y_1;
                    if ((_e315 < 2)) {
                    } else {
                        break;
                    }
                    {
                        x_1 = 0;
                        bool loop_init_3 = true;
                        while(true) {
                            if (!loop_init_3) {
                                int _e431 = x_1;
                                x_1 = (_e431 + 1);
                            }
                            loop_init_3 = false;
                            int _e320 = x_1;
                            if ((_e320 < 2)) {
                            } else {
                                break;
                            }
                            {
                                int _e322 = x_1;
                                int _e324 = y_1;
                                vec2 q = (((base + vec2(float(_e322), float(_e324))) + vec2(0.5)) * u.px.xy);
                                if (((min(q.x, q.y) < 0.0) || (max(q.x, q.y) > 1.0))) {
                                    continue;
                                }
                                vec2 _e349 = turned(q, u.px.z);
                                vec4 previous = textureLod(tex1, vec2(_e349), 0.0);
                                float err = abs((previous.w - expected));
                                keep_1 = (1.0 - smoothstep((u.sun.x * 0.5), u.sun.x, err));
                                float _e371 = near_depth;
                                float _e380 = far_depth;
                                if ((((jittered_frame && (u.input_px.w < 0.5)) && (previous.w >= (_e371 - (u.sun.x * 0.5)))) && (previous.w <= (_e380 + (u.sun.x * 0.5))))) {
                                    keep_1 = 1.0;
                                }
                                if (((u.input_px.w > 0.5) && (((previous.w >= 0.99999) || (expected < 0.0)) || (expected >= 0.99999)))) {
                                    keep_1 = 0.0;
                                }
                                int _e408 = x_1;
                                float wx = ((_e408 == 0) ? (1.0 - fraction.x) : fraction.x);
                                int _e416 = y_1;
                                float wy = ((_e416 == 0) ? (1.0 - fraction.y) : fraction.y);
                                float _e420 = keep_1;
                                float w = ((_e420 * wx) * wy);
                                vec3 _e423 = old_sum;
                                vec3 _e425 = compressed(previous.xyz);
                                old_sum = (_e423 + (_e425 * w));
                                float _e428 = weight_sum;
                                weight_sum = (_e428 + w);
                            }
                        }
                    }
                }
                float _e436 = weight_sum;
                if ((_e436 > 0.01)) {
                    vec3 _e439 = old_sum;
                    float _e440 = weight_sum;
                    vec3 _e443 = lo;
                    vec3 _e444 = hi;
                    vec3 old = clamp((_e439 / vec3(_e440)), _e443, _e444);
                    vec3 _e446 = current;
                    float current_luma = dot(_e446, vec3(0.2126, 0.7152, 0.0722));
                    float old_luma = dot(old, vec3(0.2126, 0.7152, 0.0722));
                    float relative_delta = (abs((old_luma - current_luma)) / max(local_sigma, 0.015));
                    float color_confidence = (1.0 - (u.sun.w * (jittered_frame ? smoothstep(2.0, 5.0, relative_delta) : smoothstep(0.75, 3.0, relative_delta))));
                    vec2 physical_velocity = (velocity_2 - (u.jitter.xy - u.jitter.zw));
                    float motion_pixels = length((physical_velocity / max(u.px.xy, vec2(1e-6))));
                    float _e487 = far_depth;
                    float _e488 = near_depth;
                    float depth_edge = (_e487 - _e488);
                    float edge_confidence = (1.0 - (((u.sun.w * 0.8) * smoothstep((u.sun.x * 0.5), (u.sun.x * 4.0), depth_edge)) * (jittered_frame ? clamp((motion_pixels - 0.25), 0.0, 1.0) : 1.0)));
                    vec4 _e517 = textureLod(tex4, vec2(_e21), 0.0);
                    float reactive = ((u.sun.z > 0.5) ? clamp(_e517.x, 0.0, 1.0) : 0.0);
                    history_weight = (u.p0_.z / (1.0 + (u.sun.y * motion_pixels)));
                    float _e537 = history_weight;
                    history_weight = (_e537 * (1.0 - (reactive * u.p0_.w)));
                    float _e544 = history_weight;
                    float _e545 = weight_sum;
                    history_weight = (_e544 * ((clamp(_e545, 0.0, 1.0) * color_confidence) * edge_confidence));
                    vec3 _e552 = current;
                    float _e553 = history_weight;
                    resolved = mix(_e552, old, clamp(_e553, 0.0, 0.98));
                }
            }
        }
    }
    vec3 c_8_ = resolved;
    float _e559 = luma(c_8_);
    _fs2p_location0 = vec4((c_8_ / vec3(max((1.0 - _e559), 0.0001))), depth);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S1_Corner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct Temporal {
    float4 px;
    float4 p0;
    float4 sun;
    float4 inv0;
    float4 inv1;
    float4 inv2;
    float4 inv3;
    float4 prev0;
    float4 prev1;
    float4 prev2;
    float4 prev3;
    float4 jitter;
    float4 input_px;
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

inline __attribute__((always_inline)) float metric(float d, float4 info) {
    if (info.w < 0.5f) {
        return d;
    }
    float near_plane = info.x;
    float far_plane = info.y;
    if (info.z > 0.5f) {
        return mix(near_plane, far_plane, d);
    }
    float denominator = max(far_plane - d * (far_plane - near_plane), 0.0001f);
    return near_plane * far_plane / denominator;
}

inline __attribute__((always_inline)) float luma(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
}

inline __attribute__((always_inline)) float3 compressed(float3 light) {
    float3 c = max(light, float3(0.0f));
    return c / (1.0f + luma(c));
}

inline __attribute__((always_inline)) float3 expanded(float3 c) {
    return c / max(1.0f - luma(c), 0.0001f);
}

fragment float4 fs_main(S1_Corner corner_var [[stage_in]], constant Temporal& u [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> before [[texture(1)]], sampler before_sampler [[sampler(1)]], texture2d<float> motion [[texture(2)]], sampler motion_sampler [[sampler(2)]], texture2d<float> depths [[texture(3)]], sampler depths_sampler [[sampler(3)]], texture2d<float> cover [[texture(4)]], sampler cover_sampler [[sampler(4)]]) {
    float2 s = corner_var.at;
    float2 sample_s = clamp(s + u.jitter.xy, u.px.xy * 0.5f, float2(1.0f) - u.px.xy * 0.5f);
    float2 uv = turned(sample_s, u.px.z);
    bool jittered_frame = abs(u.jitter.x) + abs(u.jitter.y) + abs(u.jitter.z) + abs(u.jitter.w) > 0.0f;
    float3 current = compressed(picture.sample(picture_sampler, uv, level(0.0f)).xyz);
    float depth = depths.sample(depths_sampler, uv, level(0.0f)).x;
    float3 lo = current;
    float3 hi = current;
    float3 neighborhood_sum = float3(0.0f);
    float mean_luma = float(0.0f);
    float mean_luma_sq = float(0.0f);
    float near_depth = depth;
    float far_depth = depth;
    for (int y = (-1), y_end3 = 2; y < y_end3; y++) {
        for (int x = (-1), x_end4 = 2; x < x_end4; x++) {
            float2 q = turned(clamp(sample_s + float2(float(x) * u.input_px.x, float(y) * u.input_px.y), u.input_px.xy * 0.5f, float2(1.0f) - u.input_px.xy * 0.5f), u.px.z);
            float3 c = compressed(picture.sample(picture_sampler, q, level(0.0f)).xyz);
            lo = min(lo, c);
            hi = max(hi, c);
            neighborhood_sum = neighborhood_sum + c;
            float luma_var = dot(c, float3(0.2126f, 0.7152f, 0.0722f));
            mean_luma += luma_var;
            mean_luma_sq += luma_var * luma_var;
            float d = depths.sample(depths_sampler, q, level(0.0f)).x;
            near_depth = min(near_depth, d);
            far_depth = max(far_depth, d);
        }
    }
    mean_luma *= 1.0f / 9.0f;
    mean_luma_sq *= 1.0f / 9.0f;
    float local_sigma = sqrt(max(mean_luma_sq - mean_luma * mean_luma, 0.0f));
    float3 neighborhood_mean = neighborhood_sum * (1.0f / 9.0f);
    current = clamp(current + (current - neighborhood_mean) * u.input_px.z, lo, hi);
    float3 resolved = current;
    if ((u.p0.y > 0.5f) && (depth < 0.99999f)) {
        float2 velocity = motion.sample(motion_sampler, uv, level(0.0f)).xy;
        float2 previous_uv = sample_s - velocity - u.jitter.zw;
        if ((((previous_uv.x > u.px.x * 0.5f) && (previous_uv.y > u.px.y * 0.5f)) && (previous_uv.x < 1.0f - u.px.x * 0.5f)) && (previous_uv.y < 1.0f - u.px.y * 0.5f)) {
            float4 clip = float4(sample_s * 2.0f - float2(1.0f), select(depth * 2.0f - 1.0f, depth, u.p0.x > 0.5f), 1.0f);
            float4 world = u.inv0 * clip.x + u.inv1 * clip.y + u.inv2 * clip.z + u.inv3 * clip.w;
            world = world / max(abs(world.w), 1e-6f) * select(1.0f, -1.0f, world.w < 0.0f);
            float4 prev = u.prev0 * world.x + u.prev1 * world.y + u.prev2 * world.z + u.prev3 * world.w;
            if (prev.w > 1e-5f) {
                float expected = select(prev.z / prev.w * 0.5f + 0.5f, prev.z / prev.w, u.p0.x > 0.5f);
                float2 pixel = previous_uv / u.px.xy - float2(0.5f);
                float2 base = floor(pixel);
                float2 fraction = fract(pixel);
                float3 old_sum = float3(0.0f);
                float weight_sum = float(0.0f);
                for (int y = 0, y_end5 = 2; y < y_end5; y++) {
                    for (int x = 0, x_end6 = 2; x < x_end6; x++) {
                        float2 q = (base + float2(float(x), float(y)) + float2(0.5f)) * u.px.xy;
                        if ((min(q.x, q.y) < 0.0f) || (max(q.x, q.y) > 1.0f)) {
                            continue;
                        }
                        float4 previous = before.sample(before_sampler, turned(q, u.px.z), level(0.0f));
                        float err = abs(previous.w - expected);
                        float keep = 1.0f - smoothstep(u.sun.x * 0.5f, u.sun.x, err);
                        if (((jittered_frame && (u.input_px.w < 0.5f)) && (previous.w >= near_depth - u.sun.x * 0.5f)) && (previous.w <= far_depth + u.sun.x * 0.5f)) {
                            keep = 1.0f;
                        }
                        if ((u.input_px.w > 0.5f) && (((previous.w >= 0.99999f) || (expected < 0.0f)) || (expected >= 0.99999f))) {
                            keep = 0.0f;
                        }
                        float wx = select(fraction.x, 1.0f - fraction.x, x == 0);
                        float wy = select(fraction.y, 1.0f - fraction.y, y == 0);
                        float w = keep * wx * wy;
                        old_sum = old_sum + compressed(previous.xyz) * w;
                        weight_sum += w;
                    }
                }
                if (weight_sum > 0.01f) {
                    float3 old = clamp(old_sum / weight_sum, lo, hi);
                    float current_luma = dot(current, float3(0.2126f, 0.7152f, 0.0722f));
                    float old_luma = dot(old, float3(0.2126f, 0.7152f, 0.0722f));
                    float relative_delta = abs(old_luma - current_luma) / max(local_sigma, 0.015f);
                    float color_confidence = 1.0f - u.sun.w * select(smoothstep(0.75f, 3.0f, relative_delta), smoothstep(2.0f, 5.0f, relative_delta), jittered_frame);
                    float2 physical_velocity = velocity - (u.jitter.xy - u.jitter.zw);
                    float motion_pixels = length(physical_velocity / max(u.px.xy, float2(1e-6f)));
                    float depth_edge = far_depth - near_depth;
                    float edge_confidence = 1.0f - u.sun.w * 0.8f * smoothstep(u.sun.x * 0.5f, u.sun.x * 4.0f, depth_edge) * select(1.0f, clamp(motion_pixels - 0.25f, 0.0f, 1.0f), jittered_frame);
                    float reactive = select(0.0f, clamp(cover.sample(cover_sampler, uv, level(0.0f)).x, 0.0f, 1.0f), u.sun.z > 0.5f);
                    float history_weight = u.p0.z / (1.0f + u.sun.y * motion_pixels);
                    history_weight *= 1.0f - reactive * u.p0.w;
                    history_weight *= clamp(weight_sum, 0.0f, 1.0f) * color_confidence * edge_confidence;
                    resolved = mix(current, old, clamp(history_weight, 0.0f, 0.98f));
                }
            }
        }
    }
    return float4(expanded(resolved), depth);
}
)");

} // namespace temporal

} // namespace nemi::render::prisma_motion
