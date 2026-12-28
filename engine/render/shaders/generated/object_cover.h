// Made by tools/fledge/shaders.py from object_cover.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::object_cover {

namespace plain {

inline constexpr const char* kVertex = R"(
struct Plain {
    mat4x4 matrix;
    vec4 params;
    vec4 lod;
};
struct Corner {
    vec4 position;
};
layout(std140) uniform U0 { Plain u0; };

layout(location = 0) in vec3 _p2vs_location0;

void main() {
    vec3 at = _p2vs_location0;
    mat4x4 _e3 = u0.matrix;
    Corner _tmp_return = Corner((_e3 * vec4(at, 1.0)));
    gl_Position = _tmp_return.position;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Plain {
    mat4x4 matrix;
    vec4 params;
    vec4 lod;
};
struct Corner {
    vec4 position;
};
layout(std140) uniform U0 { Plain u0; };

uniform highp sampler2D tex0;

layout(location = 0) out vec4 _fs2p_location0;

float pattern(vec2 pixel) {
    int x_1 = int(floor(pixel.x));
    int y = int(floor(pixel.y));
    return ((float(((((((x_1 ^ y) & 1) * 8) + ((y & 1) * 4)) + ((x_1 ^ y) & 2)) + ((y >> 1u) & 1))) + 0.5) / 16.0);
}

bool faded(vec2 pixel_1, vec4 lod) {
    if ((lod.z <= 0.5)) {
        return false;
    }
    if ((lod.y > 0.5)) {
        float _e9 = pattern(pixel_1);
        return (_e9 < lod.x);
    }
    float _e12 = pattern(pixel_1);
    return (_e12 >= lod.x);
}

bool hidden(vec4 at_4, vec4 params, highp sampler2D depth) {
    vec4 _e10 = textureLod(depth, vec2((at_4.xy / abs(params.xy))), 0.0);
    return (at_4.z > (_e10.x + 0.0015));
}

void main() {
    Corner corner = Corner(gl_FragCoord);
    bool local = false;
    Plain m = u0;
    bool _e6 = faded(corner.position.xy, m.lod);
    if (!(_e6)) {
        bool _e14 = hidden(corner.position, m.params, tex0);
        local = _e14;
    } else {
        local = true;
    }
    bool _e16 = local;
    if (_e16) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    _fs2p_location0 = vec4(m.params.z, 0.0, 0.0, 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Plain {
    float4x4 matrix_;
    float4 params;
    float4 lod;
};

struct Corner {
    float4 position [[position]];
};

struct plain_vertex_in {
    float3 at [[attribute(0)]];
};

vertex Corner vs_main(plain_vertex_in in_ [[stage_in]], constant Plain& m [[buffer(1)]]) {
    float3 at = in_.at;
    return Corner{m.matrix_ * float4(at, 1.0f)};
}

inline __attribute__((always_inline)) float pattern(float2 pixel) {
    int x = int(floor(pixel.x));
    int y = int(floor(pixel.y));
    return (float(((x ^ y) & 1) * 8 + (y & 1) * 4 + ((x ^ y) & 2) + ((y >> 1) & 1)) + 0.5f) / 16.0f;
}

inline __attribute__((always_inline)) bool faded(float2 pixel, float4 lod) {
    if (lod.z <= 0.5f) {
        return false;
    }
    if (lod.y > 0.5f) {
        return pattern(pixel) < lod.x;
    }
    return pattern(pixel) >= lod.x;
}

inline __attribute__((always_inline)) bool hidden(float4 at, float4 params, texture2d<float> depth, sampler depth_sampler) {
    return at.z > depth.sample(depth_sampler, at.xy / abs(params.xy), level(0.0f)).x + 0.0015f;
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Plain& m [[buffer(1)]], texture2d<float> depth [[texture(0)]], sampler depth_sampler [[sampler(0)]]) {
    if (faded(corner.position.xy, m.lod) || hidden(corner.position, m.params, depth, depth_sampler)) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    return float4(m.params.z, 0.0f, 0.0f, 1.0f);
}

)");

} // namespace plain

namespace cutout {

inline constexpr const char* kVertex = R"(
struct Cutout {
    mat4x4 matrix;
    vec4 params;
    vec4 lod;
    vec4 uv0_;
    vec4 uv1_;
    vec4 mask;
    mat4x4 world;
    vec4 reveal;
    vec4 axis;
};
struct Point {
    vec4 position;
    vec3 own;
    vec3 place;
    vec2 uv;
    float alpha;
};
layout(std140) uniform U0 { Cutout u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 2) in vec2 _p2vs_location2;
layout(location = 4) in vec4 _p2vs_location4;
smooth out vec3 _vs2fs_location0;
smooth out vec3 _vs2fs_location1;
smooth out vec2 _vs2fs_location2;
smooth out float _vs2fs_location3;

vec2 turned(vec2 uv_3, vec4 uv0_, vec4 uv1_) {
    vec2 q = (uv_3 * uv0_.zw);
    float c_1 = cos(uv1_.x);
    float s = sin(uv1_.x);
    return (vec2(((c_1 * q.x) + (s * q.y)), ((-(s) * q.x) + (c_1 * q.y))) + uv0_.xy);
}

void main() {
    vec3 at_1 = _p2vs_location0;
    vec2 uv = _p2vs_location2;
    vec4 paint = _p2vs_location4;
    Cutout m = u0;
    vec2 _e16 = turned(uv, m.uv0_, m.uv1_);
    Point _tmp_return = Point((m.matrix * vec4(at_1, 1.0)), at_1, (m.world * vec4(at_1, 1.0)).xyz, _e16, paint.w);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.own;
    _vs2fs_location1 = _tmp_return.place;
    _vs2fs_location2 = _tmp_return.uv;
    _vs2fs_location3 = _tmp_return.alpha;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Cutout {
    mat4x4 matrix;
    vec4 params;
    vec4 lod;
    vec4 uv0_;
    vec4 uv1_;
    vec4 mask;
    mat4x4 world;
    vec4 reveal;
    vec4 axis;
};
struct Point {
    vec4 position;
    vec3 own;
    vec3 place;
    vec2 uv;
    float alpha;
};
struct S2_Cover {
    vec4 lod;
    vec4 uv0_;
    vec4 uv1_;
    vec4 mask;
    vec4 reveal;
    vec4 axis;
};
layout(std140) uniform U0 { Cutout u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

smooth in vec3 _vs2fs_location0;
smooth in vec3 _vs2fs_location1;
smooth in vec2 _vs2fs_location2;
smooth in float _vs2fs_location3;
layout(location = 0) out vec4 _fs2p_location0;

float pattern(vec2 pixel) {
    int x_1 = int(floor(pixel.x));
    int y = int(floor(pixel.y));
    return ((float(((((((x_1 ^ y) & 1) * 8) + ((y & 1) * 4)) + ((x_1 ^ y) & 2)) + ((y >> 1u) & 1))) + 0.5) / 16.0);
}

bool faded(vec2 pixel_1, vec4 lod) {
    if ((lod.z <= 0.5)) {
        return false;
    }
    if ((lod.y > 0.5)) {
        float _e9 = pattern(pixel_1);
        return (_e9 < lod.x);
    }
    float _e12 = pattern(pixel_1);
    return (_e12 >= lod.x);
}

bool hidden(vec4 at_4, vec4 params, highp sampler2D depth) {
    vec4 _e10 = textureLod(depth, vec2((at_4.xy / abs(params.xy))), 0.0);
    return (at_4.z > (_e10.x + 0.0015));
}

bool aperture(vec2 pixel_2, vec3 place, vec4 reveal, vec4 axis) {
    if ((reveal.w <= 0.0)) {
        return false;
    }
    vec3 delta = (place - reveal.xyz);
    float z = dot(delta, axis.xyz);
    float radius = (reveal.w * max(0.01, (1.0 - (z * axis.w))));
    float radial = length((delta - (axis.xyz * z)));
    float _e33 = pattern(pixel_2);
    return (((1.0 - smoothstep((radius * 0.48), radius, radial)) * smoothstep(0.04, 0.24, z)) > _e33);
}

float hash(vec3 at_5) {
    vec3 p_3 = (fract(((at_5 * 0.3183099) + vec3(0.1))) * 17.0);
    return fract((((p_3.x * p_3.y) * p_3.z) * ((p_3.x + p_3.y) + p_3.z)));
}

float noise(vec3 x) {
    vec3 i_1 = floor(x);
    vec3 g = fract(x);
    vec3 f = ((g * g) * (vec3(3.0) - (2.0 * g)));
    float _e10 = hash(i_1);
    float _e16 = hash((i_1 + vec3(1.0, 0.0, 0.0)));
    float _e24 = hash((i_1 + vec3(0.0, 1.0, 0.0)));
    float _e30 = hash((i_1 + vec3(1.0, 1.0, 0.0)));
    float _e40 = hash((i_1 + vec3(0.0, 0.0, 1.0)));
    float _e46 = hash((i_1 + vec3(1.0, 0.0, 1.0)));
    float _e54 = hash((i_1 + vec3(0.0, 1.0, 1.0)));
    float _e60 = hash((i_1 + vec3(1.0, 1.0, 1.0)));
    return mix(mix(mix(_e10, _e16, f.x), mix(_e24, _e30, f.x), f.y), mix(mix(_e40, _e46, f.x), mix(_e54, _e60, f.x), f.y), f.z);
}

bool left_out(vec2 pixel_3, vec3 own_2, vec3 place_1, float alpha, float base, S2_Cover c) {
    bool local_1 = false;
    bool _e7 = faded(pixel_3, c.lod);
    if (!(_e7)) {
        bool _e13 = aperture(pixel_3, place_1, c.reveal, c.axis);
        local_1 = _e13;
    } else {
        local_1 = true;
    }
    bool _e15 = local_1;
    if (_e15) {
        return true;
    }
    if ((c.mask.w > 0.0)) {
        float _e23 = noise((own_2 * 7.0));
        float _e28 = noise((own_2 * 19.0));
        if ((((_e23 * 0.7) + (_e28 * 0.3)) < c.mask.w)) {
            return true;
        }
    }
    if ((c.mask.z < 0.0)) {
        return false;
    }
    return (((base * c.mask.x) * ((c.mask.y > 0.5) ? alpha : 1.0)) < c.mask.z);
}

void main() {
    Point point = Point(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3);
    Cutout m = u0;
    S2_Cover cover = S2_Cover(m.lod, m.uv0_, m.uv1_, m.mask, m.reveal, m.axis);
    vec4 _e13 = texture(tex1, vec2(point.uv));
    float alpha_1 = _e13.w;
    bool _e20 = left_out(point.position.xy, point.own, point.place, point.alpha, alpha_1, cover);
    if (_e20) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    bool _e28 = hidden(point.position, m.params, tex0);
    if (_e28) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    _fs2p_location0 = vec4(m.params.z, 0.0, 0.0, 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Cutout {
    float4x4 matrix_;
    float4 params;
    float4 lod;
    float4 uv0;
    float4 uv1;
    float4 mask;
    float4x4 world;
    float4 reveal;
    float4 axis;
};

struct Point {
    float4 position [[position]];
    float3 own [[user(locn0)]];
    float3 place [[user(locn1)]];
    float2 uv [[user(locn2)]];
    float alpha [[user(locn3)]];
};

struct S2_Cover {
    float4 lod;
    float4 uv0;
    float4 uv1;
    float4 mask;
    float4 reveal;
    float4 axis;
};

inline __attribute__((always_inline)) float pattern(float2 pixel) {
    int x = int(floor(pixel.x));
    int y = int(floor(pixel.y));
    return (float(((x ^ y) & 1) * 8 + (y & 1) * 4 + ((x ^ y) & 2) + ((y >> 1) & 1)) + 0.5f) / 16.0f;
}

inline __attribute__((always_inline)) bool faded(float2 pixel, float4 lod) {
    if (lod.z <= 0.5f) {
        return false;
    }
    if (lod.y > 0.5f) {
        return pattern(pixel) < lod.x;
    }
    return pattern(pixel) >= lod.x;
}

inline __attribute__((always_inline)) bool hidden(float4 at, float4 params, texture2d<float> depth, sampler depth_sampler) {
    return at.z > depth.sample(depth_sampler, at.xy / abs(params.xy), level(0.0f)).x + 0.0015f;
}

inline __attribute__((always_inline)) float2 turned(float2 uv, float4 uv0, float4 uv1) {
    float2 q = uv * uv0.zw;
    float c = cos(uv1.x);
    float s = sin(uv1.x);
    return float2(c * q.x + s * q.y, (-s) * q.x + c * q.y) + uv0.xy;
}

struct cutout_vertex_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(2)]];
    float4 paint [[attribute(4)]];
};

vertex Point vs_main(cutout_vertex_in in_ [[stage_in]], constant Cutout& m [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    float4 paint = in_.paint;
    return Point{m.matrix_ * float4(at, 1.0f), at, (m.world * float4(at, 1.0f)).xyz, turned(uv, m.uv0, m.uv1), paint.w};
}

inline __attribute__((always_inline)) bool aperture(float2 pixel, float3 place, float4 reveal, float4 axis) {
    if (reveal.w <= 0.0f) {
        return false;
    }
    float3 delta = place - reveal.xyz;
    float z = dot(delta, axis.xyz);
    float radius = reveal.w * max(0.01f, 1.0f - z * axis.w);
    float radial = length(delta - axis.xyz * z);
    return (1.0f - smoothstep(radius * 0.48f, radius, radial)) * smoothstep(0.04f, 0.24f, z) > pattern(pixel);
}

inline __attribute__((always_inline)) float hash(float3 at) {
    float3 p = fract(at * 0.3183099f + 0.1f) * 17.0f;
    return fract(p.x * p.y * p.z * (p.x + p.y + p.z));
}

inline __attribute__((always_inline)) float noise(float3 x) {
    float3 i = floor(x);
    float3 g = fract(x);
    float3 f = g * g * (3.0f - 2.0f * g);
    return mix(mix(mix(hash(i), hash(i + float3(1.0f, 0.0f, 0.0f)), f.x), mix(hash(i + float3(0.0f, 1.0f, 0.0f)), hash(i + float3(1.0f, 1.0f, 0.0f)), f.x), f.y), mix(mix(hash(i + float3(0.0f, 0.0f, 1.0f)), hash(i + float3(1.0f, 0.0f, 1.0f)), f.x), mix(hash(i + float3(0.0f, 1.0f, 1.0f)), hash(i + float3(1.0f, 1.0f, 1.0f)), f.x), f.y), f.z);
}

inline __attribute__((always_inline)) float dust(float3 place) {
    return noise(place * 7.0f) * 0.7f + noise(place * 19.0f) * 0.3f;
}

inline __attribute__((always_inline)) bool left_out(float2 pixel, float3 own, float3 place, float alpha, float base, S2_Cover c) {
    if (faded(pixel, c.lod) || aperture(pixel, place, c.reveal, c.axis)) {
        return true;
    }
    if (c.mask.w > 0.0f) {
        if (dust(own) < c.mask.w) {
            return true;
        }
    }
    if (c.mask.z < 0.0f) {
        return false;
    }
    return base * c.mask.x * select(1.0f, alpha, c.mask.y > 0.5f) < c.mask.z;
}

fragment float4 fs_main(Point point [[stage_in]], constant Cutout& m [[buffer(1)]], texture2d<float> depth [[texture(0)]], sampler depth_sampler [[sampler(0)]], texture2d<float> base [[texture(1)]], sampler base_sampler [[sampler(1)]]) {
    S2_Cover cover = S2_Cover{m.lod, m.uv0, m.uv1, m.mask, m.reveal, m.axis};
    float alpha = base.sample(base_sampler, point.uv).w;
    if (left_out(point.position.xy, point.own, point.place, point.alpha, alpha, cover)) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    if (hidden(point.position, m.params, depth, depth_sampler)) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    return float4(m.params.z, 0.0f, 0.0f, 1.0f);
}

)");

} // namespace cutout

namespace posed {

inline constexpr const char* kVertex = R"(
struct S1_Bones {
    vec4 x;
    vec4 y;
    vec4 z;
};
struct Motion {
    mat4x4 now;
    mat4x4 before;
    vec4 params;
};
struct Moving {
    vec4 position;
    vec3 own;
    vec2 uv;
    float alpha;
};
layout(std140) uniform U0 { Motion u0; };

layout(std140) uniform U3 { vec4 u3[240]; };

layout(std140) uniform U5 { vec4 u5[6]; };

uniform highp sampler2D tex8;

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 2) in vec2 _p2vs_location2;
layout(location = 4) in vec4 _p2vs_location4;
layout(location = 5) in vec4 _p2vs_location5;
layout(location = 6) in vec4 _p2vs_location6;
smooth out vec3 _vs2fs_location0;
smooth out vec2 _vs2fs_location1;
smooth out float _vs2fs_location2;

float part(vec4 v, int i) {
    if ((i == 0)) {
        return v.x;
    }
    if ((i == 1)) {
        return v.y;
    }
    if ((i == 2)) {
        return v.z;
    }
    return v.w;
}

vec3 posed(vec3 p, S1_Bones bones) {
    return vec3(dot(bones.x, vec4(p, 1.0)), dot(bones.y, vec4(p, 1.0)), dot(bones.z, vec4(p, 1.0)));
}

vec4 shares(vec4 weights_2) {
    return (weights_2 / vec4(max(dot(weights_2, vec4(1.0)), 1e-5)));
}

S1_Bones bones_of_buf0_(vec4 joints_2, vec4 weights_3) {
    S1_Bones b = S1_Bones(vec4(0.0), vec4(0.0), vec4(0.0));
    int k = 0;
    vec4 _e10 = shares(weights_3);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e56 = k;
            k = (_e56 + 1);
        }
        loop_init = false;
        int _e14 = k;
        if ((_e14 < 4)) {
        } else {
            break;
        }
        {
            int _e16 = k;
            float _e17 = part(_e10, _e16);
            if ((_e17 > 0.0)) {
                int _e20 = k;
                float _e21 = part(joints_2, _e20);
                int at_6 = (int((_e21 + 0.5)) * 3);
                vec4 _e29 = b.x;
                vec4 _e32 = u3[at_6];
                b.x = (_e29 + (_e32 * _e17));
                vec4 _e37 = b.y;
                vec4 _e42 = u3[(at_6 + 1)];
                b.y = (_e37 + (_e42 * _e17));
                vec4 _e47 = b.z;
                vec4 _e52 = u3[(at_6 + 2)];
                b.z = (_e47 + (_e52 * _e17));
            }
        }
    }
    S1_Bones _e58 = b;
    return _e58;
}

vec3 mixed_buf1_(vec3 p_1, int vertex, int first, vec4 info, int wide, highp sampler2D targets) {
    vec3 moved = vec3(0.0);
    int k_1 = 0;
    moved = p_1;
    int own_3 = (vertex - int(info.y));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e52 = k_1;
            k_1 = (_e52 + 1);
        }
        loop_init_1 = false;
        int _e13 = k_1;
        if ((_e13 < 8)) {
        } else {
            break;
        }
        {
            int _e15 = k_1;
            if ((_e15 >= int(info.w))) {
                break;
            }
            int _e20 = k_1;
            vec4 _e25 = u5[(first + (_e20 / 4))];
            int _e26 = k_1;
            float _e29 = part(_e25, (_e26 - 4 * (_e26 / 4)));
            if ((_e29 != 0.0)) {
                int _e34 = k_1;
                int index_4_ = (int(info.x) + (((_e34 * int(info.z)) + own_3) * 2));
                vec3 _e42 = moved;
                vec4 _e47 = texelFetch(targets, ivec2((index_4_ - wide * (index_4_ / wide)), (index_4_ / wide)), 0);
                moved = (_e42 + (_e29 * _e47.xyz));
            }
        }
    }
    vec3 _e54 = moved;
    return _e54;
}

