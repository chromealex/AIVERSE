// Made by tools/fledge/shaders.py from model_feedback.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::model_feedback {

namespace whole {

inline constexpr const char* kVertex = R"(
struct S4_Shape {
    vec4 at;
    vec3 n;
    vec3 t;
};
struct S2_Bones {
    vec4 x;
    vec4 y;
    vec4 z;
};
struct S4_Instance {
    mat4x4 model;
    vec4 tint;
    vec4 team;
    vec4 draw;
    vec4 clip;
    vec4 lod;
};
struct S1_Frame {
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
struct S4_Material {
    vec4 base;
    vec4 emissive;
    vec4 pbr;
    vec4 misc;
    vec4 uv0_;
    vec4 uv1_;
    vec4 light;
    vec4 reveal;
    vec4 axis;
    vec4 eye;
#if defined(NEMI_SUBSURFACE)
    vec4 inner;
#endif
#if defined(NEMI_SUBSURFACE)
    vec4 inner_tint;
#endif
#if defined(NEMI_SUBSURFACE)
    vec4 inner_depth;
#endif
#if defined(NEMI_SUBSURFACE)
    vec4 inner_thin;
#endif
#if defined(NEMI_SUBSURFACE)
    vec4 inner_map;
#endif
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec4 lod;
};
layout(std140) uniform U0 { S4_Instance u0; };

layout(std140) uniform U1 { S1_Frame u1; };

layout(std140) uniform U2 { S4_Material u2; };

#if (defined(BAKED) && !defined(SKINNED)) || (defined(SKINNED))
layout(std140) uniform U3 { vec4 u3[NEMI_BONES]; };
#endif

#if defined(MORPH)
layout(std140) uniform U4 { vec4 u4[34]; };
#endif

#if defined(BAKED) && !defined(SKINNED)
uniform highp sampler2D tex7;
#endif

#if defined(MORPH)
uniform highp sampler2D tex8;
#endif

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 2) in vec2 _p2vs_location2;
#if defined(SKINNED) || defined(BAKED)
layout(location = 5) in vec4 _p2vs_location5;
#else
#define _p2vs_location5 vec4(0.0)
#endif
#if defined(SKINNED) || defined(BAKED)
layout(location = 6) in vec4 _p2vs_location6;
#else
#define _p2vs_location6 vec4(0.0)
#endif
smooth out vec2 _vs2fs_location0;
flat out vec4 _vs2fs_location1;

#if (defined(BAKED) && !defined(SKINNED)) || (defined(SKINNED)) || (defined(MORPH))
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
#endif

#if defined(MORPH)
ivec2 cell(int index, int wide) {
    return ivec2((index - wide * (index / wide)), (index / wide));
}
#endif

#if (defined(SKINNED)) || (defined(BAKED) && !defined(SKINNED))
vec3 turned(vec3 v_1, S2_Bones bones) {
    return vec3(dot(bones.x.xyz, v_1), dot(bones.y.xyz, v_1), dot(bones.z.xyz, v_1));
}
#endif

#if (defined(SKINNED)) || (defined(BAKED) && !defined(SKINNED))
S4_Shape moved(S4_Shape shape_1, S2_Bones bones_1) {
    vec3 p_1_ = shape_1.at.xyz;
    vec3 _e20 = turned(shape_1.n, bones_1);
    vec3 _e22 = turned(shape_1.t, bones_1);
    return S4_Shape(vec4(vec3(dot(bones_1.x, vec4(p_1_, 1.0)), dot(bones_1.y, vec4(p_1_, 1.0)), dot(bones_1.z, vec4(p_1_, 1.0))), 1.0), _e20, _e22);
}
#endif

#if (defined(BAKED) && !defined(SKINNED)) || (defined(SKINNED))
vec4 shares(vec4 weights_1) {
    return (weights_1 / vec4(max(dot(weights_1, vec4(1.0)), 1e-5)));
}
#endif

#if defined(BAKED) && !defined(SKINNED)
vec4 clip_row(highp sampler2D clips, int column, vec4 when) {
    vec4 _e9 = texelFetch(clips, ivec2(column, int((when.x + 0.5))), 0);
    vec4 _e16 = texelFetch(clips, ivec2(column, int((when.y + 0.5))), 0);
    return mix(_e9, _e16, when.z);
}
#endif

#if defined(BAKED) && !defined(SKINNED)
S2_Bones bones_of_clip_buf0_(vec4 joints_1, vec4 weights_2, highp sampler2D clips_1, vec4 when_1) {
    S2_Bones b = S2_Bones(vec4(0.0), vec4(0.0), vec4(0.0));
    int k = 0;
    vec4 _e12 = shares(weights_2);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e63 = k;
            k = (_e63 + 1);
        }
        loop_init = false;
        int _e16 = k;
        if ((_e16 < 4)) {
        } else {
            break;
        }
        {
            int _e18 = k;
            float _e19 = part(_e12, _e18);
            if ((_e19 > 0.0)) {
                int _e22 = k;
                float _e23 = part(joints_1, _e22);
                int slot = int((_e23 + 0.5));
                vec4 _e31 = u3[(slot / 4)];
                float _e34 = part(_e31, (slot - 4 * (slot / 4)));
                int at_1 = (int((_e34 + 0.5)) * 3);
                vec4 _e42 = b.x;
                vec4 _e43 = clip_row(clips_1, at_1, when_1);
                b.x = (_e42 + (_e43 * _e19));
                vec4 _e48 = b.y;
                vec4 _e51 = clip_row(clips_1, (at_1 + 1), when_1);
                b.y = (_e48 + (_e51 * _e19));
                vec4 _e56 = b.z;
                vec4 _e59 = clip_row(clips_1, (at_1 + 2), when_1);
                b.z = (_e56 + (_e59 * _e19));
            }
        }
    }
    S2_Bones _e65 = b;
    return _e65;
}
#endif

