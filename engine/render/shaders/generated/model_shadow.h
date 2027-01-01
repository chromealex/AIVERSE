// Made by tools/fledge/shaders.py from model_shadow.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::model_shadow {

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
struct S5_Bent {
    vec4 at;
    vec3 n;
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
    vec3 place;
    vec3 own;
    vec3 n;
    vec4 paint;
    vec4 lod;
};
layout(std140) uniform U0 { S4_Instance u0[NEMI_INST]; };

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
layout(location = 1) in vec3 _p2vs_location1;
layout(location = 2) in vec2 _p2vs_location2;
layout(location = 4) in vec4 _p2vs_location4;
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
smooth out vec3 _vs2fs_location1;
smooth out vec3 _vs2fs_location2;
smooth out vec3 _vs2fs_location3;
smooth out vec4 _vs2fs_location4;
flat out vec4 _vs2fs_location5;

int instance_of(int index) {
#if defined(GPU_INSTANCE_BUFFER)
    {
        return index;
    }
#endif
#if NEMI_INST > 1
    {
#if defined(LODFADE) && (defined(NEMI_VULKAN) || defined(__METAL_VERSION__))
        {
            if ((index >= 256)) {
                return ((index - 256) >> 6u);
            }
        }
#endif
        return index;
    }
#endif
    return 0;
}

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
ivec2 cell(int index_1, int wide) {
    return ivec2((index_1 - wide * (index_1 / wide)), (index_1 / wide));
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

vec2 model_cover_turned(vec2 uv_1, vec4 uv0_, vec4 uv1_) {
    vec2 q = (uv_1 * uv0_.zw);
    float c = cos(uv1_.x);
    float s_1 = sin(uv1_.x);
    return (vec2(((c * q.x) + (s_1 * q.y)), ((-(s_1) * q.x) + (c * q.y))) + uv0_.xy);
}

vec3 outward(mat4x4 model, vec3 n_1) {
    vec3 x = model[0].xyz;
    vec3 y = model[1].xyz;
    vec3 z = model[2].xyz;
    vec3 c_1 = cross(y, z);
    return ((((c_1 * n_1.x) + (cross(z, x) * n_1.y)) + (cross(x, y) * n_1.z)) * ((dot(x, c_1) < 0.0) ? -1.0 : 1.0));
}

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
    vec3 n = _p2vs_location1;
    vec2 uv = _p2vs_location2;
    vec4 paint = _p2vs_location4;
    vec4 joints = _p2vs_location5;
    vec4 weights = _p2vs_location6;
    uint index_in = uint(gl_InstanceID);
    uint vertex_in = uint(gl_VertexID);
    S4_Shape shape = S4_Shape(vec4(0.0), vec3(0.0), vec3(0.0));
    int index_2 = int(index_in);
    int vertex_1 = int(vertex_in);
    S1_Frame frame = u1;
    S4_Material material = u2;
    int _e15 = instance_of(index_2);
    S4_Instance thing = u0[_e15];
    shape = S4_Shape(vec4(at, 1.0), n, vec3(0.0));
#if defined(MORPH)
    {
        S4_Shape _e25 = shape;
        S4_Shape _e27 = mixed_buf2_(_e25, vertex_1, tex8);
        shape = _e27;
    }
#endif
#if defined(SKINNED)
    {
        S4_Shape _e29 = shape;
        S2_Bones _e30 = bones_of_buf1_(joints, weights);
        S4_Shape _e31 = moved(_e29, _e30);
        shape = _e31;
    }
#endif
#if defined(BAKED) && !defined(SKINNED)
    {
        S4_Shape _e33 = shape;
        S2_Bones _e36 = bones_of_clip_buf0_(joints, weights, tex7, thing.clip);
        S4_Shape _e37 = moved(_e33, _e36);
        shape = _e37;
    }
#endif
#if defined(NEMI_VERTEX_GRAPH)
    {
        vec4 _e41 = shape.at;
        vec4 there = (thing.model * _e41);
        mat4x4 model_1 = thing.model;
        vec2 _e46 = model_cover_turned(uv, material.uv0_, material.uv1_);
        vec4 _e48 = shape.at;
        vec3 _e58 = shape.n;
        vec3 _e59 = outward(model_1, _e58);
        vec4 _e68 = shape.at;
        vec3 _e70 = shape.n;
        S5_Bent _e71;
        {
            vec2 sg_uv = _e46;
            vec2 sg_uv0 = uv;
            vec3 sg_object = _e48.xyz;
            vec3 sg_world = there.xyz;
            vec3 sg_c0 = model_1[0].xyz;
            vec3 sg_c1 = model_1[1].xyz;
            vec3 sg_c2 = model_1[2].xyz;
            vec3 sg_normal = _e59;
            vec3 sg_view = (frame.eye.xyz - there.xyz);
            vec4 sg_color = paint;
            float sg_time = frame.eye.w;
            vec4 sg_anim = thing.clip;
            vec4 sg_at = _e68;
            vec3 sg_turn = _e70;
/*vertex_graph*/
            S5_Bent bent_here = S5_Bent(vec4(0.0), vec3(0.0));
            bent_here = S5_Bent(sg_at, sg_turn);
            bent_here.n = sg_turn;
            S5_Bent _e17_here = bent_here;
            _e71 = _e17_here;
        }
        shape.at = _e71.at;
        shape.n = _e71.n;
    }
#endif
    vec4 _e78 = shape.at;
    vec4 place = (thing.model * _e78);
    vec2 _e84 = model_cover_turned(uv, material.uv0_, material.uv1_);
    vec4 _e87 = shape.at;
    vec3 _e91 = shape.n;
    vec3 _e92 = outward(thing.model, _e91);
    Corner _tmp_return = Corner((frame.sun_projection * place), _e84, place.xyz, _e87.xyz, _e92, paint, thing.lod);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.place;
    _vs2fs_location2 = _tmp_return.own;
    _vs2fs_location3 = _tmp_return.n;
)"
R"(    _vs2fs_location4 = _tmp_return.paint;
    _vs2fs_location5 = _tmp_return.lod;
    return;
}
)";