void main() {
    vec3 at_2 = _p2vs_location0;
    vec2 uv_1 = _p2vs_location2;
    vec4 paint_1 = _p2vs_location4;
    vec4 joints = _p2vs_location5;
    vec4 weights = _p2vs_location6;
    uint index_in = uint(gl_VertexID);
    vec3 own = vec3(0.0);
    int index = int(index_in);
    Motion m = u0;
    own = at_2;
    if ((m.params.w > 0.5)) {
        vec4 _e17 = u5[4];
        float _e21 = u5[5].x;
        vec3 _e26 = mixed_buf1_(at_2, index, 0, _e17, max(int(_e21), 1), tex8);
        own = _e26;
    }
    if ((m.params.z > 0.5)) {
        vec3 _e31 = own;
        S1_Bones _e32 = bones_of_buf0_(joints, weights);
        vec3 _e33 = posed(_e31, _e32);
        own = _e33;
    }
    vec3 _e35 = own;
    vec3 _e39 = own;
    Moving _tmp_return = Moving((m.now * vec4(_e35, 1.0)), _e39, uv_1, paint_1.w);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.own;
    _vs2fs_location1 = _tmp_return.uv;
    _vs2fs_location2 = _tmp_return.alpha;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct S2_Cover {
    vec4 lod;
    vec4 uv0_;
    vec4 uv1_;
    vec4 mask;
    vec4 reveal;
    vec4 axis;
};
struct Motion {
    mat4x4 now;
    mat4x4 before;
    vec4 params;
};
struct Moving {
    vec4 position;
    vec3 own;
    vec2 uv;
    float alpha;
};
struct Surface {
    vec4 lod;
    vec4 uv0_;
    vec4 uv1_;
    vec4 mask;
    mat4x4 world;
    vec4 reveal;
    vec4 axis;
};
layout(std140) uniform U0 { Motion u0; };

layout(std140) uniform U1 { Surface u1; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

smooth in vec3 _vs2fs_location0;
smooth in vec2 _vs2fs_location1;
smooth in float _vs2fs_location2;
layout(location = 0) out vec4 _fs2p_location0;

float pattern(vec2 pixel) {
    int x_1 = int(floor(pixel.x));
    int y = int(floor(pixel.y));
    return ((float(((((((x_1 ^ y) & 1) * 8) + ((y & 1) * 4)) + ((x_1 ^ y) & 2)) + ((y >> 1u) & 1))) + 0.5) / 16.0);
}

bool faded(vec2 pixel_1, vec4 lod) {
    if ((lod.z <= 0.5)) {
        return false;
    }
    if ((lod.y > 0.5)) {
        float _e9 = pattern(pixel_1);
        return (_e9 < lod.x);
    }
    float _e12 = pattern(pixel_1);
    return (_e12 >= lod.x);
}

bool hidden(vec4 at_4, vec4 params, highp sampler2D depth) {
    vec4 _e10 = textureLod(depth, vec2((at_4.xy / abs(params.xy))), 0.0);
    return (at_4.z > (_e10.x + 0.0015));
}

vec2 turned(vec2 uv_3, vec4 uv0_, vec4 uv1_) {
    vec2 q = (uv_3 * uv0_.zw);
    float c_1 = cos(uv1_.x);
    float s = sin(uv1_.x);
    return (vec2(((c_1 * q.x) + (s * q.y)), ((-(s) * q.x) + (c_1 * q.y))) + uv0_.xy);
}

bool aperture(vec2 pixel_2, vec3 place, vec4 reveal, vec4 axis) {
    if ((reveal.w <= 0.0)) {
        return false;
    }
    vec3 delta = (place - reveal.xyz);
    float z = dot(delta, axis.xyz);
    float radius = (reveal.w * max(0.01, (1.0 - (z * axis.w))));
    float radial = length((delta - (axis.xyz * z)));
    float _e33 = pattern(pixel_2);
    return (((1.0 - smoothstep((radius * 0.48), radius, radial)) * smoothstep(0.04, 0.24, z)) > _e33);
}

float hash(vec3 at_5) {
    vec3 p_3 = (fract(((at_5 * 0.3183099) + vec3(0.1))) * 17.0);
    return fract((((p_3.x * p_3.y) * p_3.z) * ((p_3.x + p_3.y) + p_3.z)));
}

float noise(vec3 x) {
    vec3 i_1 = floor(x);
    vec3 g = fract(x);
    vec3 f = ((g * g) * (vec3(3.0) - (2.0 * g)));
    float _e10 = hash(i_1);
    float _e16 = hash((i_1 + vec3(1.0, 0.0, 0.0)));
    float _e24 = hash((i_1 + vec3(0.0, 1.0, 0.0)));
    float _e30 = hash((i_1 + vec3(1.0, 1.0, 0.0)));
    float _e40 = hash((i_1 + vec3(0.0, 0.0, 1.0)));
    float _e46 = hash((i_1 + vec3(1.0, 0.0, 1.0)));
    float _e54 = hash((i_1 + vec3(0.0, 1.0, 1.0)));
    float _e60 = hash((i_1 + vec3(1.0, 1.0, 1.0)));
    return mix(mix(mix(_e10, _e16, f.x), mix(_e24, _e30, f.x), f.y), mix(mix(_e40, _e46, f.x), mix(_e54, _e60, f.x), f.y), f.z);
}

bool left_out(vec2 pixel_3, vec3 own_2, vec3 place_1, float alpha, float base, S2_Cover c) {
    bool local_1 = false;
    bool _e7 = faded(pixel_3, c.lod);
    if (!(_e7)) {
        bool _e13 = aperture(pixel_3, place_1, c.reveal, c.axis);
        local_1 = _e13;
    } else {
        local_1 = true;
    }
    bool _e15 = local_1;
    if (_e15) {
        return true;
    }
    if ((c.mask.w > 0.0)) {
        float _e23 = noise((own_2 * 7.0));
        float _e28 = noise((own_2 * 19.0));
        if ((((_e23 * 0.7) + (_e28 * 0.3)) < c.mask.w)) {
            return true;
        }
    }
    if ((c.mask.z < 0.0)) {
        return false;
    }
    return (((base * c.mask.x) * ((c.mask.y > 0.5) ? alpha : 1.0)) < c.mask.z);
}

void main() {
    Moving point_1 = Moving(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2);
    Surface s_1 = u1;
    S2_Cover cover = S2_Cover(s_1.lod, s_1.uv0_, s_1.uv1_, s_1.mask, s_1.reveal, s_1.axis);
    vec2 _e15 = turned(point_1.uv, s_1.uv0_, s_1.uv1_);
    vec4 _e16 = texture(tex1, vec2(_e15));
    float alpha_1 = _e16.w;
    vec3 place_2 = (s_1.world * vec4(point_1.own, 1.0)).xyz;
    bool _e28 = left_out(point_1.position.xy, point_1.own, place_2, point_1.alpha, alpha_1, cover);
    if (_e28) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    vec4 _e35 = u0.params;
    bool _e38 = hidden(point_1.position, _e35, tex0);
    if (_e38) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    _fs2p_location0 = vec4(1.0, 0.0, 0.0, 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S2_Cover {
    float4 lod;
    float4 uv0;
    float4 uv1;
    float4 mask;
    float4 reveal;
    float4 axis;
};

struct S1_Bones {
    float4 x;
    float4 y;
    float4 z;
};

struct Motion {
    float4x4 now;
    float4x4 before;
    float4 params;
};

struct Moving {
    float4 position [[position]];
    float3 own [[user(locn0)]];
    float2 uv [[user(locn1)]];
    float alpha [[user(locn2)]];
};

struct Surface {
    float4 lod;
    float4 uv0;
    float4 uv1;
    float4 mask;
    float4x4 world;
    float4 reveal;
    float4 axis;
};

inline __attribute__((always_inline)) float pattern(float2 pixel) {
    int x = int(floor(pixel.x));
    int y = int(floor(pixel.y));
    return (float(((x ^ y) & 1) * 8 + (y & 1) * 4 + ((x ^ y) & 2) + ((y >> 1) & 1)) + 0.5f) / 16.0f;
}

inline __attribute__((always_inline)) bool faded(float2 pixel, float4 lod) {
    if (lod.z <= 0.5f) {
        return false;
    }
    if (lod.y > 0.5f) {
        return pattern(pixel) < lod.x;
    }
    return pattern(pixel) >= lod.x;
}

inline __attribute__((always_inline)) bool hidden(float4 at, float4 params, texture2d<float> depth, sampler depth_sampler) {
    return at.z > depth.sample(depth_sampler, at.xy / abs(params.xy), level(0.0f)).x + 0.0015f;
}

inline __attribute__((always_inline)) float2 turned(float2 uv, float4 uv0, float4 uv1) {
    float2 q = uv * uv0.zw;
    float c = cos(uv1.x);
    float s = sin(uv1.x);
    return float2(c * q.x + s * q.y, (-s) * q.x + c * q.y) + uv0.xy;
}

inline __attribute__((always_inline)) bool aperture(float2 pixel, float3 place, float4 reveal, float4 axis) {
    if (reveal.w <= 0.0f) {
        return false;
    }
    float3 delta = place - reveal.xyz;
    float z = dot(delta, axis.xyz);
    float radius = reveal.w * max(0.01f, 1.0f - z * axis.w);
    float radial = length(delta - axis.xyz * z);
    return (1.0f - smoothstep(radius * 0.48f, radius, radial)) * smoothstep(0.04f, 0.24f, z) > pattern(pixel);
}

inline __attribute__((always_inline)) float hash(float3 at) {
    float3 p = fract(at * 0.3183099f + 0.1f) * 17.0f;
    return fract(p.x * p.y * p.z * (p.x + p.y + p.z));
}

inline __attribute__((always_inline)) float noise(float3 x) {
    float3 i = floor(x);
    float3 g = fract(x);
    float3 f = g * g * (3.0f - 2.0f * g);
    return mix(mix(mix(hash(i), hash(i + float3(1.0f, 0.0f, 0.0f)), f.x), mix(hash(i + float3(0.0f, 1.0f, 0.0f)), hash(i + float3(1.0f, 1.0f, 0.0f)), f.x), f.y), mix(mix(hash(i + float3(0.0f, 0.0f, 1.0f)), hash(i + float3(1.0f, 0.0f, 1.0f)), f.x), mix(hash(i + float3(0.0f, 1.0f, 1.0f)), hash(i + float3(1.0f, 1.0f, 1.0f)), f.x), f.y), f.z);
}

inline __attribute__((always_inline)) float dust(float3 place) {
    return noise(place * 7.0f) * 0.7f + noise(place * 19.0f) * 0.3f;
}

inline __attribute__((always_inline)) bool left_out(float2 pixel, float3 own, float3 place, float alpha, float base, S2_Cover c) {
    if (faded(pixel, c.lod) || aperture(pixel, place, c.reveal, c.axis)) {
        return true;
    }
    if (c.mask.w > 0.0f) {
        if (dust(own) < c.mask.w) {
            return true;
        }
    }
    if (c.mask.z < 0.0f) {
        return false;
    }
    return base * c.mask.x * select(1.0f, alpha, c.mask.y > 0.5f) < c.mask.z;
}

inline __attribute__((always_inline)) float part(float4 v, int i) {
    if (i == 0) {
        return v.x;
    }
    if (i == 1) {
        return v.y;
    }
    if (i == 2) {
        return v.z;
    }
    return v.w;
}

inline __attribute__((always_inline)) int2 cell(int index, int wide) {
    return int2(index % wide, index / wide);
}

inline __attribute__((always_inline)) float3 posed(float3 p, S1_Bones bones) {
    return float3(dot(bones.x, float4(p, 1.0f)), dot(bones.y, float4(p, 1.0f)), dot(bones.z, float4(p, 1.0f)));
}

inline __attribute__((always_inline)) float4 shares(float4 weights) {
    return weights / max(dot(weights, float4(1.0f)), 1e-5f);
}

inline __attribute__((always_inline)) S1_Bones bones_of_buf0(float4 joints, float4 weights, constant float4* rows) {
    S1_Bones b = S1_Bones{float4(0.0f), float4(0.0f), float4(0.0f)};
    float4 share = shares(weights);
    for (int k = 0, k_end1 = 4; k < k_end1; k++) {
        float w = part(share, k);
        if (w > 0.0f) {
            int at = int(part(joints, k) + 0.5f) * 3;
            b.x = b.x + rows[at] * w;
            b.y = b.y + rows[at + 1] * w;
            b.z = b.z + rows[at + 2] * w;
        }
    }
    return b;
}

inline __attribute__((always_inline)) float3 mixed_buf1(float3 p, int vertex_, constant float4* rows, int first, float4 info, int wide, texture2d<float> targets) {
    float3 moved = p;
    int own = vertex_ - int(info.y);
    for (int k = 0, k_end2 = 8; k < k_end2; k++) {
        if (k >= int(info.w)) {
            break;
        }
        float weight = part(rows[first + k / 4], k % 4);
        if (weight != 0.0f) {
            moved = moved + weight * targets.read(uint2(cell(int(info.x) + (k * int(info.z) + own) * 2, wide))).xyz;
        }
    }
    return moved;
}

struct posed_vertex_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(2)]];
    float4 paint [[attribute(4)]];
    uchar4 joints [[attribute(5)]];
    float4 weights [[attribute(6)]];
};

vertex Moving vs_main(posed_vertex_in in_ [[stage_in]], uint index_in [[vertex_id]], constant Motion& m [[buffer(1)]], constant float4* joints_now [[buffer(4)]], constant float4* morphs [[buffer(6)]], texture2d<float> targets [[texture(8)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    float4 paint = in_.paint;
    float4 joints = float4(in_.joints);
    float4 weights = in_.weights;
    int index = int(index_in);
    float3 own = at;
    if (m.params.w > 0.5f) {
        own = mixed_buf1(at, index, morphs, 0, morphs[4], max(int(morphs[5].x), 1), targets);
    }
    if (m.params.z > 0.5f) {
        own = posed(own, bones_of_buf0(joints, weights, joints_now));
    }
    return Moving{m.now * float4(own, 1.0f), own, uv, paint.w};
}

fragment float4 fs_main(Moving point [[stage_in]], constant Motion& m [[buffer(1)]], constant Surface& s [[buffer(2)]], texture2d<float> depth [[texture(0)]], sampler depth_sampler [[sampler(0)]], texture2d<float> base [[texture(1)]], sampler base_sampler [[sampler(1)]]) {
    S2_Cover cover = S2_Cover{s.lod, s.uv0, s.uv1, s.mask, s.reveal, s.axis};
    float alpha = base.sample(base_sampler, turned(point.uv, s.uv0, s.uv1)).w;
    float3 place = (s.world * float4(point.own, 1.0f)).xyz;
    if (left_out(point.position.xy, point.own, place, point.alpha, alpha, cover)) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    if (hidden(point.position, m.params, depth, depth_sampler)) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    return float4(1.0f, 0.0f, 0.0f, 1.0f);
}
)");

} // namespace posed

namespace clip {

inline constexpr const char* kVertex = R"(
struct S1_Bones {
    vec4 x;
    vec4 y;
    vec4 z;
};
struct Motion {
    mat4x4 now;
    mat4x4 before;
    vec4 params;
};
struct Moving {
    vec4 position;
    vec3 own;
    vec2 uv;
    float alpha;
};
layout(std140) uniform U0 { Motion u0; };

layout(std140) uniform U3 { vec4 u3[20]; };

layout(std140) uniform U4 { vec4 u4[2]; };

layout(std140) uniform U5 { vec4 u5[6]; };

uniform highp sampler2D tex7;

uniform highp sampler2D tex8;

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 2) in vec2 _p2vs_location2;
layout(location = 4) in vec4 _p2vs_location4;
layout(location = 5) in vec4 _p2vs_location5;
layout(location = 6) in vec4 _p2vs_location6;
smooth out vec3 _vs2fs_location0;
smooth out vec2 _vs2fs_location1;
smooth out float _vs2fs_location2;

float part(vec4 v, int i) {
    if ((i == 0)) {
        return v.x;
    }
    if ((i == 1)) {
        return v.y;
    }
    if ((i == 2)) {
        return v.z;
    }
    return v.w;
}

vec3 posed(vec3 p, S1_Bones bones) {
    return vec3(dot(bones.x, vec4(p, 1.0)), dot(bones.y, vec4(p, 1.0)), dot(bones.z, vec4(p, 1.0)));
}

vec4 shares(vec4 weights_2) {
    return (weights_2 / vec4(max(dot(weights_2, vec4(1.0)), 1e-5)));
}

vec4 clip_row(highp sampler2D clips, int column, vec4 when) {
    vec4 _e9 = texelFetch(clips, ivec2(column, int((when.x + 0.5))), 0);
    vec4 _e16 = texelFetch(clips, ivec2(column, int((when.y + 0.5))), 0);
    return mix(_e9, _e16, when.z);
}

S1_Bones bones_of_clip_buf0_(vec4 joints_3, vec4 weights_4, highp sampler2D clips_1, vec4 when_1) {
    S1_Bones b_1 = S1_Bones(vec4(0.0), vec4(0.0), vec4(0.0));
    int k_2 = 0;
    vec4 _e12 = shares(weights_4);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e63 = k_2;
            k_2 = (_e63 + 1);
        }
        loop_init = false;
        int _e16 = k_2;
        if ((_e16 < 4)) {
        } else {
            break;
        }
        {
            int _e18 = k_2;
            float _e19 = part(_e12, _e18);
            if ((_e19 > 0.0)) {
                int _e22 = k_2;
                float _e23 = part(joints_3, _e22);
                int slot = int((_e23 + 0.5));
                vec4 _e31 = u3[(slot / 4)];
                float _e34 = part(_e31, (slot - 4 * (slot / 4)));
                int at_6 = (int((_e34 + 0.5)) * 3);
                vec4 _e42 = b_1.x;
                vec4 _e43 = clip_row(clips_1, at_6, when_1);
                b_1.x = (_e42 + (_e43 * _e19));
                vec4 _e48 = b_1.y;
                vec4 _e51 = clip_row(clips_1, (at_6 + 1), when_1);
                b_1.y = (_e48 + (_e51 * _e19));
                vec4 _e56 = b_1.z;
                vec4 _e59 = clip_row(clips_1, (at_6 + 2), when_1);
                b_1.z = (_e56 + (_e59 * _e19));
            }
        }
    }
    S1_Bones _e65 = b_1;
    return _e65;
}

