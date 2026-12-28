// Made by tools/fledge/shaders.py from value_field.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::value_field {

inline constexpr const char* kVertex = R"(
struct Field {
    mat4x4 view_projection;
    vec4 world;
    vec4 kind;
    vec4 c0_;
    vec4 c1_;
    vec4 c2_;
    vec4 c3_;
    vec4 stops;
    vec4 look;
};
struct Corner {
    vec4 position;
    vec3 place;
};
layout(std140) uniform U0 { Field u0; };

layout(location = 0) in vec3 _p2vs_location0;
smooth out vec3 _vs2fs_location0;

void main() {
    vec3 at = _p2vs_location0;
    Field field_1 = u0;
    vec3 place = (at + vec3(0.0, field_1.world.z, 0.0));
    Corner _tmp_return = Corner((field_1.view_projection * vec4(place, 1.0)), place);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.place;
    return;
}
)";

inline constexpr const char* kFragment = R"(
#if NEMI_HDR
struct Field {
    mat4x4 view_projection;
    vec4 world;
    vec4 kind;
    vec4 c0_;
    vec4 c1_;
    vec4 c2_;
    vec4 c3_;
    vec4 stops;
    vec4 look;
};
struct Corner {
    vec4 position;
    vec3 place;
};
layout(std140) uniform U0 { Field u0; };

uniform highp sampler2D tex0;

smooth in vec3 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

float random(vec2 p) {
    return fract((sin(dot(p, vec2(127.1, 311.7))) * 43758.547));
}

float noise(vec2 p_1) {
    vec2 i = floor(p_1);
    vec2 f = fract(p_1);
    vec2 u = ((f * f) * (vec2(3.0) - (2.0 * f)));
    float _e10 = random(i);
    float _e15 = random((i + vec2(1.0, 0.0)));
    float _e22 = random((i + vec2(0.0, 1.0)));
    float _e27 = random((i + vec2(1.0, 1.0)));
    return mix(mix(_e10, _e15, u.x), mix(_e22, _e27, u.x), u.y);
}

vec4 between(vec4 a, vec4 b, float from, float to, float n_1) {
    return mix(a, b, ((n_1 - from) / max((to - from), 0.0001)));
}

vec4 ramp(Field field, float n_2) {
    vec4 s = field.stops;
    if ((n_2 <= s.x)) {
        return field.c0_;
    }
    if ((n_2 <= s.y)) {
        vec4 _e12 = between(field.c0_, field.c1_, s.x, s.y, n_2);
        return _e12;
    }
    if ((n_2 <= s.z)) {
        vec4 _e19 = between(field.c1_, field.c2_, s.y, s.z, n_2);
        return _e19;
    }
    if ((n_2 <= s.w)) {
        vec4 _e26 = between(field.c2_, field.c3_, s.z, s.w, n_2);
        return _e26;
    }
    return field.c3_;
}