#if defined(SKINNED)
S2_Bones bones_of_buf1_(vec4 joints_2, vec4 weights_3) {
    S2_Bones b_1 = S2_Bones(vec4(0.0), vec4(0.0), vec4(0.0));
    int k_1 = 0;
    vec4 _e10 = shares(weights_3);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e56 = k_1;
            k_1 = (_e56 + 1);
        }
        loop_init_1 = false;
        int _e14 = k_1;
        if ((_e14 < 4)) {
        } else {
            break;
        }
        {
            int _e16 = k_1;
            float _e17 = part(_e10, _e16);
            if ((_e17 > 0.0)) {
                int _e20 = k_1;
                float _e21 = part(joints_2, _e20);
                int at_2 = (int((_e21 + 0.5)) * 3);
                vec4 _e29 = b_1.x;
                vec4 _e32 = u3[at_2];
                b_1.x = (_e29 + (_e32 * _e17));
                vec4 _e37 = b_1.y;
                vec4 _e42 = u3[(at_2 + 1)];
                b_1.y = (_e37 + (_e42 * _e17));
                vec4 _e47 = b_1.z;
                vec4 _e52 = u3[(at_2 + 2)];
                b_1.z = (_e47 + (_e52 * _e17));
            }
        }
    }
    S2_Bones _e58 = b_1;
    return _e58;
}
#endif

#if defined(MORPH)
S4_Shape mixed_buf2_(S4_Shape shape_2, int vertex, highp sampler2D targets) {
    S4_Shape s = S4_Shape(vec4(0.0), vec3(0.0), vec3(0.0));
    int k_2 = 0;
    s = shape_2;
    vec4 info = u4[32];
    float _e10 = u4[33].x;
    int wide_1 = int(_e10);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e93 = k_2;
            k_2 = (_e93 + 1);
        }
        loop_init_2 = false;
        int _e15 = k_2;
        if ((_e15 < 64)) {
        } else {
            break;
        }
        {
            int _e17 = k_2;
            float _e21 = u4[33].y;
            if ((_e17 >= int(_e21))) {
                break;
            }
            int _e25 = k_2;
            vec4 _e29 = u4[(_e25 / 4)];
            int _e30 = k_2;
            float _e33 = part(_e29, (_e30 - 4 * (_e30 / 4)));
            int _e35 = k_2;
            vec4 _e41 = u4[(16 + (_e35 / 4))];
            int _e42 = k_2;
            float _e45 = part(_e41, (_e42 - 4 * (_e42 / 4)));
            int target = int((_e45 + 0.5));
            if ((((target < 0) || (target >= int(info.w))) || (_e33 == 0.0))) {
                continue;
            }
            int first = (int(info.x) + ((((target * int(info.z)) + vertex) - int(info.y)) * 2));
            vec4 _e72 = s.at;
            ivec2 _e73 = cell(first, wide_1);
            vec4 _e75 = texelFetch(targets, _e73, 0);
            s.at = (_e72 + vec4((_e33 * _e75.xyz), 0.0));
            vec3 _e83 = s.n;
            ivec2 _e86 = cell((first + 1), wide_1);
            vec4 _e88 = texelFetch(targets, _e86, 0);
            s.n = (_e83 + (_e33 * _e88.xyz));
        }
    }
    S4_Shape _e95 = s;
    return _e95;
}
#endif