vec3 mixed_buf1_res(vec3 p_2, int vertex_1, int first_1, vec4 info_1, int wide_1, highp sampler2D targets_1) {
    vec3 moved_1 = vec3(0.0);
    int k_3 = 0;
    moved_1 = p_2;
    int own_3 = (vertex_1 - int(info_1.y));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e52 = k_3;
            k_3 = (_e52 + 1);
        }
        loop_init_1 = false;
        int _e13 = k_3;
        if ((_e13 < 8)) {
        } else {
            break;
        }
        {
            int _e15 = k_3;
            if ((_e15 >= int(info_1.w))) {
                break;
            }
            int _e20 = k_3;
            vec4 _e25 = u5[(first_1 + (_e20 / 4))];
            int _e26 = k_3;
            float _e29 = part(_e25, (_e26 - 4 * (_e26 / 4)));
            if ((_e29 != 0.0)) {
                int _e34 = k_3;
                int index_8_ = (int(info_1.x) + (((_e34 * int(info_1.z)) + own_3) * 2));
                vec3 _e42 = moved_1;
                vec4 _e47 = texelFetch(targets_1, ivec2((index_8_ - wide_1 * (index_8_ / wide_1)), (index_8_ / wide_1)), 0);
                moved_1 = (_e42 + (_e29 * _e47.xyz));
            }
        }
    }
    vec3 _e54 = moved_1;
    return _e54;
}