inline constexpr const char* kFragment = R"(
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
    vec3 place;
    vec3 own;
    vec3 n;
    vec4 paint;
    vec4 lod;
};
struct S5_Painted {
    vec4 base;
    vec4 surface;
    vec4 given;
    vec4 emission;
    vec4 n;
    vec4 under;
    vec4 depth;
};
#if (defined(ALPHAMASK)) && (defined(NEMI_GRAPH))
layout(std140) uniform U1 { S1_Frame u1; };
#endif

#if defined(ALPHAMASK)
layout(std140) uniform U2 { S4_Material u2; };
#endif

#if defined(ALPHAMASK)
uniform highp sampler2D tex1;
#endif

#if (defined(ALPHAMASK)) && (defined(VIRTUAL_ALPHA_MASK))
uniform highp sampler2D tex15;
#endif

smooth in vec2 _vs2fs_location0;
smooth in vec3 _vs2fs_location1;
smooth in vec3 _vs2fs_location2;
smooth in vec3 _vs2fs_location3;
smooth in vec4 _vs2fs_location4;
flat in vec4 _vs2fs_location5;

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4, _vs2fs_location5);
    vec4 paint_1 = vec4(0.0);
#if defined(LODFADE)
    {
        vec2 pixel_6_ = corner.position.xy;
        int x_7_ = int(floor(pixel_6_.x));
        int y_8_ = int(floor(pixel_6_.y));
        float share = ((float(((((((x_7_ ^ y_8_) & 1) * 8) + ((y_8_ & 1) * 4)) + ((x_7_ ^ y_8_) & 2)) + ((y_8_ >> 1u) & 1))) + 0.5) / 16.0);
        if (((corner.lod.y > 0.5) ? (share < corner.lod.x) : (share >= corner.lod.x))) {
            {
                discard;
            }
        }
    }