void main() {
    vec3 at = _p2vs_location0;
    vec2 uv = _p2vs_location2;
    vec4 joints = _p2vs_location5;
    vec4 weights = _p2vs_location6;
    uint vertex_in = uint(gl_VertexID);
    S4_Shape shape = S4_Shape(vec4(0.0), vec3(0.0), vec3(0.0));
    int vertex_1 = int(vertex_in);
    S4_Instance thing = u0;
    S4_Material material = u2;
    shape = S4_Shape(vec4(at, 1.0), vec3(0.0), vec3(0.0));
#if defined(MORPH)
    {
        S4_Shape _e19 = shape;
        S4_Shape _e21 = mixed_buf2_(_e19, vertex_1, tex8);
        shape = _e21;
    }
#endif
#if defined(SKINNED)
    {
        S4_Shape _e23 = shape;
        S2_Bones _e24 = bones_of_buf1_(joints, weights);
        S4_Shape _e25 = moved(_e23, _e24);
        shape = _e25;
    }
#endif
#if defined(BAKED) && !defined(SKINNED)
    {
        S4_Shape _e27 = shape;
        S2_Bones _e30 = bones_of_clip_buf0_(joints, weights, tex7, thing.clip);
        S4_Shape _e31 = moved(_e27, _e30);
        shape = _e31;
    }
#endif
    vec4 uv0_7_ = material.uv0_;
    vec4 uv1_8_ = material.uv1_;
    vec2 q_9_ = (uv * uv0_7_.zw);
    float c_10_ = cos(uv1_8_.x);
    float s_11_ = sin(uv1_8_.x);
    mat4x4 _e42 = u1.view_projection;
    vec4 _e45 = shape.at;
    Corner _tmp_return = Corner((_e42 * (thing.model * _e45)), (vec2(((c_10_ * q_9_.x) + (s_11_ * q_9_.y)), ((-(s_11_) * q_9_.x) + (c_10_ * q_9_.y))) + uv0_7_.xy), thing.lod);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.lod;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct S4_Material {
    vec4 base;
    vec4 emissive;
    vec4 pbr;
    vec4 misc;
    vec4 uv0_;
    vec4 uv1_;
    vec4 light;
    vec4 reveal;
    vec4 axis;
    vec4 eye;
#if defined(NEMI_SUBSURFACE)
    vec4 inner;
#endif
#if defined(NEMI_SUBSURFACE)
    vec4 inner_tint;
#endif
#if defined(NEMI_SUBSURFACE)
    vec4 inner_depth;
#endif
#if defined(NEMI_SUBSURFACE)
    vec4 inner_thin;
#endif
#if defined(NEMI_SUBSURFACE)
    vec4 inner_map;
#endif
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec4 lod;
};
struct Pages {
    vec4 tiles;
    vec4 texels;
    vec4 uv;
    vec4 policy;
    vec4 pixel;
    vec4 alpha;
    vec4 modes;
};
layout(std140) uniform U2 { S4_Material u2; };

layout(std140) uniform U6 { Pages u6; };

uniform highp sampler2D tex1;

uniform highp sampler2D tex15;

smooth in vec2 _vs2fs_location0;
flat in vec4 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

bool is_number(float x) {
    return (abs(x) <= 3.4e38);
}

int level_of(vec2 uv_1, vec2 x_step, vec2 y_step, vec2 texels, int levels, float bias) {
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool _e7 = is_number(uv_1.x);
    if (!(!(_e7))) {
        bool _e13 = is_number(uv_1.y);
        local = !(_e13);
    } else {
        local = true;
    }
    bool _e16 = local;
    if (!(_e16)) {
        bool _e21 = is_number(texels.x);
        local_1 = !(_e21);
    } else {
        local_1 = true;
    }
    bool _e24 = local_1;
    if (!(_e24)) {
        bool _e29 = is_number(texels.y);
        local_2 = !(_e29);
    } else {
        local_2 = true;
    }
    bool _e32 = local_2;
    if (!(_e32)) {
        bool _e36 = is_number(bias);
        local_3 = !(_e36);
    } else {
        local_3 = true;
    }
    bool _e39 = local_3;
    if (_e39) {
        return -1;
    }
    if (((((texels.x <= 0.0) || (texels.y <= 0.0)) || (levels < 1)) || (levels > 30))) {
        return -1;
    }
    vec2 a = (x_step * texels);
    vec2 b_2 = (y_step * texels);
    float area = max(dot(a, a), dot(b_2, b_2));
    bool _e60 = is_number(area);
    if (!(_e60)) {
        return -1;
    }
    return int(floor(clamp(((0.5 * log2(max(area, 1.0))) + bias), 0.0, float((levels - 1)))));
}

float wrapped(float x_1, int mode) {
    if ((mode == 1)) {
        return fract(x_1);
    }
    if ((mode == 2)) {
        return (1.0 - abs(((fract((x_1 * 0.5)) * 2.0) - 1.0)));
    }
    return x_1;
}

float byte(uint bits, uint i_1) {
    return (float(int(((bits >> uint((i_1 * 8u))) & 255u))) / 255.0);
}

vec4 page(vec2 uv_2, int level, int layer, ivec2 tiles, ivec2 modes) {
    bool local_4 = false;
    vec4 none = vec4(0.0);
    bool _e8 = is_number(uv_2.x);
    if (!(!(_e8))) {
        bool _e14 = is_number(uv_2.y);
        local_4 = !(_e14);
    } else {
        local_4 = true;
    }
    bool _e17 = local_4;
    if (_e17) {
        return none;
    }
    if (((((modes.x < 0) || (modes.x > 2)) || (modes.y < 0)) || (modes.y > 2))) {
        return none;
    }
    if (((((tiles.x <= 0) || (tiles.y <= 0)) || (tiles.x > 2048)) || (tiles.y > 2048))) {
        return none;
    }
    if (((((level < 0) || (level >= 31)) || (layer < 0)) || (layer >= 16))) {
        return none;
    }
    float _e61 = wrapped(uv_2.x, modes.x);
    float _e64 = wrapped(uv_2.y, modes.y);
    vec2 at_1 = clamp(vec2(_e61, _e64), vec2(0.0), vec2(1.0));
    int size = (1 << uint(level));
    int across = (((tiles.x + size) - 1) / size);
    int down = (((tiles.y + size) - 1) / size);
    int x_12_ = min(int(floor((at_1.x * float(across)))), (across - 1));
    int y_13_ = min(int(floor((at_1.y * float(down)))), (down - 1));
    uint bits_16_ = ((((2147483648u | uint(x_12_)) | (uint(y_13_) << 11u)) | (uint(level) << 22u)) | (uint(layer) << 27u));
    float _e116 = byte(bits_16_, 0u);
    float _e118 = byte(bits_16_, 1u);
    float _e120 = byte(bits_16_, 2u);
    float _e122 = byte(bits_16_, 3u);
    return vec4(_e116, _e118, _e120, _e122);
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    S4_Material material = u2;
    Pages pages = u6;
    vec2 uv_3 = ((corner.uv * pages.uv.xy) + pages.uv.zw);
    vec2 _e12 = dFdx(uv_3);
    vec2 _e13 = dFdy(uv_3);
    int _e21 = level_of(uv_3, _e12, _e13, pages.texels.xy, int(pages.texels.z), pages.texels.w);
    vec4 _e25 = texture(tex15, vec2(corner.uv));
    float own = _e25.x;
    vec4 _e30 = texture(tex1, vec2(corner.uv));
    float alpha = ((pages.alpha.x > 0.5) ? own : _e30.w);
    if (((pages.policy.x > 0.5) && ((alpha * material.base.w) < material.misc.x))) {
        {
            discard;
        }
    }
    if ((pages.policy.y > 0.5)) {
        vec2 pixel_17_ = ((corner.position.xy * pages.pixel.xy) + pages.pixel.zw);
        int x_18_ = int(floor(pixel_17_.x));
        int y_19_ = int(floor(pixel_17_.y));
        float share = ((float(((((((x_18_ ^ y_19_) & 1) * 8) + ((y_19_ & 1) * 4)) + ((x_18_ ^ y_19_) & 2)) + ((y_19_ >> 1u) & 1))) + 0.5) / 16.0);
        if (((pages.policy.w > 0.5) ? (share < pages.policy.z) : (share >= pages.policy.z))) {
            {
                discard;
            }
        }
    }
    vec4 _e124 = page(uv_3, _e21, int(pages.tiles.z), ivec2(int(pages.tiles.x), int(pages.tiles.y)), ivec2(int(pages.modes.x), int(pages.modes.y)));
    _fs2p_location0 = _e124;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct S4_Shape {
    float4 at;
    float3 n;
    float3 t;
};

struct S2_Bones {
    float4 x;
    float4 y;
    float4 z;
};

struct S4_Instance {
    float4x4 model;
    float4 tint;
    float4 team;
    float4 draw;
    float4 clip;
    float4 lod;
};

struct S1_Frame {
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

struct S4_Material {
    float4 base;
    float4 emissive;
    float4 pbr;
    float4 misc;
    float4 uv0;
    float4 uv1;
    float4 light;
    float4 reveal;
    float4 axis;
    float4 eye;
#if defined(NEMI_SUBSURFACE)
    float4 inner;
#endif
#if defined(NEMI_SUBSURFACE)
    float4 inner_tint;
#endif
#if defined(NEMI_SUBSURFACE)
    float4 inner_depth;
#endif
#if defined(NEMI_SUBSURFACE)
    float4 inner_thin;
#endif
#if defined(NEMI_SUBSURFACE)
    float4 inner_map;
#endif
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float4 lod [[user(locn1), flat]];
};

struct Pages {
    float4 tiles;
    float4 texels;
    float4 uv;
    float4 policy;
    float4 pixel;
    float4 alpha;
    float4 modes;
};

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

inline __attribute__((always_inline)) float3 posed(float3 p, S2_Bones bones) {
    return float3(dot(bones.x, float4(p, 1.0f)), dot(bones.y, float4(p, 1.0f)), dot(bones.z, float4(p, 1.0f)));
}

inline __attribute__((always_inline)) float3 turned(float3 v, S2_Bones bones) {
    return float3(dot(bones.x.xyz, v), dot(bones.y.xyz, v), dot(bones.z.xyz, v));
}

inline __attribute__((always_inline)) S4_Shape moved(S4_Shape shape, S2_Bones bones) {
    return S4_Shape{float4(posed(shape.at.xyz, bones), 1.0f), turned(shape.n, bones), turned(shape.t, bones)};
}

inline __attribute__((always_inline)) float4 shares(float4 weights) {
    return weights / max(dot(weights, float4(1.0f)), 1e-5f);
}

inline __attribute__((always_inline)) float4 clip_row(texture2d<float> clips, int column, float4 when) {
    return mix(clips.read(uint2(int2(column, int(when.x + 0.5f)))), clips.read(uint2(int2(column, int(when.y + 0.5f)))), when.z);
}

inline __attribute__((always_inline)) float2 model_cover_turned(float2 uv, float4 uv0, float4 uv1) {
    float2 q = uv * uv0.zw;
    float c = cos(uv1.x);
    float s = sin(uv1.x);
    return float2(c * q.x + s * q.y, (-s) * q.x + c * q.y) + uv0.xy;
}

inline __attribute__((always_inline)) S2_Bones bones_of_clip_buf0(float4 joints, float4 weights, constant float4* palette, texture2d<float> clips, float4 when) {
    S2_Bones b = S2_Bones{float4(0.0f), float4(0.0f), float4(0.0f)};
    float4 share = shares(weights);
    for (int k = 0, k_end1 = 4; k < k_end1; k++) {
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

inline __attribute__((always_inline)) S2_Bones bones_of_buf1(float4 joints, float4 weights, constant float4* rows) {
    S2_Bones b = S2_Bones{float4(0.0f), float4(0.0f), float4(0.0f)};
    float4 share = shares(weights);
    for (int k = 0, k_end2 = 4; k < k_end2; k++) {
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

inline __attribute__((always_inline)) S4_Shape mixed_buf2(S4_Shape shape, int vertex_, constant float4* rows, texture2d<float> targets) {
    S4_Shape s = shape;
    float4 info = rows[32];
    int wide = int(rows[33].x);
    for (int k = 0, k_end3 = 64; k < k_end3; k++) {
        if (k >= int(rows[33].y)) {
            break;
        }
        float weight = part(rows[k / 4], k % 4);
        int target = int(part(rows[16 + k / 4], k % 4) + 0.5f);
        if (((target < 0) || (target >= int(info.w))) || (weight == 0.0f)) {
            continue;
        }
        int first = int(info.x) + (target * int(info.z) + vertex_ - int(info.y)) * 2;
        s.at = s.at + float4(weight * targets.read(uint2(cell(first, wide))).xyz, 0.0f);
        s.n = s.n + weight * targets.read(uint2(cell(first + 1, wide))).xyz;
    }
    return s;
}

struct feedback_vertex_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(2)]];
#if defined(SKINNED) || defined(BAKED)
    uchar4 joints [[attribute(5)]];
#endif
#if defined(SKINNED) || defined(BAKED)
    float4 weights [[attribute(6)]];
#endif
};

vertex Corner vs_main(feedback_vertex_in in_ [[stage_in]], uint vertex__in [[vertex_id]], constant S4_Instance& thing [[buffer(1)]], constant S1_Frame& frame [[buffer(2)]], constant S4_Material& material [[buffer(3)]]
#if (defined(SKINNED)) || (defined(BAKED) && !defined(SKINNED))
    , constant float4* bones [[buffer(4)]]
#endif
#if defined(MORPH)
    , constant float4* morphs [[buffer(5)]]
#endif
#if defined(BAKED) && !defined(SKINNED)
    , texture2d<float> clips [[texture(7)]]
#endif
#if defined(MORPH)
    , texture2d<float> targets [[texture(8)]]
#endif
    ) {
    float3 at = in_.at;
    float2 uv = in_.uv;
#if defined(SKINNED) || defined(BAKED)
    float4 joints = float4(in_.joints);
#else
    float4 joints = float4(0.0);
#endif
#if defined(SKINNED) || defined(BAKED)
    float4 weights = in_.weights;
#else
    float4 weights = float4(0.0);
#endif
    int vertex_ = int(vertex__in);
    S4_Shape shape = S4_Shape{float4(at, 1.0f), float3(0.0f), float3(0.0f)};
#if defined(MORPH)
    {
        shape = mixed_buf2(shape, vertex_, morphs, targets);
    }
#endif
#if defined(SKINNED)
    {
        shape = moved(shape, bones_of_buf1(joints, weights, bones));
    }
#endif
#if defined(BAKED) && !defined(SKINNED)
    {
        shape = moved(shape, bones_of_clip_buf0(joints, weights, bones, clips, thing.clip));
    }
#endif
    return Corner{frame.view_projection * (thing.model * shape.at), model_cover_turned(uv, material.uv0, material.uv1), thing.lod};
}

inline __attribute__((always_inline)) bool is_number(float x) {
    return abs(x) <= 3.4e38f;
}

inline __attribute__((always_inline)) int level_of(float2 uv, float2 x_step, float2 y_step, float2 texels, int levels, float bias_) {
    if (((((!is_number(uv.x)) || (!is_number(uv.y))) || (!is_number(texels.x))) || (!is_number(texels.y))) || (!is_number(bias_))) {
        return -1;
    }
    if ((((texels.x <= 0.0f) || (texels.y <= 0.0f)) || (levels < 1)) || (levels > 30)) {
        return -1;
    }
    float2 a = x_step * texels;
    float2 b = y_step * texels;
    float area = max(dot(a, a), dot(b, b));
    if (!is_number(area)) {
        return -1;
    }
    return int(floor(clamp(0.5f * log2(max(area, 1.0f)) + bias_, 0.0f, float(levels - 1))));
}

inline __attribute__((always_inline)) float pattern(float2 pixel) {
    int x = int(floor(pixel.x));
    int y = int(floor(pixel.y));
    return (float(((x ^ y) & 1) * 8 + (y & 1) * 4 + ((x ^ y) & 2) + ((y >> 1) & 1)) + 0.5f) / 16.0f;
}

inline __attribute__((always_inline)) float wrapped(float x, int mode) {
    if (mode == 1) {
        return fract(x);
    }
    if (mode == 2) {
        return 1.0f - abs(fract(x * 0.5f) * 2.0f - 1.0f);
    }
    return x;
}

inline __attribute__((always_inline)) float byte(uint bits, uint i) {
    return float(int((bits >> (i * uint(8))) & uint(255))) / 255.0f;
}

inline __attribute__((always_inline)) float4 encoded(int x, int y, int level_, int layer) {
    uint bits = (((uint(2147483648u) | uint(x)) | (uint(y) << uint(11))) | (uint(level_) << uint(22))) | (uint(layer) << uint(27));
    return float4(byte(bits, uint(0)), byte(bits, uint(1)), byte(bits, uint(2)), byte(bits, uint(3)));
}

inline __attribute__((always_inline)) float4 page(float2 uv, int level_, int layer, int2 tiles, int2 modes) {
    float4 none = float4(0.0f);
    if ((!is_number(uv.x)) || (!is_number(uv.y))) {
        return none;
    }
    if ((((modes.x < 0) || (modes.x > 2)) || (modes.y < 0)) || (modes.y > 2)) {
        return none;
    }
    if ((((tiles.x <= 0) || (tiles.y <= 0)) || (tiles.x > 2048)) || (tiles.y > 2048)) {
        return none;
    }
    if ((((level_ < 0) || (level_ >= 31)) || (layer < 0)) || (layer >= 16)) {
        return none;
    }
    float2 at = clamp(float2(wrapped(uv.x, modes.x), wrapped(uv.y, modes.y)), float2(0.0f), float2(1.0f));
    int size_ = 1 << level_;
    int across = (tiles.x + size_ - 1) / size_;
    int down = (tiles.y + size_ - 1) / size_;
    return encoded(min(int(floor(at.x * float(across))), across - 1), min(int(floor(at.y * float(down))), down - 1), level_, layer);
}

fragment float4 fs_main(Corner corner [[stage_in]], constant S4_Material& material [[buffer(3)]], constant Pages& pages [[buffer(7)]], texture2d<float> base [[texture(1)]], sampler base_sampler [[sampler(1)]], texture2d<float> alphas [[texture(15)]], sampler alphas_sampler [[sampler(15)]]) {
    float2 uv = corner.uv * pages.uv.xy + pages.uv.zw;
    int level_ = level_of(uv, dfdx(uv), dfdy(uv), pages.texels.xy, int(pages.texels.z), pages.texels.w);
    float own = alphas.sample(alphas_sampler, corner.uv).x;
    float alpha = select(base.sample(base_sampler, corner.uv).w, own, pages.alpha.x > 0.5f);
    if ((pages.policy.x > 0.5f) && (alpha * material.base.w < material.misc.x)) {
        {
            discard_fragment();
        }
    }
    if (pages.policy.y > 0.5f) {
        float share = pattern(corner.position.xy * pages.pixel.xy + pages.pixel.zw);
        if (select(share >= pages.policy.z, share < pages.policy.z, pages.policy.w > 0.5f)) {
            {
                discard_fragment();
            }
        }
    }
    return page(uv, level_, int(pages.tiles.z), int2(int(pages.tiles.x), int(pages.tiles.y)), int2(int(pages.modes.x), int(pages.modes.y)));
}
)");

} // namespace whole

} // namespace nemi::render::model_feedback
