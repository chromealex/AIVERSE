// Made by tools/fledge/shaders.py from planet_sky.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::planet_sky {

namespace sky {

inline constexpr const char* kVertex = R"(
struct SkyCorner {
    vec4 position;
    vec2 at;
};
smooth out vec2 _vs2fs_location0;

void main() {
    uint index = uint(gl_VertexID);
    vec2 at_1 = ((vec2(float(((index << 1u) & 2u)), float((index & 2u))) * 2.0) - vec2(1.0));
    SkyCorner _tmp_return = SkyCorner(vec4(at_1, 0.9999, 1.0), at_1);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.at;
    return;
}
)";

inline constexpr const char* kFragment = R"(
#if NEMI_HDR
struct SkyCorner {
    vec4 position;
    vec2 at;
};
struct Sky {
    mat4x4 from_clip;
    vec4 eye;
    vec4 sun;
    vec4 sun_colour;
};
layout(std140) uniform U0 { Sky u0; };

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

float random(vec3 p) {
    vec3 q = (fract(((p * 0.3183099) + vec3(0.1))) * 17.0);
    return fract((((q.x * q.y) * q.z) * ((q.x + q.y) + q.z)));
}

vec3 stars(vec3 way, float scale, float share) {
    vec3 q_1 = (way * scale);
    vec3 cell = floor(q_1);
    float _e5 = random(cell);
    if ((_e5 > share)) {
        return vec3(0.0);
    }
    float _e15 = random((cell + vec3(1.7)));
    float _e19 = random((cell + vec3(3.1)));
    float _e23 = random((cell + vec3(5.3)));
    vec3 star = ((cell + vec3(0.5)) + ((vec3(_e15, _e19, _e23) - vec3(0.5)) * 0.7));
    float _e41 = random((cell + vec3(9.0)));
    float bright = ((1.0 - smoothstep(0.0, 0.12, length((q_1 - star)))) * (0.4 + (0.6 * _e41)));
    float _e58 = random((cell + vec3(11.0)));
    return (mix(vec3(0.75, 0.82, 1.0), vec3(1.0, 0.85, 0.7), _e58) * bright);
}

vec3 encode(vec3 c_1) {
    {
        return max(c_1, vec3(0.0));
    }
}

vec3 tone(vec3 c_2, bool map) {
    {
        return max(c_2, vec3(0.0));
    }
}

void main() {
    SkyCorner corner = SkyCorner(gl_FragCoord, _vs2fs_location0);
    vec3 c = vec3(0.0);
    Sky sky = u0;
    vec4 near = (sky.from_clip * vec4(corner.at, -1.0, 1.0));
    vec4 far = (sky.from_clip * vec4(corner.at, 1.0, 1.0));
    vec3 way_1 = normalize(((far.xyz / vec3(far.w)) - (near.xyz / vec3(near.w))));
    c = (vec3(0.004, 0.006, 0.014) + (vec3(0.02, 0.018, 0.03) * pow((1.0 - abs(way_1.y)), 6.0)));
    vec3 _e42 = c;
    vec3 _e48 = stars(way_1, 90.0, (0.08 * sky.eye.w));
    c = (_e42 + _e48);
    vec3 _e50 = c;
    vec3 _e56 = stars(way_1, 180.0, (0.05 * sky.eye.w));
    c = (_e50 + (_e56 * 0.7));
    float g = max(dot(way_1, normalize(sky.sun.xyz)), 0.0);
    vec3 _e66 = c;
    c = (_e66 + ((sky.sun_colour.xyz * sky.sun_colour.w) * ((pow(g, sky.sun.w) * 0.6) + (pow(g, (sky.sun.w * 12.0)) * 2.0))));
    vec3 _e87 = c;
    vec3 _e89 = tone(_e87, false);
    vec3 _e90 = encode(_e89);
    _fs2p_location0 = vec4(_e90, 1.0);
    return;
}
#else
struct SkyCorner {
    vec4 position;
    vec2 at;
};
struct Sky {
    mat4x4 from_clip;
    vec4 eye;
    vec4 sun;
    vec4 sun_colour;
};
layout(std140) uniform U0 { Sky u0; };

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