#endif
#if defined(ALPHAMASK)
    {
        vec4 _e55 = texture(tex1, vec2(corner.uv));
        paint_1 = (u2.base * _e55);
#if defined(VIRTUAL_ALPHA_MASK)
        {
            vec4 _e65 = texture(tex15, vec2(corner.uv));
            paint_1.w = (u2.base.w * _e65.x);
        }
#endif
#if defined(NEMI_GRAPH)
        {
            vec4 clip = (u1.view_projection * vec4(corner.place, 1.0));
            vec4 _e97 = paint_1;
            vec4 _e98 = paint_1;
            S5_Painted _e111;
            {
                vec2 sg_uv = corner.uv;
                vec3 sg_world = corner.place;
                vec3 sg_object = corner.own;
                vec3 sg_normal = corner.n;
                vec3 sg_view = (u1.eye.xyz - corner.place);
                vec4 sg_color = corner.paint;
                float sg_time = u1.eye.w;
                vec2 sg_screen = (((clip.xy / vec2(max(abs(clip.w), 1e-5))) * 0.5) + vec2(0.5));
                vec4 sg_input = _e97;
                vec4 sg_base = _e98;
                vec4 sg_surface = vec4(0.0);
                vec4 sg_given = vec4(0.0);
                vec4 sg_emission = vec4(0.0);
                vec4 sg_n = vec4(0.0);
                vec4 sg_under = vec4(0.0);
                vec4 sg_depth = vec4(0.0);
/*fragment_graph*/
                S5_Painted painted_here = S5_Painted(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
                painted_here = S5_Painted(sg_base, sg_surface, sg_given, sg_emission, sg_n, sg_under, sg_depth);
                painted_here.base = sg_base;
                S5_Painted _e19_here = painted_here;
                _e111 = _e19_here;
            }
            paint_1 = _e111.base;
        }
#endif
        float _e114 = paint_1.w;
        if ((_e114 < u2.misc.x)) {
            {
                discard;
            }
        } else {
            return;
        }
    }
#else
    {
        return;
    }
#endif
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if defined(GPU_INSTANCE_BUFFER)
#define NEMI_STORED device const
#else
#define NEMI_STORED constant
#endif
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

struct S5_Bent {
    float4 at;
    float3 n;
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
    float3 place [[user(locn1)]];
    float3 own [[user(locn2)]];
    float3 n [[user(locn3)]];
    float4 paint [[user(locn4)]];
    float4 lod [[user(locn5), flat]];
};

struct S5_Painted {
    float4 base;
    float4 surface;
    float4 given;
    float4 emission;
    float4 n;
    float4 under;
    float4 depth;
};

inline __attribute__((always_inline)) int instance_of(int index) {
#if defined(GPU_INSTANCE_BUFFER)
    {
        return index;
    }
#endif
#if NEMI_INST > 1
    {
#if defined(LODFADE) && (defined(NEMI_VULKAN) || defined(__METAL_VERSION__))
        {
            if (index >= 256) {
                return (index - 256) >> 6;
            }
        }
#endif
        return index;
    }
#endif
    return 0;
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

inline __attribute__((always_inline)) float3 outward(float4x4 model, float3 n) {
    float3 x = model[0].xyz;
    float3 y = model[1].xyz;
    float3 z = model[2].xyz;
    float3 c = cross(y, z);
    return (c * n.x + cross(z, x) * n.y + cross(x, y) * n.z) * select(1.0f, -1.0f, dot(x, c) < 0.0f);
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

struct shadow_vertex_in {
    float3 at [[attribute(0)]];
    float3 n [[attribute(1)]];
    float2 uv [[attribute(2)]];
    float4 paint [[attribute(4)]];
#if defined(SKINNED) || defined(BAKED)
    uchar4 joints [[attribute(5)]];
#endif
#if defined(SKINNED) || defined(BAKED)
    float4 weights [[attribute(6)]];
#endif
};

vertex Corner vs_main(shadow_vertex_in in_ [[stage_in]], uint index_in [[instance_id]], uint vertex__in [[vertex_id]], NEMI_STORED S4_Instance* all_ [[buffer(1)]], constant S1_Frame& frame [[buffer(2)]], constant S4_Material& material [[buffer(3)]]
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
    float3 n = in_.n;
    float2 uv = in_.uv;
    float4 paint = in_.paint;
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
    int index = int(index_in);
    int vertex_ = int(vertex__in);
    S4_Instance thing = all_[instance_of(index)];
    S4_Shape shape = S4_Shape{float4(at, 1.0f), n, float3(0.0f)};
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
#if defined(NEMI_VERTEX_GRAPH)
    {
        float4 there = thing.model * shape.at;
        float4x4 model = thing.model;
        S5_Bent bent;
        {
            float2 sg_uv = model_cover_turned(uv, material.uv0, material.uv1);
            float2 sg_uv0 = uv;
            float3 sg_object = shape.at.xyz;
            float3 sg_world = there.xyz;
            float3 sg_c0 = model[0].xyz;
            float3 sg_c1 = model[1].xyz;
            float3 sg_c2 = model[2].xyz;
            float3 sg_normal = outward(model, shape.n);
            float3 sg_view = frame.eye.xyz - there.xyz;
            float4 sg_color = paint;
            float sg_time = frame.eye.w;
            float4 sg_anim = thing.clip;
            float4 sg_at = shape.at;
            float3 sg_turn = shape.n;
/*vertex_graph*/
            S5_Bent bent_here = S5_Bent{sg_at, sg_turn};
            bent_here.n = sg_turn;
            bent = bent_here;
        }
        shape.at = bent.at;
        shape.n = bent.n;
    }
#endif
    float4 place = thing.model * shape.at;
    return Corner{frame.sun_projection * place, model_cover_turned(uv, material.uv0, material.uv1), place.xyz, shape.at.xyz, outward(thing.model, shape.n), paint, thing.lod};
}

inline __attribute__((always_inline)) float pattern(float2 pixel) {
    int x = int(floor(pixel.x));
    int y = int(floor(pixel.y));
    return (float(((x ^ y) & 1) * 8 + (y & 1) * 4 + ((x ^ y) & 2) + ((y >> 1) & 1)) + 0.5f) / 16.0f;
}

#if defined(ALPHAMASK) || defined(LODFADE)
fragment void fs_main(Corner corner [[stage_in]]
#if (defined(ALPHAMASK)) && (defined(NEMI_GRAPH))
    , constant S1_Frame& frame [[buffer(2)]]
#endif
#if defined(ALPHAMASK)
    , constant S4_Material& material [[buffer(3)]]
#endif
#if defined(ALPHAMASK)
    , texture2d<float> base [[texture(1)]]
#endif
#if defined(ALPHAMASK)
    , sampler base_sampler [[sampler(1)]]
#endif
#if (defined(ALPHAMASK)) && (defined(VIRTUAL_ALPHA_MASK))
    , texture2d<float> alphas [[texture(15)]]
#endif
#if (defined(ALPHAMASK)) && (defined(VIRTUAL_ALPHA_MASK))
    , sampler alphas_sampler [[sampler(15)]]
#endif
    ) {
#if defined(LODFADE)
    {
        float share = pattern(corner.position.xy);
        if (select(share >= corner.lod.x, share < corner.lod.x, corner.lod.y > 0.5f)) {
            {
                discard_fragment();
            }
        }
    }
#endif
#if defined(ALPHAMASK)
    {
        float4 paint = material.base * base.sample(base_sampler, corner.uv);
#if defined(VIRTUAL_ALPHA_MASK)
        {
            paint.w = material.base.w * alphas.sample(alphas_sampler, corner.uv).x;
        }
#endif
#if defined(NEMI_GRAPH)
        {
            float4 clip = frame.view_projection * float4(corner.place, 1.0f);
            S5_Painted painted;
            {
                float2 sg_uv = corner.uv;
                float3 sg_world = corner.place;
                float3 sg_object = corner.own;
                float3 sg_normal = corner.n;
                float3 sg_view = frame.eye.xyz - corner.place;
                float4 sg_color = corner.paint;
                float sg_time = frame.eye.w;
                float2 sg_screen = clip.xy / max(abs(clip.w), 1e-5f) * 0.5f + 0.5f;
                float4 sg_input = paint;
                float4 sg_base = paint;
                float4 sg_surface = float4(0.0f);
                float4 sg_given = float4(0.0f);
                float4 sg_emission = float4(0.0f);
                float4 sg_n = float4(0.0f);
                float4 sg_under = float4(0.0f);
                float4 sg_depth = float4(0.0f);
/*fragment_graph*/
                S5_Painted painted_here = S5_Painted{sg_base, sg_surface, sg_given, sg_emission, sg_n, sg_under, sg_depth};
                painted_here.base = sg_base;
                painted = painted_here;
            }
            paint = painted.base;
        }
#endif
        if (paint.w < material.misc.x) {
            {
                discard_fragment();
            }
        }
    }
#endif
}
#endif
)");

} // namespace whole

} // namespace nemi::render::model_shadow