vec4 shown(vec4 c) {
    {
        vec3 display_1_ = c.xyz;
        vec3 c_2_ = max(display_1_, vec3(0.0));
        vec3 low_3_ = (c_2_ / vec3(12.92));
        vec3 high_4_ = pow(((c_2_ + vec3(0.055)) / vec3(1.055)), vec3(2.4));
        return vec4(vec3(((c_2_.x <= 0.04045) ? low_3_.x : high_4_.x), ((c_2_.y <= 0.04045) ? low_3_.y : high_4_.y), ((c_2_.z <= 0.04045) ? low_3_.z : high_4_.z)), c.w);
    }
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    float n = 0.0;
    float shimmer = 0.0;
    Field field_1 = u0;
    vec2 p_2 = corner.place.xz;
    vec4 value = texture(tex0, vec2((((field_1.kind.w > 0.5) ? (floor(p_2) + vec2(0.5)) : p_2) / field_1.world.xy)));
    float v = value.w;
    if ((v < 0.004)) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    int kind = int((field_1.kind.x + 0.5));
    float t = (field_1.world.w * field_1.kind.y);
    n = v;
    if ((kind == 1)) {
        float _e49 = noise(((p_2 * 1.7) + vec2(0.0, (-(t) * 1.3))));
        float _e61 = noise(((p_2 * 4.3) + vec2((t * 0.7), (-(t) * 2.4))));
        float flame = ((_e49 * 0.65) + (_e61 * 0.35));
        float _e65 = n;
        n = clamp((_e65 * (0.6 + (0.8 * flame))), 0.0, 1.0);
    } else {
        if ((kind == 2)) {
            float _e84 = noise(((p_2 * 1.3) + vec2((t * 0.35), (t * 0.2))));
            float _e93 = noise(((p_2 * 2.9) - vec2((t * 0.3), (t * 0.45))));
            float waves = (_e84 + (0.5 * _e93));
            shimmer = (((waves / 1.5) - 0.5) * 0.22);
        } else {
            if ((kind == 3)) {
                float _e105 = n;
                n = (_e105 * (0.85 + (0.15 * sin((((t * 2.5) + (p_2.x * 0.21)) + (p_2.y * 0.17))))));
            } else {
                if ((kind == 4)) {
                    float _e124 = n;
                    float _e133 = noise(((p_2 * 0.8) + vec2((t * 0.25), (t * 0.1))));
                    n = clamp((_e124 * (0.55 + (0.9 * _e133))), 0.0, 1.0);
                }
            }
        }
    }
    float _e142 = n;
    vec4 _e143 = ramp(field_1, _e142);
    float _e146 = n;
    vec3 own = ((field_1.kind.z > 0.5) ? (value.xyz * (0.55 + (0.6 * _e146))) : _e143.xyz);
    float a_1 = (_e143.w * smoothstep(0.0, field_1.look.x, v));
    if ((a_1 < 0.003)) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    float _e168 = shimmer;
    vec4 _e178 = shown(vec4((max((own + vec3(_e168)), vec3(0.0)) * field_1.look.y), a_1));
    _fs2p_location0 = vec4(((field_1.look.z > 0.5) ? (_e178.xyz * a_1) : _e178.xyz), a_1);
    return;
}
#else
struct Field {
    mat4x4 view_projection;
    vec4 world;
    vec4 kind;
    vec4 c0_;
    vec4 c1_;
    vec4 c2_;
    vec4 c3_;
    vec4 stops;
    vec4 look;
};
struct Corner {
    vec4 position;
    vec3 place;
};
layout(std140) uniform U0 { Field u0; };

uniform highp sampler2D tex0;

smooth in vec3 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

float random(vec2 p) {
    return fract((sin(dot(p, vec2(127.1, 311.7))) * 43758.547));
}

float noise(vec2 p_1) {
    vec2 i = floor(p_1);
    vec2 f = fract(p_1);
    vec2 u = ((f * f) * (vec2(3.0) - (2.0 * f)));
    float _e10 = random(i);
    float _e15 = random((i + vec2(1.0, 0.0)));
    float _e22 = random((i + vec2(0.0, 1.0)));
    float _e27 = random((i + vec2(1.0, 1.0)));
    return mix(mix(_e10, _e15, u.x), mix(_e22, _e27, u.x), u.y);
}

vec4 between(vec4 a, vec4 b, float from, float to, float n_1) {
    return mix(a, b, ((n_1 - from) / max((to - from), 0.0001)));
}

vec4 ramp(Field field, float n_2) {
    vec4 s = field.stops;
    if ((n_2 <= s.x)) {
        return field.c0_;
    }
    if ((n_2 <= s.y)) {
        vec4 _e12 = between(field.c0_, field.c1_, s.x, s.y, n_2);
        return _e12;
    }
    if ((n_2 <= s.z)) {
        vec4 _e19 = between(field.c1_, field.c2_, s.y, s.z, n_2);
        return _e19;
    }
    if ((n_2 <= s.w)) {
        vec4 _e26 = between(field.c2_, field.c3_, s.z, s.w, n_2);
        return _e26;
    }
    return field.c3_;
}