float random(vec3 p) {
    vec3 q = (fract(((p * 0.3183099) + vec3(0.1))) * 17.0);
    return fract((((q.x * q.y) * q.z) * ((q.x + q.y) + q.z)));
}

vec3 stars(vec3 way, float scale, float share) {
    vec3 q_1 = (way * scale);
    vec3 cell = floor(q_1);
    float _e5 = random(cell);
    if ((_e5 > share)) {
        return vec3(0.0);
    }
    float _e15 = random((cell + vec3(1.7)));
    float _e19 = random((cell + vec3(3.1)));
    float _e23 = random((cell + vec3(5.3)));
    vec3 star = ((cell + vec3(0.5)) + ((vec3(_e15, _e19, _e23) - vec3(0.5)) * 0.7));
    float _e41 = random((cell + vec3(9.0)));
    float bright = ((1.0 - smoothstep(0.0, 0.12, length((q_1 - star)))) * (0.4 + (0.6 * _e41)));
    float _e58 = random((cell + vec3(11.0)));
    return (mix(vec3(0.75, 0.82, 1.0), vec3(1.0, 0.85, 0.7), _e58) * bright);
}

vec3 encode(vec3 c_1) {
    return sqrt(c_1);
}

vec3 tone(vec3 c_2, bool map) {
    if (map) {
        return clamp(((c_2 * ((2.51 * c_2) + vec3(0.03))) / ((c_2 * ((2.43 * c_2) + vec3(0.59))) + vec3(0.14))), vec3(0.0), vec3(1.0));
    }
    return clamp(c_2, vec3(0.0), vec3(1.0));
}

void main() {
    SkyCorner corner = SkyCorner(gl_FragCoord, _vs2fs_location0);
    vec3 c = vec3(0.0);
    Sky sky = u0;
    vec4 near = (sky.from_clip * vec4(corner.at, -1.0, 1.0));
    vec4 far = (sky.from_clip * vec4(corner.at, 1.0, 1.0));
    vec3 way_1 = normalize(((far.xyz / vec3(far.w)) - (near.xyz / vec3(near.w))));
    c = (vec3(0.004, 0.006, 0.014) + (vec3(0.02, 0.018, 0.03) * pow((1.0 - abs(way_1.y)), 6.0)));
    vec3 _e42 = c;
    vec3 _e48 = stars(way_1, 90.0, (0.08 * sky.eye.w));
    c = (_e42 + _e48);
    vec3 _e50 = c;
    vec3 _e56 = stars(way_1, 180.0, (0.05 * sky.eye.w));
    c = (_e50 + (_e56 * 0.7));
    float g = max(dot(way_1, normalize(sky.sun.xyz)), 0.0);
    vec3 _e66 = c;
    c = (_e66 + ((sky.sun_colour.xyz * sky.sun_colour.w) * ((pow(g, sky.sun.w) * 0.6) + (pow(g, (sky.sun.w * 12.0)) * 2.0))));
    vec3 _e87 = c;
    vec3 _e89 = tone(_e87, false);
    vec3 _e90 = encode(_e89);
    _fs2p_location0 = vec4(_e90, 1.0);
    return;
}
#endif
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if NEMI_HDR
struct SkyCorner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct Sky {
    float4x4 from_clip;
    float4 eye;
    float4 sun;
    float4 sun_colour;
};

vertex SkyCorner vs_main(uint index [[vertex_id]]) {
    float2 at = float2(float((index << uint(1)) & uint(2)), float(index & uint(2))) * 2.0f - 1.0f;
    return SkyCorner{float4(at, 0.9999f, 1.0f), at};
}

inline __attribute__((always_inline)) float random(float3 p) {
    float3 q = fract(p * 0.3183099f + 0.1f) * 17.0f;
    return fract(q.x * q.y * q.z * (q.x + q.y + q.z));
}