void main() {
    vec3 at_3 = _p2vs_location0;
    vec2 uv_2 = _p2vs_location2;
    vec4 paint_2 = _p2vs_location4;
    vec4 joints_1 = _p2vs_location5;
    vec4 weights_1 = _p2vs_location6;
    uint index_in_1 = uint(gl_VertexID);
    vec3 own_1 = vec3(0.0);
    int index = int(index_in_1);
    Motion m = u0;
    own_1 = at_3;
    if ((m.params.z > 0.5)) {
        vec4 _e17 = u5[4];
        float _e21 = u5[5].x;
        vec3 _e26 = mixed_buf1_res(at_3, index, 0, _e17, max(int(_e21), 1), tex8);
        own_1 = _e26;
    }
    vec3 _e27 = own_1;
    vec4 _e31 = u4[0];
    S1_Bones _e32 = bones_of_clip_buf0_(joints_1, weights_1, tex7, _e31);
    vec3 _e33 = posed(_e27, _e32);
    own_1 = _e33;
    vec3 _e35 = own_1;
    vec3 _e39 = own_1;
    Moving _tmp_return = Moving((m.now * vec4(_e35, 1.0)), _e39, uv_2, paint_2.w);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.own;
    _vs2fs_location1 = _tmp_return.uv;
    _vs2fs_location2 = _tmp_return.alpha;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct S2_Cover {
    vec4 lod;
    vec4 uv0_;
    vec4 uv1_;
    vec4 mask;
    vec4 reveal;
    vec4 axis;
};
struct Motion {
    mat4x4 now;
    mat4x4 before;
    vec4 params;
};
struct Moving {
    vec4 position;
    vec3 own;
    vec2 uv;
    float alpha;
};
struct Surface {
    vec4 lod;
    vec4 uv0_;
    vec4 uv1_;
    vec4 mask;
    mat4x4 world;
    vec4 reveal;
    vec4 axis;
};
layout(std140) uniform U0 { Motion u0; };

layout(std140) uniform U1 { Surface u1; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

smooth in vec3 _vs2fs_location0;
smooth in vec2 _vs2fs_location1;
smooth in float _vs2fs_location2;
layout(location = 0) out vec4 _fs2p_location0;

float pattern(vec2 pixel) {
    int x_1 = int(floor(pixel.x));
    int y = int(floor(pixel.y));
    return ((float(((((((x_1 ^ y) & 1) * 8) + ((y & 1) * 4)) + ((x_1 ^ y) & 2)) + ((y >> 1u) & 1))) + 0.5) / 16.0);
}

bool faded(vec2 pixel_1, vec4 lod) {
    if ((lod.z <= 0.5)) {
        return false;
    }
    if ((lod.y > 0.5)) {
        float _e9 = pattern(pixel_1);
        return (_e9 < lod.x);
    }
    float _e12 = pattern(pixel_1);
    return (_e12 >= lod.x);
}

bool hidden(vec4 at_4, vec4 params, highp sampler2D depth) {
    vec4 _e10 = textureLod(depth, vec2((at_4.xy / abs(params.xy))), 0.0);
    return (at_4.z > (_e10.x + 0.0015));
}

vec2 turned(vec2 uv_3, vec4 uv0_, vec4 uv1_) {
    vec2 q = (uv_3 * uv0_.zw);
    float c_1 = cos(uv1_.x);
    float s = sin(uv1_.x);
    return (vec2(((c_1 * q.x) + (s * q.y)), ((-(s) * q.x) + (c_1 * q.y))) + uv0_.xy);
}

bool aperture(vec2 pixel_2, vec3 place, vec4 reveal, vec4 axis) {
    if ((reveal.w <= 0.0)) {
        return false;
    }
    vec3 delta = (place - reveal.xyz);
    float z = dot(delta, axis.xyz);
    float radius = (reveal.w * max(0.01, (1.0 - (z * axis.w))));
    float radial = length((delta - (axis.xyz * z)));
    float _e33 = pattern(pixel_2);
    return (((1.0 - smoothstep((radius * 0.48), radius, radial)) * smoothstep(0.04, 0.24, z)) > _e33);
}

float hash(vec3 at_5) {
    vec3 p_3 = (fract(((at_5 * 0.3183099) + vec3(0.1))) * 17.0);
    return fract((((p_3.x * p_3.y) * p_3.z) * ((p_3.x + p_3.y) + p_3.z)));
}

float noise(vec3 x) {
    vec3 i_1 = floor(x);
    vec3 g = fract(x);
    vec3 f = ((g * g) * (vec3(3.0) - (2.0 * g)));
    float _e10 = hash(i_1);
    float _e16 = hash((i_1 + vec3(1.0, 0.0, 0.0)));
    float _e24 = hash((i_1 + vec3(0.0, 1.0, 0.0)));
    float _e30 = hash((i_1 + vec3(1.0, 1.0, 0.0)));
    float _e40 = hash((i_1 + vec3(0.0, 0.0, 1.0)));
    float _e46 = hash((i_1 + vec3(1.0, 0.0, 1.0)));
    float _e54 = hash((i_1 + vec3(0.0, 1.0, 1.0)));
    float _e60 = hash((i_1 + vec3(1.0, 1.0, 1.0)));
    return mix(mix(mix(_e10, _e16, f.x), mix(_e24, _e30, f.x), f.y), mix(mix(_e40, _e46, f.x), mix(_e54, _e60, f.x), f.y), f.z);
}

bool left_out(vec2 pixel_3, vec3 own_2, vec3 place_1, float alpha, float base, S2_Cover c) {
    bool local_1 = false;
    bool _e7 = faded(pixel_3, c.lod);
    if (!(_e7)) {
        bool _e13 = aperture(pixel_3, place_1, c.reveal, c.axis);
        local_1 = _e13;
    } else {
        local_1 = true;
    }
    bool _e15 = local_1;
    if (_e15) {
        return true;
    }
    if ((c.mask.w > 0.0)) {
        float _e23 = noise((own_2 * 7.0));
        float _e28 = noise((own_2 * 19.0));
        if ((((_e23 * 0.7) + (_e28 * 0.3)) < c.mask.w)) {
            return true;
        }
    }
    if ((c.mask.z < 0.0)) {
        return false;
    }
    return (((base * c.mask.x) * ((c.mask.y > 0.5) ? alpha : 1.0)) < c.mask.z);
}

void main() {
    Moving point_1 = Moving(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2);
    Surface s_1 = u1;
    S2_Cover cover = S2_Cover(s_1.lod, s_1.uv0_, s_1.uv1_, s_1.mask, s_1.reveal, s_1.axis);
    vec2 _e15 = turned(point_1.uv, s_1.uv0_, s_1.uv1_);
    vec4 _e16 = texture(tex1, vec2(_e15));
    float alpha_1 = _e16.w;
    vec3 place_2 = (s_1.world * vec4(point_1.own, 1.0)).xyz;
    bool _e28 = left_out(point_1.position.xy, point_1.own, place_2, point_1.alpha, alpha_1, cover);
    if (_e28) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    vec4 _e35 = u0.params;
    bool _e38 = hidden(point_1.position, _e35, tex0);
    if (_e38) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    _fs2p_location0 = vec4(1.0, 0.0, 0.0, 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S2_Cover {
    float4 lod;
    float4 uv0;
    float4 uv1;
    float4 mask;
    float4 reveal;
    float4 axis;
};

struct S1_Bones {
    float4 x;
    float4 y;
    float4 z;
};

struct Motion {
    float4x4 now;
    float4x4 before;
    float4 params;
};

struct Moving {
    float4 position [[position]];
    float3 own [[user(locn0)]];
    float2 uv [[user(locn1)]];
    float alpha [[user(locn2)]];
};

struct Surface {
    float4 lod;
    float4 uv0;
    float4 uv1;
    float4 mask;
    float4x4 world;
    float4 reveal;
    float4 axis;
};

inline __attribute__((always_inline)) float pattern(float2 pixel) {
    int x = int(floor(pixel.x));
    int y = int(floor(pixel.y));
    return (float(((x ^ y) & 1) * 8 + (y & 1) * 4 + ((x ^ y) & 2) + ((y >> 1) & 1)) + 0.5f) / 16.0f;
}

inline __attribute__((always_inline)) bool faded(float2 pixel, float4 lod) {
    if (lod.z <= 0.5f) {
        return false;
    }
    if (lod.y > 0.5f) {
        return pattern(pixel) < lod.x;
    }
    return pattern(pixel) >= lod.x;
}

inline __attribute__((always_inline)) bool hidden(float4 at, float4 params, texture2d<float> depth, sampler depth_sampler) {
    return at.z > depth.sample(depth_sampler, at.xy / abs(params.xy), level(0.0f)).x + 0.0015f;
}

inline __attribute__((always_inline)) float2 turned(float2 uv, float4 uv0, float4 uv1) {
    float2 q = uv * uv0.zw;
    float c = cos(uv1.x);
    float s = sin(uv1.x);
    return float2(c * q.x + s * q.y, (-s) * q.x + c * q.y) + uv0.xy;
}

inline __attribute__((always_inline)) bool aperture(float2 pixel, float3 place, float4 reveal, float4 axis) {
    if (reveal.w <= 0.0f) {
        return false;
    }
    float3 delta = place - reveal.xyz;
    float z = dot(delta, axis.xyz);
    float radius = reveal.w * max(0.01f, 1.0f - z * axis.w);
    float radial = length(delta - axis.xyz * z);
    return (1.0f - smoothstep(radius * 0.48f, radius, radial)) * smoothstep(0.04f, 0.24f, z) > pattern(pixel);
}

inline __attribute__((always_inline)) float hash(float3 at) {
    float3 p = fract(at * 0.3183099f + 0.1f) * 17.0f;
    return fract(p.x * p.y * p.z * (p.x + p.y + p.z));
}

inline __attribute__((always_inline)) float noise(float3 x) {
    float3 i = floor(x);
    float3 g = fract(x);
    float3 f = g * g * (3.0f - 2.0f * g);
    return mix(mix(mix(hash(i), hash(i + float3(1.0f, 0.0f, 0.0f)), f.x), mix(hash(i + float3(0.0f, 1.0f, 0.0f)), hash(i + float3(1.0f, 1.0f, 0.0f)), f.x), f.y), mix(mix(hash(i + float3(0.0f, 0.0f, 1.0f)), hash(i + float3(1.0f, 0.0f, 1.0f)), f.x), mix(hash(i + float3(0.0f, 1.0f, 1.0f)), hash(i + float3(1.0f, 1.0f, 1.0f)), f.x), f.y), f.z);
}

inline __attribute__((always_inline)) float dust(float3 place) {
    return noise(place * 7.0f) * 0.7f + noise(place * 19.0f) * 0.3f;
}

inline __attribute__((always_inline)) bool left_out(float2 pixel, float3 own, float3 place, float alpha, float base, S2_Cover c) {
    if (faded(pixel, c.lod) || aperture(pixel, place, c.reveal, c.axis)) {
        return true;
    }
    if (c.mask.w > 0.0f) {
        if (dust(own) < c.mask.w) {
            return true;
        }
    }
    if (c.mask.z < 0.0f) {
        return false;
    }
    return base * c.mask.x * select(1.0f, alpha, c.mask.y > 0.5f) < c.mask.z;
}

inline __attribute__((always_inline)) float part(float4 v, int i) {
    if (i == 0) {
        return v.x;
    }
    if (i == 1) {
        return v.y;
    }
    if (i == 2) {
        return v.z;
    }
    return v.w;
}

inline __attribute__((always_inline)) int2 cell(int index, int wide) {
    return int2(index % wide, index / wide);
}

inline __attribute__((always_inline)) float3 posed(float3 p, S1_Bones bones) {
    return float3(dot(bones.x, float4(p, 1.0f)), dot(bones.y, float4(p, 1.0f)), dot(bones.z, float4(p, 1.0f)));
}

inline __attribute__((always_inline)) float4 shares(float4 weights) {
    return weights / max(dot(weights, float4(1.0f)), 1e-5f);
}

inline __attribute__((always_inline)) float4 clip_row(texture2d<float> clips, int column, float4 when) {
    return mix(clips.read(uint2(int2(column, int(when.x + 0.5f)))), clips.read(uint2(int2(column, int(when.y + 0.5f)))), when.z);
}

inline __attribute__((always_inline)) S1_Bones bones_of_clip_buf0(float4 joints, float4 weights, constant float4* palette, texture2d<float> clips, float4 when) {
    S1_Bones b = S1_Bones{float4(0.0f), float4(0.0f), float4(0.0f)};
    float4 share = shares(weights);
    for (int k = 0, k_end3 = 4; k < k_end3; k++) {
        float w = part(share, k);
        if (w > 0.0f) {
            int slot = int(part(joints, k) + 0.5f);
            int at = int(part(palette[slot / 4], slot % 4) + 0.5f) * 3;
            b.x = b.x + clip_row(clips, at, when) * w;
            b.y = b.y + clip_row(clips, at + 1, when) * w;
            b.z = b.z + clip_row(clips, at + 2, when) * w;
        }
    }
    return b;
}

inline __attribute__((always_inline)) float3 mixed_buf1_res(float3 p, int vertex_, constant float4* rows, int first, float4 info, int wide, texture2d<float> targets) {
    float3 moved = p;
    int own = vertex_ - int(info.y);
    for (int k = 0, k_end4 = 8; k < k_end4; k++) {
        if (k >= int(info.w)) {
            break;
        }
        float weight = part(rows[first + k / 4], k % 4);
        if (weight != 0.0f) {
            moved = moved + weight * targets.read(uint2(cell(int(info.x) + (k * int(info.z) + own) * 2, wide))).xyz;
        }
    }
    return moved;
}

struct clip_vertex_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(2)]];
    float4 paint [[attribute(4)]];
    uchar4 joints [[attribute(5)]];
    float4 weights [[attribute(6)]];
};

vertex Moving vs_main(clip_vertex_in in_ [[stage_in]], uint index_in [[vertex_id]], constant Motion& m [[buffer(1)]], constant float4* palette [[buffer(4)]], constant float4* when [[buffer(5)]], constant float4* morphs [[buffer(6)]], texture2d<float> clips [[texture(7)]], texture2d<float> targets [[texture(8)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    float4 paint = in_.paint;
    float4 joints = float4(in_.joints);
    float4 weights = in_.weights;
    int index = int(index_in);
    float3 own = at;
    if (m.params.z > 0.5f) {
        own = mixed_buf1_res(at, index, morphs, 0, morphs[4], max(int(morphs[5].x), 1), targets);
    }
    own = posed(own, bones_of_clip_buf0(joints, weights, palette, clips, when[0]));
    return Moving{m.now * float4(own, 1.0f), own, uv, paint.w};
}

fragment float4 fs_main(Moving point [[stage_in]], constant Motion& m [[buffer(1)]], constant Surface& s [[buffer(2)]], texture2d<float> depth [[texture(0)]], sampler depth_sampler [[sampler(0)]], texture2d<float> base [[texture(1)]], sampler base_sampler [[sampler(1)]]) {
    S2_Cover cover = S2_Cover{s.lod, s.uv0, s.uv1, s.mask, s.reveal, s.axis};
    float alpha = base.sample(base_sampler, turned(point.uv, s.uv0, s.uv1)).w;
    float3 place = (s.world * float4(point.own, 1.0f)).xyz;
    if (left_out(point.position.xy, point.own, place, point.alpha, alpha, cover)) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    if (hidden(point.position, m.params, depth, depth_sampler)) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    return float4(1.0f, 0.0f, 0.0f, 1.0f);
}
)");

} // namespace clip

} // namespace nemi::render::object_cover