vec4 shown(vec4 c) {
    return c;
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    float n = 0.0;
    float shimmer = 0.0;
    Field field_1 = u0;
    vec2 p_2 = corner.place.xz;
    vec4 value = texture(tex0, vec2((((field_1.kind.w > 0.5) ? (floor(p_2) + vec2(0.5)) : p_2) / field_1.world.xy)));
    float v = value.w;
    if ((v < 0.004)) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    int kind = int((field_1.kind.x + 0.5));
    float t = (field_1.world.w * field_1.kind.y);
    n = v;
    if ((kind == 1)) {
        float _e49 = noise(((p_2 * 1.7) + vec2(0.0, (-(t) * 1.3))));
        float _e61 = noise(((p_2 * 4.3) + vec2((t * 0.7), (-(t) * 2.4))));
        float flame = ((_e49 * 0.65) + (_e61 * 0.35));
        float _e65 = n;
        n = clamp((_e65 * (0.6 + (0.8 * flame))), 0.0, 1.0);
    } else {
        if ((kind == 2)) {
            float _e84 = noise(((p_2 * 1.3) + vec2((t * 0.35), (t * 0.2))));
            float _e93 = noise(((p_2 * 2.9) - vec2((t * 0.3), (t * 0.45))));
            float waves = (_e84 + (0.5 * _e93));
            shimmer = (((waves / 1.5) - 0.5) * 0.22);
        } else {
            if ((kind == 3)) {
                float _e105 = n;
                n = (_e105 * (0.85 + (0.15 * sin((((t * 2.5) + (p_2.x * 0.21)) + (p_2.y * 0.17))))));
            } else {
                if ((kind == 4)) {
                    float _e124 = n;
                    float _e133 = noise(((p_2 * 0.8) + vec2((t * 0.25), (t * 0.1))));
                    n = clamp((_e124 * (0.55 + (0.9 * _e133))), 0.0, 1.0);
                }
            }
        }
    }
    float _e142 = n;
    vec4 _e143 = ramp(field_1, _e142);
    float _e146 = n;
    vec3 own = ((field_1.kind.z > 0.5) ? (value.xyz * (0.55 + (0.6 * _e146))) : _e143.xyz);
    float a_1 = (_e143.w * smoothstep(0.0, field_1.look.x, v));
    if ((a_1 < 0.003)) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    float _e168 = shimmer;
    vec4 _e178 = shown(vec4((max((own + vec3(_e168)), vec3(0.0)) * field_1.look.y), a_1));
    _fs2p_location0 = vec4(((field_1.look.z > 0.5) ? (_e178.xyz * a_1) : _e178.xyz), a_1);
    return;
}
#endif
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if NEMI_HDR
struct Field {
    float4x4 view_projection;
    float4 world;
    float4 kind;
    float4 c0;
    float4 c1;
    float4 c2;
    float4 c3;
    float4 stops;
    float4 look;
};

struct Corner {
    float4 position [[position]];
    float3 place [[user(locn0)]];
};

struct vs_main_in {
    float3 at [[attribute(0)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]], constant Field& field [[buffer(1)]]) {
    float3 at = in_.at;
    float3 place = at + float3(0.0f, field.world.z, 0.0f);
    return Corner{field.view_projection * float4(place, 1.0f), place};
}

inline __attribute__((always_inline)) float random(float2 p) {
    return fract(sin(dot(p, float2(127.1f, 311.7f))) * 43758.547f);
}

inline __attribute__((always_inline)) float noise(float2 p) {
    float2 i = floor(p);
    float2 f = fract(p);
    float2 u = f * f * (3.0f - 2.0f * f);
    return mix(mix(random(i), random(i + float2(1.0f, 0.0f)), u.x), mix(random(i + float2(0.0f, 1.0f)), random(i + float2(1.0f, 1.0f)), u.x), u.y);
}

inline __attribute__((always_inline)) float4 between(float4 a, float4 b, float from, float to, float n) {
    return mix(a, b, (n - from) / max(to - from, 0.0001f));
}