inline __attribute__((always_inline)) float3 stars(float3 way, float scale, float share) {
    float3 q = way * scale;
    float3 cell = floor(q);
    if (random(cell) > share) {
        return float3(0.0f);
    }
    float3 star = cell + 0.5f + (float3(random(cell + 1.7f), random(cell + 3.1f), random(cell + 5.3f)) - 0.5f) * 0.7f;
    float bright = (1.0f - smoothstep(0.0f, 0.12f, length(q - star))) * (0.4f + 0.6f * random(cell + 9.0f));
    return mix(float3(0.75f, 0.82f, 1.0f), float3(1.0f, 0.85f, 0.7f), random(cell + 11.0f)) * bright;
}

inline __attribute__((always_inline)) float3 encode(float3 c) {
    {
        return max(c, float3(0.0f));
    }
}

inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    {
        return max(c, float3(0.0f));
    }
}

fragment float4 fs_main(SkyCorner corner [[stage_in]], constant Sky& sky [[buffer(1)]]) {
    float4 near = sky.from_clip * float4(corner.at, -1.0f, 1.0f);
    float4 far = sky.from_clip * float4(corner.at, 1.0f, 1.0f);
    float3 way = normalize(far.xyz / far.w - near.xyz / near.w);
    float3 c = float3(0.004f, 0.006f, 0.014f) + float3(0.02f, 0.018f, 0.03f) * powr(1.0f - abs(way.y), 6.0f);
    c = c + stars(way, 90.0f, 0.08f * sky.eye.w);
    c = c + stars(way, 180.0f, 0.05f * sky.eye.w) * 0.7f;
    float g = max(dot(way, normalize(sky.sun.xyz)), 0.0f);
    c = c + sky.sun_colour.xyz * sky.sun_colour.w * (powr(g, sky.sun.w) * 0.6f + powr(g, sky.sun.w * 12.0f) * 2.0f);
    return float4(encode(tone(c, false)), 1.0f);
}

#else
struct SkyCorner {
    float4 position [[position]];
    float2 at [[user(locn0)]];
};

struct Sky {
    float4x4 from_clip;
    float4 eye;
    float4 sun;
    float4 sun_colour;
};

vertex SkyCorner vs_main(uint index [[vertex_id]]) {
    float2 at = float2(float((index << uint(1)) & uint(2)), float(index & uint(2))) * 2.0f - 1.0f;
    return SkyCorner{float4(at, 0.9999f, 1.0f), at};
}

inline __attribute__((always_inline)) float random(float3 p) {
    float3 q = fract(p * 0.3183099f + 0.1f) * 17.0f;
    return fract(q.x * q.y * q.z * (q.x + q.y + q.z));
}

inline __attribute__((always_inline)) float3 stars(float3 way, float scale, float share) {
    float3 q = way * scale;
    float3 cell = floor(q);
    if (random(cell) > share) {
        return float3(0.0f);
    }
    float3 star = cell + 0.5f + (float3(random(cell + 1.7f), random(cell + 3.1f), random(cell + 5.3f)) - 0.5f) * 0.7f;
    float bright = (1.0f - smoothstep(0.0f, 0.12f, length(q - star))) * (0.4f + 0.6f * random(cell + 9.0f));
    return mix(float3(0.75f, 0.82f, 1.0f), float3(1.0f, 0.85f, 0.7f), random(cell + 11.0f)) * bright;
}

inline __attribute__((always_inline)) float3 encode(float3 c) {
    return sqrt(c);
}

inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    if (map) {
        return clamp(c * (2.51f * c + 0.03f) / (c * (2.43f * c + 0.59f) + 0.14f), float3(0.0f), float3(1.0f));
    }
    return clamp(c, float3(0.0f), float3(1.0f));
}

fragment float4 fs_main(SkyCorner corner [[stage_in]], constant Sky& sky [[buffer(1)]]) {
    float4 near = sky.from_clip * float4(corner.at, -1.0f, 1.0f);
    float4 far = sky.from_clip * float4(corner.at, 1.0f, 1.0f);
    float3 way = normalize(far.xyz / far.w - near.xyz / near.w);
    float3 c = float3(0.004f, 0.006f, 0.014f) + float3(0.02f, 0.018f, 0.03f) * powr(1.0f - abs(way.y), 6.0f);
    c = c + stars(way, 90.0f, 0.08f * sky.eye.w);
    c = c + stars(way, 180.0f, 0.05f * sky.eye.w) * 0.7f;
    float g = max(dot(way, normalize(sky.sun.xyz)), 0.0f);
    c = c + sky.sun_colour.xyz * sky.sun_colour.w * (powr(g, sky.sun.w) * 0.6f + powr(g, sky.sun.w * 12.0f) * 2.0f);
    return float4(encode(tone(c, false)), 1.0f);
}