inline __attribute__((always_inline)) float4 ramp(Field field, float n) {
    float4 s = field.stops;
    if (n <= s.x) {
        return field.c0;
    }
    if (n <= s.y) {
        return between(field.c0, field.c1, s.x, s.y, n);
    }
    if (n <= s.z) {
        return between(field.c1, field.c2, s.y, s.z, n);
    }
    if (n <= s.w) {
        return between(field.c2, field.c3, s.z, s.w, n);
    }
    return field.c3;
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float4 shown(float4 c) {
    {
        return float4(from_srgb(c.xyz), c.w);
    }
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Field& field [[buffer(1)]], texture2d<float> values [[texture(0)]], sampler values_sampler [[sampler(0)]]) {
    float2 p = corner.place.xz;
    float4 value = values.sample(values_sampler, select(p, floor(p) + 0.5f, field.kind.w > 0.5f) / field.world.xy);
    float v = value.w;
    if (v < 0.004f) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    int kind = int(field.kind.x + 0.5f);
    float t = field.world.w * field.kind.y;
    float n = v;
    float shimmer = 0.0f;
    if (kind == 1) {
        float flame = noise(p * 1.7f + float2(0.0f, (-t) * 1.3f)) * 0.65f + noise(p * 4.3f + float2(t * 0.7f, (-t) * 2.4f)) * 0.35f;
        n = clamp(n * (0.6f + 0.8f * flame), 0.0f, 1.0f);
    } else if (kind == 2) {
        float waves = noise(p * 1.3f + float2(t * 0.35f, t * 0.2f)) + 0.5f * noise(p * 2.9f - float2(t * 0.3f, t * 0.45f));
        shimmer = (waves / 1.5f - 0.5f) * 0.22f;
    } else if (kind == 3) {
        n = n * (0.85f + 0.15f * sin(t * 2.5f + p.x * 0.21f + p.y * 0.17f));
    } else if (kind == 4) {
        n = clamp(n * (0.55f + 0.9f * noise(p * 0.8f + float2(t * 0.25f, t * 0.1f))), 0.0f, 1.0f);
    }
    float4 c = ramp(field, n);
    float3 own = select(c.xyz, value.xyz * (0.55f + 0.6f * n), field.kind.z > 0.5f);
    float a = c.w * smoothstep(0.0f, field.look.x, v);
    if (a < 0.003f) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    float4 shown_var = shown(float4(max(own + shimmer, float3(0.0f)) * field.look.y, a));
    return float4(select(shown_var.xyz, shown_var.xyz * a, field.look.z > 0.5f), a);
}
#else
struct Field {
    float4x4 view_projection;
    float4 world;
    float4 kind;
    float4 c0;
    float4 c1;
    float4 c2;
    float4 c3;
    float4 stops;
    float4 look;
};

struct Corner {
    float4 position [[position]];
    float3 place [[user(locn0)]];
};

struct vs_main_in {
    float3 at [[attribute(0)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]], constant Field& field [[buffer(1)]]) {
    float3 at = in_.at;
    float3 place = at + float3(0.0f, field.world.z, 0.0f);
    return Corner{field.view_projection * float4(place, 1.0f), place};
}

inline __attribute__((always_inline)) float random(float2 p) {
    return fract(sin(dot(p, float2(127.1f, 311.7f))) * 43758.547f);
}

inline __attribute__((always_inline)) float noise(float2 p) {
    float2 i = floor(p);
    float2 f = fract(p);
    float2 u = f * f * (3.0f - 2.0f * f);
    return mix(mix(random(i), random(i + float2(1.0f, 0.0f)), u.x), mix(random(i + float2(0.0f, 1.0f)), random(i + float2(1.0f, 1.0f)), u.x), u.y);
}

inline __attribute__((always_inline)) float4 between(float4 a, float4 b, float from, float to, float n) {
    return mix(a, b, (n - from) / max(to - from, 0.0001f));
}

inline __attribute__((always_inline)) float4 ramp(Field field, float n) {
    float4 s = field.stops;
    if (n <= s.x) {
        return field.c0;
    }
    if (n <= s.y) {
        return between(field.c0, field.c1, s.x, s.y, n);
    }
    if (n <= s.z) {
        return between(field.c1, field.c2, s.y, s.z, n);
    }
    if (n <= s.w) {
        return between(field.c2, field.c3, s.z, s.w, n);
    }
    return field.c3;
}

inline __attribute__((always_inline)) float4 shown(float4 c) {
    return c;
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Field& field [[buffer(1)]], texture2d<float> values [[texture(0)]], sampler values_sampler [[sampler(0)]]) {
    float2 p = corner.place.xz;
    float4 value = values.sample(values_sampler, select(p, floor(p) + 0.5f, field.kind.w > 0.5f) / field.world.xy);
    float v = value.w;
    if (v < 0.004f) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    int kind = int(field.kind.x + 0.5f);
    float t = field.world.w * field.kind.y;
    float n = v;
    float shimmer = 0.0f;
    if (kind == 1) {
        float flame = noise(p * 1.7f + float2(0.0f, (-t) * 1.3f)) * 0.65f + noise(p * 4.3f + float2(t * 0.7f, (-t) * 2.4f)) * 0.35f;
        n = clamp(n * (0.6f + 0.8f * flame), 0.0f, 1.0f);
    } else if (kind == 2) {
        float waves = noise(p * 1.3f + float2(t * 0.35f, t * 0.2f)) + 0.5f * noise(p * 2.9f - float2(t * 0.3f, t * 0.45f));
        shimmer = (waves / 1.5f - 0.5f) * 0.22f;
    } else if (kind == 3) {
        n = n * (0.85f + 0.15f * sin(t * 2.5f + p.x * 0.21f + p.y * 0.17f));
    } else if (kind == 4) {
        n = clamp(n * (0.55f + 0.9f * noise(p * 0.8f + float2(t * 0.25f, t * 0.1f))), 0.0f, 1.0f);
    }
    float4 c = ramp(field, n);
    float3 own = select(c.xyz, value.xyz * (0.55f + 0.6f * n), field.kind.z > 0.5f);
    float a = c.w * smoothstep(0.0f, field.look.x, v);
    if (a < 0.003f) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    float4 shown_var = shown(float4(max(own + shimmer, float3(0.0f)) * field.look.y, a));
    return float4(select(shown_var.xyz, shown_var.xyz * a, field.look.z > 0.5f), a);
}
#endif
)");

} // namespace nemi::render::value_field