#endif
)");

} // namespace sky

namespace air {

inline constexpr const char* kVertex = R"(
struct Air {
    mat4x4 model;
    vec4 body;
    vec4 shell;
    vec4 colour;
    vec4 sun;
};
struct S2_Frame {
    mat4x4 view_projection;
    mat4x4 sun_projection;
    mat4x4 from_clip;
    vec4 sun;
    vec4 sun_colour;
    vec4 sky;
    vec4 ground;
    vec4 fog;
    vec4 eye;
    vec4 shadow;
    vec4 quality;
    vec4 field;
    vec4 field_height;
    vec4 view;
    vec4 screen_rays;
    mat4x4 far_sun_projection;
    vec4 far_sun;
};
struct AirCorner {
    vec4 position;
    vec3 place;
};
layout(std140) uniform U0 { Air u0; };

layout(std140) uniform U1 { S2_Frame u1; };

layout(location = 0) in vec3 _p2vs_location0;
smooth out vec3 _vs2fs_location0;

void main() {
    vec3 at = _p2vs_location0;
    mat4x4 _e3 = u0.model;
    vec4 place = (_e3 * vec4(at, 1.0));
    mat4x4 _e9 = u1.view_projection;
    AirCorner _tmp_return = AirCorner((_e9 * place), place.xyz);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.place;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Air {
    mat4x4 model;
    vec4 body;
    vec4 shell;
    vec4 colour;
    vec4 sun;
};
struct S2_Frame {
    mat4x4 view_projection;
    mat4x4 sun_projection;
    mat4x4 from_clip;
    vec4 sun;
    vec4 sun_colour;
    vec4 sky;
    vec4 ground;
    vec4 fog;
    vec4 eye;
    vec4 shadow;
    vec4 quality;
    vec4 field;
    vec4 field_height;
    vec4 view;
    vec4 screen_rays;
    mat4x4 far_sun_projection;
    vec4 far_sun;
};
struct AirCorner {
    vec4 position;
    vec3 place;
};
layout(std140) uniform U0 { Air u0; };

layout(std140) uniform U1 { S2_Frame u1; };

smooth in vec3 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    AirCorner corner_1 = AirCorner(gl_FragCoord, _vs2fs_location0);
    float last = 0.0;
    Air air = u0;
    S2_Frame frame = u1;
    vec3 way_1 = normalize((corner_1.place - frame.eye.xyz));
    vec3 from = (frame.eye.xyz - air.body.xyz);
    float outer = air.shell.x;
    float inner = air.body.w;
    float b = dot(from, way_1);
    float inside = ((b * b) - (dot(from, from) - (outer * outer)));
    if ((inside <= 0.0)) {
        if (true) {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    float half_ = sqrt(max(inside, 0.0));
    float first = max((-(b) - half_), 0.0);
    last = (-(b) + half_);
    float hits = ((b * b) - (dot(from, from) - (inner * inner)));
    if ((hits > 0.0)) {
        float ground = (-(b) - sqrt(hits));
        if ((ground > 0.0)) {
            float _e52 = last;
            last = min(_e52, ground);
        }
    }
    float _e54 = last;
    float long_ = (max((_e54 - first), 0.0) / (2.0 * sqrt(max(((outer * outer) - (inner * inner)), 0.0001))));
    float _e67 = last;
    vec3 up = normalize((from + (way_1 * (0.5 * (first + _e67)))));
    vec3 sun = normalize(air.sun.xyz);
    float lit = smoothstep(-0.35, 0.25, dot(up, sun));
    float toward = pow(max(dot(way_1, sun), 0.0), 6.0);
    float k = clamp(long_, 0.0, 1.0);
    _fs2p_location0 = vec4(((((air.colour.xyz * (((k * k) * 1.4) + (k * 0.25))) * lit) * air.shell.y) + (((((vec3(1.0, 0.75, 0.5) * toward) * k) * lit) * 0.5) * air.shell.y)), 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if NEMI_HDR
struct Air {
    float4x4 model;
    float4 body;
    float4 shell;
    float4 colour;
    float4 sun;
};

struct S2_Frame {
    float4x4 view_projection;
    float4x4 sun_projection;
    float4x4 from_clip;
    float4 sun;
    float4 sun_colour;
    float4 sky;
    float4 ground;
    float4 fog;
    float4 eye;
    float4 shadow;
    float4 quality;
    float4 field;
    float4 field_height;
    float4 view;
    float4 screen_rays;
    float4x4 far_sun_projection;
    float4 far_sun;
};

struct AirCorner {
    float4 position [[position]];
    float3 place [[user(locn0)]];
};

inline __attribute__((always_inline)) float random(float3 p) {
    float3 q = fract(p * 0.3183099f + 0.1f) * 17.0f;
    return fract(q.x * q.y * q.z * (q.x + q.y + q.z));
}

inline __attribute__((always_inline)) float3 stars(float3 way, float scale, float share) {
    float3 q = way * scale;
    float3 cell = floor(q);
    if (random(cell) > share) {
        return float3(0.0f);
    }
    float3 star = cell + 0.5f + (float3(random(cell + 1.7f), random(cell + 3.1f), random(cell + 5.3f)) - 0.5f) * 0.7f;
    float bright = (1.0f - smoothstep(0.0f, 0.12f, length(q - star))) * (0.4f + 0.6f * random(cell + 9.0f));
    return mix(float3(0.75f, 0.82f, 1.0f), float3(1.0f, 0.85f, 0.7f), random(cell + 11.0f)) * bright;
}

inline __attribute__((always_inline)) float3 encode(float3 c) {
    {
        return max(c, float3(0.0f));
    }
}

inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    {
        return max(c, float3(0.0f));
    }
}

struct air_vertex_in {
    float3 at [[attribute(0)]];
};

vertex AirCorner vs_main(air_vertex_in in_ [[stage_in]], constant Air& air [[buffer(1)]], constant S2_Frame& frame [[buffer(2)]]) {
    float3 at = in_.at;
    float4 place = air.model * float4(at, 1.0f);
    return AirCorner{frame.view_projection * place, place.xyz};
}

fragment float4 fs_main(AirCorner corner [[stage_in]], constant Air& air [[buffer(1)]], constant S2_Frame& frame [[buffer(2)]]) {
    float3 way = normalize(corner.place - frame.eye.xyz);
    float3 from = frame.eye.xyz - air.body.xyz;
    float outer = air.shell.x;
    float inner = air.body.w;
    float b = dot(from, way);
    float inside = b * b - (dot(from, from) - outer * outer);
    if (inside <= 0.0f) {
        if (true) {
            discard_fragment();
            return float4(0.0f);
        }
    }
    float half_ = sqrt(max(inside, 0.0f));
    float first = max((-b) - half_, 0.0f);
    float last = (-b) + half_;
    float hits = b * b - (dot(from, from) - inner * inner);
    if (hits > 0.0f) {
        float ground = (-b) - sqrt(hits);
        if (ground > 0.0f) {
            last = min(last, ground);
        }
    }
    float long_ = max(last - first, 0.0f) / (2.0f * sqrt(max(outer * outer - inner * inner, 0.0001f)));
    float3 up = normalize(from + way * (0.5f * (first + last)));
    float3 sun = normalize(air.sun.xyz);
    float lit = smoothstep(-0.35f, 0.25f, dot(up, sun));
    float toward = powr(max(dot(way, sun), 0.0f), 6.0f);
    float k = clamp(long_, 0.0f, 1.0f);
    return float4(air.colour.xyz * (k * k * 1.4f + k * 0.25f) * lit * air.shell.y + float3(1.0f, 0.75f, 0.5f) * toward * k * lit * 0.5f * air.shell.y, 1.0f);
}
#else
struct Air {
    float4x4 model;
    float4 body;
    float4 shell;
    float4 colour;
    float4 sun;
};

struct S2_Frame {
    float4x4 view_projection;
    float4x4 sun_projection;
    float4x4 from_clip;
    float4 sun;
    float4 sun_colour;
    float4 sky;
    float4 ground;
    float4 fog;
    float4 eye;
    float4 shadow;
    float4 quality;
    float4 field;
    float4 field_height;
    float4 view;
    float4 screen_rays;
    float4x4 far_sun_projection;
    float4 far_sun;
};

struct AirCorner {
    float4 position [[position]];
    float3 place [[user(locn0)]];
};

inline __attribute__((always_inline)) float random(float3 p) {
    float3 q = fract(p * 0.3183099f + 0.1f) * 17.0f;
    return fract(q.x * q.y * q.z * (q.x + q.y + q.z));
}

inline __attribute__((always_inline)) float3 stars(float3 way, float scale, float share) {
    float3 q = way * scale;
    float3 cell = floor(q);
    if (random(cell) > share) {
        return float3(0.0f);
    }
    float3 star = cell + 0.5f + (float3(random(cell + 1.7f), random(cell + 3.1f), random(cell + 5.3f)) - 0.5f) * 0.7f;
    float bright = (1.0f - smoothstep(0.0f, 0.12f, length(q - star))) * (0.4f + 0.6f * random(cell + 9.0f));
    return mix(float3(0.75f, 0.82f, 1.0f), float3(1.0f, 0.85f, 0.7f), random(cell + 11.0f)) * bright;
}

inline __attribute__((always_inline)) float3 encode(float3 c) {
    return sqrt(c);
}

inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    if (map) {
        return clamp(c * (2.51f * c + 0.03f) / (c * (2.43f * c + 0.59f) + 0.14f), float3(0.0f), float3(1.0f));
    }
    return clamp(c, float3(0.0f), float3(1.0f));
}

struct air_vertex_in {
    float3 at [[attribute(0)]];
};

vertex AirCorner vs_main(air_vertex_in in_ [[stage_in]], constant Air& air [[buffer(1)]], constant S2_Frame& frame [[buffer(2)]]) {
    float3 at = in_.at;
    float4 place = air.model * float4(at, 1.0f);
    return AirCorner{frame.view_projection * place, place.xyz};
}

fragment float4 fs_main(AirCorner corner [[stage_in]], constant Air& air [[buffer(1)]], constant S2_Frame& frame [[buffer(2)]]) {
    float3 way = normalize(corner.place - frame.eye.xyz);
    float3 from = frame.eye.xyz - air.body.xyz;
    float outer = air.shell.x;
    float inner = air.body.w;
    float b = dot(from, way);
    float inside = b * b - (dot(from, from) - outer * outer);
    if (inside <= 0.0f) {
        if (true) {
            discard_fragment();
            return float4(0.0f);
        }
    }
    float half_ = sqrt(max(inside, 0.0f));
    float first = max((-b) - half_, 0.0f);
    float last = (-b) + half_;
    float hits = b * b - (dot(from, from) - inner * inner);
    if (hits > 0.0f) {
        float ground = (-b) - sqrt(hits);
        if (ground > 0.0f) {
            last = min(last, ground);
        }
    }
    float long_ = max(last - first, 0.0f) / (2.0f * sqrt(max(outer * outer - inner * inner, 0.0001f)));
    float3 up = normalize(from + way * (0.5f * (first + last)));
    float3 sun = normalize(air.sun.xyz);
    float lit = smoothstep(-0.35f, 0.25f, dot(up, sun));
    float toward = powr(max(dot(way, sun), 0.0f), 6.0f);
    float k = clamp(long_, 0.0f, 1.0f);
    return float4(air.colour.xyz * (k * k * 1.4f + k * 0.25f) * lit * air.shell.y + float3(1.0f, 0.75f, 0.5f) * toward * k * lit * 0.5f * air.shell.y, 1.0f);
}
#endif
)");

} // namespace air

} // namespace nemi::render::planet_sky
